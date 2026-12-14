// [Alien pure view (cpp) | 179 fns, 0 structs | 0 effectful]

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
inline std::vector<AlVal> al_vec_make(int64_t n, AlVal v) { return std::vector<AlVal>(static_cast<std::size_t>(n > 0 ? n : 0), std::move(v)); }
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

[[nodiscard]] AlVal xav_mir_dump_strip_ev_loop(auto fents, auto acc);
[[nodiscard]] bool xav_amir_rt_tramp_code_lbl_p(auto lbl);
[[nodiscard]] bool xav_amir_user_ns_p(std::string lbl, std::string ns);
template <typename V = AlVal>
[[nodiscard]] AlVal xav_amir_check_inst_labels(std::vector<AlVal> ins, std::string fn_name, int64_t idx, std::unordered_map<std::string, V> local_lbls, XaiStrSet fn_entries, XaiStrSet code_lbls, bool strict_p, auto op, int64_t alen);
[[nodiscard]] std::vector<AlVal> xav_amir_fpx_jtbl_lbls(auto lbls, AlMap l2i, std::vector<AlVal> acc);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xav_amir_rw_masks(auto ins);
[[nodiscard]] int64_t xav_amir_nhr_pro_hdr_loop(std::vector<AlVal> insts, int64_t acc);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_amir_update_vkind_b(std::vector<AlVal> ins, auto prev_ins, int64_t prev_vk, int64_t prev_aux, int64_t prev_nfx, int64_t rsp, bool framed, bool has_pushi, int64_t nslots, int64_t amask, int64_t aux, int64_t vk, XaiRslotsMap rslots, int64_t nfx, XaiStrSet code_lbls, XaiFpMap fpm, int64_t cd);
[[nodiscard]] std::string xav_amir_cslot_write_err(std::vector<AlVal> ins, int64_t e, int64_t w, XaiFpMap fpm, bool hlbl_p);
[[nodiscard]] int64_t xav_amir_tramp_target_reg(auto lbl);
[[nodiscard]] bool xav_amir_setcc_zext_p(std::vector<AlVal> ins, auto prev_ins);
[[nodiscard]] bool xav_amir_bsx_cmove_p(std::vector<AlVal> ins, auto prev_ins);
[[nodiscard]] bool xav_amir_static_tag_p(auto prev_ins, int64_t r, auto tag, XaiStrSet code_lbls);
[[nodiscard]] std::tuple<AlVal, AlVal> xav_amir_elbl_step(std::vector<AlVal> ins, auto prev_ins, int64_t e0, int64_t rmask, int64_t wmask, XaiStrIntMap l2b, XaiStrSet code_lbls, bool nz_bsx_p);
[[nodiscard]] XaiAmirSt xav_amir_handler_dlv_cfi(XaiAmirSt hst, XaiAmirSt s, bool tail_p, bool uw_p);

/// `(arch version)` of a MIR dump root: the `-v1` roots `xa-air-mir-dump` / `xa-air-a64-mir-dump` and their versioned
/// `-v2` successors (whose entries carry a mandatory 7th evidence element), nil for any other head.
[[nodiscard]] AlVal xav_mir_dump_root_info(auto root) {
  const auto id = xav_air_id(root);
  if (al_equal(id, "xa-air-mir-dump")) {
    return al_list("x64", int64_t{1});
  } else if (al_equal(id, "xa-air-mir-dump-v2")) {
    return al_list("x64", int64_t{2});
  } else if (al_equal(id, "xa-air-a64-mir-dump")) {
    return al_list("a64", int64_t{1});
  } else if (al_equal(id, "xa-air-a64-mir-dump-v2")) {
    return al_list("a64", int64_t{2});
  } else {
    return nullptr;
  }
}

/// True for a function entry's evidence element `(ev 1 SECTION ...)` (Section 5.5 of the W13 design).
[[nodiscard]] bool xav_mir_ev_elem_p(auto x) {
  return (al_is_pair(x) &&
    (xav_list_len(x) >= int64_t{2}) &&
    al_equal(xav_air_id(al_head(x)), "ev") &&
    al_equal(al_nth(int64_t{1}, x), int64_t{1}));
}

/// MIR function entry without its evidence element: a 7-element entry ending in `(ev ...)` keeps its first six
/// elements (models that do not read the evidence see a `-v1` entry); any other entry is returned unchanged.
[[nodiscard]] AlVal xav_mir_dump_strip_ev(auto fe) {
  if (al_is_pair(fe) &&
    (xav_list_len(fe) == int64_t{7}) &&
    xav_mir_ev_elem_p(al_nth(int64_t{6}, fe))) {
    return al_list(
      al_nth(int64_t{0}, fe),
      al_nth(int64_t{1}, fe),
      al_nth(int64_t{2}, fe),
      al_nth(int64_t{3}, fe),
      al_nth(int64_t{4}, fe),
      al_nth(int64_t{5}, fe)
    );
  } else {
    return fe;
  }
}

/// Every entry of a MIR function list with its evidence element stripped (xav-mir-dump-strip-ev); a dotted or empty
/// list is returned as is so the callers' shape checks still see it.
[[nodiscard]] AlVal xav_mir_dump_strip_ev_fns(auto fents) {
  if (al_is_pair(fents) && (xav_list_len(fents) >= int64_t{0})) {
    return xav_mir_dump_strip_ev_loop(fents, nullptr);
  } else {
    return fents;
  }
}

/// Tail loop of xav-mir-dump-strip-ev-fns over a proper entry list.
// local
[[nodiscard]] AlVal xav_mir_dump_strip_ev_loop(auto fents, auto acc) {
  if (al_is_pair(fents)) {
    return xav_mir_dump_strip_ev_loop(
      al_tail(fents),
      al_cons(xav_mir_dump_strip_ev(al_head(fents)), acc)
    );
  } else {
    return al_reverse(acc);
  }
}

/// First diagnostic for an entry of a `-v2` dump (`version` 2) that lacks the evidence element, or nil; `-v1` dumps
/// carry none and always pass.
[[nodiscard]] std::optional<std::string> xav_mir_dump_ev_err(auto version, auto fents) {
  if (!(al_equal(version, int64_t{2}))) {
    return std::nullopt;
  } else if (!al_is_pair(fents)) {
    return std::nullopt;
  } else if (!(al_is_pair(al_head(fents)) &&
    (xav_list_len(al_head(fents)) == int64_t{7}) &&
    xav_mir_ev_elem_p(al_nth(int64_t{6}, al_head(fents))))) {
    return al_cat("-v2 MIR dump entry lacks its (ev 1 ...) evidence element: ", al_if((al_is_pair(al_head(fents)) && al_is_str(al_head(al_head(fents)))), [&]() { return al_head(al_head(fents)); }, [&]() { return "?"; }));
  } else {
    return xav_mir_dump_ev_err(version, al_tail(fents));
  }
}

/// `(arch version)` (xav-mir-dump-root-info) of dump form `form` when its root is a `-v1` or `-v2` root of `arch`
/// ("x64" or "a64"), else nil.
[[nodiscard]] AlVal xav_mir_dump_root_of(auto form, std::string arch) {
  const auto ri = al_if(al_is_pair(form), [&]() { return xav_mir_dump_root_info(al_head(form)); }, [&]() { return nullptr; });
  if (al_is_pair(ri) && al_equal(al_head(ri), arch)) {
    return ri;
  } else {
    return nullptr;
  }
}

/// Constrain the root to five elements, except for the x86-64 v2 linked-image extension. Readers must bind it or reject.
[[nodiscard]] bool xav_mir_dump_len_ok_p(auto ri, auto form) {
  const auto n = xav_list_len(form);
  return ((n == int64_t{5}) ||
    (al_is_pair(ri) &&
      al_equal(al_head(ri), "x64") &&
      al_equal(al_nth(int64_t{1}, ri), int64_t{2}) &&
      (n == int64_t{6})));
}

/// `-v2` evidence diagnostic (xav-mir-dump-ev-err) of a dump form whose root names `arch`, or nil.
[[nodiscard]] std::optional<std::string> xav_mir_dump_form_ev_err(auto form, std::string arch) {
  const auto ri = xav_mir_dump_root_of(form, arch);
  if (al_is_pair(ri)) {
    return xav_mir_dump_ev_err(al_nth(int64_t{1}, ri), al_nth(int64_t{4}, form));
  } else {
    return std::nullopt;
  }
}

/// True when label `lbl` lies in a namespace the runtime, its M4b trampolines or the assembler define labels in (besides
/// `rt_*`, which xav-check-inst-bounds refuses): `_start` and every `_`-prefixed name, `xa_*`, `m4b_*`, `acr_*`, the
/// trampoline dot-labels `.Lm4b_*`, `.Lrt_*` and `.Lxa_*`, the C `main` wrapper and JIT veneer labels `.Lx64_*`
/// and `.Ljit_*`, and the backend's switch-lowering labels `.Lswd_*` / `.Lswdr_*` (the ACR pass recognizes a dispatch
/// by them) and legacy case tables `.Lctbl_*` (a local code label table, xav-amir-code-ref-p). The direct ELF assembler
/// resolves every label through one table for the whole program, where a later definition overwrites an earlier one
/// (xa-lbl-put), so a dump may define none of them: its block could take over a runtime label (the entry point, an
/// internal jump of rt_unwind_return) or its own jumps could land in the runtime.
// local
[[nodiscard]] bool xav_amir_rt_reserved_lbl_p(auto lbl) {
  return (al_is_str(lbl) &&
    (al_truthy(xav_str_starts_with_p(lbl, "_")) ||
      al_truthy(xav_str_starts_with_p(lbl, "xa_")) ||
      al_truthy(xav_str_starts_with_p(lbl, "m4b_")) ||
      al_truthy(xav_str_starts_with_p(lbl, "acr_")) ||
      al_truthy(xav_str_starts_with_p(lbl, ".Lm4b_")) ||
      al_truthy(xav_str_starts_with_p(lbl, ".Lrt_")) ||
      al_truthy(xav_str_starts_with_p(lbl, ".Lxa_")) ||
      al_truthy(xav_str_starts_with_p(lbl, ".Lx64_")) ||
      al_truthy(xav_str_starts_with_p(lbl, ".Ljit_")) ||
      al_truthy(xav_str_starts_with_p(lbl, ".Lswd_")) ||
      al_truthy(xav_str_starts_with_p(lbl, ".Lswdr_")) ||
      al_truthy(xav_str_starts_with_p(lbl, ".Lctbl_"))));
}

/// True when a dump may define the string label `lbl` in .text: function entries (`xfn_*`, `xfn:*`, bare or behind an
/// XAO object prefix, xav-amir-user-ns-p) are admitted only as a function's first label (`entry-p`); later labels must
/// be jump-table arm/default labels (`xjta_*`, `xjtd_*`), local `.L*` labels outside the runtime's dot namespaces
/// (xav-amir-rt-reserved-lbl-p) without `#`, or numeric block labels. Disallowing mid-function `xfn_*` / `xfn:*`
/// definitions prevents another unit from entering mid-body via `lea-rip` + `jmp-r` past entry guards.
// local
[[nodiscard]] bool xav_amir_text_lbl_ok_p(auto lbl, bool entry_p) {
  return (al_is_str(lbl) &&
    ((entry_p &&
        (xav_amir_user_ns_p(al_narrow<std::string>(lbl), "xfn_") ||
          xav_amir_user_ns_p(al_narrow<std::string>(lbl), "xfn:"))) ||
      al_truthy(xav_str_starts_with_p(lbl, "xjta_")) ||
      al_truthy(xav_str_starts_with_p(lbl, "xjtd_")) ||
      (al_truthy(xav_str_starts_with_p(lbl, ".L")) &&
        (!(al_truthy(xav_str_contains_p(lbl, "#")))))));
}

/// True when `lbl` names an 8-byte .data slot the AIR backend loads a tagged Alien value from with `mov-rrip` (op 16):
/// the `t` symbol and empty-string singletons and the program's interned symbol, bigint and quoted-constant slots,
/// also behind an XAO object prefix (xav-rrip-nonfx-lbl-p, by exact namespace), never a code label of the dump, a C-ABI
/// or M4b trampoline entry (`alien_*`, `main`, xav-amir-rt-tramp-code-lbl-p) nor a label of a runtime-reserved
/// namespace dressed up as one (`rt_*`, `_*`, `xa_*`, `m4b_*`, `acr_*`, dot-labels).
// local
[[nodiscard]] bool xav_amir_rrip_val_lbl_p(auto lbl, XaiStrSet code_lbls) {
  return (al_is_str(lbl) &&
    al_truthy(xav_rrip_nonfx_lbl_p(lbl)) &&
    (!((!al_is_null(code_lbls)) && al_has(code_lbls, lbl))) &&
    (al_equal(lbl, "rt_val_t") ||
      al_equal(lbl, "rt_val_empty_str") ||
      (!(al_truthy(xav_str_starts_with_p(lbl, "rt_")) ||
        xav_amir_rt_reserved_lbl_p(lbl) ||
        xav_amir_rt_tramp_code_lbl_p(lbl) ||
        al_truthy(xav_str_starts_with_p(lbl, "."))))));
}

/// True when `lbl` names a raw data word user MIR may read rip-relative (op 16, value kind raw): the CPU feature flags
/// the backend tests before AVX2/FMA and FSGSBASE paths, and the profiling counters `xpc_<fid>_c` / `xpc_<fid>_t`, which
/// are also the only labels mov-ripr (op 17) may write.
// local
[[nodiscard]] bool xav_amir_rrip_raw_lbl_p(auto lbl, XaiStrSet code_lbls) {
  return (al_is_str(lbl) &&
    (!((!al_is_null(code_lbls)) && al_has(code_lbls, lbl))) &&
    (al_equal(lbl, "rt_has_avx2_fma") ||
      al_equal(lbl, "rt_has_f16c") ||
      al_equal(lbl, "rt_has_sse41") ||
      al_equal(lbl, "rt_has_avx512vl_dq") ||
      al_equal(lbl, "rt_has_fsgsbase") ||
      al_equal(lbl, "rt_hash_seed") ||
      al_truthy(xav_str_starts_with_p(lbl, "xpc_"))));
}

/// True when label `lbl` names code of the M4b trampolines entered only by the runtime itself (`_start`, the `m4b_*`
/// helpers, `xa_init_program` and the static-quote fixups `xa_qs_*`) or a C-ABI entry the backend wraps around the
/// program (`main` and the `--lib` exports `alien_*`), whose address unprivileged MIR may not take.
// local
[[nodiscard]] bool xav_amir_rt_tramp_code_lbl_p(auto lbl) {
  return (al_is_str(lbl) &&
    (al_truthy(xav_str_starts_with_p(lbl, "_")) ||
      al_truthy(xav_str_starts_with_p(lbl, "m4b_")) ||
      al_equal(lbl, "xa_init_program") ||
      al_truthy(xav_str_starts_with_p(lbl, "xa_qs_")) ||
      al_equal(lbl, "main") ||
      al_truthy(xav_str_starts_with_p(lbl, "alien_"))));
}

/// Internal runtime unwind, barrier, catch-hook, thread-start, context-switch and return-guard labels unprivileged MIR
/// may never branch to, call, or address: each runs on a frame, register or thread layout only the runtime sets up
/// (rt_try_catch / rt_sb_catch and the actor catch hooks rt_w2p_actor_catch / rt_acr_actor_catch reload the xa-try,
/// sandbox or actor unwind state; rt_m4b_ur_arena_r15 is rt_unwind_return's arena step on the record in r9; the thread,
/// worker and pool-job entries (`rt_*_entry`, `rt_*_main`, `rt_*_job`), the OS-thread and GC loops (`rt_*_loop`:
/// rt_acr_node_conn_loop, rt_w2p_tcp_accept_loop, rt_w1s_gc_scan_minor_loop, ...) and the ACR worker routines
/// (`rt_*_worker`: rt_acr_par_fut_worker, rt_acr_dio_spawn_worker, rt_acr_signal_worker, ...) expect a fresh stack,
/// start descriptor or worker record; the ACR green-thread switch `rt_acr_ctx_*` and every `rt_lib_*` routine of the
/// `--lib` C ABI (rt_lib_enter, rt_lib_run_init_on_tc, ...) load rsp/rbp/rip from memory, write the GS base or call a
/// code pointer they are handed; the ACR thread-context and descriptor lifecycle wipes, frees, parks or finishes the
/// context it is handed (rt_acr_clear_tc and rt_acr_clear_desc `rep stosq` at rdi, rt_acr_scrub_tc /
/// rt_acr_scrub_qwords, every `rt_acr_tc_*` and `rt_acr_desc_*` routine, rt_acr_init_tc, the parks `rt_acr_park_*`
/// and rt_acr_reactor_wait_park, rt_acr_actor_finish, rt_acr_finish_handoff, and the raw remap wrappers
/// rt_acr_sys_mremap / rt_acr_madvise); the Tier-1 JIT installers (every `rt_w2s_jit_*` routine, such as
/// rt_w2s_jit_cli_exec and rt_w2s_jit_cli_cleanup, rt_w2s_install_jit, rt_w2s_unpack_chunks and
/// rt_w2s_cleanup_jit_chain) write and map code; rt_init_main_tc / rt_init_main_stk / rt_pal_init_fsgsbase set up the
/// thread context), and every runtime-internal sublabel (an `rt_*` label with a dot, such as
/// `rt_acr_ctx_switch.gs_done`). Audited by name against src/xa_acr*.aln and src/xa_air_rt*.aln.
// local
[[nodiscard]] bool xav_amir_internal_unwind_p(auto lbl) {
  if (!(al_is_str(lbl) && (al_len(lbl) >= int64_t{6}) && al_string_eq_at(lbl, int64_t{0}, "rt_"))) {
    return false;
  } else {
    return (al_truthy([&]() -> AlVal {
        const auto xar_case_k = al_at_c<3>(lbl);
        if (al_is_int(xar_case_k)) {
          switch (al_int(xar_case_k)) {
            case int64_t{97}:
            {
              return (al_string_eq_at(lbl, int64_t{0}, "rt_acr_ctx_") ||
                al_string_eq_at(lbl, int64_t{0}, "rt_acr_tc_") ||
                al_string_eq_at(lbl, int64_t{0}, "rt_acr_desc_") ||
                al_string_eq_at(lbl, int64_t{0}, "rt_acr_scrub_") ||
                al_string_eq_at(lbl, int64_t{0}, "rt_acr_park_") ||
                al_equal(lbl, "rt_acr_actor_catch") ||
                al_equal(lbl, "rt_acr_clear_tc") ||
                al_equal(lbl, "rt_acr_clear_desc") ||
                al_equal(lbl, "rt_acr_init_tc") ||
                al_equal(lbl, "rt_acr_reactor_wait_park") ||
                al_equal(lbl, "rt_acr_actor_finish") ||
                al_equal(lbl, "rt_acr_finish_handoff") ||
                al_equal(lbl, "rt_acr_sys_mremap") ||
                al_equal(lbl, "rt_acr_madvise"));
            }
            case int64_t{99}:
            {
              return al_equal(lbl, "rt_catch_barrier");
            }
            case int64_t{105}:
            {
              return (al_equal(lbl, "rt_init_main_tc") || al_equal(lbl, "rt_init_main_stk"));
            }
            case int64_t{108}:
            {
              return al_string_eq_at(lbl, int64_t{0}, "rt_lib_");
            }
            case int64_t{109}:
            {
              return al_equal(lbl, "rt_m4b_ur_arena_r15");
            }
            case int64_t{112}:
            {
              return (al_equal(lbl, "rt_pal_pthread_trampoline") ||
                al_equal(lbl, "rt_pal_pthread_trampoline_prep") ||
                al_equal(lbl, "rt_pal_pthread_trampoline_fini") ||
                al_equal(lbl, "rt_pal_init_fsgsbase"));
            }
            case int64_t{115}:
            {
              return (al_equal(lbl, "rt_sb_longjmp") || al_equal(lbl, "rt_sb_catch"));
            }
            case int64_t{116}:
            {
              return (al_equal(lbl, "rt_try_catch") ||
                al_equal(lbl, "rt_tail_guard_ret") ||
                al_equal(lbl, "rt_thr_pthread_start"));
            }
            case int64_t{119}:
            {
              return (al_string_eq_at(lbl, int64_t{0}, "rt_w2s_jit_") ||
                al_equal(lbl, "rt_w2p_actor_catch") ||
                al_equal(lbl, "rt_w2s_install_jit") ||
                al_equal(lbl, "rt_w2s_unpack_chunks") ||
                al_equal(lbl, "rt_w2s_cleanup_jit_chain"));
            }
            default: break;
          }
        }
        return nullptr;
      }()) ||
      al_truthy(xav_str_contains_p(lbl, ".")) ||
      al_truthy(xav_str_ends_with_p(lbl, "_entry")) ||
      al_truthy(xav_str_ends_with_p(lbl, "_main")) ||
      al_truthy(xav_str_ends_with_p(lbl, "_job")) ||
      al_truthy(xav_str_ends_with_p(lbl, "_loop")) ||
      al_truthy(xav_str_ends_with_p(lbl, "_worker")));
  }
}

/// Labels whose address unprivileged MIR may never materialize via `lea-rip` (op 15) or a quad-label data word (op 47):
/// non-returning trap/unwind trampolines (including `rt_unwind_return`, `rt_bad_ret`, `rt_b_error`, `rt_err_*`,
/// `rt_sb_do_longjmp`), internal unwind/barrier/catch-hook/thread-start/return-guard labels, the trampolines that
/// transfer to a code address passed in a register (xav-amir-tramp-target-reg, so no indirect call bypasses that
/// register's check), M4b trampoline code only the runtime enters (xav-amir-rt-tramp-code-lbl-p), and non-local
/// dot-labels (e.g. `.Lm4b_ur_noar` inside `rt_unwind_return`).
// local
template <typename V = AlVal>
[[nodiscard]] bool xav_amir_forbid_lrip_p(auto lbl, std::unordered_map<std::string, V> local_lbls) {
  if (al_truthy(xav_trap_label_p(lbl))) {
    return true;
  } else if (xav_amir_internal_unwind_p(lbl)) {
    return true;
  } else if (!al_is_str(lbl)) {
    return false;
  } else if (al_equal(lbl, "rt_tail_guard") ||
    al_equal(lbl, "rt_tail_guard_chk") ||
    al_equal(lbl, "rt_x64_wr_slow")) {
    return true;
  } else if (xav_amir_rt_tramp_code_lbl_p(lbl)) {
    return true;
  } else if (xav_amir_tramp_target_reg(lbl) >= int64_t{0}) {
    return true;
  } else if (al_truthy(xav_str_starts_with_p(lbl, ".")) && (!(al_has(local_lbls, xav_lbl_key(lbl))))) {
    return true;
  } else {
    return false;
  }
}

/// True when `lbl` is a code label some function of the dump defines in its instruction stream (code-lbls) that is
/// neither a function entry nor defined in the current function (local-lbls): the inside of another function, which
/// no rip-relative reference may name (its blocks are verified only in that function's own states).
// local
template <typename V = AlVal>
[[nodiscard]] bool xav_amir_foreign_code_lbl_p(auto lbl, std::unordered_map<std::string, V> local_lbls, XaiStrSet fn_entries, XaiStrSet code_lbls) {
  return ((al_is_str(lbl) || al_is_int(lbl)) &&
    al_truthy([&]() -> AlVal {
      const auto k = xav_lbl_key(lbl);
      return (al_has(code_lbls, k) && (!(al_has(fn_entries, k))) && (!(al_has(local_lbls, k))));
    }()));
}

/// True when byte `c` is an ASCII letter or digit, the bytes of an XAO object prefix (xav-amir-objpfx-len).
// local
[[nodiscard]] bool xav_amir_alnum_byte_p(int64_t c) {
  return (((c >= int64_t{48}) && (c <= int64_t{57})) ||
    ((c >= int64_t{65}) && (c <= int64_t{90})) ||
    ((c >= int64_t{97}) && (c <= int64_t{122})));
}

/// Index of the first byte of `s` at or after `i` (below `n`) that is no ASCII letter or digit, or `n`.
// local
[[nodiscard]] int64_t xav_amir_alnum_end(std::string s, int64_t i, int64_t n) {
  if ((i < n) && xav_amir_alnum_byte_p(al_at(s, i))) {
    return xav_amir_alnum_end(s, al_fx_add(i, int64_t{1}), n);
  } else {
    return i;
  }
}

/// Index of the first byte of `s` at or after `i` (below `n`) that is no ASCII digit, or `n`.
// local
[[nodiscard]] int64_t xav_amir_digit_end(std::string s, int64_t i, int64_t n) {
  if ((i < n) && (al_at(s, i) >= int64_t{48}) && (al_at(s, i) <= int64_t{57})) {
    return xav_amir_digit_end(s, al_fx_add(i, int64_t{1}), n);
  } else {
    return i;
  }
}

/// Index past the `_`-ended all-digit groups of `s` from `i` (below `n`): the `<idx>_` suffix the linker appends to an
/// object prefix whose hash another unit already took (`o<hash>_<idx>_`).
// local
[[nodiscard]] int64_t xav_amir_digit_groups_end(std::string s, int64_t i, int64_t n) {
  const auto e = xav_amir_digit_end(s, i, n);
  if ((e > i) && (e < n) && (al_at(s, e) == int64_t{95})) {
    return xav_amir_digit_groups_end(s, al_fx_add(e, int64_t{1}), n);
  } else {
    return i;
  }
}

/// Length of the XAO object prefix label `lbl` starts with, or 0 when it has none: xa-obj-sym, xa-fn-lbl-of and
/// xa-clo-lbl-of spell a unit's labels `<prefix><ns><rest>` with an object prefix of letters and digits ended by `_`,
/// behind at most one leading `_` and followed by any `_`-ended all-digit groups (`std_`, `o<hash>_`, `o<hash>_2_`,
/// `_rt_`). A prefix never holds the `:` that ends a function namespace (`xfn:<name>`, `xclo:<name>`), never starts
/// with `x` (a namespace of its own: `xfn_<id>`, `xclo_lam_*`) and is never the C export namespace `alien_`, whose rest
/// is a user function name.
// local
[[nodiscard]] int64_t xav_amir_objpfx_len(std::string lbl) {
  const auto n = al_len(lbl);
  const auto s = (((n > int64_t{0}) && (al_at_c<0>(lbl) == int64_t{95})) ? int64_t{1} : int64_t{0});
  const auto e = xav_amir_alnum_end(lbl, s, n);
  if ((e > s) &&
    (e < n) &&
    (al_at(lbl, e) == int64_t{95}) &&
    (!(al_at(lbl, s) == int64_t{120})) &&
    (!((al_fx_sub(e, s) == int64_t{5}) && al_string_eq_at(lbl, s, "alien")))) {
    return xav_amir_digit_groups_end(lbl, al_fx_add(e, int64_t{1}), n);
  } else {
    return int64_t{0};
  }
}

/// True when label `lbl` lies in the user namespace `ns` (`xstr_`, `xfn_`, `xfn:`, ...): `ns` starts the label, bare or
/// right behind its XAO object prefix (xav-amir-objpfx-len). A namespace spelled anywhere else, inside a user function
/// name (`xclo:foo_xfn_1`, `xfn:foo_xsym_1`, `alien_xq_1`) or after another namespace (`xfn_foo_xbig_1`), never counts,
/// so a label lies in one namespace at most.
// local
[[nodiscard]] bool xav_amir_user_ns_p(std::string lbl, std::string ns) {
  return al_string_eq_at(lbl, xav_amir_objpfx_len(lbl), ns);
}

/// True when label `lbl` names a static data object the AIR backend materializes with lea-rip only to tag it at once: a
/// string or byte vector `xstr_*` / `xbx_*` (the raw `xbx_dr_*` bytes included, which are never tagged), a closure
/// `xclo_*` / `xclo:*` (by exact namespace, xav-amir-user-ns-p, so the closure `xclo:foo_xfn_1` of a function named
/// `foo_xfn_1` is one) or a static builtin closure `rt_clo_*` (but the code routines rt_clo_name and
/// rt_clo_name_in_table), never a code label of the dump, a function entry name or another runtime-reserved label. Its
/// raw address counts as a local code label (fpm key 36, xav-amir-llbl-step) until its static-object tag
/// (xav-static-data-tag-p) makes it a value, so no call, jump, trampoline, store, delivery or catch handler takes it
/// as code and every word read through it is marked too (data bytes are never code).
// local
[[nodiscard]] bool xav_amir_static_obj_lbl_p(auto lbl, XaiStrSet code_lbls) {
  return (al_is_str(lbl) &&
    (!((!al_is_null(code_lbls)) && al_has(code_lbls, xav_lbl_key(lbl)))) &&
    (!(xav_amir_user_ns_p(al_narrow<std::string>(lbl), "xfn_"))) &&
    (!(xav_amir_user_ns_p(al_narrow<std::string>(lbl), "xfn:"))) &&
    ((al_truthy(xav_str_starts_with_p(lbl, "rt_clo_")) &&
        (!(al_equal(lbl, "rt_clo_name"))) &&
        (!(al_equal(lbl, "rt_clo_name_in_table")))) ||
      ((!(al_truthy(xav_str_starts_with_p(lbl, "rt_")))) &&
        (!(al_truthy(xav_str_starts_with_p(lbl, ".")))) &&
        (!xav_amir_rt_reserved_lbl_p(lbl)) &&
        (xav_amir_user_ns_p(al_narrow<std::string>(lbl), "xstr_") ||
          xav_amir_user_ns_p(al_narrow<std::string>(lbl), "xbx_") ||
          xav_amir_user_ns_p(al_narrow<std::string>(lbl), "xclo_") ||
          xav_amir_user_ns_p(al_narrow<std::string>(lbl), "xclo:")))));
}

/// True when lea-rip (op 15) may materialize label `lbl`, the classes AIR MIR takes the address of: a label of the
/// current function (local-lbls: a catch handler, jump-table arm or the own entry), a function entry of the dump or, by
/// name, an externally callable entry of another unit (xav-env-ext-call-p: `xfn:*`, `<pfx>xfn:*`, non-lambda
/// `<pfx>xfn_*`; never bare `xfn_*` or any `xfn_lam_*`), a jump table (`xjtbl_*`), a static data object
/// (xav-amir-static-obj-lbl-p) and the two dispatchers a ret-guarded `tailcall.rt` hands rt_tail_guard in r11
/// (rt_b_apply, rt_b_funcall). Never any other runtime routine or data word (`rt_sa_main_tc`, `rt_val_t`,
/// `rt_has_fsgsbase`, `rt_b_cons`, ...), a value slot or counter (`xsym_*`, `xq_*`, `xpc_*`), a runtime-reserved
/// namespace (`acr_*`, `xa_*`, `m4b_*`, `_*`, dot-labels) or a numeric label the current function does not define.
// local
template <typename V = AlVal>
[[nodiscard]] bool xav_amir_lrip_lbl_ok_p(auto lbl, std::unordered_map<std::string, V> local_lbls, XaiStrSet fn_entries, XaiStrSet code_lbls) {
  if (!(al_is_str(lbl) || al_is_int(lbl))) {
    return false;
  } else if (al_has(local_lbls, xav_lbl_key(lbl))) {
    return true;
  } else if (al_has(fn_entries, xav_lbl_key(lbl))) {
    return true;
  } else if (al_is_int(lbl)) {
    return false;
  } else if (al_equal(lbl, "rt_b_apply") || al_equal(lbl, "rt_b_funcall")) {
    return true;
  } else if (xav_amir_static_obj_lbl_p(lbl, code_lbls)) {
    return true;
  } else if (al_truthy(xav_str_starts_with_p(lbl, "rt_")) ||
    al_truthy(xav_str_starts_with_p(lbl, ".")) ||
    xav_amir_rt_reserved_lbl_p(lbl)) {
    return false;
  } else {
    return (al_truthy(xav_env_ext_call_p(lbl)) ||
      xav_amir_user_ns_p(al_narrow<std::string>(lbl), "xjtbl_"));
  }
}

/// O(1) byte-dispatched membership test for the `rt_p*` runtime data globals (split out to stay compact).
// local
[[nodiscard]] bool xav_amir_rt_data_global_p_p(std::string lbl) {
  return (al_equal(lbl, "rt_perm_lock") ||
    al_equal(lbl, "rt_perm_ptr") ||
    al_equal(lbl, "rt_perm_end") ||
    al_equal(lbl, "rt_perm_chunk_head") ||
    al_equal(lbl, "rt_pool_lock") ||
    al_equal(lbl, "rt_pool_inited") ||
    al_equal(lbl, "rt_pool_nworkers") ||
    al_equal(lbl, "rt_pool_wake_seq") ||
    al_equal(lbl, "rt_pool_stop") ||
    al_equal(lbl, "rt_pool_l0_lock") ||
    al_equal(lbl, "rt_pool_l0_job") ||
    al_equal(lbl, "rt_pool_l0_gen") ||
    al_equal(lbl, "rt_pool_l0_done") ||
    al_equal(lbl, "rt_pool_l0_scratch") ||
    al_equal(lbl, "rt_pool_l0_inline_job") ||
    al_equal(lbl, "rt_pool_l1_lock") ||
    al_equal(lbl, "rt_pool_l1_job") ||
    al_equal(lbl, "rt_pool_l1_done") ||
    al_equal(lbl, "rt_pool_l1_helpers") ||
    al_equal(lbl, "rt_pool_l1_inline_job") ||
    al_equal(lbl, "rt_pool_fut_lock") ||
    al_equal(lbl, "rt_pool_fut_ring") ||
    al_equal(lbl, "rt_pool_fut_head") ||
    al_equal(lbl, "rt_pool_fut_tail") ||
    al_equal(lbl, "rt_peer_lock") ||
    al_equal(lbl, "rt_peer_buckets") ||
    al_equal(lbl, "rt_proc_lock") ||
    al_equal(lbl, "rt_proc_generation") ||
    al_equal(lbl, "rt_proc_tab") ||
    al_equal(lbl, "rt_pal_futex_table"));
}

/// O(1) byte-dispatched membership test for runtime .data/.bss globals outside the prefix families of xav-amir-rt-data-lbl-p.
// local
[[nodiscard]] bool xav_amir_rt_data_global_p(std::string lbl, int64_t c3) {
  const auto xar_case_k = c3;
  switch (al_int(xar_case_k)) {
    case int64_t{97}:
    {
      return (al_equal(lbl, "rt_arena_stack") ||
        al_equal(lbl, "rt_actor_lock") ||
        al_equal(lbl, "rt_actor_buckets"));
    }
    case int64_t{99}:
    {
      return (al_equal(lbl, "rt_cli_call_args") ||
        al_equal(lbl, "rt_cli_argc") ||
        al_equal(lbl, "rt_cli_argv") ||
        al_equal(lbl, "rt_cli_envp") ||
        al_equal(lbl, "rt_const_roots_head") ||
        al_equal(lbl, "rt_const_frozen") ||
        al_equal(lbl, "rt_cpend_next") ||
        al_equal(lbl, "rt_conn_pend"));
    }
    case int64_t{100}:
    {
      return (al_equal(lbl, "rt_dyn_roots_head") ||
        al_equal(lbl, "rt_dead_thr_lock") ||
        al_equal(lbl, "rt_dead_thr_head"));
    }
    case int64_t{104}:
    {
      return (al_equal(lbl, "rt_hash_seed") ||
        al_equal(lbl, "rt_hs_next") ||
        al_equal(lbl, "rt_hs_slots"));
    }
    case int64_t{106}:
    {
      return al_equal(lbl, "rt_jit_symtab");
    }
    case int64_t{108}:
    {
      return (al_equal(lbl, "rt_listen_fd") || al_equal(lbl, "rt_listen_port"));
    }
    case int64_t{109}:
    {
      return (al_equal(lbl, "rt_mut_roots_head") ||
        al_equal(lbl, "rt_main_stk_limit") ||
        al_equal(lbl, "rt_multicore_active") ||
        al_equal(lbl, "rt_mon_fl_lock") ||
        al_equal(lbl, "rt_mon_freelist") ||
        al_equal(lbl, "rt_msg_slab_lock") ||
        al_equal(lbl, "rt_msg_slab_head") ||
        al_equal(lbl, "rt_msg_slab_cnt") ||
        al_equal(lbl, "rt_mmap_tab") ||
        al_equal(lbl, "rt_media_hw_flags"));
    }
    case int64_t{110}:
    {
      return (al_equal(lbl, "rt_node_id") ||
        al_equal(lbl, "rt_next_local_id") ||
        al_equal(lbl, "rt_nur_rsv_base") ||
        al_equal(lbl, "rt_nur_rsv_end"));
    }
    case int64_t{112}:
    {
      return xav_amir_rt_data_global_p_p(lbl);
    }
    case int64_t{114}:
    {
      return (al_equal(lbl, "rt_rem_head") ||
        al_equal(lbl, "rt_remote_pend") ||
        al_equal(lbl, "rt_rl_stdin_poison"));
    }
    case int64_t{115}:
    {
      return (al_equal(lbl, "rt_static_roots_start") ||
        al_equal(lbl, "rt_static_roots_end") ||
        al_equal(lbl, "rt_str_empty") ||
        al_equal(lbl, "rt_sym_lock") ||
        al_equal(lbl, "rt_sym_buckets") ||
        al_equal(lbl, "rt_semi_size") ||
        al_equal(lbl, "rt_shm_generation") ||
        al_equal(lbl, "rt_shm_tab"));
    }
    case int64_t{116}:
    {
      return al_equal(lbl, "rt_tcp_conn_cnt");
    }
    case int64_t{117}:
    {
      return (al_equal(lbl, "rt_user_cli_list") ||
        al_equal(lbl, "rt_ux_fd_lock") ||
        al_equal(lbl, "rt_ux_fd_generation") ||
        al_equal(lbl, "rt_unix_fd_tab") ||
        al_equal(lbl, "rt_uring_tab"));
    }
    case int64_t{119}:
    {
      return al_equal(lbl, "rt_weak_swept");
    }
    case int64_t{120}:
    {
      return (al_equal(lbl, "rt_xf_blk_lock") ||
        al_equal(lbl, "rt_xf_blk_head") ||
        al_equal(lbl, "rt_xf_blk_cnt"));
    }
    default: {
      return false;
    }
  }
}

/// True when label `lbl` names a runtime data word or static object rather than code, which no direct call or jump may
/// target (its bytes are no instructions): the data tables `rt_d_*` (every `'data` declaration of the AIR runtime), the
/// feature flags `rt_has_*`, the main thread-context saves `rt_sa_*`, the option words `rt_opt_*`, the static builtin
/// closures `rt_clo_*` (but the code routines rt_clo_name and rt_clo_name_in_table) and `rt_acr_clo_*`, the value
/// slots rt_val_t and rt_val_empty_str, and the runtime data globals. Audited by name against src/xa_air_rt*.aln,
/// src/xa_acr_runtime.aln and src/xa_comp_mod*.aln.
// local
[[nodiscard]] bool xav_amir_rt_data_lbl_p(auto lbl) {
  if (!(al_is_str(lbl) && (al_len(lbl) >= int64_t{5}) && al_string_eq_at(lbl, int64_t{0}, "rt_"))) {
    return false;
  } else {
    const auto c3 = al_at_c<3>(lbl);
    return (al_truthy([&]() -> AlVal {
        const auto xar_case_k = c3;
        if (al_is_int(xar_case_k)) {
          switch (al_int(xar_case_k)) {
            case int64_t{97}:
            {
              return al_string_eq_at(lbl, int64_t{0}, "rt_acr_clo_");
            }
            case int64_t{99}:
            {
              return (al_string_eq_at(lbl, int64_t{0}, "rt_clo_") &&
                (!(al_equal(lbl, "rt_clo_name"))) &&
                (!(al_equal(lbl, "rt_clo_name_in_table"))));
            }
            case int64_t{100}:
            {
              return al_string_eq_at(lbl, int64_t{0}, "rt_d_");
            }
            case int64_t{104}:
            {
              return al_string_eq_at(lbl, int64_t{0}, "rt_has_");
            }
            case int64_t{111}:
            {
              return al_string_eq_at(lbl, int64_t{0}, "rt_opt_");
            }
            case int64_t{115}:
            {
              return al_string_eq_at(lbl, int64_t{0}, "rt_sa_");
            }
            case int64_t{118}:
            {
              return (al_equal(lbl, "rt_val_t") || al_equal(lbl, "rt_val_empty_str"));
            }
            default: break;
          }
        }
        return nullptr;
      }()) ||
      xav_amir_rt_data_global_p(al_narrow<std::string>(lbl), c3));
  }
}

/// Scan one MIR instruction list `insts` for D4a privileged ISA opcodes (`227..234`, `237`) with zero helper calls.
// local
[[nodiscard]] std::optional<std::string> xav_amir_unpriv_d4a_insts(auto insts, std::string fn_name, int64_t idx) {
  if (al_is_null(insts)) {
    return std::nullopt;
  } else {
    const auto ins = al_head(insts);
    if (al_is_pair(ins) &&
      al_truthy([&]() -> AlVal {
        const auto op = al_head(ins);
        return al_and(
          fixnump(op),
          [&]() -> AlVal {
            return ((op >= int64_t{227}) && ((op <= int64_t{234}) || (op == int64_t{237})));
          }
        );
      }())) {
      return al_cat(fn_name, "@", al_str(idx), ": forbidden privileged ISA op in unprivileged AIR-bound MIR: ", al_str(al_head(ins)));
    } else {
      return xav_amir_unpriv_d4a_insts(al_tail(insts), fn_name, al_fx_add(idx, int64_t{1}));
    }
  }
}

/// Reject any D4a privileged ISA opcode (`227..234`, `237`) across all MIR entries of an unprivileged AIR-bound dump.
[[nodiscard]] std::optional<std::string> xav_amir_check_unpriv_d4a_fns(auto mir_fns) {
  if (al_is_null(mir_fns)) {
    return std::nullopt;
  } else {
    const auto fe = al_head(mir_fns);
    const auto t4 = [&]() -> AlVal {
      if (al_is_pair(fe) &&
        al_is_pair(al_tail(fe)) &&
        al_is_pair(al_tail(al_tail(fe))) &&
        al_is_pair(al_tail(al_tail(al_tail(fe))))) {
        return al_tail(al_tail(al_tail(al_tail(fe))));
      } else {
        return nullptr;
      }
    }();
    const auto e = al_if((al_is_pair(t4) && al_is_pair(al_head(t4))), [&]() { return xav_amir_unpriv_d4a_insts(al_head(t4), al_str(al_head(fe)), int64_t{0}); }, [&]() { return nullptr; });
    if (!al_is_null(e)) {
      return e;
    } else {
      return xav_amir_check_unpriv_d4a_fns(al_tail(mir_fns));
    }
  }
}

/// True when x86-64 bounds-option value `bopts` enables linked-image CPU-feature FMA/F16C opcodes (`t` or odd bitmask).
// local
[[nodiscard]] bool xav_bopts_fpx_p(auto bopts) {
  return (al_eq(bopts, true) ||
    (al_truthy(fixnump(bopts)) && (!((bopts & int64_t{1}) == int64_t{0}))));
}

/// True when x86-64 bounds-option value `bopts` enables the narrow Typed Alien-S `l.isa` matrix under `--strict-unpriv`.
// local
[[nodiscard]] bool xav_bopts_priv_p(auto bopts) {
  return (al_truthy(fixnump(bopts)) && (!((bopts & int64_t{2}) == int64_t{0})));
}

/// Validate D4a privileged & entropy x86-64 MIR opcodes `227..237` (rejecting privileged ops under `--strict-unpriv`
/// unless `--allow-priv-isa` is also active).
// local
[[nodiscard]] std::optional<std::string> xav_amir_check_d4a_isa(auto ins, std::string fn_name, int64_t idx, bool strict_p, bool allow_priv, int64_t op, int64_t alen) {
  if ((op == int64_t{235}) || (op == int64_t{236})) {
    if ((alen == int64_t{2}) && al_truthy(xav_reg_ok_p(xav_i1(ins)))) {
      return std::nullopt;
    } else {
      return al_cat(fn_name, "@", al_str(idx), ": invalid rdrand/rdseed operand in op ", al_str(op));
    }
  } else if (strict_p && (!allow_priv)) {
    return al_cat(fn_name, "@", al_str(idx), ": forbidden privileged ISA op under --strict-unpriv: ", al_str(op));
  } else if (!(alen == int64_t{1})) {
    return al_cat(fn_name, "@", al_str(idx), ": unexpected operands on 0-arg op ", al_str(op));
  } else {
    return std::nullopt;
  }
}

/// Validate 128-bit lane-selector AVX2 opcodes `257`/`258` and AVX `vcmppd` (`270`, 5-bit predicate `0..31`).
// local
[[nodiscard]] std::optional<std::string> xav_amir_check_avx2_lane(auto ins, std::string fn_name, int64_t idx, int64_t op, int64_t alen) {
  if (op == int64_t{257}) {
    if ((alen == int64_t{5}) &&
      al_truthy(xav_reg_ok_p(xav_i1(ins))) &&
      al_truthy(xav_reg_ok_p(xav_i2(ins))) &&
      al_truthy(xav_reg_ok_p(xav_i3(ins))) &&
      al_truthy(fixnump(xav_i4(ins))) &&
      ((xav_i4(ins) == int64_t{0}) || (xav_i4(ins) == int64_t{1}))) {
      return std::nullopt;
    } else {
      return al_cat(fn_name, "@", al_str(idx), ": invalid vinserti128 operand in op 257");
    }
  } else if (op == int64_t{270}) {
    if ((alen == int64_t{5}) &&
      al_truthy(xav_reg_ok_p(xav_i1(ins))) &&
      al_truthy(xav_reg_ok_p(xav_i2(ins))) &&
      al_truthy(xav_reg_ok_p(xav_i3(ins))) &&
      al_truthy(fixnump(xav_i4(ins))) &&
      (xav_i4(ins) >= int64_t{0}) &&
      (xav_i4(ins) <= int64_t{31})) {
      return std::nullopt;
    } else {
      return al_cat(fn_name, "@", al_str(idx), ": invalid vcmppd operand in op 270");
    }
  } else if ((alen == int64_t{4}) &&
    al_truthy(xav_reg_ok_p(xav_i1(ins))) &&
    al_truthy(xav_reg_ok_p(xav_i2(ins))) &&
    al_truthy(fixnump(xav_i3(ins))) &&
    ((xav_i3(ins) == int64_t{0}) || (xav_i3(ins) == int64_t{1}))) {
    return std::nullopt;
  } else {
    return al_cat(fn_name, "@", al_str(idx), ": invalid vextracti128 operand in op 258");
  }
}

/// Check structure and operand bounds for AIR-emitted x86-64 MIR via O(1) `case op` dispatch.
/// Handles extended opcodes (AIR SIMD 164..176, FSGSBASE 177..178, paddb 179, movdqu-xrip 180, pcmpgtb 181, ror r64 183,
/// minsd/maxsd 184..185, I/O fences 186, scale-1 SIB qword load/store 187/188, tzcnt 189, SIB qword read-modify-write 190, align32 191,
/// SSE SIB movsd/movss 196/197, SIB vector moves 210/211, AVX2 int 249..260; rejects Win64
/// probe 182); label ops route to `xav-amir-check-inst-labels`.
template <typename V = AlVal>
[[nodiscard]] AlVal xav_amir_check_inst_bounds(auto ins, std::string fn_name, int64_t idx, std::unordered_map<std::string, V> local_lbls, XaiStrSet fn_entries, XaiStrSet code_lbls, bool strict_p, auto bopts) {
  if (!al_is_pair(ins)) {
    return al_cat(fn_name, "@", al_str(idx), ": MIR instruction is not a list");
  } else {
    const auto op = al_head(ins);
    const auto alen = xav_list_len(ins);
    if ((!al_is_int(op)) ||
      (op < int64_t{0}) ||
      (op > int64_t{272}) ||
      (op == int64_t{146}) ||
      (op == int64_t{147}) ||
      (op == int64_t{149}) ||
      (op == int64_t{182})) {
      return al_cat(fn_name, "@", al_str(idx), ": MIR opcode out of range 0..272: ", al_str(op));
    } else {
      const auto xar_case_k = op;
      if (al_is_int(xar_case_k)) {
        switch (al_int(xar_case_k)) {
          case int64_t{0}:
          case int64_t{5}:
          case int64_t{6}:
          case int64_t{7}:
          case int64_t{8}:
          case int64_t{9}:
          case int64_t{15}:
          case int64_t{16}:
          case int64_t{17}:
          case int64_t{47}:
          case int64_t{180}:
          {
            return xav_amir_check_inst_labels(
              al_narrow<std::vector<AlVal>>(ins),
              fn_name,
              idx,
              local_lbls,
              fn_entries,
              code_lbls,
              strict_p,
              op,
              alen
            );
          }
          case int64_t{177}:
          case int64_t{178}:
          {
            if (!((alen == int64_t{2}) && al_truthy(xav_reg_ok_p(xav_i1(ins))))) {
              return al_cat(fn_name, "@", al_str(idx), ": invalid FSGSBASE reg operand in op ", al_str(op));
            } else if (op == int64_t{177}) {
              return al_cat(fn_name, "@", al_str(idx), ": forbidden rdgsbase: the GS base is the thread-context pointer");
            } else {
              return al_cat(fn_name, "@", al_str(idx), ": forbidden wrgsbase: the GS base is the thread-context pointer");
            }
          }
          case int64_t{164}:
          case int64_t{165}:
          case int64_t{166}:
          case int64_t{167}:
          case int64_t{168}:
          case int64_t{169}:
          case int64_t{170}:
          case int64_t{173}:
          case int64_t{214}:
          case int64_t{256}:
          case int64_t{259}:
          case int64_t{260}:
          case int64_t{271}:
          case int64_t{272}:
          {
            if ((alen == int64_t{3}) &&
              al_truthy(xav_reg_ok_p(xav_i1(ins))) &&
              al_truthy(xav_reg_ok_p(xav_i2(ins)))) {
              return nullptr;
            } else {
              return al_cat(fn_name, "@", al_str(idx), ": invalid SIMD reg-reg operand in op ", al_str(op));
            }
          }
          case int64_t{263}:
          {
            if ((alen == int64_t{3}) &&
              al_truthy(xav_reg_ok_p(xav_i1(ins))) &&
              al_truthy(xav_reg_ok_p(xav_i2(ins)))) {
              return nullptr;
            } else {
              return al_cat(fn_name, "@", al_str(idx), ": invalid reg-reg operand in op 263");
            }
          }
          case int64_t{171}:
          {
            if ((alen == int64_t{4}) &&
              al_truthy(xav_reg_ok_p(xav_i1(ins))) &&
              al_truthy(xav_reg_ok_p(xav_i2(ins))) &&
              al_truthy(xav_i32_ok_p(xav_i3(ins)))) {
              return nullptr;
            } else {
              return al_cat(fn_name, "@", al_str(idx), ": invalid vpmovsxdq-ym operand in op 171");
            }
          }
          case int64_t{215}:
          case int64_t{216}:
          case int64_t{225}:
          case int64_t{226}:
          {
            return xav_check_fpx_inst(ins, fn_name, idx, op, alen);
          }
          case int64_t{217}:
          case int64_t{218}:
          case int64_t{219}:
          case int64_t{220}:
          case int64_t{221}:
          case int64_t{222}:
          case int64_t{223}:
          case int64_t{224}:
          {
            return xav_check_fpx_inst(ins, fn_name, idx, op, alen);
          }
          case int64_t{172}:
          case int64_t{174}:
          case int64_t{175}:
          case int64_t{176}:
          case int64_t{212}:
          case int64_t{213}:
          case int64_t{249}:
          case int64_t{250}:
          case int64_t{251}:
          case int64_t{252}:
          case int64_t{264}:
          case int64_t{268}:
          case int64_t{269}:
          {
            if ((alen == int64_t{4}) &&
              al_truthy(xav_reg_ok_p(xav_i1(ins))) &&
              al_truthy(xav_reg_ok_p(xav_i2(ins))) &&
              al_truthy(xav_reg_ok_p(xav_i3(ins)))) {
              return nullptr;
            } else {
              return al_cat(fn_name, "@", al_str(idx), ": invalid VEX yyy operand in op ", al_str(op));
            }
          }
          case int64_t{40}:
          case int64_t{42}:
          case int64_t{44}:
          case int64_t{187}:
          case int64_t{120}:
          case int64_t{246}:
          case int64_t{247}:
          {
            if (!(((alen == int64_t{4}) || (alen == int64_t{5})) &&
              al_truthy(xav_reg_ok_p(xav_i1(ins))) &&
              al_truthy(xav_reg_ok_p(xav_i2(ins))) &&
              al_truthy(xav_reg_ok_p(xav_i3(ins))) &&
              ((alen == int64_t{4}) || al_truthy(xav_i32_ok_p(xav_i4(ins)))))) {
              return al_cat(fn_name, "@", al_str(idx), ": invalid SIB load operand in op ", al_str(op));
            } else if (xav_i3(ins) == int64_t{4}) {
              return al_cat(fn_name, "@", al_str(idx), ": forbidden rsp (reg 4) as SIB index in op ", al_str(op));
            } else {
              return nullptr;
            }
          }
          case int64_t{196}:
          case int64_t{197}:
          {
            if (!((alen == int64_t{6}) &&
              al_truthy(xav_reg_ok_p(xav_i1(ins))) &&
              al_truthy(xav_reg_ok_p(xav_i2(ins))) &&
              al_truthy(xav_reg_ok_p(xav_i3(ins))) &&
              al_truthy(xav_i32_ok_p(xav_i4(ins))) &&
              al_truthy(fixnump(al_nth(int64_t{5}, ins))) &&
              (al_nth(int64_t{5}, ins) >= int64_t{0}) &&
              (al_nth(int64_t{5}, ins) <= int64_t{3}))) {
              return al_cat(fn_name, "@", al_str(idx), ": invalid SSE SIB load operand in op ", al_str(op));
            } else if (xav_i3(ins) == int64_t{4}) {
              return al_cat(fn_name, "@", al_str(idx), ": forbidden rsp (reg 4) as SIB index in op ", al_str(op));
            } else {
              return nullptr;
            }
          }
          case int64_t{210}:
          case int64_t{211}:
          {
            if (!((alen == int64_t{7}) &&
              al_truthy(xav_reg_ok_p(xav_i1(ins))) &&
              al_truthy(xav_reg_ok_p(xav_i2(ins))) &&
              al_truthy(xav_reg_ok_p(xav_i3(ins))) &&
              al_truthy(xav_i32_ok_p(xav_i4(ins))) &&
              al_truthy(fixnump(xav_i5(ins))) &&
              (xav_i5(ins) >= int64_t{0}) &&
              (xav_i5(ins) <= int64_t{3}) &&
              al_truthy(fixnump(al_nth(int64_t{6}, ins))) &&
              (al_nth(int64_t{6}, ins) >= int64_t{0}) &&
              (al_nth(int64_t{6}, ins) <= int64_t{3}))) {
              return al_cat(fn_name, "@", al_str(idx), ": invalid SIB vector move operand in op ", al_str(op));
            } else if (al_if((op == int64_t{211}), [&]() { return xav_i2(ins); }, [&]() { return xav_i3(ins); }) == int64_t{4}) {
              return al_cat(fn_name, "@", al_str(idx), ": forbidden rsp (reg 4) as SIB index in op ", al_str(op));
            } else {
              return nullptr;
            }
          }
          case int64_t{41}:
          case int64_t{43}:
          case int64_t{45}:
          case int64_t{188}:
          case int64_t{248}:
          {
            if (!(((alen == int64_t{4}) || (alen == int64_t{5})) &&
              al_truthy(xav_reg_ok_p(xav_i1(ins))) &&
              al_truthy(xav_reg_ok_p(xav_i2(ins))) &&
              al_truthy(xav_reg_ok_p(xav_i3(ins))) &&
              ((alen == int64_t{4}) || al_truthy(xav_i32_ok_p(xav_i4(ins)))))) {
              return al_cat(fn_name, "@", al_str(idx), ": invalid SIB store operand in op ", al_str(op));
            } else if (xav_i2(ins) == int64_t{4}) {
              return al_cat(fn_name, "@", al_str(idx), ": forbidden rsp (reg 4) as SIB index in op ", al_str(op));
            } else {
              return nullptr;
            }
          }
          case int64_t{140}:
          {
            if ((alen == int64_t{3}) &&
              al_truthy(xav_valid_cc_p(xav_i1(ins))) &&
              al_truthy(xav_reg_ok_p(xav_i2(ins)))) {
              return nullptr;
            } else {
              return al_cat(fn_name, "@", al_str(idx), ": invalid setcc operand in op 140");
            }
          }
          case int64_t{141}:
          {
            if ((alen == int64_t{2}) && al_truthy(xav_reg_ok_p(xav_i1(ins)))) {
              return nullptr;
            } else {
              return al_cat(fn_name, "@", al_str(idx), ": invalid movzx-rb operand in op 141");
            }
          }
          case int64_t{142}:
          {
            if ((alen == int64_t{4}) &&
              al_truthy(xav_reg_ok_p(xav_i1(ins))) &&
              al_truthy(xav_i32_ok_p(xav_i2(ins))) &&
              al_truthy(xav_i32_ok_p(xav_i3(ins)))) {
              return nullptr;
            } else {
              return al_cat(fn_name, "@", al_str(idx), ": invalid mov-mi64 operand in op 142");
            }
          }
          case int64_t{143}:
          case int64_t{245}:
          case int64_t{261}:
          {
            if ((alen == int64_t{4}) &&
              al_truthy(xav_reg_ok_p(xav_i1(ins))) &&
              al_truthy(xav_reg_ok_p(xav_i2(ins))) &&
              al_truthy(xav_i32_ok_p(xav_i3(ins)))) {
              return nullptr;
            } else {
              return al_cat(fn_name, "@", al_str(idx), ": invalid movsx/movzx-rm operand in op ", al_str(op));
            }
          }
          case int64_t{144}:
          {
            if ((alen == int64_t{4}) &&
              al_truthy(xav_reg_ok_p(xav_i1(ins))) &&
              al_truthy(xav_i32_ok_p(xav_i2(ins))) &&
              al_truthy(xav_reg_ok_p(xav_i3(ins)))) {
              return nullptr;
            } else {
              return al_cat(fn_name, "@", al_str(idx), ": invalid mov-mr16 operand in op 144");
            }
          }
          case int64_t{145}:
          {
            if ((alen == int64_t{4}) &&
              al_truthy(fixnump(xav_i1(ins))) &&
              ((xav_i1(ins) == int64_t{8}) ||
                (xav_i1(ins) == int64_t{16}) ||
                (xav_i1(ins) == int64_t{32})) &&
              al_truthy(xav_reg_ok_p(xav_i2(ins))) &&
              al_truthy(xav_reg_ok_p(xav_i3(ins)))) {
              return nullptr;
            } else {
              return al_cat(fn_name, "@", al_str(idx), ": invalid movsx-rr operand in op 145");
            }
          }
          case int64_t{148}:
          {
            if (!((alen == int64_t{6}) &&
              al_truthy(xav_reg_ok_p(xav_i1(ins))) &&
              al_truthy(xav_reg_ok_p(xav_i2(ins))) &&
              al_truthy(xav_reg_ok_p(xav_i3(ins))) &&
              al_truthy(fixnump(xav_i4(ins))) &&
              (xav_i4(ins) >= int64_t{0}) &&
              (xav_i4(ins) <= int64_t{3}) &&
              al_truthy(xav_i32_ok_p(xav_i5(ins))))) {
              return al_cat(fn_name, "@", al_str(idx), ": invalid lea-sib operand in op 148");
            } else if (xav_i3(ins) == int64_t{4}) {
              return al_cat(fn_name, "@", al_str(idx), ": forbidden rsp (reg 4) as lea-sib index in op 148");
            } else {
              return nullptr;
            }
          }
          case int64_t{150}:
          {
            if ((alen == int64_t{3}) &&
              al_truthy(xav_i32_ok_p(xav_i1(ins))) &&
              al_truthy(xav_i32_ok_p(xav_i2(ins)))) {
              return nullptr;
            } else {
              return al_cat(fn_name, "@", al_str(idx), ": invalid mov-gsi64 operand in op 150");
            }
          }
          case int64_t{151}:
          {
            if ((alen == int64_t{4}) &&
              al_truthy(xav_reg_ok_p(xav_i1(ins))) &&
              al_truthy(xav_i32_ok_p(xav_i2(ins))) &&
              al_truthy(xav_reg_ok_p(xav_i3(ins)))) {
              return nullptr;
            } else {
              return al_cat(fn_name, "@", al_str(idx), ": invalid movdqu-mx operand in op 151");
            }
          }
          case int64_t{152}:
          case int64_t{153}:
          case int64_t{154}:
          case int64_t{156}:
          case int64_t{158}:
          case int64_t{159}:
          case int64_t{160}:
          case int64_t{179}:
          case int64_t{181}:
          case int64_t{184}:
          case int64_t{185}:
          case int64_t{192}:
          case int64_t{193}:
          case int64_t{194}:
          case int64_t{195}:
          case int64_t{198}:
          case int64_t{199}:
          case int64_t{200}:
          case int64_t{201}:
          case int64_t{202}:
          case int64_t{203}:
          case int64_t{204}:
          case int64_t{205}:
          case int64_t{206}:
          case int64_t{208}:
          case int64_t{209}:
          case int64_t{240}:
          case int64_t{241}:
          case int64_t{242}:
          {
            if ((alen == int64_t{3}) &&
              al_truthy(xav_reg_ok_p(xav_i1(ins))) &&
              al_truthy(xav_reg_ok_p(xav_i2(ins)))) {
              return nullptr;
            } else {
              return al_cat(fn_name, "@", al_str(idx), ": invalid SSE/SHA-NI reg-reg operand in op ", al_str(op));
            }
          }
          case int64_t{155}:
          case int64_t{157}:
          case int64_t{239}:
          case int64_t{253}:
          case int64_t{254}:
          case int64_t{255}:
          case int64_t{262}:
          case int64_t{265}:
          {
            if ((alen == int64_t{4}) &&
              al_truthy(xav_reg_ok_p(xav_i1(ins))) &&
              al_truthy(xav_reg_ok_p(xav_i2(ins))) &&
              al_truthy(fixnump(xav_i3(ins))) &&
              (xav_i3(ins) >= int64_t{0}) &&
              (xav_i3(ins) <= int64_t{255})) {
              return nullptr;
            } else {
              return al_cat(fn_name, "@", al_str(idx), ": invalid SSE/SSSE3 xxi imm8 operand in op ", al_str(op));
            }
          }
          case int64_t{257}:
          case int64_t{258}:
          case int64_t{270}:
          {
            return xav_amir_check_avx2_lane(ins, fn_name, idx, op, alen);
          }
          case int64_t{161}:
          case int64_t{162}:
          {
            if ((alen == int64_t{4}) &&
              al_truthy(xav_reg_ok_p(xav_i1(ins))) &&
              al_truthy(xav_reg_ok_p(xav_i2(ins))) &&
              al_truthy(xav_reg_ok_p(xav_i3(ins)))) {
              return nullptr;
            } else {
              return al_cat(fn_name, "@", al_str(idx), ": invalid scalar FMA operands");
            }
          }
          case int64_t{163}:
          {
            if ((alen == int64_t{3}) &&
              al_truthy(xav_reg_ok_p(xav_i1(ins))) &&
              al_truthy(xav_reg_ok_p(xav_i2(ins)))) {
              return nullptr;
            } else {
              return al_cat(fn_name, "@", al_str(idx), ": invalid xor-rr32 operands");
            }
          }
          case int64_t{53}:
          {
            if (strict_p) {
              return al_cat(fn_name, "@", al_str(idx), ": forbidden raw syscall under --strict-unpriv");
            } else {
              return xav_check_inst_bounds(ins, fn_name, idx, local_lbls, fn_entries);
            }
          }
          case int64_t{227}:
          case int64_t{228}:
          case int64_t{229}:
          case int64_t{230}:
          case int64_t{231}:
          case int64_t{232}:
          case int64_t{233}:
          case int64_t{234}:
          case int64_t{235}:
          case int64_t{236}:
          case int64_t{237}:
          {
            return xav_amir_check_d4a_isa(ins, fn_name, idx, strict_p, xav_bopts_priv_p(bopts), op, alen);
          }
          case int64_t{183}:
          {
            if ((alen == int64_t{3}) &&
              al_truthy(xav_reg_ok_p(xav_i1(ins))) &&
              al_truthy(fixnump(xav_i2(ins))) &&
              (xav_i2(ins) >= int64_t{0}) &&
              (xav_i2(ins) <= int64_t{63})) {
              return nullptr;
            } else {
              return al_cat(fn_name, "@", al_str(idx), ": rotate immediate out of 0..63 in op 183");
            }
          }
          case int64_t{186}:
          {
            if ((alen == int64_t{2}) &&
              al_truthy(fixnump(xav_i1(ins))) &&
              (xav_i1(ins) >= int64_t{0}) &&
              (xav_i1(ins) <= int64_t{2})) {
              return nullptr;
            } else {
              return al_cat(fn_name, "@", al_str(idx), ": fence kind out of 0..2 in op 186");
            }
          }
          case int64_t{190}:
          {
            if (!((alen == int64_t{6}) &&
              al_truthy(xav_reg_ok_p(xav_i1(ins))) &&
              al_truthy(xav_reg_ok_p(xav_i2(ins))) &&
              al_truthy(xav_reg_ok_p(xav_i3(ins))) &&
              al_truthy(xav_i32_ok_p(xav_i4(ins))) &&
              al_truthy(fixnump(xav_i5(ins))) &&
              (xav_i5(ins) >= int64_t{23}) &&
              (xav_i5(ins) <= int64_t{27}))) {
              return al_cat(fn_name, "@", al_str(idx), ": invalid SIB read-modify-write operand in op 190");
            } else if (xav_i2(ins) == int64_t{4}) {
              return al_cat(fn_name, "@", al_str(idx), ": forbidden rsp (reg 4) as SIB index in op 190");
            } else {
              return nullptr;
            }
          }
          case int64_t{191}:
          case int64_t{267}:
          {
            if ((alen == int64_t{1}) ||
              ((alen == int64_t{2}) &&
                al_truthy(fixnump(xav_i1(ins))) &&
                (xav_i1(ins) >= int64_t{0}) &&
                (xav_i1(ins) <= ((op == int64_t{267}) ? int64_t{63} : int64_t{31})))) {
              return nullptr;
            } else {
              return al_cat(fn_name, "@", al_str(idx), ": invalid align operand in op ", al_str(op));
            }
          }
          case int64_t{189}:
          {
            if ((alen == int64_t{3}) &&
              al_truthy(xav_reg_ok_p(xav_i1(ins))) &&
              al_truthy(xav_reg_ok_p(xav_i2(ins)))) {
              return nullptr;
            } else {
              return al_cat(fn_name, "@", al_str(idx), ": invalid tzcnt-rr operands");
            }
          }
          case int64_t{207}:
          case int64_t{238}:
          {
            if ((alen == int64_t{2}) && al_truthy(xav_reg_ok_p(xav_i1(ins)))) {
              return nullptr;
            } else {
              return al_cat(fn_name, "@", al_str(idx), ": invalid unary reg operand in op ", al_str(op));
            }
          }
          case int64_t{266}:
          {
            if ((alen == int64_t{3}) &&
              al_truthy(xav_reg_ok_p(xav_i1(ins))) &&
              al_truthy(xav_i32_ok_p(xav_i2(ins)))) {
              return nullptr;
            } else {
              return al_cat(fn_name, "@", al_str(idx), ": invalid add32-ri operands");
            }
          }
          default: break;
        }
      }
      return xav_check_inst_bounds(ins, fn_name, idx, local_lbls, fn_entries);
    }
  }
}

/// Label, branch-target and rip-relative checks of xav-amir-check-inst-bounds via O(1) `case op` dispatch.
// local
template <typename V>
[[nodiscard]] AlVal xav_amir_check_inst_labels(std::vector<AlVal> ins, std::string fn_name, int64_t idx, std::unordered_map<std::string, V> local_lbls, XaiStrSet fn_entries, XaiStrSet code_lbls, bool strict_p, auto op, int64_t alen) {
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{0}:
      {
        if ((alen == int64_t{2}) && xav_amir_rt_reserved_lbl_p(xav_i1(ins))) {
          return al_cat(fn_name, "@", al_str(idx), ": forbidden label definition in a runtime-reserved namespace: ", al_str(xav_i1(ins)));
        } else if ((alen == int64_t{2}) &&
          al_is_str(xav_i1(ins)) &&
          (!(al_string_eq_at(xav_i1(ins), int64_t{0}, "rt_"))) &&
          (!(xav_amir_text_lbl_ok_p(xav_i1(ins), (idx == int64_t{0}))))) {
          return al_cat(fn_name, "@", al_str(idx), ": forbidden label definition outside the user code namespaces: ", al_str(xav_i1(ins)));
        } else {
          return xav_check_inst_bounds(ins, fn_name, idx, local_lbls, fn_entries);
        }
      }
      case int64_t{5}:
      case int64_t{6}:
      {
        if ((alen == int64_t{3}) &&
          al_truthy(xav_valid_cc_p(xav_i1(ins))) &&
          al_truthy(xav_lbl_operand_ok_p(xav_i2(ins))) &&
          (!(al_has(local_lbls, xav_lbl_key(xav_i2(ins))))) &&
          al_has(fn_entries, xav_lbl_key(xav_i2(ins)))) {
          return nullptr;
        } else if ((alen == int64_t{3}) && al_is_str(xav_i2(ins))) {
          const auto tgt = xav_i2(ins);
          if (al_string_eq_at(tgt, int64_t{0}, "rt_")) {
            if (al_equal(tgt, "rt_x64_wr_slow")) {
              return al_cat(fn_name, "@", al_str(idx), ": forbidden conditional branch to call-only runtime leaf: ", tgt);
            } else if (!(al_truthy(al_if(strict_p, [&]() { return xav_amir_rt_strict_unpriv_p(tgt); }, [&]() { return xav_amir_rt_callable_p(tgt); })))) {
              return al_cat(fn_name, "@", al_str(idx), ": forbidden conditional branch to non-user-callable runtime routine: ", tgt);
            } else {
              return xav_check_inst_bounds(ins, fn_name, idx, local_lbls, fn_entries);
            }
          } else if (strict_p && al_truthy(xav_amir_strict_cross_unit_lbl_p(tgt, fn_entries))) {
            return al_cat(fn_name, "@", al_str(idx), ": forbidden cross-unit conditional branch under --strict-unpriv: ", tgt);
          } else {
            return xav_check_inst_bounds(ins, fn_name, idx, local_lbls, fn_entries);
          }
        } else {
          return xav_check_inst_bounds(ins, fn_name, idx, local_lbls, fn_entries);
        }
      }
      case int64_t{7}:
      case int64_t{8}:
      case int64_t{9}:
      {
        if ((alen == int64_t{2}) && al_is_str(xav_i1(ins))) {
          const auto tgt = xav_i1(ins);
          if (al_string_eq_at(tgt, int64_t{0}, "rt_")) {
            if (xav_amir_internal_unwind_p(tgt)) {
              return al_cat(fn_name, "@", al_str(idx), ": forbidden branch/call to internal runtime unwind trampoline: ", tgt);
            } else if (xav_amir_rt_data_lbl_p(tgt)) {
              return al_cat(fn_name, "@", al_str(idx), ": forbidden branch/call to a runtime data label: ", tgt);
            } else if ((!(op == int64_t{9})) && al_equal(tgt, "rt_x64_wr_slow")) {
              return al_cat(fn_name, "@", al_str(idx), ": forbidden tail jump to call-only runtime leaf: ", tgt);
            } else if (!al_truthy(xav_amir_rt_callable_fast_p(tgt))) {
              return al_cat(fn_name, "@", al_str(idx), ": forbidden branch/call to non-user-callable runtime routine: ", tgt);
            } else if (strict_p && (!al_truthy(xav_amir_rt_strict_unpriv_fast_p(tgt)))) {
              return al_cat(fn_name, "@", al_str(idx), ": forbidden effectful runtime routine under --strict-unpriv: ", tgt);
            } else {
              return xav_check_inst_bounds(ins, fn_name, idx, local_lbls, fn_entries);
            }
          } else if (strict_p && al_truthy(xav_amir_strict_cross_unit_lbl_p(tgt, fn_entries))) {
            return al_cat(fn_name, "@", al_str(idx), ": forbidden cross-unit call/jump under --strict-unpriv: ", tgt);
          } else {
            return xav_check_inst_bounds(ins, fn_name, idx, local_lbls, fn_entries);
          }
        } else {
          return xav_check_inst_bounds(ins, fn_name, idx, local_lbls, fn_entries);
        }
      }
      case int64_t{15}:
      {
        if (!((alen == int64_t{3}) &&
          al_truthy(xav_reg_ok_p(xav_i1(ins))) &&
          al_truthy(xav_lbl_operand_ok_p(xav_i2(ins))))) {
          return al_cat(fn_name, "@", al_str(idx), ": invalid rip-load operand in op 15");
        } else if (xav_amir_forbid_lrip_p(xav_i2(ins), local_lbls)) {
          return al_cat(fn_name, "@", al_str(idx), ": forbidden lea-rip of trap/unwind/non-local label: ", al_str(xav_i2(ins)));
        } else if (xav_amir_foreign_code_lbl_p(xav_i2(ins), local_lbls, fn_entries, code_lbls)) {
          return al_cat(fn_name, "@", al_str(idx), ": rip-relative reference to another function's internal code label: ", al_str(xav_i2(ins)));
        } else if (!(xav_amir_lrip_lbl_ok_p(xav_i2(ins), local_lbls, fn_entries, code_lbls))) {
          return al_cat(fn_name, "@", al_str(idx), ": forbidden lea-rip of a label outside the user code and static data namespaces: ", al_str(xav_i2(ins)));
        } else if (strict_p && (!al_truthy(xav_amir_clo_strict_unpriv_p(xav_i2(ins))))) {
          return al_cat(fn_name, "@", al_str(idx), ": forbidden lea-rip of effectful builtin closure under --strict-unpriv: ", al_str(xav_i2(ins)));
        } else if (strict_p && al_truthy(xav_amir_strict_cross_unit_lbl_p(xav_i2(ins), fn_entries))) {
          return al_cat(fn_name, "@", al_str(idx), ": forbidden cross-unit lea-rip under --strict-unpriv: ", al_str(xav_i2(ins)));
        } else {
          return nullptr;
        }
      }
      case int64_t{16}:
      {
        if ((alen == int64_t{3}) &&
          xav_amir_foreign_code_lbl_p(xav_i2(ins), local_lbls, fn_entries, code_lbls)) {
          return al_cat(fn_name, "@", al_str(idx), ": rip-relative reference to another function's internal code label: ", al_str(xav_i2(ins)));
        } else if ((alen == int64_t{3}) &&
          (!(xav_amir_rrip_val_lbl_p(xav_i2(ins), code_lbls))) &&
          (!(xav_amir_rrip_raw_lbl_p(xav_i2(ins), code_lbls)))) {
          return al_cat(fn_name, "@", al_str(idx), ": forbidden mov-rrip of a label that is no value slot, flag or counter: ", al_str(xav_i2(ins)));
        } else if (strict_p &&
          (alen == int64_t{3}) &&
          al_truthy(xav_amir_strict_cross_unit_lbl_p(xav_i2(ins), fn_entries))) {
          return al_cat(fn_name, "@", al_str(idx), ": forbidden cross-unit mov-rrip under --strict-unpriv: ", al_str(xav_i2(ins)));
        } else {
          return xav_check_inst_bounds(ins, fn_name, idx, local_lbls, fn_entries);
        }
      }
      case int64_t{17}:
      {
        if ((alen == int64_t{3}) &&
          xav_amir_foreign_code_lbl_p(xav_i1(ins), local_lbls, fn_entries, code_lbls)) {
          return al_cat(fn_name, "@", al_str(idx), ": rip-relative reference to another function's internal code label: ", al_str(xav_i1(ins)));
        } else if ((alen == int64_t{3}) &&
          (!(al_is_str(xav_i1(ins)) && al_string_eq_at(xav_i1(ins), int64_t{0}, "xpc_")))) {
          return al_cat(fn_name, "@", al_str(idx), ": forbidden mov-ripr to a label that is no profiling counter: ", al_str(xav_i1(ins)));
        } else {
          return xav_check_inst_bounds(ins, fn_name, idx, local_lbls, fn_entries);
        }
      }
      case int64_t{47}:
      {
        if ((alen == int64_t{2}) &&
          al_truthy(xav_lbl_operand_ok_p(xav_i1(ins))) &&
          (al_truthy([&]() -> AlVal {
              const auto k = xav_lbl_key(xav_i1(ins));
              return (al_has(code_lbls, k) && (!(al_has(fn_entries, k))));
            }()) ||
            (al_is_str(xav_i1(ins)) && xav_amir_user_ns_p(xav_i1(ins), "xjtbl_")) ||
            xav_amir_forbid_lrip_p(xav_i1(ins), local_lbls) ||
            (!(xav_amir_lrip_lbl_ok_p(xav_i1(ins), local_lbls, fn_entries, code_lbls))) ||
            (strict_p && (!al_truthy(xav_amir_clo_strict_unpriv_p(xav_i1(ins))))) ||
            (strict_p && al_truthy(xav_amir_strict_cross_unit_lbl_p(xav_i1(ins), fn_entries))))) {
          return al_cat(fn_name, "@", al_str(idx), ": quad-label data word names a non-entry code label or forbidden runtime label: ", al_str(xav_i1(ins)));
        } else {
          return xav_check_inst_bounds(ins, fn_name, idx, local_lbls, fn_entries);
        }
      }
      case int64_t{180}:
      {
        if (!((alen == int64_t{3}) &&
          al_truthy(xav_reg_ok_p(xav_i1(ins))) &&
          al_truthy(xav_lbl_operand_ok_p(xav_i2(ins))))) {
          return al_cat(fn_name, "@", al_str(idx), ": invalid movdqu-xrip operand in op 180");
        } else if (!(xav_amir_static_obj_lbl_p(xav_i2(ins), code_lbls))) {
          return al_cat(fn_name, "@", al_str(idx), ": forbidden movdqu-xrip of a non-static-data label: ", al_str(xav_i2(ins)));
        } else if (strict_p && al_truthy(xav_amir_strict_cross_unit_lbl_p(xav_i2(ins), fn_entries))) {
          return al_cat(fn_name, "@", al_str(idx), ": forbidden cross-unit movdqu-xrip under --strict-unpriv: ", al_str(xav_i2(ins)));
        } else {
          return nullptr;
        }
      }
      default: break;
    }
  }
  return xav_check_inst_bounds(ins, fn_name, idx, local_lbls, fn_entries);
}

/// Validate register indices, immediates, and jump/call targets for every lowered x86-64 MIR instruction in a function.
template <typename V = AlVal>
[[nodiscard]] AlVal xav_amir_check_bounds_loop(std::vector<AlVal> insts, int64_t idx, std::string fn_name, std::unordered_map<std::string, V> local_lbls, XaiStrSet fn_entries, XaiStrSet code_lbls, bool strict_p, auto bopts) {
  if (al_list_empty(insts)) {
    return nullptr;
  } else {
    const auto e = xav_amir_check_inst_bounds(
      al_head(insts),
      fn_name,
      idx,
      local_lbls,
      fn_entries,
      code_lbls,
      strict_p,
      bopts
    );
    if (!al_is_null(e)) {
      return e;
    } else {
      return xav_amir_check_bounds_loop(
        al_tail(insts),
        al_fx_add(idx, int64_t{1}),
        fn_name,
        local_lbls,
        fn_entries,
        code_lbls,
        strict_p,
        bopts
      );
    }
  }
}

/// True when `insts` contains any FMA3/F16C/SSE4.1/AVX-512VL+DQ opcode (`215`, `216`, `225`, `226`, `262`, `264`, `265`) requiring CPU feature guard proof.
// local
[[nodiscard]] bool xav_amir_has_fpx_op_p(std::vector<AlVal> insts) {
  if (al_list_empty(insts)) {
    return false;
  } else if (al_truthy([&]() -> AlVal {
    const auto op = al_head(al_head(insts));
    return ((op == int64_t{215}) ||
      (op == int64_t{216}) ||
      (op == int64_t{225}) ||
      (op == int64_t{226}) ||
      (op == int64_t{262}) ||
      (op == int64_t{264}) ||
      (op == int64_t{265}));
  }())) {
    return true;
  } else {
    return xav_amir_has_fpx_op_p(al_tail(insts));
  }
}

/// Read GPR `r`'s 3-bit feature-flag tag (`0` none, `1` `rt_has_avx2_fma`, `2` `rt_has_f16c`, `3` `rt_has_sse41`, `4` `rt_has_avx512vl_dq`) from packed mask `rm`.
// local
[[nodiscard]] int64_t xav_fpx_rm_get(int64_t rm, int64_t r) {
  return (al_shr(rm, al_fx_mul(r, int64_t{3})) & int64_t{7});
}

/// Set GPR `r`'s 3-bit feature-flag tag in packed mask `rm` to `v` (`0..4`).
// local
[[nodiscard]] int64_t xav_fpx_rm_set(int64_t rm, int64_t r, int64_t v) {
  const auto sh = al_fx_mul(r, int64_t{3});
  return ((rm & (al_shl(int64_t{7}, sh) ^ int64_t{281474976710655LL})) | al_shl(v, sh));
}

/// Clear every GPR in `wmask` from packed 32-bit feature-flag register map `rm`.
// local
[[nodiscard]] int64_t xav_fpx_rm_clr_mask(int64_t rm, int64_t wmask, int64_t r) {
  if ((rm == int64_t{0}) || (wmask == int64_t{0}) || (r >= int64_t{16})) {
    return rm;
  } else if ((wmask & int64_t{1}) == int64_t{0}) {
    return xav_fpx_rm_clr_mask(rm, al_shr(wmask, int64_t{1}), al_fx_add(r, int64_t{1}));
  } else {
    return xav_fpx_rm_clr_mask(
      xav_fpx_rm_set(rm, r, int64_t{0}),
      al_shr(wmask, int64_t{1}),
      al_fx_add(r, int64_t{1})
    );
  }
}

/// Pointwise intersection of two packed feature-flag register maps `ra` and `rb`.
// local
[[nodiscard]] int64_t xav_fpx_rm_meet(int64_t ra, int64_t rb, int64_t r, int64_t acc) {
  if ((ra == int64_t{0}) || (rb == int64_t{0}) || (r >= int64_t{16})) {
    return acc;
  } else {
    const auto va = xav_fpx_rm_get(ra, r);
    const auto vb = xav_fpx_rm_get(rb, r);
    return xav_fpx_rm_meet(
      ra,
      rb,
      al_fx_add(r, int64_t{1}),
      al_if(((va > int64_t{0}) && (va == vb)), [&]() { return xav_fpx_rm_set(acc, r, va); }, [&]() { return acc; })
    );
  }
}

/// Intersect two `[rbp+disp] -> flag-id` spill-slot maps at a CFG merge point.
// local
[[nodiscard]] AlMap xav_fpx_sm_meet(AlMap a, AlMap b, std::vector<AlVal> ks, AlMap acc) {
  if (al_list_empty(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    const auto va = al_get(a, k);
    const auto vb = al_get(b, k);
    return xav_fpx_sm_meet(
      a,
      b,
      al_tail(ks),
      al_if(((!al_is_null(va)) && al_equal(va, vb)), [&]() { return al_put(acc, k, va); }, [&]() { return acc; })
    );
  }
}

/// Drop every 8-byte spill slot in `sm` overlapping `[wdisp, wdisp + 8)`.
// local
[[nodiscard]] AlMap xav_fpx_sm_kill(AlMap sm, std::vector<AlVal> ks, int64_t wdisp, AlMap acc) {
  if (al_list_empty(ks)) {
    return acc;
  } else {
    const auto d = al_head(ks);
    return xav_fpx_sm_kill(
      sm,
      al_tail(ks),
      wdisp,
      al_if(((d < al_fx_add(wdisp, int64_t{8})) && (al_fx_add(d, int64_t{8}) > wdisp)), [&]() { return acc; }, [&]() { return al_put(acc, d, al_get(sm, d)); })
    );
  }
}

/// True when MIR opcode `op` never modifies EFLAGS on x86-64.
// local
[[nodiscard]] bool xav_fpx_keep_flags_p(int64_t op) {
  const auto xar_case_k = op;
  switch (al_int(xar_case_k)) {
    case int64_t{0}:
    case int64_t{1}:
    case int64_t{2}:
    case int64_t{3}:
    case int64_t{4}:
    case int64_t{5}:
    case int64_t{6}:
    case int64_t{7}:
    case int64_t{14}:
    case int64_t{15}:
    case int64_t{16}:
    case int64_t{17}:
    case int64_t{18}:
    case int64_t{19}:
    case int64_t{79}:
    case int64_t{80}:
    case int64_t{142}:
    {
      return true;
    }
    default: {
      return false;
    }
  }
}

/// True when MIR opcode `op` writes no stack memory (safe to preserve `[rbp+disp]` spill-slot facts).
// local
[[nodiscard]] bool xav_fpx_keep_sm_p(int64_t op) {
  const auto xar_case_k = op;
  switch (al_int(xar_case_k)) {
    case int64_t{0}:
    case int64_t{1}:
    case int64_t{2}:
    case int64_t{4}:
    case int64_t{5}:
    case int64_t{6}:
    case int64_t{7}:
    case int64_t{10}:
    case int64_t{11}:
    case int64_t{12}:
    case int64_t{13}:
    case int64_t{14}:
    case int64_t{15}:
    case int64_t{16}:
    case int64_t{22}:
    case int64_t{23}:
    case int64_t{24}:
    case int64_t{25}:
    case int64_t{26}:
    case int64_t{27}:
    case int64_t{28}:
    case int64_t{29}:
    case int64_t{30}:
    case int64_t{31}:
    case int64_t{32}:
    case int64_t{33}:
    case int64_t{34}:
    case int64_t{35}:
    case int64_t{36}:
    case int64_t{76}:
    case int64_t{79}:
    case int64_t{80}:
    case int64_t{82}:
    case int64_t{83}:
    case int64_t{85}:
    case int64_t{86}:
    case int64_t{87}:
    case int64_t{88}:
    case int64_t{89}:
    case int64_t{90}:
    case int64_t{91}:
    case int64_t{92}:
    case int64_t{93}:
    case int64_t{94}:
    case int64_t{95}:
    case int64_t{97}:
    case int64_t{140}:
    case int64_t{141}:
    case int64_t{163}:
    case int64_t{215}:
    case int64_t{216}:
    case int64_t{217}:
    case int64_t{218}:
    case int64_t{219}:
    case int64_t{220}:
    case int64_t{221}:
    case int64_t{222}:
    case int64_t{223}:
    case int64_t{224}:
    case int64_t{225}:
    case int64_t{226}:
    case int64_t{249}:
    case int64_t{250}:
    case int64_t{251}:
    case int64_t{252}:
    case int64_t{253}:
    case int64_t{254}:
    case int64_t{255}:
    case int64_t{256}:
    case int64_t{257}:
    case int64_t{258}:
    case int64_t{259}:
    case int64_t{260}:
    case int64_t{262}:
    case int64_t{263}:
    case int64_t{264}:
    case int64_t{265}:
    case int64_t{266}:
    case int64_t{268}:
    case int64_t{269}:
    case int64_t{270}:
    case int64_t{271}:
    case int64_t{272}:
    {
      return true;
    }
    default: {
      return false;
    }
  }
}

/// Sound abstract step of MIR feature-guard state `#(gm rm sm cc)` across one x86-64 MIR instruction `ins`.
// local
[[nodiscard]] std::vector<AlVal> xav_amir_fpx_step(std::vector<AlVal> st, std::vector<AlVal> ins) {
  const auto op = al_head(ins);
  const auto gm = al_at_c<0>(st);
  const auto rm = al_at_c<1>(st);
  const auto sm = al_at_c<2>(st);
  const auto cc = al_at_c<3>(st);
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{0}:
      {
        return st;
      }
      case int64_t{16}:
      {
        const auto d = xav_i1(ins);
        const auto lbl = xav_i2(ins);
        const auto fid = [&]() -> AlVal {
          if (al_equal(lbl, "rt_has_avx2_fma")) {
            return int64_t{1};
          } else if (al_equal(lbl, "rt_has_f16c")) {
            return int64_t{2};
          } else if (al_equal(lbl, "rt_has_sse41")) {
            return int64_t{3};
          } else if (al_equal(lbl, "rt_has_avx512vl_dq")) {
            return int64_t{4};
          } else {
            return int64_t{0};
          }
        }();
        const auto sm1 = al_if(((d == int64_t{4}) || (d == int64_t{5})), [&]() { return AlMap{}; }, [&]() { return sm; });
        return std::vector<AlVal>{gm, xav_fpx_rm_set(rm, d, fid), sm1, cc};
      }
      case int64_t{1}:
      {
        const auto d = xav_i1(ins);
        const auto s = xav_i2(ins);
        const auto sm1 = al_if(((d == int64_t{4}) || (d == int64_t{5})), [&]() { return AlMap{}; }, [&]() { return sm; });
        return std::vector<AlVal>{gm, xav_fpx_rm_set(rm, d, xav_fpx_rm_get(rm, s)), sm1, cc};
      }
      case int64_t{3}:
      {
        const auto b = xav_i1(ins);
        const auto disp = xav_i2(ins);
        const auto s = xav_i3(ins);
        if ((b == int64_t{5}) && al_truthy(fixnump(disp))) {
          const auto v = xav_fpx_rm_get(rm, s);
          const auto sm0 = al_if((al_len(sm) == int64_t{0}), [&]() { return sm; }, [&]() { return xav_fpx_sm_kill(sm, al_map_keys(sm), disp, {}); });
          return std::vector<AlVal>{
            gm,
            rm,
            al_if((v > int64_t{0}), [&]() { return al_put(sm0, disp, v); }, [&]() { return sm0; }),
            cc,
          };
        } else {
          return std::vector<AlVal>{gm, rm, AlMap{}, cc};
        }
      }
      case int64_t{2}:
      {
        const auto d = xav_i1(ins);
        const auto b = xav_i2(ins);
        const auto disp = xav_i3(ins);
        const auto v = al_if(((b == int64_t{5}) && al_truthy(fixnump(disp))), [&]() { return al_map_get_or(sm, disp, int64_t{0}); }, [&]() { return int64_t{0}; });
        const auto sm1 = al_if(((d == int64_t{4}) || (d == int64_t{5})), [&]() { return AlMap{}; }, [&]() { return sm; });
        return std::vector<AlVal>{gm, xav_fpx_rm_set(rm, d, v), sm1, cc};
      }
      case int64_t{28}:
      {
        const auto r1 = xav_i1(ins);
        const auto r2 = xav_i2(ins);
        return std::vector<AlVal>{
          gm,
          rm,
          sm,
          al_if(al_equal(r1, r2), [&]() { return xav_fpx_rm_get(rm, r1); }, [&]() { return int64_t{0}; }),
        };
      }
      case int64_t{10}:
      {
        return std::vector<AlVal>{
          gm,
          rm,
          sm,
          al_if(al_equal(xav_i2(ins), int64_t{0}), [&]() { return xav_fpx_rm_get(rm, xav_i1(ins)); }, [&]() { return int64_t{0}; }),
        };
      }
      case int64_t{9}:
      case int64_t{59}:
      {
        return std::vector<AlVal>{gm, int64_t{0}, AlMap{}, int64_t{0}};
      }
      default: break;
    }
  }
  const auto [_rm, wmask, _xr, _xw] = xav_amir_rw_masks(ins);
  const auto rm1 = xav_fpx_rm_clr_mask(rm, wmask, int64_t{0});
  const auto sm1 = al_if((((wmask & int64_t{48}) == int64_t{0}) && xav_fpx_keep_sm_p(op)), [&]() { return sm; }, [&]() { return AlMap{}; });
  const auto cc1 = al_if(xav_fpx_keep_flags_p(op), [&]() { return cc; }, [&]() { return int64_t{0}; });
  return std::vector<AlVal>{gm, rm1, sm1, cc1};
}

/// Meet two MIR feature-guard states `#(gm rm sm cc)` and propagate to instruction index `dst`.
// local
[[nodiscard]] std::pair<std::vector<AlVal>, std::vector<AlVal>> xav_amir_fpx_prop(int64_t dst, std::vector<AlVal> st, std::vector<AlVal> states, std::vector<AlVal> wl) {
  if ((dst < int64_t{0}) || (dst >= al_len(states))) {
    return std::pair<std::vector<AlVal>, std::vector<AlVal>>{states, wl};
  } else {
    const auto cur = al_at(states, dst);
    if (al_is_null(cur)) {
      return std::pair<std::vector<AlVal>, std::vector<AlVal>>{al_vec_set(states, dst, st), al_cons(dst, wl)};
    } else {
      const auto gm = (al_at_c<0>(cur) & al_at_c<0>(st));
      const auto rm = xav_fpx_rm_meet(al_at_c<1>(cur), al_at_c<1>(st), int64_t{0}, int64_t{0});
      const auto sm = al_if(((al_len(al_at_c<2>(cur)) == int64_t{0}) || (al_len(al_at_c<2>(st)) == int64_t{0})), [&]() { return AlMap{}; }, [&]() { return xav_fpx_sm_meet(al_at_c<2>(cur), al_at_c<2>(st), al_map_keys(al_at_c<2>(cur)), {}); });
      const auto cc = al_if((al_at_c<3>(cur) == al_at_c<3>(st)), [&]() { return al_at_c<3>(cur); }, [&]() { return int64_t{0}; });
      const auto jn = std::vector<AlVal>{gm, rm, sm, cc};
      if (al_equal(jn, cur)) {
        return std::pair<std::vector<AlVal>, std::vector<AlVal>>{states, wl};
      } else {
        return std::pair<std::vector<AlVal>, std::vector<AlVal>>{al_vec_set(states, dst, jn), al_cons(dst, wl)};
      }
    }
  }
}

/// Propagate `st` to every target index in `tgts`, returning `(states1 . wl1)`.
// local
[[nodiscard]] std::pair<std::vector<AlVal>, std::vector<AlVal>> xav_amir_fpx_prop_list(std::vector<AlVal> tgts, std::vector<AlVal> st, std::vector<AlVal> states, std::vector<AlVal> wl) {
  if (al_list_empty(tgts)) {
    return std::pair<std::vector<AlVal>, std::vector<AlVal>>{states, wl};
  } else {
    const auto r = xav_amir_fpx_prop(al_head(tgts), st, states, wl);
    return xav_amir_fpx_prop_list(al_tail(tgts), st, al_head(r), al_tail(r));
  }
}

/// Collect instruction indices of all jump-table targets listed in `jtbls`.
// local
[[nodiscard]] std::vector<AlVal> xav_amir_fpx_jtbl_idxs(auto jtbls, AlMap l2i, std::vector<AlVal> acc) {
  if (!al_is_pair(jtbls)) {
    return acc;
  } else {
    const auto jt = al_head(jtbls);
    return xav_amir_fpx_jtbl_idxs(
      al_tail(jtbls),
      l2i,
      al_if(al_is_pair(jt), [&]() { return xav_amir_fpx_jtbl_lbls(al_tail(jt), l2i, acc); }, [&]() { return acc; })
    );
  }
}

/// Append resolved local indices for one jump table's target label list `lbls`.
// local
[[nodiscard]] std::vector<AlVal> xav_amir_fpx_jtbl_lbls(auto lbls, AlMap l2i, std::vector<AlVal> acc) {
  if (!al_is_pair(lbls)) {
    return acc;
  } else {
    const auto k = xav_lbl_key(al_head(lbls));
    return xav_amir_fpx_jtbl_lbls(
      al_tail(lbls),
      l2i,
      al_if(al_has(l2i, k), [&]() { return al_cons(al_get(l2i, k), acc); }, [&]() { return acc; })
    );
  }
}

/// Build label->index map `l2i` over instruction vector `iv[i..n)`.
// local
[[nodiscard]] AlMap xav_amir_fpx_index_lbls(std::vector<AlVal> iv, int64_t i, int64_t n, AlMap l2i) {
  if (i >= n) {
    return l2i;
  } else {
    const auto ins = al_at(iv, i);
    return xav_amir_fpx_index_lbls(
      iv,
      al_fx_add(i, int64_t{1}),
      n,
      al_if((al_head(ins) == int64_t{0}), [&]() { return al_put(l2i, xav_lbl_key(xav_i1(ins)), i); }, [&]() { return l2i; })
    );
  }
}

/// Collect local label indices whose address is taken via `(15 r lbl)` (conservative extra entries, e.g. catch handlers).
// local
[[nodiscard]] std::vector<AlVal> xav_amir_fpx_extra_entries(std::vector<AlVal> iv, int64_t i, int64_t n, AlMap l2i, std::vector<AlVal> acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto ins = al_at(iv, i);
    if (al_head(ins) == int64_t{15}) {
      const auto k = xav_lbl_key(xav_i2(ins));
      return xav_amir_fpx_extra_entries(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        l2i,
        al_if(al_has(l2i, k), [&]() { return al_cons(al_get(l2i, k), acc); }, [&]() { return acc; })
      );
    } else {
      return xav_amir_fpx_extra_entries(iv, al_fx_add(i, int64_t{1}), n, l2i, acc);
    }
  }
}

/// Fixed-point forward MUST-analysis computing proven CPU-feature guard masks `(rt_has_avx2_fma=1, rt_has_f16c=2)`.
// local
[[nodiscard]] std::vector<AlVal> xav_amir_fpx_wl(std::vector<AlVal> wl, std::vector<AlVal> iv, int64_t n, AlMap l2i, std::vector<AlVal> jt_idxs, std::vector<AlVal> states) {
  if (al_list_empty(wl)) {
    return states;
  } else {
    const auto i = al_head(wl);
    const auto rem = al_tail(wl);
    const auto st = al_at(states, i);
    const auto ins = al_at(iv, i);
    const auto op = al_head(ins);
    const auto st1 = xav_amir_fpx_step(st, ins);
    const auto cc0 = al_at_c<3>(st);
    if (op == int64_t{21}) {
      return xav_amir_fpx_wl(rem, iv, n, l2i, jt_idxs, states);
    } else if (op == int64_t{7}) {
      const auto k = xav_lbl_key(xav_i1(ins));
      const auto r = al_if(al_has(l2i, k), [&]() { return xav_amir_fpx_prop(al_narrow<int64_t>(al_get(l2i, k)), st1, states, rem); }, [&]() { return al_cons(states, rem); });
      return xav_amir_fpx_wl(al_tail(r), iv, n, l2i, jt_idxs, al_head(r));
    } else if ((op == int64_t{8}) || (op == int64_t{60})) {
      const auto r = xav_amir_fpx_prop_list(jt_idxs, st1, states, rem);
      return xav_amir_fpx_wl(al_tail(r), iv, n, l2i, jt_idxs, al_head(r));
    } else if ((op == int64_t{5}) || (op == int64_t{6})) {
      const auto ccs = xav_i1(ins);
      const auto k = xav_lbl_key(xav_i2(ins));
      const auto gbit = al_if((cc0 > int64_t{0}), [&]() { return al_shl(int64_t{1}, al_fx_sub(cc0, int64_t{1})); }, [&]() { return int64_t{0}; });
      const auto st_t = [&]() -> AlVal {
        if (al_equal(ccs, "ne") && (gbit > int64_t{0})) {
          return std::vector<AlVal>{
            (al_at_c<0>(st1) | gbit),
            al_at_c<1>(st1),
            al_at_c<2>(st1),
            int64_t{0},
          };
        } else {
          return st1;
        }
      }();
      const auto st_f = [&]() -> AlVal {
        if (al_equal(ccs, "e") && (gbit > int64_t{0})) {
          return std::vector<AlVal>{
            (al_at_c<0>(st1) | gbit),
            al_at_c<1>(st1),
            al_at_c<2>(st1),
            int64_t{0},
          };
        } else {
          return st1;
        }
      }();
      const auto r1 = xav_amir_fpx_prop(al_fx_add(i, int64_t{1}), st_f, states, rem);
      const auto r2 = al_if(al_has(l2i, k), [&]() { return xav_amir_fpx_prop(al_narrow<int64_t>(al_get(l2i, k)), st_t, al_head(r1), al_tail(r1)); }, [&]() { return r1; });
      return xav_amir_fpx_wl(al_tail(r2), iv, n, l2i, jt_idxs, al_head(r2));
    } else if ((op == int64_t{9}) && al_truthy(xav_trap_label_p(xav_i1(ins)))) {
      return xav_amir_fpx_wl(rem, iv, n, l2i, jt_idxs, states);
    } else {
      const auto r = xav_amir_fpx_prop(al_fx_add(i, int64_t{1}), st1, states, rem);
      return xav_amir_fpx_wl(al_tail(r), iv, n, l2i, jt_idxs, al_head(r));
    }
  }
}

/// Scan `iv[i..n)` verifying that every `215/216` (FMA3), `225/226` (F16C), `262` (SSE4.1), and `264/265` (AVX-512VL+DQ) instruction is dominated by its flag guard.
// local
[[nodiscard]] std::optional<std::string> xav_amir_fpx_check_sites(std::vector<AlVal> iv, std::vector<AlVal> states, int64_t i, int64_t n, std::string fn_name) {
  if (i >= n) {
    return std::nullopt;
  } else {
    const auto op = al_head(al_at(iv, i));
    const auto need = [&]() -> AlVal {
      if ((op == int64_t{215}) || (op == int64_t{216})) {
        return int64_t{1};
      } else if ((op == int64_t{225}) || (op == int64_t{226})) {
        return int64_t{2};
      } else if (op == int64_t{262}) {
        return int64_t{4};
      } else if ((op == int64_t{264}) || (op == int64_t{265})) {
        return int64_t{8};
      } else {
        return int64_t{0};
      }
    }();
    if (need == int64_t{0}) {
      return xav_amir_fpx_check_sites(iv, states, al_fx_add(i, int64_t{1}), n, fn_name);
    } else {
      const auto st = al_at(states, i);
      const auto gm = al_if(al_is_null(st), [&]() { return int64_t{0}; }, [&]() { return al_at_c<0>(st); });
      if (!((gm & need) == int64_t{0})) {
        return xav_amir_fpx_check_sites(iv, states, al_fx_add(i, int64_t{1}), n, fn_name);
      } else {
        return al_cat(fn_name, "@", al_str(i), ": numeric SIMD opcode ", al_str(op), " requires proven ", [&]() -> AlVal {
          if (need == int64_t{1}) {
            return "rt_has_avx2_fma";
          } else if (need == int64_t{2}) {
            return "rt_has_f16c";
          } else if (need == int64_t{4}) {
            return "rt_has_sse41";
          } else {
            return "rt_has_avx512vl_dq";
          }
        }(), " guard or byte-grounded CPU feature evidence");
      }
    }
  }
}

/// Fill vector `v` from list `xs` starting at index `i`.
// local
// !unique: v: (!vec any)
[[nodiscard]] std::vector<AlVal> xav_amir_fpx_l2v(std::vector<AlVal> xs, std::vector<AlVal> v, int64_t i) {
  if (al_list_empty(xs)) {
    return v;
  } else {
    return xav_amir_fpx_l2v(al_tail(xs), al_put(v, i, al_head(xs)), al_fx_add(i, int64_t{1}));
  }
}

/// Verify MIR-level CPU feature guards for FMA3 (`215`/`216`) and F16C (`225`/`226`) ops when `--image` is not active.
[[nodiscard]] std::optional<std::string> xav_amir_fpx_guard_err(std::vector<AlVal> insts, std::string fn_name, auto jtbls) {
  if (!xav_amir_has_fpx_op_p(insts)) {
    return std::nullopt;
  } else {
    const auto n = xav_list_len(insts);
    const auto iv = xav_amir_fpx_l2v(insts, al_vec_make(n, nullptr), int64_t{0});
    const auto l2i = xav_amir_fpx_index_lbls(iv, int64_t{0}, n, {});
    const auto jt_idxs = xav_amir_fpx_jtbl_idxs(jtbls, l2i, {});
    const auto seeds = al_cons(int64_t{0}, xav_amir_fpx_extra_entries(iv, int64_t{0}, n, l2i, {}));
    const auto r0 = xav_amir_fpx_prop_list(
      seeds,
      std::vector<AlVal>{int64_t{0}, int64_t{0}, AlMap{}, int64_t{0}},
      al_vec_make(n, nullptr),
      {}
    );
    const auto states = xav_amir_fpx_wl(al_tail(r0), iv, n, l2i, jt_idxs, al_head(r0));
    return xav_amir_fpx_check_sites(iv, states, int64_t{0}, n, fn_name);
  }
}

/// RW masks extending xav-inst-rw-masks for R5 opcodes 140..150 with direct O(1) handling of the top hot MIR opcodes
/// (avoiding a second dispatch into xav-inst-rw-masks on ~90% of instructions).
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xav_amir_rw_masks(auto ins) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{0}:
      case int64_t{5}:
      case int64_t{6}:
      case int64_t{7}:
      case int64_t{8}:
      case int64_t{9}:
      case int64_t{20}:
      case int64_t{21}:
      case int64_t{75}:
      case int64_t{150}:
      case int64_t{186}:
      case int64_t{191}:
      case int64_t{267}:
      {
        return std::make_tuple(int64_t{0}, int64_t{0}, int64_t{0}, int64_t{0});
      }
      case int64_t{1}:
      case int64_t{2}:
      case int64_t{14}:
      {
        return std::make_tuple(xav_bitm(xav_i2(ins)), xav_bitm(xav_i1(ins)), int64_t{0}, int64_t{0});
      }
      case int64_t{3}:
      {
        return std::make_tuple((xav_bitm(xav_i1(ins)) | xav_bitm(xav_i3(ins))), int64_t{0}, int64_t{0}, int64_t{0});
      }
      case int64_t{4}:
      case int64_t{15}:
      case int64_t{16}:
      case int64_t{19}:
      case int64_t{70}:
      {
        return std::make_tuple(int64_t{0}, xav_bitm(xav_i1(ins)), int64_t{0}, int64_t{0});
      }
      case int64_t{10}:
      case int64_t{13}:
      case int64_t{18}:
      case int64_t{142}:
      {
        return std::make_tuple(xav_bitm(xav_i1(ins)), int64_t{0}, int64_t{0}, int64_t{0});
      }
      case int64_t{11}:
      case int64_t{12}:
      case int64_t{31}:
      case int64_t{32}:
      case int64_t{33}:
      case int64_t{34}:
      case int64_t{35}:
      case int64_t{36}:
      case int64_t{266}:
      {
        const auto b = xav_bitm(xav_i1(ins));
        return std::make_tuple(b, b, int64_t{0}, int64_t{0});
      }
      case int64_t{22}:
      case int64_t{28}:
      case int64_t{263}:
      {
        return std::make_tuple((xav_bitm(xav_i1(ins)) | xav_bitm(xav_i2(ins))), int64_t{0}, int64_t{0}, int64_t{0});
      }
      case int64_t{140}:
      {
        const auto b = xav_bitm(xav_i2(ins));
        return std::make_tuple(b, b, int64_t{0}, int64_t{0});
      }
      case int64_t{141}:
      {
        const auto b = xav_bitm(xav_i1(ins));
        return std::make_tuple(b, b, int64_t{0}, int64_t{0});
      }
      case int64_t{143}:
      case int64_t{245}:
      case int64_t{261}:
      {
        return std::make_tuple(xav_bitm(xav_i2(ins)), xav_bitm(xav_i1(ins)), int64_t{0}, int64_t{0});
      }
      case int64_t{144}:
      {
        return std::make_tuple((xav_bitm(xav_i1(ins)) | xav_bitm(xav_i3(ins))), int64_t{0}, int64_t{0}, int64_t{0});
      }
      case int64_t{145}:
      {
        return std::make_tuple(xav_bitm(xav_i3(ins)), xav_bitm(xav_i2(ins)), int64_t{0}, int64_t{0});
      }
      case int64_t{148}:
      {
        return std::make_tuple((xav_bitm(xav_i2(ins)) | xav_bitm(xav_i3(ins))), xav_bitm(xav_i1(ins)), int64_t{0}, int64_t{0});
      }
      default: break;
    }
  }
  return xav_inst_rw_masks(ins);
}

/// Memory access classification extending xav-mem-access-info for R5 opcodes 142..144 with direct hot-op fast paths.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xav_amir_mem_info(auto ins) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{0}:
      case int64_t{1}:
      case int64_t{4}:
      case int64_t{5}:
      case int64_t{6}:
      case int64_t{7}:
      case int64_t{8}:
      case int64_t{9}:
      case int64_t{10}:
      case int64_t{11}:
      case int64_t{12}:
      case int64_t{13}:
      case int64_t{14}:
      case int64_t{15}:
      case int64_t{16}:
      case int64_t{18}:
      case int64_t{19}:
      case int64_t{20}:
      case int64_t{21}:
      case int64_t{22}:
      case int64_t{23}:
      case int64_t{24}:
      case int64_t{25}:
      case int64_t{26}:
      case int64_t{27}:
      case int64_t{28}:
      case int64_t{263}:
      case int64_t{266}:
      case int64_t{267}:
      case int64_t{31}:
      case int64_t{32}:
      case int64_t{33}:
      case int64_t{34}:
      case int64_t{35}:
      case int64_t{36}:
      case int64_t{37}:
      case int64_t{70}:
      case int64_t{71}:
      case int64_t{75}:
      case int64_t{76}:
      case int64_t{77}:
      case int64_t{140}:
      case int64_t{141}:
      case int64_t{145}:
      case int64_t{148}:
      case int64_t{150}:
      case int64_t{163}:
      case int64_t{186}:
      case int64_t{191}:
      {
        return std::make_tuple(int64_t{0}, int64_t{0}, int64_t{0}, int64_t{0});
      }
      case int64_t{2}:
      {
        return std::make_tuple(int64_t{1}, xav_i2(ins), xav_i3(ins), int64_t{8});
      }
      case int64_t{3}:
      case int64_t{142}:
      {
        return std::make_tuple(int64_t{3}, xav_i1(ins), xav_i2(ins), int64_t{8});
      }
      case int64_t{143}:
      case int64_t{245}:
      {
        return std::make_tuple(int64_t{1}, xav_i2(ins), xav_i3(ins), int64_t{2});
      }
      case int64_t{144}:
      {
        return std::make_tuple(int64_t{4}, xav_i1(ins), xav_i2(ins), int64_t{2});
      }
      default: break;
    }
  }
  return xav_mem_access_info(ins);
}

/// AIR MIR abstract state (14-element flat vector for O(1) indexed access):
///   0: rsp           (int <= 0, multiple of 8)
///   1: nslots        (int >= 0 from prologue push-i)
///   2: flags         (bit 0=framed, 1=has-pushi, 2=rbp-saved, 3=rbx-saved, 4=r14-saved, 5=r15-saved,
///                     6=rbx-dirty, 7=r14-dirty, 8=r15-dirty, 9=in-gc-pro, 10=running-count frame: prologue
///                     header below meta-ngc, count stores (142 rbp -8 c) before safepoints, see xa-be-x64-gcd;
///                     11=r9-catch-ptr: r9 holds a checked non-null catch-frame pointer from gs:[208];
///                     12=mv-marker-ok: gs:[224]==rsp proven; 13=r11-mv-cnt: r11==gs:[216] while bit 12 set;
///                     14=mv-regs-clean: rdx/rcx/r8 untouched since user call or catch-handler entry)
///   3: alloc-mask    (16-bit mask of GPRs holding fresh heap ptrs from r12/rt_alloc or r12+8k)
///   4: r12-bump      (16-bit mask of GPRs holding r12+8k / alloc+8k)
///   5: vk            (32-bit packed value-kind: 0=uninit, 1=tagged, 2=raw, 3=any)
///   6: raw-slots     (packed rbp-off -> t|'alloc|'nfx|'nfx-nil|'fx|'uninit|'clob|'adr slot tags, xav-rs-get / xav-rs-put)
///   7: saved-offs    (nil when empty, or 5-element i64 vec [o3 o12 o13 o14 o15], 0 = absent)
///   8: aux           (60-bit packed provenance masks: bits 0..15 = hdr-mask, bits 16..31 = fx-mask, bits 32..47 = untag-mask,
///                     bits 48..59 = dec-mask of rax..r11, xav-amir-dec-has-p)
///   9: nfx           (60-bit packed word: bits 0..15 MAY non-fixnum GPR mask [fxor], bits 16..31 MUST constant-7 GPR
///                     mask `nilm` [fxand], bits 32..59 MUST constant-7 frame-slot mask `nilsm` [-16..-232] [fxand])
///  10: fp-map        (HAMT map of GPR -> entry_rsp-relative i64 offset or 'raw for rbp/rsp-derived pointer copies;
///                     keys 16..31 hold the catch-record provenance of GPR key-16, see xav-fpm-tc-kind; keys 32..34
///                     the catch-chain facts, xav-fpm-drop-catch-facts; key 35 the catch stack, xav-amir-cstack-step;
///                     keys 36 and 37 the local-code-label and exact-label-address GPR masks, xav-amir-llbl-step;
///                     keys 38 and 39 no-heap-regs metadata/state, key 40 the function's allocated but unwritten stack
///                     bytes, xav-fpm-us; never holds ubnds or slot-13 `cd`/R2-03 fields)
///  11: ubnds         (HAMT map of GPR 0..15 -> exclusive unsigned upper bound u > 0)
///  12: um            (16-bit bitmask of GPRs present in ubnds)
///  13: cd            (57-bit packed call-clobber & R2-03 word, kept out of fp-map so P3's empty-fpm fast paths survive:
///                     bits 0..15 call-clobbered dead GPR mask, 16..19 multi-value publication word `count | 8*bad`,
///                     bit 20 sticky 'clob-spill marker, bits 21..36 R2-03 extra address-provenance GPR mask (`adr`),
///                     bits 37..52 known non-nil non-fixnum GPR mask (`ptr60`), bit 53 sticky XMM taint (`k57`),
///                     bit 54 sticky `xpc_*` counter taint (`k58`), bit 55 sticky writable-TC-word taint (`k59`),
///                     bit 56 function-constant `need-ptr60` gate enabling `ptr60` / `'nfx-nil` refinement)
///  14..17: cfa, cfb, cfm, cfe (closure CFI provenance, closure-environment identity and sandbox fuel facts, Section
///                     9d in xa_irv_mir_policy.aln): built fail-closed here (every GPR forged and static-derived, no guard,
///                     code-word, entry, environment or fuel proof, every frame and TC word forged) and set exactly by
///                     xav-amir-mk-stf after each instruction.
[[nodiscard]] XaiAmirSt xav_amir_mk_st(int64_t rsp, int64_t nslots, int64_t flags, int64_t amask, int64_t r12b, int64_t vk, XaiRslotsMap rslots, auto soffs, int64_t aux, int64_t nfx, XaiFpMap fpm, XaiIntIntMap ubnds, int64_t um, int64_t cd) {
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
    cd,
    int64_t{4294967295LL},
    int64_t{0},
    al_sym("all"),
    int64_t{0},
  };
}

/// Call-clobbered dead GPR mask (bits 0..15) of a packed state slot-13 word (xav-amir-mk-st).
// macro
[[nodiscard]] AlVal xav_cd_dead(auto cd) {
  return al_quasiquote(sexp(al_sym("fxand"), al_unquote(cd), int64_t{65535}));
}

/// Multi-value publication word `count | 8*bad` (bits 16..19) of a packed state slot-13 word.
// macro
[[nodiscard]] AlVal xav_cd_mv(auto cd) {
  return al_quasiquote(sexp(al_sym("fxand"), sexp(al_sym("fxshr"), al_unquote(cd), int64_t{16}), int64_t{15}));
}

/// Pack a state slot-13 word from its dead GPR mask, multi-value publication word, sticky `'clob`-spill bit 20, R2-03 bits 21..56, and bt-rr CF-only bit 57.
[[nodiscard]] int64_t xav_cd_pack(int64_t dead, int64_t mv, int64_t hi) {
  return (dead | (al_shl(mv, int64_t{16}) | (hi & int64_t{288230376150663168LL})));
}

/// Join two slot-13 words at a CFG merge: dead masks, spill bit, and R2-03 `adr`/`ptr60`/taint bits unite, while
/// multi-value publication words keep the larger proven count (more registers checked at `ret`) and either bad flag.
[[nodiscard]] int64_t xav_cd_join(int64_t a, int64_t b) {
  if (a == b) {
    return a;
  } else {
    const auto ma = xav_cd_mv(a);
    const auto mb = xav_cd_mv(b);
    const auto ka = (ma & int64_t{7});
    const auto kb = (mb & int64_t{7});
    const auto mv = (al_if((ka > kb), [&]() { return ka; }, [&]() { return kb; }) | ((ma | mb) & int64_t{8}));
    return xav_cd_pack((xav_cd_dead(a) | xav_cd_dead(b)), mv, (a | b));
  }
}

/// Test whether register `r` is marked as holding a loaded heap-object header word in packed provenance mask `aux`.
[[nodiscard]] bool xav_amir_hdr_has_p(int64_t aux, int64_t r) {
  return (!((aux & xav_bit(r)) == int64_t{0}));
}

/// Test whether register `r` is proven to hold a fixnum (low 3 bits zero) in packed provenance mask `aux`.
[[nodiscard]] bool xav_amir_fx_has_p(int64_t aux, int64_t r) {
  return (!((al_shr(aux, int64_t{16}) & xav_bit(r)) == int64_t{0}));
}

/// Test whether register `r` holds a proven untagged heap-object header pointer (`obj - 5|-2|-1`) in packed provenance mask `aux`.
[[nodiscard]] bool xav_amir_untag_has_p(int64_t aux, int64_t r) {
  return (!((al_shr(aux, int64_t{32}) & xav_bit(r)) == int64_t{0}));
}

/// Test whether register `r` (rax..r11 only) holds a decoded fixnum in packed provenance mask `aux` (bits 48..59): the
/// `sar r, 3` of a fixnum candidate (xav-amir-fx-cand-p), or a `mov` copy of one, not rewritten since.
[[nodiscard]] bool xav_amir_dec_has_p(int64_t aux, int64_t r) {
  return ((r < int64_t{12}) && (!((al_shr(aux, int64_t{48}) & xav_bit(r)) == int64_t{0})));
}

/// True when GPR `r` holds a tagged or any (1/3) word not known to be a non-fixnum (nfx): the operand the legacy
/// `sar d, 3; imul d, s` fixnum-product idiom (xav-update-vkind) trusts to be a fixnum.
[[nodiscard]] bool xav_amir_fx_cand_p(int64_t vk, int64_t nfx, int64_t r) {
  const auto k = xav_vk_get(vk, r);
  return (((k == int64_t{1}) || (k == int64_t{3})) && (!(al_truthy(xav_nfx_p(nfx, r)))));
}

/// True when `imul d, s` multiplies a decoded fixnum (xav-amir-dec-has-p) by a fixnum candidate: the product of the
/// legacy idiom, now also when the decoded operand was copied or other instructions ran between the `sar` and `imul`.
[[nodiscard]] bool xav_amir_dec_prod_p(int64_t aux, int64_t vk, int64_t nfx, int64_t d, int64_t s) {
  return ((xav_amir_dec_has_p(aux, d) && xav_amir_fx_cand_p(vk, nfx, s)) ||
    (xav_amir_dec_has_p(aux, s) && xav_amir_fx_cand_p(vk, nfx, d)));
}

/// Decoded-fixnum mask (rax..r11 as bits 0..11) after `ins`: every register it writes loses its bit, then a
/// `sar r, 3` of a fixnum candidate sets r and a `mov d, s` copies s's bit to d (`notw`: the unwritten GPRs).
[[nodiscard]] int64_t xav_amir_step_dec(std::vector<AlVal> ins, int64_t aux, int64_t vk, int64_t nfx, int64_t notw) {
  const auto op = al_head(ins);
  const auto d0 = (al_shr(aux, int64_t{48}) & (notw & int64_t{4095}));
  const auto r = al_if(((op == int64_t{36}) || (op == int64_t{1})), [&]() { return xav_i1(ins); }, [&]() { return int64_t{-1}; });
  if ((!al_truthy(fixnump(r))) || (r < int64_t{0}) || (r >= int64_t{12})) {
    return d0;
  } else if (op == int64_t{36}) {
    if (al_equal(xav_i2(ins), int64_t{3}) && xav_amir_fx_cand_p(vk, nfx, r)) {
      return (d0 | xav_bit(r));
    } else {
      return d0;
    }
  } else if (al_truthy(fixnump(xav_i2(ins))) && xav_amir_dec_has_p(aux, xav_i2(ins))) {
    return (d0 | xav_bit(r));
  } else {
    return d0;
  }
}

/// Pack 16-bit header-word (`hdr`), proven-fixnum (`fx`), and untagged header-pointer (`untag`) masks into one 48-bit `aux` word.
[[nodiscard]] int64_t xav_amir_pack_aux(int64_t hdr, int64_t fx, int64_t untag) {
  return ((hdr & int64_t{65535}) | (al_shl((fx & int64_t{65535}), int64_t{16}) | al_shl((untag & int64_t{65535}), int64_t{32})));
}

/// Check whether register `r` is a valid tagged heap-object pointer base for header untagging: tagged (1) or any (3)
/// kind (raw-classified non-heap words, see xav-amir-raw-load-p, never qualify) and not a stack, nursery or limit
/// register, a fresh allocation, a proven fixnum, a proven constant 7 (`nilm`), a loaded header word or an already-untagged header pointer (R2-03).
[[nodiscard]] bool xav_amir_tag_ptr_base_p(int64_t r, int64_t vk, int64_t amask, int64_t aux, int64_t nfx) {
  const auto k = xav_vk_get(vk, r);
  return ((!(r == int64_t{4})) &&
    (!(r == int64_t{5})) &&
    (!(r == int64_t{12})) &&
    (!(r == int64_t{13})) &&
    ((amask & xav_bit(r)) == int64_t{0}) &&
    ((k == int64_t{1}) || (k == int64_t{3})) &&
    (!(xav_amir_hdr_has_p(aux, r))) &&
    (!(xav_amir_untag_has_p(aux, r))) &&
    (!(xav_amir_fx_has_p(aux, r))) &&
    (!(al_truthy(xav_nilm_p(nfx, r)))));
}

/// Update packed header-word (`hdr`), proven-fixnum (`fx`), untagged header-pointer (`untag`), and decoded-fixnum (`dec`,
/// xav-amir-step-dec) register provenance masks across one MIR instruction to soundly allow fixnum math while blocking tag laundering.
[[nodiscard]] int64_t xav_amir_step_aux(std::vector<AlVal> ins, auto prev_ins, int64_t prev_aux, XaiAmirSt st, int64_t wmask) {
  const auto op = al_head(ins);
  const auto amask = al_at_c<3>(st);
  const auto vk = al_at_c<5>(st);
  const auto aux = al_at_c<8>(st);
  const auto nfx = al_at_c<9>(st);
  const auto fpm = al_at_c<10>(st);
  const auto cd = al_at_c<13>(st);
  const auto notw = ((wmask ^ int64_t{65535}) & int64_t{65535});
  const auto h0 = (aux & notw);
  const auto fx0 = (al_shr(aux, int64_t{16}) & notw);
  const auto u0 = (al_shr(aux, int64_t{32}) & notw);
  const auto h1 = [&]() -> AlVal {
    if ((op == int64_t{2}) &&
      ((xav_i3(ins) == int64_t{-5}) ||
        (xav_i3(ins) == int64_t{-2}) ||
        (xav_i3(ins) == int64_t{-1})) &&
      xav_amir_tag_ptr_base_p(xav_i2(ins), vk, amask, aux, nfx)) {
      return (h0 | xav_bitm(xav_i1(ins)));
    } else if ((op == int64_t{2}) &&
      (xav_i3(ins) == int64_t{0}) &&
      xav_amir_untag_has_p(aux, xav_i2(ins))) {
      return (h0 | xav_bitm(xav_i1(ins)));
    } else if ((op == int64_t{1}) && xav_amir_hdr_has_p(aux, xav_i2(ins))) {
      return (h0 | xav_bitm(xav_i1(ins)));
    } else {
      return h0;
    }
  }();
  const auto u1 = [&]() -> AlVal {
    if ((op == int64_t{11}) &&
      ((xav_i2(ins) == int64_t{-5}) ||
        (xav_i2(ins) == int64_t{-2}) ||
        (xav_i2(ins) == int64_t{-1})) &&
      xav_amir_tag_ptr_base_p(xav_i1(ins), vk, amask, aux, nfx)) {
      return (u0 | xav_bitm(xav_i1(ins)));
    } else if ((op == int64_t{12}) &&
      ((xav_i2(ins) == int64_t{5}) || (xav_i2(ins) == int64_t{2}) || (xav_i2(ins) == int64_t{1})) &&
      xav_amir_tag_ptr_base_p(xav_i1(ins), vk, amask, aux, nfx)) {
      return (u0 | xav_bitm(xav_i1(ins)));
    } else if ((op == int64_t{14}) &&
      ((xav_i3(ins) == int64_t{-5}) ||
        (xav_i3(ins) == int64_t{-2}) ||
        (xav_i3(ins) == int64_t{-1})) &&
      xav_amir_tag_ptr_base_p(xav_i2(ins), vk, amask, aux, nfx)) {
      return (u0 | xav_bitm(xav_i1(ins)));
    } else if ((op == int64_t{1}) && xav_amir_untag_has_p(aux, xav_i2(ins))) {
      return (u0 | xav_bitm(xav_i1(ins)));
    } else {
      return u0;
    }
  }();
  const auto fx1 = [&]() -> AlVal {
    if ((op == int64_t{34}) &&
      (((xav_i2(ins) & int64_t{63}) >= int64_t{3}) || xav_amir_fx_has_p(aux, xav_i1(ins))) &&
      (!(al_truthy(xav_amir_adr_reg_p(xav_i1(ins), amask, aux, fpm, cd))))) {
      return (fx0 | xav_bitm(xav_i1(ins)));
    } else if ((op == int64_t{4}) && al_equal(al_mod(xav_i2(ins), int64_t{8}), int64_t{0})) {
      return (fx0 | xav_bitm(xav_i1(ins)));
    } else if ((op == int64_t{31}) &&
      ((xav_i2(ins) & int64_t{7}) == int64_t{0}) &&
      (al_equal(xav_i2(ins), int64_t{0}) ||
        ((!(al_truthy(xav_amir_nfx_ptr_p(nfx, cd, xav_i1(ins))))) &&
          (!(al_truthy(xav_amir_adr_reg_p(xav_i1(ins), amask, aux, fpm, cd))))))) {
      return (fx0 | xav_bitm(xav_i1(ins)));
    } else if (((op == int64_t{24}) || (op == int64_t{27}) || (op == int64_t{163})) &&
      (xav_i1(ins) == xav_i2(ins))) {
      return (fx0 | xav_bitm(xav_i1(ins)));
    } else if ((op == int64_t{77}) &&
      (al_equal(al_mod(xav_i3(ins), int64_t{8}), int64_t{0}) ||
        xav_amir_fx_has_p(aux, xav_i2(ins))) &&
      (!(al_truthy(xav_amir_adr_reg_p(xav_i2(ins), amask, aux, fpm, cd))))) {
      return (fx0 | xav_bitm(xav_i1(ins)));
    } else if ((op == int64_t{1}) && xav_amir_fx_has_p(aux, xav_i2(ins))) {
      return (fx0 | xav_bitm(xav_i1(ins)));
    } else if ((op == int64_t{37}) &&
      (!(al_truthy(xav_amir_adr_reg_p(xav_i1(ins), amask, aux, fpm, cd)))) &&
      (!(al_truthy(xav_amir_adr_reg_p(xav_i2(ins), amask, aux, fpm, cd)))) &&
      (xav_amir_fx_has_p(aux, xav_i1(ins)) || xav_amir_fx_has_p(aux, xav_i2(ins)))) {
      return (fx0 | xav_bitm(xav_i1(ins)));
    } else if ((op == int64_t{26}) &&
      (!(al_truthy(xav_amir_nfx_ptr_p(nfx, cd, xav_i1(ins))))) &&
      (!(al_truthy(xav_amir_nfx_ptr_p(nfx, cd, xav_i2(ins))))) &&
      (!(al_truthy(xav_amir_adr_reg_p(xav_i1(ins), amask, aux, fpm, cd)))) &&
      (!(al_truthy(xav_amir_adr_reg_p(xav_i2(ins), amask, aux, fpm, cd)))) &&
      (xav_amir_fx_has_p(aux, xav_i1(ins)) || xav_amir_fx_has_p(aux, xav_i2(ins)))) {
      return (fx0 | xav_bitm(xav_i1(ins)));
    } else if (((op == int64_t{23}) || (op == int64_t{24}) || (op == int64_t{25}) || (op == int64_t{27})) &&
      xav_amir_fx_has_p(aux, xav_i1(ins)) &&
      xav_amir_fx_has_p(aux, xav_i2(ins))) {
      return (fx0 | xav_bitm(xav_i1(ins)));
    } else if (((op == int64_t{11}) || (op == int64_t{12})) &&
      ((xav_i2(ins) & int64_t{7}) == int64_t{0}) &&
      xav_amir_fx_has_p(aux, xav_i1(ins))) {
      return (fx0 | xav_bitm(xav_i1(ins)));
    } else if ((op == int64_t{14}) &&
      ((xav_i3(ins) & int64_t{7}) == int64_t{0}) &&
      xav_amir_fx_has_p(aux, xav_i2(ins))) {
      return (fx0 | xav_bitm(xav_i1(ins)));
    } else if ((op == int64_t{148}) &&
      ((xav_i5(ins) & int64_t{7}) == int64_t{0}) &&
      xav_amir_fx_has_p(aux, xav_i2(ins)) &&
      (((xav_i4(ins) == int64_t{3}) &&
          (!(al_truthy(xav_amir_adr_reg_p(xav_i3(ins), amask, aux, fpm, cd))))) ||
        xav_amir_fx_has_p(aux, xav_i3(ins)))) {
      return (fx0 | xav_bitm(xav_i1(ins)));
    } else if ((op == int64_t{12}) &&
      (xav_i2(ins) == int64_t{8}) &&
      (!al_is_null(prev_ins)) &&
      (al_head(prev_ins) == int64_t{35}) &&
      (xav_i1(prev_ins) == xav_i1(ins)) &&
      (xav_i2(prev_ins) == int64_t{8}) &&
      xav_amir_hdr_has_p(prev_aux, xav_i1(ins))) {
      return (fx0 | xav_bitm(xav_i1(ins)));
    } else if ((op == int64_t{14}) &&
      (xav_i3(ins) == int64_t{-8}) &&
      (!al_is_null(prev_ins)) &&
      (al_head(prev_ins) == int64_t{35}) &&
      (xav_i1(prev_ins) == xav_i2(ins)) &&
      (xav_i2(prev_ins) == int64_t{8}) &&
      xav_amir_hdr_has_p(prev_aux, xav_i2(ins))) {
      return (fx0 | xav_bitm(xav_i1(ins)));
    } else {
      return fx0;
    }
  }();
  return (xav_amir_pack_aux(h1, fx1, u1) | al_shl(xav_amir_step_dec(ins, aux, vk, nfx, notw), int64_t{48}));
}

/// Proven-fixnum provenance through the frame: an 8-byte `mov-rm` reload of an aligned slot tagged 'fx (last written
/// with a proven fixnum, see the AIR mov-mr rule) sets the destination's `fx` bit in packed provenance mask `aux`.
[[nodiscard]] int64_t xav_amir_fx_slot_load(int64_t aux, std::vector<AlVal> ins, int64_t rsp, bool framed, XaiRslotsMap rslots, XaiFpMap fpm) {
  if ((!framed) || (!(al_head(ins) == int64_t{2})) || al_eq(rslots, int64_t{0})) {
    return aux;
  } else {
    const auto be = xav_fp_base_ea(xav_i2(ins), rsp, framed, fpm);
    if (!al_is_int(be)) {
      return aux;
    } else {
      const auto roff = al_fx_add(al_fx_add(be, xav_i3(ins)), int64_t{8});
      if (((roff & int64_t{7}) == int64_t{0}) && al_eq(xav_rs_get(rslots, roff), al_sym("fx"))) {
        return (aux | al_shl(xav_bitm(xav_i1(ins)), int64_t{16}));
      } else {
        return aux;
      }
    }
  }
}

/// Map a callee-saved root register (`rbx`=3, `r14`=14, `r15`=15) to its saved-status bit in the MIR abstract state flags.
[[nodiscard]] int64_t xav_amir_cs_saved_bit(int64_t r) {
  const auto xar_case_k = r;
  switch (al_int(xar_case_k)) {
    case int64_t{3}:
    {
      return int64_t{8};
    }
    case int64_t{14}:
    {
      return int64_t{16};
    }
    case int64_t{15}:
    {
      return int64_t{32};
    }
    default: {
      return int64_t{0};
    }
  }
}

/// Map a callee-saved root register (`rbx`=3, `r14`=14, `r15`=15) to its dirty-status bit in the MIR abstract state flags.
[[nodiscard]] int64_t xav_amir_cs_dirty_bit(int64_t r) {
  const auto xar_case_k = r;
  switch (al_int(xar_case_k)) {
    case int64_t{3}:
    {
      return int64_t{64};
    }
    case int64_t{14}:
    {
      return int64_t{128};
    }
    case int64_t{15}:
    {
      return int64_t{256};
    }
    default: {
      return int64_t{0};
    }
  }
}

/// Expected negative rbp save offset for `r12` or `r13` declared by `fpm` key 38 (`nhr-meta`), or `0` when undeclared.
[[nodiscard]] int64_t xav_amir_nhr_exp_off(XaiFpMap fpm, int64_t r) {
  if (al_len(fpm) == int64_t{0}) {
    return int64_t{0};
  } else {
    const auto meta = al_map_get_or(fpm, int64_t{38}, int64_t{0});
    const auto q = [&]() -> AlVal {
      if (r == int64_t{12}) {
        return (al_shr(meta, int64_t{4}) & int64_t{15});
      } else if (r == int64_t{13}) {
        return (meta & int64_t{15});
      } else {
        return int64_t{0};
      }
    }();
    if (q == int64_t{0}) {
      return int64_t{0};
    } else {
      return al_fx_sub(int64_t{0}, al_shl(q, int64_t{3}));
    }
  }
}

/// True when `r12` (`r=12`) or `r13` (`r=13`) has been saved into its declared no-heap-regs frame slot.
[[nodiscard]] bool xav_amir_nhr_saved_p(XaiFpMap fpm, int64_t r) {
  return ((al_len(fpm) > int64_t{0}) &&
    (!((al_map_get_or(fpm, int64_t{39}, int64_t{0}) & ((r == int64_t{12}) ? int64_t{1} : int64_t{2})) == int64_t{0})));
}

/// True when either `r12` or `r13` is currently dirty (written since save and not yet restored).
[[nodiscard]] bool xav_amir_nhr_dirty_p(XaiFpMap fpm) {
  return ((al_len(fpm) > int64_t{0}) &&
    (!((al_map_get_or(fpm, int64_t{39}, int64_t{0}) & int64_t{12}) == int64_t{0})));
}

/// True when `r` (`12` or `13`) is currently dirty in `fpm` key 39.
[[nodiscard]] bool xav_amir_nhr_reg_dirty_p(XaiFpMap fpm, int64_t r) {
  return ((al_len(fpm) > int64_t{0}) &&
    (!((al_map_get_or(fpm, int64_t{39}, int64_t{0}) & ((r == int64_t{12}) ? int64_t{4} : int64_t{8})) == int64_t{0})));
}

/// True when `r` (`12` or `13`) may still hold bits of the caller's heap register on some path: set by its save and by
/// a reload from its save slot, kept by a partial 8-bit `setcc` write (bits 8..63 stay the caller's), cleared by a full
/// 64-bit write (`(141 r)` zext included) and unioned at joins (xav-fpm-merge ORs key 39), so a branch that skips the
/// write still blocks the read after the join.
[[nodiscard]] bool xav_amir_nhr_reg_partial_p(XaiFpMap fpm, int64_t r) {
  return ((al_len(fpm) > int64_t{0}) &&
    (!((al_map_get_or(fpm, int64_t{39}, int64_t{0}) & ((r == int64_t{12}) ? int64_t{16} : int64_t{32})) == int64_t{0})));
}

/// True when `fpm` declares an `r12` or `r13` no-heap-regs save slot (`fpm` key 38) that has not yet been saved.
[[nodiscard]] bool xav_amir_nhr_unsaved_decl_p(XaiFpMap fpm) {
  return ((al_len(fpm) > int64_t{0}) &&
    al_has(fpm, int64_t{38}) &&
    (((!(xav_amir_nhr_exp_off(fpm, int64_t{12}) == int64_t{0})) &&
        (!(xav_amir_nhr_saved_p(fpm, int64_t{12})))) ||
      ((!(xav_amir_nhr_exp_off(fpm, int64_t{13}) == int64_t{0})) &&
        (!(xav_amir_nhr_saved_p(fpm, int64_t{13}))))));
}

/// True when runtime symbol `tgt` is proven non-allocating and free of `r12`/`r13` reads/writes.
[[nodiscard]] bool xav_amir_rt_nhr_safe_p(std::string tgt, XaiStrSet strict_noalloc) {
  return ((al_len(tgt) >= int64_t{3}) &&
    al_string_eq_at(tgt, int64_t{0}, "rt_") &&
    al_has(strict_noalloc, tgt) &&
    (!(al_equal(tgt, "rt_rem_slot"))) &&
    (!(al_equal(tgt, "rt_w1d_in_nursery"))) &&
    (!(al_equal(tgt, "rt_w1d_vec_writable"))) &&
    (!(al_equal(tgt, "rt_x64_wr_slow"))) &&
    (!(al_equal(tgt, "rt_w1d_hash_seed"))) &&
    (!(al_string_eq_at(tgt, int64_t{0}, "rt_arena_"))));
}

/// Collect local label definitions `(0 lbl)` of one MIR function into a lookup map.
// local
[[nodiscard]] XaiStrSet xav_amir_nhr_local_lbls(std::vector<AlVal> insts, XaiStrSet m) {
  if (al_list_empty(insts)) {
    return m;
  } else {
    const auto ins = al_head(insts);
    return xav_amir_nhr_local_lbls(
      al_tail(insts),
      al_if((al_is_pair(ins) && (al_head(ins) == int64_t{0})), [&]() { return al_put(m, xav_lbl_key(al_nth(int64_t{1}, ins)), true); }, [&]() { return m; })
    );
  }
}

/// Explicit audited allow-list of strictly non-returning pure hardware/bounds fatal traps: every routine in this list
/// tailcalls `rt_fatal_str` (`src/xa_air_rt_core.aln` / `src/xa_air_rt_w2_sb_iso.aln`), which unconditionally calls
/// `exit_group(1)` (uncatchable) when `tc.sandbox == 0` and `act_catch == 0` (guaranteed in closed-world `--strict-unpriv`
/// no-TC dumps where `xav-amir-dump-no-tc-p` holds) and never resumes any caller on Tier-A unwinds either. Compact
/// unframed `push r12/r13` callers are gated strictly to closed-world no-TC dumps (`closed-fatal-ok`).
[[nodiscard]] bool xav_amir_ipra_noreturn_p(std::string tgt) {
  return (al_equal(tgt, "rt_prim_oob") ||
    al_equal(tgt, "rt_prim_oob_val") ||
    al_equal(tgt, "rt_div_zero") ||
    al_equal(tgt, "rt_gc_oom") ||
    al_equal(tgt, "rt_fatal") ||
    al_equal(tgt, "rt_fatal_str") ||
    al_equal(tgt, "rt_err_pair") ||
    al_equal(tgt, "rt_err_pair_val") ||
    al_equal(tgt, "rt_err_not_num") ||
    al_equal(tgt, "rt_err_not_num_val") ||
    al_equal(tgt, "rt_err_not_str") ||
    al_equal(tgt, "rt_err_not_str_val") ||
    al_equal(tgt, "rt_err_not_vec") ||
    al_equal(tgt, "rt_err_arity") ||
    al_equal(tgt, "rt_err_notfn") ||
    al_equal(tgt, "rt_err_type") ||
    al_equal(tgt, "rt_err_type_val") ||
    al_equal(tgt, "rt_err_i64raw_ovf") ||
    al_equal(tgt, "rt_err_not_map") ||
    al_equal(tgt, "rt_err_not_slice") ||
    al_equal(tgt, "rt_err_i32_rng") ||
    al_equal(tgt, "rt_err_u8_rng") ||
    al_equal(tgt, "rt_err_depth"));
}

/// Explicit audited allow-list of strictly non-returning `rt_fatal_str`-backed traps (which always call
/// `rt_restore_heap_regs` before any unwind or exit; excludes `rt_unwind_return`, `rt_b_error*`, `rt_sb_do_longjmp`,
/// `rt_sb_unwind*`, `rt_err_user`, and returning helpers like `rt_err_i64_msg`).
[[nodiscard]] bool xav_amir_nhr_fatal_trap_p(std::string tgt) {
  return (xav_amir_ipra_noreturn_p(tgt) ||
    al_equal(tgt, "rt_sb_stack_err") ||
    al_equal(tgt, "rt_sandbox_fuel_err") ||
    al_equal(tgt, "rt_sandbox_stack_err") ||
    al_equal(tgt, "rt_sandbox_mem_err") ||
    al_equal(tgt, "rt_sb_cap_err") ||
    al_equal(tgt, "rt_err_str_big") ||
    al_equal(tgt, "rt_err_str_big_val") ||
    al_equal(tgt, "rt_err_i64_val") ||
    al_equal(tgt, "rt_err_expects") ||
    al_equal(tgt, "rt_err_arity_clo") ||
    al_equal(tgt, "rt_err_len_type") ||
    al_equal(tgt, "rt_err_vsz") ||
    al_equal(tgt, "rt_err_not_f64") ||
    al_equal(tgt, "rt_err_not_i64v") ||
    al_equal(tgt, "rt_err_not_f64v") ||
    al_equal(tgt, "rt_err_not_f32v") ||
    al_equal(tgt, "rt_err_not_i32v") ||
    al_equal(tgt, "rt_err_not_u8v") ||
    al_equal(tgt, "rt_err_f32add_len") ||
    al_equal(tgt, "rt_err_i32add_len") ||
    al_equal(tgt, "rt_err_nul") ||
    al_equal(tgt, "rt_err_io") ||
    al_equal(tgt, "rt_err_f64_int") ||
    al_equal(tgt, "rt_err_arena_depth") ||
    al_equal(tgt, "rt_err_catch_depth") ||
    al_equal(tgt, "rt_bad_ret") ||
    al_equal(tgt, "rt_type_err") ||
    al_equal(tgt, "rt_fx_ovf") ||
    al_equal(tgt, "rt_oob_err") ||
    al_equal(tgt, "rt_cap_err") ||
    al_equal(tgt, "rt_contract_err") ||
    al_equal(tgt, "rt_io_err") ||
    al_equal(tgt, "rt_oom") ||
    al_equal(tgt, "rt_bytes_notstr"));
}

/// True when every target label string in `tgts` is a defined local label in `l2b`.
// local
[[nodiscard]] bool xav_amir_jtbl_tgts_local_p(auto tgts, auto l2b) {
  if (al_is_null(tgts)) {
    return true;
  } else if ((!al_is_pair(tgts)) ||
    (!al_is_str(al_head(tgts))) ||
    (!(al_has(l2b, xav_lbl_key(al_head(tgts)))))) {
    return false;
  } else {
    return xav_amir_jtbl_tgts_local_p(al_tail(tgts), l2b);
  }
}

/// True when jump-table `tlbl` (in this unit's `xjtbl_` namespace) appears in function metadata `jtbls` and every
/// target label in that table is a local label in `l2b`.
[[nodiscard]] bool xav_amir_jtbl_meta_local_p(auto jtbls, auto tlbl, auto l2b) {
  if ((!al_is_str(tlbl)) ||
    (!(al_string_eq_at(tlbl, int64_t{0}, "xjtbl_"))) ||
    (!al_is_pair(jtbls))) {
    return false;
  } else if (al_is_pair(al_head(jtbls)) && al_equal(al_head(al_head(jtbls)), tlbl)) {
    return (al_is_pair(al_tail(al_head(jtbls))) &&
      xav_amir_jtbl_tgts_local_p(al_tail(al_head(jtbls)), l2b));
  } else {
    return xav_amir_jtbl_meta_local_p(al_tail(jtbls), tlbl, l2b);
  }
}

/// Exact 2-element instruction predicate `(op a1)` for frame prologue matching.
// local
[[nodiscard]] bool xav_amir_ins2_p(auto ins, int64_t op, auto a1) {
  return (al_is_pair(ins) &&
    (al_head(ins) == op) &&
    al_is_pair(al_tail(ins)) &&
    al_equal(al_nth(int64_t{1}, ins), a1) &&
    al_is_null(al_tail(al_tail(ins))));
}

/// Exact 3-element instruction predicate `(op a1 a2)` for frame prologue matching.
// local
[[nodiscard]] bool xav_amir_ins3_p(auto ins, int64_t op, auto a1, auto a2) {
  return (al_is_pair(ins) &&
    (al_head(ins) == op) &&
    al_is_pair(al_tail(ins)) &&
    al_is_pair(al_tail(al_tail(ins))) &&
    al_equal(al_nth(int64_t{1}, ins), a1) &&
    al_equal(al_nth(int64_t{2}, ins), a2) &&
    al_is_null(al_tail(al_tail(al_tail(ins)))));
}

/// Payload bits (OR of every `(q12<<4)|q13`) of the valid framed `0x5A5A5A__` NHR headers that the frame prologues
/// `push rbp; mov rbp, rsp; push-i imm` of `insts` push, wherever they sit: at entry, behind the entry stack and fuel
/// guards, after a shrink-wrapped prefix of argument checks and early exits (xa-be-x64-shrink-wrap-ex) or on a cold-call
/// bridge (xa-be-x64-cold-call-wrap); 0 when there is none. Each header still binds only its own frame on its own paths:
/// fpm key 38 is set only by a header pushed in prologue position (xav-amir-step-pushi-pro), and the path-sensitive
/// step checks refuse every heap-register use outside such a frame.
// local
[[nodiscard]] int64_t xav_amir_nhr_pro_hdr(std::vector<AlVal> insts) {
  return xav_amir_nhr_pro_hdr_loop(insts, int64_t{0});
}

/// Loop of xav-amir-nhr-pro-hdr over every 3-instruction window of `insts`, OR-ing header payloads into `acc`.
// local
[[nodiscard]] int64_t xav_amir_nhr_pro_hdr_loop(std::vector<AlVal> insts, int64_t acc) {
  if (!(al_is_pair(insts) && al_is_pair(al_tail(insts)) && al_is_pair(al_tail(al_tail(insts))))) {
    return acc;
  } else {
    const auto i2 = al_head(al_tail(al_tail(insts)));
    return xav_amir_nhr_pro_hdr_loop(
      al_tail(insts),
      [&]() -> AlVal {
        if (xav_amir_ins2_p(al_head(insts), int64_t{18}, int64_t{5}) &&
          xav_amir_ins3_p(al_head(al_tail(insts)), int64_t{1}, int64_t{5}, int64_t{4}) &&
          al_is_pair(i2) &&
          (al_head(i2) == int64_t{20}) &&
          al_is_pair(al_tail(i2)) &&
          al_truthy(fixnump(al_nth(int64_t{1}, i2))) &&
          al_is_null(al_tail(al_tail(i2)))) {
          return (acc | xav_amir_nhr_hdr_meta(al_nth(int64_t{1}, i2)));
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Scan unframed `insts` for ordered compact `push -> pop` pairs of `r12`/`r13` (rejecting any function containing
/// `push rbp`). Exact path-sensitive save-before-read/write and restore-before-exit enforcement runs unconditionally
/// in `xav-amir-verify-fn` (`xav-amir-step-regs` / `soffs` / `xav-amir-st-merge`).
// local
[[nodiscard]] int64_t xav_amir_nhr_compact_mask(std::vector<AlVal> insts, int64_t p12, int64_t p13) {
  if (!al_is_pair(insts)) {
    return (((p12 == int64_t{3}) ? int64_t{4096} : int64_t{0}) | ((p13 == int64_t{3}) ? int64_t{8192} : int64_t{0}));
  } else {
    const auto ins = al_head(insts);
    const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return int64_t{-1}; });
    const auto a1 = al_if((al_is_pair(ins) && al_is_pair(al_tail(ins))), [&]() { return al_nth(int64_t{1}, ins); }, [&]() { return nullptr; });
    if ((op == int64_t{18}) && al_equal(a1, int64_t{5})) {
      return int64_t{0};
    } else {
      return xav_amir_nhr_compact_mask(
        al_tail(insts),
        [&]() -> AlVal {
          if ((op == int64_t{18}) && al_equal(a1, int64_t{12})) {
            return (p12 | int64_t{1});
          } else if ((op == int64_t{19}) && al_equal(a1, int64_t{12}) && (!((p12 & int64_t{1}) == int64_t{0}))) {
            return (p12 | int64_t{2});
          } else {
            return p12;
          }
        }(),
        [&]() -> AlVal {
          if ((op == int64_t{18}) && al_equal(a1, int64_t{13})) {
            return (p13 | int64_t{1});
          } else if ((op == int64_t{19}) && al_equal(a1, int64_t{13}) && (!((p13 & int64_t{1}) == int64_t{0}))) {
            return (p13 | int64_t{2});
          } else {
            return p13;
          }
        }()
      );
    }
  }
}

/// Determine which heap registers (`r12`=4096, `r13`=8192) a function is eligible to borrow for `mir-nhr`: the
/// framed `0x5A5A5A__` header bits `q12`/`q13` (xav-amir-nhr-pro-hdr), or ordered unframed compact `push`/`pop` pairs.
// local
[[nodiscard]] int64_t xav_amir_nhr_allowed_mask(std::vector<AlVal> insts) {
  const auto hm = xav_amir_nhr_pro_hdr(insts);
  if (hm > int64_t{0}) {
    return ((((al_shr(hm, int64_t{4}) & int64_t{15}) == int64_t{0}) ? int64_t{0} : int64_t{4096}) | (((hm & int64_t{15}) == int64_t{0}) ? int64_t{0} : int64_t{8192}));
  } else {
    return xav_amir_nhr_compact_mask(insts, int64_t{0}, int64_t{0});
  }
}

/// True when `insts` opens with the canonical pre-prologue entry stack guard
/// `@0: (0 nm) @1: (70 11 504) @2: (22 4 11) @3: (5 "be" "rt_sb_stack_err")` before any `r12`/`r13` save or write.
// local
[[nodiscard]] bool xav_amir_nhr_entry_sguard_p(std::vector<AlVal> insts, std::string nm) {
  return (al_is_pair(insts) &&
    al_is_pair(al_tail(insts)) &&
    al_is_pair(al_tail(al_tail(insts))) &&
    al_is_pair(al_tail(al_tail(al_tail(insts)))) &&
    xav_amir_ins2_p(al_nth(int64_t{0}, insts), int64_t{0}, nm) &&
    xav_amir_ins3_p(al_nth(int64_t{1}, insts), int64_t{70}, int64_t{11}, int64_t{504}) &&
    xav_amir_ins3_p(al_nth(int64_t{2}, insts), int64_t{22}, int64_t{4}, int64_t{11}) &&
    xav_amir_ins3_p(al_nth(int64_t{3}, insts), int64_t{5}, "be", "rt_sb_stack_err"));
}

/// Scan one MIR function's instruction stream for independent MIR-level no-heap-regs eligibility; returns
/// `(values deps trap-kind)` where `deps` is `t` (no user-call deps), a callee-label list, or `nil` if disqualified,
/// and `trap-kind` is `0` (trap-free), `1` (pure IPRA-noreturn fatal traps only), or `2` (framed-NHR fatal traps).
/// Rejects out-of-range/reserved opcodes, syscall/`rep`/indirect-call/FSGSBASE ops, cross-block `op 60` jump tables
/// (`icache` `imap` uses 0-based `insts` indexing and `xav-amir-jtbl-find-mov` aborts on `op 9` or any dst write),
/// and `tk=2` header-dependent traps in functions lacking a framed `0x5A5A5A__` header (`has-framed-hdr`), except
/// the canonical pre-prologue entry stack guard at `@3` (`has-entry-sg`, whose caller-visible `tk=2` is still
/// enforced via `entry-sg-set` and whose post-push reachability is still rejected path-sensitively by `nhr-call-err`).
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xav_amir_nhr_scan_insts(std::vector<AlVal> insts, int64_t idx, int64_t blk_start, auto imap, XaiStrSet l2b, XaiStrSet strict_noalloc, int64_t allow_r1213, bool has_framed_hdr, bool has_entry_sg, auto jtbls, auto deps, int64_t tk) {
  if (al_is_null(deps) || al_list_empty(insts)) {
    return std::make_tuple(deps, tk);
  } else if (!al_is_pair(al_head(insts))) {
    return std::make_tuple(nullptr, int64_t{0});
  } else {
    const auto ins = al_head(insts);
    const auto op = al_head(ins);
    const auto next_bs = [&]() -> AlVal {
      if (al_is_int(op) &&
        ((op == int64_t{0}) ||
          (op == int64_t{5}) ||
          (op == int64_t{6}) ||
          (op == int64_t{7}) ||
          (op == int64_t{8}) ||
          (op == int64_t{21}) ||
          (op == int64_t{60}))) {
        return al_fx_add(idx, int64_t{1});
      } else {
        return blk_start;
      }
    }();
    if ((!al_is_int(op)) ||
      (op < int64_t{0}) ||
      (op > int64_t{272}) ||
      (op == int64_t{146}) ||
      (op == int64_t{147}) ||
      (op == int64_t{149}) ||
      (op == int64_t{182})) {
      return std::make_tuple(nullptr, int64_t{0});
    } else {
      const auto [rmask, wmask, _xrm, _xwm] = xav_amir_rw_masks(ins);
      const auto [d1, tk1] = [&]() -> std::tuple<AlVal, AlVal> {
        if ((op == int64_t{53}) ||
          (op == int64_t{54}) ||
          (op == int64_t{55}) ||
          (op == int64_t{243}) ||
          (op == int64_t{244}) ||
          (op == int64_t{59}) ||
          (op == int64_t{177}) ||
          (op == int64_t{178})) {
          return std::make_tuple(nullptr, int64_t{0});
        } else if (op == int64_t{60}) {
          const auto tlbl = [&]() -> AlVal {
            if (al_is_pair(jtbls) && (!al_is_null(imap))) {
              return xav_amir_jtbl_find_mov(
                imap,
                blk_start,
                al_fx_sub(idx, int64_t{1}),
                xav_i1(ins),
                int64_t{3}
              );
            } else {
              return nullptr;
            }
          }();
          if ((!al_is_null(tlbl)) && xav_amir_jtbl_meta_local_p(jtbls, tlbl, l2b)) {
            return std::make_tuple(deps, tk);
          } else {
            return std::make_tuple(nullptr, int64_t{0});
          }
        } else if ((op == int64_t{20}) &&
          al_is_int(al_nth(int64_t{1}, ins)) &&
          (al_nth(int64_t{1}, ins) > int64_t{0}) &&
          (al_nth(int64_t{1}, ins) < int64_t{65536})) {
          return std::make_tuple(nullptr, int64_t{0});
        } else if (!((((rmask | wmask) & int64_t{12288}) & (allow_r1213 ^ int64_t{65535})) == int64_t{0})) {
          return std::make_tuple(nullptr, int64_t{0});
        } else if (((op == int64_t{71}) || (op == int64_t{150})) &&
          al_is_int(al_nth(int64_t{1}, ins)) &&
          ((al_nth(int64_t{1}, ins) == int64_t{208}) ||
            (al_nth(int64_t{1}, ins) == int64_t{70016}) ||
            (al_nth(int64_t{1}, ins) == int64_t{70024}))) {
          return std::make_tuple(nullptr, int64_t{0});
        } else if ((op == int64_t{9}) ||
          (op == int64_t{7}) ||
          (op == int64_t{8}) ||
          (op == int64_t{5}) ||
          (op == int64_t{6})) {
          const auto tgt = al_if(((op == int64_t{5}) || (op == int64_t{6})), [&]() { return al_nth(int64_t{2}, ins); }, [&]() { return al_nth(int64_t{1}, ins); });
          if ((!(op == int64_t{9})) && al_has(l2b, xav_lbl_key(tgt))) {
            return std::make_tuple(deps, tk);
          } else if (!al_is_str(tgt)) {
            return std::make_tuple(nullptr, int64_t{0});
          } else if (xav_amir_ipra_noreturn_p(tgt)) {
            return std::make_tuple(deps, ((tk > int64_t{1}) ? tk : int64_t{1}));
          } else if (xav_amir_nhr_fatal_trap_p(tgt)) {
            if (has_framed_hdr || (allow_r1213 == int64_t{0})) {
              return std::make_tuple(deps, int64_t{2});
            } else if (has_entry_sg && (idx == int64_t{3}) && al_equal(tgt, "rt_sb_stack_err")) {
              return std::make_tuple(deps, tk);
            } else {
              return std::make_tuple(nullptr, int64_t{0});
            }
          } else if ((al_len(tgt) >= int64_t{3}) && al_string_eq_at(tgt, int64_t{0}, "rt_")) {
            if ((has_framed_hdr || (allow_r1213 == int64_t{0})) &&
              xav_amir_rt_nhr_safe_p(tgt, strict_noalloc)) {
              return std::make_tuple(deps, int64_t{2});
            } else {
              return std::make_tuple(nullptr, int64_t{0});
            }
          } else {
            return std::make_tuple(al_cons(tgt, al_if(al_eq(deps, true), [&]() { return nullptr; }, [&]() { return deps; })), tk);
          }
        } else {
          return std::make_tuple(deps, tk);
        }
      }();
      return xav_amir_nhr_scan_insts(
        al_tail(insts),
        al_fx_add(idx, int64_t{1}),
        next_bs,
        imap,
        l2b,
        strict_noalloc,
        allow_r1213,
        has_framed_hdr,
        has_entry_sg,
        jtbls,
        d1,
        tk1
      );
    }
  }
}

/// Collect optimistic MIR no-heap-regs candidates (`cands`: fn -> body trap-kind `0`/`1`/`2`), user-callee edges,
/// `compact-set` (compact unframed candidates that borrow `r12`/`r13` without a framed `0x5A5A5A__` header), and
/// `entry-sg-set` (compact candidates with a canonical pre-prologue `rt_sb_stack_err` guard, caller-visible `tk=2`).
// local
[[nodiscard]] std::tuple<XaiStrIntMap, std::vector<AlVal>, XaiStrSet, XaiStrSet> xav_amir_nhr_init(std::vector<AlVal> fents, XaiStrSet strict_noalloc, AlMap icache, XaiStrIntMap cands, std::vector<AlVal> edges, XaiStrSet compact_set, XaiStrSet entry_sg_set) {
  if (al_list_empty(fents)) {
    return std::make_tuple(cands, edges, compact_set, entry_sg_set);
  } else {
    const auto fe = al_head(fents);
    const auto flen = al_if(al_is_pair(fe), [&]() { return xav_list_len(fe); }, [&]() { return int64_t{-1}; });
    const auto nm = al_if((flen >= int64_t{5}), [&]() { return al_str(al_nth(int64_t{0}, fe)); }, [&]() { return nullptr; });
    const auto ngc = al_if((flen >= int64_t{5}), [&]() { return al_nth(int64_t{1}, fe); }, [&]() { return int64_t{1}; });
    const auto insts = al_if((flen >= int64_t{5}), [&]() { return al_nth(int64_t{4}, fe); }, [&]() { return nullptr; });
    const auto jtbls = al_if((flen == int64_t{6}), [&]() { return al_nth(int64_t{5}, fe); }, [&]() { return nullptr; });
    const auto imap = al_if(((!al_is_null(nm)) && (!al_is_null(icache)) && al_has(icache, nm)), [&]() { return al_nth(int64_t{1}, al_get(icache, nm)); }, [&]() { return nullptr; });
    if (al_is_null(nm) || (!(ngc == int64_t{0}))) {
      return xav_amir_nhr_init(
        al_tail(fents),
        strict_noalloc,
        icache,
        cands,
        edges,
        compact_set,
        entry_sg_set
      );
    } else {
      const auto has_framed_hdr = (xav_amir_nhr_pro_hdr(insts) > int64_t{0});
      const auto allow_r1213 = xav_amir_nhr_allowed_mask(insts);
      const auto is_compact = ((!al_truthy(has_framed_hdr)) && (!(allow_r1213 == int64_t{0})));
      const auto has_entry_sg = al_and(is_compact, [&]() -> AlVal { return xav_amir_nhr_entry_sguard_p(insts, nm); });
      const auto [deps, tk] = xav_amir_nhr_scan_insts(
        insts,
        int64_t{0},
        int64_t{0},
        imap,
        xav_amir_nhr_local_lbls(insts, AlMap{}),
        strict_noalloc,
        allow_r1213,
        al_truthy(has_framed_hdr),
        al_truthy(has_entry_sg),
        jtbls,
        true,
        int64_t{0}
      );
      return xav_amir_nhr_init(
        al_tail(fents),
        strict_noalloc,
        icache,
        al_if(al_truthy(deps), [&]() { return al_put(cands, nm, tk); }, [&]() { return cands; }),
        al_if(al_is_pair(deps), [&]() { return al_cons(al_cons(nm, deps), edges); }, [&]() { return edges; }),
        al_if((al_truthy(deps) && al_truthy(is_compact)), [&]() { return al_put(compact_set, nm, true); }, [&]() { return compact_set; }),
        al_if((al_truthy(deps) && al_truthy(has_entry_sg)), [&]() { return al_put(entry_sg_set, nm, true); }, [&]() { return entry_sg_set; })
      );
    }
  }
}

/// True when every callee label in `ds` remains in `cands`.
// local
[[nodiscard]] bool xav_amir_nhr_deps_ok_p(std::vector<AlVal> ds, XaiStrIntMap cands) {
  if (al_list_empty(ds)) {
    return true;
  } else if (!(al_has(cands, al_head(ds)))) {
    return false;
  } else {
    return xav_amir_nhr_deps_ok_p(al_tail(ds), cands);
  }
}

/// One GFP pruning sweep over MIR no-heap-regs call-graph edges.
// local
[[nodiscard]] AlVal xav_amir_nhr_prune_pass(std::vector<AlVal> edges, XaiStrIntMap cands, std::vector<AlVal> keep, bool chg) {
  if (al_list_empty(edges)) {
    return al_list(cands, keep, chg);
  } else {
    const auto e = al_head(edges);
    const auto nm = al_head(e);
    if (!(al_has(cands, nm))) {
      return xav_amir_nhr_prune_pass(al_tail(edges), cands, keep, chg);
    } else if (xav_amir_nhr_deps_ok_p(al_tail(e), cands)) {
      return xav_amir_nhr_prune_pass(al_tail(edges), cands, al_cons(e, keep), chg);
    } else {
      return xav_amir_nhr_prune_pass(al_tail(edges), al_del(cands, nm), keep, true);
    }
  }
}

/// Iterate MIR no-heap-regs GFP pruning to convergence, returning `(values surviving-cands surviving-edges)`.
// local
[[nodiscard]] std::tuple<XaiStrIntMap, std::vector<AlVal>> xav_amir_nhr_fix(std::vector<AlVal> edges, XaiStrIntMap cands) {
  const auto pr = xav_amir_nhr_prune_pass(edges, cands, {}, false);
  if (al_truthy(al_nth(int64_t{2}, pr))) {
    return xav_amir_nhr_fix(al_nth(int64_t{1}, pr), al_nth(int64_t{0}, pr));
  } else {
    return std::make_tuple(al_nth(int64_t{0}, pr), al_nth(int64_t{1}, pr));
  }
}

/// Maximum caller-visible transitive trap kind (`0` < `1` < `2`) across callee labels `ds` in `cands`; callees
/// carrying a pre-prologue entry stack guard (`entry-sg-set`) expose caller-visible `tk=2`.
// local
[[nodiscard]] int64_t xav_amir_nhr_max_tk(std::vector<AlVal> ds, XaiStrIntMap cands, XaiStrSet entry_sg_set, int64_t acc) {
  if (al_list_empty(ds)) {
    return acc;
  } else {
    const auto v = al_if(al_has(entry_sg_set, al_head(ds)), [&]() { return int64_t{2}; }, [&]() { return al_map_get_or(cands, al_head(ds), int64_t{2}); });
    return xav_amir_nhr_max_tk(
      al_tail(ds),
      cands,
      entry_sg_set,
      al_if((v > acc), [&]() { return v; }, [&]() { return acc; })
    );
  }
}

/// One LFP pass propagating caller-visible transitive trap kinds (`0`=trap-free, `1`=IPRA-noreturn fatal, `2`=framed-NHR fatal).
// local
[[nodiscard]] std::tuple<XaiStrIntMap, bool> xav_amir_nhr_tk_pass(std::vector<AlVal> edges, XaiStrIntMap cands, XaiStrSet entry_sg_set, bool chg) {
  if (al_list_empty(edges)) {
    return std::make_tuple(cands, chg);
  } else {
    const auto e = al_head(edges);
    const auto nm = al_head(e);
    const auto ov = al_map_get_or(cands, nm, int64_t{2});
    const auto nv = xav_amir_nhr_max_tk(al_tail(e), cands, entry_sg_set, ov);
    if (nv == ov) {
      return xav_amir_nhr_tk_pass(al_tail(edges), cands, entry_sg_set, chg);
    } else {
      return xav_amir_nhr_tk_pass(al_tail(edges), al_put(cands, nm, nv), entry_sg_set, true);
    }
  }
}

/// Iterate NHR trap-kind LFP to convergence, failing closed to empty map if step cap expires.
// local
[[nodiscard]] XaiStrIntMap xav_amir_nhr_tk_fix(std::vector<AlVal> edges, XaiStrIntMap cands, XaiStrSet entry_sg_set, int64_t steps) {
  if (steps <= int64_t{0}) {
    return AlMap{};
  } else {
    const auto [c2, chg] = xav_amir_nhr_tk_pass(edges, cands, entry_sg_set, false);
    if (al_truthy(chg)) {
      return xav_amir_nhr_tk_fix(edges, c2, entry_sg_set, al_fx_sub(steps, int64_t{1}));
    } else {
      return c2;
    }
  }
}

/// Prune any compact `r12`/`r13`-borrowing candidate in `ks` whose converged body trap kind reached `2`
/// (header-dependent traps / `rt-nhr-safe`), returning `(values pruned-cands changed-p)`.
// local
[[nodiscard]] std::tuple<XaiStrIntMap, bool> xav_amir_nhr_drop_compact_tk2(std::vector<AlVal> ks, XaiStrIntMap cands, bool chg) {
  if (al_list_empty(ks)) {
    return std::make_tuple(cands, chg);
  } else if (al_has(cands, al_head(ks)) &&
    (al_map_get_or(cands, al_head(ks), int64_t{0}) >= int64_t{2})) {
    return xav_amir_nhr_drop_compact_tk2(al_tail(ks), al_del(cands, al_head(ks)), true);
  } else {
    return xav_amir_nhr_drop_compact_tk2(al_tail(ks), cands, chg);
  }
}

/// Promote every surviving entry-stack-guard function in `ks` to caller-visible `tk=2` in the final `mir-nhr` map
/// so `xav-amir-nhr-call-err` allows framed NHR callers while rejecting compact unframed `push r12/r13` callers.
// local
[[nodiscard]] XaiStrIntMap xav_amir_nhr_mark_entry_sg_tk2(std::vector<AlVal> ks, XaiStrIntMap cands) {
  if (al_list_empty(ks)) {
    return cands;
  } else if (al_has(cands, al_head(ks))) {
    return xav_amir_nhr_mark_entry_sg_tk2(al_tail(ks), al_put(cands, al_head(ks), int64_t{2}));
  } else {
    return xav_amir_nhr_mark_entry_sg_tk2(al_tail(ks), cands);
  }
}

/// Joint GFP+LFP fixpoint: prune unreachable/disqualified callees, propagate transitive trap kinds, then drop any
/// compact `r12`/`r13` candidate with body `tk == 2` and re-prune cascading callers until convergence (fail closed on cap).
// local
[[nodiscard]] XaiStrIntMap xav_amir_nhr_joint_fix(std::vector<AlVal> edges, XaiStrIntMap cands, XaiStrSet compact_set, XaiStrSet entry_sg_set, int64_t steps) {
  if (steps <= int64_t{0}) {
    return AlMap{};
  } else {
    const auto [c1, e1] = xav_amir_nhr_fix(edges, cands);
    const auto c2 = [&]() -> AlVal {
      if (al_is_null(e1)) {
        return c1;
      } else {
        return xav_amir_nhr_tk_fix(
          e1,
          c1,
          entry_sg_set,
          al_fx_add(int64_t{2}, al_fx_mul(int64_t{4}, al_len(c1)))
        );
      }
    }();
    if (al_len(compact_set) == int64_t{0}) {
      return c2;
    } else {
      const auto [c3, chg] = xav_amir_nhr_drop_compact_tk2(al_map_keys(compact_set), c2, false);
      if (al_truthy(chg)) {
        return xav_amir_nhr_joint_fix(e1, c3, compact_set, entry_sg_set, al_fx_sub(steps, int64_t{1}));
      } else {
        return c3;
      }
    }
  }
}

/// Independently compute the map of MIR functions in `fents` proven free of allocation, unwinding traps, and unsaved
/// `r12`/`r13` use, mapping each qualifying function name to its caller-visible transitive trap kind (`0`=trap-free,
/// `1`=IPRA-noreturn fatal traps only, `2`=framed-NHR fatal traps or pre-prologue entry stack guard). Compact unframed
/// `r12`/`r13` candidates whose body transitive trap kind reaches `2` (and their cascading callers) are pruned.
[[nodiscard]] XaiStrIntMap xav_amir_compute_nhr_set(std::vector<AlVal> fents, XaiStrSet strict_noalloc, AlMap icache) {
  const auto [c0, e0, cmp0, esg0] = xav_amir_nhr_init(fents, strict_noalloc, icache, AlMap{}, {}, AlMap{}, AlMap{});
  const auto res = [&]() -> AlVal {
    if (al_is_null(e0)) {
      if (al_len(cmp0) == int64_t{0}) {
        return c0;
      } else {
        const auto [c1, _chg] = xav_amir_nhr_drop_compact_tk2(al_map_keys(cmp0), c0, false);
        return c1;
      }
    } else {
      return xav_amir_nhr_joint_fix(e0, c0, cmp0, esg0, al_fx_add(int64_t{2}, al_len(c0)));
    }
  }();
  if (al_len(esg0) == int64_t{0}) {
    return res;
  } else {
    return xav_amir_nhr_mark_entry_sg_tk2(al_map_keys(esg0), res);
  }
}

/// True when no instruction in `insts` writes `gs:` (TC/catch/sandbox state) or calls any sandbox/unwind routine.
// local
[[nodiscard]] bool xav_amir_insts_no_tc_p(std::vector<AlVal> insts) {
  if (al_list_empty(insts)) {
    return true;
  } else if (!al_is_pair(al_head(insts))) {
    return false;
  } else {
    const auto ins = al_head(insts);
    const auto op = al_head(ins);
    const auto tgt = [&]() -> AlVal {
      if ((op == int64_t{5}) || (op == int64_t{6})) {
        return xav_i2(ins);
      } else if ((op == int64_t{7}) || (op == int64_t{8}) || (op == int64_t{9})) {
        return xav_i1(ins);
      } else {
        return nullptr;
      }
    }();
    if ((op == int64_t{71}) ||
      (op == int64_t{150}) ||
      (al_is_str(tgt) &&
        (al_equal(tgt, "rt_unwind_return") ||
          al_equal(tgt, "rt_b_error") ||
          al_equal(tgt, "rt_b_error_sb") ||
          al_string_eq_at(tgt, int64_t{0}, "rt_sb_") ||
          al_string_eq_at(tgt, int64_t{0}, "rt_sandbox_") ||
          al_string_eq_at(tgt, int64_t{0}, "rt_b_xa_jit_sandbox")))) {
      return false;
    } else {
      return xav_amir_insts_no_tc_p(al_tail(insts));
    }
  }
}

/// True when the entire MIR dump contains zero `gs:` writes and zero sandbox/unwind calls (closed-world `no-tc` dump).
[[nodiscard]] bool xav_amir_dump_no_tc_p(std::vector<AlVal> fents) {
  if (al_list_empty(fents)) {
    return true;
  } else if (!(al_is_pair(al_head(fents)) && (xav_list_len(al_head(fents)) >= int64_t{5}))) {
    return false;
  } else if (!(xav_amir_insts_no_tc_p(al_nth(int64_t{4}, al_head(fents))))) {
    return false;
  } else {
    return xav_amir_dump_no_tc_p(al_tail(fents));
  }
}

/// Drop frame-local no-heap-regs metadata on frame teardown while retaining any unrestored `r12`/`r13` dirty bits.
[[nodiscard]] XaiFpMap xav_amir_nhr_teardown_fpm(XaiFpMap fpm) {
  const auto f1 = al_if(al_has(fpm, int64_t{38}), [&]() { return al_del(fpm, int64_t{38}); }, [&]() { return fpm; });
  const auto cs = (al_map_get_or(f1, int64_t{39}, int64_t{0}) & int64_t{12});
  if (cs == int64_t{0}) {
    if (al_has(f1, int64_t{39})) {
      return al_del(f1, int64_t{39});
    } else {
      return f1;
    }
  } else {
    return al_put(f1, int64_t{39}, cs);
  }
}

/// AIR GC-slot range: [-8*(nslots+1) .. -16] (slots 0..nslots-1; saved roots occupy first k slots!)
[[nodiscard]] bool xav_amir_is_gc_slot_p(bool framed, bool has_pushi, int64_t nslots, int64_t off) {
  return (framed &&
    has_pushi &&
    (nslots > int64_t{0}) &&
    (off <= int64_t{-16}) &&
    (off >= al_fx_mul(int64_t{-8}, al_fx_add(nslots, int64_t{1}))));
}

/// Taint every 8-byte aligned GC root slot overlapping `[lo, hi)` within `[gc-lo, -8)` as holding raw/unrooted data.
[[nodiscard]] XaiRslotsMap xav_amir_taint_gc_range(int64_t lo, int64_t hi, int64_t gc_lo, XaiRslotsMap rslots) {
  const auto alo = ((lo > gc_lo) ? lo : gc_lo);
  const auto ahi = ((hi < int64_t{-8}) ? hi : int64_t{-8});
  if (alo >= ahi) {
    return rslots;
  } else {
    return xav_taint_gc_loop(
      xav_align_down_8(alo),
      xav_align_down_8(al_fx_sub(ahi, int64_t{1})),
      rslots
    );
  }
}

/// Clip an AIR stack store span [lo, hi) below the frame header (-8) and apply coverage-aware raw tainting at any depth
/// (no floor: a raw spill far below the GC window must not leave a stale clean tag that a later 8-byte reload trusts).
[[nodiscard]] XaiRslotsMap xav_amir_taint_store_range(int64_t lo, int64_t hi, XaiRslotsMap rslots) {
  const auto ahi = ((hi < int64_t{-8}) ? hi : int64_t{-8});
  if (lo >= ahi) {
    return rslots;
  } else {
    return xav_taint_store_loop(
      xav_align_down_8(lo),
      xav_align_down_8(al_fx_sub(ahi, int64_t{1})),
      lo,
      hi,
      rslots
    );
  }
}

/// Check whether any tainted stack offset in overflow map `ov` falls inside the active GC root-slot range.
[[nodiscard]] bool xav_amir_rslots_has_gc_loop(XaiIntList ks, XaiRslotsOv ov, bool framed, bool has_pushi, int64_t nslots) {
  if (al_is_null(ks)) {
    return false;
  } else if (al_truthy([&]() -> AlVal {
    const auto v = al_get(ov, al_head(ks));
    return ((!(al_eq(v, al_sym("nfx")))) &&
      (!(al_eq(v, al_sym("nfx-nil")))) &&
      (!(al_eq(v, al_sym("fx")))) &&
      xav_amir_is_gc_slot_p(framed, has_pushi, nslots, al_head(ks)));
  }())) {
    return true;
  } else {
    return xav_amir_rslots_has_gc_loop(al_tail(ks), ov, framed, has_pushi, nslots);
  }
}

/// Fast-path check for whether any active GC root slot is currently tainted with raw/uninitialized data at a safepoint.
[[nodiscard]] bool xav_amir_rslots_has_gc_p(XaiRslotsMap rslots, bool framed, bool has_pushi, int64_t nslots) {
  if ((!framed) || (!has_pushi) || (nslots <= int64_t{0}) || al_eq(rslots, int64_t{0})) {
    return false;
  } else if (al_is_int(rslots)) {
    return al_truthy(xav_rs_word_bad_p(rslots, int64_t{0}, int64_t{19}, nslots, nslots));
  } else {
    return (al_truthy(xav_rs_word_bad_p(al_head(rslots), int64_t{0}, int64_t{19}, nslots, nslots)) ||
      ((nslots > int64_t{19}) &&
        al_truthy(xav_rs_word_bad_p(al_head(al_tail(rslots)), int64_t{19}, int64_t{19}, nslots, nslots))) ||
      al_truthy([&]() -> AlVal {
        const auto ov = al_tail(al_tail(rslots));
        return ((al_len(ov) > int64_t{0}) &&
          xav_amir_rslots_has_gc_loop(al_map_keys(ov), ov, framed, has_pushi, nslots));
      }()));
  }
}

/// Map a callee-saved register (`3, 12, 13, 14, 15`) to its slot index `0..4` in the compact `soffs` vector, or `-1`.
// local
[[nodiscard]] int64_t xav_amir_soffs_idx(int64_t r) {
  const auto xar_case_k = r;
  switch (al_int(xar_case_k)) {
    case int64_t{3}:
    {
      return int64_t{0};
    }
    case int64_t{12}:
    {
      return int64_t{1};
    }
    case int64_t{13}:
    {
      return int64_t{2};
    }
    case int64_t{14}:
    {
      return int64_t{3};
    }
    case int64_t{15}:
    {
      return int64_t{4};
    }
    default: {
      return int64_t{-1};
    }
  }
}

/// Return the saved rbp-relative negative offset of callee-saved register `r` in `soffs`, or `0` if unsaved.
[[nodiscard]] int64_t xav_amir_soffs_get(auto soffs, int64_t r) {
  if (al_is_null(soffs)) {
    return int64_t{0};
  } else {
    const auto si = xav_amir_soffs_idx(r);
    if (si < int64_t{0}) {
      return int64_t{0};
    } else {
      return al_at(soffs, si);
    }
  }
}

/// Record saved strictly negative offset `off < 0` for callee-saved register `r` in the 5-slot `soffs` vector.
/// Fails closed if a non-negative offset is ever passed (0 is reserved as the absent sentinel).
[[nodiscard]] AlVal xav_amir_soffs_put(auto soffs, int64_t r, int64_t off) {
  if (off >= int64_t{0}) {
    throw std::runtime_error(al_str(al_cat("xav-amir-soffs-put: non-negative save offset ", al_str(off))));
  } else {
    const auto o0 = al_if(al_is_null(soffs), [&]() { return int64_t{0}; }, [&]() { return al_at_c<0>(soffs); });
    const auto o1 = al_if(al_is_null(soffs), [&]() { return int64_t{0}; }, [&]() { return al_at_c<1>(soffs); });
    const auto o2 = al_if(al_is_null(soffs), [&]() { return int64_t{0}; }, [&]() { return al_at_c<2>(soffs); });
    const auto o3 = al_if(al_is_null(soffs), [&]() { return int64_t{0}; }, [&]() { return al_at_c<3>(soffs); });
    const auto o4 = al_if(al_is_null(soffs), [&]() { return int64_t{0}; }, [&]() { return al_at_c<4>(soffs); });
    const auto xar_case_k = r;
    switch (al_int(xar_case_k)) {
      case int64_t{3}:
      {
        return std::vector<AlVal>{off, o1, o2, o3, o4};
      }
      case int64_t{12}:
      {
        return std::vector<AlVal>{o0, off, o2, o3, o4};
      }
      case int64_t{13}:
      {
        return std::vector<AlVal>{o0, o1, off, o3, o4};
      }
      case int64_t{14}:
      {
        return std::vector<AlVal>{o0, o1, o2, off, o4};
      }
      case int64_t{15}:
      {
        return std::vector<AlVal>{o0, o1, o2, o3, off};
      }
      default: {
        return soffs;
      }
    }
  }
}

/// Clear saved slot `r` from the 5-slot `soffs` vector, collapsing to `nil` when all five slots are absent.
[[nodiscard]] AlVal xav_amir_soffs_del(auto soffs, int64_t r) {
  if (al_is_null(soffs)) {
    return nullptr;
  } else {
    const auto o0 = al_if((r == int64_t{3}), [&]() { return int64_t{0}; }, [&]() { return al_at_c<0>(soffs); });
    const auto o1 = al_if((r == int64_t{12}), [&]() { return int64_t{0}; }, [&]() { return al_at_c<1>(soffs); });
    const auto o2 = al_if((r == int64_t{13}), [&]() { return int64_t{0}; }, [&]() { return al_at_c<2>(soffs); });
    const auto o3 = al_if((r == int64_t{14}), [&]() { return int64_t{0}; }, [&]() { return al_at_c<3>(soffs); });
    const auto o4 = al_if((r == int64_t{15}), [&]() { return int64_t{0}; }, [&]() { return al_at_c<4>(soffs); });
    if ((o0 == int64_t{0}) &&
      (o1 == int64_t{0}) &&
      (o2 == int64_t{0}) &&
      (o3 == int64_t{0}) &&
      (o4 == int64_t{0})) {
      return nullptr;
    } else {
      return std::vector<AlVal>{o0, o1, o2, o3, o4};
    }
  }
}

/// Count how many callee-saved registers are recorded in `soffs` (`0..5`).
[[nodiscard]] int64_t xav_amir_soffs_count(auto soffs) {
  if (al_is_null(soffs)) {
    return int64_t{0};
  } else {
    return al_fx_add(((al_at_c<0>(soffs) == int64_t{0}) ? int64_t{0} : int64_t{1}), al_fx_add(((al_at_c<1>(soffs) == int64_t{0}) ? int64_t{0} : int64_t{1}), al_fx_add(((al_at_c<2>(soffs) == int64_t{0}) ? int64_t{0} : int64_t{1}), al_fx_add(((al_at_c<3>(soffs) == int64_t{0}) ? int64_t{0} : int64_t{1}), ((al_at_c<4>(soffs) == int64_t{0}) ? int64_t{0} : int64_t{1})))));
  }
}

/// True when single saved slot `off` (0 = absent) overlaps half-open `[lo, hi)`.
// local
[[nodiscard]] bool xav_soffs_slot_ov_p(int64_t off, int64_t lo, int64_t hi) {
  return ((!(off == int64_t{0})) && (lo < al_fx_add(off, int64_t{8})) && (hi > off));
}

/// Check whether a stack write spanning `[lo, hi)` overlaps any 8-byte slot holding a saved callee-saved register.
[[nodiscard]] bool xav_amir_soffs_overlap_p(auto soffs, int64_t lo, int64_t hi) {
  if (al_is_null(soffs)) {
    return false;
  } else {
    return (xav_soffs_slot_ov_p(al_at_c<0>(soffs), lo, hi) ||
      xav_soffs_slot_ov_p(al_at_c<1>(soffs), lo, hi) ||
      xav_soffs_slot_ov_p(al_at_c<2>(soffs), lo, hi) ||
      xav_soffs_slot_ov_p(al_at_c<3>(soffs), lo, hi) ||
      xav_soffs_slot_ov_p(al_at_c<4>(soffs), lo, hi));
  }
}

/// Check whether a stack access spanning `[lo, hi)` overlaps any 8-byte slot holding saved `r12` or `r13`.
[[nodiscard]] bool xav_amir_soffs_r1213_overlap_p(auto soffs, int64_t lo, int64_t hi) {
  if (al_is_null(soffs)) {
    return false;
  } else {
    return (xav_soffs_slot_ov_p(al_at_c<1>(soffs), lo, hi) ||
      xav_soffs_slot_ov_p(al_at_c<2>(soffs), lo, hi));
  }
}

/// True if any saved callee-saved slot [rbp+off..off+8) lies below nrsp (i.e. off < nrsp + 8).
[[nodiscard]] bool xav_amir_soffs_popped_p(auto soffs, int64_t nrsp_rbp) {
  if (al_is_null(soffs)) {
    return false;
  } else {
    return (((!(al_at_c<0>(soffs) == int64_t{0})) && (al_at_c<0>(soffs) < nrsp_rbp)) ||
      ((!(al_at_c<1>(soffs) == int64_t{0})) && (al_at_c<1>(soffs) < nrsp_rbp)) ||
      ((!(al_at_c<2>(soffs) == int64_t{0})) && (al_at_c<2>(soffs) < nrsp_rbp)) ||
      ((!(al_at_c<3>(soffs) == int64_t{0})) && (al_at_c<3>(soffs) < nrsp_rbp)) ||
      ((!(al_at_c<4>(soffs) == int64_t{0})) && (al_at_c<4>(soffs) < nrsp_rbp)));
  }
}

/// Return true when two compact `soffs` representations hold identical saved-register offsets.
[[nodiscard]] bool xav_amir_soffs_eq_p(auto a, auto b) {
  if (al_eq(a, b)) {
    return true;
  } else if (al_is_null(a) || al_is_null(b)) {
    return false;
  } else {
    return ((al_at_c<0>(a) == al_at_c<0>(b)) &&
      (al_at_c<1>(a) == al_at_c<1>(b)) &&
      (al_at_c<2>(a) == al_at_c<2>(b)) &&
      (al_at_c<3>(a) == al_at_c<3>(b)) &&
      (al_at_c<4>(a) == al_at_c<4>(b)));
  }
}

/// Check structural equality of two 18-slot AIR MIR abstract state vectors to detect worklist fixed-point convergence.
[[nodiscard]] bool xav_amir_st_eq_p(XaiAmirSt s1, XaiAmirSt s2) {
  return (al_eq(s1, s2) ||
    ((al_at_c<0>(s1) == al_at_c<0>(s2)) &&
      (al_at_c<14>(s1) == al_at_c<14>(s2)) &&
      (al_at_c<15>(s1) == al_at_c<15>(s2)) &&
      (al_at_c<17>(s1) == al_at_c<17>(s2)) &&
      al_truthy(xav_cfm_eq_p(al_at_c<16>(s1), al_at_c<16>(s2))) &&
      (al_at_c<1>(s1) == al_at_c<1>(s2)) &&
      (al_at_c<2>(s1) == al_at_c<2>(s2)) &&
      (al_at_c<3>(s1) == al_at_c<3>(s2)) &&
      (al_at_c<4>(s1) == al_at_c<4>(s2)) &&
      (al_at_c<5>(s1) == al_at_c<5>(s2)) &&
      (al_at_c<8>(s1) == al_at_c<8>(s2)) &&
      (al_at_c<9>(s1) == al_at_c<9>(s2)) &&
      (al_at_c<12>(s1) == al_at_c<12>(s2)) &&
      (al_at_c<13>(s1) == al_at_c<13>(s2)) &&
      xav_amir_soffs_eq_p(al_at_c<7>(s1), al_at_c<7>(s2)) &&
      al_truthy(xav_rslots_eq_p(al_at_c<6>(s1), al_at_c<6>(s2))) &&
      al_truthy(xav_fpm_eq_p(al_at_c<10>(s1), al_at_c<10>(s2))) &&
      al_truthy(xav_ubnd_eq_p(al_at_c<11>(s1), al_at_c<12>(s1), al_at_c<11>(s2), al_at_c<12>(s2)))));
}

/// Merge AIR MIR states at CFG join: rsp, framed(1), has-pushi(2), rbp-saved(4), saved-cs(56), nslots and the catch
/// records this function installed (fpm key 35) MUST match! The dirty bits (448) and the freed-header flag (32768, set
/// by `mov rsp, rbp`) join by union.
[[nodiscard]] std::tuple<bool, AlVal> xav_amir_st_merge(XaiAmirSt old, XaiAmirSt new_, std::string fn_name, int64_t blk) {
  const auto rsp1 = al_at_c<0>(old);
  const auto rsp2 = al_at_c<0>(new_);
  const auto ns1 = al_at_c<1>(old);
  const auto ns2 = al_at_c<1>(new_);
  const auto fl1 = al_at_c<2>(old);
  const auto fl2 = al_at_c<2>(new_);
  const auto fpm1 = al_at_c<10>(old);
  const auto fpm2 = al_at_c<10>(new_);
  if (!(rsp1 == rsp2)) {
    return std::make_tuple(false, al_cat(fn_name, " blk#", al_str(blk), ": MIR stack depth mismatch at merge (", al_str(rsp1), " vs ", al_str(rsp2), ")"));
  } else if (!((fl1 & int64_t{1087}) == (fl2 & int64_t{1087}))) {
    return std::make_tuple(false, al_cat(fn_name, " blk#", al_str(blk), ": MIR frame state mismatch at merge (", al_str((fl1 & int64_t{1087})), " vs ", al_str((fl2 & int64_t{1087})), ")"));
  } else if (al_truthy(xav_flag_pm(fl1, int64_t{2})) &&
    (!(ns1 == ns2)) &&
    (!(al_truthy(xav_flag_pm(fl1, int64_t{1024}))))) {
    return std::make_tuple(false, al_cat(fn_name, " blk#", al_str(blk), ": MIR nslots mismatch at merge (", al_str(ns1), " vs ", al_str(ns2), ")"));
  } else if (!(xav_amir_soffs_eq_p(al_at_c<7>(old), al_at_c<7>(new_)))) {
    return std::make_tuple(false, al_cat(fn_name, " blk#", al_str(blk), ": MIR saved-root slot offsets mismatch at merge"));
  } else if ((!(al_eq(fpm1, fpm2))) &&
    (!((al_len(fpm1) == int64_t{0}) && (al_len(fpm2) == int64_t{0}))) &&
    (!(al_equal(al_map_get_or(fpm1, int64_t{35}, nullptr), al_map_get_or(fpm2, int64_t{35}, nullptr))))) {
    return std::make_tuple(false, al_cat(fn_name, " blk#", al_str(blk), ": MIR catch record nesting mismatch at merge"));
  } else if ((!(al_eq(fpm1, fpm2))) &&
    (!((al_len(fpm1) == int64_t{0}) && (al_len(fpm2) == int64_t{0}))) &&
    (!(al_map_get_or(fpm1, int64_t{38}, int64_t{0}) == al_map_get_or(fpm2, int64_t{38}, int64_t{0})))) {
    return std::make_tuple(false, al_cat(fn_name, " blk#", al_str(blk), ": MIR no-heap-regs frame header mismatch at merge"));
  } else if ((!(al_eq(fpm1, fpm2))) &&
    (!((al_len(fpm1) == int64_t{0}) && (al_len(fpm2) == int64_t{0}))) &&
    (!((al_map_get_or(fpm1, int64_t{39}, int64_t{0}) & int64_t{3}) == (al_map_get_or(fpm2, int64_t{39}, int64_t{0}) & int64_t{3})))) {
    return std::make_tuple(false, al_cat(fn_name, " blk#", al_str(blk), ": MIR no-heap-regs saved-reg state mismatch at merge"));
  } else {
    const auto struct_fl = (fl1 & int64_t{1087});
    const auto dirty_fl = ((fl1 | fl2) & int64_t{33216});
    const auto pro_fl = ((fl1 & fl2) & int64_t{31232});
    const auto mfl = ((struct_fl | (dirty_fl | pro_fl)) | al_shl(al_if((xav_hi(fl1) > xav_hi(fl2)), [&]() { return xav_hi(fl1); }, [&]() { return xav_hi(fl2); }), int64_t{16}));
    const auto mns = al_if((ns2 < ns1), [&]() { return ns2; }, [&]() { return ns1; });
    const auto mam = (al_at_c<3>(old) & al_at_c<3>(new_));
    const auto mb1 = (al_at_c<4>(old) & al_at_c<4>(new_));
    const auto mvk = xav_vk_join(al_at_c<5>(old), al_at_c<5>(new_));
    const auto mrs = xav_rslots_merge(al_at_c<6>(old), al_at_c<6>(new_));
    const auto maux = (al_at_c<8>(old) & al_at_c<8>(new_));
    const auto mnfx = xav_nfx_merge(al_at_c<9>(old), al_at_c<9>(new_));
    const auto mfpm = xav_fpm_merge(fpm1, fpm2);
    const auto mcd = xav_cd_join(al_at_c<13>(old), al_at_c<13>(new_));
    const auto [mub, mum] = xav_ubnd_merge(al_at_c<11>(old), al_at_c<12>(old), al_at_c<11>(new_), al_at_c<12>(new_));
    const auto [mca, mcb, mcm, mce] = xav_amir_cfi_join(old, new_);
    if ((mns == ns1) &&
      (mfl == fl1) &&
      (mam == al_at_c<3>(old)) &&
      (mb1 == al_at_c<4>(old)) &&
      (mvk == al_at_c<5>(old)) &&
      (maux == al_at_c<8>(old)) &&
      (mnfx == al_at_c<9>(old)) &&
      (mum == al_at_c<12>(old)) &&
      (mcd == al_at_c<13>(old)) &&
      al_eq(mrs, al_at_c<6>(old)) &&
      al_eq(mfpm, fpm1) &&
      al_eq(mub, al_at_c<11>(old)) &&
      (mca == al_at_c<14>(old)) &&
      (mcb == al_at_c<15>(old)) &&
      al_eq(mcm, al_at_c<16>(old)) &&
      (mce == al_at_c<17>(old))) {
      return std::make_tuple(true, old);
    } else {
      return std::make_tuple(true, std::vector<AlVal>{
        rsp1,
        mns,
        mfl,
        mam,
        mb1,
        mvk,
        mrs,
        al_at_c<7>(old),
        maux,
        mnfx,
        mfpm,
        mub,
        mum,
        mcd,
        mca,
        mcb,
        mcm,
        mce,
      });
    }
  }
}

/// Running-count AIR frames (xa-be-x64-gcd, flag bit 1024): mark the slots of rbp-offset range [lo, hi) below the
/// active GC window (slots start at -16) and no deeper than -408 as 'uninit, freshly reserved or left unscanned across
/// a GC-capable call; with KEEP-RAW, slots known raw stay raw.
[[nodiscard]] AlVal xav_amir_uninit_below_window(auto lo, auto hi, auto nslots, auto rslots, auto keep_raw) {
  const auto top = al_if((nslots > int64_t{0}), [&]() { return al_fx_mul(int64_t{-8}, al_fx_add(nslots, int64_t{1})); }, [&]() { return int64_t{-8}; });
  const auto h = al_if((hi < top), [&]() { return hi; }, [&]() { return top; });
  const auto l = al_if((lo > int64_t{-408}), [&]() { return lo; }, [&]() { return int64_t{-408}; });
  if (l >= h) {
    return rslots;
  } else {
    return xav_uninit_range_loop(
      xav_align_down_8(al_fx_sub(h, int64_t{1})),
      (al_fx_add(l, int64_t{7}) & int64_t{-8}),
      rslots,
      keep_raw
    );
  }
}

/// True when the rbp-offset byte range [lo, lo+w) overlaps a GC slot of an n-slot AIR frame (slot i at -16-8i)
/// marked 'uninit: never written since reserved, or left unscanned across a GC-capable call.
[[nodiscard]] AlVal xav_amir_uninit_gc_read_p(auto rslots, auto lo, auto w, auto n) {
  if (al_eq(rslots, int64_t{0})) {
    return nullptr;
  } else {
    const auto s = xav_align_down_8(lo);
    if (s >= al_fx_add(lo, w)) {
      return nullptr;
    } else if ((s <= int64_t{-16}) &&
      (s >= al_fx_mul(int64_t{-8}, al_fx_add(n, int64_t{1}))) &&
      al_eq(xav_rs_get(rslots, s), al_sym("uninit"))) {
      return true;
    } else {
      return xav_amir_uninit_gc_read_p(
        rslots,
        al_fx_add(s, int64_t{8}),
        al_fx_sub(w, al_fx_sub(al_fx_add(s, int64_t{8}), lo)),
        n
      );
    }
  }
}

/// AIR GC-root window check at a GC call on overflow map `ov`.
[[nodiscard]] AlVal xav_amir_rslots_bad_loop(auto ks, XaiRslotsOv ov, auto framed, auto has_pushi, auto lo, auto hi) {
  if (al_is_null(ks)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto v = al_get(ov, al_head(ks));
    if (al_eq(v, al_sym("nfx")) || al_eq(v, al_sym("nfx-nil")) || al_eq(v, al_sym("fx"))) {
      return nullptr;
    } else if (al_eq(v, al_sym("uninit"))) {
      return xav_amir_is_gc_slot_p(
        al_truthy(framed),
        al_truthy(has_pushi),
        al_narrow<int64_t>(lo),
        al_head(ks)
      );
    } else {
      return xav_amir_is_gc_slot_p(
        al_truthy(framed),
        al_truthy(has_pushi),
        al_narrow<int64_t>(hi),
        al_head(ks)
      );
    }
  }())) {
    return true;
  } else {
    return xav_amir_rslots_bad_loop(al_tail(ks), ov, framed, has_pushi, lo, hi);
  }
}

/// True when an AIR GC call would scan a bad slot (see xav-amir-rslots-bad-loop); HI below LO counts as LO.
[[nodiscard]] AlVal xav_amir_rslots_bad_p(auto rslots, auto framed, auto has_pushi, auto lo, auto hi) {
  const auto h = al_if((hi > lo), [&]() { return hi; }, [&]() { return lo; });
  if ((!al_truthy(framed)) ||
    (!al_truthy(has_pushi)) ||
    (h <= int64_t{0}) ||
    al_eq(rslots, int64_t{0})) {
    return nullptr;
  } else if (al_is_int(rslots)) {
    return xav_rs_word_bad_p(rslots, int64_t{0}, int64_t{19}, lo, h);
  } else {
    return al_or(
      xav_rs_word_bad_p(al_head(rslots), int64_t{0}, int64_t{19}, lo, h),
      [&]() -> AlVal {
        return al_or(
          al_and(
            (h > int64_t{19}),
            [&]() -> AlVal {
              return xav_rs_word_bad_p(al_head(al_tail(rslots)), int64_t{19}, int64_t{19}, lo, h);
            }
          ),
          [&]() -> AlVal {
            return [&]() -> AlVal {
              const auto ov = al_tail(al_tail(rslots));
              return al_and(
                (al_len(ov) > int64_t{0}),
                [&]() -> AlVal {
                  return xav_amir_rslots_bad_loop(al_map_keys(ov), ov, framed, has_pushi, lo, h);
                }
              );
            }();
          }
        );
      }
    );
  }
}

/// AIR running GC slot count store (142 rbp -8 c): only in a running-count frame body (bit 1024, prologue done), never
/// below its saved callee roots, within the allocated stack, and never covering a raw/uninit slot (all slots below the
/// new count must hold GC-safe values).
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_amir_count_store(auto ins, XaiAmirSt st, auto fn_name, auto idx) {
  const auto c = xav_i3(ins);
  const auto rsp = al_at_c<0>(st);
  const auto flags = al_at_c<2>(st);
  const auto soffs = al_at_c<7>(st);
  const auto framed = xav_flag_pm(flags, int64_t{1});
  const auto has_pushi = xav_flag_pm(flags, int64_t{2});
  if (!(al_truthy(framed) &&
    al_truthy(has_pushi) &&
    al_truthy(xav_flag_pm(flags, int64_t{1024})) &&
    (!(al_truthy(xav_flag_pm(flags, int64_t{512})))))) {
    return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": GC slot count store outside a running-count frame body"));
  } else if (c < xav_amir_soffs_count(soffs)) {
    return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": GC slot count ", al_str(c), " below the saved callee roots"));
  } else if (c > int64_t{50}) {
    return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": GC slot count ", al_str(c), " above the running-count limit 50"));
  } else if (rsp > al_fx_mul(int64_t{-8}, al_fx_add(c, int64_t{2}))) {
    return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": GC slot count ", al_str(c), " exceeds allocated stack rsp=", al_str(rsp)));
  } else if (xav_amir_rslots_has_gc_p(al_at_c<6>(st), al_truthy(framed), al_truthy(has_pushi), c)) {
    return std::make_tuple(nullptr, st, al_cat(fn_name, "@", al_str(idx), ": GC slot count ", al_str(c), " covers a raw/uninit slot"));
  } else {
    return std::make_tuple(true, xav_amir_mk_st(
      rsp,
      c,
      xav_hi_set(flags, c),
      al_at_c<3>(st),
      al_at_c<4>(st),
      al_at_c<5>(st),
      al_at_c<6>(st),
      soffs,
      al_at_c<8>(st),
      al_at_c<9>(st),
      al_at_c<10>(st),
      al_at_c<11>(st),
      al_at_c<12>(st),
      al_at_c<13>(st)
    ), nullptr);
  }
}

/// Thread-context words that hold Alien values: aligned 8-byte slots in the GC-scanned mv-roots (232..263), root-stash
/// (65480) and JEV/parse cache (69744..69799) regions plus the extra-args buffer (512..8703). Every unaligned offset
/// and every other gs: word (TC base, nursery/old-space bounds, stack limit, catch chain, MV count/marker, JIT root
/// table pointers, sandbox state, counters) is a raw machine word (R2-03).
[[nodiscard]] bool xav_tc_value_off_p(int64_t off) {
  return (((off & int64_t{7}) == int64_t{0}) &&
    (((off >= int64_t{232}) && (off < int64_t{264})) ||
      ((off >= int64_t{512}) && (off < int64_t{8704})) ||
      ((off >= int64_t{65480}) && (off < int64_t{65488})) ||
      ((off >= int64_t{69744}) && (off < int64_t{69800}))));
}

/// True when a 64-bit load of `[base+disp]` through TC provenance `p` does not read an aligned Alien-value word
/// (xav-tc-value-off-p through the exact TC base 'tcb): raw TC words (gs:[328] fuel, gs:[216] mv-count, nursery/FFI
/// heap bounds, catch-record fields including `[ctop+24]`), unaligned TC slices and unknown offsets all load raw (2).
// local
[[nodiscard]] bool xav_tc_raw_load_p(auto p, auto disp) {
  if (al_is_null(p)) {
    return false;
  } else if (al_is_pair(p) &&
    al_eq(al_head(p), al_sym("tcb")) &&
    al_is_int(al_tail(p)) &&
    al_is_int(disp) &&
    (disp >= int64_t{-1000000000}) &&
    (disp <= int64_t{1000000000})) {
    return (!(xav_tc_value_off_p(al_fx_add(al_tail(p), disp))));
  } else {
    return true;
  }
}

/// True when an AIR MIR load leaves a word that is never an Alien value in its destination, which must then be raw (2)
/// rather than "any" (3), so it can neither enter a GC root nor serve as a header-untag base (R2-03): a frame header or
/// caller-frame word (the [rbp-8] slot count, saved rbp, return address, anything above, an unaligned frame word, or any
/// unframed rbp/rsp/fp-copy stack load), a frame slot still marked 'uninit since `sub rsp` reserved it (`rc-frame` nil:
/// outside running-count frames, where 'uninit only ever means never written; a running-count frame also marks slots
/// left unscanned across a GC call 'uninit, and the compiler legitimately keeps fixnums there), a loaded heap-object
/// header word (`aux1`: provenance after the load), or a thread-context word outside xav-tc-value-off-p (both direct
/// gs: and 'tcb-based loads, unaligned offsets, catch-record words and unknown TC offsets included, plus any SIB load
/// with a frame- or TC-derived base or index). Covers mov-rm (2), mov-rgs (70), SIB loads (44) and lock xadd / xchg /
/// cmpxchg (72..74). A load through any other raw base stays "any": the backend addresses heap fields through raw
/// `lea r, [obj + off - tag]` pointers.
[[nodiscard]] bool xav_amir_raw_load_p(std::vector<AlVal> ins, XaiAmirSt st, bool rc_frame, int64_t aux1) {
  const auto rsp = al_at_c<0>(st);
  const auto framed = xav_flag_pm(al_at_c<2>(st), int64_t{1});
  const auto rslots = al_at_c<6>(st);
  const auto fpm = al_at_c<10>(st);
  const auto cd = al_at_c<13>(st);
  const auto xar_case_k = al_head(ins);
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{70}:
      {
        return (!(xav_tc_value_off_p(al_nth(int64_t{2}, ins))));
      }
      case int64_t{2}:
      {
        const auto base = al_nth(int64_t{2}, ins);
        const auto off = al_nth(int64_t{3}, ins);
        const auto be = xav_fp_base_ea(base, rsp, framed, fpm);
        if (al_eq(be, al_sym("raw"))) {
          return true;
        } else if (al_truthy(framed) && al_is_int(be)) {
          const auto roff = al_fx_add(al_fx_add(be, off), int64_t{8});
          return ((!((roff & int64_t{7}) == int64_t{0})) ||
            (roff > int64_t{-16}) ||
            (((!rc_frame) || al_truthy(xav_cd_k57_p(cd))) &&
              al_eq(xav_rs_get(rslots, roff), al_sym("uninit"))));
        } else if (al_is_int(be)) {
          return true;
        } else if (xav_tc_raw_load_p(xav_fpm_tc_prov(fpm, base), off)) {
          return true;
        } else {
          return xav_amir_hdr_has_p(aux1, al_nth(int64_t{1}, ins));
        }
      }
      case int64_t{44}:
      case int64_t{187}:
      {
        return ((!(al_is_null(xav_fp_base_ea(al_nth(int64_t{2}, ins), rsp, framed, fpm)))) ||
          (!(al_is_null(xav_fp_base_ea(al_nth(int64_t{3}, ins), rsp, framed, fpm)))) ||
          (!(al_is_null(xav_fpm_tc_prov(fpm, al_nth(int64_t{2}, ins))))) ||
          (!(al_is_null(xav_fpm_tc_prov(fpm, al_nth(int64_t{3}, ins))))));
      }
      case int64_t{72}:
      case int64_t{73}:
      case int64_t{74}:
      {
        return ((!(al_is_null(xav_fp_base_ea(al_nth(int64_t{1}, ins), rsp, framed, fpm)))) ||
          xav_tc_raw_load_p(
            xav_fpm_tc_prov(fpm, al_nth(int64_t{1}, ins)),
            al_nth(int64_t{2}, ins)
          ));
      }
      default: break;
    }
  }
  return false;
}

/// Runtime helpers proven to always return a tagged 61-bit fixnum (low 3 bits == 0, never nil, pointer, or BigInt),
/// so AIR MIR sets `aux.fx` on `rax` after calling them (allowing `imul` by an odd immediate to stay tagged).
[[nodiscard]] bool xav_rt_fx_ret_p(auto tgt) {
  if (!(al_is_str(tgt) && (al_len(tgt) >= int64_t{8}) && al_string_eq_at(tgt, int64_t{0}, "rt_b_"))) {
    return false;
  } else {
    const auto xar_case_k = al_at_c<5>(tgt);
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{99}:
        {
          return al_equal(tgt, "rt_b_char_code_at");
        }
        case int64_t{102}:
        {
          return (al_equal(tgt, "rt_b_f64_vec_len") ||
            al_equal(tgt, "rt_b_f32_vec_len") ||
            al_equal(tgt, "rt_b_fx_add") ||
            al_equal(tgt, "rt_b_fx_sub") ||
            al_equal(tgt, "rt_b_fx_mul") ||
            al_equal(tgt, "rt_b_fx_div") ||
            al_equal(tgt, "rt_b_fx_mod") ||
            al_equal(tgt, "rt_b_fxand") ||
            al_equal(tgt, "rt_b_fxor") ||
            al_equal(tgt, "rt_b_fxxor") ||
            al_equal(tgt, "rt_b_fxshl") ||
            al_equal(tgt, "rt_b_fxshr"));
        }
        case int64_t{105}:
        {
          return (al_equal(tgt, "rt_b_i64_vec_len") ||
            al_equal(tgt, "rt_b_i32_vec_len") ||
            al_equal(tgt, "rt_b_i32_vec_ref"));
        }
        case int64_t{108}:
        {
          return (al_equal(tgt, "rt_b_len") || al_equal(tgt, "rt_b_length"));
        }
        case int64_t{109}:
        {
          return al_equal(tgt, "rt_b_map_len");
        }
        case int64_t{112}:
        {
          return al_equal(tgt, "rt_b_pvec_len");
        }
        case int64_t{115}:
        {
          return (al_equal(tgt, "rt_b_string_length") ||
            al_equal(tgt, "rt_b_slice_len") ||
            al_equal(tgt, "rt_b_slice_ref"));
        }
        case int64_t{117}:
        {
          return (al_equal(tgt, "rt_b_u8_vec_len") || al_equal(tgt, "rt_b_u8_vec_ref"));
        }
        case int64_t{118}:
        {
          return al_equal(tgt, "rt_b_vec_len");
        }
        default: break;
      }
    }
    return false;
  }
}

/// Destination register of an xav-amir-raw-load-p load: cmpxchg (74) leaves the old value in rax.
[[nodiscard]] int64_t xav_amir_load_dst(std::vector<AlVal> ins) {
  const auto xar_case_k = al_head(ins);
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{74}:
      {
        return int64_t{0};
      }
      case int64_t{72}:
      case int64_t{73}:
      {
        return al_nth(int64_t{3}, ins);
      }
      default: break;
    }
  }
  return al_nth(int64_t{1}, ins);
}

/// Update value-kind, raw-slots & nfx for AIR MIR non-call instructions (handles R5 140..150 & l.tag add-ri on alloc-ptr!)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_amir_update_vkind(std::vector<AlVal> ins, auto prev_ins, int64_t prev_vk, int64_t prev_aux, int64_t prev_nfx, int64_t rsp, bool framed, bool has_pushi, int64_t nslots, int64_t amask, int64_t aux, int64_t vk, XaiRslotsMap rslots, int64_t nfx, XaiStrSet code_lbls, XaiFpMap fpm, int64_t cd) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{1}:
      {
        const auto d = xav_i1(ins);
        const auto s = xav_i2(ins);
        return std::make_tuple(xav_vk_set(vk, d, xav_vk_get(vk, s)), rslots, xav_nfx_put(nfx, d, xav_nfx_p(nfx, s)));
      }
      case int64_t{4}:
      {
        const auto d = xav_i1(ins);
        const auto imm = xav_i2(ins);
        const auto is_nil = al_equal(imm, int64_t{7});
        return std::make_tuple(xav_vk_set(
          vk,
          d,
          ((al_truthy(is_nil) || al_equal(al_mod(imm, int64_t{8}), int64_t{0})) ? int64_t{1} : int64_t{2})
        ), rslots, xav_nfx_put(nfx, d, is_nil));
      }
      case int64_t{140}:
      {
        const auto d = xav_i2(ins);
        return std::make_tuple(xav_vk_set(vk, d, int64_t{2}), rslots, xav_nfx_clr(nfx, d));
      }
      case int64_t{141}:
      case int64_t{143}:
      case int64_t{245}:
      {
        const auto d = xav_i1(ins);
        return std::make_tuple(xav_vk_set(vk, d, int64_t{2}), rslots, xav_nfx_clr(nfx, d));
      }
      case int64_t{145}:
      {
        const auto d = xav_i2(ins);
        return std::make_tuple(xav_vk_set(vk, d, int64_t{2}), rslots, xav_nfx_clr(nfx, d));
      }
      case int64_t{16}:
      {
        const auto d = xav_i1(ins);
        const auto lbl = xav_i2(ins);
        if (xav_amir_rrip_val_lbl_p(lbl, code_lbls)) {
          return xav_update_vkind(
            ins,
            prev_ins,
            prev_vk,
            prev_nfx,
            rsp,
            framed,
            nslots,
            vk,
            rslots,
            nullptr,
            nfx,
            code_lbls,
            fpm
          );
        } else {
          return std::make_tuple(xav_vk_set(vk, d, int64_t{2}), rslots, xav_nfx_clr(nfx, d));
        }
      }
      case int64_t{142}:
      {
        const auto base = xav_i1(ins);
        const auto off = xav_i2(ins);
        const auto imm = xav_i3(ins);
        const auto be = xav_fp_base_ea(base, rsp, framed, fpm);
        if (framed && al_is_int(be)) {
          const auto roff = al_fx_add(al_fx_add(be, off), int64_t{8});
          if (((roff & int64_t{7}) == int64_t{0}) && (roff <= int64_t{-16})) {
            const auto nv = [&]() -> AlVal {
              if (al_equal(imm, int64_t{7})) {
                if (al_truthy(xav_cd_np60_p(cd))) {
                  return al_sym("nfx-nil");
                } else {
                  return al_sym("nfx");
                }
              } else if (al_equal(al_mod(imm, int64_t{8}), int64_t{0})) {
                return al_sym("fx");
              } else {
                return true;
              }
            }();
            return std::make_tuple(vk, xav_rs_put(rslots, roff, nv), nfx);
          } else {
            return std::make_tuple(vk, xav_amir_taint_store_range(roff, al_fx_add(roff, int64_t{8}), rslots), nfx);
          }
        } else {
          return std::make_tuple(vk, rslots, nfx);
        }
      }
      case int64_t{148}:
      {
        const auto dst = xav_i1(ins);
        const auto base = xav_i2(ins);
        const auto idx = xav_i3(ins);
        const auto scale = xav_i4(ins);
        const auto disp = xav_i5(ins);
        const auto bk = xav_vk_get(vk, base);
        const auto sh3 = ((scale == int64_t{3}) && (!(al_truthy(xav_amir_adr_reg_p(idx, amask, aux, fpm, cd)))));
        const auto ik = al_if(al_truthy(sh3), [&]() { return int64_t{1}; }, [&]() { return xav_vk_get(vk, idx); });
        const auto infx = al_if(al_truthy(sh3), [&]() { return nullptr; }, [&]() { return xav_nfx_p(nfx, idx); });
        const auto k = [&]() -> AlVal {
          if ((bk == int64_t{2}) ||
            (ik == int64_t{2}) ||
            al_truthy(xav_nfx_p(nfx, base)) ||
            al_truthy(infx) ||
            (!((disp & int64_t{7}) == int64_t{0}))) {
            return int64_t{2};
          } else if ((bk == int64_t{1}) && (ik == int64_t{1})) {
            return int64_t{1};
          } else {
            return int64_t{3};
          }
        }();
        return std::make_tuple(xav_vk_set(vk, dst, k), rslots, xav_nfx_clr(nfx, dst));
      }
      case int64_t{150}:
      {
        return std::make_tuple(vk, rslots, nfx);
      }
      case int64_t{31}:
      {
        const auto d = xav_i1(ins);
        const auto imm = xav_i2(ins);
        if ((!(al_equal(imm, int64_t{0}))) &&
          (al_truthy(xav_amir_nfx_ptr_p(nfx, cd, d)) ||
            al_truthy(xav_amir_adr_reg_p(d, amask, aux, fpm, cd)))) {
          return std::make_tuple(xav_vk_set(vk, d, int64_t{2}), rslots, xav_nfx_clr(nfx, d));
        } else {
          return xav_update_vkind(
            ins,
            prev_ins,
            prev_vk,
            prev_nfx,
            rsp,
            framed,
            nslots,
            vk,
            rslots,
            nullptr,
            nfx,
            code_lbls,
            fpm
          );
        }
      }
      case int64_t{34}:
      {
        const auto d = xav_i1(ins);
        const auto cnt = (xav_i2(ins) & int64_t{63});
        if ((!(cnt == int64_t{0})) && al_truthy(xav_amir_adr_reg_p(d, amask, aux, fpm, cd))) {
          return std::make_tuple(xav_vk_set(vk, d, int64_t{2}), rslots, xav_nfx_clr(nfx, d));
        } else {
          return xav_update_vkind(
            ins,
            prev_ins,
            prev_vk,
            prev_nfx,
            rsp,
            framed,
            nslots,
            vk,
            rslots,
            nullptr,
            nfx,
            code_lbls,
            fpm
          );
        }
      }
      case int64_t{77}:
      {
        const auto d = xav_i1(ins);
        const auto s = xav_i2(ins);
        const auto imm = xav_i3(ins);
        if ((!(al_equal(imm, int64_t{0}))) && al_truthy(xav_amir_adr_reg_p(s, amask, aux, fpm, cd))) {
          return std::make_tuple(xav_vk_set(vk, d, int64_t{2}), rslots, xav_nfx_clr(nfx, d));
        } else {
          return xav_update_vkind(
            ins,
            prev_ins,
            prev_vk,
            prev_nfx,
            rsp,
            framed,
            nslots,
            vk,
            rslots,
            nullptr,
            nfx,
            code_lbls,
            fpm
          );
        }
      }
      case int64_t{12}:
      {
        const auto dst = xav_i1(ins);
        const auto imm = xav_i2(ins);
        if ((imm == int64_t{8}) &&
          (!al_is_null(prev_ins)) &&
          (al_head(prev_ins) == int64_t{35}) &&
          (xav_i1(prev_ins) == dst) &&
          (xav_i2(prev_ins) == int64_t{8}) &&
          xav_amir_hdr_has_p(prev_aux, dst)) {
          return std::make_tuple(xav_vk_set(vk, dst, int64_t{1}), rslots, xav_nfx_clr(nfx, dst));
        } else {
          return xav_update_vkind(
            ins,
            prev_ins,
            prev_vk,
            prev_nfx,
            rsp,
            framed,
            nslots,
            vk,
            rslots,
            nullptr,
            nfx,
            code_lbls,
            fpm
          );
        }
      }
      case int64_t{26}:
      {
        const auto d = xav_i1(ins);
        const auto s = xav_i2(ins);
        const auto is_bad = al_or(
          xav_amir_nfx_ptr_p(nfx, cd, d),
          [&]() -> AlVal {
            return al_or(
              xav_amir_nfx_ptr_p(nfx, cd, s),
              [&]() -> AlVal {
                return al_or(
                  xav_amir_adr_reg_p(d, amask, aux, fpm, cd),
                  [&]() -> AlVal {
                    return xav_amir_adr_reg_p(s, amask, aux, fpm, cd);
                  }
                );
              }
            );
          }
        );
        const auto is_fx_and = al_and(
          (!al_truthy(is_bad)),
          [&]() -> AlVal {
            return (xav_amir_fx_has_p(aux, d) || xav_amir_fx_has_p(aux, s));
          }
        );
        if (al_truthy(is_bad)) {
          return std::make_tuple(xav_vk_set(vk, d, int64_t{2}), rslots, xav_nfx_clr(nfx, d));
        } else if (al_truthy(is_fx_and)) {
          return std::make_tuple(xav_vk_set(vk, d, int64_t{1}), rslots, xav_nfx_clr(nfx, d));
        } else {
          return xav_update_vkind(
            ins,
            prev_ins,
            prev_vk,
            prev_nfx,
            rsp,
            framed,
            nslots,
            vk,
            rslots,
            nullptr,
            nfx,
            code_lbls,
            fpm
          );
        }
      }
      case int64_t{37}:
      {
        const auto d = xav_i1(ins);
        const auto s = xav_i2(ins);
        const auto is_adr = al_or(
          xav_amir_adr_reg_p(d, amask, aux, fpm, cd),
          [&]() -> AlVal {
            return xav_amir_adr_reg_p(s, amask, aux, fpm, cd);
          }
        );
        const auto is_fx_prod = al_and(
          (!al_truthy(is_adr)),
          [&]() -> AlVal {
            return (xav_amir_fx_has_p(aux, d) ||
              xav_amir_fx_has_p(aux, s) ||
              xav_amir_dec_prod_p(aux, vk, nfx, d, s));
          }
        );
        if (al_truthy(is_adr)) {
          return std::make_tuple(xav_vk_set(vk, d, int64_t{2}), rslots, xav_nfx_clr(nfx, d));
        } else if (al_truthy(is_fx_prod)) {
          return std::make_tuple(xav_vk_set(vk, d, int64_t{1}), rslots, xav_nfx_clr(nfx, d));
        } else {
          return xav_update_vkind(
            ins,
            prev_ins,
            prev_vk,
            prev_nfx,
            rsp,
            framed,
            nslots,
            vk,
            rslots,
            nullptr,
            nfx,
            code_lbls,
            fpm
          );
        }
      }
      case int64_t{11}:
      {
        const auto dst = xav_i1(ins);
        const auto imm = xav_i2(ins);
        if ((!((amask & xav_bitm(dst)) == int64_t{0})) && (imm >= int64_t{1}) && (imm <= int64_t{6})) {
          return std::make_tuple(xav_vk_set(vk, dst, int64_t{1}), rslots, xav_nfx_set(nfx, dst));
        } else {
          return xav_update_vkind(
            ins,
            prev_ins,
            prev_vk,
            prev_nfx,
            rsp,
            framed,
            nslots,
            vk,
            rslots,
            nullptr,
            nfx,
            code_lbls,
            fpm
          );
        }
      }
      case int64_t{14}:
      {
        const auto dst = xav_i1(ins);
        const auto base = xav_i2(ins);
        const auto disp = xav_i3(ins);
        if ((!((amask & xav_bitm(base)) == int64_t{0})) &&
          al_is_int(disp) &&
          (disp >= int64_t{1}) &&
          (disp <= int64_t{6})) {
          return std::make_tuple(xav_vk_set(vk, dst, int64_t{1}), rslots, xav_nfx_set(nfx, dst));
        } else if ((disp == int64_t{-8}) &&
          (!al_is_null(prev_ins)) &&
          (al_head(prev_ins) == int64_t{35}) &&
          (xav_i1(prev_ins) == base) &&
          (xav_i2(prev_ins) == int64_t{8}) &&
          xav_amir_hdr_has_p(prev_aux, base)) {
          return std::make_tuple(xav_vk_set(vk, dst, int64_t{1}), rslots, xav_nfx_clr(nfx, dst));
        } else if ((base == int64_t{12}) && ((amask & int64_t{4096}) == int64_t{0})) {
          return xav_amir_vk_lea_borrowed_r12(dst, disp, prev_ins, vk, rslots, nfx, code_lbls);
        } else {
          return xav_update_vkind(
            ins,
            prev_ins,
            prev_vk,
            prev_nfx,
            rsp,
            framed,
            nslots,
            vk,
            rslots,
            nullptr,
            nfx,
            code_lbls,
            fpm
          );
        }
      }
      case int64_t{2}:
      {
        const auto dst = xav_i1(ins);
        const auto base = xav_i2(ins);
        const auto off = xav_i3(ins);
        const auto be = xav_fp_base_ea(base, rsp, framed, fpm);
        if (al_eq(be, al_sym("raw"))) {
          return std::make_tuple(xav_vk_set(vk, dst, int64_t{2}), rslots, xav_nfx_clr(nfx, dst));
        } else if (framed && al_is_int(be)) {
          const auto roff = al_fx_add(al_fx_add(be, off), int64_t{8});
          return std::make_tuple(xav_vk_set(
            vk,
            dst,
            xav_frame_load_kind(
              roff,
              int64_t{-16},
              rslots,
              xav_amir_is_gc_slot_p(framed, has_pushi, nslots, roff)
            )
          ), rslots, xav_nfx_put(
            nfx,
            dst,
            al_and(
              ((roff & int64_t{7}) == int64_t{0}),
              [&]() -> AlVal {
                return [&]() -> AlVal {
                  const auto rt = xav_rs_get(rslots, roff);
                  return (al_eq(rt, al_sym("nfx")) || al_eq(rt, al_sym("nfx-nil")));
                }();
              }
            )
          ));
        } else if (al_is_int(be)) {
          return std::make_tuple(xav_vk_set(vk, dst, int64_t{2}), rslots, xav_nfx_clr(nfx, dst));
        } else {
          return std::make_tuple(xav_vk_set(vk, dst, int64_t{3}), rslots, xav_nfx_clr(nfx, dst));
        }
      }
      case int64_t{3}:
      {
        const auto b = xav_i1(ins);
        if (al_truthy(xav_fpm_bare_p(fpm)) && (!(b == int64_t{4})) && (!(b == int64_t{5}))) {
          return std::make_tuple(vk, rslots, nfx);
        } else {
          return xav_amir_vk_mov_mr(ins, rsp, framed, amask, aux, vk, rslots, nfx, fpm, cd);
        }
      }
      default: break;
    }
  }
  return xav_amir_update_vkind_b(
    ins,
    prev_ins,
    prev_vk,
    prev_aux,
    prev_nfx,
    rsp,
    framed,
    has_pushi,
    nslots,
    amask,
    aux,
    vk,
    rslots,
    nfx,
    code_lbls,
    fpm,
    cd
  );
}

/// Continues xav-amir-update-vkind for partial, lock RMW and float/SIMD stores over AIR slots; others defer to xav-update-vkind.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_amir_update_vkind_b(std::vector<AlVal> ins, auto prev_ins, int64_t prev_vk, [[maybe_unused]] int64_t prev_aux, int64_t prev_nfx, int64_t rsp, bool framed, bool has_pushi, int64_t nslots, int64_t amask, int64_t aux, int64_t vk, XaiRslotsMap rslots, int64_t nfx, XaiStrSet code_lbls, XaiFpMap fpm, int64_t cd) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{39}:
      case int64_t{144}:
      case int64_t{136}:
      {
        return xav_amir_vk_partial_mr(
          ins,
          [&]() -> AlVal {
            const auto xar_case_k_2 = op;
            if (al_is_int(xar_case_k_2)) {
              switch (al_int(xar_case_k_2)) {
                case int64_t{136}:
                {
                  return int64_t{4};
                }
                case int64_t{144}:
                {
                  return int64_t{2};
                }
                default: break;
              }
            }
            return int64_t{1};
          }(),
          rsp,
          framed,
          amask,
          aux,
          vk,
          rslots,
          nfx,
          fpm,
          cd
        );
      }
      case int64_t{72}:
      case int64_t{73}:
      case int64_t{74}:
      {
        const auto base = xav_i1(ins);
        const auto off = xav_i2(ins);
        const auto src = xav_i3(ins);
        const auto d = al_if((op == int64_t{74}), [&]() { return int64_t{0}; }, [&]() { return src; });
        const auto be = xav_fp_base_ea(base, rsp, framed, fpm);
        const auto fp = al_and(framed, [&]() -> AlVal { return al_is_int(be); });
        const auto roff = al_if(al_truthy(fp), [&]() { return al_fx_add(al_fx_add(be, off), int64_t{8}); }, [&]() { return int64_t{0}; });
        const auto lk = [&]() -> AlVal {
          if (al_eq(be, al_sym("raw"))) {
            return int64_t{2};
          } else if (al_truthy(fp)) {
            return xav_frame_load_kind(
              roff,
              int64_t{-16},
              rslots,
              xav_amir_is_gc_slot_p(framed, has_pushi, nslots, roff)
            );
          } else if (al_is_int(be)) {
            return int64_t{2};
          } else {
            return int64_t{3};
          }
        }();
        const auto dk = al_if((op == int64_t{74}), [&]() { return xav_vk_join1(lk, xav_vk_get(vk, int64_t{0})); }, [&]() { return lk; });
        const auto ln = al_and(
          fp,
          [&]() -> AlVal {
            return al_and(
              ((roff & int64_t{7}) == int64_t{0}),
              [&]() -> AlVal {
                return [&]() -> AlVal {
                  const auto rt = xav_rs_get(rslots, roff);
                  return (al_eq(rt, al_sym("nfx")) || al_eq(rt, al_sym("nfx-nil")));
                }();
              }
            );
          }
        );
        const auto dnfx = al_if((op == int64_t{74}), [&]() { return al_or(ln, [&]() -> AlVal { return xav_nfx_p(nfx, int64_t{0}); }); }, [&]() { return ln; });
        const auto nrslots = al_if(al_truthy(fp), [&]() { return xav_amir_rmw_rslots(op, roff, src, amask, aux, nfx, rslots, fpm, cd); }, [&]() { return rslots; });
        return std::make_tuple(xav_vk_set(vk, d, dk), nrslots, xav_nfx_put(nfx, d, dnfx));
      }
      case int64_t{96}:
      case int64_t{98}:
      case int64_t{107}:
      case int64_t{115}:
      case int64_t{122}:
      case int64_t{128}:
      case int64_t{151}:
      {
        const auto base = xav_i1(ins);
        const auto off = xav_i2(ins);
        const auto width = [&]() -> AlVal {
          const auto xar_case_k_2 = op;
          if (al_is_int(xar_case_k_2)) {
            switch (al_int(xar_case_k_2)) {
              case int64_t{115}:
              {
                return int64_t{4};
              }
              case int64_t{96}:
              {
                return int64_t{8};
              }
              case int64_t{98}:
              case int64_t{151}:
              {
                return int64_t{16};
              }
              default: break;
            }
          }
          return int64_t{32};
        }();
        const auto be = xav_fp_base_ea(base, rsp, framed, fpm);
        if (framed && al_is_int(be)) {
          const auto roff = al_fx_add(al_fx_add(be, off), int64_t{8});
          if ((op == int64_t{96}) && ((roff & int64_t{7}) == int64_t{0}) && (roff <= int64_t{-16})) {
            return std::make_tuple(vk, xav_rs_put(
              rslots,
              roff,
              al_if(al_truthy(xav_cd_k57_p(cd)), [&]() { return al_sym("adr"); }, [&]() { return true; })
            ), nfx);
          } else {
            const auto r1 = xav_amir_taint_store_range(roff, al_fx_add(roff, width), rslots);
            return std::make_tuple(vk, al_if((!al_truthy(xav_cd_k57_p(cd))), [&]() { return r1; }, [&]() { return xav_amir_adr_store_range(xav_align_down_8(roff), al_fx_add(roff, width), r1); }), nfx);
          }
        } else {
          return std::make_tuple(vk, rslots, nfx);
        }
      }
      case int64_t{63}:
      case int64_t{64}:
      {
        const auto r = xav_i1(ins);
        if (al_truthy(xav_amir_adr_reg_p(int64_t{0}, amask, aux, fpm, cd)) ||
          al_truthy(xav_amir_adr_reg_p(r, amask, aux, fpm, cd))) {
          return std::make_tuple(xav_vk_set(xav_vk_set(vk, int64_t{0}, int64_t{2}), int64_t{2}, int64_t{2}), rslots, xav_nfx_clr(xav_nfx_clr(nfx, int64_t{0}), int64_t{2}));
        } else {
          return xav_update_vkind(
            ins,
            prev_ins,
            prev_vk,
            prev_nfx,
            rsp,
            framed,
            nslots,
            vk,
            rslots,
            nullptr,
            nfx,
            code_lbls,
            fpm
          );
        }
      }
      default: break;
    }
  }
  return xav_update_vkind(
    ins,
    prev_ins,
    prev_vk,
    prev_nfx,
    rsp,
    framed,
    nslots,
    vk,
    rslots,
    nullptr,
    nfx,
    code_lbls,
    fpm
  );
}

/// GPR whose value `ins` copies out of the general registers into memory, a push slot or an XMM register, or -1:
/// every GPR store (qword, dword, word and byte, rip-relative, gs:, indexed, xadd/xchg/cmpxchg), push, and the
/// GPR-to-XMM movq/cvtsi2sd (79/92). A frame address copied there would reload with no frame provenance.
[[nodiscard]] int64_t xav_amir_escape_src(std::vector<AlVal> ins) {
  const auto xar_case_k = al_head(ins);
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{3}:
      case int64_t{39}:
      case int64_t{41}:
      case int64_t{43}:
      case int64_t{45}:
      case int64_t{188}:
      case int64_t{190}:
      case int64_t{248}:
      case int64_t{72}:
      case int64_t{73}:
      case int64_t{74}:
      case int64_t{136}:
      case int64_t{144}:
      {
        return xav_i3(ins);
      }
      case int64_t{17}:
      case int64_t{71}:
      case int64_t{79}:
      case int64_t{92}:
      case int64_t{259}:
      {
        return xav_i2(ins);
      }
      case int64_t{18}:
      {
        return xav_i1(ins);
      }
      case int64_t{243}:
      case int64_t{244}:
      {
        return int64_t{0};
      }
      default: break;
    }
  }
  return int64_t{-1};
}

/// The only frame addresses a GPR may hand out: the canonical prologue `push rbp` (the caller's frame pointer, checked
/// by the push rules), rbp and rsp saved into the free catch record h.catch.enter fills (`[slot+8]` and `[slot+16]`
/// through an exact 'cslot base, see xav-fpm-tc-kind; never a copy, a lea result or another register), and the
/// multi-value marker `gs:[224]` set to the caller's post-return rsp (exactly entry_rsp + 8).
[[nodiscard]] bool xav_amir_escape_allowed_p(std::vector<AlVal> ins, int64_t rsp, bool framed, XaiFpMap fpm) {
  const auto op = al_head(ins);
  if (op == int64_t{18}) {
    return (xav_i1(ins) == int64_t{5});
  } else if (op == int64_t{3}) {
    return (al_eq(xav_fpm_tc_kind(fpm, xav_i1(ins)), al_sym("cslot")) &&
      ((al_equal(xav_i2(ins), int64_t{8}) && (xav_i3(ins) == int64_t{5})) ||
        (al_equal(xav_i2(ins), int64_t{16}) && (xav_i3(ins) == int64_t{4}))));
  } else if (op == int64_t{71}) {
    return (al_equal(xav_i1(ins), int64_t{224}) &&
      al_equal(xav_fp_base_ea(xav_i2(ins), rsp, framed, fpm), int64_t{8}));
  } else {
    return false;
  }
}

/// Frame-escape check: "", or why `ins` copies a frame-derived GPR out of the register file outside
/// xav-amir-escape-allowed-p (its reload, pop or XMM round trip would carry no frame provenance).
[[nodiscard]] std::string xav_amir_escape_err(std::vector<AlVal> ins, int64_t rsp, bool framed, XaiFpMap fpm) {
  const auto src = xav_amir_escape_src(ins);
  if (src < int64_t{0}) {
    return "";
  } else if (al_is_null(xav_fp_base_ea(src, rsp, framed, fpm))) {
    return "";
  } else if (xav_amir_escape_allowed_p(ins, rsp, framed, fpm)) {
    return "";
  } else if (al_head(ins) == int64_t{18}) {
    return "frame-derived address escapes through push";
  } else if ((al_head(ins) == int64_t{79}) ||
    (al_head(ins) == int64_t{92}) ||
    (al_head(ins) == int64_t{259})) {
    return "frame-derived address escapes into an XMM register";
  } else {
    return "frame-derived address escapes through a memory store";
  }
}

/// TC escape check: "" or why `ins` copies a TC-derived GPR (any kind, offset or 'raw) out of the register file,
/// where a reload, pop or XMM round trip would carry no TC provenance. The only exits are the h.catch.enter prev link
/// (an exact 'ctop stored at `[cslot+0]`) and gs:[208] (xav-amir-implicit-mem-err admits only an exact 'cslot or
/// 'cprev there).
[[nodiscard]] std::string xav_amir_tc_escape_err(std::vector<AlVal> ins, XaiFpMap fpm) {
  if (al_truthy(xav_fpm_bare_p(fpm))) {
    return "";
  } else {
    const auto src = xav_amir_escape_src(ins);
    const auto op = al_head(ins);
    if (src < int64_t{0}) {
      return "";
    } else if (al_is_null(xav_fpm_tc_prov(fpm, src))) {
      return "";
    } else if ((op == int64_t{3}) &&
      al_eq(xav_fpm_tc_kind(fpm, xav_i1(ins)), al_sym("cslot")) &&
      al_equal(xav_i2(ins), int64_t{0}) &&
      al_eq(xav_fpm_tc_kind(fpm, src), al_sym("ctop"))) {
      return "";
    } else if ((op == int64_t{71}) && al_equal(xav_i1(ins), int64_t{208})) {
      return "";
    } else if (op == int64_t{18}) {
      return "thread-context address escapes through push";
    } else if ((op == int64_t{79}) || (op == int64_t{92}) || (op == int64_t{259})) {
      return "thread-context address escapes into an XMM register";
    } else {
      return "thread-context address escapes through a memory store";
    }
  }
}

/// True when unprivileged MIR store `ins` (through a 'tcb base, or directly with `gs:` op 71/150) may write the
/// thread-context bytes `[off, off+w)`: mv-count and mv-marker gs:[216..232) (a write there forgets the multi-value
/// proofs, xav-amir-step-inst), mv-roots gs:[232..264), the sandbox fuel gs:[328] only as the direct qword `mov` the
/// fuel tick makes (whose value xav-amir-cfi-sink-err requires to be the current fuel minus a positive immediate, so
/// guest code can never reset or raise its budget), extra-args gs:[512..8704),
/// extra-argc gs:[200] only as an immediate qword count in 0..1024 (every collection scans gs:[512 .. 512 + 8*count) as
/// roots, so a larger count would make it scan the catch records, the arena stack and memory past the TC block), and,
/// as the direct qword stores of exactly r12 / r13 that `call.ext` makes, the FFI heap pointer and limit gs:[70016] /
/// gs:[70024]. Every other byte is runtime state no unprivileged code may write: the TC base, the GC heap words, the
/// sandbox mode, budgets and xa-try / rt_sb_longjmp unwind record gs:[320..512) (saved rbp, rsp, rip, rbx, r14, r15),
/// the capability mask, the stack limits, the actor hook and arena words, both catch-record stacks and the FFI frame
/// chain; gs:[208] has its own catch-record rules.
[[nodiscard]] bool xav_tc_writable_p(std::vector<AlVal> ins, int64_t off, int64_t w) {
  const auto op = al_head(ins);
  const auto end = al_fx_add(off, w);
  const auto imm = [&]() -> AlVal {
    if (op == int64_t{150}) {
      return al_nth(int64_t{2}, ins);
    } else if (op == int64_t{142}) {
      return al_nth(int64_t{3}, ins);
    } else {
      return nullptr;
    }
  }();
  return (((off >= int64_t{216}) && (end <= int64_t{264})) ||
    ((op == int64_t{71}) && (off == int64_t{328})) ||
    ((off >= int64_t{512}) && (end <= int64_t{8704})) ||
    ((off == int64_t{200}) &&
      (w == int64_t{8}) &&
      al_is_int(imm) &&
      (imm >= int64_t{0}) &&
      (imm <= int64_t{1024})) ||
    ((op == int64_t{71}) &&
      (off == int64_t{70016}) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{12})) ||
    ((op == int64_t{71}) &&
      (off == int64_t{70024}) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{13})));
}

/// True when the `w` thread-context bytes at `off` overlap extra-argc gs:[200], the GC root count of extra-args.
// local
[[nodiscard]] bool xav_tc_argc_overlap_p(int64_t off, int64_t w) {
  return ((off < int64_t{208}) && (al_fx_add(off, w) > int64_t{200}));
}

/// Write check for a `w`-byte store at `[base+disp]` through a TC-derived base: "" or why it is refused. An unknown
/// base, offset or displacement fails closed, and so does any write into an active catch record ('ctop, 'cprev);
/// through 'tcb a write may not touch gs:[0], the catch chain gs:[208], either catch-record stack, bytes outside the
/// 128 KiB TC block or any other word outside xav-tc-writable-p; through 'cslot it must fill one field of the free
/// record as h.catch.enter does (xav-amir-cslot-write-err).
[[nodiscard]] std::string xav_amir_tc_write_err(std::vector<AlVal> ins, int64_t base, auto disp, int64_t w, XaiFpMap fpm, bool hlbl_p) {
  const auto p = xav_fpm_tc_prov(fpm, base);
  if (al_is_null(p)) {
    return "";
  } else if ((!al_is_pair(p)) ||
    (!al_is_int(al_tail(p))) ||
    (!(al_is_int(disp) && (disp >= int64_t{-1000000000}) && (disp <= int64_t{1000000000})))) {
    return "store through thread-context address of unknown offset";
  } else {
    const auto e = al_fx_add(al_tail(p), disp);
    const auto end = al_fx_add(e, w);
    if (al_eq(al_head(p), al_sym("tcb"))) {
      if ((e < int64_t{8}) && (end > int64_t{0})) {
        return "forbidden write to thread-context base gs:[0]";
      } else if ((e < int64_t{216}) && (end > int64_t{208})) {
        return "catch chain gs:[208] set to a value that is not a catch record";
      } else if (al_truthy(xav_tc_catch_stack_overlap_p(e, w))) {
        return "forbidden write into the catch-record stack through gs:[0]";
      } else if ((e < int64_t{0}) || (end > int64_t{131072})) {
        return "store through thread-context address outside the TC block";
      } else if (xav_tc_writable_p(ins, e, w)) {
        return "";
      } else if (xav_tc_argc_overlap_p(e, w)) {
        return "extra-argc gs:[200] set to anything but an immediate count in 0..1024";
      } else {
        return al_cat("forbidden write to private thread-context slot gs:[", al_str(e), "] through gs:[0]");
      }
    } else if (al_eq(al_head(p), al_sym("cslot"))) {
      return xav_amir_cslot_write_err(ins, e, w, fpm, hlbl_p);
    } else {
      return "forbidden write into an active catch record";
    }
  }
}

/// Free catch-record write check at record offset `e` (`w` bytes) through 'cslot: only a qword `mov` filling one of the
/// four h.catch.enter fields with its value, the prev link (an exact 'ctop), rbp, rsp or the handler (`hlbl-p`: a local
/// code label materialized by lea-rip earlier in the block, which xav-amir-exec-blk gives a catch edge), so an unwind
/// can neither restore a forged rbp/rsp nor resume at an unverified address on this frame's stack; and only once the
/// free slot is proven inside the catch-record stack (fpm key 34 'cbound: the chain is empty, or the h.catch.enter
/// depth check passed, xav-amir-cbound-blk), so a record never lands on the TC words past the stack's end.
[[nodiscard]] std::string xav_amir_cslot_write_err(std::vector<AlVal> ins, int64_t e, int64_t w, XaiFpMap fpm, bool hlbl_p) {
  const auto src = al_if((al_head(ins) == int64_t{3}), [&]() { return al_nth(int64_t{3}, ins); }, [&]() { return int64_t{-1}; });
  if ((src < int64_t{0}) || (!(w == int64_t{8}))) {
    return "malformed write into the free catch record";
  } else if ((e == int64_t{0}) && (!(al_eq(xav_fpm_tc_kind(fpm, src), al_sym("ctop"))))) {
    return "catch record prev link is not the catch chain top";
  } else if ((e == int64_t{8}) && (!(src == int64_t{5}))) {
    return "catch record saved rbp is not rbp";
  } else if ((e == int64_t{16}) && (!(src == int64_t{4}))) {
    return "catch record saved rsp is not rsp";
  } else if ((e == int64_t{24}) && (!hlbl_p)) {
    return "catch record handler is not a local code label";
  } else if (!((e == int64_t{0}) || (e == int64_t{8}) || (e == int64_t{16}) || (e == int64_t{24}))) {
    return "malformed write into the free catch record";
  } else if (!(al_eq(al_map_get_or(fpm, int64_t{34}, nullptr), al_sym("cbound")))) {
    return "catch record slot not proven inside the catch-record stack (missing catch depth check)";
  } else {
    return "";
  }
}

/// Install check for gs:[208] := the free 'cslot: "" when all four h.catch.enter fields of this record were written
/// since gs:[208] last changed (fpm key 33, xav-amir-cslot-fill-step) and its saved rsp is the rsp at the lea-rip of
/// its handler; else why not, since an unwind would restore a stale rbp/rsp/handler or an rsp the handler was not
/// materialized for.
[[nodiscard]] std::string xav_amir_cslot_install_err(XaiFpMap fpm) {
  const auto fs = al_map_get_or(fpm, int64_t{33}, nullptr);
  if (!(al_is_pair(fs) && al_equal(al_nth(int64_t{0}, fs), int64_t{15}))) {
    return "catch record installed before its four h.catch.enter fields were written";
  } else if (!(al_equal(al_nth(int64_t{1}, fs), al_nth(int64_t{2}, fs)))) {
    return "catch record saved rsp differs from the rsp of its handler's catch edge";
  } else {
    return "";
  }
}

/// Fill state of the free catch record after `ins` (fpm key 33, `(mask saved-rsp handler-rsp handler-label)`), from the
/// state `fpm` before it into `fpm1`: a `mov` through a 'cslot base (already checked by xav-amir-cslot-write-err)
/// records the h.catch.enter field it filled (bit 1 prev link, 2 rbp, 4 rsp, 8 handler), the rsp it saved, and for the
/// handler the rsp at its lea-rip and its local label (the 4th and 3rd elements of the synthetic lea-rip `prev-ins`,
/// xav-amir-lrip-prev), which xav-amir-cstack-step pushes on the catch stack at the install.
[[nodiscard]] XaiFpMap xav_amir_cslot_fill_step(std::vector<AlVal> ins, auto prev_ins, int64_t rsp, XaiFpMap fpm, XaiFpMap fpm1) {
  const auto p = al_if((al_head(ins) == int64_t{3}), [&]() { return xav_fpm_tc_prov(fpm, al_nth(int64_t{1}, ins)); }, [&]() { return nullptr; });
  const auto disp = al_nth(int64_t{2}, ins);
  if (!(al_is_pair(p) &&
    al_eq(al_head(p), al_sym("cslot")) &&
    al_is_int(al_tail(p)) &&
    al_is_int(disp) &&
    (disp >= int64_t{-1000000000}) &&
    (disp <= int64_t{1000000000}))) {
    return fpm1;
  } else {
    const auto e = al_fx_add(al_tail(p), disp);
    const auto old = al_map_get_or(fpm, int64_t{33}, nullptr);
    const auto fs = al_if(al_is_pair(old), [&]() { return old; }, [&]() { return al_list(int64_t{0}, nullptr, nullptr, nullptr); });
    const auto mask = al_nth(int64_t{0}, fs);
    if (e == int64_t{0}) {
      return al_put(fpm1, int64_t{33}, al_list(
        (mask | int64_t{1}),
        al_nth(int64_t{1}, fs),
        al_nth(int64_t{2}, fs),
        al_nth(int64_t{3}, fs)
      ));
    } else if (e == int64_t{8}) {
      return al_put(fpm1, int64_t{33}, al_list(
        (mask | int64_t{2}),
        al_nth(int64_t{1}, fs),
        al_nth(int64_t{2}, fs),
        al_nth(int64_t{3}, fs)
      ));
    } else if (e == int64_t{16}) {
      return al_put(fpm1, int64_t{33}, al_list((mask | int64_t{4}), rsp, al_nth(int64_t{2}, fs), al_nth(int64_t{3}, fs)));
    } else if (e == int64_t{24}) {
      return al_put(fpm1, int64_t{33}, al_list(
        (mask | int64_t{8}),
        al_nth(int64_t{1}, fs),
        al_if((al_is_pair(prev_ins) && (xav_list_len(prev_ins) >= int64_t{4})), [&]() { return al_nth(int64_t{3}, prev_ins); }, [&]() { return rsp; }),
        al_if(al_is_pair(prev_ins), [&]() { return al_nth(int64_t{2}, prev_ins); }, [&]() { return nullptr; })
      ));
    } else {
      return fpm1;
    }
  }
}

/// Catch stack after `ins` (fpm key 35: the records this function installed and has not popped, innermost first, each
/// `(handler-label . saved-rsp)`), from the state `fpm` before it into `fpm1`: gs:[208] := the free 'cslot (its install
/// check passed) pushes the record, gs:[208] := 'cprev pops the innermost one (xav-amir-implicit-mem-err refuses a pop
/// of a record this function did not install). Every verified function returns or tail-jumps with an empty catch stack,
/// so a call leaves gs:[208] as it was and an unwind into a handler of this function comes only from its own throw
/// points (xav-amir-throw-edge).
[[nodiscard]] XaiFpMap xav_amir_cstack_step(std::vector<AlVal> ins, XaiFpMap fpm, XaiFpMap fpm1) {
  if (!((al_head(ins) == int64_t{71}) && al_equal(al_nth(int64_t{1}, ins), int64_t{208}))) {
    return fpm1;
  } else {
    const auto kind = xav_fpm_tc_kind(fpm, al_nth(int64_t{2}, ins));
    const auto cs = al_map_get_or(fpm, int64_t{35}, nullptr);
    if (al_eq(kind, al_sym("cslot"))) {
      const auto fs = al_map_get_or(fpm, int64_t{33}, nullptr);
      return al_put(fpm1, int64_t{35}, al_cons(al_cons(al_nth(int64_t{3}, fs), al_nth(int64_t{1}, fs)), cs));
    } else if (al_eq(kind, al_sym("cprev")) && al_is_pair(cs)) {
      if (al_is_pair(al_tail(cs))) {
        return al_put(fpm1, int64_t{35}, al_tail(cs));
      } else if (al_has(fpm1, int64_t{35})) {
        return al_del(fpm1, int64_t{35});
      } else {
        return fpm1;
      }
    } else {
      return fpm1;
    }
  }
}

/// True when mov-mr `ins` stores the register that `prev-ins` (the same-block lea-rip provenance, xav-amir-lrip-prev)
/// just loaded with the address of a non-entry local block label: the only handler a catch record may name (the entry
/// block is entered only by calls and tail transfers, so it gets no handler registration edge, xav-amir-exec-blk).
[[nodiscard]] bool xav_amir_hlbl_p(std::vector<AlVal> ins, auto prev_ins, XaiStrIntMap l2b) {
  return ((al_head(ins) == int64_t{3}) &&
    al_is_pair(prev_ins) &&
    al_eq(al_head(prev_ins), int64_t{15}) &&
    al_equal(al_nth(int64_t{1}, prev_ins), al_nth(int64_t{3}, ins)) &&
    (al_is_str(al_nth(int64_t{2}, prev_ins)) || al_is_int(al_nth(int64_t{2}, prev_ins))) &&
    al_truthy([&]() -> AlVal {
      const auto k = xav_lbl_key(al_nth(int64_t{2}, prev_ins));
      return (al_has(l2b, k) && (al_get(l2b, k) > int64_t{0}));
    }()));
}

/// Direct `gs:` store check (op 71/150) at an offset outside gs:[0..8) and the catch chain gs:[201..216), which
/// xav-amir-implicit-mem-err checks first: "" or why it is refused (either catch-record stack, bytes outside the TC
/// block, or any word outside xav-tc-writable-p).
[[nodiscard]] std::string xav_amir_gs_store_err(std::vector<AlVal> ins) {
  const auto off = al_nth(int64_t{1}, ins);
  if (!al_is_int(off)) {
    return "direct gs: write at a non-constant offset";
  } else if (al_truthy(xav_tc_catch_stack_overlap_p(off, int64_t{8}))) {
    return "forbidden direct gs: write into the catch-record stack";
  } else if ((off < int64_t{0}) || (al_fx_add(off, int64_t{8}) > int64_t{131072})) {
    return "direct gs: write outside the 128 KiB thread-context block";
  } else if (xav_tc_writable_p(ins, off, int64_t{8})) {
    return "";
  } else if (xav_tc_argc_overlap_p(off, int64_t{8})) {
    return "extra-argc gs:[200] set to anything but an immediate count in 0..1024";
  } else {
    return al_cat("forbidden direct gs: write to private thread-context slot gs:[", al_str(off), "]");
  }
}

/// Memory written behind the frame checks' back: a frame or thread-context address, or a local code label or jump-table
/// address (fpm key 36), handed to an instruction that copies or writes through it on its own (`rep movs` via rsi and
/// rdi; `syscall` via the pointer arguments rdi, rsi, rdx, r10, r8 and r9), an exact label address (fpm key 37) as a
/// `rep movs` pointer (the destination rdi or the source rsi) or a `syscall` argument (whose result the kernel may set
/// to it, unmarked), and direct `gs:` stores (op 71/150),
/// checked like stores through 'tcb: never the thread-context self-pointer `gs:[0]`, a catch chain `gs:[208]` written
/// unaligned or set to anything but a catch record ('cprev popping a record this function installed, or a 'cslot
/// record whose four fields are written and consistent, xav-amir-cslot-install-err; never 0, which would drop the
/// callers' records), which would turn the catch-record save of rbp/rsp into a store anywhere, and no other word
/// outside xav-tc-writable-p (xav-amir-gs-store-err). "", or why.
[[nodiscard]] std::string xav_amir_implicit_mem_err(std::vector<AlVal> ins, XaiFpMap fpm) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{54}:
      case int64_t{55}:
      {
        if (!((xav_fp_mask(fpm) & int64_t{192}) == int64_t{0})) {
          return "rep movs through a frame-derived rsi/rdi";
        } else if (al_truthy(xav_tc_any_p(fpm, int64_t{192}, int64_t{0}))) {
          return "rep movs through a thread-context rsi/rdi";
        } else if ((al_len(fpm) > int64_t{0}) &&
          (!((al_map_get_or(fpm, int64_t{36}, int64_t{0}) & int64_t{192}) == int64_t{0}))) {
          return "rep movs through a local code label or jump-table rsi/rdi";
        } else if ((al_len(fpm) > int64_t{0}) &&
          (!((al_map_get_or(fpm, int64_t{37}, int64_t{0}) & int64_t{128}) == int64_t{0}))) {
          return "rep movs writes through a rip-relative label address in rdi";
        } else if ((al_len(fpm) > int64_t{0}) &&
          (!((al_map_get_or(fpm, int64_t{37}, int64_t{0}) & int64_t{64}) == int64_t{0}))) {
          return "rep movs reads through a rip-relative label address in rsi";
        } else {
          return "";
        }
      }
      case int64_t{243}:
      case int64_t{244}:
      {
        if (!((xav_fp_mask(fpm) & int64_t{128}) == int64_t{0})) {
          return "rep stos through a frame-derived rdi";
        } else if (al_truthy(xav_tc_any_p(fpm, int64_t{128}, int64_t{0}))) {
          return "rep stos through a thread-context rdi";
        } else if ((al_len(fpm) > int64_t{0}) &&
          (!((al_map_get_or(fpm, int64_t{36}, int64_t{0}) & int64_t{128}) == int64_t{0}))) {
          return "rep stos through a local code label or jump-table rdi";
        } else if ((al_len(fpm) > int64_t{0}) &&
          (!((al_map_get_or(fpm, int64_t{37}, int64_t{0}) & int64_t{128}) == int64_t{0}))) {
          return "rep stos writes through a rip-relative label address in rdi";
        } else {
          return "";
        }
      }
      case int64_t{53}:
      {
        if (!((xav_fp_mask(fpm) & int64_t{1988}) == int64_t{0})) {
          return "frame-derived address passed to syscall";
        } else if (al_truthy(xav_tc_any_p(fpm, int64_t{1988}, int64_t{0}))) {
          return "thread-context address passed to syscall";
        } else if ((al_len(fpm) > int64_t{0}) &&
          (!((al_map_get_or(fpm, int64_t{36}, int64_t{0}) & int64_t{1988}) == int64_t{0}))) {
          return "local code label passed to syscall";
        } else if ((al_len(fpm) > int64_t{0}) &&
          (!((al_map_get_or(fpm, int64_t{37}, int64_t{0}) & int64_t{1988}) == int64_t{0}))) {
          return "rip-relative label address passed to syscall";
        } else {
          return "";
        }
      }
      case int64_t{71}:
      case int64_t{150}:
      {
        const auto off = xav_i1(ins);
        if (al_is_int(off) && (off > int64_t{-8}) && (off < int64_t{8})) {
          return "forbidden write to thread-context base gs:[0]";
        } else if ((op == int64_t{71}) &&
          al_is_int(off) &&
          (off > int64_t{200}) &&
          (off < int64_t{216}) &&
          ((!(al_equal(off, int64_t{208}))) ||
            ((!(al_eq(xav_fpm_tc_kind(fpm, xav_i2(ins)), al_sym("cslot")))) &&
              (!(al_eq(xav_fpm_tc_kind(fpm, xav_i2(ins)), al_sym("cprev"))))))) {
          return "catch chain gs:[208] set to a value that is not a catch record";
        } else if ((op == int64_t{150}) && al_is_int(off) && (off > int64_t{200}) && (off < int64_t{216})) {
          return "catch chain gs:[208] cleared or set to a value that is not a catch record";
        } else if ((op == int64_t{71}) &&
          al_equal(off, int64_t{208}) &&
          al_eq(xav_fpm_tc_kind(fpm, xav_i2(ins)), al_sym("cslot"))) {
          return xav_amir_cslot_install_err(fpm);
        } else if ((op == int64_t{71}) &&
          al_equal(off, int64_t{208}) &&
          al_is_null(al_map_get_or(fpm, int64_t{35}, nullptr))) {
          return "catch chain gs:[208] popped below the catch records this function installed";
        } else if (al_equal(off, int64_t{208})) {
          return "";
        } else {
          return xav_amir_gs_store_err(ins);
        }
      }
      default: break;
    }
  }
  return "";
}

/// Running-count frames: return the rbp-relative offset if `ins` computes an address inside an uncounted GC slot
/// `[-8*(meta-ngc+1) .. gc-lo)` in a non-rbp/rsp GPR via `lea` (14), `add` (11), `sub` (12), `mov` (1), or `cmovcc` (76).
// local
[[nodiscard]] std::optional<int64_t> xav_amir_uncounted_gc_addr_off(std::vector<AlVal> ins, int64_t rsp, bool framed, XaiFpMap fpm, int64_t meta_ngc, int64_t gc_lo) {
  const auto op = al_head(ins);
  const auto fea = [&]() -> AlVal {
    const auto xar_case_k = op;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{14}:
        {
          const auto d = al_nth(int64_t{1}, ins);
          if ((d == int64_t{4}) || (d == int64_t{5})) {
            return nullptr;
          } else {
            const auto be = xav_fp_base_ea(al_nth(int64_t{2}, ins), rsp, framed, fpm);
            if (al_is_int(be)) {
              return xav_fpm_add_off(be, al_nth(int64_t{3}, ins));
            } else {
              return nullptr;
            }
          }
        }
        case int64_t{11}:
        {
          const auto d = al_nth(int64_t{1}, ins);
          if ((!(d == int64_t{4})) && (!(d == int64_t{5})) && al_has(fpm, d)) {
            const auto be = al_get(fpm, d);
            if (al_is_int(be)) {
              return xav_fpm_add_off(be, al_nth(int64_t{2}, ins));
            } else {
              return nullptr;
            }
          } else {
            return nullptr;
          }
        }
        case int64_t{12}:
        {
          const auto d = al_nth(int64_t{1}, ins);
          const auto imm = al_nth(int64_t{2}, ins);
          if ((!(d == int64_t{4})) &&
            (!(d == int64_t{5})) &&
            al_has(fpm, d) &&
            al_is_int(imm) &&
            (imm >= int64_t{-1000000000}) &&
            (imm <= int64_t{1000000000})) {
            const auto be = al_get(fpm, d);
            if (al_is_int(be)) {
              return xav_fpm_add_off(be, al_fx_sub(int64_t{0}, imm));
            } else {
              return nullptr;
            }
          } else {
            return nullptr;
          }
        }
        case int64_t{1}:
        {
          const auto d = al_nth(int64_t{1}, ins);
          if ((d == int64_t{4}) || (d == int64_t{5})) {
            return nullptr;
          } else {
            return xav_fp_base_ea(al_nth(int64_t{2}, ins), rsp, framed, fpm);
          }
        }
        case int64_t{76}:
        {
          const auto d = al_nth(int64_t{2}, ins);
          if ((d == int64_t{4}) || (d == int64_t{5})) {
            return nullptr;
          } else {
            return xav_fp_base_ea(al_nth(int64_t{3}, ins), rsp, framed, fpm);
          }
        }
        default: break;
      }
    }
    return nullptr;
  }();
  if (al_is_int(fea)) {
    const auto loff = al_fx_add(fea, int64_t{8});
    if ((loff >= al_fx_mul(int64_t{-8}, al_fx_add(meta_ngc, int64_t{1}))) && (loff < gc_lo)) {
      return loff;
    } else {
      return std::nullopt;
    }
  } else {
    return std::nullopt;
  }
}

/// Running-count frames: return an error suffix (or `""`) if any GPR in `fpm` points into an uncounted GC slot
/// `[-8*(meta-ngc+1) .. gc-lo)` (address formed at a higher count and kept across a count-lowering store) or if a
/// SysV call-argument register (`rax/rcx/rdx/rsi/rdi/r8/r9`) holds a frame address of unknown offset (`'raw`) while
/// uncounted GC slots exist (`nslots < meta-ngc`), blocking ALU/`lea-sib` bypasses of the uncounted GC-slot check.
// local
[[nodiscard]] std::string xav_amir_fpm_uncounted_gc_err(XaiFpMap fpm, int64_t r, int64_t nslots, int64_t meta_ngc, int64_t gc_lo) {
  if ((r >= int64_t{16}) || al_truthy(xav_fpm_bare_p(fpm))) {
    return "";
  } else if (al_has(fpm, r)) {
    const auto v = al_get(fpm, r);
    if (al_is_int(v)) {
      const auto loff = al_fx_add(v, int64_t{8});
      if ((loff >= al_fx_mul(int64_t{-8}, al_fx_add(meta_ngc, int64_t{1}))) && (loff < gc_lo)) {
        return al_cat("address of GC slot [rbp", al_str(loff), "] escapes outside the counted window (nslots=", al_str(nslots), ")");
      } else {
        return xav_amir_fpm_uncounted_gc_err(fpm, al_fx_add(r, int64_t{1}), nslots, meta_ngc, gc_lo);
      }
    } else if (al_eq(v, al_sym("raw")) &&
      (nslots < meta_ngc) &&
      (!((int64_t{967} & xav_bit(r)) == int64_t{0}))) {
      return al_cat("frame-derived address of unknown offset in ", xav_reg_name(r), " escapes at GC call outside the counted window (nslots=", al_str(nslots), ")");
    } else {
      return xav_amir_fpm_uncounted_gc_err(fpm, al_fx_add(r, int64_t{1}), nslots, meta_ngc, gc_lo);
    }
  } else {
    return xav_amir_fpm_uncounted_gc_err(fpm, al_fx_add(r, int64_t{1}), nslots, meta_ngc, gc_lo);
  }
}

/// True when a `w`-byte store at `[base+disp]` goes through a 'tcb base into the multi-value words gs:[208..232)
/// (mv-count gs:[216], mv-marker gs:[224]), whose proofs (flags 4096/8192/16384) assume only a callee's return set
/// them, so the store must forget them like a direct `gs:` store does.
[[nodiscard]] bool xav_amir_tcb_mv_write_p(XaiFpMap fpm, int64_t base, auto disp, int64_t w) {
  const auto p = xav_fpm_tc_prov(fpm, base);
  return (al_is_pair(p) &&
    al_eq(al_head(p), al_sym("tcb")) &&
    al_is_int(al_tail(p)) &&
    al_is_int(disp) &&
    (disp >= int64_t{-1000000000}) &&
    (disp <= int64_t{1000000000}) &&
    al_truthy([&]() -> AlVal {
      const auto e = al_fx_add(al_tail(p), disp);
      return ((e < int64_t{232}) && (al_fx_add(e, w) > int64_t{208}));
    }()));
}

/// Provenance state in which `ins` is stepped when it completes a pair whose result never depends on the old value of
/// its destination `d`: `setcc d` + `movzx d` (0 or 1), and `bsf`/`bsr d, s` + `cmove d, t` with `s` and `t` both
/// distinct from `d` (a zero source, the only case where bsf/bsr keep `d`, takes `t`). `d` then carries only what the
/// first instruction derived from `s` ('raw of each kind `s` has), so the destination read of xav-amir-rw-masks taints
/// only where the old value can survive; any other instruction is stepped in `fpm` itself.
[[nodiscard]] XaiFpMap xav_amir_pair_fpm(std::vector<AlVal> ins, auto prev_ins, XaiFpMap fpm) {
  const auto op = al_head(ins);
  if (al_truthy(xav_amir_bsx_nz_p(ins, fpm))) {
    const auto d = al_nth(int64_t{1}, ins);
    const auto s = al_nth(int64_t{2}, ins);
    const auto f0 = xav_fpm_del_mask(fpm, xav_bit(d));
    const auto f1 = al_if(((xav_fp_mask(fpm) & xav_bit(s)) == int64_t{0}), [&]() { return f0; }, [&]() { return al_put(f0, d, al_sym("raw")); });
    if (al_has(fpm, al_fx_add(s, int64_t{16}))) {
      return al_put(f1, al_fx_add(d, int64_t{16}), al_sym("raw"));
    } else {
      return f1;
    }
  } else if (!al_is_pair(prev_ins)) {
    return fpm;
  } else if ((op == int64_t{141}) &&
    al_eq(al_head(prev_ins), int64_t{140}) &&
    al_equal(al_nth(int64_t{2}, prev_ins), al_nth(int64_t{1}, ins))) {
    return xav_fpm_del_mask(fpm, xav_bit(al_nth(int64_t{1}, ins)));
  } else if (xav_amir_bsx_cmove_p(ins, prev_ins)) {
    const auto d = al_nth(int64_t{2}, ins);
    const auto s = al_nth(int64_t{2}, prev_ins);
    const auto f0 = xav_fpm_del_mask(fpm, xav_bit(d));
    const auto f1 = al_if(((xav_fp_mask(fpm) & xav_bit(s)) == int64_t{0}), [&]() { return f0; }, [&]() { return al_put(f0, d, al_sym("raw")); });
    if (al_has(fpm, al_fx_add(s, int64_t{16}))) {
      return al_put(f1, al_fx_add(d, int64_t{16}), al_sym("raw"));
    } else {
      return f1;
    }
  } else {
    return fpm;
  }
}

/// `fpm` at an unwind for every GPR of `mask` from `r` up (the caller-saved GPRs a runtime call on the unwind path may
/// write): such a register holds either its old value or a runtime one, so one that held a frame or TC pointer becomes
/// a pointer of that kind and unknown offset ('raw) rather than untracked (a handler must not receive an rbp copy or the
/// TC base laundered), and an untracked one stays untracked.
[[nodiscard]] XaiFpMap xav_fpm_call_clobber(XaiFpMap fpm, int64_t mask, int64_t r) {
  if ((r >= int64_t{16}) || al_truthy(xav_fpm_bare_p(fpm))) {
    return fpm;
  } else if ((mask & xav_bit(r)) == int64_t{0}) {
    return xav_fpm_call_clobber(fpm, mask, al_fx_add(r, int64_t{1}));
  } else {
    const auto f1 = al_if(al_has(fpm, r), [&]() { return al_put(fpm, r, al_sym("raw")); }, [&]() { return fpm; });
    const auto f2 = al_if(al_has(f1, al_fx_add(r, int64_t{16})), [&]() { return al_put(f1, al_fx_add(r, int64_t{16}), al_sym("raw")); }, [&]() { return f1; });
    return xav_fpm_call_clobber(f2, mask, al_fx_add(r, int64_t{1}));
  }
}

/// True when GPR `r` of state `st` may be handed to a catch handler as a catch-return value: no frame or TC provenance,
/// no local code label or exact label address (fpm keys 36, 37), no defense-in-depth R2-03 extra address mark (`cd.adr`,
/// where all current `cd.adr` producers also leave vk raw: the handler receives it in an unmarked rax, see
/// xav-amir-handler-st), no call-clobbered dead value (`cd.dead`), and a value the handler may root (tagged or any),
/// never a raw or uninitialized word (a forged word stays forged in the handler, xav-amir-handler-dlv-cfi).
[[nodiscard]] bool xav_amir_deliver_ok_p(XaiAmirSt st, int64_t r) {
  const auto fpm = al_at_c<10>(st);
  const auto cd = al_at_c<13>(st);
  const auto b = xav_bitm(r);
  const auto k = xav_vk_get(al_at_c<5>(st), r);
  return ((al_truthy(xav_fpm_bare_p(fpm)) ||
      ((!(al_has(fpm, r))) &&
        (!(al_has(fpm, al_fx_add(r, int64_t{16})))) &&
        (((al_map_get_or(fpm, int64_t{36}, int64_t{0}) | al_map_get_or(fpm, int64_t{37}, int64_t{0})) & b) == int64_t{0}))) &&
    (((xav_cd_dead(cd) | xav_cd_adr(cd)) & b) == int64_t{0}) &&
    ((k == int64_t{1}) || (k == int64_t{3})));
}

/// "" or why state `st` may not deliver a `k`-value h.catch-ret: the handler takes rdi (copied into rax) as a tagged
/// value with no provenance or code-label mark and, once its multi-value count check passes, rdx, rcx and r8 as the
/// 2nd..4th values (xav-amir-handler-st), so each delivered register must pass xav-amir-deliver-ok-p (rt_unwind_return
/// delivers rdi alone and clears the multi-value marker).
[[nodiscard]] std::string xav_amir_deliver_err(XaiAmirSt st, int64_t k) {
  const auto r = [&]() -> AlVal {
    if (!(xav_amir_deliver_ok_p(st, int64_t{7}))) {
      return int64_t{7};
    } else if ((k >= int64_t{2}) && (!(xav_amir_deliver_ok_p(st, int64_t{2})))) {
      return int64_t{2};
    } else if ((k >= int64_t{3}) && (!(xav_amir_deliver_ok_p(st, int64_t{1})))) {
      return int64_t{1};
    } else if ((k >= int64_t{4}) && (!(xav_amir_deliver_ok_p(st, int64_t{8})))) {
      return int64_t{8};
    } else {
      return int64_t{-1};
    }
  }();
  if (r < int64_t{0}) {
    return "";
  } else if (!(((al_map_get_or(al_at_c<10>(st), int64_t{36}, int64_t{0}) | al_map_get_or(al_at_c<10>(st), int64_t{37}, int64_t{0})) & xav_bitm(r)) == int64_t{0})) {
    return al_cat("catch-return value ", xav_reg_name(r), " is a local code label or label address");
  } else if (!((xav_cd_dead(al_at_c<13>(st)) & xav_bitm(r)) == int64_t{0})) {
    return al_cat("catch-return value ", xav_reg_name(r), " is a call-clobbered dead register");
  } else {
    return al_cat("catch-return value ", xav_reg_name(r), " is a frame or thread-context pointer or a raw word");
  }
}

/// Clear the GPR bits of `mask` from the local-code-label and exact-label-address register masks (fpm keys 36 and 37),
/// removing a key when it becomes zero.
// local
[[nodiscard]] XaiFpMap xav_amir_llbl_clr(XaiFpMap fpm, int64_t mask) {
  if (al_truthy(xav_fpm_bare_p(fpm))) {
    return fpm;
  } else {
    const auto keep = ((mask ^ int64_t{65535}) & int64_t{65535});
    const auto m0 = al_map_get_or(fpm, int64_t{36}, int64_t{0});
    const auto e0 = al_map_get_or(fpm, int64_t{37}, int64_t{0});
    const auto m1 = (m0 & keep);
    const auto e1 = (e0 & keep);
    const auto f1 = [&]() -> AlVal {
      if (m0 == m1) {
        return fpm;
      } else if (m1 == int64_t{0}) {
        return al_del(fpm, int64_t{36});
      } else {
        return al_put(fpm, int64_t{36}, m1);
      }
    }();
    if (e0 == e1) {
      return f1;
    } else if (e1 == int64_t{0}) {
      return al_del(f1, int64_t{37});
    } else {
      return al_put(f1, int64_t{37}, e1);
    }
  }
}

/// True when GPR `r` holds a local code label or a pointer into a jump table or a local label (fpm key 36): such a
/// register may not reach an indirect transfer, be stored, or serve as a load or store address (xav-amir-llbl-step).
// local
[[nodiscard]] bool xav_amir_llbl_reg_p(XaiFpMap fpm, auto r) {
  return ((al_len(fpm) > int64_t{0}) &&
    al_is_int(r) &&
    (r >= int64_t{0}) &&
    (r < int64_t{16}) &&
    (!((al_map_get_or(fpm, int64_t{36}, int64_t{0}) & xav_bitm(r)) == int64_t{0})));
}

/// True when GPR `r` may hold the exact address of a rip-relative label (fpm key 37): user code never reads or writes
/// through one (xav-amir-step-inst; AIR MIR reads a static object only through its tagged pointer), so no runtime
/// `.data`/`.bss` word, static object header or code byte is a user load or store target.
// local
[[nodiscard]] bool xav_amir_elbl_reg_p(XaiFpMap fpm, auto r) {
  return ((al_len(fpm) > int64_t{0}) &&
    al_is_int(r) &&
    (r >= int64_t{0}) &&
    (r < int64_t{16}) &&
    (!((al_map_get_or(fpm, int64_t{37}, int64_t{0}) & xav_bitm(r)) == int64_t{0})));
}

/// True when the rip-relative label `lbl` names a non-entry local block label (`l2b[lbl] > 0`, e.g. a catch handler)
/// or a jump table (`xjtbl_*`, bare or behind an XAO object prefix such as `std_xjtbl_1` (xav-amir-user-ns-p), whose
/// words are local block labels of the function that dispatches through it, and the legacy `.Lctbl_*` case tables,
/// which AIR MIR never emits), so its address and every word read through it count as local code labels (fpm key 36).
// local
[[nodiscard]] bool xav_amir_code_ref_p(auto lbl, XaiStrIntMap l2b) {
  if (!(al_is_str(lbl) || al_is_int(lbl))) {
    return false;
  } else if (al_is_str(lbl) &&
    (xav_amir_user_ns_p(al_narrow<std::string>(lbl), "xjtbl_") ||
      al_truthy(xav_str_contains_p(lbl, ".Lctbl_")))) {
    return true;
  } else {
    const auto k = xav_lbl_key(lbl);
    return (al_has(l2b, k) && (al_get(l2b, k) > int64_t{0}));
  }
}

/// Runtime trampolines that transfer control to a code address passed in a register (`rt_tail_guard`: r11, the target
/// it jumps or calls after the epilogue; `rt_clone_thread`, `rt_jit_invoke_tramp` and the PAL thread wrappers around
/// rt_clone_thread / pthread_create, `rt_pal_spawn_thread` and every `rt_pal_thread_spawn*` routine
/// (rt_pal_thread_spawn, rt_pal_thread_spawn_tc, rt_pal_thread_spawn_tc_opts, which rt_pal_thread_spawn_tc tail-calls,
/// and rt_pal_thread_spawn_tc_lib, each taking its entry first): rdi, the entry they run; `rt_alloc_clo`: rdi, the code
/// pointer of the closure it returns, which rt_call_clo jumps to and which reloads unmarked from the closure), or -1: a
/// direct call or jump to one is an indirect transfer through that register (xav-amir-step-inst), and none of them may
/// be materialized (xav-amir-forbid-lrip-p).
// local
[[nodiscard]] int64_t xav_amir_tramp_target_reg(auto lbl) {
  if (!al_is_str(lbl)) {
    return int64_t{-1};
  } else if (al_equal(lbl, "rt_tail_guard")) {
    return int64_t{11};
  } else if (al_equal(lbl, "rt_clone_thread") ||
    al_equal(lbl, "rt_jit_invoke_tramp") ||
    al_equal(lbl, "rt_pal_spawn_thread") ||
    al_truthy(xav_str_starts_with_p(lbl, "rt_pal_thread_spawn")) ||
    al_equal(lbl, "rt_alloc_clo")) {
    return int64_t{7};
  } else {
    return int64_t{-1};
  }
}

/// True when the TC bytes `[off, off+w)` lie inside one word that never holds a code address, so a load of them may
/// leave fpm key 36 clear: the plain-data words (xav-tc-clean-p), the TC self pointer gs:[0], the catch chain
/// gs:[208], the multi-value marker gs:[224] (a stack address) and the stack limit gs:[504]. Every other word may: the
/// xa-try / sandbox unwind rip gs:[360] (rt_try_catch or rt_sb_catch), the actor catch hook gs:[63392]
/// (rt_w2p_actor_catch or rt_acr_actor_catch), the handlers of both catch-record stacks, and any word not audited.
// local
[[nodiscard]] bool xav_tc_code_free_p(int64_t off, int64_t w) {
  const auto end = al_fx_add(off, w);
  return (al_truthy(xav_tc_clean_p(off, w)) ||
    ((off >= int64_t{0}) && (end <= int64_t{8})) ||
    ((off >= int64_t{208}) && (end <= int64_t{216})) ||
    ((off >= int64_t{224}) && (end <= int64_t{232})) ||
    ((off >= int64_t{504}) && (end <= int64_t{512})));
}

/// True when loading `w` bytes at `[base+disp]` through TC provenance `p` may read a code address: any byte outside
/// `[0..24)` of a catch record (its handler word `[24..32)`, and the neighbouring records of the contiguous
/// catch-record stack, e.g. `[cslot-8]` is `[ctop+24]` and `[ctop-8]` the previous record's handler), any TC word
/// outside xav-tc-code-free-p through the TC base, and an unknown TC base, kind or offset.
// local
[[nodiscard]] bool xav_tc_handler_load_p(auto p, auto disp, int64_t w) {
  if (al_is_null(p)) {
    return false;
  } else if ((!al_is_pair(p)) ||
    (!al_is_int(al_tail(p))) ||
    (!(al_is_int(disp) && (disp >= int64_t{-1000000000}) && (disp <= int64_t{1000000000})))) {
    return true;
  } else {
    const auto e = al_fx_add(al_tail(p), disp);
    if (al_eq(al_head(p), al_sym("tcb"))) {
      return (!(xav_tc_code_free_p(e, w)));
    } else {
      return ((e < int64_t{0}) || (al_fx_add(e, w) > int64_t{24}));
    }
  }
}

/// True when the direct `gs:` load `(70 d off)` may read a code address (fpm key 36): an offset that is not an i32
/// constant or a word outside xav-tc-code-free-p.
// local
[[nodiscard]] bool xav_tc_gs_code_load_p(auto off) {
  return (!(al_is_int(off) &&
    (off >= int64_t{-2147483648}) &&
    (off <= int64_t{2147483647}) &&
    xav_tc_code_free_p(al_narrow<int64_t>(off), int64_t{8})));
}

/// Advance the internal-local-label register mask (fpm key 36) across one non-call instruction: a rip-relative `lea` or
/// `mov` (15/16) of a non-entry local block label or a jump table (xav-amir-code-ref-p) or a `lea` of a static data
/// object (xav-amir-static-obj-lbl-p), a load that may read a code address from the thread context (a catch-record
/// handler or neighbouring record, xav-tc-handler-load-p, or a direct `gs:` word outside xav-tc-code-free-p), any GPR
/// load (plain, partial or indexed) whose base or index is itself marked (a word of a jump table, of a local label or
/// of an untagged static object), and arithmetic on an exact label address (fpm key 37, below) set bit `d`;
/// copies/ALU propagate any read bit into `wmask`, constants/clean loads/zeroing idioms clear `wmask`, and the
/// static-object tag right after a static object's `lea` (xav-static-data-tag-p via the synthetic lea-rip `prev-ins`)
/// makes an ordinary value. Key 37 marks a register that may hold the exact address of a rip-relative `lea` label that
/// is not itself marked (a function entry, or rt_b_apply / rt_b_funcall for rt_tail_guard): copies and `cmovcc` keep
/// it, and every other computation from it marks its result with key 36 instead, so `entry + offset` never reaches an
/// indirect transfer. No XMM register ever holds a marked word: xav-amir-step-inst rejects an XMM load of a handler
/// word or through a marked base, and xav-amir-llbl-escape-err a GPR-to-XMM move of a marked GPR.
// local
[[nodiscard]] XaiFpMap xav_amir_llbl_step(std::vector<AlVal> ins, auto prev_ins, XaiFpMap fpm, XaiFpMap fpm1, XaiStrIntMap l2b, int64_t rmask, int64_t wmask, XaiStrSet code_lbls) {
  const auto op = al_head(ins);
  const auto m0 = al_map_get_or(fpm, int64_t{36}, int64_t{0});
  const auto m1 = [&]() -> AlVal {
    if ((op == int64_t{15}) || (op == int64_t{16})) {
      const auto b = xav_bit(al_nth(int64_t{1}, ins));
      if (xav_amir_code_ref_p(al_nth(int64_t{2}, ins), l2b) ||
        ((op == int64_t{15}) && xav_amir_static_obj_lbl_p(al_nth(int64_t{2}, ins), code_lbls))) {
        return (m0 | b);
      } else {
        return (m0 & ((b ^ int64_t{65535}) & int64_t{65535}));
      }
    } else if (op == int64_t{70}) {
      const auto b = xav_bit(al_nth(int64_t{1}, ins));
      if (xav_tc_gs_code_load_p(al_nth(int64_t{2}, ins))) {
        return (m0 | b);
      } else {
        return (m0 & ((b ^ int64_t{65535}) & int64_t{65535}));
      }
    } else if ((op == int64_t{2}) ||
      (op == int64_t{38}) ||
      (op == int64_t{135}) ||
      (op == int64_t{143}) ||
      (op == int64_t{245})) {
      const auto b = xav_bit(al_nth(int64_t{1}, ins));
      const auto w = [&]() -> AlVal {
        const auto xar_case_k = op;
        if (al_is_int(xar_case_k)) {
          switch (al_int(xar_case_k)) {
            case int64_t{38}:
            {
              return int64_t{1};
            }
            case int64_t{143}:
            case int64_t{245}:
            {
              return int64_t{2};
            }
            case int64_t{135}:
            {
              return int64_t{4};
            }
            default: break;
          }
        }
        return int64_t{8};
      }();
      if (xav_amir_llbl_reg_p(fpm, al_nth(int64_t{2}, ins)) ||
        xav_tc_handler_load_p(
          xav_fpm_tc_prov(fpm, al_nth(int64_t{2}, ins)),
          al_nth(int64_t{3}, ins),
          w
        )) {
        return (m0 | b);
      } else {
        return (m0 & ((b ^ int64_t{65535}) & int64_t{65535}));
      }
    } else if (op == int64_t{261}) {
      const auto b = xav_bit(al_nth(int64_t{1}, ins));
      if (xav_amir_llbl_reg_p(fpm, al_nth(int64_t{2}, ins)) ||
        (!(al_is_null(xav_fpm_tc_prov(fpm, al_nth(int64_t{2}, ins)))))) {
        return (m0 | b);
      } else {
        return (m0 & ((b ^ int64_t{65535}) & int64_t{65535}));
      }
    } else if ((op == int64_t{40}) ||
      (op == int64_t{42}) ||
      (op == int64_t{44}) ||
      (op == int64_t{187}) ||
      (op == int64_t{120}) ||
      (op == int64_t{246}) ||
      (op == int64_t{247})) {
      const auto b = xav_bit(al_nth(int64_t{1}, ins));
      if (xav_amir_llbl_reg_p(fpm, al_nth(int64_t{2}, ins)) ||
        xav_amir_llbl_reg_p(fpm, al_nth(int64_t{3}, ins)) ||
        (!(al_is_null(xav_fpm_tc_prov(fpm, al_nth(int64_t{2}, ins))))) ||
        (!(al_is_null(xav_fpm_tc_prov(fpm, al_nth(int64_t{3}, ins)))))) {
        return (m0 | b);
      } else {
        return (m0 & ((b ^ int64_t{65535}) & int64_t{65535}));
      }
    } else if (op == int64_t{53}) {
      return ((m0 & ((int64_t{2051} ^ int64_t{65535}) & int64_t{65535})) | int64_t{2});
    } else if ((m0 == int64_t{0}) || (wmask == int64_t{0})) {
      return m0;
    } else if ((op == int64_t{9}) || (op == int64_t{59})) {
      return m0;
    } else if ((op == int64_t{4}) ||
      (op == int64_t{80}) ||
      (op == int64_t{93}) ||
      (op == int64_t{260}) ||
      (op == int64_t{271}) ||
      (op == int64_t{272}) ||
      xav_amir_setcc_zext_p(ins, prev_ins) ||
      (((op == int64_t{24}) || (op == int64_t{27}) || (op == int64_t{163})) &&
        al_equal(al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins)))) {
      return (m0 & ((wmask ^ int64_t{65535}) & int64_t{65535}));
    } else if (((op == int64_t{11}) &&
        xav_amir_static_tag_p(
          prev_ins,
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          code_lbls
        )) ||
      ((op == int64_t{14}) &&
        xav_amir_static_tag_p(
          prev_ins,
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          code_lbls
        ))) {
      return (m0 & ((wmask ^ int64_t{65535}) & int64_t{65535}));
    } else if (op == int64_t{1}) {
      const auto b = xav_bit(al_nth(int64_t{1}, ins));
      if ((m0 & xav_bit(al_nth(int64_t{2}, ins))) == int64_t{0}) {
        return (m0 & ((b ^ int64_t{65535}) & int64_t{65535}));
      } else {
        return (m0 | b);
      }
    } else if (al_truthy(xav_amir_bsx_nz_p(ins, fpm))) {
      const auto b = xav_bit(al_nth(int64_t{1}, ins));
      const auto s = al_nth(int64_t{2}, ins);
      if ((m0 & xav_bit(s)) == int64_t{0}) {
        return (m0 & ((b ^ int64_t{65535}) & int64_t{65535}));
      } else {
        return (m0 | b);
      }
    } else if (xav_amir_bsx_cmove_p(ins, prev_ins)) {
      const auto b = xav_bit(al_nth(int64_t{2}, ins));
      const auto s = al_nth(int64_t{2}, prev_ins);
      const auto treg = al_nth(int64_t{3}, ins);
      if ((m0 & (xav_bit(s) | xav_bit(treg))) == int64_t{0}) {
        return (m0 & ((b ^ int64_t{65535}) & int64_t{65535}));
      } else {
        return (m0 | b);
      }
    } else if (op == int64_t{76}) {
      const auto d = al_nth(int64_t{2}, ins);
      const auto s = al_nth(int64_t{3}, ins);
      if ((!((m0 & xav_bit(d)) == int64_t{0})) || (!((m0 & xav_bit(s)) == int64_t{0}))) {
        return (m0 | xav_bit(d));
      } else {
        return m0;
      }
    } else if (!((rmask & m0) == int64_t{0})) {
      return (m0 | wmask);
    } else {
      return (m0 & ((wmask ^ int64_t{65535}) & int64_t{65535}));
    }
  }();
  const auto e0 = al_map_get_or(fpm, int64_t{37}, int64_t{0});
  const auto [e1, pm] = xav_amir_elbl_step(
    ins,
    prev_ins,
    e0,
    rmask,
    wmask,
    l2b,
    code_lbls,
    al_truthy(xav_amir_bsx_nz_p(ins, fpm))
  );
  const auto m2 = (m1 | pm);
  const auto e2 = (e1 & ((m2 ^ int64_t{65535}) & int64_t{65535}));
  const auto f1 = [&]() -> AlVal {
    if (m2 == int64_t{0}) {
      if (al_has(fpm1, int64_t{36})) {
        return al_del(fpm1, int64_t{36});
      } else {
        return fpm1;
      }
    } else {
      return al_put(fpm1, int64_t{36}, m2);
    }
  }();
  if (e2 == int64_t{0}) {
    if (al_has(f1, int64_t{37})) {
      return al_del(f1, int64_t{37});
    } else {
      return f1;
    }
  } else {
    return al_put(f1, int64_t{37}, e2);
  }
}

/// True when `ins` is `movzx-rb r` (141) right after `setcc cc, r` (140) in the same block: r becomes the flag value
/// 0 or 1 whatever it held before, so no local code label or exact label address mark survives in it.
[[nodiscard]] bool xav_amir_setcc_zext_p(std::vector<AlVal> ins, auto prev_ins) {
  return ((al_head(ins) == int64_t{141}) &&
    al_is_pair(prev_ins) &&
    al_eq(al_head(prev_ins), int64_t{140}) &&
    al_equal(al_nth(int64_t{2}, prev_ins), al_nth(int64_t{1}, ins)));
}

/// True when `ins` is `cmove d, t` (76 "e") right after `bsf`/`bsr d, s` (78 / 139) `prev-ins` with `s` and `t` both
/// distinct from `d`: a zero source, the only case where bsf/bsr keep `d`, sets ZF and the cmove then takes `t`, so the
/// pair reads `s` and `t` and fully defines `d` (the clz/ctz lowering, any allocatable `d` including r10). `cmovne`,
/// `s == d` (bsf/bsr then read `d` as its source) and `t == d` all let the old `d` survive.
[[nodiscard]] bool xav_amir_bsx_cmove_p(std::vector<AlVal> ins, auto prev_ins) {
  return ((al_head(ins) == int64_t{76}) &&
    al_equal(al_nth(int64_t{1}, ins), "e") &&
    al_is_pair(prev_ins) &&
    (al_eq(al_head(prev_ins), int64_t{78}) || al_eq(al_head(prev_ins), int64_t{139})) &&
    al_equal(al_nth(int64_t{1}, prev_ins), al_nth(int64_t{2}, ins)) &&
    (!(al_equal(al_nth(int64_t{2}, prev_ins), al_nth(int64_t{1}, prev_ins)))) &&
    (!(al_equal(al_nth(int64_t{3}, ins), al_nth(int64_t{2}, ins)))));
}

/// True when `ins` reads GPRs only as memory addresses or leaves its written GPRs independent of their values (loads
/// of every width, xadd / xchg, which load their register from memory, pop, syscall): such a read of an exact label
/// address (fpm key 37) computes no code address in a register (a load or store through one is rejected outright,
/// xav-amir-step-inst, and a word stored or modified in memory is untracked, docs/internals.md). Never `rep movs`
/// (54/55), which leaves `rsi + n*rcx` and `rdi + n*rcx` in rsi and rdi (the
/// marked address itself with rcx = 0, touching no memory), so a marked rcx, rsi or rdi marks all three key 36, nor
/// `lock cmpxchg` (74), which keeps rax when the memory word equals it (xav-amir-elbl-step keeps rax's own mark).
// local
[[nodiscard]] bool xav_amir_addr_read_op_p(int64_t op) {
  return ((op == int64_t{2}) ||
    (op == int64_t{16}) ||
    (op == int64_t{19}) ||
    (op == int64_t{38}) ||
    (op == int64_t{40}) ||
    (op == int64_t{42}) ||
    (op == int64_t{44}) ||
    (op == int64_t{187}) ||
    (op == int64_t{53}) ||
    (op == int64_t{70}) ||
    (op == int64_t{72}) ||
    (op == int64_t{73}) ||
    (op == int64_t{120}) ||
    (op == int64_t{135}) ||
    (op == int64_t{143}) ||
    (op == int64_t{245}) ||
    (op == int64_t{246}) ||
    (op == int64_t{247}) ||
    (op == int64_t{261}));
}

/// True when `prev-ins` (the synthetic same-block lea-rip of xav-amir-lrip-prev) shows register `r` still holding the
/// raw address of a static .rodata object that `tag` tags (xav-static-data-tag-p): the only arithmetic AIR code does on
/// a rip-relative label address, which turns the object's raw address (fpm key 36, xav-amir-static-obj-lbl-p) into a
/// value.
// local
[[nodiscard]] bool xav_amir_static_tag_p(auto prev_ins, int64_t r, auto tag, XaiStrSet code_lbls) {
  return (al_is_pair(prev_ins) &&
    al_eq(al_head(prev_ins), int64_t{15}) &&
    al_equal(al_nth(int64_t{1}, prev_ins), r) &&
    al_is_int(tag) &&
    (tag >= int64_t{1}) &&
    (tag <= int64_t{7}) &&
    al_truthy(xav_static_data_tag_p(al_nth(int64_t{2}, prev_ins), tag, code_lbls)));
}

/// Exact-label-address mask (fpm key 37) after `ins` from `e0`, with the GPRs whose result must be marked a local code
/// label (key 36) instead: (values e1 promoted). A rip-relative `lea` of a label that is neither a local code label nor
/// a static data object (both key 36, xav-amir-llbl-step) sets its register, `mov`, `cmovcc` and `lea r, [s+0]` copy
/// the bit, `lock cmpxchg` keeps rax's own bit (rax is unchanged when the memory word equals it, else that untracked
/// word), every write that does not compute from a marked register clears it, and every other computation from a marked
/// register (add/sub of any immediate, `lea` with a displacement, reg-reg ALU, partial moves, shifts, lea-sib,
/// `rep movs`, ...) promotes its written GPRs to key 36.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xav_amir_elbl_step(std::vector<AlVal> ins, auto prev_ins, int64_t e0, int64_t rmask, int64_t wmask, XaiStrIntMap l2b, XaiStrSet code_lbls, bool nz_bsx_p) {
  const auto op = al_head(ins);
  const auto notw = ((wmask ^ int64_t{65535}) & int64_t{65535});
  if (op == int64_t{15}) {
    const auto b = xav_bit(al_nth(int64_t{1}, ins));
    if (xav_amir_code_ref_p(al_nth(int64_t{2}, ins), l2b) ||
      xav_amir_static_obj_lbl_p(al_nth(int64_t{2}, ins), code_lbls)) {
      return std::make_tuple((e0 & ((b ^ int64_t{65535}) & int64_t{65535})), int64_t{0});
    } else {
      return std::make_tuple(((e0 & ((b ^ int64_t{65535}) & int64_t{65535})) | b), int64_t{0});
    }
  } else if (e0 == int64_t{0}) {
    return std::make_tuple(int64_t{0}, int64_t{0});
  } else if (op == int64_t{74}) {
    return std::make_tuple(e0, int64_t{0});
  } else if (xav_amir_setcc_zext_p(ins, prev_ins)) {
    return std::make_tuple((e0 & notw), int64_t{0});
  } else if (op == int64_t{1}) {
    const auto b = xav_bit(al_nth(int64_t{1}, ins));
    const auto e1 = (e0 & notw);
    return std::make_tuple(al_if(((e0 & xav_bit(al_nth(int64_t{2}, ins))) == int64_t{0}), [&]() { return e1; }, [&]() { return (e1 | b); }), int64_t{0});
  } else if (nz_bsx_p) {
    const auto b = xav_bit(al_nth(int64_t{1}, ins));
    const auto s = al_nth(int64_t{2}, ins);
    const auto e1 = (e0 & notw);
    return std::make_tuple(e1, al_if(((e0 & xav_bit(s)) == int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return b; }));
  } else if (xav_amir_bsx_cmove_p(ins, prev_ins)) {
    const auto b = xav_bit(al_nth(int64_t{2}, ins));
    const auto s = al_nth(int64_t{2}, prev_ins);
    const auto treg = al_nth(int64_t{3}, ins);
    const auto e1 = (e0 & notw);
    const auto s_e = (!((e0 & xav_bit(s)) == int64_t{0}));
    const auto t_e = (!((e0 & xav_bit(treg)) == int64_t{0}));
    return std::make_tuple(al_if(al_truthy(t_e), [&]() { return (e1 | b); }, [&]() { return e1; }), al_if(al_truthy(s_e), [&]() { return b; }, [&]() { return int64_t{0}; }));
  } else if (op == int64_t{76}) {
    const auto b = xav_bit(al_nth(int64_t{2}, ins));
    return std::make_tuple(al_if(((e0 & (b | xav_bit(al_nth(int64_t{3}, ins)))) == int64_t{0}), [&]() { return e0; }, [&]() { return (e0 | b); }), int64_t{0});
  } else if ((op == int64_t{14}) && (!((e0 & xav_bit(al_nth(int64_t{2}, ins))) == int64_t{0}))) {
    const auto b = xav_bit(al_nth(int64_t{1}, ins));
    const auto e1 = (e0 & notw);
    if (al_equal(al_nth(int64_t{3}, ins), int64_t{0})) {
      return std::make_tuple((e1 | b), int64_t{0});
    } else {
      return std::make_tuple(e1, b);
    }
  } else if (((op == int64_t{11}) || (op == int64_t{12})) &&
    (!((e0 & xav_bit(al_nth(int64_t{1}, ins))) == int64_t{0}))) {
    if (al_equal(al_nth(int64_t{2}, ins), int64_t{0})) {
      return std::make_tuple(e0, int64_t{0});
    } else {
      return std::make_tuple((e0 & notw), xav_bit(al_nth(int64_t{1}, ins)));
    }
  } else if ((wmask == int64_t{0}) || ((rmask & e0) == int64_t{0}) || xav_amir_addr_read_op_p(op)) {
    return std::make_tuple((e0 & notw), int64_t{0});
  } else {
    return std::make_tuple((e0 & notw), wmask);
  }
}

/// Local-code-label escape check: "", or why `ins` copies a local code label (fpm key 36) out of the register file
/// outside the h.catch.enter handler slot `[cslot+24]`, preventing spill-and-reload indirect jumps to local labels.
// local
[[nodiscard]] std::string xav_amir_llbl_escape_err(std::vector<AlVal> ins, auto prev_ins, XaiFpMap fpm, XaiStrIntMap l2b) {
  if (al_truthy(xav_fpm_bare_p(fpm))) {
    return "";
  } else {
    const auto src = xav_amir_escape_src(ins);
    const auto m0 = al_map_get_or(fpm, int64_t{36}, int64_t{0});
    if ((src < int64_t{0}) || ((m0 & xav_bitm(src)) == int64_t{0})) {
      return "";
    } else if ((al_head(ins) == int64_t{3}) &&
      al_eq(xav_fpm_tc_kind(fpm, xav_i1(ins)), al_sym("cslot")) &&
      al_equal(xav_i2(ins), int64_t{24}) &&
      xav_amir_hlbl_p(ins, prev_ins, l2b)) {
      return "";
    } else {
      return "local code label escapes register file outside h.catch.enter handler slot";
    }
  }
}

/// Exact-label-address escape check: "", or why `ins` copies an exact label address (fpm key 37) where the verifier
/// would lose its mark although it tracks the destination: an XMM register, a frame slot (push, or a store whose base
/// is rbp, rsp or a frame copy, `be` non-nil) or a thread-context word (a direct `gs:` store, or a store through a TC
/// pointer, `tcbp` non-nil: the multi-value words take any value and reload unmarked from the code-free
/// allowlist), from which a reload or round trip could take arithmetic unmarked (MED-1: `entry + offset`), or a global
/// (mov-ripr, whose only target, a profiling counter, mov-rrip reloads raw and unmarked). A store to other memory is
/// allowed (a closure's code pointer) and reloads untracked, like every word read through an untracked pointer
/// (docs/internals.md).
// local
[[nodiscard]] std::string xav_amir_elbl_escape_err(std::vector<AlVal> ins, auto be, auto tcbp, XaiFpMap fpm) {
  if (al_truthy(xav_fpm_bare_p(fpm))) {
    return "";
  } else {
    const auto src = xav_amir_escape_src(ins);
    const auto op = al_head(ins);
    if ((src < int64_t{0}) ||
      ((al_map_get_or(fpm, int64_t{37}, int64_t{0}) & xav_bitm(src)) == int64_t{0})) {
      return "";
    } else if ((op == int64_t{79}) || (op == int64_t{92}) || (op == int64_t{259})) {
      return "rip-relative label address escapes into an XMM register";
    } else if ((op == int64_t{18}) || (!al_is_null(be))) {
      return "rip-relative label address escapes into a frame slot";
    } else if ((op == int64_t{71}) || (!al_is_null(tcbp))) {
      return "rip-relative label address escapes into the thread context";
    } else if (op == int64_t{17}) {
      return "rip-relative label address escapes into a global";
    } else {
      return "";
    }
  }
}

/// Entry state of the handler of the catch record `(label . rsp-h)` on top of this function's catch stack for an unwind
/// from throw state `s` (xav-amir-throw-edge): the frame as `s` holds it (slots, GC count, saved roots), rsp and rbp
/// restored from the record (rsp-h), the record popped (catch stack `rest`); rax the delivered value (tagged and
/// unmarked: both unwind paths copy rdi into rax, and every delivery site refuses an rdi with provenance or an fpm key
/// 36/37/56 mark, xav-amir-deliver-err), r9 and r10 the popped record and its prev link (TC pointers of unknown
/// offset), r11 the handler address (both unwind paths enter through `jmp r11`, so r11 is a local code label, fpm key
/// 36, and the handler can never call or jump back into itself in an unchecked state), rbx/r14/r15 what the thrower
/// left (raw, dirty, frame and TC pointers of unknown offset), the other caller-saved GPRs raw with the provenance `s`
/// gives them, rcx/rdx/rsi/r8 dead (state slot 13: the unwinder or a throwing callee may leave anything there; the
/// multi-value receiver's verified count check revives rdx/rcx/r8, xav-amir-make-edges-fx), and the multi-value
/// registers clean for that count check (rt_unwind_return clears the marker; a catch-ret tail checks every value it
/// delivers).
[[nodiscard]] XaiAmirSt xav_amir_handler_st(XaiAmirSt s, int64_t rsp_h, std::vector<AlVal> rest) {
  const auto fc = xav_amir_llbl_clr(xav_fpm_catch_changed(al_at_c<10>(s)), int64_t{1537});
  const auto f0 = al_put(fc, int64_t{36}, (al_map_get_or(fc, int64_t{36}, int64_t{0}) | int64_t{2048}));
  const auto f1 = xav_fpm_tc_taint_mask(xav_fpm_del_mask(f0, int64_t{3585}), int64_t{1536}, int64_t{0});
  const auto f2 = xav_fpm_tc_taint_mask(
    xav_fpm_taint_mask(f1, int64_t{49160}, int64_t{0}),
    int64_t{49160},
    int64_t{0}
  );
  const auto f3 = [&]() -> AlVal {
    if (al_is_pair(rest)) {
      return al_put(f2, int64_t{35}, rest);
    } else if (al_has(f2, int64_t{35})) {
      return al_del(f2, int64_t{35});
    } else {
      return f2;
    }
  }();
  const auto scd = al_at_c<13>(s);
  const auto hcd0 = xav_cd_pack(
    (int64_t{326} | (xav_cd_dead(scd) & ((int64_t{3585} ^ int64_t{65535}) & int64_t{65535}))),
    int64_t{0},
    scd
  );
  const auto hcd = xav_cd_clr_ptr60(xav_cd_clr_adr(hcd0, int64_t{1}), int64_t{61439});
  return xav_amir_st_cfi(
    xav_amir_mk_st(
      rsp_h,
      al_at_c<1>(s),
      xav_flag_set(
        xav_flag_set(xav_flag_clr(al_at_c<2>(s), int64_t{14848}), int64_t{16384}),
        int64_t{448}
      ),
      int64_t{4096},
      int64_t{0},
      xav_vk_set(
        xav_vk_clobber_mask_loop(al_at_c<5>(s), int64_t{53198}, int64_t{0}),
        int64_t{0},
        int64_t{1}
      ),
      al_at_c<6>(s),
      al_at_c<7>(s),
      xav_amir_pack_aux(int64_t{0}, int64_t{0}, int64_t{0}),
      (al_at_c<9>(s) & int64_t{4096}),
      f3,
      AlMap{},
      int64_t{0},
      hcd
    ),
    int64_t{4294901758LL},
    int64_t{0},
    al_at_c<16>(s)
  );
}

/// Catch edge of throw point `ins` at index `idx`, stepped from `st` to `nst`: when this function's catch stack (fpm key
/// 35, xav-amir-cstack-step) is non-empty, every call (a callee may execute h.catch-ret) and every call, jump or
/// conditional jump to a trap label (rt_unwind_return unwinds; the others are fatal, counted all the same) may unwind
/// into the handler of the innermost record, which is entered in xav-amir-handler-st of the state after the call (or at
/// the trap), with each caller-saved GPR that held a frame or TC pointer before it tainted (the thrower may leave it as
/// it was, xav-fpm-call-clobber); the inline catch-ret tail passes its own state as `nst` with `tail-p`. The throw
/// point's rsp may not lie above the record's saved rsp, whose frame the call's return address, a callee's frame or
/// rt_unwind_return's saves would overwrite, nor may the record's saved rsp lie above the active GC root window
/// `-8*(nhi+2)` (running-count HI). Returns (values ok edges err).
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_amir_throw_edge(std::vector<AlVal> ins, XaiAmirSt st, XaiAmirSt nst, bool tail_p, XaiStrIntMap l2b, std::string fn_name, int64_t idx, XaiEdgeList edges) {
  const auto fpm_st = al_at_c<10>(st);
  if (al_len(fpm_st) == int64_t{0}) {
    return std::make_tuple(true, edges, "");
  } else {
    const auto cs = al_map_get_or(fpm_st, int64_t{35}, nullptr);
    if (!al_is_pair(cs)) {
      return std::make_tuple(true, edges, "");
    } else {
      const auto op = al_head(ins);
      const auto tgt = [&]() -> AlVal {
        if ((op == int64_t{9}) || (op == int64_t{7}) || (op == int64_t{8})) {
          return xav_i1(ins);
        } else if ((op == int64_t{5}) || (op == int64_t{6})) {
          return xav_i2(ins);
        } else {
          return nullptr;
        }
      }();
      const auto trap = al_and((!al_is_null(tgt)), [&]() -> AlVal { return xav_trap_label_p(tgt); });
      const auto s = [&]() -> AlVal {
        if (tail_p) {
          return nst;
        } else if (al_equal(tgt, "rt_x64_wr_slow")) {
          return nullptr;
        } else if (al_truthy(trap) || (op == int64_t{9}) || (op == int64_t{59})) {
          return xav_amir_st_cfi_of(
            xav_amir_mk_st(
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
              xav_fpm_call_clobber(fpm_st, int64_t{4039}, int64_t{0}),
              al_at_c<11>(nst),
              al_at_c<12>(nst),
              al_at_c<13>(nst)
            ),
            nst
          );
        } else {
          return nullptr;
        }
      }();
      const auto top = al_head(cs);
      const auto s_ns = al_if(al_is_null(s), [&]() { return int64_t{0}; }, [&]() { return al_at_c<1>(s); });
      const auto s_fl = al_if(al_is_null(s), [&]() { return int64_t{0}; }, [&]() { return al_at_c<2>(s); });
      const auto s_nhi = al_if((xav_hi(s_fl) > s_ns), [&]() { return xav_hi(s_fl); }, [&]() { return s_ns; });
      if (al_is_null(s)) {
        return std::make_tuple(true, edges, "");
      } else if (al_at_c<0>(st) > al_tail(top)) {
        return std::make_tuple(nullptr, edges, al_cat(fn_name, "@", al_str(idx), ": unwind from rsp=", al_str(al_at_c<0>(st)), " above the saved rsp=", al_str(al_tail(top)), " of the catch record it targets"));
      } else if (al_truthy(xav_flag_pm(s_fl, int64_t{1})) &&
        al_truthy(xav_flag_pm(s_fl, int64_t{2})) &&
        (s_nhi > int64_t{0}) &&
        (al_tail(top) > al_fx_mul(int64_t{-8}, al_fx_add(s_nhi, int64_t{2})))) {
        return std::make_tuple(nullptr, edges, al_cat(fn_name, "@", al_str(idx), ": unwind to saved rsp=", al_str(al_tail(top)), " above active GC root slots (nhi=", al_str(s_nhi), ")"));
      } else if (al_has(fpm_st, int64_t{38}) ||
        (!(al_map_get_or(fpm_st, int64_t{39}, int64_t{0}) == int64_t{0}))) {
        return std::make_tuple(nullptr, edges, al_cat(fn_name, "@", al_str(idx), ": R4 violation: unwind into catch handler while r12/r13 borrowed"));
      } else if ((!(al_truthy(xav_flag_pm(s_fl, int64_t{1})))) && (!al_is_null(al_at_c<7>(st)))) {
        return std::make_tuple(nullptr, edges, al_cat(fn_name, "@", al_str(idx), ": R3 violation: unwind with live compact callee-save slot"));
      } else {
        return std::make_tuple(true, al_cons(al_cons(al_get(l2b, xav_lbl_key(al_head(top))), xav_amir_handler_dlv_cfi(
          xav_amir_handler_st(s, al_tail(top), al_tail(cs)),
          (tail_p ? nst : st),
          tail_p,
          ((!tail_p) && al_equal(tgt, "rt_unwind_return"))
        )), edges), "");
      }
    }
  }
}

/// Handler entry state `hst` (xav-amir-handler-st) for a delivery from throw state `s` of this function (the state
/// before the transfer: a `call rt_unwind_return` step already clobbers rdi's marks): rax takes the F/S marks of the
/// delivered rdi (an rt_unwind_return transfer `uw-p`, or the inline catch-ret tail `tail-p`, which
/// also delivers rdx, rcx and r8 with their own marks), so a forged word never comes back as a clean value.
[[nodiscard]] XaiAmirSt xav_amir_handler_dlv_cfi(XaiAmirSt hst, XaiAmirSt s, bool tail_p, bool uw_p) {
  if (!(tail_p || uw_p)) {
    return hst;
  } else {
    const auto as = al_at_c<14>(s);
    const auto a1 = xav_cfa_put(
      al_at_c<14>(hst),
      int64_t{0},
      xav_cfi_has_p(as, int64_t{0}, int64_t{7}),
      xav_cfi_has_p(as, int64_t{16}, int64_t{7}),
      nullptr
    );
    const auto a2 = [&]() -> AlVal {
      if (tail_p) {
        return xav_cfa_put(
          xav_cfa_put(
            xav_cfa_put(
              a1,
              int64_t{2},
              xav_cfi_has_p(as, int64_t{0}, int64_t{2}),
              xav_cfi_has_p(as, int64_t{16}, int64_t{2}),
              nullptr
            ),
            int64_t{1},
            xav_cfi_has_p(as, int64_t{0}, int64_t{1}),
            xav_cfi_has_p(as, int64_t{16}, int64_t{1}),
            nullptr
          ),
          int64_t{8},
          xav_cfi_has_p(as, int64_t{0}, int64_t{8}),
          xav_cfi_has_p(as, int64_t{16}, int64_t{8}),
          nullptr
        );
      } else {
        return a1;
      }
    }();
    return xav_amir_st_cfi(hst, a2, al_at_c<15>(hst), al_at_c<16>(hst));
  }
}

/// GC-root check of a store of `w` bytes into the thread context at offset `off` (direct gs: or through the exact TC
/// base) by `ins` in value-kind state `vk`: every collection scans mv-roots gs:[232..264) and extra-args
/// gs:[512 .. 512 + 8*gs:[200]) as roots, and multi-value receivers, catch handlers and callees load them as tagged
/// values, so a store overlapping gs:[232..264) or gs:[512..8704) must be an aligned qword of a value (a GPR of kind
/// tagged or any, an immediate fixnum or nil), never a raw or uninitialized word or a partial, XMM or atomic store.
/// "" or why.
[[nodiscard]] std::string xav_amir_root_word_store_err(std::vector<AlVal> ins, auto off, int64_t w, int64_t vk) {
  const auto rgn = [&]() -> AlVal {
    if (!al_is_int(off)) {
      return "";
    } else if ((off < int64_t{264}) && (al_fx_add(off, w) > int64_t{232})) {
      return "mv-roots gs:[232..264)";
    } else if ((off < int64_t{8704}) && (al_fx_add(off, w) > int64_t{512})) {
      return "extra-args gs:[512..8704)";
    } else {
      return "";
    }
  }();
  if (al_equal(rgn, "")) {
    return "";
  } else if (!((w == int64_t{8}) && ((off & int64_t{7}) == int64_t{0}))) {
    return al_cat("partial or unaligned store into the GC-scanned ", rgn);
  } else {
    const auto op = al_head(ins);
    if ((op == int64_t{71}) || (op == int64_t{3})) {
      const auto k = xav_vk_get(
        vk,
        al_if((op == int64_t{71}), [&]() { return al_nth(int64_t{2}, ins); }, [&]() { return al_nth(int64_t{3}, ins); })
      );
      if ((k == int64_t{1}) || (k == int64_t{3})) {
        return "";
      } else {
        return al_cat("raw word stored into the GC-scanned ", rgn);
      }
    } else if ((op == int64_t{150}) || (op == int64_t{142})) {
      const auto imm = al_if((op == int64_t{150}), [&]() { return al_nth(int64_t{2}, ins); }, [&]() { return al_nth(int64_t{3}, ins); });
      if (al_equal(imm, int64_t{7}) || al_equal(al_mod(imm, int64_t{8}), int64_t{0})) {
        return "";
      } else {
        return al_cat("raw immediate stored into the GC-scanned ", rgn);
      }
    } else {
      return al_cat("XMM or atomic store into the GC-scanned ", rgn);
    }
  }
}

