// [Alien pure view (cpp) | 105 fns, 0 structs | 0 effectful]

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

[[nodiscard]] AlVal xa_r5a_idct_pass_onto(auto acc, auto pfx, auto in_off, auto out_off, auto bias, auto shift);
[[nodiscard]] AlVal xa_r5a_fdct_pass_onto(auto acc, auto pfx, auto in_off, auto out_off, auto p2);
[[nodiscard]] AlVal xa_be_a64_pp_gap1_safe(auto xs, auto safe_min);
[[nodiscard]] AlVal xa_be_a64_lh_jmp_tgt(auto ins);
[[nodiscard]] AlVal xa_be_a64_lh_single_entry_p(auto llist, auto jcnt, auto in_jcnt);
[[nodiscard]] AlVal xa_be_a64_lh_find_free(int64_t r, int64_t busy_m, auto tail, auto lbl_m, auto lin_m, auto call_use_m, auto single_ret_p, auto raw_mv_p);
[[nodiscard]] AlVal xa_be_a64_lh_vec_tail(auto v, int64_t i, int64_t e, auto acc);
[[nodiscard]] AlVal xa_be_a64_ab_rec_fdef(int64_t r, int64_t d, int64_t i, auto fdef);
[[nodiscard]] AlVal xa_be_a64_lh_selftest_run(auto ir);

/// Encode a 3-register ARMv8 instruction word `(base | rm<<16 | rn<<5 | rd)` as `(raw-u32 w)`.
// local
[[nodiscard]] AlVal xa_r5a_r3(auto base, auto rd, auto rn, auto rm) {
  return al_list(
    al_sym("raw-u32"),
    (base | (al_shl(rm, int64_t{16}) | (al_shl(rn, int64_t{5}) | rd)))
  );
}

/// Encode a 2-register ARMv8 instruction word `(base | rn<<5 | rd)` as `(raw-u32 w)`.
// local
[[nodiscard]] AlVal xa_r5a_r2(auto base, auto rd, auto rn) {
  return al_list(al_sym("raw-u32"), (base | (al_shl(rn, int64_t{5}) | rd)));
}

/// Emit exact 2-byte (bpp==2), 3-byte (bpp==3), or 4-byte (bpp==4) store of w12 to [x1], advance by x5 (bpp).
// local
[[nodiscard]] AlVal xa_r5a_png_st_px(auto l23, auto lnext, auto lloop, auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("cmp-i"), int64_t{5}, int64_t{4}), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("bcond"), "ne", l23), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("str-w"), int64_t{12}, int64_t{1}, int64_t{0}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("b"), lnext), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("lbl"), l23), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("str-h"), int64_t{12}, int64_t{1}, int64_t{0}), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("cmp-i"), int64_t{5}, int64_t{2}), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(al_sym("bcond"), "eq", lnext), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("ubfm"), int64_t{13}, int64_t{12}, int64_t{16}, int64_t{23}), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("str-b"), int64_t{13}, int64_t{1}, int64_t{2}), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = al_cons(al_list(al_sym("lbl"), lnext), _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("add-r"), int64_t{1}, int64_t{1}, int64_t{5}), _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("add-r"), int64_t{2}, int64_t{2}, int64_t{5}), _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = al_cons(sexp(al_sym("add-r"), int64_t{3}, int64_t{3}, int64_t{5}), _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("add-r"), int64_t{6}, int64_t{6}, int64_t{5}), _x_th_15);
  [[maybe_unused]] const auto _x_th_17 = al_cons(sexp(al_sym("add-i"), int64_t{7}, int64_t{6}, int64_t{4}), _x_th_16);
  [[maybe_unused]] const auto _x_th_18 = al_cons(sexp(al_sym("cmp-r"), int64_t{7}, int64_t{4}), _x_th_17);
  return al_cons(al_list(al_sym("bcond"), "ls", lloop), _x_th_18);
}

/// Emit PNG bpp=1 tight register loops for Sub/FirstPaeth (1/6), Avg (3), FirstRowAvg (5, never loads pp), Paeth (4).
// local
[[nodiscard]] AlVal xa_r5a_png_bpp1_onto(auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("lbl"), ".Lr5p_b1"), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("cbz"), int64_t{4}, ".Lr5p_zero"), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("cmp-i"), int64_t{0}, int64_t{1}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("bcond"), "eq", ".Lr5p_b1sub"), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("cmp-i"), int64_t{0}, int64_t{6}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("bcond"), "eq", ".Lr5p_b1sub"), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("cmp-i"), int64_t{0}, int64_t{3}), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("bcond"), "eq", ".Lr5p_b1avg"), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("cmp-i"), int64_t{0}, int64_t{5}), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("bcond"), "eq", ".Lr5p_b1favg"), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("cmp-i"), int64_t{0}, int64_t{4}), _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("bcond"), "ne", ".Lr5p_zero"), _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("movz"), int64_t{6}, int64_t{0}, int64_t{0}), _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = al_cons(sexp(al_sym("movz"), int64_t{7}, int64_t{0}, int64_t{0}), _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("mov-rr"), int64_t{8}, int64_t{4}), _x_th_15);
  [[maybe_unused]] const auto _x_th_17 = al_cons(sexp(al_sym("lbl"), ".Lr5p_b1plp"), _x_th_16);
  [[maybe_unused]] const auto _x_th_18 = al_cons(sexp(al_sym("ldr-b"), int64_t{9}, int64_t{3}, int64_t{0}), _x_th_17);
  [[maybe_unused]] const auto _x_th_19 = al_cons(sexp(al_sym("sub-r"), int64_t{10}, int64_t{9}, int64_t{7}), _x_th_18);
  [[maybe_unused]] const auto _x_th_20 = al_cons(sexp(al_sym("sub-r"), int64_t{11}, int64_t{6}, int64_t{7}), _x_th_19);
  [[maybe_unused]] const auto _x_th_21 = al_cons(sexp(al_sym("add-r"), int64_t{12}, int64_t{10}, int64_t{11}), _x_th_20);
  [[maybe_unused]] const auto _x_th_22 = al_cons(sexp(al_sym("cmp-i"), int64_t{10}, int64_t{0}), _x_th_21);
  [[maybe_unused]] const auto _x_th_23 = al_cons(sexp(al_sym("bcond"), "ge", ".Lr5p_b1pa"), _x_th_22);
  [[maybe_unused]] const auto _x_th_24 = al_cons(sexp(al_sym("sub-r"), int64_t{10}, int64_t{31}, int64_t{10}), _x_th_23);
  [[maybe_unused]] const auto _x_th_25 = al_cons(sexp(al_sym("lbl"), ".Lr5p_b1pa"), _x_th_24);
  [[maybe_unused]] const auto _x_th_26 = al_cons(sexp(al_sym("cmp-i"), int64_t{11}, int64_t{0}), _x_th_25);
  [[maybe_unused]] const auto _x_th_27 = al_cons(sexp(al_sym("bcond"), "ge", ".Lr5p_b1pb"), _x_th_26);
  [[maybe_unused]] const auto _x_th_28 = al_cons(sexp(al_sym("sub-r"), int64_t{11}, int64_t{31}, int64_t{11}), _x_th_27);
  [[maybe_unused]] const auto _x_th_29 = al_cons(sexp(al_sym("lbl"), ".Lr5p_b1pb"), _x_th_28);
  [[maybe_unused]] const auto _x_th_30 = al_cons(sexp(al_sym("cmp-i"), int64_t{12}, int64_t{0}), _x_th_29);
  [[maybe_unused]] const auto _x_th_31 = al_cons(sexp(al_sym("bcond"), "ge", ".Lr5p_b1pc"), _x_th_30);
  [[maybe_unused]] const auto _x_th_32 = al_cons(sexp(al_sym("sub-r"), int64_t{12}, int64_t{31}, int64_t{12}), _x_th_31);
  [[maybe_unused]] const auto _x_th_33 = al_cons(sexp(al_sym("lbl"), ".Lr5p_b1pc"), _x_th_32);
  [[maybe_unused]] const auto _x_th_34 = al_cons(sexp(al_sym("mov-rr"), int64_t{13}, int64_t{6}), _x_th_33);
  [[maybe_unused]] const auto _x_th_35 = al_cons(sexp(al_sym("cmp-r"), int64_t{11}, int64_t{10}), _x_th_34);
  [[maybe_unused]] const auto _x_th_36 = al_cons(sexp(al_sym("bcond"), "ge", ".Lr5p_b1nb"), _x_th_35);
  [[maybe_unused]] const auto _x_th_37 = al_cons(sexp(al_sym("mov-rr"), int64_t{10}, int64_t{11}), _x_th_36);
  [[maybe_unused]] const auto _x_th_38 = al_cons(sexp(al_sym("mov-rr"), int64_t{13}, int64_t{9}), _x_th_37);
  [[maybe_unused]] const auto _x_th_39 = al_cons(sexp(al_sym("lbl"), ".Lr5p_b1nb"), _x_th_38);
  [[maybe_unused]] const auto _x_th_40 = al_cons(sexp(al_sym("cmp-r"), int64_t{12}, int64_t{10}), _x_th_39);
  [[maybe_unused]] const auto _x_th_41 = al_cons(sexp(al_sym("bcond"), "ge", ".Lr5p_b1nc"), _x_th_40);
  [[maybe_unused]] const auto _x_th_42 = al_cons(sexp(al_sym("mov-rr"), int64_t{13}, int64_t{7}), _x_th_41);
  [[maybe_unused]] const auto _x_th_43 = al_cons(sexp(al_sym("lbl"), ".Lr5p_b1nc"), _x_th_42);
  [[maybe_unused]] const auto _x_th_44 = al_cons(sexp(al_sym("ldr-b"), int64_t{14}, int64_t{2}, int64_t{0}), _x_th_43);
  [[maybe_unused]] const auto _x_th_45 = al_cons(sexp(al_sym("add-r"), int64_t{13}, int64_t{13}, int64_t{14}), _x_th_44);
  [[maybe_unused]] const auto _x_th_46 = al_cons(sexp(al_sym("ubfm"), int64_t{6}, int64_t{13}, int64_t{0}, int64_t{7}), _x_th_45);
  [[maybe_unused]] const auto _x_th_47 = al_cons(sexp(al_sym("str-b"), int64_t{6}, int64_t{1}, int64_t{0}), _x_th_46);
  [[maybe_unused]] const auto _x_th_48 = al_cons(sexp(al_sym("mov-rr"), int64_t{7}, int64_t{9}), _x_th_47);
  [[maybe_unused]] const auto _x_th_49 = al_cons(sexp(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{1}), _x_th_48);
  [[maybe_unused]] const auto _x_th_50 = al_cons(sexp(al_sym("add-i"), int64_t{2}, int64_t{2}, int64_t{1}), _x_th_49);
  [[maybe_unused]] const auto _x_th_51 = al_cons(sexp(al_sym("add-i"), int64_t{3}, int64_t{3}, int64_t{1}), _x_th_50);
  [[maybe_unused]] const auto _x_th_52 = al_cons(sexp(al_sym("sub-i"), int64_t{8}, int64_t{8}, int64_t{1}), _x_th_51);
  [[maybe_unused]] const auto _x_th_53 = al_cons(sexp(al_sym("cbnz"), int64_t{8}, ".Lr5p_b1plp"), _x_th_52);
  [[maybe_unused]] const auto _x_th_54 = al_cons(sexp(al_sym("mov-rr"), int64_t{0}, int64_t{4}), _x_th_53);
  [[maybe_unused]] const auto _x_th_55 = al_cons(sexp(al_sym("b"), ".Lr5p_ret"), _x_th_54);
  [[maybe_unused]] const auto _x_th_56 = al_cons(sexp(al_sym("lbl"), ".Lr5p_b1sub"), _x_th_55);
  [[maybe_unused]] const auto _x_th_57 = al_cons(sexp(al_sym("movz"), int64_t{6}, int64_t{0}, int64_t{0}), _x_th_56);
  [[maybe_unused]] const auto _x_th_58 = al_cons(sexp(al_sym("mov-rr"), int64_t{7}, int64_t{4}), _x_th_57);
  [[maybe_unused]] const auto _x_th_59 = al_cons(sexp(al_sym("lbl"), ".Lr5p_b1slp"), _x_th_58);
  [[maybe_unused]] const auto _x_th_60 = al_cons(sexp(al_sym("ldr-b"), int64_t{8}, int64_t{2}, int64_t{0}), _x_th_59);
  [[maybe_unused]] const auto _x_th_61 = al_cons(sexp(al_sym("add-r"), int64_t{6}, int64_t{6}, int64_t{8}), _x_th_60);
  [[maybe_unused]] const auto _x_th_62 = al_cons(sexp(al_sym("ubfm"), int64_t{6}, int64_t{6}, int64_t{0}, int64_t{7}), _x_th_61);
  [[maybe_unused]] const auto _x_th_63 = al_cons(sexp(al_sym("str-b"), int64_t{6}, int64_t{1}, int64_t{0}), _x_th_62);
  [[maybe_unused]] const auto _x_th_64 = al_cons(sexp(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{1}), _x_th_63);
  [[maybe_unused]] const auto _x_th_65 = al_cons(sexp(al_sym("add-i"), int64_t{2}, int64_t{2}, int64_t{1}), _x_th_64);
  [[maybe_unused]] const auto _x_th_66 = al_cons(sexp(al_sym("sub-i"), int64_t{7}, int64_t{7}, int64_t{1}), _x_th_65);
  [[maybe_unused]] const auto _x_th_67 = al_cons(sexp(al_sym("cbnz"), int64_t{7}, ".Lr5p_b1slp"), _x_th_66);
  [[maybe_unused]] const auto _x_th_68 = al_cons(sexp(al_sym("mov-rr"), int64_t{0}, int64_t{4}), _x_th_67);
  [[maybe_unused]] const auto _x_th_69 = al_cons(sexp(al_sym("b"), ".Lr5p_ret"), _x_th_68);
  [[maybe_unused]] const auto _x_th_70 = al_cons(sexp(al_sym("lbl"), ".Lr5p_b1avg"), _x_th_69);
  [[maybe_unused]] const auto _x_th_71 = al_cons(sexp(al_sym("movz"), int64_t{6}, int64_t{0}, int64_t{0}), _x_th_70);
  [[maybe_unused]] const auto _x_th_72 = al_cons(sexp(al_sym("mov-rr"), int64_t{7}, int64_t{4}), _x_th_71);
  [[maybe_unused]] const auto _x_th_73 = al_cons(sexp(al_sym("lbl"), ".Lr5p_b1alp"), _x_th_72);
  [[maybe_unused]] const auto _x_th_74 = al_cons(sexp(al_sym("ldr-b"), int64_t{8}, int64_t{2}, int64_t{0}), _x_th_73);
  [[maybe_unused]] const auto _x_th_75 = al_cons(sexp(al_sym("ldr-b"), int64_t{9}, int64_t{3}, int64_t{0}), _x_th_74);
  [[maybe_unused]] const auto _x_th_76 = al_cons(sexp(al_sym("add-r"), int64_t{6}, int64_t{6}, int64_t{9}), _x_th_75);
  [[maybe_unused]] const auto _x_th_77 = al_cons(sexp(al_sym("ubfm"), int64_t{6}, int64_t{6}, int64_t{1}, int64_t{63}), _x_th_76);
  [[maybe_unused]] const auto _x_th_78 = al_cons(sexp(al_sym("add-r"), int64_t{6}, int64_t{6}, int64_t{8}), _x_th_77);
  [[maybe_unused]] const auto _x_th_79 = al_cons(sexp(al_sym("ubfm"), int64_t{6}, int64_t{6}, int64_t{0}, int64_t{7}), _x_th_78);
  [[maybe_unused]] const auto _x_th_80 = al_cons(sexp(al_sym("str-b"), int64_t{6}, int64_t{1}, int64_t{0}), _x_th_79);
  [[maybe_unused]] const auto _x_th_81 = al_cons(sexp(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{1}), _x_th_80);
  [[maybe_unused]] const auto _x_th_82 = al_cons(sexp(al_sym("add-i"), int64_t{2}, int64_t{2}, int64_t{1}), _x_th_81);
  [[maybe_unused]] const auto _x_th_83 = al_cons(sexp(al_sym("add-i"), int64_t{3}, int64_t{3}, int64_t{1}), _x_th_82);
  [[maybe_unused]] const auto _x_th_84 = al_cons(sexp(al_sym("sub-i"), int64_t{7}, int64_t{7}, int64_t{1}), _x_th_83);
  [[maybe_unused]] const auto _x_th_85 = al_cons(sexp(al_sym("cbnz"), int64_t{7}, ".Lr5p_b1alp"), _x_th_84);
  [[maybe_unused]] const auto _x_th_86 = al_cons(sexp(al_sym("mov-rr"), int64_t{0}, int64_t{4}), _x_th_85);
  [[maybe_unused]] const auto _x_th_87 = al_cons(sexp(al_sym("b"), ".Lr5p_ret"), _x_th_86);
  [[maybe_unused]] const auto _x_th_88 = al_cons(sexp(al_sym("lbl"), ".Lr5p_b1favg"), _x_th_87);
  [[maybe_unused]] const auto _x_th_89 = al_cons(sexp(al_sym("movz"), int64_t{6}, int64_t{0}, int64_t{0}), _x_th_88);
  [[maybe_unused]] const auto _x_th_90 = al_cons(sexp(al_sym("mov-rr"), int64_t{7}, int64_t{4}), _x_th_89);
  [[maybe_unused]] const auto _x_th_91 = al_cons(sexp(al_sym("lbl"), ".Lr5p_b1flp"), _x_th_90);
  [[maybe_unused]] const auto _x_th_92 = al_cons(sexp(al_sym("ldr-b"), int64_t{8}, int64_t{2}, int64_t{0}), _x_th_91);
  [[maybe_unused]] const auto _x_th_93 = al_cons(sexp(al_sym("ubfm"), int64_t{6}, int64_t{6}, int64_t{1}, int64_t{63}), _x_th_92);
  [[maybe_unused]] const auto _x_th_94 = al_cons(sexp(al_sym("add-r"), int64_t{6}, int64_t{6}, int64_t{8}), _x_th_93);
  [[maybe_unused]] const auto _x_th_95 = al_cons(sexp(al_sym("ubfm"), int64_t{6}, int64_t{6}, int64_t{0}, int64_t{7}), _x_th_94);
  [[maybe_unused]] const auto _x_th_96 = al_cons(sexp(al_sym("str-b"), int64_t{6}, int64_t{1}, int64_t{0}), _x_th_95);
  [[maybe_unused]] const auto _x_th_97 = al_cons(sexp(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{1}), _x_th_96);
  [[maybe_unused]] const auto _x_th_98 = al_cons(sexp(al_sym("add-i"), int64_t{2}, int64_t{2}, int64_t{1}), _x_th_97);
  [[maybe_unused]] const auto _x_th_99 = al_cons(sexp(al_sym("sub-i"), int64_t{7}, int64_t{7}, int64_t{1}), _x_th_98);
  [[maybe_unused]] const auto _x_th_100 = al_cons(sexp(al_sym("cbnz"), int64_t{7}, ".Lr5p_b1flp"), _x_th_99);
  [[maybe_unused]] const auto _x_th_101 = al_cons(sexp(al_sym("mov-rr"), int64_t{0}, int64_t{4}), _x_th_100);
  return al_cons(sexp(al_sym("b"), ".Lr5p_ret"), _x_th_101);
}

/// Emit AArch64 `flt 7` (pal8 RGB24 single/multi-row, nrows=x15), `flt 8` (pal8 RGBA32), `flt 12` (i32->u8 + bpp=3 2-lit pack).
/// Entry: x1=dp, x2=rp, x3=pp, x4=rb, x5=bpp, x15=nrows (for flt 7). Uses only caller-saved x0..x17 + v0..v1!
// local
[[nodiscard]] AlVal xa_r5a_png_ext_onto(auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("lbl"), ".Lr5a_pal8_rgb"), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("movz"), int64_t{10}, int64_t{0}, int64_t{0}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("lbl"), ".Lr5a_p8_row"), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("cbz"), int64_t{15}, ".Lr5a_p8_go"), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("ldr-b"), int64_t{6}, int64_t{2}, int64_t{0}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("cbnz"), int64_t{6}, ".Lr5a_p8_oob"), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("add-i"), int64_t{2}, int64_t{2}, int64_t{1}), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("lbl"), ".Lr5a_p8_go"), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("mov-rr"), int64_t{9}, int64_t{4}), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("lbl"), ".Lr5a_p8_q"), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("cmp-i"), int64_t{9}, int64_t{5}), _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("bcond"), "lo", ".Lr5a_p8_t"), _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("ldr-b"), int64_t{11}, int64_t{2}, int64_t{0}), _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = al_cons(sexp(al_sym("ldr-rw"), int64_t{12}, int64_t{3}, int64_t{11}, int64_t{1}), _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("orr-r"), int64_t{10}, int64_t{10}, int64_t{12}), _x_th_15);
  [[maybe_unused]] const auto _x_th_17 = al_cons(sexp(al_sym("str-w"), int64_t{12}, int64_t{1}, int64_t{0}), _x_th_16);
  [[maybe_unused]] const auto _x_th_18 = al_cons(sexp(al_sym("ldr-b"), int64_t{11}, int64_t{2}, int64_t{1}), _x_th_17);
  [[maybe_unused]] const auto _x_th_19 = al_cons(sexp(al_sym("ldr-rw"), int64_t{12}, int64_t{3}, int64_t{11}, int64_t{1}), _x_th_18);
  [[maybe_unused]] const auto _x_th_20 = al_cons(sexp(al_sym("orr-r"), int64_t{10}, int64_t{10}, int64_t{12}), _x_th_19);
  [[maybe_unused]] const auto _x_th_21 = al_cons(sexp(al_sym("add-i"), int64_t{6}, int64_t{1}, int64_t{3}), _x_th_20);
  [[maybe_unused]] const auto _x_th_22 = al_cons(sexp(al_sym("str-w"), int64_t{12}, int64_t{6}, int64_t{0}), _x_th_21);
  [[maybe_unused]] const auto _x_th_23 = al_cons(sexp(al_sym("ldr-b"), int64_t{11}, int64_t{2}, int64_t{2}), _x_th_22);
  [[maybe_unused]] const auto _x_th_24 = al_cons(sexp(al_sym("ldr-rw"), int64_t{12}, int64_t{3}, int64_t{11}, int64_t{1}), _x_th_23);
  [[maybe_unused]] const auto _x_th_25 = al_cons(sexp(al_sym("orr-r"), int64_t{10}, int64_t{10}, int64_t{12}), _x_th_24);
  [[maybe_unused]] const auto _x_th_26 = al_cons(sexp(al_sym("add-i"), int64_t{6}, int64_t{1}, int64_t{6}), _x_th_25);
  [[maybe_unused]] const auto _x_th_27 = al_cons(sexp(al_sym("str-w"), int64_t{12}, int64_t{6}, int64_t{0}), _x_th_26);
  [[maybe_unused]] const auto _x_th_28 = al_cons(sexp(al_sym("ldr-b"), int64_t{11}, int64_t{2}, int64_t{3}), _x_th_27);
  [[maybe_unused]] const auto _x_th_29 = al_cons(sexp(al_sym("ldr-rw"), int64_t{12}, int64_t{3}, int64_t{11}, int64_t{1}), _x_th_28);
  [[maybe_unused]] const auto _x_th_30 = al_cons(sexp(al_sym("orr-r"), int64_t{10}, int64_t{10}, int64_t{12}), _x_th_29);
  [[maybe_unused]] const auto _x_th_31 = al_cons(sexp(al_sym("add-i"), int64_t{6}, int64_t{1}, int64_t{9}), _x_th_30);
  [[maybe_unused]] const auto _x_th_32 = al_cons(sexp(al_sym("str-w"), int64_t{12}, int64_t{6}, int64_t{0}), _x_th_31);
  [[maybe_unused]] const auto _x_th_33 = al_cons(sexp(al_sym("add-i"), int64_t{2}, int64_t{2}, int64_t{4}), _x_th_32);
  [[maybe_unused]] const auto _x_th_34 = al_cons(sexp(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{12}), _x_th_33);
  [[maybe_unused]] const auto _x_th_35 = al_cons(sexp(al_sym("sub-i"), int64_t{9}, int64_t{9}, int64_t{4}), _x_th_34);
  [[maybe_unused]] const auto _x_th_36 = al_cons(sexp(al_sym("b"), ".Lr5a_p8_q"), _x_th_35);
  [[maybe_unused]] const auto _x_th_37 = al_cons(sexp(al_sym("lbl"), ".Lr5a_p8_t"), _x_th_36);
  [[maybe_unused]] const auto _x_th_38 = al_cons(sexp(al_sym("cbz"), int64_t{9}, ".Lr5a_p8_rdn"), _x_th_37);
  [[maybe_unused]] const auto _x_th_39 = al_cons(sexp(al_sym("ldr-b"), int64_t{11}, int64_t{2}, int64_t{0}), _x_th_38);
  [[maybe_unused]] const auto _x_th_40 = al_cons(sexp(al_sym("ldr-rw"), int64_t{12}, int64_t{3}, int64_t{11}, int64_t{1}), _x_th_39);
  [[maybe_unused]] const auto _x_th_41 = al_cons(sexp(al_sym("orr-r"), int64_t{10}, int64_t{10}, int64_t{12}), _x_th_40);
  [[maybe_unused]] const auto _x_th_42 = al_cons(sexp(al_sym("str-h"), int64_t{12}, int64_t{1}, int64_t{0}), _x_th_41);
  [[maybe_unused]] const auto _x_th_43 = al_cons(sexp(al_sym("ubfm"), int64_t{13}, int64_t{12}, int64_t{16}, int64_t{23}), _x_th_42);
  [[maybe_unused]] const auto _x_th_44 = al_cons(sexp(al_sym("str-b"), int64_t{13}, int64_t{1}, int64_t{2}), _x_th_43);
  [[maybe_unused]] const auto _x_th_45 = al_cons(sexp(al_sym("add-i"), int64_t{2}, int64_t{2}, int64_t{1}), _x_th_44);
  [[maybe_unused]] const auto _x_th_46 = al_cons(sexp(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{3}), _x_th_45);
  [[maybe_unused]] const auto _x_th_47 = al_cons(sexp(al_sym("sub-i"), int64_t{9}, int64_t{9}, int64_t{1}), _x_th_46);
  [[maybe_unused]] const auto _x_th_48 = al_cons(sexp(al_sym("b"), ".Lr5a_p8_t"), _x_th_47);
  [[maybe_unused]] const auto _x_th_49 = al_cons(sexp(al_sym("lbl"), ".Lr5a_p8_rdn"), _x_th_48);
  [[maybe_unused]] const auto _x_th_50 = al_cons(sexp(al_sym("cmp-i"), int64_t{15}, int64_t{1}), _x_th_49);
  [[maybe_unused]] const auto _x_th_51 = al_cons(sexp(al_sym("bcond"), "le", ".Lr5a_p8_end"), _x_th_50);
  [[maybe_unused]] const auto _x_th_52 = al_cons(sexp(al_sym("sub-i"), int64_t{15}, int64_t{15}, int64_t{1}), _x_th_51);
  [[maybe_unused]] const auto _x_th_53 = al_cons(sexp(al_sym("b"), ".Lr5a_p8_row"), _x_th_52);
  [[maybe_unused]] const auto _x_th_54 = al_cons(sexp(al_sym("lbl"), ".Lr5a_p8_end"), _x_th_53);
  [[maybe_unused]] const auto _x_th_55 = al_cons(sexp(al_sym("sbfm"), int64_t{10}, int64_t{10}, int64_t{0}, int64_t{31}), _x_th_54);
  [[maybe_unused]] const auto _x_th_56 = al_cons(sexp(al_sym("cmp-i"), int64_t{10}, int64_t{0}), _x_th_55);
  [[maybe_unused]] const auto _x_th_57 = al_cons(sexp(al_sym("bcond"), "lt", ".Lr5a_p8_oob"), _x_th_56);
  [[maybe_unused]] const auto _x_th_58 = al_cons(sexp(al_sym("mov-rr"), int64_t{0}, int64_t{4}), _x_th_57);
  [[maybe_unused]] const auto _x_th_59 = al_cons(sexp(al_sym("b"), ".Lr5a_ext_r"), _x_th_58);
  [[maybe_unused]] const auto _x_th_60 = al_cons(sexp(al_sym("lbl"), ".Lr5a_p8_oob"), _x_th_59);
  [[maybe_unused]] const auto _x_th_61 = al_cons(sexp(al_sym("movz"), int64_t{0}, int64_t{1}, int64_t{0}), _x_th_60);
  [[maybe_unused]] const auto _x_th_62 = al_cons(sexp(al_sym("sub-r"), int64_t{0}, int64_t{31}, int64_t{0}), _x_th_61);
  [[maybe_unused]] const auto _x_th_63 = al_cons(sexp(al_sym("b"), ".Lr5a_ext_r"), _x_th_62);
  [[maybe_unused]] const auto _x_th_64 = al_cons(sexp(al_sym("lbl"), ".Lr5a_pal8_rgba"), _x_th_63);
  [[maybe_unused]] const auto _x_th_65 = al_cons(sexp(al_sym("mov-rr"), int64_t{9}, int64_t{4}), _x_th_64);
  [[maybe_unused]] const auto _x_th_66 = al_cons(sexp(al_sym("lbl"), ".Lr5a_p8a_q"), _x_th_65);
  [[maybe_unused]] const auto _x_th_67 = al_cons(sexp(al_sym("cmp-i"), int64_t{9}, int64_t{4}), _x_th_66);
  [[maybe_unused]] const auto _x_th_68 = al_cons(sexp(al_sym("bcond"), "lo", ".Lr5a_p8a_t"), _x_th_67);
  [[maybe_unused]] const auto _x_th_69 = al_cons(sexp(al_sym("ldr-b"), int64_t{11}, int64_t{2}, int64_t{0}), _x_th_68);
  [[maybe_unused]] const auto _x_th_70 = al_cons(sexp(al_sym("ldr-rw"), int64_t{12}, int64_t{3}, int64_t{11}, int64_t{1}), _x_th_69);
  [[maybe_unused]] const auto _x_th_71 = al_cons(sexp(al_sym("str-w"), int64_t{12}, int64_t{1}, int64_t{0}), _x_th_70);
  [[maybe_unused]] const auto _x_th_72 = al_cons(sexp(al_sym("ldr-b"), int64_t{11}, int64_t{2}, int64_t{1}), _x_th_71);
  [[maybe_unused]] const auto _x_th_73 = al_cons(sexp(al_sym("ldr-rw"), int64_t{12}, int64_t{3}, int64_t{11}, int64_t{1}), _x_th_72);
  [[maybe_unused]] const auto _x_th_74 = al_cons(sexp(al_sym("str-w"), int64_t{12}, int64_t{1}, int64_t{4}), _x_th_73);
  [[maybe_unused]] const auto _x_th_75 = al_cons(sexp(al_sym("ldr-b"), int64_t{11}, int64_t{2}, int64_t{2}), _x_th_74);
  [[maybe_unused]] const auto _x_th_76 = al_cons(sexp(al_sym("ldr-rw"), int64_t{12}, int64_t{3}, int64_t{11}, int64_t{1}), _x_th_75);
  [[maybe_unused]] const auto _x_th_77 = al_cons(sexp(al_sym("str-w"), int64_t{12}, int64_t{1}, int64_t{8}), _x_th_76);
  [[maybe_unused]] const auto _x_th_78 = al_cons(sexp(al_sym("ldr-b"), int64_t{11}, int64_t{2}, int64_t{3}), _x_th_77);
  [[maybe_unused]] const auto _x_th_79 = al_cons(sexp(al_sym("ldr-rw"), int64_t{12}, int64_t{3}, int64_t{11}, int64_t{1}), _x_th_78);
  [[maybe_unused]] const auto _x_th_80 = al_cons(sexp(al_sym("str-w"), int64_t{12}, int64_t{1}, int64_t{12}), _x_th_79);
  [[maybe_unused]] const auto _x_th_81 = al_cons(sexp(al_sym("add-i"), int64_t{2}, int64_t{2}, int64_t{4}), _x_th_80);
  [[maybe_unused]] const auto _x_th_82 = al_cons(sexp(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{16}), _x_th_81);
  [[maybe_unused]] const auto _x_th_83 = al_cons(sexp(al_sym("sub-i"), int64_t{9}, int64_t{9}, int64_t{4}), _x_th_82);
  [[maybe_unused]] const auto _x_th_84 = al_cons(sexp(al_sym("b"), ".Lr5a_p8a_q"), _x_th_83);
  [[maybe_unused]] const auto _x_th_85 = al_cons(sexp(al_sym("lbl"), ".Lr5a_p8a_t"), _x_th_84);
  [[maybe_unused]] const auto _x_th_86 = al_cons(sexp(al_sym("cbz"), int64_t{9}, ".Lr5a_p8a_end"), _x_th_85);
  [[maybe_unused]] const auto _x_th_87 = al_cons(sexp(al_sym("ldr-b"), int64_t{11}, int64_t{2}, int64_t{0}), _x_th_86);
  [[maybe_unused]] const auto _x_th_88 = al_cons(sexp(al_sym("ldr-rw"), int64_t{12}, int64_t{3}, int64_t{11}, int64_t{1}), _x_th_87);
  [[maybe_unused]] const auto _x_th_89 = al_cons(sexp(al_sym("str-w"), int64_t{12}, int64_t{1}, int64_t{0}), _x_th_88);
  [[maybe_unused]] const auto _x_th_90 = al_cons(sexp(al_sym("add-i"), int64_t{2}, int64_t{2}, int64_t{1}), _x_th_89);
  [[maybe_unused]] const auto _x_th_91 = al_cons(sexp(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{4}), _x_th_90);
  [[maybe_unused]] const auto _x_th_92 = al_cons(sexp(al_sym("sub-i"), int64_t{9}, int64_t{9}, int64_t{1}), _x_th_91);
  [[maybe_unused]] const auto _x_th_93 = al_cons(sexp(al_sym("b"), ".Lr5a_p8a_t"), _x_th_92);
  [[maybe_unused]] const auto _x_th_94 = al_cons(sexp(al_sym("lbl"), ".Lr5a_p8a_end"), _x_th_93);
  [[maybe_unused]] const auto _x_th_95 = al_cons(sexp(al_sym("mov-rr"), int64_t{0}, int64_t{4}), _x_th_94);
  [[maybe_unused]] const auto _x_th_96 = al_cons(sexp(al_sym("b"), ".Lr5a_ext_r"), _x_th_95);
  [[maybe_unused]] const auto _x_th_97 = al_cons(sexp(al_sym("lbl"), ".Lr5a_i32u8"), _x_th_96);
  [[maybe_unused]] const auto _x_th_98 = al_cons(sexp(al_sym("cmp-i"), int64_t{5}, int64_t{0}), _x_th_97);
  [[maybe_unused]] const auto _x_th_99 = al_cons(sexp(al_sym("bcond"), "eq", ".Lr5a_i32c"), _x_th_98);
  [[maybe_unused]] const auto _x_th_100 = al_cons(sexp(al_sym("cmp-i"), int64_t{5}, int64_t{3}), _x_th_99);
  [[maybe_unused]] const auto _x_th_101 = al_cons(sexp(al_sym("bcond"), "ne", ".Lr5a_i32sw"), _x_th_100);
  [[maybe_unused]] const auto _x_th_102 = al_cons(sexp(al_sym("lbl"), ".Lr5a_i32c"), _x_th_101);
  [[maybe_unused]] const auto _x_th_103 = al_cons(sexp(al_sym("mov-rr"), int64_t{7}, int64_t{1}), _x_th_102);
  [[maybe_unused]] const auto _x_th_104 = al_cons(sexp(al_sym("mov-rr"), int64_t{9}, int64_t{4}), _x_th_103);
  [[maybe_unused]] const auto _x_th_105 = al_cons(sexp(al_sym("lbl"), ".Lr5a_i32q"), _x_th_104);
  [[maybe_unused]] const auto _x_th_106 = al_cons(sexp(al_sym("cmp-i"), int64_t{9}, int64_t{4}), _x_th_105);
  [[maybe_unused]] const auto _x_th_107 = al_cons(sexp(al_sym("bcond"), "lo", ".Lr5a_i32s"), _x_th_106);
  [[maybe_unused]] const auto _x_th_108 = al_cons(xa_r5a_r2(int64_t{1019282432}, int64_t{0}, int64_t{2}), _x_th_107);
  [[maybe_unused]] const auto _x_th_109 = al_cons(xa_r5a_r2(int64_t{1015088128}, int64_t{0}, int64_t{1}), _x_th_108);
  [[maybe_unused]] const auto _x_th_110 = al_cons(sexp(al_sym("sub-i"), int64_t{9}, int64_t{9}, int64_t{4}), _x_th_109);
  [[maybe_unused]] const auto _x_th_111 = al_cons(sexp(al_sym("b"), ".Lr5a_i32q"), _x_th_110);
  [[maybe_unused]] const auto _x_th_112 = al_cons(sexp(al_sym("lbl"), ".Lr5a_i32s"), _x_th_111);
  [[maybe_unused]] const auto _x_th_113 = al_cons(sexp(al_sym("cbz"), int64_t{9}, ".Lr5a_i32p2"), _x_th_112);
  [[maybe_unused]] const auto _x_th_114 = al_cons(sexp(al_sym("ldr-w"), int64_t{11}, int64_t{2}, int64_t{0}), _x_th_113);
  [[maybe_unused]] const auto _x_th_115 = al_cons(sexp(al_sym("str-w"), int64_t{11}, int64_t{1}, int64_t{0}), _x_th_114);
  [[maybe_unused]] const auto _x_th_116 = al_cons(sexp(al_sym("add-i"), int64_t{2}, int64_t{2}, int64_t{4}), _x_th_115);
  [[maybe_unused]] const auto _x_th_117 = al_cons(sexp(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{4}), _x_th_116);
  [[maybe_unused]] const auto _x_th_118 = al_cons(sexp(al_sym("sub-i"), int64_t{9}, int64_t{9}, int64_t{1}), _x_th_117);
  [[maybe_unused]] const auto _x_th_119 = al_cons(sexp(al_sym("b"), ".Lr5a_i32s"), _x_th_118);
  [[maybe_unused]] const auto _x_th_120 = al_cons(sexp(al_sym("lbl"), ".Lr5a_i32p2"), _x_th_119);
  [[maybe_unused]] const auto _x_th_121 = al_cons(sexp(al_sym("cmp-i"), int64_t{5}, int64_t{3}), _x_th_120);
  [[maybe_unused]] const auto _x_th_122 = al_cons(sexp(al_sym("bcond"), "ne", ".Lr5a_i32dn"), _x_th_121);
  [[maybe_unused]] const auto _x_th_123 = al_cons(sexp(al_sym("movz"), int64_t{9}, int64_t{2047}, int64_t{0}), _x_th_122);
  [[maybe_unused]] const auto _x_th_124 = al_cons(sexp(al_sym("movz"), int64_t{14}, int64_t{256}, int64_t{1}), _x_th_123);
  [[maybe_unused]] const auto _x_th_125 = al_cons(sexp(al_sym("movz"), int64_t{15}, int64_t{512}, int64_t{1}), _x_th_124);
  [[maybe_unused]] const auto _x_th_126 = al_cons(sexp(al_sym("lbl"), ".Lr5a_p2lp"), _x_th_125);
  [[maybe_unused]] const auto _x_th_127 = al_cons(sexp(al_sym("ldr-rw"), int64_t{11}, int64_t{7}, int64_t{9}, int64_t{1}), _x_th_126);
  [[maybe_unused]] const auto _x_th_128 = al_cons(sexp(al_sym("sub-r"), int64_t{12}, int64_t{11}, int64_t{14}), _x_th_127);
  [[maybe_unused]] const auto _x_th_129 = al_cons(sexp(al_sym("cmp-r"), int64_t{12}, int64_t{14}), _x_th_128);
  [[maybe_unused]] const auto _x_th_130 = al_cons(sexp(al_sym("bcond"), "hs", ".Lr5a_p2nx"), _x_th_129);
  [[maybe_unused]] const auto _x_th_131 = al_cons(sexp(al_sym("ubfm"), int64_t{12}, int64_t{11}, int64_t{0}, int64_t{3}), _x_th_130);
  [[maybe_unused]] const auto _x_th_132 = al_cons(sexp(al_sym("cmp-i"), int64_t{12}, int64_t{10}), _x_th_131);
  [[maybe_unused]] const auto _x_th_133 = al_cons(sexp(al_sym("bcond"), "hi", ".Lr5a_p2nx"), _x_th_132);
  [[maybe_unused]] const auto _x_th_134 = al_cons(sexp(al_sym("lsrv"), int64_t{13}, int64_t{9}, int64_t{12}), _x_th_133);
  [[maybe_unused]] const auto _x_th_135 = al_cons(sexp(al_sym("ldr-rw"), int64_t{13}, int64_t{7}, int64_t{13}, int64_t{1}), _x_th_134);
  [[maybe_unused]] const auto _x_th_136 = al_cons(sexp(al_sym("sub-r"), int64_t{16}, int64_t{13}, int64_t{14}), _x_th_135);
  [[maybe_unused]] const auto _x_th_137 = al_cons(sexp(al_sym("cmp-r"), int64_t{16}, int64_t{14}), _x_th_136);
  [[maybe_unused]] const auto _x_th_138 = al_cons(sexp(al_sym("bcond"), "hs", ".Lr5a_p2nx"), _x_th_137);
  [[maybe_unused]] const auto _x_th_139 = al_cons(sexp(al_sym("ubfm"), int64_t{16}, int64_t{13}, int64_t{0}, int64_t{3}), _x_th_138);
  [[maybe_unused]] const auto _x_th_140 = al_cons(sexp(al_sym("add-r"), int64_t{12}, int64_t{12}, int64_t{16}), _x_th_139);
  [[maybe_unused]] const auto _x_th_141 = al_cons(sexp(al_sym("cmp-i"), int64_t{12}, int64_t{11}), _x_th_140);
  [[maybe_unused]] const auto _x_th_142 = al_cons(sexp(al_sym("bcond"), "hi", ".Lr5a_p2nx"), _x_th_141);
  [[maybe_unused]] const auto _x_th_143 = al_cons(sexp(al_sym("ubfm"), int64_t{11}, int64_t{11}, int64_t{8}, int64_t{15}), _x_th_142);
  [[maybe_unused]] const auto _x_th_144 = al_cons(sexp(al_sym("orr-r-lsl"), int64_t{12}, int64_t{12}, int64_t{11}, int64_t{8}), _x_th_143);
  [[maybe_unused]] const auto _x_th_145 = al_cons(sexp(al_sym("ubfm"), int64_t{13}, int64_t{13}, int64_t{8}, int64_t{15}), _x_th_144);
  [[maybe_unused]] const auto _x_th_146 = al_cons(sexp(al_sym("orr-r-lsl"), int64_t{12}, int64_t{12}, int64_t{13}, int64_t{16}), _x_th_145);
  [[maybe_unused]] const auto _x_th_147 = al_cons(sexp(al_sym("orr-r"), int64_t{12}, int64_t{12}, int64_t{15}), _x_th_146);
  [[maybe_unused]] const auto _x_th_148 = al_cons(sexp(al_sym("str-rw"), int64_t{12}, int64_t{7}, int64_t{9}, int64_t{1}), _x_th_147);
  [[maybe_unused]] const auto _x_th_149 = al_cons(sexp(al_sym("lbl"), ".Lr5a_p2nx"), _x_th_148);
  [[maybe_unused]] const auto _x_th_150 = al_cons(sexp(al_sym("sub-i"), int64_t{9}, int64_t{9}, int64_t{1}), _x_th_149);
  [[maybe_unused]] const auto _x_th_151 = al_cons(sexp(al_sym("cmp-i"), int64_t{9}, int64_t{0}), _x_th_150);
  [[maybe_unused]] const auto _x_th_152 = al_cons(sexp(al_sym("bcond"), "ge", ".Lr5a_p2lp"), _x_th_151);
  [[maybe_unused]] const auto _x_th_153 = al_cons(sexp(al_sym("lbl"), ".Lr5a_i32dn"), _x_th_152);
  [[maybe_unused]] const auto _x_th_154 = al_cons(sexp(al_sym("mov-rr"), int64_t{0}, int64_t{4}), _x_th_153);
  [[maybe_unused]] const auto _x_th_155 = al_cons(sexp(al_sym("b"), ".Lr5a_ext_r"), _x_th_154);
  [[maybe_unused]] const auto _x_th_156 = al_cons(sexp(al_sym("lbl"), ".Lr5a_i32sw"), _x_th_155);
  [[maybe_unused]] const auto _x_th_157 = al_cons(sexp(al_sym("mov-rr"), int64_t{9}, int64_t{4}), _x_th_156);
  [[maybe_unused]] const auto _x_th_158 = al_cons(sexp(al_sym("lbl"), ".Lr5a_swlp"), _x_th_157);
  [[maybe_unused]] const auto _x_th_159 = al_cons(sexp(al_sym("cbz"), int64_t{9}, ".Lr5a_i32dn"), _x_th_158);
  [[maybe_unused]] const auto _x_th_160 = al_cons(sexp(al_sym("ldr-w"), int64_t{11}, int64_t{2}, int64_t{0}), _x_th_159);
  [[maybe_unused]] const auto _x_th_161 = al_cons(sexp(al_sym("ubfm"), int64_t{12}, int64_t{11}, int64_t{0}, int64_t{7}), _x_th_160);
  [[maybe_unused]] const auto _x_th_162 = al_cons(sexp(al_sym("ubfm"), int64_t{13}, int64_t{11}, int64_t{8}, int64_t{15}), _x_th_161);
  [[maybe_unused]] const auto _x_th_163 = al_cons(sexp(al_sym("ubfm"), int64_t{14}, int64_t{11}, int64_t{16}, int64_t{23}), _x_th_162);
  [[maybe_unused]] const auto _x_th_164 = al_cons(sexp(al_sym("ubfm"), int64_t{15}, int64_t{11}, int64_t{24}, int64_t{31}), _x_th_163);
  [[maybe_unused]] const auto _x_th_165 = al_cons(sexp(al_sym("cmp-i"), int64_t{5}, int64_t{2}), _x_th_164);
  [[maybe_unused]] const auto _x_th_166 = al_cons(sexp(al_sym("bcond"), "ne", ".Lr5a_swnog"), _x_th_165);
  [[maybe_unused]] const auto _x_th_167 = al_cons(sexp(al_sym("add-r"), int64_t{12}, int64_t{12}, int64_t{13}), _x_th_166);
  [[maybe_unused]] const auto _x_th_168 = al_cons(sexp(al_sym("ubfm"), int64_t{12}, int64_t{12}, int64_t{0}, int64_t{7}), _x_th_167);
  [[maybe_unused]] const auto _x_th_169 = al_cons(sexp(al_sym("add-r"), int64_t{14}, int64_t{14}, int64_t{13}), _x_th_168);
  [[maybe_unused]] const auto _x_th_170 = al_cons(sexp(al_sym("ubfm"), int64_t{14}, int64_t{14}, int64_t{0}, int64_t{7}), _x_th_169);
  [[maybe_unused]] const auto _x_th_171 = al_cons(sexp(al_sym("lbl"), ".Lr5a_swnog"), _x_th_170);
  [[maybe_unused]] const auto _x_th_172 = al_cons(sexp(al_sym("orr-r-lsl"), int64_t{14}, int64_t{14}, int64_t{13}, int64_t{8}), _x_th_171);
  [[maybe_unused]] const auto _x_th_173 = al_cons(sexp(al_sym("orr-r-lsl"), int64_t{14}, int64_t{14}, int64_t{12}, int64_t{16}), _x_th_172);
  [[maybe_unused]] const auto _x_th_174 = al_cons(sexp(al_sym("orr-r-lsl"), int64_t{14}, int64_t{14}, int64_t{15}, int64_t{24}), _x_th_173);
  [[maybe_unused]] const auto _x_th_175 = al_cons(sexp(al_sym("str-w"), int64_t{14}, int64_t{1}, int64_t{0}), _x_th_174);
  [[maybe_unused]] const auto _x_th_176 = al_cons(sexp(al_sym("add-i"), int64_t{2}, int64_t{2}, int64_t{4}), _x_th_175);
  [[maybe_unused]] const auto _x_th_177 = al_cons(sexp(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{4}), _x_th_176);
  [[maybe_unused]] const auto _x_th_178 = al_cons(sexp(al_sym("sub-i"), int64_t{9}, int64_t{9}, int64_t{1}), _x_th_177);
  return al_cons(sexp(al_sym("b"), ".Lr5a_swlp"), _x_th_178);
}

/// Emit one unrolled branchless 1-lit/2-lit 11-bit lookup step for AArch64 flt 13 (x9=bb, x10=bc, x3=lt, x7=out).
/// Uses x11=entry, x12/x13 scratch, x17=0x01000000, x16=0x02000000 (hoisted once per call!).
// local
[[nodiscard]] AlVal xa_r5a_inf_lit_step(auto mlbl, auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("ubfm"), int64_t{11}, int64_t{9}, int64_t{0}, int64_t{10}), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("ldr-rw"), int64_t{11}, int64_t{3}, int64_t{11}, int64_t{1}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("sub-r"), int64_t{12}, int64_t{11}, int64_t{17}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("cmp-r"), int64_t{12}, int64_t{16}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("bcond"), "hs", mlbl), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("ubfm"), int64_t{12}, int64_t{11}, int64_t{0}, int64_t{3}), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("lsrv"), int64_t{9}, int64_t{9}, int64_t{12}), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("sub-r"), int64_t{10}, int64_t{10}, int64_t{12}), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("ubfm"), int64_t{12}, int64_t{11}, int64_t{8}, int64_t{23}), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("str-h"), int64_t{12}, int64_t{7}, int64_t{0}), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("ubfm"), int64_t{12}, int64_t{11}, int64_t{24}, int64_t{31}), _x_th_11);
  return al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{12}), _x_th_12);
}

/// Emit AArch64 `flt 13` (R5 DEFLATE fast inflate): zero stack frame (uses x0..x17 + v0), branchless 64b refill,
/// 3x unrolled 1/2-lit 11-bit lt, 2-level sec, 10-bit dt, 16B NEON match copy + dup.16b/8h/4s dist=1/2/3/4 RLE!
/// Entry: x1=dp, x2=rp(s_base), x3=pp(lt 16384B), x4=ocap. State at [x1+x4]: bp, olen, lb, ol.
// local
[[nodiscard]] AlVal xa_r5a_inflate_onto(auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("lbl"), ".Lr5a_inf"), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("add-r"), int64_t{4}, int64_t{1}, int64_t{4}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("ldr-x"), int64_t{11}, int64_t{4}, int64_t{0}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("ldr-x"), int64_t{7}, int64_t{4}, int64_t{8}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("ldr-x"), int64_t{6}, int64_t{4}, int64_t{16}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("ldr-x"), int64_t{8}, int64_t{4}, int64_t{24}), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{1}, int64_t{7}), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("add-r"), int64_t{8}, int64_t{1}, int64_t{8}), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("ubfm"), int64_t{6}, int64_t{6}, int64_t{3}, int64_t{63}), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("add-r"), int64_t{6}, int64_t{2}, int64_t{6}), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("ubfm"), int64_t{5}, int64_t{11}, int64_t{3}, int64_t{63}), _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("add-r"), int64_t{5}, int64_t{2}, int64_t{5}), _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("movz"), int64_t{9}, int64_t{0}, int64_t{0}), _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = al_cons(sexp(al_sym("movz"), int64_t{10}, int64_t{0}, int64_t{0}), _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("ubfm"), int64_t{12}, int64_t{11}, int64_t{0}, int64_t{2}), _x_th_15);
  [[maybe_unused]] const auto _x_th_17 = al_cons(sexp(al_sym("cbz"), int64_t{12}, ".Lr5a_inf_go"), _x_th_16);
  [[maybe_unused]] const auto _x_th_18 = al_cons(sexp(al_sym("ldr-b"), int64_t{9}, int64_t{5}, int64_t{0}), _x_th_17);
  [[maybe_unused]] const auto _x_th_19 = al_cons(sexp(al_sym("lsrv"), int64_t{9}, int64_t{9}, int64_t{12}), _x_th_18);
  [[maybe_unused]] const auto _x_th_20 = al_cons(sexp(al_sym("movz"), int64_t{10}, int64_t{8}, int64_t{0}), _x_th_19);
  [[maybe_unused]] const auto _x_th_21 = al_cons(sexp(al_sym("sub-r"), int64_t{10}, int64_t{10}, int64_t{12}), _x_th_20);
  [[maybe_unused]] const auto _x_th_22 = al_cons(sexp(al_sym("add-i"), int64_t{5}, int64_t{5}, int64_t{1}), _x_th_21);
  [[maybe_unused]] const auto _x_th_23 = al_cons(sexp(al_sym("lbl"), ".Lr5a_inf_go"), _x_th_22);
  [[maybe_unused]] const auto _x_th_24 = al_cons(sexp(al_sym("movz"), int64_t{17}, int64_t{256}, int64_t{1}), _x_th_23);
  [[maybe_unused]] const auto _x_th_25 = al_cons(sexp(al_sym("movz"), int64_t{16}, int64_t{512}, int64_t{1}), _x_th_24);
  [[maybe_unused]] const auto _x_th_26 = al_cons(sexp(al_sym("lbl"), ".Lr5a_inf_lp"), _x_th_25);
  [[maybe_unused]] const auto _x_th_27 = al_cons(sexp(al_sym("cmp-r"), int64_t{5}, int64_t{6}), _x_th_26);
  [[maybe_unused]] const auto _x_th_28 = al_cons(sexp(al_sym("bcond"), "hi", ".Lr5a_inf_dn"), _x_th_27);
  [[maybe_unused]] const auto _x_th_29 = al_cons(sexp(al_sym("cmp-r"), int64_t{7}, int64_t{8}), _x_th_28);
  [[maybe_unused]] const auto _x_th_30 = al_cons(sexp(al_sym("bcond"), "hi", ".Lr5a_inf_dn"), _x_th_29);
  [[maybe_unused]] const auto _x_th_31 = al_cons(sexp(al_sym("ldr-x"), int64_t{12}, int64_t{5}, int64_t{0}), _x_th_30);
  [[maybe_unused]] const auto _x_th_32 = al_cons(sexp(al_sym("lslv"), int64_t{12}, int64_t{12}, int64_t{10}), _x_th_31);
  [[maybe_unused]] const auto _x_th_33 = al_cons(sexp(al_sym("orr-r"), int64_t{9}, int64_t{9}, int64_t{12}), _x_th_32);
  [[maybe_unused]] const auto _x_th_34 = al_cons(sexp(al_sym("movz"), int64_t{12}, int64_t{63}, int64_t{0}), _x_th_33);
  [[maybe_unused]] const auto _x_th_35 = al_cons(sexp(al_sym("sub-r"), int64_t{12}, int64_t{12}, int64_t{10}), _x_th_34);
  [[maybe_unused]] const auto _x_th_36 = al_cons(sexp(al_sym("ubfm"), int64_t{12}, int64_t{12}, int64_t{3}, int64_t{63}), _x_th_35);
  [[maybe_unused]] const auto _x_th_37 = al_cons(sexp(al_sym("add-r"), int64_t{5}, int64_t{5}, int64_t{12}), _x_th_36);
  [[maybe_unused]] const auto _x_th_38 = al_cons(sexp(al_sym("movz"), int64_t{12}, int64_t{56}, int64_t{0}), _x_th_37);
  [[maybe_unused]] const auto _x_th_39 = al_cons(sexp(al_sym("orr-r"), int64_t{10}, int64_t{10}, int64_t{12}), _x_th_38);
  [[maybe_unused]] const auto _x_th_40 = xa_r5a_inf_lit_step(".Lr5a_inf_m0", _x_th_39);
  [[maybe_unused]] const auto _x_th_41 = xa_r5a_inf_lit_step(".Lr5a_inf_m", _x_th_40);
  [[maybe_unused]] const auto _x_th_42 = xa_r5a_inf_lit_step(".Lr5a_inf_m", _x_th_41);
  [[maybe_unused]] const auto _x_th_43 = al_cons(sexp(al_sym("b"), ".Lr5a_inf_lp"), _x_th_42);
  [[maybe_unused]] const auto _x_th_44 = al_cons(sexp(al_sym("lbl"), ".Lr5a_inf_m"), _x_th_43);
  [[maybe_unused]] const auto _x_th_45 = al_cons(sexp(al_sym("movz"), int64_t{12}, int64_t{2048}, int64_t{1}), _x_th_44);
  [[maybe_unused]] const auto _x_th_46 = al_cons(sexp(al_sym("cmp-r"), int64_t{11}, int64_t{12}), _x_th_45);
  [[maybe_unused]] const auto _x_th_47 = al_cons(sexp(al_sym("bcond"), "lo", ".Lr5a_inf_dn"), _x_th_46);
  [[maybe_unused]] const auto _x_th_48 = al_cons(sexp(al_sym("cmp-i"), int64_t{10}, int64_t{44}), _x_th_47);
  [[maybe_unused]] const auto _x_th_49 = al_cons(sexp(al_sym("bcond"), "hs", ".Lr5a_inf_mr"), _x_th_48);
  [[maybe_unused]] const auto _x_th_50 = al_cons(sexp(al_sym("cmp-r"), int64_t{5}, int64_t{6}), _x_th_49);
  [[maybe_unused]] const auto _x_th_51 = al_cons(sexp(al_sym("bcond"), "hi", ".Lr5a_inf_dn"), _x_th_50);
  [[maybe_unused]] const auto _x_th_52 = al_cons(sexp(al_sym("ldr-x"), int64_t{12}, int64_t{5}, int64_t{0}), _x_th_51);
  [[maybe_unused]] const auto _x_th_53 = al_cons(sexp(al_sym("lslv"), int64_t{12}, int64_t{12}, int64_t{10}), _x_th_52);
  [[maybe_unused]] const auto _x_th_54 = al_cons(sexp(al_sym("orr-r"), int64_t{9}, int64_t{9}, int64_t{12}), _x_th_53);
  [[maybe_unused]] const auto _x_th_55 = al_cons(sexp(al_sym("movz"), int64_t{12}, int64_t{63}, int64_t{0}), _x_th_54);
  [[maybe_unused]] const auto _x_th_56 = al_cons(sexp(al_sym("sub-r"), int64_t{12}, int64_t{12}, int64_t{10}), _x_th_55);
  [[maybe_unused]] const auto _x_th_57 = al_cons(sexp(al_sym("ubfm"), int64_t{12}, int64_t{12}, int64_t{3}, int64_t{63}), _x_th_56);
  [[maybe_unused]] const auto _x_th_58 = al_cons(sexp(al_sym("add-r"), int64_t{5}, int64_t{5}, int64_t{12}), _x_th_57);
  [[maybe_unused]] const auto _x_th_59 = al_cons(sexp(al_sym("movz"), int64_t{12}, int64_t{56}, int64_t{0}), _x_th_58);
  [[maybe_unused]] const auto _x_th_60 = al_cons(sexp(al_sym("orr-r"), int64_t{10}, int64_t{10}, int64_t{12}), _x_th_59);
  [[maybe_unused]] const auto _x_th_61 = al_cons(sexp(al_sym("b"), ".Lr5a_inf_mr"), _x_th_60);
  [[maybe_unused]] const auto _x_th_62 = al_cons(sexp(al_sym("lbl"), ".Lr5a_inf_m0"), _x_th_61);
  [[maybe_unused]] const auto _x_th_63 = al_cons(sexp(al_sym("movz"), int64_t{12}, int64_t{2048}, int64_t{1}), _x_th_62);
  [[maybe_unused]] const auto _x_th_64 = al_cons(sexp(al_sym("cmp-r"), int64_t{11}, int64_t{12}), _x_th_63);
  [[maybe_unused]] const auto _x_th_65 = al_cons(sexp(al_sym("bcond"), "lo", ".Lr5a_inf_dn"), _x_th_64);
  [[maybe_unused]] const auto _x_th_66 = al_cons(sexp(al_sym("lbl"), ".Lr5a_inf_mr"), _x_th_65);
  [[maybe_unused]] const auto _x_th_67 = al_cons(sexp(al_sym("movz"), int64_t{12}, int64_t{8192}, int64_t{1}), _x_th_66);
  [[maybe_unused]] const auto _x_th_68 = al_cons(sexp(al_sym("cmp-r"), int64_t{11}, int64_t{12}), _x_th_67);
  [[maybe_unused]] const auto _x_th_69 = al_cons(sexp(al_sym("bcond"), "lo", ".Lr5a_inf_mgo"), _x_th_68);
  [[maybe_unused]] const auto _x_th_70 = al_cons(sexp(al_sym("ubfm"), int64_t{12}, int64_t{11}, int64_t{0}, int64_t{3}), _x_th_69);
  [[maybe_unused]] const auto _x_th_71 = al_cons(sexp(al_sym("cmp-i"), int64_t{12}, int64_t{1}), _x_th_70);
  [[maybe_unused]] const auto _x_th_72 = al_cons(sexp(al_sym("bcond"), "lo", ".Lr5a_inf_dn"), _x_th_71);
  [[maybe_unused]] const auto _x_th_73 = al_cons(sexp(al_sym("cmp-i"), int64_t{12}, int64_t{4}), _x_th_72);
  [[maybe_unused]] const auto _x_th_74 = al_cons(sexp(al_sym("bcond"), "hi", ".Lr5a_inf_dn"), _x_th_73);
  [[maybe_unused]] const auto _x_th_75 = al_cons(sexp(al_sym("ubfm"), int64_t{13}, int64_t{11}, int64_t{4}, int64_t{15}), _x_th_74);
  [[maybe_unused]] const auto _x_th_76 = al_cons(sexp(al_sym("movz"), int64_t{14}, int64_t{1}, int64_t{0}), _x_th_75);
  [[maybe_unused]] const auto _x_th_77 = al_cons(sexp(al_sym("lslv"), int64_t{14}, int64_t{14}, int64_t{12}), _x_th_76);
  [[maybe_unused]] const auto _x_th_78 = al_cons(sexp(al_sym("sub-i"), int64_t{14}, int64_t{14}, int64_t{1}), _x_th_77);
  [[maybe_unused]] const auto _x_th_79 = al_cons(sexp(al_sym("ubfm"), int64_t{15}, int64_t{9}, int64_t{11}, int64_t{63}), _x_th_78);
  [[maybe_unused]] const auto _x_th_80 = al_cons(sexp(al_sym("and-r"), int64_t{15}, int64_t{15}, int64_t{14}), _x_th_79);
  [[maybe_unused]] const auto _x_th_81 = al_cons(sexp(al_sym("add-r"), int64_t{13}, int64_t{13}, int64_t{15}), _x_th_80);
  [[maybe_unused]] const auto _x_th_82 = al_cons(sexp(al_sym("cmp-i"), int64_t{13}, int64_t{3072}), _x_th_81);
  [[maybe_unused]] const auto _x_th_83 = al_cons(sexp(al_sym("bcond"), "hs", ".Lr5a_inf_dn"), _x_th_82);
  [[maybe_unused]] const auto _x_th_84 = al_cons(sexp(al_sym("ldr-rw"), int64_t{11}, int64_t{3}, int64_t{13}, int64_t{1}), _x_th_83);
  [[maybe_unused]] const auto _x_th_85 = al_cons(sexp(al_sym("movz"), int64_t{12}, int64_t{2048}, int64_t{1}), _x_th_84);
  [[maybe_unused]] const auto _x_th_86 = al_cons(sexp(al_sym("cmp-r"), int64_t{11}, int64_t{12}), _x_th_85);
  [[maybe_unused]] const auto _x_th_87 = al_cons(sexp(al_sym("bcond"), "hs", ".Lr5a_inf_mgo"), _x_th_86);
  [[maybe_unused]] const auto _x_th_88 = al_cons(sexp(al_sym("sub-r"), int64_t{12}, int64_t{11}, int64_t{17}), _x_th_87);
  [[maybe_unused]] const auto _x_th_89 = al_cons(sexp(al_sym("cmp-r"), int64_t{12}, int64_t{17}), _x_th_88);
  [[maybe_unused]] const auto _x_th_90 = al_cons(sexp(al_sym("bcond"), "hs", ".Lr5a_inf_dn"), _x_th_89);
  [[maybe_unused]] const auto _x_th_91 = al_cons(sexp(al_sym("ubfm"), int64_t{12}, int64_t{11}, int64_t{0}, int64_t{3}), _x_th_90);
  [[maybe_unused]] const auto _x_th_92 = al_cons(sexp(al_sym("cmp-i"), int64_t{12}, int64_t{12}), _x_th_91);
  [[maybe_unused]] const auto _x_th_93 = al_cons(sexp(al_sym("bcond"), "lo", ".Lr5a_inf_dn"), _x_th_92);
  [[maybe_unused]] const auto _x_th_94 = al_cons(sexp(al_sym("ubfm"), int64_t{13}, int64_t{11}, int64_t{8}, int64_t{15}), _x_th_93);
  [[maybe_unused]] const auto _x_th_95 = al_cons(sexp(al_sym("str-b"), int64_t{13}, int64_t{7}, int64_t{0}), _x_th_94);
  [[maybe_unused]] const auto _x_th_96 = al_cons(sexp(al_sym("add-i"), int64_t{7}, int64_t{7}, int64_t{1}), _x_th_95);
  [[maybe_unused]] const auto _x_th_97 = al_cons(sexp(al_sym("lsrv"), int64_t{9}, int64_t{9}, int64_t{12}), _x_th_96);
  [[maybe_unused]] const auto _x_th_98 = al_cons(sexp(al_sym("sub-r"), int64_t{10}, int64_t{10}, int64_t{12}), _x_th_97);
  [[maybe_unused]] const auto _x_th_99 = al_cons(sexp(al_sym("b"), ".Lr5a_inf_lp"), _x_th_98);
  [[maybe_unused]] const auto _x_th_100 = al_cons(sexp(al_sym("lbl"), ".Lr5a_inf_mgo"), _x_th_99);
  [[maybe_unused]] const auto _x_th_101 = al_cons(sexp(al_sym("movz"), int64_t{12}, int64_t{4096}, int64_t{1}), _x_th_100);
  [[maybe_unused]] const auto _x_th_102 = al_cons(sexp(al_sym("cmp-r"), int64_t{11}, int64_t{12}), _x_th_101);
  [[maybe_unused]] const auto _x_th_103 = al_cons(sexp(al_sym("bcond"), "hs", ".Lr5a_inf_dn"), _x_th_102);
  [[maybe_unused]] const auto _x_th_104 = al_cons(sexp(al_sym("ubfm"), int64_t{12}, int64_t{11}, int64_t{0}, int64_t{3}), _x_th_103);
  [[maybe_unused]] const auto _x_th_105 = al_cons(sexp(al_sym("cbz"), int64_t{12}, ".Lr5a_inf_dn"), _x_th_104);
  [[maybe_unused]] const auto _x_th_106 = al_cons(sexp(al_sym("ubfm"), int64_t{13}, int64_t{11}, int64_t{22}, int64_t{24}), _x_th_105);
  [[maybe_unused]] const auto _x_th_107 = al_cons(sexp(al_sym("lsrv"), int64_t{14}, int64_t{9}, int64_t{12}), _x_th_106);
  [[maybe_unused]] const auto _x_th_108 = al_cons(sexp(al_sym("add-r"), int64_t{15}, int64_t{12}, int64_t{13}), _x_th_107);
  [[maybe_unused]] const auto _x_th_109 = al_cons(sexp(al_sym("movz"), int64_t{0}, int64_t{1}, int64_t{0}), _x_th_108);
  [[maybe_unused]] const auto _x_th_110 = al_cons(sexp(al_sym("lslv"), int64_t{0}, int64_t{0}, int64_t{13}), _x_th_109);
  [[maybe_unused]] const auto _x_th_111 = al_cons(sexp(al_sym("sub-i"), int64_t{0}, int64_t{0}, int64_t{1}), _x_th_110);
  [[maybe_unused]] const auto _x_th_112 = al_cons(sexp(al_sym("and-r"), int64_t{14}, int64_t{14}, int64_t{0}), _x_th_111);
  [[maybe_unused]] const auto _x_th_113 = al_cons(sexp(al_sym("ubfm"), int64_t{11}, int64_t{11}, int64_t{13}, int64_t{21}), _x_th_112);
  [[maybe_unused]] const auto _x_th_114 = al_cons(sexp(al_sym("add-r"), int64_t{11}, int64_t{11}, int64_t{14}), _x_th_113);
  [[maybe_unused]] const auto _x_th_115 = al_cons(sexp(al_sym("sub-i"), int64_t{12}, int64_t{11}, int64_t{1}), _x_th_114);
  [[maybe_unused]] const auto _x_th_116 = al_cons(sexp(al_sym("cmp-i"), int64_t{12}, int64_t{257}), _x_th_115);
  [[maybe_unused]] const auto _x_th_117 = al_cons(sexp(al_sym("bcond"), "hi", ".Lr5a_inf_dn"), _x_th_116);
  [[maybe_unused]] const auto _x_th_118 = al_cons(sexp(al_sym("lsrv"), int64_t{14}, int64_t{9}, int64_t{15}), _x_th_117);
  [[maybe_unused]] const auto _x_th_119 = al_cons(sexp(al_sym("ubfm"), int64_t{12}, int64_t{14}, int64_t{0}, int64_t{9}), _x_th_118);
  [[maybe_unused]] const auto _x_th_120 = al_cons(sexp(al_sym("add-i12"), int64_t{13}, int64_t{3}, int64_t{3}), _x_th_119);
  [[maybe_unused]] const auto _x_th_121 = al_cons(sexp(al_sym("ldr-rw"), int64_t{12}, int64_t{13}, int64_t{12}, int64_t{1}), _x_th_120);
  [[maybe_unused]] const auto _x_th_122 = al_cons(sexp(al_sym("sub-i"), int64_t{13}, int64_t{12}, int64_t{1}), _x_th_121);
  [[maybe_unused]] const auto _x_th_123 = al_cons(sexp(al_sym("movz"), int64_t{0}, int64_t{4096}, int64_t{1}), _x_th_122);
  [[maybe_unused]] const auto _x_th_124 = al_cons(sexp(al_sym("sub-i"), int64_t{0}, int64_t{0}, int64_t{1}), _x_th_123);
  [[maybe_unused]] const auto _x_th_125 = al_cons(sexp(al_sym("cmp-r"), int64_t{13}, int64_t{0}), _x_th_124);
  [[maybe_unused]] const auto _x_th_126 = al_cons(sexp(al_sym("bcond"), "hs", ".Lr5a_inf_dn"), _x_th_125);
  [[maybe_unused]] const auto _x_th_127 = al_cons(sexp(al_sym("ubfm"), int64_t{13}, int64_t{12}, int64_t{0}, int64_t{3}), _x_th_126);
  [[maybe_unused]] const auto _x_th_128 = al_cons(sexp(al_sym("cbz"), int64_t{13}, ".Lr5a_inf_dn"), _x_th_127);
  [[maybe_unused]] const auto _x_th_129 = al_cons(sexp(al_sym("lsrv"), int64_t{14}, int64_t{14}, int64_t{13}), _x_th_128);
  [[maybe_unused]] const auto _x_th_130 = al_cons(sexp(al_sym("ubfm"), int64_t{0}, int64_t{12}, int64_t{24}, int64_t{27}), _x_th_129);
  [[maybe_unused]] const auto _x_th_131 = al_cons(sexp(al_sym("add-r"), int64_t{15}, int64_t{15}, int64_t{13}), _x_th_130);
  [[maybe_unused]] const auto _x_th_132 = al_cons(sexp(al_sym("add-r"), int64_t{15}, int64_t{15}, int64_t{0}), _x_th_131);
  [[maybe_unused]] const auto _x_th_133 = al_cons(sexp(al_sym("cmp-r"), int64_t{15}, int64_t{10}), _x_th_132);
  [[maybe_unused]] const auto _x_th_134 = al_cons(sexp(al_sym("bcond"), "hi", ".Lr5a_inf_dn"), _x_th_133);
  [[maybe_unused]] const auto _x_th_135 = al_cons(sexp(al_sym("movz"), int64_t{13}, int64_t{1}, int64_t{0}), _x_th_134);
  [[maybe_unused]] const auto _x_th_136 = al_cons(sexp(al_sym("lslv"), int64_t{13}, int64_t{13}, int64_t{0}), _x_th_135);
  [[maybe_unused]] const auto _x_th_137 = al_cons(sexp(al_sym("sub-i"), int64_t{13}, int64_t{13}, int64_t{1}), _x_th_136);
  [[maybe_unused]] const auto _x_th_138 = al_cons(sexp(al_sym("and-r"), int64_t{14}, int64_t{14}, int64_t{13}), _x_th_137);
  [[maybe_unused]] const auto _x_th_139 = al_cons(sexp(al_sym("ubfm"), int64_t{12}, int64_t{12}, int64_t{9}, int64_t{23}), _x_th_138);
  [[maybe_unused]] const auto _x_th_140 = al_cons(sexp(al_sym("add-r"), int64_t{12}, int64_t{12}, int64_t{14}), _x_th_139);
  [[maybe_unused]] const auto _x_th_141 = al_cons(sexp(al_sym("cbz"), int64_t{12}, ".Lr5a_inf_dn"), _x_th_140);
  [[maybe_unused]] const auto _x_th_142 = al_cons(sexp(al_sym("sub-r"), int64_t{13}, int64_t{7}, int64_t{1}), _x_th_141);
  [[maybe_unused]] const auto _x_th_143 = al_cons(sexp(al_sym("cmp-r"), int64_t{12}, int64_t{13}), _x_th_142);
  [[maybe_unused]] const auto _x_th_144 = al_cons(sexp(al_sym("bcond"), "hi", ".Lr5a_inf_dn"), _x_th_143);
  [[maybe_unused]] const auto _x_th_145 = al_cons(sexp(al_sym("lsrv"), int64_t{9}, int64_t{9}, int64_t{15}), _x_th_144);
  [[maybe_unused]] const auto _x_th_146 = al_cons(sexp(al_sym("sub-r"), int64_t{10}, int64_t{10}, int64_t{15}), _x_th_145);
  [[maybe_unused]] const auto _x_th_147 = al_cons(sexp(al_sym("mov-rr"), int64_t{14}, int64_t{7}), _x_th_146);
  [[maybe_unused]] const auto _x_th_148 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{11}), _x_th_147);
  [[maybe_unused]] const auto _x_th_149 = al_cons(sexp(al_sym("sub-r"), int64_t{13}, int64_t{14}, int64_t{12}), _x_th_148);
  [[maybe_unused]] const auto _x_th_150 = al_cons(sexp(al_sym("cmp-i"), int64_t{12}, int64_t{16}), _x_th_149);
  [[maybe_unused]] const auto _x_th_151 = al_cons(sexp(al_sym("bcond"), "lo", ".Lr5a_inf_csm"), _x_th_150);
  [[maybe_unused]] const auto _x_th_152 = al_cons(xa_r5a_r2(int64_t{1019282432}, int64_t{0}, int64_t{13}), _x_th_151);
  [[maybe_unused]] const auto _x_th_153 = al_cons(xa_r5a_r2(int64_t{1015088128}, int64_t{0}, int64_t{14}), _x_th_152);
  [[maybe_unused]] const auto _x_th_154 = al_cons(sexp(al_sym("cmp-i"), int64_t{11}, int64_t{16}), _x_th_153);
  [[maybe_unused]] const auto _x_th_155 = al_cons(sexp(al_sym("bcond"), "le", ".Lr5a_inf_lp"), _x_th_154);
  [[maybe_unused]] const auto _x_th_156 = al_cons(sexp(al_sym("lbl"), ".Lr5a_inf_c16"), _x_th_155);
  [[maybe_unused]] const auto _x_th_157 = al_cons(sexp(al_sym("sub-i"), int64_t{11}, int64_t{11}, int64_t{16}), _x_th_156);
  [[maybe_unused]] const auto _x_th_158 = al_cons(xa_r5a_r2(int64_t{1019282432}, int64_t{0}, int64_t{13}), _x_th_157);
  [[maybe_unused]] const auto _x_th_159 = al_cons(xa_r5a_r2(int64_t{1015088128}, int64_t{0}, int64_t{14}), _x_th_158);
  [[maybe_unused]] const auto _x_th_160 = al_cons(sexp(al_sym("cmp-i"), int64_t{11}, int64_t{16}), _x_th_159);
  [[maybe_unused]] const auto _x_th_161 = al_cons(sexp(al_sym("bcond"), "gt", ".Lr5a_inf_c16"), _x_th_160);
  [[maybe_unused]] const auto _x_th_162 = al_cons(sexp(al_sym("b"), ".Lr5a_inf_lp"), _x_th_161);
  [[maybe_unused]] const auto _x_th_163 = al_cons(sexp(al_sym("lbl"), ".Lr5a_inf_csm"), _x_th_162);
  [[maybe_unused]] const auto _x_th_164 = al_cons(sexp(al_sym("cmp-i"), int64_t{12}, int64_t{1}), _x_th_163);
  [[maybe_unused]] const auto _x_th_165 = al_cons(sexp(al_sym("bcond"), "ne", ".Lr5a_inf_d2"), _x_th_164);
  [[maybe_unused]] const auto _x_th_166 = al_cons(sexp(al_sym("ldr-b"), int64_t{15}, int64_t{13}, int64_t{0}), _x_th_165);
  [[maybe_unused]] const auto _x_th_167 = al_cons(xa_r5a_r2(int64_t{1308691456}, int64_t{0}, int64_t{15}), _x_th_166);
  [[maybe_unused]] const auto _x_th_168 = al_cons(sexp(al_sym("b"), ".Lr5a_inf_rle"), _x_th_167);
  [[maybe_unused]] const auto _x_th_169 = al_cons(sexp(al_sym("lbl"), ".Lr5a_inf_d2"), _x_th_168);
  [[maybe_unused]] const auto _x_th_170 = al_cons(sexp(al_sym("cmp-i"), int64_t{12}, int64_t{2}), _x_th_169);
  [[maybe_unused]] const auto _x_th_171 = al_cons(sexp(al_sym("bcond"), "ne", ".Lr5a_inf_d4"), _x_th_170);
  [[maybe_unused]] const auto _x_th_172 = al_cons(sexp(al_sym("ldr-h"), int64_t{15}, int64_t{13}, int64_t{0}), _x_th_171);
  [[maybe_unused]] const auto _x_th_173 = al_cons(xa_r5a_r2(int64_t{1308756992}, int64_t{0}, int64_t{15}), _x_th_172);
  [[maybe_unused]] const auto _x_th_174 = al_cons(sexp(al_sym("b"), ".Lr5a_inf_rle"), _x_th_173);
  [[maybe_unused]] const auto _x_th_175 = al_cons(sexp(al_sym("lbl"), ".Lr5a_inf_d4"), _x_th_174);
  [[maybe_unused]] const auto _x_th_176 = al_cons(sexp(al_sym("cmp-i"), int64_t{12}, int64_t{4}), _x_th_175);
  [[maybe_unused]] const auto _x_th_177 = al_cons(sexp(al_sym("bcond"), "ne", ".Lr5a_inf_d3"), _x_th_176);
  [[maybe_unused]] const auto _x_th_178 = al_cons(sexp(al_sym("ldr-w"), int64_t{15}, int64_t{13}, int64_t{0}), _x_th_177);
  [[maybe_unused]] const auto _x_th_179 = al_cons(xa_r5a_r2(int64_t{1308888064}, int64_t{0}, int64_t{15}), _x_th_178);
  [[maybe_unused]] const auto _x_th_180 = al_cons(sexp(al_sym("lbl"), ".Lr5a_inf_rle"), _x_th_179);
  [[maybe_unused]] const auto _x_th_181 = al_cons(xa_r5a_r2(int64_t{1015088128}, int64_t{0}, int64_t{14}), _x_th_180);
  [[maybe_unused]] const auto _x_th_182 = al_cons(sexp(al_sym("cmp-i"), int64_t{11}, int64_t{16}), _x_th_181);
  [[maybe_unused]] const auto _x_th_183 = al_cons(sexp(al_sym("bcond"), "le", ".Lr5a_inf_lp"), _x_th_182);
  [[maybe_unused]] const auto _x_th_184 = al_cons(sexp(al_sym("lbl"), ".Lr5a_inf_rlp"), _x_th_183);
  [[maybe_unused]] const auto _x_th_185 = al_cons(sexp(al_sym("sub-i"), int64_t{11}, int64_t{11}, int64_t{16}), _x_th_184);
  [[maybe_unused]] const auto _x_th_186 = al_cons(xa_r5a_r2(int64_t{1015088128}, int64_t{0}, int64_t{14}), _x_th_185);
  [[maybe_unused]] const auto _x_th_187 = al_cons(sexp(al_sym("cmp-i"), int64_t{11}, int64_t{16}), _x_th_186);
  [[maybe_unused]] const auto _x_th_188 = al_cons(sexp(al_sym("bcond"), "gt", ".Lr5a_inf_rlp"), _x_th_187);
  [[maybe_unused]] const auto _x_th_189 = al_cons(sexp(al_sym("b"), ".Lr5a_inf_lp"), _x_th_188);
  [[maybe_unused]] const auto _x_th_190 = al_cons(sexp(al_sym("lbl"), ".Lr5a_inf_d3"), _x_th_189);
  [[maybe_unused]] const auto _x_th_191 = al_cons(sexp(al_sym("cmp-i"), int64_t{12}, int64_t{3}), _x_th_190);
  [[maybe_unused]] const auto _x_th_192 = al_cons(sexp(al_sym("bcond"), "ne", ".Lr5a_inf_d8"), _x_th_191);
  [[maybe_unused]] const auto _x_th_193 = al_cons(sexp(al_sym("ldr-w"), int64_t{15}, int64_t{13}, int64_t{0}), _x_th_192);
  [[maybe_unused]] const auto _x_th_194 = al_cons(sexp(al_sym("ubfm"), int64_t{15}, int64_t{15}, int64_t{0}, int64_t{23}), _x_th_193);
  [[maybe_unused]] const auto _x_th_195 = al_cons(sexp(al_sym("orr-r-lsl"), int64_t{15}, int64_t{15}, int64_t{15}, int64_t{24}), _x_th_194);
  [[maybe_unused]] const auto _x_th_196 = al_cons(sexp(al_sym("lbl"), ".Lr5a_inf_r3"), _x_th_195);
  [[maybe_unused]] const auto _x_th_197 = al_cons(sexp(al_sym("str-x"), int64_t{15}, int64_t{14}, int64_t{0}), _x_th_196);
  [[maybe_unused]] const auto _x_th_198 = al_cons(sexp(al_sym("add-i"), int64_t{14}, int64_t{14}, int64_t{6}), _x_th_197);
  [[maybe_unused]] const auto _x_th_199 = al_cons(sexp(al_sym("sub-i"), int64_t{11}, int64_t{11}, int64_t{6}), _x_th_198);
  [[maybe_unused]] const auto _x_th_200 = al_cons(sexp(al_sym("cmp-i"), int64_t{11}, int64_t{0}), _x_th_199);
  [[maybe_unused]] const auto _x_th_201 = al_cons(sexp(al_sym("bcond"), "gt", ".Lr5a_inf_r3"), _x_th_200);
  [[maybe_unused]] const auto _x_th_202 = al_cons(sexp(al_sym("b"), ".Lr5a_inf_lp"), _x_th_201);
  [[maybe_unused]] const auto _x_th_203 = al_cons(sexp(al_sym("lbl"), ".Lr5a_inf_d8"), _x_th_202);
  [[maybe_unused]] const auto _x_th_204 = al_cons(sexp(al_sym("cmp-i"), int64_t{12}, int64_t{8}), _x_th_203);
  [[maybe_unused]] const auto _x_th_205 = al_cons(sexp(al_sym("bcond"), "lo", ".Lr5a_inf_d1"), _x_th_204);
  [[maybe_unused]] const auto _x_th_206 = al_cons(sexp(al_sym("lbl"), ".Lr5a_inf_c8"), _x_th_205);
  [[maybe_unused]] const auto _x_th_207 = al_cons(sexp(al_sym("ldr-x"), int64_t{15}, int64_t{13}, int64_t{0}), _x_th_206);
  [[maybe_unused]] const auto _x_th_208 = al_cons(sexp(al_sym("str-x"), int64_t{15}, int64_t{14}, int64_t{0}), _x_th_207);
  [[maybe_unused]] const auto _x_th_209 = al_cons(sexp(al_sym("add-i"), int64_t{13}, int64_t{13}, int64_t{8}), _x_th_208);
  [[maybe_unused]] const auto _x_th_210 = al_cons(sexp(al_sym("add-i"), int64_t{14}, int64_t{14}, int64_t{8}), _x_th_209);
  [[maybe_unused]] const auto _x_th_211 = al_cons(sexp(al_sym("sub-i"), int64_t{11}, int64_t{11}, int64_t{8}), _x_th_210);
  [[maybe_unused]] const auto _x_th_212 = al_cons(sexp(al_sym("cmp-i"), int64_t{11}, int64_t{0}), _x_th_211);
  [[maybe_unused]] const auto _x_th_213 = al_cons(sexp(al_sym("bcond"), "gt", ".Lr5a_inf_c8"), _x_th_212);
  [[maybe_unused]] const auto _x_th_214 = al_cons(sexp(al_sym("b"), ".Lr5a_inf_lp"), _x_th_213);
  [[maybe_unused]] const auto _x_th_215 = al_cons(sexp(al_sym("lbl"), ".Lr5a_inf_d1"), _x_th_214);
  [[maybe_unused]] const auto _x_th_216 = al_cons(sexp(al_sym("ldr-b"), int64_t{15}, int64_t{13}, int64_t{0}), _x_th_215);
  [[maybe_unused]] const auto _x_th_217 = al_cons(sexp(al_sym("str-b"), int64_t{15}, int64_t{14}, int64_t{0}), _x_th_216);
  [[maybe_unused]] const auto _x_th_218 = al_cons(sexp(al_sym("add-i"), int64_t{13}, int64_t{13}, int64_t{1}), _x_th_217);
  [[maybe_unused]] const auto _x_th_219 = al_cons(sexp(al_sym("add-i"), int64_t{14}, int64_t{14}, int64_t{1}), _x_th_218);
  [[maybe_unused]] const auto _x_th_220 = al_cons(sexp(al_sym("sub-i"), int64_t{11}, int64_t{11}, int64_t{1}), _x_th_219);
  [[maybe_unused]] const auto _x_th_221 = al_cons(sexp(al_sym("cmp-i"), int64_t{11}, int64_t{0}), _x_th_220);
  [[maybe_unused]] const auto _x_th_222 = al_cons(sexp(al_sym("bcond"), "gt", ".Lr5a_inf_d1"), _x_th_221);
  [[maybe_unused]] const auto _x_th_223 = al_cons(sexp(al_sym("b"), ".Lr5a_inf_lp"), _x_th_222);
  [[maybe_unused]] const auto _x_th_224 = al_cons(sexp(al_sym("lbl"), ".Lr5a_inf_dn"), _x_th_223);
  [[maybe_unused]] const auto _x_th_225 = al_cons(sexp(al_sym("sub-r"), int64_t{5}, int64_t{5}, int64_t{2}), _x_th_224);
  [[maybe_unused]] const auto _x_th_226 = al_cons(sexp(al_sym("ubfm"), int64_t{5}, int64_t{5}, int64_t{61}, int64_t{60}), _x_th_225);
  [[maybe_unused]] const auto _x_th_227 = al_cons(sexp(al_sym("sub-r"), int64_t{5}, int64_t{5}, int64_t{10}), _x_th_226);
  [[maybe_unused]] const auto _x_th_228 = al_cons(sexp(al_sym("str-x"), int64_t{5}, int64_t{4}, int64_t{0}), _x_th_227);
  [[maybe_unused]] const auto _x_th_229 = al_cons(sexp(al_sym("sub-r"), int64_t{7}, int64_t{7}, int64_t{1}), _x_th_228);
  [[maybe_unused]] const auto _x_th_230 = al_cons(sexp(al_sym("str-x"), int64_t{7}, int64_t{4}, int64_t{8}), _x_th_229);
  [[maybe_unused]] const auto _x_th_231 = al_cons(sexp(al_sym("movz"), int64_t{0}, int64_t{1}, int64_t{0}), _x_th_230);
  return al_cons(sexp(al_sym("b"), ".Lr5a_inf_r"), _x_th_231);
}

/// Broadcast 32-bit signed constant `c` into NEON `vd.4s` using x14 (`movz`/`movk` + `dup.4s`).
// local
[[nodiscard]] AlVal xa_r5a_dup_s4_full(auto vd, auto c, auto acc) {
  const auto u = (c & int64_t{4294967295LL});
  const auto lo = (u & int64_t{65535});
  const auto hi = al_shr(u, int64_t{16});
  const auto a0 = al_if((hi == int64_t{0}), [&]() { return al_cons(al_list(al_sym("movz"), int64_t{14}, lo, int64_t{0}), acc); }, [&]() { return al_cons(al_list(al_sym("movk"), int64_t{14}, hi, int64_t{1}), al_cons(al_list(al_sym("movz"), int64_t{14}, lo, int64_t{0}), acc)); });
  return al_cons(xa_r5a_r2(int64_t{1308888064}, vd, int64_t{14}), a0);
}

/// Fancy 4:2:0 chroma upsample (8+2 bytes at [r0] & [r1] -> 16 u16 pixels in v_lo.8h & v_hi.8h; optional -128 if sub128).
/// Clobbers v0, v1, v2, v3, v28, v29, v30, v31; uses hoisted v27 = 8 (8h), v26 = 128 (8h).
// local
[[nodiscard]] AlVal xa_r5a_fancy_ch(auto r0, auto r1, auto v_lo, auto v_hi, auto sub128, auto acc) {
  const auto a0 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("ldr-d"), int64_t{0}, r0, int64_t{0}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("ldr-d"), int64_t{1}, r1, int64_t{0}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(xa_r5a_r2(int64_t{789095424}, int64_t{0}, int64_t{0}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(xa_r5a_r2(int64_t{789095424}, int64_t{1}, int64_t{1}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("v-add"), al_sym("h8"), int64_t{28}, int64_t{0}, int64_t{0}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("v-add"), al_sym("h8"), int64_t{28}, int64_t{28}, int64_t{0}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("v-add"), al_sym("h8"), int64_t{28}, int64_t{28}, int64_t{1}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(al_sym("add-i"), int64_t{14}, r0, int64_t{1}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(al_sym("add-i"), int64_t{15}, r1, int64_t{1}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("ldr-d"), int64_t{0}, int64_t{14}, int64_t{0}), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("ldr-d"), int64_t{1}, int64_t{15}, int64_t{0}), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(xa_r5a_r2(int64_t{789095424}, int64_t{0}, int64_t{0}), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(xa_r5a_r2(int64_t{789095424}, int64_t{1}, int64_t{1}), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(sexp(al_sym("v-add"), al_sym("h8"), int64_t{29}, int64_t{0}, int64_t{0}), _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("v-add"), al_sym("h8"), int64_t{29}, int64_t{29}, int64_t{0}), _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = al_cons(sexp(al_sym("v-add"), al_sym("h8"), int64_t{29}, int64_t{29}, int64_t{1}), _x_th_16);
    [[maybe_unused]] const auto _x_th_18 = al_cons(al_list(al_sym("add-i"), int64_t{14}, r0, int64_t{2}), _x_th_17);
    [[maybe_unused]] const auto _x_th_19 = al_cons(al_list(al_sym("add-i"), int64_t{15}, r1, int64_t{2}), _x_th_18);
    [[maybe_unused]] const auto _x_th_20 = al_cons(sexp(al_sym("ldr-d"), int64_t{0}, int64_t{14}, int64_t{0}), _x_th_19);
    [[maybe_unused]] const auto _x_th_21 = al_cons(sexp(al_sym("ldr-d"), int64_t{1}, int64_t{15}, int64_t{0}), _x_th_20);
    [[maybe_unused]] const auto _x_th_22 = al_cons(xa_r5a_r2(int64_t{789095424}, int64_t{0}, int64_t{0}), _x_th_21);
    [[maybe_unused]] const auto _x_th_23 = al_cons(xa_r5a_r2(int64_t{789095424}, int64_t{1}, int64_t{1}), _x_th_22);
    [[maybe_unused]] const auto _x_th_24 = al_cons(sexp(al_sym("v-add"), al_sym("h8"), int64_t{30}, int64_t{0}, int64_t{0}), _x_th_23);
    [[maybe_unused]] const auto _x_th_25 = al_cons(sexp(al_sym("v-add"), al_sym("h8"), int64_t{30}, int64_t{30}, int64_t{0}), _x_th_24);
    [[maybe_unused]] const auto _x_th_26 = al_cons(sexp(al_sym("v-add"), al_sym("h8"), int64_t{30}, int64_t{30}, int64_t{1}), _x_th_25);
    [[maybe_unused]] const auto _x_th_27 = al_cons(sexp(al_sym("v-add"), al_sym("h8"), int64_t{31}, int64_t{29}, int64_t{29}), _x_th_26);
    [[maybe_unused]] const auto _x_th_28 = al_cons(sexp(al_sym("v-add"), al_sym("h8"), int64_t{31}, int64_t{31}, int64_t{29}), _x_th_27);
    [[maybe_unused]] const auto _x_th_29 = al_cons(sexp(al_sym("v-add"), al_sym("h8"), int64_t{31}, int64_t{31}, int64_t{27}), _x_th_28);
    [[maybe_unused]] const auto _x_th_30 = al_cons(sexp(al_sym("v-add"), al_sym("h8"), int64_t{28}, int64_t{31}, int64_t{28}), _x_th_29);
    [[maybe_unused]] const auto _x_th_31 = al_cons(xa_r5a_r2(int64_t{1864107008}, int64_t{28}, int64_t{28}), _x_th_30);
    return al_cons(sexp(al_sym("v-add"), al_sym("h8"), int64_t{30}, int64_t{31}, int64_t{30}), _x_th_31);
  }();
  const auto a1 = [&]() -> AlVal {
    if (al_truthy(sub128)) {
      [[maybe_unused]] const auto _x_th_1 = a0;
      [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("movz"), int64_t{14}, int64_t{1}, int64_t{0}), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(xa_r5a_r2(int64_t{1308756992}, int64_t{31}, int64_t{14}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("v-sub"), al_sym("h8"), int64_t{30}, int64_t{30}, int64_t{31}), _x_th_3);
      return al_cons(xa_r5a_r2(int64_t{1864107008}, int64_t{30}, int64_t{30}), _x_th_4);
    } else {
      return al_cons(xa_r5a_r2(int64_t{1864107008}, int64_t{30}, int64_t{30}), a0);
    }
  }();
  const auto a2 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a1;
    [[maybe_unused]] const auto _x_th_2 = al_cons(xa_r5a_r3(int64_t{1312831488}, v_lo, int64_t{28}, int64_t{30}), _x_th_1);
    return al_cons(xa_r5a_r3(int64_t{1312847872}, v_hi, int64_t{28}, int64_t{30}), _x_th_2);
  }();
  if (al_truthy(sub128)) {
    [[maybe_unused]] const auto _x_th_1 = a2;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("v-sub"), al_sym("h8"), v_lo, v_lo, int64_t{26}), _x_th_1);
    return al_cons(al_list(al_sym("v-sub"), al_sym("h8"), v_hi, v_hi, int64_t{26}), _x_th_2);
  } else {
    return a2;
  }
}

/// Convert 8 pixels (vy.8h, vcb.8h signed, vcr.8h signed) -> R/G/B in v28/v29/v30 (8h) using exact 32b JPEG BT.601!
/// Hoisted constants: v20=91881, v21=-22554, v22=-46802, v23=116130, v24=32768.
// local
[[nodiscard]] AlVal xa_r5a_jpeg_ycc8(auto vy, auto vcb, auto vcr, auto acc) {
  const auto half = [=](auto a, auto is_hi) -> AlVal {
    const auto wop = (al_truthy(is_hi) ? int64_t{1326490624} : int64_t{252748800});
    const auto uop = (al_truthy(is_hi) ? int64_t{1863361536} : int64_t{789619712});
    const auto nop = (al_truthy(is_hi) ? int64_t{1314998272} : int64_t{241256448});
    [[maybe_unused]] const auto _x_th_1 = a;
    [[maybe_unused]] const auto _x_th_2 = al_cons(xa_r5a_r2(uop, int64_t{2}, vy), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(xa_r5a_r2(wop, int64_t{3}, vcb), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(xa_r5a_r2(wop, int64_t{31}, vcr), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("v-mov"), int64_t{25}, int64_t{24}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(xa_r5a_r3(int64_t{1319146496}, int64_t{25}, int64_t{31}, int64_t{20}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(xa_r5a_r2(int64_t{1328546816}, int64_t{25}, int64_t{25}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("v-add"), al_sym("s4"), int64_t{25}, int64_t{25}, int64_t{2}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(xa_r5a_r2(nop, int64_t{28}, int64_t{25}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("v-mov"), int64_t{25}, int64_t{24}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(xa_r5a_r3(int64_t{1319146496}, int64_t{25}, int64_t{3}, int64_t{21}), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(xa_r5a_r3(int64_t{1319146496}, int64_t{25}, int64_t{31}, int64_t{22}), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(xa_r5a_r2(int64_t{1328546816}, int64_t{25}, int64_t{25}), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("v-add"), al_sym("s4"), int64_t{25}, int64_t{25}, int64_t{2}), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(xa_r5a_r2(nop, int64_t{29}, int64_t{25}), _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("v-mov"), int64_t{25}, int64_t{24}), _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = al_cons(xa_r5a_r3(int64_t{1319146496}, int64_t{25}, int64_t{3}, int64_t{23}), _x_th_16);
    [[maybe_unused]] const auto _x_th_18 = al_cons(xa_r5a_r2(int64_t{1328546816}, int64_t{25}, int64_t{25}), _x_th_17);
    [[maybe_unused]] const auto _x_th_19 = al_cons(sexp(al_sym("v-add"), al_sym("s4"), int64_t{25}, int64_t{25}, int64_t{2}), _x_th_18);
    return al_cons(xa_r5a_r2(nop, int64_t{30}, int64_t{25}), _x_th_19);
  };
  return half(half(acc, nullptr), true);
}

/// Convert 8 pixels (vy.8h, vu.8h, vv.8h unsigned) -> R/G/B in v28/v29/v30 (8h) using exact 32b VP8 ITU-R BT.601!
/// Hoisted constants: v20=19077, v21=26149, v22=6419, v23=13320, v24=33050, v25=-14234, v26=8708, v19=255(16b).
// local
[[nodiscard]] AlVal xa_r5a_vp8_yuv8(auto vy, auto vu, auto vv, auto acc) {
  const auto half = [=](auto a, auto is_hi) -> AlVal {
    const auto uop = (al_truthy(is_hi) ? int64_t{1863361536} : int64_t{789619712});
    const auto nop = (al_truthy(is_hi) ? int64_t{1314998272} : int64_t{241256448});
    [[maybe_unused]] const auto _x_th_1 = a;
    [[maybe_unused]] const auto _x_th_2 = al_cons(xa_r5a_r2(uop, int64_t{2}, vy), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(xa_r5a_r3(int64_t{1319148544}, int64_t{2}, int64_t{2}, int64_t{20}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(xa_r5a_r2(int64_t{1329071104}, int64_t{2}, int64_t{2}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(xa_r5a_r2(uop, int64_t{3}, vu), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(xa_r5a_r2(uop, int64_t{31}, vv), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(xa_r5a_r3(int64_t{1319148544}, int64_t{16}, int64_t{31}, int64_t{21}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(xa_r5a_r2(int64_t{1329071104}, int64_t{16}, int64_t{16}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("v-add"), al_sym("s4"), int64_t{16}, int64_t{16}, int64_t{2}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("v-add"), al_sym("s4"), int64_t{16}, int64_t{16}, int64_t{25}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(xa_r5a_r2(int64_t{1329202176}, int64_t{16}, int64_t{16}), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(xa_r5a_r2(nop, int64_t{28}, int64_t{16}), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(xa_r5a_r3(int64_t{1319148544}, int64_t{16}, int64_t{3}, int64_t{22}), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(xa_r5a_r2(int64_t{1329071104}, int64_t{16}, int64_t{16}), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(xa_r5a_r3(int64_t{1319148544}, int64_t{17}, int64_t{31}, int64_t{23}), _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = al_cons(xa_r5a_r2(int64_t{1329071104}, int64_t{17}, int64_t{17}), _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = al_cons(sexp(al_sym("v-sub"), al_sym("s4"), int64_t{16}, int64_t{2}, int64_t{16}), _x_th_16);
    [[maybe_unused]] const auto _x_th_18 = al_cons(sexp(al_sym("v-sub"), al_sym("s4"), int64_t{16}, int64_t{16}, int64_t{17}), _x_th_17);
    [[maybe_unused]] const auto _x_th_19 = al_cons(sexp(al_sym("v-add"), al_sym("s4"), int64_t{16}, int64_t{16}, int64_t{26}), _x_th_18);
    [[maybe_unused]] const auto _x_th_20 = al_cons(xa_r5a_r2(int64_t{1329202176}, int64_t{16}, int64_t{16}), _x_th_19);
    [[maybe_unused]] const auto _x_th_21 = al_cons(xa_r5a_r2(nop, int64_t{29}, int64_t{16}), _x_th_20);
    [[maybe_unused]] const auto _x_th_22 = al_cons(xa_r5a_r3(int64_t{1319148544}, int64_t{16}, int64_t{3}, int64_t{24}), _x_th_21);
    [[maybe_unused]] const auto _x_th_23 = al_cons(xa_r5a_r2(int64_t{1329071104}, int64_t{16}, int64_t{16}), _x_th_22);
    [[maybe_unused]] const auto _x_th_24 = al_cons(sexp(al_sym("v-add"), al_sym("s4"), int64_t{16}, int64_t{16}, int64_t{2}), _x_th_23);
    [[maybe_unused]] const auto _x_th_25 = al_cons(sexp(al_sym("v-add"), al_sym("s4"), int64_t{16}, int64_t{16}, int64_t{18}), _x_th_24);
    [[maybe_unused]] const auto _x_th_26 = al_cons(xa_r5a_r2(int64_t{1329202176}, int64_t{16}, int64_t{16}), _x_th_25);
    return al_cons(xa_r5a_r2(nop, int64_t{30}, int64_t{16}), _x_th_26);
  };
  return half(half(acc, nullptr), true);
}

/// Emit AArch64 NEON `flt 10` color kernels: bpp=11/12 (JPEG 4:2:0 RGB24 st3.16b) & bpp=14/15 (VP8 fancy RGBA32 st4.16b)!
/// bpp=12/14 accept a 32B pointer descriptor pp={u0p, u1p, v0p, v1p} for direct zero-copy planar I420 conversion!
/// Entry: x1=dp, x2=yp, x3=c0p/pp, x4=rb, x5=bpp, x15=fbm>>12. Uses only x0..x17, v0..v7, v16..v31!
// local
[[nodiscard]] AlVal xa_r5a_color_onto(auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("lbl"), ".Lr5a_color"), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("cmp-i"), int64_t{4}, int64_t{20}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("bcond"), "lo", ".Lr5a_col_z"), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("sub-i"), int64_t{6}, int64_t{4}, int64_t{4}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("ubfm"), int64_t{6}, int64_t{6}, int64_t{4}, int64_t{63}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("ubfm"), int64_t{6}, int64_t{6}, int64_t{60}, int64_t{59}), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("cbz"), int64_t{6}, ".Lr5a_col_z"), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("ubfm"), int64_t{7}, int64_t{15}, int64_t{0}, int64_t{3}), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("ubfm"), int64_t{8}, int64_t{15}, int64_t{4}, int64_t{27}), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("cmp-i"), int64_t{5}, int64_t{11}), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("bcond"), "eq", ".Lr5a_c420"), _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("cmp-i"), int64_t{5}, int64_t{12}), _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("bcond"), "eq", ".Lr5a_c4pl"), _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = al_cons(sexp(al_sym("cmp-i"), int64_t{5}, int64_t{15}), _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("bcond"), "eq", ".Lr5a_vp8f"), _x_th_15);
  [[maybe_unused]] const auto _x_th_17 = al_cons(sexp(al_sym("cmp-i"), int64_t{5}, int64_t{14}), _x_th_16);
  [[maybe_unused]] const auto _x_th_18 = al_cons(sexp(al_sym("bcond"), "eq", ".Lr5a_vfpl"), _x_th_17);
  [[maybe_unused]] const auto _x_th_19 = al_cons(sexp(al_sym("b"), ".Lr5a_col_z"), _x_th_18);
  [[maybe_unused]] const auto _x_th_20 = al_cons(sexp(al_sym("lbl"), ".Lr5a_c4pl"), _x_th_19);
  [[maybe_unused]] const auto _x_th_21 = al_cons(sexp(al_sym("ldr-x"), int64_t{9}, int64_t{3}, int64_t{8}), _x_th_20);
  [[maybe_unused]] const auto _x_th_22 = al_cons(sexp(al_sym("ldr-x"), int64_t{10}, int64_t{3}, int64_t{16}), _x_th_21);
  [[maybe_unused]] const auto _x_th_23 = al_cons(sexp(al_sym("ldr-x"), int64_t{11}, int64_t{3}, int64_t{24}), _x_th_22);
  [[maybe_unused]] const auto _x_th_24 = al_cons(sexp(al_sym("ldr-x"), int64_t{3}, int64_t{3}, int64_t{0}), _x_th_23);
  [[maybe_unused]] const auto _x_th_25 = al_cons(sexp(al_sym("b"), ".Lr5a_c4pgo"), _x_th_24);
  [[maybe_unused]] const auto _x_th_26 = al_cons(sexp(al_sym("lbl"), ".Lr5a_c420"), _x_th_25);
  [[maybe_unused]] const auto _x_th_27 = al_cons(sexp(al_sym("mov-rr"), int64_t{9}, int64_t{3}), _x_th_26);
  [[maybe_unused]] const auto _x_th_28 = al_cons(sexp(al_sym("cmp-i"), int64_t{7}, int64_t{1}), _x_th_27);
  [[maybe_unused]] const auto _x_th_29 = al_cons(sexp(al_sym("bcond"), "ne", ".Lr5a_c4m2"), _x_th_28);
  [[maybe_unused]] const auto _x_th_30 = al_cons(sexp(al_sym("add-r"), int64_t{9}, int64_t{3}, int64_t{8}), _x_th_29);
  [[maybe_unused]] const auto _x_th_31 = al_cons(sexp(al_sym("b"), ".Lr5a_c4go"), _x_th_30);
  [[maybe_unused]] const auto _x_th_32 = al_cons(sexp(al_sym("lbl"), ".Lr5a_c4m2"), _x_th_31);
  [[maybe_unused]] const auto _x_th_33 = al_cons(sexp(al_sym("cmp-i"), int64_t{7}, int64_t{2}), _x_th_32);
  [[maybe_unused]] const auto _x_th_34 = al_cons(sexp(al_sym("bcond"), "ne", ".Lr5a_c4go"), _x_th_33);
  [[maybe_unused]] const auto _x_th_35 = al_cons(sexp(al_sym("sub-r"), int64_t{9}, int64_t{3}, int64_t{8}), _x_th_34);
  [[maybe_unused]] const auto _x_th_36 = al_cons(sexp(al_sym("lbl"), ".Lr5a_c4go"), _x_th_35);
  [[maybe_unused]] const auto _x_th_37 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{10}, int64_t{3}, int64_t{8}, int64_t{3}), _x_th_36);
  [[maybe_unused]] const auto _x_th_38 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{11}, int64_t{9}, int64_t{8}, int64_t{3}), _x_th_37);
  [[maybe_unused]] const auto _x_th_39 = al_cons(sexp(al_sym("lbl"), ".Lr5a_c4pgo"), _x_th_38);
  [[maybe_unused]] const auto _x_th_40 = al_cons(sexp(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{6}), _x_th_39);
  [[maybe_unused]] const auto _x_th_41 = al_cons(sexp(al_sym("add-i"), int64_t{2}, int64_t{2}, int64_t{2}), _x_th_40);
  [[maybe_unused]] const auto _x_th_42 = al_cons(sexp(al_sym("mov-rr"), int64_t{12}, int64_t{6}), _x_th_41);
  [[maybe_unused]] const auto _x_th_43 = xa_r5a_dup_s4_full(int64_t{20}, int64_t{91881}, _x_th_42);
  [[maybe_unused]] const auto _x_th_44 = xa_r5a_dup_s4_full(int64_t{21}, int64_t{-22554}, _x_th_43);
  [[maybe_unused]] const auto _x_th_45 = xa_r5a_dup_s4_full(int64_t{22}, int64_t{-46802}, _x_th_44);
  [[maybe_unused]] const auto _x_th_46 = xa_r5a_dup_s4_full(int64_t{23}, int64_t{116130}, _x_th_45);
  [[maybe_unused]] const auto _x_th_47 = xa_r5a_dup_s4_full(int64_t{24}, int64_t{32768}, _x_th_46);
  [[maybe_unused]] const auto _x_th_48 = al_cons(sexp(al_sym("movz"), int64_t{14}, int64_t{128}, int64_t{0}), _x_th_47);
  [[maybe_unused]] const auto _x_th_49 = al_cons(xa_r5a_r2(int64_t{1308756992}, int64_t{26}, int64_t{14}), _x_th_48);
  [[maybe_unused]] const auto _x_th_50 = al_cons(sexp(al_sym("movz"), int64_t{14}, int64_t{8}, int64_t{0}), _x_th_49);
  [[maybe_unused]] const auto _x_th_51 = al_cons(xa_r5a_r2(int64_t{1308756992}, int64_t{27}, int64_t{14}), _x_th_50);
  [[maybe_unused]] const auto _x_th_52 = al_cons(sexp(al_sym("lbl"), ".Lr5a_c4lp"), _x_th_51);
  [[maybe_unused]] const auto _x_th_53 = xa_r5a_fancy_ch(int64_t{3}, int64_t{9}, int64_t{4}, int64_t{5}, true, _x_th_52);
  [[maybe_unused]] const auto _x_th_54 = xa_r5a_fancy_ch(int64_t{10}, int64_t{11}, int64_t{6}, int64_t{7}, true, _x_th_53);
  [[maybe_unused]] const auto _x_th_55 = al_cons(xa_r5a_r2(int64_t{1019282432}, int64_t{0}, int64_t{2}), _x_th_54);
  [[maybe_unused]] const auto _x_th_56 = al_cons(xa_r5a_r2(int64_t{1862837248}, int64_t{1}, int64_t{0}), _x_th_55);
  [[maybe_unused]] const auto _x_th_57 = al_cons(xa_r5a_r2(int64_t{789095424}, int64_t{0}, int64_t{0}), _x_th_56);
  [[maybe_unused]] const auto _x_th_58 = xa_r5a_jpeg_ycc8(int64_t{0}, int64_t{4}, int64_t{6}, _x_th_57);
  [[maybe_unused]] const auto _x_th_59 = al_cons(xa_r5a_r2(int64_t{773924864}, int64_t{16}, int64_t{28}), _x_th_58);
  [[maybe_unused]] const auto _x_th_60 = al_cons(xa_r5a_r2(int64_t{773924864}, int64_t{17}, int64_t{29}), _x_th_59);
  [[maybe_unused]] const auto _x_th_61 = al_cons(xa_r5a_r2(int64_t{773924864}, int64_t{18}, int64_t{30}), _x_th_60);
  [[maybe_unused]] const auto _x_th_62 = xa_r5a_jpeg_ycc8(int64_t{1}, int64_t{5}, int64_t{7}, _x_th_61);
  [[maybe_unused]] const auto _x_th_63 = al_cons(xa_r5a_r2(int64_t{1847666688}, int64_t{16}, int64_t{28}), _x_th_62);
  [[maybe_unused]] const auto _x_th_64 = al_cons(xa_r5a_r2(int64_t{1847666688}, int64_t{17}, int64_t{29}), _x_th_63);
  [[maybe_unused]] const auto _x_th_65 = al_cons(xa_r5a_r2(int64_t{1847666688}, int64_t{18}, int64_t{30}), _x_th_64);
  [[maybe_unused]] const auto _x_th_66 = al_cons(sexp(al_sym("raw-u32"), int64_t{1285505072}), _x_th_65);
  [[maybe_unused]] const auto _x_th_67 = al_cons(sexp(al_sym("add-i"), int64_t{3}, int64_t{3}, int64_t{8}), _x_th_66);
  [[maybe_unused]] const auto _x_th_68 = al_cons(sexp(al_sym("add-i"), int64_t{9}, int64_t{9}, int64_t{8}), _x_th_67);
  [[maybe_unused]] const auto _x_th_69 = al_cons(sexp(al_sym("add-i"), int64_t{10}, int64_t{10}, int64_t{8}), _x_th_68);
  [[maybe_unused]] const auto _x_th_70 = al_cons(sexp(al_sym("add-i"), int64_t{11}, int64_t{11}, int64_t{8}), _x_th_69);
  [[maybe_unused]] const auto _x_th_71 = al_cons(sexp(al_sym("sub-i"), int64_t{12}, int64_t{12}, int64_t{16}), _x_th_70);
  [[maybe_unused]] const auto _x_th_72 = al_cons(sexp(al_sym("cbnz"), int64_t{12}, ".Lr5a_c4lp"), _x_th_71);
  [[maybe_unused]] const auto _x_th_73 = al_cons(sexp(al_sym("mov-rr"), int64_t{0}, int64_t{6}), _x_th_72);
  [[maybe_unused]] const auto _x_th_74 = al_cons(sexp(al_sym("b"), ".Lr5a_col_r"), _x_th_73);
  [[maybe_unused]] const auto _x_th_75 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vfpl"), _x_th_74);
  [[maybe_unused]] const auto _x_th_76 = al_cons(sexp(al_sym("ldr-x"), int64_t{9}, int64_t{3}, int64_t{8}), _x_th_75);
  [[maybe_unused]] const auto _x_th_77 = al_cons(sexp(al_sym("ldr-x"), int64_t{10}, int64_t{3}, int64_t{16}), _x_th_76);
  [[maybe_unused]] const auto _x_th_78 = al_cons(sexp(al_sym("ldr-x"), int64_t{11}, int64_t{3}, int64_t{24}), _x_th_77);
  [[maybe_unused]] const auto _x_th_79 = al_cons(sexp(al_sym("ldr-x"), int64_t{3}, int64_t{3}, int64_t{0}), _x_th_78);
  [[maybe_unused]] const auto _x_th_80 = al_cons(sexp(al_sym("b"), ".Lr5a_vfpgo"), _x_th_79);
  [[maybe_unused]] const auto _x_th_81 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vp8f"), _x_th_80);
  [[maybe_unused]] const auto _x_th_82 = al_cons(sexp(al_sym("mov-rr"), int64_t{9}, int64_t{3}), _x_th_81);
  [[maybe_unused]] const auto _x_th_83 = al_cons(sexp(al_sym("cmp-i"), int64_t{7}, int64_t{1}), _x_th_82);
  [[maybe_unused]] const auto _x_th_84 = al_cons(sexp(al_sym("bcond"), "ne", ".Lr5a_vfm2"), _x_th_83);
  [[maybe_unused]] const auto _x_th_85 = al_cons(sexp(al_sym("add-r"), int64_t{9}, int64_t{3}, int64_t{8}), _x_th_84);
  [[maybe_unused]] const auto _x_th_86 = al_cons(sexp(al_sym("b"), ".Lr5a_vfgo"), _x_th_85);
  [[maybe_unused]] const auto _x_th_87 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vfm2"), _x_th_86);
  [[maybe_unused]] const auto _x_th_88 = al_cons(sexp(al_sym("cmp-i"), int64_t{7}, int64_t{2}), _x_th_87);
  [[maybe_unused]] const auto _x_th_89 = al_cons(sexp(al_sym("bcond"), "ne", ".Lr5a_vfgo"), _x_th_88);
  [[maybe_unused]] const auto _x_th_90 = al_cons(sexp(al_sym("sub-r"), int64_t{9}, int64_t{3}, int64_t{8}), _x_th_89);
  [[maybe_unused]] const auto _x_th_91 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vfgo"), _x_th_90);
  [[maybe_unused]] const auto _x_th_92 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{14}, int64_t{8}, int64_t{8}, int64_t{2}), _x_th_91);
  [[maybe_unused]] const auto _x_th_93 = al_cons(sexp(al_sym("add-r"), int64_t{14}, int64_t{14}, int64_t{14}), _x_th_92);
  [[maybe_unused]] const auto _x_th_94 = al_cons(sexp(al_sym("add-r"), int64_t{10}, int64_t{3}, int64_t{14}), _x_th_93);
  [[maybe_unused]] const auto _x_th_95 = al_cons(sexp(al_sym("add-r"), int64_t{11}, int64_t{9}, int64_t{14}), _x_th_94);
  [[maybe_unused]] const auto _x_th_96 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vfpgo"), _x_th_95);
  [[maybe_unused]] const auto _x_th_97 = al_cons(sexp(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{8}), _x_th_96);
  [[maybe_unused]] const auto _x_th_98 = al_cons(sexp(al_sym("add-i"), int64_t{2}, int64_t{2}, int64_t{2}), _x_th_97);
  [[maybe_unused]] const auto _x_th_99 = al_cons(sexp(al_sym("mov-rr"), int64_t{12}, int64_t{6}), _x_th_98);
  [[maybe_unused]] const auto _x_th_100 = xa_r5a_dup_s4_full(int64_t{20}, int64_t{19077}, _x_th_99);
  [[maybe_unused]] const auto _x_th_101 = xa_r5a_dup_s4_full(int64_t{21}, int64_t{26149}, _x_th_100);
  [[maybe_unused]] const auto _x_th_102 = xa_r5a_dup_s4_full(int64_t{22}, int64_t{6419}, _x_th_101);
  [[maybe_unused]] const auto _x_th_103 = xa_r5a_dup_s4_full(int64_t{23}, int64_t{13320}, _x_th_102);
  [[maybe_unused]] const auto _x_th_104 = xa_r5a_dup_s4_full(int64_t{24}, int64_t{33050}, _x_th_103);
  [[maybe_unused]] const auto _x_th_105 = xa_r5a_dup_s4_full(int64_t{25}, int64_t{-14234}, _x_th_104);
  [[maybe_unused]] const auto _x_th_106 = xa_r5a_dup_s4_full(int64_t{26}, int64_t{8708}, _x_th_105);
  [[maybe_unused]] const auto _x_th_107 = al_cons(sexp(al_sym("movz"), int64_t{14}, int64_t{8}, int64_t{0}), _x_th_106);
  [[maybe_unused]] const auto _x_th_108 = al_cons(xa_r5a_r2(int64_t{1308756992}, int64_t{27}, int64_t{14}), _x_th_107);
  [[maybe_unused]] const auto _x_th_109 = al_cons(sexp(al_sym("raw-u32"), int64_t{1325918195}), _x_th_108);
  [[maybe_unused]] const auto _x_th_110 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vflp"), _x_th_109);
  [[maybe_unused]] const auto _x_th_111 = al_cons(sexp(al_sym("cmp-i"), int64_t{7}, int64_t{3}), _x_th_110);
  [[maybe_unused]] const auto _x_th_112 = al_cons(sexp(al_sym("bcond"), "eq", ".Lr5a_vfnr"), _x_th_111);
  [[maybe_unused]] const auto _x_th_113 = xa_r5a_fancy_ch(int64_t{3}, int64_t{9}, int64_t{4}, int64_t{5}, nullptr, _x_th_112);
  [[maybe_unused]] const auto _x_th_114 = xa_r5a_fancy_ch(int64_t{10}, int64_t{11}, int64_t{6}, int64_t{7}, nullptr, _x_th_113);
  [[maybe_unused]] const auto _x_th_115 = al_cons(sexp(al_sym("b"), ".Lr5a_vfcv"), _x_th_114);
  [[maybe_unused]] const auto _x_th_116 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vfnr"), _x_th_115);
  [[maybe_unused]] const auto _x_th_117 = al_cons(sexp(al_sym("add-i"), int64_t{14}, int64_t{3}, int64_t{1}), _x_th_116);
  [[maybe_unused]] const auto _x_th_118 = al_cons(sexp(al_sym("ldr-d"), int64_t{4}, int64_t{14}, int64_t{0}), _x_th_117);
  [[maybe_unused]] const auto _x_th_119 = al_cons(sexp(al_sym("add-i"), int64_t{15}, int64_t{10}, int64_t{1}), _x_th_118);
  [[maybe_unused]] const auto _x_th_120 = al_cons(sexp(al_sym("ldr-d"), int64_t{6}, int64_t{15}, int64_t{0}), _x_th_119);
  [[maybe_unused]] const auto _x_th_121 = al_cons(sexp(al_sym("raw-u32"), int64_t{1308899460}), _x_th_120);
  [[maybe_unused]] const auto _x_th_122 = al_cons(sexp(al_sym("raw-u32"), int64_t{1309030598}), _x_th_121);
  [[maybe_unused]] const auto _x_th_123 = al_cons(xa_r5a_r2(int64_t{1862837248}, int64_t{5}, int64_t{4}), _x_th_122);
  [[maybe_unused]] const auto _x_th_124 = al_cons(xa_r5a_r2(int64_t{789095424}, int64_t{4}, int64_t{4}), _x_th_123);
  [[maybe_unused]] const auto _x_th_125 = al_cons(xa_r5a_r2(int64_t{1862837248}, int64_t{7}, int64_t{6}), _x_th_124);
  [[maybe_unused]] const auto _x_th_126 = al_cons(xa_r5a_r2(int64_t{789095424}, int64_t{6}, int64_t{6}), _x_th_125);
  [[maybe_unused]] const auto _x_th_127 = al_cons(sexp(al_sym("lbl"), ".Lr5a_vfcv"), _x_th_126);
  [[maybe_unused]] const auto _x_th_128 = al_cons(xa_r5a_r2(int64_t{1019282432}, int64_t{0}, int64_t{2}), _x_th_127);
  [[maybe_unused]] const auto _x_th_129 = al_cons(xa_r5a_r2(int64_t{1862837248}, int64_t{1}, int64_t{0}), _x_th_128);
  [[maybe_unused]] const auto _x_th_130 = al_cons(xa_r5a_r2(int64_t{789095424}, int64_t{0}, int64_t{0}), _x_th_129);
  [[maybe_unused]] const auto _x_th_131 = xa_r5a_dup_s4_full(int64_t{18}, int64_t{-17685}, _x_th_130);
  [[maybe_unused]] const auto _x_th_132 = xa_r5a_vp8_yuv8(int64_t{0}, int64_t{4}, int64_t{6}, _x_th_131);
  [[maybe_unused]] const auto _x_th_133 = al_cons(sexp(al_sym("v-mov"), int64_t{0}, int64_t{28}), _x_th_132);
  [[maybe_unused]] const auto _x_th_134 = al_cons(sexp(al_sym("v-mov"), int64_t{4}, int64_t{29}), _x_th_133);
  [[maybe_unused]] const auto _x_th_135 = al_cons(sexp(al_sym("v-mov"), int64_t{6}, int64_t{30}), _x_th_134);
  [[maybe_unused]] const auto _x_th_136 = xa_r5a_vp8_yuv8(int64_t{1}, int64_t{5}, int64_t{7}, _x_th_135);
  [[maybe_unused]] const auto _x_th_137 = al_cons(xa_r5a_r2(int64_t{773924864}, int64_t{16}, int64_t{0}), _x_th_136);
  [[maybe_unused]] const auto _x_th_138 = al_cons(xa_r5a_r2(int64_t{773924864}, int64_t{17}, int64_t{4}), _x_th_137);
  [[maybe_unused]] const auto _x_th_139 = al_cons(xa_r5a_r2(int64_t{773924864}, int64_t{18}, int64_t{6}), _x_th_138);
  [[maybe_unused]] const auto _x_th_140 = al_cons(xa_r5a_r2(int64_t{1847666688}, int64_t{16}, int64_t{28}), _x_th_139);
  [[maybe_unused]] const auto _x_th_141 = al_cons(xa_r5a_r2(int64_t{1847666688}, int64_t{17}, int64_t{29}), _x_th_140);
  [[maybe_unused]] const auto _x_th_142 = al_cons(xa_r5a_r2(int64_t{1847666688}, int64_t{18}, int64_t{30}), _x_th_141);
  [[maybe_unused]] const auto _x_th_143 = al_cons(sexp(al_sym("raw-u32"), int64_t{1285488688}), _x_th_142);
  [[maybe_unused]] const auto _x_th_144 = al_cons(sexp(al_sym("add-i"), int64_t{3}, int64_t{3}, int64_t{8}), _x_th_143);
  [[maybe_unused]] const auto _x_th_145 = al_cons(sexp(al_sym("add-i"), int64_t{9}, int64_t{9}, int64_t{8}), _x_th_144);
  [[maybe_unused]] const auto _x_th_146 = al_cons(sexp(al_sym("add-i"), int64_t{10}, int64_t{10}, int64_t{8}), _x_th_145);
  [[maybe_unused]] const auto _x_th_147 = al_cons(sexp(al_sym("add-i"), int64_t{11}, int64_t{11}, int64_t{8}), _x_th_146);
  [[maybe_unused]] const auto _x_th_148 = al_cons(sexp(al_sym("sub-i"), int64_t{12}, int64_t{12}, int64_t{16}), _x_th_147);
  [[maybe_unused]] const auto _x_th_149 = al_cons(sexp(al_sym("cbnz"), int64_t{12}, ".Lr5a_vflp"), _x_th_148);
  [[maybe_unused]] const auto _x_th_150 = al_cons(sexp(al_sym("mov-rr"), int64_t{0}, int64_t{6}), _x_th_149);
  return al_cons(sexp(al_sym("b"), ".Lr5a_col_r"), _x_th_150);
}

/// Emit inline AArch64 MSB-aligned SWAR big-endian 32-bit JPEG refill into (x24=bb_msb, x25=bc) from x22=src (x23=safe_end).
/// Uses x0, x1, x2, x6 scratch; reads send_ptr from [sp+536].
// local
[[nodiscard]] AlVal xa_r5a_jdec_refill(auto pfx, auto acc) {
  const auto lok = al_cat(pfx, "_ok");
  const auto lsl = al_cat(pfx, "_sl");
  const auto llp = al_cat(pfx, "_lp");
  const auto lff = al_cat(pfx, "_ff");
  const auto ldb = al_cat(pfx, "_db");
  const auto ldn = al_cat(pfx, "_dn");
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("cmp-i"), int64_t{25}, int64_t{29}), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("bcond"), "hs", lok), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("cmp-r"), int64_t{22}, int64_t{23}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("bcond"), "hi", lsl), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("ldr-w"), int64_t{0}, int64_t{22}, int64_t{0}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("raw-u32"), int64_t{1522534400}), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("movz"), int64_t{6}, int64_t{65535}, int64_t{0}), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("movk"), int64_t{6}, int64_t{65535}, int64_t{1}), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("eor-r"), int64_t{6}, int64_t{0}, int64_t{6}), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("movz"), int64_t{1}, int64_t{257}, int64_t{0}), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("movk"), int64_t{1}, int64_t{257}, int64_t{1}), _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("sub-r"), int64_t{6}, int64_t{6}, int64_t{1}), _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("and-r"), int64_t{6}, int64_t{6}, int64_t{0}), _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = al_cons(sexp(al_sym("movz"), int64_t{1}, int64_t{32896}, int64_t{0}), _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("movk"), int64_t{1}, int64_t{32896}, int64_t{1}), _x_th_15);
  [[maybe_unused]] const auto _x_th_17 = al_cons(sexp(al_sym("and-r"), int64_t{6}, int64_t{6}, int64_t{1}), _x_th_16);
  [[maybe_unused]] const auto _x_th_18 = al_cons(al_list(al_sym("cbnz"), int64_t{6}, lsl), _x_th_17);
  [[maybe_unused]] const auto _x_th_19 = al_cons(sexp(al_sym("movz"), int64_t{1}, int64_t{32}, int64_t{0}), _x_th_18);
  [[maybe_unused]] const auto _x_th_20 = al_cons(sexp(al_sym("sub-r"), int64_t{1}, int64_t{1}, int64_t{25}), _x_th_19);
  [[maybe_unused]] const auto _x_th_21 = al_cons(sexp(al_sym("lslv"), int64_t{0}, int64_t{0}, int64_t{1}), _x_th_20);
  [[maybe_unused]] const auto _x_th_22 = al_cons(sexp(al_sym("orr-r"), int64_t{24}, int64_t{24}, int64_t{0}), _x_th_21);
  [[maybe_unused]] const auto _x_th_23 = al_cons(sexp(al_sym("add-i"), int64_t{25}, int64_t{25}, int64_t{32}), _x_th_22);
  [[maybe_unused]] const auto _x_th_24 = al_cons(sexp(al_sym("add-i"), int64_t{22}, int64_t{22}, int64_t{4}), _x_th_23);
  [[maybe_unused]] const auto _x_th_25 = al_cons(al_list(al_sym("b"), lok), _x_th_24);
  [[maybe_unused]] const auto _x_th_26 = al_cons(al_list(al_sym("lbl"), lsl), _x_th_25);
  [[maybe_unused]] const auto _x_th_27 = al_cons(sexp(al_sym("ldr-x"), int64_t{2}, int64_t{31}, int64_t{536}), _x_th_26);
  [[maybe_unused]] const auto _x_th_28 = al_cons(al_list(al_sym("lbl"), llp), _x_th_27);
  [[maybe_unused]] const auto _x_th_29 = al_cons(sexp(al_sym("cmp-i"), int64_t{25}, int64_t{52}), _x_th_28);
  [[maybe_unused]] const auto _x_th_30 = al_cons(al_list(al_sym("bcond"), "hi", ldn), _x_th_29);
  [[maybe_unused]] const auto _x_th_31 = al_cons(sexp(al_sym("cmp-r"), int64_t{22}, int64_t{2}), _x_th_30);
  [[maybe_unused]] const auto _x_th_32 = al_cons(al_list(al_sym("bcond"), "hs", ldn), _x_th_31);
  [[maybe_unused]] const auto _x_th_33 = al_cons(sexp(al_sym("ldr-b"), int64_t{0}, int64_t{22}, int64_t{0}), _x_th_32);
  [[maybe_unused]] const auto _x_th_34 = al_cons(sexp(al_sym("add-i"), int64_t{22}, int64_t{22}, int64_t{1}), _x_th_33);
  [[maybe_unused]] const auto _x_th_35 = al_cons(sexp(al_sym("cmp-i"), int64_t{0}, int64_t{255}), _x_th_34);
  [[maybe_unused]] const auto _x_th_36 = al_cons(al_list(al_sym("bcond"), "ne", lff), _x_th_35);
  [[maybe_unused]] const auto _x_th_37 = al_cons(sexp(al_sym("cmp-r"), int64_t{22}, int64_t{2}), _x_th_36);
  [[maybe_unused]] const auto _x_th_38 = al_cons(al_list(al_sym("bcond"), "hs", ldb), _x_th_37);
  [[maybe_unused]] const auto _x_th_39 = al_cons(sexp(al_sym("ldr-b"), int64_t{6}, int64_t{22}, int64_t{0}), _x_th_38);
  [[maybe_unused]] const auto _x_th_40 = al_cons(al_list(al_sym("cbnz"), int64_t{6}, ldb), _x_th_39);
  [[maybe_unused]] const auto _x_th_41 = al_cons(sexp(al_sym("add-i"), int64_t{22}, int64_t{22}, int64_t{1}), _x_th_40);
  [[maybe_unused]] const auto _x_th_42 = al_cons(al_list(al_sym("lbl"), lff), _x_th_41);
  [[maybe_unused]] const auto _x_th_43 = al_cons(sexp(al_sym("movz"), int64_t{1}, int64_t{56}, int64_t{0}), _x_th_42);
  [[maybe_unused]] const auto _x_th_44 = al_cons(sexp(al_sym("sub-r"), int64_t{1}, int64_t{1}, int64_t{25}), _x_th_43);
  [[maybe_unused]] const auto _x_th_45 = al_cons(sexp(al_sym("lslv"), int64_t{0}, int64_t{0}, int64_t{1}), _x_th_44);
  [[maybe_unused]] const auto _x_th_46 = al_cons(sexp(al_sym("orr-r"), int64_t{24}, int64_t{24}, int64_t{0}), _x_th_45);
  [[maybe_unused]] const auto _x_th_47 = al_cons(sexp(al_sym("add-i"), int64_t{25}, int64_t{25}, int64_t{8}), _x_th_46);
  [[maybe_unused]] const auto _x_th_48 = al_cons(al_list(al_sym("b"), llp), _x_th_47);
  [[maybe_unused]] const auto _x_th_49 = al_cons(al_list(al_sym("lbl"), ldb), _x_th_48);
  [[maybe_unused]] const auto _x_th_50 = al_cons(sexp(al_sym("sub-i"), int64_t{22}, int64_t{22}, int64_t{1}), _x_th_49);
  [[maybe_unused]] const auto _x_th_51 = al_cons(al_list(al_sym("lbl"), ldn), _x_th_50);
  return al_cons(al_list(al_sym("lbl"), lok), _x_th_51);
}

/// Emit inline 1..16-bit canonical JPEG Huffman slow decode from MSB-aligned x24 (tbl-off=0 for DC, 512 for AC).
// local
[[nodiscard]] AlVal xa_r5a_jdec_slow(auto tbl_off, auto pfx, auto lgot, auto acc) {
  const auto llp = al_cat(pfx, "_lp");
  const auto lnx = al_cat(pfx, "_nx");
  [[maybe_unused]] const auto _x_th_1 = xa_r5a_jdec_refill(al_cat(pfx, "_r"), acc);
  [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("ldr-x"), int64_t{11}, int64_t{31}, int64_t{664}), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("add-i"), int64_t{11}, int64_t{11}, tbl_off), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("movz"), int64_t{6}, int64_t{1}, int64_t{0}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("lbl"), llp), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("cmp-i"), int64_t{6}, int64_t{16}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("bcond"), "hi", ".Lr5a_jd_rb"), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("cmp-r"), int64_t{6}, int64_t{25}), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("bcond"), "hi", ".Lr5a_jd_rb"), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("sub-i"), int64_t{2}, int64_t{6}, int64_t{1}), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{2}, int64_t{11}, int64_t{2}, int64_t{2}), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("ldr-w"), int64_t{9}, int64_t{2}, int64_t{0}), _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("sbfm"), int64_t{9}, int64_t{9}, int64_t{0}, int64_t{31}), _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("movz"), int64_t{1}, int64_t{64}, int64_t{0}), _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = al_cons(sexp(al_sym("sub-r"), int64_t{1}, int64_t{1}, int64_t{6}), _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("lsrv"), int64_t{0}, int64_t{24}, int64_t{1}), _x_th_15);
  [[maybe_unused]] const auto _x_th_17 = al_cons(sexp(al_sym("cmp-r"), int64_t{0}, int64_t{9}), _x_th_16);
  [[maybe_unused]] const auto _x_th_18 = al_cons(al_list(al_sym("bcond"), "ge", lnx), _x_th_17);
  [[maybe_unused]] const auto _x_th_19 = al_cons(sexp(al_sym("lslv"), int64_t{24}, int64_t{24}, int64_t{6}), _x_th_18);
  [[maybe_unused]] const auto _x_th_20 = al_cons(sexp(al_sym("sub-r"), int64_t{25}, int64_t{25}, int64_t{6}), _x_th_19);
  [[maybe_unused]] const auto _x_th_21 = al_cons(sexp(al_sym("ldr-w"), int64_t{9}, int64_t{2}, int64_t{64}), _x_th_20);
  [[maybe_unused]] const auto _x_th_22 = al_cons(sexp(al_sym("sbfm"), int64_t{9}, int64_t{9}, int64_t{0}, int64_t{31}), _x_th_21);
  [[maybe_unused]] const auto _x_th_23 = al_cons(sexp(al_sym("add-r"), int64_t{0}, int64_t{0}, int64_t{9}), _x_th_22);
  [[maybe_unused]] const auto _x_th_24 = al_cons(sexp(al_sym("cmp-i"), int64_t{0}, int64_t{0}), _x_th_23);
  [[maybe_unused]] const auto _x_th_25 = al_cons(sexp(al_sym("bcond"), "lt", ".Lr5a_jd_rb"), _x_th_24);
  [[maybe_unused]] const auto _x_th_26 = al_cons(sexp(al_sym("cmp-i"), int64_t{0}, int64_t{255}), _x_th_25);
  [[maybe_unused]] const auto _x_th_27 = al_cons(sexp(al_sym("bcond"), "hi", ".Lr5a_jd_rb"), _x_th_26);
  [[maybe_unused]] const auto _x_th_28 = al_cons(sexp(al_sym("add-r"), int64_t{0}, int64_t{11}, int64_t{0}), _x_th_27);
  [[maybe_unused]] const auto _x_th_29 = al_cons(sexp(al_sym("ldr-b"), int64_t{0}, int64_t{0}, int64_t{128}), _x_th_28);
  [[maybe_unused]] const auto _x_th_30 = al_cons(al_list(al_sym("b"), lgot), _x_th_29);
  [[maybe_unused]] const auto _x_th_31 = al_cons(al_list(al_sym("lbl"), lnx), _x_th_30);
  [[maybe_unused]] const auto _x_th_32 = al_cons(sexp(al_sym("add-i"), int64_t{6}, int64_t{6}, int64_t{1}), _x_th_31);
  return al_cons(al_list(al_sym("b"), llp), _x_th_32);
}

/// Emit AArch64 Baseline JPEG DC + AC Huffman decode into s32[64] at [sp+256..511] (sets x17=has_ac, [sp+672]=dc0).
// local
[[nodiscard]] AlVal xa_r5a_jdec_huff(auto acc) {
  const auto z0 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("v-movi0"), int64_t{0}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("add-i"), int64_t{6}, int64_t{31}, int64_t{256}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("movz"), int64_t{7}, int64_t{16}, int64_t{0}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("lbl"), ".Lr5a_jd_zlp"), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(xa_r5a_r2(int64_t{1015088128}, int64_t{0}, int64_t{6}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("sub-i"), int64_t{7}, int64_t{7}, int64_t{1}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("cbnz"), int64_t{7}, ".Lr5a_jd_zlp"), _x_th_7);
    return al_cons(sexp(al_sym("movz"), int64_t{17}, int64_t{0}, int64_t{0}), _x_th_8);
  }();
  const auto a1 = xa_r5a_jdec_refill(".Lr5a_jdr", z0);
  const auto a2 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a1;
    [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("cmp-i"), int64_t{25}, int64_t{10}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("bcond"), "lo", ".Lr5a_jdc_sl"), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("ubfm"), int64_t{0}, int64_t{24}, int64_t{54}, int64_t{63}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("ldr-x"), int64_t{11}, int64_t{31}, int64_t{656}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("ldr-rw"), int64_t{0}, int64_t{11}, int64_t{0}, int64_t{1}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("cbz"), int64_t{0}, ".Lr5a_jdc_sl"), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("ubfm"), int64_t{1}, int64_t{0}, int64_t{0}, int64_t{4}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("cmp-r"), int64_t{1}, int64_t{25}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("bcond"), "hi", ".Lr5a_jd_rb"), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("lslv"), int64_t{24}, int64_t{24}, int64_t{1}), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("sub-r"), int64_t{25}, int64_t{25}, int64_t{1}), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("ubfm"), int64_t{6}, int64_t{0}, int64_t{5}, int64_t{5}), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("cbz"), int64_t{6}, ".Lr5a_jdc_unf"), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(sexp(al_sym("ubfm"), int64_t{0}, int64_t{0}, int64_t{10}, int64_t{31}), _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("sub-i"), int64_t{0}, int64_t{0}, int64_t{2048}), _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = al_cons(sexp(al_sym("b"), ".Lr5a_jdc_hv"), _x_th_16);
    return al_cons(sexp(al_sym("lbl"), ".Lr5a_jdc_sl"), _x_th_17);
  }();
  const auto a2s = xa_r5a_jdec_slow(int64_t{0}, ".Lr5a_jdcs", ".Lr5a_jdc_sym", a2);
  const auto a2u = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a2s;
    [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("lbl"), ".Lr5a_jdc_unf"), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("ubfm"), int64_t{0}, int64_t{0}, int64_t{6}, int64_t{31}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("lbl"), ".Lr5a_jdc_sym"), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("cmp-i"), int64_t{0}, int64_t{11}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("bcond"), "hi", ".Lr5a_jd_rb"), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("cbz"), int64_t{0}, ".Lr5a_jdc_hv"), _x_th_6);
    return al_cons(sexp(al_sym("mov-rr"), int64_t{9}, int64_t{0}), _x_th_7);
  }();
  const auto a3 = xa_r5a_jdec_refill(".Lr5a_jd2", a2u);
  const auto a4 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a3;
    [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("cmp-r"), int64_t{9}, int64_t{25}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("bcond"), "hi", ".Lr5a_jd_rb"), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("movz"), int64_t{1}, int64_t{64}, int64_t{0}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("sub-r"), int64_t{1}, int64_t{1}, int64_t{9}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("lsrv"), int64_t{0}, int64_t{24}, int64_t{1}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("cmp-i"), int64_t{24}, int64_t{0}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("bcond"), "lt", ".Lr5a_jdc_p"), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(xa_r5a_r3(int64_t{2854223872LL}, int64_t{2}, int64_t{31}, int64_t{24}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("lsrv"), int64_t{2}, int64_t{2}, int64_t{1}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("sub-r"), int64_t{0}, int64_t{31}, int64_t{2}), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("lbl"), ".Lr5a_jdc_p"), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("lslv"), int64_t{24}, int64_t{24}, int64_t{9}), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("sub-r"), int64_t{25}, int64_t{25}, int64_t{9}), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(sexp(al_sym("lbl"), ".Lr5a_jdc_hv"), _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("ldr-x"), int64_t{7}, int64_t{31}, int64_t{624}), _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = al_cons(sexp(al_sym("add-i"), int64_t{11}, int64_t{31}, int64_t{592}), _x_th_16);
    [[maybe_unused]] const auto _x_th_18 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{11}, int64_t{11}, int64_t{7}, int64_t{3}), _x_th_17);
    [[maybe_unused]] const auto _x_th_19 = al_cons(sexp(al_sym("ldr-x"), int64_t{2}, int64_t{11}, int64_t{0}), _x_th_18);
    [[maybe_unused]] const auto _x_th_20 = al_cons(sexp(al_sym("add-r"), int64_t{0}, int64_t{0}, int64_t{2}), _x_th_19);
    [[maybe_unused]] const auto _x_th_21 = al_cons(sexp(al_sym("str-x"), int64_t{0}, int64_t{11}, int64_t{0}), _x_th_20);
    [[maybe_unused]] const auto _x_th_22 = al_cons(sexp(al_sym("ldr-x"), int64_t{15}, int64_t{31}, int64_t{648}), _x_th_21);
    [[maybe_unused]] const auto _x_th_23 = al_cons(sexp(al_sym("ldr-h"), int64_t{2}, int64_t{15}, int64_t{2}), _x_th_22);
    [[maybe_unused]] const auto _x_th_24 = al_cons(sexp(al_sym("sbfm"), int64_t{2}, int64_t{2}, int64_t{0}, int64_t{15}), _x_th_23);
    [[maybe_unused]] const auto _x_th_25 = al_cons(sexp(al_sym("mul"), int64_t{0}, int64_t{0}, int64_t{2}), _x_th_24);
    [[maybe_unused]] const auto _x_th_26 = al_cons(sexp(al_sym("add-i"), int64_t{11}, int64_t{0}, int64_t{1024}), _x_th_25);
    [[maybe_unused]] const auto _x_th_27 = al_cons(sexp(al_sym("cmp-i"), int64_t{11}, int64_t{2047}), _x_th_26);
    [[maybe_unused]] const auto _x_th_28 = al_cons(sexp(al_sym("bcond"), "hi", ".Lr5a_jd_rb"), _x_th_27);
    [[maybe_unused]] const auto _x_th_29 = al_cons(sexp(al_sym("str-x"), int64_t{0}, int64_t{31}, int64_t{672}), _x_th_28);
    [[maybe_unused]] const auto _x_th_30 = al_cons(sexp(al_sym("str-w"), int64_t{0}, int64_t{31}, int64_t{256}), _x_th_29);
    [[maybe_unused]] const auto _x_th_31 = al_cons(sexp(al_sym("movz"), int64_t{16}, int64_t{1}, int64_t{0}), _x_th_30);
    [[maybe_unused]] const auto _x_th_32 = al_cons(sexp(al_sym("ldr-x"), int64_t{10}, int64_t{31}, int64_t{656}), _x_th_31);
    [[maybe_unused]] const auto _x_th_33 = al_cons(sexp(al_sym("add-i12"), int64_t{10}, int64_t{10}, int64_t{1}), _x_th_32);
    [[maybe_unused]] const auto _x_th_34 = al_cons(sexp(al_sym("lbl"), ".Lr5a_jda_lp"), _x_th_33);
    [[maybe_unused]] const auto _x_th_35 = al_cons(sexp(al_sym("cmp-i"), int64_t{16}, int64_t{64}), _x_th_34);
    return al_cons(sexp(al_sym("bcond"), "hs", ".Lr5a_jda_end"), _x_th_35);
  }();
  const auto a5 = xa_r5a_jdec_refill(".Lr5a_ja1", a4);
  const auto a6 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a5;
    [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("cmp-i"), int64_t{25}, int64_t{10}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("bcond"), "lo", ".Lr5a_jda_sl"), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("ubfm"), int64_t{0}, int64_t{24}, int64_t{54}, int64_t{63}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("ldr-rw"), int64_t{0}, int64_t{10}, int64_t{0}, int64_t{1}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("cbz"), int64_t{0}, ".Lr5a_jda_sl"), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("ubfm"), int64_t{1}, int64_t{0}, int64_t{0}, int64_t{4}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("cmp-r"), int64_t{1}, int64_t{25}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("bcond"), "hi", ".Lr5a_jd_rb"), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("lslv"), int64_t{24}, int64_t{24}, int64_t{1}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("sub-r"), int64_t{25}, int64_t{25}, int64_t{1}), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("ubfm"), int64_t{6}, int64_t{0}, int64_t{5}, int64_t{5}), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("cbz"), int64_t{6}, ".Lr5a_jda_unf"), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("ubfm"), int64_t{6}, int64_t{0}, int64_t{6}, int64_t{9}), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(sexp(al_sym("add-r"), int64_t{16}, int64_t{16}, int64_t{6}), _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("cmp-i"), int64_t{16}, int64_t{64}), _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = al_cons(sexp(al_sym("bcond"), "hs", ".Lr5a_jd_rb"), _x_th_16);
    [[maybe_unused]] const auto _x_th_18 = al_cons(sexp(al_sym("ubfm"), int64_t{0}, int64_t{0}, int64_t{10}, int64_t{31}), _x_th_17);
    [[maybe_unused]] const auto _x_th_19 = al_cons(sexp(al_sym("sub-i"), int64_t{0}, int64_t{0}, int64_t{2048}), _x_th_18);
    [[maybe_unused]] const auto _x_th_20 = al_cons(sexp(al_sym("b"), ".Lr5a_jda_st"), _x_th_19);
    return al_cons(sexp(al_sym("lbl"), ".Lr5a_jda_sl"), _x_th_20);
  }();
  const auto a6s = xa_r5a_jdec_slow(int64_t{512}, ".Lr5a_jacs", ".Lr5a_jda_sym", a6);
  const auto a6u = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a6s;
    [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("lbl"), ".Lr5a_jda_unf"), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("ubfm"), int64_t{0}, int64_t{0}, int64_t{6}, int64_t{31}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("lbl"), ".Lr5a_jda_sym"), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("cbz"), int64_t{0}, ".Lr5a_jda_end"), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("cmp-i"), int64_t{0}, int64_t{240}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("bcond"), "ne", ".Lr5a_jda_rs"), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("add-i"), int64_t{16}, int64_t{16}, int64_t{16}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("cmp-i"), int64_t{16}, int64_t{64}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("bcond"), "hi", ".Lr5a_jd_rb"), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("bcond"), "eq", ".Lr5a_jda_end"), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("b"), ".Lr5a_jda_lp"), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("lbl"), ".Lr5a_jda_rs"), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("ubfm"), int64_t{9}, int64_t{0}, int64_t{0}, int64_t{3}), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(sexp(al_sym("cbz"), int64_t{9}, ".Lr5a_jd_rb"), _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("cmp-i"), int64_t{9}, int64_t{11}), _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = al_cons(sexp(al_sym("bcond"), "hi", ".Lr5a_jd_rb"), _x_th_16);
    [[maybe_unused]] const auto _x_th_18 = al_cons(sexp(al_sym("ubfm"), int64_t{6}, int64_t{0}, int64_t{4}, int64_t{7}), _x_th_17);
    [[maybe_unused]] const auto _x_th_19 = al_cons(sexp(al_sym("add-r"), int64_t{16}, int64_t{16}, int64_t{6}), _x_th_18);
    [[maybe_unused]] const auto _x_th_20 = al_cons(sexp(al_sym("cmp-i"), int64_t{16}, int64_t{64}), _x_th_19);
    return al_cons(sexp(al_sym("bcond"), "hs", ".Lr5a_jd_rb"), _x_th_20);
  }();
  const auto a7 = xa_r5a_jdec_refill(".Lr5a_ja2", a6u);
  [[maybe_unused]] const auto _x_th_1 = a7;
  [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("cmp-r"), int64_t{9}, int64_t{25}), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("bcond"), "hi", ".Lr5a_jd_rb"), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("movz"), int64_t{1}, int64_t{64}, int64_t{0}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("sub-r"), int64_t{1}, int64_t{1}, int64_t{9}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("lsrv"), int64_t{0}, int64_t{24}, int64_t{1}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("cmp-i"), int64_t{24}, int64_t{0}), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("bcond"), "lt", ".Lr5a_jda_p"), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(xa_r5a_r3(int64_t{2854223872LL}, int64_t{2}, int64_t{31}, int64_t{24}), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("lsrv"), int64_t{2}, int64_t{2}, int64_t{1}), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("sub-r"), int64_t{0}, int64_t{31}, int64_t{2}), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("lbl"), ".Lr5a_jda_p"), _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("lslv"), int64_t{24}, int64_t{24}, int64_t{9}), _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("sub-r"), int64_t{25}, int64_t{25}, int64_t{9}), _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = al_cons(sexp(al_sym("lbl"), ".Lr5a_jda_st"), _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("ldr-rw"), int64_t{2}, int64_t{15}, int64_t{16}, int64_t{1}), _x_th_15);
  [[maybe_unused]] const auto _x_th_17 = al_cons(sexp(al_sym("ubfm"), int64_t{6}, int64_t{2}, int64_t{0}, int64_t{15}), _x_th_16);
  [[maybe_unused]] const auto _x_th_18 = al_cons(sexp(al_sym("sbfm"), int64_t{2}, int64_t{2}, int64_t{16}, int64_t{31}), _x_th_17);
  [[maybe_unused]] const auto _x_th_19 = al_cons(sexp(al_sym("mul"), int64_t{0}, int64_t{0}, int64_t{2}), _x_th_18);
  [[maybe_unused]] const auto _x_th_20 = al_cons(sexp(al_sym("add-i"), int64_t{11}, int64_t{0}, int64_t{1024}), _x_th_19);
  [[maybe_unused]] const auto _x_th_21 = al_cons(sexp(al_sym("cmp-i"), int64_t{11}, int64_t{2047}), _x_th_20);
  [[maybe_unused]] const auto _x_th_22 = al_cons(sexp(al_sym("bcond"), "hi", ".Lr5a_jd_rb"), _x_th_21);
  [[maybe_unused]] const auto _x_th_23 = al_cons(sexp(al_sym("add-i"), int64_t{11}, int64_t{31}, int64_t{256}), _x_th_22);
  [[maybe_unused]] const auto _x_th_24 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{11}, int64_t{11}, int64_t{6}, int64_t{1}), _x_th_23);
  [[maybe_unused]] const auto _x_th_25 = al_cons(sexp(al_sym("str-w"), int64_t{0}, int64_t{11}, int64_t{0}), _x_th_24);
  [[maybe_unused]] const auto _x_th_26 = al_cons(sexp(al_sym("movz"), int64_t{17}, int64_t{1}, int64_t{0}), _x_th_25);
  [[maybe_unused]] const auto _x_th_27 = al_cons(sexp(al_sym("add-i"), int64_t{16}, int64_t{16}, int64_t{1}), _x_th_26);
  [[maybe_unused]] const auto _x_th_28 = al_cons(sexp(al_sym("b"), ".Lr5a_jda_lp"), _x_th_27);
  return al_cons(sexp(al_sym("lbl"), ".Lr5a_jda_end"), _x_th_28);
}

/// Emit AArch64 NEON `flt 15 bpp=2` (Baseline 4:2:0 JPEG MCU-row decoder: fused Huffman + DC-only + NEON 8x8 IDCT!).
/// Entry: x1=dp, x2=rp, x3=pp(tab 19456B), x4=st_off, x15=fbm>>12 (bits 4..27=pw, bits 28..51=nmcu).
// local
[[nodiscard]] AlVal xa_r5a_jdec_row_onto(auto acc) {
  const auto a0 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("lbl"), ".Lr5a_jdec_row"), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{768}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("str-x"), int64_t{19}, int64_t{31}, int64_t{680}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("str-x"), int64_t{20}, int64_t{31}, int64_t{688}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("str-x"), int64_t{21}, int64_t{31}, int64_t{696}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("str-x"), int64_t{22}, int64_t{31}, int64_t{704}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("str-x"), int64_t{23}, int64_t{31}, int64_t{712}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("str-x"), int64_t{24}, int64_t{31}, int64_t{720}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("str-x"), int64_t{25}, int64_t{31}, int64_t{728}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("str-x"), int64_t{26}, int64_t{31}, int64_t{736}), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("mov-rr"), int64_t{19}, int64_t{1}), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("mov-rr"), int64_t{20}, int64_t{2}), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("mov-rr"), int64_t{21}, int64_t{3}), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(sexp(al_sym("ubfm"), int64_t{0}, int64_t{15}, int64_t{4}, int64_t{27}), _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("str-x"), int64_t{0}, int64_t{31}, int64_t{512}), _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = al_cons(sexp(al_sym("ubfm"), int64_t{0}, int64_t{15}, int64_t{28}, int64_t{51}), _x_th_16);
    [[maybe_unused]] const auto _x_th_18 = al_cons(sexp(al_sym("str-x"), int64_t{0}, int64_t{31}, int64_t{520}), _x_th_17);
    [[maybe_unused]] const auto _x_th_19 = al_cons(sexp(al_sym("add-r"), int64_t{8}, int64_t{19}, int64_t{4}), _x_th_18);
    [[maybe_unused]] const auto _x_th_20 = al_cons(sexp(al_sym("str-x"), int64_t{8}, int64_t{31}, int64_t{528}), _x_th_19);
    [[maybe_unused]] const auto _x_th_21 = al_cons(sexp(al_sym("ldr-x"), int64_t{22}, int64_t{8}, int64_t{0}), _x_th_20);
    [[maybe_unused]] const auto _x_th_22 = al_cons(sexp(al_sym("add-r"), int64_t{22}, int64_t{20}, int64_t{22}), _x_th_21);
    [[maybe_unused]] const auto _x_th_23 = al_cons(sexp(al_sym("ldr-x"), int64_t{24}, int64_t{8}, int64_t{8}), _x_th_22);
    [[maybe_unused]] const auto _x_th_24 = al_cons(sexp(al_sym("ldr-x"), int64_t{25}, int64_t{8}, int64_t{16}), _x_th_23);
    [[maybe_unused]] const auto _x_th_25 = al_cons(sexp(al_sym("cbnz"), int64_t{25}, ".Lr5a_jdi_sh"), _x_th_24);
    [[maybe_unused]] const auto _x_th_26 = al_cons(sexp(al_sym("movz"), int64_t{24}, int64_t{0}, int64_t{0}), _x_th_25);
    [[maybe_unused]] const auto _x_th_27 = al_cons(sexp(al_sym("b"), ".Lr5a_jdi_dn"), _x_th_26);
    [[maybe_unused]] const auto _x_th_28 = al_cons(sexp(al_sym("lbl"), ".Lr5a_jdi_sh"), _x_th_27);
    [[maybe_unused]] const auto _x_th_29 = al_cons(sexp(al_sym("movz"), int64_t{1}, int64_t{64}, int64_t{0}), _x_th_28);
    [[maybe_unused]] const auto _x_th_30 = al_cons(sexp(al_sym("sub-r"), int64_t{1}, int64_t{1}, int64_t{25}), _x_th_29);
    [[maybe_unused]] const auto _x_th_31 = al_cons(sexp(al_sym("lslv"), int64_t{24}, int64_t{24}, int64_t{1}), _x_th_30);
    [[maybe_unused]] const auto _x_th_32 = al_cons(sexp(al_sym("lbl"), ".Lr5a_jdi_dn"), _x_th_31);
    [[maybe_unused]] const auto _x_th_33 = al_cons(sexp(al_sym("ldr-x"), int64_t{0}, int64_t{8}, int64_t{24}), _x_th_32);
    [[maybe_unused]] const auto _x_th_34 = al_cons(sexp(al_sym("str-x"), int64_t{0}, int64_t{31}, int64_t{592}), _x_th_33);
    [[maybe_unused]] const auto _x_th_35 = al_cons(sexp(al_sym("ldr-x"), int64_t{0}, int64_t{8}, int64_t{32}), _x_th_34);
    [[maybe_unused]] const auto _x_th_36 = al_cons(sexp(al_sym("str-x"), int64_t{0}, int64_t{31}, int64_t{600}), _x_th_35);
    [[maybe_unused]] const auto _x_th_37 = al_cons(sexp(al_sym("ldr-x"), int64_t{0}, int64_t{8}, int64_t{40}), _x_th_36);
    [[maybe_unused]] const auto _x_th_38 = al_cons(sexp(al_sym("str-x"), int64_t{0}, int64_t{31}, int64_t{608}), _x_th_37);
    [[maybe_unused]] const auto _x_th_39 = al_cons(sexp(al_sym("ldr-x"), int64_t{0}, int64_t{8}, int64_t{56}), _x_th_38);
    [[maybe_unused]] const auto _x_th_40 = al_cons(sexp(al_sym("add-r"), int64_t{0}, int64_t{20}, int64_t{0}), _x_th_39);
    [[maybe_unused]] const auto _x_th_41 = al_cons(sexp(al_sym("str-x"), int64_t{0}, int64_t{31}, int64_t{536}), _x_th_40);
    [[maybe_unused]] const auto _x_th_42 = al_cons(sexp(al_sym("sub-i"), int64_t{23}, int64_t{0}, int64_t{4}), _x_th_41);
    [[maybe_unused]] const auto _x_th_43 = al_cons(sexp(al_sym("movz"), int64_t{26}, int64_t{0}, int64_t{0}), _x_th_42);
    [[maybe_unused]] const auto _x_th_44 = al_cons(sexp(al_sym("lbl"), ".Lr5a_jdm_lp"), _x_th_43);
    [[maybe_unused]] const auto _x_th_45 = al_cons(sexp(al_sym("ldr-x"), int64_t{1}, int64_t{31}, int64_t{520}), _x_th_44);
    [[maybe_unused]] const auto _x_th_46 = al_cons(sexp(al_sym("cmp-r"), int64_t{26}, int64_t{1}), _x_th_45);
    [[maybe_unused]] const auto _x_th_47 = al_cons(sexp(al_sym("bcond"), "hs", ".Lr5a_jd_ok"), _x_th_46);
    [[maybe_unused]] const auto _x_th_48 = al_cons(sexp(al_sym("str-x"), int64_t{22}, int64_t{31}, int64_t{544}), _x_th_47);
    [[maybe_unused]] const auto _x_th_49 = al_cons(sexp(al_sym("str-x"), int64_t{24}, int64_t{31}, int64_t{552}), _x_th_48);
    [[maybe_unused]] const auto _x_th_50 = al_cons(sexp(al_sym("str-x"), int64_t{25}, int64_t{31}, int64_t{560}), _x_th_49);
    [[maybe_unused]] const auto _x_th_51 = al_cons(sexp(al_sym("ldr-x"), int64_t{0}, int64_t{31}, int64_t{592}), _x_th_50);
    [[maybe_unused]] const auto _x_th_52 = al_cons(sexp(al_sym("str-x"), int64_t{0}, int64_t{31}, int64_t{568}), _x_th_51);
    [[maybe_unused]] const auto _x_th_53 = al_cons(sexp(al_sym("ldr-x"), int64_t{0}, int64_t{31}, int64_t{600}), _x_th_52);
    [[maybe_unused]] const auto _x_th_54 = al_cons(sexp(al_sym("str-x"), int64_t{0}, int64_t{31}, int64_t{576}), _x_th_53);
    [[maybe_unused]] const auto _x_th_55 = al_cons(sexp(al_sym("ldr-x"), int64_t{0}, int64_t{31}, int64_t{608}), _x_th_54);
    [[maybe_unused]] const auto _x_th_56 = al_cons(sexp(al_sym("str-x"), int64_t{0}, int64_t{31}, int64_t{584}), _x_th_55);
    [[maybe_unused]] const auto _x_th_57 = al_cons(sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}), _x_th_56);
    [[maybe_unused]] const auto _x_th_58 = al_cons(sexp(al_sym("str-x"), int64_t{0}, int64_t{31}, int64_t{616}), _x_th_57);
    [[maybe_unused]] const auto _x_th_59 = al_cons(sexp(al_sym("lbl"), ".Lr5a_jdb_lp"), _x_th_58);
    [[maybe_unused]] const auto _x_th_60 = al_cons(sexp(al_sym("ldr-x"), int64_t{1}, int64_t{31}, int64_t{512}), _x_th_59);
    [[maybe_unused]] const auto _x_th_61 = al_cons(sexp(al_sym("ldr-x"), int64_t{7}, int64_t{31}, int64_t{616}), _x_th_60);
    [[maybe_unused]] const auto _x_th_62 = al_cons(sexp(al_sym("cmp-i"), int64_t{7}, int64_t{4}), _x_th_61);
    [[maybe_unused]] const auto _x_th_63 = al_cons(sexp(al_sym("bcond"), "hs", ".Lr5a_jdb_c"), _x_th_62);
    [[maybe_unused]] const auto _x_th_64 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{6}, int64_t{19}, int64_t{26}, int64_t{4}), _x_th_63);
    [[maybe_unused]] const auto _x_th_65 = al_cons(sexp(al_sym("ubfm"), int64_t{2}, int64_t{7}, int64_t{0}, int64_t{0}), _x_th_64);
    [[maybe_unused]] const auto _x_th_66 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{6}, int64_t{6}, int64_t{2}, int64_t{3}), _x_th_65);
    [[maybe_unused]] const auto _x_th_67 = al_cons(sexp(al_sym("cmp-i"), int64_t{7}, int64_t{2}), _x_th_66);
    [[maybe_unused]] const auto _x_th_68 = al_cons(sexp(al_sym("bcond"), "lo", ".Lr5a_jdb_y0"), _x_th_67);
    [[maybe_unused]] const auto _x_th_69 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{6}, int64_t{6}, int64_t{1}, int64_t{3}), _x_th_68);
    [[maybe_unused]] const auto _x_th_70 = al_cons(sexp(al_sym("lbl"), ".Lr5a_jdb_y0"), _x_th_69);
    [[maybe_unused]] const auto _x_th_71 = al_cons(sexp(al_sym("str-x"), int64_t{6}, int64_t{31}, int64_t{632}), _x_th_70);
    [[maybe_unused]] const auto _x_th_72 = al_cons(sexp(al_sym("str-x"), int64_t{1}, int64_t{31}, int64_t{640}), _x_th_71);
    [[maybe_unused]] const auto _x_th_73 = al_cons(sexp(al_sym("movz"), int64_t{2}, int64_t{0}, int64_t{0}), _x_th_72);
    [[maybe_unused]] const auto _x_th_74 = al_cons(sexp(al_sym("str-x"), int64_t{2}, int64_t{31}, int64_t{624}), _x_th_73);
    [[maybe_unused]] const auto _x_th_75 = al_cons(sexp(al_sym("add-i12"), int64_t{2}, int64_t{21}, int64_t{4}), _x_th_74);
    [[maybe_unused]] const auto _x_th_76 = al_cons(sexp(al_sym("str-x"), int64_t{2}, int64_t{31}, int64_t{648}), _x_th_75);
    [[maybe_unused]] const auto _x_th_77 = al_cons(sexp(al_sym("str-x"), int64_t{21}, int64_t{31}, int64_t{656}), _x_th_76);
    [[maybe_unused]] const auto _x_th_78 = al_cons(sexp(al_sym("add-i12"), int64_t{2}, int64_t{21}, int64_t{4}), _x_th_77);
    [[maybe_unused]] const auto _x_th_79 = al_cons(sexp(al_sym("add-i"), int64_t{2}, int64_t{2}, int64_t{512}), _x_th_78);
    [[maybe_unused]] const auto _x_th_80 = al_cons(sexp(al_sym("str-x"), int64_t{2}, int64_t{31}, int64_t{664}), _x_th_79);
    [[maybe_unused]] const auto _x_th_81 = al_cons(sexp(al_sym("b"), ".Lr5a_jdb_go"), _x_th_80);
    [[maybe_unused]] const auto _x_th_82 = al_cons(sexp(al_sym("lbl"), ".Lr5a_jdb_c"), _x_th_81);
    [[maybe_unused]] const auto _x_th_83 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{6}, int64_t{19}, int64_t{26}, int64_t{3}), _x_th_82);
    [[maybe_unused]] const auto _x_th_84 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{6}, int64_t{6}, int64_t{1}, int64_t{4}), _x_th_83);
    [[maybe_unused]] const auto _x_th_85 = al_cons(sexp(al_sym("cmp-i"), int64_t{7}, int64_t{4}), _x_th_84);
    [[maybe_unused]] const auto _x_th_86 = al_cons(sexp(al_sym("bcond"), "eq", ".Lr5a_jdb_cb"), _x_th_85);
    [[maybe_unused]] const auto _x_th_87 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{6}, int64_t{6}, int64_t{1}, int64_t{2}), _x_th_86);
    [[maybe_unused]] const auto _x_th_88 = al_cons(sexp(al_sym("lbl"), ".Lr5a_jdb_cb"), _x_th_87);
    [[maybe_unused]] const auto _x_th_89 = al_cons(sexp(al_sym("ubfm"), int64_t{1}, int64_t{1}, int64_t{1}, int64_t{63}), _x_th_88);
    [[maybe_unused]] const auto _x_th_90 = al_cons(sexp(al_sym("str-x"), int64_t{6}, int64_t{31}, int64_t{632}), _x_th_89);
    [[maybe_unused]] const auto _x_th_91 = al_cons(sexp(al_sym("str-x"), int64_t{1}, int64_t{31}, int64_t{640}), _x_th_90);
    [[maybe_unused]] const auto _x_th_92 = al_cons(sexp(al_sym("sub-i"), int64_t{7}, int64_t{7}, int64_t{3}), _x_th_91);
    [[maybe_unused]] const auto _x_th_93 = al_cons(sexp(al_sym("str-x"), int64_t{7}, int64_t{31}, int64_t{624}), _x_th_92);
    [[maybe_unused]] const auto _x_th_94 = al_cons(sexp(al_sym("add-i12"), int64_t{2}, int64_t{21}, int64_t{4}), _x_th_93);
    [[maybe_unused]] const auto _x_th_95 = al_cons(sexp(al_sym("add-i"), int64_t{2}, int64_t{2}, int64_t{256}), _x_th_94);
    [[maybe_unused]] const auto _x_th_96 = al_cons(sexp(al_sym("str-x"), int64_t{2}, int64_t{31}, int64_t{648}), _x_th_95);
    [[maybe_unused]] const auto _x_th_97 = al_cons(sexp(al_sym("add-i12"), int64_t{2}, int64_t{21}, int64_t{2}), _x_th_96);
    [[maybe_unused]] const auto _x_th_98 = al_cons(sexp(al_sym("str-x"), int64_t{2}, int64_t{31}, int64_t{656}), _x_th_97);
    [[maybe_unused]] const auto _x_th_99 = al_cons(sexp(al_sym("add-i12"), int64_t{2}, int64_t{21}, int64_t{4}), _x_th_98);
    [[maybe_unused]] const auto _x_th_100 = al_cons(sexp(al_sym("add-i"), int64_t{2}, int64_t{2}, int64_t{1536}), _x_th_99);
    [[maybe_unused]] const auto _x_th_101 = al_cons(sexp(al_sym("str-x"), int64_t{2}, int64_t{31}, int64_t{664}), _x_th_100);
    return al_cons(sexp(al_sym("lbl"), ".Lr5a_jdb_go"), _x_th_101);
  }();
  const auto a1 = xa_r5a_jdec_huff(a0);
  const auto a2 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a1;
    [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("cbnz"), int64_t{17}, ".Lr5a_jdi_fl"), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("ldr-x"), int64_t{0}, int64_t{31}, int64_t{672}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{4}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("sbfm"), int64_t{0}, int64_t{0}, int64_t{3}, int64_t{63}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{128}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("cmp-i"), int64_t{0}, int64_t{0}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("bcond"), "ge", ".Lr5a_jdc_lo"), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("lbl"), ".Lr5a_jdc_lo"), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("cmp-i"), int64_t{0}, int64_t{255}), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("bcond"), "le", ".Lr5a_jdc_hi"), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("movz"), int64_t{0}, int64_t{255}, int64_t{0}), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("lbl"), ".Lr5a_jdc_hi"), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(xa_r5a_r2(int64_t{1308691456}, int64_t{0}, int64_t{0}), _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("ldr-x"), int64_t{6}, int64_t{31}, int64_t{632}), _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = al_cons(sexp(al_sym("ldr-x"), int64_t{1}, int64_t{31}, int64_t{640}), _x_th_16);
    [[maybe_unused]] const auto _x_th_18 = al_cons(sexp(al_sym("movz"), int64_t{7}, int64_t{8}, int64_t{0}), _x_th_17);
    [[maybe_unused]] const auto _x_th_19 = al_cons(sexp(al_sym("lbl"), ".Lr5a_jdc_st"), _x_th_18);
    [[maybe_unused]] const auto _x_th_20 = al_cons(sexp(al_sym("str-d"), int64_t{0}, int64_t{6}, int64_t{0}), _x_th_19);
    [[maybe_unused]] const auto _x_th_21 = al_cons(sexp(al_sym("add-r"), int64_t{6}, int64_t{6}, int64_t{1}), _x_th_20);
    [[maybe_unused]] const auto _x_th_22 = al_cons(sexp(al_sym("sub-i"), int64_t{7}, int64_t{7}, int64_t{1}), _x_th_21);
    [[maybe_unused]] const auto _x_th_23 = al_cons(sexp(al_sym("cbnz"), int64_t{7}, ".Lr5a_jdc_st"), _x_th_22);
    [[maybe_unused]] const auto _x_th_24 = al_cons(sexp(al_sym("b"), ".Lr5a_jdb_nx"), _x_th_23);
    return al_cons(sexp(al_sym("lbl"), ".Lr5a_jdi_fl"), _x_th_24);
  }();
  const auto a3 = xa_r5a_idct_pass_onto(
    a2,
    ".Lr5a_jip1",
    int64_t{256},
    int64_t{0},
    int64_t{1024},
    int64_t{11}
  );
  const auto a4 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a3;
    [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("movz"), int64_t{6}, int64_t{0}, int64_t{0}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("lbl"), ".Lr5a_jitr"), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("ubfm"), int64_t{7}, int64_t{6}, int64_t{3}, int64_t{5}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("ubfm"), int64_t{8}, int64_t{6}, int64_t{0}, int64_t{2}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("add-i"), int64_t{10}, int64_t{31}, int64_t{0}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{10}, int64_t{10}, int64_t{6}, int64_t{2}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("ldr-w"), int64_t{11}, int64_t{10}, int64_t{0}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{12}, int64_t{7}, int64_t{8}, int64_t{3}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("add-i"), int64_t{10}, int64_t{31}, int64_t{256}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{10}, int64_t{10}, int64_t{12}, int64_t{2}), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("str-w"), int64_t{11}, int64_t{10}, int64_t{0}), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("add-i"), int64_t{6}, int64_t{6}, int64_t{1}), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("cmp-i"), int64_t{6}, int64_t{64}), _x_th_13);
    return al_cons(sexp(al_sym("bcond"), "lo", ".Lr5a_jitr"), _x_th_14);
  }();
  const auto a5 = xa_r5a_idct_pass_onto(
    a4,
    ".Lr5a_jip2",
    int64_t{256},
    int64_t{0},
    int64_t{131072},
    int64_t{18}
  );
  [[maybe_unused]] const auto _x_th_1 = a5;
  [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("ldr-x"), int64_t{0}, int64_t{31}, int64_t{632}), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("ldr-x"), int64_t{1}, int64_t{31}, int64_t{640}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("movz"), int64_t{6}, int64_t{0}, int64_t{0}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("lbl"), ".Lr5a_jist"), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("movz"), int64_t{7}, int64_t{0}, int64_t{0}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("lbl"), ".Lr5a_jisc"), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{8}, int64_t{6}, int64_t{7}, int64_t{3}), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("add-i"), int64_t{9}, int64_t{31}, int64_t{0}), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{9}, int64_t{9}, int64_t{8}, int64_t{2}), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("ldr-w"), int64_t{10}, int64_t{9}, int64_t{0}), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("sbfm"), int64_t{10}, int64_t{10}, int64_t{0}, int64_t{31}), _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("add-i"), int64_t{10}, int64_t{10}, int64_t{128}), _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("cmp-i"), int64_t{10}, int64_t{0}), _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = al_cons(sexp(al_sym("bcond"), "ge", ".Lr5a_jihi"), _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("movz"), int64_t{10}, int64_t{0}, int64_t{0}), _x_th_15);
  [[maybe_unused]] const auto _x_th_17 = al_cons(sexp(al_sym("lbl"), ".Lr5a_jihi"), _x_th_16);
  [[maybe_unused]] const auto _x_th_18 = al_cons(sexp(al_sym("cmp-i"), int64_t{10}, int64_t{255}), _x_th_17);
  [[maybe_unused]] const auto _x_th_19 = al_cons(sexp(al_sym("bcond"), "le", ".Lr5a_jiok"), _x_th_18);
  [[maybe_unused]] const auto _x_th_20 = al_cons(sexp(al_sym("movz"), int64_t{10}, int64_t{255}, int64_t{0}), _x_th_19);
  [[maybe_unused]] const auto _x_th_21 = al_cons(sexp(al_sym("lbl"), ".Lr5a_jiok"), _x_th_20);
  [[maybe_unused]] const auto _x_th_22 = al_cons(sexp(al_sym("str-rb"), int64_t{10}, int64_t{0}, int64_t{7}, int64_t{0}), _x_th_21);
  [[maybe_unused]] const auto _x_th_23 = al_cons(sexp(al_sym("add-i"), int64_t{7}, int64_t{7}, int64_t{1}), _x_th_22);
  [[maybe_unused]] const auto _x_th_24 = al_cons(sexp(al_sym("cmp-i"), int64_t{7}, int64_t{8}), _x_th_23);
  [[maybe_unused]] const auto _x_th_25 = al_cons(sexp(al_sym("bcond"), "lo", ".Lr5a_jisc"), _x_th_24);
  [[maybe_unused]] const auto _x_th_26 = al_cons(sexp(al_sym("add-r"), int64_t{0}, int64_t{0}, int64_t{1}), _x_th_25);
  [[maybe_unused]] const auto _x_th_27 = al_cons(sexp(al_sym("add-i"), int64_t{6}, int64_t{6}, int64_t{1}), _x_th_26);
  [[maybe_unused]] const auto _x_th_28 = al_cons(sexp(al_sym("cmp-i"), int64_t{6}, int64_t{8}), _x_th_27);
  [[maybe_unused]] const auto _x_th_29 = al_cons(sexp(al_sym("bcond"), "lo", ".Lr5a_jist"), _x_th_28);
  [[maybe_unused]] const auto _x_th_30 = al_cons(sexp(al_sym("lbl"), ".Lr5a_jdb_nx"), _x_th_29);
  [[maybe_unused]] const auto _x_th_31 = al_cons(sexp(al_sym("ldr-x"), int64_t{7}, int64_t{31}, int64_t{616}), _x_th_30);
  [[maybe_unused]] const auto _x_th_32 = al_cons(sexp(al_sym("add-i"), int64_t{7}, int64_t{7}, int64_t{1}), _x_th_31);
  [[maybe_unused]] const auto _x_th_33 = al_cons(sexp(al_sym("str-x"), int64_t{7}, int64_t{31}, int64_t{616}), _x_th_32);
  [[maybe_unused]] const auto _x_th_34 = al_cons(sexp(al_sym("cmp-i"), int64_t{7}, int64_t{6}), _x_th_33);
  [[maybe_unused]] const auto _x_th_35 = al_cons(sexp(al_sym("bcond"), "lo", ".Lr5a_jdb_lp"), _x_th_34);
  [[maybe_unused]] const auto _x_th_36 = al_cons(sexp(al_sym("add-i"), int64_t{26}, int64_t{26}, int64_t{1}), _x_th_35);
  [[maybe_unused]] const auto _x_th_37 = al_cons(sexp(al_sym("b"), ".Lr5a_jdm_lp"), _x_th_36);
  [[maybe_unused]] const auto _x_th_38 = al_cons(sexp(al_sym("lbl"), ".Lr5a_jd_rb"), _x_th_37);
  [[maybe_unused]] const auto _x_th_39 = al_cons(sexp(al_sym("ldr-x"), int64_t{22}, int64_t{31}, int64_t{544}), _x_th_38);
  [[maybe_unused]] const auto _x_th_40 = al_cons(sexp(al_sym("ldr-x"), int64_t{24}, int64_t{31}, int64_t{552}), _x_th_39);
  [[maybe_unused]] const auto _x_th_41 = al_cons(sexp(al_sym("ldr-x"), int64_t{25}, int64_t{31}, int64_t{560}), _x_th_40);
  [[maybe_unused]] const auto _x_th_42 = al_cons(sexp(al_sym("ldr-x"), int64_t{0}, int64_t{31}, int64_t{568}), _x_th_41);
  [[maybe_unused]] const auto _x_th_43 = al_cons(sexp(al_sym("str-x"), int64_t{0}, int64_t{31}, int64_t{592}), _x_th_42);
  [[maybe_unused]] const auto _x_th_44 = al_cons(sexp(al_sym("ldr-x"), int64_t{0}, int64_t{31}, int64_t{576}), _x_th_43);
  [[maybe_unused]] const auto _x_th_45 = al_cons(sexp(al_sym("str-x"), int64_t{0}, int64_t{31}, int64_t{600}), _x_th_44);
  [[maybe_unused]] const auto _x_th_46 = al_cons(sexp(al_sym("ldr-x"), int64_t{0}, int64_t{31}, int64_t{584}), _x_th_45);
  [[maybe_unused]] const auto _x_th_47 = al_cons(sexp(al_sym("str-x"), int64_t{0}, int64_t{31}, int64_t{608}), _x_th_46);
  [[maybe_unused]] const auto _x_th_48 = al_cons(sexp(al_sym("movz"), int64_t{7}, int64_t{1}, int64_t{0}), _x_th_47);
  [[maybe_unused]] const auto _x_th_49 = al_cons(sexp(al_sym("b"), ".Lr5a_jd_fn"), _x_th_48);
  [[maybe_unused]] const auto _x_th_50 = al_cons(sexp(al_sym("lbl"), ".Lr5a_jd_ok"), _x_th_49);
  [[maybe_unused]] const auto _x_th_51 = al_cons(sexp(al_sym("movz"), int64_t{7}, int64_t{0}, int64_t{0}), _x_th_50);
  [[maybe_unused]] const auto _x_th_52 = al_cons(sexp(al_sym("lbl"), ".Lr5a_jd_fn"), _x_th_51);
  [[maybe_unused]] const auto _x_th_53 = al_cons(sexp(al_sym("cbnz"), int64_t{25}, ".Lr5a_jdo_sh"), _x_th_52);
  [[maybe_unused]] const auto _x_th_54 = al_cons(sexp(al_sym("movz"), int64_t{24}, int64_t{0}, int64_t{0}), _x_th_53);
  [[maybe_unused]] const auto _x_th_55 = al_cons(sexp(al_sym("b"), ".Lr5a_jdo_dn"), _x_th_54);
  [[maybe_unused]] const auto _x_th_56 = al_cons(sexp(al_sym("lbl"), ".Lr5a_jdo_sh"), _x_th_55);
  [[maybe_unused]] const auto _x_th_57 = al_cons(sexp(al_sym("movz"), int64_t{1}, int64_t{64}, int64_t{0}), _x_th_56);
  [[maybe_unused]] const auto _x_th_58 = al_cons(sexp(al_sym("sub-r"), int64_t{1}, int64_t{1}, int64_t{25}), _x_th_57);
  [[maybe_unused]] const auto _x_th_59 = al_cons(sexp(al_sym("lsrv"), int64_t{24}, int64_t{24}, int64_t{1}), _x_th_58);
  [[maybe_unused]] const auto _x_th_60 = al_cons(sexp(al_sym("lbl"), ".Lr5a_jdo_dn"), _x_th_59);
  [[maybe_unused]] const auto _x_th_61 = al_cons(sexp(al_sym("ldr-x"), int64_t{8}, int64_t{31}, int64_t{528}), _x_th_60);
  [[maybe_unused]] const auto _x_th_62 = al_cons(sexp(al_sym("sub-r"), int64_t{22}, int64_t{22}, int64_t{20}), _x_th_61);
  [[maybe_unused]] const auto _x_th_63 = al_cons(sexp(al_sym("str-x"), int64_t{22}, int64_t{8}, int64_t{0}), _x_th_62);
  [[maybe_unused]] const auto _x_th_64 = al_cons(sexp(al_sym("str-x"), int64_t{24}, int64_t{8}, int64_t{8}), _x_th_63);
  [[maybe_unused]] const auto _x_th_65 = al_cons(sexp(al_sym("str-x"), int64_t{25}, int64_t{8}, int64_t{16}), _x_th_64);
  [[maybe_unused]] const auto _x_th_66 = al_cons(sexp(al_sym("ldr-x"), int64_t{0}, int64_t{31}, int64_t{592}), _x_th_65);
  [[maybe_unused]] const auto _x_th_67 = al_cons(sexp(al_sym("str-x"), int64_t{0}, int64_t{8}, int64_t{24}), _x_th_66);
  [[maybe_unused]] const auto _x_th_68 = al_cons(sexp(al_sym("ldr-x"), int64_t{0}, int64_t{31}, int64_t{600}), _x_th_67);
  [[maybe_unused]] const auto _x_th_69 = al_cons(sexp(al_sym("str-x"), int64_t{0}, int64_t{8}, int64_t{32}), _x_th_68);
  [[maybe_unused]] const auto _x_th_70 = al_cons(sexp(al_sym("ldr-x"), int64_t{0}, int64_t{31}, int64_t{608}), _x_th_69);
  [[maybe_unused]] const auto _x_th_71 = al_cons(sexp(al_sym("str-x"), int64_t{0}, int64_t{8}, int64_t{40}), _x_th_70);
  [[maybe_unused]] const auto _x_th_72 = al_cons(sexp(al_sym("str-x"), int64_t{26}, int64_t{8}, int64_t{48}), _x_th_71);
  [[maybe_unused]] const auto _x_th_73 = al_cons(sexp(al_sym("str-x"), int64_t{7}, int64_t{8}, int64_t{56}), _x_th_72);
  [[maybe_unused]] const auto _x_th_74 = al_cons(sexp(al_sym("ldr-x"), int64_t{19}, int64_t{31}, int64_t{680}), _x_th_73);
  [[maybe_unused]] const auto _x_th_75 = al_cons(sexp(al_sym("ldr-x"), int64_t{20}, int64_t{31}, int64_t{688}), _x_th_74);
  [[maybe_unused]] const auto _x_th_76 = al_cons(sexp(al_sym("ldr-x"), int64_t{21}, int64_t{31}, int64_t{696}), _x_th_75);
  [[maybe_unused]] const auto _x_th_77 = al_cons(sexp(al_sym("ldr-x"), int64_t{22}, int64_t{31}, int64_t{704}), _x_th_76);
  [[maybe_unused]] const auto _x_th_78 = al_cons(sexp(al_sym("ldr-x"), int64_t{23}, int64_t{31}, int64_t{712}), _x_th_77);
  [[maybe_unused]] const auto _x_th_79 = al_cons(sexp(al_sym("ldr-x"), int64_t{24}, int64_t{31}, int64_t{720}), _x_th_78);
  [[maybe_unused]] const auto _x_th_80 = al_cons(sexp(al_sym("ldr-x"), int64_t{25}, int64_t{31}, int64_t{728}), _x_th_79);
  [[maybe_unused]] const auto _x_th_81 = al_cons(sexp(al_sym("ldr-x"), int64_t{26}, int64_t{31}, int64_t{736}), _x_th_80);
  [[maybe_unused]] const auto _x_th_82 = al_cons(sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{768}), _x_th_81);
  [[maybe_unused]] const auto _x_th_83 = al_cons(sexp(al_sym("movz"), int64_t{0}, int64_t{1}, int64_t{0}), _x_th_82);
  return al_cons(sexp(al_sym("b"), ".Lr5a_jd_r"), _x_th_83);
}

/// Emit AArch64 64-bit JPEG Huffman bit-packer `put64` (x0=bits, x1=nbits 1..27 -> x24=bb, x25=bc, x22=out_ptr).
/// Uses SWAR 8-byte zero-0xFF fast path (`rev x0, x24` + 1x `str-x`), falling back to byte-stuffing on any 0xFF!
// local
[[nodiscard]] AlVal xa_r5a_jenc_put64(auto pfx, auto acc) {
  const auto lfl = al_cat(pfx, "_fl");
  const auto lnf = al_cat(pfx, "_nf");
  const auto lsl = al_cat(pfx, "_sl");
  const auto llp = al_cat(pfx, "_lp");
  const auto lff = al_cat(pfx, "_ff");
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("add-r"), int64_t{2}, int64_t{25}, int64_t{1}), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("cmp-i"), int64_t{2}, int64_t{64}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("bcond"), "hs", lfl), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("lslv"), int64_t{24}, int64_t{24}, int64_t{1}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("orr-r"), int64_t{24}, int64_t{24}, int64_t{0}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("mov-rr"), int64_t{25}, int64_t{2}), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(al_sym("b"), lnf), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(al_sym("lbl"), lfl), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("sub-i"), int64_t{2}, int64_t{2}, int64_t{64}), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("movz"), int64_t{6}, int64_t{64}, int64_t{0}), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("sub-r"), int64_t{6}, int64_t{6}, int64_t{25}), _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("lslv"), int64_t{24}, int64_t{24}, int64_t{6}), _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("lsrv"), int64_t{6}, int64_t{0}, int64_t{2}), _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = al_cons(sexp(al_sym("orr-r"), int64_t{24}, int64_t{24}, int64_t{6}), _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("raw-u32"), int64_t{3670019840LL}), _x_th_15);
  [[maybe_unused]] const auto _x_th_17 = al_cons(sexp(al_sym("movz"), int64_t{6}, int64_t{65535}, int64_t{0}), _x_th_16);
  [[maybe_unused]] const auto _x_th_18 = al_cons(sexp(al_sym("movk"), int64_t{6}, int64_t{65535}, int64_t{1}), _x_th_17);
  [[maybe_unused]] const auto _x_th_19 = al_cons(sexp(al_sym("movk"), int64_t{6}, int64_t{65535}, int64_t{2}), _x_th_18);
  [[maybe_unused]] const auto _x_th_20 = al_cons(sexp(al_sym("movk"), int64_t{6}, int64_t{65535}, int64_t{3}), _x_th_19);
  [[maybe_unused]] const auto _x_th_21 = al_cons(sexp(al_sym("eor-r"), int64_t{6}, int64_t{0}, int64_t{6}), _x_th_20);
  [[maybe_unused]] const auto _x_th_22 = al_cons(sexp(al_sym("movz"), int64_t{7}, int64_t{257}, int64_t{0}), _x_th_21);
  [[maybe_unused]] const auto _x_th_23 = al_cons(sexp(al_sym("movk"), int64_t{7}, int64_t{257}, int64_t{1}), _x_th_22);
  [[maybe_unused]] const auto _x_th_24 = al_cons(sexp(al_sym("movk"), int64_t{7}, int64_t{257}, int64_t{2}), _x_th_23);
  [[maybe_unused]] const auto _x_th_25 = al_cons(sexp(al_sym("movk"), int64_t{7}, int64_t{257}, int64_t{3}), _x_th_24);
  [[maybe_unused]] const auto _x_th_26 = al_cons(sexp(al_sym("sub-r"), int64_t{6}, int64_t{6}, int64_t{7}), _x_th_25);
  [[maybe_unused]] const auto _x_th_27 = al_cons(sexp(al_sym("and-r"), int64_t{6}, int64_t{6}, int64_t{0}), _x_th_26);
  [[maybe_unused]] const auto _x_th_28 = al_cons(sexp(al_sym("movz"), int64_t{7}, int64_t{32896}, int64_t{0}), _x_th_27);
  [[maybe_unused]] const auto _x_th_29 = al_cons(sexp(al_sym("movk"), int64_t{7}, int64_t{32896}, int64_t{1}), _x_th_28);
  [[maybe_unused]] const auto _x_th_30 = al_cons(sexp(al_sym("movk"), int64_t{7}, int64_t{32896}, int64_t{2}), _x_th_29);
  [[maybe_unused]] const auto _x_th_31 = al_cons(sexp(al_sym("movk"), int64_t{7}, int64_t{32896}, int64_t{3}), _x_th_30);
  [[maybe_unused]] const auto _x_th_32 = al_cons(sexp(al_sym("and-r"), int64_t{6}, int64_t{6}, int64_t{7}), _x_th_31);
  [[maybe_unused]] const auto _x_th_33 = al_cons(al_list(al_sym("cbnz"), int64_t{6}, lsl), _x_th_32);
  [[maybe_unused]] const auto _x_th_34 = al_cons(sexp(al_sym("str-x"), int64_t{0}, int64_t{22}, int64_t{0}), _x_th_33);
  [[maybe_unused]] const auto _x_th_35 = al_cons(sexp(al_sym("add-i"), int64_t{22}, int64_t{22}, int64_t{8}), _x_th_34);
  [[maybe_unused]] const auto _x_th_36 = al_cons(al_list(al_sym("b"), lff), _x_th_35);
  [[maybe_unused]] const auto _x_th_37 = al_cons(al_list(al_sym("lbl"), lsl), _x_th_36);
  [[maybe_unused]] const auto _x_th_38 = al_cons(sexp(al_sym("movz"), int64_t{6}, int64_t{8}, int64_t{0}), _x_th_37);
  [[maybe_unused]] const auto _x_th_39 = al_cons(al_list(al_sym("lbl"), llp), _x_th_38);
  [[maybe_unused]] const auto _x_th_40 = al_cons(sexp(al_sym("ubfm"), int64_t{7}, int64_t{0}, int64_t{0}, int64_t{7}), _x_th_39);
  [[maybe_unused]] const auto _x_th_41 = al_cons(sexp(al_sym("str-b"), int64_t{7}, int64_t{22}, int64_t{0}), _x_th_40);
  [[maybe_unused]] const auto _x_th_42 = al_cons(sexp(al_sym("add-i"), int64_t{22}, int64_t{22}, int64_t{1}), _x_th_41);
  [[maybe_unused]] const auto _x_th_43 = al_cons(sexp(al_sym("cmp-i"), int64_t{7}, int64_t{255}), _x_th_42);
  [[maybe_unused]] const auto _x_th_44 = al_cons(al_list(al_sym("bcond"), "ne", al_cat(pfx, "_n0")), _x_th_43);
  [[maybe_unused]] const auto _x_th_45 = al_cons(sexp(al_sym("str-b"), int64_t{31}, int64_t{22}, int64_t{0}), _x_th_44);
  [[maybe_unused]] const auto _x_th_46 = al_cons(sexp(al_sym("add-i"), int64_t{22}, int64_t{22}, int64_t{1}), _x_th_45);
  [[maybe_unused]] const auto _x_th_47 = al_cons(al_list(al_sym("lbl"), al_cat(pfx, "_n0")), _x_th_46);
  [[maybe_unused]] const auto _x_th_48 = al_cons(sexp(al_sym("ubfm"), int64_t{0}, int64_t{0}, int64_t{8}, int64_t{63}), _x_th_47);
  [[maybe_unused]] const auto _x_th_49 = al_cons(sexp(al_sym("sub-i"), int64_t{6}, int64_t{6}, int64_t{1}), _x_th_48);
  [[maybe_unused]] const auto _x_th_50 = al_cons(al_list(al_sym("cbnz"), int64_t{6}, llp), _x_th_49);
  [[maybe_unused]] const auto _x_th_51 = al_cons(al_list(al_sym("lbl"), lff), _x_th_50);
  [[maybe_unused]] const auto _x_th_52 = al_cons(sexp(al_sym("mov-rr"), int64_t{25}, int64_t{2}), _x_th_51);
  [[maybe_unused]] const auto _x_th_53 = al_cons(al_list(al_sym("cbz"), int64_t{2}, al_cat(pfx, "_zr")), _x_th_52);
  [[maybe_unused]] const auto _x_th_54 = al_cons(sexp(al_sym("movz"), int64_t{6}, int64_t{64}, int64_t{0}), _x_th_53);
  [[maybe_unused]] const auto _x_th_55 = al_cons(sexp(al_sym("sub-r"), int64_t{6}, int64_t{6}, int64_t{2}), _x_th_54);
  [[maybe_unused]] const auto _x_th_56 = al_cons(sexp(al_sym("lslv"), int64_t{24}, int64_t{15}, int64_t{6}), _x_th_55);
  [[maybe_unused]] const auto _x_th_57 = al_cons(sexp(al_sym("lsrv"), int64_t{24}, int64_t{24}, int64_t{6}), _x_th_56);
  [[maybe_unused]] const auto _x_th_58 = al_cons(al_list(al_sym("b"), lnf), _x_th_57);
  [[maybe_unused]] const auto _x_th_59 = al_cons(al_list(al_sym("lbl"), al_cat(pfx, "_zr")), _x_th_58);
  [[maybe_unused]] const auto _x_th_60 = al_cons(sexp(al_sym("movz"), int64_t{24}, int64_t{0}, int64_t{0}), _x_th_59);
  return al_cons(al_list(al_sym("lbl"), lnf), _x_th_60);
}

/// Emit AArch64 NEON 16x16 RGB24 -> Y420 into [sp+640..1023] (Y 256B + Cb 64B + Cr 64B) using ld3.16b!
/// Reads from [x20 + x26*48], row stride [sp+1032]. Exact BT.601 + alternating +1/+2 2x2 chroma bias!
// local
[[nodiscard]] AlVal xa_r5a_jenc_rgb16(auto acc) {
  const auto ycc4 = [=](auto a, auto is_hi) -> AlVal {
    const auto uop = (al_truthy(is_hi) ? int64_t{1863361536} : int64_t{789619712});
    const auto nop = (al_truthy(is_hi) ? int64_t{1314998272} : int64_t{241256448});
    [[maybe_unused]] const auto _x_th_1 = a;
    [[maybe_unused]] const auto _x_th_2 = al_cons(xa_r5a_r2(uop, int64_t{16}, int64_t{3}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(xa_r5a_r2(uop, int64_t{17}, int64_t{4}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(xa_r5a_r2(uop, int64_t{18}, int64_t{5}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("v-mov"), int64_t{19}, int64_t{24}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(xa_r5a_r3(int64_t{1319146496}, int64_t{19}, int64_t{16}, int64_t{20}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(xa_r5a_r3(int64_t{1319146496}, int64_t{19}, int64_t{17}, int64_t{21}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(xa_r5a_r3(int64_t{1319146496}, int64_t{19}, int64_t{18}, int64_t{22}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(xa_r5a_r2(int64_t{1328546816}, int64_t{19}, int64_t{19}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(xa_r5a_r2(nop, int64_t{28}, int64_t{19}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("v-mov"), int64_t{19}, int64_t{25}), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(xa_r5a_r3(int64_t{1319146496}, int64_t{19}, int64_t{16}, int64_t{26}), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(xa_r5a_r3(int64_t{1319146496}, int64_t{19}, int64_t{17}, int64_t{27}), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(xa_r5a_r3(int64_t{1319146496}, int64_t{19}, int64_t{18}, int64_t{24}), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(xa_r5a_r2(int64_t{1328546816}, int64_t{19}, int64_t{19}), _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = al_cons(xa_r5a_r2(nop, int64_t{29}, int64_t{19}), _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = al_cons(sexp(al_sym("v-mov"), int64_t{19}, int64_t{25}), _x_th_16);
    [[maybe_unused]] const auto _x_th_18 = al_cons(xa_r5a_r3(int64_t{1319146496}, int64_t{19}, int64_t{16}, int64_t{24}), _x_th_17);
    [[maybe_unused]] const auto _x_th_19 = al_cons(xa_r5a_r3(int64_t{1319146496}, int64_t{19}, int64_t{17}, int64_t{23}), _x_th_18);
    [[maybe_unused]] const auto _x_th_20 = al_cons(xa_r5a_r3(int64_t{1319146496}, int64_t{19}, int64_t{18}, int64_t{31}), _x_th_19);
    [[maybe_unused]] const auto _x_th_21 = al_cons(xa_r5a_r2(int64_t{1328546816}, int64_t{19}, int64_t{19}), _x_th_20);
    return al_cons(xa_r5a_r2(nop, int64_t{30}, int64_t{19}), _x_th_21);
  };
  const auto row8 = [=](auto is_hi, auto cr_off, auto a) -> AlVal {
    const auto uop = (al_truthy(is_hi) ? int64_t{1862837248} : int64_t{789095424});
    const auto qop = (al_truthy(is_hi) ? int64_t{1847666688} : int64_t{773924864});
    [[maybe_unused]] const auto _x_th_1 = ycc4(ycc4([&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = a;
      [[maybe_unused]] const auto _x_th_2 = al_cons(xa_r5a_r2(uop, int64_t{3}, int64_t{0}), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(xa_r5a_r2(uop, int64_t{4}, int64_t{1}), _x_th_2);
      return al_cons(xa_r5a_r2(uop, int64_t{5}, int64_t{2}), _x_th_3);
    }(), nullptr), true);
    [[maybe_unused]] const auto _x_th_2 = al_cons(xa_r5a_r2(qop, int64_t{6}, int64_t{28}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(xa_r5a_r2(qop, int64_t{7}, int64_t{29}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(xa_r5a_r2(int64_t{773924864}, int64_t{3}, int64_t{30}), _x_th_3);
    return al_cons(al_list(
      al_sym("str-d"),
      int64_t{3},
      int64_t{31},
      al_if(al_truthy(is_hi), [&]() { return (cr_off + int64_t{8}); }, [&]() { return cr_off; })
    ), _x_th_4);
  };
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = xa_r5a_dup_s4_full(int64_t{20}, int64_t{19595}, _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_r5a_dup_s4_full(int64_t{21}, int64_t{38470}, _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_r5a_dup_s4_full(int64_t{22}, int64_t{7471}, _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xa_r5a_dup_s4_full(int64_t{23}, int64_t{-27439}, _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = xa_r5a_dup_s4_full(int64_t{24}, int64_t{32768}, _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = xa_r5a_dup_s4_full(int64_t{25}, int64_t{8421375}, _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = xa_r5a_dup_s4_full(int64_t{26}, int64_t{-11059}, _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = xa_r5a_dup_s4_full(int64_t{27}, int64_t{-21709}, _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = xa_r5a_dup_s4_full(int64_t{31}, int64_t{-5329}, _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{6}, int64_t{26}, int64_t{26}, int64_t{1}), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{6}, int64_t{20}, int64_t{6}, int64_t{4}), _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("ldr-x"), int64_t{8}, int64_t{31}, int64_t{1032}), _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("add-i"), int64_t{9}, int64_t{31}, int64_t{640}), _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = al_cons(sexp(al_sym("add-i"), int64_t{10}, int64_t{31}, int64_t{896}), _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("add-i"), int64_t{11}, int64_t{31}, int64_t{960}), _x_th_15);
  [[maybe_unused]] const auto _x_th_17 = al_cons(sexp(al_sym("movz"), int64_t{12}, int64_t{8}, int64_t{0}), _x_th_16);
  [[maybe_unused]] const auto _x_th_18 = al_cons(sexp(al_sym("lbl"), ".Lr5a_r16lp"), _x_th_17);
  [[maybe_unused]] const auto _x_th_19 = al_cons(sexp(al_sym("raw-u32"), int64_t{1279279296}), _x_th_18);
  [[maybe_unused]] const auto _x_th_20 = row8(nullptr, int64_t{16}, _x_th_19);
  [[maybe_unused]] const auto _x_th_21 = row8(true, int64_t{16}, _x_th_20);
  [[maybe_unused]] const auto _x_th_22 = al_cons(sexp(al_sym("str-q"), int64_t{6}, int64_t{9}, int64_t{0}), _x_th_21);
  [[maybe_unused]] const auto _x_th_23 = al_cons(sexp(al_sym("str-q"), int64_t{7}, int64_t{31}, int64_t{0}), _x_th_22);
  [[maybe_unused]] const auto _x_th_24 = al_cons(sexp(al_sym("add-r"), int64_t{6}, int64_t{6}, int64_t{8}), _x_th_23);
  [[maybe_unused]] const auto _x_th_25 = al_cons(sexp(al_sym("raw-u32"), int64_t{1279279296}), _x_th_24);
  [[maybe_unused]] const auto _x_th_26 = row8(nullptr, int64_t{48}, _x_th_25);
  [[maybe_unused]] const auto _x_th_27 = row8(true, int64_t{48}, _x_th_26);
  [[maybe_unused]] const auto _x_th_28 = al_cons(sexp(al_sym("str-q"), int64_t{6}, int64_t{9}, int64_t{16}), _x_th_27);
  [[maybe_unused]] const auto _x_th_29 = al_cons(sexp(al_sym("str-q"), int64_t{7}, int64_t{31}, int64_t{32}), _x_th_28);
  [[maybe_unused]] const auto _x_th_30 = al_cons(sexp(al_sym("add-r"), int64_t{6}, int64_t{6}, int64_t{8}), _x_th_29);
  [[maybe_unused]] const auto _x_th_31 = al_cons(sexp(al_sym("add-i"), int64_t{9}, int64_t{9}, int64_t{32}), _x_th_30);
  [[maybe_unused]] const auto _x_th_32 = al_cons(sexp(al_sym("movz"), int64_t{13}, int64_t{0}, int64_t{0}), _x_th_31);
  [[maybe_unused]] const auto _x_th_33 = al_cons(sexp(al_sym("lbl"), ".Lr5a_r16c"), _x_th_32);
  [[maybe_unused]] const auto _x_th_34 = al_cons(sexp(al_sym("add-i"), int64_t{14}, int64_t{31}, int64_t{0}), _x_th_33);
  [[maybe_unused]] const auto _x_th_35 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{14}, int64_t{14}, int64_t{13}, int64_t{1}), _x_th_34);
  [[maybe_unused]] const auto _x_th_36 = al_cons(sexp(al_sym("ldr-b"), int64_t{0}, int64_t{14}, int64_t{0}), _x_th_35);
  [[maybe_unused]] const auto _x_th_37 = al_cons(sexp(al_sym("ldr-b"), int64_t{1}, int64_t{14}, int64_t{1}), _x_th_36);
  [[maybe_unused]] const auto _x_th_38 = al_cons(sexp(al_sym("add-r"), int64_t{0}, int64_t{0}, int64_t{1}), _x_th_37);
  [[maybe_unused]] const auto _x_th_39 = al_cons(sexp(al_sym("ldr-b"), int64_t{1}, int64_t{14}, int64_t{32}), _x_th_38);
  [[maybe_unused]] const auto _x_th_40 = al_cons(sexp(al_sym("add-r"), int64_t{0}, int64_t{0}, int64_t{1}), _x_th_39);
  [[maybe_unused]] const auto _x_th_41 = al_cons(sexp(al_sym("ldr-b"), int64_t{1}, int64_t{14}, int64_t{33}), _x_th_40);
  [[maybe_unused]] const auto _x_th_42 = al_cons(sexp(al_sym("add-r"), int64_t{0}, int64_t{0}, int64_t{1}), _x_th_41);
  [[maybe_unused]] const auto _x_th_43 = al_cons(sexp(al_sym("ubfm"), int64_t{1}, int64_t{13}, int64_t{0}, int64_t{0}), _x_th_42);
  [[maybe_unused]] const auto _x_th_44 = al_cons(sexp(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{1}), _x_th_43);
  [[maybe_unused]] const auto _x_th_45 = al_cons(sexp(al_sym("add-r"), int64_t{0}, int64_t{0}, int64_t{1}), _x_th_44);
  [[maybe_unused]] const auto _x_th_46 = al_cons(sexp(al_sym("ubfm"), int64_t{0}, int64_t{0}, int64_t{2}, int64_t{63}), _x_th_45);
  [[maybe_unused]] const auto _x_th_47 = al_cons(sexp(al_sym("str-rb"), int64_t{0}, int64_t{10}, int64_t{13}, int64_t{0}), _x_th_46);
  [[maybe_unused]] const auto _x_th_48 = al_cons(sexp(al_sym("ldr-b"), int64_t{0}, int64_t{14}, int64_t{16}), _x_th_47);
  [[maybe_unused]] const auto _x_th_49 = al_cons(sexp(al_sym("ldr-b"), int64_t{1}, int64_t{14}, int64_t{17}), _x_th_48);
  [[maybe_unused]] const auto _x_th_50 = al_cons(sexp(al_sym("add-r"), int64_t{0}, int64_t{0}, int64_t{1}), _x_th_49);
  [[maybe_unused]] const auto _x_th_51 = al_cons(sexp(al_sym("ldr-b"), int64_t{1}, int64_t{14}, int64_t{48}), _x_th_50);
  [[maybe_unused]] const auto _x_th_52 = al_cons(sexp(al_sym("add-r"), int64_t{0}, int64_t{0}, int64_t{1}), _x_th_51);
  [[maybe_unused]] const auto _x_th_53 = al_cons(sexp(al_sym("ldr-b"), int64_t{1}, int64_t{14}, int64_t{49}), _x_th_52);
  [[maybe_unused]] const auto _x_th_54 = al_cons(sexp(al_sym("add-r"), int64_t{0}, int64_t{0}, int64_t{1}), _x_th_53);
  [[maybe_unused]] const auto _x_th_55 = al_cons(sexp(al_sym("ubfm"), int64_t{1}, int64_t{13}, int64_t{0}, int64_t{0}), _x_th_54);
  [[maybe_unused]] const auto _x_th_56 = al_cons(sexp(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{1}), _x_th_55);
  [[maybe_unused]] const auto _x_th_57 = al_cons(sexp(al_sym("add-r"), int64_t{0}, int64_t{0}, int64_t{1}), _x_th_56);
  [[maybe_unused]] const auto _x_th_58 = al_cons(sexp(al_sym("ubfm"), int64_t{0}, int64_t{0}, int64_t{2}, int64_t{63}), _x_th_57);
  [[maybe_unused]] const auto _x_th_59 = al_cons(sexp(al_sym("str-rb"), int64_t{0}, int64_t{11}, int64_t{13}, int64_t{0}), _x_th_58);
  [[maybe_unused]] const auto _x_th_60 = al_cons(sexp(al_sym("add-i"), int64_t{13}, int64_t{13}, int64_t{1}), _x_th_59);
  [[maybe_unused]] const auto _x_th_61 = al_cons(sexp(al_sym("cmp-i"), int64_t{13}, int64_t{8}), _x_th_60);
  [[maybe_unused]] const auto _x_th_62 = al_cons(sexp(al_sym("bcond"), "lo", ".Lr5a_r16c"), _x_th_61);
  [[maybe_unused]] const auto _x_th_63 = al_cons(sexp(al_sym("add-i"), int64_t{10}, int64_t{10}, int64_t{8}), _x_th_62);
  [[maybe_unused]] const auto _x_th_64 = al_cons(sexp(al_sym("add-i"), int64_t{11}, int64_t{11}, int64_t{8}), _x_th_63);
  [[maybe_unused]] const auto _x_th_65 = al_cons(sexp(al_sym("sub-i"), int64_t{12}, int64_t{12}, int64_t{1}), _x_th_64);
  return al_cons(sexp(al_sym("cbnz"), int64_t{12}, ".Lr5a_r16lp"), _x_th_65);
}

/// Emit direct DC+AC Huffman encoding from zigzag s16[64] at [sp+512..639] + 64-bit nz_mask in x27.
// local
[[nodiscard]] AlVal xa_r5a_jenc_huff(auto acc) {
  const auto a0 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("ubfm"), int64_t{11}, int64_t{27}, int64_t{0}, int64_t{0}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("cbz"), int64_t{11}, ".Lr5a_je_dcz"), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("ldr-h"), int64_t{0}, int64_t{31}, int64_t{512}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("sbfm"), int64_t{0}, int64_t{0}, int64_t{0}, int64_t{15}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("lbl"), ".Lr5a_je_dcz"), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("ldr-x"), int64_t{7}, int64_t{31}, int64_t{1064}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("add-i"), int64_t{11}, int64_t{31}, int64_t{1072}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{11}, int64_t{11}, int64_t{7}, int64_t{3}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("ldr-x"), int64_t{2}, int64_t{11}, int64_t{0}), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("str-x"), int64_t{0}, int64_t{11}, int64_t{0}), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("sub-r"), int64_t{0}, int64_t{0}, int64_t{2}), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("add-i"), int64_t{6}, int64_t{0}, int64_t{1023}), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(sexp(al_sym("cmp-i"), int64_t{6}, int64_t{2046}), _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("bcond"), "hi", ".Lr5a_je_dbig"), _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = al_cons(sexp(al_sym("add-i12"), int64_t{11}, int64_t{21}, int64_t{1}), _x_th_16);
    [[maybe_unused]] const auto _x_th_18 = al_cons(sexp(al_sym("add-i"), int64_t{11}, int64_t{11}, int64_t{2052}), _x_th_17);
    [[maybe_unused]] const auto _x_th_19 = al_cons(sexp(al_sym("ldr-rw"), int64_t{2}, int64_t{11}, int64_t{6}, int64_t{1}), _x_th_18);
    [[maybe_unused]] const auto _x_th_20 = al_cons(sexp(al_sym("ubfm"), int64_t{1}, int64_t{2}, int64_t{16}, int64_t{31}), _x_th_19);
    [[maybe_unused]] const auto _x_th_21 = al_cons(sexp(al_sym("ubfm"), int64_t{2}, int64_t{2}, int64_t{0}, int64_t{15}), _x_th_20);
    [[maybe_unused]] const auto _x_th_22 = al_cons(sexp(al_sym("b"), ".Lr5a_je_dem"), _x_th_21);
    [[maybe_unused]] const auto _x_th_23 = al_cons(sexp(al_sym("lbl"), ".Lr5a_je_dbig"), _x_th_22);
    [[maybe_unused]] const auto _x_th_24 = al_cons(sexp(al_sym("add-i"), int64_t{6}, int64_t{0}, int64_t{2047}), _x_th_23);
    [[maybe_unused]] const auto _x_th_25 = al_cons(sexp(al_sym("cmp-i"), int64_t{6}, int64_t{4094}), _x_th_24);
    [[maybe_unused]] const auto _x_th_26 = al_cons(sexp(al_sym("bcond"), "hi", ".Lr5a_je_err"), _x_th_25);
    [[maybe_unused]] const auto _x_th_27 = al_cons(sexp(al_sym("movz"), int64_t{1}, int64_t{11}, int64_t{0}), _x_th_26);
    [[maybe_unused]] const auto _x_th_28 = al_cons(sexp(al_sym("sbfm"), int64_t{6}, int64_t{0}, int64_t{63}, int64_t{63}), _x_th_27);
    [[maybe_unused]] const auto _x_th_29 = al_cons(sexp(al_sym("add-r"), int64_t{2}, int64_t{0}, int64_t{6}), _x_th_28);
    [[maybe_unused]] const auto _x_th_30 = al_cons(sexp(al_sym("ubfm"), int64_t{2}, int64_t{2}, int64_t{0}, int64_t{10}), _x_th_29);
    [[maybe_unused]] const auto _x_th_31 = al_cons(sexp(al_sym("lbl"), ".Lr5a_je_dem"), _x_th_30);
    [[maybe_unused]] const auto _x_th_32 = al_cons(sexp(al_sym("movz"), int64_t{11}, int64_t{0}, int64_t{0}), _x_th_31);
    [[maybe_unused]] const auto _x_th_33 = al_cons(sexp(al_sym("cbz"), int64_t{7}, ".Lr5a_je_db0"), _x_th_32);
    [[maybe_unused]] const auto _x_th_34 = al_cons(sexp(al_sym("movz"), int64_t{11}, int64_t{16}, int64_t{0}), _x_th_33);
    [[maybe_unused]] const auto _x_th_35 = al_cons(sexp(al_sym("lbl"), ".Lr5a_je_db0"), _x_th_34);
    [[maybe_unused]] const auto _x_th_36 = al_cons(sexp(al_sym("add-r"), int64_t{11}, int64_t{11}, int64_t{1}), _x_th_35);
    [[maybe_unused]] const auto _x_th_37 = al_cons(sexp(al_sym("add-i"), int64_t{6}, int64_t{21}, int64_t{1792}), _x_th_36);
    [[maybe_unused]] const auto _x_th_38 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{6}, int64_t{6}, int64_t{11}, int64_t{3}), _x_th_37);
    [[maybe_unused]] const auto _x_th_39 = al_cons(sexp(al_sym("ldr-w"), int64_t{0}, int64_t{6}, int64_t{0}), _x_th_38);
    [[maybe_unused]] const auto _x_th_40 = al_cons(sexp(al_sym("ldr-w"), int64_t{1}, int64_t{6}, int64_t{4}), _x_th_39);
    [[maybe_unused]] const auto _x_th_41 = al_cons(sexp(al_sym("orr-r"), int64_t{0}, int64_t{0}, int64_t{2}), _x_th_40);
    return al_cons(sexp(al_sym("mov-rr"), int64_t{15}, int64_t{0}), _x_th_41);
  }();
  const auto a1 = xa_r5a_jenc_put64(".Lr5a_jedc", a0);
  const auto a2 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a1;
    [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("ldr-x"), int64_t{7}, int64_t{31}, int64_t{1064}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("add-i12"), int64_t{10}, int64_t{21}, int64_t{3}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("add-i"), int64_t{10}, int64_t{10}, int64_t{2048}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("cbz"), int64_t{7}, ".Lr5a_je_ab0"), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("add-i"), int64_t{10}, int64_t{10}, int64_t{2048}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("lbl"), ".Lr5a_je_ab0"), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("add-i12"), int64_t{12}, int64_t{21}, int64_t{2}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("add-i"), int64_t{12}, int64_t{12}, int64_t{2048}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("ubfm"), int64_t{27}, int64_t{27}, int64_t{1}, int64_t{63}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("movz"), int64_t{13}, int64_t{0}, int64_t{0}), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("cbz"), int64_t{27}, ".Lr5a_je_aend"), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("lbl"), ".Lr5a_je_alp"), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("raw-u32"), int64_t{3670016872LL}), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(sexp(al_sym("raw-u32"), int64_t{3670020360LL}), _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("sub-i"), int64_t{11}, int64_t{27}, int64_t{1}), _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = al_cons(sexp(al_sym("and-r"), int64_t{27}, int64_t{27}, int64_t{11}), _x_th_16);
    [[maybe_unused]] const auto _x_th_18 = al_cons(sexp(al_sym("sub-r"), int64_t{9}, int64_t{8}, int64_t{13}), _x_th_17);
    [[maybe_unused]] const auto _x_th_19 = al_cons(sexp(al_sym("add-i"), int64_t{13}, int64_t{8}, int64_t{1}), _x_th_18);
    [[maybe_unused]] const auto _x_th_20 = al_cons(sexp(al_sym("add-i"), int64_t{11}, int64_t{31}, int64_t{514}), _x_th_19);
    [[maybe_unused]] const auto _x_th_21 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{11}, int64_t{11}, int64_t{8}, int64_t{1}), _x_th_20);
    [[maybe_unused]] const auto _x_th_22 = al_cons(sexp(al_sym("ldr-h"), int64_t{14}, int64_t{11}, int64_t{0}), _x_th_21);
    [[maybe_unused]] const auto _x_th_23 = al_cons(sexp(al_sym("sbfm"), int64_t{14}, int64_t{14}, int64_t{0}, int64_t{15}), _x_th_22);
    [[maybe_unused]] const auto _x_th_24 = al_cons(sexp(al_sym("lbl"), ".Lr5a_je_zrl"), _x_th_23);
    [[maybe_unused]] const auto _x_th_25 = al_cons(sexp(al_sym("cmp-i"), int64_t{9}, int64_t{16}), _x_th_24);
    [[maybe_unused]] const auto _x_th_26 = al_cons(sexp(al_sym("bcond"), "lo", ".Lr5a_je_asym"), _x_th_25);
    [[maybe_unused]] const auto _x_th_27 = al_cons(sexp(al_sym("sub-i"), int64_t{9}, int64_t{9}, int64_t{16}), _x_th_26);
    [[maybe_unused]] const auto _x_th_28 = al_cons(sexp(al_sym("ldr-w"), int64_t{0}, int64_t{10}, int64_t{1920}), _x_th_27);
    [[maybe_unused]] const auto _x_th_29 = al_cons(sexp(al_sym("ldr-w"), int64_t{1}, int64_t{10}, int64_t{1924}), _x_th_28);
    return al_cons(sexp(al_sym("mov-rr"), int64_t{15}, int64_t{0}), _x_th_29);
  }();
  const auto a3 = xa_r5a_jenc_put64(".Lr5a_jezr", a2);
  const auto a4 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a3;
    [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("b"), ".Lr5a_je_zrl"), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("lbl"), ".Lr5a_je_asym"), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("add-i"), int64_t{6}, int64_t{14}, int64_t{1023}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("cmp-i"), int64_t{6}, int64_t{2046}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("bcond"), "hi", ".Lr5a_je_err"), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{11}, int64_t{12}, int64_t{14}, int64_t{2}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("ldr-w"), int64_t{2}, int64_t{11}, int64_t{0}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("ubfm"), int64_t{1}, int64_t{2}, int64_t{16}, int64_t{31}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("ubfm"), int64_t{2}, int64_t{2}, int64_t{0}, int64_t{15}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("orr-r-lsl"), int64_t{11}, int64_t{1}, int64_t{9}, int64_t{4}), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{11}, int64_t{10}, int64_t{11}, int64_t{3}), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("ldr-w"), int64_t{0}, int64_t{11}, int64_t{0}), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("ldr-w"), int64_t{1}, int64_t{11}, int64_t{4}), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(sexp(al_sym("orr-r"), int64_t{0}, int64_t{0}, int64_t{2}), _x_th_14);
    return al_cons(sexp(al_sym("mov-rr"), int64_t{15}, int64_t{0}), _x_th_15);
  }();
  const auto a5 = xa_r5a_jenc_put64(".Lr5a_jeac", a4);
  const auto a6 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a5;
    [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("cbnz"), int64_t{27}, ".Lr5a_je_alp"), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("lbl"), ".Lr5a_je_aend"), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("cmp-i"), int64_t{13}, int64_t{63}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("bcond"), "ge", ".Lr5a_je_bdn"), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("ldr-w"), int64_t{0}, int64_t{10}, int64_t{0}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("ldr-w"), int64_t{1}, int64_t{10}, int64_t{4}), _x_th_6);
    return al_cons(sexp(al_sym("mov-rr"), int64_t{15}, int64_t{0}), _x_th_7);
  }();
  return xa_r5a_jenc_put64(".Lr5a_jeeb", a6);
}

/// Emit AArch64 NEON `flt 15 mode=0/1/11` fused JPEG fast encoder (RGB24->Y420 + NEON FDCT + Quant + Direct Huffman!).
/// Entry: x1=dp(out), x2=rp(raw), x3=pp(etab 18432B), x4=nmcu, x5=mode(0/1/11), x15=fbm>>12 (bits 4..27=stride).
// local
[[nodiscard]] AlVal xa_r5a_jenc_row_onto(auto acc) {
  const auto a0 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("lbl"), ".Lr5a_jenc_row"), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{1216}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("str-x"), int64_t{19}, int64_t{31}, int64_t{1120}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("str-x"), int64_t{20}, int64_t{31}, int64_t{1128}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("str-x"), int64_t{21}, int64_t{31}, int64_t{1136}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("str-x"), int64_t{22}, int64_t{31}, int64_t{1144}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("str-x"), int64_t{23}, int64_t{31}, int64_t{1152}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("str-x"), int64_t{24}, int64_t{31}, int64_t{1160}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("str-x"), int64_t{25}, int64_t{31}, int64_t{1168}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("str-x"), int64_t{26}, int64_t{31}, int64_t{1176}), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("str-x"), int64_t{27}, int64_t{31}, int64_t{1184}), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("mov-rr"), int64_t{19}, int64_t{1}), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("mov-rr"), int64_t{20}, int64_t{2}), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(sexp(al_sym("mov-rr"), int64_t{21}, int64_t{3}), _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("str-x"), int64_t{5}, int64_t{31}, int64_t{1024}), _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = al_cons(sexp(al_sym("ubfm"), int64_t{0}, int64_t{15}, int64_t{4}, int64_t{27}), _x_th_16);
    [[maybe_unused]] const auto _x_th_18 = al_cons(sexp(al_sym("str-x"), int64_t{0}, int64_t{31}, int64_t{1032}), _x_th_17);
    [[maybe_unused]] const auto _x_th_19 = al_cons(sexp(al_sym("str-x"), int64_t{4}, int64_t{31}, int64_t{1040}), _x_th_18);
    [[maybe_unused]] const auto _x_th_20 = al_cons(sexp(al_sym("ldr-w"), int64_t{22}, int64_t{19}, int64_t{0}), _x_th_19);
    [[maybe_unused]] const auto _x_th_21 = al_cons(sexp(al_sym("add-r"), int64_t{22}, int64_t{19}, int64_t{22}), _x_th_20);
    [[maybe_unused]] const auto _x_th_22 = al_cons(sexp(al_sym("ldr-w"), int64_t{23}, int64_t{19}, int64_t{4}), _x_th_21);
    [[maybe_unused]] const auto _x_th_23 = al_cons(sexp(al_sym("add-r"), int64_t{23}, int64_t{19}, int64_t{23}), _x_th_22);
    [[maybe_unused]] const auto _x_th_24 = al_cons(sexp(al_sym("sub-i"), int64_t{23}, int64_t{23}, int64_t{3072}), _x_th_23);
    [[maybe_unused]] const auto _x_th_25 = al_cons(sexp(al_sym("ldur-x"), int64_t{24}, int64_t{19}, int64_t{12}), _x_th_24);
    [[maybe_unused]] const auto _x_th_26 = al_cons(sexp(al_sym("ldr-w"), int64_t{25}, int64_t{19}, int64_t{20}), _x_th_25);
    [[maybe_unused]] const auto _x_th_27 = al_cons(sexp(al_sym("ldr-w"), int64_t{0}, int64_t{19}, int64_t{28}), _x_th_26);
    [[maybe_unused]] const auto _x_th_28 = al_cons(sexp(al_sym("sub-i"), int64_t{0}, int64_t{0}, int64_t{2048}), _x_th_27);
    [[maybe_unused]] const auto _x_th_29 = al_cons(sexp(al_sym("str-x"), int64_t{0}, int64_t{31}, int64_t{1072}), _x_th_28);
    [[maybe_unused]] const auto _x_th_30 = al_cons(sexp(al_sym("ldr-w"), int64_t{0}, int64_t{19}, int64_t{32}), _x_th_29);
    [[maybe_unused]] const auto _x_th_31 = al_cons(sexp(al_sym("sub-i"), int64_t{0}, int64_t{0}, int64_t{2048}), _x_th_30);
    [[maybe_unused]] const auto _x_th_32 = al_cons(sexp(al_sym("str-x"), int64_t{0}, int64_t{31}, int64_t{1080}), _x_th_31);
    [[maybe_unused]] const auto _x_th_33 = al_cons(sexp(al_sym("ldr-w"), int64_t{0}, int64_t{19}, int64_t{36}), _x_th_32);
    [[maybe_unused]] const auto _x_th_34 = al_cons(sexp(al_sym("sub-i"), int64_t{0}, int64_t{0}, int64_t{2048}), _x_th_33);
    [[maybe_unused]] const auto _x_th_35 = al_cons(sexp(al_sym("str-x"), int64_t{0}, int64_t{31}, int64_t{1088}), _x_th_34);
    [[maybe_unused]] const auto _x_th_36 = al_cons(sexp(al_sym("movz"), int64_t{26}, int64_t{0}, int64_t{0}), _x_th_35);
    [[maybe_unused]] const auto _x_th_37 = al_cons(sexp(al_sym("lbl"), ".Lr5a_jem_lp"), _x_th_36);
    [[maybe_unused]] const auto _x_th_38 = al_cons(sexp(al_sym("ldr-x"), int64_t{0}, int64_t{31}, int64_t{1040}), _x_th_37);
    [[maybe_unused]] const auto _x_th_39 = al_cons(sexp(al_sym("cmp-r"), int64_t{26}, int64_t{0}), _x_th_38);
    [[maybe_unused]] const auto _x_th_40 = al_cons(sexp(al_sym("bcond"), "hs", ".Lr5a_je_dn"), _x_th_39);
    [[maybe_unused]] const auto _x_th_41 = al_cons(sexp(al_sym("cmp-r"), int64_t{22}, int64_t{23}), _x_th_40);
    [[maybe_unused]] const auto _x_th_42 = al_cons(sexp(al_sym("bcond"), "hi", ".Lr5a_je_dn"), _x_th_41);
    [[maybe_unused]] const auto _x_th_43 = al_cons(sexp(al_sym("ldr-x"), int64_t{0}, int64_t{31}, int64_t{1024}), _x_th_42);
    [[maybe_unused]] const auto _x_th_44 = al_cons(sexp(al_sym("cmp-i"), int64_t{0}, int64_t{11}), _x_th_43);
    return al_cons(sexp(al_sym("bcond"), "ne", ".Lr5a_je_nrgb"), _x_th_44);
  }();
  const auto a1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = xa_r5a_jenc_rgb16(a0);
    [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("lbl"), ".Lr5a_je_nrgb"), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("str-x"), int64_t{0}, int64_t{31}, int64_t{1056}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("lbl"), ".Lr5a_jeb_lp"), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("ldr-x"), int64_t{5}, int64_t{31}, int64_t{1024}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("ldr-x"), int64_t{7}, int64_t{31}, int64_t{1056}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("cbnz"), int64_t{5}, ".Lr5a_jeb_y4"), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{6}, int64_t{20}, int64_t{26}, int64_t{3}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("ldr-x"), int64_t{8}, int64_t{31}, int64_t{1032}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("str-x"), int64_t{0}, int64_t{31}, int64_t{1064}), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("b"), ".Lr5a_jeb_ld"), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("lbl"), ".Lr5a_jeb_y4"), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(sexp(al_sym("cmp-i"), int64_t{5}, int64_t{11}), _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("bcond"), "eq", ".Lr5a_jeb_r16"), _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = al_cons(sexp(al_sym("ldr-x"), int64_t{8}, int64_t{31}, int64_t{1032}), _x_th_16);
    [[maybe_unused]] const auto _x_th_18 = al_cons(sexp(al_sym("cmp-i"), int64_t{7}, int64_t{4}), _x_th_17);
    [[maybe_unused]] const auto _x_th_19 = al_cons(sexp(al_sym("bcond"), "hs", ".Lr5a_jeb_s1c"), _x_th_18);
    [[maybe_unused]] const auto _x_th_20 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{6}, int64_t{20}, int64_t{26}, int64_t{4}), _x_th_19);
    [[maybe_unused]] const auto _x_th_21 = al_cons(sexp(al_sym("ubfm"), int64_t{0}, int64_t{7}, int64_t{0}, int64_t{0}), _x_th_20);
    [[maybe_unused]] const auto _x_th_22 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{6}, int64_t{6}, int64_t{0}, int64_t{3}), _x_th_21);
    [[maybe_unused]] const auto _x_th_23 = al_cons(sexp(al_sym("cmp-i"), int64_t{7}, int64_t{2}), _x_th_22);
    [[maybe_unused]] const auto _x_th_24 = al_cons(sexp(al_sym("bcond"), "lo", ".Lr5a_jeb_s1y"), _x_th_23);
    [[maybe_unused]] const auto _x_th_25 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{6}, int64_t{6}, int64_t{8}, int64_t{3}), _x_th_24);
    [[maybe_unused]] const auto _x_th_26 = al_cons(sexp(al_sym("lbl"), ".Lr5a_jeb_s1y"), _x_th_25);
    [[maybe_unused]] const auto _x_th_27 = al_cons(sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}), _x_th_26);
    [[maybe_unused]] const auto _x_th_28 = al_cons(sexp(al_sym("str-x"), int64_t{0}, int64_t{31}, int64_t{1064}), _x_th_27);
    [[maybe_unused]] const auto _x_th_29 = al_cons(sexp(al_sym("b"), ".Lr5a_jeb_ld"), _x_th_28);
    [[maybe_unused]] const auto _x_th_30 = al_cons(sexp(al_sym("lbl"), ".Lr5a_jeb_s1c"), _x_th_29);
    [[maybe_unused]] const auto _x_th_31 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{6}, int64_t{20}, int64_t{26}, int64_t{3}), _x_th_30);
    [[maybe_unused]] const auto _x_th_32 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{6}, int64_t{6}, int64_t{8}, int64_t{4}), _x_th_31);
    [[maybe_unused]] const auto _x_th_33 = al_cons(sexp(al_sym("cmp-i"), int64_t{7}, int64_t{4}), _x_th_32);
    [[maybe_unused]] const auto _x_th_34 = al_cons(sexp(al_sym("bcond"), "eq", ".Lr5a_jeb_s1cb"), _x_th_33);
    [[maybe_unused]] const auto _x_th_35 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{6}, int64_t{6}, int64_t{8}, int64_t{2}), _x_th_34);
    [[maybe_unused]] const auto _x_th_36 = al_cons(sexp(al_sym("lbl"), ".Lr5a_jeb_s1cb"), _x_th_35);
    [[maybe_unused]] const auto _x_th_37 = al_cons(sexp(al_sym("ubfm"), int64_t{8}, int64_t{8}, int64_t{1}, int64_t{63}), _x_th_36);
    [[maybe_unused]] const auto _x_th_38 = al_cons(sexp(al_sym("sub-i"), int64_t{0}, int64_t{7}, int64_t{3}), _x_th_37);
    [[maybe_unused]] const auto _x_th_39 = al_cons(sexp(al_sym("str-x"), int64_t{0}, int64_t{31}, int64_t{1064}), _x_th_38);
    [[maybe_unused]] const auto _x_th_40 = al_cons(sexp(al_sym("b"), ".Lr5a_jeb_ld"), _x_th_39);
    [[maybe_unused]] const auto _x_th_41 = al_cons(sexp(al_sym("lbl"), ".Lr5a_jeb_r16"), _x_th_40);
    [[maybe_unused]] const auto _x_th_42 = al_cons(sexp(al_sym("cmp-i"), int64_t{7}, int64_t{4}), _x_th_41);
    [[maybe_unused]] const auto _x_th_43 = al_cons(sexp(al_sym("bcond"), "hs", ".Lr5a_jeb_r16c"), _x_th_42);
    [[maybe_unused]] const auto _x_th_44 = al_cons(sexp(al_sym("add-i"), int64_t{6}, int64_t{31}, int64_t{640}), _x_th_43);
    [[maybe_unused]] const auto _x_th_45 = al_cons(sexp(al_sym("ubfm"), int64_t{0}, int64_t{7}, int64_t{0}, int64_t{0}), _x_th_44);
    [[maybe_unused]] const auto _x_th_46 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{6}, int64_t{6}, int64_t{0}, int64_t{3}), _x_th_45);
    [[maybe_unused]] const auto _x_th_47 = al_cons(sexp(al_sym("cmp-i"), int64_t{7}, int64_t{2}), _x_th_46);
    [[maybe_unused]] const auto _x_th_48 = al_cons(sexp(al_sym("bcond"), "lo", ".Lr5a_jeb_r16y"), _x_th_47);
    [[maybe_unused]] const auto _x_th_49 = al_cons(sexp(al_sym("add-i"), int64_t{6}, int64_t{6}, int64_t{128}), _x_th_48);
    [[maybe_unused]] const auto _x_th_50 = al_cons(sexp(al_sym("lbl"), ".Lr5a_jeb_r16y"), _x_th_49);
    [[maybe_unused]] const auto _x_th_51 = al_cons(sexp(al_sym("movz"), int64_t{8}, int64_t{16}, int64_t{0}), _x_th_50);
    [[maybe_unused]] const auto _x_th_52 = al_cons(sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}), _x_th_51);
    [[maybe_unused]] const auto _x_th_53 = al_cons(sexp(al_sym("str-x"), int64_t{0}, int64_t{31}, int64_t{1064}), _x_th_52);
    [[maybe_unused]] const auto _x_th_54 = al_cons(sexp(al_sym("b"), ".Lr5a_jeb_ld"), _x_th_53);
    [[maybe_unused]] const auto _x_th_55 = al_cons(sexp(al_sym("lbl"), ".Lr5a_jeb_r16c"), _x_th_54);
    [[maybe_unused]] const auto _x_th_56 = al_cons(sexp(al_sym("add-i"), int64_t{6}, int64_t{31}, int64_t{896}), _x_th_55);
    [[maybe_unused]] const auto _x_th_57 = al_cons(sexp(al_sym("cmp-i"), int64_t{7}, int64_t{4}), _x_th_56);
    [[maybe_unused]] const auto _x_th_58 = al_cons(sexp(al_sym("bcond"), "eq", ".Lr5a_jeb_r16cb"), _x_th_57);
    [[maybe_unused]] const auto _x_th_59 = al_cons(sexp(al_sym("add-i"), int64_t{6}, int64_t{6}, int64_t{64}), _x_th_58);
    [[maybe_unused]] const auto _x_th_60 = al_cons(sexp(al_sym("lbl"), ".Lr5a_jeb_r16cb"), _x_th_59);
    [[maybe_unused]] const auto _x_th_61 = al_cons(sexp(al_sym("movz"), int64_t{8}, int64_t{8}, int64_t{0}), _x_th_60);
    [[maybe_unused]] const auto _x_th_62 = al_cons(sexp(al_sym("sub-i"), int64_t{0}, int64_t{7}, int64_t{3}), _x_th_61);
    [[maybe_unused]] const auto _x_th_63 = al_cons(sexp(al_sym("str-x"), int64_t{0}, int64_t{31}, int64_t{1064}), _x_th_62);
    [[maybe_unused]] const auto _x_th_64 = al_cons(sexp(al_sym("lbl"), ".Lr5a_jeb_ld"), _x_th_63);
    [[maybe_unused]] const auto _x_th_65 = al_cons(sexp(al_sym("movz"), int64_t{10}, int64_t{0}, int64_t{0}), _x_th_64);
    [[maybe_unused]] const auto _x_th_66 = al_cons(sexp(al_sym("lbl"), ".Lr5a_jeld_r"), _x_th_65);
    [[maybe_unused]] const auto _x_th_67 = al_cons(sexp(al_sym("movz"), int64_t{11}, int64_t{0}, int64_t{0}), _x_th_66);
    [[maybe_unused]] const auto _x_th_68 = al_cons(sexp(al_sym("lbl"), ".Lr5a_jeld_c"), _x_th_67);
    [[maybe_unused]] const auto _x_th_69 = al_cons(sexp(al_sym("ldr-rb"), int64_t{0}, int64_t{6}, int64_t{11}, int64_t{0}), _x_th_68);
    [[maybe_unused]] const auto _x_th_70 = al_cons(sexp(al_sym("sub-i"), int64_t{0}, int64_t{0}, int64_t{128}), _x_th_69);
    [[maybe_unused]] const auto _x_th_71 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{9}, int64_t{10}, int64_t{11}, int64_t{3}), _x_th_70);
    [[maybe_unused]] const auto _x_th_72 = al_cons(sexp(al_sym("add-i"), int64_t{12}, int64_t{31}, int64_t{256}), _x_th_71);
    [[maybe_unused]] const auto _x_th_73 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{12}, int64_t{12}, int64_t{9}, int64_t{2}), _x_th_72);
    [[maybe_unused]] const auto _x_th_74 = al_cons(sexp(al_sym("str-w"), int64_t{0}, int64_t{12}, int64_t{0}), _x_th_73);
    [[maybe_unused]] const auto _x_th_75 = al_cons(sexp(al_sym("add-i"), int64_t{11}, int64_t{11}, int64_t{1}), _x_th_74);
    [[maybe_unused]] const auto _x_th_76 = al_cons(sexp(al_sym("cmp-i"), int64_t{11}, int64_t{8}), _x_th_75);
    [[maybe_unused]] const auto _x_th_77 = al_cons(sexp(al_sym("bcond"), "lo", ".Lr5a_jeld_c"), _x_th_76);
    [[maybe_unused]] const auto _x_th_78 = al_cons(sexp(al_sym("add-r"), int64_t{6}, int64_t{6}, int64_t{8}), _x_th_77);
    [[maybe_unused]] const auto _x_th_79 = al_cons(sexp(al_sym("add-i"), int64_t{10}, int64_t{10}, int64_t{1}), _x_th_78);
    [[maybe_unused]] const auto _x_th_80 = al_cons(sexp(al_sym("cmp-i"), int64_t{10}, int64_t{8}), _x_th_79);
    return al_cons(sexp(al_sym("bcond"), "lo", ".Lr5a_jeld_r"), _x_th_80);
  }();
  const auto a2 = xa_r5a_fdct_pass_onto(a1, ".Lr5a_jfp1", int64_t{256}, int64_t{0}, nullptr);
  const auto a3 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a2;
    [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("movz"), int64_t{6}, int64_t{0}, int64_t{0}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("lbl"), ".Lr5a_jftr"), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("ubfm"), int64_t{7}, int64_t{6}, int64_t{3}, int64_t{5}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("ubfm"), int64_t{8}, int64_t{6}, int64_t{0}, int64_t{2}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("add-i"), int64_t{10}, int64_t{31}, int64_t{0}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{10}, int64_t{10}, int64_t{6}, int64_t{2}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("ldr-w"), int64_t{11}, int64_t{10}, int64_t{0}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{12}, int64_t{7}, int64_t{8}, int64_t{3}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("add-i"), int64_t{10}, int64_t{31}, int64_t{256}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{10}, int64_t{10}, int64_t{12}, int64_t{2}), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("str-w"), int64_t{11}, int64_t{10}, int64_t{0}), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("add-i"), int64_t{6}, int64_t{6}, int64_t{1}), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("cmp-i"), int64_t{6}, int64_t{64}), _x_th_13);
    return al_cons(sexp(al_sym("bcond"), "lo", ".Lr5a_jftr"), _x_th_14);
  }();
  const auto a4 = xa_r5a_fdct_pass_onto(a3, ".Lr5a_jfp2", int64_t{256}, int64_t{0}, true);
  const auto a5 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a4;
    [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("ldr-x"), int64_t{0}, int64_t{31}, int64_t{1064}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("mov-rr"), int64_t{10}, int64_t{21}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("cbz"), int64_t{0}, ".Lr5a_jeq_y"), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("add-i"), int64_t{10}, int64_t{10}, int64_t{384}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("lbl"), ".Lr5a_jeq_y"), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("movz"), int64_t{27}, int64_t{0}, int64_t{0}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("movz"), int64_t{6}, int64_t{0}, int64_t{0}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("lbl"), ".Lr5a_jeq_lp"), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("add-i"), int64_t{11}, int64_t{31}, int64_t{0}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{11}, int64_t{11}, int64_t{6}, int64_t{2}), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("ldr-w"), int64_t{0}, int64_t{11}, int64_t{0}), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("sbfm"), int64_t{0}, int64_t{0}, int64_t{0}, int64_t{31}), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("movz"), int64_t{12}, int64_t{0}, int64_t{0}), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(sexp(al_sym("cmp-i"), int64_t{0}, int64_t{0}), _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("bcond"), "ge", ".Lr5a_jeq_p"), _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = al_cons(sexp(al_sym("sub-r"), int64_t{0}, int64_t{31}, int64_t{0}), _x_th_16);
    [[maybe_unused]] const auto _x_th_18 = al_cons(sexp(al_sym("movz"), int64_t{12}, int64_t{1}, int64_t{0}), _x_th_17);
    [[maybe_unused]] const auto _x_th_19 = al_cons(sexp(al_sym("lbl"), ".Lr5a_jeq_p"), _x_th_18);
    [[maybe_unused]] const auto _x_th_20 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{11}, int64_t{10}, int64_t{6}, int64_t{1}), _x_th_19);
    [[maybe_unused]] const auto _x_th_21 = al_cons(sexp(al_sym("ldr-h"), int64_t{1}, int64_t{11}, int64_t{0}), _x_th_20);
    [[maybe_unused]] const auto _x_th_22 = al_cons(sexp(al_sym("ldr-h"), int64_t{2}, int64_t{11}, int64_t{128}), _x_th_21);
    [[maybe_unused]] const auto _x_th_23 = al_cons(sexp(al_sym("ldr-h"), int64_t{13}, int64_t{11}, int64_t{256}), _x_th_22);
    [[maybe_unused]] const auto _x_th_24 = al_cons(sexp(al_sym("add-r"), int64_t{0}, int64_t{0}, int64_t{1}), _x_th_23);
    [[maybe_unused]] const auto _x_th_25 = al_cons(sexp(al_sym("ubfm"), int64_t{0}, int64_t{0}, int64_t{1}, int64_t{63}), _x_th_24);
    [[maybe_unused]] const auto _x_th_26 = al_cons(sexp(al_sym("mul"), int64_t{0}, int64_t{0}, int64_t{2}), _x_th_25);
    [[maybe_unused]] const auto _x_th_27 = al_cons(sexp(al_sym("ubfm"), int64_t{0}, int64_t{0}, int64_t{16}, int64_t{63}), _x_th_26);
    [[maybe_unused]] const auto _x_th_28 = al_cons(sexp(al_sym("mul"), int64_t{0}, int64_t{0}, int64_t{13}), _x_th_27);
    [[maybe_unused]] const auto _x_th_29 = al_cons(sexp(al_sym("ubfm"), int64_t{0}, int64_t{0}, int64_t{16}, int64_t{63}), _x_th_28);
    [[maybe_unused]] const auto _x_th_30 = al_cons(sexp(al_sym("cbz"), int64_t{0}, ".Lr5a_jeq_nx"), _x_th_29);
    [[maybe_unused]] const auto _x_th_31 = al_cons(sexp(al_sym("cbz"), int64_t{12}, ".Lr5a_jeq_st"), _x_th_30);
    [[maybe_unused]] const auto _x_th_32 = al_cons(sexp(al_sym("sub-r"), int64_t{0}, int64_t{31}, int64_t{0}), _x_th_31);
    [[maybe_unused]] const auto _x_th_33 = al_cons(sexp(al_sym("lbl"), ".Lr5a_jeq_st"), _x_th_32);
    [[maybe_unused]] const auto _x_th_34 = al_cons(sexp(al_sym("add-i"), int64_t{11}, int64_t{21}, int64_t{1600}), _x_th_33);
    [[maybe_unused]] const auto _x_th_35 = al_cons(sexp(al_sym("ldr-rb"), int64_t{14}, int64_t{11}, int64_t{6}, int64_t{0}), _x_th_34);
    [[maybe_unused]] const auto _x_th_36 = al_cons(sexp(al_sym("add-i"), int64_t{11}, int64_t{31}, int64_t{512}), _x_th_35);
    [[maybe_unused]] const auto _x_th_37 = al_cons(sexp(al_sym("add-r-lsl"), int64_t{11}, int64_t{11}, int64_t{14}, int64_t{1}), _x_th_36);
    [[maybe_unused]] const auto _x_th_38 = al_cons(sexp(al_sym("str-h"), int64_t{0}, int64_t{11}, int64_t{0}), _x_th_37);
    [[maybe_unused]] const auto _x_th_39 = al_cons(sexp(al_sym("movz"), int64_t{15}, int64_t{1}, int64_t{0}), _x_th_38);
    [[maybe_unused]] const auto _x_th_40 = al_cons(sexp(al_sym("lslv"), int64_t{15}, int64_t{15}, int64_t{14}), _x_th_39);
    [[maybe_unused]] const auto _x_th_41 = al_cons(sexp(al_sym("orr-r"), int64_t{27}, int64_t{27}, int64_t{15}), _x_th_40);
    [[maybe_unused]] const auto _x_th_42 = al_cons(sexp(al_sym("lbl"), ".Lr5a_jeq_nx"), _x_th_41);
    [[maybe_unused]] const auto _x_th_43 = al_cons(sexp(al_sym("add-i"), int64_t{6}, int64_t{6}, int64_t{1}), _x_th_42);
    [[maybe_unused]] const auto _x_th_44 = al_cons(sexp(al_sym("cmp-i"), int64_t{6}, int64_t{64}), _x_th_43);
    return al_cons(sexp(al_sym("bcond"), "lo", ".Lr5a_jeq_lp"), _x_th_44);
  }();
  const auto a6 = xa_r5a_jenc_huff(a5);
  [[maybe_unused]] const auto _x_th_1 = a6;
  [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("lbl"), ".Lr5a_je_bdn"), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("ldr-x"), int64_t{5}, int64_t{31}, int64_t{1024}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("cbz"), int64_t{5}, ".Lr5a_jem_nx"), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("ldr-x"), int64_t{7}, int64_t{31}, int64_t{1056}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("add-i"), int64_t{7}, int64_t{7}, int64_t{1}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("str-x"), int64_t{7}, int64_t{31}, int64_t{1056}), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("cmp-i"), int64_t{7}, int64_t{6}), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("bcond"), "lo", ".Lr5a_jeb_lp"), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("lbl"), ".Lr5a_jem_nx"), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("add-i"), int64_t{26}, int64_t{26}, int64_t{1}), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("b"), ".Lr5a_jem_lp"), _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("lbl"), ".Lr5a_je_err"), _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("movz"), int64_t{0}, int64_t{2}, int64_t{0}), _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = al_cons(sexp(al_sym("str-w"), int64_t{0}, int64_t{19}, int64_t{24}), _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("lbl"), ".Lr5a_je_dn"), _x_th_15);
  [[maybe_unused]] const auto _x_th_17 = al_cons(sexp(al_sym("cmp-i"), int64_t{25}, int64_t{8}), _x_th_16);
  [[maybe_unused]] const auto _x_th_18 = al_cons(sexp(al_sym("bcond"), "lo", ".Lr5a_je_st"), _x_th_17);
  [[maybe_unused]] const auto _x_th_19 = al_cons(sexp(al_sym("sub-i"), int64_t{25}, int64_t{25}, int64_t{8}), _x_th_18);
  [[maybe_unused]] const auto _x_th_20 = al_cons(sexp(al_sym("lsrv"), int64_t{0}, int64_t{24}, int64_t{25}), _x_th_19);
  [[maybe_unused]] const auto _x_th_21 = al_cons(sexp(al_sym("ubfm"), int64_t{0}, int64_t{0}, int64_t{0}, int64_t{7}), _x_th_20);
  [[maybe_unused]] const auto _x_th_22 = al_cons(sexp(al_sym("str-b"), int64_t{0}, int64_t{22}, int64_t{0}), _x_th_21);
  [[maybe_unused]] const auto _x_th_23 = al_cons(sexp(al_sym("add-i"), int64_t{22}, int64_t{22}, int64_t{1}), _x_th_22);
  [[maybe_unused]] const auto _x_th_24 = al_cons(sexp(al_sym("cmp-i"), int64_t{0}, int64_t{255}), _x_th_23);
  [[maybe_unused]] const auto _x_th_25 = al_cons(sexp(al_sym("bcond"), "ne", ".Lr5a_je_dn"), _x_th_24);
  [[maybe_unused]] const auto _x_th_26 = al_cons(sexp(al_sym("str-b"), int64_t{31}, int64_t{22}, int64_t{0}), _x_th_25);
  [[maybe_unused]] const auto _x_th_27 = al_cons(sexp(al_sym("add-i"), int64_t{22}, int64_t{22}, int64_t{1}), _x_th_26);
  [[maybe_unused]] const auto _x_th_28 = al_cons(sexp(al_sym("b"), ".Lr5a_je_dn"), _x_th_27);
  [[maybe_unused]] const auto _x_th_29 = al_cons(sexp(al_sym("lbl"), ".Lr5a_je_st"), _x_th_28);
  [[maybe_unused]] const auto _x_th_30 = al_cons(sexp(al_sym("movz"), int64_t{0}, int64_t{1}, int64_t{0}), _x_th_29);
  [[maybe_unused]] const auto _x_th_31 = al_cons(sexp(al_sym("lslv"), int64_t{0}, int64_t{0}, int64_t{25}), _x_th_30);
  [[maybe_unused]] const auto _x_th_32 = al_cons(sexp(al_sym("sub-i"), int64_t{0}, int64_t{0}, int64_t{1}), _x_th_31);
  [[maybe_unused]] const auto _x_th_33 = al_cons(sexp(al_sym("and-r"), int64_t{24}, int64_t{24}, int64_t{0}), _x_th_32);
  [[maybe_unused]] const auto _x_th_34 = al_cons(sexp(al_sym("sub-r"), int64_t{22}, int64_t{22}, int64_t{19}), _x_th_33);
  [[maybe_unused]] const auto _x_th_35 = al_cons(sexp(al_sym("str-w"), int64_t{22}, int64_t{19}, int64_t{0}), _x_th_34);
  [[maybe_unused]] const auto _x_th_36 = al_cons(sexp(al_sym("stur-x"), int64_t{24}, int64_t{19}, int64_t{12}), _x_th_35);
  [[maybe_unused]] const auto _x_th_37 = al_cons(sexp(al_sym("str-w"), int64_t{25}, int64_t{19}, int64_t{20}), _x_th_36);
  [[maybe_unused]] const auto _x_th_38 = al_cons(sexp(al_sym("ldr-x"), int64_t{0}, int64_t{31}, int64_t{1072}), _x_th_37);
  [[maybe_unused]] const auto _x_th_39 = al_cons(sexp(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{2048}), _x_th_38);
  [[maybe_unused]] const auto _x_th_40 = al_cons(sexp(al_sym("str-w"), int64_t{0}, int64_t{19}, int64_t{28}), _x_th_39);
  [[maybe_unused]] const auto _x_th_41 = al_cons(sexp(al_sym("ldr-x"), int64_t{0}, int64_t{31}, int64_t{1080}), _x_th_40);
  [[maybe_unused]] const auto _x_th_42 = al_cons(sexp(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{2048}), _x_th_41);
  [[maybe_unused]] const auto _x_th_43 = al_cons(sexp(al_sym("str-w"), int64_t{0}, int64_t{19}, int64_t{32}), _x_th_42);
  [[maybe_unused]] const auto _x_th_44 = al_cons(sexp(al_sym("ldr-x"), int64_t{0}, int64_t{31}, int64_t{1088}), _x_th_43);
  [[maybe_unused]] const auto _x_th_45 = al_cons(sexp(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{2048}), _x_th_44);
  [[maybe_unused]] const auto _x_th_46 = al_cons(sexp(al_sym("str-w"), int64_t{0}, int64_t{19}, int64_t{36}), _x_th_45);
  [[maybe_unused]] const auto _x_th_47 = al_cons(sexp(al_sym("str-w"), int64_t{26}, int64_t{19}, int64_t{56}), _x_th_46);
  [[maybe_unused]] const auto _x_th_48 = al_cons(sexp(al_sym("ldr-x"), int64_t{19}, int64_t{31}, int64_t{1120}), _x_th_47);
  [[maybe_unused]] const auto _x_th_49 = al_cons(sexp(al_sym("ldr-x"), int64_t{20}, int64_t{31}, int64_t{1128}), _x_th_48);
  [[maybe_unused]] const auto _x_th_50 = al_cons(sexp(al_sym("ldr-x"), int64_t{21}, int64_t{31}, int64_t{1136}), _x_th_49);
  [[maybe_unused]] const auto _x_th_51 = al_cons(sexp(al_sym("ldr-x"), int64_t{22}, int64_t{31}, int64_t{1144}), _x_th_50);
  [[maybe_unused]] const auto _x_th_52 = al_cons(sexp(al_sym("ldr-x"), int64_t{23}, int64_t{31}, int64_t{1152}), _x_th_51);
  [[maybe_unused]] const auto _x_th_53 = al_cons(sexp(al_sym("ldr-x"), int64_t{24}, int64_t{31}, int64_t{1160}), _x_th_52);
  [[maybe_unused]] const auto _x_th_54 = al_cons(sexp(al_sym("ldr-x"), int64_t{25}, int64_t{31}, int64_t{1168}), _x_th_53);
  [[maybe_unused]] const auto _x_th_55 = al_cons(sexp(al_sym("ldr-x"), int64_t{26}, int64_t{31}, int64_t{1176}), _x_th_54);
  [[maybe_unused]] const auto _x_th_56 = al_cons(sexp(al_sym("ldr-x"), int64_t{27}, int64_t{31}, int64_t{1184}), _x_th_55);
  [[maybe_unused]] const auto _x_th_57 = al_cons(sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{1216}), _x_th_56);
  [[maybe_unused]] const auto _x_th_58 = al_cons(sexp(al_sym("movz"), int64_t{0}, int64_t{1}, int64_t{0}), _x_th_57);
  return al_cons(sexp(al_sym("b"), ".Lr5a_je_r"), _x_th_58);
}

/// NEON Up (16B/iter), bpp=1 tight loops, bpp in {2,3,4} Sub/Avg/FirstAvg/Paeth, plus flt 7/8/10/12/13/15 ARM64 kernels!
// local
[[nodiscard]] AlVal xa_r5a_png_unfilter_ir(auto lbl) {
  return al_reverse([&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_list(al_list(al_sym("lbl"), lbl));
    [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("ubfm"), int64_t{15}, int64_t{0}, int64_t{12}, int64_t{63}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("ubfm"), int64_t{5}, int64_t{0}, int64_t{4}, int64_t{7}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("ubfm"), int64_t{0}, int64_t{0}, int64_t{0}, int64_t{3}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("cmp-i"), int64_t{0}, int64_t{2}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("bcond"), "eq", ".Lr5p_up"), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("cmp-i"), int64_t{5}, int64_t{1}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("bcond"), "eq", ".Lr5p_b1"), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("cmp-i"), int64_t{4}, int64_t{4}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("bcond"), "lo", ".Lr5p_zero"), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("cmp-i"), int64_t{5}, int64_t{2}), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("bcond"), "eq", ".Lr5p_ok"), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("cmp-i"), int64_t{5}, int64_t{3}), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("bcond"), "eq", ".Lr5p_ok"), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(sexp(al_sym("cmp-i"), int64_t{5}, int64_t{4}), _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("bcond"), "ne", ".Lr5p_zero"), _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = al_cons(sexp(al_sym("lbl"), ".Lr5p_ok"), _x_th_16);
    [[maybe_unused]] const auto _x_th_18 = al_cons(sexp(al_sym("cmp-i"), int64_t{0}, int64_t{4}), _x_th_17);
    [[maybe_unused]] const auto _x_th_19 = al_cons(sexp(al_sym("bcond"), "eq", ".Lr5p_paeth"), _x_th_18);
    [[maybe_unused]] const auto _x_th_20 = al_cons(sexp(al_sym("cmp-i"), int64_t{0}, int64_t{1}), _x_th_19);
    [[maybe_unused]] const auto _x_th_21 = al_cons(sexp(al_sym("bcond"), "eq", ".Lr5p_sub"), _x_th_20);
    [[maybe_unused]] const auto _x_th_22 = al_cons(sexp(al_sym("cmp-i"), int64_t{0}, int64_t{6}), _x_th_21);
    [[maybe_unused]] const auto _x_th_23 = al_cons(sexp(al_sym("bcond"), "eq", ".Lr5p_sub"), _x_th_22);
    [[maybe_unused]] const auto _x_th_24 = al_cons(sexp(al_sym("cmp-i"), int64_t{0}, int64_t{3}), _x_th_23);
    [[maybe_unused]] const auto _x_th_25 = al_cons(sexp(al_sym("bcond"), "eq", ".Lr5p_avg"), _x_th_24);
    [[maybe_unused]] const auto _x_th_26 = al_cons(sexp(al_sym("cmp-i"), int64_t{0}, int64_t{5}), _x_th_25);
    [[maybe_unused]] const auto _x_th_27 = al_cons(sexp(al_sym("bcond"), "eq", ".Lr5p_favg"), _x_th_26);
    [[maybe_unused]] const auto _x_th_28 = al_cons(sexp(al_sym("b"), ".Lr5p_zero"), _x_th_27);
    [[maybe_unused]] const auto _x_th_29 = al_cons(sexp(al_sym("lbl"), ".Lr5p_up"), _x_th_28);
    [[maybe_unused]] const auto _x_th_30 = al_cons(sexp(al_sym("cmp-i"), int64_t{4}, int64_t{16}), _x_th_29);
    [[maybe_unused]] const auto _x_th_31 = al_cons(sexp(al_sym("bcond"), "lo", ".Lr5p_zero"), _x_th_30);
    [[maybe_unused]] const auto _x_th_32 = al_cons(sexp(al_sym("ubfm"), int64_t{6}, int64_t{4}, int64_t{4}, int64_t{63}), _x_th_31);
    [[maybe_unused]] const auto _x_th_33 = al_cons(sexp(al_sym("ubfm"), int64_t{6}, int64_t{6}, int64_t{60}, int64_t{59}), _x_th_32);
    [[maybe_unused]] const auto _x_th_34 = al_cons(sexp(al_sym("mov-rr"), int64_t{0}, int64_t{6}), _x_th_33);
    [[maybe_unused]] const auto _x_th_35 = al_cons(sexp(al_sym("lbl"), ".Lr5p_uplp"), _x_th_34);
    [[maybe_unused]] const auto _x_th_36 = al_cons(xa_r5a_r2(int64_t{1019282432}, int64_t{0}, int64_t{2}), _x_th_35);
    [[maybe_unused]] const auto _x_th_37 = al_cons(xa_r5a_r2(int64_t{1019282432}, int64_t{1}, int64_t{3}), _x_th_36);
    [[maybe_unused]] const auto _x_th_38 = al_cons(sexp(al_sym("v-add"), al_sym("b16"), int64_t{0}, int64_t{0}, int64_t{1}), _x_th_37);
    [[maybe_unused]] const auto _x_th_39 = al_cons(xa_r5a_r2(int64_t{1015088128}, int64_t{0}, int64_t{1}), _x_th_38);
    [[maybe_unused]] const auto _x_th_40 = al_cons(sexp(al_sym("sub-i"), int64_t{6}, int64_t{6}, int64_t{16}), _x_th_39);
    [[maybe_unused]] const auto _x_th_41 = al_cons(sexp(al_sym("cbnz"), int64_t{6}, ".Lr5p_uplp"), _x_th_40);
    [[maybe_unused]] const auto _x_th_42 = al_cons(sexp(al_sym("b"), ".Lr5p_ret"), _x_th_41);
    [[maybe_unused]] const auto _x_th_43 = al_cons(sexp(al_sym("lbl"), ".Lr5p_sub"), _x_th_42);
    [[maybe_unused]] const auto _x_th_44 = al_cons(sexp(al_sym("v-movi0"), int64_t{0}), _x_th_43);
    [[maybe_unused]] const auto _x_th_45 = al_cons(sexp(al_sym("movz"), int64_t{6}, int64_t{0}, int64_t{0}), _x_th_44);
    [[maybe_unused]] const auto _x_th_46 = al_cons(sexp(al_sym("lbl"), ".Lr5p_sublp"), _x_th_45);
    [[maybe_unused]] const auto _x_th_47 = al_cons(xa_r5a_r2(int64_t{3175088128LL}, int64_t{1}, int64_t{2}), _x_th_46);
    [[maybe_unused]] const auto _x_th_48 = al_cons(sexp(al_sym("v-add"), al_sym("b16"), int64_t{0}, int64_t{0}, int64_t{1}), _x_th_47);
    [[maybe_unused]] const auto _x_th_49 = al_cons(sexp(al_sym("v-umov-s"), int64_t{12}, int64_t{0}, int64_t{0}), _x_th_48);
    [[maybe_unused]] const auto _x_th_50 = xa_r5a_png_st_px(".Lr5p_sub4", ".Lr5p_subn", ".Lr5p_sublp", _x_th_49);
    [[maybe_unused]] const auto _x_th_51 = al_cons(sexp(al_sym("mov-rr"), int64_t{0}, int64_t{6}), _x_th_50);
    [[maybe_unused]] const auto _x_th_52 = al_cons(sexp(al_sym("b"), ".Lr5p_ret"), _x_th_51);
    [[maybe_unused]] const auto _x_th_53 = al_cons(sexp(al_sym("lbl"), ".Lr5p_avg"), _x_th_52);
    [[maybe_unused]] const auto _x_th_54 = al_cons(sexp(al_sym("v-movi0"), int64_t{0}), _x_th_53);
    [[maybe_unused]] const auto _x_th_55 = al_cons(sexp(al_sym("movz"), int64_t{6}, int64_t{0}, int64_t{0}), _x_th_54);
    [[maybe_unused]] const auto _x_th_56 = al_cons(sexp(al_sym("lbl"), ".Lr5p_avglp"), _x_th_55);
    [[maybe_unused]] const auto _x_th_57 = al_cons(xa_r5a_r2(int64_t{3175088128LL}, int64_t{1}, int64_t{2}), _x_th_56);
    [[maybe_unused]] const auto _x_th_58 = al_cons(xa_r5a_r2(int64_t{3175088128LL}, int64_t{2}, int64_t{3}), _x_th_57);
    [[maybe_unused]] const auto _x_th_59 = al_cons(xa_r5a_r3(int64_t{1847591936}, int64_t{0}, int64_t{0}, int64_t{2}), _x_th_58);
    [[maybe_unused]] const auto _x_th_60 = al_cons(sexp(al_sym("v-add"), al_sym("b16"), int64_t{0}, int64_t{0}, int64_t{1}), _x_th_59);
    [[maybe_unused]] const auto _x_th_61 = al_cons(sexp(al_sym("v-umov-s"), int64_t{12}, int64_t{0}, int64_t{0}), _x_th_60);
    [[maybe_unused]] const auto _x_th_62 = xa_r5a_png_st_px(".Lr5p_avg4", ".Lr5p_avgn", ".Lr5p_avglp", _x_th_61);
    [[maybe_unused]] const auto _x_th_63 = al_cons(sexp(al_sym("mov-rr"), int64_t{0}, int64_t{6}), _x_th_62);
    [[maybe_unused]] const auto _x_th_64 = al_cons(sexp(al_sym("b"), ".Lr5p_ret"), _x_th_63);
    [[maybe_unused]] const auto _x_th_65 = al_cons(sexp(al_sym("lbl"), ".Lr5p_favg"), _x_th_64);
    [[maybe_unused]] const auto _x_th_66 = al_cons(sexp(al_sym("v-movi0"), int64_t{0}), _x_th_65);
    [[maybe_unused]] const auto _x_th_67 = al_cons(sexp(al_sym("v-movi0"), int64_t{2}), _x_th_66);
    [[maybe_unused]] const auto _x_th_68 = al_cons(sexp(al_sym("movz"), int64_t{6}, int64_t{0}, int64_t{0}), _x_th_67);
    [[maybe_unused]] const auto _x_th_69 = al_cons(sexp(al_sym("lbl"), ".Lr5p_favglp"), _x_th_68);
    [[maybe_unused]] const auto _x_th_70 = al_cons(xa_r5a_r2(int64_t{3175088128LL}, int64_t{1}, int64_t{2}), _x_th_69);
    [[maybe_unused]] const auto _x_th_71 = al_cons(xa_r5a_r3(int64_t{1847591936}, int64_t{0}, int64_t{0}, int64_t{2}), _x_th_70);
    [[maybe_unused]] const auto _x_th_72 = al_cons(sexp(al_sym("v-add"), al_sym("b16"), int64_t{0}, int64_t{0}, int64_t{1}), _x_th_71);
    [[maybe_unused]] const auto _x_th_73 = al_cons(sexp(al_sym("v-umov-s"), int64_t{12}, int64_t{0}, int64_t{0}), _x_th_72);
    [[maybe_unused]] const auto _x_th_74 = xa_r5a_png_st_px(".Lr5p_favg4", ".Lr5p_favgn", ".Lr5p_favglp", _x_th_73);
    [[maybe_unused]] const auto _x_th_75 = al_cons(sexp(al_sym("mov-rr"), int64_t{0}, int64_t{6}), _x_th_74);
    [[maybe_unused]] const auto _x_th_76 = al_cons(sexp(al_sym("b"), ".Lr5p_ret"), _x_th_75);
    [[maybe_unused]] const auto _x_th_77 = al_cons(sexp(al_sym("lbl"), ".Lr5p_paeth"), _x_th_76);
    [[maybe_unused]] const auto _x_th_78 = al_cons(sexp(al_sym("v-movi0"), int64_t{0}), _x_th_77);
    [[maybe_unused]] const auto _x_th_79 = al_cons(sexp(al_sym("v-movi0"), int64_t{1}), _x_th_78);
    [[maybe_unused]] const auto _x_th_80 = al_cons(sexp(al_sym("movz"), int64_t{6}, int64_t{0}, int64_t{0}), _x_th_79);
    [[maybe_unused]] const auto _x_th_81 = al_cons(sexp(al_sym("lbl"), ".Lr5p_plp"), _x_th_80);
    [[maybe_unused]] const auto _x_th_82 = al_cons(xa_r5a_r2(int64_t{3175088128LL}, int64_t{2}, int64_t{2}), _x_th_81);
    [[maybe_unused]] const auto _x_th_83 = al_cons(xa_r5a_r2(int64_t{3175088128LL}, int64_t{3}, int64_t{3}), _x_th_82);
    [[maybe_unused]] const auto _x_th_84 = al_cons(xa_r5a_r2(int64_t{789095424}, int64_t{16}, int64_t{2}), _x_th_83);
    [[maybe_unused]] const auto _x_th_85 = al_cons(xa_r5a_r2(int64_t{789095424}, int64_t{17}, int64_t{3}), _x_th_84);
    [[maybe_unused]] const auto _x_th_86 = al_cons(sexp(al_sym("v-sub"), al_sym("h8"), int64_t{4}, int64_t{17}, int64_t{1}), _x_th_85);
    [[maybe_unused]] const auto _x_th_87 = al_cons(sexp(al_sym("v-sub"), al_sym("h8"), int64_t{5}, int64_t{0}, int64_t{1}), _x_th_86);
    [[maybe_unused]] const auto _x_th_88 = al_cons(sexp(al_sym("v-add"), al_sym("h8"), int64_t{6}, int64_t{4}, int64_t{5}), _x_th_87);
    [[maybe_unused]] const auto _x_th_89 = al_cons(xa_r5a_r2(int64_t{1314961408}, int64_t{4}, int64_t{4}), _x_th_88);
    [[maybe_unused]] const auto _x_th_90 = al_cons(xa_r5a_r2(int64_t{1314961408}, int64_t{5}, int64_t{5}), _x_th_89);
    [[maybe_unused]] const auto _x_th_91 = al_cons(xa_r5a_r2(int64_t{1314961408}, int64_t{6}, int64_t{6}), _x_th_90);
    [[maybe_unused]] const auto _x_th_92 = al_cons(sexp(al_sym("v-smin"), al_sym("h8"), int64_t{7}, int64_t{4}, int64_t{5}), _x_th_91);
    [[maybe_unused]] const auto _x_th_93 = al_cons(sexp(al_sym("v-smin"), al_sym("h8"), int64_t{7}, int64_t{7}, int64_t{6}), _x_th_92);
    [[maybe_unused]] const auto _x_th_94 = al_cons(sexp(al_sym("v-cmeq"), al_sym("h8"), int64_t{18}, int64_t{4}, int64_t{7}), _x_th_93);
    [[maybe_unused]] const auto _x_th_95 = al_cons(sexp(al_sym("v-cmeq"), al_sym("h8"), int64_t{19}, int64_t{5}, int64_t{7}), _x_th_94);
    [[maybe_unused]] const auto _x_th_96 = al_cons(sexp(al_sym("v-bsl"), al_sym("b16"), int64_t{19}, int64_t{17}, int64_t{1}), _x_th_95);
    [[maybe_unused]] const auto _x_th_97 = al_cons(sexp(al_sym("v-bsl"), al_sym("b16"), int64_t{18}, int64_t{0}, int64_t{19}), _x_th_96);
    [[maybe_unused]] const auto _x_th_98 = al_cons(sexp(al_sym("v-add"), al_sym("h8"), int64_t{18}, int64_t{16}, int64_t{18}), _x_th_97);
    [[maybe_unused]] const auto _x_th_99 = al_cons(xa_r5a_r2(int64_t{237053952}, int64_t{20}, int64_t{18}), _x_th_98);
    [[maybe_unused]] const auto _x_th_100 = al_cons(xa_r5a_r2(int64_t{789095424}, int64_t{0}, int64_t{20}), _x_th_99);
    [[maybe_unused]] const auto _x_th_101 = al_cons(sexp(al_sym("v-mov"), int64_t{1}, int64_t{17}), _x_th_100);
    [[maybe_unused]] const auto _x_th_102 = al_cons(sexp(al_sym("v-umov-s"), int64_t{12}, int64_t{20}, int64_t{0}), _x_th_101);
    [[maybe_unused]] const auto _x_th_103 = xa_r5a_png_st_px(".Lr5p_p4", ".Lr5p_pn", ".Lr5p_plp", _x_th_102);
    [[maybe_unused]] const auto _x_th_104 = al_cons(sexp(al_sym("mov-rr"), int64_t{0}, int64_t{6}), _x_th_103);
    [[maybe_unused]] const auto _x_th_105 = al_cons(sexp(al_sym("b"), ".Lr5p_ret"), _x_th_104);
    [[maybe_unused]] const auto _x_th_106 = xa_r5a_png_bpp1_onto(_x_th_105);
    [[maybe_unused]] const auto _x_th_107 = al_cons(sexp(al_sym("lbl"), ".Lr5p_zero"), _x_th_106);
    [[maybe_unused]] const auto _x_th_108 = al_cons(sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}), _x_th_107);
    [[maybe_unused]] const auto _x_th_109 = al_cons(sexp(al_sym("lbl"), ".Lr5p_ret"), _x_th_108);
    [[maybe_unused]] const auto _x_th_110 = al_cons(sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}), _x_th_109);
    return al_cons(sexp(al_sym("ret")), _x_th_110);
  }());
}

/// Split per-codec AArch64 NEON R5 leaves so single-codec mobile `.so`/`.dylib` builds only link their own NEON kernels.
// local
[[nodiscard]] AlVal xa_r5a_media_ext_ir(auto lbl) {
  return al_reverse([&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_list(al_list(al_sym("lbl"), lbl));
    [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("ubfm"), int64_t{15}, int64_t{0}, int64_t{12}, int64_t{63}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("ubfm"), int64_t{5}, int64_t{0}, int64_t{4}, int64_t{7}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("ubfm"), int64_t{0}, int64_t{0}, int64_t{0}, int64_t{3}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("cmp-i"), int64_t{0}, int64_t{12}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("bcond"), "eq", ".Lr5a_i32u8"), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("cmp-i"), int64_t{0}, int64_t{7}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("bcond"), "eq", ".Lr5a_pal8_rgb"), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("cmp-i"), int64_t{0}, int64_t{8}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("bcond"), "eq", ".Lr5a_pal8_rgba"), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("b"), ".Lr5a_ext_z"), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = xa_r5a_png_ext_onto(_x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("lbl"), ".Lr5a_ext_z"), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(sexp(al_sym("lbl"), ".Lr5a_ext_r"), _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}), _x_th_15);
    return al_cons(sexp(al_sym("ret")), _x_th_16);
  }());
}

// local
[[nodiscard]] AlVal xa_r5a_inflate_ir(auto lbl) {
  return al_reverse([&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_list(al_list(al_sym("lbl"), lbl));
    [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("ubfm"), int64_t{15}, int64_t{0}, int64_t{12}, int64_t{63}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("ubfm"), int64_t{5}, int64_t{0}, int64_t{4}, int64_t{7}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("ubfm"), int64_t{0}, int64_t{0}, int64_t{0}, int64_t{3}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_r5a_inflate_onto(_x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("lbl"), ".Lr5a_inf_r"), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}), _x_th_6);
    return al_cons(sexp(al_sym("ret")), _x_th_7);
  }());
}

// local
[[nodiscard]] AlVal xa_r5a_color_ir(auto lbl) {
  return al_reverse([&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_list(al_list(al_sym("lbl"), lbl));
    [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("ubfm"), int64_t{15}, int64_t{0}, int64_t{12}, int64_t{63}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("ubfm"), int64_t{5}, int64_t{0}, int64_t{4}, int64_t{7}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("ubfm"), int64_t{0}, int64_t{0}, int64_t{0}, int64_t{3}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_r5a_color_onto(_x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("lbl"), ".Lr5a_col_z"), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("lbl"), ".Lr5a_col_r"), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}), _x_th_8);
    return al_cons(sexp(al_sym("ret")), _x_th_9);
  }());
}

// local
[[nodiscard]] AlVal xa_r5a_jdec_ir(auto lbl) {
  return al_reverse([&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_list(al_list(al_sym("lbl"), lbl));
    [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("ubfm"), int64_t{15}, int64_t{0}, int64_t{12}, int64_t{63}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("ubfm"), int64_t{5}, int64_t{0}, int64_t{4}, int64_t{7}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("ubfm"), int64_t{0}, int64_t{0}, int64_t{0}, int64_t{3}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("cmp-i"), int64_t{5}, int64_t{2}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("bcond"), "ne", ".Lr5a_jd_z"), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = xa_r5a_jdec_row_onto(_x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("lbl"), ".Lr5a_jd_z"), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("lbl"), ".Lr5a_jd_r"), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}), _x_th_10);
    return al_cons(sexp(al_sym("ret")), _x_th_11);
  }());
}

// local
[[nodiscard]] AlVal xa_r5a_jenc_ir(auto lbl) {
  return al_reverse([&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_list(al_list(al_sym("lbl"), lbl));
    [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("ubfm"), int64_t{15}, int64_t{0}, int64_t{12}, int64_t{63}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("ubfm"), int64_t{5}, int64_t{0}, int64_t{4}, int64_t{7}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("ubfm"), int64_t{0}, int64_t{0}, int64_t{0}, int64_t{3}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("cmp-i"), int64_t{5}, int64_t{0}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("bcond"), "eq", ".Lr5a_jenc_row"), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("cmp-i"), int64_t{5}, int64_t{1}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("bcond"), "eq", ".Lr5a_jenc_row"), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("cmp-i"), int64_t{5}, int64_t{11}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("bcond"), "ne", ".Lr5a_je_z"), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = xa_r5a_jenc_row_onto(_x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("lbl"), ".Lr5a_je_z"), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("lbl"), ".Lr5a_je_r"), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}), _x_th_14);
    return al_cons(sexp(al_sym("ret")), _x_th_15);
  }());
}

/// Emit NEON VP8L remaining serial modes 5, 6, 10 (uhadd) and 12, 13 (uxtl + sqxtun exact clamp).
// local
[[nodiscard]] AlVal xa_r5a_vp8l_ext_onto(auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("lbl"), ".Lr5v_m5"), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("mov-rr"), int64_t{0}, int64_t{3}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("sub-i"), int64_t{8}, int64_t{1}, int64_t{4}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(xa_r5a_r2(int64_t{3175088128LL}, int64_t{0}, int64_t{8}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("lbl"), ".Lr5v_m5lp"), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("add-i"), int64_t{8}, int64_t{2}, int64_t{8}), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(xa_r5a_r2(int64_t{3175088128LL}, int64_t{1}, int64_t{8}), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("add-i"), int64_t{8}, int64_t{2}, int64_t{4}), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = al_cons(xa_r5a_r2(int64_t{3175088128LL}, int64_t{2}, int64_t{8}), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = al_cons(xa_r5a_r2(int64_t{3175088128LL}, int64_t{3}, int64_t{1}), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = al_cons(xa_r5a_r3(int64_t{1847591936}, int64_t{0}, int64_t{0}, int64_t{1}), _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = al_cons(xa_r5a_r3(int64_t{1847591936}, int64_t{0}, int64_t{0}, int64_t{2}), _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("v-add"), al_sym("b16"), int64_t{0}, int64_t{0}, int64_t{3}), _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = al_cons(xa_r5a_r2(int64_t{3170893824LL}, int64_t{0}, int64_t{1}), _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{4}), _x_th_15);
  [[maybe_unused]] const auto _x_th_17 = al_cons(sexp(al_sym("add-i"), int64_t{2}, int64_t{2}, int64_t{4}), _x_th_16);
  [[maybe_unused]] const auto _x_th_18 = al_cons(sexp(al_sym("sub-i"), int64_t{3}, int64_t{3}, int64_t{1}), _x_th_17);
  [[maybe_unused]] const auto _x_th_19 = al_cons(sexp(al_sym("cbnz"), int64_t{3}, ".Lr5v_m5lp"), _x_th_18);
  [[maybe_unused]] const auto _x_th_20 = al_cons(sexp(al_sym("b"), ".Lr5v_ret"), _x_th_19);
  [[maybe_unused]] const auto _x_th_21 = al_cons(sexp(al_sym("lbl"), ".Lr5v_m6"), _x_th_20);
  [[maybe_unused]] const auto _x_th_22 = al_cons(sexp(al_sym("mov-rr"), int64_t{0}, int64_t{3}), _x_th_21);
  [[maybe_unused]] const auto _x_th_23 = al_cons(sexp(al_sym("sub-i"), int64_t{8}, int64_t{1}, int64_t{4}), _x_th_22);
  [[maybe_unused]] const auto _x_th_24 = al_cons(xa_r5a_r2(int64_t{3175088128LL}, int64_t{0}, int64_t{8}), _x_th_23);
  [[maybe_unused]] const auto _x_th_25 = al_cons(sexp(al_sym("lbl"), ".Lr5v_m6lp"), _x_th_24);
  [[maybe_unused]] const auto _x_th_26 = al_cons(xa_r5a_r2(int64_t{3175088128LL}, int64_t{1}, int64_t{2}), _x_th_25);
  [[maybe_unused]] const auto _x_th_27 = al_cons(xa_r5a_r2(int64_t{3175088128LL}, int64_t{3}, int64_t{1}), _x_th_26);
  [[maybe_unused]] const auto _x_th_28 = al_cons(xa_r5a_r3(int64_t{1847591936}, int64_t{0}, int64_t{0}, int64_t{1}), _x_th_27);
  [[maybe_unused]] const auto _x_th_29 = al_cons(sexp(al_sym("v-add"), al_sym("b16"), int64_t{0}, int64_t{0}, int64_t{3}), _x_th_28);
  [[maybe_unused]] const auto _x_th_30 = al_cons(xa_r5a_r2(int64_t{3170893824LL}, int64_t{0}, int64_t{1}), _x_th_29);
  [[maybe_unused]] const auto _x_th_31 = al_cons(sexp(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{4}), _x_th_30);
  [[maybe_unused]] const auto _x_th_32 = al_cons(sexp(al_sym("add-i"), int64_t{2}, int64_t{2}, int64_t{4}), _x_th_31);
  [[maybe_unused]] const auto _x_th_33 = al_cons(sexp(al_sym("sub-i"), int64_t{3}, int64_t{3}, int64_t{1}), _x_th_32);
  [[maybe_unused]] const auto _x_th_34 = al_cons(sexp(al_sym("cbnz"), int64_t{3}, ".Lr5v_m6lp"), _x_th_33);
  [[maybe_unused]] const auto _x_th_35 = al_cons(sexp(al_sym("b"), ".Lr5v_ret"), _x_th_34);
  [[maybe_unused]] const auto _x_th_36 = al_cons(sexp(al_sym("lbl"), ".Lr5v_m10"), _x_th_35);
  [[maybe_unused]] const auto _x_th_37 = al_cons(sexp(al_sym("mov-rr"), int64_t{0}, int64_t{3}), _x_th_36);
  [[maybe_unused]] const auto _x_th_38 = al_cons(sexp(al_sym("sub-i"), int64_t{8}, int64_t{1}, int64_t{4}), _x_th_37);
  [[maybe_unused]] const auto _x_th_39 = al_cons(xa_r5a_r2(int64_t{3175088128LL}, int64_t{0}, int64_t{8}), _x_th_38);
  [[maybe_unused]] const auto _x_th_40 = al_cons(sexp(al_sym("lbl"), ".Lr5v_m10lp"), _x_th_39);
  [[maybe_unused]] const auto _x_th_41 = al_cons(xa_r5a_r2(int64_t{3175088128LL}, int64_t{1}, int64_t{2}), _x_th_40);
  [[maybe_unused]] const auto _x_th_42 = al_cons(sexp(al_sym("add-i"), int64_t{8}, int64_t{2}, int64_t{4}), _x_th_41);
  [[maybe_unused]] const auto _x_th_43 = al_cons(xa_r5a_r2(int64_t{3175088128LL}, int64_t{2}, int64_t{8}), _x_th_42);
  [[maybe_unused]] const auto _x_th_44 = al_cons(sexp(al_sym("add-i"), int64_t{8}, int64_t{2}, int64_t{8}), _x_th_43);
  [[maybe_unused]] const auto _x_th_45 = al_cons(xa_r5a_r2(int64_t{3175088128LL}, int64_t{4}, int64_t{8}), _x_th_44);
  [[maybe_unused]] const auto _x_th_46 = al_cons(xa_r5a_r2(int64_t{3175088128LL}, int64_t{3}, int64_t{1}), _x_th_45);
  [[maybe_unused]] const auto _x_th_47 = al_cons(xa_r5a_r3(int64_t{1847591936}, int64_t{0}, int64_t{0}, int64_t{1}), _x_th_46);
  [[maybe_unused]] const auto _x_th_48 = al_cons(xa_r5a_r3(int64_t{1847591936}, int64_t{2}, int64_t{2}, int64_t{4}), _x_th_47);
  [[maybe_unused]] const auto _x_th_49 = al_cons(xa_r5a_r3(int64_t{1847591936}, int64_t{0}, int64_t{0}, int64_t{2}), _x_th_48);
  [[maybe_unused]] const auto _x_th_50 = al_cons(sexp(al_sym("v-add"), al_sym("b16"), int64_t{0}, int64_t{0}, int64_t{3}), _x_th_49);
  [[maybe_unused]] const auto _x_th_51 = al_cons(xa_r5a_r2(int64_t{3170893824LL}, int64_t{0}, int64_t{1}), _x_th_50);
  [[maybe_unused]] const auto _x_th_52 = al_cons(sexp(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{4}), _x_th_51);
  [[maybe_unused]] const auto _x_th_53 = al_cons(sexp(al_sym("add-i"), int64_t{2}, int64_t{2}, int64_t{4}), _x_th_52);
  [[maybe_unused]] const auto _x_th_54 = al_cons(sexp(al_sym("sub-i"), int64_t{3}, int64_t{3}, int64_t{1}), _x_th_53);
  [[maybe_unused]] const auto _x_th_55 = al_cons(sexp(al_sym("cbnz"), int64_t{3}, ".Lr5v_m10lp"), _x_th_54);
  [[maybe_unused]] const auto _x_th_56 = al_cons(sexp(al_sym("b"), ".Lr5v_ret"), _x_th_55);
  [[maybe_unused]] const auto _x_th_57 = al_cons(sexp(al_sym("lbl"), ".Lr5v_m12"), _x_th_56);
  [[maybe_unused]] const auto _x_th_58 = al_cons(sexp(al_sym("mov-rr"), int64_t{0}, int64_t{3}), _x_th_57);
  [[maybe_unused]] const auto _x_th_59 = al_cons(sexp(al_sym("sub-i"), int64_t{8}, int64_t{1}, int64_t{4}), _x_th_58);
  [[maybe_unused]] const auto _x_th_60 = al_cons(xa_r5a_r2(int64_t{3175088128LL}, int64_t{0}, int64_t{8}), _x_th_59);
  [[maybe_unused]] const auto _x_th_61 = al_cons(sexp(al_sym("lbl"), ".Lr5v_m12lp"), _x_th_60);
  [[maybe_unused]] const auto _x_th_62 = al_cons(xa_r5a_r2(int64_t{3175088128LL}, int64_t{1}, int64_t{2}), _x_th_61);
  [[maybe_unused]] const auto _x_th_63 = al_cons(sexp(al_sym("add-i"), int64_t{8}, int64_t{2}, int64_t{4}), _x_th_62);
  [[maybe_unused]] const auto _x_th_64 = al_cons(xa_r5a_r2(int64_t{3175088128LL}, int64_t{2}, int64_t{8}), _x_th_63);
  [[maybe_unused]] const auto _x_th_65 = al_cons(xa_r5a_r2(int64_t{3175088128LL}, int64_t{3}, int64_t{1}), _x_th_64);
  [[maybe_unused]] const auto _x_th_66 = al_cons(xa_r5a_r2(int64_t{789095424}, int64_t{0}, int64_t{0}), _x_th_65);
  [[maybe_unused]] const auto _x_th_67 = al_cons(xa_r5a_r2(int64_t{789095424}, int64_t{1}, int64_t{1}), _x_th_66);
  [[maybe_unused]] const auto _x_th_68 = al_cons(xa_r5a_r2(int64_t{789095424}, int64_t{2}, int64_t{2}), _x_th_67);
  [[maybe_unused]] const auto _x_th_69 = al_cons(sexp(al_sym("v-add"), al_sym("h8"), int64_t{0}, int64_t{0}, int64_t{2}), _x_th_68);
  [[maybe_unused]] const auto _x_th_70 = al_cons(sexp(al_sym("v-sub"), al_sym("h8"), int64_t{0}, int64_t{0}, int64_t{1}), _x_th_69);
  [[maybe_unused]] const auto _x_th_71 = al_cons(xa_r5a_r2(int64_t{773924864}, int64_t{0}, int64_t{0}), _x_th_70);
  [[maybe_unused]] const auto _x_th_72 = al_cons(sexp(al_sym("v-add"), al_sym("b16"), int64_t{0}, int64_t{0}, int64_t{3}), _x_th_71);
  [[maybe_unused]] const auto _x_th_73 = al_cons(xa_r5a_r2(int64_t{3170893824LL}, int64_t{0}, int64_t{1}), _x_th_72);
  [[maybe_unused]] const auto _x_th_74 = al_cons(sexp(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{4}), _x_th_73);
  [[maybe_unused]] const auto _x_th_75 = al_cons(sexp(al_sym("add-i"), int64_t{2}, int64_t{2}, int64_t{4}), _x_th_74);
  [[maybe_unused]] const auto _x_th_76 = al_cons(sexp(al_sym("sub-i"), int64_t{3}, int64_t{3}, int64_t{1}), _x_th_75);
  [[maybe_unused]] const auto _x_th_77 = al_cons(sexp(al_sym("cbnz"), int64_t{3}, ".Lr5v_m12lp"), _x_th_76);
  [[maybe_unused]] const auto _x_th_78 = al_cons(sexp(al_sym("b"), ".Lr5v_ret"), _x_th_77);
  [[maybe_unused]] const auto _x_th_79 = al_cons(sexp(al_sym("lbl"), ".Lr5v_m13"), _x_th_78);
  [[maybe_unused]] const auto _x_th_80 = al_cons(sexp(al_sym("mov-rr"), int64_t{0}, int64_t{3}), _x_th_79);
  [[maybe_unused]] const auto _x_th_81 = al_cons(sexp(al_sym("sub-i"), int64_t{8}, int64_t{1}, int64_t{4}), _x_th_80);
  [[maybe_unused]] const auto _x_th_82 = al_cons(xa_r5a_r2(int64_t{3175088128LL}, int64_t{0}, int64_t{8}), _x_th_81);
  [[maybe_unused]] const auto _x_th_83 = al_cons(sexp(al_sym("lbl"), ".Lr5v_m13lp"), _x_th_82);
  [[maybe_unused]] const auto _x_th_84 = al_cons(xa_r5a_r2(int64_t{3175088128LL}, int64_t{1}, int64_t{2}), _x_th_83);
  [[maybe_unused]] const auto _x_th_85 = al_cons(sexp(al_sym("add-i"), int64_t{8}, int64_t{2}, int64_t{4}), _x_th_84);
  [[maybe_unused]] const auto _x_th_86 = al_cons(xa_r5a_r2(int64_t{3175088128LL}, int64_t{2}, int64_t{8}), _x_th_85);
  [[maybe_unused]] const auto _x_th_87 = al_cons(xa_r5a_r2(int64_t{3175088128LL}, int64_t{3}, int64_t{1}), _x_th_86);
  [[maybe_unused]] const auto _x_th_88 = al_cons(xa_r5a_r3(int64_t{1847591936}, int64_t{0}, int64_t{0}, int64_t{2}), _x_th_87);
  [[maybe_unused]] const auto _x_th_89 = al_cons(xa_r5a_r2(int64_t{789095424}, int64_t{0}, int64_t{0}), _x_th_88);
  [[maybe_unused]] const auto _x_th_90 = al_cons(xa_r5a_r2(int64_t{789095424}, int64_t{1}, int64_t{1}), _x_th_89);
  [[maybe_unused]] const auto _x_th_91 = al_cons(sexp(al_sym("v-sub"), al_sym("h8"), int64_t{4}, int64_t{0}, int64_t{1}), _x_th_90);
  [[maybe_unused]] const auto _x_th_92 = al_cons(sexp(al_sym("v-ushr"), al_sym("h8"), int64_t{5}, int64_t{4}, int64_t{15}), _x_th_91);
  [[maybe_unused]] const auto _x_th_93 = al_cons(sexp(al_sym("v-add"), al_sym("h8"), int64_t{4}, int64_t{4}, int64_t{5}), _x_th_92);
  [[maybe_unused]] const auto _x_th_94 = al_cons(sexp(al_sym("v-sshr"), al_sym("h8"), int64_t{4}, int64_t{4}, int64_t{1}), _x_th_93);
  [[maybe_unused]] const auto _x_th_95 = al_cons(sexp(al_sym("v-add"), al_sym("h8"), int64_t{0}, int64_t{0}, int64_t{4}), _x_th_94);
  [[maybe_unused]] const auto _x_th_96 = al_cons(xa_r5a_r2(int64_t{773924864}, int64_t{0}, int64_t{0}), _x_th_95);
  [[maybe_unused]] const auto _x_th_97 = al_cons(sexp(al_sym("v-add"), al_sym("b16"), int64_t{0}, int64_t{0}, int64_t{3}), _x_th_96);
  [[maybe_unused]] const auto _x_th_98 = al_cons(xa_r5a_r2(int64_t{3170893824LL}, int64_t{0}, int64_t{1}), _x_th_97);
  [[maybe_unused]] const auto _x_th_99 = al_cons(sexp(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{4}), _x_th_98);
  [[maybe_unused]] const auto _x_th_100 = al_cons(sexp(al_sym("add-i"), int64_t{2}, int64_t{2}, int64_t{4}), _x_th_99);
  [[maybe_unused]] const auto _x_th_101 = al_cons(sexp(al_sym("sub-i"), int64_t{3}, int64_t{3}, int64_t{1}), _x_th_100);
  [[maybe_unused]] const auto _x_th_102 = al_cons(sexp(al_sym("cbnz"), int64_t{3}, ".Lr5v_m13lp"), _x_th_101);
  return al_cons(sexp(al_sym("b"), ".Lr5v_ret"), _x_th_102);
}

/// Emit `rt_r5_vp8l_xform_hw(x0=opm, x1=dp, x2=pp, x3=px) -> x0=done`.
/// NEON op 0 (SubtractGreen), parallel ops 2/3/4/8/9 (4px/iter), and ALL serial ops 1,5,6,7,10,11,12,13.
// local
[[nodiscard]] AlVal xa_r5a_vp8l_xform_ir(auto lbl) {
  const auto a0 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_list(al_list(al_sym("lbl"), lbl));
    return al_cons(sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}), _x_th_1);
  }();
  return al_reverse([&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a0;
    [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("ubfm"), int64_t{0}, int64_t{0}, int64_t{0}, int64_t{7}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("cmp-i"), int64_t{0}, int64_t{0}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("bcond"), "eq", ".Lr5v_g"), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("cmp-i"), int64_t{0}, int64_t{14}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("bcond"), "eq", ".Lr5v_cc"), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("cmp-i"), int64_t{0}, int64_t{11}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("bcond"), "eq", ".Lr5v_m11"), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("cmp-i"), int64_t{0}, int64_t{1}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("bcond"), "eq", ".Lr5v_m1"), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("cmp-i"), int64_t{0}, int64_t{7}), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("bcond"), "eq", ".Lr5v_m7"), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("cmp-i"), int64_t{0}, int64_t{5}), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("bcond"), "eq", ".Lr5v_m5"), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(sexp(al_sym("cmp-i"), int64_t{0}, int64_t{6}), _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("bcond"), "eq", ".Lr5v_m6"), _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = al_cons(sexp(al_sym("cmp-i"), int64_t{0}, int64_t{10}), _x_th_16);
    [[maybe_unused]] const auto _x_th_18 = al_cons(sexp(al_sym("bcond"), "eq", ".Lr5v_m10"), _x_th_17);
    [[maybe_unused]] const auto _x_th_19 = al_cons(sexp(al_sym("cmp-i"), int64_t{0}, int64_t{12}), _x_th_18);
    [[maybe_unused]] const auto _x_th_20 = al_cons(sexp(al_sym("bcond"), "eq", ".Lr5v_m12"), _x_th_19);
    [[maybe_unused]] const auto _x_th_21 = al_cons(sexp(al_sym("cmp-i"), int64_t{0}, int64_t{13}), _x_th_20);
    [[maybe_unused]] const auto _x_th_22 = al_cons(sexp(al_sym("bcond"), "eq", ".Lr5v_m13"), _x_th_21);
    [[maybe_unused]] const auto _x_th_23 = al_cons(sexp(al_sym("cmp-i"), int64_t{0}, int64_t{2}), _x_th_22);
    [[maybe_unused]] const auto _x_th_24 = al_cons(sexp(al_sym("bcond"), "eq", ".Lr5v_m2"), _x_th_23);
    [[maybe_unused]] const auto _x_th_25 = al_cons(sexp(al_sym("cmp-i"), int64_t{0}, int64_t{3}), _x_th_24);
    [[maybe_unused]] const auto _x_th_26 = al_cons(sexp(al_sym("bcond"), "eq", ".Lr5v_m3"), _x_th_25);
    [[maybe_unused]] const auto _x_th_27 = al_cons(sexp(al_sym("cmp-i"), int64_t{0}, int64_t{4}), _x_th_26);
    [[maybe_unused]] const auto _x_th_28 = al_cons(sexp(al_sym("bcond"), "eq", ".Lr5v_vec"), _x_th_27);
    [[maybe_unused]] const auto _x_th_29 = al_cons(sexp(al_sym("cmp-i"), int64_t{0}, int64_t{8}), _x_th_28);
    [[maybe_unused]] const auto _x_th_30 = al_cons(sexp(al_sym("bcond"), "eq", ".Lr5v_avg"), _x_th_29);
    [[maybe_unused]] const auto _x_th_31 = al_cons(sexp(al_sym("cmp-i"), int64_t{0}, int64_t{9}), _x_th_30);
    [[maybe_unused]] const auto _x_th_32 = al_cons(sexp(al_sym("bcond"), "eq", ".Lr5v_m9"), _x_th_31);
    [[maybe_unused]] const auto _x_th_33 = al_cons(sexp(al_sym("b"), ".Lr5v_zero"), _x_th_32);
    [[maybe_unused]] const auto _x_th_34 = al_cons(sexp(al_sym("lbl"), ".Lr5v_m2"), _x_th_33);
    [[maybe_unused]] const auto _x_th_35 = al_cons(sexp(al_sym("add-i"), int64_t{2}, int64_t{2}, int64_t{4}), _x_th_34);
    [[maybe_unused]] const auto _x_th_36 = al_cons(sexp(al_sym("b"), ".Lr5v_vec"), _x_th_35);
    [[maybe_unused]] const auto _x_th_37 = al_cons(sexp(al_sym("lbl"), ".Lr5v_m3"), _x_th_36);
    [[maybe_unused]] const auto _x_th_38 = al_cons(sexp(al_sym("add-i"), int64_t{2}, int64_t{2}, int64_t{8}), _x_th_37);
    [[maybe_unused]] const auto _x_th_39 = al_cons(sexp(al_sym("b"), ".Lr5v_vec"), _x_th_38);
    [[maybe_unused]] const auto _x_th_40 = al_cons(sexp(al_sym("lbl"), ".Lr5v_m9"), _x_th_39);
    [[maybe_unused]] const auto _x_th_41 = al_cons(sexp(al_sym("add-i"), int64_t{2}, int64_t{2}, int64_t{4}), _x_th_40);
    [[maybe_unused]] const auto _x_th_42 = al_cons(sexp(al_sym("b"), ".Lr5v_avg"), _x_th_41);
    [[maybe_unused]] const auto _x_th_43 = al_cons(sexp(al_sym("lbl"), ".Lr5v_g"), _x_th_42);
    [[maybe_unused]] const auto _x_th_44 = al_cons(sexp(al_sym("cmp-i"), int64_t{3}, int64_t{4}), _x_th_43);
    [[maybe_unused]] const auto _x_th_45 = al_cons(sexp(al_sym("bcond"), "lo", ".Lr5v_zero"), _x_th_44);
    [[maybe_unused]] const auto _x_th_46 = al_cons(sexp(al_sym("movz"), int64_t{5}, int64_t{65281}, int64_t{0}), _x_th_45);
    [[maybe_unused]] const auto _x_th_47 = al_cons(sexp(al_sym("movk"), int64_t{5}, int64_t{65281}, int64_t{1}), _x_th_46);
    [[maybe_unused]] const auto _x_th_48 = al_cons(sexp(al_sym("movk"), int64_t{5}, int64_t{65285}, int64_t{2}), _x_th_47);
    [[maybe_unused]] const auto _x_th_49 = al_cons(sexp(al_sym("movk"), int64_t{5}, int64_t{65285}, int64_t{3}), _x_th_48);
    [[maybe_unused]] const auto _x_th_50 = al_cons(sexp(al_sym("movz"), int64_t{6}, int64_t{65289}, int64_t{0}), _x_th_49);
    [[maybe_unused]] const auto _x_th_51 = al_cons(sexp(al_sym("movk"), int64_t{6}, int64_t{65289}, int64_t{1}), _x_th_50);
    [[maybe_unused]] const auto _x_th_52 = al_cons(sexp(al_sym("movk"), int64_t{6}, int64_t{65293}, int64_t{2}), _x_th_51);
    [[maybe_unused]] const auto _x_th_53 = al_cons(sexp(al_sym("movk"), int64_t{6}, int64_t{65293}, int64_t{3}), _x_th_52);
    [[maybe_unused]] const auto _x_th_54 = al_cons(sexp(al_sym("str-x"), int64_t{5}, int64_t{31}, int64_t{0}), _x_th_53);
    [[maybe_unused]] const auto _x_th_55 = al_cons(sexp(al_sym("str-x"), int64_t{6}, int64_t{31}, int64_t{8}), _x_th_54);
    [[maybe_unused]] const auto _x_th_56 = al_cons(sexp(al_sym("ldr-q"), int64_t{2}, int64_t{31}, int64_t{0}), _x_th_55);
    [[maybe_unused]] const auto _x_th_57 = al_cons(sexp(al_sym("ubfm"), int64_t{7}, int64_t{3}, int64_t{2}, int64_t{63}), _x_th_56);
    [[maybe_unused]] const auto _x_th_58 = al_cons(sexp(al_sym("ubfm"), int64_t{7}, int64_t{7}, int64_t{62}, int64_t{61}), _x_th_57);
    [[maybe_unused]] const auto _x_th_59 = al_cons(sexp(al_sym("mov-rr"), int64_t{0}, int64_t{7}), _x_th_58);
    [[maybe_unused]] const auto _x_th_60 = al_cons(sexp(al_sym("lbl"), ".Lr5v_glp"), _x_th_59);
    [[maybe_unused]] const auto _x_th_61 = al_cons(sexp(al_sym("ldr-q"), int64_t{0}, int64_t{1}, int64_t{0}), _x_th_60);
    [[maybe_unused]] const auto _x_th_62 = al_cons(xa_r5a_r3(int64_t{1308622848}, int64_t{1}, int64_t{0}, int64_t{2}), _x_th_61);
    [[maybe_unused]] const auto _x_th_63 = al_cons(sexp(al_sym("v-add"), al_sym("b16"), int64_t{0}, int64_t{0}, int64_t{1}), _x_th_62);
    [[maybe_unused]] const auto _x_th_64 = al_cons(xa_r5a_r2(int64_t{1015088128}, int64_t{0}, int64_t{1}), _x_th_63);
    [[maybe_unused]] const auto _x_th_65 = al_cons(sexp(al_sym("sub-i"), int64_t{7}, int64_t{7}, int64_t{4}), _x_th_64);
    [[maybe_unused]] const auto _x_th_66 = al_cons(sexp(al_sym("cbnz"), int64_t{7}, ".Lr5v_glp"), _x_th_65);
    [[maybe_unused]] const auto _x_th_67 = al_cons(sexp(al_sym("b"), ".Lr5v_ret"), _x_th_66);
    [[maybe_unused]] const auto _x_th_68 = al_cons(sexp(al_sym("lbl"), ".Lr5v_cc"), _x_th_67);
    [[maybe_unused]] const auto _x_th_69 = al_cons(sexp(al_sym("cmp-i"), int64_t{3}, int64_t{4}), _x_th_68);
    [[maybe_unused]] const auto _x_th_70 = al_cons(sexp(al_sym("bcond"), "lo", ".Lr5v_zero"), _x_th_69);
    [[maybe_unused]] const auto _x_th_71 = al_cons(sexp(al_sym("ldr-b"), int64_t{5}, int64_t{2}, int64_t{0}), _x_th_70);
    [[maybe_unused]] const auto _x_th_72 = al_cons(sexp(al_sym("sbfm"), int64_t{5}, int64_t{5}, int64_t{0}, int64_t{7}), _x_th_71);
    [[maybe_unused]] const auto _x_th_73 = al_cons(sexp(al_sym("ubfm"), int64_t{5}, int64_t{5}, int64_t{0}, int64_t{15}), _x_th_72);
    [[maybe_unused]] const auto _x_th_74 = al_cons(xa_r5a_r2(int64_t{1308888064}, int64_t{3}, int64_t{5}), _x_th_73);
    [[maybe_unused]] const auto _x_th_75 = al_cons(sexp(al_sym("ldr-b"), int64_t{5}, int64_t{2}, int64_t{1}), _x_th_74);
    [[maybe_unused]] const auto _x_th_76 = al_cons(sexp(al_sym("sbfm"), int64_t{5}, int64_t{5}, int64_t{0}, int64_t{7}), _x_th_75);
    [[maybe_unused]] const auto _x_th_77 = al_cons(sexp(al_sym("ubfm"), int64_t{5}, int64_t{5}, int64_t{0}, int64_t{15}), _x_th_76);
    [[maybe_unused]] const auto _x_th_78 = al_cons(xa_r5a_r2(int64_t{1308888064}, int64_t{4}, int64_t{5}), _x_th_77);
    [[maybe_unused]] const auto _x_th_79 = al_cons(sexp(al_sym("ldr-b"), int64_t{5}, int64_t{2}, int64_t{2}), _x_th_78);
    [[maybe_unused]] const auto _x_th_80 = al_cons(sexp(al_sym("sbfm"), int64_t{5}, int64_t{5}, int64_t{0}, int64_t{7}), _x_th_79);
    [[maybe_unused]] const auto _x_th_81 = al_cons(sexp(al_sym("ubfm"), int64_t{5}, int64_t{5}, int64_t{0}, int64_t{15}), _x_th_80);
    [[maybe_unused]] const auto _x_th_82 = al_cons(xa_r5a_r2(int64_t{1308888064}, int64_t{5}, int64_t{5}), _x_th_81);
    [[maybe_unused]] const auto _x_th_83 = al_cons(sexp(al_sym("movz"), int64_t{5}, int64_t{255}, int64_t{1}), _x_th_82);
    [[maybe_unused]] const auto _x_th_84 = al_cons(xa_r5a_r2(int64_t{1308888064}, int64_t{6}, int64_t{5}), _x_th_83);
    [[maybe_unused]] const auto _x_th_85 = al_cons(sexp(al_sym("movz"), int64_t{5}, int64_t{255}, int64_t{0}), _x_th_84);
    [[maybe_unused]] const auto _x_th_86 = al_cons(xa_r5a_r2(int64_t{1308888064}, int64_t{7}, int64_t{5}), _x_th_85);
    [[maybe_unused]] const auto _x_th_87 = al_cons(sexp(al_sym("ubfm"), int64_t{7}, int64_t{3}, int64_t{2}, int64_t{63}), _x_th_86);
    [[maybe_unused]] const auto _x_th_88 = al_cons(sexp(al_sym("ubfm"), int64_t{7}, int64_t{7}, int64_t{62}, int64_t{61}), _x_th_87);
    [[maybe_unused]] const auto _x_th_89 = al_cons(sexp(al_sym("mov-rr"), int64_t{0}, int64_t{7}), _x_th_88);
    [[maybe_unused]] const auto _x_th_90 = al_cons(sexp(al_sym("lbl"), ".Lr5v_cclp"), _x_th_89);
    [[maybe_unused]] const auto _x_th_91 = al_cons(sexp(al_sym("ldr-q"), int64_t{0}, int64_t{1}, int64_t{0}), _x_th_90);
    [[maybe_unused]] const auto _x_th_92 = al_cons(xa_r5a_r2(int64_t{1326973952}, int64_t{1}, int64_t{0}), _x_th_91);
    [[maybe_unused]] const auto _x_th_93 = al_cons(xa_r5a_r3(int64_t{1314954240}, int64_t{2}, int64_t{1}, int64_t{3}), _x_th_92);
    [[maybe_unused]] const auto _x_th_94 = al_cons(xa_r5a_r2(int64_t{1327170560}, int64_t{2}, int64_t{2}), _x_th_93);
    [[maybe_unused]] const auto _x_th_95 = al_cons(xa_r5a_r2(int64_t{1328567296}, int64_t{2}, int64_t{2}), _x_th_94);
    [[maybe_unused]] const auto _x_th_96 = al_cons(xa_r5a_r3(int64_t{1310727168}, int64_t{2}, int64_t{2}, int64_t{6}), _x_th_95);
    [[maybe_unused]] const auto _x_th_97 = al_cons(sexp(al_sym("v-add"), al_sym("b16"), int64_t{0}, int64_t{0}, int64_t{2}), _x_th_96);
    [[maybe_unused]] const auto _x_th_98 = al_cons(xa_r5a_r3(int64_t{1314954240}, int64_t{1}, int64_t{1}, int64_t{4}), _x_th_97);
    [[maybe_unused]] const auto _x_th_99 = al_cons(xa_r5a_r2(int64_t{1327170560}, int64_t{1}, int64_t{1}), _x_th_98);
    [[maybe_unused]] const auto _x_th_100 = al_cons(xa_r5a_r2(int64_t{1326994432}, int64_t{2}, int64_t{0}), _x_th_99);
    [[maybe_unused]] const auto _x_th_101 = al_cons(xa_r5a_r2(int64_t{1326973952}, int64_t{2}, int64_t{2}), _x_th_100);
    [[maybe_unused]] const auto _x_th_102 = al_cons(xa_r5a_r2(int64_t{1865417728}, int64_t{2}, int64_t{2}), _x_th_101);
    [[maybe_unused]] const auto _x_th_103 = al_cons(xa_r5a_r3(int64_t{1314954240}, int64_t{2}, int64_t{2}, int64_t{5}), _x_th_102);
    [[maybe_unused]] const auto _x_th_104 = al_cons(xa_r5a_r2(int64_t{1327170560}, int64_t{2}, int64_t{2}), _x_th_103);
    [[maybe_unused]] const auto _x_th_105 = al_cons(xa_r5a_r3(int64_t{1314948096}, int64_t{1}, int64_t{1}, int64_t{2}), _x_th_104);
    [[maybe_unused]] const auto _x_th_106 = al_cons(xa_r5a_r3(int64_t{1310727168}, int64_t{1}, int64_t{1}, int64_t{7}), _x_th_105);
    [[maybe_unused]] const auto _x_th_107 = al_cons(sexp(al_sym("v-add"), al_sym("b16"), int64_t{0}, int64_t{0}, int64_t{1}), _x_th_106);
    [[maybe_unused]] const auto _x_th_108 = al_cons(xa_r5a_r2(int64_t{1015088128}, int64_t{0}, int64_t{1}), _x_th_107);
    [[maybe_unused]] const auto _x_th_109 = al_cons(sexp(al_sym("sub-i"), int64_t{7}, int64_t{7}, int64_t{4}), _x_th_108);
    [[maybe_unused]] const auto _x_th_110 = al_cons(sexp(al_sym("cbnz"), int64_t{7}, ".Lr5v_cclp"), _x_th_109);
    [[maybe_unused]] const auto _x_th_111 = al_cons(sexp(al_sym("b"), ".Lr5v_ret"), _x_th_110);
    [[maybe_unused]] const auto _x_th_112 = al_cons(sexp(al_sym("lbl"), ".Lr5v_vec"), _x_th_111);
    [[maybe_unused]] const auto _x_th_113 = al_cons(sexp(al_sym("cmp-i"), int64_t{3}, int64_t{4}), _x_th_112);
    [[maybe_unused]] const auto _x_th_114 = al_cons(sexp(al_sym("bcond"), "lo", ".Lr5v_zero"), _x_th_113);
    [[maybe_unused]] const auto _x_th_115 = al_cons(sexp(al_sym("ubfm"), int64_t{7}, int64_t{3}, int64_t{2}, int64_t{63}), _x_th_114);
    [[maybe_unused]] const auto _x_th_116 = al_cons(sexp(al_sym("ubfm"), int64_t{7}, int64_t{7}, int64_t{62}, int64_t{61}), _x_th_115);
    [[maybe_unused]] const auto _x_th_117 = al_cons(sexp(al_sym("mov-rr"), int64_t{0}, int64_t{7}), _x_th_116);
    [[maybe_unused]] const auto _x_th_118 = al_cons(sexp(al_sym("lbl"), ".Lr5v_veclp"), _x_th_117);
    [[maybe_unused]] const auto _x_th_119 = al_cons(sexp(al_sym("ldr-q"), int64_t{0}, int64_t{1}, int64_t{0}), _x_th_118);
    [[maybe_unused]] const auto _x_th_120 = al_cons(xa_r5a_r2(int64_t{1019282432}, int64_t{1}, int64_t{2}), _x_th_119);
    [[maybe_unused]] const auto _x_th_121 = al_cons(sexp(al_sym("v-add"), al_sym("b16"), int64_t{0}, int64_t{0}, int64_t{1}), _x_th_120);
    [[maybe_unused]] const auto _x_th_122 = al_cons(xa_r5a_r2(int64_t{1015088128}, int64_t{0}, int64_t{1}), _x_th_121);
    [[maybe_unused]] const auto _x_th_123 = al_cons(sexp(al_sym("sub-i"), int64_t{7}, int64_t{7}, int64_t{4}), _x_th_122);
    [[maybe_unused]] const auto _x_th_124 = al_cons(sexp(al_sym("cbnz"), int64_t{7}, ".Lr5v_veclp"), _x_th_123);
    [[maybe_unused]] const auto _x_th_125 = al_cons(sexp(al_sym("b"), ".Lr5v_ret"), _x_th_124);
    [[maybe_unused]] const auto _x_th_126 = al_cons(sexp(al_sym("lbl"), ".Lr5v_avg"), _x_th_125);
    [[maybe_unused]] const auto _x_th_127 = al_cons(sexp(al_sym("cmp-i"), int64_t{3}, int64_t{4}), _x_th_126);
    [[maybe_unused]] const auto _x_th_128 = al_cons(sexp(al_sym("bcond"), "lo", ".Lr5v_zero"), _x_th_127);
    [[maybe_unused]] const auto _x_th_129 = al_cons(sexp(al_sym("ubfm"), int64_t{7}, int64_t{3}, int64_t{2}, int64_t{63}), _x_th_128);
    [[maybe_unused]] const auto _x_th_130 = al_cons(sexp(al_sym("ubfm"), int64_t{7}, int64_t{7}, int64_t{62}, int64_t{61}), _x_th_129);
    [[maybe_unused]] const auto _x_th_131 = al_cons(sexp(al_sym("mov-rr"), int64_t{0}, int64_t{7}), _x_th_130);
    [[maybe_unused]] const auto _x_th_132 = al_cons(sexp(al_sym("lbl"), ".Lr5v_avglp"), _x_th_131);
    [[maybe_unused]] const auto _x_th_133 = al_cons(sexp(al_sym("ldr-q"), int64_t{0}, int64_t{1}, int64_t{0}), _x_th_132);
    [[maybe_unused]] const auto _x_th_134 = al_cons(sexp(al_sym("ldr-q"), int64_t{1}, int64_t{2}, int64_t{0}), _x_th_133);
    [[maybe_unused]] const auto _x_th_135 = al_cons(sexp(al_sym("ldur-q"), int64_t{2}, int64_t{2}, int64_t{4}), _x_th_134);
    [[maybe_unused]] const auto _x_th_136 = al_cons(xa_r5a_r3(int64_t{1847591936}, int64_t{1}, int64_t{1}, int64_t{2}), _x_th_135);
    [[maybe_unused]] const auto _x_th_137 = al_cons(sexp(al_sym("v-add"), al_sym("b16"), int64_t{0}, int64_t{0}, int64_t{1}), _x_th_136);
    [[maybe_unused]] const auto _x_th_138 = al_cons(xa_r5a_r2(int64_t{1015088128}, int64_t{0}, int64_t{1}), _x_th_137);
    [[maybe_unused]] const auto _x_th_139 = al_cons(sexp(al_sym("add-i"), int64_t{2}, int64_t{2}, int64_t{16}), _x_th_138);
    [[maybe_unused]] const auto _x_th_140 = al_cons(sexp(al_sym("sub-i"), int64_t{7}, int64_t{7}, int64_t{4}), _x_th_139);
    [[maybe_unused]] const auto _x_th_141 = al_cons(sexp(al_sym("cbnz"), int64_t{7}, ".Lr5v_avglp"), _x_th_140);
    [[maybe_unused]] const auto _x_th_142 = al_cons(sexp(al_sym("b"), ".Lr5v_ret"), _x_th_141);
    [[maybe_unused]] const auto _x_th_143 = al_cons(sexp(al_sym("lbl"), ".Lr5v_m11"), _x_th_142);
    [[maybe_unused]] const auto _x_th_144 = al_cons(sexp(al_sym("mov-rr"), int64_t{0}, int64_t{3}), _x_th_143);
    [[maybe_unused]] const auto _x_th_145 = al_cons(sexp(al_sym("sub-i"), int64_t{8}, int64_t{1}, int64_t{4}), _x_th_144);
    [[maybe_unused]] const auto _x_th_146 = al_cons(xa_r5a_r2(int64_t{3175088128LL}, int64_t{0}, int64_t{8}), _x_th_145);
    [[maybe_unused]] const auto _x_th_147 = al_cons(sexp(al_sym("lbl"), ".Lr5v_m11lp"), _x_th_146);
    [[maybe_unused]] const auto _x_th_148 = al_cons(xa_r5a_r2(int64_t{3175088128LL}, int64_t{1}, int64_t{2}), _x_th_147);
    [[maybe_unused]] const auto _x_th_149 = al_cons(sexp(al_sym("add-i"), int64_t{8}, int64_t{2}, int64_t{4}), _x_th_148);
    [[maybe_unused]] const auto _x_th_150 = al_cons(xa_r5a_r2(int64_t{3175088128LL}, int64_t{2}, int64_t{8}), _x_th_149);
    [[maybe_unused]] const auto _x_th_151 = al_cons(xa_r5a_r2(int64_t{3175088128LL}, int64_t{3}, int64_t{1}), _x_th_150);
    [[maybe_unused]] const auto _x_th_152 = al_cons(xa_r5a_r3(int64_t{1847620608}, int64_t{4}, int64_t{2}, int64_t{1}), _x_th_151);
    [[maybe_unused]] const auto _x_th_153 = al_cons(xa_r5a_r2(int64_t{774912000}, int64_t{4}, int64_t{4}), _x_th_152);
    [[maybe_unused]] const auto _x_th_154 = al_cons(sexp(al_sym("v-umov-s"), int64_t{9}, int64_t{4}, int64_t{0}), _x_th_153);
    [[maybe_unused]] const auto _x_th_155 = al_cons(xa_r5a_r3(int64_t{1847620608}, int64_t{5}, int64_t{0}, int64_t{1}), _x_th_154);
    [[maybe_unused]] const auto _x_th_156 = al_cons(xa_r5a_r2(int64_t{774912000}, int64_t{5}, int64_t{5}), _x_th_155);
    [[maybe_unused]] const auto _x_th_157 = al_cons(sexp(al_sym("v-umov-s"), int64_t{10}, int64_t{5}, int64_t{0}), _x_th_156);
    [[maybe_unused]] const auto _x_th_158 = al_cons(sexp(al_sym("cmp-r"), int64_t{9}, int64_t{10}), _x_th_157);
    [[maybe_unused]] const auto _x_th_159 = al_cons(sexp(al_sym("bcond"), "lo", ".Lr5v_m11l"), _x_th_158);
    [[maybe_unused]] const auto _x_th_160 = al_cons(sexp(al_sym("v-mov"), int64_t{0}, int64_t{2}), _x_th_159);
    [[maybe_unused]] const auto _x_th_161 = al_cons(sexp(al_sym("lbl"), ".Lr5v_m11l"), _x_th_160);
    [[maybe_unused]] const auto _x_th_162 = al_cons(sexp(al_sym("v-add"), al_sym("b16"), int64_t{0}, int64_t{0}, int64_t{3}), _x_th_161);
    [[maybe_unused]] const auto _x_th_163 = al_cons(xa_r5a_r2(int64_t{3170893824LL}, int64_t{0}, int64_t{1}), _x_th_162);
    [[maybe_unused]] const auto _x_th_164 = al_cons(sexp(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{4}), _x_th_163);
    [[maybe_unused]] const auto _x_th_165 = al_cons(sexp(al_sym("add-i"), int64_t{2}, int64_t{2}, int64_t{4}), _x_th_164);
    [[maybe_unused]] const auto _x_th_166 = al_cons(sexp(al_sym("sub-i"), int64_t{3}, int64_t{3}, int64_t{1}), _x_th_165);
    [[maybe_unused]] const auto _x_th_167 = al_cons(sexp(al_sym("cbnz"), int64_t{3}, ".Lr5v_m11lp"), _x_th_166);
    [[maybe_unused]] const auto _x_th_168 = al_cons(sexp(al_sym("b"), ".Lr5v_ret"), _x_th_167);
    [[maybe_unused]] const auto _x_th_169 = al_cons(sexp(al_sym("lbl"), ".Lr5v_m1"), _x_th_168);
    [[maybe_unused]] const auto _x_th_170 = al_cons(sexp(al_sym("mov-rr"), int64_t{0}, int64_t{3}), _x_th_169);
    [[maybe_unused]] const auto _x_th_171 = al_cons(sexp(al_sym("sub-i"), int64_t{8}, int64_t{1}, int64_t{4}), _x_th_170);
    [[maybe_unused]] const auto _x_th_172 = al_cons(xa_r5a_r2(int64_t{3175088128LL}, int64_t{0}, int64_t{8}), _x_th_171);
    [[maybe_unused]] const auto _x_th_173 = al_cons(sexp(al_sym("lbl"), ".Lr5v_m1lp"), _x_th_172);
    [[maybe_unused]] const auto _x_th_174 = al_cons(xa_r5a_r2(int64_t{3175088128LL}, int64_t{1}, int64_t{1}), _x_th_173);
    [[maybe_unused]] const auto _x_th_175 = al_cons(sexp(al_sym("v-add"), al_sym("b16"), int64_t{0}, int64_t{0}, int64_t{1}), _x_th_174);
    [[maybe_unused]] const auto _x_th_176 = al_cons(xa_r5a_r2(int64_t{3170893824LL}, int64_t{0}, int64_t{1}), _x_th_175);
    [[maybe_unused]] const auto _x_th_177 = al_cons(sexp(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{4}), _x_th_176);
    [[maybe_unused]] const auto _x_th_178 = al_cons(sexp(al_sym("sub-i"), int64_t{3}, int64_t{3}, int64_t{1}), _x_th_177);
    [[maybe_unused]] const auto _x_th_179 = al_cons(sexp(al_sym("cbnz"), int64_t{3}, ".Lr5v_m1lp"), _x_th_178);
    [[maybe_unused]] const auto _x_th_180 = al_cons(sexp(al_sym("b"), ".Lr5v_ret"), _x_th_179);
    [[maybe_unused]] const auto _x_th_181 = al_cons(sexp(al_sym("lbl"), ".Lr5v_m7"), _x_th_180);
    [[maybe_unused]] const auto _x_th_182 = al_cons(sexp(al_sym("mov-rr"), int64_t{0}, int64_t{3}), _x_th_181);
    [[maybe_unused]] const auto _x_th_183 = al_cons(sexp(al_sym("sub-i"), int64_t{8}, int64_t{1}, int64_t{4}), _x_th_182);
    [[maybe_unused]] const auto _x_th_184 = al_cons(xa_r5a_r2(int64_t{3175088128LL}, int64_t{0}, int64_t{8}), _x_th_183);
    [[maybe_unused]] const auto _x_th_185 = al_cons(sexp(al_sym("lbl"), ".Lr5v_m7lp"), _x_th_184);
    [[maybe_unused]] const auto _x_th_186 = al_cons(sexp(al_sym("add-i"), int64_t{8}, int64_t{2}, int64_t{4}), _x_th_185);
    [[maybe_unused]] const auto _x_th_187 = al_cons(xa_r5a_r2(int64_t{3175088128LL}, int64_t{1}, int64_t{8}), _x_th_186);
    [[maybe_unused]] const auto _x_th_188 = al_cons(xa_r5a_r2(int64_t{3175088128LL}, int64_t{2}, int64_t{1}), _x_th_187);
    [[maybe_unused]] const auto _x_th_189 = al_cons(xa_r5a_r3(int64_t{1847591936}, int64_t{0}, int64_t{0}, int64_t{1}), _x_th_188);
    [[maybe_unused]] const auto _x_th_190 = al_cons(sexp(al_sym("v-add"), al_sym("b16"), int64_t{0}, int64_t{0}, int64_t{2}), _x_th_189);
    [[maybe_unused]] const auto _x_th_191 = al_cons(xa_r5a_r2(int64_t{3170893824LL}, int64_t{0}, int64_t{1}), _x_th_190);
    [[maybe_unused]] const auto _x_th_192 = al_cons(sexp(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{4}), _x_th_191);
    [[maybe_unused]] const auto _x_th_193 = al_cons(sexp(al_sym("add-i"), int64_t{2}, int64_t{2}, int64_t{4}), _x_th_192);
    [[maybe_unused]] const auto _x_th_194 = al_cons(sexp(al_sym("sub-i"), int64_t{3}, int64_t{3}, int64_t{1}), _x_th_193);
    [[maybe_unused]] const auto _x_th_195 = al_cons(sexp(al_sym("cbnz"), int64_t{3}, ".Lr5v_m7lp"), _x_th_194);
    [[maybe_unused]] const auto _x_th_196 = al_cons(sexp(al_sym("b"), ".Lr5v_ret"), _x_th_195);
    [[maybe_unused]] const auto _x_th_197 = xa_r5a_vp8l_ext_onto(_x_th_196);
    [[maybe_unused]] const auto _x_th_198 = al_cons(sexp(al_sym("lbl"), ".Lr5v_zero"), _x_th_197);
    [[maybe_unused]] const auto _x_th_199 = al_cons(sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}), _x_th_198);
    [[maybe_unused]] const auto _x_th_200 = al_cons(sexp(al_sym("lbl"), ".Lr5v_ret"), _x_th_199);
    [[maybe_unused]] const auto _x_th_201 = al_cons(sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{16}), _x_th_200);
    [[maybe_unused]] const auto _x_th_202 = al_cons(sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}), _x_th_201);
    return al_cons(sexp(al_sym("ret")), _x_th_202);
  }());
}

/// Emit `rt_r5_idct8x8_hw(x0=dp, x1=stride4, x2=cp, x3=mode) -> x0=1` (or `x0=0` if any |c| > 1023).
/// Uses 4-col NEON v-mul/v-mla in s4 (zero 16-bit pre-adds!) with exact Loeffler dot-product matrix.
// local
[[nodiscard]] AlVal xa_r5a_idct8x8_ir(auto lbl) {
  const auto a0 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_list(al_list(al_sym("lbl"), lbl));
    [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{512}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("add-i"), int64_t{4}, int64_t{31}, int64_t{256}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("mov-rr"), int64_t{5}, int64_t{2}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("movz"), int64_t{6}, int64_t{64}, int64_t{0}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("movz"), int64_t{8}, int64_t{0}, int64_t{0}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("lbl"), ".Lr5i_ld"), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("ldr-x"), int64_t{7}, int64_t{5}, int64_t{0}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("add-i"), int64_t{9}, int64_t{7}, int64_t{1024}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("orr-r"), int64_t{8}, int64_t{8}, int64_t{9}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("str-w"), int64_t{7}, int64_t{4}, int64_t{0}), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("add-i"), int64_t{5}, int64_t{5}, int64_t{8}), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("add-i"), int64_t{4}, int64_t{4}, int64_t{4}), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("sub-i"), int64_t{6}, int64_t{6}, int64_t{1}), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(sexp(al_sym("cbnz"), int64_t{6}, ".Lr5i_ld"), _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("ubfm"), int64_t{8}, int64_t{8}, int64_t{11}, int64_t{63}), _x_th_15);
    return al_cons(sexp(al_sym("cbnz"), int64_t{8}, ".Lr5i_fail"), _x_th_16);
  }();
  const auto a1 = xa_r5a_idct_pass_onto(
    a0,
    ".Lr5i_p1",
    int64_t{256},
    int64_t{0},
    int64_t{1024},
    int64_t{11}
  );
  const auto a2 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a1;
    [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("movz"), int64_t{6}, int64_t{0}, int64_t{0}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("lbl"), ".Lr5i_tr"), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("ubfm"), int64_t{7}, int64_t{6}, int64_t{3}, int64_t{5}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("ubfm"), int64_t{8}, int64_t{6}, int64_t{0}, int64_t{2}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("ubfm"), int64_t{9}, int64_t{6}, int64_t{62}, int64_t{61}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("add-i"), int64_t{10}, int64_t{31}, int64_t{0}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("add-r"), int64_t{10}, int64_t{10}, int64_t{9}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("ldr-w"), int64_t{11}, int64_t{10}, int64_t{0}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("ubfm"), int64_t{12}, int64_t{8}, int64_t{61}, int64_t{60}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("add-r"), int64_t{12}, int64_t{12}, int64_t{7}), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("ubfm"), int64_t{12}, int64_t{12}, int64_t{62}, int64_t{61}), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("add-i"), int64_t{10}, int64_t{31}, int64_t{256}), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("add-r"), int64_t{10}, int64_t{10}, int64_t{12}), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(sexp(al_sym("str-w"), int64_t{11}, int64_t{10}, int64_t{0}), _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("add-i"), int64_t{6}, int64_t{6}, int64_t{1}), _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = al_cons(sexp(al_sym("cmp-i"), int64_t{6}, int64_t{64}), _x_th_16);
    return al_cons(sexp(al_sym("bcond"), "lo", ".Lr5i_tr"), _x_th_17);
  }();
  const auto a3 = xa_r5a_idct_pass_onto(
    a2,
    ".Lr5i_p2",
    int64_t{256},
    int64_t{0},
    int64_t{131072},
    int64_t{18}
  );
  return al_reverse([&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a3;
    [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("ubfm"), int64_t{1}, int64_t{1}, int64_t{62}, int64_t{61}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("movz"), int64_t{6}, int64_t{0}, int64_t{0}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("lbl"), ".Lr5i_st"), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("movz"), int64_t{7}, int64_t{0}, int64_t{0}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("lbl"), ".Lr5i_stc"), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("ubfm"), int64_t{8}, int64_t{7}, int64_t{61}, int64_t{60}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("add-r"), int64_t{8}, int64_t{8}, int64_t{6}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("ubfm"), int64_t{8}, int64_t{8}, int64_t{62}, int64_t{61}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("add-i"), int64_t{9}, int64_t{31}, int64_t{0}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("add-r"), int64_t{9}, int64_t{9}, int64_t{8}), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("ldr-w"), int64_t{10}, int64_t{9}, int64_t{0}), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("sbfm"), int64_t{10}, int64_t{10}, int64_t{0}, int64_t{31}), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("add-i"), int64_t{10}, int64_t{10}, int64_t{128}), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(sexp(al_sym("cmp-i"), int64_t{10}, int64_t{0}), _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("bcond"), "ge", ".Lr5i_hi"), _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = al_cons(sexp(al_sym("movz"), int64_t{10}, int64_t{0}, int64_t{0}), _x_th_16);
    [[maybe_unused]] const auto _x_th_18 = al_cons(sexp(al_sym("lbl"), ".Lr5i_hi"), _x_th_17);
    [[maybe_unused]] const auto _x_th_19 = al_cons(sexp(al_sym("cmp-i"), int64_t{10}, int64_t{255}), _x_th_18);
    [[maybe_unused]] const auto _x_th_20 = al_cons(sexp(al_sym("bcond"), "le", ".Lr5i_ok"), _x_th_19);
    [[maybe_unused]] const auto _x_th_21 = al_cons(sexp(al_sym("movz"), int64_t{10}, int64_t{255}, int64_t{0}), _x_th_20);
    [[maybe_unused]] const auto _x_th_22 = al_cons(sexp(al_sym("lbl"), ".Lr5i_ok"), _x_th_21);
    [[maybe_unused]] const auto _x_th_23 = al_cons(sexp(al_sym("add-r"), int64_t{11}, int64_t{0}, int64_t{7}), _x_th_22);
    [[maybe_unused]] const auto _x_th_24 = al_cons(sexp(al_sym("str-b"), int64_t{10}, int64_t{11}, int64_t{0}), _x_th_23);
    [[maybe_unused]] const auto _x_th_25 = al_cons(sexp(al_sym("add-i"), int64_t{7}, int64_t{7}, int64_t{1}), _x_th_24);
    [[maybe_unused]] const auto _x_th_26 = al_cons(sexp(al_sym("cmp-i"), int64_t{7}, int64_t{8}), _x_th_25);
    [[maybe_unused]] const auto _x_th_27 = al_cons(sexp(al_sym("bcond"), "lo", ".Lr5i_stc"), _x_th_26);
    [[maybe_unused]] const auto _x_th_28 = al_cons(sexp(al_sym("add-r"), int64_t{0}, int64_t{0}, int64_t{1}), _x_th_27);
    [[maybe_unused]] const auto _x_th_29 = al_cons(sexp(al_sym("add-i"), int64_t{6}, int64_t{6}, int64_t{1}), _x_th_28);
    [[maybe_unused]] const auto _x_th_30 = al_cons(sexp(al_sym("cmp-i"), int64_t{6}, int64_t{8}), _x_th_29);
    [[maybe_unused]] const auto _x_th_31 = al_cons(sexp(al_sym("bcond"), "lo", ".Lr5i_st"), _x_th_30);
    [[maybe_unused]] const auto _x_th_32 = al_cons(sexp(al_sym("movz"), int64_t{0}, int64_t{1}, int64_t{0}), _x_th_31);
    [[maybe_unused]] const auto _x_th_33 = al_cons(sexp(al_sym("b"), ".Lr5i_ret"), _x_th_32);
    [[maybe_unused]] const auto _x_th_34 = al_cons(sexp(al_sym("lbl"), ".Lr5i_fail"), _x_th_33);
    [[maybe_unused]] const auto _x_th_35 = al_cons(sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}), _x_th_34);
    [[maybe_unused]] const auto _x_th_36 = al_cons(sexp(al_sym("lbl"), ".Lr5i_ret"), _x_th_35);
    [[maybe_unused]] const auto _x_th_37 = al_cons(sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{512}), _x_th_36);
    [[maybe_unused]] const auto _x_th_38 = al_cons(sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}), _x_th_37);
    return al_cons(sexp(al_sym("ret")), _x_th_38);
  }());
}

/// Helper: load signed 16-bit immediate c into GPR x14 and broadcast to NEON v28.4s.
// local
[[nodiscard]] AlVal xa_r5a_dup_s4(auto vreg, auto c, auto acc) {
  const auto a0 = al_if((c >= int64_t{0}), [&]() { return al_cons(al_list(al_sym("movz"), int64_t{14}, c, int64_t{0}), acc); }, [&]() { return al_cons(al_list(al_sym("movn"), int64_t{14}, ((int64_t{0} - c) - int64_t{1}), int64_t{0}), acc); });
  return al_cons(xa_r5a_r2(int64_t{1308888064}, vreg, int64_t{14}), a0);
}

/// Helper: compute 4-term s4 dot product dst = c0*r0 + c1*r1 + c2*r2 + c3*r3 (uses v28, x14).
// local
[[nodiscard]] AlVal xa_r5a_s4_dot4(auto acc, auto dst, auto r0, auto c0, auto r1, auto c1, auto r2, auto c2, auto r3, auto c3) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = xa_r5a_dup_s4(int64_t{28}, c0, _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("v-mul"), al_sym("s4"), dst, r0, int64_t{28}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_r5a_dup_s4(int64_t{28}, c1, _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("v-mla"), al_sym("s4"), dst, r1, int64_t{28}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = xa_r5a_dup_s4(int64_t{28}, c2, _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(al_sym("v-mla"), al_sym("s4"), dst, r2, int64_t{28}), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = xa_r5a_dup_s4(int64_t{28}, c3, _x_th_7);
  return al_cons(al_list(al_sym("v-mla"), al_sym("s4"), dst, r3, int64_t{28}), _x_th_8);
}

/// Emit one NEON 8-col (2 x 4-col) exact s4 IDCT pass from [sp+in-off] to [sp+out-off] with (bias, shift).
/// Uses ARMv8 sshr.4s (0x4F200400 | (32-shift)<<16) for exact arithmetic right shift!
// local
[[nodiscard]] AlVal xa_r5a_idct_pass_onto(auto acc, auto pfx, auto in_off, auto out_off, auto bias, auto shift) {
  const auto sshr_base = (int64_t{1327498240} | al_shl(al_fx_sub(int64_t{32}, shift), int64_t{16}));
  const auto lhead = al_cat(pfx, "_h");
  const auto a0 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("movz"), int64_t{6}, int64_t{0}, int64_t{0}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("lbl"), lhead), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("add-i"), int64_t{7}, int64_t{31}, in_off), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{6}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("ldr-q"), int64_t{0}, int64_t{7}, int64_t{0}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("ldr-q"), int64_t{1}, int64_t{7}, int64_t{32}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("ldr-q"), int64_t{2}, int64_t{7}, int64_t{64}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("ldr-q"), int64_t{3}, int64_t{7}, int64_t{96}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("ldr-q"), int64_t{4}, int64_t{7}, int64_t{128}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("ldr-q"), int64_t{5}, int64_t{7}, int64_t{160}), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("ldr-q"), int64_t{6}, int64_t{7}, int64_t{192}), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("ldr-q"), int64_t{7}, int64_t{7}, int64_t{224}), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("v-add"), al_sym("s4"), int64_t{16}, int64_t{0}, int64_t{4}), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(sexp(al_sym("v-sub"), al_sym("s4"), int64_t{17}, int64_t{0}, int64_t{4}), _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = xa_r5a_dup_s4(int64_t{28}, int64_t{8192}, _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = al_cons(sexp(al_sym("v-mul"), al_sym("s4"), int64_t{16}, int64_t{16}, int64_t{28}), _x_th_16);
    [[maybe_unused]] const auto _x_th_18 = al_cons(sexp(al_sym("v-mul"), al_sym("s4"), int64_t{17}, int64_t{17}, int64_t{28}), _x_th_17);
    [[maybe_unused]] const auto _x_th_19 = xa_r5a_dup_s4(int64_t{28}, int64_t{4433}, _x_th_18);
    [[maybe_unused]] const auto _x_th_20 = al_cons(sexp(al_sym("v-mul"), al_sym("s4"), int64_t{18}, int64_t{2}, int64_t{28}), _x_th_19);
    [[maybe_unused]] const auto _x_th_21 = al_cons(sexp(al_sym("v-mul"), al_sym("s4"), int64_t{19}, int64_t{6}, int64_t{28}), _x_th_20);
    [[maybe_unused]] const auto _x_th_22 = xa_r5a_dup_s4(int64_t{28}, int64_t{-10704}, _x_th_21);
    [[maybe_unused]] const auto _x_th_23 = al_cons(sexp(al_sym("v-mla"), al_sym("s4"), int64_t{18}, int64_t{6}, int64_t{28}), _x_th_22);
    [[maybe_unused]] const auto _x_th_24 = xa_r5a_dup_s4(int64_t{28}, int64_t{10703}, _x_th_23);
    [[maybe_unused]] const auto _x_th_25 = al_cons(sexp(al_sym("v-mla"), al_sym("s4"), int64_t{19}, int64_t{2}, int64_t{28}), _x_th_24);
    [[maybe_unused]] const auto _x_th_26 = al_cons(sexp(al_sym("v-add"), al_sym("s4"), int64_t{20}, int64_t{16}, int64_t{19}), _x_th_25);
    [[maybe_unused]] const auto _x_th_27 = al_cons(sexp(al_sym("v-sub"), al_sym("s4"), int64_t{21}, int64_t{16}, int64_t{19}), _x_th_26);
    [[maybe_unused]] const auto _x_th_28 = al_cons(sexp(al_sym("v-add"), al_sym("s4"), int64_t{22}, int64_t{17}, int64_t{18}), _x_th_27);
    return al_cons(sexp(al_sym("v-sub"), al_sym("s4"), int64_t{23}, int64_t{17}, int64_t{18}), _x_th_28);
  }();
  const auto a1 = xa_r5a_s4_dot4(
    a0,
    int64_t{24},
    int64_t{7},
    int64_t{-11363},
    int64_t{5},
    int64_t{9633},
    int64_t{3},
    int64_t{-6436},
    int64_t{1},
    int64_t{2260}
  );
  const auto a2 = xa_r5a_s4_dot4(
    a1,
    int64_t{25},
    int64_t{7},
    int64_t{9633},
    int64_t{5},
    int64_t{2261},
    int64_t{3},
    int64_t{-11362},
    int64_t{1},
    int64_t{6437}
  );
  const auto a3 = xa_r5a_s4_dot4(
    a2,
    int64_t{26},
    int64_t{7},
    int64_t{-6436},
    int64_t{5},
    int64_t{-11362},
    int64_t{3},
    int64_t{-2259},
    int64_t{1},
    int64_t{9633}
  );
  const auto a4 = xa_r5a_s4_dot4(
    a3,
    int64_t{27},
    int64_t{7},
    int64_t{2260},
    int64_t{5},
    int64_t{6437},
    int64_t{3},
    int64_t{9633},
    int64_t{1},
    int64_t{11363}
  );
  const auto a5 = [&]() -> AlVal {
    const auto b0 = al_if((bias <= int64_t{65535}), [&]() { return al_cons(al_list(al_sym("movz"), int64_t{14}, bias, int64_t{0}), a4); }, [&]() { return al_cons(al_list(al_sym("movz"), int64_t{14}, al_shr(bias, int64_t{16}), int64_t{1}), a4); });
    [[maybe_unused]] const auto _x_th_1 = b0;
    [[maybe_unused]] const auto _x_th_2 = al_cons(xa_r5a_r2(int64_t{1308888064}, int64_t{28}, int64_t{14}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("v-add"), al_sym("s4"), int64_t{20}, int64_t{20}, int64_t{28}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("v-add"), al_sym("s4"), int64_t{21}, int64_t{21}, int64_t{28}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("v-add"), al_sym("s4"), int64_t{22}, int64_t{22}, int64_t{28}), _x_th_4);
    return al_cons(sexp(al_sym("v-add"), al_sym("s4"), int64_t{23}, int64_t{23}, int64_t{28}), _x_th_5);
  }();
  [[maybe_unused]] const auto _x_th_1 = a5;
  [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("add-i"), int64_t{7}, int64_t{31}, out_off), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{6}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("v-add"), al_sym("s4"), int64_t{0}, int64_t{20}, int64_t{27}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(xa_r5a_r2(sshr_base, int64_t{0}, int64_t{0}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("str-q"), int64_t{0}, int64_t{7}, int64_t{0}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("v-sub"), al_sym("s4"), int64_t{0}, int64_t{20}, int64_t{27}), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(xa_r5a_r2(sshr_base, int64_t{0}, int64_t{0}), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("str-q"), int64_t{0}, int64_t{7}, int64_t{224}), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("v-add"), al_sym("s4"), int64_t{0}, int64_t{22}, int64_t{26}), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = al_cons(xa_r5a_r2(sshr_base, int64_t{0}, int64_t{0}), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("str-q"), int64_t{0}, int64_t{7}, int64_t{32}), _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("v-sub"), al_sym("s4"), int64_t{0}, int64_t{22}, int64_t{26}), _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = al_cons(xa_r5a_r2(sshr_base, int64_t{0}, int64_t{0}), _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = al_cons(sexp(al_sym("str-q"), int64_t{0}, int64_t{7}, int64_t{192}), _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("v-add"), al_sym("s4"), int64_t{0}, int64_t{23}, int64_t{25}), _x_th_15);
  [[maybe_unused]] const auto _x_th_17 = al_cons(xa_r5a_r2(sshr_base, int64_t{0}, int64_t{0}), _x_th_16);
  [[maybe_unused]] const auto _x_th_18 = al_cons(sexp(al_sym("str-q"), int64_t{0}, int64_t{7}, int64_t{64}), _x_th_17);
  [[maybe_unused]] const auto _x_th_19 = al_cons(sexp(al_sym("v-sub"), al_sym("s4"), int64_t{0}, int64_t{23}, int64_t{25}), _x_th_18);
  [[maybe_unused]] const auto _x_th_20 = al_cons(xa_r5a_r2(sshr_base, int64_t{0}, int64_t{0}), _x_th_19);
  [[maybe_unused]] const auto _x_th_21 = al_cons(sexp(al_sym("str-q"), int64_t{0}, int64_t{7}, int64_t{160}), _x_th_20);
  [[maybe_unused]] const auto _x_th_22 = al_cons(sexp(al_sym("v-add"), al_sym("s4"), int64_t{0}, int64_t{21}, int64_t{24}), _x_th_21);
  [[maybe_unused]] const auto _x_th_23 = al_cons(xa_r5a_r2(sshr_base, int64_t{0}, int64_t{0}), _x_th_22);
  [[maybe_unused]] const auto _x_th_24 = al_cons(sexp(al_sym("str-q"), int64_t{0}, int64_t{7}, int64_t{96}), _x_th_23);
  [[maybe_unused]] const auto _x_th_25 = al_cons(sexp(al_sym("v-sub"), al_sym("s4"), int64_t{0}, int64_t{21}, int64_t{24}), _x_th_24);
  [[maybe_unused]] const auto _x_th_26 = al_cons(xa_r5a_r2(sshr_base, int64_t{0}, int64_t{0}), _x_th_25);
  [[maybe_unused]] const auto _x_th_27 = al_cons(sexp(al_sym("str-q"), int64_t{0}, int64_t{7}, int64_t{128}), _x_th_26);
  [[maybe_unused]] const auto _x_th_28 = al_cons(sexp(al_sym("add-i"), int64_t{6}, int64_t{6}, int64_t{16}), _x_th_27);
  [[maybe_unused]] const auto _x_th_29 = al_cons(sexp(al_sym("cmp-i"), int64_t{6}, int64_t{32}), _x_th_28);
  return al_cons(al_list(al_sym("bcond"), "lo", lhead), _x_th_29);
}

/// Emit one NEON 8-col (2 x 4-col) exact s4 FDCT pass from [sp+in-off] to [sp+out-off] (Pass 1 when p2=nil, Pass 2 when p2=t).
// local
[[nodiscard]] AlVal xa_r5a_fdct_pass_onto(auto acc, auto pfx, auto in_off, auto out_off, auto p2) {
  const auto bias = (al_truthy(p2) ? int64_t{16384} : int64_t{1024});
  const auto sh = (al_truthy(p2) ? int64_t{15} : int64_t{11});
  const auto sshr_ac = (int64_t{1327498240} | al_shl(al_fx_sub(int64_t{32}, sh), int64_t{16}));
  const auto sshr_2 = (int64_t{1327498240} | al_shl(int64_t{30}, int64_t{16}));
  const auto shl_2 = (int64_t{1327518720} | al_shl(int64_t{2}, int64_t{16}));
  const auto lhead = al_cat(pfx, "_h");
  const auto a0 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("movz"), int64_t{6}, int64_t{0}, int64_t{0}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("lbl"), lhead), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("add-i"), int64_t{7}, int64_t{31}, in_off), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{6}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("ldr-q"), int64_t{0}, int64_t{7}, int64_t{0}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("ldr-q"), int64_t{1}, int64_t{7}, int64_t{32}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("ldr-q"), int64_t{2}, int64_t{7}, int64_t{64}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("ldr-q"), int64_t{3}, int64_t{7}, int64_t{96}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("ldr-q"), int64_t{4}, int64_t{7}, int64_t{128}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("ldr-q"), int64_t{5}, int64_t{7}, int64_t{160}), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("ldr-q"), int64_t{6}, int64_t{7}, int64_t{192}), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("ldr-q"), int64_t{7}, int64_t{7}, int64_t{224}), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("v-add"), al_sym("s4"), int64_t{16}, int64_t{0}, int64_t{7}), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(sexp(al_sym("v-sub"), al_sym("s4"), int64_t{20}, int64_t{0}, int64_t{7}), _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("v-add"), al_sym("s4"), int64_t{17}, int64_t{1}, int64_t{6}), _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = al_cons(sexp(al_sym("v-sub"), al_sym("s4"), int64_t{21}, int64_t{1}, int64_t{6}), _x_th_16);
    [[maybe_unused]] const auto _x_th_18 = al_cons(sexp(al_sym("v-add"), al_sym("s4"), int64_t{18}, int64_t{2}, int64_t{5}), _x_th_17);
    [[maybe_unused]] const auto _x_th_19 = al_cons(sexp(al_sym("v-sub"), al_sym("s4"), int64_t{22}, int64_t{2}, int64_t{5}), _x_th_18);
    [[maybe_unused]] const auto _x_th_20 = al_cons(sexp(al_sym("v-add"), al_sym("s4"), int64_t{19}, int64_t{3}, int64_t{4}), _x_th_19);
    [[maybe_unused]] const auto _x_th_21 = al_cons(sexp(al_sym("v-sub"), al_sym("s4"), int64_t{23}, int64_t{3}, int64_t{4}), _x_th_20);
    [[maybe_unused]] const auto _x_th_22 = al_cons(sexp(al_sym("v-add"), al_sym("s4"), int64_t{0}, int64_t{16}, int64_t{19}), _x_th_21);
    [[maybe_unused]] const auto _x_th_23 = al_cons(sexp(al_sym("v-sub"), al_sym("s4"), int64_t{1}, int64_t{16}, int64_t{19}), _x_th_22);
    [[maybe_unused]] const auto _x_th_24 = al_cons(sexp(al_sym("v-add"), al_sym("s4"), int64_t{2}, int64_t{17}, int64_t{18}), _x_th_23);
    [[maybe_unused]] const auto _x_th_25 = al_cons(sexp(al_sym("v-sub"), al_sym("s4"), int64_t{3}, int64_t{17}, int64_t{18}), _x_th_24);
    [[maybe_unused]] const auto _x_th_26 = al_cons(al_list(al_sym("add-i"), int64_t{7}, int64_t{31}, out_off), _x_th_25);
    [[maybe_unused]] const auto _x_th_27 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{6}), _x_th_26);
    [[maybe_unused]] const auto _x_th_28 = al_cons(sexp(al_sym("v-add"), al_sym("s4"), int64_t{4}, int64_t{0}, int64_t{2}), _x_th_27);
    return al_cons(sexp(al_sym("v-sub"), al_sym("s4"), int64_t{5}, int64_t{0}, int64_t{2}), _x_th_28);
  }();
  const auto a1 = [&]() -> AlVal {
    if (al_truthy(p2)) {
      [[maybe_unused]] const auto _x_th_1 = a0;
      [[maybe_unused]] const auto _x_th_2 = xa_r5a_dup_s4(int64_t{28}, int64_t{2}, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("v-add"), al_sym("s4"), int64_t{4}, int64_t{4}, int64_t{28}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("v-add"), al_sym("s4"), int64_t{5}, int64_t{5}, int64_t{28}), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = al_cons(xa_r5a_r2(sshr_2, int64_t{4}, int64_t{4}), _x_th_4);
      return al_cons(xa_r5a_r2(sshr_2, int64_t{5}, int64_t{5}), _x_th_5);
    } else {
      [[maybe_unused]] const auto _x_th_1 = a0;
      [[maybe_unused]] const auto _x_th_2 = al_cons(xa_r5a_r2(shl_2, int64_t{4}, int64_t{4}), _x_th_1);
      return al_cons(xa_r5a_r2(shl_2, int64_t{5}, int64_t{5}), _x_th_2);
    }
  }();
  const auto a2 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a1;
    [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("str-q"), int64_t{4}, int64_t{7}, int64_t{0}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("str-q"), int64_t{5}, int64_t{7}, int64_t{128}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_r5a_dup_s4(int64_t{28}, int64_t{4433}, _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("v-mul"), al_sym("s4"), int64_t{4}, int64_t{3}, int64_t{28}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("v-mul"), al_sym("s4"), int64_t{5}, int64_t{1}, int64_t{28}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = xa_r5a_dup_s4(int64_t{28}, int64_t{10703}, _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("v-mla"), al_sym("s4"), int64_t{4}, int64_t{1}, int64_t{28}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = xa_r5a_dup_s4(int64_t{28}, int64_t{-10704}, _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("v-mla"), al_sym("s4"), int64_t{5}, int64_t{3}, int64_t{28}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = xa_r5a_dup_s4(int64_t{28}, bias, _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("v-add"), al_sym("s4"), int64_t{4}, int64_t{4}, int64_t{28}), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("v-add"), al_sym("s4"), int64_t{5}, int64_t{5}, int64_t{28}), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(xa_r5a_r2(sshr_ac, int64_t{4}, int64_t{4}), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(xa_r5a_r2(sshr_ac, int64_t{5}, int64_t{5}), _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("str-q"), int64_t{4}, int64_t{7}, int64_t{64}), _x_th_15);
    return al_cons(sexp(al_sym("str-q"), int64_t{5}, int64_t{7}, int64_t{192}), _x_th_16);
  }();
  const auto a3 = xa_r5a_s4_dot4(
    a2,
    int64_t{24},
    int64_t{23},
    int64_t{-11363},
    int64_t{22},
    int64_t{9633},
    int64_t{21},
    int64_t{-6436},
    int64_t{20},
    int64_t{2260}
  );
  const auto a4 = xa_r5a_s4_dot4(
    a3,
    int64_t{25},
    int64_t{23},
    int64_t{9633},
    int64_t{22},
    int64_t{2261},
    int64_t{21},
    int64_t{-11362},
    int64_t{20},
    int64_t{6437}
  );
  const auto a5 = xa_r5a_s4_dot4(
    a4,
    int64_t{26},
    int64_t{23},
    int64_t{-6436},
    int64_t{22},
    int64_t{-11362},
    int64_t{21},
    int64_t{-2259},
    int64_t{20},
    int64_t{9633}
  );
  const auto a6 = xa_r5a_s4_dot4(
    a5,
    int64_t{27},
    int64_t{23},
    int64_t{2260},
    int64_t{22},
    int64_t{6437},
    int64_t{21},
    int64_t{9633},
    int64_t{20},
    int64_t{11363}
  );
  [[maybe_unused]] const auto _x_th_1 = a6;
  [[maybe_unused]] const auto _x_th_2 = xa_r5a_dup_s4(int64_t{28}, bias, _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("v-add"), al_sym("s4"), int64_t{24}, int64_t{24}, int64_t{28}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(xa_r5a_r2(sshr_ac, int64_t{24}, int64_t{24}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("str-q"), int64_t{24}, int64_t{7}, int64_t{224}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("v-add"), al_sym("s4"), int64_t{25}, int64_t{25}, int64_t{28}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(xa_r5a_r2(sshr_ac, int64_t{25}, int64_t{25}), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("str-q"), int64_t{25}, int64_t{7}, int64_t{160}), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("v-add"), al_sym("s4"), int64_t{26}, int64_t{26}, int64_t{28}), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = al_cons(xa_r5a_r2(sshr_ac, int64_t{26}, int64_t{26}), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("str-q"), int64_t{26}, int64_t{7}, int64_t{96}), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("v-add"), al_sym("s4"), int64_t{27}, int64_t{27}, int64_t{28}), _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = al_cons(xa_r5a_r2(sshr_ac, int64_t{27}, int64_t{27}), _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("str-q"), int64_t{27}, int64_t{7}, int64_t{32}), _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = al_cons(sexp(al_sym("add-i"), int64_t{6}, int64_t{6}, int64_t{16}), _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("cmp-i"), int64_t{6}, int64_t{32}), _x_th_15);
  return al_cons(al_list(al_sym("bcond"), "lo", lhead), _x_th_16);
}

/// Emit `rt_r5_fdct8x8_hw(x0=wsp, x1=coff, x2=sp, x3=stride, x4=qp, x5=rtab) -> x0=1` (zero divides, zero x16).
// local
[[nodiscard]] AlVal xa_r5a_fdct8x8_ir(auto lbl) {
  const auto a0 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_list(al_list(al_sym("lbl"), lbl));
    [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{512}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("movz"), int64_t{6}, int64_t{0}, int64_t{0}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("lbl"), ".Lr5f_ldr"), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("movz"), int64_t{7}, int64_t{0}, int64_t{0}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("lbl"), ".Lr5f_ldc"), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("add-r"), int64_t{8}, int64_t{2}, int64_t{7}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("ldr-b"), int64_t{9}, int64_t{8}, int64_t{0}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("sub-i"), int64_t{9}, int64_t{9}, int64_t{128}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("ubfm"), int64_t{10}, int64_t{7}, int64_t{61}, int64_t{60}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("add-r"), int64_t{10}, int64_t{10}, int64_t{6}), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("ubfm"), int64_t{10}, int64_t{10}, int64_t{62}, int64_t{61}), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("add-i"), int64_t{11}, int64_t{31}, int64_t{256}), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("add-r"), int64_t{11}, int64_t{11}, int64_t{10}), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(sexp(al_sym("str-w"), int64_t{9}, int64_t{11}, int64_t{0}), _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("add-i"), int64_t{7}, int64_t{7}, int64_t{1}), _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = al_cons(sexp(al_sym("cmp-i"), int64_t{7}, int64_t{8}), _x_th_16);
    [[maybe_unused]] const auto _x_th_18 = al_cons(sexp(al_sym("bcond"), "lo", ".Lr5f_ldc"), _x_th_17);
    [[maybe_unused]] const auto _x_th_19 = al_cons(sexp(al_sym("add-r"), int64_t{2}, int64_t{2}, int64_t{3}), _x_th_18);
    [[maybe_unused]] const auto _x_th_20 = al_cons(sexp(al_sym("add-i"), int64_t{6}, int64_t{6}, int64_t{1}), _x_th_19);
    [[maybe_unused]] const auto _x_th_21 = al_cons(sexp(al_sym("cmp-i"), int64_t{6}, int64_t{8}), _x_th_20);
    return al_cons(sexp(al_sym("bcond"), "lo", ".Lr5f_ldr"), _x_th_21);
  }();
  const auto a1 = xa_r5a_fdct_pass_onto(a0, ".Lr5f_p1", int64_t{256}, int64_t{0}, nullptr);
  const auto a2 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a1;
    [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("movz"), int64_t{6}, int64_t{0}, int64_t{0}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("lbl"), ".Lr5f_tr"), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("ubfm"), int64_t{7}, int64_t{6}, int64_t{3}, int64_t{5}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("ubfm"), int64_t{8}, int64_t{6}, int64_t{0}, int64_t{2}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("ubfm"), int64_t{9}, int64_t{6}, int64_t{62}, int64_t{61}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("add-i"), int64_t{10}, int64_t{31}, int64_t{0}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("add-r"), int64_t{10}, int64_t{10}, int64_t{9}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("ldr-w"), int64_t{11}, int64_t{10}, int64_t{0}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("ubfm"), int64_t{12}, int64_t{8}, int64_t{61}, int64_t{60}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("add-r"), int64_t{12}, int64_t{12}, int64_t{7}), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("ubfm"), int64_t{12}, int64_t{12}, int64_t{62}, int64_t{61}), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("add-i"), int64_t{10}, int64_t{31}, int64_t{256}), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("add-r"), int64_t{10}, int64_t{10}, int64_t{12}), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(sexp(al_sym("str-w"), int64_t{11}, int64_t{10}, int64_t{0}), _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("add-i"), int64_t{6}, int64_t{6}, int64_t{1}), _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = al_cons(sexp(al_sym("cmp-i"), int64_t{6}, int64_t{64}), _x_th_16);
    return al_cons(sexp(al_sym("bcond"), "lo", ".Lr5f_tr"), _x_th_17);
  }();
  const auto a3 = xa_r5a_fdct_pass_onto(a2, ".Lr5f_p2", int64_t{256}, int64_t{0}, true);
  return al_reverse([&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a3;
    [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("ubfm"), int64_t{1}, int64_t{1}, int64_t{61}, int64_t{60}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("add-r"), int64_t{1}, int64_t{0}, int64_t{1}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("movz"), int64_t{6}, int64_t{0}, int64_t{0}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("movz"), int64_t{15}, int64_t{0}, int64_t{0}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("lbl"), ".Lr5f_q"), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("ubfm"), int64_t{7}, int64_t{6}, int64_t{62}, int64_t{61}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("add-i"), int64_t{8}, int64_t{31}, int64_t{0}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("add-r"), int64_t{8}, int64_t{8}, int64_t{7}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("ldr-w"), int64_t{9}, int64_t{8}, int64_t{0}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("sbfm"), int64_t{9}, int64_t{9}, int64_t{0}, int64_t{31}), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("ubfm"), int64_t{7}, int64_t{6}, int64_t{61}, int64_t{60}), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("add-r"), int64_t{8}, int64_t{4}, int64_t{7}), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("ldr-x"), int64_t{10}, int64_t{8}, int64_t{0}), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(sexp(al_sym("movz"), int64_t{11}, int64_t{0}, int64_t{0}), _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("cmp-i"), int64_t{9}, int64_t{0}), _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = al_cons(sexp(al_sym("bcond"), "ge", ".Lr5f_pos"), _x_th_16);
    [[maybe_unused]] const auto _x_th_18 = al_cons(sexp(al_sym("sub-r"), int64_t{9}, int64_t{31}, int64_t{9}), _x_th_17);
    [[maybe_unused]] const auto _x_th_19 = al_cons(sexp(al_sym("movz"), int64_t{11}, int64_t{1}, int64_t{0}), _x_th_18);
    [[maybe_unused]] const auto _x_th_20 = al_cons(sexp(al_sym("lbl"), ".Lr5f_pos"), _x_th_19);
    [[maybe_unused]] const auto _x_th_21 = al_cons(sexp(al_sym("ubfm"), int64_t{12}, int64_t{10}, int64_t{62}, int64_t{61}), _x_th_20);
    [[maybe_unused]] const auto _x_th_22 = al_cons(sexp(al_sym("add-r"), int64_t{9}, int64_t{9}, int64_t{12}), _x_th_21);
    [[maybe_unused]] const auto _x_th_23 = al_cons(sexp(al_sym("ubfm"), int64_t{9}, int64_t{9}, int64_t{3}, int64_t{63}), _x_th_22);
    [[maybe_unused]] const auto _x_th_24 = al_cons(sexp(al_sym("add-r"), int64_t{12}, int64_t{5}, int64_t{12}), _x_th_23);
    [[maybe_unused]] const auto _x_th_25 = al_cons(sexp(al_sym("ldr-w"), int64_t{12}, int64_t{12}, int64_t{0}), _x_th_24);
    [[maybe_unused]] const auto _x_th_26 = al_cons(sexp(al_sym("mul"), int64_t{9}, int64_t{9}, int64_t{12}), _x_th_25);
    [[maybe_unused]] const auto _x_th_27 = al_cons(sexp(al_sym("ubfm"), int64_t{9}, int64_t{9}, int64_t{24}, int64_t{63}), _x_th_26);
    [[maybe_unused]] const auto _x_th_28 = al_cons(sexp(al_sym("cbz"), int64_t{11}, ".Lr5f_sgn"), _x_th_27);
    [[maybe_unused]] const auto _x_th_29 = al_cons(sexp(al_sym("sub-r"), int64_t{9}, int64_t{31}, int64_t{9}), _x_th_28);
    [[maybe_unused]] const auto _x_th_30 = al_cons(sexp(al_sym("lbl"), ".Lr5f_sgn"), _x_th_29);
    [[maybe_unused]] const auto _x_th_31 = al_cons(sexp(al_sym("ubfm"), int64_t{12}, int64_t{6}, int64_t{3}, int64_t{5}), _x_th_30);
    [[maybe_unused]] const auto _x_th_32 = al_cons(sexp(al_sym("ubfm"), int64_t{13}, int64_t{6}, int64_t{0}, int64_t{2}), _x_th_31);
    [[maybe_unused]] const auto _x_th_33 = al_cons(sexp(al_sym("add-r"), int64_t{14}, int64_t{12}, int64_t{13}), _x_th_32);
    [[maybe_unused]] const auto _x_th_34 = al_cons(sexp(al_sym("cmp-i"), int64_t{14}, int64_t{7}), _x_th_33);
    [[maybe_unused]] const auto _x_th_35 = al_cons(sexp(al_sym("bcond"), "gt", ".Lr5f_hi"), _x_th_34);
    [[maybe_unused]] const auto _x_th_36 = al_cons(sexp(al_sym("add-i"), int64_t{7}, int64_t{14}, int64_t{1}), _x_th_35);
    [[maybe_unused]] const auto _x_th_37 = al_cons(sexp(al_sym("mul"), int64_t{7}, int64_t{14}, int64_t{7}), _x_th_36);
    [[maybe_unused]] const auto _x_th_38 = al_cons(sexp(al_sym("ubfm"), int64_t{7}, int64_t{7}, int64_t{1}, int64_t{63}), _x_th_37);
    [[maybe_unused]] const auto _x_th_39 = al_cons(sexp(al_sym("ubfm"), int64_t{10}, int64_t{14}, int64_t{0}, int64_t{0}), _x_th_38);
    [[maybe_unused]] const auto _x_th_40 = al_cons(sexp(al_sym("cbnz"), int64_t{10}, ".Lr5f_lo1"), _x_th_39);
    [[maybe_unused]] const auto _x_th_41 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{13}), _x_th_40);
    [[maybe_unused]] const auto _x_th_42 = al_cons(sexp(al_sym("b"), ".Lr5f_zok"), _x_th_41);
    [[maybe_unused]] const auto _x_th_43 = al_cons(sexp(al_sym("lbl"), ".Lr5f_lo1"), _x_th_42);
    [[maybe_unused]] const auto _x_th_44 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{12}), _x_th_43);
    [[maybe_unused]] const auto _x_th_45 = al_cons(sexp(al_sym("b"), ".Lr5f_zok"), _x_th_44);
    [[maybe_unused]] const auto _x_th_46 = al_cons(sexp(al_sym("lbl"), ".Lr5f_hi"), _x_th_45);
    [[maybe_unused]] const auto _x_th_47 = al_cons(sexp(al_sym("movz"), int64_t{7}, int64_t{14}, int64_t{0}), _x_th_46);
    [[maybe_unused]] const auto _x_th_48 = al_cons(sexp(al_sym("sub-r"), int64_t{7}, int64_t{7}, int64_t{14}), _x_th_47);
    [[maybe_unused]] const auto _x_th_49 = al_cons(sexp(al_sym("add-i"), int64_t{8}, int64_t{7}, int64_t{1}), _x_th_48);
    [[maybe_unused]] const auto _x_th_50 = al_cons(sexp(al_sym("add-i"), int64_t{10}, int64_t{7}, int64_t{2}), _x_th_49);
    [[maybe_unused]] const auto _x_th_51 = al_cons(sexp(al_sym("mul"), int64_t{8}, int64_t{8}, int64_t{10}), _x_th_50);
    [[maybe_unused]] const auto _x_th_52 = al_cons(sexp(al_sym("ubfm"), int64_t{8}, int64_t{8}, int64_t{1}, int64_t{63}), _x_th_51);
    [[maybe_unused]] const auto _x_th_53 = al_cons(sexp(al_sym("movz"), int64_t{7}, int64_t{64}, int64_t{0}), _x_th_52);
    [[maybe_unused]] const auto _x_th_54 = al_cons(sexp(al_sym("sub-r"), int64_t{7}, int64_t{7}, int64_t{8}), _x_th_53);
    [[maybe_unused]] const auto _x_th_55 = al_cons(sexp(al_sym("sub-i"), int64_t{10}, int64_t{14}, int64_t{7}), _x_th_54);
    [[maybe_unused]] const auto _x_th_56 = al_cons(sexp(al_sym("ubfm"), int64_t{8}, int64_t{14}, int64_t{0}, int64_t{0}), _x_th_55);
    [[maybe_unused]] const auto _x_th_57 = al_cons(sexp(al_sym("cbnz"), int64_t{8}, ".Lr5f_hi1"), _x_th_56);
    [[maybe_unused]] const auto _x_th_58 = al_cons(sexp(al_sym("sub-r"), int64_t{13}, int64_t{13}, int64_t{10}), _x_th_57);
    [[maybe_unused]] const auto _x_th_59 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{13}), _x_th_58);
    [[maybe_unused]] const auto _x_th_60 = al_cons(sexp(al_sym("b"), ".Lr5f_zok"), _x_th_59);
    [[maybe_unused]] const auto _x_th_61 = al_cons(sexp(al_sym("lbl"), ".Lr5f_hi1"), _x_th_60);
    [[maybe_unused]] const auto _x_th_62 = al_cons(sexp(al_sym("sub-r"), int64_t{12}, int64_t{12}, int64_t{10}), _x_th_61);
    [[maybe_unused]] const auto _x_th_63 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{12}), _x_th_62);
    [[maybe_unused]] const auto _x_th_64 = al_cons(sexp(al_sym("lbl"), ".Lr5f_zok"), _x_th_63);
    [[maybe_unused]] const auto _x_th_65 = al_cons(sexp(al_sym("ubfm"), int64_t{8}, int64_t{7}, int64_t{61}, int64_t{60}), _x_th_64);
    [[maybe_unused]] const auto _x_th_66 = al_cons(sexp(al_sym("add-r"), int64_t{8}, int64_t{1}, int64_t{8}), _x_th_65);
    [[maybe_unused]] const auto _x_th_67 = al_cons(sexp(al_sym("str-x"), int64_t{9}, int64_t{8}, int64_t{0}), _x_th_66);
    [[maybe_unused]] const auto _x_th_68 = al_cons(sexp(al_sym("cbz"), int64_t{9}, ".Lr5f_nq"), _x_th_67);
    [[maybe_unused]] const auto _x_th_69 = al_cons(sexp(al_sym("cmp-r"), int64_t{7}, int64_t{15}), _x_th_68);
    [[maybe_unused]] const auto _x_th_70 = al_cons(sexp(al_sym("bcond"), "le", ".Lr5f_nq"), _x_th_69);
    [[maybe_unused]] const auto _x_th_71 = al_cons(sexp(al_sym("mov-rr"), int64_t{15}, int64_t{7}), _x_th_70);
    [[maybe_unused]] const auto _x_th_72 = al_cons(sexp(al_sym("lbl"), ".Lr5f_nq"), _x_th_71);
    [[maybe_unused]] const auto _x_th_73 = al_cons(sexp(al_sym("add-i"), int64_t{6}, int64_t{6}, int64_t{1}), _x_th_72);
    [[maybe_unused]] const auto _x_th_74 = al_cons(sexp(al_sym("cmp-i"), int64_t{6}, int64_t{64}), _x_th_73);
    [[maybe_unused]] const auto _x_th_75 = al_cons(sexp(al_sym("bcond"), "lo", ".Lr5f_q"), _x_th_74);
    [[maybe_unused]] const auto _x_th_76 = al_cons(sexp(al_sym("str-x"), int64_t{15}, int64_t{0}, int64_t{0}), _x_th_75);
    [[maybe_unused]] const auto _x_th_77 = al_cons(sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{512}), _x_th_76);
    [[maybe_unused]] const auto _x_th_78 = al_cons(sexp(al_sym("movz"), int64_t{0}, int64_t{1}, int64_t{0}), _x_th_77);
    [[maybe_unused]] const auto _x_th_79 = al_cons(sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}), _x_th_78);
    return al_cons(sexp(al_sym("ret")), _x_th_79);
  }());
}

/// Helper: apply signed saturating delta d (v20) to u8 vector reg r (via XOR 0x80 with v29): add when add-p, else sub.
// local
[[nodiscard]] AlVal xa_r5a_lpf_apply(auto r, auto d, auto add_p, auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("v-eor"), al_sym("b16"), r, r, int64_t{29}), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(xa_r5a_r3((al_truthy(add_p) ? int64_t{1310723072} : int64_t{1310731264}), r, r, d), _x_th_2);
  return al_cons(al_list(al_sym("v-eor"), al_sym("b16"), r, r, int64_t{29}), _x_th_3);
}

/// Helper: compute MB filter delta v20 = sqxtn/2(sshr.8h(a_nh_lo/hi (v18/v19) * fac + 63 (v21), 7)).
// local
[[nodiscard]] AlVal xa_r5a_lpf_mb_delta(auto fac, auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("movz"), int64_t{14}, fac, int64_t{0}), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(xa_r5a_r2(int64_t{1308756992}, int64_t{28}, int64_t{14}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(xa_r5a_r3(int64_t{1314954240}, int64_t{20}, int64_t{18}, int64_t{28}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(xa_r5a_r3(int64_t{1314954240}, int64_t{28}, int64_t{19}, int64_t{28}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("v-add"), al_sym("h8"), int64_t{20}, int64_t{20}, int64_t{21}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("v-add"), al_sym("h8"), int64_t{28}, int64_t{28}, int64_t{21}), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(xa_r5a_r2(int64_t{1327039488}, int64_t{20}, int64_t{20}), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(xa_r5a_r2(int64_t{1327039488}, int64_t{28}, int64_t{28}), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = al_cons(xa_r5a_r2(int64_t{237062144}, int64_t{20}, int64_t{20}), _x_th_9);
  return al_cons(xa_r5a_r2(int64_t{1310803968}, int64_t{20}, int64_t{28}), _x_th_10);
}

/// Helper: transpose 8x8 u8 in v0..v7 in-place (uses v16..v23; leaves rows 0..7 in v0..v7 low 64 bits).
// local
[[nodiscard]] AlVal xa_r5a_lpf_tr8x8(auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(xa_r5a_r3(int64_t{1308633088}, int64_t{16}, int64_t{0}, int64_t{1}), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(xa_r5a_r3(int64_t{1308649472}, int64_t{17}, int64_t{0}, int64_t{1}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(xa_r5a_r3(int64_t{1308633088}, int64_t{18}, int64_t{2}, int64_t{3}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(xa_r5a_r3(int64_t{1308649472}, int64_t{19}, int64_t{2}, int64_t{3}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(xa_r5a_r3(int64_t{1308633088}, int64_t{20}, int64_t{4}, int64_t{5}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(xa_r5a_r3(int64_t{1308649472}, int64_t{21}, int64_t{4}, int64_t{5}), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(xa_r5a_r3(int64_t{1308633088}, int64_t{22}, int64_t{6}, int64_t{7}), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(xa_r5a_r3(int64_t{1308649472}, int64_t{23}, int64_t{6}, int64_t{7}), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = al_cons(xa_r5a_r3(int64_t{1312827392}, int64_t{0}, int64_t{16}, int64_t{18}), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = al_cons(xa_r5a_r3(int64_t{1312843776}, int64_t{2}, int64_t{16}, int64_t{18}), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = al_cons(xa_r5a_r3(int64_t{1312827392}, int64_t{1}, int64_t{17}, int64_t{19}), _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = al_cons(xa_r5a_r3(int64_t{1312843776}, int64_t{3}, int64_t{17}, int64_t{19}), _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = al_cons(xa_r5a_r3(int64_t{1312827392}, int64_t{4}, int64_t{20}, int64_t{22}), _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = al_cons(xa_r5a_r3(int64_t{1312843776}, int64_t{6}, int64_t{20}, int64_t{22}), _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = al_cons(xa_r5a_r3(int64_t{1312827392}, int64_t{5}, int64_t{21}, int64_t{23}), _x_th_15);
  [[maybe_unused]] const auto _x_th_17 = al_cons(xa_r5a_r3(int64_t{1312843776}, int64_t{7}, int64_t{21}, int64_t{23}), _x_th_16);
  [[maybe_unused]] const auto _x_th_18 = al_cons(xa_r5a_r3(int64_t{1317021696}, int64_t{16}, int64_t{0}, int64_t{4}), _x_th_17);
  [[maybe_unused]] const auto _x_th_19 = al_cons(xa_r5a_r3(int64_t{1317038080}, int64_t{20}, int64_t{0}, int64_t{4}), _x_th_18);
  [[maybe_unused]] const auto _x_th_20 = al_cons(xa_r5a_r3(int64_t{1317021696}, int64_t{17}, int64_t{1}, int64_t{5}), _x_th_19);
  [[maybe_unused]] const auto _x_th_21 = al_cons(xa_r5a_r3(int64_t{1317038080}, int64_t{21}, int64_t{1}, int64_t{5}), _x_th_20);
  [[maybe_unused]] const auto _x_th_22 = al_cons(xa_r5a_r3(int64_t{1317021696}, int64_t{18}, int64_t{2}, int64_t{6}), _x_th_21);
  [[maybe_unused]] const auto _x_th_23 = al_cons(xa_r5a_r3(int64_t{1317038080}, int64_t{22}, int64_t{2}, int64_t{6}), _x_th_22);
  [[maybe_unused]] const auto _x_th_24 = al_cons(xa_r5a_r3(int64_t{1317021696}, int64_t{19}, int64_t{3}, int64_t{7}), _x_th_23);
  [[maybe_unused]] const auto _x_th_25 = al_cons(xa_r5a_r3(int64_t{1317038080}, int64_t{23}, int64_t{3}, int64_t{7}), _x_th_24);
  [[maybe_unused]] const auto _x_th_26 = al_cons(sexp(al_sym("v-mov"), int64_t{0}, int64_t{16}), _x_th_25);
  [[maybe_unused]] const auto _x_th_27 = al_cons(sexp(al_sym("v-mov"), int64_t{1}, int64_t{17}), _x_th_26);
  [[maybe_unused]] const auto _x_th_28 = al_cons(sexp(al_sym("v-mov"), int64_t{2}, int64_t{18}), _x_th_27);
  [[maybe_unused]] const auto _x_th_29 = al_cons(sexp(al_sym("v-mov"), int64_t{3}, int64_t{19}), _x_th_28);
  [[maybe_unused]] const auto _x_th_30 = al_cons(sexp(al_sym("v-mov"), int64_t{4}, int64_t{20}), _x_th_29);
  [[maybe_unused]] const auto _x_th_31 = al_cons(sexp(al_sym("v-mov"), int64_t{5}, int64_t{21}), _x_th_30);
  [[maybe_unused]] const auto _x_th_32 = al_cons(sexp(al_sym("v-mov"), int64_t{6}, int64_t{22}), _x_th_31);
  return al_cons(sexp(al_sym("v-mov"), int64_t{7}, int64_t{23}), _x_th_32);
}

/// Helper: zero upper 8 bytes of v25 (fmask) unconditionally when eight-only, else when x4 != 16.
// local
[[nodiscard]] AlVal xa_r5a_lpf_mask8(auto eight_only, auto l8, auto acc) {
  if (al_truthy(eight_only)) {
    return al_cons(xa_r5a_r3(int64_t{1321216000}, int64_t{25}, int64_t{25}, int64_t{30}), acc);
  } else {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("cmp-i"), int64_t{4}, int64_t{16}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("bcond"), "eq", l8), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(xa_r5a_r3(int64_t{1321216000}, int64_t{25}, int64_t{25}, int64_t{30}), _x_th_3);
    return al_cons(al_list(al_sym("lbl"), l8), _x_th_4);
  }
}

/// Core NEON RFC 6386 VP8 normal filter on 16 (or 8) parallel lanes in v0..v7 (p3..q3).
/// Inputs: x5=lim, x6=thresh2, x8=hev, x10=is_mb, x4=cnt. Sets x12=nonhev_any; jumps to lskip if fmask==0.
// local
[[nodiscard]] AlVal xa_r5a_lpf_core(auto pfx, auto lskip, auto eight_only, auto acc) {
  const auto l8 = al_cat(pfx, "_8");
  const auto lin = al_cat(pfx, "_in");
  const auto ldone = al_cat(pfx, "_dn");
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("v-movi0"), int64_t{30}), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("movz"), int64_t{14}, int64_t{128}, int64_t{0}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(xa_r5a_r2(int64_t{1308691456}, int64_t{29}, int64_t{14}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(xa_r5a_r3(int64_t{1847620608}, int64_t{16}, int64_t{2}, int64_t{3}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(xa_r5a_r3(int64_t{1847620608}, int64_t{17}, int64_t{4}, int64_t{5}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(xa_r5a_r3(int64_t{1847616512}, int64_t{18}, int64_t{16}, int64_t{17}), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(xa_r5a_r2(int64_t{1308691456}, int64_t{28}, int64_t{8}), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(xa_r5a_r3(int64_t{1847602176}, int64_t{24}, int64_t{18}, int64_t{28}), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("v-cmeq"), al_sym("b16"), int64_t{24}, int64_t{24}, int64_t{30}), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("v-cmeq"), al_sym("b16"), int64_t{28}, int64_t{30}, int64_t{30}), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("v-eor"), al_sym("b16"), int64_t{24}, int64_t{24}, int64_t{28}), _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = al_cons(xa_r5a_r3(int64_t{1847620608}, int64_t{16}, int64_t{1}, int64_t{2}), _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = al_cons(xa_r5a_r3(int64_t{1847616512}, int64_t{18}, int64_t{18}, int64_t{16}), _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = al_cons(xa_r5a_r3(int64_t{1847620608}, int64_t{16}, int64_t{5}, int64_t{6}), _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = al_cons(xa_r5a_r3(int64_t{1847616512}, int64_t{18}, int64_t{18}, int64_t{16}), _x_th_15);
  [[maybe_unused]] const auto _x_th_17 = al_cons(xa_r5a_r3(int64_t{1847620608}, int64_t{16}, int64_t{0}, int64_t{1}), _x_th_16);
  [[maybe_unused]] const auto _x_th_18 = al_cons(xa_r5a_r3(int64_t{1847616512}, int64_t{18}, int64_t{18}, int64_t{16}), _x_th_17);
  [[maybe_unused]] const auto _x_th_19 = al_cons(xa_r5a_r3(int64_t{1847620608}, int64_t{16}, int64_t{6}, int64_t{7}), _x_th_18);
  [[maybe_unused]] const auto _x_th_20 = al_cons(xa_r5a_r3(int64_t{1847616512}, int64_t{18}, int64_t{18}, int64_t{16}), _x_th_19);
  [[maybe_unused]] const auto _x_th_21 = al_cons(xa_r5a_r2(int64_t{1308691456}, int64_t{28}, int64_t{5}), _x_th_20);
  [[maybe_unused]] const auto _x_th_22 = al_cons(xa_r5a_r3(int64_t{1847602176}, int64_t{25}, int64_t{18}, int64_t{28}), _x_th_21);
  [[maybe_unused]] const auto _x_th_23 = al_cons(sexp(al_sym("v-cmeq"), al_sym("b16"), int64_t{25}, int64_t{25}, int64_t{30}), _x_th_22);
  [[maybe_unused]] const auto _x_th_24 = al_cons(xa_r5a_r3(int64_t{1847620608}, int64_t{16}, int64_t{3}, int64_t{4}), _x_th_23);
  [[maybe_unused]] const auto _x_th_25 = al_cons(xa_r5a_r3(int64_t{1847620608}, int64_t{17}, int64_t{2}, int64_t{5}), _x_th_24);
  [[maybe_unused]] const auto _x_th_26 = al_cons(sexp(al_sym("add-i"), int64_t{14}, int64_t{6}, int64_t{1}), _x_th_25);
  [[maybe_unused]] const auto _x_th_27 = al_cons(xa_r5a_r2(int64_t{1308756992}, int64_t{28}, int64_t{14}), _x_th_26);
  [[maybe_unused]] const auto _x_th_28 = al_cons(xa_r5a_r2(int64_t{789095424}, int64_t{18}, int64_t{16}), _x_th_27);
  [[maybe_unused]] const auto _x_th_29 = al_cons(xa_r5a_r2(int64_t{789095424}, int64_t{19}, int64_t{17}), _x_th_28);
  [[maybe_unused]] const auto _x_th_30 = al_cons(xa_r5a_r2(int64_t{1326601216}, int64_t{18}, int64_t{18}), _x_th_29);
  [[maybe_unused]] const auto _x_th_31 = al_cons(sexp(al_sym("v-add"), al_sym("h8"), int64_t{18}, int64_t{18}, int64_t{19}), _x_th_30);
  [[maybe_unused]] const auto _x_th_32 = al_cons(xa_r5a_r3(int64_t{1314927616}, int64_t{20}, int64_t{28}, int64_t{18}), _x_th_31);
  [[maybe_unused]] const auto _x_th_33 = al_cons(xa_r5a_r2(int64_t{1862837248}, int64_t{18}, int64_t{16}), _x_th_32);
  [[maybe_unused]] const auto _x_th_34 = al_cons(xa_r5a_r2(int64_t{1862837248}, int64_t{19}, int64_t{17}), _x_th_33);
  [[maybe_unused]] const auto _x_th_35 = al_cons(xa_r5a_r2(int64_t{1326601216}, int64_t{18}, int64_t{18}), _x_th_34);
  [[maybe_unused]] const auto _x_th_36 = al_cons(sexp(al_sym("v-add"), al_sym("h8"), int64_t{18}, int64_t{18}, int64_t{19}), _x_th_35);
  [[maybe_unused]] const auto _x_th_37 = al_cons(xa_r5a_r3(int64_t{1314927616}, int64_t{21}, int64_t{28}, int64_t{18}), _x_th_36);
  [[maybe_unused]] const auto _x_th_38 = al_cons(xa_r5a_r2(int64_t{237062144}, int64_t{26}, int64_t{20}), _x_th_37);
  [[maybe_unused]] const auto _x_th_39 = al_cons(xa_r5a_r2(int64_t{1310803968}, int64_t{26}, int64_t{21}), _x_th_38);
  [[maybe_unused]] const auto _x_th_40 = al_cons(sexp(al_sym("v-and"), al_sym("b16"), int64_t{25}, int64_t{25}, int64_t{26}), _x_th_39);
  [[maybe_unused]] const auto _x_th_41 = xa_r5a_lpf_mask8(eight_only, l8, _x_th_40);
  [[maybe_unused]] const auto _x_th_42 = al_cons(xa_r5a_r2(int64_t{1848682496}, int64_t{28}, int64_t{25}), _x_th_41);
  [[maybe_unused]] const auto _x_th_43 = al_cons(sexp(al_sym("v-umov-s"), int64_t{14}, int64_t{28}, int64_t{0}), _x_th_42);
  [[maybe_unused]] const auto _x_th_44 = al_cons(al_list(al_sym("cbz"), int64_t{14}, lskip), _x_th_43);
  [[maybe_unused]] const auto _x_th_45 = al_cons(xa_r5a_r3(int64_t{1314921472}, int64_t{26}, int64_t{25}, int64_t{24}), _x_th_44);
  [[maybe_unused]] const auto _x_th_46 = al_cons(xa_r5a_r2(int64_t{1848682496}, int64_t{28}, int64_t{26}), _x_th_45);
  [[maybe_unused]] const auto _x_th_47 = al_cons(sexp(al_sym("v-umov-s"), int64_t{12}, int64_t{28}, int64_t{0}), _x_th_46);
  [[maybe_unused]] const auto _x_th_48 = al_cons(sexp(al_sym("v-eor"), al_sym("b16"), int64_t{18}, int64_t{2}, int64_t{29}), _x_th_47);
  [[maybe_unused]] const auto _x_th_49 = al_cons(sexp(al_sym("v-eor"), al_sym("b16"), int64_t{19}, int64_t{5}, int64_t{29}), _x_th_48);
  [[maybe_unused]] const auto _x_th_50 = al_cons(xa_r5a_r3(int64_t{1310731264}, int64_t{20}, int64_t{18}, int64_t{19}), _x_th_49);
  [[maybe_unused]] const auto _x_th_51 = al_cons(xa_r5a_r2(int64_t{252224512}, int64_t{18}, int64_t{20}), _x_th_50);
  [[maybe_unused]] const auto _x_th_52 = al_cons(xa_r5a_r2(int64_t{1325966336}, int64_t{19}, int64_t{20}), _x_th_51);
  [[maybe_unused]] const auto _x_th_53 = al_cons(sexp(al_sym("movz"), int64_t{14}, int64_t{3}, int64_t{0}), _x_th_52);
  [[maybe_unused]] const auto _x_th_54 = al_cons(xa_r5a_r2(int64_t{1308756992}, int64_t{28}, int64_t{14}), _x_th_53);
  [[maybe_unused]] const auto _x_th_55 = al_cons(xa_r5a_r2(int64_t{789095424}, int64_t{16}, int64_t{4}), _x_th_54);
  [[maybe_unused]] const auto _x_th_56 = al_cons(xa_r5a_r2(int64_t{789095424}, int64_t{20}, int64_t{3}), _x_th_55);
  [[maybe_unused]] const auto _x_th_57 = al_cons(sexp(al_sym("v-sub"), al_sym("h8"), int64_t{16}, int64_t{16}, int64_t{20}), _x_th_56);
  [[maybe_unused]] const auto _x_th_58 = al_cons(xa_r5a_r3(int64_t{1314954240}, int64_t{16}, int64_t{16}, int64_t{28}), _x_th_57);
  [[maybe_unused]] const auto _x_th_59 = al_cons(xa_r5a_r2(int64_t{1862837248}, int64_t{17}, int64_t{4}), _x_th_58);
  [[maybe_unused]] const auto _x_th_60 = al_cons(xa_r5a_r2(int64_t{1862837248}, int64_t{20}, int64_t{3}), _x_th_59);
  [[maybe_unused]] const auto _x_th_61 = al_cons(sexp(al_sym("v-sub"), al_sym("h8"), int64_t{17}, int64_t{17}, int64_t{20}), _x_th_60);
  [[maybe_unused]] const auto _x_th_62 = al_cons(xa_r5a_r3(int64_t{1314954240}, int64_t{17}, int64_t{17}, int64_t{28}), _x_th_61);
  [[maybe_unused]] const auto _x_th_63 = al_cons(sexp(al_sym("v-add"), al_sym("h8"), int64_t{18}, int64_t{18}, int64_t{16}), _x_th_62);
  [[maybe_unused]] const auto _x_th_64 = al_cons(sexp(al_sym("v-add"), al_sym("h8"), int64_t{19}, int64_t{19}, int64_t{17}), _x_th_63);
  [[maybe_unused]] const auto _x_th_65 = al_cons(xa_r5a_r2(int64_t{237062144}, int64_t{27}, int64_t{18}), _x_th_64);
  [[maybe_unused]] const auto _x_th_66 = al_cons(xa_r5a_r2(int64_t{1310803968}, int64_t{27}, int64_t{19}), _x_th_65);
  [[maybe_unused]] const auto _x_th_67 = al_cons(sexp(al_sym("v-and"), al_sym("b16"), int64_t{27}, int64_t{27}, int64_t{25}), _x_th_66);
  [[maybe_unused]] const auto _x_th_68 = al_cons(sexp(al_sym("movz"), int64_t{14}, int64_t{4}, int64_t{0}), _x_th_67);
  [[maybe_unused]] const auto _x_th_69 = al_cons(xa_r5a_r2(int64_t{1308691456}, int64_t{28}, int64_t{14}), _x_th_68);
  [[maybe_unused]] const auto _x_th_70 = al_cons(xa_r5a_r3(int64_t{1310723072}, int64_t{22}, int64_t{27}, int64_t{28}), _x_th_69);
  [[maybe_unused]] const auto _x_th_71 = al_cons(xa_r5a_r2(int64_t{1326253056}, int64_t{22}, int64_t{22}), _x_th_70);
  [[maybe_unused]] const auto _x_th_72 = al_cons(sexp(al_sym("movz"), int64_t{14}, int64_t{3}, int64_t{0}), _x_th_71);
  [[maybe_unused]] const auto _x_th_73 = al_cons(xa_r5a_r2(int64_t{1308691456}, int64_t{28}, int64_t{14}), _x_th_72);
  [[maybe_unused]] const auto _x_th_74 = al_cons(xa_r5a_r3(int64_t{1310723072}, int64_t{23}, int64_t{27}, int64_t{28}), _x_th_73);
  [[maybe_unused]] const auto _x_th_75 = al_cons(xa_r5a_r2(int64_t{1326253056}, int64_t{23}, int64_t{23}), _x_th_74);
  [[maybe_unused]] const auto _x_th_76 = al_cons(al_list(al_sym("cbz"), int64_t{10}, lin), _x_th_75);
  [[maybe_unused]] const auto _x_th_77 = al_cons(xa_r5a_r3(int64_t{1314921472}, int64_t{26}, int64_t{27}, int64_t{24}), _x_th_76);
  [[maybe_unused]] const auto _x_th_78 = al_cons(xa_r5a_r2(int64_t{252224512}, int64_t{18}, int64_t{26}), _x_th_77);
  [[maybe_unused]] const auto _x_th_79 = al_cons(xa_r5a_r2(int64_t{1325966336}, int64_t{19}, int64_t{26}), _x_th_78);
  [[maybe_unused]] const auto _x_th_80 = al_cons(sexp(al_sym("movz"), int64_t{14}, int64_t{63}, int64_t{0}), _x_th_79);
  [[maybe_unused]] const auto _x_th_81 = al_cons(xa_r5a_r2(int64_t{1308756992}, int64_t{21}, int64_t{14}), _x_th_80);
  [[maybe_unused]] const auto _x_th_82 = xa_r5a_lpf_mb_delta(int64_t{27}, _x_th_81);
  [[maybe_unused]] const auto _x_th_83 = al_cons(sexp(al_sym("v-mov"), int64_t{28}, int64_t{24}), _x_th_82);
  [[maybe_unused]] const auto _x_th_84 = al_cons(sexp(al_sym("v-bsl"), al_sym("b16"), int64_t{28}, int64_t{23}, int64_t{20}), _x_th_83);
  [[maybe_unused]] const auto _x_th_85 = xa_r5a_lpf_apply(int64_t{3}, int64_t{28}, true, _x_th_84);
  [[maybe_unused]] const auto _x_th_86 = al_cons(sexp(al_sym("v-mov"), int64_t{28}, int64_t{24}), _x_th_85);
  [[maybe_unused]] const auto _x_th_87 = al_cons(sexp(al_sym("v-bsl"), al_sym("b16"), int64_t{28}, int64_t{22}, int64_t{20}), _x_th_86);
  [[maybe_unused]] const auto _x_th_88 = xa_r5a_lpf_apply(int64_t{4}, int64_t{28}, nullptr, _x_th_87);
  [[maybe_unused]] const auto _x_th_89 = al_cons(al_list(al_sym("cbz"), int64_t{12}, ldone), _x_th_88);
  [[maybe_unused]] const auto _x_th_90 = xa_r5a_lpf_mb_delta(int64_t{18}, _x_th_89);
  [[maybe_unused]] const auto _x_th_91 = xa_r5a_lpf_apply(int64_t{2}, int64_t{20}, true, _x_th_90);
  [[maybe_unused]] const auto _x_th_92 = xa_r5a_lpf_apply(int64_t{5}, int64_t{20}, nullptr, _x_th_91);
  [[maybe_unused]] const auto _x_th_93 = xa_r5a_lpf_mb_delta(int64_t{9}, _x_th_92);
  [[maybe_unused]] const auto _x_th_94 = xa_r5a_lpf_apply(int64_t{1}, int64_t{20}, true, _x_th_93);
  [[maybe_unused]] const auto _x_th_95 = xa_r5a_lpf_apply(int64_t{6}, int64_t{20}, nullptr, _x_th_94);
  [[maybe_unused]] const auto _x_th_96 = al_cons(al_list(al_sym("b"), ldone), _x_th_95);
  [[maybe_unused]] const auto _x_th_97 = al_cons(al_list(al_sym("lbl"), lin), _x_th_96);
  [[maybe_unused]] const auto _x_th_98 = al_cons(xa_r5a_r2(int64_t{237062144}, int64_t{27}, int64_t{16}), _x_th_97);
  [[maybe_unused]] const auto _x_th_99 = al_cons(xa_r5a_r2(int64_t{1310803968}, int64_t{27}, int64_t{17}), _x_th_98);
  [[maybe_unused]] const auto _x_th_100 = al_cons(sexp(al_sym("v-and"), al_sym("b16"), int64_t{27}, int64_t{27}, int64_t{26}), _x_th_99);
  [[maybe_unused]] const auto _x_th_101 = al_cons(sexp(al_sym("movz"), int64_t{14}, int64_t{4}, int64_t{0}), _x_th_100);
  [[maybe_unused]] const auto _x_th_102 = al_cons(xa_r5a_r2(int64_t{1308691456}, int64_t{28}, int64_t{14}), _x_th_101);
  [[maybe_unused]] const auto _x_th_103 = al_cons(xa_r5a_r3(int64_t{1310723072}, int64_t{20}, int64_t{27}, int64_t{28}), _x_th_102);
  [[maybe_unused]] const auto _x_th_104 = al_cons(xa_r5a_r2(int64_t{1326253056}, int64_t{20}, int64_t{20}), _x_th_103);
  [[maybe_unused]] const auto _x_th_105 = al_cons(sexp(al_sym("movz"), int64_t{14}, int64_t{3}, int64_t{0}), _x_th_104);
  [[maybe_unused]] const auto _x_th_106 = al_cons(xa_r5a_r2(int64_t{1308691456}, int64_t{28}, int64_t{14}), _x_th_105);
  [[maybe_unused]] const auto _x_th_107 = al_cons(xa_r5a_r3(int64_t{1310723072}, int64_t{21}, int64_t{27}, int64_t{28}), _x_th_106);
  [[maybe_unused]] const auto _x_th_108 = al_cons(xa_r5a_r2(int64_t{1326253056}, int64_t{21}, int64_t{21}), _x_th_107);
  [[maybe_unused]] const auto _x_th_109 = al_cons(sexp(al_sym("v-mov"), int64_t{28}, int64_t{24}), _x_th_108);
  [[maybe_unused]] const auto _x_th_110 = al_cons(sexp(al_sym("v-bsl"), al_sym("b16"), int64_t{28}, int64_t{23}, int64_t{21}), _x_th_109);
  [[maybe_unused]] const auto _x_th_111 = xa_r5a_lpf_apply(int64_t{3}, int64_t{28}, true, _x_th_110);
  [[maybe_unused]] const auto _x_th_112 = al_cons(sexp(al_sym("v-mov"), int64_t{28}, int64_t{24}), _x_th_111);
  [[maybe_unused]] const auto _x_th_113 = al_cons(sexp(al_sym("v-bsl"), al_sym("b16"), int64_t{28}, int64_t{22}, int64_t{20}), _x_th_112);
  [[maybe_unused]] const auto _x_th_114 = xa_r5a_lpf_apply(int64_t{4}, int64_t{28}, nullptr, _x_th_113);
  [[maybe_unused]] const auto _x_th_115 = al_cons(al_list(al_sym("cbz"), int64_t{12}, ldone), _x_th_114);
  [[maybe_unused]] const auto _x_th_116 = al_cons(sexp(al_sym("movz"), int64_t{14}, int64_t{1}, int64_t{0}), _x_th_115);
  [[maybe_unused]] const auto _x_th_117 = al_cons(xa_r5a_r2(int64_t{1308756992}, int64_t{28}, int64_t{14}), _x_th_116);
  [[maybe_unused]] const auto _x_th_118 = al_cons(xa_r5a_r2(int64_t{252224512}, int64_t{18}, int64_t{20}), _x_th_117);
  [[maybe_unused]] const auto _x_th_119 = al_cons(xa_r5a_r2(int64_t{1325966336}, int64_t{19}, int64_t{20}), _x_th_118);
  [[maybe_unused]] const auto _x_th_120 = al_cons(sexp(al_sym("v-add"), al_sym("h8"), int64_t{18}, int64_t{18}, int64_t{28}), _x_th_119);
  [[maybe_unused]] const auto _x_th_121 = al_cons(sexp(al_sym("v-add"), al_sym("h8"), int64_t{19}, int64_t{19}, int64_t{28}), _x_th_120);
  [[maybe_unused]] const auto _x_th_122 = al_cons(xa_r5a_r2(int64_t{1327432704}, int64_t{18}, int64_t{18}), _x_th_121);
  [[maybe_unused]] const auto _x_th_123 = al_cons(xa_r5a_r2(int64_t{1327432704}, int64_t{19}, int64_t{19}), _x_th_122);
  [[maybe_unused]] const auto _x_th_124 = al_cons(xa_r5a_r2(int64_t{237062144}, int64_t{20}, int64_t{18}), _x_th_123);
  [[maybe_unused]] const auto _x_th_125 = al_cons(xa_r5a_r2(int64_t{1310803968}, int64_t{20}, int64_t{19}), _x_th_124);
  [[maybe_unused]] const auto _x_th_126 = xa_r5a_lpf_apply(int64_t{2}, int64_t{20}, true, _x_th_125);
  [[maybe_unused]] const auto _x_th_127 = xa_r5a_lpf_apply(int64_t{5}, int64_t{20}, nullptr, _x_th_126);
  return al_cons(al_list(al_sym("lbl"), ldone), _x_th_127);
}

/// Store 8 transposed V-chunk rows from v0..v7 into [x7 + r*x2]: kind 0=all-HEV (2B), 1=Inner (4B), 2=MB (6B).
// local
[[nodiscard]] AlVal xa_r5a_lpf_vst_loop(auto r, auto kind, auto acc) {
  if (r >= int64_t{8}) {
    return acc;
  } else {
    const auto a0 = al_cons(xa_r5a_r2(int64_t{1309162496}, int64_t{14}, r), acc);
    return xa_r5a_lpf_vst_loop(
      (r + int64_t{1}),
      kind,
      [&]() -> AlVal {
        if (kind == int64_t{0}) {
          [[maybe_unused]] const auto _x_th_1 = a0;
          [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("ubfm"), int64_t{14}, int64_t{14}, int64_t{24}, int64_t{63}), _x_th_1);
          [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("sub-i"), int64_t{13}, int64_t{7}, int64_t{1}), _x_th_2);
          [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("str-h"), int64_t{14}, int64_t{13}, int64_t{0}), _x_th_3);
          return al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{2}), _x_th_4);
        } else if (kind == int64_t{1}) {
          [[maybe_unused]] const auto _x_th_1 = a0;
          [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("ubfm"), int64_t{14}, int64_t{14}, int64_t{16}, int64_t{63}), _x_th_1);
          [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("sub-i"), int64_t{13}, int64_t{7}, int64_t{2}), _x_th_2);
          [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("str-w"), int64_t{14}, int64_t{13}, int64_t{0}), _x_th_3);
          return al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{2}), _x_th_4);
        } else {
          [[maybe_unused]] const auto _x_th_1 = a0;
          [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("ubfm"), int64_t{14}, int64_t{14}, int64_t{8}, int64_t{63}), _x_th_1);
          [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("sub-i"), int64_t{13}, int64_t{7}, int64_t{3}), _x_th_2);
          [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("str-w"), int64_t{14}, int64_t{13}, int64_t{0}), _x_th_3);
          [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("ubfm"), int64_t{14}, int64_t{14}, int64_t{32}, int64_t{63}), _x_th_4);
          [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("add-i"), int64_t{13}, int64_t{7}, int64_t{1}), _x_th_5);
          [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("str-h"), int64_t{14}, int64_t{13}, int64_t{0}), _x_th_6);
          return al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{2}), _x_th_7);
        }
      }()
    );
  }
}

/// Emit `rt_r5_vp8_lpf_hw(x0=mcm, x1=dp, x2=stride, x3=blh) -> x0=cnt` (VP8-only leaf: single-MB LPF + LPF-plane + P0!).
// local
[[nodiscard]] AlVal xa_r5a_vp8_lpf_ir(auto lbl) {
  return al_reverse([&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_list(al_list(al_sym("lbl"), lbl));
    [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("ubfm"), int64_t{15}, int64_t{0}, int64_t{16}, int64_t{19}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("cbnz"), int64_t{15}, ".Lr5l_ext"), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("lbl"), ".Lr5l_sub"), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("ubfm"), int64_t{4}, int64_t{0}, int64_t{4}, int64_t{11}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("ubfm"), int64_t{5}, int64_t{3}, int64_t{8}, int64_t{15}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("ubfm"), int64_t{6}, int64_t{3}, int64_t{16}, int64_t{23}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("ubfm"), int64_t{6}, int64_t{6}, int64_t{63}, int64_t{62}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("add-i"), int64_t{6}, int64_t{6}, int64_t{1}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("ubfm"), int64_t{8}, int64_t{3}, int64_t{0}, int64_t{7}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("ubfm"), int64_t{0}, int64_t{0}, int64_t{0}, int64_t{3}), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("movz"), int64_t{10}, int64_t{0}, int64_t{0}), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("cmp-i"), int64_t{0}, int64_t{2}), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("bcond"), "hs", ".Lr5l_m0"), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(sexp(al_sym("movz"), int64_t{10}, int64_t{1}, int64_t{0}), _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("lbl"), ".Lr5l_m0"), _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = al_cons(sexp(al_sym("ubfm"), int64_t{9}, int64_t{0}, int64_t{0}, int64_t{0}), _x_th_16);
    [[maybe_unused]] const auto _x_th_18 = al_cons(sexp(al_sym("cbnz"), int64_t{9}, ".Lr5l_v"), _x_th_17);
    [[maybe_unused]] const auto _x_th_19 = al_cons(sexp(al_sym("sub-r"), int64_t{7}, int64_t{1}, int64_t{2}), _x_th_18);
    [[maybe_unused]] const auto _x_th_20 = al_cons(sexp(al_sym("sub-r"), int64_t{7}, int64_t{7}, int64_t{2}), _x_th_19);
    [[maybe_unused]] const auto _x_th_21 = al_cons(sexp(al_sym("sub-r"), int64_t{7}, int64_t{7}, int64_t{2}), _x_th_20);
    [[maybe_unused]] const auto _x_th_22 = al_cons(sexp(al_sym("sub-r"), int64_t{7}, int64_t{7}, int64_t{2}), _x_th_21);
    [[maybe_unused]] const auto _x_th_23 = al_cons(sexp(al_sym("cmp-i"), int64_t{4}, int64_t{16}), _x_th_22);
    [[maybe_unused]] const auto _x_th_24 = al_cons(sexp(al_sym("bcond"), "ne", ".Lr5l_h8ld"), _x_th_23);
    [[maybe_unused]] const auto _x_th_25 = al_cons(sexp(al_sym("ldr-q"), int64_t{0}, int64_t{7}, int64_t{0}), _x_th_24);
    [[maybe_unused]] const auto _x_th_26 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{2}), _x_th_25);
    [[maybe_unused]] const auto _x_th_27 = al_cons(sexp(al_sym("ldr-q"), int64_t{1}, int64_t{7}, int64_t{0}), _x_th_26);
    [[maybe_unused]] const auto _x_th_28 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{2}), _x_th_27);
    [[maybe_unused]] const auto _x_th_29 = al_cons(sexp(al_sym("ldr-q"), int64_t{2}, int64_t{7}, int64_t{0}), _x_th_28);
    [[maybe_unused]] const auto _x_th_30 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{2}), _x_th_29);
    [[maybe_unused]] const auto _x_th_31 = al_cons(sexp(al_sym("ldr-q"), int64_t{3}, int64_t{7}, int64_t{0}), _x_th_30);
    [[maybe_unused]] const auto _x_th_32 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{2}), _x_th_31);
    [[maybe_unused]] const auto _x_th_33 = al_cons(sexp(al_sym("ldr-q"), int64_t{4}, int64_t{7}, int64_t{0}), _x_th_32);
    [[maybe_unused]] const auto _x_th_34 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{2}), _x_th_33);
    [[maybe_unused]] const auto _x_th_35 = al_cons(sexp(al_sym("ldr-q"), int64_t{5}, int64_t{7}, int64_t{0}), _x_th_34);
    [[maybe_unused]] const auto _x_th_36 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{2}), _x_th_35);
    [[maybe_unused]] const auto _x_th_37 = al_cons(sexp(al_sym("ldr-q"), int64_t{6}, int64_t{7}, int64_t{0}), _x_th_36);
    [[maybe_unused]] const auto _x_th_38 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{2}), _x_th_37);
    [[maybe_unused]] const auto _x_th_39 = al_cons(sexp(al_sym("ldr-q"), int64_t{7}, int64_t{7}, int64_t{0}), _x_th_38);
    [[maybe_unused]] const auto _x_th_40 = al_cons(sexp(al_sym("b"), ".Lr5l_hcore"), _x_th_39);
    [[maybe_unused]] const auto _x_th_41 = al_cons(sexp(al_sym("lbl"), ".Lr5l_h8ld"), _x_th_40);
    [[maybe_unused]] const auto _x_th_42 = al_cons(xa_r5a_r2(int64_t{4248829952LL}, int64_t{0}, int64_t{7}), _x_th_41);
    [[maybe_unused]] const auto _x_th_43 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{2}), _x_th_42);
    [[maybe_unused]] const auto _x_th_44 = al_cons(xa_r5a_r2(int64_t{4248829952LL}, int64_t{1}, int64_t{7}), _x_th_43);
    [[maybe_unused]] const auto _x_th_45 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{2}), _x_th_44);
    [[maybe_unused]] const auto _x_th_46 = al_cons(xa_r5a_r2(int64_t{4248829952LL}, int64_t{2}, int64_t{7}), _x_th_45);
    [[maybe_unused]] const auto _x_th_47 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{2}), _x_th_46);
    [[maybe_unused]] const auto _x_th_48 = al_cons(xa_r5a_r2(int64_t{4248829952LL}, int64_t{3}, int64_t{7}), _x_th_47);
    [[maybe_unused]] const auto _x_th_49 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{2}), _x_th_48);
    [[maybe_unused]] const auto _x_th_50 = al_cons(xa_r5a_r2(int64_t{4248829952LL}, int64_t{4}, int64_t{7}), _x_th_49);
    [[maybe_unused]] const auto _x_th_51 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{2}), _x_th_50);
    [[maybe_unused]] const auto _x_th_52 = al_cons(xa_r5a_r2(int64_t{4248829952LL}, int64_t{5}, int64_t{7}), _x_th_51);
    [[maybe_unused]] const auto _x_th_53 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{2}), _x_th_52);
    [[maybe_unused]] const auto _x_th_54 = al_cons(xa_r5a_r2(int64_t{4248829952LL}, int64_t{6}, int64_t{7}), _x_th_53);
    [[maybe_unused]] const auto _x_th_55 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{2}), _x_th_54);
    [[maybe_unused]] const auto _x_th_56 = al_cons(xa_r5a_r2(int64_t{4248829952LL}, int64_t{7}, int64_t{7}), _x_th_55);
    [[maybe_unused]] const auto _x_th_57 = al_cons(sexp(al_sym("lbl"), ".Lr5l_hcore"), _x_th_56);
    [[maybe_unused]] const auto _x_th_58 = xa_r5a_lpf_core(".Lr5l_h", ".Lr5l_ret", nullptr, _x_th_57);
    [[maybe_unused]] const auto _x_th_59 = al_cons(sexp(al_sym("sub-r"), int64_t{7}, int64_t{1}, int64_t{2}), _x_th_58);
    [[maybe_unused]] const auto _x_th_60 = al_cons(sexp(al_sym("sub-r"), int64_t{7}, int64_t{7}, int64_t{2}), _x_th_59);
    [[maybe_unused]] const auto _x_th_61 = al_cons(sexp(al_sym("sub-r"), int64_t{7}, int64_t{7}, int64_t{2}), _x_th_60);
    [[maybe_unused]] const auto _x_th_62 = al_cons(sexp(al_sym("cmp-i"), int64_t{4}, int64_t{16}), _x_th_61);
    [[maybe_unused]] const auto _x_th_63 = al_cons(sexp(al_sym("bcond"), "ne", ".Lr5l_h8st"), _x_th_62);
    [[maybe_unused]] const auto _x_th_64 = al_cons(sexp(al_sym("cbz"), int64_t{12}, ".Lr5l_h16hev"), _x_th_63);
    [[maybe_unused]] const auto _x_th_65 = al_cons(sexp(al_sym("cbz"), int64_t{10}, ".Lr5l_h16in"), _x_th_64);
    [[maybe_unused]] const auto _x_th_66 = al_cons(sexp(al_sym("str-q"), int64_t{1}, int64_t{7}, int64_t{0}), _x_th_65);
    [[maybe_unused]] const auto _x_th_67 = al_cons(sexp(al_sym("lbl"), ".Lr5l_h16in"), _x_th_66);
    [[maybe_unused]] const auto _x_th_68 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{2}), _x_th_67);
    [[maybe_unused]] const auto _x_th_69 = al_cons(sexp(al_sym("str-q"), int64_t{2}, int64_t{7}, int64_t{0}), _x_th_68);
    [[maybe_unused]] const auto _x_th_70 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{2}), _x_th_69);
    [[maybe_unused]] const auto _x_th_71 = al_cons(sexp(al_sym("str-q"), int64_t{3}, int64_t{7}, int64_t{0}), _x_th_70);
    [[maybe_unused]] const auto _x_th_72 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{2}), _x_th_71);
    [[maybe_unused]] const auto _x_th_73 = al_cons(sexp(al_sym("str-q"), int64_t{4}, int64_t{7}, int64_t{0}), _x_th_72);
    [[maybe_unused]] const auto _x_th_74 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{2}), _x_th_73);
    [[maybe_unused]] const auto _x_th_75 = al_cons(sexp(al_sym("str-q"), int64_t{5}, int64_t{7}, int64_t{0}), _x_th_74);
    [[maybe_unused]] const auto _x_th_76 = al_cons(sexp(al_sym("cbz"), int64_t{10}, ".Lr5l_ret"), _x_th_75);
    [[maybe_unused]] const auto _x_th_77 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{2}), _x_th_76);
    [[maybe_unused]] const auto _x_th_78 = al_cons(sexp(al_sym("str-q"), int64_t{6}, int64_t{7}, int64_t{0}), _x_th_77);
    [[maybe_unused]] const auto _x_th_79 = al_cons(sexp(al_sym("b"), ".Lr5l_ret"), _x_th_78);
    [[maybe_unused]] const auto _x_th_80 = al_cons(sexp(al_sym("lbl"), ".Lr5l_h16hev"), _x_th_79);
    [[maybe_unused]] const auto _x_th_81 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{2}), _x_th_80);
    [[maybe_unused]] const auto _x_th_82 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{2}), _x_th_81);
    [[maybe_unused]] const auto _x_th_83 = al_cons(sexp(al_sym("str-q"), int64_t{3}, int64_t{7}, int64_t{0}), _x_th_82);
    [[maybe_unused]] const auto _x_th_84 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{2}), _x_th_83);
    [[maybe_unused]] const auto _x_th_85 = al_cons(sexp(al_sym("str-q"), int64_t{4}, int64_t{7}, int64_t{0}), _x_th_84);
    [[maybe_unused]] const auto _x_th_86 = al_cons(sexp(al_sym("b"), ".Lr5l_ret"), _x_th_85);
    [[maybe_unused]] const auto _x_th_87 = al_cons(sexp(al_sym("lbl"), ".Lr5l_h8st"), _x_th_86);
    [[maybe_unused]] const auto _x_th_88 = al_cons(sexp(al_sym("cbz"), int64_t{12}, ".Lr5l_h8hev"), _x_th_87);
    [[maybe_unused]] const auto _x_th_89 = al_cons(sexp(al_sym("cbz"), int64_t{10}, ".Lr5l_h8in"), _x_th_88);
    [[maybe_unused]] const auto _x_th_90 = al_cons(xa_r5a_r2(int64_t{4244635648LL}, int64_t{1}, int64_t{7}), _x_th_89);
    [[maybe_unused]] const auto _x_th_91 = al_cons(sexp(al_sym("lbl"), ".Lr5l_h8in"), _x_th_90);
    [[maybe_unused]] const auto _x_th_92 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{2}), _x_th_91);
    [[maybe_unused]] const auto _x_th_93 = al_cons(xa_r5a_r2(int64_t{4244635648LL}, int64_t{2}, int64_t{7}), _x_th_92);
    [[maybe_unused]] const auto _x_th_94 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{2}), _x_th_93);
    [[maybe_unused]] const auto _x_th_95 = al_cons(xa_r5a_r2(int64_t{4244635648LL}, int64_t{3}, int64_t{7}), _x_th_94);
    [[maybe_unused]] const auto _x_th_96 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{2}), _x_th_95);
    [[maybe_unused]] const auto _x_th_97 = al_cons(xa_r5a_r2(int64_t{4244635648LL}, int64_t{4}, int64_t{7}), _x_th_96);
    [[maybe_unused]] const auto _x_th_98 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{2}), _x_th_97);
    [[maybe_unused]] const auto _x_th_99 = al_cons(xa_r5a_r2(int64_t{4244635648LL}, int64_t{5}, int64_t{7}), _x_th_98);
    [[maybe_unused]] const auto _x_th_100 = al_cons(sexp(al_sym("cbz"), int64_t{10}, ".Lr5l_ret"), _x_th_99);
    [[maybe_unused]] const auto _x_th_101 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{2}), _x_th_100);
    [[maybe_unused]] const auto _x_th_102 = al_cons(xa_r5a_r2(int64_t{4244635648LL}, int64_t{6}, int64_t{7}), _x_th_101);
    [[maybe_unused]] const auto _x_th_103 = al_cons(sexp(al_sym("b"), ".Lr5l_ret"), _x_th_102);
    [[maybe_unused]] const auto _x_th_104 = al_cons(sexp(al_sym("lbl"), ".Lr5l_h8hev"), _x_th_103);
    [[maybe_unused]] const auto _x_th_105 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{2}), _x_th_104);
    [[maybe_unused]] const auto _x_th_106 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{2}), _x_th_105);
    [[maybe_unused]] const auto _x_th_107 = al_cons(xa_r5a_r2(int64_t{4244635648LL}, int64_t{3}, int64_t{7}), _x_th_106);
    [[maybe_unused]] const auto _x_th_108 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{2}), _x_th_107);
    [[maybe_unused]] const auto _x_th_109 = al_cons(xa_r5a_r2(int64_t{4244635648LL}, int64_t{4}, int64_t{7}), _x_th_108);
    [[maybe_unused]] const auto _x_th_110 = al_cons(sexp(al_sym("b"), ".Lr5l_ret"), _x_th_109);
    [[maybe_unused]] const auto _x_th_111 = al_cons(sexp(al_sym("lbl"), ".Lr5l_v"), _x_th_110);
    [[maybe_unused]] const auto _x_th_112 = al_cons(sexp(al_sym("ubfm"), int64_t{11}, int64_t{4}, int64_t{3}, int64_t{63}), _x_th_111);
    [[maybe_unused]] const auto _x_th_113 = al_cons(sexp(al_sym("lbl"), ".Lr5l_vlp"), _x_th_112);
    [[maybe_unused]] const auto _x_th_114 = al_cons(sexp(al_sym("sub-i"), int64_t{7}, int64_t{1}, int64_t{4}), _x_th_113);
    [[maybe_unused]] const auto _x_th_115 = al_cons(xa_r5a_r2(int64_t{4248829952LL}, int64_t{0}, int64_t{7}), _x_th_114);
    [[maybe_unused]] const auto _x_th_116 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{2}), _x_th_115);
    [[maybe_unused]] const auto _x_th_117 = al_cons(xa_r5a_r2(int64_t{4248829952LL}, int64_t{1}, int64_t{7}), _x_th_116);
    [[maybe_unused]] const auto _x_th_118 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{2}), _x_th_117);
    [[maybe_unused]] const auto _x_th_119 = al_cons(xa_r5a_r2(int64_t{4248829952LL}, int64_t{2}, int64_t{7}), _x_th_118);
    [[maybe_unused]] const auto _x_th_120 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{2}), _x_th_119);
    [[maybe_unused]] const auto _x_th_121 = al_cons(xa_r5a_r2(int64_t{4248829952LL}, int64_t{3}, int64_t{7}), _x_th_120);
    [[maybe_unused]] const auto _x_th_122 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{2}), _x_th_121);
    [[maybe_unused]] const auto _x_th_123 = al_cons(xa_r5a_r2(int64_t{4248829952LL}, int64_t{4}, int64_t{7}), _x_th_122);
    [[maybe_unused]] const auto _x_th_124 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{2}), _x_th_123);
    [[maybe_unused]] const auto _x_th_125 = al_cons(xa_r5a_r2(int64_t{4248829952LL}, int64_t{5}, int64_t{7}), _x_th_124);
    [[maybe_unused]] const auto _x_th_126 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{2}), _x_th_125);
    [[maybe_unused]] const auto _x_th_127 = al_cons(xa_r5a_r2(int64_t{4248829952LL}, int64_t{6}, int64_t{7}), _x_th_126);
    [[maybe_unused]] const auto _x_th_128 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{2}), _x_th_127);
    [[maybe_unused]] const auto _x_th_129 = al_cons(xa_r5a_r2(int64_t{4248829952LL}, int64_t{7}, int64_t{7}), _x_th_128);
    [[maybe_unused]] const auto _x_th_130 = xa_r5a_lpf_tr8x8(_x_th_129);
    [[maybe_unused]] const auto _x_th_131 = xa_r5a_lpf_core(".Lr5l_v", ".Lr5l_vnxt", true, _x_th_130);
    [[maybe_unused]] const auto _x_th_132 = xa_r5a_lpf_tr8x8(_x_th_131);
    [[maybe_unused]] const auto _x_th_133 = al_cons(sexp(al_sym("mov-rr"), int64_t{7}, int64_t{1}), _x_th_132);
    [[maybe_unused]] const auto _x_th_134 = al_cons(sexp(al_sym("cbz"), int64_t{12}, ".Lr5l_vhev"), _x_th_133);
    [[maybe_unused]] const auto _x_th_135 = al_cons(sexp(al_sym("cbz"), int64_t{10}, ".Lr5l_vin"), _x_th_134);
    [[maybe_unused]] const auto _x_th_136 = xa_r5a_lpf_vst_loop(int64_t{0}, int64_t{2}, _x_th_135);
    [[maybe_unused]] const auto _x_th_137 = al_cons(sexp(al_sym("b"), ".Lr5l_vnxt"), _x_th_136);
    [[maybe_unused]] const auto _x_th_138 = al_cons(sexp(al_sym("lbl"), ".Lr5l_vin"), _x_th_137);
    [[maybe_unused]] const auto _x_th_139 = xa_r5a_lpf_vst_loop(int64_t{0}, int64_t{1}, _x_th_138);
    [[maybe_unused]] const auto _x_th_140 = al_cons(sexp(al_sym("b"), ".Lr5l_vnxt"), _x_th_139);
    [[maybe_unused]] const auto _x_th_141 = al_cons(sexp(al_sym("lbl"), ".Lr5l_vhev"), _x_th_140);
    [[maybe_unused]] const auto _x_th_142 = xa_r5a_lpf_vst_loop(int64_t{0}, int64_t{0}, _x_th_141);
    [[maybe_unused]] const auto _x_th_143 = al_cons(sexp(al_sym("lbl"), ".Lr5l_vnxt"), _x_th_142);
    [[maybe_unused]] const auto _x_th_144 = al_cons(sexp(al_sym("sub-i"), int64_t{11}, int64_t{11}, int64_t{1}), _x_th_143);
    [[maybe_unused]] const auto _x_th_145 = al_cons(sexp(al_sym("cbz"), int64_t{11}, ".Lr5l_ret"), _x_th_144);
    [[maybe_unused]] const auto _x_th_146 = al_cons(sexp(al_sym("ubfm"), int64_t{14}, int64_t{2}, int64_t{61}, int64_t{60}), _x_th_145);
    [[maybe_unused]] const auto _x_th_147 = al_cons(sexp(al_sym("add-r"), int64_t{1}, int64_t{1}, int64_t{14}), _x_th_146);
    [[maybe_unused]] const auto _x_th_148 = al_cons(sexp(al_sym("b"), ".Lr5l_vlp"), _x_th_147);
    [[maybe_unused]] const auto _x_th_149 = al_cons(sexp(al_sym("lbl"), ".Lr5l_ret"), _x_th_148);
    [[maybe_unused]] const auto _x_th_150 = al_cons(sexp(al_sym("mov-rr"), int64_t{0}, int64_t{4}), _x_th_149);
    [[maybe_unused]] const auto _x_th_151 = al_cons(sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}), _x_th_150);
    [[maybe_unused]] const auto _x_th_152 = al_cons(sexp(al_sym("ret")), _x_th_151);
    [[maybe_unused]] const auto _x_th_153 = al_cons(sexp(al_sym("lbl"), ".Lr5l_ext"), _x_th_152);
    [[maybe_unused]] const auto _x_th_154 = al_cons(sexp(al_sym("cmp-i"), int64_t{15}, int64_t{1}), _x_th_153);
    [[maybe_unused]] const auto _x_th_155 = al_cons(sexp(al_sym("bcond"), "eq", ".Lr5a_vp8_res"), _x_th_154);
    [[maybe_unused]] const auto _x_th_156 = al_cons(sexp(al_sym("cmp-i"), int64_t{15}, int64_t{9}), _x_th_155);
    [[maybe_unused]] const auto _x_th_157 = al_cons(sexp(al_sym("bcond"), "eq", ".Lr5a_vp8_p0"), _x_th_156);
    [[maybe_unused]] const auto _x_th_158 = al_cons(sexp(al_sym("cmp-i"), int64_t{15}, int64_t{11}), _x_th_157);
    [[maybe_unused]] const auto _x_th_159 = al_cons(sexp(al_sym("bcond"), "eq", ".Lr5a_vp8_lpfp"), _x_th_158);
    [[maybe_unused]] const auto _x_th_160 = al_cons(sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}), _x_th_159);
    [[maybe_unused]] const auto _x_th_161 = al_cons(sexp(al_sym("b"), ".Lr5l_exit"), _x_th_160);
    [[maybe_unused]] const auto _x_th_162 = xa_r5a_vp8_res_onto(_x_th_161);
    [[maybe_unused]] const auto _x_th_163 = xa_r5a_vp8_p0_row_onto(_x_th_162);
    [[maybe_unused]] const auto _x_th_164 = xa_r5a_vp8_lpf_plane_onto(_x_th_163);
    [[maybe_unused]] const auto _x_th_165 = al_cons(sexp(al_sym("lbl"), ".Lr5l_exit"), _x_th_164);
    [[maybe_unused]] const auto _x_th_166 = al_cons(sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}), _x_th_165);
    return al_cons(sexp(al_sym("ret")), _x_th_166);
  }());
}

/// Dispatch R5 hand-assembled AArch64 NEON `a64-media-hw` routines by name (returns nil if not an R5 leaf).
[[nodiscard]] AlVal xa_a64_r5_media_leaf_ir(auto fname, auto lbl) {
  if (al_equal(fname, "rt_r5_png_unfilter_hw")) {
    return xa_r5a_png_unfilter_ir(lbl);
  } else if (al_equal(fname, "rt_r5_media_ext_hw")) {
    return xa_r5a_media_ext_ir(lbl);
  } else if (al_equal(fname, "rt_r5_inflate_hw")) {
    return xa_r5a_inflate_ir(lbl);
  } else if (al_equal(fname, "rt_r5_color_hw")) {
    return xa_r5a_color_ir(lbl);
  } else if (al_equal(fname, "rt_r5_jdec_hw")) {
    return xa_r5a_jdec_ir(lbl);
  } else if (al_equal(fname, "rt_r5_jenc_hw")) {
    return xa_r5a_jenc_ir(lbl);
  } else if (al_equal(fname, "rt_r5_vp8l_xform_hw")) {
    return xa_r5a_vp8l_xform_ir(lbl);
  } else if (al_equal(fname, "rt_r5_idct8x8_hw")) {
    return xa_r5a_idct8x8_ir(lbl);
  } else if (al_equal(fname, "rt_r5_fdct8x8_hw")) {
    return xa_r5a_fdct8x8_ir(lbl);
  } else if (al_equal(fname, "rt_r5_vp8_lpf_hw")) {
    return xa_r5a_vp8_lpf_ir(lbl);
  } else {
    return nullptr;
  }
}

/// Load access width in bytes for simple GPR loads usable as gap-1 `x16 -> x17` middle ops, or 0.
// local
[[nodiscard]] AlVal xa_be_a64_g1_load_sz(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("ldr-x")) || al_equal(xar_case_k, al_sym("ldur-x"))) {
    return int64_t{8};
  } else if (al_equal(xar_case_k, al_sym("ldr-w")) || al_equal(xar_case_k, al_sym("ldur-w")) || al_equal(xar_case_k, al_sym("ldrsw-x")) || al_equal(xar_case_k, al_sym("ldursw-x"))) {
    return int64_t{4};
  } else if (al_equal(xar_case_k, al_sym("ldr-h")) || al_equal(xar_case_k, al_sym("ldur-h")) || al_equal(xar_case_k, al_sym("ldrsh-x")) || al_equal(xar_case_k, al_sym("ldursh-x"))) {
    return int64_t{2};
  } else if (al_equal(xar_case_k, al_sym("ldr-b")) || al_equal(xar_case_k, al_sym("ldur-b")) || al_equal(xar_case_k, al_sym("ldrsb-x")) || al_equal(xar_case_k, al_sym("ldursb-x"))) {
    return int64_t{1};
  } else {
    return int64_t{0};
  }
}

/// True when `ins` is a safe middle op writing `x16` that can be retargeted to `x17` and hoisted across `(str/stur 16 B o0)`.
// local
[[nodiscard]] AlVal xa_be_a64_g1_x16_mid_ok_p(auto ins, auto b, auto o0) {
  const auto op = al_head(ins);
  if (!(al_equal(al_nth(int64_t{1}, ins), int64_t{16}))) {
    return nullptr;
  } else {
    const auto ud = xa_be_a64_peep_live_ud(ins, int64_t{0}, int64_t{0}, nullptr);
    const auto use = (ud & int64_t{536870911});
    if (!((use & int64_t{131072}) == int64_t{0})) {
      return nullptr;
    } else {
      const auto lsz = xa_be_a64_g1_load_sz(op);
      if (lsz > int64_t{0}) {
        const auto lb = al_nth(int64_t{2}, ins);
        const auto lo = al_nth(int64_t{3}, ins);
        return (((lb == int64_t{29}) && (b == int64_t{28})) ||
          ((lb == int64_t{28}) && (b == int64_t{29})) ||
          ((lb == b) && ((al_fx_add(lo, lsz) <= o0) || (al_fx_add(o0, int64_t{8}) <= lo))));
      } else if (al_truthy([&]() -> AlVal {
        const auto xar_case_k = op;
        if (al_equal(xar_case_k, al_sym("movz")) || al_equal(xar_case_k, al_sym("movn")) || al_equal(xar_case_k, al_sym("mov-rr")) || al_equal(xar_case_k, al_sym("add-i")) || al_equal(xar_case_k, al_sym("sub-i")) || al_equal(xar_case_k, al_sym("add-i12")) || al_equal(xar_case_k, al_sym("sub-i12")) || al_equal(xar_case_k, al_sym("add-r")) || al_equal(xar_case_k, al_sym("sub-r")) || al_equal(xar_case_k, al_sym("and-r")) || al_equal(xar_case_k, al_sym("bic-r")) || al_equal(xar_case_k, al_sym("orr-r")) || al_equal(xar_case_k, al_sym("eor-r")) || al_equal(xar_case_k, al_sym("orn-r")) || al_equal(xar_case_k, al_sym("and-bm")) || al_equal(xar_case_k, al_sym("and-bm0")) || al_equal(xar_case_k, al_sym("orr-bm")) || al_equal(xar_case_k, al_sym("orr-bm0")) || al_equal(xar_case_k, al_sym("eor-bm")) || al_equal(xar_case_k, al_sym("eor-bm0")) || al_equal(xar_case_k, al_sym("ubfm")) || al_equal(xar_case_k, al_sym("sbfm")) || al_equal(xar_case_k, al_sym("neg-r")) || al_equal(xar_case_k, al_sym("mvn-r")) || al_equal(xar_case_k, al_sym("mul")) || al_equal(xar_case_k, al_sym("madd")) || al_equal(xar_case_k, al_sym("msub")) || al_equal(xar_case_k, al_sym("lslv")) || al_equal(xar_case_k, al_sym("lsrv")) || al_equal(xar_case_k, al_sym("asrv")) || al_equal(xar_case_k, al_sym("ror-i32")) || al_equal(xar_case_k, al_sym("ror-i64")) || al_equal(xar_case_k, al_sym("adr-lbl")) || al_equal(xar_case_k, al_sym("adr-lbl-add")) || al_equal(xar_case_k, al_sym("adr-ldr-x"))) {
          return true;
        } else {
          return nullptr;
        }
      }())) {
        return true;
      } else {
        return nullptr;
      }
    }
  }
}

/// Pair `(str/stur r0 B o0); mid; (str/stur r2 B o2)` via either gap-1 `x16 -> x17` rename or pure-op hoist, or nil.
[[nodiscard]] AlVal xa_be_a64_pair_gap1_store(auto xs, auto x17_ok) {
  if (!(al_is_pair(xs) && al_is_pair(al_tail(xs)) && al_is_pair(al_tail(al_tail(xs))))) {
    return nullptr;
  } else {
    const auto i0 = al_nth(int64_t{0}, xs);
    const auto i1 = al_nth(int64_t{1}, xs);
    const auto i2 = al_nth(int64_t{2}, xs);
    const auto tail = al_tail(al_tail(al_tail(xs)));
    const auto m0 = xa_be_a64_peep_mem_info(i0);
    const auto m2 = xa_be_a64_peep_mem_info(i2);
    if (!((!al_is_null(m0)) &&
      (!al_is_null(m2)) &&
      al_eq(al_nth(int64_t{0}, m0), al_sym("x")) &&
      al_eq(al_nth(int64_t{0}, m2), al_sym("x")) &&
      (!(al_truthy(al_nth(int64_t{1}, m0)))) &&
      (!(al_truthy(al_nth(int64_t{1}, m2)))) &&
      (al_nth(int64_t{3}, m0) == al_nth(int64_t{3}, m2)))) {
      return nullptr;
    } else {
      const auto r0 = al_nth(int64_t{2}, m0);
      const auto r2 = al_nth(int64_t{2}, m2);
      const auto b = al_nth(int64_t{3}, m0);
      const auto o0 = al_nth(int64_t{4}, m0);
      const auto o2 = al_nth(int64_t{4}, m2);
      const auto fwd = (o2 == al_fx_add(o0, int64_t{8}));
      const auto rev = ((!al_truthy(fwd)) && (o0 == al_fx_add(o2, int64_t{8})));
      const auto lo = al_if(al_truthy(fwd), [&]() { return o0; }, [&]() { return o2; });
      const auto ok_align = al_and(
        al_or(fwd, [&]() -> AlVal { return rev; }),
        [&]() -> AlVal {
          return ((lo & int64_t{7}) == int64_t{0});
        }
      );
      const auto q = al_if(al_truthy(ok_align), [&]() { return al_div(lo, int64_t{8}); }, [&]() { return int64_t{999}; });
      const auto ok_base = al_and(
        ok_align,
        [&]() -> AlVal {
          return ((q >= int64_t{-64}) &&
            (q <= int64_t{63}) &&
            (!(b == int64_t{16})) &&
            (!(b == int64_t{17})) &&
            ((!(b == int64_t{28})) || (lo >= int64_t{232})) &&
            (!((b == int64_t{29}) && (lo >= int64_t{-16}) && (lo <= int64_t{8}))));
        }
      );
      if (!al_truthy(ok_base)) {
        return nullptr;
      } else if ((r0 == int64_t{16}) &&
        (r2 == int64_t{16}) &&
        al_truthy(xa_be_a64_g1_x16_mid_ok_p(i1, b, o0)) &&
        ((al_truthy(x17_ok) &&
            al_truthy(xa_be_a64_peep_gpr_dead_in_p(tail, int64_t{17}, int64_t{24}))) ||
          (al_is_pair(tail) &&
            al_truthy(xa_be_a64_peep_gpr_dead_in_p(tail, int64_t{17}, int64_t{24})))) &&
        al_truthy(xa_be_a64_peep_gpr_dead_in_p(tail, int64_t{16}, int64_t{24}))) {
        const auto i1n = al_cons(al_head(i1), al_cons(int64_t{17}, al_tail(al_tail(i1))));
        const auto rlo = (al_truthy(fwd) ? int64_t{16} : int64_t{17});
        const auto rhi = (al_truthy(fwd) ? int64_t{17} : int64_t{16});
        return al_cons(tail, al_list(i1n, al_list(al_sym("stp-off"), rlo, rhi, b, q)));
      } else if ((!(r0 == r2)) &&
        (r2 < int64_t{29}) &&
        (!(r2 == b)) &&
        al_equal(al_nth(int64_t{1}, i1), r2) &&
        (al_truthy(xa_be_a64_peep_pure_reg_mid_p(i1)) ||
          al_truthy([&]() -> AlVal {
            const auto lsz = xa_be_a64_g1_load_sz(al_head(i1));
            return al_and(
              (lsz > int64_t{0}),
              [&]() -> AlVal {
                return [&]() -> AlVal {
                  const auto lb = al_nth(int64_t{2}, i1);
                  const auto lo1 = al_nth(int64_t{3}, i1);
                  return (((lb == int64_t{29}) && (b == int64_t{28})) ||
                    ((lb == int64_t{28}) && (b == int64_t{29})) ||
                    ((lb == b) && ((al_fx_add(lo1, lsz) <= o0) || (al_fx_add(o0, int64_t{8}) <= lo1))));
                }();
              }
            );
          }()))) {
        const auto rlo = al_if(al_truthy(fwd), [&]() { return r0; }, [&]() { return r2; });
        const auto rhi = al_if(al_truthy(fwd), [&]() { return r2; }, [&]() { return r0; });
        return al_cons(tail, al_list(i1, al_list(al_sym("stp-off"), rlo, rhi, b, q)));
      } else if ((b == int64_t{29}) &&
        al_eq(al_head(i1), al_sym("ldp-off")) &&
        (al_nth(int64_t{3}, i1) == int64_t{29}) &&
        al_truthy([&]() -> AlVal {
          const auto ra = al_nth(int64_t{1}, i1);
          const auto rb = al_nth(int64_t{2}, i1);
          const auto lo1 = al_fx_mul(al_nth(int64_t{4}, i1), int64_t{8});
          return ((!(ra == int64_t{29})) &&
            (!(rb == int64_t{29})) &&
            (!(ra == r2)) &&
            (!(rb == r2)) &&
            ((al_fx_add(lo1, int64_t{16}) <= lo) || (al_fx_add(lo, int64_t{16}) <= lo1)));
        }())) {
        const auto rlo = al_if(al_truthy(fwd), [&]() { return r0; }, [&]() { return r2; });
        const auto rhi = al_if(al_truthy(fwd), [&]() { return r2; }, [&]() { return r0; });
        return al_cons(tail, al_list(al_list(al_sym("stp-off"), rlo, rhi, int64_t{29}, q), i1));
      } else {
        return nullptr;
      }
    }
  }
}

/// Adjacent + safe-slot gap-1 `ldp`/`stp` pairing pass run after `post-peep` to fuse newly exposed `xzr`, spill-reload, and CSE-cleared pairs.
// local
[[nodiscard]] AlVal xa_be_a64_pp_re_pair_loop(auto xs, auto fp_only, auto safe_min, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_is_null(al_tail(xs))) {
    return al_reverse(al_cons(al_head(xs), acc));
  } else {
    const auto i0 = al_head(xs);
    const auto i1 = al_head(al_tail(xs));
    const auto m0 = al_if(al_truthy(fp_only), [&]() { return xa_be_a64_peep_mem_info(i0); }, [&]() { return nullptr; });
    const auto p = al_if((al_truthy(fp_only) && (al_is_null(m0) || (!(al_nth(int64_t{3}, m0) == int64_t{29})))), [&]() { return nullptr; }, [&]() { return xa_be_a64_peep_try_pair_ldst(i0, i1); });
    if (!al_is_null(p)) {
      return xa_be_a64_pp_re_pair_loop(al_tail(al_tail(xs)), fp_only, safe_min, al_cons(p, acc));
    } else {
      const auto g1 = [&]() -> AlVal {
        if (al_is_null(al_tail(al_tail(xs)))) {
          return nullptr;
        } else {
          return al_or(
            al_if(al_truthy(fp_only), [&]() { return nullptr; }, [&]() { return xa_be_a64_pp_gap1_safe(xs, safe_min); }),
            [&]() -> AlVal {
              return xa_be_a64_pp_gap1_load(xs, fp_only, safe_min);
            }
          );
        }
      }();
      if (!al_is_null(g1)) {
        return xa_be_a64_pp_re_pair_loop(
          al_head(g1),
          fp_only,
          safe_min,
          xa_rev_prepend(al_tail(g1), acc)
        );
      } else {
        return xa_be_a64_pp_re_pair_loop(al_tail(xs), fp_only, safe_min, al_cons(i0, acc));
      }
    }
  }
}

/// Safe gap-1 store pairing after `post-peep`: either middle op loads a private `[x29, safe-min..-16]` slot while
/// storing to heap `b != 29`, OR stores target private `[x29, safe-min..-16]` slots while middle op loads heap `lb < 29`.
// local
[[nodiscard]] AlVal xa_be_a64_pp_gap1_safe(auto xs, auto safe_min) {
  const auto i0 = al_nth(int64_t{0}, xs);
  const auto i1 = al_nth(int64_t{1}, xs);
  const auto i2 = al_nth(int64_t{2}, xs);
  const auto tail = al_tail(al_tail(al_tail(xs)));
  const auto m0 = xa_be_a64_peep_mem_info(i0);
  const auto m2 = xa_be_a64_peep_mem_info(i2);
  const auto lsz = xa_be_a64_g1_load_sz(al_head(i1));
  if (!((!al_is_null(m0)) &&
    (!al_is_null(m2)) &&
    (lsz > int64_t{0}) &&
    al_eq(al_nth(int64_t{0}, m0), al_sym("x")) &&
    al_eq(al_nth(int64_t{0}, m2), al_sym("x")) &&
    (!(al_truthy(al_nth(int64_t{1}, m0)))) &&
    (!(al_truthy(al_nth(int64_t{1}, m2)))) &&
    (al_nth(int64_t{3}, m0) == al_nth(int64_t{3}, m2)))) {
    return nullptr;
  } else {
    const auto r0 = al_nth(int64_t{2}, m0);
    const auto r2 = al_nth(int64_t{2}, m2);
    const auto b = al_nth(int64_t{3}, m0);
    const auto o0 = al_nth(int64_t{4}, m0);
    const auto o2 = al_nth(int64_t{4}, m2);
    const auto fwd = (o2 == al_fx_add(o0, int64_t{8}));
    const auto rev = ((!al_truthy(fwd)) && (o0 == al_fx_add(o2, int64_t{8})));
    const auto lo = al_if(al_truthy(fwd), [&]() { return o0; }, [&]() { return o2; });
    const auto ok_align = al_and(
      al_or(fwd, [&]() -> AlVal { return rev; }),
      [&]() -> AlVal {
        return ((lo & int64_t{7}) == int64_t{0});
      }
    );
    const auto q = al_if(al_truthy(ok_align), [&]() { return al_div(lo, int64_t{8}); }, [&]() { return int64_t{999}; });
    const auto lb = al_nth(int64_t{2}, i1);
    const auto lo1 = al_nth(int64_t{3}, i1);
    const auto disj_a = ((b < int64_t{29}) &&
      (lb == int64_t{29}) &&
      (lo1 >= safe_min) &&
      (lo1 < int64_t{-8}) &&
      ((!(b == int64_t{28})) || (lo >= int64_t{232})));
    const auto disj_b = ((b == int64_t{29}) &&
      (lo >= safe_min) &&
      (lo < int64_t{-16}) &&
      (lb < int64_t{29}) &&
      (!(lb == int64_t{16})) &&
      (!(lb == int64_t{17})));
    const auto ok_base = al_and(
      ok_align,
      [&]() -> AlVal {
        return al_and(
          (q >= int64_t{-64}),
          [&]() -> AlVal {
            return al_and(
              (q <= int64_t{63}),
              [&]() -> AlVal {
                return al_and(
                  (!(b == int64_t{16})),
                  [&]() -> AlVal {
                    return al_and(
                      (!(b == int64_t{17})),
                      [&]() -> AlVal {
                        return al_or(disj_a, [&]() -> AlVal { return disj_b; });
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
    if (!al_truthy(ok_base)) {
      return nullptr;
    } else if ((r0 == int64_t{16}) &&
      (r2 == int64_t{16}) &&
      al_equal(al_nth(int64_t{1}, i1), int64_t{16}) &&
      (!(lb == int64_t{17})) &&
      al_is_pair(tail) &&
      al_truthy(xa_be_a64_peep_gpr_dead_in_p(tail, int64_t{17}, int64_t{24})) &&
      al_truthy(xa_be_a64_peep_gpr_dead_in_p(tail, int64_t{16}, int64_t{24}))) {
      const auto i1n = al_cons(al_head(i1), al_cons(int64_t{17}, al_tail(al_tail(i1))));
      const auto rlo = (al_truthy(fwd) ? int64_t{16} : int64_t{17});
      const auto rhi = (al_truthy(fwd) ? int64_t{17} : int64_t{16});
      return al_cons(tail, al_list(i1n, al_list(al_sym("stp-off"), rlo, rhi, b, q)));
    } else if ((!(r0 == r2)) &&
      (r2 < int64_t{29}) &&
      (!(r2 == b)) &&
      al_equal(al_nth(int64_t{1}, i1), r2)) {
      const auto rlo = al_if(al_truthy(fwd), [&]() { return r0; }, [&]() { return r2; });
      const auto rhi = al_if(al_truthy(fwd), [&]() { return r2; }, [&]() { return r0; });
      return al_cons(tail, al_list(i1, al_list(al_sym("stp-off"), rlo, rhi, b, q)));
    } else {
      return nullptr;
    }
  }
}

/// Run lightweight adjacent + safe-slot gap-1 `ldp`/`stp` pairing after `post-peep` rules.
[[nodiscard]] AlVal xa_be_a64_pp_re_pair(auto xs, auto fp_only, auto safe_min) {
  return xa_be_a64_pp_re_pair_loop(xs, fp_only, safe_min, nullptr);
}

/// True when opcode `op` is a pure single-GPR-def whose operand 1 can be retargeted to an immediately following `mov-rr`.
// local
[[nodiscard]] AlVal xa_be_a64_pp_retgt_ok_op_p(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("movz")) || al_equal(xar_case_k, al_sym("movn")) || al_equal(xar_case_k, al_sym("add-i")) || al_equal(xar_case_k, al_sym("add-i12")) || al_equal(xar_case_k, al_sym("sub-i")) || al_equal(xar_case_k, al_sym("sub-i12")) || al_equal(xar_case_k, al_sym("add-r")) || al_equal(xar_case_k, al_sym("sub-r")) || al_equal(xar_case_k, al_sym("add-r-lsl")) || al_equal(xar_case_k, al_sym("add-r-lsr")) || al_equal(xar_case_k, al_sym("add-r-asr")) || al_equal(xar_case_k, al_sym("sub-r-lsl")) || al_equal(xar_case_k, al_sym("sub-r-lsr")) || al_equal(xar_case_k, al_sym("sub-r-asr")) || al_equal(xar_case_k, al_sym("and-r")) || al_equal(xar_case_k, al_sym("bic-r")) || al_equal(xar_case_k, al_sym("orr-r")) || al_equal(xar_case_k, al_sym("eor-r")) || al_equal(xar_case_k, al_sym("orn-r")) || al_equal(xar_case_k, al_sym("and-r-lsl")) || al_equal(xar_case_k, al_sym("and-r-lsr")) || al_equal(xar_case_k, al_sym("and-r-asr")) || al_equal(xar_case_k, al_sym("orr-r-lsl")) || al_equal(xar_case_k, al_sym("orr-r-lsr")) || al_equal(xar_case_k, al_sym("orr-r-asr")) || al_equal(xar_case_k, al_sym("eor-r-lsl")) || al_equal(xar_case_k, al_sym("eor-r-lsr")) || al_equal(xar_case_k, al_sym("eor-r-asr")) || al_equal(xar_case_k, al_sym("mul")) || al_equal(xar_case_k, al_sym("smulh")) || al_equal(xar_case_k, al_sym("umulh")) || al_equal(xar_case_k, al_sym("sdiv")) || al_equal(xar_case_k, al_sym("udiv")) || al_equal(xar_case_k, al_sym("udiv32")) || al_equal(xar_case_k, al_sym("madd")) || al_equal(xar_case_k, al_sym("msub")) || al_equal(xar_case_k, al_sym("and-bm")) || al_equal(xar_case_k, al_sym("and-bm0")) || al_equal(xar_case_k, al_sym("orr-bm")) || al_equal(xar_case_k, al_sym("orr-bm0")) || al_equal(xar_case_k, al_sym("eor-bm")) || al_equal(xar_case_k, al_sym("eor-bm0")) || al_equal(xar_case_k, al_sym("lslv")) || al_equal(xar_case_k, al_sym("lsrv")) || al_equal(xar_case_k, al_sym("asrv")) || al_equal(xar_case_k, al_sym("rorv")) || al_equal(xar_case_k, al_sym("rorv32")) || al_equal(xar_case_k, al_sym("ror-i32")) || al_equal(xar_case_k, al_sym("ror-i64")) || al_equal(xar_case_k, al_sym("ubfm")) || al_equal(xar_case_k, al_sym("sbfm")) || al_equal(xar_case_k, al_sym("rbit")) || al_equal(xar_case_k, al_sym("clz")) || al_equal(xar_case_k, al_sym("rev")) || al_equal(xar_case_k, al_sym("rev32")) || al_equal(xar_case_k, al_sym("neg-r")) || al_equal(xar_case_k, al_sym("mvn-r")) || al_equal(xar_case_k, al_sym("cset")) || al_equal(xar_case_k, al_sym("csel")) || al_equal(xar_case_k, al_sym("csinc")) || al_equal(xar_case_k, al_sym("csinv")) || al_equal(xar_case_k, al_sym("csneg")) || al_equal(xar_case_k, al_sym("adr-lbl")) || al_equal(xar_case_k, al_sym("adr-lbl-add")) || al_equal(xar_case_k, al_sym("fmov-xd")) || al_equal(xar_case_k, al_sym("fmov-xs")) || al_equal(xar_case_k, al_sym("fcvtzs-xd")) || al_equal(xar_case_k, al_sym("v-umov-b")) || al_equal(xar_case_k, al_sym("v-umov-h")) || al_equal(xar_case_k, al_sym("v-umov-s")) || al_equal(xar_case_k, al_sym("v-umov-d")) || al_equal(xar_case_k, al_sym("v-smov-b")) || al_equal(xar_case_k, al_sym("v-smov-h")) || al_equal(xar_case_k, al_sym("v-smov-s")) || al_equal(xar_case_k, al_sym("ldr-x")) || al_equal(xar_case_k, al_sym("ldur-x")) || al_equal(xar_case_k, al_sym("ldr-w")) || al_equal(xar_case_k, al_sym("ldur-w")) || al_equal(xar_case_k, al_sym("ldrsw-x")) || al_equal(xar_case_k, al_sym("ldursw-x")) || al_equal(xar_case_k, al_sym("ldr-h")) || al_equal(xar_case_k, al_sym("ldur-h")) || al_equal(xar_case_k, al_sym("ldrsh-x")) || al_equal(xar_case_k, al_sym("ldursh-x")) || al_equal(xar_case_k, al_sym("ldr-b")) || al_equal(xar_case_k, al_sym("ldur-b")) || al_equal(xar_case_k, al_sym("ldrsb-x")) || al_equal(xar_case_k, al_sym("ldursb-x")) || al_equal(xar_case_k, al_sym("ldr-rx")) || al_equal(xar_case_k, al_sym("ldr-rw")) || al_equal(xar_case_k, al_sym("ldrsw-rx")) || al_equal(xar_case_k, al_sym("ldr-rh")) || al_equal(xar_case_k, al_sym("ldrsh-rx")) || al_equal(xar_case_k, al_sym("ldr-rb")) || al_equal(xar_case_k, al_sym("ldrsb-rx"))) {
    return true;
  } else {
    return nullptr;
  }
}

/// Fold `(orr-bm/orr-bm0 r 31 immr imms)` + `(and-r/orr-r/eor-r/tst-r ...)` using `r` into 1-insn `*-bm`/`*-bm0`.
// local
[[nodiscard]] AlVal xa_be_a64_pp_fold_bm(auto ins, auto i1, auto tail, auto lbl_m, auto lin_m, auto call_use_m, auto single_ret_p, auto raw_mv_p) {
  const auto op = al_head(ins);
  const auto r = al_nth(int64_t{1}, ins);
  const auto immr = al_nth(int64_t{3}, ins);
  const auto imms = al_nth(int64_t{4}, ins);
  const auto bm0 = al_eq(op, al_sym("orr-bm0"));
  const auto op1 = al_head(i1);
  if ((al_eq(op1, al_sym("and-r")) || al_eq(op1, al_sym("orr-r")) || al_eq(op1, al_sym("eor-r"))) &&
    (al_nth(int64_t{1}, i1) < int64_t{31}) &&
    (al_nth(int64_t{2}, i1) < int64_t{31}) &&
    (al_nth(int64_t{3}, i1) < int64_t{31})) {
    const auto d = al_nth(int64_t{1}, i1);
    const auto a = al_nth(int64_t{2}, i1);
    const auto b = al_nth(int64_t{3}, i1);
    const auto other = [&]() -> AlVal {
      if ((b == r) && (!(a == r))) {
        return a;
      } else if ((a == r) && (!(b == r))) {
        return b;
      } else {
        return int64_t{-1};
      }
    }();
    if ((other >= int64_t{0}) &&
      ((d == r) ||
        al_truthy(xa_be_a64_pp_dead_after_p(
          r,
          tail,
          lbl_m,
          lin_m,
          call_use_m,
          single_ret_p,
          single_ret_p,
          raw_mv_p,
          int64_t{32}
        )))) {
      const auto nop = [&]() -> AlVal {
        const auto xar_case_k = op1;
        if (al_equal(xar_case_k, al_sym("and-r"))) {
          if (al_truthy(bm0)) {
            return al_sym("and-bm0");
          } else {
            return al_sym("and-bm");
          }
        } else if (al_equal(xar_case_k, al_sym("orr-r"))) {
          if (al_truthy(bm0)) {
            return al_sym("orr-bm0");
          } else {
            return al_sym("orr-bm");
          }
        } else {
          if (al_truthy(bm0)) {
            return al_sym("eor-bm0");
          } else {
            return al_sym("eor-bm");
          }
        }
      }();
      return al_cons(al_list(nop, d, other, immr, imms), tail);
    } else {
      return nullptr;
    }
  } else if (al_eq(op1, al_sym("tst-r")) &&
    (al_nth(int64_t{1}, i1) < int64_t{31}) &&
    (al_nth(int64_t{2}, i1) < int64_t{31})) {
    const auto a = al_nth(int64_t{1}, i1);
    const auto b = al_nth(int64_t{2}, i1);
    const auto other = [&]() -> AlVal {
      if ((b == r) && (!(a == r))) {
        return a;
      } else if ((a == r) && (!(b == r))) {
        return b;
      } else {
        return int64_t{-1};
      }
    }();
    if ((other >= int64_t{0}) &&
      al_truthy(xa_be_a64_pp_dead_after_p(
        r,
        tail,
        lbl_m,
        lin_m,
        call_use_m,
        single_ret_p,
        single_ret_p,
        raw_mv_p,
        int64_t{32}
      ))) {
      return al_cons(al_list((al_truthy(bm0) ? al_sym("tst-bm0") : al_sym("tst-bm")), other, immr, imms), tail);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Fold CFG-dead `ubfm`/`sbfm` shift + ALU/cmp/tst/`and-bm`/`sbfm` or 3-insn `lsr+lsl+orr` -> `ror-i64`.
// local
[[nodiscard]] AlVal xa_be_a64_pp_fold_shift(auto ins, auto i1, auto tail, auto lbl_m, auto lin_m, auto call_use_m, auto single_ret_p, auto raw_mv_p) {
  const auto d = al_nth(int64_t{1}, ins);
  const auto rn = al_nth(int64_t{2}, ins);
  const auto op1 = al_head(i1);
  const auto sk = xa_be_a64_peep_shift_kind(ins);
  if (al_is_null(sk) || (!(rn < int64_t{31})) || (!(d < int64_t{31}))) {
    return nullptr;
  } else if (al_eq(al_head(ins), al_sym("ubfm")) &&
    al_eq(op1, al_sym("ubfm")) &&
    al_is_pair(tail) &&
    al_eq(al_head(al_head(tail)), al_sym("orr-r")) &&
    (al_nth(int64_t{2}, i1) == rn) &&
    (!(d == rn)) &&
    (!(al_nth(int64_t{1}, i1) == rn)) &&
    (!(d == al_nth(int64_t{1}, i1)))) {
    const auto t2 = al_nth(int64_t{1}, i1);
    const auto i2 = al_head(tail);
    const auto tail2 = al_tail(tail);
    const auto dst = al_nth(int64_t{1}, i2);
    const auto a = al_nth(int64_t{2}, i2);
    const auto b = al_nth(int64_t{3}, i2);
    const auto s = [&]() -> AlVal {
      if ((al_nth(int64_t{4}, ins) == int64_t{63}) &&
        (al_nth(int64_t{3}, ins) > int64_t{0}) &&
        (al_nth(int64_t{3}, i1) == al_nth(int64_t{3}, ins)) &&
        (al_nth(int64_t{4}, i1) == al_fx_sub(al_nth(int64_t{3}, ins), int64_t{1}))) {
        return al_nth(int64_t{3}, ins);
      } else if ((al_nth(int64_t{4}, i1) == int64_t{63}) &&
        (al_nth(int64_t{3}, i1) > int64_t{0}) &&
        (al_nth(int64_t{3}, ins) == al_nth(int64_t{3}, i1)) &&
        (al_nth(int64_t{4}, ins) == al_fx_sub(al_nth(int64_t{3}, i1), int64_t{1}))) {
        return al_nth(int64_t{3}, i1);
      } else {
        return int64_t{0};
      }
    }();
    if ((s > int64_t{0}) &&
      (dst < int64_t{31}) &&
      (((a == d) && (b == t2)) || ((a == t2) && (b == d))) &&
      ((dst == d) ||
        al_truthy(xa_be_a64_pp_dead_after_p(
          d,
          tail2,
          lbl_m,
          lin_m,
          call_use_m,
          single_ret_p,
          single_ret_p,
          raw_mv_p,
          int64_t{32}
        ))) &&
      ((dst == t2) ||
        al_truthy(xa_be_a64_pp_dead_after_p(
          t2,
          tail2,
          lbl_m,
          lin_m,
          call_use_m,
          single_ret_p,
          single_ret_p,
          raw_mv_p,
          int64_t{32}
        )))) {
      return al_cons(al_list(al_sym("ror-i64"), dst, rn, s), tail2);
    } else {
      return nullptr;
    }
  } else if ((al_eq(al_head(sk), al_sym("lsr")) || al_eq(al_head(sk), al_sym("asr"))) &&
    al_eq(op1, al_sym("and-bm")) &&
    al_equal(al_nth(int64_t{2}, i1), d) &&
    al_equal(al_nth(int64_t{3}, i1), int64_t{0}) &&
    (al_fx_add(al_tail(sk), al_nth(int64_t{4}, i1)) <= int64_t{63}) &&
    (al_nth(int64_t{1}, i1) < int64_t{31}) &&
    (al_equal(al_nth(int64_t{1}, i1), d) ||
      al_truthy(xa_be_a64_pp_dead_after_p(
        d,
        tail,
        lbl_m,
        lin_m,
        call_use_m,
        single_ret_p,
        single_ret_p,
        raw_mv_p,
        int64_t{32}
      )))) {
    return al_cons(al_list(
      al_sym("ubfm"),
      al_nth(int64_t{1}, i1),
      rn,
      al_tail(sk),
      al_fx_add(al_tail(sk), al_nth(int64_t{4}, i1))
    ), tail);
  } else if (al_eq(al_head(sk), al_sym("asr")) &&
    al_eq(op1, al_sym("sbfm")) &&
    al_equal(al_nth(int64_t{2}, i1), d) &&
    al_equal(al_nth(int64_t{3}, i1), int64_t{0}) &&
    (al_fx_add(al_tail(sk), al_nth(int64_t{4}, i1)) <= int64_t{63}) &&
    (al_nth(int64_t{1}, i1) < int64_t{31}) &&
    (al_equal(al_nth(int64_t{1}, i1), d) ||
      al_truthy(xa_be_a64_pp_dead_after_p(
        d,
        tail,
        lbl_m,
        lin_m,
        call_use_m,
        single_ret_p,
        single_ret_p,
        raw_mv_p,
        int64_t{32}
      )))) {
    return al_cons(al_list(
      al_sym("sbfm"),
      al_nth(int64_t{1}, i1),
      rn,
      al_tail(sk),
      al_fx_add(al_tail(sk), al_nth(int64_t{4}, i1))
    ), tail);
  } else if (al_eq(op1, al_sym("cmp-r")) &&
    al_equal(al_nth(int64_t{2}, i1), d) &&
    (!(al_equal(al_nth(int64_t{1}, i1), d))) &&
    (al_nth(int64_t{1}, i1) < int64_t{31}) &&
    al_truthy(xa_be_a64_pp_dead_after_p(
      d,
      tail,
      lbl_m,
      lin_m,
      call_use_m,
      single_ret_p,
      single_ret_p,
      raw_mv_p,
      int64_t{32}
    ))) {
    return al_cons(al_list(
      [&]() -> AlVal {
        const auto xar_case_k = al_head(sk);
        if (al_equal(xar_case_k, al_sym("lsl"))) {
          return al_sym("cmp-r-lsl");
        } else if (al_equal(xar_case_k, al_sym("lsr"))) {
          return al_sym("cmp-r-lsr");
        } else {
          return al_sym("cmp-r-asr");
        }
      }(),
      al_nth(int64_t{1}, i1),
      rn,
      al_tail(sk)
    ), tail);
  } else if (al_eq(op1, al_sym("tst-r")) &&
    al_truthy(xa_be_a64_pp_dead_after_p(
      d,
      tail,
      lbl_m,
      lin_m,
      call_use_m,
      single_ret_p,
      single_ret_p,
      raw_mv_p,
      int64_t{32}
    ))) {
    const auto a = al_nth(int64_t{1}, i1);
    const auto b = al_nth(int64_t{2}, i1);
    const auto top = [&]() -> AlVal {
      const auto xar_case_k = al_head(sk);
      if (al_equal(xar_case_k, al_sym("lsl"))) {
        return al_sym("tst-r-lsl");
      } else if (al_equal(xar_case_k, al_sym("lsr"))) {
        return al_sym("tst-r-lsr");
      } else {
        return al_sym("tst-r-asr");
      }
    }();
    if (al_equal(b, d) && (!(al_equal(a, d))) && (a < int64_t{31})) {
      return al_cons(al_list(top, a, rn, al_tail(sk)), tail);
    } else if (al_equal(a, d) && (!(al_equal(b, d))) && (b < int64_t{31})) {
      return al_cons(al_list(top, b, rn, al_tail(sk)), tail);
    } else {
      return nullptr;
    }
  } else {
    const auto mop = xa_be_a64_peep_sh_op(op1, al_head(sk));
    if (al_is_null(mop) ||
      (!(al_nth(int64_t{1}, i1) < int64_t{31})) ||
      (!(al_equal(al_nth(int64_t{1}, i1), d) ||
        al_truthy(xa_be_a64_pp_dead_after_p(
          d,
          tail,
          lbl_m,
          lin_m,
          call_use_m,
          single_ret_p,
          single_ret_p,
          raw_mv_p,
          int64_t{32}
        ))))) {
      return nullptr;
    } else {
      const auto dst = al_nth(int64_t{1}, i1);
      const auto a = al_nth(int64_t{2}, i1);
      const auto b = al_nth(int64_t{3}, i1);
      if (al_equal(b, d) && (!(al_equal(a, d))) && (a < int64_t{31})) {
        return al_cons(al_list(mop, dst, a, rn, al_tail(sk)), tail);
      } else if ((!(al_eq(op1, al_sym("sub-r")))) &&
        al_equal(a, d) &&
        (!(al_equal(b, d))) &&
        (b < int64_t{31})) {
        return al_cons(al_list(mop, dst, b, rn, al_tail(sk)), tail);
      } else {
        return nullptr;
      }
    }
  }
}

/// True when `ins` is a pure non-flag-touching op safe to cross for `cset r cc; <1..3 ops>; cmp-i r 0; csel`.
// local
[[nodiscard]] AlVal xa_be_a64_pp_noflag_mid_p(auto ins, auto r) {
  const auto op = al_head(ins);
  return al_and(
    [&]() -> AlVal {
      const auto xar_case_k = op;
      if (al_equal(xar_case_k, al_sym("ldr-x")) || al_equal(xar_case_k, al_sym("ldur-x")) || al_equal(xar_case_k, al_sym("ldr-w")) || al_equal(xar_case_k, al_sym("ldur-w")) || al_equal(xar_case_k, al_sym("ldrsw-x")) || al_equal(xar_case_k, al_sym("ldursw-x")) || al_equal(xar_case_k, al_sym("ldr-h")) || al_equal(xar_case_k, al_sym("ldur-h")) || al_equal(xar_case_k, al_sym("ldrsh-x")) || al_equal(xar_case_k, al_sym("ldursh-x")) || al_equal(xar_case_k, al_sym("ldr-b")) || al_equal(xar_case_k, al_sym("ldur-b")) || al_equal(xar_case_k, al_sym("ldrsb-x")) || al_equal(xar_case_k, al_sym("ldursb-x")) || al_equal(xar_case_k, al_sym("ldr-d")) || al_equal(xar_case_k, al_sym("ldur-d")) || al_equal(xar_case_k, al_sym("ldr-s")) || al_equal(xar_case_k, al_sym("ldur-s")) || al_equal(xar_case_k, al_sym("ldr-q")) || al_equal(xar_case_k, al_sym("ldur-q")) || al_equal(xar_case_k, al_sym("movz")) || al_equal(xar_case_k, al_sym("movn")) || al_equal(xar_case_k, al_sym("movk")) || al_equal(xar_case_k, al_sym("mov-rr")) || al_equal(xar_case_k, al_sym("orr-bm")) || al_equal(xar_case_k, al_sym("orr-bm0")) || al_equal(xar_case_k, al_sym("and-bm")) || al_equal(xar_case_k, al_sym("and-bm0")) || al_equal(xar_case_k, al_sym("eor-bm")) || al_equal(xar_case_k, al_sym("eor-bm0")) || al_equal(xar_case_k, al_sym("add-i")) || al_equal(xar_case_k, al_sym("sub-i")) || al_equal(xar_case_k, al_sym("add-i12")) || al_equal(xar_case_k, al_sym("sub-i12")) || al_equal(xar_case_k, al_sym("add-r")) || al_equal(xar_case_k, al_sym("sub-r")) || al_equal(xar_case_k, al_sym("ubfm")) || al_equal(xar_case_k, al_sym("sbfm")) || al_equal(xar_case_k, al_sym("neg-r")) || al_equal(xar_case_k, al_sym("mvn-r"))) {
        return true;
      } else {
        return nullptr;
      }
    }(),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto ud = xa_be_a64_peep_live_ud(ins, int64_t{0}, int64_t{0}, nullptr);
        const auto rb = al_shl(int64_t{1}, r);
        return (((ud & rb) == int64_t{0}) &&
          ((al_shr(ud, int64_t{29}) & rb) == int64_t{0}) &&
          (!(al_eq(op, al_sym("movk")) && al_equal(al_nth(int64_t{1}, ins), r))));
      }();
    }
  );
}

/// Scan across 1..3 flag-preserving ops after `(cset r cc)` for `(cmp-i r 0); (csel dst a b ne/eq)`, returning `(out-xs . tail)` or nil.
// local
[[nodiscard]] AlVal xa_be_a64_pp_fold_cset_gap(auto r, auto cc, auto xs, auto mids, int64_t rem, auto lbl_m, auto lin_m, auto flag_m, auto call_use_m, auto single_ret_p, auto raw_mv_p) {
  if (al_is_null(xs) || al_is_null(al_tail(xs))) {
    return nullptr;
  } else {
    const auto i0 = al_head(xs);
    const auto i1 = al_head(al_tail(xs));
    const auto tail = al_tail(al_tail(xs));
    if (al_is_pair(mids) &&
      al_eq(al_head(i0), al_sym("cmp-i")) &&
      al_equal(al_nth(int64_t{1}, i0), r) &&
      al_equal(al_nth(int64_t{2}, i0), int64_t{0}) &&
      al_eq(al_head(i1), al_sym("csel")) &&
      (!(al_equal(al_nth(int64_t{2}, i1), r))) &&
      (!(al_equal(al_nth(int64_t{3}, i1), r))) &&
      (al_equal(al_nth(int64_t{4}, i1), "ne") ||
        al_equal(al_nth(int64_t{4}, i1), "eq") ||
        al_equal(al_nth(int64_t{4}, i1), "e")) &&
      (al_equal(al_nth(int64_t{1}, i1), r) ||
        al_truthy(xa_be_a64_pp_dead_after_p(
          r,
          tail,
          lbl_m,
          lin_m,
          call_use_m,
          single_ret_p,
          single_ret_p,
          raw_mv_p,
          int64_t{32}
        ))) &&
      (!al_is_null(flag_m)) &&
      al_truthy(xa_be_a64_peep_flags_dead_next_p(tail, flag_m, int64_t{16}))) {
      const auto eff = al_if(al_equal(al_nth(int64_t{4}, i1), "ne"), [&]() { return cc; }, [&]() { return xa_be_a64_invert_cc(cc); });
      return al_cons(xa_append_fast(
        al_reverse(mids),
        al_list(
          al_list(
            al_sym("csel"),
            al_nth(int64_t{1}, i1),
            al_nth(int64_t{2}, i1),
            al_nth(int64_t{3}, i1),
            eff
          )
        )
      ), tail);
    } else if ((rem > int64_t{0}) && al_truthy(xa_be_a64_pp_noflag_mid_p(i0, r))) {
      return xa_be_a64_pp_fold_cset_gap(
        r,
        cc,
        al_tail(xs),
        al_cons(i0, mids),
        al_fx_sub(rem, int64_t{1}),
        lbl_m,
        lin_m,
        flag_m,
        call_use_m,
        single_ret_p,
        raw_mv_p
      );
    } else {
      return nullptr;
    }
  }
}

/// Public entry to `xa-be-a64-pp-fold-shift` for gap-1 shift fusion in `xa_be_a64_media_leaf.aln`.
[[nodiscard]] AlVal xa_be_a64_pp_fold_shift_pub(auto ins, auto i1, auto tail, auto lbl_m, auto lin_m, auto call_use_m, auto single_ret_p, auto raw_mv_p) {
  return xa_be_a64_pp_fold_shift(ins, i1, tail, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p);
}

/// Fold `(mov-rr r s)` into immediately following register-offset load/store `(ldr/str-r* rt rn rm sbit)`.
// local
[[nodiscard]] AlVal xa_be_a64_pp_fold_mov_ldrx(auto r, auto s, auto i1, auto tail, auto lbl_m, auto lin_m, auto call_use_m, auto single_ret_p, auto raw_mv_p) {
  return xa_be_a64_pp_fold_mov_memrx(
    r,
    s,
    i1,
    tail,
    lbl_m,
    lin_m,
    call_use_m,
    single_ret_p,
    raw_mv_p
  );
}

/// CFG-liveness post-peephole extension: bitmask fold, shift-ALU/ubfx/sbfx/ror, mul->madd/msub, tst->tbz/tbnz, mov retarget/ldrx.
[[nodiscard]] AlVal xa_be_a64_pp_ext_rule(auto ins, auto r1, auto lbl_m, auto lin_m, auto flag_m, auto call_use_m, auto single_ret_p, auto raw_mv_p) {
  if (al_is_null(r1)) {
    return nullptr;
  } else {
    const auto op = al_head(ins);
    const auto i1 = al_head(r1);
    const auto tail = al_tail(r1);
    if ((al_eq(op, al_sym("orr-bm")) || al_eq(op, al_sym("orr-bm0"))) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{31}) &&
      (al_nth(int64_t{1}, ins) < int64_t{31}) &&
      (!(al_is_null(xa_be_a64_pp_fold_bm(ins, i1, tail, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p))))) {
      return xa_be_a64_pp_fold_bm(ins, i1, tail, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p);
    } else if ((al_eq(op, al_sym("ubfm")) || al_eq(op, al_sym("sbfm"))) &&
      (!(al_is_null(xa_be_a64_pp_fold_shift(ins, i1, tail, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p))))) {
      return xa_be_a64_pp_fold_shift(ins, i1, tail, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p);
    } else if (al_eq(op, al_sym("mul")) &&
      (al_eq(al_head(i1), al_sym("add-r")) || al_eq(al_head(i1), al_sym("sub-r"))) &&
      (al_nth(int64_t{1}, ins) < int64_t{31}) &&
      (al_nth(int64_t{2}, ins) < int64_t{31}) &&
      (al_nth(int64_t{3}, ins) < int64_t{31}) &&
      (al_nth(int64_t{1}, i1) < int64_t{31}) &&
      (al_nth(int64_t{2}, i1) < int64_t{31}) &&
      (al_nth(int64_t{3}, i1) < int64_t{31}) &&
      (al_equal(al_nth(int64_t{1}, i1), al_nth(int64_t{1}, ins)) ||
        al_truthy(xa_be_a64_pp_dead_after_p(
          al_nth(int64_t{1}, ins),
          tail,
          lbl_m,
          lin_m,
          call_use_m,
          single_ret_p,
          single_ret_p,
          raw_mv_p,
          int64_t{32}
        )))) {
      const auto d = al_nth(int64_t{1}, ins);
      const auto ma = al_nth(int64_t{2}, ins);
      const auto mb = al_nth(int64_t{3}, ins);
      const auto dst = al_nth(int64_t{1}, i1);
      const auto x = al_nth(int64_t{2}, i1);
      const auto y = al_nth(int64_t{3}, i1);
      if (al_eq(al_head(i1), al_sym("add-r")) && (x == d) && (!(y == d))) {
        return al_cons(al_list(al_sym("madd"), dst, ma, mb, y), tail);
      } else if (al_eq(al_head(i1), al_sym("add-r")) && (y == d) && (!(x == d))) {
        return al_cons(al_list(al_sym("madd"), dst, ma, mb, x), tail);
      } else if (al_eq(al_head(i1), al_sym("sub-r")) && (y == d) && (!(x == d))) {
        return al_cons(al_list(al_sym("msub"), dst, ma, mb, x), tail);
      } else {
        return nullptr;
      }
    } else if (al_eq(op, al_sym("tst-bm")) &&
      al_equal(al_nth(int64_t{3}, ins), int64_t{0}) &&
      (al_nth(int64_t{1}, ins) < int64_t{31}) &&
      al_eq(al_head(i1), al_sym("bcond")) &&
      (al_equal(al_nth(int64_t{1}, i1), "eq") ||
        al_equal(al_nth(int64_t{1}, i1), "e") ||
        al_equal(al_nth(int64_t{1}, i1), "ne")) &&
      (!al_is_null(flag_m)) &&
      al_truthy(xa_be_a64_peep_flags_dead_both_p(tail, al_nth(int64_t{2}, i1), flag_m))) {
      const auto bit = (al_fx_sub(int64_t{64}, al_nth(int64_t{2}, ins)) & int64_t{63});
      return al_cons(al_list(
        (al_equal(al_nth(int64_t{1}, i1), "ne") ? al_sym("tbnz") : al_sym("tbz")),
        al_nth(int64_t{1}, ins),
        bit,
        al_nth(int64_t{2}, i1)
      ), tail);
    } else if (al_eq(al_head(i1), al_sym("mov-rr")) &&
      al_truthy(xa_be_a64_pp_retgt_ok_op_p(op)) &&
      (al_nth(int64_t{1}, ins) < int64_t{29}) &&
      (al_nth(int64_t{1}, i1) < int64_t{29}) &&
      (al_nth(int64_t{2}, i1) == al_nth(int64_t{1}, ins)) &&
      (!(al_nth(int64_t{1}, i1) == al_nth(int64_t{1}, ins))) &&
      al_truthy(xa_be_a64_pp_dead_after_p(
        al_nth(int64_t{1}, ins),
        tail,
        lbl_m,
        lin_m,
        call_use_m,
        single_ret_p,
        single_ret_p,
        raw_mv_p,
        int64_t{32}
      ))) {
      return al_cons(al_cons(op, al_cons(al_nth(int64_t{1}, i1), al_tail(al_tail(ins)))), tail);
    } else if (al_eq(op, al_sym("mov-rr")) &&
      (al_nth(int64_t{1}, ins) < int64_t{29}) &&
      (al_nth(int64_t{2}, ins) < int64_t{29}) &&
      (!(al_nth(int64_t{1}, ins) == al_nth(int64_t{2}, ins))) &&
      (!(al_is_null(xa_be_a64_pp_fold_mov_ldrx(
        al_nth(int64_t{1}, ins),
        al_nth(int64_t{2}, ins),
        i1,
        tail,
        lbl_m,
        lin_m,
        call_use_m,
        single_ret_p,
        raw_mv_p
      ))))) {
      return xa_be_a64_pp_fold_mov_ldrx(
        al_nth(int64_t{1}, ins),
        al_nth(int64_t{2}, ins),
        i1,
        tail,
        lbl_m,
        lin_m,
        call_use_m,
        single_ret_p,
        raw_mv_p
      );
    } else {
      return xa_be_a64_pp_ext_rule_w2(
        ins,
        i1,
        tail,
        lbl_m,
        lin_m,
        call_use_m,
        single_ret_p,
        raw_mv_p
      );
    }
  }
}

/// Try non-adjacent `cset r cc; <1..3 non-flag ops>; cmp-i r 0; csel` fold, returning `(out-xs . tail)` or nil.
[[nodiscard]] AlVal xa_be_a64_pp_try_cset_gap(auto ins, auto r1, auto lbl_m, auto lin_m, auto flag_m, auto call_use_m, auto single_ret_p, auto raw_mv_p) {
  if (al_eq(al_head(ins), al_sym("cset")) &&
    (al_nth(int64_t{1}, ins) < int64_t{29}) &&
    (xa_be_a64_cc_code(al_nth(int64_t{2}, ins)) < int64_t{14})) {
    return xa_be_a64_pp_fold_cset_gap(
      al_nth(int64_t{1}, ins),
      al_nth(int64_t{2}, ins),
      r1,
      nullptr,
      int64_t{3},
      lbl_m,
      lin_m,
      flag_m,
      call_use_m,
      single_ret_p,
      raw_mv_p
    );
  } else {
    return nullptr;
  }
}

/// Remove every entry `(k -> expr)` in `vm` where `k` or `expr`'s source reg is overwritten by bitmask `dm`.
// local
[[nodiscard]] AlVal xa_be_a64_vcse_kill(auto ks, auto dm, auto vm) {
  if (al_is_null(ks)) {
    return vm;
  } else {
    const auto k = al_head(ks);
    const auto e = al_get(vm, k);
    const auto hit = al_or(
      (!((dm & al_shl(int64_t{1}, k)) == int64_t{0})),
      [&]() -> AlVal {
        return al_and(
          al_is_pair(e),
          [&]() -> AlVal {
            return [&]() -> AlVal {
              const auto t0 = al_head(e);
              return ((al_eq(t0, al_sym("add-i")) ||
                  al_eq(t0, al_sym("sub-i")) ||
                  al_eq(t0, al_sym("sbfm")) ||
                  al_eq(t0, al_sym("ubfm"))) &&
                (!((dm & al_shl(int64_t{1}, al_nth(int64_t{1}, e))) == int64_t{0})));
            }();
          }
        );
      }
    );
    return xa_be_a64_vcse_kill(
      al_tail(ks),
      dm,
      al_if(al_truthy(hit), [&]() { return al_del(vm, k); }, [&]() { return vm; })
    );
  }
}

/// Extract trackable pure value-number expression `(tag ...)` for GPR def `ins`, or nil.
// local
[[nodiscard]] AlVal xa_be_a64_vcse_expr(auto ins) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("add-i")) || al_equal(xar_case_k, al_sym("sub-i"))) {
    if ((al_nth(int64_t{1}, ins) < int64_t{29}) &&
      (al_nth(int64_t{2}, ins) < int64_t{29}) &&
      (!(al_nth(int64_t{1}, ins) == al_nth(int64_t{2}, ins)))) {
      return al_list(op, al_nth(int64_t{2}, ins), al_nth(int64_t{3}, ins));
    } else {
      return nullptr;
    }
  } else if (al_equal(xar_case_k, al_sym("movz")) || al_equal(xar_case_k, al_sym("movn"))) {
    if (al_nth(int64_t{1}, ins) < int64_t{29}) {
      return al_list(op, al_nth(int64_t{2}, ins), al_nth(int64_t{3}, ins));
    } else {
      return nullptr;
    }
  } else if (al_equal(xar_case_k, al_sym("orr-bm")) || al_equal(xar_case_k, al_sym("orr-bm0"))) {
    if ((al_nth(int64_t{1}, ins) < int64_t{29}) && al_equal(al_nth(int64_t{2}, ins), int64_t{31})) {
      return al_list(op, al_nth(int64_t{3}, ins), al_nth(int64_t{4}, ins));
    } else {
      return nullptr;
    }
  } else if (al_equal(xar_case_k, al_sym("sbfm")) || al_equal(xar_case_k, al_sym("ubfm"))) {
    if ((al_nth(int64_t{1}, ins) < int64_t{29}) &&
      (al_nth(int64_t{2}, ins) < int64_t{29}) &&
      (!(al_nth(int64_t{1}, ins) == al_nth(int64_t{2}, ins)))) {
      return al_list(op, al_nth(int64_t{2}, ins), al_nth(int64_t{3}, ins), al_nth(int64_t{4}, ins));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Fold `and-r`/`orr-r`/`eor-r`/`tst-r` when one operand is tracked in `vm` as an `orr-bm`/`orr-bm0` bitmask constant.
// local
[[nodiscard]] AlVal xa_be_a64_vcse_bm_fold(auto ins, auto vm) {
  const auto op = al_head(ins);
  if ((al_eq(op, al_sym("and-r")) || al_eq(op, al_sym("orr-r")) || al_eq(op, al_sym("eor-r"))) &&
    (al_nth(int64_t{1}, ins) < int64_t{31}) &&
    (al_nth(int64_t{2}, ins) < int64_t{31}) &&
    (al_nth(int64_t{3}, ins) < int64_t{31})) {
    const auto d = al_nth(int64_t{1}, ins);
    const auto a = al_nth(int64_t{2}, ins);
    const auto b = al_nth(int64_t{3}, ins);
    const auto eb = al_if(al_has(vm, b), [&]() { return al_get(vm, b); }, [&]() { return nullptr; });
    const auto ea = [&]() -> AlVal {
      if ((al_is_null(eb) ||
          (!(al_eq(al_head(eb), al_sym("orr-bm")) || al_eq(al_head(eb), al_sym("orr-bm0"))))) &&
        al_has(vm, a)) {
        return al_get(vm, a);
      } else {
        return nullptr;
      }
    }();
    const auto use_b = (al_is_pair(eb) &&
      (al_eq(al_head(eb), al_sym("orr-bm")) || al_eq(al_head(eb), al_sym("orr-bm0"))) &&
      (!(a == b)));
    const auto use_a = ((!al_truthy(use_b)) &&
      al_is_pair(ea) &&
      (al_eq(al_head(ea), al_sym("orr-bm")) || al_eq(al_head(ea), al_sym("orr-bm0"))) &&
      (!(a == b)));
    if (al_truthy(use_b)) {
      const auto bm0 = al_eq(al_head(eb), al_sym("orr-bm0"));
      return al_list(
        [&]() -> AlVal {
          const auto xar_case_k = op;
          if (al_equal(xar_case_k, al_sym("and-r"))) {
            if (al_truthy(bm0)) {
              return al_sym("and-bm0");
            } else {
              return al_sym("and-bm");
            }
          } else if (al_equal(xar_case_k, al_sym("orr-r"))) {
            if (al_truthy(bm0)) {
              return al_sym("orr-bm0");
            } else {
              return al_sym("orr-bm");
            }
          } else {
            if (al_truthy(bm0)) {
              return al_sym("eor-bm0");
            } else {
              return al_sym("eor-bm");
            }
          }
        }(),
        d,
        a,
        al_nth(int64_t{1}, eb),
        al_nth(int64_t{2}, eb)
      );
    } else if (al_truthy(use_a)) {
      const auto bm0 = al_eq(al_head(ea), al_sym("orr-bm0"));
      return al_list(
        [&]() -> AlVal {
          const auto xar_case_k = op;
          if (al_equal(xar_case_k, al_sym("and-r"))) {
            if (al_truthy(bm0)) {
              return al_sym("and-bm0");
            } else {
              return al_sym("and-bm");
            }
          } else if (al_equal(xar_case_k, al_sym("orr-r"))) {
            if (al_truthy(bm0)) {
              return al_sym("orr-bm0");
            } else {
              return al_sym("orr-bm");
            }
          } else {
            if (al_truthy(bm0)) {
              return al_sym("eor-bm0");
            } else {
              return al_sym("eor-bm");
            }
          }
        }(),
        d,
        b,
        al_nth(int64_t{1}, ea),
        al_nth(int64_t{2}, ea)
      );
    } else {
      return nullptr;
    }
  } else if (al_eq(op, al_sym("tst-r")) &&
    (al_nth(int64_t{1}, ins) < int64_t{31}) &&
    (al_nth(int64_t{2}, ins) < int64_t{31})) {
    const auto a = al_nth(int64_t{1}, ins);
    const auto b = al_nth(int64_t{2}, ins);
    const auto eb = al_if(al_has(vm, b), [&]() { return al_get(vm, b); }, [&]() { return nullptr; });
    const auto ea = [&]() -> AlVal {
      if ((al_is_null(eb) ||
          (!(al_eq(al_head(eb), al_sym("orr-bm")) || al_eq(al_head(eb), al_sym("orr-bm0"))))) &&
        al_has(vm, a)) {
        return al_get(vm, a);
      } else {
        return nullptr;
      }
    }();
    if (al_is_pair(eb) &&
      (al_eq(al_head(eb), al_sym("orr-bm")) || al_eq(al_head(eb), al_sym("orr-bm0"))) &&
      (!(a == b))) {
      return al_list(
        (al_eq(al_head(eb), al_sym("orr-bm0")) ? al_sym("tst-bm0") : al_sym("tst-bm")),
        a,
        al_nth(int64_t{1}, eb),
        al_nth(int64_t{2}, eb)
      );
    } else if (al_is_pair(ea) &&
      (al_eq(al_head(ea), al_sym("orr-bm")) || al_eq(al_head(ea), al_sym("orr-bm0"))) &&
      (!(a == b))) {
      return al_list(
        (al_eq(al_head(ea), al_sym("orr-bm0")) ? al_sym("tst-bm0") : al_sym("tst-bm")),
        b,
        al_nth(int64_t{1}, ea),
        al_nth(int64_t{2}, ea)
      );
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Intersect two available-expression maps (`'top` is the lattice identity element).
// local
[[nodiscard]] AlVal xa_be_a64_acse_meet_keys(auto ks, auto m1, auto m2, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    const auto v = al_get(m1, k);
    return xa_be_a64_acse_meet_keys(
      al_tail(ks),
      m1,
      m2,
      al_if((al_has(m2, k) && al_equal(al_get(m2, k), v)), [&]() { return al_put(acc, k, v); }, [&]() { return acc; })
    );
  }
}

/// Lattice meet `m1 ^ m2` for forward available-expression dataflow.
// local
[[nodiscard]] AlVal xa_be_a64_acse_meet(auto m1, auto m2) {
  if (al_eq(m1, al_sym("top"))) {
    return m2;
  } else if (al_eq(m2, al_sym("top"))) {
    return m1;
  } else if ((al_len(m1) == int64_t{0}) || (al_len(m2) == int64_t{0})) {
    return AlMap{};
  } else {
    return xa_be_a64_acse_meet_keys(al_map_keys(m1), m1, m2, AlMap{});
  }
}

/// True when two available-expression maps have identical key/value bindings.
// local
[[nodiscard]] AlVal xa_be_a64_acse_eq_keys(auto ks, auto m1, auto m2) {
  if (al_is_null(ks)) {
    return true;
  } else if (al_has(m2, al_head(ks)) && al_equal(al_get(m1, al_head(ks)), al_get(m2, al_head(ks)))) {
    return xa_be_a64_acse_eq_keys(al_tail(ks), m1, m2);
  } else {
    return nullptr;
  }
}

/// Compare two available-expression states (`'top` or map) for fixpoint convergence.
// local
[[nodiscard]] AlVal xa_be_a64_acse_state_eq_p(auto a, auto b) {
  if (al_eq(a, b)) {
    return true;
  } else if (al_eq(a, al_sym("top")) || al_eq(b, al_sym("top"))) {
    return nullptr;
  } else if (!(al_len(a) == al_len(b))) {
    return nullptr;
  } else {
    return xa_be_a64_acse_eq_keys(al_map_keys(a), a, b);
  }
}

/// Split AArch64 IR list `xs` into basic blocks `(vec-of (list insns-list succ-lbls ft-p))` + `lbl -> bid` map, or nil if `br`.
// local
[[nodiscard]] AlVal xa_be_a64_acse_split(auto xs, int64_t bid, auto cur_rev, auto lbl_m, auto blks_rev) {
  if (al_is_null(xs)) {
    const auto all = al_if(al_is_pair(cur_rev), [&]() { return al_cons(al_list(al_reverse(cur_rev), nullptr, nullptr), blks_rev); }, [&]() { return blks_rev; });
    return al_cons(xa_air_list_to_vec(al_reverse(all)), lbl_m);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto r1 = al_tail(xs);
    if (al_eq(op, al_sym("br"))) {
      return nullptr;
    } else if (al_eq(op, al_sym("lbl"))) {
      if (al_is_null(cur_rev)) {
        return xa_be_a64_acse_split(
          r1,
          bid,
          al_list(ins),
          al_put(lbl_m, al_head(al_tail(ins)), bid),
          blks_rev
        );
      } else {
        const auto nb = al_fx_add(bid, int64_t{1});
        return xa_be_a64_acse_split(
          r1,
          nb,
          al_list(ins),
          al_put(lbl_m, al_head(al_tail(ins)), nb),
          al_cons(al_list(al_reverse(cur_rev), nullptr, true), blks_rev)
        );
      }
    } else if (al_eq(op, al_sym("b")) || al_eq(op, al_sym("b-far"))) {
      return xa_be_a64_acse_split(
        r1,
        al_fx_add(bid, int64_t{1}),
        nullptr,
        lbl_m,
        al_cons(al_list(al_reverse(al_cons(ins, cur_rev)), al_list(al_head(al_tail(ins))), nullptr), blks_rev)
      );
    } else if (al_eq(op, al_sym("ret")) || al_eq(op, al_sym("brk"))) {
      return xa_be_a64_acse_split(
        r1,
        al_fx_add(bid, int64_t{1}),
        nullptr,
        lbl_m,
        al_cons(al_list(al_reverse(al_cons(ins, cur_rev)), nullptr, nullptr), blks_rev)
      );
    } else if (al_truthy([&]() -> AlVal {
      const auto tgt = xa_be_a64_lh_jmp_tgt(ins);
      return (!al_is_null(tgt));
    }())) {
      return xa_be_a64_acse_split(
        r1,
        al_fx_add(bid, int64_t{1}),
        nullptr,
        lbl_m,
        al_cons(al_list(al_reverse(al_cons(ins, cur_rev)), al_list(xa_be_a64_lh_jmp_tgt(ins)), true), blks_rev)
      );
    } else {
      return xa_be_a64_acse_split(r1, bid, al_cons(ins, cur_rev), lbl_m, blks_rev);
    }
  }
}

/// Transfer one basic block's instruction list `insns` through available-expression map `vm`, returning `out-vm`.
// local
[[nodiscard]] AlVal xa_be_a64_acse_xfer(auto insns, auto vm) {
  if (al_is_null(insns)) {
    return vm;
  } else {
    const auto ins = al_head(insns);
    const auto op = al_head(ins);
    const auto r1 = al_tail(insns);
    if (al_eq(op, al_sym("bl")) || al_eq(op, al_sym("blr")) || al_eq(op, al_sym("svc"))) {
      return xa_be_a64_acse_xfer(r1, AlMap{});
    } else if (al_truthy([&]() -> AlVal {
      const auto e = xa_be_a64_vcse_expr(ins);
      return (!al_is_null(e));
    }())) {
      const auto e = xa_be_a64_vcse_expr(ins);
      const auto d = al_nth(int64_t{1}, ins);
      if (al_has(vm, d) && al_equal(al_get(vm, d), e)) {
        return xa_be_a64_acse_xfer(r1, vm);
      } else {
        return xa_be_a64_acse_xfer(
          r1,
          al_put(xa_be_a64_vcse_kill(al_map_keys(vm), al_shl(int64_t{1}, d), vm), d, e)
        );
      }
    } else {
      const auto ud = xa_be_a64_peep_live_ud(ins, int64_t{0}, int64_t{0}, nullptr);
      const auto dm0 = al_shr(ud, int64_t{29});
      const auto dm = al_if((al_eq(op, al_sym("movk")) && (al_nth(int64_t{1}, ins) < int64_t{29})), [&]() { return (dm0 | al_shl(int64_t{1}, al_nth(int64_t{1}, ins))); }, [&]() { return dm0; });
      const auto vm1 = [&]() -> AlVal {
        if (ud == int64_t{536870911}) {
          return AlMap{};
        } else if (dm == int64_t{0}) {
          return vm;
        } else {
          return xa_be_a64_vcse_kill(al_map_keys(vm), dm, vm);
        }
      }();
      return xa_be_a64_acse_xfer(r1, vm1);
    }
  }
}

/// Propagate `out-vm` across a basic-block boundary into `tbid`, stripping `x16`/`x17` (AArch64 veneer/A-CSP discipline).
// local
[[nodiscard]] AlVal xa_be_a64_acse_prop_edge(int64_t tbid, int64_t nb, auto out_vm, auto in_m, auto chg) {
  if ((tbid < int64_t{0}) || (tbid >= nb)) {
    return al_cons(chg, in_m);
  } else {
    const auto safe_vm = al_if((al_len(out_vm) == int64_t{0}), [&]() { return out_vm; }, [&]() { return xa_be_a64_vcse_kill(al_map_keys(out_vm), int64_t{196608}, out_vm); });
    const auto old = al_if(al_has(in_m, tbid), [&]() { return al_get(in_m, tbid); }, [&]() { return al_sym("top"); });
    const auto nw = xa_be_a64_acse_meet(old, safe_vm);
    if (al_truthy(xa_be_a64_acse_state_eq_p(old, nw))) {
      return al_cons(chg, in_m);
    } else {
      return al_cons(true, al_put(in_m, tbid, nw));
    }
  }
}

/// One forward sweep of Kildall available-expression dataflow over `bvec[0..nb)`.
// local
[[nodiscard]] AlVal xa_be_a64_acse_sweep(auto bvec, int64_t i, int64_t nb, auto lbl_m, auto in_m, auto chg) {
  if (i >= nb) {
    return al_cons(chg, in_m);
  } else {
    const auto st = al_if(al_has(in_m, i), [&]() { return al_get(in_m, i); }, [&]() { return al_sym("top"); });
    if (al_eq(st, al_sym("top"))) {
      return xa_be_a64_acse_sweep(bvec, al_fx_add(i, int64_t{1}), nb, lbl_m, in_m, chg);
    } else {
      const auto blk = al_vec_ref(bvec, i);
      const auto out_vm = xa_be_a64_acse_xfer(al_nth(int64_t{0}, blk), st);
      const auto succs = al_nth(int64_t{1}, blk);
      const auto ft_p = al_nth(int64_t{2}, blk);
      const auto r1 = [&]() -> AlVal {
        if (al_is_pair(succs) && al_has(lbl_m, al_head(succs))) {
          return xa_be_a64_acse_prop_edge(
            al_narrow<int64_t>(al_get(lbl_m, al_head(succs))),
            nb,
            out_vm,
            in_m,
            chg
          );
        } else {
          return al_cons(chg, in_m);
        }
      }();
      const auto r2 = al_if(al_truthy(ft_p), [&]() { return xa_be_a64_acse_prop_edge(al_fx_add(i, int64_t{1}), nb, out_vm, al_tail(r1), al_head(r1)); }, [&]() { return r1; });
      return xa_be_a64_acse_sweep(
        bvec,
        al_fx_add(i, int64_t{1}),
        nb,
        lbl_m,
        al_tail(r2),
        al_head(r2)
      );
    }
  }
}

/// Iterate available-expression dataflow to exact fixpoint (`<= rem` sweeps), returning `in-m` or nil if unconverged.
// local
[[nodiscard]] AlVal xa_be_a64_acse_solve(auto bvec, int64_t nb, auto lbl_m, auto in_m, int64_t rem) {
  if (rem <= int64_t{0}) {
    return nullptr;
  } else {
    const auto r = xa_be_a64_acse_sweep(bvec, int64_t{0}, nb, lbl_m, in_m, nullptr);
    if (!al_truthy(al_head(r))) {
      return al_tail(r);
    } else {
      return xa_be_a64_acse_solve(bvec, nb, lbl_m, al_tail(r), al_fx_sub(rem, int64_t{1}));
    }
  }
}

/// Rewrite one basic block using converged entry available-expression map `vm`, appending reversed output onto `acc`.
// local
[[nodiscard]] AlVal xa_be_a64_acse_rw_blk(auto insns, auto vm, auto acc) {
  if (al_is_null(insns)) {
    return acc;
  } else {
    const auto ins = al_head(insns);
    const auto op = al_head(ins);
    const auto r1 = al_tail(insns);
    if (al_eq(op, al_sym("bl")) || al_eq(op, al_sym("blr")) || al_eq(op, al_sym("svc"))) {
      return xa_be_a64_acse_rw_blk(r1, AlMap{}, al_cons(ins, acc));
    } else if (al_truthy([&]() -> AlVal {
      const auto e = xa_be_a64_vcse_expr(ins);
      return (!al_is_null(e));
    }())) {
      const auto e = xa_be_a64_vcse_expr(ins);
      const auto d = al_nth(int64_t{1}, ins);
      if (al_has(vm, d) && al_equal(al_get(vm, d), e)) {
        return xa_be_a64_acse_rw_blk(r1, vm, acc);
      } else {
        return xa_be_a64_acse_rw_blk(
          r1,
          al_put(xa_be_a64_vcse_kill(al_map_keys(vm), al_shl(int64_t{1}, d), vm), d, e),
          al_cons(ins, acc)
        );
      }
    } else if (al_truthy([&]() -> AlVal {
      const auto bf = xa_be_a64_vcse_bm_fold(ins, vm);
      return (!al_is_null(bf));
    }())) {
      const auto bf = xa_be_a64_vcse_bm_fold(ins, vm);
      const auto dm = al_shr(xa_be_a64_peep_live_ud(bf, int64_t{0}, int64_t{0}, nullptr), int64_t{29});
      const auto vm1 = al_if((dm == int64_t{0}), [&]() { return vm; }, [&]() { return xa_be_a64_vcse_kill(al_map_keys(vm), dm, vm); });
      return xa_be_a64_acse_rw_blk(r1, vm1, al_cons(bf, acc));
    } else {
      const auto ud = xa_be_a64_peep_live_ud(ins, int64_t{0}, int64_t{0}, nullptr);
      const auto dm0 = al_shr(ud, int64_t{29});
      const auto dm = al_if((al_eq(op, al_sym("movk")) && (al_nth(int64_t{1}, ins) < int64_t{29})), [&]() { return (dm0 | al_shl(int64_t{1}, al_nth(int64_t{1}, ins))); }, [&]() { return dm0; });
      const auto vm1 = [&]() -> AlVal {
        if (ud == int64_t{536870911}) {
          return AlMap{};
        } else if (dm == int64_t{0}) {
          return vm;
        } else {
          return xa_be_a64_vcse_kill(al_map_keys(vm), dm, vm);
        }
      }();
      return xa_be_a64_acse_rw_blk(r1, vm1, al_cons(ins, acc));
    }
  }
}

/// Emit rewritten IR across all blocks `bvec[0..nb)` using converged `in-m`.
// local
[[nodiscard]] AlVal xa_be_a64_acse_rw_all(auto bvec, int64_t i, int64_t nb, auto in_m, auto acc) {
  if (i >= nb) {
    return al_reverse(acc);
  } else {
    const auto blk = al_vec_ref(bvec, i);
    const auto st = al_if(al_has(in_m, i), [&]() { return al_get(in_m, i); }, [&]() { return al_sym("top"); });
    const auto vm = al_if(al_eq(st, al_sym("top")), [&]() { return AlMap{}; }, [&]() { return st; });
    return xa_be_a64_acse_rw_all(
      bvec,
      al_fx_add(i, int64_t{1}),
      nb,
      in_m,
      xa_be_a64_acse_rw_blk(al_nth(int64_t{0}, blk), vm, acc)
    );
  }
}

/// Seed `in-m` with empty `(map)` for every local label whose address is taken via `adr-lbl`/`adr-lbl-add` (e.g. catch handlers).
// local
[[nodiscard]] AlVal xa_be_a64_acse_seed_adr(auto xs, auto lbl_m, auto in_m) {
  if (al_is_null(xs)) {
    return in_m;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto in1 = [&]() -> AlVal {
      if ((al_eq(op, al_sym("adr-lbl")) || al_eq(op, al_sym("adr-lbl-add"))) &&
        al_has(lbl_m, al_nth(int64_t{2}, ins))) {
        return al_put(in_m, al_get(lbl_m, al_nth(int64_t{2}, ins)), AlMap{});
      } else {
        return in_m;
      }
    }();
    return xa_be_a64_acse_seed_adr(al_tail(xs), lbl_m, in1);
  }
}

/// CFG-wide Kildall available-expression CSE (`add-i`/`sub-i`/`movz`/`orr-bm`/`sbfm`/`ubfm`) + bitmask immediate folding.
/// Eliminates redundant `add x16, base, #disp` across negative-index cold diamonds and loops, failing closed if unconverged.
[[nodiscard]] AlVal xa_be_a64_pp_val_cse(auto xs) {
  const auto sp = xa_be_a64_acse_split(xs, int64_t{0}, nullptr, AlMap{}, nullptr);
  if (al_is_null(sp)) {
    return xs;
  } else {
    const auto bvec = al_head(sp);
    const auto lbl_m = al_tail(sp);
    const auto nb = al_len(bvec);
    if ((nb == int64_t{0}) || (nb > int64_t{800})) {
      return xs;
    } else {
      const auto in0 = xa_be_a64_acse_seed_adr(xs, lbl_m, al_put(AlMap{}, int64_t{0}, AlMap{}));
      const auto in_m = xa_be_a64_acse_solve(bvec, nb, lbl_m, in0, int64_t{8});
      if (al_is_null(in_m)) {
        return xs;
      } else {
        return xa_be_a64_acse_rw_all(bvec, int64_t{0}, nb, in_m, nullptr);
      }
    }
  }
}

/// Collect referenced branch/address-target labels into a map, or return `nil` if indirect `br` exists.
// local
[[nodiscard]] AlVal xa_be_a64_pp_ref_lbls(auto xs, auto m) {
  if (al_is_null(xs)) {
    return m;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (al_eq(op, al_sym("br"))) {
      return nullptr;
    } else {
      const auto tgt = [&]() -> AlVal {
        const auto xar_case_k = op;
        if (al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("b-far"))) {
          return al_head(al_tail(ins));
        } else if (al_equal(xar_case_k, al_sym("adr-lbl")) || al_equal(xar_case_k, al_sym("adr-lbl-add")) || al_equal(xar_case_k, al_sym("adr-ldr-x"))) {
          return al_nth(int64_t{2}, ins);
        } else if (al_equal(xar_case_k, al_sym("adr-str-x"))) {
          return al_nth(int64_t{3}, ins);
        } else {
          return xa_be_a64_lh_jmp_tgt(ins);
        }
      }();
      return xa_be_a64_pp_ref_lbls(
        al_tail(xs),
        al_if(al_is_null(tgt), [&]() { return m; }, [&]() { return al_put(m, tgt, true); })
      );
    }
  }
}

/// Remove all `[x29, off] -> reg` entries whose mapped reg is in bitmask `def-m`.
// local
[[nodiscard]] AlVal xa_be_a64_fp_kill_mask(auto ks, auto def_m, auto m) {
  if (al_is_null(ks)) {
    return m;
  } else if (al_truthy([&]() -> AlVal {
    const auto r = al_get(m, al_head(ks));
    return (al_is_int(r) && (!((def_m & al_shl(int64_t{1}, r)) == int64_t{0})));
  }())) {
    return xa_be_a64_fp_kill_mask(al_tail(ks), def_m, al_del(m, al_head(ks)));
  } else {
    return xa_be_a64_fp_kill_mask(al_tail(ks), def_m, m);
  }
}

/// Intra-block `[x29, off]` spill/root slot reload forwarding across conditional branches and unreferenced labels (`safe-min <= off < -8`).
// local
[[nodiscard]] AlVal xa_be_a64_pp_fwd_fp_loop(auto xs, auto refl, auto safe_min, auto fm, auto acc, auto chg) {
  if (al_is_null(xs)) {
    if (al_truthy(chg)) {
      return al_reverse(acc);
    } else {
      return nullptr;
    }
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto r1 = al_tail(xs);
    if (al_eq(op, al_sym("lbl")) &&
      (!al_is_null(refl)) &&
      (!(al_has(refl, al_head(al_tail(ins)))))) {
      return xa_be_a64_pp_fwd_fp_loop(r1, refl, safe_min, fm, al_cons(ins, acc), chg);
    } else if (al_eq(op, al_sym("lbl")) ||
      al_eq(op, al_sym("bl")) ||
      al_eq(op, al_sym("blr")) ||
      al_eq(op, al_sym("svc")) ||
      al_eq(op, al_sym("b")) ||
      al_eq(op, al_sym("b-far")) ||
      al_eq(op, al_sym("ret")) ||
      al_eq(op, al_sym("br")) ||
      al_eq(op, al_sym("brk"))) {
      return xa_be_a64_pp_fwd_fp_loop(r1, refl, safe_min, AlMap{}, al_cons(ins, acc), chg);
    } else if ((al_eq(op, al_sym("ldur-x")) || al_eq(op, al_sym("ldr-x"))) &&
      (al_nth(int64_t{2}, ins) == int64_t{29}) &&
      (al_nth(int64_t{3}, ins) >= safe_min) &&
      (al_nth(int64_t{3}, ins) < int64_t{-8}) &&
      (al_nth(int64_t{1}, ins) < int64_t{29})) {
      const auto rd = al_nth(int64_t{1}, ins);
      const auto off = al_nth(int64_t{3}, ins);
      const auto hit = al_if(al_has(fm, off), [&]() { return al_get(fm, off); }, [&]() { return int64_t{-1}; });
      if (hit == rd) {
        return xa_be_a64_pp_fwd_fp_loop(r1, refl, safe_min, fm, acc, true);
      } else if (hit >= int64_t{0}) {
        const auto fm1 = xa_be_a64_fp_kill_mask(al_map_keys(fm), al_shl(int64_t{1}, rd), fm);
        return xa_be_a64_pp_fwd_fp_loop(
          r1,
          refl,
          safe_min,
          al_put(fm1, off, hit),
          al_cons(al_list(al_sym("mov-rr"), rd, hit), acc),
          true
        );
      } else {
        const auto fm1 = xa_be_a64_fp_kill_mask(al_map_keys(fm), al_shl(int64_t{1}, rd), fm);
        return xa_be_a64_pp_fwd_fp_loop(
          r1,
          refl,
          safe_min,
          al_if(((rd == int64_t{16}) || (rd == int64_t{17})), [&]() { return fm1; }, [&]() { return al_put(fm1, off, rd); }),
          al_cons(ins, acc),
          chg
        );
      }
    } else if ((al_eq(op, al_sym("stur-x")) || al_eq(op, al_sym("str-x"))) &&
      (al_nth(int64_t{2}, ins) == int64_t{29})) {
      const auto rv = al_nth(int64_t{1}, ins);
      const auto off = al_nth(int64_t{3}, ins);
      const auto fm1 = al_if((!((off & int64_t{7}) == int64_t{0})), [&]() { return AlMap{}; }, [&]() { return al_del(fm, off); });
      const auto fm2 = [&]() -> AlVal {
        if (((off & int64_t{7}) == int64_t{0}) &&
          (off >= safe_min) &&
          (off < int64_t{-8}) &&
          (rv < int64_t{29}) &&
          (!(rv == int64_t{16})) &&
          (!(rv == int64_t{17}))) {
          return al_put(fm1, off, rv);
        } else {
          return fm1;
        }
      }();
      return xa_be_a64_pp_fwd_fp_loop(r1, refl, safe_min, fm2, al_cons(ins, acc), chg);
    } else if (al_eq(op, al_sym("stp-off")) && (al_nth(int64_t{3}, ins) == int64_t{29})) {
      const auto rt1 = al_nth(int64_t{1}, ins);
      const auto rt2 = al_nth(int64_t{2}, ins);
      const auto o1 = al_fx_mul(al_nth(int64_t{4}, ins), int64_t{8});
      const auto o2 = al_fx_add(o1, int64_t{8});
      const auto fm1 = al_del(al_del(fm, o1), o2);
      const auto fm2 = [&]() -> AlVal {
        if ((o1 >= safe_min) &&
          (o1 < int64_t{-8}) &&
          (rt1 < int64_t{29}) &&
          (!(rt1 == int64_t{16})) &&
          (!(rt1 == int64_t{17}))) {
          return al_put(fm1, o1, rt1);
        } else {
          return fm1;
        }
      }();
      const auto fm3 = [&]() -> AlVal {
        if ((o2 >= safe_min) &&
          (o2 < int64_t{-8}) &&
          (rt2 < int64_t{29}) &&
          (!(rt2 == int64_t{16})) &&
          (!(rt2 == int64_t{17}))) {
          return al_put(fm2, o2, rt2);
        } else {
          return fm2;
        }
      }();
      return xa_be_a64_pp_fwd_fp_loop(r1, refl, safe_min, fm3, al_cons(ins, acc), chg);
    } else if (al_eq(op, al_sym("ldp-off")) && (al_nth(int64_t{3}, ins) == int64_t{29})) {
      const auto rt1 = al_nth(int64_t{1}, ins);
      const auto rt2 = al_nth(int64_t{2}, ins);
      const auto o1 = al_fx_mul(al_nth(int64_t{4}, ins), int64_t{8});
      const auto o2 = al_fx_add(o1, int64_t{8});
      const auto dm = (al_if((rt1 < int64_t{29}), [&]() { return al_shl(int64_t{1}, rt1); }, [&]() { return int64_t{0}; }) | al_if((rt2 < int64_t{29}), [&]() { return al_shl(int64_t{1}, rt2); }, [&]() { return int64_t{0}; }));
      const auto fm1 = al_if(((rt1 == int64_t{29}) || (rt2 == int64_t{29})), [&]() { return AlMap{}; }, [&]() { return xa_be_a64_fp_kill_mask(al_map_keys(fm), dm, fm); });
      const auto fm2 = [&]() -> AlVal {
        if ((o1 >= safe_min) &&
          (o1 < int64_t{-8}) &&
          (rt1 < int64_t{29}) &&
          (!(rt1 == int64_t{16})) &&
          (!(rt1 == int64_t{17}))) {
          return al_put(fm1, o1, rt1);
        } else {
          return fm1;
        }
      }();
      const auto fm3 = [&]() -> AlVal {
        if ((o2 >= safe_min) &&
          (o2 < int64_t{-8}) &&
          (rt2 < int64_t{29}) &&
          (!(rt2 == int64_t{16})) &&
          (!(rt2 == int64_t{17}))) {
          return al_put(fm2, o2, rt2);
        } else {
          return fm2;
        }
      }();
      return xa_be_a64_pp_fwd_fp_loop(r1, refl, safe_min, fm3, al_cons(ins, acc), chg);
    } else if ((al_truthy([&]() -> AlVal {
          const auto xar_case_k = op;
          if (al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("stur-w")) || al_equal(xar_case_k, al_sym("str-w")) || al_equal(xar_case_k, al_sym("stur-h")) || al_equal(xar_case_k, al_sym("str-h")) || al_equal(xar_case_k, al_sym("stur-b")) || al_equal(xar_case_k, al_sym("str-b")) || al_equal(xar_case_k, al_sym("stur-d")) || al_equal(xar_case_k, al_sym("str-d")) || al_equal(xar_case_k, al_sym("stur-s")) || al_equal(xar_case_k, al_sym("str-s")) || al_equal(xar_case_k, al_sym("stur-q")) || al_equal(xar_case_k, al_sym("str-q")) || al_equal(xar_case_k, al_sym("str-rx")) || al_equal(xar_case_k, al_sym("str-rw")) || al_equal(xar_case_k, al_sym("str-rh")) || al_equal(xar_case_k, al_sym("str-rb")) || al_equal(xar_case_k, al_sym("str-rd")) || al_equal(xar_case_k, al_sym("str-rs")) || al_equal(xar_case_k, al_sym("str-rq")) || al_equal(xar_case_k, al_sym("stlr-x")) || al_equal(xar_case_k, al_sym("stlr-w")) || al_equal(xar_case_k, al_sym("stlr-h")) || al_equal(xar_case_k, al_sym("stlr-b"))) {
            return true;
          } else {
            return nullptr;
          }
        }()) &&
        ((al_nth(int64_t{2}, ins) == int64_t{29}) || (al_nth(int64_t{2}, ins) == int64_t{31}))) ||
      (al_truthy([&]() -> AlVal {
          const auto xar_case_k = op;
          if (al_equal(xar_case_k, al_sym("stp-off")) || al_equal(xar_case_k, al_sym("stp-d-off")) || al_equal(xar_case_k, al_sym("stp-q-off")) || al_equal(xar_case_k, al_sym("stp-pre")) || al_equal(xar_case_k, al_sym("ldp-post"))) {
            return true;
          } else {
            return nullptr;
          }
        }()) &&
        ((al_nth(int64_t{3}, ins) == int64_t{29}) || (al_nth(int64_t{3}, ins) == int64_t{31}))) ||
      al_truthy([&]() -> AlVal {
        const auto xar_case_k = op;
        if (al_equal(xar_case_k, al_sym("stlxr-x")) || al_equal(xar_case_k, al_sym("stlxr-w")) || al_equal(xar_case_k, al_sym("stlxr-h")) || al_equal(xar_case_k, al_sym("stlxr-b")) || al_equal(xar_case_k, al_sym("casal-x")) || al_equal(xar_case_k, al_sym("casal-w")) || al_equal(xar_case_k, al_sym("casal-h")) || al_equal(xar_case_k, al_sym("casal-b")) || al_equal(xar_case_k, al_sym("ldaddal-x")) || al_equal(xar_case_k, al_sym("ldaddal-w")) || al_equal(xar_case_k, al_sym("ldaddal-h")) || al_equal(xar_case_k, al_sym("ldaddal-b")) || al_equal(xar_case_k, al_sym("swpal-x")) || al_equal(xar_case_k, al_sym("swpal-w")) || al_equal(xar_case_k, al_sym("swpal-h")) || al_equal(xar_case_k, al_sym("swpal-b")) || al_equal(xar_case_k, al_sym("ldsetal-x")) || al_equal(xar_case_k, al_sym("ldsetal-w")) || al_equal(xar_case_k, al_sym("ldclral-x")) || al_equal(xar_case_k, al_sym("ldclral-w")) || al_equal(xar_case_k, al_sym("adr-str-x"))) {
          return true;
        } else {
          return nullptr;
        }
      }())) {
      return xa_be_a64_pp_fwd_fp_loop(r1, refl, safe_min, AlMap{}, al_cons(ins, acc), chg);
    } else {
      const auto ud = xa_be_a64_peep_live_ud(ins, int64_t{0}, int64_t{0}, nullptr);
      const auto dm0 = al_shr(ud, int64_t{29});
      const auto dm = al_if((al_eq(op, al_sym("movk")) && (al_nth(int64_t{1}, ins) < int64_t{29})), [&]() { return (dm0 | al_shl(int64_t{1}, al_nth(int64_t{1}, ins))); }, [&]() { return dm0; });
      const auto fm1 = [&]() -> AlVal {
        if (ud == int64_t{536870911}) {
          return AlMap{};
        } else if ((al_eq(op, al_sym("movk")) || al_truthy(xa_be_a64_peep_single_gpr_def_p(op))) &&
          al_equal(al_nth(int64_t{1}, ins), int64_t{29})) {
          return AlMap{};
        } else if (dm == int64_t{0}) {
          return fm;
        } else {
          return xa_be_a64_fp_kill_mask(al_map_keys(fm), dm, fm);
        }
      }();
      return xa_be_a64_pp_fwd_fp_loop(r1, refl, safe_min, fm1, al_cons(ins, acc), chg);
    }
  }
}

/// Run intra-block `[x29, off]` frame reload forwarding when `safe-min < -8` (returns `xs` eq-identical if unchanged).
[[nodiscard]] AlVal xa_be_a64_pp_fwd_fp_reloads(auto xs, auto safe_min) {
  if (safe_min >= int64_t{-8}) {
    return xs;
  } else {
    const auto r = xa_be_a64_pp_fwd_fp_loop(
      xs,
      xa_be_a64_pp_ref_lbls(xs, AlMap{}),
      safe_min,
      AlMap{},
      nullptr,
      nullptr
    );
    if (al_is_null(r)) {
      return xs;
    } else {
      return r;
    }
  }
}

/// True when `op` is an AArch64 register-offset load or store `(op rt rn rm sbit)`.
[[nodiscard]] AlVal xa_be_a64_lh_regoff_op_p(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("ldr-rx")) || al_equal(xar_case_k, al_sym("ldr-rw")) || al_equal(xar_case_k, al_sym("ldrsw-rx")) || al_equal(xar_case_k, al_sym("ldr-rh")) || al_equal(xar_case_k, al_sym("ldrsh-rx")) || al_equal(xar_case_k, al_sym("ldr-rb")) || al_equal(xar_case_k, al_sym("ldrsb-rx")) || al_equal(xar_case_k, al_sym("ldr-rd")) || al_equal(xar_case_k, al_sym("ldr-rs")) || al_equal(xar_case_k, al_sym("ldr-rq")) || al_equal(xar_case_k, al_sym("str-rx")) || al_equal(xar_case_k, al_sym("str-rw")) || al_equal(xar_case_k, al_sym("str-rh")) || al_equal(xar_case_k, al_sym("str-rb")) || al_equal(xar_case_k, al_sym("str-rd")) || al_equal(xar_case_k, al_sym("str-rs")) || al_equal(xar_case_k, al_sym("str-rq"))) {
    return true;
  } else {
    return nullptr;
  }
}

/// True when `op` is a register-offset store (reads `rt` as well as `rn` and `rm`).
[[nodiscard]] AlVal xa_be_a64_lh_regoff_st_p(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("str-rx")) || al_equal(xar_case_k, al_sym("str-rw")) || al_equal(xar_case_k, al_sym("str-rh")) || al_equal(xar_case_k, al_sym("str-rb")) || al_equal(xar_case_k, al_sym("str-rd")) || al_equal(xar_case_k, al_sym("str-rs")) || al_equal(xar_case_k, al_sym("str-rq"))) {
    return true;
  } else {
    return nullptr;
  }
}

/// Local jump target of any direct branch (`b`/`b-far` and every conditional or `-far` form), or nil.
/// Unlike `xa-be-a64-peep-br-tgt`, unconditional jumps count, so a cold path re-entering a loop is seen.
[[nodiscard]] AlVal xa_be_a64_lh_jmp_tgt(auto ins) {
  const auto xar_case_k = al_head(ins);
  if (al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("b-far"))) {
    return al_head(al_tail(ins));
  } else if (al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("bcond-far")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("cbz-far")) || al_equal(xar_case_k, al_sym("cbnz-far"))) {
    return al_nth(int64_t{2}, ins);
  } else if (al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbnz")) || al_equal(xar_case_k, al_sym("tbz-far")) || al_equal(xar_case_k, al_sym("tbnz-far"))) {
    return al_nth(int64_t{3}, ins);
  } else {
    return nullptr;
  }
}

/// Index labels (`lbl -> idx`) and jump target counts (`lbl -> count`) across IR vector `v`.
// local
[[nodiscard]] AlVal xa_be_a64_lh_index(auto v, int64_t i, int64_t n, auto lpos, auto jcnt) {
  if (i >= n) {
    return al_cons(lpos, jcnt);
  } else {
    const auto ins = al_vec_ref(v, i);
    const auto op = al_head(ins);
    if (al_eq(op, al_sym("lbl"))) {
      return xa_be_a64_lh_index(
        v,
        al_fx_add(i, int64_t{1}),
        n,
        al_put(lpos, al_head(al_tail(ins)), i),
        jcnt
      );
    } else {
      const auto tgt = xa_be_a64_lh_jmp_tgt(ins);
      if (!al_is_null(tgt)) {
        return xa_be_a64_lh_index(
          v,
          al_fx_add(i, int64_t{1}),
          n,
          lpos,
          al_put(jcnt, tgt, al_fx_add(al_if(al_has(jcnt, tgt), [&]() { return al_get(jcnt, tgt); }, [&]() { return int64_t{0}; }), int64_t{1}))
        );
      } else {
        return xa_be_a64_lh_index(v, al_fx_add(i, int64_t{1}), n, lpos, jcnt);
      }
    }
  }
}

/// Find the last backedge index `j > h` targeting `lbl`, or -1.
// local
[[nodiscard]] AlVal xa_be_a64_lh_last_be(auto v, int64_t i, int64_t n, auto lbl, int64_t best) {
  if (i >= n) {
    return best;
  } else {
    const auto tgt = xa_be_a64_lh_jmp_tgt(al_vec_ref(v, i));
    return xa_be_a64_lh_last_be(
      v,
      al_fx_add(i, int64_t{1}),
      n,
      lbl,
      (al_equal(tgt, lbl) ? i : best)
    );
  }
}

/// Return live-in GPR bitmask at label `lbl` using `lbl-m` and `lin-m` (dense `i64-vec` or map), failing closed to all-live.
[[nodiscard]] AlVal xa_be_a64_lh_live_at(auto lbl, auto lbl_m, auto lin_m) {
  if (!(al_has(lbl_m, lbl))) {
    return int64_t{536870911};
  } else {
    const auto bid = al_get(lbl_m, lbl);
    if (!al_is_map(lin_m)) {
      if ((bid >= int64_t{0}) && (bid < al_len(lin_m))) {
        return al_vec_ref(lin_m, bid);
      } else {
        return int64_t{536870911};
      }
    } else if (al_has(lin_m, bid)) {
      return al_get(lin_m, bid);
    } else {
      return int64_t{536870911};
    }
  }
}

/// Public entry to `xa-be-a64-lh-index` for cold-diamond segment base hoisting.
[[nodiscard]] AlVal xa_be_a64_lh_index_pub(auto v, auto i, auto n, auto lpos, auto jcnt) {
  return xa_be_a64_lh_index(v, al_narrow<int64_t>(i), al_narrow<int64_t>(n), lpos, jcnt);
}

/// Scan natural loop slice `v[h..be]`: verify call-free, single-entry (or pure cold diamonds), collect `(def-m touch-m exit-live cands)`.
// local
[[nodiscard]] AlVal xa_be_a64_lh_scan_loop(auto v, int64_t i, int64_t h, int64_t be, int64_t n, auto lpos, auto jcnt, auto jsrc, auto lbl_m, auto lin_m, auto call_use_m, auto single_ret_p, auto raw_mv_p, int64_t def_m, int64_t tch_m, int64_t ex_m, auto in_jcnt, auto llist, auto cands) {
  if (i > be) {
    if (!al_is_pair(cands)) {
      return nullptr;
    } else if (al_truthy(xa_be_a64_lh_single_entry_p(llist, jcnt, in_jcnt))) {
      return al_list(def_m, tch_m, ex_m, cands);
    } else {
      const auto cd = xa_be_a64_lh_check_entries(
        v,
        llist,
        n,
        h,
        be,
        jcnt,
        jsrc,
        lbl_m,
        lin_m,
        int64_t{0},
        int64_t{0},
        int64_t{0}
      );
      if (al_is_null(cd)) {
        return nullptr;
      } else {
        return al_list(
          (def_m | al_nth(int64_t{1}, cd)),
          (tch_m | (al_nth(int64_t{0}, cd) | al_nth(int64_t{1}, cd))),
          (ex_m | al_nth(int64_t{2}, cd)),
          cands
        );
      }
    }
  } else {
    const auto ins = al_vec_ref(v, i);
    const auto op = al_head(ins);
    if (al_truthy([&]() -> AlVal {
      const auto xar_case_k = op;
      if (al_equal(xar_case_k, al_sym("bl")) || al_equal(xar_case_k, al_sym("blr")) || al_equal(xar_case_k, al_sym("svc")) || al_equal(xar_case_k, al_sym("brk")) || al_equal(xar_case_k, al_sym("br")) || al_equal(xar_case_k, al_sym("ret")) || al_equal(xar_case_k, al_sym("adr-lbl")) || al_equal(xar_case_k, al_sym("adr-lbl-add")) || al_equal(xar_case_k, al_sym("adr-ldr-x")) || al_equal(xar_case_k, al_sym("adr-str-x")) || al_equal(xar_case_k, al_sym("b-far"))) {
        return true;
      } else {
        return nullptr;
      }
    }())) {
      return nullptr;
    } else {
      const auto ud = xa_be_a64_peep_live_ud(ins, int64_t{0}, int64_t{0}, nullptr);
      const auto u = (ud & int64_t{536870911});
      const auto d0 = al_shr(ud, int64_t{29});
      const auto d = al_if((al_eq(op, al_sym("movk")) && (al_nth(int64_t{1}, ins) < int64_t{29})), [&]() { return (d0 | al_shl(int64_t{1}, al_nth(int64_t{1}, ins))); }, [&]() { return d0; });
      if (ud == int64_t{536870911}) {
        return nullptr;
      } else {
        const auto dm1 = (def_m | d);
        const auto tm1 = (tch_m | (u | d));
        const auto ll1 = al_if(al_eq(op, al_sym("lbl")), [&]() { return al_cons(al_head(al_tail(ins)), llist); }, [&]() { return llist; });
        const auto tgt = xa_be_a64_lh_jmp_tgt(ins);
        const auto tpos = al_if(((!al_is_null(tgt)) && al_has(lpos, tgt)), [&]() { return al_get(lpos, tgt); }, [&]() { return int64_t{-1}; });
        const auto in_tgt = ((tpos >= h) && (tpos <= be));
        const auto ij1 = al_if(al_truthy(in_tgt), [&]() { return al_put(in_jcnt, tgt, al_fx_add(al_if(al_has(in_jcnt, tgt), [&]() { return al_get(in_jcnt, tgt); }, [&]() { return int64_t{0}; }), int64_t{1})); }, [&]() { return in_jcnt; });
        const auto ex1 = al_if(((!al_is_null(tgt)) && (!al_truthy(in_tgt))), [&]() { return (ex_m | xa_be_a64_lh_live_at(tgt, lbl_m, lin_m)); }, [&]() { return ex_m; });
        const auto c1 = [&]() -> AlVal {
          if ((al_eq(op, al_sym("add-i")) || al_eq(op, al_sym("sub-i"))) &&
            al_equal(al_nth(int64_t{1}, ins), int64_t{16}) &&
            (al_nth(int64_t{2}, ins) < int64_t{29}) &&
            (!(al_nth(int64_t{2}, ins) == int64_t{16})) &&
            (!(al_nth(int64_t{2}, ins) == int64_t{17})) &&
            (i < be) &&
            al_truthy([&]() -> AlVal {
              const auto nx = al_vec_ref(v, al_fx_add(i, int64_t{1}));
              return al_and(
                xa_be_a64_lh_regoff_op_p(al_head(nx)),
                [&]() -> AlVal {
                  return al_and(
                    al_equal(al_nth(int64_t{2}, nx), int64_t{16}),
                    [&]() -> AlVal {
                      return al_and(
                        (!(al_equal(al_nth(int64_t{3}, nx), int64_t{16}))),
                        [&]() -> AlVal {
                          return al_and(
                            ((!al_truthy(xa_be_a64_lh_regoff_st_p(al_head(nx)))) ||
                              (!(al_equal(al_nth(int64_t{1}, nx), int64_t{16})))),
                            [&]() -> AlVal {
                              return al_or(
                                al_and(
                                  [&]() -> AlVal {
                                    const auto xar_case_k = al_head(nx);
                                    if (al_equal(xar_case_k, al_sym("ldr-rx")) || al_equal(xar_case_k, al_sym("ldr-rw")) || al_equal(xar_case_k, al_sym("ldrsw-rx")) || al_equal(xar_case_k, al_sym("ldr-rh")) || al_equal(xar_case_k, al_sym("ldrsh-rx")) || al_equal(xar_case_k, al_sym("ldr-rb")) || al_equal(xar_case_k, al_sym("ldrsb-rx"))) {
                                      return true;
                                    } else {
                                      return nullptr;
                                    }
                                  }(),
                                  [&]() -> AlVal {
                                    return al_equal(al_nth(int64_t{1}, nx), int64_t{16});
                                  }
                                ),
                                [&]() -> AlVal {
                                  return [&]() -> AlVal {
                                    const auto p2 = al_fx_add(i, int64_t{2});
                                    const auto e2 = al_if((al_fx_add(p2, int64_t{130}) < n), [&]() { return al_fx_add(p2, int64_t{130}); }, [&]() { return n; });
                                    const auto t16 = xa_be_a64_lh_vec_tail(v, p2, e2, nullptr);
                                    return xa_be_a64_pp_dead_after_p(
                                      int64_t{16},
                                      t16,
                                      lbl_m,
                                      lin_m,
                                      call_use_m,
                                      single_ret_p,
                                      single_ret_p,
                                      raw_mv_p,
                                      int64_t{128}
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
            }())) {
            return al_cons(al_list(i, op, al_nth(int64_t{2}, ins), al_nth(int64_t{3}, ins)), cands);
          } else {
            return cands;
          }
        }();
        return xa_be_a64_lh_scan_loop(
          v,
          al_fx_add(i, int64_t{1}),
          h,
          be,
          n,
          lpos,
          jcnt,
          jsrc,
          lbl_m,
          lin_m,
          call_use_m,
          single_ret_p,
          raw_mv_p,
          dm1,
          tm1,
          ex1,
          ij1,
          ll1,
          c1
        );
      }
    }
  }
}

/// True when every label inside `[h..be]` receives 100% of its incoming jumps from inside `[h..be]` (single-entry loop).
// local
[[nodiscard]] AlVal xa_be_a64_lh_single_entry_p(auto llist, auto jcnt, auto in_jcnt) {
  if (al_is_null(llist)) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto l = al_head(llist);
    return (al_if(al_has(jcnt, l), [&]() { return al_get(jcnt, l); }, [&]() { return int64_t{0}; }) == al_if(al_has(in_jcnt, l), [&]() { return al_get(in_jcnt, l); }, [&]() { return int64_t{0}; }));
  }())) {
    return xa_be_a64_lh_single_entry_p(al_tail(llist), jcnt, in_jcnt);
  } else {
    return nullptr;
  }
}

/// Build `(key -> reg)` and preheader insns for loop-invariant `(op base disp)` pairs using dead caller-saved GPRs.
// local
[[nodiscard]] AlVal xa_be_a64_lh_assign(auto cands, auto def_m, auto h_lin, auto busy_m, auto tail, auto lbl_m, auto lin_m, auto call_use_m, auto single_ret_p, auto raw_mv_p, int64_t r, int64_t lim, auto km, auto pins) {
  if (al_is_null(cands) || (lim <= int64_t{0}) || (r >= int64_t{16})) {
    return al_cons(km, al_reverse(pins));
  } else {
    const auto c = al_head(cands);
    const auto op = al_nth(int64_t{1}, c);
    const auto base = al_nth(int64_t{2}, c);
    const auto disp = al_nth(int64_t{3}, c);
    const auto k = al_cat((al_eq(op, al_sym("add-i")) ? "+" : "-"), al_cat(al_str(base), al_cat(":", al_str(disp))));
    if ((!((def_m & al_shl(int64_t{1}, base)) == int64_t{0})) ||
      ((h_lin & al_shl(int64_t{1}, base)) == int64_t{0}) ||
      al_has(km, k)) {
      return xa_be_a64_lh_assign(
        al_tail(cands),
        def_m,
        h_lin,
        busy_m,
        tail,
        lbl_m,
        lin_m,
        call_use_m,
        single_ret_p,
        raw_mv_p,
        r,
        lim,
        km,
        pins
      );
    } else {
      const auto fr = xa_be_a64_lh_find_free(
        r,
        al_narrow<int64_t>(busy_m),
        tail,
        lbl_m,
        lin_m,
        call_use_m,
        single_ret_p,
        raw_mv_p
      );
      if (fr < int64_t{0}) {
        return al_cons(km, al_reverse(pins));
      } else {
        return xa_be_a64_lh_assign(
          al_tail(cands),
          def_m,
          h_lin,
          (busy_m | al_shl(int64_t{1}, fr)),
          tail,
          lbl_m,
          lin_m,
          call_use_m,
          single_ret_p,
          raw_mv_p,
          al_fx_add(fr, int64_t{1}),
          al_fx_sub(lim, int64_t{1}),
          al_put(km, k, fr),
          al_cons(al_list(op, fr, base, disp), pins)
        );
      }
    }
  }
}

/// Find next free caller-saved GPR `r in [r0..15]` not in `busy-m` and proven dead at loop fallthrough `tail`.
// local
[[nodiscard]] AlVal xa_be_a64_lh_find_free(int64_t r, int64_t busy_m, auto tail, auto lbl_m, auto lin_m, auto call_use_m, auto single_ret_p, auto raw_mv_p) {
  if (r >= int64_t{16}) {
    return int64_t{-1};
  } else if (((busy_m & al_shl(int64_t{1}, r)) == int64_t{0}) &&
    (al_is_null(tail) ||
      al_truthy(xa_be_a64_pp_dead_after_p(
        r,
        tail,
        lbl_m,
        lin_m,
        call_use_m,
        single_ret_p,
        single_ret_p,
        raw_mv_p,
        int64_t{32}
      )))) {
    return r;
  } else {
    return xa_be_a64_lh_find_free(
      al_fx_add(r, int64_t{1}),
      busy_m,
      tail,
      lbl_m,
      lin_m,
      call_use_m,
      single_ret_p,
      raw_mv_p
    );
  }
}

/// Rewrite loop slice `v[i..be]` replacing hoisted `(add-i/sub-i 16 base disp); (ldr/str-r* rt 16 rm sbit)` in `pos-m` with `xT`.
// local
[[nodiscard]] AlVal xa_be_a64_lh_rw_slice(auto v, int64_t i, int64_t be, auto km, auto pos_m, auto acc) {
  if (i > be) {
    return acc;
  } else {
    const auto ins = al_vec_ref(v, i);
    const auto op = al_head(ins);
    if (al_has(pos_m, i) && (i < be)) {
      const auto k = al_cat((al_eq(op, al_sym("add-i")) ? "+" : "-"), al_cat(al_str(al_nth(int64_t{2}, ins)), al_cat(":", al_str(al_nth(int64_t{3}, ins)))));
      const auto nx = al_vec_ref(v, al_fx_add(i, int64_t{1}));
      if (al_has(km, k)) {
        return xa_be_a64_lh_rw_slice(
          v,
          al_fx_add(i, int64_t{2}),
          be,
          km,
          pos_m,
          al_cons(al_list(
            al_head(nx),
            al_nth(int64_t{1}, nx),
            al_get(km, k),
            al_nth(int64_t{3}, nx),
            al_nth(int64_t{4}, nx)
          ), acc)
        );
      } else {
        return xa_be_a64_lh_rw_slice(v, al_fx_add(i, int64_t{1}), be, km, pos_m, al_cons(ins, acc));
      }
    } else {
      return xa_be_a64_lh_rw_slice(v, al_fx_add(i, int64_t{1}), be, km, pos_m, al_cons(ins, acc));
    }
  }
}

/// Record verified candidate instruction indices into a fast lookup map.
// local
[[nodiscard]] AlVal xa_be_a64_lh_pos_map(auto cands, auto m) {
  if (al_is_null(cands)) {
    return m;
  } else {
    return xa_be_a64_lh_pos_map(
      al_tail(cands),
      al_put(m, al_nth(int64_t{0}, al_head(cands)), true)
    );
  }
}

/// Build tail instruction list `v[i..e)` for exact fallthrough liveness checks (`e - i >= 34` when not at end of function).
[[nodiscard]] AlVal xa_be_a64_lh_vec_tail(auto v, int64_t i, int64_t e, auto acc) {
  if (i >= e) {
    return al_reverse(acc);
  } else {
    return xa_be_a64_lh_vec_tail(v, al_fx_add(i, int64_t{1}), e, al_cons(al_vec_ref(v, i), acc));
  }
}

/// Walk AArch64 IR vector `v`, hoisting loop-invariant `add/sub x16, base, #disp` out of call-free single-entry loops.
// local
[[nodiscard]] AlVal xa_be_a64_lh_walk(auto v, int64_t i, int64_t n, auto lpos, auto jcnt, auto jsrc, auto lbl_m, auto lin_m, auto call_use_m, auto single_ret_p, auto raw_mv_p, auto acc, auto chg) {
  if (i >= n) {
    if (al_truthy(chg)) {
      return al_reverse(acc);
    } else {
      return nullptr;
    }
  } else {
    const auto ins = al_vec_ref(v, i);
    const auto op = al_head(ins);
    if (al_eq(op, al_sym("lbl")) &&
      (i > int64_t{0}) &&
      al_has(jcnt, al_head(al_tail(ins))) &&
      (!(al_truthy([&]() -> AlVal {
        const auto xar_case_k = al_head(al_vec_ref(v, al_fx_sub(i, int64_t{1})));
        if (al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("b-far")) || al_equal(xar_case_k, al_sym("ret")) || al_equal(xar_case_k, al_sym("br")) || al_equal(xar_case_k, al_sym("brk"))) {
          return true;
        } else {
          return nullptr;
        }
      }())))) {
      const auto lbl = al_head(al_tail(ins));
      const auto be = xa_be_a64_lh_last_be(v, al_fx_add(i, int64_t{1}), n, lbl, int64_t{-1});
      const auto sc = [&]() -> AlVal {
        if (be > i) {
          return xa_be_a64_lh_scan_loop(
            v,
            i,
            i,
            be,
            n,
            lpos,
            jcnt,
            jsrc,
            lbl_m,
            lin_m,
            call_use_m,
            single_ret_p,
            raw_mv_p,
            int64_t{0},
            int64_t{0},
            int64_t{0},
            AlMap{},
            nullptr,
            nullptr
          );
        } else {
          return nullptr;
        }
      }();
      if (al_is_null(sc)) {
        return xa_be_a64_lh_walk(
          v,
          al_fx_add(i, int64_t{1}),
          n,
          lpos,
          jcnt,
          jsrc,
          lbl_m,
          lin_m,
          call_use_m,
          single_ret_p,
          raw_mv_p,
          al_cons(ins, acc),
          chg
        );
      } else {
        const auto def_m = al_nth(int64_t{0}, sc);
        const auto tch_m = al_nth(int64_t{1}, sc);
        const auto ex_m = al_nth(int64_t{2}, sc);
        const auto cands = al_nth(int64_t{3}, sc);
        const auto h_lin = xa_be_a64_lh_live_at(lbl, lbl_m, lin_m);
        const auto busy_m = (h_lin | (tch_m | ex_m));
        const auto ft_p = (!(al_eq(al_head(al_vec_ref(v, be)), al_sym("b"))));
        const auto tail = [&]() -> AlVal {
          if (al_truthy(ft_p) && (al_fx_add(be, int64_t{1}) < n)) {
            return xa_be_a64_lh_vec_tail(
              v,
              al_fx_add(be, int64_t{1}),
              al_if((al_fx_add(be, int64_t{36}) < n), [&]() { return al_fx_add(be, int64_t{36}); }, [&]() { return n; }),
              nullptr
            );
          } else {
            return nullptr;
          }
        }();
        const auto as = xa_be_a64_lh_assign(
          al_reverse(cands),
          def_m,
          h_lin,
          busy_m,
          tail,
          lbl_m,
          lin_m,
          call_use_m,
          single_ret_p,
          raw_mv_p,
          int64_t{0},
          int64_t{4},
          AlMap{},
          nullptr
        );
        const auto km = al_head(as);
        const auto pins = al_tail(as);
        if (al_is_null(pins)) {
          return xa_be_a64_lh_walk(
            v,
            al_fx_add(i, int64_t{1}),
            n,
            lpos,
            jcnt,
            jsrc,
            lbl_m,
            lin_m,
            call_use_m,
            single_ret_p,
            raw_mv_p,
            al_cons(ins, acc),
            chg
          );
        } else {
          const auto acc1 = xa_rev_prepend(pins, acc);
          const auto acc2 = xa_be_a64_lh_rw_slice(v, i, be, km, xa_be_a64_lh_pos_map(cands, AlMap{}), acc1);
          return xa_be_a64_lh_walk(
            v,
            al_fx_add(be, int64_t{1}),
            n,
            lpos,
            jcnt,
            jsrc,
            lbl_m,
            lin_m,
            call_use_m,
            single_ret_p,
            raw_mv_p,
            acc2,
            true
          );
        }
      }
    } else {
      return xa_be_a64_lh_walk(
        v,
        al_fx_add(i, int64_t{1}),
        n,
        lpos,
        jcnt,
        jsrc,
        lbl_m,
        lin_m,
        call_use_m,
        single_ret_p,
        raw_mv_p,
        al_cons(ins, acc),
        chg
      );
    }
  }
}

/// Hoist loop-invariant `(add-i/sub-i 16 base disp)` out of call-free single-entry AArch64 loops into dead caller-saved GPRs.
[[nodiscard]] AlVal xa_be_a64_pp_hoist_base_off(auto ir, auto lbl_m, auto lin_m, auto call_use_m, auto single_ret_p, auto raw_mv_p) {
  const auto v = xa_air_list_to_vec(ir);
  const auto n = al_len(v);
  if (n < int64_t{6}) {
    return ir;
  } else {
    const auto ix = xa_be_a64_lh_index(v, int64_t{0}, n, AlMap{}, AlMap{});
    const auto jsrc = xa_be_a64_cd_jsrc(v, int64_t{0}, n, AlMap{});
    const auto rw = xa_be_a64_lh_walk(
      v,
      int64_t{0},
      n,
      al_head(ix),
      al_tail(ix),
      jsrc,
      lbl_m,
      lin_m,
      call_use_m,
      single_ret_p,
      raw_mv_p,
      nullptr,
      nullptr
    );
    if (al_is_null(rw)) {
      return ir;
    } else {
      return rw;
    }
  }
}

/// True when `tgt` is a fatal non-returning exit trap (never returns or triggers GC recovery in caller).
[[nodiscard]] AlVal xa_be_a64_ab_trap_p(auto tgt) {
  return (al_is_str(tgt) &&
    (al_equal(tgt, "rt_prim_oob") ||
      al_equal(tgt, "rt_prim_oob_val") ||
      al_equal(tgt, "rt_div_zero") ||
      al_equal(tgt, "rt_fx_ovf") ||
      al_equal(tgt, "rt_err_i64raw_ovf") ||
      al_equal(tgt, "rt_err_type") ||
      al_equal(tgt, "rt_err_pair") ||
      al_equal(tgt, "rt_err_not_num") ||
      al_equal(tgt, "rt_err_i64_val") ||
      al_equal(tgt, "rt_err_arity") ||
      al_equal(tgt, "rt_sb_stack_err") ||
      al_equal(tgt, "rt_sb_cap_err") ||
      al_equal(tgt, "rt_sandbox_fuel_err") ||
      al_equal(tgt, "rt_gc_oom")));
}

/// Scan call-free function `v[0..n)` for `(add-i/sub-i 16 base disp); (ldr/str-r* ... 16 ...)` on incoming arg `base < 8`.
/// Returns `(list tch-m first-def-m last-use-m cnt-m pos-m cands)` or nil if any non-trap call/indirect-branch exists.
// local
[[nodiscard]] AlVal xa_be_a64_ab_scan(auto v, int64_t i, int64_t n, auto lbl_m, auto lin_m, auto call_use_m, auto single_ret_p, auto raw_mv_p, int64_t tch_m, auto fdef, auto luse, auto cnt_m, auto pos_m, auto cands) {
  if (i >= n) {
    if (al_is_pair(cands)) {
      return al_list(tch_m, fdef, luse, cnt_m, pos_m, cands);
    } else {
      return nullptr;
    }
  } else {
    const auto ins = al_vec_ref(v, i);
    const auto op = al_head(ins);
    if (al_eq(op, al_sym("blr")) ||
      al_eq(op, al_sym("svc")) ||
      al_eq(op, al_sym("br")) ||
      (al_eq(op, al_sym("bl")) && (!al_truthy(xa_be_a64_ab_trap_p(al_head(al_tail(ins))))))) {
      return nullptr;
    } else {
      const auto ud = xa_be_a64_peep_live_ud(ins, int64_t{0}, int64_t{0}, nullptr);
      const auto u = (ud & int64_t{536870911});
      const auto d0 = al_shr(ud, int64_t{29});
      const auto d = al_if((al_eq(op, al_sym("movk")) && (al_nth(int64_t{1}, ins) < int64_t{29})), [&]() { return (d0 | al_shl(int64_t{1}, al_nth(int64_t{1}, ins))); }, [&]() { return d0; });
      if (ud == int64_t{536870911}) {
        return nullptr;
      } else {
        const auto tm1 = (tch_m | (u | d));
        const auto fd1 = xa_be_a64_ab_rec_fdef(int64_t{0}, d, i, fdef);
        const auto hit = al_and(
          (al_eq(op, al_sym("add-i")) || al_eq(op, al_sym("sub-i"))),
          [&]() -> AlVal {
            return al_and(
              al_equal(al_nth(int64_t{1}, ins), int64_t{16}),
              [&]() -> AlVal {
                return al_and(
                  (al_nth(int64_t{2}, ins) >= int64_t{0}),
                  [&]() -> AlVal {
                    return al_and(
                      (al_nth(int64_t{2}, ins) < int64_t{8}),
                      [&]() -> AlVal {
                        return al_and(
                          (al_fx_add(i, int64_t{1}) < n),
                          [&]() -> AlVal {
                            return al_and(
                              [&]() -> AlVal {
                                const auto nx = al_vec_ref(v, al_fx_add(i, int64_t{1}));
                                return al_and(
                                  xa_be_a64_lh_regoff_op_p(al_head(nx)),
                                  [&]() -> AlVal {
                                    return (al_equal(al_nth(int64_t{2}, nx), int64_t{16}) &&
                                      (!(al_equal(al_nth(int64_t{3}, nx), int64_t{16}))) &&
                                      ((!al_truthy(xa_be_a64_lh_regoff_st_p(al_head(nx)))) ||
                                        (!(al_equal(al_nth(int64_t{1}, nx), int64_t{16})))));
                                  }
                                );
                              }(),
                              [&]() -> AlVal {
                                return [&]() -> AlVal {
                                  const auto p2 = al_fx_add(i, int64_t{2});
                                  const auto e2 = al_if((al_fx_add(p2, int64_t{130}) < n), [&]() { return al_fx_add(p2, int64_t{130}); }, [&]() { return n; });
                                  const auto t16 = xa_be_a64_lh_vec_tail(v, p2, e2, nullptr);
                                  return xa_be_a64_pp_dead_after_p(
                                    int64_t{16},
                                    t16,
                                    lbl_m,
                                    lin_m,
                                    call_use_m,
                                    single_ret_p,
                                    single_ret_p,
                                    raw_mv_p,
                                    int64_t{128}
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
        const auto k = al_if(al_truthy(hit), [&]() { return al_cat((al_eq(op, al_sym("add-i")) ? "+" : "-"), al_cat(al_str(al_nth(int64_t{2}, ins)), al_cat(":", al_str(al_nth(int64_t{3}, ins))))); }, [&]() { return nullptr; });
        const auto lu1 = al_if(al_truthy(hit), [&]() { return al_put(luse, al_nth(int64_t{2}, ins), i); }, [&]() { return luse; });
        const auto cm1 = al_if(al_truthy(hit), [&]() { return al_put(cnt_m, k, al_fx_add(al_if(al_has(cnt_m, k), [&]() { return al_get(cnt_m, k); }, [&]() { return int64_t{0}; }), int64_t{1})); }, [&]() { return cnt_m; });
        const auto pm1 = al_if(al_truthy(hit), [&]() { return al_put(pos_m, i, k); }, [&]() { return pos_m; });
        const auto c1 = al_if((al_truthy(hit) && (al_get(cm1, k) == int64_t{2})), [&]() { return al_cons(al_list(k, op, al_nth(int64_t{2}, ins), al_nth(int64_t{3}, ins)), cands); }, [&]() { return cands; });
        return xa_be_a64_ab_scan(
          v,
          al_fx_add(i, int64_t{1}),
          n,
          lbl_m,
          lin_m,
          call_use_m,
          single_ret_p,
          raw_mv_p,
          tm1,
          fd1,
          lu1,
          cm1,
          pm1,
          c1
        );
      }
    }
  }
}

/// Record first write index `i` for every arg register `0..7` present in def-mask `d`.
// local
[[nodiscard]] AlVal xa_be_a64_ab_rec_fdef(int64_t r, int64_t d, int64_t i, auto fdef) {
  if (r >= int64_t{8}) {
    return fdef;
  } else if ((!((d & al_shl(int64_t{1}, r)) == int64_t{0})) && (!(al_has(fdef, r)))) {
    return xa_be_a64_ab_rec_fdef(al_fx_add(r, int64_t{1}), d, i, al_put(fdef, r, i));
  } else {
    return xa_be_a64_ab_rec_fdef(al_fx_add(r, int64_t{1}), d, i, fdef);
  }
}

/// True when no branch at index `>= cut` in `v[cut..n)` targets any label at index `< cut`.
// local
[[nodiscard]] AlVal xa_be_a64_ab_no_backedge_p(auto v, int64_t i, int64_t n, int64_t cut, auto lpos) {
  if (i >= n) {
    return true;
  } else {
    const auto tgt = xa_be_a64_lh_jmp_tgt(al_vec_ref(v, i));
    if ((!al_is_null(tgt)) && al_has(lpos, tgt) && (al_get(lpos, tgt) < cut)) {
      return nullptr;
    } else {
      return xa_be_a64_ab_no_backedge_p(v, al_fx_add(i, int64_t{1}), n, cut, lpos);
    }
  }
}

/// Insertion index right after entry label (and optional 3-insn stack-check prologue), only for frameless entries.
// local
[[nodiscard]] AlVal xa_be_a64_ab_ins_pos(auto v, int64_t n) {
  const auto p = [&]() -> AlVal {
    if ((n >= int64_t{5}) &&
      al_eq(al_head(al_at_c<0>(v)), al_sym("lbl")) &&
      al_eq(al_head(al_at_c<1>(v)), al_sym("ldr-x")) &&
      al_equal(al_nth(int64_t{1}, al_at_c<1>(v)), int64_t{16}) &&
      al_equal(al_nth(int64_t{2}, al_at_c<1>(v)), int64_t{28}) &&
      al_eq(al_head(al_at_c<2>(v)), al_sym("cmp-sp")) &&
      al_eq(al_head(al_at_c<3>(v)), al_sym("bcond"))) {
      return int64_t{4};
    } else if ((n >= int64_t{2}) && al_eq(al_head(al_at_c<0>(v)), al_sym("lbl"))) {
      return int64_t{1};
    } else {
      return int64_t{-1};
    }
  }();
  if ((p >= int64_t{0}) &&
    (!(al_eq(al_head(al_vec_ref(v, p)), al_sym("stp-pre")))) &&
    (!(al_eq(al_head(al_vec_ref(v, p)), al_sym("sub-i"))))) {
    return p;
  } else {
    return int64_t{-1};
  }
}

/// Assign free AAPCS64 temporary GPRs `x9..x15` to repeated unmodified arg-base pairs `(op base disp)`.
// local
[[nodiscard]] AlVal xa_be_a64_ab_assign(auto cands, int64_t tch_m, auto fdef, auto luse, auto v, int64_t n, auto lpos, int64_t r, auto km, auto pins) {
  if (al_is_null(cands) || (r >= int64_t{16})) {
    return al_cons(km, al_reverse(pins));
  } else if (!((tch_m & al_shl(int64_t{1}, r)) == int64_t{0})) {
    return xa_be_a64_ab_assign(
      cands,
      tch_m,
      fdef,
      luse,
      v,
      n,
      lpos,
      al_fx_add(r, int64_t{1}),
      km,
      pins
    );
  } else {
    const auto c = al_head(cands);
    const auto k = al_nth(int64_t{0}, c);
    const auto op = al_nth(int64_t{1}, c);
    const auto base = al_nth(int64_t{2}, c);
    const auto disp = al_nth(int64_t{3}, c);
    const auto fd = al_if(al_has(fdef, base), [&]() { return al_get(fdef, base); }, [&]() { return n; });
    const auto lu = al_if(al_has(luse, base), [&]() { return al_get(luse, base); }, [&]() { return int64_t{-1}; });
    const auto ok = al_and(
      (fd > lu),
      [&]() -> AlVal {
        return al_or((fd >= n), [&]() -> AlVal { return xa_be_a64_ab_no_backedge_p(v, fd, n, fd, lpos); });
      }
    );
    if (!al_truthy(ok)) {
      return xa_be_a64_ab_assign(al_tail(cands), tch_m, fdef, luse, v, n, lpos, r, km, pins);
    } else {
      return xa_be_a64_ab_assign(
        al_tail(cands),
        (tch_m | al_shl(int64_t{1}, r)),
        fdef,
        luse,
        v,
        n,
        lpos,
        al_fx_add(r, int64_t{1}),
        al_put(km, k, r),
        al_cons(al_list(op, r, base, disp), pins)
      );
    }
  }
}

/// Emit rewritten call-free function `v[0..n)` inserting hoisted `pins` at `ins-pos` and replacing `pos-m` uses.
// local
[[nodiscard]] AlVal xa_be_a64_ab_emit(auto v, int64_t i, int64_t n, int64_t ins_pos, auto pins, auto km, auto pos_m, auto acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    const auto a0 = al_if((i == ins_pos), [&]() { return xa_rev_prepend(pins, acc); }, [&]() { return acc; });
    if (al_has(pos_m, i) && al_has(km, al_get(pos_m, i)) && (al_fx_add(i, int64_t{1}) < n)) {
      const auto nx = al_vec_ref(v, al_fx_add(i, int64_t{1}));
      const auto rt = al_get(km, al_get(pos_m, i));
      return xa_be_a64_ab_emit(
        v,
        al_fx_add(i, int64_t{2}),
        n,
        ins_pos,
        pins,
        km,
        pos_m,
        al_cons(al_list(
          al_head(nx),
          al_nth(int64_t{1}, nx),
          rt,
          al_nth(int64_t{3}, nx),
          al_nth(int64_t{4}, nx)
        ), a0)
      );
    } else {
      return xa_be_a64_ab_emit(
        v,
        al_fx_add(i, int64_t{1}),
        n,
        ins_pos,
        pins,
        km,
        pos_m,
        al_cons(al_vec_ref(v, i), a0)
      );
    }
  }
}

/// Hoist repeated `add/sub x16, arg, #disp` in frameless call-free functions into unused caller-saved `x9..x15` (100% veneer-safe).
[[nodiscard]] AlVal xa_be_a64_pp_hoist_arg_base(auto ir, auto lbl_m, auto lin_m, auto call_use_m, auto single_ret_p, auto raw_mv_p) {
  const auto v = xa_air_list_to_vec(ir);
  const auto n = al_len(v);
  const auto ipos = xa_be_a64_ab_ins_pos(v, n);
  if ((n < int64_t{8}) || (ipos < int64_t{0})) {
    return ir;
  } else {
    const auto sc = xa_be_a64_ab_scan(
      v,
      int64_t{0},
      n,
      lbl_m,
      lin_m,
      call_use_m,
      single_ret_p,
      raw_mv_p,
      int64_t{0},
      AlMap{},
      AlMap{},
      AlMap{},
      AlMap{},
      nullptr
    );
    if (al_is_null(sc)) {
      return ir;
    } else {
      const auto ix = xa_be_a64_lh_index(v, int64_t{0}, n, AlMap{}, AlMap{});
      const auto as = xa_be_a64_ab_assign(
        al_reverse(al_nth(int64_t{5}, sc)),
        al_nth(int64_t{0}, sc),
        al_nth(int64_t{1}, sc),
        al_nth(int64_t{2}, sc),
        v,
        n,
        al_head(ix),
        int64_t{9},
        AlMap{},
        nullptr
      );
      const auto km = al_head(as);
      const auto pins = al_tail(as);
      if (al_is_null(pins)) {
        return ir;
      } else {
        return xa_be_a64_ab_emit(v, int64_t{0}, n, ipos, pins, km, al_nth(int64_t{4}, sc), nullptr);
      }
    }
  }
}

/// Unit selftest covering positive and hostile-negative IR cases for gap-1 pairing, CFG avail-CSE, FP reload forwarding,
/// the cset-gap fold (never drops a `cset` a `csel` still reads), `br` liveness (unknown jump-table successors), and
/// loop base hoisting (never across a cold call path that re-enters the loop through an unconditional `b`).
[[nodiscard]] AlVal xa_be_a64_opt_trackb_selftest() {
  const auto g1_ok = xa_be_a64_pair_gap1_store(
    sexp(
      sexp(al_sym("stur-x"), int64_t{16}, int64_t{0}, int64_t{8}),
      sexp(al_sym("movz"), int64_t{16}, int64_t{9}, int64_t{0}),
      sexp(al_sym("stur-x"), int64_t{16}, int64_t{0}, int64_t{16}),
      sexp(al_sym("ret"))
    ),
    true
  );
  const auto g1_live16 = xa_be_a64_pair_gap1_store(
    sexp(
      sexp(al_sym("stur-x"), int64_t{16}, int64_t{0}, int64_t{8}),
      sexp(al_sym("movz"), int64_t{16}, int64_t{9}, int64_t{0}),
      sexp(al_sym("stur-x"), int64_t{16}, int64_t{0}, int64_t{16}),
      sexp(al_sym("add-r"), int64_t{0}, int64_t{0}, int64_t{16}),
      sexp(al_sym("ret"))
    ),
    true
  );
  const auto g1_live17 = xa_be_a64_pair_gap1_store(
    sexp(
      sexp(al_sym("stur-x"), int64_t{16}, int64_t{0}, int64_t{8}),
      sexp(al_sym("movz"), int64_t{16}, int64_t{9}, int64_t{0}),
      sexp(al_sym("stur-x"), int64_t{16}, int64_t{0}, int64_t{16}),
      sexp(al_sym("add-r"), int64_t{0}, int64_t{0}, int64_t{17}),
      sexp(al_sym("ret"))
    ),
    nullptr
  );
  const auto g1_tls = xa_be_a64_pair_gap1_store(
    sexp(
      sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{216}),
      sexp(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{0}),
      sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{224}),
      sexp(al_sym("ret"))
    ),
    true
  );
  const auto g1_ldp = xa_be_a64_pair_gap1_store(
    sexp(
      sexp(al_sym("stur-x"), int64_t{24}, int64_t{29}, int64_t{-72}),
      sexp(al_sym("ldp-off"), int64_t{24}, int64_t{25}, int64_t{29}, int64_t{-14}),
      sexp(al_sym("stur-x"), int64_t{23}, int64_t{29}, int64_t{-80}),
      sexp(al_sym("ret"))
    ),
    true
  );
  const auto g1_ldp_haz = xa_be_a64_pair_gap1_store(
    sexp(
      sexp(al_sym("stur-x"), int64_t{24}, int64_t{29}, int64_t{-72}),
      sexp(al_sym("ldp-off"), int64_t{23}, int64_t{25}, int64_t{29}, int64_t{-14}),
      sexp(al_sym("stur-x"), int64_t{23}, int64_t{29}, int64_t{-80}),
      sexp(al_sym("ret"))
    ),
    true
  );
  const auto cse_diam = xa_be_a64_pp_val_cse(
    sexp(
      sexp(al_sym("lbl"), "f"),
      sexp(al_sym("add-i"), int64_t{8}, int64_t{0}, int64_t{11}),
      sexp(al_sym("ldrsw-rx"), int64_t{3}, int64_t{8}, int64_t{1}, int64_t{1}),
      sexp(al_sym("cmp-r"), int64_t{2}, int64_t{4}),
      sexp(al_sym("bcond"), "hs", ".Lc"),
      sexp(al_sym("lbl"), ".Lj"),
      sexp(al_sym("add-i"), int64_t{8}, int64_t{0}, int64_t{11}),
      sexp(al_sym("ldrsw-rx"), int64_t{5}, int64_t{8}, int64_t{2}, int64_t{1}),
      sexp(al_sym("mov-rr"), int64_t{0}, int64_t{5}),
      sexp(al_sym("ret")),
      sexp(al_sym("lbl"), ".Lc"),
      sexp(al_sym("add-r"), int64_t{2}, int64_t{2}, int64_t{4}),
      sexp(al_sym("cmp-r"), int64_t{2}, int64_t{4}),
      sexp(al_sym("bcond"), "lo", ".Lj"),
      sexp(al_sym("brk"), int64_t{0})
    )
  );
  const auto cse_x16_lbl = xa_be_a64_pp_val_cse(
    sexp(
      sexp(al_sym("lbl"), "f"),
      sexp(al_sym("add-i"), int64_t{16}, int64_t{0}, int64_t{11}),
      sexp(al_sym("ldrsw-rx"), int64_t{3}, int64_t{16}, int64_t{1}, int64_t{1}),
      sexp(al_sym("cmp-r"), int64_t{2}, int64_t{4}),
      sexp(al_sym("bcond"), "hs", ".Lc"),
      sexp(al_sym("lbl"), ".Lj"),
      sexp(al_sym("add-i"), int64_t{16}, int64_t{0}, int64_t{11}),
      sexp(al_sym("ldrsw-rx"), int64_t{5}, int64_t{16}, int64_t{2}, int64_t{1}),
      sexp(al_sym("mov-rr"), int64_t{0}, int64_t{5}),
      sexp(al_sym("ret")),
      sexp(al_sym("lbl"), ".Lc"),
      sexp(al_sym("add-r"), int64_t{2}, int64_t{2}, int64_t{4}),
      sexp(al_sym("cmp-r"), int64_t{2}, int64_t{4}),
      sexp(al_sym("bcond"), "lo", ".Lj"),
      sexp(al_sym("brk"), int64_t{0})
    )
  );
  const auto cse_loop = xa_be_a64_pp_val_cse(
    sexp(
      sexp(al_sym("lbl"), "f"),
      sexp(al_sym("sbfm"), int64_t{4}, int64_t{3}, int64_t{0}, int64_t{31}),
      sexp(al_sym("cmn-i"), int64_t{4}, int64_t{1}),
      sexp(al_sym("bcond"), "ne", ".Le"),
      sexp(al_sym("lbl"), ".Lh"),
      sexp(al_sym("sbfm"), int64_t{4}, int64_t{3}, int64_t{0}, int64_t{31}),
      sexp(al_sym("cmn-i"), int64_t{4}, int64_t{1}),
      sexp(al_sym("bcond"), "ne", ".Le"),
      sexp(al_sym("ldur-x"), int64_t{3}, int64_t{0}, int64_t{3}),
      sexp(al_sym("b"), ".Lh"),
      sexp(al_sym("lbl"), ".Le"),
      sexp(al_sym("mov-rr"), int64_t{0}, int64_t{4}),
      sexp(al_sym("ret"))
    )
  );
  const auto cse_bm = xa_be_a64_pp_val_cse(
    sexp(
      sexp(al_sym("lbl"), "f"),
      sexp(al_sym("orr-bm"), int64_t{4}, int64_t{31}, int64_t{61}, int64_t{31}),
      sexp(al_sym("and-r"), int64_t{5}, int64_t{2}, int64_t{4}),
      sexp(al_sym("and-r"), int64_t{6}, int64_t{3}, int64_t{4}),
      sexp(al_sym("add-r"), int64_t{0}, int64_t{5}, int64_t{6}),
      sexp(al_sym("ret"))
    )
  );
  const auto cse_br = xa_be_a64_pp_val_cse(
    sexp(
      sexp(al_sym("lbl"), "f"),
      sexp(al_sym("add-i"), int64_t{16}, int64_t{0}, int64_t{11}),
      sexp(al_sym("br"), int64_t{1}),
      sexp(al_sym("lbl"), ".Lj"),
      sexp(al_sym("add-i"), int64_t{16}, int64_t{0}, int64_t{11}),
      sexp(al_sym("ret"))
    )
  );
  const auto cse_adr = xa_be_a64_pp_val_cse(
    sexp(
      sexp(al_sym("lbl"), "f"),
      sexp(al_sym("adr-lbl"), int64_t{16}, int64_t{10}),
      sexp(al_sym("movz"), int64_t{19}, int64_t{42}, int64_t{0}),
      sexp(al_sym("bl"), "rt_b_error"),
      sexp(al_sym("movz"), int64_t{19}, int64_t{7}, int64_t{0}),
      sexp(al_sym("b"), int64_t{10}),
      sexp(al_sym("lbl"), int64_t{10}),
      sexp(al_sym("movz"), int64_t{19}, int64_t{7}, int64_t{0}),
      sexp(al_sym("mov-rr"), int64_t{0}, int64_t{19}),
      sexp(al_sym("ret"))
    )
  );
  const auto fp_ok = xa_be_a64_pp_fwd_fp_reloads(
    sexp(
      sexp(al_sym("lbl"), "f"),
      sexp(al_sym("stur-x"), int64_t{1}, int64_t{29}, int64_t{-24}),
      sexp(al_sym("cmp-i"), int64_t{2}, int64_t{0}),
      sexp(al_sym("bcond"), "eq", ".Le"),
      sexp(al_sym("ldur-x"), int64_t{1}, int64_t{29}, int64_t{-24}),
      sexp(al_sym("lbl"), ".Le"),
      sexp(al_sym("ret"))
    ),
    int64_t{-64}
  );
  const auto fp_alloca = xa_be_a64_pp_fwd_fp_reloads(
    sexp(
      sexp(al_sym("lbl"), "f"),
      sexp(al_sym("stur-x"), int64_t{1}, int64_t{29}, int64_t{-80}),
      sexp(al_sym("str-x"), int64_t{2}, int64_t{0}, int64_t{0}),
      sexp(al_sym("ldur-x"), int64_t{1}, int64_t{29}, int64_t{-80}),
      sexp(al_sym("ret"))
    ),
    int64_t{-64}
  );
  const auto fp_call = xa_be_a64_pp_fwd_fp_reloads(
    sexp(
      sexp(al_sym("lbl"), "f"),
      sexp(al_sym("stur-x"), int64_t{1}, int64_t{29}, int64_t{-24}),
      sexp(al_sym("bl"), "rt_gc_run"),
      sexp(al_sym("ldur-x"), int64_t{1}, int64_t{29}, int64_t{-24}),
      sexp(al_sym("ret"))
    ),
    int64_t{-64}
  );
  const auto fp_movk = xa_be_a64_pp_fwd_fp_reloads(
    sexp(
      sexp(al_sym("lbl"), "f"),
      sexp(al_sym("stur-x"), int64_t{1}, int64_t{29}, int64_t{-24}),
      sexp(al_sym("movk"), int64_t{1}, int64_t{4660}, int64_t{16}),
      sexp(al_sym("ldur-x"), int64_t{1}, int64_t{29}, int64_t{-24}),
      sexp(al_sym("ret"))
    ),
    int64_t{-64}
  );
  const auto fp_strrx = xa_be_a64_pp_fwd_fp_reloads(
    sexp(
      sexp(al_sym("lbl"), "f"),
      sexp(al_sym("stur-x"), int64_t{1}, int64_t{29}, int64_t{-24}),
      sexp(al_sym("str-rx"), int64_t{2}, int64_t{29}, int64_t{3}, int64_t{0}),
      sexp(al_sym("ldur-x"), int64_t{1}, int64_t{29}, int64_t{-24}),
      sexp(al_sym("ret"))
    ),
    int64_t{-64}
  );
  const auto cse_unk = xa_be_a64_pp_val_cse(
    sexp(
      sexp(al_sym("lbl"), "f"),
      sexp(al_sym("movz"), int64_t{4}, int64_t{7}, int64_t{0}),
      sexp(al_sym("unknown-a64-op"), int64_t{4}, int64_t{5}),
      sexp(al_sym("movz"), int64_t{4}, int64_t{7}, int64_t{0}),
      sexp(al_sym("ret"))
    )
  );
  const auto cg_ok = xa_be_a64_pp_try_cset_gap(
    sexp(al_sym("cset"), int64_t{2}, "lt"),
    sexp(
      sexp(al_sym("movz"), int64_t{3}, int64_t{5}, int64_t{0}),
      sexp(al_sym("cmp-i"), int64_t{2}, int64_t{0}),
      sexp(al_sym("csel"), int64_t{0}, int64_t{4}, int64_t{3}, "ne"),
      sexp(al_sym("ret"))
    ),
    AlMap{},
    AlMap{},
    AlMap{},
    nullptr,
    true,
    nullptr
  );
  const auto cg_reads_r = xa_be_a64_pp_try_cset_gap(
    sexp(al_sym("cset"), int64_t{2}, "lt"),
    sexp(
      sexp(al_sym("movz"), int64_t{3}, int64_t{5}, int64_t{0}),
      sexp(al_sym("cmp-i"), int64_t{2}, int64_t{0}),
      sexp(al_sym("csel"), int64_t{0}, int64_t{2}, int64_t{3}, "ne"),
      sexp(al_sym("ret"))
    ),
    AlMap{},
    AlMap{},
    AlMap{},
    nullptr,
    true,
    nullptr
  );
  const auto dead_br = xa_be_a64_pp_dead_after_p(
    int64_t{3},
    sexp(
      sexp(al_sym("br"), int64_t{16}),
      sexp(al_sym("lbl"), int64_t{1}),
      sexp(al_sym("movz"), int64_t{3}, int64_t{0}, int64_t{0}),
      sexp(al_sym("ret"))
    ),
    AlMap{},
    AlMap{},
    nullptr,
    true,
    true,
    nullptr,
    int64_t{16}
  );
  const auto hb_reent = xa_be_a64_lh_selftest_run(
    sexp(
      sexp(al_sym("lbl"), "f"),
      sexp(al_sym("ldur-x"), int64_t{5}, int64_t{0}, int64_t{3}),
      sexp(al_sym("cmp-r"), int64_t{1}, int64_t{2}),
      sexp(al_sym("bcond"), "ge", int64_t{92}),
      sexp(al_sym("lbl"), int64_t{91}),
      sexp(al_sym("cmp-r"), int64_t{1}, int64_t{5}),
      sexp(al_sym("bcond"), "cs", int64_t{96}),
      sexp(al_sym("add-i"), int64_t{16}, int64_t{0}, int64_t{11}),
      sexp(al_sym("ldr-rx"), int64_t{6}, int64_t{16}, int64_t{1}, int64_t{0}),
      sexp(al_sym("tst-bm"), int64_t{6}, int64_t{0}, int64_t{2}),
      sexp(al_sym("bcond"), "ne", int64_t{96}),
      sexp(al_sym("lbl"), int64_t{97}),
      sexp(al_sym("add-r"), int64_t{3}, int64_t{3}, int64_t{6}),
      sexp(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{8}),
      sexp(al_sym("cmp-r"), int64_t{1}, int64_t{2}),
      sexp(al_sym("bcond"), "lt", int64_t{91}),
      sexp(al_sym("b"), int64_t{92}),
      sexp(al_sym("lbl"), int64_t{92}),
      sexp(al_sym("mov-rr"), int64_t{0}, int64_t{3}),
      sexp(al_sym("ret")),
      sexp(al_sym("lbl"), int64_t{96}),
      sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
      sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
      sexp(al_sym("bl"), "rt_b_at"),
      sexp(al_sym("mov-rr"), int64_t{6}, int64_t{0}),
      sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
      sexp(al_sym("b"), int64_t{97})
    )
  );
  const auto hb_movk = xa_be_a64_lh_selftest_run(
    sexp(
      sexp(al_sym("lbl"), "f"),
      sexp(al_sym("cmp-r"), int64_t{2}, int64_t{3}),
      sexp(al_sym("bcond"), "ge", int64_t{92}),
      sexp(al_sym("lbl"), int64_t{91}),
      sexp(al_sym("add-i"), int64_t{16}, int64_t{1}, int64_t{11}),
      sexp(al_sym("ldr-rx"), int64_t{6}, int64_t{16}, int64_t{2}, int64_t{0}),
      sexp(al_sym("add-r"), int64_t{4}, int64_t{4}, int64_t{6}),
      sexp(al_sym("movk"), int64_t{1}, int64_t{4660}, int64_t{16}),
      sexp(al_sym("add-i"), int64_t{2}, int64_t{2}, int64_t{8}),
      sexp(al_sym("cmp-r"), int64_t{2}, int64_t{3}),
      sexp(al_sym("bcond"), "lt", int64_t{91}),
      sexp(al_sym("b"), int64_t{92}),
      sexp(al_sym("lbl"), int64_t{92}),
      sexp(al_sym("mov-rr"), int64_t{0}, int64_t{4}),
      sexp(al_sym("ret"))
    )
  );
  const auto hb_trap = xa_be_a64_lh_selftest_run(
    sexp(
      sexp(al_sym("lbl"), "f"),
      sexp(al_sym("ldur-x"), int64_t{5}, int64_t{0}, int64_t{3}),
      sexp(al_sym("cmp-r"), int64_t{1}, int64_t{2}),
      sexp(al_sym("bcond"), "ge", int64_t{92}),
      sexp(al_sym("lbl"), int64_t{91}),
      sexp(al_sym("cmp-r"), int64_t{1}, int64_t{5}),
      sexp(al_sym("bcond"), "cs", int64_t{96}),
      sexp(al_sym("add-i"), int64_t{16}, int64_t{0}, int64_t{11}),
      sexp(al_sym("ldr-rx"), int64_t{6}, int64_t{16}, int64_t{1}, int64_t{0}),
      sexp(al_sym("add-r"), int64_t{3}, int64_t{3}, int64_t{6}),
      sexp(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{8}),
      sexp(al_sym("cmp-r"), int64_t{1}, int64_t{2}),
      sexp(al_sym("bcond"), "lt", int64_t{91}),
      sexp(al_sym("b"), int64_t{92}),
      sexp(al_sym("lbl"), int64_t{92}),
      sexp(al_sym("mov-rr"), int64_t{0}, int64_t{3}),
      sexp(al_sym("ret")),
      sexp(al_sym("lbl"), int64_t{96}),
      sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
      sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
      sexp(al_sym("bl"), "rt_prim_oob"),
      sexp(al_sym("brk"), int64_t{0})
    )
  );
  return al_and(
    al_equal(al_tail(g1_ok), sexp(
      sexp(al_sym("movz"), int64_t{17}, int64_t{9}, int64_t{0}),
      sexp(al_sym("stp-off"), int64_t{16}, int64_t{17}, int64_t{0}, int64_t{1})
    )),
    [&]() -> AlVal {
      return al_and(
        al_is_null(g1_live16),
        [&]() -> AlVal {
          return al_and(
            al_is_null(g1_live17),
            [&]() -> AlVal {
              return al_and(
                al_is_null(g1_tls),
                [&]() -> AlVal {
                  return al_and(
                    al_equal(al_tail(g1_ldp), sexp(
                      sexp(al_sym("stp-off"), int64_t{23}, int64_t{24}, int64_t{29}, int64_t{-10}),
                      sexp(al_sym("ldp-off"), int64_t{24}, int64_t{25}, int64_t{29}, int64_t{-14})
                    )),
                    [&]() -> AlVal {
                      return al_and(
                        al_is_null(g1_ldp_haz),
                        [&]() -> AlVal {
                          return al_and(
                            (xa_list_len(cse_diam) == int64_t{14}),
                            [&]() -> AlVal {
                              return al_and(
                                (xa_list_len(cse_x16_lbl) == int64_t{15}),
                                [&]() -> AlVal {
                                  return al_and(
                                    (xa_list_len(cse_loop) == int64_t{13}),
                                    [&]() -> AlVal {
                                      return al_and(
                                        al_equal(cse_bm, sexp(
                                          sexp(al_sym("lbl"), "f"),
                                          sexp(al_sym("orr-bm"), int64_t{4}, int64_t{31}, int64_t{61}, int64_t{31}),
                                          sexp(al_sym("and-bm"), int64_t{5}, int64_t{2}, int64_t{61}, int64_t{31}),
                                          sexp(al_sym("and-bm"), int64_t{6}, int64_t{3}, int64_t{61}, int64_t{31}),
                                          sexp(al_sym("add-r"), int64_t{0}, int64_t{5}, int64_t{6}),
                                          sexp(al_sym("ret"))
                                        )),
                                        [&]() -> AlVal {
                                          return al_and(
                                            (xa_list_len(cse_br) == int64_t{6}),
                                            [&]() -> AlVal {
                                              return al_and(
                                                (xa_list_len(cse_adr) == int64_t{10}),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    al_equal(fp_ok, sexp(
                                                      sexp(al_sym("lbl"), "f"),
                                                      sexp(al_sym("stur-x"), int64_t{1}, int64_t{29}, int64_t{-24}),
                                                      sexp(al_sym("cmp-i"), int64_t{2}, int64_t{0}),
                                                      sexp(al_sym("bcond"), "eq", ".Le"),
                                                      sexp(al_sym("lbl"), ".Le"),
                                                      sexp(al_sym("ret"))
                                                    )),
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        (xa_list_len(fp_alloca) == int64_t{5}),
                                                        [&]() -> AlVal {
                                                          return al_and(
                                                            (xa_list_len(fp_call) == int64_t{5}),
                                                            [&]() -> AlVal {
                                                              return al_and(
                                                                (xa_list_len(fp_movk) == int64_t{5}),
                                                                [&]() -> AlVal {
                                                                  return al_and(
                                                                    (xa_list_len(fp_strrx) == int64_t{5}),
                                                                    [&]() -> AlVal {
                                                                      return al_and(
                                                                        (xa_list_len(cse_unk) == int64_t{5}),
                                                                        [&]() -> AlVal {
                                                                          return al_and(
                                                                            (!al_is_null(cg_ok)),
                                                                            [&]() -> AlVal {
                                                                              return al_and(
                                                                                al_is_null(cg_reads_r),
                                                                                [&]() -> AlVal {
                                                                                  return al_and(
                                                                                    al_is_null(dead_br),
                                                                                    [&]() -> AlVal {
                                                                                      return al_and(
                                                                                        al_is_null(hb_reent),
                                                                                        [&]() -> AlVal {
                                                                                          return al_and(
                                                                                            al_is_null(hb_movk),
                                                                                            [&]() -> AlVal {
                                                                                              return al_and((!al_is_null(hb_trap)), [&]() -> AlVal { return xa_be_a64_wave2_selftest(); });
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

/// Selftest helper: run `xa-be-a64-pp-hoist-base-off` on `ir` with fresh liveness, returning the rewrite or nil if unchanged.
// local
[[nodiscard]] AlVal xa_be_a64_lh_selftest_run(auto ir) {
  const auto sp = xa_be_a64_peep_split_blks_ex(
    ir,
    int64_t{0},
    nullptr,
    nullptr,
    nullptr,
    int64_t{0},
    int64_t{0},
    int64_t{477630463},
    int64_t{477626369},
    nullptr,
    nullptr,
    nullptr,
    AlMap{},
    nullptr
  );
  const auto lin = xa_be_a64_peep_live_solve(
    al_nth(int64_t{0}, sp),
    al_nth(int64_t{1}, sp),
    AlMap{},
    int64_t{477626369},
    nullptr,
    int64_t{8}
  );
  const auto rw = xa_be_a64_pp_hoist_base_off(ir, al_nth(int64_t{1}, sp), lin, nullptr, nullptr, nullptr);
  if (al_eq(rw, ir)) {
    return nullptr;
  } else {
    return rw;
  }
}

/// Fold paired `movz`/`movn` constants (`a`, `b` differing by `-a`, `~a`, or `a+1`) + `csel` into `csneg`/`csinv`/`csinc`, or nil.
// local
[[nodiscard]] AlVal xa_be_a64_peep_fold_csel_imm_op(auto ins, auto o0, auto csel) {
  const auto op0 = al_head(ins);
  const auto op1 = al_head(o0);
  const auto a = al_nth(int64_t{1}, ins);
  const auto v = al_nth(int64_t{2}, ins);
  const auto sh0 = al_nth(int64_t{3}, ins);
  const auto b = al_nth(int64_t{1}, o0);
  const auto v2 = al_nth(int64_t{2}, o0);
  const auto sh1 = al_nth(int64_t{3}, o0);
  const auto dst = al_nth(int64_t{1}, csel);
  const auto r1 = al_nth(int64_t{2}, csel);
  const auto r2 = al_nth(int64_t{3}, csel);
  const auto cc = al_nth(int64_t{4}, csel);
  if (!((a >= int64_t{0}) &&
    (a <= int64_t{25}) &&
    (b >= int64_t{0}) &&
    (b <= int64_t{25}) &&
    (!(a == b)) &&
    al_equal(sh0, int64_t{0}) &&
    al_equal(sh1, int64_t{0}) &&
    (xa_be_a64_cc_code(cc) < int64_t{14}))) {
    return nullptr;
  } else {
    const auto cop = [&]() -> AlVal {
      if (al_eq(op0, al_sym("movz")) &&
        al_eq(op1, al_sym("movn")) &&
        (v > int64_t{0}) &&
        (v2 == al_fx_sub(v, int64_t{1}))) {
        return al_sym("csneg");
      } else if (al_eq(op0, al_sym("movz")) && al_eq(op1, al_sym("movn")) && (v2 == v)) {
        return al_sym("csinv");
      } else if (al_eq(op0, al_sym("movz")) &&
        al_eq(op1, al_sym("movz")) &&
        (v2 == al_fx_add(v, int64_t{1}))) {
        return al_sym("csinc");
      } else if (al_eq(op0, al_sym("movn")) &&
        al_eq(op1, al_sym("movz")) &&
        (v2 == al_fx_add(v, int64_t{1}))) {
        return al_sym("csneg");
      } else if (al_eq(op0, al_sym("movn")) && al_eq(op1, al_sym("movz")) && (v2 == v)) {
        return al_sym("csinv");
      } else if (al_eq(op0, al_sym("movn")) &&
        al_eq(op1, al_sym("movn")) &&
        (v > int64_t{0}) &&
        (v2 == al_fx_sub(v, int64_t{1}))) {
        return al_sym("csinc");
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(cop)) {
      return nullptr;
    } else if (al_equal(r1, a) && al_equal(r2, b)) {
      return al_list(cop, dst, a, a, cc);
    } else if (al_equal(r1, b) && al_equal(r2, a)) {
      return al_list(cop, dst, a, a, xa_be_a64_invert_cc(cc));
    } else {
      return nullptr;
    }
  }
}

/// Fold 3/4-insn `neg-r`/`mvn-r`/`add-i 1` + pure `cmp` + `csel` and paired `movz`/`movn` + `[pure cmp]` + `csel` into `csneg`/`csinv`/`csinc`.
[[nodiscard]] AlVal xa_be_a64_peep_fold_csel_fuse3(auto ins, auto out, auto lout) {
  const auto op = al_head(ins);
  const auto o0 = al_head(out);
  const auto o1 = al_head(al_tail(out));
  const auto tail_out = al_tail(al_tail(out));
  const auto tail_lout = al_tail(al_tail(lout));
  const auto laft = al_head(al_tail(lout));
  if (al_eq(op, al_sym("neg-r")) || al_eq(op, al_sym("mvn-r")) || al_eq(op, al_sym("add-i"))) {
    const auto d = al_nth(int64_t{1}, ins);
    if ((d >= int64_t{0}) &&
      (d <= int64_t{25}) &&
      al_truthy(xa_be_a64_peep_pure_cmp_p(al_head(o0))) &&
      al_eq(al_head(o1), al_sym("csel")) &&
      ((xa_be_a64_peep_live_ud(o0, int64_t{0}, int64_t{0}, nullptr) & xa_be_a64_peep_gbit(d)) == int64_t{0}) &&
      (al_equal(al_nth(int64_t{1}, o1), d) || ((laft & xa_be_a64_peep_gbit(d)) == int64_t{0}))) {
      const auto fused = xa_be_a64_peep_fold_csel_op(ins, o1);
      if (al_is_null(fused)) {
        return nullptr;
      } else {
        return al_list(al_sym("cselcmp"), o0, fused, tail_out, tail_lout, laft);
      }
    } else {
      return nullptr;
    }
  } else if ((al_eq(op, al_sym("movz")) || al_eq(op, al_sym("movn"))) &&
    (al_eq(al_head(o0), al_sym("movz")) || al_eq(al_head(o0), al_sym("movn")))) {
    const auto b = al_nth(int64_t{1}, o0);
    if ((b >= int64_t{0}) &&
      (b <= int64_t{25}) &&
      al_eq(al_head(o1), al_sym("csel")) &&
      (al_equal(al_nth(int64_t{1}, o1), b) || ((laft & xa_be_a64_peep_gbit(b)) == int64_t{0}))) {
      const auto fused = xa_be_a64_peep_fold_csel_imm_op(ins, o0, o1);
      if (al_is_null(fused)) {
        return nullptr;
      } else {
        return al_list(al_sym("cselimm"), ins, fused, tail_out, tail_lout, laft);
      }
    } else if ((b >= int64_t{0}) &&
      (b <= int64_t{25}) &&
      al_truthy(xa_be_a64_peep_pure_cmp_p(al_head(o1))) &&
      al_is_pair(tail_out) &&
      al_eq(al_head(al_head(tail_out)), al_sym("csel")) &&
      ((xa_be_a64_peep_live_ud(o1, int64_t{0}, int64_t{0}, nullptr) & xa_be_a64_peep_gbit(b)) == int64_t{0}) &&
      al_truthy([&]() -> AlVal {
        const auto o2 = al_head(tail_out);
        const auto l_aft2 = al_head(tail_lout);
        return (al_equal(al_nth(int64_t{1}, o2), b) || ((l_aft2 & xa_be_a64_peep_gbit(b)) == int64_t{0}));
      }())) {
      const auto o2 = al_head(tail_out);
      const auto fused = xa_be_a64_peep_fold_csel_imm_op(ins, o0, o2);
      if (al_is_null(fused)) {
        return nullptr;
      } else {
        const auto l_aft2 = al_head(tail_lout);
        const auto ud2 = xa_be_a64_peep_live_ud(fused, int64_t{0}, int64_t{0}, nullptr);
        const auto l_bef2 = ((l_aft2 & (int64_t{536870911} ^ al_shr(ud2, int64_t{29}))) | (ud2 & int64_t{536870911}));
        return al_list(
          al_sym("cselimm4"),
          ins,
          o1,
          al_cons(fused, al_tail(tail_out)),
          tail_lout,
          l_bef2
        );
      }
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

