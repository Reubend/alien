// [Alien pure view (cpp) | 126 fns, 0 structs | 8 effectful]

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
template <typename C, typename I, typename D> inline auto al_vec_get_or(const C& c, const I& idx, const D& d) {
  using DC = std::decay_t<C>;
  if constexpr (requires { c.size(); c[std::size_t{0}]; } && !std::is_same_v<DC, std::string>) {
    using E = typename DC::value_type;
    const int64_t n = static_cast<int64_t>(c.size()), raw = al_int(idx), k = raw < 0 ? raw + n : raw;
    return (k >= 0 && k < n) ? c[static_cast<std::size_t>(k)] : static_cast<E>(d);
  } else { (void)c; (void)idx; return AlVal(d); }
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
inline std::string al_format_sexp(const AlVal&) { return {}; }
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
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}
inline int64_t al_bytes_find_byte(const std::string& s, int64_t start, int64_t b) {
  if (start < 0 || static_cast<std::size_t>(start) >= s.size()) return -1;
  const auto pos = s.find(static_cast<char>(b & 255), static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}
inline int64_t al_bytes_skip_ws(const std::string& s, int64_t i) {
  while (i >= 0 && static_cast<std::size_t>(i) < s.size()) {
    const unsigned char c = static_cast<unsigned char>(s[static_cast<std::size_t>(i)]);
    if (c == 32 || c == 9 || c == 10 || c == 13) ++i; else break;
  }
  return i;
}
inline int64_t al_bytes_scan_atom(const std::string& s, int64_t i) {
  while (i >= 0 && static_cast<std::size_t>(i) < s.size()) {
    const unsigned char c = static_cast<unsigned char>(s[static_cast<std::size_t>(i)]);
    if (c <= 32 || c == '(' || c == ')' || c == '"' || c == ';') break;
    ++i;
  }
  return i;
}
inline std::string al_bytes_u32(int64_t) { return std::string(4, '\0'); }
inline std::vector<AlVal> al_try_parse_lisp(const std::string&) { return {}; }

[[nodiscard]] std::tuple<AlVal, AlVal> xal_iface_hdr_loop(auto s, auto i, auto n, auto depth, auto bdepth, auto mode, auto may_if, auto acc);
[[nodiscard]] bool xal_xif_tgen_retry_p(XalStrlist metas);
[[nodiscard]] AlVal xal_xif_meta_dup_key_1(std::string m);
[[nodiscard]] AlVal xal_xif_trait_collide_loop(int64_t i, int64_t n, XalIdxvecmap imap, std::unordered_map<std::string, XalIntlist> owners, std::unordered_map<std::string, int64_t> mowners, std::unordered_map<std::string, int64_t> iowners, std::unordered_map<std::string, AlVal> sowners, XalStrlist paths);
[[nodiscard]] std::vector<AlVal> xal_imported_descs(XalStrlist names, std::string tname, std::vector<AlVal> acc);
[[nodiscard]] std::vector<AlVal> xal_xif_context(XalIdxvecmap imap, int64_t n, XalStrset ovr);
[[nodiscard]] XalStrset xal_stdlib_overrides_bin(std::string tbin, int64_t pos, int64_t n, XalIntmap std_, XalStrset acc);
[[nodiscard]] XalIntlist xal_xif_trig_idxs(std::string tok, std::unordered_map<std::string, XalIntlist> tmap);
[[nodiscard]] XalStrlist xal_xif_meta_items_one(XalStrlist metas, XalStrlist acc);
[[nodiscard]] XalStrlist xal_xif_syms_loop(auto stk, XalStrlist acc);
[[nodiscard]] XalStrset xal_xif_impl_names_loop(AlVal ps, XalVecmap smap, XalStrset acc);
[[nodiscard]] XalStrset xal_xif_mark_sig_names(XalStrlist metas, XalVecmap smap, XalStrset acc);
[[nodiscard]] XalStrset xal_xif_mark_syms(std::vector<AlVal> stk, XalVecmap smap, XalStrset acc, int64_t n);
[[nodiscard]] XalStrset xal_xif_union_keys(XalStrlist xs, XalStrset set);
[[nodiscard]] std::string xal_xif_meta_text_refine(int64_t self, std::string cbin, std::string pbin, std::string ibin, std::vector<AlVal> ictx);
[[nodiscard]] std::string xal_xif_text_of(std::vector<AlVal> ms, std::string cbin, std::vector<AlVal> ictx);

/// True when string `s` is in list `xs`.
[[nodiscard]] bool xal_xif_rec_seen_p(std::string s, auto xs) {
  if (al_is_null(xs)) {
    return false;
  } else if (al_equal(al_head(xs), s)) {
    return true;
  } else {
    return xal_xif_rec_seen_p(s, al_tail(xs));
  }
}

/// Validates the items of one record form: fields, then an optional `&open [row]` tail, with no duplicate key.
[[nodiscard]] bool xal_xif_rec_items_ok_p(auto items, auto seen) {
  if (al_is_null(items)) {
    return true;
  } else if (!al_is_pair(items)) {
    return false;
  } else if (al_is_sym(al_head(items)) &&
    (!al_is_null(al_head(items))) &&
    al_equal(al_string_downcase(al_str(al_head(items))), "&open")) {
    return (al_is_null(al_tail(items)) ||
      (al_is_pair(al_tail(items)) &&
        al_is_null(al_tail(al_tail(items))) &&
        al_is_sym(al_head(al_tail(items))) &&
        (!al_is_null(al_head(al_tail(items)))) &&
        (!(al_eq(al_head(al_tail(items)), true))) &&
        (!(al_at_c<0>(al_str(al_head(al_tail(items)))) == int64_t{33})) &&
        (!al_truthy(xal_xif_rec_kw_p(al_head(al_tail(items)))))));
  } else {
    const auto it = al_head(items);
    return (al_is_pair(it) &&
      al_truthy(xal_xif_proper_list_p(it)) &&
      al_truthy(xal_xif_rec_kw_p(al_head(it))) &&
      ((xal_list_len(it) == int64_t{2}) ||
        ((xal_list_len(it) == int64_t{3}) &&
          al_is_sym(al_nth(int64_t{1}, it)) &&
          (!(al_is_null(al_nth(int64_t{1}, it)))) &&
          al_equal(al_string_downcase(al_str(al_nth(int64_t{1}, it))), ":opt"))) &&
      (!(xal_xif_rec_seen_p(al_str(al_head(it)), seen))) &&
      xal_xif_rec_items_ok_p(al_tail(items), al_cons(al_str(al_head(it)), seen)));
  }
}

/// Pushes the field types of a (validated) record form's items onto the walk stack, so nested records are checked.
[[nodiscard]] AlVal xal_xif_rec_push_types(auto items, auto rem) {
  if (!al_is_pair(items)) {
    return rem;
  } else if (al_is_pair(al_head(items)) && al_is_pair(al_tail(al_head(items)))) {
    return xal_xif_rec_push_types(
      al_tail(items),
      al_cons(al_if(al_is_pair(al_tail(al_tail(al_head(items)))), [&]() { return al_nth(int64_t{2}, al_head(items)); }, [&]() { return al_nth(int64_t{1}, al_head(items)); }), rem)
    );
  } else {
    return xal_xif_rec_push_types(al_tail(items), rem);
  }
}

/// Validate that an unescaped XIF1 'S' stub parses as one plain or generic/effect-poly def/defun matching the declared name with proper parameter list.
[[nodiscard]] bool xal_xif_valid_stub_p(std::string name, std::string stub) {
  return al_truthy(xal_xif_valid_stub_ar_p(name, int64_t{-1}, stub));
}

/// S line body "name arity stub": returns (vec name arity stub-text) or nil
[[nodiscard]] AlVal xal_xif_parse_sig(std::string body) {
  const auto n = al_len(body);
  const auto s1 = al_string_find(body, " ", int64_t{0});
  if (s1 <= int64_t{0}) {
    return nullptr;
  } else {
    const auto s2 = al_string_find(body, " ", al_fx_add(s1, int64_t{1}));
    if (s2 <= al_fx_add(s1, int64_t{1})) {
      return nullptr;
    } else if (!(al_truthy(xal_is_int_slice(body, al_fx_add(s1, int64_t{1}), s2)))) {
      return nullptr;
    } else {
      const auto nm = xal_unesc_slice(body, int64_t{0}, s1);
      const auto stub = xal_xif_unesc_line(body, al_fx_add(s2, int64_t{1}), n);
      if (al_is_null(nm) || al_is_null(stub)) {
        return nullptr;
      } else {
        const auto [ar, ok] = xal_parse_int_slice(body, al_fx_add(s1, int64_t{1}), s2);
        if (al_truthy(ok) && (ar >= int64_t{0}) && al_truthy(xal_xif_valid_stub_ar_p(nm, ar, stub))) {
          return std::vector<AlVal>{nm, ar, stub};
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Parses interface text -> (values (vec trigs metas sigs) err). metas: sexp texts, sigs: (vec name ar stub) in order.
[[nodiscard]] std::tuple<AlVal, AlVal> xal_xif_parse_loop(std::string text, int64_t pos, int64_t n, bool seen_t, XalStrlist trigs, XalStrlist metas, XalVeclist sigs) {
  if (pos >= n) {
    if (!al_truthy(xal_t18_iface_meta_ok_p(metas))) {
      return std::make_tuple(nullptr, "Malformed interface metadata line");
    } else if (!(al_truthy(xal_t21_iface_ok_p(metas, sigs)))) {
      return std::make_tuple(nullptr, "cross-unit interface of unit uses Wave-T21 records without the t21 marker");
    } else {
      return std::make_tuple(std::vector<AlVal>{trigs, al_reverse(metas), al_reverse(sigs)}, nullptr);
    }
  } else {
    const auto e = xal_xif_line_end(text, pos, n);
    const auto nxt = al_fx_add(e, int64_t{1});
    if (e == pos) {
      return xal_xif_parse_loop(text, nxt, n, seen_t, trigs, metas, sigs);
    } else {
      const auto c = al_at(text, pos);
      if ((al_fx_sub(e, pos) > int64_t{1}) &&
        (al_at(text, al_fx_add(pos, int64_t{1})) == int64_t{32})) {
        if (c == int64_t{84}) {
          if (seen_t) {
            return std::make_tuple(nullptr, "Duplicate interface trigger line");
          } else {
            const auto [ts, terr] = xal_xif_split_sp(
              text,
              al_fx_add(pos, int64_t{2}),
              e,
              al_fx_add(pos, int64_t{2}),
              nullptr
            );
            if (al_truthy(terr)) {
              return std::make_tuple(nullptr, terr);
            } else {
              return xal_xif_parse_loop(text, nxt, n, true, ts, metas, sigs);
            }
          }
        } else if (c == int64_t{77}) {
          const auto m = xal_xif_unesc_line(text, al_fx_add(pos, int64_t{2}), e);
          if (al_truthy(m) && al_truthy(xal_xif_valid_meta_p(m))) {
            return xal_xif_parse_loop(text, nxt, n, seen_t, trigs, al_cons(m, metas), sigs);
          } else {
            return std::make_tuple(nullptr, "Malformed interface metadata line");
          }
        } else if (c == int64_t{83}) {
          const auto sg = xal_xif_parse_sig(al_sub(text, al_fx_add(pos, int64_t{2}), e));
          if (al_truthy(sg)) {
            return xal_xif_parse_loop(text, nxt, n, seen_t, trigs, metas, al_cons(sg, sigs));
          } else {
            return std::make_tuple(nullptr, "Malformed interface signature line");
          }
        } else {
          return std::make_tuple(nullptr, "Unknown interface line");
        }
      } else if ((c == int64_t{84}) && (al_fx_sub(e, pos) == int64_t{1})) {
        if (seen_t) {
          return std::make_tuple(nullptr, "Duplicate interface trigger line");
        } else {
          return xal_xif_parse_loop(text, nxt, n, true, nullptr, metas, sigs);
        }
      } else {
        return std::make_tuple(nullptr, "Unknown interface line");
      }
    }
  }
}

/// Validate the 'XIF1\n' header and parse a cached module interface into triggers, metas, and typed signatures; the
/// W13-C shard (xa-xao-abi-entry-check) vets the interface's `abi-entry` records first.
[[nodiscard]] std::tuple<AlVal, AlVal> xal_xif_parse(std::string text) {
  if (!(al_string_eq_at(text, int64_t{0}, "XIF1\n"))) {
    return std::make_tuple(nullptr, "Invalid interface header");
  } else if (!al_truthy(xa_xao_abi_entry_check(text))) {
    return std::make_tuple(nullptr, "Invalid interface abi-entry record");
  } else {
    return xal_xif_parse_loop(text, int64_t{5}, al_len(text), false, nullptr, nullptr, nullptr);
  }
}

/// Compute the content-addressed cache filename ('xif_<hash>.xif') for a unit's interface file.
[[nodiscard]] std::string xal_xif_path(std::string cache_dir, std::string comp_key, std::string h16) {
  return xal_path_join(
    cache_dir,
    al_cat("xif_", xal_hash16_multi(al_list(comp_key, "xif5", h16)), ".xif")
  );
}

/// Check whether a byte is a true parse-lisp delimiter (whitespace 9/10/13/32 or syntax delimiters).
[[nodiscard]] bool xal_prescan_delim_p(int64_t c) {
  return ((c == int64_t{32}) ||
    (c == int64_t{10}) ||
    (c == int64_t{9}) ||
    (c == int64_t{13}) ||
    (c == int64_t{40}) ||
    (c == int64_t{41}) ||
    (c == int64_t{59}) ||
    (c == int64_t{34}) ||
    (c == int64_t{39}) ||
    (c == int64_t{44}) ||
    (c == int64_t{96}));
}

/// Scan end index of an unescaped Lisp atom token starting at i, stopping on true parse-lisp delimiters, escapes, or non-WS control bytes.
[[nodiscard]] int64_t xal_prescan_atom_end(std::string s, int64_t i, int64_t n) {
  if (i >= n) {
    return i;
  } else {
    const auto c = al_at(s, i);
    if (xal_prescan_delim_p(c) || (c < int64_t{32}) || (c == int64_t{124}) || (c == int64_t{92})) {
      return i;
    } else {
      return xal_prescan_atom_end(s, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// Test whether a top-level form head keyword requires XIF1 interface extraction.
[[nodiscard]] bool xal_iface_head_kw_p(std::string tok) {
  return (al_equal(tok, "defmacro") ||
    al_equal(tok, "module") ||
    al_equal(tok, "struct") ||
    al_equal(tok, "defstruct") ||
    al_equal(tok, "newtype") ||
    al_equal(tok, "data") ||
    al_equal(tok, "trait") ||
    al_equal(tok, "impl") ||
    al_equal(tok, "type") ||
    al_equal(tok, "extern-c") ||
    al_equal(tok, "export-c"));
}

/// Conservatively scan source text to test whether xa-xao-iface could emit any non-empty triggers, metas, or sigs.
[[nodiscard]] bool xal_unit_may_have_iface_loop(std::string s, int64_t i, int64_t n, int64_t depth, int64_t hst) {
  if (i >= n) {
    return (!(depth == int64_t{0}));
  } else {
    const auto c = al_at(s, i);
    if ((c == int64_t{32}) || (c == int64_t{10}) || (c == int64_t{9}) || (c == int64_t{13})) {
      return xal_unit_may_have_iface_loop(
        s,
        al_bytes_skip_ws(s, al_fx_add(i, int64_t{1})),
        n,
        depth,
        hst
      );
    } else if (c < int64_t{32}) {
      return true;
    } else if (c == int64_t{59}) {
      const auto nl = al_bytes_find_byte(s, al_fx_add(i, int64_t{1}), int64_t{10});
      return xal_unit_may_have_iface_loop(
        s,
        al_if((nl < int64_t{0}), [&]() { return n; }, [&]() { return al_fx_add(nl, int64_t{1}); }),
        n,
        depth,
        hst
      );
    } else if (c == int64_t{34}) {
      if ((hst >= int64_t{1}) && (hst <= int64_t{4})) {
        return true;
      } else {
        return xal_unit_may_have_iface_loop(
          s,
          xal_mac_skip_str(s, al_fx_add(i, int64_t{1}), n),
          n,
          depth,
          (((hst == int64_t{5}) || (hst == int64_t{6})) ? int64_t{0} : hst)
        );
      }
    } else if (c == int64_t{124}) {
      if ((hst >= int64_t{1}) && (hst <= int64_t{6})) {
        return true;
      } else {
        const auto res = xal_mac_scan_bar(s, al_fx_add(i, int64_t{1}), n, int64_t{0}, true);
        if (al_truthy(al_head(res))) {
          return true;
        } else {
          return xal_unit_may_have_iface_loop(s, al_tail(res), n, depth, int64_t{0});
        }
      }
    } else if (c == int64_t{92}) {
      if ((hst >= int64_t{1}) && (hst <= int64_t{6})) {
        return true;
      } else {
        return xal_unit_may_have_iface_loop(
          s,
          al_bytes_scan_atom(s, al_fx_add(i, int64_t{1})),
          n,
          depth,
          int64_t{0}
        );
      }
    } else if ((c == int64_t{39}) || (c == int64_t{96}) || (c == int64_t{44})) {
      if ((hst >= int64_t{1}) && (hst <= int64_t{4})) {
        return true;
      } else {
        return xal_unit_may_have_iface_loop(s, al_fx_add(i, int64_t{1}), n, depth, int64_t{0});
      }
    } else if ((c == int64_t{35}) &&
      (al_fx_add(i, int64_t{1}) < n) &&
      (al_at(s, al_fx_add(i, int64_t{1})) == int64_t{40})) {
      if ((hst >= int64_t{1}) && (hst <= int64_t{4})) {
        return true;
      } else {
        return xal_unit_may_have_iface_loop(s, al_fx_add(i, int64_t{1}), n, depth, int64_t{0});
      }
    } else if (c == int64_t{40}) {
      if (depth == int64_t{0}) {
        return xal_unit_may_have_iface_loop(s, al_fx_add(i, int64_t{1}), n, int64_t{1}, int64_t{1});
      } else if (hst == int64_t{1}) {
        return true;
      } else if (hst == int64_t{2}) {
        return true;
      } else if (hst == int64_t{3}) {
        return xal_unit_may_have_iface_loop(
          s,
          al_fx_add(i, int64_t{1}),
          n,
          al_fx_add(depth, int64_t{1}),
          int64_t{4}
        );
      } else if (hst == int64_t{4}) {
        return true;
      } else if (hst == int64_t{5}) {
        return xal_unit_may_have_iface_loop(
          s,
          al_fx_add(i, int64_t{1}),
          n,
          al_fx_add(depth, int64_t{1}),
          int64_t{6}
        );
      } else {
        return xal_unit_may_have_iface_loop(
          s,
          al_fx_add(i, int64_t{1}),
          n,
          al_fx_add(depth, int64_t{1}),
          int64_t{0}
        );
      }
    } else if (c == int64_t{41}) {
      if (depth <= int64_t{0}) {
        return true;
      } else if ((depth == int64_t{2}) && (hst == int64_t{4})) {
        return xal_unit_may_have_iface_loop(s, al_fx_add(i, int64_t{1}), n, int64_t{1}, int64_t{5});
      } else if (depth == int64_t{1}) {
        return xal_unit_may_have_iface_loop(s, al_fx_add(i, int64_t{1}), n, int64_t{0}, int64_t{0});
      } else {
        return xal_unit_may_have_iface_loop(
          s,
          al_fx_add(i, int64_t{1}),
          n,
          al_fx_sub(depth, int64_t{1}),
          int64_t{0}
        );
      }
    } else {
      const auto e = al_bytes_scan_atom(s, al_fx_add(i, int64_t{1}));
      if (((c == int64_t{100}) || (c == int64_t{68})) && al_truthy(xal_mac_match_at_p(s, i, n))) {
        return true;
      } else if ((al_fx_sub(e, i) == int64_t{6}) &&
        ((c == int64_t{118}) || (c == int64_t{86})) &&
        al_equal(al_string_downcase(al_sub(s, i, e)), "values")) {
        return true;
      } else if (hst == int64_t{1}) {
        const auto tok = al_string_downcase(al_sub(s, i, e));
        if (xal_iface_head_kw_p(tok)) {
          return true;
        } else if (al_equal(tok, "def") || al_equal(tok, "defun")) {
          return xal_unit_may_have_iface_loop(s, e, n, depth, int64_t{2});
        } else {
          return xal_unit_may_have_iface_loop(s, e, n, depth, int64_t{0});
        }
      } else if (hst == int64_t{2}) {
        return xal_unit_may_have_iface_loop(s, e, n, depth, int64_t{3});
      } else if (hst == int64_t{3}) {
        if (al_equal(al_string_downcase(al_sub(s, i, e)), "nil")) {
          return xal_unit_may_have_iface_loop(s, e, n, depth, int64_t{5});
        } else {
          return true;
        }
      } else if (hst == int64_t{4}) {
        if (c == int64_t{33}) {
          return true;
        } else {
          return xal_unit_may_have_iface_loop(s, e, n, depth, int64_t{4});
        }
      } else if (hst == int64_t{5}) {
        if (((al_fx_sub(e, i) == int64_t{2}) &&
            (c == int64_t{45}) &&
            (al_at(s, al_fx_add(i, int64_t{1})) == int64_t{62})) ||
          ((c == int64_t{33}) && (al_fx_sub(e, i) >= int64_t{2}))) {
          return true;
        } else {
          return xal_unit_may_have_iface_loop(s, e, n, depth, int64_t{0});
        }
      } else if (hst == int64_t{6}) {
        if ((c == int64_t{33}) && (al_fx_sub(e, i) >= int64_t{2})) {
          return true;
        } else {
          return xal_unit_may_have_iface_loop(s, e, n, depth, int64_t{0});
        }
      } else {
        return xal_unit_may_have_iface_loop(s, e, n, depth, int64_t{0});
      }
    }
  }
}

/// Conservative fast check deciding whether a unit's source may have a non-empty XIF1 interface.
[[nodiscard]] bool xal_unit_may_have_iface_p(auto src) {
  if (al_is_null(src)) {
    return true;
  } else {
    const auto n = al_len(src);
    return xal_unit_may_have_iface_loop(
      al_narrow<std::string>(src),
      xal_skip_shebang(src, n),
      n,
      int64_t{0},
      int64_t{0}
    );
  }
}

/// Append a length-prefixed token onto the XIF header fingerprint accumulator.
[[nodiscard]] AlVal xal_xif_push_tok(auto acc, auto tok) {
  return al_cons(tok, al_cons(al_bytes_u32(al_len(tok)), acc));
}

/// Advance the interface header state at a list opener.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xal_iface_hdr_open(std::string s, int64_t i, int64_t n, int64_t depth, int64_t bdepth, int64_t mode, bool may_if, std::vector<std::string> acc) {
  if (depth == bdepth) {
    return xal_iface_hdr_loop(
      s,
      al_fx_add(i, int64_t{1}),
      n,
      al_fx_add(depth, int64_t{1}),
      bdepth,
      int64_t{1},
      may_if,
      acc
    );
  } else if ((mode == int64_t{1}) ||
    (mode == int64_t{3}) ||
    (mode == int64_t{12}) ||
    (mode == int64_t{13})) {
    return std::make_tuple(nullptr, true);
  } else if (mode == int64_t{4}) {
    return xal_iface_hdr_loop(
      s,
      al_fx_add(i, int64_t{1}),
      n,
      al_fx_add(depth, int64_t{1}),
      bdepth,
      int64_t{12},
      true,
      xal_xif_push_tok(acc, "(")
    );
  } else if (mode == int64_t{2}) {
    return xal_iface_hdr_loop(
      s,
      al_fx_add(i, int64_t{1}),
      n,
      al_fx_add(depth, int64_t{1}),
      bdepth,
      int64_t{2},
      may_if,
      xal_xif_push_tok(acc, "(")
    );
  } else if (mode == int64_t{5}) {
    return xal_iface_hdr_loop(
      s,
      al_fx_add(i, int64_t{1}),
      n,
      al_fx_add(depth, int64_t{1}),
      bdepth,
      int64_t{6},
      may_if,
      xal_xif_push_tok(acc, "(")
    );
  } else if (mode == int64_t{6}) {
    return xal_iface_hdr_loop(
      s,
      al_fx_add(i, int64_t{1}),
      n,
      al_fx_add(depth, int64_t{1}),
      bdepth,
      int64_t{6},
      true,
      xal_xif_push_tok(acc, "(")
    );
  } else if ((mode == int64_t{7}) || (mode == int64_t{10})) {
    return xal_iface_hdr_loop(
      s,
      al_fx_add(i, int64_t{1}),
      n,
      al_fx_add(depth, int64_t{1}),
      bdepth,
      int64_t{11},
      may_if,
      acc
    );
  } else if ((mode == int64_t{8}) || (mode == int64_t{9})) {
    return xal_iface_hdr_loop(
      s,
      al_fx_add(i, int64_t{1}),
      n,
      al_fx_add(depth, int64_t{1}),
      bdepth,
      int64_t{9},
      true,
      xal_xif_push_tok(acc, "(")
    );
  } else {
    return xal_iface_hdr_loop(
      s,
      al_fx_add(i, int64_t{1}),
      n,
      al_fx_add(depth, int64_t{1}),
      bdepth,
      int64_t{0},
      may_if,
      acc
    );
  }
}

/// Close a list and finalize completed module, type or capability header tokens.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xal_iface_hdr_close(std::string s, int64_t i, int64_t n, int64_t depth, int64_t bdepth, int64_t mode, bool may_if, std::vector<std::string> acc) {
  if (depth <= int64_t{0}) {
    return std::make_tuple(nullptr, true);
  } else if ((depth == int64_t{1}) && (bdepth == int64_t{1})) {
    return xal_iface_hdr_loop(
      s,
      al_fx_add(i, int64_t{1}),
      n,
      int64_t{0},
      int64_t{0},
      int64_t{0},
      may_if,
      xal_xif_push_tok(acc, ")mod")
    );
  } else if ((mode == int64_t{1}) ||
    (mode == int64_t{3}) ||
    (mode == int64_t{4}) ||
    (mode == int64_t{5}) ||
    (mode == int64_t{8})) {
    return std::make_tuple(nullptr, true);
  } else if (mode == int64_t{12}) {
    const auto nd = al_fx_sub(depth, int64_t{1});
    if (nd == al_fx_add(bdepth, int64_t{1})) {
      return xal_iface_hdr_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        nd,
        bdepth,
        int64_t{5},
        true,
        xal_xif_push_tok(acc, ")")
      );
    } else {
      return std::make_tuple(nullptr, true);
    }
  } else if (mode == int64_t{13}) {
    const auto nd = al_fx_sub(depth, int64_t{1});
    if (nd == al_fx_add(bdepth, int64_t{1})) {
      return xal_iface_hdr_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        nd,
        bdepth,
        int64_t{0},
        true,
        xal_xif_push_tok(acc, ")!cap")
      );
    } else {
      return std::make_tuple(nullptr, true);
    }
  } else if (mode == int64_t{2}) {
    const auto nd = al_fx_sub(depth, int64_t{1});
    return xal_iface_hdr_loop(
      s,
      al_fx_add(i, int64_t{1}),
      n,
      nd,
      bdepth,
      ((nd == bdepth) ? int64_t{0} : int64_t{2}),
      may_if,
      xal_xif_push_tok(acc, ")")
    );
  } else if (mode == int64_t{6}) {
    const auto nd = al_fx_sub(depth, int64_t{1});
    if (nd == al_fx_add(bdepth, int64_t{1})) {
      return xal_iface_hdr_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        nd,
        bdepth,
        int64_t{7},
        may_if,
        xal_xif_push_tok(acc, ")")
      );
    } else {
      return xal_iface_hdr_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        nd,
        bdepth,
        int64_t{6},
        may_if,
        xal_xif_push_tok(acc, ")")
      );
    }
  } else if (mode == int64_t{9}) {
    const auto nd = al_fx_sub(depth, int64_t{1});
    if (nd == al_fx_add(bdepth, int64_t{1})) {
      return xal_iface_hdr_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        nd,
        bdepth,
        int64_t{10},
        may_if,
        xal_xif_push_tok(acc, ")")
      );
    } else {
      return xal_iface_hdr_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        nd,
        bdepth,
        int64_t{9},
        may_if,
        xal_xif_push_tok(acc, ")")
      );
    }
  } else {
    return xal_iface_hdr_loop(
      s,
      al_fx_add(i, int64_t{1}),
      n,
      al_fx_sub(depth, int64_t{1}),
      bdepth,
      int64_t{0},
      may_if,
      acc
    );
  }
}

/// Record interface-relevant atoms, or give up the fast key when a token needs the full reader.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xal_iface_hdr_atom(std::string s, int64_t i, int64_t n, int64_t depth, int64_t bdepth, int64_t mode, bool may_if, std::vector<std::string> acc, int64_t c) {
  const auto e = xal_prescan_atom_end(s, i, n);
  if ((e < n) &&
    ((al_at(s, e) == int64_t{124}) ||
      (al_at(s, e) == int64_t{92}) ||
      ((al_at(s, e) < int64_t{32}) &&
        (!((al_at(s, e) == int64_t{9}) ||
          (al_at(s, e) == int64_t{10}) ||
          (al_at(s, e) == int64_t{13})))))) {
    return std::make_tuple(nullptr, true);
  } else if (((c == int64_t{100}) || (c == int64_t{68})) && al_truthy(xal_mac_match_at_p(s, i, n))) {
    return std::make_tuple(nullptr, true);
  } else if ((al_fx_sub(e, i) == int64_t{6}) &&
    ((c == int64_t{118}) || (c == int64_t{86})) &&
    al_equal(al_string_downcase(al_sub(s, i, e)), "values")) {
    return std::make_tuple(nullptr, true);
  } else if (depth == bdepth) {
    return xal_iface_hdr_loop(s, e, n, depth, bdepth, int64_t{0}, may_if, acc);
  } else if (mode == int64_t{1}) {
    const auto tok = al_string_downcase(al_sub(s, i, e));
    if (al_equal(tok, "defmacro")) {
      return std::make_tuple(nullptr, true);
    } else if (al_equal(tok, "struct") ||
      al_equal(tok, "defstruct") ||
      al_equal(tok, "newtype") ||
      al_equal(tok, "data") ||
      al_equal(tok, "type") ||
      al_equal(tok, "export") ||
      al_equal(tok, "import") ||
      al_equal(tok, "extern-c") ||
      al_equal(tok, "export-c") ||
      al_equal(tok, "trait") ||
      al_equal(tok, "impl")) {
      return xal_iface_hdr_loop(
        s,
        e,
        n,
        depth,
        bdepth,
        int64_t{2},
        true,
        xal_xif_push_tok(xal_xif_push_tok(acc, "("), tok)
      );
    } else if (al_equal(tok, "module")) {
      if (bdepth > int64_t{0}) {
        return std::make_tuple(nullptr, true);
      } else {
        return xal_iface_hdr_loop(
          s,
          e,
          n,
          depth,
          bdepth,
          int64_t{3},
          true,
          xal_xif_push_tok(xal_xif_push_tok(acc, "("), tok)
        );
      }
    } else if (al_equal(tok, "def") || al_equal(tok, "defun")) {
      return xal_iface_hdr_loop(
        s,
        e,
        n,
        depth,
        bdepth,
        int64_t{4},
        may_if,
        xal_xif_push_tok(xal_xif_push_tok(acc, "("), "def")
      );
    } else {
      return xal_iface_hdr_loop(s, e, n, depth, bdepth, int64_t{0}, may_if, acc);
    }
  } else if (mode == int64_t{2}) {
    return xal_iface_hdr_loop(
      s,
      e,
      n,
      depth,
      bdepth,
      int64_t{2},
      may_if,
      xal_xif_push_tok(acc, al_string_downcase(al_sub(s, i, e)))
    );
  } else if (mode == int64_t{3}) {
    return xal_iface_hdr_loop(
      s,
      e,
      n,
      depth,
      int64_t{1},
      int64_t{0},
      true,
      xal_xif_push_tok(acc, al_string_downcase(al_sub(s, i, e)))
    );
  } else if (mode == int64_t{4}) {
    return xal_iface_hdr_loop(
      s,
      e,
      n,
      depth,
      bdepth,
      int64_t{5},
      may_if,
      xal_xif_push_tok(acc, al_string_downcase(al_sub(s, i, e)))
    );
  } else if (mode == int64_t{5}) {
    const auto tok = al_string_downcase(al_sub(s, i, e));
    if (al_equal(tok, "nil")) {
      return xal_iface_hdr_loop(
        s,
        e,
        n,
        depth,
        bdepth,
        int64_t{7},
        may_if,
        xal_xif_push_tok(acc, "nil")
      );
    } else {
      return std::make_tuple(nullptr, true);
    }
  } else if (mode == int64_t{6}) {
    const auto ptok = al_string_downcase(al_sub(s, i, e));
    return xal_iface_hdr_loop(
      s,
      e,
      n,
      depth,
      bdepth,
      int64_t{6},
      al_or(may_if, [&]() -> AlVal { return ((c == int64_t{33}) || al_equal(ptok, "&rest")); }),
      xal_xif_push_tok(acc, ptok)
    );
  } else if (mode == int64_t{7}) {
    if ((al_fx_sub(e, i) == int64_t{2}) &&
      (c == int64_t{45}) &&
      (al_at(s, al_fx_add(i, int64_t{1})) == int64_t{62})) {
      return xal_iface_hdr_loop(
        s,
        e,
        n,
        depth,
        bdepth,
        int64_t{8},
        true,
        xal_xif_push_tok(acc, "->")
      );
    } else if ((c == int64_t{33}) && (al_fx_sub(e, i) >= int64_t{2})) {
      return xal_iface_hdr_loop(
        s,
        e,
        n,
        depth,
        bdepth,
        int64_t{0},
        true,
        xal_xif_push_tok(acc, al_cat("!cap:", al_string_downcase(al_sub(s, i, e))))
      );
    } else {
      return xal_iface_hdr_loop(s, e, n, depth, bdepth, int64_t{0}, may_if, acc);
    }
  } else if (mode == int64_t{8}) {
    return xal_iface_hdr_loop(
      s,
      e,
      n,
      depth,
      bdepth,
      int64_t{10},
      true,
      xal_xif_push_tok(acc, al_string_downcase(al_sub(s, i, e)))
    );
  } else if (mode == int64_t{9}) {
    return xal_iface_hdr_loop(
      s,
      e,
      n,
      depth,
      bdepth,
      int64_t{9},
      true,
      xal_xif_push_tok(acc, al_string_downcase(al_sub(s, i, e)))
    );
  } else if (mode == int64_t{10}) {
    if ((c == int64_t{33}) && (al_fx_sub(e, i) >= int64_t{2})) {
      return xal_iface_hdr_loop(
        s,
        e,
        n,
        depth,
        bdepth,
        int64_t{0},
        true,
        xal_xif_push_tok(acc, al_cat("!cap:", al_string_downcase(al_sub(s, i, e))))
      );
    } else {
      return xal_iface_hdr_loop(s, e, n, depth, bdepth, int64_t{0}, may_if, acc);
    }
  } else if (mode == int64_t{11}) {
    if ((c == int64_t{33}) && (al_fx_sub(e, i) >= int64_t{2})) {
      return xal_iface_hdr_loop(
        s,
        e,
        n,
        depth,
        bdepth,
        int64_t{13},
        true,
        xal_xif_push_tok(xal_xif_push_tok(acc, "(!cap"), al_string_downcase(al_sub(s, i, e)))
      );
    } else {
      return xal_iface_hdr_loop(s, e, n, depth, bdepth, int64_t{0}, may_if, acc);
    }
  } else if (mode == int64_t{12}) {
    return xal_iface_hdr_loop(
      s,
      e,
      n,
      depth,
      bdepth,
      int64_t{12},
      true,
      xal_xif_push_tok(acc, al_string_downcase(al_sub(s, i, e)))
    );
  } else if (mode == int64_t{13}) {
    return xal_iface_hdr_loop(
      s,
      e,
      n,
      depth,
      bdepth,
      int64_t{13},
      true,
      xal_xif_push_tok(acc, al_string_downcase(al_sub(s, i, e)))
    );
  } else {
    return xal_iface_hdr_loop(s, e, n, depth, bdepth, int64_t{0}, may_if, acc);
  }
}

/// Single-pass conservative scanner hashing only XIF-relevant forms (struct/defstruct/data/type/module/export/import + def/defun headers & caps),
/// skipping function bodies and comments while failing closed to full-h16 on defmacro, |...|, escapes, control bytes, or unusual syntax.
/// A bare `&rest` parameter marker counts as interface, even with no typed parameter and no return type: the
/// marker is what tells a dependent unit to pack its call sites, so a unit that gains or loses one must
/// produce a different header key instead of being written off as interface-free.
/// Modes: 0=skip body, 1=form head at bdepth+1, 2=record full decl form, 3=module name, 4=def header start, 5=def params start,
/// 6=def params body, 7=after def params (expect -> or !cap or skip), 8=return-type start, 9=return-type list body,
/// 10=after return-type (expect !cap or skip), 11=tentative cap list start, 12=generic def header body, 13=cap list body.
[[nodiscard]] std::tuple<AlVal, AlVal> xal_iface_hdr_loop(auto s, auto i, auto n, auto depth, auto bdepth, auto mode, auto may_if, auto acc) {
  if (i >= n) {
    if ((depth == int64_t{0}) && (bdepth == int64_t{0})) {
      return std::make_tuple(al_if(al_truthy(may_if), [&]() { return xal_hash16(al_bytes_concat(al_reverse(acc))); }, [&]() { return ""; }), may_if);
    } else {
      return std::make_tuple(nullptr, true);
    }
  } else {
    const auto c = al_at(s, i);
    if ((c == int64_t{32}) || (c == int64_t{10}) || (c == int64_t{9}) || (c == int64_t{13})) {
      return xal_iface_hdr_loop(
        s,
        al_bytes_skip_ws(s, al_fx_add(i, int64_t{1})),
        n,
        depth,
        bdepth,
        mode,
        may_if,
        acc
      );
    } else if (c < int64_t{32}) {
      return std::make_tuple(nullptr, true);
    } else if (c == int64_t{59}) {
      const auto nl = al_bytes_find_byte(s, al_fx_add(i, int64_t{1}), int64_t{10});
      return xal_iface_hdr_loop(
        s,
        al_if((nl < int64_t{0}), [&]() { return n; }, [&]() { return al_fx_add(nl, int64_t{1}); }),
        n,
        depth,
        bdepth,
        mode,
        may_if,
        acc
      );
    } else if ((c == int64_t{124}) || (c == int64_t{92})) {
      return std::make_tuple(nullptr, true);
    } else if (c == int64_t{34}) {
      const auto ni = xal_mac_skip_str(s, al_fx_add(i, int64_t{1}), n);
      if (depth == bdepth) {
        return std::make_tuple(nullptr, true);
      } else if ((mode == int64_t{1}) ||
        (mode == int64_t{3}) ||
        (mode == int64_t{4}) ||
        (mode == int64_t{5}) ||
        (mode == int64_t{12}) ||
        (mode == int64_t{13})) {
        return std::make_tuple(nullptr, true);
      } else if ((mode == int64_t{2}) || (mode == int64_t{6}) || (mode == int64_t{9})) {
        return xal_iface_hdr_loop(
          s,
          ni,
          n,
          depth,
          bdepth,
          mode,
          may_if,
          xal_xif_push_tok(acc, al_sub(s, i, ni))
        );
      } else if (mode == int64_t{8}) {
        return xal_iface_hdr_loop(
          s,
          ni,
          n,
          depth,
          bdepth,
          int64_t{10},
          true,
          xal_xif_push_tok(acc, al_sub(s, i, ni))
        );
      } else {
        return xal_iface_hdr_loop(s, ni, n, depth, bdepth, int64_t{0}, may_if, acc);
      }
    } else if ((c == int64_t{39}) || (c == int64_t{96}) || (c == int64_t{44})) {
      if (depth == bdepth) {
        return std::make_tuple(nullptr, true);
      } else if ((mode == int64_t{1}) ||
        (mode == int64_t{3}) ||
        (mode == int64_t{4}) ||
        (mode == int64_t{5}) ||
        (mode == int64_t{8}) ||
        (mode == int64_t{12}) ||
        (mode == int64_t{13})) {
        return std::make_tuple(nullptr, true);
      } else if ((mode == int64_t{2}) || (mode == int64_t{6}) || (mode == int64_t{9})) {
        const auto ni = [&]() -> AlVal {
          if ((c == int64_t{44}) &&
            (al_fx_add(i, int64_t{1}) < n) &&
            (al_at(s, al_fx_add(i, int64_t{1})) == int64_t{64})) {
            return al_fx_add(i, int64_t{2});
          } else {
            return al_fx_add(i, int64_t{1});
          }
        }();
        return xal_iface_hdr_loop(
          s,
          ni,
          n,
          depth,
          bdepth,
          mode,
          may_if,
          xal_xif_push_tok(acc, al_sub(s, i, ni))
        );
      } else {
        return xal_iface_hdr_loop(
          s,
          al_fx_add(i, int64_t{1}),
          n,
          depth,
          bdepth,
          int64_t{0},
          may_if,
          acc
        );
      }
    } else if ((c == int64_t{35}) &&
      (al_fx_add(i, int64_t{1}) < n) &&
      (al_at(s, al_fx_add(i, int64_t{1})) == int64_t{40})) {
      if ((depth == bdepth) ||
        (mode == int64_t{1}) ||
        (mode == int64_t{2}) ||
        (mode == int64_t{3}) ||
        (mode == int64_t{4}) ||
        (mode == int64_t{5}) ||
        (mode == int64_t{6}) ||
        (mode == int64_t{8}) ||
        (mode == int64_t{9}) ||
        (mode == int64_t{12}) ||
        (mode == int64_t{13})) {
        return std::make_tuple(nullptr, true);
      } else {
        return xal_iface_hdr_loop(
          s,
          al_fx_add(i, int64_t{1}),
          n,
          depth,
          bdepth,
          int64_t{0},
          may_if,
          acc
        );
      }
    } else if (c == int64_t{40}) {
      return xal_iface_hdr_open(
        al_narrow<std::string>(s),
        al_narrow<int64_t>(i),
        al_narrow<int64_t>(n),
        al_narrow<int64_t>(depth),
        al_narrow<int64_t>(bdepth),
        al_narrow<int64_t>(mode),
        al_truthy(may_if),
        al_narrow<std::vector<std::string>>(acc)
      );
    } else if (c == int64_t{41}) {
      return xal_iface_hdr_close(
        al_narrow<std::string>(s),
        al_narrow<int64_t>(i),
        al_narrow<int64_t>(n),
        al_narrow<int64_t>(depth),
        al_narrow<int64_t>(bdepth),
        al_narrow<int64_t>(mode),
        al_truthy(may_if),
        al_narrow<std::vector<std::string>>(acc)
      );
    } else {
      return xal_iface_hdr_atom(
        al_narrow<std::string>(s),
        al_narrow<int64_t>(i),
        al_narrow<int64_t>(n),
        al_narrow<int64_t>(depth),
        al_narrow<int64_t>(bdepth),
        al_narrow<int64_t>(mode),
        al_truthy(may_if),
        al_narrow<std::vector<std::string>>(acc),
        c
      );
    }
  }
}

/// Compute a conservative XIF1 header cache key (falling back to full-h16 on defmacro/escapes) plus may-have-iface flag.
[[nodiscard]] std::tuple<AlVal, AlVal> xal_iface_header_key(auto src, auto full_h16) {
  if (al_is_null(src)) {
    return std::make_tuple(full_h16, true);
  } else {
    const auto n = al_len(src);
    const auto [hdr_h16, may_if] = xal_iface_hdr_loop(
      src,
      xal_skip_shebang(src, n),
      n,
      int64_t{0},
      int64_t{0},
      int64_t{0},
      nullptr,
      nullptr
    );
    if (!al_truthy(may_if)) {
      return std::make_tuple("", nullptr);
    } else if (al_is_null(hdr_h16)) {
      return std::make_tuple(full_h16, true);
    } else {
      return std::make_tuple(hdr_h16, true);
    }
  }
}

/// Probe HMAC-authenticated .xif interface files (using header-key to skip body-only edits and keeping hit bytes) and enqueue 'iface' jobs for misses.
// effects: (!fs-ro !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xal_xif_collect_loop_with(auto orig_paths, auto paths, auto hashes, auto sizes, auto idx, auto comp_key, auto cache_dir, auto compiler_bin, auto secret, auto src_map, auto jobs_rev, auto out_rev) {
  if (al_is_null(paths)) {
    return std::make_tuple(al_reverse(jobs_rev), al_reverse(out_rev));
  } else {
    const auto p = al_head(paths);
    const auto h16 = al_head(hashes);
    const auto cached_src = al_if(al_truthy(src_map), [&]() { return al_get(src_map, idx); }, [&]() { return nullptr; });
    const auto src = al_or(cached_src, [&]() -> AlVal { return xal_read_matching_source(p, h16); });
    const auto [xif_key, may_if] = xal_iface_header_key(src, h16);
    if ((!al_is_null(src)) && (!al_truthy(may_if))) {
      return xal_xif_collect_loop_with(
        al_tail(orig_paths),
        al_tail(paths),
        al_tail(hashes),
        al_tail(sizes),
        al_fx_add(idx, int64_t{1}),
        comp_key,
        cache_dir,
        compiler_bin,
        secret,
        src_map,
        jobs_rev,
        al_cons(nullptr, out_rev)
      );
    } else {
      const auto xp = xal_xif_path(
        al_narrow<std::string>(cache_dir),
        al_narrow<std::string>(comp_key),
        xif_key
      );
      const auto txt = xal_read_authentic(secret, xp);
      if (al_truthy(txt)) {
        return xal_xif_collect_loop_with(
          al_tail(orig_paths),
          al_tail(paths),
          al_tail(hashes),
          al_tail(sizes),
          al_fx_add(idx, int64_t{1}),
          comp_key,
          cache_dir,
          compiler_bin,
          secret,
          src_map,
          jobs_rev,
          al_cons(al_cons(al_sym("hit"), txt), out_rev)
        );
      } else {
        const auto job = std::vector<AlVal>{
          al_sym("iface"),
          compiler_bin,
          p,
          nullptr,
          std::vector<AlVal>{cache_dir, idx, h16, al_head(orig_paths)},
          xp,
          al_head(sizes),
          secret,
        };
        return xal_xif_collect_loop_with(
          al_tail(orig_paths),
          al_tail(paths),
          al_tail(hashes),
          al_tail(sizes),
          al_fx_add(idx, int64_t{1}),
          comp_key,
          cache_dir,
          compiler_bin,
          secret,
          src_map,
          al_cons(job, jobs_rev),
          al_cons(al_cons(al_sym("miss"), xp), out_rev)
        );
      }
    }
  }
}

/// Authenticate and parse every unit's .xif interface file (reusing already-authenticated hit bytes) into an index->interface map.
// effects: (!fs-ro !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xal_xif_load_all(auto xps, auto secret, auto idx, auto acc) {
  if (al_is_null(xps)) {
    return std::make_tuple(acc, nullptr);
  } else {
    const auto xp = al_head(xps);
    if (al_is_null(xp)) {
      return xal_xif_load_all(
        al_tail(xps),
        secret,
        al_fx_add(idx, int64_t{1}),
        al_put(acc, idx, std::vector<AlVal>{nullptr, nullptr, nullptr})
      );
    } else if (al_is_pair(xp) && al_eq(al_head(xp), al_sym("hit"))) {
      const auto [rec, perr] = xal_xif_parse(al_tail(xp));
      if (al_truthy(perr)) {
        return std::make_tuple(nullptr, al_cat(perr, ": cached interface"));
      } else {
        return xal_xif_load_all(
          al_tail(xps),
          secret,
          al_fx_add(idx, int64_t{1}),
          al_put(acc, idx, rec)
        );
      }
    } else {
      const auto path = al_if(al_is_pair(xp), [&]() { return al_tail(xp); }, [&]() { return xp; });
      const auto txt = xal_read_authentic(secret, path);
      if (al_is_null(txt)) {
        return std::make_tuple(nullptr, al_cat("Cannot read module interface: ", path));
      } else {
        const auto [rec, perr] = xal_xif_parse(txt);
        if (al_truthy(perr)) {
          return std::make_tuple(nullptr, al_cat(perr, ": ", path));
        } else {
          return xal_xif_load_all(
            al_tail(xps),
            secret,
            al_fx_add(idx, int64_t{1}),
            al_put(acc, idx, rec)
          );
        }
      }
    }
  }
}

/// Test whether `s` occurs in a list of strings (used to skip a generic struct/data's own type parameters).
[[nodiscard]] bool xal_xif_str_in_list(std::string s, auto xs) {
  if (!al_is_pair(xs)) {
    return false;
  } else if (al_is_str(al_head(xs)) && al_equal(s, al_head(xs))) {
    return true;
  } else {
    return xal_xif_str_in_list(s, al_tail(xs));
  }
}

/// Test whether trigger owner list `idxs` includes any sibling unit index other than `self`.
[[nodiscard]] bool xal_xif_has_sib_idx(XalIntlist idxs, int64_t self) {
  if (al_is_null(idxs)) {
    return false;
  } else if (!(al_head(idxs) == self)) {
    return true;
  } else {
    return xal_xif_has_sib_idx(al_tail(idxs), self);
  }
}

/// Test whether any non-type-parameter symbol in `syms` triggers a sibling unit's metas in `tmap`.
[[nodiscard]] bool xal_xif_syms_hit_sib(XalStrlist syms, auto tparams, int64_t self, std::unordered_map<std::string, XalIntlist> tmap) {
  if (al_is_null(syms)) {
    return false;
  } else {
    const auto tok = al_head(syms);
    if ((!(xal_xif_str_in_list(tok, tparams))) &&
      xal_xif_has_sib_idx(xal_xif_trig_idxs(tok, tmap), self)) {
      return true;
    } else {
      return xal_xif_syms_hit_sib(al_tail(syms), tparams, self, tmap);
    }
  }
}

/// Find the byte index of the last `/` in `s` (or -1 when absent) to derive generated constructor names.
[[nodiscard]] int64_t xal_xif_last_slash(std::string s, int64_t i, int64_t n, int64_t last) {
  if (i >= n) {
    return last;
  } else {
    return xal_xif_last_slash(
      s,
      al_fx_add(i, int64_t{1}),
      n,
      ((al_at(s, i) == int64_t{47}) ? i : last)
    );
  }
}

/// Derive the generated constructor name (`make-<s>` or `<mod>/make-<s>`) for struct name `nstr`.
[[nodiscard]] std::string xal_xif_struct_ctor_name(std::string nstr) {
  const auto sl = xal_xif_last_slash(nstr, int64_t{0}, al_len(nstr), int64_t{-1});
  if (sl < int64_t{0}) {
    return al_cat("make-", nstr);
  } else {
    return al_cat(al_sub(nstr, int64_t{0}, al_fx_add(sl, int64_t{1})), "make-", al_sub(nstr, al_fx_add(sl, int64_t{1}), al_len(nstr)));
  }
}

/// Find the 2-arity constructor stub text for `ctor` in a unit's parsed XIF1 `S` records, or nil.
[[nodiscard]] AlVal xal_xif_find_ctor2_stub(XalVeclist sigs, std::string ctor) {
  if (al_is_null(sigs)) {
    return nullptr;
  } else {
    const auto sg = al_head(sigs);
    if (al_equal(al_at_c<0>(sg), ctor) && (al_at_c<1>(sg) == int64_t{2})) {
      return al_at_c<2>(sg);
    } else {
      return xal_xif_find_ctor2_stub(al_tail(sigs), ctor);
    }
  }
}

/// Detect a 1-field struct `(struct S (x T))` that phase 1 misparsed as 2 untyped fields because `T` is a sibling type:
/// its generated 2-arg constructor stub `(def make-s (x t) ...)` carries the candidate type name `t` as its 2nd param.
[[nodiscard]] bool xal_xif_one_field_hit_sib(std::string nstr, XalVeclist sigs, auto tparams, int64_t self, std::unordered_map<std::string, XalIntlist> tmap) {
  const auto stub = xal_xif_find_ctor2_stub(sigs, xal_xif_struct_ctor_name(nstr));
  if (al_is_null(stub)) {
    return false;
  } else {
    const auto r = al_try_parse_lisp(stub);
    if (!(al_eq(al_at_c<0>(r), al_sym("ok")))) {
      return false;
    } else {
      const auto fs = al_at_c<1>(r);
      const auto f = al_if(al_is_pair(fs), [&]() { return al_head(fs); }, [&]() { return nullptr; });
      const auto ps = al_if((al_is_pair(f) && al_is_pair(al_tail(f)) && al_is_pair(al_tail(al_tail(f)))), [&]() { return al_nth(int64_t{2}, f); }, [&]() { return nullptr; });
      const auto p2 = al_if((al_is_pair(ps) && al_is_pair(al_tail(ps))), [&]() { return al_head(al_tail(ps)); }, [&]() { return nullptr; });
      if (al_is_sym(p2) && (!al_is_null(p2))) {
        const auto tok = al_string_downcase(al_str(p2));
        return ((!(xal_xif_str_in_list(tok, tparams))) &&
          xal_xif_has_sib_idx(xal_xif_trig_idxs(tok, tmap), self));
      } else {
        return false;
      }
    }
  }
}

/// Test whether one `__xa_struct_meta` or `__xa_data_meta` string references any sibling meta trigger in `tmap`.
[[nodiscard]] bool xal_xif_sd_meta_needs_p(std::string m, XalVeclist sigs, int64_t self, std::unordered_map<std::string, XalIntlist> tmap) {
  if (al_string_eq_at(m, int64_t{0}, "(__xa_struct_meta")) {
    const auto r = al_try_parse_lisp(m);
    if (!(al_eq(al_at_c<0>(r), al_sym("ok")))) {
      return true;
    } else {
      const auto fs = al_at_c<1>(r);
      const auto f = al_if(al_is_pair(fs), [&]() { return al_head(fs); }, [&]() { return nullptr; });
      const auto nstr = al_if((al_is_pair(f) && al_is_pair(al_tail(f)) && al_is_str(al_nth(int64_t{1}, f))), [&]() { return al_nth(int64_t{1}, f); }, [&]() { return ""; });
      const auto nf = al_if((al_is_pair(f) && al_is_pair(al_tail(al_tail(f))) && al_is_int(al_nth(int64_t{2}, f))), [&]() { return al_nth(int64_t{2}, f); }, [&]() { return int64_t{0}; });
      const auto ftypes = al_if((al_is_pair(f) && al_is_pair(al_tail(al_tail(al_tail(f))))), [&]() { return al_nth(int64_t{3}, f); }, [&]() { return nullptr; });
      const auto rawftypes = al_if((al_is_pair(f) && al_is_pair(al_tail(al_tail(al_tail(al_tail(al_tail(f))))))), [&]() { return al_nth(int64_t{5}, f); }, [&]() { return nullptr; });
      const auto tparams = al_if((al_is_pair(f) && al_is_pair(al_tail(al_tail(al_tail(al_tail(al_tail(al_tail(f)))))))), [&]() { return al_nth(int64_t{6}, f); }, [&]() { return nullptr; });
      if (xal_xif_syms_hit_sib(
        xal_xif_syms_loop(al_list(rawftypes), nullptr),
        tparams,
        self,
        tmap
      )) {
        return true;
      } else {
        return ((nf == int64_t{2}) &&
          al_equal(ftypes, sexp(int64_t{0}, int64_t{0})) &&
          al_equal(rawftypes, sexp(int64_t{0}, int64_t{0})) &&
          xal_xif_one_field_hit_sib(nstr, sigs, tparams, self, tmap));
      }
    }
  } else if (al_string_eq_at(m, int64_t{0}, "(__xa_data_meta")) {
    const auto r = al_try_parse_lisp(m);
    if (!(al_eq(al_at_c<0>(r), al_sym("ok")))) {
      return true;
    } else {
      const auto fs = al_at_c<1>(r);
      const auto f = al_if(al_is_pair(fs), [&]() { return al_head(fs); }, [&]() { return nullptr; });
      const auto tparams = al_if((al_is_pair(f) && al_is_pair(al_tail(al_tail(al_tail(al_tail(al_tail(f))))))), [&]() { return al_nth(int64_t{5}, f); }, [&]() { return nullptr; });
      const auto rawvars = al_if((al_is_pair(f) && al_is_pair(al_tail(al_tail(al_tail(al_tail(al_tail(al_tail(f)))))))), [&]() { return al_nth(int64_t{6}, f); }, [&]() { return nullptr; });
      return xal_xif_syms_hit_sib(xal_xif_syms_loop(al_list(rawvars), nullptr), tparams, self, tmap);
    }
  } else {
    return false;
  }
}

/// Scan a unit's phase-1 metas to decide whether any own struct/data meta depends on a sibling meta trigger.
[[nodiscard]] bool xal_xif_sd_needs_refine_loop(XalStrlist metas, XalVeclist sigs, int64_t self, std::unordered_map<std::string, XalIntlist> tmap) {
  if (al_is_null(metas)) {
    return false;
  } else if (xal_xif_sd_meta_needs_p(al_head(metas), sigs, self, tmap)) {
    return true;
  } else {
    return xal_xif_sd_needs_refine_loop(al_tail(metas), sigs, self, tmap);
  }
}

/// Gate interface phase 2: true only when unit `self` defines a struct/data whose field types mention a sibling trigger.
[[nodiscard]] bool xal_xif_sd_needs_refine_p(int64_t self, std::vector<AlVal> rec, std::vector<AlVal> ictx) {
  return xal_xif_sd_needs_refine_loop(al_at_c<1>(rec), al_at_c<2>(rec), self, al_at_c<1>(ictx));
}

/// Polynomial ADT name hash mod 100000 seeded with 7, mirroring the compiler's xa-data-str-hash over the name bytes.
[[nodiscard]] int64_t xal_dbase_hash(std::string s, int64_t i, int64_t n, int64_t acc) {
  if (i >= n) {
    return acc;
  } else {
    return xal_dbase_hash(
      s,
      al_fx_add(i, int64_t{1}),
      n,
      al_mod(al_fx_add(al_fx_mul(acc, int64_t{31}), al_at(s, i)), int64_t{100000})
    );
  }
}

/// First free 64-tag slot base at or after hash slot `h` (wrapping), mirroring xa-data-alloc-base-loop; -1 if exhausted.
[[nodiscard]] int64_t xal_dbase_alloc(int64_t h, int64_t cnt, XalIdxset taken) {
  if (cnt >= int64_t{100000}) {
    return int64_t{-1};
  } else {
    const auto base = al_fx_add(int64_t{1000}, al_fx_mul(h, int64_t{64}));
    if (al_has(taken, base)) {
      return xal_dbase_alloc(
        al_mod(al_fx_add(h, int64_t{1}), int64_t{100000}),
        al_fx_add(cnt, int64_t{1}),
        taken
      );
    } else {
      return base;
    }
  }
}

/// (name . base) of an XIF1 `__xa_data_meta` or private `__xa_data_base` metadata text, or nil for any other meta.
[[nodiscard]] AlVal xal_dbase_meta_nb(std::string m) {
  if (!(al_string_eq_at(m, int64_t{0}, "(__xa_data_meta") ||
    al_string_eq_at(m, int64_t{0}, "(__xa_data_base"))) {
    return nullptr;
  } else {
    const auto r = al_try_parse_lisp(m);
    if (!(al_eq(al_at_c<0>(r), al_sym("ok")))) {
      return nullptr;
    } else {
      const auto fs = al_at_c<1>(r);
      const auto f = al_if(al_is_pair(fs), [&]() { return al_head(fs); }, [&]() { return nullptr; });
      if (al_is_pair(f) &&
        al_is_pair(al_tail(f)) &&
        al_is_pair(al_tail(al_tail(f))) &&
        al_is_str(al_nth(int64_t{1}, f)) &&
        al_is_int(al_nth(int64_t{2}, f))) {
        return al_cons(al_nth(int64_t{1}, f), al_nth(int64_t{2}, f));
      } else {
        return nullptr;
      }
    }
  }
}

/// Allocate one unit's data metas (declaration order) against the bases already taken; returns
/// (vec taken pin-items-rev mismatch) where mismatch is true when any allocated base differs from the interface's.
[[nodiscard]] std::vector<AlVal> xal_dbase_unit(XalStrlist metas, XalIdxset taken, XalStrlist items, bool mismatch) {
  if (al_is_null(metas)) {
    return std::vector<AlVal>{taken, items, mismatch};
  } else {
    const auto nb = xal_dbase_meta_nb(al_head(metas));
    if (al_is_null(nb)) {
      return xal_dbase_unit(al_tail(metas), taken, items, mismatch);
    } else {
      const auto nm = al_string_downcase(al_head(nb));
      const auto cb = xal_dbase_alloc(
        xal_dbase_hash(nm, int64_t{0}, al_len(nm), int64_t{7}),
        int64_t{0},
        taken
      );
      return xal_dbase_unit(
        al_tail(metas),
        al_put(taken, cb, true),
        al_cons(al_cat("(xif-meta (__xa_data_base ", al_format_sexp(nm), " ", al_str(cb), "))"), items),
        (mismatch || (!(al_equal(cb, al_tail(nb)))))
      );
    }
  }
}

/// Replay the whole-program tag-base allocation over units 0..n-1 in manifest order; a unit whose isolated interface
/// bases differ gets pins for ALL its data types.
[[nodiscard]] XalIdxstrmap xal_dbase_pins_loop(int64_t i, int64_t n, XalIdxvecmap imap, XalIdxset taken, XalIdxstrmap pins) {
  if (i >= n) {
    return pins;
  } else {
    const auto rec = al_get(imap, i);
    const auto r = xal_dbase_unit(
      al_if(al_is_null(rec), [&]() { return nullptr; }, [&]() { return al_at_c<1>(rec); }),
      taken,
      nullptr,
      false
    );
    return xal_dbase_pins_loop(
      al_fx_add(i, int64_t{1}),
      n,
      imap,
      al_at_c<0>(r),
      al_if(al_truthy(al_at_c<2>(r)), [&]() { return al_put(pins, i, al_string_join(al_reverse(al_at_c<1>(r)), " ")); }, [&]() { return pins; })
    );
  }
}

/// Unit index -> space-joined `(xif-meta (__xa_data_base ...))` pin items for every unit whose phase-1 interface bases
/// are not the whole-program ones (empty map in the common no-collision case).
[[nodiscard]] XalIdxstrmap xal_dbase_pins(XalIdxvecmap imap, int64_t n) {
  return xal_dbase_pins_loop(int64_t{0}, n, imap, AlMap{}, AlMap{});
}

/// Splice pin items into a "(item ...)\n" interface item list (creating the list when it is empty).
[[nodiscard]] std::string xal_xif_items_with_pins(std::string txt, std::string pin) {
  if (al_len(pin) == int64_t{0}) {
    return txt;
  } else if (al_len(txt) == int64_t{0}) {
    return al_cat("(", pin, ")\n");
  } else {
    return al_cat(al_sub(txt, int64_t{0}, al_fx_sub(al_len(txt), int64_t{2})), " ", pin, ")\n");
  }
}

/// Interface context extended with the unit index -> pin items map (slot 5) for object compiles.
[[nodiscard]] std::vector<AlVal> xal_xif_with_pins(std::vector<AlVal> ictx, XalIdxstrmap pins) {
  return std::vector<AlVal>{
    al_at_c<0>(ictx),
    al_at_c<1>(ictx),
    al_at_c<2>(ictx),
    al_at_c<3>(ictx),
    al_at_c<4>(ictx),
    pins,
    al_vec_get_or(ictx, int64_t{6}, nullptr),
  };
}

/// Pin items of unit `idx` from an interface context ("" when the context carries none).
[[nodiscard]] std::string xal_xif_pin_for(std::vector<AlVal> ictx, int64_t idx) {
  const auto pm = al_vec_get_or(ictx, int64_t{5}, nullptr);
  if (al_is_null(pm)) {
    return "";
  } else {
    return al_narrow<std::string>(al_map_get_or(pm, idx, ""));
  }
}

/// Plan one interface re-derivation round. Mode 'pin re-derives every pinned unit from its pins alone (its isolated
/// phase-1 interface with whole-program ADT tag bases, never sibling metas); mode 'rest re-derives every unit whose
/// struct/data metas reference a sibling trigger or that imports sibling modules and publishes an interface, skipping
/// units whose effective item string is unchanged from `prev-items`. Returns (values jobs plan next-prev-items).
// effects: (!fs-ro !try)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xal_xif_refine_plan(auto idx, auto mode, auto pins, auto imap, auto ictx, auto sums, auto orig_paths, auto paths, auto hashes, auto sizes, auto comp_key, auto cache_dir, auto compiler_bin, auto secret, auto src_map, auto prev_items, auto jobs, auto plan) {
  if (al_is_null(paths)) {
    return std::make_tuple(al_reverse(jobs), al_reverse(plan), prev_items);
  } else {
    const auto rec = al_get(imap, idx);
    const auto sum = al_head(sums);
    const auto pin = al_map_get_or(pins, idx, "");
    const auto has_iface = al_and(
      rec,
      [&]() -> AlVal {
        return ((!al_is_null(al_at_c<1>(rec))) || (!al_is_null(al_at_c<2>(rec))));
      }
    );
    const auto needs_sib = al_and(
      (!(al_eq(mode, al_sym("pin")))),
      [&]() -> AlVal {
        return al_and(
          rec,
          [&]() -> AlVal {
            return al_or(
              xal_xif_sd_needs_refine_p(
                al_narrow<int64_t>(idx),
                rec,
                al_narrow<std::vector<AlVal>>(ictx)
              ),
              [&]() -> AlVal {
                return al_or(
                  xal_t21a_needs_refine_p(idx, rec, ictx),
                  [&]() -> AlVal {
                    return al_or(
                      al_and(has_iface, [&]() -> AlVal { return (al_len(al_at_c<6>(sum)) > int64_t{0}); }),
                      [&]() -> AlVal {
                        return xal_xif_tgen_retry_p(al_at_c<1>(rec));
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
    const auto sib = [&]() -> AlVal {
      if (al_truthy(needs_sib)) {
        return xal_xif_meta_text_refine(
          al_narrow<int64_t>(idx),
          al_at_c<5>(sum),
          al_at_c<10>(sum),
          al_at_c<6>(sum),
          al_narrow<std::vector<AlVal>>(ictx)
        );
      } else {
        return "";
      }
    }();
    const auto items = [&]() -> AlVal {
      if (al_eq(mode, al_sym("pin"))) {
        return xal_xif_items_with_pins("", pin);
      } else if (al_len(sib) == int64_t{0}) {
        return "";
      } else {
        return xal_xif_items_with_pins(sib, pin);
      }
    }();
    const auto unchanged = ((!(al_eq(mode, al_sym("pin")))) &&
      (al_len(items) > int64_t{0}) &&
      al_equal(al_map_get_or(prev_items, idx, ""), items));
    if ((al_len(items) == int64_t{0}) || al_truthy(unchanged)) {
      return xal_xif_refine_plan(
        al_fx_add(idx, int64_t{1}),
        mode,
        pins,
        imap,
        ictx,
        al_tail(sums),
        al_tail(orig_paths),
        al_tail(paths),
        al_tail(hashes),
        al_tail(sizes),
        comp_key,
        cache_dir,
        compiler_bin,
        secret,
        src_map,
        prev_items,
        jobs,
        plan
      );
    } else {
      const auto p = al_head(paths);
      const auto h16 = al_head(hashes);
      const auto cached_src = al_if(al_truthy(src_map), [&]() { return al_get(src_map, idx); }, [&]() { return nullptr; });
      const auto src = al_or(cached_src, [&]() -> AlVal { return xal_read_matching_source(p, h16); });
      const auto nprev = al_if(al_eq(mode, al_sym("pin")), [&]() { return prev_items; }, [&]() { return al_put(prev_items, idx, items); });
      const auto [hkey, _may] = xal_iface_header_key(src, h16);
      const auto xp = xal_xif_path(
        al_narrow<std::string>(cache_dir),
        al_narrow<std::string>(comp_key),
        xal_hash16_multi(al_list("xifr3", hkey, items))
      );
      const auto txt = xal_read_authentic(secret, xp);
      if (al_truthy(txt)) {
        return xal_xif_refine_plan(
          al_fx_add(idx, int64_t{1}),
          mode,
          pins,
          imap,
          ictx,
          al_tail(sums),
          al_tail(orig_paths),
          al_tail(paths),
          al_tail(hashes),
          al_tail(sizes),
          comp_key,
          cache_dir,
          compiler_bin,
          secret,
          src_map,
          nprev,
          jobs,
          al_cons(al_cons(idx, al_cons(al_sym("hit"), txt)), plan)
        );
      } else {
        return xal_xif_refine_plan(
          al_fx_add(idx, int64_t{1}),
          mode,
          pins,
          imap,
          ictx,
          al_tail(sums),
          al_tail(orig_paths),
          al_tail(paths),
          al_tail(hashes),
          al_tail(sizes),
          comp_key,
          cache_dir,
          compiler_bin,
          secret,
          src_map,
          nprev,
          al_cons(std::vector<AlVal>{
            al_sym("iface"),
            compiler_bin,
            p,
            items,
            std::vector<AlVal>{cache_dir, idx, h16, al_head(orig_paths)},
            xp,
            al_head(sizes),
            secret,
          }, jobs),
          al_cons(al_cons(idx, al_cons(al_sym("miss"), xp)), plan)
        );
      }
    }
  }
}

/// Whether a unit's interface carries the Wave-T14 `(__xa_tgen_retry)` marker: its templates could not expand without
/// sibling metas, so its interface is re-derived with them like any other sibling-dependent unit.
[[nodiscard]] bool xal_xif_tgen_retry_p(XalStrlist metas) {
  if (al_is_null(metas)) {
    return false;
  } else if (al_string_eq_at(al_head(metas), int64_t{0}, "(__xa_tgen_retry")) {
    return true;
  } else {
    return xal_xif_tgen_retry_p(al_tail(metas));
  }
}

/// Parse every planned refined interface (authenticating misses just written) into the index->interface map,
/// tracking whether any unit's parsed interface changed.
// effects: (!fs-ro !try)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xal_xif_refine_load(auto plan, auto imap, auto secret, auto changed) {
  if (al_is_null(plan)) {
    return std::make_tuple(imap, nullptr, changed);
  } else {
    const auto idx = al_head(al_head(plan));
    const auto ent = al_tail(al_head(plan));
    const auto txt = al_if(al_eq(al_head(ent), al_sym("hit")), [&]() { return al_tail(ent); }, [&]() { return xal_read_authentic(secret, al_tail(ent)); });
    if (al_is_null(txt)) {
      return std::make_tuple(nullptr, al_cat("Cannot read refined module interface: ", al_tail(ent)), nullptr);
    } else {
      const auto [rec, perr] = xal_xif_parse(txt);
      if (al_truthy(perr)) {
        return std::make_tuple(nullptr, al_cat(perr, ": refined interface"), nullptr);
      } else {
        const auto old = al_get(imap, idx);
        return xal_xif_refine_load(
          al_tail(plan),
          al_put(imap, idx, rec),
          secret,
          al_or(changed, [&]() -> AlVal { return (!(al_equal(old, rec))); })
        );
      }
    }
  }
}

/// Run one planned interface re-derivation round (`mode` 'pin or 'rest) and load its interfaces into `imap`.
// effects: (!io !fs !exec !actors !try)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xal_xif_refine_round(auto mode, auto pins, auto imap, auto ictx, auto sums, auto orig_paths, auto paths, auto hashes, auto sizes, auto comp_key, auto cache_dir, auto compiler_bin, auto secret, auto src_map, auto prev_items, auto nw) {
  const auto [jobs, plan, nprev] = xal_xif_refine_plan(
    int64_t{0},
    mode,
    pins,
    imap,
    ictx,
    sums,
    orig_paths,
    paths,
    hashes,
    sizes,
    comp_key,
    cache_dir,
    compiler_bin,
    secret,
    src_map,
    prev_items,
    nullptr,
    nullptr
  );
  if (al_is_null(plan)) {
    return std::make_tuple(imap, nullptr, nullptr, nprev);
  } else {
    const auto jerr = xal_run_compile_jobs(jobs, nw);
    if (al_truthy(jerr)) {
      return std::make_tuple(nullptr, jerr, nullptr, nprev);
    } else {
      const auto [imap2, lerr, changed] = xal_xif_refine_load(plan, imap, secret, nullptr);
      return std::make_tuple(imap2, lerr, changed, nprev);
    }
  }
}

/// Fixed-point sibling-interface refinement loop converging multi-hop cross-unit imports and alias chains; fails closed if max-rounds is reached while still changing.
// effects: (!io !fs !exec !actors !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xal_xif_refine_fp(auto round, auto max_rounds, auto pins, auto imap, auto ictx, auto sums, auto orig_paths, auto paths, auto hashes, auto sizes, auto comp_key, auto cache_dir, auto compiler_bin, auto secret, auto src_map, auto prev_items, auto nw) {
  if (round >= max_rounds) {
    return std::make_tuple(nullptr, al_cat("Link error: XIF1 interface refinement did not converge within ", al_str(max_rounds), " rounds"));
  } else {
    const auto [imap1, err, changed, nprev] = xal_xif_refine_round(
      al_sym("rest"),
      pins,
      imap,
      ictx,
      sums,
      orig_paths,
      paths,
      hashes,
      sizes,
      comp_key,
      cache_dir,
      compiler_bin,
      secret,
      src_map,
      prev_items,
      nw
    );
    if (al_truthy(err)) {
      return std::make_tuple(nullptr, err);
    } else if (!al_truthy(changed)) {
      return std::make_tuple(imap1, nullptr);
    } else {
      return xal_xif_refine_fp(
        al_fx_add(round, int64_t{1}),
        max_rounds,
        pins,
        imap1,
        xal_xif_context(imap1, xal_list_len(paths), AlMap{}),
        sums,
        orig_paths,
        paths,
        hashes,
        sizes,
        comp_key,
        cache_dir,
        compiler_bin,
        secret,
        src_map,
        nprev,
        nw
      );
    }
  }
}

/// Interface phase 2 (N-01/N-02): a unit's isolated interface parses its struct/data fields and sibling imports without
/// sibling `type` aliases, struct names, or module interfaces, while its compile sees them; re-derive such interfaces to
/// a fixed point with exactly the sibling metas the unit's compile receives so dependents get the same raw-f64/raw-i64
/// layout, single-field arity, and qualified imported types. When some unit's isolated ADT tag bases are not the
/// whole-program ones, a pins-only round first gives every unit its whole-program bases, so refinement never collides.
// effects: (!io !fs !exec !actors !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xal_xif_refine(auto imap, auto ictx, auto sums, auto orig_paths, auto paths, auto hashes, auto sizes, auto comp_key, auto cache_dir, auto compiler_bin, auto secret, auto src_map, auto nw) {
  const auto n = xal_list_len(paths);
  const auto max_rounds = al_if((n < int64_t{8}), [&]() { return int64_t{12}; }, [&]() { return al_fx_add(n, int64_t{4}); });
  const auto pins = xal_dbase_pins(al_narrow<XalIdxvecmap>(imap), n);
  if (al_len(pins) == int64_t{0}) {
    return xal_xif_refine_fp(
      int64_t{0},
      max_rounds,
      pins,
      imap,
      ictx,
      sums,
      orig_paths,
      paths,
      hashes,
      sizes,
      comp_key,
      cache_dir,
      compiler_bin,
      secret,
      src_map,
      AlMap{},
      nw
    );
  } else {
    const auto [imap1, perr, _ch, _np] = xal_xif_refine_round(
      al_sym("pin"),
      pins,
      imap,
      ictx,
      sums,
      orig_paths,
      paths,
      hashes,
      sizes,
      comp_key,
      cache_dir,
      compiler_bin,
      secret,
      src_map,
      AlMap{},
      nw
    );
    if (al_truthy(perr)) {
      return std::make_tuple(nullptr, perr);
    } else {
      return xal_xif_refine_fp(
        int64_t{0},
        max_rounds,
        pins,
        imap1,
        xal_xif_context(imap1, n, AlMap{}),
        sums,
        orig_paths,
        paths,
        hashes,
        sizes,
        comp_key,
        cache_dir,
        compiler_bin,
        secret,
        src_map,
        AlMap{},
        nw
      );
    }
  }
}

/// A struct/data type name may be defined by exactly one module: two modules
/// defining the same name with different layouts would silently share the type
/// tag and confuse every cross-module accessor. Modules that only USE a type
/// carry no meta for it, so they are unaffected.
/// Unescape the first double-quoted string literal in an XIF1 'M' metadata S-expression.
[[nodiscard]] AlVal xal_xif_meta_name_loop(std::string m, int64_t i, int64_t n, int64_t start, XalStrlist acc) {
  if (i >= n) {
    return nullptr;
  } else if (al_at(m, i) == int64_t{34}) {
    return al_bytes_concat(al_reverse(al_cons(al_sub(m, start, i), acc)));
  } else if (al_at(m, i) == int64_t{92}) {
    if (al_fx_add(i, int64_t{1}) >= n) {
      return nullptr;
    } else {
      const auto c = al_at(m, al_fx_add(i, int64_t{1}));
      const auto rep = [&]() -> AlVal {
        if (c == int64_t{110}) {
          return "\n";
        } else if (c == int64_t{116}) {
          return "\t";
        } else if (c == int64_t{114}) {
          return "\r";
        } else if (c == int64_t{34}) {
          return "\"";
        } else if (c == int64_t{92}) {
          return "\\";
        } else {
          return al_sub(m, al_fx_add(i, int64_t{1}), al_fx_add(i, int64_t{2}));
        }
      }();
      return xal_xif_meta_name_loop(
        m,
        al_fx_add(i, int64_t{2}),
        n,
        al_fx_add(i, int64_t{2}),
        al_cons(rep, al_cons(al_sub(m, start, i), acc))
      );
    }
  } else {
    return xal_xif_meta_name_loop(m, al_fx_add(i, int64_t{1}), n, start, acc);
  }
}

/// Extract the double-quoted struct/data type name from an XIF1 'M' metadata S-expression.
[[nodiscard]] AlVal xal_xif_meta_name(std::string m) {
  const auto q1 = al_string_find(m, "\"", int64_t{0});
  if (q1 >= int64_t{0}) {
    return xal_xif_meta_name_loop(
      m,
      al_fx_add(q1, int64_t{1}),
      al_len(m),
      al_fx_add(q1, int64_t{1}),
      nullptr
    );
  } else {
    return nullptr;
  }
}

/// Duplicate-detection kind and display name of one XIF1 'M' metadata record: a module, a struct/data/trait type
/// name, or a (trait, type) impl pair, which two units must never both provide.
[[nodiscard]] AlVal xal_xif_meta_dup_key(std::string m) {
  if (al_truthy(xal_t15_member_p(xal_t15_meta_head(m), al_list("__xa_impl_meta2", "__xa_xif_feat")))) {
    return nullptr;
  } else if (al_equal(xal_t15_meta_head(m), "__xa_newtype_meta")) {
    return xal_t21a_dup_key(m);
  } else if (al_truthy(xal_xu_head_p(xal_t15_meta_head(m)))) {
    return xal_xu_dup_key(m);
  } else {
    return xal_xif_meta_dup_key_1(m);
  }
}

/// Duplicate key of a Wave-T11 record (`xal-xif-meta-dup-key`; a meta2 impl is covered by the overlap pass).
[[nodiscard]] AlVal xal_xif_meta_dup_key_1(std::string m) {
  if (al_equal(xal_t15_meta_head(m), "__xa_impl_meta")) {
    const auto r = al_try_parse_lisp(m);
    if (!(al_eq(al_at_c<0>(r), al_sym("ok")))) {
      return nullptr;
    } else {
      const auto fs = al_at_c<1>(r);
      if (!al_is_pair(fs)) {
        return nullptr;
      } else {
        const auto f = al_head(fs);
        if (al_is_pair(f) &&
          (xal_list_len(f) >= int64_t{3}) &&
          al_is_str(al_nth(int64_t{1}, f)) &&
          al_is_str(al_nth(int64_t{2}, f))) {
          return al_cons("impl", al_cat(al_nth(int64_t{1}, f), " for ", al_nth(int64_t{2}, f)));
        } else {
          return nullptr;
        }
      }
    }
  } else {
    const auto nm = xal_xif_meta_name(m);
    if (al_is_null(nm)) {
      return nullptr;
    } else if (al_string_eq_at(m, int64_t{0}, "(__xa_tgen_meta") ||
      al_string_eq_at(m, int64_t{0}, "(__xa_tgen_none")) {
      return al_cons("tgen", nm);
    } else {
      return al_cons((al_string_eq_at(m, int64_t{0}, "(__xa_mod_meta") ? "mod" : "typ"), nm);
    }
  }
}

/// Message prefix naming what a cross-unit metadata collision duplicates.
[[nodiscard]] std::string xal_xif_dup_kind_msg(std::string kind) {
  if (al_equal(kind, "mod")) {
    return "Link error: duplicate module ";
  } else if (al_equal(kind, "impl")) {
    return "Link error: duplicate impl of trait ";
  } else if (al_equal(kind, "tgen")) {
    return "Link error: duplicate constrained generic template ";
  } else if (al_equal(kind, "pimpl")) {
    return "Link error: duplicate parameterized impl template transport of trait ";
  } else if (al_equal(kind, "tdef")) {
    return "Link error: duplicate default method template of trait ";
  } else {
    return "Link error: duplicate struct/data type ";
  }
}

/// Check one unit's module, struct/data/trait type, and impl metadata entries against previously seen owners to
/// reject cross-file module, type, or (trait, type) impl collisions.
[[nodiscard]] std::pair<AlVal, std::unordered_map<std::string, AlVal>> xal_xif_dup_metas(XalStrlist ms, int64_t idx, XalStrlist paths, std::unordered_map<std::string, AlVal> seen) {
  if (al_is_null(ms)) {
    return std::pair<AlVal, std::unordered_map<std::string, AlVal>>{nullptr, seen};
  } else {
    const auto m = al_head(ms);
    const auto kn = xal_xif_meta_dup_key(m);
    if (al_is_null(kn)) {
      return xal_xif_dup_metas(al_tail(ms), idx, paths, seen);
    } else {
      const auto r = xal_t21a_dup_step(m, kn, idx, paths, seen);
      if (al_truthy(al_head(r))) {
        return r;
      } else {
        return xal_xif_dup_metas(al_tail(ms), idx, paths, al_tail(r));
      }
    }
  }
}

/// `((method . trait) ...)` of every method the `__xa_trait_meta` records of one unit declare.
[[nodiscard]] std::vector<AlVal> xal_xif_trait_methods_of(XalStrlist ms, std::vector<AlVal> acc) {
  if (al_is_null(ms)) {
    return acc;
  } else {
    const auto m = al_head(ms);
    const auto h = xal_t15_meta_head(m);
    const auto r = al_if(al_truthy(xal_t15_member_p(h, al_list("__xa_trait_meta", "__xa_trait_meta2"))), [&]() { return al_try_parse_lisp(m); }, [&]() { return nullptr; });
    const auto f = al_if(((!al_is_null(r)) && al_eq(al_at_c<0>(r), al_sym("ok")) && al_is_pair(al_at_c<1>(r))), [&]() { return al_head(al_at_c<1>(r)); }, [&]() { return nullptr; });
    return xal_xif_trait_methods_of(
      al_tail(ms),
      [&]() -> AlVal {
        if (al_equal(h, "__xa_trait_meta2")) {
          return xal_t15_trait2_members(f, acc);
        } else if (al_is_pair(f) && (xal_list_len(f) == int64_t{5}) && al_is_str(al_nth(int64_t{1}, f))) {
          return xal_t15_assoc_names(al_nth(int64_t{4}, f), al_nth(int64_t{1}, f), acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Names of a unit's packed public top-level definitions (an XSG8 summary's u32-length-prefixed name and u32 arity
/// pairs), untyped functions included.
[[nodiscard]] XalStrlist xal_top_ord_names(std::string tbin, int64_t pos, int64_t n, XalStrlist acc) {
  if (pos >= n) {
    return acc;
  } else {
    const auto [nm, p1] = xal_read_str_at(tbin, pos);
    return xal_top_ord_names(tbin, al_fx_add(p1, int64_t{4}), n, al_cons(nm, acc));
  }
}

/// Records unit `idx` as an owner of every name in `names`.
[[nodiscard]] std::unordered_map<std::string, XalIntlist> xal_xif_add_owners(XalStrlist names, int64_t idx, std::unordered_map<std::string, XalIntlist> owners) {
  if (al_is_null(names)) {
    return owners;
  } else {
    return xal_xif_add_owners(
      al_tail(names),
      idx,
      al_put(owners, al_head(names), al_cons(idx, al_map_get_or(owners, al_head(names), nullptr)))
    );
  }
}

/// Names of the XIF1 `S` signatures of one unit: its typed functions and the generated struct / ADT helpers
/// (`make-foo`, `foo-p`, `foo-x`, `foo-with-x`, constructors and accessors).
[[nodiscard]] XalStrlist xal_xif_sig_names(XalVeclist sigs, XalStrlist acc) {
  if (al_is_null(sigs)) {
    return acc;
  } else {
    return xal_xif_sig_names(al_tail(sigs), al_cons(al_at_c<0>(al_head(sigs)), acc));
  }
}

/// Owner map of every name some unit defines for its siblings: XIF1 `S` signatures and, from the XSG8 summaries,
/// every public top-level definition.
[[nodiscard]] AlVal xal_xif_owner_map(int64_t i, int64_t n, XalIdxvecmap imap, XalVeclist sums, std::unordered_map<std::string, XalIntlist> owners) {
  if (i >= n) {
    return owners;
  } else {
    const auto o1 = xal_xif_add_owners(xal_xif_sig_names(al_at_c<2>(al_get(imap, i)), nullptr), i, owners);
    const auto tbin = al_if(al_is_pair(sums), [&]() { return al_at_c<4>(al_head(sums)); }, [&]() { return ""; });
    const auto o2 = al_if((al_len(tbin) == int64_t{0}), [&]() { return o1; }, [&]() { return xal_xif_add_owners(xal_top_ord_names(tbin, int64_t{0}, al_len(tbin), nullptr), i, o1); });
    return xal_xif_owner_map(
      al_fx_add(i, int64_t{1}),
      n,
      imap,
      al_if(al_is_pair(sums), [&]() { return al_tail(sums); }, [&]() { return nullptr; }),
      o2
    );
  }
}

/// First owner of `nm` other than unit `self`, or -1.
[[nodiscard]] int64_t xal_xif_other_owner(XalIntlist ixs, int64_t self) {
  if (al_is_null(ixs)) {
    return int64_t{-1};
  } else if (!(al_head(ixs) == self)) {
    return al_head(ixs);
  } else {
    return xal_xif_other_owner(al_tail(ixs), self);
  }
}

/// Checks the trait methods of unit `i` against every definition of the other units, every user macro (macros
/// expand across all units through the shared macro prelude and per-unit wave expansion), every unqualified
/// top-level import (`iowners`, which binds a module member in unqualified call position and captures the method),
/// and every binding a module body takes and calls (`sowners`, `xal-scope-owner-map`).
[[nodiscard]] AlVal xal_xif_trait_collide_unit(std::vector<AlVal> ms, int64_t i, std::unordered_map<std::string, XalIntlist> owners, std::unordered_map<std::string, int64_t> mowners, std::unordered_map<std::string, int64_t> iowners, std::unordered_map<std::string, AlVal> sowners, XalStrlist paths) {
  if (al_list_empty(ms)) {
    return nullptr;
  } else {
    const auto m = al_head(al_head(ms));
    const auto k = al_map_get_or(mowners, m, int64_t{-1});
    const auto q = al_map_get_or(iowners, m, int64_t{-1});
    const auto s = al_map_get_or(sowners, m, nullptr);
    const auto j = xal_xif_other_owner(al_narrow<XalIntlist>(al_map_get_or(owners, m, nullptr)), i);
    if (k >= int64_t{0}) {
      return al_cat("Link error: trait method ", m, " of trait ", al_tail(al_head(ms)), " (in ", al_nth(i, paths), ") collides with the definition of macro ", m, " in ", al_nth(k, paths));
    } else if (q >= int64_t{0}) {
      return al_cat("Link error: trait method ", m, " of trait ", al_tail(al_head(ms)), " (in ", al_nth(i, paths), ") collides with imported name ", m, " in ", al_nth(q, paths));
    } else if (al_is_pair(s)) {
      return al_cat("Link error: trait method ", m, " of trait ", al_tail(al_head(ms)), " (in ", al_nth(i, paths), ") collides with ", al_tail(s), " in ", al_nth(al_head(s), paths));
    } else if (j >= int64_t{0}) {
      return al_cat("Link error: trait method ", m, " of trait ", al_tail(al_head(ms)), " (in ", al_nth(i, paths), ") collides with the definition of ", m, " in ", al_nth(j, paths));
    } else {
      return xal_xif_trait_collide_unit(al_tail(ms), i, owners, mowners, iowners, sowners, paths);
    }
  }
}

/// Trait methods resolve by head name in every unit that sees the trait, so a method named like a function another
/// unit defines (a struct or ADT helper, a typed or untyped public function), like a user macro of any wave in any
/// unit (`mowners`), like an unqualified top-level import (`iowners`) or like a module-scope binding a module body
/// calls (`sowners`) would capture calls. Rejects every such pair across the whole manifest, independent of which
/// interfaces each unit pulls.
[[nodiscard]] AlVal xal_xif_trait_collide_check_with(XalIdxvecmap imap, XalVeclist sums, int64_t n, XalStrlist paths, std::unordered_map<std::string, int64_t> mowners, std::unordered_map<std::string, int64_t> iowners, std::unordered_map<std::string, AlVal> sowners) {
  const auto owners = xal_xif_owner_map(int64_t{0}, n, imap, sums, {});
  return xal_xif_trait_collide_loop(
    int64_t{0},
    n,
    imap,
    owners,
    mowners,
    iowners,
    sowners,
    paths
  );
}

/// Wrapper for `xal-xif-trait-collide-check-with` with no unqualified import or module-scope owners.
[[nodiscard]] AlVal xal_xif_trait_collide_check(XalIdxvecmap imap, XalVeclist sums, int64_t n, XalStrlist paths, std::unordered_map<std::string, int64_t> mowners) {
  return xal_xif_trait_collide_check_with(imap, sums, n, paths, mowners, {}, {});
}

/// Walks every unit's trait records for `xal-xif-trait-collide-check-with`.
[[nodiscard]] AlVal xal_xif_trait_collide_loop(int64_t i, int64_t n, XalIdxvecmap imap, std::unordered_map<std::string, XalIntlist> owners, std::unordered_map<std::string, int64_t> mowners, std::unordered_map<std::string, int64_t> iowners, std::unordered_map<std::string, AlVal> sowners, XalStrlist paths) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto e = xal_xif_trait_collide_unit(
      xal_xif_trait_methods_of(al_at_c<1>(al_get(imap, i)), {}),
      i,
      owners,
      mowners,
      iowners,
      sowners,
      paths
    );
    if (al_truthy(e)) {
      return e;
    } else {
      return xal_xif_trait_collide_loop(
        al_fx_add(i, int64_t{1}),
        n,
        imap,
        owners,
        mowners,
        iowners,
        sowners,
        paths
      );
    }
  }
}

/// Tests whether any unit's interface declares a trait.
[[nodiscard]] bool xal_xif_any_trait_p(int64_t i, int64_t n, XalIdxvecmap imap) {
  if (i >= n) {
    return false;
  } else if (!(al_list_empty(xal_xif_trait_methods_of(al_at_c<1>(al_get(imap, i)), {})))) {
    return true;
  } else {
    return xal_xif_any_trait_p(al_fx_add(i, int64_t{1}), n, imap);
  }
}

/// Lowercase names of the top-level `defmacro` forms of parsed source forms.
[[nodiscard]] XalStrlist xal_macro_names_loop(std::vector<AlVal> forms, XalStrlist acc) {
  if (!al_is_pair(forms)) {
    return acc;
  } else if (al_is_pair(al_head(forms)) &&
    al_is_sym(al_head(al_head(forms))) &&
    (!al_is_null(al_head(al_head(forms)))) &&
    al_equal(al_string_downcase(al_str(al_head(al_head(forms)))), "defmacro") &&
    al_is_pair(al_tail(al_head(forms))) &&
    al_is_sym(al_head(al_tail(al_head(forms)))) &&
    (!al_is_null(al_head(al_tail(al_head(forms)))))) {
    return xal_macro_names_loop(
      al_tail(forms),
      al_cons(al_string_downcase(al_str(al_head(al_tail(al_head(forms))))), acc)
    );
  } else {
    return xal_macro_names_loop(al_tail(forms), acc);
  }
}

/// Top-level `defmacro` names of one unit source (nil when it mentions none or does not parse: its compile reports
/// that), after any `#!` line; uses `xal-may-have-defmacro-p` so uppercase and `|...|`-escaped spellings are caught.
[[nodiscard]] XalStrlist xal_src_macro_names(std::string src) {
  if (!al_truthy(xal_may_have_defmacro_p(src))) {
    return nullptr;
  } else {
    const auto n = al_len(src);
    const auto r = al_try_parse_lisp(al_sub(src, xal_skip_shebang(src, n), n));
    if (al_eq(al_at_c<0>(r), al_sym("ok"))) {
      return xal_macro_names_loop(al_at_c<1>(r), nullptr);
    } else {
      return {};
    }
  }
}

/// Merges all `(name -> unit-idx)` entries from `src` into `dst`.
[[nodiscard]] std::unordered_map<std::string, int64_t> xal_merge_owner_map(std::unordered_map<std::string, int64_t> src, std::unordered_map<std::string, int64_t> dst) {
  if (al_len(src) == int64_t{0}) {
    return dst;
  } else {
    return xal_merge_owner_keys(al_map_keys(src), src, dst);
  }
}

/// Parses the authenticated leading `;; xao-xme-meta: ((macs...) (imps...))` line of an `.xme` file, returning
/// `(macs . imps)` or `nil` when missing or malformed.
[[nodiscard]] AlVal xal_parse_xme_meta(std::string txt) {
  if (!(al_string_eq_at(txt, int64_t{0}, ";; xao-xme-meta: "))) {
    return nullptr;
  } else {
    const auto nl = al_bytes_find_byte(txt, int64_t{17}, int64_t{10});
    if (nl < int64_t{0}) {
      return nullptr;
    } else {
      const auto r = al_try_parse_lisp(al_sub(txt, int64_t{17}, nl));
      if (al_eq(al_at_c<0>(r), al_sym("ok")) &&
        al_is_pair(al_at_c<1>(r)) &&
        al_is_null(al_tail(al_at_c<1>(r)))) {
        const auto hdr = al_head(al_at_c<1>(r));
        if (al_is_pair(hdr) &&
          al_is_pair(al_tail(hdr)) &&
          al_is_null(al_tail(al_tail(hdr))) &&
          al_truthy(xal_xif_str_list_p(al_head(hdr))) &&
          al_truthy(xal_xif_str_list_p(al_head(al_tail(hdr))))) {
          return al_cons(al_head(hdr), al_head(al_tail(hdr)));
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    }
  }
}

/// Records each `(xao-pre-item <uid> (defmacro <name> ...))` of a parsed macro prelude into `acc`.
[[nodiscard]] std::unordered_map<std::string, int64_t> xal_prelude_macro_owners_loop(std::vector<AlVal> items, int64_t n_units, std::unordered_map<std::string, int64_t> acc) {
  if (!al_is_pair(items)) {
    return acc;
  } else {
    const auto it = al_head(items);
    if (al_is_pair(it) &&
      al_is_sym(al_head(it)) &&
      (!al_is_null(al_head(it))) &&
      al_equal(al_string_downcase(al_str(al_head(it))), "xao-pre-item") &&
      al_is_pair(al_tail(it)) &&
      al_is_int(al_head(al_tail(it))) &&
      (al_head(al_tail(it)) >= int64_t{0}) &&
      (al_head(al_tail(it)) < n_units) &&
      al_is_pair(al_tail(al_tail(it))) &&
      al_is_null(al_tail(al_tail(al_tail(it))))) {
      const auto form = al_nth(int64_t{2}, it);
      if (al_is_pair(form) &&
        al_is_sym(al_head(form)) &&
        (!al_is_null(al_head(form))) &&
        al_equal(al_string_downcase(al_str(al_head(form))), "defmacro") &&
        al_is_pair(al_tail(form)) &&
        al_is_sym(al_nth(int64_t{1}, form)) &&
        (!(al_is_null(al_nth(int64_t{1}, form))))) {
        return xal_prelude_macro_owners_loop(
          al_tail(items),
          n_units,
          al_put(acc, al_string_downcase(al_str(al_nth(int64_t{1}, form))), al_head(al_tail(it)))
        );
      } else {
        return xal_prelude_macro_owners_loop(al_tail(items), n_units, acc);
      }
    } else {
      return xal_prelude_macro_owners_loop(al_tail(items), n_units, acc);
    }
  }
}

/// Adds every macro from the extracted manifest prelude `pre-txt` (wave-generated macros included) to `acc`.
[[nodiscard]] std::unordered_map<std::string, int64_t> xal_prelude_macro_owners(std::string pre_txt, int64_t n_units, std::unordered_map<std::string, int64_t> acc) {
  if (al_len(pre_txt) == int64_t{0}) {
    return acc;
  } else {
    const auto r = al_try_parse_lisp(pre_txt);
    if (al_eq(al_at_c<0>(r), al_sym("ok"))) {
      return xal_prelude_macro_owners_loop(al_at_c<1>(r), n_units, acc);
    } else {
      return acc;
    }
  }
}

/// Macro owner map of the unit sources: each top-level `defmacro` name to the index of a unit defining it. Read only
/// when some unit declares a trait.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xal_macro_owner_map(XalStrlist paths, int64_t i, std::unordered_map<std::string, int64_t> acc) {
  if (al_is_null(paths)) {
    return acc;
  } else {
    const auto src = xal_read_input(al_head(paths));
    return xal_macro_owner_map(
      al_tail(paths),
      al_fx_add(i, int64_t{1}),
      al_if(al_is_str(src), [&]() { return xal_put_owner(xal_src_macro_names(src), i, acc); }, [&]() { return acc; })
    );
  }
}

/// Records every `(__xa_mod_meta mname exps ...)` export list from one unit's XIF1 metas into `acc`.
[[nodiscard]] std::unordered_map<std::string, XalStrlist> xal_xif_mod_exps_of(XalStrlist ms, std::unordered_map<std::string, XalStrlist> acc) {
  if (al_is_null(ms)) {
    return acc;
  } else {
    const auto m = al_head(ms);
    const auto r = al_if(al_string_eq_at(m, int64_t{0}, "(__xa_mod_meta"), [&]() { return al_try_parse_lisp(m); }, [&]() { return nullptr; });
    const auto f = al_if(((!al_is_null(r)) && al_eq(al_at_c<0>(r), al_sym("ok")) && al_is_pair(al_at_c<1>(r))), [&]() { return al_head(al_at_c<1>(r)); }, [&]() { return nullptr; });
    return xal_xif_mod_exps_of(
      al_tail(ms),
      [&]() -> AlVal {
        if (al_is_pair(f) &&
          (xal_list_len(f) == int64_t{6}) &&
          al_is_str(al_nth(int64_t{1}, f)) &&
          al_truthy(xal_xif_str_list_p(al_nth(int64_t{2}, f)))) {
          return al_put(acc, al_string_downcase(al_nth(int64_t{1}, f)), al_nth(int64_t{2}, f));
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Collects `module-name -> exported-names` from all units' XIF1 metas in `imap`.
[[nodiscard]] std::unordered_map<std::string, XalStrlist> xal_imap_mod_exports(int64_t i, int64_t n, XalIdxvecmap imap, std::unordered_map<std::string, XalStrlist> acc) {
  if (i >= n) {
    return acc;
  } else {
    return xal_imap_mod_exports(
      al_fx_add(i, int64_t{1}),
      n,
      imap,
      xal_xif_mod_exps_of(al_at_c<1>(al_get(imap, i)), acc)
    );
  }
}

/// Records every `(mname exps ...)` entry of `(xao-pre-mods (...))` into `acc`.
[[nodiscard]] std::unordered_map<std::string, XalStrlist> xal_pre_mod_entries(std::vector<AlVal> ents, std::unordered_map<std::string, XalStrlist> acc) {
  if (!al_is_pair(ents)) {
    return acc;
  } else {
    const auto e = al_head(ents);
    return xal_pre_mod_entries(
      al_tail(ents),
      [&]() -> AlVal {
        if (al_is_pair(e) &&
          (xal_list_len(e) == int64_t{5}) &&
          al_is_str(al_nth(int64_t{0}, e)) &&
          al_truthy(xal_xif_str_list_p(al_nth(int64_t{1}, e)))) {
          return al_put(acc, al_string_downcase(al_nth(int64_t{0}, e)), al_nth(int64_t{1}, e));
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Adds module export lists carried in `(xao-pre-mods ...)` of a parsed macro prelude into `acc`.
[[nodiscard]] std::unordered_map<std::string, XalStrlist> xal_prelude_mod_exports_loop(std::vector<AlVal> items, std::unordered_map<std::string, XalStrlist> acc) {
  if (!al_is_pair(items)) {
    return acc;
  } else {
    const auto it = al_head(items);
    if (al_is_pair(it) &&
      al_is_sym(al_head(it)) &&
      (!al_is_null(al_head(it))) &&
      al_equal(al_string_downcase(al_str(al_head(it))), "xao-pre-mods") &&
      al_is_pair(al_tail(it)) &&
      al_is_null(al_tail(al_tail(it))) &&
      al_is_pair(al_head(al_tail(it)))) {
      return xal_prelude_mod_exports_loop(
        al_tail(items),
        xal_pre_mod_entries(al_head(al_tail(it)), acc)
      );
    } else {
      return xal_prelude_mod_exports_loop(al_tail(items), acc);
    }
  }
}

/// Collects module export lists from `pre-txt` (covering macro-only modules omitted from `.xme` XIFs).
[[nodiscard]] std::unordered_map<std::string, XalStrlist> xal_prelude_mod_exports(std::string pre_txt, std::unordered_map<std::string, XalStrlist> acc) {
  if (al_len(pre_txt) == int64_t{0}) {
    return acc;
  } else {
    const auto r = al_try_parse_lisp(pre_txt);
    if (al_eq(al_at_c<0>(r), al_sym("ok"))) {
      return xal_prelude_mod_exports_loop(al_at_c<1>(r), acc);
    } else {
      return acc;
    }
  }
}

/// Lowercases symbol elements of an `(import m :only (...))` list onto `acc`.
[[nodiscard]] XalStrlist xal_sym_names_lower(std::vector<AlVal> xs, XalStrlist acc) {
  if (!al_is_pair(xs)) {
    return acc;
  } else if (al_is_sym(al_head(xs)) && (!al_is_null(al_head(xs)))) {
    return xal_sym_names_lower(al_tail(xs), al_cons(al_string_downcase(al_str(al_head(xs))), acc));
  } else {
    return xal_sym_names_lower(al_tail(xs), acc);
  }
}

/// Prepends all elements of `xs` onto `acc`.
[[nodiscard]] XalStrlist xal_str_prepend(XalStrlist xs, XalStrlist acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xal_str_prepend(al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Scans `(import <mod> ...)` options, returning `(has-as has-only . only-syms)`.
[[nodiscard]] AlVal xal_import_opts(std::vector<AlVal> opts, bool has_as, bool has_only, std::vector<AlVal> only_syms) {
  if (!al_is_pair(opts)) {
    return al_cons(has_as, al_cons(has_only, only_syms));
  } else if (al_is_sym(al_head(opts)) && (!al_is_null(al_head(opts))) && al_is_pair(al_tail(opts))) {
    const auto k = al_string_downcase(al_str(al_head(opts)));
    if (al_equal(k, ":as")) {
      return xal_import_opts(al_tail(al_tail(opts)), true, has_only, only_syms);
    } else if (al_equal(k, ":only")) {
      return xal_import_opts(al_tail(al_tail(opts)), has_as, true, al_head(al_tail(opts)));
    } else {
      return xal_import_opts(al_tail(opts), has_as, has_only, only_syms);
    }
  } else {
    return xal_import_opts(al_tail(opts), has_as, has_only, only_syms);
  }
}

/// `(name . "imported <mod>/<name>")` of each name the unqualified `(import ...)` clauses of a module body bind.
[[nodiscard]] std::vector<AlVal> xal_mod_import_names(std::vector<AlVal> body, std::unordered_map<std::string, XalStrlist> mod_exps, std::vector<AlVal> acc) {
  if (!al_is_pair(body)) {
    return acc;
  } else {
    const auto f = al_head(body);
    return xal_mod_import_names(
      al_tail(body),
      mod_exps,
      [&]() -> AlVal {
        if (al_equal(xal_form_head(f), "import") &&
          al_is_pair(al_tail(f)) &&
          al_is_sym(al_head(al_tail(f))) &&
          (!al_is_null(al_head(al_tail(f))))) {
          const auto tname = al_string_downcase(al_str(al_head(al_tail(f))));
          const auto op = xal_import_opts(al_tail(al_tail(f)), false, false, {});
          const auto names = [&]() -> AlVal {
            if (al_truthy(al_head(op))) {
              return nullptr;
            } else if (al_truthy(al_head(al_tail(op)))) {
              return xal_sym_names_lower(al_tail(al_tail(op)), nullptr);
            } else {
              return al_map_get_or(mod_exps, tname, nullptr);
            }
          }();
          return xal_imported_descs(names, tname, acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Pairs each name of `names` with its `imported <mod>/<name>` description.
[[nodiscard]] std::vector<AlVal> xal_imported_descs(XalStrlist names, std::string tname, std::vector<AlVal> acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    return xal_imported_descs(
      al_tail(names),
      tname,
      al_cons(al_cons(al_head(names), al_cat("imported ", tname, "/", al_head(names))), acc)
    );
  }
}

/// Enforce that every module and struct/data/type name across the manifest is defined by at most one unit.
[[nodiscard]] AlVal xal_xif_dup_check(int64_t i, int64_t n, XalIdxvecmap imap, XalStrlist paths, std::unordered_map<std::string, AlVal> seen) {
  if (i >= n) {
    return xal_xu_coherence(n, imap, paths);
  } else {
    const auto r = xal_xif_dup_metas(al_at_c<1>(al_get(imap, i)), i, paths, seen);
    if (al_truthy(al_head(r))) {
      return al_head(r);
    } else {
      return xal_xif_dup_check(al_fx_add(i, int64_t{1}), n, imap, paths, al_tail(r));
    }
  }
}

/// Index XIF1 trigger tokens to the list of unit indices that provide matching struct/data metadata.
[[nodiscard]] std::unordered_map<std::string, XalIntlist> xal_xif_index_trigs(XalStrlist trigs, int64_t idx, std::unordered_map<std::string, XalIntlist> tmap) {
  if (al_is_null(trigs)) {
    return tmap;
  } else {
    return xal_xif_index_trigs(
      al_tail(trigs),
      idx,
      al_put(tmap, al_head(trigs), al_cons(idx, al_map_get_or(tmap, al_head(trigs), nullptr)))
    );
  }
}

/// Index XIF1 typed/unique function signatures by full name and by module prefix (supporting hierarchical modules a/b/fn).
[[nodiscard]] std::vector<AlVal> xal_xif_index_sigs(XalVeclist sigs, int64_t idx, XalVecmap smap, std::unordered_map<std::string, XalStrlist> msmap) {
  if (al_is_null(sigs)) {
    return std::vector<AlVal>{smap, msmap};
  } else {
    const auto sg = al_head(sigs);
    const auto nm = al_at_c<0>(sg);
    const auto sl = xal_xif_last_slash(nm, int64_t{0}, al_len(nm), int64_t{-1});
    const auto nms = al_if((sl > int64_t{0}), [&]() { return al_put(msmap, al_sub(nm, int64_t{0}, sl), al_cons(nm, al_map_get_or(msmap, al_sub(nm, int64_t{0}, sl), nullptr))); }, [&]() { return msmap; });
    return xal_xif_index_sigs(
      al_tail(sigs),
      idx,
      al_put(smap, nm, std::vector<AlVal>{idx, al_at_c<1>(sg), al_at_c<2>(sg)}),
      nms
    );
  }
}

/// Build the cross-module trigger, signature, and module-prefix maps across all loaded XIF1 interfaces.
[[nodiscard]] std::vector<AlVal> xal_xif_index_loop(int64_t i, int64_t n, XalIdxvecmap imap, std::unordered_map<std::string, XalIntlist> tmap, XalVecmap smap, std::unordered_map<std::string, XalStrlist> msmap) {
  if (i >= n) {
    return std::vector<AlVal>{tmap, smap, msmap};
  } else {
    const auto rec = al_get(imap, i);
    const auto tm2 = xal_xif_index_trigs(al_at_c<0>(rec), i, tmap);
    const auto sm = xal_xif_index_sigs(al_at_c<2>(rec), i, smap, msmap);
    return xal_xif_index_loop(
      al_fx_add(i, int64_t{1}),
      n,
      imap,
      tm2,
      al_at_c<0>(sm),
      al_at_c<1>(sm)
    );
  }
}

/// Interface context vec: 0:imap 1:trig-map 2:sig-map 3:module-prefix sig-name map 4:stdlib-override set 5:pins 6:t21-info
[[nodiscard]] std::vector<AlVal> xal_xif_context(XalIdxvecmap imap, int64_t n, XalStrset ovr) {
  const auto ix = xal_xif_index_loop(int64_t{0}, n, imap, {}, AlMap{}, {});
  return std::vector<AlVal>{
    imap,
    al_at_c<0>(ix),
    al_at_c<1>(ix),
    al_at_c<2>(ix),
    ovr,
    nullptr,
    xal_t21a_build_info(imap),
  };
}

/// Lowercased user top-level definition names that shadow a stdlib export (`std` = gmap0 keys), so callers in
/// other units stop treating them as the read-only builtin borrows (`xif-ustd` items, U4).
[[nodiscard]] XalStrset xal_stdlib_overrides(XalVeclist sums, XalIntmap std_, XalStrset acc) {
  if (al_is_null(sums)) {
    return acc;
  } else {
    const auto tbin = al_at_c<4>(al_head(sums));
    return xal_stdlib_overrides(
      al_tail(sums),
      std_,
      xal_stdlib_overrides_bin(tbin, int64_t{0}, al_len(tbin), std_, acc)
    );
  }
}

/// Add every name of one packed `top-ord` table (u32-length name + u32 arity) that is also a stdlib export.
[[nodiscard]] XalStrset xal_stdlib_overrides_bin(std::string tbin, int64_t pos, int64_t n, XalIntmap std_, XalStrset acc) {
  if (pos >= n) {
    return acc;
  } else {
    const auto [nm, p1] = xal_read_str_at(tbin, pos);
    const auto low = al_string_downcase(nm);
    return xal_stdlib_overrides_bin(
      tbin,
      al_fx_add(p1, int64_t{4}),
      n,
      std_,
      al_if(al_has(std_, low), [&]() { return al_put(acc, low, true); }, [&]() { return acc; })
    );
  }
}

/// Arity map of generated/typed names so unqualified siblings resolve as externs
[[nodiscard]] XalIntmap xal_xif_seed_gmap(XalStrlist names, XalVecmap smap, XalIntmap gmap) {
  if (al_is_null(names)) {
    return gmap;
  } else {
    const auto nm = al_head(names);
    return xal_xif_seed_gmap(
      al_tail(names),
      smap,
      al_if(al_has(gmap, nm), [&]() { return gmap; }, [&]() { return al_put(gmap, nm, al_at_c<1>(al_get(smap, nm))); })
    );
  }
}

/// Collect the set of signature names defined by the current unit so it never imports its own XIF stubs.
[[nodiscard]] XalStrset xal_xif_self_names(XalVeclist sigs, XalStrset acc) {
  if (al_is_null(sigs)) {
    return acc;
  } else {
    return xal_xif_self_names(al_tail(sigs), al_put(acc, al_at_c<0>(al_head(sigs)), true));
  }
}

/// Record all sibling unit indices (excluding self) triggered by a referenced symbol.
[[nodiscard]] XalIdxset xal_xif_add_idxs(XalIntlist idxs, int64_t self, XalIdxset mods) {
  if (al_is_null(idxs)) {
    return mods;
  } else {
    return xal_xif_add_idxs(
      al_tail(idxs),
      self,
      al_if((al_head(idxs) == self), [&]() { return mods; }, [&]() { return al_put(mods, al_head(idxs), true); })
    );
  }
}

/// Record a referenced sibling XIF1 signature name when owned by a different unit, validating its producer's t21 marker.
[[nodiscard]] XalStrset xal_xif_add_sig(std::string nm, int64_t self, std::vector<AlVal> ictx, XalStrset sigs) {
  const auto rec = al_get(al_at_c<2>(ictx), nm);
  if (al_truthy(rec) && (!(al_at_c<0>(rec) == self))) {
    (void)(xal_t21a_chk_producer(al_at_c<0>(rec), ictx));
    return al_put(sigs, nm, true);
  } else {
    return sigs;
  }
}

/// Record all sibling XIF1 signature names exported by an imported module.
[[nodiscard]] XalStrset xal_xif_add_sig_names(XalStrlist names, int64_t self, std::vector<AlVal> ictx, XalStrset sigs) {
  if (al_is_null(names)) {
    return sigs;
  } else {
    return xal_xif_add_sig_names(
      al_tail(names),
      self,
      ictx,
      xal_xif_add_sig(al_head(names), self, ictx, sigs)
    );
  }
}

/// Look up unit indices triggered by `tok` (also matching the base type name when `tok` carries a `!` or `&` prefix).
[[nodiscard]] XalIntlist xal_xif_trig_idxs(std::string tok, std::unordered_map<std::string, XalIntlist> tmap) {
  const auto hit = al_map_get_or(tmap, tok, nullptr);
  if (al_is_null(hit) &&
    (al_len(tok) > int64_t{1}) &&
    ((al_at_c<0>(tok) == int64_t{33}) || (al_at_c<0>(tok) == int64_t{38}))) {
    return al_narrow<XalIntlist>(al_map_get_or(tmap, al_sub(tok, int64_t{1}, al_len(tok)), nullptr));
  } else {
    return hit;
  }
}

/// Scan a unit's external candidate tokens to find which sibling XIF1 metas and typed signatures it depends on.
[[nodiscard]] std::vector<AlVal> xal_xif_scan_cands(std::string cbin, int64_t pos, int64_t n, int64_t self, std::vector<AlVal> ictx, XalIdxset mods, XalStrset sigs) {
  if (pos >= n) {
    return std::vector<AlVal>{mods, sigs};
  } else {
    const auto [tok, np] = xal_read_str_at(cbin, pos);
    return xal_xif_scan_cands(
      cbin,
      np,
      n,
      self,
      ictx,
      xal_xif_add_idxs(xal_xif_trig_idxs(tok, al_at_c<1>(ictx)), self, mods),
      xal_xif_add_sig(tok, self, ictx, sigs)
    );
  }
}

/// Scan locally-defined symbol tokens against the XIF1 trigger map only so sibling type/struct/data metas stay visible.
[[nodiscard]] XalIdxset xal_xif_scan_meta_trigs(std::string pbin, int64_t pos, int64_t n, int64_t self, std::unordered_map<std::string, XalIntlist> tmap, XalIdxset mods) {
  if (pos >= n) {
    return mods;
  } else {
    const auto [tok, np] = xal_read_str_at(pbin, pos);
    return xal_xif_scan_meta_trigs(
      pbin,
      np,
      n,
      self,
      tmap,
      xal_xif_add_idxs(xal_xif_trig_idxs(tok, tmap), self, mods)
    );
  }
}

/// Scan a unit's imported module names to include their 'mod:<m>' metadata triggers and exported XIF1 signatures.
[[nodiscard]] std::vector<AlVal> xal_xif_scan_imports(std::string ibin, int64_t pos, int64_t n, int64_t self, std::vector<AlVal> ictx, XalIdxset mods, XalStrset sigs) {
  if (pos >= n) {
    return std::vector<AlVal>{mods, sigs};
  } else {
    const auto [m, np] = xal_read_str_at(ibin, pos);
    return xal_xif_scan_imports(
      ibin,
      np,
      n,
      self,
      ictx,
      xal_xif_add_idxs(
        al_narrow<XalIntlist>(al_map_get_or(al_at_c<1>(ictx), al_cat("mod:", m), nullptr)),
        self,
        mods
      ),
      xal_xif_add_sig_names(
        al_narrow<XalStrlist>(al_map_get_or(al_at_c<3>(ictx), m, nullptr)),
        self,
        ictx,
        sigs
      )
    );
  }
}

/// Format all referenced sibling units' metadata S-expressions into (xif-meta ...) entries, validating each producer.
[[nodiscard]] XalStrlist xal_xif_meta_items(XalIntlist idxs, std::vector<AlVal> ictx, XalStrlist acc) {
  if (al_is_null(idxs)) {
    return acc;
  } else {
    (void)(xal_t21a_chk_producer(al_head(idxs), ictx));
    return xal_xif_meta_items(
      al_tail(idxs),
      ictx,
      xal_xif_meta_items_one(al_at_c<1>(al_get(al_at_c<0>(ictx), al_head(idxs))), acc)
    );
  }
}

/// Wrap each public raw metadata S-expression from one sibling unit in an '(xif-meta ...)' form, skipping linker-only private __xa_data_base
/// reservations and the Wave-T14 __xa_tgen_retry marker.
[[nodiscard]] XalStrlist xal_xif_meta_items_one(XalStrlist metas, XalStrlist acc) {
  if (al_is_null(metas)) {
    return acc;
  } else if (al_string_eq_at(al_head(metas), int64_t{0}, "(__xa_data_base") ||
    al_string_eq_at(al_head(metas), int64_t{0}, "(__xa_tgen_retry")) {
    return xal_xif_meta_items_one(al_tail(metas), acc);
  } else {
    return xal_xif_meta_items_one(
      al_tail(metas),
      al_cons(al_cat("(xif-meta ", al_head(metas), ")\n"), acc)
    );
  }
}

/// Format sorted referenced sibling signatures into '(xif-sig "<name>" <arity> <stub>)' entries with escaped string literals.
[[nodiscard]] XalStrlist xal_xif_sig_items(XalStrlist names, XalVecmap smap, XalStrlist acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    const auto r = al_get(smap, al_head(names));
    return xal_xif_sig_items(
      al_tail(names),
      smap,
      al_cons(al_bytes_concat(al_list(
        "(xif-sig ",
        al_format_sexp(al_head(names)),
        " ",
        al_str(al_at_c<1>(r)),
        " ",
        al_at_c<2>(r),
        ")\n"
      )), acc)
    );
  }
}

/// Pair each fixnum unit index with a dummy value so xal-sort-by-car-fx can sort indices.
[[nodiscard]] std::vector<XalIntpair> xal_xif_pairs(XalIntlist xs, std::vector<XalIntpair> acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xal_xif_pairs(al_tail(xs), al_cons(al_cons(al_head(xs), int64_t{0}), acc));
  }
}

/// Extract the sorted fixnum unit indices back out of dummy-paired tuples.
template <typename A = AlVal, typename B = AlVal>
[[nodiscard]] std::vector<A> xal_xif_cars(std::vector<std::pair<A, B>> xs, std::vector<A> acc) {
  if (al_list_empty(xs)) {
    return al_reverse(acc);
  } else {
    return xal_xif_cars(al_tail(xs), al_cons(al_head(al_head(xs)), acc));
  }
}

/// Sort a list of unit indices ascending for deterministic XIF1 metadata ordering and cache keys.
[[nodiscard]] XalIntlist xal_xif_sort_fx(XalIntlist xs) {
  return xal_xif_cars(xal_sort_by_car_fx(xal_xif_pairs(xs, {})), {});
}

/// Explicit-stack walk collecting the lowercased names of every non-nil symbol in a parsed S-expression.
[[nodiscard]] XalStrlist xal_xif_syms_loop(auto stk, XalStrlist acc) {
  if (al_is_null(stk)) {
    return acc;
  } else {
    const auto x = al_head(stk);
    if (al_is_pair(x)) {
      return xal_xif_syms_loop(al_cons(al_head(x), al_cons(al_tail(x), al_tail(stk))), acc);
    } else if (al_is_sym(x) && (!al_is_null(x))) {
      return xal_xif_syms_loop(al_tail(stk), al_cons(al_string_downcase(al_str(x)), acc));
    } else {
      return xal_xif_syms_loop(al_tail(stk), acc);
    }
  }
}

/// The same walk, also taking string atoms as names. A Wave-T9C trait or impl record spells its trait, its
/// target type and its methods as strings, and they are exactly the triggers of every unit that declares or
/// implements that trait, so pulling one of those records must pull all of them: a unit that sees only some
/// of the program's impls would dispatch differently depending on manifest order.
[[nodiscard]] XalStrlist xal_xif_syms_str_loop(auto stk, XalStrlist acc) {
  if (al_is_null(stk)) {
    return acc;
  } else {
    const auto x = al_head(stk);
    if (al_is_pair(x)) {
      return xal_xif_syms_str_loop(al_cons(al_head(x), al_cons(al_tail(x), al_tail(stk))), acc);
    } else if (al_is_sym(x) && (!al_is_null(x))) {
      return xal_xif_syms_str_loop(al_tail(stk), al_cons(al_string_downcase(al_str(x)), acc));
    } else if (al_is_str(x) && (al_len(x) > int64_t{0})) {
      return xal_xif_syms_str_loop(al_tail(stk), al_cons(al_string_downcase(x), acc));
    } else {
      return xal_xif_syms_str_loop(al_tail(stk), acc);
    }
  }
}

/// Trigger tokens of one pulled metadata or stub text: symbols everywhere, and the string-spelled names of a
/// Wave-T9C trait or impl record as well.
[[nodiscard]] XalStrlist xal_xif_meta_trig_syms(std::string txt) {
  const auto r = al_try_parse_lisp(txt);
  if (!(al_eq(al_at_c<0>(r), al_sym("ok")))) {
    return nullptr;
  } else if (al_string_eq_at(txt, int64_t{0}, "(__xa_trait_meta") ||
    al_string_eq_at(txt, int64_t{0}, "(__xa_impl_meta")) {
    return xal_xif_syms_str_loop(al_list(al_at_c<1>(r)), nullptr);
  } else {
    return xal_xif_syms_loop(al_list(al_at_c<1>(r)), nullptr);
  }
}

/// Seed the transitive meta closure with the stub text of every pulled sibling signature and the metas of
/// every sibling unit a direct trigger already pulled.
[[nodiscard]] XalStrlist xal_xif_closure_seed(XalStrlist snames, XalVecmap smap, XalIntlist idxs, XalIdxvecmap imap, XalStrlist acc) {
  if (!al_is_null(snames)) {
    return xal_xif_closure_seed(
      al_tail(snames),
      smap,
      idxs,
      imap,
      al_cons(al_at_c<2>(al_get(smap, al_head(snames))), acc)
    );
  } else if (!al_is_null(idxs)) {
    return xal_xif_closure_seed(
      nullptr,
      smap,
      al_tail(idxs),
      imap,
      al_append(al_at_c<1>(al_get(imap, al_head(idxs))), acc)
    );
  } else {
    return acc;
  }
}

/// Pull each not-yet-pulled sibling unit (never self) providing a trigger, queueing its metas; returns (mods . texts).
[[nodiscard]] AlVal xal_xif_closure_idxs(XalIntlist idxs, int64_t self, XalIdxvecmap imap, XalIdxset mods, XalStrlist texts) {
  if (al_is_null(idxs)) {
    return al_cons(mods, texts);
  } else if ((al_head(idxs) == self) || al_has(mods, al_head(idxs))) {
    return xal_xif_closure_idxs(al_tail(idxs), self, imap, mods, texts);
  } else {
    return xal_xif_closure_idxs(
      al_tail(idxs),
      self,
      imap,
      al_put(mods, al_head(idxs), true),
      al_append(al_at_c<1>(al_get(imap, al_head(idxs))), texts)
    );
  }
}

/// Resolve every symbol token against the trigger map, pulling the units that define them; returns (mods . texts).
[[nodiscard]] AlVal xal_xif_closure_add(XalStrlist toks, int64_t self, std::vector<AlVal> ictx, XalIdxset mods, XalStrlist texts) {
  if (al_is_null(toks)) {
    return al_cons(mods, texts);
  } else {
    const auto r = xal_xif_closure_idxs(
      xal_xif_trig_idxs(al_head(toks), al_at_c<1>(ictx)),
      self,
      al_at_c<0>(ictx),
      mods,
      texts
    );
    return xal_xif_closure_add(al_tail(toks), self, ictx, al_head(r), al_tail(r));
  }
}

/// Worklist closure: a type alias, struct, or data name mentioned by a pulled stub or meta pulls its defining
/// unit's metas too, so a `!T` alias defined in a third unit still expands in the caller's stubs (U7).
[[nodiscard]] XalIdxset xal_xif_meta_closure(XalStrlist texts, int64_t self, std::vector<AlVal> ictx, XalIdxset mods) {
  if (al_is_null(texts)) {
    return mods;
  } else {
    const auto r = xal_xif_closure_add(
      xal_xif_meta_trig_syms(al_head(texts)),
      self,
      ictx,
      mods,
      al_tail(texts)
    );
    return xal_xif_meta_closure(al_tail(r), self, ictx, al_head(r));
  }
}

/// Collect the caller's external references that some user unit defines over a stdlib export (U4).
[[nodiscard]] XalStrset xal_xif_ustd_scan(std::string cbin, int64_t pos, int64_t n, XalStrset ovr, XalStrset acc) {
  if (pos >= n) {
    return acc;
  } else {
    const auto [tok, np] = xal_read_str_at(cbin, pos);
    return xal_xif_ustd_scan(
      cbin,
      np,
      n,
      ovr,
      al_if(al_has(ovr, al_string_downcase(tok)), [&]() { return al_put(acc, tok, true); }, [&]() { return acc; })
    );
  }
}

/// Format `(xif-ustd "<name>")` items: the named stdlib function is a sibling unit's user definition.
[[nodiscard]] XalStrlist xal_xif_ustd_items(XalStrlist names, XalStrlist acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    return xal_xif_ustd_items(
      al_tail(names),
      al_cons(al_bytes_concat(al_list("(xif-ustd ", al_format_sexp(al_head(names)), ")\n")), acc)
    );
  }
}

/// Metadata texts of a set of pulled sibling units, in index order.
[[nodiscard]] XalStrlist xal_xif_mods_metas(XalIntlist idxs, XalIdxvecmap imap, XalStrlist acc) {
  if (al_is_null(idxs)) {
    return acc;
  } else {
    return xal_xif_mods_metas(
      al_tail(idxs),
      imap,
      al_append(al_at_c<1>(al_get(imap, al_head(idxs))), acc)
    );
  }
}

/// Add the mangled impl-helper names of one `__xa_impl_meta` text that some sibling unit actually defines.
[[nodiscard]] XalStrset xal_xif_impl_names_of(std::string m, XalVecmap smap, XalStrset acc) {
  const auto r = al_try_parse_lisp(m);
  if (!(al_eq(al_at_c<0>(r), al_sym("ok")))) {
    return acc;
  } else {
    const auto fs = al_at_c<1>(r);
    const auto f = al_if(al_is_pair(fs), [&]() { return al_head(fs); }, [&]() { return nullptr; });
    if (al_is_pair(f) && (xal_list_len(f) >= int64_t{4})) {
      return xal_xif_impl_names_loop(al_nth(int64_t{3}, f), smap, acc);
    } else {
      return acc;
    }
  }
}

/// Collect each `("<method>" "<mangled>")` pair's mangled name that the manifest's signature map knows.
[[nodiscard]] XalStrset xal_xif_impl_names_loop(AlVal ps, XalVecmap smap, XalStrset acc) {
  if (!al_is_pair(ps)) {
    return acc;
  } else {
    const auto p = al_head(ps);
    const auto nm = al_if((al_is_pair(p) && al_is_pair(al_tail(p)) && al_is_str(al_nth(int64_t{1}, p))), [&]() { return al_nth(int64_t{1}, p); }, [&]() { return nullptr; });
    return xal_xif_impl_names_loop(
      al_tail(ps),
      smap,
      al_if((al_truthy(nm) && al_has(smap, nm)), [&]() { return al_put(acc, nm, true); }, [&]() { return acc; })
    );
  }
}

/// Fold every `__xa_impl_meta` of the pulled sibling units into the set of mangled impl-helper names.
[[nodiscard]] XalStrset xal_xif_impl_names(XalStrlist metas, XalVecmap smap, XalStrset acc) {
  if (al_is_null(metas)) {
    return acc;
  } else {
    return xal_xif_impl_names(
      al_tail(metas),
      smap,
      al_if(al_string_eq_at(al_head(metas), int64_t{0}, "(__xa_impl_meta"), [&]() { return xal_xif_impl_names_of(al_head(metas), smap, acc); }, [&]() { return acc; })
    );
  }
}

/// Encode a sorted name list the way a unit's candidate-reference binary does (u32 length, then bytes).
[[nodiscard]] std::string xal_xif_names_bin(XalStrlist names, XalStrlist acc) {
  if (al_is_null(names)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    return xal_xif_names_bin(
      al_tail(names),
      al_cons(al_cat(al_bytes_u32(al_len(al_head(names))), al_head(names)), acc)
    );
  }
}

/// Sibling units whose metas module `self` pulls (direct triggers from external and locally-pruned tokens, imports, and
/// the transitive meta closure), the sorted sibling signature names it references, the mangled Wave-T9C impl-helper
/// names those units publish plus every name a pulled Wave-T14 template mentions or a pulled refinement mark calls
/// (Wave-T18D), and the externs its link lists declare: `(vec mods snames extra-ref-bin link-map)`. A unit that calls a trait method never spells an impl
/// helper, because Pass B rewrites the call to one only after the linker has fixed the unit's externs and stubs, so
/// those names are added here or the direct dispatch would reach an undeclared symbol.
[[nodiscard]] std::vector<AlVal> xal_xif_mods_for(int64_t self, std::string cbin, std::string pbin, std::string ibin, std::vector<AlVal> ictx) {
  const auto r1 = xal_xif_scan_cands(cbin, int64_t{0}, al_len(cbin), self, ictx, AlMap{}, AlMap{});
  const auto m1 = [&]() -> AlVal {
    if (al_len(pbin) == int64_t{0}) {
      return al_at_c<0>(r1);
    } else {
      return xal_xif_scan_meta_trigs(
        pbin,
        int64_t{0},
        al_len(pbin),
        self,
        al_at_c<1>(ictx),
        al_at_c<0>(r1)
      );
    }
  }();
  const auto r2 = al_if((al_len(ibin) == int64_t{0}), [&]() { return std::vector<AlVal>{m1, al_at_c<1>(r1)}; }, [&]() { return xal_xif_scan_imports(ibin, int64_t{0}, al_len(ibin), self, ictx, m1, al_at_c<1>(r1)); });
  const auto snames = xal_sort_str_list(al_map_keys(al_at_c<1>(r2)));
  const auto seed = xal_xif_closure_seed(
    snames,
    al_at_c<2>(ictx),
    al_map_keys(al_at_c<0>(r2)),
    al_at_c<0>(ictx),
    nullptr
  );
  const auto tg = xal_tgen_extend(
    self,
    ictx,
    xal_xif_meta_closure(seed, self, ictx, al_at_c<0>(r2)),
    al_at_c<1>(r2),
    AlMap{},
    int64_t{0},
    xal_tgen_bin_names(pbin, int64_t{0}, al_len(pbin), AlMap{})
  );
  const auto mods = al_at_c<0>(tg);
  const auto mk = xal_xif_mark_sig_names(
    xal_xif_mods_metas(xal_xif_sort_fx(al_map_keys(mods)), al_at_c<0>(ictx), nullptr),
    al_at_c<2>(ictx),
    AlMap{}
  );
  const auto snames2 = xal_sort_str_list(al_map_keys(xal_xif_union_keys(al_map_keys(mk), al_at_c<1>(tg))));
  const auto impls = xal_sort_str_list(
    al_map_keys(xal_xif_impl_names(
      xal_xif_mods_metas(xal_xif_sort_fx(al_map_keys(mods)), al_at_c<0>(ictx), nullptr),
      al_at_c<2>(ictx),
      AlMap{}
    ))
  );
  const auto xnames = xal_sort_str_list(al_map_keys(xal_xif_union_keys(impls, xal_xif_union_keys(al_map_keys(mk), al_at_c<2>(tg)))));
  return std::vector<AlVal>{
    mods,
    al_if(al_is_null(impls), [&]() { return snames2; }, [&]() { return xal_sort_str_list(al_append(impls, snames2)); }),
    al_if(al_is_null(xnames), [&]() { return ""; }, [&]() { return xal_xif_names_bin(xnames, nullptr); }),
    xal_tgen_link_map(al_at_c<3>(tg), AlMap{}),
  };
}

/// Adds to `acc` every sibling signature name (a key of `smap`) that the slot-5 refinement predicate of a pulled
/// `__xa_type_meta` calls, so a unit importing a refined alias whose predicate calls a helper of the declaring
/// unit also receives that helper's stub.
[[nodiscard]] XalStrset xal_xif_mark_sig_names(XalStrlist metas, XalVecmap smap, XalStrset acc) {
  if (al_is_null(metas)) {
    return acc;
  } else {
    return xal_xif_mark_sig_names(
      al_tail(metas),
      smap,
      [&]() -> AlVal {
        if (al_string_eq_at(al_head(metas), int64_t{0}, "(__xa_type_meta")) {
          const auto r = al_try_parse_lisp(al_head(metas));
          if (al_eq(al_at_c<0>(r), al_sym("ok")) &&
            al_is_pair(al_at_c<1>(r)) &&
            al_is_pair(al_head(al_at_c<1>(r))) &&
            (xal_list_len(al_head(al_at_c<1>(r))) == int64_t{6}) &&
            al_is_pair(al_nth(int64_t{5}, al_head(al_at_c<1>(r))))) {
            return xal_xif_mark_syms(
              std::vector<AlVal>{al_nth(int64_t{5}, al_head(al_at_c<1>(r)))},
              smap,
              acc,
              int64_t{0}
            );
          } else {
            return acc;
          }
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Worklist worker of `xal-xif-mark-sig-names` over one mark's nodes (bounded by the mark node budget).
// local
[[nodiscard]] XalStrset xal_xif_mark_syms(std::vector<AlVal> stk, XalVecmap smap, XalStrset acc, int64_t n) {
  if (al_list_empty(stk) || (n > int64_t{4096})) {
    return acc;
  } else if (al_is_pair(al_head(stk))) {
    return xal_xif_mark_syms(
      al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))),
      smap,
      acc,
      al_fx_add(n, int64_t{1})
    );
  } else if (al_is_sym(al_head(stk)) &&
    (!al_is_null(al_head(stk))) &&
    al_has(smap, al_str(al_head(stk)))) {
    return xal_xif_mark_syms(
      al_tail(stk),
      smap,
      al_put(acc, al_str(al_head(stk)), true),
      al_fx_add(n, int64_t{1})
    );
  } else {
    return xal_xif_mark_syms(al_tail(stk), smap, acc, al_fx_add(n, int64_t{1}));
  }
}

/// A name set holding a list's names and a set's keys.
[[nodiscard]] XalStrset xal_xif_union_keys(XalStrlist xs, XalStrset set) {
  if (al_is_null(xs)) {
    return set;
  } else {
    return xal_xif_union_keys(al_tail(xs), al_put(set, al_head(xs), true));
  }
}

/// Only the `(xif-meta ...)` items module `self`'s compile receives grouped by producer (or "" when none), the input of interface phase 2.
[[nodiscard]] std::string xal_xif_meta_text_for(int64_t self, std::string cbin, std::string pbin, std::string ibin, std::vector<AlVal> ictx) {
  return xal_t21a_meta_text_for(al_at_c<0>(xal_xif_mods_for(self, cbin, pbin, ibin, ictx)), ictx);
}

/// Phase-2 sibling items for module `self`. While some unit's isolated interface still names a sibling newtype without
/// the t21 marker only its own phase-2 re-derivation adds (`xal-t21a-any-pending-p`), those producers' groups are
/// marked as this build's own (`xal-t21a-relax-pending`), so mutually dependent units refine in the same round; the
/// strict producer check still runs on the final interfaces every object compile reads (fail closed).
[[nodiscard]] std::string xal_xif_meta_text_refine(int64_t self, std::string cbin, std::string pbin, std::string ibin, std::vector<AlVal> ictx) {
  return xal_xif_meta_text_for(
    self,
    cbin,
    pbin,
    ibin,
    al_if(al_truthy(xal_t21a_any_pending_p(ictx)), [&]() { return xal_t21a_relax_pending(ictx); }, [&]() { return ictx; })
  );
}

/// Interface item text for module `self` (or "" when it references no sibling interface names)
[[nodiscard]] std::string xal_xif_text_for(int64_t self, std::string cbin, std::string pbin, std::string ibin, std::vector<AlVal> ictx) {
  return xal_xif_text_of(xal_xif_mods_for(self, cbin, pbin, ibin, ictx), cbin, ictx);
}

/// Interface item text grouped by producer with `(xif-unit ...)` boundaries, from an already computed `xal-xif-mods-for` result.
[[nodiscard]] std::string xal_xif_text_of(std::vector<AlVal> ms, std::string cbin, std::vector<AlVal> ictx) {
  const auto mods = al_at_c<0>(ms);
  const auto snames = al_at_c<1>(ms);
  const auto ustd = xal_xif_ustd_scan(cbin, int64_t{0}, al_len(cbin), al_at_c<4>(ictx), AlMap{});
  if ((xal_list_len(al_map_keys(mods)) == int64_t{0}) &&
    al_is_null(snames) &&
    (xal_list_len(al_map_keys(ustd)) == int64_t{0})) {
    return "";
  } else {
    return xal_t21a_text_of(mods, snames, ustd, ictx);
  }
}

/// Drop extern entries shadowed by a unit's own XIF1-declared generated or typed definitions.
template <typename V = AlVal>
[[nodiscard]] std::vector<std::pair<std::string, V>> xal_xif_drop_self(std::vector<std::pair<std::string, V>> exts, XalStrset self_names, std::vector<std::pair<std::string, V>> acc) {
  if (al_list_empty(exts)) {
    return al_reverse(acc);
  } else {
    return xal_xif_drop_self(
      al_tail(exts),
      self_names,
      al_if(al_has(self_names, al_head(al_head(exts))), [&]() { return acc; }, [&]() { return al_cons(al_head(exts), acc); })
    );
  }
}

/// Combine per-unit structural declaration hashes into one manifest-wide hash for cache coherence.
[[nodiscard]] std::string xal_collect_global_decls_h16(XalVeclist sums, bool has_any, XalStrlist acc) {
  if (al_is_null(sums)) {
    if (has_any) {
      return xal_hash16_multi(al_reverse(acc));
    } else {
      return "";
    }
  } else {
    const auto dbin = al_at_c<7>(al_head(sums));
    return xal_collect_global_decls_h16(
      al_tail(sums),
      (has_any || (al_len(dbin) > int64_t{0})),
      al_cons(dbin, acc)
    );
  }
}

