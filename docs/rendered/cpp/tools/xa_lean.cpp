// [Alien pure view (cpp) | 38 fns, 0 structs | 19 effectful]
// effects: sys-exec=6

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
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
inline std::string al_format_sexp(const AlVal&) { return {}; }
inline AlVal al_print(const AlVal&) { return nullptr; }
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
inline std::vector<AlVal> al_try_parse_lisp(const std::string&) { return {}; }
inline std::string al_read_file(const std::string&) { return {}; }
inline AlVal al_write_file(const std::string&, const std::string&) { return nullptr; }
inline std::vector<AlVal> al_sys_exec(const AlVal&, const std::string&) { return {}; }
inline int64_t al_sys_time_ns() { return 0; }
inline AlVal al_sys_stat(const std::string&) { return nullptr; }
inline std::vector<std::string> al_sys_argv() { return {}; }

[[nodiscard]] XalRespair xal_parse_args_loop(XalStrlist args, std::unordered_map<std::string, AlVal> opts);
[[nodiscard]] std::optional<std::string> xal_check_no_alien_s_flags(std::unordered_map<std::string, AlVal> opts);
[[nodiscard]] AlVal xal_source_paths(auto srcs, auto acc);
[[nodiscard]] AlVal xal_safe_write_out(std::string out_path, std::string text, auto inputs);
[[nodiscard]] AlVal xal_safe_read_file(std::string path);

/// Count CPUs visible to this process, not the caller's OpenMP thread request. Fall back to serial if unknown.
// local
// effects: (!fs-ro !exec !try)
[[nodiscard]] int64_t xal_st_cpus() {
  if (!al_truthy(xal_executable_p("/usr/bin/nproc"))) {
    return int64_t{1};
  } else {
    const auto ex = al_sys_exec(al_list("/bin/sh", "-c", "unset OMP_NUM_THREADS OMP_THREAD_LIMIT; exec /usr/bin/nproc"), "");
    const auto raw = xal_trim_right(al_nth(int64_t{1}, ex));
    const auto nbytes = al_len(raw);
    if ((al_head(ex) == int64_t{0}) &&
      (nbytes > int64_t{0}) &&
      (nbytes <= int64_t{9}) &&
      al_truthy(xal_all_digits(raw, int64_t{0}, nbytes))) {
      const auto n = al_int(raw);
      if (n > int64_t{0}) {
        return n;
      } else {
        return int64_t{1};
      }
    } else {
      return int64_t{1};
    }
  }
}

/// Resolves Lean, selects serial or parallel self-test execution, and prints the summary banner with elapsed time.
// effects: (!io !fs !exec !actors !try)
[[nodiscard]] int64_t xal_run_self_test_in(std::unordered_map<std::string, AlVal> opts, std::string tmp_dir) {
  const auto t0 = al_sys_time_ns();
  const auto explicit_ = al_map_get_or(opts, "lean", nullptr);
  const auto lean_bin = xal_resolve_lean(explicit_);
  if ((!al_is_null(explicit_)) && al_is_null(lean_bin)) {
    return xal_err(al_cat("explicit --lean binary not found or not executable: ", al_str(explicit_)));
  } else {
    const auto cpus = al_if(al_is_null(lean_bin), [&]() { return int64_t{1}; }, [&]() { return xal_st_cpus(); });
    const auto cap = ((cpus >= int64_t{48}) ? int64_t{16} : int64_t{8});
    const auto njobs = xal_min2(cpus, xal_min2(cap, al_map_get_or(opts, "jobs", int64_t{12})));
    const auto threads = xal_min2(int64_t{3}, al_fx_div(xal_min2(int64_t{24}, cpus), njobs));
    const auto pre_ok = al_and(
      xal_st_prelude_opaque(),
      [&]() -> AlVal {
        return al_and(xal_st_t18c_lean_erasure(), [&]() -> AlVal { return xal_st_mv_boxing(); });
      }
    );
    const auto res = al_if(al_truthy(pre_ok), [&]() { return xal_run_self_test_suites(lean_bin, tmp_dir, njobs, threads); }, [&]() { return al_cons(nullptr, int64_t{0}); });
    const auto as_res = al_if(al_truthy(pre_ok), [&]() { return xal_st_run_alien_s(lean_bin, tmp_dir); }, [&]() { return al_cons(nullptr, int64_t{0}); });
    const auto all_ok = al_and(al_head(res), [&]() -> AlVal { return al_head(as_res); });
    const auto skips = al_fx_add(al_tail(res), al_tail(as_res));
    const auto ms = xal_format_ms((al_sys_time_ns() - t0));
    (void)(al_print(al_cat("SELF-TEST ", [&]() -> AlVal {
      if (!al_truthy(all_ok)) {
        return "FAILED";
      } else if (skips > int64_t{0}) {
        return al_cat("PASSED WITH ", al_str(skips), " SKIPPED CHECKS (suite-level; lean not found; not counted as PASS)");
      } else {
        return "ALL PASSED";
      }
    }(), " in ", ms, " ms")));
    if (al_truthy(all_ok)) {
      return int64_t{0};
    } else {
      return int64_t{1};
    }
  }
}

/// Creates a private `0700` temp directory via `mktemp -d`, runs the self-test under `xa-try`, and cleans up unconditionally.
// effects: (!io !fs !exec !actors !try)
[[nodiscard]] AlVal xal_run_self_test(auto opts) {
  const auto ex = al_sys_exec(al_list(
    "/bin/sh",
    "-c",
    "umask 077 && exec /usr/bin/mktemp -d \"$1\"",
    "_",
    "/tmp/alien-lean-test.XXXXXXXX"
  ), "");
  const auto tmp_dir = xal_trim_right(al_nth(int64_t{1}, ex));
  if ((!(al_head(ex) == int64_t{0})) || (al_len(tmp_dir) == int64_t{0})) {
    return xal_err("could not create private Lean self-test directory");
  } else {
    const auto result = al_try([=]() -> AlVal {
      return xal_run_self_test_in(al_narrow<std::unordered_map<std::string, AlVal>>(opts), tmp_dir);
    });
    const auto cleanup = al_sys_exec(al_list("/usr/bin/rm", "-rf", "--", tmp_dir), "");
    if (!(al_head(cleanup) == int64_t{0})) {
      return xal_err("could not remove private Lean self-test directory");
    } else if (al_eq(al_at_c<0>(result), al_sym("ok"))) {
      return al_at_c<1>(result);
    } else {
      return xal_err(al_cat("Lean self-test failed: ", al_format_sexp(al_at_c<1>(result))));
    }
  }
}

/// Prints the `alien-lean` CLI usage summary and flags to stdout and returns exit code 0.
// effects: !io
[[nodiscard]] AlVal xal_print_help() {
  (void)(al_print("Alien -> Lean 4 Mechanized Pure AST & Typed Alien-S Extractor"));
  (void)(al_print(""));
  (void)(al_print("Usage: alien-lean [options]"));
  (void)(al_print("  --file <in.aln>                  Input source file to translate"));
  (void)(al_print("  --out <out.lean>                 Output Lean 4 file path (default: stdout)"));
  (void)(al_print("  --module <Name>                  Lean 4 namespace name (default: AlienExtracted / AlienSExtracted)"));
  (void)(al_print("  --roots <a,b,...>                Extract only these definitions and their callees"));
  (void)(al_print("  --emit-prelude                   Emit standalone shared prelude module"));
  (void)(al_print("  --import-prelude                 Import shared prelude instead of inlining it"));
  (void)(al_print("  --alien-s                        Extract Typed Alien-S (freestanding / runtime leaves)"));
  (void)(al_print("  --source <path[:defs]>           Repeatable Typed Alien-S source file or quoted-def spec"));
  (void)(al_print("  --quoted-def <d1,d2,...>         Repeatable quoted-def list for --alien-s --file"));
  (void)(al_print("  --standalone-leaves              Runtime-leaf mode (no struct-layout/call-leaf, >6 ABI words)"));
  (void)(al_print("  --prelude-module <Mod>           Custom prelude module name (requires --alien-s --import-prelude)"));
  (void)(al_print("  --mmio-model <trace|ram>         MMIO model for --alien-s (default: trace)"));
  (void)(al_print("  --isa-oracle <x86-64|aarch64>    Enable privileged ISA oracle for --alien-s"));
  (void)(al_print("  --model-unchecked-as-checked     Opt-in modeling of at-unchecked as checked Slice.load 1"));
  (void)(al_print("  --check                          Compare generated output byte-for-byte with existing --out"));
  (void)(al_print("  --verify-lean                    Verify emitted Lean 4 with lean -DwarningAsError=true"));
  (void)(al_print("  --lean <path>                    Explicit lean4 binary path for --self-test / --verify-lean"));
  (void)(al_print("  --jobs <N>                       Requested Lean workers for --self-test (1..16)"));
  (void)(al_print("  --stats                          Print stats line"));
  (void)(al_print("  --self-test                      Extract suite & verify live with Lean 4 kernel (0 sorry)"));
  (void)(al_print("  --help, -h                       Show this help message"));
  return int64_t{0};
}

/// Default to a wide-host worker request; execution applies the affinity and thread caps.
[[nodiscard]] std::unordered_map<std::string, AlVal> xal_default_opts() {
  return al_put(al_put(AlMap{}, "module", "AlienExtracted"), "jobs", int64_t{12});
}

/// Consumes a required string argument following a CLI flag and resumes argument parsing.
[[nodiscard]] XalRespair xal_take_str(std::string flag, XalStrlist rest, std::unordered_map<std::string, AlVal> opts, std::string key) {
  if (al_is_null(rest)) {
    return al_cons(nullptr, al_cat("missing value for ", flag));
  } else {
    return xal_parse_args_loop(al_tail(rest), al_put(opts, key, al_head(rest)));
  }
}

/// Consumes a repeatable string argument and appends it to list `key` in `opts`.
// local
[[nodiscard]] XalRespair xal_take_list(std::string flag, XalStrlist rest, std::unordered_map<std::string, AlVal> opts, std::string key) {
  if (al_is_null(rest)) {
    return al_cons(nullptr, al_cat("missing value for ", flag));
  } else {
    const auto cur = al_map_get_or(opts, key, nullptr);
    return xal_parse_args_loop(
      al_tail(rest),
      al_put(opts, key, xal_append_fast(cur, al_list(al_head(rest))))
    );
  }
}

/// Tail-recursively parses an integer in 1..16 without BigInt allocation (fails closed as soon as acc > 16).
// local
[[nodiscard]] std::optional<int64_t> xal_parse_jobs_loop(std::string s, int64_t i, int64_t n, int64_t acc) {
  if (acc > int64_t{16}) {
    return std::nullopt;
  } else if (i >= n) {
    if (acc >= int64_t{1}) {
      return acc;
    } else {
      return std::nullopt;
    }
  } else {
    const auto c = al_at(s, i);
    if ((c >= int64_t{48}) && (c <= int64_t{57})) {
      return xal_parse_jobs_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        al_fx_add(al_fx_mul(acc, int64_t{10}), al_fx_sub(c, int64_t{48}))
      );
    } else {
      return std::nullopt;
    }
  }
}

/// Parses and bounds-checks the `--jobs` worker count string as an integer in `1..16`.
[[nodiscard]] std::optional<int64_t> xal_parse_jobs_str(std::string s) {
  const auto n = al_len(s);
  if (n == int64_t{0}) {
    return std::nullopt;
  } else {
    return xal_parse_jobs_loop(s, int64_t{0}, n, int64_t{0});
  }
}

/// Consumes and validates the `--jobs` flag value, returning exit code 2 on missing or out-of-range values.
[[nodiscard]] XalRespair xal_take_jobs(XalStrlist rest, std::unordered_map<std::string, AlVal> opts) {
  if (al_is_null(rest)) {
    return al_cons(nullptr, al_cons("missing value for --jobs", int64_t{2}));
  } else {
    const auto v = xal_parse_jobs_str(al_head(rest));
    if (al_is_null(v)) {
      return al_cons(nullptr, al_cons(al_cat("invalid --jobs value (expected integer 1..16): ", al_head(rest)), int64_t{2}));
    } else {
      return xal_parse_args_loop(al_tail(rest), al_put(opts, "jobs", v));
    }
  }
}

/// Tail-recursively parses `alien-lean` CLI flags into an options map or an error diagnostic.
[[nodiscard]] XalRespair xal_parse_args_loop(XalStrlist args, std::unordered_map<std::string, AlVal> opts) {
  if (al_is_null(args)) {
    return al_cons(true, opts);
  } else {
    const auto a = al_head(args);
    const auto rest = al_tail(args);
    if (al_equal(a, "--help") || al_equal(a, "-h")) {
      return xal_parse_args_loop(rest, al_put(opts, "help", true));
    } else if (al_equal(a, "--file")) {
      return xal_take_str(a, rest, opts, "file");
    } else if (al_equal(a, "--out")) {
      return xal_take_str(a, rest, opts, "out");
    } else if (al_equal(a, "--module")) {
      if (al_is_null(rest)) {
        return al_cons(nullptr, "missing value for --module");
      } else {
        return xal_parse_args_loop(
          al_tail(rest),
          al_put(al_put(opts, "module", al_head(rest)), "module-set", true)
        );
      }
    } else if (al_equal(a, "--roots")) {
      return xal_take_str(a, rest, opts, "roots");
    } else if (al_equal(a, "--emit-prelude")) {
      return xal_parse_args_loop(rest, al_put(opts, "emit-prelude", true));
    } else if (al_equal(a, "--import-prelude")) {
      return xal_parse_args_loop(rest, al_put(opts, "import-prelude", true));
    } else if (al_equal(a, "--alien-s")) {
      return xal_parse_args_loop(rest, al_put(opts, "alien-s", true));
    } else if (al_equal(a, "--source")) {
      return xal_take_list(a, rest, opts, "sources");
    } else if (al_equal(a, "--quoted-def")) {
      return xal_take_list(a, rest, opts, "quoted-defs");
    } else if (al_equal(a, "--standalone-leaves")) {
      return xal_parse_args_loop(rest, al_put(opts, "standalone-leaves", true));
    } else if (al_equal(a, "--prelude-module")) {
      return xal_take_str(a, rest, opts, "prelude-module");
    } else if (al_equal(a, "--mmio-model")) {
      return xal_take_str(a, rest, opts, "mmio-model");
    } else if (al_equal(a, "--isa-oracle")) {
      return xal_take_str(a, rest, opts, "isa-oracle");
    } else if (al_equal(a, "--model-unchecked-as-checked")) {
      return xal_parse_args_loop(rest, al_put(opts, "model-unchecked", true));
    } else if (al_equal(a, "--check")) {
      return xal_parse_args_loop(rest, al_put(opts, "check", true));
    } else if (al_equal(a, "--verify-lean")) {
      return xal_parse_args_loop(rest, al_put(opts, "verify-lean", true));
    } else if (al_equal(a, "--lean")) {
      return xal_take_str(a, rest, opts, "lean");
    } else if (al_equal(a, "--jobs")) {
      return xal_take_jobs(rest, opts);
    } else if (al_equal(a, "--stats")) {
      return xal_parse_args_loop(rest, al_put(opts, "stats", true));
    } else if (al_equal(a, "--self-test")) {
      return xal_parse_args_loop(rest, al_put(opts, "self-test", true));
    } else if (al_equal(a, "--")) {
      if (al_is_null(rest)) {
        return al_cons(true, opts);
      } else {
        return al_cons(nullptr, al_cat("unexpected argument after --: ", al_head(rest)));
      }
    } else {
      return al_cons(nullptr, al_cat("unknown argument: ", a));
    }
  }
}

/// Formats the single-line `LEAN defuns=... pure_ok=... lean_lines=... ms=...` metrics output for `--stats`.
[[nodiscard]] AlVal xal_format_stats(auto dcnt, auto pure_ok, auto lcnt, auto ms) {
  return al_cat("LEAN defuns=", al_str(dcnt), " pure_ok=", (al_truthy(pure_ok) ? "t" : "nil"), " lean_lines=", al_str(lcnt), " ms=", al_str(ms));
}

/// Splits a comma-separated CLI value into non-empty tokens.
// local
[[nodiscard]] std::vector<std::string> xal_split_commas(std::string s, int64_t i, int64_t start, std::vector<std::string> acc) {
  if (i == al_len(s)) {
    return al_reverse(al_if((i > start), [&]() { return al_cons(al_sub(s, start, i), acc); }, [&]() { return acc; }));
  } else if (al_at(s, i) == int64_t{44}) {
    return xal_split_commas(
      s,
      al_fx_add(i, int64_t{1}),
      al_fx_add(i, int64_t{1}),
      al_if((i > start), [&]() { return al_cons(al_sub(s, start, i), acc); }, [&]() { return acc; })
    );
  } else {
    return xal_split_commas(s, al_fx_add(i, int64_t{1}), start, acc);
  }
}

/// Flattens repeatable `--quoted-def <d1,d2,...>` entries into an ordered list of names, failing on empty entries.
// local
[[nodiscard]] XalRespair xal_as_flatten_qdefs(std::vector<std::string> raws, std::vector<std::string> acc) {
  if (al_list_empty(raws)) {
    return al_cons(true, acc);
  } else {
    const auto parts = xal_split_commas(al_head(raws), int64_t{0}, int64_t{0}, {});
    if (al_list_empty(parts)) {
      return al_cons(nullptr, "--quoted-def requires at least one definition name");
    } else {
      return xal_as_flatten_qdefs(al_tail(raws), xal_append_fast(acc, parts));
    }
  }
}

/// Finds the last occurrence of byte `b` in string `s`, or `-1` if absent.
// local
[[nodiscard]] int64_t xal_as_rfind_byte(std::string s, int64_t i, int64_t b) {
  if (i < int64_t{0}) {
    return int64_t{-1};
  } else if (al_at(s, i) == b) {
    return i;
  } else {
    return xal_as_rfind_byte(s, al_fx_sub(i, int64_t{1}), b);
  }
}

/// Parses one `--source <path>` or `--source <path>:<d1,d2,...>` spec into `(cons path qdef-list)`.
/// Colons inside directory components (before the last `/`) are preserved as part of the path.
// local
[[nodiscard]] XalRespair xal_as_parse_source_spec(std::string spec) {
  const auto n = al_len(spec);
  const auto col = xal_as_rfind_byte(spec, al_fx_sub(n, int64_t{1}), int64_t{58});
  const auto sl = xal_as_rfind_byte(spec, al_fx_sub(n, int64_t{1}), int64_t{47});
  if ((col < int64_t{0}) || (col < sl)) {
    if (n == int64_t{0}) {
      return al_cons(nullptr, "empty --source path");
    } else {
      return al_cons(true, al_cons(spec, nullptr));
    }
  } else {
    const auto p = al_sub(spec, int64_t{0}, col);
    const auto ds = xal_split_commas(
      al_sub(spec, al_fx_add(col, int64_t{1}), n),
      int64_t{0},
      int64_t{0},
      {}
    );
    if (al_len(p) == int64_t{0}) {
      return al_cons(nullptr, al_cat("empty path in --source ", spec));
    } else if (al_list_empty(ds)) {
      return al_cons(nullptr, al_cat("empty quoted-def list in --source ", spec));
    } else {
      return al_cons(true, al_cons(p, ds));
    }
  }
}

/// Returns directory prefix of `path` (`"."` when `path` has no `/`).
// local
[[nodiscard]] std::string xal_as_dirname(std::string path) {
  const auto sl = xal_as_rfind_byte(path, al_fx_sub(al_len(path), int64_t{1}), int64_t{47});
  if (sl < int64_t{0}) {
    return ".";
  } else if (sl == int64_t{0}) {
    return "/";
  } else {
    return al_sub(path, int64_t{0}, sl);
  }
}

/// Loads and parses Typed Alien-S forms from one `(path . qdefs)` entry.
// local
// effects: (!fs-ro !try)
[[nodiscard]] XalRespair xal_as_load_one_source(std::string path, std::vector<std::string> qdefs, bool standalone_p) {
  if (!al_truthy(xal_regular_file_p(path))) {
    return al_cons(nullptr, al_cat("input file not found: ", path));
  } else {
    const auto rd = xal_safe_read_file(path);
    if (al_is_null(al_head(rd))) {
      return rd;
    } else {
      const auto pr = al_try_parse_lisp(al_tail(rd));
      if (!(al_eq(al_at_c<0>(pr), al_sym("ok")))) {
        return al_cons(nullptr, al_cat("parse error in ", path, ": ", al_str(al_at_c<1>(pr))));
      } else if (al_truthy(xal_ast_depth_exceeds_p(al_list(al_cons(al_at_c<1>(pr), int64_t{0})), int64_t{2048}))) {
        return al_cons(nullptr, al_cat("parse error in ", path, ": AST nesting depth exceeds maximum (2048)"));
      } else if (al_list_empty(qdefs)) {
        return al_cons(true, al_at_c<1>(pr));
      } else {
        return xal_as_extract_quoted_defs(al_at_c<1>(pr), qdefs, standalone_p);
      }
    }
  }
}

/// Loads all `--source` specs in CLI order and concatenates their extracted Typed Alien-S forms.
/// When a raw spec itself names an existing regular file (including a basename containing `:`), loads it whole.
// local
// effects: (!fs-ro !try)
[[nodiscard]] XalRespair xal_as_load_sources(std::vector<std::string> specs, bool standalone_p, std::vector<AlVal> acc) {
  if (al_list_empty(specs)) {
    return al_cons(true, acc);
  } else {
    const auto raw = al_head(specs);
    return xal_let_ok(
      (sp(al_if(((al_len(raw) > int64_t{0}) && al_truthy(xal_regular_file_p(raw))), [&]() { return al_cons(true, al_cons(raw, nullptr)); }, [&]() { return xal_as_parse_source_spec(raw); })))(fs(xal_as_load_one_source(al_head(sp), al_tail(sp), standalone_p))),
      xal_as_load_sources(al_tail(specs), standalone_p, xal_append_fast(acc, fs))
    );
  }
}

/// Verifies emitted Alien-S Lean source with `lean -DwarningAsError=true` in an isolated private `0700` tmpdir.
// local
// effects: (!fs !exec !try)
[[nodiscard]] XalRespair xal_as_verify_in_tmp(std::string lean_bin, std::string tmp_dir, std::string mod_name, std::string src, bool import_pre, std::string pre_mod, std::optional<std::string> out_path) {
  const auto pre_ok = [&]() -> AlVal {
    if (!import_pre) {
      return al_cons(true, true);
    } else {
      const auto pre_lean = al_cat(tmp_dir, "/", pre_mod, ".lean");
      const auto pre_olean = al_cat(tmp_dir, "/", pre_mod, ".olean");
      const auto pre_src = [&]() -> AlVal {
        if (al_equal(pre_mod, "AlienSModel")) {
          return al_cons(true, xal_as_emit_prelude_standalone("AlienSModel"));
        } else {
          const auto dir = al_if(al_is_null(out_path), [&]() { return "."; }, [&]() { return xal_as_dirname((*out_path)); });
          const auto cand = al_cat(dir, "/", pre_mod, ".lean");
          if (al_truthy(xal_regular_file_p(cand))) {
            return xal_safe_read_file(cand);
          } else {
            return al_cons(nullptr, al_cat("--verify-lean: custom prelude not found at ", cand));
          }
        }
      }();
      if (al_is_null(al_head(pre_src))) {
        return pre_src;
      } else {
        [[maybe_unused]] const auto _w = al_write_file(pre_lean, al_tail(pre_src));
        const auto ex = xal_as_run_lean_strict(lean_bin, tmp_dir, pre_lean, nullptr, pre_olean);
        if ((al_nth(int64_t{0}, ex) == int64_t{0}) && al_truthy(xal_regular_file_p(pre_olean))) {
          return al_cons(true, true);
        } else {
          return al_cons(nullptr, al_cat("prelude verification failed (rc=", al_str(al_nth(int64_t{0}, ex)), "): ", al_nth(int64_t{1}, ex), al_nth(int64_t{2}, ex)));
        }
      }
    }
  }();
  if (al_is_null(al_head(pre_ok))) {
    return pre_ok;
  } else {
    const auto target = al_cat(tmp_dir, "/", mod_name, ".lean");
    [[maybe_unused]] const auto _wt = al_write_file(target, src);
    const auto ex = xal_as_run_lean_strict(lean_bin, tmp_dir, target, import_pre, nullptr);
    const auto rc = al_nth(int64_t{0}, ex);
    const auto out = al_nth(int64_t{1}, ex);
    const auto err = al_nth(int64_t{2}, ex);
    if (!(rc == int64_t{0})) {
      return al_cons(nullptr, al_cat("Lean verification failed (rc=", al_str(rc), "):\n", out, err));
    } else if (!(al_truthy(xal_st_no_sorry_ax_p(out, err)))) {
      return al_cons(nullptr, "Lean verification failed: sorryAx detected");
    } else {
      return al_cons(true, true);
    }
  }
}

/// Allocates a private `0700` temp directory, runs strict Lean 4 verification, and removes the temp directory unconditionally.
// effects: (!fs !exec !try)
[[nodiscard]] XalRespair xal_as_verify_lean(std::unordered_map<std::string, AlVal> opts, std::string mod_name, std::string src, bool import_pre, std::string pre_mod) {
  const auto explicit_ = al_map_get_or(opts, "lean", nullptr);
  const auto lean_bin = xal_resolve_lean(explicit_);
  if (al_is_null(lean_bin)) {
    if (!al_is_null(explicit_)) {
      return al_cons(nullptr, al_cat("explicit --lean binary not found or not executable: ", al_str(explicit_)));
    } else {
      return al_cons(nullptr, "--verify-lean requires a lean binary (pass --lean <path> or install ~/.local/bin/lean)");
    }
  } else {
    const auto ex = al_sys_exec(al_list(
      "/bin/sh",
      "-c",
      "umask 077 && exec /usr/bin/mktemp -d \"$1\"",
      "_",
      "/tmp/alien-s-verify.XXXXXXXX"
    ), "");
    const auto tmp_dir = xal_trim_right(al_nth(int64_t{1}, ex));
    if ((!(al_head(ex) == int64_t{0})) || (al_len(tmp_dir) == int64_t{0})) {
      return al_cons(nullptr, "could not create private --verify-lean temp directory");
    } else {
      const auto res = al_try([=]() -> AlVal {
        return xal_as_verify_in_tmp(
          lean_bin,
          tmp_dir,
          mod_name,
          src,
          import_pre,
          pre_mod,
          al_narrow<std::optional<std::string>>(al_map_get_or(opts, "out", nullptr))
        );
      });
      const auto clean = al_sys_exec(al_list("/usr/bin/rm", "-rf", "--", tmp_dir), "");
      if (!(al_head(clean) == int64_t{0})) {
        return al_cons(nullptr, "could not remove private --verify-lean temp directory");
      } else if (al_eq(al_at_c<0>(res), al_sym("ok"))) {
        return al_at_c<1>(res);
      } else {
        return al_cons(nullptr, al_cat("--verify-lean failed: ", al_format_sexp(al_at_c<1>(res))));
      }
    }
  }
}

/// Finalizes `--alien-s` output: runs `--verify-lean` and `--check` or writes `--out`/stdout and optional `--stats`.
// local
// effects: (!io !fs !exec !try)
[[nodiscard]] int64_t xal_as_finish_output(std::unordered_map<std::string, AlVal> opts, std::string mod_name, std::string res, bool import_pre, std::string pre_mod, std::optional<std::vector<AlVal>> stats, int64_t t0) {
  const auto out_path = al_map_get_or(opts, "out", nullptr);
  const auto check_p = al_map_get_or(opts, "check", nullptr);
  const auto verify_p = al_map_get_or(opts, "verify-lean", nullptr);
  const auto want_stats = al_map_get_or(opts, "stats", nullptr);
  const auto vres = al_if(al_truthy(verify_p), [&]() { return xal_as_verify_lean(opts, mod_name, res, import_pre, pre_mod); }, [&]() { return al_cons(true, true); });
  if (al_is_null(al_head(vres))) {
    return xal_err(al_tail(vres));
  } else if (al_truthy(check_p)) {
    if (al_is_null(out_path)) {
      return xal_err("--check requires --out <existing.lean>");
    } else if (!al_truthy(xal_regular_file_p(out_path))) {
      return xal_err(al_cat("--check target not found: ", out_path));
    } else {
      const auto rd = xal_safe_read_file(out_path);
      if (al_is_null(al_head(rd))) {
        return xal_err(al_tail(rd));
      } else if (!(al_equal(al_tail(rd), res))) {
        return xal_err(al_cat("--check drift detected: ", out_path, " differs from freshly extracted Lean 4"));
      } else {
        return int64_t{0};
      }
    }
  } else {
    const auto st_line = al_if(al_is_null(stats), [&]() { return al_cat("ALIEN-S prelude=1 lines=", al_str(xal_count_lines(res)), " ms=", al_str(xal_ms_since(t0))); }, [&]() { return al_cat("ALIEN-S structs=", al_str(al_at_c<0>(stats)), " leaves=", al_str(al_at_c<1>(stats)), " isr_leaves=", al_str(al_at_c<2>(stats)), " priv_leaves=", al_str(al_at_c<3>(stats)), " lines=", al_str(al_at_c<4>(stats)), " ms=", al_str(xal_ms_since(t0))); });
    const auto inputs = [&]() -> AlVal {
      const auto f = al_map_get_or(opts, "file", nullptr);
      const auto srcs = xal_source_paths(al_map_get_or(opts, "sources", nullptr), nullptr);
      if (al_is_null(f)) {
        return srcs;
      } else {
        return al_cons(f, srcs);
      }
    }();
    if (!al_is_null(out_path)) {
      const auto werr = xal_safe_write_out(out_path, res, inputs);
      if (!al_is_null(werr)) {
        return xal_err(werr);
      } else {
        if (al_truthy(want_stats)) {
          (void)(al_print(st_line));
        }
        return int64_t{0};
      }
    } else {
      (void)(xal_write_stdout(res));
      if (al_truthy(want_stats)) {
        (void)(xal_write_stderr(al_cat(st_line, "\n")));
      }
      return int64_t{0};
    }
  }
}

/// Validates `--alien-s` CLI options and dispatches prelude emission or Typed Alien-S module extraction.
// local
// effects: (!io !fs !exec !try)
[[nodiscard]] int64_t xal_run_alien_s(std::unordered_map<std::string, AlVal> opts) {
  const auto t0 = al_sys_time_ns();
  const auto emit_pre = al_map_get_or(opts, "emit-prelude", nullptr);
  const auto import_pre = al_map_get_or(opts, "import-prelude", nullptr);
  const auto pre_mod_raw = al_map_get_or(opts, "prelude-module", nullptr);
  const auto pre_mod = al_if(al_is_null(pre_mod_raw), [&]() { return "AlienSModel"; }, [&]() { return pre_mod_raw; });
  const auto mod_name = [&]() -> AlVal {
    if (al_truthy(al_map_get_or(opts, "module-set", nullptr))) {
      return al_map_get_or(opts, "module", "AlienSExtracted");
    } else if (al_truthy(emit_pre)) {
      return "AlienSModel";
    } else {
      return "AlienSExtracted";
    }
  }();
  const auto mmio_model = al_map_get_or(opts, "mmio-model", "trace");
  const auto isa_oracle = al_map_get_or(opts, "isa-oracle", nullptr);
  const auto in_file = al_map_get_or(opts, "file", nullptr);
  const auto sources = al_map_get_or(opts, "sources", nullptr);
  const auto qdefs_raw = al_map_get_or(opts, "quoted-defs", nullptr);
  const auto standalone_p = al_map_get_or(opts, "standalone-leaves", nullptr);
  const auto explicit_lean = al_map_get_or(opts, "lean", nullptr);
  if ((!al_is_null(explicit_lean)) && al_is_null(xal_resolve_lean(explicit_lean))) {
    return xal_err(al_cat("explicit --lean binary not found or not executable: ", al_str(explicit_lean)));
  } else if (!al_truthy(xal_as_valid_lean_mod_p(mod_name))) {
    return xal_err(al_cat("invalid Lean --module name: ", mod_name));
  } else if ((!al_is_null(pre_mod_raw)) && (!al_truthy(import_pre))) {
    return xal_err("--prelude-module requires --import-prelude");
  } else if (!al_truthy(xal_as_valid_lean_seg_p(pre_mod))) {
    return xal_err(al_cat("invalid --prelude-module name (single non-keyword identifier required): ", pre_mod));
  } else if (!(al_equal(mmio_model, "trace") || al_equal(mmio_model, "ram"))) {
    return xal_err(al_cat("invalid --mmio-model (expected trace or ram): ", mmio_model));
  } else if ((!al_is_null(isa_oracle)) &&
    (!(al_equal(isa_oracle, "x86-64") || al_equal(isa_oracle, "aarch64")))) {
    return xal_err(al_cat("invalid --isa-oracle (expected x86-64 or aarch64): ", isa_oracle));
  } else if (al_truthy(emit_pre)) {
    if ((!al_is_null(in_file)) || (!al_is_null(sources)) || al_truthy(import_pre)) {
      return xal_err("--emit-prelude cannot be combined with --file, --source, or --import-prelude");
    } else {
      return xal_as_finish_output(
        opts,
        mod_name,
        xal_as_emit_prelude_standalone(mod_name),
        false,
        pre_mod,
        std::nullopt,
        t0
      );
    }
  } else if ((!al_is_null(in_file)) && (!al_is_null(sources))) {
    return xal_err("--file and --source are mutually exclusive");
  } else if ((!al_is_null(sources)) && (!al_is_null(qdefs_raw))) {
    return xal_err("--quoted-def cannot be combined with --source (use --source <path>:<d1,d2>)");
  } else if (al_is_null(in_file) && al_is_null(sources)) {
    return xal_err("--alien-s requires --file <in.aln>, --source <path[:defs]>, or --emit-prelude");
  } else {
    const auto roots_s = al_map_get_or(opts, "roots", nullptr);
    const auto roots = al_if(al_is_null(roots_s), [&]() { return nullptr; }, [&]() { return xal_split_commas(roots_s, int64_t{0}, int64_t{0}, {}); });
    if ((!al_is_null(roots_s)) && al_list_empty(roots)) {
      return xal_err("--roots needs at least one name");
    } else {
      const auto forms_res = [&]() -> AlVal {
        if (!al_is_null(sources)) {
          return xal_as_load_sources(sources, al_truthy(standalone_p), {});
        } else if (al_is_null(qdefs_raw)) {
          return xal_as_load_one_source(in_file, {}, al_truthy(standalone_p));
        } else {
          const auto qf = xal_as_flatten_qdefs(qdefs_raw, {});
          if (al_is_null(al_head(qf))) {
            return qf;
          } else {
            return xal_as_load_one_source(in_file, al_tail(qf), al_truthy(standalone_p));
          }
        }
      }();
      if (al_is_null(al_head(forms_res))) {
        return xal_err(al_tail(forms_res));
      } else {
        const auto cfg = al_put(al_put(al_put(al_put(al_put(al_put(al_put(al_put(AlMap{}, "module", mod_name), "import-prelude", import_pre), "prelude-module", pre_mod), "mmio-model", mmio_model), "isa-oracle", isa_oracle), "standalone-leaves", standalone_p), "model-unchecked", al_map_get_or(opts, "model-unchecked", nullptr)), "roots", roots);
        const auto ares = xal_as_analyze_module(al_tail(forms_res), cfg);
        if (al_is_null(al_head(ares))) {
          return xal_err(al_tail(ares));
        } else {
          const auto em = xal_as_emit_module(al_tail(ares), cfg);
          return xal_as_finish_output(
            opts,
            mod_name,
            al_at_c<0>(em),
            al_truthy(import_pre),
            pre_mod,
            al_at_c<1>(em),
            t0
          );
        }
      }
    }
  }
}

/// Parses for `--roots` slicing: depth and f64 checks run now, the non-UTF-8 check after pruning (xal-roots-prune).
// local
[[nodiscard]] XalRespair xal_parse_lisp_for_roots(std::string src) {
  const auto r = al_try_parse_lisp(src);
  if (!(al_eq(al_at_c<0>(r), al_sym("ok")))) {
    return al_cons(nullptr, al_cat("parse error: ", al_str(al_at_c<1>(r))));
  } else if (al_truthy(xal_ast_depth_exceeds_p(al_list(al_cons(al_at_c<1>(r), int64_t{0})), int64_t{2048}))) {
    return al_cons(nullptr, "AST nesting depth exceeds maximum (2048)");
  } else if (al_truthy(xal_has_f64_p(al_list(al_at_c<1>(r))))) {
    return al_cons(nullptr, "float literal is not modelled by the Lean extractor (f64 values are unmodelled; extraction fails closed)");
  } else {
    return al_cons(true, al_at_c<1>(r));
  }
}

/// Returns an error message when `--self-test` is combined with extraction or `--alien-s` options (only `--lean` and `--jobs` are allowed).
// local
[[nodiscard]] std::optional<std::string> xal_check_self_test_conflicts(std::unordered_map<std::string, AlVal> opts) {
  if (al_truthy(al_map_get_or(opts, "file", nullptr)) ||
    al_truthy(al_map_get_or(opts, "out", nullptr)) ||
    al_truthy(al_map_get_or(opts, "module-set", nullptr)) ||
    al_truthy(al_map_get_or(opts, "roots", nullptr)) ||
    al_truthy(al_map_get_or(opts, "emit-prelude", nullptr)) ||
    al_truthy(al_map_get_or(opts, "import-prelude", nullptr)) ||
    al_truthy(al_map_get_or(opts, "alien-s", nullptr)) ||
    al_truthy(al_map_get_or(opts, "stats", nullptr)) ||
    al_truthy(xal_check_no_alien_s_flags(opts))) {
    return "--self-test cannot be combined with extraction options (only --lean and --jobs are allowed)";
  } else {
    return std::nullopt;
  }
}

/// Returns an error message if any `--alien-s`-only option was passed without `--alien-s`.
// local
[[nodiscard]] std::optional<std::string> xal_check_no_alien_s_flags(std::unordered_map<std::string, AlVal> opts) {
  if (!(al_is_null(al_map_get_or(opts, "sources", nullptr)))) {
    return "--source requires --alien-s";
  } else if (!(al_is_null(al_map_get_or(opts, "quoted-defs", nullptr)))) {
    return "--quoted-def requires --alien-s";
  } else if (al_truthy(al_map_get_or(opts, "standalone-leaves", nullptr))) {
    return "--standalone-leaves requires --alien-s";
  } else if (!(al_is_null(al_map_get_or(opts, "prelude-module", nullptr)))) {
    return "--prelude-module requires --alien-s";
  } else if (!(al_is_null(al_map_get_or(opts, "mmio-model", nullptr)))) {
    return "--mmio-model requires --alien-s";
  } else if (!(al_is_null(al_map_get_or(opts, "isa-oracle", nullptr)))) {
    return "--isa-oracle requires --alien-s";
  } else if (al_truthy(al_map_get_or(opts, "model-unchecked", nullptr))) {
    return "--model-unchecked-as-checked requires --alien-s";
  } else if (al_truthy(al_map_get_or(opts, "check", nullptr))) {
    return "--check requires --alien-s";
  } else if (al_truthy(al_map_get_or(opts, "verify-lean", nullptr))) {
    return "--verify-lean requires --alien-s";
  } else {
    return std::nullopt;
  }
}

/// Return true when `p` contains ASCII control bytes unsafe in file paths.
// local
[[nodiscard]] bool xal_path_bad_ctrl_p(std::string p, int64_t i, int64_t n) {
  if (i >= n) {
    return false;
  } else if (al_truthy([&]() -> AlVal {
    const auto c = al_at(p, i);
    return ((c < int64_t{32}) || (c == int64_t{127}));
  }())) {
    return true;
  } else {
    return xal_path_bad_ctrl_p(p, al_fx_add(i, int64_t{1}), n);
  }
}

/// Strip trailing slashes from a path while preserving `"/"`.
// local
[[nodiscard]] std::string xal_strip_slashes(std::string p, int64_t n) {
  if ((n > int64_t{1}) && (al_at(p, al_fx_sub(n, int64_t{1})) == int64_t{47})) {
    return xal_strip_slashes(p, al_fx_sub(n, int64_t{1}));
  } else {
    return al_sub(p, int64_t{0}, n);
  }
}

/// Walk every prefix component of `p` via `sys-lstat` and return the first symlinked prefix, or nil.
// local
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xal_out_symlink_hit_loop(std::string p, int64_t i, int64_t n) {
  if (i > n) {
    return nullptr;
  } else if ((i < n) && (!(al_at(p, i) == int64_t{47}))) {
    return xal_out_symlink_hit_loop(p, al_fx_add(i, int64_t{1}), n);
  } else {
    const auto pfx = al_sub(p, int64_t{0}, i);
    if ((al_len(pfx) == int64_t{0}) || al_equal(pfx, ".") || al_equal(pfx, "..")) {
      return xal_out_symlink_hit_loop(p, al_fx_add(i, int64_t{1}), n);
    } else {
      const auto lr = al_try([=]() -> AlVal {
        return sys_lstat(pfx);
      });
      const auto st = al_if((al_is_vec(lr) && al_eq(al_at_c<0>(lr), al_sym("ok"))), [&]() { return al_at_c<1>(lr); }, [&]() { return nullptr; });
      if ((!al_is_null(st)) && ((al_nth(int64_t{2}, st) & int64_t{61440}) == int64_t{40960})) {
        return pfx;
      } else {
        return xal_out_symlink_hit_loop(p, al_fx_add(i, int64_t{1}), n);
      }
    }
  }
}

/// Return true when two existing paths refer to the same file (via fast stat pre-filter plus `-ef`).
// local
// effects: (!fs-ro !exec !try)
[[nodiscard]] bool xal_same_file_p(std::string a, std::string b) {
  const auto ra = al_try([=]() -> AlVal {
    return al_sys_stat(a);
  });
  const auto rb = al_try([=]() -> AlVal {
    return al_sys_stat(b);
  });
  const auto sa = al_if((al_is_vec(ra) && al_eq(al_at_c<0>(ra), al_sym("ok"))), [&]() { return al_at_c<1>(ra); }, [&]() { return nullptr; });
  const auto sb = al_if((al_is_vec(rb) && al_eq(al_at_c<0>(rb), al_sym("ok"))), [&]() { return al_at_c<1>(rb); }, [&]() { return nullptr; });
  if (al_is_null(sa) || al_is_null(sb)) {
    return false;
  } else if ((!(al_equal(al_nth(int64_t{0}, sa), al_nth(int64_t{0}, sb)))) ||
    (!(al_equal(al_nth(int64_t{1}, sa), al_nth(int64_t{1}, sb)))) ||
    (!(al_nth(int64_t{2}, sa) == al_nth(int64_t{2}, sb)))) {
    return false;
  } else if (al_equal(a, b)) {
    return true;
  } else {
    return (al_head(al_sys_exec(al_list("/bin/sh", "-c", "[ \"$1\" -ef \"$2\" ]", "_", a, b), "")) == int64_t{0});
  }
}

/// Check whether `out-path` aliases any input path in `inputs`.
// local
// effects: (!fs-ro !exec !try)
[[nodiscard]] bool xal_aliases_any_p(std::string out_path, auto inputs) {
  if (al_is_null(inputs)) {
    return false;
  } else if (al_is_str(al_head(inputs)) && xal_same_file_p(out_path, al_head(inputs))) {
    return true;
  } else {
    return xal_aliases_any_p(out_path, al_tail(inputs));
  }
}

/// Validate `--out` against control bytes, symlinks, input aliasing, directories, and non-regular files (e.g. FIFOs); return error string or nil.
// local
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xal_validate_out_path(auto out_path, auto inputs) {
  if (al_is_null(out_path)) {
    return nullptr;
  } else if ((al_len(out_path) == int64_t{0}) ||
    xal_path_bad_ctrl_p(al_narrow<std::string>(out_path), int64_t{0}, al_len(out_path))) {
    return al_cat("invalid --out path: ", out_path);
  } else {
    const auto p = xal_strip_slashes(al_narrow<std::string>(out_path), al_len(out_path));
    const auto shit = xal_out_symlink_hit_loop(
      p,
      (((al_len(p) > int64_t{0}) && (al_at_c<0>(p) == int64_t{47})) ? int64_t{1} : int64_t{0}),
      al_len(p)
    );
    if (!al_is_null(shit)) {
      return al_cat("Security error: refusing symlinked --out path: ", shit);
    } else if (xal_aliases_any_p(al_narrow<std::string>(out_path), inputs)) {
      return al_cat("refusing to overwrite input file: ", out_path);
    } else {
      const auto sr = al_try([=]() -> AlVal {
        return al_sys_stat(out_path);
      });
      const auto st = al_if((al_is_vec(sr) && al_eq(al_at_c<0>(sr), al_sym("ok"))), [&]() { return al_at_c<1>(sr); }, [&]() { return nullptr; });
      if (al_is_null(st)) {
        return nullptr;
      } else if (al_truthy(al_nth(int64_t{3}, st))) {
        return al_cat("--out path is a directory: ", out_path);
      } else if ((!((al_nth(int64_t{2}, st) & int64_t{61440}) == int64_t{32768})) &&
        (!(al_equal(out_path, "/dev/null")))) {
        return al_cat("--out path is not a regular file: ", out_path);
      } else {
        return nullptr;
      }
    }
  }
}

/// Extract path portion from `--source <path[:defs]>` entries for output alias checking (matching `xal-as-parse-source-spec`).
// local
[[nodiscard]] AlVal xal_source_paths(auto srcs, auto acc) {
  if (al_is_null(srcs)) {
    return al_reverse(acc);
  } else {
    const auto s = al_head(srcs);
    const auto n = al_len(s);
    const auto c = xal_as_rfind_byte(s, al_fx_sub(n, int64_t{1}), int64_t{58});
    const auto sl = xal_as_rfind_byte(s, al_fx_sub(n, int64_t{1}), int64_t{47});
    const auto p = al_if(((c > int64_t{0}) && (c > sl)), [&]() { return al_sub(s, int64_t{0}, c); }, [&]() { return s; });
    return xal_source_paths(al_tail(srcs), al_cons(p, al_cons(s, acc)));
  }
}

/// Write `text` to `out-path` after validating safety, returning nil on success or an error message string.
// local
// effects: (!fs !fs-ro !exec !try)
[[nodiscard]] AlVal xal_safe_write_out(std::string out_path, std::string text, auto inputs) {
  const auto oerr = xal_validate_out_path(out_path, inputs);
  if (!al_is_null(oerr)) {
    return oerr;
  } else {
    const auto wr = al_try([=]() -> AlVal {
      return al_write_file(out_path, text);
    });
    if (al_is_vec(wr) && al_eq(al_at_c<0>(wr), al_sym("ok"))) {
      return nullptr;
    } else {
      return al_cat("cannot write output file: ", out_path);
    }
  }
}

/// Read `path` under `xa-try`, returning `(cons t content)` or `(cons nil err-msg)`.
// local
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xal_safe_read_file(std::string path) {
  const auto rd = al_try([=]() -> AlVal {
    return al_read_file(path);
  });
  if (al_is_vec(rd) && al_eq(al_at_c<0>(rd), al_sym("ok"))) {
    return al_cons(true, al_at_c<1>(rd));
  } else {
    return al_cons(nullptr, al_cat("cannot read file: ", path));
  }
}

/// Reads an Alien source file, extracts it to Lean 4, writes to `--out` or stdout, and optionally prints stats.
// effects: (!io !fs !exec !try)
[[nodiscard]] int64_t xal_run_extract_file(std::unordered_map<std::string, AlVal> opts) {
  const auto in_path = al_map_get_or(opts, "file", nullptr);
  const auto out_path = al_map_get_or(opts, "out", nullptr);
  const auto oerr = al_if(al_is_null(in_path), [&]() { return nullptr; }, [&]() { return xal_validate_out_path(out_path, al_list(in_path)); });
  if (al_is_null(in_path)) {
    return xal_err("missing --file <in.aln> (or pass --self-test / --help)");
  } else if (!al_truthy(xal_regular_file_p(in_path))) {
    return xal_err(al_cat("input file not found: ", in_path));
  } else if (!al_is_null(oerr)) {
    return xal_err(oerr);
  } else {
    const auto t0 = al_sys_time_ns();
    const auto roots_s = al_map_get_or(opts, "roots", nullptr);
    const auto roots = al_if(al_is_null(roots_s), [&]() { return nullptr; }, [&]() { return xal_split_commas(roots_s, int64_t{0}, int64_t{0}, {}); });
    const auto rd = xal_safe_read_file(in_path);
    if (al_is_null(al_head(rd))) {
      return xal_err(al_tail(rd));
    } else {
      const auto src = al_tail(rd);
      const auto pres = [&]() -> AlVal {
        if ((!al_is_null(roots_s)) && al_list_empty(roots)) {
          return al_cons(nullptr, "--roots needs at least one name");
        } else if (al_list_empty(roots)) {
          return xal_parse_lisp_guarded(src);
        } else {
          return xal_parse_lisp_for_roots(src);
        }
      }();
      if (al_is_null(al_head(pres))) {
        return xal_err(al_cat("parse error in ", in_path, ": ", al_tail(pres)));
      } else {
        const auto mod_name = al_map_get_or(opts, "module", "AlienExtracted");
        const auto want_stats = al_map_get_or(opts, "stats", nullptr);
        if (!al_truthy(xal_as_valid_lean_mod_p(mod_name))) {
          return xal_err(al_cat("invalid Lean --module name: ", mod_name));
        } else {
          const auto [ok, res, dcnt, lcnt] = xal_translate_program_roots(
            xal_t18c_lean_erase_forms(al_tail(pres), nullptr),
            mod_name,
            al_if(al_truthy(al_get(opts, "import-prelude")), [&]() { return al_sym("open"); }, [&]() { return nullptr; }),
            roots
          );
          if (al_is_null(ok)) {
            return xal_err(res);
          } else {
            const auto ms = xal_ms_since(t0);
            const auto st_line = xal_format_stats(dcnt, true, lcnt, ms);
            if (!al_is_null(out_path)) {
              const auto werr = xal_safe_write_out(out_path, res, al_list(in_path));
              if (!al_is_null(werr)) {
                return xal_err(werr);
              } else {
                if (al_truthy(want_stats)) {
                  (void)(al_print(st_line));
                }
                return int64_t{0};
              }
            } else {
              (void)(xal_write_stdout(res));
              if (al_truthy(want_stats)) {
                (void)(xal_write_stderr(al_cat(st_line, "\n")));
              }
              return int64_t{0};
            }
          }
        }
      }
    }
  }
}

/// Emits the standalone shared AlienPrelude.lean module to `--out` or stdout.
// local
// effects: (!io !fs !exec !try)
[[nodiscard]] int64_t xal_run_emit_prelude(std::unordered_map<std::string, AlVal> opts) {
  const auto out_path = al_map_get_or(opts, "out", nullptr);
  const auto res = xal_emit_prelude_standalone();
  if (!al_is_null(out_path)) {
    const auto werr = xal_safe_write_out(out_path, res, nullptr);
    if (!al_is_null(werr)) {
      return xal_err(werr);
    } else {
      return int64_t{0};
    }
  } else {
    (void)(xal_write_stdout(res));
    return int64_t{0};
  }
}

/// Exported `alien-lean` CLI entrypoint dispatching `--help`, `--self-test`, `--alien-s`, `--emit-prelude`, and file extraction.
// effects: (!io !fs !exec !actors !try)
[[nodiscard]] AlVal xa_cli_main() {
  const auto argv = al_sys_argv();
  const auto args = al_if(al_is_null(argv), [&]() { return nullptr; }, [&]() { return al_tail(argv); });
  if (al_is_null(args)) {
    return xal_err("no arguments given (use --help for usage)");
  } else {
    const auto pres = xal_parse_args_loop(args, xal_default_opts());
    if (al_is_null(al_head(pres))) {
      if (al_is_pair(al_tail(pres))) {
        return xal_err_code(al_head(al_tail(pres)), al_tail(al_tail(pres)));
      } else {
        return xal_err(al_tail(pres));
      }
    } else {
      const auto opts = al_tail(pres);
      if (al_truthy(al_get(opts, "help"))) {
        return xal_print_help();
      } else if (al_truthy(al_get(opts, "self-test"))) {
        const auto serr = xal_check_self_test_conflicts(opts);
        if (!al_is_null(serr)) {
          return xal_err(serr);
        } else {
          return xal_run_self_test(opts);
        }
      } else if (al_truthy(al_get(opts, "alien-s"))) {
        return xal_run_alien_s(opts);
      } else {
        const auto bad = xal_check_no_alien_s_flags(opts);
        if (!al_is_null(bad)) {
          return xal_err(bad);
        } else if (al_truthy(al_get(opts, "emit-prelude"))) {
          return xal_run_emit_prelude(opts);
        } else {
          return xal_run_extract_file(opts);
        }
      }
    }
  }
}

