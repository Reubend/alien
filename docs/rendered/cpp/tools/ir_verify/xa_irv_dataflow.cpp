// [Alien pure view (cpp) | 186 fns, 0 structs | 0 effectful]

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

[[nodiscard]] int64_t xav_fp_mask_loop(XaiFpMap fpm, int64_t r, int64_t acc);
[[nodiscard]] AlVal xav_fpm_add_off(auto base_ea, auto imm);
[[nodiscard]] XaiFpMap xav_fpm_catch_changed(XaiFpMap fpm);
[[nodiscard]] XaiFpMap xav_fpm_catch_changed_loop(XaiFpMap fpm, int64_t r);
[[nodiscard]] bool xav_fpm_bare_p(XaiFpMap fpm);
[[nodiscard]] AlVal xav_us_revapp(auto acc, auto tail);
[[nodiscard]] bool xav_us_hit_p(auto u, int64_t a, int64_t b);
[[nodiscard]] int64_t xav_us_first_hit(auto u, int64_t a, int64_t b);
[[nodiscard]] AlVal xav_us_union_loop(auto u, auto v);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_update_vkind_mem(std::vector<AlVal> ins, auto prev_ins, int64_t prev_vk, int64_t prev_nfx, int64_t rsp, bool framed, int64_t nslots, int64_t vk, XaiRslotsMap rslots, bool r10_alloc, int64_t nfx, XaiStrSet code_lbls, XaiFpMap fpm);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_update_vkind_alu(std::vector<AlVal> ins, auto prev_ins, int64_t prev_vk, int64_t prev_nfx, int64_t rsp, bool framed, int64_t nslots, int64_t vk, XaiRslotsMap rslots, bool r10_alloc, int64_t nfx, XaiStrSet code_lbls, XaiFpMap fpm);
[[nodiscard]] bool xav_imm_mov_p(auto prev_ins, int64_t r, int64_t other);
[[nodiscard]] int64_t xav_imul_imm_kind(auto imm);

/// Resolve a memory-access base register to its entry_rsp-relative offset (`i64`), `'raw` (unframed rbp or
/// unknown stack offset), or `nil` when the register is not known to be rbp/rsp-derived (R2-03).
[[nodiscard]] AlVal xav_fp_base_ea(int64_t base, int64_t rsp, bool framed, XaiFpMap fpm) {
  if (base == int64_t{4}) {
    return rsp;
  } else if (base == int64_t{5}) {
    if (framed) {
      return int64_t{-8};
    } else {
      return al_sym("raw");
    }
  } else if (al_len(fpm) == int64_t{0}) {
    return nullptr;
  } else {
    return al_map_get_or(fpm, base, nullptr);
  }
}

/// 16-bit mask of the GPRs holding a frame address: rsp and rbp (this frame's or, unframed, the caller's) always, plus
/// every register `fpm` tracks as rbp/rsp-derived (keys 0..15; keys 16..31 carry catch-record provenance instead).
[[nodiscard]] int64_t xav_fp_mask(XaiFpMap fpm) {
  if (xav_fpm_bare_p(fpm)) {
    return int64_t{48};
  } else {
    return xav_fp_mask_loop(fpm, int64_t{0}, int64_t{48});
  }
}

/// Accumulate into `acc` the bit of every register from `r` up to 15 that `fpm` tracks as frame-derived.
[[nodiscard]] int64_t xav_fp_mask_loop(XaiFpMap fpm, int64_t r, int64_t acc) {
  if (r >= int64_t{16}) {
    return acc;
  } else {
    return xav_fp_mask_loop(
      fpm,
      al_fx_add(r, int64_t{1}),
      al_if(al_has(fpm, r), [&]() { return (acc | xav_bitm(r)); }, [&]() { return acc; })
    );
  }
}

/// Delete a single register `r`'s frame (`r`) and TC (`r+16`) provenance from `fpm` in O(1) without looping.
[[nodiscard]] XaiFpMap xav_fpm_del_reg(XaiFpMap fpm, int64_t r) {
  if (xav_fpm_bare_p(fpm)) {
    return fpm;
  } else {
    const auto f1 = al_if(al_has(fpm, r), [&]() { return al_del(fpm, r); }, [&]() { return fpm; });
    if (al_has(f1, al_fx_add(r, int64_t{16}))) {
      return al_del(f1, al_fx_add(r, int64_t{16}));
    } else {
      return f1;
    }
  }
}

/// Delete every register whose bit is set in `mask` from `fpm`, both its frame provenance (key r) and its
/// catch-record provenance (key r + 16), terminating as soon as `mask` or `fpm` becomes empty.
[[nodiscard]] XaiFpMap xav_fpm_del_mask_loop(XaiFpMap fpm, int64_t mask, int64_t r) {
  if ((mask == int64_t{0}) || (r >= int64_t{16}) || (al_len(fpm) == int64_t{0})) {
    return fpm;
  } else if ((mask & int64_t{1}) == int64_t{0}) {
    return xav_fpm_del_mask_loop(fpm, al_shr(mask, int64_t{1}), al_fx_add(r, int64_t{1}));
  } else {
    const auto f1 = al_if(al_has(fpm, r), [&]() { return al_del(fpm, r); }, [&]() { return fpm; });
    const auto f2 = al_if(al_has(f1, al_fx_add(r, int64_t{16})), [&]() { return al_del(f1, al_fx_add(r, int64_t{16})); }, [&]() { return f1; });
    return xav_fpm_del_mask_loop(f2, al_shr(mask, int64_t{1}), al_fx_add(r, int64_t{1}));
  }
}

/// Clear every GPR in bitmask `mask` (bits 0..15) from the rbp/rsp-derived pointer map `fpm`. When bit 16 (`65536`) is
/// set (vector scratch helpers that return their `rdi` buffer pointer in `rax`), copy `fpm[7]` onto `fpm[0]`.
[[nodiscard]] XaiFpMap xav_fpm_del_mask(XaiFpMap fpm, int64_t mask) {
  if ((mask == int64_t{0}) || xav_fpm_bare_p(fpm)) {
    return fpm;
  } else {
    const auto ret_rdi_fp = (!((mask & int64_t{65536}) == int64_t{0}));
    const auto be = al_if(al_truthy(ret_rdi_fp), [&]() { return al_map_get_or(fpm, int64_t{7}, nullptr); }, [&]() { return nullptr; });
    const auto f1 = xav_fpm_del_mask_loop(fpm, (mask & int64_t{65535}), int64_t{0});
    if (al_truthy(ret_rdi_fp) && (!al_is_null(be))) {
      return al_put(f1, int64_t{0}, be);
    } else {
      return f1;
    }
  }
}

/// Mark every GPR in `mask` from `r` on, rsp and rbp excepted, as a frame address of unknown offset ('raw), dropping
/// any catch-record provenance it carried.
[[nodiscard]] XaiFpMap xav_fpm_taint_mask(XaiFpMap fpm, int64_t mask, int64_t r) {
  if (r >= int64_t{16}) {
    return fpm;
  } else if (((mask & xav_bitm(r)) == int64_t{0}) || (r == int64_t{4}) || (r == int64_t{5})) {
    return xav_fpm_taint_mask(fpm, mask, al_fx_add(r, int64_t{1}));
  } else {
    return xav_fpm_taint_mask(
      al_put(al_if(al_has(fpm, al_fx_add(r, int64_t{16})), [&]() { return al_del(fpm, al_fx_add(r, int64_t{16})); }, [&]() { return fpm; }), r, al_sym("raw")),
      mask,
      al_fx_add(r, int64_t{1})
    );
  }
}

/// Thread-context (TC) provenance of register `r` (key r + 16), tracked like its frame provenance (key r): a pair
/// `(kind . off)` for a pointer `off` bytes past a tracked base, 'raw for a TC-derived pointer of unknown base or
/// offset, or nil. Kinds: 'tcb (the TC base, gs:[0]), 'ctop (the innermost catch record, gs:[208]), 'cslot (the free
/// record slot h.catch.enter fills: gs:[208] + 32 or gs:[0] + 8704) and 'cprev (the previous record, `[ctop+0]`).
[[nodiscard]] AlVal xav_fpm_tc_prov(XaiFpMap fpm, int64_t r) {
  if (xav_fpm_bare_p(fpm)) {
    return nullptr;
  } else {
    return al_map_get_or(fpm, al_fx_add(r, int64_t{16}), nullptr);
  }
}

/// Exact catch-record kind of register `r`: the kind of a TC pointer at offset 0 from its base, else nil ('raw and
/// offset pointers included). Only an exact 'cslot base may receive rbp and rsp (xav-amir-escape-allowed-p), and only an
/// exact 'cslot or 'cprev value may become gs:[208] (xav-amir-implicit-mem-err).
[[nodiscard]] AlVal xav_fpm_tc_kind(XaiFpMap fpm, int64_t r) {
  if (xav_fpm_bare_p(fpm)) {
    return nullptr;
  } else {
    const auto p = al_map_get_or(fpm, al_fx_add(r, int64_t{16}), nullptr);
    if (al_is_pair(p) && al_equal(al_tail(p), int64_t{0})) {
      return al_head(p);
    } else {
      return nullptr;
    }
  }
}

/// Canonical TC provenance: an offset that left the bounded range (see xav-fpm-add-off) makes the pointer 'raw (the
/// free catch slot is made canonical by xav-tc-canon-fpm, which needs the state's catch-chain facts).
[[nodiscard]] AlVal xav_tc_canon(auto p) {
  if (al_is_pair(p) && (!al_is_int(al_tail(p)))) {
    return al_sym("raw");
  } else {
    return p;
  }
}

/// TC provenance `p` that `lea`/`add`/`sub` computed in state `fpm`, with the free catch-record slot made canonical:
/// `ctop + 32` is the free 'cslot only on a path where the chain is proven non-empty (key 32 'cnonempty, set on the
/// non-zero edge of a gs:[208] test by xav-amir-cnonempty-blk): with gs:[208] == 0 it would be address 0x20, a NULL-page
/// record that the depth check `cmp slot, tcb + 63392; jae` passes, so otherwise it stays a TC pointer of unknown
/// offset; and `tcb + 8704`, the first catch-record slot, is the free 'cslot only while the chain is proven empty (key 32
/// 'cempty, the zero edge, xav-amir-cempty-blk); otherwise it stays a catch-stack pointer that can neither be written
/// through nor become gs:[208].
[[nodiscard]] AlVal xav_tc_canon_fpm(XaiFpMap fpm, auto p) {
  const auto cf = al_map_get_or(fpm, int64_t{32}, nullptr);
  if (!al_is_pair(p)) {
    return p;
  } else if (al_eq(al_head(p), al_sym("ctop")) && al_equal(al_tail(p), int64_t{32})) {
    if (al_eq(cf, al_sym("cnonempty"))) {
      return al_cons(al_sym("cslot"), int64_t{0});
    } else {
      return al_sym("raw");
    }
  } else if (al_eq(cf, al_sym("cempty")) &&
    al_eq(al_head(p), al_sym("tcb")) &&
    al_equal(al_tail(p), int64_t{8704})) {
    return al_cons(al_sym("cslot"), int64_t{0});
  } else {
    return p;
  }
}

/// Drop the catch-chain facts of `fpm` where gs:[208] may change (calls, unwinds, gs: stores), since each describes the
/// current chain top or its free slot: the emptiness proof (key 32, 'cempty or 'cnonempty), the fill state of the free
/// record (key 33, xav-amir-cslot-fill-step) and the proof that the free slot lies inside the catch-record stack (key 34
/// 'cbound, xav-amir-cbound-blk). The catch stack of the records this function installed (key 35, xav-amir-cstack-step)
/// is kept: every verified function leaves gs:[208] as it found it.
[[nodiscard]] XaiFpMap xav_fpm_drop_catch_facts(XaiFpMap fpm) {
  const auto f1 = al_if(al_has(fpm, int64_t{32}), [&]() { return al_del(fpm, int64_t{32}); }, [&]() { return fpm; });
  const auto f2 = al_if(al_has(f1, int64_t{33}), [&]() { return al_del(f1, int64_t{33}); }, [&]() { return f1; });
  if (al_has(f2, int64_t{34})) {
    return al_del(f2, int64_t{34});
  } else {
    return f2;
  }
}

/// Move TC provenance `p` by the immediate `imm` (`lea`, `add`, `sub`): nil stays nil, and 'raw, an unbounded immediate
/// or an overflowing offset give 'raw, so no arithmetic launders a TC pointer.
[[nodiscard]] AlVal xav_tc_prov_add(auto p, auto imm) {
  if (al_is_null(p)) {
    return nullptr;
  } else if (al_is_pair(p)) {
    return xav_tc_canon(al_cons(al_head(p), xav_fpm_add_off(al_tail(p), imm)));
  } else {
    return al_sym("raw");
  }
}

/// Join two TC provenances (`cmovcc`, CFG merges): equal values survive and any disagreement, a TC pointer on one side
/// only included, widens to 'raw.
[[nodiscard]] AlVal xav_tc_join(auto a, auto b) {
  if (al_is_null(a) && al_is_null(b)) {
    return nullptr;
  } else if (al_equal(a, b)) {
    return a;
  } else {
    return al_sym("raw");
  }
}

/// True when some GPR of bitmask `mask`, from `r` up, carries TC provenance (keys 16..31 of `fpm`).
[[nodiscard]] bool xav_tc_any_p(XaiFpMap fpm, int64_t mask, int64_t r) {
  if ((r >= int64_t{16}) || (al_shr(mask, r) == int64_t{0}) || xav_fpm_bare_p(fpm)) {
    return false;
  } else if ((!((mask & xav_bit(r)) == int64_t{0})) && al_has(fpm, al_fx_add(r, int64_t{16}))) {
    return true;
  } else {
    return xav_tc_any_p(fpm, mask, al_fx_add(r, int64_t{1}));
  }
}

/// Mark every GPR in `mask` from `r` on, rsp and rbp excepted, as a TC pointer of unknown base and offset ('raw).
[[nodiscard]] XaiFpMap xav_fpm_tc_taint_mask(XaiFpMap fpm, int64_t mask, int64_t r) {
  if (r >= int64_t{16}) {
    return fpm;
  } else if (((mask & xav_bit(r)) == int64_t{0}) || (r == int64_t{4}) || (r == int64_t{5})) {
    return xav_fpm_tc_taint_mask(fpm, mask, al_fx_add(r, int64_t{1}));
  } else {
    return xav_fpm_tc_taint_mask(
      al_put(fpm, al_fx_add(r, int64_t{16}), al_sym("raw")),
      mask,
      al_fx_add(r, int64_t{1})
    );
  }
}

/// True when `[off, off+w)` overlaps either catch-record stack: the primary one at `[8704..63392)` that h.catch.enter
/// fills and the overflow records the runtime's closure call barrier places at `[66624..69632)`; both hold prev links
/// (TC pointers) and saved rbp/rsp words.
// local
[[nodiscard]] bool xav_tc_catch_stack_overlap_p(int64_t off, int64_t w) {
  const auto end = al_fx_add(off, w);
  return (((off < int64_t{63392}) && (end > int64_t{8704})) ||
    ((off < int64_t{69632}) && (end > int64_t{66624})));
}

/// Allowlist of the thread-context bytes a load may read as plain data: `[off, off+w)` lies inside one word that never
/// holds a stack address, a TC pointer or a pointer to runtime memory holding either (docs/internals.md lists the
/// audit of the whole 128 KiB TC block): nursery-start gs:[16] (a GC heap address), nursery-size gs:[32], extra-argc
/// gs:[200], mv-count gs:[216], the GC-scanned value slots mv-roots gs:[232..264), root-stash gs:[65480] and the reader
/// cache gs:[69744..69800), the sandbox mode and fuel gs:[320..336), extra-args gs:[512..8704), arena-base/depth
/// gs:[65488..65504) and the FFI heap pointer and limit gs:[70016..70032). Every other byte (the TC base, the catch
/// chain and both catch-record stacks, the arena stack with its saved rbp and catch-top words, the xa-try / sandbox
/// unwind record, stack limits, JIT root-range pointers, the FFI frame chain, the ACR words at 122880.. and everything
/// outside the block) fails closed: its load is a frame address and a TC pointer of unknown offset.
[[nodiscard]] bool xav_tc_clean_p(int64_t off, int64_t w) {
  const auto end = al_fx_add(off, w);
  return (((off >= int64_t{16}) && (end <= int64_t{24})) ||
    ((off >= int64_t{32}) && (end <= int64_t{40})) ||
    ((off >= int64_t{40}) && (end <= int64_t{48})) ||
    ((off >= int64_t{56}) && (end <= int64_t{64})) ||
    ((off >= int64_t{200}) && (end <= int64_t{208})) ||
    ((off >= int64_t{216}) && (end <= int64_t{224})) ||
    ((off >= int64_t{232}) && (end <= int64_t{264})) ||
    ((off >= int64_t{320}) && (end <= int64_t{336})) ||
    ((off >= int64_t{512}) && (end <= int64_t{8704})) ||
    ((off >= int64_t{65480}) && (end <= int64_t{65504})) ||
    ((off >= int64_t{69744}) && (end <= int64_t{69800})) ||
    ((off >= int64_t{70016}) && (end <= int64_t{70032})));
}

/// Taint mask of loading `[disp, disp + w)` through TC provenance `p`: bit 1 when the bytes may hold a TC pointer, bit
/// 2 when they may hold a stack address. Through the TC base both bits are set unless the bytes are plain data
/// (xav-tc-clean-p, the allowlist); through a catch record (ctop/cslot/cprev, 32 bytes) bit 1 marks the prev link and
/// bit 2 the saved rbp/rsp; an unknown base, offset or displacement and bytes outside the record set both; 0 when `p`
/// is nil.
[[nodiscard]] int64_t xav_tc_load_taint(auto p, auto disp, int64_t w) {
  if (al_is_null(p)) {
    return int64_t{0};
  } else if ((!al_is_pair(p)) ||
    (!al_is_int(al_tail(p))) ||
    (!(al_is_int(disp) && (disp >= int64_t{-1000000000}) && (disp <= int64_t{1000000000})))) {
    return int64_t{3};
  } else {
    const auto e = al_fx_add(al_tail(p), disp);
    const auto end = al_fx_add(e, w);
    if (al_eq(al_head(p), al_sym("tcb"))) {
      if (xav_tc_clean_p(e, w)) {
        return int64_t{0};
      } else {
        return int64_t{3};
      }
    } else if ((e < int64_t{0}) || (end > int64_t{32})) {
      return int64_t{3};
    } else {
      return (((e < int64_t{8}) ? int64_t{1} : int64_t{0}) | (((e < int64_t{24}) && (end > int64_t{8})) ? int64_t{2} : int64_t{0}));
    }
  }
}

/// True when loading `[base+disp .. +w)` may read a saved `rbp`/`rsp` word or another stack address through a TC-derived
/// base (xav-tc-load-taint bit 2): the loaded word is then a frame address of unknown offset.
// local
[[nodiscard]] bool xav_fpm_tc_stack_load_p(XaiFpMap fpm, int64_t base, AlVal disp, int64_t w) {
  return (!((xav_tc_load_taint(xav_fpm_tc_prov(fpm, base), disp, w) & int64_t{2}) == int64_t{0}));
}

/// True when loading `[base+disp .. +w)` may read a TC pointer through a TC-derived base (xav-tc-load-taint bit 1).
// local
[[nodiscard]] bool xav_fpm_tc_ptr_load_p(XaiFpMap fpm, int64_t base, AlVal disp, int64_t w) {
  return (!((xav_tc_load_taint(xav_fpm_tc_prov(fpm, base), disp, w) & int64_t{1}) == int64_t{0}));
}

/// Apply the load taint of `[base+disp .. +w)` (xav-tc-load-taint) to destination `d` of `f0`: a stack address makes it
/// a frame address of unknown offset, a TC pointer a TC pointer of unknown offset.
// local
[[nodiscard]] XaiFpMap xav_fpm_load_dst(XaiFpMap f0, XaiFpMap fpm, int64_t d, int64_t base, AlVal disp, int64_t w) {
  const auto tm = xav_tc_load_taint(xav_fpm_tc_prov(fpm, base), disp, w);
  const auto f1 = al_if(((tm & int64_t{2}) == int64_t{0}), [&]() { return f0; }, [&]() { return al_put(f0, d, al_sym("raw")); });
  if ((tm & int64_t{1}) == int64_t{0}) {
    return f1;
  } else {
    return al_put(f1, al_fx_add(d, int64_t{16}), al_sym("raw"));
  }
}

/// TC provenance of a `gs:[off]` load of `w` bytes: the TC base gs:[0] and the catch chain gs:[208] read exactly, nil for
/// plain data (xav-tc-clean-p), and 'raw for every other read (partial or unaligned reads of gs:[0] / gs:[208] included).
[[nodiscard]] AlVal xav_tc_gs_load_prov(auto off, int64_t w) {
  if (!(al_is_int(off) && (off >= int64_t{-1000000000}) && (off <= int64_t{1000000000}))) {
    return al_sym("raw");
  } else if ((off == int64_t{0}) && (w == int64_t{8})) {
    return al_cons(al_sym("tcb"), int64_t{0});
  } else if ((off == int64_t{208}) && (w == int64_t{8})) {
    return al_cons(al_sym("ctop"), int64_t{0});
  } else if (xav_tc_clean_p(al_narrow<int64_t>(off), w)) {
    return nullptr;
  } else {
    return al_sym("raw");
  }
}

/// True when a `gs:[off]` load of `w` bytes may read a stack address, so its destination becomes a frame address of
/// unknown offset: every read but the exact TC base, the exact catch chain and plain data (xav-tc-clean-p).
[[nodiscard]] bool xav_tc_gs_stack_load_p(auto off, int64_t w) {
  if (!(al_is_int(off) && (off >= int64_t{-1000000000}) && (off <= int64_t{1000000000}))) {
    return true;
  } else if ((w == int64_t{8}) && ((off == int64_t{0}) || (off == int64_t{208}))) {
    return false;
  } else {
    return (!(xav_tc_clean_p(al_narrow<int64_t>(off), w)));
  }
}

/// Add a bounded integer displacement `imm` to a tracked stack-pointer offset `base-ea`, yielding `'raw` on overflow or unknown base.
[[nodiscard]] AlVal xav_fpm_add_off(auto base_ea, auto imm) {
  if (al_is_int(base_ea) &&
    al_is_int(imm) &&
    (base_ea >= int64_t{-1000000000}) &&
    (base_ea <= int64_t{1000000000}) &&
    (imm >= int64_t{-1000000000}) &&
    (imm <= int64_t{1000000000})) {
    return al_fx_add(base_ea, imm);
  } else {
    return al_sym("raw");
  }
}

/// Advance the frame- and TC-provenance map across one non-call instruction, so no arithmetic launders a frame address
/// or a thread-context pointer. Exact transfers: mov copies both provenances, lea and add/sub of an immediate move both
/// offsets (`ctop + 32`, and `tcb + 8704` on a proven-empty chain, become the free 'cslot: xav-tc-canon-fpm), cmov
/// joins, and lea-sib with a tracked base or index is 'raw. gs:[0] / gs:[208] loads start 'tcb / 'ctop, `[ctop+0]` is
/// 'cprev, and a load that may read a stack address or a TC pointer (xav-tc-load-taint, xav-tc-gs-load-prov) gives a
/// 'raw value of that kind; `lock cmpxchg` (74) keeps a tracked `rax` 'raw since a matching memory word leaves `rax`
/// intact. Any other instruction that reads a tracked GPR as data (xor/sub/or/and/adc/sbb on either operand, imul,
/// shifts, partial moves, conversions, ...) makes every GPR it writes 'raw of the same kind. Zeroing idioms define
/// nothing, and neither do general loads whose base is untracked (docs/internals.md, Test-Coverage Gaps).
[[nodiscard]] XaiFpMap xav_step_fpm_core(std::vector<AlVal> ins, int64_t rsp, bool framed, XaiFpMap fpm, int64_t rmask, int64_t wmask) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{9}:
      case int64_t{59}:
      {
        return fpm;
      }
      case int64_t{1}:
      {
        const auto d = xav_i1(ins);
        const auto s = xav_i2(ins);
        if ((d == int64_t{4}) || (d == int64_t{5})) {
          return xav_fpm_del_mask(fpm, wmask);
        } else {
          const auto src = xav_fp_base_ea(s, rsp, framed, fpm);
          const auto tp = xav_fpm_tc_prov(fpm, s);
          const auto f0 = xav_fpm_del_reg(fpm, d);
          const auto f1 = al_if(al_is_null(src), [&]() { return f0; }, [&]() { return al_put(f0, d, src); });
          if (al_is_null(tp)) {
            return f1;
          } else {
            return al_put(f1, al_fx_add(d, int64_t{16}), tp);
          }
        }
      }
      case int64_t{14}:
      {
        const auto d = xav_i1(ins);
        const auto base = xav_i2(ins);
        const auto disp = xav_i3(ins);
        if ((d == int64_t{4}) || (d == int64_t{5})) {
          return xav_fpm_del_mask(fpm, wmask);
        } else {
          const auto be = xav_fp_base_ea(base, rsp, framed, fpm);
          const auto tp = xav_tc_canon_fpm(fpm, xav_tc_prov_add(xav_fpm_tc_prov(fpm, base), disp));
          const auto f0 = xav_fpm_del_reg(fpm, d);
          const auto f1 = al_if(al_is_null(be), [&]() { return f0; }, [&]() { return al_put(f0, d, xav_fpm_add_off(be, disp)); });
          if (al_is_null(tp)) {
            return f1;
          } else {
            return al_put(f1, al_fx_add(d, int64_t{16}), tp);
          }
        }
      }
      case int64_t{11}:
      case int64_t{12}:
      {
        const auto d = xav_i1(ins);
        const auto imm = xav_i2(ins);
        const auto delta = [&]() -> AlVal {
          if (op == int64_t{11}) {
            return imm;
          } else if (al_is_int(imm) && (imm >= int64_t{-1000000000}) && (imm <= int64_t{1000000000})) {
            return al_fx_sub(int64_t{0}, imm);
          } else {
            return al_sym("raw");
          }
        }();
        if ((d == int64_t{4}) || (d == int64_t{5})) {
          return xav_fpm_del_mask(fpm, wmask);
        } else {
          const auto tp = xav_tc_canon_fpm(fpm, xav_tc_prov_add(xav_fpm_tc_prov(fpm, d), delta));
          const auto f0 = xav_fpm_del_reg(fpm, d);
          const auto f1 = al_if(al_has(fpm, d), [&]() { return al_put(f0, d, xav_fpm_add_off(al_get(fpm, d), delta)); }, [&]() { return f0; });
          if (al_is_null(tp)) {
            return f1;
          } else {
            return al_put(f1, al_fx_add(d, int64_t{16}), tp);
          }
        }
      }
      case int64_t{76}:
      {
        const auto d = xav_i2(ins);
        const auto s = xav_i3(ins);
        if ((d == int64_t{4}) || (d == int64_t{5})) {
          return xav_fpm_del_mask(fpm, wmask);
        } else {
          const auto da = al_if(al_has(fpm, d), [&]() { return al_get(fpm, d); }, [&]() { return nullptr; });
          const auto sa = xav_fp_base_ea(s, rsp, framed, fpm);
          const auto tp = xav_tc_join(xav_fpm_tc_prov(fpm, d), xav_fpm_tc_prov(fpm, s));
          const auto f0 = xav_fpm_del_reg(fpm, d);
          const auto f1 = [&]() -> AlVal {
            if (al_is_null(da) && al_is_null(sa)) {
              return f0;
            } else if (al_equal(da, sa)) {
              return al_put(f0, d, da);
            } else {
              return al_put(f0, d, al_sym("raw"));
            }
          }();
          if (al_is_null(tp)) {
            return f1;
          } else {
            return al_put(f1, al_fx_add(d, int64_t{16}), tp);
          }
        }
      }
      case int64_t{148}:
      {
        const auto d = xav_i1(ins);
        if ((d == int64_t{4}) || (d == int64_t{5})) {
          return xav_fpm_del_mask(fpm, wmask);
        } else {
          const auto f0 = xav_fpm_del_reg(fpm, d);
          const auto f1 = [&]() -> AlVal {
            if ((!(al_is_null(xav_fp_base_ea(xav_i2(ins), rsp, framed, fpm)))) ||
              (!(al_is_null(xav_fp_base_ea(xav_i3(ins), rsp, framed, fpm))))) {
              return al_put(f0, d, al_sym("raw"));
            } else {
              return f0;
            }
          }();
          if ((!(al_is_null(xav_fpm_tc_prov(fpm, xav_i2(ins))))) ||
            (!(al_is_null(xav_fpm_tc_prov(fpm, xav_i3(ins)))))) {
            return al_put(f1, al_fx_add(d, int64_t{16}), al_sym("raw"));
          } else {
            return f1;
          }
        }
      }
      case int64_t{70}:
      {
        const auto d = xav_i1(ins);
        const auto off = xav_i2(ins);
        const auto f0 = xav_fpm_del_reg(fpm, xav_i1(ins));
        if ((d == int64_t{4}) || (d == int64_t{5})) {
          return f0;
        } else {
          const auto f1 = al_if(xav_tc_gs_stack_load_p(off, int64_t{8}), [&]() { return al_put(f0, d, al_sym("raw")); }, [&]() { return f0; });
          const auto tp = xav_tc_gs_load_prov(off, int64_t{8});
          if (al_is_null(tp)) {
            return f1;
          } else {
            return al_put(f1, al_fx_add(d, int64_t{16}), tp);
          }
        }
      }
      case int64_t{2}:
      {
        const auto d = xav_i1(ins);
        const auto base = xav_i2(ins);
        const auto disp = xav_i3(ins);
        const auto f0 = xav_fpm_del_reg(fpm, xav_i1(ins));
        if ((d == int64_t{4}) || (d == int64_t{5})) {
          return f0;
        } else if (al_eq(xav_fpm_tc_kind(fpm, base), al_sym("ctop")) && al_equal(disp, int64_t{0})) {
          return al_put(f0, al_fx_add(d, int64_t{16}), al_cons(al_sym("cprev"), int64_t{0}));
        } else {
          return xav_fpm_load_dst(f0, fpm, d, base, disp, int64_t{8});
        }
      }
      case int64_t{38}:
      case int64_t{135}:
      case int64_t{143}:
      case int64_t{245}:
      {
        const auto d = xav_i1(ins);
        const auto w = [&]() -> AlVal {
          const auto xar_case_k_2 = op;
          if (al_is_int(xar_case_k_2)) {
            switch (al_int(xar_case_k_2)) {
              case int64_t{38}:
              {
                return int64_t{1};
              }
              case int64_t{143}:
              case int64_t{245}:
              {
                return int64_t{2};
              }
              default: break;
            }
          }
          return int64_t{4};
        }();
        const auto f0 = xav_fpm_del_reg(fpm, xav_i1(ins));
        if ((d == int64_t{4}) || (d == int64_t{5})) {
          return f0;
        } else {
          return xav_fpm_load_dst(f0, fpm, d, xav_i2(ins), xav_i3(ins), w);
        }
      }
      case int64_t{261}:
      {
        const auto d = xav_i1(ins);
        const auto f0 = xav_fpm_del_reg(fpm, xav_i1(ins));
        if ((d == int64_t{4}) || (d == int64_t{5}) || al_is_null(xav_fpm_tc_prov(fpm, xav_i2(ins)))) {
          return f0;
        } else {
          return al_put(al_put(f0, d, al_sym("raw")), al_fx_add(d, int64_t{16}), al_sym("raw"));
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
        const auto d = xav_i1(ins);
        const auto f0 = xav_fpm_del_reg(fpm, xav_i1(ins));
        if ((d == int64_t{4}) ||
          (d == int64_t{5}) ||
          (al_is_null(xav_fpm_tc_prov(fpm, xav_i2(ins))) &&
            al_is_null(xav_fpm_tc_prov(fpm, xav_i3(ins))))) {
          return f0;
        } else {
          return al_put(al_put(f0, d, al_sym("raw")), al_fx_add(d, int64_t{16}), al_sym("raw"));
        }
      }
      case int64_t{72}:
      case int64_t{73}:
      {
        const auto d = xav_i3(ins);
        const auto f0 = xav_fpm_del_reg(fpm, xav_i3(ins));
        if ((d == int64_t{4}) || (d == int64_t{5})) {
          return f0;
        } else {
          return xav_fpm_load_dst(f0, fpm, d, xav_i1(ins), xav_i2(ins), int64_t{8});
        }
      }
      case int64_t{74}:
      {
        const auto f0 = xav_fpm_del_reg(fpm, int64_t{0});
        const auto tm = xav_tc_load_taint(xav_fpm_tc_prov(fpm, xav_i1(ins)), xav_i2(ins), int64_t{8});
        const auto f1 = al_if((al_has(fpm, int64_t{0}) || (!((tm & int64_t{2}) == int64_t{0}))), [&]() { return al_put(f0, int64_t{0}, al_sym("raw")); }, [&]() { return f0; });
        if (al_has(fpm, int64_t{16}) || (!((tm & int64_t{1}) == int64_t{0}))) {
          return al_put(f1, int64_t{16}, al_sym("raw"));
        } else {
          return f1;
        }
      }
      case int64_t{4}:
      case int64_t{15}:
      case int64_t{16}:
      case int64_t{80}:
      case int64_t{93}:
      {
        return xav_fpm_del_reg(fpm, xav_i1(ins));
      }
      default: break;
    }
  }
  if (wmask == int64_t{0}) {
    return fpm;
  } else {
    const auto zero_p = (((op == int64_t{24}) || (op == int64_t{27}) || (op == int64_t{163})) &&
      al_equal(xav_i1(ins), xav_i2(ins)));
    const auto f0 = al_if(((!al_truthy(zero_p)) && (!((rmask & xav_fp_mask(fpm)) == int64_t{0}))), [&]() { return xav_fpm_taint_mask(fpm, wmask, int64_t{0}); }, [&]() { return xav_fpm_del_mask(fpm, wmask); });
    if ((!al_truthy(zero_p)) && xav_tc_any_p(fpm, rmask, int64_t{0})) {
      return xav_fpm_tc_taint_mask(f0, wmask, int64_t{0});
    } else {
      return f0;
    }
  }
}

/// Advance `fpm` across `ins` (xav-step-fpm-core), first forgetting what the catch chain held (xav-fpm-catch-changed)
/// at an instruction that may change gs:[208]: a call, a syscall or a gs: store overlapping it.
[[nodiscard]] XaiFpMap xav_step_fpm(std::vector<AlVal> ins, int64_t rsp, bool framed, XaiFpMap fpm, int64_t rmask, int64_t wmask) {
  const auto op = al_head(ins);
  return xav_step_fpm_core(
    ins,
    rsp,
    framed,
    [&]() -> AlVal {
      if ((op == int64_t{9}) ||
        (op == int64_t{59}) ||
        (op == int64_t{53}) ||
        (((op == int64_t{71}) || (op == int64_t{150})) &&
          al_truthy([&]() -> AlVal {
            const auto off = al_nth(int64_t{1}, ins);
            return ((!al_is_int(off)) || ((off < int64_t{216}) && (off > int64_t{200})));
          }()))) {
        return xav_fpm_catch_changed(fpm);
      } else {
        return fpm;
      }
    }(),
    rmask,
    wmask
  );
}

/// State `fpm` after gs:[208] may have changed: the proven-empty catch chain marker (key 32) is dropped and a register
/// still holding a pointer relative to the old chain top ('ctop, 'cslot or 'cprev, any offset) becomes a TC pointer of
/// unknown offset, so no stale record pointer proves the chain empty, fills a record or becomes gs:[208] again.
[[nodiscard]] XaiFpMap xav_fpm_catch_changed(XaiFpMap fpm) {
  const auto f0 = al_if(al_has(fpm, int64_t{42}), [&]() { return al_del(fpm, int64_t{42}); }, [&]() { return fpm; });
  if (xav_fpm_bare_p(f0)) {
    return f0;
  } else {
    return xav_fpm_catch_changed_loop(xav_fpm_drop_catch_facts(f0), int64_t{0});
  }
}

/// Turn the catch-record provenance ('ctop, 'cslot, 'cprev) of every register from `r` up to 15 into 'raw.
[[nodiscard]] XaiFpMap xav_fpm_catch_changed_loop(XaiFpMap fpm, int64_t r) {
  if (r >= int64_t{16}) {
    return fpm;
  } else {
    const auto p = al_map_get_or(fpm, al_fx_add(r, int64_t{16}), nullptr);
    return xav_fpm_catch_changed_loop(
      al_if((al_is_pair(p) && (!(al_eq(al_head(p), al_sym("tcb"))))), [&]() { return al_put(fpm, al_fx_add(r, int64_t{16}), al_sym("raw")); }, [&]() { return fpm; }),
      al_fx_add(r, int64_t{1})
    );
  }
}

/// Allocated but unwritten stack bytes of a function (fpm key 40, xav-amir-us-step): an ascending list of disjoint,
/// non-adjacent entry_rsp-relative byte ranges `(lo . hi)`, nil when empty, so equal sets are `equal` lists.
[[nodiscard]] AlVal xav_fpm_us(XaiFpMap fpm) {
  if (al_len(fpm) == int64_t{0}) {
    return nullptr;
  } else {
    return al_map_get_or(fpm, int64_t{40}, nullptr);
  }
}

/// `fpm` with its uninitialized stack byte set (key 40) replaced by `u`; the key is absent when `u` is empty.
[[nodiscard]] XaiFpMap xav_fpm_us_put(XaiFpMap fpm, auto u) {
  if (!al_is_null(u)) {
    return al_put(fpm, int64_t{40}, u);
  } else if (al_has(fpm, int64_t{40})) {
    return al_del(fpm, int64_t{40});
  } else {
    return fpm;
  }
}

/// True when `fpm` holds at most the unwritten stack byte set (key 40), nursery headroom state (key 41), and must-nonzero
/// GPR bitmask (key 42), which no provenance, label, catch or no-heap-regs rule reads, keeping empty-fpm fast paths exact.
[[nodiscard]] bool xav_fpm_bare_p(XaiFpMap fpm) {
  const auto n = al_len(fpm);
  if (n == int64_t{0}) {
    return true;
  } else if (n > int64_t{3}) {
    return false;
  } else {
    return (n == al_fx_add((al_has(fpm, int64_t{40}) ? int64_t{1} : int64_t{0}), al_fx_add((al_has(fpm, int64_t{41}) ? int64_t{1} : int64_t{0}), (al_has(fpm, int64_t{42}) ? int64_t{1} : int64_t{0}))));
  }
}

/// Must-nonzero GPR bitmask (fpm key 42): bit `r` is 1 when GPR `r` is proven nonzero on every path to this point.
[[nodiscard]] int64_t xav_fpm_nz(XaiFpMap fpm) {
  if (al_len(fpm) == int64_t{0}) {
    return int64_t{0};
  } else {
    return al_narrow<int64_t>(al_map_get_or(fpm, int64_t{42}, int64_t{0}));
  }
}

/// `fpm` with its must-nonzero GPR bitmask (key 42) replaced by `nz`; key 42 is omitted when `nz` is 0.
[[nodiscard]] XaiFpMap xav_fpm_nz_put(XaiFpMap fpm, int64_t nz) {
  if (!(nz == int64_t{0})) {
    return al_put(fpm, int64_t{42}, nz);
  } else if (al_has(fpm, int64_t{42})) {
    return al_del(fpm, int64_t{42});
  } else {
    return fpm;
  }
}

/// Nursery headroom state (fpm key 41): `(list hp-rem alloc-grant rdi-k hp-cand hp-pre)` or nil when all empty.
[[nodiscard]] AlVal xav_fpm_hp(XaiFpMap fpm) {
  if (al_len(fpm) == int64_t{0}) {
    return nullptr;
  } else {
    return al_map_get_or(fpm, int64_t{41}, nullptr);
  }
}

/// `fpm` with its nursery headroom state (key 41) replaced by `hp`; key 41 is omitted when empty.
[[nodiscard]] XaiFpMap xav_fpm_hp_put(XaiFpMap fpm, auto hp) {
  if (al_is_null(hp) ||
    ((al_nth(int64_t{0}, hp) == int64_t{0}) &&
      (al_nth(int64_t{1}, hp) == int64_t{0}) &&
      (al_nth(int64_t{2}, hp) == int64_t{0}) &&
      (al_nth(int64_t{3}, hp) == int64_t{0}) &&
      al_is_null(al_nth(int64_t{4}, hp)))) {
    if (al_has(fpm, int64_t{41})) {
      return al_del(fpm, int64_t{41});
    } else {
      return fpm;
    }
  } else {
    return al_put(fpm, int64_t{41}, hp);
  }
}

/// Look up register `r` in ascending `hp-pre` alist `pre`, returning its non-negative byte delta above `r12` or -1.
// local
[[nodiscard]] int64_t xav_hp_pre_get(auto pre, int64_t r) {
  if (al_is_null(pre)) {
    return int64_t{-1};
  } else if (al_head(al_head(pre)) == r) {
    return al_tail(al_head(pre));
  } else if (al_head(al_head(pre)) > r) {
    return int64_t{-1};
  } else {
    return xav_hp_pre_get(al_tail(pre), r);
  }
}

/// Insert or replace `(r . d)` in ascending `hp-pre` alist `pre`.
// local
[[nodiscard]] AlVal xav_hp_pre_put(auto pre, int64_t r, int64_t d, auto acc) {
  if (al_is_null(pre)) {
    return xav_us_revapp(acc, al_list(al_cons(r, d)));
  } else if (al_head(al_head(pre)) == r) {
    return xav_us_revapp(acc, al_cons(al_cons(r, d), al_tail(pre)));
  } else if (al_head(al_head(pre)) > r) {
    return xav_us_revapp(acc, al_cons(al_cons(r, d), pre));
  } else {
    return xav_hp_pre_put(al_tail(pre), r, d, al_cons(al_head(pre), acc));
  }
}

/// Remove every register in `wmask` from ascending `hp-pre` alist `pre`.
// local
[[nodiscard]] AlVal xav_hp_pre_del_mask(auto pre, int64_t wmask, auto acc) {
  if (al_is_null(pre)) {
    return xav_us_revapp(acc, nullptr);
  } else if (!((wmask & xav_bit(al_head(al_head(pre)))) == int64_t{0})) {
    return xav_hp_pre_del_mask(al_tail(pre), wmask, acc);
  } else {
    return xav_hp_pre_del_mask(al_tail(pre), wmask, al_cons(al_head(pre), acc));
  }
}

/// Intersect two ascending `hp-pre` alists keeping only entries with identical `(reg . delta)`.
// local
[[nodiscard]] AlVal xav_hp_pre_inter(auto a, auto b, auto acc) {
  if (al_is_null(a) || al_is_null(b)) {
    return xav_us_revapp(acc, nullptr);
  } else if (al_head(al_head(a)) < al_head(al_head(b))) {
    return xav_hp_pre_inter(al_tail(a), b, acc);
  } else if (al_head(al_head(a)) > al_head(al_head(b))) {
    return xav_hp_pre_inter(a, al_tail(b), acc);
  } else if (al_tail(al_head(a)) == al_tail(al_head(b))) {
    return xav_hp_pre_inter(al_tail(a), al_tail(b), al_cons(al_head(a), acc));
  } else {
    return xav_hp_pre_inter(al_tail(a), al_tail(b), acc);
  }
}

/// Monotone CFG join of two nursery headroom states `(hp-rem alloc-grant rdi-k hp-cand hp-pre)`.
[[nodiscard]] AlVal xav_hp_join(auto a, auto b) {
  if (al_is_null(a) || al_is_null(b)) {
    return nullptr;
  } else if (al_equal(a, b)) {
    return a;
  } else {
    const auto r1 = al_nth(int64_t{0}, a);
    const auto r2 = al_nth(int64_t{0}, b);
    const auto g1 = al_nth(int64_t{1}, a);
    const auto g2 = al_nth(int64_t{1}, b);
    const auto k1 = al_nth(int64_t{2}, a);
    const auto k2 = al_nth(int64_t{2}, b);
    const auto rem = al_if((r1 < r2), [&]() { return r1; }, [&]() { return r2; });
    const auto g = al_if((g1 < g2), [&]() { return g1; }, [&]() { return g2; });
    const auto rk = al_if((k1 == k2), [&]() { return k1; }, [&]() { return int64_t{0}; });
    const auto hc = (al_nth(int64_t{3}, a) & al_nth(int64_t{3}, b));
    const auto pre = xav_hp_pre_inter(al_nth(int64_t{4}, a), al_nth(int64_t{4}, b), nullptr);
    if ((rem == int64_t{0}) &&
      (g == int64_t{0}) &&
      (rk == int64_t{0}) &&
      (hc == int64_t{0}) &&
      al_is_null(pre)) {
      return nullptr;
    } else {
      return al_list(rem, g, rk, hc, pre);
    }
  }
}

/// True when an unsaved write to nursery pointer `r12` is aligned, positive, and backed by proven `r13` headroom
/// (`hp-rem` for `add r12, 8k`, `alloc-grant` for `lea r12, [rax + 8k]` after `rt_alloc`, or `hp-cand` for `mov r12, r`).
[[nodiscard]] bool xav_amir_hp_r12_ok_p(std::vector<AlVal> ins, XaiFpMap fpm, int64_t r12b) {
  const auto op = al_head(ins);
  const auto hp = xav_fpm_hp(fpm);
  const auto rem = al_if(al_is_null(hp), [&]() { return int64_t{0}; }, [&]() { return al_nth(int64_t{0}, hp); });
  const auto grant = al_if(al_is_null(hp), [&]() { return int64_t{0}; }, [&]() { return al_nth(int64_t{1}, hp); });
  const auto hc = al_if(al_is_null(hp), [&]() { return int64_t{0}; }, [&]() { return al_nth(int64_t{3}, hp); });
  if ((op == int64_t{11}) && (xav_i1(ins) == int64_t{12})) {
    const auto step = xav_i2(ins);
    return (al_truthy(fixnump(step)) &&
      (step > int64_t{0}) &&
      ((step & int64_t{7}) == int64_t{0}) &&
      (step <= rem));
  } else if ((op == int64_t{14}) && (xav_i1(ins) == int64_t{12})) {
    const auto base = xav_i2(ins);
    const auto step = xav_i3(ins);
    return (al_truthy(fixnump(step)) &&
      (step > int64_t{0}) &&
      ((step & int64_t{7}) == int64_t{0}) &&
      (((base == int64_t{0}) && (grant > int64_t{0}) && (step <= grant)) ||
        ((base == int64_t{12}) && (step <= rem))));
  } else if ((op == int64_t{1}) && (xav_i1(ins) == int64_t{12})) {
    const auto src = xav_i2(ins);
    return (al_truthy(fixnump(src)) &&
      (src >= int64_t{0}) &&
      (src < int64_t{16}) &&
      (!((r12b & xav_bit(src)) == int64_t{0})) &&
      (!((hc & xav_bit(src)) == int64_t{0})));
  } else {
    return false;
  }
}

/// Step nursery headroom `fpm[41]` across one non-call x86-64 instruction `ins`, reading old state from `fpm` and writing
/// onto `fpm-out` with zero list/map allocations when headroom state is absent or unchanged.
[[nodiscard]] XaiFpMap xav_amir_hp_step(std::vector<AlVal> ins, int64_t op, int64_t wmask, bool r12_borrowed_p, XaiFpMap fpm, XaiFpMap fpm_out) {
  if (r12_borrowed_p) {
    if (al_eq(fpm_out, fpm) && al_is_null(xav_fpm_hp(fpm))) {
      return fpm_out;
    } else {
      return xav_fpm_hp_put(fpm_out, nullptr);
    }
  } else {
    const auto hp = xav_fpm_hp(fpm);
    if (al_is_null(hp) && (!((op == int64_t{4}) || (op == int64_t{14}) || (op == int64_t{1})))) {
      if (al_eq(fpm_out, fpm)) {
        return fpm_out;
      } else {
        return xav_fpm_hp_put(fpm_out, nullptr);
      }
    } else {
      const auto rem = al_if(al_is_null(hp), [&]() { return int64_t{0}; }, [&]() { return al_nth(int64_t{0}, hp); });
      const auto grant = al_if(al_is_null(hp), [&]() { return int64_t{0}; }, [&]() { return al_nth(int64_t{1}, hp); });
      const auto rk = al_if(al_is_null(hp), [&]() { return int64_t{0}; }, [&]() { return al_nth(int64_t{2}, hp); });
      const auto hc = al_if(al_is_null(hp), [&]() { return int64_t{0}; }, [&]() { return al_nth(int64_t{3}, hp); });
      const auto pre = al_if(al_is_null(hp), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{4}, hp); });
      const auto rk1 = [&]() -> AlVal {
        if ((op == int64_t{4}) && (xav_i1(ins) == int64_t{7})) {
          const auto k = xav_i2(ins);
          if (al_truthy(fixnump(k)) && (k > int64_t{0}) && ((k & int64_t{7}) == int64_t{0})) {
            return k;
          } else {
            return int64_t{0};
          }
        } else if (!((wmask & int64_t{128}) == int64_t{0})) {
          return int64_t{0};
        } else {
          return rk;
        }
      }();
      if (!((wmask & int64_t{8192}) == int64_t{0})) {
        if (al_is_null(hp) && (rk1 == int64_t{0}) && al_eq(fpm_out, fpm)) {
          return fpm_out;
        } else {
          return xav_fpm_hp_put(fpm_out, al_list(int64_t{0}, int64_t{0}, rk1, int64_t{0}, nullptr));
        }
      } else if (!((wmask & int64_t{4096}) == int64_t{0})) {
        const auto rem1 = [&]() -> AlVal {
          if ((op == int64_t{11}) &&
            (xav_i1(ins) == int64_t{12}) &&
            al_truthy(fixnump(xav_i2(ins))) &&
            (rem >= xav_i2(ins))) {
            return al_fx_sub(rem, xav_i2(ins));
          } else if ((op == int64_t{14}) &&
            (xav_i1(ins) == int64_t{12}) &&
            (xav_i2(ins) == int64_t{0}) &&
            al_truthy(fixnump(xav_i3(ins))) &&
            (grant >= xav_i3(ins))) {
            return al_fx_sub(grant, xav_i3(ins));
          } else if ((op == int64_t{14}) &&
            (xav_i1(ins) == int64_t{12}) &&
            (xav_i2(ins) == int64_t{12}) &&
            al_truthy(fixnump(xav_i3(ins))) &&
            (rem >= xav_i3(ins))) {
            return al_fx_sub(rem, xav_i3(ins));
          } else {
            return int64_t{0};
          }
        }();
        if (al_is_null(hp) && (rem1 == int64_t{0}) && (rk1 == int64_t{0}) && al_eq(fpm_out, fpm)) {
          return fpm_out;
        } else {
          return xav_fpm_hp_put(fpm_out, al_list(rem1, int64_t{0}, rk1, int64_t{0}, nullptr));
        }
      } else {
        const auto grant1 = al_if(((wmask & int64_t{1}) == int64_t{0}), [&]() { return grant; }, [&]() { return int64_t{0}; });
        const auto hc1 = (hc & ((wmask ^ int64_t{65535}) & int64_t{65535}));
        const auto pre0 = al_if(al_is_null(pre), [&]() { return nullptr; }, [&]() { return xav_hp_pre_del_mask(pre, wmask, nullptr); });
        const auto pre1 = [&]() -> AlVal {
          if ((op == int64_t{14}) &&
            (!(xav_i1(ins) == int64_t{12})) &&
            al_truthy(fixnump(xav_i3(ins))) &&
            (xav_i3(ins) > int64_t{0}) &&
            ((xav_i3(ins) & int64_t{7}) == int64_t{0})) {
            const auto b = xav_i2(ins);
            if (b == int64_t{12}) {
              return xav_hp_pre_put(pre0, xav_i1(ins), xav_i3(ins), nullptr);
            } else if (xav_hp_pre_get(pre, b) >= int64_t{0}) {
              return xav_hp_pre_put(
                pre0,
                xav_i1(ins),
                al_fx_add(xav_hp_pre_get(pre, b), xav_i3(ins)),
                nullptr
              );
            } else {
              return pre0;
            }
          } else if ((op == int64_t{11}) &&
            (!(xav_i1(ins) == int64_t{12})) &&
            al_truthy(fixnump(xav_i2(ins))) &&
            (xav_i2(ins) > int64_t{0}) &&
            ((xav_i2(ins) & int64_t{7}) == int64_t{0}) &&
            (xav_hp_pre_get(pre, xav_i1(ins)) >= int64_t{0})) {
            return xav_hp_pre_put(
              pre0,
              xav_i1(ins),
              al_fx_add(xav_hp_pre_get(pre, xav_i1(ins)), xav_i2(ins)),
              nullptr
            );
          } else if ((op == int64_t{1}) && (!(xav_i1(ins) == int64_t{12}))) {
            const auto s = xav_i2(ins);
            if (s == int64_t{12}) {
              return xav_hp_pre_put(pre0, xav_i1(ins), int64_t{0}, nullptr);
            } else if (xav_hp_pre_get(pre, s) >= int64_t{0}) {
              return xav_hp_pre_put(pre0, xav_i1(ins), xav_hp_pre_get(pre, s), nullptr);
            } else {
              return pre0;
            }
          } else {
            return pre0;
          }
        }();
        if (al_eq(fpm_out, fpm) && (grant1 == grant) && (rk1 == rk) && (hc1 == hc) && al_eq(pre1, pre)) {
          return fpm_out;
        } else if ((rem == int64_t{0}) &&
          (grant1 == int64_t{0}) &&
          (rk1 == int64_t{0}) &&
          (hc1 == int64_t{0}) &&
          al_is_null(pre1)) {
          if (al_is_null(hp) && al_eq(fpm_out, fpm)) {
            return fpm_out;
          } else {
            return xav_fpm_hp_put(fpm_out, nullptr);
          }
        } else {
          return xav_fpm_hp_put(fpm_out, al_list(rem, grant1, rk1, hc1, pre1));
        }
      }
    }
  }
}

/// Step nursery headroom `fpm[41]` across a call to `tgt`: `rt_alloc` grants `alloc-grant = rdi-k` when `0 < rdi-k <= 32768`
/// (requests > 32768 B route to old-gen via `rt_w2s_large_old_p` and leave `r12` unchanged); any other call clears.
[[nodiscard]] XaiFpMap xav_amir_hp_step_call(auto tgt, XaiFpMap fpm_in, XaiFpMap fpm_out) {
  if (al_equal(tgt, "rt_alloc")) {
    const auto hp = xav_fpm_hp(fpm_in);
    const auto rk = al_if(al_is_null(hp), [&]() { return int64_t{0}; }, [&]() { return al_nth(int64_t{2}, hp); });
    return xav_fpm_hp_put(
      fpm_out,
      al_if(((rk > int64_t{0}) && (rk <= int64_t{32768})), [&]() { return al_list(int64_t{0}, rk, int64_t{0}, int64_t{0}, nullptr); }, [&]() { return nullptr; })
    );
  } else {
    return xav_fpm_hp_put(fpm_out, nullptr);
  }
}

/// Target block, checked register, and headroom byte count `(values blk reg delta)` proven `reg <= r13` by a `cmp` + `jcc`
/// ending block `[s, e)` when `hp-pre` maps `reg -> delta > 0`, else `(values -1 -1 0)`.
[[nodiscard]] std::tuple<int64_t, int64_t, int64_t> xav_amir_hp_prove_edge(XaiInstVec imap, int64_t s, int64_t e, XaiStrIntMap l2b, int64_t fall_blk, XaiFpMap fpm) {
  const auto hp = xav_fpm_hp(fpm);
  if (al_is_null(hp) || al_is_null(al_nth(int64_t{4}, hp)) || (al_fx_sub(e, s) < int64_t{2})) {
    return std::make_tuple(int64_t{-1}, int64_t{-1}, int64_t{0});
  } else {
    const auto ins1 = al_at(imap, al_fx_sub(e, int64_t{2}));
    const auto ins0 = al_at(imap, al_fx_sub(e, int64_t{1}));
    const auto op1 = al_head(ins1);
    const auto op0 = al_head(ins0);
    if (!((op1 == int64_t{22}) && ((op0 == int64_t{5}) || (op0 == int64_t{6})))) {
      return std::make_tuple(int64_t{-1}, int64_t{-1}, int64_t{0});
    } else {
      const auto r1 = xav_i1(ins1);
      const auto r2 = xav_i2(ins1);
      const auto cc = xav_i1(ins0);
      const auto tgt = xav_i2(ins0);
      const auto tk = xav_lbl_key(tgt);
      const auto tb = al_if(al_has(l2b, tk), [&]() { return al_get(l2b, tk); }, [&]() { return int64_t{-1}; });
      const auto pre = al_nth(int64_t{4}, hp);
      if (r2 == int64_t{13}) {
        const auto d = xav_hp_pre_get(pre, r1);
        if (d <= int64_t{0}) {
          return std::make_tuple(int64_t{-1}, int64_t{-1}, int64_t{0});
        } else if (al_equal(cc, "a") &&
          (al_truthy(xav_trap_label_p(tgt)) || ((tb >= int64_t{0}) && (!(tb == fall_blk))))) {
          return std::make_tuple(fall_blk, r1, d);
        } else if (al_equal(cc, "be") && (tb >= int64_t{0}) && (!(tb == fall_blk))) {
          return std::make_tuple(tb, r1, d);
        } else {
          return std::make_tuple(int64_t{-1}, int64_t{-1}, int64_t{0});
        }
      } else if (r1 == int64_t{13}) {
        const auto d = xav_hp_pre_get(pre, r2);
        if (d <= int64_t{0}) {
          return std::make_tuple(int64_t{-1}, int64_t{-1}, int64_t{0});
        } else if (al_equal(cc, "b") &&
          (al_truthy(xav_trap_label_p(tgt)) || ((tb >= int64_t{0}) && (!(tb == fall_blk))))) {
          return std::make_tuple(fall_blk, r2, d);
        } else if (al_equal(cc, "ae") && (tb >= int64_t{0}) && (!(tb == fall_blk))) {
          return std::make_tuple(tb, r2, d);
        } else {
          return std::make_tuple(int64_t{-1}, int64_t{-1}, int64_t{0});
        }
      } else {
        return std::make_tuple(int64_t{-1}, int64_t{-1}, int64_t{0});
      }
    }
  }
}

/// Lift `hp-rem` and set `hp-cand` bit for `reg` inside `fpm[41]` on edges entering `hp-blk`.
[[nodiscard]] XaiEdgeList xav_amir_mark_hp_edges(XaiEdgeList edges, int64_t hp_blk, int64_t hp_reg, int64_t hp_d, XaiEdgeList acc) {
  if (al_is_null(edges)) {
    return al_reverse(acc);
  } else {
    const auto ed = al_head(edges);
    const auto st = al_tail(ed);
    if (!(al_head(ed) == hp_blk)) {
      return xav_amir_mark_hp_edges(al_tail(edges), hp_blk, hp_reg, hp_d, al_cons(ed, acc));
    } else {
      const auto fpm = al_at_c<10>(st);
      const auto hp = xav_fpm_hp(fpm);
      const auto rem = al_if(al_is_null(hp), [&]() { return int64_t{0}; }, [&]() { return al_nth(int64_t{0}, hp); });
      const auto grant = al_if(al_is_null(hp), [&]() { return int64_t{0}; }, [&]() { return al_nth(int64_t{1}, hp); });
      const auto rk = al_if(al_is_null(hp), [&]() { return int64_t{0}; }, [&]() { return al_nth(int64_t{2}, hp); });
      const auto hc = al_if(al_is_null(hp), [&]() { return int64_t{0}; }, [&]() { return al_nth(int64_t{3}, hp); });
      const auto pre = al_if(al_is_null(hp), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{4}, hp); });
      const auto rem1 = al_if((hp_d > rem), [&]() { return hp_d; }, [&]() { return rem; });
      const auto hc1 = (hc | xav_bit(hp_reg));
      const auto nfpm = xav_fpm_hp_put(fpm, al_list(rem1, grant, rk, hc1, pre));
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
      return xav_amir_mark_hp_edges(
        al_tail(edges),
        hp_blk,
        hp_reg,
        hp_d,
        al_cons(al_cons(al_head(ed), nst), acc)
      );
    }
  }
}

/// The reversed range list `acc` prepended onto `tail`.
// local
[[nodiscard]] AlVal xav_us_revapp(auto acc, auto tail) {
  if (al_is_null(acc)) {
    return tail;
  } else {
    return xav_us_revapp(al_tail(acc), al_cons(al_head(acc), tail));
  }
}

/// Byte range set `u` with `[a, b)` added, overlapping and adjacent ranges coalesced; `acc` holds the kept ranges
/// below `a`, reversed.
[[nodiscard]] AlVal xav_us_add(auto u, int64_t a, int64_t b, auto acc) {
  if (a >= b) {
    return xav_us_revapp(acc, u);
  } else if (al_is_null(u)) {
    return xav_us_revapp(acc, al_list(al_cons(a, b)));
  } else if (al_tail(al_head(u)) < a) {
    return xav_us_add(al_tail(u), a, b, al_cons(al_head(u), acc));
  } else if (b < al_head(al_head(u))) {
    return xav_us_revapp(acc, al_cons(al_cons(a, b), u));
  } else {
    return xav_us_add(
      al_tail(u),
      al_if((al_head(al_head(u)) < a), [&]() { return al_head(al_head(u)); }, [&]() { return a; }),
      al_if((al_tail(al_head(u)) > b), [&]() { return al_tail(al_head(u)); }, [&]() { return b; }),
      acc
    );
  }
}

/// Byte range set `u` with `[a, b)` removed; `acc` holds the kept ranges below `a`, reversed.
[[nodiscard]] AlVal xav_us_sub(auto u, int64_t a, int64_t b, auto acc) {
  if (al_is_null(u) || (a >= b)) {
    return xav_us_revapp(acc, u);
  } else if (al_tail(al_head(u)) <= a) {
    return xav_us_sub(al_tail(u), a, b, al_cons(al_head(u), acc));
  } else if (b <= al_head(al_head(u))) {
    return xav_us_revapp(acc, u);
  } else {
    const auto lo = al_head(al_head(u));
    const auto hi = al_tail(al_head(u));
    const auto acc1 = al_if((lo < a), [&]() { return al_cons(al_cons(lo, a), acc); }, [&]() { return acc; });
    if (b < hi) {
      return xav_us_revapp(acc1, al_cons(al_cons(b, hi), al_tail(u)));
    } else {
      return xav_us_sub(al_tail(u), a, b, acc1);
    }
  }
}

/// Byte range set `u` without `[a, b)`, `u` itself (no allocation) when the two do not meet.
[[nodiscard]] AlVal xav_us_cut(auto u, int64_t a, int64_t b) {
  if (xav_us_hit_p(u, a, b)) {
    return xav_us_sub(u, a, b, nullptr);
  } else {
    return u;
  }
}

/// True when byte range set `u` meets the non-empty byte range `[a, b)`.
[[nodiscard]] bool xav_us_hit_p(auto u, int64_t a, int64_t b) {
  return (xav_us_first_hit(u, a, b) >= int64_t{0});
}

/// Offset from `a` of the first byte of `[a, b)` in byte range set `u`, or -1 when none is.
[[nodiscard]] int64_t xav_us_first_hit(auto u, int64_t a, int64_t b) {
  if (al_is_null(u) || (a >= b) || (b <= al_head(al_head(u)))) {
    return int64_t{-1};
  } else if (a < al_tail(al_head(u))) {
    if (al_head(al_head(u)) > a) {
      return al_fx_sub(al_head(al_head(u)), a);
    } else {
      return int64_t{0};
    }
  } else {
    return xav_us_first_hit(al_tail(u), a, b);
  }
}

/// Byte range set `u` without its bytes below `r`: the bytes an rsp increase to `r` frees.
[[nodiscard]] AlVal xav_us_drop_below(auto u, int64_t r) {
  if (al_is_null(u)) {
    return nullptr;
  } else if (al_tail(al_head(u)) <= r) {
    return xav_us_drop_below(al_tail(u), r);
  } else if (al_head(al_head(u)) < r) {
    return al_cons(al_cons(r, al_tail(al_head(u))), al_tail(u));
  } else {
    return u;
  }
}

/// Union of byte range sets `u` and `v`, the CFG join of fpm key 40: a byte left unwritten on some path stays so.
[[nodiscard]] AlVal xav_us_union(auto u, auto v) {
  if (al_is_null(v)) {
    return u;
  } else if (al_is_null(u) || al_equal(u, v)) {
    return v;
  } else {
    return xav_us_union_loop(u, v);
  }
}

/// Loop of xav-us-union adding the ranges of `v` one by one.
// local
[[nodiscard]] AlVal xav_us_union_loop(auto u, auto v) {
  if (al_is_null(v)) {
    return u;
  } else {
    return xav_us_union_loop(
      xav_us_add(u, al_head(al_head(v)), al_tail(al_head(v)), nullptr),
      al_tail(v)
    );
  }
}

/// Update left-side keys of `a` against `b` for CFG `fpm` join, returning `a` pointer-identical when unchanged.
// local
[[nodiscard]] XaiFpMap xav_fpm_merge_left(XaiIntList ks, XaiFpMap a, XaiFpMap b) {
  if (al_is_null(ks)) {
    return a;
  } else {
    const auto k = al_head(ks);
    const auto va = al_get(a, k);
    const auto a1 = [&]() -> AlVal {
      if ((k == int64_t{36}) || (k == int64_t{37}) || (k == int64_t{39})) {
        const auto m = (va | al_map_get_or(b, k, int64_t{0}));
        if (m == va) {
          return a;
        } else if (m == int64_t{0}) {
          return al_del(a, k);
        } else {
          return al_put(a, k, m);
        }
      } else if (k == int64_t{40}) {
        const auto m = xav_us_union(va, al_map_get_or(b, k, nullptr));
        if (al_equal(m, va)) {
          return a;
        } else {
          return al_put(a, k, m);
        }
      } else if (k == int64_t{41}) {
        const auto m = xav_hp_join(va, al_map_get_or(b, k, nullptr));
        if (al_is_null(m)) {
          return al_del(a, k);
        } else if (al_equal(m, va)) {
          return a;
        } else {
          return al_put(a, k, m);
        }
      } else if (k == int64_t{42}) {
        const auto m = (va & al_map_get_or(b, int64_t{42}, int64_t{0}));
        if (m == va) {
          return a;
        } else if (m == int64_t{0}) {
          return al_del(a, int64_t{42});
        } else {
          return al_put(a, int64_t{42}, m);
        }
      } else if (al_has(b, k) && al_equal(va, al_get(b, k))) {
        return a;
      } else if (k >= int64_t{32}) {
        return al_del(a, k);
      } else if (al_eq(va, al_sym("raw"))) {
        return a;
      } else {
        return al_put(a, k, al_sym("raw"));
      }
    }();
    return xav_fpm_merge_left(al_tail(ks), a1, b);
  }
}

/// Add right-only keys of `b` (absent from original `orig-a`) into `acc` for CFG `fpm` join.
// local
[[nodiscard]] XaiFpMap xav_fpm_merge_right(XaiIntList ks, XaiFpMap orig_a, XaiFpMap b, XaiFpMap acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    if (al_has(orig_a, k)) {
      return xav_fpm_merge_right(al_tail(ks), orig_a, b, acc);
    } else {
      const auto acc1 = [&]() -> AlVal {
        if ((k == int64_t{36}) || (k == int64_t{37}) || (k == int64_t{39})) {
          const auto vb = al_get(b, k);
          if (vb == int64_t{0}) {
            return acc;
          } else {
            return al_put(acc, k, vb);
          }
        } else if (k == int64_t{40}) {
          return al_put(acc, k, al_get(b, k));
        } else if (k >= int64_t{32}) {
          return acc;
        } else {
          return al_put(acc, k, al_sym("raw"));
        }
      }();
      return xav_fpm_merge_right(al_tail(ks), orig_a, b, acc1);
    }
  }
}

/// Merge two `fp-map` instances monotonically across a CFG join, returning `a` pointer-identical when `a` subsumes `b`.
[[nodiscard]] XaiFpMap xav_fpm_merge(XaiFpMap a, XaiFpMap b) {
  if (al_eq(a, b)) {
    return a;
  } else if ((al_len(a) == int64_t{0}) && (al_len(b) == int64_t{0})) {
    return a;
  } else if (al_len(a) == int64_t{0}) {
    return xav_fpm_merge_right(al_map_keys(b), a, b, a);
  } else if (al_len(b) == int64_t{0}) {
    return xav_fpm_merge_left(al_map_keys(a), a, b);
  } else {
    return xav_fpm_merge_right(al_map_keys(b), a, b, xav_fpm_merge_left(al_map_keys(a), a, b));
  }
}

/// Compare two `fp-map` instances entry-by-entry without generic HAMT NaN scans.
// local
[[nodiscard]] bool xav_fpm_eq_loop(XaiIntList ks, XaiFpMap a, XaiFpMap b) {
  if (al_is_null(ks)) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto k = al_head(ks);
    return al_and(
      al_has(b, k),
      [&]() -> AlVal {
        return [&]() -> AlVal {
          const auto va = al_get(a, k);
          const auto vb = al_get(b, k);
          return (al_eq(va, vb) || al_equal(va, vb));
        }();
      }
    );
  }())) {
    return xav_fpm_eq_loop(al_tail(ks), a, b);
  } else {
    return false;
  }
}

/// Fast pointer-first equality for `fp-map` instances.
[[nodiscard]] bool xav_fpm_eq_p(XaiFpMap a, XaiFpMap b) {
  if (al_eq(a, b)) {
    return true;
  } else if (!(al_len(a) == al_len(b))) {
    return false;
  } else if (al_len(a) == int64_t{0}) {
    return true;
  } else {
    return xav_fpm_eq_loop(al_map_keys(a), a, b);
  }
}

/// Set a bit in the abstract state's frame/provenance flags word.
[[nodiscard]] int64_t xav_flag_set(int64_t flags, int64_t bit) {
  return (flags | bit);
}

/// Clear bit(s) in the frame/provenance flags word (bits 0..12; bits 16.. carry the running-count HI, kept).
[[nodiscard]] int64_t xav_flag_clr(int64_t flags, int64_t bit) {
  return (flags & (bit ^ int64_t{-1}));
}

/// Extract the 2-bit value-kind tag (uninit/tagged/raw/any) for a GPR from the packed 32-bit word.
[[nodiscard]] int64_t xav_vk_get(int64_t vk, int64_t r) {
  return (al_shr(vk, al_shl(r, int64_t{1})) & int64_t{3});
}

/// Update a single GPR's 2-bit value-kind tag inside the packed 32-bit value-kind word.
[[nodiscard]] int64_t xav_vk_set(int64_t vk, int64_t r, int64_t v) {
  const auto sh = al_shl(r, int64_t{1});
  const auto clr = ((al_shl(int64_t{3}, sh) ^ int64_t{4294967295LL}) & int64_t{4294967295LL});
  return ((vk & clr) | al_shl((v & int64_t{3}), sh));
}

/// Lattice total order: tagged(1) < any(3) < uninit(0) < raw(2)
[[nodiscard]] int64_t xav_vk_rank(int64_t v) {
  const auto xar_case_k = v;
  switch (al_int(xar_case_k)) {
    case int64_t{1}:
    {
      return int64_t{0};
    }
    case int64_t{3}:
    {
      return int64_t{1};
    }
    case int64_t{0}:
    {
      return int64_t{2};
    }
    default: {
      return int64_t{3};
    }
  }
}

/// Join two single-register value kinds using the conservative safety lattice (tagged < any < uninit < raw).
[[nodiscard]] int64_t xav_vk_join1(int64_t a, int64_t b) {
  if (a == b) {
    return a;
  } else if (xav_vk_rank(a) >= xav_vk_rank(b)) {
    return a;
  } else {
    return b;
  }
}

/// Pointwise join of 16 two-bit value kinds. The inverted low bit is the high rank bit;
/// the original high bit is the low rank bit. Select the right lane only when its rank is larger.
[[nodiscard]] int64_t xav_vk_join(int64_t v1, int64_t v2) {
  const auto diff = (v1 ^ v2);
  const auto hi_diff = (diff & int64_t{1431655765});
  const auto right_hi_wins = (v1 & hi_diff);
  const auto right_lo_wins = (al_shr(v2, int64_t{1}) & al_shr(diff, int64_t{1}));
  const auto right = (right_hi_wins | (right_lo_wins & (int64_t{1431655765} ^ hi_diff)));
  const auto lanes = (right | al_shl(right, int64_t{1}));
  return (v1 ^ (lanes & diff));
}

/// Return (values gpr-reads gpr-writes xmm-reads xmm-writes) bitmasks for instruction
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xav_inst_rw_masks(auto ins) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{0}:
      case int64_t{5}:
      case int64_t{6}:
      case int64_t{7}:
      case int64_t{8}:
      case int64_t{20}:
      case int64_t{21}:
      case int64_t{46}:
      case int64_t{47}:
      case int64_t{48}:
      case int64_t{49}:
      case int64_t{50}:
      case int64_t{51}:
      case int64_t{191}:
      case int64_t{267}:
      case int64_t{75}:
      case int64_t{105}:
      case int64_t{186}:
      {
        return std::make_tuple(int64_t{0}, int64_t{0}, int64_t{0}, int64_t{0});
      }
      case int64_t{1}:
      {
        return std::make_tuple(xav_bitm(xav_i2(ins)), xav_bitm(xav_i1(ins)), int64_t{0}, int64_t{0});
      }
      case int64_t{2}:
      case int64_t{14}:
      case int64_t{38}:
      case int64_t{135}:
      case int64_t{261}:
      {
        return std::make_tuple(xav_bitm(xav_i2(ins)), xav_bitm(xav_i1(ins)), int64_t{0}, int64_t{0});
      }
      case int64_t{3}:
      case int64_t{39}:
      case int64_t{136}:
      {
        return std::make_tuple((xav_bitm(xav_i1(ins)) | xav_bitm(xav_i3(ins))), int64_t{0}, int64_t{0}, int64_t{0});
      }
      case int64_t{142}:
      {
        return std::make_tuple(xav_bitm(xav_i1(ins)), int64_t{0}, int64_t{0}, int64_t{0});
      }
      case int64_t{4}:
      case int64_t{15}:
      case int64_t{16}:
      case int64_t{70}:
      {
        return std::make_tuple(int64_t{0}, xav_bitm(xav_i1(ins)), int64_t{0}, int64_t{0});
      }
      case int64_t{9}:
      {
        return std::make_tuple(int64_t{0}, int64_t{0}, int64_t{0}, int64_t{0});
      }
      case int64_t{10}:
      case int64_t{13}:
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
      case int64_t{61}:
      case int64_t{62}:
      case int64_t{137}:
      case int64_t{138}:
      case int64_t{207}:
      case int64_t{183}:
      case int64_t{266}:
      {
        const auto b = xav_bitm(xav_i1(ins));
        return std::make_tuple(b, b, int64_t{0}, int64_t{0});
      }
      case int64_t{17}:
      case int64_t{71}:
      {
        return std::make_tuple(xav_bitm(xav_i2(ins)), int64_t{0}, int64_t{0}, int64_t{0});
      }
      case int64_t{18}:
      {
        return std::make_tuple(xav_bitm(xav_i1(ins)), int64_t{0}, int64_t{0}, int64_t{0});
      }
      case int64_t{19}:
      {
        return std::make_tuple(int64_t{0}, xav_bitm(xav_i1(ins)), int64_t{0}, int64_t{0});
      }
      case int64_t{22}:
      case int64_t{28}:
      case int64_t{263}:
      {
        return std::make_tuple((xav_bitm(xav_i1(ins)) | xav_bitm(xav_i2(ins))), int64_t{0}, int64_t{0}, int64_t{0});
      }
      case int64_t{24}:
      case int64_t{27}:
      case int64_t{163}:
      {
        const auto d = xav_i1(ins);
        const auto s = xav_i2(ins);
        if (d == s) {
          return std::make_tuple(int64_t{0}, xav_bitm(d), int64_t{0}, int64_t{0});
        } else {
          return std::make_tuple((xav_bitm(d) | xav_bitm(s)), xav_bitm(d), int64_t{0}, int64_t{0});
        }
      }
      case int64_t{23}:
      case int64_t{25}:
      case int64_t{26}:
      case int64_t{29}:
      case int64_t{30}:
      case int64_t{37}:
      {
        const auto d = xav_i1(ins);
        const auto s = xav_i2(ins);
        return std::make_tuple((xav_bitm(d) | xav_bitm(s)), xav_bitm(d), int64_t{0}, int64_t{0});
      }
      case int64_t{40}:
      case int64_t{42}:
      case int64_t{44}:
      case int64_t{187}:
      case int64_t{120}:
      case int64_t{246}:
      case int64_t{247}:
      {
        return std::make_tuple((xav_bitm(xav_i2(ins)) | xav_bitm(xav_i3(ins))), xav_bitm(xav_i1(ins)), int64_t{0}, int64_t{0});
      }
      case int64_t{41}:
      case int64_t{43}:
      case int64_t{45}:
      case int64_t{188}:
      case int64_t{190}:
      case int64_t{248}:
      {
        return std::make_tuple((xav_bitm(xav_i1(ins)) | (xav_bitm(xav_i2(ins)) | xav_bitm(xav_i3(ins)))), int64_t{0}, int64_t{0}, int64_t{0});
      }
      case int64_t{52}:
      {
        return std::make_tuple(int64_t{1}, int64_t{4}, int64_t{0}, int64_t{0});
      }
      case int64_t{53}:
      {
        return std::make_tuple(int64_t{1}, int64_t{2051}, int64_t{0}, int64_t{0});
      }
      case int64_t{54}:
      case int64_t{55}:
      {
        return std::make_tuple(int64_t{194}, int64_t{194}, int64_t{0}, int64_t{0});
      }
      case int64_t{243}:
      case int64_t{244}:
      {
        return std::make_tuple(int64_t{131}, int64_t{130}, int64_t{0}, int64_t{0});
      }
      case int64_t{56}:
      case int64_t{69}:
      case int64_t{189}:
      {
        return std::make_tuple(xav_bitm(xav_i2(ins)), xav_bitm(xav_i1(ins)), int64_t{0}, int64_t{0});
      }
      case int64_t{78}:
      case int64_t{139}:
      {
        return std::make_tuple((xav_bitm(xav_i1(ins)) | xav_bitm(xav_i2(ins))), xav_bitm(xav_i1(ins)), int64_t{0}, int64_t{0});
      }
      case int64_t{57}:
      case int64_t{58}:
      case int64_t{67}:
      {
        return std::make_tuple((xav_bitm(xav_i1(ins)) | int64_t{2}), xav_bitm(xav_i1(ins)), int64_t{0}, int64_t{0});
      }
      case int64_t{59}:
      case int64_t{60}:
      {
        return std::make_tuple(xav_bitm(xav_i1(ins)), int64_t{0}, int64_t{0}, int64_t{0});
      }
      case int64_t{63}:
      case int64_t{64}:
      {
        return std::make_tuple((int64_t{1} | xav_bitm(xav_i1(ins))), int64_t{5}, int64_t{0}, int64_t{0});
      }
      case int64_t{65}:
      case int64_t{66}:
      case int64_t{238}:
      {
        return std::make_tuple((int64_t{5} | xav_bitm(xav_i1(ins))), int64_t{5}, int64_t{0}, int64_t{0});
      }
      case int64_t{68}:
      {
        return std::make_tuple(int64_t{0}, int64_t{5}, int64_t{0}, int64_t{0});
      }
      case int64_t{72}:
      case int64_t{73}:
      {
        return std::make_tuple((xav_bitm(xav_i1(ins)) | xav_bitm(xav_i3(ins))), xav_bitm(xav_i3(ins)), int64_t{0}, int64_t{0});
      }
      case int64_t{74}:
      {
        return std::make_tuple((int64_t{1} | (xav_bitm(xav_i1(ins)) | xav_bitm(xav_i3(ins)))), int64_t{1}, int64_t{0}, int64_t{0});
      }
      case int64_t{76}:
      {
        const auto d = xav_i2(ins);
        const auto s = xav_i3(ins);
        return std::make_tuple((xav_bitm(d) | xav_bitm(s)), xav_bitm(d), int64_t{0}, int64_t{0});
      }
      case int64_t{77}:
      {
        return std::make_tuple(xav_bitm(xav_i2(ins)), xav_bitm(xav_i1(ins)), int64_t{0}, int64_t{0});
      }
      case int64_t{79}:
      case int64_t{92}:
      case int64_t{259}:
      {
        return std::make_tuple(xav_bitm(xav_i2(ins)), int64_t{0}, int64_t{0}, xav_bitm(xav_i1(ins)));
      }
      case int64_t{80}:
      case int64_t{84}:
      case int64_t{93}:
      case int64_t{132}:
      case int64_t{260}:
      case int64_t{271}:
      case int64_t{272}:
      {
        return std::make_tuple(int64_t{0}, xav_bitm(xav_i1(ins)), xav_bitm(xav_i2(ins)), int64_t{0});
      }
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
      {
        return std::make_tuple(xav_bitm(xav_i2(ins)), int64_t{0}, int64_t{0}, xav_bitm(xav_i1(ins)));
      }
      case int64_t{196}:
      case int64_t{197}:
      case int64_t{210}:
      {
        return std::make_tuple((xav_bitm(xav_i2(ins)) | xav_bitm(xav_i3(ins))), int64_t{0}, int64_t{0}, xav_bitm(xav_i1(ins)));
      }
      case int64_t{211}:
      {
        return std::make_tuple((xav_bitm(xav_i1(ins)) | xav_bitm(xav_i2(ins))), int64_t{0}, xav_bitm(xav_i3(ins)), int64_t{0});
      }
      case int64_t{180}:
      {
        return std::make_tuple(int64_t{0}, int64_t{0}, int64_t{0}, xav_bitm(xav_i1(ins)));
      }
      case int64_t{82}:
      case int64_t{83}:
      case int64_t{85}:
      case int64_t{86}:
      case int64_t{87}:
      case int64_t{88}:
      case int64_t{89}:
      case int64_t{99}:
      case int64_t{100}:
      case int64_t{101}:
      case int64_t{102}:
      case int64_t{118}:
      case int64_t{119}:
      case int64_t{153}:
      case int64_t{154}:
      case int64_t{156}:
      case int64_t{157}:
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
      case int64_t{239}:
      case int64_t{240}:
      case int64_t{241}:
      case int64_t{242}:
      {
        const auto d = xav_i1(ins);
        const auto s = xav_i2(ins);
        return std::make_tuple(int64_t{0}, int64_t{0}, (xav_bitm(d) | xav_bitm(s)), xav_bitm(d));
      }
      case int64_t{90}:
      case int64_t{94}:
      case int64_t{116}:
      case int64_t{117}:
      case int64_t{133}:
      case int64_t{152}:
      case int64_t{155}:
      case int64_t{209}:
      case int64_t{262}:
      {
        return std::make_tuple(int64_t{0}, int64_t{0}, xav_bitm(xav_i2(ins)), xav_bitm(xav_i1(ins)));
      }
      case int64_t{158}:
      {
        const auto d = xav_i1(ins);
        const auto s = xav_i2(ins);
        return std::make_tuple(int64_t{0}, int64_t{0}, (int64_t{1} | (xav_bitm(d) | xav_bitm(s))), xav_bitm(d));
      }
      case int64_t{91}:
      {
        return std::make_tuple(int64_t{0}, int64_t{0}, (xav_bitm(xav_i1(ins)) | xav_bitm(xav_i2(ins))), int64_t{0});
      }
      case int64_t{96}:
      case int64_t{98}:
      case int64_t{107}:
      case int64_t{115}:
      case int64_t{122}:
      case int64_t{128}:
      case int64_t{151}:
      {
        return std::make_tuple(xav_bitm(xav_i1(ins)), int64_t{0}, xav_bitm(xav_i3(ins)), int64_t{0});
      }
      case int64_t{103}:
      {
        return std::make_tuple(int64_t{3}, int64_t{15}, int64_t{0}, int64_t{0});
      }
      case int64_t{104}:
      {
        return std::make_tuple(int64_t{2}, int64_t{5}, int64_t{0}, int64_t{0});
      }
      case int64_t{227}:
      case int64_t{228}:
      case int64_t{229}:
      {
        return std::make_tuple(int64_t{4}, int64_t{1}, int64_t{0}, int64_t{0});
      }
      case int64_t{230}:
      case int64_t{231}:
      case int64_t{232}:
      {
        return std::make_tuple(int64_t{5}, int64_t{0}, int64_t{0}, int64_t{0});
      }
      case int64_t{233}:
      {
        return std::make_tuple(int64_t{2}, int64_t{5}, int64_t{0}, int64_t{0});
      }
      case int64_t{234}:
      {
        return std::make_tuple(int64_t{7}, int64_t{0}, int64_t{0}, int64_t{0});
      }
      case int64_t{235}:
      case int64_t{236}:
      {
        return std::make_tuple(int64_t{0}, xav_bitm(xav_i1(ins)), int64_t{0}, int64_t{0});
      }
      case int64_t{237}:
      {
        return std::make_tuple(int64_t{0}, int64_t{0}, int64_t{0}, int64_t{0});
      }
      case int64_t{108}:
      case int64_t{109}:
      case int64_t{123}:
      case int64_t{124}:
      case int64_t{129}:
      case int64_t{130}:
      case int64_t{131}:
      case int64_t{212}:
      case int64_t{213}:
      {
        return std::make_tuple(int64_t{0}, int64_t{0}, (xav_bitm(xav_i2(ins)) | xav_bitm(xav_i3(ins))), xav_bitm(xav_i1(ins)));
      }
      case int64_t{110}:
      case int64_t{125}:
      case int64_t{161}:
      case int64_t{162}:
      case int64_t{215}:
      case int64_t{216}:
      {
        return std::make_tuple(int64_t{0}, int64_t{0}, (xav_bitm(xav_i1(ins)) | (xav_bitm(xav_i2(ins)) | xav_bitm(xav_i3(ins)))), xav_bitm(xav_i1(ins)));
      }
      case int64_t{112}:
      {
        return std::make_tuple(int64_t{0}, int64_t{0}, xav_bitm(xav_i2(ins)), xav_bitm(xav_i1(ins)));
      }
      case int64_t{113}:
      {
        const auto d = xav_i1(ins);
        const auto s1 = xav_i2(ins);
        const auto s2 = xav_i3(ins);
        if (s1 == s2) {
          return std::make_tuple(int64_t{0}, int64_t{0}, int64_t{0}, xav_bitm(d));
        } else {
          return std::make_tuple(int64_t{0}, int64_t{0}, (xav_bitm(s1) | xav_bitm(s2)), xav_bitm(d));
        }
      }
      case int64_t{164}:
      case int64_t{165}:
      case int64_t{166}:
      case int64_t{167}:
      case int64_t{173}:
      case int64_t{214}:
      case int64_t{225}:
      case int64_t{226}:
      case int64_t{253}:
      case int64_t{254}:
      case int64_t{255}:
      case int64_t{256}:
      case int64_t{258}:
      case int64_t{265}:
      {
        return std::make_tuple(int64_t{0}, int64_t{0}, xav_bitm(xav_i2(ins)), xav_bitm(xav_i1(ins)));
      }
      case int64_t{168}:
      {
        const auto d = xav_i1(ins);
        const auto s = xav_i2(ins);
        if (d == s) {
          return std::make_tuple(int64_t{0}, int64_t{0}, int64_t{0}, xav_bitm(d));
        } else {
          return std::make_tuple(int64_t{0}, int64_t{0}, (xav_bitm(d) | xav_bitm(s)), xav_bitm(d));
        }
      }
      case int64_t{220}:
      {
        return std::make_tuple(int64_t{0}, int64_t{0}, xav_bitm(xav_i1(ins)), xav_bitm(xav_i1(ins)));
      }
      case int64_t{169}:
      case int64_t{170}:
      case int64_t{217}:
      case int64_t{218}:
      case int64_t{219}:
      case int64_t{221}:
      case int64_t{222}:
      case int64_t{223}:
      case int64_t{224}:
      {
        const auto d = xav_i1(ins);
        const auto s = xav_i2(ins);
        return std::make_tuple(int64_t{0}, int64_t{0}, (xav_bitm(d) | xav_bitm(s)), xav_bitm(d));
      }
      case int64_t{171}:
      {
        return std::make_tuple(xav_bitm(xav_i2(ins)), int64_t{0}, int64_t{0}, xav_bitm(xav_i1(ins)));
      }
      case int64_t{172}:
      case int64_t{174}:
      case int64_t{249}:
      case int64_t{250}:
      case int64_t{251}:
      case int64_t{252}:
      case int64_t{257}:
      case int64_t{264}:
      case int64_t{268}:
      case int64_t{269}:
      case int64_t{270}:
      {
        return std::make_tuple(int64_t{0}, int64_t{0}, (xav_bitm(xav_i2(ins)) | xav_bitm(xav_i3(ins))), xav_bitm(xav_i1(ins)));
      }
      case int64_t{175}:
      case int64_t{176}:
      {
        return std::make_tuple(int64_t{0}, int64_t{0}, (xav_bitm(xav_i1(ins)) | (xav_bitm(xav_i2(ins)) | xav_bitm(xav_i3(ins)))), xav_bitm(xav_i1(ins)));
      }
      case int64_t{177}:
      {
        return std::make_tuple(int64_t{0}, xav_bitm(xav_i1(ins)), int64_t{0}, int64_t{0});
      }
      case int64_t{178}:
      {
        return std::make_tuple(xav_bitm(xav_i1(ins)), int64_t{0}, int64_t{0}, int64_t{0});
      }
      default: break;
    }
  }
  return std::make_tuple(int64_t{0}, int64_t{0}, int64_t{0}, int64_t{0});
}

/// Find first set bit index in 16-bit mask (for diagnostic reporting)
[[nodiscard]] int64_t xav_first_bit_loop(int64_t mask, int64_t i) {
  if (i >= int64_t{16}) {
    return int64_t{-1};
  } else if (!((mask & al_shl(int64_t{1}, i)) == int64_t{0})) {
    return i;
  } else {
    return xav_first_bit_loop(mask, al_fx_add(i, int64_t{1}));
  }
}

/// Return the lowest set bit index in `[i, 32)` of 32-bit mask `mask`, or `-1` (for AArch64 32-register/32-slot masks).
[[nodiscard]] int64_t xav_a64_first_bit(int64_t mask, int64_t i) {
  if (i >= int64_t{32}) {
    return int64_t{-1};
  } else if (!((mask & al_shl(int64_t{1}, i)) == int64_t{0})) {
    return i;
  } else {
    return xav_a64_first_bit(mask, al_fx_add(i, int64_t{1}));
  }
}

/// Check whether [rbp + off] is inside the GC-scanned local slot window [-8*(nslots+1), -40]
[[nodiscard]] bool xav_is_gc_slot_p(bool framed, int64_t nslots, int64_t off) {
  return (framed &&
    (nslots > int64_t{3}) &&
    (off <= int64_t{-40}) &&
    (off >= al_fx_mul(int64_t{-8}, al_fx_add(nslots, int64_t{1}))));
}

/// Floor-align signed byte offset to 8-byte slot boundary via two's-complement bitmask
[[nodiscard]] int64_t xav_align_down_8(int64_t x) {
  return (x & int64_t{-8});
}

/// Taint every 8-byte GC slot in [gc-lo, -40] overlapping half-open byte range [lo, hi), keeping `'clob` and `'adr`.
[[nodiscard]] XaiRslotsMap xav_taint_gc_loop(int64_t slot, int64_t end_slot, XaiRslotsMap rslots) {
  if (slot > end_slot) {
    return rslots;
  } else {
    return xav_taint_gc_loop(
      al_fx_add(slot, int64_t{8}),
      end_slot,
      [&]() -> AlVal {
        const auto tg = xav_rs_get(rslots, slot);
        if (al_eq(tg, al_sym("clob")) || al_eq(tg, al_sym("adr"))) {
          return rslots;
        } else {
          return xav_rs_put(rslots, slot, true);
        }
      }()
    );
  }
}

/// Taint 8-byte stack slots overlapped by a raw/partial/unaligned store over [lo, hi): fully covered slots become raw (t),
/// while a partially covered 'uninit or 'adr slot keeps its tag so unwritten bytes stay unreadable and address bytes keep
/// provenance, and a call-clobbered dead spill ('clob) always stays 'clob.
[[nodiscard]] XaiRslotsMap xav_taint_store_loop(int64_t slot, int64_t end_slot, int64_t lo, int64_t hi, XaiRslotsMap rslots) {
  if (slot > end_slot) {
    return rslots;
  } else {
    return xav_taint_store_loop(
      al_fx_add(slot, int64_t{8}),
      end_slot,
      lo,
      hi,
      [&]() -> AlVal {
        const auto tag = xav_rs_get(rslots, slot);
        if (al_eq(tag, al_sym("clob")) ||
          (((slot < lo) || (al_fx_add(slot, int64_t{8}) > hi)) &&
            (al_eq(tag, al_sym("uninit")) || al_eq(tag, al_sym("adr"))))) {
          return rslots;
        } else {
          return xav_rs_put(rslots, slot, true);
        }
      }()
    );
  }
}

/// Clip a stack store span [lo, hi) below the frame header (-32) and apply coverage-aware raw tainting at any depth: a
/// raw store far below the GC window still taints its slot, so a later 8-byte reload of it is raw, never "any".
[[nodiscard]] XaiRslotsMap xav_taint_store_range(int64_t lo, int64_t hi, XaiRslotsMap rslots) {
  const auto ahi = ((hi < int64_t{-32}) ? hi : int64_t{-32});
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

/// Mark the 8-byte stack slots at rbp offsets from OFF down to END (step 8) 'uninit (unknown contents); `'clob` dead
/// spills and `'adr` address spills always keep their tag across slot reuse, and with KEEP-RAW plain raw slots stay raw.
[[nodiscard]] AlVal xav_uninit_range_loop(auto off, auto end, auto rslots, auto keep_raw) {
  if (off < end) {
    return rslots;
  } else {
    return xav_uninit_range_loop(
      al_fx_sub(off, int64_t{8}),
      end,
      [&]() -> AlVal {
        const auto tag = xav_rs_get(rslots, off);
        if (al_eq(tag, al_sym("clob")) ||
          al_eq(tag, al_sym("adr")) ||
          (al_truthy(keep_raw) && al_eq(tag, true))) {
          return rslots;
        } else {
          return xav_rs_put(rslots, off, al_sym("uninit"));
        }
      }(),
      keep_raw
    );
  }
}

/// Value kind of an 8-byte load from the frame slot at rbp offset ROFF (tracked when 8-aligned and <= TOP): 'nfx is a
/// tagged pointer (1) and a raw tag is raw (2). An 'uninit GC slot of the counted window (GC-P: never written, or not
/// scanned by the last GC) holds garbage, never a root, so it is raw (2); an 'uninit spill slot outside the window keeps
/// "any" (3), as the allocator spills only non-pointer values there (a fixnum may live across a GC call unscanned).
/// Other tracked slots are "any" (3) unless GC-P marks a scanned root (1). Above TOP, the frame header words (GC count
/// word [rbp-8], saved rbp [rbp+0], return address [rbp+8]) are raw machine words (2) and only the caller's stack
/// arguments ([rbp+16] and up) are "any" (3). A misaligned load splices the bytes of two slots: raw (2).
[[nodiscard]] int64_t xav_frame_load_kind(int64_t roff, int64_t top, XaiRslotsMap rslots, bool gc_p) {
  if (!((roff & int64_t{7}) == int64_t{0})) {
    return int64_t{2};
  } else if (roff > top) {
    if ((roff >= int64_t{-8}) && (roff < int64_t{16})) {
      return int64_t{2};
    } else {
      return int64_t{3};
    }
  } else {
    const auto rtag = xav_rs_get(rslots, roff);
    if (al_eq(rtag, al_sym("nfx")) || al_eq(rtag, al_sym("nfx-nil")) || al_eq(rtag, al_sym("fx"))) {
      return int64_t{1};
    } else if (al_eq(rtag, al_sym("uninit"))) {
      if (gc_p) {
        return int64_t{2};
      } else {
        return int64_t{3};
      }
    } else if (!al_is_null(rtag)) {
      return int64_t{2};
    } else if (gc_p) {
      return int64_t{1};
    } else {
      return int64_t{3};
    }
  }
}

/// Running GC slot counts: bits 16.. of the frame flags word hold HI, the largest count any path into this point may
/// have in [rbp-8], while nslots holds the smallest (xav-state-merge keeps both).
[[nodiscard]] AlVal xav_hi(auto flags) {
  return al_shr(flags, int64_t{16});
}

/// Replace HI in a frame flags word.
[[nodiscard]] AlVal xav_hi_set(auto flags, auto h) {
  return ((flags & int64_t{65535}) | al_shl(h, int64_t{16}));
}

/// Access width of a SIB vector move (210 / 211): 32 bytes for the ymm kinds 2 / 3, else 16.
[[nodiscard]] int64_t xav_vsib_width(std::vector<AlVal> ins) {
  const auto k = al_nth(int64_t{6}, ins);
  if (al_truthy(fixnump(k)) && (k >= int64_t{2})) {
    return int64_t{32};
  } else {
    return int64_t{16};
  }
}

/// Classify memory access via [base+disp] or SIB, returning (values mkind base disp width):
///   mkind: 0=none, 1=int-load, 2=flt-load, 3=int-store8 (mov-mr), 4=partial/atomic-store,
///          5=flt/simd-store, 6=sib-load, 7=sib-store
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xav_mem_access_info(auto ins) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{2}:
      {
        return std::make_tuple(int64_t{1}, xav_i2(ins), xav_i3(ins), int64_t{8});
      }
      case int64_t{135}:
      case int64_t{261}:
      {
        return std::make_tuple(int64_t{1}, xav_i2(ins), xav_i3(ins), int64_t{4});
      }
      case int64_t{136}:
      {
        return std::make_tuple(int64_t{4}, xav_i1(ins), xav_i2(ins), int64_t{4});
      }
      case int64_t{38}:
      {
        return std::make_tuple(int64_t{1}, xav_i2(ins), xav_i3(ins), int64_t{1});
      }
      case int64_t{81}:
      {
        return std::make_tuple(int64_t{2}, xav_i2(ins), xav_i3(ins), int64_t{16});
      }
      case int64_t{95}:
      {
        return std::make_tuple(int64_t{2}, xav_i2(ins), xav_i3(ins), int64_t{8});
      }
      case int64_t{97}:
      {
        return std::make_tuple(int64_t{2}, xav_i2(ins), xav_i3(ins), int64_t{16});
      }
      case int64_t{106}:
      {
        return std::make_tuple(int64_t{2}, xav_i2(ins), xav_i3(ins), int64_t{32});
      }
      case int64_t{111}:
      {
        return std::make_tuple(int64_t{2}, xav_i2(ins), xav_i3(ins), int64_t{8});
      }
      case int64_t{114}:
      {
        return std::make_tuple(int64_t{2}, xav_i2(ins), xav_i3(ins), int64_t{4});
      }
      case int64_t{121}:
      {
        return std::make_tuple(int64_t{2}, xav_i2(ins), xav_i3(ins), int64_t{32});
      }
      case int64_t{134}:
      {
        return std::make_tuple(int64_t{2}, xav_i2(ins), xav_i3(ins), int64_t{16});
      }
      case int64_t{171}:
      {
        return std::make_tuple(int64_t{2}, xav_i2(ins), xav_i3(ins), int64_t{16});
      }
      case int64_t{126}:
      {
        return std::make_tuple(int64_t{2}, xav_i2(ins), xav_i3(ins), int64_t{4});
      }
      case int64_t{127}:
      {
        return std::make_tuple(int64_t{2}, xav_i2(ins), xav_i3(ins), int64_t{32});
      }
      case int64_t{3}:
      {
        return std::make_tuple(int64_t{3}, xav_i1(ins), xav_i2(ins), int64_t{8});
      }
      case int64_t{142}:
      {
        return std::make_tuple(int64_t{3}, xav_i1(ins), xav_i2(ins), int64_t{8});
      }
      case int64_t{39}:
      {
        return std::make_tuple(int64_t{4}, xav_i1(ins), xav_i2(ins), int64_t{1});
      }
      case int64_t{72}:
      case int64_t{73}:
      case int64_t{74}:
      {
        return std::make_tuple(int64_t{4}, xav_i1(ins), xav_i2(ins), int64_t{8});
      }
      case int64_t{96}:
      {
        return std::make_tuple(int64_t{5}, xav_i1(ins), xav_i2(ins), int64_t{8});
      }
      case int64_t{98}:
      {
        return std::make_tuple(int64_t{5}, xav_i1(ins), xav_i2(ins), int64_t{16});
      }
      case int64_t{151}:
      {
        return std::make_tuple(int64_t{5}, xav_i1(ins), xav_i2(ins), int64_t{16});
      }
      case int64_t{107}:
      {
        return std::make_tuple(int64_t{5}, xav_i1(ins), xav_i2(ins), int64_t{32});
      }
      case int64_t{115}:
      {
        return std::make_tuple(int64_t{5}, xav_i1(ins), xav_i2(ins), int64_t{4});
      }
      case int64_t{122}:
      {
        return std::make_tuple(int64_t{5}, xav_i1(ins), xav_i2(ins), int64_t{32});
      }
      case int64_t{128}:
      {
        return std::make_tuple(int64_t{5}, xav_i1(ins), xav_i2(ins), int64_t{32});
      }
      case int64_t{40}:
      {
        return std::make_tuple(int64_t{6}, xav_i2(ins), int64_t{0}, int64_t{1});
      }
      case int64_t{246}:
      {
        return std::make_tuple(int64_t{6}, xav_i2(ins), int64_t{0}, int64_t{2});
      }
      case int64_t{42}:
      case int64_t{247}:
      {
        return std::make_tuple(int64_t{6}, xav_i2(ins), int64_t{0}, int64_t{4});
      }
      case int64_t{44}:
      {
        return std::make_tuple(int64_t{6}, xav_i2(ins), int64_t{0}, int64_t{8});
      }
      case int64_t{187}:
      {
        return std::make_tuple(int64_t{6}, xav_i2(ins), int64_t{0}, int64_t{8});
      }
      case int64_t{196}:
      {
        return std::make_tuple(int64_t{6}, xav_i2(ins), int64_t{0}, int64_t{8});
      }
      case int64_t{197}:
      {
        return std::make_tuple(int64_t{6}, xav_i2(ins), int64_t{0}, int64_t{4});
      }
      case int64_t{210}:
      {
        return std::make_tuple(int64_t{6}, xav_i2(ins), int64_t{0}, xav_vsib_width(al_narrow<std::vector<AlVal>>(ins)));
      }
      case int64_t{120}:
      {
        return std::make_tuple(int64_t{6}, xav_i2(ins), int64_t{0}, int64_t{4});
      }
      case int64_t{41}:
      {
        return std::make_tuple(int64_t{7}, xav_i1(ins), int64_t{0}, int64_t{1});
      }
      case int64_t{43}:
      case int64_t{248}:
      {
        return std::make_tuple(int64_t{7}, xav_i1(ins), int64_t{0}, int64_t{4});
      }
      case int64_t{45}:
      {
        return std::make_tuple(int64_t{7}, xav_i1(ins), int64_t{0}, int64_t{8});
      }
      case int64_t{188}:
      {
        return std::make_tuple(int64_t{7}, xav_i1(ins), int64_t{0}, int64_t{8});
      }
      case int64_t{190}:
      {
        return std::make_tuple(int64_t{7}, xav_i1(ins), int64_t{0}, int64_t{8});
      }
      case int64_t{211}:
      {
        return std::make_tuple(int64_t{7}, xav_i1(ins), int64_t{0}, xav_vsib_width(al_narrow<std::vector<AlVal>>(ins)));
      }
      default: break;
    }
  }
  return std::make_tuple(int64_t{0}, int64_t{0}, int64_t{0}, int64_t{0});
}

/// Static .rodata object labels that may be tagged immediately after (15 dst lbl) via (11 dst tag), each only by its
/// own tag and classified by its exact namespace (xav-amir-user-ns-p, never a namespace spelled inside a user function
/// name such as `xclo:foo_xstr_1`). Excludes all defined .text code labels (code-lbls), function entries and the
/// runtime code routines named like static closures (rt_clo_name, rt_clo_name_in_table) so raw code pointers cannot be
/// laundered!
[[nodiscard]] bool xav_static_data_tag_p(auto lbl, int64_t tag, XaiStrSet code_lbls) {
  if ((!al_is_str(lbl)) ||
    ((!al_is_null(code_lbls)) && al_has(code_lbls, xav_lbl_key(lbl))) ||
    al_truthy(xav_amir_user_ns_p(lbl, "xfn_")) ||
    al_truthy(xav_amir_user_ns_p(lbl, "xfn:")) ||
    al_equal(lbl, "rt_clo_name") ||
    al_equal(lbl, "rt_clo_name_in_table")) {
    return false;
  } else {
    const auto xar_case_k = tag;
    switch (al_int(xar_case_k)) {
      case int64_t{2}:
      {
        return (al_truthy(xav_amir_user_ns_p(lbl, "xstr_")) ||
          al_truthy(xav_amir_user_ns_p(lbl, "xbx_db_")));
      }
      case int64_t{4}:
      {
        return (al_truthy(xav_amir_user_ns_p(lbl, "xclo_")) ||
          al_truthy(xav_amir_user_ns_p(lbl, "xclo:")) ||
          al_truthy(xav_str_starts_with_p(lbl, "rt_clo_")));
      }
      case int64_t{5}:
      {
        return (al_truthy(xav_amir_user_ns_p(lbl, "xbx_df64_")) ||
          al_truthy(xav_amir_user_ns_p(lbl, "xbx_dtv_")));
      }
      default: {
        return false;
      }
    }
  }
}

/// Known non-fixnum mov-rrip data labels (symbols, empty string, bigints, quoted constants; not xg_* globals), by exact
/// namespace (xav-amir-user-ns-p), so neither `xfn:foo_xsym_1` nor `alien_foo_xq_1` (code) counts as a value slot.
[[nodiscard]] AlVal xav_rrip_nonfx_lbl_p(auto lbl) {
  return al_and(
    al_is_str(lbl),
    [&]() -> AlVal {
      return al_or(
        al_equal(lbl, "rt_val_t"),
        [&]() -> AlVal {
          return al_or(
            al_equal(lbl, "rt_val_empty_str"),
            [&]() -> AlVal {
              return al_or(
                xav_amir_user_ns_p(lbl, "xsym_"),
                [&]() -> AlVal {
                  return al_or(
                    xav_amir_user_ns_p(lbl, "xbig_"),
                    [&]() -> AlVal {
                      return xav_amir_user_ns_p(lbl, "xq_");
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

/// Runtime helpers known to return non-fixnum tagged pointers (never fixnums)
[[nodiscard]] AlVal xav_rt_nonfx_ret_p(auto tgt) {
  return (al_is_str(tgt) &&
    (al_equal(tgt, "rt_b_cons") ||
      al_equal(tgt, "rt_alloc_clo") ||
      al_equal(tgt, "rt_make_clo") ||
      al_equal(tgt, "rt_b_vec") ||
      al_equal(tgt, "rt_b_cat") ||
      al_equal(tgt, "rt_b_str") ||
      al_equal(tgt, "rt_b_list") ||
      al_equal(tgt, "rt_b_map") ||
      al_equal(tgt, "rt_b_f64_box")));
}

/// Update reg-vkind, raw-slots, and non-fixnum mask (nfx) for a non-call instruction.
/// raw (2) is STICKY through arithmetic/bitwise/shift/lea/mul ops so raw cannot be laundered to any (3)!
/// Non-fixnum tagged values (nil=7, heap/static pointers) are tracked in nfx so tag-forging ALU ops yield raw (2)!
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_update_vkind(std::vector<AlVal> ins, auto prev_ins, int64_t prev_vk, int64_t prev_nfx, int64_t rsp, bool framed, int64_t nslots, int64_t vk, XaiRslotsMap rslots, bool r10_alloc, int64_t nfx, XaiStrSet code_lbls, XaiFpMap fpm) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{38}:
      case int64_t{40}:
      case int64_t{42}:
      case int64_t{56}:
      case int64_t{69}:
      case int64_t{78}:
      case int64_t{189}:
      case int64_t{80}:
      case int64_t{84}:
      case int64_t{93}:
      case int64_t{120}:
      case int64_t{132}:
      case int64_t{135}:
      case int64_t{137}:
      case int64_t{138}:
      case int64_t{207}:
      case int64_t{139}:
      case int64_t{177}:
      case int64_t{183}:
      case int64_t{235}:
      case int64_t{236}:
      case int64_t{245}:
      case int64_t{246}:
      case int64_t{247}:
      case int64_t{260}:
      case int64_t{261}:
      case int64_t{266}:
      case int64_t{271}:
      case int64_t{272}:
      {
        const auto d = xav_i1(ins);
        return std::make_tuple(xav_vk_set(vk, d, int64_t{2}), rslots, xav_nfx_clr(nfx, d));
      }
      case int64_t{53}:
      {
        return std::make_tuple(xav_vk_set(
          xav_vk_set(xav_vk_set(vk, int64_t{0}, int64_t{2}), int64_t{1}, int64_t{2}),
          int64_t{11},
          int64_t{2}
        ), rslots, xav_nfx_clr(xav_nfx_clr(xav_nfx_clr(nfx, int64_t{0}), int64_t{1}), int64_t{11}));
      }
      case int64_t{227}:
      case int64_t{228}:
      case int64_t{229}:
      {
        return std::make_tuple(xav_vk_set(vk, int64_t{0}, int64_t{2}), rslots, xav_nfx_clr(nfx, int64_t{0}));
      }
      case int64_t{35}:
      case int64_t{36}:
      {
        const auto dst = xav_i1(ins);
        const auto cnt = xav_i2(ins);
        const auto is_pow2_mod = ((op == int64_t{35}) &&
          (!al_is_null(prev_ins)) &&
          (al_head(prev_ins) == int64_t{34}) &&
          (xav_i1(prev_ins) == dst) &&
          (xav_i2(prev_ins) == cnt) &&
          (xav_vk_get(prev_vk, dst) == int64_t{1}) &&
          (!(al_truthy(xav_nfx_p(prev_nfx, dst)))));
        if (cnt == int64_t{0}) {
          return std::make_tuple(vk, rslots, nfx);
        } else if (al_truthy(is_pow2_mod)) {
          return std::make_tuple(xav_vk_set(vk, dst, int64_t{1}), rslots, xav_nfx_clr(nfx, dst));
        } else {
          return std::make_tuple(xav_vk_set(vk, dst, int64_t{2}), rslots, xav_nfx_clr(nfx, dst));
        }
      }
      case int64_t{58}:
      case int64_t{67}:
      {
        const auto d = xav_i1(ins);
        return std::make_tuple(xav_vk_set(vk, d, int64_t{2}), rslots, xav_nfx_clr(nfx, d));
      }
      case int64_t{34}:
      {
        const auto dst = xav_i1(ins);
        const auto cnt = (xav_i2(ins) & int64_t{63});
        const auto cur = xav_vk_get(vk, dst);
        const auto k = [&]() -> AlVal {
          if (cnt == int64_t{0}) {
            return cur;
          } else if (cnt >= int64_t{3}) {
            return int64_t{1};
          } else if ((cur == int64_t{2}) || al_truthy(xav_nfx_p(nfx, dst))) {
            return int64_t{2};
          } else if (cur == int64_t{1}) {
            return int64_t{1};
          } else {
            return int64_t{3};
          }
        }();
        const auto nnfx = al_if((cnt == int64_t{0}), [&]() { return nfx; }, [&]() { return xav_nfx_clr(nfx, dst); });
        return std::make_tuple(xav_vk_set(vk, dst, k), rslots, nnfx);
      }
      case int64_t{52}:
      {
        return std::make_tuple(xav_vk_set(vk, int64_t{2}, int64_t{2}), rslots, xav_nfx_clr(nfx, int64_t{2}));
      }
      case int64_t{65}:
      case int64_t{66}:
      case int64_t{68}:
      case int64_t{233}:
      case int64_t{238}:
      {
        return std::make_tuple(xav_vk_set(xav_vk_set(vk, int64_t{0}, int64_t{2}), int64_t{2}, int64_t{2}), rslots, xav_nfx_clr(xav_nfx_clr(nfx, int64_t{0}), int64_t{2}));
      }
      case int64_t{77}:
      {
        const auto dst = xav_i1(ins);
        const auto src = xav_i2(ins);
        const auto imm = xav_i3(ins);
        const auto sk = xav_vk_get(vk, src);
        const auto k = [&]() -> AlVal {
          if ((imm & int64_t{7}) == int64_t{0}) {
            return int64_t{1};
          } else if ((sk == int64_t{2}) || al_truthy(xav_nfx_p(nfx, src))) {
            return int64_t{2};
          } else if (sk == int64_t{1}) {
            return int64_t{1};
          } else {
            return int64_t{3};
          }
        }();
        return std::make_tuple(xav_vk_set(vk, dst, k), rslots, xav_nfx_clr(nfx, dst));
      }
      case int64_t{4}:
      {
        const auto dst = xav_i1(ins);
        const auto imm = xav_i2(ins);
        const auto is_nil = al_equal(imm, int64_t{7});
        const auto k = ((al_truthy(is_nil) || al_equal(al_mod(imm, int64_t{8}), int64_t{0})) ? int64_t{1} : int64_t{2});
        return std::make_tuple(xav_vk_set(vk, dst, k), rslots, xav_nfx_put(nfx, dst, is_nil));
      }
      case int64_t{16}:
      {
        const auto dst = xav_i1(ins);
        const auto lbl = xav_i2(ins);
        return std::make_tuple(xav_vk_set(vk, dst, int64_t{1}), rslots, xav_nfx_put(nfx, dst, xav_rrip_nonfx_lbl_p(lbl)));
      }
      case int64_t{15}:
      {
        const auto dst = xav_i1(ins);
        return std::make_tuple(xav_vk_set(vk, dst, int64_t{2}), rslots, xav_nfx_clr(nfx, dst));
      }
      case int64_t{14}:
      {
        const auto dst = xav_i1(ins);
        const auto base = xav_i2(ins);
        const auto disp = xav_i3(ins);
        const auto lo = (disp & int64_t{7});
        const auto bk = xav_vk_get(vk, base);
        const auto bnfx = xav_nfx_p(nfx, base);
        const auto is_static_tag = ((!al_is_null(prev_ins)) &&
          (al_head(prev_ins) == int64_t{15}) &&
          (xav_i1(prev_ins) == base) &&
          xav_static_data_tag_p(xav_i2(prev_ins), disp, code_lbls));
        const auto is_ptr_tag = al_or(
          is_static_tag,
          [&]() -> AlVal {
            return al_or(
              ((base == int64_t{12}) && al_is_int(disp) && (disp >= int64_t{1}) && (disp <= int64_t{6})),
              [&]() -> AlVal {
                return al_and(
                  (base == int64_t{10}),
                  [&]() -> AlVal {
                    return al_and(
                      al_is_int(disp),
                      [&]() -> AlVal {
                        return al_and(
                          (disp >= int64_t{1}),
                          [&]() -> AlVal {
                            return al_and((disp <= int64_t{6}), [&]() -> AlVal { return r10_alloc; });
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
        const auto k = [&]() -> AlVal {
          if (al_truthy(is_ptr_tag)) {
            return int64_t{1};
          } else if ((base == int64_t{12}) && (lo == int64_t{0})) {
            return int64_t{2};
          } else if (bk == int64_t{2}) {
            return int64_t{2};
          } else if (!(lo == int64_t{0})) {
            return int64_t{2};
          } else if (al_truthy(bnfx) && (!(disp == int64_t{0}))) {
            return int64_t{2};
          } else if (bk == int64_t{1}) {
            return int64_t{1};
          } else {
            return int64_t{3};
          }
        }();
        const auto dnfx = al_or(
          is_ptr_tag,
          [&]() -> AlVal {
            return al_and(bnfx, [&]() -> AlVal { return ((disp == int64_t{0}) && (!(k == int64_t{2}))); });
          }
        );
        return std::make_tuple(xav_vk_set(vk, dst, k), rslots, xav_nfx_put(nfx, dst, dnfx));
      }
      case int64_t{1}:
      {
        const auto d = xav_i1(ins);
        const auto s = xav_i2(ins);
        return std::make_tuple(xav_vk_set(vk, d, xav_vk_get(vk, s)), rslots, xav_nfx_put(nfx, d, xav_nfx_p(nfx, s)));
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
            xav_frame_load_kind(roff, int64_t{-40}, rslots, xav_is_gc_slot_p(framed, nslots, roff))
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
      default: break;
    }
  }
  return xav_update_vkind_mem(
    ins,
    prev_ins,
    prev_vk,
    prev_nfx,
    rsp,
    framed,
    nslots,
    vk,
    rslots,
    r10_alloc,
    nfx,
    code_lbls,
    fpm
  );
}

/// Continues xav-update-vkind for stores (mov-mr, mov-mi64, partial, lock RMW, float/SIMD) and immediate/register ALU ops.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_update_vkind_mem(std::vector<AlVal> ins, auto prev_ins, int64_t prev_vk, int64_t prev_nfx, int64_t rsp, bool framed, int64_t nslots, int64_t vk, XaiRslotsMap rslots, bool r10_alloc, int64_t nfx, XaiStrSet code_lbls, XaiFpMap fpm) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{3}:
      {
        const auto base = al_nth(int64_t{1}, ins);
        const auto off = al_nth(int64_t{2}, ins);
        const auto src = al_nth(int64_t{3}, ins);
        const auto be = xav_fp_base_ea(base, rsp, framed, fpm);
        if (framed && al_is_int(be)) {
          const auto roff = al_fx_add(al_fx_add(be, off), int64_t{8});
          if (((roff & int64_t{7}) == int64_t{0}) && (roff <= int64_t{-40})) {
            const auto sk = xav_vk_get(vk, src);
            if ((sk == int64_t{2}) || (sk == int64_t{0})) {
              return std::make_tuple(vk, xav_rs_put(rslots, roff, true), nfx);
            } else if (al_truthy(xav_nfx_p(nfx, src))) {
              return std::make_tuple(vk, xav_rs_put(rslots, roff, al_sym("nfx")), nfx);
            } else {
              return std::make_tuple(vk, xav_rs_del(rslots, roff), nfx);
            }
          } else {
            return std::make_tuple(vk, xav_taint_store_range(roff, al_fx_add(roff, int64_t{8}), rslots), nfx);
          }
        } else {
          return std::make_tuple(vk, rslots, nfx);
        }
      }
      case int64_t{142}:
      {
        const auto base = al_nth(int64_t{1}, ins);
        const auto off = al_nth(int64_t{2}, ins);
        const auto imm = al_nth(int64_t{3}, ins);
        const auto be = xav_fp_base_ea(base, rsp, framed, fpm);
        if (framed && al_is_int(be)) {
          const auto roff = al_fx_add(al_fx_add(be, off), int64_t{8});
          if (((roff & int64_t{7}) == int64_t{0}) && (roff <= int64_t{-40})) {
            return std::make_tuple(vk, [&]() -> AlVal {
              if (al_equal(imm, int64_t{7})) {
                return xav_rs_put(rslots, roff, al_sym("nfx"));
              } else if ((imm & int64_t{7}) == int64_t{0}) {
                return xav_rs_del(rslots, roff);
              } else {
                return xav_rs_put(rslots, roff, true);
              }
            }(), nfx);
          } else {
            return std::make_tuple(vk, xav_taint_store_range(roff, al_fx_add(roff, int64_t{8}), rslots), nfx);
          }
        } else {
          return std::make_tuple(vk, rslots, nfx);
        }
      }
      case int64_t{39}:
      case int64_t{136}:
      {
        const auto base = al_nth(int64_t{1}, ins);
        const auto off = al_nth(int64_t{2}, ins);
        const auto width = ((op == int64_t{136}) ? int64_t{4} : int64_t{1});
        const auto be = xav_fp_base_ea(base, rsp, framed, fpm);
        if (framed && al_is_int(be)) {
          const auto roff = al_fx_add(al_fx_add(be, off), int64_t{8});
          return std::make_tuple(vk, xav_taint_store_range(roff, al_fx_add(roff, width), rslots), nfx);
        } else {
          return std::make_tuple(vk, rslots, nfx);
        }
      }
      case int64_t{72}:
      case int64_t{73}:
      case int64_t{74}:
      {
        const auto base = al_nth(int64_t{1}, ins);
        const auto off = al_nth(int64_t{2}, ins);
        const auto d = al_if((op == int64_t{74}), [&]() { return int64_t{0}; }, [&]() { return al_nth(int64_t{3}, ins); });
        const auto be = xav_fp_base_ea(base, rsp, framed, fpm);
        const auto fp = al_and(framed, [&]() -> AlVal { return al_is_int(be); });
        const auto roff = al_if(al_truthy(fp), [&]() { return al_fx_add(al_fx_add(be, off), int64_t{8}); }, [&]() { return int64_t{0}; });
        const auto lk = [&]() -> AlVal {
          if (al_eq(be, al_sym("raw"))) {
            return int64_t{2};
          } else if (al_truthy(fp)) {
            return xav_frame_load_kind(roff, int64_t{-40}, rslots, xav_is_gc_slot_p(framed, nslots, roff));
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
        const auto nrslots = al_if(al_truthy(fp), [&]() { return xav_taint_store_range(roff, al_fx_add(roff, int64_t{8}), rslots); }, [&]() { return rslots; });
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
        const auto base = al_nth(int64_t{1}, ins);
        const auto off = al_nth(int64_t{2}, ins);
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
          return std::make_tuple(vk, xav_taint_store_range(roff, al_fx_add(roff, width), rslots), nfx);
        } else {
          return std::make_tuple(vk, rslots, nfx);
        }
      }
      case int64_t{11}:
      case int64_t{12}:
      case int64_t{32}:
      case int64_t{33}:
      {
        const auto dst = al_nth(int64_t{1}, ins);
        const auto imm = al_nth(int64_t{2}, ins);
        const auto cur = xav_vk_get(vk, dst);
        const auto dnfx = xav_nfx_p(nfx, dst);
        const auto is_static_tag = ((op == int64_t{11}) &&
          (!al_is_null(prev_ins)) &&
          (al_head(prev_ins) == int64_t{15}) &&
          (al_nth(int64_t{1}, prev_ins) == dst) &&
          xav_static_data_tag_p(al_nth(int64_t{2}, prev_ins), imm, code_lbls));
        const auto is_alloc_tag = al_and(
          (op == int64_t{11}),
          [&]() -> AlVal {
            return al_and(
              (dst == int64_t{10}),
              [&]() -> AlVal {
                return al_and(r10_alloc, [&]() -> AlVal { return ((imm >= int64_t{1}) && (imm <= int64_t{6})); });
              }
            );
          }
        );
        const auto k = [&]() -> AlVal {
          if (al_truthy(is_static_tag) || al_truthy(is_alloc_tag)) {
            return int64_t{1};
          } else if (cur == int64_t{2}) {
            return int64_t{2};
          } else if (!((imm & int64_t{7}) == int64_t{0})) {
            return int64_t{2};
          } else if (al_truthy(dnfx) && (!(al_equal(imm, int64_t{0})))) {
            return int64_t{2};
          } else {
            return cur;
          }
        }();
        const auto nnfx = [&]() -> AlVal {
          if (al_truthy(is_static_tag) || al_truthy(is_alloc_tag)) {
            return xav_nfx_set(nfx, dst);
          } else if (al_truthy(dnfx) && al_equal(imm, int64_t{0}) && (!(k == int64_t{2}))) {
            return nfx;
          } else {
            return xav_nfx_clr(nfx, dst);
          }
        }();
        return std::make_tuple(xav_vk_set(vk, dst, k), rslots, nnfx);
      }
      case int64_t{31}:
      {
        const auto dst = al_nth(int64_t{1}, ins);
        const auto imm = al_nth(int64_t{2}, ins);
        const auto k = (((imm & int64_t{7}) == int64_t{0}) ? int64_t{1} : int64_t{2});
        return std::make_tuple(xav_vk_set(vk, dst, k), rslots, xav_nfx_clr(nfx, dst));
      }
      case int64_t{24}:
      case int64_t{27}:
      {
        const auto d = al_nth(int64_t{1}, ins);
        const auto s = al_nth(int64_t{2}, ins);
        if (d == s) {
          return std::make_tuple(xav_vk_set(vk, d, int64_t{1}), rslots, xav_nfx_clr(nfx, d));
        } else {
          const auto dk = xav_vk_get(vk, d);
          const auto sk = xav_vk_get(vk, s);
          return std::make_tuple(xav_vk_set(
            vk,
            d,
            [&]() -> AlVal {
              if ((dk == int64_t{2}) ||
                (sk == int64_t{2}) ||
                al_truthy(xav_nfx_p(nfx, d)) ||
                al_truthy(xav_nfx_p(nfx, s))) {
                return int64_t{2};
              } else if ((dk == int64_t{1}) && (sk == int64_t{1})) {
                return int64_t{1};
              } else {
                return int64_t{3};
              }
            }()
          ), rslots, xav_nfx_clr(nfx, d));
        }
      }
      case int64_t{163}:
      {
        const auto d = al_nth(int64_t{1}, ins);
        return std::make_tuple(xav_vk_set(vk, d, ((d == al_nth(int64_t{2}, ins)) ? int64_t{1} : int64_t{2})), rslots, xav_nfx_clr(nfx, d));
      }
      case int64_t{23}:
      case int64_t{25}:
      case int64_t{26}:
      {
        const auto d = al_nth(int64_t{1}, ins);
        const auto s = al_nth(int64_t{2}, ins);
        const auto dk = xav_vk_get(vk, d);
        const auto sk = xav_vk_get(vk, s);
        return std::make_tuple(xav_vk_set(
          vk,
          d,
          [&]() -> AlVal {
            if ((dk == int64_t{2}) ||
              (sk == int64_t{2}) ||
              al_truthy(xav_nfx_p(nfx, d)) ||
              al_truthy(xav_nfx_p(nfx, s))) {
              return int64_t{2};
            } else if ((dk == int64_t{1}) && (sk == int64_t{1})) {
              return int64_t{1};
            } else {
              return int64_t{3};
            }
          }()
        ), rslots, xav_nfx_clr(nfx, d));
      }
      case int64_t{29}:
      case int64_t{30}:
      {
        const auto d = al_nth(int64_t{1}, ins);
        return std::make_tuple(xav_vk_set(vk, d, int64_t{2}), rslots, xav_nfx_clr(nfx, d));
      }
      default: break;
    }
  }
  return xav_update_vkind_alu(
    ins,
    prev_ins,
    prev_vk,
    prev_nfx,
    rsp,
    framed,
    nslots,
    vk,
    rslots,
    r10_alloc,
    nfx,
    code_lbls,
    fpm
  );
}

/// Finishes xav-update-vkind for imul-rr, neg/not, SIB lea, pop, gs: loads, cmov, mul and cpuid/xgetbv; others keep state.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_update_vkind_alu(std::vector<AlVal> ins, auto prev_ins, int64_t prev_vk, int64_t prev_nfx, int64_t rsp, bool framed, [[maybe_unused]] int64_t nslots, int64_t vk, XaiRslotsMap rslots, [[maybe_unused]] bool r10_alloc, int64_t nfx, [[maybe_unused]] XaiStrSet code_lbls, XaiFpMap fpm) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{37}:
      {
        const auto d = al_nth(int64_t{1}, ins);
        const auto s = al_nth(int64_t{2}, ins);
        const auto dk = xav_vk_get(vk, d);
        const auto sk = xav_vk_get(vk, s);
        const auto is_fx_mul = al_and(
          (!al_is_null(prev_ins)),
          [&]() -> AlVal {
            return al_and(
              (al_head(prev_ins) == int64_t{36}),
              [&]() -> AlVal {
                return al_and(
                  (al_nth(int64_t{2}, prev_ins) == int64_t{3}),
                  [&]() -> AlVal {
                    return al_or(
                      al_and(
                        (al_nth(int64_t{1}, prev_ins) == d),
                        [&]() -> AlVal {
                          return [&]() -> AlVal {
                            const auto pk = xav_vk_get(prev_vk, d);
                            return (((pk == int64_t{1}) || (pk == int64_t{3})) &&
                              (!(al_truthy(xav_nfx_p(prev_nfx, d)))) &&
                              ((sk == int64_t{1}) || (sk == int64_t{3})) &&
                              (!(al_truthy(xav_nfx_p(nfx, s)))));
                          }();
                        }
                      ),
                      [&]() -> AlVal {
                        return al_and(
                          (al_nth(int64_t{1}, prev_ins) == s),
                          [&]() -> AlVal {
                            return [&]() -> AlVal {
                              const auto pk = xav_vk_get(prev_vk, s);
                              return (((pk == int64_t{1}) || (pk == int64_t{3})) &&
                                (!(al_truthy(xav_nfx_p(prev_nfx, s)))) &&
                                ((dk == int64_t{1}) || (dk == int64_t{3})) &&
                                (!(al_truthy(xav_nfx_p(nfx, d)))));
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
        return std::make_tuple(xav_vk_set(
          vk,
          d,
          [&]() -> AlVal {
            if (al_truthy(is_fx_mul)) {
              return int64_t{1};
            } else if (xav_imm_mov_p(prev_ins, s, d)) {
              return xav_imul_imm_kind(al_nth(int64_t{2}, prev_ins));
            } else if (xav_imm_mov_p(prev_ins, d, s)) {
              return xav_imul_imm_kind(al_nth(int64_t{2}, prev_ins));
            } else if ((dk == int64_t{2}) ||
              (sk == int64_t{2}) ||
              al_truthy(xav_nfx_p(nfx, d)) ||
              al_truthy(xav_nfx_p(nfx, s))) {
              return int64_t{2};
            } else if ((dk == int64_t{1}) && (sk == int64_t{1})) {
              return int64_t{1};
            } else {
              return int64_t{3};
            }
          }()
        ), rslots, xav_nfx_clr(nfx, d));
      }
      case int64_t{57}:
      case int64_t{61}:
      {
        const auto d = al_nth(int64_t{1}, ins);
        const auto dk = xav_vk_get(vk, d);
        const auto k = [&]() -> AlVal {
          if ((dk == int64_t{2}) || al_truthy(xav_nfx_p(nfx, d))) {
            return int64_t{2};
          } else if (dk == int64_t{1}) {
            return int64_t{1};
          } else {
            return int64_t{3};
          }
        }();
        return std::make_tuple(xav_vk_set(vk, d, k), rslots, xav_nfx_clr(nfx, d));
      }
      case int64_t{62}:
      {
        const auto d = al_nth(int64_t{1}, ins);
        return std::make_tuple(xav_vk_set(vk, d, int64_t{2}), rslots, xav_nfx_clr(nfx, d));
      }
      case int64_t{44}:
      case int64_t{187}:
      {
        const auto d = al_nth(int64_t{1}, ins);
        const auto be = xav_fp_base_ea(al_nth(int64_t{2}, ins), rsp, framed, fpm);
        return std::make_tuple(xav_vk_set(vk, d, ((!al_is_null(be)) ? int64_t{2} : int64_t{3})), rslots, xav_nfx_clr(nfx, d));
      }
      case int64_t{19}:
      {
        const auto d = al_nth(int64_t{1}, ins);
        return std::make_tuple(xav_vk_set(vk, d, (((d == int64_t{5}) || (!framed)) ? int64_t{2} : int64_t{3})), rslots, xav_nfx_clr(nfx, d));
      }
      case int64_t{70}:
      {
        const auto dst = al_nth(int64_t{1}, ins);
        const auto off = al_nth(int64_t{2}, ins);
        return std::make_tuple(xav_vk_set(
          vk,
          dst,
          [&]() -> AlVal {
            if (!al_truthy(xav_tc_value_off_p(off))) {
              return int64_t{2};
            } else if ((off >= int64_t{232}) && (off <= int64_t{256})) {
              return int64_t{1};
            } else {
              return int64_t{3};
            }
          }()
        ), rslots, xav_nfx_clr(nfx, dst));
      }
      case int64_t{76}:
      {
        const auto d = al_nth(int64_t{2}, ins);
        const auto s = al_nth(int64_t{3}, ins);
        return std::make_tuple(xav_vk_set(vk, d, xav_vk_join1(xav_vk_get(vk, d), xav_vk_get(vk, s))), rslots, xav_nfx_put(
          nfx,
          d,
          al_or(xav_nfx_p(nfx, d), [&]() -> AlVal { return xav_nfx_p(nfx, s); })
        ));
      }
      case int64_t{54}:
      case int64_t{55}:
      {
        return std::make_tuple(xav_vk_set(
          xav_vk_set(xav_vk_set(vk, int64_t{1}, int64_t{2}), int64_t{6}, int64_t{2}),
          int64_t{7},
          int64_t{2}
        ), rslots, xav_nfx_clr(xav_nfx_clr(xav_nfx_clr(nfx, int64_t{1}), int64_t{6}), int64_t{7}));
      }
      case int64_t{243}:
      case int64_t{244}:
      {
        return std::make_tuple(xav_vk_set(xav_vk_set(vk, int64_t{1}, int64_t{2}), int64_t{7}, int64_t{2}), rslots, xav_nfx_clr(xav_nfx_clr(nfx, int64_t{1}), int64_t{7}));
      }
      case int64_t{63}:
      case int64_t{64}:
      {
        const auto r = al_nth(int64_t{1}, ins);
        const auto k = [&]() -> AlVal {
          if ((xav_vk_get(vk, int64_t{0}) == int64_t{2}) ||
            (xav_vk_get(vk, r) == int64_t{2}) ||
            al_truthy(xav_nfx_p(nfx, int64_t{0})) ||
            al_truthy(xav_nfx_p(nfx, r))) {
            return int64_t{2};
          } else {
            return int64_t{3};
          }
        }();
        return std::make_tuple(xav_vk_set(xav_vk_set(vk, int64_t{0}, k), int64_t{2}, int64_t{2}), rslots, xav_nfx_clr(xav_nfx_clr(nfx, int64_t{0}), int64_t{2}));
      }
      case int64_t{104}:
      {
        return std::make_tuple(xav_vk_set(xav_vk_set(vk, int64_t{0}, int64_t{2}), int64_t{2}, int64_t{2}), rslots, xav_nfx_clr(xav_nfx_clr(nfx, int64_t{0}), int64_t{2}));
      }
      case int64_t{103}:
      {
        return std::make_tuple(xav_vk_set(
          xav_vk_set(
            xav_vk_set(xav_vk_set(vk, int64_t{0}, int64_t{2}), int64_t{1}, int64_t{2}),
            int64_t{2},
            int64_t{2}
          ),
          int64_t{3},
          int64_t{2}
        ), rslots, (nfx & (int64_t{15} ^ int64_t{-1})));
      }
      default: break;
    }
  }
  return std::make_tuple(vk, rslots, nfx);
}

/// True when the previous instruction loaded the integer constant multiplier into register r (`mov r, imm`) and the
/// other imul operand is a different register, so `imul` multiplies by a known immediate like imul-rri (77).
[[nodiscard]] bool xav_imm_mov_p(auto prev_ins, int64_t r, int64_t other) {
  return ((!al_is_null(prev_ins)) &&
    (al_head(prev_ins) == int64_t{4}) &&
    (al_nth(int64_t{1}, prev_ins) == r) &&
    (!(r == other)) &&
    al_is_int(al_nth(int64_t{2}, prev_ins)));
}

/// Value kind of an integer-constant product (`mov r, imm; imul`): imm % 8 == 0 always produces low 3 bits == 0
/// (valid tagged fixnum; `mod` handles 64-bit BigInts without crashing). An odd immediate can forge tags on any
/// non-fixnum operand (including tagged heap pointers and 'any' values), so it stays raw (2) unless AIR MIR's
/// `aux.fx` already proved the other operand is a fixnum.
[[nodiscard]] int64_t xav_imul_imm_kind(auto imm) {
  if (al_equal(al_mod(imm, int64_t{8}), int64_t{0})) {
    return int64_t{1};
  } else {
    return int64_t{2};
  }
}

/// Return a conservative 16-bit superset of all GPRs written by `ins`, failing closed (65535) on calls or unknown ops.
[[nodiscard]] int64_t xav_gpr_write_superset(std::vector<AlVal> ins) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{9}:
      case int64_t{59}:
      {
        return int64_t{65535};
      }
      case int64_t{18}:
      case int64_t{20}:
      {
        return int64_t{16};
      }
      case int64_t{19}:
      {
        return (xav_bitm(xav_i1(ins)) | int64_t{16});
      }
      case int64_t{0}:
      case int64_t{3}:
      case int64_t{5}:
      case int64_t{6}:
      case int64_t{7}:
      case int64_t{8}:
      case int64_t{10}:
      case int64_t{13}:
      case int64_t{17}:
      case int64_t{21}:
      case int64_t{22}:
      case int64_t{28}:
      case int64_t{39}:
      case int64_t{41}:
      case int64_t{43}:
      case int64_t{45}:
      case int64_t{188}:
      case int64_t{190}:
      case int64_t{248}:
      case int64_t{46}:
      case int64_t{47}:
      case int64_t{48}:
      case int64_t{49}:
      case int64_t{50}:
      case int64_t{51}:
      case int64_t{191}:
      case int64_t{267}:
      case int64_t{60}:
      case int64_t{71}:
      case int64_t{75}:
      case int64_t{79}:
      case int64_t{81}:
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
      case int64_t{94}:
      case int64_t{95}:
      case int64_t{96}:
      case int64_t{97}:
      case int64_t{98}:
      case int64_t{99}:
      case int64_t{100}:
      case int64_t{101}:
      case int64_t{102}:
      case int64_t{105}:
      case int64_t{106}:
      case int64_t{107}:
      case int64_t{108}:
      case int64_t{109}:
      case int64_t{110}:
      case int64_t{111}:
      case int64_t{112}:
      case int64_t{113}:
      case int64_t{114}:
      case int64_t{115}:
      case int64_t{116}:
      case int64_t{117}:
      case int64_t{118}:
      case int64_t{119}:
      case int64_t{121}:
      case int64_t{122}:
      case int64_t{123}:
      case int64_t{124}:
      case int64_t{125}:
      case int64_t{126}:
      case int64_t{127}:
      case int64_t{128}:
      case int64_t{129}:
      case int64_t{130}:
      case int64_t{131}:
      case int64_t{133}:
      case int64_t{134}:
      case int64_t{136}:
      case int64_t{142}:
      case int64_t{144}:
      case int64_t{150}:
      case int64_t{151}:
      case int64_t{152}:
      case int64_t{153}:
      case int64_t{154}:
      case int64_t{155}:
      case int64_t{156}:
      case int64_t{157}:
      case int64_t{158}:
      case int64_t{159}:
      case int64_t{160}:
      case int64_t{161}:
      case int64_t{162}:
      case int64_t{164}:
      case int64_t{165}:
      case int64_t{166}:
      case int64_t{167}:
      case int64_t{168}:
      case int64_t{169}:
      case int64_t{170}:
      case int64_t{171}:
      case int64_t{172}:
      case int64_t{173}:
      case int64_t{174}:
      case int64_t{175}:
      case int64_t{176}:
      case int64_t{178}:
      case int64_t{179}:
      case int64_t{180}:
      case int64_t{181}:
      case int64_t{184}:
      case int64_t{185}:
      case int64_t{186}:
      case int64_t{192}:
      case int64_t{193}:
      case int64_t{194}:
      case int64_t{195}:
      case int64_t{196}:
      case int64_t{197}:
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
      case int64_t{210}:
      case int64_t{211}:
      case int64_t{212}:
      case int64_t{213}:
      case int64_t{214}:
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
      case int64_t{230}:
      case int64_t{231}:
      case int64_t{232}:
      case int64_t{234}:
      case int64_t{237}:
      case int64_t{239}:
      case int64_t{240}:
      case int64_t{241}:
      case int64_t{242}:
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
      case int64_t{262}:
      case int64_t{263}:
      case int64_t{264}:
      case int64_t{265}:
      case int64_t{268}:
      case int64_t{269}:
      case int64_t{270}:
      {
        return int64_t{0};
      }
      default: break;
    }
  }
  const auto [_r, wm, _xr, _xw] = xav_amir_rw_masks(ins);
  if (wm == int64_t{0}) {
    return int64_t{65535};
  } else {
    return wm;
  }
}

/// Assign fresh distinct value IDs to every GPR bit set in `wmask`, returning `(values new-vids new-nid)`.
[[nodiscard]] std::tuple<AlVal, AlVal> xav_vid_kill_mask(XaiIntIntMap vids, int64_t wmask, int64_t r, int64_t nid) {
  if ((wmask == int64_t{0}) || (r >= int64_t{16})) {
    return std::make_tuple(vids, nid);
  } else if ((wmask & int64_t{1}) == int64_t{0}) {
    return xav_vid_kill_mask(vids, al_shr(wmask, int64_t{1}), al_fx_add(r, int64_t{1}), nid);
  } else {
    return xav_vid_kill_mask(
      al_put(vids, r, nid),
      al_shr(wmask, int64_t{1}),
      al_fx_add(r, int64_t{1}),
      al_fx_add(nid, int64_t{1})
    );
  }
}

/// Forward-simulate intra-block register copy equivalence over `[idx, limit)` where equal IDs guarantee bit-identical 64-bit GPR contents.
[[nodiscard]] XaiIntIntMap xav_vid_sim_loop(XaiInstVec imap, int64_t idx, int64_t limit, XaiIntIntMap vids, int64_t nid) {
  if (idx >= limit) {
    return vids;
  } else {
    const auto ins = al_at(imap, idx);
    const auto op = al_head(ins);
    if (op == int64_t{1}) {
      const auto d = xav_i1(ins);
      const auto s = xav_i2(ins);
      return xav_vid_sim_loop(
        imap,
        al_fx_add(idx, int64_t{1}),
        limit,
        al_if((d == s), [&]() { return vids; }, [&]() { return al_put(vids, d, al_map_get_or(vids, s, s)); }),
        nid
      );
    } else if (al_len(vids) == int64_t{0}) {
      return xav_vid_sim_loop(imap, al_fx_add(idx, int64_t{1}), limit, vids, nid);
    } else {
      const auto wm = xav_gpr_write_superset(ins);
      if (wm == int64_t{0}) {
        return xav_vid_sim_loop(imap, al_fx_add(idx, int64_t{1}), limit, vids, nid);
      } else if (wm == int64_t{65535}) {
        return xav_vid_sim_loop(imap, al_fx_add(idx, int64_t{1}), limit, AlMap{}, int64_t{16});
      } else {
        const auto [v2, nid2] = xav_vid_kill_mask(vids, wm, int64_t{0}, nid);
        return xav_vid_sim_loop(imap, al_fx_add(idx, int64_t{1}), limit, v2, nid2);
      }
    }
  }
}

/// Collect the 16-bit mask of all GPRs whose simulated value ID equals `v1` or `v2`.
[[nodiscard]] int64_t xav_vid_match_mask_loop(XaiIntIntMap vids, int64_t v1, int64_t v2, int64_t r, int64_t acc) {
  if (r >= int64_t{16}) {
    return acc;
  } else {
    const auto vr = al_map_get_or(vids, r, r);
    return xav_vid_match_mask_loop(
      vids,
      v1,
      v2,
      al_fx_add(r, int64_t{1}),
      al_if(((vr == v1) || (vr == v2)), [&]() { return (acc | xav_bit(r)); }, [&]() { return acc; })
    );
  }
}

/// Copy-equivalence partitions: a list of 16 class representatives (the lowest-numbered GPR holding the same 64-bit
/// value), so `(0 1 ... 15)` means no two registers are known equal.
[[nodiscard]] std::vector<AlVal> xav_eq_identity() {
  return std::vector<AlVal>{
    int64_t{0},
    int64_t{1},
    int64_t{2},
    int64_t{3},
    int64_t{4},
    int64_t{5},
    int64_t{6},
    int64_t{7},
    int64_t{8},
    int64_t{9},
    int64_t{10},
    int64_t{11},
    int64_t{12},
    int64_t{13},
    int64_t{14},
    int64_t{15},
  };
}

/// Seed vid map for a partition (each register mapped to its representative, singletons left implicit); nil is identity.
[[nodiscard]] XaiIntIntMap xav_eq_to_vids(auto eq0, int64_t r, XaiIntIntMap m) {
  if (!al_is_pair(eq0)) {
    return m;
  } else if (al_head(eq0) == r) {
    return xav_eq_to_vids(al_tail(eq0), al_fx_add(r, int64_t{1}), m);
  } else {
    return xav_eq_to_vids(al_tail(eq0), al_fx_add(r, int64_t{1}), al_put(m, r, al_head(eq0)));
  }
}

/// Canonical partition of a simulated vid map: each register maps to the lowest register sharing its vid (`first`
/// remembers the first register seen per vid), in one pass.
[[nodiscard]] std::vector<AlVal> xav_eq_canon(XaiIntIntMap vids, int64_t r, XaiIntIntMap first, std::vector<AlVal> acc) {
  if (r >= int64_t{16}) {
    return al_reverse(acc);
  } else {
    const auto id = al_map_get_or(vids, r, r);
    const auto f = al_get(first, id);
    if (al_is_null(f)) {
      return xav_eq_canon(vids, al_fx_add(r, int64_t{1}), al_put(first, id, r), al_cons(r, acc));
    } else {
      return xav_eq_canon(vids, al_fx_add(r, int64_t{1}), first, al_cons(f, acc));
    }
  }
}

/// One-pass meet of two partitions keyed by the representative pair `16 * a + b`: registers stay equal only when equal
/// in both.
[[nodiscard]] std::vector<AlVal> xav_eq_meet_loop(std::vector<AlVal> a, std::vector<AlVal> b, int64_t r, XaiIntIntMap first, std::vector<AlVal> acc) {
  if (al_list_empty(a) || al_list_empty(b)) {
    return al_reverse(acc);
  } else {
    const auto k = al_fx_add(al_fx_mul(al_head(a), int64_t{16}), al_head(b));
    const auto f = al_get(first, k);
    if (al_is_null(f)) {
      return xav_eq_meet_loop(
        al_tail(a),
        al_tail(b),
        al_fx_add(r, int64_t{1}),
        al_put(first, k, r),
        al_cons(r, acc)
      );
    } else {
      return xav_eq_meet_loop(
        al_tail(a),
        al_tail(b),
        al_fx_add(r, int64_t{1}),
        first,
        al_cons(f, acc)
      );
    }
  }
}

/// Meet (intersection) of two copy partitions at a CFG join.
[[nodiscard]] std::vector<AlVal> xav_eq_meet(std::vector<AlVal> a, std::vector<AlVal> b) {
  if (al_equal(a, b)) {
    return a;
  } else {
    return xav_eq_meet_loop(a, b, int64_t{0}, AlMap{}, {});
  }
}

/// Fixnum-test implications: an alist of `(f . enc)` sorted by `f`, where `enc < 16` means `f != 0` proves `w = enc` a
/// fixnum (`setcc/movzx` idiom) and `enc >= 16` means `f == 0` proves `w = enc - 16` a fixnum (`(1 f w) (31 f 7)` idiom).
[[nodiscard]] std::vector<AlVal> xav_impl_kill(std::vector<AlVal> impl, int64_t wm, std::vector<AlVal> acc) {
  if (al_list_empty(impl)) {
    return al_reverse(acc);
  } else if ((!((wm & xav_bit(al_head(al_head(impl)))) == int64_t{0})) ||
    (!((wm & xav_bit((al_tail(al_head(impl)) & int64_t{15}))) == int64_t{0}))) {
    return xav_impl_kill(al_tail(impl), wm, acc);
  } else {
    return xav_impl_kill(al_tail(impl), wm, al_cons(al_head(impl), acc));
  }
}

/// Insert implication `(f . w)` into a sorted alist that holds no entry for `f`.
[[nodiscard]] std::vector<AlVal> xav_impl_add(std::vector<AlVal> impl, int64_t f, int64_t w, std::vector<AlVal> acc) {
  if (al_list_empty(impl) || (al_head(al_head(impl)) > f)) {
    return xav_append_fast(al_reverse(acc), al_cons(al_cons(f, w), impl));
  } else {
    return xav_impl_add(al_tail(impl), f, w, al_cons(al_head(impl), acc));
  }
}

/// Witness register an implication alist records for flag `f`, or -1.
[[nodiscard]] int64_t xav_impl_get(std::vector<AlVal> impl, int64_t f) {
  if (al_list_empty(impl)) {
    return int64_t{-1};
  } else if (al_head(al_head(impl)) == f) {
    return al_tail(al_head(impl));
  } else {
    return xav_impl_get(al_tail(impl), f);
  }
}

/// Meet of sorted implication alists at a CFG join: keep the entries both paths carry.
[[nodiscard]] std::vector<AlVal> xav_impl_meet(std::vector<AlVal> a, std::vector<AlVal> b, std::vector<AlVal> acc) {
  if (al_list_empty(a) || al_list_empty(b)) {
    return al_reverse(acc);
  } else if (al_head(al_head(a)) < al_head(al_head(b))) {
    return xav_impl_meet(al_tail(a), b, acc);
  } else if (al_head(al_head(a)) > al_head(al_head(b))) {
    return xav_impl_meet(a, al_tail(b), acc);
  } else if (al_tail(al_head(a)) == al_tail(al_head(b))) {
    return xav_impl_meet(al_tail(a), al_tail(b), al_cons(al_head(a), acc));
  } else {
    return xav_impl_meet(al_tail(a), al_tail(b), acc);
  }
}

/// Witness `w` when the `(141 f)` at `idx` completes `(1 t w) (31 t 7) (140 "e" f) (141 f)` inside the block range that
/// starts at `lo` (so f = 1 exactly when `w & 7 == 0`), else -1. `w` must survive the test (w != t, w != f).
[[nodiscard]] int64_t xav_impl_idiom_w(XaiInstVec imap, int64_t lo, int64_t idx, int64_t f) {
  if (al_fx_sub(idx, int64_t{3}) < lo) {
    return int64_t{-1};
  } else {
    const auto i1 = al_at(imap, al_fx_sub(idx, int64_t{1}));
    const auto i2 = al_at(imap, al_fx_sub(idx, int64_t{2}));
    const auto i3 = al_at(imap, al_fx_sub(idx, int64_t{3}));
    if ((al_head(i1) == int64_t{140}) &&
      al_equal(al_nth(int64_t{1}, i1), "e") &&
      al_equal(al_nth(int64_t{2}, i1), f) &&
      (al_head(i2) == int64_t{31}) &&
      al_equal(al_nth(int64_t{2}, i2), int64_t{7}) &&
      (al_head(i3) == int64_t{1}) &&
      al_equal(al_nth(int64_t{1}, i3), al_nth(int64_t{1}, i2)) &&
      al_is_int(al_nth(int64_t{2}, i3)) &&
      (!(al_equal(al_nth(int64_t{2}, i3), al_nth(int64_t{1}, i2)))) &&
      (!(al_equal(al_nth(int64_t{2}, i3), f)))) {
      return al_nth(int64_t{2}, i3);
    } else {
      return int64_t{-1};
    }
  }
}

/// Encoded zero-polarity witness `w + 16` when `(31 f 7)` at `idx` immediately follows `(1 f w)` (`w != f`) inside `[lo, ...)`,
/// meaning `f == (w & 7)` so `f == 0` proves `w` is a fixnum; returns -1 otherwise.
// local
[[nodiscard]] int64_t xav_impl_tag7_w(XaiInstVec imap, int64_t lo, int64_t idx, int64_t f) {
  if (idx <= lo) {
    return int64_t{-1};
  } else {
    const auto i1 = al_at(imap, al_fx_sub(idx, int64_t{1}));
    if ((al_head(i1) == int64_t{1}) &&
      al_equal(xav_i1(i1), f) &&
      al_truthy(fixnump(xav_i2(i1))) &&
      (xav_i2(i1) >= int64_t{0}) &&
      (xav_i2(i1) < int64_t{16}) &&
      (!(xav_i2(i1) == f))) {
      return al_fx_add(xav_i2(i1), int64_t{16});
    } else {
      return int64_t{-1};
    }
  }
}

/// True when x86-64 MIR opcode `op` never writes to stack or heap memory (fail-closed allowlist for must frame-slot equality).
// local
[[nodiscard]] bool xav_slot_eq_pure_op_p(int64_t op) {
  const auto xar_case_k = op;
  switch (al_int(xar_case_k)) {
    case int64_t{0}:
    case int64_t{1}:
    case int64_t{2}:
    case int64_t{4}:
    case int64_t{5}:
    case int64_t{6}:
    case int64_t{7}:
    case int64_t{8}:
    case int64_t{10}:
    case int64_t{11}:
    case int64_t{12}:
    case int64_t{13}:
    case int64_t{14}:
    case int64_t{15}:
    case int64_t{16}:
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
    case int64_t{29}:
    case int64_t{31}:
    case int64_t{32}:
    case int64_t{33}:
    case int64_t{34}:
    case int64_t{35}:
    case int64_t{36}:
    case int64_t{37}:
    case int64_t{38}:
    case int64_t{40}:
    case int64_t{42}:
    case int64_t{44}:
    case int64_t{50}:
    case int64_t{51}:
    case int64_t{52}:
    case int64_t{56}:
    case int64_t{57}:
    case int64_t{58}:
    case int64_t{60}:
    case int64_t{61}:
    case int64_t{62}:
    case int64_t{63}:
    case int64_t{64}:
    case int64_t{65}:
    case int64_t{66}:
    case int64_t{67}:
    case int64_t{68}:
    case int64_t{69}:
    case int64_t{70}:
    case int64_t{71}:
    case int64_t{75}:
    case int64_t{76}:
    case int64_t{77}:
    case int64_t{78}:
    case int64_t{79}:
    case int64_t{80}:
    case int64_t{81}:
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
    case int64_t{95}:
    case int64_t{97}:
    case int64_t{99}:
    case int64_t{100}:
    case int64_t{101}:
    case int64_t{102}:
    case int64_t{114}:
    case int64_t{116}:
    case int64_t{117}:
    case int64_t{118}:
    case int64_t{119}:
    case int64_t{120}:
    case int64_t{135}:
    case int64_t{139}:
    case int64_t{140}:
    case int64_t{141}:
    case int64_t{143}:
    case int64_t{145}:
    case int64_t{148}:
    case int64_t{150}:
    case int64_t{152}:
    case int64_t{153}:
    case int64_t{154}:
    case int64_t{155}:
    case int64_t{156}:
    case int64_t{157}:
    case int64_t{163}:
    case int64_t{168}:
    case int64_t{169}:
    case int64_t{170}:
    case int64_t{179}:
    case int64_t{180}:
    case int64_t{181}:
    case int64_t{183}:
    case int64_t{184}:
    case int64_t{185}:
    case int64_t{186}:
    case int64_t{187}:
    case int64_t{189}:
    case int64_t{191}:
    case int64_t{267}:
    case int64_t{192}:
    case int64_t{193}:
    case int64_t{195}:
    case int64_t{196}:
    case int64_t{197}:
    case int64_t{199}:
    case int64_t{200}:
    case int64_t{201}:
    case int64_t{202}:
    case int64_t{203}:
    case int64_t{204}:
    case int64_t{205}:
    case int64_t{206}:
    case int64_t{210}:
    case int64_t{212}:
    case int64_t{213}:
    case int64_t{214}:
    case int64_t{215}:
    case int64_t{216}:
    case int64_t{225}:
    case int64_t{226}:
    case int64_t{238}:
    case int64_t{239}:
    case int64_t{240}:
    case int64_t{241}:
    case int64_t{242}:
    case int64_t{245}:
    case int64_t{246}:
    case int64_t{247}:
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
    case int64_t{261}:
    case int64_t{262}:
    case int64_t{264}:
    case int64_t{265}:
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

/// Clear GPR bitmask `wm` from every tracked rbp-slot equality in `slots`, resetting to empty if rbp (bit 5) is written.
// local
[[nodiscard]] XaiIntIntMap xav_slot_eq_kill_mask(XaiIntIntMap slots, int64_t wm) {
  if (al_len(slots) == int64_t{0}) {
    return slots;
  } else if (!((wm & int64_t{32}) == int64_t{0})) {
    return AlMap{};
  } else {
    const auto keep = ((wm ^ int64_t{65535}) & int64_t{65535});
    return al_map_fold([=](XaiIntIntMap acc, int64_t k, int64_t rm) -> XaiIntIntMap {
      const auto nrm = (rm & keep);
      if (nrm == rm) {
        return acc;
      } else if (nrm == int64_t{0}) {
        return al_del(acc, k);
      } else {
        return al_put(acc, k, nrm);
      }
    }, slots, slots);
  }
}

/// Update tracked rbp-slot equalities across `mov d, s` (resetting if `d` is rbp).
// local
[[nodiscard]] XaiIntIntMap xav_slot_eq_copy(XaiIntIntMap slots, int64_t d, int64_t s) {
  if (d == int64_t{5}) {
    return AlMap{};
  } else if ((d == s) || (al_len(slots) == int64_t{0})) {
    return slots;
  } else {
    const auto db = xav_bitm(d);
    const auto sb = xav_bitm(s);
    const auto ndb = ((xav_bitm(d) ^ int64_t{65535}) & int64_t{65535});
    return al_map_fold([=](XaiIntIntMap acc, int64_t k, int64_t rm) -> XaiIntIntMap {
      const auto nrm = al_if((!((rm & sb) == int64_t{0})), [&]() { return (rm | db); }, [&]() { return (rm & ndb); });
      if (nrm == rm) {
        return acc;
      } else if (nrm == int64_t{0}) {
        return al_del(acc, k);
      } else {
        return al_put(acc, k, nrm);
      }
    }, slots, slots);
  }
}

/// Advance tracked rbp-slot equalities across one instruction `ins` with pre-step copy `vids` (fail-closed on any store
/// other than an exact aligned `[rbp+disp]` qword store or any non-pure opcode).
// local
[[nodiscard]] XaiIntIntMap xav_slot_eq_step(std::vector<AlVal> ins, XaiIntIntMap vids, XaiIntIntMap slots) {
  const auto op = al_head(ins);
  if (op == int64_t{1}) {
    return xav_slot_eq_copy(slots, xav_i1(ins), xav_i2(ins));
  } else if (op == int64_t{3}) {
    const auto b = xav_i1(ins);
    const auto disp = xav_i2(ins);
    const auto r = xav_i3(ins);
    if (al_equal(b, int64_t{5}) &&
      al_is_int(disp) &&
      (disp <= int64_t{-16}) &&
      ((disp & int64_t{7}) == int64_t{0}) &&
      al_truthy(fixnump(r)) &&
      (r >= int64_t{0}) &&
      (r < int64_t{16}) &&
      (!(r == int64_t{4})) &&
      (!(r == int64_t{5}))) {
      const auto vr = al_map_get_or(vids, r, r);
      const auto rm = (xav_vid_match_mask_loop(vids, vr, vr, int64_t{0}, int64_t{0}) & int64_t{65487});
      if (rm == int64_t{0}) {
        return al_del(slots, disp);
      } else {
        return al_put(slots, disp, rm);
      }
    } else {
      return AlMap{};
    }
  } else if (op == int64_t{2}) {
    const auto d = xav_i1(ins);
    const auto b = xav_i2(ins);
    const auto disp = xav_i3(ins);
    if (al_equal(d, int64_t{5})) {
      return AlMap{};
    } else {
      const auto s1 = xav_slot_eq_kill_mask(slots, xav_bitm(d));
      if (al_equal(b, int64_t{5}) &&
        al_is_int(disp) &&
        (disp <= int64_t{-16}) &&
        ((disp & int64_t{7}) == int64_t{0}) &&
        al_truthy(fixnump(d)) &&
        (d >= int64_t{0}) &&
        (d < int64_t{16}) &&
        (!(d == int64_t{4}))) {
        return al_put(s1, disp, (al_map_get_or(s1, disp, int64_t{0}) | xav_bitm(d)));
      } else {
        return s1;
      }
    }
  } else if (op == int64_t{142}) {
    const auto b = xav_i1(ins);
    const auto disp = xav_i2(ins);
    if (al_equal(b, int64_t{5}) &&
      al_is_int(disp) &&
      (disp <= int64_t{-16}) &&
      ((disp & int64_t{7}) == int64_t{0})) {
      return al_del(slots, disp);
    } else if (al_equal(b, int64_t{5}) && al_equal(disp, int64_t{-8})) {
      return slots;
    } else {
      return AlMap{};
    }
  } else if (xav_slot_eq_pure_op_p(op)) {
    const auto wm = xav_gpr_write_superset(ins);
    if (wm == int64_t{0}) {
      return slots;
    } else if (wm == int64_t{65535}) {
      return AlMap{};
    } else {
      return xav_slot_eq_kill_mask(slots, wm);
    }
  } else {
    return AlMap{};
  }
}

/// Meet (intersection) of two rbp-slot equality maps at a CFG join.
// local
[[nodiscard]] XaiIntIntMap xav_slot_eq_meet(XaiIntIntMap a, XaiIntIntMap b) {
  if ((al_len(a) == int64_t{0}) || (al_len(b) == int64_t{0})) {
    return AlMap{};
  } else if (al_eq(a, b)) {
    return a;
  } else {
    return al_map_fold([=](XaiIntIntMap acc, int64_t k, int64_t rm) -> XaiIntIntMap {
      const auto nrm = (rm & al_map_get_or(b, k, int64_t{0}));
      if (nrm == int64_t{0}) {
        return acc;
      } else {
        return al_put(acc, k, nrm);
      }
    }, AlMap{}, a);
  }
}

/// Collect rbp slot offsets in `slots` whose equal-GPR bitmask intersects `mask`.
[[nodiscard]] XaiIntList xav_slot_eq_match_list(XaiIntIntMap slots, int64_t mask) {
  if ((mask == int64_t{0}) || (al_len(slots) == int64_t{0})) {
    return nullptr;
  } else {
    return al_map_fold([=](XaiIntList acc, int64_t k, int64_t rm) -> XaiIntList {
      if ((rm & mask) == int64_t{0}) {
        return acc;
      } else {
        return al_cons(k, acc);
      }
    }, nullptr, slots);
  }
}

/// Forward-simulate copy vids, implications, and rbp-slot equalities together over `[idx, limit)` of the block range
/// starting at `lo` (copies as in xav-vid-sim-loop; every write, by the fail-closed xav-gpr-write-superset, kills the
/// implications it touches before a completed fixnum test adds one), returning `(values vids impl slots)`.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_eqi_sim_loop(XaiInstVec imap, int64_t lo, int64_t idx, int64_t limit, XaiIntIntMap vids, int64_t nid, std::vector<AlVal> impl, XaiIntIntMap slots) {
  if (idx >= limit) {
    return std::make_tuple(vids, impl, slots);
  } else {
    const auto ins = al_at(imap, idx);
    const auto op = al_head(ins);
    const auto slots2 = xav_slot_eq_step(ins, vids, slots);
    if (op == int64_t{1}) {
      const auto d = xav_i1(ins);
      const auto s = xav_i2(ins);
      return xav_eqi_sim_loop(
        imap,
        lo,
        al_fx_add(idx, int64_t{1}),
        limit,
        al_if((d == s), [&]() { return vids; }, [&]() { return al_put(vids, d, al_map_get_or(vids, s, s)); }),
        nid,
        al_if(al_list_empty(impl), [&]() { return impl; }, [&]() { return xav_impl_kill(impl, xav_bitm(d), {}); }),
        slots2
      );
    } else if ((al_len(vids) == int64_t{0}) &&
      al_list_empty(impl) &&
      (!(op == int64_t{141})) &&
      (!((op == int64_t{31}) && al_equal(xav_i2(ins), int64_t{7})))) {
      return xav_eqi_sim_loop(imap, lo, al_fx_add(idx, int64_t{1}), limit, vids, nid, {}, slots2);
    } else {
      const auto wm = xav_gpr_write_superset(ins);
      if (wm == int64_t{0}) {
        return xav_eqi_sim_loop(imap, lo, al_fx_add(idx, int64_t{1}), limit, vids, nid, impl, slots2);
      } else if (wm == int64_t{65535}) {
        return xav_eqi_sim_loop(
          imap,
          lo,
          al_fx_add(idx, int64_t{1}),
          limit,
          AlMap{},
          int64_t{16},
          {},
          slots2
        );
      } else {
        const auto [v2, nid2] = [&]() -> std::tuple<AlVal, AlVal> {
          if (al_len(vids) == int64_t{0}) {
            return std::make_tuple(vids, nid);
          } else {
            return xav_vid_kill_mask(vids, wm, int64_t{0}, nid);
          }
        }();
        const auto k = al_if(al_list_empty(impl), [&]() { return impl; }, [&]() { return xav_impl_kill(impl, wm, {}); });
        const auto w = [&]() -> AlVal {
          if ((op == int64_t{141}) && al_is_int(xav_i1(ins))) {
            return xav_impl_idiom_w(imap, lo, idx, xav_i1(ins));
          } else if ((op == int64_t{31}) && al_equal(xav_i2(ins), int64_t{7}) && al_is_int(xav_i1(ins))) {
            return xav_impl_tag7_w(imap, lo, idx, xav_i1(ins));
          } else {
            return int64_t{-1};
          }
        }();
        return xav_eqi_sim_loop(
          imap,
          lo,
          al_fx_add(idx, int64_t{1}),
          limit,
          v2,
          nid2,
          al_if((w < int64_t{0}), [&]() { return k; }, [&]() { return xav_impl_add(k, xav_i1(ins), w, {}); }),
          slots2
        );
      }
    }
  }
}

/// Forward-simulate `(vids, slots)` over `[s, limit)` from block-entry `(eq0, slots0)` for closure-guard matching.
[[nodiscard]] std::tuple<AlVal, AlVal> xav_slot_eq_sim(XaiInstVec imap, int64_t s, int64_t limit, auto eq0, XaiIntIntMap slots0) {
  const auto [vids, _impl, slots] = xav_eqi_sim_loop(
    imap,
    s,
    s,
    limit,
    xav_eq_to_vids(eq0, int64_t{0}, AlMap{}),
    int64_t{16},
    {},
    slots0
  );
  return std::make_tuple(vids, slots);
}

/// Entry facts of the must pre-pass: the identity copy partition, no implications, and no rbp-slot equalities.
[[nodiscard]] std::vector<AlVal> xav_eqi_identity() {
  return std::vector<AlVal>{xav_eq_identity(), nullptr, AlMap{}};
}

/// Meet of pre-pass facts `(partition impl slots)` at a CFG join.
[[nodiscard]] std::vector<AlVal> xav_eqi_meet(std::vector<AlVal> a, std::vector<AlVal> b) {
  if (al_equal(a, b)) {
    return a;
  } else {
    return std::vector<AlVal>{
      xav_eq_meet(al_nth(int64_t{0}, a), al_nth(int64_t{0}, b)),
      xav_impl_meet(al_nth(int64_t{1}, a), al_nth(int64_t{1}, b), {}),
      xav_slot_eq_meet(al_nth(int64_t{2}, a), al_nth(int64_t{2}, b)),
    };
  }
}

/// Exit facts of block `[s, e)` entered with pre-pass facts `st`.
[[nodiscard]] std::vector<AlVal> xav_eqi_transfer(XaiInstVec imap, int64_t s, int64_t e, std::vector<AlVal> st) {
  const auto [vids, impl, slots] = xav_eqi_sim_loop(
    imap,
    s,
    s,
    e,
    xav_eq_to_vids(al_nth(int64_t{0}, st), int64_t{0}, AlMap{}),
    int64_t{16},
    al_nth(int64_t{1}, st),
    al_nth(int64_t{2}, st)
  );
  return std::vector<AlVal>{
    al_if((al_len(vids) == int64_t{0}), [&]() { return xav_eq_identity(); }, [&]() { return xav_eq_canon(vids, int64_t{0}, AlMap{}, {}); }),
    impl,
    slots,
  };
}

/// Edge on which the flag tested by a block-ending `(28 f f) (5|6 cc tgt)` proves a witness register a fixnum according
/// to `impl0` (nonzero polarity `enc < 16` or zero polarity `enc >= 16`); returns `(values blk mask)` or `(values -1 0)`.
[[nodiscard]] std::tuple<AlVal, AlVal> xav_impl_guard_edge(XaiInstVec imap, int64_t s, int64_t e, XaiStrIntMap l2b, int64_t fall_blk, auto impl0) {
  const auto i0 = al_fx_sub(e, int64_t{1});
  if ((!al_is_pair(impl0)) || (al_fx_sub(i0, int64_t{1}) < s)) {
    return std::make_tuple(int64_t{-1}, int64_t{0});
  } else {
    const auto ins0 = al_at(imap, i0);
    const auto ins1 = al_at(imap, al_fx_sub(i0, int64_t{1}));
    if (!(((al_head(ins0) == int64_t{5}) || (al_head(ins0) == int64_t{6})) &&
      (al_head(ins1) == int64_t{28}) &&
      al_is_int(al_nth(int64_t{1}, ins1)) &&
      al_equal(al_nth(int64_t{1}, ins1), al_nth(int64_t{2}, ins1)))) {
      return std::make_tuple(int64_t{-1}, int64_t{0});
    } else {
      const auto cc = al_nth(int64_t{1}, ins0);
      if (!(al_equal(cc, "e") || al_equal(cc, "ne"))) {
        return std::make_tuple(int64_t{-1}, int64_t{0});
      } else {
        const auto [_vids, impl, _slots] = xav_eqi_sim_loop(
          imap,
          s,
          s,
          al_fx_sub(i0, int64_t{1}),
          AlMap{},
          int64_t{16},
          al_narrow<std::vector<AlVal>>(impl0),
          AlMap{}
        );
        const auto w = xav_impl_get(impl, al_nth(int64_t{1}, ins1));
        if (w < int64_t{0}) {
          return std::make_tuple(int64_t{-1}, int64_t{0});
        } else {
          const auto tgt = al_nth(int64_t{2}, ins0);
          const auto tk = xav_lbl_key(tgt);
          const auto zpol = (w >= int64_t{16});
          const auto on_tgt = (al_truthy(zpol) ? al_equal(cc, "e") : al_equal(cc, "ne"));
          const auto blk = [&]() -> AlVal {
            if (al_truthy(on_tgt)) {
              if (al_has(l2b, tk) && (!(al_get(l2b, tk) == fall_blk))) {
                return al_get(l2b, tk);
              } else {
                return int64_t{-1};
              }
            } else if (al_truthy(xav_trap_label_p(tgt)) || (al_has(l2b, tk) && (!(al_get(l2b, tk) == fall_blk)))) {
              return fall_blk;
            } else {
              return int64_t{-1};
            }
          }();
          if (blk < int64_t{0}) {
            return std::make_tuple(int64_t{-1}, int64_t{0});
          } else {
            return std::make_tuple(blk, xav_bit((w & int64_t{15})));
          }
        }
      }
    }
  }
}

/// Blocks entered through lea-rip-taken local labels (catch handlers and any other address-taken target): their
/// entry facts stay identity because such edges carry no register copies or tests the pre-pass can see.
[[nodiscard]] XaiIntSet xav_eq_addr_blks(XaiInstVec imap, int64_t i, int64_t n, XaiStrIntMap l2b, XaiIntSet acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto ins = al_at(imap, i);
    return xav_eq_addr_blks(
      imap,
      al_fx_add(i, int64_t{1}),
      n,
      l2b,
      al_if(((al_head(ins) == int64_t{15}) && al_has(l2b, xav_lbl_key(al_nth(int64_t{2}, ins)))), [&]() { return al_put(acc, al_get(l2b, xav_lbl_key(al_nth(int64_t{2}, ins))), true); }, [&]() { return acc; })
    );
  }
}

/// True when the function holds a fixnum tag test (`(13 r 7)` or `(31 r 7)`), the only shapes whose guard edges read
/// the pre-pass facts; other functions skip the pre-pass.
[[nodiscard]] bool xav_eq_has_fx_test_p(XaiInstVec imap, int64_t i, int64_t n) {
  if (i >= n) {
    return false;
  } else {
    const auto ins = al_at(imap, i);
    if (((al_head(ins) == int64_t{13}) || (al_head(ins) == int64_t{31})) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{7})) {
      return true;
    } else {
      return xav_eq_has_fx_test_p(imap, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// Propagate block exit facts `out` to successors, meeting at joins and pinning address-taken blocks to identity.
[[nodiscard]] std::tuple<AlVal, AlVal> xav_eq_prop(XaiIntList succs, std::vector<AlVal> out, XaiIntSet addr, AlMap in_m, XaiIntList wl) {
  if (al_is_null(succs)) {
    return std::make_tuple(in_m, wl);
  } else {
    const auto sb = al_head(succs);
    const auto old = al_get(in_m, sb);
    const auto new_ = [&]() -> AlVal {
      if (al_has(addr, sb)) {
        return xav_eqi_identity();
      } else if (al_is_null(old)) {
        return out;
      } else {
        return xav_eqi_meet(old, out);
      }
    }();
    if (al_equal(new_, old)) {
      return xav_eq_prop(al_tail(succs), out, addr, in_m, wl);
    } else {
      return xav_eq_prop(al_tail(succs), out, addr, al_put(in_m, sb, new_), al_cons(sb, wl));
    }
  }
}

/// Worklist for the must pre-pass; on a step-budget overrun it returns an empty map (every block identity).
[[nodiscard]] AlVal xav_eq_wl(XaiIntList wl, int64_t nb, XaiBlkVec bmap, XaiInstVec imap, std::vector<AlVal> llist, XaiStrIntMap l2b, std::string fn_name, bool has_jtbl_meta, XaiJtblMap jtbl_map, XaiIntSet addr, AlMap in_m, int64_t steps) {
  if (al_is_null(wl)) {
    return in_m;
  } else if (steps <= int64_t{0}) {
    return AlMap{};
  } else {
    const auto b = al_head(wl);
    const auto br = al_at(bmap, b);
    const auto out = xav_eqi_transfer(
      imap,
      al_head(br),
      al_tail(br),
      al_narrow<std::vector<AlVal>>(al_get(in_m, b))
    );
    const auto [succs, _is_jtbl, err, _disp] = xav_amir_block_succs(b, nb, bmap, imap, llist, l2b, fn_name, has_jtbl_meta, jtbl_map);
    if (!al_is_null(err)) {
      return xav_eq_wl(
        al_tail(wl),
        nb,
        bmap,
        imap,
        llist,
        l2b,
        fn_name,
        has_jtbl_meta,
        jtbl_map,
        addr,
        in_m,
        al_fx_sub(steps, int64_t{1})
      );
    } else {
      const auto [in2, wl2] = xav_eq_prop(succs, out, addr, in_m, al_tail(wl));
      return xav_eq_wl(
        wl2,
        nb,
        bmap,
        imap,
        llist,
        l2b,
        fn_name,
        has_jtbl_meta,
        jtbl_map,
        addr,
        in2,
        al_fx_sub(steps, int64_t{1})
      );
    }
  }
}

/// Seed the pre-pass with identity facts at every block in `bs` (the address-taken roots).
[[nodiscard]] AlMap xav_eq_seed_roots(XaiIntList bs, AlMap in_m) {
  if (al_is_null(bs)) {
    return in_m;
  } else {
    return xav_eq_seed_roots(al_tail(bs), al_put(in_m, al_head(bs), xav_eqi_identity()));
  }
}

/// Must pre-pass for one MIR function: block -> `(partition . implications)`, the GPRs proven bit-identical and the
/// fixnum-test flags valid on every path into the block (meet = intersection). The entry and every address-taken block
/// (catch handlers, entered by unwinding rather than by a CFG edge) are roots with identity facts, so a handler's
/// successors meet the handler path too. Only fixnum-guard edges consume the result.
[[nodiscard]] AlMap xav_amir_copy_eq(int64_t n, int64_t nb, XaiBlkVec bmap, XaiInstVec imap, std::vector<AlVal> llist, XaiStrIntMap l2b, std::string fn_name, bool has_jtbl_meta, XaiJtblMap jtbl_map) {
  if (!(xav_eq_has_fx_test_p(imap, int64_t{0}, n))) {
    return {};
  } else {
    const auto addr = xav_eq_addr_blks(imap, int64_t{0}, n, l2b, AlMap{});
    const auto roots = al_map_keys(addr);
    return xav_eq_wl(
      al_cons(int64_t{0}, roots),
      nb,
      bmap,
      imap,
      llist,
      l2b,
      fn_name,
      has_jtbl_meta,
      jtbl_map,
      addr,
      xav_eq_seed_roots(roots, al_put(AlMap{}, int64_t{0}, xav_eqi_identity())),
      al_fx_add(int64_t{1000}, al_fx_mul(int64_t{64}, nb))
    );
  }
}

/// Pure non-store GPR load/move opcodes whose destination `(nth 1 ins)` is their only write (safe to skip when
/// scanning backward from `(13 tr 7)` to a matching frame-slot load/spill of `tr` in the same basic block).
// local
[[nodiscard]] bool xav_fx_slot_skip_p(std::vector<AlVal> ins, int64_t tr) {
  const auto xar_case_k = al_head(ins);
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{1}:
      case int64_t{2}:
      case int64_t{4}:
      case int64_t{14}:
      case int64_t{15}:
      case int64_t{16}:
      case int64_t{38}:
      case int64_t{40}:
      case int64_t{42}:
      case int64_t{44}:
      case int64_t{56}:
      case int64_t{120}:
      case int64_t{135}:
      case int64_t{143}:
      case int64_t{148}:
      case int64_t{163}:
      case int64_t{187}:
      case int64_t{245}:
      case int64_t{246}:
      case int64_t{247}:
      case int64_t{261}:
      {
        const auto d = al_nth(int64_t{1}, ins);
        return (al_is_int(d) && (!(d == tr)) && (!(d == int64_t{5})));
      }
      default: break;
    }
  }
  return false;
}

/// True when integer `x` appears in integer list `xs`.
// local
[[nodiscard]] bool xav_fx_slot_memq(int64_t x, XaiIntList xs) {
  if (al_is_null(xs)) {
    return false;
  } else if (al_head(xs) == x) {
    return true;
  } else {
    return xav_fx_slot_memq(x, al_tail(xs));
  }
}

/// Walk backward in `[s, j]` from `(13 tr 7)` for `(2 tr 5 off)` or `(3 5 off tr)`, skipping only pure non-store
/// instructions that write neither `tr` nor `rbp` and aligned 8-byte rbp stores to other slots (recording every
/// overwritten slot in `killed` so a later store to `off` always blocks refining `off`).
// local
[[nodiscard]] AlVal xav_fx_guard_slot_scan(XaiInstVec imap, int64_t s, int64_t j, int64_t tr, XaiIntList killed) {
  if (j < s) {
    return nullptr;
  } else {
    const auto ins = al_at(imap, j);
    const auto op = al_head(ins);
    if ((op == int64_t{2}) &&
      (al_nth(int64_t{1}, ins) == tr) &&
      (al_nth(int64_t{2}, ins) == int64_t{5})) {
      const auto off = al_nth(int64_t{3}, ins);
      if (al_is_int(off) &&
        ((off & int64_t{7}) == int64_t{0}) &&
        (off <= int64_t{-16}) &&
        (!(xav_fx_slot_memq(off, killed)))) {
        return off;
      } else {
        return nullptr;
      }
    } else if ((op == int64_t{3}) && (al_nth(int64_t{1}, ins) == int64_t{5})) {
      const auto off = al_nth(int64_t{2}, ins);
      if (!(al_is_int(off) && ((off & int64_t{7}) == int64_t{0}) && (off <= int64_t{-16}))) {
        return nullptr;
      } else if ((al_nth(int64_t{3}, ins) == tr) && (!(xav_fx_slot_memq(off, killed)))) {
        return off;
      } else {
        return xav_fx_guard_slot_scan(imap, s, al_fx_sub(j, int64_t{1}), tr, al_cons(off, killed));
      }
    } else if ((op == int64_t{142}) && (al_nth(int64_t{1}, ins) == int64_t{5})) {
      const auto off = al_nth(int64_t{2}, ins);
      if (al_is_int(off) && ((off & int64_t{7}) == int64_t{0}) && (off <= int64_t{-16})) {
        return xav_fx_guard_slot_scan(imap, s, al_fx_sub(j, int64_t{1}), tr, al_cons(off, killed));
      } else {
        return nullptr;
      }
    } else if ((op == int64_t{1}) &&
      (al_nth(int64_t{1}, ins) == tr) &&
      al_is_int(al_nth(int64_t{2}, ins)) &&
      (!(al_nth(int64_t{2}, ins) == int64_t{5}))) {
      return xav_fx_guard_slot_scan(
        imap,
        s,
        al_fx_sub(j, int64_t{1}),
        al_nth(int64_t{2}, ins),
        killed
      );
    } else if (xav_fx_slot_skip_p(ins, tr)) {
      return xav_fx_guard_slot_scan(imap, s, al_fx_sub(j, int64_t{1}), tr, killed);
    } else {
      return nullptr;
    }
  }
}

/// Step `i0 - 1` back past an optional flag-preserving `(140 cc f) (141 f)` pair or lone `(140 cc f)` (as rewritten
/// by `xor32 + cmp + setcc`) right before the jcc at `i0`, returning `(values k kill-mask)` where `k` is the
/// flag-setting instruction index and `kill-mask` masks out `f`.
[[nodiscard]] std::tuple<int64_t, int64_t> xav_fx_guard_pre_jcc(XaiInstVec imap, int64_t s, int64_t i0) {
  const auto k1 = al_fx_sub(i0, int64_t{1});
  if ((al_fx_sub(i0, int64_t{3}) >= s) &&
    al_truthy([&]() -> AlVal {
      const auto a = al_at(imap, k1);
      const auto b = al_at(imap, al_fx_sub(i0, int64_t{2}));
      return ((al_head(a) == int64_t{141}) &&
        al_is_int(al_nth(int64_t{1}, a)) &&
        (al_nth(int64_t{1}, a) >= int64_t{0}) &&
        (al_nth(int64_t{1}, a) < int64_t{16}) &&
        (al_head(b) == int64_t{140}) &&
        al_equal(al_nth(int64_t{2}, b), al_nth(int64_t{1}, a)));
    }())) {
    return std::make_tuple(al_fx_sub(i0, int64_t{3}), xav_bitm(al_nth(int64_t{1}, al_at(imap, k1))));
  } else if ((al_fx_sub(i0, int64_t{2}) >= s) &&
    al_truthy([&]() -> AlVal {
      const auto a = al_at(imap, k1);
      return ((al_head(a) == int64_t{140}) &&
        al_is_int(al_nth(int64_t{2}, a)) &&
        (al_nth(int64_t{2}, a) >= int64_t{0}) &&
        (al_nth(int64_t{2}, a) < int64_t{16}));
    }())) {
    return std::make_tuple(al_fx_sub(i0, int64_t{2}), xav_bitm(al_nth(int64_t{2}, al_at(imap, k1))));
  } else {
    return std::make_tuple(k1, int64_t{0});
  }
}

/// List of 0..2 rbp offsets of frame slots that a fixnum guard tests after reloading or spilling them, `(2 tr 5 off)
/// ... (13 tr 7) [(140 cc f) (141 f)] (5|6 ..)` or `(3 5 off tr) ... (13 tr 7) ...` (and both operands of a fused
/// `(25 tr r2) (13 tr 7)` check, since `(a | b) & 7 == 0` iff `a & 7 == 0` and `b & 7 == 0`) ending block `[s, e)`:
/// on the guard's ZF=1 edge each slot holds a proven fixnum (applied only to slots already holding tagged values).
[[nodiscard]] XaiIntList xav_fx_guard_slot(XaiInstVec imap, int64_t s, int64_t e) {
  const auto i0 = al_fx_sub(e, int64_t{1});
  if (al_fx_sub(i0, int64_t{2}) < s) {
    return nullptr;
  } else {
    const auto [k, kill_m] = xav_fx_guard_pre_jcc(imap, s, i0);
    if (k <= s) {
      return nullptr;
    } else {
      const auto ins1 = al_at(imap, k);
      const auto tr = al_if(((al_head(ins1) == int64_t{13}) && (al_nth(int64_t{2}, ins1) == int64_t{7})), [&]() { return al_nth(int64_t{1}, ins1); }, [&]() { return int64_t{-1}; });
      if ((tr < int64_t{0}) || (tr == int64_t{5}) || (!((kill_m & xav_bitm(tr)) == int64_t{0}))) {
        return nullptr;
      } else {
        const auto prev = al_at(imap, al_fx_sub(k, int64_t{1}));
        if ((al_head(prev) == int64_t{25}) &&
          (al_nth(int64_t{1}, prev) == tr) &&
          (al_fx_sub(k, int64_t{2}) >= s)) {
          const auto r2 = al_nth(int64_t{2}, prev);
          const auto s1 = xav_fx_guard_slot_scan(imap, s, al_fx_sub(k, int64_t{2}), tr, nullptr);
          const auto s2 = al_if((al_is_int(r2) && (!(r2 == int64_t{5})) && (!(r2 == tr))), [&]() { return xav_fx_guard_slot_scan(imap, s, al_fx_sub(k, int64_t{2}), r2, nullptr); }, [&]() { return nullptr; });
          if ((!al_is_null(s1)) && (!al_is_null(s2)) && (!(s1 == s2))) {
            return al_list(s1, s2);
          } else if (!al_is_null(s1)) {
            return al_list(s1);
          } else if (!al_is_null(s2)) {
            return al_list(s2);
          } else {
            return nullptr;
          }
        } else {
          const auto s1 = xav_fx_guard_slot_scan(imap, s, al_fx_sub(k, int64_t{1}), tr, nullptr);
          if (al_is_null(s1)) {
            return nullptr;
          } else {
            return al_list(s1);
          }
        }
      }
    }
  }
}

/// Scan backward in `[s, j]` from `(28 f f)` / `(10 f 0)` for `(13 tr 7) (140 "e"|"ne" f) (141 f)`, skipping only
/// pure non-`f`-writing ops and aligned 8-byte `[rbp-k]` stores (recording every overwritten slot in `killed`).
// local
[[nodiscard]] std::tuple<int64_t, int64_t, std::string, XaiIntList> xav_fx_flag_slot_find(XaiInstVec imap, int64_t s, int64_t j, int64_t f, XaiIntList killed) {
  if (al_fx_sub(j, int64_t{2}) < s) {
    return std::make_tuple(int64_t{-1}, int64_t{-1}, "", nullptr);
  } else {
    const auto ins = al_at(imap, j);
    const auto op = al_head(ins);
    if ((op == int64_t{141}) && al_equal(al_nth(int64_t{1}, ins), f)) {
      const auto b = al_at(imap, al_fx_sub(j, int64_t{1}));
      const auto c = al_at(imap, al_fx_sub(j, int64_t{2}));
      if ((al_head(b) == int64_t{140}) &&
        al_equal(al_nth(int64_t{2}, b), f) &&
        (al_equal(al_nth(int64_t{1}, b), "e") || al_equal(al_nth(int64_t{1}, b), "ne")) &&
        (al_head(c) == int64_t{13}) &&
        al_equal(al_nth(int64_t{2}, c), int64_t{7}) &&
        al_is_int(al_nth(int64_t{1}, c)) &&
        (al_nth(int64_t{1}, c) >= int64_t{0}) &&
        (al_nth(int64_t{1}, c) < int64_t{16}) &&
        (!(al_nth(int64_t{1}, c) == int64_t{5}))) {
        return std::make_tuple(al_fx_sub(j, int64_t{2}), al_nth(int64_t{1}, c), al_nth(int64_t{1}, b), killed);
      } else {
        return std::make_tuple(int64_t{-1}, int64_t{-1}, "", nullptr);
      }
    } else if (((op == int64_t{3}) || (op == int64_t{142})) && (al_nth(int64_t{1}, ins) == int64_t{5})) {
      const auto off = al_nth(int64_t{2}, ins);
      if (al_is_int(off) && ((off & int64_t{7}) == int64_t{0}) && (off <= int64_t{-16})) {
        return xav_fx_flag_slot_find(imap, s, al_fx_sub(j, int64_t{1}), f, al_cons(off, killed));
      } else {
        return std::make_tuple(int64_t{-1}, int64_t{-1}, "", nullptr);
      }
    } else if (xav_fx_slot_skip_p(ins, f)) {
      return xav_fx_flag_slot_find(imap, s, al_fx_sub(j, int64_t{1}), f, killed);
    } else {
      return std::make_tuple(int64_t{-1}, int64_t{-1}, "", nullptr);
    }
  }
}

/// Identify a materialized-flag fixnum slot guard `(2 tr 5 off) ... (13 tr 7) (140 "e"|"ne" f) (141 f) [pure/other-slot]
/// (28 f f | 10 f 0) (5|6 "e"|"ne" tgt)` ending block `[s, e)`, returning `(values fl-blk slots)` with exact polarity.
[[nodiscard]] std::tuple<int64_t, XaiIntList> xav_fx_flag_slot_edge(XaiInstVec imap, int64_t s, int64_t e, XaiStrIntMap l2b, int64_t fall_blk) {
  const auto i0 = al_fx_sub(e, int64_t{1});
  if (al_fx_sub(i0, int64_t{4}) < s) {
    return std::make_tuple(int64_t{-1}, nullptr);
  } else {
    const auto ins0 = al_at(imap, i0);
    const auto op0 = al_head(ins0);
    const auto ins1 = al_at(imap, al_fx_sub(i0, int64_t{1}));
    const auto op1 = al_head(ins1);
    const auto f = [&]() -> AlVal {
      if ((op1 == int64_t{28}) &&
        al_is_int(al_nth(int64_t{1}, ins1)) &&
        al_equal(al_nth(int64_t{1}, ins1), al_nth(int64_t{2}, ins1))) {
        return al_nth(int64_t{1}, ins1);
      } else if ((op1 == int64_t{10}) &&
        al_is_int(al_nth(int64_t{1}, ins1)) &&
        al_equal(al_nth(int64_t{2}, ins1), int64_t{0})) {
        return al_nth(int64_t{1}, ins1);
      } else {
        return int64_t{-1};
      }
    }();
    if ((!((op0 == int64_t{5}) || (op0 == int64_t{6}))) ||
      (!(al_equal(al_nth(int64_t{1}, ins0), "e") || al_equal(al_nth(int64_t{1}, ins0), "ne"))) ||
      (f < int64_t{0}) ||
      (f >= int64_t{16}) ||
      (f == int64_t{5})) {
      return std::make_tuple(int64_t{-1}, nullptr);
    } else {
      const auto [k, tr, cc_s, killed] = xav_fx_flag_slot_find(imap, s, al_fx_sub(i0, int64_t{2}), f, nullptr);
      if (k <= s) {
        return std::make_tuple(int64_t{-1}, nullptr);
      } else {
        const auto cc = al_nth(int64_t{1}, ins0);
        const auto tgt = al_nth(int64_t{2}, ins0);
        const auto tk = xav_lbl_key(tgt);
        const auto fall_p = (al_equal(cc_s, "e") ? al_equal(cc, "e") : al_equal(cc, "ne"));
        const auto fl_blk = [&]() -> AlVal {
          if (al_truthy(fall_p)) {
            if (al_truthy(xav_trap_label_p(tgt)) || (al_has(l2b, tk) && (!(al_get(l2b, tk) == fall_blk)))) {
              return fall_blk;
            } else {
              return int64_t{-1};
            }
          } else if (al_has(l2b, tk) && (!(al_get(l2b, tk) == fall_blk))) {
            return al_get(l2b, tk);
          } else {
            return int64_t{-1};
          }
        }();
        const auto s1 = al_if((fl_blk < int64_t{0}), [&]() { return nullptr; }, [&]() { return xav_fx_guard_slot_scan(imap, s, al_fx_sub(k, int64_t{1}), tr, killed); });
        if (al_is_null(s1)) {
          return std::make_tuple(int64_t{-1}, nullptr);
        } else {
          return std::make_tuple(fl_blk, al_list(s1));
        }
      }
    }
  }
}

/// Compute the proven fixnum register bitmask for an `and`/`test` guard at index `k` (with optional preceding
/// `(25 reg r2)`), excluding any register overwritten by a trailing flag-preserving `setcc`+`movzx` (`kill-m`).
// local
[[nodiscard]] int64_t xav_fx_guard_mask(XaiInstVec imap, int64_t s, int64_t k, int64_t reg, int64_t kill_m, auto eq0) {
  const auto km = ((int64_t{65535} ^ kill_m) & int64_t{65535});
  if ((al_fx_sub(k, int64_t{1}) >= s) &&
    al_truthy([&]() -> AlVal {
      const auto p = al_at(imap, al_fx_sub(k, int64_t{1}));
      return ((al_head(p) == int64_t{25}) && (al_nth(int64_t{1}, p) == reg));
    }())) {
    const auto p = al_at(imap, al_fx_sub(k, int64_t{1}));
    const auto r2 = al_nth(int64_t{2}, p);
    const auto vids = xav_vid_sim_loop(
      imap,
      s,
      al_fx_sub(k, int64_t{1}),
      xav_eq_to_vids(eq0, int64_t{0}, AlMap{}),
      int64_t{16}
    );
    const auto v1 = al_map_get_or(vids, reg, reg);
    const auto v2 = al_map_get_or(vids, r2, r2);
    return (xav_vid_match_mask_loop(vids, v1, v2, int64_t{0}, int64_t{0}) & km);
  } else {
    const auto vids = xav_vid_sim_loop(imap, s, k, xav_eq_to_vids(eq0, int64_t{0}, AlMap{}), int64_t{16});
    const auto v1 = al_map_get_or(vids, reg, reg);
    return (xav_vid_match_mask_loop(vids, v1, v1, int64_t{0}, int64_t{0}) & km);
  }
}

/// Scan backward in `[s, j]` from `(28 tmp tmp)` / `(10 tmp 0)` for `(31 tmp 7)` defining `tmp`, accumulating every
/// intervening GPR write into `kill-m` (stopping on any call/syscall or any other write to `tmp`), returning `(values idx kill-m)`.
// local
[[nodiscard]] std::tuple<int64_t, int64_t> xav_fx_guard_find_and7(XaiInstVec imap, int64_t s, int64_t j, int64_t tmp, int64_t kill_m) {
  if (j < s) {
    return std::make_tuple(int64_t{-1}, kill_m);
  } else {
    const auto ins = al_at(imap, j);
    const auto op = al_head(ins);
    if ((op == int64_t{9}) || (op == int64_t{53}) || (op == int64_t{59})) {
      return std::make_tuple(int64_t{-1}, kill_m);
    } else if ((op == int64_t{31}) &&
      (al_nth(int64_t{1}, ins) == tmp) &&
      (al_nth(int64_t{2}, ins) == int64_t{7})) {
      return std::make_tuple(j, kill_m);
    } else {
      const auto wm = xav_gpr_write_superset(ins);
      if (!((wm & xav_bitm(tmp)) == int64_t{0})) {
        return std::make_tuple(int64_t{-1}, kill_m);
      } else {
        return xav_fx_guard_find_and7(imap, s, al_fx_sub(j, int64_t{1}), tmp, (kill_m | wm));
      }
    }
  }
}

/// Identify a fixnum tag-guard exit on basic block `[s, e)` proving `(reg & 7) == 0` along a single outgoing edge.
/// Handles `(5|6 "ne"|"e" tgt)` preceded by optional flag-preserving `(140 cc f) (141 f)` and either
/// `[or tr r2] (13 tr 7)`, `[or tmp r2] (31 tmp 7)`, or `[or tmp r2] (31 tmp 7) ... (28 tmp tmp | 10 tmp 0)`.
/// Returns `(values fx-blk fx-mask)` where `fx-blk` is the ZF=1 successor block ID (`-1` if none); `eq0` seeds the copy
/// simulation with the registers proven equal at block entry (xav-amir-copy-eq), so copies made in predecessors count.
[[nodiscard]] std::tuple<AlVal, AlVal> xav_fx_guard_edge(XaiInstVec imap, int64_t s, int64_t e, XaiStrIntMap l2b, int64_t fall_blk, auto eq0) {
  const auto i0 = al_fx_sub(e, int64_t{1});
  if (i0 < al_fx_add(s, int64_t{1})) {
    return std::make_tuple(int64_t{-1}, int64_t{0});
  } else {
    const auto ins0 = al_at(imap, i0);
    const auto op0 = al_head(ins0);
    const auto fx_blk = [&]() -> AlVal {
      if (!((op0 == int64_t{5}) || (op0 == int64_t{6}))) {
        return int64_t{-1};
      } else {
        const auto cc = al_nth(int64_t{1}, ins0);
        const auto tgt = al_nth(int64_t{2}, ins0);
        if (al_equal(cc, "ne")) {
          if (al_truthy(xav_trap_label_p(tgt)) ||
            al_truthy([&]() -> AlVal {
              const auto tk = xav_lbl_key(tgt);
              return (al_has(l2b, tk) && (!(al_get(l2b, tk) == fall_blk)));
            }())) {
            return fall_blk;
          } else {
            return int64_t{-1};
          }
        } else if (al_equal(cc, "e")) {
          const auto tk = xav_lbl_key(tgt);
          if (al_has(l2b, tk) && (!(al_get(l2b, tk) == fall_blk))) {
            return al_get(l2b, tk);
          } else {
            return int64_t{-1};
          }
        } else {
          return int64_t{-1};
        }
      }
    }();
    if (fx_blk < int64_t{0}) {
      return std::make_tuple(int64_t{-1}, int64_t{0});
    } else {
      const auto [k, kill_m] = xav_fx_guard_pre_jcc(imap, s, i0);
      const auto ins1 = al_at(imap, k);
      if ((al_head(ins1) == int64_t{13}) && (al_nth(int64_t{2}, ins1) == int64_t{7})) {
        return std::make_tuple(fx_blk, xav_fx_guard_mask(imap, s, k, al_nth(int64_t{1}, ins1), kill_m, eq0));
      } else if ((al_head(ins1) == int64_t{31}) && (al_nth(int64_t{2}, ins1) == int64_t{7})) {
        return std::make_tuple(fx_blk, xav_fx_guard_mask(imap, s, k, al_nth(int64_t{1}, ins1), kill_m, eq0));
      } else if ((k >= al_fx_add(s, int64_t{1})) &&
        (((al_head(ins1) == int64_t{28}) && (al_nth(int64_t{1}, ins1) == al_nth(int64_t{2}, ins1))) ||
          ((al_head(ins1) == int64_t{10}) && (al_nth(int64_t{2}, ins1) == int64_t{0})))) {
        const auto [j, km] = xav_fx_guard_find_and7(
          imap,
          s,
          al_fx_sub(k, int64_t{1}),
          al_nth(int64_t{1}, ins1),
          kill_m
        );
        if (j >= s) {
          return std::make_tuple(fx_blk, xav_fx_guard_mask(imap, s, j, al_nth(int64_t{1}, ins1), km, eq0));
        } else {
          return std::make_tuple(int64_t{-1}, int64_t{0});
        }
      } else {
        return std::make_tuple(int64_t{-1}, int64_t{0});
      }
    }
  }
}

/// Exact x86-64 condition-code inversion for zero-extended `setcc` + `jcc` zero-guard refinement, or `""` if unknown.
// local
[[nodiscard]] std::string xav_cc_neg(std::string cc) {
  const auto xar_case_k = cc;
  if (al_equal(xar_case_k, "e")) {
    return "ne";
  } else if (al_equal(xar_case_k, "ne")) {
    return "e";
  } else if (al_equal(xar_case_k, "g")) {
    return "le";
  } else if (al_equal(xar_case_k, "le")) {
    return "g";
  } else if (al_equal(xar_case_k, "ge")) {
    return "l";
  } else if (al_equal(xar_case_k, "l")) {
    return "ge";
  } else if (al_equal(xar_case_k, "a")) {
    return "be";
  } else if (al_equal(xar_case_k, "be")) {
    return "a";
  } else if (al_equal(xar_case_k, "ae")) {
    return "b";
  } else if (al_equal(xar_case_k, "b")) {
    return "ae";
  } else if (al_equal(xar_case_k, "s")) {
    return "ns";
  } else if (al_equal(xar_case_k, "ns")) {
    return "s";
  } else if (al_equal(xar_case_k, "o")) {
    return "no";
  } else if (al_equal(xar_case_k, "no")) {
    return "o";
  } else {
    return "";
  }
}

/// Step `k` backward past pure flag-preserving, zero-GPR-writing XMM/SIMD move/zeroing ops inside `[s, k]`.
[[nodiscard]] int64_t xav_zero_guard_skip_xmm(XaiInstVec imap, int64_t s, int64_t k) {
  if (k < s) {
    return k;
  } else {
    const auto xar_case_k = al_head(al_at(imap, k));
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{94}:
        case int64_t{95}:
        case int64_t{96}:
        case int64_t{97}:
        case int64_t{98}:
        case int64_t{152}:
        case int64_t{168}:
        case int64_t{180}:
        {
          return xav_zero_guard_skip_xmm(imap, s, al_fx_sub(k, int64_t{1}));
        }
        default: break;
      }
    }
    return k;
  }
}

/// Zero-equality guard shape ending at the jcc `i0` of a block starting at `s`: `(values r pol copies-p)` with the
/// guarded register `r` (-1 for no shape), the jcc polarity `pol` of its ZF=1-like edge ("e": the jcc target, "ne": the
/// fallthrough) and whether registers proven equal to `r` share the proof. `(28 r r)` and `(10 r imm)` prove r == 0 or
/// r == imm on ZF=1; 64-bit `(31 r imm)` (`and r, imm`) and `(25|26|27 r s)` (`or/and/xor r, s`) leave the written
/// r == 0 on ZF=1 without constraining prior copies (`copies-p` nil); `(140 cc r) (141 r)` (setcc + movzx, with optional
/// pure flag-preserving XMM ops before the jcc) leave r == 0 where cc is false (fallthrough of cc, target of neg(cc)).
// local
[[nodiscard]] std::tuple<int64_t, std::string, bool> xav_zero_guard_shape(XaiInstVec imap, int64_t s, int64_t i0) {
  const auto k = xav_zero_guard_skip_xmm(imap, s, al_fx_sub(i0, int64_t{1}));
  if (k < s) {
    return std::make_tuple(int64_t{-1}, "", false);
  } else {
    const auto cc0 = al_nth(int64_t{1}, al_at(imap, i0));
    const auto ins1 = al_at(imap, k);
    const auto op1 = al_head(ins1);
    if ((op1 == int64_t{28}) &&
      al_is_int(al_nth(int64_t{1}, ins1)) &&
      al_equal(al_nth(int64_t{1}, ins1), al_nth(int64_t{2}, ins1))) {
      return std::make_tuple(al_nth(int64_t{1}, ins1), cc0, true);
    } else if ((op1 == int64_t{10}) &&
      al_is_int(al_nth(int64_t{1}, ins1)) &&
      al_is_int(al_nth(int64_t{2}, ins1)) &&
      (!(al_is_f64(al_nth(int64_t{2}, ins1)))) &&
      al_truthy(xav_i32_ok_p(al_nth(int64_t{2}, ins1))) &&
      ((al_nth(int64_t{2}, ins1) & int64_t{7}) == int64_t{0})) {
      return std::make_tuple(al_nth(int64_t{1}, ins1), cc0, true);
    } else if ((op1 == int64_t{31}) &&
      al_is_int(al_nth(int64_t{1}, ins1)) &&
      al_is_int(al_nth(int64_t{2}, ins1)) &&
      (!(al_is_f64(al_nth(int64_t{2}, ins1)))) &&
      al_truthy(xav_i32_ok_p(al_nth(int64_t{2}, ins1)))) {
      return std::make_tuple(al_nth(int64_t{1}, ins1), cc0, false);
    } else if (((op1 == int64_t{25}) || (op1 == int64_t{26}) || (op1 == int64_t{27})) &&
      al_truthy(xav_reg_ok_p(al_nth(int64_t{1}, ins1))) &&
      al_truthy(xav_reg_ok_p(al_nth(int64_t{2}, ins1)))) {
      return std::make_tuple(al_nth(int64_t{1}, ins1), cc0, false);
    } else if ((op1 == int64_t{141}) &&
      al_is_int(al_nth(int64_t{1}, ins1)) &&
      (al_fx_sub(k, int64_t{1}) >= s)) {
      const auto ins2 = al_at(imap, al_fx_sub(k, int64_t{1}));
      const auto r = al_nth(int64_t{1}, ins1);
      if (!((al_head(ins2) == int64_t{140}) &&
        al_is_str(al_nth(int64_t{1}, ins2)) &&
        al_equal(al_nth(int64_t{2}, ins2), r))) {
        return std::make_tuple(int64_t{-1}, "", false);
      } else if (al_equal(cc0, al_nth(int64_t{1}, ins2))) {
        return std::make_tuple(r, "ne", false);
      } else if (al_equal(cc0, xav_cc_neg(al_nth(int64_t{1}, ins2)))) {
        return std::make_tuple(r, "e", false);
      } else {
        return std::make_tuple(int64_t{-1}, "", false);
      }
    } else if ((op1 == int64_t{140}) &&
      al_is_str(al_nth(int64_t{1}, ins1)) &&
      al_is_int(al_nth(int64_t{2}, ins1)) &&
      (al_fx_sub(k, int64_t{2}) >= s)) {
      const auto ins2 = al_at(imap, al_fx_sub(k, int64_t{1}));
      const auto ins3 = al_at(imap, al_fx_sub(k, int64_t{2}));
      const auto r = al_nth(int64_t{2}, ins1);
      if (!(((al_head(ins2) == int64_t{10}) || (al_head(ins2) == int64_t{22})) &&
        (al_head(ins3) == int64_t{163}) &&
        al_equal(al_nth(int64_t{1}, ins3), r) &&
        al_equal(al_nth(int64_t{2}, ins3), r))) {
        return std::make_tuple(int64_t{-1}, "", false);
      } else if (al_equal(cc0, al_nth(int64_t{1}, ins1))) {
        return std::make_tuple(r, "ne", false);
      } else if (al_equal(cc0, xav_cc_neg(al_nth(int64_t{1}, ins1)))) {
        return std::make_tuple(r, "e", false);
      } else {
        return std::make_tuple(int64_t{-1}, "", false);
      }
    } else {
      return std::make_tuple(int64_t{-1}, "", false);
    }
  }
}

/// Identify a 64-bit fixnum-constant equality branch ending block `[s, e)` (xav-zero-guard-shape: `(28 r r)` proving
/// `r == 0`, `(10 r imm)` with `(imm & 7) == 0` proving `r == sign_ext(imm32)`, `(31 r imm)` leaving the written
/// `r == 0`, or a zero-extended setcc proving `r == 0`), followed by `(5|6 "e"|"ne" tgt)`. On that successor edge
/// (`z-blk`), `r` (and, for the `test` / `cmp` shapes only, every register proven equal to `r` via `eq0` and intra-block
/// copies; an `and` rewrites `r`, so a copy of its old value proves nothing) holds a valid tagged fixnum, returning
/// `(values z-blk mask)` (still subject to `xav-fx-vk-mask` R2-03 filtering).
[[nodiscard]] std::tuple<AlVal, AlVal> xav_zero_guard_edge(XaiInstVec imap, int64_t s, int64_t e, XaiStrIntMap l2b, int64_t fall_blk, auto eq0) {
  const auto i0 = al_fx_sub(e, int64_t{1});
  if ((i0 < al_fx_add(s, int64_t{1})) ||
    (!((al_head(al_at(imap, i0)) == int64_t{5}) || (al_head(al_at(imap, i0)) == int64_t{6})))) {
    return std::make_tuple(int64_t{-1}, int64_t{0});
  } else {
    const auto [r, cc, copies_p] = xav_zero_guard_shape(imap, s, i0);
    if ((r < int64_t{0}) || (r >= int64_t{16})) {
      return std::make_tuple(int64_t{-1}, int64_t{0});
    } else {
      const auto tgt = al_nth(int64_t{2}, al_at(imap, i0));
      const auto tk = xav_lbl_key(tgt);
      const auto z_blk = [&]() -> AlVal {
        if (al_equal(cc, "ne")) {
          if (al_truthy(xav_trap_label_p(tgt)) || (al_has(l2b, tk) && (!(al_get(l2b, tk) == fall_blk)))) {
            return fall_blk;
          } else {
            return int64_t{-1};
          }
        } else if (al_equal(cc, "e")) {
          if (al_has(l2b, tk) && (!(al_get(l2b, tk) == fall_blk))) {
            return al_get(l2b, tk);
          } else {
            return int64_t{-1};
          }
        } else {
          return int64_t{-1};
        }
      }();
      if (z_blk < int64_t{0}) {
        return std::make_tuple(int64_t{-1}, int64_t{0});
      } else if (!al_truthy(copies_p)) {
        return std::make_tuple(z_blk, xav_bitm(r));
      } else {
        const auto vids = xav_vid_sim_loop(
          imap,
          s,
          al_fx_sub(i0, int64_t{1}),
          xav_eq_to_vids(eq0, int64_t{0}, AlMap{}),
          int64_t{16}
        );
        const auto v1 = al_map_get_or(vids, r, r);
        return std::make_tuple(z_blk, xav_vid_match_mask_loop(vids, v1, v1, int64_t{0}, int64_t{0}));
      }
    }
  }
}

/// Identify a 64-bit signed immediate comparison `(10 r imm) (5|6 cc tgt)` ending block `[s, e)` whose proven
/// comparison strictly excludes `nil` (7) on one outgoing edge, returning `(values nn-blk r)` (`-1 -1` if none).
[[nodiscard]] std::tuple<int64_t, int64_t> xav_nonnil_guard_edge(XaiInstVec imap, int64_t s, int64_t e, XaiStrIntMap l2b, int64_t fall_blk) {
  const auto i0 = al_fx_sub(e, int64_t{1});
  if ((i0 < al_fx_add(s, int64_t{1})) ||
    (!((al_head(al_at(imap, i0)) == int64_t{5}) || (al_head(al_at(imap, i0)) == int64_t{6})))) {
    return std::make_tuple(int64_t{-1}, int64_t{-1});
  } else {
    const auto ins0 = al_at(imap, i0);
    const auto ins1 = al_at(imap, al_fx_sub(i0, int64_t{1}));
    const auto cc = al_nth(int64_t{1}, ins0);
    const auto tgt = al_nth(int64_t{2}, ins0);
    const auto r = [&]() -> AlVal {
      if ((al_head(ins1) == int64_t{10}) &&
        al_is_int(al_nth(int64_t{1}, ins1)) &&
        al_is_int(al_nth(int64_t{2}, ins1)) &&
        (!(al_is_f64(al_nth(int64_t{2}, ins1)))) &&
        al_truthy(xav_i32_ok_p(al_nth(int64_t{2}, ins1)))) {
        return al_nth(int64_t{1}, ins1);
      } else {
        return int64_t{-1};
      }
    }();
    if ((r < int64_t{0}) || (r >= int64_t{16})) {
      return std::make_tuple(int64_t{-1}, int64_t{-1});
    } else {
      const auto imm = al_nth(int64_t{2}, ins1);
      const auto tk = xav_lbl_key(tgt);
      const auto t_blk = al_if((al_has(l2b, tk) && (!(al_get(l2b, tk) == fall_blk))), [&]() { return al_get(l2b, tk); }, [&]() { return int64_t{-1}; });
      const auto f_blk = ((al_truthy(xav_trap_label_p(tgt)) || (t_blk >= int64_t{0})) ? fall_blk : int64_t{-1});
      const auto nn_blk = [&]() -> AlVal {
        if (al_equal(cc, "e")) {
          if (imm == int64_t{7}) {
            return f_blk;
          } else {
            return t_blk;
          }
        } else if (al_equal(cc, "ne")) {
          if (imm == int64_t{7}) {
            return t_blk;
          } else {
            return f_blk;
          }
        } else if (al_equal(cc, "l")) {
          if (imm > int64_t{7}) {
            return f_blk;
          } else {
            return t_blk;
          }
        } else if (al_equal(cc, "le")) {
          if (imm >= int64_t{7}) {
            return f_blk;
          } else {
            return t_blk;
          }
        } else if (al_equal(cc, "g")) {
          if (imm >= int64_t{7}) {
            return t_blk;
          } else {
            return f_blk;
          }
        } else if (al_equal(cc, "ge")) {
          if (imm > int64_t{7}) {
            return t_blk;
          } else {
            return f_blk;
          }
        } else {
          return int64_t{-1};
        }
      }();
      if (nn_blk < int64_t{0}) {
        return std::make_tuple(int64_t{-1}, int64_t{-1});
      } else {
        return std::make_tuple(nn_blk, r);
      }
    }
  }
}

/// True when `consts`/`sp-off` value `c` is a static- or heap-closure exact sink marker `[-281474976712023, -281474976711000]`.
[[nodiscard]] bool xav_a64_sclo_mark_p(int64_t c) {
  return ((c <= int64_t{-281474976711000LL}) && (c >= int64_t{-281474976712023LL}));
}

/// Byte length encoded by a bounded `xstr_*` tagged-base marker `[-281474993497215, -281474976720001]`, or -1.
[[nodiscard]] int64_t xav_a64_xstr_base_len(int64_t c) {
  if ((c <= int64_t{-281474976720001LL}) && (c >= int64_t{-281474993497215LL})) {
    return al_fx_sub(int64_t{-281474976720000LL}, c);
  } else {
    return int64_t{-1};
  }
}

/// Remaining readable payload bytes encoded by an `xstr_*` payload marker `[-281475011777215, -281474995000001]`, or -1.
[[nodiscard]] int64_t xav_a64_xstr_pay_rem(int64_t c) {
  if ((c <= int64_t{-281474995000001LL}) && (c >= int64_t{-281475011777215LL})) {
    return al_fx_sub(int64_t{-281474995000000LL}, c);
  } else {
    return int64_t{-1};
  }
}

/// True when `v` is a spillable closure, `xba_dfk_*`, or bounded `xstr_*` marker for `4000+off` frame slots.
[[nodiscard]] bool xav_a64_ro_mark_p(int64_t v) {
  return ((v == int64_t{-281474976710667LL}) ||
    xav_a64_sclo_mark_p(v) ||
    (xav_a64_xstr_base_len(v) > int64_t{0}) ||
    (xav_a64_xstr_pay_rem(v) > int64_t{0}));
}

/// Advance a bounded `xstr_*` base or payload marker `sc` across `(add-i d s k)` or `(add-i12 d s k12)`, returning the new
/// payload marker `-281474995000000 - rem` when `rem > 0`, else 0.
[[nodiscard]] int64_t xav_a64_xstr_step_add(AlSym op, std::vector<AlVal> ins, int64_t sc) {
  const auto delta = [&]() -> AlVal {
    if (al_eq(op, al_sym("add-i")) &&
      al_truthy(fixnump(xav_i3(ins))) &&
      (xav_i3(ins) >= int64_t{0})) {
      return xav_i3(ins);
    } else if (al_eq(op, al_sym("add-i12")) &&
      al_truthy(fixnump(xav_i3(ins))) &&
      (xav_i3(ins) >= int64_t{1})) {
      return al_fx_mul(int64_t{4096}, xav_i3(ins));
    } else {
      return int64_t{-1};
    }
  }();
  const auto blen = xav_a64_xstr_base_len(sc);
  const auto rem0 = xav_a64_xstr_pay_rem(sc);
  if (delta < int64_t{0}) {
    return int64_t{0};
  } else if ((blen > int64_t{0}) && (delta >= int64_t{14})) {
    const auto rem = al_fx_sub(blen, al_fx_sub(delta, int64_t{14}));
    if (rem > int64_t{0}) {
      return al_fx_sub(int64_t{-281474995000000LL}, rem);
    } else {
      return int64_t{0};
    }
  } else if (rem0 > int64_t{0}) {
    const auto rem = al_fx_sub(rem0, delta);
    if (rem > int64_t{0}) {
      return al_fx_sub(int64_t{-281474995000000LL}, rem);
    } else {
      return int64_t{0};
    }
  } else {
    return int64_t{0};
  }
}

/// True when load `ins` from base marker `bc` stays strictly within its proven read-only `xba_dfk_*` or `xstr_*` payload
/// using unsigned index upper-bound `ub0` (low 31 bits = `< ub`, bit 31 = arithmetic-derived flag, `0` = unknown).
[[nodiscard]] bool xav_a64_ro_load_bounded_p(std::vector<AlVal> ins, int64_t bc, int64_t ub0) {
  const auto op = al_head(ins);
  const auto ub = (ub0 & int64_t{2147483647});
  if (al_eq(op, al_sym("ldur-d")) || al_eq(op, al_sym("ldr-d"))) {
    const auto off = xav_i3(ins);
    const auto blen = xav_a64_xstr_base_len(bc);
    const auto rem = xav_a64_xstr_pay_rem(bc);
    return (al_truthy(fixnump(off)) &&
      (((off == int64_t{0}) && (bc == int64_t{-281474976710667LL})) ||
        ((blen > int64_t{0}) && (off >= int64_t{14}) && (al_fx_sub(off, int64_t{6}) <= blen)) ||
        ((rem > int64_t{0}) && (off >= int64_t{0}) && (al_fx_add(off, int64_t{8}) <= rem))));
  } else if (al_eq(op, al_sym("ldr-rd")) ||
    al_eq(op, al_sym("ldr-rb")) ||
    al_eq(op, al_sym("ldr-rx")) ||
    al_eq(op, al_sym("ldr-rw")) ||
    al_eq(op, al_sym("ldr-rh"))) {
    const auto rem = xav_a64_xstr_pay_rem(bc);
    const auto sh = xav_i4(ins);
    const auto w = [&]() -> AlVal {
      const auto xar_case_k = op;
      if (al_equal(xar_case_k, al_sym("ldr-rd")) || al_equal(xar_case_k, al_sym("ldr-rx"))) {
        return int64_t{8};
      } else if (al_equal(xar_case_k, al_sym("ldr-rw"))) {
        return int64_t{4};
      } else if (al_equal(xar_case_k, al_sym("ldr-rh"))) {
        return int64_t{2};
      } else {
        return int64_t{1};
      }
    }();
    return ((rem > int64_t{0}) &&
      (ub > int64_t{0}) &&
      al_truthy(fixnump(sh)) &&
      al_truthy([&]() -> AlVal {
        if (sh == int64_t{0}) {
          return (al_fx_add(al_fx_sub(ub, int64_t{1}), w) <= rem);
        } else if (sh == int64_t{1}) {
          return (al_fx_mul(ub, w) <= rem);
        } else {
          return nullptr;
        }
      }()));
  } else {
    return false;
  }
}

/// Main-pass bounded read-only literal check reading index upper bound from `(ubnds, um)`.
[[nodiscard]] bool xav_a64_ro_load_ok_p(std::vector<AlVal> ins, int64_t bc, XaiIntIntMap ubnds, int64_t um) {
  if (bc >= int64_t{-281474976710666LL}) {
    return false;
  } else {
    const auto op = al_head(ins);
    const auto ub = [&]() -> AlVal {
      if (al_eq(op, al_sym("ldr-rd")) ||
        al_eq(op, al_sym("ldr-rb")) ||
        al_eq(op, al_sym("ldr-rx")) ||
        al_eq(op, al_sym("ldr-rw")) ||
        al_eq(op, al_sym("ldr-rh"))) {
        const auto di = xav_i3(ins);
        if (al_truthy(fixnump(di)) &&
          (di >= int64_t{0}) &&
          (di < int64_t{31}) &&
          (!((um & xav_bit(di)) == int64_t{0}))) {
          return al_get(ubnds, di);
        } else {
          return int64_t{0};
        }
      } else {
        return int64_t{0};
      }
    }();
    return xav_a64_ro_load_bounded_p(ins, bc, ub);
  }
}

/// Summary-pass bounded read-only literal check reading base marker `300+b` and upper bound `500+di` from `sp-off`.
[[nodiscard]] bool xav_a64_ro_sa_load_ok_p(std::vector<AlVal> ins, auto sp_off) {
  if (al_is_null(sp_off)) {
    return false;
  } else {
    const auto op = al_head(ins);
    const auto b = xav_i2(ins);
    const auto bc = al_if(al_truthy(fixnump(b)), [&]() { return al_map_get_or(sp_off, al_fx_add(int64_t{300}, b), int64_t{0}); }, [&]() { return int64_t{0}; });
    if (bc >= int64_t{-281474976710666LL}) {
      return false;
    } else {
      const auto ub = [&]() -> AlVal {
        if (al_eq(op, al_sym("ldr-rd")) ||
          al_eq(op, al_sym("ldr-rb")) ||
          al_eq(op, al_sym("ldr-rx")) ||
          al_eq(op, al_sym("ldr-rw")) ||
          al_eq(op, al_sym("ldr-rh"))) {
          const auto di = xav_i3(ins);
          if (al_truthy(fixnump(di))) {
            return al_map_get_or(sp_off, al_fx_add(int64_t{500}, di), int64_t{0});
          } else {
            return int64_t{0};
          }
        } else {
          return int64_t{0};
        }
      }();
      return xav_a64_ro_load_bounded_p(ins, bc, ub);
    }
  }
}

/// Compute the exact strict unsigned upper bound (`> 0`, or `0` if unknown; bit 31 flags growing arithmetic-derived bounds
/// so loop merges widen immediately in 1 iteration) of `and-bm`, `ubfm`, `sbfm`, or `add-i` from source bound `sub0`.
[[nodiscard]] int64_t xav_a64_ubnd_alu_val(AlSym op, std::vector<AlVal> ins, int64_t sub0) {
  const auto sub = (sub0 & int64_t{2147483647});
  const auto hi = (sub0 & int64_t{2147483648LL});
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("and-bm"))) {
    const auto immr = xav_i3(ins);
    const auto imms = xav_i4(ins);
    if ((immr == int64_t{0}) && (imms >= int64_t{0}) && (imms <= int64_t{30})) {
      return al_shl(int64_t{1}, al_fx_add(imms, int64_t{1}));
    } else if ((immr > int64_t{0}) &&
      (immr < int64_t{64}) &&
      (imms >= int64_t{0}) &&
      (imms < immr) &&
      (al_fx_add(al_fx_sub(int64_t{64}, immr), al_fx_add(imms, int64_t{1})) <= int64_t{31})) {
      return al_fx_add(al_shl(al_fx_sub(al_shl(int64_t{1}, al_fx_add(imms, int64_t{1})), int64_t{1}), al_fx_sub(int64_t{64}, immr)), int64_t{1});
    } else if (sub > int64_t{0}) {
      return sub0;
    } else {
      return int64_t{0};
    }
  } else if (al_equal(xar_case_k, al_sym("ubfm"))) {
    const auto immr = xav_i3(ins);
    const auto imms = xav_i4(ins);
    if ((imms == int64_t{63}) && (immr >= int64_t{33})) {
      return al_shl(int64_t{1}, al_fx_sub(int64_t{64}, immr));
    } else if ((imms >= immr) && (al_fx_sub(imms, immr) <= int64_t{30})) {
      return al_shl(int64_t{1}, al_fx_add(al_fx_sub(imms, immr), int64_t{1}));
    } else if ((sub > int64_t{0}) &&
      (immr == al_fx_add(imms, int64_t{1})) &&
      (immr >= int64_t{34}) &&
      (immr <= int64_t{63})) {
      const auto sh = al_fx_sub(int64_t{64}, immr);
      const auto mx = al_fx_sub(sub, int64_t{1});
      if (mx <= al_shr(int64_t{2147483646}, sh)) {
        return (int64_t{2147483648LL} | al_fx_add(al_shl(mx, sh), int64_t{1}));
      } else {
        return int64_t{0};
      }
    } else {
      return int64_t{0};
    }
  } else if (al_equal(xar_case_k, al_sym("sbfm"))) {
    const auto immr = xav_i3(ins);
    const auto imms = xav_i4(ins);
    if ((sub > int64_t{0}) &&
      (imms == int64_t{63}) &&
      (immr >= int64_t{1}) &&
      (immr <= int64_t{31})) {
      return (hi | al_fx_add(al_shr(al_fx_sub(sub, int64_t{1}), immr), int64_t{1}));
    } else {
      return int64_t{0};
    }
  } else if (al_equal(xar_case_k, al_sym("add-i"))) {
    const auto k = xav_i3(ins);
    if ((sub > int64_t{0}) &&
      al_truthy(fixnump(k)) &&
      (k >= int64_t{0}) &&
      (k <= al_fx_sub(int64_t{2147483647}, sub))) {
      return (int64_t{2147483648LL} | al_fx_add(sub, k));
    } else {
      return int64_t{0};
    }
  } else {
    return int64_t{0};
  }
}

/// Merge two AArch64 `hp-pre` maps at a CFG join: keep identical register deltas (`0..30`) and intersect the 8-byte
/// alignment bitmask stored under key `100` via bitwise `and`.
[[nodiscard]] XaiIntIntMap xav_a64_hp_pre_merge(XaiIntIntMap a, XaiIntIntMap b) {
  if (al_eq(a, b)) {
    return a;
  } else if ((al_len(a) == int64_t{0}) || (al_len(b) == int64_t{0})) {
    return AlMap{};
  } else {
    const auto a8 = (al_map_get_or(a, int64_t{100}, int64_t{0}) & al_map_get_or(b, int64_t{100}, int64_t{0}));
    const auto m0 = al_map_fold([=](XaiIntIntMap acc, int64_t k, int64_t v) -> XaiIntIntMap {
      if ((k < int64_t{31}) && al_has(b, k) && (v == al_get(b, k))) {
        return al_put(acc, k, v);
      } else {
        return acc;
      }
    }, AlMap{}, a);
    if (a8 == int64_t{0}) {
      return m0;
    } else {
      return al_put(m0, int64_t{100}, a8);
    }
  }
}

/// Advance AArch64 `hp-pre` (`0..30 -> positive 8-byte-aligned delta above x27`, or `-1` for a dynamic bump proven
/// non-negative, non-wrapping `<= 1 GiB` via `ubnds` and 8-byte aligned via key `100`); clears on any `x27`/`x26` write.
[[nodiscard]] XaiIntIntMap xav_a64_hp_pre_step(std::vector<AlVal> ins, XaiIntIntMap hp_pre, XaiIntIntMap consts, XaiIntIntMap ubnds, int64_t um, int64_t wmask) {
  if (!((wmask & (xav_bit(int64_t{27}) | xav_bit(int64_t{26}))) == int64_t{0})) {
    return AlMap{};
  } else {
    const auto op = al_head(ins);
    const auto hp0 = [&]() -> AlVal {
      if (al_len(hp_pre) == int64_t{0}) {
        return hp_pre;
      } else {
        return al_map_fold([=](XaiIntIntMap acc, int64_t k, [[maybe_unused]] auto _v) -> XaiIntIntMap {
          if ((k < int64_t{31}) && (!((wmask & xav_bit(k)) == int64_t{0}))) {
            return al_del(acc, k);
          } else {
            return acc;
          }
        }, hp_pre, hp_pre);
      }
    }();
    const auto a8_in = al_map_get_or(hp_pre, int64_t{100}, int64_t{0});
    const auto a8_0 = (a8_in & (wmask ^ int64_t{2147483647}));
    const auto rd = al_if((al_is_pair(al_tail(ins)) && al_truthy(fixnump(xav_i1(ins)))), [&]() { return xav_i1(ins); }, [&]() { return int64_t{-1}; });
    const auto a8_gen = [&]() -> AlVal {
      if ((rd < int64_t{0}) || (rd >= int64_t{31})) {
        return int64_t{0};
      } else if (al_eq(op, al_sym("and-bm")) &&
        al_equal(xav_i3(ins), int64_t{61}) &&
        al_equal(xav_i4(ins), int64_t{60})) {
        return xav_bit(rd);
      } else if (al_eq(op, al_sym("ubfm")) &&
        al_truthy(fixnump(xav_i3(ins))) &&
        al_truthy(fixnump(xav_i4(ins))) &&
        (xav_i3(ins) >= int64_t{1}) &&
        (xav_i3(ins) <= int64_t{61}) &&
        (xav_i4(ins) >= int64_t{0}) &&
        (xav_i4(ins) < xav_i3(ins))) {
        return xav_bit(rd);
      } else if (al_eq(op, al_sym("mov-rr")) &&
        al_truthy(fixnump(xav_i2(ins))) &&
        (xav_i2(ins) < int64_t{31}) &&
        (!((a8_in & xav_bit(xav_i2(ins))) == int64_t{0}))) {
        return xav_bit(rd);
      } else if ((al_eq(op, al_sym("add-i")) || al_eq(op, al_sym("sub-i"))) &&
        al_truthy(fixnump(xav_i2(ins))) &&
        (xav_i2(ins) < int64_t{31}) &&
        (!((a8_in & xav_bit(xav_i2(ins))) == int64_t{0})) &&
        ((xav_i3(ins) & int64_t{7}) == int64_t{0})) {
        return xav_bit(rd);
      } else if ((al_eq(op, al_sym("add-i12")) || al_eq(op, al_sym("sub-i12"))) &&
        al_truthy(fixnump(xav_i2(ins))) &&
        (xav_i2(ins) < int64_t{31}) &&
        (!((a8_in & xav_bit(xav_i2(ins))) == int64_t{0}))) {
        return xav_bit(rd);
      } else {
        return int64_t{0};
      }
    }();
    const auto a8_1 = (a8_0 | a8_gen);
    const auto hp1 = [&]() -> AlVal {
      if (!(a8_1 == int64_t{0})) {
        return al_put(hp0, int64_t{100}, a8_1);
      } else if (al_has(hp0, int64_t{100})) {
        return al_del(hp0, int64_t{100});
      } else {
        return hp0;
      }
    }();
    if ((rd < int64_t{0}) || (rd >= int64_t{31})) {
      return hp1;
    } else if ((al_eq(op, al_sym("add-i")) || al_eq(op, al_sym("add-i12"))) &&
      (xav_i2(ins) == int64_t{27})) {
      const auto d = al_if(al_eq(op, al_sym("add-i12")), [&]() { return al_fx_mul(xav_i3(ins), int64_t{4096}); }, [&]() { return xav_i3(ins); });
      if ((d > int64_t{0}) && ((d & int64_t{7}) == int64_t{0}) && (d <= int64_t{1073741824})) {
        return al_put(hp1, rd, d);
      } else {
        return hp1;
      }
    } else if ((al_eq(op, al_sym("add-i")) || al_eq(op, al_sym("add-i12"))) &&
      (xav_i2(ins) < int64_t{31}) &&
      al_has(hp_pre, xav_i2(ins))) {
      const auto b = al_get(hp_pre, xav_i2(ins));
      const auto d = al_if(al_eq(op, al_sym("add-i12")), [&]() { return al_fx_mul(xav_i3(ins), int64_t{4096}); }, [&]() { return xav_i3(ins); });
      if ((b > int64_t{0}) &&
        ((b & int64_t{7}) == int64_t{0}) &&
        (d > int64_t{0}) &&
        ((d & int64_t{7}) == int64_t{0}) &&
        (al_fx_add(b, d) <= int64_t{1073741824})) {
        return al_put(hp1, rd, al_fx_add(b, d));
      } else {
        return hp1;
      }
    } else if ((al_eq(op, al_sym("add-r")) || al_eq(op, al_sym("add-ext"))) &&
      (xav_i2(ins) == int64_t{27})) {
      const auto rm = xav_i3(ins);
      if (al_has(consts, rm)) {
        const auto c = al_get(consts, rm);
        if ((c > int64_t{0}) && (c <= int64_t{1073741824}) && ((c & int64_t{7}) == int64_t{0})) {
          return al_put(hp1, rd, c);
        } else {
          return hp1;
        }
      } else if ((rm < int64_t{31}) &&
        (!((um & xav_bit(rm)) == int64_t{0})) &&
        (!((a8_in & xav_bit(rm)) == int64_t{0})) &&
        al_truthy([&]() -> AlVal {
          const auto u = (al_get(ubnds, rm) & int64_t{2147483647});
          return ((u > int64_t{0}) && (u <= int64_t{1073741824}));
        }())) {
        return al_put(hp1, rd, int64_t{-1});
      } else {
        return hp1;
      }
    } else {
      return hp1;
    }
  }
}

/// Drop tracked `cset` unsigned-bound keys `5000+d` from `consts` when `wmask` writes `d` or source `r` (O(1) skip via `5030`).
[[nodiscard]] XaiIntIntMap xav_a64_consts_inval_cset(XaiIntIntMap consts, int64_t wmask) {
  if ((wmask == int64_t{0}) || (!(al_has(consts, int64_t{5030})))) {
    return consts;
  } else {
    const auto c1 = al_map_fold([=](XaiIntIntMap m, int64_t k, int64_t v) -> XaiIntIntMap {
      if ((k >= int64_t{5000}) &&
        (k < int64_t{5030}) &&
        (!((wmask & (xav_bit(al_fx_sub(k, int64_t{5000})) | xav_bit((al_shr(v, int64_t{12}) & int64_t{31})))) == int64_t{0}))) {
        return al_del(m, k);
      } else {
        return m;
      }
    }, consts, consts);
    if (al_truthy(al_map_fold([=](bool a, int64_t k, [[maybe_unused]] auto _v) -> bool {
      return (a || ((k >= int64_t{5000}) && (k < int64_t{5030})));
    }, nullptr, c1))) {
      return c1;
    } else {
      return al_del(c1, int64_t{5030});
    }
  }
}

/// Extract `(data NAME kind payload)` byte lengths and `(func NAME ...)` forms from AIR-L module `lmod`.
// local
[[nodiscard]] std::tuple<XaiStrIntMap, AlMap> xav_a64_lmod_data_fns(std::vector<AlVal> items, XaiStrIntMap dmap, AlMap fmap) {
  if (al_list_empty(items)) {
    return std::make_tuple(dmap, fmap);
  } else {
    const auto it = al_head(items);
    const auto h = al_if(al_is_pair(it), [&]() { return xav_air_id(al_head(it)); }, [&]() { return ""; });
    if (al_equal(h, "data") && (xav_list_len(it) >= int64_t{4})) {
      const auto dn = xav_air_id(al_nth(int64_t{1}, it));
      const auto dk = xav_air_id(al_nth(int64_t{2}, it));
      const auto p = al_nth(int64_t{3}, it);
      const auto bl = [&]() -> AlVal {
        if (al_equal(dk, "string") || al_equal(dk, "bytes")) {
          if (al_is_str(p)) {
            return al_len(p);
          } else if (al_is_vec(p)) {
            return al_len(p);
          } else if (al_is_pair(p)) {
            return xav_list_len(p);
          } else {
            return int64_t{-1};
          }
        } else {
          return int64_t{-1};
        }
      }();
      return xav_a64_lmod_data_fns(
        al_tail(items),
        al_if((bl >= int64_t{0}), [&]() { return al_put(dmap, dn, bl); }, [&]() { return dmap; }),
        fmap
      );
    } else if (al_equal(h, "func") && al_is_pair(al_tail(it))) {
      return xav_a64_lmod_data_fns(
        al_tail(items),
        dmap,
        al_put(fmap, xav_air_id(al_nth(int64_t{1}, it)), it)
      );
    } else {
      return xav_a64_lmod_data_fns(al_tail(items), dmap, fmap);
    }
  }
}

/// Extract `(data DNAME)` name from an AIR-L `(= _ (h.const/l.const (data DNAME)) ...)` form, or "".
// local
[[nodiscard]] std::string xav_a64_air_const_data_nm(auto ains) {
  if (al_is_pair(ains) &&
    al_equal(xav_air_id(al_head(ains)), "=") &&
    al_is_pair(al_tail(al_tail(ains)))) {
    const auto rhs = al_nth(int64_t{2}, ains);
    if (al_is_pair(rhs) &&
      (al_equal(xav_air_id(al_head(rhs)), "h.const") ||
        al_equal(xav_air_id(al_head(rhs)), "l.const")) &&
      al_is_pair(al_tail(rhs)) &&
      al_is_pair(al_nth(int64_t{1}, rhs)) &&
      al_equal(xav_air_id(al_head(al_nth(int64_t{1}, rhs))), "data") &&
      al_is_pair(al_tail(al_nth(int64_t{1}, rhs)))) {
      return xav_air_id(al_nth(int64_t{1}, al_nth(int64_t{1}, rhs)));
    } else {
      return "";
    }
  } else {
    return "";
  }
}

/// Build a vector of per-block instruction vectors for raw AIR-L `(func ...)` form `afn`.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_air_fn_bvecs(auto afn) {
  const auto b0 = al_if((al_is_pair(afn) && (xav_list_len(afn) >= int64_t{5})), [&]() { return al_tail(al_tail(al_tail(al_tail(al_tail(afn))))); }, [&]() { return nullptr; });
  const auto blks = [&]() -> AlVal {
    if (al_is_pair(b0) &&
      al_is_pair(al_head(b0)) &&
      al_equal(xav_air_id(al_head(al_head(b0))), "attrs")) {
      return al_tail(b0);
    } else {
      return b0;
    }
  }();
  return al_vec_from_list(al_reverse(xav_list_fold(
    [=](std::vector<AlVal> acc, auto bf) -> std::vector<AlVal> {
      if (al_is_pair(bf) &&
        al_equal(xav_air_id(al_head(bf)), "block") &&
        (xav_list_len(bf) >= int64_t{3})) {
        const auto i0 = al_tail(al_tail(al_tail(bf)));
        const auto is = [&]() -> AlVal {
          if (al_is_pair(i0) &&
            al_is_pair(al_head(i0)) &&
            al_equal(xav_air_id(al_head(al_head(i0))), "attrs")) {
            return al_tail(i0);
          } else {
            return i0;
          }
        }();
        return al_cons(al_vec_from_list(is), acc);
      } else {
        return acc;
      }
    },
    nullptr,
    blks
  )));
}

/// Locate the `(bid aidx path lo hi)` entry in `entries` covering MIR index `idx`, returning `(cons bid aidx)` or nil.
// local
[[nodiscard]] AlVal xav_a64_imap_find(std::vector<AlVal> entries, int64_t idx) {
  if (al_list_empty(entries)) {
    return nullptr;
  } else {
    const auto e = al_head(entries);
    if (al_is_pair(e) &&
      (xav_list_len(e) >= int64_t{5}) &&
      al_truthy(fixnump(al_nth(int64_t{3}, e))) &&
      al_truthy(fixnump(al_nth(int64_t{4}, e))) &&
      (al_nth(int64_t{3}, e) <= idx) &&
      (idx < al_nth(int64_t{4}, e))) {
      return al_cons(al_nth(int64_t{0}, e), al_nth(int64_t{1}, e));
    } else {
      return xav_a64_imap_find(al_tail(entries), idx);
    }
  }
}

/// Scan MIR `insts` of one `ro-set` function, binding each `(adr-lbl-add _ "xstr_*" 2)` via `imap` + AIR `bvecs` to its
/// exact `(data ...)` byte length in `xlens` (recording `-1` on any missing or conflicting length to fail closed).
// local
[[nodiscard]] XaiStrIntMap xav_a64_scan_xstr_fn(std::vector<AlVal> insts, int64_t idx, std::vector<AlVal> entries, std::vector<AlVal> bvecs, XaiStrIntMap dmap, XaiStrIntMap xlens) {
  if (al_list_empty(insts)) {
    return xlens;
  } else {
    const auto ins = al_head(insts);
    if (al_is_pair(ins) &&
      al_eq(al_head(ins), al_sym("adr-lbl-add")) &&
      al_equal(xav_i3(ins), int64_t{2}) &&
      al_is_str(xav_i2(ins)) &&
      al_truthy(xav_amir_user_ns_p(xav_i2(ins), "xstr_"))) {
      const auto lbl = xav_i2(ins);
      const auto loc = xav_a64_imap_find(entries, idx);
      const auto bl = [&]() -> AlVal {
        if (al_is_pair(loc) &&
          al_truthy(fixnump(al_head(loc))) &&
          al_truthy(fixnump(al_tail(loc))) &&
          (al_head(loc) >= int64_t{0}) &&
          (al_head(loc) < al_len(bvecs))) {
          const auto iv = al_at(bvecs, al_head(loc));
          if ((al_tail(loc) >= int64_t{0}) && (al_tail(loc) < al_len(iv))) {
            const auto dn = xav_a64_air_const_data_nm(al_at(iv, al_tail(loc)));
            if (al_equal(dn, "")) {
              return int64_t{-1};
            } else {
              return al_map_get_or(dmap, dn, int64_t{-1});
            }
          } else {
            return int64_t{-1};
          }
        } else {
          return int64_t{-1};
        }
      }();
      const auto nv = [&]() -> AlVal {
        if (bl < int64_t{0}) {
          return int64_t{-1};
        } else if (al_has(xlens, lbl)) {
          if (al_get(xlens, lbl) == bl) {
            return bl;
          } else {
            return int64_t{-1};
          }
        } else {
          return bl;
        }
      }();
      return xav_a64_scan_xstr_fn(
        al_tail(insts),
        al_fx_add(idx, int64_t{1}),
        entries,
        bvecs,
        dmap,
        al_put(xlens, lbl, nv)
      );
    } else {
      return xav_a64_scan_xstr_fn(
        al_tail(insts),
        al_fx_add(idx, int64_t{1}),
        entries,
        bvecs,
        dmap,
        xlens
      );
    }
  }
}

/// True when MIR instruction list `insts` contains any `(adr-lbl-add _ "xstr_*" 2)`.
// local
[[nodiscard]] bool xav_a64_insts_has_xstr_p(std::vector<AlVal> insts, int64_t fl) {
  if (!(fl == int64_t{0})) {
    return true;
  } else if (al_list_empty(insts)) {
    return false;
  } else {
    const auto ins = al_head(insts);
    const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return nullptr; });
    const auto f1 = [&]() -> AlVal {
      if (al_eq(op, al_sym("adr-lbl-add")) &&
        al_equal(xav_i3(ins), int64_t{2}) &&
        al_is_str(xav_i2(ins)) &&
        al_truthy(xav_amir_user_ns_p(xav_i2(ins), "xstr_"))) {
        return int64_t{1};
      } else {
        return fl;
      }
    }();
    return xav_a64_insts_has_xstr_p(al_tail(insts), f1);
  }
}

/// Walk `mir-fns`, populating `xstr_* -> byte_len` from `-v2` `imap` + `lmod` `(data ...)`.
// local
[[nodiscard]] XaiStrIntMap xav_a64_xstr_lens_loop(std::vector<AlVal> fents, XaiStrSet ro_set, XaiStrIntMap dmap, AlMap fmap, XaiStrIntMap xlens) {
  if (al_list_empty(fents)) {
    return xlens;
  } else {
    const auto fe = al_head(fents);
    const auto nm = al_if((al_is_pair(fe) && al_is_str(al_nth(int64_t{0}, fe))), [&]() { return al_nth(int64_t{0}, fe); }, [&]() { return ""; });
    if (al_equal(nm, "") ||
      (!(xav_list_len(fe) == int64_t{7})) ||
      (!(al_is_pair(al_nth(int64_t{4}, fe)))) ||
      (!(xav_a64_insts_has_xstr_p(al_nth(int64_t{4}, fe), int64_t{0})))) {
      return xav_a64_xstr_lens_loop(al_tail(fents), ro_set, dmap, fmap, xlens);
    } else {
      const auto ev = al_nth(int64_t{6}, fe);
      const auto sec = [&]() -> AlVal {
        if (al_is_pair(ev) && al_is_pair(al_tail(ev)) && al_is_pair(al_tail(al_tail(ev)))) {
          return xav_list_fold(
            [=](AlVal acc, auto x) -> AlVal {
              if (al_is_null(acc) && al_is_pair(x) && al_equal(xav_air_id(al_head(x)), "csp-v1")) {
                return x;
              } else {
                return acc;
              }
            },
            nullptr,
            al_tail(al_tail(ev))
          );
        } else {
          return nullptr;
        }
      }();
      const auto im = al_if((al_is_pair(sec) && (xav_list_len(sec) >= int64_t{4})), [&]() { return al_nth(int64_t{3}, sec); }, [&]() { return nullptr; });
      const auto fnf = al_if((al_is_pair(im) && al_is_pair(al_tail(im))), [&]() { return al_nth(int64_t{1}, im); }, [&]() { return nullptr; });
      const auto afn = al_if((al_is_pair(fnf) && al_equal(xav_air_id(al_head(fnf)), "fn") && al_is_pair(al_tail(fnf))), [&]() { return al_map_get_or(fmap, xav_air_id(al_nth(int64_t{1}, fnf)), nullptr); }, [&]() { return nullptr; });
      if (al_is_null(afn)) {
        return xav_a64_xstr_lens_loop(al_tail(fents), ro_set, dmap, fmap, xlens);
      } else {
        return xav_a64_xstr_lens_loop(
          al_tail(fents),
          ro_set,
          dmap,
          fmap,
          xav_a64_scan_xstr_fn(
            al_nth(int64_t{4}, fe),
            int64_t{0},
            al_tail(al_tail(im)),
            xav_a64_air_fn_bvecs(afn),
            dmap,
            xlens
          )
        );
      }
    }
  }
}

/// Build `xstr_* -> byte_len` map from AIR-L module `lmod` and `-v2` `imap` evidence (empty map when `lmod` is absent,
/// so literal exemptions fail closed without AIR data).
[[nodiscard]] XaiStrIntMap xav_a64_build_xstr_lens(std::vector<AlVal> mir_fns, auto lmod, XaiStrSet ro_set) {
  if (al_is_null(lmod) || (!al_is_pair(lmod)) || (!al_is_pair(al_tail(lmod)))) {
    return AlMap{};
  } else {
    const auto [dmap, fmap] = xav_a64_lmod_data_fns(al_tail(al_tail(lmod)), AlMap{}, {});
    if (al_len(dmap) == int64_t{0}) {
      return AlMap{};
    } else {
      return xav_a64_xstr_lens_loop(mir_fns, ro_set, dmap, fmap, AlMap{});
    }
  }
}

/// True when every element of vector `v[i..n)` is a fixnum (`fixnump`).
// local
[[nodiscard]] bool xav_a64_fixvec_elems_ok_p(std::vector<AlVal> v, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else if (!(al_truthy(fixnump(al_at(v, i))))) {
    return false;
  } else {
    return xav_a64_fixvec_elems_ok_p(v, al_fx_add(i, int64_t{1}), n);
  }
}

/// Collect `(values fixvec-data-names air-fn-map)` from verified AIR-L module items `xs`.
// local
[[nodiscard]] std::tuple<XaiStrSet, AlMap> xav_a64_lmod_fixvecs(auto xs, XaiStrSet fv, AlMap fmap) {
  if (!al_is_pair(xs)) {
    return std::make_tuple(fv, fmap);
  } else {
    const auto it = al_head(xs);
    if (al_is_pair(it)) {
      const auto tag = xav_air_id(al_head(it));
      if (al_equal(tag, "data") &&
        (xav_list_len(it) >= int64_t{4}) &&
        al_equal(xav_air_id(al_nth(int64_t{2}, it)), "vec") &&
        al_is_vec(al_nth(int64_t{3}, it)) &&
        xav_a64_fixvec_elems_ok_p(
          al_nth(int64_t{3}, it),
          int64_t{0},
          al_len(al_nth(int64_t{3}, it))
        )) {
        return xav_a64_lmod_fixvecs(
          al_tail(xs),
          al_put(fv, xav_air_id(al_nth(int64_t{1}, it)), true),
          fmap
        );
      } else if (al_equal(tag, "func") && (xav_list_len(it) >= int64_t{5})) {
        return xav_a64_lmod_fixvecs(
          al_tail(xs),
          fv,
          al_put(fmap, xav_air_id(al_nth(int64_t{1}, it)), it)
        );
      } else {
        return xav_a64_lmod_fixvecs(al_tail(xs), fv, fmap);
      }
    } else {
      return xav_a64_lmod_fixvecs(al_tail(xs), fv, fmap);
    }
  }
}

/// True when `insts` contains any `(adr-ldr-x _ "xq_*")` literal load.
// local
[[nodiscard]] bool xav_a64_insts_has_xq_p(std::vector<AlVal> insts) {
  if (al_list_empty(insts)) {
    return false;
  } else if (al_is_pair(al_head(insts)) &&
    al_eq(al_head(al_head(insts)), al_sym("adr-ldr-x")) &&
    al_is_str(xav_i2(al_head(insts))) &&
    al_truthy(xav_amir_user_ns_p(xav_i2(al_head(insts)), "xq_"))) {
    return true;
  } else {
    return xav_a64_insts_has_xq_p(al_tail(insts));
  }
}

/// Scan `insts` of one MIR function, recording `256` for `"xq_*"` labels proven all-fixnum constant vectors via `imap`
/// (`-1` on any missing/non-fixvec use to fail closed).
// local
[[nodiscard]] XaiStrIntMap xav_a64_scan_fxv_fn(std::vector<AlVal> insts, int64_t idx, std::vector<AlVal> entries, std::vector<AlVal> bvecs, XaiStrSet fv, XaiStrIntMap acc) {
  if (al_list_empty(insts)) {
    return acc;
  } else {
    const auto ins = al_head(insts);
    if (al_is_pair(ins) &&
      al_eq(al_head(ins), al_sym("adr-ldr-x")) &&
      al_is_str(xav_i2(ins)) &&
      al_truthy(xav_amir_user_ns_p(xav_i2(ins), "xq_"))) {
      const auto lbl = xav_i2(ins);
      const auto loc = xav_a64_imap_find(entries, idx);
      const auto ok = al_and(
        al_is_pair(loc),
        [&]() -> AlVal {
          return al_and(
            fixnump(al_head(loc)),
            [&]() -> AlVal {
              return al_and(
                fixnump(al_tail(loc)),
                [&]() -> AlVal {
                  return al_and(
                    (al_head(loc) >= int64_t{0}),
                    [&]() -> AlVal {
                      return al_and(
                        (al_head(loc) < al_len(bvecs)),
                        [&]() -> AlVal {
                          return [&]() -> AlVal {
                            const auto iv = al_at(bvecs, al_head(loc));
                            return al_and(
                              (al_tail(loc) >= int64_t{0}),
                              [&]() -> AlVal {
                                return al_and(
                                  (al_tail(loc) < al_len(iv)),
                                  [&]() -> AlVal {
                                    return [&]() -> AlVal {
                                      const auto dn = xav_a64_air_const_data_nm(al_at(iv, al_tail(loc)));
                                      return ((!(al_equal(dn, ""))) && al_has(fv, dn));
                                    }();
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
        }
      );
      const auto nv = [&]() -> AlVal {
        if (!al_truthy(ok)) {
          return int64_t{-1};
        } else if (al_has(acc, lbl)) {
          if (al_get(acc, lbl) == int64_t{256}) {
            return int64_t{256};
          } else {
            return int64_t{-1};
          }
        } else {
          return int64_t{256};
        }
      }();
      return xav_a64_scan_fxv_fn(
        al_tail(insts),
        al_fx_add(idx, int64_t{1}),
        entries,
        bvecs,
        fv,
        al_put(acc, lbl, nv)
      );
    } else {
      return xav_a64_scan_fxv_fn(al_tail(insts), al_fx_add(idx, int64_t{1}), entries, bvecs, fv, acc);
    }
  }
}

/// Walk `fents` collecting all-fixnum `"xq_*"` quote labels from `-v2` `imap` + `lmod` `(data ... vec #(...))`.
// local
[[nodiscard]] XaiStrIntMap xav_a64_fxv_loop(std::vector<AlVal> fents, XaiStrSet fv, AlMap fmap, XaiStrIntMap acc) {
  if (al_list_empty(fents)) {
    return acc;
  } else {
    const auto fe = al_head(fents);
    if ((!al_is_pair(fe)) ||
      (!(xav_list_len(fe) == int64_t{7})) ||
      (!(al_is_pair(al_nth(int64_t{4}, fe)))) ||
      (!(xav_a64_insts_has_xq_p(al_nth(int64_t{4}, fe))))) {
      return xav_a64_fxv_loop(al_tail(fents), fv, fmap, acc);
    } else {
      const auto ev = al_nth(int64_t{6}, fe);
      const auto sec = [&]() -> AlVal {
        if (al_is_pair(ev) && al_is_pair(al_tail(ev)) && al_is_pair(al_tail(al_tail(ev)))) {
          return xav_list_fold(
            [=](AlVal a, auto x) -> AlVal {
              if (al_is_null(a) && al_is_pair(x) && al_equal(xav_air_id(al_head(x)), "csp-v1")) {
                return x;
              } else {
                return a;
              }
            },
            nullptr,
            al_tail(al_tail(ev))
          );
        } else {
          return nullptr;
        }
      }();
      const auto im = al_if((al_is_pair(sec) && (xav_list_len(sec) >= int64_t{4})), [&]() { return al_nth(int64_t{3}, sec); }, [&]() { return nullptr; });
      const auto fnf = al_if((al_is_pair(im) && al_is_pair(al_tail(im))), [&]() { return al_nth(int64_t{1}, im); }, [&]() { return nullptr; });
      const auto afn = al_if((al_is_pair(fnf) && al_equal(xav_air_id(al_head(fnf)), "fn") && al_is_pair(al_tail(fnf))), [&]() { return al_map_get_or(fmap, xav_air_id(al_nth(int64_t{1}, fnf)), nullptr); }, [&]() { return nullptr; });
      if (al_is_null(afn)) {
        return xav_a64_fxv_loop(al_tail(fents), fv, fmap, acc);
      } else {
        return xav_a64_fxv_loop(
          al_tail(fents),
          fv,
          fmap,
          xav_a64_scan_fxv_fn(
            al_nth(int64_t{4}, fe),
            int64_t{0},
            al_tail(al_tail(im)),
            xav_a64_air_fn_bvecs(afn),
            fv,
            acc
          )
        );
      }
    }
  }
}

/// Merge verified all-fixnum quote vector labels (bit 8 = `256`) into `lf` from `lmod` + `-v2` `imap` (no-op without `lmod`).
[[nodiscard]] XaiStrIntMap xav_a64_gc_add_fixvecs(std::vector<AlVal> mir_fns, auto lmod, XaiStrIntMap lf) {
  if (al_is_null(lmod) || (!al_is_pair(lmod)) || (!al_is_pair(al_tail(lmod)))) {
    return lf;
  } else {
    const auto [fv, fmap] = xav_a64_lmod_fixvecs(al_tail(al_tail(lmod)), AlMap{}, {});
    if (al_len(fv) == int64_t{0}) {
      return lf;
    } else {
      const auto found = xav_a64_fxv_loop(mir_fns, fv, fmap, AlMap{});
      return al_map_fold([=](XaiStrIntMap m, std::string k, int64_t v) -> XaiStrIntMap {
        if (v == int64_t{256}) {
          return al_put(m, k, (al_map_get_or(m, k, int64_t{0}) | int64_t{256}));
        } else {
          return m;
        }
      }, lf, found);
    }
  }
}

/// Update `sp-off` summary upper bounds `500+d` and `cset` flag-bound `5000` for an `is-ro` function, reading source
/// bounds from pre-write `old-so` and writing into post-delete `new-so`.
[[nodiscard]] AlVal xav_a64_sa_step_ro_ubnd(AlSym op, std::vector<AlVal> ins, std::vector<AlVal> imap, int64_t i, auto old_so, auto new_so) {
  const auto d = al_if((al_is_pair(al_tail(ins)) && al_truthy(fixnump(xav_i1(ins)))), [&]() { return xav_i1(ins); }, [&]() { return int64_t{-1}; });
  if ((d < int64_t{0}) || (d >= int64_t{30})) {
    return new_so;
  } else {
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("movz"))) {
      if (al_equal(xav_i3(ins), int64_t{0})) {
        return al_put(al_if(al_is_null(new_so), [&]() { return AlMap{}; }, [&]() { return new_so; }), al_fx_add(int64_t{500}, d), al_fx_add(xav_i2(ins), int64_t{1}));
      } else {
        return new_so;
      }
    } else if (al_equal(xar_case_k, al_sym("mov-rr"))) {
      const auto sr = xav_i2(ins);
      if ((!al_is_null(old_so)) &&
        al_truthy(fixnump(sr)) &&
        (sr >= int64_t{0}) &&
        (sr < int64_t{30}) &&
        al_has(old_so, al_fx_add(int64_t{500}, sr))) {
        return al_put(al_if(al_is_null(new_so), [&]() { return AlMap{}; }, [&]() { return new_so; }), al_fx_add(int64_t{500}, d), al_get(old_so, al_fx_add(int64_t{500}, sr)));
      } else {
        return new_so;
      }
    } else if (al_equal(xar_case_k, al_sym("and-bm")) || al_equal(xar_case_k, al_sym("ubfm")) || al_equal(xar_case_k, al_sym("sbfm")) || al_equal(xar_case_k, al_sym("add-i"))) {
      const auto sr = xav_i2(ins);
      const auto sub = [&]() -> AlVal {
        if ((!al_is_null(old_so)) &&
          al_truthy(fixnump(sr)) &&
          (sr >= int64_t{0}) &&
          (sr < int64_t{30})) {
          return al_map_get_or(old_so, al_fx_add(int64_t{500}, sr), int64_t{0});
        } else {
          return int64_t{0};
        }
      }();
      const auto ub = xav_a64_ubnd_alu_val(op, ins, sub);
      if (ub > int64_t{0}) {
        return al_put(al_if(al_is_null(new_so), [&]() { return AlMap{}; }, [&]() { return new_so; }), al_fx_add(int64_t{500}, d), ub);
      } else {
        return new_so;
      }
    } else if (al_equal(xar_case_k, al_sym("ldr-b")) || al_equal(xar_case_k, al_sym("ldur-b")) || al_equal(xar_case_k, al_sym("ldr-rb"))) {
      return al_put(al_if(al_is_null(new_so), [&]() { return AlMap{}; }, [&]() { return new_so; }), al_fx_add(int64_t{500}, d), int64_t{256});
    } else if (al_equal(xar_case_k, al_sym("ldr-h")) || al_equal(xar_case_k, al_sym("ldur-h")) || al_equal(xar_case_k, al_sym("ldr-rh"))) {
      return al_put(al_if(al_is_null(new_so), [&]() { return AlMap{}; }, [&]() { return new_so; }), al_fx_add(int64_t{500}, d), int64_t{65536});
    } else if (al_equal(xar_case_k, al_sym("cset"))) {
      const auto s1 = al_put(al_if(al_is_null(new_so), [&]() { return AlMap{}; }, [&]() { return new_so; }), al_fx_add(int64_t{500}, d), int64_t{2});
      const auto cc = xav_i2(ins);
      if ((al_equal(cc, "cc") || al_equal(cc, "lo") || al_equal(cc, "b")) && (i > int64_t{0})) {
        const auto p1 = al_at(imap, al_fx_sub(i, int64_t{1}));
        if (al_eq(al_head(p1), al_sym("cmp-i")) &&
          al_truthy(fixnump(xav_i1(p1))) &&
          (xav_i1(p1) >= int64_t{0}) &&
          (xav_i1(p1) < int64_t{30}) &&
          (!(xav_i1(p1) == d)) &&
          al_truthy(fixnump(xav_i2(p1))) &&
          (xav_i2(p1) >= int64_t{1}) &&
          (xav_i2(p1) < int64_t{4096})) {
          return al_put(al_put(s1, al_fx_add(int64_t{5000}, d), (al_shl(xav_i1(p1), int64_t{12}) | xav_i2(p1))), int64_t{5030}, int64_t{1});
        } else {
          return s1;
        }
      } else {
        return s1;
      }
    } else {
      return new_so;
    }
  }
}

/// Refine `sp-off[500+r]` upper bound on the outgoing edge of `bcond` (including `(add-i t r c) (cmp-i t k)` when `r`
/// already has a non-wrapping bound) or `cbz` (via `5000+d`) for an `is-ro` summary function.
[[nodiscard]] std::vector<AlVal> xav_a64_sa_refine_ro_ubnd(std::vector<AlVal> sv, std::vector<AlVal> imap, int64_t s, int64_t i0, bool taken) {
  const auto ins0 = al_at(imap, i0);
  const auto op0 = al_head(ins0);
  const auto so = al_at_c<15>(sv);
  if (al_eq(op0, al_sym("cbz")) &&
    (!taken) &&
    (!al_is_null(so)) &&
    al_has(so, al_fx_add(int64_t{5000}, xav_i1(ins0)))) {
    const auto pv = al_get(so, al_fx_add(int64_t{5000}, xav_i1(ins0)));
    const auto sr = (al_shr(pv, int64_t{12}) & int64_t{31});
    const auto k = (pv & int64_t{4095});
    const auto ov = al_map_get_or(so, al_fx_add(int64_t{500}, sr), int64_t{0});
    if ((ov > int64_t{0}) && ((ov & int64_t{2147483647}) <= k)) {
      return sv;
    } else {
      return al_put(sv, int64_t{15}, al_put(so, al_fx_add(int64_t{500}, sr), k));
    }
  } else if (al_eq(op0, al_sym("bcond")) && (i0 >= al_fx_add(s, int64_t{1}))) {
    const auto p1 = al_at(imap, al_fx_sub(i0, int64_t{1}));
    const auto cc = xav_i1(ins0);
    if (al_eq(al_head(p1), al_sym("cmp-i")) &&
      al_truthy(fixnump(xav_i1(p1))) &&
      (xav_i1(p1) >= int64_t{0}) &&
      (xav_i1(p1) < int64_t{30}) &&
      al_truthy(fixnump(xav_i2(p1)))) {
      const auto r = xav_i1(p1);
      const auto k = xav_i2(p1);
      const auto nb = [&]() -> AlVal {
        if ((!taken) &&
          (al_equal(cc, "cs") || al_equal(cc, "hs") || al_equal(cc, "ae")) &&
          (k >= int64_t{1})) {
          return k;
        } else if ((!taken) && (al_equal(cc, "hi") || al_equal(cc, "a")) && (k >= int64_t{0})) {
          return al_fx_add(k, int64_t{1});
        } else if (taken &&
          (al_equal(cc, "cc") || al_equal(cc, "lo") || al_equal(cc, "b")) &&
          (k >= int64_t{1})) {
          return k;
        } else if (taken && (al_equal(cc, "ls") || al_equal(cc, "be")) && (k >= int64_t{0})) {
          return al_fx_add(k, int64_t{1});
        } else {
          return int64_t{0};
        }
      }();
      if (nb <= int64_t{0}) {
        return sv;
      } else {
        const auto ov = al_if(al_is_null(so), [&]() { return int64_t{0}; }, [&]() { return al_map_get_or(so, al_fx_add(int64_t{500}, r), int64_t{0}); });
        const auto so1 = al_if(((ov > int64_t{0}) && ((ov & int64_t{2147483647}) <= nb)), [&]() { return so; }, [&]() { return al_put(al_if(al_is_null(so), [&]() { return AlMap{}; }, [&]() { return so; }), al_fx_add(int64_t{500}, r), nb); });
        const auto so2 = [&]() -> AlVal {
          if (i0 >= al_fx_add(s, int64_t{2})) {
            const auto p2 = al_at(imap, al_fx_sub(i0, int64_t{2}));
            if (al_eq(al_head(p2), al_sym("add-i")) &&
              al_equal(xav_i1(p2), r) &&
              al_truthy(fixnump(xav_i2(p2))) &&
              (xav_i2(p2) >= int64_t{0}) &&
              (xav_i2(p2) < int64_t{30}) &&
              (!(xav_i2(p2) == r)) &&
              al_truthy(fixnump(xav_i3(p2))) &&
              (xav_i3(p2) >= int64_t{1}) &&
              (xav_i3(p2) < nb)) {
              const auto sr = xav_i2(p2);
              const auto c = xav_i3(p2);
              const auto sub = al_if(al_is_null(so), [&]() { return int64_t{0}; }, [&]() { return (al_map_get_or(so, al_fx_add(int64_t{500}, sr), int64_t{0}) & int64_t{2147483647}); });
              const auto nb2 = al_fx_sub(nb, c);
              if ((sub > int64_t{0}) && (nb2 < sub)) {
                return al_put(so1, al_fx_add(int64_t{500}, sr), nb2);
              } else {
                return so1;
              }
            } else {
              return so1;
            }
          } else {
            return so1;
          }
        }();
        if (al_eq(so2, so)) {
          return sv;
        } else {
          return al_put(sv, int64_t{15}, so2);
        }
      }
    } else {
      return sv;
    }
  } else {
    return sv;
  }
}

/// Update `sp-off` across a store instruction `ins`: drop overwritten `x29` alias slots and `4000+off` markers across any
/// overlapping store (via `x29`, `sp`, known alias, or unknown frame alias), and track/invalidate key `380` and `4000+off`.
[[nodiscard]] AlVal xav_a64_sa_spoff_store(AlSym op, std::vector<AlVal> ins, int64_t sp_rel, auto sp_off, int64_t spm, int64_t tcm, int64_t p0, int64_t p1, int64_t p2, int64_t p3, int64_t p4, int64_t p5) {
  const auto so1a = [&]() -> AlVal {
    if (al_is_null(sp_off)) {
      return nullptr;
    } else {
      const auto [is_st, b, lo, hi] = xav_a64_store_span(ins);
      if (!al_truthy(is_st)) {
        return sp_off;
      } else if (b == int64_t{29}) {
        return xav_a64_spoff_inval_slot(sp_off, lo, hi, nullptr);
      } else if ((b == int64_t{31}) && (sp_rel <= int64_t{0})) {
        return xav_a64_spoff_inval_slot(sp_off, al_fx_add(sp_rel, lo), al_fx_add(sp_rel, hi), nullptr);
      } else if ((b >= int64_t{0}) && (b < int64_t{30}) && al_has(sp_off, b)) {
        const auto xo = al_get(sp_off, b);
        return xav_a64_spoff_inval_slot(sp_off, al_fx_add(xo, lo), al_fx_add(xo, hi), nullptr);
      } else if ((b == int64_t{31}) ||
        ((b >= int64_t{0}) && (b < int64_t{30}) && (!((spm & xav_bit(b)) == int64_t{0})))) {
        return xav_a64_spoff_inval_slot(sp_off, int64_t{0}, int64_t{0}, true);
      } else {
        return sp_off;
      }
    }
  }();
  const auto so1b = [&]() -> AlVal {
    if ((al_eq(op, al_sym("stur-x")) || al_eq(op, al_sym("str-x"))) &&
      al_equal(xav_i2(ins), int64_t{29}) &&
      (xav_i3(ins) < int64_t{0}) &&
      al_truthy(fixnump(xav_i1(ins))) &&
      al_truthy(xav_a64_tcm_nt5_p(tcm, xav_i1(ins))) &&
      (!((xav_a64_p_get(xav_i1(ins), p0, p1, p2, p3, p4, p5) & int64_t{1024}) == int64_t{0}))) {
      return al_put(al_if(al_is_null(so1a), [&]() { return AlMap{}; }, [&]() { return so1a; }), int64_t{380}, xav_i3(ins));
    } else if (al_eq(op, al_sym("stp-off")) &&
      al_equal(xav_i3(ins), int64_t{29}) &&
      al_truthy(fixnump(xav_i4(ins))) &&
      (xav_i4(ins) < int64_t{0})) {
      return xav_a64_sa_generic_spoff(op, ins, so1a, tcm, p0, p1, p2, p3, p4, p5);
    } else if ((!al_is_null(so1a)) &&
      al_has(so1a, int64_t{380}) &&
      al_truthy([&]() -> AlVal {
        const auto [is_st, b, lo, hi] = xav_a64_store_span(ins);
        return al_and(
          is_st,
          [&]() -> AlVal {
            return ((b == int64_t{29}) &&
              (lo < al_fx_add(al_get(so1a, int64_t{380}), int64_t{8})) &&
              (hi > al_get(so1a, int64_t{380})));
          }
        );
      }())) {
      return al_del(so1a, int64_t{380});
    } else {
      return so1a;
    }
  }();
  if ((al_eq(op, al_sym("stur-x")) || al_eq(op, al_sym("str-x"))) &&
    al_equal(xav_i2(ins), int64_t{29}) &&
    (xav_i3(ins) < int64_t{0}) &&
    (xav_i3(ins) >= int64_t{-1000}) &&
    al_truthy(fixnump(xav_i1(ins))) &&
    (!al_is_null(sp_off))) {
    const auto k = al_fx_add(int64_t{4000}, xav_i3(ins));
    const auto v = al_map_get_or(sp_off, al_fx_add(int64_t{300}, xav_i1(ins)), int64_t{0});
    if (xav_a64_ro_mark_p(v)) {
      return al_put(al_put(al_if(al_is_null(so1b), [&]() { return AlMap{}; }, [&]() { return so1b; }), k, v), int64_t{4000}, int64_t{1});
    } else if ((!al_is_null(so1b)) && al_has(so1b, k)) {
      return al_del(so1b, k);
    } else {
      return so1b;
    }
  } else if (al_eq(op, al_sym("stp-off")) &&
    al_equal(xav_i3(ins), int64_t{29}) &&
    al_truthy(fixnump(xav_i4(ins))) &&
    (xav_i4(ins) < int64_t{0}) &&
    (xav_i4(ins) >= int64_t{-125}) &&
    (!al_is_null(sp_off))) {
    const auto o1 = al_fx_mul(int64_t{8}, xav_i4(ins));
    const auto o2 = al_fx_add(o1, int64_t{8});
    const auto k1 = al_fx_add(int64_t{4000}, o1);
    const auto k2 = al_fx_add(int64_t{4000}, o2);
    const auto r1 = xav_i1(ins);
    const auto r2 = xav_i2(ins);
    const auto v1 = al_if(al_truthy(fixnump(r1)), [&]() { return al_map_get_or(sp_off, al_fx_add(int64_t{300}, r1), int64_t{0}); }, [&]() { return int64_t{0}; });
    const auto v2 = al_if(al_truthy(fixnump(r2)), [&]() { return al_map_get_or(sp_off, al_fx_add(int64_t{300}, r2), int64_t{0}); }, [&]() { return int64_t{0}; });
    const auto s1 = [&]() -> AlVal {
      if (xav_a64_ro_mark_p(v1)) {
        return al_put(al_put(al_if(al_is_null(so1b), [&]() { return AlMap{}; }, [&]() { return so1b; }), k1, v1), int64_t{4000}, int64_t{1});
      } else if ((!al_is_null(so1b)) && al_has(so1b, k1)) {
        return al_del(so1b, k1);
      } else {
        return so1b;
      }
    }();
    if (xav_a64_ro_mark_p(v2)) {
      return al_put(al_put(al_if(al_is_null(s1), [&]() { return AlMap{}; }, [&]() { return s1; }), k2, v2), int64_t{4000}, int64_t{1});
    } else if ((!al_is_null(s1)) && al_has(s1, k2)) {
      return al_del(s1, k2);
    } else {
      return s1;
    }
  } else {
    return so1b;
  }
}

/// Push unvisited names `ns` present in `cfgm` onto FIFO tail `qb` and `seen`.
// local
[[nodiscard]] std::tuple<std::vector<AlVal>, XaiStrSet> xav_a64_sa_bfs_enq(std::vector<AlVal> ns, AlMap cfgm, std::vector<AlVal> qb, XaiStrSet seen) {
  if (al_list_empty(ns)) {
    return std::make_tuple(qb, seen);
  } else {
    const auto c = al_head(ns);
    if ((!al_is_str(c)) || al_has(seen, c) || (!(al_has(cfgm, c)))) {
      return xav_a64_sa_bfs_enq(al_tail(ns), cfgm, qb, seen);
    } else {
      return xav_a64_sa_bfs_enq(al_tail(ns), cfgm, al_cons(c, qb), al_put(seen, c, true));
    }
  }
}

/// Upward call-graph BFS computing every function that can generate or transitively return static-label taint (`can-gen`),
/// propagating through `icall-ls` once any `ataken` closure (or external closure) can generate taint.
// local
[[nodiscard]] XaiStrSet xav_a64_sa_cangen_bfs(std::vector<AlVal> qf, std::vector<AlVal> qb, AlMap callers, AlMap cfgm, AlMap ataken, std::vector<AlVal> icall_ls, bool ic_done, XaiStrSet seen) {
  if (al_list_empty(qf) && al_list_empty(qb)) {
    return seen;
  } else if (al_list_empty(qf)) {
    return xav_a64_sa_cangen_bfs(
      al_reverse(qb),
      {},
      callers,
      cfgm,
      ataken,
      icall_ls,
      ic_done,
      seen
    );
  } else {
    const auto u = al_head(qf);
    const auto trig = ((!ic_done) && ((al_len(ataken) == int64_t{0}) || al_has(ataken, u)));
    const auto [qb1, s1] = xav_a64_sa_bfs_enq(
      al_narrow<std::vector<AlVal>>(al_map_get_or(callers, u, nullptr)),
      cfgm,
      qb,
      seen
    );
    const auto [qb2, s2] = [&]() -> std::tuple<AlVal, AlVal> {
      if (al_truthy(trig) && al_is_pair(icall_ls)) {
        return xav_a64_sa_bfs_enq(icall_ls, cfgm, qb1, s1);
      } else {
        return std::make_tuple(qb1, s1);
      }
    }();
    return xav_a64_sa_cangen_bfs(
      al_tail(qf),
      qb2,
      callers,
      cfgm,
      ataken,
      icall_ls,
      (ic_done || al_truthy(trig)),
      s2
    );
  }
}

/// Downward call-graph BFS from `can-gen` computing every function reachable from a taint generator (`can-gen U can-recv`),
/// including all `ataken` closures when an indirect call site is reachable.
// local
[[nodiscard]] XaiStrSet xav_a64_sa_need_bfs(std::vector<AlVal> qf, std::vector<AlVal> qb, AlMap cfgm, XaiStrSet icalls, std::vector<AlVal> at_ls, bool at_done, XaiStrSet seen) {
  if (al_list_empty(qf) && al_list_empty(qb)) {
    return seen;
  } else if (al_list_empty(qf)) {
    return xav_a64_sa_need_bfs(al_reverse(qb), {}, cfgm, icalls, at_ls, at_done, seen);
  } else {
    const auto u = al_head(qf);
    const auto cfg = al_map_get_or(cfgm, u, nullptr);
    const auto trig = ((!at_done) && al_has(icalls, u));
    const auto [qb1, s1] = [&]() -> std::tuple<AlVal, AlVal> {
      if (al_is_pair(cfg)) {
        return xav_a64_sa_bfs_enq(al_nth(int64_t{6}, cfg), cfgm, qb, seen);
      } else {
        return std::make_tuple(qb, seen);
      }
    }();
    const auto [qb2, s2] = [&]() -> std::tuple<AlVal, AlVal> {
      if (al_truthy(trig) && al_is_pair(at_ls)) {
        return xav_a64_sa_bfs_enq(at_ls, cfgm, qb1, s1);
      } else {
        return std::make_tuple(qb1, s1);
      }
    }();
    return xav_a64_sa_need_bfs(
      al_tail(qf),
      qb2,
      cfgm,
      icalls,
      at_ls,
      (at_done || al_truthy(trig)),
      s2
    );
  }
}

/// Filter callee-first `order` to only functions that can generate or receive static-label taint (`can-gen U can-recv`),
/// returning `(values pruned-order need-set)`.
[[nodiscard]] std::tuple<std::vector<AlVal>, XaiStrSet> xav_a64_sa_prune_order(std::vector<AlVal> order, std::vector<AlVal> adr_fns, AlMap callers, AlMap cfgm, XaiStrSet icalls, std::vector<AlVal> icall_ls, AlMap ataken, bool ext_clo) {
  const auto seeds0 = al_if(ext_clo, [&]() { return al_append(icall_ls, adr_fns); }, [&]() { return adr_fns; });
  const auto cg0 = xav_list_fold(
    [=](XaiStrSet m, auto nm) -> XaiStrSet {
      return al_put(m, nm, true);
    },
    AlMap{},
    seeds0
  );
  const auto cangen = xav_a64_sa_cangen_bfs(
    al_map_keys(cg0),
    {},
    callers,
    cfgm,
    ataken,
    icall_ls,
    ext_clo,
    cg0
  );
  const auto need = xav_a64_sa_need_bfs(
    al_map_keys(cangen),
    {},
    cfgm,
    icalls,
    al_map_keys(ataken),
    false,
    cangen
  );
  return std::make_tuple(al_reverse(xav_list_fold(
    [=](std::vector<AlVal> acc, auto nm) -> std::vector<AlVal> {
      if (al_has(need, nm)) {
        return al_cons(nm, acc);
      } else {
        return acc;
      }
    },
    nullptr,
    order
  )), need);
}

/// Extract exact 48-bit constant materialized into register `rc` immediately before `imap[cmp-i]` (`movz` or `movz`+`movk`),
/// or `-281474976710657` if absent.
[[nodiscard]] int64_t xav_a64_sa_imm_before(std::vector<AlVal> imap, int64_t s, int64_t cmp_i, int64_t rc) {
  if (cmp_i <= s) {
    return int64_t{-281474976710657LL};
  } else {
    const auto p1 = al_at(imap, al_fx_sub(cmp_i, int64_t{1}));
    if (al_eq(al_head(p1), al_sym("movz")) &&
      al_equal(xav_i1(p1), rc) &&
      (xav_i3(p1) <= int64_t{2})) {
      return al_shl(xav_i2(p1), al_fx_mul(xav_i3(p1), int64_t{16}));
    } else if (al_eq(al_head(p1), al_sym("movk")) &&
      al_equal(xav_i1(p1), rc) &&
      (xav_i3(p1) <= int64_t{2}) &&
      (cmp_i >= al_fx_add(s, int64_t{2}))) {
      const auto p2 = al_at(imap, al_fx_sub(cmp_i, int64_t{2}));
      if (al_eq(al_head(p2), al_sym("movz")) &&
        al_equal(xav_i1(p2), rc) &&
        (xav_i3(p2) <= int64_t{2})) {
        const auto lo = al_shl(xav_i2(p2), al_fx_mul(xav_i3(p2), int64_t{16}));
        const auto hw = xav_i3(p1);
        return ((lo & (al_shl(int64_t{65535}, al_fx_mul(hw, int64_t{16})) ^ int64_t{281474976710655LL})) | al_shl(xav_i2(p1), al_fx_mul(hw, int64_t{16})));
      } else {
        return int64_t{-281474976710657LL};
      }
    } else {
      return int64_t{-281474976710657LL};
    }
  }
}

/// Extract the 8-bit union of input bits `0..7` that reached any return lane, TC-out, or store sink in summary `sv`.
[[nodiscard]] int64_t xav_a64_sa_sum_used8(std::vector<AlVal> sv) {
  const auto g0 = al_at_c<1>(sv);
  const auto g1 = al_at_c<2>(sv);
  const auto f0 = al_at_c<3>(sv);
  const auto f1 = al_at_c<4>(sv);
  const auto m = al_at_c<5>(sv);
  const auto u = ((m & int64_t{255}) | ((al_shr(m, int64_t{10}) & int64_t{255}) | (al_shr(m, int64_t{20}) & int64_t{255})));
  const auto u1 = (u | ((g0 & int64_t{255}) | ((al_shr(g0, int64_t{10}) & int64_t{255}) | ((al_shr(g0, int64_t{20}) & int64_t{255}) | (al_shr(g0, int64_t{30}) & int64_t{255})))));
  const auto u2 = (u1 | ((g1 & int64_t{255}) | ((al_shr(g1, int64_t{10}) & int64_t{255}) | ((al_shr(g1, int64_t{20}) & int64_t{255}) | (al_shr(g1, int64_t{30}) & int64_t{255})))));
  const auto u3 = (u2 | ((f0 & int64_t{255}) | ((al_shr(f0, int64_t{10}) & int64_t{255}) | ((al_shr(f0, int64_t{20}) & int64_t{255}) | (al_shr(f0, int64_t{30}) & int64_t{255})))));
  return (u3 | ((f1 & int64_t{255}) | ((al_shr(f1, int64_t{10}) & int64_t{255}) | ((al_shr(f1, int64_t{20}) & int64_t{255}) | (al_shr(f1, int64_t{30}) & int64_t{255})))));
}

/// Exact equality of two 8-element function summaries.
[[nodiscard]] bool xav_a64_sa_sum_eq_p(std::vector<AlVal> a, std::vector<AlVal> b) {
  return ((al_at_c<0>(a) == al_at_c<0>(b)) &&
    (al_at_c<1>(a) == al_at_c<1>(b)) &&
    (al_at_c<2>(a) == al_at_c<2>(b)) &&
    (al_at_c<3>(a) == al_at_c<3>(b)) &&
    (al_at_c<4>(a) == al_at_c<4>(b)) &&
    (al_at_c<5>(a) == al_at_c<5>(b)) &&
    (al_at_c<6>(a) == al_at_c<6>(b)) &&
    (al_at_c<7>(a) == al_at_c<7>(b)));
}

/// True when an 8-element function summary is completely empty (all provenance & TC-read words zero).
[[nodiscard]] bool xav_a64_sa_sum_zero_p(std::vector<AlVal> s) {
  return ((al_at_c<0>(s) == int64_t{0}) &&
    (al_at_c<1>(s) == int64_t{0}) &&
    (al_at_c<2>(s) == int64_t{0}) &&
    (al_at_c<3>(s) == int64_t{0}) &&
    (al_at_c<4>(s) == int64_t{0}) &&
    (al_at_c<5>(s) == int64_t{0}) &&
    (al_at_c<7>(s) == int64_t{0}));
}

/// Enqueue callers `cs` not yet in `fpfns` onto FIFO tail `qb`.
// local
[[nodiscard]] std::tuple<std::vector<AlVal>, XaiStrSet> xav_a64_sa_fp_enq(std::vector<AlVal> cs, std::vector<AlVal> qb, XaiStrSet fpfns) {
  if (al_list_empty(cs)) {
    return std::make_tuple(qb, fpfns);
  } else {
    const auto c = al_head(cs);
    if (al_has(fpfns, c)) {
      return xav_a64_sa_fp_enq(al_tail(cs), qb, fpfns);
    } else {
      return xav_a64_sa_fp_enq(al_tail(cs), al_cons(c, qb), al_put(fpfns, c, true));
    }
  }
}

/// Transitive backward BFS along `callers` expanding `fpfns` to every function that directly or transitively touches FP.
[[nodiscard]] XaiStrSet xav_a64_sa_fp_bfs(std::vector<AlVal> qf, std::vector<AlVal> qb, AlMap callers, XaiStrSet fpfns) {
  if (al_list_empty(qf) && al_list_empty(qb)) {
    return fpfns;
  } else if (al_list_empty(qf)) {
    return xav_a64_sa_fp_bfs(al_reverse(qb), {}, callers, fpfns);
  } else {
    const auto [qb1, fp1] = xav_a64_sa_fp_enq(
      al_narrow<std::vector<AlVal>>(al_map_get_or(callers, al_head(qf), nullptr)),
      qb,
      fpfns
    );
    return xav_a64_sa_fp_bfs(al_tail(qf), qb1, callers, fp1);
  }
}

/// Enqueue every name in `ns` that is in `cfgm` and not yet in `inq` onto FIFO tail `qb`.
[[nodiscard]] std::tuple<std::vector<AlVal>, XaiStrSet> xav_a64_sa_wl_enq(std::vector<AlVal> ns, AlMap cfgm, std::vector<AlVal> qb, XaiStrSet inq) {
  if (al_list_empty(ns)) {
    return std::make_tuple(qb, inq);
  } else {
    const auto c = al_head(ns);
    if (al_has(inq, c) || (!(al_has(cfgm, c)))) {
      return xav_a64_sa_wl_enq(al_tail(ns), cfgm, qb, inq);
    } else {
      return xav_a64_sa_wl_enq(al_tail(ns), cfgm, al_cons(c, qb), al_put(inq, c, true));
    }
  }
}

/// True when `xav-a64-step-mv-flags` must run for `ins` given `f0b`, `is-call`, and `ctx`.
[[nodiscard]] bool xav_a64_mv_flags_active_p(auto op, std::vector<AlVal> ins, int64_t f0b, bool is_call, std::vector<AlVal> ctx) {
  return ((!((f0b & int64_t{65536}) == int64_t{0})) ||
    (al_truthy(al_at_c<7>(ctx)) &&
      (is_call ||
        ((al_eq(op, al_sym("str-x")) || al_eq(op, al_sym("stur-x"))) &&
          al_equal(xav_i2(ins), int64_t{28})))) ||
    (al_truthy(al_at_c<8>(ctx)) &&
      (is_call ||
        al_eq(op, al_sym("ldp-post")) ||
        ((al_eq(op, al_sym("str-x")) || al_eq(op, al_sym("stur-x"))) &&
          al_equal(xav_i2(ins), int64_t{28})) ||
        ((al_eq(op, al_sym("ldr-x")) || al_eq(op, al_sym("ldur-x"))) &&
          al_equal(xav_i2(ins), int64_t{29}) &&
          al_equal(xav_i3(ins), int64_t{0})) ||
        ((al_shr(f0b, int64_t{10}) & int64_t{31}) < int64_t{30}))));
}

/// True when a key `k` of word map `m` with a bit of `bit` set overlaps the byte span `[lo, hi)` (an unordered map-fold).
[[nodiscard]] bool xav_a64_word_bit_overlap_p(XaiIntIntMap m, int64_t lo, int64_t hi, int64_t bit) {
  return ((al_len(m) > int64_t{0}) &&
    al_truthy(al_map_fold([=](bool acc, int64_t k, auto v) -> bool {
      return (acc || ((k < hi) && (al_fx_add(k, int64_t{8}) > lo) && (!((v & bit) == int64_t{0}))));
    }, nullptr, m)));
}

/// Return the byte width read by GPR or FP/SIMD load `op` (a pair counts both registers), or 0 for any other op.
[[nodiscard]] int64_t xav_a64_load_width(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("ldr-x")) || al_equal(xar_case_k, al_sym("ldur-x")) || al_equal(xar_case_k, al_sym("ldar-x")) || al_equal(xar_case_k, al_sym("ldaxr-x")) || al_equal(xar_case_k, al_sym("ldr-d")) || al_equal(xar_case_k, al_sym("ldur-d")) || al_equal(xar_case_k, al_sym("ldr-rx")) || al_equal(xar_case_k, al_sym("ldr-rd"))) {
    return int64_t{8};
  } else if (al_equal(xar_case_k, al_sym("ldr-w")) || al_equal(xar_case_k, al_sym("ldur-w")) || al_equal(xar_case_k, al_sym("ldrsw-x")) || al_equal(xar_case_k, al_sym("ldursw-x")) || al_equal(xar_case_k, al_sym("ldar-w")) || al_equal(xar_case_k, al_sym("ldaxr-w")) || al_equal(xar_case_k, al_sym("ldr-s")) || al_equal(xar_case_k, al_sym("ldur-s")) || al_equal(xar_case_k, al_sym("ldr-rw")) || al_equal(xar_case_k, al_sym("ldrsw-rx")) || al_equal(xar_case_k, al_sym("ldr-rs"))) {
    return int64_t{4};
  } else if (al_equal(xar_case_k, al_sym("ldr-h")) || al_equal(xar_case_k, al_sym("ldur-h")) || al_equal(xar_case_k, al_sym("ldrsh-x")) || al_equal(xar_case_k, al_sym("ldursh-x")) || al_equal(xar_case_k, al_sym("ldar-h")) || al_equal(xar_case_k, al_sym("ldaxr-h")) || al_equal(xar_case_k, al_sym("ldr-rh")) || al_equal(xar_case_k, al_sym("ldrsh-rx"))) {
    return int64_t{2};
  } else if (al_equal(xar_case_k, al_sym("ldr-b")) || al_equal(xar_case_k, al_sym("ldur-b")) || al_equal(xar_case_k, al_sym("ldrsb-x")) || al_equal(xar_case_k, al_sym("ldursb-x")) || al_equal(xar_case_k, al_sym("ldar-b")) || al_equal(xar_case_k, al_sym("ldaxr-b")) || al_equal(xar_case_k, al_sym("ldr-rb")) || al_equal(xar_case_k, al_sym("ldrsb-rx"))) {
    return int64_t{1};
  } else if (al_equal(xar_case_k, al_sym("ldr-q")) || al_equal(xar_case_k, al_sym("ldur-q")) || al_equal(xar_case_k, al_sym("ldr-rq")) || al_equal(xar_case_k, al_sym("ldp-off")) || al_equal(xar_case_k, al_sym("ldp-post")) || al_equal(xar_case_k, al_sym("ldp-d-off"))) {
    return int64_t{16};
  } else if (al_equal(xar_case_k, al_sym("ldp-q-off"))) {
    return int64_t{32};
  } else {
    return int64_t{0};
  }
}

/// Return the immediate byte offset of a non-register-offset load `ins` (0 for `ldar`/`ldaxr`/`ldp-post`).
[[nodiscard]] int64_t xav_a64_load_off(std::vector<AlVal> ins) {
  const auto xar_case_k = al_head(ins);
  if (al_equal(xar_case_k, al_sym("ldp-off")) || al_equal(xar_case_k, al_sym("ldp-d-off"))) {
    return al_fx_mul(int64_t{8}, xav_i4(ins));
  } else if (al_equal(xar_case_k, al_sym("ldp-q-off"))) {
    return al_fx_mul(int64_t{16}, xav_i4(ins));
  } else if (al_equal(xar_case_k, al_sym("ldp-post")) || al_equal(xar_case_k, al_sym("ldar-x")) || al_equal(xar_case_k, al_sym("ldar-w")) || al_equal(xar_case_k, al_sym("ldar-h")) || al_equal(xar_case_k, al_sym("ldar-b")) || al_equal(xar_case_k, al_sym("ldaxr-x")) || al_equal(xar_case_k, al_sym("ldaxr-w")) || al_equal(xar_case_k, al_sym("ldaxr-h")) || al_equal(xar_case_k, al_sym("ldaxr-b"))) {
    return int64_t{0};
  } else {
    return xav_i3(ins);
  }
}

/// Marker value in `consts` (slot 13) of a register holding a local code label address from `adr-lbl` (a catch
/// handler); a far-negative fixnum, so arithmetic with it never yields an accepted offset or size.
[[nodiscard]] int64_t xav_a64_code_lbl_mark() {
  return int64_t{-1152921504606846975LL};
}

/// True when register rt may be stored into catch record field f (byte offset): 0 the previous catch top (catch-top
/// provenance), 8 the frame pointer x29, 16 a stack pointer, 24 a local code label (the handler).
[[nodiscard]] bool xav_a64_crec_field_ok_p(int64_t rt, int64_t f, std::vector<AlVal> st) {
  if (f == int64_t{0}) {
    return ((rt < int64_t{31}) && (!((al_at_c<17>(st) & xav_bit(rt)) == int64_t{0})));
  } else if (f == int64_t{8}) {
    return (rt == int64_t{29});
  } else if (f == int64_t{16}) {
    return al_has(al_at_c<15>(st), rt);
  } else if (f == int64_t{24}) {
    return (al_has(al_at_c<13>(st), rt) && (al_get(al_at_c<13>(st), rt) == xav_a64_code_lbl_mark()));
  } else {
    return false;
  }
}

/// True when store ins writes catch record fields from field offset f only with verified values: one `str-x` field,
/// or an `stp-off` pair ({previous top, x29} at field 0 or {sp, handler} at field 16).
[[nodiscard]] bool xav_a64_crec_store_ok_p(std::vector<AlVal> ins, int64_t f, std::vector<AlVal> st) {
  if (al_eq(al_head(ins), al_sym("str-x"))) {
    return xav_a64_crec_field_ok_p(xav_i1(ins), f, st);
  } else if (al_eq(al_head(ins), al_sym("stp-off"))) {
    return (((f == int64_t{0}) &&
        xav_a64_crec_field_ok_p(xav_i1(ins), int64_t{0}, st) &&
        xav_a64_crec_field_ok_p(xav_i2(ins), int64_t{8}, st)) ||
      ((f == int64_t{16}) &&
        xav_a64_crec_field_ok_p(xav_i1(ins), int64_t{16}, st) &&
        xav_a64_crec_field_ok_p(xav_i2(ins), int64_t{24}, st)));
  } else {
    return false;
  }
}

/// True when a store to the catch top [x28 + 208] installs a verified catch record, restores a previous catch top or
/// installs the TC initial catch frame (x28 + 8704).
[[nodiscard]] bool xav_a64_catch_top_src_ok_p(std::vector<AlVal> ins, std::vector<AlVal> st) {
  const auto rt = xav_i1(ins);
  return (al_eq(al_head(ins), al_sym("str-x")) &&
    (rt < int64_t{31}) &&
    ((!(((al_at_c<17>(st) | al_at_c<19>(st)) & xav_bit(rt)) == int64_t{0})) ||
      (al_has(al_at_c<14>(st), rt) && (al_get(al_at_c<14>(st), rt) == int64_t{8704}))));
}

/// True when storing GPR `rt` to the catch top would install a new record (a verified record or the TC initial catch
/// frame), as opposed to restoring a previous catch top.
[[nodiscard]] bool xav_a64_crec_install_src_p(int64_t rt, std::vector<AlVal> st) {
  return ((rt < int64_t{31}) &&
    ((!((al_at_c<19>(st) & xav_bit(rt)) == int64_t{0})) ||
      (al_has(al_at_c<14>(st), rt) && (al_get(al_at_c<14>(st), rt) == int64_t{8704}))));
}

