// [Alien pure view (cpp) | 140 fns, 0 structs | 0 effectful]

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
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}

[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_ubnd_branch_edge0(XaiInstVec imap, int64_t s, int64_t e, XaiStrIntMap l2b, int64_t fall_blk);
[[nodiscard]] bool xav_amir_clob_arg_checked_p(auto tgt, int64_t r);
[[nodiscard]] int64_t xav_amir_rt_arity_fd(std::string nm);
[[nodiscard]] int64_t xav_amir_rt_arity_acr(std::string nm);
[[nodiscard]] int64_t xav_amir_mv_need_mask(int64_t k);
[[nodiscard]] bool xav_amir_clob_range_p(XaiRslotsMap rslots, int64_t roff, int64_t w);
[[nodiscard]] AlVal xav_cfm_merge_loop(std::vector<AlVal> ks, auto b, auto o, auto acc);
[[nodiscard]] AlVal xav_cfm_drop_g(auto m0, std::vector<AlVal> ks, auto m);
[[nodiscard]] bool xav_cfm_eq_loop(std::vector<AlVal> ks, auto a, auto b);
[[nodiscard]] XaiAmirSt xav_amir_st_cfi_of(XaiAmirSt dst, XaiAmirSt src);
[[nodiscard]] bool xav_cfi_abs_imm_p(auto imm);
[[nodiscard]] int64_t xav_amir_cfi_tag_a(std::vector<AlVal> ins, auto prev_ins, XaiAmirSt st, int64_t a, int64_t a0, bool dfx, XaiStrSet code_lbls);
[[nodiscard]] int64_t xav_amir_cfi_tick_b(std::vector<AlVal> ins, int64_t b, int64_t b0);
[[nodiscard]] bool xav_amir_cfi_regs_op_p(int64_t op);
[[nodiscard]] int64_t xav_amir_cfi_env_step(std::vector<AlVal> ins, XaiAmirSt st, int64_t wmask, int64_t nb);
[[nodiscard]] bool xav_amir_cfi_slot_elig_p(XaiAmirSt st, int64_t base, auto disp);
[[nodiscard]] std::string xav_amir_env_entry_why(XaiAmirSt st, bool self_p);
[[nodiscard]] int64_t xav_amir_skip_lbl_idx(XaiInstVec imap, int64_t i, int64_t n);

/// Return true when `rt-tbls` carries the 7th-element `--strict-unpriv` policy flag (slot 5 is Wave-10 `mir-nhr`).
[[nodiscard]] bool xav_rt_strict_unpriv_p(AlVal rt_tbls) {
  return (!(al_is_null(xav_rt_tbl(rt_tbls, int64_t{6}, nullptr))));
}

/// Construct `rt-tbls` with optional Tier B `--strict-unpriv` capability-free policy enabled (slot 5 = placeholder mir-nhr).
[[nodiscard]] std::vector<AlVal> xav_make_rt_tables_opts(bool strict_unpriv) {
  return al_append(xav_make_rt_tables(), al_list(AlMap{}, strict_unpriv));
}

/// Construct `rt-tbls` for linked-image `--image` mode (slot 7 = t allows byte-grounded FMA/F16C MIR ops 215/216/225/226).
[[nodiscard]] std::vector<AlVal> xav_make_rt_tables_image() {
  return al_append(xav_make_rt_tables(), al_list(AlMap{}, nullptr, true));
}

/// Return true when `rt-tbls` carries the linked-image byte-grounded CPU feature evidence flag (slot 7 strictly `t`).
[[nodiscard]] bool xav_rt_image_fpx_p(AlVal rt_tbls) {
  return al_eq(xav_rt_tbl(rt_tbls, int64_t{7}, nullptr), true);
}

/// Return true when `rt-tbls` carries the `--allow-priv-isa` marker symbol for narrow Typed Alien-S `l.isa` MIR ops.
[[nodiscard]] bool xav_rt_allow_priv_isa_p(AlVal rt_tbls) {
  if (al_is_pair(rt_tbls)) {
    return al_truthy(xav_list_fold(
      [=](bool acc, auto x) -> bool {
        return (acc || al_eq(x, al_sym("allow-priv-isa")));
      },
      nullptr,
      rt_tbls
    ));
  } else {
    return false;
  }
}

/// Return `rt-tbls` marked to permit the narrow Typed Alien-S `l.isa` MIR matrix under `--strict-unpriv`.
[[nodiscard]] std::vector<AlVal> xav_rt_with_allow_priv_isa(std::vector<AlVal> rt_tbls) {
  return al_append(rt_tbls, al_list(al_sym("allow-priv-isa")));
}

/// Build the `xjtbl_* -> exact .data slot span` map from a function's 6th-element jump-table slot manifests.
[[nodiscard]] XaiStrIntMap xav_amir_build_jspan_map(auto jtbls, XaiStrIntMap acc) {
  if (!al_is_pair(jtbls)) {
    return acc;
  } else {
    const auto jt = al_head(jtbls);
    if (al_is_pair(jt) && al_is_str(al_head(jt))) {
      return xav_amir_build_jspan_map(
        al_tail(jtbls),
        al_put(acc, al_head(jt), xav_list_len(al_tail(jt)))
      );
    } else {
      return xav_amir_build_jspan_map(al_tail(jtbls), acc);
    }
  }
}

/// Delete a single register `r`'s exclusive unsigned upper bound from `(ubnds, um)` in O(1).
[[nodiscard]] std::tuple<XaiIntIntMap, int64_t> xav_ubnd_del_reg(XaiIntIntMap ubnds, int64_t um, int64_t r) {
  const auto bit = xav_bitm(r);
  if ((um & bit) == int64_t{0}) {
    return std::make_tuple(ubnds, um);
  } else {
    return std::make_tuple(al_del(ubnds, r), (um & (bit ^ int64_t{65535})));
  }
}

/// Delete every register whose bit is set in `kill` from `ubnds`, stopping as soon as `kill` reaches zero.
// local
[[nodiscard]] XaiIntIntMap xav_ubnd_del_kill_loop(XaiIntIntMap ubnds, int64_t kill, int64_t r) {
  if (kill == int64_t{0}) {
    return ubnds;
  } else if ((kill & int64_t{1}) == int64_t{0}) {
    return xav_ubnd_del_kill_loop(ubnds, al_shr(kill, int64_t{1}), al_fx_add(r, int64_t{1}));
  } else {
    return xav_ubnd_del_kill_loop(
      al_del(ubnds, r),
      al_shr(kill, int64_t{1}),
      al_fx_add(r, int64_t{1})
    );
  }
}

/// Clear all unsigned upper bounds in bitmask `mask` from `(ubnds, um)`, skipping in O(1) when disjoint.
[[nodiscard]] std::tuple<XaiIntIntMap, int64_t> xav_ubnd_del_mask(XaiIntIntMap ubnds, int64_t um, int64_t mask) {
  const auto kill = (um & mask);
  if (kill == int64_t{0}) {
    return std::make_tuple(ubnds, um);
  } else {
    return std::make_tuple(xav_ubnd_del_kill_loop(ubnds, kill, int64_t{0}), (um & (kill ^ int64_t{65535})));
  }
}

/// Tighten GPR `r`'s exclusive unsigned upper bound (`0 <= unsigned(r) < u`, `u > 0`) to `min(old, u)`.
[[nodiscard]] std::tuple<XaiIntIntMap, int64_t> xav_ubnd_tighten(XaiIntIntMap ubnds, int64_t um, int64_t r, int64_t u) {
  if ((r < int64_t{0}) || (r >= int64_t{16}) || (u <= int64_t{0})) {
    return std::make_tuple(ubnds, um);
  } else {
    const auto bit = xav_bitm(r);
    if (!((um & bit) == int64_t{0})) {
      const auto old = al_get(ubnds, r);
      if (u < old) {
        return std::make_tuple(al_put(ubnds, r, u), um);
      } else {
        return std::make_tuple(ubnds, um);
      }
    } else {
      return std::make_tuple(al_put(ubnds, r, u), (um | bit));
    }
  }
}

/// Compare active unsigned upper bounds for bitmask `m` across two maps without generic HAMT NaN scans.
// local
[[nodiscard]] bool xav_ubnd_eq_loop(XaiIntIntMap u1, XaiIntIntMap u2, int64_t m, int64_t r) {
  if (m == int64_t{0}) {
    return true;
  } else if ((m & int64_t{1}) == int64_t{0}) {
    return xav_ubnd_eq_loop(u1, u2, al_shr(m, int64_t{1}), al_fx_add(r, int64_t{1}));
  } else if (al_get(u1, r) == al_get(u2, r)) {
    return xav_ubnd_eq_loop(u1, u2, al_shr(m, int64_t{1}), al_fx_add(r, int64_t{1}));
  } else {
    return false;
  }
}

/// Fast pointer- and bitmask-first equality for separate `(ubnds, um)` pairs.
[[nodiscard]] bool xav_ubnd_eq_p(XaiIntIntMap u1, int64_t m1, XaiIntIntMap u2, int64_t m2) {
  if (!(m1 == m2)) {
    return false;
  } else if ((m1 == int64_t{0}) || al_eq(u1, u2)) {
    return true;
  } else {
    return xav_ubnd_eq_loop(u1, u2, m1, int64_t{0});
  }
}

/// Update common keys in `acc` (started from `u1` with dropped keys removed) to `max(u1[r], u2[r])`.
// local
[[nodiscard]] XaiIntIntMap xav_ubnd_merge_common(XaiIntIntMap acc, XaiIntIntMap u2, int64_t common, int64_t r) {
  if (common == int64_t{0}) {
    return acc;
  } else if ((common & int64_t{1}) == int64_t{0}) {
    return xav_ubnd_merge_common(acc, u2, al_shr(common, int64_t{1}), al_fx_add(r, int64_t{1}));
  } else {
    const auto va = al_get(acc, r);
    const auto vb = al_get(u2, r);
    return xav_ubnd_merge_common(
      al_if((vb > va), [&]() { return al_put(acc, r, vb); }, [&]() { return acc; }),
      u2,
      al_shr(common, int64_t{1}),
      al_fx_add(r, int64_t{1})
    );
  }
}

/// Merge two `(ubnds, um)` pairs at a CFG join (`max` on common registers, drop others), keeping `u1` eq when unchanged.
[[nodiscard]] std::tuple<XaiIntIntMap, int64_t> xav_ubnd_merge(XaiIntIntMap u1, int64_t m1, XaiIntIntMap u2, int64_t m2) {
  if ((m1 == m2) && al_eq(u1, u2)) {
    return std::make_tuple(u1, m1);
  } else {
    const auto common = (m1 & m2);
    if (common == int64_t{0}) {
      return std::make_tuple([&]() -> AlVal {
        if (m1 == int64_t{0}) {
          return u1;
        } else if (m2 == int64_t{0}) {
          return u2;
        } else {
          return AlMap{};
        }
      }(), int64_t{0});
    } else {
      const auto drop = (m1 & (common ^ int64_t{65535}));
      const auto u1d = al_if((drop == int64_t{0}), [&]() { return u1; }, [&]() { return xav_ubnd_del_kill_loop(u1, drop, int64_t{0}); });
      return std::make_tuple(xav_ubnd_merge_common(u1d, u2, common, int64_t{0}), common);
    }
  }
}

/// Compute `1 << sh` for `sh` in `1..31` (logical right shift upper-bound width for `shr-ri`).
// local
[[nodiscard]] int64_t xav_ubnd_pow2(int64_t sh) {
  return al_shl(int64_t{1}, sh);
}

/// Advance per-GPR exclusive unsigned upper bounds `(ubnds, um)` across one MIR instruction.
/// Opcodes verified against `src/xa_ir_asm.aln`: 1=mov-rr, 4=mov-ri, 10=cmp-ri, 13=test-ri (flag-only),
/// 24=sub-rr, 27=xor-rr, 31=and-ri, 35=shr-ri (logical), 36=sar-ri (signed, clears), 141=movzx-rb,
/// 163=xor-rr32. All other GPR writes clear via fail-closed `xav-gpr-write-superset`.
[[nodiscard]] std::tuple<XaiIntIntMap, int64_t> xav_ubnd_step_inst(std::vector<AlVal> ins, XaiIntIntMap ubnds, int64_t um) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{0}:
      case int64_t{5}:
      case int64_t{6}:
      case int64_t{7}:
      case int64_t{8}:
      case int64_t{10}:
      case int64_t{13}:
      case int64_t{21}:
      case int64_t{22}:
      case int64_t{28}:
      case int64_t{263}:
      case int64_t{60}:
      {
        return std::make_tuple(ubnds, um);
      }
      case int64_t{4}:
      {
        const auto d = xav_i1(ins);
        const auto imm = xav_i2(ins);
        if (al_truthy(fixnump(imm)) && (imm >= int64_t{0}) && (imm <= int64_t{2147483646})) {
          return std::make_tuple(al_put(ubnds, d, al_fx_add(imm, int64_t{1})), (um | xav_bitm(d)));
        } else {
          return xav_ubnd_del_reg(ubnds, um, d);
        }
      }
      case int64_t{24}:
      case int64_t{27}:
      case int64_t{163}:
      {
        const auto d = xav_i1(ins);
        if (al_equal(d, xav_i2(ins))) {
          return std::make_tuple(al_put(ubnds, d, int64_t{1}), (um | xav_bitm(d)));
        } else {
          return xav_ubnd_del_reg(ubnds, um, d);
        }
      }
      case int64_t{1}:
      {
        const auto d = xav_i1(ins);
        const auto s = xav_i2(ins);
        if (!((um & xav_bitm(s)) == int64_t{0})) {
          return std::make_tuple(al_put(ubnds, d, al_get(ubnds, s)), (um | xav_bitm(d)));
        } else {
          return xav_ubnd_del_reg(ubnds, um, d);
        }
      }
      case int64_t{31}:
      {
        const auto d = xav_i1(ins);
        const auto m = xav_i2(ins);
        if (al_truthy(fixnump(m)) && (m >= int64_t{0}) && (m <= int64_t{2147483646})) {
          return std::make_tuple(al_put(ubnds, d, al_fx_add(m, int64_t{1})), (um | xav_bitm(d)));
        } else {
          return xav_ubnd_del_reg(ubnds, um, d);
        }
      }
      case int64_t{35}:
      {
        const auto d = xav_i1(ins);
        const auto imm = xav_i2(ins);
        const auto k = al_if(al_truthy(fixnump(imm)), [&]() { return (imm & int64_t{63}); }, [&]() { return int64_t{0}; });
        if ((k >= int64_t{33}) && (k <= int64_t{63})) {
          return std::make_tuple(al_put(ubnds, d, xav_ubnd_pow2(al_fx_sub(int64_t{64}, k))), (um | xav_bitm(d)));
        } else {
          return xav_ubnd_del_reg(ubnds, um, d);
        }
      }
      case int64_t{140}:
      {
        const auto d = xav_i2(ins);
        if ((!((um & xav_bitm(d)) == int64_t{0})) && (al_get(ubnds, d) <= int64_t{1})) {
          return std::make_tuple(al_put(ubnds, d, int64_t{2}), (um | xav_bitm(d)));
        } else {
          return xav_ubnd_del_reg(ubnds, um, d);
        }
      }
      case int64_t{141}:
      {
        const auto d = xav_i1(ins);
        return std::make_tuple(al_put(ubnds, d, int64_t{256}), (um | xav_bitm(d)));
      }
      case int64_t{9}:
      case int64_t{59}:
      case int64_t{53}:
      {
        return xav_ubnd_del_mask(ubnds, um, int64_t{4039});
      }
      default: break;
    }
  }
  if (um == int64_t{0}) {
    return std::make_tuple(ubnds, int64_t{0});
  } else {
    return xav_ubnd_del_mask(ubnds, um, xav_gpr_write_superset(ins));
  }
}

/// Register equal to `r` at the bound's compare through a same-block copy (`s` the block start): scanning back from
/// `i`, the nearest `mov x, r` or `mov r, x` when neither register is written between it and the compare (`wm`, the
/// registers written so far), else -1. The x86-64 peephole forwards a scrutinee spill into a `mov rax, r11` and then
/// reads the compare from r11 while the jump-table load still indexes with rax.
// local
[[nodiscard]] int64_t xav_ubnd_copy_partner(XaiInstVec imap, int64_t s, int64_t i, int64_t r, int64_t wm) {
  if (i < s) {
    return int64_t{-1};
  } else {
    const auto ins = al_at(imap, i);
    const auto w = xav_gpr_write_superset(ins);
    const auto d = xav_i1(ins);
    const auto src = xav_i2(ins);
    if ((al_head(ins) == int64_t{1}) &&
      al_truthy(fixnump(d)) &&
      al_truthy(fixnump(src)) &&
      (!(d == src)) &&
      ((d == r) || (src == r))) {
      const auto x = al_if((d == r), [&]() { return src; }, [&]() { return d; });
      if ((wm & (xav_bitm(r) | xav_bitm(x))) == int64_t{0}) {
        return x;
      } else {
        return int64_t{-1};
      }
    } else if (!((w & xav_bitm(r)) == int64_t{0})) {
      return int64_t{-1};
    } else {
      return xav_ubnd_copy_partner(imap, s, al_fx_sub(i, int64_t{1}), r, (wm | w));
    }
  }
}

/// Detect an adjacent `cmp-ri r, K` (`op 10`, `0 <= K < 2^31`) immediately followed by an unsigned conditional
/// jump (`op 5|6`, cc in ae/a/b/be/e) ending block `[s, e)` with distinct taken and fallthrough blocks.
/// Returns `(values target-blk reg exclusive-ubnd partner)`, the same bound also holding for `partner` (a copy of `reg`
/// at the compare, xav-ubnd-copy-partner; -1 when none), or `(values -1 -1 0 -1)` when no unsigned bound is proved.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xav_ubnd_branch_edge(XaiInstVec imap, int64_t s, int64_t e, XaiStrIntMap l2b, int64_t fall_blk) {
  const auto [tb, r, k] = xav_ubnd_branch_edge0(imap, s, e, l2b, fall_blk);
  return std::make_tuple(tb, r, k, al_if((tb < int64_t{0}), [&]() { return int64_t{-1}; }, [&]() { return xav_ubnd_copy_partner(imap, s, al_fx_sub(e, int64_t{3}), r, int64_t{0}); }));
}

/// xav-ubnd-branch-edge without the copy partner: `(values target-blk reg exclusive-ubnd)` or `(values -1 -1 0)`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_ubnd_branch_edge0(XaiInstVec imap, int64_t s, int64_t e, XaiStrIntMap l2b, int64_t fall_blk) {
  const auto i0 = al_fx_sub(e, int64_t{1});
  if (i0 < al_fx_add(s, int64_t{1})) {
    return std::make_tuple(int64_t{-1}, int64_t{-1}, int64_t{0});
  } else {
    const auto ins0 = al_at(imap, i0);
    const auto ins1 = al_at(imap, al_fx_sub(i0, int64_t{1}));
    const auto op0 = al_head(ins0);
    const auto op1 = al_head(ins1);
    if (!((op1 == int64_t{10}) &&
      ((op0 == int64_t{5}) || (op0 == int64_t{6})) &&
      al_truthy(fixnump(xav_i1(ins1))) &&
      (xav_i1(ins1) >= int64_t{0}) &&
      (xav_i1(ins1) < int64_t{16}) &&
      al_truthy(fixnump(xav_i2(ins1))) &&
      (xav_i2(ins1) >= int64_t{0}) &&
      (xav_i2(ins1) <= int64_t{2147483646}))) {
      return std::make_tuple(int64_t{-1}, int64_t{-1}, int64_t{0});
    } else {
      const auto r = xav_i1(ins1);
      const auto k = xav_i2(ins1);
      const auto cc = xav_i1(ins0);
      const auto tk = xav_lbl_key(xav_i2(ins0));
      const auto tblk = al_if(al_has(l2b, tk), [&]() { return al_get(l2b, tk); }, [&]() { return int64_t{-1}; });
      if ((tblk < int64_t{0}) || (tblk == fall_blk)) {
        return std::make_tuple(int64_t{-1}, int64_t{-1}, int64_t{0});
      } else if (al_equal(cc, "ae") && (k >= int64_t{1})) {
        return std::make_tuple(fall_blk, r, k);
      } else if (al_equal(cc, "a")) {
        return std::make_tuple(fall_blk, r, al_fx_add(k, int64_t{1}));
      } else if (al_equal(cc, "b") && (k >= int64_t{1})) {
        return std::make_tuple(tblk, r, k);
      } else if (al_equal(cc, "be")) {
        return std::make_tuple(tblk, r, al_fx_add(k, int64_t{1}));
      } else if (al_equal(cc, "e")) {
        return std::make_tuple(tblk, r, al_fx_add(k, int64_t{1}));
      } else if (al_equal(cc, "ne")) {
        return std::make_tuple(fall_blk, r, al_fx_add(k, int64_t{1}));
      } else {
        return std::make_tuple(int64_t{-1}, int64_t{-1}, int64_t{0});
      }
    }
  }
}

/// Apply an unsigned upper-bound refinement `(r < u)` to outgoing edges targeting `tgt-blk`.
[[nodiscard]] XaiEdgeList xav_ubnd_mark_edges(XaiEdgeList edges, int64_t tgt_blk, int64_t r, int64_t u, XaiEdgeList acc) {
  if (al_is_null(edges)) {
    return al_reverse(acc);
  } else {
    const auto ed = al_head(edges);
    const auto b = al_head(ed);
    const auto st = al_tail(ed);
    if (b == tgt_blk) {
      const auto [nub, num] = xav_ubnd_tighten(al_at_c<11>(st), al_at_c<12>(st), r, u);
      return xav_ubnd_mark_edges(
        al_tail(edges),
        tgt_blk,
        r,
        u,
        al_cons(al_cons(b, xav_amir_st_cfi_of(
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
            al_at_c<10>(st),
            nub,
            num,
            al_at_c<13>(st)
          ),
          st
        )), acc)
      );
    } else {
      return xav_ubnd_mark_edges(al_tail(edges), tgt_blk, r, u, al_cons(ed, acc));
    }
  }
}

/// Locate the index of the `(44 dst base idx)` table-load instruction for a jump-table block ending at `e - 1`,
/// returning `(values load-idx tlbl)` or `(values -1 nil)`.
[[nodiscard]] std::tuple<AlVal, AlVal> xav_amir_jtbl_load_site(XaiInstVec imap, int64_t s, int64_t cur, int64_t dst_reg, int64_t rem) {
  if ((cur < s) || (rem < int64_t{0})) {
    return std::make_tuple(int64_t{-1}, nullptr);
  } else {
    const auto ins = al_at(imap, cur);
    const auto op = al_head(ins);
    if ((op == int64_t{44}) && (xav_i1(ins) == dst_reg)) {
      if ((cur > s) && (xav_list_len(ins) == int64_t{4})) {
        const auto i2 = al_at(imap, al_fx_sub(cur, int64_t{1}));
        if ((al_head(i2) == int64_t{15}) &&
          (xav_i1(i2) == xav_i2(ins)) &&
          al_is_str(xav_i2(i2)) &&
          al_truthy(xav_amir_user_ns_p(xav_i2(i2), "xjtbl_"))) {
          return std::make_tuple(cur, xav_i2(i2));
        } else {
          return std::make_tuple(int64_t{-1}, nullptr);
        }
      } else {
        return std::make_tuple(int64_t{-1}, nullptr);
      }
    } else if ((op == int64_t{9}) ||
      (op == int64_t{59}) ||
      (op == int64_t{53}) ||
      (op == int64_t{54}) ||
      (op == int64_t{55}) ||
      (op == int64_t{243}) ||
      (op == int64_t{244})) {
      return std::make_tuple(int64_t{-1}, nullptr);
    } else if (!((xav_gpr_write_superset(ins) & xav_bitm(dst_reg)) == int64_t{0})) {
      return std::make_tuple(int64_t{-1}, nullptr);
    } else {
      return xav_amir_jtbl_load_site(
        imap,
        s,
        al_fx_sub(cur, int64_t{1}),
        dst_reg,
        al_fx_sub(rem, int64_t{1})
      );
    }
  }
}

/// Verify pre-step at a jump-table `(44 dst base idx)` load that `0 <= unsigned(idx) < span` holds in `st`.
[[nodiscard]] std::string xav_amir_jtbl_bounds_err(std::vector<AlVal> ins, XaiAmirSt st, std::string tlbl, int64_t span, std::string fn_name, int64_t idx) {
  const auto ireg = xav_i3(ins);
  const auto ubnds = al_at_c<11>(st);
  const auto um = al_at_c<12>(st);
  if (span <= int64_t{0}) {
    return al_cat(fn_name, "@", al_str(idx), ": jump-table dispatch ", tlbl, " has non-positive span");
  } else if ((um & xav_bitm(ireg)) == int64_t{0}) {
    return al_cat(fn_name, "@", al_str(idx), ": jump-table dispatch ", tlbl, " index ", xav_reg_name(ireg), " not proven in [0, ", al_str(span), ")");
  } else if (al_get(ubnds, ireg) > span) {
    return al_cat(fn_name, "@", al_str(idx), ": jump-table dispatch ", tlbl, " index ", xav_reg_name(ireg), " bound ", al_str(al_get(ubnds, ireg)), " exceeds table span ", al_str(span));
  } else {
    return "";
  }
}

/// Exact SysV GPR arity (`1..4`, or `-1` if non-user-callable) for public `rt_ext_bytes_*` builtins emitted by user MIR.
/// Excludes internal helpers (`rt_ext_bytes_resolve`, `rt_ext_bytes_prescan_no_host*`) and data labels.
// local
[[nodiscard]] int64_t xav_amir_rt_arity_ext_bytes(std::string nm) {
  if (!((al_len(nm) >= int64_t{14}) && al_string_eq_at(nm, int64_t{0}, "rt_ext_bytes_"))) {
    return int64_t{-1};
  } else if (al_equal(nm, "rt_ext_bytes_p") ||
    al_equal(nm, "rt_ext_bytes_from_str") ||
    al_equal(nm, "rt_ext_bytes_len")) {
    return int64_t{1};
  } else if (al_equal(nm, "rt_ext_bytes_u8_at") ||
    al_equal(nm, "rt_ext_bytes_u16_at") ||
    al_equal(nm, "rt_ext_bytes_u32_at") ||
    al_equal(nm, "rt_ext_bytes_i64_at") ||
    al_equal(nm, "rt_ext_bytes_u64_at") ||
    al_equal(nm, "rt_ext_bytes_eq")) {
    return int64_t{2};
  } else if (al_equal(nm, "rt_ext_bytes_slice") ||
    al_equal(nm, "rt_ext_bytes_to_str") ||
    al_equal(nm, "rt_ext_bytes_eq_str_at")) {
    return int64_t{3};
  } else if (al_equal(nm, "rt_ext_bytes_crc32c") ||
    al_equal(nm, "rt_ext_bytes_cmp_str_range") ||
    al_equal(nm, "rt_ext_bytes_f32_dot_at") ||
    al_equal(nm, "rt_ext_bytes_f32_l2_at") ||
    al_equal(nm, "rt_ext_bytes_f32_dot_at_u") ||
    al_equal(nm, "rt_ext_bytes_f32_l2_at_u")) {
    return int64_t{4};
  } else {
    return int64_t{-1};
  }
}

/// Exact SysV GPR arity (`1..6`, or `-1` if non-user-callable) for public `rt_mut_bytes_*` builtins emitted by user MIR.
/// Excludes internal helpers (`rt_mut_bytes_resolve`, `rt_mut_bytes_src_resolve`, `rt_mut_bytes_vp8_fancy_strip`,
/// `rt_mut_bytes_color_strip420`, `rt_mut_bytes_wrap`) and data labels (`rt_mut_bytes_gen`).
// local
[[nodiscard]] int64_t xav_amir_rt_arity_mut_bytes(std::string nm) {
  if (!((al_len(nm) >= int64_t{14}) && al_string_eq_at(nm, int64_t{0}, "rt_mut_bytes_"))) {
    return int64_t{-1};
  } else if (al_equal(nm, "rt_mut_bytes_p") || al_equal(nm, "rt_mut_bytes_len")) {
    return int64_t{1};
  } else if (al_equal(nm, "rt_mut_bytes_u8_at") ||
    al_equal(nm, "rt_mut_bytes_u16_at") ||
    al_equal(nm, "rt_mut_bytes_u32_at") ||
    al_equal(nm, "rt_mut_bytes_i64_at")) {
    return int64_t{2};
  } else if (al_equal(nm, "rt_mut_bytes_set_u8") ||
    al_equal(nm, "rt_mut_bytes_set_u16") ||
    al_equal(nm, "rt_mut_bytes_set_u32") ||
    al_equal(nm, "rt_mut_bytes_set_i64")) {
    return int64_t{3};
  } else if (al_equal(nm, "rt_mut_bytes_fill")) {
    return int64_t{4};
  } else if (al_equal(nm, "rt_mut_bytes_copy_from")) {
    return int64_t{5};
  } else if (al_equal(nm, "rt_mut_bytes_swizzle4") ||
    al_equal(nm, "rt_mut_bytes_color_conv") ||
    al_equal(nm, "rt_mut_bytes_png_unfilter") ||
    al_equal(nm, "rt_mut_bytes_yuv420_to_rgba")) {
    return int64_t{6};
  } else {
    return int64_t{-1};
  }
}

/// Non-prefix runtime lowering/ABI helpers explicitly emitted by AIR/x86-64 lowering for unprivileged user MIR.
/// Dispatches on byte 3 after confirming the "rt_" prefix for O(1) lookup with zero list allocation. Excludes the
/// raw-pointer runtime-internal helpers (rt_call_clo_vec, rt_big_cmp_abs, rt_cstr_to_num, rt_crc32c_hw, rt_el_core,
/// rt_ryu_ent_mv, rt_sha256_blocks_shani, rt_sha1_blocks_shani, rt_vref_f64s, rt_vref_i64s) and rt_error, which user MIR never calls.
// local
[[nodiscard]] bool xav_amir_rt_core_allow_p(std::string lbl) {
  if (al_len(lbl) < int64_t{6}) {
    return false;
  } else {
    const auto xar_case_k = al_at_c<3>(lbl);
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{97}:
        {
          return (al_equal(lbl, "rt_alloc") ||
            al_equal(lbl, "rt_alloc_slow") ||
            al_equal(lbl, "rt_alloc_clo") ||
            al_equal(lbl, "rt_arena_enter") ||
            al_equal(lbl, "rt_arena_exit") ||
            al_equal(lbl, "rt_arena_exit_mv") ||
            al_equal(lbl, "rt_arena_unwind_to") ||
            al_equal(lbl, "rt_arena_unwind_to_depth") ||
            al_equal(lbl, "rt_add2") ||
            al_equal(lbl, "rt_add2_fold"));
        }
        case int64_t{98}:
        {
          return al_equal(lbl, "rt_bad_ret");
        }
        case int64_t{99}:
        {
          return (al_equal(lbl, "rt_call_clo") || al_equal(lbl, "rt_cmp") || al_equal(lbl, "rt_cmp_i"));
        }
        case int64_t{100}:
        {
          return (al_equal(lbl, "rt_div_zero") || al_equal(lbl, "rt_div2"));
        }
        case int64_t{101}:
        {
          return (al_equal(lbl, "rt_equal_bool") || (xav_amir_rt_arity_ext_bytes(lbl) >= int64_t{0}));
        }
        case int64_t{102}:
        {
          return (al_equal(lbl, "rt_fx_ovf") ||
            al_equal(lbl, "rt_f64_both") ||
            al_equal(lbl, "rt_f64_box") ||
            al_equal(lbl, "rt_f64_box_slow") ||
            al_equal(lbl, "rt_f64_to_str_raw") ||
            al_equal(lbl, "rt_f64_unbox") ||
            al_equal(lbl, "rt_f64_from_i64_u") ||
            al_equal(lbl, "rt_fma_soft_f64") ||
            al_equal(lbl, "rt_fma_soft_f32") ||
            al_equal(lbl, "rt_fmsub_soft_f64") ||
            al_equal(lbl, "rt_fmsub_soft_f32") ||
            al_equal(lbl, "rt_fma_soft_v2f64") ||
            al_equal(lbl, "rt_fma_soft_v4f32") ||
            al_equal(lbl, "rt_f16_to_f32") ||
            al_equal(lbl, "rt_f32_to_f16") ||
            al_equal(lbl, "rt_f16_widen_v") ||
            al_equal(lbl, "rt_f16_narrow_v"));
        }
        case int64_t{103}:
        {
          return al_equal(lbl, "rt_gc_oom");
        }
        case int64_t{105}:
        {
          return al_equal(lbl, "rt_i64_to_val");
        }
        case int64_t{109}:
        {
          return (al_equal(lbl, "rt_mul2") ||
            al_equal(lbl, "rt_mul2_fold") ||
            al_equal(lbl, "rt_mod2") ||
            al_equal(lbl, "rt_map_get_str_range") ||
            (xav_amir_rt_arity_mut_bytes(lbl) >= int64_t{0}));
        }
        case int64_t{110}:
        {
          return al_equal(lbl, "rt_neg");
        }
        case int64_t{114}:
        {
          return al_equal(lbl, "rt_rem_slot");
        }
        case int64_t{115}:
        {
          return (al_equal(lbl, "rt_sandbox_fuel_err") ||
            al_equal(lbl, "rt_sandbox_tick") ||
            al_equal(lbl, "rt_sb_cap_err") ||
            al_equal(lbl, "rt_sb_stack_err") ||
            al_equal(lbl, "rt_soft_f64_floor") ||
            al_equal(lbl, "rt_soft_f64_ceil") ||
            al_equal(lbl, "rt_soft_f64_trunc") ||
            al_equal(lbl, "rt_soft_f64_round") ||
            al_equal(lbl, "rt_sub2") ||
            al_equal(lbl, "rt_sub2_fold") ||
            al_equal(lbl, "rt_slice_chk") ||
            al_equal(lbl, "rt_str_append2") ||
            al_equal(lbl, "rt_str_range_eq") ||
            al_equal(lbl, "rt_str_range_to_str") ||
            al_equal(lbl, "rt_str_range_to_sym"));
        }
        case int64_t{116}:
        {
          return (al_equal(lbl, "rt_tail_guard") ||
            al_equal(lbl, "rt_tail_guard_chk") ||
            al_equal(lbl, "rt_type_err"));
        }
        case int64_t{117}:
        {
          return (al_equal(lbl, "rt_unwind_return") || al_equal(lbl, "rt_u64_to_val"));
        }
        case int64_t{118}:
        {
          return (al_equal(lbl, "rt_val_to_i64") || al_equal(lbl, "rt_val_to_raw_i64"));
        }
        case int64_t{119}:
        {
          return (al_equal(lbl, "rt_w1d_in_nursery") ||
            al_equal(lbl, "rt_w1d_vec_writable") ||
            al_equal(lbl, "rt_w1d_strbuf_writable") ||
            al_equal(lbl, "rt_w1d_hash_seed") ||
            al_equal(lbl, "rt_w1d_u64_to_val") ||
            al_equal(lbl, "rt_w1d_i64_to_val") ||
            al_equal(lbl, "rt_w1d_val_to_low_u64"));
        }
        case int64_t{120}:
        {
          return al_equal(lbl, "rt_x64_wr_slow");
        }
        default: break;
      }
    }
    return false;
  }
}

/// Only names in the public ACR arity table are callable. Family prefixes are dispatch keys, not grants.
// local
[[nodiscard]] bool xav_amir_rt_acr_allow_p(std::string lbl) {
  return (xav_amir_rt_arity_acr(lbl) >= int64_t{0});
}

/// Tier A FFI allowlist: the exact `rt_ffi_*` entrypoints the compiler emits for user MIR (src/xa_comp_mac.aln,
/// src/xa_air_lower*.aln, src/xa_be_x64*.aln), dispatched in O(1) on byte 7, so a new internal FFI helper (`*_raw`,
/// `*_slow`, cleanup, trap or sandbox-cap routines) is never user-callable by accident.
// local
[[nodiscard]] bool xav_amir_rt_ffi_allow_p(std::string lbl) {
  if (al_len(lbl) < int64_t{9}) {
    return false;
  } else {
    const auto xar_case_k = al_at_c<7>(lbl);
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{97}:
        {
          return al_equal(lbl, "rt_ffi_alloc_buf");
        }
        case int64_t{98}:
        {
          return (al_equal(lbl, "rt_ffi_bool_to_val") || al_equal(lbl, "rt_ffi_box_f64"));
        }
        case int64_t{99}:
        {
          return (al_equal(lbl, "rt_ffi_cleanup_pop_one") ||
            al_equal(lbl, "rt_ffi_cleanup_unwind") ||
            al_equal(lbl, "rt_ffi_clear_last_err") ||
            al_equal(lbl, "rt_ffi_copy_at") ||
            al_equal(lbl, "rt_ffi_cstr_to_val"));
        }
        case int64_t{101}:
        {
          return al_equal(lbl, "rt_ffi_ext_bytes_wrap");
        }
        case int64_t{102}:
        {
          return (al_equal(lbl, "rt_ffi_f64_dot_norm_ptr") ||
            al_equal(lbl, "rt_ffi_f64_dot_ptr") ||
            al_equal(lbl, "rt_ffi_f64_dot_ptr_u") ||
            al_equal(lbl, "rt_ffi_find_json_special") ||
            al_equal(lbl, "rt_ffi_free_buf"));
        }
        case int64_t{104}:
        {
          return (al_equal(lbl, "rt_ffi_handle_new") ||
            al_equal(lbl, "rt_ffi_handle_get") ||
            al_equal(lbl, "rt_ffi_handle_set") ||
            al_equal(lbl, "rt_ffi_handle_take") ||
            al_equal(lbl, "rt_ffi_handle_put") ||
            al_equal(lbl, "rt_ffi_handle_poison") ||
            al_equal(lbl, "rt_ffi_handle_free") ||
            al_equal(lbl, "rt_ffi_handle_valid_p"));
        }
        case int64_t{105}:
        {
          return al_equal(lbl, "rt_ffi_i64_to_val");
        }
        case int64_t{109}:
        {
          return (al_equal(lbl, "rt_ffi_memcpy") ||
            al_equal(lbl, "rt_ffi_memeq") ||
            al_equal(lbl, "rt_ffi_memset"));
        }
        case int64_t{110}:
        {
          return al_equal(lbl, "rt_ffi_null_ptr");
        }
        case int64_t{112}:
        {
          return (al_equal(lbl, "rt_ffi_parse_f64_to") ||
            al_equal(lbl, "rt_ffi_parse_i64_to") ||
            al_equal(lbl, "rt_ffi_ptr_add") ||
            al_equal(lbl, "rt_ffi_ptr_null_p"));
        }
        case int64_t{114}:
        {
          return (al_equal(lbl, "rt_ffi_read_bytes") ||
            al_equal(lbl, "rt_ffi_read_cstr") ||
            al_equal(lbl, "rt_ffi_read_f32") ||
            al_equal(lbl, "rt_ffi_read_f64") ||
            al_equal(lbl, "rt_ffi_read_f64_vec") ||
            al_equal(lbl, "rt_ffi_read_f64_vec_into") ||
            al_equal(lbl, "rt_ffi_read_i32") ||
            al_equal(lbl, "rt_ffi_read_i64") ||
            al_equal(lbl, "rt_ffi_read_i64_fx") ||
            al_equal(lbl, "rt_ffi_read_i64_vec") ||
            al_equal(lbl, "rt_ffi_read_leb128_to") ||
            al_equal(lbl, "rt_ffi_read_str") ||
            al_equal(lbl, "rt_ffi_read_u32") ||
            al_equal(lbl, "rt_ffi_read_u32_be") ||
            al_equal(lbl, "rt_ffi_read_u64_be") ||
            al_equal(lbl, "rt_ffi_read_u8") ||
            al_equal(lbl, "rt_ffi_read_zigzag_array") ||
            al_equal(lbl, "rt_ffi_read_zigzag_to"));
        }
        case int64_t{115}:
        {
          return (al_equal(lbl, "rt_ffi_scan_copy_json_str") ||
            al_equal(lbl, "rt_ffi_secret_alloc") ||
            al_equal(lbl, "rt_ffi_set_last_err") ||
            al_equal(lbl, "rt_ffi_set_last_err_val") ||
            al_equal(lbl, "rt_ffi_skip_json_ws") ||
            al_equal(lbl, "rt_ffi_span_eq") ||
            al_equal(lbl, "rt_ffi_state_get") ||
            al_equal(lbl, "rt_ffi_state_set"));
        }
        case int64_t{117}:
        {
          return al_equal(lbl, "rt_ffi_u64_to_val");
        }
        case int64_t{118}:
        {
          return (al_equal(lbl, "rt_ffi_val_to_bool") ||
            al_equal(lbl, "rt_ffi_val_to_cstr_buf") ||
            al_equal(lbl, "rt_ffi_val_to_f32") ||
            al_equal(lbl, "rt_ffi_val_to_f64") ||
            al_equal(lbl, "rt_ffi_val_to_i32") ||
            al_equal(lbl, "rt_ffi_val_to_i64") ||
            al_equal(lbl, "rt_ffi_val_to_u32") ||
            al_equal(lbl, "rt_ffi_val_to_u64"));
        }
        case int64_t{119}:
        {
          return (al_equal(lbl, "rt_ffi_write_bytes") ||
            al_equal(lbl, "rt_ffi_write_f32") ||
            al_equal(lbl, "rt_ffi_write_f64") ||
            al_equal(lbl, "rt_ffi_write_f64_vec") ||
            al_equal(lbl, "rt_ffi_write_i32") ||
            al_equal(lbl, "rt_ffi_write_i64") ||
            al_equal(lbl, "rt_ffi_write_i64_dec") ||
            al_equal(lbl, "rt_ffi_write_i64_vec") ||
            al_equal(lbl, "rt_ffi_write_leb128") ||
            al_equal(lbl, "rt_ffi_write_u32_be") ||
            al_equal(lbl, "rt_ffi_write_u64_be") ||
            al_equal(lbl, "rt_ffi_write_u8") ||
            al_equal(lbl, "rt_ffi_write_zigzag") ||
            al_equal(lbl, "rt_ffi_write_zigzag_array") ||
            al_equal(lbl, "rt_ffi_write_zigzag_from"));
        }
        case int64_t{122}:
        {
          return al_equal(lbl, "rt_ffi_zeroize");
        }
        default: break;
      }
    }
    return false;
  }
}

/// True when `lbl` is a runtime-internal argument-taking `rt_err_*` helper that compiled user MIR never calls directly
/// (user MIR only emits `rt_err_i64_val` and 0-argument error traps).
// local
[[nodiscard]] bool xav_amir_rt_internal_err_p(std::string lbl) {
  return ((al_len(lbl) >= int64_t{10}) &&
    al_string_eq_at(lbl, int64_t{0}, "rt_err_") &&
    (al_equal(lbl, "rt_err_i64_msg") ||
      al_equal(lbl, "rt_err_arity_clo") ||
      al_equal(lbl, "rt_err_vsz") ||
      al_equal(lbl, "rt_err_expects") ||
      al_equal(lbl, "rt_err_len_type") ||
      al_equal(lbl, "rt_err_not_f64") ||
      al_equal(lbl, "rt_err_not_i64v") ||
      al_equal(lbl, "rt_err_not_f64v") ||
      al_equal(lbl, "rt_err_not_f32v") ||
      al_equal(lbl, "rt_err_not_i32v") ||
      al_equal(lbl, "rt_err_not_u8v")));
}

/// Tier A fast path for an `rt_*` string already cleared by `internal-unwind-p` and `rt-data-lbl-p`.
/// Explicitly excludes runtime-internal argument-taking `rt_err_*` helpers and `pal_`/`lib_` sub-prefixes.
// local
[[nodiscard]] bool xav_amir_rt_callable_fast_p(std::string lbl) {
  if (xav_amir_rt_internal_err_p(lbl)) {
    return false;
  } else if (al_string_eq_at(lbl, int64_t{0}, "rt_b_")) {
    return ((!(al_string_eq_at(lbl, int64_t{5}, "pal_"))) &&
      (!(al_string_eq_at(lbl, int64_t{5}, "lib_"))));
  } else if (al_truthy(xav_trap_label_p(lbl))) {
    return true;
  } else if (al_string_eq_at(lbl, int64_t{0}, "rt_err_")) {
    return true;
  } else if (al_string_eq_at(lbl, int64_t{0}, "rt_prim_")) {
    return true;
  } else if (al_string_eq_at(lbl, int64_t{0}, "rt_fbip_")) {
    return ((!(al_string_eq_at(lbl, int64_t{8}, "pal_"))) &&
      (!(al_string_eq_at(lbl, int64_t{8}, "lib_"))));
  } else if (al_string_eq_at(lbl, int64_t{0}, "rt_ffi_")) {
    return xav_amir_rt_ffi_allow_p(lbl);
  } else if (al_string_eq_at(lbl, int64_t{0}, "rt_acr_")) {
    return xav_amir_rt_acr_allow_p(lbl);
  } else {
    return xav_amir_rt_core_allow_p(lbl);
  }
}

/// Tier A (default): true when `lbl` is an audited user-callable `rt_*` runtime entrypoint.
/// Rejects all `rt_pal_*`, `rt_gc_run`, `rt_old_alloc`, `rt_w1s_*`, `rt_w2s_*`, `rt_w2p_*`,
/// `rt_acr_reactor_*`, `rt_acr_slab_*`, `rt_acr_uring_*`, `rt_acr_ctx_*`, `rt_lib_*`, `rt_perm_*`,
/// `rt_clone_thread`, `rt_jit_invoke_tramp`, raw internal FFI/ACR/crypto helpers, and any uncatalogued symbol.
[[nodiscard]] bool xav_amir_rt_callable_p(auto lbl) {
  if (!al_is_str(lbl)) {
    return false;
  } else if (!(al_string_eq_at(lbl, int64_t{0}, "rt_"))) {
    return true;
  } else if (al_truthy(xav_amir_internal_unwind_p(lbl))) {
    return false;
  } else if (al_truthy(xav_amir_rt_data_lbl_p(lbl))) {
    return false;
  } else {
    return xav_amir_rt_callable_fast_p(al_narrow<std::string>(lbl));
  }
}

/// True when a `rt_b_*` or `rt_clo_*` suffix names an effectful builtin (IO/FS/Net/Exec/Actors/JIT/FFI).
/// Dispatches on the first byte of `suf` so pure builtins reject in 1-4 prefix checks.
// local
[[nodiscard]] bool xav_amir_effectful_builtin_suffix_p(std::string suf) {
  if (al_len(suf) == int64_t{0}) {
    return false;
  } else {
    const auto xar_case_k = al_at_c<0>(suf);
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{97}:
        {
          return al_string_eq_at(suf, int64_t{0}, "append_file");
        }
        case int64_t{98}:
        {
          return al_string_eq_at(suf, int64_t{0}, "bytes_write_file");
        }
        case int64_t{99}:
        {
          return al_string_eq_at(suf, int64_t{0}, "cli_args");
        }
        case int64_t{100}:
        {
          return al_string_eq_at(suf, int64_t{0}, "demonitor");
        }
        case int64_t{101}:
        {
          return (al_string_eq_at(suf, int64_t{0}, "exit_signal") ||
            al_string_eq_at(suf, int64_t{0}, "eval") ||
            al_string_eq_at(suf, int64_t{0}, "exit"));
        }
        case int64_t{102}:
        {
          return (al_string_eq_at(suf, int64_t{0}, "fd_") ||
            al_string_eq_at(suf, int64_t{0}, "ffi_") ||
            al_string_eq_at(suf, int64_t{0}, "future") ||
            al_string_eq_at(suf, int64_t{0}, "force"));
        }
        case int64_t{103}:
        {
          return al_string_eq_at(suf, int64_t{0}, "getenv");
        }
        case int64_t{108}:
        {
          return (al_string_eq_at(suf, int64_t{0}, "link") ||
            al_string_eq_at(suf, int64_t{0}, "load") ||
            al_string_eq_at(suf, int64_t{0}, "lib_"));
        }
        case int64_t{109}:
        {
          return (al_string_eq_at(suf, int64_t{0}, "mmap_") ||
            al_string_eq_at(suf, int64_t{0}, "monitor") ||
            al_string_eq_at(suf, int64_t{0}, "monotonic_") ||
            al_string_eq_at(suf, int64_t{0}, "make_pid"));
        }
        case int64_t{110}:
        {
          return al_string_eq_at(suf, int64_t{0}, "node_");
        }
        case int64_t{112}:
        {
          return (al_string_eq_at(suf, int64_t{0}, "proc_") ||
            al_string_eq_at(suf, int64_t{0}, "print") ||
            al_string_eq_at(suf, int64_t{0}, "pid_alive") ||
            al_string_eq_at(suf, int64_t{0}, "par_run") ||
            al_string_eq_at(suf, int64_t{0}, "pmap") ||
            al_string_eq_at(suf, int64_t{0}, "pfold") ||
            al_string_eq_at(suf, int64_t{0}, "pal_"));
        }
        case int64_t{114}:
        {
          return (al_string_eq_at(suf, int64_t{0}, "read_") || al_string_eq_at(suf, int64_t{0}, "recv"));
        }
        case int64_t{115}:
        {
          return (al_string_eq_at(suf, int64_t{0}, "sys_") ||
            al_string_eq_at(suf, int64_t{0}, "shm_") ||
            al_string_eq_at(suf, int64_t{0}, "spawn") ||
            al_string_eq_at(suf, int64_t{0}, "send") ||
            al_string_eq_at(suf, int64_t{0}, "self") ||
            al_string_eq_at(suf, int64_t{0}, "sleep") ||
            al_string_eq_at(suf, int64_t{0}, "secret_slot_random") ||
            al_string_eq_at(suf, int64_t{0}, "secret_slot_from_ffi"));
        }
        case int64_t{116}:
        {
          return (al_string_eq_at(suf, int64_t{0}, "tcp_") ||
            al_string_eq_at(suf, int64_t{0}, "tcp6_") ||
            al_string_eq_at(suf, int64_t{0}, "trap_exit"));
        }
        case int64_t{117}:
        {
          return (al_string_eq_at(suf, int64_t{0}, "udp_") ||
            al_string_eq_at(suf, int64_t{0}, "unix_") ||
            al_string_eq_at(suf, int64_t{0}, "uring_") ||
            al_string_eq_at(suf, int64_t{0}, "unlink"));
        }
        case int64_t{119}:
        {
          return (al_string_eq_at(suf, int64_t{0}, "write_") || al_string_eq_at(suf, int64_t{0}, "wall_"));
        }
        case int64_t{120}:
        {
          return (al_string_eq_at(suf, int64_t{0}, "xa_jit_") || al_string_eq_at(suf, int64_t{0}, "xa_try"));
        }
        default: break;
      }
    }
    return false;
  }
}

/// Tier B fast path for an `rt_*` string already cleared by Tier A (`xav-amir-rt-callable-fast-p`).
// local
[[nodiscard]] bool xav_amir_rt_strict_unpriv_fast_p(std::string lbl) {
  if (al_string_eq_at(lbl, int64_t{0}, "rt_b_")) {
    return (!(xav_amir_effectful_builtin_suffix_p(al_sub(lbl, int64_t{5}, al_len(lbl)))));
  } else if (al_string_eq_at(lbl, int64_t{0}, "rt_ffi_")) {
    return false;
  } else if (al_string_eq_at(lbl, int64_t{0}, "rt_fbip_ffi_")) {
    return false;
  } else if (al_string_eq_at(lbl, int64_t{0}, "rt_acr_")) {
    return false;
  } else {
    return true;
  }
}

/// Tier B (`--strict-unpriv`): true when `lbl` is permitted in capability-free pure unprivileged MIR.
/// Rejects all `rt_ffi_*`, `rt_fbip_ffi_*`, `rt_acr_*`, and effectful `rt_b_*` entrypoints.
[[nodiscard]] bool xav_amir_rt_strict_unpriv_p(auto lbl) {
  if (!xav_amir_rt_callable_p(lbl)) {
    return false;
  } else if (!al_is_str(lbl)) {
    return false;
  } else if (!(al_string_eq_at(lbl, int64_t{0}, "rt_"))) {
    return true;
  } else {
    return xav_amir_rt_strict_unpriv_fast_p(al_narrow<std::string>(lbl));
  }
}

/// Tier B (`--strict-unpriv`): true when static builtin closure `lbl` (`rt_clo_*`) is pure and may be materialized.
[[nodiscard]] bool xav_amir_clo_strict_unpriv_p(auto lbl) {
  if (!al_is_str(lbl)) {
    return true;
  } else if (al_string_eq_at(lbl, int64_t{0}, "rt_acr_clo_")) {
    return false;
  } else if (!(al_string_eq_at(lbl, int64_t{0}, "rt_clo_"))) {
    return true;
  } else {
    return (!(xav_amir_effectful_builtin_suffix_p(al_sub(lbl, int64_t{7}, al_len(lbl)))));
  }
}

/// Tier B (`--strict-unpriv`): true when `lbl` names an unverified cross-unit symbol: a label outside `rt_*` and
/// outside this dump's function entries that carries an XAO object prefix, a cross-unit `xfn_`/`xfn:` entry, or a
/// bare exported closure `xclo:<name>` whose `xfn:<name>` this dump does not define.
[[nodiscard]] bool xav_amir_strict_cross_unit_lbl_p(auto lbl, XaiStrSet fn_entries) {
  if (!al_is_str(lbl)) {
    return false;
  } else if (al_string_eq_at(lbl, int64_t{0}, "rt_")) {
    return false;
  } else if (al_has(fn_entries, lbl)) {
    return false;
  } else if (xav_amir_objpfx_len(lbl) > int64_t{0}) {
    return true;
  } else if (al_string_eq_at(lbl, int64_t{0}, "xfn_") || al_string_eq_at(lbl, int64_t{0}, "xfn:")) {
    return true;
  } else if (al_string_eq_at(lbl, int64_t{0}, "xclo:")) {
    return (!(al_has(fn_entries, al_cat("xfn:", al_sub(lbl, int64_t{5}, al_len(lbl))))));
  } else {
    return false;
  }
}

/// True when any 8-byte aligned frame slot in `[lo, hi)` is tagged raw, uninitialized, or a dead call-clobbered spill.
// local
[[nodiscard]] bool xav_amir_staged_slots_bad_p(XaiRslotsMap rslots, int64_t lo, int64_t hi) {
  if (lo >= hi) {
    return false;
  } else if (al_truthy([&]() -> AlVal {
    const auto v = xav_rs_get(rslots, lo);
    return ((!al_is_null(v)) &&
      (!(al_eq(v, al_sym("nfx")))) &&
      (!(al_eq(v, al_sym("nfx-nil")))) &&
      (!(al_eq(v, al_sym("fx")))));
  }())) {
    return true;
  } else {
    return xav_amir_staged_slots_bad_p(rslots, al_fx_add(lo, int64_t{8}), hi);
  }
}

/// Check staged-argument frame window for `(count-reg, base-reg)`: fails closed unless `count-reg` has a proven
/// unsigned upper bound `N = ub - 1`. When `N == 0`, `base-reg` is never dereferenced; when `N > 0`, `base-reg`
/// MUST be a tracked frame pointer at an aligned offset inside both the allocated stack `[rsp+8 .. -8)` and the
/// counted GC-slot window `[rbp - 8*(nslots+1) .. rbp - 8)` whose entire footprint `[off .. off + 8*N)` holds
/// initialized tagged values and stays strictly below `-8`.
// local
[[nodiscard]] std::string xav_amir_staged_window_err(XaiAmirSt st, int64_t cnt_reg, int64_t base_reg, std::string tgt, std::string fn_name, int64_t idx) {
  const auto fpm = al_at_c<10>(st);
  const auto ubnds = al_at_c<11>(st);
  const auto um = al_at_c<12>(st);
  const auto flags = al_at_c<2>(st);
  const auto framed = xav_flag_pm(flags, int64_t{1});
  const auto has_pushi = xav_flag_pm(flags, int64_t{2});
  const auto nslots = al_at_c<1>(st);
  const auto be = al_if((al_len(fpm) == int64_t{0}), [&]() { return nullptr; }, [&]() { return al_map_get_or(fpm, base_reg, nullptr); });
  if ((um & xav_bitm(cnt_reg)) == int64_t{0}) {
    return al_cat(fn_name, "@", al_str(idx), ": staged-array count in ", xav_reg_name(cnt_reg), " has no proven upper bound for ", tgt);
  } else {
    const auto max_cnt = al_fx_sub(al_get(ubnds, cnt_reg), int64_t{1});
    if (max_cnt <= int64_t{0}) {
      return "";
    } else if (al_is_null(be) || (!al_truthy(framed)) || (!al_truthy(has_pushi)) || (!al_is_int(be))) {
      return al_cat(fn_name, "@", al_str(idx), ": staged-array base in ", xav_reg_name(base_reg), " is not a counted frame pointer for ", tgt);
    } else {
      const auto rbp_off = al_fx_add(be, int64_t{8});
      const auto gc_lo = al_fx_mul(int64_t{-8}, al_fx_add(nslots, int64_t{1}));
      const auto end_off = al_fx_add(rbp_off, al_fx_mul(int64_t{8}, max_cnt));
      if (rbp_off < al_fx_add(al_at_c<0>(st), int64_t{8})) {
        return al_cat(fn_name, "@", al_str(idx), ": staged-array base [rbp", al_str(rbp_off), "] below allocated stack rsp for ", tgt);
      } else if ((rbp_off < gc_lo) || (rbp_off >= int64_t{-8}) || (!((rbp_off & int64_t{7}) == int64_t{0}))) {
        return al_cat(fn_name, "@", al_str(idx), ": staged-array base [rbp", al_str(rbp_off), "] outside counted GC window for ", tgt);
      } else if (end_off > int64_t{-8}) {
        return al_cat(fn_name, "@", al_str(idx), ": staged-array footprint [rbp", al_str(rbp_off), " + ", al_str(al_fx_mul(int64_t{8}, max_cnt)), ") overlaps protected frame header for ", tgt);
      } else if (xav_amir_staged_slots_bad_p(al_at_c<6>(st), rbp_off, end_off)) {
        return al_cat(fn_name, "@", al_str(idx), ": staged-array footprint [rbp", al_str(rbp_off), "..", al_str(end_off), ") contains raw/uninit slot for ", tgt);
      } else {
        return "";
      }
    }
  }
}

/// Check one SysV/closure argument register `r` at a call/jmp to `tgt` (or indirect when `tgt` is nil).
// local
[[nodiscard]] std::string xav_amir_check_arg_reg(int64_t r, XaiFpMap fpm, int64_t dm, auto tgt, int64_t allow_frame_r, int64_t allow_elbl_r, int64_t allow_tc_r, std::string fn_name, int64_t idx) {
  const auto bit = xav_bitm(r);
  if ((!(r == allow_tc_r)) && al_has(fpm, al_fx_add(r, int64_t{16}))) {
    return al_cat(fn_name, "@", al_str(idx), ": thread-context pointer passed in ", xav_reg_name(r), " to ", al_if(al_is_null(tgt), [&]() { return "<indirect>"; }, [&]() { return al_str(tgt); }));
  } else if (!((al_map_get_or(fpm, int64_t{36}, int64_t{0}) & bit) == int64_t{0})) {
    return al_cat(fn_name, "@", al_str(idx), ": local code label passed in ", xav_reg_name(r), " to ", al_if(al_is_null(tgt), [&]() { return "<indirect>"; }, [&]() { return al_str(tgt); }));
  } else if ((!(r == allow_elbl_r)) &&
    (!((al_map_get_or(fpm, int64_t{37}, int64_t{0}) & bit) == int64_t{0}))) {
    return al_cat(fn_name, "@", al_str(idx), ": rip-relative label address passed in ", xav_reg_name(r), " to ", al_if(al_is_null(tgt), [&]() { return "<indirect>"; }, [&]() { return al_str(tgt); }));
  } else if ((!(r == allow_frame_r)) && al_has(fpm, r)) {
    return al_cat(fn_name, "@", al_str(idx), ": frame pointer passed in ", xav_reg_name(r), " to ", al_if(al_is_null(tgt), [&]() { return "<indirect>"; }, [&]() { return al_str(tgt); }));
  } else if ((!((dm & bit) == int64_t{0})) && xav_amir_clob_arg_checked_p(tgt, r)) {
    return al_cat(fn_name, "@", al_str(idx), ": call-clobbered register passed in ", xav_reg_name(r), " to ", al_str(tgt));
  } else {
    return "";
  }
}

/// True when a call-clobbered dead register (state slot 13) in `r` must be rejected at a transfer to `tgt`: every
/// direct target but an indirect one (`nil`, whose arity is unknown), the published multi-value return registers
/// (checked through the slot-13 publication bad flag instead), r10 of rt_call_clo (an output there) and the
/// forwarded argument registers of rt_tail_guard (checked against the tail callee, xav-amir-tg-clob-err).
// local
[[nodiscard]] bool xav_amir_clob_arg_checked_p(auto tgt, int64_t r) {
  if (al_is_null(tgt)) {
    return false;
  } else if (al_equal(tgt, "<mv-return>")) {
    return false;
  } else if (al_equal(tgt, "rt_call_clo")) {
    return (!(r == int64_t{10}));
  } else if (al_equal(tgt, "rt_tail_guard")) {
    return (r == int64_t{11});
  } else {
    return true;
  }
}

/// Check every GPR set in `mask` (ascending register order) at a transfer to `tgt` with xav-amir-check-arg-reg.
[[nodiscard]] std::string xav_amir_check_mask_regs(int64_t mask, int64_t r, XaiFpMap fpm, int64_t dm, auto tgt, int64_t allow_frame_r, int64_t allow_elbl_r, int64_t allow_tc_r, std::string fn_name, int64_t idx) {
  if ((mask == int64_t{0}) || (r >= int64_t{16})) {
    return "";
  } else if ((mask & int64_t{1}) == int64_t{0}) {
    return xav_amir_check_mask_regs(
      al_shr(mask, int64_t{1}),
      al_fx_add(r, int64_t{1}),
      fpm,
      dm,
      tgt,
      allow_frame_r,
      allow_elbl_r,
      allow_tc_r,
      fn_name,
      idx
    );
  } else {
    const auto e = xav_amir_check_arg_reg(
      r,
      fpm,
      dm,
      tgt,
      allow_frame_r,
      allow_elbl_r,
      allow_tc_r,
      fn_name,
      idx
    );
    if (!(al_equal(e, ""))) {
      return e;
    } else {
      return xav_amir_check_mask_regs(
        al_shr(mask, int64_t{1}),
        al_fx_add(r, int64_t{1}),
        fpm,
        dm,
        tgt,
        allow_frame_r,
        allow_elbl_r,
        allow_tc_r,
        fn_name,
        idx
      );
    }
  }
}

/// Check the first `n` SysV GPR argument registers (`rdi, rsi, rdx, rcx, r8, r9`) in exact order with zero list allocation.
// local
[[nodiscard]] std::string xav_amir_check_sysv_n(int64_t n, XaiFpMap fpm, int64_t dm, auto tgt, int64_t allow_frame_r, int64_t allow_elbl_r, int64_t allow_tc_r, std::string fn_name, int64_t idx) {
  if (n <= int64_t{0}) {
    return "";
  } else {
    const auto e1 = xav_amir_check_arg_reg(
      int64_t{7},
      fpm,
      dm,
      tgt,
      allow_frame_r,
      allow_elbl_r,
      allow_tc_r,
      fn_name,
      idx
    );
    if ((!(al_equal(e1, ""))) || (n <= int64_t{1})) {
      return e1;
    } else {
      const auto e2 = xav_amir_check_arg_reg(
        int64_t{6},
        fpm,
        dm,
        tgt,
        allow_frame_r,
        allow_elbl_r,
        allow_tc_r,
        fn_name,
        idx
      );
      if ((!(al_equal(e2, ""))) || (n <= int64_t{2})) {
        return e2;
      } else {
        const auto e3 = xav_amir_check_arg_reg(
          int64_t{2},
          fpm,
          dm,
          tgt,
          allow_frame_r,
          allow_elbl_r,
          allow_tc_r,
          fn_name,
          idx
        );
        if ((!(al_equal(e3, ""))) || (n <= int64_t{3})) {
          return e3;
        } else {
          const auto e4 = xav_amir_check_arg_reg(
            int64_t{1},
            fpm,
            dm,
            tgt,
            allow_frame_r,
            allow_elbl_r,
            allow_tc_r,
            fn_name,
            idx
          );
          if ((!(al_equal(e4, ""))) || (n <= int64_t{4})) {
            return e4;
          } else {
            const auto e5 = xav_amir_check_arg_reg(
              int64_t{8},
              fpm,
              dm,
              tgt,
              allow_frame_r,
              allow_elbl_r,
              allow_tc_r,
              fn_name,
              idx
            );
            if ((!(al_equal(e5, ""))) || (n <= int64_t{5})) {
              return e5;
            } else {
              return xav_amir_check_arg_reg(
                int64_t{9},
                fpm,
                dm,
                tgt,
                allow_frame_r,
                allow_elbl_r,
                allow_tc_r,
                fn_name,
                idx
              );
            }
          }
        }
      }
    }
  }
}

/// Check closure-call argument registers `(7, 6, 2, 10)` in exact order with zero list allocation.
// local
[[nodiscard]] std::string xav_amir_check_clo_regs(XaiFpMap fpm, int64_t dm, auto tgt, int64_t allow_frame_r, std::string fn_name, int64_t idx) {
  const auto e = xav_amir_check_sysv_n(
    int64_t{3},
    fpm,
    dm,
    tgt,
    allow_frame_r,
    int64_t{-1},
    int64_t{-1},
    fn_name,
    idx
  );
  if (!(al_equal(e, ""))) {
    return e;
  } else {
    return xav_amir_check_arg_reg(
      int64_t{10},
      fpm,
      dm,
      tgt,
      allow_frame_r,
      int64_t{-1},
      int64_t{-1},
      fn_name,
      idx
    );
  }
}

/// Check `rt_tail_guard` argument registers `(7, 6, 2, 1, 8, 9, 10, 0, 11)` in exact order with zero list allocation.
// local
[[nodiscard]] std::string xav_amir_check_tg_regs(XaiFpMap fpm, int64_t dm, auto tgt, std::string fn_name, int64_t idx) {
  const auto e = xav_amir_check_sysv_n(
    int64_t{6},
    fpm,
    dm,
    tgt,
    int64_t{-1},
    int64_t{11},
    int64_t{-1},
    fn_name,
    idx
  );
  if (!(al_equal(e, ""))) {
    return e;
  } else {
    const auto e7 = xav_amir_check_arg_reg(
      int64_t{10},
      fpm,
      dm,
      tgt,
      int64_t{-1},
      int64_t{11},
      int64_t{-1},
      fn_name,
      idx
    );
    if (!(al_equal(e7, ""))) {
      return e7;
    } else {
      const auto e8 = xav_amir_check_arg_reg(
        int64_t{0},
        fpm,
        dm,
        tgt,
        int64_t{-1},
        int64_t{11},
        int64_t{-1},
        fn_name,
        idx
      );
      if (!(al_equal(e8, ""))) {
        return e8;
      } else {
        return xav_amir_check_arg_reg(
          int64_t{11},
          fpm,
          dm,
          tgt,
          int64_t{-1},
          int64_t{11},
          int64_t{-1},
          fn_name,
          idx
        );
      }
    }
  }
}

/// Exact fixed arity for `rt_b_*` helpers (low char buckets 'a'..'i', mirroring `xa-be-x64-rt-fixed-arity-b-lo`).
// local
[[nodiscard]] int64_t xav_amir_rt_arity_b_lo(std::string nm, int64_t c5) {
  const auto xar_case_k = c5;
  switch (al_int(xar_case_k)) {
    case int64_t{97}:
    {
      if (al_equal(nm, "rt_b_assoc")) {
        return int64_t{2};
      } else if (al_equal(nm, "rt_b_append_file")) {
        return int64_t{2};
      } else if (al_equal(nm, "rt_b_at")) {
        return int64_t{2};
      } else if (al_equal(nm, "rt_b_adler32_combine")) {
        return int64_t{3};
      } else if (al_equal(nm, "rt_b_adler32_update")) {
        return int64_t{4};
      } else {
        return int64_t{-1};
      }
    }
    case int64_t{98}:
    {
      if (al_equal(nm, "rt_b_bytes_byte") ||
        al_equal(nm, "rt_b_bytes_u32") ||
        al_equal(nm, "rt_b_bytes_u64") ||
        al_equal(nm, "rt_b_bytes_concat") ||
        al_equal(nm, "rt_b_bits_to_f64") ||
        al_equal(nm, "rt_b_bytes_ascii_upcase") ||
        al_equal(nm, "rt_b_bytes_ascii_downcase") ||
        al_equal(nm, "rt_b_bytes_keccak_f1600") ||
        al_equal(nm, "rt_b_bytes_sha512") ||
        al_equal(nm, "rt_b_bytes_sha384") ||
        al_equal(nm, "rt_b_bytes_sha1") ||
        al_equal(nm, "rt_b_bytes_hmac_sha256_init") ||
        al_equal(nm, "rt_b_bytes_sha256_midstate") ||
        al_equal(nm, "rt_b_bytes_keccak_f1600_4x")) {
        return int64_t{1};
      } else if (al_equal(nm, "rt_b_bytes_u32_at") ||
        al_equal(nm, "rt_b_bytes_u64_at") ||
        al_equal(nm, "rt_b_bytes_i64_at") ||
        al_equal(nm, "rt_b_bytes_u16_at") ||
        al_equal(nm, "rt_b_bytes_u56_at") ||
        al_equal(nm, "rt_b_bytes_u16be_at") ||
        al_equal(nm, "rt_b_bytes_u32be_at") ||
        al_equal(nm, "rt_b_bytes_f64_at") ||
        al_equal(nm, "rt_b_bytes_f32_at") ||
        al_equal(nm, "rt_b_bytes_f64be_at") ||
        al_equal(nm, "rt_b_bytes_skip_ws") ||
        al_equal(nm, "rt_b_bytes_find_non_ascii") ||
        al_equal(nm, "rt_b_bytes_scan_atom") ||
        al_equal(nm, "rt_b_bytes_find_html_special") ||
        al_equal(nm, "rt_b_bytes_aes128_ecb_block") ||
        al_equal(nm, "rt_b_bytes_aes256_ecb_block") ||
        al_equal(nm, "rt_b_bytes_aes128_ecb_decrypt_block") ||
        al_equal(nm, "rt_b_bytes_aes256_ecb_decrypt_block") ||
        al_equal(nm, "rt_b_bytes_hmac_sha1") ||
        al_equal(nm, "rt_b_bytes_hmac_sha256_mac")) {
        return int64_t{2};
      } else if (al_equal(nm, "rt_b_bytes_patch_u32") ||
        al_equal(nm, "rt_b_bytes_write_file") ||
        al_equal(nm, "rt_b_bytes_find_byte") ||
        al_equal(nm, "rt_b_bytes_find_json_special") ||
        al_equal(nm, "rt_b_bytes_skip_json_ws") ||
        al_equal(nm, "rt_b_bytes_from_tvec") ||
        al_equal(nm, "rt_b_bytes_to_i64_vec") ||
        al_equal(nm, "rt_b_bytes_to_f64_vec") ||
        al_equal(nm, "rt_b_bytes_to_i32_vec") ||
        al_equal(nm, "rt_b_bytes_to_f32_vec") ||
        al_equal(nm, "rt_b_bytes_crc32c") ||
        al_equal(nm, "rt_b_bytes_keccak_absorb") ||
        al_equal(nm, "rt_b_bytes_blake2b") ||
        al_equal(nm, "rt_b_bytes_aes128_cbc_mac") ||
        al_equal(nm, "rt_b_bytes_aes128_ctr32be") ||
        al_equal(nm, "rt_b_bytes_modexp_ct")) {
        return int64_t{3};
      } else if (al_equal(nm, "rt_b_bytes_find_byte_in") ||
        al_equal(nm, "rt_b_bytes_xxh32") ||
        al_equal(nm, "rt_b_bytes_xxh64") ||
        al_equal(nm, "rt_b_bytes_xxh64_low") ||
        al_equal(nm, "rt_b_bytes_aes128_gcm_seal") ||
        al_equal(nm, "rt_b_bytes_aes128_gcm_open") ||
        al_equal(nm, "rt_b_bytes_aes256_gcm_seal") ||
        al_equal(nm, "rt_b_bytes_aes256_gcm_open") ||
        al_equal(nm, "rt_b_bytes_aes128_gcm_seal_iv") ||
        al_equal(nm, "rt_b_bytes_aes128_gcm_open_iv") ||
        al_equal(nm, "rt_b_bytes_aes256_gcm_seal_iv") ||
        al_equal(nm, "rt_b_bytes_aes256_gcm_open_iv") ||
        al_equal(nm, "rt_b_bytes_chacha20_poly1305_seal") ||
        al_equal(nm, "rt_b_bytes_chacha20_poly1305_open") ||
        al_equal(nm, "rt_b_bytes_aes256_gcm_siv_seal") ||
        al_equal(nm, "rt_b_bytes_aes256_gcm_siv_open") ||
        al_equal(nm, "rt_b_bytes_keccak_sponge") ||
        al_equal(nm, "rt_b_bytes_keccak_xof4x") ||
        al_equal(nm, "rt_b_bytes_sha256_slice")) {
        return int64_t{4};
      } else if (al_equal(nm, "rt_b_bytes_blake2b_param") ||
        al_equal(nm, "rt_b_bytes_sha256_from_midstate")) {
        return int64_t{5};
      } else {
        return int64_t{-1};
      }
    }
    case int64_t{99}:
    {
      if (al_equal(nm, "rt_b_cons")) {
        return int64_t{2};
      } else if (al_equal(nm, "rt_b_char_code_at")) {
        return int64_t{2};
      } else if (al_equal(nm, "rt_b_cli_args")) {
        return int64_t{0};
      } else if (al_equal(nm, "rt_b_car") ||
        al_equal(nm, "rt_b_cdr") ||
        al_equal(nm, "rt_b_cadr") ||
        al_equal(nm, "rt_b_cddr") ||
        al_equal(nm, "rt_b_caar") ||
        al_equal(nm, "rt_b_cdar") ||
        al_equal(nm, "rt_b_char_code")) {
        return int64_t{1};
      } else if (al_equal(nm, "rt_b_crc32c_str") ||
        al_equal(nm, "rt_b_crc32c_u8_vec") ||
        al_equal(nm, "rt_b_crc32_ieee_str") ||
        al_equal(nm, "rt_b_crc32_ieee_u8_vec")) {
        return int64_t{4};
      } else {
        return int64_t{-1};
      }
    }
    case int64_t{101}:
    {
      if (al_equal(nm, "rt_b_eq") || al_equal(nm, "rt_b_equal") || al_equal(nm, "rt_b_elt")) {
        return int64_t{2};
      } else if (al_equal(nm, "rt_b_ext_bytes_f32_beam_search")) {
        return int64_t{4};
      } else if (al_equal(nm, "rt_b_ext_bytes_f32_certify_slab")) {
        return int64_t{5};
      } else if (al_equal(nm, "rt_b_ext_bytes_f32_dot_batch")) {
        return int64_t{6};
      } else {
        return int64_t{-1};
      }
    }
    case int64_t{102}:
    {
      if (al_equal(nm, "rt_b_functionp") ||
        al_equal(nm, "rt_b_futurep") ||
        al_equal(nm, "rt_b_fixnump") ||
        al_equal(nm, "rt_b_f64p") ||
        al_equal(nm, "rt_b_f64_vecp") ||
        al_equal(nm, "rt_b_f32_vecp") ||
        al_equal(nm, "rt_b_f64") ||
        al_equal(nm, "rt_b_f64_i64") ||
        al_equal(nm, "rt_b_f64_to_int") ||
        al_equal(nm, "rt_b_f64_to_str") ||
        al_equal(nm, "rt_b_f64_sqrt") ||
        al_equal(nm, "rt_b_f64_floor") ||
        al_equal(nm, "rt_b_f64_ceil") ||
        al_equal(nm, "rt_b_f64_trunc") ||
        al_equal(nm, "rt_b_format_sexp") ||
        al_equal(nm, "rt_b_format_program") ||
        al_equal(nm, "rt_b_force") ||
        al_equal(nm, "rt_b_future") ||
        al_equal(nm, "rt_b_f64_vec_from_list") ||
        al_equal(nm, "rt_b_f64_vec_len") ||
        al_equal(nm, "rt_b_f64_vec_sum") ||
        al_equal(nm, "rt_b_f64_vec_sum_u") ||
        al_equal(nm, "rt_b_f32_vec_from_list") ||
        al_equal(nm, "rt_b_f32_vec_len") ||
        al_equal(nm, "rt_b_f32_vec_sum") ||
        al_equal(nm, "rt_b_f64_to_bits") ||
        al_equal(nm, "rt_b_f64_vec_scale_u") ||
        al_equal(nm, "rt_b_f16_bits_to_f32") ||
        al_equal(nm, "rt_b_f32_to_f16_bits")) {
        return int64_t{1};
      } else if (al_equal(nm, "rt_b_f64_vec_axpy") ||
        al_equal(nm, "rt_b_f64_vec_set") ||
        al_equal(nm, "rt_b_f32_vec_set") ||
        al_equal(nm, "rt_b_f64_beam_sort") ||
        al_equal(nm, "rt_b_f64_vec_dot_sel") ||
        al_equal(nm, "rt_b_f64_vec_mul_add1") ||
        al_equal(nm, "rt_b_f64_fma") ||
        al_equal(nm, "rt_b_f32_fma")) {
        return int64_t{3};
      } else if (al_truthy(xav_str_starts_with_p(nm, "rt_b_fd_"))) {
        return xav_amir_rt_arity_fd(nm);
      } else if (al_equal(nm, "rt_b_f64_beam_reset") || al_equal(nm, "rt_b_f64_vec_mask_dot")) {
        return int64_t{4};
      } else if (al_equal(nm, "rt_b_f64_vec_filter_sel") ||
        al_equal(nm, "rt_b_f64_vec_scatter_add") ||
        al_equal(nm, "rt_b_f32_vec_dot_at")) {
        return int64_t{5};
      } else if (al_equal(nm, "rt_b_f64_beam_merge") ||
        al_equal(nm, "rt_b_f64_vec_mask_filter") ||
        al_equal(nm, "rt_b_f64_vec_scatter_add2") ||
        al_equal(nm, "rt_b_f32_beam_search") ||
        al_equal(nm, "rt_b_f32_beam_step") ||
        al_equal(nm, "rt_b_f32_vec_dot_batch") ||
        al_equal(nm, "rt_b_f32_vec_dot_rows") ||
        al_equal(nm, "rt_b_f32_vec_rng_select")) {
        return int64_t{6};
      } else if (al_truthy(xav_str_starts_with_p(nm, "rt_b_fx")) ||
        al_truthy(xav_str_starts_with_p(nm, "rt_b_f64_")) ||
        al_truthy(xav_str_starts_with_p(nm, "rt_b_f32_"))) {
        return int64_t{2};
      } else {
        return int64_t{-1};
      }
    }
    case int64_t{103}:
    {
      if (al_equal(nm, "rt_b_gt") || al_equal(nm, "rt_b_ge") || al_equal(nm, "rt_b_get")) {
        return int64_t{2};
      } else {
        return int64_t{-1};
      }
    }
    case int64_t{104}:
    {
      if (al_equal(nm, "rt_b_hmac_sha256") || al_equal(nm, "rt_b_has")) {
        return int64_t{2};
      } else {
        return int64_t{-1};
      }
    }
    case int64_t{105}:
    {
      if (al_equal(nm, "rt_b_int") ||
        al_equal(nm, "rt_b_i64_vecp") ||
        al_equal(nm, "rt_b_i32_vecp") ||
        al_equal(nm, "rt_b_i64_bit_raw") ||
        al_equal(nm, "rt_b_i64_popcnt") ||
        al_equal(nm, "rt_b_i64_ctz") ||
        al_equal(nm, "rt_b_i64_clz") ||
        al_equal(nm, "rt_b_i64_vec_from_list") ||
        al_equal(nm, "rt_b_i64_vec_len") ||
        al_equal(nm, "rt_b_i64_vec_sum") ||
        al_equal(nm, "rt_b_i32_vec_from_list") ||
        al_equal(nm, "rt_b_i32_vec_len") ||
        al_equal(nm, "rt_b_i32_vec_sum")) {
        return int64_t{1};
      } else if (al_equal(nm, "rt_b_i64_vec_set") || al_equal(nm, "rt_b_i32_vec_set")) {
        return int64_t{3};
      } else if (al_equal(nm, "rt_b_i32_vec_filter_sel") ||
        al_equal(nm, "rt_b_i32_vec_hist") ||
        al_equal(nm, "rt_b_i64_vec_radix_part8") ||
        al_equal(nm, "rt_b_i64_vec_hash_sum") ||
        al_equal(nm, "rt_b_i64_vec_ntt") ||
        al_equal(nm, "rt_b_i64_vec_pqmul") ||
        al_equal(nm, "rt_b_i64_vec_ecc")) {
        return int64_t{4};
      } else if (al_equal(nm, "rt_b_i32_vec_mask_range") || al_equal(nm, "rt_b_i32_vec_filter_range")) {
        return int64_t{5};
      } else if (al_equal(nm, "rt_b_i32_vec_pack_cond") || al_equal(nm, "rt_b_i32_vec_argon2_fill_block")) {
        return int64_t{6};
      } else if (al_truthy(xav_str_starts_with_p(nm, "rt_b_i64_vec_")) ||
        al_truthy(xav_str_starts_with_p(nm, "rt_b_i32_vec_"))) {
        return int64_t{2};
      } else {
        return int64_t{-1};
      }
    }
    default: {
      return int64_t{-1};
    }
  }
}

/// Exact SysV GPR arity (or -1) of the `rt_b_fd_*` file-descriptor and mmap helpers (`src/xa_air_rt_w1_fd.aln`,
/// `src/xa_air_rt_w1_uring.aln`), so a call reads exactly its argument registers rather than all six.
// local
[[nodiscard]] int64_t xav_amir_rt_arity_fd(std::string nm) {
  if (al_equal(nm, "rt_b_fd_close") ||
    al_equal(nm, "rt_b_fd_size") ||
    al_equal(nm, "rt_b_fd_fdatasync") ||
    al_equal(nm, "rt_b_fd_fsync_dir") ||
    al_equal(nm, "rt_b_fd_munmap") ||
    al_equal(nm, "rt_b_fd_mmap_len")) {
    return int64_t{1};
  } else if (al_equal(nm, "rt_b_fd_write_append") ||
    al_equal(nm, "rt_b_fd_ftruncate") ||
    al_equal(nm, "rt_b_fd_flock") ||
    al_equal(nm, "rt_b_fd_mmap_read_i64")) {
    return int64_t{2};
  } else if (al_equal(nm, "rt_b_fd_open") ||
    al_equal(nm, "rt_b_fd_pread") ||
    al_equal(nm, "rt_b_fd_pwrite") ||
    al_equal(nm, "rt_b_fd_pread_u8") ||
    al_equal(nm, "rt_b_fd_fallocate") ||
    al_equal(nm, "rt_b_fd_fallocate_keep_size") ||
    al_equal(nm, "rt_b_fd_mmap_ro") ||
    al_equal(nm, "rt_b_fd_mmap_read_u8") ||
    al_equal(nm, "rt_b_fd_mmap_read_i64_vec") ||
    al_equal(nm, "rt_b_fd_mmap_read_f64_vec") ||
    al_equal(nm, "rt_b_fd_mmap_read_i32_vec") ||
    al_equal(nm, "rt_b_fd_mmap_read_f32_vec")) {
    return int64_t{3};
  } else if (al_equal(nm, "rt_b_fd_pwrite_u8")) {
    return int64_t{5};
  } else {
    return int64_t{-1};
  }
}

/// Exact fixed arity for `rt_b_*` helpers (high char buckets 'l'..'x', mirroring `xa-be-x64-rt-fixed-arity-b-hi`).
// local
[[nodiscard]] int64_t xav_amir_rt_arity_b_hi(std::string nm, int64_t c5) {
  const auto xar_case_k = c5;
  switch (al_int(xar_case_k)) {
    case int64_t{108}:
    {
      if (al_equal(nm, "rt_b_len") ||
        al_equal(nm, "rt_b_length") ||
        al_equal(nm, "rt_b_list_to_vec")) {
        return int64_t{1};
      } else if (al_equal(nm, "rt_b_lt") || al_equal(nm, "rt_b_le")) {
        return int64_t{2};
      } else {
        return int64_t{-1};
      }
    }
    case int64_t{109}:
    {
      if (al_equal(nm, "rt_b_make_map")) {
        return int64_t{0};
      } else if (al_equal(nm, "rt_b_monotonic_ns")) {
        return int64_t{0};
      } else if (al_equal(nm, "rt_b_map_put") ||
        al_equal(nm, "rt_b_map_fold") ||
        al_equal(nm, "rt_b_map_get_id_sub") ||
        al_equal(nm, "rt_b_map_get_str_sub")) {
        return int64_t{3};
      } else if (al_equal(nm, "rt_b_mapp") ||
        al_equal(nm, "rt_b_map_len") ||
        al_equal(nm, "rt_b_map_keys") ||
        al_equal(nm, "rt_b_map_from_pairs") ||
        al_equal(nm, "rt_b_mmap_file") ||
        al_equal(nm, "rt_b_monitor")) {
        return int64_t{1};
      } else if (al_equal(nm, "rt_b_map_get") ||
        al_equal(nm, "rt_b_map_has") ||
        al_equal(nm, "rt_b_map_del") ||
        al_equal(nm, "rt_b_map_get_raw") ||
        al_equal(nm, "rt_b_map_has_raw") ||
        al_equal(nm, "rt_b_map_get_sym_raw") ||
        al_equal(nm, "rt_b_map_has_sym_raw") ||
        al_equal(nm, "rt_b_map_merge") ||
        al_equal(nm, "rt_b_member") ||
        al_equal(nm, "rt_b_make_pid")) {
        return int64_t{2};
      } else {
        return int64_t{-1};
      }
    }
    case int64_t{110}:
    {
      if (al_equal(nm, "rt_b_nth")) {
        return int64_t{2};
      } else if (al_equal(nm, "rt_b_null") ||
        al_equal(nm, "rt_b_not") ||
        al_equal(nm, "rt_b_numberp") ||
        al_equal(nm, "rt_b_number_to_string")) {
        return int64_t{1};
      } else if (al_equal(nm, "rt_b_num_eq") || al_equal(nm, "rt_b_node_listen")) {
        return int64_t{2};
      } else if (al_equal(nm, "rt_b_node_connect")) {
        return int64_t{3};
      } else {
        return int64_t{-1};
      }
    }
    case int64_t{112}:
    {
      if (al_equal(nm, "rt_b_pvec_new")) {
        return int64_t{0};
      } else if (al_equal(nm, "rt_b_put")) {
        return int64_t{3};
      } else if (al_equal(nm, "rt_b_pfold")) {
        return int64_t{4};
      } else if (al_equal(nm, "rt_b_pairp") ||
        al_equal(nm, "rt_b_pidp") ||
        al_equal(nm, "rt_b_parse_lisp") ||
        al_equal(nm, "rt_b_par_run") ||
        al_equal(nm, "rt_b_print_str") ||
        al_equal(nm, "rt_b_print_err_str") ||
        al_equal(nm, "rt_b_proc_spawn") ||
        al_equal(nm, "rt_b_proc_read_line") ||
        al_equal(nm, "rt_b_proc_wait") ||
        al_equal(nm, "rt_b_pvecp") ||
        al_equal(nm, "rt_b_pvec_len")) {
        return int64_t{1};
      } else if (al_equal(nm, "rt_b_pmap") ||
        al_equal(nm, "rt_b_pmap_vec") ||
        al_equal(nm, "rt_b_proc_write") ||
        al_equal(nm, "rt_b_pvec_ref") ||
        al_equal(nm, "rt_b_pvec_push")) {
        return int64_t{2};
      } else {
        return int64_t{-1};
      }
    }
    case int64_t{114}:
    {
      if (al_equal(nm, "rt_b_read_line") ||
        al_equal(nm, "rt_b_recv") ||
        al_equal(nm, "rt_b_recv_stash_take")) {
        return int64_t{0};
      } else if (al_equal(nm, "rt_b_reverse") ||
        al_equal(nm, "rt_b_read_file") ||
        al_equal(nm, "rt_b_recv_timeout") ||
        al_equal(nm, "rt_b_recv_deadline") ||
        al_equal(nm, "rt_b_recv_mbox_raw") ||
        al_equal(nm, "rt_b_recv_stash_put")) {
        return int64_t{1};
      } else {
        return int64_t{-1};
      }
    }
    case int64_t{115}:
    {
      if (al_equal(nm, "rt_b_sys_argv") ||
        al_equal(nm, "rt_b_sys_time_ns") ||
        al_equal(nm, "rt_b_sys_wall_seconds") ||
        al_equal(nm, "rt_b_sys_getcwd") ||
        al_equal(nm, "rt_b_self")) {
        return int64_t{0};
      } else if (al_equal(nm, "rt_b_secret_slot_aead_seal_into") ||
        al_equal(nm, "rt_b_secret_slot_aead_open_into") ||
        al_equal(nm, "rt_b_secret_slot_quic_1rtt_seal_into") ||
        al_equal(nm, "rt_b_secret_slot_quic_1rtt_open_into")) {
        return int64_t{6};
      } else if (al_equal(nm, "rt_b_secret_slot_aead_seal") ||
        al_equal(nm, "rt_b_secret_slot_aead_open") ||
        al_equal(nm, "rt_b_secret_slot_tls13_seal")) {
        return int64_t{5};
      } else if (al_equal(nm, "rt_b_sys_fd_write_bytes") ||
        al_equal(nm, "rt_b_secret_slot_hkdf_expand") ||
        al_equal(nm, "rt_b_secret_slot_tls13_open")) {
        return int64_t{4};
      } else if (al_equal(nm, "rt_b_strbuf_push_slice")) {
        return int64_t{4};
      } else if (al_equal(nm, "rt_b_substring") ||
        al_equal(nm, "rt_b_string_eq_at") ||
        al_equal(nm, "rt_b_string_find") ||
        al_equal(nm, "rt_b_slice") ||
        al_equal(nm, "rt_b_shm_ring_call") ||
        al_equal(nm, "rt_b_sys_fd_read_ptr") ||
        al_equal(nm, "rt_b_sys_fd_read_exact_ptr") ||
        al_equal(nm, "rt_b_sys_fd_write_ptr") ||
        al_equal(nm, "rt_b_strbuf_push_backref") ||
        al_equal(nm, "rt_b_secret_slot_hmac_into") ||
        al_equal(nm, "rt_b_secret_slot_hkdf_iv12") ||
        al_equal(nm, "rt_b_secret_slot_slice")) {
        return int64_t{3};
      } else if (al_equal(nm, "rt_b_string_ref") ||
        al_equal(nm, "rt_b_string_join") ||
        al_equal(nm, "rt_b_spawn") ||
        al_equal(nm, "rt_b_send") ||
        al_equal(nm, "rt_b_sys_rename") ||
        al_equal(nm, "rt_b_sys_exec") ||
        al_equal(nm, "rt_b_sys_fd_read_bytes") ||
        al_equal(nm, "rt_b_slice_ref") ||
        al_equal(nm, "rt_b_slice_eq") ||
        al_equal(nm, "rt_b_secret_slot_aes128_ecb") ||
        al_equal(nm, "rt_b_secret_slot_ct_eq") ||
        al_equal(nm, "rt_b_secret_slot_concat") ||
        al_equal(nm, "rt_b_secret_slot_from_ffi") ||
        al_truthy(xav_str_starts_with_p(nm, "rt_b_strbuf_push_"))) {
        return int64_t{2};
      } else if (al_equal(nm, "rt_b_symbolp") ||
        al_equal(nm, "rt_b_stringp") ||
        al_equal(nm, "rt_b_slicep") ||
        al_equal(nm, "rt_b_strbufp") ||
        al_equal(nm, "rt_b_string_length") ||
        al_equal(nm, "rt_b_slice_len") ||
        al_equal(nm, "rt_b_str") ||
        al_equal(nm, "rt_b_sym") ||
        al_equal(nm, "rt_b_string_downcase") ||
        al_equal(nm, "rt_b_string_to_symbol") ||
        al_equal(nm, "rt_b_symbol_to_string") ||
        al_equal(nm, "rt_b_string_to_number") ||
        al_equal(nm, "rt_b_sha256") ||
        al_equal(nm, "rt_b_sys_stat") ||
        al_equal(nm, "rt_b_sys_lstat") ||
        al_equal(nm, "rt_b_sys_readlink") ||
        al_equal(nm, "rt_b_sys_mkdir") ||
        al_equal(nm, "rt_b_sys_unlink") ||
        al_equal(nm, "rt_b_sys_readdir") ||
        al_equal(nm, "rt_b_slice_to_string") ||
        al_equal(nm, "rt_b_slice_to_symbol") ||
        al_equal(nm, "rt_b_shm_ring_attach") ||
        al_equal(nm, "rt_b_shm_ring_close") ||
        al_equal(nm, "rt_b_strbuf_new") ||
        al_equal(nm, "rt_b_sys_random_bytes") ||
        al_equal(nm, "rt_b_secret_slot_from_bytes") ||
        al_equal(nm, "rt_b_secret_slot_random") ||
        al_equal(nm, "rt_b_secret_slot_len") ||
        al_equal(nm, "rt_b_secret_slot_live_p") ||
        al_equal(nm, "rt_b_secret_slot_wipe") ||
        al_equal(nm, "rt_b_strbuf_len") ||
        al_equal(nm, "rt_b_strbuf_to_str") ||
        al_equal(nm, "rt_b_strbuf_clear")) {
        return int64_t{1};
      } else {
        return int64_t{-1};
      }
    }
    case int64_t{117}:
    {
      if (al_equal(nm, "rt_b_uring_probe")) {
        return int64_t{0};
      } else if (al_equal(nm, "rt_b_u64") ||
        al_equal(nm, "rt_b_u64_to_i64") ||
        al_equal(nm, "rt_b_u64_not") ||
        al_equal(nm, "rt_b_u64_bswap")) {
        return int64_t{1};
      } else if (al_equal(nm, "rt_b_u64_add") ||
        al_equal(nm, "rt_b_u64_sub") ||
        al_equal(nm, "rt_b_u64_mul") ||
        al_equal(nm, "rt_b_u64_mulhi") ||
        al_equal(nm, "rt_b_u64_div") ||
        al_equal(nm, "rt_b_u64_rem") ||
        al_equal(nm, "rt_b_u64_add_carry") ||
        al_equal(nm, "rt_b_u64_sub_borrow") ||
        al_equal(nm, "rt_b_u64_and") ||
        al_equal(nm, "rt_b_u64_or") ||
        al_equal(nm, "rt_b_u64_xor") ||
        al_equal(nm, "rt_b_u64_shl") ||
        al_equal(nm, "rt_b_u64_shr") ||
        al_equal(nm, "rt_b_u64_sar") ||
        al_equal(nm, "rt_b_u64_rotl") ||
        al_equal(nm, "rt_b_u64_rotr") ||
        al_equal(nm, "rt_b_u64_eq") ||
        al_equal(nm, "rt_b_u64_lt") ||
        al_equal(nm, "rt_b_u64_le") ||
        al_equal(nm, "rt_b_u64_gt") ||
        al_equal(nm, "rt_b_u64_ge")) {
        return int64_t{2};
      } else if (al_equal(nm, "rt_b_uring_open") || al_equal(nm, "rt_b_uring_close")) {
        return int64_t{1};
      } else if (al_equal(nm, "rt_b_uring_batch_pwrite_sync") ||
        al_equal(nm, "rt_b_uring_ring_pread_u8") ||
        al_equal(nm, "rt_b_u8_vec_fill")) {
        return int64_t{4};
      } else if (al_equal(nm, "rt_b_uring_ring_pwrite_sync") ||
        al_equal(nm, "rt_b_u8_vec_copy_str_2d") ||
        al_equal(nm, "rt_b_u8_vec_copy") ||
        al_equal(nm, "rt_b_u8_vec_eq_range")) {
        return int64_t{5};
      } else if (al_equal(nm, "rt_b_unix_read_line_bounded") ||
        al_equal(nm, "rt_b_unix_write_bounded") ||
        al_equal(nm, "rt_b_u8_vec_set") ||
        al_equal(nm, "rt_b_u8_vec_set_u16") ||
        al_equal(nm, "rt_b_u8_vec_set_u32") ||
        al_equal(nm, "rt_b_u8_vec_set_u56") ||
        al_equal(nm, "rt_b_u8_vec_find") ||
        al_equal(nm, "rt_b_u8_vec_copy_str") ||
        al_equal(nm, "rt_b_uring_batch_pread_u8")) {
        return int64_t{3};
      } else if (al_equal(nm, "rt_b_unix_write") ||
        al_equal(nm, "rt_b_u8_vec_make") ||
        al_equal(nm, "rt_b_u8_vec_ref") ||
        al_equal(nm, "rt_b_u8_vec_u16_at") ||
        al_equal(nm, "rt_b_u8_vec_u32_at") ||
        al_equal(nm, "rt_b_u8_vec_u56_at")) {
        return int64_t{2};
      } else if (al_equal(nm, "rt_b_unix_listen") ||
        al_equal(nm, "rt_b_unix_accept") ||
        al_equal(nm, "rt_b_unix_connect") ||
        al_equal(nm, "rt_b_unix_read_line") ||
        al_equal(nm, "rt_b_unix_close") ||
        al_equal(nm, "rt_b_u8_vecp") ||
        al_equal(nm, "rt_b_u8_vec_from_list") ||
        al_equal(nm, "rt_b_u8_vec_len") ||
        al_equal(nm, "rt_b_u8_vec_sum")) {
        return int64_t{1};
      } else if (al_equal(nm, "rt_b_u8_vec_adc_rows") ||
        al_equal(nm, "rt_b_u8_vec_hamming_rows") ||
        al_equal(nm, "rt_b_u8_vec_blit_2d")) {
        return int64_t{6};
      } else {
        return int64_t{-1};
      }
    }
    case int64_t{118}:
    {
      if (al_equal(nm, "rt_b_vec_ref") ||
        al_equal(nm, "rt_b_vec_make") ||
        al_equal(nm, "rt_b_vecx_append") ||
        al_equal(nm, "rt_b_vecx_push") ||
        al_equal(nm, "rt_b_vecx_take") ||
        al_equal(nm, "rt_b_vecx_drop")) {
        return int64_t{2};
      } else if (al_equal(nm, "rt_b_vec_set") || al_equal(nm, "rt_b_vecx_sub")) {
        return int64_t{3};
      } else if (al_equal(nm, "rt_b_vecp") ||
        al_equal(nm, "rt_b_vec_len") ||
        al_equal(nm, "rt_b_vecx_tail")) {
        return int64_t{1};
      } else {
        return int64_t{-1};
      }
    }
    case int64_t{119}:
    {
      if (al_equal(nm, "rt_b_write_stdout")) {
        return int64_t{1};
      } else if (al_equal(nm, "rt_b_write_file") || al_equal(nm, "rt_b_write_elf_raw")) {
        return int64_t{2};
      } else {
        return int64_t{-1};
      }
    }
    case int64_t{120}:
    {
      if (al_equal(nm, "rt_b_xa_try")) {
        return int64_t{1};
      } else if (al_equal(nm, "rt_b_xa_jit_call")) {
        return int64_t{3};
      } else {
        return int64_t{-1};
      }
    }
    default: {
      return int64_t{-1};
    }
  }
}

/// Exact SysV GPR arity (`0..6`, or `-1` if unknown) for Tier A `rt_ffi_*` helpers (matches `src/xa_air_rt_pal_ffi.aln`
/// and `src/xa_comp_mac.aln`; `rt_ffi_box_f64` takes its `f64` argument in `xmm0`, so its GPR arity is 0).
// local
[[nodiscard]] int64_t xav_amir_rt_arity_ffi(std::string nm) {
  if (al_len(nm) < int64_t{9}) {
    return int64_t{-1};
  } else {
    const auto xar_case_k = al_at_c<7>(nm);
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{97}:
        {
          if (al_equal(nm, "rt_ffi_alloc_buf")) {
            return int64_t{1};
          } else {
            return int64_t{-1};
          }
        }
        case int64_t{98}:
        {
          if (al_equal(nm, "rt_ffi_box_f64")) {
            return int64_t{0};
          } else if (al_equal(nm, "rt_ffi_bool_to_val") || al_equal(nm, "rt_ffi_bmi2_probe")) {
            return int64_t{1};
          } else {
            return int64_t{-1};
          }
        }
        case int64_t{99}:
        {
          if (al_equal(nm, "rt_ffi_cleanup_pop_one") || al_equal(nm, "rt_ffi_clear_last_err")) {
            return int64_t{0};
          } else if (al_equal(nm, "rt_ffi_cleanup_unwind") || al_equal(nm, "rt_ffi_cstr_to_val")) {
            return int64_t{1};
          } else if (al_equal(nm, "rt_ffi_copy_at")) {
            return int64_t{5};
          } else {
            return int64_t{-1};
          }
        }
        case int64_t{101}:
        {
          if (al_equal(nm, "rt_ffi_ext_bytes_wrap")) {
            return int64_t{1};
          } else {
            return int64_t{-1};
          }
        }
        case int64_t{102}:
        {
          if (al_equal(nm, "rt_ffi_free_buf")) {
            return int64_t{2};
          } else if (al_equal(nm, "rt_ffi_f64_dot_norm_ptr") ||
            al_equal(nm, "rt_ffi_f64_dot_ptr") ||
            al_equal(nm, "rt_ffi_f64_dot_ptr_u") ||
            al_equal(nm, "rt_ffi_find_json_special")) {
            return int64_t{3};
          } else {
            return int64_t{-1};
          }
        }
        case int64_t{104}:
        {
          if (al_equal(nm, "rt_ffi_handle_new") ||
            al_equal(nm, "rt_ffi_handle_get") ||
            al_equal(nm, "rt_ffi_handle_take") ||
            al_equal(nm, "rt_ffi_handle_poison") ||
            al_equal(nm, "rt_ffi_handle_free") ||
            al_equal(nm, "rt_ffi_handle_valid_p")) {
            return int64_t{1};
          } else if (al_equal(nm, "rt_ffi_handle_set") || al_equal(nm, "rt_ffi_handle_put")) {
            return int64_t{2};
          } else {
            return int64_t{-1};
          }
        }
        case int64_t{105}:
        {
          if (al_equal(nm, "rt_ffi_i64_to_val")) {
            return int64_t{1};
          } else {
            return int64_t{-1};
          }
        }
        case int64_t{108}:
        {
          if (al_equal(nm, "rt_ffi_leb128_dec_bmi2") || al_equal(nm, "rt_ffi_leb128_enc_bmi2")) {
            return int64_t{5};
          } else {
            return int64_t{-1};
          }
        }
        case int64_t{109}:
        {
          if (al_equal(nm, "rt_ffi_memcpy") || al_equal(nm, "rt_ffi_memset")) {
            return int64_t{3};
          } else if (al_equal(nm, "rt_ffi_memeq")) {
            return int64_t{5};
          } else {
            return int64_t{-1};
          }
        }
        case int64_t{110}:
        {
          if (al_equal(nm, "rt_ffi_null_ptr")) {
            return int64_t{0};
          } else {
            return int64_t{-1};
          }
        }
        case int64_t{112}:
        {
          if (al_equal(nm, "rt_ffi_ptr_null_p")) {
            return int64_t{1};
          } else if (al_equal(nm, "rt_ffi_ptr_add")) {
            return int64_t{2};
          } else if (al_equal(nm, "rt_ffi_parse_f64_to") || al_equal(nm, "rt_ffi_parse_i64_to")) {
            return int64_t{5};
          } else {
            return int64_t{-1};
          }
        }
        case int64_t{114}:
        {
          if (al_equal(nm, "rt_ffi_read_bytes") ||
            al_equal(nm, "rt_ffi_read_cstr") ||
            al_equal(nm, "rt_ffi_read_f32") ||
            al_equal(nm, "rt_ffi_read_f64") ||
            al_equal(nm, "rt_ffi_read_f64_vec") ||
            al_equal(nm, "rt_ffi_read_i32") ||
            al_equal(nm, "rt_ffi_read_i64") ||
            al_equal(nm, "rt_ffi_read_i64_fx") ||
            al_equal(nm, "rt_ffi_read_i64_vec") ||
            al_equal(nm, "rt_ffi_read_str") ||
            al_equal(nm, "rt_ffi_read_u32") ||
            al_equal(nm, "rt_ffi_read_u32_be") ||
            al_equal(nm, "rt_ffi_read_u64_be") ||
            al_equal(nm, "rt_ffi_read_u8")) {
            return int64_t{2};
          } else if (al_equal(nm, "rt_ffi_read_f64_vec_into")) {
            return int64_t{3};
          } else if (al_equal(nm, "rt_ffi_read_leb128_to") ||
            al_equal(nm, "rt_ffi_read_zigzag_array") ||
            al_equal(nm, "rt_ffi_read_zigzag_to")) {
            return int64_t{5};
          } else {
            return int64_t{-1};
          }
        }
        case int64_t{115}:
        {
          if (al_equal(nm, "rt_ffi_state_get")) {
            return int64_t{0};
          } else if (al_equal(nm, "rt_ffi_secret_alloc") ||
            al_equal(nm, "rt_ffi_set_last_err_val") ||
            al_equal(nm, "rt_ffi_state_set")) {
            return int64_t{1};
          } else if (al_equal(nm, "rt_ffi_set_last_err")) {
            return int64_t{2};
          } else if (al_equal(nm, "rt_ffi_skip_json_ws") || al_equal(nm, "rt_ffi_span_eq")) {
            return int64_t{3};
          } else if (al_equal(nm, "rt_ffi_scan_copy_json_str")) {
            return int64_t{6};
          } else {
            return int64_t{-1};
          }
        }
        case int64_t{117}:
        {
          if (al_equal(nm, "rt_ffi_u64_to_val")) {
            return int64_t{1};
          } else {
            return int64_t{-1};
          }
        }
        case int64_t{118}:
        {
          if (al_equal(nm, "rt_ffi_val_to_bool") ||
            al_equal(nm, "rt_ffi_val_to_cstr_buf") ||
            al_equal(nm, "rt_ffi_val_to_f32") ||
            al_equal(nm, "rt_ffi_val_to_f64") ||
            al_equal(nm, "rt_ffi_val_to_i32") ||
            al_equal(nm, "rt_ffi_val_to_i64") ||
            al_equal(nm, "rt_ffi_val_to_u32") ||
            al_equal(nm, "rt_ffi_val_to_u64")) {
            return int64_t{1};
          } else {
            return int64_t{-1};
          }
        }
        case int64_t{119}:
        {
          if (al_equal(nm, "rt_ffi_write_bytes") ||
            al_equal(nm, "rt_ffi_write_f32") ||
            al_equal(nm, "rt_ffi_write_f64") ||
            al_equal(nm, "rt_ffi_write_f64_vec") ||
            al_equal(nm, "rt_ffi_write_i32") ||
            al_equal(nm, "rt_ffi_write_i64") ||
            al_equal(nm, "rt_ffi_write_i64_vec") ||
            al_equal(nm, "rt_ffi_write_u32_be") ||
            al_equal(nm, "rt_ffi_write_u64_be") ||
            al_equal(nm, "rt_ffi_write_u8")) {
            return int64_t{3};
          } else if (al_equal(nm, "rt_ffi_write_i64_dec") ||
            al_equal(nm, "rt_ffi_write_leb128") ||
            al_equal(nm, "rt_ffi_write_zigzag")) {
            return int64_t{4};
          } else if (al_equal(nm, "rt_ffi_write_zigzag_array") || al_equal(nm, "rt_ffi_write_zigzag_from")) {
            return int64_t{5};
          } else {
            return int64_t{-1};
          }
        }
        case int64_t{122}:
        {
          if (al_equal(nm, "rt_ffi_zeroize")) {
            return int64_t{2};
          } else {
            return int64_t{-1};
          }
        }
        default: break;
      }
    }
    return int64_t{-1};
  }
}

/// Public ACR entrypoints emitted by the ACR pass and their exact SysV GPR arities (`0..6`).
/// Return -1 for everything else, including raw reactor, dirty worker, and UDP buffer helpers.
// local
[[nodiscard]] int64_t xav_amir_rt_arity_acr(std::string nm) {
  if (al_len(nm) < int64_t{9}) {
    return int64_t{-1};
  } else if (al_string_eq_at(nm, int64_t{7}, "io_")) {
    if (al_equal(nm, "rt_acr_io_read_line") || al_equal(nm, "rt_acr_io_sys_getcwd")) {
      return int64_t{0};
    } else if (al_equal(nm, "rt_acr_io_proc_read_line") ||
      al_equal(nm, "rt_acr_io_proc_spawn") ||
      al_equal(nm, "rt_acr_io_proc_wait") ||
      al_equal(nm, "rt_acr_io_read_file") ||
      al_equal(nm, "rt_acr_io_sys_lstat") ||
      al_equal(nm, "rt_acr_io_sys_mkdir") ||
      al_equal(nm, "rt_acr_io_sys_readdir") ||
      al_equal(nm, "rt_acr_io_sys_readlink") ||
      al_equal(nm, "rt_acr_io_sys_stat") ||
      al_equal(nm, "rt_acr_io_sys_unlink") ||
      al_equal(nm, "rt_acr_io_fd_fdatasync") ||
      al_equal(nm, "rt_acr_io_fd_fsync_dir")) {
      return int64_t{1};
    } else if (al_equal(nm, "rt_acr_io_append_file") ||
      al_equal(nm, "rt_acr_io_proc_write") ||
      al_equal(nm, "rt_acr_io_sys_exec") ||
      al_equal(nm, "rt_acr_io_sys_rename") ||
      al_equal(nm, "rt_acr_io_write_file") ||
      al_equal(nm, "rt_acr_io_fd_flock")) {
      return int64_t{2};
    } else if (al_equal(nm, "rt_acr_io_bytes_write_file") || al_equal(nm, "rt_acr_io_shm_ring_call")) {
      return int64_t{3};
    } else {
      return int64_t{-1};
    }
  } else if (al_string_eq_at(nm, int64_t{7}, "tcp")) {
    if (al_equal(nm, "rt_acr_tcp_close") ||
      al_equal(nm, "rt_acr_tcp_listen") ||
      al_equal(nm, "rt_acr_tcp_listen_reuseport") ||
      al_equal(nm, "rt_acr_tcp6_listen") ||
      al_equal(nm, "rt_acr_tcp6_listen_reuseport")) {
      return int64_t{1};
    } else if (al_equal(nm, "rt_acr_tcp_accept")) {
      return int64_t{2};
    } else if (al_equal(nm, "rt_acr_tcp_connect") ||
      al_equal(nm, "rt_acr_tcp6_connect") ||
      al_equal(nm, "rt_acr_tcp_read") ||
      al_equal(nm, "rt_acr_tcp_sendfile") ||
      al_equal(nm, "rt_acr_tcp_write")) {
      return int64_t{3};
    } else if (al_equal(nm, "rt_acr_tcp_owner_cas")) {
      return int64_t{4};
    } else {
      return int64_t{-1};
    }
  } else if (al_string_eq_at(nm, int64_t{7}, "udp_")) {
    if (al_equal(nm, "rt_acr_udp_close")) {
      return int64_t{1};
    } else if (al_equal(nm, "rt_acr_udp_bind") || al_equal(nm, "rt_acr_udp_set_gro")) {
      return int64_t{2};
    } else if (al_equal(nm, "rt_acr_udp_recv_from") || al_equal(nm, "rt_acr_udp_recv_gro")) {
      return int64_t{3};
    } else if (al_equal(nm, "rt_acr_udp_recv_batch")) {
      return int64_t{4};
    } else if (al_equal(nm, "rt_acr_udp_send_batch") || al_equal(nm, "rt_acr_udp_send_to")) {
      return int64_t{5};
    } else if (al_equal(nm, "rt_acr_udp_send_gso")) {
      return int64_t{6};
    } else {
      return int64_t{-1};
    }
  } else if (al_string_eq_at(nm, int64_t{7}, "unix_")) {
    if (al_equal(nm, "rt_acr_unix_accept") ||
      al_equal(nm, "rt_acr_unix_close") ||
      al_equal(nm, "rt_acr_unix_connect") ||
      al_equal(nm, "rt_acr_unix_listen") ||
      al_equal(nm, "rt_acr_unix_read_line")) {
      return int64_t{1};
    } else if (al_equal(nm, "rt_acr_unix_write")) {
      return int64_t{2};
    } else if (al_equal(nm, "rt_acr_unix_read_line_bounded") || al_equal(nm, "rt_acr_unix_write_bounded")) {
      return int64_t{3};
    } else {
      return int64_t{-1};
    }
  } else if (al_equal(nm, "rt_acr_make_ref") ||
    al_equal(nm, "rt_acr_poll") ||
    al_equal(nm, "rt_acr_recv") ||
    al_equal(nm, "rt_acr_self") ||
    al_equal(nm, "rt_acr_sys_time_ns") ||
    al_equal(nm, "rt_acr_sys_wall_seconds")) {
    return int64_t{0};
  } else if (al_equal(nm, "rt_acr_demonitor") ||
    al_equal(nm, "rt_acr_force") ||
    al_equal(nm, "rt_acr_future") ||
    al_equal(nm, "rt_acr_recv_deadline") ||
    al_equal(nm, "rt_acr_link") ||
    al_equal(nm, "rt_acr_monitor") ||
    al_equal(nm, "rt_acr_monotonic_ns") ||
    al_equal(nm, "rt_acr_par_run") ||
    al_equal(nm, "rt_acr_pid_alive") ||
    al_equal(nm, "rt_acr_recv_f64_vec") ||
    al_equal(nm, "rt_acr_recv_i64_vec") ||
    al_equal(nm, "rt_acr_recv_mbox_raw") ||
    al_equal(nm, "rt_acr_recv_timeout") ||
    al_equal(nm, "rt_acr_trap_exit") ||
    al_equal(nm, "rt_acr_unlink")) {
    return int64_t{1};
  } else if (al_equal(nm, "rt_acr_exit_signal") ||
    al_equal(nm, "rt_acr_node_listen") ||
    al_equal(nm, "rt_acr_pmap") ||
    al_equal(nm, "rt_acr_pmap_vec") ||
    al_equal(nm, "rt_acr_send") ||
    al_equal(nm, "rt_acr_send_move") ||
    al_equal(nm, "rt_acr_spawn")) {
    return int64_t{2};
  } else if (al_equal(nm, "rt_acr_node_connect")) {
    return int64_t{3};
  } else if (al_equal(nm, "rt_acr_pfold")) {
    return int64_t{4};
  } else {
    return int64_t{-1};
  }
}

/// Return the fixed SysV argument count (`0..6`) for an `rt_*` target (using exact arity tables to avoid
/// false positives on dead scratch registers left by `h.catch.enter` or prior operations).
// local
[[nodiscard]] int64_t xav_amir_rt_arity(std::string tgt) {
  if (al_truthy(xav_trap_label_p(tgt))) {
    return int64_t{0};
  } else if ((al_len(tgt) >= int64_t{6}) && al_string_eq_at(tgt, int64_t{0}, "rt_b_")) {
    const auto c5 = al_at_c<5>(tgt);
    const auto ar = al_if((c5 < int64_t{108}), [&]() { return xav_amir_rt_arity_b_lo(tgt, c5); }, [&]() { return xav_amir_rt_arity_b_hi(tgt, c5); });
    if (ar >= int64_t{0}) {
      return ar;
    } else {
      return int64_t{6};
    }
  } else if ((al_len(tgt) >= int64_t{9}) && al_string_eq_at(tgt, int64_t{0}, "rt_ffi_")) {
    const auto ar = xav_amir_rt_arity_ffi(tgt);
    if (ar >= int64_t{0}) {
      return ar;
    } else {
      return int64_t{6};
    }
  } else if ((al_len(tgt) >= int64_t{9}) && al_string_eq_at(tgt, int64_t{0}, "rt_acr_")) {
    const auto ar = xav_amir_rt_arity_acr(tgt);
    if (ar >= int64_t{0}) {
      return ar;
    } else {
      return int64_t{6};
    }
  } else if ((al_len(tgt) >= int64_t{14}) && al_string_eq_at(tgt, int64_t{0}, "rt_ext_bytes_")) {
    const auto ar = xav_amir_rt_arity_ext_bytes(tgt);
    if (ar >= int64_t{0}) {
      return ar;
    } else {
      return int64_t{6};
    }
  } else if ((al_len(tgt) >= int64_t{14}) && al_string_eq_at(tgt, int64_t{0}, "rt_mut_bytes_")) {
    const auto ar = xav_amir_rt_arity_mut_bytes(tgt);
    if (ar >= int64_t{0}) {
      return ar;
    } else {
      return int64_t{6};
    }
  } else if ((al_len(tgt) >= int64_t{9}) && al_string_eq_at(tgt, int64_t{0}, "rt_fbip_")) {
    if ((al_len(tgt) >= int64_t{13}) && al_string_eq_at(tgt, int64_t{8}, "ffi_")) {
      const auto ar = xav_amir_rt_arity_ffi(al_cat("rt_", al_sub(tgt, int64_t{8}, al_len(tgt))));
      if (ar >= int64_t{0}) {
        return ar;
      } else {
        return int64_t{6};
      }
    } else {
      const auto bn = al_cat("rt_b_", al_sub(tgt, int64_t{8}, al_len(tgt)));
      const auto c5 = al_at_c<5>(bn);
      const auto ar = al_if((c5 < int64_t{108}), [&]() { return xav_amir_rt_arity_b_lo(bn, c5); }, [&]() { return xav_amir_rt_arity_b_hi(bn, c5); });
      if (ar >= int64_t{0}) {
        return ar;
      } else {
        return int64_t{6};
      }
    }
  } else if (al_equal(tgt, "rt_arena_enter") ||
    al_equal(tgt, "rt_arena_exit_mv") ||
    al_equal(tgt, "rt_f64_box") ||
    al_equal(tgt, "rt_f64_box_slow") ||
    al_equal(tgt, "rt_f64_to_str_raw") ||
    al_equal(tgt, "rt_sandbox_tick") ||
    al_equal(tgt, "rt_freeze_const_globals") ||
    al_equal(tgt, "rt_gc_entry") ||
    al_equal(tgt, "rt_x64_wr_slow") ||
    al_equal(tgt, "rt_prim_oob") ||
    al_equal(tgt, "rt_prim_oob_val") ||
    al_equal(tgt, "rt_fma_soft_f64") ||
    al_equal(tgt, "rt_fma_soft_f32") ||
    al_equal(tgt, "rt_fmsub_soft_f64") ||
    al_equal(tgt, "rt_fmsub_soft_f32") ||
    al_equal(tgt, "rt_soft_f64_floor") ||
    al_equal(tgt, "rt_soft_f64_ceil") ||
    al_equal(tgt, "rt_soft_f64_trunc") ||
    al_equal(tgt, "rt_f32_to_f16")) {
    return int64_t{0};
  } else if (al_equal(tgt, "rt_alloc") ||
    al_equal(tgt, "rt_alloc_slow") ||
    al_equal(tgt, "rt_arena_exit") ||
    al_equal(tgt, "rt_unwind_return") ||
    al_equal(tgt, "rt_bad_ret") ||
    al_equal(tgt, "rt_fatal_str") ||
    al_equal(tgt, "rt_w1d_in_nursery") ||
    al_equal(tgt, "rt_w1d_vec_writable") ||
    al_equal(tgt, "rt_w1d_strbuf_writable") ||
    al_equal(tgt, "rt_w1d_hash_seed") ||
    al_equal(tgt, "rt_w1d_u64_to_val") ||
    al_equal(tgt, "rt_w1d_i64_to_val") ||
    al_equal(tgt, "rt_w1d_val_to_low_u64") ||
    al_equal(tgt, "rt_f64_unbox") ||
    al_equal(tgt, "rt_f64_from_i64_u") ||
    al_equal(tgt, "rt_i64_to_val") ||
    al_equal(tgt, "rt_u64_to_val") ||
    al_equal(tgt, "rt_val_to_i64") ||
    al_equal(tgt, "rt_val_to_raw_i64") ||
    al_equal(tgt, "rt_neg") ||
    al_equal(tgt, "rt_f16_to_f32") ||
    al_equal(tgt, "rt_fma_soft_v2f64") ||
    al_equal(tgt, "rt_fma_soft_v4f32") ||
    al_equal(tgt, "rt_f16_narrow_v") ||
    al_equal(tgt, "rt_fbip_reverse") ||
    al_equal(tgt, "rt_sb_longjmp") ||
    al_equal(tgt, "rt_aead_hw_probe") ||
    al_equal(tgt, "rt_aead_aes128_ecb_hw") ||
    al_equal(tgt, "rt_aead_aes_ecb_hw") ||
    al_equal(tgt, "rt_aead_aes128_cbcmac_hw") ||
    al_equal(tgt, "rt_aead_aes128_ctr_hw") ||
    al_equal(tgt, "rt_aead_aes128_gcm_hw") ||
    al_equal(tgt, "rt_aead_aes256_gcm_hw") ||
    al_equal(tgt, "rt_aead_chacha20_avx2")) {
    return int64_t{1};
  } else if (al_equal(tgt, "rt_add2") ||
    al_equal(tgt, "rt_add2_fold") ||
    al_equal(tgt, "rt_sub2") ||
    al_equal(tgt, "rt_sub2_fold") ||
    al_equal(tgt, "rt_mul2") ||
    al_equal(tgt, "rt_mul2_fold") ||
    al_equal(tgt, "rt_div2") ||
    al_equal(tgt, "rt_mod2") ||
    al_equal(tgt, "rt_cmp") ||
    al_equal(tgt, "rt_cmp_i") ||
    al_equal(tgt, "rt_equal_bool") ||
    al_equal(tgt, "rt_str_append2") ||
    al_equal(tgt, "rt_rem_slot") ||
    al_equal(tgt, "rt_f64_both") ||
    al_equal(tgt, "rt_arena_unwind_to_depth") ||
    al_equal(tgt, "rt_f16_widen_v") ||
    al_equal(tgt, "rt_cstr_to_num") ||
    al_equal(tgt, "rt_vref_f64s") ||
    al_equal(tgt, "rt_vref_i64s") ||
    al_equal(tgt, "rt_fbip_f64_beam_pop")) {
    return int64_t{2};
  } else if (al_equal(tgt, "rt_slice_chk") ||
    al_equal(tgt, "rt_str_range_to_str") ||
    al_equal(tgt, "rt_str_range_to_sym") ||
    al_equal(tgt, "rt_crc32c_hw") ||
    al_equal(tgt, "rt_sha256_blocks_shani") ||
    al_equal(tgt, "rt_sha1_blocks_shani")) {
    return int64_t{3};
  } else if (al_equal(tgt, "rt_map_get_str_range") ||
    al_equal(tgt, "rt_str_range_eq") ||
    al_equal(tgt, "rt_clone_thread")) {
    return int64_t{4};
  } else {
    return int64_t{6};
  }
}

/// Check indirect `call-r` / `jmp-r` target register `treg` for frame-pointer, TC-pointer or call-clobbered dead targets
/// (local code labels in `treg` are already rejected by xav-amir-step-call / xav-amir-step-ctl).
// local
[[nodiscard]] std::string xav_amir_check_ind_tgt(int64_t treg, XaiFpMap fpm, int64_t dm, std::string fn_name, int64_t idx) {
  if (al_truthy(xav_fpm_bare_p(fpm)) && (dm == int64_t{0})) {
    return "";
  } else if (al_has(fpm, al_fx_add(treg, int64_t{16}))) {
    return al_cat(fn_name, "@", al_str(idx), ": forbidden indirect transfer to thread-context pointer in ", xav_reg_name(treg));
  } else if (al_has(fpm, treg)) {
    return al_cat(fn_name, "@", al_str(idx), ": forbidden indirect transfer to frame pointer in ", xav_reg_name(treg));
  } else if (!((dm & xav_bitm(treg)) == int64_t{0})) {
    return al_cat(fn_name, "@", al_str(idx), ": forbidden indirect transfer to call-clobbered register ", xav_reg_name(treg));
  } else {
    return "";
  }
}

/// Proven `count - 1` bound of the staged-array count register `r` is positive (the base register may be read),
/// from the separate unsigned upper bounds `(ubnds, um)` of `st`.
// local
[[nodiscard]] bool xav_amir_staged_cnt_pos_p(XaiAmirSt st, int64_t r) {
  return ((!((al_at_c<12>(st) & xav_bitm(r)) == int64_t{0})) &&
    (al_get(al_at_c<11>(st), r) > int64_t{1}));
}

/// Live-on-entry GPR mask of a direct user callee `tgt` from the inter-procedural `fn-amasks` table (rt-tbls slot 7):
/// a function of the dump has its computed mask, any other callee (another unit, never verified here) every GPR but
/// rsp/rbp/r12/r13 (53199, fail closed).
// local
[[nodiscard]] int64_t xav_amir_user_callee_mask(auto tgt, AlVal rt_tbls) {
  const auto amap = xav_rt_tbl(rt_tbls, int64_t{7}, nullptr);
  if ((!al_is_null(amap)) && al_has(amap, tgt)) {
    return al_narrow<int64_t>(al_get(amap, tgt));
  } else {
    return int64_t{53199};
  }
}

/// Required stack-scratch byte span in `rdi` for the raw-pointer vector software helpers (48 for FMA, 32 for f16
/// narrow, 16 for f16 widen), or 0 for every other routine.
[[nodiscard]] int64_t xav_amir_vec_scratch_size(auto tgt) {
  if (!al_is_str(tgt)) {
    return int64_t{0};
  } else if (al_equal(tgt, "rt_fma_soft_v2f64") || al_equal(tgt, "rt_fma_soft_v4f32")) {
    return int64_t{48};
  } else if (al_equal(tgt, "rt_f16_narrow_v")) {
    return int64_t{32};
  } else if (al_equal(tgt, "rt_f16_widen_v")) {
    return int64_t{16};
  } else {
    return int64_t{0};
  }
}

/// True when every 8-byte aligned frame slot covering `[slot, hi)` is already tagged raw (`t` or `'adr`) in `rslots`,
/// preventing an in-place float/f16 read or write from touching uninitialized/tagged/`'fx`/`'nfx`/`'clob` slots.
// local
[[nodiscard]] bool xav_amir_vec_out_raw_ok_p(XaiRslotsMap rslots, int64_t slot, int64_t hi) {
  if (slot >= hi) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto v = xav_rs_get(rslots, slot);
    return (al_eq(v, true) || al_eq(v, al_sym("adr")));
  }())) {
    return xav_amir_vec_out_raw_ok_p(rslots, al_fx_add(slot, int64_t{8}), hi);
  } else {
    return false;
  }
}

/// True when some 8-byte aligned frame slot covering `[slot, hi)` is an R2-03 `'adr` address spill in `rslots`
/// (`all` nil), or when every such slot is one (`all` t).
// local
[[nodiscard]] bool xav_amir_vec_adr_p(XaiRslotsMap rslots, int64_t slot, int64_t hi, bool all) {
  if (slot >= hi) {
    return all;
  } else if (al_eq(al_eq(xav_rs_get(rslots, slot), al_sym("adr")), (!all))) {
    return (!all);
  } else {
    return xav_amir_vec_adr_p(rslots, al_fx_add(slot, int64_t{8}), hi, all);
  }
}

/// Verify the raw-pointer stack-scratch buffer in `rdi` (and `rsi` provenance for `rt_f16_widen_v`) before calling
/// `rt_fma_soft_v2f64`, `rt_fma_soft_v4f32`, `rt_f16_narrow_v`, or `rt_f16_widen_v`: `rdi` must be a proven
/// known-offset frame pointer with `[buf, buf+sz)` inside the allocated stack, disjoint from the protected frame
/// header, saved callee-saved slots, GC-root slots, and `'clob` spills. The helper reads all `sz` bytes and writes the
/// first 16 in place, like an XMM load and store, so every footprint word must already be raw in `rslots` (`t` or
/// `'adr`: never uninitialized, tagged or fixnum), and an `'adr` word anywhere in it needs `'adr` output words (R2-03).
[[nodiscard]] std::string xav_amir_vec_scratch_err(XaiAmirSt st, int64_t sz, std::string tgt, std::string fn_name, int64_t idx) {
  const auto rsp = al_at_c<0>(st);
  const auto nslots = al_at_c<1>(st);
  const auto flags = al_at_c<2>(st);
  const auto rslots = al_at_c<6>(st);
  const auto soffs = al_at_c<7>(st);
  const auto fpm = al_at_c<10>(st);
  const auto cd = al_at_c<13>(st);
  const auto dm = xav_cd_dead(cd);
  const auto framed = xav_flag_pm(flags, int64_t{1});
  const auto has_pushi = xav_flag_pm(flags, int64_t{2});
  const auto rbp_saved = xav_flag_pm(flags, int64_t{4});
  const auto nhi = al_if((xav_hi(flags) > nslots), [&]() { return xav_hi(flags); }, [&]() { return nslots; });
  const auto gc_hi = al_fx_mul(int64_t{-8}, al_fx_add(nhi, int64_t{1}));
  const auto be = xav_fp_base_ea(int64_t{7}, rsp, framed, fpm);
  const auto e7 = xav_amir_check_arg_reg(
    int64_t{7},
    fpm,
    dm,
    tgt,
    int64_t{7},
    int64_t{-1},
    int64_t{-1},
    fn_name,
    idx
  );
  const auto e6 = [&]() -> AlVal {
    if (al_equal(tgt, "rt_f16_widen_v")) {
      return xav_amir_check_arg_reg(
        int64_t{6},
        fpm,
        dm,
        tgt,
        int64_t{-1},
        int64_t{-1},
        int64_t{-1},
        fn_name,
        idx
      );
    } else {
      return "";
    }
  }();
  if (!(al_equal(e7, ""))) {
    return e7;
  } else if (!(al_equal(e6, ""))) {
    return e6;
  } else if (!al_is_int(be)) {
    return al_cat(fn_name, "@", al_str(idx), ": vector scratch buffer in rdi is not a known-offset frame pointer for ", tgt);
  } else if (be < rsp) {
    return al_cat(fn_name, "@", al_str(idx), ": vector scratch buffer in rdi below allocated stack rsp for ", tgt);
  } else if (!al_truthy(framed)) {
    const auto end_ea = al_fx_add(be, sz);
    if (end_ea > (al_truthy(rbp_saved) ? int64_t{-8} : int64_t{0})) {
      return al_cat(fn_name, "@", al_str(idx), ": unframed vector scratch buffer overlaps saved rbp/caller frame for ", tgt);
    } else if ((!al_is_null(soffs)) && al_truthy(xav_amir_soffs_overlap_p(soffs, be, end_ea))) {
      return al_cat(fn_name, "@", al_str(idx), ": vector scratch buffer overlaps saved callee-saved register slot for ", tgt);
    } else {
      return "";
    }
  } else {
    const auto rbp_off = al_fx_add(be, int64_t{8});
    const auto rbp_end = al_fx_add(rbp_off, sz);
    if (rbp_end > int64_t{-8}) {
      return al_cat(fn_name, "@", al_str(idx), ": vector scratch buffer [rbp", al_str(rbp_off), "..", al_str(rbp_end), ") overlaps protected frame header for ", tgt);
    } else if (al_truthy(xav_amir_soffs_overlap_p(soffs, rbp_off, rbp_end))) {
      return al_cat(fn_name, "@", al_str(idx), ": vector scratch buffer [rbp", al_str(rbp_off), "..", al_str(rbp_end), ") overlaps saved callee-saved register slot for ", tgt);
    } else if (al_truthy(has_pushi) && (nhi > int64_t{0}) && (rbp_off < int64_t{-8}) && (rbp_end > gc_hi)) {
      return al_cat(fn_name, "@", al_str(idx), ": vector scratch buffer [rbp", al_str(rbp_off), "..", al_str(rbp_end), ") overlaps GC-root slots for ", tgt);
    } else if ((!((cd & int64_t{1048576}) == int64_t{0})) && xav_amir_clob_range_p(rslots, rbp_off, sz)) {
      return al_cat(fn_name, "@", al_str(idx), ": vector scratch buffer [rbp", al_str(rbp_off), "..", al_str(rbp_end), ") overlaps call-clobbered spill slot for ", tgt);
    } else if (!(xav_amir_vec_out_raw_ok_p(rslots, (rbp_off & int64_t{-8}), rbp_end))) {
      return al_cat(fn_name, "@", al_str(idx), ": vector scratch footprint [rbp", al_str(rbp_off), "..", al_str(rbp_end), ") is not pre-initialized raw scratch for ", tgt);
    } else if (xav_amir_vec_adr_p(rslots, (rbp_off & int64_t{-8}), rbp_end, false) &&
      (!(xav_amir_vec_adr_p(
        rslots,
        (rbp_off & int64_t{-8}),
        al_fx_add(rbp_off, int64_t{16}),
        true
      )))) {
      return al_cat(fn_name, "@", al_str(idx), ": vector scratch reads an address spill into unmarked raw output for ", tgt);
    } else {
      return "";
    }
  }
}

/// Count of leading SysV argument registers (`rdi`, `rsi`, `rdx`) that MUST hold tagged Alien values (never `vk == 2`
/// `'raw`, such as a forged tag-2/tag-5 immediate) for runtime routine `tgt`, or 0 when arguments may be raw.
// local
[[nodiscard]] int64_t xav_amir_rt_val_arg_n(std::string tgt) {
  if (al_equal(tgt, "rt_err_i64_val") ||
    al_equal(tgt, "rt_w1d_val_to_low_u64") ||
    al_equal(tgt, "rt_neg") ||
    al_equal(tgt, "rt_f64_unbox") ||
    al_equal(tgt, "rt_f64_from_i64_u") ||
    al_equal(tgt, "rt_val_to_i64") ||
    al_equal(tgt, "rt_val_to_raw_i64") ||
    al_equal(tgt, "rt_fbip_reverse")) {
    return int64_t{1};
  } else if (al_equal(tgt, "rt_str_append2") ||
    al_equal(tgt, "rt_add2") ||
    al_equal(tgt, "rt_add2_fold") ||
    al_equal(tgt, "rt_sub2") ||
    al_equal(tgt, "rt_sub2_fold") ||
    al_equal(tgt, "rt_mul2") ||
    al_equal(tgt, "rt_mul2_fold") ||
    al_equal(tgt, "rt_div2") ||
    al_equal(tgt, "rt_mod2") ||
    al_equal(tgt, "rt_cmp") ||
    al_equal(tgt, "rt_cmp_i") ||
    al_equal(tgt, "rt_equal_bool")) {
    return int64_t{2};
  } else if (al_equal(tgt, "rt_fbip_vec_set") || al_equal(tgt, "rt_fbip_map_put")) {
    return int64_t{3};
  } else if (!((al_len(tgt) >= int64_t{6}) && al_string_eq_at(tgt, int64_t{0}, "rt_b_"))) {
    return int64_t{0};
  } else {
    const auto xar_case_k = al_at_c<5>(tgt);
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{97}:
        {
          if (al_equal(tgt, "rt_b_at") || al_equal(tgt, "rt_b_assoc")) {
            return int64_t{2};
          } else {
            return int64_t{0};
          }
        }
        case int64_t{99}:
        {
          if (al_equal(tgt, "rt_b_car") ||
            al_equal(tgt, "rt_b_cdr") ||
            al_equal(tgt, "rt_b_cadr") ||
            al_equal(tgt, "rt_b_cddr") ||
            al_equal(tgt, "rt_b_caar") ||
            al_equal(tgt, "rt_b_cdar") ||
            al_equal(tgt, "rt_b_char_code")) {
            return int64_t{1};
          } else if (al_equal(tgt, "rt_b_cons") || al_equal(tgt, "rt_b_char_code_at")) {
            return int64_t{2};
          } else {
            return int64_t{0};
          }
        }
        case int64_t{101}:
        {
          if (al_equal(tgt, "rt_b_eq") || al_equal(tgt, "rt_b_equal")) {
            return int64_t{2};
          } else {
            return int64_t{0};
          }
        }
        case int64_t{102}:
        {
          if (al_equal(tgt, "rt_b_format_sexp") ||
            al_equal(tgt, "rt_b_f64p") ||
            al_equal(tgt, "rt_b_functionp") ||
            al_equal(tgt, "rt_b_f64_to_int") ||
            al_equal(tgt, "rt_b_f64_to_str") ||
            al_equal(tgt, "rt_b_f64_vecp") ||
            al_equal(tgt, "rt_b_f64_vec_len") ||
            al_equal(tgt, "rt_b_f32_vecp") ||
            al_equal(tgt, "rt_b_f32_vec_len")) {
            return int64_t{1};
          } else {
            return int64_t{0};
          }
        }
        case int64_t{103}:
        {
          if (al_equal(tgt, "rt_b_gt") || al_equal(tgt, "rt_b_ge")) {
            return int64_t{2};
          } else {
            return int64_t{0};
          }
        }
        case int64_t{105}:
        {
          if (al_equal(tgt, "rt_b_int") ||
            al_equal(tgt, "rt_b_i64_bit_raw") ||
            al_equal(tgt, "rt_b_i64_vecp") ||
            al_equal(tgt, "rt_b_i64_vec_len") ||
            al_equal(tgt, "rt_b_i32_vecp") ||
            al_equal(tgt, "rt_b_i32_vec_len")) {
            return int64_t{1};
          } else {
            return int64_t{0};
          }
        }
        case int64_t{108}:
        {
          if (al_equal(tgt, "rt_b_len") ||
            al_equal(tgt, "rt_b_length") ||
            al_equal(tgt, "rt_b_list_to_vec")) {
            return int64_t{1};
          } else if (al_equal(tgt, "rt_b_lt") || al_equal(tgt, "rt_b_le")) {
            return int64_t{2};
          } else {
            return int64_t{0};
          }
        }
        case int64_t{109}:
        {
          if (al_equal(tgt, "rt_b_mapp") ||
            al_equal(tgt, "rt_b_map_len") ||
            al_equal(tgt, "rt_b_map_keys") ||
            al_equal(tgt, "rt_b_map_from_pairs")) {
            return int64_t{1};
          } else if (al_equal(tgt, "rt_b_map_get") ||
            al_equal(tgt, "rt_b_map_has") ||
            al_equal(tgt, "rt_b_map_get_raw") ||
            al_equal(tgt, "rt_b_map_has_raw") ||
            al_equal(tgt, "rt_b_map_get_sym_raw") ||
            al_equal(tgt, "rt_b_map_has_sym_raw") ||
            al_equal(tgt, "rt_b_map_del") ||
            al_equal(tgt, "rt_b_map_merge") ||
            al_equal(tgt, "rt_b_member")) {
            return int64_t{2};
          } else if (al_equal(tgt, "rt_b_map_put")) {
            return int64_t{3};
          } else {
            return int64_t{0};
          }
        }
        case int64_t{110}:
        {
          if (al_equal(tgt, "rt_b_null") ||
            al_equal(tgt, "rt_b_not") ||
            al_equal(tgt, "rt_b_numberp") ||
            al_equal(tgt, "rt_b_number_to_string")) {
            return int64_t{1};
          } else if (al_equal(tgt, "rt_b_nth") || al_equal(tgt, "rt_b_num_eq")) {
            return int64_t{2};
          } else {
            return int64_t{0};
          }
        }
        case int64_t{112}:
        {
          if (al_equal(tgt, "rt_b_pairp") ||
            al_equal(tgt, "rt_b_pidp") ||
            al_equal(tgt, "rt_b_pvecp") ||
            al_equal(tgt, "rt_b_pvec_len")) {
            return int64_t{1};
          } else if (al_equal(tgt, "rt_b_pvec_ref") || al_equal(tgt, "rt_b_pvec_push")) {
            return int64_t{2};
          } else if (al_equal(tgt, "rt_b_put")) {
            return int64_t{3};
          } else {
            return int64_t{0};
          }
        }
        case int64_t{114}:
        {
          if (al_equal(tgt, "rt_b_reverse")) {
            return int64_t{1};
          } else {
            return int64_t{0};
          }
        }
        case int64_t{115}:
        {
          if (al_equal(tgt, "rt_b_str") ||
            al_equal(tgt, "rt_b_sym") ||
            al_equal(tgt, "rt_b_symbolp") ||
            al_equal(tgt, "rt_b_stringp") ||
            al_equal(tgt, "rt_b_slicep") ||
            al_equal(tgt, "rt_b_string_length") ||
            al_equal(tgt, "rt_b_slice_len") ||
            al_equal(tgt, "rt_b_string_to_symbol") ||
            al_equal(tgt, "rt_b_symbol_to_string") ||
            al_equal(tgt, "rt_b_string_to_number") ||
            al_equal(tgt, "rt_b_slice_to_string") ||
            al_equal(tgt, "rt_b_slice_to_symbol")) {
            return int64_t{1};
          } else if (al_equal(tgt, "rt_b_string_ref") ||
            al_equal(tgt, "rt_b_string_join") ||
            al_equal(tgt, "rt_b_slice_ref") ||
            al_equal(tgt, "rt_b_slice_eq")) {
            return int64_t{2};
          } else if (al_equal(tgt, "rt_b_substring") ||
            al_equal(tgt, "rt_b_string_eq_at") ||
            al_equal(tgt, "rt_b_string_find") ||
            al_equal(tgt, "rt_b_slice")) {
            return int64_t{3};
          } else {
            return int64_t{0};
          }
        }
        case int64_t{117}:
        {
          if (al_equal(tgt, "rt_b_u8_vecp") ||
            al_equal(tgt, "rt_b_u8_vec_len") ||
            al_equal(tgt, "rt_b_u64") ||
            al_equal(tgt, "rt_b_u64_to_i64") ||
            al_equal(tgt, "rt_b_u64_not") ||
            al_equal(tgt, "rt_b_u64_bswap")) {
            return int64_t{1};
          } else if (al_equal(tgt, "rt_b_u64_add") ||
            al_equal(tgt, "rt_b_u64_sub") ||
            al_equal(tgt, "rt_b_u64_mul") ||
            al_equal(tgt, "rt_b_u64_mulhi") ||
            al_equal(tgt, "rt_b_u64_div") ||
            al_equal(tgt, "rt_b_u64_rem") ||
            al_equal(tgt, "rt_b_u64_add_carry") ||
            al_equal(tgt, "rt_b_u64_sub_borrow") ||
            al_equal(tgt, "rt_b_u64_and") ||
            al_equal(tgt, "rt_b_u64_or") ||
            al_equal(tgt, "rt_b_u64_xor") ||
            al_equal(tgt, "rt_b_u64_shl") ||
            al_equal(tgt, "rt_b_u64_shr") ||
            al_equal(tgt, "rt_b_u64_sar") ||
            al_equal(tgt, "rt_b_u64_rotl") ||
            al_equal(tgt, "rt_b_u64_rotr") ||
            al_equal(tgt, "rt_b_u64_eq") ||
            al_equal(tgt, "rt_b_u64_lt") ||
            al_equal(tgt, "rt_b_u64_le") ||
            al_equal(tgt, "rt_b_u64_gt") ||
            al_equal(tgt, "rt_b_u64_ge")) {
            return int64_t{2};
          } else {
            return int64_t{0};
          }
        }
        case int64_t{118}:
        {
          if (al_equal(tgt, "rt_b_vecp") || al_equal(tgt, "rt_b_vec_len")) {
            return int64_t{1};
          } else if (al_equal(tgt, "rt_b_vec_ref") || al_equal(tgt, "rt_b_vec_make")) {
            return int64_t{2};
          } else if (al_equal(tgt, "rt_b_vec_set")) {
            return int64_t{3};
          } else {
            return int64_t{0};
          }
        }
        default: break;
      }
    }
    return int64_t{0};
  }
}

/// Reject raw (`vk == 2`) values passed into guaranteed tagged-`val` SysV argument registers of runtime routine `tgt`.
// local
[[nodiscard]] std::string xav_amir_rt_val_arg_err(std::string tgt, int64_t vk, std::string fn_name, int64_t idx) {
  const auto n = xav_amir_rt_val_arg_n(tgt);
  if (n <= int64_t{0}) {
    return "";
  } else if (xav_vk_get(vk, int64_t{7}) == int64_t{2}) {
    return al_cat(fn_name, "@", al_str(idx), ": raw/unboxed value passed in rdi to ", tgt);
  } else if ((n >= int64_t{2}) && (xav_vk_get(vk, int64_t{6}) == int64_t{2})) {
    return al_cat(fn_name, "@", al_str(idx), ": raw/unboxed value passed in rsi to ", tgt);
  } else if ((n >= int64_t{3}) && (xav_vk_get(vk, int64_t{2}) == int64_t{2})) {
    return al_cat(fn_name, "@", al_str(idx), ": raw/unboxed value passed in rdx to ", tgt);
  } else {
    return "";
  }
}

/// Compute non-fpm R2-03 address-provenance bitmask of `st`: fresh allocation pointers (`amask`), untagged heap
/// pointers (`aux >> 32`), and extra address-derived registers (`cd.adr`).
// local
[[nodiscard]] int64_t xav_amir_transfer_adr_mask(XaiAmirSt st) {
  return ((al_at_c<3>(st) & int64_t{65535}) | ((al_shr(al_at_c<8>(st), int64_t{32}) & int64_t{65535}) | xav_cd_adr(al_at_c<13>(st))));
}

/// Lowest GPR bit index set in nonzero 16-bit bitmask `m` starting from `r`.
// local
[[nodiscard]] int64_t xav_amir_low_bit_reg(int64_t m, int64_t r) {
  if (r >= int64_t{16}) {
    return int64_t{0};
  } else if (!((m & int64_t{1}) == int64_t{0})) {
    return r;
  } else {
    return xav_amir_low_bit_reg(al_shr(m, int64_t{1}), al_fx_add(r, int64_t{1}));
  }
}

/// Reject any GPR in `mask` carrying R2-03 address provenance (`amask`, `aux.untag`, `cd.adr`) at a transfer to `tgt`.
// local
[[nodiscard]] std::string xav_amir_adr_mask_err(int64_t mask, int64_t adr_m, auto tgt, std::string fn_name, int64_t idx) {
  const auto hit = (mask & adr_m);
  if (hit == int64_t{0}) {
    return "";
  } else {
    return al_cat(fn_name, "@", al_str(idx), ": address-derived or raw allocation pointer in ", xav_reg_name(xav_amir_low_bit_reg(hit, int64_t{0})), " passed to ", al_if(al_is_null(tgt), [&]() { return "<indirect>"; }, [&]() { return al_str(tgt); }));
  }
}

/// Intra-procedural argument provenance check for direct `rt_*` calls/jumps, direct user calls/tail-jumps (against the
/// callee's live-on-entry mask) and indirect `call-r`/`jmp-r`. Enforces TC, local-code-label, exact-label,
/// frame-pointer, call-clobbered-dead and raw-in-val-arg rules (with audited exceptions for `rt_alloc_clo`,
/// `rt_tail_guard`, `rt_call_clo`, variadic staged arrays, and stack-scratch vector soft helpers).
[[nodiscard]] std::string xav_amir_call_prov_err(int64_t op, auto tgt, XaiAmirSt st, AlVal rt_tbls, std::string fn_name, int64_t idx) {
  const auto fpm = al_at_c<10>(st);
  const auto dm = xav_cd_dead(al_at_c<13>(st));
  const auto clean = al_and(xav_fpm_bare_p(fpm), [&]() -> AlVal { return (dm == int64_t{0}); });
  if ((op == int64_t{59}) || (op == int64_t{60})) {
    if (al_truthy(clean)) {
      return "";
    } else if (!al_is_int(tgt)) {
      return xav_amir_check_sysv_n(
        int64_t{6},
        fpm,
        dm,
        nullptr,
        int64_t{-1},
        int64_t{-1},
        int64_t{-1},
        fn_name,
        idx
      );
    } else {
      const auto te = xav_amir_check_ind_tgt(al_narrow<int64_t>(tgt), fpm, dm, fn_name, idx);
      if (!(al_equal(te, ""))) {
        return te;
      } else {
        return xav_amir_check_sysv_n(
          int64_t{6},
          fpm,
          dm,
          nullptr,
          int64_t{-1},
          al_narrow<int64_t>(tgt),
          int64_t{-1},
          fn_name,
          idx
        );
      }
    }
  } else if (!al_is_str(tgt)) {
    return "";
  } else if (!(al_string_eq_at(tgt, int64_t{0}, "rt_"))) {
    if (al_truthy(clean)) {
      return "";
    } else {
      return xav_amir_check_mask_regs(
        xav_amir_user_callee_mask(tgt, rt_tbls),
        int64_t{0},
        fpm,
        dm,
        tgt,
        int64_t{-1},
        int64_t{-1},
        int64_t{-1},
        fn_name,
        idx
      );
    }
  } else if (al_equal(tgt, "rt_arena_unwind_to")) {
    return al_cat(fn_name, "@", al_str(idx), ": forbidden standalone call to rt_arena_unwind_to outside verified catch-arena-unwind block");
  } else if (al_equal(tgt, "rt_call_clo")) {
    const auto we = xav_amir_staged_window_err(
      st,
      int64_t{6},
      int64_t{2},
      al_narrow<std::string>(tgt),
      fn_name,
      idx
    );
    if (!(al_equal(we, ""))) {
      return we;
    } else if (al_truthy(clean)) {
      return "";
    } else {
      return xav_amir_check_clo_regs(
        fpm,
        dm,
        tgt,
        (xav_amir_staged_cnt_pos_p(st, int64_t{6}) ? int64_t{2} : int64_t{-1}),
        fn_name,
        idx
      );
    }
  } else if (al_truthy(xav_rt_variadic_name_p(tgt))) {
    const auto we = xav_amir_staged_window_err(
      st,
      int64_t{7},
      int64_t{6},
      al_narrow<std::string>(tgt),
      fn_name,
      idx
    );
    if (!(al_equal(we, ""))) {
      return we;
    } else if (al_truthy(clean)) {
      return "";
    } else {
      return xav_amir_check_sysv_n(
        int64_t{2},
        fpm,
        dm,
        tgt,
        (xav_amir_staged_cnt_pos_p(st, int64_t{7}) ? int64_t{6} : int64_t{-1}),
        int64_t{-1},
        int64_t{-1},
        fn_name,
        idx
      );
    }
  } else if (xav_amir_vec_scratch_size(tgt) > int64_t{0}) {
    return xav_amir_vec_scratch_err(
      st,
      xav_amir_vec_scratch_size(tgt),
      al_narrow<std::string>(tgt),
      fn_name,
      idx
    );
  } else if (al_equal(tgt, "rt_err_i64_val")) {
    const auto pe = [&]() -> AlVal {
      if (al_truthy(clean)) {
        return "";
      } else {
        return xav_amir_check_sysv_n(
          int64_t{1},
          fpm,
          dm,
          tgt,
          int64_t{-1},
          int64_t{-1},
          int64_t{-1},
          fn_name,
          idx
        );
      }
    }();
    if (!(al_equal(pe, ""))) {
      return pe;
    } else {
      return xav_amir_rt_val_arg_err(al_narrow<std::string>(tgt), al_at_c<5>(st), fn_name, idx);
    }
  } else if (al_truthy(xav_trap_label_p(tgt))) {
    return "";
  } else if (al_equal(tgt, "rt_alloc_clo")) {
    if (al_truthy(clean)) {
      return "";
    } else {
      return xav_amir_check_sysv_n(
        int64_t{4},
        fpm,
        dm,
        tgt,
        int64_t{-1},
        int64_t{7},
        int64_t{-1},
        fn_name,
        idx
      );
    }
  } else if (al_equal(tgt, "rt_tail_guard")) {
    if (al_truthy(clean)) {
      return "";
    } else {
      return xav_amir_check_tg_regs(fpm, dm, tgt, fn_name, idx);
    }
  } else if (al_equal(tgt, "rt_tail_guard_chk")) {
    if (al_truthy(clean)) {
      return "";
    } else {
      const auto e0 = xav_amir_check_arg_reg(
        int64_t{0},
        fpm,
        dm,
        tgt,
        int64_t{-1},
        int64_t{-1},
        int64_t{-1},
        fn_name,
        idx
      );
      if (!(al_equal(e0, ""))) {
        return e0;
      } else {
        return xav_amir_check_arg_reg(
          int64_t{11},
          fpm,
          dm,
          tgt,
          int64_t{-1},
          int64_t{-1},
          int64_t{-1},
          fn_name,
          idx
        );
      }
    }
  } else if (al_equal(tgt, "rt_x64_wr_slow")) {
    const auto pe = [&]() -> AlVal {
      if (al_truthy(clean)) {
        return "";
      } else {
        return xav_amir_check_arg_reg(
          int64_t{10},
          fpm,
          dm,
          tgt,
          int64_t{-1},
          int64_t{-1},
          int64_t{-1},
          fn_name,
          idx
        );
      }
    }();
    if (!(al_equal(pe, ""))) {
      return pe;
    } else if (xav_vk_get(al_at_c<5>(st), int64_t{10}) == int64_t{0}) {
      return al_cat(fn_name, "@", al_str(idx), ": uninitialized r10 passed to rt_x64_wr_slow");
    } else {
      return "";
    }
  } else if (al_equal(tgt, "rt_call_clo_vec")) {
    if (al_truthy(clean)) {
      return "";
    } else {
      return xav_amir_check_clo_regs(fpm, dm, tgt, int64_t{-1}, fn_name, idx);
    }
  } else {
    const auto pe = [&]() -> AlVal {
      if (al_truthy(clean)) {
        return "";
      } else {
        return xav_amir_check_sysv_n(
          xav_amir_rt_arity(al_narrow<std::string>(tgt)),
          fpm,
          dm,
          tgt,
          int64_t{-1},
          int64_t{-1},
          int64_t{-1},
          fn_name,
          idx
        );
      }
    }();
    if (!(al_equal(pe, ""))) {
      return pe;
    } else {
      return xav_amir_rt_val_arg_err(al_narrow<std::string>(tgt), al_at_c<5>(st), fn_name, idx);
    }
  }
}

/// Check return registers at `ret` (`op 21`) so a callee cannot launder TC, frame, code-label or dead call-clobbered
/// provenance back to its caller in `rax` (non-`$f64`) or in the multi-value registers published in state slot 13.
[[nodiscard]] std::string xav_amir_ret_prov_err(XaiAmirSt st, std::string fn_name, int64_t idx) {
  const auto fpm = al_at_c<10>(st);
  const auto cd = al_at_c<13>(st);
  const auto dm = xav_cd_dead(cd);
  if (al_truthy(xav_fpm_bare_p(fpm)) && (cd == int64_t{0})) {
    return "";
  } else {
    const auto mvraw = xav_cd_mv(cd);
    const auto mvk = (mvraw & int64_t{7});
    const auto e0 = [&]() -> AlVal {
      if (al_truthy(xav_str_ends_with_p(fn_name, "$f64"))) {
        return "";
      } else {
        return xav_amir_check_arg_reg(
          int64_t{0},
          fpm,
          dm,
          "<return>",
          int64_t{-1},
          int64_t{-1},
          int64_t{-1},
          fn_name,
          idx
        );
      }
    }();
    if (!(al_equal(e0, ""))) {
      return e0;
    } else if (!((mvraw & int64_t{8}) == int64_t{0})) {
      return al_cat(fn_name, "@", al_str(idx), ": call-clobbered register returned via published MV return");
    } else if (mvk < int64_t{2}) {
      return "";
    } else {
      return xav_amir_check_mask_regs(
        xav_amir_mv_need_mask(mvk),
        int64_t{0},
        fpm,
        dm,
        "<mv-return>",
        int64_t{-1},
        int64_t{-1},
        int64_t{-1},
        fn_name,
        idx
      );
    }
  }
}

/// GPR mask of the extra multi-value return registers a published count `k` makes the caller read: rdx for 2, rdx/rcx
/// for 3, rdx/rcx/r8 for 4 or more (the remaining values live in the GC-scanned mv-roots).
[[nodiscard]] int64_t xav_amir_mv_need_mask(int64_t k) {
  if (k >= int64_t{4}) {
    return int64_t{262};
  } else if (k == int64_t{3}) {
    return int64_t{6};
  } else if (k == int64_t{2}) {
    return int64_t{4};
  } else {
    return int64_t{0};
  }
}

/// True when `ins` is `bsf`/`bsr d, s` (78 / 139) whose source `s` is proven nonzero in `fpm[42]`, so the instruction
/// unconditionally writes all 64 bits of `d` and never observes the prior value of `d`.
[[nodiscard]] bool xav_amir_bsx_nz_p(std::vector<AlVal> ins, XaiFpMap fpm) {
  const auto op = al_head(ins);
  return (((op == int64_t{78}) || (op == int64_t{139})) &&
    (!((xav_fpm_nz(fpm) & xav_bitm(xav_i2(ins))) == int64_t{0})));
}

/// Advance must-nonzero GPR bitmask `fpm[42]` across one non-call instruction `ins`, reading old mask from `fpm` and
/// writing onto `fpm-out` with zero map mutations when the mask is absent and unchanged.
[[nodiscard]] XaiFpMap xav_amir_nz_step(std::vector<AlVal> ins, auto prev_ins, int64_t op, int64_t wmask, XaiFpMap fpm, XaiFpMap fpm_out) {
  const auto nz0 = xav_fpm_nz(fpm);
  if (nz0 == int64_t{0}) {
    if (al_eq(fpm_out, fpm)) {
      return fpm_out;
    } else {
      return xav_fpm_nz_put(fpm_out, int64_t{0});
    }
  } else if (op == int64_t{1}) {
    const auto d = xav_i1(ins);
    const auto s = xav_i2(ins);
    const auto db = xav_bitm(d);
    const auto clr = (nz0 & ((db ^ int64_t{65535}) & int64_t{65535}));
    const auto nz1 = al_if(((nz0 & xav_bitm(s)) == int64_t{0}), [&]() { return clr; }, [&]() { return (clr | db); });
    if (al_eq(fpm_out, fpm) && (nz1 == nz0)) {
      return fpm_out;
    } else {
      return xav_fpm_nz_put(fpm_out, nz1);
    }
  } else if ((op == int64_t{76}) && (!(al_truthy(xav_amir_bsx_cmove_p(ins, prev_ins))))) {
    const auto d = xav_i2(ins);
    const auto s = xav_i3(ins);
    const auto db = xav_bitm(d);
    const auto both = ((!((nz0 & db) == int64_t{0})) && (!((nz0 & xav_bitm(s)) == int64_t{0})));
    const auto nz1 = al_if(al_truthy(both), [&]() { return nz0; }, [&]() { return (nz0 & ((db ^ int64_t{65535}) & int64_t{65535})); });
    if (al_eq(fpm_out, fpm) && (nz1 == nz0)) {
      return fpm_out;
    } else {
      return xav_fpm_nz_put(fpm_out, nz1);
    }
  } else if (wmask == int64_t{0}) {
    if (al_eq(fpm_out, fpm)) {
      return fpm_out;
    } else {
      return xav_fpm_nz_put(fpm_out, nz0);
    }
  } else {
    const auto nz1 = (nz0 & ((wmask ^ int64_t{65535}) & int64_t{65535}));
    if (al_eq(fpm_out, fpm) && (nz1 == nz0)) {
      return fpm_out;
    } else {
      return xav_fpm_nz_put(fpm_out, nz1);
    }
  }
}

/// Preserve only `keep-m` bits of must-nonzero GPR bitmask `fpm[42]` across a call.
[[nodiscard]] XaiFpMap xav_amir_nz_step_call(int64_t keep_m, XaiFpMap fpm_in, XaiFpMap fpm_out) {
  const auto nz1 = (xav_fpm_nz(fpm_in) & keep_m);
  if (al_eq(fpm_out, fpm_in) && (nz1 == xav_fpm_nz(fpm_in))) {
    return fpm_out;
  } else {
    return xav_fpm_nz_put(fpm_out, nz1);
  }
}

/// Identify a ZF-setting instruction before jcc `i0` in `[s, ...)` that proves register `r` nonzero on its `ZF=0` edge;
/// returns `(values r pol copies-p)` where `pol` is `"e"` or `"ne"` and `copies-p` is true when prior copies share `r != 0`.
// local
[[nodiscard]] std::tuple<int64_t, std::string, bool> xav_nz_guard_shape(XaiInstVec imap, int64_t s, int64_t i0) {
  const auto cc0 = al_nth(int64_t{1}, al_at(imap, i0));
  if (!(al_equal(cc0, "e") || al_equal(cc0, "ne"))) {
    return std::make_tuple(int64_t{-1}, "", false);
  } else {
    const auto k = xav_zero_guard_skip_xmm(imap, s, al_fx_sub(i0, int64_t{1}));
    if (k < s) {
      return std::make_tuple(int64_t{-1}, "", false);
    } else {
      const auto ins1 = al_at(imap, k);
      const auto op1 = al_head(ins1);
      if ((op1 == int64_t{28}) &&
        al_truthy(xav_reg_ok_p(xav_i1(ins1))) &&
        al_equal(xav_i1(ins1), xav_i2(ins1))) {
        return std::make_tuple(xav_i1(ins1), cc0, true);
      } else if ((op1 == int64_t{10}) &&
        al_truthy(xav_reg_ok_p(xav_i1(ins1))) &&
        al_equal(xav_i2(ins1), int64_t{0})) {
        return std::make_tuple(xav_i1(ins1), cc0, true);
      } else if (((op1 == int64_t{23}) ||
          (op1 == int64_t{24}) ||
          (op1 == int64_t{25}) ||
          (op1 == int64_t{26}) ||
          (op1 == int64_t{27})) &&
        al_truthy(xav_reg_ok_p(xav_i1(ins1))) &&
        al_truthy(xav_reg_ok_p(xav_i2(ins1)))) {
        return std::make_tuple(xav_i1(ins1), cc0, false);
      } else if (((op1 == int64_t{11}) ||
          (op1 == int64_t{12}) ||
          (op1 == int64_t{31}) ||
          (op1 == int64_t{32}) ||
          (op1 == int64_t{33})) &&
        al_truthy(xav_reg_ok_p(xav_i1(ins1))) &&
        al_is_int(xav_i2(ins1)) &&
        (!al_is_f64(xav_i2(ins1))) &&
        al_truthy(xav_i32_ok_p(xav_i2(ins1)))) {
        return std::make_tuple(xav_i1(ins1), cc0, false);
      } else if (((op1 == int64_t{34}) || (op1 == int64_t{35}) || (op1 == int64_t{36})) &&
        al_truthy(xav_reg_ok_p(xav_i1(ins1))) &&
        al_truthy(fixnump(xav_i2(ins1))) &&
        (!((xav_i2(ins1) & int64_t{63}) == int64_t{0}))) {
        return std::make_tuple(xav_i1(ins1), cc0, false);
      } else {
        return std::make_tuple(int64_t{-1}, "", false);
      }
    }
  }
}

/// Target block and GPR bitmask `(values blk mask)` proven nonzero on the `ZF=0` edge leaving block `[s, e)`, or
/// `(values -1 0)` when the block does not end in a recognized nonzero-proving `jcc`.
[[nodiscard]] std::tuple<int64_t, int64_t> xav_nz_guard_edge(XaiInstVec imap, int64_t s, int64_t e, XaiStrIntMap l2b, int64_t fall_blk, auto eq0) {
  const auto i0 = al_fx_sub(e, int64_t{1});
  if ((al_fx_sub(i0, int64_t{1}) < s) ||
    al_truthy([&]() -> AlVal {
      const auto op0 = al_head(al_at(imap, i0));
      return (!((op0 == int64_t{5}) || (op0 == int64_t{6})));
    }())) {
    return std::make_tuple(int64_t{-1}, int64_t{0});
  } else {
    const auto [r, pol, copies_p] = xav_nz_guard_shape(imap, s, i0);
    if (r < int64_t{0}) {
      return std::make_tuple(int64_t{-1}, int64_t{0});
    } else {
      const auto tgt = al_nth(int64_t{2}, al_at(imap, i0));
      const auto tk = xav_lbl_key(tgt);
      const auto blk = [&]() -> AlVal {
        if (al_equal(pol, "e")) {
          if (al_truthy(xav_trap_label_p(tgt)) || (al_has(l2b, tk) && (!(al_get(l2b, tk) == fall_blk)))) {
            return fall_blk;
          } else {
            return int64_t{-1};
          }
        } else if (al_equal(pol, "ne")) {
          if (al_has(l2b, tk) && (!(al_get(l2b, tk) == fall_blk))) {
            return al_get(l2b, tk);
          } else {
            return int64_t{-1};
          }
        } else {
          return int64_t{-1};
        }
      }();
      if (blk < int64_t{0}) {
        return std::make_tuple(int64_t{-1}, int64_t{0});
      } else {
        const auto mask = [&]() -> AlVal {
          if (al_truthy(copies_p)) {
            const auto k = xav_zero_guard_skip_xmm(imap, s, al_fx_sub(i0, int64_t{1}));
            const auto vids = xav_vid_sim_loop(imap, s, k, xav_eq_to_vids(eq0, int64_t{0}, AlMap{}), int64_t{16});
            const auto vr = al_map_get_or(vids, r, r);
            return (xav_vid_match_mask_loop(vids, vr, vr, int64_t{0}, int64_t{0}) | xav_bitm(r));
          } else {
            return xav_bitm(r);
          }
        }();
        return std::make_tuple(blk, mask);
      }
    }
  }
}

/// Set must-nonzero GPR bits `nz-m` inside `fpm[42]` on every edge entering `nz-blk`.
[[nodiscard]] XaiEdgeList xav_amir_mark_nz_edges(XaiEdgeList edges, int64_t nz_blk, int64_t nz_m, XaiEdgeList acc) {
  if (al_is_null(edges)) {
    return al_reverse(acc);
  } else {
    const auto ed = al_head(edges);
    const auto st = al_tail(ed);
    if (!(al_head(ed) == nz_blk)) {
      return xav_amir_mark_nz_edges(al_tail(edges), nz_blk, nz_m, al_cons(ed, acc));
    } else {
      const auto fpm = al_at_c<10>(st);
      const auto nz1 = (xav_fpm_nz(fpm) | nz_m);
      const auto nfpm = xav_fpm_nz_put(fpm, nz1);
      const auto nst = xav_amir_st_cfi_of(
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
          nfpm,
          al_at_c<11>(st),
          al_at_c<12>(st),
          al_at_c<13>(st)
        ),
        st
      );
      return xav_amir_mark_nz_edges(
        al_tail(edges),
        nz_blk,
        nz_m,
        al_cons(al_cons(al_head(ed), nst), acc)
      );
    }
  }
}

/// Call-clobbered dead-register mask (state slot 13) after one non-call instruction: overwriting a register clears its
/// bit, a computation from a dead register propagates it, and a reload from a `'clob` frame spill sets it.
// local
[[nodiscard]] int64_t xav_amir_clob_dead_mask(std::vector<AlVal> ins, auto prev_ins, int64_t c0, bool spill, int64_t rsp, bool framed, XaiRslotsMap rslots, XaiFpMap fpm, int64_t rmask, int64_t wmask) {
  const auto op = al_head(ins);
  const auto notw = ((wmask ^ int64_t{65535}) & int64_t{65535});
  if ((op == int64_t{2}) && (!spill)) {
    return (c0 & notw);
  } else if (op == int64_t{2}) {
    const auto be = al_if(framed, [&]() { return xav_fp_base_ea(xav_i2(ins), rsp, framed, fpm); }, [&]() { return nullptr; });
    const auto roff = al_if(al_is_int(be), [&]() { return al_fx_add(al_fx_add(be, xav_i3(ins)), int64_t{8}); }, [&]() { return int64_t{1}; });
    const auto clob_ld = (((roff & int64_t{7}) == int64_t{0}) && al_eq(xav_rs_get(rslots, roff), al_sym("clob")));
    if (al_truthy(clob_ld)) {
      return ((c0 & notw) | xav_bitm(xav_i1(ins)));
    } else {
      return (c0 & notw);
    }
  } else if (c0 == int64_t{0}) {
    return int64_t{0};
  } else if ((op == int64_t{9}) || (op == int64_t{59}) || (wmask == int64_t{0})) {
    return c0;
  } else if ((op == int64_t{4}) ||
    (op == int64_t{15}) ||
    (op == int64_t{16}) ||
    (op == int64_t{70}) ||
    (op == int64_t{80}) ||
    (op == int64_t{93}) ||
    (op == int64_t{260}) ||
    (op == int64_t{271}) ||
    (op == int64_t{272}) ||
    al_truthy(xav_amir_setcc_zext_p(ins, prev_ins)) ||
    (((op == int64_t{24}) || (op == int64_t{27}) || (op == int64_t{163})) &&
      al_equal(xav_i1(ins), xav_i2(ins)))) {
    return (c0 & notw);
  } else if (op == int64_t{1}) {
    if ((c0 & xav_bitm(xav_i2(ins))) == int64_t{0}) {
      return (c0 & notw);
    } else {
      return ((c0 & notw) | xav_bitm(xav_i1(ins)));
    }
  } else if (xav_amir_bsx_nz_p(ins, fpm)) {
    if ((c0 & xav_bitm(xav_i2(ins))) == int64_t{0}) {
      return (c0 & notw);
    } else {
      return ((c0 & notw) | xav_bitm(xav_i1(ins)));
    }
  } else if (al_truthy(xav_amir_bsx_cmove_p(ins, prev_ins))) {
    if ((c0 & (xav_bitm(xav_i2(prev_ins)) | xav_bitm(xav_i3(ins)))) == int64_t{0}) {
      return (c0 & notw);
    } else {
      return ((c0 & notw) | xav_bitm(xav_i2(ins)));
    }
  } else if (op == int64_t{76}) {
    if ((c0 & (xav_bitm(xav_i2(ins)) | xav_bitm(xav_i3(ins)))) == int64_t{0}) {
      return c0;
    } else {
      return (c0 | xav_bitm(xav_i2(ins)));
    }
  } else if (!((rmask & c0) == int64_t{0})) {
    return ((c0 & notw) | wmask);
  } else {
    return (c0 & notw);
  }
}

/// Multi-value publication word (state slot 13, `count | 8*bad`) after one non-call instruction: `(71 216 r)` and
/// `(150 216 imm)` set the count (from r's proven bound, else 4), `(71 224 r)` with r the caller's post-return rsp
/// publishes it (bad when a needed register is dead, xav-amir-mv-need-mask), a later dead write into a needed register
/// marks it bad, and `syscall` or `(150 224 0)` withdraws it.
// local
[[nodiscard]] int64_t xav_amir_mv_pub_word(std::vector<AlVal> ins, int64_t mv0, int64_t c1, int64_t rsp, bool framed, XaiFpMap fpm, XaiIntIntMap ubnds, int64_t um, int64_t wmask) {
  const auto op = al_head(ins);
  const auto mv0k = (mv0 & int64_t{7});
  const auto mv0bad = (mv0 & int64_t{8});
  const auto pub_p = ((op == int64_t{71}) &&
    al_equal(xav_i1(ins), int64_t{224}) &&
    al_equal(xav_fp_base_ea(xav_i2(ins), rsp, framed, fpm), int64_t{8}));
  const auto chk_k = [&]() -> AlVal {
    if (al_truthy(pub_p)) {
      if (mv0k >= int64_t{2}) {
        return mv0k;
      } else {
        return int64_t{4};
      }
    } else {
      return mv0k;
    }
  }();
  const auto need = xav_amir_mv_need_mask(chk_k);
  const auto bad_now = [&]() -> AlVal {
    if ((need > int64_t{0}) &&
      ((al_truthy(pub_p) && (!((c1 & need) == int64_t{0}))) ||
        ((mv0k > int64_t{1}) && (!((c1 & (wmask & need)) == int64_t{0}))))) {
      return int64_t{8};
    } else {
      return int64_t{0};
    }
  }();
  if ((op == int64_t{71}) && al_equal(xav_i1(ins), int64_t{216})) {
    const auto r = xav_i2(ins);
    const auto ub = [&]() -> AlVal {
      if (al_truthy(fixnump(r)) &&
        (r >= int64_t{0}) &&
        (r < int64_t{16}) &&
        (!((um & xav_bitm(r)) == int64_t{0}))) {
        return al_get(ubnds, r);
      } else {
        return int64_t{0};
      }
    }();
    return ([&]() -> AlVal {
      if (ub <= int64_t{0}) {
        return int64_t{4};
      } else if (al_fx_sub(ub, int64_t{1}) > int64_t{4}) {
        return int64_t{4};
      } else {
        return al_fx_sub(ub, int64_t{1});
      }
    }() | mv0bad);
  } else if ((op == int64_t{150}) && al_equal(xav_i1(ins), int64_t{216})) {
    const auto iv = xav_i2(ins);
    return ([&]() -> AlVal {
      if (!al_truthy(fixnump(iv))) {
        return int64_t{4};
      } else if (iv <= int64_t{1}) {
        return int64_t{0};
      } else if (iv > int64_t{4}) {
        return int64_t{4};
      } else {
        return iv;
      }
    }() | mv0bad);
  } else if (al_truthy(pub_p)) {
    return (chk_k | (mv0bad | bad_now));
  } else if ((op == int64_t{53}) ||
    ((op == int64_t{150}) &&
      al_equal(xav_i1(ins), int64_t{224}) &&
      al_equal(xav_i2(ins), int64_t{0}))) {
    return int64_t{0};
  } else {
    return (mv0k | (mv0bad | bad_now));
  }
}

/// True when `ins` spills a call-clobbered dead register (mask `c0`) into an aligned frame slot at or below rbp-16,
/// the store xav-amir-update-vkind tags `'clob` in rslots (and xav-amir-clob-dead-err allows).
[[nodiscard]] bool xav_amir_clob_spill_p(std::vector<AlVal> ins, int64_t c0, int64_t rsp, bool framed, XaiFpMap fpm) {
  return ((al_head(ins) == int64_t{3}) &&
    framed &&
    (!(c0 == int64_t{0})) &&
    (!((c0 & xav_bitm(xav_i3(ins))) == int64_t{0})) &&
    al_truthy([&]() -> AlVal {
      const auto be = xav_fp_base_ea(xav_i1(ins), rsp, framed, fpm);
      return al_and(
        al_is_int(be),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto roff = al_fx_add(al_fx_add(be, xav_i2(ins)), int64_t{8});
            return (((roff & int64_t{7}) == int64_t{0}) && (roff <= int64_t{-16}));
          }();
        }
      );
    }()));
}

/// Advance the call-clobber fields of packed slot-13 word `cd` (bits 0..15 dead GPR mask, 16..19 multi-value publication
/// word, bit 20 sticky `'clob`-spill marker) across one non-call instruction while preserving R2-03 bits 21..55 untouched.
[[nodiscard]] int64_t xav_amir_clob_dead_step(std::vector<AlVal> ins, auto prev_ins, int64_t rsp, bool framed, XaiRslotsMap rslots, XaiFpMap fpm, int64_t cd, XaiIntIntMap ubnds, int64_t um, int64_t rmask, int64_t wmask) {
  const auto op = al_head(ins);
  if (((cd & int64_t{2097151}) == int64_t{0}) &&
    (!((op == int64_t{71}) || (op == int64_t{150})))) {
    return cd;
  } else {
    const auto c0 = xav_cd_dead(cd);
    const auto spill = (!((cd & int64_t{1048576}) == int64_t{0}));
    const auto c1 = [&]() -> AlVal {
      if ((c0 == int64_t{0}) && (!(al_truthy(spill) && (op == int64_t{2})))) {
        return int64_t{0};
      } else {
        return xav_amir_clob_dead_mask(
          ins,
          prev_ins,
          c0,
          al_truthy(spill),
          rsp,
          framed,
          rslots,
          fpm,
          rmask,
          wmask
        );
      }
    }();
    const auto mv0 = xav_cd_mv(cd);
    const auto mv1 = al_if(((mv0 == int64_t{0}) && (!((op == int64_t{71}) || (op == int64_t{150})))), [&]() { return int64_t{0}; }, [&]() { return xav_amir_mv_pub_word(ins, mv0, c1, rsp, framed, fpm, ubnds, um, wmask); });
    const auto sp1 = [&]() -> AlVal {
      if (al_truthy(spill) ||
        ((!(c0 == int64_t{0})) && xav_amir_clob_spill_p(ins, c0, rsp, framed, fpm))) {
        return int64_t{1048576};
      } else {
        return int64_t{0};
      }
    }();
    if ((c1 == c0) && (mv1 == mv0) && (sp1 == (cd & int64_t{1048576}))) {
      return cd;
    } else {
      return xav_cd_pack(c1, mv1, (sp1 | (cd & int64_t{288230376149614592LL})));
    }
  }
}

/// True when some 8-byte frame slot from `slot` (8-aligned) below the rbp-relative end `hi` is a `'clob` spill.
// local
[[nodiscard]] bool xav_amir_clob_slots_p(XaiRslotsMap rslots, int64_t slot, int64_t hi) {
  if (slot >= hi) {
    return false;
  } else if (al_eq(xav_rs_get(rslots, slot), al_sym("clob"))) {
    return true;
  } else {
    return xav_amir_clob_slots_p(rslots, al_fx_add(slot, int64_t{8}), hi);
  }
}

/// True when some 8-byte frame slot overlapping the rbp-relative byte range `[roff, roff + w)` is a `'clob` spill.
// local
[[nodiscard]] bool xav_amir_clob_range_p(XaiRslotsMap rslots, int64_t roff, int64_t w) {
  return xav_amir_clob_slots_p(rslots, (roff & int64_t{-8}), al_fx_add(roff, w));
}

/// While some frame slot may hold a `'clob` spill (state slot 13 bit 20), only an aligned qword `mov` or `movsd` store
/// may touch it: a reload (`2`, which marks its destination dead) or a full 8-byte overwrite (`3`, `142`, `96`). A partial,
/// vector load, wider SIMD, atomic, SIB, `pop` or `rep movs` access, or a load through a frame address of unknown offset,
/// could rebuild the dead value unmarked.
[[nodiscard]] std::string xav_amir_clob_slot_err(std::vector<AlVal> ins, int64_t mkind, int64_t base, int64_t disp, int64_t width, int64_t rsp, bool framed, XaiFpMap fpm, XaiRslotsMap rslots) {
  const auto op = al_head(ins);
  if (!framed) {
    return "";
  } else if ((mkind == int64_t{6}) || (mkind == int64_t{7})) {
    if (al_is_null(xav_fp_base_ea(base, rsp, framed, fpm)) &&
      al_is_null(xav_fp_base_ea(
        al_if((mkind == int64_t{6}), [&]() { return xav_i3(ins); }, [&]() { return xav_i2(ins); }),
        rsp,
        framed,
        fpm
      ))) {
      return "";
    } else {
      return "SIB access through a frame address while a call-clobbered spill is live";
    }
  } else if ((op == int64_t{54}) || (op == int64_t{55})) {
    if (al_is_null(xav_fp_base_ea(int64_t{6}, rsp, framed, fpm)) &&
      al_is_null(xav_fp_base_ea(int64_t{7}, rsp, framed, fpm))) {
      return "";
    } else {
      return "rep movs over the frame while a call-clobbered spill is live";
    }
  } else if ((op == int64_t{243}) || (op == int64_t{244})) {
    if (al_is_null(xav_fp_base_ea(int64_t{7}, rsp, framed, fpm))) {
      return "";
    } else {
      return "rep stos over the frame while a call-clobbered spill is live";
    }
  } else if (op == int64_t{19}) {
    if (xav_amir_clob_range_p(rslots, al_fx_add(rsp, int64_t{8}), int64_t{8})) {
      return "pop of a call-clobbered spill slot";
    } else {
      return "";
    }
  } else if ((mkind >= int64_t{1}) && (mkind <= int64_t{5})) {
    const auto be = xav_fp_base_ea(base, rsp, framed, fpm);
    if (al_eq(be, al_sym("raw"))) {
      return "frame access of unknown offset while a call-clobbered spill is live";
    } else if (!al_is_int(be)) {
      return "";
    } else {
      const auto roff = al_fx_add(al_fx_add(be, disp), int64_t{8});
      if (!(xav_amir_clob_range_p(rslots, roff, width))) {
        return "";
      } else if (((op == int64_t{2}) || (op == int64_t{3}) || (op == int64_t{142}) || (op == int64_t{96})) &&
        (width == int64_t{8}) &&
        ((roff & int64_t{7}) == int64_t{0})) {
        return "";
      } else {
        return "partial, vector or atomic access to a call-clobbered spill slot";
      }
    }
  } else {
    return "";
  }
}

/// Reject a dangerous use of a call-clobbered dead register (mask `c0`, state slot 13): a memory access through it, an escape
/// store (an aligned qword frame spill is allowed and tracked as `'clob`), an indirect branch, `rep movs` or `syscall`.
[[nodiscard]] std::string xav_amir_clob_dead_err(std::vector<AlVal> ins, int64_t mkind, int64_t base, int64_t rsp, bool framed, XaiFpMap fpm, int64_t c0) {
  if (c0 == int64_t{0}) {
    return "";
  } else {
    const auto op = al_head(ins);
    const auto esc = xav_amir_escape_src(ins);
    const auto frame_spill_p = al_and(
      (op == int64_t{3}),
      [&]() -> AlVal {
        return al_and(
          framed,
          [&]() -> AlVal {
            return [&]() -> AlVal {
              const auto be = xav_fp_base_ea(xav_i1(ins), rsp, framed, fpm);
              return al_and(
                al_is_int(be),
                [&]() -> AlVal {
                  return [&]() -> AlVal {
                    const auto roff = al_fx_add(al_fx_add(be, xav_i2(ins)), int64_t{8});
                    return (((roff & int64_t{7}) == int64_t{0}) && (roff <= int64_t{-16}));
                  }();
                }
              );
            }();
          }
        );
      }
    );
    if ((mkind >= int64_t{1}) && (mkind <= int64_t{5}) && (!((c0 & xav_bitm(base)) == int64_t{0}))) {
      return al_cat("memory access through call-clobbered register ", xav_reg_name(base));
    } else if ((mkind == int64_t{6}) &&
      ((!((c0 & xav_bitm(xav_i2(ins))) == int64_t{0})) ||
        (!((c0 & xav_bitm(xav_i3(ins))) == int64_t{0})))) {
      return "SIB load through call-clobbered register";
    } else if ((mkind == int64_t{7}) &&
      ((!((c0 & xav_bitm(xav_i1(ins))) == int64_t{0})) ||
        (!((c0 & xav_bitm(xav_i2(ins))) == int64_t{0})))) {
      return "SIB store through call-clobbered register";
    } else if ((esc >= int64_t{0}) &&
      (!al_truthy(frame_spill_p)) &&
      (!((c0 & xav_bitm(esc)) == int64_t{0}))) {
      return al_cat("call-clobbered register ", xav_reg_name(esc), " escapes register file");
    } else if (((op == int64_t{54}) || (op == int64_t{55})) && (!((c0 & int64_t{194}) == int64_t{0}))) {
      return "rep movs through call-clobbered rcx/rsi/rdi";
    } else if (((op == int64_t{243}) || (op == int64_t{244})) && (!((c0 & int64_t{131}) == int64_t{0}))) {
      return "rep stos through call-clobbered rax/rcx/rdi";
    } else if ((op == int64_t{53}) && (!((c0 & int64_t{1989}) == int64_t{0}))) {
      return "call-clobbered register passed to syscall";
    } else {
      return "";
    }
  }
}

/// Check a rt_tail_guard transfer at `idx` of `imap`: every register its guarded tail callee may read on entry (the
/// callee's live-on-entry mask when the same-block `lea-rip r11` names a user function, rax/rdi/rsi for the rt_b_apply
/// and rt_b_funcall dispatchers, otherwise rax/r10 plus the closure arity proven by a `(2 r clo 12) (10 r K)` check, all
/// six SysV arguments when unproven) must not be a call-clobbered dead register (r11 itself is checked as an argument).
[[nodiscard]] std::string xav_amir_tg_clob_err(XaiAmirSt st, XaiInstVec imap, AlVal rt_tbls, std::string fn_name, int64_t idx) {
  const auto c0 = xav_cd_dead(al_at_c<13>(st));
  if (c0 == int64_t{0}) {
    return "";
  } else {
    const auto tg_lbl = xav_amir_tg_target(imap, al_fx_sub(idx, int64_t{1}), int64_t{12});
    const auto m = [&]() -> AlVal {
      if (al_equal(tg_lbl, "rt_b_apply") || al_equal(tg_lbl, "rt_b_funcall")) {
        return int64_t{193};
      } else if (al_is_str(tg_lbl) && (!(al_string_eq_at(tg_lbl, int64_t{0}, "rt_")))) {
        return (int64_t{1} | xav_amir_user_callee_mask(tg_lbl, rt_tbls));
      } else {
        return (int64_t{1025} | xav_amir_clo_arity_mask(imap, al_fx_sub(idx, int64_t{1}), int64_t{11}));
      }
    }();
    const auto bad = (c0 & (m & int64_t{63487}));
    if (bad == int64_t{0}) {
      return "";
    } else {
      return al_cat(fn_name, "@", al_str(idx), ": call-clobbered register ", xav_reg_name(xav_first_bit_loop(bad, int64_t{0})), " forwarded through rt_tail_guard to ", al_if(al_is_str(tg_lbl), [&]() { return tg_lbl; }, [&]() { return "<dynamic>"; }));
    }
  }
}

/// Reject R2-03 address-derived or raw allocation pointers (`amask`, `aux.untag`, `cd.adr`) across interprocedural
/// transfers (`ret`, direct user calls/tail-jumps, indirect `call-r`/`jmp-r`, and closure/tail-guard dispatchers).
[[nodiscard]] std::string xav_amir_transfer_adr_err(std::vector<AlVal> ins, int64_t op, XaiAmirSt st, XaiInstVec imap, bool jtl, AlVal rt_tbls, std::string fn_name, int64_t idx) {
  if (!((op == int64_t{21}) ||
    (op == int64_t{9}) ||
    (op == int64_t{59}) ||
    ((op == int64_t{60}) && (!jtl)) ||
    ((op >= int64_t{5}) && (op <= int64_t{8})))) {
    return "";
  } else {
    const auto adr_m = xav_amir_transfer_adr_mask(st);
    if ((adr_m & int64_t{4095}) == int64_t{0}) {
      return "";
    } else if (op == int64_t{21}) {
      const auto mvk = (xav_cd_mv(al_at_c<13>(st)) & int64_t{7});
      const auto e0 = al_if(al_truthy(xav_str_ends_with_p(fn_name, "$f64")), [&]() { return ""; }, [&]() { return xav_amir_adr_mask_err(int64_t{1}, adr_m, "<return>", fn_name, idx); });
      if ((!(al_equal(e0, ""))) || (mvk < int64_t{2})) {
        return e0;
      } else {
        return xav_amir_adr_mask_err(xav_amir_mv_need_mask(mvk), adr_m, "<mv-return>", fn_name, idx);
      }
    } else if ((op == int64_t{59}) || (op == int64_t{60})) {
      if (al_truthy(fixnump(xav_i1(ins)))) {
        const auto treg = xav_i1(ins);
        const auto tb = xav_bitm(treg);
        const auto elbl_p = (!((al_map_get_or(al_at_c<10>(st), int64_t{37}, int64_t{0}) & tb) == int64_t{0}));
        const auto am = (xav_amir_clo_arity_mask(imap, al_fx_sub(idx, int64_t{1}), treg) & (tb ^ int64_t{-1}));
        const auto m = al_if(al_truthy(elbl_p), [&]() { return am; }, [&]() { return (am | tb); });
        return xav_amir_adr_mask_err(m, adr_m, nullptr, fn_name, idx);
      } else {
        return "";
      }
    } else {
      const auto tgt = al_if(((op == int64_t{5}) || (op == int64_t{6})), [&]() { return xav_i2(ins); }, [&]() { return xav_i1(ins); });
      if (!al_is_str(tgt)) {
        return "";
      } else if (!(al_string_eq_at(tgt, int64_t{0}, "rt_"))) {
        return xav_amir_adr_mask_err(xav_amir_user_callee_mask(tgt, rt_tbls), adr_m, tgt, fn_name, idx);
      } else if (al_equal(tgt, "rt_call_clo")) {
        return xav_amir_adr_mask_err(
          (xav_amir_staged_cnt_pos_p(st, int64_t{6}) ? int64_t{192} : int64_t{196}),
          adr_m,
          tgt,
          fn_name,
          idx
        );
      } else if (al_equal(tgt, "rt_call_clo_vec")) {
        return xav_amir_adr_mask_err(int64_t{1220}, adr_m, tgt, fn_name, idx);
      } else if (al_equal(tgt, "rt_alloc_clo")) {
        return xav_amir_adr_mask_err(int64_t{198}, adr_m, tgt, fn_name, idx);
      } else if (al_equal(tgt, "rt_tail_guard_chk")) {
        return xav_amir_adr_mask_err(int64_t{2049}, adr_m, tgt, fn_name, idx);
      } else if (al_equal(tgt, "rt_tail_guard")) {
        const auto tg_lbl = xav_amir_tg_target(imap, al_fx_sub(idx, int64_t{1}), int64_t{12});
        const auto m = [&]() -> AlVal {
          if (al_equal(tg_lbl, "rt_b_apply") || al_equal(tg_lbl, "rt_b_funcall")) {
            return int64_t{193};
          } else if (al_is_str(tg_lbl) && (!(al_string_eq_at(tg_lbl, int64_t{0}, "rt_")))) {
            return (int64_t{1} | xav_amir_user_callee_mask(tg_lbl, rt_tbls));
          } else {
            return (int64_t{1025} | xav_amir_clo_arity_mask(imap, al_fx_sub(idx, int64_t{1}), int64_t{11}));
          }
        }();
        return xav_amir_adr_mask_err(
          (int64_t{2049} | (m & int64_t{63487})),
          adr_m,
          al_if(al_is_str(tg_lbl), [&]() { return tg_lbl; }, [&]() { return tgt; }),
          fn_name,
          idx
        );
      } else {
        return "";
      }
    }
  }
}

/// True when bit `r` of the 16-bit mask at bit offset `sh` of the packed CFI word `w` is set.
[[nodiscard]] bool xav_cfi_has_p(int64_t w, int64_t sh, int64_t r) {
  return ((r >= int64_t{0}) && (r < int64_t{16}) && (!((al_shr(w, sh) & xav_bit(r)) == int64_t{0})));
}

/// `cfa` word `a` with GPR `d` re-marked: forged `f`, static-derived `s`, exact user entry address `e`.
[[nodiscard]] int64_t xav_cfa_put(int64_t a, int64_t d, bool f, bool s, bool e) {
  const auto bt = xav_bit(d);
  const auto clr = (a & ((bt | (al_shl(bt, int64_t{16}) | al_shl(bt, int64_t{32}))) ^ int64_t{-1}));
  return (clr | (al_if(f, [&]() { return bt; }, [&]() { return int64_t{0}; }) | (al_if(s, [&]() { return al_shl(bt, int64_t{16}); }, [&]() { return int64_t{0}; }) | al_if(e, [&]() { return al_shl(bt, int64_t{32}); }, [&]() { return int64_t{0}; }))));
}

/// `cfb` word `b` with GPR `d` re-marked: guarded closure `g`, closure code word `w`, current fuel `fl`, current fuel
/// minus a positive immediate `fd` (rax..r11 only).
[[nodiscard]] int64_t xav_cfb_put(int64_t b, int64_t d, bool g, bool w, bool fl, bool fd) {
  const auto bt = xav_bit(d);
  const auto bd = al_if((d < int64_t{12}), [&]() { return al_shl(bt, int64_t{48}); }, [&]() { return int64_t{0}; });
  const auto clr = (b & ((bt | (al_shl(bt, int64_t{16}) | (al_shl(bt, int64_t{32}) | bd))) ^ int64_t{-1}));
  return (clr | (al_if(g, [&]() { return bt; }, [&]() { return int64_t{0}; }) | (al_if(w, [&]() { return al_shl(bt, int64_t{16}); }, [&]() { return int64_t{0}; }) | (al_if(fl, [&]() { return al_shl(bt, int64_t{32}); }, [&]() { return int64_t{0}; }) | al_if((fd && (d < int64_t{12})), [&]() { return bd; }, [&]() { return int64_t{0}; })))));
}

/// F/S bits (1 forged, 2 static-derived) of the memory word at key `k` of map `m`: 3 for the fail-closed 'all.
[[nodiscard]] int64_t xav_cfm_get(auto m, int64_t k) {
  if (al_is_null(m)) {
    return int64_t{0};
  } else if (al_eq(m, al_sym("all"))) {
    return int64_t{3};
  } else {
    return al_narrow<int64_t>(al_map_get_or(m, k, int64_t{0}));
  }
}

/// Memory map `m` with the word at key `k` set to F/S bits `v`, removed when 0; 'all stays 'all.
[[nodiscard]] AlVal xav_cfm_put(auto m, int64_t k, int64_t v) {
  if (al_eq(m, al_sym("all"))) {
    return m;
  } else if (v == int64_t{0}) {
    if (al_is_null(m)) {
      return m;
    } else if (!(al_has(m, k))) {
      return m;
    } else if (al_len(m) == int64_t{1}) {
      return nullptr;
    } else {
      return al_del(m, k);
    }
  } else if (al_is_null(m)) {
    return al_put(AlMap{}, k, v);
  } else if (al_map_get_or(m, k, int64_t{0}) == v) {
    return m;
  } else {
    return al_put(m, k, v);
  }
}

/// Memory map `m` with every aligned word from key `k` (8-aligned) below `end` marked forged.
// local
[[nodiscard]] AlVal xav_cfm_taint_loop(auto m, int64_t k, int64_t end) {
  if (k >= end) {
    return m;
  } else {
    return xav_cfm_taint_loop(
      xav_cfm_put(m, k, ((xav_cfm_get(m, k) & int64_t{3}) | int64_t{1})),
      al_fx_add(k, int64_t{8}),
      end
    );
  }
}

/// Join of two memory maps at a CFG merge: the union of their words, each with the union of its F/S bits; `a`
/// itself when it already covers `b`.
[[nodiscard]] AlVal xav_cfm_merge(auto a, auto b) {
  if (al_eq(a, b)) {
    return a;
  } else if (al_eq(a, al_sym("all")) || al_eq(b, al_sym("all"))) {
    return al_sym("all");
  } else if (al_is_null(b)) {
    return xav_cfm_drop_g(a, al_map_keys(a), a);
  } else if (al_is_null(a)) {
    return xav_cfm_drop_g(b, al_map_keys(b), b);
  } else {
    const auto res = xav_cfm_merge_loop(al_map_keys(a), a, b, xav_cfm_merge_loop(al_map_keys(b), b, a, a));
    if (al_len(res) == int64_t{0}) {
      return nullptr;
    } else {
      return res;
    }
  }
}

/// Fold the words of keys `ks` of map `b` into `acc` (xav-cfm-merge against the other side `o`): F/S bits unite and
/// the guarded-closure bit 4 survives only where both sides carry it.
// local
[[nodiscard]] AlVal xav_cfm_merge_loop(std::vector<AlVal> ks, auto b, auto o, auto acc) {
  if (al_list_empty(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    const auto old = al_map_get_or(acc, k, int64_t{0});
    const auto vb = al_get(b, k);
    const auto v = (((old | vb) & int64_t{3}) | ((vb & al_map_get_or(o, k, int64_t{0})) & int64_t{4}));
    return xav_cfm_merge_loop(
      al_tail(ks),
      b,
      o,
      [&]() -> AlVal {
        if (v == old) {
          return acc;
        } else if (v == int64_t{0}) {
          return al_del(acc, k);
        } else {
          return al_put(acc, k, v);
        }
      }()
    );
  }
}

/// Map `m` without the guarded-closure bit 4 on keys `ks` (a merge with a side that marks nothing), `m0` itself when
/// none carried it.
// local
[[nodiscard]] AlVal xav_cfm_drop_g(auto m0, std::vector<AlVal> ks, auto m) {
  if (al_list_empty(ks)) {
    if (al_len(m) == int64_t{0}) {
      return nullptr;
    } else {
      return m;
    }
  } else {
    const auto v = al_get(m, al_head(ks));
    return xav_cfm_drop_g(
      m0,
      al_tail(ks),
      [&]() -> AlVal {
        if ((v & int64_t{4}) == int64_t{0}) {
          return m;
        } else if (v == int64_t{4}) {
          return al_del(m, al_head(ks));
        } else {
          return al_put(m, al_head(ks), (v & int64_t{3}));
        }
      }()
    );
  }
}

/// True when the memory maps `a` and `b` mark the same words with the same bits.
[[nodiscard]] bool xav_cfm_eq_p(auto a, auto b) {
  if (al_eq(a, b)) {
    return true;
  } else if (al_is_null(a) || al_is_null(b) || al_eq(a, al_sym("all")) || al_eq(b, al_sym("all"))) {
    return false;
  } else if (!(al_len(a) == al_len(b))) {
    return false;
  } else {
    return xav_cfm_eq_loop(al_map_keys(a), a, b);
  }
}

/// True when every key of `ks` maps to the same bits in `a` and `b`.
// local
[[nodiscard]] bool xav_cfm_eq_loop(std::vector<AlVal> ks, auto a, auto b) {
  if (al_list_empty(ks)) {
    return true;
  } else if (!(al_get(a, al_head(ks)) == al_map_get_or(b, al_head(ks), int64_t{-1}))) {
    return false;
  } else {
    return xav_cfm_eq_loop(al_tail(ks), a, b);
  }
}

/// State `st` with CFI words `a`, `b`, memory map `m` and environment word `e` (slots 14..17), `st` itself when they
/// are unchanged.
[[nodiscard]] XaiAmirSt xav_amir_st_cfie(XaiAmirSt st, int64_t a, int64_t b, auto m, int64_t e) {
  if ((al_at_c<14>(st) == a) &&
    (al_at_c<15>(st) == b) &&
    al_eq(al_at_c<16>(st), m) &&
    (al_at_c<17>(st) == e)) {
    return st;
  } else {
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
      a,
      b,
      m,
      e,
    };
  }
}

/// State `st` with CFI words `a`, `b` and memory map `m` (slots 14..16) and its environment word kept, minus every WR
/// code word `b` no longer marks W (WR is a subset of W).
[[nodiscard]] XaiAmirSt xav_amir_st_cfi(XaiAmirSt st, int64_t a, int64_t b, auto m) {
  return xav_amir_st_cfie(
    st,
    a,
    b,
    m,
    (al_at_c<17>(st) & (int64_t{4294967296LL} | (int64_t{65535} | (b & int64_t{4294901760LL}))))
  );
}

/// True when environment word `e` (slot 17) carries EN: r10 is still the very closure the function was entered with.
[[nodiscard]] bool xav_cfe_en_p(int64_t e) {
  return (!((e & int64_t{4294967296LL}) == int64_t{0}));
}

/// State `dst` carrying the CFI slots of `src`.
[[nodiscard]] XaiAmirSt xav_amir_st_cfi_of(XaiAmirSt dst, XaiAmirSt src) {
  return xav_amir_st_cfie(
    dst,
    al_at_c<14>(src),
    al_at_c<15>(src),
    al_at_c<16>(src),
    al_at_c<17>(src)
  );
}

/// CFI slots joined at a CFG merge of `old` and `new`: (values cfa cfb cfm cfe), F and S by union, the rest by
/// intersection.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xav_amir_cfi_join(XaiAmirSt old, XaiAmirSt new_) {
  const auto a1 = al_at_c<14>(old);
  const auto a2 = al_at_c<14>(new_);
  return std::make_tuple((((a1 | a2) & int64_t{4294967295LL}) | ((a1 & a2) & al_shl(int64_t{65535}, int64_t{32}))), (al_at_c<15>(old) & al_at_c<15>(new_)), xav_cfm_merge(al_at_c<16>(old), al_at_c<16>(new_)), (al_at_c<17>(old) & al_at_c<17>(new_)));
}

/// True when GPR `r` of state `st` may hold a real closure if its low 3 bits are the tag 4: not forged, a value kind
/// (tagged or any), no fresh allocation and no frame, thread-context, local code label or label address provenance.
[[nodiscard]] bool xav_amir_cfi_elig_p(XaiAmirSt st, int64_t r) {
  const auto fpm = al_at_c<10>(st);
  const auto k = xav_vk_get(al_at_c<5>(st), r);
  return ((r >= int64_t{0}) &&
    (r < int64_t{16}) &&
    (!(r == int64_t{4})) &&
    (!(r == int64_t{5})) &&
    (!(r == int64_t{12})) &&
    (!(r == int64_t{13})) &&
    (!(xav_cfi_has_p(al_at_c<14>(st), int64_t{0}, r))) &&
    ((k == int64_t{1}) || (k == int64_t{3})) &&
    ((al_at_c<3>(st) & xav_bit(r)) == int64_t{0}) &&
    ((al_len(fpm) == int64_t{0}) ||
      ((!(al_has(fpm, r))) &&
        (!(al_has(fpm, al_fx_add(r, int64_t{16})))) &&
        (((al_map_get_or(fpm, int64_t{36}, int64_t{0}) | al_map_get_or(fpm, int64_t{37}, int64_t{0})) & xav_bit(r)) == int64_t{0}))));
}

/// Memory-map key of the word at `[base+disp]` in state `st`: its entry-rsp-relative frame address, 2^40 plus its
/// thread-context offset through the exact TC base, or nil (heap or other untracked memory, or an unknown offset).
[[nodiscard]] AlVal xav_amir_cfi_mem_key(XaiAmirSt st, int64_t base, auto disp) {
  const auto fpm = al_at_c<10>(st);
  const auto be = xav_fp_base_ea(base, al_at_c<0>(st), xav_flag_pm(al_at_c<2>(st), int64_t{1}), fpm);
  const auto p = xav_fpm_tc_prov(fpm, base);
  if (!(al_is_int(disp) && (disp >= int64_t{-1000000000}) && (disp <= int64_t{1000000000}))) {
    return nullptr;
  } else if (al_is_int(be)) {
    return al_fx_add(be, disp);
  } else if (al_is_pair(p) && al_eq(al_head(p), al_sym("tcb")) && al_is_int(al_tail(p))) {
    return al_fx_add(int64_t{1099511627776LL}, al_fx_add(al_tail(p), disp));
  } else {
    return nullptr;
  }
}

/// F/S bits of the qword a load of `[base+disp]` reads in state `st`: an aligned frame word or a thread-context value
/// word its memory-map bits (every raw TC word, the fuel included, is forged), a frame or TC address of unknown offset
/// forged, a word read through a static-data-derived base forged (string bytes and constant pools are no values), and
/// any other heap word clean (the memory-trust boundary: words stored to the heap are not tracked).
[[nodiscard]] int64_t xav_amir_cfi_load_bits(XaiAmirSt st, int64_t base, auto disp) {
  const auto fpm = al_at_c<10>(st);
  const auto be = xav_fp_base_ea(base, al_at_c<0>(st), xav_flag_pm(al_at_c<2>(st), int64_t{1}), fpm);
  const auto p = xav_fpm_tc_prov(fpm, base);
  if (!(al_is_int(disp) && (disp >= int64_t{-1000000000}) && (disp <= int64_t{1000000000}))) {
    return int64_t{1};
  } else if (al_is_int(be)) {
    const auto ea = al_fx_add(be, disp);
    if ((ea & int64_t{7}) == int64_t{0}) {
      return xav_cfm_get(al_at_c<16>(st), ea);
    } else {
      return int64_t{1};
    }
  } else if (!al_is_null(be)) {
    return int64_t{1};
  } else if (!al_is_null(p)) {
    if (al_is_pair(p) &&
      al_eq(al_head(p), al_sym("tcb")) &&
      al_is_int(al_tail(p)) &&
      al_truthy(xav_tc_value_off_p(al_fx_add(al_tail(p), disp)))) {
      return xav_cfm_get(
        al_at_c<16>(st),
        al_fx_add(int64_t{1099511627776LL}, al_fx_add(al_tail(p), disp))
      );
    } else {
      return int64_t{1};
    }
  } else if (xav_cfi_has_p(al_at_c<14>(st), int64_t{16}, base)) {
    return int64_t{1};
  } else {
    return int64_t{0};
  }
}

/// True when a qword SIB load `[base + idx*k]` in state `st` may read a forged word: a frame or thread-context base or
/// index (those words are tracked only at exact offsets), or a static-data or constant-derived base (string bytes,
/// constant pools, absolute addresses); the index is an offset, so a constant index into a value stays clean.
// local
[[nodiscard]] bool xav_amir_cfi_sib_forged_p(XaiAmirSt st, int64_t base, int64_t idx) {
  const auto fpm = al_at_c<10>(st);
  const auto rsp = al_at_c<0>(st);
  const auto framed = xav_flag_pm(al_at_c<2>(st), int64_t{1});
  return ((!(al_is_null(xav_fp_base_ea(base, rsp, framed, fpm)))) ||
    (!(al_is_null(xav_fp_base_ea(idx, rsp, framed, fpm)))) ||
    (!(al_is_null(xav_fpm_tc_prov(fpm, base)))) ||
    (!(al_is_null(xav_fpm_tc_prov(fpm, idx)))) ||
    xav_cfi_has_p(al_at_c<14>(st), int64_t{16}, base));
}

/// F/S bits a qword store records for source GPR `r` in `cfa` word `a`.
// local
[[nodiscard]] int64_t xav_cfi_src_bits(int64_t a, int64_t r) {
  return ((xav_cfi_has_p(a, int64_t{0}, r) ? int64_t{1} : int64_t{0}) | (xav_cfi_has_p(a, int64_t{16}, r) ? int64_t{2} : int64_t{0}));
}

/// F/S bits a qword store records for an immediate: forged (1) when its low 3 bits are the closure tag 4, and
/// static-derived (2) when it may be an absolute mapped address (>= 64 KiB, xav-cfi-abs-imm-p).
// local
[[nodiscard]] int64_t xav_cfi_imm_bits(auto imm) {
  return (((al_is_int(imm) && (!al_is_f64(imm)) && al_equal(al_mod(imm, int64_t{8}), int64_t{4})) ? int64_t{1} : int64_t{0}) | (xav_cfi_abs_imm_p(imm) ? int64_t{2} : int64_t{0}));
}

/// True when immediate `imm` may be an absolute address of mapped memory: at least 64 KiB (Linux never maps the pages
/// below mmap_min_addr, so nil, small fixnums and other small constants that merge with pointers stay clean).
// local
[[nodiscard]] bool xav_cfi_abs_imm_p(auto imm) {
  return (al_is_int(imm) && (!al_is_f64(imm)) && (imm >= int64_t{65536}));
}

/// Memory map `m` after a store of `w` bytes at key `k` (nil: untracked memory) whose qword F/S bits are `v` (-1 for
/// a partial, XMM or atomic store): an aligned qword records `v`, anything else marks every touched word forged.
// local
[[nodiscard]] AlVal xav_cfm_store(auto m, auto k, int64_t w, int64_t v) {
  if (al_is_null(k)) {
    return m;
  } else if ((w == int64_t{8}) && (v >= int64_t{0}) && ((k & int64_t{7}) == int64_t{0})) {
    return xav_cfm_put(m, al_narrow<int64_t>(k), v);
  } else {
    return xav_cfm_taint_loop(m, (k & int64_t{-8}), al_fx_add(k, w));
  }
}

/// Memory map after `ins` in state `st` (`a` its pre-state `cfa` word): every store into a tracked frame or
/// thread-context word (push, mov, immediate, partial, XMM, atomic, direct gs:) updates it (xav-cfm-store).
[[nodiscard]] AlVal xav_amir_cfi_store_map(std::vector<AlVal> ins, XaiAmirSt st, int64_t a) {
  const auto op = al_head(ins);
  const auto m = al_at_c<16>(st);
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{18}:
      {
        return xav_cfm_store(
          m,
          al_fx_sub(al_at_c<0>(st), int64_t{8}),
          int64_t{8},
          xav_cfi_src_bits(a, xav_i1(ins))
        );
      }
      case int64_t{20}:
      {
        return xav_cfm_store(
          m,
          al_fx_sub(al_at_c<0>(st), int64_t{8}),
          int64_t{8},
          xav_cfi_imm_bits(xav_i1(ins))
        );
      }
      case int64_t{3}:
      {
        const auto k = xav_amir_cfi_mem_key(st, xav_i1(ins), xav_i2(ins));
        const auto r = xav_i3(ins);
        const auto sb = xav_cfi_src_bits(a, r);
        const auto gbit = [&]() -> AlVal {
          if (al_is_int(k) &&
            (k < int64_t{0}) &&
            (al_fx_add(k, int64_t{8}) <= int64_t{-16}) &&
            al_truthy(xav_flag_pm(al_at_c<2>(st), int64_t{1})) &&
            ((sb & int64_t{1}) == int64_t{0}) &&
            xav_cfi_has_p(al_at_c<15>(st), int64_t{0}, r)) {
            return int64_t{4};
          } else {
            return int64_t{0};
          }
        }();
        return xav_cfm_store(m, k, int64_t{8}, (sb | gbit));
      }
      case int64_t{142}:
      {
        return xav_cfm_store(
          m,
          xav_amir_cfi_mem_key(st, xav_i1(ins), xav_i2(ins)),
          int64_t{8},
          xav_cfi_imm_bits(xav_i3(ins))
        );
      }
      case int64_t{73}:
      {
        return xav_cfm_store(
          m,
          xav_amir_cfi_mem_key(st, xav_i1(ins), xav_i2(ins)),
          int64_t{8},
          xav_cfi_src_bits(a, xav_i3(ins))
        );
      }
      case int64_t{71}:
      case int64_t{150}:
      {
        const auto off = xav_i1(ins);
        if (!(al_is_int(off) && (off >= int64_t{-1000000000}) && (off <= int64_t{1000000000}))) {
          return m;
        } else {
          return xav_cfm_store(
            m,
            al_fx_add(int64_t{1099511627776LL}, off),
            int64_t{8},
            al_if((op == int64_t{71}), [&]() { return xav_cfi_src_bits(a, xav_i2(ins)); }, [&]() { return xav_cfi_imm_bits(xav_i2(ins)); })
          );
        }
      }
      case int64_t{39}:
      case int64_t{136}:
      case int64_t{144}:
      case int64_t{72}:
      case int64_t{74}:
      case int64_t{96}:
      case int64_t{98}:
      case int64_t{107}:
      case int64_t{115}:
      case int64_t{122}:
      case int64_t{128}:
      case int64_t{151}:
      {
        const auto w = [&]() -> AlVal {
          const auto xar_case_k_2 = op;
          if (al_is_int(xar_case_k_2)) {
            switch (al_int(xar_case_k_2)) {
              case int64_t{39}:
              {
                return int64_t{1};
              }
              case int64_t{144}:
              {
                return int64_t{2};
              }
              case int64_t{136}:
              case int64_t{115}:
              {
                return int64_t{4};
              }
              case int64_t{72}:
              case int64_t{74}:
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
        return xav_cfm_store(m, xav_amir_cfi_mem_key(st, xav_i1(ins), xav_i2(ins)), w, int64_t{-1});
      }
      default: break;
    }
  }
  return m;
}

/// True when lea-rip label `lbl` is the exact entry of a user function (`xfn_*` / `xfn:*`, bare or behind an object
/// prefix), never a local block label of the current function (xav-amir-code-ref-p) or a runtime routine.
// local
[[nodiscard]] bool xav_amir_cfi_entry_lbl_p(auto lbl, XaiStrIntMap l2b) {
  return (al_is_str(lbl) &&
    (al_truthy(xav_amir_user_ns_p(lbl, "xfn_")) || al_truthy(xav_amir_user_ns_p(lbl, "xfn:"))) &&
    (!(al_truthy(xav_amir_code_ref_p(lbl, l2b)))));
}

/// `(values cfa cfb)` for GPR destination `d` of a load (or the old memory word of xadd / xchg / cmpxchg) of
/// `[base+disp]` in state `st` over defaults `a0`/`b0`: the code word `[c+4]` of a guarded closure `c` (W, forged: a
/// code address is no value), otherwise the word's F/S bits (xav-amir-cfi-load-bits) unless `fx` proves a fixnum, and a
/// guarded closure (G) from a frame word a closure guard marked (memory-map bit 4) that reloads as a value (`dvk`, the
/// destination's value kind after the step: a slot left unscanned across a GC call reloads raw).
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xav_amir_cfi_load_dst(XaiAmirSt st, int64_t a0, int64_t b0, int64_t d, int64_t base, auto disp, bool fx, int64_t ext, int64_t dvk) {
  const auto cw = (al_equal(disp, int64_t{4}) &&
    (ext < int64_t{0}) &&
    xav_cfi_has_p(al_at_c<15>(st), int64_t{0}, base));
  const auto bits = (((ext < int64_t{0}) ? int64_t{0} : ext) | xav_amir_cfi_load_bits(st, base, disp));
  const auto g = ((ext < int64_t{0}) &&
    (!al_truthy(cw)) &&
    ((bits & int64_t{5}) == int64_t{4}) &&
    ((dvk == int64_t{1}) || (dvk == int64_t{3})));
  return std::make_tuple(xav_cfa_put(
    a0,
    d,
    (al_truthy(cw) || ((!fx) && (!((bits & int64_t{1}) == int64_t{0})))),
    (!((bits & int64_t{2}) == int64_t{0})),
    false
  ), xav_cfb_put(b0, d, al_truthy(g), al_truthy(cw), false, false));
}

/// `(values cfa cfb)` after non-call `ins` (state `st` before it; `fxp` and `nvk` the fixnum mask and value kinds after
/// the step, `rmask`/`wmask` its GPR read and write masks): every written GPR loses its G/W/E/FL/FD marks and becomes
/// forged unless `fxp` proves it a fixnum, and static-derived when it read a static-derived GPR; copies, cmov, loads,
/// constants (static-derived when they may be an absolute address, xav-cfi-abs-imm-p), lea-sib (static-derived through
/// its base only), rip-relative value loads, static-object and allocation tags and the fuel tick refine that.
[[nodiscard]] std::tuple<AlVal, AlVal> xav_amir_cfi_regs(std::vector<AlVal> ins, auto prev_ins, XaiAmirSt st, int64_t fxp, int64_t nvk, int64_t rmask, int64_t wmask, XaiStrIntMap l2b, XaiStrSet code_lbls) {
  const auto op = al_head(ins);
  const auto a = al_at_c<14>(st);
  const auto b = al_at_c<15>(st);
  const auto wm3 = (wmask | (al_shl(wmask, int64_t{16}) | al_shl(wmask, int64_t{32})));
  const auto sdef = (((al_shr(a, int64_t{16}) & rmask) == int64_t{0}) ? int64_t{0} : wmask);
  const auto a0 = ((a & (wm3 ^ int64_t{-1})) | ((wmask & (fxp ^ int64_t{-1})) | al_shl(sdef, int64_t{16})));
  const auto b0 = (b & ((wm3 | al_shl((wmask & int64_t{4095}), int64_t{48})) ^ int64_t{-1}));
  const auto d = al_if(((op == int64_t{76}) || (op == int64_t{140})), [&]() { return xav_i2(ins); }, [&]() { return xav_i1(ins); });
  const auto dfx = al_and(
    fixnump(d),
    [&]() -> AlVal {
      return ((d >= int64_t{0}) && (d < int64_t{16}) && (!((fxp & al_shl(int64_t{1}, d)) == int64_t{0})));
    }
  );
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{1}:
      {
        const auto s = xav_i2(ins);
        return std::make_tuple(xav_cfa_put(
          a0,
          d,
          xav_cfi_has_p(a, int64_t{0}, s),
          xav_cfi_has_p(a, int64_t{16}, s),
          xav_cfi_has_p(a, int64_t{32}, s)
        ), xav_cfb_put(
          b0,
          d,
          xav_cfi_has_p(b, int64_t{0}, s),
          xav_cfi_has_p(b, int64_t{16}, s),
          xav_cfi_has_p(b, int64_t{32}, s),
          xav_cfi_has_p(b, int64_t{48}, s)
        ));
      }
      case int64_t{76}:
      {
        const auto s = xav_i3(ins);
        return std::make_tuple(xav_cfa_put(
          a0,
          d,
          (xav_cfi_has_p(a, int64_t{0}, d) || xav_cfi_has_p(a, int64_t{0}, s)),
          (xav_cfi_has_p(a, int64_t{16}, d) || xav_cfi_has_p(a, int64_t{16}, s)),
          (xav_cfi_has_p(a, int64_t{32}, d) && xav_cfi_has_p(a, int64_t{32}, s))
        ), xav_cfb_put(
          b0,
          d,
          (xav_cfi_has_p(b, int64_t{0}, d) && xav_cfi_has_p(b, int64_t{0}, s)),
          (xav_cfi_has_p(b, int64_t{16}, d) && xav_cfi_has_p(b, int64_t{16}, s)),
          (xav_cfi_has_p(b, int64_t{32}, d) && xav_cfi_has_p(b, int64_t{32}, s)),
          (xav_cfi_has_p(b, int64_t{48}, d) && xav_cfi_has_p(b, int64_t{48}, s))
        ));
      }
      case int64_t{2}:
      {
        return xav_amir_cfi_load_dst(
          st,
          a0,
          b0,
          d,
          xav_i2(ins),
          xav_i3(ins),
          al_truthy(dfx),
          int64_t{-1},
          xav_vk_get(nvk, d)
        );
      }
      case int64_t{44}:
      case int64_t{187}:
      {
        return std::make_tuple(xav_cfa_put(
          a0,
          d,
          ((!al_truthy(dfx)) && xav_amir_cfi_sib_forged_p(st, xav_i2(ins), xav_i3(ins))),
          false,
          false
        ), b0);
      }
      case int64_t{72}:
      case int64_t{73}:
      {
        return xav_amir_cfi_load_dst(
          st,
          a0,
          b0,
          xav_i3(ins),
          xav_i1(ins),
          xav_i2(ins),
          false,
          int64_t{0},
          int64_t{0}
        );
      }
      case int64_t{74}:
      {
        return xav_amir_cfi_load_dst(
          st,
          a0,
          b0,
          int64_t{0},
          xav_i1(ins),
          xav_i2(ins),
          false,
          xav_cfi_src_bits(a, int64_t{0}),
          int64_t{0}
        );
      }
      case int64_t{19}:
      {
        const auto bits = xav_cfm_get(al_at_c<16>(st), al_at_c<0>(st));
        return std::make_tuple(xav_cfa_put(
          a0,
          d,
          ((!al_truthy(dfx)) && (!((bits & int64_t{1}) == int64_t{0}))),
          (!((bits & int64_t{2}) == int64_t{0})),
          false
        ), b0);
      }
      case int64_t{70}:
      {
        const auto off = xav_i2(ins);
        const auto bits = al_if((al_is_int(off) && al_truthy(xav_tc_value_off_p(off))), [&]() { return xav_cfm_get(al_at_c<16>(st), al_fx_add(int64_t{1099511627776LL}, off)); }, [&]() { return int64_t{1}; });
        return std::make_tuple(xav_cfa_put(
          a0,
          d,
          (!((bits & int64_t{1}) == int64_t{0})),
          (!((bits & int64_t{2}) == int64_t{0})),
          false
        ), xav_cfb_put(b0, d, false, false, al_equal(off, int64_t{328}), false));
      }
      case int64_t{4}:
      {
        return std::make_tuple(xav_cfa_put(
          a0,
          d,
          (!((xav_cfi_imm_bits(xav_i2(ins)) & int64_t{1}) == int64_t{0})),
          xav_cfi_abs_imm_p(xav_i2(ins)),
          false
        ), b0);
      }
      case int64_t{148}:
      {
        return std::make_tuple(xav_cfa_put(a0, d, (!al_truthy(dfx)), xav_cfi_has_p(a, int64_t{16}, xav_i2(ins)), false), b0);
      }
      case int64_t{16}:
      {
        return std::make_tuple(xav_cfa_put(
          a0,
          d,
          (!(al_truthy(xav_amir_rrip_val_lbl_p(xav_i2(ins), code_lbls)))),
          false,
          false
        ), b0);
      }
      case int64_t{15}:
      {
        return std::make_tuple(xav_cfa_put(
          a0,
          d,
          true,
          al_truthy(xav_amir_static_obj_lbl_p(xav_i2(ins), code_lbls)),
          xav_amir_cfi_entry_lbl_p(xav_i2(ins), l2b)
        ), b0);
      }
      case int64_t{11}:
      case int64_t{14}:
      {
        return std::make_tuple(xav_amir_cfi_tag_a(ins, prev_ins, st, a, a0, al_truthy(dfx), code_lbls), xav_amir_cfi_tick_b(ins, b, b0));
      }
      case int64_t{12}:
      {
        return std::make_tuple(a0, xav_amir_cfi_tick_b(ins, b, b0));
      }
      case int64_t{24}:
      case int64_t{27}:
      case int64_t{163}:
      {
        return std::make_tuple(al_if(al_equal(d, xav_i2(ins)), [&]() { return xav_cfa_put(a0, d, false, false, false); }, [&]() { return a0; }), b0);
      }
      case int64_t{71}:
      {
        if (al_equal(xav_i1(ins), int64_t{328})) {
          return std::make_tuple(a0, ((b & int64_t{4294967295LL}) | al_shl(xav_bit(xav_i2(ins)), int64_t{32})));
        } else {
          return std::make_tuple(a0, b0);
        }
      }
      default: break;
    }
  }
  return std::make_tuple(a0, b0);
}

/// `cfa` word after `add d, imm` (11) or `lea d, [base+disp]` (14) over default `a0`: the static-object tag right
/// after its lea-rip (xav-amir-static-tag-p) is a static value (clean, static-derived), an allocation tag of a fresh
/// nursery object is a clean value unless it is the closure tag 4 (AIR never builds a closure inline), and
/// `lea d, [s+0]` copies s's F/S/E bits.
// local
[[nodiscard]] int64_t xav_amir_cfi_tag_a(std::vector<AlVal> ins, auto prev_ins, XaiAmirSt st, int64_t a, int64_t a0, bool dfx, XaiStrSet code_lbls) {
  const auto op = al_head(ins);
  const auto d = xav_i1(ins);
  const auto base = al_if((op == int64_t{11}), [&]() { return d; }, [&]() { return xav_i2(ins); });
  const auto k = al_if((op == int64_t{11}), [&]() { return xav_i2(ins); }, [&]() { return xav_i3(ins); });
  if (!al_is_int(k)) {
    return a0;
  } else if (al_truthy(xav_amir_static_tag_p(prev_ins, base, k, code_lbls))) {
    return xav_cfa_put(a0, d, false, true, false);
  } else if ((!((al_at_c<3>(st) & xav_bit(base)) == int64_t{0})) &&
    (k >= int64_t{1}) &&
    (k <= int64_t{6})) {
    return xav_cfa_put(a0, d, (k == int64_t{4}), false, false);
  } else if ((op == int64_t{14}) && al_equal(k, int64_t{0})) {
    return xav_cfa_put(
      a0,
      d,
      ((!dfx) && xav_cfi_has_p(a, int64_t{0}, base)),
      xav_cfi_has_p(a, int64_t{16}, base),
      xav_cfi_has_p(a, int64_t{32}, base)
    );
  } else {
    return a0;
  }
}

/// `cfb` word after `sub d, imm` (12) over default `b0`: the sandbox fuel tick makes `d` a decremented fuel copy (FD)
/// when it held the current fuel (FL, never an earlier decrement: one tick, one subtraction) and `imm` is a positive
/// i32.
// local
[[nodiscard]] int64_t xav_amir_cfi_tick_b(std::vector<AlVal> ins, int64_t b, int64_t b0) {
  const auto d = xav_i1(ins);
  const auto k = xav_i2(ins);
  if ((al_head(ins) == int64_t{12}) &&
    al_is_int(k) &&
    (!al_is_f64(k)) &&
    (k >= int64_t{1}) &&
    (k <= int64_t{2147483647}) &&
    xav_cfi_has_p(b, int64_t{32}, d)) {
    return xav_cfb_put(b0, d, false, false, false, true);
  } else {
    return b0;
  }
}

/// `(values cfa cfb)` after call `ins` (9 / 59) from state `st`: the caller-saved GPRs (rax, rcx, rdx, rsi, rdi,
/// r8..r11) lose every mark and become forged except the return registers (rax, and rdx/rcx/r8 after a user call that
/// may return several values), rt_tail_guard_chk passes rax through, and no fuel copy survives (the callee ticks it).
[[nodiscard]] std::tuple<AlVal, AlVal> xav_amir_cfi_call(std::vector<AlVal> ins, XaiAmirSt st) {
  const auto a = al_at_c<14>(st);
  const auto tgt = al_if((al_head(ins) == int64_t{9}), [&]() { return xav_i1(ins); }, [&]() { return nullptr; });
  const auto tgc = al_equal(tgt, "rt_tail_guard_chk");
  const auto wrs = al_equal(tgt, "rt_x64_wr_slow");
  const auto res = (((al_truthy(tgc) || al_truthy(wrs) || (xav_amir_vec_scratch_size(tgt) > int64_t{0})) ? int64_t{0} : int64_t{1}) | [&]() -> AlVal {
    if (al_truthy(xav_mv_user_call_p(tgt)) &&
      (!(al_equal(tgt, "rt_b_funcall"))) &&
      (!(al_is_str(tgt) && al_truthy(xav_str_ends_with_p(tgt, "$f64"))))) {
      return int64_t{262};
    } else {
      return int64_t{0};
    }
  }());
  const auto c = [&]() -> AlVal {
    if (al_truthy(wrs)) {
      return int64_t{3072};
    } else if (al_truthy(tgc)) {
      return int64_t{4038};
    } else {
      return int64_t{4039};
    }
  }();
  const auto c3 = (c | (al_shl(c, int64_t{16}) | al_shl(c, int64_t{32})));
  return std::make_tuple(((a & (c3 ^ int64_t{-1})) | (c & (res ^ int64_t{-1}))), ((al_at_c<15>(st) & int64_t{4294967295LL}) & ((c | al_shl(c, int64_t{16})) ^ int64_t{-1})));
}

/// Drop bit 4 (`G`) from every `cfm` word outside the live GC-scanned root window `[ea = -8*(nslots+2), -24]` across a
/// call: unscanned frame slots are not updated by a moving GC, so a closure pointer in them may be stale after a call.
// local
[[nodiscard]] AlVal xav_cfm_call_drop_g(auto m, bool framed, int64_t nslots) {
  if (al_is_null(m) || al_eq(m, al_sym("all"))) {
    return m;
  } else if ((!framed) || (nslots <= int64_t{0})) {
    return xav_cfm_drop_g(m, al_map_keys(m), m);
  } else {
    const auto lo = al_fx_mul(int64_t{-8}, al_fx_add(nslots, int64_t{2}));
    const auto res = al_map_fold([=](auto acc, int64_t k, int64_t v) -> AlVal {
      if (((v & int64_t{4}) == int64_t{0}) || ((k >= lo) && (k <= int64_t{-24}))) {
        return acc;
      } else if (v == int64_t{4}) {
        return al_del(acc, k);
      } else {
        return al_put(acc, k, (v & int64_t{3}));
      }
    }, m, m);
    if (al_len(res) == int64_t{0}) {
      return nullptr;
    } else {
      return res;
    }
  }
}

/// `(values cfa cfb cfm cfe)` (slots 14..17) after `ins` stepped from `st`, folded into the step's single post-state
/// allocation (xav-amir-mk-stf): `sw` packs the GPR read (bits 0..15) and write (bits 16..31) masks of `ins`, and
/// `fxp` / `nvk` are the post-step fixnum mask and value kinds (xav-amir-cfi-regs, xav-amir-cfi-call,
/// xav-amir-cfi-store-map, xav-amir-cfi-env-step). A call clobbers r10, so no Q copy or WR code word survives it, and
/// any guarded-closure bit on an unscanned frame slot is cleared.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xav_amir_cfi_words(std::vector<AlVal> ins, auto prev_ins, XaiAmirSt st, int64_t sw, int64_t fxp, int64_t nvk, XaiStrIntMap l2b, XaiStrSet code_lbls) {
  const auto op = al_head(ins);
  if ((op == int64_t{9}) || (op == int64_t{59})) {
    const auto [a, b] = xav_amir_cfi_call(ins, st);
    const auto wrs = ((op == int64_t{9}) && al_equal(xav_i1(ins), "rt_x64_wr_slow"));
    const auto m0 = [&]() -> AlVal {
      if (al_truthy(wrs)) {
        return al_at_c<16>(st);
      } else {
        return xav_cfm_call_drop_g(
          al_at_c<16>(st),
          al_truthy(xav_flag_pm(al_at_c<2>(st), int64_t{1})),
          al_at_c<1>(st)
        );
      }
    }();
    const auto m1 = [&]() -> AlVal {
      if ((op == int64_t{9}) &&
        al_is_str(xav_i1(ins)) &&
        (xav_amir_vec_scratch_size(xav_i1(ins)) > int64_t{0})) {
        const auto be = xav_fp_base_ea(
          int64_t{7},
          al_at_c<0>(st),
          xav_flag_pm(al_at_c<2>(st), int64_t{1}),
          al_at_c<10>(st)
        );
        if (al_is_int(be)) {
          return xav_cfm_store(m0, be, int64_t{16}, int64_t{-1});
        } else {
          return al_sym("all");
        }
      } else {
        return m0;
      }
    }();
    return std::make_tuple(a, b, m1, int64_t{0});
  } else {
    const auto wmask = (al_shr(sw, int64_t{16}) & int64_t{65535});
    const auto [a, b] = [&]() -> std::tuple<AlVal, AlVal> {
      if ((wmask == int64_t{0}) && (!xav_amir_cfi_regs_op_p(op))) {
        return std::make_tuple(al_at_c<14>(st), al_at_c<15>(st));
      } else {
        return xav_amir_cfi_regs(
          ins,
          prev_ins,
          st,
          fxp,
          nvk,
          (sw & int64_t{65535}),
          wmask,
          l2b,
          code_lbls
        );
      }
    }();
    return std::make_tuple(a, b, xav_amir_cfi_store_map(ins, st, al_at_c<14>(st)), xav_amir_cfi_env_step(ins, st, wmask, b));
  }
}

/// True when xav-amir-cfi-regs gives opcode `op` its own transfer arm; any other instruction that writes no GPR leaves
/// the `cfa` and `cfb` words unchanged, so xav-amir-cfi-words skips the call for it.
// local
[[nodiscard]] bool xav_amir_cfi_regs_op_p(int64_t op) {
  const auto xar_case_k = op;
  switch (al_int(xar_case_k)) {
    case int64_t{1}:
    case int64_t{76}:
    case int64_t{2}:
    case int64_t{44}:
    case int64_t{187}:
    case int64_t{72}:
    case int64_t{73}:
    case int64_t{74}:
    case int64_t{19}:
    case int64_t{70}:
    case int64_t{4}:
    case int64_t{148}:
    case int64_t{16}:
    case int64_t{15}:
    case int64_t{11}:
    case int64_t{14}:
    case int64_t{12}:
    case int64_t{24}:
    case int64_t{27}:
    case int64_t{163}:
    case int64_t{71}:
    {
      return true;
    }
    default: {
      return false;
    }
  }
}

/// True when GPR `s` holds the value of r10 in environment word `e` (r10 itself or a Q copy).
// local
[[nodiscard]] bool xav_cfe_r10_p(int64_t e, auto s) {
  return (al_truthy(fixnump(s)) &&
    (s >= int64_t{0}) &&
    (s < int64_t{16}) &&
    ((s == int64_t{10}) || (!((e & xav_bitm(s)) == int64_t{0}))));
}

/// Environment word (slot 17) after non-call `ins` from `st` (`wmask` its GPR write mask, `nb` the post-step `cfb`):
/// a write that may change r10 empties Q and WR (`mov r10, s` / `lea r10, [s+0]` of a register outside Q restarts Q
/// as {s}; a copy from r10 or a Q register, or a cmov between two of them, keeps r10's value); a copy of r10 or a Q
/// register joins Q, any other write leaves it; a copy keeps the WR mark of its source, a cmov only when both sides
/// carry it, and `mov d, [c+4]` of a guarded closure `c` (a W code word, xav-amir-cfi-load-dst) is WR when `c` is
/// r10 or in Q. WR stays a subset of the post-step W marks, and EN survives only while r10 keeps its value.
[[nodiscard]] int64_t xav_amir_cfi_env_step(std::vector<AlVal> ins, XaiAmirSt st, int64_t wmask, int64_t nb) {
  const auto ew = al_at_c<17>(st);
  if (wmask == int64_t{0}) {
    if ((ew < int64_t{4294967296LL}) ||
      ((xav_gpr_write_superset(ins) & int64_t{1024}) == int64_t{0})) {
      return ew;
    } else {
      return (ew & int64_t{4294967295LL});
    }
  } else {
    const auto op = al_head(ins);
    const auto en = (ew & int64_t{4294967296LL});
    const auto e = (ew & int64_t{65535});
    const auto wr = (al_shr(ew, int64_t{16}) & int64_t{65535});
    const auto cp = ((op == int64_t{1}) || ((op == int64_t{14}) && al_equal(xav_i3(ins), int64_t{0})));
    const auto d = [&]() -> AlVal {
      if (al_truthy(cp)) {
        return xav_i1(ins);
      } else if (op == int64_t{76}) {
        return xav_i2(ins);
      } else if (op == int64_t{2}) {
        return xav_i1(ins);
      } else {
        return int64_t{-1};
      }
    }();
    const auto s = [&]() -> AlVal {
      if (al_truthy(cp)) {
        return xav_i2(ins);
      } else if (op == int64_t{76}) {
        return xav_i3(ins);
      } else if (op == int64_t{2}) {
        return xav_i2(ins);
      } else {
        return int64_t{-1};
      }
    }();
    const auto s_r10 = xav_cfe_r10_p(e, s);
    const auto keep = ((wmask ^ int64_t{-1}) & int64_t{65535});
    const auto e1 = (e & keep);
    const auto wr1 = (wr & keep);
    if (!((wmask & int64_t{1024}) == int64_t{0})) {
      if ((al_truthy(cp) || (op == int64_t{76})) && al_equal(d, int64_t{10}) && al_truthy(s_r10)) {
        return (ew & (int64_t{4294967296LL} | (int64_t{65535} | (nb & int64_t{4294901760LL}))));
      } else if (al_truthy(cp) &&
        al_equal(d, int64_t{10}) &&
        al_truthy(fixnump(s)) &&
        (s >= int64_t{0}) &&
        (s < int64_t{16})) {
        return xav_bitm(s);
      } else {
        return int64_t{0};
      }
    } else if (al_truthy(cp) && al_truthy(fixnump(d)) && (d >= int64_t{0}) && (d < int64_t{16})) {
      return (en | (al_if(al_truthy(s_r10), [&]() { return (e1 | xav_bitm(d)); }, [&]() { return e1; }) | al_shl(((wr1 | [&]() -> AlVal {
        if (al_truthy(fixnump(s)) &&
          (s >= int64_t{0}) &&
          (s < int64_t{16}) &&
          (!((wr & xav_bitm(s)) == int64_t{0}))) {
          return xav_bitm(d);
        } else {
          return int64_t{0};
        }
      }()) & al_shr(nb, int64_t{16})), int64_t{16})));
    } else if ((op == int64_t{76}) && al_truthy(fixnump(d)) && (d >= int64_t{0}) && (d < int64_t{16})) {
      return (en | (al_if((al_truthy(s_r10) && (!((e & xav_bitm(d)) == int64_t{0}))), [&]() { return (e1 | xav_bitm(d)); }, [&]() { return e1; }) | al_shl(((wr1 | [&]() -> AlVal {
        if (al_truthy(fixnump(s)) &&
          (s >= int64_t{0}) &&
          (s < int64_t{16}) &&
          (!((wr & xav_bitm(s)) == int64_t{0})) &&
          (!((wr & xav_bitm(d)) == int64_t{0}))) {
          return xav_bitm(d);
        } else {
          return int64_t{0};
        }
      }()) & al_shr(nb, int64_t{16})), int64_t{16})));
    } else if ((op == int64_t{2}) &&
      al_equal(xav_i3(ins), int64_t{4}) &&
      al_truthy(s_r10) &&
      al_truthy(fixnump(d)) &&
      (d >= int64_t{0}) &&
      (d < int64_t{16})) {
      return (en | (e1 | al_shl(((wr1 | xav_bitm(d)) & al_shr(nb, int64_t{16})), int64_t{16})));
    } else {
      return (en | (e1 | al_shl((wr1 & al_shr(nb, int64_t{16})), int64_t{16})));
    }
  }
}

/// Indirect transfer check of target GPR `tr` (`what` names the transfer) under `cfa`/`cfb`/`cfe` words `a`/`b`/`e`:
/// "" when it holds the exact address of a user function entry, or the code word of a guarded closure that is
/// bit-identical to r10 (WR: the callee reads its captured values from the closure in r10, so the environment must be
/// the very closure the code word came from, not another guarded closure) while r10 is a guarded closure; else why not.
// local
[[nodiscard]] std::string xav_amir_cfi_tgt_err(int64_t tr, int64_t a, int64_t b, int64_t e, std::string what) {
  if (xav_cfi_has_p(a, int64_t{32}, tr)) {
    return "";
  } else if (xav_cfi_has_p(b, int64_t{16}, tr) &&
    xav_cfi_has_p(b, int64_t{0}, int64_t{10}) &&
    xav_cfi_has_p(e, int64_t{16}, tr)) {
    return "";
  } else if (xav_cfi_has_p(b, int64_t{16}, tr) && xav_cfi_has_p(b, int64_t{0}, int64_t{10})) {
    return al_cat(what, " through ", xav_reg_name(tr), " with the code word of a guarded closure other than the closure", " environment r10 (mixed closure code word and environment)");
  } else if (xav_cfi_has_p(b, int64_t{16}, tr)) {
    return al_cat(what, " through ", xav_reg_name(tr), " with a closure environment r10 that is not a guarded closure");
  } else {
    return al_cat("unverified ", what, " target ", xav_reg_name(tr), ": not the code word of a tag-4-guarded closure nor a function entry address");
  }
}

/// rt_b_funcall / rt_b_apply check: "" unless the staged argv[0] (the closure, a counted frame word at the frame
/// pointer in rsi, verified by xav-amir-staged-window-err) may be forged.
// local
[[nodiscard]] std::string xav_amir_cfi_argv0_err(XaiAmirSt st, std::string tgt) {
  const auto fpm = al_at_c<10>(st);
  const auto be = al_if((al_len(fpm) == int64_t{0}), [&]() { return nullptr; }, [&]() { return al_map_get_or(fpm, int64_t{6}, nullptr); });
  if (!(xav_amir_staged_cnt_pos_p(st, int64_t{7}))) {
    return "";
  } else if (!al_is_int(be)) {
    return al_cat("closure dispatcher ", tgt, " argv[0] is not a tracked frame word");
  } else if (!((xav_cfm_get(al_at_c<16>(st), be) & int64_t{1}) == int64_t{0})) {
    return al_cat("closure dispatcher ", tgt, " called with a forged closure in argv[0]");
  } else {
    return "";
  }
}

/// CFI sink kind of a direct transfer target `tgt`, one length dispatch instead of a chain of string compares: 1
/// rt_tail_guard, 2 rt_call_clo / rt_call_clo_vec, 3 rt_alloc_clo, 4 rt_b_funcall / rt_b_apply, 5 a runtime routine
/// calling the closure in rdi, 6 one calling the closures in rdi and rsi (xav-amir-rt-clo-arg-mask), 7 rt_f16_widen_v
/// (needs half selector + cfm taint), 8 rt_f16_narrow_v / rt_fma_soft_v* (needs cfm taint), 0 anything else.
[[nodiscard]] int64_t xav_amir_cfi_rt_kind(auto tgt) {
  if (!(al_is_str(tgt) && al_string_eq_at(tgt, int64_t{0}, "rt_"))) {
    return int64_t{0};
  } else {
    const auto xar_case_k = al_len(tgt);
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{9}:
        {
          if (al_equal(tgt, "rt_b_pmap")) {
            return int64_t{5};
          } else {
            return int64_t{0};
          }
        }
        case int64_t{10}:
        {
          if (al_equal(tgt, "rt_b_apply")) {
            return int64_t{4};
          } else if (al_equal(tgt, "rt_b_spawn")) {
            return int64_t{5};
          } else if (al_equal(tgt, "rt_b_pfold")) {
            return int64_t{6};
          } else {
            return int64_t{0};
          }
        }
        case int64_t{11}:
        {
          if (al_equal(tgt, "rt_call_clo")) {
            return int64_t{2};
          } else if (al_equal(tgt, "rt_b_xa_try")) {
            return int64_t{5};
          } else if (al_equal(tgt, "rt_acr_pmap")) {
            return int64_t{5};
          } else if (al_equal(tgt, "rt_b_future")) {
            return int64_t{5};
          } else {
            return int64_t{0};
          }
        }
        case int64_t{12}:
        {
          if (al_equal(tgt, "rt_alloc_clo")) {
            return int64_t{3};
          } else if (al_equal(tgt, "rt_b_funcall")) {
            return int64_t{4};
          } else if (al_equal(tgt, "rt_acr_spawn")) {
            return int64_t{5};
          } else if (al_equal(tgt, "rt_acr_pfold")) {
            return int64_t{6};
          } else {
            return int64_t{0};
          }
        }
        case int64_t{13}:
        {
          if (al_equal(tgt, "rt_tail_guard")) {
            return int64_t{1};
          } else if (al_equal(tgt, "rt_b_map_fold")) {
            return int64_t{5};
          } else if (al_equal(tgt, "rt_b_pmap_vec")) {
            return int64_t{5};
          } else if (al_equal(tgt, "rt_acr_future")) {
            return int64_t{5};
          } else {
            return int64_t{0};
          }
        }
        case int64_t{14}:
        {
          if (al_equal(tgt, "rt_f16_widen_v")) {
            return int64_t{7};
          } else {
            return int64_t{0};
          }
        }
        case int64_t{15}:
        {
          if (al_equal(tgt, "rt_call_clo_vec")) {
            return int64_t{2};
          } else if (al_equal(tgt, "rt_acr_pmap_vec")) {
            return int64_t{5};
          } else if (al_equal(tgt, "rt_f16_narrow_v")) {
            return int64_t{8};
          } else {
            return int64_t{0};
          }
        }
        case int64_t{17}:
        {
          if (al_equal(tgt, "rt_fma_soft_v2f64") || al_equal(tgt, "rt_fma_soft_v4f32")) {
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
}

/// CFI and fuel sink check of `ins` in state `st` (before it; `jtbl-last` marks a verified jump-table dispatch): every
/// indirect call or jump (call-r, jmp-r, rt_tail_guard's r11) goes to a guarded closure's code word or a function
/// entry, the closure dispatchers get an unforged closure (rt_call_clo* in rdi, rt_b_funcall / rt_b_apply in argv[0],
/// the closure arguments of xav-amir-rt-clo-arg-mask), rt_alloc_clo gets a function entry, and gs:[328] only ever
/// receives the current fuel minus a positive immediate.
[[nodiscard]] std::string xav_amir_cfi_sink_err(std::vector<AlVal> ins, XaiAmirSt st, bool jtbl_last) {
  const auto op = al_head(ins);
  const auto a = al_at_c<14>(st);
  const auto b = al_at_c<15>(st);
  if ((op == int64_t{59}) || (op == int64_t{60})) {
    if ((op == int64_t{60}) && jtbl_last) {
      return "";
    } else {
      return xav_amir_cfi_tgt_err(
        xav_i1(ins),
        a,
        b,
        al_at_c<17>(st),
        ((op == int64_t{59}) ? al_str("call-r") : al_str("jmp-r"))
      );
    }
  } else if ((op == int64_t{71}) && al_equal(xav_i1(ins), int64_t{328})) {
    if (xav_cfi_has_p(b, int64_t{48}, xav_i2(ins))) {
      return "";
    } else {
      return "sandbox fuel gs:[328] written with a value that is not the current fuel minus a positive immediate";
    }
  } else if (!((op == int64_t{5}) ||
    (op == int64_t{6}) ||
    (op == int64_t{7}) ||
    (op == int64_t{8}) ||
    (op == int64_t{9}))) {
    return "";
  } else {
    const auto tgt = al_if(((op == int64_t{5}) || (op == int64_t{6})), [&]() { return xav_i2(ins); }, [&]() { return xav_i1(ins); });
    const auto k = xav_amir_cfi_rt_kind(tgt);
    const auto xar_case_k = k;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{0}:
        case int64_t{7}:
        case int64_t{8}:
        {
          return "";
        }
        case int64_t{1}:
        {
          return xav_amir_cfi_tgt_err(int64_t{11}, a, b, al_at_c<17>(st), "rt_tail_guard");
        }
        case int64_t{2}:
        {
          if (xav_amir_cfi_elig_p(st, int64_t{7})) {
            return "";
          } else {
            return al_cat("closure dispatcher ", tgt, " called with a forged closure value in rdi");
          }
        }
        case int64_t{3}:
        {
          if (xav_cfi_has_p(a, int64_t{32}, int64_t{7})) {
            return "";
          } else {
            return "rt_alloc_clo code pointer rdi is not the address of a user function entry";
          }
        }
        case int64_t{4}:
        {
          return xav_amir_cfi_argv0_err(st, tgt);
        }
        default: break;
      }
    }
    if (!(xav_amir_cfi_elig_p(st, int64_t{7}))) {
      return al_cat("runtime routine ", tgt, " called with a forged closure value in rdi");
    } else if ((k == int64_t{6}) && (!(xav_amir_cfi_elig_p(st, int64_t{6})))) {
      return al_cat("runtime routine ", tgt, " called with a forged closure value in rsi");
    } else {
      return "";
    }
  }
}

/// Successor entered when the closure tag test ending block `[s, e)` (last instruction `i0`) matched (ZF=1: the
/// fallthrough of `ne`, the local target of `e`), or -1.
// local
[[nodiscard]] int64_t xav_amir_clo_match_blk(std::vector<AlVal> i0, XaiStrIntMap l2b, int64_t fall_blk) {
  const auto tgt = xav_i2(i0);
  const auto tk = xav_lbl_key(tgt);
  const auto tb = al_if(al_has(l2b, tk), [&]() { return al_get(l2b, tk); }, [&]() { return int64_t{-1}; });
  if (!((al_head(i0) == int64_t{5}) || (al_head(i0) == int64_t{6}))) {
    return int64_t{-1};
  } else if (al_equal(xav_i1(i0), "ne") &&
    (al_truthy(xav_trap_label_p(tgt)) || ((tb >= int64_t{0}) && (!(tb == fall_blk))))) {
    return fall_blk;
  } else if (al_equal(xav_i1(i0), "e") && (tb >= int64_t{0}) && (!(tb == fall_blk))) {
    return tb;
  } else {
    return int64_t{-1};
  }
}

/// True when the last write to GPR `c` in `imap[s..i)` is a constant whose low 3 bits are not the closure tag 4 (so a
/// tag-4 test of it never matches), scanning back with the fail-closed write superset.
// local
[[nodiscard]] bool xav_amir_clo_const_p(XaiInstVec imap, int64_t s, int64_t i, int64_t c) {
  if (i < s) {
    return false;
  } else {
    const auto ins = al_at(imap, i);
    if ((xav_gpr_write_superset(ins) & xav_bit(c)) == int64_t{0}) {
      return xav_amir_clo_const_p(imap, s, al_fx_sub(i, int64_t{1}), c);
    } else if ((al_head(ins) == int64_t{4}) &&
      al_equal(xav_i1(ins), c) &&
      al_is_int(xav_i2(ins)) &&
      (!al_is_f64(xav_i2(ins)))) {
      return (!(al_equal(al_mod(xav_i2(ins), int64_t{8}), int64_t{4})));
    } else {
      return false;
    }
  }
}

/// Closure tag guard ending block `[s, e)` (`eq0` / `slots0` the copy partition and rbp-slot equalities at its entry,
/// xav-amir-copy-eq): nil, or `(blk reg mask base disp drop eq-slots)` for the successor `blk` entered when the low 3 bits
/// matched the tag 4. Register forms `(14 t c -4) (13 t 7) (5|6 cc L)` and `(1 t c) (31 t 7) (10 t 4) (5|6 cc L)` test c
/// (`reg`; `mask` the GPRs and `eq-slots` the rbp frame slots then bit-identical to it); `(2 t base disp) (31 t 7)
/// (10 t 4) (5|6 cc L)` and `(3 base disp t) (31 t 7) (10 t 4) (5|6 cc L)` test a frame word (`reg` -1); `drop` is t when
/// c is a block-local constant whose low bits are not 4, so the matching edge is never taken.
[[nodiscard]] AlVal xav_amir_clo_guard_info(XaiInstVec imap, int64_t s, int64_t e, XaiStrIntMap l2b, int64_t fall_blk, auto eq0, XaiIntIntMap slots0) {
  if (al_fx_sub(e, s) < int64_t{3}) {
    return nullptr;
  } else {
    const auto i0 = al_at(imap, al_fx_sub(e, int64_t{1}));
    const auto i1 = al_at(imap, al_fx_sub(e, int64_t{2}));
    const auto i2 = al_at(imap, al_fx_sub(e, int64_t{3}));
    const auto i3 = al_if((al_fx_sub(e, int64_t{4}) >= s), [&]() { return al_at(imap, al_fx_sub(e, int64_t{4})); }, [&]() { return al_list(int64_t{-1}); });
    const auto lea_p = al_and(
      (al_head(i2) == int64_t{14}),
      [&]() -> AlVal {
        return al_and(
          al_equal(xav_i3(i2), int64_t{-4}),
          [&]() -> AlVal {
            return al_and(
              (al_head(i1) == int64_t{13}),
              [&]() -> AlVal {
                return al_and(
                  al_equal(xav_i2(i1), int64_t{7}),
                  [&]() -> AlVal {
                    return al_and(
                      al_equal(xav_i1(i1), xav_i1(i2)),
                      [&]() -> AlVal {
                        return al_and(
                          fixnump(xav_i2(i2)),
                          [&]() -> AlVal {
                            return (!(al_equal(xav_i1(i2), xav_i2(i2))));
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
    const auto and_p = al_and(
      (!al_truthy(lea_p)),
      [&]() -> AlVal {
        return al_and(
          (al_head(i1) == int64_t{10}),
          [&]() -> AlVal {
            return al_and(
              al_equal(xav_i2(i1), int64_t{4}),
              [&]() -> AlVal {
                return al_and(
                  (al_head(i2) == int64_t{31}),
                  [&]() -> AlVal {
                    return al_and(
                      al_equal(xav_i2(i2), int64_t{7}),
                      [&]() -> AlVal {
                        return al_and(
                          al_equal(xav_i1(i1), xav_i1(i2)),
                          [&]() -> AlVal {
                            return al_and(
                              ((al_head(i3) == int64_t{1}) || (al_head(i3) == int64_t{2})),
                              [&]() -> AlVal {
                                return al_and(
                                  al_equal(xav_i1(i3), xav_i1(i2)),
                                  [&]() -> AlVal {
                                    return al_and(
                                      fixnump(xav_i2(i3)),
                                      [&]() -> AlVal {
                                        return (!(al_equal(xav_i1(i3), xav_i2(i3))));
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
    const auto st_p = al_and(
      (!al_truthy(lea_p)),
      [&]() -> AlVal {
        return al_and(
          (!al_truthy(and_p)),
          [&]() -> AlVal {
            return al_and(
              (al_head(i1) == int64_t{10}),
              [&]() -> AlVal {
                return al_and(
                  al_equal(xav_i2(i1), int64_t{4}),
                  [&]() -> AlVal {
                    return al_and(
                      (al_head(i2) == int64_t{31}),
                      [&]() -> AlVal {
                        return al_and(
                          al_equal(xav_i2(i2), int64_t{7}),
                          [&]() -> AlVal {
                            return al_and(
                              al_equal(xav_i1(i1), xav_i1(i2)),
                              [&]() -> AlVal {
                                return al_and(
                                  (al_head(i3) == int64_t{3}),
                                  [&]() -> AlVal {
                                    return al_and(
                                      al_equal(xav_i3(i3), xav_i1(i2)),
                                      [&]() -> AlVal {
                                        return al_and(
                                          fixnump(xav_i1(i3)),
                                          [&]() -> AlVal {
                                            return al_and(
                                              (!(al_equal(xav_i1(i3), xav_i3(i3)))),
                                              [&]() -> AlVal {
                                                return [&]() -> AlVal {
                                                  const auto tr = xav_i3(i3);
                                                  return al_and(
                                                    fixnump(tr),
                                                    [&]() -> AlVal {
                                                      return ((tr >= int64_t{0}) &&
                                                        (tr < int64_t{16}) &&
                                                        (!(tr == int64_t{4})) &&
                                                        (!(tr == int64_t{5})) &&
                                                        (!(tr == int64_t{12})) &&
                                                        (!(tr == int64_t{13})));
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
                  }
                );
              }
            );
          }
        );
      }
    );
    const auto blk = al_if((al_truthy(lea_p) || al_truthy(and_p) || al_truthy(st_p)), [&]() { return xav_amir_clo_match_blk(i0, l2b, fall_blk); }, [&]() { return int64_t{-1}; });
    if (blk < int64_t{0}) {
      return nullptr;
    } else if (al_truthy(and_p) && (al_head(i3) == int64_t{2})) {
      return al_list(blk, int64_t{-1}, int64_t{0}, xav_i2(i3), xav_i3(i3), nullptr, nullptr);
    } else if (al_truthy(st_p)) {
      return al_list(
        blk,
        int64_t{-1},
        int64_t{0},
        xav_i1(i3),
        xav_i2(i3),
        xav_amir_clo_const_p(imap, s, al_fx_sub(e, int64_t{5}), xav_i3(i3)),
        nullptr
      );
    } else {
      const auto c = xav_i2(al_if(al_truthy(lea_p), [&]() { return i2; }, [&]() { return i3; }));
      const auto lim = al_fx_sub(e, (al_truthy(lea_p) ? int64_t{3} : int64_t{4}));
      const auto [vids, slots1] = xav_slot_eq_sim(imap, s, al_fx_sub(e, int64_t{1}), eq0, slots0);
      const auto v = al_map_get_or(vids, c, c);
      const auto gm = (xav_vid_match_mask_loop(vids, v, v, int64_t{0}, int64_t{0}) & int64_t{53199});
      return al_list(
        blk,
        c,
        gm,
        int64_t{0},
        int64_t{0},
        xav_amir_clo_const_p(imap, s, al_fx_sub(lim, int64_t{1}), c),
        xav_slot_eq_match_list(slots1, (gm | xav_bit(c)))
      );
    }
  }
}

/// Mark every eligible rbp frame slot in `disps` (proven bit-identical to the guarded register) with bit 4 (`G`) in `m`.
// local
[[nodiscard]] AlVal xav_amir_mark_eq_slots(XaiAmirSt st, XaiIntList disps, auto m) {
  if (al_is_null(disps)) {
    return m;
  } else {
    const auto disp = al_head(disps);
    if (xav_amir_cfi_slot_elig_p(st, int64_t{5}, disp)) {
      const auto k = xav_amir_cfi_mem_key(st, int64_t{5}, disp);
      return xav_amir_mark_eq_slots(
        st,
        al_tail(disps),
        al_if(al_is_int(k), [&]() { return xav_cfm_put(m, k, (xav_cfm_get(m, k) | int64_t{4})); }, [&]() { return m; })
      );
    } else {
      return xav_amir_mark_eq_slots(st, al_tail(disps), m);
    }
  }
}

/// True when the aligned frame word at `[base+disp]` of state `st` may hold a real closure: an unforged memory-map
/// word holding a tagged value (no raw, uninitialized, allocation or call-clobbered slot tag) in a framed function.
// local
[[nodiscard]] bool xav_amir_cfi_slot_elig_p(XaiAmirSt st, int64_t base, auto disp) {
  const auto framed = xav_flag_pm(al_at_c<2>(st), int64_t{1});
  const auto be = xav_fp_base_ea(base, al_at_c<0>(st), framed, al_at_c<10>(st));
  return (al_truthy(framed) &&
    al_is_int(be) &&
    al_is_int(disp) &&
    (disp >= int64_t{-1000000000}) &&
    (disp <= int64_t{1000000000}) &&
    al_truthy([&]() -> AlVal {
      const auto ea = al_fx_add(be, disp);
      const auto tag = xav_rs_get(al_at_c<6>(st), al_fx_add(ea, int64_t{8}));
      return (((ea & int64_t{7}) == int64_t{0}) &&
        (al_fx_add(ea, int64_t{8}) <= int64_t{-16}) &&
        ((xav_cfm_get(al_at_c<16>(st), ea) & int64_t{5}) == int64_t{0}) &&
        (al_is_null(tag) || al_eq(tag, al_sym("nfx")) || al_eq(tag, al_sym("nfx-nil"))));
    }()));
}

/// Apply closure guard `gi` (xav-amir-clo-guard-info) to `edges`: the matching edge into `(car gi)` is dropped when it is
/// never taken, otherwise a closure-eligible guarded register, its register copies, and its bit-identical eligible rbp
/// frame slots become guarded closures (G), and a guarded eligible frame word is marked guarded (memory-map bit 4).
[[nodiscard]] XaiEdgeList xav_amir_mark_clo_edges(XaiEdgeList edges, auto gi, XaiEdgeList acc) {
  if (al_is_null(edges)) {
    return al_reverse(acc);
  } else {
    const auto ed = al_head(edges);
    const auto st = al_tail(ed);
    const auto c = al_nth(int64_t{1}, gi);
    if (!(al_head(ed) == al_head(gi))) {
      return xav_amir_mark_clo_edges(al_tail(edges), gi, al_cons(ed, acc));
    } else if (al_truthy(al_nth(int64_t{5}, gi))) {
      return xav_amir_mark_clo_edges(al_tail(edges), gi, acc);
    } else if ((c >= int64_t{0}) && xav_amir_cfi_elig_p(st, c)) {
      const auto gm = (al_nth(int64_t{2}, gi) | xav_bit(c));
      const auto q = al_if(((gm & int64_t{1024}) == int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return (gm & (int64_t{1024} ^ int64_t{65535})); });
      const auto m2 = xav_amir_mark_eq_slots(st, al_nth(int64_t{6}, gi), al_at_c<16>(st));
      return xav_amir_mark_clo_edges(
        al_tail(edges),
        gi,
        al_cons(al_cons(al_head(ed), xav_amir_st_cfie(st, al_at_c<14>(st), (al_at_c<15>(st) | gm), m2, (al_at_c<17>(st) | q))), acc)
      );
    } else if ((c < int64_t{0}) &&
      xav_amir_cfi_slot_elig_p(st, al_nth(int64_t{3}, gi), al_nth(int64_t{4}, gi))) {
      const auto k = xav_amir_cfi_mem_key(st, al_nth(int64_t{3}, gi), al_nth(int64_t{4}, gi));
      return xav_amir_mark_clo_edges(
        al_tail(edges),
        gi,
        al_cons(al_cons(al_head(ed), xav_amir_st_cfi(
          st,
          al_at_c<14>(st),
          al_at_c<15>(st),
          xav_cfm_put(al_at_c<16>(st), k, (xav_cfm_get(al_at_c<16>(st), k) | int64_t{4}))
        )), acc)
      );
    } else {
      return xav_amir_mark_clo_edges(al_tail(edges), gi, al_cons(ed, acc));
    }
  }
}

/// True when the user function `lbl` of this dump reads r10 on entry (its live-on-entry mask, rt-tbls slot 7, computed
/// by xav-amir-compute-interproc): a closure body that takes its captured values from the closure in r10. A function of
/// another unit is verified there, against the same rule for its own callers.
// local
[[nodiscard]] bool xav_amir_env_reader_p(auto lbl, AlVal rt_tbls) {
  const auto amap = xav_rt_tbl(rt_tbls, int64_t{7}, nullptr);
  return (al_is_str(lbl) &&
    (!al_is_null(amap)) &&
    al_has(amap, lbl) &&
    (!((al_get(amap, lbl) & int64_t{1024}) == int64_t{0})));
}

/// Label that the same-block `lea-rip` feeding GPR `r` at `imap[i]` (scanning back at most `rem` instructions through
/// `mov` and `lea r, [s+0]` copies) materialized, or nil when a label, call, other write or the scan limit comes first.
// local
[[nodiscard]] AlVal xav_amir_lrip_src(XaiInstVec imap, int64_t i, int64_t r, int64_t rem) {
  if ((i < int64_t{0}) || (rem < int64_t{0})) {
    return nullptr;
  } else {
    const auto ins = al_at(imap, i);
    const auto op = al_head(ins);
    if ((op == int64_t{0}) || (op == int64_t{9}) || (op == int64_t{59})) {
      return nullptr;
    } else if ((xav_gpr_write_superset(ins) & xav_bit(r)) == int64_t{0}) {
      return xav_amir_lrip_src(imap, al_fx_sub(i, int64_t{1}), r, al_fx_sub(rem, int64_t{1}));
    } else if ((op == int64_t{15}) && al_equal(xav_i1(ins), r) && al_is_str(xav_i2(ins))) {
      return xav_i2(ins);
    } else if ((op == int64_t{1}) && al_equal(xav_i1(ins), r) && al_truthy(fixnump(xav_i2(ins)))) {
      return xav_amir_lrip_src(
        imap,
        al_fx_sub(i, int64_t{1}),
        xav_i2(ins),
        al_fx_sub(rem, int64_t{1})
      );
    } else if ((op == int64_t{14}) &&
      al_equal(xav_i1(ins), r) &&
      al_truthy(fixnump(xav_i2(ins))) &&
      al_equal(xav_i3(ins), int64_t{0})) {
      return xav_amir_lrip_src(
        imap,
        al_fx_sub(i, int64_t{1}),
        xav_i2(ins),
        al_fx_sub(rem, int64_t{1})
      );
    } else {
      return nullptr;
    }
  }
}

/// Immediate last stored into GPR `r` before `imap[i]` within the same straight-line block, following plain `mov` and
/// `lea r, [s+0]` copies up to `rem` instructions back, or nil when a label, call, other write, or the limit comes first.
// local
[[nodiscard]] AlVal xav_amir_const_copy_src(XaiInstVec imap, int64_t i, int64_t r, int64_t rem) {
  if ((i < int64_t{0}) || (rem < int64_t{0})) {
    return nullptr;
  } else {
    const auto ins = al_at(imap, i);
    const auto op = al_head(ins);
    if ((op == int64_t{0}) || (op == int64_t{9}) || (op == int64_t{59})) {
      return nullptr;
    } else if ((xav_gpr_write_superset(ins) & xav_bit(r)) == int64_t{0}) {
      return xav_amir_const_copy_src(imap, al_fx_sub(i, int64_t{1}), r, al_fx_sub(rem, int64_t{1}));
    } else if ((op == int64_t{4}) && al_equal(xav_i1(ins), r) && al_truthy(fixnump(xav_i2(ins)))) {
      return xav_i2(ins);
    } else if (((op == int64_t{24}) || (op == int64_t{27}) || (op == int64_t{163})) &&
      al_equal(xav_i1(ins), r) &&
      al_equal(xav_i2(ins), r)) {
      return int64_t{0};
    } else if ((op == int64_t{1}) && al_equal(xav_i1(ins), r) && al_truthy(fixnump(xav_i2(ins)))) {
      return xav_amir_const_copy_src(
        imap,
        al_fx_sub(i, int64_t{1}),
        xav_i2(ins),
        al_fx_sub(rem, int64_t{1})
      );
    } else if ((op == int64_t{14}) &&
      al_equal(xav_i1(ins), r) &&
      al_truthy(fixnump(xav_i2(ins))) &&
      al_equal(xav_i3(ins), int64_t{0})) {
      return xav_amir_const_copy_src(
        imap,
        al_fx_sub(i, int64_t{1}),
        xav_i2(ins),
        al_fx_sub(rem, int64_t{1})
      );
    } else {
      return nullptr;
    }
  }
}

/// True when `rt_f16_widen_v`'s `half` selector in `rsi` (reg 6) is proven in `{0, 1}` via a same-block constant/copy
/// or an active unsigned upper bound `<= 2`, bounding `[buf + (half << 3) .. +8)` inside the 16-byte scratch buffer.
// local
[[nodiscard]] bool xav_amir_half_ok_p(XaiAmirSt st, XaiInstVec imap, int64_t idx) {
  const auto h = xav_amir_const_copy_src(imap, al_fx_sub(idx, int64_t{1}), int64_t{6}, int64_t{64});
  return ((al_truthy(fixnump(h)) && ((h == int64_t{0}) || (h == int64_t{1}))) ||
    ((!((al_at_c<12>(st) & int64_t{64}) == int64_t{0})) &&
      (al_get(al_at_c<11>(st), int64_t{6}) <= int64_t{2})));
}

/// Closure-environment check of transfer `ins` at `idx` of function `fn-name` in state `st`: a user function that reads
/// r10 on entry (xav-amir-env-reader-p) takes its captured values from the closure in r10, which holds them only when it
/// is the closure the body was allocated for, the one whose code word an indirect closure transfer jumps through
/// (xav-amir-cfi-tgt-err). Any other entry is refused: a direct call or jump naming the reader, and an indirect
/// transfer through an exact entry address (E, resolved to its same-block lea-rip by xav-amir-lrip-src, unresolved
/// while the dump has a reader: fail closed), except a self transfer whose r10 is still its entry closure (EN).
/// Also verifies that `rt_f16_widen_v`'s `half` selector in `rsi` is proven in `{0, 1}`.
[[nodiscard]] std::string xav_amir_cfi_env_err(std::vector<AlVal> ins, XaiAmirSt st, XaiInstVec imap, AlVal rt_tbls, int64_t idx, std::string fn_name) {
  const auto op = al_head(ins);
  const auto tgt = [&]() -> AlVal {
    if ((op == int64_t{7}) || (op == int64_t{8}) || (op == int64_t{9})) {
      return xav_i1(ins);
    } else if ((op == int64_t{5}) || (op == int64_t{6})) {
      return xav_i2(ins);
    } else {
      return nullptr;
    }
  }();
  const auto ireg = [&]() -> AlVal {
    if ((op == int64_t{59}) || (op == int64_t{60})) {
      return xav_i1(ins);
    } else if (al_equal(tgt, "rt_tail_guard")) {
      return int64_t{11};
    } else {
      return int64_t{-1};
    }
  }();
  const auto lbl = [&]() -> AlVal {
    if (al_is_str(tgt) && (!(al_string_eq_at(tgt, int64_t{0}, "rt_")))) {
      return tgt;
    } else if (al_truthy(fixnump(ireg)) &&
      (ireg >= int64_t{0}) &&
      xav_cfi_has_p(al_at_c<14>(st), int64_t{32}, ireg) &&
      (al_len(xav_rt_tbl(rt_tbls, int64_t{12}, AlMap{})) > int64_t{0})) {
      const auto l = xav_amir_lrip_src(imap, al_fx_sub(idx, int64_t{1}), ireg, int64_t{24});
      if (al_is_null(l)) {
        return al_sym("unknown");
      } else {
        return l;
      }
    } else {
      return nullptr;
    }
  }();
  if (al_equal(tgt, "rt_f16_widen_v")) {
    if (xav_amir_half_ok_p(st, imap, idx)) {
      return "";
    } else {
      return "rt_f16_widen_v half selector in rsi is not proven in {0, 1}";
    }
  } else if (!(al_eq(lbl, al_sym("unknown")) || (al_is_str(lbl) && xav_amir_env_reader_p(lbl, rt_tbls)))) {
    return "";
  } else if (al_equal(lbl, fn_name) && xav_cfe_en_p(al_at_c<17>(st))) {
    return "";
  } else {
    return al_cat("function ", al_if(al_is_str(lbl), [&]() { return lbl; }, [&]() { return "<indirect entry>"; }), " reads r10 as its closure environment but is entered ", xav_amir_env_entry_why(st, al_equal(lbl, fn_name)));
  }
}

/// Why state `st` may not enter a function that reads r10 on entry (xav-amir-cfi-env-err; `self-p` a self transfer,
/// the edge back into its entry block included): the existing guard and static-record reasons first, then the
/// identity reason (another closure, even a guarded one, may hold fewer captured slots than the body reads).
// local
[[nodiscard]] std::string xav_amir_env_entry_why(XaiAmirSt st, bool self_p) {
  if (!(xav_cfi_has_p(al_at_c<15>(st), int64_t{0}, int64_t{10}))) {
    return "with an r10 that is not a guarded closure";
  } else if (xav_cfi_has_p(al_at_c<14>(st), int64_t{16}, int64_t{10})) {
    return "with a static closure record in r10 (no captured slots)";
  } else if (self_p) {
    return "again with an r10 other than its unmodified entry closure";
  } else {
    return "directly, not through the code word of its own closure (another closure may hold fewer captured slots)";
  }
}

/// Immediate the last same-block write of GPR `r` before `imap[i]` stored (`mov r, imm`, or a zeroing `xor` / `sub r,
/// r`; scanning back at most `rem` instructions), or nil when a label, call, any other write or the limit comes first.
// local
[[nodiscard]] AlVal xav_amir_const_src(XaiInstVec imap, int64_t i, int64_t r, int64_t rem) {
  if ((i < int64_t{0}) || (rem < int64_t{0})) {
    return nullptr;
  } else {
    const auto ins = al_at(imap, i);
    const auto op = al_head(ins);
    if ((op == int64_t{0}) || (op == int64_t{9}) || (op == int64_t{59})) {
      return nullptr;
    } else if ((xav_gpr_write_superset(ins) & xav_bit(r)) == int64_t{0}) {
      return xav_amir_const_src(imap, al_fx_sub(i, int64_t{1}), r, al_fx_sub(rem, int64_t{1}));
    } else if ((op == int64_t{4}) && al_equal(xav_i1(ins), r) && al_truthy(fixnump(xav_i2(ins)))) {
      return xav_i2(ins);
    } else if (((op == int64_t{24}) || (op == int64_t{27}) || (op == int64_t{163})) &&
      al_equal(xav_i1(ins), r) &&
      al_equal(xav_i2(ins), r)) {
      return int64_t{0};
    } else {
      return nullptr;
    }
  }
}

/// Number of SysV argument registers (rdi, rsi, rdx, rcx, r8, r9 in order) up to the last one GPR mask `m` holds: the
/// arity a closure body with live-on-entry mask `m` must declare.
[[nodiscard]] int64_t xav_amir_arity_need(int64_t m) {
  if (!((m & int64_t{512}) == int64_t{0})) {
    return int64_t{6};
  } else if (!((m & int64_t{256}) == int64_t{0})) {
    return int64_t{5};
  } else if (!((m & int64_t{2}) == int64_t{0})) {
    return int64_t{4};
  } else if (!((m & int64_t{4}) == int64_t{0})) {
    return int64_t{3};
  } else if (!((m & int64_t{64}) == int64_t{0})) {
    return int64_t{2};
  } else if (!((m & int64_t{128}) == int64_t{0})) {
    return int64_t{1};
  } else {
    return int64_t{0};
  }
}

/// Capture-count and arity check of a transfer to rt_alloc_clo at `idx` of `imap` from state `st`: the closure body it
/// allocates for (the same-block lea-rip of rdi, xav-amir-lrip-src) reads `k` captured slots of its environment (rt-tbls
/// slot 12, xav-amir-env-extents; 0 when it reads none), so `nenv` in rdx must be a same-block constant of at least `k`
/// (xav-amir-const-src); and it reads the argument registers of its live-on-entry mask (rt-tbls slot 7), so the arity
/// in rsi must be a same-block constant covering them (a negative one never passes an arity guard): a guarded closure
/// call trusts the arity word for the registers it passes (xav-amir-clo-arity-mask). An rdi that is no exact entry
/// address is xav-amir-cfi-sink-err's to refuse; an unresolved one, an unbounded extent and a body the dump does not
/// define (but in Tier A another unit's export) fail closed.
// local
[[nodiscard]] std::string xav_amir_alloc_clo_err(XaiAmirSt st, XaiInstVec imap, int64_t idx, AlVal rt_tbls) {
  if (!(xav_cfi_has_p(al_at_c<14>(st), int64_t{32}, int64_t{7}))) {
    return "";
  } else {
    const auto lbl = xav_amir_lrip_src(imap, al_fx_sub(idx, int64_t{1}), int64_t{7}, int64_t{64});
    const auto ext = xav_rt_tbl(rt_tbls, int64_t{12}, AlMap{});
    const auto amap = xav_rt_tbl(rt_tbls, int64_t{7}, AlMap{});
    const auto k = [&]() -> AlVal {
      if (!al_is_str(lbl)) {
        return int64_t{0};
      } else if (al_has(ext, lbl)) {
        return al_get(ext, lbl);
      } else {
        return int64_t{0};
      }
    }();
    const auto need = al_if((al_is_str(lbl) && al_has(amap, lbl)), [&]() { return xav_amir_arity_need(al_narrow<int64_t>(al_get(amap, lbl))); }, [&]() { return int64_t{0}; });
    const auto arity = al_if((need > int64_t{0}), [&]() { return xav_amir_const_src(imap, al_fx_sub(idx, int64_t{1}), int64_t{6}, int64_t{64}); }, [&]() { return int64_t{0}; });
    const auto nenv = al_if((k > int64_t{0}), [&]() { return xav_amir_const_src(imap, al_fx_sub(idx, int64_t{1}), int64_t{2}, int64_t{64}); }, [&]() { return int64_t{0}; });
    if (!al_is_str(lbl)) {
      return "rt_alloc_clo code pointer rdi is not a same-block lea-rip of a function entry";
    } else if ((!(al_has(amap, lbl))) &&
      (xav_rt_strict_unpriv_p(rt_tbls) || al_truthy(xav_amir_fn_same_unit_p(lbl)))) {
      return al_cat("rt_alloc_clo of ", lbl, ", a closure body this dump does not define (its captured slots are unknown)");
    } else if ((need > int64_t{0}) &&
      ((!al_truthy(fixnump(arity))) || ((arity >= int64_t{0}) && (arity < need)))) {
      return al_cat("rt_alloc_clo of ", lbl, " declares arity ", al_if(al_truthy(fixnump(arity)), [&]() { return al_str(arity); }, [&]() { return "<no same-block constant>"; }), " in rsi, but its body reads ", al_str(need), " argument registers");
    } else if (k == int64_t{0}) {
      return "";
    } else if (k >= xav_env_unbounded()) {
      return al_cat("rt_alloc_clo of ", lbl, ", whose closure environment escapes or is read at an unknown offset");
    } else if (!al_truthy(fixnump(nenv))) {
      return al_cat("rt_alloc_clo of ", lbl, " (its body reads ", al_str(k), " captured slots) with no same-block constant nenv in rdx");
    } else if (nenv < k) {
      return al_cat("rt_alloc_clo of ", lbl, " allocates ", al_str(nenv), " captured slots, but its body reads ", al_str(k));
    } else {
      return "";
    }
  }
}

/// True when local label `lbl` of `imap` starts a block whose first instruction calls or jumps to rt_sandbox_fuel_err:
/// the cold fuel-exhaustion stub of a framed loop-header tick (xa-be-x64-emit-sb-fuel-loop).
// local
[[nodiscard]] bool xav_amir_fuel_stub_p(XaiInstVec imap, auto lbl, int64_t i, int64_t n) {
  if (i >= n) {
    return false;
  } else if (al_truthy([&]() -> AlVal {
    const auto ins = al_at(imap, i);
    return ((al_head(ins) == int64_t{0}) && al_equal(xav_lbl_key(xav_i1(ins)), xav_lbl_key(lbl)));
  }())) {
    const auto j = xav_amir_skip_lbl_idx(imap, al_fx_add(i, int64_t{1}), n);
    return ((j < n) &&
      al_truthy([&]() -> AlVal {
        const auto nx = al_at(imap, j);
        return (((al_head(nx) == int64_t{9}) || (al_head(nx) == int64_t{7})) &&
          al_equal(xav_i1(nx), "rt_sandbox_fuel_err"));
      }()));
  } else {
    return xav_amir_fuel_stub_p(imap, lbl, al_fx_add(i, int64_t{1}), n);
  }
}

/// First index at or after `i` (below `n`) of `imap` that is no label pseudo-instruction.
// local
[[nodiscard]] int64_t xav_amir_skip_lbl_idx(XaiInstVec imap, int64_t i, int64_t n) {
  if ((i < n) && (al_head(al_at(imap, i)) == int64_t{0})) {
    return xav_amir_skip_lbl_idx(imap, al_fx_add(i, int64_t{1}), n);
  } else {
    return i;
  }
}

/// Fuel tick shape check of the fuel store `ins` = `(71 328 r)` at `idx`: "" when the instruction before it is the
/// `sub r, imm` that produced r (its flags reach the check) and the one after it is `jl` to rt_sandbox_fuel_err or to
/// a cold stub calling it (xav-amir-fuel-stub-p), the compiler fuel tick; else why not. Without that trap a guest could
/// keep storing smaller budgets past zero until the signed 64-bit fuel wraps around to a huge positive value.
[[nodiscard]] std::string xav_amir_fuel_tick_err(std::vector<AlVal> ins, XaiInstVec imap, int64_t idx) {
  const auto n = al_len(imap);
  const auto r = xav_i2(ins);
  const auto pv = al_if((idx > int64_t{0}), [&]() { return al_at(imap, al_fx_sub(idx, int64_t{1})); }, [&]() { return al_list(int64_t{-1}); });
  const auto nx = al_if((al_fx_add(idx, int64_t{1}) < n), [&]() { return al_at(imap, al_fx_add(idx, int64_t{1})); }, [&]() { return al_list(int64_t{-1}); });
  const auto tgt = al_if((al_head(nx) == int64_t{5}), [&]() { return xav_i2(nx); }, [&]() { return nullptr; });
  if (!((al_head(pv) == int64_t{12}) && al_equal(xav_i1(pv), r))) {
    return "sandbox fuel gs:[328] store not directly after the subtraction of its fuel tick";
  } else if (!((al_head(nx) == int64_t{5}) &&
    al_equal(xav_i1(nx), "l") &&
    (al_equal(tgt, "rt_sandbox_fuel_err") || xav_amir_fuel_stub_p(imap, tgt, int64_t{0}, n)))) {
    return "sandbox fuel gs:[328] store not directly followed by the jl rt_sandbox_fuel_err trap of its fuel tick";
  } else {
    return "";
  }
}

/// Why some edge of `edges` into the entry block 0 of a function that reads r10 on entry may not re-enter its body
/// (`need` bit 2, xav-amir-verify-fn), or "": every such edge must still carry the unmodified entry closure in r10
/// (EN, xav-cfe-en-p), since a jump back re-enters the body with that environment (xav-amir-cfi-env-err).
[[nodiscard]] std::string xav_amir_entry_edges_err(XaiEdgeList edges) {
  if (al_is_null(edges)) {
    return "";
  } else if ((al_head(al_head(edges)) == int64_t{0}) &&
    (!xav_cfe_en_p(al_at_c<17>(al_tail(al_head(edges)))))) {
    const auto st = al_tail(al_head(edges));
    return al_cat("jump back to the entry of a function that reads r10 as its closure environment with an r10 ", [&]() -> AlVal {
      if ((!(xav_cfi_has_p(al_at_c<15>(st), int64_t{0}, int64_t{10}))) ||
        xav_cfi_has_p(al_at_c<14>(st), int64_t{16}, int64_t{10})) {
        return "that is not a guarded closure (or is a static closure record)";
      } else {
        return "other than its unmodified entry closure";
      }
    }());
  } else {
    return xav_amir_entry_edges_err(al_tail(edges));
  }
}

