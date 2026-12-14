// [Alien pure view (cpp) | 196 fns, 0 structs | 1 effectful]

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
template <typename T> inline bool al_is_pid(const T& x) { return al_is_int(x); }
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
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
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

[[nodiscard]] XaeStrList xae_alias_refs_loop(auto texpr, XaeStrSet tpset, XaeSymMap smap, XaeStrList acc);
[[nodiscard]] XaeStrSet xae_alias_check_dfs(std::string nm, XaeStrSet visiting, XaeStrSet done, XaeSymMap smap);
[[nodiscard]] AlVal xae_validate_type_expr(auto texpr, auto smap, auto tpset, auto effset, auto intarg, auto allow_val);
[[nodiscard]] AlVal xae_subst_eff(auto eff, auto submap);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xae_expand_type_in(auto texpr, auto smap, auto tpset, auto submap, auto visiting, auto budget);
[[nodiscard]] AlVal xae_validate_qq_types(auto form, auto depth, auto smap, auto tpset, auto effset);
[[nodiscard]] AlVal xae_validate_exprs_types(auto exprs, auto smap, auto tpset, auto effset);
[[nodiscard]] AlVal xae_validate_expr_types(auto expr, auto smap, auto tpset, auto effset);
[[nodiscard]] AlVal xae_type_expr_p(auto expr, auto smap, auto tpset);
[[nodiscard]] bool xae_targ_list_p(auto xs, auto smap, auto tpset);
[[nodiscard]] bool xae_or_type_expr_p(auto p0, auto smap, auto tpset);
[[nodiscard]] AlVal xae_split_ret_refinement_tp(auto rawret, auto smap, auto tpset);
[[nodiscard]] AlVal xae_cap_name_valid_p(auto low);
template <typename A = AlVal>
[[nodiscard]] std::vector<A> xae_rev_append(std::vector<A> rxs, std::vector<A> tail);
[[nodiscard]] AlVal xae_parse_lambda_bind_params(auto xs, auto who, auto smap, auto tpset, auto effset);
[[nodiscard]] AlVal xae_norm_opt_type(auto inner);
[[nodiscard]] AlVal xae_norm_type(auto typ0, auto tpset, auto smap);
[[nodiscard]] std::string xae_type_expected_name(auto pt);
[[nodiscard]] AlVal xae_type_ok_p(auto pt, auto v, auto smap);
[[nodiscard]] AlVal xae_check_ret_values_arity(auto typ, auto smap, auto tpset);
[[nodiscard]] bool xae_pt_trivial_p(auto pt);
[[nodiscard]] XaeStrSet xae_implicit_tpset_loop(auto ks, XaeSymMap smap, XaeStrSet acc);
[[nodiscard]] std::string xae_lr_key(std::string nm);
template <typename K = AlVal>
[[nodiscard]] std::unordered_map<K, bool> xae_tparam_set(std::vector<K> tps, std::unordered_map<K, bool> acc);
[[nodiscard]] AlVal xae_gslot_wrap(AlSym kind, auto d);
[[nodiscard]] AlVal xae_gslot_descs_of(auto ts, auto tparams, auto acc);
[[nodiscard]] AlVal xae_gslot_descs(auto fields, auto tparams, auto acc);
[[nodiscard]] AlVal xae_t15_subst_proj_list(auto xs, auto submap, auto ctx, int64_t depth, auto acc);
[[nodiscard]] AlVal xae_t15_subst_proj_rec_args(auto args, auto submap, auto ctx, int64_t depth, auto acc);
[[nodiscard]] AlVal xae_t15_reg_data_vs(auto vs, std::string dn, auto tps, auto smap);
[[nodiscard]] AlVal xae_t15_bind_some_loop(auto bs, auto env, auto ctx);
[[nodiscard]] AlVal xae_t15_subst_list(auto ts, auto bm, auto acc);
[[nodiscard]] AlVal xae_t15_bind_pat_ty(auto pat, auto scr_ty, auto env, auto smap);
[[nodiscard]] AlVal xae_t15_infer_raw_ty(auto e, auto env, auto ctx);
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t15_match_ty(auto pat, auto act, auto tpset, auto smap, auto binds);
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t15_match_ty_list(auto ps, auto as, auto tpset, auto smap, auto binds);
[[nodiscard]] AlVal xae_t15_strip_bang_list(auto xs, auto acc);
[[nodiscard]] bool xae_t15_list_has_open_ty_p(auto xs, auto tpset, auto smap);
[[nodiscard]] bool xae_t15_list_needs_guard_p(auto xs, auto tpset, auto smap);

/// Parses a (type Alias ...) or (type (Alias tp1 ...) ...) header into #(name arity tparams), rejecting reserved or invalid names.
[[nodiscard]] AlVal xae_parse_type_alias_hdr(auto hdr) {
  if (al_is_sym(hdr) && (!al_is_null(hdr))) {
    const auto raw = al_str(hdr);
    [[maybe_unused]] const auto _sp = xae_t15_chk_no_lead_space(raw);
    const auto low = al_string_downcase(raw);
    if ((al_len(raw) == int64_t{0}) ||
      al_truthy(xae_sym_bang_p(hdr)) ||
      al_truthy(xae_user_type_name_clash_p(hdr)) ||
      al_truthy(xae_t15_kw_sym_p(low))) {
      return xae_raise(al_cat("Type error: invalid type alias name ", raw));
    } else {
      return std::vector<AlVal>{low, int64_t{0}, nullptr};
    }
  } else if (al_is_pair(hdr)) {
    if (xae_proper_list_len_loop(hdr, int64_t{0}) < int64_t{0}) {
      return xae_raise("Type error: malformed type alias header");
    } else if ((!al_is_sym(al_head(hdr))) || al_is_null(al_head(hdr))) {
      return xae_raise("Type error: invalid type alias header");
    } else {
      const auto raw = al_str(al_head(hdr));
      [[maybe_unused]] const auto _sp = xae_t15_chk_no_lead_space(raw);
      const auto low = al_string_downcase(raw);
      if ((al_len(raw) == int64_t{0}) ||
        al_truthy(xae_sym_bang_p(al_head(hdr))) ||
        al_truthy(xae_user_type_name_clash_p(al_head(hdr))) ||
        al_truthy(xae_t15_kw_sym_p(low))) {
        return xae_raise(al_cat("Type error: invalid type alias name ", raw));
      } else if (!al_is_pair(al_tail(hdr))) {
        return xae_raise(al_cat("Type error: generic ", low, " expects at least 1 type parameter"));
      } else {
        const auto tps = xae_parse_tparams_loop(al_tail(hdr), low, AlMap{}, nullptr);
        return std::vector<AlVal>{low, xae_proper_list_len_loop(tps, int64_t{0}), tps};
      }
    }
  } else {
    return xae_raise("Type error: invalid type alias header");
  }
}

/// Scans for the rightmost '/' in a qualified name to separate module prefix from local type name.
[[nodiscard]] XaeStrPair xae_split_mod_prefix_loop(std::string s, int64_t i, int64_t last) {
  if (i >= al_len(s)) {
    if (last < int64_t{0}) {
      return al_cons("", s);
    } else {
      return al_cons(al_sub(s, int64_t{0}, al_fx_add(last, int64_t{1})), al_sub(s, al_fx_add(last, int64_t{1}), al_len(s)));
    }
  } else {
    return xae_split_mod_prefix_loop(
      s,
      al_fx_add(i, int64_t{1}),
      ((al_at(s, i) == int64_t{47}) ? i : last)
    );
  }
}

/// Splits a possibly module-qualified type name into (prefix-with-slash . base-name).
[[nodiscard]] XaeStrPair xae_split_mod_prefix(std::string s) {
  return xae_split_mod_prefix_loop(s, int64_t{0}, int64_t{-1});
}

/// Queries the registered generic type-parameter arity for a declared struct, data type, or type alias.
[[nodiscard]] AlVal xae_lookup_tdecl_arity(std::string nm, XaeSymMap smap) {
  const auto hit = al_get(smap, al_sym(al_cat("__typ_decl:", nm)));
  if (!al_is_null(hit)) {
    return hit;
  } else {
    return nullptr;
  }
}

/// Queries the ordered formal parameter list (value type vars and `!e` effect vars) of a declared generic type.
[[nodiscard]] AlVal xae_lookup_tdecl_params(std::string nm, XaeSymMap smap) {
  return al_get(smap, al_sym(al_cat("__typ_params:", nm)));
}

/// Looks up a registered type alias record #(tparams rhs) by lowercase name, skipping symbol interning when no aliases exist.
[[nodiscard]] AlVal xae_lookup_alias(std::string nm, XaeSymMap smap) {
  if (al_is_null(al_get(smap, al_sym("__xae_has_alias")))) {
    return nullptr;
  } else {
    return al_get(smap, al_sym(al_cat("__typ_alias:", nm)));
  }
}

/// Collects all alias names referenced across a list of type expressions for cycle detection.
[[nodiscard]] XaeStrList xae_alias_refs_list(auto xs, XaeStrSet tpset, XaeSymMap smap, XaeStrList acc) {
  if (!al_is_pair(xs)) {
    return acc;
  } else {
    return xae_alias_refs_list(
      al_tail(xs),
      tpset,
      smap,
      xae_alias_refs_loop(al_head(xs), tpset, smap, acc)
    );
  }
}

/// Walks a type expression collecting every referenced type alias name while ignoring bound type parameters.
/// A Wave-T12 singleton contributes nothing and a refinement contributes only its base: the binder is a local
/// binding and the predicates are ordinary value expressions, so neither names a type.
[[nodiscard]] XaeStrList xae_alias_refs_loop(auto texpr, XaeStrSet tpset, XaeSymMap smap, XaeStrList acc) {
  if (al_is_null(texpr)) {
    return acc;
  } else if (al_is_sym(texpr)) {
    if (al_truthy(xae_sym_bang_p(texpr))) {
      return acc;
    } else {
      const auto s = al_string_downcase(al_str(texpr));
      if (al_has(tpset, s) || al_is_null(xae_lookup_alias(s, smap))) {
        return acc;
      } else {
        return al_cons(s, acc);
      }
    }
  } else if (al_truthy(xae_t12_quote_type_p(texpr))) {
    return acc;
  } else if (al_truthy(xae_t18b_dyn_form_p(texpr))) {
    return xae_t18b_alias_refs_dyn(texpr, tpset, smap, acc);
  } else if (al_truthy(xae_t15_record_form_p(texpr))) {
    return xae_t15_alias_refs_record(texpr, tpset, smap, acc);
  } else if (al_truthy(xae_t12_refine_p(texpr, smap, tpset))) {
    return xae_alias_refs_loop(al_head(texpr), tpset, smap, acc);
  } else if (al_is_pair(texpr) &&
    (xae_proper_list_len_loop(texpr, int64_t{0}) >= int64_t{0}) &&
    al_is_sym(al_head(texpr)) &&
    (!al_is_null(al_head(texpr)))) {
    const auto hd = al_head(texpr);
    const auto hs = al_string_downcase(al_str(hd));
    const auto args = al_tail(texpr);
    const auto acc1 = al_if((al_truthy(xae_sym_bang_p(hd)) || al_is_null(xae_lookup_alias(hs, smap))), [&]() { return acc; }, [&]() { return al_cons(hs, acc); });
    if ((al_equal(hs, "fn") || al_equal(hs, "function")) &&
      al_is_pair(args) &&
      al_is_pair(al_tail(args)) &&
      (al_is_null(al_tail(al_tail(args))) || al_is_null(al_tail(al_tail(al_tail(args)))))) {
      return xae_alias_refs_loop(
        al_head(al_tail(args)),
        tpset,
        smap,
        xae_alias_refs_list(al_head(args), tpset, smap, acc1)
      );
    } else {
      return xae_alias_refs_list(args, tpset, smap, acc1);
    }
  } else if (al_is_pair(texpr)) {
    return xae_alias_refs_loop(
      al_tail(texpr),
      tpset,
      smap,
      xae_alias_refs_loop(al_head(texpr), tpset, smap, acc)
    );
  } else {
    return acc;
  }
}

/// Runs DFS cycle detection over a list of alias dependency names, threading the completed-node set.
[[nodiscard]] XaeStrSet xae_alias_check_dfs_list(XaeStrList refs, XaeStrSet visiting, XaeStrSet done, XaeSymMap smap) {
  if (al_is_null(refs)) {
    return done;
  } else {
    return xae_alias_check_dfs_list(
      al_tail(refs),
      visiting,
      xae_alias_check_dfs(al_head(refs), visiting, done, smap),
      smap
    );
  }
}

/// Detects direct or mutual cycles in type alias definitions via DFS and raises a Type error on cycles.
[[nodiscard]] XaeStrSet xae_alias_check_dfs(std::string nm, XaeStrSet visiting, XaeStrSet done, XaeSymMap smap) {
  if (al_has(visiting, nm)) {
    return xae_raise(al_cat("Type error: cyclic type alias ", nm));
  } else if (al_has(done, nm)) {
    return done;
  } else {
    const auto arec = xae_lookup_alias(nm, smap);
    if (al_is_null(arec)) {
      return al_put(done, nm, true);
    } else {
      const auto tpset = xae_tparam_set(al_at_c<0>(arec), AlMap{});
      const auto rhs = al_at_c<1>(arec);
      const auto refs = xae_alias_refs_loop(rhs, tpset, smap, nullptr);
      const auto done1 = xae_alias_check_dfs_list(refs, al_put(visiting, nm, true), done, smap);
      return al_put(done1, nm, true);
    }
  }
}

/// Checks all registered type alias names in a batch for direct or mutual dependency cycles.
[[nodiscard]] XaeStrSet xae_alias_check_all(XaeStrList names, XaeStrSet done, XaeSymMap smap) {
  if (al_is_null(names)) {
    return done;
  } else {
    return xae_alias_check_all(
      al_tail(names),
      xae_alias_check_dfs(al_head(names), AlMap{}, done, smap),
      smap
    );
  }
}

/// True when a closed union's member list has a non-nil member: `nil` only spells nullability, so the
/// all-nil `(or nil nil)` names no type and is rejected exactly as the compiler rejects it.
[[nodiscard]] bool xae_union_has_nonnil_p(auto xs) {
  if (!al_is_pair(xs)) {
    return false;
  } else if (!al_is_null(al_head(xs))) {
    return true;
  } else {
    return xae_union_has_nonnil_p(al_tail(xs));
  }
}

/// Non-nil members of a closed union's member list, in order: a `nil` member only marks the union nullable, so a
/// type-shape test checks the other members alone (`(or nil i64)` is a type, exactly as in the compiler).
[[nodiscard]] std::vector<AlVal> xae_union_nonnil_members(auto xs, auto acc) {
  if (!al_is_pair(xs)) {
    return al_reverse(acc);
  } else if (al_is_null(al_head(xs))) {
    return xae_union_nonnil_members(al_tail(xs), acc);
  } else {
    return xae_union_nonnil_members(al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Validates closed-union members: the nullable `nil` member is allowed, every other member is an ordinary
/// type argument (so a !unique member is rejected like any other nested uniqueness annotation).
[[nodiscard]] AlVal xae_validate_union_members(auto xs, auto smap, auto tpset, auto effset) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs)) {
    if (al_is_null(al_head(xs))) {
      (void)(true);
    } else {
      (void)(xae_validate_type_expr(al_head(xs), smap, tpset, effset, true, nullptr));
    }
    return xae_validate_union_members(al_tail(xs), smap, tpset, effset);
  } else {
    return xae_raise("Type error: malformed type argument list");
  }
}

/// Shape-only closed-union member check for the !-annotation pass, keeping the nullable `nil` member legal.
[[nodiscard]] AlVal xae_validate_union_members_shape(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs)) {
    if (al_is_null(al_head(xs))) {
      (void)(true);
    } else {
      (void)(xae_validate_type_expr_bangs_in(al_head(xs), nullptr, nullptr));
    }
    return xae_validate_union_members_shape(al_tail(xs));
  } else {
    return xae_raise("Type error: malformed type argument list");
  }
}

/// Validates every element of a type argument list against declared types, arities, and in-scope type/effect parameters (forbidding nested (values ...)).
[[nodiscard]] AlVal xae_validate_type_list(auto xs, auto smap, auto tpset, auto effset, auto intarg) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs)) {
    (void)(xae_validate_type_expr(al_head(xs), smap, tpset, effset, intarg, nullptr));
    return xae_validate_type_list(al_tail(xs), smap, tpset, effset, intarg);
  } else {
    return xae_raise("Type error: malformed type argument list");
  }
}

/// Strictly validates a surface type expression: !-uniqueness, return-only (values ...), builtin/user/alias arities, fn/eff types, and scoped type params.
[[nodiscard]] AlVal xae_validate_type_expr(auto texpr, auto smap, auto tpset, auto effset, auto intarg, auto allow_val) {
  if (al_is_null(texpr)) {
    if (al_truthy(intarg)) {
      return xae_raise("Type error: invalid type argument nil");
    } else {
      return true;
    }
  } else if (al_is_sym(texpr)) {
    const auto s = al_string_downcase(al_str(texpr));
    if (al_truthy(xae_sym_bang_p(texpr))) {
      if ((al_len(s) > int64_t{1}) &&
        al_has(smap, al_sym(al_cat("__nt_erased:", al_sub(s, int64_t{1}, al_len(s)))))) {
        return xae_t21a_validate_qual_sym(nullptr, al_sub(s, int64_t{1}, al_len(s)), smap, intarg);
      } else if (al_truthy(intarg)) {
        return xae_raise("Type error: uniqueness annotation ! is only allowed at top level");
      } else if (al_equal(s, "!record")) {
        return xae_raise("Type error: !record must be applied as (!record (:k T) ...)");
      } else {
        (void)(xae_check_bang_type(texpr));
        return true;
      }
    } else if (al_truthy(xae_t21a_sym_amp_p(texpr)) &&
      al_has(smap, al_sym(al_cat("__nt_erased:", al_sub(s, int64_t{1}, al_len(s)))))) {
      return xae_t21a_validate_qual_sym(true, al_sub(s, int64_t{1}, al_len(s)), smap, intarg);
    } else if (al_truthy(xae_atomic_type_sym_p(texpr))) {
      if (al_truthy(intarg) && (al_equal(s, "t") || al_equal(s, "nil") || al_equal(s, "_"))) {
        return xae_raise(al_cat("Type error: invalid type argument ", s));
      } else {
        return true;
      }
    } else if (al_truthy(xae_known_type_sym_p(texpr))) {
      return xae_raise(al_cat("Type error: invalid type expression ", s));
    } else if (al_has(tpset, s)) {
      return true;
    } else {
      const auto ar = xae_lookup_tdecl_arity(s, al_narrow<XaeSymMap>(smap));
      if (al_is_null(ar)) {
        return xae_raise(al_cat("Type error: unknown type ", s));
      } else if (ar == int64_t{0}) {
        return true;
      } else {
        return xae_raise(al_cat("Type error: type ", s, " expects ", al_str(ar), ((ar == int64_t{1}) ? " type argument, got 0" : " type arguments, got 0")));
      }
    }
  } else if (al_is_pair(texpr)) {
    if (!((xae_proper_list_len_loop(texpr, int64_t{0}) >= int64_t{0}) &&
      al_is_sym(al_head(texpr)) &&
      (!al_is_null(al_head(texpr))))) {
      return xae_raise(al_cat("Type error: invalid type expression ", xae_format_sexp(texpr)));
    } else {
      const auto hd = al_head(texpr);
      const auto args = al_tail(texpr);
      const auto raw_h = al_string_downcase(al_str(hd));
      const auto isb = xae_sym_bang_p(hd);
      const auto isa = xae_t21a_sym_amp_p(hd);
      const auto is_qnt = al_and(
        al_or(isb, [&]() -> AlVal { return isa; }),
        [&]() -> AlVal {
          return ((al_len(raw_h) > int64_t{1}) &&
            al_has(smap, al_sym(al_cat("__nt_erased:", al_sub(raw_h, int64_t{1}, al_len(raw_h))))));
        }
      );
      const auto s = [&]() -> AlVal {
        if (al_truthy(is_qnt)) {
          return al_sub(raw_h, int64_t{1}, al_len(raw_h));
        } else if (al_truthy(isb)) {
          return xae_check_bang_type(hd);
        } else {
          return raw_h;
        }
      }();
      const auto n = xae_proper_list_len_loop(args, int64_t{0});
      if (al_truthy(is_qnt)) {
        return xae_t21a_validate_qual_app(isa, s, args, smap, tpset, effset, intarg);
      } else if (al_truthy(xae_t12_quote_type_p(texpr))) {
        (void)(xae_t12_chk_singleton(texpr));
        return true;
      } else if (al_truthy(xae_t15_record_head_p(s))) {
        return xae_t15_validate_record(texpr, smap, tpset, effset, intarg, isb, int64_t{0});
      } else if (al_truthy(xae_t12_refine_p(texpr, smap, tpset))) {
        return xae_t12_validate_refine(texpr, smap, tpset, effset);
      } else if (al_truthy(isb) && al_truthy(intarg)) {
        return xae_raise("Type error: uniqueness annotation ! is only allowed at top level");
      } else if (al_truthy(isb) && al_equal(s, "vec")) {
        if (n == int64_t{1}) {
          return xae_validate_type_expr(al_head(args), smap, tpset, effset, true, nullptr);
        } else if (al_truthy(xae_vec_len_form_p(args, n, "!vec"))) {
          (void)(xae_t21_chk_len_scope(al_head(al_tail(args)), tpset, texpr));
          return xae_validate_type_expr(al_head(args), smap, tpset, effset, true, nullptr);
        } else {
          return xae_raise("Type error: !vec expects 1 type argument");
        }
      } else if (al_truthy(isb) && al_equal(s, "map")) {
        if (!(n == int64_t{2})) {
          return xae_raise("Type error: !map expects 2 type arguments");
        } else {
          return xae_validate_type_list(args, smap, tpset, effset, true);
        }
      } else if (al_truthy(isb) && al_truthy(xae_typed_vec_head_p(s))) {
        if (al_truthy(xae_typed_vec_len_form_p(args, n, al_cat("!", s)))) {
          return xae_t21_chk_len_scope(al_head(args), tpset, texpr);
        } else {
          return xae_raise(al_cat("Type error: uniqueness annotation !", s, " cannot be parameterized"));
        }
      } else if (al_truthy(isb)) {
        return xae_raise(al_cat("Type error: uniqueness annotation !", s, " cannot be parameterized"));
      } else if (al_equal(s, "vec")) {
        if (n == int64_t{1}) {
          return xae_validate_type_expr(al_head(args), smap, tpset, effset, true, nullptr);
        } else if (al_truthy(xae_vec_len_form_p(args, n, "vec"))) {
          (void)(xae_t21_chk_len_scope(al_head(al_tail(args)), tpset, texpr));
          return xae_validate_type_expr(al_head(args), smap, tpset, effset, true, nullptr);
        } else {
          return xae_raise("Type error: vec expects 1 type argument");
        }
      } else if (al_truthy(xae_typed_vec_head_p(s))) {
        if (al_truthy(xae_typed_vec_len_form_p(args, n, s))) {
          return xae_t21_chk_len_scope(al_head(args), tpset, texpr);
        } else {
          return xae_raise(al_cat("Type error: type ", s, " expects 0 type arguments, got ", al_str(n)));
        }
      } else if (al_equal(s, "list") || al_equal(s, "pvec") || al_equal(s, "?") || al_equal(s, "future")) {
        if (!(n == int64_t{1})) {
          return xae_raise(al_cat("Type error: ", s, " expects 1 type argument"));
        } else {
          return xae_validate_type_expr(al_head(args), smap, tpset, effset, true, nullptr);
        }
      } else if (al_equal(s, "map") || al_equal(s, "pair")) {
        if (!(n == int64_t{2})) {
          return xae_raise(al_cat("Type error: ", s, " expects 2 type arguments"));
        } else {
          return xae_validate_type_list(args, smap, tpset, effset, true);
        }
      } else if (al_equal(s, "pid")) {
        if (!(n == int64_t{1})) {
          return xae_raise("Type error: pid expects 1 type argument");
        } else {
          return xae_validate_type_expr(al_head(args), smap, tpset, effset, true, nullptr);
        }
      } else if (al_equal(s, "or")) {
        if (n < int64_t{2}) {
          return xae_raise("Type error: or expects at least 2 type arguments");
        } else if (!xae_union_has_nonnil_p(args)) {
          return xae_raise("Type error: union type or cannot contain only nil");
        } else {
          return xae_validate_union_members(args, smap, tpset, effset);
        }
      } else if (al_equal(s, "values")) {
        if (!al_truthy(allow_val)) {
          return xae_raise(al_cat("Type error: (values ...) is only allowed as a return type, got ", xae_format_sexp(texpr)));
        } else if (n < int64_t{1}) {
          return xae_raise("Type error: values expects at least 1 type argument");
        } else {
          return xae_validate_type_list(args, smap, tpset, effset, true);
        }
      } else if (al_equal(s, "tuple")) {
        if (n < int64_t{1}) {
          return xae_raise("Type error: tuple expects at least 1 type argument");
        } else {
          return xae_validate_type_list(args, smap, tpset, effset, true);
        }
      } else if (al_equal(s, "struct")) {
        if ((!(n == int64_t{1})) || (!al_is_sym(al_head(args))) || al_is_null(al_head(args))) {
          return xae_raise("Type error: invalid struct type specifier");
        } else {
          return true;
        }
      } else if (al_equal(s, "dyn")) {
        return xae_t18b_validate_dyn_type(args, smap, tpset, effset);
      } else if (al_equal(s, "fn") || al_equal(s, "function")) {
        if (((!(n == int64_t{2})) && (!(n == int64_t{3}))) ||
          (xae_proper_list_len_loop(al_head(args), int64_t{0}) < int64_t{0})) {
          return xae_raise(al_cat("Type error: invalid ", s, " type specifier"));
        } else {
          (void)(xae_validate_type_list(al_head(args), smap, tpset, effset, true));
          (void)(xae_validate_type_expr(al_head(al_tail(args)), smap, tpset, effset, true, true));
          if (n == int64_t{3}) {
            return xae_validate_fn_eff(al_nth(int64_t{2}, args), effset);
          } else {
            return true;
          }
        }
      } else {
        const auto ar = xae_lookup_tdecl_arity(s, al_narrow<XaeSymMap>(smap));
        if (!al_is_null(ar)) {
          if (!(n == ar)) {
            return xae_raise(al_cat("Type error: type ", s, " expects ", al_str(ar), ((ar == int64_t{1}) ? " type argument, got " : " type arguments, got "), al_str(n)));
          } else {
            return xae_validate_targ_list_pos(
              args,
              xae_lookup_tdecl_params(s, al_narrow<XaeSymMap>(smap)),
              (!(al_is_null(xae_lookup_alias(s, al_narrow<XaeSymMap>(smap))))),
              s,
              smap,
              tpset,
              effset
            );
          }
        } else if (al_truthy(xae_t15_assoc_proj_valid_p(s, args, smap, tpset, effset))) {
          return true;
        } else if (al_truthy(xae_known_type_sym_p(hd))) {
          return xae_raise(al_cat("Type error: type ", s, " expects 0 type arguments, got ", al_str(n)));
        } else {
          return xae_raise(al_cat("Type error: unknown parameterized type ", s));
        }
      }
    }
  } else {
    return xae_raise(al_cat("Type error: invalid type expression ", xae_format_sexp(texpr)));
  }
}

/// Builds a simultaneous type-parameter substitution map pairing each formal tparam string with (expanded-type . node-size).
[[nodiscard]] AlVal xae_bind_tparam_sub(auto tps, auto args, auto szs, auto acc) {
  if (al_is_null(tps) || al_is_null(args)) {
    return acc;
  } else {
    return xae_bind_tparam_sub(
      al_tail(tps),
      al_tail(args),
      al_tail(szs),
      al_put(acc, al_head(tps), al_cons(al_head(args), al_head(szs)))
    );
  }
}

/// Expands all type aliases across a list of type expressions while threading expanded node sizes and the shared budget.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xae_expand_type_list_in(auto xs, auto smap, auto tpset, auto submap, auto visiting, auto budget, auto eacc, auto szacc, auto tot_sz) {
  if (al_is_null(xs)) {
    return std::make_tuple(al_reverse(eacc), al_reverse(szacc), tot_sz, budget);
  } else {
    const auto [et, sz, b1] = xae_expand_type_in(al_head(xs), smap, tpset, submap, visiting, budget);
    return xae_expand_type_list_in(
      al_tail(xs),
      smap,
      tpset,
      submap,
      visiting,
      b1,
      al_cons(et, eacc),
      al_cons(sz, szacc),
      al_fx_add(tot_sz, sz)
    );
  }
}

/// Substitutes effect parameters across a parenthesized effect list, splicing substituted lists and dropping `()` / `!pure`.
[[nodiscard]] AlVal xae_subst_eff_list(auto xs, auto submap, auto acc) {
  if (al_is_null(xs)) {
    if (al_is_null(acc)) {
      return nullptr;
    } else {
      return al_reverse(acc);
    }
  } else {
    const auto sv = xae_subst_eff(al_head(xs), submap);
    if (al_is_null(sv) || (al_is_sym(sv) && al_equal(al_string_downcase(al_str(sv)), "!pure"))) {
      return xae_subst_eff_list(al_tail(xs), submap, acc);
    } else if (al_is_pair(sv) && (xae_proper_list_len_loop(sv, int64_t{0}) >= int64_t{0})) {
      return xae_subst_eff_list(al_tail(xs), submap, xae_rev_append(al_reverse(sv), acc));
    } else {
      return xae_subst_eff_list(al_tail(xs), submap, al_cons(sv, acc));
    }
  }
}

/// Substitutes effect arguments for declared effect parameters inside a `(fn (A ...) R eff)` effect clause or effect list,
/// flattening nested capability lists and dropping pure identities (`()`, `!pure`).
[[nodiscard]] AlVal xae_subst_eff(auto eff, auto submap) {
  if (al_is_null(eff)) {
    return nullptr;
  } else if (al_is_sym(eff) && al_truthy(xae_sym_bang_p(eff))) {
    const auto s = al_string_downcase(al_str(eff));
    if (al_has(submap, s)) {
      return al_head(al_get(submap, s));
    } else {
      return eff;
    }
  } else if (al_is_pair(eff) && (xae_proper_list_len_loop(eff, int64_t{0}) >= int64_t{0})) {
    return xae_subst_eff_list(eff, submap, nullptr);
  } else {
    return eff;
  }
}

/// True for one effect item the compiler's xa-fn-eff-syntax-p accepts: `!x` with no `/`, naming a capability, an
/// effect variable or (only when pure-ok) `!pure`, but never a `!vec`-style container sigil.
[[nodiscard]] bool xae_alias_eff_item_ok_p(auto x, bool pure_ok) {
  return (al_is_sym(x) &&
    (!al_is_null(x)) &&
    al_truthy([&]() -> AlVal {
      const auto raw = al_str(x);
      const auto n = al_len(raw);
      return al_and(
        (n > int64_t{1}),
        [&]() -> AlVal {
          return al_and(
            (al_at_c<0>(raw) == int64_t{33}),
            [&]() -> AlVal {
              return al_and(
                (al_string_find(raw, "/", int64_t{0}) < int64_t{0}),
                [&]() -> AlVal {
                  return [&]() -> AlVal {
                    const auto low = al_string_downcase(al_sub(raw, int64_t{1}, n));
                    if (al_equal(low, "pure")) {
                      return pure_ok;
                    } else {
                      return al_or(
                        xae_cap_name_valid_p(low),
                        [&]() -> AlVal {
                          return (!al_truthy(xae_type_fbip_base_p(low)));
                        }
                      );
                    }
                  }();
                }
              );
            }
          );
        }
      );
    }()));
}

/// True when every element of an effect list is a non-`!pure` effect item (shape of `(!io !e)`).
[[nodiscard]] bool xae_alias_eff_list_ok_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (!al_is_pair(xs)) {
    return false;
  } else {
    return (xae_alias_eff_item_ok_p(al_head(xs), false) && xae_alias_eff_list_ok_p(al_tail(xs)));
  }
}

/// Mirror of the compiler's xa-fn-eff-syntax-p: `()`, `!pure`, `!cap`, `!e`, or a proper list of `!cap`/`!e`.
[[nodiscard]] bool xae_alias_eff_syntax_p(auto eff) {
  if (al_is_null(eff)) {
    return true;
  } else if (al_is_sym(eff)) {
    return xae_alias_eff_item_ok_p(eff, true);
  } else if (al_is_pair(eff)) {
    return xae_alias_eff_list_ok_p(eff);
  } else {
    return false;
  }
}

/// Substitutes a `(fn (A ...) R eff)` effect clause during alias expansion and, like the compiler's xa-ta-sub-eff,
/// rejects a substituted clause that is no longer effect syntax: `(Wrap2 !pure)` with
/// `(type (Wrap2 !e) (Handler (!io !e)))` leaves `(!io !pure)`, and `(Handler i64)` leaves `i64`.
[[nodiscard]] AlVal xae_subst_fn_eff(auto eff, auto submap) {
  const auto se = xae_subst_eff(eff, submap);
  if (al_equal(se, eff) || xae_alias_eff_syntax_p(se)) {
    return se;
  } else {
    return xae_raise("Type error: a type alias effect parameter needs an effect argument");
  }
}

/// Substitutes effect parameters element by element inside an effect-list type argument such as `(!io !e)`, keeping
/// each bound value verbatim (no splicing and no `!pure` dropping), exactly as the compiler expands alias arguments.
[[nodiscard]] AlVal xae_subst_eff_elems(auto xs, auto submap, auto acc) {
  if (!al_is_pair(xs)) {
    return al_reverse(acc);
  } else {
    const auto x = al_head(xs);
    const auto k = al_if((al_is_sym(x) && (!al_is_null(x)) && al_truthy(xae_sym_bang_p(x))), [&]() { return al_string_downcase(al_str(x)); }, [&]() { return ""; });
    return xae_subst_eff_elems(
      al_tail(xs),
      submap,
      al_cons(al_if(((al_len(k) > int64_t{0}) && al_has(submap, k)), [&]() { return al_head(al_get(submap, k)); }, [&]() { return x; }), acc)
    );
  }
}

/// Hygienically expands type aliases with simultaneous substitution, cycle detection, and a shared 4096-node budget.
/// A form whose argument list (or `fn` parameter list) is not a proper list is left unexpanded for the caller's
/// validation to report, so an unvalidated annotation such as `(fn i64 str)` never crashes the walker.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xae_expand_type_in(auto texpr, auto smap, auto tpset, auto submap, auto visiting, auto budget) {
  if (budget <= int64_t{0}) {
    return xae_raise("Type error: type alias expansion limit exceeded");
  } else {
    const auto b0 = al_fx_sub(budget, int64_t{1});
    if (al_is_null(texpr)) {
      return std::make_tuple(nullptr, int64_t{1}, b0);
    } else if (al_is_sym(texpr)) {
      if (al_truthy(xae_sym_bang_p(texpr))) {
        const auto bs = al_string_downcase(al_str(texpr));
        if (al_has(submap, bs)) {
          const auto ent = al_get(submap, bs);
          const auto sz = al_tail(ent);
          if (budget < sz) {
            return xae_raise("Type error: type alias expansion limit exceeded");
          } else {
            return std::make_tuple(al_head(ent), sz, al_fx_sub(budget, sz));
          }
        } else {
          return std::make_tuple(texpr, int64_t{1}, b0);
        }
      } else {
        const auto s = al_string_downcase(al_str(texpr));
        if (al_has(submap, s)) {
          const auto ent = al_get(submap, s);
          const auto sz = al_tail(ent);
          if (budget < sz) {
            return xae_raise("Type error: type alias expansion limit exceeded");
          } else {
            return std::make_tuple(al_head(ent), sz, al_fx_sub(budget, sz));
          }
        } else if (al_has(tpset, s)) {
          return std::make_tuple(texpr, int64_t{1}, b0);
        } else {
          const auto arec = xae_lookup_alias(s, al_narrow<XaeSymMap>(smap));
          if (al_is_null(arec)) {
            return std::make_tuple(texpr, int64_t{1}, b0);
          } else {
            const auto tps = al_at_c<0>(arec);
            const auto rhs = al_at_c<1>(arec);
            if (!al_is_null(tps)) {
              const auto want = xae_proper_list_len_loop(tps, int64_t{0});
              return xae_raise(al_cat("Type error: type ", s, " expects ", al_str(want), ((want == int64_t{1}) ? " type argument, got 0" : " type arguments, got 0")));
            } else if (al_has(visiting, s)) {
              return xae_raise(al_cat("Type error: cyclic type alias ", s));
            } else {
              return xae_expand_type_in(rhs, smap, AlMap{}, AlMap{}, al_put(visiting, s, true), b0);
            }
          }
        }
      }
    } else if (al_is_pair(texpr) && al_is_sym(al_head(texpr)) && (!al_is_null(al_head(texpr)))) {
      const auto hd = al_head(texpr);
      const auto args = al_tail(texpr);
      const auto hs = al_string_downcase(al_str(hd));
      if (xae_proper_list_len_loop(args, int64_t{0}) < int64_t{0}) {
        return std::make_tuple(texpr, int64_t{1}, b0);
      } else if (al_truthy(xae_t12_quote_type_p(texpr))) {
        return std::make_tuple(texpr, int64_t{1}, b0);
      } else if (al_truthy(xae_t15_record_form_p(texpr))) {
        return xae_t15_expand_record_in(texpr, smap, tpset, submap, visiting, b0);
      } else if (al_truthy(xae_t12_refine_p(texpr, smap, tpset))) {
        const auto [eb, bsz, b1] = xae_expand_type_in(al_head(texpr), smap, tpset, submap, visiting, b0);
        return std::make_tuple(xae_t12_refine_merge(eb, al_head(al_tail(texpr)), al_tail(al_tail(texpr)), smap, tpset), al_fx_add(bsz, int64_t{1}), b1);
      } else if (al_equal(hs, "fn") || al_equal(hs, "function")) {
        if (!(al_is_pair(args) && (xae_proper_list_len_loop(al_head(args), int64_t{0}) >= int64_t{0}))) {
          return std::make_tuple(texpr, int64_t{1}, b0);
        } else if (al_is_pair(al_tail(args)) && al_is_null(al_tail(al_tail(args)))) {
          const auto [eparams, _pszs, psz, b1] = xae_expand_type_list_in(
            al_head(args),
            smap,
            tpset,
            submap,
            visiting,
            b0,
            nullptr,
            nullptr,
            int64_t{0}
          );
          const auto [eret, rsz, b2] = xae_expand_type_in(al_head(al_tail(args)), smap, tpset, submap, visiting, b1);
          return std::make_tuple(al_list(hd, eparams, eret), al_fx_add(int64_t{1}, al_fx_add(psz, rsz)), b2);
        } else if (al_is_pair(al_tail(args)) &&
          al_is_pair(al_tail(al_tail(args))) &&
          al_is_null(al_tail(al_tail(al_tail(args))))) {
          const auto [eparams, _pszs, psz, b1] = xae_expand_type_list_in(
            al_head(args),
            smap,
            tpset,
            submap,
            visiting,
            b0,
            nullptr,
            nullptr,
            int64_t{0}
          );
          const auto [eret, rsz, b2] = xae_expand_type_in(al_head(al_tail(args)), smap, tpset, submap, visiting, b1);
          return std::make_tuple(al_list(hd, eparams, eret, xae_subst_fn_eff(al_nth(int64_t{2}, args), submap)), al_fx_add(int64_t{2}, al_fx_add(psz, rsz)), b2);
        } else {
          return std::make_tuple(texpr, int64_t{1}, b0);
        }
      } else if (al_equal(hs, "?")) {
        if (al_is_pair(args) && al_is_null(al_tail(args))) {
          const auto [et, esz, b1] = xae_expand_type_in(al_head(args), smap, tpset, submap, visiting, b0);
          if (al_is_pair(et) &&
            al_is_sym(al_head(et)) &&
            al_equal(al_string_downcase(al_str(al_head(et))), "?")) {
            return std::make_tuple(et, esz, b1);
          } else {
            return std::make_tuple(al_list(hd, et), al_fx_add(int64_t{1}, esz), b1);
          }
        } else {
          return std::make_tuple(texpr, int64_t{1}, b0);
        }
      } else if (al_equal(hs, "struct")) {
        if (al_is_pair(args) && al_is_null(al_tail(args)) && al_is_sym(al_head(args))) {
          const auto [et, esz, b1] = xae_expand_type_in(al_head(args), smap, tpset, submap, visiting, b0);
          return std::make_tuple(al_if(al_is_sym(et), [&]() { return al_list(hd, et); }, [&]() { return et; }), al_fx_add(int64_t{1}, esz), b1);
        } else {
          return std::make_tuple(texpr, int64_t{1}, b0);
        }
      } else if (al_equal(hs, "dyn")) {
        return xae_t18b_expand_dyn_in(texpr, smap, tpset, submap, visiting, b0);
      } else if (al_truthy(xae_eff_arg_shape_p(hd)) && (!(al_truthy(xae_t21a_qual_nt_head_p(hd, smap))))) {
        const auto se = xae_subst_eff_elems(texpr, submap, nullptr);
        const auto sz = al_if(al_is_pair(se), [&]() { return al_fx_add(int64_t{1}, xae_proper_list_len_loop(se, int64_t{0})); }, [&]() { return int64_t{1}; });
        if (budget < sz) {
          return xae_raise("Type error: type alias expansion limit exceeded");
        } else {
          return std::make_tuple(se, sz, al_fx_sub(budget, sz));
        }
      } else {
        const auto arec = al_if(al_truthy(xae_sym_bang_p(hd)), [&]() { return nullptr; }, [&]() { return xae_lookup_alias(hs, al_narrow<XaeSymMap>(smap)); });
        if (al_is_null(arec)) {
          const auto [eargs, _szs, asz, b1] = xae_expand_type_list_in(
            args,
            smap,
            tpset,
            submap,
            visiting,
            b0,
            nullptr,
            nullptr,
            int64_t{0}
          );
          return std::make_tuple(al_cons(hd, eargs), al_fx_add(int64_t{1}, asz), b1);
        } else {
          const auto tps = al_at_c<0>(arec);
          const auto rhs = al_at_c<1>(arec);
          const auto want = xae_proper_list_len_loop(tps, int64_t{0});
          const auto got = xae_proper_list_len_loop(args, int64_t{0});
          if (!(want == got)) {
            return xae_raise(al_cat("Type error: type ", hs, " expects ", al_str(want), ((want == int64_t{1}) ? " type argument, got " : " type arguments, got "), al_str(got)));
          } else {
            const auto [eargs, eszs, _asz, b1] = xae_expand_type_list_in(
              args,
              smap,
              tpset,
              submap,
              visiting,
              b0,
              nullptr,
              nullptr,
              int64_t{0}
            );
            if (al_has(visiting, hs)) {
              return xae_raise(al_cat("Type error: cyclic type alias ", hs));
            } else {
              return xae_expand_type_in(
                rhs,
                smap,
                AlMap{},
                xae_bind_tparam_sub(tps, eargs, eszs, AlMap{}),
                al_put(visiting, hs, true),
                b1
              );
            }
          }
        }
      }
    } else {
      return std::make_tuple(texpr, int64_t{1}, b0);
    }
  }
}

/// Entry point expanding all type aliases in a type expression under a bounded 4096-node expansion budget.
[[nodiscard]] AlVal xae_expand_type(auto texpr, auto smap, auto tpset, auto submap, auto visiting) {
  const auto [et, _sz, _rem] = xae_expand_type_in(texpr, smap, tpset, submap, visiting, int64_t{4096});
  return et;
}

/// Validates a surface type expression, expands all type aliases, and re-validates the expanded target type with `allow-val`.
/// The written annotation alone is also checked for a refinement binder naming a type parameter (`xae-t12-chk-binder-tp-own`).
[[nodiscard]] AlVal xae_validate_and_expand_type_opts(auto texpr, auto smap, auto tpset, auto effset, auto allow_val) {
  (void)(xae_t12_chk_binder_tp_own(texpr, smap, tpset));
  (void)(xae_validate_type_expr(texpr, smap, tpset, effset, nullptr, allow_val));
  const auto et = xae_expand_type(texpr, smap, tpset, AlMap{}, AlMap{});
  (void)(xae_validate_type_expr(et, smap, tpset, effset, nullptr, allow_val));
  return et;
}

/// Validates and expands a non-return surface type expression (forbidding top-level or nested `(values ...)`).
[[nodiscard]] AlVal xae_validate_and_expand_type(auto texpr, auto smap, auto tpset, auto effset) {
  return xae_validate_and_expand_type_opts(texpr, smap, tpset, effset, nullptr);
}

/// Validates and expands a return-position or type-alias RHS type expression (allowing top-level `(values ...)`).
[[nodiscard]] AlVal xae_validate_and_expand_ret_type(auto texpr, auto smap, auto tpset, auto effset) {
  return xae_validate_and_expand_type_opts(texpr, smap, tpset, effset, true);
}

/// Rejects an alias-expanded top-level `(values ...)` type in a parameter, binding, binder, or field annotation (a slot
/// holds exactly one value) with the compiler's `xa-chk-not-values-type` message; returns `et` otherwise.
[[nodiscard]] AlVal xae_chk_not_values_type(auto et) {
  if (al_is_pair(et) &&
    al_is_sym(al_head(et)) &&
    al_equal(al_string_downcase(al_str(al_head(et))), "values")) {
    return xae_raise(al_cat("Type error: (values ...) is only allowed as a return type, got ", xae_format_sexp(et)));
  } else {
    return et;
  }
}

/// Validates and expands a lambda/bind parameter type annotation while rejecting top-level ! uniqueness and `(values ...)`.
[[nodiscard]] AlVal xae_validate_type_nobang(auto texpr, auto smap, auto tpset, auto effset) {
  if (al_truthy(xae_type_has_top_bang_p(texpr))) {
    return xae_raise("Type error: uniqueness annotation ! is not supported in lambda/bind");
  } else {
    const auto et = xae_validate_and_expand_type(texpr, smap, tpset, effset);
    if (al_truthy(xae_type_has_top_bang_p(et))) {
      return xae_raise("Type error: uniqueness annotation ! is not supported in lambda/bind");
    } else {
      return et;
    }
  }
}

/// Validates and expands a lambda return type annotation (allowing `(values ...)`, rejecting top-level ! uniqueness).
[[nodiscard]] AlVal xae_validate_ret_type_nobang(auto texpr, auto smap, auto tpset, auto effset) {
  if (al_truthy(xae_type_has_top_bang_p(texpr))) {
    return xae_raise("Type error: uniqueness annotation ! is not supported in lambda/bind");
  } else {
    const auto et = xae_validate_and_expand_ret_type(texpr, smap, tpset, effset);
    if (al_truthy(xae_type_has_top_bang_p(et))) {
      return xae_raise("Type error: uniqueness annotation ! is not supported in lambda/bind");
    } else {
      return et;
    }
  }
}

/// Walks elements of a quasiquoted vector literal to validate typed annotations inside depth-0 unquote holes.
[[nodiscard]] AlVal xae_validate_qq_vec_types(auto v, auto i, auto n, auto depth, auto smap, auto tpset, auto effset) {
  if (i >= n) {
    return true;
  } else {
    (void)(xae_validate_qq_types(al_at(v, i), depth, smap, tpset, effset));
    return xae_validate_qq_vec_types(v, al_fx_add(i, int64_t{1}), n, depth, smap, tpset, effset);
  }
}

/// Walks quasiquote templates (lists and vectors) to validate typed annotations inside depth-0 unquote holes.
[[nodiscard]] AlVal xae_validate_qq_types(auto form, auto depth, auto smap, auto tpset, auto effset) {
  if (al_is_vec(form)) {
    return xae_validate_qq_vec_types(form, int64_t{0}, al_len(form), depth, smap, tpset, effset);
  } else if (!al_is_pair(form)) {
    return true;
  } else {
    const auto hd = al_head(form);
    const auto tl = al_tail(form);
    if (al_is_sym(hd) &&
      al_truthy([&]() -> AlVal {
        const auto hn = al_string_downcase(al_str(hd));
        return (al_equal(hn, "unquote") || al_equal(hn, "unquote-splicing"));
      }()) &&
      al_is_pair(tl) &&
      al_is_null(al_tail(tl))) {
      if (depth == int64_t{0}) {
        return xae_validate_expr_types(al_head(tl), smap, tpset, effset);
      } else {
        return xae_validate_qq_types(al_head(tl), al_fx_sub(depth, int64_t{1}), smap, tpset, effset);
      }
    } else if (al_is_sym(hd) &&
      al_equal(al_string_downcase(al_str(hd)), "quasiquote") &&
      al_is_pair(tl) &&
      al_is_null(al_tail(tl))) {
      return xae_validate_qq_types(al_head(tl), al_fx_add(depth, int64_t{1}), smap, tpset, effset);
    } else {
      (void)(xae_validate_qq_types(hd, depth, smap, tpset, effset));
      return xae_validate_qq_types(tl, depth, smap, tpset, effset);
    }
  }
}

/// Validates typed annotations across both test and body expressions of every cond clause.
[[nodiscard]] AlVal xae_validate_cond_types(auto cls, auto smap, auto tpset, auto effset) {
  if (!al_is_pair(cls)) {
    return true;
  } else {
    const auto cl = al_head(cls);
    if (al_is_pair(cl)) {
      (void)(xae_validate_exprs_types(cl, smap, tpset, effset));
    } else {
      (void)(xae_validate_expr_types(cl, smap, tpset, effset));
    }
    return xae_validate_cond_types(al_tail(cls), smap, tpset, effset);
  }
}

/// Validates type annotations and initializer expressions across a let/let*/par-let binding list.
[[nodiscard]] AlVal xae_validate_let_bnds_types(auto bnds, auto smap, auto tpset, auto effset) {
  if (!al_is_pair(bnds)) {
    return true;
  } else {
    const auto b = al_head(bnds);
    if (al_is_pair(b) && al_is_pair(al_tail(b)) && al_is_null(al_tail(al_tail(b)))) {
      const auto lhs = al_head(b);
      if (al_is_pair(lhs) &&
        al_is_sym(al_head(lhs)) &&
        al_is_pair(al_tail(lhs)) &&
        al_is_null(al_tail(al_tail(lhs)))) {
        (void)(xae_chk_not_values_type(xae_validate_and_expand_type(al_head(al_tail(lhs)), smap, tpset, effset)));
      } else {
        (void)(true);
      }
      (void)(xae_validate_expr_types(al_head(al_tail(b)), smap, tpset, effset));
    } else {
      (void)(true);
    }
    return xae_validate_let_bnds_types(al_tail(bnds), smap, tpset, effset);
  }
}

/// Validates typed annotations inside case clause bodies while skipping literal datum keys.
[[nodiscard]] AlVal xae_validate_case_types(auto cls, auto smap, auto tpset, auto effset) {
  if (!al_is_pair(cls)) {
    return true;
  } else {
    const auto cl = al_head(cls);
    if (al_is_pair(cl)) {
      (void)(xae_validate_exprs_types(al_tail(cl), smap, tpset, effset));
    } else {
      (void)(true);
    }
    return xae_validate_case_types(al_tail(cls), smap, tpset, effset);
  }
}

/// Validates typed annotations inside match/recv-match guards, bodies, and :after timeouts while skipping patterns.
[[nodiscard]] AlVal xae_validate_match_types(auto cls, auto isrecv, auto smap, auto tpset, auto effset) {
  if (!al_is_pair(cls)) {
    return true;
  } else {
    const auto cl = al_head(cls);
    if (al_is_pair(cl)) {
      const auto pat = al_head(cl);
      const auto rem = al_tail(cl);
      if (al_truthy(isrecv) &&
        al_is_pair(pat) &&
        al_is_sym(al_head(pat)) &&
        al_equal(al_string_downcase(al_str(al_head(pat))), ":after") &&
        al_is_pair(al_tail(pat))) {
        (void)(xae_validate_expr_types(al_head(al_tail(pat)), smap, tpset, effset));
        (void)(xae_validate_exprs_types(rem, smap, tpset, effset));
      } else if (al_is_pair(rem) &&
        al_is_sym(al_head(rem)) &&
        al_equal(al_string_downcase(al_str(al_head(rem))), ":when") &&
        al_is_pair(al_tail(rem))) {
        (void)(xae_t18_walk_pat_dflts(
          pat,
          [=](auto e) -> AlVal {
            return xae_validate_expr_types(e, smap, tpset, effset);
          }
        ));
        (void)(xae_validate_exprs_types(al_tail(rem), smap, tpset, effset));
      } else {
        (void)(xae_t18_walk_pat_dflts(
          pat,
          [=](auto e) -> AlVal {
            return xae_validate_expr_types(e, smap, tpset, effset);
          }
        ));
        (void)(xae_validate_exprs_types(rem, smap, tpset, effset));
      }
    } else {
      (void)(true);
    }
    return xae_validate_match_types(al_tail(cls), isrecv, smap, tpset, effset);
  }
}

/// Recursively validates typed annotations across a list of expressions under the active function tpset and effset.
[[nodiscard]] AlVal xae_validate_exprs_types(auto exprs, auto smap, auto tpset, auto effset) {
  if (!al_is_pair(exprs)) {
    return true;
  } else {
    (void)(xae_validate_expr_types(al_head(exprs), smap, tpset, effset));
    return xae_validate_exprs_types(al_tail(exprs), smap, tpset, effset);
  }
}

/// Walks an expression tree to enforce scoped type/effect parameter and alias validation on nested let/lambda/bind forms.
[[nodiscard]] AlVal xae_validate_expr_types(auto expr, auto smap, auto tpset, auto effset) {
  if (!al_is_pair(expr)) {
    return true;
  } else {
    const auto hd = al_head(expr);
    const auto args = al_tail(expr);
    if (!al_is_sym(hd)) {
      return xae_validate_exprs_types(expr, smap, tpset, effset);
    } else {
      const auto hn = al_string_downcase(al_str(hd));
      if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
        return true;
      } else if (al_equal(hn, "quasiquote")) {
        if (al_is_pair(args) && al_is_null(al_tail(args))) {
          return xae_validate_qq_types(al_head(args), int64_t{0}, smap, tpset, effset);
        } else {
          return true;
        }
      } else if (al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) {
        if (al_is_pair(args)) {
          (void)(xae_validate_let_bnds_types(al_head(args), smap, tpset, effset));
          return xae_validate_exprs_types(al_tail(args), smap, tpset, effset);
        } else {
          return true;
        }
      } else if (al_equal(hn, "lambda")) {
        if (al_is_pair(args)) {
          [[maybe_unused]] const auto _ps = xae_parse_lambda_bind_params(al_head(args), "lambda", smap, tpset, effset);
          [[maybe_unused]] const auto _pp = xae_t12e_validate_lam_preds(al_head(args), smap, tpset, effset);
          const auto after = al_tail(args);
          const auto has_ret = (al_is_pair(after) &&
            al_is_sym(al_head(after)) &&
            al_equal(al_string_downcase(al_str(al_head(after))), "->"));
          if (al_truthy(has_ret)) {
            if (al_is_pair(al_tail(after)) && al_is_pair(al_tail(al_tail(after)))) {
              const auto rr = xae_t12e_split_lam_ret(al_head(al_tail(after)), smap, tpset);
              (void)(xae_validate_ret_type_nobang(al_head(rr), smap, tpset, effset));
              (void)(xae_check_ret_values_arity(al_head(rr), smap, tpset));
              if (al_is_null(al_tail(rr))) {
                (void)(true);
              } else {
                (void)(xae_validate_expr_types(al_tail(rr), smap, tpset, effset));
              }
              return xae_validate_exprs_types(al_tail(al_tail(after)), smap, tpset, effset);
            } else {
              return xae_raise("lambda -> requires return type and body");
            }
          } else {
            return xae_validate_exprs_types(after, smap, tpset, effset);
          }
        } else {
          return true;
        }
      } else if (al_equal(hn, "mv-let") || al_equal(hn, "bind")) {
        if (al_is_pair(args)) {
          (void)(xae_parse_lambda_bind_params(al_head(args), hn, smap, tpset, effset));
          return xae_validate_exprs_types(al_tail(args), smap, tpset, effset);
        } else {
          return true;
        }
      } else if (al_equal(hn, "values")) {
        if (xae_proper_list_len_loop(args, int64_t{0}) > int64_t{8}) {
          return xae_raise("values: more than 8 return values not supported");
        } else {
          return xae_validate_exprs_types(args, smap, tpset, effset);
        }
      } else if (al_equal(hn, "case")) {
        if (al_is_pair(args)) {
          (void)(xae_validate_expr_types(al_head(args), smap, tpset, effset));
          return xae_validate_case_types(al_tail(args), smap, tpset, effset);
        } else {
          return true;
        }
      } else if (al_equal(hn, "cond")) {
        return xae_validate_cond_types(args, smap, tpset, effset);
      } else if (al_equal(hn, "match")) {
        if (al_is_pair(args)) {
          (void)(xae_validate_expr_types(al_head(args), smap, tpset, effset));
          return xae_validate_match_types(al_tail(args), nullptr, smap, tpset, effset);
        } else {
          return true;
        }
      } else if (al_equal(hn, "recv-match")) {
        return xae_validate_match_types(args, true, smap, tpset, effset);
      } else if (al_equal(hn, "if-some") || al_equal(hn, "when-some")) {
        return xae_t18_validate_some_types(hn, args, smap, tpset, effset);
      } else if (al_equal(hn, "if-match") || al_equal(hn, "when-match")) {
        return xae_t18_validate_ifmatch_types(hn, args, smap, tpset, effset);
      } else if (al_equal(hn, "pack-dyn")) {
        return xae_t18b_validate_pack_dyn_expr(args, smap, tpset, effset);
      } else if (al_equal(hn, "def") ||
        al_equal(hn, "def-") ||
        al_equal(hn, "defun") ||
        al_equal(hn, "defun-local") ||
        al_equal(hn, "struct") ||
        al_equal(hn, "defstruct") ||
        al_equal(hn, "data") ||
        al_equal(hn, "trait") ||
        al_equal(hn, "impl") ||
        al_equal(hn, "export")) {
        return true;
      } else {
        return xae_validate_exprs_types(args, smap, tpset, effset);
      }
    }
  }
}

/// Validates typed annotations in top-level expressions (descending into top-level progn) using empty tpset and effset.
[[nodiscard]] AlVal xae_validate_top_types(auto forms, auto smap) {
  if (al_is_null(forms)) {
    return true;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      (!al_is_null(al_head(f))) &&
      al_equal(al_string_downcase(al_str(al_head(f))), "progn") &&
      al_truthy(xae_proper_list_p(f))) {
      (void)(xae_validate_top_types(al_tail(f), smap));
    } else if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      (!al_is_null(al_head(f))) &&
      al_equal(al_string_downcase(al_str(al_head(f))), "type")) {
      (void)(true);
    } else {
      (void)(xae_validate_expr_types(f, smap, AlMap{}, AlMap{}));
    }
    return xae_validate_top_types(al_tail(forms), smap);
  }
}

/// Lowercases a type symbol and strips any leading '!' uniqueness sigil.
[[nodiscard]] AlVal xae_unbang_type_str(auto sym) {
  const auto s = al_string_downcase(al_str(sym));
  if ((al_len(s) > int64_t{1}) && (al_at_c<0>(s) == int64_t{33})) {
    return al_sub(s, int64_t{1}, al_len(s));
  } else {
    return s;
  }
}

/// Checks that every element of a list is a well-formed type expression.
[[nodiscard]] AlVal xae_type_expr_list_p(auto xs, auto smap, auto tpset) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs) && al_truthy(xae_type_expr_p(al_head(xs), smap, tpset))) {
    return xae_type_expr_list_p(al_tail(xs), smap, tpset);
  } else {
    return nullptr;
  }
}

/// Recognizes valid type expressions so return-type refinements (T pred) are not confused with parameterized types.
[[nodiscard]] AlVal xae_type_expr_p(auto expr, auto smap, auto tpset) {
  if (al_is_sym(expr)) {
    const auto s = al_if(al_truthy(xae_t21a_sym_amp_p(expr)), [&]() { return al_sub(al_string_downcase(al_str(expr)), int64_t{1}, al_len(al_str(expr))); }, [&]() { return xae_unbang_type_str(expr); });
    return al_or(
      xae_atomic_type_sym_p(expr),
      [&]() -> AlVal {
        return al_or(
          al_and(xae_sym_bang_p(expr), [&]() -> AlVal { return xae_type_fbip_base_p(s); }),
          [&]() -> AlVal {
            return al_or(
              al_has(tpset, al_string_downcase(al_str(expr))),
              [&]() -> AlVal {
                return [&]() -> AlVal {
                  const auto ar = xae_lookup_tdecl_arity(s, al_narrow<XaeSymMap>(smap));
                  return ((!al_is_null(ar)) && (ar == int64_t{0}));
                }();
              }
            );
          }
        );
      }
    );
  } else if (al_is_pair(expr) &&
    (xae_proper_list_len_loop(expr, int64_t{0}) >= int64_t{0}) &&
    al_is_sym(al_head(expr)) &&
    (!al_is_null(al_head(expr))) &&
    (!(al_eq(al_head(expr), true)))) {
    const auto hd = al_head(expr);
    const auto args = al_tail(expr);
    const auto raw_s = al_string_downcase(al_str(hd));
    const auto is_bang = xae_sym_bang_p(hd);
    const auto s = xae_unbang_type_str(hd);
    const auto n = xae_proper_list_len_loop(args, int64_t{0});
    if (al_truthy(xae_t12_quote_type_p(expr))) {
      return (!al_is_null(xae_t12_singleton_name(expr)));
    } else if (al_truthy(xae_t15_record_head_p(s))) {
      return xae_t15_record_type_expr_p(expr, smap, tpset);
    } else if (al_truthy(xae_t12_refine_p(expr, smap, tpset))) {
      return xae_type_expr_p(al_head(expr), smap, tpset);
    } else if (al_truthy(is_bang) && al_equal(s, "vec")) {
      return al_and(
        al_or(
          (n == int64_t{1}),
          [&]() -> AlVal {
            return al_and(
              (n == int64_t{2}),
              [&]() -> AlVal {
                return xae_vec_len_ok_p(al_head(al_tail(args)));
              }
            );
          }
        ),
        [&]() -> AlVal {
          return xae_type_expr_p(al_head(args), smap, tpset);
        }
      );
    } else if (al_truthy(is_bang) && al_equal(s, "map")) {
      return al_and(
        (n == int64_t{2}),
        [&]() -> AlVal {
          return xae_type_expr_list_p(args, smap, tpset);
        }
      );
    } else if (al_truthy(is_bang) && al_truthy(xae_typed_vec_head_p(s))) {
      return al_and((n == int64_t{1}), [&]() -> AlVal { return xae_vec_len_ok_p(al_head(args)); });
    } else if ((al_truthy(is_bang) || al_truthy(xae_t21a_sym_amp_p(hd))) &&
      al_truthy(xae_t21a_qual_nt_head_p(hd, smap))) {
      const auto nt = al_sub(raw_s, int64_t{1}, al_len(raw_s));
      const auto ar = xae_lookup_tdecl_arity(nt, al_narrow<XaeSymMap>(smap));
      return ((!al_is_null(ar)) && (ar > int64_t{0}) && (n == ar) && xae_targ_list_p(args, smap, tpset));
    } else if (al_truthy(is_bang)) {
      return nullptr;
    } else if (al_equal(s, "vec")) {
      return al_and(
        al_or(
          (n == int64_t{1}),
          [&]() -> AlVal {
            return al_and(
              (n == int64_t{2}),
              [&]() -> AlVal {
                return xae_vec_len_ok_p(al_head(al_tail(args)));
              }
            );
          }
        ),
        [&]() -> AlVal {
          return xae_type_expr_p(al_head(args), smap, tpset);
        }
      );
    } else if (al_truthy(xae_typed_vec_head_p(s))) {
      return al_and((n == int64_t{1}), [&]() -> AlVal { return xae_vec_len_ok_p(al_head(args)); });
    } else if (al_equal(s, "list") || al_equal(s, "pvec") || al_equal(s, "?") || al_equal(s, "future")) {
      return al_and(
        (n == int64_t{1}),
        [&]() -> AlVal {
          return xae_type_expr_p(al_head(args), smap, tpset);
        }
      );
    } else if (al_equal(s, "map") || al_equal(s, "pair")) {
      return al_and(
        (n == int64_t{2}),
        [&]() -> AlVal {
          return xae_type_expr_list_p(args, smap, tpset);
        }
      );
    } else if (al_equal(s, "pid")) {
      return al_and(
        (n == int64_t{1}),
        [&]() -> AlVal {
          return xae_type_expr_p(al_head(args), smap, tpset);
        }
      );
    } else if (al_equal(s, "or")) {
      return al_and(
        (n >= int64_t{2}),
        [&]() -> AlVal {
          return al_and(
            xae_union_has_nonnil_p(args),
            [&]() -> AlVal {
              return xae_type_expr_list_p(xae_union_nonnil_members(args, nullptr), smap, tpset);
            }
          );
        }
      );
    } else if (al_equal(s, "values") || al_equal(s, "tuple")) {
      return al_and(
        (n >= int64_t{1}),
        [&]() -> AlVal {
          return xae_type_expr_list_p(args, smap, tpset);
        }
      );
    } else if (al_equal(s, "struct")) {
      return al_and(
        (n == int64_t{1}),
        [&]() -> AlVal {
          return xae_type_expr_p(al_head(args), smap, tpset);
        }
      );
    } else if (al_equal(s, "dyn")) {
      return xae_t18b_dyn_type_expr_p(args, smap, tpset);
    } else if (al_equal(s, "fn") || al_equal(s, "function")) {
      return al_and(
        al_or(
          (n == int64_t{2}),
          [&]() -> AlVal {
            return al_and(
              (n == int64_t{3}),
              [&]() -> AlVal {
                return xae_fn_eff_shape_p(al_nth(int64_t{2}, args));
              }
            );
          }
        ),
        [&]() -> AlVal {
          return al_and(
            (xae_proper_list_len_loop(al_head(args), int64_t{0}) >= int64_t{0}),
            [&]() -> AlVal {
              return al_and(
                xae_type_expr_list_p(al_head(args), smap, tpset),
                [&]() -> AlVal {
                  return xae_type_expr_p(al_head(al_tail(args)), smap, tpset);
                }
              );
            }
          );
        }
      );
    } else {
      const auto ar = xae_lookup_tdecl_arity(raw_s, al_narrow<XaeSymMap>(smap));
      return al_or(
        ((!al_is_null(ar)) && (ar > int64_t{0}) && (n == ar) && xae_targ_list_p(args, smap, tpset)),
        [&]() -> AlVal {
          return xae_t15_assoc_proj_shape_p(raw_s, args, smap, tpset);
        }
      );
    }
  } else {
    return nullptr;
  }
}

/// Shape check for the arguments of a user-declared parameterized type, allowing effect arguments
/// (`!io`, `!pure`, `!e`, and on aliases `()` / `(!io !fs)`) in effect-parameter positions.
[[nodiscard]] bool xae_targ_list_p(auto xs, auto smap, auto tpset) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs) &&
    (al_is_null(al_head(xs)) ||
      al_truthy(xae_eff_arg_shape_p(al_head(xs))) ||
      al_truthy(xae_eff_list_shape_p(al_head(xs))) ||
      al_truthy(xae_type_expr_p(al_head(xs), smap, tpset)))) {
    return xae_targ_list_p(al_tail(xs), smap, tpset);
  } else {
    return false;
  }
}

/// Explicit-stack walk checking whether a return-annotation subform contains an unquoted reference to result.
[[nodiscard]] AlVal xae_ret_mentions_result_loop(auto stk) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto expr = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_sym(expr) && (!al_is_null(expr))) {
      if (al_equal(al_string_downcase(al_str(expr)), "result")) {
        return true;
      } else {
        return xae_ret_mentions_result_loop(rem);
      }
    } else if (al_is_pair(expr)) {
      const auto hd = al_head(expr);
      if (al_is_sym(hd) &&
        (!al_is_null(hd)) &&
        al_truthy([&]() -> AlVal {
          const auto hn = al_string_downcase(al_str(hd));
          return (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"));
        }())) {
        return xae_ret_mentions_result_loop(rem);
      } else {
        return xae_ret_mentions_result_loop(al_cons(hd, al_cons(al_tail(expr), rem)));
      }
    } else {
      return xae_ret_mentions_result_loop(rem);
    }
  }
}

/// Detects whether a return-annotation subform mentions result, distinguishing refinement predicates from type args.
[[nodiscard]] AlVal xae_ret_mentions_result_p(auto expr) {
  return xae_ret_mentions_result_loop(al_list(expr));
}

/// Recognizes known refinement predicate head operators to distinguish (list (= x 999)) from invalid (vec (Bogus)).
[[nodiscard]] AlVal xae_ret_pred_head_p(auto p0) {
  return al_and(
    al_is_pair(p0),
    [&]() -> AlVal {
      return al_and(
        al_is_sym(al_head(p0)),
        [&]() -> AlVal {
          return al_and(
            (!al_is_null(al_head(p0))),
            [&]() -> AlVal {
              return [&]() -> AlVal {
                const auto s = al_string_downcase(al_str(al_head(p0)));
                return (al_equal(s, "=") ||
                  al_equal(s, "<") ||
                  al_equal(s, ">") ||
                  al_equal(s, "<=") ||
                  al_equal(s, ">=") ||
                  al_equal(s, "fx=") ||
                  al_equal(s, "fx<") ||
                  al_equal(s, "fx>") ||
                  al_equal(s, "fx<=") ||
                  al_equal(s, "fx>=") ||
                  al_equal(s, "f64=") ||
                  al_equal(s, "f64<") ||
                  al_equal(s, "f64>") ||
                  al_equal(s, "f64<=") ||
                  al_equal(s, "f64>=") ||
                  al_equal(s, "and") ||
                  al_equal(s, "or") ||
                  al_equal(s, "not") ||
                  al_equal(s, "eq") ||
                  al_equal(s, "equal") ||
                  al_equal(s, "null") ||
                  al_equal(s, "pairp") ||
                  al_equal(s, "vecp") ||
                  al_equal(s, "pvecp") ||
                  al_equal(s, "mapp") ||
                  al_equal(s, "numberp") ||
                  al_equal(s, "stringp") ||
                  al_equal(s, "symbolp"));
              }();
            }
          );
        }
      );
    }
  );
}

/// True when a form is headed by the symbol `or`, which spells both a closed union type and a predicate disjunction.
[[nodiscard]] bool xae_or_head_p(auto p0) {
  return (al_is_pair(p0) &&
    al_is_sym(al_head(p0)) &&
    (!al_is_null(al_head(p0))) &&
    al_equal(al_string_downcase(al_str(al_head(p0))), "or"));
}

/// True when every member of a closed union's member list reads as a union member type: `nil` (nullability), a
/// nested closed union per `xae-or-type-expr-p`, or a well-formed type expression.
[[nodiscard]] bool xae_or_members_type_p(auto xs, auto smap, auto tpset) {
  if (al_is_null(xs)) {
    return true;
  } else if (!al_is_pair(xs)) {
    return false;
  } else if (al_is_null(al_head(xs))) {
    return xae_or_members_type_p(al_tail(xs), smap, tpset);
  } else if (xae_or_head_p(al_head(xs))) {
    return (xae_or_type_expr_p(al_head(xs), smap, tpset) &&
      xae_or_members_type_p(al_tail(xs), smap, tpset));
  } else if (al_truthy(xae_type_expr_p(al_head(xs), smap, tpset))) {
    return xae_or_members_type_p(al_tail(xs), smap, tpset);
  } else {
    return false;
  }
}

/// True for a closed-union type expression, so a `-> (list (or i64 str))` annotation is never mistaken for a
/// `(T pred)` return refinement just because `or` also heads refinement predicates. As in the compiler, `nil` members
/// count, so an all-`nil` union such as `(or nil nil)` reads as a union type and type validation rejects it.
[[nodiscard]] bool xae_or_type_expr_p(auto p0, auto smap, auto tpset) {
  return (xae_or_head_p(p0) &&
    (xae_proper_list_len_loop(al_tail(p0), int64_t{0}) >= int64_t{2}) &&
    xae_or_members_type_p(al_tail(p0), smap, tpset));
}

/// Separates a declared return type from an optional refinement predicate attached to a -> annotation: a Wave-T12
/// refinement (an alias such as `Port` or an inline `(i64 r (>= r 0))`) first, then the pre-T12 `(T pred)` shape,
/// whose refined alias base contributes its own predicates too.
[[nodiscard]] AlVal xae_split_ret_refinement(auto rawret, auto smap, auto tpset) {
  const auto t12 = xae_t12_ret_refine(rawret, smap, tpset);
  if (al_is_null(t12)) {
    return xae_t12_ret_alias2(xae_split_ret_refinement_tp(rawret, smap, tpset), smap, tpset);
  } else {
    return t12;
  }
}

/// Separates a declared return type from an optional refinement predicate (T pred) attached to -> annotations. A quoted
/// datum is a singleton type, never a predicate, as the compiler's `xa-split-ret-refinement-tp` reads it, and neither is
/// an element type reaching a refinement spec (`xae-t12-ctr-spec-p`), even one reading `result`.
[[nodiscard]] AlVal xae_split_ret_refinement_tp(auto rawret, auto smap, auto tpset) {
  if (al_is_pair(rawret) && (xae_proper_list_len_loop(rawret, int64_t{0}) == int64_t{2})) {
    const auto t0 = al_head(rawret);
    const auto p0 = al_head(al_tail(rawret));
    const auto res_tp = al_has(tpset, "result");
    const auto res_ty = [&]() -> AlVal {
      const auto ar = xae_lookup_tdecl_arity("result", al_narrow<XaeSymMap>(smap));
      return ((!al_is_null(ar)) && (ar == int64_t{0}));
    }();
    const auto t0_non_atomic = al_and(
      al_is_sym(t0),
      [&]() -> AlVal {
        return al_and(
          (!al_is_null(t0)),
          [&]() -> AlVal {
            return [&]() -> AlVal {
              const auto ts = al_string_downcase(al_str(t0));
              return (al_equal(ts, "values") ||
                al_equal(ts, "fn") ||
                al_equal(ts, "function") ||
                al_equal(ts, "struct") ||
                al_equal(ts, "?") ||
                al_equal(ts, "tuple"));
            }();
          }
        );
      }
    );
    const auto has_res = al_and((!al_truthy(res_tp)), [&]() -> AlVal { return xae_ret_mentions_result_p(p0); });
    if ((!al_truthy(res_tp)) &&
      (!al_truthy(res_ty)) &&
      (!al_truthy(t0_non_atomic)) &&
      al_eq(p0, al_sym("result"))) {
      return al_cons(t0, p0);
    } else if ((!al_is_pair(p0)) || al_truthy(xae_t12_quote_type_p(p0))) {
      return al_cons(rawret, nullptr);
    } else if (al_is_sym(t0) && (!al_is_null(t0))) {
      const auto ts = al_string_downcase(al_str(t0));
      if (al_equal(ts, "values") ||
        al_equal(ts, "fn") ||
        al_equal(ts, "function") ||
        al_equal(ts, "struct") ||
        al_equal(ts, "?") ||
        al_equal(ts, "tuple")) {
        return al_cons(rawret, nullptr);
      } else if (al_equal(ts, "list") ||
        al_equal(ts, "vec") ||
        al_equal(ts, "pvec") ||
        al_equal(ts, "!vec") ||
        al_equal(ts, "map") ||
        al_equal(ts, "!map") ||
        al_equal(ts, "pair") ||
        al_equal(ts, "future")) {
        if ((al_truthy(has_res) ||
            (al_truthy(xae_ret_pred_head_p(p0)) && (!(xae_or_type_expr_p(p0, smap, tpset))))) &&
          (!(al_truthy(xae_t12_ctr_spec_p(rawret, smap, tpset))))) {
          return al_cons(t0, p0);
        } else {
          return al_cons(rawret, nullptr);
        }
      } else {
        const auto ar = xae_lookup_tdecl_arity(ts, al_narrow<XaeSymMap>(smap));
        if ((!al_is_null(ar)) && (ar > int64_t{0})) {
          if ((ar == int64_t{1}) && (!al_truthy(has_res)) && al_truthy(xae_type_expr_p(p0, smap, tpset))) {
            return al_cons(rawret, nullptr);
          } else if (al_truthy(has_res)) {
            return al_cons(t0, p0);
          } else {
            return al_cons(rawret, nullptr);
          }
        } else if (al_truthy(xae_type_expr_p(rawret, smap, tpset))) {
          return al_cons(rawret, nullptr);
        } else {
          return al_cons(t0, p0);
        }
      }
    } else {
      return al_cons(t0, p0);
    }
  } else {
    return al_cons(rawret, nullptr);
  }
}

/// Validates lowercase capability names against Alien's supported capability set.
[[nodiscard]] AlVal xae_cap_name_valid_p(auto low) {
  return (al_equal(low, "io") ||
    al_equal(low, "fs-ro") ||
    al_equal(low, "fs-rw") ||
    al_equal(low, "fs") ||
    al_equal(low, "net") ||
    al_equal(low, "exec") ||
    al_equal(low, "actors") ||
    al_equal(low, "jit") ||
    al_equal(low, "try") ||
    al_equal(low, "dyn") ||
    al_equal(low, "ffi"));
}

/// Validates a single !cap or declared !e annotation on a def header, rejecting the removed !pure annotation.
[[nodiscard]] AlVal xae_check_one_cap(auto sym, auto effset) {
  if (!al_is_sym(sym)) {
    return xae_raise(al_cat("Unknown capability annotation: ", xae_format_sexp(sym)));
  } else {
    const auto raw = al_str(sym);
    if ((al_len(raw) < int64_t{2}) || (!(al_at_c<0>(raw) == int64_t{33}))) {
      return xae_raise(al_cat("Unknown capability annotation: ", raw));
    } else {
      const auto low_full = al_string_downcase(raw);
      const auto low = al_sub(low_full, int64_t{1}, al_len(low_full));
      if (al_equal(low, "pure")) {
        return xae_raise("Capability error: functions are pure by default; !pure is removed");
      } else if (al_truthy(xae_cap_name_valid_p(low))) {
        return low;
      } else if (al_has(effset, low_full)) {
        return low_full;
      } else {
        return xae_raise(al_cat("Unknown capability annotation: ", raw));
      }
    }
  }
}

/// Validates every capability or declared effect-variable symbol inside a parenthesized (!cap1 !e ...) clause.
[[nodiscard]] AlVal xae_check_cap_list_loop(auto xs, auto effset) {
  if (al_is_null(xs)) {
    return true;
  } else if (!al_is_pair(xs)) {
    return xae_raise("Unknown capability annotation: invalid capability list");
  } else {
    (void)(xae_check_one_cap(al_head(xs), effset));
    return xae_check_cap_list_loop(al_tail(xs), effset);
  }
}

/// Validates either a single capability/effect-var symbol or a list of them on a function definition.
[[nodiscard]] AlVal xae_check_cap_spec(auto c0, auto effset) {
  if (al_is_sym(c0)) {
    (void)(xae_check_one_cap(c0, effset));
    return true;
  } else if (al_is_pair(c0)) {
    return xae_check_cap_list_loop(c0, effset);
  } else {
    return xae_raise("Unknown capability annotation: invalid capability spec");
  }
}

/// Consumes and validates an optional capability/effect-var specification immediately before a function's contracts/body.
[[nodiscard]] AlVal xae_split_defun_cap(auto rest, auto effset) {
  if (al_is_pair(rest) && al_is_pair(al_tail(rest))) {
    const auto c0 = al_head(rest);
    if (al_truthy(xae_sym_bang_p(c0)) ||
      (al_is_pair(c0) && al_truthy(xae_sym_bang_p(al_head(c0))))) {
      (void)(xae_check_cap_spec(c0, effset));
      return al_tail(rest);
    } else {
      return rest;
    }
  } else {
    return rest;
  }
}

/// Tail-recursively prepends reversed list elements onto a target list.
template <typename A>
[[nodiscard]] std::vector<A> xae_rev_append(std::vector<A> rxs, std::vector<A> tail) {
  if (al_list_empty(rxs)) {
    return tail;
  } else {
    return xae_rev_append(al_tail(rxs), al_cons(al_head(rxs), tail));
  }
}

/// Peels leading (requires ...), (ensures ...), and (decreases ...) clauses off a function body.
[[nodiscard]] AlVal xae_split_contracts_loop(auto forms, auto reqs_rev, auto ens_rev, auto decs_rev) {
  if (al_is_pair(forms) &&
    al_is_pair(al_tail(forms)) &&
    al_is_pair(al_head(forms)) &&
    al_is_sym(al_head(al_head(forms)))) {
    const auto hd = al_string_downcase(al_str(al_head(al_head(forms))));
    const auto tail = al_tail(al_head(forms));
    if (al_equal(hd, "requires") || al_equal(hd, "ensures") || al_equal(hd, "decreases")) {
      if (!al_truthy(xae_proper_list_p(tail))) {
        return xae_raise("Malformed expression: improper argument list");
      } else if (al_equal(hd, "requires")) {
        return xae_split_contracts_loop(
          al_tail(forms),
          xae_rev_append(tail, reqs_rev),
          ens_rev,
          decs_rev
        );
      } else if (al_equal(hd, "ensures")) {
        return xae_split_contracts_loop(
          al_tail(forms),
          reqs_rev,
          xae_rev_append(tail, ens_rev),
          decs_rev
        );
      } else {
        return xae_split_contracts_loop(
          al_tail(forms),
          reqs_rev,
          ens_rev,
          xae_rev_append(tail, decs_rev)
        );
      }
    } else {
      return std::vector<AlVal>{
        al_reverse(reqs_rev),
        al_reverse(ens_rev),
        al_reverse(decs_rev),
        forms,
      };
    }
  } else {
    return std::vector<AlVal>{
      al_reverse(reqs_rev),
      al_reverse(ens_rev),
      al_reverse(decs_rev),
      forms,
    };
  }
}

/// Recognizes the &rest marker that introduces a function's rest parameter in a def/def-/lambda parameter list.
[[nodiscard]] bool xae_rest_marker_p(auto x) {
  return (al_is_sym(x) && (!al_is_null(x)) && al_equal(al_string_downcase(al_str(x)), "&rest"));
}

/// Checks whether an alias-expanded type expression is a list type, the only annotation a typed &rest binder accepts.
[[nodiscard]] bool xae_list_type_p(auto texpr) {
  if (al_is_sym(texpr)) {
    return ((!al_is_null(texpr)) && al_equal(al_string_downcase(al_str(texpr)), "list"));
  } else if (al_is_pair(texpr) && al_is_sym(al_head(texpr)) && (!al_is_null(al_head(texpr)))) {
    return (al_equal(al_string_downcase(al_str(al_head(texpr))), "list") &&
      al_is_pair(al_tail(texpr)) &&
      al_is_null(al_tail(al_tail(texpr))));
  } else {
    return false;
  }
}

/// Validates a typed &rest binder's annotation: !unique is rejected outright and the expanded type must stay a list type,
/// so the collected rest arguments always keep their (list T) representation.
[[nodiscard]] AlVal xae_validate_rest_type(auto texpr, auto nm, std::string who, auto smap, auto tpset, auto effset) {
  if (al_truthy(xae_type_has_top_bang_p(texpr))) {
    return xae_raise(al_cat("Type error: &rest parameter ", al_str(nm), " in ", who, " cannot be a !unique type"));
  } else {
    const auto et = xae_validate_and_expand_type(texpr, smap, tpset, effset);
    if (xae_list_type_p(et)) {
      return et;
    } else {
      return xae_raise(al_cat("Type error: &rest parameter annotation must be a list type (", al_str(nm), " in ", who, ")"));
    }
  }
}

/// Extracts the single binder that must close a parameter list after &rest, validating a typed
/// (xs (list T)) annotation plus, where the caller admits inline refinements as AOT does, a trailing
/// (xs (list T) pred) predicate; returns the binder name and that predicate (nil when unrefined).
[[nodiscard]] std::tuple<AlVal, AlVal> xae_parse_rest_binder(auto xs, std::string who, auto smap, auto tpset, auto effset, auto allow_pred) {
  if ((!al_is_pair(xs)) || (!al_is_null(al_tail(xs)))) {
    return xae_raise(al_cat("Invalid &rest parameter in ", who, ": &rest expects exactly one trailing parameter"));
  } else {
    const auto p = al_head(xs);
    if (al_is_sym(p) && (!al_is_null(p)) && (!xae_rest_marker_p(p))) {
      return std::make_tuple(p, nullptr);
    } else if (al_is_pair(p) &&
      al_is_sym(al_head(p)) &&
      (!al_is_null(al_head(p))) &&
      al_is_pair(al_tail(p)) &&
      al_is_null(al_tail(al_tail(p))) &&
      (!xae_rest_marker_p(al_head(p)))) {
      (void)(xae_validate_rest_type(al_head(al_tail(p)), al_head(p), who, smap, tpset, effset));
      return std::make_tuple(al_head(p), nullptr);
    } else if (al_truthy(allow_pred) &&
      al_is_pair(p) &&
      al_is_sym(al_head(p)) &&
      (!al_is_null(al_head(p))) &&
      al_is_pair(al_tail(p)) &&
      al_is_pair(al_tail(al_tail(p))) &&
      al_is_null(al_tail(al_tail(al_tail(p)))) &&
      (!xae_rest_marker_p(al_head(p)))) {
      (void)(xae_validate_rest_type(al_head(al_tail(p)), al_head(p), who, smap, tpset, effset));
      return std::make_tuple(al_head(p), al_nth(int64_t{2}, p));
    } else {
      return xae_raise(al_cat("Invalid &rest parameter in ", who, ": expects symbol or (name (list T))", (al_truthy(allow_pred) ? " or (name (list T) pred)" : "")));
    }
  }
}

/// Strips type annotations from parameter or field declarations while validating and expanding types in scope.
[[nodiscard]] XaeSymList xae_strip_param_types_loop(auto xs, std::string who, XaeSymMap smap, XaeStrSet tpset, XaeSymList acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_is_pair(xs)) {
    const auto p = al_head(xs);
    if (al_is_sym(p)) {
      return xae_strip_param_types_loop(al_tail(xs), who, smap, tpset, al_cons(p, acc));
    } else if (al_is_pair(p) &&
      al_is_sym(al_head(p)) &&
      al_is_pair(al_tail(p)) &&
      al_is_null(al_tail(al_tail(p)))) {
      (void)(xae_chk_not_values_type(xae_validate_and_expand_type(al_head(al_tail(p)), smap, tpset, tpset)));
      return xae_strip_param_types_loop(al_tail(xs), who, smap, tpset, al_cons(al_head(p), acc));
    } else {
      return xae_raise(al_cat(who, " expects symbol or (name type), got ", xae_format_sexp(p)));
    }
  } else {
    return xae_raise(al_cat(who, " expects proper list"));
  }
}

/// Extracts bare parameter/field symbol names from an optionally typed declaration list.
[[nodiscard]] XaeSymList xae_strip_param_types(auto xs, std::string who, XaeSymMap smap, XaeStrSet tpset) {
  return xae_strip_param_types_loop(xs, who, smap, tpset, nullptr);
}

/// Parses def parameters of shape x, (x T), or refined (x T pred), validating types/effects and collecting inline requires;
/// returns #(params reqs rest-idx) where rest-idx is the 0-based fixed-param count or -1 when non-variadic.
[[nodiscard]] AlVal xae_parse_params_with_reqs_loop(auto xs, auto who, auto smap, auto tpset, auto effset, auto pacc, auto racc, int64_t idx) {
  if (al_is_null(xs)) {
    return std::vector<AlVal>{al_reverse(pacc), al_reverse(racc), int64_t{-1}};
  } else if (al_is_pair(xs)) {
    const auto p = al_head(xs);
    if (xae_rest_marker_p(p)) {
      const auto [rnm, rpred] = xae_parse_rest_binder(
        al_tail(xs),
        al_narrow<std::string>(who),
        smap,
        tpset,
        effset,
        true
      );
      return std::vector<AlVal>{
        al_reverse(al_cons(rnm, pacc)),
        al_reverse(al_if(al_is_null(rpred), [&]() { return racc; }, [&]() { return al_cons(rpred, racc); })),
        idx,
      };
    } else if (al_is_sym(p)) {
      return xae_parse_params_with_reqs_loop(
        al_tail(xs),
        who,
        smap,
        tpset,
        effset,
        al_cons(p, pacc),
        racc,
        al_fx_add(idx, int64_t{1})
      );
    } else if (al_is_pair(p) &&
      al_is_sym(al_head(p)) &&
      al_is_pair(al_tail(p)) &&
      al_is_null(al_tail(al_tail(p)))) {
      (void)(xae_chk_not_values_type(xae_validate_and_expand_type(al_head(al_tail(p)), smap, tpset, effset)));
      return xae_parse_params_with_reqs_loop(
        al_tail(xs),
        who,
        smap,
        tpset,
        effset,
        al_cons(al_head(p), pacc),
        xae_rev_append(xae_t12_preds_for(al_head(al_tail(p)), smap, tpset, al_head(p)), racc),
        al_fx_add(idx, int64_t{1})
      );
    } else if (al_is_pair(p) &&
      al_is_sym(al_head(p)) &&
      al_is_pair(al_tail(p)) &&
      al_is_pair(al_tail(al_tail(p))) &&
      al_is_null(al_tail(al_tail(al_tail(p))))) {
      (void)(xae_chk_not_values_type(xae_validate_and_expand_type(al_head(al_tail(p)), smap, tpset, effset)));
      return xae_parse_params_with_reqs_loop(
        al_tail(xs),
        who,
        smap,
        tpset,
        effset,
        al_cons(al_head(p), pacc),
        al_cons(al_nth(int64_t{2}, p), xae_rev_append(xae_t12_preds_for(al_head(al_tail(p)), smap, tpset, al_head(p)), racc)),
        al_fx_add(idx, int64_t{1})
      );
    } else if (al_is_pair(p) && (!al_truthy(xae_proper_list_p(p)))) {
      return xae_raise("Malformed expression: improper argument list");
    } else {
      return xae_raise("Invalid parameter specification");
    }
  } else {
    return xae_raise("Malformed argument list");
  }
}

/// Parses lambda/bind/mv-let binders (bare non-nil symbol or (var Type)), rejecting duplicates, malformed entries, and ! unique types;
/// returns (params . rest-idx) where rest-idx is the fixed-param count before &rest or -1 when non-variadic.
[[nodiscard]] AlVal xae_parse_lambda_bind_params_loop(auto xs, auto who, auto smap, auto tpset, auto effset, auto seen, auto acc, int64_t idx) {
  if (al_is_null(xs)) {
    return al_cons(al_reverse(acc), int64_t{-1});
  } else if (al_is_pair(xs)) {
    const auto p = al_head(xs);
    if (xae_rest_marker_p(p) && al_equal(who, "lambda")) {
      const auto [rnm, _rpred] = xae_parse_rest_binder(
        al_tail(xs),
        al_narrow<std::string>(who),
        smap,
        tpset,
        effset,
        nullptr
      );
      const auto nm = rnm;
      const auto key = al_string_downcase(al_str(nm));
      if (al_has(seen, key)) {
        return xae_raise(al_cat("Duplicate parameter ", al_str(nm), " in ", who));
      } else {
        return al_cons(al_reverse(al_cons(nm, acc)), idx);
      }
    } else if (al_is_sym(p) && (!al_is_null(p))) {
      const auto key = al_string_downcase(al_str(p));
      if (al_has(seen, key)) {
        return xae_raise(al_cat("Duplicate ", (al_equal(who, "lambda") ? "parameter " : "variable "), al_str(p), " in ", who));
      } else {
        return xae_parse_lambda_bind_params_loop(
          al_tail(xs),
          who,
          smap,
          tpset,
          effset,
          al_put(seen, key, true),
          al_cons(p, acc),
          al_fx_add(idx, int64_t{1})
        );
      }
    } else if (al_is_pair(p) &&
      al_is_sym(al_head(p)) &&
      (!al_is_null(al_head(p))) &&
      al_is_pair(al_tail(p)) &&
      (al_is_null(al_tail(al_tail(p))) ||
        (al_equal(who, "lambda") &&
          al_is_pair(al_tail(al_tail(p))) &&
          al_is_null(al_tail(al_tail(al_tail(p)))) &&
          al_is_pair(al_nth(int64_t{2}, p))))) {
      const auto nm = al_head(p);
      const auto key = al_string_downcase(al_str(nm));
      if (al_has(seen, key)) {
        return xae_raise(al_cat("Duplicate ", (al_equal(who, "lambda") ? "parameter " : "variable "), al_str(nm), " in ", who));
      } else {
        (void)(xae_chk_not_values_type(xae_validate_type_nobang(al_head(al_tail(p)), smap, tpset, effset)));
        return xae_parse_lambda_bind_params_loop(
          al_tail(xs),
          who,
          smap,
          tpset,
          effset,
          al_put(seen, key, true),
          al_cons(nm, acc),
          al_fx_add(idx, int64_t{1})
        );
      }
    } else {
      return xae_raise(al_cat(who, " expects symbol or (name type), got ", xae_format_sexp(p)));
    }
  } else {
    return xae_raise(al_cat(who, " expects proper list"));
  }
}

/// Extracts validated bare binder symbol names plus the &rest fixed-param count (-1 when non-variadic) from a lambda param list.
[[nodiscard]] AlVal xae_parse_lambda_params_rest(auto xs, auto who, auto smap, auto tpset, auto effset) {
  return xae_parse_lambda_bind_params_loop(
    xs,
    who,
    smap,
    tpset,
    effset,
    AlMap{},
    nullptr,
    int64_t{0}
  );
}

/// Extracts validated bare binder symbol names from a lambda, bind, or mv-let parameter list.
[[nodiscard]] AlVal xae_parse_lambda_bind_params(auto xs, auto who, auto smap, auto tpset, auto effset) {
  return al_head(xae_parse_lambda_params_rest(xs, who, smap, tpset, effset));
}

/// Extracts parameter names, inline refinement predicates, and &rest fixed-param count from a function parameter list.
[[nodiscard]] AlVal xae_parse_params_with_reqs(auto xs, auto who, auto smap, auto tpset, auto effset) {
  return xae_parse_params_with_reqs_loop(
    xs,
    who,
    smap,
    tpset,
    effset,
    nullptr,
    nullptr,
    int64_t{0}
  );
}

/// Runtime type descriptors (mirror of the compiler's normalised types):
///   0 any / 1 i64 (fixnum) / "i64raw" (raw all-i64 struct field: any int64)
///   "int" exact integer (fixnum or BigInt) / "num" any number (fixnum, BigInt or f64)
///   "f64" "bool" "str" "sym" "slice" "f64-vec" "i64-vec" "f32-vec" "i32-vec"
///   "u8-vec" "vec" "pvec" "map" "pid" "pair" "list" "fn" "future" "strbuf"
///   "tup:<N>" fixed-length tuple / "opt:<inner>" nullable type
///   (name-sym . dtype-key-sym)  struct / data type reference
/// Constructs the (name-sym . __dtype:name) runtime type descriptor pair for struct/ADT checks.
[[nodiscard]] std::pair<AlSym, AlSym> xae_struct_pt(std::string s) {
  return std::pair<AlSym, AlSym>{al_sym(s), al_sym(al_cat("__dtype:", s))};
}

/// Normalizes a lowercase atomic type name into the evaluator's compact runtime type descriptor.
[[nodiscard]] AlVal xae_norm_sym_type(auto s) {
  if (al_equal(s, "any") || al_equal(s, "t") || al_equal(s, "nil") || al_equal(s, "_")) {
    return int64_t{0};
  } else if (al_equal(s, "i64") || al_equal(s, "fixnum")) {
    return int64_t{1};
  } else if (al_equal(s, "int")) {
    return "int";
  } else if (al_equal(s, "num") || al_equal(s, "number")) {
    return "num";
  } else if (al_equal(s, "f64") || al_equal(s, "float")) {
    return "f64";
  } else if (al_equal(s, "bool") || al_equal(s, "boolean")) {
    return "bool";
  } else if (al_equal(s, "str") || al_equal(s, "string")) {
    return "str";
  } else if (al_equal(s, "sym") || al_equal(s, "symbol")) {
    return "sym";
  } else if (al_equal(s, "slice") ||
    al_equal(s, "strbuf") ||
    al_equal(s, "f64-vec") ||
    al_equal(s, "i64-vec") ||
    al_equal(s, "f32-vec") ||
    al_equal(s, "i32-vec") ||
    al_equal(s, "u8-vec")) {
    return s;
  } else if (al_equal(s, "vec") || al_equal(s, "vector")) {
    return "vec";
  } else if (al_equal(s, "pvec") ||
    al_equal(s, "map") ||
    al_equal(s, "pid") ||
    al_equal(s, "pair") ||
    al_equal(s, "list") ||
    al_equal(s, "future")) {
    return s;
  } else if (al_equal(s, "fn") || al_equal(s, "function")) {
    return "fn";
  } else {
    return xae_struct_pt(al_narrow<std::string>(s));
  }
}

/// Normalizes an atomic type name in a program's declaration scope. An explicit user `struct` or `data`
/// declaration named `num` or `number` shadows the Wave-T11 numeric builtin, exactly as a `(type Num i64)`
/// alias already does and as the compiler and `lib/semver.aln` expect; every other name is unaffected.
[[nodiscard]] AlVal xae_norm_sym_type_in(std::string s, auto smap) {
  if (al_has(smap, al_sym(al_cat("__nt_erased:", s)))) {
    return al_get(smap, al_sym(al_cat("__nt_erased:", s)));
  } else if ((al_equal(s, "num") || al_equal(s, "number")) &&
    (!(al_is_null(al_get(smap, al_sym(al_cat("__typ_decl:", s))))))) {
    return xae_struct_pt(s);
  } else {
    return xae_norm_sym_type(s);
  }
}

/// Checks whether a runtime descriptor value is a string starting with the given prefix (zero substring allocation).
[[nodiscard]] bool xae_str_pfx_p(auto s, std::string pfx) {
  return (al_is_str(s) && al_string_eq_at(s, int64_t{0}, pfx));
}

/// Recovers the inner runtime descriptor of an "opt:<inner>" nullable descriptor, mirroring xae-type-ok-p's decoding.
[[nodiscard]] AlVal xae_opt_inner_pt(std::string pt) {
  const auto in_s = al_sub(pt, int64_t{4}, al_len(pt));
  if (al_equal(in_s, "i64")) {
    return int64_t{1};
  } else if ((al_len(in_s) > int64_t{7}) && al_equal(al_sub(in_s, int64_t{0}, int64_t{7}), "struct:")) {
    return xae_struct_pt(al_sub(in_s, int64_t{7}, al_len(in_s)));
  } else {
    return in_s;
  }
}

/// Recognizes a closed-union (or m ...) runtime descriptor, distinct from (name . __dtype:name) struct pairs.
[[nodiscard]] bool xae_or_pt_p(auto pt) {
  return (al_is_pair(pt) && al_eq(al_head(pt), al_sym("or")) && al_is_pair(al_tail(pt)));
}

/// Recognizes a nullable closed-union (opt or m ...) runtime descriptor.
[[nodiscard]] bool xae_opt_pt_p(auto pt) {
  return (al_is_pair(pt) && al_eq(al_head(pt), al_sym("opt")) && al_is_pair(al_tail(pt)));
}

/// Recognizes either union descriptor flavour so diagnostics can print a readable expected type.
[[nodiscard]] bool xae_union_pt_p(auto pt) {
  return (xae_or_pt_p(pt) || xae_opt_pt_p(pt));
}

/// Tests membership of a normalized descriptor in a member list by value equality (union deduplication).
[[nodiscard]] bool xae_pt_member_p(auto pt, auto xs) {
  return (al_is_pair(xs) && (al_equal(pt, al_head(xs)) || xae_pt_member_p(pt, al_tail(xs))));
}

/// Map-backed O(N) union descriptor deduplication preserving first-occurrence declaration order.
// local
[[nodiscard]] AlVal xae_pt_dedup_seen(auto xs, auto seen, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto x = al_head(xs);
    if (al_has(seen, x)) {
      return xae_pt_dedup_seen(al_tail(xs), seen, acc);
    } else {
      return xae_pt_dedup_seen(al_tail(xs), al_put(seen, x, true), al_cons(x, acc));
    }
  }
}

/// Seed a deduplication map from an initial reversed accumulator list.
// local
[[nodiscard]] AlVal xae_pt_seed_seen(auto xs, auto seen) {
  if (al_is_null(xs)) {
    return seen;
  } else {
    return xae_pt_seed_seen(al_tail(xs), al_put(seen, al_head(xs), true));
  }
}

/// Deduplicates union member descriptors while preserving their declaration order.
[[nodiscard]] AlVal xae_pt_dedup(auto xs, auto acc) {
  return xae_pt_dedup_seen(xs, xae_pt_seed_seen(acc, AlMap{}), acc);
}

/// Detects a union member that imposes no runtime check, which makes the whole union unchecked.
[[nodiscard]] bool xae_pts_any_trivial_p(auto pts) {
  return (al_is_pair(pts) && (xae_pt_trivial_p(al_head(pts)) || xae_pts_any_trivial_p(al_tail(pts))));
}

/// Normalizes a (? T) inner descriptor into the union member list, reporting the hoisted nullability separately.
[[nodiscard]] AlVal xae_union_add_member(auto nt, auto opt, auto acc) {
  if (xae_or_pt_p(nt)) {
    return al_cons(opt, xae_rev_append(al_tail(nt), acc));
  } else if (xae_opt_pt_p(nt)) {
    return al_cons(true, xae_rev_append(al_tail(al_tail(nt)), acc));
  } else if (al_is_str(nt) && xae_str_pfx_p(nt, "opt:")) {
    return al_cons(true, al_cons(xae_opt_inner_pt(al_narrow<std::string>(nt)), acc));
  } else {
    return al_cons(opt, al_cons(nt, acc));
  }
}

/// Normalizes every closed-union member, flattening nested unions and hoisting nil/(? T) members into one optional flag.
[[nodiscard]] AlVal xae_norm_union_members(auto ms, auto tpset, auto smap, auto opt, auto acc) {
  if (al_is_null(ms)) {
    return al_cons(opt, al_reverse(acc));
  } else {
    const auto m = al_head(ms);
    if (al_is_null(m) || (al_is_sym(m) && al_equal(al_string_downcase(al_str(m)), "nil"))) {
      return xae_norm_union_members(al_tail(ms), tpset, smap, true, acc);
    } else {
      const auto pr = xae_union_add_member(xae_norm_type(m, tpset, smap), opt, acc);
      return xae_norm_union_members(al_tail(ms), tpset, smap, al_head(pr), al_tail(pr));
    }
  }
}

/// Builds the runtime descriptor of a closed union: an unchecked 0 when any member is unchecked, the bare member when
/// one survives deduplication, and an (or ...) / nullable (opt or ...) descriptor otherwise.
[[nodiscard]] AlVal xae_norm_union_type(auto ms, auto tpset, auto smap) {
  const auto pr = xae_norm_union_members(ms, tpset, smap, nullptr, nullptr);
  const auto opt = al_head(pr);
  const auto mems = xae_pt_dedup(al_tail(pr), nullptr);
  if (al_is_null(mems)) {
    return int64_t{0};
  } else if (xae_pts_any_trivial_p(mems)) {
    return int64_t{0};
  } else if (al_is_null(al_tail(mems))) {
    if (al_truthy(opt)) {
      return xae_norm_opt_type(al_head(mems));
    } else {
      return al_head(mems);
    }
  } else if (al_truthy(opt)) {
    return al_cons(al_sym("opt"), al_cons(al_sym("or"), mems));
  } else {
    return al_cons(al_sym("or"), mems);
  }
}

/// Normalizes the inner runtime descriptor of an optional (? T) type, collapsing nested optionals and preserving nil-compatible types.
[[nodiscard]] AlVal xae_norm_opt_type(auto inner) {
  if (al_equal(inner, int64_t{0}) || al_equal(inner, "bool") || al_equal(inner, "list")) {
    return inner;
  } else if (al_equal(inner, int64_t{1})) {
    return "opt:i64";
  } else if (xae_str_pfx_p(inner, "opt:")) {
    return inner;
  } else if (al_is_str(inner)) {
    return al_cat("opt:", inner);
  } else if (xae_or_pt_p(inner)) {
    return al_cons(al_sym("opt"), inner);
  } else if (xae_opt_pt_p(inner)) {
    return inner;
  } else if (al_is_pair(inner)) {
    return al_cat("opt:struct:", al_str(al_head(inner)));
  } else {
    return int64_t{0};
  }
}

/// Normalizes a surface type expression (expanding aliases, stripping !, and erasing generic type params) into a runtime descriptor.
[[nodiscard]] AlVal xae_norm_type(auto typ0, auto tpset, auto smap) {
  const auto typ = xae_expand_type(typ0, smap, tpset, AlMap{}, AlMap{});
  if (al_is_null(typ)) {
    return int64_t{0};
  } else if (al_is_sym(typ)) {
    const auto s = al_string_downcase(al_str(typ));
    if ((al_len(s) > int64_t{1}) &&
      ((al_at_c<0>(s) == int64_t{33}) ||
        ((al_at_c<0>(s) == int64_t{38}) &&
          al_has(smap, al_sym(al_cat("__nt_erased:", al_sub(s, int64_t{1}, al_len(s)))))))) {
      return xae_norm_sym_type_in(al_sub(s, int64_t{1}, al_len(s)), smap);
    } else if (al_has(tpset, s)) {
      return int64_t{0};
    } else {
      return xae_norm_sym_type_in(s, smap);
    }
  } else if (al_is_pair(typ) && al_is_sym(al_head(typ))) {
    const auto hs = xae_unbang_type_str(al_head(typ));
    if (al_truthy(xae_t12_quote_type_p(typ))) {
      return xae_t12_singleton_pt(typ);
    } else if (al_equal(hs, "record")) {
      return xae_t15_norm_record(typ, tpset, smap);
    } else if (al_truthy(xae_t12_refine_p(typ, smap, tpset))) {
      return xae_norm_type(al_head(typ), tpset, smap);
    } else if (al_equal(hs, "vec")) {
      const auto as = al_tail(typ);
      if (!(xae_proper_list_len_loop(as, int64_t{0}) == int64_t{2})) {
        return "vec";
      } else if (al_is_pair(al_head(al_tail(as)))) {
        return xae_t21_norm_vec_len("vec", al_head(al_tail(as)));
      } else if (al_truthy(xae_t12_len_sym_p(al_head(al_tail(as))))) {
        return xae_t12_lenvar_pt("vec", al_head(al_tail(as)));
      } else if (al_truthy(xae_vec_len_ok_p(al_head(al_tail(as))))) {
        return al_cat("vecn:", al_str(al_head(al_tail(as))));
      } else {
        return "vec";
      }
    } else if (al_truthy(xae_typed_vec_head_p(hs))) {
      const auto as = al_tail(typ);
      if (!(xae_proper_list_len_loop(as, int64_t{0}) == int64_t{1})) {
        return hs;
      } else if (al_is_pair(al_head(as))) {
        return xae_t21_norm_vec_len(hs, al_head(as));
      } else if (al_truthy(xae_t12_len_sym_p(al_head(as)))) {
        return xae_t12_lenvar_pt(hs, al_head(as));
      } else if (al_truthy(xae_vec_len_ok_p(al_head(as)))) {
        return al_cat(xae_typed_vec_pfx(hs), al_str(al_head(as)));
      } else {
        return hs;
      }
    } else if (al_equal(hs, "pvec") ||
      al_equal(hs, "list") ||
      al_equal(hs, "map") ||
      al_equal(hs, "pair") ||
      al_equal(hs, "future")) {
      return hs;
    } else if (al_equal(hs, "pid")) {
      return "pid";
    } else if (al_equal(hs, "or")) {
      return xae_norm_union_type(al_tail(typ), tpset, smap);
    } else if (al_equal(hs, "fn") || al_equal(hs, "function")) {
      return "fn";
    } else if (al_equal(hs, "values")) {
      return int64_t{0};
    } else if (al_equal(hs, "tuple")) {
      const auto n = xae_proper_list_len_loop(al_tail(typ), int64_t{0});
      if (n >= int64_t{1}) {
        return al_cat("tup:", al_str(n));
      } else {
        return int64_t{0};
      }
    } else if (al_equal(hs, "?")) {
      return xae_norm_opt_type(al_if(al_is_pair(al_tail(typ)), [&]() { return xae_norm_type(al_head(al_tail(typ)), tpset, smap); }, [&]() { return int64_t{0}; }));
    } else if (al_equal(hs, "struct") && al_is_pair(al_tail(typ)) && al_is_sym(al_head(al_tail(typ)))) {
      return xae_struct_pt(al_string_downcase(al_str(al_head(al_tail(typ)))));
    } else if (al_equal(hs, "dyn")) {
      return xae_t18b_norm_dyn(typ, smap);
    } else if (al_has(smap, al_sym(al_cat("__nt_erased:", hs)))) {
      return al_get(smap, al_sym(al_cat("__nt_erased:", hs)));
    } else if (al_truthy(xae_t21a_sym_amp_p(al_head(typ))) &&
      al_has(smap, al_sym(al_cat("__nt_erased:", al_sub(hs, int64_t{1}, al_len(hs)))))) {
      return al_get(smap, al_sym(al_cat("__nt_erased:", al_sub(hs, int64_t{1}, al_len(hs)))));
    } else {
      return xae_struct_pt(hs);
    }
  } else {
    return int64_t{0};
  }
}

/// Return-type marker of a declared `-> T`: the normalised type, or "any" for a declared type that needs no check
/// (any/t/nil/bool-like) so the function still truncates its result to ONE value like the compiled modes do;
/// `-> (values ...)` declares multiple results and keeps them (marker nil).
/// Recognizes a (values ...) return-type annotation so multiple return values are not truncated.
[[nodiscard]] AlVal xae_values_type_p(auto typ) {
  return (al_is_pair(typ) &&
    al_is_sym(al_head(typ)) &&
    al_equal(al_string_downcase(al_str(al_head(typ))), "values"));
}

/// Produces the return-type check marker for a def -> annotation, truncating 1-slot (values T) and preserving multi-slot values.
[[nodiscard]] AlVal xae_ret_marker(auto typ0, auto tpset, auto smap) {
  const auto typ = xae_expand_type(typ0, smap, tpset, AlMap{}, AlMap{});
  if (al_truthy(xae_values_type_p(typ))) {
    const auto slots = al_tail(typ);
    if (al_is_pair(slots) && al_is_null(al_tail(slots))) {
      return "any";
    } else {
      return nullptr;
    }
  } else {
    const auto nt = xae_norm_type(typ, tpset, smap);
    if (al_equal(nt, int64_t{0})) {
      return "any";
    } else {
      return nt;
    }
  }
}

/// Normalizes a list of surface return types into runtime descriptors for multi-value lambda return slot checks.
[[nodiscard]] AlVal xae_norm_types_list(auto ts, auto tpset, auto smap, auto acc) {
  if (al_is_null(ts)) {
    return al_reverse(acc);
  } else {
    return xae_norm_types_list(
      al_tail(ts),
      tpset,
      smap,
      al_cons(xae_norm_type(al_head(ts), tpset, smap), acc)
    );
  }
}

/// Produces the return-type check marker for a lambda -> annotation, matching 74277df AOT: plain normalized type
/// (or "any" for truncation) on single -> T and 1-slot (values T), and (mv pt0 ...) on guarded 2+-slot (values ...).
[[nodiscard]] AlVal xae_lam_ret_marker(auto typ0, auto tpset, auto smap) {
  const auto typ = xae_expand_type(typ0, smap, tpset, AlMap{}, AlMap{});
  if (al_truthy(xae_values_type_p(typ))) {
    const auto slots = al_tail(typ);
    if (!al_is_pair(slots)) {
      return nullptr;
    } else if (al_is_null(al_tail(slots))) {
      const auto nt = xae_norm_type(al_head(slots), tpset, smap);
      if (al_equal(nt, int64_t{0})) {
        return "any";
      } else {
        return nt;
      }
    } else {
      const auto pts = xae_norm_types_list(slots, tpset, smap, nullptr);
      if (al_truthy(xae_list_all_p(xae_pt_trivial_p, pts))) {
        return nullptr;
      } else {
        return al_cons(al_sym("mv"), pts);
      }
    }
  } else {
    const auto nt = xae_norm_type(typ, tpset, smap);
    if (al_equal(nt, int64_t{0})) {
      return "any";
    } else {
      return nt;
    }
  }
}

/// Checks whether an integer fits in signed 64-bit two's-complement raw i64 range.
[[nodiscard]] AlVal xae_fix64p(auto v) {
  return (al_is_int(v) &&
    (!al_is_f64(v)) &&
    (v >= int64_t{-9223372036854775807LL-1}) &&
    (v <= int64_t{9223372036854775807LL}));
}

/// Parses an unsigned decimal integer suffix starting at index i in s, returning -1 on non-digits or fixnum overflow.
[[nodiscard]] int64_t xae_parse_uint_loop(std::string s, int64_t i, int64_t n, int64_t acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto c = al_at(s, i);
    if ((c >= int64_t{48}) && (c <= int64_t{57})) {
      const auto d = al_fx_sub(c, int64_t{48});
      if ((acc > int64_t{115292150460684697LL}) ||
        ((acc == int64_t{115292150460684697LL}) && (d > int64_t{5}))) {
        return int64_t{-1};
      } else {
        return xae_parse_uint_loop(
          s,
          al_fx_add(i, int64_t{1}),
          n,
          al_fx_add(al_fx_mul(acc, int64_t{10}), d)
        );
      }
    } else {
      return int64_t{-1};
    }
  }
}

/// Returns the raw-struct kind ('raw-i64 or 'raw-f64) for a struct tag symbol in smap, or nil for boxed structs and other values.
[[nodiscard]] AlVal xae_raw_struct_kind(auto tag, auto smap) {
  if (al_is_sym(tag)) {
    return al_get(smap, al_sym(al_cat("__raw_tag:", al_str(tag))));
  } else {
    return nullptr;
  }
}

/// Checks whether every field slot [i..nf] of a raw-i64 or raw-f64 struct vector satisfies its unboxed field representation.
[[nodiscard]] bool xae_raw_struct_fields_ok_p(std::vector<AlVal> v, int64_t i, int64_t nf, AlSym rkind) {
  if (i > nf) {
    return true;
  } else if (al_eq(rkind, al_sym("raw-i64"))) {
    return (al_truthy(xae_fix64p(al_at(v, i))) &&
      xae_raw_struct_fields_ok_p(v, al_fx_add(i, int64_t{1}), nf, rkind));
  } else if (al_eq(rkind, al_sym("raw-f64"))) {
    return (al_is_f64(al_at(v, i)) &&
      xae_raw_struct_fields_ok_p(v, al_fx_add(i, int64_t{1}), nf, rkind));
  } else {
    return true;
  }
}

/// Succeeds when a value satisfies at least one member of a closed union, mirroring the compiled union guard.
[[nodiscard]] bool xae_union_ok_p(auto ms, auto v, auto smap) {
  return (al_is_pair(ms) &&
    (al_truthy(xae_type_ok_p(al_head(ms), v, smap)) || xae_union_ok_p(al_tail(ms), v, smap)));
}

/// Collect rendered union member names in O(N) time for `xae-union-name`.
// local
[[nodiscard]] AlVal xae_union_name_parts(auto ms, auto acc) {
  if (al_is_null(ms)) {
    return al_reverse(acc);
  } else {
    return xae_union_name_parts(al_tail(ms), al_cons(xae_type_expected_name(al_head(ms)), acc));
  }
}

/// Joins union member names with " | " so a failed union guard can name every accepted alternative.
[[nodiscard]] std::string xae_union_name(auto ms, std::string acc) {
  const auto joined = al_string_join(xae_union_name_parts(ms, nullptr), " | ");
  if (al_equal(acc, "")) {
    return joined;
  } else if (al_equal(joined, "")) {
    return acc;
  } else {
    return al_cat(acc, " | ", joined);
  }
}

/// Renders a normalized runtime descriptor as the readable type name used in union type-error diagnostics
/// ("i64 | str", "(? (i64 | str))"), falling back to the descriptor's own spelling for atomic types.
[[nodiscard]] std::string xae_type_expected_name(auto pt) {
  if (al_is_null(pt)) {
    return "any";
  } else if (al_equal(pt, int64_t{0})) {
    return "any";
  } else if (al_equal(pt, int64_t{1})) {
    return "i64";
  } else if (al_equal(pt, "i64raw")) {
    return "i64";
  } else if (xae_or_pt_p(pt)) {
    return xae_union_name(al_tail(pt), "");
  } else if (xae_opt_pt_p(pt)) {
    return al_cat("(? (", xae_type_expected_name(al_tail(pt)), "))");
  } else if (al_is_pair(pt)) {
    return al_str(al_head(pt));
  } else if (al_truthy(xae_t21_vlin_pt_p(pt))) {
    return xae_t21_vlin_pt_name(pt);
  } else if (xae_str_pfx_p(pt, "vecn:")) {
    return al_cat("(vec _ ", al_sub(pt, int64_t{5}, al_len(pt)), ")");
  } else if (xae_str_pfx_p(pt, "f64vn:")) {
    return al_cat("(f64-vec ", al_sub(pt, int64_t{6}, al_len(pt)), ")");
  } else if (xae_str_pfx_p(pt, "i64vn:")) {
    return al_cat("(i64-vec ", al_sub(pt, int64_t{6}, al_len(pt)), ")");
  } else if (xae_str_pfx_p(pt, "f32vn:")) {
    return al_cat("(f32-vec ", al_sub(pt, int64_t{6}, al_len(pt)), ")");
  } else if (xae_str_pfx_p(pt, "i32vn:")) {
    return al_cat("(i32-vec ", al_sub(pt, int64_t{6}, al_len(pt)), ")");
  } else if (xae_str_pfx_p(pt, "u8vn:")) {
    return al_cat("(u8-vec ", al_sub(pt, int64_t{5}, al_len(pt)), ")");
  } else if (xae_str_pfx_p(pt, "opt:")) {
    return al_cat("(? ", xae_type_expected_name(xae_opt_inner_pt(al_narrow<std::string>(pt))), ")");
  } else if (xae_str_pfx_p(pt, "tup:")) {
    return al_cat("(tuple ", al_sub(pt, int64_t{4}, al_len(pt)), ")");
  } else if (xae_str_pfx_p(pt, "sym:")) {
    return al_cat("'", al_sub(pt, int64_t{4}, al_len(pt)));
  } else if (xae_str_pfx_p(pt, "rec:")) {
    return al_sub(pt, int64_t{4}, al_len(pt));
  } else if (xae_str_pfx_p(pt, "dyn:")) {
    return al_cat("(dyn ", al_sub(pt, int64_t{4}, al_len(pt)), ")");
  } else if (al_truthy(xae_t12_lenvar_pt_p(pt))) {
    return xae_t12_lenvar_name(pt);
  } else if (al_is_str(pt)) {
    return al_narrow<std::string>(pt);
  } else {
    return "any";
  }
}

/// Evaluates a normalized runtime type guard against a value, matching AOT struct, ADT, tuple, future, optional, and i64 checks.
[[nodiscard]] AlVal xae_type_ok_p(auto pt, auto v, auto smap) {
  if (al_truthy(xae_t21_ret_pt_p(pt))) {
    return xae_t21_ret_ok_p(pt, v);
  } else if (al_equal(pt, int64_t{0})) {
    return true;
  } else if (al_equal(pt, "any")) {
    return true;
  } else if (al_equal(pt, int64_t{1})) {
    return al_and(al_is_int(v), [&]() -> AlVal { return xae_fix61p(v); });
  } else if (al_equal(pt, "int")) {
    return (al_is_int(v) && (!al_is_f64(v)));
  } else if (al_equal(pt, "num")) {
    return (al_is_f64(v) || al_is_int(v));
  } else if (xae_or_pt_p(pt)) {
    return xae_union_ok_p(al_tail(pt), v, smap);
  } else if (xae_opt_pt_p(pt)) {
    return al_or(al_is_null(v), [&]() -> AlVal { return xae_type_ok_p(al_tail(pt), v, smap); });
  } else if (al_is_pair(pt)) {
    const auto st = al_get(smap, al_head(pt));
    if ((!al_is_null(st)) && al_is_sym(al_head(st))) {
      const auto rk = xae_raw_struct_kind(al_head(st), smap);
      if (al_is_null(rk)) {
        return al_and(
          xae_plain_vec_p(v),
          [&]() -> AlVal {
            return ((al_len(v) == al_fx_add(al_tail(st), int64_t{1})) && al_eq(al_at_c<0>(v), al_head(st)));
          }
        );
      } else {
        return al_and(
          xae_raw_struct_p(v),
          [&]() -> AlVal {
            return al_and(
              al_eq(xae_raw_struct_rkind(v), rk),
              [&]() -> AlVal {
                return [&]() -> AlVal {
                  const auto iv = xae_raw_struct_inner(v);
                  return ((al_len(iv) == al_fx_add(al_tail(st), int64_t{1})) &&
                    al_eq(al_at_c<0>(iv), al_head(st)) &&
                    xae_raw_struct_fields_ok_p(iv, int64_t{1}, al_tail(st), rk));
                }();
              }
            );
          }
        );
      }
    } else {
      const auto dt = al_get(smap, al_tail(pt));
      if (al_is_null(dt)) {
        return true;
      } else {
        return al_and(
          xae_plain_vec_p(v),
          [&]() -> AlVal {
            return al_and(
              (al_len(v) >= int64_t{1}),
              [&]() -> AlVal {
                return [&]() -> AlVal {
                  const auto tg = al_at_c<0>(v);
                  return al_and(
                    al_is_int(tg),
                    [&]() -> AlVal {
                      return al_and(
                        xae_fix61p(tg),
                        [&]() -> AlVal {
                          return ((tg >= al_head(dt)) && (tg < al_fx_add(al_head(dt), al_tail(dt))));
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
    }
  } else if (al_equal(pt, "f64")) {
    return al_is_f64(v);
  } else if (al_equal(pt, "str")) {
    return al_is_str(v);
  } else if (al_equal(pt, "sym")) {
    return al_is_sym(v);
  } else if (al_equal(pt, "bool")) {
    return true;
  } else if (al_equal(pt, "list")) {
    return (al_is_null(v) || al_is_pair(v));
  } else if (al_equal(pt, "pair")) {
    return al_is_pair(v);
  } else if (al_equal(pt, "fn")) {
    return al_and(functionp(v), [&]() -> AlVal { return (!al_truthy(xae_futurep(v))); });
  } else if (al_equal(pt, "future")) {
    return xae_futurep(v);
  } else if (al_equal(pt, "vec")) {
    return xae_vecp(v);
  } else if (al_equal(pt, "pvec")) {
    return al_and(xae_plain_vec_p(v), [&]() -> AlVal { return al_is_vec(v); });
  } else if (al_equal(pt, "map")) {
    return xae_mapp(v);
  } else if (al_equal(pt, "slice")) {
    return slicep(v);
  } else if (al_equal(pt, "pid")) {
    return al_is_pid(v);
  } else if (al_equal(pt, "i64-vec")) {
    return al_is_vec(v);
  } else if (al_equal(pt, "f32-vec")) {
    return al_is_vec(v);
  } else if (al_equal(pt, "i32-vec")) {
    return al_is_vec(v);
  } else if (al_equal(pt, "u8-vec")) {
    return al_is_vec(v);
  } else if (al_equal(pt, "strbuf")) {
    return strbufp(v);
  } else if (al_equal(pt, "f64-vec")) {
    return al_is_vec(v);
  } else if (al_equal(pt, "i64raw")) {
    return xae_fix64p(v);
  } else if (al_truthy(xae_t21_vlin_pt_p(pt))) {
    return xae_t21_vlin_kind_ok_p(pt, v);
  } else if (xae_str_pfx_p(pt, "vecn:")) {
    const auto n = xae_parse_uint_loop(al_narrow<std::string>(pt), int64_t{5}, al_len(pt), int64_t{0});
    return al_and(
      (n >= int64_t{0}),
      [&]() -> AlVal {
        return al_and(xae_plain_vec_p(v), [&]() -> AlVal { return (al_len(v) == n); });
      }
    );
  } else if (xae_str_pfx_p(pt, "f64vn:")) {
    const auto n = xae_parse_uint_loop(al_narrow<std::string>(pt), int64_t{6}, al_len(pt), int64_t{0});
    return ((n >= int64_t{0}) && al_is_vec(v) && (al_len(v) == n));
  } else if (xae_str_pfx_p(pt, "i64vn:")) {
    const auto n = xae_parse_uint_loop(al_narrow<std::string>(pt), int64_t{6}, al_len(pt), int64_t{0});
    return ((n >= int64_t{0}) && al_is_vec(v) && (al_len(v) == n));
  } else if (xae_str_pfx_p(pt, "f32vn:")) {
    const auto n = xae_parse_uint_loop(al_narrow<std::string>(pt), int64_t{6}, al_len(pt), int64_t{0});
    return ((n >= int64_t{0}) && al_is_vec(v) && (al_len(v) == n));
  } else if (xae_str_pfx_p(pt, "i32vn:")) {
    const auto n = xae_parse_uint_loop(al_narrow<std::string>(pt), int64_t{6}, al_len(pt), int64_t{0});
    return ((n >= int64_t{0}) && al_is_vec(v) && (al_len(v) == n));
  } else if (xae_str_pfx_p(pt, "u8vn:")) {
    const auto n = xae_parse_uint_loop(al_narrow<std::string>(pt), int64_t{5}, al_len(pt), int64_t{0});
    return ((n >= int64_t{0}) && al_is_vec(v) && (al_len(v) == n));
  } else if (xae_str_pfx_p(pt, "sym:")) {
    return xae_t12_singleton_ok_p(pt, v);
  } else if (xae_str_pfx_p(pt, "rec:")) {
    return xae_t15_rec_ok_p(pt, v, smap);
  } else if (xae_str_pfx_p(pt, "dyn:")) {
    return xae_t18b_dyn_ok_p(pt, v, smap);
  } else if (al_truthy(xae_t12_lenvar_pt_p(pt))) {
    return xae_type_ok_p(xae_t12_lenvar_head(pt), v, smap);
  } else if (al_is_str(pt) &&
    (al_len(pt) > int64_t{4}) &&
    al_equal(al_sub(pt, int64_t{0}, int64_t{4}), "tup:")) {
    const auto tn = xae_parse_uint_loop(al_narrow<std::string>(pt), int64_t{4}, al_len(pt), int64_t{0});
    return al_and(
      (tn >= int64_t{1}),
      [&]() -> AlVal {
        return al_and(xae_plain_vec_p(v), [&]() -> AlVal { return (al_len(v) == tn); });
      }
    );
  } else if (al_is_str(pt) &&
    (al_len(pt) > int64_t{4}) &&
    al_equal(al_sub(pt, int64_t{0}, int64_t{4}), "opt:")) {
    if (al_is_null(v)) {
      return true;
    } else {
      const auto in_s = al_sub(pt, int64_t{4}, al_len(pt));
      if (al_equal(in_s, "i64")) {
        return xae_type_ok_p(int64_t{1}, v, smap);
      } else if ((al_len(in_s) > int64_t{7}) && al_equal(al_sub(in_s, int64_t{0}, int64_t{7}), "struct:")) {
        return xae_type_ok_p(xae_struct_pt(al_sub(in_s, int64_t{7}, al_len(in_s))), v, smap);
      } else {
        return xae_type_ok_p(in_s, v, smap);
      }
    }
  } else {
    return true;
  }
}

/// Recognizes the Wave-T12 descriptors (singleton symbol literals and length-indexed vectors) whose guard failure
/// names the expected and the actual type, like a union, instead of the bare "Runtime type error".
[[nodiscard]] bool xae_t12_named_pt_p(auto pt) {
  return (xae_str_pfx_p(pt, "sym:") || al_truthy(xae_t12_lenvar_pt_p(pt)));
}

/// Recognizes the Wave-T11 exact-numeric descriptors (int, num and their nullable forms), whose guard failures report
/// "Type error: expected <name>, got <name>" like a union instead of the bare "Runtime type error".
[[nodiscard]] bool xae_exact_num_pt_p(auto pt) {
  return (al_equal(pt, "int") ||
    al_equal(pt, "num") ||
    al_equal(pt, "opt:int") ||
    al_equal(pt, "opt:num"));
}

/// Checks all typed call arguments against parameter descriptors, fast-pathing `any` (0) and `i64` (1) inline.
[[nodiscard]] AlVal xae_check_ptypes(auto pts, auto vals, auto smap, auto cname) {
  if (al_is_null(pts) || al_is_null(vals)) {
    return true;
  } else {
    const auto pt = al_head(pts);
    const auto v = al_head(vals);
    if (al_eq(pt, int64_t{0}) ||
      (al_eq(pt, int64_t{1}) && al_truthy(fixnump(v))) ||
      al_truthy(xae_type_ok_p(pt, v, smap))) {
      return xae_check_ptypes(al_tail(pts), al_tail(vals), smap, cname);
    } else if (al_equal(pt, int64_t{1})) {
      if (al_is_int(v) && (!al_is_f64(v))) {
        return xae_raise("i64 overflow: value is outside the 61-bit i64 range (-1152921504606846976 to 1152921504606846975)");
      } else {
        return xae_raise(al_cat("Type error: expected i64, got ", xae_type_name(v)));
      }
    } else if (al_equal(pt, "i64raw")) {
      if (al_is_int(v) && (!al_is_f64(v))) {
        return xae_raise("i64 overflow: value is outside the 64-bit raw i64 range (-9223372036854775808 to 9223372036854775807)");
      } else {
        return xae_raise(al_cat("Type error: expected i64, got ", xae_type_name(v)));
      }
    } else if (xae_union_pt_p(pt) || xae_exact_num_pt_p(pt) || xae_t12_named_pt_p(pt)) {
      return xae_raise(al_cat("Type error: expected ", xae_type_expected_name(pt), ", got ", xae_type_name(v)));
    } else {
      return xae_raise("Runtime type error");
    }
  }
}

/// Checks a typed lambda's arguments: any failure raises compiled code's newline-free
/// "Type error: lambda parameter <name> failed runtime type check".
[[nodiscard]] AlVal xae_check_lam_ptypes(auto names, auto pts, auto vals, auto smap) {
  if (al_is_null(pts) || al_is_null(vals) || (!al_is_pair(names))) {
    return true;
  } else if (al_truthy(xae_type_ok_p(al_head(pts), al_head(vals), smap))) {
    return xae_check_lam_ptypes(al_tail(names), al_tail(pts), al_tail(vals), smap);
  } else {
    return xae_raise_nonl(al_cat("Type error: lambda parameter ", al_str(al_head(names)), " failed runtime type check"));
  }
}

/// Compiled lambdas support at most 8 return values: reject a lambda's `-> (values ...)` return type (after alias expansion)
/// with more slots at load time like the compiler, also in code that never runs (a def's declared type is not limited).
[[nodiscard]] AlVal xae_check_ret_values_arity(auto typ, auto smap, auto tpset) {
  const auto x = xae_expand_type(typ, smap, tpset, AlMap{}, AlMap{});
  if (al_truthy(xae_values_type_p(x)) &&
    (xae_proper_list_len_loop(al_tail(x), int64_t{0}) > int64_t{8})) {
    return xae_raise("values: more than 8 return values not supported");
  } else {
    return true;
  }
}

/// Recognizes a multi-value lambda return descriptor (mv pt0 pt1 ...), distinct from (struct-name . __dtype:name) pairs.
[[nodiscard]] bool xae_mv_pt_p(auto pt) {
  return (al_is_pair(pt) && al_eq(al_head(pt), al_sym("mv")) && al_is_pair(al_tail(pt)));
}

/// Recognizes a lambda single `-> T` return descriptor, whose AOT failure wording omits the expected/got detail.
[[nodiscard]] bool xae_lam_pt_p(auto pt) {
  return (al_is_pair(pt) && al_eq(al_head(pt), xae_lam_ret_tag));
}

/// Validates each slot of a multi-value lambda return, padding missing slots with nil and truncating extras to declared arity.
[[nodiscard]] AlVal xae_check_mv_slots(auto pts, auto mvals, int64_t idx, auto smap, auto acc) {
  if (al_is_null(pts)) {
    return al_reverse(acc);
  } else {
    const auto v = al_if(al_is_pair(mvals), [&]() { return al_head(mvals); }, [&]() { return nullptr; });
    const auto rest = al_if(al_is_pair(mvals), [&]() { return al_tail(mvals); }, [&]() { return nullptr; });
    if (al_truthy(xae_type_ok_p(al_head(pts), v, smap))) {
      return xae_check_mv_slots(
        al_tail(pts),
        rest,
        al_fx_add(idx, int64_t{1}),
        smap,
        al_cons(v, acc)
      );
    } else {
      return xae_raise_nonl(al_cat("Type error: lambda return slot ", al_str(idx), " failed runtime type check"));
    }
  }
}

/// Checks a function's return value against all accumulated tail-chain return-type descriptors, preserving multi-values unless truncated by a return marker.
[[nodiscard]] AlVal xae_check_rets(auto pend, auto v, auto smap, auto cname) {
  if (al_is_null(pend)) {
    return v;
  } else {
    const auto pt = al_head(pend);
    if (xae_mv_pt_p(pt)) {
      const auto mvals = al_if(al_truthy(xae_mvp(v)), [&]() { return al_tail(v); }, [&]() { return al_list(v); });
      const auto trunc = xae_check_mv_slots(al_tail(pt), mvals, int64_t{0}, smap, nullptr);
      const auto nv = al_if(al_is_null(al_tail(trunc)), [&]() { return al_head(trunc); }, [&]() { return al_cons(xae_mv_sentinel, trunc); });
      return xae_check_rets(al_tail(pend), nv, smap, cname);
    } else if (xae_lam_pt_p(pt)) {
      const auto sv = xae_single(v);
      if (al_truthy(xae_type_ok_p(al_tail(pt), sv, smap))) {
        return xae_check_rets(al_tail(pend), sv, smap, cname);
      } else {
        return xae_raise_nonl("Type error: lambda return failed runtime type check");
      }
    } else {
      const auto sv = xae_single(v);
      if (al_truthy(xae_type_ok_p(pt, sv, smap))) {
        return xae_check_rets(al_tail(pend), sv, smap, cname);
      } else if (al_equal(pt, int64_t{1}) || al_equal(pt, "opt:i64")) {
        if (al_is_int(sv) && (!al_is_f64(sv))) {
          return xae_raise("i64 overflow: value is outside the 61-bit i64 range (-1152921504606846976 to 1152921504606846975)");
        } else {
          return xae_raise(al_cat("Type error: expected i64, got ", xae_type_name(sv)));
        }
      } else if (al_equal(pt, "i64raw")) {
        if (al_is_int(sv) && (!al_is_f64(sv))) {
          return xae_raise("i64 overflow: value is outside the 64-bit raw i64 range (-9223372036854775808 to 9223372036854775807)");
        } else {
          return xae_raise(al_cat("Type error: expected i64, got ", xae_type_name(sv)));
        }
      } else if (xae_union_pt_p(pt) || xae_exact_num_pt_p(pt) || xae_t12_named_pt_p(pt)) {
        return xae_raise(al_cat("Type error: expected ", xae_type_expected_name(pt), ", got ", xae_type_name(sv)));
      } else {
        return xae_raise("Runtime type error");
      }
    }
  }
}

/// Identifies type descriptors (nil, any/0, bool) that impose no runtime representation check.
[[nodiscard]] bool xae_pt_trivial_p(auto pt) {
  return (al_is_null(pt) || al_equal(pt, int64_t{0}) || al_equal(pt, "bool"));
}

/// Removes existing occurrences of `pt` from a tail frame's pending return-type list for move-to-front dedup.
[[nodiscard]] std::vector<AlVal> xae_pt_remove(auto pt, std::vector<AlVal> xs, std::vector<AlVal> acc) {
  if (al_list_empty(xs)) {
    return al_reverse(acc);
  } else if (al_equal(pt, al_head(xs))) {
    return xae_pt_remove(pt, al_tail(xs), acc);
  } else {
    return xae_pt_remove(pt, al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Typed return with tail-call preservation using explicit unboxed depth `d` so self-tail loops avoid genv copies,
/// moving each tail return type to the front (deduplicated) to preserve exact inner-to-outer error ordering.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_eval_seq_rt_d(auto body, auto lenv, auto cgenv, auto rt, auto cname, int64_t d) {
  const auto cur = al_at_c<10>(cgenv);
  if ((!al_is_null(cur)) && (al_head(cur) == d)) {
    const auto ps = al_tail(cur);
    const auto g1 = al_if((al_is_pair(ps) && (al_eq(rt, al_head(ps)) || al_equal(rt, al_head(ps)))), [&]() { return cgenv; }, [&]() { return xae_genv_with_chk(cgenv, al_cons(d, al_cons(rt, xae_pt_remove(rt, ps, {})))); });
    if (al_is_pair(body) && al_is_null(al_tail(body))) {
      return xae_eval_raw_d(al_head(body), lenv, g1, d);
    } else {
      return xae_eval_seq_d(body, lenv, g1, d);
    }
  } else if (al_truthy(xae_depth_limit_m(d, cgenv))) {
    return xae_raise("Maximum recursion depth exceeded");
  } else {
    const auto nd = al_fx_add(d, int64_t{1});
    const auto g1 = xae_genv_with_chk(cgenv, al_cons(nd, al_list(rt)));
    const auto [res, ng] = [&]() -> std::tuple<AlVal, AlVal> {
      if (al_is_pair(body) && al_is_null(al_tail(body))) {
        return xae_eval_raw_d(al_head(body), lenv, g1, nd);
      } else {
        return xae_eval_seq_d(body, lenv, g1, nd);
      }
    }();
    const auto pend_pair = al_at_c<10>(ng);
    const auto pend = al_if((al_is_pair(pend_pair) && (al_head(pend_pair) == nd)), [&]() { return al_tail(pend_pair); }, [&]() { return al_list(rt); });
    const auto ng1 = al_if(al_eq(ng, g1), [&]() { return cgenv; }, [&]() { return xae_genv_with_chk(ng, cur); });
    const auto res1 = [&]() -> AlVal {
      if (al_is_pair(pend) &&
        al_is_null(al_tail(pend)) &&
        al_eq(al_head(pend), int64_t{1}) &&
        al_truthy(fixnump(res))) {
        return res;
      } else {
        return xae_check_rets(pend, res, al_at_c<5>(ng1), cname);
      }
    }();
    return std::make_tuple(res1, ng1);
  }
}

/// Normalizes a `&rest` binder's annotation to the packed-list runtime descriptor: `0` when unannotated and
/// gradual, else `"list"`. Elements are not checked one by one: a non-rest `(list T)` parameter is guarded
/// the same way in both engines, so checking rest elements here would make `alien-eval` reject gradual
/// programs that compile and run. The annotation is still expanded so an invalid one is rejected.
[[nodiscard]] AlVal xae_norm_rest_ptype(auto rp, auto tpset, auto smap) {
  if (al_is_pair(rp) && al_is_pair(al_tail(rp))) {
    [[maybe_unused]] const auto _et = xae_expand_type(al_head(al_tail(rp)), smap, tpset, AlMap{}, AlMap{});
    return "list";
  } else {
    return int64_t{0};
  }
}

/// Extracts normalized runtime type descriptors for each parameter in a function signature, mapping a &rest binder's
/// annotation onto the packed-list slot so descriptors stay aligned with the parsed binder names.
[[nodiscard]] AlVal xae_params_ptypes(auto xs, auto tpset, auto smap) {
  if (!al_is_pair(xs)) {
    return nullptr;
  } else if (xae_rest_marker_p(al_head(xs))) {
    if (al_is_pair(al_tail(xs))) {
      return al_list(xae_norm_rest_ptype(al_head(al_tail(xs)), tpset, smap));
    } else {
      return nullptr;
    }
  } else {
    return al_cons(al_if((al_is_pair(al_head(xs)) && al_is_pair(al_tail(al_head(xs)))), [&]() { return xae_norm_type(al_head(al_tail(al_head(xs))), tpset, smap); }, [&]() { return int64_t{0}; }), xae_params_ptypes(al_tail(xs), tpset, smap));
  }
}

/// Checks whether every parameter type descriptor is untyped (0) so call-time type checks can be skipped.
[[nodiscard]] bool xae_all_trivial_p(std::vector<AlVal> pts) {
  return al_truthy(xae_list_all_p(
    [=](auto pt) -> AlVal {
      return al_equal(pt, int64_t{0});
    },
    pts
  ));
}

/// Heuristic distinguishing a single typed struct field (f T) from a list of untyped field names.
[[nodiscard]] AlVal xae_field_texpr_p(auto texpr, auto tpset, auto smap) {
  if (al_truthy(xae_known_type_sym_p(texpr))) {
    return true;
  } else if (al_truthy(xae_sym_bang_p(texpr))) {
    (void)(xae_check_bang_type(texpr));
    return true;
  } else if (al_is_sym(texpr)) {
    const auto low = al_string_downcase(al_str(texpr));
    return ((al_string_find(low, "/", int64_t{0}) >= int64_t{0}) ||
      al_has(tpset, low) ||
      (!(al_is_null(al_get(smap, texpr)))) ||
      (!(al_is_null(al_get(smap, al_sym(low))))) ||
      (!(al_is_null(al_get(smap, al_sym(al_cat("__typ_decl:", low)))))));
  } else if (al_is_pair(texpr) &&
    (xae_proper_list_len_loop(texpr, int64_t{0}) >= int64_t{0}) &&
    al_is_sym(al_head(texpr))) {
    return true;
  } else {
    return nullptr;
  }
}

/// Recognizes nullary builtin/scalar value type names eligible for bare-field auto-promotion,
/// excluding form-head keywords and compound-only type constructors (`?`, `tuple`, `or`, `record`, `dyn`).
[[nodiscard]] bool xae_promotable_builtin_p(auto sp) {
  return (al_truthy(xae_atomic_type_sym_p(sp)) &&
    al_truthy([&]() -> AlVal {
      const auto s = al_string_downcase(al_str(sp));
      return ((!(al_equal(s, "t"))) && (!(al_equal(s, "nil"))) && (!(al_equal(s, "_"))));
    }()));
}

/// Auto-promotes a bare-symbol field spec whose name is a 0-arity declared type (struct, data, newtype, or
/// type alias), an in-scope value generic type parameter, or a nullary builtin value type to `(<low> <Type>)`,
/// preserving any improper tail verbatim so malformed field lists stay rejected by `xae-validate-fields`.
[[nodiscard]] AlVal xae_rewrite_fields_type_promote(auto fields, auto smap, auto tpset, auto acc) {
  if (al_is_null(fields)) {
    return al_reverse(acc);
  } else if (!al_is_pair(fields)) {
    return xae_rev_onto(acc, fields);
  } else {
    const auto sp = al_head(fields);
    const auto bare = (al_is_sym(sp) && (!al_is_null(sp)) && (!(al_eq(sp, true))));
    if (al_is_null(bare)) {
      return xae_rewrite_fields_type_promote(al_tail(fields), smap, tpset, al_cons(sp, acc));
    } else {
      const auto fnm = al_string_downcase(al_str(sp));
      const auto ar = xae_lookup_tdecl_arity(fnm, al_narrow<XaeSymMap>(smap));
      const auto prom = [&]() -> AlVal {
        if (!al_is_null(ar)) {
          return (ar == int64_t{0});
        } else if (al_has(tpset, fnm) && (al_len(fnm) > int64_t{0}) && (!(al_at_c<0>(fnm) == int64_t{33}))) {
          return true;
        } else {
          return xae_promotable_builtin_p(sp);
        }
      }();
      return xae_rewrite_fields_type_promote(
        al_tail(fields),
        smap,
        tpset,
        al_cons(al_if(al_truthy(prom), [&]() { return al_list(al_sym(fnm), sp); }, [&]() { return sp; }), acc)
      );
    }
  }
}

/// Auto-promotes bare-symbol field specs across every ADT variant list in `vs`, preserving improper tails.
[[nodiscard]] AlVal xae_promote_data_variants(auto vs, auto smap, auto tpset, auto acc) {
  if (al_is_null(vs)) {
    return al_reverse(acc);
  } else if (!al_is_pair(vs)) {
    return xae_rev_onto(acc, vs);
  } else if (al_is_pair(al_head(vs))) {
    return xae_promote_data_variants(
      al_tail(vs),
      smap,
      tpset,
      al_cons(al_cons(al_head(al_head(vs)), xae_rewrite_fields_type_promote(al_tail(al_head(vs)), smap, tpset, nullptr)), acc)
    );
  } else {
    return xae_promote_data_variants(al_tail(vs), smap, tpset, al_cons(al_head(vs), acc));
  }
}

/// Normalizes both (struct S (f1 f2)) and (struct S f1 f2) field-list syntaxes into a uniform field list,
/// auto-promoting bare 0-arity declared/builtin/type-param field specs to typed `(name Type)` pairs.
[[nodiscard]] AlVal xae_defstruct_raw_fields(auto r2, auto tpset, auto smap) {
  const auto raw = [&]() -> AlVal {
    if (!al_is_pair(r2)) {
      return r2;
    } else if (al_truthy(xae_t21a_carrier_r2_p(r2))) {
      return xae_t21a_unwrap_carrier_r2(r2);
    } else if (al_is_null(al_tail(r2)) && (al_is_null(al_head(r2)) || al_is_pair(al_head(r2)))) {
      const auto f0 = al_head(r2);
      if (al_is_null(f0)) {
        return nullptr;
      } else if (al_is_sym(al_head(f0)) &&
        al_is_pair(al_tail(f0)) &&
        al_is_null(al_tail(al_tail(f0))) &&
        al_truthy(xae_field_texpr_p(al_head(al_tail(f0)), tpset, smap))) {
        return al_list(f0);
      } else {
        return f0;
      }
    } else {
      return r2;
    }
  }();
  return xae_rewrite_fields_type_promote(raw, smap, tpset, nullptr);
}

/// Extracts normalized runtime type descriptors for each declared struct or ADT variant field.
[[nodiscard]] AlVal xae_field_pts(auto raw_fields, auto tpset, auto smap) {
  if (al_is_pair(raw_fields)) {
    return al_cons(al_if((al_is_pair(al_head(raw_fields)) && al_is_pair(al_tail(al_head(raw_fields)))), [&]() { return xae_norm_type(al_head(al_tail(al_head(raw_fields))), tpset, smap); }, [&]() { return int64_t{0}; }), xae_field_pts(al_tail(raw_fields), tpset, smap));
  } else {
    return nullptr;
  }
}

/// Detects unboxed all-i64 structs (1..6 fields, non-generic) whose fields accept full 64-bit raw i64s in AOT.
[[nodiscard]] bool xae_all_i64_pts_p(std::vector<AlVal> pts) {
  return al_truthy(xae_list_all_p(
    [=](auto pt) -> AlVal {
      return al_equal(pt, int64_t{1});
    },
    pts
  ));
}

/// Detects unboxed all-f64 structs (1..6 fields, non-generic) matching AOT's xa-raw-f64-struct-p.
[[nodiscard]] bool xae_all_f64_pts_p(std::vector<AlVal> pts) {
  return al_truthy(xae_list_all_p(
    [=](auto pt) -> AlVal {
      return al_equal(pt, "f64");
    },
    pts
  ));
}

/// Replaces fixnum-i64 descriptors with "i64raw" descriptors for unboxed all-i64 struct constructors and updaters.
[[nodiscard]] XaeStrList xae_raw_i64_pts(std::vector<AlVal> pts) {
  return xae_list_map_acc(
    [=]([[maybe_unused]] auto _p) -> AlVal {
      return "i64raw";
    },
    pts,
    nullptr
  );
}

/// Returns nil when all parameter descriptors are trivial so closures omit unnecessary runtime type checks.
[[nodiscard]] std::vector<AlVal> xae_opt_pts(std::vector<AlVal> pts) {
  if (xae_all_trivial_p(pts)) {
    return {};
  } else {
    return pts;
  }
}

/// Extracts lowercase symbol strings from a generic struct/data tparam list without raising on malformed items.
[[nodiscard]] XaeStrList xae_collect_sym_strs(auto xs, XaeStrList acc) {
  if (!al_is_pair(xs)) {
    return acc;
  } else if (al_is_sym(al_head(xs)) && (!al_is_null(al_head(xs)))) {
    return xae_collect_sym_strs(al_tail(xs), al_cons(al_string_downcase(al_str(al_head(xs))), acc));
  } else {
    return xae_collect_sym_strs(al_tail(xs), acc);
  }
}

/// Keeps only value type-parameter strings (excluding `!e` effect parameters) for the implicit `__all_tparams` scope.
[[nodiscard]] XaeStrList xae_filter_val_tparams(XaeStrList tps, XaeStrList acc) {
  if (al_is_null(tps)) {
    return al_reverse(acc);
  } else {
    return xae_filter_val_tparams(
      al_tail(tps),
      al_if(al_truthy(xae_tparam_is_eff_p(al_head(tps))), [&]() { return acc; }, [&]() { return al_cons(al_head(tps), acc); })
    );
  }
}

/// Records generic struct/data value type-parameter strings in smap under '__all_tparams (matching the compiler's implicit scope).
[[nodiscard]] XaeSymMap xae_smap_add_all_tparams(XaeSymMap smap, XaeStrList tps) {
  const auto vtps = xae_filter_val_tparams(tps, nullptr);
  if (al_is_null(vtps)) {
    return smap;
  } else {
    const auto cur = al_map_get_or(smap, al_sym("__all_tparams"), AlMap{});
    return al_put(smap, al_sym("__all_tparams"), xae_tparam_set(vtps, cur));
  }
}

/// The implicit type-parameter scope of a definition without a generic header: every generic struct and ADT parameter
/// (`__all_tparams`). A name the program also declares as a nullary type (struct, ADT, newtype or alias) keeps its
/// declared meaning outside its own header in type-name positions, as in the compiler (`xa-all-tparams-type-p`), so it
/// stays in scope only as a vector length or record row variable, under its `xae-lr-key`.
[[nodiscard]] XaeStrSet xae_implicit_tpset(XaeSymMap smap) {
  const auto all = al_map_get_or(smap, al_sym("__all_tparams"), AlMap{});
  return xae_implicit_tpset_loop(al_map_keys(all), smap, all);
}

/// Moves each name of `ks` that `smap` declares as a nullary type from `acc` to its `xae-lr-key`.
[[nodiscard]] XaeStrSet xae_implicit_tpset_loop(auto ks, XaeSymMap smap, XaeStrSet acc) {
  if (al_is_null(ks)) {
    return acc;
  } else if (al_equal(al_get(smap, al_sym(al_cat("__typ_decl:", al_head(ks)))), int64_t{0})) {
    return xae_implicit_tpset_loop(
      al_tail(ks),
      smap,
      al_put(al_del(acc, al_head(ks)), xae_lr_key(al_head(ks)), true)
    );
  } else {
    return xae_implicit_tpset_loop(al_tail(ks), smap, acc);
  }
}

/// `tpset` key of an implicit parameter that a declared nullary type shadows in type-name positions
/// (`xae-implicit-tpset`); no type name can spell it, and only the length and row variable checks read it.
[[nodiscard]] std::string xae_lr_key(std::string nm) {
  return al_cat(" lr:", nm);
}

/// True when `nm` is in scope under `tpset` as a vector length or record row variable: a header or implicit
/// parameter, including one a declared nullary type shadows in type-name positions.
[[nodiscard]] bool xae_lr_tp_p(auto tpset, std::string nm) {
  return (al_has(tpset, nm) || al_has(tpset, xae_lr_key(nm)));
}

/// Builds a lookup set map from a list of keys to erase generic type parameters during normalization.
template <typename K>
[[nodiscard]] std::unordered_map<K, bool> xae_tparam_set(std::vector<K> tps, std::unordered_map<K, bool> acc) {
  if (al_list_empty(tps)) {
    return acc;
  } else {
    return xae_tparam_set(al_tail(tps), al_put(acc, al_head(tps), true));
  }
}

/// Rejects top-level definitions and struct/data-generated bindings that would hijack private stdlib twins or the
/// `__xat_` namespace the monomorphizer reserves for impl helpers and specializations: like the compiler, any name
/// containing `__xat_` is refused (specialization names `<fn>__xat_<type>` included) with its diagnostic.
[[nodiscard]] bool xae_chk_reserved_name(AlSym nm) {
  const auto low = al_string_downcase(al_str(nm));
  if (al_string_find(low, "__xat_", int64_t{0}) >= int64_t{0}) {
    return al_truthy(xae_raise(al_cat("Trait error: forbidden internal compiler name ", low, ": the __xat_ prefix is reserved for trait lowering")));
  } else {
    const auto xar_case_k = al_sym(low);
    if (al_equal(xar_case_k, al_sym("xa-pvec-ok-p")) || al_equal(xar_case_k, al_sym("xa-pvec-len")) || al_equal(xar_case_k, al_sym("xa-pvec-ref")) || al_equal(xar_case_k, al_sym("xa-std-parse-lisp-try"))) {
      return al_truthy(xae_raise(al_cat("Reserved internal name: ", al_str(nm))));
    } else {
      return true;
    }
  }
}

/// Defines typed struct-field accessor (S-f) and functional updater (S-with-f) closures in global scope;
/// `fupds` carries each field's declared refinement invariants, rewritten onto the updater's `__xa_snv` parameter, and
/// `tsc` is the generic struct's type scope those invariants are checked under (`xae-t12-tscope`).
[[nodiscard]] AlVal xae_defstruct_fields_loop(auto nstr, auto fields, auto idx, auto genv, auto pts, auto cpts, auto rawi64, auto fupds, auto tsc) {
  if (al_is_null(fields)) {
    return genv;
  } else {
    const auto fstr = al_str(al_head(fields));
    const auto accsym = al_sym(al_cat(nstr, "-", fstr));
    const auto updsym = al_sym(al_cat(nstr, "-with-", fstr));
    [[maybe_unused]] const auto _ra = xae_chk_reserved_name(accsym);
    [[maybe_unused]] const auto _ru = xae_chk_reserved_name(updsym);
    const auto stpt = xae_struct_pt(al_narrow<std::string>(nstr));
    const auto g1 = xae_env_define_global(
      accsym,
      xae_make_clo_t(
        sexp(al_sym("v")),
        al_list(al_list(al_sym("__xae_b_vec-ref"), al_sym("v"), idx)),
        nullptr,
        genv,
        al_str(accsym),
        nullptr,
        nullptr,
        nullptr,
        al_list(stpt),
        al_if(al_truthy(rawi64), [&]() { return "i64raw"; }, [&]() { return al_head(pts); })
      ),
      genv
    );
    const auto g2 = xae_env_define_global(
      updsym,
      xae_make_clo_t(
        sexp(al_sym("__xa_sv"), al_sym("__xa_snv")),
        al_list(al_list(al_sym("__xae_b_vec-set"), al_sym("__xa_sv"), idx, al_sym("__xa_snv"))),
        tsc,
        g1,
        al_str(updsym),
        al_if(al_is_pair(fupds), [&]() { return al_head(fupds); }, [&]() { return nullptr; }),
        nullptr,
        nullptr,
        al_list(stpt, al_head(cpts)),
        nullptr
      ),
      g1
    );
    return xae_defstruct_fields_loop(
      nstr,
      al_tail(fields),
      al_fx_add(idx, int64_t{1}),
      g2,
      al_tail(pts),
      al_tail(cpts),
      rawi64,
      al_if(al_is_pair(fupds), [&]() { return al_tail(fupds); }, [&]() { return nullptr; }),
      tsc
    );
  }
}

/// Mirrors the compiler's xa-mac-validate-fields with identical messages: every struct/variant field spec is a bare
/// symbol or a 2-element proper (field type) list with a symbol name, and field names are unique case-insensitively.
[[nodiscard]] bool xae_validate_fields(auto fields, std::string pfx, std::string ctx, XaeStrSet seen) {
  if (al_is_null(fields)) {
    return true;
  } else if (!al_is_pair(fields)) {
    return al_truthy(xae_raise(al_cat(pfx, ": malformed field list in ", ctx)));
  } else {
    const auto sp = al_head(fields);
    if (!(al_is_sym(sp) ||
      (al_is_pair(sp) &&
        al_is_sym(al_head(sp)) &&
        al_is_pair(al_tail(sp)) &&
        al_is_null(al_tail(al_tail(sp)))))) {
      return al_truthy(xae_raise(al_cat(pfx, ": invalid field specification in ", ctx)));
    } else {
      const auto fnm = al_string_downcase(al_str(al_if(al_is_pair(sp), [&]() { return al_head(sp); }, [&]() { return sp; })));
      if (al_has(seen, fnm)) {
        return al_truthy(xae_raise(al_cat(pfx, ": duplicate field name ", fnm, " in ", ctx)));
      } else {
        return xae_validate_fields(al_tail(fields), pfx, ctx, al_put(seen, fnm, true));
      }
    }
  }
}

/// Mirrors the compiler's struct header checks: a struct may reuse neither an evaluated data type's name nor an earlier
/// struct's (the `__typ_decl:` prescan entries exist for every declaration, so evaluation-only markers are used).
[[nodiscard]] bool xae_chk_struct_redecl(std::string nstr, auto smap) {
  if (!(al_is_null(al_get(smap, al_sym(al_cat("__dtype:", nstr)))))) {
    return al_truthy(xae_raise(al_cat("Struct error: type ", nstr, " conflicts with existing data type")));
  } else if (!(al_is_null(al_get(smap, al_sym(al_cat("__stype:", nstr)))))) {
    return al_truthy(xae_raise(al_cat("Struct error: duplicate struct type ", nstr)));
  } else {
    return true;
  }
}

/// Evaluates (struct/defstruct ...), registering metadata and binding constructor, predicate, accessors, and updaters.
[[nodiscard]] std::tuple<AlVal, AlVal> xae_eval_defstruct(auto args, auto genv) {
  if (!al_is_pair(args)) {
    return xae_raise("defstruct requires struct name");
  } else if (al_truthy(xae_t21a_carrier_args_p(args))) {
    return xae_t21a_eval_newtype(args, genv);
  } else {
    const auto hinfo = xae_parse_type_hdr(al_head(args), "Struct error");
    const auto nstr = al_at_c<0>(hinfo);
    [[maybe_unused]] const auto _dchk = xae_chk_struct_redecl(nstr, xae_genv_structs(genv));
    [[maybe_unused]] const auto _pchk = al_if(al_truthy(xae_proper_list_p(args)), [&]() { return true; }, [&]() { return xae_raise("Struct error: malformed struct form"); });
    const auto ntparams = al_at_c<1>(hinfo);
    const auto tparams = al_at_c<2>(hinfo);
    const auto tpset = xae_tparam_set(tparams, AlMap{});
    const auto sname = al_sym(nstr);
    const auto smap = xae_genv_structs(genv);
    const auto smap0 = xae_smap_add_all_tparams(
      al_put(al_put(smap, al_sym(al_cat("__typ_decl:", nstr)), ntparams), al_sym(al_cat("__typ_params:", nstr)), tparams),
      tparams
    );
    const auto r2 = al_tail(args);
    const auto raw_fields = xae_defstruct_raw_fields(r2, tpset, smap0);
    [[maybe_unused]] const auto _fchk = xae_validate_fields(raw_fields, "Struct error", nstr, AlMap{});
    const auto fields = xae_strip_param_types(raw_fields, "defstruct", smap0, tpset);
    const auto nf = xae_proper_list_len_loop(fields, int64_t{0});
    const auto pts = xae_field_pts(raw_fields, tpset, smap0);
    const auto freqs = xae_t12_field_reqs(raw_fields, fields, smap0, tpset);
    const auto fupds = xae_t12_field_upd_reqs(raw_fields, smap0, tpset);
    const auto rawi64 = ((ntparams == int64_t{0}) &&
      (nf >= int64_t{1}) &&
      (nf <= int64_t{6}) &&
      xae_all_i64_pts_p(pts));
    const auto rawf64 = ((ntparams == int64_t{0}) &&
      (nf >= int64_t{1}) &&
      (nf <= int64_t{6}) &&
      xae_all_f64_pts_p(pts));
    const auto cpts = al_if(al_truthy(rawi64), [&]() { return xae_raw_i64_pts(pts); }, [&]() { return pts; });
    const auto tag = al_sym(al_cat("__struct_", nstr));
    const auto raw_kind = [&]() -> AlVal {
      if (al_truthy(rawi64)) {
        return al_sym("raw-i64");
      } else if (al_truthy(rawf64)) {
        return al_sym("raw-f64");
      } else {
        return nullptr;
      }
    }();
    const auto mp = xae_split_mod_prefix(nstr);
    const auto mksym = al_sym(al_cat(al_head(mp), "make-", al_tail(mp)));
    const auto predsym = al_sym(al_cat(nstr, "-p"));
    [[maybe_unused]] const auto _rm = xae_chk_reserved_name(mksym);
    [[maybe_unused]] const auto _rp = xae_chk_reserved_name(predsym);
    const auto smap1a = al_put(al_put(al_put(smap0, sname, al_cons(tag, nf)), al_sym(al_cat("__raw_tag:", al_str(tag))), raw_kind), al_sym(al_cat("__stype:", nstr)), true);
    const auto smap1 = [&]() -> AlVal {
      if (ntparams == int64_t{0}) {
        return smap1a;
      } else {
        return xae_evar_register(
          al_put(smap1a, al_sym(al_cat("__gslots:", nstr)), std::vector<AlVal>{al_sym("struct"), xae_gslot_descs(raw_fields, tparams, nullptr)}),
          nstr,
          tparams,
          xae_field_types(raw_fields, nullptr)
        );
      }
    }();
    const auto g1 = [&]() -> AlVal {
      const auto g0 = xae_genv_with_structs(genv, smap1);
      if (al_is_null(raw_kind)) {
        return g0;
      } else {
        return al_put(g0, int64_t{17}, nullptr);
      }
    }();
    const auto g2 = xae_env_define_global(
      mksym,
      [&]() -> AlVal {
        if (al_is_null(raw_kind)) {
          return xae_make_clo_t(
            fields,
            al_list(al_cons(al_sym("__xae_b_vec"), al_cons(al_list(al_sym("quote"), tag), fields))),
            xae_t12_tscope(tpset),
            g1,
            al_str(mksym),
            freqs,
            nullptr,
            nullptr,
            xae_opt_pts(cpts),
            nullptr
          );
        } else {
          return xae_make_raw_ctor(fields, tag, raw_kind, xae_opt_pts(cpts), g1, al_str(mksym), freqs);
        }
      }(),
      g1
    );
    const auto g3 = xae_env_define_global(
      predsym,
      xae_make_clo(
        sexp(al_sym("v")),
        al_list(
          [&]() -> AlVal {
            if (al_eq(raw_kind, al_sym("raw-f64"))) {
              return al_list(
                al_sym("__xae_b_raw-f64-struct-p"),
                al_sym("v"),
                nf,
                al_list(al_sym("quote"), tag)
              );
            } else if (al_eq(raw_kind, al_sym("raw-i64"))) {
              return al_list(
                al_sym("__xae_b_raw-i64-struct-p"),
                al_sym("v"),
                nf,
                al_list(al_sym("quote"), tag)
              );
            } else {
              return al_list(
                al_sym("and"),
                al_list(al_sym("__xae_b_plain-vec-p"), al_sym("v")),
                al_list(
                  al_sym("and"),
                  al_list(
                    al_sym("__xae_b_fx="),
                    al_list(al_sym("__xae_b_vec-len"), al_sym("v")),
                    al_fx_add(nf, int64_t{1})
                  ),
                  al_list(
                    al_sym("__xae_b_eq"),
                    al_list(al_sym("__xae_b_vec-ref"), al_sym("v"), int64_t{0}),
                    al_list(al_sym("quote"), tag)
                  )
                )
              );
            }
          }()
        ),
        nullptr,
        g2,
        al_str(predsym)
      ),
      g2
    );
    const auto g4 = xae_defstruct_fields_loop(
      nstr,
      fields,
      int64_t{1},
      g3,
      pts,
      cpts,
      rawi64,
      fupds,
      xae_t12_tscope(tpset)
    );
    return std::make_tuple(sname, g4);
  }
}

/// Index of a string in a list of strings, or -1.
[[nodiscard]] int64_t xae_str_index(std::string s, auto xs, int64_t i) {
  if (!al_is_pair(xs)) {
    return int64_t{-1};
  } else if (al_equal(al_head(xs), s)) {
    return i;
  } else {
    return xae_str_index(s, al_tail(xs), al_fx_add(i, int64_t{1}));
  }
}

/// Slot descriptor of one generic struct/variant field for parameterized-impl element checks: the header index k of a
/// bare type parameter; (list . d) / (vec . d) / (pvec . d) / (map . d) for an element (map: value) of descriptor d;
/// (opt . d) for `(? T)`; (pair d1 . d2); (tup d ...); or -1 for a field no constraint reaches. A `(fn ...)` field
/// holds no inspectable element, so it is deliberately -1 (as are unions and nested user types).
[[nodiscard]] AlVal xae_gslot_desc(auto texpr, auto tparams) {
  if (al_is_sym(texpr) && (!al_is_null(texpr))) {
    return xae_str_index(al_string_downcase(al_str(texpr)), tparams, int64_t{0});
  } else if (al_is_pair(texpr) &&
    al_truthy(xae_proper_list_p(texpr)) &&
    al_is_sym(al_head(texpr)) &&
    (!al_is_null(al_head(texpr)))) {
    const auto h = xae_unbang_type_str(al_head(texpr));
    const auto as = al_tail(texpr);
    if ((al_equal(h, "list") || al_equal(h, "vec") || al_equal(h, "pvec")) && al_is_pair(as)) {
      return xae_gslot_wrap(al_sym(h), xae_gslot_desc(al_head(as), tparams));
    } else if (al_equal(h, "map") && al_is_pair(as) && al_is_pair(al_tail(as))) {
      return xae_gslot_wrap(al_sym("map"), xae_gslot_desc(al_head(al_tail(as)), tparams));
    } else if (al_equal(h, "?") && al_is_pair(as)) {
      return xae_gslot_wrap(al_sym("opt"), xae_gslot_desc(al_head(as), tparams));
    } else if (al_equal(h, "pair") && al_is_pair(as) && al_is_pair(al_tail(as))) {
      const auto d1 = xae_gslot_desc(al_head(as), tparams);
      const auto d2 = xae_gslot_desc(al_head(al_tail(as)), tparams);
      if (al_equal(d1, int64_t{-1}) && al_equal(d2, int64_t{-1})) {
        return int64_t{-1};
      } else {
        return al_cons(al_sym("pair"), al_cons(d1, d2));
      }
    } else if (al_equal(h, "tuple")) {
      const auto ds = xae_gslot_descs_of(as, tparams, nullptr);
      if (al_truthy(xae_list_all_p(
        [=](auto d) -> AlVal {
          return al_equal(d, int64_t{-1});
        },
        ds
      ))) {
        return int64_t{-1};
      } else {
        return al_cons(al_sym("tup"), ds);
      }
    } else {
      return int64_t{-1};
    }
  } else {
    return int64_t{-1};
  }
}

/// Wraps an element descriptor in a container descriptor, or -1 when the element is unconstrained.
[[nodiscard]] AlVal xae_gslot_wrap(AlSym kind, auto d) {
  if (al_equal(d, int64_t{-1})) {
    return int64_t{-1};
  } else {
    return al_cons(kind, d);
  }
}

/// Descriptors of a list of type expressions.
[[nodiscard]] AlVal xae_gslot_descs_of(auto ts, auto tparams, auto acc) {
  if (!al_is_pair(ts)) {
    return al_reverse(acc);
  } else {
    return xae_gslot_descs_of(
      al_tail(ts),
      tparams,
      al_cons(xae_gslot_desc(al_head(ts), tparams), acc)
    );
  }
}

/// Slot descriptors of every declared field in order (an untyped field gets -1).
[[nodiscard]] AlVal xae_gslot_descs(auto fields, auto tparams, auto acc) {
  if (!al_is_pair(fields)) {
    return al_reverse(acc);
  } else {
    return xae_gslot_descs(
      al_tail(fields),
      tparams,
      al_cons(al_if((al_is_pair(al_head(fields)) && al_is_pair(al_tail(al_head(fields)))), [&]() { return xae_gslot_desc(al_head(al_tail(al_head(fields))), tparams); }, [&]() { return int64_t{-1}; }), acc)
    );
  }
}

/// Per-variant slot descriptors of a generic data declaration, in variant (tag) order.
[[nodiscard]] AlVal xae_gslot_variants(auto vs, auto tparams, auto acc) {
  if (!al_is_pair(vs)) {
    return al_reverse(acc);
  } else {
    return xae_gslot_variants(
      al_tail(vs),
      tparams,
      al_cons(al_if(al_is_pair(al_head(vs)), [&]() { return xae_gslot_descs(al_tail(al_head(vs)), tparams, nullptr); }, [&]() { return nullptr; }), acc)
    );
  }
}

/// Computes the polynomial rolling hash over an ADT type name matching the compiler's variant tag base.
[[nodiscard]] AlVal xae_data_hash_loop(auto s, auto i, auto n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    return xae_data_hash_loop(
      s,
      al_fx_add(i, int64_t{1}),
      n,
      al_mod(((acc * int64_t{31}) + al_at(s, i)), int64_t{100000})
    );
  }
}

/// Allocates an ADT base tag exactly like the compiler's xa-data-alloc-base-loop: the slot 1000 + 64 * hash, linearly
/// probing to the next slot when an earlier data type owns it, so colliding names evaluate with the compiled tags.
[[nodiscard]] AlVal xae_data_alloc_base_loop(auto h, auto cnt, auto smap) {
  if (cnt >= int64_t{100000}) {
    return xae_raise("Data error: exhausted ADT tag space");
  } else {
    const auto base = (int64_t{1000} + (h * int64_t{64}));
    if (al_is_null(al_get(smap, al_sym(al_cat("__data_base:", al_str(base)))))) {
      return base;
    } else {
      return xae_data_alloc_base_loop(
        al_mod((h + int64_t{1}), int64_t{100000}),
        al_fx_add(cnt, int64_t{1}),
        smap
      );
    }
  }
}

/// Derives an ADT's deterministic integer base tag (1000 + hash*64, reserving a 64-tag slot per type) in declaration
/// order against the data types already evaluated in `smap`.
[[nodiscard]] AlVal xae_data_base_tag(auto tlow, auto smap) {
  return xae_data_alloc_base_loop(
    xae_data_hash_loop(tlow, int64_t{0}, al_len(tlow), int64_t{7}),
    int64_t{0},
    smap
  );
}

/// Defines variant-checked field accessor closures (V-f) for one ADT variant in global scope.
[[nodiscard]] AlVal xae_data_fields_loop(auto vlow, auto fields, auto idx, auto nf, auto vtag, auto genv, auto pts, auto tpt) {
  if (al_is_null(fields)) {
    return genv;
  } else {
    const auto fstr = al_string_downcase(al_str(al_head(fields)));
    const auto accsym = al_sym(al_cat(vlow, "-", fstr));
    [[maybe_unused]] const auto _ra = xae_chk_reserved_name(accsym);
    const auto chk = al_list(
      al_sym("and"),
      al_list(al_sym("__xae_b_vecp"), al_sym("v")),
      al_list(
        al_sym("and"),
        al_list(
          al_sym("__xae_b_fx="),
          al_list(al_sym("__xae_b_vec-len"), al_sym("v")),
          al_fx_add(nf, int64_t{1})
        ),
        al_list(
          al_sym("__xae_b_eq"),
          al_list(al_sym("__xae_b_vec-ref"), al_sym("v"), int64_t{0}),
          vtag
        )
      )
    );
    const auto body = al_list(
      al_sym("if"),
      chk,
      al_list(al_sym("__xae_b_vec-ref"), al_sym("v"), idx),
      al_list(al_sym("__xa_b_error"), al_cat("ADT accessor tag mismatch: ", vlow, "-", fstr))
    );
    const auto g1 = xae_env_define_global(
      accsym,
      xae_make_clo_t(
        sexp(al_sym("v")),
        al_list(body),
        nullptr,
        genv,
        al_str(accsym),
        nullptr,
        nullptr,
        nullptr,
        al_list(tpt),
        al_head(pts)
      ),
      genv
    );
    return xae_data_fields_loop(
      vlow,
      al_tail(fields),
      al_fx_add(idx, int64_t{1}),
      nf,
      vtag,
      g1,
      al_tail(pts),
      tpt
    );
  }
}

/// Mirrors the compiler's per-variant `data` checks in declaration order (malformed variant list, 64-variant cap, variant
/// spec shape, reserved nil/t/_ names, field specs) with identical messages, before duplicate-variant checks.
[[nodiscard]] bool xae_data_precheck_loop(std::string tstr, auto variants, int64_t k) {
  if (al_is_null(variants)) {
    return true;
  } else if (!al_is_pair(variants)) {
    return al_truthy(xae_raise(al_cat("Data error: malformed data declaration in ", tstr)));
  } else if (k >= int64_t{64}) {
    return al_truthy(xae_raise(al_cat("Data error: too many variants (max 64) in ", tstr)));
  } else {
    const auto v = al_head(variants);
    if (!(al_is_sym(v) ||
      (al_is_pair(v) && al_truthy(xae_proper_list_p(v)) && al_is_sym(al_head(v))))) {
      return al_truthy(xae_raise(al_cat("Data error: invalid variant spec in ", tstr)));
    } else {
      const auto vlow = al_string_downcase(al_str(al_if(al_is_sym(v), [&]() { return v; }, [&]() { return al_head(v); })));
      if (al_equal(vlow, "nil") ||
        al_equal(vlow, "t") ||
        al_equal(vlow, "_") ||
        al_equal(vlow, "record") ||
        al_equal(vlow, ":")) {
        return al_truthy(xae_raise(al_cat("Data error: reserved variant name ", vlow)));
      } else {
        (void)(xae_validate_fields(
          al_if(al_is_pair(v), [&]() { return al_tail(v); }, [&]() { return nullptr; }),
          "Data error",
          al_cat(tstr, "/", vlow),
          AlMap{}
        ));
        return xae_data_precheck_loop(tstr, al_tail(variants), al_fx_add(k, int64_t{1}));
      }
    }
  }
}

/// Validates ADT variant declarations up front (max 64 variants, unique names, valid field types) before mutating genv.
[[nodiscard]] AlVal xae_data_validate_loop(auto tstr, auto variants, auto k, auto smap, auto seen, auto acc, auto tpset) {
  if (al_is_null(variants)) {
    return al_reverse(acc);
  } else if (!al_is_pair(variants)) {
    return xae_raise("data: malformed variant list");
  } else if (k >= int64_t{64}) {
    return xae_raise(al_cat("Data error: too many variants (max 64) in ", tstr));
  } else {
    const auto v = al_head(variants);
    if (!(al_is_sym(v) || (al_is_pair(v) && al_is_sym(al_head(v))))) {
      return xae_raise(al_cat("data: malformed variant ", xae_format_sexp(v)));
    } else {
      const auto vsym_raw = al_if(al_is_sym(v), [&]() { return v; }, [&]() { return al_head(v); });
      const auto vlow = al_string_downcase(al_str(vsym_raw));
      const auto vsym = al_sym(vlow);
      if (al_has(seen, vlow) || (!(al_is_null(al_get(smap, al_sym(al_cat("__dvar:", vlow))))))) {
        return xae_raise(al_cat("Data error: duplicate variant name ", vlow));
      } else {
        const auto raw_fields = al_if(al_is_pair(v), [&]() { return al_tail(v); }, [&]() { return nullptr; });
        const auto fields = xae_strip_param_types(
          raw_fields,
          "data",
          al_narrow<XaeSymMap>(smap),
          al_narrow<XaeStrSet>(tpset)
        );
        return xae_data_validate_loop(
          tstr,
          al_tail(variants),
          al_fx_add(k, int64_t{1}),
          smap,
          al_put(seen, vlow, true),
          al_cons(std::vector<AlVal>{
            vsym,
            fields,
            xae_field_pts(raw_fields, tpset, smap),
            xae_t12_field_reqs(raw_fields, fields, smap, tpset),
          }, acc),
          tpset
        );
      }
    }
  }
}

/// Registers each validated ADT variant tag and defines its constructor, variant predicate, and field accessors; `tsc`
/// is the generic ADT's type scope its constructors check field invariants under (`xae-t12-tscope`).
[[nodiscard]] std::tuple<AlVal, AlVal> xae_data_commit_loop(auto vspecs, auto base_tag, auto k, auto genv, auto arities_rev, auto tpt, auto tsc) {
  if (al_is_null(vspecs)) {
    return std::make_tuple(al_reverse(arities_rev), genv);
  } else {
    const auto spec = al_head(vspecs);
    const auto vsym_raw = al_at_c<0>(spec);
    const auto vlow = al_string_downcase(al_str(vsym_raw));
    const auto vsym = al_sym(vlow);
    const auto fields = al_at_c<1>(spec);
    const auto fpts = al_at_c<2>(spec);
    const auto nf = xae_proper_list_len_loop(fields, int64_t{0});
    const auto vtag = (base_tag + k);
    const auto vpredsym = al_sym(al_cat(vlow, "-p"));
    [[maybe_unused]] const auto _rv = xae_chk_reserved_name(vsym);
    [[maybe_unused]] const auto _rp = xae_chk_reserved_name(vpredsym);
    const auto g1 = xae_genv_with_structs(
      genv,
      al_put(al_put(xae_genv_structs(genv), al_sym(al_cat("__dvar:", vlow)), al_cons(vtag, nf)), al_sym(al_cat("__dvar_dt:", vlow)), al_head(tpt))
    );
    const auto ctor_body = al_if((nf == int64_t{0}), [&]() { return std::vector<AlVal>{vtag}; }, [&]() { return al_cons(al_sym("__xae_b_vec"), al_cons(vtag, fields)); });
    const auto g2 = xae_env_define_global(
      vsym,
      xae_make_clo_t(
        fields,
        al_list(ctor_body),
        tsc,
        g1,
        vlow,
        al_at_c<3>(spec),
        nullptr,
        nullptr,
        xae_opt_pts(fpts),
        nullptr
      ),
      g1
    );
    const auto g3 = xae_env_define_global(
      vpredsym,
      xae_make_clo(
        sexp(al_sym("v")),
        al_list(
          al_list(
            al_sym("and"),
            al_list(al_sym("__xae_b_vecp"), al_sym("v")),
            al_list(
              al_sym("and"),
              al_list(
                al_sym("__xae_b_fx="),
                al_list(al_sym("__xae_b_vec-len"), al_sym("v")),
                al_fx_add(nf, int64_t{1})
              ),
              al_list(
                al_sym("__xae_b_eq"),
                al_list(al_sym("__xae_b_vec-ref"), al_sym("v"), int64_t{0}),
                vtag
              )
            )
          )
        ),
        nullptr,
        g2,
        al_str(vpredsym)
      ),
      g2
    );
    const auto g4 = xae_data_fields_loop(vlow, fields, int64_t{1}, nf, vtag, g3, fpts, tpt);
    return xae_data_commit_loop(
      al_tail(vspecs),
      base_tag,
      al_fx_add(k, int64_t{1}),
      g4,
      al_cons(nf, arities_rev),
      tpt,
      tsc
    );
  }
}

/// Evaluates (data ...), rejecting a duplicate type, allocating its tag base as the compiler does, and defining the type
/// predicate plus all variants.
[[nodiscard]] std::tuple<AlVal, AlVal> xae_eval_data(auto args, auto genv) {
  if (!al_is_pair(args)) {
    return xae_raise("data requires type name");
  } else {
    const auto hinfo = xae_parse_type_hdr(al_head(args), "Data error");
    const auto tlow = al_at_c<0>(hinfo);
    const auto ntparams = al_at_c<1>(hinfo);
    const auto tname = al_sym(tlow);
    const auto smap = xae_genv_structs(genv);
    const auto base_tag = xae_data_base_tag(tlow, smap);
    const auto bkey = al_sym(al_cat("__data_base:", al_str(base_tag)));
    const auto bhit = al_get(smap, al_sym(al_cat("__dtype:", tlow)));
    if (!al_is_null(bhit)) {
      return xae_raise(al_cat("Data error: duplicate data type ", tlow));
    } else {
      [[maybe_unused]] const auto _sclash = al_if(al_is_null(al_get(smap, al_sym(al_cat("__stype:", tlow)))), [&]() { return true; }, [&]() { return xae_raise(al_cat("Data error: type ", tlow, " conflicts with existing struct type")); });
      const auto tpredsym = al_sym(al_cat(tlow, "-p"));
      [[maybe_unused]] const auto _rtp = xae_chk_reserved_name(tpredsym);
      const auto smap0 = xae_smap_add_all_tparams(
        al_put(al_put(smap, al_sym(al_cat("__typ_decl:", tlow)), ntparams), al_sym(al_cat("__typ_params:", tlow)), al_at_c<2>(hinfo)),
        al_at_c<2>(hinfo)
      );
      const auto tpset = xae_tparam_set(al_at_c<2>(hinfo), AlMap{});
      [[maybe_unused]] const auto _vchk = xae_data_precheck_loop(tlow, al_tail(args), int64_t{0});
      const auto pvars = xae_promote_data_variants(al_tail(args), smap0, tpset, nullptr);
      const auto vspecs = xae_data_validate_loop(tlow, pvars, int64_t{0}, smap0, AlMap{}, nullptr, tpset);
      const auto smapd = al_put(al_put(smap0, bkey, tlow), al_sym(al_cat("__dtype:", tlow)), al_cons(base_tag, xae_proper_list_len_loop(vspecs, int64_t{0})));
      const auto g1 = xae_genv_with_structs(
        genv,
        [&]() -> AlVal {
          if (ntparams == int64_t{0}) {
            return smapd;
          } else {
            return xae_evar_register(
              al_put(smapd, al_sym(al_cat("__gslots:", tlow)), std::vector<AlVal>{
                al_sym("data"),
                xae_gslot_variants(pvars, al_at_c<2>(hinfo), nullptr),
              }),
              tlow,
              al_at_c<2>(hinfo),
              xae_variant_field_types(pvars, nullptr)
            );
          }
        }()
      );
      const auto [arities, g2] = xae_data_commit_loop(
        vspecs,
        base_tag,
        int64_t{0},
        g1,
        nullptr,
        xae_struct_pt(tlow),
        xae_t12_tscope(xae_tparam_set(al_at_c<2>(hinfo), AlMap{}))
      );
      const auto nv = xae_proper_list_len_loop(arities, int64_t{0});
      const auto g3 = [&]() -> AlVal {
        if (nv == int64_t{0}) {
          return xae_env_define_global(
            tpredsym,
            xae_make_clo(sexp(al_sym("v")), al_list(nullptr), nullptr, g2, al_str(tpredsym)),
            g2
          );
        } else {
          return xae_env_define_global(
            tpredsym,
            xae_make_clo(
              sexp(al_sym("v")),
              al_list(
                al_list(
                  al_sym("and"),
                  al_list(al_sym("__xae_b_vecp"), al_sym("v")),
                  al_list(
                    al_sym("and"),
                    al_list(
                      al_sym("__xae_b_fx>="),
                      al_list(al_sym("__xae_b_vec-len"), al_sym("v")),
                      int64_t{1}
                    ),
                    al_list(
                      al_sym("let"),
                      al_list(al_list(al_sym("tg"), al_list(al_sym("__xae_b_vec-ref"), al_sym("v"), int64_t{0}))),
                      al_list(
                        al_sym("and"),
                        al_list(al_sym("__xae_b_numberp"), al_sym("tg")),
                        al_list(
                          al_sym("and"),
                          al_list(al_sym("__xae_b_>="), al_sym("tg"), base_tag),
                          al_list(al_sym("__xae_b_<"), al_sym("tg"), al_fx_add(base_tag, nv))
                        )
                      )
                    )
                  )
                )
              ),
              nullptr,
              g2,
              al_str(tpredsym)
            ),
            g2
          );
        }
      }();
      return std::make_tuple(tname, g3);
    }
  }
}

/// Evaluates a (type Alias Target) or (type (Alias T ...) Target) declaration as a no-op returning nil after validation.
[[nodiscard]] std::tuple<AlVal, AlVal> xae_eval_type(auto args, auto genv) {
  if (!(xae_proper_list_len_loop(args, int64_t{0}) == int64_t{2})) {
    return xae_raise("Type error: malformed type alias (expected (type Name Target) or (type (Name T ...) Target))");
  } else {
    const auto hinfo = xae_parse_type_alias_hdr(al_head(args));
    const auto aname = al_at_c<0>(hinfo);
    const auto ntparams = al_at_c<1>(hinfo);
    const auto tparams = al_at_c<2>(hinfo);
    const auto rhs = al_head(al_tail(args));
    const auto smap = xae_genv_structs(genv);
    const auto prev = xae_lookup_alias(aname, smap);
    const auto decl = xae_lookup_tdecl_arity(aname, smap);
    if ((!al_is_null(prev)) &&
      al_equal(al_at_c<0>(prev), tparams) &&
      al_equal(al_at_c<1>(prev), rhs)) {
      return std::make_tuple(nullptr, genv);
    } else if (!al_is_null(prev)) {
      return xae_raise(al_cat("Type error: duplicate type alias ", aname));
    } else if (!al_is_null(decl)) {
      return xae_raise(al_cat("Type error: duplicate type definition ", aname));
    } else {
      const auto smap1 = al_put(al_put(al_put(al_put(smap, al_sym("__xae_has_alias"), true), al_sym(al_cat("__typ_decl:", aname)), ntparams), al_sym(al_cat("__typ_params:", aname)), tparams), al_sym(al_cat("__typ_alias:", aname)), std::vector<AlVal>{tparams, rhs});
      [[maybe_unused]] const auto _cyc = xae_alias_check_dfs(aname, AlMap{}, AlMap{}, smap1);
      [[maybe_unused]] const auto _val = xae_validate_and_expand_ret_type(
        rhs,
        smap1,
        xae_tparam_set(tparams, AlMap{}),
        xae_tparam_set(tparams, AlMap{})
      );
      return std::make_tuple(nullptr, xae_genv_with_structs(genv, smap1));
    }
  }
}

/// Substitutes type variables in `submap` and reduces concrete associated-type projections `(Assoc T ...)`.
[[nodiscard]] AlVal xae_t15_subst_and_proj(auto texpr, auto submap, auto ctx, int64_t depth) {
  if (depth > int64_t{16}) {
    return texpr;
  } else if (al_is_sym(texpr) && (!al_is_null(texpr))) {
    const auto low = al_string_downcase(al_str(texpr));
    if (al_has(submap, low)) {
      return al_get(submap, low);
    } else {
      return texpr;
    }
  } else if (al_is_pair(texpr) &&
    al_truthy(xae_proper_list_p(texpr)) &&
    al_is_sym(al_head(texpr)) &&
    (!al_is_null(al_head(texpr)))) {
    const auto h = al_string_downcase(al_str(al_head(texpr)));
    if (al_equal(h, "quote")) {
      return texpr;
    } else if (al_truthy(xae_t15_record_head_p(h))) {
      return al_cons(al_head(texpr), xae_t15_subst_proj_rec_args(al_tail(texpr), submap, ctx, depth, nullptr));
    } else if (!(al_is_null(xae_t15_lookup_assoc(h, al_at_c<0>(ctx))))) {
      const auto sargs = xae_t15_subst_proj_list(al_tail(texpr), submap, ctx, depth, nullptr);
      const auto res = xae_t15_eval_assoc_proj(h, sargs, ctx);
      if (al_is_null(res)) {
        return al_cons(al_head(texpr), sargs);
      } else {
        return xae_t15_subst_and_proj(res, AlMap{}, ctx, al_fx_add(depth, int64_t{1}));
      }
    } else {
      return al_cons(al_head(texpr), xae_t15_subst_proj_list(al_tail(texpr), submap, ctx, depth, nullptr));
    }
  } else if (al_is_pair(texpr)) {
    return al_cons(xae_t15_subst_and_proj(al_head(texpr), submap, ctx, depth), xae_t15_subst_and_proj(al_tail(texpr), submap, ctx, depth));
  } else {
    return texpr;
  }
}

/// Applies `xae-t15-subst-and-proj` element-wise over a list of type expressions.
[[nodiscard]] AlVal xae_t15_subst_proj_list(auto xs, auto submap, auto ctx, int64_t depth, auto acc) {
  if (!al_is_pair(xs)) {
    return al_reverse(acc);
  } else {
    return xae_t15_subst_proj_list(
      al_tail(xs),
      submap,
      ctx,
      depth,
      al_cons(xae_t15_subst_and_proj(al_head(xs), submap, ctx, depth), acc)
    );
  }
}

/// Applies `xae-t15-subst-and-proj` to field types of `(record ...)` / `(!record ...)` while keeping keys and `&open`.
// local
[[nodiscard]] AlVal xae_t15_subst_proj_rec_args(auto args, auto submap, auto ctx, int64_t depth, auto acc) {
  if (!al_is_pair(args)) {
    return al_reverse(acc);
  } else {
    const auto a = al_head(args);
    if (al_is_pair(a) &&
      al_truthy(xae_proper_list_p(a)) &&
      al_is_sym(al_head(a)) &&
      (!al_is_null(al_head(a))) &&
      al_truthy(xae_t15_kw_sym_p(al_string_downcase(al_str(al_head(a)))))) {
      const auto n = xae_proper_list_len_loop(a, int64_t{0});
      if (n == int64_t{2}) {
        return xae_t15_subst_proj_rec_args(
          al_tail(args),
          submap,
          ctx,
          depth,
          al_cons(al_list(al_head(a), xae_t15_subst_and_proj(al_head(al_tail(a)), submap, ctx, depth)), acc)
        );
      } else if ((n == int64_t{3}) &&
        al_is_sym(al_head(al_tail(a))) &&
        al_equal(al_string_downcase(al_str(al_head(al_tail(a)))), ":opt")) {
        return xae_t15_subst_proj_rec_args(
          al_tail(args),
          submap,
          ctx,
          depth,
          al_cons(al_list(
            al_head(a),
            al_head(al_tail(a)),
            xae_t15_subst_and_proj(al_nth(int64_t{2}, a), submap, ctx, depth)
          ), acc)
        );
      } else {
        return xae_t15_subst_proj_rec_args(al_tail(args), submap, ctx, depth, al_cons(a, acc));
      }
    } else {
      return xae_t15_subst_proj_rec_args(al_tail(args), submap, ctx, depth, al_cons(a, acc));
    }
  }
}

/// Raw surface type of a quoted datum, matching the native monomorphizer (`xa-tr-quote-ty`).
// local
[[nodiscard]] AlVal xae_t15_quote_raw_ty(auto args) {
  if (!al_is_pair(args)) {
    return nullptr;
  } else {
    const auto q = al_head(args);
    if (al_is_null(q)) {
      return nullptr;
    } else if (al_eq(q, true)) {
      return al_sym("bool");
    } else if (al_is_str(q)) {
      return al_sym("str");
    } else if (al_is_f64(q)) {
      return al_sym("f64");
    } else if (al_is_int(q)) {
      if (al_truthy(xae_fix61p(q))) {
        return al_sym("i64");
      } else {
        return nullptr;
      }
    } else if (al_is_sym(q)) {
      return al_sym("sym");
    } else {
      return nullptr;
    }
  }
}

/// The shared non-nil raw type of every element in `args`, or nil when empty, any element is untyped, or two disagree.
// local
[[nodiscard]] AlVal xae_t15_uniform_raw_ty(auto args, auto env, auto ctx, auto first) {
  if (!al_is_pair(args)) {
    return first;
  } else {
    const auto ty = xae_t15_infer_raw_ty(al_head(args), env, ctx);
    if (al_is_null(ty)) {
      return nullptr;
    } else if (al_is_null(first)) {
      return xae_t15_uniform_raw_ty(al_tail(args), env, ctx, ty);
    } else if (al_equal(xae_t15_ty_norm_str(ty), xae_t15_ty_norm_str(first))) {
      return xae_t15_uniform_raw_ty(al_tail(args), env, ctx, first);
    } else {
      return nullptr;
    }
  }
}

/// True when every argument in a non-empty list infers the scalar raw type `want`.
// local
[[nodiscard]] bool xae_t15_all_raw_ty_p(auto args, auto env, auto ctx, std::string want) {
  if (!al_is_pair(args)) {
    return true;
  } else {
    const auto ty = xae_t15_infer_raw_ty(al_head(args), env, ctx);
    if ((!al_is_null(ty)) && al_equal(xae_t15_ty_norm_str(ty), want)) {
      return xae_t15_all_raw_ty_p(al_tail(args), env, ctx, want);
    } else {
      return false;
    }
  }
}

/// Extends raw-type `env` across `let`/`let*`/`par-let` bindings for expression type inference.
// local
[[nodiscard]] AlVal xae_t15_infer_let_env(auto bnds, auto outer, auto cur, bool is_star, auto ctx) {
  if (!al_is_pair(bnds)) {
    return cur;
  } else {
    const auto b = al_head(bnds);
    const auto rhs_env = al_if(is_star, [&]() { return cur; }, [&]() { return outer; });
    if (!(al_is_pair(b) && al_is_pair(al_tail(b)))) {
      return xae_t15_infer_let_env(al_tail(bnds), outer, cur, is_star, ctx);
    } else {
      const auto lhs = al_head(b);
      const auto rhs = al_head(al_tail(b));
      if (al_is_pair(lhs) && al_is_sym(al_head(lhs)) && al_is_pair(al_tail(lhs))) {
        return xae_t15_infer_let_env(
          al_tail(bnds),
          outer,
          al_put(cur, al_string_downcase(al_str(al_head(lhs))), al_head(al_tail(lhs))),
          is_star,
          ctx
        );
      } else {
        const auto vn = al_if((al_is_sym(lhs) && (!al_is_null(lhs))), [&]() { return al_string_downcase(al_str(lhs)); }, [&]() { return ""; });
        return xae_t15_infer_let_env(
          al_tail(bnds),
          outer,
          al_if(al_equal(vn, ""), [&]() { return cur; }, [&]() { return al_put(cur, vn, xae_t15_infer_raw_ty(rhs, rhs_env, ctx)); }),
          is_star,
          ctx
        );
      }
    }
  }
}

/// Infers the raw surface type of the last expression in a non-empty sequence.
// local
[[nodiscard]] AlVal xae_t15_infer_seq_raw_ty(auto es, auto env, auto ctx) {
  if (!al_is_pair(es)) {
    return nullptr;
  } else if (al_is_null(al_tail(es))) {
    return xae_t15_infer_raw_ty(al_head(es), env, ctx);
  } else {
    return xae_t15_infer_seq_raw_ty(al_tail(es), env, ctx);
  }
}

/// Extracts raw field types from an ADT variant's `(field Type)` specs for pattern type binding.
// local
[[nodiscard]] AlVal xae_t15_data_vftys(auto fs, auto acc) {
  if (!al_is_pair(fs)) {
    return al_reverse(acc);
  } else {
    const auto fld = al_head(fs);
    return xae_t15_data_vftys(
      al_tail(fs),
      al_cons(al_if((al_is_pair(fld) && al_is_pair(al_tail(fld))), [&]() { return al_head(al_tail(fld)); }, [&]() { return nullptr; }), acc)
    );
  }
}

/// Registers ADT variant constructors and field types from plain or generic `(data ...)` forms into `smap`.
[[nodiscard]] AlVal xae_t15_reg_data_form(auto f, auto smap) {
  if (!al_is_pair(al_tail(f))) {
    return smap;
  } else {
    const auto hdr = al_head(al_tail(f));
    if (al_is_sym(hdr) && (!al_is_null(hdr))) {
      return xae_t15_reg_data_vs(al_tail(al_tail(f)), al_string_downcase(al_str(hdr)), nullptr, smap);
    } else if (al_is_pair(hdr) && al_is_sym(al_head(hdr)) && (!al_is_null(al_head(hdr)))) {
      const auto hi = xae_parse_type_hdr(hdr, "Data error");
      return xae_t15_reg_data_vs(al_tail(al_tail(f)), al_at_c<0>(hi), al_at_c<2>(hi), smap);
    } else {
      return smap;
    }
  }
}

/// Registers each variant of an ADT (plain or generic with type params `tps`) into `smap`.
// local
[[nodiscard]] AlVal xae_t15_reg_data_vs(auto vs, std::string dn, auto tps, auto smap) {
  if (!al_is_pair(vs)) {
    return smap;
  } else {
    const auto v = al_head(vs);
    const auto vsym = [&]() -> AlVal {
      if (al_is_pair(v) && al_is_sym(al_head(v)) && (!al_is_null(al_head(v)))) {
        return al_head(v);
      } else if (al_is_sym(v) && (!al_is_null(v))) {
        return v;
      } else {
        return nullptr;
      }
    }();
    const auto sm2 = [&]() -> AlVal {
      if (al_is_null(vsym)) {
        return smap;
      } else {
        const auto vn = al_string_downcase(al_str(vsym));
        const auto ftys = [&]() -> AlVal {
          if (al_is_pair(v)) {
            return xae_t15_data_vftys(
              xae_rewrite_fields_type_promote(al_tail(v), smap, xae_tparam_set(tps, AlMap{}), nullptr),
              nullptr
            );
          } else {
            return nullptr;
          }
        }();
        if (al_is_null(tps)) {
          return al_put(al_put(smap, al_sym(al_cat("__t15_ctor:", vn)), al_sym(dn)), al_sym(al_cat("__t15_vftys:", vn)), ftys);
        } else {
          return al_put(smap, al_sym(al_cat("__t15_gvftys:", vn)), std::vector<AlVal>{dn, tps, ftys});
        }
      }
    }();
    return xae_t15_reg_data_vs(al_tail(vs), dn, tps, sm2);
  }
}

/// Unwraps an option surface type `(? T)` (expanding non-generic aliases up to 8 hops) to `T`, else nil.
[[nodiscard]] AlVal xae_t15_unwrap_opt_ty(auto ty, auto smap, int64_t d) {
  if (al_is_null(ty) || (d > int64_t{8})) {
    return nullptr;
  } else if (al_is_sym(ty) && (!al_is_null(ty))) {
    const auto a = xae_lookup_alias(al_string_downcase(al_str(ty)), al_narrow<XaeSymMap>(smap));
    if (al_is_vec(a) && (!al_is_pair(al_at_c<0>(a)))) {
      return xae_t15_unwrap_opt_ty(al_at_c<1>(a), smap, al_fx_add(d, int64_t{1}));
    } else {
      return nullptr;
    }
  } else if (al_is_pair(ty) &&
    al_truthy(xae_proper_list_p(ty)) &&
    al_is_sym(al_head(ty)) &&
    al_equal(al_string_downcase(al_str(al_head(ty))), "?") &&
    al_is_pair(al_tail(ty)) &&
    al_is_null(al_tail(al_tail(ty)))) {
    return al_head(al_tail(ty));
  } else {
    return nullptr;
  }
}

/// Sequentially binds `if-some`/`when-some` variables in `env` to their declared type or unwrapped `(? T)` element type.
[[nodiscard]] AlVal xae_t15_bind_some_env(auto spec, auto env, auto ctx) {
  if (!al_is_pair(spec)) {
    return env;
  } else {
    const auto single = ((al_is_sym(al_head(spec)) && (!al_is_null(al_head(spec)))) ||
      (al_is_pair(al_head(spec)) &&
        al_is_sym(al_head(al_head(spec))) &&
        al_is_pair(al_tail(al_head(spec))) &&
        al_is_null(al_tail(al_tail(al_head(spec)))) &&
        al_is_pair(al_tail(spec)) &&
        al_is_null(al_tail(al_tail(spec)))));
    const auto bs = al_if(al_truthy(single), [&]() { return al_list(spec); }, [&]() { return spec; });
    return xae_t15_bind_some_loop(bs, env, ctx);
  }
}

/// Binds each `(lhs rhs)` entry of an `if-some`/`when-some` binding list into `env`.
// local
[[nodiscard]] AlVal xae_t15_bind_some_loop(auto bs, auto env, auto ctx) {
  if (!al_is_pair(bs)) {
    return env;
  } else {
    const auto b = al_head(bs);
    if (!(al_is_pair(b) && al_is_pair(al_tail(b)))) {
      return xae_t15_bind_some_loop(al_tail(bs), env, ctx);
    } else {
      const auto lhs = al_head(b);
      const auto rhs = al_head(al_tail(b));
      if (al_is_pair(lhs) &&
        al_is_sym(al_head(lhs)) &&
        (!al_is_null(al_head(lhs))) &&
        al_is_pair(al_tail(lhs))) {
        return xae_t15_bind_some_loop(
          al_tail(bs),
          al_put(env, al_string_downcase(al_str(al_head(lhs))), al_head(al_tail(lhs))),
          ctx
        );
      } else if (al_is_sym(lhs) && (!al_is_null(lhs))) {
        const auto rty = xae_t15_infer_raw_ty(rhs, env, ctx);
        const auto uty = xae_t15_unwrap_opt_ty(rty, al_at_c<0>(ctx), int64_t{0});
        return xae_t15_bind_some_loop(
          al_tail(bs),
          al_put(env, al_string_downcase(al_str(lhs)), uty),
          ctx
        );
      } else {
        return xae_t15_bind_some_loop(al_tail(bs), env, ctx);
      }
    }
  }
}

/// Instantiates the field types of ADT constructor `hn` against scrutinee type `scr-ty`, or nil when unknown.
// local
[[nodiscard]] AlVal xae_t15_match_variant_ftys(std::string hn, auto scr_ty, auto smap) {
  const auto plain = al_get(smap, al_sym(al_cat("__t15_vftys:", hn)));
  if (!al_is_null(plain)) {
    return plain;
  } else {
    const auto gv = al_get(smap, al_sym(al_cat("__t15_gvftys:", hn)));
    if (al_is_null(gv) ||
      (!(al_is_pair(scr_ty) && al_truthy(xae_proper_list_p(scr_ty)) && al_is_sym(al_head(scr_ty))))) {
      return nullptr;
    } else {
      const auto tps = al_at_c<1>(gv);
      if (al_equal(al_string_downcase(al_str(al_head(scr_ty))), al_at_c<0>(gv)) &&
        (xae_proper_list_len_loop(tps, int64_t{0}) == xae_proper_list_len_loop(al_tail(scr_ty), int64_t{0}))) {
        return xae_t15_subst_list(al_at_c<2>(gv), xae_t21n_zip(tps, al_tail(scr_ty), AlMap{}), nullptr);
      } else {
        return nullptr;
      }
    }
  }
}

/// Maps `xae-t15-subst-many` over a list of raw field type expressions.
// local
[[nodiscard]] AlVal xae_t15_subst_list(auto ts, auto bm, auto acc) {
  if (!al_is_pair(ts)) {
    return al_reverse(acc);
  } else {
    return xae_t15_subst_list(
      al_tail(ts),
      bm,
      al_cons(al_if(al_is_null(al_head(ts)), [&]() { return nullptr; }, [&]() { return xae_t15_subst_many(al_head(ts), bm); }), acc)
    );
  }
}

/// Zips sub-patterns `pats` with field types `ftys`, extending `env` with typed pattern bindings.
// local
[[nodiscard]] AlVal xae_t15_bind_pat_zip(auto pats, auto ftys, auto env, auto smap) {
  if ((!al_is_pair(pats)) || (!al_is_pair(ftys))) {
    return env;
  } else {
    return xae_t15_bind_pat_zip(
      al_tail(pats),
      al_tail(ftys),
      xae_t15_bind_pat_ty(al_head(pats), al_head(ftys), env, smap),
      smap
    );
  }
}

/// Binds every sub-pattern in `pats` against one uniform element type `ety`.
// local
[[nodiscard]] AlVal xae_t15_bind_pat_all(auto pats, auto ety, auto env, auto smap) {
  if (!al_is_pair(pats)) {
    return env;
  } else {
    return xae_t15_bind_pat_all(
      al_tail(pats),
      ety,
      xae_t15_bind_pat_ty(al_head(pats), ety, env, smap),
      smap
    );
  }
}

/// Binds pattern variables in `pat` against raw scrutinee type `scr-ty` after shadowing outer names.
[[nodiscard]] AlVal xae_t15_bind_pat_env(auto pat, auto scr_ty, auto env, auto ctx) {
  const auto env0 = xae_t15_shadow_pat_vars(pat, env);
  return xae_t15_bind_pat_ty(pat, scr_ty, env0, al_at_c<0>(ctx));
}

/// Walks pattern `pat` against `scr-ty`, populating typed variable entries in `env`.
// local
[[nodiscard]] AlVal xae_t15_bind_pat_ty(auto pat, auto scr_ty, auto env, auto smap) {
  if (al_is_sym(pat) && (!al_is_null(pat))) {
    const auto s = al_string_downcase(al_str(pat));
    if (al_equal(s, "_") ||
      al_equal(s, "t") ||
      al_equal(s, "nil") ||
      ((al_len(s) > int64_t{0}) && (al_at_c<0>(s) == int64_t{58})) ||
      (!(al_is_null(al_get(smap, al_sym(al_cat("__t15_ctor:", s)))))) ||
      (!(al_is_null(al_get(smap, al_sym(al_cat("__dvar:", s))))))) {
      return env;
    } else {
      return al_put(env, s, scr_ty);
    }
  } else if (!(al_is_pair(pat) &&
    al_truthy(xae_proper_list_p(pat)) &&
    al_is_sym(al_head(pat)) &&
    (!al_is_null(al_head(pat))))) {
    return env;
  } else {
    const auto hn = al_string_downcase(al_str(al_head(pat)));
    const auto ps = al_tail(pat);
    if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit") || al_equal(hn, "or")) {
      return env;
    } else if (al_equal(hn, ":") && al_is_pair(ps) && al_is_pair(al_tail(ps))) {
      return xae_t15_bind_pat_ty(al_head(ps), al_head(al_tail(ps)), env, smap);
    } else if (al_equal(hn, "cons") &&
      al_is_pair(ps) &&
      al_is_pair(al_tail(ps)) &&
      al_is_null(al_tail(al_tail(ps))) &&
      al_is_pair(scr_ty) &&
      al_truthy(xae_proper_list_p(scr_ty)) &&
      al_is_sym(al_head(scr_ty))) {
      const auto sh = al_string_downcase(al_str(al_head(scr_ty)));
      if (al_equal(sh, "pair") &&
        al_is_pair(al_tail(scr_ty)) &&
        al_is_pair(al_tail(al_tail(scr_ty)))) {
        return xae_t15_bind_pat_ty(
          al_head(al_tail(ps)),
          al_nth(int64_t{2}, scr_ty),
          xae_t15_bind_pat_ty(al_head(ps), al_head(al_tail(scr_ty)), env, smap),
          smap
        );
      } else if (al_equal(sh, "list") && al_is_pair(al_tail(scr_ty))) {
        return xae_t15_bind_pat_ty(
          al_head(al_tail(ps)),
          scr_ty,
          xae_t15_bind_pat_ty(al_head(ps), al_head(al_tail(scr_ty)), env, smap),
          smap
        );
      } else {
        return env;
      }
    } else if ((al_equal(hn, "list") || al_equal(hn, "vec")) &&
      al_is_pair(scr_ty) &&
      al_truthy(xae_proper_list_p(scr_ty)) &&
      al_is_sym(al_head(scr_ty)) &&
      al_is_pair(al_tail(scr_ty))) {
      const auto sh = al_string_downcase(al_str(al_head(scr_ty)));
      if (al_equal(sh, hn) || (al_equal(hn, "vec") && al_equal(sh, "pvec"))) {
        return xae_t15_bind_pat_all(ps, al_head(al_tail(scr_ty)), env, smap);
      } else {
        return env;
      }
    } else {
      const auto ftys = xae_t15_match_variant_ftys(hn, scr_ty, smap);
      if (!al_is_null(ftys)) {
        return xae_t15_bind_pat_zip(ps, ftys, env, smap);
      } else {
        return env;
      }
    }
  }
}

/// True when `test` is an unshadowed `t` or `else` default `cond` clause test.
// local
[[nodiscard]] bool xae_t15_cond_default_p(auto test, auto env) {
  return (al_is_sym(test) &&
    (!al_is_null(test)) &&
    al_truthy([&]() -> AlVal {
      const auto s = al_string_downcase(al_str(test));
      return ((al_equal(s, "t") || al_equal(s, "else")) && (!(al_has(env, s))));
    }()));
}

/// Infers the shared raw surface type of an exhaustive `cond` whose clauses all agree on one non-nil type.
// local
[[nodiscard]] AlVal xae_t15_infer_cond_raw_ty(auto cls, auto env, auto ctx, auto first) {
  if (!al_is_pair(cls)) {
    return nullptr;
  } else {
    const auto cl = al_head(cls);
    const auto rem = al_tail(cls);
    if (!(al_is_pair(cl) && al_truthy(xae_proper_list_p(cl)) && al_is_pair(al_tail(cl)))) {
      return nullptr;
    } else {
      const auto ty = xae_t15_infer_seq_raw_ty(al_tail(cl), env, ctx);
      if (al_is_null(ty)) {
        return nullptr;
      } else if ((!al_is_null(first)) && (!(al_equal(xae_t15_ty_norm_str(ty), xae_t15_ty_norm_str(first))))) {
        return nullptr;
      } else if (al_is_null(rem)) {
        if (xae_t15_cond_default_p(al_head(cl), env)) {
          return ty;
        } else {
          return nullptr;
        }
      } else {
        return xae_t15_infer_cond_raw_ty(
          rem,
          env,
          ctx,
          al_if(al_is_null(first), [&]() { return ty; }, [&]() { return first; })
        );
      }
    }
  }
}

/// Extracts the body expression list of a `match` clause `(pat [:when guard] body...)`.
// local
[[nodiscard]] AlVal xae_t15_match_cl_body(auto cl) {
  const auto rest = al_tail(cl);
  if (al_is_pair(rest) &&
    al_is_sym(al_head(rest)) &&
    (!al_is_null(al_head(rest))) &&
    al_equal(al_string_downcase(al_str(al_head(rest))), ":when") &&
    al_is_pair(al_tail(rest))) {
    return al_tail(al_tail(rest));
  } else {
    return rest;
  }
}

/// Infers the shared raw surface type of a `match` whose clauses all agree on one non-nil type.
// local
[[nodiscard]] AlVal xae_t15_infer_match_raw_ty(auto scr_ty, auto cls, auto env, auto ctx, auto first) {
  if (!al_is_pair(cls)) {
    return first;
  } else {
    const auto cl = al_head(cls);
    if (!(al_is_pair(cl) && al_truthy(xae_proper_list_p(cl)) && al_is_pair(al_tail(cl)))) {
      return nullptr;
    } else {
      const auto env2 = xae_t15_bind_pat_env(al_head(cl), scr_ty, env, ctx);
      const auto ty = xae_t15_infer_seq_raw_ty(xae_t15_match_cl_body(cl), env2, ctx);
      if (al_is_null(ty)) {
        return nullptr;
      } else if ((!al_is_null(first)) && (!(al_equal(xae_t15_ty_norm_str(ty), xae_t15_ty_norm_str(first))))) {
        return nullptr;
      } else {
        return xae_t15_infer_match_raw_ty(
          scr_ty,
          al_tail(cls),
          env,
          ctx,
          al_if(al_is_null(first), [&]() { return ty; }, [&]() { return first; })
        );
      }
    }
  }
}

/// Joins two branch raw surface types when both are non-nil and canonically equal.
// local
[[nodiscard]] AlVal xae_t15_join_raw_ty(auto t1, auto t2) {
  if ((!al_is_null(t1)) &&
    (!al_is_null(t2)) &&
    al_equal(xae_t15_ty_norm_str(t1), xae_t15_ty_norm_str(t2))) {
    return t1;
  } else {
    return nullptr;
  }
}

/// Binds `bind`/`mv-let` variables into `env`, preferring explicit `(x T)` annotations over positional `ptys`.
// local
[[nodiscard]] AlVal xae_t15_infer_bind_env(auto ps, auto ptys, auto env) {
  if (!al_is_pair(ps)) {
    return env;
  } else {
    const auto p = al_head(ps);
    const auto pty = al_if(al_is_pair(ptys), [&]() { return al_head(ptys); }, [&]() { return nullptr; });
    return xae_t15_infer_bind_env(
      al_tail(ps),
      al_if(al_is_pair(ptys), [&]() { return al_tail(ptys); }, [&]() { return nullptr; }),
      [&]() -> AlVal {
        if (al_is_pair(p) && al_is_sym(al_head(p)) && (!al_is_null(al_head(p)))) {
          return al_put(env, al_string_downcase(al_str(al_head(p))), al_if(al_is_pair(al_tail(p)), [&]() { return al_head(al_tail(p)); }, [&]() { return pty; }));
        } else if (al_is_sym(p) && (!al_is_null(p))) {
          return al_put(env, al_string_downcase(al_str(p)), pty);
        } else {
          return env;
        }
      }()
    );
  }
}

/// Infers a conservative raw surface type for a call form, matching the native monomorphizer (no untyped `cons`/`map`/empty `list`).
// local
[[nodiscard]] AlVal xae_t15_infer_call_raw_ty(std::string h, auto args, auto env, auto ctx) {
  if (al_equal(h, "quote")) {
    return xae_t15_quote_raw_ty(args);
  } else if (al_equal(h, "pack-dyn") && al_is_pair(args)) {
    return al_list(al_sym("dyn"), al_head(args));
  } else if (al_equal(h, "__xa_vec_lit")) {
    return al_sym("vec");
  } else if (al_equal(h, "let") || al_equal(h, "let*") || al_equal(h, "par-let")) {
    if (al_is_pair(args)) {
      return xae_t15_infer_seq_raw_ty(
        al_tail(args),
        xae_t15_infer_let_env(al_head(args), env, env, al_equal(h, "let*"), ctx),
        ctx
      );
    } else {
      return nullptr;
    }
  } else if (al_equal(h, "bind") || al_equal(h, "mv-let")) {
    if (al_is_pair(args) && al_is_pair(al_tail(args))) {
      const auto pty = xae_t15_infer_raw_ty(al_head(al_tail(args)), env, ctx);
      const auto ptys = [&]() -> AlVal {
        if (al_is_null(pty)) {
          return nullptr;
        } else if (al_is_pair(pty) &&
          al_truthy(xae_proper_list_p(pty)) &&
          al_is_sym(al_head(pty)) &&
          al_equal(al_string_downcase(al_str(al_head(pty))), "values")) {
          return al_tail(pty);
        } else {
          return al_list(pty);
        }
      }();
      const auto env2 = xae_t15_infer_bind_env(al_head(args), ptys, env);
      return xae_t15_infer_seq_raw_ty(al_tail(al_tail(args)), env2, ctx);
    } else {
      return nullptr;
    }
  } else if (al_equal(h, "progn") || al_equal(h, "with-arena") || al_equal(h, "catch-return")) {
    return xae_t15_infer_seq_raw_ty(args, env, ctx);
  } else if (al_equal(h, "if")) {
    if (xae_proper_list_len_loop(args, int64_t{0}) == int64_t{3}) {
      return xae_t15_join_raw_ty(
        xae_t15_infer_raw_ty(al_head(al_tail(args)), env, ctx),
        xae_t15_infer_raw_ty(al_nth(int64_t{2}, args), env, ctx)
      );
    } else {
      return nullptr;
    }
  } else if (al_equal(h, "cond")) {
    return xae_t15_infer_cond_raw_ty(args, env, ctx, nullptr);
  } else if (al_equal(h, "match") && al_is_pair(args) && al_is_pair(al_tail(args))) {
    return xae_t15_infer_match_raw_ty(
      xae_t15_infer_raw_ty(al_head(args), env, ctx),
      al_tail(args),
      env,
      ctx,
      nullptr
    );
  } else if (al_equal(h, "if-some") && (xae_proper_list_len_loop(args, int64_t{0}) == int64_t{3})) {
    const auto env2 = xae_t15_bind_some_env(al_head(args), env, ctx);
    return xae_t15_join_raw_ty(
      xae_t15_infer_raw_ty(al_head(al_tail(args)), env2, ctx),
      xae_t15_infer_raw_ty(al_nth(int64_t{2}, args), env, ctx)
    );
  } else if (al_equal(h, "when-some") && al_is_pair(args) && al_is_pair(al_tail(args))) {
    const auto tb = xae_t15_infer_seq_raw_ty(
      al_tail(args),
      xae_t15_bind_some_env(al_head(args), env, ctx),
      ctx
    );
    if (al_is_null(tb)) {
      return nullptr;
    } else if (!(al_is_null(xae_t15_unwrap_opt_ty(tb, al_at_c<0>(ctx), int64_t{0})))) {
      return tb;
    } else {
      return al_list(al_sym("?"), tb);
    }
  } else if (al_equal(h, "if-match") && (xae_proper_list_len_loop(args, int64_t{0}) == int64_t{4})) {
    const auto scr_ty = xae_t15_infer_raw_ty(al_head(al_tail(args)), env, ctx);
    const auto env2 = xae_t15_bind_pat_env(al_head(args), scr_ty, env, ctx);
    return xae_t15_join_raw_ty(
      xae_t15_infer_raw_ty(al_nth(int64_t{2}, args), env2, ctx),
      xae_t15_infer_raw_ty(al_nth(int64_t{3}, args), env, ctx)
    );
  } else if (al_equal(h, "when-match") &&
    al_is_pair(args) &&
    al_is_pair(al_tail(args)) &&
    al_is_pair(al_tail(al_tail(args)))) {
    const auto scr_ty = xae_t15_infer_raw_ty(al_head(al_tail(args)), env, ctx);
    const auto tb = xae_t15_infer_seq_raw_ty(
      al_tail(al_tail(args)),
      xae_t15_bind_pat_env(al_head(args), scr_ty, env, ctx),
      ctx
    );
    if (al_is_null(tb)) {
      return nullptr;
    } else if (!(al_is_null(xae_t15_unwrap_opt_ty(tb, al_at_c<0>(ctx), int64_t{0})))) {
      return tb;
    } else {
      return al_list(al_sym("?"), tb);
    }
  } else if (al_equal(h, "funcall") &&
    al_is_pair(args) &&
    al_is_pair(al_head(args)) &&
    al_is_sym(al_head(al_head(args))) &&
    al_equal(al_string_downcase(al_str(al_head(al_head(args)))), "lambda") &&
    al_is_pair(al_tail(al_head(args))) &&
    al_truthy(xae_return_arrow_p(al_tail(al_tail(al_head(args)))))) {
    return al_head(al_tail(al_tail(al_tail(al_head(args)))));
  } else if (al_has(env, h)) {
    return nullptr;
  } else {
    const auto smap = al_at_c<0>(ctx);
    const auto sig = al_get(al_at_c<4>(ctx), h);
    const auto msig = al_if(al_is_null(sig), [&]() { return al_get(al_at_c<3>(ctx), h); }, [&]() { return nullptr; });
    if (!al_is_null(sig)) {
      if (al_is_null(al_at_c<1>(sig))) {
        return al_at_c<3>(sig);
      } else {
        const auto tps = al_at_c<1>(sig);
        const auto tpset = xae_tparam_set(tps, AlMap{});
        const auto atys = xae_t15_infer_arg_tys(args, env, ctx, nullptr);
        const auto [ok, b1] = xae_t15_match_ty_list(al_at_c<2>(sig), atys, tpset, smap, AlMap{});
        if (al_truthy(ok) &&
          (!al_is_null(al_at_c<3>(sig))) &&
          al_truthy(xae_t15_all_tps_bound_p(tps, b1))) {
          return xae_t15_subst_and_proj(al_at_c<3>(sig), b1, ctx, int64_t{0});
        } else {
          return nullptr;
        }
      }
    } else if (!al_is_null(msig)) {
      const auto trec = al_get(al_at_c<1>(ctx), al_at_c<0>(msig));
      const auto tps = al_if(al_is_null(trec), [&]() { return nullptr; }, [&]() { return al_at_c<1>(trec); });
      const auto tpset = xae_tparam_set(tps, AlMap{});
      const auto atys = xae_t15_infer_arg_tys(args, env, ctx, nullptr);
      const auto [ok, b1] = xae_t15_match_ty_list(al_at_c<2>(msig), atys, tpset, smap, AlMap{});
      if (al_truthy(ok) &&
        (!al_is_null(al_at_c<3>(msig))) &&
        al_truthy(xae_t15_all_tps_bound_p(tps, b1))) {
        return xae_t15_subst_and_proj(al_at_c<3>(msig), b1, ctx, int64_t{0});
      } else {
        return nullptr;
      }
    } else if (!(al_is_null(al_get(smap, al_sym(al_cat("__t15_ctor:", h)))))) {
      return al_get(smap, al_sym(al_cat("__t15_ctor:", h)));
    } else if (!(al_is_null(al_get(smap, al_sym(al_cat("__t15_gctor:", h)))))) {
      return xae_t18b_infer_t15_gctor(
        al_get(smap, al_sym(al_cat("__t15_gctor:", h))),
        args,
        env,
        ctx
      );
    } else if (al_is_pair(al_map_get_or(smap, al_sym("__nt_names"), nullptr)) &&
      (!(al_is_null(xae_t21n_helper_ty(h, args, env, ctx))))) {
      return xae_t21n_helper_ty(h, args, env, ctx);
    } else if ((al_len(h) > int64_t{5}) &&
      al_equal(al_sub(h, int64_t{0}, int64_t{5}), "make-") &&
      (!(al_is_null(al_get(smap, al_sym(al_cat("__stype:", al_sub(h, int64_t{5}, al_len(h)))))))) &&
      al_equal(al_get(smap, al_sym(al_cat("__typ_decl:", al_sub(h, int64_t{5}, al_len(h))))), int64_t{0})) {
      return al_sym(al_sub(h, int64_t{5}, al_len(h)));
    } else if (al_truthy([&]() -> AlVal {
      const auto own = xae_xat_dvar_owner(al_sym(h), smap);
      return ((!(al_equal(own, ""))) &&
        al_equal(al_get(smap, al_sym(al_cat("__typ_decl:", own))), int64_t{0}));
    }())) {
      return al_sym(xae_xat_dvar_owner(al_sym(h), smap));
    } else if (al_truthy(xae_t15r_raw_hook_p(h, smap))) {
      return xae_t15r_raw_hook(h, args, env, ctx);
    } else if (al_equal(h, "get") ||
      al_equal(h, "map-get") ||
      al_equal(h, "get-or") ||
      al_equal(h, "map-get-or")) {
      return xae_t15r_map_rec_read(h, args, env, ctx);
    } else if (al_equal(h, "list")) {
      const auto u = xae_t15_uniform_raw_ty(args, env, ctx, nullptr);
      if (al_is_null(u)) {
        return nullptr;
      } else {
        return al_list(al_sym("list"), u);
      }
    } else if (al_equal(h, "vec")) {
      const auto u = xae_t15_uniform_raw_ty(args, env, ctx, nullptr);
      if (al_is_null(u)) {
        return nullptr;
      } else {
        return al_list(al_sym("vec"), u);
      }
    } else if (al_equal(h, "len") ||
      al_equal(h, "fx+") ||
      al_equal(h, "fx-") ||
      al_equal(h, "fx*") ||
      al_equal(h, "fx/") ||
      al_equal(h, "string-find") ||
      al_equal(h, "int") ||
      al_equal(h, "byte")) {
      return al_sym("i64");
    } else if (al_equal(h, "cat") ||
      al_equal(h, "str") ||
      al_equal(h, "sub") ||
      al_equal(h, "string-downcase") ||
      al_equal(h, "string-upcase") ||
      al_equal(h, "format-sexp")) {
      return al_sym("str");
    } else if (al_equal(h, "sym")) {
      return al_sym("sym");
    } else if (al_equal(h, "f64+") ||
      al_equal(h, "f64-") ||
      al_equal(h, "f64*") ||
      al_equal(h, "f64/") ||
      al_equal(h, "float")) {
      return al_sym("f64");
    } else if (al_equal(h, "null") ||
      al_equal(h, "pairp") ||
      al_equal(h, "vecp") ||
      al_equal(h, "mapp") ||
      al_equal(h, "numberp") ||
      al_equal(h, "stringp") ||
      al_equal(h, "symbolp") ||
      al_equal(h, "f64p") ||
      al_equal(h, "not") ||
      al_equal(h, "equal") ||
      al_equal(h, "eq") ||
      al_equal(h, "<") ||
      al_equal(h, ">") ||
      al_equal(h, "<=") ||
      al_equal(h, ">=") ||
      al_equal(h, "=") ||
      al_equal(h, "fx<") ||
      al_equal(h, "fx>") ||
      al_equal(h, "fx<=") ||
      al_equal(h, "fx>=") ||
      al_equal(h, "fx=") ||
      al_equal(h, "f64<") ||
      al_equal(h, "f64>") ||
      al_equal(h, "f64=")) {
      return al_sym("bool");
    } else if ((al_equal(h, "+") || al_equal(h, "-") || al_equal(h, "*")) && al_is_pair(args)) {
      if (xae_t15_all_raw_ty_p(args, env, ctx, "i64")) {
        return al_sym("i64");
      } else if (xae_t15_all_raw_ty_p(args, env, ctx, "f64")) {
        return al_sym("f64");
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Infers a conservative raw surface type for an expression during trait and generic resolution.
[[nodiscard]] AlVal xae_t15_infer_raw_ty(auto e, auto env, auto ctx) {
  if (al_is_null(e)) {
    return nullptr;
  } else if (al_eq(e, true)) {
    return al_sym("bool");
  } else if (al_is_str(e)) {
    return al_sym("str");
  } else if (al_is_f64(e)) {
    return al_sym("f64");
  } else if (al_is_int(e)) {
    if (al_truthy(xae_fix61p(e))) {
      return al_sym("i64");
    } else if ((e >= int64_t{-9223372036854775807LL-1}) && (e <= int64_t{9223372036854775807LL})) {
      return nullptr;
    } else {
      return al_sym("int");
    }
  } else if (al_is_sym(e)) {
    return al_map_get_or(env, al_string_downcase(al_str(e)), nullptr);
  } else if (al_is_pair(e) &&
    al_truthy(xae_proper_list_p(e)) &&
    al_is_sym(al_head(e)) &&
    (!al_is_null(al_head(e)))) {
    return xae_t15_infer_call_raw_ty(al_string_downcase(al_str(al_head(e))), al_tail(e), env, ctx);
  } else {
    return nullptr;
  }
}

/// Builds a lowercase key -> field-type map from parsed record fields for order-independent matching.
// local
[[nodiscard]] AlVal xae_t15_rec_fmap_raw(auto flds, auto acc) {
  if (!al_is_pair(flds)) {
    return acc;
  } else {
    return xae_t15_rec_fmap_raw(
      al_tail(flds),
      al_put(acc, al_at_c<0>(al_head(flds)), al_at_c<2>(al_head(flds)))
    );
  }
}

/// Matches each field of parsed pattern record `pfs` against actual record field map `afm`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t15_match_rec_fields(auto pfs, auto afm, auto tpset, auto smap, auto binds) {
  if (!al_is_pair(pfs)) {
    return std::make_tuple(true, binds);
  } else {
    const auto pf = al_head(pfs);
    const auto k = al_at_c<0>(pf);
    const auto pt = al_at_c<2>(pf);
    if (al_has(afm, k)) {
      const auto [ok, b2] = xae_t15_match_ty(pt, al_get(afm, k), tpset, smap, binds);
      if (al_truthy(ok)) {
        return xae_t15_match_rec_fields(al_tail(pfs), afm, tpset, smap, b2);
      } else {
        return std::make_tuple(nullptr, binds);
      }
    } else if (al_truthy(al_at_c<1>(pf))) {
      return xae_t15_match_rec_fields(al_tail(pfs), afm, tpset, smap, binds);
    } else {
      return std::make_tuple(nullptr, binds);
    }
  }
}

/// Expands non-variable, non-projection surface types for matching (stripping refinement wrappers to their base).
// local
[[nodiscard]] AlVal xae_t15_match_norm(auto ty, auto tpset, auto smap) {
  const auto et = [&]() -> AlVal {
    if (al_is_null(ty) ||
      (al_is_sym(ty) && (!al_is_null(ty)) && al_has(tpset, al_string_downcase(al_str(ty)))) ||
      (al_is_pair(ty) &&
        al_is_sym(al_head(ty)) &&
        (!al_is_null(al_head(ty))) &&
        (!(al_is_null(xae_t15_lookup_assoc(al_string_downcase(al_str(al_head(ty))), smap)))))) {
      return ty;
    } else {
      return xae_expand_type(ty, smap, tpset, AlMap{}, AlMap{});
    }
  }();
  if (al_truthy(xae_t12_refine_p(et, smap, tpset))) {
    return al_head(et);
  } else {
    return et;
  }
}

/// Checked type-pattern matcher binding variables in `tpset` (skipping projections and matching records by key).
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t15_match_ty(auto pat, auto act, auto tpset, auto smap, auto binds) {
  if (al_is_null(act) || (al_is_sym(act) && al_equal(al_string_downcase(al_str(act)), "any"))) {
    return std::make_tuple(true, binds);
  } else if (al_is_pair(pat) &&
    al_is_sym(al_head(pat)) &&
    (!al_is_null(al_head(pat))) &&
    (!(al_is_null(xae_t15_lookup_assoc(al_string_downcase(al_str(al_head(pat))), smap))))) {
    return std::make_tuple(true, binds);
  } else if (al_is_sym(pat) && (!al_is_null(pat)) && al_has(tpset, al_string_downcase(al_str(pat)))) {
    const auto pl = al_string_downcase(al_str(pat));
    if (al_has(binds, pl)) {
      if (al_equal(xae_t15_ty_norm_str(al_get(binds, pl)), xae_t15_ty_norm_str(act))) {
        return std::make_tuple(true, binds);
      } else {
        return std::make_tuple(nullptr, binds);
      }
    } else {
      return std::make_tuple(true, al_put(binds, pl, act));
    }
  } else {
    const auto p = xae_t15_match_norm(pat, tpset, smap);
    const auto a = xae_t15_match_norm(act, AlMap{}, smap);
    if (al_is_sym(p) && (!al_is_null(p))) {
      const auto pl = al_string_downcase(al_str(p));
      if (al_equal(pl, "any") || (al_is_sym(a) && al_equal(pl, al_string_downcase(al_str(a))))) {
        return std::make_tuple(true, binds);
      } else {
        return std::make_tuple(nullptr, binds);
      }
    } else if (al_truthy(xae_t15_record_form_p(p)) && al_truthy(xae_t15_record_form_p(a))) {
      const auto pr = xae_t15_parse_record(p);
      const auto ar = xae_t15_parse_record(a);
      return xae_t15_match_rec_fields(
        al_at_c<1>(pr),
        xae_t15_rec_fmap_raw(al_at_c<1>(ar), AlMap{}),
        tpset,
        smap,
        binds
      );
    } else if (al_is_pair(p) &&
      al_is_pair(a) &&
      al_truthy(xae_proper_list_p(p)) &&
      al_truthy(xae_proper_list_p(a)) &&
      (xae_proper_list_len_loop(p, int64_t{0}) == xae_proper_list_len_loop(a, int64_t{0})) &&
      al_is_sym(al_head(p)) &&
      al_is_sym(al_head(a)) &&
      al_equal(al_string_downcase(al_str(al_head(p))), al_string_downcase(al_str(al_head(a))))) {
      return xae_t15_match_ty_list(al_tail(p), al_tail(a), tpset, smap, binds);
    } else {
      return std::make_tuple(nullptr, binds);
    }
  }
}

/// Matches two lists of surface types element-wise.
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t15_match_ty_list(auto ps, auto as, auto tpset, auto smap, auto binds) {
  if (!al_is_pair(ps)) {
    return std::make_tuple(true, binds);
  } else {
    const auto [ok, b2] = xae_t15_match_ty(al_head(ps), al_head(as), tpset, smap, binds);
    if (al_truthy(ok)) {
      return xae_t15_match_ty_list(al_tail(ps), al_tail(as), tpset, smap, b2);
    } else {
      return std::make_tuple(nullptr, binds);
    }
  }
}

/// Strips `!` uniqueness annotations from a surface type so a runtime guard lambda passes validation cleanly.
[[nodiscard]] AlVal xae_t15_strip_bang_ty(auto texpr) {
  if (al_is_sym(texpr) && (!al_is_null(texpr)) && al_truthy(xae_sym_bang_p(texpr))) {
    const auto s = al_string_downcase(al_str(texpr));
    if (al_truthy(xae_cap_name_valid_p(al_sub(s, int64_t{1}, al_len(s)))) || al_equal(s, "!pure")) {
      return texpr;
    } else {
      return al_sym(al_sub(s, int64_t{1}, al_len(s)));
    }
  } else if (al_is_pair(texpr) && al_is_sym(al_head(texpr)) && (!al_is_null(al_head(texpr)))) {
    const auto h = al_string_downcase(al_str(al_head(texpr)));
    if (al_equal(h, "quote")) {
      return texpr;
    } else if (al_equal(h, "!")) {
      if (al_is_pair(al_tail(texpr))) {
        return xae_t15_strip_bang_ty(al_head(al_tail(texpr)));
      } else {
        return texpr;
      }
    } else {
      return al_cons(xae_t15_strip_bang_ty(al_head(texpr)), xae_t15_strip_bang_list(al_tail(texpr), nullptr));
    }
  } else if (al_is_pair(texpr)) {
    return al_cons(xae_t15_strip_bang_ty(al_head(texpr)), xae_t15_strip_bang_ty(al_tail(texpr)));
  } else {
    return texpr;
  }
}

/// Maps `xae-t15-strip-bang-ty` over a list.
// local
[[nodiscard]] AlVal xae_t15_strip_bang_list(auto xs, auto acc) {
  if (!al_is_pair(xs)) {
    return al_reverse(acc);
  } else {
    return xae_t15_strip_bang_list(al_tail(xs), al_cons(xae_t15_strip_bang_ty(al_head(xs)), acc));
  }
}

/// True when `texpr` still mentions an unbound variable of `tpset` or an unreduced associated-type projection.
[[nodiscard]] bool xae_t15_has_open_ty_p(auto texpr, auto tpset, auto smap) {
  if (al_is_sym(texpr) && (!al_is_null(texpr))) {
    return al_has(tpset, al_string_downcase(al_str(texpr)));
  } else if (al_is_pair(texpr) && al_is_sym(al_head(texpr)) && (!al_is_null(al_head(texpr)))) {
    const auto h = al_string_downcase(al_str(al_head(texpr)));
    if (al_equal(h, "quote")) {
      return false;
    } else if (!(al_is_null(xae_t15_lookup_assoc(h, smap)))) {
      return true;
    } else {
      return xae_t15_list_has_open_ty_p(al_tail(texpr), tpset, smap);
    }
  } else if (al_is_pair(texpr)) {
    return (xae_t15_has_open_ty_p(al_head(texpr), tpset, smap) ||
      xae_t15_has_open_ty_p(al_tail(texpr), tpset, smap));
  } else {
    return false;
  }
}

/// Checks `xae-t15-has-open-ty-p` across a list of type expressions.
// local
[[nodiscard]] bool xae_t15_list_has_open_ty_p(auto xs, auto tpset, auto smap) {
  if (!al_is_pair(xs)) {
    return false;
  } else if (xae_t15_has_open_ty_p(al_head(xs), tpset, smap)) {
    return true;
  } else {
    return xae_t15_list_has_open_ty_p(al_tail(xs), tpset, smap);
  }
}

/// True when `texpr` contains an associated-type projection or a record referencing a type variable in `tpset`.
[[nodiscard]] bool xae_t15_needs_guard_ty_p(auto texpr, auto tpset, auto smap) {
  if (al_is_pair(texpr) && al_is_sym(al_head(texpr)) && (!al_is_null(al_head(texpr)))) {
    const auto h = al_string_downcase(al_str(al_head(texpr)));
    if (al_equal(h, "quote")) {
      return false;
    } else if (!(al_is_null(xae_t15_lookup_assoc(h, smap)))) {
      return true;
    } else if (al_truthy(xae_t15_record_head_p(h))) {
      return xae_t15_has_open_ty_p(texpr, tpset, smap);
    } else {
      return xae_t15_list_needs_guard_p(al_tail(texpr), tpset, smap);
    }
  } else if (al_is_pair(texpr)) {
    return (xae_t15_needs_guard_ty_p(al_head(texpr), tpset, smap) ||
      xae_t15_needs_guard_ty_p(al_tail(texpr), tpset, smap));
  } else {
    return false;
  }
}

/// Checks `xae-t15-needs-guard-ty-p` across a list of parameter types.
[[nodiscard]] bool xae_t15_list_needs_guard_p(auto xs, auto tpset, auto smap) {
  if (!al_is_pair(xs)) {
    return false;
  } else if (xae_t15_needs_guard_ty_p(al_head(xs), tpset, smap)) {
    return true;
  } else {
    return xae_t15_list_needs_guard_p(al_tail(xs), tpset, smap);
  }
}

