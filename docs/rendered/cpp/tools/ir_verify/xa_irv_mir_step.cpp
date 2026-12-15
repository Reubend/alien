// [Alien pure view (cpp) | 111 fns, 0 structs | 3 effectful]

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
inline std::vector<AlVal> al_vec_make(int64_t n, AlVal v) { return std::vector<AlVal>(static_cast<std::size_t>(n > 0 ? n : 0), std::move(v)); }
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
inline AlVal al_quasiquote(AlVal x) { return x; }
inline AlVal al_unquote(AlVal x) { return x; }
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

[[nodiscard]] std::string xav_amir_nhr_stack_read_err(std::vector<AlVal> ins, int64_t mkind, int64_t base, int64_t disp, int64_t width, auto be, int64_t rsp, bool framed, bool rbp_saved, auto soffs, XaiFpMap fpm, AlVal rt_tbls, std::string fn_name);
[[nodiscard]] bool xav_amir_nhr_lane_load_p(std::vector<AlVal> ins, auto soffs, int64_t lo);
[[nodiscard]] bool xav_amir_us_shift_out_p(auto u, int64_t a, int64_t d, XaiInstVec imap, int64_t idx);
[[nodiscard]] bool xav_amir_flags_dead_p(XaiInstVec imap, int64_t i, int64_t n);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_amir_step_regs(std::vector<AlVal> ins, auto prev_ins, int64_t prev_vk, int64_t prev_aux, int64_t prev_nfx, XaiAmirSt st, std::string fn_name, int64_t idx, auto meta_ngc, bool is_jtbl_last, XaiStrIntMap l2b, AlVal rt_tbls, XaiStrSet code_lbls, int64_t rmask, int64_t wmask, int64_t mi_bits, int64_t disp, auto be, int64_t sw);
[[nodiscard]] bool xav_amir_compact_push_cs_p(int64_t r, bool framed, bool rbp_saved, int64_t meta_ngc, int64_t flags, XaiFpMap fpm, auto soffs, bool in_mir_nhr);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_amir_step_cs(std::vector<AlVal> ins, auto prev_ins, int64_t prev_vk, int64_t prev_aux, int64_t prev_nfx, XaiAmirSt st, std::string fn_name, int64_t idx, auto meta_ngc, bool is_jtbl_last, XaiStrIntMap l2b, AlVal rt_tbls, XaiStrSet code_lbls, int64_t rmask, int64_t wmask, int64_t mi_bits, int64_t disp, int64_t sw);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_amir_step_push_pop(std::vector<AlVal> ins, auto prev_ins, XaiAmirSt st, std::string fn_name, int64_t idx, auto meta_ngc, XaiStrIntMap l2b, XaiStrSet code_lbls, int64_t sw, int64_t f4, auto soffs1, int64_t am1, int64_t b1, int64_t aux1, XaiFpMap fpm1, int64_t cd1, bool in_mir_nhr);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_amir_step_rsp(std::vector<AlVal> ins, auto prev_ins, XaiAmirSt st, std::string fn_name, int64_t idx, XaiStrIntMap l2b, XaiStrSet code_lbls, int64_t sw, int64_t f4, auto soffs1, int64_t am1, int64_t b1, int64_t aux1, XaiFpMap fpm1, int64_t cd1);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_amir_step_call(std::vector<AlVal> ins, auto prev_ins, XaiAmirSt st, std::string fn_name, int64_t idx, auto meta_ngc, AlVal rt_tbls, XaiStrIntMap l2b, XaiStrSet code_lbls, int64_t sw, int64_t f4, auto soffs1, int64_t am1, int64_t b1, int64_t aux1);
[[nodiscard]] int64_t xav_amir_call_dead_cd(int64_t cd, auto tgt, int64_t gset, int64_t gclr);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_amir_step_ctl(std::vector<AlVal> ins, auto prev_ins, int64_t prev_vk, int64_t prev_aux, int64_t prev_nfx, XaiAmirSt st, std::string fn_name, int64_t idx, XaiStrIntMap l2b, XaiStrSet code_lbls, AlVal rt_tbls, int64_t wm_fl, int64_t f4, auto soffs1, int64_t am1, int64_t b1, int64_t aux1, XaiFpMap fpm1, int64_t cd1, int64_t sw);
[[nodiscard]] int64_t xav_fx_vk_mask_loop(int64_t mask, XaiFpMap fpm, int64_t r);
[[nodiscard]] int64_t xav_vk_clobber_mask_loop(int64_t vk, int64_t mask, int64_t r);
[[nodiscard]] bool xav_amir_mv_cmov_ok_p(auto prev_ins, std::vector<AlVal> ins, bool mv_cnt_ok, int64_t vk);
[[nodiscard]] std::string xav_amir_post_step_err(std::vector<AlVal> ins, int64_t op, XaiAmirSt st, XaiInstVec imap, std::string fn_name, int64_t idx, bool cfi_p, bool jtl, int64_t need, AlVal rt_tbls);
[[nodiscard]] std::string xav_amir_pre_step_err(std::vector<AlVal> ins, int64_t op, XaiAmirSt st, XaiInstVec imap, std::vector<AlVal> lrip, XaiStrIntMap jspan_map, AlVal rt_tbls, std::string fn_name, int64_t idx, bool cfi_p);
[[nodiscard]] std::string xav_amir_mir_fail_msg(auto mir_fns, auto fn_entries, AlVal tbls, auto code_lbls, auto form, auto lmod, std::string mode, std::string msg);
[[nodiscard]] XaiStrSet xav_amir_compute_fxret(std::vector<AlVal> fents, AlMap icache);

/// Inline fast-path macro for `xav-amir-step-fpm-fast`: uses precomputed `bare` (`xav-fpm-bare-p fpm`) to avoid
/// redundant `fpm` probes and 10-arg calls on ~85% of instructions.
// macro
[[nodiscard]] AlVal xav_amir_step_fpm_inline(auto ins, auto prev_ins, auto op, auto rsp, auto framed, auto fpm, auto bare, auto l2b, auto rmask, auto wmask, auto code_lbls, auto nhr_cs3) {
  return al_quasiquote(sexp(
    al_sym("if"),
    sexp(
      al_sym("and"),
      al_unquote(bare),
      sexp(al_sym("fx="), al_unquote(nhr_cs3), int64_t{0}),
      sexp(
        al_sym("not"),
        sexp(
          al_sym("or"),
          sexp(al_sym("fx="), al_unquote(op), int64_t{15}),
          sexp(al_sym("fx="), al_unquote(op), int64_t{16}),
          sexp(al_sym("fx="), al_unquote(op), int64_t{53}),
          sexp(al_sym("fx="), al_unquote(op), int64_t{70}),
          sexp(al_sym("fx="), al_unquote(op), int64_t{76}),
          sexp(al_sym("fx="), al_unquote(op), int64_t{148}),
          sexp(
            al_sym("and"),
            sexp(al_sym("fx="), al_unquote(op), int64_t{1}),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("_s"), sexp(al_sym("xav-i2"), al_unquote(ins)))),
              sexp(
                al_sym("or"),
                sexp(al_sym("fx="), al_sym("_s"), int64_t{4}),
                sexp(al_sym("fx="), al_sym("_s"), int64_t{5})
              )
            )
          ),
          sexp(
            al_sym("and"),
            sexp(al_sym("fx="), al_unquote(op), int64_t{14}),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("_b"), sexp(al_sym("xav-i2"), al_unquote(ins)))),
              sexp(
                al_sym("or"),
                sexp(al_sym("fx="), al_sym("_b"), int64_t{4}),
                sexp(al_sym("fx="), al_sym("_b"), int64_t{5})
              )
            )
          ),
          sexp(
            al_sym("and"),
            sexp(al_sym("not"), sexp(al_sym("fx="), al_unquote(wmask), int64_t{0})),
            sexp(
              al_sym("not"),
              sexp(al_sym("fx="), sexp(al_sym("fxand"), al_unquote(rmask), int64_t{48}), int64_t{0})
            )
          )
        )
      )
    ),
    al_unquote(fpm),
    sexp(
      al_sym("xav-amir-step-fpm-fast"),
      al_unquote(ins),
      al_unquote(prev_ins),
      al_unquote(rsp),
      al_unquote(framed),
      al_unquote(fpm),
      al_unquote(l2b),
      al_unquote(rmask),
      al_unquote(wmask),
      al_unquote(code_lbls),
      al_unquote(nhr_cs3)
    )
  ));
}

/// Final post-state of `ins` stepped from `st` with the stage fields given, built in ONE allocation with three folds:
/// every GPR holding a local code label or exact label address (fpm keys 36, 37) turns raw (kind 2, no non-fixnum,
/// header, fixnum, untag or `cd.ptr60` proof: a code address is never an Alien value), the unsigned bound step when `sw` bit 32
/// asks for it (xav-ubnd-step-inst), and the closure CFI words when bit 33 does (xav-amir-cfi-words, computed from the
/// demoted kinds; otherwise the CFI slots of `st` carry over); `sw` packs the GPR read (bits 0..15) and write (bits
/// 16..31) masks of `ins`; when its bit 34 is clear, `st` itself if every slot is unchanged.
[[nodiscard]] XaiAmirSt xav_amir_mk_stf(std::vector<AlVal> ins, auto prev_ins, XaiAmirSt st, int64_t sw, XaiStrIntMap l2b, XaiStrSet code_lbls, int64_t rsp, int64_t nslots, int64_t flags, int64_t amask, int64_t r12b, int64_t vk, XaiRslotsMap rslots, auto soffs, int64_t aux, int64_t nfx, XaiFpMap fpm, XaiIntIntMap ubnds, int64_t um, int64_t cd) {
  const auto op_f = al_head(ins);
  const auto cd_2 = [&]() -> AlVal {
    if (op_f == int64_t{263}) {
      return (cd | int64_t{144115188075855872LL});
    } else if (((op_f >= int64_t{10}) && (op_f <= int64_t{13})) ||
      ((op_f >= int64_t{22}) && (op_f <= int64_t{33})) ||
      (op_f == int64_t{9}) ||
      (op_f == int64_t{59}) ||
      (op_f == int64_t{61}) ||
      (op_f == int64_t{69}) ||
      (op_f == int64_t{91}) ||
      (op_f == int64_t{163}) ||
      (op_f == int64_t{266})) {
      return (cd & (int64_t{144115188075855872LL} ^ int64_t{-1}));
    } else {
      return cd;
    }
  }();
  const auto m = al_if(al_truthy(xav_fpm_bare_p(fpm)), [&]() { return int64_t{0}; }, [&]() { return (al_map_get_or(fpm, int64_t{36}, int64_t{0}) | al_map_get_or(fpm, int64_t{37}, int64_t{0})); });
  if ((m == int64_t{0}) && ((sw & int64_t{12884901888LL}) == int64_t{0})) {
    if (((sw & int64_t{17179869184LL}) == int64_t{0}) &&
      (aux == al_at_c<8>(st)) &&
      (vk == al_at_c<5>(st)) &&
      (rsp == al_at_c<0>(st)) &&
      (flags == al_at_c<2>(st)) &&
      al_eq(fpm, al_at_c<10>(st)) &&
      al_eq(rslots, al_at_c<6>(st)) &&
      (cd_2 == al_at_c<13>(st)) &&
      (amask == al_at_c<3>(st)) &&
      (r12b == al_at_c<4>(st)) &&
      (nfx == al_at_c<9>(st)) &&
      (nslots == al_at_c<1>(st)) &&
      al_eq(soffs, al_at_c<7>(st)) &&
      al_eq(ubnds, al_at_c<11>(st)) &&
      (um == al_at_c<12>(st))) {
      return st;
    } else {
      return std::vector<AlVal>{
        rsp,
        nslots,
        flags,
        amask,
        r12b,
        vk,
        rslots,
        soffs,
        aux,
        nfx,
        fpm,
        ubnds,
        um,
        cd_2,
        al_at_c<14>(st),
        al_at_c<15>(st),
        al_at_c<16>(st),
        al_at_c<17>(st),
      };
    }
  } else {
    const auto keep = ((m ^ int64_t{65535}) & int64_t{65535});
    const auto vk1 = al_if((m == int64_t{0}), [&]() { return vk; }, [&]() { return xav_vk_clobber_mask_loop(vk, m, int64_t{0}); });
    const auto aux1 = [&]() -> AlVal {
      if (m == int64_t{0}) {
        return aux;
      } else {
        return xav_amir_pack_aux(
          (aux & keep),
          (al_shr(aux, int64_t{16}) & keep),
          (al_shr(aux, int64_t{32}) & keep)
        );
      }
    }();
    const auto nfx1 = al_if((m == int64_t{0}), [&]() { return nfx; }, [&]() { return xav_nfx_clr_mask(nfx, m); });
    const auto cd1 = al_if((m == int64_t{0}), [&]() { return cd_2; }, [&]() { return xav_cd_clr_ptr60(cd_2, m); });
    const auto [ub1, um1] = [&]() -> std::tuple<AlVal, AlVal> {
      if ((sw & int64_t{4294967296LL}) == int64_t{0}) {
        return std::make_tuple(ubnds, um);
      } else {
        return xav_ubnd_step_inst(ins, ubnds, um);
      }
    }();
    const auto [a, b, cm, ce] = [&]() -> std::tuple<AlVal, AlVal, AlVal, AlVal> {
      if ((sw & int64_t{8589934592LL}) == int64_t{0}) {
        return std::make_tuple(al_at_c<14>(st), al_at_c<15>(st), al_at_c<16>(st), al_at_c<17>(st));
      } else {
        return xav_amir_cfi_words(
          ins,
          prev_ins,
          st,
          sw,
          (al_shr(aux1, int64_t{16}) & int64_t{65535}),
          vk1,
          l2b,
          code_lbls
        );
      }
    }();
    if (((sw & int64_t{17179869184LL}) == int64_t{0}) &&
      (aux1 == al_at_c<8>(st)) &&
      (vk1 == al_at_c<5>(st)) &&
      (a == al_at_c<14>(st)) &&
      (b == al_at_c<15>(st)) &&
      (rsp == al_at_c<0>(st)) &&
      (flags == al_at_c<2>(st)) &&
      al_eq(fpm, al_at_c<10>(st)) &&
      al_eq(rslots, al_at_c<6>(st)) &&
      al_eq(cm, al_at_c<16>(st)) &&
      (cd1 == al_at_c<13>(st)) &&
      (amask == al_at_c<3>(st)) &&
      (r12b == al_at_c<4>(st)) &&
      (nfx1 == al_at_c<9>(st)) &&
      (nslots == al_at_c<1>(st)) &&
      al_eq(soffs, al_at_c<7>(st)) &&
      al_eq(ub1, al_at_c<11>(st)) &&
      (um1 == al_at_c<12>(st)) &&
      (ce == al_at_c<17>(st))) {
      return st;
    } else {
      return std::vector<AlVal>{
        rsp,
        nslots,
        flags,
        amask,
        r12b,
        vk1,
        rslots,
        soffs,
        aux1,
        nfx1,
        fpm,
        ub1,
        um1,
        cd1,
        a,
        b,
        cm,
        ce,
      };
    }
  }
}

/// xav-amir-mk-stf over the stage fields of a state `nst` (a stage that kept `st` or built `nst` with xav-amir-mk-st),
/// reusing `st` when nothing changed.
[[nodiscard]] XaiAmirSt xav_amir_st_fin(std::vector<AlVal> ins, auto prev_ins, XaiAmirSt st, int64_t sw, XaiStrIntMap l2b, XaiStrSet code_lbls, XaiAmirSt nst) {
  return xav_amir_mk_stf(
    ins,
    prev_ins,
    st,
    (sw & int64_t{-17179869185LL}),
    l2b,
    code_lbls,
    al_at_c<0>(nst),
    al_at_c<1>(nst),
    al_at_c<2>(nst),
    al_at_c<3>(nst),
    al_at_c<4>(nst),
    al_at_c<5>(nst),
    al_at_c<6>(nst),
    al_at_c<7>(nst),
    al_at_c<8>(nst),
    al_at_c<9>(nst),
    al_at_c<10>(nst),
    al_at_c<11>(nst),
    al_at_c<12>(nst),
    al_at_c<13>(nst)
  );
}

/// Compute updated `fpm` across one instruction, bypassing all 5 provenance/label helpers in O(1) when `fpm` is empty
/// but for key 40 and `ins` cannot introduce a frame, TC, code-label, or no-heap-regs entry.
// local
[[nodiscard]] XaiFpMap xav_amir_step_fpm_fast(std::vector<AlVal> ins, auto prev_ins, int64_t rsp, bool framed, XaiFpMap fpm, XaiStrIntMap l2b, int64_t rmask, int64_t wmask, XaiStrSet code_lbls, int64_t nhr_cs3) {
  const auto op = al_head(ins);
  if (al_truthy(xav_fpm_bare_p(fpm)) &&
    (nhr_cs3 == int64_t{0}) &&
    (!((op == int64_t{15}) ||
      (op == int64_t{16}) ||
      (op == int64_t{53}) ||
      (op == int64_t{70}) ||
      (op == int64_t{76}) ||
      (op == int64_t{148}) ||
      ((op == int64_t{1}) &&
        al_truthy([&]() -> AlVal {
          const auto s = xav_i2(ins);
          return ((s == int64_t{4}) || (s == int64_t{5}));
        }())) ||
      ((op == int64_t{14}) &&
        al_truthy([&]() -> AlVal {
          const auto b = xav_i2(ins);
          return ((b == int64_t{4}) || (b == int64_t{5}));
        }())) ||
      ((!(wmask == int64_t{0})) && (!((rmask & int64_t{48}) == int64_t{0})))))) {
    return fpm;
  } else {
    const auto fpm0 = xav_amir_llbl_step(
      ins,
      prev_ins,
      fpm,
      xav_amir_cstack_step(
        ins,
        fpm,
        xav_amir_cslot_fill_step(
          ins,
          prev_ins,
          rsp,
          fpm,
          xav_step_fpm(ins, rsp, framed, xav_amir_pair_fpm(ins, prev_ins, fpm), rmask, wmask)
        )
      ),
      l2b,
      rmask,
      wmask,
      code_lbls
    );
    if (!(nhr_cs3 == int64_t{0})) {
      return al_put(fpm0, int64_t{39}, nhr_cs3);
    } else if ((al_len(fpm0) > int64_t{0}) && al_has(fpm0, int64_t{39})) {
      return al_del(fpm0, int64_t{39});
    } else {
      return fpm0;
    }
  }
}

/// True when a register of an XMM SIB load (196 / 197 / 210; base `b`, index `i`) carries a frame, thread-context or local
/// code label mark: the load, at an offset no pass can bound, could move a protected word into an XMM register, which
/// no mark follows (op 95's XMM escape checks, for an unknown offset).
[[nodiscard]] bool xav_amir_xidx_taint_p(XaiFpMap fpm, int64_t rsp, bool framed, int64_t b, int64_t i) {
  return ((!(al_is_null(xav_fp_base_ea(b, rsp, framed, fpm)))) ||
    (!(al_is_null(xav_fp_base_ea(i, rsp, framed, fpm)))) ||
    (!(al_is_null(xav_fpm_tc_prov(fpm, b)))) ||
    (!(al_is_null(xav_fpm_tc_prov(fpm, i)))) ||
    al_truthy(xav_amir_llbl_reg_p(fpm, b)) ||
    al_truthy(xav_amir_llbl_reg_p(fpm, i)));
}

/// Return incoming Tier-2 stack-argument byte count for `fn-name` from `rt-tbls` slot 15 (0 when absent).
// local
[[nodiscard]] int64_t xav_amir_fn_t2_in_b(AlVal rt_tbls, std::string fn_name) {
  if (al_is_vec(rt_tbls) && (al_len(rt_tbls) >= int64_t{22})) {
    return al_at_c<20>(rt_tbls);
  } else {
    const auto m = xav_rt_tbl(rt_tbls, int64_t{15}, nullptr);
    if ((!al_is_null(m)) && al_has(m, fn_name)) {
      return al_narrow<int64_t>(al_get(m, fn_name));
    } else {
      return int64_t{0};
    }
  }
}

/// True when load `ins` (GPR, XMM or SIB; `mkind`, `base`, `disp`, `width` from xav-amir-mem-info) may read a saved
/// frame link, a stack address that no frame map follows: the own saved rbp `[entry-8, entry)` while rbp is saved, any
/// word of the caller's frame above the return address outside the verified `[8, 8 + t2-in-b)` Tier-2 incoming
/// stack-argument window (it holds the caller's saved rbp, and a runtime caller's frame may hold any stack address), or
/// either through a frame address of unknown offset or a SIB frame base or index.
// local
[[nodiscard]] bool xav_amir_link_load_p(std::vector<AlVal> ins, int64_t mkind, int64_t base, int64_t disp, int64_t width, int64_t rsp, bool framed, bool rbp_saved, XaiFpMap fpm, int64_t t2_in_b) {
  if (mkind == int64_t{6}) {
    return ((!(al_is_null(xav_fp_base_ea(base, rsp, framed, fpm)))) ||
      (!(al_is_null(xav_fp_base_ea(xav_i3(ins), rsp, framed, fpm)))));
  } else if (!((mkind == int64_t{1}) || (mkind == int64_t{2}))) {
    return false;
  } else {
    const auto be = xav_fp_base_ea(base, rsp, framed, fpm);
    if (al_is_null(be)) {
      return false;
    } else if (!al_is_int(be)) {
      return true;
    } else {
      const auto lo = al_fx_add(be, disp);
      const auto hi = al_fx_add(lo, width);
      return (((hi > int64_t{8}) && ((lo < int64_t{8}) || (hi > al_fx_add(int64_t{8}, t2_in_b)))) ||
        (rbp_saved && (lo < int64_t{0}) && (hi > int64_t{-8})));
    }
  }
}

/// Frame map after `ins` (`f`, from xav-amir-step-fpm-inline) with the frame-link taint: a GPR load or GPR SIB load that
/// may read a saved frame link (xav-amir-link-load-p) makes its destination a frame address of unknown offset, so the
/// loaded word can be neither written through, stored, pushed, passed, returned nor moved into an XMM register.
// local
[[nodiscard]] XaiFpMap xav_amir_link_taint_fpm(XaiFpMap f, std::vector<AlVal> ins, int64_t op, int64_t mkind, int64_t base, int64_t disp, int64_t width, int64_t rsp, bool framed, bool rbp_saved, XaiFpMap fpm, int64_t t2_in_b) {
  if (((mkind == int64_t{1}) ||
      ((mkind == int64_t{6}) &&
        (!((op == int64_t{196}) || (op == int64_t{197}) || (op == int64_t{210}))))) &&
    (!(xav_i1(ins) == int64_t{4})) &&
    (!(xav_i1(ins) == int64_t{5})) &&
    xav_amir_link_load_p(
      ins,
      mkind,
      base,
      disp,
      width,
      rsp,
      framed,
      rbp_saved,
      fpm,
      t2_in_b
    )) {
    return al_put(f, xav_i1(ins), al_sym("raw"));
  } else {
    return f;
  }
}

/// Step one AIR MIR instruction, enforcing CFG, stack balance and R1-R4 invariants: (values ok post-state err), the
/// post-state complete (local code label demotion, and the unsigned bounds and closure CFI words when `need` bits 0
/// and 1 ask for them, all folded into one allocation by xav-amir-mk-stf).
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_amir_step_inst(std::vector<AlVal> ins, auto prev_ins, int64_t prev_vk, int64_t prev_aux, int64_t prev_nfx, XaiAmirSt st, std::string fn_name, int64_t idx, auto meta_ngc, bool is_jtbl_last, XaiStrIntMap l2b, AlVal rt_tbls, XaiStrSet code_lbls, int64_t need) {
  if ((!((al_at_c<13>(st) & int64_t{144115188075855872LL}) == int64_t{0})) &&
    al_truthy([&]() -> AlVal {
      const auto op0 = al_head(ins);
      return ((op0 == int64_t{5}) ||
        (op0 == int64_t{6}) ||
        (op0 == int64_t{76}) ||
        (op0 == int64_t{140}));
    }()) &&
    al_truthy([&]() -> AlVal {
      const auto cc0 = xav_i1(ins);
      return (!(al_equal(cc0, "b") || al_equal(cc0, "ae")));
    }())) {
    return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": condition code '", al_str(xav_i1(ins)), "' reads non-CF flag after bt-rr (op 263)"));
  } else {
    const auto op = al_head(ins);
    const auto rsp = al_at_c<0>(st);
    const auto nslots = al_at_c<1>(st);
    const auto flags = al_at_c<2>(st);
    const auto rslots = al_at_c<6>(st);
    const auto soffs = al_at_c<7>(st);
    const auto fpm = al_at_c<10>(st);
    const auto framed = xav_flag_pm(flags, int64_t{1});
    const auto has_pushi = xav_flag_pm(flags, int64_t{2});
    const auto rbp_saved = xav_flag_pm(flags, int64_t{4});
    const auto [rmask, wmask, _xrm, _xwm] = xav_amir_rw_masks(ins);
    const auto [mkind, base, disp, width] = xav_amir_mem_info(ins);
    const auto sw = (((rmask & int64_t{65535}) | al_shl((wmask & int64_t{65535}), int64_t{16})) | (al_shl((need & int64_t{3}), int64_t{32}) | int64_t{17179869184LL}));
    const auto is_wr = ((mkind == int64_t{3}) || (mkind == int64_t{4}) || (mkind == int64_t{5}));
    const auto is_flt = (mkind == int64_t{5});
    const auto is_sib_wr = (mkind == int64_t{7});
    const auto is_bd = ((mkind >= int64_t{1}) && (mkind <= int64_t{5}));
    const auto be = al_if((al_truthy(is_bd) || al_truthy(is_sib_wr)), [&]() { return xav_fp_base_ea(base, rsp, framed, fpm); }, [&]() { return nullptr; });
    const auto fb = al_is_int(be);
    const auto fea = al_if(al_truthy(fb), [&]() { return al_fx_add(be, disp); }, [&]() { return int64_t{0}; });
    const auto rbp_off = al_fx_add(fea, int64_t{8});
    const auto rbp_end = al_fx_add(rbp_off, width);
    const auto gc_lo = al_fx_mul(int64_t{-8}, al_fx_add(nslots, int64_t{1}));
    const auto nhi = al_if((xav_hi(flags) > nslots), [&]() { return xav_hi(flags); }, [&]() { return nslots; });
    const auto gc_hi = al_fx_mul(int64_t{-8}, al_fx_add(nhi, int64_t{1}));
    const auto is_uncounted_cs_save = al_and(
      framed,
      [&]() -> AlVal {
        return al_and(
          has_pushi,
          [&]() -> AlVal {
            return al_and(
              (nslots == int64_t{0}),
              [&]() -> AlVal {
                return al_and(
                  (op == int64_t{3}),
                  [&]() -> AlVal {
                    return al_and(
                      (base == int64_t{5}),
                      [&]() -> AlVal {
                        return al_and(
                          (disp < int64_t{0}),
                          [&]() -> AlVal {
                            return [&]() -> AlVal {
                              const auto sreg = xav_i3(ins);
                              return (((!(xav_amir_cs_saved_bit(sreg) == int64_t{0})) &&
                                  (!(al_truthy(xav_flag_pm(flags, xav_amir_cs_saved_bit(sreg))))) &&
                                  (!(al_truthy(xav_flag_pm(flags, xav_amir_cs_dirty_bit(sreg)))))) ||
                                (((sreg == int64_t{12}) || (sreg == int64_t{13})) &&
                                  (disp == xav_amir_nhr_exp_off(fpm, sreg)) &&
                                  (!(disp == int64_t{0})) &&
                                  (!(al_truthy(xav_amir_nhr_saved_p(fpm, sreg)))) &&
                                  (!(al_truthy(xav_amir_nhr_reg_dirty_p(fpm, sreg))))));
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
    if ((op == int64_t{46}) ||
      (op == int64_t{47}) ||
      (op == int64_t{48}) ||
      (op == int64_t{49}) ||
      (op == int64_t{50})) {
      return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": data pseudo-op ", al_str(op), " reached by control flow"));
    } else if ((op == int64_t{142}) && al_eq(xav_i1(ins), int64_t{5}) && al_eq(xav_i2(ins), int64_t{-8})) {
      const auto [cok, cst, cerr] = xav_amir_count_store(ins, st, fn_name, idx);
      if (al_truthy(cok)) {
        return std::make_tuple(true, xav_amir_st_fin(ins, prev_ins, st, sw, l2b, code_lbls, cst), nullptr);
      } else {
        return std::make_tuple(nullptr, cst, cerr);
      }
    } else if (al_truthy(xav_flag_pm(flags, int64_t{1024})) &&
      al_truthy(framed) &&
      ((mkind == int64_t{1}) ||
        (mkind == int64_t{2}) ||
        (op == int64_t{72}) ||
        (op == int64_t{73}) ||
        (op == int64_t{74})) &&
      al_truthy(fb) &&
      (meta_ngc > int64_t{0}) &&
      al_truthy(xav_amir_uninit_gc_read_p(rslots, rbp_off, width, meta_ngc))) {
      return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": read of a GC slot never written or left unscanned across a GC call"));
    } else if (al_truthy(xav_flag_pm(flags, int64_t{1024})) &&
      al_truthy(framed) &&
      (op == int64_t{19}) &&
      (meta_ngc > int64_t{0}) &&
      al_truthy(xav_amir_uninit_gc_read_p(rslots, al_fx_add(rsp, int64_t{8}), int64_t{8}, meta_ngc))) {
      return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": read of a GC slot never written or left unscanned across a GC call"));
    } else if (al_truthy(xav_flag_pm(flags, int64_t{1024})) &&
      al_truthy(framed) &&
      (meta_ngc > int64_t{0}) &&
      (!(al_is_null(xav_amir_uncounted_gc_addr_off(ins, rsp, framed, fpm, meta_ngc, gc_lo))))) {
      const auto loff = xav_amir_uncounted_gc_addr_off(ins, rsp, framed, fpm, meta_ngc, gc_lo);
      return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": address of GC slot [rbp", al_str(loff), "] escapes outside the counted window (nslots=", al_str(nslots), ")"));
    } else if ((mkind == int64_t{2}) &&
      (al_len(fpm) > int64_t{0}) &&
      al_truthy(xav_fpm_tc_stack_load_p(fpm, base, disp, width))) {
      return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": frame-derived address escapes into an XMM register"));
    } else if ((mkind == int64_t{2}) &&
      (al_len(fpm) > int64_t{0}) &&
      al_truthy(xav_fpm_tc_ptr_load_p(fpm, base, disp, width))) {
      return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": thread-context address escapes into an XMM register"));
    } else if ((mkind == int64_t{2}) &&
      (al_len(fpm) > int64_t{0}) &&
      (al_truthy(xav_amir_llbl_reg_p(fpm, base)) ||
        al_truthy(xav_tc_handler_load_p(xav_fpm_tc_prov(fpm, base), disp, width)))) {
      return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": local code label escapes into an XMM register"));
    } else if (((op == int64_t{196}) || (op == int64_t{197}) || (op == int64_t{210})) &&
      xav_amir_xidx_taint_p(fpm, rsp, al_truthy(framed), xav_i2(ins), xav_i3(ins))) {
      return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": frame, thread-context or code-label word escapes into an XMM register"));
    } else if (al_truthy(is_sib_wr) && (!al_is_null(be))) {
      return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": forbidden SIB store via ", xav_reg_name(base)));
    } else if (al_truthy(is_sib_wr) && (!(al_is_null(xav_fp_base_ea(xav_i2(ins), rsp, framed, fpm))))) {
      return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": forbidden SIB store with frame-derived index"));
    } else if (al_truthy(is_bd) && (!al_truthy(framed)) && al_truthy(fb) && (fea < rsp)) {
      return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": unframed access [", xav_reg_name(base), "+", al_str(disp), "] below rsp"));
    } else if (al_truthy(is_bd) &&
      (!al_truthy(framed)) &&
      al_truthy(is_wr) &&
      al_truthy(fb) &&
      al_truthy((al_truthy(rbp_saved) ? (al_fx_add(fea, width) > int64_t{-8}) : (al_fx_add(fea, width) > int64_t{0})))) {
      return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": unframed write overlaps saved rbp/caller frame"));
    } else if (al_truthy(is_bd) && (!al_truthy(framed)) && al_truthy(is_wr) && (base == int64_t{5})) {
      return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": unframed write through caller [rbp+", al_str(disp), "]"));
    } else if (al_truthy(is_bd) &&
      (!al_truthy(framed)) &&
      al_truthy(is_wr) &&
      al_truthy(fb) &&
      (!al_is_null(soffs)) &&
      al_truthy(xav_amir_soffs_overlap_p(soffs, fea, al_fx_add(fea, width)))) {
      return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": R3/R4 write overwrites saved callee-saved register slot"));
    } else if (al_truthy(is_bd) &&
      (!al_truthy(framed)) &&
      ((mkind == int64_t{1}) || (mkind == int64_t{2})) &&
      al_truthy(fb) &&
      (!al_is_null(soffs)) &&
      al_truthy(xav_amir_soffs_r1213_overlap_p(soffs, fea, al_fx_add(fea, width)))) {
      return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": R4 violation: unframed read of saved heap-register slot"));
    } else if (((mkind == int64_t{1}) || (mkind == int64_t{2}) || (mkind == int64_t{6})) &&
      (!(al_equal(xav_amir_nhr_stack_read_err(
        ins,
        mkind,
        base,
        disp,
        width,
        be,
        rsp,
        al_truthy(framed),
        al_truthy(rbp_saved),
        soffs,
        fpm,
        rt_tbls,
        fn_name
      ), "")))) {
      return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": ", xav_amir_nhr_stack_read_err(
        ins,
        mkind,
        base,
        disp,
        width,
        be,
        rsp,
        al_truthy(framed),
        al_truthy(rbp_saved),
        soffs,
        fpm,
        rt_tbls,
        fn_name
      )));
    } else if (al_truthy(is_wr) && al_eq(be, al_sym("raw"))) {
      return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": store through frame-derived address of unknown offset"));
    } else if (al_truthy(is_bd) && al_truthy(framed) && al_truthy(fb) && (fea < rsp)) {
      return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": frame access below current rsp"));
    } else if (al_truthy(is_bd) &&
      al_truthy(framed) &&
      al_truthy(is_wr) &&
      al_truthy(fb) &&
      (rbp_end > int64_t{-8})) {
      return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": R3/R4 write overlaps protected frame header/retaddr [rbp-8..+inf)"));
    } else if (al_truthy(is_bd) &&
      al_truthy(framed) &&
      al_truthy(is_wr) &&
      al_truthy(fb) &&
      (!al_truthy(is_uncounted_cs_save)) &&
      al_truthy(xav_amir_soffs_overlap_p(soffs, rbp_off, rbp_end))) {
      return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": R3/R4 write overwrites saved callee-saved register slot"));
    } else if (al_truthy(is_bd) &&
      al_truthy(framed) &&
      al_truthy(has_pushi) &&
      al_truthy(is_flt) &&
      al_truthy(fb) &&
      (nhi > int64_t{0}) &&
      (rbp_off < int64_t{-8}) &&
      (rbp_end > gc_hi)) {
      return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": R2 violation: unboxed float/SIMD write overlaps GC-root slots"));
    } else if ((mkind == int64_t{2}) &&
      xav_amir_link_load_p(
        ins,
        mkind,
        base,
        disp,
        width,
        rsp,
        al_truthy(framed),
        al_truthy(rbp_saved),
        fpm,
        xav_amir_fn_t2_in_b(rt_tbls, fn_name)
      )) {
      return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": saved frame link escapes into an XMM register"));
    } else {
      return xav_amir_step_regs(
        ins,
        prev_ins,
        prev_vk,
        prev_aux,
        prev_nfx,
        st,
        fn_name,
        idx,
        meta_ngc,
        is_jtbl_last,
        l2b,
        rt_tbls,
        code_lbls,
        rmask,
        wmask,
        (mkind | (al_shl(base, int64_t{4}) | (al_shl(width, int64_t{10}) | (al_truthy(is_uncounted_cs_save) ? int64_t{65536} : int64_t{0})))),
        disp,
        be,
        sw
      );
    }
  }
}

/// Lazy escape/TC/label/root-word check stage returning `""` on pass or the exact diagnostic suffix.
// local
[[nodiscard]] std::string xav_amir_step_regs_err(std::vector<AlVal> ins, auto prev_ins, XaiAmirSt st, XaiStrIntMap l2b, int64_t mkind, int64_t base, int64_t disp, int64_t width, auto be, bool raw_mv_p) {
  const auto op = al_head(ins);
  const auto rsp = al_at_c<0>(st);
  const auto framed = xav_flag_pm(al_at_c<2>(st), int64_t{1});
  const auto vk = al_at_c<5>(st);
  const auto fpm = al_at_c<10>(st);
  const auto fpm_ne = (!al_truthy(xav_fpm_bare_p(fpm)));
  const auto is_bd = ((mkind >= int64_t{1}) && (mkind <= int64_t{5}));
  const auto is_wr = ((mkind == int64_t{3}) || (mkind == int64_t{4}) || (mkind == int64_t{5}));
  const auto is_sib_wr = (mkind == int64_t{7});
  const auto esc_err = xav_amir_escape_err(ins, rsp, framed, fpm);
  if (!(al_equal(esc_err, ""))) {
    return esc_err;
  } else if (al_truthy(fpm_ne) && (!(al_equal(xav_amir_tc_escape_err(ins, fpm), "")))) {
    return xav_amir_tc_escape_err(ins, fpm);
  } else if (al_truthy(fpm_ne) &&
    al_truthy(is_bd) &&
    al_truthy(is_wr) &&
    (!(al_equal(xav_amir_tc_write_err(ins, base, disp, width, fpm, xav_amir_hlbl_p(ins, prev_ins, l2b)), "")))) {
    return xav_amir_tc_write_err(ins, base, disp, width, fpm, xav_amir_hlbl_p(ins, prev_ins, l2b));
  } else if (raw_mv_p &&
    al_truthy(fpm_ne) &&
    al_truthy(is_bd) &&
    al_truthy(is_wr) &&
    al_truthy([&]() -> AlVal {
      const auto tcbp = xav_fpm_tc_prov(fpm, base);
      return (al_is_pair(tcbp) &&
        al_eq(al_head(tcbp), al_sym("tcb")) &&
        al_is_int(al_tail(tcbp)) &&
        al_is_int(disp) &&
        (disp >= int64_t{-1000000000}) &&
        (disp <= int64_t{1000000000}) &&
        (al_fx_add(al_tail(tcbp), disp) < int64_t{264}) &&
        (al_fx_add(al_fx_add(al_tail(tcbp), disp), width) > int64_t{216}));
    }())) {
    return "raw-mv function must not write TC mv-count/mv-marker/mv-roots (216..263) through gs:[0]";
  } else if (al_truthy(fpm_ne) &&
    al_truthy(is_sib_wr) &&
    ((!(al_is_null(xav_fpm_tc_prov(fpm, base)))) ||
      (!(al_is_null(xav_fpm_tc_prov(fpm, xav_i2(ins))))))) {
    return "forbidden SIB store into the thread context";
  } else if (!(al_equal(xav_amir_implicit_mem_err(ins, fpm), ""))) {
    return xav_amir_implicit_mem_err(ins, fpm);
  } else if ((al_truthy(fpm_ne) && al_truthy(is_wr) && al_truthy(xav_amir_llbl_reg_p(fpm, base))) ||
    (al_truthy(fpm_ne) &&
      al_truthy(is_sib_wr) &&
      (al_truthy(xav_amir_llbl_reg_p(fpm, base)) ||
        al_truthy(xav_amir_llbl_reg_p(fpm, xav_i2(ins))))) ||
    ((op == int64_t{17}) && al_truthy(xav_amir_code_ref_p(xav_i1(ins), l2b)))) {
    return "store through a local code label or jump-table address";
  } else if (al_truthy(fpm_ne) &&
    ((al_truthy(is_wr) && al_truthy(xav_amir_elbl_reg_p(fpm, base))) ||
      (al_truthy(is_sib_wr) &&
        (al_truthy(xav_amir_elbl_reg_p(fpm, base)) ||
          al_truthy(xav_amir_elbl_reg_p(fpm, xav_i2(ins))))))) {
    return "store through a rip-relative label address";
  } else if (al_truthy(fpm_ne) &&
    ((((mkind == int64_t{1}) || (mkind == int64_t{2})) &&
        al_truthy(xav_amir_elbl_reg_p(fpm, base))) ||
      ((mkind == int64_t{6}) &&
        (al_truthy(xav_amir_elbl_reg_p(fpm, base)) ||
          al_truthy(xav_amir_elbl_reg_p(fpm, xav_i3(ins))))))) {
    return "load through a rip-relative label address";
  } else if (al_truthy(fpm_ne) && (!(al_equal(xav_amir_llbl_escape_err(ins, prev_ins, fpm, l2b), "")))) {
    return xav_amir_llbl_escape_err(ins, prev_ins, fpm, l2b);
  } else if (al_truthy(fpm_ne) &&
    al_truthy([&]() -> AlVal {
      const auto tcbp = al_if((al_truthy(is_bd) && al_truthy(is_wr)), [&]() { return xav_fpm_tc_prov(fpm, base); }, [&]() { return nullptr; });
      return (!(al_equal(xav_amir_elbl_escape_err(ins, be, tcbp, fpm), "")));
    }())) {
    return xav_amir_elbl_escape_err(
      ins,
      be,
      al_if((al_truthy(is_bd) && al_truthy(is_wr)), [&]() { return xav_fpm_tc_prov(fpm, base); }, [&]() { return nullptr; }),
      fpm
    );
  } else if ((op == int64_t{71}) || (op == int64_t{150})) {
    return xav_amir_root_word_store_err(ins, xav_i1(ins), int64_t{8}, vk);
  } else if (al_truthy(fpm_ne) &&
    al_truthy(is_bd) &&
    al_truthy(is_wr) &&
    al_truthy([&]() -> AlVal {
      const auto tcbp = xav_fpm_tc_prov(fpm, base);
      return (al_is_pair(tcbp) &&
        al_eq(al_head(tcbp), al_sym("tcb")) &&
        al_is_int(al_tail(tcbp)) &&
        al_is_int(disp) &&
        (disp >= int64_t{-1000000000}) &&
        (disp <= int64_t{1000000000}));
    }())) {
    return xav_amir_root_word_store_err(
      ins,
      al_fx_add(al_tail(xav_fpm_tc_prov(fpm, base)), disp),
      width,
      vk
    );
  } else {
    return "";
  }
}

/// Path-sensitive read guard for `r12`/`r13` inside `mir-nhr` functions: reading `r12` or `r13` is allowed ONLY
/// in its own save instruction (framed `[rbp-k]` store or compact `push`) or after it has been both saved and
/// written (`dirty == 1`), blocking dead-block push/pop and unsaved/pre-init `r12`/`r13` observation.
// local
[[nodiscard]] bool xav_amir_nhr_read_ok_p(std::vector<AlVal> ins, auto prev_ins, int64_t op, int64_t r, bool framed, bool rbp_saved, int64_t meta_ngc, int64_t flags, XaiFpMap fpm, auto soffs, bool is_uncounted_cs_save) {
  return ((is_uncounted_cs_save && (xav_i3(ins) == r)) ||
    ((op == int64_t{18}) &&
      (xav_i1(ins) == r) &&
      xav_amir_compact_push_cs_p(r, framed, rbp_saved, meta_ngc, flags, fpm, soffs, true)) ||
    ((op == int64_t{140}) && (xav_i2(ins) == r) && al_truthy(xav_amir_nhr_saved_p(fpm, r))) ||
    (al_truthy(xav_amir_setcc_zext_p(ins, prev_ins)) &&
      (xav_i1(ins) == r) &&
      al_truthy(xav_amir_nhr_saved_p(fpm, r))) ||
    (((op == int64_t{78}) || (op == int64_t{139})) &&
      (xav_i1(ins) == r) &&
      (!(xav_i2(ins) == r)) &&
      al_truthy(xav_amir_nhr_saved_p(fpm, r))) ||
    (al_truthy(xav_amir_bsx_cmove_p(ins, prev_ins)) &&
      (xav_i2(ins) == r) &&
      al_truthy(xav_amir_nhr_saved_p(fpm, r))) ||
    (al_truthy(xav_amir_nhr_saved_p(fpm, r)) &&
      al_truthy(xav_amir_nhr_reg_dirty_p(fpm, r)) &&
      (!(al_truthy(xav_amir_nhr_reg_partial_p(fpm, r))))));
}

/// Path-sensitive read guard for `r12`/`r13` inside `mir-nhr` functions: reading `r12` or `r13` is allowed ONLY
/// in its own save instruction, a saved `setcc` (`op 140`, writes bits 0..7 from flags) or its immediately following
/// same-block `movzx-rb` (`op 141`), or after it has been both saved and fully 64-bit written on EVERY path since the
/// save or the last reload from its slot (`dirty == 1, partial == 0`; the caller-bits flag unions at joins).
// local
[[nodiscard]] std::string xav_amir_nhr_read_err(std::vector<AlVal> ins, auto prev_ins, XaiAmirSt st, std::string fn_name, int64_t idx, auto meta_ngc, AlVal rt_tbls, int64_t rmask, bool is_uncounted_cs_save) {
  if (((rmask & int64_t{12288}) == int64_t{0}) ||
    (!(al_truthy(xav_rt_in_nhr_p(rt_tbls, fn_name))))) {
    return "";
  } else {
    const auto op = al_head(ins);
    const auto flags = al_at_c<2>(st);
    const auto framed = xav_flag_pm(flags, int64_t{1});
    const auto rbp_saved = xav_flag_pm(flags, int64_t{4});
    const auto fpm = al_at_c<10>(st);
    const auto soffs = al_at_c<7>(st);
    const auto bad12 = ((!((rmask & int64_t{4096}) == int64_t{0})) &&
      (!(xav_amir_nhr_read_ok_p(
        ins,
        prev_ins,
        op,
        int64_t{12},
        al_truthy(framed),
        al_truthy(rbp_saved),
        al_narrow<int64_t>(meta_ngc),
        flags,
        fpm,
        soffs,
        is_uncounted_cs_save
      ))));
    const auto bad13 = ((!((rmask & int64_t{8192}) == int64_t{0})) &&
      (!(xav_amir_nhr_read_ok_p(
        ins,
        prev_ins,
        op,
        int64_t{13},
        al_truthy(framed),
        al_truthy(rbp_saved),
        al_narrow<int64_t>(meta_ngc),
        flags,
        fpm,
        soffs,
        is_uncounted_cs_save
      ))));
    if (al_truthy(bad12)) {
      return al_cat(fn_name, "@", al_str(idx), ": R4 violation: read of unsaved/uninitialized heap reg r12 in no-heap-regs function");
    } else if (al_truthy(bad13)) {
      return al_cat(fn_name, "@", al_str(idx), ": R4 violation: read of unsaved/uninitialized heap reg r13 in no-heap-regs function");
    } else {
      return "";
    }
  }
}

/// R4 stack-read guard of a no-heap-regs (mir-nhr) function: its live r12/r13 save slots hold the caller's heap
/// registers and the frame above its return address may hold a borrowing caller's slots, so a load of any width (GPR
/// or XMM) that may read either is refused: at a known frame offset (through rbp, rsp or a frame copy) that touches
/// the caller's frame outside the verified Tier-2 incoming stack-argument window `[8, 8 + t2-in-b)` (the arguments
/// the caller stored, xav-amir-fn-t2-in-b), its saved rbp (the caller's frame address, which no frame map follows) or
/// a live slot, through a frame address of unknown offset, or at a SIB address with a frame base or index. Only the
/// exact restore `(2 12|13 5 <own slot>)` may load a slot (it sets the caller-bits flag, xav-amir-nhr-step-cs). "" or
/// why.
// local
[[nodiscard]] std::string xav_amir_nhr_stack_read_err(std::vector<AlVal> ins, int64_t mkind, int64_t base, int64_t disp, int64_t width, auto be, int64_t rsp, bool framed, bool rbp_saved, auto soffs, XaiFpMap fpm, AlVal rt_tbls, std::string fn_name) {
  const auto sib = (mkind == int64_t{6});
  if (al_truthy([&]() -> AlVal {
      if (al_truthy(sib)) {
        return (al_is_null(xav_fp_base_ea(base, rsp, framed, fpm)) &&
          al_is_null(xav_fp_base_ea(xav_i3(ins), rsp, framed, fpm)));
      } else {
        return al_is_null(be);
      }
    }()) ||
    (!(al_truthy(xav_rt_in_nhr_p(rt_tbls, fn_name))))) {
    return "";
  } else if (al_truthy(sib)) {
    return "R4 violation: SIB load through a frame register in no-heap-regs function";
  } else if (!al_is_int(be)) {
    return "R4 violation: load through a frame address of unknown offset in no-heap-regs function";
  } else {
    const auto fea = al_fx_add(be, disp);
    const auto lo = al_if(framed, [&]() { return al_fx_add(fea, int64_t{8}); }, [&]() { return fea; });
    if ((al_fx_add(fea, width) > int64_t{8}) &&
      ((fea < int64_t{8}) ||
        (al_fx_add(fea, width) > al_fx_add(int64_t{8}, xav_amir_fn_t2_in_b(rt_tbls, fn_name))))) {
      return "R4 violation: no-heap-regs function reads its caller's frame";
    } else if (al_truthy(xav_amir_soffs_r1213_overlap_p(soffs, lo, al_fx_add(lo, width))) &&
      (!((al_head(ins) == int64_t{2}) &&
        (base == int64_t{5}) &&
        al_truthy([&]() -> AlVal {
          const auto d = xav_i1(ins);
          return (((d == int64_t{12}) && (disp == al_at_c<1>(soffs))) ||
            ((d == int64_t{13}) && (disp == al_at_c<2>(soffs))));
        }()))) &&
      (!(xav_amir_nhr_lane_load_p(ins, soffs, lo)))) {
      return "R4 violation: read of saved heap-register slot in no-heap-regs function";
    } else if (rbp_saved && (fea < int64_t{0}) && (al_fx_add(fea, width) > int64_t{-8})) {
      return "R4 violation: no-heap-regs function reads its saved rbp";
    } else {
      return "";
    }
  }
}

/// True when GPR qword load `ins` at slot-relative `lo` reaches a live r12/r13 save slot (`soffs`) only past its first
/// byte, the shape of the x64 v.extract-mem lane over-read: xav-amir-stack-read-err then admits it only when the next
/// `shl` discards every slot byte (xav-amir-nhr-slot-lane-err).
// local
[[nodiscard]] bool xav_amir_nhr_lane_load_p(std::vector<AlVal> ins, auto soffs, int64_t lo) {
  return ((al_head(ins) == int64_t{2}) &&
    (!(al_truthy(xav_amir_soffs_r1213_overlap_p(soffs, lo, al_fx_add(lo, int64_t{1}))))));
}

/// "" or why GPR qword load `ins` (entry-relative `a`, index `idx` of `imap`) of no-heap-regs function `fn-name` may
/// keep a byte of a live r12/r13 save slot (state `st`, xav-amir-nhr-lane-load-p): the slot bytes must all be shifted
/// out at once by the lane idiom of xav-amir-us-shift-out-p, as the unwritten bytes of the same over-read are.
// local
[[nodiscard]] std::string xav_amir_nhr_slot_lane_err(std::vector<AlVal> ins, XaiAmirSt st, int64_t a, XaiInstVec imap, int64_t idx, AlVal rt_tbls, std::string fn_name) {
  const auto soffs = al_at_c<7>(st);
  const auto k = (al_truthy(xav_flag_pm(al_at_c<2>(st), int64_t{1})) ? int64_t{8} : int64_t{0});
  const auto in_nhr = xav_rt_in_nhr_p(rt_tbls, fn_name);
  if (al_is_null(soffs) ||
    (!al_truthy(in_nhr)) ||
    (!(xav_amir_nhr_lane_load_p(ins, soffs, al_fx_add(a, k)))) ||
    (!(al_truthy(xav_amir_soffs_r1213_overlap_p(
      soffs,
      al_fx_add(a, k),
      al_fx_add(a, al_fx_add(k, int64_t{8}))
    ))))) {
    return "";
  } else {
    const auto o12 = al_at_c<1>(soffs);
    const auto o13 = al_at_c<2>(soffs);
    const auto r12 = al_if((o12 == int64_t{0}), [&]() { return nullptr; }, [&]() { return al_cons(al_fx_sub(o12, k), al_fx_add(al_fx_sub(o12, k), int64_t{8})); });
    const auto r13 = al_if((o13 == int64_t{0}), [&]() { return nullptr; }, [&]() { return al_cons(al_fx_sub(o13, k), al_fx_add(al_fx_sub(o13, k), int64_t{8})); });
    const auto u = [&]() -> AlVal {
      if (al_is_null(r12)) {
        return al_list(r13);
      } else if (al_is_null(r13)) {
        return al_list(r12);
      } else if (al_head(r12) < al_head(r13)) {
        return al_list(r12, r13);
      } else {
        return al_list(r13, r12);
      }
    }();
    if (xav_amir_us_shift_out_p(u, a, xav_i1(ins), imap, idx)) {
      return "";
    } else {
      return "R4 violation: read of saved heap-register slot in no-heap-regs function";
    }
  }
}

/// R4 stack read guard of every function, run on `ins` (state `st` before it) once all its other checks passed
/// (xav-amir-exec-blk): "" or why it may load a stack byte that holds no value this frame stored there, such as a
/// caller's r12, r13 or rbp left in a popped save slot, a torn-down frame or a dead callee's frame. Refused: a GPR SIB
/// load through a frame register and a load through a frame address of unknown offset (either may reach below rsp), a
/// load reaching the caller's frame above the return address outside the function's verified Tier-2 incoming
/// stack-argument window `[8, 8 + t2-in-b)` (xav-amir-fn-t2-in-b of `rt-tbls`, which the caller's outgoing stores fill),
/// and a GPR or XMM load, `pop` or lock xadd / xchg / cmpxchg of a byte that `sub rsp` allocated and this frame has not
/// written since (fpm key 40). The one exemption is the lane idiom of xav-amir-us-shift-out-p, whose unwritten bytes
/// never reach anything but bits shifted out at once.
// local
[[nodiscard]] std::string xav_amir_stack_read_err(std::vector<AlVal> ins, int64_t op, XaiAmirSt st, XaiInstVec imap, int64_t idx, AlVal rt_tbls, std::string fn_name) {
  const auto [mkind, base, disp, width] = xav_amir_mem_info(ins);
  const auto rsp = al_at_c<0>(st);
  const auto framed = xav_flag_pm(al_at_c<2>(st), int64_t{1});
  const auto fpm = al_at_c<10>(st);
  const auto be = [&]() -> AlVal {
    if ((mkind == int64_t{1}) ||
      (mkind == int64_t{2}) ||
      (op == int64_t{72}) ||
      (op == int64_t{73}) ||
      (op == int64_t{74})) {
      return xav_fp_base_ea(base, rsp, framed, fpm);
    } else {
      return nullptr;
    }
  }();
  const auto a = [&]() -> AlVal {
    if (op == int64_t{19}) {
      return rsp;
    } else if (al_is_int(be)) {
      return al_fx_add(be, disp);
    } else {
      return nullptr;
    }
  }();
  const auto w = al_if((op == int64_t{19}), [&]() { return int64_t{8}; }, [&]() { return width; });
  const auto u = al_if(al_is_null(a), [&]() { return nullptr; }, [&]() { return xav_fpm_us(fpm); });
  if ((mkind == int64_t{6}) &&
    ((!(al_is_null(xav_fp_base_ea(base, rsp, framed, fpm)))) ||
      (!(al_is_null(xav_fp_base_ea(xav_i3(ins), rsp, framed, fpm)))))) {
    return "R4 violation: SIB load through a frame register";
  } else if (al_eq(be, al_sym("raw"))) {
    return "R4 violation: load through a frame address of unknown offset";
  } else if (al_is_null(a)) {
    return "";
  } else if (!(al_equal(xav_amir_nhr_slot_lane_err(ins, st, a, imap, idx, rt_tbls, fn_name), ""))) {
    return xav_amir_nhr_slot_lane_err(ins, st, a, imap, idx, rt_tbls, fn_name);
  } else if ((al_fx_add(a, w) > int64_t{8}) &&
    ((a < int64_t{8}) ||
      (al_fx_add(a, w) > al_fx_add(int64_t{8}, xav_amir_fn_t2_in_b(rt_tbls, fn_name))))) {
    return "R4 violation: load from the caller's frame above the return address";
  } else if (al_fx_add(a, w) > int64_t{8}) {
    return "";
  } else if (al_is_null(u) || (!(al_truthy(xav_us_hit_p(u, a, al_fx_add(a, w)))))) {
    return "";
  } else if ((op == int64_t{2}) && xav_amir_us_shift_out_p(u, a, xav_i1(ins), imap, idx)) {
    return "";
  } else {
    return "R4 violation: read of stack bytes this frame has not written since allocating them";
  }
}

/// True when the qword load into GPR `d` at entry_rsp-relative `a` finds unwritten bytes (set `u`) only in the bits the
/// next instruction, `shl d, s`, shifts out, and xav-amir-flags-dead-p holds after it: the x64 v.extract-mem
/// integer-lane idiom, whose 8-byte load of a high lane runs past the staged 16-byte vector.
// local
[[nodiscard]] bool xav_amir_us_shift_out_p(auto u, int64_t a, int64_t d, XaiInstVec imap, int64_t idx) {
  return ((al_fx_add(idx, int64_t{1}) < al_len(imap)) &&
    al_truthy([&]() -> AlVal {
      const auto i1 = al_at(imap, al_fx_add(idx, int64_t{1}));
      return al_and(
        (al_head(i1) == int64_t{34}),
        [&]() -> AlVal {
          return al_and(
            al_equal(xav_i1(i1), d),
            [&]() -> AlVal {
              return al_and(
                fixnump(xav_i2(i1)),
                [&]() -> AlVal {
                  return ((xav_i2(i1) <= int64_t{63}) &&
                    (xav_i2(i1) >= al_fx_sub(int64_t{64}, al_fx_mul(int64_t{8}, xav_us_first_hit(u, a, al_fx_add(a, int64_t{8}))))) &&
                    xav_amir_flags_dead_p(imap, al_fx_add(idx, int64_t{2}), int64_t{16}));
                }
              );
            }
          );
        }
      );
    }()));
}

/// True when an instruction from index `i` on (at most `n` of them) rewrites every flag (cmp, test, add, sub, and, or or
/// xor) before one reads a flag (jcc, adc, sbb, cmov, setcc) or control may leave the straight-line run (a label, jump,
/// call, ret or syscall), so neither the CF a shift took from an unwritten byte nor the OF and AF a multi-bit shift
/// leaves undefined reaches any observer.
// local
[[nodiscard]] bool xav_amir_flags_dead_p(XaiInstVec imap, int64_t i, int64_t n) {
  if ((i >= al_len(imap)) || (n <= int64_t{0})) {
    return false;
  } else {
    const auto op = al_head(al_at(imap, i));
    if (((op >= int64_t{10}) && (op <= int64_t{13})) ||
      ((op >= int64_t{22}) && (op <= int64_t{28})) ||
      ((op >= int64_t{31}) && (op <= int64_t{33}))) {
      return true;
    } else if ((op == int64_t{0}) ||
      ((op >= int64_t{5}) && (op <= int64_t{9})) ||
      (op == int64_t{21}) ||
      (op == int64_t{29}) ||
      (op == int64_t{30}) ||
      (op == int64_t{53}) ||
      (op == int64_t{59}) ||
      (op == int64_t{60}) ||
      (op == int64_t{76}) ||
      (op == int64_t{140})) {
      return false;
    } else {
      return xav_amir_flags_dead_p(imap, al_fx_add(i, int64_t{1}), al_fx_sub(n, int64_t{1}));
    }
  }
}

/// fpm key 40 of any function after `ins` (xav-fpm-us; `fpm` and `rsp` before it, `fpm1` its other keys): `sub rsp`
/// adds the bytes it allocates, a push or a store at a known frame offset (any width, partial and vector stores
/// included) removes the bytes it writes, and `pop`, `add rsp` and `mov rsp, rbp` drop the bytes they free, so a byte is
/// readable only once this frame has written it since it was last allocated (xav-amir-stack-read-err).
// local
[[nodiscard]] XaiFpMap xav_amir_us_step(std::vector<AlVal> ins, int64_t op, int64_t mkind, int64_t base, int64_t disp, int64_t width, int64_t rsp, bool framed, XaiFpMap fpm, XaiFpMap fpm1) {
  const auto u0 = xav_fpm_us(fpm);
  if (al_is_null(u0) && (!(op == int64_t{12}))) {
    return fpm1;
  } else {
    const auto k = [&]() -> AlVal {
      if (((op == int64_t{11}) || (op == int64_t{12})) &&
        (xav_i1(ins) == int64_t{4}) &&
        al_truthy(fixnump(xav_i2(ins))) &&
        (xav_i2(ins) > int64_t{0})) {
        return xav_i2(ins);
      } else {
        return int64_t{0};
      }
    }();
    const auto u1 = [&]() -> AlVal {
      if ((op == int64_t{12}) && (k > int64_t{0})) {
        return xav_us_add(u0, al_fx_sub(rsp, k), rsp, nullptr);
      } else if (al_is_null(u0)) {
        return nullptr;
      } else if ((op == int64_t{18}) || (op == int64_t{20})) {
        return xav_us_cut(u0, al_fx_sub(rsp, int64_t{8}), rsp);
      } else if (op == int64_t{19}) {
        return xav_us_drop_below(u0, al_fx_add(rsp, int64_t{8}));
      } else if ((op == int64_t{11}) && (k > int64_t{0})) {
        return xav_us_drop_below(u0, al_fx_add(rsp, k));
      } else if ((op == int64_t{1}) && (xav_i1(ins) == int64_t{4}) && (xav_i2(ins) == int64_t{5})) {
        return xav_us_drop_below(u0, int64_t{-8});
      } else if ((mkind == int64_t{3}) || (mkind == int64_t{4}) || (mkind == int64_t{5})) {
        const auto be = xav_fp_base_ea(base, rsp, framed, fpm);
        if (al_is_int(be)) {
          return xav_us_cut(u0, al_fx_add(be, disp), al_fx_add(al_fx_add(be, disp), width));
        } else {
          return u0;
        }
      } else {
        return u0;
      }
    }();
    if (al_eq(u1, u0) && al_eq(fpm1, fpm)) {
      return fpm1;
    } else {
      const auto uf = xav_fpm_us(fpm1);
      if (al_eq(u1, uf) || al_equal(u1, uf)) {
        return fpm1;
      } else {
        return xav_fpm_us_put(fpm1, u1);
      }
    }
  }
}

/// Second check stage of xav-amir-step-inst: escape, TC-write, code-label and rip-label store/load, root-word and
/// r13/r12/rbp write checks, in their original order; `mi-bits`/`disp`/`be` carry stage 1's facts with zero heap alloc.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_amir_step_regs(std::vector<AlVal> ins, auto prev_ins, int64_t prev_vk, int64_t prev_aux, int64_t prev_nfx, XaiAmirSt st, std::string fn_name, int64_t idx, auto meta_ngc, bool is_jtbl_last, XaiStrIntMap l2b, AlVal rt_tbls, XaiStrSet code_lbls, int64_t rmask, int64_t wmask, int64_t mi_bits, int64_t disp, auto be, int64_t sw) {
  const auto op = al_head(ins);
  const auto rsp = al_at_c<0>(st);
  const auto flags = al_at_c<2>(st);
  const auto amask = al_at_c<3>(st);
  const auto r12b = al_at_c<4>(st);
  const auto fpm = al_at_c<10>(st);
  const auto framed = xav_flag_pm(flags, int64_t{1});
  const auto rbp_saved = xav_flag_pm(flags, int64_t{4});
  const auto mkind = (mi_bits & int64_t{15});
  const auto base = (al_shr(mi_bits, int64_t{4}) & int64_t{15});
  const auto width = (al_shr(mi_bits, int64_t{10}) & int64_t{63});
  const auto is_uncounted_cs_save = (!((mi_bits & int64_t{65536}) == int64_t{0}));
  const auto rerr = [&]() -> AlVal {
    if (al_truthy(xav_fpm_bare_p(fpm)) &&
      (!((mkind == int64_t{3}) ||
        (mkind == int64_t{4}) ||
        (mkind == int64_t{5}) ||
        (mkind == int64_t{7}) ||
        (op == int64_t{17}) ||
        (op == int64_t{18}) ||
        (op == int64_t{53}) ||
        (op == int64_t{54}) ||
        (op == int64_t{55}) ||
        (op == int64_t{243}) ||
        (op == int64_t{244}) ||
        (op == int64_t{71}) ||
        (op == int64_t{79}) ||
        (op == int64_t{92}) ||
        (op == int64_t{150}) ||
        (op == int64_t{259})))) {
      return "";
    } else {
      return xav_amir_step_regs_err(
        ins,
        prev_ins,
        st,
        l2b,
        mkind,
        base,
        disp,
        width,
        be,
        al_truthy(xav_rt_in_raw_mv_p(rt_tbls, fn_name))
      );
    }
  }();
  const auto nhr_rerr = [&]() -> AlVal {
    if (al_equal(rerr, "")) {
      return xav_amir_nhr_read_err(
        ins,
        prev_ins,
        st,
        fn_name,
        idx,
        meta_ngc,
        rt_tbls,
        rmask,
        al_truthy(is_uncounted_cs_save)
      );
    } else {
      return "";
    }
  }();
  if (!(al_equal(rerr, ""))) {
    return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": ", rerr));
  } else if ((!(xav_cd_dead(al_at_c<13>(st)) == int64_t{0})) &&
    (!(al_equal(xav_amir_clob_dead_err(ins, mkind, base, rsp, framed, fpm, xav_cd_dead(al_at_c<13>(st))), "")))) {
    return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": ", xav_amir_clob_dead_err(ins, mkind, base, rsp, framed, fpm, xav_cd_dead(al_at_c<13>(st)))));
  } else if ((!((al_at_c<13>(st) & int64_t{1048576}) == int64_t{0})) &&
    (!(al_equal(xav_amir_clob_slot_err(ins, mkind, base, disp, width, rsp, framed, fpm, al_at_c<6>(st)), "")))) {
    return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": ", xav_amir_clob_slot_err(ins, mkind, base, disp, width, rsp, framed, fpm, al_at_c<6>(st))));
  } else if ((!((wmask & int64_t{8192}) == int64_t{0})) &&
    (!(al_truthy(xav_amir_nhr_saved_p(fpm, int64_t{13}))))) {
    return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": forbidden write to nursery limit reg r13"));
  } else if ((!((wmask & int64_t{4096}) == int64_t{0})) &&
    (!(al_truthy(xav_amir_nhr_saved_p(fpm, int64_t{12})))) &&
    (al_truthy(xav_rt_in_nhr_p(rt_tbls, fn_name)) ||
      (!(al_truthy(xav_amir_hp_r12_ok_p(ins, fpm, r12b)))))) {
    return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": unauthorized write to nursery pointer r12"));
  } else if (!(al_equal(nhr_rerr, ""))) {
    return std::make_tuple(nullptr, st, nhr_rerr);
  } else if ((!((wmask & int64_t{32}) == int64_t{0})) &&
    (!(((op == int64_t{1}) &&
        (xav_i1(ins) == int64_t{5}) &&
        (xav_i2(ins) == int64_t{4}) &&
        (!al_truthy(framed)) &&
        (rsp == int64_t{-8}) &&
        al_truthy(rbp_saved)) ||
      ((op == int64_t{19}) &&
        (xav_i1(ins) == int64_t{5}) &&
        al_truthy(rbp_saved) &&
        (rsp == int64_t{-8}))))) {
    return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": unauthorized write to frame pointer rbp"));
  } else {
    return xav_amir_step_cs(
      ins,
      prev_ins,
      prev_vk,
      prev_aux,
      prev_nfx,
      st,
      fn_name,
      idx,
      meta_ngc,
      is_jtbl_last,
      l2b,
      rt_tbls,
      code_lbls,
      rmask,
      wmask,
      mi_bits,
      disp,
      sw
    );
  }
}

/// True when `(18 r)` in an unframed `meta-ngc == 0` function saves an unsaved, clean callee-saved register `r`
/// (`rbx/r12/r13/r14/r15`) into a compact push/pop frame slot at `entry_rsp + nrsp`. Compact `r12`/`r13` pushes
/// are restricted strictly to functions proven in `mir-nhr` (`in-mir-nhr`).
// local
[[nodiscard]] bool xav_amir_compact_push_cs_p(int64_t r, bool framed, bool rbp_saved, int64_t meta_ngc, int64_t flags, XaiFpMap fpm, auto soffs, bool in_mir_nhr) {
  return ((!framed) &&
    (!rbp_saved) &&
    (meta_ngc == int64_t{0}) &&
    (xav_amir_soffs_get(soffs, r) == int64_t{0}) &&
    al_truthy([&]() -> AlVal {
      const auto csb = xav_amir_cs_saved_bit(r);
      if (!(csb == int64_t{0})) {
        return ((!(al_truthy(xav_flag_pm(flags, csb)))) &&
          (!(al_truthy(xav_flag_pm(flags, xav_amir_cs_dirty_bit(r))))));
      } else if ((r == int64_t{12}) || (r == int64_t{13})) {
        return al_and(
          in_mir_nhr,
          [&]() -> AlVal {
            return ((!(al_truthy(xav_amir_nhr_saved_p(fpm, r)))) &&
              (!(al_truthy(xav_amir_nhr_reg_dirty_p(fpm, r)))));
          }
        );
      } else {
        return nullptr;
      }
    }()));
}

/// True when `(19 r)` restores callee-saved register `r` (`rbx/r12/r13/r14/r15`) from its exact compact push/pop
/// save slot at `entry_rsp + rsp` in an unframed function.
// local
[[nodiscard]] bool xav_amir_compact_pop_cs_p(int64_t op, int64_t r, bool framed, bool rbp_saved, int64_t rsp, auto soffs) {
  return ((op == int64_t{19}) &&
    (!framed) &&
    (!rbp_saved) &&
    (!al_is_null(soffs)) &&
    al_truthy([&]() -> AlVal {
      const auto o = xav_amir_soffs_get(soffs, r);
      return ((!(o == int64_t{0})) && (o == rsp));
    }()));
}

/// Advance `fpm[39]` (no-heap-regs saved/dirty bits for `r12`/`r13`) across framed NHR saves/restores and compact
/// unframed `push/pop r12/r13`. A save or a reload from the save slot also sets the register's caller-bits flag (16 for
/// `r12`, 32 for `r13`, xav-amir-nhr-reg-partial-p): the register then holds the caller's heap register until a full
/// write clears the flag, and joins union the flags, so a path that never overwrote it keeps every read rejected.
// local
[[nodiscard]] int64_t xav_amir_nhr_step_cs(int64_t nhr_cs0, int64_t op, std::vector<AlVal> ins, auto prev_ins, bool nz_bsx_p, bool is_uncounted_cs_save, bool is_cp_push, bool is_cp_pop, int64_t rm_dst, int64_t rm_off, auto soffs, bool w12, bool w13) {
  const auto sreg = [&]() -> AlVal {
    if (is_uncounted_cs_save) {
      return xav_i3(ins);
    } else if (is_cp_push) {
      return xav_i1(ins);
    } else {
      return int64_t{-1};
    }
  }();
  const auto c1 = [&]() -> AlVal {
    if (sreg == int64_t{12}) {
      return (nhr_cs0 | int64_t{17});
    } else if (sreg == int64_t{13}) {
      return (nhr_cs0 | int64_t{34});
    } else {
      return nhr_cs0;
    }
  }();
  const auto r12_pop = al_and(is_cp_pop, [&]() -> AlVal { return (xav_i1(ins) == int64_t{12}); });
  const auto r13_pop = al_and(is_cp_pop, [&]() -> AlVal { return (xav_i1(ins) == int64_t{13}); });
  const auto r12_rm = al_and(
    (rm_dst == int64_t{12}),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto o = al_at_c<1>(soffs);
        return ((!(o == int64_t{0})) && (rm_off == o));
      }();
    }
  );
  const auto r13_rm = al_and(
    (rm_dst == int64_t{13}),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto o = al_at_c<2>(soffs);
        return ((!(o == int64_t{0})) && (rm_off == o));
      }();
    }
  );
  const auto partial_w = ((op == int64_t{140}) ||
    (((op == int64_t{78}) || (op == int64_t{139})) && (!nz_bsx_p)) ||
    ((op == int64_t{76}) && (!(al_truthy(xav_amir_bsx_cmove_p(ins, prev_ins))))));
  const auto c2 = [&]() -> AlVal {
    if (al_truthy(r12_pop)) {
      return (c1 & (int64_t{21} ^ int64_t{-1}));
    } else if (al_truthy(r12_rm)) {
      return ((c1 & (int64_t{20} ^ int64_t{-1})) | int64_t{16});
    } else if (w12 && (!((c1 & int64_t{1}) == int64_t{0}))) {
      if (al_truthy(partial_w) &&
        (((c1 & int64_t{4}) == int64_t{0}) || (!((c1 & int64_t{16}) == int64_t{0})))) {
        return (c1 | int64_t{20});
      } else {
        return ((c1 | int64_t{4}) & (int64_t{16} ^ int64_t{-1}));
      }
    } else {
      return c1;
    }
  }();
  if (al_truthy(r13_pop)) {
    return (c2 & (int64_t{42} ^ int64_t{-1}));
  } else if (al_truthy(r13_rm)) {
    return ((c2 & (int64_t{40} ^ int64_t{-1})) | int64_t{32});
  } else if (w13 && (!((c2 & int64_t{2}) == int64_t{0}))) {
    if (al_truthy(partial_w) &&
      (((c2 & int64_t{8}) == int64_t{0}) || (!((c2 & int64_t{32}) == int64_t{0})))) {
      return (c2 | int64_t{40});
    } else {
      return ((c2 | int64_t{8}) & (int64_t{32} ^ int64_t{-1}));
    }
  } else {
    return c2;
  }
}

/// Third stage of xav-amir-step-inst: rejects writes to unsaved callee-saved registers, then computes the dirty bits,
/// saved offsets, alloc/r12 masks, aux word and frame map and dispatches the opcode transfer with zero heap vecs.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_amir_step_cs(std::vector<AlVal> ins, auto prev_ins, int64_t prev_vk, int64_t prev_aux, int64_t prev_nfx, XaiAmirSt st, std::string fn_name, int64_t idx, auto meta_ngc, bool is_jtbl_last, XaiStrIntMap l2b, AlVal rt_tbls, XaiStrSet code_lbls, int64_t rmask, int64_t wmask, int64_t mi_bits, int64_t disp, int64_t sw) {
  const auto op = al_head(ins);
  const auto rsp = al_at_c<0>(st);
  const auto flags = al_at_c<2>(st);
  const auto amask = al_at_c<3>(st);
  const auto r12b = al_at_c<4>(st);
  const auto vk = al_at_c<5>(st);
  const auto rslots = al_at_c<6>(st);
  const auto soffs = al_at_c<7>(st);
  const auto aux = al_at_c<8>(st);
  const auto nfx = al_at_c<9>(st);
  const auto fpm = al_at_c<10>(st);
  const auto framed = xav_flag_pm(flags, int64_t{1});
  const auto rbp_saved = xav_flag_pm(flags, int64_t{4});
  const auto mkind = (mi_bits & int64_t{15});
  const auto base = (al_shr(mi_bits, int64_t{4}) & int64_t{15});
  const auto width = (al_shr(mi_bits, int64_t{10}) & int64_t{63});
  const auto is_bd = ((mkind >= int64_t{1}) && (mkind <= int64_t{5}));
  const auto is_wr = ((mkind == int64_t{3}) || (mkind == int64_t{4}) || (mkind == int64_t{5}));
  const auto is_uncounted_cs_save = (!((mi_bits & int64_t{65536}) == int64_t{0}));
  const auto w_cs = (wmask & int64_t{49160});
  const auto saved_cs_regs = ((al_truthy(xav_flag_pm(flags, int64_t{8})) ? int64_t{8} : int64_t{0}) | ((al_truthy(xav_flag_pm(flags, int64_t{16})) ? int64_t{16384} : int64_t{0}) | (al_truthy(xav_flag_pm(flags, int64_t{32})) ? int64_t{32768} : int64_t{0})));
  const auto unsaved_w = (w_cs & (saved_cs_regs ^ int64_t{65535}));
  if (!(unsaved_w == int64_t{0})) {
    return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": R3/R4 violation: write to unsaved callee-saved reg ", xav_reg_name(xav_first_bit_loop(unsaved_w, int64_t{0}))));
  } else {
    const auto is_rm5 = ((op == int64_t{2}) && (!al_is_null(soffs)) && (xav_i2(ins) == int64_t{5}));
    const auto rm_dst = al_if(al_truthy(is_rm5), [&]() { return xav_i1(ins); }, [&]() { return int64_t{-1}; });
    const auto rm_off = al_if(al_truthy(is_rm5), [&]() { return xav_i3(ins); }, [&]() { return int64_t{0}; });
    const auto soffs0 = al_if(al_truthy(is_uncounted_cs_save), [&]() { return xav_amir_soffs_put(soffs, xav_i3(ins), disp); }, [&]() { return soffs; });
    const auto is_rm_rest_3 = al_and(
      (al_at_c<1>(st) == int64_t{0}),
      [&]() -> AlVal {
        return al_and(
          (rm_dst == int64_t{3}),
          [&]() -> AlVal {
            return [&]() -> AlVal {
              const auto o = al_at_c<0>(soffs0);
              return ((!(o == int64_t{0})) && (rm_off == o));
            }();
          }
        );
      }
    );
    const auto soffs1 = al_if(al_truthy(is_rm_rest_3), [&]() { return xav_amir_soffs_del(soffs0, int64_t{3}); }, [&]() { return soffs0; });
    const auto in_mir_nhr = xav_rt_in_nhr_p(rt_tbls, fn_name);
    const auto fpm_bare = xav_fpm_bare_p(fpm);
    const auto is_cp_push = ((op == int64_t{18}) &&
      xav_amir_compact_push_cs_p(
        xav_i1(ins),
        al_truthy(framed),
        al_truthy(rbp_saved),
        al_narrow<int64_t>(meta_ngc),
        flags,
        fpm,
        soffs1,
        al_truthy(in_mir_nhr)
      ));
    const auto is_cp_pop = ((op == int64_t{19}) &&
      xav_amir_compact_pop_cs_p(
        op,
        xav_i1(ins),
        al_truthy(framed),
        al_truthy(rbp_saved),
        rsp,
        soffs1
      ));
    const auto is_rest_3 = al_or(
      al_and(is_cp_pop, [&]() -> AlVal { return (xav_i1(ins) == int64_t{3}); }),
      [&]() -> AlVal {
        return al_and(
          (rm_dst == int64_t{3}),
          [&]() -> AlVal {
            return [&]() -> AlVal {
              const auto o = al_at_c<0>(soffs0);
              return ((!(o == int64_t{0})) && (rm_off == o));
            }();
          }
        );
      }
    );
    const auto is_rest_14 = al_or(
      al_and(is_cp_pop, [&]() -> AlVal { return (xav_i1(ins) == int64_t{14}); }),
      [&]() -> AlVal {
        return al_and(
          (rm_dst == int64_t{14}),
          [&]() -> AlVal {
            return [&]() -> AlVal {
              const auto o = al_at_c<3>(soffs1);
              return ((!(o == int64_t{0})) && (rm_off == o));
            }();
          }
        );
      }
    );
    const auto is_rest_15 = al_or(
      al_and(is_cp_pop, [&]() -> AlVal { return (xav_i1(ins) == int64_t{15}); }),
      [&]() -> AlVal {
        return al_and(
          (rm_dst == int64_t{15}),
          [&]() -> AlVal {
            return [&]() -> AlVal {
              const auto o = al_at_c<4>(soffs1);
              return ((!(o == int64_t{0})) && (rm_off == o));
            }();
          }
        );
      }
    );
    const auto f1 = [&]() -> AlVal {
      if (al_truthy(is_rest_3)) {
        return xav_flag_clr(flags, int64_t{64});
      } else if (!((wmask & int64_t{8}) == int64_t{0})) {
        return xav_flag_set(flags, int64_t{64});
      } else {
        return flags;
      }
    }();
    const auto f2 = [&]() -> AlVal {
      if (al_truthy(is_rest_14)) {
        return xav_flag_clr(f1, int64_t{128});
      } else if (!((wmask & int64_t{16384}) == int64_t{0})) {
        return xav_flag_set(f1, int64_t{128});
      } else {
        return f1;
      }
    }();
    const auto f3 = [&]() -> AlVal {
      if (al_truthy(is_rest_15)) {
        return xav_flag_clr(f2, int64_t{256});
      } else if (!((wmask & int64_t{32768}) == int64_t{0})) {
        return xav_flag_set(f2, int64_t{256});
      } else {
        return f2;
      }
    }();
    const auto tcb_mv = al_and(
      is_bd,
      [&]() -> AlVal {
        return al_and(
          is_wr,
          [&]() -> AlVal {
            return al_and(
              (!al_truthy(fpm_bare)),
              [&]() -> AlVal {
                return xav_amir_tcb_mv_write_p(fpm, base, disp, width);
              }
            );
          }
        );
      }
    );
    const auto f3b = [&]() -> AlVal {
      if ((!((wmask & int64_t{512}) == int64_t{0})) ||
        (op == int64_t{53}) ||
        (((op == int64_t{71}) || (op == int64_t{150})) &&
          al_truthy([&]() -> AlVal {
            const auto off = xav_i1(ins);
            return ((!al_is_int(off)) || ((off > int64_t{200}) && (off < int64_t{216})));
          }())) ||
        al_truthy(tcb_mv)) {
        return xav_flag_clr(f3, int64_t{2048});
      } else {
        return f3;
      }
    }();
    const auto mv_cmov_p = ((op == int64_t{76}) &&
      xav_amir_mv_cmov_ok_p(
        prev_ins,
        ins,
        (al_truthy(xav_flag_pm(f3b, int64_t{4096})) &&
          al_truthy(xav_flag_pm(f3b, int64_t{8192})) &&
          al_truthy(xav_flag_pm(f3b, int64_t{16384}))),
        vk
      ));
    const auto f3c = [&]() -> AlVal {
      if ((op == int64_t{18}) ||
        (op == int64_t{19}) ||
        (op == int64_t{20}) ||
        (!((wmask & int64_t{16}) == int64_t{0})) ||
        (((op == int64_t{71}) || (op == int64_t{150})) &&
          al_truthy([&]() -> AlVal {
            const auto off = xav_i1(ins);
            return (al_is_int(off) && (off > int64_t{208}) && (off < int64_t{232}));
          }())) ||
        al_truthy(tcb_mv)) {
        return xav_flag_clr(f3b, int64_t{28672});
      } else if ((op == int64_t{70}) &&
        (xav_i1(ins) == int64_t{11}) &&
        (xav_i2(ins) == int64_t{216}) &&
        al_truthy(xav_flag_pm(f3b, int64_t{4096}))) {
        return xav_flag_set(f3b, int64_t{8192});
      } else {
        const auto fc0 = al_if((!((wmask & int64_t{2048}) == int64_t{0})), [&]() { return xav_flag_clr(f3b, int64_t{8192}); }, [&]() { return f3b; });
        if ((!al_truthy(mv_cmov_p)) && (!((wmask & int64_t{262}) == int64_t{0}))) {
          return xav_flag_clr(fc0, int64_t{16384});
        } else {
          return fc0;
        }
      }
    }();
    const auto f4 = [&]() -> AlVal {
      if (al_truthy(is_uncounted_cs_save) && (!(xav_amir_cs_saved_bit(xav_i3(ins)) == int64_t{0}))) {
        return xav_flag_set(f3c, xav_amir_cs_saved_bit(xav_i3(ins)));
      } else if (al_truthy(is_rm_rest_3)) {
        return xav_flag_clr(f3c, int64_t{8});
      } else {
        return f3c;
      }
    }();
    const auto w12 = (!((wmask & int64_t{4096}) == int64_t{0}));
    const auto w13 = (!((wmask & int64_t{8192}) == int64_t{0}));
    const auto nhr_cs0 = al_if(al_truthy(fpm_bare), [&]() { return int64_t{0}; }, [&]() { return al_map_get_or(fpm, int64_t{39}, int64_t{0}); });
    const auto nhr_cs3 = xav_amir_nhr_step_cs(
      nhr_cs0,
      op,
      ins,
      prev_ins,
      al_truthy(xav_amir_bsx_nz_p(ins, fpm)),
      al_truthy(is_uncounted_cs_save),
      al_truthy(is_cp_push),
      al_truthy(is_cp_pop),
      rm_dst,
      rm_off,
      soffs1,
      al_truthy(w12),
      al_truthy(w13)
    );
    const auto r12_borrowed_p = al_or(in_mir_nhr, [&]() -> AlVal { return (!((nhr_cs3 & int64_t{5}) == int64_t{0})); });
    const auto notw = ((wmask ^ int64_t{65535}) & int64_t{65535});
    const auto am1 = [&]() -> AlVal {
      const auto a0 = al_if(al_truthy(r12_borrowed_p), [&]() { return (amask & (notw & (int64_t{4096} ^ int64_t{65535}))); }, [&]() { return ((amask & notw) | int64_t{4096}); });
      if ((op == int64_t{1}) && (!((amask & xav_bitm(xav_i2(ins))) == int64_t{0}))) {
        return (a0 | xav_bitm(xav_i1(ins)));
      } else if ((op == int64_t{14}) &&
        (!((amask & xav_bitm(xav_i2(ins))) == int64_t{0})) &&
        (xav_i3(ins) >= int64_t{0}) &&
        ((xav_i3(ins) & int64_t{7}) == int64_t{0})) {
        return (a0 | xav_bitm(xav_i1(ins)));
      } else {
        return a0;
      }
    }();
    const auto b1 = [&]() -> AlVal {
      if (al_truthy(w12) || al_truthy(r12_borrowed_p)) {
        return int64_t{0};
      } else {
        const auto b0 = (r12b & notw);
        if ((op == int64_t{14}) &&
          (!((amask & xav_bitm(xav_i2(ins))) == int64_t{0})) &&
          (xav_i3(ins) > int64_t{0}) &&
          ((xav_i3(ins) & int64_t{7}) == int64_t{0})) {
          return (b0 | xav_bitm(xav_i1(ins)));
        } else if ((op == int64_t{11}) &&
          (xav_i2(ins) > int64_t{0}) &&
          ((xav_i2(ins) & int64_t{7}) == int64_t{0}) &&
          ((!((amask & xav_bitm(xav_i1(ins))) == int64_t{0})) ||
            (!((r12b & xav_bitm(xav_i1(ins))) == int64_t{0})))) {
          return (b0 | xav_bitm(xav_i1(ins)));
        } else {
          return b0;
        }
      }
    }();
    const auto aux0 = al_if((wmask == int64_t{0}), [&]() { return aux; }, [&]() { return xav_amir_step_aux(ins, prev_ins, prev_aux, st, wmask); });
    const auto aux1 = al_if(((op == int64_t{2}) && al_truthy(framed) && (!(al_eq(rslots, int64_t{0})))), [&]() { return xav_amir_fx_slot_load(aux0, ins, rsp, framed, rslots, fpm); }, [&]() { return aux0; });
    const auto fpm1 = xav_amir_link_taint_fpm(
      xav_amir_step_fpm_inline(
        ins,
        prev_ins,
        op,
        rsp,
        framed,
        fpm,
        fpm_bare,
        l2b,
        rmask,
        wmask,
        code_lbls,
        nhr_cs3
      ),
      ins,
      op,
      mkind,
      base,
      disp,
      width,
      rsp,
      al_truthy(framed),
      al_truthy(rbp_saved),
      fpm,
      xav_amir_fn_t2_in_b(rt_tbls, fn_name)
    );
    const auto fpm1u = xav_amir_us_step(ins, op, mkind, base, disp, width, rsp, al_truthy(framed), fpm, fpm1);
    const auto fpm1h = xav_amir_nz_step(
      ins,
      prev_ins,
      op,
      wmask,
      fpm,
      xav_amir_hp_step(ins, op, wmask, r12_borrowed_p, fpm, fpm1u)
    );
    const auto nhr_seed = al_if((nhr_cs0 == nhr_cs3), [&]() { return int64_t{0}; }, [&]() { return (((((nhr_cs0 & int64_t{1}) == int64_t{0}) && (!((nhr_cs3 & int64_t{1}) == int64_t{0}))) ? int64_t{4096} : int64_t{0}) | ((((nhr_cs0 & int64_t{2}) == int64_t{0}) && (!((nhr_cs3 & int64_t{2}) == int64_t{0}))) ? int64_t{8192} : int64_t{0})); });
    const auto cd_in = al_at_c<13>(st);
    const auto cd0 = [&]() -> AlVal {
      if (((cd_in & int64_t{2097151}) == int64_t{0}) &&
        (!((op == int64_t{71}) || (op == int64_t{150})))) {
        return cd_in;
      } else {
        return xav_amir_clob_dead_step(
          ins,
          prev_ins,
          rsp,
          framed,
          rslots,
          fpm,
          cd_in,
          al_at_c<11>(st),
          al_at_c<12>(st),
          rmask,
          wmask
        );
      }
    }();
    const auto cd0b = al_if((nhr_seed == int64_t{0}), [&]() { return cd0; }, [&]() { return (cd0 | al_shl(nhr_seed, int64_t{21})); });
    const auto cd1 = xav_amir_adr_cd_fast(
      ins,
      prev_ins,
      op,
      mkind,
      base,
      st,
      cd0b,
      fpm,
      amask,
      aux,
      rmask,
      wmask,
      code_lbls
    );
    if ((op == int64_t{18}) || (op == int64_t{20}) || (op == int64_t{19})) {
      return xav_amir_step_push_pop(
        ins,
        prev_ins,
        st,
        fn_name,
        idx,
        meta_ngc,
        l2b,
        code_lbls,
        sw,
        f4,
        soffs1,
        am1,
        b1,
        aux1,
        fpm1h,
        cd1,
        al_truthy(in_mir_nhr)
      );
    } else if (((op == int64_t{1}) && (xav_i1(ins) == int64_t{5}) && (xav_i2(ins) == int64_t{4})) ||
      ((op == int64_t{1}) && (xav_i1(ins) == int64_t{4}) && (xav_i2(ins) == int64_t{5})) ||
      ((op == int64_t{12}) && (xav_i1(ins) == int64_t{4})) ||
      ((op == int64_t{11}) && (xav_i1(ins) == int64_t{4}))) {
      return xav_amir_step_rsp(
        ins,
        prev_ins,
        st,
        fn_name,
        idx,
        l2b,
        code_lbls,
        sw,
        f4,
        soffs1,
        am1,
        b1,
        aux1,
        fpm1h,
        cd1
      );
    } else if ((op == int64_t{9}) || (op == int64_t{59})) {
      return xav_amir_step_call(
        ins,
        prev_ins,
        st,
        fn_name,
        idx,
        meta_ngc,
        rt_tbls,
        l2b,
        code_lbls,
        sw,
        f4,
        soffs1,
        am1,
        b1,
        aux1
      );
    } else {
      return xav_amir_step_ctl(
        ins,
        prev_ins,
        prev_vk,
        prev_aux,
        prev_nfx,
        st,
        fn_name,
        idx,
        l2b,
        code_lbls,
        rt_tbls,
        (wmask | ((is_jtbl_last ? int64_t{65536} : int64_t{0}) | (al_truthy(mv_cmov_p) ? int64_t{131072} : int64_t{0}))),
        f4,
        soffs1,
        am1,
        b1,
        aux1,
        fpm1h,
        cd1,
        sw
      );
    }
  }
}

/// Prologue push-i `imm` of a framed function (rsp -8, no push-i yet). A valid `0x5A5A5A__` header starts an uncounted
/// no-heap-regs frame (fpm key 38) only in a mir-nhr function (`in-mir-nhr`, meta-ngc 0); any other `0x5A5A5A__`
/// sentinel (rt_restore_heap_regs reloads r12/r13 from what it names) and any count of 65536 or more (which the GC
/// skips) is refused, never taken as a slot count; else `imm >= 0` is the GC slot count.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_amir_step_pushi_pro(std::vector<AlVal> ins, auto prev_ins, XaiAmirSt st, std::string fn_name, int64_t idx, auto meta_ngc, XaiStrIntMap l2b, XaiStrSet code_lbls, int64_t sw, int64_t f4, auto soffs1, int64_t am1, int64_t b1, int64_t aux1, XaiFpMap fpm1, int64_t cd1, bool in_mir_nhr) {
  const auto imm = xav_i1(ins);
  const auto nrsp = al_fx_sub(al_at_c<0>(st), int64_t{8});
  const auto hm = xav_amir_nhr_hdr_meta(imm);
  const auto pfl = xav_hi_set(
    xav_flag_set(xav_flag_set(f4, int64_t{2}), int64_t{512}),
    al_if((hm > int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return imm; })
  );
  if ((hm > int64_t{0}) && in_mir_nhr && (meta_ngc == int64_t{0})) {
    return std::make_tuple(true, xav_amir_mk_stf(
      ins,
      prev_ins,
      st,
      sw,
      l2b,
      code_lbls,
      nrsp,
      int64_t{0},
      pfl,
      am1,
      b1,
      al_at_c<5>(st),
      al_at_c<6>(st),
      soffs1,
      aux1,
      al_at_c<9>(st),
      al_put(fpm1, int64_t{38}, hm),
      al_at_c<11>(st),
      al_at_c<12>(st),
      cd1
    ), nullptr);
  } else if (al_shr(imm, int64_t{8}) == int64_t{5921370}) {
    return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": R4 violation: ", ((hm > int64_t{0}) ? "" : "malformed "), "no-heap-regs frame header push-i ", al_str(imm), ((hm > int64_t{0}) ? " outside no-heap-regs function" : "")));
  } else if (imm < int64_t{0}) {
    return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": negative prologue nslots ", al_str(imm)));
  } else if (imm >= int64_t{65536}) {
    return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": prologue push-i ", al_str(imm), " is no GC slot count (the GC scans only counts below 65536)"));
  } else {
    return std::make_tuple(true, xav_amir_mk_stf(
      ins,
      prev_ins,
      st,
      sw,
      l2b,
      code_lbls,
      nrsp,
      imm,
      al_if(((meta_ngc > int64_t{0}) && (imm < meta_ngc)), [&]() { return xav_flag_set(pfl, int64_t{1024}); }, [&]() { return pfl; }),
      am1,
      b1,
      al_at_c<5>(st),
      al_at_c<6>(st),
      soffs1,
      aux1,
      al_at_c<9>(st),
      fpm1,
      al_at_c<11>(st),
      al_at_c<12>(st),
      cd1
    ), nullptr);
  }
}

/// Transfer for push r (18), push-i (20) and pop r (19): frame-slot, saved-register and prologue checks plus the
/// pushed or popped slot's value kind.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_amir_step_push_pop(std::vector<AlVal> ins, auto prev_ins, XaiAmirSt st, std::string fn_name, int64_t idx, auto meta_ngc, XaiStrIntMap l2b, XaiStrSet code_lbls, int64_t sw, int64_t f4, auto soffs1, int64_t am1, int64_t b1, int64_t aux1, XaiFpMap fpm1, int64_t cd1, bool in_mir_nhr) {
  const auto op = al_head(ins);
  const auto rsp = al_at_c<0>(st);
  const auto nslots = al_at_c<1>(st);
  const auto flags = al_at_c<2>(st);
  const auto amask = al_at_c<3>(st);
  const auto vk = al_at_c<5>(st);
  const auto rslots = al_at_c<6>(st);
  const auto aux = al_at_c<8>(st);
  const auto nfx = al_at_c<9>(st);
  const auto fpm = al_at_c<10>(st);
  const auto ubnds = al_at_c<11>(st);
  const auto um = al_at_c<12>(st);
  const auto framed = xav_flag_pm(flags, int64_t{1});
  const auto has_pushi = xav_flag_pm(flags, int64_t{2});
  const auto rbp_saved = xav_flag_pm(flags, int64_t{4});
  const auto in_gc_pro = xav_flag_pm(flags, int64_t{512});
  const auto nhi = al_if((xav_hi(flags) > nslots), [&]() { return xav_hi(flags); }, [&]() { return nslots; });
  if (op == int64_t{18}) {
    const auto r = xav_i1(ins);
    const auto nrsp = al_fx_sub(rsp, int64_t{8});
    const auto poff = al_fx_add(nrsp, int64_t{8});
    if ((r == int64_t{5}) && (al_truthy(framed) || (!(rsp == int64_t{0})) || al_truthy(rbp_saved))) {
      return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": non-canonical push rbp"));
    } else if ((!al_truthy(framed)) && ((r == int64_t{12}) || (r == int64_t{13})) && (!in_mir_nhr)) {
      return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": R4 violation: unframed push of heap register ", xav_reg_name(r), " outside no-heap-regs function"));
    } else if (al_truthy(framed) && (!al_truthy(has_pushi)) && (rsp == int64_t{-8})) {
      return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": R4 violation: framed prologue must start with push-i nslots"));
    } else if (al_truthy(framed) &&
      al_truthy(has_pushi) &&
      ((poff > int64_t{-16}) ||
        al_truthy(xav_amir_soffs_overlap_p(soffs1, poff, al_fx_add(poff, int64_t{8}))))) {
      return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": R3/R4 violation: push overwrites protected frame slot"));
    } else if ((!al_truthy(framed)) &&
      (!al_is_null(soffs1)) &&
      al_truthy(xav_amir_soffs_overlap_p(soffs1, nrsp, al_fx_add(nrsp, int64_t{8})))) {
      return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": R3/R4 violation: push overwrites protected frame slot"));
    } else {
      const auto csb = xav_amir_cs_saved_bit(r);
      const auto is_pro_save = al_and(
        framed,
        [&]() -> AlVal {
          return al_and(
            has_pushi,
            [&]() -> AlVal {
              return al_and(
                in_gc_pro,
                [&]() -> AlVal {
                  return al_and(
                    (nslots > int64_t{0}),
                    [&]() -> AlVal {
                      return al_and(
                        (!(csb == int64_t{0})),
                        [&]() -> AlVal {
                          return al_and(
                            (!(al_truthy(xav_flag_pm(f4, csb)))),
                            [&]() -> AlVal {
                              return xav_amir_is_gc_slot_p(framed, has_pushi, nslots, poff);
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
      const auto is_cp_save = xav_amir_compact_push_cs_p(
        r,
        al_truthy(framed),
        al_truthy(rbp_saved),
        al_narrow<int64_t>(meta_ngc),
        flags,
        fpm,
        soffs1,
        in_mir_nhr
      );
      const auto nfl = [&]() -> AlVal {
        if ((r == int64_t{5}) &&
          (!al_truthy(framed)) &&
          (rsp == int64_t{0}) &&
          (!al_truthy(rbp_saved))) {
          return xav_flag_set(f4, int64_t{4});
        } else if (al_truthy(is_pro_save) || (al_truthy(is_cp_save) && (!(csb == int64_t{0})))) {
          return xav_flag_set(f4, csb);
        } else {
          return xav_flag_clr(f4, int64_t{512});
        }
      }();
      const auto soffs2 = [&]() -> AlVal {
        if (al_truthy(is_pro_save)) {
          return xav_amir_soffs_put(soffs1, r, poff);
        } else if (al_truthy(is_cp_save)) {
          return xav_amir_soffs_put(soffs1, r, nrsp);
        } else {
          return soffs1;
        }
      }();
      const auto nrslots = [&]() -> AlVal {
        if (al_truthy(framed) && (!al_truthy(is_pro_save)) && (poff <= int64_t{-16})) {
          const auto rk = xav_vk_get(vk, r);
          if (al_truthy(xav_amir_adr_reg_p(r, amask, aux, fpm, al_at_c<13>(st)))) {
            return xav_rs_put(rslots, poff, al_sym("adr"));
          } else if ((rk == int64_t{2}) || (rk == int64_t{0})) {
            return xav_rs_put(rslots, poff, true);
          } else if (al_truthy(xav_nfx_p(nfx, r))) {
            return xav_rs_put(
              rslots,
              poff,
              [&]() -> AlVal {
                if ((!al_truthy(xav_cd_np60_p(al_at_c<13>(st)))) ||
                  al_truthy(xav_amir_nfx_ptr_p(nfx, al_at_c<13>(st), r))) {
                  return al_sym("nfx");
                } else {
                  return al_sym("nfx-nil");
                }
              }()
            );
          } else {
            return xav_rs_del(rslots, poff);
          }
        } else {
          return rslots;
        }
      }();
      return std::make_tuple(true, xav_amir_mk_stf(
        ins,
        prev_ins,
        st,
        sw,
        l2b,
        code_lbls,
        nrsp,
        nslots,
        nfl,
        am1,
        b1,
        vk,
        nrslots,
        soffs2,
        aux1,
        [&]() -> AlVal {
          if (al_truthy(framed) && (poff <= int64_t{-16})) {
            return xav_nilsm_put(
              nfx,
              poff,
              al_and((!al_truthy(is_pro_save)), [&]() -> AlVal { return xav_nilm_p(nfx, r); })
            );
          } else {
            return nfx;
          }
        }(),
        fpm1,
        ubnds,
        um,
        cd1
      ), nullptr);
    }
  } else if (op == int64_t{20}) {
    const auto imm = xav_i1(ins);
    const auto nrsp = al_fx_sub(rsp, int64_t{8});
    const auto poff = al_fx_add(nrsp, int64_t{8});
    if (al_truthy(framed) && (!al_truthy(has_pushi)) && (rsp == int64_t{-8})) {
      return xav_amir_step_pushi_pro(
        ins,
        prev_ins,
        st,
        fn_name,
        idx,
        meta_ngc,
        l2b,
        code_lbls,
        sw,
        f4,
        soffs1,
        am1,
        b1,
        aux1,
        fpm1,
        cd1,
        in_mir_nhr
      );
    } else if ((al_truthy(framed) &&
        al_truthy(has_pushi) &&
        ((poff > int64_t{-16}) ||
          al_truthy(xav_amir_soffs_overlap_p(soffs1, poff, al_fx_add(poff, int64_t{8}))))) ||
      ((!al_truthy(framed)) &&
        (!al_is_null(soffs1)) &&
        al_truthy(xav_amir_soffs_overlap_p(soffs1, nrsp, al_fx_add(nrsp, int64_t{8}))))) {
      return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": R3/R4 violation: push-i overwrites protected frame slot"));
    } else {
      const auto nfl = xav_flag_clr(f4, int64_t{512});
      const auto nrslots = [&]() -> AlVal {
        if (al_truthy(framed) && (poff <= int64_t{-16})) {
          if (al_equal(imm, int64_t{7})) {
            return xav_rs_put(
              rslots,
              poff,
              (al_truthy(xav_cd_np60_p(al_at_c<13>(st))) ? al_sym("nfx-nil") : al_sym("nfx"))
            );
          } else if (al_equal(al_mod(imm, int64_t{8}), int64_t{0})) {
            return xav_rs_del(rslots, poff);
          } else {
            return xav_rs_put(rslots, poff, true);
          }
        } else {
          return rslots;
        }
      }();
      return std::make_tuple(true, xav_amir_mk_stf(
        ins,
        prev_ins,
        st,
        sw,
        l2b,
        code_lbls,
        nrsp,
        nslots,
        nfl,
        am1,
        b1,
        vk,
        nrslots,
        soffs1,
        aux1,
        al_if((al_truthy(framed) && (poff <= int64_t{-16})), [&]() { return xav_nilsm_put(nfx, poff, nullptr); }, [&]() { return nfx; }),
        fpm1,
        ubnds,
        um,
        cd1
      ), nullptr);
    }
  } else if (op == int64_t{19}) {
    const auto r = xav_i1(ins);
    const auto nrsp = al_fx_add(rsp, int64_t{8});
    const auto is_cp_pop = xav_amir_compact_pop_cs_p(
      int64_t{19},
      r,
      al_truthy(framed),
      al_truthy(rbp_saved),
      rsp,
      soffs1
    );
    if (r == int64_t{4}) {
      return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": forbidden pop rsp"));
    } else if (nrsp > int64_t{0}) {
      return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": pop underflow (rsp > 0)"));
    } else if ((r == int64_t{5}) && ((!al_truthy(rbp_saved)) || (!(rsp == int64_t{-8})))) {
      return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": non-canonical pop rbp"));
    } else if (al_truthy(framed) &&
      al_truthy([&]() -> AlVal {
        if (al_truthy(has_pushi)) {
          return al_or(
            (nrsp > int64_t{-16}),
            [&]() -> AlVal {
              return al_or(
                ((nhi > int64_t{0}) && (nrsp > al_fx_mul(int64_t{-8}, al_fx_add(nhi, int64_t{2})))),
                [&]() -> AlVal {
                  return xav_amir_soffs_popped_p(soffs1, al_fx_add(nrsp, int64_t{8}));
                }
              );
            }
          );
        } else {
          return (nrsp > int64_t{-8});
        }
      }())) {
      return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": R3/R4 violation: pop rises into protected frame slot"));
    } else if ((!al_truthy(framed)) &&
      (!al_truthy(is_cp_pop)) &&
      (!al_is_null(soffs1)) &&
      al_truthy(xav_amir_soffs_popped_p(soffs1, nrsp))) {
      return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": R3/R4 violation: compact pop reg mismatch for saved callee-saved slot"));
    } else if (al_truthy(rbp_saved) && (!(r == int64_t{5})) && (nrsp > int64_t{-8})) {
      return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": R3/R4 violation: pop rises above saved rbp slot"));
    } else {
      const auto poff = al_fx_add(rsp, int64_t{8});
      const auto rtag = al_if((al_truthy(framed) && (poff <= int64_t{-16})), [&]() { return xav_rs_get(rslots, poff); }, [&]() { return nullptr; });
      const auto nfl = [&]() -> AlVal {
        if (r == int64_t{5}) {
          return xav_flag_clr(f4, int64_t{35391});
        } else if (al_truthy(is_cp_pop) && (!(xav_amir_cs_saved_bit(r) == int64_t{0}))) {
          return xav_flag_clr(xav_flag_clr(f4, xav_amir_cs_saved_bit(r)), int64_t{512});
        } else {
          return xav_flag_clr(f4, int64_t{512});
        }
      }();
      const auto nsoffs = [&]() -> AlVal {
        if (r == int64_t{5}) {
          return nullptr;
        } else if (al_truthy(is_cp_pop)) {
          return xav_amir_soffs_del(soffs1, r);
        } else {
          return soffs1;
        }
      }();
      const auto nrslots = al_if((al_truthy(framed) && (!(al_eq(rtag, al_sym("adr"))))), [&]() { return xav_rs_del(rslots, poff); }, [&]() { return rslots; });
      const auto pop_vk = [&]() -> AlVal {
        if ((r == int64_t{5}) || (!al_truthy(framed))) {
          return int64_t{2};
        } else if (poff > int64_t{-16}) {
          return int64_t{2};
        } else if (al_eq(rtag, al_sym("nfx")) || al_eq(rtag, al_sym("nfx-nil")) || al_eq(rtag, al_sym("fx"))) {
          return int64_t{1};
        } else if (al_eq(rtag, al_sym("uninit"))) {
          if ((!(al_truthy(xav_flag_pm(f4, int64_t{1024})))) ||
            al_truthy(xav_cd_k57_p(al_at_c<13>(st))) ||
            al_truthy(xav_amir_is_gc_slot_p(framed, has_pushi, nhi, poff))) {
            return int64_t{2};
          } else {
            return int64_t{3};
          }
        } else if (!al_is_null(rtag)) {
          return int64_t{2};
        } else {
          return int64_t{3};
        }
      }();
      const auto nnfx = xav_nilm_step_pop(nfx, r, framed, poff, rtag);
      return std::make_tuple(true, xav_amir_mk_stf(
        ins,
        prev_ins,
        st,
        sw,
        l2b,
        code_lbls,
        nrsp,
        nslots,
        nfl,
        am1,
        b1,
        xav_vk_set(vk, r, pop_vk),
        nrslots,
        nsoffs,
        aux1,
        nnfx,
        al_if((r == int64_t{5}), [&]() { return xav_amir_nhr_teardown_fpm(fpm1); }, [&]() { return fpm1; }),
        ubnds,
        um,
        cd1
      ), nullptr);
    }
  } else {
    return {};
  }
}

/// Transfer for the rsp/rbp frame moves (mov rbp,rsp / mov rsp,rbp) and rsp arithmetic (sub/add rsp, k).
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_amir_step_rsp(std::vector<AlVal> ins, auto prev_ins, XaiAmirSt st, std::string fn_name, int64_t idx, XaiStrIntMap l2b, XaiStrSet code_lbls, int64_t sw, int64_t f4, auto soffs1, int64_t am1, int64_t b1, int64_t aux1, XaiFpMap fpm1, int64_t cd1) {
  const auto op = al_head(ins);
  const auto rsp = al_at_c<0>(st);
  const auto nslots = al_at_c<1>(st);
  const auto flags = al_at_c<2>(st);
  const auto vk = al_at_c<5>(st);
  const auto rslots = al_at_c<6>(st);
  const auto nfx = al_at_c<9>(st);
  const auto ubnds = al_at_c<11>(st);
  const auto um = al_at_c<12>(st);
  const auto framed = xav_flag_pm(flags, int64_t{1});
  const auto has_pushi = xav_flag_pm(flags, int64_t{2});
  const auto rbp_saved = xav_flag_pm(flags, int64_t{4});
  const auto gc_lo = al_fx_mul(int64_t{-8}, al_fx_add(nslots, int64_t{1}));
  const auto nhi = al_if((xav_hi(flags) > nslots), [&]() { return xav_hi(flags); }, [&]() { return nslots; });
  if ((op == int64_t{1}) && (xav_i1(ins) == int64_t{5}) && (xav_i2(ins) == int64_t{4})) {
    return std::make_tuple(true, xav_amir_mk_stf(
      ins,
      prev_ins,
      st,
      sw,
      l2b,
      code_lbls,
      rsp,
      nslots,
      xav_flag_clr(xav_flag_set(f4, int64_t{1}), int64_t{32768}),
      am1,
      b1,
      vk,
      rslots,
      soffs1,
      aux1,
      nfx,
      fpm1,
      ubnds,
      um,
      cd1
    ), nullptr);
  } else if ((op == int64_t{1}) && (xav_i1(ins) == int64_t{4}) && (xav_i2(ins) == int64_t{5})) {
    if (!(al_truthy(framed) && al_truthy(rbp_saved))) {
      return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": illegal mov rsp, rbp"));
    } else {
      return std::make_tuple(true, xav_amir_mk_stf(
        ins,
        prev_ins,
        st,
        sw,
        l2b,
        code_lbls,
        int64_t{-8},
        nslots,
        xav_flag_set(xav_flag_clr(f4, int64_t{2619}), int64_t{32768}),
        am1,
        b1,
        vk,
        int64_t{0},
        nullptr,
        aux1,
        (nfx & int64_t{4294967295LL}),
        xav_amir_nhr_teardown_fpm(fpm1),
        ubnds,
        um,
        cd1
      ), nullptr);
    }
  } else if ((op == int64_t{12}) && (xav_i1(ins) == int64_t{4})) {
    const auto k = xav_i2(ins);
    if (al_truthy(framed) && (!al_truthy(has_pushi)) && (rsp == int64_t{-8})) {
      return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": R4 violation: framed prologue missing push-i nslots"));
    } else if ((k < int64_t{0}) || (!((k & int64_t{7}) == int64_t{0}))) {
      return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": invalid sub rsp, ", al_str(k)));
    } else {
      const auto nrsp = al_fx_sub(rsp, k);
      const auto nrslots0 = [&]() -> AlVal {
        if (al_truthy(framed) && al_truthy(has_pushi) && (nslots > int64_t{0})) {
          return xav_amir_taint_gc_range(
            al_fx_add(nrsp, int64_t{8}),
            al_fx_add(rsp, int64_t{8}),
            gc_lo,
            rslots
          );
        } else {
          return rslots;
        }
      }();
      const auto nrslots = [&]() -> AlVal {
        if (al_truthy(framed)) {
          return xav_amir_uninit_below_window(
            al_fx_add(nrsp, int64_t{8}),
            al_fx_add(rsp, int64_t{8}),
            nslots,
            nrslots0,
            nullptr
          );
        } else {
          return nrslots0;
        }
      }();
      return std::make_tuple(true, xav_amir_mk_stf(
        ins,
        prev_ins,
        st,
        sw,
        l2b,
        code_lbls,
        nrsp,
        nslots,
        xav_flag_clr(f4, int64_t{512}),
        am1,
        b1,
        vk,
        nrslots,
        soffs1,
        aux1,
        al_if(al_truthy(framed), [&]() { return xav_nilsm_clr_range(nfx, al_fx_add(nrsp, int64_t{8}), al_fx_add(rsp, int64_t{8})); }, [&]() { return nfx; }),
        fpm1,
        ubnds,
        um,
        cd1
      ), nullptr);
    }
  } else if ((op == int64_t{11}) && (xav_i1(ins) == int64_t{4})) {
    const auto k = xav_i2(ins);
    const auto nrsp = al_fx_add(rsp, k);
    if ((k < int64_t{0}) ||
      (!((k & int64_t{7}) == int64_t{0})) ||
      (nrsp > int64_t{0}) ||
      (al_truthy(rbp_saved) && (nrsp > int64_t{-8})) ||
      ((!al_truthy(framed)) &&
        (!al_is_null(soffs1)) &&
        al_truthy(xav_amir_soffs_popped_p(soffs1, nrsp))) ||
      (al_truthy(framed) &&
        al_truthy([&]() -> AlVal {
          if (al_truthy(has_pushi)) {
            return al_or(
              (nrsp > int64_t{-16}),
              [&]() -> AlVal {
                return al_or(
                  ((nhi > int64_t{0}) && (nrsp > al_fx_mul(int64_t{-8}, al_fx_add(nhi, int64_t{2})))),
                  [&]() -> AlVal {
                    return xav_amir_soffs_popped_p(soffs1, al_fx_add(nrsp, int64_t{8}));
                  }
                );
              }
            );
          } else {
            return (nrsp > int64_t{-8});
          }
        }()))) {
      return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": invalid add rsp, ", al_str(k)));
    } else {
      return std::make_tuple(true, xav_amir_mk_stf(
        ins,
        prev_ins,
        st,
        sw,
        l2b,
        code_lbls,
        nrsp,
        nslots,
        xav_flag_clr(f4, int64_t{512}),
        am1,
        b1,
        vk,
        rslots,
        soffs1,
        aux1,
        al_if(al_truthy(framed), [&]() { return xav_nilsm_clr_range(nfx, al_fx_add(rsp, int64_t{8}), al_fx_add(nrsp, int64_t{8})); }, [&]() { return nfx; }),
        fpm1,
        ubnds,
        um,
        cd1
      ), nullptr);
    }
  } else {
    return {};
  }
}

/// Build the post-call MIR state for a verified returning call (`is-gc-call` / optional verifier IPRA summary).
// local
[[nodiscard]] XaiAmirSt xav_amir_call_post_st(std::vector<AlVal> ins, auto prev_ins, XaiAmirSt st, std::string fn_name, auto tgt, bool is_gc_call, AlVal rt_tbls, XaiStrIntMap l2b, XaiStrSet code_lbls, int64_t sw, int64_t f4, auto soffs1, int64_t am1, int64_t b1, int64_t aux1) {
  const auto rsp = al_at_c<0>(st);
  const auto nslots = al_at_c<1>(st);
  const auto vk = al_at_c<5>(st);
  const auto rslots = al_at_c<6>(st);
  const auto nfx = al_at_c<9>(st);
  const auto fpm = al_at_c<10>(st);
  const auto ubnds = al_at_c<11>(st);
  const auto um = al_at_c<12>(st);
  const auto framed = xav_flag_pm(al_at_c<2>(st), int64_t{1});
  const auto mir_ipra = xav_rt_tbl(rt_tbls, int64_t{13}, nullptr);
  const auto is_wrs = al_equal(tgt, "rt_x64_wr_slow");
  const auto ipra_call_p = al_and(
    (!al_truthy(is_wrs)),
    [&]() -> AlVal {
      return al_and(
        (al_head(ins) == int64_t{9}),
        [&]() -> AlVal {
          return al_and(
            al_is_str(tgt),
            [&]() -> AlVal {
              return al_and(
                xav_rt_in_ipra_p(rt_tbls, fn_name),
                [&]() -> AlVal {
                  return ((!al_is_null(mir_ipra)) && al_has(mir_ipra, tgt));
                }
              );
            }
          );
        }
      );
    }
  );
  const auto w_ipra = al_if(al_truthy(ipra_call_p), [&]() { return al_get(mir_ipra, tgt); }, [&]() { return int64_t{0}; });
  const auto writes_rax = ((!al_truthy(is_wrs)) &&
    ((!al_truthy(ipra_call_p)) || (!((w_ipra & int64_t{1}) == int64_t{0}))));
  const auto [gset, gclr, _xset, _xclr] = [&]() -> std::tuple<AlVal, AlVal, AlVal, AlVal> {
    if (al_truthy(ipra_call_p)) {
      return std::make_tuple((w_ipra & int64_t{4038}), (al_truthy(writes_rax) ? int64_t{1} : int64_t{0}), int64_t{0}, int64_t{0});
    } else {
      return xav_call_clobber_masks(tgt, rt_tbls, xav_rt_tbl(rt_tbls, int64_t{8}, AlMap{}));
    }
  }();
  const auto is_alloc_call = (al_equal(tgt, "rt_alloc") || al_equal(tgt, "rt_alloc_slow"));
  const auto is_f64abi_tgt = al_and(al_is_str(tgt), [&]() -> AlVal { return xav_str_ends_with_p(tgt, "$f64"); });
  const auto is_user_call = al_and((!al_truthy(is_f64abi_tgt)), [&]() -> AlVal { return xav_mv_user_call_p(tgt); });
  const auto ret_vk = ((al_truthy(is_f64abi_tgt) || al_truthy(is_alloc_call) || al_truthy(xav_rt_i64_unbox_p(tgt))) ? int64_t{2} : int64_t{1});
  const auto vk0 = xav_vk_clobber_mask_loop(vk, gset, int64_t{0});
  const auto vk1a = [&]() -> AlVal {
    if (al_truthy(is_wrs)) {
      return xav_vk_set(vk0, int64_t{10}, int64_t{2});
    } else if (al_truthy(writes_rax)) {
      return xav_vk_set(vk0, int64_t{0}, ret_vk);
    } else {
      return vk0;
    }
  }();
  const auto vk1 = [&]() -> AlVal {
    if (al_truthy(is_user_call) && (!al_truthy(ipra_call_p)) && (!(al_equal(tgt, "rt_b_funcall")))) {
      return xav_vk_set(
        xav_vk_set(xav_vk_set(vk1a, int64_t{2}, int64_t{1}), int64_t{1}, int64_t{1}),
        int64_t{8},
        int64_t{1}
      );
    } else {
      return vk1a;
    }
  }();
  const auto in_mir_nhr = xav_rt_in_nhr_p(rt_tbls, fn_name);
  const auto r12_nhr_p = al_or(
    in_mir_nhr,
    [&]() -> AlVal {
      return ((al_len(fpm) > int64_t{0}) &&
        (!((al_map_get_or(fpm, int64_t{39}, int64_t{0}) & int64_t{5}) == int64_t{0})));
    }
  );
  const auto wcall = (gset | gclr);
  const auto keep = ((wcall ^ int64_t{65535}) & int64_t{65535});
  const auto nam = [&]() -> AlVal {
    if (is_gc_call) {
      if (al_truthy(is_alloc_call)) {
        return int64_t{4097};
      } else {
        return int64_t{4096};
      }
    } else if (al_truthy(is_wrs)) {
      return (am1 & keep);
    } else if (al_truthy(r12_nhr_p)) {
      return (am1 & int64_t{49160});
    } else {
      return ((am1 & int64_t{53256}) | int64_t{4096});
    }
  }();
  const auto nb1 = [&]() -> AlVal {
    if (is_gc_call) {
      return int64_t{0};
    } else if (al_truthy(is_wrs)) {
      return (b1 & keep);
    } else {
      return (b1 & int64_t{53256});
    }
  }();
  const auto naux_fx = [&]() -> AlVal {
    const auto fx_keep = [&]() -> AlVal {
      if (al_truthy(is_wrs)) {
        return keep;
      } else if ((!al_truthy(ipra_call_p)) &&
        al_is_str(tgt) &&
        (al_has(xav_rt_tbl(rt_tbls, int64_t{1}, AlMap{}), tgt) ||
          al_has(xav_rt_tbl(rt_tbls, int64_t{2}, AlMap{}), tgt))) {
        return (keep & int64_t{53199});
      } else {
        return int64_t{49160};
      }
    }();
    const auto cs_fx = (al_shr(aux1, int64_t{16}) & fx_keep);
    if (al_truthy(xav_rt_fx_ret_p(tgt)) ||
      (al_truthy(writes_rax) &&
        (!al_truthy(is_f64abi_tgt)) &&
        al_is_str(tgt) &&
        al_truthy([&]() -> AlVal {
          const auto fxm = xav_rt_tbl(rt_tbls, int64_t{22}, nullptr);
          return ((!al_is_null(fxm)) && al_has(fxm, xav_norm_callee_fn(tgt)));
        }()))) {
      return (cs_fx | int64_t{1});
    } else {
      return cs_fx;
    }
  }();
  const auto naux = xav_amir_pack_aux(int64_t{0}, naux_fx, int64_t{0});
  const auto nnfx0 = xav_nfx_clr_mask(nfx, (wcall | (al_truthy(writes_rax) ? int64_t{1} : int64_t{0})));
  const auto nnfx = al_if(al_truthy(writes_rax), [&]() { return xav_nfx_put(nnfx0, int64_t{0}, xav_rt_nonfx_ret_p(tgt)); }, [&]() { return nnfx0; });
  const auto nfpm0 = [&]() -> AlVal {
    if (al_truthy(xav_fpm_bare_p(fpm))) {
      return fpm;
    } else {
      return xav_amir_llbl_clr(
        al_if(al_truthy(is_wrs), [&]() { return xav_fpm_del_mask(fpm, wcall); }, [&]() { return xav_fpm_catch_changed(xav_fpm_del_mask(fpm, wcall)); }),
        [&]() -> AlVal {
          if (al_truthy(is_wrs)) {
            return wcall;
          } else if (al_equal(tgt, "rt_tail_guard_chk")) {
            return int64_t{0};
          } else {
            return gclr;
          }
        }()
      );
    }
  }();
  const auto nfpm = xav_amir_nz_step_call(
    al_if(al_truthy(is_wrs), [&]() { return keep; }, [&]() { return int64_t{49160}; }),
    fpm,
    xav_amir_hp_step_call(tgt, fpm, nfpm0)
  );
  const auto ncd = xav_amir_call_dead_cd(al_at_c<13>(st), tgt, gset, gclr);
  const auto nfl_call = [&]() -> AlVal {
    const auto fc = xav_flag_clr(f4, int64_t{31232});
    if (al_truthy(is_user_call) && (!al_truthy(ipra_call_p))) {
      return xav_flag_set(fc, int64_t{16384});
    } else {
      return fc;
    }
  }();
  const auto [nub, num] = [&]() -> std::tuple<AlVal, AlVal> {
    if (al_truthy(ipra_call_p)) {
      return std::make_tuple(AlMap{}, int64_t{0});
    } else if (um == int64_t{0}) {
      return std::make_tuple(ubnds, int64_t{0});
    } else {
      return xav_ubnd_del_mask(ubnds, um, wcall);
    }
  }();
  const auto nst = xav_amir_mk_stf(
    ins,
    prev_ins,
    st,
    sw,
    l2b,
    code_lbls,
    rsp,
    nslots,
    nfl_call,
    nam,
    nb1,
    vk1,
    [&]() -> AlVal {
      if (is_gc_call && al_truthy(framed) && al_truthy(xav_flag_pm(f4, int64_t{1024}))) {
        return xav_amir_uninit_below_window(
          al_fx_add(rsp, int64_t{8}),
          int64_t{-8},
          nslots,
          rslots,
          true
        );
      } else {
        return rslots;
      }
    }(),
    soffs1,
    naux,
    nnfx,
    nfpm,
    nub,
    num,
    ncd
  );
  if (al_truthy(ipra_call_p) && (!((al_shr(sw, int64_t{32}) & int64_t{2}) == int64_t{0}))) {
    const auto fkeep = ((al_at_c<14>(st) | gset) & (al_truthy(writes_rax) ? int64_t{4038} : int64_t{4039}));
    return xav_amir_st_cfi(nst, (al_at_c<14>(nst) | fkeep), al_at_c<15>(nst), al_at_c<16>(nst));
  } else {
    return nst;
  }
}

/// "" or why call or trap transfer `op` to `tgt` (state `st` before it) may reach rt_restore_heap_regs, which reloads r12
/// and r13 as the `[rbp-8]` word of every frame on the rbp chain names, while rbp names this frame but `[rbp-8]` is not
/// its verified prologue word, so a word earlier code left there (a forged `0x5A5A5A__`) would hijack r12/r13. After
/// `mov rbp, rsp` (rsp -8) until the prologue push-i, only a `call` of a trap may run: its own return address fills
/// `[rbp-8]` (the compiler's trap frame `push rbp; mov rbp, rsp; call trap`). After `mov rsp, rbp` frees the word,
/// nothing may until `pop rbp` (flag 32768).
// local
[[nodiscard]] std::string xav_amir_fp_hdr_err(XaiAmirSt st, int64_t op, auto tgt, std::string fn_name, int64_t idx) {
  const auto fl = al_at_c<2>(st);
  if (al_truthy(xav_flag_pm(fl, int64_t{1})) &&
    (!(al_truthy(xav_flag_pm(fl, int64_t{2})))) &&
    (!((op == int64_t{9}) && (al_at_c<0>(st) == int64_t{-8}) && al_truthy(xav_trap_label_p(tgt))))) {
    return al_cat(fn_name, "@", al_str(idx), ": R4 violation: call/trap ", al_if(al_is_null(tgt), [&]() { return "<indirect>"; }, [&]() { return al_str(tgt); }), " before the prologue push-i writes the frame header [rbp-8]");
  } else if (al_truthy(xav_flag_pm(fl, int64_t{32768}))) {
    return al_cat(fn_name, "@", al_str(idx), ": R4 violation: call/trap ", al_if(al_is_null(tgt), [&]() { return "<indirect>"; }, [&]() { return al_str(tgt); }), " after mov rsp, rbp freed the frame header [rbp-8] that rbp still names");
  } else {
    return "";
  }
}

/// Check whether a call or trap transfer to `tgt` is permitted while `r12`/`r13` is borrowed (`fpm[38]` or
/// `fpm[39] != 0`): framed `0x5A5A5A__` callers allow `rt_restore_heap_regs`-backed noreturn traps and `mir-nhr`
/// callees; unframed compact `push r12`/`r13` callers allow only trap-free `mir-nhr` callees (`tk == 0`), or
/// `ipra-noreturn` fatal traps (`tk <= 1`) inside closed-world `--strict-unpriv` no-TC dumps. Returns `""` or why.
// local
[[nodiscard]] std::string xav_amir_nhr_call_err(int64_t op, auto tgt, bool framed, XaiFpMap fpm, bool is_trap, bool is_local_nogc, AlVal rt_tbls, std::string fn_name, int64_t idx) {
  if ((al_len(fpm) == int64_t{0}) ||
    ((!(al_has(fpm, int64_t{38}))) &&
      (al_map_get_or(fpm, int64_t{39}, int64_t{0}) == int64_t{0}))) {
    return "";
  } else {
    const auto strict_noalloc = xav_rt_tbl(rt_tbls, int64_t{0}, AlMap{});
    const auto mir_nhr = xav_rt_tbl(rt_tbls, int64_t{5}, nullptr);
    const auto strict_p = xav_rt_strict_unpriv_p(rt_tbls);
    const auto dump_no_tc = xav_rt_tbl(rt_tbls, int64_t{14}, nullptr);
    const auto framed_nhr = al_and(framed, [&]() -> AlVal { return al_has(fpm, int64_t{38}); });
    const auto closed_fatal_ok = al_and(
      (!framed),
      [&]() -> AlVal {
        return al_and(strict_p, [&]() -> AlVal { return dump_no_tc; });
      }
    );
    const auto tnm = al_if(al_is_null(tgt), [&]() { return "<indirect>"; }, [&]() { return al_str(tgt); });
    if (is_trap) {
      if (al_truthy(framed_nhr)) {
        return "";
      } else if (al_truthy(closed_fatal_ok) && al_is_str(tgt) && al_truthy(xav_amir_ipra_noreturn_p(tgt))) {
        return "";
      } else {
        return al_cat(fn_name, "@", al_str(idx), ": R4 violation: unwinding/non-restorable trap ", tnm, " while r12/r13 borrowed");
      }
    } else if (op == int64_t{59}) {
      return al_cat(fn_name, "@", al_str(idx), ": R4 violation: heap-register-clobbering call <indirect> while r12/r13 borrowed");
    } else if (al_truthy(framed_nhr) &&
      al_is_str(tgt) &&
      al_truthy(xav_amir_rt_nhr_safe_p(tgt, strict_noalloc))) {
      return "";
    } else if (is_local_nogc && al_is_str(tgt)) {
      const auto ctk = al_map_get_or(mir_nhr, tgt, int64_t{2});
      if (al_truthy(framed_nhr)) {
        return "";
      } else if (ctk == int64_t{0}) {
        return "";
      } else if (al_truthy(closed_fatal_ok) && (ctk <= int64_t{1})) {
        return "";
      } else {
        return al_cat(fn_name, "@", al_str(idx), ": R4 violation: trap-reaching call ", tnm, " while r12/r13 compact-saved");
      }
    } else {
      return al_cat(fn_name, "@", al_str(idx), ": R4 violation: heap-register-clobbering call ", tnm, " while r12/r13 borrowed");
    }
  }
}

/// Transfer for call (9) / call-r (59): R1 and R4 checks at the safepoint, then the post-call clobbered state.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_amir_step_call(std::vector<AlVal> ins, auto prev_ins, XaiAmirSt st, std::string fn_name, int64_t idx, auto meta_ngc, AlVal rt_tbls, XaiStrIntMap l2b, XaiStrSet code_lbls, int64_t sw, int64_t f4, auto soffs1, int64_t am1, int64_t b1, int64_t aux1) {
  const auto op = al_head(ins);
  const auto rsp = al_at_c<0>(st);
  const auto nslots = al_at_c<1>(st);
  const auto flags = al_at_c<2>(st);
  const auto vk = al_at_c<5>(st);
  const auto rslots = al_at_c<6>(st);
  const auto fpm = al_at_c<10>(st);
  const auto framed = xav_flag_pm(flags, int64_t{1});
  const auto has_pushi = xav_flag_pm(flags, int64_t{2});
  const auto strict_noalloc = xav_rt_tbl(rt_tbls, int64_t{0}, AlMap{});
  const auto mir_nhr = xav_rt_tbl(rt_tbls, int64_t{5}, nullptr);
  const auto gc_lo = al_fx_mul(int64_t{-8}, al_fx_add(nslots, int64_t{1}));
  const auto nhi = al_if((xav_hi(flags) > nslots), [&]() { return xav_hi(flags); }, [&]() { return nslots; });
  const auto tgt = al_if((op == int64_t{9}), [&]() { return xav_i1(ins); }, [&]() { return nullptr; });
  const auto is_trap = al_and((!al_is_null(tgt)), [&]() -> AlVal { return xav_trap_label_p(tgt); });
  const auto is_local_nogc = ((op == int64_t{9}) && al_is_str(tgt) && (!al_is_null(mir_nhr)) && al_has(mir_nhr, tgt));
  const auto is_gc_call = ((!al_truthy(is_trap)) &&
    (al_is_null(tgt) || ((!(al_has(strict_noalloc, tgt))) && (!al_truthy(is_local_nogc)))));
  const auto perr = xav_amir_call_prov_err(
    op,
    al_if((op == int64_t{59}), [&]() { return xav_i1(ins); }, [&]() { return tgt; }),
    st,
    rt_tbls,
    fn_name,
    idx
  );
  const auto nhr_cerr = xav_amir_nhr_call_err(
    op,
    tgt,
    al_truthy(framed),
    fpm,
    al_truthy(is_trap),
    al_truthy(is_local_nogc),
    rt_tbls,
    fn_name,
    idx
  );
  if ((rsp > int64_t{0}) || (!((rsp & int64_t{7}) == int64_t{0}))) {
    return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": unaligned/positive rsp=", al_str(rsp), " at call"));
  } else if ((!al_truthy(framed)) &&
    (!al_truthy(is_trap)) &&
    al_truthy(is_local_nogc) &&
    (!((rsp & int64_t{15}) == int64_t{8}))) {
    return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": unaligned rsp=", al_str(rsp), " at unframed call (need rsp == -8 mod 16)"));
  } else if ((op == int64_t{59}) &&
    (al_len(fpm) > int64_t{0}) &&
    (!((al_map_get_or(fpm, int64_t{36}, int64_t{0}) & xav_bitm(xav_i1(ins))) == int64_t{0}))) {
    return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": forbidden indirect call-r to local code label"));
  } else if ((op == int64_t{9}) &&
    (al_len(fpm) > int64_t{0}) &&
    al_truthy(xav_amir_llbl_reg_p(fpm, xav_amir_tramp_target_reg(tgt)))) {
    return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": forbidden indirect transfer through ", tgt, " to local code label in ", xav_reg_name(xav_amir_tramp_target_reg(tgt))));
  } else if (al_truthy(is_trap) &&
    al_equal(tgt, "rt_unwind_return") &&
    (!(al_equal(xav_amir_deliver_err(st, int64_t{1}), "")))) {
    return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": ", xav_amir_deliver_err(st, int64_t{1})));
  } else if (al_truthy(xav_amir_nhr_unsaved_decl_p(fpm))) {
    return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": R4 violation: call/trap ", al_if(al_is_null(tgt), [&]() { return "<indirect>"; }, [&]() { return tgt; }), " before declared r12/r13 save"));
  } else if (!(al_equal(nhr_cerr, ""))) {
    return std::make_tuple(nullptr, st, nhr_cerr);
  } else if ((!al_truthy(is_gc_call)) &&
    (!(al_equal(xav_amir_fp_hdr_err(st, op, tgt, fn_name, idx), "")))) {
    return std::make_tuple(nullptr, st, xav_amir_fp_hdr_err(st, op, tgt, fn_name, idx));
  } else if (al_truthy(is_trap) && (!(al_equal(perr, "")))) {
    return std::make_tuple(nullptr, st, perr);
  } else if (al_truthy(is_trap)) {
    return std::make_tuple(true, xav_amir_st_fin(ins, prev_ins, st, sw, l2b, code_lbls, st), nullptr);
  } else if (al_truthy(is_gc_call) && (!(al_truthy(framed) && al_truthy(has_pushi)))) {
    return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": R4 violation: GC-capable call ", al_if(al_is_null(tgt), [&]() { return "<indirect>"; }, [&]() { return tgt; }), " without counted frame header"));
  } else if (al_truthy(is_gc_call) &&
    (meta_ngc > int64_t{0}) &&
    (nslots < meta_ngc) &&
    (!(al_truthy(xav_flag_pm(f4, int64_t{1024}))))) {
    return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": R4 violation: push-i nslots=", al_str(nslots), " smaller than required GC slots ", al_str(meta_ngc)));
  } else if (al_truthy(is_gc_call) &&
    (nhi > int64_t{0}) &&
    (rsp > al_fx_mul(int64_t{-8}, al_fx_add(nhi, int64_t{2})))) {
    return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": R4 violation: nslots=", al_str(nhi), " exceeds allocated stack rsp=", al_str(rsp)));
  } else if (al_truthy(is_gc_call) &&
    (nhi > int64_t{0}) &&
    al_truthy(xav_amir_rslots_bad_p(rslots, framed, has_pushi, nslots, nhi))) {
    return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": R1 violation: raw/uninit value live in GC-root slot at call ", al_if(al_is_null(tgt), [&]() { return "<indirect>"; }, [&]() { return tgt; })));
  } else if (al_truthy(is_gc_call) &&
    (nhi > int64_t{0}) &&
    ((al_truthy(xav_flag_pm(f4, int64_t{8})) && (xav_vk_get(vk, int64_t{3}) == int64_t{2})) ||
      (al_truthy(xav_flag_pm(f4, int64_t{16})) && (xav_vk_get(vk, int64_t{14}) == int64_t{2})) ||
      (al_truthy(xav_flag_pm(f4, int64_t{32})) && (xav_vk_get(vk, int64_t{15}) == int64_t{2})))) {
    return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": R1 violation: raw unboxed value in callee-saved GC root reg at call ", al_if(al_is_null(tgt), [&]() { return "<indirect>"; }, [&]() { return tgt; })));
  } else if (al_truthy(is_gc_call) &&
    al_truthy(xav_flag_pm(f4, int64_t{1024})) &&
    al_truthy(framed) &&
    (meta_ngc > int64_t{0}) &&
    (!(al_equal(xav_amir_fpm_uncounted_gc_err(fpm, int64_t{0}, nslots, meta_ngc, gc_lo), "")))) {
    return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": ", xav_amir_fpm_uncounted_gc_err(fpm, int64_t{0}, nslots, meta_ngc, gc_lo)));
  } else if (!(al_equal(perr, ""))) {
    return std::make_tuple(nullptr, st, perr);
  } else {
    return std::make_tuple(true, xav_amir_call_post_st(
      ins,
      prev_ins,
      st,
      fn_name,
      tgt,
      al_truthy(is_gc_call),
      rt_tbls,
      l2b,
      code_lbls,
      sw,
      f4,
      soffs1,
      am1,
      b1,
      aux1
    ), nullptr);
  }
}

/// Post-call slot-13 word: a user call marks every caller-saved GPR it may leave behind (`gset`) dead and any other
/// call keeps the dead marks of registers it does not return (`gclr`); a multi-value count set or published before
/// the call turns bad; `cd.adr` clears clobbered GPRs, `cd.ptr60` clears clobbered GPRs (and `rax` when overwritten)
/// and sets bit 0 when `tgt` returns a non-fixnum pointer, and sticky bit 20 / bits 53..55 (`k57..59`) are preserved.
// local
[[nodiscard]] int64_t xav_amir_call_dead_cd(int64_t cd, auto tgt, int64_t gset, int64_t gclr) {
  const auto wrs = al_equal(tgt, "rt_x64_wr_slow");
  const auto wcall = (gset | gclr);
  const auto c0 = xav_cd_dead(cd);
  const auto cprev = (c0 & ((gclr ^ int64_t{65535}) & int64_t{65535}));
  const auto c1 = al_if((al_truthy(xav_mv_user_call_p(tgt)) || al_truthy(wrs)), [&]() { return (cprev | gset); }, [&]() { return cprev; });
  const auto mv0 = xav_cd_mv(cd);
  const auto mv1 = [&]() -> AlVal {
    if (al_truthy(wrs)) {
      return mv0;
    } else if ((mv0 & int64_t{7}) >= int64_t{2}) {
      return (mv0 | int64_t{8});
    } else {
      return int64_t{0};
    }
  }();
  const auto a0 = xav_cd_adr(cd);
  const auto a1 = (a0 & ((wcall ^ int64_t{65535}) & int64_t{65535}));
  const auto p0 = xav_cd_ptr60(cd);
  const auto p_cl = (p0 & (((wcall | (al_truthy(xav_rt_nonfx_ret_p(tgt)) ? int64_t{1} : int64_t{0})) ^ int64_t{65535}) & int64_t{65535}));
  const auto p1 = al_if((al_truthy(xav_cd_np60_p(cd)) && al_truthy(xav_rt_nonfx_ret_p(tgt))), [&]() { return (p_cl | int64_t{1}); }, [&]() { return p_cl; });
  if ((c1 == c0) && (mv1 == mv0) && (a1 == a0) && (p1 == p0)) {
    return cd;
  } else {
    return (c1 | (al_shl(mv1, int64_t{16}) | ((cd & int64_t{135107988822163456LL}) | (al_shl(a1, int64_t{21}) | al_shl(p1, int64_t{37})))));
  }
}

/// True when any callee-saved register remains dirty or still has an unpopped compact save slot at function exit.
// local
[[nodiscard]] bool xav_amir_cs_unrestored_p(int64_t f4, XaiFpMap fpm1, auto soffs1) {
  return ((!((f4 & int64_t{448}) == int64_t{0})) ||
    al_truthy(xav_amir_nhr_dirty_p(fpm1)) ||
    (!al_is_null(soffs1)) ||
    ((al_len(fpm1) > int64_t{0}) &&
      (!(al_map_get_or(fpm1, int64_t{39}, int64_t{0}) == int64_t{0}))));
}

/// Shared trap-jump check for `jcc` (`op 5/6`) and `jmp` (`op 7/8`): verifies `rt_unwind_return` delivery,
/// declared `r12`/`r13` saves, the frame header word (xav-amir-fp-hdr-err) and `xav-amir-nhr-call-err` in a single
/// evaluation. Returns `""` on pass or why.
// local
[[nodiscard]] std::string xav_amir_trap_jmp_err(int64_t op, auto tgt, XaiAmirSt st, bool framed, XaiFpMap fpm, AlVal rt_tbls, std::string fn_name, int64_t idx) {
  if (al_equal(tgt, "rt_unwind_return") &&
    (!(al_equal(xav_amir_deliver_err(st, int64_t{1}), "")))) {
    return al_cat(fn_name, "@", al_str(idx), ": ", xav_amir_deliver_err(st, int64_t{1}));
  } else if (al_truthy(xav_trap_label_p(tgt)) && al_truthy(xav_amir_nhr_unsaved_decl_p(fpm))) {
    return al_cat(fn_name, "@", al_str(idx), ": R4 violation: trap jump ", al_str(tgt), " before declared r12/r13 save");
  } else if (al_truthy(xav_trap_label_p(tgt)) &&
    (!(al_equal(xav_amir_fp_hdr_err(st, op, tgt, fn_name, idx), "")))) {
    return xav_amir_fp_hdr_err(st, op, tgt, fn_name, idx);
  } else if (al_truthy(xav_trap_label_p(tgt))) {
    return xav_amir_nhr_call_err(op, tgt, framed, fpm, true, false, rt_tbls, fn_name, idx);
  } else {
    return "";
  }
}

/// Transfer for conditional tail jcc, ret (21), jmp (7/8) and jmp-r (60) R3 checks; every other instruction updates
/// the value kinds and raw slots (xav-amir-update-vkind). `wm-fl` packs wmask (0..15), is-jtbl-last (bit 16), mv-cmov-p (bit 17).
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_amir_step_ctl(std::vector<AlVal> ins, auto prev_ins, int64_t prev_vk, int64_t prev_aux, int64_t prev_nfx, XaiAmirSt st, std::string fn_name, int64_t idx, XaiStrIntMap l2b, XaiStrSet code_lbls, AlVal rt_tbls, int64_t wm_fl, int64_t f4, auto soffs1, int64_t am1, int64_t b1, int64_t aux1, XaiFpMap fpm1, int64_t cd1, int64_t sw) {
  const auto op = al_head(ins);
  const auto rsp = al_at_c<0>(st);
  const auto nslots = al_at_c<1>(st);
  const auto flags = al_at_c<2>(st);
  const auto amask = al_at_c<3>(st);
  const auto vk = al_at_c<5>(st);
  const auto rslots = al_at_c<6>(st);
  const auto aux = al_at_c<8>(st);
  const auto nfx = al_at_c<9>(st);
  const auto fpm = al_at_c<10>(st);
  const auto ubnds = al_at_c<11>(st);
  const auto um = al_at_c<12>(st);
  const auto framed = xav_flag_pm(flags, int64_t{1});
  const auto has_pushi = xav_flag_pm(flags, int64_t{2});
  const auto rbp_saved = xav_flag_pm(flags, int64_t{4});
  const auto nhi = al_if((xav_hi(flags) > nslots), [&]() { return xav_hi(flags); }, [&]() { return nslots; });
  const auto wmask = (wm_fl & int64_t{65535});
  const auto is_jtbl_last = (!((wm_fl & int64_t{65536}) == int64_t{0}));
  const auto mv_cmov_p = (!((wm_fl & int64_t{131072}) == int64_t{0}));
  const auto jcc_terr = [&]() -> AlVal {
    if ((op == int64_t{5}) || (op == int64_t{6})) {
      return xav_amir_trap_jmp_err(
        op,
        xav_i2(ins),
        st,
        al_truthy(framed),
        fpm,
        rt_tbls,
        fn_name,
        idx
      );
    } else {
      return "";
    }
  }();
  if (!(al_equal(jcc_terr, ""))) {
    return std::make_tuple(nullptr, st, jcc_terr);
  } else if (((op == int64_t{5}) || (op == int64_t{6})) &&
    (!(al_has(l2b, xav_lbl_key(xav_i2(ins))))) &&
    (!al_truthy(xav_trap_label_p(xav_i2(ins)))) &&
    ((!(rsp == int64_t{0})) ||
      al_truthy(framed) ||
      al_truthy(rbp_saved) ||
      xav_amir_cs_unrestored_p(f4, fpm1, soffs1) ||
      ((al_len(fpm) > int64_t{0}) && al_is_pair(al_map_get_or(fpm, int64_t{35}, nullptr))))) {
    return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": R3 violation: conditional tail jcc to ", al_str(xav_i2(ins)), [&]() -> AlVal {
      if (!(rsp == int64_t{0})) {
        return al_cat(" with rsp=", al_str(rsp));
      } else if (al_truthy(framed) || al_truthy(rbp_saved)) {
        return " with unpopped frame";
      } else if (xav_amir_cs_unrestored_p(f4, fpm1, soffs1)) {
        return " with dirty callee-saved reg";
      } else {
        return " with a catch record still installed";
      }
    }()));
  } else if (((op == int64_t{5}) || (op == int64_t{6})) &&
    (!(al_has(l2b, xav_lbl_key(xav_i2(ins))))) &&
    (!(al_equal(xav_amir_call_prov_err(op, xav_i2(ins), st, rt_tbls, fn_name, idx), "")))) {
    return std::make_tuple(nullptr, st, xav_amir_call_prov_err(op, xav_i2(ins), st, rt_tbls, fn_name, idx));
  } else if (op == int64_t{21}) {
    if (!(rsp == int64_t{0})) {
      return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": R3 violation: ret with non-zero rsp=", al_str(rsp)));
    } else if (al_truthy(framed) || al_truthy(rbp_saved)) {
      return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": R3 violation: ret with unpopped frame"));
    } else if (xav_amir_cs_unrestored_p(f4, fpm1, soffs1)) {
      return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": R3 violation: ret with unrestored callee-saved reg"));
    } else if ((al_len(fpm) > int64_t{0}) && al_is_pair(al_map_get_or(fpm, int64_t{35}, nullptr))) {
      return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": R3 violation: ret with a catch record still installed"));
    } else if (!(al_equal(xav_amir_ret_prov_err(st, fn_name, idx), ""))) {
      return std::make_tuple(nullptr, st, xav_amir_ret_prov_err(st, fn_name, idx));
    } else {
      return std::make_tuple(true, xav_amir_mk_stf(
        ins,
        prev_ins,
        st,
        sw,
        l2b,
        code_lbls,
        rsp,
        nslots,
        f4,
        am1,
        b1,
        vk,
        rslots,
        soffs1,
        aux1,
        nfx,
        fpm1,
        ubnds,
        um,
        cd1
      ), nullptr);
    }
  } else if ((op == int64_t{7}) || (op == int64_t{8})) {
    const auto tgt = xav_i1(ins);
    const auto jmp_terr = xav_amir_trap_jmp_err(op, tgt, st, al_truthy(framed), fpm, rt_tbls, fn_name, idx);
    if (!(al_equal(jmp_terr, ""))) {
      return std::make_tuple(nullptr, st, jmp_terr);
    } else if (al_equal(tgt, "rt_x64_wr_slow")) {
      return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": forbidden tail jump to call-only runtime leaf: rt_x64_wr_slow"));
    } else if ((al_len(fpm) > int64_t{0}) &&
      al_truthy(xav_amir_llbl_reg_p(fpm, xav_amir_tramp_target_reg(tgt)))) {
      return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": forbidden indirect transfer through ", tgt, " to local code label in ", xav_reg_name(xav_amir_tramp_target_reg(tgt))));
    } else if (al_has(l2b, xav_lbl_key(tgt))) {
      return std::make_tuple(true, xav_amir_mk_stf(
        ins,
        prev_ins,
        st,
        sw,
        l2b,
        code_lbls,
        rsp,
        nslots,
        xav_flag_clr(f4, int64_t{512}),
        am1,
        b1,
        vk,
        rslots,
        soffs1,
        aux1,
        nfx,
        fpm1,
        ubnds,
        um,
        cd1
      ), nullptr);
    } else if (al_truthy(xav_trap_label_p(tgt))) {
      if (!(al_equal(xav_amir_call_prov_err(op, tgt, st, rt_tbls, fn_name, idx), ""))) {
        return std::make_tuple(nullptr, st, xav_amir_call_prov_err(op, tgt, st, rt_tbls, fn_name, idx));
      } else {
        return std::make_tuple(true, xav_amir_mk_stf(
          ins,
          prev_ins,
          st,
          sw,
          l2b,
          code_lbls,
          rsp,
          nslots,
          xav_flag_clr(f4, int64_t{512}),
          am1,
          b1,
          vk,
          rslots,
          soffs1,
          aux1,
          nfx,
          fpm1,
          ubnds,
          um,
          cd1
        ), nullptr);
      }
    } else if (!(rsp == int64_t{0})) {
      return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": R3 violation: tail jmp to ", al_str(tgt), " with rsp=", al_str(rsp)));
    } else if (al_truthy(framed) || al_truthy(rbp_saved)) {
      return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": R3 violation: tail jmp to ", al_str(tgt), " with unpopped frame"));
    } else if (xav_amir_cs_unrestored_p(f4, fpm1, soffs1)) {
      return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": R3 violation: tail jmp to ", al_str(tgt), " with dirty callee-saved reg"));
    } else if ((al_len(fpm) > int64_t{0}) && al_is_pair(al_map_get_or(fpm, int64_t{35}, nullptr))) {
      return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": R3 violation: tail jmp to ", al_str(tgt), " with a catch record still installed"));
    } else if (!(al_equal(xav_amir_call_prov_err(op, tgt, st, rt_tbls, fn_name, idx), ""))) {
      return std::make_tuple(nullptr, st, xav_amir_call_prov_err(op, tgt, st, rt_tbls, fn_name, idx));
    } else {
      return std::make_tuple(true, xav_amir_mk_stf(
        ins,
        prev_ins,
        st,
        sw,
        l2b,
        code_lbls,
        rsp,
        nslots,
        f4,
        am1,
        b1,
        vk,
        rslots,
        soffs1,
        aux1,
        nfx,
        fpm1,
        ubnds,
        um,
        cd1
      ), nullptr);
    }
  } else if (op == int64_t{60}) {
    if (al_truthy(is_jtbl_last)) {
      return std::make_tuple(true, xav_amir_mk_stf(
        ins,
        prev_ins,
        st,
        sw,
        l2b,
        code_lbls,
        rsp,
        nslots,
        xav_flag_clr(f4, int64_t{512}),
        am1,
        b1,
        vk,
        rslots,
        soffs1,
        aux1,
        nfx,
        fpm1,
        ubnds,
        um,
        cd1
      ), nullptr);
    } else if ((al_len(fpm) > int64_t{0}) &&
      (!((al_map_get_or(fpm, int64_t{36}, int64_t{0}) & xav_bitm(xav_i1(ins))) == int64_t{0}))) {
      return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": forbidden indirect jmp-r to local code label"));
    } else if (!(rsp == int64_t{0})) {
      return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": R3 violation: indirect tail jmp-r with rsp=", al_str(rsp)));
    } else if (al_truthy(framed) || al_truthy(rbp_saved)) {
      return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": R3 violation: indirect tail jmp-r with unpopped frame"));
    } else if (xav_amir_cs_unrestored_p(f4, fpm1, soffs1)) {
      return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": R3 violation: indirect tail jmp-r with dirty callee-saved reg"));
    } else if ((al_len(fpm) > int64_t{0}) && al_is_pair(al_map_get_or(fpm, int64_t{35}, nullptr))) {
      return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": R3 violation: indirect tail jmp-r with a catch record still installed"));
    } else if (!(al_equal(xav_amir_call_prov_err(op, xav_i1(ins), st, rt_tbls, fn_name, idx), ""))) {
      return std::make_tuple(nullptr, st, xav_amir_call_prov_err(op, xav_i1(ins), st, rt_tbls, fn_name, idx));
    } else {
      return std::make_tuple(true, xav_amir_mk_stf(
        ins,
        prev_ins,
        st,
        sw,
        l2b,
        code_lbls,
        rsp,
        nslots,
        f4,
        am1,
        b1,
        vk,
        rslots,
        soffs1,
        aux1,
        nfx,
        fpm1,
        ubnds,
        um,
        cd1
      ), nullptr);
    }
  } else {
    if (!((wmask & int64_t{16}) == int64_t{0})) {
      return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": unauthorized write to rsp"));
    } else if (al_truthy(mv_cmov_p)) {
      const auto d = xav_i2(ins);
      const auto s = xav_i3(ins);
      const auto nvk = xav_vk_set(vk, d, int64_t{1});
      const auto nnfx = xav_nilm_put(
        xav_nfx_put(
          nfx,
          d,
          al_or(xav_nfx_p(nfx, d), [&]() -> AlVal { return xav_nfx_p(nfx, s); })
        ),
        d,
        al_and(xav_nilm_p(nfx, d), [&]() -> AlVal { return xav_nilm_p(nfx, s); })
      );
      const auto cf0 = xav_fpm_del_reg(fpm1, d);
      const auto cf1 = al_if(((al_len(fpm) > int64_t{0}) && al_has(fpm, s)), [&]() { return al_put(cf0, d, al_sym("raw")); }, [&]() { return cf0; });
      const auto cf2 = al_if(((al_len(fpm) > int64_t{0}) && al_has(fpm, al_fx_add(s, int64_t{16}))), [&]() { return al_put(cf1, al_fx_add(d, int64_t{16}), al_sym("raw")); }, [&]() { return cf1; });
      const auto cm0 = xav_cd_dead(cd1);
      const auto cm1 = (cm0 & ((xav_bitm(d) ^ int64_t{65535}) & int64_t{65535}));
      const auto cm2 = al_if(((xav_cd_dead(al_at_c<13>(st)) & xav_bitm(s)) == int64_t{0}), [&]() { return cm1; }, [&]() { return (cm1 | xav_bitm(d)); });
      const auto ncd0 = al_if((cm2 == cm0), [&]() { return cd1; }, [&]() { return xav_cd_pack(cm2, xav_cd_mv(cd1), cd1); });
      const auto ncd = al_if(al_truthy(xav_amir_adr_reg_p(s, amask, aux, fpm, al_at_c<13>(st))), [&]() { return ncd0; }, [&]() { return xav_cd_clr_adr(ncd0, xav_bitm(d)); });
      return std::make_tuple(true, xav_amir_mk_stf(
        ins,
        prev_ins,
        st,
        sw,
        l2b,
        code_lbls,
        rsp,
        nslots,
        xav_flag_clr(f4, int64_t{512}),
        am1,
        b1,
        nvk,
        rslots,
        soffs1,
        aux1,
        nnfx,
        cf2,
        ubnds,
        um,
        ncd
      ), nullptr);
    } else {
      const auto [nvk0, nrslots, nnfx0] = xav_amir_update_vkind(
        ins,
        prev_ins,
        prev_vk,
        prev_aux,
        prev_nfx,
        rsp,
        framed,
        has_pushi,
        nhi,
        amask,
        aux,
        vk,
        rslots,
        nfx,
        code_lbls,
        fpm,
        al_at_c<13>(st)
      );
      const auto nfl = xav_flag_clr(f4, int64_t{512});
      const auto raw_ld = al_and(
        ((op == int64_t{2}) ||
          (op == int64_t{70}) ||
          (op == int64_t{44}) ||
          (op == int64_t{187}) ||
          (op == int64_t{72}) ||
          (op == int64_t{73}) ||
          (op == int64_t{74})),
        [&]() -> AlVal {
          return xav_amir_raw_load_p(ins, st, xav_flag_pm(f4, int64_t{1024}), aux1);
        }
      );
      const auto ldst = al_if(al_truthy(raw_ld), [&]() { return xav_amir_load_dst(ins); }, [&]() { return int64_t{-1}; });
      const auto nvk = al_if(al_truthy(raw_ld), [&]() { return xav_vk_set(nvk0, ldst, int64_t{2}); }, [&]() { return nvk0; });
      const auto nnfx1 = xav_amir_step_nilm(ins, st, wmask, nnfx0);
      const auto nnfx = al_if(al_truthy(raw_ld), [&]() { return xav_nilm_put(xav_nfx_clr(nnfx1, ldst), ldst, nullptr); }, [&]() { return nnfx1; });
      const auto ncd = al_if(al_truthy(raw_ld), [&]() { return xav_cd_clr_ptr60(cd1, xav_bitm(ldst)); }, [&]() { return cd1; });
      return std::make_tuple(true, xav_amir_mk_stf(
        ins,
        prev_ins,
        st,
        (sw & int64_t{-17179869185LL}),
        l2b,
        code_lbls,
        rsp,
        nslots,
        nfl,
        am1,
        b1,
        nvk,
        nrslots,
        soffs1,
        aux1,
        nnfx,
        fpm1,
        ubnds,
        um,
        ncd
      ), nullptr);
    }
  }
}

/// Mark every GPR whose bit is set in `mask` tagged (`1`): on a fixnum-guard edge those registers are proven to hold a
/// value with its low 3 bits clear, i.e. a valid fixnum, whatever raw producer (imul by an odd constant, add of a raw
/// operand) last wrote them, so R1 may root them and arithmetic on two of them stays tagged.
[[nodiscard]] int64_t xav_vk_fx_mask_loop(int64_t vk, int64_t mask, int64_t r) {
  if (r >= int64_t{16}) {
    return vk;
  } else {
    return xav_vk_fx_mask_loop(
      al_if(((mask & xav_bit(r)) == int64_t{0}), [&]() { return vk; }, [&]() { return xav_vk_set(vk, r, int64_t{1}); }),
      mask,
      al_fx_add(r, int64_t{1})
    );
  }
}

/// Drop from a fixnum-guard mask the registers R2-03 keeps raw even when their low bits are clear: rsp, rbp, unborrowed
/// r12/r13 (`xav-amir-fixed-adr-mask`), frame- and TC-derived copies (`fpm`, field 10), allocation-pointer copies
/// (`amask`, field 3), untagged heap-object pointers (`aux >> 32`, field 8), local code labels or exact label addresses
/// (fpm keys 36, 37), and extra address-provenance registers (`cd.adr`, slot 13 bits 21..36) of state `st`.
[[nodiscard]] int64_t xav_fx_vk_mask(int64_t mask, XaiAmirSt st) {
  const auto fpm = al_at_c<10>(st);
  const auto deny = (xav_amir_fixed_adr_mask(fpm) | ((al_at_c<3>(st) & int64_t{65535}) | ((al_shr(al_at_c<8>(st), int64_t{32}) & int64_t{65535}) | (xav_cd_adr(al_at_c<13>(st)) | al_if(al_truthy(xav_fpm_bare_p(fpm)), [&]() { return int64_t{0}; }, [&]() { return (al_map_get_or(fpm, int64_t{36}, int64_t{0}) | al_map_get_or(fpm, int64_t{37}, int64_t{0})); })))));
  return xav_fx_vk_mask_loop((mask & (deny ^ int64_t{65535})), fpm, int64_t{0});
}

/// Clear the bits of `mask` whose register has a frame-pointer or thread-context provenance entry in `fpm`.
[[nodiscard]] int64_t xav_fx_vk_mask_loop(int64_t mask, XaiFpMap fpm, int64_t r) {
  if ((r >= int64_t{16}) || al_truthy(xav_fpm_bare_p(fpm))) {
    return mask;
  } else if ((!((mask & xav_bitm(r)) == int64_t{0})) &&
    (al_has(fpm, r) || al_has(fpm, al_fx_add(r, int64_t{16})))) {
    return xav_fx_vk_mask_loop((mask ^ xav_bitm(r)), fpm, al_fx_add(r, int64_t{1}));
  } else {
    return xav_fx_vk_mask_loop(mask, fpm, al_fx_add(r, int64_t{1}));
  }
}

/// Set the value-kind of every GPR whose bit is set in `mask` to raw (`2`) after a call or exception clobber.
[[nodiscard]] int64_t xav_vk_clobber_mask_loop(int64_t vk, int64_t mask, int64_t r) {
  if ((mask == int64_t{0}) || (r >= int64_t{16})) {
    return vk;
  } else if ((mask & int64_t{1}) == int64_t{0}) {
    return xav_vk_clobber_mask_loop(vk, al_shr(mask, int64_t{1}), al_fx_add(r, int64_t{1}));
  } else {
    return xav_vk_clobber_mask_loop(
      xav_vk_set(vk, r, int64_t{2}),
      al_shr(mask, int64_t{1}),
      al_fx_add(r, int64_t{1})
    );
  }
}

/// Return true when `ins` is a multi-value nil-clamping `cmovle` right after `cmp r11, k`
/// with proven `gs:[224] == rsp`, `r11 == gs:[216]`, and a tagged fallback operand `src`.
[[nodiscard]] bool xav_amir_mv_cmov_ok_p(auto prev_ins, std::vector<AlVal> ins, bool mv_cnt_ok, int64_t vk) {
  return (mv_cnt_ok &&
    (!al_is_null(prev_ins)) &&
    (al_head(prev_ins) == int64_t{10}) &&
    (al_nth(int64_t{1}, prev_ins) == int64_t{11}) &&
    (al_head(ins) == int64_t{76}) &&
    al_equal(al_nth(int64_t{1}, ins), "le") &&
    (xav_vk_get(vk, al_nth(int64_t{3}, ins)) == int64_t{1}) &&
    al_truthy([&]() -> AlVal {
      const auto k = al_nth(int64_t{2}, prev_ins);
      const auto d = al_nth(int64_t{2}, ins);
      return (((k == int64_t{1}) && (d == int64_t{2})) ||
        ((k == int64_t{2}) && (d == int64_t{1})) ||
        ((k == int64_t{3}) && (d == int64_t{8})));
    }()));
}

/// Return true when basic block `[s, e)` ends with `(70 r 224) (22 r 4) (5|6 "ne" lbl)` (`lbl != fall-blk`),
/// proving `gs:[224] == rsp` (multi-value return active for this frame) on the fallthrough edge.
[[nodiscard]] bool xav_amir_fallthrough_mv_marker_p(XaiInstVec imap, int64_t s, int64_t e, XaiStrIntMap l2b, int64_t fall_blk) {
  return ((al_fx_sub(e, s) >= int64_t{3}) &&
    al_truthy([&]() -> AlVal {
      const auto i2 = al_at(imap, al_fx_sub(e, int64_t{3}));
      const auto i1 = al_at(imap, al_fx_sub(e, int64_t{2}));
      const auto i0 = al_at(imap, al_fx_sub(e, int64_t{1}));
      return al_and(
        (al_head(i2) == int64_t{70}),
        [&]() -> AlVal {
          return al_and(
            (al_nth(int64_t{2}, i2) == int64_t{224}),
            [&]() -> AlVal {
              return al_and(
                (al_head(i1) == int64_t{22}),
                [&]() -> AlVal {
                  return al_and(
                    (al_nth(int64_t{1}, i1) == al_nth(int64_t{1}, i2)),
                    [&]() -> AlVal {
                      return al_and(
                        (al_nth(int64_t{2}, i1) == int64_t{4}),
                        [&]() -> AlVal {
                          return al_and(
                            ((al_head(i0) == int64_t{5}) || (al_head(i0) == int64_t{6})),
                            [&]() -> AlVal {
                              return al_and(
                                al_equal(al_nth(int64_t{1}, i0), "ne"),
                                [&]() -> AlVal {
                                  return [&]() -> AlVal {
                                    const auto tgt = al_nth(int64_t{2}, i0);
                                    return al_or(
                                      xav_trap_label_p(tgt),
                                      [&]() -> AlVal {
                                        return [&]() -> AlVal {
                                          const auto tk = xav_lbl_key(tgt);
                                          return (al_has(l2b, tk) && (!(al_get(l2b, tk) == fall_blk)));
                                        }();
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
              );
            }
          );
        }
      );
    }()));
}

/// Return true when basic block `[s, e)` ends with `(70 9 208) (10 9 0) (5 "e" "rt_unwind_return")`,
/// proving `r9` holds a valid non-null catch-frame pointer on the fallthrough edge.
[[nodiscard]] bool xav_amir_fallthrough_catch_ptr_p(XaiInstVec imap, int64_t s, int64_t e) {
  return ((al_fx_sub(e, s) >= int64_t{3}) &&
    al_equal(al_at(imap, al_fx_sub(e, int64_t{3})), al_list(int64_t{70}, int64_t{9}, int64_t{208})) &&
    al_equal(al_at(imap, al_fx_sub(e, int64_t{2})), al_list(int64_t{10}, int64_t{9}, int64_t{0})) &&
    al_equal(al_at(imap, al_fx_sub(e, int64_t{1})), al_list(int64_t{5}, "e", "rt_unwind_return")));
}

/// Return true when `imap[idx..end-1]` matches the exact 20-instruction multi-value `h.catch-ret` arena-unwind block
/// that saves MV regs, aligns `rsp`, calls no-GC `rt_arena_unwind_to`, and restores `rsp` and the saved MV regs.
[[nodiscard]] bool xav_amir_catch_arena_unwind_p(XaiInstVec imap, int64_t idx, int64_t end) {
  return ((al_fx_add(idx, int64_t{20}) == end) &&
    al_equal(al_at(imap, idx), al_list(int64_t{18}, int64_t{7})) &&
    al_equal(al_at(imap, al_fx_add(idx, int64_t{1})), al_list(int64_t{18}, int64_t{2})) &&
    al_equal(al_at(imap, al_fx_add(idx, int64_t{2})), al_list(int64_t{18}, int64_t{1})) &&
    al_equal(al_at(imap, al_fx_add(idx, int64_t{3})), al_list(int64_t{18}, int64_t{8})) &&
    al_equal(al_at(imap, al_fx_add(idx, int64_t{4})), al_list(int64_t{18}, int64_t{9})) &&
    al_equal(al_at(imap, al_fx_add(idx, int64_t{5})), al_list(int64_t{1}, int64_t{10}, int64_t{4})) &&
    al_equal(al_at(imap, al_fx_add(idx, int64_t{6})), al_list(int64_t{31}, int64_t{4}, int64_t{-16})) &&
    al_equal(al_at(imap, al_fx_add(idx, int64_t{7})), al_list(int64_t{18}, int64_t{10})) &&
    al_equal(al_at(imap, al_fx_add(idx, int64_t{8})), al_list(int64_t{12}, int64_t{4}, int64_t{8})) &&
    al_equal(al_at(imap, al_fx_add(idx, int64_t{9})), al_list(int64_t{2}, int64_t{7}, int64_t{9}, int64_t{8})) &&
    al_equal(al_at(imap, al_fx_add(idx, int64_t{10})), al_list(int64_t{1}, int64_t{6}, int64_t{9})) &&
    al_equal(al_at(imap, al_fx_add(idx, int64_t{11})), al_list(int64_t{9}, "rt_arena_unwind_to")) &&
    al_equal(al_at(imap, al_fx_add(idx, int64_t{12})), al_list(int64_t{11}, int64_t{4}, int64_t{8})) &&
    al_equal(al_at(imap, al_fx_add(idx, int64_t{13})), al_list(int64_t{19}, int64_t{10})) &&
    al_equal(al_at(imap, al_fx_add(idx, int64_t{14})), al_list(int64_t{1}, int64_t{4}, int64_t{10})) &&
    al_equal(al_at(imap, al_fx_add(idx, int64_t{15})), al_list(int64_t{19}, int64_t{9})) &&
    al_equal(al_at(imap, al_fx_add(idx, int64_t{16})), al_list(int64_t{19}, int64_t{8})) &&
    al_equal(al_at(imap, al_fx_add(idx, int64_t{17})), al_list(int64_t{19}, int64_t{1})) &&
    al_equal(al_at(imap, al_fx_add(idx, int64_t{18})), al_list(int64_t{19}, int64_t{2})) &&
    al_equal(al_at(imap, al_fx_add(idx, int64_t{19})), al_list(int64_t{19}, int64_t{7})));
}

/// Return true when `imap[idx..end-1]` is the exact 11-instruction multi-value `h.catch-ret` unwind tail
/// publishing MV count/marker, popping the catch frame, restoring handler `rbp`/`rsp` from `[r9+8]`/`[r9+16]`, and jumping to `[r9+24]`.
[[nodiscard]] bool xav_amir_catch_ret_tail_p(XaiInstVec imap, int64_t idx, int64_t end) {
  return ((al_fx_add(idx, int64_t{11}) == end) &&
    al_truthy([&]() -> AlVal {
      const auto i0 = al_at(imap, idx);
      return (al_is_pair(i0) &&
        (xav_list_len(i0) == int64_t{3}) &&
        al_eq(al_head(i0), int64_t{4}) &&
        al_equal(al_nth(int64_t{1}, i0), int64_t{11}) &&
        al_is_int(al_nth(int64_t{2}, i0)) &&
        (!(al_is_f64(al_nth(int64_t{2}, i0)))) &&
        (al_nth(int64_t{2}, i0) >= int64_t{2}) &&
        (al_nth(int64_t{2}, i0) <= int64_t{8}));
    }()) &&
    al_equal(al_at(imap, al_fx_add(idx, int64_t{1})), al_list(int64_t{71}, int64_t{216}, int64_t{11})) &&
    al_equal(al_at(imap, al_fx_add(idx, int64_t{2})), al_list(int64_t{2}, int64_t{10}, int64_t{9}, int64_t{16})) &&
    al_equal(al_at(imap, al_fx_add(idx, int64_t{3})), al_list(int64_t{71}, int64_t{224}, int64_t{10})) &&
    al_equal(al_at(imap, al_fx_add(idx, int64_t{4})), al_list(int64_t{2}, int64_t{10}, int64_t{9}, int64_t{0})) &&
    al_equal(al_at(imap, al_fx_add(idx, int64_t{5})), al_list(int64_t{71}, int64_t{208}, int64_t{10})) &&
    al_equal(al_at(imap, al_fx_add(idx, int64_t{6})), al_list(int64_t{2}, int64_t{5}, int64_t{9}, int64_t{8})) &&
    al_equal(al_at(imap, al_fx_add(idx, int64_t{7})), al_list(int64_t{2}, int64_t{4}, int64_t{9}, int64_t{16})) &&
    al_equal(al_at(imap, al_fx_add(idx, int64_t{8})), al_list(int64_t{2}, int64_t{11}, int64_t{9}, int64_t{24})) &&
    al_equal(al_at(imap, al_fx_add(idx, int64_t{9})), al_list(int64_t{1}, int64_t{0}, int64_t{7})) &&
    al_equal(al_at(imap, al_fx_add(idx, int64_t{10})), al_list(int64_t{60}, int64_t{11})));
}

/// Delete the `'fx` entries among keys `ks` of overflow map `ov`.
[[nodiscard]] XaiRslotsOv xav_rslots_drop_fx_loop(XaiIntList ks, XaiRslotsOv ov) {
  if (al_is_null(ks)) {
    return ov;
  } else if (al_eq(al_get(ov, al_head(ks)), al_sym("fx"))) {
    return xav_rslots_drop_fx_loop(al_tail(ks), al_del(ov, al_head(ks)));
  } else {
    return xav_rslots_drop_fx_loop(al_tail(ks), ov);
  }
}

/// Raw-slot map without its `'fx` proofs (they become clean, i.e. tagged), for the registration edge of a handler.
[[nodiscard]] XaiRslotsMap xav_rslots_drop_fx(XaiRslotsMap rslots) {
  if (al_eq(rslots, int64_t{0})) {
    return int64_t{0};
  } else if (al_is_int(rslots)) {
    return xav_rs_word_drop_fx(rslots, rslots, int64_t{0});
  } else {
    const auto w0 = al_head(rslots);
    const auto w1 = al_head(al_tail(rslots));
    const auto ov = al_tail(al_tail(rslots));
    const auto nw0 = xav_rs_word_drop_fx(w0, w0, int64_t{0});
    const auto nw1 = xav_rs_word_drop_fx(w1, w1, int64_t{0});
    const auto nov = al_if((al_len(ov) == int64_t{0}), [&]() { return ov; }, [&]() { return xav_rslots_drop_fx_loop(al_map_keys(ov), ov); });
    if ((nw1 == int64_t{0}) && (al_len(nov) == int64_t{0})) {
      return nw0;
    } else {
      return al_cons(nw0, al_cons(nw1, nov));
    }
  }
}

/// Lea-rip entry `(r L rsp)` of register `r` in `lrip`: `r` still holds label L's raw address from an earlier same-block
/// `lea-rip` executed at entry_rsp-relative `rsp`, or nil.
[[nodiscard]] AlVal xav_amir_lrip_ent(std::vector<AlVal> lrip, int64_t r) {
  if (al_list_empty(lrip)) {
    return nullptr;
  } else if (al_head(al_head(lrip)) == r) {
    return al_head(lrip);
  } else {
    return xav_amir_lrip_ent(al_tail(lrip), r);
  }
}

/// Keep the lea-rip provenance entries whose register is outside the write mask `wm`.
[[nodiscard]] std::vector<AlVal> xav_amir_lrip_kill(std::vector<AlVal> lrip, int64_t wm, std::vector<AlVal> acc) {
  if (al_list_empty(lrip)) {
    return al_reverse(acc);
  } else if ((wm & xav_bit(al_head(al_head(lrip)))) == int64_t{0}) {
    return xav_amir_lrip_kill(al_tail(lrip), wm, al_cons(al_head(lrip), acc));
  } else {
    return xav_amir_lrip_kill(al_tail(lrip), wm, acc);
  }
}

/// Advance same-block lea-rip provenance across `ins`, executed at entry_rsp-relative `rsp`: drop every register `ins`
/// may write (fail-closed superset, all registers on calls and unknown ops), then record `(15 r L)` as `(r L rsp)`: `r`
/// holds label L's raw address (a named label or a numbered local code label), materialized where rsp was `rsp`.
[[nodiscard]] std::vector<AlVal> xav_amir_lrip_step(std::vector<AlVal> ins, std::vector<AlVal> lrip, int64_t rsp) {
  const auto wm = xav_gpr_write_superset(ins);
  const auto kept = al_if((al_list_empty(lrip) || (wm == int64_t{0})), [&]() { return lrip; }, [&]() { return xav_amir_lrip_kill(lrip, wm, {}); });
  if ((al_head(ins) == int64_t{15}) &&
    al_is_int(al_nth(int64_t{1}, ins)) &&
    (al_is_str(al_nth(int64_t{2}, ins)) || al_is_int(al_nth(int64_t{2}, ins)))) {
    return al_cons(al_list(al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins), rsp), kept);
  } else {
    return kept;
  }
}

/// Previous instruction handed to the static-object tagging rules and the catch-record handler check: when `ins` tags
/// (lea-rm 14 / add-ri 11) or stores (mov-mr 3) a register that still holds a lea-rip raw address from earlier in the
/// block (a scheduler or the Rule-5d move commute may slot independent instructions in between), the synthetic adjacent
/// `(15 r L rsp)`, whose 4th element is the rsp at that lea-rip (the rsp of the catch edge it emitted); otherwise the
/// real previous instruction.
[[nodiscard]] AlVal xav_amir_lrip_prev(std::vector<AlVal> ins, auto prev_ins, std::vector<AlVal> lrip) {
  if (al_list_empty(lrip)) {
    return prev_ins;
  } else {
    const auto op = al_head(ins);
    const auto r = [&]() -> AlVal {
      if (op == int64_t{14}) {
        return al_nth(int64_t{2}, ins);
      } else if (op == int64_t{11}) {
        return al_nth(int64_t{1}, ins);
      } else if (op == int64_t{3}) {
        return al_nth(int64_t{3}, ins);
      } else {
        return int64_t{-1};
      }
    }();
    const auto ent = al_if((r < int64_t{0}), [&]() { return nullptr; }, [&]() { return xav_amir_lrip_ent(lrip, r); });
    if (al_is_null(ent)) {
      return prev_ins;
    } else {
      return al_list(int64_t{15}, r, al_nth(int64_t{1}, ent), al_nth(int64_t{2}, ent));
    }
  }
}

/// Advance `idx` past any leading `(0 lbl)` label pseudo-instructions inside `[idx, end)`.
// local
[[nodiscard]] int64_t xav_amir_skip_lbls(XaiInstVec imap, int64_t idx, int64_t end) {
  if ((idx < end) && (al_head(al_at(imap, idx)) == int64_t{0})) {
    return xav_amir_skip_lbls(imap, al_fx_add(idx, int64_t{1}), end);
  } else {
    return idx;
  }
}

/// True when flag-only `cmp`/`test` `ins` (op 10, 13, 22 or 28) reads r12 or r13 in a mir-nhr function. It must then
/// step through xav-amir-nhr-read-err: a chain of such compares and branches rebuilds all 64 bits of a caller's unsaved
/// heap register in an untainted register.
// local
[[nodiscard]] bool xav_amir_nhr_flag_read_p(std::vector<AlVal> ins, int64_t op, AlVal rt_tbls, std::string fn_name) {
  return (al_truthy([&]() -> AlVal {
      const auto a = xav_i1(ins);
      return al_or(
        al_equal(a, int64_t{12}),
        [&]() -> AlVal {
          return al_or(
            al_equal(a, int64_t{13}),
            [&]() -> AlVal {
              return al_and(
                ((op == int64_t{22}) || (op == int64_t{28})),
                [&]() -> AlVal {
                  return [&]() -> AlVal {
                    const auto b = xav_i2(ins);
                    return (al_equal(b, int64_t{12}) || al_equal(b, int64_t{13}));
                  }();
                }
              );
            }
          );
        }
      );
    }()) &&
    al_truthy(xav_rt_in_nhr_p(rt_tbls, fn_name)));
}

/// Abstractly execute all MIR instructions in basic block `[idx, end)`, also emitting the catch edges of its throw points
/// into the handler of the innermost catch record this function installed (xav-amir-throw-edge).
/// `next-tail-k` is the MV count (`2..8`) of the block's sole fallthrough `xav-amir-catch-ret-tail-p` successor (or `0`
/// when the successor is not an immediate catch-ret unwind tail, rejecting non-tail `xav-amir-catch-arena-unwind-p`).
/// `lrip` tracks registers still holding a same-block lea-rip address (see xav-amir-lrip-step); it starts empty per block.
/// `jinfo` is `nil` or `(list load-idx tlbl span)` for verified jump-table blocks (enforcing `0 <= idx < span` pre-step).
/// `need` bit 0 enables separate `(ubnds, um)` tracking only in functions that contain jump-table, staged-array or
/// multi-value count sites, bit 1 the closure CFI words only in functions with a CFI sink (xav-amir-verify-fn), bit 2
/// (an r10 reader) the guarded-closure check on every edge back into the entry block (xav-amir-entry-edges-ok-p);
/// `jspan-map` bounds every other jump-table load (xav-amir-pre-step-err).
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xav_amir_exec_blk(int64_t idx, int64_t end, XaiInstVec imap, XaiAmirSt st, std::string fn_name, auto meta_ngc, bool is_jtbl, auto jinfo, int64_t next_tail_k, XaiStrIntMap l2b, AlVal rt_tbls, XaiStrSet code_lbls, XaiEdgeList catch_edges, auto prev_ins, int64_t prev_vk, int64_t prev_aux, int64_t prev_nfx, std::vector<AlVal> lrip, int64_t need, XaiStrIntMap jspan_map) {
  if (idx >= end) {
    return std::make_tuple(true, st, catch_edges, nullptr);
  } else if (al_truthy(xav_flag_pm(al_at_c<2>(st), int64_t{2048})) &&
    (al_fx_add(idx, int64_t{20}) == end) &&
    xav_amir_catch_arena_unwind_p(imap, idx, end) &&
    al_truthy([&]() -> AlVal {
      const auto rsp = al_at_c<0>(st);
      const auto fl = al_at_c<2>(st);
      const auto soffs = al_at_c<7>(st);
      return al_and(
        xav_flag_pm(fl, int64_t{1}),
        [&]() -> AlVal {
          return al_and(
            xav_flag_pm(fl, int64_t{2}),
            [&]() -> AlVal {
              return ((!(al_truthy(xav_flag_pm(fl, int64_t{512})))) &&
                (rsp <= int64_t{-16}) &&
                ((rsp & int64_t{7}) == int64_t{0}) &&
                (!(al_truthy(xav_amir_soffs_overlap_p(soffs, al_fx_sub(rsp, int64_t{32}), al_fx_add(rsp, int64_t{8}))))));
            }
          );
        }
      );
    }())) {
    if ((al_len(al_at_c<10>(st)) > int64_t{0}) &&
      (al_has(al_at_c<10>(st), int64_t{38}) ||
        (!(al_map_get_or(al_at_c<10>(st), int64_t{39}, int64_t{0}) == int64_t{0})))) {
      return std::make_tuple(nullptr, st, catch_edges, al_cat(fn_name, "@", al_str(idx), ": R4 violation: h.catch-ret arena-unwind while r12/r13 borrowed"));
    } else if (next_tail_k <= int64_t{0}) {
      return std::make_tuple(nullptr, st, catch_edges, al_cat(fn_name, "@", al_str(idx), ": h.catch-ret arena-unwind block must fall through directly to a catch-ret unwind tail"));
    } else {
      const auto derr = xav_amir_deliver_err(st, next_tail_k);
      const auto fpm = al_at_c<10>(st);
      const auto f0 = xav_fpm_call_clobber(fpm, int64_t{2049}, int64_t{0});
      const auto f1 = xav_fpm_del_mask(f0, int64_t{1088});
      const auto f2 = al_if(al_has(fpm, int64_t{9}), [&]() { return al_put(f1, int64_t{6}, al_get(fpm, int64_t{9})); }, [&]() { return f1; });
      const auto f3 = al_if(al_has(fpm, int64_t{25}), [&]() { return al_put(f2, int64_t{22}, al_get(fpm, int64_t{25})); }, [&]() { return f2; });
      const auto f4 = al_put(f3, int64_t{10}, xav_fpm_add_off(al_at_c<0>(st), int64_t{-40}));
      const auto [nub, num] = [&]() -> std::tuple<AlVal, AlVal> {
        if (al_at_c<12>(st) == int64_t{0}) {
          return std::make_tuple(al_at_c<11>(st), int64_t{0});
        } else {
          return xav_ubnd_del_mask(al_at_c<11>(st), al_at_c<12>(st), int64_t{4039});
        }
      }();
      const auto nst = xav_amir_mk_st(
        al_at_c<0>(st),
        al_at_c<1>(st),
        xav_flag_clr(al_at_c<2>(st), int64_t{29184}),
        ((al_at_c<3>(st) & int64_t{53256}) | int64_t{4096}),
        (al_at_c<4>(st) & int64_t{53256}),
        xav_vk_clobber_mask_loop(al_at_c<5>(st), int64_t{3137}, int64_t{0}),
        al_at_c<6>(st),
        al_at_c<7>(st),
        xav_amir_pack_aux(
          int64_t{0},
          (al_shr(al_at_c<8>(st), int64_t{16}) & int64_t{49160}),
          int64_t{0}
        ),
        (al_at_c<9>(st) & int64_t{62398}),
        xav_fpm_catch_changed(f4),
        nub,
        num,
        xav_cd_clr_ptr60(al_at_c<13>(st), int64_t{3137})
      );
      const auto nstc = xav_amir_st_cfi(
        nst,
        ((al_at_c<14>(st) & (int64_t{17347372908544LL} ^ int64_t{-1})) | int64_t{205589569}),
        ((al_at_c<15>(st) & int64_t{4294967295LL}) & (int64_t{264703943} ^ int64_t{-1})),
        al_at_c<16>(st)
      );
      if (al_equal(derr, "")) {
        return std::make_tuple(true, nstc, catch_edges, nullptr);
      } else {
        return std::make_tuple(nullptr, st, catch_edges, al_cat(fn_name, "@", al_str(idx), ": ", derr));
      }
    }
  } else if (al_truthy(xav_flag_pm(al_at_c<2>(st), int64_t{2048})) &&
    (al_fx_add(idx, int64_t{11}) == end) &&
    xav_amir_catch_ret_tail_p(imap, idx, end) &&
    al_truthy([&]() -> AlVal {
      const auto rsp = al_at_c<0>(st);
      const auto fl = al_at_c<2>(st);
      return al_and(
        xav_flag_pm(fl, int64_t{1}),
        [&]() -> AlVal {
          return al_and(
            xav_flag_pm(fl, int64_t{2}),
            [&]() -> AlVal {
              return ((!(al_truthy(xav_flag_pm(fl, int64_t{512})))) &&
                (rsp <= int64_t{0}) &&
                ((rsp & int64_t{7}) == int64_t{0}));
            }
          );
        }
      );
    }())) {
    const auto derr = xav_amir_deliver_err(st, xav_i2(al_at(imap, idx)));
    if ((al_len(al_at_c<10>(st)) > int64_t{0}) &&
      (al_has(al_at_c<10>(st), int64_t{38}) ||
        (!(al_map_get_or(al_at_c<10>(st), int64_t{39}, int64_t{0}) == int64_t{0})))) {
      return std::make_tuple(nullptr, st, catch_edges, al_cat(fn_name, "@", al_str(idx), ": R4 violation: h.catch-ret unwind tail while r12/r13 borrowed"));
    } else if (!(al_equal(derr, ""))) {
      return std::make_tuple(nullptr, st, catch_edges, al_cat(fn_name, "@", al_str(idx), ": ", derr));
    } else {
      const auto [tok, tedges, terr] = xav_amir_throw_edge(al_at(imap, idx), st, st, true, l2b, fn_name, idx, catch_edges);
      if (al_is_null(tok)) {
        return std::make_tuple(nullptr, st, catch_edges, terr);
      } else {
        return std::make_tuple(true, st, tedges, nullptr);
      }
    }
  } else {
    const auto ins = al_at(imap, idx);
    const auto op = al_head(ins);
    const auto cur_vk = al_at_c<5>(st);
    const auto cur_aux = al_at_c<8>(st);
    const auto cur_nfx = al_at_c<9>(st);
    if ((!(al_truthy(xav_flag_pm(al_at_c<2>(st), int64_t{512})))) &&
      ((al_at_c<13>(st) & int64_t{144115188075855872LL}) == int64_t{0}) &&
      ((op == int64_t{0}) ||
        (op == int64_t{75}) ||
        (op == int64_t{191}) ||
        (op == int64_t{267}) ||
        (((op == int64_t{10}) || (op == int64_t{13}) || (op == int64_t{22}) || (op == int64_t{28})) &&
          (!(xav_amir_nhr_flag_read_p(ins, op, rt_tbls, fn_name)))) ||
        (((op == int64_t{5}) || (op == int64_t{6})) && al_has(l2b, xav_lbl_key(xav_i2(ins)))) ||
        (((op == int64_t{7}) || (op == int64_t{8})) && al_has(l2b, xav_lbl_key(xav_i1(ins)))))) {
      return xav_amir_exec_blk(
        al_fx_add(idx, int64_t{1}),
        end,
        imap,
        st,
        fn_name,
        meta_ngc,
        is_jtbl,
        jinfo,
        next_tail_k,
        l2b,
        rt_tbls,
        code_lbls,
        catch_edges,
        ins,
        cur_vk,
        cur_aux,
        cur_nfx,
        lrip,
        need,
        jspan_map
      );
    } else {
      const auto is_last = (idx == al_fx_sub(end, int64_t{1}));
      const auto pins = al_if(al_list_empty(lrip), [&]() { return prev_ins; }, [&]() { return xav_amir_lrip_prev(ins, prev_ins, lrip); });
      const auto cfi_p = (!((need & int64_t{2}) == int64_t{0}));
      const auto jberr = [&]() -> AlVal {
        if (al_is_pair(jinfo) && (idx == al_head(jinfo))) {
          return xav_amir_jtbl_bounds_err(ins, st, xav_i1(jinfo), xav_i2(jinfo), fn_name, idx);
        } else {
          return xav_amir_pre_step_err(
            ins,
            op,
            st,
            imap,
            lrip,
            jspan_map,
            rt_tbls,
            fn_name,
            idx,
            al_truthy(cfi_p)
          );
        }
      }();
      if (!(al_equal(jberr, ""))) {
        return std::make_tuple(nullptr, st, catch_edges, jberr);
      } else {
        const auto [ok, nst, err] = xav_amir_step_inst(
          ins,
          pins,
          prev_vk,
          prev_aux,
          prev_nfx,
          st,
          fn_name,
          idx,
          meta_ngc,
          (al_truthy(is_last) && is_jtbl),
          l2b,
          rt_tbls,
          code_lbls,
          need
        );
        if (al_is_null(ok) ||
          (!(al_equal(xav_amir_post_step_err(
            ins,
            op,
            st,
            imap,
            fn_name,
            idx,
            al_truthy(cfi_p),
            (al_truthy(is_last) && is_jtbl),
            need,
            rt_tbls
          ), "")))) {
          return std::make_tuple(nullptr, st, catch_edges, [&]() -> AlVal {
            if (al_is_null(ok)) {
              return err;
            } else {
              return xav_amir_post_step_err(
                ins,
                op,
                st,
                imap,
                fn_name,
                idx,
                al_truthy(cfi_p),
                (al_truthy(is_last) && is_jtbl),
                need,
                rt_tbls
              );
            }
          }());
        } else {
          const auto [tok, ce1, terr] = [&]() -> std::tuple<AlVal, AlVal, AlVal> {
            if (al_truthy(xav_fpm_bare_p(al_at_c<10>(st)))) {
              return std::make_tuple(true, catch_edges, "");
            } else {
              return xav_amir_throw_edge(ins, st, nst, nullptr, l2b, fn_name, idx, catch_edges);
            }
          }();
          if (al_is_null(tok)) {
            return std::make_tuple(nullptr, st, catch_edges, terr);
          } else {
            const auto ce2 = [&]() -> AlVal {
              if ((op == int64_t{15}) &&
                al_has(l2b, xav_lbl_key(xav_i2(ins))) &&
                (al_get(l2b, xav_lbl_key(xav_i2(ins))) > int64_t{0})) {
                return al_cons(al_cons(al_get(l2b, xav_lbl_key(xav_i2(ins))), xav_amir_handler_st(
                  xav_amir_st_cfi_of(
                    xav_amir_mk_st(
                      al_at_c<0>(nst),
                      al_at_c<1>(nst),
                      al_at_c<2>(nst),
                      al_at_c<3>(nst),
                      al_at_c<4>(nst),
                      al_at_c<5>(nst),
                      xav_rslots_drop_fx(al_at_c<6>(nst)),
                      al_at_c<7>(nst),
                      al_at_c<8>(nst),
                      al_at_c<9>(nst),
                      al_at_c<10>(nst),
                      al_at_c<11>(nst),
                      al_at_c<12>(nst),
                      al_at_c<13>(nst)
                    ),
                    nst
                  ),
                  al_at_c<0>(st),
                  al_if((al_len(al_at_c<10>(st)) == int64_t{0}), [&]() { return nullptr; }, [&]() { return al_map_get_or(al_at_c<10>(st), int64_t{35}, nullptr); })
                )), ce1);
              } else {
                return ce1;
              }
            }();
            const auto nlrip = al_if((al_list_empty(lrip) && (!(op == int64_t{15}))), [&]() { return nullptr; }, [&]() { return xav_amir_lrip_step(ins, lrip, al_at_c<0>(st)); });
            return xav_amir_exec_blk(
              al_fx_add(idx, int64_t{1}),
              end,
              imap,
              nst,
              fn_name,
              meta_ngc,
              is_jtbl,
              jinfo,
              next_tail_k,
              l2b,
              rt_tbls,
              code_lbls,
              ce2,
              ins,
              cur_vk,
              cur_aux,
              cur_nfx,
              nlrip,
              need,
              jspan_map
            );
          }
        }
      }
    }
  }
}

/// Check of `ins` at `idx` (state `st` before it) once xav-amir-step-inst accepted it: the closure CFI sink check when
/// `cfi-p` (`jtl`: the jump-table dispatch of the block), then, unless `need` bit 3 asks for the run without it
/// (xav-amir-wl-run), the stack read guard xav-amir-stack-read-err (`rt-tbls` for the Tier-2 window). "" or why.
// local
[[nodiscard]] std::string xav_amir_post_step_err(std::vector<AlVal> ins, int64_t op, XaiAmirSt st, XaiInstVec imap, std::string fn_name, int64_t idx, bool cfi_p, bool jtl, int64_t need, AlVal rt_tbls) {
  const auto ce = al_if(cfi_p, [&]() { return xav_amir_cfi_sink_err(ins, st, jtl); }, [&]() { return ""; });
  if (!(al_equal(ce, ""))) {
    return al_cat(fn_name, "@", al_str(idx), ": ", ce);
  } else if (!((need & int64_t{8}) == int64_t{0})) {
    return "";
  } else {
    const auto se = xav_amir_stack_read_err(ins, op, st, imap, idx, rt_tbls, fn_name);
    if (!(al_equal(se, ""))) {
      return al_cat(fn_name, "@", al_str(idx), ": ", se);
    } else {
      return xav_amir_transfer_adr_err(ins, op, st, imap, jtl, rt_tbls, fn_name, idx);
    }
  }
}

/// True when register r still holds a same-block `lea-rip` of a jump table (an `xjtbl_` label).
// local
[[nodiscard]] bool xav_amir_jtbl_lrip_p(std::vector<AlVal> lrip, int64_t r) {
  const auto ent = xav_amir_lrip_ent(lrip, r);
  return (al_is_pair(ent) &&
    al_is_str(al_nth(int64_t{1}, ent)) &&
    al_truthy(xav_amir_user_ns_p(al_nth(int64_t{1}, ent), "xjtbl_")));
}

/// Pre-step checks of `ins` outside a verified jump-table dispatch load: any other `(44 dst base idx)` load whose base
/// still holds a same-block `lea-rip` of a jump table must index inside that table's span, a rt_tail_guard
/// transfer may forward no call-clobbered dead register its tail callee reads (xav-amir-tg-clob-err), a closure body
/// is entered only through its own closure or a self transfer keeping its entry r10 (xav-amir-cfi-env-err), rt_alloc_clo
/// allocates at least the captured slots its closure body reads (xav-amir-alloc-clo-err), and a decremented fuel store
/// has the exact fuel tick shape (xav-amir-fuel-tick-err; a forged value is refused by xav-amir-cfi-sink-err). "" or why.
/// Without `cfi-p` (a function with no CFI sink, xav-amir-verify-fn) neither closure check can fire: every transfer to
/// rt_alloc_clo is a static CFI sink (xav-inst-needs-cfi-p).
// local
[[nodiscard]] std::string xav_amir_pre_step_err(std::vector<AlVal> ins, int64_t op, XaiAmirSt st, XaiInstVec imap, std::vector<AlVal> lrip, XaiStrIntMap jspan_map, AlVal rt_tbls, std::string fn_name, int64_t idx, bool cfi_p) {
  if ((op == int64_t{44}) && (!al_list_empty(lrip))) {
    const auto ent = xav_amir_lrip_ent(lrip, xav_i2(ins));
    if (al_is_pair(ent) &&
      al_is_str(al_nth(int64_t{1}, ent)) &&
      al_truthy(xav_amir_user_ns_p(al_nth(int64_t{1}, ent), "xjtbl_"))) {
      const auto tlbl = al_nth(int64_t{1}, ent);
      if (al_has(jspan_map, tlbl)) {
        return xav_amir_jtbl_bounds_err(ins, st, tlbl, al_get(jspan_map, tlbl), fn_name, idx);
      } else {
        return al_cat(fn_name, "@", al_str(idx), ": jump-table load ", tlbl, " missing jump-table metadata");
      }
    } else {
      return "";
    }
  } else if (((op == int64_t{187}) ||
      (op == int64_t{196}) ||
      (op == int64_t{197}) ||
      (op == int64_t{210})) &&
    (!al_list_empty(lrip)) &&
    (xav_amir_jtbl_lrip_p(lrip, xav_i2(ins)) || xav_amir_jtbl_lrip_p(lrip, xav_i3(ins)))) {
    return al_cat(fn_name, "@", al_str(idx), ": unscaled SIB load from a jump table");
  } else if (((op == int64_t{7}) || (op == int64_t{8}) || (op == int64_t{9})) &&
    al_equal(xav_i1(ins), "rt_tail_guard") &&
    (!(xav_cd_dead(al_at_c<13>(st)) == int64_t{0})) &&
    (!(al_equal(xav_amir_tg_clob_err(st, imap, rt_tbls, fn_name, idx), "")))) {
    return xav_amir_tg_clob_err(st, imap, rt_tbls, fn_name, idx);
  } else if (cfi_p &&
    (((op >= int64_t{5}) && (op <= int64_t{9})) || (op == int64_t{59}) || (op == int64_t{60}))) {
    const auto ce = xav_amir_cfi_env_err(ins, st, imap, rt_tbls, idx, fn_name);
    if (!(al_equal(ce, ""))) {
      return al_cat(fn_name, "@", al_str(idx), ": ", ce);
    } else if (!(al_equal(al_if(((op == int64_t{5}) || (op == int64_t{6})), [&]() { return xav_i2(ins); }, [&]() { return xav_i1(ins); }), "rt_alloc_clo"))) {
      return "";
    } else {
      const auto ae = xav_amir_alloc_clo_err(st, imap, idx, rt_tbls);
      if (al_equal(ae, "")) {
        return "";
      } else {
        return al_cat(fn_name, "@", al_str(idx), ": ", ae);
      }
    }
  } else if ((op == int64_t{71}) &&
    al_equal(xav_i1(ins), int64_t{328}) &&
    al_truthy(xav_cfi_has_p(al_at_c<15>(st), int64_t{48}, xav_i2(ins))) &&
    (!(al_equal(xav_amir_fuel_tick_err(ins, imap, idx), "")))) {
    return al_cat(fn_name, "@", al_str(idx), ": ", xav_amir_fuel_tick_err(ins, imap, idx));
  } else {
    return "";
  }
}

/// Merge outgoing MIR abstract states into target blocks and push any block whose entry state widened onto the worklist.
/// Propagate outgoing edge states into `in-states` (`!vec` of length `nb + 2`: `0..nb-1` = block states, `nb` = worklist,
/// `nb+1` = error string or nil) in O(1) per edge with zero map allocations.
// !unique: in_states: (!vec any), -> (!vec any)
[[nodiscard]] std::vector<AlVal> xav_amir_prop_edges(XaiEdgeList edges, std::vector<AlVal> in_states, int64_t nb, XaiIntList wl, std::string fn_name) {
  if (al_is_null(edges)) {
    return al_put(al_put(in_states, nb, wl), al_fx_add(nb, int64_t{1}), nullptr);
  } else {
    const auto e = al_head(edges);
    const auto tgt = al_head(e);
    const auto st = al_tail(e);
    const auto old = al_at(in_states, tgt);
    if (al_is_null(old)) {
      return xav_amir_prop_edges(
        al_tail(edges),
        al_put(in_states, tgt, st),
        nb,
        al_cons(tgt, wl),
        fn_name
      );
    } else if (al_eq(old, st)) {
      return xav_amir_prop_edges(al_tail(edges), in_states, nb, wl, fn_name);
    } else {
      const auto [ok, mrg] = xav_amir_st_merge(old, st, fn_name, tgt);
      if (al_is_null(ok)) {
        return al_put(al_put(in_states, nb, wl), al_fx_add(nb, int64_t{1}), mrg);
      } else if (al_truthy(xav_amir_st_eq_p(old, mrg))) {
        return xav_amir_prop_edges(al_tail(edges), in_states, nb, wl, fn_name);
      } else {
        return xav_amir_prop_edges(
          al_tail(edges),
          al_put(in_states, tgt, mrg),
          nb,
          al_cons(tgt, wl),
          fn_name
        );
      }
    }
  }
}

/// Recognize AIR switch jump-table dispatch:
///   (15 base "xjtbl_<id>") (44 dst base idx) [<=3 non-dst-writing reloads] (60 dst)
/// The table may also sit behind an XAO object prefix (`std_xjtbl_1`, xav-amir-user-ns-p), which xav-amir-block-succs
/// then rejects as another unit's table.
/// Collects local "xjta_*" and "xjtd_*" blocks defined in THIS function (never cross-function!). The table load must
/// be the plain 4-operand form (a displacement would read past the table), and no instruction between it and the
/// `jmp dst` may write dst: xav-gpr-write-superset fails closed on calls, call-r and unknown ops (whose GPR write mask
/// is 0 in the rw tables), and a syscall or `rep movs` aborts the match outright, so the jump goes through the table
/// word the load produced.
[[nodiscard]] AlVal xav_amir_jtbl_find_mov(XaiInstVec imap, int64_t start_idx, int64_t cur_idx, int64_t dst_reg, int64_t rem) {
  if ((cur_idx < start_idx) || (rem < int64_t{0})) {
    return nullptr;
  } else {
    const auto ins = al_at(imap, cur_idx);
    const auto op = al_head(ins);
    if ((op == int64_t{44}) && (al_nth(int64_t{1}, ins) == dst_reg)) {
      if ((cur_idx > start_idx) && (xav_list_len(ins) == int64_t{4})) {
        const auto i2 = al_at(imap, al_fx_sub(cur_idx, int64_t{1}));
        if ((al_head(i2) == int64_t{15}) &&
          (al_nth(int64_t{1}, i2) == al_nth(int64_t{2}, ins)) &&
          al_is_str(al_nth(int64_t{2}, i2)) &&
          al_truthy(xav_amir_user_ns_p(al_nth(int64_t{2}, i2), "xjtbl_"))) {
          return al_nth(int64_t{2}, i2);
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    } else if ((op == int64_t{9}) ||
      (op == int64_t{59}) ||
      (op == int64_t{53}) ||
      (op == int64_t{54}) ||
      (op == int64_t{55}) ||
      (op == int64_t{243}) ||
      (op == int64_t{244})) {
      return nullptr;
    } else if (!((xav_gpr_write_superset(ins) & xav_bit(dst_reg)) == int64_t{0})) {
      return nullptr;
    } else {
      return xav_amir_jtbl_find_mov(
        imap,
        start_idx,
        al_fx_sub(cur_idx, int64_t{1}),
        dst_reg,
        al_fx_sub(rem, int64_t{1})
      );
    }
  }
}

/// Resolve one jump table's emitted .data target label strings into deduplicated local block IDs, failing closed
/// if any target is not a defined local label in `l2b`, and recording all claimed target label keys.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xav_amir_resolve_jtbl_tgts(auto tgts, std::string tlbl, XaiStrIntMap l2b, std::string fn_name, XaiIntSet bseen, XaiIntList bids, XaiStrSet claimed) {
  if (al_is_null(tgts)) {
    return std::make_tuple(true, nullptr, al_reverse(bids), claimed);
  } else {
    const auto tgt = al_head(tgts);
    const auto k = xav_lbl_key(tgt);
    if (!(al_has(l2b, k))) {
      return std::make_tuple(nullptr, al_cat(fn_name, ": jump table ", tlbl, " references unknown local label ", tgt), nullptr, claimed);
    } else {
      const auto bid = al_get(l2b, k);
      const auto claimed1 = al_put(claimed, k, true);
      if (al_has(bseen, bid)) {
        return xav_amir_resolve_jtbl_tgts(al_tail(tgts), tlbl, l2b, fn_name, bseen, bids, claimed1);
      } else {
        return xav_amir_resolve_jtbl_tgts(
          al_tail(tgts),
          tlbl,
          l2b,
          fn_name,
          al_put(bseen, bid, true),
          al_cons(bid, bids),
          claimed1
        );
      }
    }
  }
}

/// Build the verified `xjtbl_* -> target-block-ids` map and the set of all claimed target labels from a function's
/// 6th-element jump-table metadata, rejecting duplicate table entries or unknown targets.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xav_amir_build_jtbl_map(auto jtbls, XaiStrIntMap l2b, std::string fn_name, XaiJtblMap jmap, XaiStrSet claimed) {
  if (al_is_null(jtbls)) {
    return std::make_tuple(true, nullptr, jmap, claimed);
  } else {
    const auto jt = al_head(jtbls);
    const auto tlbl = al_head(jt);
    if (al_has(jmap, tlbl)) {
      return std::make_tuple(nullptr, al_cat(fn_name, ": duplicate jump-table metadata for ", tlbl), jmap, claimed);
    } else {
      const auto [ok, err, bids, claimed1] = xav_amir_resolve_jtbl_tgts(al_tail(jt), tlbl, l2b, fn_name, AlMap{}, nullptr, claimed);
      if (al_is_null(ok)) {
        return std::make_tuple(nullptr, err, jmap, claimed1);
      } else {
        return xav_amir_build_jtbl_map(
          al_tail(jtbls),
          l2b,
          fn_name,
          al_put(jmap, tlbl, bids),
          claimed1
        );
      }
    }
  }
}

/// Fail closed if any `xjta_*` or `xjtd_*` label defined in the function is omitted from jump-table metadata.
[[nodiscard]] AlVal xav_amir_check_unclaimed_jtbl_lbls(std::vector<AlVal> llist, XaiStrSet claimed, std::string fn_name) {
  if (al_list_empty(llist)) {
    return nullptr;
  } else {
    const auto lbl = al_head(llist);
    if (al_is_str(lbl) &&
      (al_truthy(xav_str_starts_with_p(lbl, "xjta_")) ||
        al_truthy(xav_str_starts_with_p(lbl, "xjtd_"))) &&
      (!(al_has(claimed, xav_lbl_key(lbl))))) {
      return al_cat(fn_name, ": jump-table target label ", lbl, " is unaccounted for in jump-table metadata");
    } else {
      return xav_amir_check_unclaimed_jtbl_lbls(al_tail(llist), claimed, fn_name);
    }
  }
}

/// Fail closed if any table in jump-table metadata was never reached by a verified `op 60` dispatch in the CFG.
[[nodiscard]] AlVal xav_amir_check_unreached_jtbls(XaiStrList keys, XaiStrSet seen_jtbls, std::string fn_name) {
  if (al_is_null(keys)) {
    return nullptr;
  } else if (!(al_has(seen_jtbls, al_head(keys)))) {
    return al_cat(fn_name, ": jump table ", al_head(keys), " in metadata is never reached by any verified dispatch");
  } else {
    return xav_amir_check_unreached_jtbls(al_tail(keys), seen_jtbls, fn_name);
  }
}

/// Compute CFG successors and verified jump-table load site in a single backward scan.
/// Returns `(values succs is-jtbl err disp-tlbl jload-idx)`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal> xav_amir_block_succs_site(int64_t b, int64_t nb, XaiBlkVec bmap, XaiInstVec imap, std::vector<AlVal> llist, XaiStrIntMap l2b, std::string fn_name, bool has_jtbl_meta, XaiJtblMap jtbl_map) {
  const auto br = al_at(bmap, b);
  const auto s = al_head(br);
  const auto e = al_tail(br);
  const auto last_idx = al_fx_sub(e, int64_t{1});
  const auto ins = al_at(imap, last_idx);
  const auto op = al_head(ins);
  if (op == int64_t{60}) {
    const auto [jlidx, tlbl] = xav_amir_jtbl_load_site(
      imap,
      s,
      al_fx_sub(last_idx, int64_t{1}),
      xav_i1(ins),
      int64_t{3}
    );
    if ((!al_is_null(tlbl)) && (!(al_string_eq_at(tlbl, int64_t{0}, "xjtbl_")))) {
      return std::make_tuple(nullptr, nullptr, al_cat(fn_name, "@", al_str(last_idx), ": jump-table dispatch through another unit's table ", tlbl), nullptr, int64_t{-1});
    } else if (!al_is_null(tlbl)) {
      if (has_jtbl_meta) {
        if (!(al_has(jtbl_map, tlbl))) {
          return std::make_tuple(nullptr, nullptr, al_cat(fn_name, "@", al_str(last_idx), ": jump-table dispatch ", tlbl, " missing from jump-table metadata"), nullptr, int64_t{-1});
        } else {
          const auto js = al_get(jtbl_map, tlbl);
          if (al_is_null(js)) {
            return std::make_tuple(nullptr, nullptr, al_cat(fn_name, "@", al_str(last_idx), ": empty jump-table target list for ", tlbl), nullptr, int64_t{-1});
          } else {
            return std::make_tuple(js, true, nullptr, tlbl, jlidx);
          }
        }
      } else {
        return std::make_tuple(nullptr, nullptr, al_cat(fn_name, "@", al_str(last_idx), ": jump-table dispatch ", tlbl, " missing jump-table metadata"), nullptr, int64_t{-1});
      }
    } else {
      return std::make_tuple(nullptr, nullptr, nullptr, nullptr, int64_t{-1});
    }
  } else {
    const auto [succs, is_jtbl, fall_err] = xav_block_succs(b, nb, bmap, imap, llist, l2b, fn_name);
    return std::make_tuple(succs, is_jtbl, fall_err, nullptr, int64_t{-1});
  }
}

/// Compute CFG successors for a MIR basic block, resolving validated `xjtbl_*` jump-table indirect jumps (`op 60`).
/// Returns (values succs is-jtbl err disp-tlbl).
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xav_amir_block_succs(int64_t b, int64_t nb, XaiBlkVec bmap, XaiInstVec imap, std::vector<AlVal> llist, XaiStrIntMap l2b, std::string fn_name, bool has_jtbl_meta, XaiJtblMap jtbl_map) {
  const auto [succs, is_jtbl, err, disp, _jlidx] = xav_amir_block_succs_site(
    b,
    nb,
    bmap,
    imap,
    llist,
    l2b,
    fn_name,
    has_jtbl_meta,
    jtbl_map
  );
  return std::make_tuple(succs, is_jtbl, err, disp);
}

/// Refine each rbp slot offset in `slots` to `'fx` when it currently holds a tagged Alien value (`nil`, `'nfx`, `'nfx-nil`, `'fx`).
// local
[[nodiscard]] XaiRslotsMap xav_amir_refine_fx_slots(XaiIntList slots, XaiRslotsMap rs) {
  if (al_is_null(slots)) {
    return rs;
  } else {
    const auto off = al_head(slots);
    const auto rtag = xav_rs_get(rs, off);
    const auto rs1 = [&]() -> AlVal {
      if (al_is_null(rtag) ||
        al_eq(rtag, al_sym("nfx")) ||
        al_eq(rtag, al_sym("nfx-nil")) ||
        al_eq(rtag, al_sym("fx"))) {
        return xav_rs_put(rs, off, al_sym("fx"));
      } else {
        return rs;
      }
    }();
    return xav_amir_refine_fx_slots(al_tail(slots), rs1);
  }
}

/// Pair MIR CFG successors with outgoing state, refining `aux` fixnum provenance, `nfx`, value kinds and the re-tested frame
/// slots `fx-slots` along the fixnum-guard edge (`fx-blk`) and zero-equality edge (`z-blk`), and setting `r9-catch-ptr` (2048)
/// / `mv-marker-ok` (4096) along `fall-blk`.
[[nodiscard]] XaiEdgeList xav_amir_make_edges_fx(XaiIntList succs, XaiAmirSt st, int64_t fall_blk, int64_t fx_blk, int64_t fx_mask, auto fx_slot, int64_t z_blk, int64_t z_mask, bool catch_fall_p, bool mv_fall_p, XaiEdgeList acc) {
  if (al_is_null(succs)) {
    return acc;
  } else {
    const auto sb = al_head(succs);
    const auto do_fx1 = ((!(fx_mask == int64_t{0})) && (sb == fx_blk));
    const auto do_z = ((!(z_mask == int64_t{0})) && (sb == z_blk));
    const auto do_fx = al_or(do_fx1, [&]() -> AlVal { return do_z; });
    const auto do_sl0 = ((fx_mask == int64_t{0}) && (sb == fx_blk) && (!al_is_null(fx_slot)));
    const auto em = ((al_truthy(do_fx1) ? fx_mask : int64_t{0}) | (al_truthy(do_z) ? z_mask : int64_t{0}));
    const auto do_cp = al_and(catch_fall_p, [&]() -> AlVal { return (sb == fall_blk); });
    const auto do_mv = al_and(mv_fall_p, [&]() -> AlVal { return (sb == fall_blk); });
    const auto est = [&]() -> AlVal {
      if (al_truthy(do_fx) || al_truthy(do_sl0) || al_truthy(do_cp) || al_truthy(do_mv)) {
        const auto fl0 = al_at_c<2>(st);
        const auto fl1 = al_if(al_truthy(do_cp), [&]() { return xav_flag_set(fl0, int64_t{2048}); }, [&]() { return fl0; });
        const auto nfl = al_if(al_truthy(do_mv), [&]() { return xav_flag_set(fl1, int64_t{4096}); }, [&]() { return fl1; });
        const auto aux = al_at_c<8>(st);
        const auto fvm = al_if(al_truthy(do_fx), [&]() { return xav_fx_vk_mask(em, st); }, [&]() { return int64_t{0}; });
        const auto nfxm = ((fvm ^ int64_t{65535}) & int64_t{65535});
        const auto naux = [&]() -> AlVal {
          if (al_truthy(do_fx)) {
            return xav_amir_pack_aux(
              (aux & int64_t{65535}),
              ((al_shr(aux, int64_t{16}) & int64_t{65535}) | fvm),
              ((al_shr(aux, int64_t{32}) & int64_t{65535}) & nfxm)
            );
          } else {
            return aux;
          }
        }();
        const auto do_rsl = al_and(
          al_or(
            al_and(do_fx1, [&]() -> AlVal { return (!(fvm == int64_t{0})); }),
            [&]() -> AlVal {
              return do_sl0;
            }
          ),
          [&]() -> AlVal {
            return al_and((!al_is_null(fx_slot)), [&]() -> AlVal { return xav_flag_pm(fl0, int64_t{1}); });
          }
        );
        const auto nnfx0 = al_if(al_truthy(do_fx), [&]() { return xav_nfx_clr_mask(al_at_c<9>(st), fvm); }, [&]() { return al_at_c<9>(st); });
        const auto nnfx = [&]() -> AlVal {
          if (al_truthy(do_rsl)) {
            return xav_nilsm_clr_slots(
              al_if(al_is_pair(fx_slot), [&]() { return fx_slot; }, [&]() { return al_list(fx_slot); }),
              nnfx0
            );
          } else {
            return nnfx0;
          }
        }();
        const auto nvk = al_if(al_truthy(do_fx), [&]() { return xav_vk_fx_mask_loop(al_at_c<5>(st), fvm, int64_t{0}); }, [&]() { return al_at_c<5>(st); });
        const auto nrs = [&]() -> AlVal {
          if (al_truthy(do_rsl)) {
            return xav_amir_refine_fx_slots(
              al_if(al_is_pair(fx_slot), [&]() { return fx_slot; }, [&]() { return al_list(fx_slot); }),
              al_at_c<6>(st)
            );
          } else {
            return al_at_c<6>(st);
          }
        }();
        const auto ncd0 = [&]() -> AlVal {
          const auto cd = al_at_c<13>(st);
          if (al_truthy(do_mv) && (!((cd & int64_t{262}) == int64_t{0}))) {
            return (cd & (int64_t{262} ^ int64_t{-1}));
          } else {
            return cd;
          }
        }();
        const auto ncd = al_if(al_truthy(do_fx), [&]() { return xav_cd_clr_ptr60(ncd0, fvm); }, [&]() { return ncd0; });
        return xav_amir_st_cfi_of(
          xav_amir_mk_st(
            al_at_c<0>(st),
            al_at_c<1>(st),
            nfl,
            al_at_c<3>(st),
            al_at_c<4>(st),
            nvk,
            nrs,
            al_at_c<7>(st),
            naux,
            nnfx,
            al_at_c<10>(st),
            al_at_c<11>(st),
            al_at_c<12>(st),
            ncd
          ),
          st
        );
      } else {
        return st;
      }
    }();
    return xav_amir_make_edges_fx(
      al_tail(succs),
      st,
      fall_blk,
      fx_blk,
      fx_mask,
      fx_slot,
      z_blk,
      z_mask,
      catch_fall_p,
      mv_fall_p,
      al_cons(al_cons(sb, est), acc)
    );
  }
}

/// Clear a nil-only `nfx` bit (`cd.np60` set, `nfx(r)` set, `cd.ptr60(r)` clear) on edge `nn-blk` where `r != 7` is proven.
/// Sound because every non-nil non-fixnum producer sets `cd.ptr60` under `np60`, except on registers of address
/// provenance (an `adr` register stepped by `add/sub/or/xor r, 0` or `lea d, [b+0]` drops ptr60 but keeps nfx, and a
/// copy into rsp/rbp leaves cd unchanged); those are raw anyway, and the R2-03 deny filter (xav-fx-vk-mask) keeps the
/// refinement off them so the argument holds locally rather than through that invariant.
// local
[[nodiscard]] XaiEdgeList xav_amir_clear_nonnil_edges(XaiEdgeList edges, int64_t nn_blk, int64_t r, XaiEdgeList acc) {
  if (al_is_null(edges)) {
    return al_reverse(acc);
  } else {
    const auto e = al_head(edges);
    const auto sb = al_head(e);
    const auto st = al_tail(e);
    const auto cd = al_at_c<13>(st);
    const auto nfx = al_at_c<9>(st);
    if ((sb == nn_blk) &&
      al_truthy(xav_cd_np60_p(cd)) &&
      al_truthy(xav_nfx_p(nfx, r)) &&
      ((xav_cd_ptr60(cd) & xav_bitm(r)) == int64_t{0}) &&
      (!(xav_fx_vk_mask(xav_bitm(r), st) == int64_t{0}))) {
      const auto st1 = xav_amir_st_cfi_of(
        xav_amir_mk_st(
          al_at_c<0>(st),
          al_at_c<1>(st),
          al_at_c<2>(st),
          al_at_c<3>(st),
          al_at_c<4>(st),
          al_at_c<5>(st),
          al_at_c<6>(st),
          al_at_c<7>(st),
          al_at_c<8>(st),
          xav_nilm_put(xav_nfx_clr(nfx, r), r, nullptr),
          al_at_c<10>(st),
          al_at_c<11>(st),
          al_at_c<12>(st),
          cd
        ),
        st
      );
      return xav_amir_clear_nonnil_edges(al_tail(edges), nn_blk, r, al_cons(al_cons(sb, st1), acc));
    } else {
      return xav_amir_clear_nonnil_edges(al_tail(edges), nn_blk, r, al_cons(e, acc));
    }
  }
}

/// Target block of the zero edge of a catch-chain emptiness test ending block `[s, e)` (`cmp r, 0` or `test r, r`,
/// then `je`/`jne` between two local blocks) when `r` holds exactly gs:[208] ('ctop) in `st`, else -1.
[[nodiscard]] int64_t xav_amir_cempty_blk(XaiInstVec imap, int64_t s, int64_t e, XaiStrIntMap l2b, int64_t fall_blk, XaiAmirSt st) {
  const auto i0 = al_fx_sub(e, int64_t{1});
  const auto fpm = al_at_c<10>(st);
  if ((al_len(fpm) == int64_t{0}) || (i0 < al_fx_add(s, int64_t{1}))) {
    return int64_t{-1};
  } else {
    const auto ins0 = al_at(imap, i0);
    const auto ins1 = al_at(imap, al_fx_sub(i0, int64_t{1}));
    const auto op0 = al_head(ins0);
    const auto op1 = al_head(ins1);
    const auto r = [&]() -> AlVal {
      if ((op1 == int64_t{28}) && al_is_int(xav_i1(ins1)) && al_equal(xav_i1(ins1), xav_i2(ins1))) {
        return xav_i1(ins1);
      } else if ((op1 == int64_t{10}) && al_is_int(xav_i1(ins1)) && al_equal(xav_i2(ins1), int64_t{0})) {
        return xav_i1(ins1);
      } else {
        return int64_t{-1};
      }
    }();
    if ((r < int64_t{0}) ||
      (r >= int64_t{16}) ||
      (!((op0 == int64_t{5}) || (op0 == int64_t{6}))) ||
      (!(al_eq(xav_fpm_tc_kind(fpm, r), al_sym("ctop"))))) {
      return int64_t{-1};
    } else {
      const auto cc = xav_i1(ins0);
      const auto tgt = xav_i2(ins0);
      const auto tk = xav_lbl_key(tgt);
      if (al_equal(cc, "ne")) {
        if (al_truthy(xav_trap_label_p(tgt)) || (al_has(l2b, tk) && (!(al_get(l2b, tk) == fall_blk)))) {
          return fall_blk;
        } else {
          return int64_t{-1};
        }
      } else if (al_equal(cc, "e") && al_has(l2b, tk) && (!(al_get(l2b, tk) == fall_blk))) {
        return al_narrow<int64_t>(al_get(l2b, tk));
      } else {
        return int64_t{-1};
      }
    }
  }
}

/// Target block of the non-zero edge of the catch-chain emptiness test given already-computed `ce-blk`, else -1.
// local
[[nodiscard]] int64_t xav_amir_cnonempty_blk_from(XaiInstVec imap, int64_t e, XaiStrIntMap l2b, int64_t fall_blk, int64_t ce_blk) {
  if (ce_blk < int64_t{0}) {
    return int64_t{-1};
  } else {
    const auto i0 = al_at(imap, al_fx_sub(e, int64_t{1}));
    const auto tk = xav_lbl_key(xav_i2(i0));
    if (al_equal(xav_i1(i0), "e")) {
      return fall_blk;
    } else if (al_has(l2b, tk)) {
      return al_narrow<int64_t>(al_get(l2b, tk));
    } else {
      return int64_t{-1};
    }
  }
}

/// Target block of the in-bounds edge of the h.catch.enter depth check ending block `[s, e)` (`cmp slot, lim` with
/// `slot` exactly the free 'cslot and `lim` exactly `tcb + 63392`), else -1.
[[nodiscard]] int64_t xav_amir_cbound_blk(XaiInstVec imap, int64_t s, int64_t e, XaiStrIntMap l2b, int64_t fall_blk, XaiAmirSt st) {
  const auto fpm = al_at_c<10>(st);
  if ((al_len(fpm) == int64_t{0}) || (al_fx_sub(e, s) < int64_t{2})) {
    return int64_t{-1};
  } else {
    const auto i1 = al_at(imap, al_fx_sub(e, int64_t{2}));
    const auto i0 = al_at(imap, al_fx_sub(e, int64_t{1}));
    if (!(al_eq(al_head(i1), int64_t{22}) &&
      (al_eq(al_head(i0), int64_t{5}) || al_eq(al_head(i0), int64_t{6})) &&
      al_eq(xav_fpm_tc_kind(fpm, xav_i1(i1)), al_sym("cslot")) &&
      al_equal(xav_fpm_tc_prov(fpm, xav_i2(i1)), al_cons(al_sym("tcb"), int64_t{63392})))) {
      return int64_t{-1};
    } else {
      const auto cc = xav_i1(i0);
      const auto tk = xav_lbl_key(xav_i2(i0));
      const auto tb = al_if(al_has(l2b, tk), [&]() { return al_get(l2b, tk); }, [&]() { return int64_t{-1}; });
      if (tb == fall_blk) {
        return int64_t{-1};
      } else if (al_equal(cc, "ae")) {
        return fall_blk;
      } else if (al_equal(cc, "b") && (tb >= int64_t{0})) {
        return tb;
      } else {
        return int64_t{-1};
      }
    }
  }
}

/// `fpm` with each catch-chain fact `(key . value)` of `facts` set (see xav-fpm-drop-catch-facts).
[[nodiscard]] XaiFpMap xav_fpm_put_facts(XaiFpMap fpm, std::vector<AlVal> facts) {
  if (al_list_empty(facts)) {
    return fpm;
  } else {
    return xav_fpm_put_facts(
      al_put(fpm, al_head(al_head(facts)), al_tail(al_head(facts))),
      al_tail(facts)
    );
  }
}

/// Mark the edges of `edges` that enter block `cb` with the catch-chain facts `facts`.
[[nodiscard]] XaiEdgeList xav_amir_mark_facts(XaiEdgeList edges, int64_t cb, std::vector<AlVal> facts, XaiEdgeList acc) {
  if (al_is_null(edges)) {
    return al_reverse(acc);
  } else {
    const auto ed = al_head(edges);
    const auto st = al_tail(ed);
    const auto ned = [&]() -> AlVal {
      if (al_head(ed) == cb) {
        return al_cons(al_head(ed), xav_amir_st_cfi_of(
          xav_amir_mk_st(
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
            xav_fpm_put_facts(al_at_c<10>(st), facts),
            al_at_c<11>(st),
            al_at_c<12>(st),
            al_at_c<13>(st)
          ),
          st
        ));
      } else {
        return ed;
      }
    }();
    return xav_amir_mark_facts(al_tail(edges), cb, facts, al_cons(ned, acc));
  }
}

/// Compute static per-block CFG, jump-table, and branch-guard facts once per block so worklist revisits reuse them in O(1).
/// Returns `(values ok desc-or-err)`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xav_amir_blk_desc(int64_t b, int64_t nb, XaiBlkVec bmap, XaiInstVec imap, std::vector<AlVal> llist, XaiStrIntMap l2b, std::string fn_name, bool has_jtbl_meta, XaiJtblMap jtbl_map, XaiStrIntMap jspan_map, AlMap eq_m, bool need_ubnd) {
  const auto br = al_at(bmap, b);
  const auto s = al_head(br);
  const auto e = al_tail(br);
  const auto nb1 = al_fx_add(b, int64_t{1});
  const auto [succs, is_jtbl, fall_err, disp_tlbl, jlidx] = xav_amir_block_succs_site(
    b,
    nb,
    bmap,
    imap,
    llist,
    l2b,
    fn_name,
    has_jtbl_meta,
    jtbl_map
  );
  if (!al_is_null(fall_err)) {
    return std::make_tuple(nullptr, fall_err);
  } else {
    const auto jinfo = [&]() -> AlVal {
      if (al_truthy(is_jtbl)) {
        if (al_is_null(disp_tlbl) || (!(al_has(jspan_map, disp_tlbl))) || (jlidx < int64_t{0})) {
          return al_sym("jtbl-err");
        } else {
          return al_list(jlidx, disp_tlbl, al_get(jspan_map, disp_tlbl));
        }
      } else {
        return nullptr;
      }
    }();
    const auto next_tail_k = [&]() -> AlVal {
      if ((nb1 < nb) && al_equal(succs, al_list(nb1))) {
        const auto nbr = al_at(bmap, nb1);
        const auto ns = xav_amir_skip_lbls(imap, al_head(nbr), al_tail(nbr));
        if (xav_amir_catch_ret_tail_p(imap, ns, al_tail(nbr))) {
          return xav_i2(al_at(imap, ns));
        } else {
          return int64_t{0};
        }
      } else {
        return int64_t{0};
      }
    }();
    if (al_eq(jinfo, al_sym("jtbl-err"))) {
      return std::make_tuple(nullptr, al_cat(fn_name, ": jump-table dispatch ", al_str(disp_tlbl), " failed bounds-site match"));
    } else {
      const auto [fx_blk, fx_mask, z_blk, z_mask, fx_slots] = [&]() -> std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal> {
        const auto pre = al_if((al_len(eq_m) == int64_t{0}), [&]() { return nullptr; }, [&]() { return al_get(eq_m, b); });
        const auto [gb, gm] = xav_fx_guard_edge(
          imap,
          s,
          e,
          l2b,
          nb1,
          al_if(al_is_pair(pre), [&]() { return al_nth(int64_t{0}, pre); }, [&]() { return nullptr; })
        );
        const auto [zb, zm] = xav_zero_guard_edge(
          imap,
          s,
          e,
          l2b,
          nb1,
          al_if(al_is_pair(pre), [&]() { return al_nth(int64_t{0}, pre); }, [&]() { return nullptr; })
        );
        if (gb >= int64_t{0}) {
          return std::make_tuple(gb, gm, zb, zm, xav_fx_guard_slot(imap, s, e));
        } else {
          const auto [ib, im] = xav_impl_guard_edge(
            imap,
            s,
            e,
            l2b,
            nb1,
            al_if(al_is_pair(pre), [&]() { return al_nth(int64_t{1}, pre); }, [&]() { return nullptr; })
          );
          if (ib >= int64_t{0}) {
            return std::make_tuple(ib, im, zb, zm, xav_fx_guard_slot(imap, s, e));
          } else {
            const auto [fb, fsl] = xav_fx_flag_slot_edge(imap, s, e, l2b, nb1);
            if (fb >= int64_t{0}) {
              return std::make_tuple(fb, int64_t{0}, zb, zm, fsl);
            } else {
              return std::make_tuple(zb, zm, int64_t{-1}, int64_t{0}, al_if((zb < int64_t{0}), [&]() { return nullptr; }, [&]() { return xav_fx_guard_slot(imap, s, e); }));
            }
          }
        }
      }();
      const auto [ub_blk, ub_reg, ub_lim, ub_copy] = [&]() -> std::tuple<AlVal, AlVal, AlVal, AlVal> {
        if (need_ubnd) {
          return xav_ubnd_branch_edge(imap, s, e, l2b, nb1);
        } else {
          return std::make_tuple(int64_t{-1}, int64_t{-1}, int64_t{0}, int64_t{-1});
        }
      }();
      const auto [nn_blk, nn_reg] = xav_nonnil_guard_edge(imap, s, e, l2b, nb1);
      return std::make_tuple(true, std::vector<AlVal>{
        s,
        e,
        succs,
        is_jtbl,
        disp_tlbl,
        jinfo,
        next_tail_k,
        fx_blk,
        fx_mask,
        z_blk,
        z_mask,
        fx_slots,
        ub_blk,
        ub_reg,
        ub_lim,
        xav_amir_fallthrough_catch_ptr_p(imap, s, e),
        xav_amir_fallthrough_mv_marker_p(imap, s, e, l2b, nb1),
        [&]() -> AlVal {
          const auto pre = al_if((al_len(eq_m) == int64_t{0}), [&]() { return nullptr; }, [&]() { return al_get(eq_m, b); });
          return xav_amir_clo_guard_info(
            imap,
            s,
            e,
            l2b,
            nb1,
            al_if(al_is_pair(pre), [&]() { return al_nth(int64_t{0}, pre); }, [&]() { return nullptr; }),
            al_if(al_is_pair(pre), [&]() { return al_nth(int64_t{2}, pre); }, [&]() { return AlMap{}; })
          );
        }(),
        ub_copy,
        nn_blk,
        nn_reg,
      });
    }
  }
}

/// Worklist fixed-point verifier for one lowered x86-64 AIR MIR function, checking CFG safety, R1-R4 GC/ABI invariants,
/// fixnum edges, jump-table bounds, catch-ret unwinds, and catch edges with per-block static fact caching.
// !unique: in_states: (!vec any), bcache: (!vec any)
[[nodiscard]] std::tuple<AlVal, AlVal> xav_amir_wl_loop(XaiIntList wl, int64_t nb, XaiBlkVec bmap, XaiInstVec imap, std::vector<AlVal> llist, XaiStrIntMap l2b, std::vector<AlVal> in_states, std::string fn_name, auto meta_ngc, AlVal rt_tbls, XaiStrSet code_lbls, bool has_jtbl_meta, XaiJtblMap jtbl_map, XaiStrIntMap jspan_map, XaiStrSet seen_jtbls, int64_t steps, AlMap eq_m, int64_t need, std::vector<AlVal> bcache) {
  if (al_is_null(wl)) {
    if (has_jtbl_meta) {
      const auto uerr = xav_amir_check_unreached_jtbls(al_map_keys(jtbl_map), seen_jtbls, fn_name);
      if (al_is_null(uerr)) {
        return std::make_tuple(true, "OK");
      } else {
        return std::make_tuple(nullptr, uerr);
      }
    } else {
      return std::make_tuple(true, "OK");
    }
  } else if (steps <= int64_t{0}) {
    return std::make_tuple(nullptr, al_cat(fn_name, ": AIR MIR CFG verifier exceeded iteration bound"));
  } else {
    const auto b = al_head(wl);
    const auto rem = al_tail(wl);
    const auto cached = al_at(bcache, b);
    const auto [ok_d, desc] = [&]() -> std::tuple<AlVal, AlVal> {
      if (!al_is_null(cached)) {
        return std::make_tuple(true, cached);
      } else {
        return xav_amir_blk_desc(
          b,
          nb,
          bmap,
          imap,
          llist,
          l2b,
          fn_name,
          has_jtbl_meta,
          jtbl_map,
          jspan_map,
          eq_m,
          (!((need & int64_t{1}) == int64_t{0}))
        );
      }
    }();
    if (al_is_null(ok_d)) {
      return std::make_tuple(nullptr, desc);
    } else {
      const std::vector<AlVal> bcache2 = al_if((!al_is_null(cached)), [&]() { return bcache; }, [&]() { return al_put(bcache, b, desc); }); // !unique
      const auto s = al_at_c<0>(desc);
      const auto e = al_at_c<1>(desc);
      const auto succs = al_at_c<2>(desc);
      const auto is_jtbl = al_at_c<3>(desc);
      const auto disp_tlbl = al_at_c<4>(desc);
      const auto seen2 = al_if(al_is_null(disp_tlbl), [&]() { return seen_jtbls; }, [&]() { return al_put(seen_jtbls, disp_tlbl, true); });
      const auto [ok_b, out_st, cedges, err_b] = xav_amir_exec_blk(
        s,
        e,
        imap,
        al_at(in_states, b),
        fn_name,
        meta_ngc,
        al_truthy(is_jtbl),
        al_at_c<5>(desc),
        al_at_c<6>(desc),
        l2b,
        rt_tbls,
        code_lbls,
        nullptr,
        nullptr,
        int64_t{0},
        int64_t{0},
        int64_t{0},
        {},
        need,
        jspan_map
      );
      if (al_is_null(ok_b)) {
        return std::make_tuple(nullptr, err_b);
      } else {
        const auto nb1 = al_fx_add(b, int64_t{1});
        const auto fx_edges0 = xav_amir_make_edges_fx(
          succs,
          out_st,
          nb1,
          al_at_c<7>(desc),
          al_at_c<8>(desc),
          al_at_c<11>(desc),
          al_at_c<9>(desc),
          al_at_c<10>(desc),
          al_truthy(al_at_c<15>(desc)),
          al_truthy(al_at_c<16>(desc)),
          nullptr
        );
        const auto fx_edges = al_if((al_at_c<19>(desc) < int64_t{0}), [&]() { return fx_edges0; }, [&]() { return xav_amir_clear_nonnil_edges(fx_edges0, al_at_c<19>(desc), al_at_c<20>(desc), nullptr); });
        const auto ub_blk = al_at_c<12>(desc);
        const auto ub_edges1 = al_if((ub_blk < int64_t{0}), [&]() { return fx_edges; }, [&]() { return xav_ubnd_mark_edges(fx_edges, ub_blk, al_at_c<13>(desc), al_at_c<14>(desc), nullptr); });
        const auto ub_edges0 = al_if(((ub_blk < int64_t{0}) || (al_at_c<18>(desc) < int64_t{0})), [&]() { return ub_edges1; }, [&]() { return xav_ubnd_mark_edges(ub_edges1, ub_blk, al_at_c<18>(desc), al_at_c<14>(desc), nullptr); });
        const auto ub_edges2 = al_if(al_is_null(al_at_c<17>(desc)), [&]() { return ub_edges0; }, [&]() { return xav_amir_mark_clo_edges(ub_edges0, al_at_c<17>(desc), nullptr); });
        const auto ub_edges = [&]() -> AlVal {
          const auto [hp_blk, hp_reg, hp_d] = xav_amir_hp_prove_edge(imap, s, e, l2b, nb1, al_at_c<10>(out_st));
          if (hp_blk < int64_t{0}) {
            return ub_edges2;
          } else {
            return xav_amir_mark_hp_edges(ub_edges2, hp_blk, hp_reg, hp_d, nullptr);
          }
        }();
        const auto nz_edges = [&]() -> AlVal {
          const auto [nz_blk, nz_m] = xav_nz_guard_edge(
            imap,
            s,
            e,
            l2b,
            nb1,
            [&]() -> AlVal {
              const auto pre = al_if((al_len(eq_m) == int64_t{0}), [&]() { return nullptr; }, [&]() { return al_get(eq_m, b); });
              if (al_is_pair(pre)) {
                return al_nth(int64_t{0}, pre);
              } else {
                return nullptr;
              }
            }()
          );
          if (nz_blk < int64_t{0}) {
            return ub_edges;
          } else {
            return xav_amir_mark_nz_edges(ub_edges, nz_blk, nz_m, nullptr);
          }
        }();
        const auto all_edges = [&]() -> AlVal {
          if (al_truthy(xav_fpm_bare_p(al_at_c<10>(out_st)))) {
            if (al_is_null(cedges)) {
              return nz_edges;
            } else {
              return xav_append_fast(nz_edges, cedges);
            }
          } else {
            const auto ce_blk = xav_amir_cempty_blk(imap, s, e, l2b, nb1, out_st);
            const auto cn_blk = xav_amir_cnonempty_blk_from(imap, e, l2b, nb1, ce_blk);
            const auto cb_blk = xav_amir_cbound_blk(imap, s, e, l2b, nb1, out_st);
            const auto ce0 = [&]() -> AlVal {
              if (ce_blk < int64_t{0}) {
                return nz_edges;
              } else {
                return xav_amir_mark_facts(
                  nz_edges,
                  ce_blk,
                  std::vector<AlVal>{
                    al_cons(int64_t{32}, al_sym("cempty")),
                    al_cons(int64_t{34}, al_sym("cbound")),
                  },
                  nullptr
                );
              }
            }();
            const auto ce1 = [&]() -> AlVal {
              if (cn_blk < int64_t{0}) {
                return ce0;
              } else {
                return xav_amir_mark_facts(
                  ce0,
                  cn_blk,
                  std::vector<AlVal>{al_cons(int64_t{32}, al_sym("cnonempty"))},
                  nullptr
                );
              }
            }();
            const auto ce2 = [&]() -> AlVal {
              if (cb_blk < int64_t{0}) {
                return ce1;
              } else {
                return xav_amir_mark_facts(
                  ce1,
                  cb_blk,
                  std::vector<AlVal>{al_cons(int64_t{34}, al_sym("cbound"))},
                  nullptr
                );
              }
            }();
            if (al_is_null(cedges)) {
              return ce2;
            } else {
              return xav_append_fast(ce2, cedges);
            }
          }
        }();
        const auto ee = al_if(((need & int64_t{4}) == int64_t{0}), [&]() { return ""; }, [&]() { return xav_amir_entry_edges_err(all_edges); });
        if (!(al_equal(ee, ""))) {
          return std::make_tuple(nullptr, al_cat(fn_name, "@", al_str(al_fx_sub(e, int64_t{1})), ": ", ee));
        } else {
          const std::vector<AlVal> is2 = xav_amir_prop_edges(all_edges, in_states, nb, rem, fn_name); // !unique
          const auto err_p = al_at(is2, al_fx_add(nb, int64_t{1}));
          if (!al_is_null(err_p)) {
            return std::make_tuple(nullptr, err_p);
          } else {
            const auto wl2 = al_at(is2, nb);
            return xav_amir_wl_loop(
              wl2,
              nb,
              bmap,
              imap,
              llist,
              l2b,
              is2,
              fn_name,
              meta_ngc,
              rt_tbls,
              code_lbls,
              has_jtbl_meta,
              jtbl_map,
              jspan_map,
              seen2,
              al_fx_sub(steps, int64_t{1}),
              eq_m,
              need,
              bcache2
            );
          }
        }
      }
    }
  }
}

/// Check entry stack guard covering `min-frame` bytes: fast 3-instruction `gs:[504]` guard for frames <= 4096 B,
/// or the 7-instruction frame-sized guard (or 4-instruction huge-frame trap) with verified size and skip target.
[[nodiscard]] bool xav_amir_has_guard_p(std::vector<AlVal> insts, auto min_frame) {
  if (al_list_empty(insts)) {
    return false;
  } else if (al_is_pair(al_tail(insts)) &&
    al_is_pair(al_tail(al_tail(insts))) &&
    al_equal(al_head(insts), al_list(int64_t{70}, int64_t{11}, int64_t{504})) &&
    (((min_frame <= int64_t{4096}) &&
        al_equal(al_nth(int64_t{1}, insts), al_list(int64_t{22}, int64_t{4}, int64_t{11})) &&
        al_equal(al_nth(int64_t{2}, insts), al_list(int64_t{5}, "be", "rt_sb_stack_err"))) ||
      (al_equal(al_nth(int64_t{1}, insts), al_list(int64_t{28}, int64_t{11}, int64_t{11})) &&
        al_is_pair(al_nth(int64_t{2}, insts)) &&
        al_equal(al_head(al_nth(int64_t{2}, insts)), int64_t{5}) &&
        al_equal(al_nth(int64_t{1}, al_nth(int64_t{2}, insts)), "e") &&
        al_is_pair(al_tail(al_tail(al_tail(insts)))) &&
        al_truthy([&]() -> AlVal {
          const auto lok = al_nth(int64_t{2}, al_nth(int64_t{2}, insts));
          const auto r3 = al_tail(al_tail(al_tail(insts)));
          return al_or(
            (al_equal(al_head(r3), al_list(int64_t{7}, "rt_sb_stack_err")) &&
              al_is_pair(al_tail(r3)) &&
              al_equal(al_nth(int64_t{1}, r3), al_list(int64_t{0}, lok))),
            [&]() -> AlVal {
              return al_and(
                al_is_pair(al_tail(r3)),
                [&]() -> AlVal {
                  return al_and(
                    al_is_pair(al_tail(al_tail(r3))),
                    [&]() -> AlVal {
                      return al_and(
                        al_is_pair(al_tail(al_tail(al_tail(r3)))),
                        [&]() -> AlVal {
                          return al_and(
                            al_is_pair(al_tail(al_tail(al_tail(al_tail(r3))))),
                            [&]() -> AlVal {
                              return al_and(
                                al_is_pair(al_head(r3)),
                                [&]() -> AlVal {
                                  return al_and(
                                    al_equal(al_head(al_head(r3)), int64_t{11}),
                                    [&]() -> AlVal {
                                      return al_and(
                                        al_equal(al_nth(int64_t{1}, al_head(r3)), int64_t{11}),
                                        [&]() -> AlVal {
                                          return al_and(
                                            [&]() -> AlVal {
                                              const auto imm = al_nth(int64_t{2}, al_head(r3));
                                              return (al_is_int(imm) && (!al_is_f64(imm)) && (imm > int64_t{4096}) && (imm >= min_frame));
                                            }(),
                                            [&]() -> AlVal {
                                              return (al_equal(al_nth(int64_t{1}, r3), al_list(int64_t{5}, "b", "rt_sb_stack_err")) &&
                                                al_equal(al_nth(int64_t{2}, r3), al_list(int64_t{22}, int64_t{4}, int64_t{11})) &&
                                                al_equal(al_nth(int64_t{3}, r3), al_list(int64_t{5}, "be", "rt_sb_stack_err")) &&
                                                al_equal(al_nth(int64_t{4}, r3), al_list(int64_t{0}, lok)));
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
        }())))) {
    return true;
  } else {
    return xav_amir_has_guard_p(al_tail(insts), min_frame);
  }
}

/// Analysis 1 checks of one MIR function entry `(fn-lbl meta-ngc tot-bytes noguard-p insts [jtbls])`: its own entry
/// label first, the entry stack guard, and every instruction's structure, operand and label bounds. nil or the error.
// local
[[nodiscard]] AlVal xav_amir_fn_bounds_err(auto fent, auto ll, XaiStrSet fn_entries, XaiStrSet code_lbls, bool strict_p, auto bopts) {
  const auto flen = al_if(al_is_pair(fent), [&]() { return xav_list_len(fent); }, [&]() { return int64_t{-1}; });
  if (!((flen == int64_t{5}) || (flen == int64_t{6}))) {
    return "malformed AIR MIR function entry";
  } else {
    const auto fn_name = al_str(al_nth(int64_t{0}, fent));
    const auto tot_bytes = al_nth(int64_t{2}, fent);
    const auto insts = al_nth(int64_t{4}, fent);
    const auto req_frame = al_if((al_is_int(tot_bytes) && (!al_is_f64(tot_bytes)) && (tot_bytes > int64_t{0})), [&]() { return (tot_bytes + int64_t{16}); }, [&]() { return int64_t{0}; });
    if ((!al_is_pair(insts)) ||
      (!al_is_pair(al_head(insts))) ||
      (!(al_eq(al_head(al_head(insts)), int64_t{0}))) ||
      (!al_is_pair(al_tail(al_head(insts)))) ||
      (!(al_equal(xav_lbl_key(xav_i1(al_head(insts))), xav_lbl_key(fn_name))))) {
      return al_cat(fn_name, ": AIR MIR function must start with (0 fn-lbl)");
    } else if (al_is_null(al_nth(int64_t{3}, fent)) && (!(xav_amir_has_guard_p(insts, req_frame)))) {
      return al_cat(fn_name, ": missing entry stack guard (gs:[504])");
    } else {
      const auto berr = xav_amir_check_bounds_loop(
        insts,
        int64_t{0},
        fn_name,
        al_if(al_is_null(ll), [&]() { return AlMap{}; }, [&]() { return ll; }),
        fn_entries,
        code_lbls,
        strict_p,
        bopts
      );
      if (!al_is_null(berr)) {
        return berr;
      } else if (al_truthy(xav_bopts_fpx_p(bopts))) {
        return nullptr;
      } else {
        return xav_amir_fpx_guard_err(
          insts,
          fn_name,
          al_if((flen == int64_t{6}), [&]() { return al_nth(int64_t{5}, fent); }, [&]() { return nullptr; })
        );
      }
    }
  }
}

/// Worklist verification of one function body from its entry state `in0` (xav-amir-wl-loop; `has-jt` with the jump-table
/// maps): (values ok msg). A rejected body runs once more with `need` bit 3, which turns the stack read guard
/// (xav-amir-stack-read-err) off, and that run's error is the one reported when it has one: the guard only rejects
/// bodies every other rule accepts, so it never changes another rule's diagnostic (rt-tbls slot 17 runs only that
/// second pass, xav-amir-mir-fail-msg). The block-visit budget grows with
/// the block count `nb` (64 visits per block over a base of 40000), as the unwritten-byte sets (fpm key 40) of a large
/// frame can widen a block's entry state many times (a 22,255-instruction -O2 function needs 53,049 visits).
/// Allocate fresh `!vec` state table of size `nb + 2` seeded with entry state `st0` at block 0.
// local
// !unique: -> (!vec any)
[[nodiscard]] std::vector<AlVal> xav_amir_init_in_vec(int64_t nb, XaiAmirSt st0) {
  const std::vector<AlVal> v = al_vec_make(al_fx_add(nb, int64_t{2}), nullptr); // !unique
  return al_put(v, int64_t{0}, st0);
}

/// Run the MIR CFG worklist verifier for one function, retrying without the stack-read guard to preserve diagnostic priority.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xav_amir_wl_run(int64_t nb, XaiBlkVec bmap, XaiInstVec imap, std::vector<AlVal> llist, XaiStrIntMap l2b, XaiAmirSt st0, std::string fn_name, auto meta_ngc, AlVal rt_tbls, XaiStrSet code_lbls, bool has_jt, XaiJtblMap jtbl_map, XaiStrIntMap jspan_map, AlMap eq_m, int64_t need) {
  const auto fuel = al_fx_add(int64_t{40000}, al_fx_mul(int64_t{64}, nb));
  const auto [ok, msg] = xav_amir_wl_loop(
    al_list(int64_t{0}),
    nb,
    bmap,
    imap,
    llist,
    l2b,
    xav_amir_init_in_vec(nb, st0),
    fn_name,
    meta_ngc,
    rt_tbls,
    code_lbls,
    has_jt,
    jtbl_map,
    jspan_map,
    AlMap{},
    fuel,
    eq_m,
    al_if(al_truthy(xav_rt_tbl(rt_tbls, int64_t{17}, nullptr)), [&]() { return (need | int64_t{8}); }, [&]() { return need; }),
    al_vec_make(nb, nullptr)
  );
  if (al_truthy(ok)) {
    return std::make_tuple(true, msg);
  } else {
    const auto [ok2, msg2] = xav_amir_wl_loop(
      al_list(int64_t{0}),
      nb,
      bmap,
      imap,
      llist,
      l2b,
      xav_amir_init_in_vec(nb, st0),
      fn_name,
      meta_ngc,
      rt_tbls,
      code_lbls,
      has_jt,
      jtbl_map,
      jspan_map,
      AlMap{},
      fuel,
      eq_m,
      (need | int64_t{8}),
      al_vec_make(nb, nullptr)
    );
    return std::make_tuple(nullptr, al_if(al_truthy(ok2), [&]() { return msg; }, [&]() { return msg2; }));
  }
}

/// Verify one AIR-lowered x86-64 MIR function entry `(fn-lbl meta-ngc tot-bytes noguard-p insts [jtbls])` that already
/// passed the module-wide Analysis 1 pre-pass (xav-amir-fn-bounds-err in xav-amir-compute-interproc). A function
/// that reads r10 on entry with no verified producer of its environment (xav-env-ungrounded, rt-tbls slot 11 value t)
/// or that materializes a refused static closure record (xav-sclo-roots, slot 11 value its diagnostic) is rejected
/// once its body verifies (a body error is reported first). The closure CFI words are tracked only when the function has a CFI sink: a static one
/// (xav-inst-needs-cfi-p) or a direct transfer into an r10-reading closure body (rt-tbls slot 10); any other function
/// runs with the fail-closed constant CFI slots of xav-amir-mk-st, which no check consults. A tracked function starts
/// with r10 a guarded closure, and an r10 reader with the EN mark that it is the very closure it was entered with
/// (xav-cfe-en-p; only a reader's self transfers consult it).
/// Populate per-function cached slots `18..21` (`in-mir-nhr`, `in-raw-mv`, `t2-in-b`, `in-mir-ipra`) on a 23-slot vec `rt-tbls` (slot 22 = `fn-fxret`).
// local
[[nodiscard]] std::vector<AlVal> xav_amir_fn_rt_tbls(AlVal rt_tbls, std::string fn_name) {
  const auto mnhr = xav_rt_tbl(rt_tbls, int64_t{5}, nullptr);
  const auto in_nhr = ((!al_is_null(mnhr)) && al_has(mnhr, fn_name));
  const auto rm = xav_rt_tbl(rt_tbls, int64_t{16}, nullptr);
  const auto in_rm = ((!al_is_null(rm)) && al_has(rm, fn_name));
  const auto t2m = xav_rt_tbl(rt_tbls, int64_t{15}, nullptr);
  const auto t2b = al_if(((!al_is_null(t2m)) && al_has(t2m, fn_name)), [&]() { return al_get(t2m, fn_name); }, [&]() { return int64_t{0}; });
  const auto mip = xav_rt_tbl(rt_tbls, int64_t{13}, nullptr);
  const auto in_ip = ((!al_is_null(mip)) && al_has(mip, fn_name));
  const auto fxr = xav_rt_tbl(rt_tbls, int64_t{22}, nullptr);
  if (al_is_vec(rt_tbls) && (al_len(rt_tbls) >= int64_t{22})) {
    return std::vector<AlVal>{
      al_at_c<0>(rt_tbls),
      al_at_c<1>(rt_tbls),
      al_at_c<2>(rt_tbls),
      al_at_c<3>(rt_tbls),
      al_at_c<4>(rt_tbls),
      mnhr,
      al_at_c<6>(rt_tbls),
      al_at_c<7>(rt_tbls),
      al_at_c<8>(rt_tbls),
      al_at_c<9>(rt_tbls),
      al_at_c<10>(rt_tbls),
      al_at_c<11>(rt_tbls),
      al_at_c<12>(rt_tbls),
      mip,
      al_at_c<14>(rt_tbls),
      t2m,
      rm,
      al_at_c<17>(rt_tbls),
      in_nhr,
      in_rm,
      t2b,
      in_ip,
      fxr,
    };
  } else {
    return std::vector<AlVal>{
      xav_rt_tbl(rt_tbls, int64_t{0}, AlMap{}),
      xav_rt_tbl(rt_tbls, int64_t{1}, AlMap{}),
      xav_rt_tbl(rt_tbls, int64_t{2}, AlMap{}),
      xav_rt_tbl(rt_tbls, int64_t{3}, AlMap{}),
      xav_rt_tbl(rt_tbls, int64_t{4}, AlMap{}),
      mnhr,
      xav_rt_tbl(rt_tbls, int64_t{6}, nullptr),
      xav_rt_tbl(rt_tbls, int64_t{7}, nullptr),
      xav_rt_tbl(rt_tbls, int64_t{8}, nullptr),
      xav_rt_tbl(rt_tbls, int64_t{9}, nullptr),
      xav_rt_tbl(rt_tbls, int64_t{10}, nullptr),
      xav_rt_tbl(rt_tbls, int64_t{11}, nullptr),
      xav_rt_tbl(rt_tbls, int64_t{12}, nullptr),
      mip,
      xav_rt_tbl(rt_tbls, int64_t{14}, nullptr),
      t2m,
      rm,
      xav_rt_tbl(rt_tbls, int64_t{17}, nullptr),
      in_nhr,
      in_rm,
      t2b,
      in_ip,
      fxr,
    };
  }
}

/// Verify one x86-64 AIR MIR function entry (stack balance, R1-R4, jump tables, CFI, and closure-environment roots).
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_amir_verify_fn(auto fent, [[maybe_unused]] XaiStrSet fn_entries, AlVal rt_tbls, XaiStrSet code_lbls) {
  const auto flen = al_if(al_is_pair(fent), [&]() { return xav_list_len(fent); }, [&]() { return int64_t{-1}; });
  if (!((flen == int64_t{5}) || (flen == int64_t{6}))) {
    return std::make_tuple(nullptr, "malformed AIR MIR function entry", int64_t{0});
  } else {
    const auto fn_name = al_str(al_nth(int64_t{0}, fent));
    const auto meta_ngc = al_nth(int64_t{1}, fent);
    const auto ftbls = xav_amir_fn_rt_tbls(rt_tbls, fn_name);
    const auto icache = al_at_c<9>(ftbls);
    const auto idx_res = al_if(((!al_is_null(icache)) && al_has(icache, fn_name)), [&]() { return al_get(icache, fn_name); }, [&]() { return xav_index_fn(al_nth(int64_t{4}, fent)); });
    const auto n = al_nth(int64_t{0}, idx_res);
    const auto imap = al_nth(int64_t{1}, idx_res);
    const auto bmap = al_nth(int64_t{2}, idx_res);
    const auto nb = al_nth(int64_t{3}, idx_res);
    const auto l2b = al_nth(int64_t{4}, idx_res);
    const auto llist = al_nth(int64_t{5}, idx_res);
    const auto need_ptr60 = al_nth(int64_t{7}, idx_res);
    const auto cd0 = (al_truthy(need_ptr60) ? int64_t{72057594037927936LL} : int64_t{0});
    const auto cfi_p = al_or(
      (!(al_is_null(al_nth(int64_t{8}, idx_res)))),
      [&]() -> AlVal {
        return [&]() -> AlVal {
          const auto ec = al_at_c<10>(ftbls);
          return ((!al_is_null(ec)) && al_has(ec, fn_name));
        }();
      }
    );
    const auto root_v = [&]() -> AlVal {
      const auto er = al_at_c<11>(ftbls);
      if (al_is_null(er)) {
        return nullptr;
      } else {
        return al_map_get_or(er, fn_name, nullptr);
      }
    }();
    const auto reader_p = xav_amir_env_reader_p(fn_name, ftbls);
    const auto need = (((al_truthy(al_nth(int64_t{6}, idx_res)) ? int64_t{1} : int64_t{0}) | (al_truthy(cfi_p) ? int64_t{2} : int64_t{0})) | (al_truthy(reader_p) ? int64_t{4} : int64_t{0}));
    const auto am0 = (al_truthy(al_at_c<18>(ftbls)) ? int64_t{0} : int64_t{4096});
    const auto in0 = [&]() -> AlVal {
      if (al_truthy(cfi_p)) {
        return xav_amir_st_cfie(
          xav_amir_mk_st(
            int64_t{0},
            int64_t{0},
            int64_t{0},
            am0,
            int64_t{0},
            int64_t{1515543125},
            int64_t{0},
            nullptr,
            int64_t{0},
            int64_t{0},
            AlMap{},
            AlMap{},
            int64_t{0},
            cd0
          ),
          int64_t{2049},
          int64_t{1024},
          nullptr,
          (al_truthy(reader_p) ? int64_t{4294967296LL} : int64_t{0})
        );
      } else {
        return xav_amir_mk_st(
          int64_t{0},
          int64_t{0},
          int64_t{0},
          am0,
          int64_t{0},
          int64_t{1515543125},
          int64_t{0},
          nullptr,
          int64_t{0},
          int64_t{0},
          AlMap{},
          AlMap{},
          int64_t{0},
          cd0
        );
      }
    }();
    const auto [vok, vmsg, vn] = [&]() -> std::tuple<AlVal, AlVal, AlVal> {
      if (flen == int64_t{6}) {
        const auto [jok, jerr, jtbl_map, claimed] = xav_amir_build_jtbl_map(al_nth(int64_t{5}, fent), l2b, fn_name, AlMap{}, AlMap{});
        if (al_is_null(jok)) {
          return std::make_tuple(nullptr, jerr, n);
        } else {
          const auto cerr = xav_amir_check_unclaimed_jtbl_lbls(llist, claimed, fn_name);
          const auto jspan_map = xav_amir_build_jspan_map(al_nth(int64_t{5}, fent), AlMap{});
          if (!al_is_null(cerr)) {
            return std::make_tuple(nullptr, cerr, n);
          } else {
            const auto [ok, msg] = xav_amir_wl_run(
              nb,
              bmap,
              imap,
              llist,
              l2b,
              in0,
              fn_name,
              meta_ngc,
              ftbls,
              code_lbls,
              true,
              jtbl_map,
              jspan_map,
              xav_amir_copy_eq(n, nb, bmap, imap, llist, l2b, fn_name, true, jtbl_map),
              need
            );
            if (al_truthy(ok)) {
              return std::make_tuple(true, "OK", n);
            } else {
              return std::make_tuple(nullptr, msg, n);
            }
          }
        }
      } else {
        const auto [ok, msg] = xav_amir_wl_run(
          nb,
          bmap,
          imap,
          llist,
          l2b,
          in0,
          fn_name,
          meta_ngc,
          ftbls,
          code_lbls,
          false,
          AlMap{},
          AlMap{},
          xav_amir_copy_eq(n, nb, bmap, imap, llist, l2b, fn_name, nullptr, AlMap{}),
          need
        );
        if (al_truthy(ok)) {
          return std::make_tuple(true, "OK", n);
        } else {
          return std::make_tuple(nullptr, msg, n);
        }
      }
    }();
    if ((!al_truthy(vok)) || al_is_null(root_v)) {
      return std::make_tuple(vok, vmsg, vn);
    } else if (al_is_str(root_v)) {
      return std::make_tuple(nullptr, al_cat(fn_name, root_v), vn);
    } else if (al_truthy(xav_env_ext_entry_p(fn_name))) {
      return std::make_tuple(nullptr, al_cat(fn_name, ": externally callable entry reads r10 as its closure environment on entry;", " another unit can enter it without a verified environment"), vn);
    } else if (al_eq(root_v, al_sym("wp-top"))) {
      return std::make_tuple(nullptr, al_cat(fn_name, ": top-level function reads r10 as its closure environment on entry;", " the host enters it through its static closure record"), vn);
    } else {
      return std::make_tuple(nullptr, al_cat(fn_name, ": root entrypoint reads r10 as its closure environment on entry, but no verified", " caller in this dump passes it one (no function that does not read r10 itself reaches it", " through direct transfers or entry addresses)"), vn);
    }
  }
}

/// Record the jump-table metadata names of `jtbls` (function `fname`) in `owners`: (values owners err), err the first
/// table name already defined by any function.
[[nodiscard]] std::tuple<AlVal, AlVal> xav_amir_dup_jtbl_names(auto jtbls, std::string fname, XaiStrStrMap owners) {
  if (!al_is_pair(jtbls)) {
    return std::make_tuple(owners, nullptr);
  } else if (!(al_is_pair(al_head(jtbls)) && al_is_str(al_head(al_head(jtbls))))) {
    return xav_amir_dup_jtbl_names(al_tail(jtbls), fname, owners);
  } else {
    const auto k = al_head(al_head(jtbls));
    if (al_has(owners, k)) {
      return std::make_tuple(owners, al_cat(fname, ": jump table ", k, " already defined by ", al_get(owners, k)));
    } else {
      return xav_amir_dup_jtbl_names(
        al_tail(jtbls),
        fname,
        al_put(owners, k, al_cat("table of ", fname))
      );
    }
  }
}

/// Fold xav-amir-dup-jtbl-names over every function entry `(fn-lbl meta-ngc bytes noguard insts [jtbls])`.
[[nodiscard]] std::tuple<AlVal, AlVal> xav_amir_dup_jtbl_fns(std::vector<AlVal> fents, XaiStrStrMap owners) {
  if (!al_is_pair(fents)) {
    return std::make_tuple(owners, nullptr);
  } else {
    const auto fe = al_head(fents);
    if (al_is_pair(fe) && (xav_list_len(fe) == int64_t{6})) {
      const auto [o1, err] = xav_amir_dup_jtbl_names(al_nth(int64_t{5}, fe), al_str(al_nth(int64_t{0}, fe)), owners);
      if (al_is_null(err)) {
        return xav_amir_dup_jtbl_fns(al_tail(fents), o1);
      } else {
        return std::make_tuple(o1, err);
      }
    } else {
      return xav_amir_dup_jtbl_fns(al_tail(fents), owners);
    }
  }
}

/// Build the set of all defined function entry labels in a MIR dump so direct call/tailcall targets can be validated.
[[nodiscard]] XaiStrSet xav_amir_collect_entries(std::vector<AlVal> fents, XaiStrSet m) {
  if (al_list_empty(fents)) {
    return m;
  } else {
    const auto fe = al_head(fents);
    const auto nm = al_if(al_is_pair(fe), [&]() { return al_str(al_nth(int64_t{0}, fe)); }, [&]() { return nullptr; });
    return xav_amir_collect_entries(
      al_tail(fents),
      al_if(al_is_null(nm), [&]() { return m; }, [&]() { return al_put(m, xav_lbl_key(nm), true); })
    );
  }
}

/// Verify every lowered x86-64 MIR function in a module dump, accumulating total function and instruction counts.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xav_amir_verify_fns_loop(std::vector<AlVal> fents, XaiStrSet fn_entries, AlVal rt_tbls, XaiStrSet code_lbls, int64_t nf, int64_t ni) {
  if (al_list_empty(fents)) {
    return std::make_tuple(true, "OK", nf, ni);
  } else {
    const auto [ok, msg, cnt] = xav_amir_verify_fn(al_head(fents), fn_entries, rt_tbls, code_lbls);
    if (al_is_null(ok)) {
      return std::make_tuple(nullptr, msg, nf, ni);
    } else {
      return xav_amir_verify_fns_loop(
        al_tail(fents),
        fn_entries,
        rt_tbls,
        code_lbls,
        al_fx_add(nf, int64_t{1}),
        al_fx_add(ni, cnt)
      );
    }
  }
}

/// Analysis 0 (shape) fused with the label pre-passes in ONE traversal of the instruction stream `insts` of function
/// `fname` (each pass over the parsed dump is memory-bound, so one walk replaces four): every IR instruction must be a
/// proper list headed by a fixnum opcode in 0..242, checked before any later pass reads an operand, so a malformed dump
/// (empty instruction, non-numeric or BigInt opcode, vector, dotted stream) is rejected with a diagnostic instead of
/// crashing. Each label `(0 lbl)` joins the dump's code labels `code-lbls`, the label owners `owners` (a string or
/// numeric label some function already defines, in its stream or as a metadata jump table, is `dup-err`, the first
/// one) and, as a well-formed 2-element label, the function's local labels `ll`. Returns
/// (values shape-err code-lbls owners dup-err ll).
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal> xav_amir_pre_insts(auto insts, int64_t idx, std::string fname, XaiStrSet code_lbls, XaiStrStrMap owners, auto dup_err, XaiStrSet ll) {
  if (al_is_null(insts)) {
    return std::make_tuple(nullptr, code_lbls, owners, dup_err, ll);
  } else if (!al_is_pair(insts)) {
    return std::make_tuple(al_cat(fname, ": instruction stream is not a proper list"), code_lbls, owners, dup_err, ll);
  } else {
    const auto ins = al_head(insts);
    const auto alen = al_if(al_is_pair(ins), [&]() { return xav_list_len(ins); }, [&]() { return int64_t{-1}; });
    if (!((alen > int64_t{0}) &&
      al_is_int(al_head(ins)) &&
      (al_head(ins) >= int64_t{0}) &&
      (al_head(ins) <= int64_t{272}))) {
      return std::make_tuple(al_cat(fname, "@", al_str(idx), ": malformed IR instruction (expected a proper list headed by an opcode 0..272): ", al_str(ins)), code_lbls, owners, dup_err, ll);
    } else if ((!(al_eq(al_head(ins), int64_t{0}))) || (alen < int64_t{2})) {
      return xav_amir_pre_insts(
        al_tail(insts),
        al_fx_add(idx, int64_t{1}),
        fname,
        code_lbls,
        owners,
        dup_err,
        ll
      );
    } else {
      const auto l = xav_i1(ins);
      const auto k = xav_lbl_key(l);
      const auto named = (al_is_str(l) || al_is_int(l));
      const auto dup1 = [&]() -> AlVal {
        if (!al_is_null(dup_err)) {
          return dup_err;
        } else if (al_truthy(named) && al_has(owners, k)) {
          return al_cat(fname, ": duplicate label definition ", al_str(l), " (already defined by ", al_get(owners, k), ")");
        } else {
          return nullptr;
        }
      }();
      return xav_amir_pre_insts(
        al_tail(insts),
        al_fx_add(idx, int64_t{1}),
        fname,
        al_put(code_lbls, k, true),
        al_if((al_truthy(named) && al_is_null(dup1)), [&]() { return al_put(owners, k, fname); }, [&]() { return owners; }),
        dup1,
        al_if(((alen == int64_t{2}) && al_truthy(xav_lbl_operand_ok_p(l))), [&]() { return al_put(ll, k, true); }, [&]() { return ll; })
      );
    }
  }
}

/// True when `xs` is a proper list of label strings.
[[nodiscard]] bool xav_amir_jtbl_strs_ok_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (!al_is_pair(xs)) {
    return false;
  } else if (!al_is_str(al_head(xs))) {
    return false;
  } else {
    return xav_amir_jtbl_strs_ok_p(al_tail(xs));
  }
}

/// Structural check of the optional 6th element `(jtbls)` on an AIR MIR function entry: nil or a proper list of
/// `(jtbl-lbl tgt1 ...)` entries where `jtbl-lbl` starts with `xjtbl_` and every target is a string.
[[nodiscard]] AlVal xav_amir_jtbls_shape_err(auto jtbls, std::string fn_name) {
  if (al_is_null(jtbls)) {
    return nullptr;
  } else if (!al_is_pair(jtbls)) {
    return al_cat(fn_name, ": malformed AIR MIR jump-table metadata (expected proper list)");
  } else {
    const auto jt = al_head(jtbls);
    if (al_is_pair(jt) &&
      (xav_list_len(jt) >= int64_t{2}) &&
      al_is_str(al_head(jt)) &&
      al_truthy(xav_str_starts_with_p(al_head(jt), "xjtbl_")) &&
      xav_amir_jtbl_strs_ok_p(al_tail(jt))) {
      return xav_amir_jtbls_shape_err(al_tail(jtbls), fn_name);
    } else {
      return al_cat(fn_name, ": malformed AIR MIR jump-table entry: ", al_str(jt));
    }
  }
}

/// Shape check (meta-ngc in 0..2147483647, then every instruction, then the jump-table metadata) and label pre-passes
/// (xav-amir-pre-insts) over every 5- or 6-element function entry `(fn-lbl meta-ngc bytes noguard insts [jtbls])`, so a
/// BigInt/string field can never reach the fixnum-only pre-passes or step pass; every named entry's own label joins
/// `code-lbls`. Returns (values shape-err code-lbls dup-err llmaps), `llmaps` the local label maps in entry order (nil
/// for a malformed entry); after a shape error the other results are not used.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xav_amir_pre_fns(auto fents, XaiStrSet code_lbls, XaiStrStrMap owners, auto dup_err, std::vector<AlVal> lls) {
  if (!al_is_pair(fents)) {
    return std::make_tuple(nullptr, code_lbls, dup_err, al_reverse(lls));
  } else {
    const auto fe = al_head(fents);
    const auto flen = al_if(al_is_pair(fe), [&]() { return xav_list_len(fe); }, [&]() { return int64_t{-1}; });
    const auto cl0 = al_if((al_is_pair(fe) && (!(al_is_null(al_nth(int64_t{0}, fe))))), [&]() { return al_put(code_lbls, xav_lbl_key(al_str(al_nth(int64_t{0}, fe))), true); }, [&]() { return code_lbls; });
    if (!((flen == int64_t{5}) || (flen == int64_t{6}))) {
      return xav_amir_pre_fns(al_tail(fents), cl0, owners, dup_err, al_cons(nullptr, lls));
    } else {
      const auto ngc = al_nth(int64_t{1}, fe);
      const auto fname = al_str(al_nth(int64_t{0}, fe));
      if (!(al_is_int(ngc) && (ngc >= int64_t{0}) && (ngc <= int64_t{2147483647}))) {
        return std::make_tuple(al_cat(fname, ": malformed AIR MIR function entry (meta-ngc must be an integer 0..2147483647): ", al_str(ngc)), cl0, dup_err, nullptr);
      } else {
        const auto [ie, cl1, own1, dup1, ll] = xav_amir_pre_insts(
          al_nth(int64_t{4}, fe),
          int64_t{0},
          fname,
          cl0,
          owners,
          dup_err,
          AlMap{}
        );
        const auto je = al_if((al_is_null(ie) && (flen == int64_t{6})), [&]() { return xav_amir_jtbls_shape_err(al_nth(int64_t{5}, fe), fname); }, [&]() { return nullptr; });
        if ((!al_is_null(ie)) || (!al_is_null(je))) {
          return std::make_tuple(al_if(al_is_null(ie), [&]() { return je; }, [&]() { return ie; }), cl1, dup1, nullptr);
        } else {
          return xav_amir_pre_fns(al_tail(fents), cl1, own1, dup1, al_cons(ll, lls));
        }
      }
    }
  }
}

/// Structural pre-check of an (xa-air-mir-dump[-v2] mode air-h air-l mir-fns [rt-air]) form before any pass reads it,
/// fused with the MIR label pre-passes (xav-amir-pre-fns): (values shape-err code-lbls dup-err llmaps), shape-err nil or
/// the diagnostic for a wrong element count (5, or 6 for `-v2`), a `-v2` entry without its evidence element, or a
/// malformed MIR function entry / instruction stream, dup-err nil or the first label
/// defined twice (xav-amir-dup-jtbl-fns records every metadata jump table first; a dotted function list, which
/// xav-verify-air-form-rt rejects before any duplicate is reported, skips it). Every label of a dump must name
/// exactly one place: the direct ELF assembler keeps one label table for the whole program and lets a later definition
/// silently overwrite an earlier one (xa-lbl-put), so a label defined twice would send direct calls, jumps and table
/// words to code this verifier only checked elsewhere or never.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xav_amir_dump_pre(auto form) {
  if (!(al_truthy(xav_mir_dump_len_ok_p(xav_mir_dump_root_of(form, "x64"), form)))) {
    return std::make_tuple("malformed xa-air-mir-dump (expected 5 elements, or 6 for -v2)", AlMap{}, nullptr, nullptr);
  } else if (al_is_null(al_nth(int64_t{2}, form)) &&
    al_is_null(al_nth(int64_t{3}, form)) &&
    al_is_null(al_nth(int64_t{4}, form))) {
    return std::make_tuple("empty xa-air-mir-dump (no AIR or MIR input)", AlMap{}, nullptr, nullptr);
  } else if (!(al_is_null(xav_mir_dump_form_ev_err(form, "x64")))) {
    return std::make_tuple(al_cat("[", al_str(al_nth(int64_t{1}, form)), " MIR] ", al_str(xav_mir_dump_form_ev_err(form, "x64"))), AlMap{}, nullptr, nullptr);
  } else {
    const auto [owners0, jerr] = [&]() -> std::tuple<AlVal, AlVal> {
      if (xav_list_len(al_nth(int64_t{4}, form)) < int64_t{0}) {
        return std::make_tuple(AlMap{}, nullptr);
      } else {
        return xav_amir_dup_jtbl_fns(xav_mir_dump_strip_ev_fns(al_nth(int64_t{4}, form)), AlMap{});
      }
    }();
    const auto [e, code_lbls, dup_err, llmaps] = xav_amir_pre_fns(
      xav_mir_dump_strip_ev_fns(al_nth(int64_t{4}, form)),
      AlMap{},
      owners0,
      jerr,
      {}
    );
    return std::make_tuple(al_if(al_is_null(e), [&]() { return nullptr; }, [&]() { return al_cat("[", al_str(al_nth(int64_t{1}, form)), " MIR] ", e); }), code_lbls, dup_err, llmaps);
  }
}

/// Verify either an (air-module ...) OR a full (xa-air-mir-dump[-v2] ...) using pre-built runtime tables.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal> xav_verify_air_form_rt(auto form, AlVal rt_tbls) {
  if (!al_is_pair(form)) {
    return std::make_tuple(nullptr, "AIR dump root must be a list", int64_t{0}, int64_t{0}, int64_t{0});
  } else if (al_equal(xav_air_id(al_head(form)), "air-module")) {
    const auto [ok, msg, nf] = xav_air_verify_mod(form);
    return std::make_tuple(ok, msg, nf, int64_t{0}, int64_t{0});
  } else if (al_is_pair(xav_mir_dump_root_of(form, "x64")) && (xav_list_len(form) == int64_t{6})) {
    return std::make_tuple(nullptr, "rt-air-v1 requires linked-image verification with --image", int64_t{0}, int64_t{0}, int64_t{0});
  } else if (al_is_pair(xav_mir_dump_root_of(form, "x64"))) {
    const auto [serr, code_lbls, dup_err, llmaps] = xav_amir_dump_pre(form);
    if (!al_is_null(serr)) {
      return std::make_tuple(nullptr, serr, int64_t{0}, int64_t{0}, int64_t{0});
    } else {
      const auto mode = al_nth(int64_t{1}, form);
      const auto hmod = al_nth(int64_t{2}, form);
      const auto lmod = al_nth(int64_t{3}, form);
      const auto mir_fns = xav_mir_dump_strip_ev_fns(al_nth(int64_t{4}, form));
      const auto [ok_h, msg_h, nf_h] = [&]() -> std::tuple<AlVal, AlVal, AlVal> {
        if (al_is_null(hmod)) {
          return std::make_tuple(true, "OK", int64_t{0});
        } else {
          return xav_air_verify_mod_opts(hmod, al_is_null(mir_fns));
        }
      }();
      if (al_is_null(ok_h)) {
        return std::make_tuple(nullptr, al_cat("[", al_str(mode), " AIR-H] ", msg_h), int64_t{0}, int64_t{0}, int64_t{0});
      } else {
        const auto [ok_l, msg_l, nf_l] = [&]() -> std::tuple<AlVal, AlVal, AlVal> {
          if (al_is_null(lmod)) {
            return std::make_tuple(true, "OK", int64_t{0});
          } else {
            return xav_air_verify_mod_opts(lmod, al_is_null(mir_fns));
          }
        }();
        if (al_is_null(ok_l)) {
          return std::make_tuple(nullptr, al_cat("[", al_str(mode), " AIR-L] ", msg_l), nf_h, int64_t{0}, int64_t{0});
        } else if ((!al_is_null(mir_fns)) && (xav_list_len(mir_fns) < int64_t{0})) {
          return std::make_tuple(nullptr, al_cat("[", al_str(mode), " MIR] malformed mir-fns list (dotted tail)"), al_fx_add(nf_h, nf_l), int64_t{0}, int64_t{0});
        } else {
          const auto fn_entries = xav_amir_collect_entries(mir_fns, AlMap{});
          const auto strict_p = xav_rt_strict_unpriv_p(rt_tbls);
          const auto bopts = ((al_truthy(xav_rt_image_fpx_p(rt_tbls)) ? int64_t{1} : int64_t{0}) | (al_truthy(xav_rt_allow_priv_isa_p(rt_tbls)) ? int64_t{2} : int64_t{0}));
          const auto d4a_err = al_if(((!al_truthy(strict_p)) && ((!al_is_null(hmod)) || (!al_is_null(lmod)))), [&]() { return xav_amir_check_unpriv_d4a_fns(mir_fns); }, [&]() { return nullptr; });
          if (!al_is_null(d4a_err)) {
            return std::make_tuple(nullptr, al_cat("[", al_str(mode), " MIR] ", d4a_err), al_fx_add(nf_h, nf_l), int64_t{0}, int64_t{0});
          } else {
            const auto [b_err, fn_amasks, fn_mvmin, icache, env_callers, env_roots, env_ext] = [&]() -> std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal, AlVal, AlVal> {
              if (al_is_null(mir_fns) || (!al_is_null(dup_err))) {
                return std::make_tuple(nullptr, AlMap{}, AlMap{}, AlMap{}, AlMap{}, AlMap{}, AlMap{});
              } else {
                return xav_amir_compute_interproc(
                  mir_fns,
                  llmaps,
                  al_list(fn_entries, code_lbls, strict_p, bopts)
                );
              }
            }();
            const auto fn_mvmin1 = al_if(((!al_is_null(mir_fns)) && al_is_null(dup_err) && al_is_null(b_err)), [&]() { return xav_t2_seed_raw_mv_mvmin(al_nth(int64_t{4}, form), lmod, fn_mvmin, icache); }, [&]() { return fn_mvmin; });
            const auto mir_nhr = al_if(((!al_is_null(mir_fns)) && al_is_null(dup_err) && al_is_null(b_err)), [&]() { return xav_amir_compute_nhr_set(mir_fns, xav_rt_tbl(rt_tbls, int64_t{0}, AlMap{}), icache); }, [&]() { return AlMap{}; });
            const auto mir_ipra = al_if(((!al_is_null(mir_fns)) && al_is_null(dup_err) && al_is_null(b_err)), [&]() { return xav_amir_compute_ipra(mir_fns, mir_nhr, icache); }, [&]() { return AlMap{}; });
            const auto fn_fxret = al_if(((!al_is_null(mir_fns)) && al_is_null(dup_err) && al_is_null(b_err)), [&]() { return xav_amir_compute_fxret(mir_fns, icache); }, [&]() { return AlMap{}; });
            const auto dump_no_tc = al_if(((!al_is_null(mir_fns)) && al_is_null(dup_err) && al_is_null(b_err)), [&]() { return xav_amir_dump_no_tc_p(mir_fns); }, [&]() { return nullptr; });
            const auto tbls = std::vector<AlVal>{
              xav_rt_tbl(rt_tbls, int64_t{0}, AlMap{}),
              xav_rt_tbl(rt_tbls, int64_t{1}, AlMap{}),
              xav_rt_tbl(rt_tbls, int64_t{2}, AlMap{}),
              xav_rt_tbl(rt_tbls, int64_t{3}, AlMap{}),
              xav_rt_tbl(rt_tbls, int64_t{4}, AlMap{}),
              mir_nhr,
              strict_p,
              fn_amasks,
              fn_mvmin1,
              icache,
              env_callers,
              env_roots,
              env_ext,
              mir_ipra,
              dump_no_tc,
              xav_t2_in_bytes_map(al_nth(int64_t{4}, form), lmod, AlMap{}),
              xav_t2_raw_mv_set(al_nth(int64_t{4}, form), lmod),
              nullptr,
              nullptr,
              nullptr,
              int64_t{0},
              nullptr,
              fn_fxret,
            };
            const auto [ok_m, msg_m, m_fns, m_insts] = [&]() -> std::tuple<AlVal, AlVal, AlVal, AlVal> {
              if (al_is_null(mir_fns)) {
                return std::make_tuple(true, "OK", int64_t{0}, int64_t{0});
              } else if (!al_is_null(dup_err)) {
                return std::make_tuple(nullptr, dup_err, int64_t{0}, int64_t{0});
              } else if (!al_is_null(b_err)) {
                return std::make_tuple(nullptr, b_err, int64_t{0}, int64_t{0});
              } else {
                return xav_amir_verify_fns_loop(mir_fns, fn_entries, tbls, code_lbls, int64_t{0}, int64_t{0});
              }
            }();
            if (al_is_null(ok_m)) {
              return std::make_tuple(nullptr, [&]() -> AlVal {
                if ((!al_is_null(dup_err)) || (!al_is_null(b_err))) {
                  return al_cat("[", al_str(mode), " MIR] ", msg_m);
                } else {
                  return xav_amir_mir_fail_msg(
                    mir_fns,
                    fn_entries,
                    tbls,
                    code_lbls,
                    form,
                    lmod,
                    al_str(mode),
                    msg_m
                  );
                }
              }(), al_fx_add(nf_h, nf_l), m_fns, m_insts);
            } else {
              const auto v2_p = al_equal(al_nth(int64_t{1}, xav_mir_dump_root_of(form, "x64")), int64_t{2});
              const auto [ok_t2, msg_t2] = xav_x64_tier2_verify_mod(al_nth(int64_t{4}, form), lmod, v2_p);
              if (al_is_null(ok_t2)) {
                return std::make_tuple(nullptr, al_cat("[", al_str(mode), " MIR-T2] ", msg_t2), al_fx_add(nf_h, nf_l), m_fns, m_insts);
              } else {
                return std::make_tuple(true, "OK", al_fx_add(nf_h, nf_l), m_fns, m_insts);
              }
            }
          }
        }
      }
    }
  } else {
    return std::make_tuple(nullptr, al_cat("unknown AIR dump head: ", al_str(al_head(form))), int64_t{0}, int64_t{0}, int64_t{0});
  }
}

/// The error to report when the x86-64 MIR functions `mir-fns` of dump `form` failed verification with `tbls` and `msg`
/// (`mode` tags it): the Tier-2 evidence error (xav-x64-tier2-verify-mod over `lmod`) when the functions verify with the
/// stack read guard off (rt-tbls slot 17) and that evidence fails, as the guard only rejects what every other rule
/// accepts and so must not hide a Tier-2 diagnostic; else `msg` itself as an MIR error.
// local
[[nodiscard]] std::string xav_amir_mir_fail_msg(auto mir_fns, auto fn_entries, AlVal tbls, auto code_lbls, auto form, auto lmod, std::string mode, std::string msg) {
  const auto [ok_g, _mg, _gf, _gi] = xav_amir_verify_fns_loop(
    al_narrow<std::vector<AlVal>>(mir_fns),
    al_narrow<XaiStrSet>(fn_entries),
    al_if(al_is_vec(tbls), [&]() { return al_put(tbls, int64_t{17}, true); }, [&]() { return al_append(tbls, al_list(true)); }),
    al_narrow<XaiStrSet>(code_lbls),
    int64_t{0},
    int64_t{0}
  );
  if (!al_truthy(ok_g)) {
    return al_cat("[", mode, " MIR] ", msg);
  } else {
    const auto [ok_t2, msg_t2] = xav_x64_tier2_verify_mod(
      al_nth(int64_t{4}, form),
      lmod,
      al_equal(al_nth(int64_t{1}, xav_mir_dump_root_of(form, "x64")), int64_t{2})
    );
    if (al_truthy(ok_t2)) {
      return al_cat("[", mode, " MIR] ", msg);
    } else {
      return al_cat("[", mode, " MIR-T2] ", msg_t2);
    }
  }
}

/// Verify the parsed forms of one dump file: exactly one dump form, since a trailing form would never be verified.
[[nodiscard]] std::tuple<bool, std::string, int64_t, int64_t, int64_t> xav_verify_air_forms_rt(std::vector<AlVal> forms, AlVal rt_tbls, std::string what) {
  if (al_list_empty(forms)) {
    return std::make_tuple(false, al_cat("empty AIR file: ", what), int64_t{0}, int64_t{0}, int64_t{0});
  } else if (!al_list_empty(al_tail(forms))) {
    return std::make_tuple(false, al_cat("unexpected top-level forms after the AIR dump in ", what), int64_t{0}, int64_t{0}, int64_t{0});
  } else {
    return xav_verify_air_form_rt(al_head(forms), rt_tbls);
  }
}

/// Read, parse (pure `try-parse-lisp`), and verify an `.airdump` S-expression file using pre-built runtime tables.
// effects: (!fs-ro !try)
[[nodiscard]] std::tuple<bool, std::string, int64_t, int64_t, int64_t> xav_verify_air_file_rt(std::string air_path, AlVal rt_tbls) {
  if (!al_truthy(xav_file_exists_p(air_path))) {
    return std::make_tuple(false, al_cat("AIR file not found: ", air_path), int64_t{0}, int64_t{0}, int64_t{0});
  } else {
    const auto rf = al_try([=]() -> std::string {
      return al_read_file(air_path);
    });
    if (!(al_is_vec(rf) && al_eq(al_at_c<0>(rf), al_sym("ok")))) {
      return std::make_tuple(false, al_cat("AIR parse error in ", air_path, ": ", al_str(al_at_c<1>(rf))), int64_t{0}, int64_t{0}, int64_t{0});
    } else {
      const auto pr = al_try_parse_lisp(al_at_c<1>(rf));
      if (!(al_is_vec(pr) && al_eq(al_at_c<0>(pr), al_sym("ok")))) {
        return std::make_tuple(false, al_cat("AIR parse error in ", air_path, ": ", al_str(al_at_c<1>(pr))), int64_t{0}, int64_t{0}, int64_t{0});
      } else {
        return xav_verify_air_forms_rt(al_at_c<1>(pr), rt_tbls, air_path);
      }
    }
  }
}

/// Dump `-O2` AIR-H/AIR-L/MIR (running GC slot counts, xa-be-x64-gcd) for one source and verify it with pre-built
/// runtime tables, like xav-verify-lisp-air-rt.
// effects: (!fs-ro !exec !try)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal> xav_verify_lisp_air_o2_rt(std::string comp, std::string lisp_path, std::string td, std::string tag, AlVal rt_tbls) {
  const auto ap = xav_path_join(td, al_cat(tag, ".airdump"));
  const auto [ok_d, msg_d] = xav_run_cmd(
    al_list(
      comp,
      "--call",
      "xa-dump-air-mir-o2-to",
      "--aln-file-arg",
      lisp_path,
      "--arg",
      ap
    ),
    al_cat("dump-air-o2 ", tag)
  );
  if (al_is_null(ok_d)) {
    return std::make_tuple(nullptr, msg_d, int64_t{0}, int64_t{0}, int64_t{0});
  } else {
    return xav_verify_air_file_rt(ap, rt_tbls);
  }
}

/// Dump and verify a `.aln` source file under AIR or M4b using pre-built runtime tables.
// effects: (!fs-ro !exec !try)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal> xav_verify_lisp_air_rt(std::string comp, std::string lisp_path, std::string td, std::string tag, bool m4b_p, AlVal rt_tbls) {
  const auto ap = xav_path_join(td, al_cat(tag, ".airdump"));
  const auto fn_name = (m4b_p ? "xa-dump-air-m4b-mir-to" : "xa-dump-air-mir-to");
  const auto [ok_d, msg_d] = xav_run_cmd(
    al_list(comp, "--call", fn_name, "--aln-file-arg", lisp_path, "--arg", ap),
    al_cat("dump-air ", tag)
  );
  if (al_is_null(ok_d)) {
    return std::make_tuple(nullptr, msg_d, int64_t{0}, int64_t{0}, int64_t{0});
  } else {
    return xav_verify_air_file_rt(ap, rt_tbls);
  }
}

/// True when `v` is an exact integer (never f64) whose low 3 bits are zero (a tagged fixnum / 8-byte aligned offset).
// local
[[nodiscard]] bool xav_fxret_imm8_p(auto v) {
  return (al_is_int(v) && (!al_is_f64(v)) && al_equal(al_mod(v, int64_t{8}), int64_t{0}));
}

/// True when GPR `r` (0..15) is marked proven low-3-bits-zero in 16-bit mask `fxm`.
// local
[[nodiscard]] bool xav_fxret_has_p(int64_t fxm, auto r) {
  return (al_truthy(fixnump(r)) &&
    (r >= int64_t{0}) &&
    (r < int64_t{16}) &&
    (!((fxm & xav_bitm(r)) == int64_t{0})));
}

/// Set GPR `r`'s bit in `fxm`, never marking rsp (4) or rbp (5) as fixnums.
// local
[[nodiscard]] int64_t xav_fxret_set(int64_t fxm, auto r) {
  if (al_truthy(fixnump(r)) &&
    (r >= int64_t{0}) &&
    (r < int64_t{16}) &&
    (!(r == int64_t{4})) &&
    (!(r == int64_t{5}))) {
    return (fxm | xav_bitm(r));
  } else {
    return fxm;
  }
}

/// Step `fxm` across one non-call MIR instruction (fail closed via xav-gpr-write-superset on every unmodeled opcode).
// local
[[nodiscard]] int64_t xav_fxret_step_noncall(std::vector<AlVal> ins, int64_t fxm) {
  const auto op = al_head(ins);
  const auto base = (fxm & ((xav_gpr_write_superset(ins) ^ int64_t{65535}) & int64_t{65535}));
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{1}:
      {
        if (xav_fxret_has_p(fxm, xav_i2(ins))) {
          return xav_fxret_set(base, xav_i1(ins));
        } else {
          return base;
        }
      }
      case int64_t{4}:
      {
        if (xav_fxret_imm8_p(xav_i2(ins))) {
          return xav_fxret_set(base, xav_i1(ins));
        } else {
          return base;
        }
      }
      case int64_t{163}:
      {
        const auto d = xav_i1(ins);
        const auto s = xav_i2(ins);
        if (al_equal(d, s) || (xav_fxret_has_p(fxm, d) && xav_fxret_has_p(fxm, s))) {
          return xav_fxret_set(base, d);
        } else {
          return base;
        }
      }
      case int64_t{23}:
      case int64_t{25}:
      {
        if (xav_fxret_has_p(fxm, xav_i1(ins)) && xav_fxret_has_p(fxm, xav_i2(ins))) {
          return xav_fxret_set(base, xav_i1(ins));
        } else {
          return base;
        }
      }
      case int64_t{24}:
      case int64_t{27}:
      {
        const auto d = xav_i1(ins);
        const auto s = xav_i2(ins);
        if (al_equal(d, s) || (xav_fxret_has_p(fxm, d) && xav_fxret_has_p(fxm, s))) {
          return xav_fxret_set(base, d);
        } else {
          return base;
        }
      }
      case int64_t{26}:
      {
        if (xav_fxret_has_p(fxm, xav_i1(ins)) || xav_fxret_has_p(fxm, xav_i2(ins))) {
          return xav_fxret_set(base, xav_i1(ins));
        } else {
          return base;
        }
      }
      case int64_t{11}:
      case int64_t{12}:
      case int64_t{32}:
      case int64_t{33}:
      {
        if (xav_fxret_has_p(fxm, xav_i1(ins)) && xav_fxret_imm8_p(xav_i2(ins))) {
          return xav_fxret_set(base, xav_i1(ins));
        } else {
          return base;
        }
      }
      case int64_t{31}:
      {
        if (xav_fxret_has_p(fxm, xav_i1(ins)) || xav_fxret_imm8_p(xav_i2(ins))) {
          return xav_fxret_set(base, xav_i1(ins));
        } else {
          return base;
        }
      }
      case int64_t{34}:
      {
        const auto sh = xav_i2(ins);
        if (xav_fxret_has_p(fxm, xav_i1(ins)) ||
          (al_truthy(fixnump(sh)) && ((sh & int64_t{63}) >= int64_t{3}))) {
          return xav_fxret_set(base, xav_i1(ins));
        } else {
          return base;
        }
      }
      case int64_t{56}:
      {
        if (xav_fxret_has_p(fxm, xav_i2(ins))) {
          return xav_fxret_set(base, xav_i1(ins));
        } else {
          return base;
        }
      }
      case int64_t{57}:
      case int64_t{61}:
      {
        if (xav_fxret_has_p(fxm, xav_i1(ins))) {
          return xav_fxret_set(base, xav_i1(ins));
        } else {
          return base;
        }
      }
      case int64_t{76}:
      {
        if (xav_fxret_has_p(fxm, xav_i2(ins)) && xav_fxret_has_p(fxm, xav_i3(ins))) {
          return xav_fxret_set(base, xav_i2(ins));
        } else {
          return base;
        }
      }
      case int64_t{77}:
      {
        if (xav_fxret_has_p(fxm, xav_i2(ins)) || xav_fxret_imm8_p(xav_i3(ins))) {
          return xav_fxret_set(base, xav_i1(ins));
        } else {
          return base;
        }
      }
      case int64_t{14}:
      {
        if (xav_fxret_has_p(fxm, xav_i2(ins)) && xav_fxret_imm8_p(xav_i3(ins))) {
          return xav_fxret_set(base, xav_i1(ins));
        } else {
          return base;
        }
      }
      case int64_t{148}:
      {
        const auto sc = xav_i4(ins);
        if (xav_fxret_has_p(fxm, xav_i2(ins)) &&
          xav_fxret_imm8_p(xav_i5(ins)) &&
          al_truthy(fixnump(sc)) &&
          ((sc >= int64_t{3}) || xav_fxret_has_p(fxm, xav_i3(ins)))) {
          return xav_fxret_set(base, xav_i1(ins));
        } else {
          return base;
        }
      }
      default: break;
    }
  }
  return base;
}

/// Execute basic block `[i, e)` under candidate fixnum-return set `fxset`: `(values trap-p fxm-out deps)`.
// local
[[nodiscard]] std::tuple<bool, int64_t, std::vector<AlVal>> xav_fxret_exec_blk(int64_t i, int64_t e, XaiInstVec imap, int64_t fxm, XaiStrSet fxset, std::vector<AlVal> deps) {
  if (i >= e) {
    return std::make_tuple(false, fxm, deps);
  } else {
    const auto ins = al_at(imap, i);
    const auto op = al_head(ins);
    if (op == int64_t{9}) {
      const auto tgt = xav_i1(ins);
      if (al_truthy(xav_trap_label_p(tgt))) {
        return std::make_tuple(true, int64_t{0}, deps);
      } else if (al_equal(tgt, "rt_x64_wr_slow")) {
        return xav_fxret_exec_blk(
          al_fx_add(i, int64_t{1}),
          e,
          imap,
          (fxm & int64_t{62463}),
          fxset,
          deps
        );
      } else if (al_truthy(xav_rt_fx_ret_p(tgt))) {
        return xav_fxret_exec_blk(
          al_fx_add(i, int64_t{1}),
          e,
          imap,
          ((fxm & int64_t{49160}) | int64_t{1}),
          fxset,
          deps
        );
      } else if (al_is_str(tgt) &&
        (!(al_truthy(xav_str_ends_with_p(tgt, "$f64")))) &&
        (!(al_truthy(xav_str_starts_with_p(tgt, "rt_")))) &&
        al_has(fxset, xav_norm_callee_fn(tgt))) {
        const auto nt = xav_norm_callee_fn(tgt);
        return xav_fxret_exec_blk(
          al_fx_add(i, int64_t{1}),
          e,
          imap,
          ((fxm & int64_t{49160}) | int64_t{1}),
          fxset,
          al_cons(nt, deps)
        );
      } else {
        return xav_fxret_exec_blk(
          al_fx_add(i, int64_t{1}),
          e,
          imap,
          (fxm & int64_t{49160}),
          fxset,
          deps
        );
      }
    } else if (op == int64_t{59}) {
      return xav_fxret_exec_blk(
        al_fx_add(i, int64_t{1}),
        e,
        imap,
        (fxm & int64_t{49160}),
        fxset,
        deps
      );
    } else {
      return xav_fxret_exec_blk(
        al_fx_add(i, int64_t{1}),
        e,
        imap,
        xav_fxret_step_noncall(ins, fxm),
        fxset,
        deps
      );
    }
  }
}

/// Detect `[(25 r r2)] (13|31 r 7) [(140 cc f) (141 f)] (5|6 "e"|"ne" tgt)` at end of `[s, e)`: `(values zf-blk add-m)`.
// local
[[nodiscard]] std::tuple<int64_t, int64_t> xav_fxret_guard_edge(XaiInstVec imap, int64_t s, int64_t e, XaiStrIntMap l2b, int64_t fall, int64_t nb) {
  const auto i0 = al_fx_sub(e, int64_t{1});
  if (i0 <= s) {
    return std::make_tuple(int64_t{-1}, int64_t{0});
  } else {
    const auto last = al_at(imap, i0);
    const auto lop = al_head(last);
    if (!((lop == int64_t{5}) || (lop == int64_t{6}))) {
      return std::make_tuple(int64_t{-1}, int64_t{0});
    } else {
      const auto cc = xav_i1(last);
      const auto tgt = xav_i2(last);
      const auto tb = al_map_get_or(l2b, xav_lbl_key(tgt), int64_t{-1});
      const auto zf_blk = [&]() -> AlVal {
        if (tb == fall) {
          return int64_t{-1};
        } else if (al_equal(cc, "e")) {
          return tb;
        } else if (al_equal(cc, "ne")) {
          if (fall < nb) {
            return fall;
          } else {
            return int64_t{-1};
          }
        } else {
          return int64_t{-1};
        }
      }();
      if (zf_blk < int64_t{0}) {
        return std::make_tuple(int64_t{-1}, int64_t{0});
      } else {
        const auto [k, kill_m] = xav_fx_guard_pre_jcc(imap, s, i0);
        if (k < s) {
          return std::make_tuple(int64_t{-1}, int64_t{0});
        } else {
          const auto ins1 = al_at(imap, k);
          const auto op1 = al_head(ins1);
          const auto r = al_if((((op1 == int64_t{13}) || (op1 == int64_t{31})) && al_equal(xav_i2(ins1), int64_t{7})), [&]() { return xav_i1(ins1); }, [&]() { return int64_t{-1}; });
          if (r < int64_t{0}) {
            return std::make_tuple(int64_t{-1}, int64_t{0});
          } else {
            const auto m0 = xav_fxret_set(int64_t{0}, r);
            const auto m1 = [&]() -> AlVal {
              if ((k > s) &&
                al_truthy([&]() -> AlVal {
                  const auto p = al_at(imap, al_fx_sub(k, int64_t{1}));
                  return ((al_head(p) == int64_t{25}) && al_equal(xav_i1(p), r));
                }())) {
                return xav_fxret_set(m0, xav_i2(al_at(imap, al_fx_sub(k, int64_t{1}))));
              } else {
                return m0;
              }
            }();
            return std::make_tuple(zf_blk, (m1 & ((kill_m ^ int64_t{65535}) & int64_t{65535})));
          }
        }
      }
    }
  }
}

/// Join outgoing mask `fm` into block `sb` of `inm`, enqueueing `sb` onto `wl` when its MUST-mask changes.
// local
[[nodiscard]] std::tuple<std::vector<AlVal>, XaiIntList> xav_fxret_push(int64_t sb, int64_t fm, std::vector<AlVal> inm, XaiIntList wl) {
  const auto old = al_at(inm, sb);
  if (al_is_null(old)) {
    return std::make_tuple(al_put(inm, sb, fm), al_cons(sb, wl));
  } else {
    const auto j = (old & fm);
    if (j == old) {
      return std::make_tuple(inm, wl);
    } else {
      return std::make_tuple(al_put(inm, sb, j), al_cons(sb, wl));
    }
  }
}

/// Enqueue all local jump-table successors `succs` with mask `fm`.
// local
[[nodiscard]] std::tuple<std::vector<AlVal>, XaiIntList> xav_fxret_push_all(XaiIntList succs, int64_t fm, std::vector<AlVal> inm, XaiIntList wl) {
  if (al_is_null(succs)) {
    return std::make_tuple(inm, wl);
  } else {
    const auto [inm1, wl1] = xav_fxret_push(al_head(succs), fm, inm, wl);
    return xav_fxret_push_all(al_tail(succs), fm, inm1, wl1);
  }
}

/// Check whether a non-local tail transfer target `tgt` is a trap, proven fx runtime helper, or user fn in `fxset`.
// local
[[nodiscard]] std::tuple<bool, std::vector<AlVal>> xav_fxret_tail_ok(auto tgt, XaiStrSet fxset, std::vector<AlVal> deps) {
  if (al_truthy(xav_trap_label_p(tgt)) || al_truthy(xav_rt_fx_ret_p(tgt))) {
    return std::make_tuple(true, deps);
  } else if (al_is_str(tgt) &&
    (!(al_truthy(xav_str_ends_with_p(tgt, "$f64")))) &&
    (!(al_truthy(xav_str_starts_with_p(tgt, "rt_")))) &&
    al_has(fxset, xav_norm_callee_fn(tgt))) {
    return std::make_tuple(true, al_cons(xav_norm_callee_fn(tgt), deps));
  } else {
    return std::make_tuple(false, deps);
  }
}

/// Bounded forward MUST-dataflow worklist proving every reachable return/tail-call of one function returns a fixnum.
// local
[[nodiscard]] std::tuple<bool, std::vector<AlVal>> xav_fxret_wl(XaiIntList wl, int64_t nb, XaiBlkVec bmap, XaiInstVec imap, std::vector<AlVal> llist, XaiStrIntMap l2b, std::string fn_name, bool has_jt, XaiJtblMap jmap, XaiStrSet fxset, std::vector<AlVal> inm, std::vector<AlVal> deps, int64_t steps) {
  if (al_is_null(wl)) {
    return std::make_tuple(true, deps);
  } else if (steps <= int64_t{0}) {
    return std::make_tuple(false, {});
  } else {
    const auto b = al_head(wl);
    const auto rem = al_tail(wl);
    const auto rng = al_at(bmap, b);
    const auto s = al_head(rng);
    const auto e = al_tail(rng);
    const auto fm0 = al_at(inm, b);
    if (s >= e) {
      if (al_fx_add(b, int64_t{1}) >= nb) {
        return std::make_tuple(false, {});
      } else {
        const auto [inm1, wl1] = xav_fxret_push(al_fx_add(b, int64_t{1}), fm0, inm, rem);
        return xav_fxret_wl(
          wl1,
          nb,
          bmap,
          imap,
          llist,
          l2b,
          fn_name,
          has_jt,
          jmap,
          fxset,
          inm1,
          deps,
          al_fx_sub(steps, int64_t{1})
        );
      }
    } else {
      const auto [trap_p, fm, deps1] = xav_fxret_exec_blk(s, e, imap, fm0, fxset, deps);
      if (al_truthy(trap_p)) {
        return xav_fxret_wl(
          rem,
          nb,
          bmap,
          imap,
          llist,
          l2b,
          fn_name,
          has_jt,
          jmap,
          fxset,
          inm,
          deps1,
          al_fx_sub(steps, int64_t{1})
        );
      } else {
        const auto last = al_at(imap, al_fx_sub(e, int64_t{1}));
        const auto lop = al_head(last);
        if (lop == int64_t{21}) {
          if (xav_fxret_has_p(fm, int64_t{0})) {
            return xav_fxret_wl(
              rem,
              nb,
              bmap,
              imap,
              llist,
              l2b,
              fn_name,
              has_jt,
              jmap,
              fxset,
              inm,
              deps1,
              al_fx_sub(steps, int64_t{1})
            );
          } else {
            return std::make_tuple(false, {});
          }
        } else if ((lop == int64_t{7}) || (lop == int64_t{8})) {
          const auto tgt = xav_i1(last);
          const auto tk = xav_lbl_key(tgt);
          if (al_has(l2b, tk)) {
            const auto [inm1, wl1] = xav_fxret_push(al_narrow<int64_t>(al_get(l2b, tk)), fm, inm, rem);
            return xav_fxret_wl(
              wl1,
              nb,
              bmap,
              imap,
              llist,
              l2b,
              fn_name,
              has_jt,
              jmap,
              fxset,
              inm1,
              deps1,
              al_fx_sub(steps, int64_t{1})
            );
          } else {
            const auto [tok, deps2] = xav_fxret_tail_ok(tgt, fxset, deps1);
            if (al_truthy(tok)) {
              return xav_fxret_wl(
                rem,
                nb,
                bmap,
                imap,
                llist,
                l2b,
                fn_name,
                has_jt,
                jmap,
                fxset,
                inm,
                deps2,
                al_fx_sub(steps, int64_t{1})
              );
            } else {
              return std::make_tuple(false, {});
            }
          }
        } else if ((lop == int64_t{5}) || (lop == int64_t{6})) {
          const auto tgt = xav_i2(last);
          const auto tk = xav_lbl_key(tgt);
          const auto fall = al_fx_add(b, int64_t{1});
          if (fall >= nb) {
            return std::make_tuple(false, {});
          } else {
            const auto [zf_blk, add_m] = xav_fxret_guard_edge(imap, s, e, l2b, fall, nb);
            const auto fm_fall = al_if((fall == zf_blk), [&]() { return (fm | add_m); }, [&]() { return fm; });
            const auto [inm1, wl1] = xav_fxret_push(fall, fm_fall, inm, rem);
            if (al_has(l2b, tk)) {
              const auto tb = al_get(l2b, tk);
              const auto fm_t = al_if((tb == zf_blk), [&]() { return (fm | add_m); }, [&]() { return fm; });
              const auto [inm2, wl2] = xav_fxret_push(tb, fm_t, inm1, wl1);
              return xav_fxret_wl(
                wl2,
                nb,
                bmap,
                imap,
                llist,
                l2b,
                fn_name,
                has_jt,
                jmap,
                fxset,
                inm2,
                deps1,
                al_fx_sub(steps, int64_t{1})
              );
            } else {
              const auto [tok, deps2] = xav_fxret_tail_ok(tgt, fxset, deps1);
              if (al_truthy(tok)) {
                return xav_fxret_wl(
                  wl1,
                  nb,
                  bmap,
                  imap,
                  llist,
                  l2b,
                  fn_name,
                  has_jt,
                  jmap,
                  fxset,
                  inm1,
                  deps2,
                  al_fx_sub(steps, int64_t{1})
                );
              } else {
                return std::make_tuple(false, {});
              }
            }
          }
        } else if (lop == int64_t{60}) {
          const auto [succs, is_jt, jerr, _d] = xav_amir_block_succs(b, nb, bmap, imap, llist, l2b, fn_name, has_jt, jmap);
          if (al_truthy(is_jt) && al_is_null(jerr)) {
            const auto [inm1, wl1] = xav_fxret_push_all(succs, fm, inm, rem);
            return xav_fxret_wl(
              wl1,
              nb,
              bmap,
              imap,
              llist,
              l2b,
              fn_name,
              has_jt,
              jmap,
              fxset,
              inm1,
              deps1,
              al_fx_sub(steps, int64_t{1})
            );
          } else {
            return std::make_tuple(false, {});
          }
        } else {
          if (al_fx_add(b, int64_t{1}) >= nb) {
            return std::make_tuple(false, {});
          } else {
            const auto [inm1, wl1] = xav_fxret_push(al_fx_add(b, int64_t{1}), fm, inm, rem);
            return xav_fxret_wl(
              wl1,
              nb,
              bmap,
              imap,
              llist,
              l2b,
              fn_name,
              has_jt,
              jmap,
              fxset,
              inm1,
              deps1,
              al_fx_sub(steps, int64_t{1})
            );
          }
        }
      }
    }
  }
}

/// Seed worklist root blocks `ks` (entry block 0 and all address-taken handler blocks) with conservative mask 0.
// local
[[nodiscard]] std::vector<AlVal> xav_fxret_seed_roots(XaiIntList ks, std::vector<AlVal> inm) {
  if (al_is_null(ks)) {
    return inm;
  } else {
    return xav_fxret_seed_roots(al_tail(ks), al_put(inm, al_head(ks), int64_t{0}));
  }
}

/// Verify whether one MIR function entry `fe` always returns a fixnum under `fxset`: `(values ok deps)`.
// local
[[nodiscard]] std::tuple<bool, std::vector<AlVal>> xav_fxret_check_fn(auto fe, AlMap icache, XaiStrSet fxset) {
  const auto fn_name = al_str(al_nth(int64_t{0}, fe));
  const auto idx_res = al_if(al_has(icache, fn_name), [&]() { return al_get(icache, fn_name); }, [&]() { return xav_index_fn(al_nth(int64_t{4}, fe)); });
  const auto n = al_nth(int64_t{0}, idx_res);
  const auto imap = al_nth(int64_t{1}, idx_res);
  const auto bmap = al_nth(int64_t{2}, idx_res);
  const auto nb = al_nth(int64_t{3}, idx_res);
  const auto l2b = al_nth(int64_t{4}, idx_res);
  const auto llist = al_nth(int64_t{5}, idx_res);
  if ((nb <= int64_t{0}) || al_truthy(xav_str_ends_with_p(fn_name, "$f64"))) {
    return std::make_tuple(false, {});
  } else {
    const auto has_jt = (xav_list_len(fe) == int64_t{6});
    const auto jmap = [&]() -> AlVal {
      if (al_truthy(has_jt)) {
        const auto [jok, _je, jm, _cl] = xav_amir_build_jtbl_map(al_nth(int64_t{5}, fe), l2b, fn_name, AlMap{}, AlMap{});
        if (al_truthy(jok)) {
          return jm;
        } else {
          return AlMap{};
        }
      } else {
        return AlMap{};
      }
    }();
    const auto roots = al_cons(int64_t{0}, al_map_keys(xav_eq_addr_blks(imap, int64_t{0}, n, l2b, AlMap{})));
    const auto inm = xav_fxret_seed_roots(roots, al_vec_make(nb, nullptr));
    return xav_fxret_wl(
      roots,
      nb,
      bmap,
      imap,
      llist,
      l2b,
      fn_name,
      al_truthy(has_jt),
      jmap,
      fxset,
      inm,
      {},
      al_fx_add(int64_t{1000}, al_fx_mul(int64_t{64}, nb))
    );
  }
}

/// Seed the initial greatest-fixed-point candidate set with every non-$f64 user function entry in `fents`.
// local
[[nodiscard]] XaiStrSet xav_fxret_init_set(std::vector<AlVal> fents, XaiStrSet acc) {
  if (!al_is_pair(fents)) {
    return acc;
  } else if (!al_is_pair(al_head(fents))) {
    return xav_fxret_init_set(al_tail(fents), acc);
  } else {
    const auto nm = al_str(al_nth(int64_t{0}, al_head(fents)));
    return xav_fxret_init_set(
      al_tail(fents),
      al_if((al_truthy(xav_str_ends_with_p(nm, "$f64")) || al_truthy(xav_str_starts_with_p(nm, "rt_"))), [&]() { return acc; }, [&]() { return al_put(acc, nm, true); })
    );
  }
}

/// True when every callee recorded in `deps` remains in `fxset`.
// local
[[nodiscard]] bool xav_fxret_deps_ok_p(std::vector<AlVal> deps, XaiStrSet fxset) {
  if (al_list_empty(deps)) {
    return true;
  } else if (!(al_has(fxset, al_head(deps)))) {
    return false;
  } else {
    return xav_fxret_deps_ok_p(al_tail(deps), fxset);
  }
}

/// One pruning pass of `fn-fx-ret`, re-checking only functions on pass 1 or whose recorded callee deps shrank.
// local
[[nodiscard]] std::tuple<XaiStrSet, AlMap, bool> xav_fxret_pass(std::vector<AlVal> fents, AlMap icache, XaiStrSet fxset, AlMap depm, bool first_p, bool chg) {
  if (!al_is_pair(fents)) {
    return std::make_tuple(fxset, depm, chg);
  } else {
    const auto fe = al_head(fents);
    const auto nm = al_if(al_is_pair(fe), [&]() { return al_str(al_nth(int64_t{0}, fe)); }, [&]() { return ""; });
    if ((!al_is_pair(fe)) ||
      (!(al_has(fxset, nm))) ||
      ((!first_p) &&
        xav_fxret_deps_ok_p(
          al_narrow<std::vector<AlVal>>(al_map_get_or(depm, nm, nullptr)),
          fxset
        ))) {
      return xav_fxret_pass(al_tail(fents), icache, fxset, depm, first_p, chg);
    } else {
      const auto [ok, deps] = xav_fxret_check_fn(fe, icache, fxset);
      if (al_truthy(ok)) {
        return xav_fxret_pass(al_tail(fents), icache, fxset, al_put(depm, nm, deps), first_p, chg);
      } else {
        return xav_fxret_pass(
          al_tail(fents),
          icache,
          al_del(fxset, nm),
          al_del(depm, nm),
          first_p,
          true
        );
      }
    }
  }
}

/// Iterate greatest-fixed-point `fn-fx-ret` pruning to convergence (fail closed to empty map if unconverged).
// local
[[nodiscard]] XaiStrSet xav_fxret_fix(std::vector<AlVal> fents, AlMap icache, XaiStrSet fxset, AlMap depm, bool first_p, int64_t steps) {
  if (steps <= int64_t{0}) {
    return AlMap{};
  } else {
    const auto [fx1, dm1, chg] = xav_fxret_pass(fents, icache, fxset, depm, first_p, false);
    if (al_truthy(chg)) {
      return xav_fxret_fix(fents, icache, fx1, dm1, false, al_fx_sub(steps, int64_t{1}));
    } else {
      return fx1;
    }
  }
}

/// Compute the sound greatest-fixed-point map of user functions in `fents` proven to always return a tagged fixnum.
[[nodiscard]] XaiStrSet xav_amir_compute_fxret(std::vector<AlVal> fents, AlMap icache) {
  const auto s0 = xav_fxret_init_set(fents, AlMap{});
  if (al_len(s0) == int64_t{0}) {
    return s0;
  } else {
    return xav_fxret_fix(fents, icache, s0, {}, true, int64_t{32});
  }
}

