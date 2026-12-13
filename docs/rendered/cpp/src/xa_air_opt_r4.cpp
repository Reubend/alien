// [Alien pure view (cpp) | 222 fns, 0 structs | 0 effectful]
// effects: pmap=3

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

[[nodiscard]] AlVal xa_air_r4_pvec_facts(auto fs, auto is_iv, int64_t lv);
[[nodiscard]] AlVal xa_air_r4d2_is_fix_sub_p(std::vector<AlVal> iv, auto vnm, auto l0_nm, int64_t step);
[[nodiscard]] AlVal xa_air_r4d2_iv_defs(std::vector<AlVal> iv, int64_t i, int64_t n, auto m);
[[nodiscard]] AlVal xa_air_r4d2_clone_base(auto bbids, std::vector<AlVal> blocks, auto vren, auto bset_n, auto sfx, auto pmap, auto acc);
[[nodiscard]] AlVal xa_air_r4sd_store_p(auto ins);
[[nodiscard]] AlVal xa_air_r4sp_all_in_lset(auto ps, auto lset);
[[nodiscard]] AlVal xa_air_r4sp_db_params(auto ps, int64_t b, auto m);
[[nodiscard]] AlVal xa_air_r4sp_db_insts(std::vector<AlVal> iv, int64_t i, int64_t n, int64_t b, auto m);
[[nodiscard]] AlVal xa_air_r4jp_mem_i(auto xs, int64_t v);
[[nodiscard]] AlVal xa_air_r4jp_ps_in(auto ps, int64_t jid, auto tset);
[[nodiscard]] AlVal xa_air_r4jp_iv_uses(std::vector<AlVal> iv, int64_t i, int64_t n, auto v);
[[nodiscard]] AlVal xa_air_r4jp_uses_outside_p(std::vector<AlVal> blocks, int64_t b, int64_t nb, int64_t jid, auto tset, auto v);
[[nodiscard]] AlVal xa_air_r4jp_rw_blks(std::vector<AlVal> blocks, int64_t b, int64_t nb, int64_t jid, int64_t tid, int64_t mid, auto tnm, auto mnm, auto tset, auto exits, auto p0nm, auto pt, auto pm, auto p0ty, auto sub_m, auto acc);
[[nodiscard]] AlVal xa_air_r4jt_pnames(auto ps, auto acc);
[[nodiscard]] AlVal xa_air_r4jt_blk_vars(std::vector<AlVal> iv, int64_t i, int64_t n, auto acc);
[[nodiscard]] AlVal xa_air_r4jt_overlap_p(auto ks, auto m);
[[nodiscard]] AlVal xa_air_r4ml_insts_ok(std::vector<AlVal> iv, int64_t i, int64_t n);
[[nodiscard]] AlVal xa_air_r4ml_match_entry(auto fn, std::vector<AlVal> blocks, auto bi, auto inst_tgts);
[[nodiscard]] AlVal xa_air_r4ml_ren_params(auto ps, auto vren, auto acc);
[[nodiscard]] AlVal xa_air_r4ml_mk_fresh_dsts(auto dsts, auto vt, auto taken, int64_t k, auto ds_acc, auto vs_acc);
[[nodiscard]] AlVal xa_air_r4s3_op_w(auto op, auto bw);
[[nodiscard]] AlVal xa_air_r4sc_count_wl(auto ops, auto wl, auto m);
[[nodiscard]] AlVal xa_air_r4en_range(int64_t i, int64_t n, auto acc);
[[nodiscard]] AlVal xa_air_r4en_sub_b0(std::vector<AlVal> iv, int64_t i, int64_t n, auto l1, auto l2, int64_t ka, int64_t kb, auto acc);
[[nodiscard]] AlVal xa_air_r4en_ren_blks(std::vector<AlVal> blks, int64_t b, int64_t nb, auto vren, auto bset_n, auto sfx, auto acc);
[[nodiscard]] AlVal xa_air_opt_r4_split_enum_fn(auto fn);
[[nodiscard]] AlVal xa_air_r4dp_blks_arity_ok(std::vector<AlVal> blks, int64_t b, int64_t nb, auto nm, int64_t np, int64_t req_var_idx);
[[nodiscard]] AlVal xa_air_r4dp_iv_arity_ok(std::vector<AlVal> iv, int64_t i, int64_t n, auto nm, int64_t np, int64_t req_var_idx);
[[nodiscard]] AlVal xa_air_r4uf_facts_ok(auto fs, auto has_fix, auto has_rng);
[[nodiscard]] AlVal xa_air_r4uf_iv_self_calls_ok(std::vector<AlVal> iv, int64_t i, int64_t n, auto fname, int64_t pidx, int64_t np, auto fw_m);
[[nodiscard]] AlVal xa_air_r4uf_scan_vb(std::vector<AlVal> blks, int64_t b, int64_t nb, auto vb, auto add_m, auto sar_m, auto ok);
[[nodiscard]] AlVal xa_air_r4uf_scan_vb_iv(std::vector<AlVal> iv, int64_t i, int64_t n, auto vb, auto add_m, auto sar_m);
[[nodiscard]] AlVal xa_air_r4uf_scan_adds(std::vector<AlVal> blks, int64_t b, int64_t nb, auto add_m, auto fw_m, auto ok);
[[nodiscard]] AlVal xa_air_r4uf_scan_adds_iv(std::vector<AlVal> iv, int64_t i, int64_t n, auto add_m, auto fw_m);
[[nodiscard]] AlVal xa_air_r4uf_scan_fws(std::vector<AlVal> blks, int64_t b, int64_t nb, auto fname, int64_t pidx, auto fw_m);
[[nodiscard]] AlVal xa_air_r4uf_scan_fws_iv(std::vector<AlVal> iv, int64_t i, int64_t n, auto fname, int64_t pidx, auto fw_m);
[[nodiscard]] AlVal xa_air_r4uf_set_nth(auto xs, int64_t k, auto nv, int64_t i, auto acc);

// local
[[nodiscard]] AlVal xa_air_r4_no_reg_p(std::vector<AlVal> blocks, int64_t b, int64_t nb) {
  if (b >= nb) {
    return true;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto at = xa_air_blk_attrs(blk);
    const auto iv = xa_air_blk_insts(blk);
    if (al_truthy(xa_air_v_has_attr_p(at, "handler")) ||
      (!(al_truthy(xa_air_r2rl_no_reg_p(iv, int64_t{0}, al_len(iv)))))) {
      return nullptr;
    } else {
      return xa_air_r4_no_reg_p(blocks, al_fx_add(b, int64_t{1}), nb);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r4_collect_vars_wl(auto ops, auto wl, auto acc) {
  if (al_is_null(ops)) {
    if (al_is_null(wl)) {
      return acc;
    } else {
      return xa_air_r4_collect_vars_wl(al_head(wl), al_tail(wl), acc);
    }
  } else {
    const auto a = al_head(ops);
    const auto tg = xa_air_v_op_tag(a);
    if (al_eq(tg, al_sym("var"))) {
      return xa_air_r4_collect_vars_wl(al_tail(ops), wl, al_put(acc, xa_air_v_op_arg1(a), true));
    } else if (al_eq(tg, al_sym("blk-ref"))) {
      return xa_air_r4_collect_vars_wl(xa_air_v_op_arg2(a), al_cons(al_tail(ops), wl), acc);
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      return xa_air_r4_collect_vars_wl(
        al_list(al_nth(int64_t{2}, a)),
        al_cons(al_tail(ops), wl),
        acc
      );
    } else {
      return xa_air_r4_collect_vars_wl(al_tail(ops), wl, acc);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r4_collect_vars_ops(auto ops, auto acc) {
  return xa_air_r4_collect_vars_wl(ops, nullptr, acc);
}

// local
[[nodiscard]] AlVal xa_air_r4_inst_vars(auto ins, auto acc) {
  return xa_air_r4_collect_vars_ops(xa_air_inst_args(ins), acc);
}

// local
[[nodiscard]] AlVal xa_air_r4_one_dst(auto ins) {
  const auto ds = xa_air_inst_dsts(ins);
  if (al_is_pair(ds) && al_is_null(al_tail(ds))) {
    return xa_air_v_dst_name(al_head(ds));
  } else {
    return nullptr;
  }
}

/// Return `(cons has-i32vec len-or--1)` from parameter `p`'s facts (fail-closed if no `(kind i32-vec)`).
// local
[[nodiscard]] AlVal xa_air_r4_param_i32vec_info(auto ps, auto vnm) {
  if (al_is_null(ps)) {
    return al_cons(nullptr, int64_t{-1});
  } else if (al_equal(xa_air_v_param_name(al_head(ps)), vnm)) {
    if (xa_list_len(al_head(ps)) < int64_t{3}) {
      return al_cons(nullptr, int64_t{-1});
    } else {
      return xa_air_r4_pvec_facts(al_nth(int64_t{2}, al_head(ps)), nullptr, int64_t{-1});
    }
  } else {
    return xa_air_r4_param_i32vec_info(al_tail(ps), vnm);
  }
}

// local
[[nodiscard]] AlVal xa_air_r4_pvec_facts(auto fs, auto is_iv, int64_t lv) {
  if (al_is_null(fs)) {
    return al_cons(is_iv, lv);
  } else if (al_is_pair(al_head(fs)) &&
    al_equal(al_str(al_head(al_head(fs))), "kind") &&
    (xa_list_len(al_head(fs)) == int64_t{2}) &&
    al_equal(al_str(al_nth(int64_t{1}, al_head(fs))), "i32-vec")) {
    return xa_air_r4_pvec_facts(al_tail(fs), true, lv);
  } else if (al_is_pair(al_head(fs)) &&
    al_equal(al_str(al_head(al_head(fs))), "len-is") &&
    (xa_list_len(al_head(fs)) == int64_t{2}) &&
    al_truthy(xa_air_s3_fixnum_p(al_nth(int64_t{1}, al_head(fs)))) &&
    (al_nth(int64_t{1}, al_head(fs)) >= int64_t{0}) &&
    (al_nth(int64_t{1}, al_head(fs)) <= int64_t{1048576})) {
    return xa_air_r4_pvec_facts(al_tail(fs), is_iv, al_nth(int64_t{1}, al_head(fs)));
  } else {
    return xa_air_r4_pvec_facts(al_tail(fs), is_iv, lv);
  }
}

/// True when `base` is an entry parameter with `((len-is L) (kind i32-vec))` and `[off, off+4)` lies strictly in bounds.
// local
[[nodiscard]] AlVal xa_air_r4_i32vec_inbounds_p(auto fn, auto base, int64_t off) {
  const auto inf = xa_air_r4_param_i32vec_info(xa_air_fn_params(fn), base);
  return al_and(
    al_head(inf),
    [&]() -> AlVal {
      return ((al_tail(inf) > int64_t{0}) &&
        (off >= int64_t{11}) &&
        (off <= int64_t{1048576}) &&
        (al_fx_add(off, int64_t{4}) <= al_fx_add(int64_t{11}, al_fx_mul(int64_t{4}, al_tail(inf)))));
    }
  );
}

/// True when `ins` is a provably non-trapping, non-volatile `(l.load (type i32) base (i off))` on an in-bounds `i32-vec` param.
// local
[[nodiscard]] AlVal xa_air_r4sb0_safe_load_p(auto fn, auto ins) {
  const auto as = xa_air_inst_args(ins);
  return al_and(
    al_equal(al_str(xa_air_inst_op(ins)), "l.load"),
    [&]() -> AlVal {
      return al_and(
        al_is_null(xa_air_inst_attrs(ins)),
        [&]() -> AlVal {
          return al_and(
            al_is_null(xa_air_inst_facts(ins)),
            [&]() -> AlVal {
              return al_and(
                (xa_list_len(as) == int64_t{3}),
                [&]() -> AlVal {
                  return al_and(
                    al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")),
                    [&]() -> AlVal {
                      return al_and(
                        al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), "i32"),
                        [&]() -> AlVal {
                          return al_and(
                            al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")),
                            [&]() -> AlVal {
                              return al_and(
                                al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("imm-i")),
                                [&]() -> AlVal {
                                  return al_and(
                                    xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{2}, as))),
                                    [&]() -> AlVal {
                                      return xa_air_r4_i32vec_inbounds_p(
                                        fn,
                                        xa_air_v_op_arg1(al_nth(int64_t{1}, as)),
                                        xa_air_v_op_arg1(al_nth(int64_t{2}, as))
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

// local
[[nodiscard]] AlVal xa_air_r4sb0_pure_op_p(std::string op) {
  return (al_equal(op, "l.sext") ||
    al_equal(op, "l.zext") ||
    al_equal(op, "l.trunc") ||
    al_equal(op, "l.eq") ||
    al_equal(op, "l.ne") ||
    al_equal(op, "l.lt") ||
    al_equal(op, "l.le") ||
    al_equal(op, "l.gt") ||
    al_equal(op, "l.ge"));
}

// local
[[nodiscard]] AlVal xa_air_r4sb0_nontrap_alu_p(std::string op) {
  return (al_equal(op, "l.sar") ||
    al_equal(op, "l.shl") ||
    al_equal(op, "l.shr") ||
    al_equal(op, "l.add") ||
    al_equal(op, "l.sub") ||
    al_equal(op, "l.and") ||
    al_equal(op, "l.or") ||
    al_equal(op, "l.xor") ||
    al_equal(op, "l.sext") ||
    al_equal(op, "l.zext") ||
    al_equal(op, "l.trunc"));
}

// local
[[nodiscard]] AlVal xa_air_r4sb0_split_insts(auto fn, std::vector<AlVal> iv, int64_t i, int64_t n, auto keep_vars, auto keep_acc, auto sink_acc) {
  if (i >= n) {
    return al_list(true, al_reverse(keep_acc), al_reverse(sink_acc));
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto d = xa_air_r4_one_dst(ins);
    const auto op = al_str(xa_air_inst_op(ins));
    if (al_truthy(xa_air_r4sd_store_p(ins))) {
      return al_list(nullptr, nullptr, nullptr);
    } else if ((!al_is_null(d)) && al_has(keep_vars, d)) {
      return xa_air_r4sb0_split_insts(
        fn,
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        keep_vars,
        al_cons(ins, keep_acc),
        sink_acc
      );
    } else if ((!al_is_null(d)) &&
      al_is_null(xa_air_inst_facts(ins)) &&
      al_is_null(xa_air_inst_attrs(ins)) &&
      (al_truthy(xa_air_r4sb0_pure_op_p(op)) || al_truthy(xa_air_r4sb0_safe_load_p(fn, ins)))) {
      return xa_air_r4sb0_split_insts(
        fn,
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        keep_vars,
        keep_acc,
        al_cons(ins, sink_acc)
      );
    } else {
      return al_list(nullptr, nullptr, nullptr);
    }
  }
}

/// Backward closure of `need` inside `iv[0 .. n - 1]`.
// local
[[nodiscard]] AlVal xa_air_r4sb0_keep_set(std::vector<AlVal> iv, int64_t i, auto need) {
  if (i < int64_t{0}) {
    return need;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto d = xa_air_r4_one_dst(ins);
    if ((!al_is_null(d)) && al_has(need, d)) {
      return xa_air_r4sb0_keep_set(iv, al_fx_sub(i, int64_t{1}), xa_air_r4_inst_vars(ins, need));
    } else {
      return xa_air_r4sb0_keep_set(iv, al_fx_sub(i, int64_t{1}), need);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r4sb0_has_b1_p(auto is) {
  if (al_is_null(is)) {
    return nullptr;
  } else if (al_equal(al_str(xa_air_v_dst_type(al_head(xa_air_inst_dsts(al_head(is))))), "b1")) {
    return true;
  } else {
    return xa_air_r4sb0_has_b1_p(al_tail(is));
  }
}

/// Append only across strictly non-trapping ALU/cast instructions that do not reference `dset` (preserves trap order!).
// local
[[nodiscard]] AlVal xa_air_r4sb0_can_append_p(std::vector<AlVal> iv, int64_t i, int64_t n, auto dset) {
  if (i >= n) {
    return true;
  } else {
    const auto ins = al_vec_ref(iv, i);
    if ((!al_truthy(xa_air_r4sb0_nontrap_alu_p(al_str(xa_air_inst_op(ins))))) ||
      al_truthy(xa_air_r4jt_overlap_p(al_map_keys(dset), xa_air_r4_inst_vars(ins, AlMap{})))) {
      return nullptr;
    } else {
      return xa_air_r4sb0_can_append_p(iv, al_fx_add(i, int64_t{1}), n, dset);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r4sb0_dsts_map(auto is, auto m) {
  if (al_is_null(is)) {
    return m;
  } else {
    const auto d = xa_air_r4_one_dst(al_head(is));
    return xa_air_r4sb0_dsts_map(
      al_tail(is),
      al_if(al_is_null(d), [&]() { return m; }, [&]() { return al_put(m, d, true); })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r4sb0_clone_insts(auto is, auto dren, auto vren, auto acc) {
  if (al_is_null(is)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(is);
    const auto d = xa_air_r4_one_dst(ins);
    const auto dty = xa_air_v_dst_type(al_head(xa_air_inst_dsts(ins)));
    const auto nd = al_get(dren, d);
    const auto nargs = xa_air_opt_subst_ops(xa_air_inst_args(ins), vren, nullptr);
    return xa_air_r4sb0_clone_insts(
      al_tail(is),
      dren,
      vren,
      al_cons(xa_air_mk_inst(
        al_list(al_list(nd, dty)),
        xa_air_inst_op(ins),
        nargs,
        nullptr,
        xa_air_inst_src(ins),
        xa_air_inst_attrs(ins)
      ), acc)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r4sb0_mk_vren(auto ks, auto sfx, auto m) {
  if (al_is_null(ks)) {
    return m;
  } else {
    return xa_air_r4sb0_mk_vren(
      al_tail(ks),
      sfx,
      al_put(m, al_head(ks), al_list(al_sym("var"), al_cat(al_head(ks), sfx)))
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r4sb0_mk_dren(auto ks, auto sfx, auto m) {
  if (al_is_null(ks)) {
    return m;
  } else {
    return xa_air_r4sb0_mk_dren(al_tail(ks), sfx, al_put(m, al_head(ks), al_cat(al_head(ks), sfx)));
  }
}

// local
[[nodiscard]] AlVal xa_air_r4sb0_reach(auto wl, std::vector<AlVal> blocks, auto bi, auto seen) {
  if (al_is_null(wl)) {
    return seen;
  } else {
    const auto b = al_head(wl);
    if (al_has(seen, b)) {
      return xa_air_r4sb0_reach(al_tail(wl), blocks, bi, seen);
    } else {
      const auto tm = xa_air_blk_term(al_vec_ref(blocks, b));
      const auto tgs = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_r2eq_targs(xa_air_term_args(tm), bi, nullptr); });
      return xa_air_r4sb0_reach(xa_rev_prepend(tgs, al_tail(wl)), blocks, bi, al_put(seen, b, true));
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r4sb0_disj_p(auto ks, auto m) {
  if (al_is_null(ks)) {
    return true;
  } else if (al_has(m, al_head(ks))) {
    return nullptr;
  } else {
    return xa_air_r4sb0_disj_p(al_tail(ks), m);
  }
}

// local
[[nodiscard]] AlVal xa_air_r4sb0_sub_subset(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto tset, auto sub_m, auto acc) {
  if (b >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else if (!(al_has(tset, b))) {
    return xa_air_r4sb0_sub_subset(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      tset,
      sub_m,
      al_cons(al_vec_ref(blocks, b), acc)
    );
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto tm = xa_air_blk_term(blk);
    const auto iv1 = xa_air_r2rl_sub_insts(xa_air_blk_insts(blk), sub_m);
    const auto tm1 = [&]() -> AlVal {
      if (al_is_null(tm)) {
        return nullptr;
      } else {
        return xa_air_mk_term(
          xa_air_term_op(tm),
          xa_air_opt_subst_ops(xa_air_term_args(tm), sub_m, nullptr),
          xa_air_term_src(tm),
          xa_air_term_attrs(tm)
        );
      }
    }();
    return xa_air_r4sb0_sub_subset(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      tset,
      sub_m,
      al_cons(xa_air_mk_blk(
        b,
        xa_air_blk_name(blk),
        xa_air_blk_params(blk),
        iv1,
        tm1,
        xa_air_blk_attrs(blk)
      ), acc)
    );
  }
}

[[nodiscard]] AlVal xa_air_opt_r4_sink_b0_cmp_fn(auto fn) {
  if (!al_truthy(xa_air_opt_loop_enabled_p(fn))) {
    return fn;
  } else {
    const auto blks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blks);
    if ((nb < int64_t{3}) || (!(al_truthy(xa_air_r4_no_reg_p(blks, int64_t{0}, nb))))) {
      return fn;
    } else {
      const auto bi = xa_air_fn_blkidx(fn);
      const auto vt = xa_air_fn_valtbl(fn);
      const auto pri = xa_air_opt_blks_pri(blks, bi);
      const auto preds_m = al_nth(int64_t{0}, pri);
      const auto rpo = al_nth(int64_t{1}, pri);
      if (!(xa_list_len(rpo) == nb)) {
        return fn;
      } else {
        const auto b0 = al_at_c<0>(blks);
        const auto iv0 = xa_air_blk_insts(b0);
        const auto n0 = al_len(iv0);
        const auto tm0 = xa_air_blk_term(b0);
        const auto it = xa_air_dbp_inst_tgts_blks(blks, int64_t{0}, nb, AlMap{});
        if ((n0 < int64_t{4}) ||
          (n0 > int64_t{8}) ||
          al_is_null(tm0) ||
          (!(al_equal(al_str(xa_air_term_op(tm0)), "br"))) ||
          (!al_is_null(xa_air_term_attrs(tm0))) ||
          al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(b0), "loop-header"))) {
          return fn;
        } else {
          const auto tas = xa_air_term_args(tm0);
          if (!((xa_list_len(tas) >= int64_t{3}) &&
            al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, tas)), al_sym("var")) &&
            al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, tas)), al_sym("blk-ref")) &&
            al_is_null(xa_air_v_op_arg2(al_nth(int64_t{1}, tas))) &&
            al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, tas)), al_sym("blk-ref")) &&
            al_is_null(xa_air_v_op_arg2(al_nth(int64_t{2}, tas))))) {
            return fn;
          } else {
            const auto tid = al_get(bi, al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, tas))));
            const auto fid = al_get(bi, al_str(xa_air_v_op_arg1(al_nth(int64_t{2}, tas))));
            const auto keep_vs = xa_air_r4sb0_keep_set(
              iv0,
              al_fx_sub(n0, int64_t{1}),
              al_put(AlMap{}, xa_air_v_op_arg1(al_nth(int64_t{0}, tas)), true)
            );
            const auto sp = xa_air_r4sb0_split_insts(fn, iv0, int64_t{0}, n0, keep_vs, nullptr, nullptr);
            const auto sink_is = al_nth(int64_t{2}, sp);
            if ((!(al_truthy(al_nth(int64_t{0}, sp)))) ||
              al_is_null(sink_is) ||
              (!al_truthy(xa_air_r4sb0_has_b1_p(sink_is))) ||
              al_is_null(tid) ||
              al_is_null(fid) ||
              (tid == fid) ||
              (!(xa_list_len(al_get(preds_m, tid)) == int64_t{1})) ||
              (!(xa_list_len(al_get(preds_m, fid)) == int64_t{1})) ||
              al_is_pair(xa_air_blk_params(al_vec_ref(blks, tid))) ||
              al_is_pair(xa_air_blk_params(al_vec_ref(blks, fid))) ||
              al_has(it, al_str(xa_air_blk_name(al_vec_ref(blks, tid)))) ||
              al_has(it, al_str(xa_air_blk_name(al_vec_ref(blks, fid))))) {
              return fn;
            } else {
              const auto tset = xa_air_r4sb0_reach(al_list(tid), blks, bi, AlMap{});
              const auto fset = xa_air_r4sb0_reach(al_list(fid), blks, bi, AlMap{});
              const auto dset = xa_air_r4sb0_dsts_map(sink_is, AlMap{});
              if (al_has(tset, int64_t{0}) ||
                al_has(fset, int64_t{0}) ||
                (!(al_truthy(xa_air_r4sb0_disj_p(al_map_keys(tset), fset)))) ||
                (!(al_truthy(xa_air_r2u_facts_clean_p(fn, blks, dset))))) {
                return fn;
              } else {
                const auto dks = al_map_keys(dset);
                const auto sfx = xa_air_r2_pick_sfx("_r4sk", dks, nullptr, vt, bi, int64_t{0});
                const auto vren = xa_air_r4sb0_mk_vren(dks, sfx, AlMap{});
                const auto dren = xa_air_r4sb0_mk_dren(dks, sfx, AlMap{});
                const auto cl_sink = xa_air_r4sb0_clone_insts(sink_is, dren, vren, nullptr);
                const auto nb0 = xa_air_mk_blk(
                  int64_t{0},
                  xa_air_blk_name(b0),
                  xa_air_blk_params(b0),
                  xa_air_list_to_vec(al_nth(int64_t{1}, sp)),
                  tm0,
                  xa_air_blk_attrs(b0)
                );
                const auto tblk = al_vec_ref(blks, tid);
                const auto tiv = xa_air_blk_insts(tblk);
                const auto ntblk = xa_air_mk_blk(
                  tid,
                  xa_air_blk_name(tblk),
                  nullptr,
                  xa_air_list_to_vec(
                    xa_append_fast(
                      cl_sink,
                      al_reverse(xa_air_opt_gvn_prefix(tiv, int64_t{0}, al_len(tiv), nullptr))
                    )
                  ),
                  xa_air_blk_term(tblk),
                  xa_air_blk_attrs(tblk)
                );
                const auto fblk = al_vec_ref(blks, fid);
                const auto fiv = xa_air_blk_insts(fblk);
                const auto fiv_l = al_reverse(xa_air_opt_gvn_prefix(fiv, int64_t{0}, al_len(fiv), nullptr));
                const auto app_f = xa_air_r4sb0_can_append_p(fiv, int64_t{0}, al_len(fiv), dset);
                const auto nfblk = xa_air_mk_blk(
                  fid,
                  xa_air_blk_name(fblk),
                  nullptr,
                  xa_air_list_to_vec(al_if(al_truthy(app_f), [&]() { return xa_append_fast(fiv_l, sink_is); }, [&]() { return xa_append_fast(sink_is, fiv_l); })),
                  xa_air_blk_term(fblk),
                  xa_air_blk_attrs(fblk)
                );
                const auto b1 = xa_air_r2_apply_edits(
                  blks,
                  int64_t{0},
                  nb,
                  al_put(al_put(al_put(AlMap{}, int64_t{0}, nb0), tid, ntblk), fid, nfblk),
                  nullptr
                );
                const auto b2 = xa_air_r4sb0_sub_subset(b1, int64_t{0}, nb, tset, vren, nullptr);
                return xa_air_opt_rebuild_fn(fn, b2);
              }
            }
          }
        }
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r4d2_drop_nth(auto xs, int64_t k, int64_t i, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (i == k) {
    return xa_air_r4d2_drop_nth(al_tail(xs), k, al_fx_add(i, int64_t{1}), acc);
  } else {
    return xa_air_r4d2_drop_nth(
      al_tail(xs),
      k,
      al_fx_add(i, int64_t{1}),
      al_cons(al_head(xs), acc)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r4d2_find_sub_k(std::vector<AlVal> iv, int64_t i, int64_t n, auto l0_nm) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto d = xa_air_r4_one_dst(ins);
    const auto as = xa_air_inst_args(ins);
    if ((!al_is_null(d)) &&
      al_equal(al_str(xa_air_inst_op(ins)), "l.sub") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), l0_nm) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, as)))) &&
      (xa_air_v_op_arg1(al_nth(int64_t{1}, as)) > int64_t{0})) {
      return al_cons(d, xa_air_v_op_arg1(al_nth(int64_t{1}, as)));
    } else {
      return xa_air_r4d2_find_sub_k(iv, al_fx_add(i, int64_t{1}), n, l0_nm);
    }
  }
}

/// Find single backedge block jumping to `hnm` passing `(l.fix.word (l.sub l0-nm step))` at `pidx`.
// local
[[nodiscard]] AlVal xa_air_r4d2_find_backedge(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto hnm, int64_t pidx, auto l0_nm, int64_t step, auto found) {
  if (b >= nb) {
    return found;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto tm = xa_air_blk_term(blk);
    if ((!al_is_null(tm)) && al_equal(al_str(xa_air_term_op(tm)), "jump")) {
      const auto bref = al_head(xa_air_term_args(tm));
      if (!(al_equal(al_str(xa_air_v_op_arg1(bref)), hnm))) {
        return xa_air_r4d2_find_backedge(
          blocks,
          al_fx_add(b, int64_t{1}),
          nb,
          hnm,
          pidx,
          l0_nm,
          step,
          found
        );
      } else if (!al_is_null(found)) {
        return al_sym("multi");
      } else {
        const auto bargs = xa_air_v_op_arg2(bref);
        const auto iv = xa_air_blk_insts(blk);
        const auto ak = al_if((pidx < xa_list_len(bargs)), [&]() { return al_nth(pidx, bargs); }, [&]() { return nullptr; });
        const auto ok = al_and(
          (!al_is_null(ak)),
          [&]() -> AlVal {
            return al_and(
              al_eq(xa_air_v_op_tag(ak), al_sym("var")),
              [&]() -> AlVal {
                return xa_air_r4d2_is_fix_sub_p(iv, xa_air_v_op_arg1(ak), l0_nm, step);
              }
            );
          }
        );
        if (al_truthy(ok)) {
          return xa_air_r4d2_find_backedge(
            blocks,
            al_fx_add(b, int64_t{1}),
            nb,
            hnm,
            pidx,
            l0_nm,
            step,
            al_cons(b, bargs)
          );
        } else {
          return al_sym("multi");
        }
      }
    } else {
      return xa_air_r4d2_find_backedge(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        hnm,
        pidx,
        l0_nm,
        step,
        found
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r4d2_is_fix_sub_p(std::vector<AlVal> iv, auto vnm, auto l0_nm, int64_t step) {
  const auto def_m = xa_air_r4d2_iv_defs(iv, int64_t{0}, al_len(iv), AlMap{});
  const auto fi = al_get(def_m, vnm);
  if ((!al_is_null(fi)) &&
    al_equal(al_str(xa_air_inst_op(fi)), "l.fix.word") &&
    (xa_list_len(xa_air_inst_args(fi)) == int64_t{1}) &&
    al_eq(xa_air_v_op_tag(al_head(xa_air_inst_args(fi))), al_sym("var"))) {
    const auto si = al_get(def_m, xa_air_v_op_arg1(al_head(xa_air_inst_args(fi))));
    return ((!al_is_null(si)) &&
      al_equal(al_str(xa_air_inst_op(si)), "l.sub") &&
      (xa_list_len(xa_air_inst_args(si)) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, xa_air_inst_args(si))), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, xa_air_inst_args(si))), l0_nm) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, xa_air_inst_args(si))), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, xa_air_inst_args(si))), step));
  } else {
    return nullptr;
  }
}

// local
[[nodiscard]] AlVal xa_air_r4d2_iv_defs(std::vector<AlVal> iv, int64_t i, int64_t n, auto m) {
  if (i >= n) {
    return m;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto d = xa_air_r4_one_dst(ins);
    return xa_air_r4d2_iv_defs(
      iv,
      al_fx_add(i, int64_t{1}),
      n,
      al_if(al_is_null(d), [&]() { return m; }, [&]() { return al_put(m, d, ins); })
    );
  }
}

/// Verify `jargs` matches `dsts` in exact 1-to-1 order (`(var d0) ... (var d_{k-1})`).
// local
[[nodiscard]] AlVal xa_air_r4d2_args_match_dsts(auto dsts, auto jargs) {
  if (al_is_null(dsts) && al_is_null(jargs)) {
    return true;
  } else if (al_is_null(dsts) || al_is_null(jargs)) {
    return nullptr;
  } else if (al_eq(xa_air_v_op_tag(al_head(jargs)), al_sym("var")) &&
    al_equal(xa_air_v_op_arg1(al_head(jargs)), xa_air_v_dst_name(al_head(dsts)))) {
    return xa_air_r4d2_args_match_dsts(al_tail(dsts), al_tail(jargs));
  } else {
    return nullptr;
  }
}

/// Verify none of `dsts` escape `sid` (only used inside `sid`'s `(jump cont d0 ...)` so cloning `cins` keeps SSA dominance).
// local
[[nodiscard]] AlVal xa_air_r4d2_dsts_local_p(auto dsts, std::vector<AlVal> blocks, int64_t nb, int64_t sid) {
  if (al_is_null(dsts)) {
    return true;
  } else if (al_truthy(xa_air_r4jp_uses_outside_p(
    blocks,
    int64_t{0},
    nb,
    sid,
    AlMap{},
    xa_air_v_dst_name(al_head(dsts))
  ))) {
    return nullptr;
  } else {
    return xa_air_r4d2_dsts_local_p(al_tail(dsts), blocks, nb, sid);
  }
}

/// Strictly validate `rec_blk` -> `(br (l.eq lsub K) peeled slow)` where `slow` has sole pred `rec_blk`, 0 params,
/// 1 inst `cins = (call fname ... (l.fix.word lsub) ...)` and `(jump cont d0 ... d_{nrets-1})` with all `d_i` local to `slow`.
// local
[[nodiscard]] AlVal xa_air_r4d2_match_slow(auto rblk, int64_t rec_id, std::vector<AlVal> blocks, int64_t nb, auto bi, auto preds_m, auto fname, int64_t np, int64_t nrets, int64_t pidx, auto lsub_nm, int64_t kval) {
  const auto riv = xa_air_blk_insts(rblk);
  const auto rtm = xa_air_blk_term(rblk);
  const auto rdefs = xa_air_r4d2_iv_defs(riv, int64_t{0}, al_len(riv), AlMap{});
  if (al_is_null(rtm) ||
    (!(al_equal(al_str(xa_air_term_op(rtm)), "br"))) ||
    (!al_is_null(xa_air_term_attrs(rtm)))) {
    return nullptr;
  } else {
    const auto tas = xa_air_term_args(rtm);
    const auto ci = [&]() -> AlVal {
      if ((xa_list_len(tas) >= int64_t{3}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, tas)), al_sym("var"))) {
        return al_get(rdefs, xa_air_v_op_arg1(al_nth(int64_t{0}, tas)));
      } else {
        return nullptr;
      }
    }();
    const auto cas = al_if(((!al_is_null(ci)) && al_equal(al_str(xa_air_inst_op(ci)), "l.eq")), [&]() { return xa_air_inst_args(ci); }, [&]() { return nullptr; });
    const auto c_ok = ((xa_list_len(cas) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, cas)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, cas)), lsub_nm) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, cas)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, cas)), kval) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, tas)), al_sym("blk-ref")) &&
      al_is_null(xa_air_v_op_arg2(al_nth(int64_t{1}, tas))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, tas)), al_sym("blk-ref")) &&
      al_is_null(xa_air_v_op_arg2(al_nth(int64_t{2}, tas))));
    const auto sid = al_if(al_truthy(c_ok), [&]() { return al_get(bi, al_str(xa_air_v_op_arg1(al_nth(int64_t{2}, tas)))); }, [&]() { return nullptr; });
    if (al_is_null(sid) || (!(al_equal(al_get(preds_m, sid), al_list(rec_id))))) {
      return nullptr;
    } else {
      const auto sblk = al_vec_ref(blocks, sid);
      const auto siv = xa_air_blk_insts(sblk);
      const auto stm = xa_air_blk_term(sblk);
      if (al_is_pair(xa_air_blk_params(sblk)) ||
        (!(al_len(siv) == int64_t{1})) ||
        al_is_null(stm) ||
        (!(al_equal(al_str(xa_air_term_op(stm)), "jump"))) ||
        (!al_is_null(xa_air_term_attrs(stm)))) {
        return nullptr;
      } else {
        const auto cins = al_at_c<0>(siv);
        const auto as = xa_air_inst_args(cins);
        const auto jref = al_head(xa_air_term_args(stm));
        const auto cargs = al_if(al_is_pair(as), [&]() { return al_tail(as); }, [&]() { return nullptr; });
        const auto ak = al_if((pidx < xa_list_len(cargs)), [&]() { return al_nth(pidx, cargs); }, [&]() { return nullptr; });
        const auto fwi = al_if(((!al_is_null(ak)) && al_eq(xa_air_v_op_tag(ak), al_sym("var"))), [&]() { return al_get(rdefs, xa_air_v_op_arg1(ak)); }, [&]() { return nullptr; });
        const auto ak_ok = ((!al_is_null(fwi)) &&
          al_equal(al_str(xa_air_inst_op(fwi)), "l.fix.word") &&
          (xa_list_len(xa_air_inst_args(fwi)) == int64_t{1}) &&
          al_eq(xa_air_v_op_tag(al_head(xa_air_inst_args(fwi))), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(al_head(xa_air_inst_args(fwi))), lsub_nm));
        if (al_truthy(ak_ok) &&
          al_equal(al_str(xa_air_inst_op(cins)), "call") &&
          (xa_list_len(xa_air_inst_dsts(cins)) == nrets) &&
          al_eq(xa_air_v_op_tag(al_head(as)), al_sym("imm-sym")) &&
          al_equal(al_str(xa_air_v_op_arg1(al_head(as))), fname) &&
          (xa_list_len(cargs) == np) &&
          al_is_null(xa_air_inst_facts(cins)) &&
          al_truthy(xa_air_r4d2_args_match_dsts(xa_air_inst_dsts(cins), xa_air_v_op_arg2(jref))) &&
          al_truthy(xa_air_r4d2_dsts_local_p(xa_air_inst_dsts(cins), blocks, nb, sid))) {
          return al_list(sid, cins, jref);
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Rebuild raw-mv `abi` attr with parameter `pidx` dropped (7 -> 6 params so 100% fits in SysV registers!).
// local
[[nodiscard]] AlVal xa_air_r4d2_drop_abi_param(auto attrs, int64_t pidx, auto acc) {
  if (al_is_null(attrs)) {
    return al_reverse(acc);
  } else {
    const auto a = al_head(attrs);
    if (al_is_pair(a) &&
      al_equal(al_str(al_head(a)), "abi") &&
      al_is_pair(al_tail(a)) &&
      al_is_pair(al_head(al_tail(a)))) {
      const auto spec = al_head(al_tail(a));
      const auto tag = al_nth(int64_t{0}, spec);
      const auto ps = al_nth(int64_t{1}, spec);
      const auto rs = al_nth(int64_t{2}, spec);
      const auto ps1 = al_if((al_is_pair(ps) && al_equal(al_str(al_head(ps)), "params")), [&]() { return al_cons(al_head(ps), xa_air_r4d2_drop_nth(al_tail(ps), pidx, int64_t{0}, nullptr)); }, [&]() { return ps; });
      return xa_air_r4d2_drop_abi_param(
        al_tail(attrs),
        pidx,
        al_cons(al_list("abi", al_list(tag, ps1, rs)), acc)
      );
    } else {
      return xa_air_r4d2_drop_abi_param(al_tail(attrs), pidx, al_cons(a, acc));
    }
  }
}

/// Check whether `fn` qualifies for 6-arg constant-step specialization (`F__r4d2` & `F__r4d3`).
// local
[[nodiscard]] AlVal xa_air_r4d2_match(auto fn, auto fn_names) {
  const auto at = xa_air_fn_attrs(fn);
  const auto fname = al_str(xa_air_fn_name(fn));
  const auto ps = xa_air_fn_params(fn);
  const auto np = xa_list_len(ps);
  const auto nrets = xa_list_len(xa_air_fn_rets(fn));
  if ((!al_truthy(xa_air_opt_loop_enabled_p(fn))) ||
    (!(al_truthy(xa_air_v_has_attr_p(at, "raw-mv")))) ||
    al_truthy(xa_air_v_has_attr_p(at, "opt-size")) ||
    al_truthy(xa_air_v_has_attr_p(at, "wproof-body")) ||
    al_truthy(xa_air_v_has_attr_p(at, "ffi-export")) ||
    (!(al_truthy(xa_air_v_has_attr_p(at, "closed-world")) ||
      al_truthy(xa_air_v_has_attr_p(at, "mod-local")))) ||
    (!(np == int64_t{7})) ||
    (nrets < int64_t{2}) ||
    al_has(fn_names, al_cat(fname, "__r4d2")) ||
    al_has(fn_names, al_cat(fname, "__r4d3"))) {
    return nullptr;
  } else {
    const auto blocks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blocks);
    const auto bi = xa_air_fn_blkidx(fn);
    if ((nb < int64_t{6}) || (!(al_truthy(xa_air_r4_no_reg_p(blocks, int64_t{0}, nb))))) {
      return nullptr;
    } else {
      const auto pri = xa_air_opt_blks_pri(blocks, bi);
      const auto preds_m = al_nth(int64_t{0}, pri);
      const auto rpo = al_nth(int64_t{1}, pri);
      if (!(xa_list_len(rpo) == nb)) {
        return nullptr;
      } else {
        const auto it = xa_air_dbp_inst_tgts_blks(blocks, int64_t{0}, nb, AlMap{});
        const auto spec = xa_air_r4ml_match_entry(fn, blocks, bi, it);
        if (al_is_null(spec)) {
          return nullptr;
        } else {
          const auto pidx = al_nth(int64_t{0}, spec);
          const auto kval = al_nth(int64_t{1}, spec);
          const auto base_id = al_nth(int64_t{2}, spec);
          const auto rec_id = al_nth(int64_t{3}, spec);
          const auto bset = al_nth(int64_t{4}, spec);
          const auto l0_nm = al_nth(int64_t{5}, spec);
          const auto b0 = al_at_c<0>(blocks);
          const auto iv0 = xa_air_blk_insts(b0);
          const auto pknm = xa_air_v_param_name(al_nth(pidx, ps));
          const auto rblk = al_vec_ref(blocks, rec_id);
          const auto riv = xa_air_blk_insts(rblk);
          const auto sub = xa_air_r4d2_find_sub_k(riv, int64_t{0}, al_len(riv), l0_nm);
          if (al_is_null(sub) ||
            (!(al_len(iv0) == int64_t{2})) ||
            al_truthy(xa_air_r4jp_iv_uses(iv0, int64_t{1}, int64_t{2}, pknm)) ||
            al_truthy(xa_air_r4jp_uses_outside_p(blocks, int64_t{0}, nb, int64_t{0}, AlMap{}, pknm))) {
            return nullptr;
          } else {
            const auto lsub_nm = al_head(sub);
            const auto step = al_tail(sub);
            const auto k2 = (kval + step);
            const auto s2 = (step * int64_t{2});
            const auto k3 = (kval + s2);
            const auto k_ok = al_and(
              xa_air_s3_fixnum_p(kval),
              [&]() -> AlVal {
                return al_and(
                  xa_air_s3_fixnum_p(step),
                  [&]() -> AlVal {
                    return al_and(
                      xa_air_s3_fixnum_p(k2),
                      [&]() -> AlVal {
                        return al_and(
                          xa_air_s3_fixnum_p(s2),
                          [&]() -> AlVal {
                            return al_and(
                              xa_air_s3_fixnum_p(k3),
                              [&]() -> AlVal {
                                return (((kval & int64_t{7}) == int64_t{0}) && ((step & int64_t{7}) == int64_t{0}));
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
            const auto be = [&]() -> AlVal {
              if (al_truthy(k_ok)) {
                return xa_air_r4d2_find_backedge(
                  blocks,
                  int64_t{1},
                  nb,
                  al_str(xa_air_blk_name(b0)),
                  pidx,
                  l0_nm,
                  step,
                  nullptr
                );
              } else {
                return nullptr;
              }
            }();
            const auto be_ok = al_and(
              (!al_is_null(be)),
              [&]() -> AlVal {
                return al_and(
                  (!(al_eq(be, al_sym("multi")))),
                  [&]() -> AlVal {
                    return al_and(
                      al_equal(al_get(preds_m, int64_t{0}), al_list(al_head(be))),
                      [&]() -> AlVal {
                        return al_and(
                          (!(al_has(it, al_str(xa_air_blk_name(b0))))),
                          [&]() -> AlVal {
                            return xa_air_r2u_facts_clean_p(
                              fn,
                              blocks,
                              xa_air_r4jt_pnames(xa_air_blk_params(b0), al_put(AlMap{}, l0_nm, true))
                            );
                          }
                        );
                      }
                    );
                  }
                );
              }
            );
            const auto sl = [&]() -> AlVal {
              if (al_truthy(be_ok)) {
                return xa_air_r4d2_match_slow(
                  rblk,
                  rec_id,
                  blocks,
                  nb,
                  bi,
                  preds_m,
                  fname,
                  np,
                  nrets,
                  pidx,
                  lsub_nm,
                  kval
                );
              } else {
                return nullptr;
              }
            }();
            if (al_is_null(sl) ||
              al_has(it, al_str(xa_air_blk_name(al_vec_ref(blocks, al_nth(int64_t{0}, sl)))))) {
              return nullptr;
            } else {
              return al_list(pidx, kval, step, base_id, rec_id, bset, l0_nm, lsub_nm, be, sl);
            }
          }
        }
      }
    }
  }
}

/// Build `F__r4d2` (`p_k = K + step`, 6 params, 0 calls, 0 loops) or `F__r4d3` (`K + 2*step`, 6 params, calls `F__r4d2`).
// local
[[nodiscard]] AlVal xa_air_r4d2_build_spec(auto fn, auto spec, auto sname, int64_t kconst, auto next_call_nm) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  const auto vt = xa_air_fn_valtbl(fn);
  const auto bi = xa_air_fn_blkidx(fn);
  const auto pidx = al_nth(int64_t{0}, spec);
  const auto kval = al_nth(int64_t{1}, spec);
  const auto base_id = al_nth(int64_t{3}, spec);
  const auto bset = al_nth(int64_t{5}, spec);
  const auto l0_nm = al_nth(int64_t{6}, spec);
  const auto be = al_nth(int64_t{8}, spec);
  const auto be_id = al_head(be);
  const auto be_args = al_tail(be);
  const auto sl = al_nth(int64_t{9}, spec);
  const auto sl_id = al_nth(int64_t{0}, sl);
  const auto sl_ins = al_nth(int64_t{1}, sl);
  const auto b0 = al_at_c<0>(blocks);
  const auto ps0 = xa_air_blk_params(b0);
  const auto ps6 = xa_air_r4d2_drop_nth(ps0, pidx, int64_t{0}, nullptr);
  const auto fn_at6 = xa_air_r4d2_drop_abi_param(xa_air_fn_attrs(fn), pidx, nullptr);
  const auto k_ins = xa_air_mk_inst(
    al_list(al_list(l0_nm, "i64")),
    "l.add",
    al_list(al_list(al_sym("imm-i"), kconst), al_list(al_sym("imm-i"), int64_t{0})),
    nullptr,
    nullptr,
    nullptr
  );
  const auto i1_b0 = al_at_c<1>(xa_air_blk_insts(b0));
  const auto nb0 = xa_air_mk_blk(
    int64_t{0},
    xa_air_blk_name(b0),
    ps6,
    xa_air_list_to_vec(al_list(k_ins, i1_b0)),
    xa_air_blk_term(b0),
    xa_air_r2u_strip_lh(xa_air_blk_attrs(b0), nullptr)
  );
  const auto be_blk = al_vec_ref(blocks, be_id);
  const auto be6 = xa_air_r4d2_drop_nth(be_args, pidx, int64_t{0}, nullptr);
  if (!al_is_null(next_call_nm)) {
    const auto sl_args6 = xa_air_r4d2_drop_nth(al_tail(xa_air_inst_args(sl_ins)), pidx, int64_t{0}, nullptr);
    const auto sl_at6 = xa_air_r4d2_drop_abi_param(xa_air_inst_attrs(sl_ins), pidx, nullptr);
    const auto sl_ins6 = xa_air_mk_inst(
      xa_air_inst_dsts(sl_ins),
      "call",
      al_cons(al_list(al_sym("imm-sym"), next_call_nm), sl_args6),
      nullptr,
      xa_air_inst_src(sl_ins),
      sl_at6
    );
    const auto nsl = xa_air_mk_blk(
      sl_id,
      xa_air_blk_name(al_vec_ref(blocks, sl_id)),
      nullptr,
      xa_air_list_to_vec(al_list(sl_ins6)),
      xa_air_blk_term(al_vec_ref(blocks, sl_id)),
      nullptr
    );
    const auto be_tc = xa_air_mk_term(
      "tailcall",
      al_cons(al_list(al_sym("imm-sym"), next_call_nm), be6),
      nullptr,
      sl_at6
    );
    const auto nbe = xa_air_mk_blk(
      be_id,
      xa_air_blk_name(be_blk),
      xa_air_blk_params(be_blk),
      xa_air_blk_insts(be_blk),
      be_tc,
      xa_air_blk_attrs(be_blk)
    );
    const auto b1 = xa_air_r2_apply_edits(
      blocks,
      int64_t{0},
      nb,
      al_put(al_put(al_put(AlMap{}, int64_t{0}, nb0), sl_id, nsl), be_id, nbe),
      nullptr
    );
    const auto sfn = xa_air_mk_fn(
      sname,
      ps6,
      xa_air_fn_rets(fn),
      xa_air_fn_effects(fn),
      xa_air_fn_caps(fn),
      b1,
      AlMap{},
      nullptr,
      AlMap{},
      fn_at6
    );
    return xa_air_opt_l_fn_core(xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(sfn, b1)));
  } else {
    const auto bbids = al_map_keys(bset);
    const auto ds = xa_air_r2eq_dset(bbids, blocks, AlMap{}, AlMap{});
    const auto dset = al_head(ds);
    const auto bset_n = al_tail(ds);
    const auto sfx = xa_air_r2_pick_sfx("_r4d2", al_map_keys(dset), al_map_keys(bset_n), vt, bi, int64_t{0});
    const auto vren = xa_air_r2u_build_vren(al_map_keys(dset), sfx, AlMap{});
    const auto pmap0 = xa_air_r2j_bind_params(ps6, be6, AlMap{});
    const auto pmap = al_put(pmap0, l0_nm, al_list(al_sym("imm-i"), kval));
    const auto clones = xa_air_r4d2_clone_base(bbids, blocks, vren, bset_n, sfx, pmap, nullptr);
    const auto nbe = xa_air_mk_blk(
      be_id,
      xa_air_blk_name(be_blk),
      xa_air_blk_params(be_blk),
      xa_air_blk_insts(be_blk),
      xa_air_mk_term(
        "jump",
        al_list(
          al_list(
            al_sym("blk-ref"),
            al_cat(al_str(xa_air_blk_name(al_vec_ref(blocks, base_id))), sfx),
            nullptr
          )
        ),
        nullptr,
        nullptr
      ),
      xa_air_blk_attrs(be_blk)
    );
    const auto b1 = xa_air_r2_apply_edits(
      blocks,
      int64_t{0},
      nb,
      al_put(al_put(AlMap{}, int64_t{0}, nb0), be_id, nbe),
      nullptr
    );
    const auto b2 = xa_air_opt_l_append_blks(b1, int64_t{0}, nb, clones, nullptr);
    const auto sfn = xa_air_mk_fn(
      sname,
      ps6,
      xa_air_fn_rets(fn),
      xa_air_fn_effects(fn),
      xa_air_fn_caps(fn),
      b2,
      AlMap{},
      nullptr,
      AlMap{},
      fn_at6
    );
    return xa_air_opt_l_fn_core(xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(sfn, b2)));
  }
}

// local
[[nodiscard]] AlVal xa_air_r4d2_clone_base(auto bbids, std::vector<AlVal> blocks, auto vren, auto bset_n, auto sfx, auto pmap, auto acc) {
  if (al_is_null(bbids)) {
    return al_reverse(acc);
  } else {
    const auto b = al_head(bbids);
    const auto blk = al_vec_ref(blocks, b);
    const auto bnm = al_cat(al_str(xa_air_blk_name(blk)), sfx);
    const auto ps1 = xa_air_r4ml_ren_params(xa_air_blk_params(blk), vren, nullptr);
    const auto iv0 = xa_air_r2u_ren_insts(
      xa_air_blk_insts(blk),
      int64_t{0},
      al_len(xa_air_blk_insts(blk)),
      vren,
      bset_n,
      "",
      "",
      sfx,
      nullptr
    );
    const auto iv1 = xa_air_r2rl_sub_insts(iv0, pmap);
    const auto tm = xa_air_blk_term(blk);
    const auto targs1 = xa_air_opt_subst_ops(
      xa_air_r2u_ren_ops(xa_air_term_args(tm), vren, bset_n, "", "", sfx, nullptr),
      pmap,
      nullptr
    );
    const auto tm1 = xa_air_mk_term(xa_air_term_op(tm), targs1, xa_air_term_src(tm), xa_air_term_attrs(tm));
    return xa_air_r4d2_clone_base(
      al_tail(bbids),
      blocks,
      vren,
      bset_n,
      sfx,
      pmap,
      al_cons(xa_air_mk_blk(
        int64_t{-1},
        bnm,
        ps1,
        iv1,
        tm1,
        xa_air_r2u_strip_lh(xa_air_blk_attrs(blk), nullptr)
      ), acc)
    );
  }
}

/// Dispatch `sl_blk` in original `F`: `lsub == K+step -> F__r4d2`, `lsub == K+2*step -> F__r4d3`, else `F`!
// local
[[nodiscard]] AlVal xa_air_r4d2_patch_orig(auto fn, auto spec, auto d2nm, auto d3nm) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  const auto vt = xa_air_fn_valtbl(fn);
  const auto bi = xa_air_fn_blkidx(fn);
  const auto pidx = al_nth(int64_t{0}, spec);
  const auto kval = al_nth(int64_t{1}, spec);
  const auto step = al_nth(int64_t{2}, spec);
  const auto lsub_nm = al_nth(int64_t{7}, spec);
  const auto sl = al_nth(int64_t{9}, spec);
  const auto sl_id = al_nth(int64_t{0}, sl);
  const auto sl_ins = al_nth(int64_t{1}, sl);
  const auto sl_jref = al_nth(int64_t{2}, sl);
  const auto sl_blk = al_vec_ref(blocks, sl_id);
  const auto args6 = xa_air_r4d2_drop_nth(al_tail(xa_air_inst_args(sl_ins)), pidx, int64_t{0}, nullptr);
  const auto at6 = xa_air_r4d2_drop_abi_param(xa_air_inst_attrs(sl_ins), pidx, nullptr);
  const auto c2nm = xa_air_opt_loop_fresh_blk("_r4d2c_", "", int64_t{0}, vt, AlMap{});
  const auto c3nm = xa_air_opt_loop_fresh_blk("_r4d3c_", "", int64_t{0}, vt, al_put(AlMap{}, c2nm, true));
  const auto fd2 = xa_air_r4ml_mk_fresh_dsts(
    xa_air_inst_dsts(sl_ins),
    vt,
    al_put(al_put(AlMap{}, c2nm, true), c3nm, true),
    int64_t{10},
    nullptr,
    nullptr
  );
  const auto fd3 = xa_air_r4ml_mk_fresh_dsts(
    xa_air_inst_dsts(sl_ins),
    vt,
    al_nth(int64_t{2}, fd2),
    int64_t{20},
    nullptr,
    nullptr
  );
  const auto b2nm = xa_air_opt_loop_fresh_blk("r4d2_c_", "", int64_t{0}, bi, AlMap{});
  const auto b3chk = xa_air_opt_loop_fresh_blk("r4d3_k_", "", int64_t{0}, bi, al_put(AlMap{}, b2nm, true));
  const auto b3nm = xa_air_opt_loop_fresh_blk(
    "r4d3_c_",
    "",
    int64_t{0},
    bi,
    al_put(al_put(AlMap{}, b2nm, true), b3chk, true)
  );
  const auto brnm = xa_air_opt_loop_fresh_blk(
    "r4d2_r_",
    "",
    int64_t{0},
    bi,
    al_put(al_put(al_put(AlMap{}, b2nm, true), b3chk, true), b3nm, true)
  );
  const auto cnm = al_str(xa_air_v_op_arg1(sl_jref));
  const auto nsl = xa_air_mk_blk(
    sl_id,
    xa_air_blk_name(sl_blk),
    nullptr,
    xa_air_list_to_vec(
      al_list(
        xa_air_mk_inst(
          al_list(al_list(c2nm, "b1")),
          "l.eq",
          al_list(
            al_list(al_sym("var"), lsub_nm),
            al_list(al_sym("imm-i"), al_fx_add(kval, step))
          ),
          nullptr,
          nullptr,
          nullptr
        )
      )
    ),
    xa_air_mk_term(
      "br",
      al_list(
        al_list(al_sym("var"), c2nm),
        al_list(al_sym("blk-ref"), b2nm, nullptr),
        al_list(al_sym("blk-ref"), b3chk, nullptr)
      ),
      nullptr,
      nullptr
    ),
    nullptr
  );
  const auto bd2 = xa_air_mk_blk(
    int64_t{-1},
    b2nm,
    nullptr,
    xa_air_list_to_vec(
      al_list(
        xa_air_mk_inst(
          al_nth(int64_t{0}, fd2),
          "call",
          al_cons(al_list(al_sym("imm-sym"), d2nm), args6),
          nullptr,
          xa_air_inst_src(sl_ins),
          at6
        )
      )
    ),
    xa_air_mk_term(
      "jump",
      al_list(al_list(al_sym("blk-ref"), cnm, al_nth(int64_t{1}, fd2))),
      nullptr,
      nullptr
    ),
    nullptr
  );
  const auto bk3 = xa_air_mk_blk(
    int64_t{-1},
    b3chk,
    nullptr,
    xa_air_list_to_vec(
      al_list(
        xa_air_mk_inst(
          al_list(al_list(c3nm, "b1")),
          "l.eq",
          al_list(
            al_list(al_sym("var"), lsub_nm),
            al_list(al_sym("imm-i"), al_fx_add(kval, al_fx_mul(step, int64_t{2})))
          ),
          nullptr,
          nullptr,
          nullptr
        )
      )
    ),
    xa_air_mk_term(
      "br",
      al_list(
        al_list(al_sym("var"), c3nm),
        al_list(al_sym("blk-ref"), b3nm, nullptr),
        al_list(al_sym("blk-ref"), brnm, nullptr)
      ),
      nullptr,
      nullptr
    ),
    nullptr
  );
  const auto bd3 = xa_air_mk_blk(
    int64_t{-1},
    b3nm,
    nullptr,
    xa_air_list_to_vec(
      al_list(
        xa_air_mk_inst(
          al_nth(int64_t{0}, fd3),
          "call",
          al_cons(al_list(al_sym("imm-sym"), d3nm), args6),
          nullptr,
          xa_air_inst_src(sl_ins),
          at6
        )
      )
    ),
    xa_air_mk_term(
      "jump",
      al_list(al_list(al_sym("blk-ref"), cnm, al_nth(int64_t{1}, fd3))),
      nullptr,
      nullptr
    ),
    nullptr
  );
  const auto brec = xa_air_mk_blk(
    int64_t{-1},
    brnm,
    nullptr,
    xa_air_blk_insts(sl_blk),
    xa_air_blk_term(sl_blk),
    nullptr
  );
  const auto b1 = xa_air_r2_apply_edits(blocks, int64_t{0}, nb, al_put(AlMap{}, sl_id, nsl), nullptr);
  const auto b2 = xa_air_opt_l_append_blks(b1, int64_t{0}, nb, al_list(bd2, bk3, bd3, brec), nullptr);
  return xa_air_opt_rebuild_fn(fn, b2);
}

// local
[[nodiscard]] AlVal xa_air_r4d2_fn_names(auto fns, auto m) {
  if (al_is_null(fns)) {
    return m;
  } else {
    return xa_air_r4d2_fn_names(
      al_tail(fns),
      al_put(m, al_str(xa_air_fn_name(al_head(fns))), true)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r4d2_mod_loop(auto fns, auto fn_names, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    const auto fn = al_head(fns);
    const auto spec = xa_air_r4d2_match(fn, fn_names);
    if (al_is_null(spec)) {
      return xa_air_r4d2_mod_loop(al_tail(fns), fn_names, al_cons(fn, acc));
    } else {
      const auto blks = xa_air_fn_blocks(fn);
      const auto pknm = xa_air_v_param_name(al_nth(al_nth(int64_t{0}, spec), xa_air_fn_params(fn)));
      if (al_truthy(xa_air_r4jp_uses_outside_p(blks, int64_t{0}, al_len(blks), int64_t{0}, AlMap{}, pknm))) {
        return xa_air_r4d2_mod_loop(al_tail(fns), fn_names, al_cons(fn, acc));
      } else {
        const auto fname = al_str(xa_air_fn_name(fn));
        const auto d2nm = al_cat(fname, "__r4d2");
        const auto d3nm = al_cat(fname, "__r4d3");
        const auto kval = al_nth(int64_t{1}, spec);
        const auto step = al_nth(int64_t{2}, spec);
        const auto f_d2 = xa_air_opt_r4_split_enum_fn(xa_air_r4d2_build_spec(fn, spec, d2nm, al_fx_add(kval, step), nullptr));
        const auto f_d3 = xa_air_r4d2_build_spec(
          fn,
          spec,
          d3nm,
          al_fx_add(kval, al_fx_mul(step, int64_t{2})),
          d2nm
        );
        const auto fn1 = xa_air_r4d2_patch_orig(fn, spec, d2nm, d3nm);
        return xa_air_r4d2_mod_loop(
          al_tail(fns),
          al_put(al_put(fn_names, d2nm, true), d3nm, true),
          al_cons(f_d3, al_cons(f_d2, al_cons(fn1, acc)))
        );
      }
    }
  }
}

[[nodiscard]] AlVal xa_air_opt_r4_spec_rec_d2_fns(auto fns) {
  return xa_air_r4d2_mod_loop(fns, xa_air_r4d2_fn_names(fns, AlMap{}), nullptr);
}

// local
[[nodiscard]] AlVal xa_air_r4sd_store_p(auto ins) {
  const auto op = al_str(xa_air_inst_op(ins));
  return (al_equal(op, "l.store") ||
    al_equal(op, "l.storex") ||
    al_equal(op, "v.store") ||
    al_equal(op, "call") ||
    al_equal(op, "call.u") ||
    al_equal(op, "call.ind") ||
    al_equal(op, "call.rt") ||
    al_equal(op, "l.alloc") ||
    al_equal(op, "l.gc.wb") ||
    al_equal(op, "l.atomic.cas") ||
    al_equal(op, "l.atomic.rmw"));
}

// local
[[nodiscard]] AlVal xa_air_r4ss_neg_cmp_op(std::string op) {
  if (al_equal(op, "l.ge")) {
    return "l.lt";
  } else if (al_equal(op, "l.lt")) {
    return "l.ge";
  } else if (al_equal(op, "l.gt")) {
    return "l.le";
  } else if (al_equal(op, "l.le")) {
    return "l.gt";
  } else if (al_equal(op, "l.eq")) {
    return "l.ne";
  } else if (al_equal(op, "l.ne")) {
    return "l.eq";
  } else if (al_equal(op, "l.uge")) {
    return "l.ult";
  } else if (al_equal(op, "l.ult")) {
    return "l.uge";
  } else if (al_equal(op, "l.ugt")) {
    return "l.ule";
  } else if (al_equal(op, "l.ule")) {
    return "l.ugt";
  } else {
    return "";
  }
}

// local
[[nodiscard]] AlVal xa_air_r4ss_op_key(auto op) {
  const auto tg = xa_air_v_op_tag(op);
  if (al_eq(tg, al_sym("var"))) {
    const auto s = al_str(xa_air_v_op_arg1(op));
    return al_cat("v", al_cat(al_str(al_len(s)), al_cat(":", s)));
  } else if (al_eq(tg, al_sym("imm-i"))) {
    return al_cat("i:", al_str(xa_air_v_op_arg1(op)));
  } else {
    return "";
  }
}

// local
[[nodiscard]] AlVal xa_air_r4ss_cmp_key(std::string op, auto a, auto b) {
  const auto ka = xa_air_r4ss_op_key(a);
  const auto kb = xa_air_r4ss_op_key(b);
  if (al_equal(ka, "") || al_equal(kb, "")) {
    return "";
  } else {
    return al_cat(op, al_cat("|", al_cat(ka, al_cat("|", kb))));
  }
}

// local
[[nodiscard]] AlVal xa_air_r4ss_sel_key(std::string dty, auto c, auto a, auto b) {
  const auto kc = xa_air_r4ss_op_key(c);
  const auto ka = xa_air_r4ss_op_key(a);
  const auto kb = xa_air_r4ss_op_key(b);
  if (al_equal(kc, "") || al_equal(ka, "") || al_equal(kb, "")) {
    return "";
  } else {
    return al_cat(dty, al_cat("|", al_cat(kc, al_cat("|", al_cat(ka, al_cat("|", kb))))));
  }
}

/// Collect block-level `def-blk`, `cmp-m` (integer compares only!), `sel-m`, `ldx-m` (unattributed `i32` loads on
/// writable `i32-vec` params), and `tm` (ONLY exact width-preserving `l.sext i64 (i32)` and `l.trunc i32 (i64)`!).
// local
[[nodiscard]] AlVal xa_air_r4ss_int_op_p(auto op, auto vt) {
  const auto tg = xa_air_v_op_tag(op);
  if (al_eq(tg, al_sym("imm-i"))) {
    return true;
  } else if (al_eq(tg, al_sym("var"))) {
    const auto ty = al_str(xa_air_v_op_type(op, vt));
    return (al_equal(ty, "i64") || al_equal(ty, "i32") || al_equal(ty, "i16") || al_equal(ty, "i8"));
  } else {
    return nullptr;
  }
}

// local
[[nodiscard]] AlVal xa_air_r4ss_scan_inst(auto fn, auto vt, std::vector<AlVal> iv, int64_t i, int64_t n, int64_t b, auto db, auto cm, auto sm, auto lm, auto tm) {
  if (i >= n) {
    return al_list(db, cm, sm, lm, tm);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto d = xa_air_r4_one_dst(ins);
    if (al_is_null(d)) {
      return xa_air_r4ss_scan_inst(fn, vt, iv, al_fx_add(i, int64_t{1}), n, b, db, cm, sm, lm, tm);
    } else {
      const auto db1 = al_put(db, d, b);
      const auto cm1 = [&]() -> AlVal {
        if ((!(al_equal(xa_air_r4ss_neg_cmp_op(op), ""))) &&
          (xa_list_len(as) == int64_t{2}) &&
          al_truthy(xa_air_r4ss_int_op_p(al_nth(int64_t{0}, as), vt)) &&
          al_truthy(xa_air_r4ss_int_op_p(al_nth(int64_t{1}, as), vt))) {
          return al_put(cm, d, al_list(op, al_nth(int64_t{0}, as), al_nth(int64_t{1}, as)));
        } else {
          return cm;
        }
      }();
      const auto sm1 = [&]() -> AlVal {
        if (al_equal(op, "l.select") &&
          (xa_list_len(as) == int64_t{3}) &&
          al_is_null(xa_air_inst_facts(ins))) {
          return al_put(sm, d, al_list(al_nth(int64_t{0}, as), al_nth(int64_t{1}, as), al_nth(int64_t{2}, as)));
        } else {
          return sm;
        }
      }();
      const auto lm1 = [&]() -> AlVal {
        if (al_equal(op, "l.loadx") &&
          al_is_null(xa_air_inst_attrs(ins)) &&
          (xa_list_len(as) == int64_t{5}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
          al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), "i32") &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("var")) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{3}, as)), al_sym("imm-i")) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{4}, as)), al_sym("imm-i")) &&
          al_truthy(al_head(xa_air_r4_param_i32vec_info(
            xa_air_fn_params(fn),
            xa_air_v_op_arg1(al_nth(int64_t{1}, as))
          )))) {
          const auto kb = xa_air_r4ss_op_key(al_nth(int64_t{1}, as));
          const auto ki = xa_air_r4ss_op_key(al_nth(int64_t{2}, as));
          return al_put(lm, d, al_list(
            b,
            xa_air_v_op_arg1(al_nth(int64_t{1}, as)),
            al_cat(kb, al_cat("|", al_cat(ki, al_cat("|", al_cat(al_str(xa_air_v_op_arg1(al_nth(int64_t{3}, as))), al_cat("|", al_str(xa_air_v_op_arg1(al_nth(int64_t{4}, as)))))))))
          ));
        } else {
          return lm;
        }
      }();
      const auto tm1 = [&]() -> AlVal {
        if (al_equal(op, "l.sext") &&
          (xa_list_len(as) == int64_t{2}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
          al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), "i64") &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
          al_equal(al_str(xa_air_v_op_type(al_nth(int64_t{1}, as), vt)), "i32")) {
          return al_put(tm, d, al_cons(al_sym("sx64"), xa_air_v_op_arg1(al_nth(int64_t{1}, as))));
        } else if (al_equal(op, "l.trunc") &&
          (xa_list_len(as) == int64_t{2}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
          al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), "i32") &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
          al_equal(al_str(xa_air_v_op_type(al_nth(int64_t{1}, as), vt)), "i64")) {
          return al_put(tm, d, al_cons(al_sym("tr32"), xa_air_v_op_arg1(al_nth(int64_t{1}, as))));
        } else {
          return tm;
        }
      }();
      return xa_air_r4ss_scan_inst(
        fn,
        vt,
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        b,
        db1,
        cm1,
        sm1,
        lm1,
        tm1
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r4ss_scan_blks(auto fn, auto vt, std::vector<AlVal> blocks, int64_t b, int64_t nb, auto db, auto cm, auto sm, auto lm, auto tm) {
  if (b >= nb) {
    return al_list(db, cm, sm, lm, tm);
  } else {
    const auto iv = xa_air_blk_insts(al_vec_ref(blocks, b));
    const auto r = xa_air_r4ss_scan_inst(fn, vt, iv, int64_t{0}, al_len(iv), b, db, cm, sm, lm, tm);
    return xa_air_r4ss_scan_blks(
      fn,
      vt,
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      al_nth(int64_t{0}, r),
      al_nth(int64_t{1}, r),
      al_nth(int64_t{2}, r),
      al_nth(int64_t{3}, r),
      al_nth(int64_t{4}, r)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r4ss_blk_writes_p(std::vector<AlVal> iv, int64_t i, int64_t n) {
  if (i >= n) {
    return nullptr;
  } else if (al_truthy(xa_air_r4sd_store_p(al_vec_ref(iv, i)))) {
    return true;
  } else {
    return xa_air_r4ss_blk_writes_p(iv, al_fx_add(i, int64_t{1}), n);
  }
}

/// True when no instruction in `iv[lo .. hi - 1]` writes memory or calls.
// local
[[nodiscard]] AlVal xa_air_r4ss_range_clean_p(std::vector<AlVal> iv, int64_t lo, int64_t hi) {
  if (lo >= hi) {
    return true;
  } else if (al_truthy(xa_air_r4sd_store_p(al_vec_ref(iv, lo)))) {
    return nullptr;
  } else {
    return xa_air_r4ss_range_clean_p(iv, al_fx_add(lo, int64_t{1}), hi);
  }
}

/// Reverse-BFS from `preds[cur]` back to `ld-b`, ensuring zero writes/calls occur on any path `(ld-b -> ... -> cur)`.
// local
[[nodiscard]] AlVal xa_air_r4ss_paths_clean_p(auto wl, int64_t ld_b, std::vector<AlVal> blocks, auto preds_m, auto seen, int64_t fuel) {
  if (al_is_null(wl)) {
    return true;
  } else if (fuel <= int64_t{0}) {
    return nullptr;
  } else {
    const auto b = al_head(wl);
    if ((b == ld_b) || al_has(seen, b)) {
      return xa_air_r4ss_paths_clean_p(al_tail(wl), ld_b, blocks, preds_m, seen, fuel);
    } else if (al_truthy(xa_air_r4ss_blk_writes_p(
      xa_air_blk_insts(al_vec_ref(blocks, b)),
      int64_t{0},
      al_len(xa_air_blk_insts(al_vec_ref(blocks, b)))
    ))) {
      return nullptr;
    } else {
      const auto ps = al_get(preds_m, b);
      if (al_is_null(ps)) {
        return nullptr;
      } else {
        return xa_air_r4ss_paths_clean_p(
          xa_rev_prepend(ps, al_tail(wl)),
          ld_b,
          blocks,
          preds_m,
          al_put(seen, b, true),
          al_fx_sub(fuel, int64_t{1})
        );
      }
    }
  }
}

/// Resolve ONLY direct `ld` or exact identity `(l.trunc i32 (l.sext i64 ld))` back to `lm` entry.
// local
[[nodiscard]] AlVal xa_air_r4ss_ld_of(auto v, auto lm, auto tm) {
  if (al_has(lm, v)) {
    return al_get(lm, v);
  } else if (al_has(tm, v) && al_eq(al_head(al_get(tm, v)), al_sym("tr32"))) {
    const auto s = al_get(tm, al_tail(al_get(tm, v)));
    if ((!al_is_null(s)) && al_eq(al_head(s), al_sym("sx64")) && al_has(lm, al_tail(s))) {
      return al_get(lm, al_tail(s));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Walk block `b` in RPO order: fold negated-cond nested selects, CSE dominating selects, drop redundant same-val `l.storex`.
// local
[[nodiscard]] AlVal xa_air_r4ss_rw_insts(std::vector<AlVal> iv, int64_t i, int64_t n, int64_t b, std::vector<AlVal> blocks, auto preds_m, auto idom, int64_t nb, auto cm, auto sm, auto lm, auto tm, auto sel_dom, auto sub_m, auto acc, auto chg) {
  if (i >= n) {
    return al_list(
      al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return iv; }),
      sel_dom,
      sub_m,
      chg
    );
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto d = xa_air_r4_one_dst(ins);
    if (al_equal(op, "l.storex") &&
      al_is_null(xa_air_inst_attrs(ins)) &&
      (xa_list_len(as) == int64_t{6}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), "i32") &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{3}, as)), al_sym("imm-i")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{4}, as)), al_sym("imm-i")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{5}, as)), al_sym("var"))) {
      const auto kb = xa_air_r4ss_op_key(al_nth(int64_t{1}, as));
      const auto ki = xa_air_r4ss_op_key(al_nth(int64_t{2}, as));
      const auto skey = al_cat(kb, al_cat("|", al_cat(ki, al_cat("|", al_cat(al_str(xa_air_v_op_arg1(al_nth(int64_t{3}, as))), al_cat("|", al_str(xa_air_v_op_arg1(al_nth(int64_t{4}, as)))))))));
      const auto ld = xa_air_r4ss_ld_of(xa_air_v_op_arg1(al_nth(int64_t{5}, as)), lm, tm);
      const auto same_p = al_and(
        (!al_is_null(ld)),
        [&]() -> AlVal {
          return al_and(
            al_equal(al_nth(int64_t{2}, ld), skey),
            [&]() -> AlVal {
              return al_and(
                xa_air_r1_dom_p(al_nth(int64_t{0}, ld), b, idom, nb),
                [&]() -> AlVal {
                  return [&]() -> AlVal {
                    if (al_nth(int64_t{0}, ld) == b) {
                      return xa_air_r4ss_range_clean_p(iv, int64_t{0}, i);
                    } else {
                      return al_and(
                        xa_air_r4ss_range_clean_p(iv, int64_t{0}, i),
                        [&]() -> AlVal {
                          return al_and(
                            [&]() -> AlVal {
                              const auto liv = xa_air_blk_insts(al_vec_ref(blocks, al_nth(int64_t{0}, ld)));
                              return (!(al_truthy(xa_air_r4ss_blk_writes_p(liv, int64_t{0}, al_len(liv)))));
                            }(),
                            [&]() -> AlVal {
                              return xa_air_r4ss_paths_clean_p(
                                al_get(preds_m, b),
                                al_nth(int64_t{0}, ld),
                                blocks,
                                preds_m,
                                AlMap{},
                                int64_t{48}
                              );
                            }
                          );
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
      if (al_truthy(same_p)) {
        return xa_air_r4ss_rw_insts(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          b,
          blocks,
          preds_m,
          idom,
          nb,
          cm,
          sm,
          lm,
          tm,
          sel_dom,
          sub_m,
          acc,
          true
        );
      } else {
        return xa_air_r4ss_rw_insts(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          b,
          blocks,
          preds_m,
          idom,
          nb,
          cm,
          sm,
          lm,
          tm,
          sel_dom,
          sub_m,
          al_cons(ins, acc),
          chg
        );
      }
    } else if (al_equal(op, "l.select") &&
      (xa_list_len(as) == int64_t{3}) &&
      (!al_is_null(d)) &&
      al_is_null(xa_air_inst_facts(ins))) {
      const auto c1 = al_nth(int64_t{0}, as);
      const auto a1 = al_nth(int64_t{1}, as);
      const auto b1 = al_nth(int64_t{2}, as);
      const auto b_sel = al_if(al_eq(xa_air_v_op_tag(b1), al_sym("var")), [&]() { return al_get(sm, xa_air_v_op_arg1(b1)); }, [&]() { return nullptr; });
      const auto c1_inf = al_if(al_eq(xa_air_v_op_tag(c1), al_sym("var")), [&]() { return al_get(cm, xa_air_v_op_arg1(c1)); }, [&]() { return nullptr; });
      const auto c2_inf = al_if(((!al_is_null(b_sel)) && al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, b_sel)), al_sym("var"))), [&]() { return al_get(cm, xa_air_v_op_arg1(al_nth(int64_t{0}, b_sel))); }, [&]() { return nullptr; });
      const auto k1 = al_if((!al_is_null(c1_inf)), [&]() { return xa_air_r4ss_cmp_key("x", al_nth(int64_t{1}, c1_inf), al_nth(int64_t{2}, c1_inf)); }, [&]() { return ""; });
      const auto k2 = al_if((!al_is_null(c2_inf)), [&]() { return xa_air_r4ss_cmp_key("x", al_nth(int64_t{1}, c2_inf), al_nth(int64_t{2}, c2_inf)); }, [&]() { return ""; });
      const auto neg_hit = ((!al_is_null(c1_inf)) &&
        (!al_is_null(c2_inf)) &&
        (!(al_equal(k1, ""))) &&
        al_equal(k1, k2) &&
        al_equal(xa_air_r4ss_neg_cmp_op(al_nth(int64_t{0}, c1_inf)), al_nth(int64_t{0}, c2_inf)));
      const auto nb1 = al_if(al_truthy(neg_hit), [&]() { return al_nth(int64_t{1}, b_sel); }, [&]() { return b1; });
      const auto ins1 = [&]() -> AlVal {
        if (al_truthy(neg_hit)) {
          return xa_air_mk_inst(
            xa_air_inst_dsts(ins),
            "l.select",
            al_list(c1, a1, nb1),
            nullptr,
            xa_air_inst_src(ins),
            xa_air_inst_attrs(ins)
          );
        } else {
          return ins;
        }
      }();
      const auto skey = xa_air_r4ss_sel_key(
        al_str(xa_air_v_dst_type(al_head(xa_air_inst_dsts(ins)))),
        c1,
        a1,
        nb1
      );
      const auto prev = al_if(al_equal(skey, ""), [&]() { return nullptr; }, [&]() { return al_get(sel_dom, skey); });
      const auto cse_hit = al_and(
        (!al_is_null(prev)),
        [&]() -> AlVal {
          return xa_air_r1_dom_p(al_tail(prev), b, idom, nb);
        }
      );
      if (al_truthy(cse_hit)) {
        return xa_air_r4ss_rw_insts(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          b,
          blocks,
          preds_m,
          idom,
          nb,
          cm,
          sm,
          lm,
          tm,
          sel_dom,
          al_put(sub_m, d, al_list(al_sym("var"), al_head(prev))),
          acc,
          true
        );
      } else {
        const auto sd1 = al_if((al_equal(skey, "") || al_has(sel_dom, skey)), [&]() { return sel_dom; }, [&]() { return al_put(sel_dom, skey, al_cons(d, b)); });
        return xa_air_r4ss_rw_insts(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          b,
          blocks,
          preds_m,
          idom,
          nb,
          cm,
          sm,
          lm,
          tm,
          sd1,
          sub_m,
          al_cons(ins1, acc),
          al_or(chg, [&]() -> AlVal { return neg_hit; })
        );
      }
    } else {
      return xa_air_r4ss_rw_insts(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        b,
        blocks,
        preds_m,
        idom,
        nb,
        cm,
        sm,
        lm,
        tm,
        sel_dom,
        sub_m,
        al_cons(ins, acc),
        chg
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r4ss_rpo_loop(auto rpo, std::vector<AlVal> blocks, auto preds_m, auto idom, int64_t nb, auto cm, auto sm, auto lm, auto tm, auto sel_dom, auto sub_m, auto edits, auto chg) {
  if (al_is_null(rpo)) {
    return al_list(edits, sub_m, chg);
  } else {
    const auto b = al_head(rpo);
    const auto blk = al_vec_ref(blocks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto r = xa_air_r4ss_rw_insts(
      iv,
      int64_t{0},
      al_len(iv),
      b,
      blocks,
      preds_m,
      idom,
      nb,
      cm,
      sm,
      lm,
      tm,
      sel_dom,
      sub_m,
      nullptr,
      nullptr
    );
    const auto ed1 = [&]() -> AlVal {
      if (al_truthy(al_nth(int64_t{3}, r))) {
        return al_put(edits, b, xa_air_mk_blk(
          b,
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          al_nth(int64_t{0}, r),
          xa_air_blk_term(blk),
          xa_air_blk_attrs(blk)
        ));
      } else {
        return edits;
      }
    }();
    return xa_air_r4ss_rpo_loop(
      al_tail(rpo),
      blocks,
      preds_m,
      idom,
      nb,
      cm,
      sm,
      lm,
      tm,
      al_nth(int64_t{1}, r),
      al_nth(int64_t{2}, r),
      ed1,
      al_or(chg, [&]() -> AlVal { return al_nth(int64_t{3}, r); })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r4ss_sub_blks(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto sub_m, auto acc) {
  if (b >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto tm = xa_air_blk_term(blk);
    const auto iv1 = xa_air_r2rl_sub_insts(xa_air_blk_insts(blk), sub_m);
    const auto tm1 = [&]() -> AlVal {
      if (al_is_null(tm)) {
        return nullptr;
      } else {
        return xa_air_mk_term(
          xa_air_term_op(tm),
          xa_air_opt_subst_ops(xa_air_term_args(tm), sub_m, nullptr),
          xa_air_term_src(tm),
          xa_air_term_attrs(tm)
        );
      }
    }();
    return xa_air_r4ss_sub_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      sub_m,
      al_cons(xa_air_mk_blk(
        b,
        xa_air_blk_name(blk),
        xa_air_blk_params(blk),
        iv1,
        tm1,
        xa_air_blk_attrs(blk)
      ), acc)
    );
  }
}

[[nodiscard]] AlVal xa_air_opt_r4_simp_select_store_fn(auto fn) {
  if (!al_truthy(xa_air_opt_loop_enabled_p(fn))) {
    return fn;
  } else {
    const auto blks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blks);
    if ((nb < int64_t{1}) || (!(al_truthy(xa_air_r4_no_reg_p(blks, int64_t{0}, nb))))) {
      return fn;
    } else {
      const auto bi = xa_air_fn_blkidx(fn);
      const auto pri = xa_air_opt_blks_pri(blks, bi);
      const auto preds_m = al_nth(int64_t{0}, pri);
      const auto rpo = al_nth(int64_t{1}, pri);
      const auto idom = al_nth(int64_t{2}, pri);
      if (!(xa_list_len(rpo) == nb)) {
        return fn;
      } else {
        const auto sc = xa_air_r4ss_scan_blks(
          fn,
          xa_air_fn_valtbl(fn),
          blks,
          int64_t{0},
          nb,
          AlMap{},
          AlMap{},
          AlMap{},
          AlMap{},
          AlMap{}
        );
        const auto rw = xa_air_r4ss_rpo_loop(
          rpo,
          blks,
          preds_m,
          idom,
          nb,
          al_nth(int64_t{1}, sc),
          al_nth(int64_t{2}, sc),
          al_nth(int64_t{3}, sc),
          al_nth(int64_t{4}, sc),
          AlMap{},
          AlMap{},
          AlMap{},
          nullptr
        );
        if (!(al_truthy(al_nth(int64_t{2}, rw)))) {
          return fn;
        } else {
          const auto sub_m = al_nth(int64_t{1}, rw);
          if ((al_len(sub_m) > int64_t{0}) && (!(al_truthy(xa_air_r2u_facts_clean_p(fn, blks, sub_m))))) {
            return fn;
          } else {
            const auto b1 = xa_air_r2_apply_edits(blks, int64_t{0}, nb, al_nth(int64_t{0}, rw), nullptr);
            const auto b2 = al_if((al_len(sub_m) == int64_t{0}), [&]() { return b1; }, [&]() { return xa_air_r4ss_sub_blks(b1, int64_t{0}, nb, sub_m, nullptr); });
            return xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn, b2));
          }
        }
      }
    }
  }
}

/// Collect all blocks in natural loop headed by `hbid` via reverse-walk from backedge preds.
// local
[[nodiscard]] AlVal xa_air_r4sp_loop_blks(auto wl, int64_t hbid, auto preds_m, auto lset) {
  if (al_is_null(wl)) {
    return lset;
  } else {
    const auto b = al_head(wl);
    if (al_has(lset, b) || (b == hbid)) {
      return xa_air_r4sp_loop_blks(al_tail(wl), hbid, preds_m, al_put(lset, b, true));
    } else {
      return xa_air_r4sp_loop_blks(
        xa_rev_prepend(al_get(preds_m, b), al_tail(wl)),
        hbid,
        preds_m,
        al_put(lset, b, true)
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r4sp_backedges(auto ps, int64_t hbid, auto idom, int64_t nb, auto acc) {
  if (al_is_null(ps)) {
    return acc;
  } else {
    const auto p = al_head(ps);
    return xa_air_r4sp_backedges(
      al_tail(ps),
      hbid,
      idom,
      nb,
      al_if(al_truthy(xa_air_r1_dom_p(hbid, p, idom, nb)), [&]() { return al_cons(p, acc); }, [&]() { return acc; })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r4sp_preheaders(auto ps, int64_t hbid, auto idom, int64_t nb, auto acc) {
  if (al_is_null(ps)) {
    return acc;
  } else {
    const auto p = al_head(ps);
    return xa_air_r4sp_preheaders(
      al_tail(ps),
      hbid,
      idom,
      nb,
      al_if(al_truthy(xa_air_r1_dom_p(hbid, p, idom, nb)), [&]() { return acc; }, [&]() { return al_cons(p, acc); })
    );
  }
}

/// Verify `hbid` dominates every block in `bids`, and every pred of every `b != hbid` in `bids` stays inside `lset`.
// local
[[nodiscard]] AlVal xa_air_r4sp_reducible_p(auto bids, int64_t hbid, auto lset, auto preds_m, auto idom, int64_t nb) {
  if (al_is_null(bids)) {
    return true;
  } else {
    const auto b = al_head(bids);
    if (al_truthy(xa_air_r1_dom_p(hbid, b, idom, nb)) &&
      ((b == hbid) || al_truthy(xa_air_r4sp_all_in_lset(al_get(preds_m, b), lset)))) {
      return xa_air_r4sp_reducible_p(al_tail(bids), hbid, lset, preds_m, idom, nb);
    } else {
      return nullptr;
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r4sp_all_in_lset(auto ps, auto lset) {
  if (al_is_null(ps)) {
    return true;
  } else if (al_has(lset, al_head(ps))) {
    return xa_air_r4sp_all_in_lset(al_tail(ps), lset);
  } else {
    return nullptr;
  }
}

/// Strict allowlist of pure non-memory ops allowed inside a scalar-promoted natural loop.
// local
[[nodiscard]] AlVal xa_air_r4sp_pure_op_p(std::string op) {
  return (al_equal(op, "l.add") ||
    al_equal(op, "l.sub") ||
    al_equal(op, "l.mul") ||
    al_equal(op, "l.and") ||
    al_equal(op, "l.or") ||
    al_equal(op, "l.xor") ||
    al_equal(op, "l.shl") ||
    al_equal(op, "l.shr") ||
    al_equal(op, "l.sar") ||
    al_equal(op, "l.sext") ||
    al_equal(op, "l.zext") ||
    al_equal(op, "l.trunc") ||
    al_equal(op, "l.eq") ||
    al_equal(op, "l.ne") ||
    al_equal(op, "l.lt") ||
    al_equal(op, "l.le") ||
    al_equal(op, "l.gt") ||
    al_equal(op, "l.ge") ||
    al_equal(op, "l.ult") ||
    al_equal(op, "l.ule") ||
    al_equal(op, "l.ugt") ||
    al_equal(op, "l.uge") ||
    al_equal(op, "l.select") ||
    al_equal(op, "l.val.bits") ||
    al_equal(op, "l.fix.word") ||
    al_equal(op, "h.const"));
}

/// Extract `(list iv-name start step lim)` from a simple single-IV natural loop header `hblk` + preheader `pblk`, else nil.
/// Matches preheader `(jump H ... (i start) ...)` and header `(l.ge iv (i lim))` + `br exit body` (or `l.lt` inverted),
/// where every backedge passes `(l.add iv (i step))` for `iv` with `start >= 0, step > 0, lim > start`.
// local
[[nodiscard]] AlVal xa_air_r4sp_find_iv_pos(auto hps, auto iv, int64_t k) {
  if (al_is_null(hps)) {
    return int64_t{-1};
  } else if (al_equal(xa_air_v_param_name(al_head(hps)), iv)) {
    return k;
  } else {
    return xa_air_r4sp_find_iv_pos(al_tail(hps), iv, al_fx_add(k, int64_t{1}));
  }
}

// local
[[nodiscard]] AlVal xa_air_r4sp_backedge_step(auto bes, int64_t hbid, auto hnm, int64_t pos, auto iv, std::vector<AlVal> blocks, auto def_m, auto step) {
  if (al_is_null(bes)) {
    return step;
  } else {
    const auto blk = al_vec_ref(blocks, al_head(bes));
    const auto tm = xa_air_blk_term(blk);
    if (al_is_null(tm) || (!(al_equal(al_str(xa_air_term_op(tm)), "jump")))) {
      return int64_t{-1};
    } else {
      const auto bref = al_head(xa_air_term_args(tm));
      const auto bargs = xa_air_v_op_arg2(bref);
      if ((!(al_equal(al_str(xa_air_v_op_arg1(bref)), hnm))) || (pos >= xa_list_len(bargs))) {
        return int64_t{-1};
      } else {
        const auto aop = al_nth(pos, bargs);
        const auto ins = al_if(al_eq(xa_air_v_op_tag(aop), al_sym("var")), [&]() { return al_get(def_m, xa_air_v_op_arg1(aop)); }, [&]() { return nullptr; });
        if ((!al_is_null(ins)) &&
          al_equal(al_str(xa_air_inst_op(ins)), "l.add") &&
          (xa_list_len(xa_air_inst_args(ins)) == int64_t{2}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, xa_air_inst_args(ins))), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, xa_air_inst_args(ins))), iv) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, xa_air_inst_args(ins))), al_sym("imm-i"))) {
          const auto st = xa_air_v_op_arg1(al_nth(int64_t{1}, xa_air_inst_args(ins)));
          if (al_truthy(xa_air_s3_fixnum_p(st)) &&
            (st > int64_t{0}) &&
            ((step == int64_t{0}) || (step == st))) {
            return xa_air_r4sp_backedge_step(al_tail(bes), hbid, hnm, pos, iv, blocks, def_m, st);
          } else {
            return int64_t{-1};
          }
        } else {
          return int64_t{-1};
        }
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r4sp_match_iv(auto hblk, auto pblk, int64_t hbid, auto bes, auto lset, auto bi, std::vector<AlVal> blocks, auto def_m) {
  const auto hiv = xa_air_blk_insts(hblk);
  const auto htm = xa_air_blk_term(hblk);
  const auto ptm = xa_air_blk_term(pblk);
  const auto hps = xa_air_blk_params(hblk);
  if ((!(al_len(hiv) == int64_t{1})) ||
    al_is_null(htm) ||
    (!(al_equal(al_str(xa_air_term_op(htm)), "br"))) ||
    al_is_null(ptm) ||
    (!(al_equal(al_str(xa_air_term_op(ptm)), "jump")))) {
    return nullptr;
  } else {
    const auto ci = al_at_c<0>(hiv);
    const auto cd = xa_air_r4_one_dst(ci);
    const auto cop = al_str(xa_air_inst_op(ci));
    const auto cas = xa_air_inst_args(ci);
    const auto tas = xa_air_term_args(htm);
    const auto tid = [&]() -> AlVal {
      if ((xa_list_len(tas) >= int64_t{3}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, tas)), al_sym("blk-ref"))) {
        return al_get(bi, al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, tas))));
      } else {
        return nullptr;
      }
    }();
    const auto fid = [&]() -> AlVal {
      if ((xa_list_len(tas) >= int64_t{3}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, tas)), al_sym("blk-ref"))) {
        return al_get(bi, al_str(xa_air_v_op_arg1(al_nth(int64_t{2}, tas))));
      } else {
        return nullptr;
      }
    }();
    const auto pol_ok = ((!al_is_null(cd)) &&
      (!al_is_null(tid)) &&
      (!al_is_null(fid)) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, tas)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, tas)), cd) &&
      ((al_equal(cop, "l.ge") && (!(al_has(lset, tid))) && al_has(lset, fid)) ||
        (al_equal(cop, "l.lt") && al_has(lset, tid) && (!(al_has(lset, fid))))));
    if (al_truthy(pol_ok) &&
      (xa_list_len(cas) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, cas)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, cas)), al_sym("imm-i")) &&
      al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, cas))))) {
      const auto iv = xa_air_v_op_arg1(al_nth(int64_t{0}, cas));
      const auto lim = xa_air_v_op_arg1(al_nth(int64_t{1}, cas));
      const auto pos = xa_air_r4sp_find_iv_pos(hps, iv, int64_t{0});
      const auto pargs = xa_air_v_op_arg2(al_head(xa_air_term_args(ptm)));
      if ((pos < int64_t{0}) ||
        (!(al_equal(al_str(xa_air_v_param_type(al_nth(pos, hps))), "i64"))) ||
        (pos >= xa_list_len(pargs)) ||
        (!(al_eq(xa_air_v_op_tag(al_nth(pos, pargs)), al_sym("imm-i")))) ||
        (!(al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(pos, pargs))))))) {
        return nullptr;
      } else {
        const auto start = xa_air_v_op_arg1(al_nth(pos, pargs));
        const auto stp = xa_air_r4sp_backedge_step(
          bes,
          hbid,
          al_str(xa_air_blk_name(hblk)),
          pos,
          iv,
          blocks,
          def_m,
          int64_t{0}
        );
        if ((start >= int64_t{0}) &&
          (stp > int64_t{0}) &&
          (stp <= int64_t{1048576}) &&
          (lim > start) &&
          (lim <= int64_t{1048576})) {
          const auto max_iv = al_fx_add(start, al_fx_mul(al_div(al_fx_sub(al_fx_sub(lim, int64_t{1}), start), stp), stp));
          return al_list(iv, start, stp, lim, max_iv);
        } else {
          return nullptr;
        }
      }
    } else {
      return nullptr;
    }
  }
}

/// Scan all instructions in `lset` using a fail-closed pure allowlist + exact `i32` load/store collection.
/// Marks any `(base, off)` slot in `bad-m` if any load has facts/attrs or any store stores a non-`i32` var/has attrs!
// local
[[nodiscard]] AlVal xa_air_r4sp_scan_lset_insts(std::vector<AlVal> iv, int64_t i, int64_t n, auto vt, auto lds, auto sts, auto bad_m) {
  if (i >= n) {
    return al_list(true, lds, sts, bad_m);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    if (al_truthy(xa_air_r4sp_pure_op_p(op))) {
      return xa_air_r4sp_scan_lset_insts(iv, al_fx_add(i, int64_t{1}), n, vt, lds, sts, bad_m);
    } else if (al_equal(op, "l.loadx") || al_equal(op, "l.storex")) {
      return xa_air_r4sp_scan_lset_insts(iv, al_fx_add(i, int64_t{1}), n, vt, lds, sts, bad_m);
    } else if (al_equal(op, "l.load") &&
      (xa_list_len(as) == int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), "i32") &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("imm-i")) &&
      al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{2}, as))))) {
      const auto k = al_cat(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), al_cat(":", al_str(xa_air_v_op_arg1(al_nth(int64_t{2}, as)))));
      const auto ok_ld = (al_is_null(xa_air_inst_facts(ins)) &&
        al_is_null(xa_air_inst_attrs(ins)) &&
        (!al_is_null(xa_air_r4_one_dst(ins))));
      return xa_air_r4sp_scan_lset_insts(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        vt,
        al_put(lds, k, al_cons(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), xa_air_v_op_arg1(al_nth(int64_t{2}, as)))),
        sts,
        al_if(al_truthy(ok_ld), [&]() { return bad_m; }, [&]() { return al_put(bad_m, k, true); })
      );
    } else if (al_equal(op, "l.store") &&
      (xa_list_len(as) == int64_t{4}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), "i32") &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("imm-i")) &&
      al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{2}, as))))) {
      const auto k = al_cat(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), al_cat(":", al_str(xa_air_v_op_arg1(al_nth(int64_t{2}, as)))));
      const auto vop = al_nth(int64_t{3}, as);
      const auto ok_st = (al_is_null(xa_air_inst_attrs(ins)) &&
        al_eq(xa_air_v_op_tag(vop), al_sym("var")) &&
        al_equal(al_str(xa_air_v_op_type(vop, vt)), "i32"));
      return xa_air_r4sp_scan_lset_insts(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        vt,
        lds,
        al_put(sts, k, al_cons(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), xa_air_v_op_arg1(al_nth(int64_t{2}, as)))),
        al_if(al_truthy(ok_st), [&]() { return bad_m; }, [&]() { return al_put(bad_m, k, true); })
      );
    } else if (al_equal(op, "l.load") || al_equal(op, "l.store")) {
      return xa_air_r4sp_scan_lset_insts(iv, al_fx_add(i, int64_t{1}), n, vt, lds, sts, bad_m);
    } else {
      return al_list(nullptr, lds, sts, bad_m);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r4sp_has_swarm_p(auto ops) {
  if (al_is_null(ops)) {
    return nullptr;
  } else if (al_eq(xa_air_v_op_tag(al_head(ops)), al_sym("sw-arm"))) {
    return true;
  } else {
    return xa_air_r4sp_has_swarm_p(al_tail(ops));
  }
}

// local
[[nodiscard]] AlVal xa_air_r4sp_scan_lset(auto bids, std::vector<AlVal> blocks, auto vt, auto lds, auto sts, auto bad_m) {
  if (al_is_null(bids)) {
    return al_list(true, lds, sts, bad_m);
  } else {
    const auto blk = al_vec_ref(blocks, al_head(bids));
    const auto tm = xa_air_blk_term(blk);
    const auto iv = xa_air_blk_insts(blk);
    if (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")) ||
      ((!al_is_null(tm)) && al_truthy(xa_air_r4sp_has_swarm_p(xa_air_term_args(tm))))) {
      return al_list(nullptr, lds, sts, bad_m);
    } else {
      const auto r = xa_air_r4sp_scan_lset_insts(iv, int64_t{0}, al_len(iv), vt, lds, sts, bad_m);
      if (!(al_truthy(al_nth(int64_t{0}, r)))) {
        return r;
      } else {
        return xa_air_r4sp_scan_lset(
          al_tail(bids),
          blocks,
          vt,
          al_nth(int64_t{1}, r),
          al_nth(int64_t{2}, r),
          al_nth(int64_t{3}, r)
        );
      }
    }
  }
}

/// Resolve operand `op` transitively through `sub-m` so `sub-m` never holds multi-hop chains to deleted SSA defs.
// local
[[nodiscard]] AlVal xa_air_r4_resolve_sub(auto op, auto sub_m, int64_t fuel) {
  if ((fuel <= int64_t{0}) || (!(al_eq(xa_air_v_op_tag(op), al_sym("var"))))) {
    return op;
  } else {
    const auto v = xa_air_v_op_arg1(op);
    if (al_has(sub_m, v)) {
      return xa_air_r4_resolve_sub(al_get(sub_m, v), sub_m, al_fx_sub(fuel, int64_t{1}));
    } else {
      return op;
    }
  }
}

/// Filter `rpo` to members of `lset` so loop blocks are always visited in strict RPO (dominator) order.
// local
[[nodiscard]] AlVal xa_air_r4sp_rpo_in_lset(auto rpo, auto lset, auto acc) {
  if (al_is_null(rpo)) {
    return al_reverse(acc);
  } else if (al_has(lset, al_head(rpo))) {
    return xa_air_r4sp_rpo_in_lset(al_tail(rpo), lset, al_cons(al_head(rpo), acc));
  } else {
    return xa_air_r4sp_rpo_in_lset(al_tail(rpo), lset, acc);
  }
}

/// True when `[lo, hi)` lies strictly inside `i32-vec` param `base`'s proven `(len-is L)` payload `[11, 11 + 4*L)`.
// local
[[nodiscard]] AlVal xa_air_r4_i32vec_range_inbounds_p(auto fn, auto base, int64_t lo, int64_t hi) {
  const auto inf = xa_air_r4_param_i32vec_info(xa_air_fn_params(fn), base);
  return al_and(
    al_head(inf),
    [&]() -> AlVal {
      return ((al_tail(inf) > int64_t{0}) &&
        (lo >= int64_t{11}) &&
        (lo <= hi) &&
        (hi <= al_fx_add(int64_t{11}, al_fx_mul(int64_t{4}, al_tail(inf)))));
    }
  );
}

/// Verify `(base, K)` is provably disjoint from EVERY other memory instruction in `lset`, AND every memory instruction
/// in `lset` has zero attributes (non-volatile) and lies strictly within proven `(len-is L)` bounds (non-trapping!).
// local
[[nodiscard]] AlVal xa_air_r4sp_slot_disj_insts(auto fn, std::vector<AlVal> iv, int64_t i, int64_t n, auto base, int64_t k, auto iv_info) {
  if (i >= n) {
    return true;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    if (al_equal(op, "l.load") || al_equal(op, "l.store")) {
      if (al_is_null(xa_air_inst_attrs(ins)) &&
        (xa_list_len(as) >= int64_t{3}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("imm-i")) &&
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{2}, as)))) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), base)) {
        const auto ty = al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as)));
        const auto o2 = xa_air_v_op_arg1(al_nth(int64_t{2}, as));
        const auto sz2 = [&]() -> AlVal {
          if (al_equal(ty, "i32")) {
            return int64_t{4};
          } else if (al_equal(ty, "i64")) {
            return int64_t{8};
          } else if (al_equal(ty, "f64")) {
            return int64_t{8};
          } else if (al_equal(ty, "val")) {
            return int64_t{8};
          } else {
            return int64_t{0};
          }
        }();
        const auto ib = al_or(
          (al_equal(op, "l.load") && (o2 == int64_t{3}) && (sz2 == int64_t{8})),
          [&]() -> AlVal {
            return xa_air_r4_i32vec_range_inbounds_p(fn, base, o2, al_fx_add(o2, sz2));
          }
        );
        if ((sz2 > int64_t{0}) &&
          (o2 >= int64_t{0}) &&
          (o2 <= int64_t{1048576}) &&
          al_truthy(ib) &&
          ((al_equal(ty, "i32") && (o2 == k)) ||
            (al_fx_add(o2, sz2) <= k) ||
            (al_fx_add(k, int64_t{4}) <= o2))) {
          return xa_air_r4sp_slot_disj_insts(fn, iv, al_fx_add(i, int64_t{1}), n, base, k, iv_info);
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    } else if (al_equal(op, "l.loadx") || al_equal(op, "l.storex")) {
      if (al_is_null(xa_air_inst_attrs(ins)) &&
        (!al_is_null(iv_info)) &&
        (xa_list_len(as) >= int64_t{5}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
        al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), "i32") &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), base) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("var")) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, as)), al_nth(int64_t{0}, iv_info)) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{3}, as)), al_sym("imm-i")) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{3}, as)), int64_t{4}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{4}, as)), al_sym("imm-i")) &&
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{4}, as))))) {
        const auto off = xa_air_v_op_arg1(al_nth(int64_t{4}, as));
        if ((off < int64_t{0}) || (off > int64_t{1048576})) {
          return nullptr;
        } else {
          const auto lo_b = al_fx_add(off, al_fx_mul(int64_t{4}, al_nth(int64_t{1}, iv_info)));
          const auto hi_b = al_fx_add(off, al_fx_add(al_fx_mul(int64_t{4}, al_nth(int64_t{4}, iv_info)), int64_t{4}));
          if (al_truthy(xa_air_r4_i32vec_range_inbounds_p(fn, base, lo_b, hi_b)) &&
            ((al_fx_add(k, int64_t{4}) <= lo_b) || (hi_b <= k))) {
            return xa_air_r4sp_slot_disj_insts(fn, iv, al_fx_add(i, int64_t{1}), n, base, k, iv_info);
          } else {
            return nullptr;
          }
        }
      } else {
        return nullptr;
      }
    } else {
      return xa_air_r4sp_slot_disj_insts(fn, iv, al_fx_add(i, int64_t{1}), n, base, k, iv_info);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r4sp_slot_disj_blks(auto fn, auto bids, std::vector<AlVal> blocks, auto base, int64_t k, auto iv_info) {
  if (al_is_null(bids)) {
    return true;
  } else {
    const auto iv = xa_air_blk_insts(al_vec_ref(blocks, al_head(bids)));
    if (al_truthy(xa_air_r4sp_slot_disj_insts(fn, iv, int64_t{0}, al_len(iv), base, k, iv_info))) {
      return xa_air_r4sp_slot_disj_blks(fn, al_tail(bids), blocks, base, k, iv_info);
    } else {
      return nullptr;
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r4sp_pick_slot(auto fn, auto ks, auto sts, auto bad_m, auto bids, std::vector<AlVal> blocks, auto iv_info, int64_t hbid, auto hps_m, auto idom, int64_t nb, auto def_blk_m) {
  if (al_is_null(ks)) {
    return nullptr;
  } else {
    const auto k = al_head(ks);
    if ((!(al_has(sts, k))) || al_has(bad_m, k)) {
      return xa_air_r4sp_pick_slot(
        fn,
        al_tail(ks),
        sts,
        bad_m,
        bids,
        blocks,
        iv_info,
        hbid,
        hps_m,
        idom,
        nb,
        def_blk_m
      );
    } else {
      const auto pr = al_get(sts, k);
      const auto base = al_head(pr);
      const auto off = al_tail(pr);
      const auto db = al_get(def_blk_m, base);
      if (al_truthy(xa_air_r4_i32vec_inbounds_p(fn, base, off)) &&
        (!(al_has(hps_m, base))) &&
        (al_is_null(db) || ((!(db == hbid)) && al_truthy(xa_air_r1_dom_p(db, hbid, idom, nb)))) &&
        al_truthy(xa_air_r4sp_slot_disj_blks(fn, bids, blocks, base, off, iv_info))) {
        return pr;
      } else {
        return xa_air_r4sp_pick_slot(
          fn,
          al_tail(ks),
          sts,
          bad_m,
          bids,
          blocks,
          iv_info,
          hbid,
          hps_m,
          idom,
          nb,
          def_blk_m
        );
      }
    }
  }
}

/// Rewrite instructions of one loop block `b` promoting `(base, off)` from SSA var `cur` (transitively resolving `sub-m`!).
// local
[[nodiscard]] AlVal xa_air_r4sp_rw_loop_insts(std::vector<AlVal> iv, int64_t i, int64_t n, auto base, int64_t off, auto cur, auto sub_m, auto acc) {
  if (i >= n) {
    return al_list(xa_air_list_to_vec(al_reverse(acc)), cur, sub_m);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto d = xa_air_r4_one_dst(ins);
    if (al_equal(op, "l.load") &&
      (!al_is_null(d)) &&
      al_is_null(xa_air_inst_facts(ins)) &&
      (xa_list_len(as) == int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), "i32") &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), base) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, as)), off)) {
      return xa_air_r4sp_rw_loop_insts(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        base,
        off,
        cur,
        al_put(sub_m, d, xa_air_r4_resolve_sub(cur, sub_m, int64_t{16})),
        acc
      );
    } else if (al_equal(op, "l.store") &&
      (xa_list_len(as) == int64_t{4}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), "i32") &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), base) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, as)), off)) {
      const auto v1 = xa_air_r4_resolve_sub(al_nth(int64_t{3}, as), sub_m, int64_t{16});
      return xa_air_r4sp_rw_loop_insts(iv, al_fx_add(i, int64_t{1}), n, base, off, v1, sub_m, acc);
    } else {
      return xa_air_r4sp_rw_loop_insts(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        base,
        off,
        cur,
        sub_m,
        al_cons(ins, acc)
      );
    }
  }
}

/// Rewrite outgoing `blk-ref` args of a block in `lset`: append `cur` for targets inside `lset`; for EVERY exit target
/// outside `lset`, route through a guarded trampoline `(br (l.ne cur v-init) wb-do orig-exit)` so non-storing runs
/// perform ZERO memory writes while storing runs ALWAYS flush `cur` before exit (including trap/unreachable exits!).
// local
[[nodiscard]] AlVal xa_air_r4sp_rw_targs(auto ops, auto lset, std::vector<AlVal> blocks, auto bi, auto vt, auto base, int64_t off, auto cur, auto v_init, auto taken, auto vtaken, auto extra, auto acc) {
  if (al_is_null(ops)) {
    return al_list(al_reverse(acc), taken, vtaken, extra);
  } else {
    const auto a = al_head(ops);
    const auto tg = xa_air_v_op_tag(a);
    if (!(al_eq(tg, al_sym("blk-ref")))) {
      return xa_air_r4sp_rw_targs(
        al_tail(ops),
        lset,
        blocks,
        bi,
        vt,
        base,
        off,
        cur,
        v_init,
        taken,
        vtaken,
        extra,
        al_cons(a, acc)
      );
    } else {
      const auto tnm = al_str(xa_air_v_op_arg1(a));
      const auto tid = al_get(bi, tnm);
      if ((!al_is_null(tid)) && al_has(lset, tid)) {
        return xa_air_r4sp_rw_targs(
          al_tail(ops),
          lset,
          blocks,
          bi,
          vt,
          base,
          off,
          cur,
          v_init,
          taken,
          vtaken,
          extra,
          al_cons(al_list(al_sym("blk-ref"), tnm, xa_append_fast(xa_air_v_op_arg2(a), al_list(cur))), acc)
        );
      } else {
        const auto k = xa_list_len(extra);
        const auto gnm = xa_air_opt_loop_fresh_blk("_r4wg_", "", k, bi, taken);
        const auto tk1 = al_put(taken, gnm, true);
        const auto wnm = xa_air_opt_loop_fresh_blk("_r4wb_", "", k, bi, tk1);
        const auto tk2 = al_put(tk1, wnm, true);
        const auto cnm = xa_air_opt_loop_fresh_blk("_r4wc_", "", k, vt, vtaken);
        const auto vt1 = al_put(vtaken, cnm, true);
        const auto cmp_ins = xa_air_mk_inst(
          al_list(al_list(cnm, "b1")),
          "l.ne",
          al_list(cur, al_list(al_sym("var"), v_init)),
          nullptr,
          nullptr,
          nullptr
        );
        const auto g_blk = xa_air_mk_blk(
          int64_t{-1},
          gnm,
          nullptr,
          xa_air_list_to_vec(al_list(cmp_ins)),
          xa_air_mk_term(
            "br",
            al_list(al_list(al_sym("var"), cnm), al_list(al_sym("blk-ref"), wnm, nullptr), a),
            nullptr,
            nullptr
          ),
          nullptr
        );
        const auto wb_ins = xa_air_mk_inst(
          nullptr,
          "l.store",
          al_list(
            al_list(al_sym("imm-type"), "i32"),
            al_list(al_sym("var"), base),
            al_list(al_sym("imm-i"), off),
            cur
          ),
          nullptr,
          nullptr,
          nullptr
        );
        const auto wb_blk = xa_air_mk_blk(
          int64_t{-1},
          wnm,
          nullptr,
          xa_air_list_to_vec(al_list(wb_ins)),
          xa_air_mk_term("jump", al_list(a), nullptr, nullptr),
          nullptr
        );
        return xa_air_r4sp_rw_targs(
          al_tail(ops),
          lset,
          blocks,
          bi,
          vt,
          base,
          off,
          cur,
          v_init,
          tk2,
          vt1,
          al_cons(wb_blk, al_cons(g_blk, extra)),
          al_cons(al_list(al_sym("blk-ref"), gnm, nullptr), acc)
        );
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r4sp_build_pnames(auto bids, auto vt, auto taken, auto acc) {
  if (al_is_null(bids)) {
    return al_cons(acc, taken);
  } else {
    const auto b = al_head(bids);
    const auto vnm = xa_air_opt_loop_fresh_blk("_r4sp_", "", b, vt, taken);
    return xa_air_r4sp_build_pnames(
      al_tail(bids),
      vt,
      al_put(taken, vnm, true),
      al_put(acc, b, vnm)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r4sp_rw_all_loop(auto bids, std::vector<AlVal> blocks, auto bi, auto vt, auto lset, auto base, int64_t off, auto pnm_m, auto v_init, auto edits, auto sub_m, auto taken, auto vtaken, auto extra) {
  if (al_is_null(bids)) {
    return al_list(edits, sub_m, extra);
  } else {
    const auto b = al_head(bids);
    const auto blk = al_vec_ref(blocks, b);
    const auto vnm = al_get(pnm_m, b);
    const auto r1 = xa_air_r4sp_rw_loop_insts(
      xa_air_blk_insts(blk),
      int64_t{0},
      al_len(xa_air_blk_insts(blk)),
      base,
      off,
      al_list(al_sym("var"), vnm),
      sub_m,
      nullptr
    );
    const auto tm = xa_air_blk_term(blk);
    const auto r2 = [&]() -> AlVal {
      if (al_is_null(tm)) {
        return al_list(nullptr, taken, vtaken, extra);
      } else {
        return xa_air_r4sp_rw_targs(
          xa_air_term_args(tm),
          lset,
          blocks,
          bi,
          vt,
          base,
          off,
          al_nth(int64_t{1}, r1),
          v_init,
          taken,
          vtaken,
          extra,
          nullptr
        );
      }
    }();
    const auto tm1 = [&]() -> AlVal {
      if (al_is_null(tm)) {
        return nullptr;
      } else {
        return xa_air_mk_term(
          xa_air_term_op(tm),
          al_nth(int64_t{0}, r2),
          xa_air_term_src(tm),
          xa_air_term_attrs(tm)
        );
      }
    }();
    const auto nbk = xa_air_mk_blk(
      b,
      xa_air_blk_name(blk),
      xa_append_fast(xa_air_blk_params(blk), al_list(al_list(vnm, "i32"))),
      al_nth(int64_t{0}, r1),
      tm1,
      xa_air_blk_attrs(blk)
    );
    return xa_air_r4sp_rw_all_loop(
      al_tail(bids),
      blocks,
      bi,
      vt,
      lset,
      base,
      off,
      pnm_m,
      v_init,
      al_put(edits, b, nbk),
      al_nth(int64_t{2}, r1),
      al_nth(int64_t{1}, r2),
      al_nth(int64_t{2}, r2),
      al_nth(int64_t{3}, r2)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r4sp_try_hdr(auto fn, std::vector<AlVal> blocks, int64_t hbid, int64_t nb, auto bi, auto rpo, auto preds_m, auto idom, auto def_m, auto def_blk_m, auto inst_tgts) {
  const auto hblk = al_vec_ref(blocks, hbid);
  const auto hat = xa_air_blk_attrs(hblk);
  const auto ps = al_get(preds_m, hbid);
  if ((!(al_truthy(xa_air_v_has_attr_p(hat, "loop-header")))) ||
    al_truthy(xa_air_v_has_attr_p(hat, "handler")) ||
    al_has(inst_tgts, al_str(xa_air_blk_name(hblk))) ||
    (xa_list_len(ps) < int64_t{2})) {
    return nullptr;
  } else {
    const auto pres = xa_air_r4sp_preheaders(ps, hbid, idom, nb, nullptr);
    const auto bes = xa_air_r4sp_backedges(ps, hbid, idom, nb, nullptr);
    if ((!(xa_list_len(pres) == int64_t{1})) || al_is_null(bes)) {
      return nullptr;
    } else {
      const auto pre = al_head(pres);
      const auto pblk = al_vec_ref(blocks, pre);
      const auto ptm = xa_air_blk_term(pblk);
      const auto lset = xa_air_r4sp_loop_blks(bes, hbid, preds_m, al_put(AlMap{}, hbid, true));
      const auto bids = xa_air_r4sp_rpo_in_lset(rpo, lset, nullptr);
      if (al_is_null(ptm) ||
        (!(al_equal(al_str(xa_air_term_op(ptm)), "jump"))) ||
        al_has(lset, pre) ||
        al_has(lset, int64_t{0}) ||
        (xa_list_len(bids) > int64_t{48}) ||
        (!(al_truthy(xa_air_r4sp_reducible_p(bids, hbid, lset, preds_m, idom, nb))))) {
        return nullptr;
      } else {
        const auto iv_info = xa_air_r4sp_match_iv(hblk, pblk, hbid, bes, lset, bi, blocks, def_m);
        const auto sc = al_if(al_is_null(iv_info), [&]() { return nullptr; }, [&]() { return xa_air_r4sp_scan_lset(bids, blocks, xa_air_fn_valtbl(fn), AlMap{}, AlMap{}, AlMap{}); });
        if (al_is_null(sc) || (!(al_truthy(al_nth(int64_t{0}, sc))))) {
          return nullptr;
        } else {
          const auto hps_m = xa_air_opt_loop_dset(xa_air_blk_params(hblk), AlMap{});
          const auto slot = xa_air_r4sp_pick_slot(
            fn,
            al_map_keys(al_nth(int64_t{1}, sc)),
            al_nth(int64_t{2}, sc),
            al_nth(int64_t{3}, sc),
            bids,
            blocks,
            iv_info,
            hbid,
            hps_m,
            idom,
            nb,
            def_blk_m
          );
          if (al_is_null(slot)) {
            return nullptr;
          } else {
            return al_list(hbid, pre, lset, bids, al_head(slot), al_tail(slot));
          }
        }
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r4sp_find(auto fn, std::vector<AlVal> blocks, int64_t b, int64_t nb, auto bi, auto rpo, auto preds_m, auto idom, auto def_m, auto def_blk_m, auto inst_tgts) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto hit = xa_air_r4sp_try_hdr(
      fn,
      blocks,
      b,
      nb,
      bi,
      rpo,
      preds_m,
      idom,
      def_m,
      def_blk_m,
      inst_tgts
    );
    if (!al_is_null(hit)) {
      return hit;
    } else {
      return xa_air_r4sp_find(
        fn,
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        bi,
        rpo,
        preds_m,
        idom,
        def_m,
        def_blk_m,
        inst_tgts
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r4sp_def_blks(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto m) {
  if (b >= nb) {
    return m;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto m1 = xa_air_r4sp_db_params(xa_air_blk_params(blk), b, m);
    return xa_air_r4sp_def_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_air_r4sp_db_insts(iv, int64_t{0}, al_len(iv), b, m1)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r4sp_db_params(auto ps, int64_t b, auto m) {
  if (al_is_null(ps)) {
    return m;
  } else {
    return xa_air_r4sp_db_params(al_tail(ps), b, al_put(m, xa_air_v_param_name(al_head(ps)), b));
  }
}

// local
[[nodiscard]] AlVal xa_air_r4sp_db_insts(std::vector<AlVal> iv, int64_t i, int64_t n, int64_t b, auto m) {
  if (i >= n) {
    return m;
  } else {
    const auto d = xa_air_r4_one_dst(al_vec_ref(iv, i));
    return xa_air_r4sp_db_insts(
      iv,
      al_fx_add(i, int64_t{1}),
      n,
      b,
      al_if(al_is_null(d), [&]() { return m; }, [&]() { return al_put(m, d, b); })
    );
  }
}

[[nodiscard]] AlVal xa_air_opt_r4_promote_loop_slot_fn(auto fn) {
  if (!al_truthy(xa_air_opt_loop_enabled_p(fn))) {
    return fn;
  } else {
    const auto blks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blks);
    if ((nb < int64_t{3}) || (!(al_truthy(xa_air_r4_no_reg_p(blks, int64_t{0}, nb))))) {
      return fn;
    } else {
      const auto bi = xa_air_fn_blkidx(fn);
      const auto vt = xa_air_fn_valtbl(fn);
      const auto pri = xa_air_opt_blks_pri(blks, bi);
      const auto preds_m = al_nth(int64_t{0}, pri);
      const auto rpo = al_nth(int64_t{1}, pri);
      const auto idom = al_nth(int64_t{2}, pri);
      if (!(xa_list_len(rpo) == nb)) {
        return fn;
      } else {
        const auto def_m = al_nth(int64_t{0}, xa_air_r1_scan_blks(blks, int64_t{0}, nb, AlMap{}, AlMap{}, AlMap{}, AlMap{}));
        const auto db_m = xa_air_r4sp_def_blks(blks, int64_t{0}, nb, AlMap{});
        const auto it = xa_air_dbp_inst_tgts_blks(blks, int64_t{0}, nb, AlMap{});
        const auto hit = xa_air_r4sp_find(fn, blks, int64_t{0}, nb, bi, rpo, preds_m, idom, def_m, db_m, it);
        if (al_is_null(hit)) {
          return fn;
        } else {
          const auto hbid = al_nth(int64_t{0}, hit);
          const auto pre = al_nth(int64_t{1}, hit);
          const auto lset = al_nth(int64_t{2}, hit);
          const auto bids = al_nth(int64_t{3}, hit);
          const auto base = al_nth(int64_t{4}, hit);
          const auto off = al_nth(int64_t{5}, hit);
          const auto pnr = xa_air_r4sp_build_pnames(bids, vt, AlMap{}, AlMap{});
          const auto pnm_m = al_head(pnr);
          const auto v_init = xa_air_opt_loop_fresh_blk("_r4si_", "", hbid, vt, al_tail(pnr));
          const auto vt0 = al_put(al_tail(pnr), v_init, true);
          const auto r = xa_air_r4sp_rw_all_loop(
            bids,
            blks,
            bi,
            vt,
            lset,
            base,
            off,
            pnm_m,
            v_init,
            AlMap{},
            AlMap{},
            AlMap{},
            vt0,
            nullptr
          );
          const auto sub_m = al_nth(int64_t{1}, r);
          if ((al_len(sub_m) > int64_t{0}) && (!(al_truthy(xa_air_r2u_facts_clean_p(fn, blks, sub_m))))) {
            return fn;
          } else {
            const auto pblk = al_vec_ref(blks, pre);
            const auto piv = xa_air_blk_insts(pblk);
            const auto ptm = xa_air_blk_term(pblk);
            const auto pbref = al_head(xa_air_term_args(ptm));
            const auto ld_init = xa_air_mk_inst(
              al_list(al_list(v_init, "i32")),
              "l.load",
              al_list(
                al_list(al_sym("imm-type"), "i32"),
                al_list(al_sym("var"), base),
                al_list(al_sym("imm-i"), off)
              ),
              nullptr,
              nullptr,
              nullptr
            );
            const auto piv1 = xa_air_list_to_vec(
              xa_append_fast(
                al_reverse(xa_air_opt_gvn_prefix(piv, int64_t{0}, al_len(piv), nullptr)),
                al_list(ld_init)
              )
            );
            const auto ptm1 = xa_air_mk_term(
              "jump",
              al_list(
                al_list(
                  al_sym("blk-ref"),
                  al_str(xa_air_v_op_arg1(pbref)),
                  xa_append_fast(xa_air_v_op_arg2(pbref), al_list(al_list(al_sym("var"), v_init)))
                )
              ),
              xa_air_term_src(ptm),
              xa_air_term_attrs(ptm)
            );
            const auto npblk = xa_air_mk_blk(
              pre,
              xa_air_blk_name(pblk),
              xa_air_blk_params(pblk),
              piv1,
              ptm1,
              xa_air_blk_attrs(pblk)
            );
            const auto ed1 = al_put(al_nth(int64_t{0}, r), pre, npblk);
            const auto b1 = xa_air_r2_apply_edits(blks, int64_t{0}, nb, ed1, nullptr);
            const auto b2 = xa_air_opt_l_append_blks(b1, int64_t{0}, nb, al_reverse(al_nth(int64_t{2}, r)), nullptr);
            const auto b3 = al_if((al_len(sub_m) == int64_t{0}), [&]() { return b2; }, [&]() { return xa_air_r4ss_sub_blks(b2, int64_t{0}, al_len(b2), sub_m, nullptr); });
            return xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn, b3));
          }
        }
      }
    }
  }
}

/// Walk single-entry subgraph rooted at `tid`, stopping at `mid` and shared trap/unreachable blocks (rejecting any
/// `handler` or `inst-tgts` block inside `tset` so `tid` strictly dominates every exit into `mid`!).
// local
[[nodiscard]] AlVal xa_air_r4jp_sub(auto wl, int64_t mid, int64_t jid, std::vector<AlVal> blocks, auto bi, auto inst_tgts, auto tset, auto exits, auto traps, int64_t fuel) {
  if (al_is_null(wl)) {
    return al_list(true, tset, exits, traps);
  } else if (fuel <= int64_t{0}) {
    return al_list(nullptr, tset, exits, traps);
  } else {
    const auto b = al_head(wl);
    if (b == mid) {
      return xa_air_r4jp_sub(al_tail(wl), mid, jid, blocks, bi, inst_tgts, tset, exits, traps, fuel);
    } else if (b == jid) {
      return al_list(nullptr, tset, exits, traps);
    } else if (al_has(tset, b) || al_has(traps, b)) {
      return xa_air_r4jp_sub(al_tail(wl), mid, jid, blocks, bi, inst_tgts, tset, exits, traps, fuel);
    } else {
      const auto blk = al_vec_ref(blocks, b);
      const auto tm = xa_air_blk_term(blk);
      const auto top = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
      if (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")) ||
        al_has(inst_tgts, al_str(xa_air_blk_name(blk)))) {
        return al_list(nullptr, tset, exits, traps);
      } else if (al_equal(top, "trap") || al_equal(top, "unreachable")) {
        return xa_air_r4jp_sub(
          al_tail(wl),
          mid,
          jid,
          blocks,
          bi,
          inst_tgts,
          tset,
          exits,
          al_put(traps, b, true),
          al_fx_sub(fuel, int64_t{1})
        );
      } else if (al_equal(top, "ret") ||
        al_equal(top, "tailcall") ||
        al_equal(top, "tailcall.ind") ||
        al_is_null(tm) ||
        al_truthy(xa_air_r4sp_has_swarm_p(xa_air_term_args(tm)))) {
        return al_list(nullptr, tset, exits, traps);
      } else {
        const auto tgs = xa_air_r2eq_targs(xa_air_term_args(tm), bi, nullptr);
        const auto hits_m = xa_air_r4jp_mem_i(tgs, mid);
        return xa_air_r4jp_sub(
          xa_rev_prepend(tgs, al_tail(wl)),
          mid,
          jid,
          blocks,
          bi,
          inst_tgts,
          al_put(tset, b, true),
          al_if(al_truthy(hits_m), [&]() { return al_put(exits, b, true); }, [&]() { return exits; }),
          traps,
          al_fx_sub(fuel, int64_t{1})
        );
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r4jp_mem_i(auto xs, int64_t v) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_head(xs) == v) {
    return true;
  } else {
    return xa_air_r4jp_mem_i(al_tail(xs), v);
  }
}

// local
[[nodiscard]] AlVal xa_air_r4jp_preds_ok(auto bids, int64_t jid, auto tset, auto preds_m) {
  if (al_is_null(bids)) {
    return true;
  } else if (al_truthy(xa_air_r4jp_ps_in(al_get(preds_m, al_head(bids)), jid, tset))) {
    return xa_air_r4jp_preds_ok(al_tail(bids), jid, tset, preds_m);
  } else {
    return nullptr;
  }
}

// local
[[nodiscard]] AlVal xa_air_r4jp_ps_in(auto ps, int64_t jid, auto tset) {
  if (al_is_null(ps)) {
    return true;
  } else if ((al_head(ps) == jid) || al_has(tset, al_head(ps))) {
    return xa_air_r4jp_ps_in(al_tail(ps), jid, tset);
  } else {
    return nullptr;
  }
}

// local
[[nodiscard]] AlVal xa_air_r4jp_uses_in_p(auto bids, std::vector<AlVal> blocks, auto v) {
  if (al_is_null(bids)) {
    return nullptr;
  } else {
    const auto blk = al_vec_ref(blocks, al_head(bids));
    const auto iv = xa_air_blk_insts(blk);
    const auto tm = xa_air_blk_term(blk);
    const auto u0 = xa_air_r4jp_iv_uses(iv, int64_t{0}, al_len(iv), v);
    const auto u1 = [&]() -> AlVal {
      if (al_truthy(u0)) {
        return true;
      } else if (al_is_null(tm)) {
        return nullptr;
      } else {
        return al_has(xa_air_r4_collect_vars_ops(xa_air_term_args(tm), AlMap{}), v);
      }
    }();
    if (al_truthy(u1)) {
      return true;
    } else {
      return xa_air_r4jp_uses_in_p(al_tail(bids), blocks, v);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r4jp_iv_uses(std::vector<AlVal> iv, int64_t i, int64_t n, auto v) {
  if (i >= n) {
    return nullptr;
  } else if (al_has(xa_air_r4_inst_vars(al_vec_ref(iv, i), AlMap{}), v)) {
    return true;
  } else {
    return xa_air_r4jp_iv_uses(iv, al_fx_add(i, int64_t{1}), n, v);
  }
}

// local
[[nodiscard]] AlVal xa_air_r4jp_uses_dom_by_m(std::vector<AlVal> blocks, int64_t b, int64_t nb, int64_t jid, int64_t mid, auto tset, auto idom, auto v) {
  if (b >= nb) {
    return true;
  } else if ((b == jid) ||
    al_has(tset, b) ||
    (!(al_truthy(xa_air_r4jp_uses_in_p(al_list(b), blocks, v))))) {
    return xa_air_r4jp_uses_dom_by_m(blocks, al_fx_add(b, int64_t{1}), nb, jid, mid, tset, idom, v);
  } else if (al_truthy(xa_air_r1_dom_p(mid, b, idom, nb))) {
    return xa_air_r4jp_uses_dom_by_m(blocks, al_fx_add(b, int64_t{1}), nb, jid, mid, tset, idom, v);
  } else {
    return nullptr;
  }
}

// local
[[nodiscard]] AlVal xa_air_r4jp_pick_param(auto fn, auto jps, std::vector<AlVal> blocks, int64_t nb, int64_t jid, int64_t mid, auto tset, auto tbids, auto trap_bids, auto idom, auto iv) {
  if (al_is_null(jps)) {
    return nullptr;
  } else {
    const auto p0 = al_head(jps);
    const auto p0nm = xa_air_v_param_name(p0);
    if (al_truthy(xa_air_r2u_facts_clean_p(fn, blocks, al_put(AlMap{}, p0nm, true))) &&
      (!(al_truthy(xa_air_r4jp_iv_uses(al_narrow<std::vector<AlVal>>(iv), int64_t{0}, int64_t{1}, p0nm)))) &&
      (!(al_truthy(xa_air_r4jp_uses_in_p(tbids, blocks, p0nm)))) &&
      (!(al_truthy(xa_air_r4jp_uses_in_p(trap_bids, blocks, p0nm)))) &&
      al_truthy(xa_air_r4jp_uses_outside_p(blocks, int64_t{0}, nb, jid, tset, p0nm)) &&
      al_truthy(xa_air_r4jp_uses_dom_by_m(blocks, int64_t{0}, nb, jid, mid, tset, idom, p0nm))) {
      return p0;
    } else {
      return xa_air_r4jp_pick_param(
        fn,
        al_tail(jps),
        blocks,
        nb,
        jid,
        mid,
        tset,
        tbids,
        trap_bids,
        idom,
        iv
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r4jp_no_param_in_tset(auto jps, auto tbids, std::vector<AlVal> blocks) {
  if (al_is_null(jps)) {
    return true;
  } else if (al_truthy(xa_air_r4jp_uses_in_p(tbids, blocks, xa_air_v_param_name(al_head(jps))))) {
    return nullptr;
  } else {
    return xa_air_r4jp_no_param_in_tset(al_tail(jps), tbids, blocks);
  }
}

// local
[[nodiscard]] AlVal xa_air_r4jp_find(auto fn, std::vector<AlVal> blocks, int64_t jid, int64_t nb, auto bi, auto preds_m, auto idom, auto inst_tgts) {
  if (jid >= nb) {
    return nullptr;
  } else {
    const auto jblk = al_vec_ref(blocks, jid);
    const auto iv = xa_air_blk_insts(jblk);
    const auto tm = xa_air_blk_term(jblk);
    const auto jps = xa_air_blk_params(jblk);
    const auto jat = xa_air_blk_attrs(jblk);
    if ((!(al_len(iv) == int64_t{1})) ||
      al_is_null(tm) ||
      (!(al_equal(al_str(xa_air_term_op(tm)), "br"))) ||
      (!al_is_null(xa_air_term_attrs(tm))) ||
      al_is_null(jps) ||
      (xa_list_len(jps) > int64_t{6}) ||
      al_truthy(xa_air_v_has_attr_p(jat, "handler")) ||
      al_truthy(xa_air_v_has_attr_p(jat, "loop-header")) ||
      al_has(inst_tgts, al_str(xa_air_blk_name(jblk)))) {
      return xa_air_r4jp_find(
        fn,
        blocks,
        al_fx_add(jid, int64_t{1}),
        nb,
        bi,
        preds_m,
        idom,
        inst_tgts
      );
    } else {
      const auto ci = al_at_c<0>(iv);
      const auto tas = xa_air_term_args(tm);
      if (!(al_equal(al_str(xa_air_inst_op(ci)), "l.eq") &&
        (xa_list_len(tas) >= int64_t{3}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, tas)), al_sym("blk-ref")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, tas)), al_sym("blk-ref")))) {
        return xa_air_r4jp_find(
          fn,
          blocks,
          al_fx_add(jid, int64_t{1}),
          nb,
          bi,
          preds_m,
          idom,
          inst_tgts
        );
      } else {
        const auto tid = al_get(bi, al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, tas))));
        const auto mid = al_get(bi, al_str(xa_air_v_op_arg1(al_nth(int64_t{2}, tas))));
        if (al_is_null(tid) ||
          al_is_null(mid) ||
          (tid == int64_t{0}) ||
          (mid == int64_t{0}) ||
          (tid == jid) ||
          (mid == jid) ||
          (tid == mid) ||
          al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, tid)), "loop-header")) ||
          al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, tid)), "handler")) ||
          al_has(inst_tgts, al_str(xa_air_blk_name(al_vec_ref(blocks, tid)))) ||
          al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, mid)), "loop-header")) ||
          al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, mid)), "handler")) ||
          al_has(inst_tgts, al_str(xa_air_blk_name(al_vec_ref(blocks, mid))))) {
          return xa_air_r4jp_find(
            fn,
            blocks,
            al_fx_add(jid, int64_t{1}),
            nb,
            bi,
            preds_m,
            idom,
            inst_tgts
          );
        } else {
          const auto sr = xa_air_r4jp_sub(
            al_list(tid),
            mid,
            jid,
            blocks,
            bi,
            inst_tgts,
            AlMap{},
            AlMap{},
            AlMap{},
            int64_t{14}
          );
          const auto tset = al_nth(int64_t{1}, sr);
          const auto tbids = al_map_keys(tset);
          const auto trap_bids = al_map_keys(al_nth(int64_t{3}, sr));
          const auto p0 = [&]() -> AlVal {
            if (al_truthy(al_nth(int64_t{0}, sr)) &&
              (xa_list_len(tbids) > int64_t{0}) &&
              (xa_list_len(tbids) <= int64_t{8}) &&
              al_equal(al_get(preds_m, tid), al_list(jid)) &&
              al_truthy(xa_air_r4jp_preds_ok(tbids, jid, tset, preds_m)) &&
              al_truthy(xa_air_r4jp_preds_ok(al_list(mid), jid, tset, preds_m)) &&
              al_truthy(xa_air_r4jp_no_param_in_tset(jps, tbids, blocks))) {
              return xa_air_r4jp_pick_param(fn, jps, blocks, nb, jid, mid, tset, tbids, trap_bids, idom, iv);
            } else {
              return nullptr;
            }
          }();
          if (!al_is_null(p0)) {
            return al_list(jid, tid, mid, p0, tset, al_nth(int64_t{2}, sr));
          } else {
            return xa_air_r4jp_find(
              fn,
              blocks,
              al_fx_add(jid, int64_t{1}),
              nb,
              bi,
              preds_m,
              idom,
              inst_tgts
            );
          }
        }
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r4jp_uses_outside_p(std::vector<AlVal> blocks, int64_t b, int64_t nb, int64_t jid, auto tset, auto v) {
  if (b >= nb) {
    return nullptr;
  } else if ((b == jid) || al_has(tset, b)) {
    return xa_air_r4jp_uses_outside_p(blocks, al_fx_add(b, int64_t{1}), nb, jid, tset, v);
  } else if (al_truthy(xa_air_r4jp_uses_in_p(al_list(b), blocks, v))) {
    return true;
  } else {
    return xa_air_r4jp_uses_outside_p(blocks, al_fx_add(b, int64_t{1}), nb, jid, tset, v);
  }
}

// local
[[nodiscard]] AlVal xa_air_r4jp_append_edge_arg(auto ops, auto tnm, auto arg, auto acc) {
  if (al_is_null(ops)) {
    return al_reverse(acc);
  } else {
    const auto a = al_head(ops);
    const auto tg = xa_air_v_op_tag(a);
    if (al_eq(tg, al_sym("blk-ref")) && al_equal(al_str(xa_air_v_op_arg1(a)), tnm)) {
      return xa_air_r4jp_append_edge_arg(
        al_tail(ops),
        tnm,
        arg,
        al_cons(al_list(al_sym("blk-ref"), tnm, xa_append_fast(xa_air_v_op_arg2(a), al_list(arg))), acc)
      );
    } else if (al_eq(tg, al_sym("sw-arm")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, a)), al_sym("blk-ref")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{2}, a))), tnm)) {
      return xa_air_r4jp_append_edge_arg(
        al_tail(ops),
        tnm,
        arg,
        al_cons(al_list(
          al_sym("sw-arm"),
          al_nth(int64_t{1}, a),
          al_list(
            al_sym("blk-ref"),
            tnm,
            xa_append_fast(xa_air_v_op_arg2(al_nth(int64_t{2}, a)), al_list(arg))
          )
        ), acc)
      );
    } else {
      return xa_air_r4jp_append_edge_arg(al_tail(ops), tnm, arg, al_cons(a, acc));
    }
  }
}

/// Push `p0` from `J` into BOTH `T` (`pt`) and `M` (`pm`), so `p0` has ZERO uses outside `J`!
// local
[[nodiscard]] AlVal xa_air_r4jp_apply(auto fn, std::vector<AlVal> blocks, int64_t nb, auto hit, int64_t seq) {
  const auto jid = al_nth(int64_t{0}, hit);
  const auto tid = al_nth(int64_t{1}, hit);
  const auto mid = al_nth(int64_t{2}, hit);
  const auto p0 = al_nth(int64_t{3}, hit);
  const auto tset = al_nth(int64_t{4}, hit);
  const auto exits = al_nth(int64_t{5}, hit);
  const auto p0nm = xa_air_v_param_name(p0);
  const auto p0ty = xa_air_v_param_type(p0);
  const auto tnm = al_str(xa_air_blk_name(al_vec_ref(blocks, tid)));
  const auto mnm = al_str(xa_air_blk_name(al_vec_ref(blocks, mid)));
  const auto vt = xa_air_fn_valtbl(fn);
  const auto pm = xa_air_opt_loop_fresh_blk("_r4jpm_", "", seq, vt, AlMap{});
  const auto pt = xa_air_opt_loop_fresh_blk("_r4jpt_", "", seq, vt, al_put(AlMap{}, pm, true));
  const auto sub_m = al_put(AlMap{}, p0nm, al_list(al_sym("var"), pm));
  return xa_air_opt_rebuild_fn(
    fn,
    xa_air_r4jp_rw_blks(
      blocks,
      int64_t{0},
      nb,
      jid,
      tid,
      mid,
      tnm,
      mnm,
      tset,
      exits,
      p0nm,
      pt,
      pm,
      p0ty,
      sub_m,
      nullptr
    )
  );
}

// local
[[nodiscard]] AlVal xa_air_r4jp_rw_blks(std::vector<AlVal> blocks, int64_t b, int64_t nb, int64_t jid, int64_t tid, int64_t mid, auto tnm, auto mnm, auto tset, auto exits, auto p0nm, auto pt, auto pm, auto p0ty, auto sub_m, auto acc) {
  if (b >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto tm = xa_air_blk_term(blk);
    if (b == jid) {
      const auto as1 = xa_air_r4jp_append_edge_arg(
        xa_air_term_args(tm),
        tnm,
        al_list(al_sym("var"), p0nm),
        nullptr
      );
      const auto as2 = xa_air_r4jp_append_edge_arg(as1, mnm, al_list(al_sym("var"), p0nm), nullptr);
      const auto tm1 = xa_air_mk_term(xa_air_term_op(tm), as2, xa_air_term_src(tm), xa_air_term_attrs(tm));
      return xa_air_r4jp_rw_blks(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        jid,
        tid,
        mid,
        tnm,
        mnm,
        tset,
        exits,
        p0nm,
        pt,
        pm,
        p0ty,
        sub_m,
        al_cons(xa_air_mk_blk(
          b,
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          xa_air_blk_insts(blk),
          tm1,
          xa_air_blk_attrs(blk)
        ), acc)
      );
    } else if ((b == tid) && al_has(exits, b)) {
      const auto ps1 = xa_append_fast(xa_air_blk_params(blk), al_list(al_list(pt, p0ty)));
      const auto tm1 = xa_air_mk_term(
        xa_air_term_op(tm),
        xa_air_r4jp_append_edge_arg(
          xa_air_term_args(tm),
          mnm,
          al_list(al_sym("var"), pt),
          nullptr
        ),
        xa_air_term_src(tm),
        xa_air_term_attrs(tm)
      );
      return xa_air_r4jp_rw_blks(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        jid,
        tid,
        mid,
        tnm,
        mnm,
        tset,
        exits,
        p0nm,
        pt,
        pm,
        p0ty,
        sub_m,
        al_cons(xa_air_mk_blk(
          b,
          xa_air_blk_name(blk),
          ps1,
          xa_air_blk_insts(blk),
          tm1,
          xa_air_blk_attrs(blk)
        ), acc)
      );
    } else if (b == tid) {
      const auto ps1 = xa_append_fast(xa_air_blk_params(blk), al_list(al_list(pt, p0ty)));
      return xa_air_r4jp_rw_blks(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        jid,
        tid,
        mid,
        tnm,
        mnm,
        tset,
        exits,
        p0nm,
        pt,
        pm,
        p0ty,
        sub_m,
        al_cons(xa_air_mk_blk(
          b,
          xa_air_blk_name(blk),
          ps1,
          xa_air_blk_insts(blk),
          tm,
          xa_air_blk_attrs(blk)
        ), acc)
      );
    } else if (al_has(exits, b)) {
      const auto tm1 = xa_air_mk_term(
        xa_air_term_op(tm),
        xa_air_r4jp_append_edge_arg(
          xa_air_term_args(tm),
          mnm,
          al_list(al_sym("var"), pt),
          nullptr
        ),
        xa_air_term_src(tm),
        xa_air_term_attrs(tm)
      );
      return xa_air_r4jp_rw_blks(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        jid,
        tid,
        mid,
        tnm,
        mnm,
        tset,
        exits,
        p0nm,
        pt,
        pm,
        p0ty,
        sub_m,
        al_cons(xa_air_mk_blk(
          b,
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          xa_air_blk_insts(blk),
          tm1,
          xa_air_blk_attrs(blk)
        ), acc)
      );
    } else if (al_has(tset, b)) {
      return xa_air_r4jp_rw_blks(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        jid,
        tid,
        mid,
        tnm,
        mnm,
        tset,
        exits,
        p0nm,
        pt,
        pm,
        p0ty,
        sub_m,
        al_cons(blk, acc)
      );
    } else if (b == mid) {
      const auto iv1 = xa_air_r2rl_sub_insts(xa_air_blk_insts(blk), sub_m);
      const auto tm1 = [&]() -> AlVal {
        if (al_is_null(tm)) {
          return nullptr;
        } else {
          return xa_air_mk_term(
            xa_air_term_op(tm),
            xa_air_opt_subst_ops(xa_air_term_args(tm), sub_m, nullptr),
            xa_air_term_src(tm),
            xa_air_term_attrs(tm)
          );
        }
      }();
      const auto ps1 = xa_append_fast(xa_air_blk_params(blk), al_list(al_list(pm, p0ty)));
      return xa_air_r4jp_rw_blks(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        jid,
        tid,
        mid,
        tnm,
        mnm,
        tset,
        exits,
        p0nm,
        pt,
        pm,
        p0ty,
        sub_m,
        al_cons(xa_air_mk_blk(b, xa_air_blk_name(blk), ps1, iv1, tm1, xa_air_blk_attrs(blk)), acc)
      );
    } else {
      const auto iv1 = xa_air_r2rl_sub_insts(xa_air_blk_insts(blk), sub_m);
      const auto tm1 = [&]() -> AlVal {
        if (al_is_null(tm)) {
          return nullptr;
        } else {
          return xa_air_mk_term(
            xa_air_term_op(tm),
            xa_air_opt_subst_ops(xa_air_term_args(tm), sub_m, nullptr),
            xa_air_term_src(tm),
            xa_air_term_attrs(tm)
          );
        }
      }();
      return xa_air_r4jp_rw_blks(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        jid,
        tid,
        mid,
        tnm,
        mnm,
        tset,
        exits,
        p0nm,
        pt,
        pm,
        p0ty,
        sub_m,
        al_cons(xa_air_mk_blk(
          b,
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          iv1,
          tm1,
          xa_air_blk_attrs(blk)
        ), acc)
      );
    }
  }
}

/// Multi-param correlated `l.eq` jump-threading: supports 0..6 params on `J` (generalizing `xa-air-opt-r2-jthread-fn`).
// local
[[nodiscard]] AlVal xa_air_r4jt_facts(int64_t b, std::vector<AlVal> blocks, auto idom, auto pred_cnt, auto def_m, auto inst_tgts, auto eq_m, auto ne_m, int64_t fuel) {
  if ((b <= int64_t{0}) || (fuel <= int64_t{0})) {
    return al_cons(eq_m, ne_m);
  } else {
    const auto p = al_if(al_is_vec(idom), [&]() { return al_vec_ref(idom, b); }, [&]() { return al_get(idom, b); });
    if (al_is_null(p) || (p < int64_t{0}) || (p == b)) {
      return al_cons(eq_m, ne_m);
    } else {
      const auto pblk = al_vec_ref(blocks, p);
      const auto ptm = xa_air_blk_term(pblk);
      const auto bnm = al_str(xa_air_blk_name(al_vec_ref(blocks, b)));
      const auto pc = al_get(pred_cnt, b);
      const auto single_p = ((!al_is_null(pc)) &&
        (pc == int64_t{1}) &&
        (!(al_has(inst_tgts, bnm))) &&
        (!al_is_null(ptm)) &&
        al_equal(al_str(xa_air_term_op(ptm)), "br"));
      const auto tas = al_if(al_truthy(single_p), [&]() { return xa_air_term_args(ptm); }, [&]() { return nullptr; });
      const auto t_nm = [&]() -> AlVal {
        if (al_truthy(single_p) &&
          (xa_list_len(tas) >= int64_t{3}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, tas)), al_sym("blk-ref"))) {
          return al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, tas)));
        } else {
          return "";
        }
      }();
      const auto f_nm = [&]() -> AlVal {
        if (al_truthy(single_p) &&
          (xa_list_len(tas) >= int64_t{3}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, tas)), al_sym("blk-ref"))) {
          return al_str(xa_air_v_op_arg1(al_nth(int64_t{2}, tas)));
        } else {
          return "";
        }
      }();
      const auto is_t = al_and(
        single_p,
        [&]() -> AlVal {
          return (al_equal(t_nm, bnm) && (!(al_equal(f_nm, bnm))));
        }
      );
      const auto is_f = al_and(
        single_p,
        [&]() -> AlVal {
          return (al_equal(f_nm, bnm) && (!(al_equal(t_nm, bnm))));
        }
      );
      const auto ci = [&]() -> AlVal {
        if ((al_truthy(is_t) || al_truthy(is_f)) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, tas)), al_sym("var"))) {
          return al_get(def_m, xa_air_v_op_arg1(al_nth(int64_t{0}, tas)));
        } else {
          return nullptr;
        }
      }();
      const auto cop = al_if(al_is_null(ci), [&]() { return ""; }, [&]() { return al_str(xa_air_inst_op(ci)); });
      const auto cas = al_if(al_is_null(ci), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(ci); });
      const auto ceq = al_and(
        (al_equal(cop, "l.eq") || al_equal(cop, "l.ne")),
        [&]() -> AlVal {
          return al_and(
            (xa_list_len(cas) == int64_t{2}),
            [&]() -> AlVal {
              return al_and(
                al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, cas)), al_sym("var")),
                [&]() -> AlVal {
                  return al_and(
                    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, cas)), al_sym("imm-i")),
                    [&]() -> AlVal {
                      return xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, cas)));
                    }
                  );
                }
              );
            }
          );
        }
      );
      const auto vn = al_if(al_truthy(ceq), [&]() { return xa_air_v_op_arg1(al_nth(int64_t{0}, cas)); }, [&]() { return nullptr; });
      const auto kv = al_if(al_truthy(ceq), [&]() { return xa_air_v_op_arg1(al_nth(int64_t{1}, cas)); }, [&]() { return int64_t{0}; });
      const auto holds_eq = al_and(
        ceq,
        [&]() -> AlVal {
          return al_or(
            al_and(is_t, [&]() -> AlVal { return al_equal(cop, "l.eq"); }),
            [&]() -> AlVal {
              return al_and(is_f, [&]() -> AlVal { return al_equal(cop, "l.ne"); });
            }
          );
        }
      );
      const auto holds_ne = al_and(
        ceq,
        [&]() -> AlVal {
          return al_or(
            al_and(is_f, [&]() -> AlVal { return al_equal(cop, "l.eq"); }),
            [&]() -> AlVal {
              return al_and(is_t, [&]() -> AlVal { return al_equal(cop, "l.ne"); });
            }
          );
        }
      );
      const auto em1 = al_if((al_truthy(holds_eq) && (!(al_has(eq_m, vn)))), [&]() { return al_put(eq_m, vn, kv); }, [&]() { return eq_m; });
      const auto nm1 = al_if(al_truthy(holds_ne), [&]() { return al_put(ne_m, al_cat(vn, al_cat(":", al_str(kv))), true); }, [&]() { return ne_m; });
      return xa_air_r4jt_facts(
        p,
        blocks,
        idom,
        pred_cnt,
        def_m,
        inst_tgts,
        em1,
        nm1,
        al_fx_sub(fuel, int64_t{1})
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r4jt_pnames(auto ps, auto acc) {
  if (al_is_null(ps)) {
    return acc;
  } else {
    return xa_air_r4jt_pnames(al_tail(ps), al_put(acc, xa_air_v_param_name(al_head(ps)), true));
  }
}

// local
[[nodiscard]] AlVal xa_air_r4jt_no_esc(std::vector<AlVal> blocks, int64_t b, int64_t nb, int64_t jid, auto dset) {
  if (b >= nb) {
    return true;
  } else if (b == jid) {
    return xa_air_r4jt_no_esc(blocks, al_fx_add(b, int64_t{1}), nb, jid, dset);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto tm = xa_air_blk_term(blk);
    const auto us = xa_air_r4jt_blk_vars(
      iv,
      int64_t{0},
      al_len(iv),
      al_if(al_is_null(tm), [&]() { return AlMap{}; }, [&]() { return xa_air_r4_collect_vars_ops(xa_air_term_args(tm), AlMap{}); })
    );
    if (al_truthy(xa_air_r4jt_overlap_p(al_map_keys(dset), us))) {
      return nullptr;
    } else {
      return xa_air_r4jt_no_esc(blocks, al_fx_add(b, int64_t{1}), nb, jid, dset);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r4jt_blk_vars(std::vector<AlVal> iv, int64_t i, int64_t n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    return xa_air_r4jt_blk_vars(
      iv,
      al_fx_add(i, int64_t{1}),
      n,
      xa_air_r4_inst_vars(al_vec_ref(iv, i), acc)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r4jt_overlap_p(auto ks, auto m) {
  if (al_is_null(ks)) {
    return nullptr;
  } else if (al_has(m, al_head(ks))) {
    return true;
  } else {
    return xa_air_r4jt_overlap_p(al_tail(ks), m);
  }
}

// local
[[nodiscard]] AlVal xa_air_r4jt_match_join(auto fn, auto jblk, int64_t jid, std::vector<AlVal> blocks, int64_t nb, auto inst_tgts) {
  const auto iv = xa_air_blk_insts(jblk);
  const auto tm = xa_air_blk_term(jblk);
  const auto jat = xa_air_blk_attrs(jblk);
  const auto jps = xa_air_blk_params(jblk);
  if ((!(al_len(iv) == int64_t{1})) ||
    al_is_null(tm) ||
    (!(al_equal(al_str(xa_air_term_op(tm)), "br"))) ||
    (!al_is_null(xa_air_term_attrs(tm))) ||
    al_has(inst_tgts, al_str(xa_air_blk_name(jblk))) ||
    al_truthy(xa_air_v_has_attr_p(jat, "handler")) ||
    al_truthy(xa_air_v_has_attr_p(jat, "loop-header")) ||
    (xa_list_len(jps) > int64_t{6})) {
    return nullptr;
  } else {
    const auto ci = al_at_c<0>(iv);
    const auto cd = xa_air_r4_one_dst(ci);
    const auto cas = xa_air_inst_args(ci);
    const auto tas = xa_air_term_args(tm);
    const auto esc_d = al_if(al_is_null(cd), [&]() { return AlMap{}; }, [&]() { return al_put(xa_air_r4jt_pnames(jps, AlMap{}), cd, true); });
    if ((!al_is_null(cd)) &&
      al_is_null(xa_air_inst_facts(ci)) &&
      al_equal(al_str(xa_air_inst_op(ci)), "l.eq") &&
      (xa_list_len(cas) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, cas)), al_sym("var")) &&
      (!(al_has(esc_d, xa_air_v_op_arg1(al_nth(int64_t{0}, cas))))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, cas)), al_sym("imm-i")) &&
      al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, cas)))) &&
      (xa_list_len(tas) >= int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, tas)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, tas)), cd) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, tas)), al_sym("blk-ref")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, tas)), al_sym("blk-ref")) &&
      (!(al_has(xa_air_r4_collect_vars_ops(xa_air_v_op_arg2(al_nth(int64_t{1}, tas)), AlMap{}), cd))) &&
      (!(al_has(xa_air_r4_collect_vars_ops(xa_air_v_op_arg2(al_nth(int64_t{2}, tas)), AlMap{}), cd))) &&
      al_truthy(xa_air_r4jt_no_esc(blocks, int64_t{0}, nb, jid, esc_d)) &&
      al_truthy(xa_air_r2u_facts_clean_p(fn, blocks, esc_d))) {
      return al_list(
        xa_air_v_op_arg1(al_nth(int64_t{0}, cas)),
        xa_air_v_op_arg1(al_nth(int64_t{1}, cas)),
        al_nth(int64_t{1}, tas),
        al_nth(int64_t{2}, tas),
        jps
      );
    } else {
      return nullptr;
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r4jt_scan(auto fn, std::vector<AlVal> blocks, int64_t b, int64_t nb, auto bi, auto idom, auto pred_cnt, auto def_m, auto inst_tgts, auto acc, auto chg) {
  if (b >= nb) {
    return al_cons(al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return blocks; }), chg);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto tm = xa_air_blk_term(blk);
    if (al_is_null(tm) ||
      (!(al_equal(al_str(xa_air_term_op(tm)), "jump"))) ||
      (!al_is_null(xa_air_term_attrs(tm)))) {
      return xa_air_r4jt_scan(
        fn,
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        bi,
        idom,
        pred_cnt,
        def_m,
        inst_tgts,
        al_cons(blk, acc),
        chg
      );
    } else {
      const auto bref = al_head(xa_air_term_args(tm));
      const auto jid = al_get(bi, al_str(xa_air_v_op_arg1(bref)));
      const auto mj = al_if(((!al_is_null(jid)) && (!(jid == b))), [&]() { return xa_air_r4jt_match_join(fn, al_vec_ref(blocks, jid), jid, blocks, nb, inst_tgts); }, [&]() { return nullptr; });
      if (al_is_null(mj)) {
        return xa_air_r4jt_scan(
          fn,
          blocks,
          al_fx_add(b, int64_t{1}),
          nb,
          bi,
          idom,
          pred_cnt,
          def_m,
          inst_tgts,
          al_cons(blk, acc),
          chg
        );
      } else {
        const auto fs = xa_air_r4jt_facts(
          b,
          blocks,
          idom,
          pred_cnt,
          def_m,
          inst_tgts,
          AlMap{},
          AlMap{},
          int64_t{28}
        );
        const auto eq_v = al_get(al_head(fs), al_nth(int64_t{0}, mj));
        const auto is_t = ((!al_is_null(eq_v)) && al_equal(eq_v, al_nth(int64_t{1}, mj)));
        const auto is_f = (((!al_is_null(eq_v)) && (!(al_equal(eq_v, al_nth(int64_t{1}, mj))))) ||
          al_has(al_tail(fs), al_cat(al_nth(int64_t{0}, mj), al_cat(":", al_str(al_nth(int64_t{1}, mj))))));
        const auto raw_ref = al_if(al_truthy(is_t), [&]() { return al_nth(int64_t{2}, mj); }, [&]() { return al_nth(int64_t{3}, mj); });
        const auto tid = al_get(bi, al_str(xa_air_v_op_arg1(raw_ref)));
        const auto t_ok = ((!al_is_null(tid)) &&
          (!(al_has(inst_tgts, al_str(xa_air_v_op_arg1(raw_ref))))) &&
          (!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, tid)), "handler")))) &&
          (!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, tid)), "loop-header")))));
        if ((!(al_truthy(is_t) || al_truthy(is_f))) || (!al_truthy(t_ok))) {
          return xa_air_r4jt_scan(
            fn,
            blocks,
            al_fx_add(b, int64_t{1}),
            nb,
            bi,
            idom,
            pred_cnt,
            def_m,
            inst_tgts,
            al_cons(blk, acc),
            chg
          );
        } else {
          const auto pmap = xa_air_r2j_bind_params(al_nth(int64_t{4}, mj), xa_air_v_op_arg2(bref), AlMap{});
          const auto new_ref = al_head(xa_air_opt_subst_ops(al_list(raw_ref), pmap, nullptr));
          const auto nbk = xa_air_mk_blk(
            b,
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            xa_air_blk_insts(blk),
            xa_air_mk_term("jump", al_list(new_ref), xa_air_term_src(tm), nullptr),
            xa_air_blk_attrs(blk)
          );
          return xa_air_r4jt_scan(
            fn,
            blocks,
            al_fx_add(b, int64_t{1}),
            nb,
            bi,
            idom,
            pred_cnt,
            def_m,
            inst_tgts,
            al_cons(nbk, acc),
            true
          );
        }
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r4jt_rounds(auto fn, int64_t rem) {
  if (rem <= int64_t{0}) {
    return fn;
  } else {
    const auto blks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blks);
    if (nb < int64_t{4}) {
      return fn;
    } else {
      const auto bi = xa_air_fn_blkidx(fn);
      const auto pri = xa_air_opt_blks_pri(blks, bi);
      const auto rpo = al_nth(int64_t{1}, pri);
      const auto idom = al_nth(int64_t{2}, pri);
      if (!(xa_list_len(rpo) == nb)) {
        return fn;
      } else {
        const auto pc = xa_air_opt_l_dp_pred_counts(blks, int64_t{0}, nb, bi, AlMap{});
        const auto def_m = al_nth(int64_t{0}, xa_air_r1_scan_blks(blks, int64_t{0}, nb, AlMap{}, AlMap{}, AlMap{}, AlMap{}));
        const auto it = xa_air_dbp_inst_tgts_blks(blks, int64_t{0}, nb, AlMap{});
        const auto r = xa_air_r4jt_scan(fn, blks, int64_t{0}, nb, bi, idom, pc, def_m, it, nullptr, nullptr);
        if (!al_truthy(al_tail(r))) {
          return fn;
        } else {
          return xa_air_r4jt_rounds(
            xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn, al_head(r))),
            al_fx_sub(rem, int64_t{1})
          );
        }
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r4jp_rounds(auto fn, int64_t seq, int64_t rem) {
  if (rem <= int64_t{0}) {
    return fn;
  } else {
    const auto blks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blks);
    if (nb < int64_t{4}) {
      return fn;
    } else {
      const auto bi = xa_air_fn_blkidx(fn);
      const auto pri = xa_air_opt_blks_pri(blks, bi);
      const auto preds_m = al_nth(int64_t{0}, pri);
      const auto rpo = al_nth(int64_t{1}, pri);
      const auto idom = al_nth(int64_t{2}, pri);
      if (!(xa_list_len(rpo) == nb)) {
        return fn;
      } else {
        const auto it = xa_air_dbp_inst_tgts_blks(blks, int64_t{0}, nb, AlMap{});
        const auto hit = xa_air_r4jp_find(fn, blks, int64_t{0}, nb, bi, preds_m, idom, it);
        if (al_is_null(hit)) {
          return fn;
        } else {
          const auto f1 = xa_air_r4jp_apply(fn, blks, nb, hit, seq);
          return xa_air_r4jp_rounds(
            xa_air_r4jt_rounds(f1, int64_t{8}),
            al_fx_add(seq, int64_t{1}),
            al_fx_sub(rem, int64_t{1})
          );
        }
      }
    }
  }
}

/// Split a 1-inst `(l.eq x K)` + `br c T F` block `J(p0)` when EVERY predecessor `P` of `J` is `(jump (J arg))`
/// with dominating `r4jt-facts` resolving `x == K` or `x != K`, `T` & `F` each have sole pred `J` with 0 params, and
/// every use of `p0` lies in a block strictly dominated by `T` or `F` (eliminates duplicate `cons`/nil tag checks!).
// local
[[nodiscard]] AlVal xa_air_r4sb_preds_resolved(auto ps, auto v, int64_t k, auto jnm, std::vector<AlVal> blocks, auto idom, auto pc, auto def_m, auto it, auto acc) {
  if (al_is_null(ps)) {
    return al_cons(true, acc);
  } else {
    const auto p = al_head(ps);
    const auto pblk = al_vec_ref(blocks, p);
    const auto ptm = xa_air_blk_term(pblk);
    if (al_is_null(ptm) ||
      (!(al_equal(al_str(xa_air_term_op(ptm)), "jump"))) ||
      (!al_is_null(xa_air_term_attrs(ptm)))) {
      return al_cons(nullptr, acc);
    } else {
      const auto bref = al_head(xa_air_term_args(ptm));
      const auto fs = al_if(al_equal(al_str(xa_air_v_op_arg1(bref)), jnm), [&]() { return xa_air_r4jt_facts(p, blocks, idom, pc, def_m, it, AlMap{}, AlMap{}, int64_t{24}); }, [&]() { return nullptr; });
      const auto eq_v = al_if(al_is_null(fs), [&]() { return nullptr; }, [&]() { return al_get(al_head(fs), v); });
      const auto is_t = ((!al_is_null(eq_v)) && al_equal(eq_v, k));
      const auto is_f = ((!al_is_null(fs)) &&
        (((!al_is_null(eq_v)) && (!(al_equal(eq_v, k)))) ||
          al_has(al_tail(fs), al_cat(v, al_cat(":", al_str(k))))));
      if (al_truthy(is_t) || al_truthy(is_f)) {
        return xa_air_r4sb_preds_resolved(
          al_tail(ps),
          v,
          k,
          jnm,
          blocks,
          idom,
          pc,
          def_m,
          it,
          al_put(acc, p, al_cons(is_t, xa_air_v_op_arg2(bref)))
        );
      } else {
        return al_cons(nullptr, acc);
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r4sb_uses_split_ok(std::vector<AlVal> blocks, int64_t b, int64_t nb, int64_t jid, int64_t tid, int64_t fid, auto idom, auto p0nm) {
  if (b >= nb) {
    return true;
  } else if ((b == jid) || (!(al_truthy(xa_air_r4jp_uses_in_p(al_list(b), blocks, p0nm))))) {
    return xa_air_r4sb_uses_split_ok(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      jid,
      tid,
      fid,
      idom,
      p0nm
    );
  } else if (al_truthy(xa_air_r1_dom_p(tid, b, idom, nb)) ||
    al_truthy(xa_air_r1_dom_p(fid, b, idom, nb))) {
    return xa_air_r4sb_uses_split_ok(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      jid,
      tid,
      fid,
      idom,
      p0nm
    );
  } else {
    return nullptr;
  }
}

// local
[[nodiscard]] AlVal xa_air_r4sb_preds_ok(auto ps, int64_t jid, int64_t tid, int64_t fid, auto idom, int64_t nb) {
  if (al_is_null(ps)) {
    return true;
  } else if ((al_head(ps) == jid) ||
    al_truthy(xa_air_r1_dom_p(tid, al_head(ps), idom, nb)) ||
    al_truthy(xa_air_r1_dom_p(fid, al_head(ps), idom, nb))) {
    return nullptr;
  } else {
    return xa_air_r4sb_preds_ok(al_tail(ps), jid, tid, fid, idom, nb);
  }
}

// local
[[nodiscard]] AlVal xa_air_r4sb_find(auto fn, std::vector<AlVal> blocks, int64_t jid, int64_t nb, auto bi, auto preds_m, auto pc, auto idom, auto def_m, auto it) {
  if (jid >= nb) {
    return nullptr;
  } else {
    const auto jblk = al_vec_ref(blocks, jid);
    const auto iv = xa_air_blk_insts(jblk);
    const auto tm = xa_air_blk_term(jblk);
    const auto jps = xa_air_blk_params(jblk);
    const auto jat = xa_air_blk_attrs(jblk);
    const auto jnm = al_str(xa_air_blk_name(jblk));
    const auto ps = al_get(preds_m, jid);
    if ((!(al_len(iv) == int64_t{1})) ||
      al_is_null(tm) ||
      (!(al_equal(al_str(xa_air_term_op(tm)), "br"))) ||
      (!al_is_null(xa_air_term_attrs(tm))) ||
      (!(xa_list_len(jps) == int64_t{1})) ||
      al_is_null(ps) ||
      al_truthy(xa_air_v_has_attr_p(jat, "handler")) ||
      al_truthy(xa_air_v_has_attr_p(jat, "loop-header")) ||
      al_has(it, jnm)) {
      return xa_air_r4sb_find(
        fn,
        blocks,
        al_fx_add(jid, int64_t{1}),
        nb,
        bi,
        preds_m,
        pc,
        idom,
        def_m,
        it
      );
    } else {
      const auto ci = al_at_c<0>(iv);
      const auto cd = xa_air_r4_one_dst(ci);
      const auto cas = xa_air_inst_args(ci);
      const auto tas = xa_air_term_args(tm);
      const auto p0 = al_head(jps);
      const auto p0nm = xa_air_v_param_name(p0);
      if (!((!al_is_null(cd)) &&
        al_is_null(xa_air_inst_facts(ci)) &&
        al_equal(al_str(xa_air_inst_op(ci)), "l.eq") &&
        (xa_list_len(cas) == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, cas)), al_sym("var")) &&
        (!(al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, cas)), p0nm))) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, cas)), al_sym("imm-i")) &&
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, cas)))) &&
        (xa_list_len(tas) >= int64_t{3}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, tas)), al_sym("var")) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, tas)), cd) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, tas)), al_sym("blk-ref")) &&
        al_is_null(xa_air_v_op_arg2(al_nth(int64_t{1}, tas))) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, tas)), al_sym("blk-ref")) &&
        al_is_null(xa_air_v_op_arg2(al_nth(int64_t{2}, tas))))) {
        return xa_air_r4sb_find(
          fn,
          blocks,
          al_fx_add(jid, int64_t{1}),
          nb,
          bi,
          preds_m,
          pc,
          idom,
          def_m,
          it
        );
      } else {
        const auto tid = al_get(bi, al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, tas))));
        const auto fid = al_get(bi, al_str(xa_air_v_op_arg1(al_nth(int64_t{2}, tas))));
        if (al_is_null(tid) ||
          al_is_null(fid) ||
          (tid == fid) ||
          (tid == jid) ||
          (fid == jid) ||
          (!(al_equal(al_get(pc, tid), int64_t{1}))) ||
          (!(al_equal(al_get(pc, fid), int64_t{1}))) ||
          al_has(it, al_str(xa_air_blk_name(al_vec_ref(blocks, tid)))) ||
          al_has(it, al_str(xa_air_blk_name(al_vec_ref(blocks, fid)))) ||
          al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, tid)), "handler")) ||
          al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, fid)), "handler")) ||
          al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, tid)), "loop-header")) ||
          al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, fid)), "loop-header")) ||
          al_is_pair(xa_air_blk_params(al_vec_ref(blocks, tid))) ||
          al_is_pair(xa_air_blk_params(al_vec_ref(blocks, fid))) ||
          (!(al_truthy(xa_air_r4sb_preds_ok(ps, jid, tid, fid, idom, nb)))) ||
          (!(al_truthy(xa_air_r4jt_no_esc(blocks, int64_t{0}, nb, jid, al_put(AlMap{}, cd, true))))) ||
          (!(al_truthy(xa_air_r2u_facts_clean_p(fn, blocks, al_put(al_put(AlMap{}, p0nm, true), cd, true))))) ||
          (!(al_truthy(xa_air_r4sb_uses_split_ok(blocks, int64_t{0}, nb, jid, tid, fid, idom, p0nm))))) {
          return xa_air_r4sb_find(
            fn,
            blocks,
            al_fx_add(jid, int64_t{1}),
            nb,
            bi,
            preds_m,
            pc,
            idom,
            def_m,
            it
          );
        } else {
          const auto pr = xa_air_r4sb_preds_resolved(
            ps,
            xa_air_v_op_arg1(al_nth(int64_t{0}, cas)),
            xa_air_v_op_arg1(al_nth(int64_t{1}, cas)),
            jnm,
            blocks,
            idom,
            pc,
            def_m,
            it,
            AlMap{}
          );
          if (al_truthy(al_head(pr))) {
            return al_list(jid, tid, fid, p0, al_tail(pr));
          } else {
            return xa_air_r4sb_find(
              fn,
              blocks,
              al_fx_add(jid, int64_t{1}),
              nb,
              bi,
              preds_m,
              pc,
              idom,
              def_m,
              it
            );
          }
        }
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r4sb_rw_blks(std::vector<AlVal> blocks, int64_t b, int64_t nb, int64_t tid, int64_t fid, auto tnm, auto fnm, auto idom, auto p0nm, auto pt, auto pf, auto p0ty, auto pmap, auto acc) {
  if (b >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto tm = xa_air_blk_term(blk);
    if (al_has(pmap, b)) {
      const auto ent = al_get(pmap, b);
      const auto tn = al_if(al_truthy(al_head(ent)), [&]() { return tnm; }, [&]() { return fnm; });
      const auto tm1 = xa_air_mk_term(
        "jump",
        al_list(al_list(al_sym("blk-ref"), tn, al_tail(ent))),
        xa_air_term_src(tm),
        nullptr
      );
      return xa_air_r4sb_rw_blks(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        tid,
        fid,
        tnm,
        fnm,
        idom,
        p0nm,
        pt,
        pf,
        p0ty,
        pmap,
        al_cons(xa_air_mk_blk(
          b,
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          xa_air_blk_insts(blk),
          tm1,
          xa_air_blk_attrs(blk)
        ), acc)
      );
    } else if (al_truthy(xa_air_r1_dom_p(tid, b, idom, nb)) ||
      al_truthy(xa_air_r1_dom_p(fid, b, idom, nb))) {
      const auto is_t = xa_air_r1_dom_p(tid, b, idom, nb);
      const auto sm = al_put(AlMap{}, p0nm, al_list(
        al_sym("var"),
        al_if(al_truthy(is_t), [&]() { return pt; }, [&]() { return pf; })
      ));
      const auto ps1 = [&]() -> AlVal {
        if (b == tid) {
          return al_list(al_list(pt, p0ty));
        } else if (b == fid) {
          return al_list(al_list(pf, p0ty));
        } else {
          return xa_air_blk_params(blk);
        }
      }();
      const auto iv1 = xa_air_r2rl_sub_insts(xa_air_blk_insts(blk), sm);
      const auto tm1 = [&]() -> AlVal {
        if (al_is_null(tm)) {
          return nullptr;
        } else {
          return xa_air_mk_term(
            xa_air_term_op(tm),
            xa_air_opt_subst_ops(xa_air_term_args(tm), sm, nullptr),
            xa_air_term_src(tm),
            xa_air_term_attrs(tm)
          );
        }
      }();
      return xa_air_r4sb_rw_blks(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        tid,
        fid,
        tnm,
        fnm,
        idom,
        p0nm,
        pt,
        pf,
        p0ty,
        pmap,
        al_cons(xa_air_mk_blk(b, xa_air_blk_name(blk), ps1, iv1, tm1, xa_air_blk_attrs(blk)), acc)
      );
    } else {
      return xa_air_r4sb_rw_blks(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        tid,
        fid,
        tnm,
        fnm,
        idom,
        p0nm,
        pt,
        pf,
        p0ty,
        pmap,
        al_cons(blk, acc)
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r4sb_rounds(auto fn, int64_t seq, int64_t rem) {
  if (rem <= int64_t{0}) {
    return fn;
  } else {
    const auto blks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blks);
    if (nb < int64_t{4}) {
      return fn;
    } else {
      const auto bi = xa_air_fn_blkidx(fn);
      const auto vt = xa_air_fn_valtbl(fn);
      const auto pri = xa_air_opt_blks_pri(blks, bi);
      const auto preds_m = al_nth(int64_t{0}, pri);
      const auto rpo = al_nth(int64_t{1}, pri);
      const auto idom = al_nth(int64_t{2}, pri);
      if (!(xa_list_len(rpo) == nb)) {
        return fn;
      } else {
        const auto pc = xa_air_opt_l_dp_pred_counts(blks, int64_t{0}, nb, bi, AlMap{});
        const auto def_m = al_nth(int64_t{0}, xa_air_r1_scan_blks(blks, int64_t{0}, nb, AlMap{}, AlMap{}, AlMap{}, AlMap{}));
        const auto it = xa_air_dbp_inst_tgts_blks(blks, int64_t{0}, nb, AlMap{});
        const auto hit = xa_air_r4sb_find(fn, blks, int64_t{0}, nb, bi, preds_m, pc, idom, def_m, it);
        if (al_is_null(hit)) {
          return fn;
        } else {
          const auto tid = al_nth(int64_t{1}, hit);
          const auto fid = al_nth(int64_t{2}, hit);
          const auto p0 = al_nth(int64_t{3}, hit);
          const auto p0nm = xa_air_v_param_name(p0);
          const auto p0ty = xa_air_v_param_type(p0);
          const auto tnm = al_str(xa_air_blk_name(al_vec_ref(blks, tid)));
          const auto fnm = al_str(xa_air_blk_name(al_vec_ref(blks, fid)));
          const auto pt = xa_air_opt_loop_fresh_blk("_r4sbt_", "", seq, vt, AlMap{});
          const auto pf = xa_air_opt_loop_fresh_blk("_r4sbf_", "", seq, vt, al_put(AlMap{}, pt, true));
          const auto b1 = xa_air_r4sb_rw_blks(
            blks,
            int64_t{0},
            nb,
            tid,
            fid,
            tnm,
            fnm,
            idom,
            p0nm,
            pt,
            pf,
            p0ty,
            al_nth(int64_t{4}, hit),
            nullptr
          );
          return xa_air_r4sb_rounds(
            xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn, b1)),
            al_fx_add(seq, int64_t{1}),
            al_fx_sub(rem, int64_t{1})
          );
        }
      }
    }
  }
}

[[nodiscard]] AlVal xa_air_opt_r4_push_jparam_fn(auto fn) {
  if (!al_truthy(xa_air_opt_loop_enabled_p(fn))) {
    return fn;
  } else {
    const auto f1 = xa_air_r4jp_rounds(fn, int64_t{0}, int64_t{32});
    const auto f1b = al_if(al_eq(f1, fn), [&]() { return fn; }, [&]() { return xa_air_opt_l_fn_core(xa_air_opt_l_cfg_dce(xa_air_r4jt_rounds(f1, int64_t{8}))); });
    const auto f2 = al_if(al_eq(f1b, fn), [&]() { return fn; }, [&]() { return xa_air_r4sb_rounds(f1b, int64_t{0}, int64_t{12}); });
    if (al_eq(f2, fn)) {
      return fn;
    } else {
      return xa_air_opt_l_fn_core(xa_air_opt_l_cfg_dce(f2));
    }
  }
}

/// Collect reachable subgraph from `base-id`, verifying <= 36 blocks, <= 110 insts, zero user calls,
/// no reach back to `0` or `rec-id`, no handlers, no `inst-tgts`, and matching `nrets` on every `ret`.
// local
[[nodiscard]] AlVal xa_air_r4ml_scan_base(auto wl, int64_t rec_id, int64_t nrets, std::vector<AlVal> blocks, auto bi, auto inst_tgts, auto bset, int64_t icnt) {
  if (al_is_null(wl)) {
    return al_list(true, bset);
  } else {
    const auto b = al_head(wl);
    if ((b == int64_t{0}) || (b == rec_id)) {
      return al_list(nullptr, bset);
    } else if (al_has(bset, b)) {
      return xa_air_r4ml_scan_base(al_tail(wl), rec_id, nrets, blocks, bi, inst_tgts, bset, icnt);
    } else if (al_len(bset) >= int64_t{36}) {
      return al_list(nullptr, bset);
    } else {
      const auto blk = al_vec_ref(blocks, b);
      const auto iv = xa_air_blk_insts(blk);
      const auto tm = xa_air_blk_term(blk);
      const auto ic1 = al_fx_add(icnt, al_len(iv));
      const auto top = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
      if ((ic1 > int64_t{110}) ||
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")) ||
        al_has(inst_tgts, al_str(xa_air_blk_name(blk))) ||
        (!(al_truthy(xa_air_r4ml_insts_ok(iv, int64_t{0}, al_len(iv))))) ||
        al_is_null(tm) ||
        al_equal(top, "tailcall") ||
        al_equal(top, "tailcall.ind") ||
        al_truthy(xa_air_r4sp_has_swarm_p(xa_air_term_args(tm))) ||
        (al_equal(top, "ret") && (!(xa_list_len(xa_air_term_args(tm)) == nrets)))) {
        return al_list(nullptr, bset);
      } else {
        const auto tgs = xa_air_r2eq_targs(xa_air_term_args(tm), bi, nullptr);
        return xa_air_r4ml_scan_base(
          xa_rev_prepend(tgs, al_tail(wl)),
          rec_id,
          nrets,
          blocks,
          bi,
          inst_tgts,
          al_put(bset, b, true),
          ic1
        );
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r4ml_insts_ok(std::vector<AlVal> iv, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else {
    const auto op = al_str(xa_air_inst_op(al_vec_ref(iv, i)));
    if (al_equal(op, "call") || al_equal(op, "call.u") || al_equal(op, "call.ind")) {
      return nullptr;
    } else {
      return xa_air_r4ml_insts_ok(iv, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// Match entry block `b0`: `(= (vb i64) (l.val.bits p_k))` + `(= (c b1) (l.eq vb (i K)))` + `(br c base rec)` (or vice versa).
// local
[[nodiscard]] AlVal xa_air_r4ml_match_entry(auto fn, std::vector<AlVal> blocks, auto bi, auto inst_tgts) {
  const auto b0 = al_at_c<0>(blocks);
  const auto iv = xa_air_blk_insts(b0);
  const auto tm = xa_air_blk_term(b0);
  const auto ps = xa_air_blk_params(b0);
  const auto nrets = xa_list_len(xa_air_fn_rets(fn));
  if ((!(al_len(iv) == int64_t{2})) ||
    al_is_null(tm) ||
    (!(al_equal(al_str(xa_air_term_op(tm)), "br"))) ||
    (!al_is_null(xa_air_term_attrs(tm))) ||
    (nrets < int64_t{2})) {
    return nullptr;
  } else {
    const auto i0 = al_at_c<0>(iv);
    const auto i1 = al_at_c<1>(iv);
    const auto tas = xa_air_term_args(tm);
    const auto d0 = xa_air_r4_one_dst(i0);
    const auto d1 = xa_air_r4_one_dst(i1);
    if ((!al_is_null(d0)) &&
      (!al_is_null(d1)) &&
      al_is_null(xa_air_inst_facts(i0)) &&
      al_is_null(xa_air_inst_facts(i1)) &&
      al_equal(al_str(xa_air_inst_op(i0)), "l.val.bits") &&
      al_equal(al_str(xa_air_inst_op(i1)), "l.eq") &&
      (xa_list_len(xa_air_inst_args(i0)) == int64_t{1}) &&
      al_eq(xa_air_v_op_tag(al_head(xa_air_inst_args(i0))), al_sym("var")) &&
      (xa_list_len(xa_air_inst_args(i1)) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, xa_air_inst_args(i1))), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, xa_air_inst_args(i1))), d0) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, xa_air_inst_args(i1))), al_sym("imm-i")) &&
      al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, xa_air_inst_args(i1))))) &&
      (xa_list_len(tas) >= int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, tas)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, tas)), d1) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, tas)), al_sym("blk-ref")) &&
      al_is_null(xa_air_v_op_arg2(al_nth(int64_t{1}, tas))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, tas)), al_sym("blk-ref")) &&
      al_is_null(xa_air_v_op_arg2(al_nth(int64_t{2}, tas)))) {
      const auto pnm = xa_air_v_op_arg1(al_head(xa_air_inst_args(i0)));
      const auto pidx = xa_air_r4sp_find_iv_pos(ps, pnm, int64_t{0});
      const auto kval = xa_air_v_op_arg1(al_nth(int64_t{1}, xa_air_inst_args(i1)));
      const auto tid = al_get(bi, al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, tas))));
      const auto fid = al_get(bi, al_str(xa_air_v_op_arg1(al_nth(int64_t{2}, tas))));
      if ((pidx < int64_t{0}) ||
        al_is_null(tid) ||
        al_is_null(fid) ||
        (tid == fid) ||
        (tid == int64_t{0}) ||
        (fid == int64_t{0})) {
        return nullptr;
      } else {
        const auto sb = xa_air_r4ml_scan_base(
          al_list(tid),
          fid,
          nrets,
          blocks,
          bi,
          inst_tgts,
          AlMap{},
          int64_t{0}
        );
        if (al_truthy(al_nth(int64_t{0}, sb)) &&
          (al_len(al_nth(int64_t{1}, sb)) > int64_t{0}) &&
          (!(al_truthy(xa_air_r4jp_uses_in_p(al_map_keys(al_nth(int64_t{1}, sb)), blocks, d1))))) {
          return al_list(pidx, kval, tid, fid, al_nth(int64_t{1}, sb), d0);
        } else {
          return nullptr;
        }
      }
    } else {
      return nullptr;
    }
  }
}

/// Accept ONLY `nil`, `("abi" ...)`, or `("mv-exact" ...)` calling-convention attrs on self-recursive `call`
/// (fail-closed on any unwind/EH/handler/unknown call-site attribute!).
// local
[[nodiscard]] AlVal xa_air_r4ml_call_attrs_ok(auto attrs) {
  if (al_is_null(attrs)) {
    return true;
  } else if (al_is_pair(al_head(attrs)) &&
    (al_equal(al_str(al_head(al_head(attrs))), "abi") ||
      al_equal(al_str(al_head(al_head(attrs))), "mv-exact"))) {
    return xa_air_r4ml_call_attrs_ok(al_tail(attrs));
  } else {
    return nullptr;
  }
}

/// Find a self-recursive `call` instruction in `rec-id` matching `fname` with exact arity `np`, `nrets` dsts, and no EH attrs.
// local
[[nodiscard]] AlVal xa_air_r4ml_find_call(std::vector<AlVal> iv, int64_t i, int64_t n, auto fname, int64_t np, int64_t nrets) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    if (al_equal(op, "call") &&
      (xa_list_len(xa_air_inst_dsts(ins)) == nrets) &&
      al_is_pair(as) &&
      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("imm-sym")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_head(as))), fname) &&
      (xa_list_len(al_tail(as)) == np) &&
      al_is_null(xa_air_inst_facts(ins)) &&
      al_truthy(xa_air_r4ml_call_attrs_ok(xa_air_inst_attrs(ins)))) {
      return al_cons(i, ins);
    } else {
      return xa_air_r4ml_find_call(iv, al_fx_add(i, int64_t{1}), n, fname, np, nrets);
    }
  }
}

/// Clone all blocks in `bbids` with renamed defs/blocks, substituting entry params -> `cargs` and `d0 -> vb-nm`,
/// and rewriting every `(ret vs...)` to `(jump cont-nm vs...)`.
// local
[[nodiscard]] AlVal xa_air_r4ml_clone_blks(auto bbids, std::vector<AlVal> blocks, auto vren, auto bset_n, auto sfx, auto pmap, auto cont_nm, auto acc) {
  if (al_is_null(bbids)) {
    return al_reverse(acc);
  } else {
    const auto b = al_head(bbids);
    const auto blk = al_vec_ref(blocks, b);
    const auto bnm = al_cat(al_str(xa_air_blk_name(blk)), sfx);
    const auto ps1 = xa_air_r4ml_ren_params(xa_air_blk_params(blk), vren, nullptr);
    const auto iv0 = xa_air_r2u_ren_insts(
      xa_air_blk_insts(blk),
      int64_t{0},
      al_len(xa_air_blk_insts(blk)),
      vren,
      bset_n,
      "",
      "",
      sfx,
      nullptr
    );
    const auto iv1 = xa_air_r2rl_sub_insts(iv0, pmap);
    const auto tm = xa_air_blk_term(blk);
    const auto top = al_str(xa_air_term_op(tm));
    const auto targs1 = xa_air_opt_subst_ops(
      xa_air_r2u_ren_ops(xa_air_term_args(tm), vren, bset_n, "", "", sfx, nullptr),
      pmap,
      nullptr
    );
    const auto tm1 = [&]() -> AlVal {
      if (al_equal(top, "ret")) {
        return xa_air_mk_term(
          "jump",
          al_list(al_list(al_sym("blk-ref"), cont_nm, targs1)),
          nullptr,
          nullptr
        );
      } else {
        return xa_air_mk_term(top, targs1, xa_air_term_src(tm), xa_air_term_attrs(tm));
      }
    }();
    return xa_air_r4ml_clone_blks(
      al_tail(bbids),
      blocks,
      vren,
      bset_n,
      sfx,
      pmap,
      cont_nm,
      al_cons(xa_air_mk_blk(
        int64_t{-1},
        bnm,
        ps1,
        iv1,
        tm1,
        xa_air_r2u_strip_lh(xa_air_blk_attrs(blk), nullptr)
      ), acc)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r4ml_ren_params(auto ps, auto vren, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(ps);
    const auto nm = xa_air_v_param_name(p);
    const auto nnm = al_if(al_has(vren, nm), [&]() { return al_get(vren, nm); }, [&]() { return nm; });
    return xa_air_r4ml_ren_params(
      al_tail(ps),
      vren,
      al_cons(al_if((xa_list_len(p) >= int64_t{3}), [&]() { return al_list(nnm, al_nth(int64_t{1}, p), al_nth(int64_t{2}, p)); }, [&]() { return al_list(nnm, al_nth(int64_t{1}, p)); }), acc)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r4ml_mk_fresh_dsts(auto dsts, auto vt, auto taken, int64_t k, auto ds_acc, auto vs_acc) {
  if (al_is_null(dsts)) {
    return al_list(al_reverse(ds_acc), al_reverse(vs_acc), taken);
  } else {
    const auto d = al_head(dsts);
    const auto ty = xa_air_v_dst_type(d);
    const auto nm = xa_air_opt_loop_fresh_blk("_r4mr_", "", k, vt, taken);
    return xa_air_r4ml_mk_fresh_dsts(
      al_tail(dsts),
      vt,
      al_put(taken, nm, true),
      al_fx_add(k, int64_t{1}),
      al_cons(al_list(nm, ty), ds_acc),
      al_cons(al_list(al_sym("var"), nm), vs_acc)
    );
  }
}

[[nodiscard]] AlVal xa_air_opt_r4_rec_mv_leaf_fn(auto fn) {
  const auto at = xa_air_fn_attrs(fn);
  if ((!al_truthy(xa_air_opt_loop_enabled_p(fn))) ||
    al_truthy(xa_air_v_has_attr_p(at, "opt-size")) ||
    al_truthy(xa_air_v_has_attr_p(at, "wproof-body")) ||
    al_truthy(xa_air_v_has_attr_p(at, "ffi-export")) ||
    (!(al_truthy(xa_air_v_has_attr_p(at, "closed-world")) ||
      al_truthy(xa_air_v_has_attr_p(at, "mod-local"))))) {
    return fn;
  } else {
    const auto blocks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blocks);
    const auto bi = xa_air_fn_blkidx(fn);
    const auto vt = xa_air_fn_valtbl(fn);
    if ((nb < int64_t{3}) || (!(al_truthy(xa_air_r4_no_reg_p(blocks, int64_t{0}, nb))))) {
      return fn;
    } else {
      const auto it = xa_air_dbp_inst_tgts_blks(blocks, int64_t{0}, nb, AlMap{});
      const auto spec = xa_air_r4ml_match_entry(fn, blocks, bi, it);
      if (al_is_null(spec)) {
        return fn;
      } else {
        const auto pidx = al_nth(int64_t{0}, spec);
        const auto kval = al_nth(int64_t{1}, spec);
        const auto base_id = al_nth(int64_t{2}, spec);
        const auto rec_id = al_nth(int64_t{3}, spec);
        const auto bset = al_nth(int64_t{4}, spec);
        const auto d0_nm = al_nth(int64_t{5}, spec);
        const auto bbids = al_map_keys(bset);
        const auto rblk = al_vec_ref(blocks, rec_id);
        const auto riv = xa_air_blk_insts(rblk);
        const auto hit = xa_air_r4ml_find_call(
          riv,
          int64_t{0},
          al_len(riv),
          al_str(xa_air_fn_name(fn)),
          xa_list_len(xa_air_fn_params(fn)),
          xa_list_len(xa_air_fn_rets(fn))
        );
        if (al_is_null(hit)) {
          return fn;
        } else {
          const auto idx = al_head(hit);
          const auto cins = al_tail(hit);
          const auto cargs = al_tail(xa_air_inst_args(cins));
          const auto ds = xa_air_r2eq_dset(bbids, blocks, AlMap{}, AlMap{});
          const auto dset = al_head(ds);
          const auto bset_n = al_tail(ds);
          const auto pmap0 = xa_air_r2j_bind_params(xa_air_blk_params(al_at_c<0>(blocks)), cargs, AlMap{});
          if ((!(al_truthy(xa_air_r2u_facts_clean_p(fn, blocks, dset)))) ||
            (!(al_truthy(xa_air_r2u_facts_clean_p(fn, blocks, pmap0))))) {
            return fn;
          } else {
            const auto sfx = xa_air_r2_pick_sfx("_r4ml", al_map_keys(dset), al_map_keys(bset_n), vt, bi, int64_t{0});
            const auto vren = xa_air_r2u_build_vren(al_map_keys(dset), sfx, AlMap{});
            const auto vb_nm = xa_air_opt_loop_fresh_blk("_r4mb_", "", int64_t{0}, vt, AlMap{});
            const auto cmp_nm = xa_air_opt_loop_fresh_blk("_r4mc_", "", int64_t{0}, vt, al_put(AlMap{}, vb_nm, true));
            const auto slow_nm = xa_air_opt_loop_fresh_blk("r4ml_sl_", "", int64_t{0}, bi, AlMap{});
            const auto cont_nm = xa_air_opt_loop_fresh_blk(
              "r4ml_ct_",
              "",
              int64_t{0},
              bi,
              al_put(AlMap{}, slow_nm, true)
            );
            const auto pmap = al_put(pmap0, d0_nm, al_list(al_sym("var"), vb_nm));
            const auto pre_is = al_reverse(xa_air_opt_gvn_prefix(riv, int64_t{0}, idx, nullptr));
            const auto chk_is = al_list(
              xa_air_mk_inst(
                al_list(al_list(vb_nm, "i64")),
                "l.val.bits",
                al_list(al_nth(pidx, cargs)),
                nullptr,
                nullptr,
                nullptr
              ),
              xa_air_mk_inst(
                al_list(al_list(cmp_nm, "b1")),
                "l.eq",
                al_list(al_list(al_sym("var"), vb_nm), al_list(al_sym("imm-i"), kval)),
                nullptr,
                nullptr,
                nullptr
              )
            );
            const auto nb_head = xa_air_mk_blk(
              rec_id,
              xa_air_blk_name(rblk),
              xa_air_blk_params(rblk),
              xa_air_list_to_vec(xa_append_fast(pre_is, chk_is)),
              xa_air_mk_term(
                "br",
                al_list(
                  al_list(al_sym("var"), cmp_nm),
                  al_list(
                    al_sym("blk-ref"),
                    al_cat(al_str(xa_air_blk_name(al_vec_ref(blocks, base_id))), sfx),
                    nullptr
                  ),
                  al_list(al_sym("blk-ref"), slow_nm, nullptr)
                ),
                nullptr,
                nullptr
              ),
              xa_air_blk_attrs(rblk)
            );
            const auto post_is = xa_air_r1_vec_slice(riv, al_fx_add(idx, int64_t{1}), al_len(riv), nullptr);
            const auto nb_cont = xa_air_mk_blk(
              int64_t{-1},
              cont_nm,
              xa_air_inst_dsts(cins),
              post_is,
              xa_air_blk_term(rblk),
              xa_air_r2u_strip_lh(xa_air_blk_attrs(rblk), nullptr)
            );
            const auto fd = xa_air_r4ml_mk_fresh_dsts(
              xa_air_inst_dsts(cins),
              vt,
              al_put(al_put(AlMap{}, vb_nm, true), cmp_nm, true),
              int64_t{0},
              nullptr,
              nullptr
            );
            const auto cins2 = xa_air_mk_inst(
              al_nth(int64_t{0}, fd),
              xa_air_inst_op(cins),
              xa_air_inst_args(cins),
              nullptr,
              xa_air_inst_src(cins),
              xa_air_inst_attrs(cins)
            );
            const auto nb_slow = xa_air_mk_blk(
              int64_t{-1},
              slow_nm,
              nullptr,
              xa_air_list_to_vec(al_list(cins2)),
              xa_air_mk_term(
                "jump",
                al_list(al_list(al_sym("blk-ref"), cont_nm, al_nth(int64_t{1}, fd))),
                nullptr,
                nullptr
              ),
              nullptr
            );
            const auto clones = xa_air_r4ml_clone_blks(bbids, blocks, vren, bset_n, sfx, pmap, cont_nm, nullptr);
            const auto b1 = xa_air_r2_apply_edits(blocks, int64_t{0}, nb, al_put(AlMap{}, rec_id, nb_head), nullptr);
            const auto b2 = xa_air_opt_l_append_blks(
              b1,
              int64_t{0},
              nb,
              xa_append_fast(clones, al_list(nb_slow, nb_cont)),
              nullptr
            );
            return xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn, b2));
          }
        }
      }
    }
  }
}

/// Classify signed range width (in bits of magnitude) ONLY for `i64` values:
///   `sext` of `i32`/`i16`/`i8` -> 32; `add`/`sub` -> max+1; `sdiv` -> w0+1 (sound even for `INT_MIN / -1`!).
/// Any `i64` value with width `<= 58` guarantees `(x << 3) >> 3 == x` with ZERO overflow!
// local
[[nodiscard]] AlVal xa_air_r4s3_scan_inst(auto vt, std::vector<AlVal> iv, int64_t i, int64_t n, auto bw, auto sh_m, auto as_m) {
  if (i >= n) {
    return al_list(bw, sh_m, as_m);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto d = xa_air_r4_one_dst(ins);
    const auto is_i64 = ((!al_is_null(d)) &&
      al_equal(al_str(xa_air_v_dst_type(al_head(xa_air_inst_dsts(ins)))), "i64"));
    if (!al_truthy(is_i64)) {
      return xa_air_r4s3_scan_inst(vt, iv, al_fx_add(i, int64_t{1}), n, bw, sh_m, as_m);
    } else {
      const auto w = [&]() -> AlVal {
        if (al_equal(op, "l.sext") &&
          (xa_list_len(as) == int64_t{2}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
          al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), "i64") &&
          al_truthy([&]() -> AlVal {
            const auto sty = al_str(xa_air_v_op_type(al_nth(int64_t{1}, as), vt));
            return (al_equal(sty, "i32") || al_equal(sty, "i16") || al_equal(sty, "i8") || al_equal(sty, "b1"));
          }())) {
          return int64_t{32};
        } else if (al_equal(op, "l.sar") &&
          (xa_list_len(as) == int64_t{2}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
          al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, as))))) {
          const auto k = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
          const auto w0 = xa_air_r4s3_op_w(al_nth(int64_t{0}, as), bw);
          if ((k < int64_t{0}) || (k >= int64_t{64})) {
            return int64_t{0};
          } else if (k >= int64_t{32}) {
            return int64_t{32};
          } else if ((w0 > int64_t{0}) && (k > int64_t{0})) {
            if (w0 > k) {
              return al_fx_sub(w0, k);
            } else {
              return int64_t{1};
            }
          } else if (k >= int64_t{6}) {
            return al_fx_sub(int64_t{64}, k);
          } else {
            return int64_t{0};
          }
        } else if (al_equal(op, "l.shl") &&
          (xa_list_len(as) == int64_t{2}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
          al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, as))))) {
          const auto k = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
          const auto w0 = xa_air_r4s3_op_w(al_nth(int64_t{0}, as), bw);
          if ((w0 > int64_t{0}) &&
            (k >= int64_t{0}) &&
            (k < int64_t{64}) &&
            (al_fx_add(w0, k) <= int64_t{58})) {
            return al_fx_add(w0, k);
          } else {
            return int64_t{0};
          }
        } else if ((al_equal(op, "l.add") || al_equal(op, "l.sub")) && (xa_list_len(as) == int64_t{2})) {
          const auto w0 = xa_air_r4s3_op_w(al_nth(int64_t{0}, as), bw);
          const auto w1 = xa_air_r4s3_op_w(al_nth(int64_t{1}, as), bw);
          const auto mx = al_if((w0 > w1), [&]() { return w0; }, [&]() { return w1; });
          if ((w0 > int64_t{0}) && (w1 > int64_t{0}) && (mx < int64_t{56})) {
            return al_fx_add(mx, int64_t{1});
          } else {
            return int64_t{0};
          }
        } else if (al_equal(op, "l.sdiv") && (xa_list_len(as) == int64_t{2})) {
          const auto w0 = xa_air_r4s3_op_w(al_nth(int64_t{0}, as), bw);
          if ((w0 > int64_t{0}) && (w0 <= int64_t{55})) {
            return al_fx_add(w0, int64_t{1});
          } else {
            return int64_t{0};
          }
        } else {
          return int64_t{0};
        }
      }();
      const auto bw1 = al_if((w > int64_t{0}), [&]() { return al_put(bw, d, w); }, [&]() { return bw; });
      const auto sh1 = [&]() -> AlVal {
        if (al_equal(op, "l.shl") &&
          (xa_list_len(as) == int64_t{2}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
          al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, as))))) {
          return al_put(sh_m, d, al_cons(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), xa_air_v_op_arg1(al_nth(int64_t{1}, as))));
        } else {
          return sh_m;
        }
      }();
      const auto as1 = al_if(((al_equal(op, "l.add") || al_equal(op, "l.sub")) && (xa_list_len(as) == int64_t{2})), [&]() { return al_put(as_m, d, al_list(op, al_nth(int64_t{0}, as), al_nth(int64_t{1}, as))); }, [&]() { return as_m; });
      return xa_air_r4s3_scan_inst(vt, iv, al_fx_add(i, int64_t{1}), n, bw1, sh1, as1);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r4s3_op_w(auto op, auto bw) {
  const auto tg = xa_air_v_op_tag(op);
  if (al_eq(tg, al_sym("var"))) {
    const auto w = al_get(bw, xa_air_v_op_arg1(op));
    if (al_is_null(w)) {
      return int64_t{0};
    } else {
      return w;
    }
  } else if (al_eq(tg, al_sym("imm-i"))) {
    const auto v = xa_air_v_op_arg1(op);
    if (al_truthy(xa_air_s3_fixnum_p(v)) &&
      (v >= int64_t{-2147483648}) &&
      (v <= int64_t{2147483647})) {
      return int64_t{32};
    } else {
      return int64_t{0};
    }
  } else {
    return int64_t{0};
  }
}

// local
[[nodiscard]] AlVal xa_air_r4s3_prop_edge(auto ps, auto args, auto bw, auto pm) {
  if (al_is_null(ps) || al_is_null(args)) {
    return pm;
  } else {
    const auto nm = xa_air_v_param_name(al_head(ps));
    const auto w = xa_air_r4s3_op_w(al_head(args), bw);
    const auto old = al_get(pm, nm);
    const auto nw = [&]() -> AlVal {
      if (w <= int64_t{0}) {
        return int64_t{-1};
      } else if (al_is_null(old)) {
        return w;
      } else if (old < int64_t{0}) {
        return int64_t{-1};
      } else if (w > old) {
        return w;
      } else {
        return old;
      }
    }();
    return xa_air_r4s3_prop_edge(al_tail(ps), al_tail(args), bw, al_put(pm, nm, nw));
  }
}

// local
[[nodiscard]] AlVal xa_air_r4s3_prop_ops(auto ops, std::vector<AlVal> blocks, auto bi, auto bw, auto pm) {
  if (al_is_null(ops)) {
    return pm;
  } else {
    const auto a = al_head(ops);
    const auto tg = xa_air_v_op_tag(a);
    if (al_eq(tg, al_sym("blk-ref"))) {
      const auto tid = al_get(bi, al_str(xa_air_v_op_arg1(a)));
      return xa_air_r4s3_prop_ops(
        al_tail(ops),
        blocks,
        bi,
        bw,
        [&]() -> AlVal {
          if (al_is_null(tid)) {
            return pm;
          } else {
            return xa_air_r4s3_prop_edge(
              xa_air_blk_params(al_vec_ref(blocks, tid)),
              xa_air_v_op_arg2(a),
              bw,
              pm
            );
          }
        }()
      );
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      return xa_air_r4s3_prop_ops(al_cons(al_nth(int64_t{2}, a), al_tail(ops)), blocks, bi, bw, pm);
    } else {
      return xa_air_r4s3_prop_ops(al_tail(ops), blocks, bi, bw, pm);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r4s3_all_preds_seen(auto ps, auto seen) {
  if (al_is_null(ps)) {
    return true;
  } else if (al_has(seen, al_head(ps))) {
    return xa_air_r4s3_all_preds_seen(al_tail(ps), seen);
  } else {
    return nullptr;
  }
}

// local
[[nodiscard]] AlVal xa_air_r4s3_merge_blk_ps(auto ps, auto pm, auto bw) {
  if (al_is_null(ps)) {
    return bw;
  } else {
    const auto k = xa_air_v_param_name(al_head(ps));
    const auto ty = al_str(xa_air_v_param_type(al_head(ps)));
    const auto w = al_get(pm, k);
    return xa_air_r4s3_merge_blk_ps(
      al_tail(ps),
      pm,
      al_if((al_equal(ty, "i64") && (!al_is_null(w)) && (w > int64_t{0})), [&]() { return al_put(bw, k, w); }, [&]() { return bw; })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r4s3_scan_rpo(auto rpo, std::vector<AlVal> blocks, auto vt, auto bi, auto preds_m, auto it, auto seen, auto bw, auto sh_m, auto as_m, auto pm) {
  if (al_is_null(rpo)) {
    return al_list(bw, sh_m, as_m);
  } else {
    const auto bid = al_head(rpo);
    const auto blk = al_vec_ref(blocks, bid);
    const auto iv = xa_air_blk_insts(blk);
    const auto tm = xa_air_blk_term(blk);
    const auto ps = xa_air_blk_params(blk);
    const auto bw0 = [&]() -> AlVal {
      if (al_is_pair(ps) &&
        (bid > int64_t{0}) &&
        (!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")))) &&
        (!(al_has(it, al_str(xa_air_blk_name(blk))))) &&
        al_truthy(xa_air_r4s3_all_preds_seen(al_get(preds_m, bid), seen))) {
        return xa_air_r4s3_merge_blk_ps(ps, pm, bw);
      } else {
        return bw;
      }
    }();
    const auto r = xa_air_r4s3_scan_inst(vt, iv, int64_t{0}, al_len(iv), bw0, sh_m, as_m);
    const auto pm1 = al_if(al_is_null(tm), [&]() { return pm; }, [&]() { return xa_air_r4s3_prop_ops(xa_air_term_args(tm), blocks, bi, al_nth(int64_t{0}, r), pm); });
    return xa_air_r4s3_scan_rpo(
      al_tail(rpo),
      blocks,
      vt,
      bi,
      preds_m,
      it,
      al_put(seen, bid, true),
      al_nth(int64_t{0}, r),
      al_nth(int64_t{1}, r),
      al_nth(int64_t{2}, r),
      pm1
    );
  }
}

/// Rewrite exact `i64` `(l.sar x (i 3))` in one block using proven range widths `bw`, `sh-m`, `as-m`.
// local
[[nodiscard]] AlVal xa_air_r4s3_rw_insts(std::vector<AlVal> iv, int64_t i, int64_t n, auto bw, auto sh_m, auto as_m, auto vt, auto taken, auto acc, auto chg) {
  if (i >= n) {
    return al_list(
      al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return iv; }),
      taken,
      chg
    );
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto d = xa_air_r4_one_dst(ins);
    if (!(al_equal(op, "l.sar") &&
      (!al_is_null(d)) &&
      al_is_null(xa_air_inst_facts(ins)) &&
      al_equal(al_str(xa_air_v_dst_type(al_head(xa_air_inst_dsts(ins)))), "i64") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{3}))) {
      return xa_air_r4s3_rw_insts(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        bw,
        sh_m,
        as_m,
        vt,
        taken,
        al_cons(ins, acc),
        chg
      );
    } else {
      const auto x = xa_air_v_op_arg1(al_nth(int64_t{0}, as));
      const auto sh = al_get(sh_m, x);
      const auto a3 = al_get(as_m, x);
      if ((!al_is_null(sh)) &&
        (al_tail(sh) == int64_t{3}) &&
        al_truthy([&]() -> AlVal {
          const auto wy = al_get(bw, al_head(sh));
          return ((!al_is_null(wy)) && (wy <= int64_t{58}));
        }())) {
        const auto ni = xa_air_mk_inst(
          xa_air_inst_dsts(ins),
          "l.add",
          al_list(al_list(al_sym("var"), al_head(sh)), al_list(al_sym("imm-i"), int64_t{0})),
          nullptr,
          xa_air_inst_src(ins),
          xa_air_inst_attrs(ins)
        );
        return xa_air_r4s3_rw_insts(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          bw,
          sh_m,
          as_m,
          vt,
          taken,
          al_cons(ni, acc),
          true
        );
      } else if ((!al_is_null(a3)) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a3)), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, a3)), al_sym("var")) &&
        al_truthy([&]() -> AlVal {
          const auto s0 = al_get(sh_m, xa_air_v_op_arg1(al_nth(int64_t{1}, a3)));
          const auto s1 = al_get(sh_m, xa_air_v_op_arg1(al_nth(int64_t{2}, a3)));
          return al_and(
            (!al_is_null(s0)),
            [&]() -> AlVal {
              return al_and(
                (!al_is_null(s1)),
                [&]() -> AlVal {
                  return al_and(
                    (al_tail(s0) == int64_t{3}),
                    [&]() -> AlVal {
                      return al_and(
                        (al_tail(s1) == int64_t{3}),
                        [&]() -> AlVal {
                          return [&]() -> AlVal {
                            const auto w0 = al_get(bw, al_head(s0));
                            const auto w1 = al_get(bw, al_head(s1));
                            return ((!al_is_null(w0)) && (!al_is_null(w1)) && (w0 <= int64_t{57}) && (w1 <= int64_t{57}));
                          }();
                        }
                      );
                    }
                  );
                }
              );
            }
          );
        }())) {
        const auto s0 = al_get(sh_m, xa_air_v_op_arg1(al_nth(int64_t{1}, a3)));
        const auto s1 = al_get(sh_m, xa_air_v_op_arg1(al_nth(int64_t{2}, a3)));
        const auto ni = xa_air_mk_inst(
          xa_air_inst_dsts(ins),
          al_nth(int64_t{0}, a3),
          al_list(al_list(al_sym("var"), al_head(s0)), al_list(al_sym("var"), al_head(s1))),
          nullptr,
          xa_air_inst_src(ins),
          xa_air_inst_attrs(ins)
        );
        return xa_air_r4s3_rw_insts(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          bw,
          sh_m,
          as_m,
          vt,
          taken,
          al_cons(ni, acc),
          true
        );
      } else if ((!al_is_null(a3)) &&
        al_equal(al_nth(int64_t{0}, a3), "l.add") &&
        al_truthy([&]() -> AlVal {
          const auto p0 = al_nth(int64_t{1}, a3);
          const auto p1 = al_nth(int64_t{2}, a3);
          const auto vop = [&]() -> AlVal {
            if (al_eq(xa_air_v_op_tag(p0), al_sym("var")) && al_eq(xa_air_v_op_tag(p1), al_sym("imm-i"))) {
              return p0;
            } else if (al_eq(xa_air_v_op_tag(p1), al_sym("var")) && al_eq(xa_air_v_op_tag(p0), al_sym("imm-i"))) {
              return p1;
            } else {
              return nullptr;
            }
          }();
          const auto iop = [&]() -> AlVal {
            if (al_is_null(vop)) {
              return nullptr;
            } else if (al_eq(vop, p0)) {
              return p1;
            } else {
              return p0;
            }
          }();
          const auto sv = al_if(al_is_null(vop), [&]() { return nullptr; }, [&]() { return al_get(sh_m, xa_air_v_op_arg1(vop)); });
          const auto cv = al_if(al_is_null(iop), [&]() { return int64_t{1}; }, [&]() { return xa_air_v_op_arg1(iop); });
          return al_and(
            (!al_is_null(sv)),
            [&]() -> AlVal {
              return al_and(
                (al_tail(sv) >= int64_t{4}),
                [&]() -> AlVal {
                  return al_and(
                    (al_tail(sv) <= int64_t{28}),
                    [&]() -> AlVal {
                      return al_and(
                        [&]() -> AlVal {
                          const auto wy = al_get(bw, al_head(sv));
                          return ((!al_is_null(wy)) && (wy <= int64_t{32}));
                        }(),
                        [&]() -> AlVal {
                          return al_and(
                            xa_air_s3_fixnum_p(cv),
                            [&]() -> AlVal {
                              return ((cv >= int64_t{-1073741824}) &&
                                (cv <= int64_t{1073741824}) &&
                                ((cv & int64_t{7}) == int64_t{0}));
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
        const auto p0 = al_nth(int64_t{1}, a3);
        const auto p1 = al_nth(int64_t{2}, a3);
        const auto vop = al_if(al_eq(xa_air_v_op_tag(p0), al_sym("var")), [&]() { return p0; }, [&]() { return p1; });
        const auto iop = al_if(al_eq(vop, p0), [&]() { return p1; }, [&]() { return p0; });
        const auto sv = al_get(sh_m, xa_air_v_op_arg1(vop));
        const auto cv = al_div(xa_air_v_op_arg1(iop), int64_t{8});
        const auto tnm = xa_air_opt_loop_fresh_blk("_r4s3_", "", i, vt, taken);
        const auto ish = xa_air_mk_inst(
          al_list(al_list(tnm, "i64")),
          "l.shl",
          al_list(
            al_list(al_sym("var"), al_head(sv)),
            al_list(al_sym("imm-i"), al_fx_sub(al_tail(sv), int64_t{3}))
          ),
          nullptr,
          nullptr,
          nullptr
        );
        const auto iad = xa_air_mk_inst(
          xa_air_inst_dsts(ins),
          "l.add",
          al_list(al_list(al_sym("var"), tnm), al_list(al_sym("imm-i"), cv)),
          nullptr,
          xa_air_inst_src(ins),
          xa_air_inst_attrs(ins)
        );
        return xa_air_r4s3_rw_insts(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          bw,
          sh_m,
          as_m,
          vt,
          al_put(taken, tnm, true),
          al_cons(iad, al_cons(ish, acc)),
          true
        );
      } else {
        return xa_air_r4s3_rw_insts(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          bw,
          sh_m,
          as_m,
          vt,
          taken,
          al_cons(ins, acc),
          chg
        );
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r4s3_rw_blks(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto bw, auto sh_m, auto as_m, auto vt, auto taken, auto acc, auto chg) {
  if (b >= nb) {
    return al_cons(al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return blocks; }), chg);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto r = xa_air_r4s3_rw_insts(
      iv,
      int64_t{0},
      al_len(iv),
      bw,
      sh_m,
      as_m,
      vt,
      taken,
      nullptr,
      nullptr
    );
    if (al_truthy(al_nth(int64_t{2}, r))) {
      return xa_air_r4s3_rw_blks(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        bw,
        sh_m,
        as_m,
        vt,
        al_nth(int64_t{1}, r),
        al_cons(xa_air_mk_blk(
          b,
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          al_nth(int64_t{0}, r),
          xa_air_blk_term(blk),
          xa_air_blk_attrs(blk)
        ), acc),
        true
      );
    } else {
      return xa_air_r4s3_rw_blks(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        bw,
        sh_m,
        as_m,
        vt,
        al_nth(int64_t{1}, r),
        al_cons(blk, acc),
        chg
      );
    }
  }
}

[[nodiscard]] AlVal xa_air_opt_r4_i32_sar3_fn(auto fn) {
  if (!al_truthy(xa_air_opt_loop_enabled_p(fn))) {
    return fn;
  } else {
    const auto blks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blks);
    if ((nb < int64_t{1}) || (!(al_truthy(xa_air_r4_no_reg_p(blks, int64_t{0}, nb))))) {
      return fn;
    } else {
      const auto bi = xa_air_fn_blkidx(fn);
      const auto vt = xa_air_fn_valtbl(fn);
      const auto pri = xa_air_opt_blks_pri(blks, bi);
      const auto preds_m = al_nth(int64_t{0}, pri);
      const auto rpo = al_nth(int64_t{1}, pri);
      if (!(xa_list_len(rpo) == nb)) {
        return fn;
      } else {
        const auto it = xa_air_dbp_inst_tgts_blks(blks, int64_t{0}, nb, AlMap{});
        const auto sc = xa_air_r4s3_scan_rpo(
          rpo,
          blks,
          vt,
          bi,
          preds_m,
          it,
          AlMap{},
          AlMap{},
          AlMap{},
          AlMap{},
          AlMap{}
        );
        const auto r = xa_air_r4s3_rw_blks(
          blks,
          int64_t{0},
          nb,
          al_nth(int64_t{0}, sc),
          al_nth(int64_t{1}, sc),
          al_nth(int64_t{2}, sc),
          vt,
          AlMap{},
          nullptr,
          nullptr
        );
        if (al_truthy(al_tail(r))) {
          return xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn, al_head(r)));
        } else {
          return fn;
        }
      }
    }
  }
}

/// Scan all blocks for `p=(l.alloc 24 6152)`, `(l.store val p 8 a)`, `(l.store val p 16 b)`, `v=(l.tag p 1)`
/// plus collect use counts (`uc-m`) and store-bases (`sb-m`) to verify `p` never escapes and `v` is never mutated.
// local
[[nodiscard]] AlVal xa_air_r4sc_count_ops(auto ops, auto m) {
  return xa_air_r4sc_count_wl(ops, nullptr, m);
}

// local
[[nodiscard]] AlVal xa_air_r4sc_count_wl(auto ops, auto wl, auto m) {
  if (al_is_null(ops)) {
    if (al_is_null(wl)) {
      return m;
    } else {
      return xa_air_r4sc_count_wl(al_head(wl), al_tail(wl), m);
    }
  } else {
    const auto a = al_head(ops);
    const auto tg = xa_air_v_op_tag(a);
    if (al_eq(tg, al_sym("var"))) {
      const auto v = xa_air_v_op_arg1(a);
      const auto c = al_get(m, v);
      return xa_air_r4sc_count_wl(
        al_tail(ops),
        wl,
        al_put(m, v, al_if(al_is_null(c), [&]() { return int64_t{1}; }, [&]() { return al_fx_add(c, int64_t{1}); }))
      );
    } else if (al_eq(tg, al_sym("blk-ref"))) {
      return xa_air_r4sc_count_wl(xa_air_v_op_arg2(a), al_cons(al_tail(ops), wl), m);
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      return xa_air_r4sc_count_wl(al_list(al_nth(int64_t{2}, a)), al_cons(al_tail(ops), wl), m);
    } else {
      return xa_air_r4sc_count_wl(al_tail(ops), wl, m);
    }
  }
}

/// Collect `uc-m`, `cm`, `st-bases` (all store base vars), `has-impure` (any call/storex/atomic/wb/v.store),
/// `esc-v` (any var used outside `l.load val v 7/15`, `l.val.bits v`, or `ret`), and `vb-of` (`l.val.bits` dst -> src).
// local
[[nodiscard]] AlVal xa_air_r4sc_mark_all_ops(auto ops, auto wl, auto m) {
  if (al_is_null(ops)) {
    if (al_is_null(wl)) {
      return m;
    } else {
      return xa_air_r4sc_mark_all_ops(al_head(wl), al_tail(wl), m);
    }
  } else {
    const auto a = al_head(ops);
    const auto tg = xa_air_v_op_tag(a);
    if (al_eq(tg, al_sym("var"))) {
      return xa_air_r4sc_mark_all_ops(al_tail(ops), wl, al_put(m, xa_air_v_op_arg1(a), true));
    } else if (al_eq(tg, al_sym("blk-ref"))) {
      return xa_air_r4sc_mark_all_ops(xa_air_v_op_arg2(a), al_cons(al_tail(ops), wl), m);
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      return xa_air_r4sc_mark_all_ops(al_list(al_nth(int64_t{2}, a)), al_cons(al_tail(ops), wl), m);
    } else {
      return xa_air_r4sc_mark_all_ops(al_tail(ops), wl, m);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r4sc_safe_v_use_p(auto ins) {
  const auto op = al_str(xa_air_inst_op(ins));
  const auto as = xa_air_inst_args(ins);
  return ((al_equal(op, "l.load") &&
      al_is_null(xa_air_inst_attrs(ins)) &&
      (xa_list_len(as) == int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), "val") &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("imm-i")) &&
      (al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, as)), int64_t{7}) ||
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, as)), int64_t{15}))) ||
    (al_equal(op, "l.val.bits") &&
      al_is_null(xa_air_inst_attrs(ins)) &&
      (xa_list_len(as) == int64_t{1}) &&
      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var"))));
}

// local
[[nodiscard]] AlVal xa_air_r4sc_safe_vb_use_p(auto ins) {
  const auto op = al_str(xa_air_inst_op(ins));
  const auto as = xa_air_inst_args(ins);
  return ((al_equal(op, "l.and") || al_equal(op, "l.eq")) &&
    (xa_list_len(as) == int64_t{2}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
    al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{7}));
}

/// Strict fail-closed allowlist of pure non-writing AIR-L ops for R4-8 Rule 2 (`l.store` is separately constrained
/// by `all-init-stores-p` to fresh `uc[p]==3` cons initialization stores only!).
// local
[[nodiscard]] AlVal xa_air_r4sc_pure_op_p(std::string op) {
  return (al_equal(op, "l.alloc") ||
    al_equal(op, "l.load") ||
    al_equal(op, "l.loadx") ||
    al_equal(op, "l.tag") ||
    al_equal(op, "l.untag") ||
    al_equal(op, "l.val.bits") ||
    al_equal(op, "l.fix.word") ||
    al_equal(op, "h.const") ||
    al_equal(op, "l.select") ||
    al_equal(op, "l.add") ||
    al_equal(op, "l.sub") ||
    al_equal(op, "l.mul") ||
    al_equal(op, "l.and") ||
    al_equal(op, "l.or") ||
    al_equal(op, "l.xor") ||
    al_equal(op, "l.shl") ||
    al_equal(op, "l.shr") ||
    al_equal(op, "l.sar") ||
    al_equal(op, "l.sext") ||
    al_equal(op, "l.zext") ||
    al_equal(op, "l.trunc") ||
    al_equal(op, "l.eq") ||
    al_equal(op, "l.ne") ||
    al_equal(op, "l.lt") ||
    al_equal(op, "l.le") ||
    al_equal(op, "l.gt") ||
    al_equal(op, "l.ge") ||
    al_equal(op, "l.ult") ||
    al_equal(op, "l.ule") ||
    al_equal(op, "l.ugt") ||
    al_equal(op, "l.uge"));
}

// local
[[nodiscard]] AlVal xa_air_r4sc_scan_iv(std::vector<AlVal> iv, int64_t i, int64_t n, int64_t b, auto uc_m, auto st_m, auto impure, auto cm, auto esc_v, auto vb_of, auto esc_vb) {
  if (i >= n) {
    return al_list(uc_m, st_m, impure, cm, esc_v, vb_of, esc_vb);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto d = xa_air_r4_one_dst(ins);
    const auto uc1 = xa_air_r4sc_count_ops(as, uc_m);
    const auto ok_init_st = (al_equal(op, "l.store") &&
      al_is_null(xa_air_inst_attrs(ins)) &&
      (xa_list_len(as) == int64_t{4}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")));
    const auto imp1 = al_or(
      impure,
      [&]() -> AlVal {
        return (!(al_truthy(ok_init_st) || al_truthy(xa_air_r4sc_pure_op_p(op))));
      }
    );
    const auto st1 = al_if(al_truthy(ok_init_st), [&]() { return al_put(st_m, xa_air_v_op_arg1(al_nth(int64_t{1}, as)), true); }, [&]() { return st_m; });
    const auto esc1 = al_if(al_truthy(xa_air_r4sc_safe_v_use_p(ins)), [&]() { return esc_v; }, [&]() { return xa_air_r4sc_mark_all_ops(as, nullptr, esc_v); });
    const auto vb1 = [&]() -> AlVal {
      if (al_equal(op, "l.val.bits") &&
        (!al_is_null(d)) &&
        al_is_null(xa_air_inst_attrs(ins)) &&
        (xa_list_len(as) == int64_t{1}) &&
        al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var"))) {
        return al_put(vb_of, d, xa_air_v_op_arg1(al_head(as)));
      } else {
        return vb_of;
      }
    }();
    const auto evb1 = al_if(al_truthy(xa_air_r4sc_safe_vb_use_p(ins)), [&]() { return esc_vb; }, [&]() { return xa_air_r4sc_mark_all_ops(as, nullptr, esc_vb); });
    const auto cm1 = [&]() -> AlVal {
      if ((al_fx_add(i, int64_t{4}) <= n) &&
        al_equal(op, "l.alloc") &&
        al_is_null(xa_air_inst_attrs(ins)) &&
        al_is_null(xa_air_inst_facts(ins)) &&
        (xa_list_len(as) == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-i")) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), int64_t{24}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{6152})) {
        const auto p = d;
        const auto s1 = al_vec_ref(iv, al_fx_add(i, int64_t{1}));
        const auto s2 = al_vec_ref(iv, al_fx_add(i, int64_t{2}));
        const auto tg = al_vec_ref(iv, al_fx_add(i, int64_t{3}));
        const auto a1 = xa_air_inst_args(s1);
        const auto a2 = xa_air_inst_args(s2);
        const auto at = xa_air_inst_args(tg);
        const auto v = xa_air_r4_one_dst(tg);
        if ((!al_is_null(p)) &&
          (!al_is_null(v)) &&
          al_is_null(xa_air_inst_facts(tg)) &&
          al_is_null(xa_air_inst_attrs(s1)) &&
          al_is_null(xa_air_inst_attrs(s2)) &&
          al_is_null(xa_air_inst_attrs(tg)) &&
          al_equal(al_str(xa_air_inst_op(s1)), "l.store") &&
          (xa_list_len(a1) == int64_t{4}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, a1)), al_sym("imm-type")) &&
          al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, a1))), "val") &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a1)), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, a1)), p) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, a1)), al_sym("imm-i")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, a1)), int64_t{8}) &&
          al_equal(al_str(xa_air_inst_op(s2)), "l.store") &&
          (xa_list_len(a2) == int64_t{4}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, a2)), al_sym("imm-type")) &&
          al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, a2))), "val") &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a2)), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, a2)), p) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, a2)), al_sym("imm-i")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, a2)), int64_t{16}) &&
          al_equal(al_str(xa_air_inst_op(tg)), "l.tag") &&
          (xa_list_len(at) == int64_t{2}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, at)), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, at)), p) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, at)), al_sym("imm-i")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, at)), int64_t{1})) {
          return al_put(cm, v, al_list(b, p, al_nth(int64_t{3}, a1), al_nth(int64_t{3}, a2)));
        } else {
          return cm;
        }
      } else {
        return cm;
      }
    }();
    return xa_air_r4sc_scan_iv(
      iv,
      al_fx_add(i, int64_t{1}),
      n,
      b,
      uc1,
      st1,
      imp1,
      cm1,
      esc1,
      vb1,
      evb1
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r4sc_scan_blks(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto uc_m, auto st_m, auto impure, auto cm, auto esc_v, auto vb_of, auto esc_vb) {
  if (b >= nb) {
    return al_list(uc_m, st_m, impure, cm, esc_v, vb_of, esc_vb);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto tm = xa_air_blk_term(blk);
    const auto r = xa_air_r4sc_scan_iv(
      iv,
      int64_t{0},
      al_len(iv),
      b,
      uc_m,
      st_m,
      impure,
      cm,
      esc_v,
      vb_of,
      esc_vb
    );
    const auto uc2 = al_if(al_is_null(tm), [&]() { return al_nth(int64_t{0}, r); }, [&]() { return xa_air_r4sc_count_ops(xa_air_term_args(tm), al_nth(int64_t{0}, r)); });
    const auto top = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
    const auto imp2 = al_or(
      al_nth(int64_t{2}, r),
      [&]() -> AlVal {
        return (al_equal(top, "tailcall") || al_equal(top, "tailcall.ind"));
      }
    );
    const auto esc2 = al_if((al_is_null(tm) || al_equal(top, "ret")), [&]() { return al_nth(int64_t{4}, r); }, [&]() { return xa_air_r4sc_mark_all_ops(xa_air_term_args(tm), nullptr, al_nth(int64_t{4}, r)); });
    const auto evb2 = al_if(al_is_null(tm), [&]() { return al_nth(int64_t{6}, r); }, [&]() { return xa_air_r4sc_mark_all_ops(xa_air_term_args(tm), nullptr, al_nth(int64_t{6}, r)); });
    return xa_air_r4sc_scan_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      uc2,
      al_nth(int64_t{1}, r),
      imp2,
      al_nth(int64_t{3}, r),
      esc2,
      al_nth(int64_t{5}, r),
      evb2
    );
  }
}

/// Propagate any escaping `l.val.bits` dst back to its source var in `esc-v`.
// local
[[nodiscard]] AlVal xa_air_r4sc_prop_vb(auto ks, auto vb_of, auto esc_vb, auto esc_v) {
  if (al_is_null(ks)) {
    return esc_v;
  } else {
    const auto d = al_head(ks);
    return xa_air_r4sc_prop_vb(
      al_tail(ks),
      vb_of,
      esc_vb,
      al_if(al_has(esc_vb, d), [&]() { return al_put(esc_v, al_get(vb_of, d), true); }, [&]() { return esc_v; })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r4sc_cm_p_set(auto ks, auto cm, auto uc_m, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto e = al_get(cm, al_head(ks));
    const auto p = al_nth(int64_t{1}, e);
    return xa_air_r4sc_cm_p_set(
      al_tail(ks),
      cm,
      uc_m,
      al_if(al_equal(al_get(uc_m, p), int64_t{3}), [&]() { return al_put(acc, p, true); }, [&]() { return acc; })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r4sc_all_init_stores_p(auto ks, auto cm_p_set) {
  if (al_is_null(ks)) {
    return true;
  } else if (al_has(cm_p_set, al_head(ks))) {
    return xa_air_r4sc_all_init_stores_p(al_tail(ks), cm_p_set);
  } else {
    return nullptr;
  }
}

/// Keep only provably immutable `cons` entries: `uc[p] == 3` AND either:
///   (Rule 1) `v` never escapes (`not (has esc-v v)`), OR
///   (Rule 2) the entire function is call-free and EVERY store initializes a fresh `uc[p]==3` cons cell!
// local
[[nodiscard]] AlVal xa_air_r4sc_filter(auto ks, auto cm, auto uc_m, auto esc_v, auto pure_cons_fn, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto v = al_head(ks);
    const auto e = al_get(cm, v);
    const auto p = al_nth(int64_t{1}, e);
    if (al_equal(al_get(uc_m, p), int64_t{3}) &&
      (al_truthy(pure_cons_fn) || (!(al_has(esc_v, v))))) {
      return xa_air_r4sc_filter(al_tail(ks), cm, uc_m, esc_v, pure_cons_fn, al_put(acc, v, e));
    } else {
      return xa_air_r4sc_filter(al_tail(ks), cm, uc_m, esc_v, pure_cons_fn, acc);
    }
  }
}

/// Forward `l.load val v 7 -> a`, `l.load val v 15 -> b`, `l.and (l.val.bits v) 7 -> 1`, `l.eq (l.val.bits v) 7 -> false`.
// local
[[nodiscard]] AlVal xa_air_r4sc_fwd_iv(std::vector<AlVal> iv, int64_t i, int64_t n, int64_t b, auto cm, auto idom, int64_t nb, auto bm, auto sub_m, auto acc, auto chg) {
  if (i >= n) {
    return al_list(
      al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return iv; }),
      bm,
      sub_m,
      chg
    );
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto d = xa_air_r4_one_dst(ins);
    if (al_equal(op, "l.val.bits") &&
      (!al_is_null(d)) &&
      al_is_null(xa_air_inst_attrs(ins)) &&
      (xa_list_len(as) == int64_t{1}) &&
      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var")) &&
      al_has(cm, xa_air_v_op_arg1(al_head(as))) &&
      al_truthy(xa_air_r1_dom_p(
        al_nth(int64_t{0}, al_get(cm, xa_air_v_op_arg1(al_head(as)))),
        b,
        idom,
        nb
      ))) {
      return xa_air_r4sc_fwd_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        b,
        cm,
        idom,
        nb,
        al_put(bm, d, xa_air_v_op_arg1(al_head(as))),
        sub_m,
        al_cons(ins, acc),
        chg
      );
    } else if (al_equal(op, "l.load") &&
      (!al_is_null(d)) &&
      al_is_null(xa_air_inst_facts(ins)) &&
      al_is_null(xa_air_inst_attrs(ins)) &&
      (xa_list_len(as) == int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), "val") &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
      al_has(cm, xa_air_v_op_arg1(al_nth(int64_t{1}, as))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("imm-i")) &&
      (al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, as)), int64_t{7}) ||
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, as)), int64_t{15})) &&
      al_truthy(xa_air_r1_dom_p(
        al_nth(int64_t{0}, al_get(cm, xa_air_v_op_arg1(al_nth(int64_t{1}, as)))),
        b,
        idom,
        nb
      ))) {
      const auto e = al_get(cm, xa_air_v_op_arg1(al_nth(int64_t{1}, as)));
      const auto rep0 = al_if(al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, as)), int64_t{7}), [&]() { return al_nth(int64_t{2}, e); }, [&]() { return al_nth(int64_t{3}, e); });
      const auto rep = xa_air_r4_resolve_sub(rep0, sub_m, int64_t{16});
      return xa_air_r4sc_fwd_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        b,
        cm,
        idom,
        nb,
        bm,
        al_put(sub_m, d, rep),
        acc,
        true
      );
    } else if (al_equal(op, "l.and") &&
      (!al_is_null(d)) &&
      al_is_null(xa_air_inst_facts(ins)) &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_has(bm, xa_air_v_op_arg1(al_nth(int64_t{0}, as))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{7})) {
      const auto ni = xa_air_mk_inst(
        xa_air_inst_dsts(ins),
        "l.add",
        al_list(al_list(al_sym("imm-i"), int64_t{1}), al_list(al_sym("imm-i"), int64_t{0})),
        nullptr,
        xa_air_inst_src(ins),
        xa_air_inst_attrs(ins)
      );
      return xa_air_r4sc_fwd_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        b,
        cm,
        idom,
        nb,
        bm,
        sub_m,
        al_cons(ni, acc),
        true
      );
    } else if (al_equal(op, "l.eq") &&
      (!al_is_null(d)) &&
      al_is_null(xa_air_inst_facts(ins)) &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_has(bm, xa_air_v_op_arg1(al_nth(int64_t{0}, as))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{7})) {
      const auto ni = xa_air_mk_inst(
        xa_air_inst_dsts(ins),
        "l.eq",
        al_list(al_list(al_sym("imm-i"), int64_t{1}), al_list(al_sym("imm-i"), int64_t{0})),
        nullptr,
        xa_air_inst_src(ins),
        xa_air_inst_attrs(ins)
      );
      return xa_air_r4sc_fwd_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        b,
        cm,
        idom,
        nb,
        bm,
        sub_m,
        al_cons(ni, acc),
        true
      );
    } else {
      return xa_air_r4sc_fwd_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        b,
        cm,
        idom,
        nb,
        bm,
        sub_m,
        al_cons(ins, acc),
        chg
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r4sc_fwd_rpo(auto rpo, std::vector<AlVal> blocks, auto cm, auto idom, int64_t nb, auto bm, auto sub_m, auto edits, auto chg) {
  if (al_is_null(rpo)) {
    return al_list(edits, sub_m, chg);
  } else {
    const auto b = al_head(rpo);
    const auto blk = al_vec_ref(blocks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto r = xa_air_r4sc_fwd_iv(
      iv,
      int64_t{0},
      al_len(iv),
      b,
      cm,
      idom,
      nb,
      bm,
      sub_m,
      nullptr,
      nullptr
    );
    const auto ed1 = [&]() -> AlVal {
      if (al_truthy(al_nth(int64_t{3}, r))) {
        return al_put(edits, b, xa_air_mk_blk(
          b,
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          al_nth(int64_t{0}, r),
          xa_air_blk_term(blk),
          xa_air_blk_attrs(blk)
        ));
      } else {
        return edits;
      }
    }();
    return xa_air_r4sc_fwd_rpo(
      al_tail(rpo),
      blocks,
      cm,
      idom,
      nb,
      al_nth(int64_t{1}, r),
      al_nth(int64_t{2}, r),
      ed1,
      al_or(chg, [&]() -> AlVal { return al_nth(int64_t{3}, r); })
    );
  }
}

/// Delete dead non-escaping `cons` allocation 4-tuples (`uc[v] == 0` and `uc[p] == 3`).
/// In Alien AIR-L (matching `xa_air_opt_licm.aln` & `xa_air_opt_ipa.aln`), `l.alloc` is a pure GC heap allocation whose
/// OOM aborts the process rather than raising a catchable exception, so dead non-escaping `l.alloc` tuples are pure DCE.
// local
[[nodiscard]] AlVal xa_air_r4sc_dce_iv(std::vector<AlVal> iv, int64_t i, int64_t n, auto dead_p, auto acc, auto chg) {
  if (i >= n) {
    return al_cons(al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return iv; }), chg);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto d = xa_air_r4_one_dst(ins);
    if ((al_fx_add(i, int64_t{4}) <= n) &&
      al_equal(op, "l.alloc") &&
      (!al_is_null(d)) &&
      al_has(dead_p, d)) {
      return xa_air_r4sc_dce_iv(iv, al_fx_add(i, int64_t{4}), n, dead_p, acc, true);
    } else {
      return xa_air_r4sc_dce_iv(iv, al_fx_add(i, int64_t{1}), n, dead_p, al_cons(ins, acc), chg);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r4sc_dce_blks(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto dead_p, auto acc, auto chg) {
  if (b >= nb) {
    return al_cons(al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return blocks; }), chg);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto r = xa_air_r4sc_dce_iv(iv, int64_t{0}, al_len(iv), dead_p, nullptr, nullptr);
    if (al_truthy(al_tail(r))) {
      return xa_air_r4sc_dce_blks(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        dead_p,
        al_cons(xa_air_mk_blk(
          b,
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          al_head(r),
          xa_air_blk_term(blk),
          xa_air_blk_attrs(blk)
        ), acc),
        true
      );
    } else {
      return xa_air_r4sc_dce_blks(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        dead_p,
        al_cons(blk, acc),
        chg
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r4sc_dead_ps(auto ks, auto cm, auto uc_m, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto v = al_head(ks);
    const auto e = al_get(cm, v);
    const auto vc = al_get(uc_m, v);
    return xa_air_r4sc_dead_ps(
      al_tail(ks),
      cm,
      uc_m,
      al_if((al_is_null(vc) || (vc == int64_t{0})), [&]() { return al_put(acc, al_nth(int64_t{1}, e), true); }, [&]() { return acc; })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r4sc_rounds(auto fn, int64_t rem) {
  if (rem <= int64_t{0}) {
    return fn;
  } else {
    const auto blks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blks);
    if ((nb < int64_t{1}) || (!(al_truthy(xa_air_r4_no_reg_p(blks, int64_t{0}, nb))))) {
      return fn;
    } else {
      const auto bi = xa_air_fn_blkidx(fn);
      const auto pri = xa_air_opt_blks_pri(blks, bi);
      const auto rpo = al_nth(int64_t{1}, pri);
      const auto idom = al_nth(int64_t{2}, pri);
      if (!(xa_list_len(rpo) == nb)) {
        return fn;
      } else {
        const auto sc = xa_air_r4sc_scan_blks(
          blks,
          int64_t{0},
          nb,
          AlMap{},
          AlMap{},
          nullptr,
          AlMap{},
          AlMap{},
          AlMap{},
          AlMap{}
        );
        const auto uc_m = al_nth(int64_t{0}, sc);
        const auto st_m = al_nth(int64_t{1}, sc);
        const auto impure = al_nth(int64_t{2}, sc);
        const auto raw_cm = al_nth(int64_t{3}, sc);
        const auto esc_v = xa_air_r4sc_prop_vb(
          al_map_keys(al_nth(int64_t{5}, sc)),
          al_nth(int64_t{5}, sc),
          al_nth(int64_t{6}, sc),
          al_nth(int64_t{4}, sc)
        );
        const auto cm_ps = xa_air_r4sc_cm_p_set(al_map_keys(raw_cm), raw_cm, uc_m, AlMap{});
        const auto pure_fn = al_and(
          (!al_truthy(impure)),
          [&]() -> AlVal {
            return xa_air_r4sc_all_init_stores_p(al_map_keys(st_m), cm_ps);
          }
        );
        const auto cm = xa_air_r4sc_filter(al_map_keys(raw_cm), raw_cm, uc_m, esc_v, pure_fn, AlMap{});
        if (al_len(cm) == int64_t{0}) {
          return fn;
        } else {
          const auto fw = xa_air_r4sc_fwd_rpo(rpo, blks, cm, idom, nb, AlMap{}, AlMap{}, AlMap{}, nullptr);
          const auto sub_m = al_nth(int64_t{1}, fw);
          const auto f1 = [&]() -> AlVal {
            if (!(al_truthy(al_nth(int64_t{2}, fw)))) {
              return fn;
            } else if ((al_len(sub_m) > int64_t{0}) && (!(al_truthy(xa_air_r2u_facts_clean_p(fn, blks, sub_m))))) {
              return fn;
            } else {
              const auto b1 = xa_air_r2_apply_edits(blks, int64_t{0}, nb, al_nth(int64_t{0}, fw), nullptr);
              const auto b2 = al_if((al_len(sub_m) == int64_t{0}), [&]() { return b1; }, [&]() { return xa_air_r4ss_sub_blks(b1, int64_t{0}, nb, sub_m, nullptr); });
              return xa_air_opt_l_fn_core(xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn, b2)));
            }
          }();
          const auto blks1 = xa_air_fn_blocks(f1);
          const auto nb1 = al_len(blks1);
          const auto sc1 = xa_air_r4sc_scan_blks(
            blks1,
            int64_t{0},
            nb1,
            AlMap{},
            AlMap{},
            nullptr,
            AlMap{},
            AlMap{},
            AlMap{},
            AlMap{}
          );
          const auto uc1 = al_nth(int64_t{0}, sc1);
          const auto raw1 = al_nth(int64_t{3}, sc1);
          const auto esc1 = xa_air_r4sc_prop_vb(
            al_map_keys(al_nth(int64_t{5}, sc1)),
            al_nth(int64_t{5}, sc1),
            al_nth(int64_t{6}, sc1),
            al_nth(int64_t{4}, sc1)
          );
          const auto cm1_ps = xa_air_r4sc_cm_p_set(al_map_keys(raw1), raw1, uc1, AlMap{});
          const auto pure1 = al_and(
            (!(al_truthy(al_nth(int64_t{2}, sc1)))),
            [&]() -> AlVal {
              return xa_air_r4sc_all_init_stores_p(al_map_keys(al_nth(int64_t{1}, sc1)), cm1_ps);
            }
          );
          const auto cm1 = xa_air_r4sc_filter(al_map_keys(raw1), raw1, uc1, esc1, pure1, AlMap{});
          const auto dead_p = xa_air_r4sc_dead_ps(al_map_keys(cm1), cm1, uc1, AlMap{});
          const auto dr = al_if((al_len(dead_p) == int64_t{0}), [&]() { return al_cons(blks1, nullptr); }, [&]() { return xa_air_r4sc_dce_blks(blks1, int64_t{0}, nb1, dead_p, nullptr, nullptr); });
          const auto f2 = al_if(al_truthy(al_tail(dr)), [&]() { return xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(f1, al_head(dr))); }, [&]() { return f1; });
          if (al_eq(f2, fn)) {
            return fn;
          } else {
            return xa_air_r4sc_rounds(f2, al_fx_sub(rem, int64_t{1}));
          }
        }
      }
    }
  }
}

[[nodiscard]] AlVal xa_air_opt_r4_sroa_cons_fn(auto fn) {
  const auto at = xa_air_fn_attrs(fn);
  if ((!al_truthy(xa_air_opt_loop_enabled_p(fn))) ||
    al_truthy(xa_air_v_has_attr_p(at, "ffi-export")) ||
    al_truthy(xa_air_v_has_attr_p(at, "wproof-body"))) {
    return fn;
  } else {
    return xa_air_r4sc_rounds(fn, int64_t{4});
  }
}

/// Clone `fn` specialized to constant `(l1 = ka, l2 = kb)` and simplify with `fn-core + cfg-dce + sroa-cons`!
/// Returns the simplified specialized `air-fn` (with all blocks renamed by `sfx`), or nil if too large.
// local
[[nodiscard]] AlVal xa_air_r4en_del_params(auto ps, auto m) {
  if (al_is_null(ps)) {
    return m;
  } else {
    return xa_air_r4en_del_params(al_tail(ps), al_del(m, xa_air_v_param_name(al_head(ps))));
  }
}

// local
[[nodiscard]] AlVal xa_air_r4en_spec_case(auto fn, auto l1_nm, auto l2_nm, int64_t ka, int64_t kb, auto base_sfx, auto vt, auto bi) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  const auto b0 = al_at_c<0>(blocks);
  const auto iv0 = xa_air_blk_insts(b0);
  const auto iv0b = xa_air_r4en_sub_b0(iv0, int64_t{0}, al_len(iv0), l1_nm, l2_nm, ka, kb, nullptr);
  const auto nb0 = xa_air_mk_blk(
    int64_t{0},
    xa_air_blk_name(b0),
    xa_air_blk_params(b0),
    iv0b,
    xa_air_blk_term(b0),
    xa_air_blk_attrs(b0)
  );
  const auto b1 = xa_air_r2_apply_edits(blocks, int64_t{0}, nb, al_put(AlMap{}, int64_t{0}, nb0), nullptr);
  const auto f0 = xa_air_opt_l_fn_core(xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn, b1)));
  const auto f1 = xa_air_opt_l_fn_core(xa_air_opt_r4_sroa_cons_fn(xa_air_r2j_loop(f0, int64_t{48})));
  const auto blks2 = xa_air_fn_blocks(f1);
  const auto nb2 = al_len(blks2);
  if (nb2 > int64_t{28}) {
    return nullptr;
  } else {
    const auto bids = xa_air_r4en_range(int64_t{0}, nb2, nullptr);
    const auto ds = xa_air_r2eq_dset(bids, blks2, AlMap{}, AlMap{});
    const auto dset = xa_air_r4en_del_params(xa_air_blk_params(al_at_c<0>(blks2)), al_head(ds));
    const auto bset_n = al_tail(ds);
    const auto sfx = xa_air_r2_pick_sfx(base_sfx, al_map_keys(dset), al_map_keys(bset_n), vt, bi, int64_t{0});
    const auto vren = xa_air_r2u_build_vren(al_map_keys(dset), sfx, AlMap{});
    return xa_air_r4en_ren_blks(blks2, int64_t{0}, nb2, vren, bset_n, sfx, nullptr);
  }
}

// local
[[nodiscard]] AlVal xa_air_r4en_range(int64_t i, int64_t n, auto acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    return xa_air_r4en_range(al_fx_add(i, int64_t{1}), n, al_cons(i, acc));
  }
}

// local
[[nodiscard]] AlVal xa_air_r4en_sub_b0(std::vector<AlVal> iv, int64_t i, int64_t n, auto l1, auto l2, int64_t ka, int64_t kb, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto d = xa_air_r4_one_dst(ins);
    if (al_equal(d, l1)) {
      return xa_air_r4en_sub_b0(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        l1,
        l2,
        ka,
        kb,
        al_cons(xa_air_mk_inst(
          al_list(al_list(l1, "i64")),
          "l.add",
          al_list(al_list(al_sym("imm-i"), ka), al_list(al_sym("imm-i"), int64_t{0})),
          nullptr,
          nullptr,
          nullptr
        ), acc)
      );
    } else if (al_equal(d, l2)) {
      return xa_air_r4en_sub_b0(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        l1,
        l2,
        ka,
        kb,
        al_cons(xa_air_mk_inst(
          al_list(al_list(l2, "i64")),
          "l.add",
          al_list(al_list(al_sym("imm-i"), kb), al_list(al_sym("imm-i"), int64_t{0})),
          nullptr,
          nullptr,
          nullptr
        ), acc)
      );
    } else {
      return xa_air_r4en_sub_b0(iv, al_fx_add(i, int64_t{1}), n, l1, l2, ka, kb, al_cons(ins, acc));
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r4en_ren_blks(std::vector<AlVal> blks, int64_t b, int64_t nb, auto vren, auto bset_n, auto sfx, auto acc) {
  if (b >= nb) {
    return al_reverse(acc);
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto bnm = al_cat(al_str(xa_air_blk_name(blk)), sfx);
    const auto ps1 = al_if((b == int64_t{0}), [&]() { return nullptr; }, [&]() { return xa_air_r4ml_ren_params(xa_air_blk_params(blk), vren, nullptr); });
    const auto iv1 = xa_air_r2u_ren_insts(
      xa_air_blk_insts(blk),
      int64_t{0},
      al_len(xa_air_blk_insts(blk)),
      vren,
      bset_n,
      "",
      "",
      sfx,
      nullptr
    );
    const auto tm = xa_air_blk_term(blk);
    const auto tm1 = xa_air_mk_term(
      xa_air_term_op(tm),
      xa_air_r2u_ren_ops(xa_air_term_args(tm), vren, bset_n, "", "", sfx, nullptr),
      xa_air_term_src(tm),
      xa_air_term_attrs(tm)
    );
    return xa_air_r4en_ren_blks(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      vren,
      bset_n,
      sfx,
      al_cons(xa_air_mk_blk(int64_t{-1}, bnm, ps1, iv1, tm1, xa_air_blk_attrs(blk)), acc)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r4en_call_free_p(std::vector<AlVal> blks, int64_t b, int64_t nb) {
  if (b >= nb) {
    return true;
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto at = xa_air_blk_attrs(blk);
    const auto iv = xa_air_blk_insts(blk);
    const auto tm = xa_air_blk_term(blk);
    const auto top = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
    if (al_truthy(xa_air_v_has_attr_p(at, "loop-header")) ||
      al_truthy(xa_air_v_has_attr_p(at, "handler")) ||
      al_equal(top, "tailcall") ||
      al_equal(top, "tailcall.ind") ||
      (!(al_truthy(xa_air_r4ml_insts_ok(iv, int64_t{0}, al_len(iv)))))) {
      return nullptr;
    } else {
      return xa_air_r4en_call_free_p(blks, al_fx_add(b, int64_t{1}), nb);
    }
  }
}

/// Specialize a call-free, loop-free function whose `b0` (with 0 preds) begins with `l1=(l.val.bits p0),
/// l2=(l.val.bits p1), l3=(l.add l1 l2), l5=(l.sub (i 24) l3)` onto the 6 permutation pairs with exact fallback.
[[nodiscard]] AlVal xa_air_opt_r4_split_enum_fn(auto fn) {
  const auto blks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blks);
  const auto b0 = al_at_c<0>(blks);
  const auto iv0 = xa_air_blk_insts(b0);
  const auto bi = xa_air_fn_blkidx(fn);
  const auto vt = xa_air_fn_valtbl(fn);
  const auto pri = xa_air_opt_blks_pri(blks, bi);
  const auto preds_m = al_nth(int64_t{0}, pri);
  const auto it = xa_air_dbp_inst_tgts_blks(blks, int64_t{0}, nb, AlMap{});
  if ((!al_truthy(xa_air_opt_loop_enabled_p(fn))) ||
    (nb < int64_t{12}) ||
    (nb > int64_t{96}) ||
    (al_len(iv0) < int64_t{4}) ||
    al_is_pair(al_get(preds_m, int64_t{0})) ||
    al_has(it, al_str(xa_air_blk_name(b0))) ||
    (!(al_truthy(xa_air_r4_no_reg_p(blks, int64_t{0}, nb)))) ||
    (!(al_truthy(xa_air_r4en_call_free_p(blks, int64_t{0}, nb))))) {
    return fn;
  } else {
    const auto i0 = al_at_c<0>(iv0);
    const auto i1 = al_at_c<1>(iv0);
    const auto i2 = al_at_c<2>(iv0);
    const auto i3 = al_at_c<3>(iv0);
    const auto l1 = xa_air_r4_one_dst(i0);
    const auto l2 = xa_air_r4_one_dst(i1);
    const auto l3 = xa_air_r4_one_dst(i2);
    const auto l5 = xa_air_r4_one_dst(i3);
    if (!((!al_is_null(l1)) &&
      (!al_is_null(l2)) &&
      (!al_is_null(l3)) &&
      (!al_is_null(l5)) &&
      al_is_null(xa_air_inst_facts(i0)) &&
      al_is_null(xa_air_inst_facts(i1)) &&
      al_equal(al_str(xa_air_inst_op(i0)), "l.val.bits") &&
      al_equal(al_str(xa_air_inst_op(i1)), "l.val.bits") &&
      al_equal(al_str(xa_air_inst_op(i2)), "l.add") &&
      al_equal(al_str(xa_air_inst_op(i3)), "l.sub") &&
      (xa_list_len(xa_air_inst_args(i2)) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, xa_air_inst_args(i2))), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, xa_air_inst_args(i2))), l1) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, xa_air_inst_args(i2))), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, xa_air_inst_args(i2))), l2) &&
      (xa_list_len(xa_air_inst_args(i3)) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, xa_air_inst_args(i3))), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, xa_air_inst_args(i3))), int64_t{24}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, xa_air_inst_args(i3))), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, xa_air_inst_args(i3))), l3))) {
      return fn;
    } else {
      const auto c01 = xa_air_r4en_spec_case(fn, l1, l2, int64_t{0}, int64_t{8}, "_e01_", vt, bi);
      const auto c02 = al_if(al_is_null(c01), [&]() { return nullptr; }, [&]() { return xa_air_r4en_spec_case(fn, l1, l2, int64_t{0}, int64_t{16}, "_e02_", vt, bi); });
      const auto c10 = al_if(al_is_null(c02), [&]() { return nullptr; }, [&]() { return xa_air_r4en_spec_case(fn, l1, l2, int64_t{8}, int64_t{0}, "_e10_", vt, bi); });
      const auto c12 = al_if(al_is_null(c10), [&]() { return nullptr; }, [&]() { return xa_air_r4en_spec_case(fn, l1, l2, int64_t{8}, int64_t{16}, "_e12_", vt, bi); });
      const auto c20 = al_if(al_is_null(c12), [&]() { return nullptr; }, [&]() { return xa_air_r4en_spec_case(fn, l1, l2, int64_t{16}, int64_t{0}, "_e20_", vt, bi); });
      const auto c21 = al_if(al_is_null(c20), [&]() { return nullptr; }, [&]() { return xa_air_r4en_spec_case(fn, l1, l2, int64_t{16}, int64_t{8}, "_e21_", vt, bi); });
      if (al_is_null(c21)) {
        return fn;
      } else {
        const auto fb_nm = xa_air_opt_loop_fresh_blk("_r4efb_", "", int64_t{0}, bi, AlMap{});
        const auto tk0 = al_put(AlMap{}, fb_nm, true);
        const auto d0_nm = xa_air_opt_loop_fresh_blk("_r4ed0_", "", int64_t{0}, bi, tk0);
        const auto tk1 = al_put(tk0, d0_nm, true);
        const auto d1_nm = xa_air_opt_loop_fresh_blk("_r4ed1_", "", int64_t{0}, bi, tk1);
        const auto tk2 = al_put(tk1, d1_nm, true);
        const auto d2_nm = xa_air_opt_loop_fresh_blk("_r4ed2_", "", int64_t{0}, bi, tk2);
        const auto tk3 = al_put(tk2, d2_nm, true);
        const auto d1b_nm = xa_air_opt_loop_fresh_blk("_r4ed1b_", "", int64_t{0}, bi, tk3);
        const auto tk4 = al_put(tk3, d1b_nm, true);
        const auto d2b_nm = xa_air_opt_loop_fresh_blk("_r4ed2b_", "", int64_t{0}, bi, tk4);
        const auto tk5 = al_put(tk4, d2b_nm, true);
        const auto d2c_nm = xa_air_opt_loop_fresh_blk("_r4ed2c_", "", int64_t{0}, bi, tk5);
        const auto tk6 = al_put(tk5, d2c_nm, true);
        const auto d3c_nm = xa_air_opt_loop_fresh_blk("_r4ed3c_", "", int64_t{0}, bi, tk6);
        const auto tk7 = al_put(tk6, d3c_nm, true);
        const auto d4c_nm = xa_air_opt_loop_fresh_blk("_r4ed4c_", "", int64_t{0}, bi, tk7);
        const auto k0 = xa_air_opt_loop_fresh_blk("_r4ek_", "", int64_t{0}, vt, AlMap{});
        const auto vk0 = al_put(AlMap{}, k0, true);
        const auto k1 = xa_air_opt_loop_fresh_blk("_r4ek_", "", int64_t{1}, vt, vk0);
        const auto vk1 = al_put(vk0, k1, true);
        const auto k2 = xa_air_opt_loop_fresh_blk("_r4ek_", "", int64_t{2}, vt, vk1);
        const auto vk2 = al_put(vk1, k2, true);
        const auto k3 = xa_air_opt_loop_fresh_blk("_r4ek_", "", int64_t{3}, vt, vk2);
        const auto vk3 = al_put(vk2, k3, true);
        const auto k4 = xa_air_opt_loop_fresh_blk("_r4ek_", "", int64_t{4}, vt, vk3);
        const auto vk4 = al_put(vk3, k4, true);
        const auto k5 = xa_air_opt_loop_fresh_blk("_r4ek_", "", int64_t{5}, vt, vk4);
        const auto vk5 = al_put(vk4, k5, true);
        const auto k6 = xa_air_opt_loop_fresh_blk("_r4ek_", "", int64_t{6}, vt, vk5);
        const auto vk6 = al_put(vk5, k6, true);
        const auto k7 = xa_air_opt_loop_fresh_blk("_r4ek_", "", int64_t{7}, vt, vk6);
        const auto vk7 = al_put(vk6, k7, true);
        const auto k8 = xa_air_opt_loop_fresh_blk("_r4ek_", "", int64_t{8}, vt, vk7);
        const auto fb_iv = xa_air_r1_vec_slice(iv0, int64_t{2}, al_len(iv0), nullptr);
        const auto fb_blk = xa_air_mk_blk(int64_t{-1}, fb_nm, nullptr, fb_iv, xa_air_blk_term(b0), al_list("cold"));
        const auto b0_new = xa_air_mk_blk(
          int64_t{0},
          xa_air_blk_name(b0),
          xa_air_blk_params(b0),
          xa_air_list_to_vec(
            al_list(
              i0,
              i1,
              xa_air_mk_inst(
                al_list(al_list(k0, "b1")),
                "l.eq",
                al_list(al_list(al_sym("var"), l1), al_list(al_sym("imm-i"), int64_t{0})),
                nullptr,
                nullptr,
                nullptr
              )
            )
          ),
          xa_air_mk_term(
            "br",
            al_list(
              al_list(al_sym("var"), k0),
              al_list(al_sym("blk-ref"), d0_nm, nullptr),
              al_list(al_sym("blk-ref"), d1_nm, nullptr)
            ),
            nullptr,
            nullptr
          ),
          xa_air_blk_attrs(b0)
        );
        const auto e01 = al_str(xa_air_blk_name(al_head(c01)));
        const auto e02 = al_str(xa_air_blk_name(al_head(c02)));
        const auto e10 = al_str(xa_air_blk_name(al_head(c10)));
        const auto e12 = al_str(xa_air_blk_name(al_head(c12)));
        const auto e20 = al_str(xa_air_blk_name(al_head(c20)));
        const auto e21 = al_str(xa_air_blk_name(al_head(c21)));
        const auto bd0 = xa_air_mk_blk(
          int64_t{-1},
          d0_nm,
          nullptr,
          xa_air_list_to_vec(
            al_list(
              xa_air_mk_inst(
                al_list(al_list(k1, "b1")),
                "l.eq",
                al_list(al_list(al_sym("var"), l2), al_list(al_sym("imm-i"), int64_t{8})),
                nullptr,
                nullptr,
                nullptr
              )
            )
          ),
          xa_air_mk_term(
            "br",
            al_list(
              al_list(al_sym("var"), k1),
              al_list(al_sym("blk-ref"), e01, nullptr),
              al_list(al_sym("blk-ref"), d1b_nm, nullptr)
            ),
            nullptr,
            nullptr
          ),
          nullptr
        );
        const auto bd1b = xa_air_mk_blk(
          int64_t{-1},
          d1b_nm,
          nullptr,
          xa_air_list_to_vec(
            al_list(
              xa_air_mk_inst(
                al_list(al_list(k2, "b1")),
                "l.eq",
                al_list(al_list(al_sym("var"), l2), al_list(al_sym("imm-i"), int64_t{16})),
                nullptr,
                nullptr,
                nullptr
              )
            )
          ),
          xa_air_mk_term(
            "br",
            al_list(
              al_list(al_sym("var"), k2),
              al_list(al_sym("blk-ref"), e02, nullptr),
              al_list(al_sym("blk-ref"), fb_nm, nullptr)
            ),
            nullptr,
            nullptr
          ),
          nullptr
        );
        const auto bd1 = xa_air_mk_blk(
          int64_t{-1},
          d1_nm,
          nullptr,
          xa_air_list_to_vec(
            al_list(
              xa_air_mk_inst(
                al_list(al_list(k3, "b1")),
                "l.eq",
                al_list(al_list(al_sym("var"), l1), al_list(al_sym("imm-i"), int64_t{8})),
                nullptr,
                nullptr,
                nullptr
              )
            )
          ),
          xa_air_mk_term(
            "br",
            al_list(
              al_list(al_sym("var"), k3),
              al_list(al_sym("blk-ref"), d2_nm, nullptr),
              al_list(al_sym("blk-ref"), d2b_nm, nullptr)
            ),
            nullptr,
            nullptr
          ),
          nullptr
        );
        const auto bd2 = xa_air_mk_blk(
          int64_t{-1},
          d2_nm,
          nullptr,
          xa_air_list_to_vec(
            al_list(
              xa_air_mk_inst(
                al_list(al_list(k4, "b1")),
                "l.eq",
                al_list(al_list(al_sym("var"), l2), al_list(al_sym("imm-i"), int64_t{0})),
                nullptr,
                nullptr,
                nullptr
              )
            )
          ),
          xa_air_mk_term(
            "br",
            al_list(
              al_list(al_sym("var"), k4),
              al_list(al_sym("blk-ref"), e10, nullptr),
              al_list(al_sym("blk-ref"), d2c_nm, nullptr)
            ),
            nullptr,
            nullptr
          ),
          nullptr
        );
        const auto bd2c = xa_air_mk_blk(
          int64_t{-1},
          d2c_nm,
          nullptr,
          xa_air_list_to_vec(
            al_list(
              xa_air_mk_inst(
                al_list(al_list(k5, "b1")),
                "l.eq",
                al_list(al_list(al_sym("var"), l2), al_list(al_sym("imm-i"), int64_t{16})),
                nullptr,
                nullptr,
                nullptr
              )
            )
          ),
          xa_air_mk_term(
            "br",
            al_list(
              al_list(al_sym("var"), k5),
              al_list(al_sym("blk-ref"), e12, nullptr),
              al_list(al_sym("blk-ref"), fb_nm, nullptr)
            ),
            nullptr,
            nullptr
          ),
          nullptr
        );
        const auto bd2b = xa_air_mk_blk(
          int64_t{-1},
          d2b_nm,
          nullptr,
          xa_air_list_to_vec(
            al_list(
              xa_air_mk_inst(
                al_list(al_list(k6, "b1")),
                "l.eq",
                al_list(al_list(al_sym("var"), l1), al_list(al_sym("imm-i"), int64_t{16})),
                nullptr,
                nullptr,
                nullptr
              )
            )
          ),
          xa_air_mk_term(
            "br",
            al_list(
              al_list(al_sym("var"), k6),
              al_list(al_sym("blk-ref"), d3c_nm, nullptr),
              al_list(al_sym("blk-ref"), fb_nm, nullptr)
            ),
            nullptr,
            nullptr
          ),
          nullptr
        );
        const auto bd3c = xa_air_mk_blk(
          int64_t{-1},
          d3c_nm,
          nullptr,
          xa_air_list_to_vec(
            al_list(
              xa_air_mk_inst(
                al_list(al_list(k7, "b1")),
                "l.eq",
                al_list(al_list(al_sym("var"), l2), al_list(al_sym("imm-i"), int64_t{0})),
                nullptr,
                nullptr,
                nullptr
              )
            )
          ),
          xa_air_mk_term(
            "br",
            al_list(
              al_list(al_sym("var"), k7),
              al_list(al_sym("blk-ref"), e20, nullptr),
              al_list(al_sym("blk-ref"), d4c_nm, nullptr)
            ),
            nullptr,
            nullptr
          ),
          nullptr
        );
        const auto bd4c = xa_air_mk_blk(
          int64_t{-1},
          d4c_nm,
          nullptr,
          xa_air_list_to_vec(
            al_list(
              xa_air_mk_inst(
                al_list(al_list(k8, "b1")),
                "l.eq",
                al_list(al_list(al_sym("var"), l2), al_list(al_sym("imm-i"), int64_t{8})),
                nullptr,
                nullptr,
                nullptr
              )
            )
          ),
          xa_air_mk_term(
            "br",
            al_list(
              al_list(al_sym("var"), k8),
              al_list(al_sym("blk-ref"), e21, nullptr),
              al_list(al_sym("blk-ref"), fb_nm, nullptr)
            ),
            nullptr,
            nullptr
          ),
          nullptr
        );
        const auto orig_tail = xa_air_r1_vec_slice(blks, int64_t{1}, nb, nullptr);
        const auto all_extra = xa_append_fast(
          al_list(bd0, bd1b, bd1, bd2, bd2c, bd2b, bd3c, bd4c),
          xa_append_fast(
            c01,
            xa_append_fast(
              c02,
              xa_append_fast(
                c10,
                xa_append_fast(c12, xa_append_fast(c20, xa_append_fast(c21, al_list(fb_blk))))
              )
            )
          )
        );
        const auto b_all = xa_air_list_to_vec(
          al_cons(b0_new, xa_append_fast(
            all_extra,
            al_reverse(xa_air_opt_gvn_prefix(orig_tail, int64_t{0}, al_len(orig_tail), nullptr))
          ))
        );
        return xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn, b_all));
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r4dp_has_abi_p(auto attrs) {
  if (al_is_null(attrs)) {
    return nullptr;
  } else if (al_is_pair(al_head(attrs)) && al_equal(al_str(al_head(al_head(attrs))), "abi")) {
    return true;
  } else {
    return xa_air_r4dp_has_abi_p(al_tail(attrs));
  }
}

// local
[[nodiscard]] AlVal xa_air_r4dp_find_dead_param(auto fn, auto ps, std::vector<AlVal> blks, int64_t nb, int64_t idx) {
  if (al_is_null(ps)) {
    return int64_t{-1};
  } else {
    const auto p = al_head(ps);
    const auto pnm = xa_air_v_param_name(p);
    if ((idx > int64_t{0}) &&
      (!(al_truthy(xa_air_r4jp_uses_in_p(xa_air_r4en_range(int64_t{0}, nb, nullptr), blks, pnm)))) &&
      al_truthy(xa_air_r2u_facts_clean_p(fn, blks, al_put(AlMap{}, pnm, true)))) {
      return idx;
    } else {
      return xa_air_r4dp_find_dead_param(fn, al_tail(ps), blks, nb, al_fx_add(idx, int64_t{1}));
    }
  }
}

/// Verify EVERY `call` and `tailcall` across `fns` to `nm` has exact arity `np` (and optionally var arg at `req-var-idx`).
// local
[[nodiscard]] AlVal xa_air_r4dp_callers_arity_ok(auto fns, auto nm, int64_t np, int64_t req_var_idx, auto skip_nm) {
  if (al_is_null(fns)) {
    return true;
  } else {
    const auto fn = al_head(fns);
    const auto blks = xa_air_fn_blocks(fn);
    if ((!al_is_null(skip_nm)) && al_equal(al_str(xa_air_fn_name(fn)), skip_nm)) {
      return xa_air_r4dp_callers_arity_ok(al_tail(fns), nm, np, req_var_idx, skip_nm);
    } else if (al_truthy(xa_air_r4dp_blks_arity_ok(blks, int64_t{0}, al_len(blks), nm, np, req_var_idx))) {
      return xa_air_r4dp_callers_arity_ok(al_tail(fns), nm, np, req_var_idx, skip_nm);
    } else {
      return nullptr;
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r4dp_blks_arity_ok(std::vector<AlVal> blks, int64_t b, int64_t nb, auto nm, int64_t np, int64_t req_var_idx) {
  if (b >= nb) {
    return true;
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto tm = xa_air_blk_term(blk);
    const auto tm_ok = [&]() -> AlVal {
      if ((!al_is_null(tm)) &&
        al_equal(al_str(xa_air_term_op(tm)), "tailcall") &&
        al_is_pair(xa_air_term_args(tm)) &&
        al_eq(xa_air_v_op_tag(al_head(xa_air_term_args(tm))), al_sym("imm-sym")) &&
        al_equal(al_str(xa_air_v_op_arg1(al_head(xa_air_term_args(tm)))), nm)) {
        const auto as = al_tail(xa_air_term_args(tm));
        return ((xa_list_len(as) == np) &&
          ((req_var_idx < int64_t{0}) ||
            al_eq(xa_air_v_op_tag(al_nth(req_var_idx, as)), al_sym("var"))));
      } else {
        return true;
      }
    }();
    if (al_truthy(tm_ok) &&
      al_truthy(xa_air_r4dp_iv_arity_ok(iv, int64_t{0}, al_len(iv), nm, np, req_var_idx))) {
      return xa_air_r4dp_blks_arity_ok(blks, al_fx_add(b, int64_t{1}), nb, nm, np, req_var_idx);
    } else {
      return nullptr;
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r4dp_iv_arity_ok(std::vector<AlVal> iv, int64_t i, int64_t n, auto nm, int64_t np, int64_t req_var_idx) {
  if (i >= n) {
    return true;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    if (al_equal(op, "call") &&
      al_is_pair(as) &&
      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("imm-sym")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_head(as))), nm)) {
      const auto cargs = al_tail(as);
      if ((xa_list_len(cargs) == np) &&
        ((req_var_idx < int64_t{0}) ||
          al_eq(xa_air_v_op_tag(al_nth(req_var_idx, cargs)), al_sym("var")))) {
        return xa_air_r4dp_iv_arity_ok(iv, al_fx_add(i, int64_t{1}), n, nm, np, req_var_idx);
      } else {
        return nullptr;
      }
    } else {
      return xa_air_r4dp_iv_arity_ok(iv, al_fx_add(i, int64_t{1}), n, nm, np, req_var_idx);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r4dp_collect(auto all_fns, auto fns, auto ptw_m, auto bad_m, auto dp_m) {
  if (al_is_null(fns)) {
    return dp_m;
  } else {
    const auto fn = al_head(fns);
    const auto nm = al_str(xa_air_fn_name(fn));
    const auto at = xa_air_fn_attrs(fn);
    const auto ps = xa_air_fn_params(fn);
    const auto blks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blks);
    if ((!(al_has(ptw_m, nm))) ||
      al_has(bad_m, nm) ||
      (!al_truthy(xa_air_opt_loop_enabled_p(fn))) ||
      al_truthy(xa_air_v_has_attr_p(at, "raw-mv")) ||
      al_truthy(xa_air_v_has_attr_p(at, "ffi-export")) ||
      al_truthy(xa_air_r4dp_has_abi_p(at)) ||
      (!(xa_list_len(xa_air_fn_rets(fn)) == int64_t{1})) ||
      (xa_list_len(ps) < int64_t{2})) {
      return xa_air_r4dp_collect(all_fns, al_tail(fns), ptw_m, bad_m, dp_m);
    } else {
      const auto bi = xa_air_fn_blkidx(fn);
      const auto preds_m = al_nth(int64_t{0}, xa_air_opt_blks_pri(blks, bi));
      const auto it = xa_air_dbp_inst_tgts_blks(blks, int64_t{0}, nb, AlMap{});
      const auto b0_ok = (al_is_null(al_get(preds_m, int64_t{0})) &&
        (!(al_has(it, al_str(xa_air_blk_name(al_at_c<0>(blks)))))));
      const auto di = al_if(al_truthy(b0_ok), [&]() { return xa_air_r4dp_find_dead_param(fn, ps, blks, nb, int64_t{0}); }, [&]() { return int64_t{-1}; });
      const auto dp1 = [&]() -> AlVal {
        if ((di > int64_t{0}) &&
          al_truthy(xa_air_r4dp_callers_arity_ok(all_fns, nm, xa_list_len(ps), int64_t{-1}, nullptr))) {
          return al_put(dp_m, nm, al_cons(di, xa_list_len(ps)));
        } else {
          return dp_m;
        }
      }();
      return xa_air_r4dp_collect(all_fns, al_tail(fns), ptw_m, bad_m, dp1);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r4dp_rw_iv(std::vector<AlVal> iv, int64_t i, int64_t n, auto dp_m, auto acc, auto chg) {
  if (i >= n) {
    return al_cons(al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return iv; }), chg);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    if (al_equal(op, "call") &&
      al_is_pair(as) &&
      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("imm-sym"))) {
      const auto cnm = al_str(xa_air_v_op_arg1(al_head(as)));
      const auto dp = al_get(dp_m, cnm);
      const auto cargs = al_tail(as);
      const auto hit_dp = ((!al_is_null(dp)) && (xa_list_len(cargs) == al_tail(dp)));
      const auto ins1 = [&]() -> AlVal {
        if (al_truthy(hit_dp)) {
          return xa_air_mk_inst(
            xa_air_inst_dsts(ins),
            op,
            al_cons(al_head(as), xa_air_r4d2_drop_nth(cargs, al_head(dp), int64_t{0}, nullptr)),
            xa_air_inst_facts(ins),
            xa_air_inst_src(ins),
            xa_air_inst_attrs(ins)
          );
        } else {
          return ins;
        }
      }();
      return xa_air_r4dp_rw_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        dp_m,
        al_cons(ins1, acc),
        al_or(chg, [&]() -> AlVal { return hit_dp; })
      );
    } else {
      return xa_air_r4dp_rw_iv(iv, al_fx_add(i, int64_t{1}), n, dp_m, al_cons(ins, acc), chg);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r4dp_rw_blks(std::vector<AlVal> blks, int64_t b, int64_t nb, auto dp_m, auto acc, auto chg) {
  if (b >= nb) {
    return al_cons(al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return blks; }), chg);
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto tm = xa_air_blk_term(blk);
    const auto r = xa_air_r4dp_rw_iv(
      xa_air_blk_insts(blk),
      int64_t{0},
      al_len(xa_air_blk_insts(blk)),
      dp_m,
      nullptr,
      nullptr
    );
    const auto t_hit = al_and(
      (!al_is_null(tm)),
      [&]() -> AlVal {
        return al_and(
          al_equal(al_str(xa_air_term_op(tm)), "tailcall"),
          [&]() -> AlVal {
            return al_and(
              al_is_pair(xa_air_term_args(tm)),
              [&]() -> AlVal {
                return al_and(
                  al_eq(xa_air_v_op_tag(al_head(xa_air_term_args(tm))), al_sym("imm-sym")),
                  [&]() -> AlVal {
                    return [&]() -> AlVal {
                      const auto cnm = al_str(xa_air_v_op_arg1(al_head(xa_air_term_args(tm))));
                      const auto dp = al_get(dp_m, cnm);
                      return ((!al_is_null(dp)) && (xa_list_len(al_tail(xa_air_term_args(tm))) == al_tail(dp)));
                    }();
                  }
                );
              }
            );
          }
        );
      }
    );
    const auto tm1 = [&]() -> AlVal {
      if (al_truthy(t_hit)) {
        const auto tas = xa_air_term_args(tm);
        const auto dp = al_get(dp_m, al_str(xa_air_v_op_arg1(al_head(tas))));
        return xa_air_mk_term(
          "tailcall",
          al_cons(al_head(tas), xa_air_r4d2_drop_nth(al_tail(tas), al_head(dp), int64_t{0}, nullptr)),
          xa_air_term_src(tm),
          xa_air_term_attrs(tm)
        );
      } else {
        return tm;
      }
    }();
    const auto bchg = al_or(al_tail(r), [&]() -> AlVal { return t_hit; });
    const auto nbk = [&]() -> AlVal {
      if (al_truthy(bchg)) {
        return xa_air_mk_blk(
          b,
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          al_head(r),
          tm1,
          xa_air_blk_attrs(blk)
        );
      } else {
        return blk;
      }
    }();
    return xa_air_r4dp_rw_blks(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      dp_m,
      al_cons(nbk, acc),
      al_or(chg, [&]() -> AlVal { return bchg; })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r4dp_rw_fn(auto fn, auto dp_m) {
  const auto nm = al_str(xa_air_fn_name(fn));
  const auto dp = al_get(dp_m, nm);
  const auto blks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blks);
  const auto r = xa_air_r4dp_rw_blks(blks, int64_t{0}, nb, dp_m, nullptr, nullptr);
  const auto b1 = al_head(r);
  const auto ps1 = al_if((!al_is_null(dp)), [&]() { return xa_air_r4d2_drop_nth(xa_air_fn_params(fn), al_head(dp), int64_t{0}, nullptr); }, [&]() { return xa_air_fn_params(fn); });
  const auto b2 = [&]() -> AlVal {
    if (!al_is_null(dp)) {
      const auto e0 = al_at_c<0>(b1);
      const auto ne0 = xa_air_mk_blk(
        int64_t{0},
        xa_air_blk_name(e0),
        ps1,
        xa_air_blk_insts(e0),
        xa_air_blk_term(e0),
        xa_air_blk_attrs(e0)
      );
      return xa_air_r2_apply_edits(b1, int64_t{0}, nb, al_put(AlMap{}, int64_t{0}, ne0), nullptr);
    } else {
      return b1;
    }
  }();
  if (al_is_null(dp) && (!al_truthy(al_tail(r)))) {
    return fn;
  } else {
    const auto f1 = xa_air_mk_fn(
      xa_air_fn_name(fn),
      ps1,
      xa_air_fn_rets(fn),
      xa_air_fn_effects(fn),
      xa_air_fn_caps(fn),
      b2,
      AlMap{},
      nullptr,
      AlMap{},
      xa_air_fn_attrs(fn)
    );
    return xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(f1, b2));
  }
}

// local
[[nodiscard]] AlVal xa_air_r4dp_map_fns(auto fns, auto dp_m, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    return xa_air_r4dp_map_fns(
      al_tail(fns),
      dp_m,
      al_cons(xa_air_r4dp_rw_fn(al_head(fns), dp_m), acc)
    );
  }
}

/// Collect every function symbol appearing anywhere other than as the direct callee of a `call`/`tailcall` (fail-closed!).
// local
[[nodiscard]] AlVal xa_air_r4dp_bad_ops(auto ops, auto wl, auto m) {
  if (al_is_null(ops)) {
    if (al_is_null(wl)) {
      return m;
    } else {
      return xa_air_r4dp_bad_ops(al_head(wl), al_tail(wl), m);
    }
  } else {
    const auto a = al_head(ops);
    const auto tg = xa_air_v_op_tag(a);
    if (al_eq(tg, al_sym("imm-sym"))) {
      return xa_air_r4dp_bad_ops(al_tail(ops), wl, al_put(m, al_str(xa_air_v_op_arg1(a)), true));
    } else if (al_eq(tg, al_sym("blk-ref"))) {
      return xa_air_r4dp_bad_ops(xa_air_v_op_arg2(a), al_cons(al_tail(ops), wl), m);
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      return xa_air_r4dp_bad_ops(al_list(al_nth(int64_t{2}, a)), al_cons(al_tail(ops), wl), m);
    } else {
      return xa_air_r4dp_bad_ops(al_tail(ops), wl, m);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r4dp_bad_iv(std::vector<AlVal> iv, int64_t i, int64_t n, auto m) {
  if (i >= n) {
    return m;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto ops = [&]() -> AlVal {
      if (al_equal(op, "call") &&
        al_is_pair(as) &&
        al_eq(xa_air_v_op_tag(al_head(as)), al_sym("imm-sym"))) {
        return al_tail(as);
      } else {
        return as;
      }
    }();
    return xa_air_r4dp_bad_iv(
      iv,
      al_fx_add(i, int64_t{1}),
      n,
      xa_air_r4dp_bad_ops(ops, nullptr, m)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r4dp_bad_blks(std::vector<AlVal> blks, int64_t b, int64_t nb, auto m) {
  if (b >= nb) {
    return m;
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto tm = xa_air_blk_term(blk);
    const auto m1 = xa_air_r4dp_bad_iv(xa_air_blk_insts(blk), int64_t{0}, al_len(xa_air_blk_insts(blk)), m);
    const auto tops = [&]() -> AlVal {
      if (al_is_null(tm)) {
        return nullptr;
      } else {
        const auto as = xa_air_term_args(tm);
        if (al_equal(al_str(xa_air_term_op(tm)), "tailcall") &&
          al_is_pair(as) &&
          al_eq(xa_air_v_op_tag(al_head(as)), al_sym("imm-sym"))) {
          return al_tail(as);
        } else {
          return as;
        }
      }
    }();
    return xa_air_r4dp_bad_blks(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_air_r4dp_bad_ops(tops, nullptr, m1)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r4dp_collect_bad(auto fns, auto m) {
  if (al_is_null(fns)) {
    return m;
  } else {
    const auto blks = xa_air_fn_blocks(al_head(fns));
    return xa_air_r4dp_collect_bad(
      al_tail(fns),
      xa_air_r4dp_bad_blks(blks, int64_t{0}, al_len(blks), m)
    );
  }
}

[[nodiscard]] AlVal xa_air_opt_r4_ptw_dead_ret_fns(auto fns) {
  const auto ptw_m = xa_air_r3_ptw_twins_map(fns);
  const auto bad_m = xa_air_r4dp_collect_bad(fns, AlMap{});
  const auto dp_m = xa_air_r4dp_collect(fns, fns, ptw_m, bad_m, AlMap{});
  if (al_len(dp_m) == int64_t{0}) {
    return fns;
  } else {
    return xa_air_r4dp_map_fns(fns, dp_m, nullptr);
  }
}

[[nodiscard]] AlVal xa_air_opt_r4_post_fn(auto fn) {
  if (!al_truthy(xa_air_opt_loop_enabled_p(fn))) {
    return fn;
  } else {
    const auto f0 = xa_air_opt_r4_sink_b0_cmp_fn(fn);
    const auto f1 = xa_air_opt_r4_push_jparam_fn(f0);
    const auto f2 = xa_air_opt_r4_rec_mv_leaf_fn(f1);
    const auto f3 = xa_air_opt_r4_simp_select_store_fn(f2);
    const auto f4 = xa_air_opt_r4_promote_loop_slot_fn(f3);
    const auto f5 = xa_air_opt_r4_i32_sar3_fn(f4);
    const auto f6 = xa_air_opt_r4_sroa_cons_fn(f5);
    return xa_air_opt_r5_post_fn(f6);
  }
}

// local
[[nodiscard]] AlVal xa_air_r4uf_param_safe_fix_p(auto p) {
  if ((!(al_equal(al_str(xa_air_v_param_type(p)), "val"))) || (xa_list_len(p) < int64_t{3})) {
    return nullptr;
  } else {
    return xa_air_r4uf_facts_ok(al_nth(int64_t{2}, p), nullptr, nullptr);
  }
}

// local
[[nodiscard]] AlVal xa_air_r4uf_facts_ok(auto fs, auto has_fix, auto has_rng) {
  if (al_is_null(fs)) {
    return al_and(has_fix, [&]() -> AlVal { return has_rng; });
  } else if (al_equal(al_str(al_head(fs)), "fix")) {
    return xa_air_r4uf_facts_ok(al_tail(fs), true, has_rng);
  } else if (al_is_pair(al_head(fs)) &&
    al_equal(al_str(al_head(al_head(fs))), "range") &&
    (xa_list_len(al_head(fs)) == int64_t{3}) &&
    al_truthy(xa_air_s3_fixnum_p(al_nth(int64_t{1}, al_head(fs)))) &&
    al_truthy(xa_air_s3_fixnum_p(al_nth(int64_t{2}, al_head(fs)))) &&
    (al_nth(int64_t{1}, al_head(fs)) >= int64_t{-1000000000000000LL}) &&
    (al_nth(int64_t{2}, al_head(fs)) <= int64_t{1000000000000000LL})) {
    return xa_air_r4uf_facts_ok(al_tail(fs), has_fix, true);
  } else {
    return xa_air_r4uf_facts_ok(al_tail(fs), has_fix, has_rng);
  }
}

// local
[[nodiscard]] AlVal xa_air_r4uf_cmp_op_p(std::string op) {
  return (al_equal(op, "l.ge") ||
    al_equal(op, "l.lt") ||
    al_equal(op, "l.le") ||
    al_equal(op, "l.gt") ||
    al_equal(op, "l.eq") ||
    al_equal(op, "l.ne"));
}

/// Check every instruction & terminator in `fn`: verify `vb` is used ONLY in `l.sar vb 3`, `cmp vb 8*m`, or `l.add vb 8*m`,
/// `add` result ONLY in `l.fix.word`, `fix.word` ONLY as arg `pidx` of self-call to `fname`, AND EVERY self-call in `fn`
/// has exact arity `np` with arg `pidx` in `fw-m` and ZERO self-`tailcall`s!
// local
[[nodiscard]] AlVal xa_air_r4uf_all_self_calls_ok(std::vector<AlVal> blks, int64_t b, int64_t nb, auto fname, int64_t pidx, int64_t np, auto fw_m) {
  if (b >= nb) {
    return true;
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto tm = xa_air_blk_term(blk);
    const auto self_tc = ((!al_is_null(tm)) &&
      al_equal(al_str(xa_air_term_op(tm)), "tailcall") &&
      al_is_pair(xa_air_term_args(tm)) &&
      al_eq(xa_air_v_op_tag(al_head(xa_air_term_args(tm))), al_sym("imm-sym")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_head(xa_air_term_args(tm)))), fname));
    if (al_truthy(self_tc) ||
      (!(al_truthy(xa_air_r4uf_iv_self_calls_ok(
        xa_air_blk_insts(blk),
        int64_t{0},
        al_len(xa_air_blk_insts(blk)),
        fname,
        pidx,
        np,
        fw_m
      ))))) {
      return nullptr;
    } else {
      return xa_air_r4uf_all_self_calls_ok(blks, al_fx_add(b, int64_t{1}), nb, fname, pidx, np, fw_m);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r4uf_iv_self_calls_ok(std::vector<AlVal> iv, int64_t i, int64_t n, auto fname, int64_t pidx, int64_t np, auto fw_m) {
  if (i >= n) {
    return true;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    if (al_equal(op, "call") &&
      al_is_pair(as) &&
      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("imm-sym")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_head(as))), fname)) {
      const auto cargs = al_tail(as);
      if ((xa_list_len(cargs) == np) &&
        al_eq(xa_air_v_op_tag(al_nth(pidx, cargs)), al_sym("var")) &&
        al_has(fw_m, xa_air_v_op_arg1(al_nth(pidx, cargs)))) {
        return xa_air_r4uf_iv_self_calls_ok(iv, al_fx_add(i, int64_t{1}), n, fname, pidx, np, fw_m);
      } else {
        return nullptr;
      }
    } else {
      return xa_air_r4uf_iv_self_calls_ok(iv, al_fx_add(i, int64_t{1}), n, fname, pidx, np, fw_m);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r4uf_check_vb(auto fn, std::vector<AlVal> blks, int64_t nb, auto fname, int64_t pidx, int64_t np, auto vb) {
  const auto a_res = xa_air_r4uf_scan_vb(blks, int64_t{0}, nb, vb, AlMap{}, AlMap{}, true);
  if ((!(al_truthy(al_nth(int64_t{0}, a_res)))) ||
    (!(al_truthy(xa_air_r2u_facts_clean_p(fn, blks, al_nth(int64_t{2}, a_res)))))) {
    return nullptr;
  } else {
    const auto add_m = al_nth(int64_t{1}, a_res);
    const auto f_res = xa_air_r4uf_scan_adds(blks, int64_t{0}, nb, add_m, AlMap{}, true);
    if (!al_truthy(al_head(f_res))) {
      return nullptr;
    } else {
      const auto fw_m = al_tail(f_res);
      if (al_truthy(xa_air_r4uf_scan_fws(blks, int64_t{0}, nb, fname, pidx, fw_m)) &&
        al_truthy(xa_air_r4uf_all_self_calls_ok(blks, int64_t{0}, nb, fname, pidx, np, fw_m)) &&
        al_truthy(xa_air_r2u_facts_clean_p(fn, blks, fw_m))) {
        return al_list(add_m, fw_m);
      } else {
        return nullptr;
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r4uf_scan_vb(std::vector<AlVal> blks, int64_t b, int64_t nb, auto vb, auto add_m, auto sar_m, auto ok) {
  if ((!al_truthy(ok)) || (b >= nb)) {
    return al_list(ok, add_m, sar_m);
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto tm = xa_air_blk_term(blk);
    if ((!al_is_null(tm)) && al_has(xa_air_r4_collect_vars_ops(xa_air_term_args(tm), AlMap{}), vb)) {
      return al_list(nullptr, add_m, sar_m);
    } else {
      const auto r = xa_air_r4uf_scan_vb_iv(
        xa_air_blk_insts(blk),
        int64_t{0},
        al_len(xa_air_blk_insts(blk)),
        vb,
        add_m,
        sar_m
      );
      return xa_air_r4uf_scan_vb(
        blks,
        al_fx_add(b, int64_t{1}),
        nb,
        vb,
        al_nth(int64_t{1}, r),
        al_nth(int64_t{2}, r),
        al_nth(int64_t{0}, r)
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r4uf_scan_vb_iv(std::vector<AlVal> iv, int64_t i, int64_t n, auto vb, auto add_m, auto sar_m) {
  if (i >= n) {
    return al_list(true, add_m, sar_m);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto vs = xa_air_r4_inst_vars(ins, AlMap{});
    if (!(al_has(vs, vb))) {
      return xa_air_r4uf_scan_vb_iv(iv, al_fx_add(i, int64_t{1}), n, vb, add_m, sar_m);
    } else {
      const auto op = al_str(xa_air_inst_op(ins));
      const auto as = xa_air_inst_args(ins);
      const auto d = xa_air_r4_one_dst(ins);
      if (al_equal(op, "l.sar") &&
        (!al_is_null(d)) &&
        al_is_null(xa_air_inst_facts(ins)) &&
        (xa_list_len(as) == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), vb) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{3})) {
        return xa_air_r4uf_scan_vb_iv(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          vb,
          add_m,
          al_put(sar_m, d, true)
        );
      } else if (al_truthy(xa_air_r4uf_cmp_op_p(op)) &&
        (!al_is_null(d)) &&
        al_is_null(xa_air_inst_facts(ins)) &&
        (xa_list_len(as) == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), vb) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, as)))) &&
        al_truthy([&]() -> AlVal {
          const auto m = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
          return ((m >= int64_t{-1000000000000000LL}) &&
            (m <= int64_t{1000000000000000LL}) &&
            ((m & int64_t{7}) == int64_t{0}));
        }())) {
        return xa_air_r4uf_scan_vb_iv(iv, al_fx_add(i, int64_t{1}), n, vb, add_m, sar_m);
      } else if (al_equal(op, "l.add") &&
        (!al_is_null(d)) &&
        al_is_null(xa_air_inst_facts(ins)) &&
        (xa_list_len(as) == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), vb) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, as)))) &&
        al_truthy([&]() -> AlVal {
          const auto m = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
          return ((m >= int64_t{-8192}) && (m <= int64_t{8192}) && ((m & int64_t{7}) == int64_t{0}));
        }())) {
        return xa_air_r4uf_scan_vb_iv(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          vb,
          al_put(add_m, d, al_div(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{8})),
          sar_m
        );
      } else {
        return al_list(nullptr, add_m, sar_m);
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r4uf_scan_adds(std::vector<AlVal> blks, int64_t b, int64_t nb, auto add_m, auto fw_m, auto ok) {
  if ((!al_truthy(ok)) || (b >= nb)) {
    return al_cons(ok, fw_m);
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto tm = xa_air_blk_term(blk);
    if ((!al_is_null(tm)) &&
      al_truthy(xa_air_r4jt_overlap_p(
        al_map_keys(add_m),
        xa_air_r4_collect_vars_ops(xa_air_term_args(tm), AlMap{})
      ))) {
      return al_cons(nullptr, fw_m);
    } else {
      const auto r = xa_air_r4uf_scan_adds_iv(
        xa_air_blk_insts(blk),
        int64_t{0},
        al_len(xa_air_blk_insts(blk)),
        add_m,
        fw_m
      );
      return xa_air_r4uf_scan_adds(blks, al_fx_add(b, int64_t{1}), nb, add_m, al_tail(r), al_head(r));
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r4uf_scan_adds_iv(std::vector<AlVal> iv, int64_t i, int64_t n, auto add_m, auto fw_m) {
  if (i >= n) {
    return al_cons(true, fw_m);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto vs = xa_air_r4_inst_vars(ins, AlMap{});
    if (!(al_truthy(xa_air_r4jt_overlap_p(al_map_keys(add_m), vs)))) {
      return xa_air_r4uf_scan_adds_iv(iv, al_fx_add(i, int64_t{1}), n, add_m, fw_m);
    } else {
      const auto op = al_str(xa_air_inst_op(ins));
      const auto as = xa_air_inst_args(ins);
      const auto d = xa_air_r4_one_dst(ins);
      if (al_equal(op, "l.fix.word") &&
        (!al_is_null(d)) &&
        al_is_null(xa_air_inst_facts(ins)) &&
        (xa_list_len(as) == int64_t{1}) &&
        al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var")) &&
        al_has(add_m, xa_air_v_op_arg1(al_head(as)))) {
        return xa_air_r4uf_scan_adds_iv(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          add_m,
          al_put(fw_m, d, xa_air_v_op_arg1(al_head(as)))
        );
      } else {
        return al_cons(nullptr, fw_m);
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r4uf_scan_fws(std::vector<AlVal> blks, int64_t b, int64_t nb, auto fname, int64_t pidx, auto fw_m) {
  if (b >= nb) {
    return true;
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto tm = xa_air_blk_term(blk);
    if ((!al_is_null(tm)) &&
      al_truthy(xa_air_r4jt_overlap_p(
        al_map_keys(fw_m),
        xa_air_r4_collect_vars_ops(xa_air_term_args(tm), AlMap{})
      ))) {
      return nullptr;
    } else if (al_truthy(xa_air_r4uf_scan_fws_iv(
      xa_air_blk_insts(blk),
      int64_t{0},
      al_len(xa_air_blk_insts(blk)),
      fname,
      pidx,
      fw_m
    ))) {
      return xa_air_r4uf_scan_fws(blks, al_fx_add(b, int64_t{1}), nb, fname, pidx, fw_m);
    } else {
      return nullptr;
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r4uf_scan_fws_iv(std::vector<AlVal> iv, int64_t i, int64_t n, auto fname, int64_t pidx, auto fw_m) {
  if (i >= n) {
    return true;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto vs = xa_air_r4_inst_vars(ins, AlMap{});
    if (!(al_truthy(xa_air_r4jt_overlap_p(al_map_keys(fw_m), vs)))) {
      return xa_air_r4uf_scan_fws_iv(iv, al_fx_add(i, int64_t{1}), n, fname, pidx, fw_m);
    } else {
      const auto op = al_str(xa_air_inst_op(ins));
      const auto as = xa_air_inst_args(ins);
      if (al_equal(op, "call") &&
        al_is_pair(as) &&
        al_eq(xa_air_v_op_tag(al_head(as)), al_sym("imm-sym")) &&
        al_equal(al_str(xa_air_v_op_arg1(al_head(as))), fname) &&
        (xa_list_len(al_tail(as)) > pidx) &&
        al_eq(xa_air_v_op_tag(al_nth(pidx, al_tail(as))), al_sym("var")) &&
        al_has(fw_m, xa_air_v_op_arg1(al_nth(pidx, al_tail(as)))) &&
        (!(al_truthy(xa_air_r4jt_overlap_p(
          al_map_keys(fw_m),
          xa_air_r4_collect_vars_ops(
            xa_air_r4d2_drop_nth(al_tail(as), pidx, int64_t{0}, nullptr),
            AlMap{}
          )
        ))))) {
        return xa_air_r4uf_scan_fws_iv(iv, al_fx_add(i, int64_t{1}), n, fname, pidx, fw_m);
      } else {
        return nullptr;
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r4uf_match_fn(auto all_fns, auto fn, auto ptw_m, auto bad_m) {
  const auto nm = al_str(xa_air_fn_name(fn));
  const auto at = xa_air_fn_attrs(fn);
  const auto ps = xa_air_fn_params(fn);
  const auto np = xa_list_len(ps);
  const auto blks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blks);
  if ((!(al_has(ptw_m, nm))) ||
    al_has(bad_m, nm) ||
    (!al_truthy(xa_air_opt_loop_enabled_p(fn))) ||
    al_truthy(xa_air_v_has_attr_p(at, "raw-mv")) ||
    al_truthy(xa_air_v_has_attr_p(at, "ffi-export")) ||
    al_truthy(xa_air_r4dp_has_abi_p(at)) ||
    (np < int64_t{2}) ||
    (!(al_truthy(xa_air_r4_no_reg_p(blks, int64_t{0}, nb))))) {
    return nullptr;
  } else {
    const auto b0 = al_at_c<0>(blks);
    const auto iv0 = xa_air_blk_insts(b0);
    const auto tm0 = xa_air_blk_term(b0);
    const auto bi = xa_air_fn_blkidx(fn);
    const auto preds_m = al_nth(int64_t{0}, xa_air_opt_blks_pri(blks, bi));
    const auto it = xa_air_dbp_inst_tgts_blks(blks, int64_t{0}, nb, AlMap{});
    const auto i0 = al_if((al_len(iv0) > int64_t{0}), [&]() { return al_at_c<0>(iv0); }, [&]() { return nullptr; });
    if (al_is_null(i0) ||
      al_is_pair(al_get(preds_m, int64_t{0})) ||
      al_has(it, al_str(xa_air_blk_name(b0))) ||
      (!(al_equal(al_str(xa_air_inst_op(i0)), "l.val.bits"))) ||
      (!al_is_null(xa_air_inst_facts(i0))) ||
      (!(xa_list_len(xa_air_inst_args(i0)) == int64_t{1})) ||
      (!(al_eq(xa_air_v_op_tag(al_head(xa_air_inst_args(i0))), al_sym("var"))))) {
      return nullptr;
    } else {
      const auto pnm = xa_air_v_op_arg1(al_head(xa_air_inst_args(i0)));
      const auto vb = xa_air_r4_one_dst(i0);
      const auto pidx = xa_air_r4sp_find_iv_pos(ps, pnm, int64_t{0});
      if ((pidx <= int64_t{0}) ||
        al_is_null(vb) ||
        (!(al_truthy(xa_air_r4uf_param_safe_fix_p(al_nth(pidx, ps))))) ||
        al_truthy(xa_air_r4jp_uses_outside_p(blks, int64_t{0}, nb, int64_t{0}, AlMap{}, pnm)) ||
        al_truthy(xa_air_r4jp_iv_uses(iv0, int64_t{1}, al_len(iv0), pnm)) ||
        ((!al_is_null(tm0)) &&
          al_has(xa_air_r4_collect_vars_ops(xa_air_term_args(tm0), AlMap{}), pnm)) ||
        (!(al_truthy(xa_air_r2u_facts_clean_p(fn, blks, al_put(al_put(AlMap{}, pnm, true), vb, true))))) ||
        (!(al_truthy(xa_air_r4dp_callers_arity_ok(all_fns, nm, np, pidx, nm))))) {
        return nullptr;
      } else {
        const auto chk = xa_air_r4uf_check_vb(fn, blks, nb, nm, pidx, np, vb);
        if (al_is_null(chk) || (al_len(al_nth(int64_t{1}, chk)) == int64_t{0})) {
          return nullptr;
        } else {
          return al_list(pidx, pnm, vb, al_nth(int64_t{0}, chk), al_nth(int64_t{1}, chk), np);
        }
      }
    }
  }
}

/// Rewrite `F` itself: change param `pidx` to `(pnm i64)`, drop `l.val.bits pnm`, replace `l.sar vb 3 -> pnm`,
/// `cmp vb 8*m -> cmp pnm m`, `l.add vb 8*m -> l.add pnm m`, drop `l.fix.word`, pass `add` dst directly in self-call!
// local
[[nodiscard]] AlVal xa_air_r4uf_rw_self_iv(std::vector<AlVal> iv, int64_t i, int64_t n, auto fname, int64_t pidx, auto pnm, auto vb, auto add_m, auto fw_m, auto sub_m, auto acc) {
  if (i >= n) {
    return al_cons(xa_air_list_to_vec(al_reverse(acc)), sub_m);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto d = xa_air_r4_one_dst(ins);
    if (al_equal(op, "l.val.bits") && al_equal(d, vb)) {
      return xa_air_r4uf_rw_self_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        fname,
        pidx,
        pnm,
        vb,
        add_m,
        fw_m,
        sub_m,
        acc
      );
    } else if (al_equal(op, "l.sar") &&
      (!al_is_null(d)) &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), vb)) {
      return xa_air_r4uf_rw_self_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        fname,
        pidx,
        pnm,
        vb,
        add_m,
        fw_m,
        al_put(sub_m, d, al_list(al_sym("var"), pnm)),
        acc
      );
    } else if (al_truthy(xa_air_r4uf_cmp_op_p(op)) &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), vb)) {
      const auto ni = xa_air_mk_inst(
        xa_air_inst_dsts(ins),
        op,
        al_list(
          al_list(al_sym("var"), pnm),
          al_list(al_sym("imm-i"), al_div(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{8}))
        ),
        nullptr,
        xa_air_inst_src(ins),
        xa_air_inst_attrs(ins)
      );
      return xa_air_r4uf_rw_self_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        fname,
        pidx,
        pnm,
        vb,
        add_m,
        fw_m,
        sub_m,
        al_cons(ni, acc)
      );
    } else if (al_equal(op, "l.add") && (!al_is_null(d)) && al_has(add_m, d)) {
      const auto ni = xa_air_mk_inst(
        xa_air_inst_dsts(ins),
        "l.add",
        al_list(al_list(al_sym("var"), pnm), al_list(al_sym("imm-i"), al_get(add_m, d))),
        nullptr,
        xa_air_inst_src(ins),
        xa_air_inst_attrs(ins)
      );
      return xa_air_r4uf_rw_self_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        fname,
        pidx,
        pnm,
        vb,
        add_m,
        fw_m,
        sub_m,
        al_cons(ni, acc)
      );
    } else if (al_equal(op, "l.fix.word") && (!al_is_null(d)) && al_has(fw_m, d)) {
      return xa_air_r4uf_rw_self_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        fname,
        pidx,
        pnm,
        vb,
        add_m,
        fw_m,
        sub_m,
        acc
      );
    } else if (al_equal(op, "call") &&
      al_is_pair(as) &&
      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("imm-sym")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_head(as))), fname) &&
      (xa_list_len(al_tail(as)) > pidx) &&
      al_eq(xa_air_v_op_tag(al_nth(pidx, al_tail(as))), al_sym("var")) &&
      al_has(fw_m, xa_air_v_op_arg1(al_nth(pidx, al_tail(as))))) {
      const auto a_nm = al_get(fw_m, xa_air_v_op_arg1(al_nth(pidx, al_tail(as))));
      const auto cargs1 = xa_air_r4uf_set_nth(
        al_tail(as),
        pidx,
        al_list(al_sym("var"), a_nm),
        int64_t{0},
        nullptr
      );
      const auto ni = xa_air_mk_inst(
        xa_air_inst_dsts(ins),
        op,
        al_cons(al_head(as), cargs1),
        xa_air_inst_facts(ins),
        xa_air_inst_src(ins),
        xa_air_inst_attrs(ins)
      );
      return xa_air_r4uf_rw_self_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        fname,
        pidx,
        pnm,
        vb,
        add_m,
        fw_m,
        sub_m,
        al_cons(ni, acc)
      );
    } else {
      return xa_air_r4uf_rw_self_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        fname,
        pidx,
        pnm,
        vb,
        add_m,
        fw_m,
        sub_m,
        al_cons(ins, acc)
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r4uf_set_nth(auto xs, int64_t k, auto nv, int64_t i, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (i == k) {
    return xa_air_r4uf_set_nth(al_tail(xs), k, nv, al_fx_add(i, int64_t{1}), al_cons(nv, acc));
  } else {
    return xa_air_r4uf_set_nth(
      al_tail(xs),
      k,
      nv,
      al_fx_add(i, int64_t{1}),
      al_cons(al_head(xs), acc)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r4uf_rw_self_blks(std::vector<AlVal> blks, int64_t b, int64_t nb, auto fname, int64_t pidx, auto pnm, auto vb, auto add_m, auto fw_m, auto ps1, auto sub_m, auto acc) {
  if (b >= nb) {
    return al_cons(xa_air_list_to_vec(al_reverse(acc)), sub_m);
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto r = xa_air_r4uf_rw_self_iv(
      xa_air_blk_insts(blk),
      int64_t{0},
      al_len(xa_air_blk_insts(blk)),
      fname,
      pidx,
      pnm,
      vb,
      add_m,
      fw_m,
      sub_m,
      nullptr
    );
    const auto ps = al_if((b == int64_t{0}), [&]() { return ps1; }, [&]() { return xa_air_blk_params(blk); });
    return xa_air_r4uf_rw_self_blks(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      fname,
      pidx,
      pnm,
      vb,
      add_m,
      fw_m,
      ps1,
      al_tail(r),
      al_cons(xa_air_mk_blk(
        b,
        xa_air_blk_name(blk),
        ps,
        al_head(r),
        xa_air_blk_term(blk),
        xa_air_blk_attrs(blk)
      ), acc)
    );
  }
}

/// Rewrite external callers of `uf-m`: unbox arg `pidx` via `l.val.bits + l.sar 3` right before `call`/`tailcall`!
// local
[[nodiscard]] AlVal xa_air_r4uf_rw_caller_iv(std::vector<AlVal> iv, int64_t i, int64_t n, auto uf_m, auto self_nm, auto vt, auto taken, auto acc, auto chg) {
  if (i >= n) {
    return al_list(
      al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return iv; }),
      taken,
      chg
    );
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    if (al_equal(op, "call") &&
      al_is_pair(as) &&
      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("imm-sym")) &&
      al_truthy([&]() -> AlVal {
        const auto cnm = al_str(xa_air_v_op_arg1(al_head(as)));
        const auto sp = al_get(uf_m, cnm);
        return ((!al_is_null(sp)) &&
          (!(al_equal(cnm, self_nm))) &&
          (xa_list_len(al_tail(as)) == al_nth(int64_t{5}, sp)));
      }())) {
      const auto sp = al_get(uf_m, al_str(xa_air_v_op_arg1(al_head(as))));
      const auto pidx = al_nth(int64_t{0}, sp);
      const auto ak = al_nth(pidx, al_tail(as));
      const auto vb = xa_air_opt_loop_fresh_blk("_r4ufb_", "", i, vt, taken);
      const auto us = xa_air_opt_loop_fresh_blk("_r4ufs_", "", i, vt, al_put(taken, vb, true));
      const auto i_vb = xa_air_mk_inst(
        al_list(al_list(vb, "i64")),
        "l.val.bits",
        al_list(ak),
        nullptr,
        nullptr,
        nullptr
      );
      const auto i_us = xa_air_mk_inst(
        al_list(al_list(us, "i64")),
        "l.sar",
        al_list(al_list(al_sym("var"), vb), al_list(al_sym("imm-i"), int64_t{3})),
        nullptr,
        nullptr,
        nullptr
      );
      const auto ni = xa_air_mk_inst(
        xa_air_inst_dsts(ins),
        op,
        al_cons(al_head(as), xa_air_r4uf_set_nth(al_tail(as), pidx, al_list(al_sym("var"), us), int64_t{0}, nullptr)),
        xa_air_inst_facts(ins),
        xa_air_inst_src(ins),
        xa_air_inst_attrs(ins)
      );
      return xa_air_r4uf_rw_caller_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        uf_m,
        self_nm,
        vt,
        al_put(al_put(taken, vb, true), us, true),
        al_cons(ni, al_cons(i_us, al_cons(i_vb, acc))),
        true
      );
    } else {
      return xa_air_r4uf_rw_caller_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        uf_m,
        self_nm,
        vt,
        taken,
        al_cons(ins, acc),
        chg
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r4uf_rw_caller_blks(std::vector<AlVal> blks, int64_t b, int64_t nb, auto uf_m, auto self_nm, auto vt, auto taken, auto acc, auto chg) {
  if (b >= nb) {
    return al_cons(al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return blks; }), chg);
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto tm = xa_air_blk_term(blk);
    const auto r = xa_air_r4uf_rw_caller_iv(
      xa_air_blk_insts(blk),
      int64_t{0},
      al_len(xa_air_blk_insts(blk)),
      uf_m,
      self_nm,
      vt,
      taken,
      nullptr,
      nullptr
    );
    const auto t_hit = al_and(
      (!al_is_null(tm)),
      [&]() -> AlVal {
        return al_and(
          al_equal(al_str(xa_air_term_op(tm)), "tailcall"),
          [&]() -> AlVal {
            return al_and(
              al_is_pair(xa_air_term_args(tm)),
              [&]() -> AlVal {
                return al_and(
                  al_eq(xa_air_v_op_tag(al_head(xa_air_term_args(tm))), al_sym("imm-sym")),
                  [&]() -> AlVal {
                    return [&]() -> AlVal {
                      const auto cnm = al_str(xa_air_v_op_arg1(al_head(xa_air_term_args(tm))));
                      const auto sp = al_get(uf_m, cnm);
                      return ((!al_is_null(sp)) &&
                        (!(al_equal(cnm, self_nm))) &&
                        (xa_list_len(al_tail(xa_air_term_args(tm))) == al_nth(int64_t{5}, sp)));
                    }();
                  }
                );
              }
            );
          }
        );
      }
    );
    if (!al_truthy(t_hit)) {
      return xa_air_r4uf_rw_caller_blks(
        blks,
        al_fx_add(b, int64_t{1}),
        nb,
        uf_m,
        self_nm,
        vt,
        al_nth(int64_t{1}, r),
        al_cons([&]() -> AlVal {
          if (al_truthy(al_nth(int64_t{2}, r))) {
            return xa_air_mk_blk(
              b,
              xa_air_blk_name(blk),
              xa_air_blk_params(blk),
              al_nth(int64_t{0}, r),
              tm,
              xa_air_blk_attrs(blk)
            );
          } else {
            return blk;
          }
        }(), acc),
        al_or(chg, [&]() -> AlVal { return al_nth(int64_t{2}, r); })
      );
    } else {
      const auto tas = xa_air_term_args(tm);
      const auto sp = al_get(uf_m, al_str(xa_air_v_op_arg1(al_head(tas))));
      const auto pidx = al_nth(int64_t{0}, sp);
      const auto ak = al_nth(pidx, al_tail(tas));
      const auto tk1 = al_nth(int64_t{1}, r);
      const auto vb = xa_air_opt_loop_fresh_blk("_r4ufb_", "", al_fx_add(b, int64_t{1000}), vt, tk1);
      const auto us = xa_air_opt_loop_fresh_blk(
        "_r4ufs_",
        "",
        al_fx_add(b, int64_t{1000}),
        vt,
        al_put(tk1, vb, true)
      );
      const auto i_vb = xa_air_mk_inst(
        al_list(al_list(vb, "i64")),
        "l.val.bits",
        al_list(ak),
        nullptr,
        nullptr,
        nullptr
      );
      const auto i_us = xa_air_mk_inst(
        al_list(al_list(us, "i64")),
        "l.sar",
        al_list(al_list(al_sym("var"), vb), al_list(al_sym("imm-i"), int64_t{3})),
        nullptr,
        nullptr,
        nullptr
      );
      const auto iv1 = xa_air_list_to_vec(
        xa_append_fast(
          al_reverse(xa_air_opt_gvn_prefix(
            al_nth(int64_t{0}, r),
            int64_t{0},
            al_len(al_nth(int64_t{0}, r)),
            nullptr
          )),
          al_list(i_vb, i_us)
        )
      );
      const auto tm1 = xa_air_mk_term(
        "tailcall",
        al_cons(al_head(tas), xa_air_r4uf_set_nth(al_tail(tas), pidx, al_list(al_sym("var"), us), int64_t{0}, nullptr)),
        xa_air_term_src(tm),
        xa_air_term_attrs(tm)
      );
      return xa_air_r4uf_rw_caller_blks(
        blks,
        al_fx_add(b, int64_t{1}),
        nb,
        uf_m,
        self_nm,
        vt,
        al_put(al_put(tk1, vb, true), us, true),
        al_cons(xa_air_mk_blk(
          b,
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          iv1,
          tm1,
          xa_air_blk_attrs(blk)
        ), acc),
        true
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r4uf_collect(auto all_fns, auto fns, auto ptw_m, auto bad_m, auto m) {
  if (al_is_null(fns)) {
    return m;
  } else {
    const auto fn = al_head(fns);
    const auto sp = xa_air_r4uf_match_fn(all_fns, fn, ptw_m, bad_m);
    return xa_air_r4uf_collect(
      all_fns,
      al_tail(fns),
      ptw_m,
      bad_m,
      al_if(al_is_null(sp), [&]() { return m; }, [&]() { return al_put(m, al_str(xa_air_fn_name(fn)), sp); })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r4uf_map_fns(auto fns, auto uf_m, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    const auto fn = al_head(fns);
    const auto nm = al_str(xa_air_fn_name(fn));
    const auto sp = al_get(uf_m, nm);
    const auto f1 = [&]() -> AlVal {
      if (al_is_null(sp)) {
        return fn;
      } else {
        const auto pidx = al_nth(int64_t{0}, sp);
        const auto pnm = al_nth(int64_t{1}, sp);
        const auto vb = al_nth(int64_t{2}, sp);
        const auto add_m = al_nth(int64_t{3}, sp);
        const auto fw_m = al_nth(int64_t{4}, sp);
        const auto ps1 = xa_air_r4uf_set_nth(
          xa_air_fn_params(fn),
          pidx,
          al_list(pnm, "i64"),
          int64_t{0},
          nullptr
        );
        const auto blks = xa_air_fn_blocks(fn);
        const auto nb = al_len(blks);
        const auto r = xa_air_r4uf_rw_self_blks(
          blks,
          int64_t{0},
          nb,
          nm,
          pidx,
          pnm,
          vb,
          add_m,
          fw_m,
          ps1,
          AlMap{},
          nullptr
        );
        const auto b1 = al_head(r);
        const auto sub_m = al_tail(r);
        const auto b2 = al_if((al_len(sub_m) == int64_t{0}), [&]() { return b1; }, [&]() { return xa_air_r4ss_sub_blks(b1, int64_t{0}, nb, sub_m, nullptr); });
        const auto nf = xa_air_mk_fn(
          xa_air_fn_name(fn),
          ps1,
          xa_air_fn_rets(fn),
          xa_air_fn_effects(fn),
          xa_air_fn_caps(fn),
          b2,
          AlMap{},
          nullptr,
          AlMap{},
          xa_air_fn_attrs(fn)
        );
        return xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(nf, b2));
      }
    }();
    const auto blks2 = xa_air_fn_blocks(f1);
    const auto cr = xa_air_r4uf_rw_caller_blks(
      blks2,
      int64_t{0},
      al_len(blks2),
      uf_m,
      nm,
      xa_air_fn_valtbl(f1),
      AlMap{},
      nullptr,
      nullptr
    );
    const auto f2 = al_if(al_truthy(al_tail(cr)), [&]() { return xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(f1, al_head(cr))); }, [&]() { return f1; });
    return xa_air_r4uf_map_fns(al_tail(fns), uf_m, al_cons(f2, acc));
  }
}

[[nodiscard]] AlVal xa_air_opt_r4_unbox_fix_param_fns(auto fns) {
  const auto ptw_m = xa_air_r3_ptw_twins_map(fns);
  const auto bad_m = xa_air_r4dp_collect_bad(fns, AlMap{});
  const auto uf_m = xa_air_r4uf_collect(fns, fns, ptw_m, bad_m, AlMap{});
  if (al_len(uf_m) == int64_t{0}) {
    return fns;
  } else {
    return xa_air_r4uf_map_fns(fns, uf_m, nullptr);
  }
}

[[nodiscard]] AlVal xa_air_opt_r4_post_mod(auto fns) {
  return xa_air_opt_r5_post_mod(xa_air_opt_r4_unbox_fix_param_fns(xa_air_opt_r4_ptw_dead_ret_fns(xa_air_opt_r4_spec_rec_d2_fns(fns))));
}

/// True when block `b` is tagged `cold` or `pwf-cold`, or is dominated inside the loop (below `h`) by such a block.
[[nodiscard]] AlVal xa_air_opt_loop_lsr_cold_dom_p(int64_t b, int64_t h, auto blocks, auto idom, int64_t fuel) {
  const auto at = xa_air_blk_attrs(al_vec_ref(blocks, b));
  const auto p = al_get(idom, b);
  if (al_truthy(xa_air_opt_licm_tag_p(at, "cold")) ||
    al_truthy(xa_air_opt_licm_tag_p(at, "pwf-cold"))) {
    return true;
  } else if ((b == h) || (fuel <= int64_t{0}) || al_is_null(p) || (p == b)) {
    return nullptr;
  } else {
    return xa_air_opt_loop_lsr_cold_dom_p(p, h, blocks, idom, al_fx_sub(fuel, int64_t{1}));
  }
}

/// Block/inst scan rejecting `handler` blocks and `h.catch.enter`/`h.arena.{enter,exit}` ops (disables cold safepoints).
[[nodiscard]] AlVal xa_air_opt_loop_lsr_csp_scan(auto blocks, int64_t b, int64_t nb, int64_t i, auto insts, int64_t ni) {
  if (i < ni) {
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(al_vec_ref(insts, i)));
    return al_and(
      (!(al_equal(op, "h.catch.enter") ||
        al_equal(op, "h.arena.enter") ||
        al_equal(op, "h.arena.exit"))),
      [&]() -> AlVal {
        return xa_air_opt_loop_lsr_csp_scan(blocks, b, nb, al_fx_add(i, int64_t{1}), insts, ni);
      }
    );
  } else if (b >= nb) {
    return true;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto is = xa_air_blk_insts(blk);
    return al_and(
      (!(al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "handler")))),
      [&]() -> AlVal {
        return xa_air_opt_loop_lsr_csp_scan(
          blocks,
          al_fx_add(b, int64_t{1}),
          nb,
          int64_t{0},
          is,
          al_len(is)
        );
      }
    );
  }
}

/// Bit position (bits 0..7) of one x86-64 caller-saved GPR in `rax/rcx/rdx/rsi/rdi/r8/r9/r10`, or 0 for non-GPR/reserved.
// local
[[nodiscard]] int64_t xa_air_opt_loop_lsr_reg_bit(auto r) {
  if (al_equal(r, "rax")) {
    return int64_t{1};
  } else if (al_equal(r, "rcx")) {
    return int64_t{2};
  } else if (al_equal(r, "rdx")) {
    return int64_t{4};
  } else if (al_equal(r, "rsi")) {
    return int64_t{8};
  } else if (al_equal(r, "rdi")) {
    return int64_t{16};
  } else if (al_equal(r, "r8")) {
    return int64_t{32};
  } else if (al_equal(r, "r9")) {
    return int64_t{64};
  } else if (al_equal(r, "r10")) {
    return int64_t{128};
  } else {
    return int64_t{0};
  }
}

/// Union bitmask (0..255) of caller-saved GPRs in register list `rs` (`'all` means all 8 caller-saved GPRs).
// local
[[nodiscard]] int64_t xa_air_opt_loop_lsr_regs_mask(auto rs, int64_t m) {
  if (al_eq(rs, al_sym("all"))) {
    return int64_t{255};
  } else if (al_is_null(rs) || (m == int64_t{255})) {
    return m;
  } else {
    return xa_air_opt_loop_lsr_regs_mask(
      al_tail(rs),
      (m | xa_air_opt_loop_lsr_reg_bit(al_head(rs)))
    );
  }
}

/// Popcount of an 8-bit caller-saved GPR clobber bitmask (0..8).
// local
[[nodiscard]] int64_t xa_air_opt_loop_lsr_pop8(int64_t m, int64_t acc) {
  if (m == int64_t{0}) {
    return acc;
  } else {
    return xa_air_opt_loop_lsr_pop8((m & al_fx_sub(m, int64_t{1})), al_fx_add(acc, int64_t{1}));
  }
}

/// Caller-saved GPR clobber bitmask (0..255) for `ins` derived from x86-64 backend constraints; `csp-here` applies
/// only in `cold` blocks of CSP-eligible functions.
[[nodiscard]] int64_t xa_air_opt_loop_lsr_inst_clob_mask(auto ins, auto csp_here) {
  const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
  const auto ln = al_len(op);
  const auto c0 = al_if((ln > int64_t{0}), [&]() { return al_at_c<0>(op); }, [&]() { return int64_t{0}; });
  if (c0 == int64_t{108}) {
    const auto c2 = al_if((ln > int64_t{2}), [&]() { return al_at_c<2>(op); }, [&]() { return int64_t{0}; });
    if ((c2 == int64_t{105}) &&
      al_equal(op, "l.isa") &&
      al_truthy([&]() -> AlVal {
        const auto ka = xa_air_v_get_attr(xa_air_inst_attrs(ins), "isa");
        return (al_is_pair(ka) && (al_equal(al_tail(ka), "a64-hvc0") || al_equal(al_tail(ka), "a64-smc0")));
      }())) {
      return int64_t{255};
    } else {
      return xa_air_opt_loop_lsr_regs_mask(
        xa_be_x64_mir_l_clobbers(op, c2, xa_air_inst_args(ins), al_sym("all")),
        int64_t{0}
      );
    }
  } else if (c0 == int64_t{118}) {
    return int64_t{0};
  } else if (c0 == int64_t{104}) {
    const auto info = xa_air_op_info(op);
    if (al_is_null(info) || (!((al_nth(int64_t{5}, info) & int64_t{497}) == int64_t{0}))) {
      return int64_t{255};
    } else {
      return int64_t{0};
    }
  } else if (c0 == int64_t{99}) {
    if (al_equal(op, "call.ext") || al_equal(op, "call.ext.raw") || al_equal(op, "call.clo")) {
      return int64_t{255};
    } else if (al_equal(op, "call.rt")) {
      const auto as = xa_air_inst_args(ins);
      const auto nm = xa_air_v_callee_name(as);
      const auto na = xa_list_len(as);
      const auto nd = xa_list_len(xa_air_inst_dsts(ins));
      if (al_equal(nm, "rt_w1d_hash_seed") && (na == int64_t{1}) && (nd == int64_t{1})) {
        return int64_t{0};
      } else if ((al_equal(nm, "rt_w1d_in_nursery") || al_equal(nm, "rt_w1d_vec_writable")) &&
        (na == int64_t{2}) &&
        (nd == int64_t{1})) {
        return int64_t{128};
      } else if (al_truthy(csp_here) &&
        (!(al_is_str(nm) && al_truthy(xa_be_x64_rt_nogc_p(nm)))) &&
        (!(al_truthy(xa_air_opt_l_dp_nogc_call_p(op, xa_air_inst_attrs(ins)))))) {
        return int64_t{0};
      } else {
        return int64_t{255};
      }
    } else if (al_truthy(csp_here) && (al_equal(op, "call") || al_equal(op, "call.u"))) {
      return int64_t{0};
    } else {
      return int64_t{255};
    }
  } else {
    return int64_t{255};
  }
}

/// Distinct caller-saved GPR clobber count (0..8) from the union of clobbered registers across `bids`.
[[nodiscard]] int64_t xa_air_opt_loop_lsr_clob(auto bids, auto fn, auto blocks, auto csp, int64_t mask, int64_t i, auto insts, int64_t ni, auto csp_here) {
  if (mask == int64_t{255}) {
    return int64_t{8};
  } else if (i < ni) {
    return xa_air_opt_loop_lsr_clob(
      bids,
      fn,
      blocks,
      csp,
      (mask | xa_air_opt_loop_lsr_inst_clob_mask(al_vec_ref(insts, i), csp_here)),
      al_fx_add(i, int64_t{1}),
      insts,
      ni,
      csp_here
    );
  } else if (al_is_null(bids)) {
    return xa_air_opt_loop_lsr_pop8(mask, int64_t{0});
  } else {
    const auto blk = al_vec_ref(blocks, al_head(bids));
    const auto dc = xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "cold");
    const auto fa = xa_air_fn_attrs(fn);
    const auto is = xa_air_blk_insts(blk);
    const auto csp1 = [&]() -> AlVal {
      if (al_truthy(dc) && al_eq(csp, al_sym("unk"))) {
        return al_and(
          (!(al_truthy(xa_air_opt_licm_tag_p(fa, "isr")))),
          [&]() -> AlVal {
            return al_and(
              (!(al_truthy(xa_air_opt_licm_tag_p(fa, "acr-preempt")))),
              [&]() -> AlVal {
                return xa_air_opt_loop_lsr_csp_scan(
                  blocks,
                  int64_t{0},
                  al_len(blocks),
                  int64_t{0},
                  nullptr,
                  int64_t{0}
                );
              }
            );
          }
        );
      } else {
        return csp;
      }
    }();
    return xa_air_opt_loop_lsr_clob(
      al_tail(bids),
      fn,
      blocks,
      csp1,
      mask,
      int64_t{0},
      is,
      al_len(is),
      al_and(dc, [&]() -> AlVal { return csp1; })
    );
  }
}

/// Number of `'gp`-class header parameters in `ps` (excludes FP, SIMD, and `b1`).
[[nodiscard]] int64_t xa_air_opt_loop_lsr_hdr_gp(auto ps, int64_t n) {
  if (al_is_null(ps)) {
    return n;
  } else {
    return xa_air_opt_loop_lsr_hdr_gp(
      al_tail(ps),
      al_if(al_eq(xa_air_opt_licm_rclass(al_nth(int64_t{1}, al_head(ps))), al_sym("gp")), [&]() { return al_fx_add(n, int64_t{1}); }, [&]() { return n; })
    );
  }
}

/// Unwraps free copy/re-tag/refine aliases (`l.val.bits`, `l.fix.word`, `l.copy`, `h.refine`) up to 8 hops.
[[nodiscard]] AlVal xa_air_opt_loop_lsr_canon_var(auto vn, auto fx, int64_t d) {
  const auto ins = al_if((d >= int64_t{8}), [&]() { return nullptr; }, [&]() { return xa_air_opt_loop_def(vn, fx); });
  if (al_is_null(ins)) {
    return vn;
  } else {
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    if (al_is_pair(as) &&
      al_truthy(xa_air_opt_licm_var_p(al_head(as))) &&
      (al_equal(op, "l.val.bits") ||
        al_equal(op, "l.fix.word") ||
        al_equal(op, "l.copy") ||
        al_equal(op, "h.refine"))) {
      return xa_air_opt_loop_lsr_canon_var(
        al_nth(int64_t{1}, al_head(as)),
        fx,
        al_fx_add(d, int64_t{1})
      );
    } else {
      return vn;
    }
  }
}

/// True when `ins` defines a cheap rematerializable constant that does not permanently pin an invariant GPR.
[[nodiscard]] AlVal xa_air_opt_loop_lsr_remat_p(auto ins) {
  return al_and(
    (!al_is_null(ins)),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
        const auto as = xa_air_inst_args(ins);
        return al_or(
          al_and(
            al_equal(op, "h.const"),
            [&]() -> AlVal {
              return al_and(
                al_is_pair(as),
                [&]() -> AlVal {
                  return al_and(
                    al_is_pair(al_head(as)),
                    [&]() -> AlVal {
                      return [&]() -> AlVal {
                        const auto tg = al_head(al_head(as));
                        return (al_eq(tg, al_sym("imm-nil")) ||
                          al_eq(tg, al_sym("imm-t")) ||
                          (al_eq(tg, al_sym("imm-i")) &&
                            al_is_int(al_nth(int64_t{1}, al_head(as))) &&
                            (al_nth(int64_t{1}, al_head(as)) >= int64_t{-268435456}) &&
                            (al_nth(int64_t{1}, al_head(as)) < int64_t{268435456})));
                      }();
                    }
                  );
                }
              );
            }
          ),
          [&]() -> AlVal {
            return al_and(al_equal(op, "l.add"), [&]() -> AlVal { return xa_air_opt_licm_no_vars_p(as); });
          }
        );
      }();
    }
  );
}

/// Collects successor block IDs referenced by `ops` (`blk-ref` and `sw-arm` targets) into `(seen . acc)`.
// local
[[nodiscard]] AlVal xa_air_opt_loop_lsr_succs_ops(auto ops, auto blkidx, auto seen, auto acc) {
  if (al_is_null(ops)) {
    return al_cons(seen, acc);
  } else {
    const auto a = al_head(ops);
    const auto bn = [&]() -> AlVal {
      if (al_is_pair(a) && al_eq(al_head(a), al_sym("blk-ref"))) {
        return al_nth(int64_t{1}, a);
      } else if (al_is_pair(a) &&
        al_eq(al_head(a), al_sym("sw-arm")) &&
        al_is_pair(al_nth(int64_t{2}, a)) &&
        al_eq(al_head(al_nth(int64_t{2}, a)), al_sym("blk-ref"))) {
        return al_nth(int64_t{1}, al_nth(int64_t{2}, a));
      } else {
        return nullptr;
      }
    }();
    const auto tid = al_if(al_is_null(bn), [&]() { return nullptr; }, [&]() { return al_get(blkidx, bn); });
    if (al_is_int(tid) && (!(al_has(seen, tid)))) {
      return xa_air_opt_loop_lsr_succs_ops(
        al_tail(ops),
        blkidx,
        al_put(seen, tid, true),
        al_cons(tid, acc)
      );
    } else {
      return xa_air_opt_loop_lsr_succs_ops(al_tail(ops), blkidx, seen, acc);
    }
  }
}

/// Collects all CFG successor IDs of block `blk` (both terminator targets and abnormal instruction `blk-ref` targets).
// local
[[nodiscard]] AlVal xa_air_opt_loop_lsr_blk_succs(auto blk, auto blkidx, int64_t i, std::vector<AlVal> insts, int64_t ni, auto seen, auto acc) {
  if (i < ni) {
    const auto r = xa_air_opt_loop_lsr_succs_ops(xa_air_inst_args(al_vec_ref(insts, i)), blkidx, seen, acc);
    return xa_air_opt_loop_lsr_blk_succs(
      blk,
      blkidx,
      al_fx_add(i, int64_t{1}),
      insts,
      ni,
      al_head(r),
      al_tail(r)
    );
  } else {
    const auto tm = xa_air_blk_term(blk);
    if (al_is_null(tm)) {
      return acc;
    } else {
      return al_tail(xa_air_opt_loop_lsr_succs_ops(xa_air_term_args(tm), blkidx, seen, acc));
    }
  }
}

/// Prepends unvisited successors `ss` to `wl` and marks them in `reach`, returning `(wl . reach)`.
// local
[[nodiscard]] AlVal xa_air_opt_loop_lsr_add_unseen(auto ss, auto wl, auto reach) {
  if (al_is_null(ss)) {
    return al_cons(wl, reach);
  } else if (al_has(reach, al_head(ss))) {
    return xa_air_opt_loop_lsr_add_unseen(al_tail(ss), wl, reach);
  } else {
    return xa_air_opt_loop_lsr_add_unseen(
      al_tail(ss),
      al_cons(al_head(ss), wl),
      al_put(reach, al_head(ss), true)
    );
  }
}

/// Collects blocks reachable from header `h` up to `cap`, returning `(reach . succ-m)` or nil on cap overflow.
// local
[[nodiscard]] AlVal xa_air_opt_loop_lsr_reach(auto wl, auto blocks, auto blkidx, auto reach, auto succ_m, int64_t cap) {
  if (al_len(reach) > cap) {
    return nullptr;
  } else if (al_is_null(wl)) {
    return al_cons(reach, succ_m);
  } else {
    const auto b = al_head(wl);
    const auto blk = al_vec_ref(blocks, b);
    const auto is = xa_air_blk_insts(blk);
    const auto ss = xa_air_opt_loop_lsr_blk_succs(blk, blkidx, int64_t{0}, is, al_len(is), AlMap{}, nullptr);
    const auto pr = xa_air_opt_loop_lsr_add_unseen(ss, al_tail(wl), reach);
    return xa_air_opt_loop_lsr_reach(
      al_head(pr),
      blocks,
      blkidx,
      al_tail(pr),
      al_put(succ_m, b, ss),
      cap
    );
  }
}

/// Filters `rpo` to blocks in `reach`, reversing into reverse-RPO order.
// local
[[nodiscard]] AlVal xa_air_opt_loop_lsr_rev_reach(auto rpo, auto reach, auto acc) {
  if (al_is_null(rpo)) {
    return acc;
  } else if (al_has(reach, al_head(rpo))) {
    return xa_air_opt_loop_lsr_rev_reach(al_tail(rpo), reach, al_cons(al_head(rpo), acc));
  } else {
    return xa_air_opt_loop_lsr_rev_reach(al_tail(rpo), reach, acc);
  }
}

/// Records upward-exposed `'var` reads from `ops` (including `blk-ref`/`sw-arm` edge args) not in `defs`.
// local
[[nodiscard]] AlVal xa_air_opt_loop_lsr_ops_uses(auto ops, auto defs, auto uses) {
  if (al_is_null(ops)) {
    return uses;
  } else {
    const auto a = al_head(ops);
    if (al_truthy(xa_air_opt_licm_var_p(a))) {
      const auto vn = al_nth(int64_t{1}, a);
      return xa_air_opt_loop_lsr_ops_uses(
        al_tail(ops),
        defs,
        al_if((al_has(defs, vn) || al_has(uses, vn)), [&]() { return uses; }, [&]() { return al_put(uses, vn, true); })
      );
    } else if (al_is_pair(a) && al_eq(al_head(a), al_sym("blk-ref"))) {
      return xa_air_opt_loop_lsr_ops_uses(
        xa_append_fast(al_nth(int64_t{2}, a), al_tail(ops)),
        defs,
        uses
      );
    } else if (al_is_pair(a) &&
      al_eq(al_head(a), al_sym("sw-arm")) &&
      al_is_pair(al_nth(int64_t{2}, a)) &&
      al_eq(al_head(al_nth(int64_t{2}, a)), al_sym("blk-ref"))) {
      return xa_air_opt_loop_lsr_ops_uses(
        xa_append_fast(al_nth(int64_t{2}, al_nth(int64_t{2}, a)), al_tail(ops)),
        defs,
        uses
      );
    } else {
      return xa_air_opt_loop_lsr_ops_uses(al_tail(ops), defs, uses);
    }
  }
}

/// Scans `insts[i..ni)` forward, recording upward-exposed reads in `uses` and definitions in `defs`.
// local
[[nodiscard]] AlVal xa_air_opt_loop_lsr_blk_ud(std::vector<AlVal> insts, int64_t i, int64_t ni, auto uses, auto defs) {
  if (i >= ni) {
    return al_cons(uses, defs);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto u1 = xa_air_opt_loop_lsr_ops_uses(xa_air_inst_args(ins), defs, uses);
    const auto d1 = xa_air_opt_licm_name_set(xa_air_opt_licm_dst_list(xa_air_inst_dsts(ins), nullptr), defs);
    return xa_air_opt_loop_lsr_blk_ud(insts, al_fx_add(i, int64_t{1}), ni, u1, d1);
  }
}

/// Builds `(uses . defs)` map for every block in `rbids` (params in `defs`, terminator/exit edge args in `uses`).
// local
[[nodiscard]] AlVal xa_air_opt_loop_lsr_ud_map(auto rbids, auto blocks, auto acc) {
  if (al_is_null(rbids)) {
    return acc;
  } else {
    const auto b = al_head(rbids);
    const auto blk = al_vec_ref(blocks, b);
    const auto is = xa_air_blk_insts(blk);
    const auto tm = xa_air_blk_term(blk);
    const auto pd = xa_air_opt_licm_name_set(
      xa_air_opt_licm_dst_list(xa_air_blk_params(blk), nullptr),
      AlMap{}
    );
    const auto ud = xa_air_opt_loop_lsr_blk_ud(is, int64_t{0}, al_len(is), AlMap{}, pd);
    const auto u2 = al_if(al_is_null(tm), [&]() { return al_head(ud); }, [&]() { return xa_air_opt_loop_lsr_ops_uses(xa_air_term_args(tm), al_tail(ud), al_head(ud)); });
    return xa_air_opt_loop_lsr_ud_map(
      al_tail(rbids),
      blocks,
      al_put(acc, b, al_cons(u2, al_tail(ud)))
    );
  }
}

/// Unions `lin[s] \ defs` for every successor `s` in `ss` into `acc`.
// local
[[nodiscard]] AlVal xa_air_opt_loop_lsr_succs_in(auto ss, auto lin, auto defs, auto acc) {
  if (al_is_null(ss)) {
    return acc;
  } else {
    const auto li = al_get(lin, al_head(ss));
    return xa_air_opt_loop_lsr_succs_in(
      al_tail(ss),
      lin,
      defs,
      al_if(al_is_null(li), [&]() { return acc; }, [&]() { return xa_air_opt_licm_lv_union(al_map_keys(li), li, defs, acc); })
    );
  }
}

/// One backward CFG liveness pass over `rbids`: `lin[b] = uses[b] U ((U_{s in succs[b]} lin[s]) \ defs[b])`.
// local
[[nodiscard]] AlVal xa_air_opt_loop_lsr_live_pass(auto rbids, auto ud_m, auto succ_m, auto lin, auto chg) {
  if (al_is_null(rbids)) {
    return al_cons(lin, chg);
  } else {
    const auto b = al_head(rbids);
    const auto ud = al_get(ud_m, b);
    const auto old = al_get(lin, b);
    const auto in1 = xa_air_opt_loop_lsr_succs_in(al_get(succ_m, b), lin, al_tail(ud), al_head(ud));
    const auto grew = (al_is_null(old) || (!(al_len(in1) == al_len(old))));
    return xa_air_opt_loop_lsr_live_pass(
      al_tail(rbids),
      ud_m,
      succ_m,
      al_put(lin, b, in1),
      al_or(chg, [&]() -> AlVal { return grew; })
    );
  }
}

/// Iterates backward CFG liveness to a fixpoint over `rbids` (returns nil if cap `lim` is exceeded).
// local
[[nodiscard]] AlVal xa_air_opt_loop_lsr_live_fix(auto rbids, auto ud_m, auto succ_m, auto lin, int64_t k, int64_t lim) {
  const auto r = xa_air_opt_loop_lsr_live_pass(rbids, ud_m, succ_m, lin, nullptr);
  if (!al_truthy(al_tail(r))) {
    return al_head(r);
  } else if (k >= lim) {
    return nullptr;
  } else {
    return xa_air_opt_loop_lsr_live_fix(
      rbids,
      ud_m,
      succ_m,
      al_head(r),
      al_fx_add(k, int64_t{1}),
      lim
    );
  }
}

/// Counts distinct canonicalized non-rematerializable `'gp` values in `ks` defined outside loop `lp`.
// local
[[nodiscard]] int64_t xa_air_opt_loop_lsr_count_gp(auto ks, auto lp, auto fx, auto inv) {
  if (al_is_null(ks)) {
    return al_len(inv);
  } else {
    const auto u = xa_air_opt_loop_lsr_canon_var(al_head(ks), fx, int64_t{0});
    const auto vt = al_at_c<2>(fx);
    const auto st = [&]() -> AlVal {
      if ((!(al_has(inv, u))) &&
        al_eq(xa_air_opt_licm_rclass(xa_air_opt_licm_type_of(u, vt)), al_sym("gp"))) {
        return xa_air_opt_licm_site(u, vt, al_at_c<0>(fx));
      } else {
        return nullptr;
      }
    }();
    const auto add = (al_is_pair(st) &&
      (!(al_has(al_at_c<1>(lp), al_nth(int64_t{0}, st)))) &&
      (!(al_truthy(xa_air_opt_loop_lsr_remat_p(al_nth(int64_t{1}, st))))));
    return xa_air_opt_loop_lsr_count_gp(
      al_tail(ks),
      lp,
      fx,
      al_if(al_truthy(add), [&]() { return al_put(inv, u, true); }, [&]() { return inv; })
    );
  }
}

/// Counts distinct meaningful `'gp` values live-through loop `lp` (live-in at header `h` via CFG liveness).
/// Fails closed to 8 if the reachable CFG exceeds the liveness budget.
[[nodiscard]] int64_t xa_air_opt_loop_lsr_inv_gp(auto lp, auto fx) {
  const auto h = al_at_c<0>(lp);
  const auto blocks = al_at_c<0>(fx);
  const auto blkidx = al_at_c<1>(fx);
  const auto rr = xa_air_opt_loop_lsr_reach(
    al_list(h),
    blocks,
    blkidx,
    al_put(AlMap{}, h, true),
    AlMap{},
    int64_t{512}
  );
  if (al_is_null(rr)) {
    return int64_t{8};
  } else {
    const auto rb0 = xa_air_opt_loop_lsr_rev_reach(al_at_c<4>(fx), al_head(rr), nullptr);
    const auto rbids = al_if((xa_list_len(rb0) == al_len(al_head(rr))), [&]() { return rb0; }, [&]() { return al_map_keys(al_head(rr)); });
    const auto ud_m = xa_air_opt_loop_lsr_ud_map(rbids, blocks, AlMap{});
    const auto lin = xa_air_opt_loop_lsr_live_fix(rbids, ud_m, al_tail(rr), AlMap{}, int64_t{0}, int64_t{32});
    if (al_is_null(lin)) {
      return int64_t{8};
    } else {
      const auto lh = al_get(lin, h);
      if (al_is_null(lh)) {
        return int64_t{0};
      } else {
        return xa_air_opt_loop_lsr_count_gp(al_map_keys(lh), lp, fx, AlMap{});
      }
    }
  }
}

/// Applies `xa-air-m4b-opt-l-fn-pre` to each function in `fns` (used by `xa-air-opt-ptw-order-dump`).
// local
[[nodiscard]] AlVal xa_air_opt_r4_m4b_pre_loop(auto fns, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    return xa_air_opt_r4_m4b_pre_loop(
      al_tail(fns),
      al_cons(xa_air_m4b_opt_l_fn_pre(al_head(fns)), acc)
    );
  }
}

/// Applies `xa-air-m4b-opt-l-fn-post-ro` to each function in `fns` (used by `xa-air-opt-ptw-order-dump`).
// local
[[nodiscard]] AlVal xa_air_opt_r4_m4b_post_loop(auto fns, auto ro_fns, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    return xa_air_opt_r4_m4b_post_loop(
      al_tail(fns),
      ro_fns,
      al_cons(xa_air_m4b_opt_l_fn_post_ro(al_head(fns), ro_fns), acc)
    );
  }
}

/// Debugging entry (`alien-compiler --call xa-air-opt-ptw-order-dump --file-arg f.air`): dumps `(std-pre m4b-pre std-post m4b-post)`
/// printed AIR-L strings to verify shift-factoring pass order and parity across both the standard and M4b pipelines.
[[nodiscard]] AlVal xa_air_opt_ptw_order_dump(auto src) {
  const auto pr = xa_air_parse_str(src);
  if (al_truthy(xa_air_err_p(pr))) {
    return al_tail(pr);
  } else {
    const auto m = al_tail(pr);
    const auto nm = xa_air_mod_name(m);
    const auto md = xa_air_mod_data(m);
    const auto at = xa_air_mod_attrs(m);
    const auto fns0 = xa_air_opt_kd_mod_pass(xa_air_mod_funcs(m), md);
    const auto sp = xa_air_opt_l_fns_pre_loop(fns0, nullptr);
    const auto mp = xa_air_opt_r4_m4b_pre_loop(fns0, nullptr);
    const auto so = xa_air_ptw_post_fns_data(xa_air_ptw_mod_pass_safe(sp, md), md);
    const auto m0 = xa_air_ipa_svnm_promote_x64(xa_air_opt_l_inline_ro_loop_fns(xa_air_ipa_len_range_l_mod(xa_air_ptw_mod_pass_safe(mp, md), md)));
    const auto mo = xa_air_opt_r2_post_mod(xa_air_opt_l_inline_straight_mod(xa_air_opt_r4_m4b_post_loop(m0, xa_air_pwf_ro_fns(m0, AlMap{}), nullptr)));
    return al_list(
      xa_air_print_mod(xa_air_mk_mod(nm, md, sp, at)),
      xa_air_print_mod(xa_air_mk_mod(nm, md, mp, at)),
      xa_air_print_mod(xa_air_mk_mod(nm, md, so, at)),
      xa_air_print_mod(xa_air_mk_mod(nm, md, mo, at))
    );
  }
}

