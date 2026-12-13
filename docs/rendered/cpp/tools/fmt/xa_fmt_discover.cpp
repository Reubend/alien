// [Alien pure view (cpp) | 120 fns, 0 structs | 2 effectful]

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
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
}
inline AlVal al_print(const AlVal&) { return nullptr; }
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}
inline AlVal al_print_err(const AlVal&) { return nullptr; }

[[nodiscard]] AlVal xaf_disc_strip_spans(auto nd);
[[nodiscard]] AlVal xaf_disc_canon_str(auto nd);
[[nodiscard]] AlVal xaf_disc_del_pat_vars(auto pat_nd, auto rmap);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xaf_disc_alpha_node(auto nd, auto rmap, auto used_orig, auto gcnt);
[[nodiscard]] AlVal xaf_disc_skel_items(auto items, auto d, auto exact_lit_p, auto acc);
[[nodiscard]] AlVal xaf_disc_skel(auto nd, auto d, auto exact_lit_p);
[[nodiscard]] AlVal xaf_disc_exact_eq(auto a, auto b);
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_disc_sanitize_init(auto nd, auto hcnt);
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_disc_lgg_pair(auto a, auto b, auto hcnt);
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_disc_reindex_holes(auto nd, auto hcnt);
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_disc_extract_holes(auto tnd, auto nd, auto gs_map, auto cur_b, auto hmap);
[[nodiscard]] AlVal xaf_disc_fill_holes(auto nd, auto h_to_p, auto lifted);
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_disc_renum_gs(auto nd, auto ren, auto gcnt);
[[nodiscard]] AlVal xaf_disc_tmpl_free_syms(auto nd, auto tloc, auto acc);

/// Lexicographically compare two strings byte-by-byte for deterministic candidate tie-breaking.
[[nodiscard]] int64_t xaf_disc_str_cmp_loop(std::string a, std::string b, int64_t i, int64_t na, int64_t nb) {
  if ((i >= na) && (i >= nb)) {
    return int64_t{0};
  } else if (i >= na) {
    return int64_t{-1};
  } else if (i >= nb) {
    return int64_t{1};
  } else {
    const auto ca = al_at(a, i);
    const auto cb = al_at(b, i);
    if (ca < cb) {
      return int64_t{-1};
    } else if (ca > cb) {
      return int64_t{1};
    } else {
      return xaf_disc_str_cmp_loop(a, b, al_fx_add(i, int64_t{1}), na, nb);
    }
  }
}

/// Compare two canonical template strings to guarantee deterministic MDL ranking order.
[[nodiscard]] int64_t xaf_disc_str_cmp(std::string a, std::string b) {
  return xaf_disc_str_cmp_loop(a, b, int64_t{0}, al_len(a), al_len(b));
}

/// Check that a CLI argument consists solely of ASCII decimal digits.
[[nodiscard]] bool xaf_disc_all_digits_p(std::string s, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else {
    const auto c = al_at(s, i);
    if ((c >= int64_t{48}) && (c <= int64_t{57})) {
      return xaf_disc_all_digits_p(s, al_fx_add(i, int64_t{1}), n);
    } else {
      return false;
    }
  }
}

/// Parse a bounded non-negative CLI integer (<= 9 digits, rejecting BigInt overflow).
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_disc_parse_nonneg_int(auto s) {
  const auto n = al_len(s);
  if ((n > int64_t{0}) &&
    (n <= int64_t{9}) &&
    xaf_disc_all_digits_p(al_narrow<std::string>(s), int64_t{0}, n)) {
    return std::make_tuple(true, al_int(s));
  } else {
    return std::make_tuple(nullptr, int64_t{0});
  }
}

/// Verify that a `--discover-prefix` string contains only printable non-delimiter, non-slash ASCII bytes.
[[nodiscard]] AlVal xaf_disc_valid_prefix_chars_p(auto s, auto i, auto n) {
  if (i >= n) {
    return true;
  } else {
    const auto c = al_at(s, i);
    if ((c > int64_t{32}) &&
      (c < int64_t{127}) &&
      (!al_truthy(xaf_delim_p(c))) &&
      (!(c == int64_t{47}))) {
      return xaf_disc_valid_prefix_chars_p(s, al_fx_add(i, int64_t{1}), n);
    } else {
      return nullptr;
    }
  }
}

/// Validate `--discover-prefix` so generated macro names are legal, non-reserved, non-gensym identifiers.
[[nodiscard]] AlVal xaf_disc_valid_prefix_p(auto pfx) {
  const auto n = al_len(pfx);
  if ((n == int64_t{0}) || (!(al_truthy(xaf_disc_valid_prefix_chars_p(pfx, int64_t{0}, n))))) {
    return nullptr;
  } else {
    const auto sample = al_cat(pfx, "1");
    const auto low = al_string_downcase(sample);
    return al_and(
      (!al_truthy(xaf_atom_is_num_p(sample))),
      [&]() -> AlVal {
        return al_and(
          xaf_valid_macro_binder_p(low),
          [&]() -> AlVal {
            return ((!al_truthy(xaf_t2_reserved_name_p(low))) && (!al_truthy(xaf_is_gs_sym_p(low))));
          }
        );
      }
    );
  }
}

/// Explicit-stack node counter that stops early once a subtree exceeds the size cap.
[[nodiscard]] AlVal xaf_disc_node_count_loop(auto stk, auto acc, auto cap) {
  if (al_is_null(stk)) {
    return acc;
  } else if (acc > cap) {
    return acc;
  } else {
    const auto nd = al_head(stk);
    const auto rem = al_tail(stk);
    const auto k = al_at_c<0>(nd);
    const auto acc1 = al_fx_add(acc, int64_t{1});
    if (al_eq(k, al_sym("atom"))) {
      return xaf_disc_node_count_loop(rem, acc1, cap);
    } else if (al_eq(k, al_sym("quote"))) {
      return xaf_disc_node_count_loop(al_cons(xaf_item_node(al_at_c<2>(nd)), rem), acc1, cap);
    } else if (al_eq(k, al_sym("list")) || al_eq(k, al_sym("vec"))) {
      return xaf_disc_node_count_loop(xaf_push_item_nodes(al_at_c<1>(nd), rem), acc1, cap);
    } else if (al_eq(k, al_sym("dot"))) {
      return xaf_disc_node_count_loop(
        al_cons(xaf_item_node(al_at_c<2>(nd)), xaf_push_item_nodes(al_at_c<1>(nd), rem)),
        acc1,
        cap
      );
    } else {
      return xaf_disc_node_count_loop(rem, acc1, cap);
    }
  }
}

/// Measure AST node count up to a cap to filter out tiny or oversized discovery sites quickly.
[[nodiscard]] AlVal xaf_disc_node_count_capped(auto nd, auto cap) {
  return xaf_disc_node_count_loop(al_list(nd), int64_t{0}, cap);
}

/// Strip source spans and trivia from a list of CST items.
[[nodiscard]] AlVal xaf_disc_strip_spans_items(auto items, auto acc) {
  if (al_is_null(items)) {
    return al_reverse(acc);
  } else {
    const auto nd2 = xaf_disc_strip_spans(xaf_item_node(al_head(items)));
    return xaf_disc_strip_spans_items(al_tail(items), al_cons(xaf_mk_item(nullptr, nd2, ""), acc));
  }
}

/// Remove original source spans and comments from a CST node to produce a clean synthetic template.
[[nodiscard]] AlVal xaf_disc_strip_spans(auto nd) {
  const auto k = al_at_c<0>(nd);
  if (al_eq(k, al_sym("atom"))) {
    return std::vector<AlVal>{
      al_sym("atom"),
      al_at_c<1>(nd),
      al_at_c<2>(nd),
      int64_t{-1},
      int64_t{-1},
      int64_t{-1},
      al_at_c<6>(nd),
    };
  } else if (al_eq(k, al_sym("quote"))) {
    return std::vector<AlVal>{
      al_sym("quote"),
      al_at_c<1>(nd),
      xaf_mk_item(nullptr, xaf_disc_strip_spans(xaf_item_node(al_at_c<2>(nd))), ""),
      int64_t{-1},
      int64_t{-1},
      int64_t{-1},
    };
  } else if (al_eq(k, al_sym("list"))) {
    return xaf_mk_list_node(xaf_disc_strip_spans_items(al_at_c<1>(nd), nullptr), nullptr);
  } else if (al_eq(k, al_sym("vec"))) {
    return std::vector<AlVal>{
      al_sym("vec"),
      xaf_disc_strip_spans_items(al_at_c<1>(nd), nullptr),
      nullptr,
      int64_t{-1},
      int64_t{-1},
      int64_t{-1},
    };
  } else if (al_eq(k, al_sym("dot"))) {
    return std::vector<AlVal>{
      al_sym("dot"),
      xaf_disc_strip_spans_items(al_at_c<1>(nd), nullptr),
      xaf_mk_item(nullptr, xaf_disc_strip_spans(xaf_item_node(al_at_c<2>(nd))), ""),
      nullptr,
      int64_t{-1},
      int64_t{-1},
      int64_t{-1},
    };
  } else {
    return nd;
  }
}

/// Render list items into a canonical single-spaced string for template deduplication.
[[nodiscard]] AlVal xaf_disc_canon_items(auto items, auto acc) {
  if (al_is_null(items)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto s = xaf_disc_canon_str(xaf_item_node(al_head(items)));
    const auto acc2 = al_if(al_is_null(acc), [&]() { return al_list(s); }, [&]() { return al_cons(s, al_cons(" ", acc)); });
    return xaf_disc_canon_items(al_tail(items), acc2);
  }
}

/// Serialize a normalized AST/template into a canonical string key for dedup and tie-breaking.
[[nodiscard]] AlVal xaf_disc_canon_str(auto nd) {
  const auto k = al_at_c<0>(nd);
  if (al_eq(k, al_sym("atom"))) {
    return al_at_c<1>(nd);
  } else if (al_eq(k, al_sym("quote"))) {
    return al_cat(al_at_c<1>(nd), xaf_disc_canon_str(xaf_item_node(al_at_c<2>(nd))));
  } else if (al_eq(k, al_sym("list"))) {
    return al_cat("(", xaf_disc_canon_items(al_at_c<1>(nd), nullptr), ")");
  } else if (al_eq(k, al_sym("vec"))) {
    return al_cat("#(", xaf_disc_canon_items(al_at_c<1>(nd), nullptr), ")");
  } else if (al_eq(k, al_sym("dot"))) {
    return al_cat("(", xaf_disc_canon_items(al_at_c<1>(nd), nullptr), " . ", xaf_disc_canon_str(xaf_item_node(al_at_c<2>(nd))), ")");
  } else {
    return "";
  }
}

/// Remove a shadowed symbol from an alpha-renaming map if present.
[[nodiscard]] AlVal xaf_disc_del_if_has(auto m, auto k) {
  if ((!al_is_null(k)) && al_has(m, k)) {
    return al_del(m, k);
  } else {
    return m;
  }
}

/// Check whether a local binder node can be safely alpha-renamed to a fresh `vN#` auto-gensym.
[[nodiscard]] AlVal xaf_disc_fresh_binder_p(auto nd, auto used) {
  return al_and(
    xaf_is_sym_node(nd),
    [&]() -> AlVal {
      return al_and(
        xaf_valid_macro_binder_p(al_at_c<2>(nd)),
        [&]() -> AlVal {
          return ((!al_truthy(xaf_is_core_sym_p(al_at_c<2>(nd)))) &&
            (!al_truthy(xaf_is_gs_node_p(nd))) &&
            (!(al_has(used, al_at_c<2>(nd)))));
        }
      );
    }
  );
}

/// Alpha-normalize `lambda`/`bind` parameter lists (renaming binders when scoped discovery is active).
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xaf_disc_alpha_params(auto pitems, auto rmap, auto used, auto gcnt, auto acc) {
  if (al_is_null(pitems)) {
    return std::make_tuple(xaf_mk_list_node(al_reverse(acc), nullptr), rmap, used, gcnt);
  } else {
    const auto pn = xaf_item_node(al_head(pitems));
    const auto nm = xaf_param_lhs_sym(pn);
    if (al_has(rmap, al_sym("scoped-binders")) && al_truthy(xaf_disc_fresh_binder_p(pn, used))) {
      const auto gs = al_cat("v", al_str(gcnt), "#");
      return xaf_disc_alpha_params(
        al_tail(pitems),
        al_put(rmap, nm, gs),
        al_put(used, nm, true),
        al_fx_add(gcnt, int64_t{1}),
        al_cons(xaf_mk_sym_item(gs), acc)
      );
    } else {
      return xaf_disc_alpha_params(
        al_tail(pitems),
        xaf_disc_del_if_has(rmap, nm),
        used,
        gcnt,
        al_cons(xaf_mk_item(nullptr, xaf_disc_strip_spans(pn), ""), acc)
      );
    }
  }
}

/// Drop pattern-bound symbols across a list of sub-patterns from the alpha-renaming map.
[[nodiscard]] AlVal xaf_disc_del_pat_vars_items(auto items, auto rmap) {
  if (al_is_null(items)) {
    return rmap;
  } else {
    return xaf_disc_del_pat_vars_items(
      al_tail(items),
      xaf_disc_del_pat_vars(xaf_item_node(al_head(items)), rmap)
    );
  }
}

/// Remove `match` pattern binders from the alpha-renaming map so inner references stay unrenamed.
[[nodiscard]] AlVal xaf_disc_del_pat_vars(auto pat_nd, auto rmap) {
  const auto k = al_at_c<0>(pat_nd);
  if (al_eq(k, al_sym("atom"))) {
    if (al_truthy(xaf_is_sym_node(pat_nd))) {
      const auto low = al_at_c<2>(pat_nd);
      if (al_equal(low, "_") ||
        al_equal(low, "nil") ||
        ((al_len(low) > int64_t{0}) && (al_at_c<0>(low) == int64_t{58}))) {
        return rmap;
      } else {
        return xaf_disc_del_if_has(rmap, low);
      }
    } else {
      return rmap;
    }
  } else if (al_eq(k, al_sym("quote"))) {
    return rmap;
  } else if (al_eq(k, al_sym("vec"))) {
    return xaf_disc_del_pat_vars_items(al_at_c<1>(pat_nd), rmap);
  } else if (al_eq(k, al_sym("dot"))) {
    return xaf_disc_del_pat_vars(
      xaf_item_node(al_at_c<2>(pat_nd)),
      xaf_disc_del_pat_vars_items(al_at_c<1>(pat_nd), rmap)
    );
  } else if (al_eq(k, al_sym("list"))) {
    const auto items = al_at_c<1>(pat_nd);
    if (al_is_null(items)) {
      return rmap;
    } else {
      const auto hn = xaf_sym_low(xaf_item_node(al_head(items)));
      if (al_equal(hn, "quote")) {
        return rmap;
      } else if (al_equal(hn, ":") && al_is_pair(al_tail(items))) {
        return xaf_disc_del_pat_vars(xaf_item_node(al_head(al_tail(items))), rmap);
      } else if (al_equal(hn, "record")) {
        return xaf_t18_del_rec_pat_vars(al_tail(items), rmap);
      } else {
        return xaf_disc_del_pat_vars_items(al_tail(items), rmap);
      }
    }
  } else {
    return rmap;
  }
}

/// Alpha-rename fresh `let`/`let*` binders to canonical `v0#`, `v1#`, ... auto-gensyms.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xaf_disc_alpha_let_bnds(auto bitems, auto outer_rmap, auto cur_rmap, auto used_orig, auto gcnt, auto seq_p, auto acc) {
  if (al_is_null(bitems)) {
    return std::make_tuple(al_reverse(acc), cur_rmap, used_orig, gcnt);
  } else {
    const auto bi = al_head(bitems);
    const auto bnd = xaf_item_node(bi);
    if (al_eq(al_at_c<0>(bnd), al_sym("list")) && (xaf_list_len(al_at_c<1>(bnd)) == int64_t{2})) {
      const auto lhs = xaf_item_node(al_head(al_at_c<1>(bnd)));
      const auto rhs = xaf_item_node(al_head(al_tail(al_at_c<1>(bnd))));
      const auto eval_rmap = al_if(al_truthy(seq_p), [&]() { return cur_rmap; }, [&]() { return outer_rmap; });
      const auto [rhs2, u1, g1] = xaf_disc_alpha_node(rhs, eval_rmap, used_orig, gcnt);
      if (al_truthy(xaf_disc_fresh_binder_p(lhs, u1))) {
        const auto sym = al_at_c<2>(lhs);
        const auto gs = al_cat("v", al_str(g1), "#");
        const auto lhs2 = std::vector<AlVal>{al_sym("atom"), gs, gs, int64_t{-1}, int64_t{-1}, int64_t{-1}, true};
        const auto nbnd = xaf_mk_list_node(
          al_list(xaf_mk_item(nullptr, lhs2, ""), xaf_mk_item(nullptr, rhs2, "")),
          nullptr
        );
        return xaf_disc_alpha_let_bnds(
          al_tail(bitems),
          outer_rmap,
          al_put(cur_rmap, sym, gs),
          al_put(u1, sym, true),
          al_fx_add(g1, int64_t{1}),
          seq_p,
          al_cons(xaf_mk_item(nullptr, nbnd, ""), acc)
        );
      } else {
        const auto nm = xaf_bnd_lhs_sym(bnd);
        const auto lhs2 = xaf_disc_strip_spans(lhs);
        const auto nbnd = xaf_mk_list_node(
          al_list(xaf_mk_item(nullptr, lhs2, ""), xaf_mk_item(nullptr, rhs2, "")),
          nullptr
        );
        return xaf_disc_alpha_let_bnds(
          al_tail(bitems),
          outer_rmap,
          xaf_disc_del_if_has(cur_rmap, nm),
          u1,
          g1,
          seq_p,
          al_cons(xaf_mk_item(nullptr, nbnd, ""), acc)
        );
      }
    } else {
      return xaf_disc_alpha_let_bnds(
        al_tail(bitems),
        outer_rmap,
        cur_rmap,
        used_orig,
        gcnt,
        seq_p,
        al_cons(xaf_mk_item(nullptr, xaf_disc_strip_spans(bnd), ""), acc)
      );
    }
  }
}

/// Alpha-normalize every item in a list, threading the fresh-gensym counter.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xaf_disc_alpha_items(auto items, auto rmap, auto used_orig, auto gcnt, auto acc) {
  if (al_is_null(items)) {
    return std::make_tuple(al_reverse(acc), used_orig, gcnt);
  } else {
    const auto [nd2, u1, g1] = xaf_disc_alpha_node(xaf_item_node(al_head(items)), rmap, used_orig, gcnt);
    return xaf_disc_alpha_items(
      al_tail(items),
      rmap,
      u1,
      g1,
      al_cons(xaf_mk_item(nullptr, nd2, ""), acc)
    );
  }
}

/// Alpha-normalize `case` clause bodies while preserving literal datum keys verbatim.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xaf_disc_alpha_case_cls(auto cls, auto rmap, auto used_orig, auto gcnt, auto acc) {
  if (al_is_null(cls)) {
    return std::make_tuple(al_reverse(acc), used_orig, gcnt);
  } else {
    const auto cnd = xaf_item_node(al_head(cls));
    if (al_eq(al_at_c<0>(cnd), al_sym("list")) && al_is_pair(al_at_c<1>(cnd))) {
      const auto k2 = xaf_disc_strip_spans(xaf_item_node(al_head(al_at_c<1>(cnd))));
      const auto [b2, u1, g1] = xaf_disc_alpha_items(al_tail(al_at_c<1>(cnd)), rmap, used_orig, gcnt, nullptr);
      const auto nc = xaf_mk_list_node(al_cons(xaf_mk_item(nullptr, k2, ""), b2), nullptr);
      return xaf_disc_alpha_case_cls(
        al_tail(cls),
        rmap,
        u1,
        g1,
        al_cons(xaf_mk_item(nullptr, nc, ""), acc)
      );
    } else {
      return xaf_disc_alpha_case_cls(
        al_tail(cls),
        rmap,
        used_orig,
        gcnt,
        al_cons(xaf_mk_item(nullptr, xaf_disc_strip_spans(cnd), ""), acc)
      );
    }
  }
}

/// Alpha-normalize `match`/`recv-match` clause guards and bodies while respecting pattern shadowing.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xaf_disc_alpha_match_cls(auto cls, auto rmap, auto used_orig, auto gcnt, auto acc) {
  if (al_is_null(cls)) {
    return std::make_tuple(al_reverse(acc), used_orig, gcnt);
  } else {
    const auto cnd = xaf_item_node(al_head(cls));
    if (al_eq(al_at_c<0>(cnd), al_sym("list")) &&
      al_is_pair(al_at_c<1>(cnd)) &&
      al_is_pair(al_tail(al_at_c<1>(cnd)))) {
      const auto pat = xaf_item_node(al_head(al_at_c<1>(cnd)));
      const auto rmap2 = xaf_disc_del_pat_vars(pat, rmap);
      const auto rest = al_tail(al_at_c<1>(cnd));
      const auto [pat2, u0, gc0] = xaf_t18_disc_alpha_pat(pat, rmap, used_orig, gcnt);
      if (al_equal(xaf_sym_low(xaf_item_node(al_head(rest))), ":when") &&
        al_is_pair(al_tail(rest)) &&
        al_is_pair(al_tail(al_tail(rest)))) {
        const auto [g2, u1, gc1] = xaf_disc_alpha_node(xaf_item_node(al_head(al_tail(rest))), rmap2, u0, gc0);
        const auto [bd2, u2, gc2] = xaf_disc_alpha_items(al_tail(al_tail(rest)), rmap2, u1, gc1, nullptr);
        const auto nc = xaf_mk_list_node(
          al_cons(xaf_mk_item(nullptr, pat2, ""), al_cons(xaf_mk_sym_item(":when"), al_cons(xaf_mk_item(nullptr, g2, ""), bd2))),
          nullptr
        );
        return xaf_disc_alpha_match_cls(
          al_tail(cls),
          rmap,
          u2,
          gc2,
          al_cons(xaf_mk_item(nullptr, nc, ""), acc)
        );
      } else {
        const auto [bd2, u1, gc1] = xaf_disc_alpha_items(rest, rmap2, u0, gc0, nullptr);
        const auto nc = xaf_mk_list_node(al_cons(xaf_mk_item(nullptr, pat2, ""), bd2), nullptr);
        return xaf_disc_alpha_match_cls(
          al_tail(cls),
          rmap,
          u1,
          gc1,
          al_cons(xaf_mk_item(nullptr, nc, ""), acc)
        );
      }
    } else {
      return xaf_disc_alpha_match_cls(
        al_tail(cls),
        rmap,
        used_orig,
        gcnt,
        al_cons(xaf_mk_item(nullptr, xaf_disc_strip_spans(cnd), ""), acc)
      );
    }
  }
}

/// Normalize local binders to canonical `vN#` names so structurally identical expressions cluster together.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xaf_disc_alpha_node(auto nd, auto rmap, auto used_orig, auto gcnt) {
  const auto k = al_at_c<0>(nd);
  if (al_eq(k, al_sym("atom"))) {
    if (al_truthy(xaf_is_sym_node(nd)) && al_has(rmap, al_at_c<2>(nd))) {
      const auto gs = al_get(rmap, al_at_c<2>(nd));
      return std::make_tuple(std::vector<AlVal>{al_sym("atom"), gs, gs, int64_t{-1}, int64_t{-1}, int64_t{-1}, true}, used_orig, gcnt);
    } else {
      return std::make_tuple(std::vector<AlVal>{
        al_sym("atom"),
        al_at_c<1>(nd),
        al_at_c<2>(nd),
        int64_t{-1},
        int64_t{-1},
        int64_t{-1},
        al_at_c<6>(nd),
      }, used_orig, gcnt);
    }
  } else if (al_eq(k, al_sym("quote"))) {
    return std::make_tuple(xaf_disc_strip_spans(nd), used_orig, gcnt);
  } else if (al_eq(k, al_sym("list"))) {
    const auto items = al_at_c<1>(nd);
    if (al_is_null(items)) {
      return std::make_tuple(xaf_mk_list_node(nullptr, nullptr), used_orig, gcnt);
    } else {
      const auto hn = xaf_sym_low(xaf_item_node(al_head(items)));
      if (al_equal(hn, "quote")) {
        return std::make_tuple(xaf_disc_strip_spans(nd), used_orig, gcnt);
      } else if ((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) &&
        (xaf_list_len(items) >= int64_t{3}) &&
        al_eq(al_at_c<0>(xaf_item_node(al_head(al_tail(items)))), al_sym("list"))) {
        const auto [b2, r2, u1, g1] = xaf_disc_alpha_let_bnds(
          al_at_c<1>(xaf_item_node(al_head(al_tail(items)))),
          rmap,
          rmap,
          used_orig,
          gcnt,
          al_equal(hn, "let*"),
          nullptr
        );
        const auto [bd2, u2, g2] = xaf_disc_alpha_items(al_tail(al_tail(items)), r2, u1, g1, nullptr);
        return std::make_tuple(xaf_mk_list_node(
          al_cons(xaf_mk_item(nullptr, xaf_disc_strip_spans(xaf_item_node(al_head(items))), ""), al_cons(xaf_mk_item(nullptr, xaf_mk_list_node(b2, nullptr), ""), bd2)),
          nullptr
        ), u2, g2);
      } else if (al_equal(hn, "lambda") &&
        (xaf_list_len(items) >= int64_t{3}) &&
        al_eq(al_at_c<0>(xaf_item_node(al_head(al_tail(items)))), al_sym("list"))) {
        const auto [ps2, rmap2, u1, g1] = xaf_disc_alpha_params(
          al_at_c<1>(xaf_item_node(al_head(al_tail(items)))),
          rmap,
          used_orig,
          gcnt,
          nullptr
        );
        const auto [lhdr, lbody] = xaf_skip_lambda_header(al_tail(al_tail(items)));
        const auto lhdr2 = xaf_disc_strip_spans_items(lhdr, nullptr);
        const auto [bd2, u2, g2] = xaf_disc_alpha_items(lbody, rmap2, u1, g1, nullptr);
        return std::make_tuple(xaf_mk_list_node(
          al_cons(xaf_mk_item(nullptr, xaf_disc_strip_spans(xaf_item_node(al_head(items))), ""), al_cons(xaf_mk_item(nullptr, ps2, ""), xaf_append(lhdr2, bd2))),
          nullptr
        ), u2, g2);
      } else if ((al_equal(hn, "mv-let") || al_equal(hn, "bind")) &&
        (xaf_list_len(items) >= int64_t{4}) &&
        al_eq(al_at_c<0>(xaf_item_node(al_head(al_tail(items)))), al_sym("list"))) {
        const auto [p2, u1, g1] = xaf_disc_alpha_node(xaf_item_node(al_nth(int64_t{2}, items)), rmap, used_orig, gcnt);
        const auto [vs2, rmap2, u2, g2] = xaf_disc_alpha_params(
          al_at_c<1>(xaf_item_node(al_head(al_tail(items)))),
          rmap,
          u1,
          g1,
          nullptr
        );
        const auto [bd2, u3, g3] = xaf_disc_alpha_items(al_tail(al_tail(al_tail(items))), rmap2, u2, g2, nullptr);
        return std::make_tuple(xaf_mk_list_node(
          al_cons(xaf_mk_item(nullptr, xaf_disc_strip_spans(xaf_item_node(al_head(items))), ""), al_cons(xaf_mk_item(nullptr, vs2, ""), al_cons(xaf_mk_item(nullptr, p2, ""), bd2))),
          nullptr
        ), u3, g3);
      } else if (al_equal(hn, "case") && (xaf_list_len(items) >= int64_t{2})) {
        const auto [k2, u1, g1] = xaf_disc_alpha_node(xaf_item_node(al_head(al_tail(items))), rmap, used_orig, gcnt);
        const auto [c2, u2, g2] = xaf_disc_alpha_case_cls(al_tail(al_tail(items)), rmap, u1, g1, nullptr);
        return std::make_tuple(xaf_mk_list_node(
          al_cons(xaf_mk_item(nullptr, xaf_disc_strip_spans(xaf_item_node(al_head(items))), ""), al_cons(xaf_mk_item(nullptr, k2, ""), c2)),
          nullptr
        ), u2, g2);
      } else if (al_equal(hn, "match") && (xaf_list_len(items) >= int64_t{2})) {
        const auto [s2, u1, g1] = xaf_disc_alpha_node(xaf_item_node(al_head(al_tail(items))), rmap, used_orig, gcnt);
        const auto [c2, u2, g2] = xaf_disc_alpha_match_cls(al_tail(al_tail(items)), rmap, u1, g1, nullptr);
        return std::make_tuple(xaf_mk_list_node(
          al_cons(xaf_mk_item(nullptr, xaf_disc_strip_spans(xaf_item_node(al_head(items))), ""), al_cons(xaf_mk_item(nullptr, s2, ""), c2)),
          nullptr
        ), u2, g2);
      } else if (al_equal(hn, "recv-match")) {
        const auto [c2, u1, g1] = xaf_disc_alpha_match_cls(al_tail(items), rmap, used_orig, gcnt, nullptr);
        return std::make_tuple(xaf_mk_list_node(
          al_cons(xaf_mk_item(nullptr, xaf_disc_strip_spans(xaf_item_node(al_head(items))), ""), c2),
          nullptr
        ), u1, g1);
      } else if (al_equal(hn, "if-some") ||
        al_equal(hn, "when-some") ||
        al_equal(hn, "if-match") ||
        al_equal(hn, "when-match")) {
        return xaf_t18_disc_alpha_form(hn, items, rmap, used_orig, gcnt);
      } else {
        const auto [xs2, u1, g1] = xaf_disc_alpha_items(items, rmap, used_orig, gcnt, nullptr);
        return std::make_tuple(xaf_mk_list_node(xs2, nullptr), u1, g1);
      }
    }
  } else {
    return std::make_tuple(xaf_disc_strip_spans(nd), used_orig, gcnt);
  }
}

/// Entry point for alpha-normalizing a candidate site (optionally renaming lambda/bind parameters in scoped mode).
[[nodiscard]] AlVal xaf_disc_alpha_norm(auto nd, auto scoped_p) {
  const auto [nd2, u, g] = xaf_disc_alpha_node(
    nd,
    al_if(al_truthy(scoped_p), [&]() { return al_put(AlMap{}, al_sym("scoped-binders"), true); }, [&]() { return AlMap{}; }),
    AlMap{},
    int64_t{0}
  );
  return nd2;
}

/// Push reversed items as `'enter` frames onto the discovery DFS stack in source order.
[[nodiscard]] AlVal xaf_disc_push_rev_frames(auto ritems, auto bound, auto fctx, auto stk) {
  if (al_is_null(ritems)) {
    return stk;
  } else {
    return xaf_disc_push_rev_frames(
      al_tail(ritems),
      bound,
      fctx,
      al_cons(std::vector<AlVal>{al_sym("enter"), xaf_item_node(al_head(ritems)), bound, fctx}, stk)
    );
  }
}

/// Schedule a list of expression items for left-to-right preorder DFS site extraction.
[[nodiscard]] AlVal xaf_disc_push_items(auto items, auto bound, auto fctx, auto stk) {
  return xaf_disc_push_rev_frames(al_reverse(items), bound, fctx, stk);
}

/// Collect `(rhs . eval-bound)` pairs and the body scope for `let`/`let*`/`par-let` during site extraction.
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_disc_prep_let_bnds(auto bitems, auto eval_bound, auto cur_bound, auto seq_p, auto acc) {
  if (al_is_null(bitems)) {
    return std::make_tuple(al_reverse(acc), cur_bound);
  } else {
    const auto bnd = xaf_item_node(al_head(bitems));
    if (al_eq(al_at_c<0>(bnd), al_sym("list")) && (xaf_list_len(al_at_c<1>(bnd)) == int64_t{2})) {
      const auto lhs_it = al_head(al_at_c<1>(bnd));
      const auto rhs_nd = xaf_item_node(al_head(al_tail(al_at_c<1>(bnd))));
      const auto nm = xaf_bnd_lhs_sym(bnd);
      const auto tag = al_if(al_truthy(xaf_lhs_is_uniq_p(xaf_item_node(lhs_it), cur_bound)), [&]() { return al_sym("uniq"); }, [&]() { return true; });
      const auto eb = al_if(al_truthy(seq_p), [&]() { return cur_bound; }, [&]() { return eval_bound; });
      const auto nb = al_if(al_is_null(nm), [&]() { return cur_bound; }, [&]() { return al_put(cur_bound, nm, tag); });
      return xaf_disc_prep_let_bnds(
        al_tail(bitems),
        eval_bound,
        nb,
        seq_p,
        al_cons(al_cons(rhs_nd, eb), acc)
      );
    } else {
      return xaf_disc_prep_let_bnds(al_tail(bitems), eval_bound, cur_bound, seq_p, acc);
    }
  }
}

/// Push reversed `(node . bound)` pairs onto the discovery DFS stack.
[[nodiscard]] AlVal xaf_disc_push_pairs_rev(auto rpairs, auto fctx, auto stk) {
  if (al_is_null(rpairs)) {
    return stk;
  } else {
    const auto p = al_head(rpairs);
    return xaf_disc_push_pairs_rev(
      al_tail(rpairs),
      fctx,
      al_cons(std::vector<AlVal>{al_sym("enter"), al_head(p), al_tail(p), fctx}, stk)
    );
  }
}

/// Schedule `case` clause body expressions onto the discovery DFS stack.
[[nodiscard]] AlVal xaf_disc_push_case_cls(auto rcls, auto bound, auto fctx, auto stk) {
  if (al_is_null(rcls)) {
    return stk;
  } else {
    const auto cnd = xaf_item_node(al_head(rcls));
    if (al_eq(al_at_c<0>(cnd), al_sym("list")) && al_is_pair(al_at_c<1>(cnd))) {
      return xaf_disc_push_case_cls(
        al_tail(rcls),
        bound,
        fctx,
        xaf_disc_push_items(al_tail(al_at_c<1>(cnd)), bound, fctx, stk)
      );
    } else {
      return xaf_disc_push_case_cls(al_tail(rcls), bound, fctx, stk);
    }
  }
}

/// Schedule `match`/`recv-match` clause guards and bodies with pattern variables bound.
[[nodiscard]] AlVal xaf_disc_push_match_cls(auto rcls, auto bound, auto fctx, auto stk) {
  if (al_is_null(rcls)) {
    return stk;
  } else {
    const auto cnd = xaf_item_node(al_head(rcls));
    if (al_eq(al_at_c<0>(cnd), al_sym("list")) &&
      al_is_pair(al_at_c<1>(cnd)) &&
      al_is_pair(al_tail(al_at_c<1>(cnd)))) {
      const auto pat_nd = xaf_item_node(al_head(al_at_c<1>(cnd)));
      const auto b1 = xaf_bind_pat_specials(pat_nd, bound);
      const auto b2 = xaf_bind_pat_vars(pat_nd, b1);
      const auto dflts = al_reverse(xaf_t18_pat_dflt_items(pat_nd, nullptr));
      const auto rest = al_tail(al_at_c<1>(cnd));
      if (al_equal(xaf_sym_low(xaf_item_node(al_head(rest))), ":when") &&
        al_is_pair(al_tail(rest)) &&
        al_is_pair(al_tail(al_tail(rest)))) {
        [[maybe_unused]] const auto _x_th_1 = stk;
        [[maybe_unused]] const auto _x_th_2 = xaf_disc_push_items(al_tail(al_tail(rest)), b2, fctx, _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = al_cons(std::vector<AlVal>{al_sym("enter"), xaf_item_node(al_head(al_tail(rest))), b2, fctx}, _x_th_2);
        [[maybe_unused]] const auto _x_th_4 = xaf_disc_push_items(dflts, bound, fctx, _x_th_3);
        return xaf_disc_push_match_cls(al_tail(rcls), bound, fctx, _x_th_4);
      } else {
        return xaf_disc_push_match_cls(
          al_tail(rcls),
          bound,
          fctx,
          xaf_disc_push_items(dflts, bound, fctx, xaf_disc_push_items(rest, b2, fctx, stk))
        );
      }
    } else {
      return xaf_disc_push_match_cls(al_tail(rcls), bound, fctx, stk);
    }
  }
}

/// Schedule all test and body expressions of `cond` clauses onto the discovery DFS stack.
[[nodiscard]] AlVal xaf_disc_push_cond_cls(auto rcls, auto bound, auto fctx, auto stk) {
  if (al_is_null(rcls)) {
    return stk;
  } else {
    const auto cnd = xaf_item_node(al_head(rcls));
    if (al_eq(al_at_c<0>(cnd), al_sym("list"))) {
      return xaf_disc_push_cond_cls(
        al_tail(rcls),
        bound,
        fctx,
        xaf_disc_push_items(al_at_c<1>(cnd), bound, fctx, stk)
      );
    } else {
      return xaf_disc_push_cond_cls(al_tail(rcls), bound, fctx, stk);
    }
  }
}

/// ->> steps: the expander never macro-expands a symbol step head, so never record
/// the step node itself as a fold site; only its argument subtrees.
[[nodiscard]] AlVal xaf_disc_push_thread_steps(auto rsteps, auto bound, auto fctx, auto stk) {
  if (al_is_null(rsteps)) {
    return stk;
  } else {
    const auto snd = xaf_item_node(al_head(rsteps));
    if (al_eq(al_at_c<0>(snd), al_sym("list")) &&
      al_is_pair(al_at_c<1>(snd)) &&
      al_truthy(xaf_is_sym_node(xaf_item_node(al_head(al_at_c<1>(snd)))))) {
      return xaf_disc_push_thread_steps(
        al_tail(rsteps),
        bound,
        fctx,
        xaf_disc_push_items(al_tail(al_at_c<1>(snd)), bound, fctx, stk)
      );
    } else if (al_eq(al_at_c<0>(snd), al_sym("list"))) {
      return xaf_disc_push_thread_steps(
        al_tail(rsteps),
        bound,
        fctx,
        al_cons(std::vector<AlVal>{al_sym("enter"), snd, bound, fctx}, stk)
      );
    } else {
      return xaf_disc_push_thread_steps(al_tail(rsteps), bound, fctx, stk);
    }
  }
}

/// Skip non-expression forms, quotes, contracts, defs, trait/impl declarations, and user/Tier-1 macros during discovery site extraction.
[[nodiscard]] AlVal xaf_disc_skip_form_p(auto hn, auto bound) {
  return al_or(
    al_equal(hn, "quote"),
    [&]() -> AlVal {
      return al_or(
        al_equal(hn, "quasiquote"),
        [&]() -> AlVal {
          return al_or(
            al_equal(hn, "unquote"),
            [&]() -> AlVal {
              return al_or(
                al_equal(hn, "unquote-splicing"),
                [&]() -> AlVal {
                  return al_or(
                    al_equal(hn, "defmacro"),
                    [&]() -> AlVal {
                      return al_or(
                        al_equal(hn, "__xa_vec_lit"),
                        [&]() -> AlVal {
                          return al_or(
                            al_equal(hn, "struct"),
                            [&]() -> AlVal {
                              return al_or(
                                al_equal(hn, "defstruct"),
                                [&]() -> AlVal {
                                  return al_or(
                                    al_equal(hn, "data"),
                                    [&]() -> AlVal {
                                      return al_or(
                                        al_equal(hn, "export"),
                                        [&]() -> AlVal {
                                          return al_or(
                                            al_equal(hn, "import"),
                                            [&]() -> AlVal {
                                              return al_or(
                                                al_equal(hn, "extern-c"),
                                                [&]() -> AlVal {
                                                  return al_or(
                                                    al_equal(hn, "export-c"),
                                                    [&]() -> AlVal {
                                                      return al_or(
                                                        al_equal(hn, "law"),
                                                        [&]() -> AlVal {
                                                          return al_or(
                                                            al_equal(hn, "bidi-law"),
                                                            [&]() -> AlVal {
                                                              return al_or(
                                                                al_equal(hn, "verify-theorem"),
                                                                [&]() -> AlVal {
                                                                  return al_or(
                                                                    al_equal(hn, "requires"),
                                                                    [&]() -> AlVal {
                                                                      return al_or(
                                                                        al_equal(hn, "ensures"),
                                                                        [&]() -> AlVal {
                                                                          return al_or(
                                                                            al_equal(hn, "decreases"),
                                                                            [&]() -> AlVal {
                                                                              return al_or(
                                                                                al_equal(hn, "invariant"),
                                                                                [&]() -> AlVal {
                                                                                  return al_or(
                                                                                    al_equal(hn, "def"),
                                                                                    [&]() -> AlVal {
                                                                                      return al_or(
                                                                                        al_equal(hn, "defun"),
                                                                                        [&]() -> AlVal {
                                                                                          return al_or(
                                                                                            al_equal(hn, "def-"),
                                                                                            [&]() -> AlVal {
                                                                                              return al_or(
                                                                                                al_equal(hn, "defun-local"),
                                                                                                [&]() -> AlVal {
                                                                                                  return al_or(
                                                                                                    al_and(xaf_trait_impl_head_p(hn), [&]() -> AlVal { return al_is_null(al_get(bound, hn)); }),
                                                                                                    [&]() -> AlVal {
                                                                                                      return al_or(
                                                                                                        xaf_is_user_mac_p(hn, bound),
                                                                                                        [&]() -> AlVal {
                                                                                                          return xaf_is_t1_active_head_p(hn, bound);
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

/// Explicit-stack DFS over expressions inside a file.
/// Records raw sites #(file-idx in-id nd bound fctx fn-has-cmts file-has-int) in sites-rev and out-id in out-map[in-id].
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xaf_disc_walk_loop(auto stk, auto file_idx, auto fn_has_cmts, auto file_has_int, auto seq, auto sites_rev, auto out_map) {
  if (al_is_null(stk)) {
    return std::make_tuple(seq, sites_rev, out_map);
  } else {
    const auto fr = al_head(stk);
    const auto rem = al_tail(stk);
    const auto tag = al_at_c<0>(fr);
    if (al_eq(tag, al_sym("exit"))) {
      return xaf_disc_walk_loop(
        rem,
        file_idx,
        fn_has_cmts,
        file_has_int,
        seq,
        sites_rev,
        al_put(out_map, al_at_c<1>(fr), seq)
      );
    } else {
      const auto nd = al_at_c<1>(fr);
      const auto bound = al_at_c<2>(fr);
      const auto fctx = al_at_c<3>(fr);
      const auto k = al_at_c<0>(nd);
      if (!(al_eq(k, al_sym("list")))) {
        return xaf_disc_walk_loop(rem, file_idx, fn_has_cmts, file_has_int, seq, sites_rev, out_map);
      } else {
        const auto items = al_at_c<1>(nd);
        if (al_is_null(items)) {
          return xaf_disc_walk_loop(rem, file_idx, fn_has_cmts, file_has_int, seq, sites_rev, out_map);
        } else {
          const auto hd = xaf_item_node(al_head(items));
          const auto hn = xaf_sym_low(hd);
          if (al_truthy(xaf_disc_skip_form_p(hn, bound))) {
            return xaf_disc_walk_loop(rem, file_idx, fn_has_cmts, file_has_int, seq, sites_rev, out_map);
          } else {
            const auto in_id = al_fx_add(seq, int64_t{1});
            const auto rec_ok = ((!al_is_null(hn)) && (!al_truthy(xaf_t2_bad_tmpl_head_p(hd))));
            const auto sites2 = al_if(al_truthy(rec_ok), [&]() { return al_cons(std::vector<AlVal>{file_idx, in_id, nd, bound, fctx, fn_has_cmts, file_has_int}, sites_rev); }, [&]() { return sites_rev; });
            const auto rem1 = al_cons(std::vector<AlVal>{al_sym("exit"), in_id}, rem);
            const auto stk2 = [&]() -> AlVal {
              if ((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) &&
                (xaf_list_len(items) >= int64_t{3}) &&
                al_eq(al_at_c<0>(xaf_item_node(al_head(al_tail(items)))), al_sym("list"))) {
                const auto [rhs_pairs, nb] = xaf_disc_prep_let_bnds(
                  al_at_c<1>(xaf_item_node(al_head(al_tail(items)))),
                  bound,
                  bound,
                  al_equal(hn, "let*"),
                  nullptr
                );
                const auto s1 = xaf_disc_push_items(al_tail(al_tail(items)), nb, fctx, rem1);
                return xaf_disc_push_pairs_rev(al_reverse(rhs_pairs), fctx, s1);
              } else if ((al_equal(hn, "mv-let") || al_equal(hn, "bind")) &&
                (xaf_list_len(items) >= int64_t{4}) &&
                al_eq(al_at_c<0>(xaf_item_node(al_head(al_tail(items)))), al_sym("list"))) {
                const auto b2 = xaf_bind_params_map(al_at_c<1>(xaf_item_node(al_head(al_tail(items)))), bound);
                const auto s1 = xaf_disc_push_items(al_tail(al_tail(al_tail(items))), b2, fctx, rem1);
                return al_cons(std::vector<AlVal>{
                  al_sym("enter"),
                  xaf_item_node(al_nth(int64_t{2}, items)),
                  bound,
                  fctx,
                }, s1);
              } else if (al_equal(hn, "lambda") &&
                (xaf_list_len(items) >= int64_t{3}) &&
                al_truthy(xaf_param_spec_node_p(xaf_item_node(al_head(al_tail(items)))))) {
                const auto b2 = xaf_bind_param_spec(xaf_item_node(al_head(al_tail(items))), bound);
                const auto [_lhdr, lbody] = xaf_skip_lambda_header(al_tail(al_tail(items)));
                return xaf_disc_push_items(lbody, b2, fctx, rem1);
              } else if (al_equal(hn, "case") && (xaf_list_len(items) >= int64_t{2})) {
                const auto s1 = xaf_disc_push_case_cls(al_reverse(al_tail(al_tail(items))), bound, fctx, rem1);
                return al_cons(std::vector<AlVal>{al_sym("enter"), xaf_item_node(al_head(al_tail(items))), bound, fctx}, s1);
              } else if (al_equal(hn, "match") && (xaf_list_len(items) >= int64_t{2})) {
                const auto s1 = xaf_disc_push_match_cls(al_reverse(al_tail(al_tail(items))), bound, fctx, rem1);
                return al_cons(std::vector<AlVal>{al_sym("enter"), xaf_item_node(al_head(al_tail(items))), bound, fctx}, s1);
              } else if (al_equal(hn, "recv-match")) {
                return xaf_disc_push_match_cls(al_reverse(al_tail(items)), bound, fctx, rem1);
              } else if (al_equal(hn, "if-some") ||
                al_equal(hn, "when-some") ||
                al_equal(hn, "if-match") ||
                al_equal(hn, "when-match")) {
                return xaf_t18_disc_push_form(hn, items, bound, fctx, rem1);
              } else if (al_equal(hn, "cond")) {
                return xaf_disc_push_cond_cls(al_reverse(al_tail(items)), bound, fctx, rem1);
              } else if (al_equal(hn, "->>") && al_is_pair(al_tail(items))) {
                const auto s1 = xaf_disc_push_thread_steps(al_reverse(al_tail(al_tail(items))), bound, fctx, rem1);
                return al_cons(std::vector<AlVal>{al_sym("enter"), xaf_item_node(al_head(al_tail(items))), bound, fctx}, s1);
              } else {
                return xaf_disc_push_items(
                  al_if(al_is_null(hn), [&]() { return items; }, [&]() { return al_tail(items); }),
                  bound,
                  fctx,
                  rem1
                );
              }
            }();
            return xaf_disc_walk_loop(stk2, file_idx, fn_has_cmts, file_has_int, in_id, sites2, out_map);
          }
        }
      }
    }
  }
}

/// Attach each site's DFS exit timestamp (`out-id`) for O(1) non-overlapping match skipping.
[[nodiscard]] AlVal xaf_disc_finalize_sites(auto raw_sites, auto out_map, auto acc) {
  if (al_is_null(raw_sites)) {
    return acc;
  } else {
    const auto s = al_head(raw_sites);
    const auto in_id = al_at_c<1>(s);
    const auto out_id = al_get(out_map, in_id);
    return xaf_disc_finalize_sites(
      al_tail(raw_sites),
      out_map,
      al_cons(std::vector<AlVal>{
        al_at_c<0>(s),
        in_id,
        al_if(al_is_null(out_id), [&]() { return in_id; }, [&]() { return out_id; }),
        al_at_c<2>(s),
        al_at_c<3>(s),
        al_at_c<4>(s),
        al_at_c<5>(s),
        al_at_c<6>(s),
        int64_t{0},
      }, acc)
    );
  }
}

/// Collect every symbol occurring anywhere in a file so generated macro names never collide.
[[nodiscard]] AlVal xaf_disc_collect_syms_loop(auto stk, auto used) {
  if (al_is_null(stk)) {
    return used;
  } else {
    const auto nd = al_head(stk);
    const auto rem = al_tail(stk);
    const auto k = al_at_c<0>(nd);
    if (al_eq(k, al_sym("atom"))) {
      if (al_truthy(xaf_is_sym_node(nd))) {
        return xaf_disc_collect_syms_loop(rem, al_put(used, al_at_c<2>(nd), true));
      } else {
        return xaf_disc_collect_syms_loop(rem, used);
      }
    } else if (al_eq(k, al_sym("quote"))) {
      return xaf_disc_collect_syms_loop(al_cons(xaf_item_node(al_at_c<2>(nd)), rem), used);
    } else if (al_eq(k, al_sym("list")) || al_eq(k, al_sym("vec"))) {
      return xaf_disc_collect_syms_loop(xaf_push_item_nodes(al_at_c<1>(nd), rem), used);
    } else if (al_eq(k, al_sym("dot"))) {
      return xaf_disc_collect_syms_loop(
        xaf_push_item_nodes(al_at_c<1>(nd), al_cons(xaf_item_node(al_at_c<2>(nd)), rem)),
        used
      );
    } else {
      return xaf_disc_collect_syms_loop(rem, used);
    }
  }
}

/// Walk top-level definitions in a file, updating import fold contexts and extracting expression sites from function bodies.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xaf_disc_collect_top_forms(auto items, auto bound, auto fctx, auto mmods, auto mexports, auto aconf, auto file_idx, auto seq, auto sites_rev, auto out_map) {
  if (al_is_null(items)) {
    return std::make_tuple(seq, sites_rev, out_map);
  } else {
    const auto nd = xaf_item_node(al_head(items));
    if (al_eq(al_at_c<0>(nd), al_sym("list")) && al_is_pair(al_at_c<1>(nd))) {
      const auto xs = al_at_c<1>(nd);
      const auto hn = xaf_sym_low(xaf_item_node(al_head(xs)));
      if (al_equal(hn, "import")) {
        const auto fctx2 = xaf_apply_import_to_fctx(nd, fctx, mmods, mexports, aconf);
        const auto b2 = al_put(bound, "__xaf_fold_ctx__", fctx2);
        return xaf_disc_collect_top_forms(
          al_tail(items),
          b2,
          fctx2,
          mmods,
          mexports,
          aconf,
          file_idx,
          seq,
          sites_rev,
          out_map
        );
      } else if (al_truthy(xaf_defun_head_p(hn)) &&
        (xaf_list_len(xs) >= int64_t{4}) &&
        al_truthy(xaf_param_spec_node_p(xaf_item_node(al_nth(int64_t{2}, xs))))) {
        const auto hdr_nd = xaf_item_node(al_head(al_tail(xs)));
        const auto p_nd = xaf_item_node(al_nth(int64_t{2}, xs));
        const auto b1 = al_if(al_eq(al_at_c<0>(hdr_nd), al_sym("list")), [&]() { return al_put(bound, "__xaf_fn_tparams__", xaf_type_hdr_tparams(hdr_nd)); }, [&]() { return bound; });
        const auto b2 = xaf_bind_param_spec(p_nd, b1);
        const auto fn_has_cmts = xaf_cst_has_cmts_p(nd);
        const auto fn_has_int = xaf_has_internal_sym_loop(al_list(nd));
        const auto [hdr, rest1] = xaf_skip_defun_header(al_tail(al_tail(al_tail(xs))));
        const auto [ctrs, body] = xaf_skip_defun_contracts(rest1, nullptr);
        const auto stk0 = xaf_disc_push_items(body, b2, fctx, nullptr);
        const auto [seq2, sites2, om2] = xaf_disc_walk_loop(stk0, file_idx, fn_has_cmts, fn_has_int, seq, sites_rev, out_map);
        return xaf_disc_collect_top_forms(
          al_tail(items),
          bound,
          fctx,
          mmods,
          mexports,
          aconf,
          file_idx,
          seq2,
          sites2,
          om2
        );
      } else {
        return xaf_disc_collect_top_forms(
          al_tail(items),
          bound,
          fctx,
          mmods,
          mexports,
          aconf,
          file_idx,
          seq,
          sites_rev,
          out_map
        );
      }
    } else {
      return xaf_disc_collect_top_forms(
        al_tail(items),
        bound,
        fctx,
        mmods,
        mexports,
        aconf,
        file_idx,
        seq,
        sites_rev,
        out_map
      );
    }
  }
}

/// Parse all input files, extract expression sites with lexical contexts, and collect all used symbol names.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xaf_disc_parse_all_files(auto src_pairs, auto file_idx, auto acc_sites, auto used) {
  if (al_is_null(src_pairs)) {
    return std::make_tuple(true, al_reverse(acc_sites), used);
  } else {
    const auto pair = al_head(src_pairs);
    const auto path = al_head(pair);
    const auto src = al_tail(pair);
    const auto [ok, items, trail] = xaf_parse_cst(src);
    if (al_is_null(ok)) {
      return std::make_tuple(nullptr, al_cat("alien-fmt parse error in ", path, ": ", items), used);
    } else {
      const auto has_uq = xaf_items_have_uq_or_imp_loop(items, nullptr);
      const auto init_b = al_if(al_truthy(has_uq), [&]() { return al_put(AlMap{}, "__xaf_uq_file__", true); }, [&]() { return AlMap{}; });
      const auto [b0, mmods, mexports] = xaf_collect_macros_with_mods(items, init_b);
      const auto fctx0 = xaf_build_fold_ctx_init(items, nullptr, nullptr);
      const auto aconf = xaf_collect_alias_conflicts(items, mmods, AlMap{});
      const auto b1 = al_put(al_put(al_put(al_put(b0, "__xaf_mmods__", mmods), "__xaf_mexports__", mexports), "__xaf_file_topdefs__", al_at_c<2>(fctx0)), "__xaf_fold_ctx__", fctx0);
      const auto u1 = xaf_put_str_list(
        al_map_keys(al_at_c<2>(fctx0)),
        xaf_put_str_list(
          al_map_keys(al_at_c<3>(fctx0)),
          xaf_put_str_list(al_map_keys(mmods), used)
        )
      );
      const auto u2 = xaf_disc_collect_syms_loop(xaf_push_item_nodes(items, nullptr), u1);
      const auto [seq, sites_rev, out_map] = xaf_disc_collect_top_forms(
        items,
        b1,
        fctx0,
        mmods,
        mexports,
        aconf,
        file_idx,
        int64_t{0},
        nullptr,
        AlMap{}
      );
      const auto fsites = xaf_disc_finalize_sites(sites_rev, out_map, nullptr);
      const auto acc2 = xaf_rev_append(fsites, acc_sites);
      return xaf_disc_parse_all_files(al_tail(src_pairs), al_fx_add(file_idx, int64_t{1}), acc2, u2);
    }
  }
}

/// Produce the skeleton token for an atom (preserving gensyms, booleans, keywords, and optionally short literals).
[[nodiscard]] AlVal xaf_disc_skel_atom(auto nd, auto exact_lit_p) {
  const auto raw = al_at_c<1>(nd);
  const auto low = al_at_c<2>(nd);
  if (al_truthy(xaf_is_gs_node_p(nd))) {
    return low;
  } else if (al_equal(low, "nil") || al_equal(low, "t")) {
    return low;
  } else if ((al_len(raw) > int64_t{0}) && (al_at_c<0>(raw) == int64_t{58})) {
    return low;
  } else if ((al_len(raw) > int64_t{0}) && (al_at_c<0>(raw) == int64_t{34})) {
    if (al_truthy(exact_lit_p) && (al_len(raw) <= int64_t{18})) {
      return raw;
    } else {
      return "$S";
    }
  } else if (al_truthy(xaf_atom_is_num_p(raw))) {
    if (al_truthy(exact_lit_p)) {
      return raw;
    } else {
      return "$N";
    }
  } else {
    return "_";
  }
}

/// Build the skeleton string for a `let`/`let*` binding header.
[[nodiscard]] AlVal xaf_disc_skel_let_bnds(auto bitems, auto d, auto exact_lit_p, auto mask_rhs_p, auto acc) {
  if (al_is_null(bitems)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto bnd = xaf_item_node(al_head(bitems));
    const auto s = [&]() -> AlVal {
      if (al_eq(al_at_c<0>(bnd), al_sym("list")) && (xaf_list_len(al_at_c<1>(bnd)) == int64_t{2})) {
        const auto lhs = xaf_item_node(al_head(al_at_c<1>(bnd)));
        const auto rhs = xaf_item_node(al_head(al_tail(al_at_c<1>(bnd))));
        const auto ls = al_if(al_truthy(xaf_is_gs_node_p(lhs)), [&]() { return al_at_c<2>(lhs); }, [&]() { return "_"; });
        const auto rs = al_if(al_truthy(mask_rhs_p), [&]() { return "_"; }, [&]() { return xaf_disc_skel(rhs, al_fx_sub(d, int64_t{1}), exact_lit_p); });
        return al_cat("(", ls, " ", rs, ")");
      } else {
        return "_";
      }
    }();
    const auto acc2 = al_if(al_is_null(acc), [&]() { return al_list(s); }, [&]() { return al_cons(s, al_cons(" ", acc)); });
    return xaf_disc_skel_let_bnds(al_tail(bitems), d, exact_lit_p, mask_rhs_p, acc2);
  }
}

/// Build the skeleton string for `cond` clauses at a bounded depth.
[[nodiscard]] AlVal xaf_disc_skel_cond_cls(auto cls, auto d, auto exact_lit_p, auto acc) {
  if (al_is_null(cls)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto cnd = xaf_item_node(al_head(cls));
    const auto s = al_if(al_eq(al_at_c<0>(cnd), al_sym("list")), [&]() { return al_cat("(", xaf_disc_skel_items(al_at_c<1>(cnd), al_fx_sub(d, int64_t{1}), exact_lit_p, nullptr), ")"); }, [&]() { return "_"; });
    const auto acc2 = al_if(al_is_null(acc), [&]() { return al_list(s); }, [&]() { return al_cons(s, al_cons(" ", acc)); });
    return xaf_disc_skel_cond_cls(al_tail(cls), d, exact_lit_p, acc2);
  }
}

/// Build the space-separated skeleton string for a sequence of CST items.
[[nodiscard]] AlVal xaf_disc_skel_items(auto items, auto d, auto exact_lit_p, auto acc) {
  if (al_is_null(items)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto s = xaf_disc_skel(xaf_item_node(al_head(items)), d, exact_lit_p);
    const auto acc2 = al_if(al_is_null(acc), [&]() { return al_list(s); }, [&]() { return al_cons(s, al_cons(" ", acc)); });
    return xaf_disc_skel_items(al_tail(items), d, exact_lit_p, acc2);
  }
}

/// Compute a depth-bounded structural skeleton key to bucket potentially anti-unifiable sites.
[[nodiscard]] AlVal xaf_disc_skel(auto nd, auto d, auto exact_lit_p) {
  const auto k = al_at_c<0>(nd);
  if (d <= int64_t{0}) {
    if (al_eq(k, al_sym("atom"))) {
      const auto low = al_at_c<2>(nd);
      if (al_truthy(xaf_is_gs_node_p(nd)) || al_equal(low, "nil") || al_equal(low, "t")) {
        return low;
      } else {
        return "_";
      }
    } else if (al_eq(k, al_sym("quote")) && al_equal(al_at_c<1>(nd), "'")) {
      return "'_";
    } else {
      return "_";
    }
  } else if (al_eq(k, al_sym("atom"))) {
    return xaf_disc_skel_atom(nd, exact_lit_p);
  } else if (al_eq(k, al_sym("quote"))) {
    if (al_equal(al_at_c<1>(nd), "'")) {
      const auto in = xaf_item_node(al_at_c<2>(nd));
      if (al_eq(al_at_c<0>(in), al_sym("atom")) && (al_truthy(exact_lit_p) || (d >= int64_t{2}))) {
        return al_cat("'", al_at_c<1>(in));
      } else {
        return "'_";
      }
    } else {
      return "_";
    }
  } else if (al_eq(k, al_sym("list"))) {
    const auto items = al_at_c<1>(nd);
    if (al_is_null(items)) {
      return "()";
    } else {
      const auto hd = xaf_item_node(al_head(items));
      const auto hn = xaf_sym_low(hd);
      if (al_equal(hn, "quote")) {
        if ((xaf_list_len(items) == int64_t{2}) &&
          al_eq(al_at_c<0>(xaf_item_node(al_head(al_tail(items)))), al_sym("atom"))) {
          return al_cat("'", al_at_c<1>(xaf_item_node(al_head(al_tail(items)))));
        } else {
          return "'_";
        }
      } else if ((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) &&
        (xaf_list_len(items) >= int64_t{3}) &&
        al_eq(al_at_c<0>(xaf_item_node(al_head(al_tail(items)))), al_sym("list"))) {
        const auto bs = xaf_disc_skel_let_bnds(
          al_at_c<1>(xaf_item_node(al_head(al_tail(items)))),
          d,
          exact_lit_p,
          nullptr,
          nullptr
        );
        const auto bds = xaf_disc_skel_items(
          al_tail(al_tail(items)),
          al_fx_sub(d, int64_t{1}),
          exact_lit_p,
          nullptr
        );
        return al_cat("(", hn, " (", bs, ") ", bds, ")");
      } else if (al_equal(hn, "cond") && al_is_pair(al_tail(items))) {
        return al_cat("(cond ", xaf_disc_skel_cond_cls(al_tail(items), d, exact_lit_p, nullptr), ")");
      } else {
        const auto hs = al_if(al_is_null(hn), [&]() { return xaf_disc_skel(hd, al_fx_sub(d, int64_t{1}), exact_lit_p); }, [&]() { return al_at_c<1>(hd); });
        const auto as = al_if(al_is_null(al_tail(items)), [&]() { return ""; }, [&]() { return al_cat(" ", xaf_disc_skel_items(al_tail(items), al_fx_sub(d, int64_t{1}), exact_lit_p, nullptr)); });
        return al_cat("(", hs, as, ")");
      }
    }
  } else {
    return "_";
  }
}

/// Coarse skeleton focusing on let-body or first-child/if-guard shape.
[[nodiscard]] AlVal xaf_disc_skel_coarse(auto nd) {
  const auto items = al_at_c<1>(nd);
  const auto hd = xaf_item_node(al_head(items));
  const auto hn = xaf_sym_low(hd);
  const auto n = xaf_list_len(items);
  if ((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) &&
    (n >= int64_t{3}) &&
    al_eq(al_at_c<0>(xaf_item_node(al_head(al_tail(items)))), al_sym("list"))) {
    const auto bs = xaf_disc_skel_let_bnds(
      al_at_c<1>(xaf_item_node(al_head(al_tail(items)))),
      int64_t{1},
      nullptr,
      true,
      nullptr
    );
    const auto bds = xaf_disc_skel_items(al_tail(al_tail(items)), int64_t{2}, nullptr, nullptr);
    return al_cat("1:(", hn, " (", bs, ") ", bds, ")");
  } else if (al_equal(hn, "if") && (n == int64_t{4})) {
    const auto ts = xaf_disc_skel(xaf_item_node(al_head(al_tail(items))), int64_t{1}, nullptr);
    const auto s1 = xaf_disc_skel(xaf_item_node(al_nth(int64_t{2}, items)), int64_t{0}, nullptr);
    const auto s2 = xaf_disc_skel(xaf_item_node(al_nth(int64_t{3}, items)), int64_t{0}, nullptr);
    return al_cat("1:(if ", ts, " ", s1, " ", s2, ")");
  } else if (n >= int64_t{2}) {
    const auto a0 = xaf_disc_skel(xaf_item_node(al_head(al_tail(items))), int64_t{1}, nullptr);
    return al_cat("1:(", al_at_c<1>(hd), "/", al_str(n), " ", a0, ")");
  } else {
    return nullptr;
  }
}

/// Compute an extra shallow skeleton key capturing `let`/`let*` shape and `if`-with-nil/t idioms.
[[nodiscard]] AlVal xaf_disc_skel_extra(auto nd) {
  const auto items = al_at_c<1>(nd);
  const auto hd = xaf_item_node(al_head(items));
  const auto hn = xaf_sym_low(hd);
  const auto n = xaf_list_len(items);
  if ((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) &&
    (n >= int64_t{3}) &&
    al_eq(al_at_c<0>(xaf_item_node(al_head(al_tail(items)))), al_sym("list"))) {
    const auto bs = xaf_disc_skel_let_bnds(
      al_at_c<1>(xaf_item_node(al_head(al_tail(items)))),
      int64_t{1},
      nullptr,
      true,
      nullptr
    );
    const auto bds = xaf_disc_skel_items(al_tail(al_tail(items)), int64_t{1}, nullptr, nullptr);
    return al_cat("4:(", hn, " (", bs, ") ", bds, ")");
  } else if (al_equal(hn, "if") && (n == int64_t{4})) {
    const auto s1 = xaf_disc_skel(xaf_item_node(al_nth(int64_t{2}, items)), int64_t{0}, nullptr);
    const auto s2 = xaf_disc_skel(xaf_item_node(al_nth(int64_t{3}, items)), int64_t{0}, nullptr);
    if (al_equal(s1, "nil") || al_equal(s2, "nil") || al_equal(s1, "t") || al_equal(s2, "t")) {
      return al_cat("4:(if _ ", s1, " ", s2, ")");
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Repeated-arg equality-class key for lists with 2..6 args (catches (* e e) etc.).
/// Find the earliest index of a structurally equal argument to assign repetition equivalence classes.
[[nodiscard]] AlVal xaf_disc_find_eq_arg(auto nd, auto seen, auto idx) {
  if (al_is_null(seen)) {
    return int64_t{-1};
  } else if (al_truthy(xaf_node_struct_eq(nd, al_head(seen)))) {
    return idx;
  } else {
    return xaf_disc_find_eq_arg(nd, al_tail(seen), al_fx_add(idx, int64_t{1}));
  }
}

/// Encode repeated-argument positions (e.g., `0,0`) for calls with 2-6 arguments, or nil if none repeat.
[[nodiscard]] AlVal xaf_disc_rep_classes(auto args, auto seen, auto next_c, auto has_dup, auto acc) {
  if (al_is_null(args)) {
    if (al_truthy(has_dup)) {
      return al_bytes_concat(al_reverse(acc));
    } else {
      return nullptr;
    }
  } else {
    const auto nd = xaf_item_node(al_head(args));
    const auto found = xaf_disc_find_eq_arg(nd, seen, int64_t{0});
    const auto sep = (al_is_null(acc) ? "" : ",");
    if (found >= int64_t{0}) {
      return xaf_disc_rep_classes(
        al_tail(args),
        seen,
        next_c,
        true,
        al_cons(al_cat(sep, al_str(found)), acc)
      );
    } else {
      return xaf_disc_rep_classes(
        al_tail(args),
        xaf_append(seen, al_list(nd)),
        al_fx_add(next_c, int64_t{1}),
        has_dup,
        al_cons(al_cat(sep, al_str(next_c)), acc)
      );
    }
  }
}

/// Build a repeated-argument bucket key (catching patterns like `(* e e)` across distinct subtrees).
[[nodiscard]] AlVal xaf_disc_skel_rep(auto nd) {
  const auto items = al_at_c<1>(nd);
  const auto n = xaf_list_len(items);
  if ((n >= int64_t{3}) && (n <= int64_t{7})) {
    const auto cls = xaf_disc_rep_classes(al_tail(items), nullptr, int64_t{0}, nullptr, nullptr);
    if (al_is_null(cls)) {
      return nullptr;
    } else {
      return al_cat("R:", al_at_c<1>(xaf_item_node(al_head(items))), "/", al_str(n), ":", cls);
    }
  } else {
    return nullptr;
  }
}

/// Insert an expression instance into a skeleton bucket while preserving first-seen key order.
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_disc_add_bucket(auto bmap, auto bkeys, auto key, auto inst) {
  if (al_is_null(key)) {
    return std::make_tuple(bmap, bkeys);
  } else if (al_has(bmap, key)) {
    return std::make_tuple(al_put(bmap, key, al_cons(inst, al_get(bmap, key))), bkeys);
  } else {
    return std::make_tuple(al_put(bmap, key, al_list(inst)), al_cons(key, bkeys));
  }
}

/// Build a `head#arity` index key to narrow whole-program match counting to compatible sites.
[[nodiscard]] AlVal xaf_disc_head_arity_key(auto nd) {
  const auto items = al_at_c<1>(nd);
  const auto hn = xaf_sym_low(xaf_item_node(al_head(items)));
  return al_cat(hn, "#", al_str(xaf_list_len(items)));
}

/// Reverse each accumulated candidate-site list into source order and prepend its count for O(1) bucket pruning during discovery.
[[nodiscard]] AlVal xaf_disc_finalize_site_idx(auto ks, auto site_idx) {
  if (al_is_null(ks)) {
    return site_idx;
  } else {
    const auto k = al_head(ks);
    const auto rs = al_get(site_idx, k);
    const auto fs = al_reverse(rs);
    return xaf_disc_finalize_site_idx(
      al_tail(ks),
      al_put(site_idx, k, al_cons(xaf_list_len(fs), fs))
    );
  }
}

/// Secondary exact index key for sites whose child-1 is a non-empty list with symbol head or an atom.
[[nodiscard]] AlVal xaf_disc_site_subkey(auto hak, auto nd) {
  const auto its = al_at_c<1>(nd);
  if (!al_is_pair(al_tail(its))) {
    return nullptr;
  } else {
    const auto c1 = xaf_item_node(al_head(al_tail(its)));
    const auto k = al_at_c<0>(c1);
    if (al_eq(k, al_sym("atom"))) {
      return al_cat(hak, ":A:", al_at_c<2>(c1));
    } else if (al_eq(k, al_sym("list")) && al_is_pair(al_at_c<1>(c1))) {
      const auto hd = xaf_item_node(al_head(al_at_c<1>(c1)));
      if (al_truthy(xaf_is_sym_node(hd))) {
        return al_cat(hak, ":L:", al_str(xaf_list_len(al_at_c<1>(c1))), ":", al_at_c<2>(hd));
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Index extracted sites by `head#arity` and assign medium-sized sites to multi-depth skeleton buckets.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xaf_disc_index_sites(auto sites, auto scoped_p, auto site_idx, auto bmap, auto bkeys) {
  if (al_is_null(sites)) {
    return std::make_tuple(xaf_disc_finalize_site_idx(al_map_keys(site_idx), site_idx), bmap, al_reverse(bkeys));
  } else {
    const auto s = al_head(sites);
    const auto nd = al_at_c<3>(s);
    const auto bound = al_at_c<4>(s);
    const auto fctx = al_at_c<5>(s);
    const auto sz = xaf_disc_node_count_capped(nd, int64_t{81});
    const auto s2 = [&]() -> AlVal {
      if (sz <= int64_t{80}) {
        return std::vector<AlVal>{
          al_at_c<0>(s),
          al_at_c<1>(s),
          al_at_c<2>(s),
          nd,
          bound,
          fctx,
          al_at_c<6>(s),
          al_at_c<7>(s),
          sz,
        };
      } else {
        return s;
      }
    }();
    const auto hak = xaf_disc_head_arity_key(nd);
    const auto site_idx1 = al_put(site_idx, hak, al_cons(s2, al_map_get_or(site_idx, hak, nullptr)));
    const auto subk = xaf_disc_site_subkey(hak, nd);
    const auto site_idx2 = al_if(al_is_null(subk), [&]() { return site_idx1; }, [&]() { return al_put(site_idx1, subk, al_cons(s2, al_map_get_or(site_idx1, subk, nullptr))); });
    if ((sz < int64_t{5}) || (sz > int64_t{80})) {
      return xaf_disc_index_sites(al_tail(sites), scoped_p, site_idx2, bmap, bkeys);
    } else {
      const auto anorm = xaf_disc_alpha_norm(nd, scoped_p);
      const auto inst = std::vector<AlVal>{anorm, bound, fctx};
      const auto k1 = xaf_disc_skel_coarse(anorm);
      const auto k2 = al_cat("2:", xaf_disc_skel(anorm, int64_t{2}, nullptr));
      const auto k3 = al_cat("3:", xaf_disc_skel(anorm, int64_t{3}, true));
      const auto k4 = xaf_disc_skel_extra(anorm);
      const auto kr = xaf_disc_skel_rep(anorm);
      const auto [bm1, bk1] = xaf_disc_add_bucket(bmap, bkeys, k1, inst);
      const auto [bm2, bk2] = xaf_disc_add_bucket(bm1, bk1, k2, inst);
      const auto [bm3, bk3] = xaf_disc_add_bucket(bm2, bk2, k3, inst);
      const auto [bm4, bk4] = xaf_disc_add_bucket(bm3, bk3, k4, inst);
      const auto [bm5, bk5] = xaf_disc_add_bucket(bm4, bk4, kr, inst);
      return xaf_disc_index_sites(al_tail(sites), scoped_p, site_idx2, bm5, bk5);
    }
  }
}

/// Compare two item lists for exact raw-text and structure equality during LGG computation.
[[nodiscard]] AlVal xaf_disc_exact_eq_list(auto xs, auto ys) {
  if (al_is_null(xs) && al_is_null(ys)) {
    return true;
  } else if (al_is_null(xs) || al_is_null(ys)) {
    return nullptr;
  } else if (al_truthy(xaf_disc_exact_eq(xaf_item_node(al_head(xs)), xaf_item_node(al_head(ys))))) {
    return xaf_disc_exact_eq_list(al_tail(xs), al_tail(ys));
  } else {
    return nullptr;
  }
}

/// Compare two CST nodes for exact raw-text and tag equality (stricter than case-insensitive structural equality).
[[nodiscard]] AlVal xaf_disc_exact_eq(auto a, auto b) {
  const auto ka = al_at_c<0>(a);
  const auto kb = al_at_c<0>(b);
  if (!(al_eq(ka, kb))) {
    return nullptr;
  } else if (al_eq(ka, al_sym("atom"))) {
    return (al_eq(xaf_is_sym_node(a), xaf_is_sym_node(b)) && al_equal(al_at_c<1>(a), al_at_c<1>(b)));
  } else if (al_eq(ka, al_sym("quote"))) {
    return al_and(
      al_equal(al_at_c<1>(a), al_at_c<1>(b)),
      [&]() -> AlVal {
        return xaf_disc_exact_eq(xaf_item_node(al_at_c<2>(a)), xaf_item_node(al_at_c<2>(b)));
      }
    );
  } else if (al_eq(ka, al_sym("list")) || al_eq(ka, al_sym("vec"))) {
    return xaf_disc_exact_eq_list(al_at_c<1>(a), al_at_c<1>(b));
  } else if (al_eq(ka, al_sym("dot"))) {
    return al_and(
      xaf_disc_exact_eq_list(al_at_c<1>(a), al_at_c<1>(b)),
      [&]() -> AlVal {
        return xaf_disc_exact_eq(xaf_item_node(al_at_c<2>(a)), xaf_item_node(al_at_c<2>(b)));
      }
    );
  } else {
    return nullptr;
  }
}

/// Check whether a generalized LGG node is a placeholder `hole`.
[[nodiscard]] AlVal xaf_disc_is_hole_p(auto nd) {
  return al_eq(al_at_c<0>(nd), al_sym("hole"));
}

/// Identify AST nodes (vectors, dotted pairs, quotes/unquotes) that cannot appear literally inside a template.
[[nodiscard]] AlVal xaf_disc_non_tmpl_node_p(auto nd) {
  const auto k = al_at_c<0>(nd);
  return al_or(
    al_eq(k, al_sym("vec")),
    [&]() -> AlVal {
      return al_or(
        al_eq(k, al_sym("dot")),
        [&]() -> AlVal {
          return al_or(
            xaf_is_any_qq_p(nd),
            [&]() -> AlVal {
              return al_or(
                xaf_is_unq_splice_p(nd),
                [&]() -> AlVal {
                  return ((!al_is_null(xaf_unq_inner(nd))) ||
                    (al_eq(k, al_sym("quote")) &&
                      (!(al_equal(al_at_c<1>(nd), "'") && al_truthy(xaf_t2_quote_literal_ok_p(nd))))));
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Sanitize a list of CST items by replacing non-template nodes with holes.
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_disc_sanitize_items(auto items, auto hcnt, auto acc) {
  if (al_is_null(items)) {
    return std::make_tuple(al_reverse(acc), hcnt);
  } else {
    const auto [nd2, hc2] = xaf_disc_sanitize_init(xaf_item_node(al_head(items)), hcnt);
    return xaf_disc_sanitize_items(
      al_tail(items),
      hc2,
      al_cons(xaf_mk_item(nullptr, nd2, ""), acc)
    );
  }
}

/// Sanitize `let`/`let*` bindings before starting LGG folding, failing on non-template LHS nodes.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xaf_disc_sanitize_let_bnds(auto bitems, auto hcnt, auto acc) {
  if (al_is_null(bitems)) {
    return std::make_tuple(true, al_reverse(acc), hcnt);
  } else {
    const auto bnd = xaf_item_node(al_head(bitems));
    if (al_eq(al_at_c<0>(bnd), al_sym("list")) && (xaf_list_len(al_at_c<1>(bnd)) == int64_t{2})) {
      const auto lhs = xaf_item_node(al_head(al_at_c<1>(bnd)));
      const auto rhs = xaf_item_node(al_head(al_tail(al_at_c<1>(bnd))));
      if (al_truthy(xaf_disc_non_tmpl_node_p(lhs))) {
        return std::make_tuple(nullptr, nullptr, hcnt);
      } else {
        const auto [rhs2, hc2] = xaf_disc_sanitize_init(rhs, hcnt);
        const auto nb = xaf_mk_list_node(
          al_list(
            xaf_mk_item(nullptr, xaf_disc_strip_spans(lhs), ""),
            xaf_mk_item(nullptr, rhs2, "")
          ),
          nullptr
        );
        return xaf_disc_sanitize_let_bnds(
          al_tail(bitems),
          hc2,
          al_cons(xaf_mk_item(nullptr, nb, ""), acc)
        );
      }
    } else {
      return std::make_tuple(nullptr, nullptr, hcnt);
    }
  }
}

/// Convert a bucket's first instance into an initial LGG template with non-template subtrees replaced by holes.
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_disc_sanitize_init(auto nd, auto hcnt) {
  if (al_truthy(xaf_disc_non_tmpl_node_p(nd))) {
    return std::make_tuple(std::vector<AlVal>{al_sym("hole"), hcnt}, al_fx_add(hcnt, int64_t{1}));
  } else if (al_eq(al_at_c<0>(nd), al_sym("atom"))) {
    return std::make_tuple(std::vector<AlVal>{
      al_sym("atom"),
      al_at_c<1>(nd),
      al_at_c<2>(nd),
      int64_t{-1},
      int64_t{-1},
      int64_t{-1},
      al_at_c<6>(nd),
    }, hcnt);
  } else if (al_eq(al_at_c<0>(nd), al_sym("quote"))) {
    return std::make_tuple(xaf_disc_strip_spans(nd), hcnt);
  } else if (al_eq(al_at_c<0>(nd), al_sym("list"))) {
    const auto items = al_at_c<1>(nd);
    if (al_is_null(items)) {
      return std::make_tuple(xaf_mk_list_node(nullptr, nullptr), hcnt);
    } else {
      const auto hn = xaf_sym_low(xaf_item_node(al_head(items)));
      if (al_equal(hn, "quote")) {
        if ((xaf_list_len(items) == int64_t{2}) &&
          al_truthy(xaf_t2_quote_literal_ok_p(xaf_item_node(al_head(al_tail(items)))))) {
          return std::make_tuple(xaf_disc_strip_spans(nd), hcnt);
        } else {
          return std::make_tuple(std::vector<AlVal>{al_sym("hole"), hcnt}, al_fx_add(hcnt, int64_t{1}));
        }
      } else if ((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) &&
        (xaf_list_len(items) >= int64_t{3}) &&
        al_eq(al_at_c<0>(xaf_item_node(al_head(al_tail(items)))), al_sym("list"))) {
        const auto [okb, b2, hc1] = xaf_disc_sanitize_let_bnds(
          al_at_c<1>(xaf_item_node(al_head(al_tail(items)))),
          hcnt,
          nullptr
        );
        if (al_is_null(okb)) {
          return std::make_tuple(std::vector<AlVal>{al_sym("hole"), hcnt}, al_fx_add(hcnt, int64_t{1}));
        } else {
          const auto [bd2, hc2] = xaf_disc_sanitize_items(al_tail(al_tail(items)), hc1, nullptr);
          return std::make_tuple(xaf_mk_list_node(
            al_cons(xaf_mk_item(nullptr, xaf_disc_strip_spans(xaf_item_node(al_head(items))), ""), al_cons(xaf_mk_item(nullptr, xaf_mk_list_node(b2, nullptr), ""), bd2)),
            nullptr
          ), hc2);
        }
      } else {
        const auto [xs2, hc1] = xaf_disc_sanitize_items(items, hcnt, nullptr);
        return std::make_tuple(xaf_mk_list_node(xs2, nullptr), hc1);
      }
    }
  } else {
    return std::make_tuple(std::vector<AlVal>{al_sym("hole"), hcnt}, al_fx_add(hcnt, int64_t{1}));
  }
}

/// Compute pairwise LGG across two equal-length item lists, aborting if holes exceed 16.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xaf_disc_lgg_items(auto aitems, auto bitems, auto hcnt, auto acc) {
  if (hcnt > int64_t{16}) {
    return std::make_tuple(nullptr, nullptr, hcnt);
  } else if (al_is_null(aitems) && al_is_null(bitems)) {
    return std::make_tuple(true, al_reverse(acc), hcnt);
  } else if (al_is_null(aitems) || al_is_null(bitems)) {
    return std::make_tuple(nullptr, nullptr, hcnt);
  } else {
    const auto [n2, hc2] = xaf_disc_lgg_pair(xaf_item_node(al_head(aitems)), xaf_item_node(al_head(bitems)), hcnt);
    if (hc2 > int64_t{16}) {
      return std::make_tuple(nullptr, nullptr, hc2);
    } else {
      return xaf_disc_lgg_items(
        al_tail(aitems),
        al_tail(bitems),
        hc2,
        al_cons(xaf_mk_item(nullptr, n2, ""), acc)
      );
    }
  }
}

/// Compute pairwise LGG across `let`/`let*` bindings, requiring identical binder symbols on the LHS.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xaf_disc_lgg_let_bnds(auto aitems, auto bitems, auto hcnt, auto acc) {
  if (hcnt > int64_t{16}) {
    return std::make_tuple(nullptr, nullptr, hcnt);
  } else if (al_is_null(aitems) && al_is_null(bitems)) {
    return std::make_tuple(true, al_reverse(acc), hcnt);
  } else if (al_is_null(aitems) || al_is_null(bitems)) {
    return std::make_tuple(nullptr, nullptr, hcnt);
  } else {
    const auto ab = xaf_item_node(al_head(aitems));
    const auto bb = xaf_item_node(al_head(bitems));
    if ((!(al_eq(al_at_c<0>(ab), al_sym("list")))) ||
      (!(al_eq(al_at_c<0>(bb), al_sym("list")))) ||
      (!(xaf_list_len(al_at_c<1>(ab)) == int64_t{2})) ||
      (!(xaf_list_len(al_at_c<1>(bb)) == int64_t{2}))) {
      return std::make_tuple(nullptr, nullptr, hcnt);
    } else {
      const auto alhs = xaf_item_node(al_head(al_at_c<1>(ab)));
      const auto arhs = xaf_item_node(al_head(al_tail(al_at_c<1>(ab))));
      const auto blhs = xaf_item_node(al_head(al_at_c<1>(bb)));
      const auto brhs = xaf_item_node(al_head(al_tail(al_at_c<1>(bb))));
      if (!(al_eq(al_at_c<0>(alhs), al_sym("atom")) &&
        al_eq(al_at_c<0>(blhs), al_sym("atom")) &&
        al_eq(xaf_is_sym_node(alhs), xaf_is_sym_node(blhs)) &&
        al_equal(al_at_c<1>(alhs), al_at_c<1>(blhs)))) {
        return std::make_tuple(nullptr, nullptr, hcnt);
      } else {
        const auto [rhs2, hc2] = xaf_disc_lgg_pair(arhs, brhs, hcnt);
        if (hc2 > int64_t{16}) {
          return std::make_tuple(nullptr, nullptr, hc2);
        } else {
          const auto nb = xaf_mk_list_node(
            al_list(
              xaf_mk_item(
                nullptr,
                std::vector<AlVal>{
                  al_sym("atom"),
                  al_at_c<1>(alhs),
                  al_at_c<2>(alhs),
                  int64_t{-1},
                  int64_t{-1},
                  int64_t{-1},
                  al_at_c<6>(alhs),
                },
                ""
              ),
              xaf_mk_item(nullptr, rhs2, "")
            ),
            nullptr
          );
          return xaf_disc_lgg_let_bnds(
            al_tail(aitems),
            al_tail(bitems),
            hc2,
            al_cons(xaf_mk_item(nullptr, nb, ""), acc)
          );
        }
      }
    }
  }
}

/// Compute pairwise LGG across `cond` clauses of matching length.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xaf_disc_lgg_cond_cls(auto acls, auto bcls, auto hcnt, auto acc) {
  if (hcnt > int64_t{16}) {
    return std::make_tuple(nullptr, nullptr, hcnt);
  } else if (al_is_null(acls) && al_is_null(bcls)) {
    return std::make_tuple(true, al_reverse(acc), hcnt);
  } else if (al_is_null(acls) || al_is_null(bcls)) {
    return std::make_tuple(nullptr, nullptr, hcnt);
  } else {
    const auto ac = xaf_item_node(al_head(acls));
    const auto bc = xaf_item_node(al_head(bcls));
    if ((!(al_eq(al_at_c<0>(ac), al_sym("list")))) ||
      (!(al_eq(al_at_c<0>(bc), al_sym("list")))) ||
      (!(xaf_list_len(al_at_c<1>(ac)) == xaf_list_len(al_at_c<1>(bc))))) {
      return std::make_tuple(nullptr, nullptr, hcnt);
    } else {
      const auto [okc, xs2, hc2] = xaf_disc_lgg_items(al_at_c<1>(ac), al_at_c<1>(bc), hcnt, nullptr);
      if (al_is_null(okc)) {
        return std::make_tuple(nullptr, nullptr, hc2);
      } else {
        return xaf_disc_lgg_cond_cls(
          al_tail(acls),
          al_tail(bcls),
          hc2,
          al_cons(xaf_mk_item(nullptr, xaf_mk_list_node(xs2, nullptr), ""), acc)
        );
      }
    }
  }
}

/// Compute pairwise LGG across `case` clauses, requiring identical datum keys.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xaf_disc_lgg_case_cls(auto acls, auto bcls, auto hcnt, auto acc) {
  if (hcnt > int64_t{16}) {
    return std::make_tuple(nullptr, nullptr, hcnt);
  } else if (al_is_null(acls) && al_is_null(bcls)) {
    return std::make_tuple(true, al_reverse(acc), hcnt);
  } else if (al_is_null(acls) || al_is_null(bcls)) {
    return std::make_tuple(nullptr, nullptr, hcnt);
  } else {
    const auto ac = xaf_item_node(al_head(acls));
    const auto bc = xaf_item_node(al_head(bcls));
    if ((!(al_eq(al_at_c<0>(ac), al_sym("list")))) ||
      (!(al_eq(al_at_c<0>(bc), al_sym("list")))) ||
      (!(xaf_list_len(al_at_c<1>(ac)) == xaf_list_len(al_at_c<1>(bc)))) ||
      al_is_null(al_at_c<1>(ac)) ||
      (!(al_truthy(xaf_disc_exact_eq(
        xaf_item_node(al_head(al_at_c<1>(ac))),
        xaf_item_node(al_head(al_at_c<1>(bc)))
      ))))) {
      return std::make_tuple(nullptr, nullptr, hcnt);
    } else {
      const auto [okb, b2, hc2] = xaf_disc_lgg_items(al_tail(al_at_c<1>(ac)), al_tail(al_at_c<1>(bc)), hcnt, nullptr);
      if (al_is_null(okb)) {
        return std::make_tuple(nullptr, nullptr, hc2);
      } else {
        const auto nc = xaf_mk_list_node(al_cons(al_head(al_at_c<1>(ac)), b2), nullptr);
        return xaf_disc_lgg_case_cls(
          al_tail(acls),
          al_tail(bcls),
          hc2,
          al_cons(xaf_mk_item(nullptr, nc, ""), acc)
        );
      }
    }
  }
}

/// Compute Plotkin's least general generalization (anti-unification) of two AST nodes with a 16-hole cap.
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_disc_lgg_pair(auto a, auto b, auto hcnt) {
  if (al_truthy(xaf_disc_is_hole_p(a))) {
    return std::make_tuple(a, hcnt);
  } else if (al_truthy(xaf_disc_non_tmpl_node_p(a)) || al_truthy(xaf_disc_non_tmpl_node_p(b))) {
    return std::make_tuple(std::vector<AlVal>{al_sym("hole"), hcnt}, al_fx_add(hcnt, int64_t{1}));
  } else if (!(al_eq(al_at_c<0>(a), al_at_c<0>(b)))) {
    return std::make_tuple(std::vector<AlVal>{al_sym("hole"), hcnt}, al_fx_add(hcnt, int64_t{1}));
  } else if (al_eq(al_at_c<0>(a), al_sym("atom"))) {
    if (al_eq(xaf_is_sym_node(a), xaf_is_sym_node(b)) && al_equal(al_at_c<1>(a), al_at_c<1>(b))) {
      return std::make_tuple(std::vector<AlVal>{
        al_sym("atom"),
        al_at_c<1>(a),
        al_at_c<2>(a),
        int64_t{-1},
        int64_t{-1},
        int64_t{-1},
        al_at_c<6>(a),
      }, hcnt);
    } else {
      return std::make_tuple(std::vector<AlVal>{al_sym("hole"), hcnt}, al_fx_add(hcnt, int64_t{1}));
    }
  } else if (al_eq(al_at_c<0>(a), al_sym("quote"))) {
    if (al_equal(al_at_c<1>(a), "'") &&
      al_equal(al_at_c<1>(b), "'") &&
      al_truthy(xaf_t2_quote_literal_ok_p(a)) &&
      al_truthy(xaf_disc_exact_eq(a, b))) {
      return std::make_tuple(xaf_disc_strip_spans(a), hcnt);
    } else {
      return std::make_tuple(std::vector<AlVal>{al_sym("hole"), hcnt}, al_fx_add(hcnt, int64_t{1}));
    }
  } else if (al_eq(al_at_c<0>(a), al_sym("list"))) {
    const auto aitems = al_at_c<1>(a);
    const auto bitems = al_at_c<1>(b);
    if (al_is_null(aitems) && al_is_null(bitems)) {
      return std::make_tuple(xaf_mk_list_node(nullptr, nullptr), hcnt);
    } else if (al_is_null(aitems) ||
      al_is_null(bitems) ||
      (!(xaf_list_len(aitems) == xaf_list_len(bitems)))) {
      return std::make_tuple(std::vector<AlVal>{al_sym("hole"), hcnt}, al_fx_add(hcnt, int64_t{1}));
    } else {
      const auto ahd = xaf_item_node(al_head(aitems));
      const auto bhd = xaf_item_node(al_head(bitems));
      const auto ahn = xaf_sym_low(ahd);
      const auto bhn = xaf_sym_low(bhd);
      if (al_is_null(ahn) || al_is_null(bhn) || (!(al_equal(al_at_c<1>(ahd), al_at_c<1>(bhd))))) {
        return std::make_tuple(std::vector<AlVal>{al_sym("hole"), hcnt}, al_fx_add(hcnt, int64_t{1}));
      } else if (al_equal(ahn, "quote")) {
        if ((xaf_list_len(aitems) == int64_t{2}) &&
          al_truthy(xaf_t2_quote_literal_ok_p(xaf_item_node(al_head(al_tail(aitems))))) &&
          al_truthy(xaf_disc_exact_eq(a, b))) {
          return std::make_tuple(xaf_disc_strip_spans(a), hcnt);
        } else {
          return std::make_tuple(std::vector<AlVal>{al_sym("hole"), hcnt}, al_fx_add(hcnt, int64_t{1}));
        }
      } else if ((al_equal(ahn, "let") || al_equal(ahn, "let*") || al_equal(ahn, "par-let")) &&
        (xaf_list_len(aitems) >= int64_t{3}) &&
        al_eq(al_at_c<0>(xaf_item_node(al_head(al_tail(aitems)))), al_sym("list")) &&
        al_eq(al_at_c<0>(xaf_item_node(al_head(al_tail(bitems)))), al_sym("list"))) {
        const auto [okb, b2, hc1] = xaf_disc_lgg_let_bnds(
          al_at_c<1>(xaf_item_node(al_head(al_tail(aitems)))),
          al_at_c<1>(xaf_item_node(al_head(al_tail(bitems)))),
          hcnt,
          nullptr
        );
        if (al_is_null(okb)) {
          return std::make_tuple(std::vector<AlVal>{al_sym("hole"), hcnt}, al_fx_add(hcnt, int64_t{1}));
        } else {
          const auto [okbd, bd2, hc2] = xaf_disc_lgg_items(al_tail(al_tail(aitems)), al_tail(al_tail(bitems)), hc1, nullptr);
          if (al_is_null(okbd)) {
            return std::make_tuple(std::vector<AlVal>{al_sym("hole"), hcnt}, al_fx_add(hcnt, int64_t{1}));
          } else {
            return std::make_tuple(xaf_mk_list_node(
              al_cons(xaf_mk_item(
                nullptr,
                std::vector<AlVal>{
                  al_sym("atom"),
                  al_at_c<1>(ahd),
                  ahn,
                  int64_t{-1},
                  int64_t{-1},
                  int64_t{-1},
                  true,
                },
                ""
              ), al_cons(xaf_mk_item(nullptr, xaf_mk_list_node(b2, nullptr), ""), bd2)),
              nullptr
            ), hc2);
          }
        }
      } else if (al_equal(ahn, "cond") && al_is_pair(al_tail(aitems))) {
        const auto [okc, c2, hc1] = xaf_disc_lgg_cond_cls(al_tail(aitems), al_tail(bitems), hcnt, nullptr);
        if (al_is_null(okc)) {
          return std::make_tuple(std::vector<AlVal>{al_sym("hole"), hcnt}, al_fx_add(hcnt, int64_t{1}));
        } else {
          return std::make_tuple(xaf_mk_list_node(
            al_cons(xaf_mk_item(
              nullptr,
              std::vector<AlVal>{
                al_sym("atom"),
                al_at_c<1>(ahd),
                ahn,
                int64_t{-1},
                int64_t{-1},
                int64_t{-1},
                true,
              },
              ""
            ), c2),
            nullptr
          ), hc1);
        }
      } else if (al_equal(ahn, "lambda") &&
        (xaf_list_len(aitems) >= int64_t{3}) &&
        al_truthy(xaf_disc_exact_eq(
          xaf_item_node(al_head(al_tail(aitems))),
          xaf_item_node(al_head(al_tail(bitems)))
        ))) {
        const auto [lhdr_a, lbody_a] = xaf_skip_lambda_header(al_tail(al_tail(aitems)));
        const auto [lhdr_b, lbody_b] = xaf_skip_lambda_header(al_tail(al_tail(bitems)));
        if (!(al_truthy(xaf_disc_exact_eq_list(lhdr_a, lhdr_b)))) {
          return std::make_tuple(std::vector<AlVal>{al_sym("hole"), hcnt}, al_fx_add(hcnt, int64_t{1}));
        } else {
          const auto [okbd, bd2, hc1] = xaf_disc_lgg_items(lbody_a, lbody_b, hcnt, nullptr);
          if (al_is_null(okbd)) {
            return std::make_tuple(std::vector<AlVal>{al_sym("hole"), hcnt}, al_fx_add(hcnt, int64_t{1}));
          } else {
            return std::make_tuple(xaf_mk_list_node(
              al_cons(xaf_mk_item(
                nullptr,
                std::vector<AlVal>{
                  al_sym("atom"),
                  al_at_c<1>(ahd),
                  ahn,
                  int64_t{-1},
                  int64_t{-1},
                  int64_t{-1},
                  true,
                },
                ""
              ), al_cons(al_head(al_tail(aitems)), xaf_append(lhdr_a, bd2))),
              nullptr
            ), hc1);
          }
        }
      } else if ((al_equal(ahn, "mv-let") || al_equal(ahn, "bind")) &&
        (xaf_list_len(aitems) >= int64_t{4}) &&
        al_truthy(xaf_disc_exact_eq(
          xaf_item_node(al_head(al_tail(aitems))),
          xaf_item_node(al_head(al_tail(bitems)))
        ))) {
        const auto [p2, hc1] = xaf_disc_lgg_pair(
          xaf_item_node(al_nth(int64_t{2}, aitems)),
          xaf_item_node(al_nth(int64_t{2}, bitems)),
          hcnt
        );
        if (hc1 > int64_t{16}) {
          return std::make_tuple(std::vector<AlVal>{al_sym("hole"), hcnt}, al_fx_add(hcnt, int64_t{1}));
        } else {
          const auto [okbd, bd2, hc2] = xaf_disc_lgg_items(
            al_tail(al_tail(al_tail(aitems))),
            al_tail(al_tail(al_tail(bitems))),
            hc1,
            nullptr
          );
          if (al_is_null(okbd)) {
            return std::make_tuple(std::vector<AlVal>{al_sym("hole"), hcnt}, al_fx_add(hcnt, int64_t{1}));
          } else {
            return std::make_tuple(xaf_mk_list_node(
              al_cons(xaf_mk_item(
                nullptr,
                std::vector<AlVal>{
                  al_sym("atom"),
                  al_at_c<1>(ahd),
                  ahn,
                  int64_t{-1},
                  int64_t{-1},
                  int64_t{-1},
                  true,
                },
                ""
              ), al_cons(al_head(al_tail(aitems)), al_cons(xaf_mk_item(nullptr, p2, ""), bd2))),
              nullptr
            ), hc2);
          }
        }
      } else if ((al_equal(ahn, "case") || al_equal(ahn, "match")) && (xaf_list_len(aitems) >= int64_t{2})) {
        const auto [k2, hc1] = xaf_disc_lgg_pair(
          xaf_item_node(al_head(al_tail(aitems))),
          xaf_item_node(al_head(al_tail(bitems))),
          hcnt
        );
        if (hc1 > int64_t{16}) {
          return std::make_tuple(std::vector<AlVal>{al_sym("hole"), hcnt}, al_fx_add(hcnt, int64_t{1}));
        } else {
          const auto [okc, c2, hc2] = xaf_disc_lgg_case_cls(al_tail(al_tail(aitems)), al_tail(al_tail(bitems)), hc1, nullptr);
          if (al_is_null(okc)) {
            return std::make_tuple(std::vector<AlVal>{al_sym("hole"), hcnt}, al_fx_add(hcnt, int64_t{1}));
          } else {
            return std::make_tuple(xaf_mk_list_node(
              al_cons(xaf_mk_item(
                nullptr,
                std::vector<AlVal>{
                  al_sym("atom"),
                  al_at_c<1>(ahd),
                  ahn,
                  int64_t{-1},
                  int64_t{-1},
                  int64_t{-1},
                  true,
                },
                ""
              ), al_cons(xaf_mk_item(nullptr, k2, ""), c2)),
              nullptr
            ), hc2);
          }
        }
      } else if (al_equal(ahn, "lambda") ||
        al_equal(ahn, "mv-let") ||
        al_equal(ahn, "bind") ||
        al_equal(ahn, "case") ||
        al_equal(ahn, "match") ||
        al_equal(ahn, "recv-match")) {
        return std::make_tuple(std::vector<AlVal>{al_sym("hole"), hcnt}, al_fx_add(hcnt, int64_t{1}));
      } else {
        const auto [oka, as2, hc1] = xaf_disc_lgg_items(al_tail(aitems), al_tail(bitems), hcnt, nullptr);
        if (al_is_null(oka)) {
          return std::make_tuple(std::vector<AlVal>{al_sym("hole"), hcnt}, al_fx_add(hcnt, int64_t{1}));
        } else {
          return std::make_tuple(xaf_mk_list_node(
            al_cons(xaf_mk_item(
              nullptr,
              std::vector<AlVal>{
                al_sym("atom"),
                al_at_c<1>(ahd),
                ahn,
                int64_t{-1},
                int64_t{-1},
                int64_t{-1},
                true,
              },
              ""
            ), as2),
            nullptr
          ), hc1);
        }
      }
    }
  } else {
    return std::make_tuple(std::vector<AlVal>{al_sym("hole"), hcnt}, al_fx_add(hcnt, int64_t{1}));
  }
}

/// Re-index holes in deterministic left-to-right DFS order so hole IDs are contiguous 0..H-1.
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_disc_reindex_holes_items(auto items, auto hcnt, auto acc) {
  if (al_is_null(items)) {
    return std::make_tuple(al_reverse(acc), hcnt);
  } else {
    const auto [nd2, hc2] = xaf_disc_reindex_holes(xaf_item_node(al_head(items)), hcnt);
    return xaf_disc_reindex_holes_items(
      al_tail(items),
      hc2,
      al_cons(xaf_mk_item(nullptr, nd2, ""), acc)
    );
  }
}

/// Relabel LGG holes sequentially (0..H-1) in deterministic left-to-right DFS order.
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_disc_reindex_holes(auto nd, auto hcnt) {
  if (al_truthy(xaf_disc_is_hole_p(nd))) {
    return std::make_tuple(std::vector<AlVal>{al_sym("hole"), hcnt}, al_fx_add(hcnt, int64_t{1}));
  } else if (al_eq(al_at_c<0>(nd), al_sym("list"))) {
    const auto [xs2, hc2] = xaf_disc_reindex_holes_items(al_at_c<1>(nd), hcnt, nullptr);
    return std::make_tuple(xaf_mk_list_node(xs2, nullptr), hc2);
  } else {
    return std::make_tuple(nd, hcnt);
  }
}

/// Fold pairwise LGG over all instances in a bucket and reindex the resulting holes.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xaf_disc_lgg_fold(auto cur, auto rest, auto hcnt) {
  if (al_truthy(xaf_disc_is_hole_p(cur)) || (hcnt > int64_t{16})) {
    return std::make_tuple(nullptr, nullptr, int64_t{0});
  } else if (al_is_null(rest)) {
    const auto [cur2, hc2] = xaf_disc_reindex_holes(cur, int64_t{0});
    if ((hc2 >= int64_t{1}) &&
      (hc2 <= int64_t{16}) &&
      al_eq(al_at_c<0>(cur2), al_sym("list")) &&
      al_is_pair(al_at_c<1>(cur2))) {
      return std::make_tuple(true, cur2, hc2);
    } else {
      return std::make_tuple(nullptr, nullptr, int64_t{0});
    }
  } else {
    const auto [nxt, hc2] = xaf_disc_lgg_pair(cur, al_at_c<0>(al_head(rest)), hcnt);
    return xaf_disc_lgg_fold(nxt, al_tail(rest), hc2);
  }
}

/// Generalize a bucket of alpha-normalized instances into a single hole-bearing template.
[[nodiscard]] AlVal xaf_disc_lgg_bucket(auto insts) {
  const auto [t0, hc0] = xaf_disc_sanitize_init(al_at_c<0>(al_head(insts)), int64_t{0});
  return xaf_disc_lgg_fold(t0, al_tail(insts), hc0);
}

/// Track enclosing binding dependencies and exact lexical scope for purity checks.
/// Extract hole values and track enclosing gensym/lexical scopes across `let`/`let*` bindings.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xaf_disc_extract_let_bnds(auto titems, auto nitems, auto gs_map, auto outer_b, auto cur_b, auto seq_p, auto new_gs, auto hmap) {
  if (al_is_null(titems) && al_is_null(nitems)) {
    return std::make_tuple(true, hmap, al_if(al_truthy(seq_p), [&]() { return gs_map; }, [&]() { return new_gs; }), cur_b);
  } else if (al_is_null(titems) || al_is_null(nitems)) {
    return std::make_tuple(nullptr, nullptr, nullptr, nullptr);
  } else {
    const auto tb = xaf_item_node(al_head(titems));
    const auto nb = xaf_item_node(al_head(nitems));
    if ((!(al_eq(al_at_c<0>(tb), al_sym("list")))) ||
      (!(al_eq(al_at_c<0>(nb), al_sym("list")))) ||
      (!(xaf_list_len(al_at_c<1>(tb)) == int64_t{2})) ||
      (!(xaf_list_len(al_at_c<1>(nb)) == int64_t{2}))) {
      return std::make_tuple(nullptr, nullptr, nullptr, nullptr);
    } else {
      const auto tlhs = xaf_item_node(al_head(al_at_c<1>(tb)));
      const auto trhs = xaf_item_node(al_head(al_tail(al_at_c<1>(tb))));
      const auto nrhs = xaf_item_node(al_head(al_tail(al_at_c<1>(nb))));
      const auto eval_b = al_if(al_truthy(seq_p), [&]() { return cur_b; }, [&]() { return outer_b; });
      const auto bnm = xaf_bnd_lhs_sym(nb);
      const auto cur_b2 = al_if(al_is_null(bnm), [&]() { return cur_b; }, [&]() { return al_put(cur_b, bnm, true); });
      const auto [ok1, hm1] = xaf_disc_extract_holes(trhs, nrhs, gs_map, eval_b, hmap);
      if (al_is_null(ok1)) {
        return std::make_tuple(nullptr, nullptr, nullptr, nullptr);
      } else if (al_truthy(xaf_is_gs_node_p(tlhs))) {
        const auto gs = al_at_c<2>(tlhs);
        return xaf_disc_extract_let_bnds(
          al_tail(titems),
          al_tail(nitems),
          al_if(al_truthy(seq_p), [&]() { return al_put(gs_map, gs, true); }, [&]() { return gs_map; }),
          outer_b,
          cur_b2,
          seq_p,
          al_put(new_gs, gs, true),
          hm1
        );
      } else {
        return xaf_disc_extract_let_bnds(
          al_tail(titems),
          al_tail(nitems),
          gs_map,
          outer_b,
          cur_b2,
          seq_p,
          new_gs,
          hm1
        );
      }
    }
  }
}

/// Recursively extract concrete hole expressions across parallel template and instance item lists.
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_disc_extract_items(auto titems, auto nitems, auto gs_map, auto cur_b, auto hmap) {
  if (al_is_null(titems) && al_is_null(nitems)) {
    return std::make_tuple(true, hmap);
  } else if (al_is_null(titems) || al_is_null(nitems)) {
    return std::make_tuple(nullptr, nullptr);
  } else {
    const auto [ok1, hm1] = xaf_disc_extract_holes(
      xaf_item_node(al_head(titems)),
      xaf_item_node(al_head(nitems)),
      gs_map,
      cur_b,
      hmap
    );
    if (al_is_null(ok1)) {
      return std::make_tuple(nullptr, nullptr);
    } else {
      return xaf_disc_extract_items(al_tail(titems), al_tail(nitems), gs_map, cur_b, hm1);
    }
  }
}

/// Record auto-gensym parameter names from a template `lambda`/`bind` header into the active gensym map.
[[nodiscard]] AlVal xaf_disc_param_gensyms(auto items, auto gs_map) {
  if (al_is_null(items)) {
    return gs_map;
  } else {
    const auto param = xaf_item_node(al_head(items));
    return xaf_disc_param_gensyms(
      al_tail(items),
      al_if(al_truthy(xaf_is_gs_node_p(param)), [&]() { return al_put(gs_map, al_at_c<2>(param), true); }, [&]() { return gs_map; })
    );
  }
}

/// Record any enclosing template gensym symbols referenced inside a hole's concrete expression.
[[nodiscard]] AlVal xaf_disc_note_captures(auto names, auto nd, auto captures) {
  if (al_is_null(names)) {
    return captures;
  } else {
    const auto name = al_head(names);
    return xaf_disc_note_captures(
      al_tail(names),
      nd,
      al_if((al_has(captures, name) || (!(al_truthy(xaf_mentions_sym(nd, name))))), [&]() { return captures; }, [&]() { return al_put(captures, name, true); })
    );
  }
}

/// Extract concrete hole expressions across `match` clauses while extending lexical scope with pattern variables.
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_disc_extract_match_cls(auto tcls, auto ncls, auto gs_map, auto cur_b, auto hmap) {
  if (al_is_null(tcls) && al_is_null(ncls)) {
    return std::make_tuple(true, hmap);
  } else if (al_is_null(tcls) || al_is_null(ncls)) {
    return std::make_tuple(nullptr, nullptr);
  } else {
    const auto tc = xaf_item_node(al_head(tcls));
    const auto nc = xaf_item_node(al_head(ncls));
    if ((!(al_eq(al_at_c<0>(tc), al_sym("list")))) ||
      (!(al_eq(al_at_c<0>(nc), al_sym("list")))) ||
      al_is_null(al_at_c<1>(tc)) ||
      al_is_null(al_at_c<1>(nc)) ||
      (!(xaf_list_len(al_at_c<1>(tc)) == xaf_list_len(al_at_c<1>(nc))))) {
      return std::make_tuple(nullptr, nullptr);
    } else {
      const auto tpat = xaf_item_node(al_head(al_at_c<1>(tc)));
      const auto npat = xaf_item_node(al_head(al_at_c<1>(nc)));
      const auto b2 = xaf_bind_pat_vars(npat, cur_b);
      const auto [ok0, hm0] = xaf_t18_disc_extract_pat(tpat, npat, gs_map, cur_b, hmap);
      if (al_is_null(ok0)) {
        return std::make_tuple(nullptr, nullptr);
      } else {
        const auto [ok1, hm1] = xaf_disc_extract_items(
          al_tail(al_at_c<1>(tc)),
          al_tail(al_at_c<1>(nc)),
          gs_map,
          b2,
          hm0
        );
        if (al_is_null(ok1)) {
          return std::make_tuple(nullptr, nullptr);
        } else {
          return xaf_disc_extract_match_cls(al_tail(tcls), al_tail(ncls), gs_map, cur_b, hm1);
        }
      }
    }
  }
}

/// Map each template hole ID to its concrete subtree and lexical bound map, recording any captured template gensyms.
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_disc_extract_holes(auto tnd, auto nd, auto gs_map, auto cur_b, auto hmap) {
  if (al_truthy(xaf_disc_is_hole_p(tnd))) {
    const auto next = al_put(hmap, al_at_c<1>(tnd), al_cons(nd, cur_b));
    const auto captures = al_get(hmap, al_sym("captures"));
    return std::make_tuple(true, al_if(al_truthy(xaf_mentions_any(nd, gs_map)), [&]() { return al_put(next, al_sym("captures"), xaf_disc_note_captures(al_map_keys(gs_map), nd, captures)); }, [&]() { return next; }));
  } else if (al_eq(al_at_c<0>(tnd), al_sym("list")) && al_eq(al_at_c<0>(nd), al_sym("list"))) {
    const auto tits = al_at_c<1>(tnd);
    const auto nits = al_at_c<1>(nd);
    if (al_is_null(tits) || (!(xaf_list_len(tits) == xaf_list_len(nits)))) {
      if (al_is_null(tits) && al_is_null(nits)) {
        return std::make_tuple(true, hmap);
      } else {
        return std::make_tuple(nullptr, nullptr);
      }
    } else {
      const auto thn = xaf_sym_low(xaf_item_node(al_head(tits)));
      if (al_equal(thn, "quote")) {
        return std::make_tuple(true, hmap);
      } else if ((al_equal(thn, "let") || al_equal(thn, "let*") || al_equal(thn, "par-let")) &&
        (xaf_list_len(tits) >= int64_t{3}) &&
        al_eq(al_at_c<0>(xaf_item_node(al_head(al_tail(tits)))), al_sym("list")) &&
        al_eq(al_at_c<0>(xaf_item_node(al_head(al_tail(nits)))), al_sym("list"))) {
        const auto [okb, hm1, gs2, b2] = xaf_disc_extract_let_bnds(
          al_at_c<1>(xaf_item_node(al_head(al_tail(tits)))),
          al_at_c<1>(xaf_item_node(al_head(al_tail(nits)))),
          gs_map,
          cur_b,
          cur_b,
          al_equal(thn, "let*"),
          gs_map,
          hmap
        );
        if (al_is_null(okb)) {
          return std::make_tuple(nullptr, nullptr);
        } else {
          return xaf_disc_extract_items(al_tail(al_tail(tits)), al_tail(al_tail(nits)), gs2, b2, hm1);
        }
      } else if (al_equal(thn, "lambda") &&
        (xaf_list_len(tits) >= int64_t{3}) &&
        al_eq(al_at_c<0>(xaf_item_node(al_head(al_tail(nits)))), al_sym("list"))) {
        const auto b2 = xaf_bind_params_map(al_at_c<1>(xaf_item_node(al_head(al_tail(nits)))), cur_b);
        const auto gs2 = xaf_disc_param_gensyms(al_at_c<1>(xaf_item_node(al_head(al_tail(tits)))), gs_map);
        const auto [_lhdr_t, lbody_t] = xaf_skip_lambda_header(al_tail(al_tail(tits)));
        const auto [_lhdr_n, lbody_n] = xaf_skip_lambda_header(al_tail(al_tail(nits)));
        return xaf_disc_extract_items(lbody_t, lbody_n, gs2, b2, hmap);
      } else if ((al_equal(thn, "mv-let") || al_equal(thn, "bind")) &&
        (xaf_list_len(tits) >= int64_t{4}) &&
        al_eq(al_at_c<0>(xaf_item_node(al_head(al_tail(nits)))), al_sym("list"))) {
        const auto [okp, hm1] = xaf_disc_extract_holes(
          xaf_item_node(al_nth(int64_t{2}, tits)),
          xaf_item_node(al_nth(int64_t{2}, nits)),
          gs_map,
          cur_b,
          hmap
        );
        if (al_is_null(okp)) {
          return std::make_tuple(nullptr, nullptr);
        } else {
          const auto b2 = xaf_bind_params_map(al_at_c<1>(xaf_item_node(al_head(al_tail(nits)))), cur_b);
          const auto gs2 = xaf_disc_param_gensyms(al_at_c<1>(xaf_item_node(al_head(al_tail(tits)))), gs_map);
          return xaf_disc_extract_items(
            al_tail(al_tail(al_tail(tits))),
            al_tail(al_tail(al_tail(nits))),
            gs2,
            b2,
            hm1
          );
        }
      } else if (al_equal(thn, "match") && (xaf_list_len(tits) >= int64_t{2})) {
        const auto [ok1, hm1] = xaf_disc_extract_holes(
          xaf_item_node(al_head(al_tail(tits))),
          xaf_item_node(al_head(al_tail(nits))),
          gs_map,
          cur_b,
          hmap
        );
        if (al_is_null(ok1)) {
          return std::make_tuple(nullptr, nullptr);
        } else {
          return xaf_disc_extract_match_cls(
            al_tail(al_tail(tits)),
            al_tail(al_tail(nits)),
            gs_map,
            cur_b,
            hm1
          );
        }
      } else if (al_equal(thn, "if-some") ||
        al_equal(thn, "when-some") ||
        al_equal(thn, "if-match") ||
        al_equal(thn, "when-match")) {
        return xaf_t18_disc_extract_form(thn, tits, nits, gs_map, cur_b, hmap);
      } else {
        return xaf_disc_extract_items(tits, nits, gs_map, cur_b, hmap);
      }
    }
  } else {
    return std::make_tuple(true, hmap);
  }
}

/// Purity-safe repeated-param collapsing across all instances in the bucket.
/// Intersect hole purity flags across instances so only holes pure at every site can be merged.
[[nodiscard]] AlVal xaf_disc_update_purity(auto i, auto hcnt, auto hmap, auto fctx, auto pmap) {
  if (i >= hcnt) {
    return pmap;
  } else {
    const auto prev = al_get(pmap, i);
    const auto ent = al_get(hmap, i);
    const auto keep = al_and(prev, [&]() -> AlVal { return xaf_expr_pure_p(al_head(ent), al_tail(ent), fctx); });
    return xaf_disc_update_purity(
      al_fx_add(i, int64_t{1}),
      hcnt,
      hmap,
      fctx,
      al_put(pmap, i, keep)
    );
  }
}

/// Initialize all hole purity flags to `t` before intersecting across bucket instances.
// !unique: pmap: (!map i64 bool), -> (!map i64 bool)
[[nodiscard]] std::unordered_map<int64_t, bool> xaf_disc_init_pure_map(int64_t i, int64_t hcnt, std::unordered_map<int64_t, bool> pmap) {
  if (i >= hcnt) {
    return pmap;
  } else {
    return xaf_disc_init_pure_map(al_fx_add(i, int64_t{1}), hcnt, al_put(pmap, i, true));
  }
}

/// Seed candidate mergeable hole pairs `(i . j)` from the first instance where both holes are pure and identical.
[[nodiscard]] AlVal xaf_disc_init_pairs_inner(auto i, auto j, auto hcnt, auto hmap, auto pmap, auto acc) {
  if (j >= hcnt) {
    return acc;
  } else {
    const auto ok = al_and(
      al_get(pmap, i),
      [&]() -> AlVal {
        return al_and(
          al_get(pmap, j),
          [&]() -> AlVal {
            return xaf_disc_exact_eq(al_head(al_get(hmap, i)), al_head(al_get(hmap, j)));
          }
        );
      }
    );
    return xaf_disc_init_pairs_inner(
      i,
      al_fx_add(j, int64_t{1}),
      hcnt,
      hmap,
      pmap,
      al_if(al_truthy(ok), [&]() { return al_cons(al_cons(i, j), acc); }, [&]() { return acc; })
    );
  }
}

/// Collect all initial pure identical hole pairs `(i . j)` across `0 <= i < j < hcnt`.
[[nodiscard]] AlVal xaf_disc_init_pairs_outer(auto i, auto hcnt, auto hmap, auto pmap, auto acc) {
  if (i >= hcnt) {
    return al_reverse(acc);
  } else {
    return xaf_disc_init_pairs_outer(
      al_fx_add(i, int64_t{1}),
      hcnt,
      hmap,
      pmap,
      xaf_disc_init_pairs_inner(i, al_fx_add(i, int64_t{1}), hcnt, hmap, pmap, acc)
    );
  }
}

/// Retain only hole pairs that remain pure and structurally identical in the current instance.
[[nodiscard]] AlVal xaf_disc_filter_pairs(auto pairs, auto hmap, auto pmap, auto acc) {
  if (al_is_null(pairs)) {
    return al_reverse(acc);
  } else {
    const auto pr = al_head(pairs);
    const auto h1 = al_head(pr);
    const auto h2 = al_tail(pr);
    const auto keep = al_and(
      al_get(pmap, h1),
      [&]() -> AlVal {
        return al_and(
          al_get(pmap, h2),
          [&]() -> AlVal {
            return xaf_disc_exact_eq(al_head(al_get(hmap, h1)), al_head(al_get(hmap, h2)));
          }
        );
      }
    );
    return xaf_disc_filter_pairs(
      al_tail(pairs),
      hmap,
      pmap,
      al_if(al_truthy(keep), [&]() { return al_cons(pr, acc); }, [&]() { return acc; })
    );
  }
}

/// Extract holes across every bucket instance to compute mergeable pure pairs and captured binders.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xaf_disc_check_bucket_loop(auto tnd, auto insts, auto hcnt, auto first_p, auto pmap, auto pairs, auto captures, auto scoped_p) {
  if (al_is_null(insts)) {
    return std::make_tuple(true, pairs, captures);
  } else {
    const auto inst = al_head(insts);
    const auto nd = al_at_c<0>(inst);
    const auto bound = al_at_c<1>(inst);
    const auto fctx = al_at_c<2>(inst);
    const auto [ok, hmap] = xaf_disc_extract_holes(
      tnd,
      nd,
      AlMap{},
      bound,
      al_put(AlMap{}, al_sym("captures"), captures)
    );
    if (al_is_null(ok) ||
      ((!al_truthy(scoped_p)) &&
        (!(al_list_empty(al_map_keys(al_get(hmap, al_sym("captures")))))))) {
      return std::make_tuple(nullptr, nullptr, nullptr);
    } else {
      const auto pmap2 = xaf_disc_update_purity(int64_t{0}, hcnt, hmap, fctx, pmap);
      const auto pairs2 = al_if(al_truthy(first_p), [&]() { return xaf_disc_init_pairs_outer(int64_t{0}, hcnt, hmap, pmap2, nullptr); }, [&]() { return xaf_disc_filter_pairs(pairs, hmap, pmap2, nullptr); });
      return xaf_disc_check_bucket_loop(
        tnd,
        al_tail(insts),
        hcnt,
        nullptr,
        pmap2,
        pairs2,
        al_get(hmap, al_sym("captures")),
        scoped_p
      );
    }
  }
}

/// Find the earliest canonical hole ID that a repeated pure hole merges into, or -1 if distinct.
[[nodiscard]] AlVal xaf_disc_find_merge_parent(auto h, auto pairs) {
  if (al_is_null(pairs)) {
    return int64_t{-1};
  } else if (al_tail(al_head(pairs)) == h) {
    return al_head(al_head(pairs));
  } else {
    return xaf_disc_find_merge_parent(h, al_tail(pairs));
  }
}

/// Assign parameter names `p0..p5` to unique/merged holes, rejecting templates outside 1..6 parameters.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xaf_disc_assign_params_loop(auto h, auto hcnt, auto pairs, auto h_to_p, auto pcnt, auto params_rev) {
  if (h >= hcnt) {
    if ((pcnt >= int64_t{1}) && (pcnt <= int64_t{6})) {
      return std::make_tuple(true, h_to_p, al_reverse(params_rev));
    } else {
      return std::make_tuple(nullptr, nullptr, nullptr);
    }
  } else {
    const auto par = xaf_disc_find_merge_parent(h, pairs);
    if (par >= int64_t{0}) {
      return xaf_disc_assign_params_loop(
        al_fx_add(h, int64_t{1}),
        hcnt,
        pairs,
        al_put(h_to_p, h, al_get(h_to_p, par)),
        pcnt,
        params_rev
      );
    } else if (pcnt >= int64_t{6}) {
      return std::make_tuple(nullptr, nullptr, nullptr);
    } else {
      const auto pname = al_cat("p", al_str(pcnt));
      return xaf_disc_assign_params_loop(
        al_fx_add(h, int64_t{1}),
        hcnt,
        pairs,
        al_put(h_to_p, h, pname),
        al_fx_add(pcnt, int64_t{1}),
        al_cons(pname, params_rev)
      );
    }
  }
}

/// Expose a binder as a syntax argument only when a hole uses it. The macro
/// reuses the caller's binder and splices its dependent fragment verbatim.
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_disc_binder_params(auto names, auto idx, auto lifted, auto params) {
  if (al_is_null(names)) {
    return std::make_tuple(lifted, params);
  } else {
    const auto pname = al_cat("b", al_str(idx));
    return xaf_disc_binder_params(
      al_tail(names),
      al_fx_add(idx, int64_t{1}),
      al_put(lifted, al_head(names), pname),
      al_cons(pname, params)
    );
  }
}

/// Build a synthetic `,param` unquote node for inserting a macro parameter into a quasiquote template.
[[nodiscard]] AlVal xaf_disc_unquote_param(auto name) {
  return std::vector<AlVal>{
    al_sym("quote"),
    ",",
    xaf_mk_sym_item(name),
    int64_t{-1},
    int64_t{-1},
    int64_t{-1},
  };
}

/// Replace holes and lifted binders with unquoted parameters across a list of template items.
[[nodiscard]] AlVal xaf_disc_fill_holes_items(auto items, auto h_to_p, auto lifted, auto acc) {
  if (al_is_null(items)) {
    return al_reverse(acc);
  } else {
    const auto nd2 = xaf_disc_fill_holes(xaf_item_node(al_head(items)), h_to_p, lifted);
    return xaf_disc_fill_holes_items(
      al_tail(items),
      h_to_p,
      lifted,
      al_cons(xaf_mk_item(nullptr, nd2, ""), acc)
    );
  }
}

/// Substitute LGG holes and captured scoped binders with `,pN` / `,bN` unquotes to form a macro template.
[[nodiscard]] AlVal xaf_disc_fill_holes(auto nd, auto h_to_p, auto lifted) {
  if (al_truthy(xaf_disc_is_hole_p(nd))) {
    return xaf_disc_unquote_param(al_get(h_to_p, al_at_c<1>(nd)));
  } else if (al_truthy(xaf_is_gs_node_p(nd)) && al_has(lifted, al_at_c<2>(nd))) {
    return xaf_disc_unquote_param(al_get(lifted, al_at_c<2>(nd)));
  } else if (al_eq(al_at_c<0>(nd), al_sym("list")) && (!(al_equal(xaf_list_head_low(nd), "quote")))) {
    return xaf_mk_list_node(
      xaf_disc_fill_holes_items(al_at_c<1>(nd), h_to_p, lifted, nullptr),
      nullptr
    );
  } else {
    return nd;
  }
}

/// Canonical renumbering of surviving auto-gensyms to v0#, v1#, ...
/// Renumber surviving auto-gensym binders inside `let`/`let*` headers to canonical `v0#`, `v1#`, ... order.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xaf_disc_renum_let_bnds(auto bitems, auto outer_ren, auto cur_ren, auto gcnt, auto seq_p, auto acc) {
  if (al_is_null(bitems)) {
    return std::make_tuple(al_reverse(acc), cur_ren, gcnt);
  } else {
    const auto bnd = xaf_item_node(al_head(bitems));
    if (al_eq(al_at_c<0>(bnd), al_sym("list")) && (xaf_list_len(al_at_c<1>(bnd)) == int64_t{2})) {
      const auto lhs = xaf_item_node(al_head(al_at_c<1>(bnd)));
      const auto rhs = xaf_item_node(al_head(al_tail(al_at_c<1>(bnd))));
      const auto eval_ren = al_if(al_truthy(seq_p), [&]() { return cur_ren; }, [&]() { return outer_ren; });
      const auto [rhs2, g1] = xaf_disc_renum_gs(rhs, eval_ren, gcnt);
      if (al_truthy(xaf_is_gs_node_p(lhs))) {
        const auto old = al_at_c<2>(lhs);
        const auto ngs = al_cat("v", al_str(g1), "#");
        const auto lhs2 = std::vector<AlVal>{
          al_sym("atom"),
          ngs,
          ngs,
          int64_t{-1},
          int64_t{-1},
          int64_t{-1},
          true,
        };
        const auto nb = xaf_mk_list_node(
          al_list(xaf_mk_item(nullptr, lhs2, ""), xaf_mk_item(nullptr, rhs2, "")),
          nullptr
        );
        return xaf_disc_renum_let_bnds(
          al_tail(bitems),
          outer_ren,
          al_put(cur_ren, old, ngs),
          al_fx_add(g1, int64_t{1}),
          seq_p,
          al_cons(xaf_mk_item(nullptr, nb, ""), acc)
        );
      } else {
        const auto nb = xaf_mk_list_node(
          al_list(xaf_mk_item(nullptr, lhs, ""), xaf_mk_item(nullptr, rhs2, "")),
          nullptr
        );
        return xaf_disc_renum_let_bnds(
          al_tail(bitems),
          outer_ren,
          cur_ren,
          g1,
          seq_p,
          al_cons(xaf_mk_item(nullptr, nb, ""), acc)
        );
      }
    } else {
      return xaf_disc_renum_let_bnds(
        al_tail(bitems),
        outer_ren,
        cur_ren,
        gcnt,
        seq_p,
        al_cons(al_head(bitems), acc)
      );
    }
  }
}

/// Apply canonical auto-gensym renumbering across a list of template items.
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_disc_renum_items(auto items, auto ren, auto gcnt, auto acc) {
  if (al_is_null(items)) {
    return std::make_tuple(al_reverse(acc), gcnt);
  } else {
    const auto [nd2, g1] = xaf_disc_renum_gs(xaf_item_node(al_head(items)), ren, gcnt);
    return xaf_disc_renum_items(
      al_tail(items),
      ren,
      g1,
      al_cons(xaf_mk_item(nullptr, nd2, ""), acc)
    );
  }
}

/// Renumber surviving auto-gensym parameters in `lambda`/`bind` headers to canonical `vN#` names.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xaf_disc_renum_params(auto items, auto ren, auto gcnt, auto acc) {
  if (al_is_null(items)) {
    return std::make_tuple(xaf_mk_list_node(al_reverse(acc), nullptr), ren, gcnt);
  } else {
    const auto param = xaf_item_node(al_head(items));
    if (al_truthy(xaf_is_gs_node_p(param))) {
      const auto gs = al_cat("v", al_str(gcnt), "#");
      return xaf_disc_renum_params(
        al_tail(items),
        al_put(ren, al_at_c<2>(param), gs),
        al_fx_add(gcnt, int64_t{1}),
        al_cons(xaf_mk_sym_item(gs), acc)
      );
    } else {
      return xaf_disc_renum_params(al_tail(items), ren, gcnt, al_cons(al_head(items), acc));
    }
  }
}

/// Walk a template to canonically renumber remaining auto-gensyms in deterministic DFS order.
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_disc_renum_gs(auto nd, auto ren, auto gcnt) {
  if (!al_is_null(xaf_unq_inner(nd))) {
    return std::make_tuple(nd, gcnt);
  } else if (al_eq(al_at_c<0>(nd), al_sym("atom"))) {
    if (al_truthy(xaf_is_gs_node_p(nd)) && al_has(ren, al_at_c<2>(nd))) {
      const auto ngs = al_get(ren, al_at_c<2>(nd));
      return std::make_tuple(std::vector<AlVal>{
        al_sym("atom"),
        ngs,
        ngs,
        int64_t{-1},
        int64_t{-1},
        int64_t{-1},
        true,
      }, gcnt);
    } else {
      return std::make_tuple(nd, gcnt);
    }
  } else if (al_eq(al_at_c<0>(nd), al_sym("quote"))) {
    return std::make_tuple(nd, gcnt);
  } else if (al_eq(al_at_c<0>(nd), al_sym("list"))) {
    const auto items = al_at_c<1>(nd);
    if (al_is_null(items)) {
      return std::make_tuple(nd, gcnt);
    } else {
      const auto hn = xaf_sym_low(xaf_item_node(al_head(items)));
      if (al_equal(hn, "quote")) {
        return std::make_tuple(nd, gcnt);
      } else if ((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) &&
        (xaf_list_len(items) >= int64_t{3}) &&
        al_eq(al_at_c<0>(xaf_item_node(al_head(al_tail(items)))), al_sym("list"))) {
        const auto [b2, ren2, g1] = xaf_disc_renum_let_bnds(
          al_at_c<1>(xaf_item_node(al_head(al_tail(items)))),
          ren,
          ren,
          gcnt,
          al_equal(hn, "let*"),
          nullptr
        );
        const auto [bd2, g2] = xaf_disc_renum_items(al_tail(al_tail(items)), ren2, g1, nullptr);
        return std::make_tuple(xaf_mk_list_node(
          al_cons(al_head(items), al_cons(xaf_mk_item(nullptr, xaf_mk_list_node(b2, nullptr), ""), bd2)),
          nullptr
        ), g2);
      } else if (al_equal(hn, "lambda") &&
        (xaf_list_len(items) >= int64_t{3}) &&
        al_eq(al_at_c<0>(xaf_item_node(al_head(al_tail(items)))), al_sym("list"))) {
        const auto [params, ren2, g1] = xaf_disc_renum_params(
          al_at_c<1>(xaf_item_node(al_head(al_tail(items)))),
          ren,
          gcnt,
          nullptr
        );
        const auto [lhdr, lbody] = xaf_skip_lambda_header(al_tail(al_tail(items)));
        const auto [body, g2] = xaf_disc_renum_items(lbody, ren2, g1, nullptr);
        return std::make_tuple(xaf_mk_list_node(
          al_cons(al_head(items), al_cons(xaf_mk_item(nullptr, params, ""), xaf_append(lhdr, body))),
          nullptr
        ), g2);
      } else if ((al_equal(hn, "mv-let") || al_equal(hn, "bind")) &&
        (xaf_list_len(items) >= int64_t{4}) &&
        al_eq(al_at_c<0>(xaf_item_node(al_head(al_tail(items)))), al_sym("list"))) {
        const auto [producer, g1] = xaf_disc_renum_gs(xaf_item_node(al_nth(int64_t{2}, items)), ren, gcnt);
        const auto [params, ren2, g2] = xaf_disc_renum_params(
          al_at_c<1>(xaf_item_node(al_head(al_tail(items)))),
          ren,
          g1,
          nullptr
        );
        const auto [body, g3] = xaf_disc_renum_items(al_tail(al_tail(al_tail(items))), ren2, g2, nullptr);
        return std::make_tuple(xaf_mk_list_node(
          al_cons(al_head(items), al_cons(xaf_mk_item(nullptr, params, ""), al_cons(xaf_mk_item(nullptr, producer, ""), body))),
          nullptr
        ), g3);
      } else {
        const auto [xs2, g1] = xaf_disc_renum_items(items, ren, gcnt, nullptr);
        return std::make_tuple(xaf_mk_list_node(xs2, nullptr), g1);
      }
    }
  } else {
    return std::make_tuple(nd, gcnt);
  }
}

/// Build a lookup map of a candidate template's declared parameter names.
[[nodiscard]] AlVal xaf_disc_make_pset(auto params, auto acc) {
  if (al_is_null(params)) {
    return acc;
  } else {
    return xaf_disc_make_pset(al_tail(params), al_put(acc, al_head(params), true));
  }
}

/// Certify a discovered `(params, tmpl)` pair using the same Tier 2 validator used by `--fold-macros`.
[[nodiscard]] AlVal xaf_disc_validate_cand(auto params, auto tmpl) {
  const auto k = xaf_list_len(params);
  if ((k < int64_t{1}) ||
    (k > int64_t{6}) ||
    (!(al_eq(al_at_c<0>(tmpl), al_sym("list")))) ||
    al_is_null(al_at_c<1>(tmpl)) ||
    al_truthy(xaf_t2_bad_tmpl_head_p(xaf_item_node(al_head(al_at_c<1>(tmpl)))))) {
    return nullptr;
  } else {
    const auto pset = xaf_disc_make_pset(params, AlMap{});
    const auto fctx0 = std::vector<AlVal>{
      AlMap{},
      nullptr,
      AlMap{},
      AlMap{},
      nullptr,
      AlMap{},
      AlMap{},
      nullptr,
      AlMap{},
    };
    const auto [okt, used] = xaf_t2_validate_tmpl(tmpl, pset, nullptr, AlMap{}, fctx0);
    return al_and(okt, [&]() -> AlVal { return xaf_t2_all_params_used_p(params, used); });
  }
}

/// Collect free literal symbols in a candidate template (for non-anaphoric check)
/// Collect free literal symbols from `let`/`let*` binding RHSs while adding LHS binders to template-local scope.
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_disc_tmpl_free_let_bnds(auto bitems, auto outer_l, auto cur_l, auto seq_p, auto acc) {
  if (al_is_null(bitems)) {
    return std::make_tuple(cur_l, acc);
  } else {
    const auto bnd = xaf_item_node(al_head(bitems));
    if (al_eq(al_at_c<0>(bnd), al_sym("list")) && (xaf_list_len(al_at_c<1>(bnd)) == int64_t{2})) {
      const auto lhs = xaf_item_node(al_head(al_at_c<1>(bnd)));
      const auto rhs = xaf_item_node(al_head(al_tail(al_at_c<1>(bnd))));
      const auto acc1 = xaf_disc_tmpl_free_syms(
        rhs,
        al_if(al_truthy(seq_p), [&]() { return cur_l; }, [&]() { return outer_l; }),
        acc
      );
      const auto bnm = xaf_bnd_lhs_sym(bnd);
      const auto cur_l2 = al_if(al_is_null(bnm), [&]() { return cur_l; }, [&]() { return al_put(cur_l, bnm, true); });
      return xaf_disc_tmpl_free_let_bnds(al_tail(bitems), outer_l, cur_l2, seq_p, acc1);
    } else {
      return xaf_disc_tmpl_free_let_bnds(al_tail(bitems), outer_l, cur_l, seq_p, acc);
    }
  }
}

/// Accumulate free literal symbols across a list of template items.
[[nodiscard]] AlVal xaf_disc_tmpl_free_items(auto items, auto tloc, auto acc) {
  if (al_is_null(items)) {
    return acc;
  } else {
    return xaf_disc_tmpl_free_items(
      al_tail(items),
      tloc,
      xaf_disc_tmpl_free_syms(xaf_item_node(al_head(items)), tloc, acc)
    );
  }
}

/// Collect all free literal symbols in a candidate template to filter out anaphoric captures.
[[nodiscard]] AlVal xaf_disc_tmpl_free_syms(auto nd, auto tloc, auto acc) {
  if (!al_is_null(xaf_unq_inner(nd))) {
    return acc;
  } else if (al_eq(al_at_c<0>(nd), al_sym("quote"))) {
    return acc;
  } else if (al_eq(al_at_c<0>(nd), al_sym("atom"))) {
    if (al_truthy(xaf_is_sym_node(nd)) && (!al_truthy(xaf_is_gs_node_p(nd)))) {
      const auto low = al_at_c<2>(nd);
      if (al_equal(low, "nil") ||
        al_equal(low, "t") ||
        (al_at_c<0>(low) == int64_t{58}) ||
        (al_at_c<0>(low) == int64_t{33}) ||
        al_has(tloc, low)) {
        return acc;
      } else {
        return al_cons(low, acc);
      }
    } else {
      return acc;
    }
  } else if (al_eq(al_at_c<0>(nd), al_sym("list"))) {
    const auto items = al_at_c<1>(nd);
    if (al_is_null(items)) {
      return acc;
    } else {
      const auto hn = xaf_sym_low(xaf_item_node(al_head(items)));
      if (al_equal(hn, "quote")) {
        return acc;
      } else if ((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) &&
        (xaf_list_len(items) >= int64_t{3}) &&
        al_eq(al_at_c<0>(xaf_item_node(al_head(al_tail(items)))), al_sym("list"))) {
        const auto [tloc2, acc1] = xaf_disc_tmpl_free_let_bnds(
          al_at_c<1>(xaf_item_node(al_head(al_tail(items)))),
          tloc,
          tloc,
          al_equal(hn, "let*"),
          acc
        );
        return xaf_disc_tmpl_free_items(al_tail(al_tail(items)), tloc2, acc1);
      } else if (al_equal(hn, "lambda") &&
        (xaf_list_len(items) >= int64_t{3}) &&
        al_eq(al_at_c<0>(xaf_item_node(al_head(al_tail(items)))), al_sym("list"))) {
        const auto [_lhdr, lbody] = xaf_skip_lambda_header(al_tail(al_tail(items)));
        return xaf_disc_tmpl_free_items(
          lbody,
          xaf_bind_params_map(al_at_c<1>(xaf_item_node(al_head(al_tail(items)))), tloc),
          acc
        );
      } else if ((al_equal(hn, "mv-let") || al_equal(hn, "bind")) &&
        (xaf_list_len(items) >= int64_t{4}) &&
        al_eq(al_at_c<0>(xaf_item_node(al_head(al_tail(items)))), al_sym("list"))) {
        const auto acc1 = xaf_disc_tmpl_free_syms(xaf_item_node(al_nth(int64_t{2}, items)), tloc, acc);
        return xaf_disc_tmpl_free_items(
          al_tail(al_tail(al_tail(items))),
          xaf_bind_params_map(al_at_c<1>(xaf_item_node(al_head(al_tail(items)))), tloc),
          acc1
        );
      } else {
        return xaf_disc_tmpl_free_items(items, tloc, acc);
      }
    }
  } else {
    return acc;
  }
}

/// Test whether any free literal symbol in a template is shadowed by a site's lexical bindings.
[[nodiscard]] AlVal xaf_disc_captures_bound_p(auto fsyms, auto bound) {
  if (al_is_null(fsyms)) {
    return nullptr;
  } else if (al_has(bound, al_head(fsyms))) {
    return true;
  } else {
    return xaf_disc_captures_bound_p(al_tail(fsyms), bound);
  }
}

/// Exact O(1) structural pre-filter on child 1 & child 2 of a template list.
/// Returns nil (wildcard) or #(list len head-low) / #(list-len len) / #(atom low).
[[nodiscard]] AlVal xaf_disc_child_flt(auto tc) {
  if (!al_is_null(xaf_unq_inner(tc))) {
    return nullptr;
  } else if (al_eq(al_at_c<0>(tc), al_sym("atom"))) {
    if (al_truthy(xaf_is_gs_node_p(tc))) {
      return nullptr;
    } else {
      return std::vector<AlVal>{al_sym("atom"), al_at_c<2>(tc)};
    }
  } else if (al_eq(al_at_c<0>(tc), al_sym("list"))) {
    const auto its = al_at_c<1>(tc);
    if (al_is_null(its)) {
      return std::vector<AlVal>{al_sym("list-len"), int64_t{0}};
    } else {
      const auto hd = xaf_item_node(al_head(its));
      if (al_is_null(xaf_unq_inner(hd)) &&
        al_truthy(xaf_is_sym_node(hd)) &&
        (!al_truthy(xaf_is_gs_node_p(hd)))) {
        return std::vector<AlVal>{al_sym("list"), xaf_list_len(its), al_at_c<2>(hd)};
      } else {
        return std::vector<AlVal>{al_sym("list-len"), xaf_list_len(its)};
      }
    }
  } else {
    return nullptr;
  }
}

/// Evaluate a precomputed O(1) structural child filter (`'atom`, `'list`, or `'list-len`) against a candidate CST child node.
[[nodiscard]] AlVal xaf_disc_child_match_p(auto flt, auto nc) {
  if (al_is_null(flt)) {
    return true;
  } else {
    const auto fk = al_at_c<0>(flt);
    if (al_eq(fk, al_sym("atom"))) {
      return (al_eq(al_at_c<0>(nc), al_sym("atom")) && al_equal(al_at_c<2>(nc), al_at_c<1>(flt)));
    } else if (al_eq(fk, al_sym("list"))) {
      return al_and(
        al_eq(al_at_c<0>(nc), al_sym("list")),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto its = al_at_c<1>(nc);
            return al_and(
              al_is_pair(its),
              [&]() -> AlVal {
                return [&]() -> AlVal {
                  const auto hd = xaf_item_node(al_head(its));
                  return al_and(
                    xaf_is_sym_node(hd),
                    [&]() -> AlVal {
                      return (al_equal(al_at_c<2>(hd), al_at_c<2>(flt)) && (xaf_list_len(its) == al_at_c<1>(flt)));
                    }
                  );
                }();
              }
            );
          }();
        }
      );
    } else {
      return (al_eq(al_at_c<0>(nc), al_sym("list")) && (xaf_list_len(al_at_c<1>(nc)) == al_at_c<1>(flt)));
    }
  }
}

/// Apply child-1 and child-2 structural pre-filters to reject non-matching macro sites before running the full Tier 2 matcher.
[[nodiscard]] AlVal xaf_disc_node_flt_ok(auto f1, auto f2, auto nd) {
  const auto its = al_at_c<1>(nd);
  return al_and(
    al_or(
      al_is_null(f1),
      [&]() -> AlVal {
        return xaf_disc_child_match_p(f1, xaf_item_node(al_head(al_tail(its))));
      }
    ),
    [&]() -> AlVal {
      return al_or(
        al_is_null(f2),
        [&]() -> AlVal {
          return xaf_disc_child_match_p(f2, xaf_item_node(al_nth(int64_t{2}, its)));
        }
      );
    }
  );
}

/// Count non-overlapping Tier 2 foldable matches and exact AST node savings across candidate sites.
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_disc_count_matches_loop(auto spec, auto fsyms, auto f1, auto f2, auto sites, auto rem_cnt, auto min_need, auto cur_file, auto skip_until, auto cnt, auto savings) {
  if (al_is_null(sites)) {
    return std::make_tuple(cnt, savings);
  } else if (al_fx_add(cnt, rem_cnt) < min_need) {
    return std::make_tuple(int64_t{0}, int64_t{0});
  } else {
    const auto s = al_head(sites);
    const auto fidx = al_at_c<0>(s);
    const auto in_id = al_at_c<1>(s);
    const auto out_id = al_at_c<2>(s);
    const auto nd = al_at_c<3>(s);
    const auto bound = al_at_c<4>(s);
    const auto fctx = al_at_c<5>(s);
    const auto sk = al_if((fidx == cur_file), [&]() { return skip_until; }, [&]() { return int64_t{-1}; });
    if ((in_id <= sk) ||
      (!(al_truthy(xaf_disc_node_flt_ok(f1, f2, nd)))) ||
      al_truthy(xaf_disc_captures_bound_p(fsyms, bound))) {
      return xaf_disc_count_matches_loop(
        spec,
        fsyms,
        f1,
        f2,
        al_tail(sites),
        al_fx_sub(rem_cnt, int64_t{1}),
        min_need,
        fidx,
        sk,
        cnt,
        savings
      );
    } else {
      const auto [ok, call_nd, ncnt] = xaf_try_one_t2_core(
        spec,
        nd,
        bound,
        fctx,
        true,
        al_at_c<7>(s),
        al_at_c<6>(s),
        al_at_c<8>(s)
      );
      if (al_truthy(ok)) {
        const auto old_sz = al_if((al_at_c<8>(s) > int64_t{0}), [&]() { return al_at_c<8>(s); }, [&]() { return xaf_ast_node_count(nd); });
        return xaf_disc_count_matches_loop(
          spec,
          fsyms,
          f1,
          f2,
          al_tail(sites),
          al_fx_sub(rem_cnt, int64_t{1}),
          min_need,
          fidx,
          out_id,
          al_fx_add(cnt, int64_t{1}),
          al_fx_add(savings, al_fx_sub(old_sz, ncnt))
        );
      } else {
        return xaf_disc_count_matches_loop(
          spec,
          fsyms,
          f1,
          f2,
          al_tail(sites),
          al_fx_sub(rem_cnt, int64_t{1}),
          min_need,
          fidx,
          sk,
          cnt,
          savings
        );
      }
    }
  }
}

/// Build the secondary site-index key (`:A:<atom>` or `:L:<len>:<head>`) from a template's child-1 filter to narrow candidate site lookups.
[[nodiscard]] AlVal xaf_disc_tmpl_subkey(auto hak, auto f1) {
  if (al_is_null(f1)) {
    return nullptr;
  } else if (al_eq(al_at_c<0>(f1), al_sym("atom"))) {
    return al_cat(hak, ":A:", al_at_c<1>(f1));
  } else if (al_eq(al_at_c<0>(f1), al_sym("list"))) {
    return al_cat(hak, ":L:", al_str(al_at_c<1>(f1)), ":", al_at_c<2>(f1));
  } else {
    return nullptr;
  }
}

/// Measure true non-overlapping match count and AST savings for a candidate template using the Tier 2 matcher.
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_disc_count_matches(auto params, auto tmpl, auto site_idx, auto min_need) {
  const auto hak = xaf_disc_head_arity_key(tmpl);
  const auto tits = al_at_c<1>(tmpl);
  const auto f1 = al_if(al_is_pair(al_tail(tits)), [&]() { return xaf_disc_child_flt(xaf_item_node(al_head(al_tail(tits)))); }, [&]() { return nullptr; });
  const auto subk = xaf_disc_tmpl_subkey(hak, f1);
  const auto ent = al_get(site_idx, al_if(al_is_null(subk), [&]() { return hak; }, [&]() { return subk; }));
  if (al_is_null(ent) ||
    (al_head(ent) < min_need) ||
    al_truthy(xaf_has_internal_sym_loop(al_list(tmpl)))) {
    return std::make_tuple(int64_t{0}, int64_t{0});
  } else {
    const auto tot = al_head(ent);
    const auto sites = al_tail(ent);
    const auto f1_chk = al_if(al_is_null(subk), [&]() { return f1; }, [&]() { return nullptr; });
    const auto f2 = al_if((al_is_pair(al_tail(tits)) && al_is_pair(al_tail(al_tail(tits)))), [&]() { return xaf_disc_child_flt(xaf_item_node(al_nth(int64_t{2}, tits))); }, [&]() { return nullptr; });
    const auto fsyms = xaf_disc_tmpl_free_syms(tmpl, AlMap{}, nullptr);
    const auto spec = std::vector<AlVal>{"__xaf_disc_cand__", "__xaf_disc_cand__", params, tmpl};
    return xaf_disc_count_matches_loop(
      spec,
      fsyms,
      f1_chk,
      f2,
      sites,
      tot,
      min_need,
      int64_t{-1},
      int64_t{-1},
      int64_t{0},
      int64_t{0}
    );
  }
}

/// Validate, deduplicate, and score a candidate template by MDL net node gain (`savings - def_overhead`).
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_disc_score_template(auto params, auto tmpl, auto site_idx, auto min_gain, auto scoped_p, auto seen, auto cands) {
  if (!(al_truthy(xaf_disc_validate_cand(params, tmpl)))) {
    return std::make_tuple(seen, cands);
  } else {
    const auto canon = xaf_disc_canon_str(tmpl);
    if (al_has(seen, canon)) {
      return std::make_tuple(seen, cands);
    } else {
      const auto seen2 = al_put(seen, canon, true);
      const auto arity = xaf_list_len(params);
      const auto tmpl_sz = xaf_ast_node_count(tmpl);
      const auto unit_savings = al_fx_sub(tmpl_sz, al_fx_add(int64_t{1}, arity));
      const auto def_ov = al_fx_add((al_truthy(scoped_p) ? int64_t{5} : int64_t{4}), al_fx_add(arity, tmpl_sz));
      if ((!al_truthy(scoped_p)) && (unit_savings <= int64_t{0})) {
        return std::make_tuple(seen2, cands);
      } else {
        const auto need_gain = al_fx_add(min_gain, def_ov);
        const auto min_need = [&]() -> AlVal {
          if (al_truthy(scoped_p) || (need_gain <= int64_t{0})) {
            return int64_t{3};
          } else {
            const auto ceil_m = al_fx_div(al_fx_add(need_gain, al_fx_sub(unit_savings, int64_t{1})), unit_savings);
            if (ceil_m > int64_t{3}) {
              return ceil_m;
            } else {
              return int64_t{3};
            }
          }
        }();
        const auto [matches, savings] = xaf_disc_count_matches(params, tmpl, site_idx, min_need);
        const auto gain = al_fx_sub(al_if(al_truthy(scoped_p), [&]() { return savings; }, [&]() { return al_fx_mul(matches, unit_savings); }), def_ov);
        if ((matches >= int64_t{3}) && (gain >= min_gain)) {
          return std::make_tuple(seen2, al_cons(std::vector<AlVal>{gain, matches, arity, tmpl_sz, canon, params, tmpl}, cands));
        } else {
          return std::make_tuple(seen2, cands);
        }
      }
    }
  }
}

/// Generalize a family of instances via LGG, collapse pure repeated holes, renumber gensyms, and score the candidate.
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_disc_eval_family(auto insts, auto site_idx, auto min_gain, auto scoped_p, auto seen, auto cands) {
  const auto [okl, tnd, hcnt] = xaf_disc_lgg_bucket(insts);
  if (al_is_null(okl)) {
    return std::make_tuple(seen, cands);
  } else {
    const auto [okp, pairs, captures] = xaf_disc_check_bucket_loop(
      tnd,
      insts,
      hcnt,
      true,
      xaf_disc_init_pure_map(int64_t{0}, hcnt, {}),
      nullptr,
      AlMap{},
      scoped_p
    );
    if (al_is_null(okp)) {
      return std::make_tuple(seen, cands);
    } else {
      const auto [oka, h_to_p, params] = xaf_disc_assign_params_loop(int64_t{0}, hcnt, pairs, AlMap{}, int64_t{0}, nullptr);
      if (al_is_null(oka)) {
        return std::make_tuple(seen, cands);
      } else {
        const auto [lifted, binders] = xaf_disc_binder_params(al_map_keys(captures), int64_t{0}, AlMap{}, nullptr);
        const auto tmpl0 = xaf_disc_fill_holes(tnd, h_to_p, lifted);
        const auto all_params = xaf_rev_append(binders, params);
        const auto [tmpl, gfin] = xaf_disc_renum_gs(tmpl0, AlMap{}, int64_t{0});
        return xaf_disc_score_template(all_params, tmpl, site_idx, min_gain, scoped_p, seen, cands);
      }
    }
  }
}

/// Use at most five evenly spaced seeds, including the endpoints. Each pair
/// proposes a template whose support is checked against all eligible sites.
[[nodiscard]] AlVal xaf_disc_sample_seeds(auto insts, auto last, auto pos, auto picked, auto acc) {
  if (picked == int64_t{5}) {
    return al_reverse(acc);
  } else if (pos == al_fx_div(al_fx_mul(last, picked), int64_t{4})) {
    return xaf_disc_sample_seeds(
      al_tail(insts),
      last,
      al_fx_add(pos, int64_t{1}),
      al_fx_add(picked, int64_t{1}),
      al_cons(al_head(insts), acc)
    );
  } else {
    return xaf_disc_sample_seeds(al_tail(insts), last, al_fx_add(pos, int64_t{1}), picked, acc);
  }
}

/// Propose pairwise higher-order templates between one seed and remaining seeds to overcome noisy buckets.
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_disc_eval_seed_pairs(auto seed, auto rest, auto site_idx, auto min_gain, auto seen, auto cands) {
  if (al_is_null(rest)) {
    return std::make_tuple(seen, cands);
  } else {
    const auto [seen2, cands2] = xaf_disc_eval_family(
      al_list(seed, al_head(rest)),
      site_idx,
      min_gain,
      true,
      seen,
      cands
    );
    return xaf_disc_eval_seed_pairs(seed, al_tail(rest), site_idx, min_gain, seen2, cands2);
  }
}

/// Evaluate all unordered pairs of sampled bucket seeds in higher-order discovery mode.
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_disc_eval_seeds(auto seeds, auto site_idx, auto min_gain, auto seen, auto cands) {
  if (al_is_null(al_tail(seeds))) {
    return std::make_tuple(seen, cands);
  } else {
    const auto [seen2, cands2] = xaf_disc_eval_seed_pairs(
      al_head(seeds),
      al_tail(seeds),
      site_idx,
      min_gain,
      seen,
      cands
    );
    return xaf_disc_eval_seeds(al_tail(seeds), site_idx, min_gain, seen2, cands2);
  }
}

/// Run template generalization and scoring over every skeleton bucket with at least 3 instances.
[[nodiscard]] AlVal xaf_disc_eval_buckets(auto bkeys, auto bmap, auto site_idx, auto min_gain, auto scoped_p, auto seen, auto cands) {
  if (al_is_null(bkeys)) {
    return cands;
  } else {
    const auto rinsts = al_get(bmap, al_head(bkeys));
    if (al_is_null(rinsts) || al_is_null(al_tail(rinsts)) || al_is_null(al_tail(al_tail(rinsts)))) {
      return xaf_disc_eval_buckets(al_tail(bkeys), bmap, site_idx, min_gain, scoped_p, seen, cands);
    } else {
      const auto insts = al_reverse(rinsts);
      const auto [seen2, cands2] = xaf_disc_eval_family(insts, site_idx, min_gain, scoped_p, seen, cands);
      if (al_truthy(scoped_p) && al_is_pair(al_tail(al_tail(al_tail(insts))))) {
        const auto size = xaf_list_len(insts);
        const auto seeds = [&]() -> AlVal {
          if (size <= int64_t{5}) {
            return insts;
          } else {
            return xaf_disc_sample_seeds(
              insts,
              al_fx_sub(size, int64_t{1}),
              int64_t{0},
              int64_t{0},
              nullptr
            );
          }
        }();
        const auto [seen3, cands3] = xaf_disc_eval_seeds(seeds, site_idx, min_gain, seen2, cands2);
        return xaf_disc_eval_buckets(al_tail(bkeys), bmap, site_idx, min_gain, scoped_p, seen3, cands3);
      } else {
        return xaf_disc_eval_buckets(al_tail(bkeys), bmap, site_idx, min_gain, scoped_p, seen2, cands2);
      }
    }
  }
}

/// Total order comparator ranking candidates by MDL gain DESC, match count DESC, then canonical string ASC.
[[nodiscard]] bool xaf_disc_cand_better_p(std::vector<AlVal> a, std::vector<AlVal> b) {
  const auto ga = al_at_c<0>(a);
  const auto gb = al_at_c<0>(b);
  if (ga > gb) {
    return true;
  } else if (ga < gb) {
    return false;
  } else {
    const auto ma = al_at_c<1>(a);
    const auto mb = al_at_c<1>(b);
    if (ma > mb) {
      return true;
    } else if (ma < mb) {
      return false;
    } else {
      return (xaf_disc_str_cmp(al_at_c<4>(a), al_at_c<4>(b)) < int64_t{0});
    }
  }
}

/// Split a list into two alternating halves for deterministic merge sort.
template <typename A = AlVal>
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_disc_split_loop(std::vector<A> xs, std::vector<A> left, std::vector<A> right, bool toggle) {
  if (al_list_empty(xs)) {
    return std::make_tuple(left, right);
  } else if (toggle) {
    return xaf_disc_split_loop(al_tail(xs), al_cons(al_head(xs), left), right, false);
  } else {
    return xaf_disc_split_loop(al_tail(xs), left, al_cons(al_head(xs), right), true);
  }
}

/// Merge two sorted lists under a checked binary comparator.
template <typename A = AlVal>
[[nodiscard]] std::vector<A> xaf_disc_merge_loop(std::vector<A> xs, std::vector<A> ys, XafCmp<A> cmp, std::vector<A> acc) {
  if (al_list_empty(xs)) {
    return xaf_rev_append(acc, ys);
  } else if (al_list_empty(ys)) {
    return xaf_rev_append(acc, xs);
  } else if (al_truthy(cmp(al_head(xs), al_head(ys)))) {
    return xaf_disc_merge_loop(al_tail(xs), ys, cmp, al_cons(al_head(xs), acc));
  } else {
    return xaf_disc_merge_loop(xs, al_tail(ys), cmp, al_cons(al_head(ys), acc));
  }
}

/// Generic deterministic merge sort parameterized by a checked binary comparator.
template <typename A = AlVal>
[[nodiscard]] std::vector<A> xaf_disc_merge_sort(std::vector<A> xs, XafCmp<A> cmp) {
  if (al_list_empty(xs) || al_list_empty(al_tail(xs))) {
    return xs;
  } else {
    const auto [l, r] = xaf_disc_split_loop(xs, {}, {}, true);
    return xaf_disc_merge_loop(xaf_disc_merge_sort(l, cmp), xaf_disc_merge_sort(r, cmp), cmp, {});
  }
}

/// Deterministically merge-sort discovered macro candidates.
[[nodiscard]] std::vector<std::vector<AlVal>> xaf_disc_sort_cands(std::vector<std::vector<AlVal>> xs) {
  return xaf_disc_merge_sort(xs, xaf_disc_cand_better_p);
}

/// Take the top-N highest-ranked items from a list.
template <typename A = AlVal>
[[nodiscard]] std::vector<A> xaf_disc_take_loop(std::vector<A> xs, int64_t n, std::vector<A> acc) {
  if (al_list_empty(xs) || (n <= int64_t{0})) {
    return al_reverse(acc);
  } else {
    return xaf_disc_take_loop(al_tail(xs), al_fx_sub(n, int64_t{1}), al_cons(al_head(xs), acc));
  }
}

/// Format a macro parameter list as space-separated names.
[[nodiscard]] std::string xaf_disc_join_params(XafStrlist params, XafStrlist acc) {
  if (al_is_null(params)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto acc2 = al_if(al_is_null(acc), [&]() { return al_list(al_head(params)); }, [&]() { return al_cons(al_head(params), al_cons(" ", acc)); });
    return xaf_disc_join_params(al_tail(params), acc2);
  }
}

/// Allocate the next `<prefix><idx>` macro name unused anywhere in the input files.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xaf_disc_next_free_name(std::string prefix, int64_t idx, XafStrset used) {
  const auto cand = al_cat(prefix, al_str(idx));
  const auto low = al_string_downcase(cand);
  if (al_has(used, low)) {
    return xaf_disc_next_free_name(prefix, al_fx_add(idx, int64_t{1}), used);
  } else {
    return std::make_tuple(cand, al_fx_add(idx, int64_t{1}), al_put(used, low, true));
  }
}

/// Pretty-print ranked macro candidates as ready-to-paste `(defmacro ...)` blocks with MDL stats.
[[nodiscard]] AlVal xaf_disc_format_cands(auto cands, auto prefix, auto rank, auto name_idx, auto used, auto acc) {
  if (al_is_null(cands)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto c = al_head(cands);
    const auto gain = al_at_c<0>(c);
    const auto matches = al_at_c<1>(c);
    const auto arity = al_at_c<2>(c);
    const auto tmpl_sz = al_at_c<3>(c);
    const auto params = al_at_c<5>(c);
    const auto tmpl = al_at_c<6>(c);
    const auto [mname, next_idx, used2] = xaf_disc_next_free_name(
      al_narrow<std::string>(prefix),
      al_narrow<int64_t>(name_idx),
      al_narrow<XafStrset>(used)
    );
    const auto pstr = xaf_disc_join_params(params, nullptr);
    const auto qq_nd = std::vector<AlVal>{
      al_sym("quote"),
      "`",
      xaf_mk_item(nullptr, tmpl, ""),
      int64_t{-1},
      int64_t{-1},
      int64_t{-1},
    };
    const auto body_s = xaf_emit_node("", qq_nd, int64_t{2});
    const auto block = al_cat("\n\n;; [", al_str(rank), "] gain=", al_str(gain), " matches=", al_str(matches), " arity=", al_str(arity), " tmpl_nodes=", al_str(tmpl_sz), "\n(defmacro ", mname, " (", pstr, ")\n  ", body_s, ")");
    return xaf_disc_format_cands(
      al_tail(cands),
      prefix,
      al_fx_add(rank, int64_t{1}),
      next_idx,
      used2,
      al_cons(block, acc)
    );
  }
}

/// End-to-end macro discovery pipeline over `(path . src)` pairs returning formatted `defmacro` suggestions.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xaf_discover_sources(std::vector<std::pair<std::string, std::string>> src_pairs, std::vector<AlVal> dcfg) {
  const auto prefix = al_vec_get_or(dcfg, int64_t{1}, "auto-mac-");
  const auto min_gain = al_vec_get_or(dcfg, int64_t{2}, int64_t{25});
  const auto max_cnt = al_vec_get_or(dcfg, int64_t{3}, int64_t{15});
  const auto scoped_p = al_vec_get_or(dcfg, int64_t{4}, nullptr);
  if (!al_truthy(xaf_disc_valid_prefix_p(prefix))) {
    return std::make_tuple(nullptr, al_cat("alien-fmt: invalid --discover-prefix: ", prefix), nullptr);
  } else {
    const auto [ok, sites, used] = xaf_disc_parse_all_files(src_pairs, int64_t{0}, nullptr, AlMap{});
    if (al_is_null(ok)) {
      return std::make_tuple(nullptr, sites, nullptr);
    } else {
      const auto [site_idx, bmap, bkeys] = xaf_disc_index_sites(sites, scoped_p, AlMap{}, AlMap{}, nullptr);
      const auto raw_cands = xaf_disc_eval_buckets(bkeys, bmap, site_idx, min_gain, scoped_p, AlMap{}, nullptr);
      const auto sorted = xaf_disc_sort_cands(raw_cands);
      const auto top = xaf_disc_take_loop(sorted, max_cnt, {});
      const auto mode = (al_truthy(scoped_p) ? "--discover-higher-order" : "--discover-macros");
      const auto hdr = al_cat(";; alien-fmt ", mode, ": ", al_str(xaf_list_len(top)), " candidate(s) (files=", al_str(xaf_list_len(src_pairs)), " min_gain=", al_str(min_gain), " max=", al_str(max_cnt), ")");
      const auto out = al_cat(hdr, xaf_disc_format_cands(top, prefix, int64_t{1}, int64_t{1}, used, nullptr));
      return std::make_tuple(true, out, top);
    }
  }
}

/// Read all input file paths into `(path . content)` pairs for multi-file macro discovery, failing cleanly on I/O errors.
// effects: (!fs-ro !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_disc_read_files(XafStrlist files, std::vector<std::pair<std::string, std::string>> acc) {
  if (al_is_null(files)) {
    return std::make_tuple(true, al_reverse(acc));
  } else {
    const auto path = al_head(files);
    const auto [rok, src] = xaf_read_source_safe(path);
    if (al_is_null(rok)) {
      return std::make_tuple(nullptr, src);
    } else {
      return xaf_disc_read_files(al_tail(files), al_cons(al_cons(path, src), acc));
    }
  }
}

/// CLI runner for `--discover-macros` / `--discover-higher-order` that reads files and prints candidates.
// effects: (!io !fs-ro !try)
[[nodiscard]] int64_t xaf_discover_files(XafStrlist files, std::vector<AlVal> dcfg) {
  const auto [rok, src_pairs] = xaf_disc_read_files(files, {});
  if (al_is_null(rok)) {
    (void)(al_print_err(al_cat("alien-fmt: ", src_pairs)));
    return int64_t{1};
  } else {
    const auto [ok, out, top] = xaf_discover_sources(src_pairs, dcfg);
    if (al_is_null(ok)) {
      (void)(al_print_err(out));
      return int64_t{1};
    } else {
      (void)(al_print(out));
      return int64_t{0};
    }
  }
}

