// [Alien pure view (cpp) | 116 fns, 0 structs | 13 effectful]
// effects: sys-exec=4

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
[[noreturn]] inline AlVal al_big_int(const char* s) { throw std::overflow_error(std::string("Alien integer literal ") + s + " exceeds the C++20 view's 64-bit range"); }
inline AlVal al_quasiquote(AlVal x) { return x; }
inline AlVal al_unquote(AlVal x) { return x; }
inline AlVal al_unquote_splice(AlVal x) { return x; }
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
inline AlVal al_print(const AlVal&) { return nullptr; }
inline int64_t al_bytes_find_byte(const std::string& s, int64_t start, int64_t b) {
  if (start < 0 || static_cast<std::size_t>(start) >= s.size()) return -1;
  const auto pos = s.find(static_cast<char>(b & 255), static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
inline AlVal al_print_err(const AlVal&) { return nullptr; }
inline std::vector<AlVal> al_sys_exec(const AlVal&, const std::string&) { return {}; }
inline int64_t al_sys_time_ns() { return 0; }
inline AlVal al_sys_stat(const std::string&) { return nullptr; }

/// Homogeneous container & callback type aliases shared across IR, AIR, and MIR verification.
using XaiStrList = std::vector<std::string>;

using XaiIntList = std::vector<int64_t>;

using XaiStrSet = std::unordered_map<std::string, bool>;

using XaiIntSet = std::unordered_map<int64_t, bool>;

using XaiStrIntMap = std::unordered_map<std::string, int64_t>;

using XaiBlkMetaMap = std::unordered_map<std::string, std::pair<bool, bool>>;

using XaiIntIntMap = std::unordered_map<int64_t, int64_t>;

using XaiIntListMap = std::unordered_map<int64_t, XaiIntList>;

using XaiJtblMap = std::unordered_map<std::string, XaiIntList>;

using XaiFpMap = std::unordered_map<int64_t, AlVal>;

using XaiDomMap = std::unordered_map<int64_t, XaiIntSet>;

using XaiStrStrMap = std::unordered_map<std::string, std::string>;

using XaiStrPair = std::pair<std::string, std::string>;

using XaiStrPairList = std::vector<XaiStrPair>;

using XaiIntPair = std::pair<int64_t, int64_t>;

using XaiIntPairList = std::vector<XaiIntPair>;

using XaiRslotsMap = AlVal;

using XaiRslotsOv = std::unordered_map<int64_t, AlVal>;

using XaiBlkVec = std::vector<XaiIntPair>;

using XaiInstMap = std::unordered_map<int64_t, std::vector<AlVal>>;

using XaiInstVec = std::vector<AlVal>;

using XaiAmirSt = std::vector<AlVal>;

using XaiStateMap = std::unordered_map<int64_t, XaiAmirSt>;

using XaiCfgMap = std::unordered_map<std::string, AlVal>;

using XaiSymCache = std::unordered_map<std::string, AlSym>;

using XaiP1State = std::vector<XaiStrSet>;

using XaiP1StateMap = std::unordered_map<int64_t, XaiP1State>;

using XaiRpoFrame = std::pair<int64_t, XaiIntList>;

using XaiEdge = std::pair<int64_t, XaiAmirSt>;

using XaiEdgeList = std::vector<XaiEdge>;

template <typename A = AlVal>
using XaiPred = std::function<bool(A)>;

using XaiNegChecker = std::function<std::pair<bool, std::string>(AlVal)>;

using XaiNegCaseList = std::vector<std::pair<std::string, AlVal>>;

[[nodiscard]] int64_t xav_bit(int64_t r);
[[nodiscard]] AlVal xav_check_inst_operands(auto ins, std::string fn_name, int64_t idx, auto op, int64_t alen);
[[nodiscard]] AlVal xav_check_inst_operands_b(auto ins, std::string fn_name, int64_t idx, auto op, int64_t alen);
[[nodiscard]] bool xav_is_tg_sublabel_p(std::string lbl);

/// Inline operand extractors for short IR instruction lists (avoid out-of-line rt_b_nth calls on hot paths).
// macro
[[nodiscard]] AlVal xav_i1(auto x) {
  return al_quasiquote(sexp(al_sym("car"), sexp(al_sym("cdr"), al_unquote(x))));
}

/// Extract 3rd element (index 2) of a proper instruction list via inline car/cdr loads.
// macro
[[nodiscard]] AlVal xav_i2(auto x) {
  return al_quasiquote(sexp(al_sym("car"), sexp(al_sym("cdr"), sexp(al_sym("cdr"), al_unquote(x)))));
}

/// Extract 4th element (index 3) of a proper instruction list via inline car/cdr loads.
// macro
[[nodiscard]] AlVal xav_i3(auto x) {
  return al_quasiquote(sexp(
    al_sym("car"),
    sexp(al_sym("cdr"), sexp(al_sym("cdr"), sexp(al_sym("cdr"), al_unquote(x))))
  ));
}

/// Extract 5th element (index 4) of a proper instruction list via inline car/cdr loads.
// macro
[[nodiscard]] AlVal xav_i4(auto x) {
  return al_quasiquote(sexp(
    al_sym("car"),
    sexp(
      al_sym("cdr"),
      sexp(al_sym("cdr"), sexp(al_sym("cdr"), sexp(al_sym("cdr"), al_unquote(x))))
    )
  ));
}

/// Extract 6th element (index 5) of a proper instruction list via inline car/cdr loads.
// macro
[[nodiscard]] AlVal xav_i5(auto x) {
  return al_quasiquote(sexp(
    al_sym("car"),
    sexp(
      al_sym("cdr"),
      sexp(
        al_sym("cdr"),
        sexp(al_sym("cdr"), sexp(al_sym("cdr"), sexp(al_sym("cdr"), al_unquote(x))))
      )
    )
  ));
}

/// Inline single-bit register mask (1 << r) for hot MIR dataflow loops.
// macro
[[nodiscard]] AlVal xav_bitm(auto r) {
  return al_quasiquote(sexp(al_sym("fxshl"), int64_t{1}, al_unquote(r)));
}

/// Inline bit-test predicate on an abstract-state flags word.
// macro
[[nodiscard]] AlVal xav_flag_pm(auto flags, auto bit) {
  return al_quasiquote(sexp(
    al_sym("not"),
    sexp(
      al_sym("fx="),
      sexp(al_sym("fxand"), al_unquote(flags), al_unquote(bit)),
      int64_t{0}
    )
  ));
}

/// Hygienic multi-value error-chain binder.
/// Each step is:
///   ((ok-var ... err-var) expr [custom-err-expr])
///   (let ((var expr) ...))
///   (guard pred-expr err-expr)
// macro
[[nodiscard]] AlVal xav_bind_ok(auto fail_fn, auto steps, const std::vector<AlVal>& body) {
  if (al_is_null(steps)) {
    if (al_list_empty(body)) {
      return nullptr;
    } else if (al_list_empty(al_tail(body))) {
      return al_head(body);
    } else {
      return al_quasiquote(sexp(al_sym("progn"), al_unquote_splice(body)));
    }
  } else {
    const auto st = al_head(steps);
    if (al_eq(al_head(st), al_sym("let"))) {
      return al_quasiquote(sexp(
        al_sym("let*"),
        al_unquote(al_head(al_tail(st))),
        sexp(
          al_sym("xav-bind-ok"),
          al_unquote(fail_fn),
          al_unquote(al_tail(steps)),
          al_unquote_splice(body)
        )
      ));
    } else if (al_eq(al_head(st), al_sym("guard"))) {
      return al_quasiquote(sexp(
        al_sym("if"),
        sexp(al_sym("not"), al_unquote(al_head(al_tail(st)))),
        sexp(al_unquote(fail_fn), al_unquote(al_nth(int64_t{2}, st))),
        sexp(
          al_sym("xav-bind-ok"),
          al_unquote(fail_fn),
          al_unquote(al_tail(steps)),
          al_unquote_splice(body)
        )
      ));
    } else {
      const auto vars = al_head(st);
      const auto expr = al_head(al_tail(st));
      const auto okv = al_head(vars);
      const auto err_expr = al_if(al_is_pair(al_tail(al_tail(st))), [&]() { return al_nth(int64_t{2}, st); }, [&]() { return al_head(al_reverse(vars)); });
      return al_quasiquote(sexp(
        al_sym("bind"),
        al_unquote(vars),
        al_unquote(expr),
        sexp(
          al_sym("if"),
          sexp(al_sym("null"), al_unquote(okv)),
          sexp(al_unquote(fail_fn), al_unquote(err_expr)),
          sexp(
            al_sym("xav-bind-ok"),
            al_unquote(fail_fn),
            al_unquote(al_tail(steps)),
            al_unquote_splice(body)
          )
        )
      ));
    }
  }
}

/// Prepend multiple (list ...) instruction specs onto acc in order.
// macro
[[nodiscard]] AlVal xav_push_insts(auto acc, const std::vector<AlVal>& specs) {
  if (al_list_empty(specs)) {
    return acc;
  } else {
    return al_quasiquote(sexp(
      al_sym("cons"),
      sexp(al_sym("list"), al_unquote_splice(al_head(specs))),
      sexp(al_sym("xav-push-insts"), al_unquote(acc), al_unquote_splice(al_tail(specs)))
    ));
  }
}

/// Negative fault-injection test builders (unframed / framed with canonical prologue & epilogue).
// macro
[[nodiscard]] AlVal xav_neg_case(auto name, auto noalloc, const std::vector<AlVal>& insts) {
  return al_quasiquote(sexp(
    al_sym("cons"),
    al_unquote(name),
    sexp(
      al_sym("list"),
      sexp(
        al_sym("list"),
        sexp(al_sym("quote"), al_sym("xa-ir-dump")),
        al_unquote(noalloc),
        nullptr,
        sexp(al_sym("list"), al_unquote_splice(insts))
      )
    )
  ));
}

/// Build a negative IR fault-injection test wrapped in canonical framed prologue/epilogue.
// macro
[[nodiscard]] AlVal xav_neg_framed(auto name, auto noalloc, auto fn_name, auto nslots, const std::vector<AlVal>& body) {
  return al_quasiquote(sexp(
    al_sym("xav-neg-case"),
    al_unquote(name),
    al_unquote(noalloc),
    sexp(al_sym("list"), int64_t{0}, al_unquote(fn_name)),
    sexp(al_sym("list"), int64_t{18}, int64_t{5}),
    sexp(al_sym("list"), int64_t{1}, int64_t{5}, int64_t{4}),
    sexp(al_sym("list"), int64_t{20}, al_unquote(nslots)),
    sexp(al_sym("list"), int64_t{18}, int64_t{3}),
    sexp(al_sym("list"), int64_t{18}, int64_t{14}),
    sexp(al_sym("list"), int64_t{18}, int64_t{15}),
    al_unquote_splice(body),
    sexp(al_sym("list"), int64_t{2}, int64_t{15}, int64_t{5}, int64_t{-32}),
    sexp(al_sym("list"), int64_t{2}, int64_t{14}, int64_t{5}, int64_t{-24}),
    sexp(al_sym("list"), int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
    sexp(al_sym("list"), int64_t{1}, int64_t{4}, int64_t{5}),
    sexp(al_sym("list"), int64_t{19}, int64_t{5}),
    sexp(al_sym("list"), int64_t{21})
  ));
}

/// Return a 3-value failure tuple for xav-bind-ok error-chaining.
[[nodiscard]] std::tuple<bool, AlVal, std::string> xav_fail3(std::string msg) {
  return std::make_tuple(false, nullptr, msg);
}

/// Write text to stdout without duplicating a trailing newline.
// effects: !io
[[nodiscard]] AlVal xav_write_stdout(std::string s) {
  const auto n = al_len(s);
  if (n == int64_t{0}) {
    return nullptr;
  } else if (al_at(s, al_fx_sub(n, int64_t{1})) == int64_t{10}) {
    return al_print(al_sub(s, int64_t{0}, al_fx_sub(n, int64_t{1})));
  } else {
    return al_print(s);
  }
}

/// Write text to stderr (falling back to stdout when /dev/stderr is absent).
// effects: (!io !fs-ro)
[[nodiscard]] AlVal xav_write_stderr(std::string s) {
  const auto n = al_len(s);
  if (n == int64_t{0}) {
    return nullptr;
  } else if (!al_is_null(al_sys_stat("/dev/stderr"))) {
    if (al_at(s, int64_t{-1}) == int64_t{10}) {
      return al_print_err(al_sub(s, int64_t{0}, al_fx_sub(n, int64_t{1})));
    } else {
      return al_print_err(s);
    }
  } else {
    return xav_write_stdout(s);
  }
}

/// Print a formatted CLI error to stderr and return failure exit code 1.
// effects: (!io !fs-ro)
[[nodiscard]] int64_t xav_err(std::string msg) {
  (void)(xav_write_stderr(al_cat("alien-ir-verify: error: ", msg, "\n")));
  return int64_t{1};
}

/// Tail-recursively prepend reversed list elements onto a tail without stack growth.
template <typename A = AlVal>
[[nodiscard]] std::vector<A> xav_rev_append(std::vector<A> rxs, std::vector<A> tail) {
  if (al_list_empty(rxs)) {
    return tail;
  } else {
    return xav_rev_append(al_tail(rxs), al_cons(al_head(rxs), tail));
  }
}

/// Concatenate two lists in O(n) via tail-recursive reverse-append for large IR streams.
template <typename A = AlVal>
[[nodiscard]] std::vector<A> xav_append_fast(std::vector<A> xs, std::vector<A> ys) {
  return xav_rev_append(al_reverse(xs), ys);
}

/// Return true if every element of a list satisfies an effect-polymorphic predicate.
// effects: !e
template <typename A = AlVal>
[[nodiscard]] bool xav_list_all_p(std::type_identity_t<std::function<bool(A)>> pred, std::vector<A> xs) {
  if (al_list_empty(xs)) {
    return true;
  } else if (al_truthy(pred(al_head(xs)))) {
    return xav_list_all_p(pred, al_tail(xs));
  } else {
    return false;
  }
}

/// Return true if any element of a list satisfies an effect-polymorphic predicate.
// effects: !e
template <typename A = AlVal>
[[nodiscard]] bool xav_list_any_p(std::type_identity_t<std::function<bool(A)>> pred, std::vector<A> xs) {
  if (al_list_empty(xs)) {
    return false;
  } else if (al_truthy(pred(al_head(xs)))) {
    return true;
  } else {
    return xav_list_any_p(pred, al_tail(xs));
  }
}

/// Left-fold a list using an effect-polymorphic accumulator step function.
// effects: !e
template <typename A = AlVal, typename B = AlVal>
[[nodiscard]] B xav_list_fold(std::type_identity_t<std::function<B(B, A)>> f, B acc, std::vector<A> xs) {
  if (al_list_empty(xs)) {
    return acc;
  } else {
    return xav_list_fold(f, f(acc, al_head(xs)), al_tail(xs));
  }
}

/// Tail-recursive proper-list length counter returning -1 on improper/dotted lists (4x unrolled).
[[nodiscard]] int64_t xav_list_len_loop(auto xs, int64_t acc) {
  if (al_is_null(xs)) {
    return acc;
  } else if (!al_is_pair(xs)) {
    return int64_t{-1};
  } else {
    const auto t1 = al_tail(xs);
    if (al_is_null(t1)) {
      return al_fx_add(acc, int64_t{1});
    } else if (!al_is_pair(t1)) {
      return int64_t{-1};
    } else {
      const auto t2 = al_tail(t1);
      if (al_is_null(t2)) {
        return al_fx_add(acc, int64_t{2});
      } else if (!al_is_pair(t2)) {
        return int64_t{-1};
      } else {
        const auto t3 = al_tail(t2);
        if (al_is_null(t3)) {
          return al_fx_add(acc, int64_t{3});
        } else if (!al_is_pair(t3)) {
          return int64_t{-1};
        } else {
          return xav_list_len_loop(al_tail(t3), al_fx_add(acc, int64_t{4}));
        }
      }
    }
  }
}

/// Return proper list length or -1 for dotted lists during strict instruction arity checks.
/// Unrolls lengths 0..6 inline to avoid recursive calls on 1..6-element IR instructions.
[[nodiscard]] int64_t xav_list_len(auto xs) {
  if (al_is_null(xs)) {
    return int64_t{0};
  } else if (!al_is_pair(xs)) {
    return int64_t{-1};
  } else {
    const auto t1 = al_tail(xs);
    if (al_is_null(t1)) {
      return int64_t{1};
    } else if (!al_is_pair(t1)) {
      return int64_t{-1};
    } else {
      const auto t2 = al_tail(t1);
      if (al_is_null(t2)) {
        return int64_t{2};
      } else if (!al_is_pair(t2)) {
        return int64_t{-1};
      } else {
        const auto t3 = al_tail(t2);
        if (al_is_null(t3)) {
          return int64_t{3};
        } else if (!al_is_pair(t3)) {
          return int64_t{-1};
        } else {
          const auto t4 = al_tail(t3);
          if (al_is_null(t4)) {
            return int64_t{4};
          } else if (!al_is_pair(t4)) {
            return int64_t{-1};
          } else {
            const auto t5 = al_tail(t4);
            if (al_is_null(t5)) {
              return int64_t{5};
            } else if (!al_is_pair(t5)) {
              return int64_t{-1};
            } else {
              const auto t6 = al_tail(t5);
              if (al_is_null(t6)) {
                return int64_t{6};
              } else if (!al_is_pair(t6)) {
                return int64_t{-1};
              } else {
                return xav_list_len_loop(t6, int64_t{6});
              }
            }
          }
        }
      }
    }
  }
}

/// Compute clamped non-negative elapsed milliseconds since a sys-time-ns timestamp.
// effects: !io
[[nodiscard]] int64_t xav_ms_since(auto t0) {
  const auto dt = (al_sys_time_ns() - t0);
  if (dt < int64_t{0}) {
    return int64_t{0};
  } else {
    return al_div(dt, int64_t{1000000});
  }
}

/// Return true if a byte is ASCII space, tab, LF, or CR.
[[nodiscard]] bool xav_is_ws(int64_t cc) {
  return ((cc == int64_t{32}) || (cc == int64_t{9}) || (cc == int64_t{10}) || (cc == int64_t{13}));
}

/// Scan forward past leading ASCII whitespace and return the first non-whitespace index.
[[nodiscard]] int64_t xav_trim_left(std::string s, int64_t i, int64_t n) {
  if (i >= n) {
    return n;
  } else if (xav_is_ws(al_at(s, i))) {
    return xav_trim_left(s, al_fx_add(i, int64_t{1}), n);
  } else {
    return i;
  }
}

/// Scan backward past trailing ASCII whitespace and return the trimmed end index.
[[nodiscard]] int64_t xav_trim_right(std::string s, int64_t end, int64_t lo) {
  if (end <= lo) {
    return lo;
  } else if (xav_is_ws(al_at(s, al_fx_sub(end, int64_t{1})))) {
    return xav_trim_right(s, al_fx_sub(end, int64_t{1}), lo);
  } else {
    return end;
  }
}

/// Strip leading and trailing ASCII whitespace from a string.
[[nodiscard]] std::string xav_trim(std::string s) {
  const auto n = al_len(s);
  const auto lo = xav_trim_left(s, int64_t{0}, n);
  const auto hi = xav_trim_right(s, n, lo);
  if (lo >= hi) {
    return "";
  } else {
    return al_sub(s, lo, hi);
  }
}

/// Tail-recursively trim trailing CR/LF bytes from command output.
[[nodiscard]] std::string xav_rstrip_nl_loop(std::string s, int64_t end) {
  if (end <= int64_t{0}) {
    return "";
  } else {
    const auto cc = al_at(s, al_fx_sub(end, int64_t{1}));
    if ((cc == int64_t{10}) || (cc == int64_t{13})) {
      return xav_rstrip_nl_loop(s, al_fx_sub(end, int64_t{1}));
    } else {
      return al_sub(s, int64_t{0}, end);
    }
  }
}

/// Strip trailing CR/LF characters from a string.
[[nodiscard]] std::string xav_rstrip_nl(std::string s) {
  return xav_rstrip_nl_loop(s, al_len(s));
}

/// Cap diagnostic stdout/stderr snippets to a maximum byte length.
[[nodiscard]] std::string xav_trunc(std::string s, int64_t maxn) {
  if (al_len(s) <= maxn) {
    return s;
  } else {
    return al_sub(s, int64_t{0}, maxn);
  }
}

/// Match a literal prefix without an interpreted per-byte loop.
[[nodiscard]] bool xav_str_starts_with_p(std::string s, std::string pfx) {
  return al_string_eq_at(s, int64_t{0}, pfx);
}

/// Match a literal suffix, rejecting shorter strings before computing the offset.
[[nodiscard]] bool xav_str_ends_with_p(std::string s, std::string sfx) {
  const auto start = al_fx_sub(al_len(s), al_len(sfx));
  return ((start >= int64_t{0}) && al_string_eq_at(s, start, sfx));
}

/// Return true if haystack contains the literal substring.
[[nodiscard]] bool xav_str_contains_p(std::string hay, std::string needle) {
  return (al_string_find(hay, needle, int64_t{0}) >= int64_t{0});
}

/// Verify that every byte in a string slice is an ASCII decimal digit (0-9).
[[nodiscard]] bool xav_all_digits_p(std::string s, int64_t i, int64_t end) {
  if (i >= end) {
    return true;
  } else {
    const auto cc = al_at(s, i);
    if ((cc >= int64_t{48}) && (cc <= int64_t{57})) {
      return xav_all_digits_p(s, al_fx_add(i, int64_t{1}), end);
    } else {
      return false;
    }
  }
}

/// Return true if a byte is an ASCII hexadecimal digit.
[[nodiscard]] bool xav_is_hex_char_p(int64_t cc) {
  return (((cc >= int64_t{48}) && (cc <= int64_t{57})) ||
    ((cc >= int64_t{97}) && (cc <= int64_t{102})) ||
    ((cc >= int64_t{65}) && (cc <= int64_t{70})));
}

/// Tail-recursive hex-character check over a string range.
[[nodiscard]] bool xav_all_hex_loop(std::string s, int64_t i, int64_t end) {
  if (i >= end) {
    return true;
  } else if (xav_is_hex_char_p(al_at(s, i))) {
    return xav_all_hex_loop(s, al_fx_add(i, int64_t{1}), end);
  } else {
    return false;
  }
}

/// Return true if a non-empty string consists solely of hexadecimal digits.
[[nodiscard]] bool xav_all_hex_p(std::string s) {
  const auto n = al_len(s);
  if (n == int64_t{0}) {
    return false;
  } else {
    return xav_all_hex_loop(s, int64_t{0}, n);
  }
}

/// Decode a single ASCII hex digit byte to 0..15, or -1 if invalid.
[[nodiscard]] int64_t xav_hex_val(int64_t cc) {
  if ((cc >= int64_t{48}) && (cc <= int64_t{57})) {
    return al_fx_sub(cc, int64_t{48});
  } else if ((cc >= int64_t{97}) && (cc <= int64_t{102})) {
    return al_fx_sub(cc, int64_t{87});
  } else if ((cc >= int64_t{65}) && (cc <= int64_t{70})) {
    return al_fx_sub(cc, int64_t{55});
  } else {
    return int64_t{-1};
  }
}

/// Accumulate an unsigned hexadecimal integer from ASCII bytes, returning nil on invalid bytes.
[[nodiscard]] AlVal xav_parse_hex_loop(std::string s, int64_t i, int64_t n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto d = xav_hex_val(al_at(s, i));
    if (d < int64_t{0}) {
      return nullptr;
    } else {
      return xav_parse_hex_loop(s, al_fx_add(i, int64_t{1}), n, ((acc * int64_t{16}) + d));
    }
  }
}

/// Parse an optional-0x hexadecimal string (used for objdump addresses and immediates).
[[nodiscard]] AlVal xav_parse_hex(std::string s) {
  const auto s1 = al_if(xav_str_starts_with_p(s, "0x"), [&]() { return al_sub(s, int64_t{2}, al_len(s)); }, [&]() { return s; });
  const auto n = al_len(s1);
  if (n == int64_t{0}) {
    return nullptr;
  } else {
    return xav_parse_hex_loop(s1, int64_t{0}, n, int64_t{0});
  }
}

/// Join a directory path and filename with a single slash separator.
[[nodiscard]] std::string xav_path_join(std::string dir, std::string name) {
  const auto n = al_len(dir);
  if (n == int64_t{0}) {
    return name;
  } else if (al_at(dir, al_fx_sub(n, int64_t{1})) == int64_t{47}) {
    return al_cat(dir, name);
  } else {
    return al_cat(dir, "/", name);
  }
}

/// Return true if path exists and is a regular file (S_IFREG) under guarded sys-stat (failing closed on EACCES/ELOOP/FIFO).
// effects: (!fs-ro !try)
[[nodiscard]] bool xav_file_exists_p(std::string path) {
  const auto sr = al_try([=]() -> AlVal {
    return al_sys_stat(path);
  });
  const auto st = al_if((al_is_vec(sr) && al_eq(al_at_c<0>(sr), al_sym("ok"))), [&]() { return al_at_c<1>(sr); }, [&]() { return nullptr; });
  return ((!al_is_null(st)) && ((al_nth(int64_t{2}, st) & int64_t{61440}) == int64_t{32768}));
}

/// Return true if path is an existing regular file (S_IFREG) with any execute bit set, failing closed on stat errors.
// effects: (!fs-ro !try)
[[nodiscard]] bool xav_executable_p(std::string path) {
  const auto sr = al_try([=]() -> AlVal {
    return al_sys_stat(path);
  });
  const auto st = al_if((al_is_vec(sr) && al_eq(al_at_c<0>(sr), al_sym("ok"))), [&]() { return al_at_c<1>(sr); }, [&]() { return nullptr; });
  return ((!al_is_null(st)) &&
    ((al_nth(int64_t{2}, st) & int64_t{61440}) == int64_t{32768}) &&
    (!((al_nth(int64_t{2}, st) & int64_t{73}) == int64_t{0})));
}

/// Locate an optional host binary (objdump, as) in standard bin dirs, safe ~/.local/bin, or PATH.
// effects: (!fs-ro !exec !try)
[[nodiscard]] std::optional<std::string> xav_resolve_tool(std::string name) {
  if (xav_executable_p(al_cat("/usr/bin/", name))) {
    return al_cat("/usr/bin/", name);
  } else if (xav_executable_p(al_cat("/bin/", name))) {
    return al_cat("/bin/", name);
  } else if (xav_executable_p(al_cat("/usr/local/bin/", name))) {
    return al_cat("/usr/local/bin/", name);
  } else {
    const auto sh_cmd = "chk() { [ -O \"$1\" ] || return 1; m=$(ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ?\?\?\?\?\?\?\?w*) return 1;; ?\?\?\?\?w*) set -- \"$1\" $m; g=$(id -gn 2>/dev/null) || return 1; [ \"$5\" = \"$g\" ] || return 1;; esac; return 0; }; case \"$1\" in ''|.|*/*|*..*) exit 1;; esac; nl='\n'; case \"$HOME\" in /*) case \"$HOME\" in */..|*/../*|*\"$nl\"*) ;; *) p=\"$HOME/.local/bin/$1\"; if [ -f \"$p\" ] && [ -x \"$p\" ] && chk \"$HOME/.local/bin\" && chk \"$p\"; then printf '%s' \"$p\"; exit 0; fi ;; esac ;; esac; p=$(command -v \"$1\" 2>/dev/null); case \"$p\" in /*) printf '%s' \"$p\" ;; esac";
    const auto ex = al_sys_exec(al_list("/bin/sh", "-c", sh_cmd, "_", name), "");
    const auto found = al_if((al_nth(int64_t{0}, ex) == int64_t{0}), [&]() { return xav_trim(al_nth(int64_t{1}, ex)); }, [&]() { return ""; });
    if ((al_len(found) > int64_t{0}) && xav_executable_p(found)) {
      return found;
    } else {
      return std::nullopt;
    }
  }
}

/// Create a umask-077 private scratch directory for temporary IR, ELF, and GAS artifacts.
// effects: !exec
[[nodiscard]] std::pair<bool, std::string> xav_mktemp_dir() {
  const auto ex = al_sys_exec(al_list(
    "/bin/sh",
    "-c",
    "PATH=/usr/bin:/bin; umask 077; mktemp -d \"${TMPDIR:-/tmp}/xa_irv.XXXXXXXX\""
  ), "");
  const auto rc = al_nth(int64_t{0}, ex);
  const auto td = xav_rstrip_nl(al_nth(int64_t{1}, ex));
  if ((rc == int64_t{0}) && (al_len(td) > int64_t{0}) && (al_at_c<0>(td) == int64_t{47})) {
    return std::pair<bool, std::string>{true, td};
  } else {
    return std::pair<bool, std::string>{nullptr, "failed to create private temporary directory"};
  }
}

/// Recursively delete an absolute scratch directory after verification completes.
// effects: !exec
[[nodiscard]] AlVal xav_rm_rf(std::optional<std::string> td) {
  if ((!al_is_null(td)) && (al_len(td) > int64_t{0}) && (al_at_c<0>(td) == int64_t{47})) {
    return al_sys_exec(al_list("/bin/rm", "-rf", "--", td), "");
  } else {
    return nullptr;
  }
}

/// Run a subprocess via sys-exec and flag signal crashes or non-zero exits with truncated diagnostics.
// effects: !exec
[[nodiscard]] std::tuple<bool, std::string> xav_run_cmd(XaiStrList argv, std::string label) {
  const auto res = al_sys_exec(argv, "");
  const auto rc = al_nth(int64_t{0}, res);
  const auto out = al_nth(int64_t{1}, res);
  const auto err = al_nth(int64_t{2}, res);
  if ((rc < int64_t{0}) || (rc >= int64_t{128})) {
    return std::make_tuple(false, al_cat(label, " SIGNAL CRASH rc=", al_str(rc), " out=", xav_trunc(out, int64_t{180}), " err=", xav_trunc(err, int64_t{180})));
  } else if (!(rc == int64_t{0})) {
    return std::make_tuple(false, al_cat(label, " failed rc=", al_str(rc), " out=", xav_trunc(out, int64_t{180}), " err=", xav_trunc(err, int64_t{180})));
  } else {
    return std::make_tuple(true, out);
  }
}

/// Tail-recursively split a buffer on LF bytes using bytes-find-byte.
[[nodiscard]] XaiStrList xav_split_lines_loop(std::string s, int64_t i, int64_t n, XaiStrList acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    const auto nl = al_bytes_find_byte(s, i, int64_t{10});
    if (nl < int64_t{0}) {
      return al_reverse(al_cons(al_sub(s, i, n), acc));
    } else {
      return xav_split_lines_loop(s, al_fx_add(nl, int64_t{1}), n, al_cons(al_sub(s, i, nl), acc));
    }
  }
}

/// Split subprocess output into a list of newline-delimited lines.
[[nodiscard]] XaiStrList xav_split_lines(std::string s) {
  return xav_split_lines_loop(s, int64_t{0}, al_len(s), {});
}

/// Insert the entries of set `src` missing from set `dst` into `dst` (an unordered zero-allocation map-fold: the
/// union does not depend on the visiting order, so no sorted key list is built).
// local
[[nodiscard]] XaiStrSet xav_map_union_into(XaiStrSet src, XaiStrSet dst) {
  return al_map_fold([=](XaiStrSet acc, auto k, auto v) -> XaiStrSet {
    if (al_has(acc, k)) {
      return acc;
    } else {
      return al_put(acc, k, v);
    }
  }, dst, src);
}

/// Union the P1 sets, retaining either input unchanged when they already agree.
[[nodiscard]] XaiStrSet xav_map_union(XaiStrSet a, XaiStrSet b) {
  if (al_eq(a, b)) {
    return a;
  } else if (al_len(a) == int64_t{0}) {
    return b;
  } else if (al_len(b) == int64_t{0}) {
    return a;
  } else if (al_len(a) < al_len(b)) {
    return xav_map_union_into(a, b);
  } else {
    return xav_map_union_into(b, a);
  }
}

/// Compare boolean sets without materializing and sorting their keys.
template <typename K = AlVal>
[[nodiscard]] bool xav_set_eq_p(std::unordered_map<K, bool> a, std::unordered_map<K, bool> b) {
  return al_equal(a, b);
}

/// Encode a live rslots tag (`nil`, `'fx`, `'nfx`, `'nfx-nil`, `'uninit`, `t`, `'clob`, `'adr`) into a 3-bit code
/// `0..7`, or `-1` for any other tag (such as legacy `'alloc`, which routes to the overflow HAMT map losslessly).
/// `'clob` (code 6) marks a frame spill of a call-clobbered dead register (top of the join lattice); `'adr` (code 7)
/// marks an R2-03 address spill right below `'clob`.
// local
[[nodiscard]] int64_t xav_rs_enc(auto v) {
  if (al_is_null(v)) {
    return int64_t{0};
  } else if (al_eq(v, al_sym("fx"))) {
    return int64_t{1};
  } else if (al_eq(v, al_sym("nfx"))) {
    return int64_t{2};
  } else if (al_eq(v, al_sym("nfx-nil"))) {
    return int64_t{3};
  } else if (al_eq(v, al_sym("uninit"))) {
    return int64_t{4};
  } else if (al_eq(v, true)) {
    return int64_t{5};
  } else if (al_eq(v, al_sym("clob"))) {
    return int64_t{6};
  } else if (al_eq(v, al_sym("adr"))) {
    return int64_t{7};
  } else {
    return int64_t{-1};
  }
}

/// Decode a 3-bit rslots code `0..7` back to its symbolic/boolean tag.
// local
[[nodiscard]] AlVal xav_rs_dec(int64_t c) {
  const auto xar_case_k = c;
  switch (al_int(xar_case_k)) {
    case int64_t{0}:
    {
      return nullptr;
    }
    case int64_t{1}:
    {
      return al_sym("fx");
    }
    case int64_t{2}:
    {
      return al_sym("nfx");
    }
    case int64_t{3}:
    {
      return al_sym("nfx-nil");
    }
    case int64_t{4}:
    {
      return al_sym("uninit");
    }
    case int64_t{6}:
    {
      return al_sym("clob");
    }
    case int64_t{7}:
    {
      return al_sym("adr");
    }
    default: {
      return true;
    }
  }
}

/// Replace 3-bit lane `slot` (`0..18`, bits `0..56`, leaving bits `57..60` always zero) in word `w` with code `c` (`0..7`).
// local
[[nodiscard]] int64_t xav_rs_set_lane(int64_t w, int64_t slot, int64_t c) {
  const auto sh = al_fx_mul(slot, int64_t{3});
  return ((w & (al_shl(int64_t{7}, sh) ^ int64_t{-1})) | al_shl(c, sh));
}

/// Read slot tag at rbp-relative offset `off` from compact bit-packed `rs` (`i64` for slots 0..18, or `(w0 w1 . ov)`).
[[nodiscard]] AlVal xav_rs_get(XaiRslotsMap rs, int64_t off) {
  if (al_eq(rs, int64_t{0})) {
    return nullptr;
  } else if (((off & int64_t{7}) == int64_t{0}) && (off <= int64_t{-16})) {
    const auto slot = al_shr(al_fx_sub(int64_t{-16}, off), int64_t{3});
    if (slot < int64_t{19}) {
      const auto w0 = al_if(al_is_int(rs), [&]() { return rs; }, [&]() { return al_head(rs); });
      const auto c = (al_shr(w0, al_fx_mul(slot, int64_t{3})) & int64_t{7});
      if (!(c == int64_t{0})) {
        return xav_rs_dec(c);
      } else if (al_is_int(rs)) {
        return nullptr;
      } else {
        const auto ov = al_tail(al_tail(rs));
        if (al_len(ov) == int64_t{0}) {
          return nullptr;
        } else {
          return al_get(ov, off);
        }
      }
    } else if (al_is_int(rs)) {
      return nullptr;
    } else if (slot < int64_t{38}) {
      const auto c = (al_shr(al_head(al_tail(rs)), al_fx_mul(al_fx_sub(slot, int64_t{19}), int64_t{3})) & int64_t{7});
      if (!(c == int64_t{0})) {
        return xav_rs_dec(c);
      } else {
        const auto ov = al_tail(al_tail(rs));
        if (al_len(ov) == int64_t{0}) {
          return nullptr;
        } else {
          return al_get(ov, off);
        }
      }
    } else {
      const auto ov = al_tail(al_tail(rs));
      if (al_len(ov) == int64_t{0}) {
        return nullptr;
      } else {
        return al_get(ov, off);
      }
    }
  } else if (al_is_int(rs)) {
    return nullptr;
  } else {
    const auto ov = al_tail(al_tail(rs));
    if (al_len(ov) == int64_t{0}) {
      return nullptr;
    } else {
      return al_get(ov, off);
    }
  }
}

/// Update slot tag at rbp-relative offset `off` in compact bit-packed `rs`, preserving eq when unchanged,
/// keeping slots `0..18` (`-16..-160`) as an unboxed 57-bit fixnum, slots `19..37` (`-168..-312`) in `w1`,
/// and routing deeper slots or unknown tags to the overflow HAMT map `ov`.
[[nodiscard]] XaiRslotsMap xav_rs_put(XaiRslotsMap rs, int64_t off, auto val) {
  const auto c = xav_rs_enc(val);
  if ((c >= int64_t{0}) &&
    ((off & int64_t{7}) == int64_t{0}) &&
    (off <= int64_t{-16}) &&
    (off >= int64_t{-160})) {
    const auto slot = al_shr(al_fx_sub(int64_t{-16}, off), int64_t{3});
    const auto w0 = al_if(al_is_int(rs), [&]() { return rs; }, [&]() { return al_head(rs); });
    const auto nw0 = xav_rs_set_lane(w0, slot, c);
    if (al_is_int(rs)) {
      if (nw0 == w0) {
        return rs;
      } else {
        return nw0;
      }
    } else {
      const auto w1 = al_head(al_tail(rs));
      const auto ov = al_tail(al_tail(rs));
      const auto nov = al_if(((al_len(ov) > int64_t{0}) && al_has(ov, off)), [&]() { return al_del(ov, off); }, [&]() { return ov; });
      if ((nw0 == w0) && al_eq(nov, ov)) {
        return rs;
      } else if ((w1 == int64_t{0}) && (al_len(nov) == int64_t{0})) {
        return nw0;
      } else {
        return al_cons(nw0, al_cons(w1, nov));
      }
    }
  } else if ((c >= int64_t{0}) &&
    ((off & int64_t{7}) == int64_t{0}) &&
    (off <= int64_t{-168}) &&
    (off >= int64_t{-312})) {
    const auto slot = al_fx_sub(al_shr(al_fx_sub(int64_t{-16}, off), int64_t{3}), int64_t{19});
    const auto w0 = al_if(al_is_int(rs), [&]() { return rs; }, [&]() { return al_head(rs); });
    const auto w1 = al_if(al_is_int(rs), [&]() { return int64_t{0}; }, [&]() { return al_head(al_tail(rs)); });
    const auto ov = al_if(al_is_int(rs), [&]() { return AlMap{}; }, [&]() { return al_tail(al_tail(rs)); });
    const auto nw1 = xav_rs_set_lane(w1, slot, c);
    const auto nov = al_if(((al_len(ov) > int64_t{0}) && al_has(ov, off)), [&]() { return al_del(ov, off); }, [&]() { return ov; });
    if ((nw1 == w1) && al_eq(nov, ov)) {
      return rs;
    } else if ((nw1 == int64_t{0}) && (al_len(nov) == int64_t{0})) {
      return w0;
    } else {
      return al_cons(w0, al_cons(nw1, nov));
    }
  } else {
    const auto w0a = al_if(al_is_int(rs), [&]() { return rs; }, [&]() { return al_head(rs); });
    const auto w1a = al_if(al_is_int(rs), [&]() { return int64_t{0}; }, [&]() { return al_head(al_tail(rs)); });
    const auto ov = al_if(al_is_int(rs), [&]() { return AlMap{}; }, [&]() { return al_tail(al_tail(rs)); });
    const auto w0 = al_if((((off & int64_t{7}) == int64_t{0}) && (off <= int64_t{-16}) && (off >= int64_t{-160})), [&]() { return xav_rs_set_lane(w0a, al_shr(al_fx_sub(int64_t{-16}, off), int64_t{3}), int64_t{0}); }, [&]() { return w0a; });
    const auto w1 = [&]() -> AlVal {
      if (((off & int64_t{7}) == int64_t{0}) && (off <= int64_t{-168}) && (off >= int64_t{-312})) {
        return xav_rs_set_lane(
          w1a,
          al_fx_sub(al_shr(al_fx_sub(int64_t{-16}, off), int64_t{3}), int64_t{19}),
          int64_t{0}
        );
      } else {
        return w1a;
      }
    }();
    const auto oldv = al_if((al_len(ov) == int64_t{0}), [&]() { return nullptr; }, [&]() { return al_get(ov, off); });
    if ((w0 == w0a) && (w1 == w1a) && al_eq(oldv, val)) {
      return rs;
    } else {
      const auto nov = al_if(al_is_null(val), [&]() { return al_del(ov, off); }, [&]() { return al_put(ov, off, val); });
      if ((w1 == int64_t{0}) && (al_len(nov) == int64_t{0})) {
        return w0;
      } else {
        return al_cons(w0, al_cons(w1, nov));
      }
    }
  }
}

/// Delete slot tag at rbp-relative offset `off` from compact bit-packed `rs`.
[[nodiscard]] XaiRslotsMap xav_rs_del(XaiRslotsMap rs, int64_t off) {
  if (al_eq(rs, int64_t{0})) {
    return rs;
  } else {
    return xav_rs_put(rs, off, nullptr);
  }
}

/// Join two 3-bit slot codes `ca`, `cb` using the exact `xav-rslots-merge-val` lattice.
// local
[[nodiscard]] int64_t xav_rs_merge_code(int64_t ca, int64_t cb) {
  if ((ca == int64_t{6}) || (cb == int64_t{6})) {
    return int64_t{6};
  } else if ((ca == int64_t{7}) || (cb == int64_t{7})) {
    return int64_t{7};
  } else if ((ca == int64_t{5}) || (cb == int64_t{5})) {
    return int64_t{5};
  } else if ((ca == int64_t{4}) || (cb == int64_t{4})) {
    return int64_t{4};
  } else if ((ca == int64_t{2}) || (cb == int64_t{2})) {
    return int64_t{2};
  } else if ((ca == int64_t{3}) || (cb == int64_t{3})) {
    return int64_t{3};
  } else if ((ca == int64_t{1}) && (cb == int64_t{1})) {
    return int64_t{1};
  } else {
    return int64_t{0};
  }
}

/// Merge differing 3-bit lanes of two 57-bit fixnum slot words `wa`, `wb` (19 lanes, bounded by `sh < 57`).
// local
[[nodiscard]] int64_t xav_rs_merge_word(int64_t wa, int64_t wb, int64_t diff, int64_t sh) {
  if ((diff == int64_t{0}) || (sh >= int64_t{57})) {
    return wa;
  } else if ((diff & int64_t{7}) == int64_t{0}) {
    return xav_rs_merge_word(wa, wb, al_shr(diff, int64_t{3}), al_fx_add(sh, int64_t{3}));
  } else {
    const auto ca = (al_shr(wa, sh) & int64_t{7});
    const auto cb = (al_shr(wb, sh) & int64_t{7});
    const auto cm = xav_rs_merge_code(ca, cb);
    const auto wa1 = al_if((cm == ca), [&]() { return wa; }, [&]() { return ((wa & (al_shl(int64_t{7}, sh) ^ int64_t{-1})) | al_shl(cm, sh)); });
    return xav_rs_merge_word(wa1, wb, al_shr(diff, int64_t{3}), al_fx_add(sh, int64_t{3}));
  }
}

/// Join stack-slot taints. A call-clobbered dead spill (`'clob`) dominates `'adr`, which dominates plain raw taint;
/// an allocation pointer survives only when both paths agree.
[[nodiscard]] AlVal xav_rslots_merge_val(auto va, auto vb) {
  if (al_eq(va, al_sym("clob")) || al_eq(vb, al_sym("clob"))) {
    return al_sym("clob");
  } else if (al_eq(va, al_sym("adr")) || al_eq(vb, al_sym("adr"))) {
    return al_sym("adr");
  } else if (al_eq(va, true) || al_eq(vb, true)) {
    return true;
  } else if (al_eq(va, al_sym("alloc")) && al_eq(vb, al_sym("alloc"))) {
    return al_sym("alloc");
  } else if (al_eq(va, al_sym("alloc")) || al_eq(vb, al_sym("alloc"))) {
    return true;
  } else if (al_eq(va, al_sym("uninit")) || al_eq(vb, al_sym("uninit"))) {
    return al_sym("uninit");
  } else if (al_eq(va, al_sym("nfx")) || al_eq(vb, al_sym("nfx"))) {
    return al_sym("nfx");
  } else if (al_eq(va, al_sym("nfx-nil")) || al_eq(vb, al_sym("nfx-nil"))) {
    return al_sym("nfx-nil");
  } else if (al_eq(va, al_sym("fx")) && al_eq(vb, al_sym("fx"))) {
    return al_sym("fx");
  } else {
    return nullptr;
  }
}

/// Update only left-hand overflow slots whose taint changes in the join.
[[nodiscard]] XaiRslotsOv xav_rslots_merge_left(XaiIntList ks, XaiRslotsOv a, XaiRslotsOv b) {
  if (al_list_empty(ks)) {
    return a;
  } else {
    const auto k = al_head(ks);
    const auto old = al_get(a, k);
    const auto v = xav_rslots_merge_val(old, al_get(b, k));
    return xav_rslots_merge_left(
      al_tail(ks),
      [&]() -> AlVal {
        if (al_eq(v, old)) {
          return a;
        } else if (al_is_null(v)) {
          return al_del(a, k);
        } else {
          return al_put(a, k, v);
        }
      }(),
      b
    );
  }
}

/// Add right-only overflow slots not in `orig-a`, demoting allocation pointers that lack left-hand proof.
[[nodiscard]] XaiRslotsOv xav_rslots_merge_right(XaiIntList ks, XaiRslotsOv orig_a, XaiRslotsOv acc, XaiRslotsOv b) {
  if (al_list_empty(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    const auto v = al_if(al_has(orig_a, k), [&]() { return nullptr; }, [&]() { return xav_rslots_merge_val(nullptr, al_get(b, k)); });
    return xav_rslots_merge_right(
      al_tail(ks),
      orig_a,
      al_if(al_is_null(v), [&]() { return acc; }, [&]() { return al_put(acc, k, v); }),
      b
    );
  }
}

/// Compare two overflow HAMT rslots maps by key/value eq without invoking generic equal.
// local
[[nodiscard]] bool xav_rslots_ov_eq_loop(XaiIntList ks, XaiRslotsOv a, XaiRslotsOv b) {
  if (al_list_empty(ks)) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto k = al_head(ks);
    return (al_has(b, k) && al_eq(al_get(a, k), al_get(b, k)));
  }())) {
    return xav_rslots_ov_eq_loop(al_tail(ks), a, b);
  } else {
    return false;
  }
}

/// Fast pointer-first equality for overflow HAMT rslots maps.
// local
[[nodiscard]] bool xav_rslots_ov_eq_p(XaiRslotsOv a, XaiRslotsOv b) {
  if (al_eq(a, b)) {
    return true;
  } else if (!(al_len(a) == al_len(b))) {
    return false;
  } else if (al_len(a) == int64_t{0}) {
    return true;
  } else {
    return xav_rslots_ov_eq_loop(al_map_keys(a), a, b);
  }
}

/// Merge two overflow HAMT rslots maps keeping `a` pointer-identical when unchanged.
// local
[[nodiscard]] XaiRslotsOv xav_rslots_ov_merge(XaiRslotsOv a, XaiRslotsOv b) {
  if (al_eq(a, b)) {
    return a;
  } else if (al_len(a) == int64_t{0}) {
    return xav_rslots_merge_right(al_map_keys(b), a, a, b);
  } else if (al_len(b) == int64_t{0}) {
    return xav_rslots_merge_left(al_map_keys(a), a, b);
  } else {
    return xav_rslots_merge_right(
      al_map_keys(b),
      a,
      xav_rslots_merge_left(al_map_keys(a), a, b),
      b
    );
  }
}

/// Fast O(1) equality for compact bit-packed `rslots` (1 instruction for <= 19-slot frames).
[[nodiscard]] bool xav_rslots_eq_p(XaiRslotsMap a, XaiRslotsMap b) {
  if (al_eq(a, b)) {
    return true;
  } else if (al_is_int(a) || al_is_int(b)) {
    return false;
  } else {
    return ((al_head(a) == al_head(b)) &&
      (al_head(al_tail(a)) == al_head(al_tail(b))) &&
      xav_rslots_ov_eq_p(al_tail(al_tail(a)), al_tail(al_tail(b))));
  }
}

/// Fold overflow keys `ks` into `acc` using full `(xav-rs-get a k)` / `(xav-rs-get b k)` so mixed packed+overflow slots stay canonical.
// local
[[nodiscard]] XaiRslotsMap xav_rslots_merge_ov_keys(XaiIntList ks, XaiRslotsMap a, XaiRslotsMap b, XaiRslotsMap acc) {
  if (al_list_empty(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    const auto v = xav_rslots_merge_val(xav_rs_get(a, k), xav_rs_get(b, k));
    return xav_rslots_merge_ov_keys(al_tail(ks), a, b, xav_rs_put(acc, k, v));
  }
}

/// True when any overflow key in `ks` falls in the 38-slot packed range (`-312..-16`, 8-aligned; only synthetic legacy `'alloc` slots).
// local
[[nodiscard]] bool xav_rs_ov_has_packed_p(XaiIntList ks) {
  if (al_list_empty(ks)) {
    return false;
  } else if (al_truthy([&]() -> AlVal {
    const auto k = al_head(ks);
    return ((k <= int64_t{-16}) && (k >= int64_t{-312}) && ((k & int64_t{7}) == int64_t{0}));
  }())) {
    return true;
  } else {
    return xav_rs_ov_has_packed_p(al_tail(ks));
  }
}

/// Merge two compact bit-packed `rslots` values with zero allocation for <= 19-slot frames and shared-HAMT fast paths.
[[nodiscard]] XaiRslotsMap xav_rslots_merge(XaiRslotsMap a, XaiRslotsMap b) {
  if (al_eq(a, b)) {
    return a;
  } else if (al_is_int(a) && al_is_int(b)) {
    return xav_rs_merge_word(a, b, (a ^ b), int64_t{0});
  } else {
    const auto w0a = al_if(al_is_int(a), [&]() { return a; }, [&]() { return al_head(a); });
    const auto w1a = al_if(al_is_int(a), [&]() { return int64_t{0}; }, [&]() { return al_head(al_tail(a)); });
    const auto ova = al_if(al_is_int(a), [&]() { return AlMap{}; }, [&]() { return al_tail(al_tail(a)); });
    const auto w0b = al_if(al_is_int(b), [&]() { return b; }, [&]() { return al_head(b); });
    const auto w1b = al_if(al_is_int(b), [&]() { return int64_t{0}; }, [&]() { return al_head(al_tail(b)); });
    const auto ovb = al_if(al_is_int(b), [&]() { return AlMap{}; }, [&]() { return al_tail(al_tail(b)); });
    const auto nw0 = al_if((w0a == w0b), [&]() { return w0a; }, [&]() { return xav_rs_merge_word(w0a, w0b, (w0a ^ w0b), int64_t{0}); });
    const auto nw1 = al_if((w1a == w1b), [&]() { return w1a; }, [&]() { return xav_rs_merge_word(w1a, w1b, (w1a ^ w1b), int64_t{0}); });
    if (al_eq(ova, ovb) || ((al_len(ova) == int64_t{0}) && (al_len(ovb) == int64_t{0}))) {
      if ((nw1 == int64_t{0}) && (al_len(ova) == int64_t{0})) {
        return nw0;
      } else if ((!al_is_int(a)) && (nw0 == w0a) && (nw1 == w1a)) {
        return a;
      } else {
        return al_cons(nw0, al_cons(nw1, ova));
      }
    } else {
      const auto ka = al_if((al_len(ova) == int64_t{0}), [&]() { return nullptr; }, [&]() { return al_map_keys(ova); });
      const auto kb = al_if((al_len(ovb) == int64_t{0}), [&]() { return nullptr; }, [&]() { return al_map_keys(ovb); });
      if (xav_rs_ov_has_packed_p(ka) || xav_rs_ov_has_packed_p(kb)) {
        const auto base = al_if((nw1 == int64_t{0}), [&]() { return nw0; }, [&]() { return al_cons(nw0, al_cons(nw1, AlMap{})); });
        const auto r1 = al_if(al_list_empty(ka), [&]() { return base; }, [&]() { return xav_rslots_merge_ov_keys(ka, a, b, base); });
        const auto r2 = al_if(al_list_empty(kb), [&]() { return r1; }, [&]() { return xav_rslots_merge_ov_keys(kb, a, b, r1); });
        if (xav_rslots_eq_p(a, r2)) {
          return a;
        } else {
          return r2;
        }
      } else {
        const auto nov0 = al_if(al_list_empty(ka), [&]() { return ova; }, [&]() { return xav_rslots_merge_left(ka, ova, ovb); });
        const auto nov = al_if(al_list_empty(kb), [&]() { return nov0; }, [&]() { return xav_rslots_merge_right(kb, ova, nov0, ovb); });
        if ((nw1 == int64_t{0}) && (al_len(nov) == int64_t{0})) {
          return nw0;
        } else if ((!al_is_int(a)) && (nw0 == w0a) && (nw1 == w1a) && al_eq(nov, ova)) {
          return a;
        } else {
          return al_cons(nw0, al_cons(nw1, nov));
        }
      }
    }
  }
}

/// True when any slot in 57-bit word `w` (starting at `slot`, bounded to `rem` lanes) is raw (`5/6/7`) below `hi` or `'uninit` (`4`) below `lo`.
[[nodiscard]] bool xav_rs_word_bad_p(int64_t w, int64_t slot, int64_t rem, int64_t lo, int64_t hi) {
  if ((w == int64_t{0}) || (rem <= int64_t{0}) || (slot >= hi)) {
    return false;
  } else {
    const auto c = (w & int64_t{7});
    if ((c >= int64_t{5}) || ((c == int64_t{4}) && (slot < lo))) {
      return true;
    } else {
      return xav_rs_word_bad_p(
        al_shr(w, int64_t{3}),
        al_fx_add(slot, int64_t{1}),
        al_fx_sub(rem, int64_t{1}),
        lo,
        hi
      );
    }
  }
}

/// Clear every `'fx` (code 1) 3-bit lane in 57-bit word `w` to `0` (`nil`), bounded by `sh < 57`.
[[nodiscard]] int64_t xav_rs_word_drop_fx(int64_t w, int64_t cur, int64_t sh) {
  if ((cur == int64_t{0}) || (sh >= int64_t{57})) {
    return w;
  } else if ((cur & int64_t{7}) == int64_t{1}) {
    return xav_rs_word_drop_fx(
      (w & (al_shl(int64_t{7}, sh) ^ int64_t{-1})),
      al_shr(cur, int64_t{3}),
      al_fx_add(sh, int64_t{3})
    );
  } else {
    return xav_rs_word_drop_fx(w, al_shr(cur, int64_t{3}), al_fx_add(sh, int64_t{3}));
  }
}

/// Test whether GPR `r` is marked non-fixnum-tagged in the 16-bit `nfx` mask.
[[nodiscard]] bool xav_nfx_p(int64_t nfx, int64_t r) {
  return (!((nfx & xav_bit(r)) == int64_t{0}));
}

/// Set GPR `r`'s non-fixnum bit in the 16-bit `nfx` mask.
[[nodiscard]] int64_t xav_nfx_set(int64_t nfx, int64_t r) {
  return (nfx | xav_bit(r));
}

/// Clear GPR `r`'s non-fixnum bit in the 16-bit `nfx` mask.
[[nodiscard]] int64_t xav_nfx_clr(int64_t nfx, int64_t r) {
  return (nfx & ((xav_bit(r) ^ int64_t{65535}) & int64_t{65535}));
}

/// Set or clear GPR `r`'s non-fixnum bit in `nfx` according to `flag`.
[[nodiscard]] int64_t xav_nfx_put(int64_t nfx, int64_t r, auto flag) {
  if (al_truthy(flag)) {
    return xav_nfx_set(nfx, r);
  } else {
    return xav_nfx_clr(nfx, r);
  }
}

/// Format an x86-64 GPR index (0..15) as its canonical register name for diagnostics.
[[nodiscard]] std::string xav_reg_name(int64_t r) {
  const auto xar_case_k = r;
  switch (al_int(xar_case_k)) {
    case int64_t{0}:
    {
      return "rax";
    }
    case int64_t{1}:
    {
      return "rcx";
    }
    case int64_t{2}:
    {
      return "rdx";
    }
    case int64_t{3}:
    {
      return "rbx";
    }
    case int64_t{4}:
    {
      return "rsp";
    }
    case int64_t{5}:
    {
      return "rbp";
    }
    case int64_t{6}:
    {
      return "rsi";
    }
    case int64_t{7}:
    {
      return "rdi";
    }
    case int64_t{8}:
    {
      return "r8";
    }
    case int64_t{9}:
    {
      return "r9";
    }
    case int64_t{10}:
    {
      return "r10";
    }
    case int64_t{11}:
    {
      return "r11";
    }
    case int64_t{12}:
    {
      return "r12";
    }
    case int64_t{13}:
    {
      return "r13";
    }
    case int64_t{14}:
    {
      return "r14";
    }
    case int64_t{15}:
    {
      return "r15";
    }
    default: {
      return al_cat("r?", al_str(r));
    }
  }
}

/// Normalize numeric or string IR labels into a unified map key.
[[nodiscard]] AlVal xav_lbl_key(auto lbl) {
  if (al_is_int(lbl)) {
    return al_cat(".L#", al_str(lbl));
  } else {
    return lbl;
  }
}

/// Validate that a conditional jump/cmov mnemonic suffix is one of the 14 supported x86-64 codes.
[[nodiscard]] bool xav_valid_cc_p(auto cc) {
  if (!al_is_str(cc)) {
    return false;
  } else {
    return (al_equal(cc, "e") ||
      al_equal(cc, "ne") ||
      al_equal(cc, "l") ||
      al_equal(cc, "le") ||
      al_equal(cc, "g") ||
      al_equal(cc, "ge") ||
      al_equal(cc, "b") ||
      al_equal(cc, "be") ||
      al_equal(cc, "a") ||
      al_equal(cc, "ae") ||
      al_equal(cc, "o") ||
      al_equal(cc, "no") ||
      al_equal(cc, "s") ||
      al_equal(cc, "ns"));
  }
}

/// Non-returning trap/error/unwind labels in Alien runtime (audited against src/xa_rt_*.aln;
/// NEVER wildcard rt_sb_ or rt_sandbox_ because rt_sandbox_tick & rt_sb_chk_cap return normally!).
/// Dispatches on byte 3 after confirming the "rt_" prefix for O(1) rejection of non-trap symbols.
[[nodiscard]] bool xav_trap_label_p(auto lbl) {
  if (!(al_is_str(lbl) && (al_len(lbl) >= int64_t{6}) && al_string_eq_at(lbl, int64_t{0}, "rt_"))) {
    return false;
  } else {
    const auto xar_case_k = al_at_c<3>(lbl);
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{98}:
        {
          return (al_equal(lbl, "rt_b_error") ||
            al_equal(lbl, "rt_b_error_sb") ||
            al_equal(lbl, "rt_bytes_notstr") ||
            al_equal(lbl, "rt_bad_ret"));
        }
        case int64_t{99}:
        {
          return (al_equal(lbl, "rt_cap_err") || al_equal(lbl, "rt_contract_err"));
        }
        case int64_t{100}:
        {
          return al_equal(lbl, "rt_div_zero");
        }
        case int64_t{101}:
        {
          return al_string_eq_at(lbl, int64_t{0}, "rt_err_");
        }
        case int64_t{102}:
        {
          return (al_equal(lbl, "rt_fatal") || al_equal(lbl, "rt_fx_ovf"));
        }
        case int64_t{103}:
        {
          return al_equal(lbl, "rt_gc_oom");
        }
        case int64_t{105}:
        {
          return al_equal(lbl, "rt_io_err");
        }
        case int64_t{111}:
        {
          return (al_equal(lbl, "rt_oom") || al_equal(lbl, "rt_oob_err"));
        }
        case int64_t{112}:
        {
          return al_equal(lbl, "rt_prim_oob");
        }
        case int64_t{115}:
        {
          return (al_string_eq_at(lbl, int64_t{0}, "rt_sb_unwind") ||
            al_equal(lbl, "rt_sandbox_fuel_err") ||
            al_equal(lbl, "rt_sandbox_mem_err") ||
            al_equal(lbl, "rt_sandbox_stack_err") ||
            al_equal(lbl, "rt_sb_stack_err") ||
            al_equal(lbl, "rt_sb_cap_err") ||
            al_equal(lbl, "rt_sb_bad_lim") ||
            al_equal(lbl, "rt_sb_bad_arity") ||
            al_equal(lbl, "rt_sb_fn_notstr") ||
            al_equal(lbl, "rt_sb_nested_err") ||
            al_equal(lbl, "rt_sb_nested_sb_err") ||
            al_equal(lbl, "rt_sb_nested_try_err") ||
            al_equal(lbl, "rt_sb_do_longjmp"));
        }
        case int64_t{116}:
        {
          return al_equal(lbl, "rt_type_err");
        }
        case int64_t{117}:
        {
          return al_equal(lbl, "rt_unwind_return");
        }
        default: break;
      }
    }
    return false;
  }
}

/// O(1) byte-dispatched check for variadic `(rdi=argc, rsi=argv)` runtime helpers matching `xa-be-x64-rt-variadic-p`.
[[nodiscard]] bool xav_rt_variadic_name_p(std::string lbl) {
  if (!((al_len(lbl) >= int64_t{8}) && al_string_eq_at(lbl, int64_t{0}, "rt_b_"))) {
    return false;
  } else {
    const auto xar_case_k = al_at_c<5>(lbl);
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{97}:
        {
          return (al_equal(lbl, "rt_b_append") || al_equal(lbl, "rt_b_apply") || al_equal(lbl, "rt_b_add"));
        }
        case int64_t{101}:
        {
          return al_equal(lbl, "rt_b_error");
        }
        case int64_t{102}:
        {
          return (al_equal(lbl, "rt_b_funcall") || al_equal(lbl, "rt_b_fx_sub_v"));
        }
        case int64_t{108}:
        {
          return al_equal(lbl, "rt_b_list");
        }
        case int64_t{109}:
        {
          return (al_equal(lbl, "rt_b_mul") || al_equal(lbl, "rt_b_map_new"));
        }
        case int64_t{112}:
        {
          return (al_equal(lbl, "rt_b_print") || al_equal(lbl, "rt_b_print_err"));
        }
        case int64_t{115}:
        {
          return (al_equal(lbl, "rt_b_string_append") || al_equal(lbl, "rt_b_sub"));
        }
        case int64_t{118}:
        {
          return al_equal(lbl, "rt_b_vec");
        }
        case int64_t{120}:
        {
          return (al_equal(lbl, "rt_b_xa_jit_sandbox") ||
            al_equal(lbl, "rt_b_xa_jit_sandbox_stats") ||
            al_equal(lbl, "rt_b_xa_jit_sandbox_isolated"));
        }
        default: break;
      }
    }
    return false;
  }
}

/// Populate a HAMT membership set from a list of keys via checked higher-order fold.
template <typename K = AlVal>
[[nodiscard]] std::unordered_map<K, bool> xav_build_set_loop(std::vector<K> xs, std::unordered_map<K, bool> m) {
  return xav_list_fold(
    [=](std::unordered_map<K, bool> acc, K x) -> std::unordered_map<K, bool> {
      return al_put(acc, x, true);
    },
    m,
    xs
  );
}

/// Map a list of keys to a shared value via checked higher-order fold.
template <typename K = AlVal, typename V = AlVal>
[[nodiscard]] std::unordered_map<K, V> xav_build_mask_map_loop(std::vector<K> xs, V mask, std::unordered_map<K, V> m) {
  return xav_list_fold(
    [=](std::unordered_map<K, V> acc, K x) -> std::unordered_map<K, V> {
      return al_put(acc, x, mask);
    },
    m,
    xs
  );
}

/// Identifies runtime calls whose result in `rax` is raw/unboxed or undefined/clobbered (never a valid GC-traced
/// Alien `val`): integer/u64/bool unboxers and probes, float/vector-scratch helpers returning in `xmm0` or frame
/// scratch, void helpers, and raw/void-returning `rt_ffi_*` helpers.
[[nodiscard]] AlVal xav_rt_i64_unbox_p(auto tgt) {
  return al_or(
    al_equal(tgt, "rt_val_to_i64"),
    [&]() -> AlVal {
      return al_or(
        al_equal(tgt, "rt_val_to_raw_i64"),
        [&]() -> AlVal {
          return al_or(
            al_equal(tgt, "rt_w1d_val_to_low_u64"),
            [&]() -> AlVal {
              return al_or(
                al_equal(tgt, "rt_w1d_in_nursery"),
                [&]() -> AlVal {
                  return al_or(
                    al_equal(tgt, "rt_w1d_strbuf_writable"),
                    [&]() -> AlVal {
                      return al_or(
                        al_equal(tgt, "rt_w1d_vec_writable"),
                        [&]() -> AlVal {
                          return al_or(
                            al_equal(tgt, "rt_w1d_hash_seed"),
                            [&]() -> AlVal {
                              return al_or(
                                al_equal(tgt, "rt_b_i64_bit_raw"),
                                [&]() -> AlVal {
                                  return al_or(
                                    al_equal(tgt, "rt_cmp"),
                                    [&]() -> AlVal {
                                      return al_or(
                                        al_equal(tgt, "rt_cmp_i"),
                                        [&]() -> AlVal {
                                          return al_or(
                                            al_equal(tgt, "rt_equal_bool"),
                                            [&]() -> AlVal {
                                              return al_or(
                                                al_equal(tgt, "rt_f32_to_f16"),
                                                [&]() -> AlVal {
                                                  return al_or(
                                                    al_equal(tgt, "rt_f64_unbox"),
                                                    [&]() -> AlVal {
                                                      return al_or(
                                                        al_equal(tgt, "rt_f64_from_i64_u"),
                                                        [&]() -> AlVal {
                                                          return al_or(
                                                            al_equal(tgt, "rt_f64_both"),
                                                            [&]() -> AlVal {
                                                              return al_or(
                                                                al_equal(tgt, "rt_f16_to_f32"),
                                                                [&]() -> AlVal {
                                                                  return al_or(
                                                                    al_equal(tgt, "rt_b_f64_vec_sum_u"),
                                                                    [&]() -> AlVal {
                                                                      return al_or(
                                                                        al_equal(tgt, "rt_b_f64_vec_dot_u"),
                                                                        [&]() -> AlVal {
                                                                          return al_or(
                                                                            al_equal(tgt, "rt_ext_bytes_f32_dot_at_u"),
                                                                            [&]() -> AlVal {
                                                                              return al_or(
                                                                                al_equal(tgt, "rt_ext_bytes_f32_l2_at_u"),
                                                                                [&]() -> AlVal {
                                                                                  return al_or(
                                                                                    al_equal(tgt, "rt_fma_soft_f64"),
                                                                                    [&]() -> AlVal {
                                                                                      return al_or(
                                                                                        al_equal(tgt, "rt_fma_soft_f32"),
                                                                                        [&]() -> AlVal {
                                                                                          return al_or(
                                                                                            al_equal(tgt, "rt_fmsub_soft_f64"),
                                                                                            [&]() -> AlVal {
                                                                                              return al_or(
                                                                                                al_equal(tgt, "rt_fmsub_soft_f32"),
                                                                                                [&]() -> AlVal {
                                                                                                  return al_or(
                                                                                                    al_equal(tgt, "rt_soft_f64_floor"),
                                                                                                    [&]() -> AlVal {
                                                                                                      return al_or(
                                                                                                        al_equal(tgt, "rt_soft_f64_ceil"),
                                                                                                        [&]() -> AlVal {
                                                                                                          return al_or(
                                                                                                            al_equal(tgt, "rt_soft_f64_trunc"),
                                                                                                            [&]() -> AlVal {
                                                                                                              return al_or(
                                                                                                                al_equal(tgt, "rt_soft_f64_round"),
                                                                                                                [&]() -> AlVal {
                                                                                                                  return al_or(
                                                                                                                    al_equal(tgt, "rt_rem_slot"),
                                                                                                                    [&]() -> AlVal {
                                                                                                                      return al_or(
                                                                                                                        al_equal(tgt, "rt_arena_enter"),
                                                                                                                        [&]() -> AlVal {
                                                                                                                          return al_or(
                                                                                                                            al_equal(tgt, "rt_arena_unwind_to"),
                                                                                                                            [&]() -> AlVal {
                                                                                                                              return al_or(
                                                                                                                                al_equal(tgt, "rt_arena_unwind_to_depth"),
                                                                                                                                [&]() -> AlVal {
                                                                                                                                  return al_or(
                                                                                                                                    al_equal(tgt, "rt_arena_exit_mv"),
                                                                                                                                    [&]() -> AlVal {
                                                                                                                                      return al_or(
                                                                                                                                        al_equal(tgt, "rt_sandbox_tick"),
                                                                                                                                        [&]() -> AlVal {
                                                                                                                                          return al_or(
                                                                                                                                            al_equal(tgt, "rt_ffi_f64_dot_ptr_u"),
                                                                                                                                            [&]() -> AlVal {
                                                                                                                                              return al_or(
                                                                                                                                                al_equal(tgt, "rt_ffi_cleanup_pop_one"),
                                                                                                                                                [&]() -> AlVal {
                                                                                                                                                  return al_or(
                                                                                                                                                    al_equal(tgt, "rt_ffi_cleanup_unwind"),
                                                                                                                                                    [&]() -> AlVal {
                                                                                                                                                      return al_or(
                                                                                                                                                        al_equal(tgt, "rt_ffi_set_last_err"),
                                                                                                                                                        [&]() -> AlVal {
                                                                                                                                                          return al_or(
                                                                                                                                                            al_equal(tgt, "rt_ffi_clear_last_err"),
                                                                                                                                                            [&]() -> AlVal {
                                                                                                                                                              return al_or(
                                                                                                                                                                al_equal(tgt, "rt_ffi_set_last_err_val"),
                                                                                                                                                                [&]() -> AlVal {
                                                                                                                                                                  return al_or(
                                                                                                                                                                    (al_is_str(tgt) && al_string_eq_at(tgt, int64_t{0}, "rt_ffi_val_to_")),
                                                                                                                                                                    [&]() -> AlVal {
                                                                                                                                                                      return (xav_amir_vec_scratch_size(tgt) > int64_t{0});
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

/// Strictly non-allocating rt_* helpers (verified via CFG fixed-point over src/xa_rt_*.aln)
[[nodiscard]] XaiStrSet xav_rt_strict_noalloc_set() {
  return xav_build_set_loop(
    al_list(
      "rt_b_car",
      "rt_b_cdr",
      "rt_b_cadr",
      "rt_b_cddr",
      "rt_b_caar",
      "rt_b_cdar",
      "rt_b_null",
      "rt_b_not",
      "rt_b_pairp",
      "rt_b_symbolp",
      "rt_b_stringp",
      "rt_b_numberp",
      "rt_b_vecp",
      "rt_b_mapp",
      "rt_b_slicep",
      "rt_b_pidp",
      "rt_b_f64p",
      "rt_b_i64_vecp",
      "rt_b_f64_vecp",
      "rt_b_f32_vecp",
      "rt_b_i32_vecp",
      "rt_b_u8_vecp",
      "rt_b_functionp",
      "rt_b_futurep",
      "rt_b_string_length",
      "rt_b_vec_len",
      "rt_b_map_len",
      "rt_b_slice_len",
      "rt_b_i64_vec_len",
      "rt_b_f64_vec_len",
      "rt_b_f32_vec_len",
      "rt_b_i32_vec_len",
      "rt_b_u8_vec_len",
      "rt_b_len",
      "rt_b_length",
      "rt_b_char_code",
      "rt_b_char_code_at",
      "rt_b_string_ref",
      "rt_b_eq",
      "rt_b_equal",
      "rt_equal_bool",
      "rt_cmp",
      "rt_cmp_i",
      "rt_b_fx_add",
      "rt_b_fx_sub",
      "rt_b_fx_sub_v",
      "rt_b_fx_mul",
      "rt_b_fx_div",
      "rt_b_fx_mod",
      "rt_b_fx_lt",
      "rt_b_fx_gt",
      "rt_b_fx_le",
      "rt_b_fx_ge",
      "rt_b_fx_eq",
      "rt_b_lt",
      "rt_b_le",
      "rt_b_gt",
      "rt_b_ge",
      "rt_b_num_eq",
      "rt_b_fxand",
      "rt_b_fxor",
      "rt_b_fxxor",
      "rt_b_fxshl",
      "rt_b_fxshr",
      "rt_b_bytes_skip_ws",
      "rt_b_bytes_scan_atom",
      "rt_b_bytes_find_byte",
      "rt_b_bytes_u32_at",
      "rt_b_bytes_u16_at",
      "rt_b_bytes_u56_at",
      "rt_b_bytes_u16be_at",
      "rt_b_bytes_u32be_at",
      "rt_b_fxmulhi",
      "rt_w1d_val_to_low_u64",
      "rt_b_u64_add_carry",
      "rt_b_u64_sub_borrow",
      "rt_b_u64_eq",
      "rt_b_u64_lt",
      "rt_b_u64_le",
      "rt_b_u64_gt",
      "rt_b_u64_ge",
      "rt_b_i64_bit_raw",
      "rt_b_i64_popcnt",
      "rt_b_i64_ctz",
      "rt_b_i64_clz",
      "rt_b_bytes_byte",
      "rt_b_bytes_find_non_ascii",
      "rt_b_bytes_find_byte_in",
      "rt_b_crc32_ieee_str",
      "rt_b_crc32_ieee_u8_vec",
      "rt_b_adler32_update",
      "rt_b_adler32_combine",
      "rt_ext_bytes_len",
      "rt_ext_bytes_u8_at",
      "rt_ext_bytes_u16_at",
      "rt_ext_bytes_u32_at",
      "rt_ext_bytes_eq",
      "rt_ext_bytes_eq_str_at",
      "rt_ext_bytes_cmp_str_range",
      "rt_ext_bytes_crc32c",
      "rt_ext_bytes_f32_dot_at_u",
      "rt_ext_bytes_f32_l2_at_u",
      "rt_mut_bytes_len",
      "rt_mut_bytes_u8_at",
      "rt_mut_bytes_u16_at",
      "rt_mut_bytes_u32_at",
      "rt_mut_bytes_set_u8",
      "rt_mut_bytes_set_u16",
      "rt_mut_bytes_set_u32",
      "rt_mut_bytes_set_i64",
      "rt_mut_bytes_fill",
      "rt_mut_bytes_copy_from",
      "rt_mut_bytes_swizzle4",
      "rt_mut_bytes_color_conv",
      "rt_mut_bytes_png_unfilter",
      "rt_mut_bytes_yuv420_to_rgba",
      "rt_b_bytes_find_json_special",
      "rt_b_bytes_skip_json_ws",
      "rt_b_bytes_find_html_special",
      "rt_fma_soft_f64",
      "rt_fma_soft_f32",
      "rt_fmsub_soft_f64",
      "rt_fmsub_soft_f32",
      "rt_w1d_strbuf_writable",
      "rt_w1d_in_nursery",
      "rt_w1d_vec_writable",
      "rt_w1d_hash_seed",
      "rt_x64_wr_slow",
      "rt_b_i32_vec_ref",
      "rt_b_u8_vec_ref",
      "rt_b_u8_vec_u16_at",
      "rt_b_u8_vec_u32_at",
      "rt_b_u8_vec_u56_at",
      "rt_b_u8_vec_find",
      "rt_b_u8_vec_sum",
      "rt_b_nth",
      "rt_b_assoc",
      "rt_b_member",
      "rt_b_f64_vec_sum_u",
      "rt_b_f64_vec_dot_u",
      "rt_b_map_get",
      "rt_b_map_has",
      "rt_b_map_get_raw",
      "rt_b_map_has_raw",
      "rt_b_map_get_sym_raw",
      "rt_b_map_has_sym_raw",
      "rt_b_map_get_id_sub",
      "rt_b_map_get_str_sub",
      "rt_map_get_str_range",
      "rt_b_string_eq_at",
      "rt_b_string_find",
      "rt_b_slice_ref",
      "rt_b_slice_eq",
      "rt_str_range_eq",
      "rt_b_f64_eq",
      "rt_b_f64_lt",
      "rt_b_f64_gt",
      "rt_f64_unbox",
      "rt_f64_from_i64_u",
      "rt_f64_both",
      "rt_big_cmp_abs",
      "rt_crc32c_hw",
      "rt_el_core",
      "rt_ryu_ent_mv",
      "rt_slice_chk",
      "rt_sha256_blocks_shani",
      "rt_sha1_blocks_shani",
      "rt_ffi_find_json_special",
      "rt_ffi_skip_json_ws",
      "rt_ffi_span_eq",
      "rt_ffi_memeq",
      "rt_ffi_copy_at",
      "rt_ffi_memcpy",
      "rt_ffi_read_u8",
      "rt_ffi_write_u8",
      "rt_ffi_read_i64_fx",
      "rt_ffi_read_i32",
      "rt_ffi_read_u32",
      "rt_ffi_write_i32",
      "rt_ffi_write_i64",
      "rt_ffi_write_f64",
      "rt_ffi_write_f32",
      "rt_ffi_read_u32_be",
      "rt_ffi_write_u32_be",
      "rt_ffi_write_u64_be",
      "rt_ffi_f64_dot_ptr_u",
      "rt_ffi_scan_copy_json_str",
      "rt_ffi_parse_i64_to",
      "rt_ffi_parse_f64_to",
      "rt_ffi_read_leb128_to",
      "rt_ffi_read_zigzag_to",
      "rt_ffi_read_zigzag_array",
      "rt_ffi_write_i64_dec",
      "rt_ffi_write_leb128",
      "rt_ffi_write_zigzag",
      "rt_ffi_write_zigzag_from",
      "rt_ffi_write_zigzag_array",
      "rt_val_to_i64",
      "rt_val_to_raw_i64",
      "rt_rem_slot",
      "rt_cell_set",
      "rt_sandbox_tick",
      "rt_sb_chk_cap",
      "rt_tail_guard_chk",
      "rt_arena_unwind_to",
      "rt_arena_unwind_to_depth",
      "rt_fma_soft_f64",
      "rt_fma_soft_f32",
      "rt_fmsub_soft_f64",
      "rt_fmsub_soft_f32",
      "rt_fma_soft_v2f64",
      "rt_fma_soft_v4f32",
      "rt_f16_to_f32",
      "rt_f32_to_f16",
      "rt_f16_widen_v",
      "rt_f16_narrow_v",
      "rt_soft_f64_floor",
      "rt_soft_f64_ceil",
      "rt_soft_f64_trunc",
      "rt_soft_f64_round"
    ),
    AlMap{}
  );
}

/// Decode an uncounted no-heap-regs `[rbp - 8]` tag `0x5A5A5A00 | (q12 << 4) | q13` into its 8-bit `(q12<<4)|q13`
/// payload (with `q12`/`q13` in `{0, 2..6}`, at least one non-zero and distinct), or `0` for any other immediate.
[[nodiscard]] int64_t xav_amir_nhr_hdr_meta(int64_t imm) {
  if (!(al_shr(imm, int64_t{8}) == int64_t{5921370})) {
    return int64_t{0};
  } else {
    const auto q12 = (al_shr(imm, int64_t{4}) & int64_t{15});
    const auto q13 = (imm & int64_t{15});
    const auto ok12 = ((q12 == int64_t{0}) || ((q12 >= int64_t{2}) && (q12 <= int64_t{6})));
    const auto ok13 = ((q13 == int64_t{0}) || ((q13 >= int64_t{2}) && (q13 <= int64_t{6})));
    if (al_truthy(ok12) &&
      al_truthy(ok13) &&
      ((q12 > int64_t{0}) || (q13 > int64_t{0})) &&
      ((q12 == int64_t{0}) || (q13 == int64_t{0}) || (!(q12 == q13)))) {
      return (imm & int64_t{255});
    } else {
      return int64_t{0};
    }
  }
}

/// Leaf rt_* helpers proven to ONLY write rax(0) (preserve all other GPRs and all XMM0..15)
[[nodiscard]] XaiStrSet xav_rt_rax_only_set() {
  return xav_build_set_loop(
    al_list(
      "rt_b_car",
      "rt_b_cdr",
      "rt_b_vec_len",
      "rt_b_map_len",
      "rt_b_slice_len",
      "rt_b_string_length",
      "rt_b_i64_vec_len",
      "rt_b_f64_vec_len",
      "rt_b_char_code",
      "rt_sandbox_tick",
      "rt_sb_chk_cap"
    ),
    AlMap{}
  );
}

/// rt_* helpers proven to clobber only (rax, rcx, rdx, rsi) and preserve r8..r11 + XMM0..15
/// (rt_cmp / rt_cmp_i: the O1 branch codegen keeps chained-compare operands in r8..r11 across the call; the integer,
/// BigInt and dynamic boxed-f64 slow paths touch only rax/rcx/rdx and the f64 wrappers save and restore the rest.)
[[nodiscard]] XaiStrSet xav_rt_cca_preserve_set() {
  return xav_build_set_loop(
    al_list("rt_b_char_code_at", "rt_b_string_ref", "rt_cmp", "rt_cmp_i"),
    AlMap{}
  );
}

/// Audited allowlist of rt_* helpers proven XMM-preserving (xmm_clob == 0 across all returning
/// paths in src/xa_rt_*.aln). Any rt_* helper NOT listed here or in xav-rt-xmm-partial-map
/// fails closed and clobbers ALL xmm0..15 (65535)!
[[nodiscard]] XaiStrSet xav_rt_xmm_preserve_set() {
  return xav_build_set_loop(
    al_list(
      "rt_alloc",
      "rt_gc",
      "rt_alloc_cell",
      "rt_alloc_clo",
      "rt_cons_slow",
      "rt_f64_box_slow",
      "rt_f64_xmm0_to_int",
      "rt_rem_slot",
      "rt_cell_set",
      "rt_val_to_i64",
      "rt_val_to_raw_i64",
      "rt_i64_to_val",
      "rt_intern_buf",
      "rt_cstr_to_num",
      "rt_slice_chk",
      "rt_sandbox_tick",
      "rt_sb_chk_cap",
      "rt_add2",
      "rt_sub2",
      "rt_mul2",
      "rt_div2",
      "rt_mod2",
      "rt_neg",
      "rt_cmp",
      "rt_cmp_i",
      "rt_b_add",
      "rt_b_sub",
      "rt_b_mul",
      "rt_b_fx_add",
      "rt_b_fx_sub",
      "rt_b_fx_sub_v",
      "rt_b_fx_mul",
      "rt_b_fx_div",
      "rt_b_fx_mod",
      "rt_b_fx_lt",
      "rt_b_fx_gt",
      "rt_b_fx_le",
      "rt_b_fx_ge",
      "rt_b_fx_eq",
      "rt_b_fxand",
      "rt_b_fxor",
      "rt_b_fxxor",
      "rt_b_fxshl",
      "rt_b_fxshr",
      "rt_b_eq",
      "rt_b_lt",
      "rt_b_gt",
      "rt_b_le",
      "rt_b_ge",
      "rt_b_num_eq",
      "rt_b_cons",
      "rt_b_car",
      "rt_b_cdr",
      "rt_b_cadr",
      "rt_b_cddr",
      "rt_b_caar",
      "rt_b_cdar",
      "rt_b_list",
      "rt_b_append",
      "rt_b_reverse",
      "rt_fbip_reverse",
      "rt_b_nth",
      "rt_b_null",
      "rt_b_not",
      "rt_b_pairp",
      "rt_b_symbolp",
      "rt_b_stringp",
      "rt_b_numberp",
      "rt_b_vecp",
      "rt_b_mapp",
      "rt_b_slicep",
      "rt_b_pidp",
      "rt_b_f64p",
      "rt_b_i64_vecp",
      "rt_b_f64_vecp",
      "rt_b_f32_vecp",
      "rt_b_i32_vecp",
      "rt_b_u8_vecp",
      "rt_b_functionp",
      "rt_b_futurep",
      "rt_b_len",
      "rt_b_length",
      "rt_b_elt",
      "rt_b_string_length",
      "rt_b_vec_len",
      "rt_b_map_len",
      "rt_b_slice_len",
      "rt_b_i64_vec_len",
      "rt_b_f64_vec_len",
      "rt_b_f32_vec_len",
      "rt_b_i32_vec_len",
      "rt_b_u8_vec_len",
      "rt_b_vec",
      "rt_b_vec_ref",
      "rt_b_vec_set",
      "rt_fbip_vec_set",
      "rt_b_i64_vec_make",
      "rt_b_i64_vec_from_list",
      "rt_b_i64_vec_ref",
      "rt_b_i64_vec_set",
      "rt_fbip_i64_vec_set",
      "rt_b_i64_vec_sum",
      "rt_b_i32_vec_make",
      "rt_b_i32_vec_from_list",
      "rt_b_i32_vec_ref",
      "rt_b_i32_vec_set",
      "rt_fbip_i32_vec_set",
      "rt_b_i32_vec_sum",
      "rt_b_u8_vec_make",
      "rt_b_u8_vec_from_list",
      "rt_b_u8_vec_ref",
      "rt_b_u8_vec_u16_at",
      "rt_b_u8_vec_u32_at",
      "rt_b_u8_vec_u56_at",
      "rt_b_u8_vec_set",
      "rt_fbip_u8_vec_set",
      "rt_b_u8_vec_sum",
      "rt_b_f64_vec_ref",
      "rt_b_char_code",
      "rt_b_char_code_at",
      "rt_b_string_ref",
      "rt_b_string_append",
      "rt_str_append2",
      "rt_b_string_downcase",
      "rt_b_string_join",
      "rt_b_string_eq_at",
      "rt_b_string_find",
      "rt_str_range_eq",
      "rt_b_substring",
      "rt_b_sub",
      "rt_b_slice",
      "rt_b_slice_eq",
      "rt_b_slice_ref",
      "rt_b_slice_to_string",
      "rt_b_slice_to_symbol",
      "rt_str_range_to_str",
      "rt_str_range_to_sym",
      "rt_b_string_to_number",
      "rt_b_number_to_string",
      "rt_b_string_to_symbol",
      "rt_b_symbol_to_string",
      "rt_b_sym",
      "rt_b_bytes_byte",
      "rt_b_bytes_concat",
      "rt_b_bytes_scan_atom",
      "rt_b_bytes_u32",
      "rt_b_bytes_u32_at",
      "rt_b_bytes_u64",
      "rt_b_bytes_u64_at",
      "rt_b_bytes_u16_at",
      "rt_b_bytes_u56_at",
      "rt_b_bytes_u16be_at",
      "rt_b_bytes_u32be_at",
      "rt_b_fxmulhi",
      "rt_w1d_val_to_low_u64",
      "rt_w1d_u64_to_val",
      "rt_w1d_i64_to_val",
      "rt_b_u64",
      "rt_b_u64_to_i64",
      "rt_b_u64_not",
      "rt_b_u64_bswap",
      "rt_b_u64_add",
      "rt_b_u64_sub",
      "rt_b_u64_mul",
      "rt_b_u64_mulhi",
      "rt_b_u64_div",
      "rt_b_u64_rem",
      "rt_b_u64_add_carry",
      "rt_b_u64_sub_borrow",
      "rt_b_u64_and",
      "rt_b_u64_or",
      "rt_b_u64_xor",
      "rt_b_u64_shl",
      "rt_b_u64_shr",
      "rt_b_u64_sar",
      "rt_b_u64_rotl",
      "rt_b_u64_rotr",
      "rt_b_u64_eq",
      "rt_b_u64_lt",
      "rt_b_u64_le",
      "rt_b_u64_gt",
      "rt_b_u64_ge",
      "rt_b_i64_bit_raw",
      "rt_b_i64_popcnt",
      "rt_b_i64_ctz",
      "rt_b_i64_clz",
      "rt_w1d_strbuf_writable",
      "rt_b_bytes_i64_at",
      "rt_b_bytes_patch_u32",
      "rt_b_bytes_write_file",
      "rt_b_make_map",
      "rt_b_map_get_sym_raw",
      "rt_b_map_get_id_sub",
      "rt_b_map_has_sym_raw",
      "rt_map_get_str_range",
      "rt_b_read_file",
      "rt_b_read_line",
      "rt_b_write_file",
      "rt_b_write_stdout",
      "rt_b_print_str",
      "rt_b_print_err_str",
      "rt_b_append_file",
      "rt_b_write_elf_raw",
      "rt_b_mmap_file",
      "rt_b_sys_argv",
      "rt_b_cli_args",
      "rt_b_sys_mkdir",
      "rt_b_sys_readdir",
      "rt_b_sys_rename",
      "rt_b_sys_stat",
      "rt_b_sys_lstat",
      "rt_b_sys_readlink",
      "rt_b_sys_getcwd",
      "rt_b_sys_time_ns",
      "rt_b_sys_wall_seconds",
      "rt_b_sys_unlink",
      "rt_b_self",
      "rt_b_send",
      "rt_b_make_pid",
      "rt_b_monitor",
      "rt_b_node_listen",
      "rt_b_unix_accept",
      "rt_b_unix_close",
      "rt_b_unix_connect",
      "rt_b_unix_listen",
      "rt_b_unix_read_line",
      "rt_b_unix_read_line_bounded",
      "rt_b_unix_write",
      "rt_b_unix_write_bounded",
      "rt_b_proc_spawn",
      "rt_b_proc_write",
      "rt_b_proc_read_line",
      "rt_b_proc_wait"
    ),
    AlMap{}
  );
}

/// Audited partial XMM clobber masks for rt_* helpers that touch a bounded subset of XMM/YMMs
/// (verified via fixed-point CFG audit of src/xa_rt_*.aln; axpy clobbers xmm0..8 = 511!)
[[nodiscard]] XaiStrIntMap xav_rt_xmm_partial_map() {
  const auto m0 = AlMap{};
  const auto m1 = xav_build_mask_map_loop(
    al_list(
      "rt_equal_bool",
      "rt_b_equal",
      "rt_b_assoc",
      "rt_b_member",
      "rt_b_bytes_find_byte",
      "rt_b_u8_vec_find",
      "rt_b_map_get",
      "rt_b_map_get_raw",
      "rt_b_map_get_str_sub",
      "rt_b_map_has",
      "rt_b_map_has_raw",
      "rt_b_map_put",
      "rt_b_map_del",
      "rt_b_map_merge",
      "rt_b_map_from_pairs",
      "rt_fbip_map_put",
      "rt_b_recv",
      "rt_b_recv_timeout"
    ),
    int64_t{3},
    m0
  );
  const auto m2 = xav_build_mask_map_loop(
    al_list(
      "rt_b_f64",
      "rt_b_f64_i64",
      "rt_b_f64_add",
      "rt_b_f64_sub",
      "rt_b_f64_mul",
      "rt_b_f64_div",
      "rt_b_f64_sqrt",
      "rt_b_f64_floor",
      "rt_b_f64_ceil",
      "rt_b_f64_trunc",
      "rt_b_f64_eq",
      "rt_b_f64_lt",
      "rt_b_f64_gt",
      "rt_b_f64_to_int",
      "rt_b_f64_to_str",
      "rt_b_int",
      "rt_b_f64_vec_add",
      "rt_b_f64_vec_mul",
      "rt_b_f64_vec_set",
      "rt_fbip_f64_vec_set",
      "rt_b_f64_vec_scale",
      "rt_b_f64_vec_from_list",
      "rt_b_print",
      "rt_b_print_err",
      "rt_b_at",
      "rt_b_put",
      "rt_b_str",
      "rt_b_format_sexp"
    ),
    int64_t{15},
    m1
  );
  const auto m3 = al_put(al_put(m2, "rt_b_f64_vec_sum", int64_t{31}), "rt_b_f64_vec_sum_u", int64_t{31});
  const auto m4 = al_put(al_put(m3, "rt_b_f64_vec_dot", int64_t{63}), "rt_b_f64_vec_dot_u", int64_t{63});
  const auto m5 = al_put(m4, "rt_b_bytes_skip_ws", int64_t{255});
  const auto m6 = al_put(m5, "rt_b_f64_vec_axpy", int64_t{511});
  const auto m7 = al_put(m6, "rt_fbip_f64_vec_axpy", int64_t{511});
  return xav_build_mask_map_loop(
    al_list("rt_b_sha256", "rt_b_hmac_sha256", "rt_b_node_connect"),
    int64_t{2047},
    m7
  );
}

/// Tables record passed around: (list strict-noalloc-set rax-only-set cca-set xmm-preserve-set xmm-partial-map)
[[nodiscard]] std::vector<AlVal> xav_make_rt_tables() {
  return std::vector<AlVal>{
    xav_rt_strict_noalloc_set(),
    xav_rt_rax_only_set(),
    xav_rt_cca_preserve_set(),
    xav_rt_xmm_preserve_set(),
    xav_rt_xmm_partial_map(),
  };
}

/// Fallback k-step walk for legacy list-shaped runtime tables.
// local
[[nodiscard]] AlVal xav_rt_tbl_list(auto rt_tbls, int64_t k, auto dflt) {
  if (!al_is_pair(rt_tbls)) {
    return dflt;
  } else if (k <= int64_t{0}) {
    return al_head(rt_tbls);
  } else {
    return xav_rt_tbl_list(al_tail(rt_tbls), al_fx_sub(k, int64_t{1}), dflt);
  }
}

/// Slot `k` of the runtime tables record (O(1) on vec `tbls`, k-step walk on legacy list `rt-tbls`), or `dflt`.
[[nodiscard]] AlVal xav_rt_tbl(auto rt_tbls, int64_t k, auto dflt) {
  if (al_is_vec(rt_tbls)) {
    if ((k >= int64_t{0}) && (k < al_len(rt_tbls))) {
      return al_at(rt_tbls, k);
    } else {
      return dflt;
    }
  } else {
    return xav_rt_tbl_list(rt_tbls, k, dflt);
  }
}

/// Return true if `fn-name` is in `mir-nhr` (O(1) cached slot 18 on per-fn vec `rt-tbls`, else map lookup).
[[nodiscard]] bool xav_rt_in_nhr_p(auto rt_tbls, std::string fn_name) {
  if (al_is_vec(rt_tbls) && (al_len(rt_tbls) >= int64_t{22})) {
    return al_truthy(al_at_c<18>(rt_tbls));
  } else {
    const auto mnhr = xav_rt_tbl(rt_tbls, int64_t{5}, nullptr);
    return ((!al_is_null(mnhr)) && al_has(mnhr, fn_name));
  }
}

/// Return true if `fn-name` is a bound AIR-L `raw-mv` function (O(1) cached slot 19 on per-fn vec `rt-tbls`).
[[nodiscard]] bool xav_rt_in_raw_mv_p(auto rt_tbls, std::string fn_name) {
  if (al_is_vec(rt_tbls) && (al_len(rt_tbls) >= int64_t{22})) {
    return al_truthy(al_at_c<19>(rt_tbls));
  } else {
    const auto rm = xav_rt_tbl(rt_tbls, int64_t{16}, nullptr);
    return ((!al_is_null(rm)) && al_has(rm, fn_name));
  }
}

/// Return true if `fn-name` is in `mir-ipra` (O(1) cached slot 21 on per-fn vec `rt-tbls`).
[[nodiscard]] bool xav_rt_in_ipra_p(auto rt_tbls, std::string fn_name) {
  if (al_is_vec(rt_tbls) && (al_len(rt_tbls) >= int64_t{22})) {
    return al_truthy(al_at_c<21>(rt_tbls));
  } else {
    const auto mp = xav_rt_tbl(rt_tbls, int64_t{13}, nullptr);
    return ((!al_is_null(mp)) && al_has(mp, fn_name));
  }
}

/// Convert a register index 0..15 into its single-bit 16-bit mask.
[[nodiscard]] int64_t xav_bit(int64_t r) {
  return al_shl(int64_t{1}, r);
}

/// Normalize a callee label: strip "$u" suffix so xfn_12$u resolves to xfn_12
[[nodiscard]] AlVal xav_norm_callee_fn(auto lbl) {
  if (al_is_str(lbl) && xav_str_ends_with_p(al_narrow<std::string>(lbl), "$u")) {
    return al_sub(lbl, int64_t{0}, al_fx_sub(al_len(lbl), int64_t{2}));
  } else {
    return lbl;
  }
}

/// True for an indirect call, a direct user-function call, or a closure dispatcher that runs the callee and
/// forwards its multi-value return registers (rt_b_funcall tail-jumps into rt_call_clo; rt_b_apply into its apply loop).
[[nodiscard]] bool xav_mv_user_call_p(auto lbl) {
  return (al_is_null(lbl) ||
    al_equal(lbl, "rt_call_clo") ||
    al_equal(lbl, "rt_b_apply") ||
    al_equal(lbl, "rt_b_funcall") ||
    (!(xav_str_starts_with_p(al_narrow<std::string>(lbl), "rt_"))));
}

/// Returns (values gpr-set-clob gpr-clear-clob xmm-set-clob xmm-clear-clob) for a call target
[[nodiscard]] std::tuple<int64_t, int64_t, int64_t, int64_t> xav_call_clobber_masks(auto lbl, auto rt_tbls, XaiStrIntMap fn_mv_min) {
  const auto rax_only = al_if(al_is_vec(rt_tbls), [&]() { return al_at_c<1>(rt_tbls); }, [&]() { return al_nth(int64_t{1}, rt_tbls); });
  const auto cca_set = al_if(al_is_vec(rt_tbls), [&]() { return al_at_c<2>(rt_tbls); }, [&]() { return al_nth(int64_t{2}, rt_tbls); });
  const auto xmm_pres = al_if(al_is_vec(rt_tbls), [&]() { return al_at_c<3>(rt_tbls); }, [&]() { return al_nth(int64_t{3}, rt_tbls); });
  const auto xmm_part = al_if(al_is_vec(rt_tbls), [&]() { return al_at_c<4>(rt_tbls); }, [&]() { return al_nth(int64_t{4}, rt_tbls); });
  if (xav_mv_user_call_p(lbl)) {
    const auto is_f64abi = (al_is_str(lbl) && xav_str_ends_with_p(al_narrow<std::string>(lbl), "$f64"));
    const auto mvn0 = al_if(((!al_is_null(lbl)) && (!(xav_str_starts_with_p(al_narrow<std::string>(lbl), "rt_")))), [&]() { return al_map_get_or(fn_mv_min, xav_norm_callee_fn(lbl), int64_t{1}); }, [&]() { return int64_t{1}; });
    const auto mvn = al_if((mvn0 > int64_t{4}), [&]() { return int64_t{1}; }, [&]() { return mvn0; });
    const auto gclr = [&]() -> AlVal {
      if (mvn >= int64_t{4}) {
        return int64_t{263};
      } else if (mvn == int64_t{3}) {
        return int64_t{7};
      } else if (mvn == int64_t{2}) {
        return int64_t{5};
      } else {
        return int64_t{1};
      }
    }();
    const auto gset = (int64_t{4038} & (gclr ^ int64_t{65535}));
    if (al_truthy(is_f64abi)) {
      return std::make_tuple(int64_t{4039}, int64_t{0}, int64_t{65534}, int64_t{1});
    } else {
      return std::make_tuple(gset, gclr, int64_t{65535}, int64_t{0});
    }
  } else if (al_equal(lbl, "rt_apply_tp")) {
    return std::make_tuple(int64_t{3014}, int64_t{1025}, int64_t{65535}, int64_t{0});
  } else if (al_equal(lbl, "rt_x64_wr_slow")) {
    return std::make_tuple(int64_t{2048}, int64_t{1024}, int64_t{0}, int64_t{0});
  } else if (al_has(rax_only, lbl)) {
    return std::make_tuple(int64_t{0}, int64_t{1}, int64_t{0}, int64_t{0});
  } else if (al_has(cca_set, lbl)) {
    return std::make_tuple(int64_t{70}, int64_t{1}, int64_t{0}, int64_t{0});
  } else if (al_has(xmm_pres, lbl)) {
    return std::make_tuple(int64_t{4038}, int64_t{1}, int64_t{0}, int64_t{0});
  } else if (al_has(xmm_part, lbl)) {
    return std::make_tuple(int64_t{4038}, int64_t{1}, al_narrow<int64_t>(al_get(xmm_part, lbl)), int64_t{0});
  } else if (xav_amir_vec_scratch_size(lbl) > int64_t{0}) {
    return std::make_tuple(int64_t{4038}, int64_t{65537}, int64_t{65535}, int64_t{0});
  } else {
    return std::make_tuple(int64_t{4038}, int64_t{1}, int64_t{65535}, int64_t{0});
  }
}

/// Check that an operand is a valid x86-64 GPR/XMM/YMM register index in 0..15 (an exact fixnum, never an f64).
[[nodiscard]] bool xav_reg_ok_p(auto x) {
  return (al_truthy(fixnump(x)) && (x >= int64_t{0}) && (x <= int64_t{15}));
}

/// Check that a displacement or immediate is an exact integer (never an f64) fitting in a signed 32-bit integer.
[[nodiscard]] bool xav_i32_ok_p(auto x) {
  return (al_truthy(fixnump(x)) && (x >= int64_t{-2147483648}) && (x <= int64_t{2147483647}));
}

/// Check that a 64-bit immediate is an exact integer (never an f64) within signed/unsigned 64-bit bounds.
[[nodiscard]] bool xav_i64_ok_p(auto x) {
  return (al_is_int(x) &&
    (!al_is_f64(x)) &&
    (x >= int64_t{-9223372036854775807LL-1}) &&
    (x <= al_big_int("18446744073709551615")));
}

/// Check exact arity and register/immediate classes for the W13-D numeric MIR forms.
[[nodiscard]] std::optional<std::string> xav_check_fpx_inst(auto ins, std::string fn_name, int64_t idx, int64_t op, int64_t alen) {
  const auto s = xav_i2(ins);
  const auto u = xav_i3(ins);
  const auto ok = al_and(
    xav_reg_ok_p(xav_i1(ins)),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto xar_case_k = op;
        switch (al_int(xar_case_k)) {
          case int64_t{215}:
          case int64_t{216}:
          {
            return ((alen == int64_t{4}) && xav_reg_ok_p(s) && xav_reg_ok_p(u));
          }
          case int64_t{220}:
          {
            return al_and(
              (alen == int64_t{3}),
              [&]() -> AlVal {
                return al_and(fixnump(s), [&]() -> AlVal { return ((s >= int64_t{0}) && (s <= int64_t{255})); });
              }
            );
          }
          case int64_t{221}:
          case int64_t{223}:
          {
            return al_and(
              (alen == int64_t{4}),
              [&]() -> AlVal {
                return al_and(
                  xav_reg_ok_p(s),
                  [&]() -> AlVal {
                    return al_and(fixnump(u), [&]() -> AlVal { return ((u >= int64_t{0}) && (u <= int64_t{255})); });
                  }
                );
              }
            );
          }
          case int64_t{226}:
          {
            return al_and(
              (alen == int64_t{4}),
              [&]() -> AlVal {
                return al_and(
                  xav_reg_ok_p(s),
                  [&]() -> AlVal {
                    return al_and(fixnump(u), [&]() -> AlVal { return (u == int64_t{0}); });
                  }
                );
              }
            );
          }
          default: {
            return ((alen == int64_t{3}) && xav_reg_ok_p(s));
          }
        }
      }();
    }
  );
  if (al_truthy(ok)) {
    return std::nullopt;
  } else {
    return al_cat(fn_name, "@", al_str(idx), ": invalid numeric SIMD operand in op ", al_str(op));
  }
}

/// Check that a branch, call, or RIP-relative label operand is a non-empty string or numeric ID.
[[nodiscard]] bool xav_lbl_operand_ok_p(auto x) {
  return ((al_is_str(x) && (al_len(x) > int64_t{0})) || al_is_int(x));
}

/// Analysis 1: validate opcode range 0..139, arity, register/immediate bounds, SIB rsp-index ban, and label targets.
template <typename V = AlVal>
[[nodiscard]] AlVal xav_check_inst_bounds(auto ins, std::string fn_name, int64_t idx, std::unordered_map<std::string, V> local_lbls, XaiStrSet fn_entries) {
  if (!al_is_pair(ins)) {
    return al_cat(fn_name, "@", al_str(idx), ": instruction is not a list");
  } else {
    const auto op = al_head(ins);
    const auto alen = xav_list_len(ins);
    if ((!al_is_int(op)) || (op < int64_t{0}) || ((op > int64_t{139}) && (!(op == int64_t{142})))) {
      return al_cat(fn_name, "@", al_str(idx), ": opcode out of range 0..139 (or 142): ", al_str(op));
    } else {
      const auto xar_case_k = op;
      if (al_is_int(xar_case_k)) {
        switch (al_int(xar_case_k)) {
          case int64_t{0}:
          {
            if (!((alen == int64_t{2}) && xav_lbl_operand_ok_p(al_nth(int64_t{1}, ins)))) {
              return al_cat(fn_name, "@", al_str(idx), ": malformed label inst");
            } else {
              const auto lbl = al_nth(int64_t{1}, ins);
              if (al_is_str(lbl) && xav_str_starts_with_p(lbl, "rt_")) {
                return al_cat(fn_name, "@", al_str(idx), ": forbidden rt_* label definition in user/std IR: ", lbl);
              } else if (al_is_str(lbl) &&
                (xav_str_ends_with_p(lbl, "$u") ||
                  xav_str_ends_with_p(lbl, "_body") ||
                  xav_str_ends_with_p(lbl, "_ret") ||
                  xav_is_tg_sublabel_p(lbl)) &&
                (!(al_equal(lbl, fn_name) ||
                  al_equal(lbl, al_cat(fn_name, "$u")) ||
                  al_equal(lbl, al_cat(fn_name, "_body")) ||
                  al_equal(lbl, al_cat(fn_name, "_ret")) ||
                  xav_str_starts_with_p(lbl, al_cat(fn_name, "_tg"))))) {
                return al_cat(fn_name, "@", al_str(idx), ": foreign sublabel inside ", fn_name, ": ", lbl);
              } else {
                return nullptr;
              }
            }
          }
          case int64_t{1}:
          case int64_t{22}:
          case int64_t{23}:
          case int64_t{24}:
          case int64_t{25}:
          case int64_t{26}:
          case int64_t{27}:
          case int64_t{28}:
          case int64_t{263}:
          case int64_t{29}:
          case int64_t{30}:
          case int64_t{37}:
          case int64_t{56}:
          case int64_t{69}:
          case int64_t{78}:
          case int64_t{79}:
          case int64_t{80}:
          case int64_t{82}:
          case int64_t{83}:
          case int64_t{84}:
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
          case int64_t{99}:
          case int64_t{100}:
          case int64_t{101}:
          case int64_t{102}:
          case int64_t{116}:
          case int64_t{117}:
          case int64_t{118}:
          case int64_t{119}:
          case int64_t{132}:
          case int64_t{133}:
          case int64_t{139}:
          {
            if ((alen == int64_t{3}) && xav_reg_ok_p(xav_i1(ins)) && xav_reg_ok_p(xav_i2(ins))) {
              return nullptr;
            } else {
              return al_cat(fn_name, "@", al_str(idx), ": invalid reg-reg operand in op ", al_str(op));
            }
          }
          case int64_t{2}:
          case int64_t{14}:
          case int64_t{38}:
          case int64_t{81}:
          case int64_t{95}:
          case int64_t{97}:
          case int64_t{106}:
          case int64_t{111}:
          case int64_t{114}:
          case int64_t{121}:
          case int64_t{126}:
          case int64_t{127}:
          case int64_t{134}:
          case int64_t{135}:
          case int64_t{261}:
          {
            if ((alen == int64_t{4}) &&
              xav_reg_ok_p(xav_i1(ins)) &&
              xav_reg_ok_p(xav_i2(ins)) &&
              xav_i32_ok_p(xav_i3(ins))) {
              return nullptr;
            } else {
              return al_cat(fn_name, "@", al_str(idx), ": invalid reg-mem operand/disp in op ", al_str(op));
            }
          }
          case int64_t{3}:
          case int64_t{39}:
          case int64_t{72}:
          case int64_t{73}:
          case int64_t{74}:
          case int64_t{96}:
          case int64_t{98}:
          case int64_t{107}:
          case int64_t{115}:
          case int64_t{122}:
          case int64_t{128}:
          case int64_t{136}:
          {
            if ((alen == int64_t{4}) &&
              xav_reg_ok_p(xav_i1(ins)) &&
              xav_i32_ok_p(xav_i2(ins)) &&
              xav_reg_ok_p(xav_i3(ins))) {
              return nullptr;
            } else {
              return al_cat(fn_name, "@", al_str(idx), ": invalid mem-reg operand/disp in op ", al_str(op));
            }
          }
          case int64_t{4}:
          {
            if ((alen == int64_t{3}) && xav_reg_ok_p(xav_i1(ins)) && xav_i64_ok_p(xav_i2(ins))) {
              return nullptr;
            } else {
              return al_cat(fn_name, "@", al_str(idx), ": invalid mov-ri operand/imm64");
            }
          }
          case int64_t{5}:
          case int64_t{6}:
          {
            if (!((alen == int64_t{3}) && xav_valid_cc_p(xav_i1(ins)) && xav_lbl_operand_ok_p(xav_i2(ins)))) {
              return al_cat(fn_name, "@", al_str(idx), ": invalid jcc condition/label in op ", al_str(op));
            } else {
              const auto tgt = xav_i2(ins);
              const auto k = xav_lbl_key(tgt);
              if (al_has(local_lbls, k) || xav_trap_label_p(tgt)) {
                return nullptr;
              } else {
                return al_cat(fn_name, "@", al_str(idx), ": jcc target neither local nor known trap: ", al_str(tgt));
              }
            }
          }
          case int64_t{7}:
          case int64_t{8}:
          {
            if (!((alen == int64_t{2}) && xav_lbl_operand_ok_p(xav_i1(ins)))) {
              return al_cat(fn_name, "@", al_str(idx), ": invalid jmp label in op ", al_str(op));
            } else {
              const auto tgt = xav_i1(ins);
              const auto k = xav_lbl_key(tgt);
              if (al_has(local_lbls, k) ||
                al_has(fn_entries, k) ||
                (al_is_str(tgt) && al_string_eq_at(tgt, int64_t{0}, "rt_"))) {
                return nullptr;
              } else {
                return al_cat(fn_name, "@", al_str(idx), ": jmp target neither local nor valid fn entry/rt_*: ", al_str(tgt));
              }
            }
          }
          case int64_t{9}:
          {
            if (!((alen == int64_t{2}) && xav_lbl_operand_ok_p(xav_i1(ins)))) {
              return al_cat(fn_name, "@", al_str(idx), ": invalid call label");
            } else {
              const auto tgt = xav_i1(ins);
              const auto k = xav_lbl_key(tgt);
              if (al_has(fn_entries, k) || (al_is_str(tgt) && al_string_eq_at(tgt, int64_t{0}, "rt_"))) {
                return nullptr;
              } else {
                return al_cat(fn_name, "@", al_str(idx), ": call target not a valid fn entry or rt_* helper: ", al_str(tgt));
              }
            }
          }
          default: break;
        }
      }
      return xav_check_inst_operands(ins, fn_name, idx, op, alen);
    }
  }
}

/// Analysis 1 operand checks for immediate ALU, rip-relative, push/pop, shift/rotate and SIB opcodes.
// local
[[nodiscard]] AlVal xav_check_inst_operands(auto ins, std::string fn_name, int64_t idx, auto op, int64_t alen) {
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{10}:
      case int64_t{11}:
      case int64_t{12}:
      case int64_t{13}:
      case int64_t{31}:
      case int64_t{32}:
      case int64_t{33}:
      case int64_t{70}:
      {
        if ((alen == int64_t{3}) && xav_reg_ok_p(xav_i1(ins)) && xav_i32_ok_p(xav_i2(ins))) {
          return nullptr;
        } else {
          return al_cat(fn_name, "@", al_str(idx), ": invalid alu/gs imm32 operand in op ", al_str(op));
        }
      }
      case int64_t{15}:
      case int64_t{16}:
      {
        if ((alen == int64_t{3}) && xav_reg_ok_p(xav_i1(ins)) && xav_lbl_operand_ok_p(xav_i2(ins))) {
          return nullptr;
        } else {
          return al_cat(fn_name, "@", al_str(idx), ": invalid rip-load operand in op ", al_str(op));
        }
      }
      case int64_t{17}:
      {
        if ((alen == int64_t{3}) && xav_lbl_operand_ok_p(xav_i1(ins)) && xav_reg_ok_p(xav_i2(ins))) {
          return nullptr;
        } else {
          return al_cat(fn_name, "@", al_str(idx), ": invalid mov-ripr operand");
        }
      }
      case int64_t{18}:
      case int64_t{19}:
      case int64_t{57}:
      case int64_t{58}:
      case int64_t{59}:
      case int64_t{60}:
      case int64_t{61}:
      case int64_t{62}:
      case int64_t{63}:
      case int64_t{64}:
      case int64_t{65}:
      case int64_t{66}:
      case int64_t{67}:
      case int64_t{138}:
      case int64_t{207}:
      case int64_t{235}:
      case int64_t{236}:
      case int64_t{238}:
      {
        if ((alen == int64_t{2}) && xav_reg_ok_p(xav_i1(ins))) {
          return nullptr;
        } else {
          return al_cat(fn_name, "@", al_str(idx), ": invalid unary reg operand in op ", al_str(op));
        }
      }
      case int64_t{20}:
      {
        if ((alen == int64_t{2}) && xav_i32_ok_p(xav_i1(ins))) {
          return nullptr;
        } else {
          return al_cat(fn_name, "@", al_str(idx), ": invalid push-i imm32");
        }
      }
      case int64_t{21}:
      case int64_t{50}:
      case int64_t{51}:
      case int64_t{52}:
      case int64_t{53}:
      case int64_t{54}:
      case int64_t{55}:
      case int64_t{68}:
      case int64_t{75}:
      case int64_t{103}:
      case int64_t{104}:
      case int64_t{105}:
      case int64_t{227}:
      case int64_t{228}:
      case int64_t{229}:
      case int64_t{230}:
      case int64_t{231}:
      case int64_t{232}:
      case int64_t{233}:
      case int64_t{234}:
      case int64_t{237}:
      case int64_t{243}:
      case int64_t{244}:
      {
        if (alen == int64_t{1}) {
          return nullptr;
        } else {
          return al_cat(fn_name, "@", al_str(idx), ": unexpected operands on 0-arg op ", al_str(op));
        }
      }
      case int64_t{34}:
      case int64_t{35}:
      case int64_t{36}:
      {
        if ((alen == int64_t{3}) &&
          xav_reg_ok_p(xav_i1(ins)) &&
          al_is_int(xav_i2(ins)) &&
          (xav_i2(ins) >= int64_t{0}) &&
          (xav_i2(ins) <= int64_t{63})) {
          return nullptr;
        } else {
          return al_cat(fn_name, "@", al_str(idx), ": shift immediate out of 0..63 in op ", al_str(op));
        }
      }
      case int64_t{137}:
      {
        if ((alen == int64_t{3}) &&
          xav_reg_ok_p(xav_i1(ins)) &&
          al_is_int(xav_i2(ins)) &&
          (xav_i2(ins) >= int64_t{0}) &&
          (xav_i2(ins) <= int64_t{31})) {
          return nullptr;
        } else {
          return al_cat(fn_name, "@", al_str(idx), ": rotate immediate out of 0..31 in op 137");
        }
      }
      case int64_t{40}:
      case int64_t{42}:
      case int64_t{44}:
      case int64_t{120}:
      {
        if (!((alen == int64_t{4}) &&
          xav_reg_ok_p(al_nth(int64_t{1}, ins)) &&
          xav_reg_ok_p(al_nth(int64_t{2}, ins)) &&
          xav_reg_ok_p(al_nth(int64_t{3}, ins)))) {
          return al_cat(fn_name, "@", al_str(idx), ": invalid SIB load regs in op ", al_str(op));
        } else if (al_nth(int64_t{3}, ins) == int64_t{4}) {
          return al_cat(fn_name, "@", al_str(idx), ": forbidden rsp (reg 4) as SIB index in op ", al_str(op));
        } else {
          return nullptr;
        }
      }
      case int64_t{41}:
      case int64_t{43}:
      case int64_t{45}:
      {
        if (!((alen == int64_t{4}) &&
          xav_reg_ok_p(al_nth(int64_t{1}, ins)) &&
          xav_reg_ok_p(al_nth(int64_t{2}, ins)) &&
          xav_reg_ok_p(al_nth(int64_t{3}, ins)))) {
          return al_cat(fn_name, "@", al_str(idx), ": invalid SIB store regs in op ", al_str(op));
        } else if (al_nth(int64_t{2}, ins) == int64_t{4}) {
          return al_cat(fn_name, "@", al_str(idx), ": forbidden rsp (reg 4) as SIB index in op ", al_str(op));
        } else {
          return nullptr;
        }
      }
      default: break;
    }
  }
  return xav_check_inst_operands_b(ins, fn_name, idx, op, alen);
}

/// Analysis 1 operand checks for mov-mi64, data pseudo-ops, gs:/cmov/imul-rri and VEX opcodes; others are unhandled.
// local
[[nodiscard]] AlVal xav_check_inst_operands_b(auto ins, std::string fn_name, int64_t idx, auto op, int64_t alen) {
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{142}:
      {
        if ((alen == int64_t{4}) &&
          xav_reg_ok_p(al_nth(int64_t{1}, ins)) &&
          xav_i32_ok_p(al_nth(int64_t{2}, ins)) &&
          xav_i32_ok_p(al_nth(int64_t{3}, ins))) {
          return nullptr;
        } else {
          return al_cat(fn_name, "@", al_str(idx), ": invalid mov-mi64 operand");
        }
      }
      case int64_t{46}:
      {
        if ((alen == int64_t{2}) && al_is_int(al_nth(int64_t{1}, ins))) {
          return nullptr;
        } else {
          return al_cat(fn_name, "@", al_str(idx), ": invalid quad-data");
        }
      }
      case int64_t{47}:
      {
        if ((alen == int64_t{2}) && xav_lbl_operand_ok_p(al_nth(int64_t{1}, ins))) {
          return nullptr;
        } else {
          return al_cat(fn_name, "@", al_str(idx), ": invalid quad-label");
        }
      }
      case int64_t{48}:
      {
        if ((alen == int64_t{2}) &&
          (al_is_str(al_nth(int64_t{1}, ins)) ||
            (al_is_int(al_nth(int64_t{1}, ins)) && (al_nth(int64_t{1}, ins) >= int64_t{0})))) {
          return nullptr;
        } else {
          return al_cat(fn_name, "@", al_str(idx), ": invalid ascii pseudo");
        }
      }
      case int64_t{49}:
      {
        if ((alen == int64_t{2}) &&
          al_is_int(al_nth(int64_t{1}, ins)) &&
          (al_nth(int64_t{1}, ins) >= int64_t{0})) {
          return nullptr;
        } else {
          return al_cat(fn_name, "@", al_str(idx), ": invalid zero-bytes pseudo");
        }
      }
      case int64_t{71}:
      {
        if ((alen == int64_t{3}) &&
          xav_i32_ok_p(al_nth(int64_t{1}, ins)) &&
          xav_reg_ok_p(al_nth(int64_t{2}, ins))) {
          return nullptr;
        } else {
          return al_cat(fn_name, "@", al_str(idx), ": invalid mov-gsr operand");
        }
      }
      case int64_t{76}:
      {
        if ((alen == int64_t{4}) &&
          xav_valid_cc_p(al_nth(int64_t{1}, ins)) &&
          xav_reg_ok_p(al_nth(int64_t{2}, ins)) &&
          xav_reg_ok_p(al_nth(int64_t{3}, ins))) {
          return nullptr;
        } else {
          return al_cat(fn_name, "@", al_str(idx), ": invalid cmovcc operand");
        }
      }
      case int64_t{77}:
      {
        if ((alen == int64_t{4}) &&
          xav_reg_ok_p(al_nth(int64_t{1}, ins)) &&
          xav_reg_ok_p(al_nth(int64_t{2}, ins)) &&
          xav_i32_ok_p(al_nth(int64_t{3}, ins))) {
          return nullptr;
        } else {
          return al_cat(fn_name, "@", al_str(idx), ": invalid imul-rri operand");
        }
      }
      case int64_t{108}:
      case int64_t{109}:
      case int64_t{110}:
      case int64_t{113}:
      case int64_t{123}:
      case int64_t{124}:
      case int64_t{125}:
      case int64_t{129}:
      case int64_t{130}:
      case int64_t{131}:
      {
        if (((alen == int64_t{4}) ||
            ((alen == int64_t{5}) &&
              ((op == int64_t{110}) || (op == int64_t{125})) &&
              al_equal(al_nth(int64_t{4}, ins), int64_t{0}))) &&
          xav_reg_ok_p(al_nth(int64_t{1}, ins)) &&
          xav_reg_ok_p(al_nth(int64_t{2}, ins)) &&
          xav_reg_ok_p(al_nth(int64_t{3}, ins))) {
          return nullptr;
        } else {
          return al_cat(fn_name, "@", al_str(idx), ": invalid VEX yyy operand in op ", al_str(op));
        }
      }
      case int64_t{112}:
      {
        if ((alen == int64_t{4}) &&
          xav_reg_ok_p(al_nth(int64_t{1}, ins)) &&
          xav_reg_ok_p(al_nth(int64_t{2}, ins)) &&
          al_is_int(al_nth(int64_t{3}, ins)) &&
          (al_nth(int64_t{3}, ins) >= int64_t{0}) &&
          (al_nth(int64_t{3}, ins) <= int64_t{255})) {
          return nullptr;
        } else {
          return al_cat(fn_name, "@", al_str(idx), ": invalid vextractf128 operand/imm8");
        }
      }
      default: break;
    }
  }
  return al_cat(fn_name, "@", al_str(idx), ": unhandled opcode ", al_str(op));
}

/// Recognize param-type-guard sublabel "<fn>_tg<digits>"
[[nodiscard]] bool xav_is_tg_sublabel_p(std::string lbl) {
  const auto pos = al_string_find(lbl, "_tg", int64_t{0});
  if (pos < int64_t{0}) {
    return false;
  } else {
    const auto after = al_fx_add(pos, int64_t{3});
    const auto n = al_len(lbl);
    return ((after < n) && xav_all_digits_p(lbl, after, n));
  }
}

/// Index function instructions into map (idx -> ins), lbl-to-idx map, local-lbls list, block-starts set
/// Return true if an instruction terminates a basic block (branch, jump, ret, jmp-r, or trap call).
[[nodiscard]] bool xav_is_term_inst_p(std::vector<AlVal> ins) {
  const auto op = al_head(ins);
  return ((op == int64_t{5}) ||
    (op == int64_t{6}) ||
    (op == int64_t{7}) ||
    (op == int64_t{8}) ||
    (op == int64_t{21}) ||
    (op == int64_t{60}) ||
    ((op == int64_t{9}) && al_is_pair(al_tail(ins)) && xav_trap_label_p(xav_i1(ins))));
}

/// True when MIR instruction `ins` (opcode `op`) can consume unsigned upper bounds: a jump-table dispatch or table
/// address (`lea-rip` of an `xjtbl_*` label, whose loads are bounded), a staged-array call, or a multi-value count store.
// local
[[nodiscard]] bool xav_inst_needs_ubnd_p(std::vector<AlVal> ins, int64_t op) {
  if (op == int64_t{60}) {
    return true;
  } else if (op == int64_t{15}) {
    const auto l = xav_i2(ins);
    return (al_is_str(l) && xav_str_contains_p(l, "xjtbl_"));
  } else if (op == int64_t{71}) {
    return al_equal(xav_i1(ins), int64_t{216});
  } else if (((op == int64_t{5}) || (op == int64_t{6})) &&
    al_is_pair(al_tail(ins)) &&
    al_is_pair(al_tail(al_tail(ins)))) {
    const auto tgt = xav_i2(ins);
    return (al_is_str(tgt) &&
      (al_equal(tgt, "rt_call_clo") ||
        al_equal(tgt, "rt_f16_widen_v") ||
        xav_rt_variadic_name_p(tgt)));
  } else if (((op == int64_t{7}) || (op == int64_t{8}) || (op == int64_t{9})) &&
    al_is_pair(al_tail(ins))) {
    const auto tgt = xav_i1(ins);
    return (al_is_str(tgt) &&
      (al_equal(tgt, "rt_call_clo") ||
        al_equal(tgt, "rt_f16_widen_v") ||
        xav_rt_variadic_name_p(tgt)));
  } else {
    return false;
  }
}

/// True when MIR instruction `ins` (opcode `op`) can read `cd.ptr60` or distinguish `'nfx` from `'nfx-nil`
/// (`cmp-ri`, whose `r != 7` edge clears a nil-only `nfx` (xav-nonnil-guard-edge), `and-rr`, non-tag `and-ri`, lock RMW,
/// GPR->XMM, XMM/YMM loads, `mov-ripr`, writable-TC `mov-gsr`, or `'tcb` base load `gs:[0]`).
// local
[[nodiscard]] bool xav_inst_needs_ptr60_p(std::vector<AlVal> ins, int64_t op) {
  const auto xar_case_k = op;
  switch (al_int(xar_case_k)) {
    case int64_t{10}:
    case int64_t{17}:
    case int64_t{26}:
    case int64_t{72}:
    case int64_t{73}:
    case int64_t{74}:
    case int64_t{79}:
    case int64_t{81}:
    case int64_t{92}:
    case int64_t{95}:
    case int64_t{97}:
    case int64_t{106}:
    case int64_t{111}:
    case int64_t{114}:
    case int64_t{121}:
    case int64_t{126}:
    case int64_t{127}:
    case int64_t{134}:
    case int64_t{171}:
    case int64_t{259}:
    {
      return true;
    }
    case int64_t{31}:
    {
      return (al_is_pair(al_tail(ins)) &&
        (!(al_equal(xav_i1(ins), int64_t{4}))) &&
        al_is_pair(al_tail(al_tail(ins))) &&
        al_truthy([&]() -> AlVal {
          const auto imm = xav_i2(ins);
          return (!(al_is_int(imm) && (imm >= int64_t{0}) && (imm <= int64_t{7})));
        }()));
    }
    case int64_t{70}:
    {
      return (al_is_pair(al_tail(ins)) &&
        al_is_pair(al_tail(al_tail(ins))) &&
        al_equal(xav_i2(ins), int64_t{0}));
    }
    case int64_t{71}:
    {
      return (al_is_pair(al_tail(ins)) &&
        al_truthy([&]() -> AlVal {
          const auto off = xav_i1(ins);
          return (al_is_int(off) &&
            (((off < int64_t{232}) && (al_fx_add(off, int64_t{8}) > int64_t{216})) ||
              ((off < int64_t{336}) && (al_fx_add(off, int64_t{8}) > int64_t{328}))));
        }()));
    }
    default: {
      return false;
    }
  }
}

/// True when MIR instruction `ins` (opcode `op`) reads the closure CFI or fuel state of Section 9d (a static CFI sink):
/// an indirect call or jump, a sandbox fuel store, or a direct transfer to a closure-taking runtime routine
/// (xav-amir-cfi-rt-kind). A function with no such sink and no direct transfer into an r10-reading closure body is
/// verified with fail-closed constant CFI slots (xav-amir-verify-fn), so no CFI word is computed for it.
// local
[[nodiscard]] bool xav_inst_needs_cfi_p(std::vector<AlVal> ins, int64_t op) {
  const auto xar_case_k = op;
  switch (al_int(xar_case_k)) {
    case int64_t{59}:
    case int64_t{60}:
    {
      return true;
    }
    case int64_t{71}:
    {
      return (al_is_pair(al_tail(ins)) && al_equal(xav_i1(ins), int64_t{328}));
    }
    case int64_t{5}:
    case int64_t{6}:
    {
      return (al_is_pair(al_tail(ins)) &&
        al_is_pair(al_tail(al_tail(ins))) &&
        (xav_amir_cfi_rt_kind(xav_i2(ins)) > int64_t{0}));
    }
    case int64_t{7}:
    case int64_t{8}:
    case int64_t{9}:
    {
      return (al_is_pair(al_tail(ins)) && (xav_amir_cfi_rt_kind(xav_i1(ins)) > int64_t{0}));
    }
    default: {
      return false;
    }
  }
}

/// Single-pass CFG builder: builds flat block-range vector `(cons start end)`, block count, `l2b`, label list, packed
/// need bits (bit 0 = `need-ubnd`, bit 1 = `need-ptr60`, bit 2 = the static CFI sink flag `need-cfi`,
/// xav-inst-needs-cfi-p), the user function entries whose exact address a lea-rip takes (`erefs`) and the
/// `(idx . lbl)` static closure records it takes (`crefs`, xav-sclo-roots), without intermediate
/// `bstarts`/`l2i`/`i2b` sorting.
[[nodiscard]] std::vector<AlVal> xav_index_fn_loop(std::vector<AlVal> insts, int64_t idx, int64_t cur_start, int64_t nb, bool prev_term, std::vector<AlVal> bacc, XaiStrIntMap l2b, std::vector<AlVal> llist, int64_t nf_bits, std::vector<AlVal> erefs, std::vector<AlVal> crefs) {
  if (al_list_empty(insts)) {
    const auto has_tail = (cur_start < idx);
    const auto bacc2 = al_if(al_truthy(has_tail), [&]() { return al_cons(al_cons(cur_start, idx), bacc); }, [&]() { return bacc; });
    const auto nb2 = al_if(al_truthy(has_tail), [&]() { return al_fx_add(nb, int64_t{1}); }, [&]() { return nb; });
    return std::vector<AlVal>{
      idx,
      al_vec_from_list(al_reverse(bacc2)),
      nb2,
      l2b,
      al_reverse(llist),
      (!((nf_bits & int64_t{1}) == int64_t{0})),
      (!((nf_bits & int64_t{2}) == int64_t{0})),
      (!((nf_bits & int64_t{4}) == int64_t{0})),
      erefs,
      crefs,
    };
  } else {
    const auto ins = al_head(insts);
    const auto op = al_head(ins);
    const auto is_lbl = ((op == int64_t{0}) && al_is_pair(al_tail(ins)));
    const auto new_blk = al_and(
      (idx > cur_start),
      [&]() -> AlVal {
        return al_or(is_lbl, [&]() -> AlVal { return prev_term; });
      }
    );
    const auto bacc1 = al_if(al_truthy(new_blk), [&]() { return al_cons(al_cons(cur_start, idx), bacc); }, [&]() { return bacc; });
    const auto nb1 = al_if(al_truthy(new_blk), [&]() { return al_fx_add(nb, int64_t{1}); }, [&]() { return nb; });
    const auto cs1 = (al_truthy(new_blk) ? idx : cur_start);
    const auto l2b1 = al_if(al_truthy(is_lbl), [&]() { return al_put(l2b, xav_lbl_key(xav_i1(ins)), nb1); }, [&]() { return l2b; });
    const auto llist1 = al_if(al_truthy(is_lbl), [&]() { return al_cons(xav_i1(ins), llist); }, [&]() { return llist; });
    const auto term_p = xav_is_term_inst_p(ins);
    const auto nf1 = al_if((((nf_bits & int64_t{1}) == int64_t{0}) && xav_inst_needs_ubnd_p(ins, op)), [&]() { return (nf_bits | int64_t{1}); }, [&]() { return nf_bits; });
    const auto nf2 = al_if((((nf1 & int64_t{2}) == int64_t{0}) && xav_inst_needs_ptr60_p(ins, op)), [&]() { return (nf1 | int64_t{2}); }, [&]() { return nf1; });
    const auto nf3 = al_if((((nf2 & int64_t{4}) == int64_t{0}) && xav_inst_needs_cfi_p(ins, op)), [&]() { return (nf2 | int64_t{4}); }, [&]() { return nf2; });
    const auto lrip = ((op == int64_t{15}) &&
      al_is_pair(al_tail(ins)) &&
      al_is_pair(al_tail(al_tail(ins))) &&
      al_is_str(xav_i2(ins)));
    const auto er1 = [&]() -> AlVal {
      if (al_truthy(lrip) &&
        (al_string_find(xav_i2(ins), "xfn", int64_t{0}) >= int64_t{0}) &&
        (al_truthy(xav_amir_user_ns_p(xav_i2(ins), "xfn_")) ||
          al_truthy(xav_amir_user_ns_p(xav_i2(ins), "xfn:")))) {
        return al_cons(xav_i2(ins), erefs);
      } else {
        return erefs;
      }
    }();
    const auto cr1 = [&]() -> AlVal {
      if (al_truthy(lrip) &&
        (al_string_find(xav_i2(ins), "xclo", int64_t{0}) >= int64_t{0}) &&
        al_truthy(xav_sclo_lbl_p(xav_i2(ins)))) {
        return al_cons(al_cons(idx, xav_i2(ins)), crefs);
      } else {
        return crefs;
      }
    }();
    return xav_index_fn_loop(
      al_tail(insts),
      al_fx_add(idx, int64_t{1}),
      cs1,
      nb1,
      al_truthy(term_p),
      bacc1,
      l2b1,
      llist1,
      nf3,
      er1,
      cr1
    );
  }
}

/// Build O(1) instruction vector, flat block vector, block count, `l2b` map, label list, `need-ubnd`, `need-ptr60`, the
/// static CFI sink flag, the lea-rip user entry references and the lea-rip static closure records (xav-index-fn-loop)
/// in one pass: (n imap bvec nb l2b llist need-ubnd need-ptr60 need-cfi erefs crefs).
[[nodiscard]] std::vector<AlVal> xav_index_fn(std::vector<AlVal> insts) {
  const auto res = xav_index_fn_loop(
    insts,
    int64_t{0},
    int64_t{0},
    int64_t{0},
    false,
    {},
    {},
    {},
    int64_t{0},
    {},
    {}
  );
  return std::vector<AlVal>{
    al_nth(int64_t{0}, res),
    al_vec_from_list(insts),
    al_nth(int64_t{1}, res),
    al_nth(int64_t{2}, res),
    al_nth(int64_t{3}, res),
    al_nth(int64_t{4}, res),
    al_nth(int64_t{5}, res),
    al_nth(int64_t{6}, res),
    al_nth(int64_t{7}, res),
    al_nth(int64_t{8}, res),
    al_nth(int64_t{9}, res),
  };
}

/// Check if jmp-r at last-idx is a case jump-table dispatch:
/// Pattern: (15 base "...Lctbl_<tid>") followed by (44 dst base idx) followed by (60 dst)
/// Returns jump-table label string or nil
[[nodiscard]] AlVal xav_jtbl_label_at(XaiInstVec imap, int64_t start_idx, int64_t last_idx, int64_t dst_reg) {
  if (al_fx_sub(last_idx, start_idx) < int64_t{2}) {
    return nullptr;
  } else {
    const auto i1 = al_at(imap, al_fx_sub(last_idx, int64_t{1}));
    const auto i2 = al_at(imap, al_fx_sub(last_idx, int64_t{2}));
    if ((al_head(i1) == int64_t{44}) &&
      (xav_i1(i1) == dst_reg) &&
      (al_head(i2) == int64_t{15}) &&
      (xav_i1(i2) == xav_i2(i1)) &&
      al_is_str(xav_i2(i2)) &&
      xav_str_contains_p(xav_i2(i2), ".Lctbl_")) {
      return xav_i2(i2);
    } else {
      return nullptr;
    }
  }
}

/// Given tlbl = "<pfx>.Lctbl_<tid>", collect all local block IDs matching "<pfx>.Lcta_<tid>_" or "<pfx>.Lctd_<tid>"
[[nodiscard]] XaiIntList xav_collect_jtbl_succs_loop(std::vector<AlVal> llist, std::string arm_pfx, std::string def_lbl, XaiStrIntMap l2b, XaiIntList acc) {
  if (al_list_empty(llist)) {
    return acc;
  } else {
    const auto lbl = al_head(llist);
    if (al_is_str(lbl) && (xav_str_starts_with_p(lbl, arm_pfx) || al_equal(lbl, def_lbl))) {
      const auto b = al_get(l2b, xav_lbl_key(lbl));
      return xav_collect_jtbl_succs_loop(al_tail(llist), arm_pfx, def_lbl, l2b, al_cons(b, acc));
    } else {
      return xav_collect_jtbl_succs_loop(al_tail(llist), arm_pfx, def_lbl, l2b, acc);
    }
  }
}

/// Resolve a case jump-table label (.Lctbl_<tid>) to all matching local arm (.Lcta_) and default (.Lctd_) blocks.
[[nodiscard]] XaiIntList xav_jtbl_succs(std::string tlbl, std::vector<AlVal> llist, XaiStrIntMap l2b) {
  const auto pos = al_string_find(tlbl, ".Lctbl_", int64_t{0});
  const auto pfx = al_sub(tlbl, int64_t{0}, pos);
  const auto tid = al_sub(tlbl, al_fx_add(pos, int64_t{7}), al_len(tlbl));
  const auto arm_pfx = al_cat(pfx, ".Lcta_", tid, "_");
  const auto def_lbl = al_cat(pfx, ".Lctd_", tid);
  return xav_collect_jtbl_succs_loop(llist, arm_pfx, def_lbl, l2b, {});
}

/// Compute successors of block b: (values succs is-jtbl-p fall-err)
/// Rejects any reachable fallthrough off the end of a function (b == nb - 1)!
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_block_succs(int64_t b, int64_t nb, XaiBlkVec bmap, XaiInstVec imap, std::vector<AlVal> llist, XaiStrIntMap l2b, std::string fn_name) {
  const auto br = al_at(bmap, b);
  const auto s = al_head(br);
  const auto e = al_tail(br);
  const auto last_idx = al_fx_sub(e, int64_t{1});
  const auto ins = al_at(imap, last_idx);
  const auto op = al_head(ins);
  const auto has_fall = (al_fx_add(b, int64_t{1}) < nb);
  const auto fall = al_if(al_truthy(has_fall), [&]() { return al_list(al_fx_add(b, int64_t{1})); }, [&]() { return nullptr; });
  if ((op == int64_t{7}) || (op == int64_t{8})) {
    const auto k = xav_lbl_key(xav_i1(ins));
    if (al_has(l2b, k)) {
      return std::make_tuple(al_list(al_get(l2b, k)), nullptr, nullptr);
    } else {
      return std::make_tuple(nullptr, nullptr, nullptr);
    }
  } else if ((op == int64_t{5}) || (op == int64_t{6})) {
    if (!al_truthy(has_fall)) {
      return std::make_tuple(nullptr, nullptr, al_cat(fn_name, "@", al_str(last_idx), ": conditional branch falls off end of function without ret/jmp/trap"));
    } else {
      const auto k = xav_lbl_key(xav_i2(ins));
      if (al_has(l2b, k)) {
        return std::make_tuple(al_cons(al_get(l2b, k), fall), nullptr, nullptr);
      } else {
        return std::make_tuple(fall, nullptr, nullptr);
      }
    }
  } else if (op == int64_t{21}) {
    return std::make_tuple(nullptr, nullptr, nullptr);
  } else if (op == int64_t{60}) {
    const auto tlbl = xav_jtbl_label_at(imap, s, last_idx, xav_i1(ins));
    if (al_is_null(tlbl)) {
      return std::make_tuple(nullptr, nullptr, nullptr);
    } else {
      const auto js = xav_jtbl_succs(tlbl, llist, l2b);
      if (al_list_empty(js)) {
        return std::make_tuple(nullptr, nullptr, nullptr);
      } else {
        return std::make_tuple(js, true, nullptr);
      }
    }
  } else if ((op == int64_t{9}) && xav_trap_label_p(xav_i1(ins))) {
    return std::make_tuple(nullptr, nullptr, nullptr);
  } else {
    if (!al_truthy(has_fall)) {
      return std::make_tuple(nullptr, nullptr, al_cat(fn_name, "@", al_str(last_idx), ": control falls off end of function without ret/jmp/trap"));
    } else {
      return std::make_tuple(fall, nullptr, nullptr);
    }
  }
}

/// Rows `(KEY PRED (add EDGE ...) (remove EDGE ...))`: KEY an AIR-L op or terminator, or `(fn KIND)` for a
/// function-level emission owned by no occurrence; PRED names the backend predicate under which the row applies.
[[nodiscard]] std::vector<AlVal> xav_x64_lower_edges() {
  return sexp(
    sexp(
      "l.sdiv",
      al_sym("always"),
      sexp(al_sym("add"), sexp(al_sym("call"), "rt_div_zero")),
      sexp(al_sym("remove"))
    ),
    sexp(
      "l.udiv",
      al_sym("always"),
      sexp(al_sym("add"), sexp(al_sym("call"), "rt_div_zero")),
      sexp(al_sym("remove"))
    ),
    sexp(
      "l.srem",
      al_sym("always"),
      sexp(al_sym("add"), sexp(al_sym("call"), "rt_div_zero")),
      sexp(al_sym("remove"))
    ),
    sexp(
      "l.urem",
      al_sym("always"),
      sexp(al_sym("add"), sexp(al_sym("call"), "rt_div_zero")),
      sexp(al_sym("remove"))
    ),
    sexp(
      "l.alloc",
      al_sym("always"),
      sexp(al_sym("add"), sexp(al_sym("call"), "rt_alloc")),
      sexp(al_sym("remove"))
    ),
    sexp(
      "l.alloc.fill",
      al_sym("always"),
      sexp(
        al_sym("add"),
        sexp(al_sym("call"), "rt_alloc"),
        sexp(al_sym("call"), "rt_rem_slot")
      ),
      sexp(al_sym("remove"))
    ),
    sexp(
      "l.store.wb",
      al_sym("always"),
      sexp(al_sym("add"), sexp(al_sym("call"), "rt_rem_slot")),
      sexp(al_sym("remove"))
    ),
    sexp(
      "h.clo.new",
      al_sym("always"),
      sexp(
        al_sym("add"),
        sexp(al_sym("call"), "rt_alloc_clo"),
        sexp(al_sym("call"), "rt_rem_slot")
      ),
      sexp(al_sym("remove"))
    ),
    sexp(
      "call.clo",
      al_sym("always"),
      sexp(al_sym("add"), sexp(al_sym("call"), "rt_call_clo")),
      sexp(al_sym("remove"))
    ),
    sexp(
      "h.mv.call",
      al_sym("always"),
      sexp(al_sym("add"), sexp(al_sym("call"), "rt_call_clo")),
      sexp(al_sym("remove"))
    ),
    sexp(
      "h.arena.enter",
      al_sym("always"),
      sexp(al_sym("add"), sexp(al_sym("call"), "rt_arena_enter")),
      sexp(al_sym("remove"))
    ),
    sexp(
      "h.arena.exit",
      al_sym("one-value"),
      sexp(al_sym("add"), sexp(al_sym("call"), "rt_arena_exit")),
      sexp(al_sym("remove"))
    ),
    sexp(
      "h.arena.exit",
      al_sym("multi-value"),
      sexp(al_sym("add"), sexp(al_sym("call"), "rt_arena_exit_mv")),
      sexp(al_sym("remove"))
    ),
    sexp(
      "h.catch.enter",
      al_sym("always"),
      sexp(al_sym("add"), sexp(al_sym("call"), "rt_err_catch_depth")),
      sexp(al_sym("remove"))
    ),
    sexp(
      "call.rt",
      al_sym("rt-in-nursery-1x1"),
      sexp(al_sym("add")),
      sexp(al_sym("remove"), sexp(al_sym("call"), "rt_w1d_in_nursery"))
    ),
    sexp(
      "call.rt",
      al_sym("rt-vec-writable-1x1"),
      sexp(al_sym("add"), sexp(al_sym("call"), "rt_x64_wr_slow")),
      sexp(al_sym("remove"), sexp(al_sym("call"), "rt_w1d_vec_writable"))
    ),
    sexp(
      "call.rt",
      al_sym("rt-hash-seed-0x1"),
      sexp(al_sym("add")),
      sexp(al_sym("remove"), sexp(al_sym("call"), "rt_w1d_hash_seed"))
    ),
    sexp(
      "br",
      al_sym("fused-writable-probe"),
      sexp(al_sym("add"), sexp(al_sym("call"), "rt_x64_wr_slow")),
      sexp(
        al_sym("remove"),
        sexp(al_sym("call"), "rt_w1d_in_nursery"),
        sexp(al_sym("call"), "rt_w1d_vec_writable")
      )
    ),
    sexp(
      "tailcall.clo",
      al_sym("unguarded"),
      sexp(al_sym("add"), sexp(al_sym("call"), "rt_call_clo")),
      sexp(al_sym("remove"))
    ),
    sexp(
      "tailcall.clo",
      al_sym("guarded"),
      sexp(
        al_sym("add"),
        sexp(al_sym("call"), "rt_call_clo"),
        sexp(al_sym("tail"), "rt_tail_guard"),
        sexp(al_sym("call"), "rt_tail_guard_chk")
      ),
      sexp(al_sym("remove"))
    ),
    sexp(
      "tailcall",
      al_sym("self-unguarded"),
      sexp(al_sym("add")),
      sexp(al_sym("remove"), sexp(al_sym("tail"), "F"))
    ),
    sexp(
      "tailcall",
      al_sym("guarded"),
      sexp(al_sym("add"), sexp(al_sym("addr"), "F"), sexp(al_sym("tail"), "rt_tail_guard")),
      sexp(al_sym("remove"), sexp(al_sym("tail"), "F"))
    ),
    sexp(
      "tailcall.u",
      al_sym("self-unguarded"),
      sexp(al_sym("add")),
      sexp(al_sym("remove"), sexp(al_sym("tail"), "F"))
    ),
    sexp(
      "tailcall.u",
      al_sym("guarded"),
      sexp(al_sym("add"), sexp(al_sym("addr"), "F"), sexp(al_sym("tail"), "rt_tail_guard")),
      sexp(al_sym("remove"), sexp(al_sym("tail"), "F"))
    ),
    sexp(
      "tailcall.rt",
      al_sym("self-unguarded"),
      sexp(al_sym("add")),
      sexp(al_sym("remove"), sexp(al_sym("tail"), "F"))
    ),
    sexp(
      "tailcall.rt",
      al_sym("guarded"),
      sexp(al_sym("add"), sexp(al_sym("addr"), "F"), sexp(al_sym("tail"), "rt_tail_guard")),
      sexp(al_sym("remove"), sexp(al_sym("tail"), "F"))
    ),
    sexp(
      "tailcall.rt",
      al_sym("variadic"),
      sexp(
        al_sym("add"),
        sexp(al_sym("call"), "F"),
        sexp(al_sym("call"), "rt_tail_guard_chk")
      ),
      sexp(al_sym("remove"), sexp(al_sym("tail"), "F"))
    ),
    sexp(
      "trap",
      al_sym("type"),
      sexp(al_sym("add"), sexp(al_sym("call"), "rt_err_type")),
      sexp(al_sym("remove"))
    ),
    sexp(
      "trap",
      al_sym("pair"),
      sexp(al_sym("add"), sexp(al_sym("call"), "rt_err_pair")),
      sexp(al_sym("remove"))
    ),
    sexp(
      "trap",
      al_sym("int"),
      sexp(al_sym("add"), sexp(al_sym("call"), "rt_err_not_num")),
      sexp(al_sym("remove"))
    ),
    sexp(
      "trap",
      al_sym("i64"),
      sexp(al_sym("add"), sexp(al_sym("call"), "rt_err_i64_val")),
      sexp(al_sym("remove"))
    ),
    sexp(
      "trap",
      al_sym("bounds"),
      sexp(al_sym("add"), sexp(al_sym("call"), "rt_prim_oob")),
      sexp(al_sym("remove"))
    ),
    sexp(
      "trap",
      al_sym("arity"),
      sexp(al_sym("add"), sexp(al_sym("call"), "rt_err_arity")),
      sexp(al_sym("remove"))
    ),
    sexp(
      "trap",
      al_sym("overflow"),
      sexp(al_sym("add"), sexp(al_sym("call"), "rt_err_i64raw_ovf")),
      sexp(al_sym("remove"))
    ),
    sexp(
      "trap",
      al_sym("cap"),
      sexp(al_sym("add"), sexp(al_sym("call"), "rt_sb_cap_err")),
      sexp(al_sym("remove"))
    ),
    sexp(
      "trap",
      al_sym("stack"),
      sexp(al_sym("add"), sexp(al_sym("call"), "rt_sb_stack_err")),
      sexp(al_sym("remove"))
    ),
    sexp(
      "trap",
      al_sym("fuel"),
      sexp(al_sym("add"), sexp(al_sym("call"), "rt_sandbox_fuel_err")),
      sexp(al_sym("remove"))
    ),
    sexp(
      "trap",
      al_sym("oom"),
      sexp(al_sym("add"), sexp(al_sym("call"), "rt_gc_oom")),
      sexp(al_sym("remove"))
    ),
    sexp(
      "trap",
      al_sym("user"),
      sexp(al_sym("add"), sexp(al_sym("call"), "rt_b_error")),
      sexp(al_sym("remove"))
    ),
    sexp(
      "unreachable",
      al_sym("always"),
      sexp(al_sym("add"), sexp(al_sym("call"), "rt_err_type")),
      sexp(al_sym("remove"))
    ),
    sexp(
      "h.catch-ret",
      al_sym("values-0-1"),
      sexp(al_sym("add"), sexp(al_sym("tail"), "rt_unwind_return")),
      sexp(al_sym("remove"))
    ),
    sexp(
      "h.catch-ret",
      al_sym("values-n"),
      sexp(
        al_sym("add"),
        sexp(al_sym("cjmp"), "rt_unwind_return"),
        sexp(al_sym("call"), "rt_arena_unwind_to")
      ),
      sexp(al_sym("remove"))
    ),
    sexp(
      sexp(al_sym("fn"), al_sym("prologue")),
      al_sym("stack-guard"),
      sexp(al_sym("add"), sexp(al_sym("cjmp"), "rt_sb_stack_err")),
      sexp(al_sym("remove"))
    ),
    sexp(
      sexp(al_sym("fn"), al_sym("prologue")),
      al_sym("frame-above-i32"),
      sexp(al_sym("add"), sexp(al_sym("tail"), "rt_sb_stack_err")),
      sexp(al_sym("remove"))
    ),
    sexp(
      sexp(al_sym("fn"), al_sym("prologue")),
      al_sym("sandbox-fuel"),
      sexp(al_sym("add"), sexp(al_sym("cjmp"), "rt_sandbox_fuel_err")),
      sexp(al_sym("remove"))
    ),
    sexp(
      sexp(al_sym("fn"), al_sym("loop-header")),
      al_sym("sandbox-fuel-frameless"),
      sexp(al_sym("add"), sexp(al_sym("cjmp"), "rt_sandbox_fuel_err")),
      sexp(al_sym("remove"))
    ),
    sexp(
      sexp(al_sym("fn"), al_sym("loop-header")),
      al_sym("sandbox-fuel-framed"),
      sexp(al_sym("add"), sexp(al_sym("call"), "rt_sandbox_fuel_err")),
      sexp(al_sym("remove"))
    )
  );
}

/// Runtime names the x86-64 selectors only compare and never emit as an edge: the syscall name table, the `nogc` /
/// `nhr` / `tco-rt-ok` whitelists, the noreturn-label predicate, the stack-guard matcher, name-prefix tests and the JIT-only init.
[[nodiscard]] std::vector<AlVal> xav_x64_lower_edge_non_edges() {
  return sexp(
    "rt_sigaction",
    "rt_",
    "rt_err_",
    "rt_arena_",
    "rt_fatal_str",
    "rt_prim_oob_val",
    "rt_map_get_str_range",
    "rt_ffi_memset",
    "rt_equal_bool",
    "rt_b_recv_stash_put",
    "rt_b_map_has_sym_raw",
    "rt_b_map_has_raw",
    "rt_b_map_has",
    "rt_b_map_get_sym_raw",
    "rt_b_map_get_raw",
    "rt_b_map_get_id_sub",
    "rt_b_map_get_str_sub",
    "rt_b_map_get",
    "rt_b_fx_sub",
    "rt_b_fx_mul",
    "rt_b_fx_mod",
    "rt_b_fx_div",
    "rt_b_fx_add",
    "rt_b_equal",
    "rt_w1d_strbuf_writable",
    "rt_w2s_jit_init_freeze",
    "rt_sha1_blocks_shani",
    "rt_alloc_slow",
    "rt_b_cons"
  );
}

/// RW data words the lowering reads RIP-relative (CPU feature flags): data references, never code-item edges.
[[nodiscard]] std::vector<AlVal> xav_x64_lower_edge_data_syms() {
  return sexp(
    "rt_has_fsgsbase",
    "rt_has_avx2_fma",
    "rt_has_f16c",
    "rt_has_sse41",
    "rt_has_avx512vl_dq",
    "rt_hash_seed"
  );
}

/// True for a well-formed edge `(KIND CALLEE)` of the lowering edge table.
// local
[[nodiscard]] bool xav_x64_edge_ok_p(auto e) {
  return (al_is_pair(e) &&
    (xav_list_len(e) == int64_t{2}) &&
    al_is_str(al_nth(int64_t{1}, e)) &&
    (al_eq(al_head(e), al_sym("call")) ||
      al_eq(al_head(e), al_sym("tail")) ||
      al_eq(al_head(e), al_sym("cjmp")) ||
      al_eq(al_head(e), al_sym("addr"))));
}

/// True when every element of `es` is a well-formed edge.
// local
[[nodiscard]] bool xav_x64_edges_ok_p(auto es) {
  if (al_is_null(es)) {
    return true;
  } else if (xav_x64_edge_ok_p(al_head(es))) {
    return xav_x64_edges_ok_p(al_tail(es));
  } else {
    return false;
  }
}

/// First malformed row of the lowering edge table as a diagnostic, or "" when every row is well formed.
[[nodiscard]] std::string xav_x64_lower_edges_err(std::vector<AlVal> rows) {
  if (al_list_empty(rows)) {
    return "";
  } else {
    const auto r = al_head(rows);
    if (al_is_pair(r) &&
      (xav_list_len(r) == int64_t{4}) &&
      (al_is_str(al_nth(int64_t{0}, r)) || al_is_pair(al_nth(int64_t{0}, r))) &&
      al_is_sym(al_nth(int64_t{1}, r)) &&
      al_is_pair(al_nth(int64_t{2}, r)) &&
      al_eq(al_head(al_nth(int64_t{2}, r)), al_sym("add")) &&
      xav_x64_edges_ok_p(al_tail(al_nth(int64_t{2}, r))) &&
      al_is_pair(al_nth(int64_t{3}, r)) &&
      al_eq(al_head(al_nth(int64_t{3}, r)), al_sym("remove")) &&
      xav_x64_edges_ok_p(al_tail(al_nth(int64_t{3}, r))) &&
      (al_is_pair(al_tail(al_nth(int64_t{2}, r))) || al_is_pair(al_tail(al_nth(int64_t{3}, r))))) {
      return xav_x64_lower_edges_err(al_tail(rows));
    } else {
      return al_cat("malformed x86-64 lowering edge row: ", al_str(r));
    }
  }
}

/// Callee names of every edge in `es` onto `acc`.
// local
[[nodiscard]] AlVal xav_x64_edge_names(auto es, auto acc) {
  if (al_is_null(es)) {
    return acc;
  } else {
    return xav_x64_edge_names(al_tail(es), al_cons(al_nth(int64_t{1}, al_head(es)), acc));
  }
}

/// Every runtime name the table accounts for (row add / remove callees, non-edges, data symbols), for the static scan.
[[nodiscard]] std::vector<AlVal> xav_x64_lower_edge_names(std::vector<AlVal> rows, auto acc) {
  if (al_list_empty(rows)) {
    return al_append(al_append(acc, xav_x64_lower_edge_non_edges()), xav_x64_lower_edge_data_syms());
  } else {
    return xav_x64_lower_edge_names(
      al_tail(rows),
      xav_x64_edge_names(
        al_tail(al_nth(int64_t{2}, al_head(rows))),
        xav_x64_edge_names(al_tail(al_nth(int64_t{3}, al_head(rows))), acc)
      )
    );
  }
}

