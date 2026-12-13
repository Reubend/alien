// [Alien pure view (cpp) | 253 fns, 0 structs | 0 effectful]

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

[[nodiscard]] AlVal xa_air_l_cwh_aff_bfs_add(auto ks, auto wl, auto q, auto callers, auto dm, AlMap seen, auto acc);
[[nodiscard]] AlVal xa_air_l_dual_shadow_p(auto d);
[[nodiscard]] AlVal xa_air_l_dual_op_name_p(auto b);
[[nodiscard]] AlVal xa_air_l_dual_shadow_scan(auto stk);
[[nodiscard]] AlVal xa_air_l_dual_binders_op_p(auto bs);
[[nodiscard]] AlVal xa_air_l_dual_patterns_op_p(auto cls);
[[nodiscard]] AlVal xa_air_l_dual_push_all(auto xs, auto stk);
[[nodiscard]] AlVal xa_air_l_dual_f64_p(auto gs);
[[nodiscard]] AlVal xa_air_l_dual_names_p(auto names, auto n);
[[nodiscard]] AlVal xa_air_l_dual_tail_callees(auto defs, auto fn_sigs, auto acc);
[[nodiscard]] AlVal xa_air_l_dual_tail_reach(auto ks, auto tm, auto seen);
[[nodiscard]] AlVal xa_air_l_dual_chosen(auto ks, auto fs, auto acc);
[[nodiscard]] AlVal xa_air_l_dual_sigs_opts(auto ks, auto fs, auto w13b_p);
[[nodiscard]] AlVal xa_air_l_dual_split(auto defs, auto rdefs, auto duals, auto cmod, auto acc);
[[nodiscard]] AlVal xa_air_l_dual_wrapper(auto d, auto cmod);
[[nodiscard]] AlVal xa_air_l_dual_syms(auto names, auto acc);
[[nodiscard]] AlVal xa_air_l_dual_shared_set(auto defs);
[[nodiscard]] AlVal xa_air_l_dual_relevant(auto defs, auto ks);
[[nodiscard]] AlVal xa_air_l_dual_body_map(auto defs, auto acc);
[[nodiscard]] AlVal xa_air_l_dual_reach(auto ks, auto dm, auto seen);
[[nodiscard]] AlVal xa_air_l_dual_names_in(auto stk, auto dm, auto seen, auto ks);
[[nodiscard]] AlVal xa_air_l_dual_keep_defs(auto defs, auto keep, auto acc);
[[nodiscard]] AlVal xa_air_l_dual_def_set(auto defs, auto acc);
[[nodiscard]] AlVal xa_air_l_dual_class_fix(auto defs, auto dn, auto lk, auto cls, auto fuel);
[[nodiscard]] AlVal xa_air_l_dual_all_map(auto ks, auto acc);
[[nodiscard]] AlVal xa_air_l_dual_class_round(auto defs, auto dn, auto lk, auto cls, auto changed);
[[nodiscard]] AlVal xa_air_l_dual_unleaked(auto c, auto leaky);
[[nodiscard]] AlVal xa_air_l_dual_any_ix_p(auto xs, auto ys);
[[nodiscard]] AlVal xa_air_l_dual_leak_map(auto defs, auto dn, auto acc);
[[nodiscard]] AlVal xa_air_l_dual_leaky(auto names, auto body, auto dn, auto i, auto acc);
[[nodiscard]] AlVal xa_air_l_dual_tailargs(auto stk, auto n, auto dn, auto acc);
[[nodiscard]] AlVal xa_air_l_dual_body_lasts(auto cls, auto stk);
[[nodiscard]] AlVal xa_air_l_dual_tail_items(auto d);
[[nodiscard]] AlVal xa_air_l_dual_param_guards(auto names, auto gs, auto i, auto acc);
[[nodiscard]] AlVal xa_air_l_dual_bind_names(auto xs, auto acc);
[[nodiscard]] AlVal xa_air_l_dual_bind_one(auto b, auto acc);
[[nodiscard]] AlVal xa_air_l_dual_class_p(auto stk, auto dn, auto cls, auto acc);
[[nodiscard]] AlVal xa_air_l_dual_add_ix(auto i, auto acc);
[[nodiscard]] AlVal xa_air_l_dual_has_ix_p(auto i, auto xs);
[[nodiscard]] AlVal xa_air_l_dual_arg_items(auto ix, auto args, auto bd, auto stk);
[[nodiscard]] AlVal xa_air_l_dual_fresh_op_p(auto bn);
[[nodiscard]] AlVal xa_air_l_dual_int_p(auto x, auto bd, auto dn);
[[nodiscard]] AlVal xa_air_l_dual_tails(auto e, auto bn, auto bd, auto dn);
[[nodiscard]] AlVal xa_air_l_dual_clause_tails(auto cls, auto bd, auto test_p, auto acc);
[[nodiscard]] AlVal xa_air_l_dual_last(auto forms, auto bd);
[[nodiscard]] AlVal xa_air_l_dual_items(auto xs, auto bd, auto acc);
[[nodiscard]] AlVal xa_air_l_dual_let_binds(auto bs, auto body, auto star, auto bd0, auto bd, auto dn);
[[nodiscard]] AlVal xa_air_l_dual_binder_name(auto b);
[[nodiscard]] AlVal xa_air_l_dual_clear_p(auto n, auto scope, auto body, auto dn);
[[nodiscard]] AlVal xa_air_l_dual_occ(auto stk, auto n, auto acc);
[[nodiscard]] AlVal xa_air_l_dual_safe(auto stk, auto n, auto dn, auto acc);
[[nodiscard]] AlVal xa_air_l_dual_occ_args(auto xs, auto n, auto acc);
[[nodiscard]] AlVal xa_air_l_dual_sym_is_p(auto x, auto n);
[[nodiscard]] AlVal xa_air_l_dual_tailc(auto stk, auto n, auto acc);
[[nodiscard]] AlVal xa_air_l_dual_clause_lasts(auto cls, auto stk);
[[nodiscard]] AlVal xa_air_l_dual_push_last(auto forms, auto stk);
[[nodiscard]] AlVal xa_air_l_dual_fp_cap(auto cmod);
[[nodiscard]] AlVal xa_air_l_dual_t1_cap(auto cmod);
[[nodiscard]] AlVal xa_air_l_rcc_push_last(auto body, auto stk);
[[nodiscard]] AlVal xa_air_l_dual_demote_t2_tails(auto defs, auto fs, auto t1_cap);
[[nodiscard]] AlVal xa_air_l_dual_demote_t2_loop(auto ks, auto tmap, auto t1_cap, auto fs);
[[nodiscard]] AlVal xa_air_l_dual_has_other_key_p(auto ks, auto self);
[[nodiscard]] AlVal xa_air_l_dual_count_f64(auto ptys, auto acc);
[[nodiscard]] AlVal xa_air_dual_str_mem_p(auto s, auto xs);
[[nodiscard]] AlVal xa_air_w13b_dsts_match_p(auto dsts, auto crets);
[[nodiscard]] AlVal xa_air_w13b_insts_only_unbox_p(auto insts, auto i, auto n, auto pname, auto seen);
[[nodiscard]] AlVal xa_air_w13b_ops_has_var_p(auto ops, auto vname);
[[nodiscard]] AlVal xa_air_w13b_ends_with_p(auto nm, auto sfx);
[[nodiscard]] AlVal xa_air_w13b_proven_i64_params(auto ps, auto acc);
[[nodiscard]] AlVal xa_air_w13b_proven_i64_blks(auto blks, auto b, auto nb, auto acc);
[[nodiscard]] AlVal xa_air_w13b_proven_i64_insts(auto insts, auto i, auto n, auto acc);
[[nodiscard]] AlVal xa_air_w13b_ret_blks_proven_p(auto blks, auto b, auto nb, auto rreps, auto pi64);
[[nodiscard]] AlVal xa_air_w13b_ret_ops_proven_p(auto ops, auto rreps, auto pi64);
[[nodiscard]] AlVal xa_air_w13b_rmv_pass(auto ks, auto rmv0, auto tedges, auto rmvm, auto chg);
[[nodiscard]] AlVal xa_air_w13b_rmv_check_edges(auto caller, auto callees, auto rmvm, auto chg);
[[nodiscard]] AlVal xa_air_w13b_collect_unbox_insts(auto insts, auto i, auto n, auto pset, auto sub);
[[nodiscard]] AlVal xa_air_w13b_verify_abi_mod(auto lmod);
[[nodiscard]] AlVal xa_air_w13b_verify_abi_fns(auto fns, auto fm);
[[nodiscard]] AlVal xa_air_w13b_verify_abi_blks(auto blks, auto b, auto nb, auto fm);
[[nodiscard]] AlVal xa_air_w13b_verify_abi_insts(auto insts, auto i, auto n, auto fm);
[[nodiscard]] AlVal xa_air_w13b_verify_abi_site(auto site, auto args, auto dsts, auto fm);
[[nodiscard]] AlVal xa_air_w13b_param_name_set(auto params, auto acc);
[[nodiscard]] AlVal xa_air_w13b_audit_sink_blks(auto blks, auto b, auto nb, auto pset);
[[nodiscard]] AlVal xa_air_w13b_audit_sink_insts(auto insts, auto i, auto n, auto pset);
[[nodiscard]] AlVal xa_air_licm_facts_dom_all_p(auto need, auto have, auto vn, int64_t pre, auto blocks, auto blkidx, auto preds_m, auto idom, auto valtbl);
[[nodiscard]] AlVal xa_air_vsum_ro_insts_p(std::vector<AlVal> is, int64_t i, int64_t n);
[[nodiscard]] AlVal xa_air_vsum_retarget_ops(auto ops, auto old_nm, auto new_nm, auto acc);
[[nodiscard]] AlVal xa_air_opt_licm_vsum_fn(auto fn);
[[nodiscard]] AlVal xa_air_vsum_try_hdrs(auto hdrs, auto fn, auto hm, auto preds_m, auto rn, auto rpo, auto idom, auto blocks, auto blkidx, auto valtbl);
[[nodiscard]] AlVal xa_air_r2u_has_ext_p(auto ps, auto lset);
[[nodiscard]] AlVal xa_air_r2u_edge_for(auto eds, int64_t bid);
[[nodiscard]] AlVal xa_air_r2u_find_iv_param(auto ps, int64_t i, auto iv_bits, auto hinsts);

/// Single-pass `let` binding splitter for `xa-air-l-cw-ev-form`: returns `(names . rhss)` or `'bad` on malformed binding.
[[nodiscard]] AlVal xa_air_l_cw_let_split(auto bs, auto nacc, auto racc) {
  if (al_is_null(bs)) {
    return al_cons(al_reverse(nacc), al_reverse(racc));
  } else if (!al_is_pair(bs)) {
    return al_sym("bad");
  } else {
    const auto p = xa_air_l_let_bind_name(al_head(bs));
    if (al_is_null(p)) {
      return al_sym("bad");
    } else {
      return xa_air_l_cw_let_split(
        al_tail(bs),
        al_cons(al_head(p), nacc),
        al_cons(al_nth(int64_t{1}, p), racc)
      );
    }
  }
}

/// Recognize an unshadowed `cond` default clause test (`t`, `else`, or `otherwise`) against symbol-keyed local scope `vm`.
[[nodiscard]] AlVal xa_air_l_cw_cond_default_p(auto tst, auto vm, auto fn_sigs) {
  if (al_eq(tst, true)) {
    return ((!(al_has(vm, true))) && (!(al_truthy(xa_sb_has_p("t", fn_sigs)))));
  } else if (al_eq(tst, al_sym("else"))) {
    return ((!(al_has(vm, al_sym("else")))) && (!(al_truthy(xa_sb_has_p("else", fn_sigs)))));
  } else if (al_eq(tst, al_sym("otherwise"))) {
    return ((!(al_has(vm, al_sym("otherwise")))) && (!(al_truthy(xa_sb_has_p("otherwise", fn_sigs)))));
  } else {
    return nullptr;
  }
}

/// Filter caller list `ks` to names present in `dm` so non-`dm` callers recorded by `xa-air-l-cwh-walk-ext` never enter `xa-air-l-cw-fix-loop`.
// local
[[nodiscard]] AlVal xa_air_l_cwh_only_dm(auto ks, auto dm, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    return xa_air_l_cwh_only_dm(
      al_tail(ks),
      dm,
      al_if(al_truthy(xa_sb_has_p(al_head(ks), dm)), [&]() { return al_cons(al_head(ks), acc); }, [&]() { return acc; })
    );
  }
}

/// Worklist fixpoint body of `xa-air-l-cw-fix` after optional initial queue ordering.
[[nodiscard]] AlVal xa_air_l_cw_fix_loop(auto q, auto qs, auto dm, auto ctx, auto fuel, auto logs) {
  if (al_is_null(q)) {
    return al_cons(ctx, logs);
  } else if (fuel <= int64_t{0}) {
    return al_cons(xa_air_l_cw_ctx_set(
      ctx,
      int64_t{4},
      xa_air_l_cw_none_kinds(al_map_keys(al_at_c<4>(ctx)), al_at_c<4>(ctx))
    ), nullptr);
  } else {
    const auto nm = al_head(q);
    const auto qs1 = al_del(qs, nm);
    const auto de = xa_sb_get_val(nm, dm);
    if (al_is_null(de)) {
      return xa_air_l_cw_fix_loop(al_tail(q), qs1, dm, ctx, fuel, logs);
    } else {
      const auto r = xa_air_l_cw_walk_def_sq(
        al_head(de),
        al_tail(de),
        xa_air_l_cw_ctx_set(
          xa_air_l_cw_ctx_set(ctx, int64_t{6}, nm),
          int64_t{7},
          al_list(al_sym("log"))
        )
      );
      const auto ctx1 = xa_air_l_cw_ctx_set(al_tail(r), int64_t{7}, nullptr);
      const auto nlogs = xa_sb_put(nm, al_cons(al_head(r), al_reverse(al_tail(al_at_c<7>(al_tail(r))))), logs);
      const auto old = xa_sb_get_val(nm, al_at_c<4>(ctx1));
      const auto nk = xa_air_l_cw_join(old, al_head(r));
      if (al_equal(nk, old)) {
        return xa_air_l_cw_fix_loop(al_tail(q), qs1, dm, ctx1, al_fx_sub(fuel, int64_t{1}), nlogs);
      } else {
        const auto ctx2 = xa_air_l_cw_ctx_set(ctx1, int64_t{4}, xa_sb_put(nm, nk, al_at_c<4>(ctx1)));
        const auto cs = xa_sb_get_val(nm, al_at_c<5>(ctx2));
        const auto ks = al_if(al_is_null(cs), [&]() { return nullptr; }, [&]() { return xa_air_l_cwh_only_dm(al_map_keys(cs), dm, nullptr); });
        const auto eq1 = xa_air_l_cw_enqueue(
          [&]() -> AlVal {
            if (al_truthy(xa_sb_has_p(nm, cs)) &&
              (!al_truthy(xa_air_l_cw_mv_p(nk))) &&
              al_truthy(xa_air_l_cw_tail_self_p(nm, al_nth(int64_t{4}, al_head(de))))) {
              return xa_air_l_cw_drop_name(ks, nm, nullptr);
            } else {
              return ks;
            }
          }(),
          al_tail(q),
          qs1
        );
        return xa_air_l_cw_fix_loop(
          al_head(eq1),
          al_tail(eq1),
          dm,
          ctx2,
          al_fx_sub(fuel, int64_t{1}),
          nlogs
        );
      }
    }
  }
}

/// Collect uniquely-named non-`dm` definitions (e.g. return-guarded defs) into `(ext-dm . ext-ord)` so `xa-air-l-cwh-solve-fast`
/// caches their call/escape event logs and `dm`-callee edges, avoiding repeated full AST walks across `iter-inc` rounds.
// local
// !unique: em: !map, dups: !map
[[nodiscard]] AlVal xa_air_l_cwh_ext_defs(auto defs, auto sqs, auto dm, AlMap em, AlMap dups, auto ord) {
  if (al_is_null(defs)) {
    return al_cons(em, al_reverse(ord));
  } else {
    const auto d = al_head(defs);
    const auto sq = al_head(sqs);
    const auto nm = al_nth(int64_t{0}, d);
    if ((!al_is_str(nm)) || al_truthy(xa_sb_has_p(nm, dm)) || al_has(dups, nm)) {
      return xa_air_l_cwh_ext_defs(al_tail(defs), al_tail(sqs), dm, em, dups, ord);
    } else if (al_has(em, nm)) {
      return xa_air_l_cwh_ext_defs(
        al_tail(defs),
        al_tail(sqs),
        dm,
        al_del(em, nm),
        al_put(dups, nm, true),
        ord
      );
    } else {
      return xa_air_l_cwh_ext_defs(
        al_tail(defs),
        al_tail(sqs),
        dm,
        al_put(em, nm, al_cons(d, sq)),
        dups,
        al_cons(nm, ord)
      );
    }
  }
}

/// Walk non-`dm` definitions `names` once with logging enabled (`cur-fn` set when `rec-callers` is true so `dm` callees
/// record their non-`dm` callers), returning `(ctx . ext-logs)`.
// local
[[nodiscard]] AlVal xa_air_l_cwh_walk_ext(auto names, auto ext_dm, auto ctx, auto ext_logs, auto rec_callers) {
  if (al_is_null(names)) {
    return al_cons(ctx, ext_logs);
  } else {
    const auto nm = al_head(names);
    const auto de = xa_sb_get_val(nm, ext_dm);
    if (al_is_null(de)) {
      return xa_air_l_cwh_walk_ext(al_tail(names), ext_dm, ctx, ext_logs, rec_callers);
    } else {
      const auto c0 = xa_air_l_cw_ctx_set(
        xa_air_l_cw_ctx_set(
          ctx,
          int64_t{6},
          al_if(al_truthy(rec_callers), [&]() { return nm; }, [&]() { return nullptr; })
        ),
        int64_t{7},
        al_list(al_sym("log"))
      );
      const auto r = xa_air_l_cw_walk_def_sq(al_head(de), al_tail(de), c0);
      const auto ctx1 = xa_air_l_cw_ctx_set(
        xa_air_l_cw_ctx_set(al_tail(r), int64_t{7}, nullptr),
        int64_t{6},
        nullptr
      );
      const auto nlogs = xa_sb_put(
        nm,
        al_cons(al_head(r), al_reverse(al_tail(al_at_c<7>(al_tail(r))))),
        ext_logs
      );
      return xa_air_l_cwh_walk_ext(al_tail(names), ext_dm, ctx1, nlogs, rec_callers);
    }
  }
}

/// Replay cached event logs from both `logs` (`dm`) and `ext-logs` (`ext-dm`) in exact definition order, falling back to
/// `xa-air-l-cw-walk-def-sq` only for uncached or duplicate-named definitions.
// local
[[nodiscard]] AlVal xa_air_l_cw_scan_logged2(auto defs, auto sqs, auto dm, auto ext_dm, auto logs, auto ext_logs, auto ctx, auto bks) {
  if (al_is_null(defs)) {
    return al_cons(ctx, bks);
  } else {
    const auto d = al_head(defs);
    const auto nm = al_nth(int64_t{0}, d);
    const auto lg = al_if(al_is_str(nm), [&]() { return xa_sb_get_val(nm, logs); }, [&]() { return nullptr; });
    const auto de = al_if(al_is_null(lg), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(nm, dm); });
    const auto elg = [&]() -> AlVal {
      if (al_is_pair(de) && al_eq(al_head(de), d)) {
        return nullptr;
      } else if (al_is_str(nm)) {
        return xa_sb_get_val(nm, ext_logs);
      } else {
        return nullptr;
      }
    }();
    const auto ede = al_if(al_is_null(elg), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(nm, ext_dm); });
    const auto r = [&]() -> AlVal {
      if (al_is_pair(de) && al_eq(al_head(de), d)) {
        return al_cons(al_head(lg), xa_air_l_cw_replay(al_tail(lg), ctx));
      } else if (al_is_pair(ede) && al_eq(al_head(ede), d)) {
        return al_cons(al_head(elg), xa_air_l_cw_replay(al_tail(elg), ctx));
      } else {
        return xa_air_l_cw_walk_def_sq(d, al_head(sqs), ctx);
      }
    }();
    return xa_air_l_cw_scan_logged2(
      al_tail(defs),
      al_tail(sqs),
      dm,
      ext_dm,
      logs,
      ext_logs,
      al_tail(r),
      al_if(al_is_str(nm), [&]() { return xa_sb_put(nm, al_head(r), bks); }, [&]() { return bks; })
    );
  }
}

/// Backward BFS over `callers0` restricted to `dm` from `hyps` keys, returning `(aff-list . aff-set)`.
// local
// !unique: seen: !map
[[nodiscard]] AlVal xa_air_l_cwh_aff_bfs(auto wl, auto q, auto callers, auto dm, AlMap seen, auto acc) {
  if (al_is_null(wl)) {
    if (al_is_null(q)) {
      return al_cons(acc, seen);
    } else {
      return xa_air_l_cwh_aff_bfs(al_reverse(q), nullptr, callers, dm, seen, acc);
    }
  } else {
    const auto cs = xa_sb_get_val(al_head(wl), callers);
    const auto ks = al_if(al_is_null(cs), [&]() { return nullptr; }, [&]() { return al_map_keys(cs); });
    return xa_air_l_cwh_aff_bfs_add(ks, al_tail(wl), q, callers, dm, seen, acc);
  }
}

/// Enqueue unseen `dm` callers `ks` onto the backward BFS frontier.
// local
// !unique: seen: !map
[[nodiscard]] AlVal xa_air_l_cwh_aff_bfs_add(auto ks, auto wl, auto q, auto callers, auto dm, AlMap seen, auto acc) {
  if (al_is_null(ks)) {
    return xa_air_l_cwh_aff_bfs(wl, q, callers, dm, seen, acc);
  } else {
    const auto c = al_head(ks);
    if (al_truthy(xa_sb_has_p(c, dm)) && (!(al_has(seen, c)))) {
      return xa_air_l_cwh_aff_bfs_add(
        al_tail(ks),
        wl,
        al_cons(c, q),
        callers,
        dm,
        al_put(seen, c, true),
        al_cons(c, acc)
      );
    } else {
      return xa_air_l_cwh_aff_bfs_add(al_tail(ks), wl, q, callers, dm, seen, acc);
    }
  }
}

/// Seed backward BFS with hypothesis targets in `dm`.
// local
// !unique: seen: !map
[[nodiscard]] AlVal xa_air_l_cwh_aff_seed(auto ks, auto callers, auto dm, auto wl, AlMap seen) {
  if (al_is_null(ks)) {
    return xa_air_l_cwh_aff_bfs(wl, nullptr, callers, dm, seen, wl);
  } else {
    const auto nm = al_head(ks);
    if (al_truthy(xa_sb_has_p(nm, dm)) && (!(al_has(seen, nm)))) {
      return xa_air_l_cwh_aff_seed(al_tail(ks), callers, dm, al_cons(nm, wl), al_put(seen, nm, true));
    } else {
      return xa_air_l_cwh_aff_seed(al_tail(ks), callers, dm, wl, seen);
    }
  }
}

/// Reset return kinds of affected `dm` names `xs` to `'bot`.
// local
[[nodiscard]] AlVal xa_air_l_cwh_reset_rk(auto xs, auto rk) {
  if (al_is_null(xs)) {
    return rk;
  } else {
    return xa_air_l_cwh_reset_rk(al_tail(xs), xa_sb_put(al_head(xs), al_sym("bot"), rk));
  }
}

/// Mark every `ext-dm` name in `ks` inside `dirty` and prepend unseen ones to `ord`.
// local
[[nodiscard]] AlVal xa_air_l_cwh_mark_ext(auto ks, auto ext_dm, auto dirty, auto ord) {
  if (al_is_null(ks)) {
    return al_cons(dirty, ord);
  } else {
    const auto nm = al_head(ks);
    if (al_truthy(xa_sb_has_p(nm, ext_dm)) && (!(al_has(dirty, nm)))) {
      return xa_air_l_cwh_mark_ext(al_tail(ks), ext_dm, al_put(dirty, nm, true), al_cons(nm, ord));
    } else {
      return xa_air_l_cwh_mark_ext(al_tail(ks), ext_dm, dirty, ord);
    }
  }
}

/// Mark every `ext-dm` direct caller of an `aff` function whose inferred return kind changed between `rk0` and `rk1`.
// local
[[nodiscard]] AlVal xa_air_l_cwh_dirty_ext_callers(auto aff, auto rk0, auto rk1, auto callers0, auto ext_dm, auto dirty, auto ord) {
  if (al_is_null(aff)) {
    return ord;
  } else {
    const auto nm = al_head(aff);
    if (al_equal(xa_sb_get_val(nm, rk1), xa_sb_get_val(nm, rk0))) {
      return xa_air_l_cwh_dirty_ext_callers(al_tail(aff), rk0, rk1, callers0, ext_dm, dirty, ord);
    } else {
      const auto cs = xa_sb_get_val(nm, callers0);
      const auto r = al_if(al_is_null(cs), [&]() { return al_cons(dirty, ord); }, [&]() { return xa_air_l_cwh_mark_ext(al_map_keys(cs), ext_dm, dirty, ord); });
      return xa_air_l_cwh_dirty_ext_callers(
        al_tail(aff),
        rk0,
        rk1,
        callers0,
        ext_dm,
        al_head(r),
        al_tail(r)
      );
    }
  }
}

/// Base closed-world walk caching both `dm` logs and non-`dm` (`ext-dm`) logs + callers for incremental rounds.
// local
[[nodiscard]] AlVal xa_air_l_cwh_pass_raw(auto defs, auto sqs, auto ir, auto ext, auto cands, auto fn_sigs, auto elig) {
  const auto dm = al_head(ir);
  const auto names = al_tail(ir);
  const auto ext_dm = al_head(ext);
  const auto ext_ord = al_tail(ext);
  const auto bottoms = xa_air_l_cw_bot_kinds(names, AlMap{});
  const auto eh = al_cons(elig, AlMap{});
  const auto ctx0 = std::vector<AlVal>{
    cands,
    fn_sigs,
    AlMap{},
    AlMap{},
    bottoms,
    AlMap{},
    nullptr,
    nullptr,
    AlMap{},
    AlMap{},
    eh,
    AlMap{},
    AlMap{},
  };
  const auto fx = xa_air_l_cw_fix(
    names,
    bottoms,
    dm,
    ctx0,
    al_fx_add(al_fx_mul(int64_t{8}, xa_list_len(names)), int64_t{64}),
    AlMap{}
  );
  const auto ctx1 = al_head(fx);
  const auto logs0 = al_tail(fx);
  if (al_is_null(logs0)) {
    const auto sctx = std::vector<AlVal>{
      cands,
      fn_sigs,
      xa_air_l_cw_init_proofs(al_map_keys(cands), cands, AlMap{}),
      AlMap{},
      al_at_c<4>(ctx1),
      AlMap{},
      nullptr,
      nullptr,
      al_at_c<8>(ctx1),
      al_at_c<9>(ctx1),
      eh,
      AlMap{},
      AlMap{},
    };
    const auto sr = xa_air_l_cw_scan_defs(defs, sqs, sctx, AlMap{});
    return al_list(sr, ctx1, nullptr, nullptr);
  } else {
    const auto er = xa_air_l_cwh_walk_ext(ext_ord, ext_dm, ctx1, AlMap{}, true);
    const auto ctx2 = al_head(er);
    const auto ext_logs0 = al_tail(er);
    const auto sctx = std::vector<AlVal>{
      cands,
      fn_sigs,
      xa_air_l_cw_init_proofs(al_map_keys(cands), cands, AlMap{}),
      AlMap{},
      al_at_c<4>(ctx2),
      AlMap{},
      nullptr,
      nullptr,
      al_at_c<8>(ctx2),
      al_at_c<9>(ctx2),
      eh,
      AlMap{},
      AlMap{},
    };
    const auto sr = xa_air_l_cw_scan_logged2(defs, sqs, dm, ext_dm, logs0, ext_logs0, sctx, AlMap{});
    return al_list(sr, ctx2, logs0, ext_logs0);
  }
}

/// Incremental closed-world walk under `hyps`: re-walks only affected `dm` defs and dirty `ext-dm` defs (those in `hyps`
/// or directly calling a `dm` function whose return kind changed), replaying all other cached logs in exact `defs` order.
// local
[[nodiscard]] AlVal xa_air_l_cwh_pass_inc(auto defs, auto sqs, auto ir, auto ext, auto cands, auto fn_sigs, auto elig, auto hyps, auto base) {
  const auto logs0 = al_nth(int64_t{2}, base);
  if (al_is_null(logs0)) {
    return xa_cwh_pass(defs, sqs, ir, cands, fn_sigs, elig, hyps);
  } else {
    const auto dm = al_head(ir);
    const auto names = al_tail(ir);
    const auto ext_dm = al_head(ext);
    const auto ext_logs0 = al_nth(int64_t{3}, base);
    const auto ctx_b = al_nth(int64_t{1}, base);
    const auto rk0 = al_at_c<4>(ctx_b);
    const auto callers0 = al_at_c<5>(ctx_b);
    const auto bcache0 = al_at_c<8>(ctx_b);
    const auto rcache0 = al_at_c<9>(ctx_b);
    const auto aff = xa_air_l_cwh_aff_seed(al_map_keys(hyps), callers0, dm, nullptr, {});
    const auto aff_list = al_head(aff);
    const auto aff_set = al_tail(aff);
    const auto eh = al_cons(elig, hyps);
    const auto d0 = xa_air_l_cwh_mark_ext(al_map_keys(hyps), ext_dm, AlMap{}, nullptr);
    if (al_is_null(aff_list)) {
      const auto c0 = std::vector<AlVal>{
        cands,
        fn_sigs,
        AlMap{},
        AlMap{},
        rk0,
        AlMap{},
        nullptr,
        nullptr,
        bcache0,
        rcache0,
        eh,
        AlMap{},
        AlMap{},
      };
      const auto er = al_if(al_is_null(al_tail(d0)), [&]() { return al_cons(c0, ext_logs0); }, [&]() { return xa_air_l_cwh_walk_ext(al_tail(d0), ext_dm, c0, ext_logs0, nullptr); });
      const auto c1 = al_head(er);
      const auto sctx = std::vector<AlVal>{
        cands,
        fn_sigs,
        xa_air_l_cw_init_proofs(al_map_keys(cands), cands, AlMap{}),
        AlMap{},
        rk0,
        AlMap{},
        nullptr,
        nullptr,
        al_at_c<8>(c1),
        al_at_c<9>(c1),
        eh,
        AlMap{},
        AlMap{},
      };
      return xa_air_l_cw_scan_logged2(defs, sqs, dm, ext_dm, logs0, al_tail(er), sctx, AlMap{});
    } else {
      const auto rk_seed = xa_air_l_cwh_reset_rk(aff_list, rk0);
      const auto ctx0 = std::vector<AlVal>{
        cands,
        fn_sigs,
        AlMap{},
        AlMap{},
        rk_seed,
        callers0,
        nullptr,
        nullptr,
        bcache0,
        rcache0,
        eh,
        AlMap{},
        AlMap{},
      };
      const auto fx = xa_air_l_cw_fix(
        aff_list,
        aff_set,
        dm,
        ctx0,
        al_fx_add(al_fx_mul(int64_t{8}, xa_list_len(names)), int64_t{64}),
        logs0
      );
      const auto ctx1 = al_head(fx);
      const auto logs1 = al_tail(fx);
      if (al_is_null(logs1)) {
        const auto sctx = std::vector<AlVal>{
          cands,
          fn_sigs,
          xa_air_l_cw_init_proofs(al_map_keys(cands), cands, AlMap{}),
          AlMap{},
          al_at_c<4>(ctx1),
          AlMap{},
          nullptr,
          nullptr,
          al_at_c<8>(ctx1),
          al_at_c<9>(ctx1),
          eh,
          AlMap{},
          AlMap{},
        };
        return xa_air_l_cw_scan_defs(defs, sqs, sctx, AlMap{});
      } else {
        const auto rk1 = al_at_c<4>(ctx1);
        const auto dord = xa_air_l_cwh_dirty_ext_callers(
          aff_list,
          rk0,
          rk1,
          callers0,
          ext_dm,
          al_head(d0),
          al_tail(d0)
        );
        const auto er = al_if(al_is_null(dord), [&]() { return al_cons(ctx1, ext_logs0); }, [&]() { return xa_air_l_cwh_walk_ext(dord, ext_dm, ctx1, ext_logs0, nullptr); });
        const auto ctx2 = al_head(er);
        const auto sctx = std::vector<AlVal>{
          cands,
          fn_sigs,
          xa_air_l_cw_init_proofs(al_map_keys(cands), cands, AlMap{}),
          AlMap{},
          rk1,
          AlMap{},
          nullptr,
          nullptr,
          al_at_c<8>(ctx2),
          al_at_c<9>(ctx2),
          eh,
          AlMap{},
          AlMap{},
        };
        return xa_air_l_cw_scan_logged2(defs, sqs, dm, ext_dm, logs1, al_tail(er), sctx, AlMap{});
      }
    }
  }
}

/// Incremental hypothesis solver loop using cached `ext-dm` logs.
// local
[[nodiscard]] AlVal xa_air_l_cwh_iter_fast(auto defs, auto sqs, auto ir, auto ext, auto cands, auto fn_sigs, auto elig, auto hyps, auto sr0, auto b0, auto round) {
  const auto sr = xa_air_l_cwh_pass_inc(defs, sqs, ir, ext, cands, fn_sigs, elig, hyps, b0);
  const auto pr = xa_cwh_prune(
    al_map_keys(hyps),
    hyps,
    al_at_c<11>(al_head(sr)),
    al_at_c<3>(al_head(sr)),
    nullptr
  );
  if (!al_truthy(al_tail(pr))) {
    return sr;
  } else if ((round >= int64_t{4}) || (al_len(al_head(pr)) == int64_t{0})) {
    return sr0;
  } else {
    return xa_air_l_cwh_iter_fast(
      defs,
      sqs,
      ir,
      ext,
      cands,
      fn_sigs,
      elig,
      al_head(pr),
      sr0,
      b0,
      al_fx_add(round, int64_t{1})
    );
  }
}

/// Fast drop-in replacement for `xa-cwh-solve` caching both `dm` and return-guarded `ext-dm` event logs.
[[nodiscard]] AlVal xa_air_l_cwh_solve_fast(auto defs, auto sqs, auto cands, auto fn_sigs, auto elig) {
  const auto ir = xa_air_l_cw_infer_defs(defs, sqs, AlMap{}, nullptr);
  const auto ext = xa_air_l_cwh_ext_defs(defs, sqs, al_head(ir), {}, {}, nullptr);
  const auto b0 = xa_air_l_cwh_pass_raw(defs, sqs, ir, ext, cands, fn_sigs, elig);
  const auto sr0 = al_nth(int64_t{0}, b0);
  const auto seeds = xa_cwh_seeds(defs, sqs, elig, al_head(sr0), AlMap{});
  if (al_len(seeds) == int64_t{0}) {
    return sr0;
  } else {
    return xa_air_l_cwh_iter_fast(
      defs,
      sqs,
      ir,
      ext,
      cands,
      fn_sigs,
      elig,
      seeds,
      sr0,
      b0,
      int64_t{0}
    );
  }
}

/// Filter `defs` to only definitions whose name is present in `pm`.
[[nodiscard]] AlVal xa_air_l_rcc_filter_defs(auto defs, auto pm, auto acc) {
  if (al_is_null(defs)) {
    return al_reverse(acc);
  } else {
    const auto d = al_head(defs);
    const auto nm = al_nth(int64_t{0}, d);
    return xa_air_l_rcc_filter_defs(
      al_tail(defs),
      pm,
      al_if((al_is_str(nm) && al_truthy(xa_sb_has_p(nm, pm))), [&]() { return al_cons(d, acc); }, [&]() { return acc; })
    );
  }
}

/// Attach `(ptys . rty)` to the signature of every function with a raw parameter or return using `fn-sigs` arities directly.
[[nodiscard]] AlVal xa_air_l_rcc_attach_direct(auto names, auto pm, auto rset, auto fn_sigs) {
  if (al_is_null(names)) {
    return fn_sigs;
  } else {
    const auto nm = al_head(names);
    const auto sig = xa_sb_get_val(nm, fn_sigs);
    if ((!al_is_pair(sig)) || (xa_list_len(sig) < int64_t{5})) {
      return xa_air_l_rcc_attach_direct(al_tail(names), pm, rset, fn_sigs);
    } else {
      const auto ptys0 = xa_sb_get_val(nm, pm);
      const auto ptys = al_if(al_is_null(ptys0), [&]() { return xa_air_l_n_vals(al_nth(int64_t{0}, sig), nullptr); }, [&]() { return ptys0; });
      const auto rty = (al_truthy(xa_sb_has_p(nm, rset)) ? "f64" : "val");
      return xa_air_l_rcc_attach_direct(
        al_tail(names),
        pm,
        rset,
        xa_sb_put(
          nm,
          al_list(
            al_nth(int64_t{0}, sig),
            al_nth(int64_t{1}, sig),
            al_nth(int64_t{2}, sig),
            al_nth(int64_t{3}, sig),
            al_nth(int64_t{4}, sig),
            al_cons(ptys, rty)
          ),
          fn_sigs
        )
      );
    }
  }
}

/// True when dual entries may be built: not for an `.xao` unit (other units call its names directly), `--lib`,
/// the sandbox (its step budget counts calls), `--profile` (counters are kept per name) or `--check-contracts`.
[[nodiscard]] AlVal xa_air_l_dual_on_p(auto cmod) {
  const auto op = xa_cmod_xcmobjpfx(cmod);
  const auto lp = xa_cmod_lib_prefix(cmod);
  return ((al_is_null(op) || al_equal(al_len(op), int64_t{0})) &&
    (al_is_null(lp) || al_equal(al_len(lp), int64_t{0})) &&
    al_is_null(xa_cmod_xcmprof(cmod)) &&
    (!al_truthy(xa_cmod_sandbox_p(cmod))) &&
    (!al_truthy(xa_cmod_contracts_p(cmod))));
}

/// True when W13-B closed-world `raw-mv` / `raw-f64-v2` promotion is enabled for `cmod`: off for `.xao`, `--lib`,
/// JIT host builds, `--trace`, `--no-typecheck`, `--profile*`, `--check-contracts` and sandboxed builds.
[[nodiscard]] AlVal xa_air_w13b_mode_on_p(auto cmod) {
  return al_and(
    xa_air_l_dual_on_p(cmod),
    [&]() -> AlVal {
      return (al_is_null(xa_cmod_trace_fn(cmod)) &&
        (!al_truthy(xa_cmod_no_typecheck_p(cmod))) &&
        (!al_truthy(xa_air_m4b_pre_jit_p(cmod))));
    }
  );
}

/// Name of the raw worker of dual-entry function `nm`.
[[nodiscard]] AlVal xa_air_l_dual_wname(auto nm) {
  return al_cat("__air_lam_", al_cat(nm, "_f64"));
}

/// Worker the signature `sig` of a dual-entry function sends direct calls to (slots 6..7 `'dual W`), else nil.
[[nodiscard]] AlVal xa_air_l_dual_target(auto sig) {
  if (al_eq(xa_air_l_nth_or_nil(sig, int64_t{6}), al_sym("dual"))) {
    return xa_air_l_nth_or_nil(sig, int64_t{7});
  } else {
    return nullptr;
  }
}

/// Lambda-lifting root of definition `fname`: a dual-entry worker lifts its lambdas as its wrapper's own, so they get
/// the wrapper's labels and backtrace name.
[[nodiscard]] AlVal xa_air_l_dual_root(auto fname, auto fn_sigs) {
  const auto o = al_if(al_is_str(fname), [&]() { return xa_air_lam_owner(fname); }, [&]() { return nullptr; });
  if (al_is_str(o) && al_equal(xa_air_l_dual_target(xa_sb_get_val(o, fn_sigs)), fname)) {
    return o;
  } else {
    return fname;
  }
}

/// True when definition `d` is a dual-entry candidate: visible outside its module, neither the entry, a main
/// definition nor a runtime hook, with an `f64` parameter guard or a single `f64` return guard, string parameter names,
/// a worker name free both as a definition and as a parameter (the wrapper's call of the worker would reach the
/// parameter), no local binding of an f64 builtin name (xa-air-l-dual-shadow-p), and not an -O2 inlinable struct field
/// accessor (7c inlines those instead).
[[nodiscard]] AlVal xa_air_l_dual_cand_p(auto d, auto locals, auto exports, auto fn_sigs, auto cmod, auto tfn) {
  const auto nm = al_nth(int64_t{0}, d);
  const auto rg = al_nth(int64_t{7}, d);
  return al_and(
    al_is_str(nm),
    [&]() -> AlVal {
      return al_and(
        al_is_null(al_nth(int64_t{5}, d)),
        [&]() -> AlVal {
          return al_and(
            (!(al_equal(nm, tfn))),
            [&]() -> AlVal {
              return al_and(
                al_or(
                  (!(al_truthy(xa_sb_get_val(nm, locals)))),
                  [&]() -> AlVal {
                    return xa_sb_has_p(nm, exports);
                  }
                ),
                [&]() -> AlVal {
                  return al_and(
                    (!al_truthy(xa_air_l_cw_hook_name_p(nm))),
                    [&]() -> AlVal {
                      return al_and(
                        al_or(
                          xa_air_l_dual_f64_p(al_nth(int64_t{6}, d)),
                          [&]() -> AlVal {
                            return (al_equal(al_nth(int64_t{2}, d), int64_t{1}) &&
                              al_is_pair(rg) &&
                              al_is_null(al_tail(rg)) &&
                              al_equal(al_head(rg), "f64"));
                          }
                        ),
                        [&]() -> AlVal {
                          return al_and(
                            xa_air_l_dual_names_p(al_nth(int64_t{9}, d), xa_list_len(al_nth(int64_t{1}, d))),
                            [&]() -> AlVal {
                              return ((!(al_truthy(xa_sb_has_p(xa_air_l_dual_wname(nm), fn_sigs)))) &&
                                (!(al_truthy(xa_sb_has_p(
                                  xa_air_l_dual_wname(nm),
                                  xa_air_l_dual_bind_names(
                                    al_nth(int64_t{9}, d),
                                    xa_air_l_dual_bind_names(al_nth(int64_t{1}, d), AlMap{})
                                  )
                                )))) &&
                                (!al_truthy(xa_air_l_dual_shadow_p(d))) &&
                                (!(al_truthy(xa_cmod_o2_p(cmod)) &&
                                  (!al_is_null(xa_cmod_typtbl(cmod))) &&
                                  (!(al_is_null(xa_air_l_sacc_entry(d, fn_sigs, cmod)))))));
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

/// True when `d` binds the name of an f64 builtin the unboxed convention reads as an unboxed use
/// (xa-air-l-rcc-f64-op-class) as a parameter, a `let`/`let*`/`bind`/`mv-let`/`lambda` binder or a `match` pattern
/// variable: a call of that local would get a raw parameter re-boxed, a new object in place of the caller's.
[[nodiscard]] AlVal xa_air_l_dual_shadow_p(auto d) {
  return al_or(
    xa_air_l_dual_binders_op_p(al_nth(int64_t{9}, d)),
    [&]() -> AlVal {
      return al_or(
        xa_air_l_dual_binders_op_p(al_nth(int64_t{1}, d)),
        [&]() -> AlVal {
          return xa_air_l_dual_shadow_scan(al_if(al_is_pair(al_nth(int64_t{4}, d)), [&]() { return al_nth(int64_t{4}, d); }, [&]() { return nullptr; }));
        }
      );
    }
  );
}

/// True when a symbol or string anywhere in the worklist `stk` (a `match` pattern, deep) names an f64 builtin.
[[nodiscard]] AlVal xa_air_l_dual_op_names_p(auto stk) {
  if (al_is_null(stk)) {
    return nullptr;
  } else if (al_is_pair(al_head(stk))) {
    return xa_air_l_dual_op_names_p(al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))));
  } else if (al_truthy(xa_air_l_dual_op_name_p(al_head(stk)))) {
    return true;
  } else {
    return xa_air_l_dual_op_names_p(al_tail(stk));
  }
}

/// True when binder `b` (a string or symbol) names an f64 builtin the unboxed convention reads as an unboxed use.
[[nodiscard]] AlVal xa_air_l_dual_op_name_p(auto b) {
  const auto h = [&]() -> AlVal {
    if (al_is_str(b)) {
      return xa_bi_name(b);
    } else if (al_is_sym(b) && (!al_is_null(b))) {
      return xa_bi_name(al_str(b));
    } else {
      return nullptr;
    }
  }();
  return (al_is_str(h) &&
    ((xa_air_l_rcc_f64_op_class(h, nullptr) > int64_t{0}) ||
      al_equal(h, "f64-vec-set") ||
      al_equal(h, "f32-vec-set") ||
      al_equal(h, "ffi-write-f64") ||
      al_equal(h, "ffi-write-f32")));
}

/// True when a form of the worklist `stk` binds an f64 builtin name (xa-air-l-dual-shadow-p).
[[nodiscard]] AlVal xa_air_l_dual_shadow_scan(auto stk) {
  if (al_is_null(stk)) {
    return nullptr;
  } else if (!al_is_pair(al_head(stk))) {
    return xa_air_l_dual_shadow_scan(al_tail(stk));
  } else {
    const auto e = al_head(stk);
    const auto h = al_if((al_is_sym(al_head(e)) && (!al_is_null(al_head(e)))), [&]() { return al_str(al_head(e)); }, [&]() { return ""; });
    if ((al_equal(h, "let") ||
        al_equal(h, "let*") ||
        al_equal(h, "bind") ||
        al_equal(h, "mv-let") ||
        al_equal(h, "lambda")) &&
      al_is_pair(al_tail(e)) &&
      al_truthy(xa_air_l_dual_binders_op_p(al_nth(int64_t{1}, e)))) {
      return true;
    } else if (al_equal(h, "match") &&
      al_truthy(xa_air_l_dual_patterns_op_p(al_if(al_is_pair(al_tail(e)), [&]() { return al_tail(al_tail(e)); }, [&]() { return nullptr; })))) {
      return true;
    } else {
      return xa_air_l_dual_shadow_scan(xa_air_l_dual_push_all(e, al_tail(stk)));
    }
  }
}

/// True when a binder list `bs` (names, `(name init)` or `((name type) init)` forms) names an f64 builtin.
[[nodiscard]] AlVal xa_air_l_dual_binders_op_p(auto bs) {
  if (!al_is_pair(bs)) {
    return xa_air_l_dual_op_name_p(bs);
  } else if (al_truthy(xa_air_l_dual_op_name_p(
    [&]() -> AlVal {
      if (!al_is_pair(al_head(bs))) {
        return al_head(bs);
      } else if (al_is_pair(al_head(al_head(bs)))) {
        return al_head(al_head(al_head(bs)));
      } else {
        return al_head(al_head(bs));
      }
    }()
  ))) {
    return true;
  } else {
    return xa_air_l_dual_binders_op_p(al_tail(bs));
  }
}

/// True when the pattern of a `match` clause of `cls` holds an f64 builtin name (a pattern variable).
[[nodiscard]] AlVal xa_air_l_dual_patterns_op_p(auto cls) {
  if (!al_is_pair(cls)) {
    return nullptr;
  } else if (al_is_pair(al_head(cls)) &&
    al_truthy(xa_air_l_dual_op_names_p(al_list(al_head(al_head(cls)))))) {
    return true;
  } else {
    return xa_air_l_dual_patterns_op_p(al_tail(cls));
  }
}

/// Worklist `stk` plus the elements of the (possibly improper) list `xs`.
[[nodiscard]] AlVal xa_air_l_dual_push_all(auto xs, auto stk) {
  if (al_is_pair(xs)) {
    return xa_air_l_dual_push_all(al_tail(xs), al_cons(al_head(xs), stk));
  } else {
    return stk;
  }
}

/// True when a guard list holds an `f64` scalar guard.
[[nodiscard]] AlVal xa_air_l_dual_f64_p(auto gs) {
  if (!al_is_pair(gs)) {
    return nullptr;
  } else if (al_equal(al_head(gs), "f64")) {
    return true;
  } else {
    return xa_air_l_dual_f64_p(al_tail(gs));
  }
}

/// True when `names` is a list of exactly `n` strings.
[[nodiscard]] AlVal xa_air_l_dual_names_p(auto names, auto n) {
  if (al_is_null(names)) {
    return (n == int64_t{0});
  } else if ((!al_is_pair(names)) || (!al_is_str(al_head(names)))) {
    return nullptr;
  } else {
    return xa_air_l_dual_names_p(al_tail(names), al_fx_sub(n, int64_t{1}));
  }
}

/// Dual-entry candidates of `defs` (none in `cands`, the closed-world candidates), each mapped to its guard kinds as
/// xa-air-l-cw-cands maps a candidate. When W13-B closed-world promotion is active and `cands` is non-empty, records
/// a `"__w13b_cw__"` sentinel carrying `cands` so `xa-air-l-dual-finish` always runs (skipped by `xa-air-l-dual-merge`).
[[nodiscard]] AlVal xa_air_l_dual_cands(auto defs, auto locals, auto exports, auto fn_sigs, auto cmod, auto tfn, auto cands, auto acc) {
  if (al_is_null(defs)) {
    if (al_truthy(xa_air_w13b_mode_on_p(cmod)) && (al_len(cands) > int64_t{0})) {
      return xa_sb_put("__w13b_cw__", cands, acc);
    } else {
      return acc;
    }
  } else {
    const auto d = al_head(defs);
    return xa_air_l_dual_cands(
      al_tail(defs),
      locals,
      exports,
      fn_sigs,
      cmod,
      tfn,
      cands,
      [&]() -> AlVal {
        if (al_is_str(al_nth(int64_t{0}, d)) &&
          (!(al_truthy(xa_sb_has_p(al_nth(int64_t{0}, d), cands)))) &&
          (!(al_truthy(xa_sb_has_p(al_nth(int64_t{0}, d), acc)))) &&
          al_truthy(xa_air_l_dual_cand_p(d, locals, exports, fn_sigs, cmod, tfn))) {
          return xa_sb_put(al_nth(int64_t{0}, d), xa_air_l_cw_guards(d), acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Map `m` with the entries of `src` named by `ks` added (skipping the `"__w13b_cw__"` sentinel).
[[nodiscard]] AlVal xa_air_l_dual_merge(auto ks, auto src, auto m) {
  if (al_is_null(ks)) {
    return m;
  } else if (al_equal(al_head(ks), "__w13b_cw__")) {
    return xa_air_l_dual_merge(al_tail(ks), src, m);
  } else {
    return xa_air_l_dual_merge(
      al_tail(ks),
      src,
      xa_sb_put(al_head(ks), xa_sb_get_val(al_head(ks), src), m)
    );
  }
}

/// Set `acc` plus each key of `ks` that set `b` holds (`in-p` true) or lacks (`in-p` nil).
[[nodiscard]] AlVal xa_air_l_dual_filter(auto ks, auto b, auto in_p, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    return xa_air_l_dual_filter(
      al_tail(ks),
      b,
      in_p,
      al_if(al_eq((!(al_truthy(xa_sb_has_p(al_head(ks), b)))), (!al_truthy(in_p))), [&]() { return xa_sb_put(al_head(ks), true, acc); }, [&]() { return acc; })
    );
  }
}

/// Closed-world context `ctx` with escaped set (slot 3) `esc`, boxed-return set (slot 13) `noraw` and set (slot 14)
/// `skip` of the functions only ever entered from outside (xa-air-l-rcc-tail-map).
[[nodiscard]] AlVal xa_air_l_dual_ctx(auto ctx, auto esc, auto noraw, auto skip) {
  return std::vector<AlVal>{
    al_at_c<0>(ctx),
    al_at_c<1>(ctx),
    al_at_c<2>(ctx),
    esc,
    al_at_c<4>(ctx),
    al_at_c<5>(ctx),
    al_at_c<6>(ctx),
    al_at_c<7>(ctx),
    al_at_c<8>(ctx),
    al_at_c<9>(ctx),
    al_at_c<10>(ctx),
    al_at_c<11>(ctx),
    al_at_c<12>(ctx),
    noraw,
    skip,
  };
}

/// True when context `ctx` keeps dual-entry candidate `nm` boxed-return (used as a value, or not always fresh).
[[nodiscard]] AlVal xa_air_l_dual_noraw_p(auto nm, auto ctx) {
  return al_and(
    (al_len(ctx) > int64_t{13}),
    [&]() -> AlVal {
      return xa_sb_has_p(nm, al_at_c<13>(ctx));
    }
  );
}

/// The set of functions only ever entered from outside that context `ctx` carries (slot 14), else nil.
[[nodiscard]] AlVal xa_air_l_dual_skip(auto ctx) {
  if (al_len(ctx) > int64_t{14}) {
    return al_at_c<14>(ctx);
  } else {
    return nullptr;
  }
}

/// Closed-world W13-B worker name for non-escaped `def-` function `nm` (`_rmv`, `_rmv6` on Win64, or `_cwv2`).
[[nodiscard]] AlVal xa_air_w13b_cw_wname(auto nm, auto sfx) {
  return al_cat("__air_lam_", al_cat(nm, sfx));
}

/// Collect closed-world `def-` functions in `cands0` (not in `esc`, not in `duals`, free worker name) eligible for
/// W13-B `raw-mv` (`2 <= retcnt <= 8`) or `raw-f64-v2` (`> 8` raw f64 params on non-Win64), returning `nm -> wname`.
[[nodiscard]] AlVal xa_air_w13b_cw_workers(auto defs, auto cands0, auto esc, auto duals, auto fs, auto win64_p, auto acc) {
  if (al_is_null(defs)) {
    return acc;
  } else {
    const auto d = al_head(defs);
    const auto nm = al_nth(int64_t{0}, d);
    const auto rc = al_nth(int64_t{2}, d);
    const auto rcc = al_if(al_is_str(nm), [&]() { return xa_air_l_rcc_of(nm, fs); }, [&]() { return nullptr; });
    const auto nf64 = al_if((al_is_pair(rcc) && al_is_pair(al_head(rcc))), [&]() { return xa_air_l_dual_count_f64(al_head(rcc), int64_t{0}); }, [&]() { return int64_t{0}; });
    const auto rmv_p = (al_is_int(rc) && (rc >= int64_t{2}) && (rc <= int64_t{8}));
    const auto v2_p = ((!al_truthy(win64_p)) && (nf64 > int64_t{8}));
    const auto sfx = [&]() -> AlVal {
      if (al_truthy(rmv_p) && al_truthy(win64_p)) {
        return "_rmv6";
      } else if (al_truthy(rmv_p)) {
        return "_rmv";
      } else if (al_truthy(v2_p)) {
        return "_cwv2";
      } else {
        return nullptr;
      }
    }();
    const auto wn = al_if(al_is_null(sfx), [&]() { return nullptr; }, [&]() { return xa_air_w13b_cw_wname(nm, sfx); });
    const auto ok = al_and(
      (!al_is_null(wn)),
      [&]() -> AlVal {
        return al_and(
          al_is_str(nm),
          [&]() -> AlVal {
            return al_and(
              xa_sb_has_p(nm, cands0),
              [&]() -> AlVal {
                return ((!(al_truthy(xa_sb_has_p(nm, esc)))) &&
                  (!(al_truthy(xa_sb_has_p(nm, duals)))) &&
                  (!(al_truthy(xa_sb_has_p(wn, fs)))) &&
                  (!(al_truthy(xa_sb_has_p(
                    wn,
                    xa_air_l_dual_bind_names(
                      al_nth(int64_t{9}, d),
                      xa_air_l_dual_bind_names(al_nth(int64_t{1}, d), AlMap{})
                    )
                  )))));
              }
            );
          }
        );
      }
    );
    return xa_air_w13b_cw_workers(
      al_tail(defs),
      cands0,
      esc,
      duals,
      fs,
      win64_p,
      al_if(al_truthy(ok), [&]() { return xa_sb_put(nm, wn, acc); }, [&]() { return acc; })
    );
  }
}

/// Tag a worker function's `fn-sigs` entry with internal `'w13b-worker` marker and `kind` (never set on user fns).
[[nodiscard]] AlVal xa_air_w13b_mark_worker_sig(auto sig, auto kind) {
  return al_list(
    al_nth(int64_t{0}, sig),
    al_nth(int64_t{1}, sig),
    al_nth(int64_t{2}, sig),
    al_nth(int64_t{3}, sig),
    al_nth(int64_t{4}, sig),
    al_nth(int64_t{5}, sig),
    al_sym("w13b-worker"),
    kind
  );
}

/// Attach `"closed-world"` attribute to a lowered AIR-H function ONLY when its `fn-sigs` entry was marked by
/// `xa-air-w13b-cw-sigs` or `xa-air-l-dual-sigs-opts` (prevents arbitrary user functions named `__air_lam_*` from promoting).
[[nodiscard]] AlVal xa_air_w13b_def_attrs(auto fname, auto fnsigs, auto attrs) {
  const auto sig = xa_sb_get_val(fname, fnsigs);
  if (al_is_pair(sig) &&
    (xa_list_len(sig) > int64_t{7}) &&
    al_eq(al_nth(int64_t{6}, sig), al_sym("w13b-worker"))) {
    return al_cons("closed-world", attrs);
  } else {
    return attrs;
  }
}

/// Redirect `fn-sigs` entries for closed-world `def-` workers `ks` (`nm -> wn`) via `'dual wn` (no boxed wrapper).
[[nodiscard]] AlVal xa_air_w13b_cw_sigs(auto ks, auto cwm, auto fs) {
  if (al_is_null(ks)) {
    return fs;
  } else {
    const auto nm = al_head(ks);
    const auto wn = xa_sb_get_val(nm, cwm);
    const auto sig = xa_sb_get_val(nm, fs);
    const auto kind = [&]() -> AlVal {
      if (al_truthy(xa_air_w13b_ends_with_p(wn, "_rmv6"))) {
        return al_sym("rmv6");
      } else if (al_truthy(xa_air_w13b_ends_with_p(wn, "_rmv"))) {
        return al_sym("rmv");
      } else {
        return al_sym("cwv2");
      }
    }();
    return xa_air_w13b_cw_sigs(
      al_tail(ks),
      cwm,
      xa_sb_put(
        nm,
        al_list(
          al_nth(int64_t{0}, sig),
          al_nth(int64_t{1}, sig),
          al_nth(int64_t{2}, sig),
          al_nth(int64_t{3}, sig),
          al_nth(int64_t{4}, sig),
          nullptr,
          al_sym("dual"),
          wn
        ),
        xa_sb_put(wn, xa_air_w13b_mark_worker_sig(sig, kind), fs)
      )
    );
  }
}

/// Build a list of `n` `nil` forms for an unreachable closed-world `def-` stub body.
[[nodiscard]] AlVal xa_air_w13b_n_nils(auto n, auto acc) {
  if (n <= int64_t{0}) {
    return acc;
  } else {
    return xa_air_w13b_n_nils(al_fx_sub(n, int64_t{1}), al_cons(nullptr, acc));
  }
}

/// Tiny unreachable stub for a closed-world `def-` redirected to its worker `wn` (keeps `xfn_<fid>` defined for
/// static `fnclos` entries without calling `wn`).
[[nodiscard]] AlVal xa_air_w13b_cw_stub(auto d) {
  const auto rc = al_nth(int64_t{2}, d);
  const auto body = al_if((al_is_int(rc) && (rc >= int64_t{2})), [&]() { return al_list(al_cons(al_sym("values"), xa_air_w13b_n_nils(rc, nullptr))); }, [&]() { return al_list(nullptr); });
  return xa_dws_def_keep(
    d,
    al_list(
      al_nth(int64_t{0}, d),
      al_nth(int64_t{1}, d),
      rc,
      int64_t{0},
      body,
      nullptr,
      nullptr,
      nullptr,
      al_nth(int64_t{8}, d),
      al_nth(int64_t{9}, d),
      nullptr,
      nullptr
    )
  );
}

/// Emit the unreachable stub + closed-world worker `wn` for every definition in `rdefs` whose name is in `cwm`.
[[nodiscard]] AlVal xa_air_w13b_cw_rename_defs(auto rdefs, auto cwm, auto acc) {
  if (al_is_null(rdefs)) {
    return al_reverse(acc);
  } else {
    const auto nd = al_head(rdefs);
    const auto nm = al_nth(int64_t{0}, nd);
    const auto wn = al_if(al_is_str(nm), [&]() { return xa_sb_get_val(nm, cwm); }, [&]() { return nullptr; });
    return xa_air_w13b_cw_rename_defs(
      al_tail(rdefs),
      cwm,
      al_if(al_is_null(wn), [&]() { return al_cons(nd, acc); }, [&]() { return al_cons(al_cons(wn, al_tail(nd)), al_cons(xa_air_w13b_cw_stub(nd), acc)); })
    );
  }
}

/// Representations and rewritten definitions for the closed-world scan result `sr` (`(ctx . body-kinds)`) with the
/// dual-entry candidates of `dset` that have a direct call live (one only ever entered from outside gains nothing and,
/// when fresh, constrains no raw return, xa-air-l-rcc-tail-map), each one given a raw position split into its wrapper
/// and worker. A possibly shared definition that a candidate reaches through tail calls (`tr`) keeps a boxed return, as
/// the boxed candidate's tail call forces without dual entries. `sqs` are the definitions' setq sets
/// (xa-cwh-apply-defs). Returns `(fn-sigs defs)`.
[[nodiscard]] AlVal xa_air_l_dual_finish(auto defs, auto sqs, auto sr, auto dset, auto fn_sigs, auto cmod, auto tfn) {
  const auto cands0 = xa_sb_get_val("__w13b_cw__", dset);
  const auto dset0 = al_if(al_is_null(cands0), [&]() { return dset; }, [&]() { return al_del(dset, "__w13b_cw__"); });
  const auto ctx = al_head(sr);
  const auto esc = al_at_c<3>(ctx);
  const auto rel = xa_air_l_dual_relevant(defs, al_map_keys(dset0));
  const auto sh = xa_air_l_dual_shared_set(rel);
  const auto tr = xa_air_l_dual_tail_reach(
    al_map_keys(dset0),
    xa_air_l_dual_tail_callees(rel, fn_sigs, AlMap{}),
    AlMap{}
  );
  const auto eu = xa_air_l_dual_filter(al_map_keys(dset0), esc, nullptr, esc);
  const auto live = xa_air_l_dual_filter(al_map_keys(dset0), al_at_c<12>(ctx), true, AlMap{});
  const auto outer = xa_air_l_dual_filter(
    al_map_keys(xa_air_l_dual_filter(al_map_keys(dset0), al_at_c<12>(ctx), nullptr, AlMap{})),
    esc,
    nullptr,
    AlMap{}
  );
  const auto fs0 = xa_air_l_rcc_apply(
    defs,
    xa_air_l_dual_ctx(
      ctx,
      xa_air_l_dual_filter(al_map_keys(eu), live, nullptr, AlMap{}),
      xa_air_l_dual_filter(
        al_map_keys(tr),
        sh,
        true,
        xa_air_l_dual_filter(
          al_map_keys(live),
          sh,
          true,
          xa_air_l_dual_filter(al_map_keys(esc), live, true, AlMap{})
        )
      ),
      xa_air_l_dual_filter(al_map_keys(outer), sh, nullptr, AlMap{})
    ),
    xa_air_l_dual_fp_cap(cmod),
    fn_sigs
  );
  const auto fs = xa_air_l_dual_demote_t2_tails(defs, fs0, xa_air_l_dual_t1_cap(cmod));
  const auto duals = xa_air_l_dual_chosen(al_map_keys(live), fs, AlMap{});
  const auto wctx = xa_air_l_dual_ctx(
    ctx,
    xa_air_l_dual_filter(al_map_keys(eu), duals, nullptr, AlMap{}),
    AlMap{},
    AlMap{}
  );
  const auto rdefs = xa_cwh_apply_defs(
    xa_air_l_cw_rewrite_defs(defs, wctx, al_tail(sr), cmod, tfn, nullptr),
    sqs,
    al_at_c<10>(ctx),
    nullptr
  );
  const auto win64_p = xa_tgt_win64_abi_p(xa_cmod_target_desc(cmod));
  const auto w13b_p = xa_air_w13b_mode_on_p(cmod);
  const auto cwm = al_if(((!al_is_null(cands0)) && al_truthy(w13b_p)), [&]() { return xa_air_w13b_cw_workers(defs, cands0, esc, duals, fs, win64_p, AlMap{}); }, [&]() { return AlMap{}; });
  const auto fs1 = al_if((al_len(duals) == int64_t{0}), [&]() { return fs; }, [&]() { return xa_air_l_dual_sigs_opts(al_map_keys(duals), fs, w13b_p); });
  const auto defs1 = al_if((al_len(duals) == int64_t{0}), [&]() { return rdefs; }, [&]() { return xa_air_l_dual_split(defs, rdefs, duals, cmod, nullptr); });
  const auto fs2 = al_if((al_len(cwm) == int64_t{0}), [&]() { return fs1; }, [&]() { return xa_air_w13b_cw_sigs(al_map_keys(cwm), cwm, fs1); });
  const auto defs2 = al_if((al_len(cwm) == int64_t{0}), [&]() { return defs1; }, [&]() { return xa_air_w13b_cw_rename_defs(defs1, cwm, nullptr); });
  return al_list(fs2, defs2);
}

/// Map of each string definition name of `defs` to the set of definitions its body tail-calls (xa-air-l-rcc-tails).
[[nodiscard]] AlVal xa_air_l_dual_tail_callees(auto defs, auto fn_sigs, auto acc) {
  if (al_is_null(defs)) {
    return acc;
  } else {
    const auto nm = al_nth(int64_t{0}, al_head(defs));
    return xa_air_l_dual_tail_callees(
      al_tail(defs),
      fn_sigs,
      [&]() -> AlVal {
        if (al_is_str(nm)) {
          return xa_sb_put(
            nm,
            xa_air_l_rcc_tails(
              xa_air_l_rcc_push_last(al_nth(int64_t{4}, al_head(defs)), nullptr),
              fn_sigs,
              AlMap{}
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

/// Set `seen` plus the names of worklist `ks` and, transitively, the definitions they tail-call (`tm`,
/// xa-air-l-dual-tail-callees).
[[nodiscard]] AlVal xa_air_l_dual_tail_reach(auto ks, auto tm, auto seen) {
  if (al_is_null(ks)) {
    return seen;
  } else if (al_truthy(xa_sb_has_p(al_head(ks), seen))) {
    return xa_air_l_dual_tail_reach(al_tail(ks), tm, seen);
  } else {
    const auto cs = xa_sb_get_val(al_head(ks), tm);
    return xa_air_l_dual_tail_reach(
      al_if(al_is_null(cs), [&]() { return al_tail(ks); }, [&]() { return xa_append_fast(al_map_keys(cs), al_tail(ks)); }),
      tm,
      xa_sb_put(al_head(ks), true, seen)
    );
  }
}

/// The names among `ks` that the representation table `fs` gives a raw parameter or return, as a set.
[[nodiscard]] AlVal xa_air_l_dual_chosen(auto ks, auto fs, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    return xa_air_l_dual_chosen(
      al_tail(ks),
      fs,
      al_if(al_is_null(xa_air_l_rcc_of(al_head(ks), fs)), [&]() { return acc; }, [&]() { return xa_sb_put(al_head(ks), true, acc); })
    );
  }
}

/// Signatures with each dual-entry function `nm` of `ks` boxed again, its slots 6..7 (`'dual W`) sending direct calls
/// to the worker `W`, which carries `nm`'s representation (marked `'w13b-worker` only when `w13b-p` is true).
[[nodiscard]] AlVal xa_air_l_dual_sigs_opts(auto ks, auto fs, auto w13b_p) {
  if (al_is_null(ks)) {
    return fs;
  } else {
    const auto nm = al_head(ks);
    const auto sig = xa_sb_get_val(nm, fs);
    const auto w = xa_air_l_dual_wname(nm);
    return xa_air_l_dual_sigs_opts(
      al_tail(ks),
      xa_sb_put(
        nm,
        al_list(
          al_nth(int64_t{0}, sig),
          al_nth(int64_t{1}, sig),
          al_nth(int64_t{2}, sig),
          al_nth(int64_t{3}, sig),
          al_nth(int64_t{4}, sig),
          nullptr,
          al_sym("dual"),
          w
        ),
        xa_sb_put(
          w,
          al_if(al_truthy(w13b_p), [&]() { return xa_air_w13b_mark_worker_sig(sig, al_sym("dual")); }, [&]() { return sig; }),
          fs
        )
      ),
      w13b_p
    );
  }
}

/// Definitions `rdefs` (rewritten from `defs`, in order) with each dual-entry function replaced by its wrapper and then
/// its worker, so the worker's code directly follows the wrapper's; the worker passes the shared W13-C guard-elision hook.
[[nodiscard]] AlVal xa_air_l_dual_split(auto defs, auto rdefs, auto duals, auto cmod, auto acc) {
  if (al_is_null(defs)) {
    return al_reverse(acc);
  } else {
    const auto d = al_head(defs);
    const auto nd = al_head(rdefs);
    return xa_air_l_dual_split(
      al_tail(defs),
      al_tail(rdefs),
      duals,
      cmod,
      al_if((al_is_str(al_nth(int64_t{0}, d)) && al_truthy(xa_sb_has_p(al_nth(int64_t{0}, d), duals))), [&]() { return al_cons(xa_air_l_worker_drop_guards(al_cons(xa_air_l_dual_wname(al_nth(int64_t{0}, d)), al_tail(nd))), al_cons(xa_air_l_dual_wrapper(d, cmod), acc)); }, [&]() { return al_cons(nd, acc); })
    );
  }
}

/// Boxed wrapper of dual-entry definition `d`: its parameters and scalar guards, its struct guards (field 12) around one
/// call of the worker, and no return guard (the worker's result is checked or proven; a raw one is boxed here).
[[nodiscard]] AlVal xa_air_l_dual_wrapper(auto d, auto cmod) {
  const auto call = al_list(al_cons(al_sym(xa_air_l_dual_wname(al_nth(int64_t{0}, d))), xa_air_l_dual_syms(al_nth(int64_t{9}, d), nullptr)));
  const auto sgi = al_if((xa_list_len(d) > int64_t{12}), [&]() { return al_nth(int64_t{12}, d); }, [&]() { return nullptr; });
  const auto body = [&]() -> AlVal {
    if (al_is_null(sgi)) {
      return call;
    } else {
      return xa_air_l_cw_rewrap_body(
        al_list(
          call,
          al_nth(int64_t{1}, sgi),
          al_nth(int64_t{2}, sgi),
          al_nth(int64_t{3}, sgi),
          al_nth(int64_t{4}, sgi)
        ),
        nullptr,
        cmod
      );
    }
  }();
  return xa_dws_def_keep(
    d,
    al_list(
      al_nth(int64_t{0}, d),
      al_nth(int64_t{1}, d),
      al_nth(int64_t{2}, d),
      al_nth(int64_t{3}, d),
      body,
      nullptr,
      al_nth(int64_t{6}, d),
      nullptr,
      al_nth(int64_t{8}, d),
      al_nth(int64_t{9}, d),
      nullptr,
      nullptr
    )
  );
}

/// Symbols of parameter names, in order.
[[nodiscard]] AlVal xa_air_l_dual_syms(auto names, auto acc) {
  if (al_is_null(names)) {
    return al_reverse(acc);
  } else {
    return xa_air_l_dual_syms(al_tail(names), al_cons(al_sym(al_head(names)), acc));
  }
}

/// Set of the definitions of `defs` whose result may be an existing object (class not empty): the least fixpoint of the
/// classes, so a cycle of definitions with fresh leaves stays fresh. When the fuel runs out every definition counts.
[[nodiscard]] AlVal xa_air_l_dual_shared_set(auto defs) {
  const auto dn = xa_air_l_dual_def_set(defs, AlMap{});
  const auto lk = xa_air_l_dual_leak_map(defs, dn, AlMap{});
  const auto cls = xa_air_l_dual_class_fix(
    defs,
    dn,
    lk,
    AlMap{},
    al_fx_add(al_fx_mul(int64_t{2}, xa_list_len(defs)), int64_t{4})
  );
  return xa_air_l_dual_filter(al_map_keys(cls), cls, true, AlMap{});
}

/// The definitions of `defs` whose classes those of the definitions named `ks` can depend on: those and, transitively,
/// every definition whose name occurs in their bodies.
[[nodiscard]] AlVal xa_air_l_dual_relevant(auto defs, auto ks) {
  const auto dm = xa_air_l_dual_body_map(defs, AlMap{});
  return xa_air_l_dual_keep_defs(defs, xa_air_l_dual_reach(ks, dm, AlMap{}), nullptr);
}

/// Map of each string definition name of `defs` to the list of its bodies (a name may be defined twice).
[[nodiscard]] AlVal xa_air_l_dual_body_map(auto defs, auto acc) {
  if (al_is_null(defs)) {
    return acc;
  } else if (al_is_str(al_nth(int64_t{0}, al_head(defs)))) {
    return xa_air_l_dual_body_map(
      al_tail(defs),
      xa_sb_put(
        al_nth(int64_t{0}, al_head(defs)),
        al_cons(al_nth(int64_t{4}, al_head(defs)), xa_sb_get_val(al_nth(int64_t{0}, al_head(defs)), acc)),
        acc
      )
    );
  } else {
    return xa_air_l_dual_body_map(al_tail(defs), acc);
  }
}

/// Set `seen` plus the names of worklist `ks` and, transitively, every definition name of `dm` in their bodies.
[[nodiscard]] AlVal xa_air_l_dual_reach(auto ks, auto dm, auto seen) {
  if (al_is_null(ks)) {
    return seen;
  } else if (al_truthy(xa_sb_has_p(al_head(ks), seen)) || (!(al_truthy(xa_sb_has_p(al_head(ks), dm))))) {
    return xa_air_l_dual_reach(al_tail(ks), dm, seen);
  } else {
    return xa_air_l_dual_reach(
      xa_air_l_dual_names_in(xa_sb_get_val(al_head(ks), dm), dm, seen, al_tail(ks)),
      dm,
      xa_sb_put(al_head(ks), true, seen)
    );
  }
}

/// Worklist `ks` plus each definition name of `dm` not yet `seen` that occurs anywhere in the forms of worklist `stk`.
[[nodiscard]] AlVal xa_air_l_dual_names_in(auto stk, auto dm, auto seen, auto ks) {
  if (al_is_null(stk)) {
    return ks;
  } else if (al_is_pair(al_head(stk))) {
    return xa_air_l_dual_names_in(xa_air_l_dual_push_all(al_head(stk), al_tail(stk)), dm, seen, ks);
  } else if (al_is_sym(al_head(stk)) && (!al_is_null(al_head(stk)))) {
    const auto n = al_str(al_head(stk));
    return xa_air_l_dual_names_in(
      al_tail(stk),
      dm,
      seen,
      al_if((al_truthy(xa_sb_has_p(n, dm)) && (!(al_truthy(xa_sb_has_p(n, seen))))), [&]() { return al_cons(n, ks); }, [&]() { return ks; })
    );
  } else {
    return xa_air_l_dual_names_in(al_tail(stk), dm, seen, ks);
  }
}

/// The definitions of `defs` named in set `keep`, in order.
[[nodiscard]] AlVal xa_air_l_dual_keep_defs(auto defs, auto keep, auto acc) {
  if (al_is_null(defs)) {
    return al_reverse(acc);
  } else if (al_is_str(al_nth(int64_t{0}, al_head(defs))) &&
    al_truthy(xa_sb_has_p(al_nth(int64_t{0}, al_head(defs)), keep))) {
    return xa_air_l_dual_keep_defs(al_tail(defs), keep, al_cons(al_head(defs), acc));
  } else {
    return xa_air_l_dual_keep_defs(al_tail(defs), keep, acc);
  }
}

/// Set of the string names of `defs`.
[[nodiscard]] AlVal xa_air_l_dual_def_set(auto defs, auto acc) {
  if (al_is_null(defs)) {
    return acc;
  } else if (al_is_str(al_nth(int64_t{0}, al_head(defs)))) {
    return xa_air_l_dual_def_set(
      al_tail(defs),
      xa_sb_put(al_nth(int64_t{0}, al_head(defs)), true, acc)
    );
  } else {
    return xa_air_l_dual_def_set(al_tail(defs), acc);
  }
}

/// Iterate xa-air-l-dual-class-round over `defs` (names `dn`, leaky parameters `lk`) until no class `cls` (name ->
/// non-empty index list or `'all`) grows.
[[nodiscard]] AlVal xa_air_l_dual_class_fix(auto defs, auto dn, auto lk, auto cls, auto fuel) {
  const auto r = xa_air_l_dual_class_round(defs, dn, lk, cls, nullptr);
  if (al_is_null(al_tail(r))) {
    return al_head(r);
  } else if (fuel <= int64_t{0}) {
    return xa_air_l_dual_all_map(al_map_keys(dn), AlMap{});
  } else {
    return xa_air_l_dual_class_fix(defs, dn, lk, al_head(r), al_fx_sub(fuel, int64_t{1}));
  }
}

/// Map of every name of `ks` to `'all`.
[[nodiscard]] AlVal xa_air_l_dual_all_map(auto ks, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    return xa_air_l_dual_all_map(al_tail(ks), xa_sb_put(al_head(ks), al_sym("all"), acc));
  }
}

/// One round: reclass each definition of `defs` from the classes `cls` (`'all` for one that binds an f64 builtin name,
/// which the use counts of xa-air-l-dual-clear-p would misread). Returns `(cls . changed)`.
[[nodiscard]] AlVal xa_air_l_dual_class_round(auto defs, auto dn, auto lk, auto cls, auto changed) {
  if (al_is_null(defs)) {
    return al_cons(cls, changed);
  } else {
    const auto d = al_head(defs);
    const auto nm = al_nth(int64_t{0}, d);
    const auto old = al_if(al_is_str(nm), [&]() { return xa_sb_get_val(nm, cls); }, [&]() { return nullptr; });
    const auto new_ = [&]() -> AlVal {
      if ((!al_is_str(nm)) || al_eq(old, al_sym("all"))) {
        return old;
      } else if ((!(al_equal(al_nth(int64_t{3}, d), int64_t{0}))) || al_truthy(xa_air_l_dual_shadow_p(d))) {
        return al_sym("all");
      } else {
        return xa_air_l_dual_unleaked(
          xa_air_l_dual_class_p(xa_air_l_dual_tail_items(d), dn, cls, old),
          xa_sb_get_val(nm, lk)
        );
      }
    }();
    const auto grew = (!(al_equal(new_, old)));
    return xa_air_l_dual_class_round(
      al_tail(defs),
      dn,
      lk,
      al_if(al_truthy(grew), [&]() { return xa_sb_put(nm, new_, cls); }, [&]() { return cls; }),
      al_or(changed, [&]() -> AlVal { return grew; })
    );
  }
}

/// Class `c`, or `'all` when it may hand back a parameter of `leaky` (indices, xa-air-l-dual-leak-map).
[[nodiscard]] AlVal xa_air_l_dual_unleaked(auto c, auto leaky) {
  if (al_is_pair(c) && al_truthy(xa_air_l_dual_any_ix_p(c, leaky))) {
    return al_sym("all");
  } else {
    return c;
  }
}

/// True when an index of list `xs` is in list `ys`.
[[nodiscard]] AlVal xa_air_l_dual_any_ix_p(auto xs, auto ys) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_truthy(xa_air_l_dual_has_ix_p(al_head(xs), ys))) {
    return true;
  } else {
    return xa_air_l_dual_any_ix_p(al_tail(xs), ys);
  }
}

/// Map of each string definition name of `defs` to the indices of the parameters its body may keep or pass on (a use
/// that is neither a tail result, an unboxed f64 operand nor an argument of a tail call of a definition of `dn`).
[[nodiscard]] AlVal xa_air_l_dual_leak_map(auto defs, auto dn, auto acc) {
  if (al_is_null(defs)) {
    return acc;
  } else {
    const auto d = al_head(defs);
    const auto nm = al_nth(int64_t{0}, d);
    return xa_air_l_dual_leak_map(
      al_tail(defs),
      dn,
      [&]() -> AlVal {
        if (al_is_str(nm)) {
          return xa_sb_put(
            nm,
            xa_air_l_dual_leaky(
              al_nth(int64_t{9}, d),
              al_if(al_is_pair(al_nth(int64_t{4}, d)), [&]() { return al_nth(int64_t{4}, d); }, [&]() { return nullptr; }),
              dn,
              int64_t{0},
              xa_sb_get_val(nm, acc)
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

/// Indices from `i` of the names of `names` with another use in the forms `body` (xa-air-l-dual-leak-map), onto `acc`.
[[nodiscard]] AlVal xa_air_l_dual_leaky(auto names, auto body, auto dn, auto i, auto acc) {
  if (!al_is_pair(names)) {
    return acc;
  } else {
    return xa_air_l_dual_leaky(
      al_tail(names),
      body,
      dn,
      al_fx_add(i, int64_t{1}),
      [&]() -> AlVal {
        if (al_is_str(al_head(names)) &&
          (!(xa_air_l_dual_occ(body, al_head(names), int64_t{0}) == al_fx_add(xa_air_l_dual_safe(body, al_head(names), dn, int64_t{0}), al_fx_add(xa_air_l_dual_tailc(xa_air_l_dual_push_last(body, nullptr), al_head(names), int64_t{0}), xa_air_l_dual_tailargs(
            xa_air_l_dual_push_last(body, nullptr),
            al_head(names),
            dn,
            int64_t{0}
          )))))) {
          return al_cons(i, acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Arguments that are the symbol named `n` of the calls of definitions of `dn` in the tail positions of worklist `stk`
/// that end the function (not a `cond` test or an `and`/`or` operand before the last), onto `acc`: such a call hands
/// the argument back only as its callee's class says.
[[nodiscard]] AlVal xa_air_l_dual_tailargs(auto stk, auto n, auto dn, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else {
    const auto e = al_head(stk);
    const auto rem = al_tail(stk);
    const auto h = al_if((al_is_pair(e) && al_is_sym(al_head(e)) && (!al_is_null(al_head(e)))), [&]() { return al_str(al_head(e)); }, [&]() { return ""; });
    const auto args = al_if(al_is_pair(e), [&]() { return al_tail(e); }, [&]() { return nullptr; });
    if (!al_is_pair(e)) {
      return xa_air_l_dual_tailargs(rem, n, dn, acc);
    } else if (al_equal(h, "if")) {
      return xa_air_l_dual_tailargs(
        xa_air_l_dual_push_all(
          al_if(al_is_pair(args), [&]() { return al_tail(args); }, [&]() { return nullptr; }),
          rem
        ),
        n,
        dn,
        acc
      );
    } else if (al_equal(h, "cond")) {
      return xa_air_l_dual_tailargs(xa_air_l_dual_body_lasts(args, rem), n, dn, acc);
    } else if (al_equal(h, "case")) {
      return xa_air_l_dual_tailargs(
        xa_air_l_dual_body_lasts(
          al_if(al_is_pair(args), [&]() { return al_tail(args); }, [&]() { return nullptr; }),
          rem
        ),
        n,
        dn,
        acc
      );
    } else if (al_equal(h, "progn") || al_equal(h, "and") || al_equal(h, "or")) {
      return xa_air_l_dual_tailargs(xa_air_l_dual_push_last(args, rem), n, dn, acc);
    } else if (al_equal(h, "when") || al_equal(h, "unless") || al_equal(h, "let") || al_equal(h, "let*")) {
      return xa_air_l_dual_tailargs(
        xa_air_l_dual_push_last(
          al_if(al_is_pair(args), [&]() { return al_tail(args); }, [&]() { return nullptr; }),
          rem
        ),
        n,
        dn,
        acc
      );
    } else if (al_equal(h, "mv-let") || al_equal(h, "bind")) {
      return xa_air_l_dual_tailargs(
        xa_air_l_dual_push_last(
          al_if((al_is_pair(args) && al_is_pair(al_tail(args))), [&]() { return al_tail(al_tail(args)); }, [&]() { return nullptr; }),
          rem
        ),
        n,
        dn,
        acc
      );
    } else if (al_truthy(xa_sb_has_p(h, dn))) {
      return xa_air_l_dual_tailargs(rem, n, dn, xa_air_l_dual_occ_args(args, n, acc));
    } else {
      return xa_air_l_dual_tailargs(rem, n, dn, acc);
    }
  }
}

/// Worklist `stk` plus the last form of each clause of `cls` that has a body (a test-only `cond` clause has none).
[[nodiscard]] AlVal xa_air_l_dual_body_lasts(auto cls, auto stk) {
  if (!al_is_pair(cls)) {
    return stk;
  } else if (al_is_pair(al_head(cls)) && al_is_pair(al_tail(al_head(cls)))) {
    return xa_air_l_dual_body_lasts(al_tail(cls), al_cons(al_head(al_reverse(al_head(cls))), stk));
  } else {
    return xa_air_l_dual_body_lasts(al_tail(cls), stk);
  }
}

/// Worklist `((form . bound))` of definition `d`: its last body form, with each parameter bound to `(index . guard)`.
[[nodiscard]] AlVal xa_air_l_dual_tail_items(auto d) {
  if (al_is_pair(al_nth(int64_t{4}, d))) {
    return al_list(
      al_cons(al_head(al_reverse(al_nth(int64_t{4}, d))), xa_air_l_dual_param_guards(
        al_nth(int64_t{9}, d),
        al_nth(int64_t{6}, d),
        int64_t{0},
        xa_air_l_dual_bind_names(al_nth(int64_t{1}, d), AlMap{})
      ))
    );
  } else {
    return nullptr;
  }
}

/// Map `acc` plus each parameter name of `names` (from index `i`) bound to `(i . guard)` (guard `t` when it has none).
[[nodiscard]] AlVal xa_air_l_dual_param_guards(auto names, auto gs, auto i, auto acc) {
  if (!al_is_pair(names)) {
    return acc;
  } else {
    return xa_air_l_dual_param_guards(
      al_tail(names),
      al_if(al_is_pair(gs), [&]() { return al_tail(gs); }, [&]() { return nullptr; }),
      al_fx_add(i, int64_t{1}),
      [&]() -> AlVal {
        if (al_is_str(al_head(names))) {
          return xa_sb_put(
            al_head(names),
            al_cons(i, al_if((al_is_pair(gs) && al_is_str(al_head(gs))), [&]() { return al_head(gs); }, [&]() { return true; })),
            acc
          );
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Map `acc` plus the binder names of `xs` (strings, symbols, `(name init)` or `((name type) init)` forms) bound to `t`.
[[nodiscard]] AlVal xa_air_l_dual_bind_names(auto xs, auto acc) {
  if (!al_is_pair(xs)) {
    return acc;
  } else {
    return xa_air_l_dual_bind_names(al_tail(xs), xa_air_l_dual_bind_one(al_head(xs), acc));
  }
}

/// Map `acc` plus the name binder `b` introduces.
[[nodiscard]] AlVal xa_air_l_dual_bind_one(auto b, auto acc) {
  if (al_is_str(b)) {
    return xa_sb_put(b, true, acc);
  } else if (al_is_sym(b) && (!al_is_null(b))) {
    return xa_sb_put(al_str(b), true, acc);
  } else if (al_is_pair(b)) {
    return xa_air_l_dual_bind_one(al_head(b), acc);
  } else {
    return acc;
  }
}

/// Class of the values the worklist `stk` of `(form . bound)` items may return, joined onto `acc` (an index list, or
/// `'all`), given the definition names `dn` and the classes `cls`; `bound` maps the names in scope (a parameter to
/// `(index . guard)`, a clear `let` local to `('let init . bound)` (xa-air-l-dual-let-binds), any other binder to `t`),
/// which also shadow call heads.
[[nodiscard]] AlVal xa_air_l_dual_class_p(auto stk, auto dn, auto cls, auto acc) {
  if (al_is_null(stk) || al_eq(acc, al_sym("all"))) {
    return acc;
  } else {
    const auto e = al_head(al_head(stk));
    const auto bd = al_tail(al_head(stk));
    const auto hd = al_if((al_is_pair(e) && al_is_sym(al_head(e)) && (!al_is_null(al_head(e)))), [&]() { return al_str(al_head(e)); }, [&]() { return nullptr; });
    const auto bn = al_if(al_is_null(hd), [&]() { return nullptr; }, [&]() { return xa_bi_name(hd); });
    if (al_is_int(e) || al_is_f64(e)) {
      return al_sym("all");
    } else if (al_is_sym(e)) {
      const auto v = al_if(al_is_null(e), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(al_str(e), bd); });
      if (al_is_pair(v) && al_is_int(al_head(v))) {
        return xa_air_l_dual_class_p(al_tail(stk), dn, cls, xa_air_l_dual_add_ix(al_head(v), acc));
      } else if (al_is_pair(v) && al_eq(al_head(v), al_sym("let"))) {
        return xa_air_l_dual_class_p(al_cons(al_tail(v), al_tail(stk)), dn, cls, acc);
      } else {
        return al_sym("all");
      }
    } else if (al_is_null(hd) || al_truthy(xa_sb_has_p(hd, bd))) {
      return al_sym("all");
    } else if (al_truthy(xa_sb_has_p(hd, dn))) {
      const auto c = xa_sb_get_val(hd, cls);
      if (al_eq(c, al_sym("all"))) {
        return al_sym("all");
      } else {
        return xa_air_l_dual_class_p(
          xa_air_l_dual_arg_items(c, al_tail(e), bd, al_tail(stk)),
          dn,
          cls,
          acc
        );
      }
    } else if (al_truthy(xa_air_l_dual_fresh_op_p(bn))) {
      return xa_air_l_dual_class_p(al_tail(stk), dn, cls, acc);
    } else if (al_equal(bn, "f64")) {
      return xa_air_l_dual_class_p(
        al_if(al_truthy(xa_air_l_dual_int_p(xa_air_l_nth_or_nil(e, int64_t{1}), bd, dn)), [&]() { return al_tail(stk); }, [&]() { return al_cons(al_cons(xa_air_l_nth_or_nil(e, int64_t{1}), bd), al_tail(stk)); }),
        dn,
        cls,
        acc
      );
    } else {
      const auto ks = xa_air_l_dual_tails(e, bn, bd, dn);
      if (al_eq(ks, al_sym("bad"))) {
        return al_sym("all");
      } else {
        return xa_air_l_dual_class_p(xa_append_fast(ks, al_tail(stk)), dn, cls, acc);
      }
    }
  }
}

/// Index list `acc` with `i` added.
[[nodiscard]] AlVal xa_air_l_dual_add_ix(auto i, auto acc) {
  if (al_truthy(xa_air_l_dual_has_ix_p(i, acc))) {
    return acc;
  } else {
    return al_cons(i, acc);
  }
}

/// True when index `i` is in list `xs`.
[[nodiscard]] AlVal xa_air_l_dual_has_ix_p(auto i, auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_head(xs) == i) {
    return true;
  } else {
    return xa_air_l_dual_has_ix_p(i, al_tail(xs));
  }
}

/// Worklist `stk` plus an item for each argument of `args` at an index of `ix` (a callee may hand those back).
[[nodiscard]] AlVal xa_air_l_dual_arg_items(auto ix, auto args, auto bd, auto stk) {
  if (al_is_null(ix)) {
    return stk;
  } else {
    return xa_air_l_dual_arg_items(
      al_tail(ix),
      args,
      bd,
      al_cons(al_cons(xa_air_l_nth_or_nil(args, al_head(ix)), bd), stk)
    );
  }
}

/// True for a builtin whose every result is a newly boxed float, or that never returns (`error`).
[[nodiscard]] AlVal xa_air_l_dual_fresh_op_p(auto bn) {
  return (al_is_str(bn) &&
    (al_equal(bn, "f64+") ||
      al_equal(bn, "f64-") ||
      al_equal(bn, "f64*") ||
      al_equal(bn, "f64/") ||
      al_equal(bn, "f64sqrt") ||
      al_equal(bn, "f64-floor") ||
      al_equal(bn, "f64-ceil") ||
      al_equal(bn, "f64-trunc") ||
      al_equal(bn, "f64-vec-ref") ||
      al_equal(bn, "f32-vec-ref") ||
      al_equal(bn, "f64-vec-dot") ||
      al_equal(bn, "f32-vec-dot") ||
      al_equal(bn, "f32-vec-dot-at") ||
      al_equal(bn, "f64-vec-sum") ||
      al_equal(bn, "f32-vec-sum") ||
      al_equal(bn, "ext-bytes-f32-dot-at") ||
      al_equal(bn, "ext-bytes-f32-l2-at") ||
      al_equal(bn, "__xa_raw_f64_ref") ||
      al_equal(bn, "bits->f64") ||
      al_equal(bn, "bytes-f64-at") ||
      al_equal(bn, "ffi-read-f64") ||
      al_equal(bn, "ffi-read-f32") ||
      al_equal(bn, "ffi-f64-dot-ptr") ||
      al_equal(bn, "error")));
}

/// True when `x` is never a float (so `(f64 x)` boxes a new one rather than returning `x`): an integer literal, a
/// parameter guarded as an integer, or a fixnum builtin call (no local or user definition `dn` of that name).
[[nodiscard]] AlVal xa_air_l_dual_int_p(auto x, auto bd, auto dn) {
  if (al_is_int(x)) {
    return true;
  } else if (al_is_sym(x)) {
    const auto v = al_if(al_is_null(x), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(al_str(x), bd); });
    return (al_is_pair(v) &&
      al_is_int(al_head(v)) &&
      (al_equal(al_tail(v), "i64") || al_equal(al_tail(v), "fix") || al_equal(al_tail(v), "int")));
  } else if (al_is_pair(x) &&
    al_is_sym(al_head(x)) &&
    (!al_is_null(al_head(x))) &&
    (!(al_truthy(xa_sb_has_p(al_str(al_head(x)), bd)))) &&
    (al_truthy(xa_bi_alias_p(al_str(al_head(x)))) ||
      (!(al_truthy(xa_sb_has_p(al_str(al_head(x)), dn)))))) {
    const auto h = xa_bi_name(al_str(al_head(x)));
    return (al_equal(h, "fx+") ||
      al_equal(h, "fx-") ||
      al_equal(h, "fx*") ||
      al_equal(h, "fx/") ||
      al_equal(h, "fxmod") ||
      al_equal(h, "len"));
  } else {
    return nullptr;
  }
}

/// Worklist items for the values form `e` (builtin head name `bn`, bound names `bd`, definition names `dn`) may return,
/// or `'bad` for a form this walk does not follow.
[[nodiscard]] AlVal xa_air_l_dual_tails(auto e, auto bn, auto bd, auto dn) {
  if (al_equal(bn, "if")) {
    if (xa_list_len(e) == int64_t{4}) {
      return al_list(al_cons(al_nth(int64_t{2}, e), bd), al_cons(al_nth(int64_t{3}, e), bd));
    } else {
      return al_sym("bad");
    }
  } else if (al_equal(bn, "cond")) {
    return xa_air_l_dual_clause_tails(al_tail(e), bd, true, nullptr);
  } else if (al_equal(bn, "case")) {
    return xa_air_l_dual_clause_tails(
      al_if(al_is_pair(al_tail(e)), [&]() { return al_tail(al_tail(e)); }, [&]() { return nullptr; }),
      bd,
      nullptr,
      nullptr
    );
  } else if (al_equal(bn, "progn")) {
    return xa_air_l_dual_last(al_tail(e), bd);
  } else if (al_equal(bn, "when") || al_equal(bn, "unless")) {
    return xa_air_l_dual_last(
      al_if(al_is_pair(al_tail(e)), [&]() { return al_tail(al_tail(e)); }, [&]() { return nullptr; }),
      bd
    );
  } else if (al_equal(bn, "let") || al_equal(bn, "let*")) {
    const auto body = al_if(al_is_pair(al_tail(e)), [&]() { return al_tail(al_tail(e)); }, [&]() { return nullptr; });
    return xa_air_l_dual_last(
      body,
      xa_air_l_dual_let_binds(al_nth(int64_t{1}, e), body, al_equal(bn, "let*"), bd, bd, dn)
    );
  } else if (al_equal(bn, "mv-let") || al_equal(bn, "bind")) {
    return xa_air_l_dual_last(
      al_if((xa_list_len(e) >= int64_t{3}), [&]() { return al_tail(al_tail(al_tail(e))); }, [&]() { return nullptr; }),
      xa_air_l_dual_bind_names(al_nth(int64_t{1}, e), bd)
    );
  } else if (al_equal(bn, "and") || al_equal(bn, "or")) {
    return xa_air_l_dual_items(al_tail(e), bd, nullptr);
  } else if (al_equal(bn, "->>")) {
    if (!al_is_pair(al_tail(e))) {
      return al_sym("bad");
    } else if (al_is_null(al_tail(al_tail(e)))) {
      return al_list(al_cons(al_nth(int64_t{1}, e), bd));
    } else {
      const auto s = al_head(al_reverse(e));
      return al_list(al_cons(al_if(al_is_sym(s), [&]() { return al_list(s); }, [&]() { return s; }), bd));
    }
  } else {
    return al_sym("bad");
  }
}

/// Items for the last forms of `cond` (`test-p`: a clause without a body yields its test) or `case` clauses `cls`.
[[nodiscard]] AlVal xa_air_l_dual_clause_tails(auto cls, auto bd, auto test_p, auto acc) {
  if (al_is_null(cls)) {
    return acc;
  } else if ((!al_is_pair(al_head(cls))) ||
    ((!al_truthy(test_p)) && (!al_is_pair(al_tail(al_head(cls)))))) {
    return al_sym("bad");
  } else {
    return xa_air_l_dual_clause_tails(
      al_tail(cls),
      bd,
      test_p,
      al_cons(al_cons(al_head(al_reverse(al_head(cls))), bd), acc)
    );
  }
}

/// One item for the last form of body `forms`, or `'bad` when it is empty.
[[nodiscard]] AlVal xa_air_l_dual_last(auto forms, auto bd) {
  if (al_is_pair(forms)) {
    return al_list(al_cons(al_head(al_reverse(forms)), bd));
  } else {
    return al_sym("bad");
  }
}

/// Items for every form of `xs` (each operand of `and`/`or` may be its value).
[[nodiscard]] AlVal xa_air_l_dual_items(auto xs, auto bd, auto acc) {
  if (al_is_pair(xs)) {
    return xa_air_l_dual_items(al_tail(xs), bd, al_cons(al_cons(al_head(xs), bd), acc));
  } else {
    return acc;
  }
}

/// Bound map for the body `body` of a `let` (or, with `star`, a `let*`) with binders `bs`, extending `bd` (`bd0` is the
/// map outside the form): a binder clear in its scope (xa-air-l-dual-clear-p) maps to `('let init . bound)`, so a
/// result through it is its initial form's, any other to `t`.
[[nodiscard]] AlVal xa_air_l_dual_let_binds(auto bs, auto body, auto star, auto bd0, auto bd, auto dn) {
  if (!al_is_pair(bs)) {
    return bd;
  } else {
    const auto b = al_head(bs);
    const auto n = xa_air_l_dual_binder_name(b);
    const auto v = [&]() -> AlVal {
      if (al_is_str(n) &&
        al_is_pair(b) &&
        al_is_pair(al_tail(b)) &&
        al_is_null(al_tail(al_tail(b))) &&
        al_truthy(xa_air_l_dual_clear_p(n, xa_append_fast(al_tail(bs), body), body, dn))) {
        return al_cons(al_sym("let"), al_cons(al_nth(int64_t{1}, b), al_if(al_truthy(star), [&]() { return bd; }, [&]() { return bd0; })));
      } else {
        return true;
      }
    }();
    return xa_air_l_dual_let_binds(
      al_tail(bs),
      body,
      star,
      bd0,
      al_if(al_is_str(n), [&]() { return xa_sb_put(n, v, bd); }, [&]() { return bd; }),
      dn
    );
  }
}

/// Name a binder (`name`, `(name init)` or `((name type) init)`) introduces, or nil.
[[nodiscard]] AlVal xa_air_l_dual_binder_name(auto b) {
  if (al_is_str(b)) {
    return b;
  } else if (al_is_sym(b) && (!al_is_null(b))) {
    return al_str(b);
  } else if (al_is_pair(b)) {
    return xa_air_l_dual_binder_name(al_head(b));
  } else {
    return nullptr;
  }
}

/// True when every occurrence of the variable named `n` in the forms `scope` (the later binders and the body) is a
/// tail result of `body` or a direct operand of an unboxed f64 builtin, so its object can leave only as the result. Any
/// other use, a rebinding included, counts against it.
[[nodiscard]] AlVal xa_air_l_dual_clear_p(auto n, auto scope, auto body, auto dn) {
  return (xa_air_l_dual_occ(scope, n, int64_t{0}) == al_fx_add(xa_air_l_dual_safe(scope, n, dn, int64_t{0}), xa_air_l_dual_tailc(xa_air_l_dual_push_last(body, nullptr), n, int64_t{0})));
}

/// Occurrences of the symbol named `n` anywhere in the forms of worklist `stk`, onto `acc`.
[[nodiscard]] AlVal xa_air_l_dual_occ(auto stk, auto n, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else if (al_is_pair(al_head(stk))) {
    return xa_air_l_dual_occ(xa_air_l_dual_push_all(al_head(stk), al_tail(stk)), n, acc);
  } else if (al_truthy(xa_air_l_dual_sym_is_p(al_head(stk), n))) {
    return xa_air_l_dual_occ(al_tail(stk), n, al_fx_add(acc, int64_t{1}));
  } else {
    return xa_air_l_dual_occ(al_tail(stk), n, acc);
  }
}

/// Occurrences of the symbol named `n` in the forms of worklist `stk` as a direct operand of an f64 builtin that the
/// unboxed convention consumes unboxed (xa-air-l-rcc-f64-op-class) and that neither keeps nor returns it.
[[nodiscard]] AlVal xa_air_l_dual_safe(auto stk, auto n, auto dn, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else if (!al_is_pair(al_head(stk))) {
    return xa_air_l_dual_safe(al_tail(stk), n, dn, acc);
  } else {
    const auto e = al_head(stk);
    const auto hd = al_if((al_is_sym(al_head(e)) && (!al_is_null(al_head(e)))), [&]() { return al_str(al_head(e)); }, [&]() { return nullptr; });
    const auto k = [&]() -> AlVal {
      if (al_is_str(hd) &&
        (!(al_truthy(xa_sb_has_p(hd, dn)))) &&
        (xa_air_l_rcc_f64_op_class(xa_bi_name(hd), nullptr) > int64_t{0})) {
        return xa_air_l_dual_occ_args(al_tail(e), n, int64_t{0});
      } else {
        return int64_t{0};
      }
    }();
    return xa_air_l_dual_safe(xa_air_l_dual_push_all(e, al_tail(stk)), n, dn, al_fx_add(acc, k));
  }
}

/// Elements of `xs` that are the symbol named `n`, onto `acc`.
[[nodiscard]] AlVal xa_air_l_dual_occ_args(auto xs, auto n, auto acc) {
  if (!al_is_pair(xs)) {
    return acc;
  } else {
    return xa_air_l_dual_occ_args(
      al_tail(xs),
      n,
      al_if(al_truthy(xa_air_l_dual_sym_is_p(al_head(xs), n)), [&]() { return al_fx_add(acc, int64_t{1}); }, [&]() { return acc; })
    );
  }
}

/// True when `x` is the symbol named `n`.
[[nodiscard]] AlVal xa_air_l_dual_sym_is_p(auto x, auto n) {
  return (al_is_sym(x) && (!al_is_null(x)) && al_equal(al_str(x), n));
}

/// Tail results of the forms of worklist `stk` that are the symbol named `n`, onto `acc` (the tail positions of
/// xa-air-l-dual-tails).
[[nodiscard]] AlVal xa_air_l_dual_tailc(auto stk, auto n, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else {
    const auto e = al_head(stk);
    const auto rem = al_tail(stk);
    const auto h = al_if((al_is_pair(e) && al_is_sym(al_head(e)) && (!al_is_null(al_head(e)))), [&]() { return al_str(al_head(e)); }, [&]() { return ""; });
    const auto args = al_if(al_is_pair(e), [&]() { return al_tail(e); }, [&]() { return nullptr; });
    if (!al_is_pair(e)) {
      return xa_air_l_dual_tailc(
        rem,
        n,
        al_if(al_truthy(xa_air_l_dual_sym_is_p(e, n)), [&]() { return al_fx_add(acc, int64_t{1}); }, [&]() { return acc; })
      );
    } else if (al_equal(h, "if")) {
      return xa_air_l_dual_tailc(
        xa_air_l_dual_push_all(
          al_if(al_is_pair(args), [&]() { return al_tail(args); }, [&]() { return nullptr; }),
          rem
        ),
        n,
        acc
      );
    } else if (al_equal(h, "cond")) {
      return xa_air_l_dual_tailc(xa_air_l_dual_clause_lasts(args, rem), n, acc);
    } else if (al_equal(h, "case")) {
      return xa_air_l_dual_tailc(
        xa_air_l_dual_clause_lasts(
          al_if(al_is_pair(args), [&]() { return al_tail(args); }, [&]() { return nullptr; }),
          rem
        ),
        n,
        acc
      );
    } else if (al_equal(h, "progn")) {
      return xa_air_l_dual_tailc(xa_air_l_dual_push_last(args, rem), n, acc);
    } else if (al_equal(h, "when") || al_equal(h, "unless") || al_equal(h, "let") || al_equal(h, "let*")) {
      return xa_air_l_dual_tailc(
        xa_air_l_dual_push_last(
          al_if(al_is_pair(args), [&]() { return al_tail(args); }, [&]() { return nullptr; }),
          rem
        ),
        n,
        acc
      );
    } else if (al_equal(h, "mv-let") || al_equal(h, "bind")) {
      return xa_air_l_dual_tailc(
        xa_air_l_dual_push_last(
          al_if((al_is_pair(args) && al_is_pair(al_tail(args))), [&]() { return al_tail(al_tail(args)); }, [&]() { return nullptr; }),
          rem
        ),
        n,
        acc
      );
    } else if (al_equal(h, "and") || al_equal(h, "or")) {
      return xa_air_l_dual_tailc(xa_air_l_dual_push_all(args, rem), n, acc);
    } else if (al_equal(h, "->>") && al_is_pair(args) && al_is_null(al_tail(args))) {
      return xa_air_l_dual_tailc(al_cons(al_head(args), rem), n, acc);
    } else {
      return xa_air_l_dual_tailc(rem, n, acc);
    }
  }
}

/// Worklist `stk` plus the last form of each clause of `cls` (its test when it has no body).
[[nodiscard]] AlVal xa_air_l_dual_clause_lasts(auto cls, auto stk) {
  if (!al_is_pair(cls)) {
    return stk;
  } else if (al_is_pair(al_head(cls))) {
    return xa_air_l_dual_clause_lasts(
      al_tail(cls),
      al_cons(al_head(al_reverse(al_head(cls))), stk)
    );
  } else {
    return xa_air_l_dual_clause_lasts(al_tail(cls), stk);
  }
}

/// Worklist `stk` plus the last form of `forms`.
[[nodiscard]] AlVal xa_air_l_dual_push_last(auto forms, auto stk) {
  if (al_is_pair(forms)) {
    return al_cons(al_head(al_reverse(forms)), stk);
  } else {
    return stk;
  }
}

/// Raw `f64` parameter budget for dual-entry analysis: 6 on Win64, 32 (Tier 1 + Tier 2) when W13-B is active, else 8.
[[nodiscard]] AlVal xa_air_l_dual_fp_cap(auto cmod) {
  if (al_truthy(xa_tgt_win64_abi_p(xa_cmod_target_desc(cmod)))) {
    return int64_t{6};
  } else if (al_truthy(xa_air_w13b_mode_on_p(cmod))) {
    return int64_t{32};
  } else {
    return int64_t{8};
  }
}

/// Tier-1 FP register ceiling (non-self tailcalls demote Tier-2 callees to this limit): 6 Win64, 16 AArch64, 15 SysV.
[[nodiscard]] AlVal xa_air_l_dual_t1_cap(auto cmod) {
  const auto td = xa_cmod_target_desc(cmod);
  if (al_truthy(xa_tgt_win64_abi_p(td))) {
    return int64_t{6};
  } else if ((!al_is_null(td)) && al_truthy(xa_tgt_a64_p(td))) {
    return int64_t{16};
  } else {
    return int64_t{15};
  }
}

/// Collect `!map` of definitions whose `rcc` carries more than `t1-cap` raw `f64` parameters.
// local
// !unique: acc: !map, -> !map
[[nodiscard]] AlMap xa_air_l_dual_t2_cands(auto defs, auto fs, int64_t t1_cap, AlMap acc) {
  if (al_is_null(defs)) {
    return acc;
  } else {
    const auto nm = al_nth(int64_t{0}, al_head(defs));
    const auto rcc = al_if(al_is_str(nm), [&]() { return xa_air_l_rcc_of(nm, fs); }, [&]() { return nullptr; });
    return xa_air_l_dual_t2_cands(
      al_tail(defs),
      fs,
      t1_cap,
      [&]() -> AlVal {
        if (al_is_pair(rcc) &&
          al_is_pair(al_head(rcc)) &&
          (xa_air_l_dual_count_f64(al_head(rcc), int64_t{0}) > t1_cap)) {
          return al_put(acc, nm, true);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Build per-function `!map` from `defs` and `sqs` (`fname -> (or sq t)`) so `xa-air-l-lower-def` skips re-scanning `body`.
// !unique: acc: !map, -> !map
[[nodiscard]] AlMap xa_air_l_cw_setq_map(auto defs, auto sqs, AlMap acc) {
  if (al_is_null(defs) || al_is_null(sqs)) {
    return acc;
  } else {
    const auto nm = al_nth(int64_t{0}, al_head(defs));
    const auto sq = al_head(sqs);
    return xa_air_l_cw_setq_map(
      al_tail(defs),
      al_tail(sqs),
      al_if(al_is_str(nm), [&]() { return al_put(acc, nm, al_if(al_is_null(sq), [&]() { return true; }, [&]() { return sq; })); }, [&]() { return acc; })
    );
  }
}

/// Push pair elements of a (possibly improper) list onto a worklist, skipping atoms with zero allocation.
[[nodiscard]] AlVal xa_air_l_rcc_push_items(auto e, auto stk) {
  if (al_is_pair(e)) {
    return xa_air_l_rcc_push_items(
      al_tail(e),
      al_if(al_is_pair(al_head(e)), [&]() { return al_cons(al_head(e), stk); }, [&]() { return stk; })
    );
  } else {
    return stk;
  }
}

/// Possibly-tail positions of an expression list body: push its last proper element without reversing.
[[nodiscard]] AlVal xa_air_l_rcc_push_last(auto body, auto stk) {
  if (!al_is_pair(body)) {
    return stk;
  } else if (al_is_pair(al_tail(body))) {
    return xa_air_l_rcc_push_last(al_tail(body), stk);
  } else {
    return al_cons(al_head(body), stk);
  }
}

/// Demote Tier-2 (`> t1-cap`) raw `f64` parameters on any callee reached by a non-self tail call in `defs`.
[[nodiscard]] AlVal xa_air_l_dual_demote_t2_tails(auto defs, auto fs, auto t1_cap) {
  const auto cands = xa_air_l_dual_t2_cands(defs, fs, al_narrow<int64_t>(t1_cap), {});
  if (al_len(cands) == int64_t{0}) {
    return fs;
  } else {
    const auto tmap = xa_air_l_rcc_tail_map(defs, cands, nullptr, AlMap{});
    const auto ks = al_map_keys(tmap);
    return xa_air_l_dual_demote_t2_loop(ks, tmap, t1_cap, fs);
  }
}

/// Helper loop for xa-air-l-dual-demote-t2-tails: cap raw `f64` params of non-self tail-called callees at `t1-cap`.
[[nodiscard]] AlVal xa_air_l_dual_demote_t2_loop(auto ks, auto tmap, auto t1_cap, auto fs) {
  if (al_is_null(ks)) {
    return fs;
  } else {
    const auto nm = al_head(ks);
    const auto callers = xa_sb_get_val(nm, tmap);
    const auto non_self = al_and(
      (!al_is_null(callers)),
      [&]() -> AlVal {
        return xa_air_l_dual_has_other_key_p(al_map_keys(callers), nm);
      }
    );
    const auto rcc = al_if(al_truthy(non_self), [&]() { return xa_air_l_rcc_of(nm, fs); }, [&]() { return nullptr; });
    if (al_is_pair(rcc) &&
      al_is_pair(al_head(rcc)) &&
      (xa_air_l_dual_count_f64(al_head(rcc), int64_t{0}) > t1_cap)) {
      const auto sig = xa_sb_get_val(nm, fs);
      const auto nptys = xa_air_l_rcc_cap_ptys(al_head(rcc), t1_cap, nullptr);
      const auto nrcc = al_cons(nptys, al_tail(rcc));
      const auto nsig = al_list(
        al_nth(int64_t{0}, sig),
        al_nth(int64_t{1}, sig),
        al_nth(int64_t{2}, sig),
        al_nth(int64_t{3}, sig),
        al_nth(int64_t{4}, sig),
        nrcc
      );
      return xa_air_l_dual_demote_t2_loop(al_tail(ks), tmap, t1_cap, xa_sb_put(nm, nsig, fs));
    } else {
      return xa_air_l_dual_demote_t2_loop(al_tail(ks), tmap, t1_cap, fs);
    }
  }
}

/// True when list `ks` contains a name other than `self`.
[[nodiscard]] AlVal xa_air_l_dual_has_other_key_p(auto ks, auto self) {
  if (al_is_null(ks)) {
    return nullptr;
  } else if (!(al_equal(al_head(ks), self))) {
    return true;
  } else {
    return xa_air_l_dual_has_other_key_p(al_tail(ks), self);
  }
}

/// Count `"f64"` entries in representation list `ptys`.
[[nodiscard]] AlVal xa_air_l_dual_count_f64(auto ptys, auto acc) {
  if (al_is_null(ptys)) {
    return acc;
  } else if (al_equal(al_head(ptys), "f64")) {
    return xa_air_l_dual_count_f64(al_tail(ptys), al_fx_add(acc, int64_t{1}));
  } else {
    return xa_air_l_dual_count_f64(al_tail(ptys), acc);
  }
}

/// Audited cold-block noreturn error routines eligible for B3 box-at-sink (never store or return their argument).
[[nodiscard]] AlVal xa_air_dual_b3_sinks() {
  return al_list(
    "rt_err_expects",
    "rt_err_len_type",
    "rt_err_i64_val",
    "rt_err_type",
    "rt_err_not_num",
    "rt_err_not_str",
    "rt_err_not_vec",
    "rt_err_pair",
    "rt_err_arity",
    "rt_err_notfn",
    "rt_err_i64raw_ovf"
  );
}

/// True when `name` is in the audited B3 cold-sink table.
[[nodiscard]] AlVal xa_air_dual_b3_sink_p(auto name) {
  return xa_air_dual_str_mem_p(name, xa_air_dual_b3_sinks());
}

/// True when string `s` appears in string list `xs`.
[[nodiscard]] AlVal xa_air_dual_str_mem_p(auto s, auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_equal(s, al_head(xs))) {
    return true;
  } else {
    return xa_air_dual_str_mem_p(s, al_tail(xs));
  }
}

/// True when single convention atom `x` (symbol or string) equals `tag`.
[[nodiscard]] AlVal xa_air_int_conv_atom_p(auto x, auto tag) {
  if (al_is_sym(x)) {
    return al_equal(al_str(x), tag);
  } else if (al_is_str(x)) {
    return al_equal(x, tag);
  } else {
    return nullptr;
  }
}

/// True when convention descriptor `conv` (symbol, string, or list of them) includes `tag`.
[[nodiscard]] AlVal xa_air_int_conv_has_p(auto conv, auto tag) {
  if (al_is_null(conv)) {
    return nullptr;
  } else if (al_is_pair(conv)) {
    if (al_truthy(xa_air_int_conv_atom_p(al_head(conv), tag))) {
      return true;
    } else {
      return xa_air_int_conv_has_p(al_tail(conv), tag);
    }
  } else {
    return xa_air_int_conv_atom_p(conv, tag);
  }
}

/// True when RA target `target` is AArch64.
[[nodiscard]] AlVal xa_air_int_a64_p(auto target) {
  return (al_is_vec(target) && al_equal(xa_air_ra_tgt_name(target), "aarch64"));
}

/// True when RA target `target` is Windows x64 (`xmm0..xmm5` only).
[[nodiscard]] AlVal xa_air_int_win64_p(auto target) {
  return (al_is_vec(target) &&
    al_equal(xa_air_ra_tgt_name(target), "x86-64") &&
    (xa_list_len(xa_air_ra_tgt_fp(target)) <= int64_t{6}));
}

/// True when any representation in `reps` is SIMD (disqualifies scalar `raw-f64-v2` layout).
[[nodiscard]] AlVal xa_air_int_has_simd_p(auto reps) {
  if (al_is_null(reps)) {
    return nullptr;
  } else if (al_eq(xa_air_ra_rep_kind(xa_air_ra_norm_rep(al_head(reps))), al_sym("simd"))) {
    return true;
  } else {
    return xa_air_int_has_simd_p(al_tail(reps));
  }
}

/// GPR argument registers the direct conventions fill before TC `extra-args` (8 on AArch64, 6 on x86-64).
[[nodiscard]] AlVal xa_air_int_gpr_arg_count(auto target) {
  if (al_truthy(xa_air_int_a64_p(target))) {
    return int64_t{8};
  } else {
    return int64_t{6};
  }
}

/// FP argument registers the legacy conventions fill before TC `extra-args`: the first 8 FP registers of `target`, or
/// all of them when it has fewer (6 on Win64).
[[nodiscard]] AlVal xa_air_int_fp_arg_count(auto target) {
  const auto n = xa_list_len(xa_air_ra_tgt_fp(target));
  if (n < int64_t{8}) {
    return n;
  } else {
    return int64_t{8};
  }
}

/// FP argument register count under `raw-f64-v2`: 16 on AArch64 (`d0..d7, d16..d23`), 15 on x86-64 SysV
/// (`xmm0..xmm14`), 6 on Win64.
[[nodiscard]] AlVal xa_air_int_fp_v2_count(auto target) {
  if (al_truthy(xa_air_int_win64_p(target))) {
    return int64_t{6};
  } else if (al_truthy(xa_air_int_a64_p(target))) {
    return int64_t{16};
  } else {
    const auto n = xa_list_len(xa_air_ra_tgt_fp(target));
    if (n < int64_t{15}) {
      return n;
    } else {
      return int64_t{15};
    }
  }
}

/// Argument entries `(gpr I)`, `(fp REG)` or `(extra E RK)` of the ordered reps `reps` under legacy conventions.
[[nodiscard]] AlVal xa_air_int_arg_entries(auto reps, auto target, auto gidx, auto fidx, auto eidx, auto acc) {
  if (al_is_null(reps)) {
    return acc;
  } else {
    const auto rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(al_head(reps)));
    const auto fp_p = (al_eq(rk, al_sym("fp")) || al_eq(rk, al_sym("simd")));
    if (al_truthy(fp_p) && (fidx < xa_air_int_fp_arg_count(target))) {
      return xa_air_int_arg_entries(
        al_tail(reps),
        target,
        gidx,
        al_fx_add(fidx, int64_t{1}),
        eidx,
        al_cons(al_list(al_sym("fp"), al_nth(fidx, xa_air_ra_tgt_fp(target))), acc)
      );
    } else if (al_truthy(fp_p)) {
      return xa_air_int_arg_entries(
        al_tail(reps),
        target,
        gidx,
        al_fx_add(fidx, int64_t{1}),
        al_fx_add(eidx, (al_eq(rk, al_sym("simd")) ? int64_t{2} : int64_t{1})),
        al_cons(al_list(al_sym("extra"), eidx, rk), acc)
      );
    } else if (gidx < xa_air_int_gpr_arg_count(target)) {
      return xa_air_int_arg_entries(
        al_tail(reps),
        target,
        al_fx_add(gidx, int64_t{1}),
        fidx,
        eidx,
        al_cons(al_list(al_sym("gpr"), gidx), acc)
      );
    } else {
      return xa_air_int_arg_entries(
        al_tail(reps),
        target,
        al_fx_add(gidx, int64_t{1}),
        fidx,
        al_fx_add(eidx, int64_t{1}),
        al_cons(al_list(al_sym("extra"), eidx, al_sym("gpr")), acc)
      );
    }
  }
}

/// Argument entries under `raw-f64-v2`: Tier-1 FP regs up to `fcap`, Tier-2 `(tier2 J)` for `fcap..31`, `(boxed)` >= 32.
[[nodiscard]] AlVal xa_air_int_arg_entries_v2(auto reps, auto target, auto fcap, auto gcap, auto gidx, auto fidx, auto t2idx, auto eidx, auto acc) {
  if (al_is_null(reps)) {
    return al_cons(acc, t2idx);
  } else {
    const auto rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(al_head(reps)));
    const auto fp_p = al_eq(rk, al_sym("fp"));
    if (al_truthy(fp_p) && (fidx < fcap)) {
      return xa_air_int_arg_entries_v2(
        al_tail(reps),
        target,
        fcap,
        gcap,
        gidx,
        al_fx_add(fidx, int64_t{1}),
        t2idx,
        eidx,
        al_cons(al_list(al_sym("fp"), al_nth(fidx, xa_air_ra_tgt_fp(target))), acc)
      );
    } else if (al_truthy(fp_p) && (fidx < int64_t{32})) {
      return xa_air_int_arg_entries_v2(
        al_tail(reps),
        target,
        fcap,
        gcap,
        gidx,
        al_fx_add(fidx, int64_t{1}),
        al_fx_add(t2idx, int64_t{1}),
        eidx,
        al_cons(al_list(al_sym("tier2"), t2idx), acc)
      );
    } else if (al_truthy(fp_p)) {
      return xa_air_int_arg_entries_v2(
        al_tail(reps),
        target,
        fcap,
        gcap,
        gidx,
        al_fx_add(fidx, int64_t{1}),
        t2idx,
        eidx,
        al_cons(al_list(al_sym("boxed")), acc)
      );
    } else if (gidx < gcap) {
      return xa_air_int_arg_entries_v2(
        al_tail(reps),
        target,
        fcap,
        gcap,
        al_fx_add(gidx, int64_t{1}),
        fidx,
        t2idx,
        eidx,
        al_cons(al_list(al_sym("gpr"), gidx), acc)
      );
    } else {
      return xa_air_int_arg_entries_v2(
        al_tail(reps),
        target,
        fcap,
        gcap,
        al_fx_add(gidx, int64_t{1}),
        fidx,
        t2idx,
        al_fx_add(eidx, int64_t{1}),
        al_cons(al_list(al_sym("extra"), eidx, al_sym("gpr")), acc)
      );
    }
  }
}

/// Result entries `(gpr R)`, `(fp REG)`, `(mv-root K)` or overflow markers of ordered result reps `reps`.
[[nodiscard]] AlVal xa_air_int_ret_entries_ex(auto reps, auto target, auto raw_mv_p, auto fret_cap, auto gidx, auto fidx, auto acc) {
  if (al_is_null(reps)) {
    return acc;
  } else {
    const auto rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(al_head(reps)));
    const auto fp_p = (al_eq(rk, al_sym("fp")) || al_eq(rk, al_sym("simd")));
    const auto trets = xa_air_ra_tgt_rets(target);
    if (al_truthy(fp_p)) {
      return xa_air_int_ret_entries_ex(
        al_tail(reps),
        target,
        raw_mv_p,
        fret_cap,
        gidx,
        al_fx_add(fidx, int64_t{1}),
        al_cons(al_if((fidx < fret_cap), [&]() { return al_list(al_sym("fp"), al_nth(fidx, xa_air_ra_tgt_fp(target))); }, [&]() { return al_list(al_sym("fp-overflow"), fidx); }), acc)
      );
    } else if (gidx < xa_list_len(trets)) {
      return xa_air_int_ret_entries_ex(
        al_tail(reps),
        target,
        raw_mv_p,
        fret_cap,
        al_fx_add(gidx, int64_t{1}),
        fidx,
        al_cons(al_list(al_sym("gpr"), al_nth(gidx, trets)), acc)
      );
    } else if (al_truthy(raw_mv_p)) {
      return xa_air_int_ret_entries_ex(
        al_tail(reps),
        target,
        raw_mv_p,
        fret_cap,
        al_fx_add(gidx, int64_t{1}),
        fidx,
        al_cons(al_list(al_sym("gpr-overflow"), gidx), acc)
      );
    } else {
      return xa_air_int_ret_entries_ex(
        al_tail(reps),
        target,
        raw_mv_p,
        fret_cap,
        al_fx_add(gidx, int64_t{1}),
        fidx,
        al_cons(al_list(al_sym("mv-root"), al_fx_sub(gidx, xa_list_len(trets))), acc)
      );
    }
  }
}

/// Legacy wrapper for xa-air-int-ret-entries-ex.
[[nodiscard]] AlVal xa_air_int_ret_entries(auto reps, auto target, auto gidx, auto fidx, auto acc) {
  return xa_air_int_ret_entries_ex(
    reps,
    target,
    nullptr,
    xa_air_int_fp_arg_count(target),
    gidx,
    fidx,
    acc
  );
}

/// Layout `(args-vec rets-vec (n-fp-reg m-tier2 n-fp-ret))` of a signature under convention `conv` (`legacy`,
/// `raw-f64-v2`, `raw-mv`, or a list of conventions). SIMD params or Win64 keep legacy argument layout.
[[nodiscard]] AlVal xa_air_int_arg_layout(auto target, auto conv, auto preps, auto rreps) {
  const auto v2_req = xa_air_int_conv_has_p(conv, "raw-f64-v2");
  const auto v2_p = al_and(
    v2_req,
    [&]() -> AlVal {
      return ((!al_truthy(xa_air_int_win64_p(target))) && (!al_truthy(xa_air_int_has_simd_p(preps))));
    }
  );
  const auto rmv_p = xa_air_int_conv_has_p(conv, "raw-mv");
  const auto fcap = al_if(al_truthy(v2_p), [&]() { return xa_air_int_fp_v2_count(target); }, [&]() { return xa_air_int_fp_arg_count(target); });
  const auto fret_cap = xa_air_int_fp_arg_count(target);
  const auto ares = [&]() -> AlVal {
    if (al_truthy(v2_p)) {
      return xa_air_int_arg_entries_v2(
        preps,
        target,
        fcap,
        xa_air_int_gpr_arg_count(target),
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        nullptr
      );
    } else {
      return al_cons(xa_air_int_arg_entries(preps, target, int64_t{0}, int64_t{0}, int64_t{0}, nullptr), int64_t{0});
    }
  }();
  const auto arents = xa_air_list_to_vec(al_reverse(al_head(ares)));
  const auto m_t2 = al_tail(ares);
  const auto rrents = xa_air_list_to_vec(
    al_reverse(xa_air_int_ret_entries_ex(
      rreps,
      target,
      rmv_p,
      fret_cap,
      int64_t{0},
      int64_t{0},
      nullptr
    ))
  );
  return al_list(arents, rrents, al_list(fcap, m_t2, fret_cap));
}

/// Argument entry of position `pos` in layout `lay`.
[[nodiscard]] AlVal xa_air_int_arg_slot(auto lay, auto pos) {
  return al_vec_ref(al_nth(int64_t{0}, lay), pos);
}

/// Result entry of position `pos` in layout `lay`.
[[nodiscard]] AlVal xa_air_int_ret_slot(auto lay, auto pos) {
  return al_vec_ref(al_nth(int64_t{1}, lay), pos);
}

/// Number of Tier-2 outgoing/incoming stack slots in layout `lay` (0 when nil or legacy).
[[nodiscard]] AlVal xa_air_int_tier2_count(auto lay) {
  if (al_is_null(lay)) {
    return int64_t{0};
  } else {
    return al_nth(int64_t{1}, al_nth(int64_t{2}, lay));
  }
}

/// 16-byte aligned stack area in bytes for `m` Tier-2 8-byte slots (0 when `m <= 0`).
[[nodiscard]] AlVal xa_air_int_tier2_bytes(auto m) {
  if (m <= int64_t{0}) {
    return int64_t{0};
  } else {
    return al_fx_mul(al_fx_div(al_fx_add(al_fx_mul(m, int64_t{8}), int64_t{15}), int64_t{16}), int64_t{16});
  }
}

/// True when the `fidx`-th FP/SIMD-class argument travels in an FP register under layout `lay` (nil: today's rule).
[[nodiscard]] bool xa_air_int_fp_arg_reg_p(auto lay, auto fidx) {
  return (fidx < al_if(al_is_null(lay), [&]() { return int64_t{8}; }, [&]() { return al_nth(int64_t{0}, al_nth(int64_t{2}, lay)); }));
}

/// True when the `fidx`-th FP/SIMD-class result returns in an FP register under layout `lay` (nil: today's rule).
[[nodiscard]] bool xa_air_int_fp_ret_reg_p(auto lay, auto fidx) {
  return (fidx < al_if(al_is_null(lay), [&]() { return int64_t{8}; }, [&]() { return al_nth(int64_t{2}, al_nth(int64_t{2}, lay)); }));
}

/// Extract the `(convs (params ...) (rets ...))` payload of an instruction or terminator's `(attr abi ...)` clause.
[[nodiscard]] AlVal xa_air_int_abi_attr(auto ins) {
  const auto tag = [&]() -> AlVal {
    if (al_is_vec(ins)) {
      return al_at_c<0>(ins);
    } else if (al_is_pair(ins)) {
      return al_head(ins);
    } else {
      return nullptr;
    }
  }();
  if (al_is_null(tag)) {
    return nullptr;
  } else {
    const auto attrs = [&]() -> AlVal {
      if (al_eq(tag, al_sym("air-inst"))) {
        return xa_air_inst_attrs(ins);
      } else if (al_eq(tag, al_sym("air-term"))) {
        return xa_air_term_attrs(ins);
      } else {
        return nullptr;
      }
    }();
    const auto av = al_if(al_is_null(attrs), [&]() { return nullptr; }, [&]() { return xa_air_v_get_attr(attrs, "abi"); });
    if (al_is_pair(av) && al_is_pair(al_tail(av))) {
      return al_tail(av);
    } else {
      return nullptr;
    }
  }
}

/// True when call instruction `ins` carries a `raw-mv` ABI clause.
[[nodiscard]] AlVal xa_air_int_call_raw_mv_p(auto ins) {
  const auto abi = xa_air_int_abi_attr(ins);
  return al_and(
    al_is_pair(abi),
    [&]() -> AlVal {
      return xa_air_int_conv_has_p(al_nth(int64_t{0}, abi), "raw-mv");
    }
  );
}

/// True when AIR function `air-fn` carries the `raw-mv` attribute.
[[nodiscard]] AlVal xa_air_int_fn_raw_mv_p(auto air_fn) {
  return al_and(
    al_is_pair(air_fn),
    [&]() -> AlVal {
      return al_and(
        al_eq(al_head(air_fn), al_sym("air-fn")),
        [&]() -> AlVal {
          return xa_air_v_has_attr_p(xa_air_fn_attrs(air_fn), "raw-mv");
        }
      );
    }
  );
}

/// True when AIR function `air-fn` carries the `raw-f64-v2` attribute.
[[nodiscard]] AlVal xa_air_int_fn_v2_p(auto air_fn) {
  return al_and(
    al_is_pair(air_fn),
    [&]() -> AlVal {
      return al_and(
        al_eq(al_head(air_fn), al_sym("air-fn")),
        [&]() -> AlVal {
          return xa_air_v_has_attr_p(xa_air_fn_attrs(air_fn), "raw-f64-v2");
        }
      );
    }
  );
}

/// Layout a call-side consumer derives from the call instruction `ins` alone (its `(attr abi ...)` clause), or nil
/// for today's legacy convention.
[[nodiscard]] AlVal xa_air_int_call_layout(auto ins, auto target) {
  const auto abi = xa_air_int_abi_attr(ins);
  if (al_is_null(abi) || (!al_is_vec(target))) {
    return nullptr;
  } else {
    const auto convs = al_nth(int64_t{0}, abi);
    const auto preps = [&]() -> AlVal {
      if (al_is_pair(al_nth(int64_t{1}, abi)) &&
        al_eq(al_head(al_nth(int64_t{1}, abi)), al_sym("params"))) {
        return al_tail(al_nth(int64_t{1}, abi));
      } else {
        return nullptr;
      }
    }();
    const auto rreps = [&]() -> AlVal {
      if (al_is_pair(al_nth(int64_t{2}, abi)) &&
        al_eq(al_head(al_nth(int64_t{2}, abi)), al_sym("rets"))) {
        return al_tail(al_nth(int64_t{2}, abi));
      } else {
        return nullptr;
      }
    }();
    return xa_air_int_arg_layout(target, convs, preps, rreps);
  }
}

/// Declared types of the AIR parameters `params` (untyped ones as "val"), onto `acc` (reversed).
[[nodiscard]] AlVal xa_air_int_param_types(auto params, auto acc) {
  if (al_is_null(params)) {
    return acc;
  } else {
    const auto pty = xa_air_v_param_type(al_head(params));
    return xa_air_int_param_types(
      al_tail(params),
      al_cons(al_if(al_is_null(pty), [&]() { return "val"; }, [&]() { return pty; }), acc)
    );
  }
}

/// Representations of the entry-block parameter vreg ids `params` in `vregs` (unknown ones as "val"), onto `acc`.
[[nodiscard]] AlVal xa_air_int_mfn_param_reps(auto vregs, auto params, auto acc) {
  if (al_is_null(params)) {
    return acc;
  } else {
    const auto rep = xa_air_ra_vid_rep(vregs, al_head(params));
    return xa_air_int_mfn_param_reps(
      vregs,
      al_tail(params),
      al_cons(al_if(al_is_null(rep), [&]() { return "val"; }, [&]() { return rep; }), acc)
    );
  }
}

/// Convention list derived from an AIR function's attributes (`raw-f64-v2` and/or `raw-mv`, or `'legacy`).
[[nodiscard]] AlVal xa_air_int_fn_conv(auto attrs) {
  const auto c0 = al_if(al_truthy(xa_air_v_has_attr_p(attrs, "raw-mv")), [&]() { return al_list(al_sym("raw-mv")); }, [&]() { return nullptr; });
  const auto c1 = al_if(al_truthy(xa_air_v_has_attr_p(attrs, "raw-f64-v2")), [&]() { return al_cons(al_sym("raw-f64-v2"), c0); }, [&]() { return c0; });
  if (al_list_empty(c1)) {
    return al_sym("legacy");
  } else {
    return c1;
  }
}

/// Layout of the own signature of `fn` (an AIR function: parameters and results; an RA `ra-mfn`: its entry-block
/// parameters and function attributes from slot 6) under `target`, read by entry, return and RA-preference consumers;
/// nil without a function or target.
[[nodiscard]] AlVal xa_air_int_fn_layout(auto fn, auto target) {
  if (!al_is_vec(target)) {
    return nullptr;
  } else if (al_is_pair(fn) && al_eq(al_head(fn), al_sym("air-fn"))) {
    return xa_air_int_arg_layout(
      target,
      xa_air_int_fn_conv(xa_air_fn_attrs(fn)),
      al_reverse(xa_air_int_param_types(xa_air_fn_params(fn), nullptr)),
      xa_air_fn_rets(fn)
    );
  } else if (al_is_vec(fn) && (al_len(fn) > int64_t{3}) && al_eq(al_at_c<0>(fn), al_sym("ra-mfn"))) {
    const auto blks = al_at_c<3>(fn);
    const auto preps = al_if((al_len(blks) > int64_t{0}), [&]() { return al_reverse(xa_air_int_mfn_param_reps(al_at_c<2>(fn), al_at_c<3>(al_at_c<0>(blks)), nullptr)); }, [&]() { return nullptr; });
    const auto attrs = al_if((al_len(fn) > int64_t{6}), [&]() { return al_at_c<6>(fn); }, [&]() { return nullptr; });
    const auto conv = xa_air_int_fn_conv(attrs);
    return xa_air_int_arg_layout(target, conv, preps, nullptr);
  } else {
    return nullptr;
  }
}

/// Layout a block terminator `tm` (op `tm-op`) passes its operands under: the function's own layout `fn-lay` for `ret`,
/// the call layout for `tailcall` / `tailcall.u`, else nil (today's convention).
[[nodiscard]] AlVal xa_air_int_term_layout(auto tm, auto tm_op, auto fn_lay, auto target) {
  if (al_equal(tm_op, "ret")) {
    return fn_lay;
  } else if (al_equal(tm_op, "tailcall") || al_equal(tm_op, "tailcall.u")) {
    return xa_air_int_call_layout(tm, target);
  } else {
    return nullptr;
  }
}

/// Format ordered `(POS REP CLASS LOC)` rows for parameter or result vector `svec` and rep list `reps`.
[[nodiscard]] AlVal xa_air_dual_desc_rows(auto reps, auto svec, auto pos, auto acc) {
  if (al_is_null(reps) || (pos >= al_len(svec))) {
    return al_reverse(acc);
  } else {
    const auto slot = al_vec_ref(svec, pos);
    const auto cls = al_head(slot);
    const auto loc = [&]() -> AlVal {
      if (al_eq(cls, al_sym("extra"))) {
        return al_list(al_nth(int64_t{1}, slot), al_nth(int64_t{2}, slot));
      } else if (al_is_pair(al_tail(slot))) {
        return al_nth(int64_t{1}, slot);
      } else {
        return nullptr;
      }
    }();
    return xa_air_dual_desc_rows(
      al_tail(reps),
      svec,
      al_fx_add(pos, int64_t{1}),
      al_cons(al_list(pos, al_str(al_head(reps)), cls, loc), acc)
    );
  }
}

/// Stage-0 32-bit FNV-1a hash of string `s` starting from seed `h` (used for deterministic 16-hex worker-sym aliases).
[[nodiscard]] AlVal xa_air_dual_fnv32(auto s, auto i, auto n, auto h) {
  if (i >= n) {
    return h;
  } else {
    return xa_air_dual_fnv32(
      s,
      al_fx_add(i, int64_t{1}),
      n,
      (((h ^ al_at(s, i)) * int64_t{16777619}) & int64_t{4294967295LL})
    );
  }
}

/// Format unsigned 32-bit integer `v` as 8 lowercase hex characters.
[[nodiscard]] AlVal xa_air_dual_hex8(auto v, auto i, auto acc) {
  if (i >= int64_t{8}) {
    return acc;
  } else {
    const auto d = (al_shr(v, al_fx_mul(al_fx_sub(int64_t{7}, i), int64_t{4})) & int64_t{15});
    const auto ch = al_sub("0123456789abcdef", d, al_fx_add(d, int64_t{1}));
    return xa_air_dual_hex8(v, al_fx_add(i, int64_t{1}), al_cat(acc, ch));
  }
}

/// Extract `(dropped-guards ...)` list recorded by `xa-air-l-worker-drop-guards` on `attrs`, or nil if none.
[[nodiscard]] AlVal xa_air_dual_dropped_guards(auto attrs) {
  if (!al_is_pair(attrs)) {
    return nullptr;
  } else if (al_is_pair(al_head(attrs)) && al_equal(al_str(al_head(al_head(attrs))), "dropped-guards")) {
    return al_tail(al_head(attrs));
  } else {
    return xa_air_dual_dropped_guards(al_tail(attrs));
  }
}

/// Extract explicit `(worker-sym "...")` attribute from `attrs`, or nil.
[[nodiscard]] AlVal xa_air_dual_attr_wsym(auto attrs) {
  if (!al_is_pair(attrs)) {
    return nullptr;
  } else if (al_is_pair(al_head(attrs)) &&
    al_is_pair(al_tail(al_head(attrs))) &&
    al_equal(al_str(al_head(al_head(attrs))), "worker-sym") &&
    al_is_str(al_nth(int64_t{1}, al_head(attrs)))) {
    return al_nth(int64_t{1}, al_head(attrs));
  } else {
    return xa_air_dual_attr_wsym(al_tail(attrs));
  }
}

/// Derive hidden global worker alias `__air_w_<h16>_<name>` from worker function `fn`, target `tgt`, reps and dropped
/// guard set (uses explicit `(worker-sym ...)` attr when already attached).
[[nodiscard]] AlVal xa_air_dual_worker_sym(auto fn, auto target, auto preps, auto rreps, auto dropped) {
  const auto ex = xa_air_dual_attr_wsym(xa_air_fn_attrs(fn));
  if (al_is_str(ex)) {
    return ex;
  } else {
    const auto nm = xa_air_fn_name(fn);
    const auto base = [&]() -> AlVal {
      if ((al_len(nm) >= int64_t{14}) &&
        al_string_eq_at(nm, int64_t{0}, "__air_lam_") &&
        al_string_eq_at(nm, al_fx_sub(al_len(nm), int64_t{4}), "_f64")) {
        return al_sub(nm, int64_t{10}, al_fx_sub(al_len(nm), int64_t{4}));
      } else {
        return nm;
      }
    }();
    const auto tstr = al_if((al_is_pair(target) && (xa_list_len(target) > int64_t{0})), [&]() { return al_str(al_head(target)); }, [&]() { return "x64"; });
    const auto canon = xa_std_format_sexp(al_list(tstr, base, preps, rreps, dropped));
    const auto n = al_len(canon);
    const auto h1 = xa_air_dual_fnv32(canon, int64_t{0}, n, int64_t{2166136261LL});
    const auto h2 = xa_air_dual_fnv32(canon, int64_t{0}, n, int64_t{3735928559LL});
    const auto h16 = al_cat(xa_air_dual_hex8(h1, int64_t{0}, ""), xa_air_dual_hex8(h2, int64_t{0}, ""));
    return al_cat("__air_w_", al_cat(h16, al_cat("_", base)));
  }
}

/// Build exact Section 7.4 emitter-produced `(abi-desc "<worker-sym>" (params (POS REP CLASS LOC) ...) (rets ...)
/// (dropped-guards (I FACT) ...))` records for finalized internal `"closed-world"` workers of verified `lmod`.
[[nodiscard]] AlVal xa_air_dual_abi_desc_records(auto fns, auto target, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    const auto fn = al_head(fns);
    const auto is_w = al_and(
      al_is_pair(fn),
      [&]() -> AlVal {
        return al_and(
          al_eq(al_head(fn), al_sym("air-fn")),
          [&]() -> AlVal {
            return al_and(
              xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "closed-world"),
              [&]() -> AlVal {
                return (al_len(xa_air_fn_blocks(fn)) > int64_t{0});
              }
            );
          }
        );
      }
    );
    if (!al_truthy(is_w)) {
      return xa_air_dual_abi_desc_records(al_tail(fns), target, acc);
    } else {
      const auto lay = xa_air_int_fn_layout(fn, target);
      const auto preps = al_reverse(xa_air_int_param_types(xa_air_fn_params(fn), nullptr));
      const auto rreps = xa_air_fn_rets(fn);
      const auto prows = xa_air_dual_desc_rows(preps, al_nth(int64_t{0}, lay), int64_t{0}, nullptr);
      const auto rrows = xa_air_dual_desc_rows(rreps, al_nth(int64_t{1}, lay), int64_t{0}, nullptr);
      const auto dropped = xa_air_dual_dropped_guards(xa_air_fn_attrs(fn));
      const auto wsym = xa_air_dual_worker_sym(fn, target, preps, rreps, dropped);
      const auto rec = al_list(
        al_sym("abi-desc"),
        wsym,
        al_cons(al_sym("params"), prows),
        al_cons(al_sym("rets"), rrows),
        al_cons(al_sym("dropped-guards"), dropped)
      );
      return xa_air_dual_abi_desc_records(al_tail(fns), target, al_cons(rec, acc));
    }
  }
}

/// Extract the serialized `abi-desc` payload string from an XAO1 text object (XAO7 stays unmodified until W13-Z), or nil.
[[nodiscard]] AlVal xa_air_dual_abi_desc_extract(auto xao7_p, auto obj) {
  if ((!al_is_str(obj)) || al_truthy(xao7_p)) {
    return nullptr;
  } else {
    const auto p = al_string_find(obj, "\n;; ABI-DESC ", int64_t{0});
    if (al_is_null(p) || (p < int64_t{0})) {
      return nullptr;
    } else {
      const auto s = al_fx_add(p, int64_t{13});
      const auto e = al_string_find(obj, "\n", s);
      if (al_is_null(e) || (e < int64_t{0})) {
        return al_sub(obj, s, al_len(obj));
      } else {
        return al_sub(obj, s, e);
      }
    }
  }
}

/// XAO object `obj` (XAO1 text or XAO7 bytes per `xao7-p`) of module `cmod` extended with one `(abi-desc ...)` record per
/// finalized, verified `"closed-world"` worker of AIR-L module `lmod`; XAO7 is left unmodified until W13-Z adds the named
/// section to `xal-xao7-sec-names` so `xal-decode-xao2` / `alien-link` always see valid XAO7 headers.
[[nodiscard]] AlVal xa_air_dual_abi_desc(auto cmod, auto lmod, auto xao7_p, auto obj) {
  if (al_truthy(xao7_p) ||
    al_is_null(lmod) ||
    (!(al_is_pair(lmod) && al_eq(al_head(lmod), al_sym("air-mod")))) ||
    (!al_is_str(obj))) {
    return obj;
  } else {
    const auto td = al_if(al_is_null(cmod), [&]() { return nullptr; }, [&]() { return xa_cmod_target_desc(cmod); });
    const auto tgt = al_if(((!al_is_null(td)) && al_truthy(xa_tgt_a64_p(td))), [&]() { return xa_air_ra_target_a64(); }, [&]() { return xa_air_ra_target_for_x64_td(td); });
    const auto recs = xa_air_dual_abi_desc_records(xa_air_mod_funcs(lmod), tgt, nullptr);
    if (al_is_null(recs)) {
      return obj;
    } else {
      const auto vok = ((!al_truthy(xa_air_err_p(xa_air_verify_mod(lmod)))) &&
        al_is_null(xa_air_w13b_verify_abi_mod(lmod)));
      if (!al_truthy(vok)) {
        return obj;
      } else {
        return al_cat(obj, al_cat("\n;; ABI-DESC ", al_cat(xa_std_format_sexp(recs), "\n")));
      }
    }
  }
}

/// Safe map lookup returning nil when key `k` is absent from map `m`.
[[nodiscard]] AlVal xa_air_w13b_mget(auto m, auto k) {
  if ((!al_is_null(m)) && al_has(m, k)) {
    return al_get(m, k);
  } else {
    return nullptr;
  }
}

/// True when function `fn` has an attribute that disqualifies closed-world `raw-mv` / `raw-f64-v2` promotion.
[[nodiscard]] AlVal xa_air_w13b_fn_esc_attr_p(auto fn) {
  const auto attrs = xa_air_fn_attrs(fn);
  return al_or(
    xa_air_v_has_attr_p(attrs, "entry"),
    [&]() -> AlVal {
      return al_or(
        xa_air_v_has_attr_p(attrs, "ffi-export"),
        [&]() -> AlVal {
          return al_or(
            xa_air_v_has_attr_p(attrs, "prof"),
            [&]() -> AlVal {
              return al_or(
                xa_air_v_has_attr_p(attrs, "prof-id"),
                [&]() -> AlVal {
                  return al_or(
                    xa_air_v_has_attr_p(attrs, "no-tc"),
                    [&]() -> AlVal {
                      return al_or(
                        xa_air_v_has_attr_p(attrs, "isr"),
                        [&]() -> AlVal {
                          return xa_air_v_has_attr_p(attrs, "abi-entry");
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

/// Record any symbol operands referencing module functions in a flat operand list `ops` into `!map` `esc`.
// local
// !unique: esc: !map, -> !map
[[nodiscard]] AlMap xa_air_w13b_esc_flat_u(auto ops, auto fm, AlMap esc) {
  if (al_is_null(ops)) {
    return esc;
  } else {
    const auto op = al_head(ops);
    if (al_eq(xa_air_v_op_tag(op), al_sym("imm-sym"))) {
      const auto s = al_str(xa_air_v_op_arg1(op));
      return xa_air_w13b_esc_flat_u(
        al_tail(ops),
        fm,
        al_if(al_has(fm, s), [&]() { return al_put(esc, s, true); }, [&]() { return esc; })
      );
    } else {
      return xa_air_w13b_esc_flat_u(al_tail(ops), fm, esc);
    }
  }
}

/// Record any symbol operands referencing module functions in `ops` (including `blk-ref`/`sw-arm` args) into `!map` `esc`.
// local
// !unique: esc: !map, -> !map
[[nodiscard]] AlMap xa_air_w13b_esc_ops_u(auto ops, auto fm, AlMap esc) {
  if (al_is_null(ops)) {
    return esc;
  } else {
    const auto op = al_head(ops);
    const auto tag = xa_air_v_op_tag(op);
    if (al_eq(tag, al_sym("imm-sym"))) {
      const auto s = al_str(xa_air_v_op_arg1(op));
      return xa_air_w13b_esc_ops_u(
        al_tail(ops),
        fm,
        al_if(al_has(fm, s), [&]() { return al_put(esc, s, true); }, [&]() { return esc; })
      );
    } else if (al_eq(tag, al_sym("blk-ref"))) {
      return xa_air_w13b_esc_ops_u(
        al_tail(ops),
        fm,
        xa_air_w13b_esc_flat_u(xa_air_v_op_arg2(op), fm, esc)
      );
    } else if (al_eq(tag, al_sym("sw-arm")) &&
      al_eq(xa_air_v_op_tag(xa_air_v_op_arg2(op)), al_sym("blk-ref"))) {
      return xa_air_w13b_esc_ops_u(
        al_tail(ops),
        fm,
        xa_air_w13b_esc_flat_u(xa_air_v_op_arg2(xa_air_v_op_arg2(op)), fm, esc)
      );
    } else {
      return xa_air_w13b_esc_ops_u(al_tail(ops), fm, esc);
    }
  }
}

/// Fused in-place `!map` module/block/instruction scanner for W13-B (zero per-instruction state-list allocations).
// local
// !unique: esc: !map, nstail: !map, tedges: !map, bad_mv: !map
[[nodiscard]] AlVal xa_air_w13b_scan_u(auto funcs, auto blks, int64_t b, int64_t nb, auto insts, int64_t i, int64_t ni, auto fname, auto fm, AlMap esc, AlMap nstail, AlMap tedges, AlMap bad_mv) {
  if (i < ni) {
    const auto ins = al_vec_ref(insts, i);
    const auto isv = al_is_vec(ins);
    const auto op0 = al_if(al_truthy(isv), [&]() { return al_at_c<2>(ins); }, [&]() { return xa_air_inst_op(ins); });
    const auto op = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
    const auto args = al_if(al_truthy(isv), [&]() { return al_at_c<3>(ins); }, [&]() { return xa_air_inst_args(ins); });
    const auto is_dir = (al_equal(op, "call") || al_equal(op, "call.u"));
    const auto cname = [&]() -> AlVal {
      if (al_truthy(is_dir) &&
        al_is_pair(args) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym"))) {
        return al_str(xa_air_v_op_arg1(al_head(args)));
      } else {
        return nullptr;
      }
    }();
    const AlMap esc1 = xa_air_w13b_esc_ops_u(
      [&]() -> AlVal {
        if (al_truthy(is_dir)) {
          if (al_is_pair(args)) {
            return al_tail(args);
          } else {
            return nullptr;
          }
        } else {
          return args;
        }
      }(),
      fm,
      esc
    ); // !unique
    const auto callee = al_if(al_is_null(cname), [&]() { return nullptr; }, [&]() { return al_get(fm, cname); });
    const AlMap esc2 = [&]() -> AlVal {
      if ((!al_is_null(callee)) &&
        (!(xa_list_len(al_tail(args)) == xa_list_len(xa_air_fn_params(callee))))) {
        return al_put(esc1, cname, true);
      } else {
        return esc1;
      }
    }(); // !unique
    const AlMap bad1 = [&]() -> AlVal {
      if (!al_is_null(callee)) {
        const auto crets = xa_air_fn_rets(callee);
        if (al_is_pair(crets) &&
          al_is_pair(al_tail(crets)) &&
          (!(al_truthy(xa_air_w13b_dsts_match_p(
            al_if(al_truthy(isv), [&]() { return al_at_c<1>(ins); }, [&]() { return xa_air_inst_dsts(ins); }),
            crets
          ))))) {
          return al_put(bad_mv, cname, true);
        } else {
          return bad_mv;
        }
      } else {
        return bad_mv;
      }
    }(); // !unique
    return xa_air_w13b_scan_u(
      funcs,
      blks,
      b,
      nb,
      insts,
      al_fx_add(i, int64_t{1}),
      ni,
      fname,
      fm,
      esc2,
      nstail,
      tedges,
      bad1
    );
  } else if (b < nb) {
    const auto blk = al_vec_ref(blks, b);
    const auto tm = xa_air_blk_term(blk);
    const auto top0 = xa_air_term_op(tm);
    const auto top = al_if(al_is_str(top0), [&]() { return top0; }, [&]() { return al_str(top0); });
    const auto targs = xa_air_term_args(tm);
    const auto is_tc = (al_equal(top, "tailcall") || al_equal(top, "tailcall.u"));
    const auto cname = [&]() -> AlVal {
      if (al_truthy(is_tc) &&
        al_is_pair(targs) &&
        al_eq(xa_air_v_op_tag(al_head(targs)), al_sym("imm-sym"))) {
        return al_str(xa_air_v_op_arg1(al_head(targs)));
      } else {
        return nullptr;
      }
    }();
    const AlMap esc1 = xa_air_w13b_esc_ops_u(
      [&]() -> AlVal {
        if (al_truthy(is_tc)) {
          if (al_is_pair(targs)) {
            return al_tail(targs);
          } else {
            return nullptr;
          }
        } else {
          return targs;
        }
      }(),
      fm,
      esc
    ); // !unique
    const auto callee = al_if(al_is_null(cname), [&]() { return nullptr; }, [&]() { return al_get(fm, cname); });
    const AlMap esc2 = [&]() -> AlVal {
      if ((!al_is_null(callee)) &&
        (!(xa_list_len(al_tail(targs)) == xa_list_len(xa_air_fn_params(callee))))) {
        return al_put(esc1, cname, true);
      } else {
        return esc1;
      }
    }(); // !unique
    const auto ns_p = ((!al_is_null(cname)) && (!(al_equal(cname, fname))));
    const AlMap nst1 = al_if(al_truthy(ns_p), [&]() { return al_put(nstail, cname, true); }, [&]() { return nstail; }); // !unique
    const AlMap ted1 = [&]() -> AlVal {
      if (al_truthy(ns_p)) {
        return al_put(tedges, fname, al_cons(cname, al_get(tedges, fname)));
      } else if (al_equal(top, "tailcall.clo") || al_equal(top, "tailcall.rt")) {
        return al_put(tedges, fname, al_cons(al_sym("non-direct"), al_get(tedges, fname)));
      } else {
        return tedges;
      }
    }(); // !unique
    const auto has_catch = al_or(
      xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"),
      [&]() -> AlVal {
        return (al_equal(top, "h.catch.enter") || al_equal(top, "h.catch-ret"));
      }
    );
    const AlMap bad1 = al_if(al_truthy(has_catch), [&]() { return al_put(bad_mv, fname, true); }, [&]() { return bad_mv; }); // !unique
    const auto nb1 = al_fx_add(b, int64_t{1});
    if (nb1 < nb) {
      const auto iv = xa_air_blk_insts(al_vec_ref(blks, nb1));
      return xa_air_w13b_scan_u(
        funcs,
        blks,
        nb1,
        nb,
        iv,
        int64_t{0},
        al_len(iv),
        fname,
        fm,
        esc2,
        nst1,
        ted1,
        bad1
      );
    } else {
      return xa_air_w13b_scan_u(
        funcs,
        blks,
        nb1,
        nb,
        nullptr,
        int64_t{0},
        int64_t{0},
        fname,
        fm,
        esc2,
        nst1,
        ted1,
        bad1
      );
    }
  } else if (al_is_null(funcs)) {
    return al_list(esc, nstail, tedges, bad_mv);
  } else {
    const auto fn = al_head(funcs);
    const auto nm = xa_air_fn_name(fn);
    const AlMap esc0 = al_if(al_truthy(xa_air_w13b_fn_esc_attr_p(fn)), [&]() { return al_put(esc, nm, true); }, [&]() { return esc; }); // !unique
    const auto nblks = xa_air_fn_blocks(fn);
    const auto nnb = al_len(nblks);
    if (nnb > int64_t{0}) {
      const auto iv = xa_air_blk_insts(al_at_c<0>(nblks));
      return xa_air_w13b_scan_u(
        al_tail(funcs),
        nblks,
        int64_t{0},
        nnb,
        iv,
        int64_t{0},
        al_len(iv),
        nm,
        fm,
        esc0,
        nstail,
        tedges,
        bad_mv
      );
    } else {
      return xa_air_w13b_scan_u(
        al_tail(funcs),
        nblks,
        int64_t{0},
        int64_t{0},
        nullptr,
        int64_t{0},
        int64_t{0},
        nm,
        fm,
        esc0,
        nstail,
        tedges,
        bad_mv
      );
    }
  }
}

/// True when destination bindings `dsts` match return rep list `crets` in exact length and type order.
[[nodiscard]] AlVal xa_air_w13b_dsts_match_p(auto dsts, auto crets) {
  if (al_is_null(dsts) && al_is_null(crets)) {
    return true;
  } else if (al_is_null(dsts) || al_is_null(crets)) {
    return nullptr;
  } else if (al_equal(al_str(xa_air_v_dst_type(al_head(dsts))), al_str(al_head(crets)))) {
    return xa_air_w13b_dsts_match_p(al_tail(dsts), al_tail(crets));
  } else {
    return nullptr;
  }
}

/// Scan all functions of module `funcs` into `(esc nstail tedges bad-mv)`.
[[nodiscard]] AlVal xa_air_w13b_scan_mod(auto funcs, auto fm, auto st) {
  const auto e0 = al_nth(int64_t{0}, st);
  const auto n0 = al_nth(int64_t{1}, st);
  const auto t0 = al_nth(int64_t{2}, st);
  const auto b0 = al_nth(int64_t{3}, st);
  const AlMap esc = al_if((al_len(e0) == int64_t{0}), [&]() { return AlMap{}; }, [&]() { return xa_air_copy_to_umap(al_map_keys(e0), e0, AlMap{}); }); // !unique
  const AlMap nst = al_if((al_len(n0) == int64_t{0}), [&]() { return AlMap{}; }, [&]() { return xa_air_copy_to_umap(al_map_keys(n0), n0, AlMap{}); }); // !unique
  const AlMap ted = al_if((al_len(t0) == int64_t{0}), [&]() { return AlMap{}; }, [&]() { return xa_air_copy_to_umap(al_map_keys(t0), t0, AlMap{}); }); // !unique
  const AlMap bad = al_if((al_len(b0) == int64_t{0}), [&]() { return AlMap{}; }, [&]() { return xa_air_copy_to_umap(al_map_keys(b0), b0, AlMap{}); }); // !unique
  return xa_air_w13b_scan_u(
    funcs,
    nullptr,
    int64_t{0},
    int64_t{0},
    nullptr,
    int64_t{0},
    int64_t{0},
    "",
    fm,
    esc,
    nst,
    ted,
    bad
  );
}

/// True when `pname` is used ONLY as the operand of `h.f64.unbox` across all blocks of `fn` (and has >= 1 such use).
[[nodiscard]] AlVal xa_air_w13b_param_only_unbox_p(auto blks, auto b, auto nb, auto pname, auto seen) {
  if (b >= nb) {
    return seen;
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto r = xa_air_w13b_insts_only_unbox_p(insts, int64_t{0}, al_len(insts), pname, seen);
    if (al_eq(r, al_sym("bad"))) {
      return nullptr;
    } else if (al_truthy(xa_air_w13b_ops_has_var_p(xa_air_term_args(xa_air_blk_term(blk)), pname))) {
      return nullptr;
    } else {
      return xa_air_w13b_param_only_unbox_p(blks, al_fx_add(b, int64_t{1}), nb, pname, r);
    }
  }
}

/// Helper for xa-air-w13b-param-only-unbox-p over one block's instructions; returns `'bad`, `t`, or `nil`.
[[nodiscard]] AlVal xa_air_w13b_insts_only_unbox_p(auto insts, auto i, auto n, auto pname, auto seen) {
  if (i >= n) {
    return seen;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    if (!(al_truthy(xa_air_w13b_ops_has_var_p(args, pname)))) {
      return xa_air_w13b_insts_only_unbox_p(insts, al_fx_add(i, int64_t{1}), n, pname, seen);
    } else if (al_equal(op, "h.f64.unbox") &&
      (xa_list_len(args) == int64_t{1}) &&
      al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_head(args)), pname)) {
      return xa_air_w13b_insts_only_unbox_p(insts, al_fx_add(i, int64_t{1}), n, pname, true);
    } else {
      return al_sym("bad");
    }
  }
}

/// True when any flat operand in `ops` references SSA variable `vname`.
[[nodiscard]] AlVal xa_air_w13b_flat_ops_has_var_p(auto ops, auto vname) {
  if (al_is_null(ops)) {
    return nullptr;
  } else if (al_eq(xa_air_v_op_tag(al_head(ops)), al_sym("var")) &&
    al_equal(xa_air_v_op_arg1(al_head(ops)), vname)) {
    return true;
  } else {
    return xa_air_w13b_flat_ops_has_var_p(al_tail(ops), vname);
  }
}

/// True when any operand (including `blk-ref` and `sw-arm` arg lists) in `ops` references SSA variable `vname`.
[[nodiscard]] AlVal xa_air_w13b_ops_has_var_p(auto ops, auto vname) {
  if (al_is_null(ops)) {
    return nullptr;
  } else {
    const auto op = al_head(ops);
    const auto tag = xa_air_v_op_tag(op);
    if (al_eq(tag, al_sym("var")) && al_equal(xa_air_v_op_arg1(op), vname)) {
      return true;
    } else if (al_eq(tag, al_sym("blk-ref")) &&
      al_truthy(xa_air_w13b_flat_ops_has_var_p(xa_air_v_op_arg2(op), vname))) {
      return true;
    } else if (al_eq(tag, al_sym("sw-arm")) &&
      al_eq(xa_air_v_op_tag(xa_air_v_op_arg2(op)), al_sym("blk-ref")) &&
      al_truthy(xa_air_w13b_flat_ops_has_var_p(xa_air_v_op_arg2(xa_air_v_op_arg2(op)), vname))) {
      return true;
    } else {
      return xa_air_w13b_ops_has_var_p(al_tail(ops), vname);
    }
  }
}

/// True when entry parameter `p` carries a proven `(kind f64)` fact (so unboxing at callers never traps speculatively).
[[nodiscard]] AlVal xa_air_w13b_param_f64_fact_p(auto p) {
  const auto kf = xa_air_v_get_fact(xa_air_v_param_facts(p), "kind");
  return (al_is_pair(kf) && al_equal(al_str(al_tail(kf)), "f64"));
}

/// Select parameter indices of `fn` to promote from `"val"` to `"f64"` (up to `budget` new f64 params), returning
/// `(idx-map . total-f64)` where `idx-map` maps promoted param index -> param name.
[[nodiscard]] AlVal xa_air_w13b_pick_f64_promos(auto params, auto idx, auto blks, auto nb, auto budget, auto acc, auto cnt) {
  if (al_is_null(params) || (budget <= int64_t{0})) {
    return al_cons(acc, cnt);
  } else {
    const auto p = al_head(params);
    const auto pnm = xa_air_v_param_name(p);
    const auto pty = al_str(xa_air_v_param_type(p));
    if (al_equal(pty, "val") &&
      al_truthy(xa_air_w13b_param_f64_fact_p(p)) &&
      al_truthy(xa_air_w13b_param_only_unbox_p(blks, int64_t{0}, nb, pnm, nullptr))) {
      return xa_air_w13b_pick_f64_promos(
        al_tail(params),
        al_fx_add(idx, int64_t{1}),
        blks,
        nb,
        al_fx_sub(budget, int64_t{1}),
        al_put(acc, idx, pnm),
        al_fx_add(cnt, int64_t{1})
      );
    } else {
      return xa_air_w13b_pick_f64_promos(
        al_tail(params),
        al_fx_add(idx, int64_t{1}),
        blks,
        nb,
        budget,
        acc,
        cnt
      );
    }
  }
}

/// Count GPR (`val`/`i64`) and FP (`f64`) return lanes of `rreps`, returning `(ok ng nf)`.
[[nodiscard]] AlVal xa_air_w13b_ret_counts(auto rreps, auto ng, auto nf) {
  if (al_is_null(rreps)) {
    return al_list(true, ng, nf);
  } else {
    const auto r = al_str(al_head(rreps));
    if (al_equal(r, "val") || al_equal(r, "i64")) {
      return xa_air_w13b_ret_counts(al_tail(rreps), al_fx_add(ng, int64_t{1}), nf);
    } else if (al_equal(r, "f64")) {
      return xa_air_w13b_ret_counts(al_tail(rreps), ng, al_fx_add(nf, int64_t{1}));
    } else {
      return al_list(nullptr, int64_t{0}, int64_t{0});
    }
  }
}

/// True when string `nm` ends with suffix `sfx`.
[[nodiscard]] AlVal xa_air_w13b_ends_with_p(auto nm, auto sfx) {
  return (al_is_str(nm) &&
    (al_len(nm) >= al_len(sfx)) &&
    al_string_eq_at(nm, al_fx_sub(al_len(nm), al_len(sfx)), sfx));
}

/// Closed-world worker kind of `fn`: accepts internal `"closed-world"` workers (set ONLY by `xa-air-w13b-cw-sigs` /
/// `xa-air-l-dual-sigs-opts`) and module-internal IPA clones (`ipa-owner`), classifying `'rmv6`/`'rmv`/`'cwv2`/`'dual`/`'ipa`.
[[nodiscard]] AlVal xa_air_w13b_worker_kind(auto fn) {
  const auto attrs = xa_air_fn_attrs(fn);
  const auto ioa = xa_air_v_get_attr(attrs, "ipa-owner");
  const auto io = al_if((al_is_pair(ioa) && al_is_str(al_tail(ioa))), [&]() { return al_tail(ioa); }, [&]() { return nullptr; });
  if (al_truthy(xa_air_v_has_attr_p(attrs, "closed-world"))) {
    const auto nm = xa_air_fn_name(fn);
    if (al_truthy(xa_air_w13b_ends_with_p(nm, "_rmv6"))) {
      return al_sym("rmv6");
    } else if (al_truthy(xa_air_w13b_ends_with_p(nm, "_rmv"))) {
      return al_sym("rmv");
    } else if (al_truthy(xa_air_w13b_ends_with_p(nm, "_cwv2"))) {
      return al_sym("cwv2");
    } else if (al_truthy(xa_air_w13b_ends_with_p(nm, "_f64"))) {
      return al_sym("dual");
    } else {
      return al_sym("rmv");
    }
  } else if (al_is_str(io)) {
    if (al_truthy(xa_air_w13b_ends_with_p(io, "_rmv6"))) {
      return al_sym("rmv6");
    } else if (al_truthy(xa_air_w13b_ends_with_p(io, "_rmv"))) {
      return al_sym("rmv");
    } else {
      return al_sym("ipa");
    }
  } else {
    return nullptr;
  }
}

/// True when fact list `facts` contains a `(fix)` or fixnum-range `(range lo hi)` proof.
[[nodiscard]] AlVal xa_air_w13b_facts_fix_p(auto facts) {
  if (!al_is_pair(facts)) {
    return nullptr;
  } else if (al_is_pair(al_head(facts)) &&
    (al_equal(al_str(al_head(al_head(facts))), "fix") ||
      (al_equal(al_str(al_head(al_head(facts))), "range") &&
        al_is_pair(al_tail(al_head(facts))) &&
        al_is_pair(al_tail(al_tail(al_head(facts)))) &&
        al_is_int(al_nth(int64_t{1}, al_head(facts))) &&
        al_is_int(al_nth(int64_t{2}, al_head(facts))) &&
        (al_nth(int64_t{1}, al_head(facts)) >= int64_t{-1152921504606846976LL}) &&
        (al_nth(int64_t{2}, al_head(facts)) <= int64_t{1152921504606846975LL})))) {
    return true;
  } else {
    return xa_air_w13b_facts_fix_p(al_tail(facts));
  }
}

/// True when AIR op `op` produces a proven fixed-width `i64` representation.
[[nodiscard]] AlVal xa_air_w13b_i64_op_p(auto op) {
  return al_or(
    ((al_len(op) >= int64_t{2}) && al_string_eq_at(op, int64_t{0}, "l.")),
    [&]() -> AlVal {
      return (al_equal(op, "h.fix.unbox") || al_equal(op, "h.i64.unbox"));
    }
  );
}

/// Collect proven `i64` SSA variable names across function `fn` (typed `i64` params, `fix`/`range` facts, or `l.*` ops).
[[nodiscard]] AlVal xa_air_w13b_proven_i64_set(auto fn) {
  const auto m0 = xa_air_w13b_proven_i64_params(xa_air_fn_params(fn), AlMap{});
  const auto blks = xa_air_fn_blocks(fn);
  return xa_air_w13b_proven_i64_blks(blks, int64_t{0}, al_len(blks), m0);
}

/// Seed proven `i64` set from typed `i64` function parameters.
[[nodiscard]] AlVal xa_air_w13b_proven_i64_params(auto ps, auto acc) {
  if (al_is_null(ps)) {
    return acc;
  } else {
    const auto p = al_head(ps);
    const auto ty = al_str(xa_air_v_param_type(p));
    return xa_air_w13b_proven_i64_params(
      al_tail(ps),
      al_if(al_equal(ty, "i64"), [&]() { return al_put(acc, xa_air_v_param_name(p), true); }, [&]() { return acc; })
    );
  }
}

/// Scan blocks of `fn` to record proven `i64` SSA defs.
[[nodiscard]] AlVal xa_air_w13b_proven_i64_blks(auto blks, auto b, auto nb, auto acc) {
  if (b >= nb) {
    return acc;
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto acc1 = xa_air_w13b_proven_i64_params(xa_air_blk_params(blk), acc);
    const auto insts = xa_air_blk_insts(blk);
    return xa_air_w13b_proven_i64_blks(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_air_w13b_proven_i64_insts(insts, int64_t{0}, al_len(insts), acc1)
    );
  }
}

/// Scan one block's instructions for proven `i64` defs (`fix`/`range` fact or fixed-width `l.*` op).
[[nodiscard]] AlVal xa_air_w13b_proven_i64_insts(auto insts, auto i, auto n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto dsts = xa_air_inst_dsts(ins);
    const auto ok = al_or(
      xa_air_w13b_i64_op_p(op),
      [&]() -> AlVal {
        return xa_air_w13b_facts_fix_p(xa_air_inst_facts(ins));
      }
    );
    return xa_air_w13b_proven_i64_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      [&]() -> AlVal {
        if (al_truthy(ok) &&
          al_is_pair(dsts) &&
          al_equal(al_str(xa_air_v_dst_type(al_head(dsts))), "i64")) {
          return al_put(acc, xa_air_v_dst_name(al_head(dsts)), true);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// True when every `ret` in `fn` has proven representations for all `"i64"` lanes (Section 6.1).
[[nodiscard]] AlVal xa_air_w13b_ret_lanes_proven_p(auto fn, auto rreps) {
  const auto pi64 = xa_air_w13b_proven_i64_set(fn);
  const auto blks = xa_air_fn_blocks(fn);
  return xa_air_w13b_ret_blks_proven_p(blks, int64_t{0}, al_len(blks), rreps, pi64);
}

/// Check every `ret` terminator in `blks` against `rreps` and proven-`i64` set `pi64`.
[[nodiscard]] AlVal xa_air_w13b_ret_blks_proven_p(auto blks, auto b, auto nb, auto rreps, auto pi64) {
  if (b >= nb) {
    return true;
  } else {
    const auto tm = xa_air_blk_term(al_vec_ref(blks, b));
    const auto top = al_str(xa_air_term_op(tm));
    if (al_equal(top, "ret") &&
      (!(al_truthy(xa_air_w13b_ret_ops_proven_p(xa_air_term_args(tm), rreps, pi64))))) {
      return nullptr;
    } else {
      return xa_air_w13b_ret_blks_proven_p(blks, al_fx_add(b, int64_t{1}), nb, rreps, pi64);
    }
  }
}

/// Check that each `"i64"` operand in `ops` is an integer immediate or in `pi64`.
[[nodiscard]] AlVal xa_air_w13b_ret_ops_proven_p(auto ops, auto rreps, auto pi64) {
  if (al_is_null(ops) && al_is_null(rreps)) {
    return true;
  } else if (al_is_null(ops) || al_is_null(rreps)) {
    return nullptr;
  } else if (al_equal(al_str(al_head(rreps)), "i64")) {
    const auto op = al_head(ops);
    const auto tag = xa_air_v_op_tag(op);
    if (al_eq(tag, al_sym("imm-i")) ||
      (al_eq(tag, al_sym("var")) && al_has(pi64, xa_air_v_op_arg1(op)))) {
      return xa_air_w13b_ret_ops_proven_p(al_tail(ops), al_tail(rreps), pi64);
    } else {
      return nullptr;
    }
  } else {
    return xa_air_w13b_ret_ops_proven_p(al_tail(ops), al_tail(rreps), pi64);
  }
}

/// Build initial `v2-set` (`nm -> promo-idx-map` or `t`) and `rmv-set` (`nm -> rreps`) across `funcs`.
/// Strictly enforces Section 6.1: only closed-world `def-` workers (`_rmv`, `_rmv6`, `_cwv2`) and dual-entry `_f64`
/// workers (for `raw-f64-v2` only) are eligible; `closed` is required for `nf64 > 8`; `i64` lanes require proof;
/// `fp-lim` is target-aware via `xa-be-x64-raw-mv-fp-limit`.
[[nodiscard]] AlVal xa_air_w13b_classify_fns(auto funcs, auto esc, auto nstail, auto bad_mv, auto v2m, auto rmvm) {
  if (al_is_null(funcs)) {
    return al_cons(v2m, rmvm);
  } else {
    const auto fn = al_head(funcs);
    const auto nm = xa_air_fn_name(fn);
    const auto wk = xa_air_w13b_worker_kind(fn);
    const auto params = xa_air_fn_params(fn);
    const auto preps = al_reverse(xa_air_int_param_types(params, nullptr));
    const auto rreps = xa_air_fn_rets(fn);
    const auto nf64 = xa_air_l_dual_count_f64(preps, int64_t{0});
    const auto no_simd = (!al_truthy(xa_air_int_has_simd_p(preps)));
    const auto closed = ((!al_is_null(wk)) && (!(al_has(esc, nm))));
    const auto win64_p = al_eq(wk, al_sym("rmv6"));
    const auto v2_entry = [&]() -> AlVal {
      if ((!al_truthy(closed)) || al_truthy(win64_p) || (!al_truthy(no_simd))) {
        return nullptr;
      } else if (nf64 > int64_t{8}) {
        return true;
      } else if ((nf64 == int64_t{8}) && (!(al_eq(wk, al_sym("ipa"))))) {
        const auto blks = xa_air_fn_blocks(fn);
        const auto cap = (al_has(nstail, nm) ? int64_t{15} : int64_t{32});
        const auto pr = xa_air_w13b_pick_f64_promos(
          params,
          int64_t{0},
          blks,
          al_len(blks),
          al_fx_sub(cap, int64_t{8}),
          AlMap{},
          int64_t{0}
        );
        if (al_tail(pr) > int64_t{0}) {
          return al_head(pr);
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    }();
    const auto rc = xa_air_w13b_ret_counts(rreps, int64_t{0}, int64_t{0});
    const auto k = xa_list_len(rreps);
    const auto fp_lim = xa_be_x64_raw_mv_fp_limit(win64_p);
    const auto rmv_ok = al_and(
      closed,
      [&]() -> AlVal {
        return al_and(
          (al_eq(wk, al_sym("rmv")) || al_eq(wk, al_sym("rmv6"))),
          [&]() -> AlVal {
            return al_and(
              (!(al_has(bad_mv, nm))),
              [&]() -> AlVal {
                return al_and(
                  (k >= int64_t{2}),
                  [&]() -> AlVal {
                    return al_and(
                      (k <= int64_t{8}),
                      [&]() -> AlVal {
                        return al_and(
                          al_nth(int64_t{0}, rc),
                          [&]() -> AlVal {
                            return al_and(
                              (al_nth(int64_t{1}, rc) <= int64_t{4}),
                              [&]() -> AlVal {
                                return al_and(
                                  (al_nth(int64_t{2}, rc) <= fp_lim),
                                  [&]() -> AlVal {
                                    return xa_air_w13b_ret_lanes_proven_p(fn, rreps);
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
    return xa_air_w13b_classify_fns(
      al_tail(funcs),
      esc,
      nstail,
      bad_mv,
      al_if(al_is_null(v2_entry), [&]() { return v2m; }, [&]() { return al_put(v2m, nm, v2_entry); }),
      al_if(al_truthy(rmv_ok), [&]() { return al_put(rmvm, nm, rreps); }, [&]() { return rmvm; })
    );
  }
}

/// Greatest fixpoint for `raw-mv` tail-edge consistency: demote any function whose tail callee or tail caller is not
/// `raw-mv` with the exact same return rep vector.
[[nodiscard]] AlVal xa_air_w13b_rmv_fix(auto rmvm, auto tedges, auto fuel) {
  if ((fuel <= int64_t{0}) || (al_len(rmvm) == int64_t{0})) {
    return rmvm;
  } else {
    const auto r = xa_air_w13b_rmv_pass(al_map_keys(tedges), rmvm, tedges, rmvm, nullptr);
    if (al_truthy(al_tail(r))) {
      return xa_air_w13b_rmv_fix(al_head(r), tedges, al_fx_sub(fuel, int64_t{1}));
    } else {
      return al_head(r);
    }
  }
}

/// One pass of xa-air-w13b-rmv-fix over tail-edge callers `ks`.
[[nodiscard]] AlVal xa_air_w13b_rmv_pass(auto ks, auto rmv0, auto tedges, auto rmvm, auto chg) {
  if (al_is_null(ks)) {
    return al_cons(rmvm, chg);
  } else {
    const auto caller = al_head(ks);
    const auto callees = al_get(tedges, caller);
    const auto r = xa_air_w13b_rmv_check_edges(caller, callees, rmvm, chg);
    return xa_air_w13b_rmv_pass(al_tail(ks), rmv0, tedges, al_head(r), al_tail(r));
  }
}

/// Check all tailcall callees of `caller` against `rmvm`, demoting mismatched caller or callee.
[[nodiscard]] AlVal xa_air_w13b_rmv_check_edges(auto caller, auto callees, auto rmvm, auto chg) {
  if (al_is_null(callees)) {
    return al_cons(rmvm, chg);
  } else {
    const auto callee = al_head(callees);
    const auto c_in = al_has(rmvm, caller);
    const auto g_in = (al_is_str(callee) && al_has(rmvm, callee));
    const auto match_p = al_and(
      c_in,
      [&]() -> AlVal {
        return al_and(
          g_in,
          [&]() -> AlVal {
            return al_equal(al_get(rmvm, caller), al_get(rmvm, callee));
          }
        );
      }
    );
    if ((!al_truthy(c_in)) && (!al_truthy(g_in))) {
      return xa_air_w13b_rmv_check_edges(caller, al_tail(callees), rmvm, chg);
    } else if (al_truthy(match_p)) {
      return xa_air_w13b_rmv_check_edges(caller, al_tail(callees), rmvm, chg);
    } else {
      const auto m1 = al_if(al_truthy(c_in), [&]() { return al_del(rmvm, caller); }, [&]() { return rmvm; });
      const auto m2 = al_if(al_truthy(g_in), [&]() { return al_del(m1, callee); }, [&]() { return m1; });
      return xa_air_w13b_rmv_check_edges(caller, al_tail(callees), m2, true);
    }
  }
}

/// Replace promoted `"val"` param types with `"f64"` in param list `params` according to index map `pm`.
[[nodiscard]] AlVal xa_air_w13b_rewrite_params(auto params, auto idx, auto pm, auto acc) {
  if (al_is_null(params)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(params);
    return xa_air_w13b_rewrite_params(
      al_tail(params),
      al_fx_add(idx, int64_t{1}),
      pm,
      al_cons(al_if(al_has(pm, idx), [&]() { return al_list(xa_air_v_param_name(p), "f64"); }, [&]() { return p; }), acc)
    );
  }
}

/// Substitute SSA var names in a flat operand list `ops` using string map `sub`.
[[nodiscard]] AlVal xa_air_w13b_subst_flat_ops(auto ops, auto sub, auto acc) {
  if (al_is_null(ops)) {
    return al_reverse(acc);
  } else {
    const auto op = al_head(ops);
    return xa_air_w13b_subst_flat_ops(
      al_tail(ops),
      sub,
      al_cons(al_if((al_eq(xa_air_v_op_tag(op), al_sym("var")) && al_has(sub, xa_air_v_op_arg1(op))), [&]() { return al_list(al_sym("var"), al_get(sub, xa_air_v_op_arg1(op))); }, [&]() { return op; }), acc)
    );
  }
}

/// Substitute SSA var names in operand list `ops` (including `blk-ref` and `sw-arm` arg lists) using string map `sub`.
[[nodiscard]] AlVal xa_air_w13b_subst_ops(auto ops, auto sub, auto acc) {
  if (al_is_null(ops)) {
    return al_reverse(acc);
  } else {
    const auto op = al_head(ops);
    const auto tag = xa_air_v_op_tag(op);
    if (al_eq(tag, al_sym("var")) && al_has(sub, xa_air_v_op_arg1(op))) {
      return xa_air_w13b_subst_ops(
        al_tail(ops),
        sub,
        al_cons(al_list(al_sym("var"), al_get(sub, xa_air_v_op_arg1(op))), acc)
      );
    } else if (al_eq(tag, al_sym("blk-ref"))) {
      return xa_air_w13b_subst_ops(
        al_tail(ops),
        sub,
        al_cons(al_list(
          al_sym("blk-ref"),
          xa_air_v_op_arg1(op),
          xa_air_w13b_subst_flat_ops(xa_air_v_op_arg2(op), sub, nullptr)
        ), acc)
      );
    } else if (al_eq(tag, al_sym("sw-arm")) &&
      al_eq(xa_air_v_op_tag(xa_air_v_op_arg2(op)), al_sym("blk-ref"))) {
      const auto br = xa_air_v_op_arg2(op);
      return xa_air_w13b_subst_ops(
        al_tail(ops),
        sub,
        al_cons(al_list(
          al_sym("sw-arm"),
          xa_air_v_op_arg1(op),
          al_list(
            al_sym("blk-ref"),
            xa_air_v_op_arg1(br),
            xa_air_w13b_subst_flat_ops(xa_air_v_op_arg2(br), sub, nullptr)
          )
        ), acc)
      );
    } else {
      return xa_air_w13b_subst_ops(al_tail(ops), sub, al_cons(op, acc));
    }
  }
}

/// Build a name set of promoted parameters from index map `pm` (`idx -> pnm`).
[[nodiscard]] AlVal xa_air_w13b_promo_name_set(auto ks, auto pm, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    return xa_air_w13b_promo_name_set(al_tail(ks), pm, al_put(acc, al_get(pm, al_head(ks)), true));
  }
}

/// Collect `unbox-dst -> param-name` substitution map for promoted parameters in `blks`.
[[nodiscard]] AlVal xa_air_w13b_collect_unbox_sub(auto blks, auto b, auto nb, auto pset, auto sub) {
  if (b >= nb) {
    return sub;
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blks, b));
    return xa_air_w13b_collect_unbox_sub(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      pset,
      xa_air_w13b_collect_unbox_insts(insts, int64_t{0}, al_len(insts), pset, sub)
    );
  }
}

/// Helper for xa-air-w13b-collect-unbox-sub over one block's instructions.
[[nodiscard]] AlVal xa_air_w13b_collect_unbox_insts(auto insts, auto i, auto n, auto pset, auto sub) {
  if (i >= n) {
    return sub;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    const auto dsts = xa_air_inst_dsts(ins);
    if (al_equal(op, "h.f64.unbox") &&
      (xa_list_len(args) == int64_t{1}) &&
      al_is_pair(dsts) &&
      al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var")) &&
      al_has(pset, xa_air_v_op_arg1(al_head(args)))) {
      return xa_air_w13b_collect_unbox_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        pset,
        al_put(sub, xa_air_v_dst_name(al_head(dsts)), xa_air_v_op_arg1(al_head(args)))
      );
    } else {
      return xa_air_w13b_collect_unbox_insts(insts, al_fx_add(i, int64_t{1}), n, pset, sub);
    }
  }
}

/// Update or add an attribute `(k v)` in attribute list `attrs`.
[[nodiscard]] AlVal xa_air_w13b_put_attr(auto attrs, auto k, auto v, auto acc) {
  if (al_is_null(attrs)) {
    return al_reverse(al_cons(al_list(k, v), acc));
  } else if (al_is_pair(al_head(attrs)) && al_equal(al_str(al_head(al_head(attrs))), k)) {
    return xa_append_fast(al_reverse(acc), al_cons(al_list(k, v), al_tail(attrs)));
  } else {
    return xa_air_w13b_put_attr(al_tail(attrs), k, v, al_cons(al_head(attrs), acc));
  }
}

/// Drop any attribute `(k ...)` from attribute list `attrs`.
[[nodiscard]] AlVal xa_air_w13b_drop_attr(auto attrs, auto k, auto acc) {
  if (al_is_null(attrs)) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(attrs)) && al_equal(al_str(al_head(al_head(attrs))), k)) {
    return xa_air_w13b_drop_attr(al_tail(attrs), k, acc);
  } else {
    return xa_air_w13b_drop_attr(al_tail(attrs), k, al_cons(al_head(attrs), acc));
  }
}

/// Drop bare symbol/string flag `flag` from function attributes `attrs`.
[[nodiscard]] AlVal xa_air_w13b_drop_flag(auto attrs, auto flag, auto acc) {
  if (al_is_null(attrs)) {
    return al_reverse(acc);
  } else if ((!al_is_pair(al_head(attrs))) && al_equal(al_str(al_head(attrs)), flag)) {
    return xa_air_w13b_drop_flag(al_tail(attrs), flag, acc);
  } else {
    return xa_air_w13b_drop_flag(al_tail(attrs), flag, al_cons(al_head(attrs), acc));
  }
}

/// True when any function in `funcs` already carries `raw-f64-v2` or `raw-mv` (so a demotion round must strip stale tags).
[[nodiscard]] AlVal xa_air_w13b_any_tagged_p(auto funcs) {
  if (al_is_null(funcs)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto attrs = xa_air_fn_attrs(al_head(funcs));
    return al_or(
      xa_air_v_has_attr_p(attrs, "raw-f64-v2"),
      [&]() -> AlVal {
        return xa_air_v_has_attr_p(attrs, "raw-mv");
      }
    );
  }())) {
    return true;
  } else {
    return xa_air_w13b_any_tagged_p(al_tail(funcs));
  }
}

/// Add bare symbol/string flag `flag` to function attributes `attrs` if not already present.
[[nodiscard]] AlVal xa_air_w13b_add_flag(auto attrs, auto flag) {
  if (al_truthy(xa_air_v_has_attr_p(attrs, flag))) {
    return attrs;
  } else {
    return al_cons(flag, attrs);
  }
}

/// Verify call-vs-callee `(attr abi ...)` consistency across an AIR-L module `lmod`, returning nil or an error string.
[[nodiscard]] AlVal xa_air_w13b_verify_abi_mod(auto lmod) {
  if (!(al_is_pair(lmod) && al_eq(al_head(lmod), al_sym("air-mod")))) {
    return nullptr;
  } else {
    const auto fns = xa_air_mod_funcs(lmod);
    const auto fm = xa_air_sroa_fn_map(fns, AlMap{});
    return xa_air_w13b_verify_abi_fns(fns, fm);
  }
}

/// Check every function in `fns` for call-vs-callee `(attr abi ...)` agreement against `fm`.
[[nodiscard]] AlVal xa_air_w13b_verify_abi_fns(auto fns, auto fm) {
  if (al_is_null(fns)) {
    return nullptr;
  } else {
    const auto fn = al_head(fns);
    const auto blks0 = xa_air_fn_blocks(fn);
    const auto blks = [&]() -> AlVal {
      if (al_is_vec(blks0)) {
        return blks0;
      } else if (al_is_pair(blks0)) {
        return xa_air_list_to_vec(blks0);
      } else {
        return std::vector<AlVal>{};
      }
    }();
    const auto err = xa_air_w13b_verify_abi_blks(blks, int64_t{0}, al_len(blks), fm);
    if (!al_is_null(err)) {
      return err;
    } else {
      return xa_air_w13b_verify_abi_fns(al_tail(fns), fm);
    }
  }
}

/// Check all blocks of one function for `(attr abi ...)` agreement.
[[nodiscard]] AlVal xa_air_w13b_verify_abi_blks(auto blks, auto b, auto nb, auto fm) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto insts0 = xa_air_blk_insts(blk);
    const auto insts = [&]() -> AlVal {
      if (al_is_vec(insts0)) {
        return insts0;
      } else if (al_is_pair(insts0)) {
        return xa_air_list_to_vec(insts0);
      } else {
        return std::vector<AlVal>{};
      }
    }();
    const auto e1 = xa_air_w13b_verify_abi_insts(insts, int64_t{0}, al_len(insts), fm);
    if (!al_is_null(e1)) {
      return e1;
    } else {
      const auto tm = xa_air_blk_term(blk);
      const auto top = al_if((!al_is_null(tm)), [&]() { return al_str(xa_air_term_op(tm)); }, [&]() { return ""; });
      const auto e2 = al_if((al_equal(top, "tailcall") || al_equal(top, "tailcall.u")), [&]() { return xa_air_w13b_verify_abi_site(tm, xa_air_term_args(tm), nullptr, fm); }, [&]() { return nullptr; });
      if (!al_is_null(e2)) {
        return e2;
      } else {
        return xa_air_w13b_verify_abi_blks(blks, al_fx_add(b, int64_t{1}), nb, fm);
      }
    }
  }
}

/// Check all instructions of one block for `(attr abi ...)` agreement.
[[nodiscard]] AlVal xa_air_w13b_verify_abi_insts(auto insts, auto i, auto n, auto fm) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto e = al_if((al_equal(op, "call") || al_equal(op, "call.u")), [&]() { return xa_air_w13b_verify_abi_site(ins, xa_air_inst_args(ins), xa_air_inst_dsts(ins), fm); }, [&]() { return nullptr; });
    if (!al_is_null(e)) {
      return e;
    } else {
      return xa_air_w13b_verify_abi_insts(insts, al_fx_add(i, int64_t{1}), n, fm);
    }
  }
}

/// True when string/symbol rep lists `a` and `b` have identical lengths and element names.
[[nodiscard]] AlVal xa_air_w13b_reps_eq_p(auto a, auto b) {
  if (al_is_null(a) && al_is_null(b)) {
    return true;
  } else if (al_is_null(a) || al_is_null(b)) {
    return nullptr;
  } else if (al_equal(al_str(al_head(a)), al_str(al_head(b)))) {
    return xa_air_w13b_reps_eq_p(al_tail(a), al_tail(b));
  } else {
    return nullptr;
  }
}

/// Verify one call or tailcall site `site` against its in-module callee's header in `fm`.
[[nodiscard]] AlVal xa_air_w13b_verify_abi_site(auto site, auto args, auto dsts, auto fm) {
  if (!(al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym")))) {
    return nullptr;
  } else {
    const auto cname = al_str(xa_air_v_op_arg1(al_head(args)));
    if (!(al_has(fm, cname))) {
      return nullptr;
    } else {
      const auto callee = al_get(fm, cname);
      const auto fconv = xa_air_int_fn_conv(xa_air_fn_attrs(callee));
      const auto need_p = (!(al_eq(fconv, al_sym("legacy"))));
      const auto abi = xa_air_int_abi_attr(site);
      if (al_truthy(need_p) && al_is_null(abi)) {
        return al_cat("missing (abi ...) clause on call to ", cname);
      } else if ((!al_truthy(need_p)) && (!al_is_null(abi))) {
        return al_cat("unexpected (abi ...) clause on call to legacy callee ", cname);
      } else if (al_is_null(abi)) {
        return nullptr;
      } else if (!(al_is_pair(abi) &&
        al_is_pair(al_tail(abi)) &&
        al_is_pair(al_tail(al_tail(abi))) &&
        al_is_null(al_tail(al_tail(al_tail(abi)))) &&
        al_is_pair(al_nth(int64_t{1}, abi)) &&
        al_eq(al_head(al_nth(int64_t{1}, abi)), al_sym("params")) &&
        al_is_pair(al_nth(int64_t{2}, abi)) &&
        al_eq(al_head(al_nth(int64_t{2}, abi)), al_sym("rets")))) {
        return al_cat("malformed (abi ...) clause on call to ", cname);
      } else {
        const auto c_v2 = xa_air_int_conv_has_p(al_nth(int64_t{0}, abi), "raw-f64-v2");
        const auto c_rmv = xa_air_int_conv_has_p(al_nth(int64_t{0}, abi), "raw-mv");
        const auto f_v2 = xa_air_int_conv_has_p(fconv, "raw-f64-v2");
        const auto f_rmv = xa_air_int_conv_has_p(fconv, "raw-mv");
        const auto cpreps = al_reverse(xa_air_int_param_types(xa_air_fn_params(callee), nullptr));
        const auto crreps = xa_air_fn_rets(callee);
        if ((!(al_eq(c_v2, f_v2))) || (!(al_eq(c_rmv, f_rmv)))) {
          return al_cat("CONVS mismatch on call to ", cname);
        } else if (!(al_truthy(xa_air_w13b_reps_eq_p(al_tail(al_nth(int64_t{1}, abi)), cpreps)))) {
          return al_cat("(abi ...) param reps mismatch on call to ", cname);
        } else if (!(al_truthy(xa_air_w13b_reps_eq_p(al_tail(al_nth(int64_t{2}, abi)), crreps)))) {
          return al_cat("(abi ...) ret reps mismatch on call to ", cname);
        } else if (al_truthy(f_rmv) &&
          (!al_is_null(dsts)) &&
          (!(al_truthy(xa_air_w13b_dsts_match_p(dsts, crreps))))) {
          return al_cat("raw-mv destination reps mismatch on call to ", cname);
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Allocate a fresh `__w13b_u_<n>` SSA name absent from `vt`, returning `(name . next-uid)`.
[[nodiscard]] AlVal xa_air_w13b_fresh_unbox(auto vt, auto uid) {
  const auto nm = al_cat("__w13b_u_", al_str(uid));
  if ((!al_is_null(vt)) && al_has(vt, nm)) {
    return xa_air_w13b_fresh_unbox(vt, al_fx_add(uid, int64_t{1}));
  } else {
    return al_cons(nm, al_fx_add(uid, int64_t{1}));
  }
}

/// Unbox promoted call arguments `cargs` at positions in index map `pm`, returning `(pre-insts-rev new-cargs next-uid)`.
/// Variables in `pset` were promoted to `"f64"` in this pass and are already unboxed even though `vt` predates promotion.
[[nodiscard]] AlVal xa_air_w13b_unbox_call_args(auto cargs, auto idx, auto pm, auto pset, auto vt, auto uid, auto pre, auto acc) {
  if (al_is_null(cargs)) {
    return al_list(pre, al_reverse(acc), uid);
  } else {
    const auto arg = al_head(cargs);
    if (!(al_has(pm, idx))) {
      return xa_air_w13b_unbox_call_args(
        al_tail(cargs),
        al_fx_add(idx, int64_t{1}),
        pm,
        pset,
        vt,
        uid,
        pre,
        al_cons(arg, acc)
      );
    } else {
      const auto already_f64 = (al_equal(al_str(xa_air_v_op_type(arg, vt)), "f64") ||
        (al_eq(xa_air_v_op_tag(arg), al_sym("var")) && al_has(pset, xa_air_v_op_arg1(arg))));
      if (al_truthy(already_f64)) {
        return xa_air_w13b_unbox_call_args(
          al_tail(cargs),
          al_fx_add(idx, int64_t{1}),
          pm,
          pset,
          vt,
          uid,
          pre,
          al_cons(arg, acc)
        );
      } else {
        const auto fr = xa_air_w13b_fresh_unbox(vt, uid);
        const auto unm = al_head(fr);
        const auto uins = xa_air_mk_inst(
          al_list(al_list(unm, "f64")),
          "h.f64.unbox",
          al_list(arg),
          nullptr,
          nullptr,
          nullptr
        );
        return xa_air_w13b_unbox_call_args(
          al_tail(cargs),
          al_fx_add(idx, int64_t{1}),
          pm,
          pset,
          vt,
          al_tail(fr),
          al_cons(uins, pre),
          al_cons(al_list(al_sym("var"), unm), acc)
        );
      }
    }
  }
}

/// Rewrite one block's instructions: drop promoted-param unboxes, substitute `sub`, unbox promoted call args, and
/// attach (or clear stale) `(attr abi ...)` on direct calls targeting `abi-m` callees.
[[nodiscard]] AlVal xa_air_w13b_rw_insts(auto insts, auto i, auto n, auto pset, auto sub, auto promo_m, auto abi_m, auto vt, auto uid, auto acc) {
  if (i >= n) {
    return al_cons(xa_air_list_to_vec(al_reverse(acc)), uid);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto args0 = xa_air_inst_args(ins);
    const auto dsts = xa_air_inst_dsts(ins);
    if (al_equal(op, "h.f64.unbox") &&
      (xa_list_len(args0) == int64_t{1}) &&
      al_eq(xa_air_v_op_tag(al_head(args0)), al_sym("var")) &&
      al_has(pset, xa_air_v_op_arg1(al_head(args0)))) {
      return xa_air_w13b_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        pset,
        sub,
        promo_m,
        abi_m,
        vt,
        uid,
        acc
      );
    } else {
      const auto args1 = al_if((al_len(sub) == int64_t{0}), [&]() { return args0; }, [&]() { return xa_air_w13b_subst_ops(args0, sub, nullptr); });
      const auto is_call = (al_equal(op, "call") || al_equal(op, "call.u"));
      const auto cname = [&]() -> AlVal {
        if (al_truthy(is_call) &&
          al_is_pair(args1) &&
          al_eq(xa_air_v_op_tag(al_head(args1)), al_sym("imm-sym"))) {
          return al_str(xa_air_v_op_arg1(al_head(args1)));
        } else {
          return nullptr;
        }
      }();
      const auto pm = al_if(al_is_null(cname), [&]() { return nullptr; }, [&]() { return xa_air_w13b_mget(promo_m, cname); });
      const auto abiv = al_if(al_is_null(cname), [&]() { return nullptr; }, [&]() { return xa_air_w13b_mget(abi_m, cname); });
      const auto ur = [&]() -> AlVal {
        if ((!al_is_null(pm)) && (!(al_eq(pm, true)))) {
          return xa_air_w13b_unbox_call_args(
            al_tail(args1),
            int64_t{0},
            pm,
            pset,
            vt,
            uid,
            nullptr,
            nullptr
          );
        } else {
          return al_list(
            nullptr,
            al_if(al_is_pair(args1), [&]() { return al_tail(args1); }, [&]() { return nullptr; }),
            uid
          );
        }
      }();
      const auto args2 = al_if(((!al_is_null(pm)) && (!(al_eq(pm, true)))), [&]() { return al_cons(al_head(args1), al_nth(int64_t{1}, ur)); }, [&]() { return args1; });
      const auto attrs0 = xa_air_inst_attrs(ins);
      const auto attrs1 = [&]() -> AlVal {
        if (!al_is_null(abiv)) {
          return xa_air_w13b_put_attr(attrs0, "abi", abiv, nullptr);
        } else if (al_truthy(is_call) && (!(al_is_null(xa_air_v_get_attr(attrs0, "abi"))))) {
          return xa_air_w13b_drop_attr(attrs0, "abi", nullptr);
        } else {
          return attrs0;
        }
      }();
      const auto nins = xa_air_mk_inst(
        dsts,
        xa_air_inst_op(ins),
        args2,
        xa_air_inst_facts(ins),
        xa_air_inst_src(ins),
        attrs1
      );
      const auto acc1 = al_if(al_is_null(al_nth(int64_t{0}, ur)), [&]() { return acc; }, [&]() { return xa_append_fast(al_nth(int64_t{0}, ur), acc); });
      return xa_air_w13b_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        pset,
        sub,
        promo_m,
        abi_m,
        vt,
        al_nth(int64_t{2}, ur),
        al_cons(nins, acc1)
      );
    }
  }
}

/// Convert vector `v` from index `i` to `n` into a list.
[[nodiscard]] AlVal xa_air_w13b_vec_to_list(auto v, auto i, auto n, auto acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    return xa_air_w13b_vec_to_list(v, al_fx_add(i, int64_t{1}), n, al_cons(al_vec_ref(v, i), acc));
  }
}

/// Rewrite all blocks of function `fn` for W13-B promotion and `(attr abi ...)` call tagging.
[[nodiscard]] AlVal xa_air_w13b_rw_blks(auto blks, auto b, auto nb, auto pset, auto sub, auto pm_self, auto promo_m, auto abi_m, auto vt, auto uid, auto acc) {
  if (b >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto bparams = al_if(((b == int64_t{0}) && (!al_is_null(pm_self)) && (!(al_eq(pm_self, true)))), [&]() { return xa_air_w13b_rewrite_params(xa_air_blk_params(blk), int64_t{0}, pm_self, nullptr); }, [&]() { return xa_air_blk_params(blk); });
    const auto ir = xa_air_w13b_rw_insts(
      insts,
      int64_t{0},
      al_len(insts),
      pset,
      sub,
      promo_m,
      abi_m,
      vt,
      uid,
      nullptr
    );
    const auto tm = xa_air_blk_term(blk);
    const auto top = al_str(xa_air_term_op(tm));
    const auto targs0 = xa_air_term_args(tm);
    const auto targs1 = al_if((al_len(sub) == int64_t{0}), [&]() { return targs0; }, [&]() { return xa_air_w13b_subst_ops(targs0, sub, nullptr); });
    const auto is_tc = (al_equal(top, "tailcall") || al_equal(top, "tailcall.u"));
    const auto cname = [&]() -> AlVal {
      if (al_truthy(is_tc) &&
        al_is_pair(targs1) &&
        al_eq(xa_air_v_op_tag(al_head(targs1)), al_sym("imm-sym"))) {
        return al_str(xa_air_v_op_arg1(al_head(targs1)));
      } else {
        return nullptr;
      }
    }();
    const auto pm = al_if(al_is_null(cname), [&]() { return nullptr; }, [&]() { return xa_air_w13b_mget(promo_m, cname); });
    const auto abiv = al_if(al_is_null(cname), [&]() { return nullptr; }, [&]() { return xa_air_w13b_mget(abi_m, cname); });
    const auto ur = [&]() -> AlVal {
      if ((!al_is_null(pm)) && (!(al_eq(pm, true)))) {
        return xa_air_w13b_unbox_call_args(
          al_tail(targs1),
          int64_t{0},
          pm,
          pset,
          vt,
          al_tail(ir),
          nullptr,
          nullptr
        );
      } else {
        return al_list(
          nullptr,
          al_if(al_is_pair(targs1), [&]() { return al_tail(targs1); }, [&]() { return nullptr; }),
          al_tail(ir)
        );
      }
    }();
    const auto targs2 = al_if(((!al_is_null(pm)) && (!(al_eq(pm, true)))), [&]() { return al_cons(al_head(targs1), al_nth(int64_t{1}, ur)); }, [&]() { return targs1; });
    const auto tattrs0 = xa_air_term_attrs(tm);
    const auto tattrs1 = [&]() -> AlVal {
      if (!al_is_null(abiv)) {
        return xa_air_w13b_put_attr(tattrs0, "abi", abiv, nullptr);
      } else if (al_truthy(is_tc) && (!(al_is_null(xa_air_v_get_attr(tattrs0, "abi"))))) {
        return xa_air_w13b_drop_attr(tattrs0, "abi", nullptr);
      } else {
        return tattrs0;
      }
    }();
    const auto ntm = xa_air_mk_term(xa_air_term_op(tm), targs2, xa_air_term_src(tm), tattrs1);
    const auto ninsts = [&]() -> AlVal {
      if (al_is_null(al_nth(int64_t{0}, ur))) {
        return al_head(ir);
      } else {
        return xa_air_list_to_vec(
          xa_append_fast(
            xa_air_w13b_vec_to_list(al_head(ir), int64_t{0}, al_len(al_head(ir)), nullptr),
            al_reverse(al_nth(int64_t{0}, ur))
          )
        );
      }
    }();
    const auto nblk = xa_air_mk_blk(
      xa_air_blk_id(blk),
      xa_air_blk_name(blk),
      bparams,
      ninsts,
      ntm,
      xa_air_blk_attrs(blk)
    );
    return xa_air_w13b_rw_blks(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      pset,
      sub,
      pm_self,
      promo_m,
      abi_m,
      vt,
      al_nth(int64_t{2}, ur),
      al_cons(nblk, acc)
    );
  }
}

/// Build `abi-m` (`callee-name -> (convs (params ...) (rets ...))`) from finalized `v2m` and `rmvm`.
[[nodiscard]] AlVal xa_air_w13b_build_abi_map(auto funcs, auto v2m, auto rmvm, auto acc) {
  if (al_is_null(funcs)) {
    return acc;
  } else {
    const auto fn = al_head(funcs);
    const auto nm = xa_air_fn_name(fn);
    const auto v2e = xa_air_w13b_mget(v2m, nm);
    const auto rmve = xa_air_w13b_mget(rmvm, nm);
    if (al_is_null(v2e) && al_is_null(rmve)) {
      return xa_air_w13b_build_abi_map(al_tail(funcs), v2m, rmvm, acc);
    } else {
      const auto params = al_if(((!al_is_null(v2e)) && (!(al_eq(v2e, true)))), [&]() { return xa_air_w13b_rewrite_params(xa_air_fn_params(fn), int64_t{0}, v2e, nullptr); }, [&]() { return xa_air_fn_params(fn); });
      const auto preps = al_reverse(xa_air_int_param_types(params, nullptr));
      const auto rreps = xa_air_fn_rets(fn);
      const auto c0 = al_if(al_is_null(rmve), [&]() { return nullptr; }, [&]() { return al_list(al_sym("raw-mv")); });
      const auto convs = al_if(al_is_null(v2e), [&]() { return c0; }, [&]() { return al_cons(al_sym("raw-f64-v2"), c0); });
      const auto abiv = al_list(convs, al_cons(al_sym("params"), preps), al_cons(al_sym("rets"), rreps));
      return xa_air_w13b_build_abi_map(al_tail(funcs), v2m, rmvm, al_put(acc, nm, abiv));
    }
  }
}

/// Rewrite every function in `funcs` with W13-B attributes, promoted f64 params, and call-site `(attr abi ...)` clauses.
[[nodiscard]] AlVal xa_air_w13b_rw_fns(auto funcs, auto v2m, auto rmvm, auto abi_m, auto acc) {
  if (al_is_null(funcs)) {
    return al_reverse(acc);
  } else {
    const auto fn = al_head(funcs);
    const auto nm = xa_air_fn_name(fn);
    const auto v2e = xa_air_w13b_mget(v2m, nm);
    const auto rmve = xa_air_w13b_mget(rmvm, nm);
    const auto blks = xa_air_fn_blocks(fn);
    const auto pset = al_if(((!al_is_null(v2e)) && (!(al_eq(v2e, true)))), [&]() { return xa_air_w13b_promo_name_set(al_map_keys(v2e), v2e, AlMap{}); }, [&]() { return AlMap{}; });
    const auto sub = al_if((al_len(pset) == int64_t{0}), [&]() { return AlMap{}; }, [&]() { return xa_air_w13b_collect_unbox_sub(blks, int64_t{0}, al_len(blks), pset, AlMap{}); });
    const auto nblks = xa_air_w13b_rw_blks(
      blks,
      int64_t{0},
      al_len(blks),
      pset,
      sub,
      v2e,
      v2m,
      abi_m,
      xa_air_fn_valtbl(fn),
      int64_t{0},
      nullptr
    );
    const auto nparams = al_if(((!al_is_null(v2e)) && (!(al_eq(v2e, true)))), [&]() { return xa_air_w13b_rewrite_params(xa_air_fn_params(fn), int64_t{0}, v2e, nullptr); }, [&]() { return xa_air_fn_params(fn); });
    const auto a0 = xa_air_fn_attrs(fn);
    const auto a1 = [&]() -> AlVal {
      if (!al_is_null(v2e)) {
        return xa_air_w13b_add_flag(a0, "raw-f64-v2");
      } else if (al_truthy(xa_air_v_has_attr_p(a0, "raw-f64-v2"))) {
        return xa_air_w13b_drop_flag(a0, "raw-f64-v2", nullptr);
      } else {
        return a0;
      }
    }();
    const auto a2 = [&]() -> AlVal {
      if (!al_is_null(rmve)) {
        return xa_air_w13b_add_flag(xa_air_w13b_add_flag(a1, "closed-world"), "raw-mv");
      } else if (al_truthy(xa_air_v_has_attr_p(a1, "raw-mv"))) {
        return xa_air_w13b_drop_flag(a1, "raw-mv", nullptr);
      } else {
        return a1;
      }
    }();
    const auto fn1 = xa_air_mk_fn(
      nm,
      nparams,
      xa_air_fn_rets(fn),
      xa_air_fn_effects(fn),
      xa_air_fn_caps(fn),
      nblks,
      xa_air_fn_valtbl(fn),
      xa_air_fn_valord(fn),
      xa_air_fn_blkidx(fn),
      a2
    );
    const auto fn2 = xa_air_opt_rebuild_fn(fn1, nblks);
    return xa_air_w13b_rw_fns(al_tail(funcs), v2m, rmvm, abi_m, al_cons(fn2, acc));
  }
}

/// Module-wide AIR-H W13-B promotion pass: promotes closed-world `>8 f64` (`raw-f64-v2`, Tier 1/Tier 2) and
/// direct-only multi-value (`raw-mv`) functions, and attaches `(attr abi ...)` to every direct call targeting them.
[[nodiscard]] AlVal xa_air_w13b_promote_mod(auto funcs, [[maybe_unused]] auto data_kinds) {
  if (al_is_null(funcs)) {
    return funcs;
  } else {
    const auto fm = xa_air_sroa_fn_map(funcs, AlMap{});
    const auto sc = xa_air_w13b_scan_mod(funcs, fm, al_list(AlMap{}, AlMap{}, AlMap{}, AlMap{}));
    const auto cl = xa_air_w13b_classify_fns(
      funcs,
      al_nth(int64_t{0}, sc),
      al_nth(int64_t{1}, sc),
      al_nth(int64_t{3}, sc),
      AlMap{},
      AlMap{}
    );
    const auto v2m = al_head(cl);
    const auto rmvm = xa_air_w13b_rmv_fix(
      al_tail(cl),
      al_nth(int64_t{2}, sc),
      al_fx_add(al_len(al_tail(cl)), int64_t{2})
    );
    if ((al_len(v2m) == int64_t{0}) &&
      (al_len(rmvm) == int64_t{0}) &&
      (!al_truthy(xa_air_w13b_any_tagged_p(funcs)))) {
      return funcs;
    } else {
      const auto abi_m = xa_air_w13b_build_abi_map(funcs, v2m, rmvm, AlMap{});
      return xa_air_w13b_rw_fns(funcs, v2m, rmvm, abi_m, nullptr);
    }
  }
}

/// Audit one runtime AIR function `fn` for B3 cold-sink eligibility from its actual AIR-L body:
/// (1) returns `()` (noreturn error routine), (2) never stores any parameter (or alias) into heap memory via
/// `l.store` / `l.store.wb`, (3) never returns a parameter via `ret`.
[[nodiscard]] AlVal xa_air_w13b_audit_sink_fn(auto fn) {
  if (!(al_is_pair(fn) && al_eq(al_head(fn), al_sym("air-fn")) && al_is_null(xa_air_fn_rets(fn)))) {
    return nullptr;
  } else {
    const auto pnames = xa_air_w13b_param_name_set(xa_air_fn_params(fn), AlMap{});
    const auto blks = xa_air_fn_blocks(fn);
    return xa_air_w13b_audit_sink_blks(blks, int64_t{0}, al_len(blks), pnames);
  }
}

/// Collect parameter names of `params` into a map.
[[nodiscard]] AlVal xa_air_w13b_param_name_set(auto params, auto acc) {
  if (al_is_null(params)) {
    return acc;
  } else {
    return xa_air_w13b_param_name_set(
      al_tail(params),
      al_put(acc, al_str(xa_air_v_param_name(al_head(params))), true)
    );
  }
}

/// Check all blocks of a candidate B3 sink AIR function: no heap store of a param/alias, no non-empty `ret`.
[[nodiscard]] AlVal xa_air_w13b_audit_sink_blks(auto blks, auto b, auto nb, auto pset) {
  if (b >= nb) {
    return true;
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto tm = xa_air_blk_term(blk);
    const auto top = al_str(xa_air_term_op(tm));
    if (al_equal(top, "ret") && al_is_pair(xa_air_term_args(tm))) {
      return nullptr;
    } else if (!(al_truthy(xa_air_w13b_audit_sink_insts(insts, int64_t{0}, al_len(insts), pset)))) {
      return nullptr;
    } else {
      return xa_air_w13b_audit_sink_blks(blks, al_fx_add(b, int64_t{1}), nb, pset);
    }
  }
}

/// Check one block's instructions for heap stores of any variable in `pset` (propagating aliases).
[[nodiscard]] AlVal xa_air_w13b_audit_sink_insts(auto insts, auto i, auto n, auto pset) {
  if (i >= n) {
    return true;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    const auto dsts = xa_air_inst_dsts(ins);
    const auto is_store = (al_equal(op, "l.store") || al_equal(op, "l.store.wb"));
    const auto val_op = [&]() -> AlVal {
      if (al_truthy(is_store) &&
        al_is_pair(args) &&
        al_is_pair(al_tail(args)) &&
        al_is_pair(al_tail(al_tail(args)))) {
        return al_nth(al_fx_sub(xa_list_len(args), int64_t{1}), args);
      } else {
        return nullptr;
      }
    }();
    const auto bad_store = ((!al_is_null(val_op)) &&
      al_eq(xa_air_v_op_tag(val_op), al_sym("var")) &&
      al_has(pset, al_str(xa_air_v_op_arg1(val_op))));
    const auto is_alias = ((al_equal(op, "l.bitcast") || al_equal(op, "l.val.bits") || al_equal(op, "h.refine")) &&
      al_is_pair(args) &&
      al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var")) &&
      al_has(pset, al_str(xa_air_v_op_arg1(al_head(args)))));
    const auto pset1 = al_if((al_truthy(is_alias) && al_is_pair(dsts)), [&]() { return al_put(pset, al_str(xa_air_v_dst_name(al_head(dsts))), true); }, [&]() { return pset; });
    if (al_truthy(bad_store)) {
      return nullptr;
    } else {
      return xa_air_w13b_audit_sink_insts(insts, al_fx_add(i, int64_t{1}), n, pset1);
    }
  }
}

/// Audit every routine in `sinks` against its real AIR-L body in `rt-fm`, returning list of failing names.
[[nodiscard]] AlVal xa_air_w13b_audit_sink_list(auto sinks, auto rt_fm, auto errs) {
  if (al_is_null(sinks)) {
    return errs;
  } else {
    const auto s = al_head(sinks);
    const auto fn = al_if(al_has(rt_fm, s), [&]() { return al_get(rt_fm, s); }, [&]() { return nullptr; });
    return xa_air_w13b_audit_sink_list(
      al_tail(sinks),
      rt_fm,
      al_if(((!al_is_null(fn)) && al_truthy(xa_air_w13b_audit_sink_fn(fn))), [&]() { return errs; }, [&]() { return al_cons(al_cat("b3-sink-air-audit-failed:", s), errs); })
    );
  }
}

/// SSA variable name of operand `o`, or nil.
// local
[[nodiscard]] AlVal xa_air_vsum_var(auto o) {
  if (al_is_pair(o) && al_eq(xa_air_v_op_tag(o), al_sym("var"))) {
    return xa_air_v_op_arg1(o);
  } else {
    return nullptr;
  }
}

/// Integer immediate value of operand `o` (non-f64), or nil.
// local
[[nodiscard]] AlVal xa_air_vsum_imm(auto o) {
  if (al_is_pair(o) &&
    al_eq(xa_air_v_op_tag(o), al_sym("imm-i")) &&
    al_is_int(xa_air_v_op_arg1(o)) &&
    (!al_is_f64(xa_air_v_op_arg1(o)))) {
    return xa_air_v_op_arg1(o);
  } else {
    return nullptr;
  }
}

/// `(var . imm)` for commutative `(l.and v k)` / `(l.and k v)` instruction `ins`, else nil.
// local
[[nodiscard]] AlVal xa_air_vsum_and_vk(auto ins) {
  if (!(al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.and"))) {
    return nullptr;
  } else {
    const auto as = xa_air_inst_args(ins);
    const auto v0 = al_if((xa_list_len(as) == int64_t{2}), [&]() { return xa_air_vsum_var(al_nth(int64_t{0}, as)); }, [&]() { return nullptr; });
    const auto v1 = al_if((xa_list_len(as) == int64_t{2}), [&]() { return xa_air_vsum_var(al_nth(int64_t{1}, as)); }, [&]() { return nullptr; });
    const auto k0 = al_if((xa_list_len(as) == int64_t{2}), [&]() { return xa_air_vsum_imm(al_nth(int64_t{0}, as)); }, [&]() { return nullptr; });
    const auto k1 = al_if((xa_list_len(as) == int64_t{2}), [&]() { return xa_air_vsum_imm(al_nth(int64_t{1}, as)); }, [&]() { return nullptr; });
    if ((!al_is_null(v0)) && (!al_is_null(k1))) {
      return al_cons(v0, k1);
    } else if ((!al_is_null(v1)) && (!al_is_null(k0))) {
      return al_cons(v1, k0);
    } else {
      return nullptr;
    }
  }
}

/// Header subtag (`hdr & 248`) of a heap-object kind string, or -1 for tag-only/unknown kinds.
// local
[[nodiscard]] AlVal xa_air_licm_kind_subtag(auto k) {
  if (al_equal(k, "f64-vec")) {
    return int64_t{56};
  } else if (al_equal(k, "f32-vec")) {
    return int64_t{88};
  } else if (al_equal(k, "i64-vec")) {
    return int64_t{136};
  } else if (al_equal(k, "i32-vec")) {
    return int64_t{184};
  } else if (al_equal(k, "u8-vec")) {
    return int64_t{248};
  } else if (al_equal(k, "map")) {
    return int64_t{168};
  } else if (al_equal(k, "strbuf")) {
    return int64_t{208};
  } else {
    return int64_t{-1};
  }
}

/// True when `c` tests `(l.eq (l.and (l.val.bits vn) 7) want-tag)` (or subtag `(l.load i64 vn' -5) & 248 == want-sub`).
// local
[[nodiscard]] AlVal xa_air_licm_guard_proves_p(auto c, auto vn, auto want_tag, auto want_sub, auto blocks, auto valtbl) {
  const auto site = al_if(al_truthy(xa_air_opt_licm_var_p(c)), [&]() { return xa_air_opt_licm_site(al_nth(int64_t{1}, c), valtbl, blocks); }, [&]() { return nullptr; });
  const auto ins = al_if(al_is_pair(site), [&]() { return al_nth(int64_t{1}, site); }, [&]() { return nullptr; });
  const auto as = al_if(((!al_is_null(ins)) && al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.eq")), [&]() { return xa_air_inst_args(ins); }, [&]() { return nullptr; });
  const auto want = al_if((want_sub >= int64_t{0}), [&]() { return want_sub; }, [&]() { return want_tag; });
  const auto x = [&]() -> AlVal {
    if (!(xa_list_len(as) == int64_t{2})) {
      return nullptr;
    } else if (al_equal(xa_air_vsum_imm(al_nth(int64_t{1}, as)), want)) {
      return al_nth(int64_t{0}, as);
    } else if (al_equal(xa_air_vsum_imm(al_nth(int64_t{0}, as)), want)) {
      return al_nth(int64_t{1}, as);
    } else {
      return nullptr;
    }
  }();
  const auto asite = al_if(al_truthy(xa_air_opt_licm_var_p(x)), [&]() { return xa_air_opt_licm_site(al_nth(int64_t{1}, x), valtbl, blocks); }, [&]() { return nullptr; });
  const auto ains = al_if(al_is_pair(asite), [&]() { return al_nth(int64_t{1}, asite); }, [&]() { return nullptr; });
  const auto avk = al_if(al_is_null(ains), [&]() { return nullptr; }, [&]() { return xa_air_vsum_and_vk(ains); });
  const auto ssite = [&]() -> AlVal {
    if ((!al_is_null(avk)) &&
      al_equal(al_tail(avk), ((want_sub >= int64_t{0}) ? int64_t{248} : int64_t{7}))) {
      return xa_air_opt_licm_site(al_head(avk), valtbl, blocks);
    } else {
      return nullptr;
    }
  }();
  const auto sins = al_if(al_is_pair(ssite), [&]() { return al_nth(int64_t{1}, ssite); }, [&]() { return nullptr; });
  const auto sop = al_if(al_is_null(sins), [&]() { return ""; }, [&]() { return xa_air_opt_licm_opstr(xa_air_inst_op(sins)); });
  const auto sas = al_if(al_is_null(sins), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(sins); });
  if (al_is_null(sins)) {
    return nullptr;
  } else if (want_sub < int64_t{0}) {
    return (al_equal(sop, "l.val.bits") && al_equal(xa_air_vsum_var(al_head(sas)), vn));
  } else if (al_equal(sop, "l.load") &&
    (xa_list_len(sas) == int64_t{3}) &&
    al_equal(xa_air_vsum_imm(al_nth(int64_t{2}, sas)), int64_t{-5}) &&
    (!(al_is_null(xa_air_vsum_var(al_nth(int64_t{1}, sas)))))) {
    const auto lv = xa_air_vsum_var(al_nth(int64_t{1}, sas));
    const auto rs = al_if(al_equal(lv, vn), [&]() { return nullptr; }, [&]() { return xa_air_opt_licm_site(lv, valtbl, blocks); });
    const auto ri = al_if(al_is_pair(rs), [&]() { return al_nth(int64_t{1}, rs); }, [&]() { return nullptr; });
    return (al_equal(lv, vn) ||
      ((!al_is_null(ri)) &&
        al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ri)), "h.refine") &&
        al_equal(xa_air_vsum_var(al_head(xa_air_inst_args(ri))), vn)));
  } else {
    return nullptr;
  }
}

/// True when a strict dominator of block `b` proved tag/subtag fact `(want-tag, want-sub)` on `vn` along a sole-pred chain.
// local
[[nodiscard]] AlVal xa_air_licm_dom_guard_p(auto vn, int64_t want_tag, int64_t want_sub, int64_t b, auto blocks, auto blkidx, auto preds_m, auto idom, auto valtbl, int64_t n) {
  const auto p = al_if(al_is_null(idom), [&]() { return nullptr; }, [&]() { return al_get(idom, b); });
  const auto tm = al_if((al_is_null(p) || (p == b) || (n <= int64_t{0})), [&]() { return nullptr; }, [&]() { return xa_air_blk_term(al_vec_ref(blocks, p)); });
  const auto as = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
  if (al_is_null(tm)) {
    return nullptr;
  } else if (al_equal(xa_air_opt_licm_opstr(xa_air_term_op(tm)), "br") &&
    (xa_list_len(as) == int64_t{3}) &&
    al_is_pair(al_nth(int64_t{1}, as)) &&
    al_eq(al_head(al_nth(int64_t{1}, as)), al_sym("blk-ref")) &&
    al_equal(al_get(blkidx, al_nth(int64_t{1}, al_nth(int64_t{1}, as))), b) &&
    (!(al_equal(al_get(blkidx, al_nth(int64_t{1}, al_nth(int64_t{2}, as))), b))) &&
    al_equal(al_get(preds_m, b), al_list(p)) &&
    al_truthy(xa_air_licm_guard_proves_p(
      al_nth(int64_t{0}, as),
      vn,
      want_tag,
      want_sub,
      blocks,
      valtbl
    ))) {
    return true;
  } else {
    return xa_air_licm_dom_guard_p(
      vn,
      want_tag,
      want_sub,
      p,
      blocks,
      blkidx,
      preds_m,
      idom,
      valtbl,
      al_fx_sub(n, int64_t{1})
    );
  }
}

/// True when every fact in `need` is proven for preheader variable `vn` at `pre` by its own facts or a strict
/// dominating tag/subtag guard (never uses the header-parameter `pre-jump` shortcut).
// local
[[nodiscard]] AlVal xa_air_opt_licm_facts_proved_at_pre_p(auto need, auto vn, auto pre, auto blocks, auto blkidx, auto preds_m, auto idom, auto valtbl) {
  const auto have = xa_air_opt_licm_facts_of(vn, valtbl);
  if (al_truthy(xa_air_opt_licm_facts_sub_p(need, have))) {
    return true;
  } else if (al_is_null(idom) || (!al_is_int(pre))) {
    return nullptr;
  } else {
    return xa_air_licm_facts_dom_all_p(
      need,
      have,
      vn,
      al_narrow<int64_t>(pre),
      blocks,
      blkidx,
      preds_m,
      idom,
      valtbl
    );
  }
}

/// True when every fact in `need` holds for a loop-invariant header parameter's preheader value `vn` at `pre`.
[[nodiscard]] AlVal xa_air_opt_licm_facts_at_pre_p(auto need, auto vn, auto pre, auto blocks, auto blkidx, auto preds_m, auto idom, auto valtbl) {
  if (al_truthy(xa_air_opt_licm_facts_proved_at_pre_p(
    need,
    vn,
    pre,
    blocks,
    blkidx,
    preds_m,
    idom,
    valtbl
  ))) {
    return true;
  } else if ((!al_is_null(idom)) &&
    al_is_int(pre) &&
    al_truthy(xa_air_opt_licm_pre_jump_p(pre, blocks)) &&
    (!(al_truthy(xa_air_opt_licm_tag_p(need, "len-of"))))) {
    return true;
  } else {
    return nullptr;
  }
}

/// Check each fact of `need` against `have` or a strict dominating guard above `pre`.
// local
[[nodiscard]] AlVal xa_air_licm_facts_dom_all_p(auto need, auto have, auto vn, int64_t pre, auto blocks, auto blkidx, auto preds_m, auto idom, auto valtbl) {
  if (al_is_null(need)) {
    return true;
  } else {
    const auto f = al_head(need);
    const auto ok = [&]() -> AlVal {
      if (al_truthy(xa_air_opt_list_has_eq_p(have, f))) {
        return true;
      } else if (al_equal(f, "fix") || al_equal(f, al_list("tag", int64_t{0}))) {
        return xa_air_licm_dom_guard_p(
          vn,
          int64_t{0},
          int64_t{-1},
          pre,
          blocks,
          blkidx,
          preds_m,
          idom,
          valtbl,
          int64_t{32}
        );
      } else if (al_is_pair(f) && al_equal(al_head(f), "kind") && al_is_pair(al_tail(f))) {
        const auto k = al_nth(int64_t{1}, f);
        if (al_equal(k, "string")) {
          return xa_air_licm_dom_guard_p(
            vn,
            int64_t{2},
            int64_t{-1},
            pre,
            blocks,
            blkidx,
            preds_m,
            idom,
            valtbl,
            int64_t{32}
          );
        } else {
          const auto st = xa_air_licm_kind_subtag(k);
          return al_and(
            (st >= int64_t{0}),
            [&]() -> AlVal {
              return xa_air_licm_dom_guard_p(
                vn,
                int64_t{-1},
                st,
                pre,
                blocks,
                blkidx,
                preds_m,
                idom,
                valtbl,
                int64_t{32}
              );
            }
          );
        }
      } else {
        return nullptr;
      }
    }();
    if (al_truthy(ok)) {
      return xa_air_licm_facts_dom_all_p(
        al_tail(need),
        have,
        vn,
        pre,
        blocks,
        blkidx,
        preds_m,
        idom,
        valtbl
      );
    } else {
      return nullptr;
    }
  }
}

/// Proven container kind required by pure read-only vector-sum runtime callee `rtn`, else nil.
// local
[[nodiscard]] AlVal xa_air_vsum_rt_kind(auto rtn) {
  if (al_equal(rtn, "rt_b_i64_vec_sum")) {
    return "i64-vec";
  } else if (al_equal(rtn, "rt_b_i32_vec_sum")) {
    return "i32-vec";
  } else if (al_equal(rtn, "rt_b_f64_vec_sum") || al_equal(rtn, "rt_b_f64_vec_sum_u")) {
    return "f64-vec";
  } else if (al_equal(rtn, "rt_b_f32_vec_sum")) {
    return "f32-vec";
  } else if (al_equal(rtn, "rt_b_u8_vec_sum")) {
    return "u8-vec";
  } else {
    return nullptr;
  }
}

/// True when instruction `ins` is a 1-arg pure vector-sum `call.rt` returning a single value.
// local
[[nodiscard]] AlVal xa_air_vsum_inst_p(auto ins) {
  const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
  const auto as = xa_air_inst_args(ins);
  const auto ds = xa_air_inst_dsts(ins);
  return al_and(
    al_equal(op, "call.rt"),
    [&]() -> AlVal {
      return al_and(
        (xa_list_len(as) == int64_t{2}),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(ds),
            [&]() -> AlVal {
              return al_and(
                al_is_null(al_tail(ds)),
                [&]() -> AlVal {
                  return al_and(
                    xa_air_opt_licm_var_p(al_nth(int64_t{1}, as)),
                    [&]() -> AlVal {
                      return (!al_is_null(xa_air_vsum_rt_kind(xa_air_v_callee_name(as))));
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

/// Cheap pre-screen: true when any block of `blocks[b..nb)` contains a pure vector-sum `call.rt`.
// local
[[nodiscard]] AlVal xa_air_vsum_any_p(std::vector<AlVal> blocks, int64_t b, int64_t nb, int64_t i) {
  if (b >= nb) {
    return nullptr;
  } else if (i >= al_len(xa_air_blk_insts(al_vec_ref(blocks, b)))) {
    return xa_air_vsum_any_p(blocks, al_fx_add(b, int64_t{1}), nb, int64_t{0});
  } else if (al_truthy(xa_air_vsum_inst_p(al_vec_ref(xa_air_blk_insts(al_vec_ref(blocks, b)), i)))) {
    return true;
  } else {
    return xa_air_vsum_any_p(blocks, b, nb, al_fx_add(i, int64_t{1}));
  }
}

/// True when every instruction in `bids` is read-only (no store/alloc/barrier/write-call; allows `vsum` & `hash_seed`).
// local
[[nodiscard]] AlVal xa_air_vsum_ro_loop_p(auto bids, std::vector<AlVal> blocks) {
  if (al_is_null(bids)) {
    return true;
  } else {
    const auto blk = al_vec_ref(blocks, al_head(bids));
    const auto is = xa_air_blk_insts(blk);
    const auto tm = xa_air_blk_term(blk);
    const auto ti = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_op_info(xa_air_opt_licm_opstr(xa_air_term_op(tm))); });
    return al_and(
      (!al_is_null(ti)),
      [&]() -> AlVal {
        return al_and(
          (al_nth(int64_t{4}, ti) == int64_t{0}),
          [&]() -> AlVal {
            return al_and(
              xa_air_vsum_ro_insts_p(is, int64_t{0}, al_len(is)),
              [&]() -> AlVal {
                return xa_air_vsum_ro_loop_p(al_tail(bids), blocks);
              }
            );
          }
        );
      }
    );
  }
}

/// Instruction loop backing `xa-air-vsum-ro-loop-p`.
// local
[[nodiscard]] AlVal xa_air_vsum_ro_insts_p(std::vector<AlVal> is, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else {
    const auto ins = al_vec_ref(is, i);
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    const auto info = xa_air_op_info(op);
    const auto ok = [&]() -> AlVal {
      if (al_truthy(xa_air_vsum_inst_p(ins))) {
        return true;
      } else if (al_equal(op, "call.rt") &&
        al_equal(xa_air_v_callee_name(xa_air_inst_args(ins)), "rt_w1d_hash_seed")) {
        return true;
      } else if (al_is_null(info) ||
        al_string_eq_at(op, int64_t{0}, "call") ||
        (!((al_nth(int64_t{5}, info) & int64_t{1022}) == int64_t{0}))) {
        return nullptr;
      } else {
        return ((al_nth(int64_t{4}, info) & int64_t{478}) == int64_t{0});
      }
    }();
    if (al_truthy(ok)) {
      return xa_air_vsum_ro_insts_p(is, al_fx_add(i, int64_t{1}), n);
    } else {
      return nullptr;
    }
  }
}

/// True when every instruction in `is[i..n)` is pure and non-trapping (effect mask 0).
// local
[[nodiscard]] AlVal xa_air_vsum_pure_insts_p(std::vector<AlVal> is, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto inf = xa_air_op_info(xa_air_opt_licm_opstr(xa_air_inst_op(al_vec_ref(is, i))));
    return ((!al_is_null(inf)) &&
      (al_nth(int64_t{4}, inf) == int64_t{0}) &&
      (al_nth(int64_t{5}, inf) == int64_t{0}));
  }())) {
    return xa_air_vsum_pure_insts_p(is, al_fx_add(i, int64_t{1}), n);
  } else {
    return nullptr;
  }
}

/// First hoistable `vsum` instruction index in `is[i..n)` ahead of any effectful op, else -1.
// local
[[nodiscard]] int64_t xa_air_vsum_find_idx(std::vector<AlVal> is, int64_t i, int64_t n, auto ps, auto body, auto entry_p, auto pre, auto blocks, auto blkidx, auto preds_m, auto idom, auto valtbl) {
  if (i >= n) {
    return int64_t{-1};
  } else {
    const auto ins = al_vec_ref(is, i);
    const auto inf = xa_air_op_info(xa_air_opt_licm_opstr(xa_air_inst_op(ins)));
    if (al_truthy(xa_air_vsum_inst_p(ins))) {
      const auto vn = al_nth(int64_t{1}, al_nth(int64_t{1}, xa_air_inst_args(ins)));
      const auto knd = xa_air_vsum_rt_kind(xa_air_v_callee_name(xa_air_inst_args(ins)));
      const auto mo = al_if(al_has(ps, vn), [&]() { return al_get(ps, vn); }, [&]() { return al_list(al_sym("var"), vn); });
      const auto mv = al_if(al_truthy(xa_air_opt_licm_var_p(mo)), [&]() { return al_nth(int64_t{1}, mo); }, [&]() { return nullptr; });
      const auto db = [&]() -> AlVal {
        if (al_is_null(mv)) {
          return nullptr;
        } else {
          const auto s = xa_air_opt_licm_site(mv, valtbl, blocks);
          if (al_is_pair(s)) {
            return al_nth(int64_t{0}, s);
          } else {
            return nullptr;
          }
        }
      }();
      const auto ok = [&]() -> AlVal {
        if (al_truthy(entry_p)) {
          return al_and(
            (!al_is_null(mv)),
            [&]() -> AlVal {
              return al_and(
                al_has(ps, vn),
                [&]() -> AlVal {
                  return xa_air_opt_licm_facts_sub_p(
                    al_list(al_list("kind", knd)),
                    xa_air_opt_licm_facts_of(mv, valtbl)
                  );
                }
              );
            }
          );
        } else {
          return al_and(
            (!al_is_null(mv)),
            [&]() -> AlVal {
              return al_and(
                al_is_int(db),
                [&]() -> AlVal {
                  return al_and(
                    (!(al_has(body, db))),
                    [&]() -> AlVal {
                      return xa_air_opt_licm_facts_proved_at_pre_p(
                        al_list(al_list("kind", knd)),
                        mv,
                        pre,
                        blocks,
                        blkidx,
                        preds_m,
                        idom,
                        valtbl
                      );
                    }
                  );
                }
              );
            }
          );
        }
      }();
      if (al_truthy(ok)) {
        return i;
      } else {
        return int64_t{-1};
      }
    } else if ((!al_is_null(inf)) &&
      (al_nth(int64_t{4}, inf) == int64_t{0}) &&
      (al_nth(int64_t{5}, inf) == int64_t{0})) {
      return xa_air_vsum_find_idx(
        is,
        al_fx_add(i, int64_t{1}),
        n,
        ps,
        body,
        entry_p,
        pre,
        blocks,
        blkidx,
        preds_m,
        idom,
        valtbl
      );
    } else {
      return int64_t{-1};
    }
  }
}

/// Clone pure instructions `is[i..n)` with fresh names (`pfx`), updating substitution `sm`: `(rev-insts . sm)`.
// local
[[nodiscard]] AlVal xa_air_vsum_clone_insts(std::vector<AlVal> is, int64_t i, int64_t n, auto pfx, auto valtbl, auto sm, auto acc) {
  if (i >= n) {
    return al_cons(al_reverse(acc), sm);
  } else {
    const auto ins = xa_air_opt_subst_inst(al_vec_ref(is, i), sm);
    const auto ds = xa_air_inst_dsts(ins);
    const auto d0 = al_if(al_is_pair(ds), [&]() { return al_head(ds); }, [&]() { return nullptr; });
    const auto nn = al_if(al_is_null(d0), [&]() { return nullptr; }, [&]() { return xa_air_opt_licm_fresh(al_nth(int64_t{0}, d0), pfx, int64_t{0}, valtbl, sm); });
    const auto nins = [&]() -> AlVal {
      if (al_is_null(d0)) {
        return ins;
      } else {
        return xa_air_mk_inst(
          al_list(al_list(nn, al_nth(int64_t{1}, d0))),
          xa_air_inst_op(ins),
          xa_air_inst_args(ins),
          xa_air_inst_facts(ins),
          xa_air_inst_src(ins),
          xa_air_inst_attrs(ins)
        );
      }
    }();
    return xa_air_vsum_clone_insts(
      is,
      al_fx_add(i, int64_t{1}),
      n,
      pfx,
      valtbl,
      al_if(al_is_null(d0), [&]() { return sm; }, [&]() { return al_put(sm, al_nth(int64_t{0}, d0), al_list(al_sym("var"), nn)); }),
      al_cons(nins, acc)
    );
  }
}

/// Parameter substitution map binding header `params` to `eargs`.
// local
[[nodiscard]] AlVal xa_air_vsum_bind_map(auto params, auto eargs, auto sm) {
  if (al_is_null(params) || al_is_null(eargs)) {
    return sm;
  } else {
    return xa_air_vsum_bind_map(
      al_tail(params),
      al_tail(eargs),
      al_put(sm, al_nth(int64_t{0}, al_head(params)), al_head(eargs))
    );
  }
}

/// Rewrite terminator `tm` replacing target block name `old-nm` with `(blk-ref new-nm nil)`.
// local
[[nodiscard]] AlVal xa_air_vsum_retarget_term(auto tm, auto old_nm, auto new_nm) {
  return xa_air_mk_term(
    xa_air_term_op(tm),
    xa_air_vsum_retarget_ops(xa_air_term_args(tm), old_nm, new_nm, nullptr),
    xa_air_term_src(tm),
    xa_air_term_attrs(tm)
  );
}

/// Operand list helper for `xa-air-vsum-retarget-term` (retargets both direct `blk-ref` and `sw-arm` targets).
// local
[[nodiscard]] AlVal xa_air_vsum_retarget_ops(auto ops, auto old_nm, auto new_nm, auto acc) {
  if (al_is_null(ops)) {
    return al_reverse(acc);
  } else {
    const auto o = al_head(ops);
    const auto o2 = [&]() -> AlVal {
      if (al_is_pair(o) &&
        al_eq(al_head(o), al_sym("blk-ref")) &&
        al_equal(al_nth(int64_t{1}, o), old_nm)) {
        return al_list(al_sym("blk-ref"), new_nm, nullptr);
      } else if (al_is_pair(o) &&
        al_eq(al_head(o), al_sym("sw-arm")) &&
        al_is_pair(al_nth(int64_t{2}, o)) &&
        al_eq(al_head(al_nth(int64_t{2}, o)), al_sym("blk-ref")) &&
        al_equal(al_nth(int64_t{1}, al_nth(int64_t{2}, o)), old_nm)) {
        return al_list(
          al_sym("sw-arm"),
          al_nth(int64_t{1}, o),
          al_list(al_sym("blk-ref"), new_nm, nullptr)
        );
      } else {
        return o;
      }
    }();
    return xa_air_vsum_retarget_ops(al_tail(ops), old_nm, new_nm, al_cons(o2, acc));
  }
}

/// Attempt zero-speculation guarded preheader hoisting of one pure `*_vec_sum` call in natural loop `h`.
// local
[[nodiscard]] AlVal xa_air_vsum_try_loop(auto fn, auto h, auto hm, auto preds_m, auto rn, auto rpo, auto idom, auto blocks, auto blkidx, auto valtbl) {
  const auto body = xa_air_opt_licm_body_wl(al_get(hm, h), al_put(AlMap{}, h, true), preds_m, rn);
  const auto bids = xa_air_opt_licm_body_order(rpo, body, nullptr);
  const auto outs = xa_air_opt_licm_outside_preds(al_get(preds_m, h), body, nullptr);
  const auto entry_p = ((h == int64_t{0}) && al_is_null(outs));
  const auto pre = [&]() -> AlVal {
    if (al_truthy(entry_p)) {
      return al_sym("entry");
    } else if ((!(h == int64_t{0})) && al_is_pair(outs) && al_is_null(al_tail(outs))) {
      return al_head(outs);
    } else {
      return nullptr;
    }
  }();
  const auto hblk = al_vec_ref(blocks, h);
  const auto hnm = xa_air_blk_name(hblk);
  const auto htm = xa_air_blk_term(hblk);
  const auto htas = al_if(al_is_null(htm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(htm); });
  const auto pre_args = al_if(al_is_int(pre), [&]() { return xa_air_opt_licm_edge_args(al_list(pre), blocks, hnm, nullptr); }, [&]() { return nullptr; });
  const auto br_ok = al_and(
    al_or(
      entry_p,
      [&]() -> AlVal {
        return (al_is_int(pre) && (xa_list_len(pre_args) == int64_t{1}));
      }
    ),
    [&]() -> AlVal {
      return al_and(
        (!al_is_null(htm)),
        [&]() -> AlVal {
          return al_and(
            al_equal(xa_air_opt_licm_opstr(xa_air_term_op(htm)), "br"),
            [&]() -> AlVal {
              return al_and(
                (xa_list_len(htas) == int64_t{3}),
                [&]() -> AlVal {
                  return al_and(
                    al_is_null(al_nth(int64_t{2}, al_nth(int64_t{1}, htas))),
                    [&]() -> AlVal {
                      return al_and(
                        al_is_null(al_nth(int64_t{2}, al_nth(int64_t{2}, htas))),
                        [&]() -> AlVal {
                          return al_and(
                            xa_air_vsum_pure_insts_p(
                              xa_air_blk_insts(hblk),
                              int64_t{0},
                              al_len(xa_air_blk_insts(hblk))
                            ),
                            [&]() -> AlVal {
                              return xa_air_vsum_ro_loop_p(bids, al_narrow<std::vector<AlVal>>(blocks));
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
  const auto t1 = al_if(al_truthy(br_ok), [&]() { return al_get(blkidx, al_nth(int64_t{1}, al_nth(int64_t{1}, htas))); }, [&]() { return nullptr; });
  const auto t2 = al_if(al_truthy(br_ok), [&]() { return al_get(blkidx, al_nth(int64_t{1}, al_nth(int64_t{2}, htas))); }, [&]() { return nullptr; });
  const auto t1_exit = (al_is_int(t1) && (!(al_has(body, t1))) && al_is_int(t2) && al_has(body, t2));
  const auto t2_exit = (al_is_int(t2) && (!(al_has(body, t2))) && al_is_int(t1) && al_has(body, t1));
  const auto eid = [&]() -> AlVal {
    if (al_truthy(t1_exit)) {
      return t1;
    } else if (al_truthy(t2_exit)) {
      return t2;
    } else {
      return nullptr;
    }
  }();
  const auto bid = [&]() -> AlVal {
    if (al_truthy(t1_exit)) {
      return t2;
    } else if (al_truthy(t2_exit)) {
      return t1;
    } else {
      return nullptr;
    }
  }();
  if (al_is_null(eid) ||
    al_is_null(bid) ||
    (!(al_equal(al_get(preds_m, bid), al_list(h)))) ||
    al_is_pair(xa_air_blk_params(al_vec_ref(blocks, bid))) ||
    al_is_pair(xa_air_blk_params(al_vec_ref(blocks, eid)))) {
    return nullptr;
  } else {
    const auto eblk = al_vec_ref(blocks, eid);
    const auto etm = xa_air_blk_term(eblk);
    const auto eop = al_if(al_is_null(etm), [&]() { return ""; }, [&]() { return xa_air_opt_licm_opstr(xa_air_term_op(etm)); });
    const auto bblk = al_vec_ref(blocks, bid);
    const auto bis = xa_air_blk_insts(bblk);
    const auto ps = xa_air_opt_licm_inv_params(
      xa_air_blk_params(hblk),
      int64_t{0},
      xa_air_opt_licm_edge_args(al_get(hm, h), blocks, hnm, nullptr),
      pre_args,
      entry_p,
      pre,
      blocks,
      blkidx,
      preds_m,
      idom,
      valtbl,
      AlMap{}
    );
    const auto exit_ok = (al_equal(eop, "ret") ||
      (al_equal(eop, "jump") &&
        (al_len(xa_air_opt_loop_out_uses(
          blocks,
          int64_t{0},
          al_len(blocks),
          al_put(body, eid, true),
          xa_air_opt_loop_defs(al_list(h, eid), blocks, AlMap{}),
          AlMap{}
        )) == int64_t{0})));
    const auto vidx = [&]() -> AlVal {
      if (al_truthy(exit_ok) &&
        (al_len(xa_air_blk_insts(eblk)) <= int64_t{4}) &&
        al_truthy(xa_air_vsum_pure_insts_p(
          xa_air_blk_insts(eblk),
          int64_t{0},
          al_len(xa_air_blk_insts(eblk))
        ))) {
        return xa_air_vsum_find_idx(
          bis,
          int64_t{0},
          al_len(bis),
          ps,
          body,
          entry_p,
          pre,
          blocks,
          blkidx,
          preds_m,
          idom,
          valtbl
        );
      } else {
        return int64_t{-1};
      }
    }();
    if (vidx < int64_t{0}) {
      return nullptr;
    } else {
      const auto vins = al_vec_ref(bis, vidx);
      const auto rdst = al_nth(int64_t{0}, al_head(xa_air_inst_dsts(vins)));
      const auto vn = al_nth(int64_t{1}, al_nth(int64_t{1}, xa_air_inst_args(vins)));
      const auto vpre = al_if(al_has(ps, vn), [&]() { return al_get(ps, vn); }, [&]() { return al_list(al_sym("var"), vn); });
      if (al_len(xa_air_opt_loop_out_uses(
        blocks,
        int64_t{0},
        al_len(blocks),
        body,
        al_put(AlMap{}, rdst, true),
        AlMap{}
      )) > int64_t{0}) {
        return nullptr;
      } else if (al_truthy(entry_p)) {
        return xa_air_opt_licm_vsum_fn(
          xa_air_opt_rebuild_fn(
            fn,
            xa_air_list_to_vec(
              xa_air_opt_licm_entry_pre(
                xa_air_opt_licm_vec_to_list(blocks, al_fx_sub(al_len(blocks), int64_t{1}), nullptr),
                nullptr,
                blkidx,
                valtbl
              )
            )
          )
        );
      } else {
        const auto pg_nm = xa_air_opt_licm_fresh_blk("vsum_g", int64_t{0}, blkidx);
        const auto pe_nm = xa_air_opt_licm_fresh_blk("vsum_e", int64_t{0}, al_put(blkidx, pg_nm, int64_t{-1}));
        const auto ph_nm = xa_air_opt_licm_fresh_blk(
          "vsum_h",
          int64_t{0},
          al_put(al_put(blkidx, pg_nm, int64_t{-1}), pe_nm, int64_t{-1})
        );
        const auto sm0 = xa_air_vsum_bind_map(xa_air_blk_params(hblk), al_head(pre_args), AlMap{});
        const auto ch = xa_air_vsum_clone_insts(
          xa_air_blk_insts(hblk),
          int64_t{0},
          al_len(xa_air_blk_insts(hblk)),
          "_vg",
          valtbl,
          sm0,
          nullptr
        );
        const auto ce = xa_air_vsum_clone_insts(
          xa_air_blk_insts(eblk),
          int64_t{0},
          al_len(xa_air_blk_insts(eblk)),
          "_ve",
          valtbl,
          al_tail(ch),
          nullptr
        );
        const auto cg = xa_air_opt_subst_op(al_nth(int64_t{0}, htas), al_tail(ch));
        const auto pg_blk = xa_air_mk_blk(
          int64_t{-1},
          pg_nm,
          nullptr,
          xa_air_list_to_vec(al_head(ch)),
          xa_air_mk_term(
            "br",
            al_list(
              cg,
              al_list(
                al_sym("blk-ref"),
                al_if(al_truthy(t1_exit), [&]() { return pe_nm; }, [&]() { return ph_nm; }),
                nullptr
              ),
              al_list(
                al_sym("blk-ref"),
                al_if(al_truthy(t1_exit), [&]() { return ph_nm; }, [&]() { return pe_nm; }),
                nullptr
              )
            ),
            nullptr,
            nullptr
          ),
          nullptr
        );
        const auto pe_blk = xa_air_mk_blk(
          int64_t{-1},
          pe_nm,
          nullptr,
          xa_air_list_to_vec(al_head(ce)),
          xa_air_opt_subst_term(etm, al_tail(ce)),
          nullptr
        );
        const auto hvins = xa_air_mk_inst(
          xa_air_inst_dsts(vins),
          "call.rt",
          al_list(al_nth(int64_t{0}, xa_air_inst_args(vins)), vpre),
          xa_air_inst_facts(vins),
          xa_air_inst_src(vins),
          xa_air_inst_attrs(vins)
        );
        const auto ph_blk = xa_air_mk_blk(
          int64_t{-1},
          ph_nm,
          nullptr,
          xa_air_list_to_vec(al_list(hvins)),
          xa_air_mk_term(
            "jump",
            al_list(al_list(al_sym("blk-ref"), hnm, al_head(pre_args))),
            nullptr,
            nullptr
          ),
          nullptr
        );
        const auto pblk = al_vec_ref(blocks, pre);
        const auto pblk2 = xa_air_mk_blk(
          xa_air_blk_id(pblk),
          xa_air_blk_name(pblk),
          xa_air_blk_params(pblk),
          xa_air_blk_insts(pblk),
          xa_air_vsum_retarget_term(xa_air_blk_term(pblk), hnm, pg_nm),
          xa_air_blk_attrs(pblk)
        );
        const auto bblk2 = xa_air_mk_blk(
          xa_air_blk_id(bblk),
          xa_air_blk_name(bblk),
          nullptr,
          xa_air_opt_licm_drop_insts(
            bis,
            int64_t{0},
            al_len(bis),
            al_put(AlMap{}, rdst, true),
            nullptr,
            nullptr
          ),
          xa_air_blk_term(bblk),
          xa_air_blk_attrs(bblk)
        );
        const auto rm = al_put(al_put(AlMap{}, pre, pblk2), bid, bblk2);
        return xa_air_opt_rebuild_fn(
          fn,
          xa_air_list_to_vec(
            xa_air_opt_loop_blk_list(
              blocks,
              int64_t{0},
              al_len(blocks),
              rm,
              al_list(pg_blk, pe_blk, ph_blk),
              nullptr
            )
          )
        );
      }
    }
  }
}

/// Hoist pure loop-invariant `*_vec_sum` calls out of read-only counted loops via zero-speculation guarded preheaders.
[[nodiscard]] AlVal xa_air_opt_licm_vsum_fn(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = (al_is_vec(blocks) ? al_len(blocks) : int64_t{0});
  const auto blkidx = xa_air_fn_blkidx(fn);
  if ((nb <= int64_t{2}) ||
    al_is_null(blkidx) ||
    (!(al_truthy(xa_air_opt_licm_has_retreat_p(blocks, int64_t{0}, nb, blkidx)))) ||
    al_truthy(xa_air_opt_has_handler_p(blocks, int64_t{0}, nb)) ||
    (!(al_truthy(xa_air_vsum_any_p(blocks, int64_t{0}, nb, int64_t{0}))))) {
    return fn;
  } else {
    const auto pri = xa_air_opt_blks_pri(blocks, blkidx);
    const auto preds_m = al_nth(int64_t{0}, pri);
    const auto rpo = al_nth(int64_t{1}, pri);
    const auto idom = al_nth(int64_t{2}, pri);
    const auto hm = xa_air_opt_licm_backedges(rpo, blocks, blkidx, idom, AlMap{});
    if (al_len(hm) == int64_t{0}) {
      return fn;
    } else {
      return xa_air_vsum_try_hdrs(
        xa_air_opt_licm_headers(rpo, hm, nullptr),
        fn,
        hm,
        preds_m,
        xa_air_opt_build_rpo_num(rpo, int64_t{0}, AlMap{}),
        rpo,
        idom,
        blocks,
        blkidx,
        xa_air_fn_valtbl(fn)
      );
    }
  }
}

/// Try each natural loop header for `xa-air-opt-licm-vsum-fn`, returning after the first hoist (or original `fn`).
// local
[[nodiscard]] AlVal xa_air_vsum_try_hdrs(auto hdrs, auto fn, auto hm, auto preds_m, auto rn, auto rpo, auto idom, auto blocks, auto blkidx, auto valtbl) {
  if (al_is_null(hdrs)) {
    return fn;
  } else {
    const auto r = xa_air_vsum_try_loop(
      fn,
      al_head(hdrs),
      hm,
      preds_m,
      rn,
      rpo,
      idom,
      blocks,
      blkidx,
      valtbl
    );
    if (!al_is_null(r)) {
      return r;
    } else {
      return xa_air_vsum_try_hdrs(
        al_tail(hdrs),
        fn,
        hm,
        preds_m,
        rn,
        rpo,
        idom,
        blocks,
        blkidx,
        valtbl
      );
    }
  }
}

/// True when `vname` is passed on `lp`'s preheader edge into a header param whose facts prove packed-vector (`off=3`)
/// or string (`off=6`).
// local
[[nodiscard]] AlVal xa_air_opt_loop_pre_kind_p(auto vname, int64_t off, auto hps, auto pas, auto valtbl) {
  if (al_is_null(hps) || al_is_null(pas)) {
    return nullptr;
  } else if (al_equal(al_head(pas), al_list(al_sym("var"), vname)) &&
    al_truthy([&]() -> AlVal {
      const auto f = xa_air_opt_licm_facts_of(al_nth(int64_t{0}, al_head(hps)), valtbl);
      if (off == int64_t{3}) {
        return xa_air_opt_licm_pvec_kind_p(f);
      } else {
        return xa_air_opt_loop_kind_p(f, "string");
      }
    }())) {
    return true;
  } else {
    return xa_air_opt_loop_pre_kind_p(vname, off, al_tail(hps), al_tail(pas), valtbl);
  }
}

/// True when a strict dominator of block `db` proves any packed-vector subtag (56/88/136/184/248) on `vname`.
// local
[[nodiscard]] AlVal xa_air_licm_dom_pvec_p(auto vname, int64_t db, auto blocks, auto blkidx, auto preds_m, auto idom, auto valtbl) {
  return al_or(
    xa_air_licm_dom_guard_p(
      vname,
      int64_t{-1},
      int64_t{248},
      db,
      blocks,
      blkidx,
      preds_m,
      idom,
      valtbl,
      int64_t{32}
    ),
    [&]() -> AlVal {
      return al_or(
        xa_air_licm_dom_guard_p(
          vname,
          int64_t{-1},
          int64_t{136},
          db,
          blocks,
          blkidx,
          preds_m,
          idom,
          valtbl,
          int64_t{32}
        ),
        [&]() -> AlVal {
          return al_or(
            xa_air_licm_dom_guard_p(
              vname,
              int64_t{-1},
              int64_t{56},
              db,
              blocks,
              blkidx,
              preds_m,
              idom,
              valtbl,
              int64_t{32}
            ),
            [&]() -> AlVal {
              return al_or(
                xa_air_licm_dom_guard_p(
                  vname,
                  int64_t{-1},
                  int64_t{184},
                  db,
                  blocks,
                  blkidx,
                  preds_m,
                  idom,
                  valtbl,
                  int64_t{32}
                ),
                [&]() -> AlVal {
                  return xa_air_licm_dom_guard_p(
                    vname,
                    int64_t{-1},
                    int64_t{88},
                    db,
                    blocks,
                    blkidx,
                    preds_m,
                    idom,
                    valtbl,
                    int64_t{32}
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

/// True when `(l.load (type i64) V (i off))` defining `vn` reads a packed-vector (`off=3`) or string (`off=6`) length
/// hoisted out of `lp` onto a preheader value whose kind is proved by a dominating guard or `lp`'s header param facts.
[[nodiscard]] AlVal xa_air_opt_loop_hoisted_len_p(auto vn, auto op, auto args, auto lp, auto fx) {
  if (!(al_equal(op, "l.load") &&
    (xa_list_len(args) == int64_t{3}) &&
    al_is_pair(al_nth(int64_t{0}, args)) &&
    al_eq(al_head(al_nth(int64_t{0}, args)), al_sym("imm-type")) &&
    al_equal(al_str(al_nth(int64_t{1}, al_nth(int64_t{0}, args))), "i64") &&
    al_truthy(xa_air_opt_licm_var_p(al_nth(int64_t{1}, args))))) {
    return nullptr;
  } else {
    const auto off = xa_air_opt_loop_imm(al_nth(int64_t{2}, args));
    const auto vname = al_nth(int64_t{1}, al_nth(int64_t{1}, args));
    const auto db = xa_air_opt_loop_dblk(vn, fx);
    if (!(al_is_int(db) && (al_equal(off, int64_t{3}) || al_equal(off, int64_t{6})))) {
      return nullptr;
    } else {
      const auto blocks = al_at_c<0>(fx);
      const auto blkidx = al_at_c<1>(fx);
      const auto valtbl = al_at_c<2>(fx);
      const auto preds_m = al_at_c<3>(fx);
      const auto idom = al_at_c<5>(fx);
      const auto hps = xa_air_blk_params(al_vec_ref(blocks, al_at_c<0>(lp)));
      const auto pas = al_at_c<7>(lp);
      return al_or(
        al_and(
          al_is_pair(pas),
          [&]() -> AlVal {
            return xa_air_opt_loop_pre_kind_p(vname, off, hps, pas, valtbl);
          }
        ),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            if (al_equal(off, int64_t{3})) {
              return xa_air_licm_dom_pvec_p(vname, db, blocks, blkidx, preds_m, idom, valtbl);
            } else {
              return xa_air_licm_dom_guard_p(
                vname,
                int64_t{2},
                int64_t{-1},
                db,
                blocks,
                blkidx,
                preds_m,
                idom,
                valtbl,
                int64_t{32}
              );
            }
          }();
        }
      );
    }
  }
}

/// Collect reverse CFG adjacency `preds-m` (`tid -> list of pred bids`).
// local
[[nodiscard]] AlVal xa_air_r2u_add_preds(auto ops, int64_t b, auto blkidx, auto pm) {
  if (al_is_null(ops)) {
    return pm;
  } else {
    const auto a = al_head(ops);
    const auto tg = xa_air_v_op_tag(a);
    if (al_eq(tg, al_sym("blk-ref"))) {
      const auto tid = al_get(blkidx, xa_air_v_op_arg1(a));
      return xa_air_r2u_add_preds(
        al_tail(ops),
        b,
        blkidx,
        al_if(al_is_null(tid), [&]() { return pm; }, [&]() { return al_put(pm, tid, al_cons(b, al_get(pm, tid))); })
      );
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      const auto br = xa_air_v_op_arg2(a);
      const auto tid = al_if(al_eq(xa_air_v_op_tag(br), al_sym("blk-ref")), [&]() { return al_get(blkidx, xa_air_v_op_arg1(br)); }, [&]() { return nullptr; });
      return xa_air_r2u_add_preds(
        al_tail(ops),
        b,
        blkidx,
        al_if(al_is_null(tid), [&]() { return pm; }, [&]() { return al_put(pm, tid, al_cons(b, al_get(pm, tid))); })
      );
    } else {
      return xa_air_r2u_add_preds(al_tail(ops), b, blkidx, pm);
    }
  }
}

[[nodiscard]] AlVal xa_air_r2u_preds(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto blkidx, auto pm) {
  if (b >= nb) {
    return pm;
  } else {
    const auto tm = xa_air_blk_term(al_vec_ref(blocks, b));
    return xa_air_r2u_preds(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      blkidx,
      al_if(al_is_null(tm), [&]() { return pm; }, [&]() { return xa_air_r2u_add_preds(xa_air_term_args(tm), b, blkidx, pm); })
    );
  }
}

/// Backward BFS from `wl` (latches) stopping at `hbid` to collect natural loop body `lset`.
[[nodiscard]] AlVal xa_air_r2u_bfs(auto wl, int64_t hbid, auto preds_m, auto idom, int64_t nb, auto lset) {
  if (al_is_null(wl)) {
    return lset;
  } else {
    const auto x = al_head(wl);
    if ((x == hbid) || al_has(lset, x)) {
      return xa_air_r2u_bfs(al_tail(wl), hbid, preds_m, idom, nb, lset);
    } else if (!(al_truthy(xa_air_r1_dom_p(hbid, x, idom, nb)))) {
      return nullptr;
    } else {
      return xa_air_r2u_bfs(
        xa_rev_prepend(al_get(preds_m, x), al_tail(wl)),
        hbid,
        preds_m,
        idom,
        nb,
        al_put(lset, x, true)
      );
    }
  }
}

/// Verify loop body `lset` blocks are clean (`nogc`, no handlers/regions/switches/inst-tgts), count insts & nested headers.
// local
[[nodiscard]] AlVal xa_air_r2u_body_ok_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto cold_trap_p, auto defset) {
  if (i >= n) {
    return defset;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    if (al_equal(op, "l.alloc") ||
      al_equal(op, "l.alloc.clo") ||
      al_equal(op, "call.ind") ||
      (al_equal(op, "call.rt") && (!al_truthy(cold_trap_p))) ||
      al_equal(op, "h.case") ||
      al_equal(op, "h.arena.enter") ||
      al_equal(op, "h.arena.exit") ||
      al_equal(op, "h.catch.enter") ||
      al_equal(op, "h.catch.exit")) {
      return nullptr;
    } else {
      return xa_air_r2u_body_ok_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        cold_trap_p,
        xa_air_opt_loop_dset(xa_air_inst_dsts(ins), defset)
      );
    }
  }
}

/// Include dominated non-loop `ret`/`trap`/`unreachable` leaf exit blocks (whose preds are all in `lset` and not header-exit `hexit`) in `lset`.
[[nodiscard]] AlVal xa_air_r2u_add_exits(std::vector<AlVal> blocks, int64_t b, int64_t nb, int64_t hbid, int64_t hexit, auto preds_m, auto idom, auto lset) {
  if (b >= nb) {
    return lset;
  } else if (al_has(lset, b) || (b == hexit) || (!(al_truthy(xa_air_r1_dom_p(hbid, b, idom, nb))))) {
    return xa_air_r2u_add_exits(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      hbid,
      hexit,
      preds_m,
      idom,
      lset
    );
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto tm = xa_air_blk_term(blk);
    const auto top = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
    const auto ps = al_get(preds_m, b);
    const auto ok = (al_is_pair(ps) &&
      (!(al_truthy(xa_air_r2u_has_ext_p(ps, lset)))) &&
      (!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")))) &&
      (al_len(xa_air_blk_insts(blk)) <= int64_t{6}) &&
      (al_equal(top, "ret") || al_equal(top, "trap") || al_equal(top, "unreachable")));
    return xa_air_r2u_add_exits(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      hbid,
      hexit,
      preds_m,
      idom,
      al_if(al_truthy(ok), [&]() { return al_put(lset, b, true); }, [&]() { return lset; })
    );
  }
}

[[nodiscard]] AlVal xa_air_r2u_check_body(auto bids, int64_t hbid, auto blocks, auto preds_m, auto lset, auto inst_tgts, int64_t nins, int64_t ninner, auto defset) {
  if (al_is_null(bids)) {
    return al_list(nins, ninner, defset);
  } else {
    const auto b = al_head(bids);
    const auto blk = al_vec_ref(blocks, b);
    const auto at = xa_air_blk_attrs(blk);
    const auto tm = xa_air_blk_term(blk);
    const auto top = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
    const auto ps_in = al_if((b == hbid), [&]() { return nullptr; }, [&]() { return al_get(preds_m, b); });
    const auto ext_in = xa_air_r2u_has_ext_p(ps_in, lset);
    const auto cold_trap_p = (al_equal(top, "trap") || al_equal(top, "unreachable"));
    if (al_truthy(ext_in) ||
      al_truthy(xa_air_v_has_attr_p(at, "handler")) ||
      al_has(inst_tgts, al_str(xa_air_blk_name(blk))) ||
      al_equal(top, "switch") ||
      al_equal(top, "tailcall.ind") ||
      al_equal(top, "tailcall.rt")) {
      return nullptr;
    } else {
      const auto iv = xa_air_blk_insts(blk);
      const auto ni = al_len(iv);
      const auto ds1 = xa_air_r2u_body_ok_insts(
        iv,
        int64_t{0},
        ni,
        cold_trap_p,
        xa_air_opt_loop_dset(xa_air_blk_params(blk), defset)
      );
      if (al_is_null(ds1)) {
        return nullptr;
      } else {
        return xa_air_r2u_check_body(
          al_tail(bids),
          hbid,
          blocks,
          preds_m,
          lset,
          inst_tgts,
          al_fx_add(nins, ni),
          al_if(((!(b == hbid)) && al_truthy(xa_air_v_has_attr_p(at, "loop-header"))), [&]() { return al_fx_add(ninner, int64_t{1}); }, [&]() { return ninner; }),
          ds1
        );
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r2u_has_ext_p(auto ps, auto lset) {
  if (al_is_null(ps)) {
    return nullptr;
  } else if (!(al_has(lset, al_head(ps)))) {
    return true;
  } else {
    return xa_air_r2u_has_ext_p(al_tail(ps), lset);
  }
}

/// True when no block outside `lset` uses any SSA variable in `defset`.
// local
[[nodiscard]] AlVal xa_air_r2u_no_esc_bargs(auto ops, auto defset) {
  if (al_is_null(ops)) {
    return true;
  } else if (al_eq(xa_air_v_op_tag(al_head(ops)), al_sym("var")) &&
    al_has(defset, xa_air_v_op_arg1(al_head(ops)))) {
    return nullptr;
  } else {
    return xa_air_r2u_no_esc_bargs(al_tail(ops), defset);
  }
}

[[nodiscard]] AlVal xa_air_r2u_no_esc_ops(auto ops, auto defset) {
  if (al_is_null(ops)) {
    return true;
  } else {
    const auto a = al_head(ops);
    const auto tg = xa_air_v_op_tag(a);
    if (al_eq(tg, al_sym("var"))) {
      if (al_has(defset, xa_air_v_op_arg1(a))) {
        return nullptr;
      } else {
        return xa_air_r2u_no_esc_ops(al_tail(ops), defset);
      }
    } else if (al_eq(tg, al_sym("blk-ref"))) {
      if (al_truthy(xa_air_r2u_no_esc_bargs(xa_air_v_op_arg2(a), defset))) {
        return xa_air_r2u_no_esc_ops(al_tail(ops), defset);
      } else {
        return nullptr;
      }
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      const auto br = xa_air_v_op_arg2(a);
      if (al_eq(xa_air_v_op_tag(br), al_sym("blk-ref")) &&
        (!(al_truthy(xa_air_r2u_no_esc_bargs(xa_air_v_op_arg2(br), defset))))) {
        return nullptr;
      } else {
        return xa_air_r2u_no_esc_ops(al_tail(ops), defset);
      }
    } else {
      return xa_air_r2u_no_esc_ops(al_tail(ops), defset);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r2u_no_esc_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto defset) {
  if (i >= n) {
    return true;
  } else if (!(al_truthy(xa_air_r2u_no_esc_ops(xa_air_inst_args(al_vec_ref(insts, i)), defset)))) {
    return nullptr;
  } else {
    return xa_air_r2u_no_esc_insts(insts, al_fx_add(i, int64_t{1}), n, defset);
  }
}

[[nodiscard]] AlVal xa_air_r2u_no_esc(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto lset, auto defset) {
  if (b >= nb) {
    return true;
  } else if (al_has(lset, b)) {
    return xa_air_r2u_no_esc(blocks, al_fx_add(b, int64_t{1}), nb, lset, defset);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto tm = xa_air_blk_term(blk);
    if (al_truthy(xa_air_r2u_no_esc_insts(iv, int64_t{0}, al_len(iv), defset)) &&
      (al_is_null(tm) || al_truthy(xa_air_r2u_no_esc_ops(xa_air_term_args(tm), defset)))) {
      return xa_air_r2u_no_esc(blocks, al_fx_add(b, int64_t{1}), nb, lset, defset);
    } else {
      return nullptr;
    }
  }
}

/// Resolve constant initial `i64` (raw) or tagged `val` (`* 8`) value for `opnd`, returning `(cons is-val val-bits)` or nil.
// local
[[nodiscard]] AlVal xa_air_r2u_init_const(auto opnd, auto is_val, auto def_m, auto vt) {
  if ((!al_truthy(is_val)) &&
    al_eq(xa_air_v_op_tag(opnd), al_sym("imm-i")) &&
    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(opnd))) &&
    (xa_air_v_op_arg1(opnd) >= int64_t{-1000000000000LL}) &&
    (xa_air_v_op_arg1(opnd) <= int64_t{1000000000000LL})) {
    return al_cons(nullptr, xa_air_v_op_arg1(opnd));
  } else if ((!al_truthy(is_val)) && al_eq(xa_air_v_op_tag(opnd), al_sym("var"))) {
    const auto ins = al_get(def_m, xa_air_v_op_arg1(opnd));
    if ((!al_is_null(ins)) &&
      al_equal(al_str(xa_air_inst_op(ins)), "l.sar") &&
      (xa_list_len(xa_air_inst_args(ins)) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, xa_air_inst_args(ins))), al_sym("imm-i")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, xa_air_inst_args(ins))), al_sym("imm-i")) &&
      al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{0}, xa_air_inst_args(ins))))) &&
      (xa_air_v_op_arg1(al_nth(int64_t{0}, xa_air_inst_args(ins))) >= int64_t{-1000000000000LL}) &&
      (xa_air_v_op_arg1(al_nth(int64_t{0}, xa_air_inst_args(ins))) <= int64_t{1000000000000LL}) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, xa_air_inst_args(ins))), int64_t{3})) {
      return al_cons(nullptr, al_shr(xa_air_v_op_arg1(al_nth(int64_t{0}, xa_air_inst_args(ins))), int64_t{3}));
    } else {
      return nullptr;
    }
  } else if (al_truthy(is_val) && al_eq(xa_air_v_op_tag(opnd), al_sym("var"))) {
    const auto vn = xa_air_v_op_arg1(opnd);
    const auto ins = al_get(def_m, vn);
    const auto fs = xa_air_v_val_facts(vn, vt);
    const auto rg = al_if(al_truthy(xa_air_opt_tags_has_p(fs, "fix")), [&]() { return xa_air_opt_bw_range_fact(fs); }, [&]() { return nullptr; });
    if ((!al_is_null(ins)) &&
      al_equal(al_str(xa_air_inst_op(ins)), "h.const") &&
      al_is_pair(xa_air_inst_args(ins)) &&
      al_eq(xa_air_v_op_tag(al_head(xa_air_inst_args(ins))), al_sym("imm-i")) &&
      al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_head(xa_air_inst_args(ins))))) &&
      (xa_air_v_op_arg1(al_head(xa_air_inst_args(ins))) >= int64_t{-100000000000LL}) &&
      (xa_air_v_op_arg1(al_head(xa_air_inst_args(ins))) <= int64_t{100000000000LL})) {
      return al_cons(true, (xa_air_v_op_arg1(al_head(xa_air_inst_args(ins))) * int64_t{8}));
    } else if ((!al_is_null(ins)) &&
      al_equal(al_str(xa_air_inst_op(ins)), "l.fix.word") &&
      al_is_pair(xa_air_inst_args(ins)) &&
      al_eq(xa_air_v_op_tag(al_head(xa_air_inst_args(ins))), al_sym("imm-i")) &&
      al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_head(xa_air_inst_args(ins))))) &&
      (xa_air_v_op_arg1(al_head(xa_air_inst_args(ins))) >= int64_t{-1000000000000LL}) &&
      (xa_air_v_op_arg1(al_head(xa_air_inst_args(ins))) <= int64_t{1000000000000LL})) {
      return al_cons(true, xa_air_v_op_arg1(al_head(xa_air_inst_args(ins))));
    } else if ((!al_is_null(rg)) &&
      al_equal(al_head(rg), al_tail(rg)) &&
      al_truthy(xa_air_s3_fixnum_p(al_head(rg))) &&
      (al_head(rg) >= int64_t{-1000000000}) &&
      (al_head(rg) <= int64_t{1000000000})) {
      return al_cons(al_sym("range"), (al_head(rg) * int64_t{8}));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Match step `arg = iv-bits + K` (raw, wrapped in `l.fix.word`, or `(l.sar (l.add/l.sub (l.shl iv-bits 3) 8*K) 3)`).
// local
[[nodiscard]] AlVal xa_air_r2u_step_of(auto arg, auto is_val, auto iv_bits, auto def_m) {
  if (!(al_eq(xa_air_v_op_tag(arg), al_sym("var")))) {
    return nullptr;
  } else {
    const auto v0 = xa_air_v_op_arg1(arg);
    const auto ins0 = al_get(def_m, v0);
    const auto v1 = [&]() -> AlVal {
      if (al_truthy(is_val) &&
        (!al_is_null(ins0)) &&
        al_equal(al_str(xa_air_inst_op(ins0)), "l.fix.word") &&
        al_is_pair(xa_air_inst_args(ins0)) &&
        al_eq(xa_air_v_op_tag(al_head(xa_air_inst_args(ins0))), al_sym("var"))) {
        return xa_air_v_op_arg1(al_head(xa_air_inst_args(ins0)));
      } else if (al_truthy(is_val)) {
        return nullptr;
      } else {
        return v0;
      }
    }();
    const auto ins1 = al_if(al_is_null(v1), [&]() { return nullptr; }, [&]() { return al_get(def_m, v1); });
    if (al_is_null(ins1)) {
      return nullptr;
    } else if (al_equal(al_str(xa_air_inst_op(ins1)), "l.add") ||
      al_equal(al_str(xa_air_inst_op(ins1)), "l.sub")) {
      const auto as = xa_air_inst_args(ins1);
      const auto is_sub = al_equal(al_str(xa_air_inst_op(ins1)), "l.sub");
      if ((xa_list_len(as) == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), iv_bits) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, as))))) {
        const auto k = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
        if (al_truthy(is_sub)) {
          return al_fx_sub(int64_t{0}, k);
        } else {
          return k;
        }
      } else {
        return nullptr;
      }
    } else if ((!al_truthy(is_val)) &&
      al_equal(al_str(xa_air_inst_op(ins1)), "l.sar") &&
      (xa_list_len(xa_air_inst_args(ins1)) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, xa_air_inst_args(ins1))), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, xa_air_inst_args(ins1))), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, xa_air_inst_args(ins1))), int64_t{3})) {
      const auto a0 = al_get(def_m, xa_air_v_op_arg1(al_nth(int64_t{0}, xa_air_inst_args(ins1))));
      const auto aop = al_if(al_is_null(a0), [&]() { return ""; }, [&]() { return al_str(xa_air_inst_op(a0)); });
      const auto aas = al_if(al_is_null(a0), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(a0); });
      if ((al_equal(aop, "l.add") || al_equal(aop, "l.sub")) &&
        (xa_list_len(aas) == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, aas)), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, aas)), al_sym("imm-i")) &&
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, aas)))) &&
        ((xa_air_v_op_arg1(al_nth(int64_t{1}, aas)) & int64_t{7}) == int64_t{0})) {
        const auto sh = al_get(def_m, xa_air_v_op_arg1(al_nth(int64_t{0}, aas)));
        const auto shas = al_if(((!al_is_null(sh)) && al_equal(al_str(xa_air_inst_op(sh)), "l.shl")), [&]() { return xa_air_inst_args(sh); }, [&]() { return nullptr; });
        if ((xa_list_len(shas) == int64_t{2}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, shas)), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, shas)), iv_bits) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, shas)), al_sym("imm-i")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, shas)), int64_t{3})) {
          const auto k = al_shr(xa_air_v_op_arg1(al_nth(int64_t{1}, aas)), int64_t{3});
          if (al_equal(aop, "l.sub")) {
            return al_fx_sub(int64_t{0}, k);
          } else {
            return k;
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

/// Verify every back-edge to `hname` passes the exact same constant step `K != 0` at param `pos`.
// local
[[nodiscard]] AlVal xa_air_r2u_all_steps(auto eds, int64_t pre_bid, auto is_val, auto iv_bits, auto def_m, auto stp) {
  if (al_is_null(eds)) {
    return stp;
  } else {
    const auto eb = al_head(al_head(eds));
    const auto ea = al_tail(al_head(eds));
    if (eb == pre_bid) {
      return xa_air_r2u_all_steps(al_tail(eds), pre_bid, is_val, iv_bits, def_m, stp);
    } else {
      const auto k = xa_air_r2u_step_of(ea, is_val, iv_bits, def_m);
      if (al_is_null(k) || (k == int64_t{0})) {
        return nullptr;
      } else if (al_is_null(stp)) {
        return xa_air_r2u_all_steps(al_tail(eds), pre_bid, is_val, iv_bits, def_m, k);
      } else if (k == stp) {
        return xa_air_r2u_all_steps(al_tail(eds), pre_bid, is_val, iv_bits, def_m, stp);
      } else {
        return nullptr;
      }
    }
  }
}

/// Evaluate exact trip count `T` (`2 <= T <= max-t`) by direct bounded simulation (100% immune to off-by-one/overflow).
// local
[[nodiscard]] int64_t xa_air_r2u_sim_trip(int64_t cur, int64_t step, auto op, int64_t lim, auto exit_on_true, int64_t k, int64_t max_t) {
  const auto cmp = [&]() -> AlVal {
    if (al_equal(op, "l.ge")) {
      return (cur >= lim);
    } else if (al_equal(op, "l.gt")) {
      return (cur > lim);
    } else if (al_equal(op, "l.le")) {
      return (cur <= lim);
    } else if (al_equal(op, "l.lt")) {
      return (cur < lim);
    } else {
      return nullptr;
    }
  }();
  const auto exits = al_if(al_truthy(exit_on_true), [&]() { return cmp; }, [&]() { return (!al_truthy(cmp)); });
  if (al_truthy(exits)) {
    if (k >= int64_t{1}) {
      return k;
    } else {
      return int64_t{-1};
    }
  } else if (k >= max_t) {
    return int64_t{-1};
  } else if ((cur < int64_t{-1000000000000LL}) ||
    (cur > int64_t{1000000000000LL}) ||
    (step < int64_t{-1000000000000LL}) ||
    (step > int64_t{1000000000000LL})) {
    return int64_t{-1};
  } else {
    return xa_air_r2u_sim_trip(
      (cur + step),
      step,
      op,
      lim,
      exit_on_true,
      al_fx_add(k, int64_t{1}),
      max_t
    );
  }
}

[[nodiscard]] AlVal xa_air_r2u_part_preds(auto ps, int64_t hbid, auto idom, int64_t nb, auto exts, auto lats) {
  if (al_is_null(ps)) {
    return al_cons(exts, lats);
  } else {
    const auto p = al_head(ps);
    if (al_truthy(xa_air_r1_dom_p(hbid, p, idom, nb))) {
      return xa_air_r2u_part_preds(al_tail(ps), hbid, idom, nb, exts, al_cons(p, lats));
    } else {
      return xa_air_r2u_part_preds(al_tail(ps), hbid, idom, nb, al_cons(p, exts), lats);
    }
  }
}

[[nodiscard]] AlVal xa_air_r2u_match_iv(auto fn, auto blocks, int64_t hbid, int64_t pre_bid, auto lbids, auto lset, auto defset, int64_t max_t, auto def_m, auto vt) {
  const auto hblk = al_vec_ref(blocks, hbid);
  const auto hname = al_str(xa_air_blk_name(hblk));
  const auto htm = xa_air_blk_term(hblk);
  const auto htas = al_if(al_is_null(htm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(htm); });
  const auto blkidx = xa_air_fn_blkidx(fn);
  if (al_is_null(htm) ||
    (!(al_equal(al_str(xa_air_term_op(htm)), "br"))) ||
    (xa_list_len(htas) < int64_t{3}) ||
    (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, htas)), al_sym("var")))) ||
    (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, htas)), al_sym("blk-ref")))) ||
    (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, htas)), al_sym("blk-ref"))))) {
    return nullptr;
  } else {
    const auto tbid = al_get(blkidx, xa_air_v_op_arg1(al_nth(int64_t{1}, htas)));
    const auto fbid = al_get(blkidx, xa_air_v_op_arg1(al_nth(int64_t{2}, htas)));
    const auto t_in = ((!al_is_null(tbid)) && al_has(lset, tbid));
    const auto f_in = ((!al_is_null(fbid)) && al_has(lset, fbid));
    const auto cins = al_get(def_m, xa_air_v_op_arg1(al_nth(int64_t{0}, htas)));
    const auto cop = al_if(al_is_null(cins), [&]() { return ""; }, [&]() { return al_str(xa_air_inst_op(cins)); });
    const auto cas = al_if(al_is_null(cins), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(cins); });
    if (al_eq(t_in, f_in) ||
      (!(al_equal(cop, "l.ge") ||
        al_equal(cop, "l.gt") ||
        al_equal(cop, "l.le") ||
        al_equal(cop, "l.lt"))) ||
      (!(xa_list_len(cas) == int64_t{2})) ||
      (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, cas)), al_sym("var")))) ||
      (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, cas)), al_sym("imm-i")))) ||
      (!(al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, cas))))))) {
      return nullptr;
    } else {
      const auto iv_bits = xa_air_v_op_arg1(al_nth(int64_t{0}, cas));
      const auto lim = xa_air_v_op_arg1(al_nth(int64_t{1}, cas));
      const auto exit_on_true = (!al_truthy(t_in));
      const auto hps = xa_air_blk_params(hblk);
      const auto pos_iv = xa_air_r2u_find_iv_param(hps, int64_t{0}, iv_bits, xa_air_blk_insts(hblk));
      if (al_is_null(pos_iv)) {
        return nullptr;
      } else {
        const auto pos = al_head(pos_iv);
        const auto is_val = al_tail(pos_iv);
        const auto eds = xa_air_uiv_in_edges(blocks, int64_t{0}, al_len(blocks), hname, pos, nullptr);
        const auto p_op = xa_air_r2u_edge_for(eds, pre_bid);
        const auto ic = al_if(al_is_null(p_op), [&]() { return nullptr; }, [&]() { return xa_air_r2u_init_const(p_op, is_val, def_m, vt); });
        const auto stp = al_if(al_is_null(ic), [&]() { return nullptr; }, [&]() { return xa_air_r2u_all_steps(eds, pre_bid, is_val, iv_bits, def_m, nullptr); });
        const auto trip = al_if(al_is_null(stp), [&]() { return int64_t{-1}; }, [&]() { return xa_air_r2u_sim_trip(al_tail(ic), stp, cop, lim, exit_on_true, int64_t{0}, max_t); });
        if (trip < int64_t{1}) {
          return nullptr;
        } else {
          return xa_air_r2u_emit(
            fn,
            blocks,
            hbid,
            pre_bid,
            lbids,
            lset,
            defset,
            trip,
            pos,
            ic,
            stp,
            iv_bits,
            exit_on_true,
            al_if(al_truthy(exit_on_true), [&]() { return tbid; }, [&]() { return fbid; }),
            vt
          );
        }
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r2u_edge_for(auto eds, int64_t bid) {
  if (al_is_null(eds)) {
    return nullptr;
  } else if (al_head(al_head(eds)) == bid) {
    return al_tail(al_head(eds));
  } else {
    return xa_air_r2u_edge_for(al_tail(eds), bid);
  }
}

// local
[[nodiscard]] AlVal xa_air_r2u_find_iv_param(auto ps, int64_t i, auto iv_bits, auto hinsts) {
  if (al_is_null(ps)) {
    return nullptr;
  } else {
    const auto p = al_head(ps);
    const auto pn = xa_air_v_param_name(p);
    const auto pt = al_str(xa_air_v_param_type(p));
    if (al_equal(pt, "i64") && al_equal(pn, iv_bits)) {
      return al_cons(i, nullptr);
    } else if (al_equal(pt, "val") &&
      al_equal(xa_air_uiv_find_vbits(hinsts, int64_t{0}, al_len(hinsts), pn), iv_bits)) {
      return al_cons(i, true);
    } else {
      return xa_air_r2u_find_iv_param(al_tail(ps), al_fx_add(i, int64_t{1}), iv_bits, hinsts);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r2u_scan_fn(auto fn, int64_t b, int64_t nb, auto preds_m, auto idom, auto inst_tgts, auto def_m, auto vt) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto r = xa_air_r2u_try_header(fn, xa_air_fn_blocks(fn), b, preds_m, idom, inst_tgts, def_m, vt);
    if (al_is_null(r)) {
      return xa_air_r2u_scan_fn(
        fn,
        al_fx_add(b, int64_t{1}),
        nb,
        preds_m,
        idom,
        inst_tgts,
        def_m,
        vt
      );
    } else {
      return r;
    }
  }
}

[[nodiscard]] AlVal xa_air_r2u_rounds(auto fn, int64_t rem) {
  if (rem <= int64_t{0}) {
    return fn;
  } else {
    const auto blocks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blocks);
    if (nb < int64_t{3}) {
      return fn;
    } else {
      const auto blkidx = xa_air_fn_blkidx(fn);
      const auto vt = xa_air_fn_valtbl(fn);
      const auto idom = al_nth(int64_t{2}, xa_air_opt_blks_pri(blocks, blkidx));
      const auto preds_m = xa_air_r2u_preds(blocks, int64_t{0}, nb, blkidx, AlMap{});
      const auto inst_tgts = xa_air_dbp_inst_tgts_blks(blocks, int64_t{0}, nb, AlMap{});
      const auto def_m = al_nth(int64_t{0}, xa_air_r1_scan_blks(blocks, int64_t{0}, nb, AlMap{}, AlMap{}, AlMap{}, AlMap{}));
      const auto r = xa_air_r2u_scan_fn(fn, int64_t{1}, nb, preds_m, idom, inst_tgts, def_m, vt);
      if (al_is_null(r)) {
        return fn;
      } else {
        return xa_air_r2u_rounds(r, al_fx_sub(rem, int64_t{1}));
      }
    }
  }
}

