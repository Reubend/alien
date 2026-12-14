// [Alien pure view (cpp) | 79 fns, 6 structs | 0 effectful]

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
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}
inline std::string al_bytes_byte(int64_t b) { return std::string(1, static_cast<char>(b & 255)); }

namespace acr_h3_qpack {

// export: qpackentry, make-qpackentry, qpackentry-abs-idx, qpackentry-name, qpackentry-value, qpackentry-size, qpacksecref, make-qpacksecref, qpacksecref-ric, qpacksecref-min-ref, qpacktable, make-qpacktable, qpacktable-max-cap, qpacktable-peer-max-cap, qpacktable-cap, qpacktable-size, qpacktable-insert-count, qpacktable-dropped-count, qpacktable-known-received, qpacktable-max-blocked, qpacktable-entries, qpacktable-unacked, qpacktable-unacked-count, qpacktable-huff, qpackstreamres, qpackstreamres-tbl, qpackstreamres-rest, qpackstreamres-err, qpackencres, qpackencres-tbl, qpackencres-enc-insts, qpackencres-block, qpackencres-ric, qpackdecres, qpackdecres-status, qpackdecres-fields, qpackdecres-ric, qpackdecres-err, qpack-static-count, qpack-static-name, qpack-static-val, qpack-static-entry, qpack-static-find, qpack-encode-int, qpack-decode-int, qpack-encode-str, qpack-decode-str, qpack-entry-size, qpack-table-new, qpack-table-new-encoder, qpack-table-set-cap, qpack-table-insert, qpack-table-get-abs, qpack-table-find, qpack-table-blocked-count, qpack-encode-ric, qpack-decode-ric, qpack-enc-set-cap, qpack-enc-insert-name-ref, qpack-enc-insert-literal, qpack-enc-duplicate, qpack-enc-section-ack, qpack-enc-stream-cancel, qpack-enc-ic-inc, qpack-enc-stream-need, qpack-apply-encoder-stream, qpack-apply-decoder-stream, qpack-encode-field-section-static, qpack-decode-field-section-static, qpack-encode-section-dyn, qpack-encode-section-stream, qpack-decode-section-dyn

// namespace huff = acr_huff  (import acr_huff)
// namespace res = result  (import result)

/// One entry stored in the QPACK dynamic table with its RFC 9204 Section 3.2.1 byte size.
struct QpackEntry {
  int64_t abs_idx;
  std::string name;
  std::string value;
  int64_t size;
};

[[nodiscard]] inline QpackEntry make_qpackentry(int64_t abs_idx, std::string name, std::string value, int64_t size) {
  return QpackEntry{std::move(abs_idx), std::move(name), std::move(value), std::move(size)};
}

/// One unacknowledged field section sent on a stream: its Required Insert Count (> 0) and lowest
/// referenced absolute dynamic entry index (>= 0, < ric).
struct QpackSecRef {
  int64_t ric;
  int64_t min_ref;
};

[[nodiscard]] inline QpackSecRef make_qpacksecref(int64_t ric, int64_t min_ref) {
  return QpackSecRef{std::move(ric), std::move(min_ref)};
}

/// QPACK dynamic table state: FIFO ring indexed by absolute insert count, peer's advertised
/// SETTINGS_QPACK_MAX_TABLE_CAPACITY (for MaxEntries), per-stream unacknowledged refs with a running
/// section count, and Huffman table.
struct QpackTable {
  int64_t max_cap;
  int64_t peer_max_cap;
  int64_t cap;
  int64_t size;
  int64_t insert_count;
  int64_t dropped_count;
  int64_t known_received;
  int64_t max_blocked;
  std::unordered_map<int64_t, QpackEntry> entries;
  std::unordered_map<int64_t, std::vector<QpackSecRef>> unacked;
  int64_t unacked_count;
  huff::Hufftable huff;
};

[[nodiscard]] inline QpackTable make_qpacktable(int64_t max_cap, int64_t peer_max_cap, int64_t cap, int64_t size, int64_t insert_count, int64_t dropped_count, int64_t known_received, int64_t max_blocked, std::unordered_map<int64_t, QpackEntry> entries, std::unordered_map<int64_t, std::vector<QpackSecRef>> unacked, int64_t unacked_count, huff::Hufftable huff) {
  return QpackTable{std::move(max_cap), std::move(peer_max_cap), std::move(cap), std::move(size), std::move(insert_count), std::move(dropped_count), std::move(known_received), std::move(max_blocked), std::move(entries), std::move(unacked), std::move(unacked_count), std::move(huff)};
}

/// Result of applying an encoder or decoder unidirectional stream buffer.
struct QpackStreamRes {
  QpackTable tbl;
  std::string rest;
  int64_t err;
};

[[nodiscard]] inline QpackStreamRes make_qpackstreamres(QpackTable tbl, std::string rest, int64_t err) {
  return QpackStreamRes{std::move(tbl), std::move(rest), std::move(err)};
}

/// Result of dynamic QPACK field section encoding: updated table, encoder stream bytes, block, and RIC.
struct QpackEncRes {
  QpackTable tbl;
  std::string enc_insts;
  std::string block;
  int64_t ric;
};

[[nodiscard]] inline QpackEncRes make_qpackencres(QpackTable tbl, std::string enc_insts, std::string block, int64_t ric) {
  return QpackEncRes{std::move(tbl), std::move(enc_insts), std::move(block), std::move(ric)};
}

/// Result of dynamic QPACK field section decoding: status 0 ok, 1 blocked (needs ric), 2 error (512).
struct QpackDecRes {
  int64_t status;
  std::vector<std::pair<std::string, std::string>> fields;
  int64_t ric;
  int64_t err;
};

[[nodiscard]] inline QpackDecRes make_qpackdecres(int64_t status, std::vector<std::pair<std::string, std::string>> fields, int64_t ric, int64_t err) {
  return QpackDecRes{std::move(status), std::move(fields), std::move(ric), std::move(err)};
}

/// Largest prefix integer accepted (2^53 - 1) so arithmetic never overflows 61-bit fixnums.
// local
[[nodiscard]] int64_t qint_max() {
  return int64_t{9007199254740991LL};
}

/// Maximum uncompressed field section size (RFC 9114 Section 4.2.2) and field line count.
// local
[[nodiscard]] int64_t max_field_section_size() {
  return int64_t{65536};
}

// local
[[nodiscard]] int64_t max_field_lines() {
  return int64_t{1024};
}

/// Hard ceiling on dynamic table capacity to prevent unbounded memory claims.
// local
[[nodiscard]] int64_t hard_max_table_cap() {
  return int64_t{65536};
}

/// Maximum tracked unacknowledged dynamic field sections per connection (RFC 9204 DoS bound).
// local
[[nodiscard]] int64_t max_unacked_sections() {
  return int64_t{256};
}

/// Emit the continuation bytes of a prefix integer, 7 bits at a time.
// local
[[nodiscard]] std::string qint_tail(int64_t v, std::vector<std::string> acc) {
  if (v < int64_t{128}) {
    return al_bytes_concat(al_reverse(al_cons(al_bytes_byte(v), acc)));
  } else {
    return qint_tail(
      al_shr(v, int64_t{7}),
      al_cons(al_bytes_byte((int64_t{128} | (v & int64_t{127}))), acc)
    );
  }
}

/// Encode v with an n-bit prefix (clamped to 1..8, v >= 0); flags supplies the bits above the prefix.
[[nodiscard]] std::string qpack_encode_int(int64_t flags, int64_t n, int64_t v) {
  const auto nb = [&]() -> AlVal {
    if (n < int64_t{1}) {
      return int64_t{1};
    } else if (n > int64_t{8}) {
      return int64_t{8};
    } else {
      return n;
    }
  }();
  const auto val = ((v < int64_t{0}) ? int64_t{0} : v);
  const auto maxp = al_fx_sub(al_shl(int64_t{1}, nb), int64_t{1});
  const auto fmask = (flags & (int64_t{255} ^ maxp));
  if (val < maxp) {
    return al_bytes_byte((fmask | val));
  } else {
    return al_cat(al_bytes_byte((fmask | maxp)), qint_tail(al_fx_sub(val, maxp), {}));
  }
}

/// Fold continuation bytes, rejecting shifts beyond 49 bits and values above qint-max.
// local
[[nodiscard]] std::optional<std::pair<int64_t, int64_t>> qint_loop(std::string s, int64_t off, int64_t acc, int64_t shift) {
  if ((off >= al_len(s)) || (shift > int64_t{49})) {
    return std::nullopt;
  } else if (al_at(s, off) < int64_t{128}) {
    const auto v = al_fx_add(acc, al_shl(al_at(s, off), shift));
    if ((v < int64_t{0}) || (v > qint_max())) {
      return std::nullopt;
    } else {
      return al_cons(v, al_fx_add(off, int64_t{1}));
    }
  } else {
    return qint_loop(
      s,
      al_fx_add(off, int64_t{1}),
      al_fx_add(acc, al_shl((al_at(s, off) & int64_t{127}), shift)),
      al_fx_add(shift, int64_t{7})
    );
  }
}

/// Decode an n-bit prefix integer at off as (value . next-offset), or nil when truncated/oversized.
[[nodiscard]] std::optional<std::pair<int64_t, int64_t>> qpack_decode_int(std::string s, int64_t off, int64_t n) {
  if ((off < int64_t{0}) || (off >= al_len(s)) || (n < int64_t{1}) || (n > int64_t{8})) {
    return std::nullopt;
  } else {
    const auto maxp = al_fx_sub(al_shl(int64_t{1}, n), int64_t{1});
    const auto v = (al_at(s, off) & maxp);
    if (v < maxp) {
      return al_cons(v, al_fx_add(off, int64_t{1}));
    } else {
      return qint_loop(s, al_fx_add(off, int64_t{1}), maxp, int64_t{0});
    }
  }
}

/// Encode a string literal with an n-bit length prefix under flags, optionally using Huffman coding
/// when use-huff is set and the Huffman form is strictly shorter than raw bytes.
[[nodiscard]] std::string qpack_encode_str(int64_t flags, int64_t n, std::string s, bool use_huff, std::optional<huff::Hufftable> ht) {
  if (use_huff && (!al_is_null(ht)) && (al_len(s) > int64_t{0})) {
    const auto hs = huff::acr_huff_encode_with(ht, s);
    if (al_len(hs) < al_len(s)) {
      return al_cat(qpack_encode_int((flags | al_shl(int64_t{1}, n)), n, al_len(hs)), hs);
    } else {
      return al_cat(qpack_encode_int(flags, n, al_len(s)), s);
    }
  } else {
    return al_cat(qpack_encode_int(flags, n, al_len(s)), s);
  }
}

/// Decode a string literal whose H bit is bit n of the first byte, enforcing max-out decoded bytes.
/// Rejects Huffman strings when allow-huff is nil, and rejects invalid RFC 7541 padding/EOS when t.
[[nodiscard]] std::optional<std::pair<std::string, int64_t>> qpack_decode_str(std::string s, int64_t off, int64_t n, bool allow_huff, std::optional<huff::Hufftable> ht, int64_t max_out) {
  if ((off < int64_t{0}) || (off >= al_len(s)) || (n < int64_t{1}) || (n > int64_t{7})) {
    return std::nullopt;
  } else {
    const auto hbit = (!((al_at(s, off) & al_shl(int64_t{1}, n)) == int64_t{0}));
    if (al_truthy(hbit) && (!allow_huff)) {
      return std::nullopt;
    } else {
      const auto r = qpack_decode_int(s, off, n);
      if (al_is_null(r) ||
        (al_head(r) < int64_t{0}) ||
        (al_head(r) > al_fx_sub(al_len(s), al_tail(r)))) {
        return std::nullopt;
      } else {
        const auto start = al_tail(r);
        const auto end = al_fx_add(start, al_head(r));
        if (!al_truthy(hbit)) {
          if (al_head(r) > max_out) {
            return std::nullopt;
          } else {
            return al_cons(al_sub(s, start, end), end);
          }
        } else {
          const auto tbl = al_if(al_is_null(ht), [&]() { return huff::acr_huff_build_table(); }, [&]() { return ht; });
          (void)(huff::acr_huff_decode_range_with(tbl, s, start, end, max_out));
          if (false) {
            return al_cons(v, end);
          }
          if (false) {
            return std::nullopt;
          }
          return std::nullopt;
        }
      }
    }
  }
}

/// Number of RFC 9204 static table entries.
[[nodiscard]] int64_t qpack_static_count() {
  return int64_t{99};
}

/// Zero-allocation O(1) lookup of static table field name for indices 0..49.
// local
[[nodiscard]] std::string st_name_lo(int64_t i) {
  const auto xar_case_k = i;
  switch (al_int(xar_case_k)) {
    case int64_t{0}:
    {
      return ":authority";
    }
    case int64_t{1}:
    {
      return ":path";
    }
    case int64_t{2}:
    {
      return "age";
    }
    case int64_t{3}:
    {
      return "content-disposition";
    }
    case int64_t{4}:
    {
      return "content-length";
    }
    case int64_t{5}:
    {
      return "cookie";
    }
    case int64_t{6}:
    {
      return "date";
    }
    case int64_t{7}:
    {
      return "etag";
    }
    case int64_t{8}:
    {
      return "if-modified-since";
    }
    case int64_t{9}:
    {
      return "if-none-match";
    }
    case int64_t{10}:
    {
      return "last-modified";
    }
    case int64_t{11}:
    {
      return "link";
    }
    case int64_t{12}:
    {
      return "location";
    }
    case int64_t{13}:
    {
      return "referer";
    }
    case int64_t{14}:
    {
      return "set-cookie";
    }
    case int64_t{15}:
    {
      return ":method";
    }
    case int64_t{16}:
    {
      return ":method";
    }
    case int64_t{17}:
    {
      return ":method";
    }
    case int64_t{18}:
    {
      return ":method";
    }
    case int64_t{19}:
    {
      return ":method";
    }
    case int64_t{20}:
    {
      return ":method";
    }
    case int64_t{21}:
    {
      return ":method";
    }
    case int64_t{22}:
    {
      return ":scheme";
    }
    case int64_t{23}:
    {
      return ":scheme";
    }
    case int64_t{24}:
    {
      return ":status";
    }
    case int64_t{25}:
    {
      return ":status";
    }
    case int64_t{26}:
    {
      return ":status";
    }
    case int64_t{27}:
    {
      return ":status";
    }
    case int64_t{28}:
    {
      return ":status";
    }
    case int64_t{29}:
    {
      return "accept";
    }
    case int64_t{30}:
    {
      return "accept";
    }
    case int64_t{31}:
    {
      return "accept-encoding";
    }
    case int64_t{32}:
    {
      return "accept-ranges";
    }
    case int64_t{33}:
    {
      return "access-control-allow-headers";
    }
    case int64_t{34}:
    {
      return "access-control-allow-headers";
    }
    case int64_t{35}:
    {
      return "access-control-allow-origin";
    }
    case int64_t{36}:
    {
      return "cache-control";
    }
    case int64_t{37}:
    {
      return "cache-control";
    }
    case int64_t{38}:
    {
      return "cache-control";
    }
    case int64_t{39}:
    {
      return "cache-control";
    }
    case int64_t{40}:
    {
      return "cache-control";
    }
    case int64_t{41}:
    {
      return "cache-control";
    }
    case int64_t{42}:
    {
      return "content-encoding";
    }
    case int64_t{43}:
    {
      return "content-encoding";
    }
    case int64_t{44}:
    {
      return "content-type";
    }
    case int64_t{45}:
    {
      return "content-type";
    }
    case int64_t{46}:
    {
      return "content-type";
    }
    case int64_t{47}:
    {
      return "content-type";
    }
    case int64_t{48}:
    {
      return "content-type";
    }
    case int64_t{49}:
    {
      return "content-type";
    }
    default: {
      return "";
    }
  }
}

/// Zero-allocation O(1) lookup of static table field name for indices 50..98.
// local
[[nodiscard]] std::string st_name_hi(int64_t i) {
  const auto xar_case_k = i;
  switch (al_int(xar_case_k)) {
    case int64_t{50}:
    {
      return "content-type";
    }
    case int64_t{51}:
    {
      return "content-type";
    }
    case int64_t{52}:
    {
      return "content-type";
    }
    case int64_t{53}:
    {
      return "content-type";
    }
    case int64_t{54}:
    {
      return "content-type";
    }
    case int64_t{55}:
    {
      return "range";
    }
    case int64_t{56}:
    {
      return "strict-transport-security";
    }
    case int64_t{57}:
    {
      return "strict-transport-security";
    }
    case int64_t{58}:
    {
      return "strict-transport-security";
    }
    case int64_t{59}:
    {
      return "vary";
    }
    case int64_t{60}:
    {
      return "vary";
    }
    case int64_t{61}:
    {
      return "x-content-type-options";
    }
    case int64_t{62}:
    {
      return "x-xss-protection";
    }
    case int64_t{63}:
    {
      return ":status";
    }
    case int64_t{64}:
    {
      return ":status";
    }
    case int64_t{65}:
    {
      return ":status";
    }
    case int64_t{66}:
    {
      return ":status";
    }
    case int64_t{67}:
    {
      return ":status";
    }
    case int64_t{68}:
    {
      return ":status";
    }
    case int64_t{69}:
    {
      return ":status";
    }
    case int64_t{70}:
    {
      return ":status";
    }
    case int64_t{71}:
    {
      return ":status";
    }
    case int64_t{72}:
    {
      return "accept-language";
    }
    case int64_t{73}:
    {
      return "access-control-allow-credentials";
    }
    case int64_t{74}:
    {
      return "access-control-allow-credentials";
    }
    case int64_t{75}:
    {
      return "access-control-allow-headers";
    }
    case int64_t{76}:
    {
      return "access-control-allow-methods";
    }
    case int64_t{77}:
    {
      return "access-control-allow-methods";
    }
    case int64_t{78}:
    {
      return "access-control-allow-methods";
    }
    case int64_t{79}:
    {
      return "access-control-expose-headers";
    }
    case int64_t{80}:
    {
      return "access-control-request-headers";
    }
    case int64_t{81}:
    {
      return "access-control-request-method";
    }
    case int64_t{82}:
    {
      return "access-control-request-method";
    }
    case int64_t{83}:
    {
      return "alt-svc";
    }
    case int64_t{84}:
    {
      return "authorization";
    }
    case int64_t{85}:
    {
      return "content-security-policy";
    }
    case int64_t{86}:
    {
      return "early-data";
    }
    case int64_t{87}:
    {
      return "expect-ct";
    }
    case int64_t{88}:
    {
      return "forwarded";
    }
    case int64_t{89}:
    {
      return "if-range";
    }
    case int64_t{90}:
    {
      return "origin";
    }
    case int64_t{91}:
    {
      return "purpose";
    }
    case int64_t{92}:
    {
      return "server";
    }
    case int64_t{93}:
    {
      return "timing-allow-origin";
    }
    case int64_t{94}:
    {
      return "upgrade-insecure-requests";
    }
    case int64_t{95}:
    {
      return "user-agent";
    }
    case int64_t{96}:
    {
      return "x-forwarded-for";
    }
    case int64_t{97}:
    {
      return "x-frame-options";
    }
    case int64_t{98}:
    {
      return "x-frame-options";
    }
    default: {
      return "";
    }
  }
}

/// Zero-allocation O(1) lookup of static table field value for indices 0..49.
// local
[[nodiscard]] std::string st_val_lo(int64_t i) {
  const auto xar_case_k = i;
  switch (al_int(xar_case_k)) {
    case int64_t{1}:
    {
      return "/";
    }
    case int64_t{2}:
    {
      return "0";
    }
    case int64_t{4}:
    {
      return "0";
    }
    case int64_t{15}:
    {
      return "CONNECT";
    }
    case int64_t{16}:
    {
      return "DELETE";
    }
    case int64_t{17}:
    {
      return "GET";
    }
    case int64_t{18}:
    {
      return "HEAD";
    }
    case int64_t{19}:
    {
      return "OPTIONS";
    }
    case int64_t{20}:
    {
      return "POST";
    }
    case int64_t{21}:
    {
      return "PUT";
    }
    case int64_t{22}:
    {
      return "http";
    }
    case int64_t{23}:
    {
      return "https";
    }
    case int64_t{24}:
    {
      return "103";
    }
    case int64_t{25}:
    {
      return "200";
    }
    case int64_t{26}:
    {
      return "304";
    }
    case int64_t{27}:
    {
      return "404";
    }
    case int64_t{28}:
    {
      return "503";
    }
    case int64_t{29}:
    {
      return "*/*";
    }
    case int64_t{30}:
    {
      return "application/dns-message";
    }
    case int64_t{31}:
    {
      return "gzip, deflate, br";
    }
    case int64_t{32}:
    {
      return "bytes";
    }
    case int64_t{33}:
    {
      return "cache-control";
    }
    case int64_t{34}:
    {
      return "content-type";
    }
    case int64_t{35}:
    {
      return "*";
    }
    case int64_t{36}:
    {
      return "max-age=0";
    }
    case int64_t{37}:
    {
      return "max-age=2592000";
    }
    case int64_t{38}:
    {
      return "max-age=604800";
    }
    case int64_t{39}:
    {
      return "no-cache";
    }
    case int64_t{40}:
    {
      return "no-store";
    }
    case int64_t{41}:
    {
      return "public, max-age=31536000";
    }
    case int64_t{42}:
    {
      return "br";
    }
    case int64_t{43}:
    {
      return "gzip";
    }
    case int64_t{44}:
    {
      return "application/dns-message";
    }
    case int64_t{45}:
    {
      return "application/javascript";
    }
    case int64_t{46}:
    {
      return "application/json";
    }
    case int64_t{47}:
    {
      return "application/x-www-form-urlencoded";
    }
    case int64_t{48}:
    {
      return "image/gif";
    }
    case int64_t{49}:
    {
      return "image/jpeg";
    }
    default: {
      return "";
    }
  }
}

/// Zero-allocation O(1) lookup of static table field value for indices 50..98.
// local
[[nodiscard]] std::string st_val_hi(int64_t i) {
  const auto xar_case_k = i;
  switch (al_int(xar_case_k)) {
    case int64_t{50}:
    {
      return "image/png";
    }
    case int64_t{51}:
    {
      return "text/css";
    }
    case int64_t{52}:
    {
      return "text/html; charset=utf-8";
    }
    case int64_t{53}:
    {
      return "text/plain";
    }
    case int64_t{54}:
    {
      return "text/plain;charset=utf-8";
    }
    case int64_t{55}:
    {
      return "bytes=0-";
    }
    case int64_t{56}:
    {
      return "max-age=31536000";
    }
    case int64_t{57}:
    {
      return "max-age=31536000; includesubdomains";
    }
    case int64_t{58}:
    {
      return "max-age=31536000; includesubdomains; preload";
    }
    case int64_t{59}:
    {
      return "accept-encoding";
    }
    case int64_t{60}:
    {
      return "origin";
    }
    case int64_t{61}:
    {
      return "nosniff";
    }
    case int64_t{62}:
    {
      return "1; mode=block";
    }
    case int64_t{63}:
    {
      return "100";
    }
    case int64_t{64}:
    {
      return "204";
    }
    case int64_t{65}:
    {
      return "206";
    }
    case int64_t{66}:
    {
      return "302";
    }
    case int64_t{67}:
    {
      return "400";
    }
    case int64_t{68}:
    {
      return "403";
    }
    case int64_t{69}:
    {
      return "421";
    }
    case int64_t{70}:
    {
      return "425";
    }
    case int64_t{71}:
    {
      return "500";
    }
    case int64_t{73}:
    {
      return "FALSE";
    }
    case int64_t{74}:
    {
      return "TRUE";
    }
    case int64_t{75}:
    {
      return "*";
    }
    case int64_t{76}:
    {
      return "get";
    }
    case int64_t{77}:
    {
      return "get, post, options";
    }
    case int64_t{78}:
    {
      return "options";
    }
    case int64_t{79}:
    {
      return "content-length";
    }
    case int64_t{80}:
    {
      return "content-type";
    }
    case int64_t{81}:
    {
      return "get";
    }
    case int64_t{82}:
    {
      return "post";
    }
    case int64_t{83}:
    {
      return "clear";
    }
    case int64_t{85}:
    {
      return "script-src 'none'; object-src 'none'; base-uri 'none'";
    }
    case int64_t{86}:
    {
      return "1";
    }
    case int64_t{91}:
    {
      return "prefetch";
    }
    case int64_t{93}:
    {
      return "*";
    }
    case int64_t{94}:
    {
      return "1";
    }
    case int64_t{97}:
    {
      return "deny";
    }
    case int64_t{98}:
    {
      return "sameorigin";
    }
    default: {
      return "";
    }
  }
}

/// Static table field name for index i (0..98).
[[nodiscard]] std::string qpack_static_name(int64_t i) {
  if (i < int64_t{50}) {
    return st_name_lo(i);
  } else {
    return st_name_hi(i);
  }
}

/// Static table field value for index i (0..98).
[[nodiscard]] std::string qpack_static_val(int64_t i) {
  if (i < int64_t{50}) {
    return st_val_lo(i);
  } else {
    return st_val_hi(i);
  }
}

/// Static table entry i (0..98) as (name . value).
[[nodiscard]] std::pair<std::string, std::string> qpack_static_entry(int64_t i) {
  return std::pair<std::string, std::string>{qpack_static_name(i), qpack_static_val(i)};
}

/// Linear scan of static table entries from i..98; returns matching index or -1.
// local
[[nodiscard]] int64_t st_find_loop(std::string name, std::string value, bool want_value, int64_t i) {
  if (i >= int64_t{99}) {
    return int64_t{-1};
  } else if (al_equal(qpack_static_name(i), name) &&
    ((!want_value) || al_equal(qpack_static_val(i), value))) {
    return i;
  } else {
    return st_find_loop(name, value, want_value, al_fx_add(i, int64_t{1}));
  }
}

/// Find first static table entry matching name (and value when want-value), or -1.
[[nodiscard]] int64_t qpack_static_find(std::string name, std::string value, bool want_value) {
  return st_find_loop(name, value, want_value, int64_t{0});
}

/// RFC 9204 Section 3.2.1 entry size: len(name) + len(value) + 32.
[[nodiscard]] int64_t qpack_entry_size(std::string name, std::string value) {
  return al_fx_add(int64_t{32}, al_fx_add(al_len(name), al_len(value)));
}

/// Construct an empty QPACK dynamic table bounded by max-cap and max-blocked streams.
[[nodiscard]] QpackTable qpack_table_new(int64_t max_cap, int64_t max_blocked) {
  const auto mc = [&]() -> AlVal {
    if (max_cap < int64_t{0}) {
      return int64_t{0};
    } else if (max_cap > hard_max_table_cap()) {
      return hard_max_table_cap();
    } else {
      return max_cap;
    }
  }();
  const auto mb = [&]() -> AlVal {
    if (max_blocked < int64_t{0}) {
      return int64_t{0};
    } else if (max_blocked > int64_t{1024}) {
      return int64_t{1024};
    } else {
      return max_blocked;
    }
  }();
  return make_qpacktable(
    mc,
    mc,
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    mb,
    AlMap{},
    AlMap{},
    int64_t{0},
    huff::acr_huff_build_table()
  );
}

/// Construct an encoder QPACK dynamic table storing peer's advertised SETTINGS_QPACK_MAX_TABLE_CAPACITY
/// separately from the active capacity eff-cap (RFC 9204 Section 3.2.3 & Section 4.5.1.1).
[[nodiscard]] std::optional<QpackTable> qpack_table_new_encoder(int64_t peer_max_cap, int64_t eff_cap, int64_t max_blocked) {
  if ((peer_max_cap < int64_t{0}) || (eff_cap < int64_t{0})) {
    return std::nullopt;
  } else {
    const auto pmc = al_if((peer_max_cap > qint_max()), [&]() { return qint_max(); }, [&]() { return peer_max_cap; });
    const auto lim = al_if((pmc < hard_max_table_cap()), [&]() { return pmc; }, [&]() { return hard_max_table_cap(); });
    const auto ec = al_if((eff_cap > lim), [&]() { return lim; }, [&]() { return eff_cap; });
    const auto mb = [&]() -> AlVal {
      if (max_blocked < int64_t{0}) {
        return int64_t{0};
      } else if (max_blocked > int64_t{1024}) {
        return int64_t{1024};
      } else {
        return max_blocked;
      }
    }();
    return make_qpacktable(
      ec,
      pmc,
      ec,
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      mb,
      AlMap{},
      AlMap{},
      int64_t{0},
      huff::acr_huff_build_table()
    );
  }
}

/// True when a QpackTable's counters, caps, and entry map length are structurally consistent.
// local
[[nodiscard]] bool table_consistent_p(QpackTable t) {
  const auto mc = t.max_cap;
  const auto cap = t.cap;
  const auto sz = t.size;
  const auto ic = t.insert_count;
  const auto dr = t.dropped_count;
  return ((mc >= int64_t{0}) &&
    (mc <= hard_max_table_cap()) &&
    (cap >= int64_t{0}) &&
    (cap <= mc) &&
    (sz >= int64_t{0}) &&
    (dr >= int64_t{0}) &&
    (ic >= dr) &&
    (al_len(t.entries) == al_fx_sub(ic, dr)));
}

/// Evict oldest entries (lowest absolute indices) until current size <= target-size.
// local
[[nodiscard]] std::pair<std::unordered_map<int64_t, QpackEntry>, std::pair<int64_t, int64_t>> evict_loop(std::unordered_map<int64_t, QpackEntry> entries, int64_t size, int64_t dropped, int64_t ic, int64_t target) {
  if ((size <= target) || (dropped >= ic)) {
    return std::pair<std::unordered_map<int64_t, QpackEntry>, std::pair<int64_t, int64_t>>{entries, al_cons(((size < int64_t{0}) ? int64_t{0} : size), dropped)};
  } else if (!(al_has(entries, dropped))) {
    return std::pair<std::unordered_map<int64_t, QpackEntry>, std::pair<int64_t, int64_t>>{entries, al_cons(int64_t{0}, ic)};
  } else {
    const auto e = al_get(entries, dropped);
    const auto ns = al_fx_sub(size, e.size);
    return evict_loop(
      al_del(entries, dropped),
      al_if((ns < int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return ns; }),
      al_fx_add(dropped, int64_t{1}),
      ic,
      target
    );
  }
}

/// Set active dynamic table capacity (0 <= new-cap <= max-cap), evicting oldest entries as needed.
[[nodiscard]] std::optional<QpackTable> qpack_table_set_cap(QpackTable t, int64_t new_cap) {
  if ((!table_consistent_p(t)) || (new_cap < int64_t{0}) || (new_cap > t.max_cap)) {
    return std::nullopt;
  } else {
    const auto ev = evict_loop(t.entries, t.size, t.dropped_count, t.insert_count, new_cap);
    return make_qpacktable(
      t.max_cap,
      t.peer_max_cap,
      new_cap,
      al_head(al_tail(ev)),
      t.insert_count,
      al_tail(al_tail(ev)),
      t.known_received,
      t.max_blocked,
      al_head(ev),
      t.unacked,
      t.unacked_count,
      t.huff
    );
  }
}

/// Insert (name, value) into the dynamic table; returns nil if entry size exceeds active capacity.
[[nodiscard]] std::optional<QpackTable> qpack_table_insert(QpackTable t, std::string name, std::string value) {
  if (!table_consistent_p(t)) {
    return std::nullopt;
  } else {
    const auto esz = qpack_entry_size(name, value);
    const auto cap = t.cap;
    if (esz > cap) {
      return std::nullopt;
    } else {
      const auto ic = t.insert_count;
      const auto ev = evict_loop(t.entries, t.size, t.dropped_count, ic, al_fx_sub(cap, esz));
      const auto ent = make_qpackentry(ic, name, value, esz);
      return make_qpacktable(
        t.max_cap,
        t.peer_max_cap,
        cap,
        al_fx_add(al_head(al_tail(ev)), esz),
        al_fx_add(ic, int64_t{1}),
        al_tail(al_tail(ev)),
        t.known_received,
        t.max_blocked,
        al_put(al_head(ev), ic, ent),
        t.unacked,
        t.unacked_count,
        t.huff
      );
    }
  }
}

/// Look up a live dynamic table entry by absolute index, or nil if evicted or out of range.
[[nodiscard]] std::optional<QpackEntry> qpack_table_get_abs(QpackTable t, int64_t abs) {
  if ((abs < t.dropped_count) || (abs >= t.insert_count)) {
    return std::nullopt;
  } else if (al_has(t.entries, abs)) {
    return al_narrow<std::optional<QpackEntry>>(al_get(t.entries, abs));
  } else {
    return std::nullopt;
  }
}

/// Scan dynamic entries from newest (abs) down to dropped for exact or name-only match; -1 on miss.
// local
[[nodiscard]] int64_t dyn_find_loop(std::unordered_map<int64_t, QpackEntry> entries, int64_t abs, int64_t dropped, std::string name, std::string value, bool want_value) {
  if ((abs < dropped) || (!(al_has(entries, abs)))) {
    return int64_t{-1};
  } else {
    const auto e = al_get(entries, abs);
    if (al_equal(e.name, name) && ((!want_value) || al_equal(e.value, value))) {
      return abs;
    } else {
      return dyn_find_loop(entries, al_fx_sub(abs, int64_t{1}), dropped, name, value, want_value);
    }
  }
}

/// Find the newest live dynamic table entry matching name (and value when want-value), or -1.
[[nodiscard]] int64_t qpack_table_find(QpackTable t, std::string name, std::string value, bool want_value) {
  if (!table_consistent_p(t)) {
    return int64_t{-1};
  } else {
    return dyn_find_loop(
      t.entries,
      al_fx_sub(t.insert_count, int64_t{1}),
      t.dropped_count,
      name,
      value,
      want_value
    );
  }
}

/// RFC 9204 Section 4.5.1.1 wire encoding of Required Insert Count.
[[nodiscard]] int64_t qpack_encode_ric(int64_t max_cap, int64_t ric) {
  const auto me = al_fx_div(max_cap, int64_t{32});
  if ((ric <= int64_t{0}) || (me <= int64_t{0})) {
    return int64_t{0};
  } else {
    return al_fx_add(al_mod(ric, al_fx_mul(int64_t{2}, me)), int64_t{1});
  }
}

/// RFC 9204 Section 4.5.1.1 wire decoding of Encoded Insert Count; returns decoded RIC >= 0, or -1 on error.
[[nodiscard]] int64_t qpack_decode_ric(int64_t max_cap, int64_t total_inserts, int64_t enc_ric) {
  if (enc_ric == int64_t{0}) {
    return int64_t{0};
  } else if ((max_cap < int64_t{0}) || (total_inserts < int64_t{0})) {
    return int64_t{-1};
  } else {
    const auto me = al_fx_div(max_cap, int64_t{32});
    if ((me <= int64_t{0}) || (total_inserts > al_fx_sub(int64_t{1152921504606846975LL}, me))) {
      return int64_t{-1};
    } else {
      const auto fr = al_fx_mul(int64_t{2}, me);
      if ((enc_ric < int64_t{0}) || (enc_ric > fr)) {
        return int64_t{-1};
      } else {
        const auto maxv = al_fx_add(total_inserts, me);
        const auto maxw = al_fx_mul(al_fx_div(maxv, fr), fr);
        if (al_fx_sub(enc_ric, int64_t{1}) > al_fx_sub(int64_t{1152921504606846975LL}, maxw)) {
          return int64_t{-1};
        } else {
          const auto r0 = al_fx_add(maxw, al_fx_sub(enc_ric, int64_t{1}));
          if (r0 <= maxv) {
            if (r0 == int64_t{0}) {
              return int64_t{-1};
            } else {
              return r0;
            }
          } else if (r0 <= fr) {
            return int64_t{-1};
          } else {
            const auto r1 = al_fx_sub(r0, fr);
            if (r1 <= int64_t{0}) {
              return int64_t{-1};
            } else {
              return r1;
            }
          }
        }
      }
    }
  }
}

/// Encode Set Dynamic Table Capacity (001xxxxx, 5-bit prefix).
[[nodiscard]] std::string qpack_enc_set_cap(int64_t cap) {
  return qpack_encode_int(int64_t{32}, int64_t{5}, cap);
}

/// Encode Insert With Name Reference (1Txxxxxx, 6-bit prefix + value string literal).
[[nodiscard]] std::string qpack_enc_insert_name_ref(bool static_, int64_t idx, std::string val, bool use_huff, huff::Hufftable ht) {
  return al_cat(qpack_encode_int((static_ ? int64_t{192} : int64_t{128}), int64_t{6}, idx), qpack_encode_str(int64_t{0}, int64_t{7}, val, use_huff, ht));
}

/// Encode Insert With Literal Name (01Hxxxxx, 5-bit prefix name + 7-bit prefix value).
[[nodiscard]] std::string qpack_enc_insert_literal(std::string name, std::string val, bool use_huff, huff::Hufftable ht) {
  return al_cat(qpack_encode_str(int64_t{64}, int64_t{5}, name, use_huff, ht), qpack_encode_str(int64_t{0}, int64_t{7}, val, use_huff, ht));
}

/// Encode Duplicate (000xxxxx, 5-bit prefix relative dynamic index).
[[nodiscard]] std::string qpack_enc_duplicate(int64_t rel_idx) {
  return qpack_encode_int(int64_t{0}, int64_t{5}, rel_idx);
}

/// Encode Section Acknowledgment (1xxxxxxx, 7-bit prefix stream id).
[[nodiscard]] std::string qpack_enc_section_ack(int64_t sid) {
  return qpack_encode_int(int64_t{128}, int64_t{7}, sid);
}

/// Encode Stream Cancellation (01xxxxxx, 6-bit prefix stream id).
[[nodiscard]] std::string qpack_enc_stream_cancel(int64_t sid) {
  return qpack_encode_int(int64_t{64}, int64_t{6}, sid);
}

/// Encode Insert Count Increment (00xxxxxx, 6-bit prefix increment > 0).
[[nodiscard]] std::string qpack_enc_ic_inc(int64_t inc) {
  return qpack_encode_int(int64_t{0}, int64_t{6}, inc);
}

/// Walk continuation bytes to distinguish truncation from shift overflow or value > max-val.
// local
[[nodiscard]] bool int_trunc_loop(std::string s, int64_t off, int64_t acc, int64_t shift, int64_t max_val) {
  if ((shift > int64_t{49}) || (acc > max_val)) {
    return false;
  } else if (off >= al_len(s)) {
    return true;
  } else if (al_at(s, off) < int64_t{128}) {
    return false;
  } else {
    const auto next_acc = al_fx_add(acc, al_shl((al_at(s, off) & int64_t{127}), shift));
    if ((next_acc < int64_t{0}) || (next_acc > max_val)) {
      return false;
    } else {
      return int_trunc_loop(
        s,
        al_fx_add(off, int64_t{1}),
        next_acc,
        al_fx_add(shift, int64_t{7}),
        max_val
      );
    }
  }
}

/// True when a prefix integer starting at off is truncated and can still decode <= max-val.
// local
[[nodiscard]] bool int_truncated_bounded_p(std::string s, int64_t off, int64_t n, int64_t max_val) {
  const auto lim = al_len(s);
  if (max_val < int64_t{0}) {
    return false;
  } else if (off >= lim) {
    return true;
  } else {
    const auto maxp = al_fx_sub(al_shl(int64_t{1}, n), int64_t{1});
    if (((al_at(s, off) & maxp) < maxp) || (maxp > max_val)) {
      return false;
    } else {
      return int_trunc_loop(s, al_fx_add(off, int64_t{1}), maxp, int64_t{0}, max_val);
    }
  }
}

/// True when a prefix integer starting at off is merely truncated (more stream bytes may complete it).
// local
[[nodiscard]] bool int_truncated_p(std::string s, int64_t off, int64_t n) {
  return int_truncated_bounded_p(s, off, n, qint_max());
}

/// Maximum wire bytes for a string literal of at most max-len decoded bytes.
/// When the Huffman H bit (bit n) is set, RFC 7541 Appendix B codes use up to 30 bits/byte + 7 pad bits.
// local
[[nodiscard]] int64_t str_wire_max(std::string s, int64_t off, int64_t n, int64_t max_len) {
  if ((off >= int64_t{0}) &&
    (off < al_len(s)) &&
    (!((al_at(s, off) & al_shl(int64_t{1}, n)) == int64_t{0}))) {
    return al_fx_div(al_fx_add(al_fx_mul(max_len, int64_t{30}), int64_t{7}), int64_t{8});
  } else {
    return max_len;
  }
}

/// True when a string literal starting at off is truncated and its declared wire length fits in str-wire-max.
// local
[[nodiscard]] bool str_truncated_p(std::string s, int64_t off, int64_t n, int64_t max_len) {
  if (max_len < int64_t{0}) {
    return false;
  } else if (off >= al_len(s)) {
    return true;
  } else {
    const auto wmax = str_wire_max(s, off, n, max_len);
    const auto r = qpack_decode_int(s, off, n);
    if (al_is_null(r)) {
      return int_truncated_bounded_p(s, off, n, wmax);
    } else {
      return ((al_head(r) >= int64_t{0}) &&
        (al_head(r) <= wmax) &&
        (al_head(r) > al_fx_sub(al_len(s), al_tail(r))));
    }
  }
}

/// Resolve a QPACK encoder name reference: fixed table when is-st, else relative dynamic index; nil if invalid.
// local
[[nodiscard]] std::optional<std::string> enc_ref_name(QpackTable tbl, bool is_st, int64_t idx) {
  if (is_st) {
    if ((idx < int64_t{0}) || (idx >= int64_t{99})) {
      return std::nullopt;
    } else {
      return qpack_static_name(idx);
    }
  } else {
    const auto e = qpack_table_get_abs(tbl, al_fx_sub(al_fx_sub(tbl.insert_count, int64_t{1}), idx));
    if (al_is_null(e)) {
      return std::nullopt;
    } else {
      return e.name;
    }
  }
}

/// Minimum total buffer length needed for a string literal at off (plus tail following bytes),
/// 0 when all bytes are already present, or -1 if invalid/oversized for str-wire-max.
// local
[[nodiscard]] int64_t str_need_bytes(std::string s, int64_t off, int64_t n, int64_t max_len, int64_t tail) {
  const auto slen = al_len(s);
  if (max_len < int64_t{0}) {
    return int64_t{-1};
  } else if (off >= slen) {
    return al_fx_add(off, al_fx_add(int64_t{1}, tail));
  } else {
    const auto wmax = str_wire_max(s, off, n, max_len);
    const auto r = qpack_decode_int(s, off, n);
    if (al_is_null(r)) {
      if (int_truncated_bounded_p(s, off, n, wmax)) {
        return al_fx_add(slen, int64_t{1});
      } else {
        return int64_t{-1};
      }
    } else {
      const auto dlen = al_head(r);
      const auto start = al_tail(r);
      if ((dlen < int64_t{0}) || (dlen > wmax)) {
        return int64_t{-1};
      } else {
        const auto need = al_fx_add(al_fx_add(start, dlen), tail);
        if (need > slen) {
          return need;
        } else {
          return int64_t{0};
        }
      }
    }
  }
}

/// Minimum total bytes required before the pending encoder stream instruction at offset 0 of buf
/// can complete: returns > len(buf) when more bytes are needed, 0 when ready to decode, or -1 on error 513.
[[nodiscard]] int64_t qpack_enc_stream_need(QpackTable tbl, std::string buf) {
  const auto slen = al_len(buf);
  if (slen == int64_t{0}) {
    return int64_t{0};
  } else {
    const auto b = al_at_c<0>(buf);
    const auto cap = tbl.cap;
    if ((b & int64_t{128}) == int64_t{128}) {
      if (cap < int64_t{32}) {
        return int64_t{-1};
      } else {
        const auto is_st = ((b & int64_t{64}) == int64_t{64});
        const auto ri = qpack_decode_int(buf, int64_t{0}, int64_t{6});
        if (al_is_null(ri)) {
          if (int_truncated_bounded_p(
            buf,
            int64_t{0},
            int64_t{6},
            al_if(al_truthy(is_st), [&]() { return int64_t{98}; }, [&]() { return al_fx_sub(tbl.insert_count, int64_t{1}); })
          )) {
            return al_fx_add(slen, int64_t{1});
          } else {
            return int64_t{-1};
          }
        } else {
          const auto nm = enc_ref_name(tbl, al_truthy(is_st), al_head(ri));
          if (al_is_null(nm)) {
            return int64_t{-1};
          } else {
            return str_need_bytes(
              buf,
              al_tail(ri),
              int64_t{7},
              al_fx_sub(al_fx_sub(cap, int64_t{32}), al_len(nm)),
              int64_t{0}
            );
          }
        }
      }
    } else if ((b & int64_t{192}) == int64_t{64}) {
      const auto name_max = al_fx_sub(cap, int64_t{32});
      const auto nn = str_need_bytes(buf, int64_t{0}, int64_t{5}, name_max, int64_t{1});
      if (!(nn == int64_t{0})) {
        return nn;
      } else {
        const auto rn = qpack_decode_str(buf, int64_t{0}, int64_t{5}, true, tbl.huff, name_max);
        if (al_is_null(rn)) {
          return int64_t{-1};
        } else {
          return str_need_bytes(
            buf,
            al_tail(rn),
            int64_t{7},
            al_fx_sub(name_max, al_len(al_head(rn))),
            int64_t{0}
          );
        }
      }
    } else if ((b & int64_t{224}) == int64_t{32}) {
      const auto rc = qpack_decode_int(buf, int64_t{0}, int64_t{5});
      if (al_is_null(rc)) {
        if (int_truncated_bounded_p(buf, int64_t{0}, int64_t{5}, tbl.max_cap)) {
          return al_fx_add(slen, int64_t{1});
        } else {
          return int64_t{-1};
        }
      } else if ((al_head(rc) < int64_t{0}) || (al_head(rc) > tbl.max_cap)) {
        return int64_t{-1};
      } else {
        return int64_t{0};
      }
    } else {
      const auto rd = qpack_decode_int(buf, int64_t{0}, int64_t{5});
      if (al_is_null(rd)) {
        if (int_truncated_bounded_p(
          buf,
          int64_t{0},
          int64_t{5},
          al_fx_sub(tbl.insert_count, int64_t{1})
        )) {
          return al_fx_add(slen, int64_t{1});
        } else {
          return int64_t{-1};
        }
      } else {
        return int64_t{0};
      }
    }
  }
}

/// Apply Insert With Name Reference (1Txxxxxx) at off; status 0=ok, 1=need-more, 2=error 513.
// local
[[nodiscard]] std::pair<int64_t, std::pair<QpackTable, int64_t>> enc_inst_name_ref(QpackTable tbl, std::string s, int64_t off, bool is_st) {
  const auto cap = tbl.cap;
  const auto ht = tbl.huff;
  if (cap < int64_t{32}) {
    return std::pair<int64_t, std::pair<QpackTable, int64_t>>{int64_t{2}, al_cons(tbl, off)};
  } else {
    const auto ri = qpack_decode_int(s, off, int64_t{6});
    if (al_is_null(ri)) {
      return std::pair<int64_t, std::pair<QpackTable, int64_t>>{[&]() -> AlVal {
        if (int_truncated_bounded_p(
          s,
          off,
          int64_t{6},
          al_if(is_st, [&]() { return int64_t{98}; }, [&]() { return al_fx_sub(tbl.insert_count, int64_t{1}); })
        )) {
          return int64_t{1};
        } else {
          return int64_t{2};
        }
      }(), al_cons(tbl, off)};
    } else {
      const auto nm = enc_ref_name(tbl, is_st, al_head(ri));
      if (al_is_null(nm)) {
        return std::pair<int64_t, std::pair<QpackTable, int64_t>>{int64_t{2}, al_cons(tbl, off)};
      } else {
        const auto val_max = al_fx_sub(al_fx_sub(cap, int64_t{32}), al_len(nm));
        if (val_max < int64_t{0}) {
          return std::pair<int64_t, std::pair<QpackTable, int64_t>>{int64_t{2}, al_cons(tbl, off)};
        } else {
          const auto rv = qpack_decode_str(s, al_tail(ri), int64_t{7}, true, ht, val_max);
          if (al_is_null(rv)) {
            return std::pair<int64_t, std::pair<QpackTable, int64_t>>{(str_truncated_p(s, al_tail(ri), int64_t{7}, val_max) ? int64_t{1} : int64_t{2}), al_cons(tbl, off)};
          } else {
            const auto t2 = qpack_table_insert(tbl, (*nm), al_head(rv));
            if (al_is_null(t2)) {
              return std::pair<int64_t, std::pair<QpackTable, int64_t>>{int64_t{2}, al_cons(tbl, off)};
            } else {
              return std::pair<int64_t, std::pair<QpackTable, int64_t>>{int64_t{0}, al_cons(t2, al_tail(rv))};
            }
          }
        }
      }
    }
  }
}

/// Apply Insert With Literal Name (01Hxxxxx) at off; status 0=ok, 1=need-more, 2=error 513.
// local
[[nodiscard]] std::pair<int64_t, std::pair<QpackTable, int64_t>> enc_inst_lit_name(QpackTable tbl, std::string s, int64_t off) {
  const auto name_max = al_fx_sub(tbl.cap, int64_t{32});
  const auto ht = tbl.huff;
  if (name_max < int64_t{0}) {
    return std::pair<int64_t, std::pair<QpackTable, int64_t>>{int64_t{2}, al_cons(tbl, off)};
  } else {
    const auto rn = qpack_decode_str(s, off, int64_t{5}, true, ht, name_max);
    if (al_is_null(rn)) {
      return std::pair<int64_t, std::pair<QpackTable, int64_t>>{(str_truncated_p(s, off, int64_t{5}, name_max) ? int64_t{1} : int64_t{2}), al_cons(tbl, off)};
    } else {
      const auto val_max = al_fx_sub(name_max, al_len(al_head(rn)));
      if (val_max < int64_t{0}) {
        return std::pair<int64_t, std::pair<QpackTable, int64_t>>{int64_t{2}, al_cons(tbl, off)};
      } else {
        const auto rv = qpack_decode_str(s, al_tail(rn), int64_t{7}, true, ht, val_max);
        if (al_is_null(rv)) {
          return std::pair<int64_t, std::pair<QpackTable, int64_t>>{(str_truncated_p(s, al_tail(rn), int64_t{7}, val_max) ? int64_t{1} : int64_t{2}), al_cons(tbl, off)};
        } else {
          const auto t2 = qpack_table_insert(tbl, al_head(rn), al_head(rv));
          if (al_is_null(t2)) {
            return std::pair<int64_t, std::pair<QpackTable, int64_t>>{int64_t{2}, al_cons(tbl, off)};
          } else {
            return std::pair<int64_t, std::pair<QpackTable, int64_t>>{int64_t{0}, al_cons(t2, al_tail(rv))};
          }
        }
      }
    }
  }
}

/// Apply one QPACK encoder stream instruction at off; returns (status . (tbl . next-off)) where
/// status 0 = consumed, 1 = need more bytes, 2 = QPACK_ENCODER_STREAM_ERROR (513).
// local
[[nodiscard]] std::pair<int64_t, std::pair<QpackTable, int64_t>> enc_inst_step(QpackTable tbl, std::string s, int64_t off) {
  const auto b = al_at(s, off);
  if ((b & int64_t{128}) == int64_t{128}) {
    return enc_inst_name_ref(tbl, s, off, ((b & int64_t{64}) == int64_t{64}));
  } else if ((b & int64_t{192}) == int64_t{64}) {
    return enc_inst_lit_name(tbl, s, off);
  } else if ((b & int64_t{224}) == int64_t{32}) {
    const auto rc = qpack_decode_int(s, off, int64_t{5});
    if (al_is_null(rc)) {
      return std::pair<int64_t, std::pair<QpackTable, int64_t>>{(int_truncated_bounded_p(s, off, int64_t{5}, tbl.max_cap) ? int64_t{1} : int64_t{2}), al_cons(tbl, off)};
    } else {
      const auto t2 = qpack_table_set_cap(tbl, al_head(rc));
      if (al_is_null(t2)) {
        return std::pair<int64_t, std::pair<QpackTable, int64_t>>{int64_t{2}, al_cons(tbl, off)};
      } else {
        return std::pair<int64_t, std::pair<QpackTable, int64_t>>{int64_t{0}, al_cons(t2, al_tail(rc))};
      }
    }
  } else {
    const auto rd = qpack_decode_int(s, off, int64_t{5});
    if (al_is_null(rd)) {
      return std::pair<int64_t, std::pair<QpackTable, int64_t>>{(int_truncated_bounded_p(s, off, int64_t{5}, al_fx_sub(tbl.insert_count, int64_t{1})) ? int64_t{1} : int64_t{2}), al_cons(tbl, off)};
    } else {
      const auto e = qpack_table_get_abs(
        tbl,
        al_fx_sub(al_fx_sub(tbl.insert_count, int64_t{1}), al_head(rd))
      );
      if (al_is_null(e)) {
        return std::pair<int64_t, std::pair<QpackTable, int64_t>>{int64_t{2}, al_cons(tbl, off)};
      } else {
        const auto t2 = qpack_table_insert(tbl, e.name, e.value);
        if (al_is_null(t2)) {
          return std::pair<int64_t, std::pair<QpackTable, int64_t>>{int64_t{2}, al_cons(tbl, off)};
        } else {
          return std::pair<int64_t, std::pair<QpackTable, int64_t>>{int64_t{0}, al_cons(t2, al_tail(rd))};
        }
      }
    }
  }
}

/// Fold encoder stream instructions over buf[off..len(buf)).
// local
[[nodiscard]] QpackStreamRes enc_stream_loop(QpackTable tbl, std::string buf, int64_t off) {
  if (off >= al_len(buf)) {
    return make_qpackstreamres(tbl, "", int64_t{0});
  } else {
    const auto r = enc_inst_step(tbl, buf, off);
    if (al_head(r) == int64_t{0}) {
      return enc_stream_loop(al_head(al_tail(r)), buf, al_tail(al_tail(r)));
    } else if (al_head(r) == int64_t{1}) {
      return make_qpackstreamres(tbl, al_sub(buf, off, al_len(buf)), int64_t{0});
    } else {
      return make_qpackstreamres(tbl, "", int64_t{513});
    }
  }
}

/// Apply incoming bytes from the peer's QPACK encoder stream (0x02); err=513 on protocol violation.
[[nodiscard]] QpackStreamRes qpack_apply_encoder_stream(QpackTable tbl, std::string buf) {
  return enc_stream_loop(tbl, buf, int64_t{0});
}

/// Fold decoder stream (0x03) instructions over buf[off..len(buf)); err=514 on protocol violation.
// local
[[nodiscard]] QpackStreamRes dec_stream_loop(QpackTable tbl, std::string buf, int64_t off) {
  if (off >= al_len(buf)) {
    return make_qpackstreamres(tbl, "", int64_t{0});
  } else {
    const auto b = al_at(buf, off);
    if ((b & int64_t{128}) == int64_t{128}) {
      const auto r = qpack_decode_int(buf, off, int64_t{7});
      if (al_is_null(r)) {
        if (int_truncated_p(buf, off, int64_t{7})) {
          return make_qpackstreamres(tbl, al_sub(buf, off, al_len(buf)), int64_t{0});
        } else {
          return make_qpackstreamres(tbl, "", int64_t{514});
        }
      } else if (al_head(r) < int64_t{0}) {
        return make_qpackstreamres(tbl, "", int64_t{514});
      } else {
        const auto sid = al_head(r);
        const auto ua = tbl.unacked;
        if ((!(al_has(ua, sid))) || al_is_null(al_get(ua, sid))) {
          return make_qpackstreamres(tbl, "", int64_t{514});
        } else {
          const auto refs = al_get(ua, sid);
          const auto ref = al_head(refs);
          const auto rest_refs = al_tail(refs);
          const auto ua2 = al_if(al_is_null(rest_refs), [&]() { return al_del(ua, sid); }, [&]() { return al_put(ua, sid, rest_refs); });
          const auto uc2 = [&]() -> AlVal {
            const auto n = al_fx_sub(tbl.unacked_count, int64_t{1});
            if (n < int64_t{0}) {
              return int64_t{0};
            } else {
              return n;
            }
          }();
          const auto kr = tbl.known_received;
          const auto kr2 = al_if((ref.ric > kr), [&]() { return ref.ric; }, [&]() { return kr; });
          const auto tbl2 = qpacktable_with_unacked_count(
            qpacktable_with_known_received(qpacktable_with_unacked(tbl, ua2), kr2),
            uc2
          );
          return dec_stream_loop(tbl2, buf, al_tail(r));
        }
      }
    } else if ((b & int64_t{192}) == int64_t{64}) {
      const auto r = qpack_decode_int(buf, off, int64_t{6});
      if (al_is_null(r)) {
        if (int_truncated_p(buf, off, int64_t{6})) {
          return make_qpackstreamres(tbl, al_sub(buf, off, al_len(buf)), int64_t{0});
        } else {
          return make_qpackstreamres(tbl, "", int64_t{514});
        }
      } else if (al_head(r) < int64_t{0}) {
        return make_qpackstreamres(tbl, "", int64_t{514});
      } else {
        const auto sid = al_head(r);
        const auto ua = tbl.unacked;
        const auto tbl2 = [&]() -> AlVal {
          if (al_has(ua, sid)) {
            const auto drop_n = al_len(al_get(ua, sid));
            const auto uc2 = al_fx_sub(tbl.unacked_count, drop_n);
            return qpacktable_with_unacked_count(
              qpacktable_with_unacked(tbl, al_del(ua, sid)),
              al_if((uc2 < int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return uc2; })
            );
          } else {
            return tbl;
          }
        }();
        return dec_stream_loop(tbl2, buf, al_tail(r));
      }
    } else {
      const auto r = qpack_decode_int(buf, off, int64_t{6});
      if (al_is_null(r)) {
        if (int_truncated_p(buf, off, int64_t{6})) {
          return make_qpackstreamres(tbl, al_sub(buf, off, al_len(buf)), int64_t{0});
        } else {
          return make_qpackstreamres(tbl, "", int64_t{514});
        }
      } else if ((al_head(r) <= int64_t{0}) ||
        (al_head(r) > al_fx_sub(tbl.insert_count, tbl.known_received))) {
        return make_qpackstreamres(tbl, "", int64_t{514});
      } else {
        return dec_stream_loop(
          qpacktable_with_known_received(tbl, al_fx_add(tbl.known_received, al_head(r))),
          buf,
          al_tail(r)
        );
      }
    }
  }
}

/// Apply incoming bytes from the peer's QPACK decoder stream (0x03); err=514 on protocol violation.
[[nodiscard]] QpackStreamRes qpack_apply_decoder_stream(QpackTable tbl, std::string buf) {
  return dec_stream_loop(tbl, buf, int64_t{0});
}

/// Fast-path static QPACK encoding for common HTTP/3 headers (zero static-table linear scan).
// local
[[nodiscard]] std::string enc_field_fast(std::string name, std::string value) {
  if (al_equal(name, ":method") && al_equal(value, "GET")) {
    return al_bytes_byte(int64_t{209});
  } else if (al_equal(name, ":method") && al_equal(value, "POST")) {
    return al_bytes_byte(int64_t{212});
  } else if (al_equal(name, ":scheme") && al_equal(value, "https")) {
    return al_bytes_byte(int64_t{215});
  } else if (al_equal(name, ":status") && al_equal(value, "200")) {
    return al_bytes_byte(int64_t{217});
  } else if (al_equal(name, ":path") && al_equal(value, "/")) {
    return al_bytes_byte(int64_t{193});
  } else if (al_equal(name, ":path")) {
    return al_cat(al_bytes_byte(int64_t{81}), qpack_encode_str(int64_t{0}, int64_t{7}, value, false, std::nullopt));
  } else if (al_equal(name, ":authority") && (al_len(value) > int64_t{0})) {
    return al_cat(al_bytes_byte(int64_t{80}), qpack_encode_str(int64_t{0}, int64_t{7}, value, false, std::nullopt));
  } else if (al_equal(name, "content-length")) {
    if (al_equal(value, "0")) {
      return al_bytes_byte(int64_t{196});
    } else {
      return al_cat(al_bytes_byte(int64_t{84}), qpack_encode_str(int64_t{0}, int64_t{7}, value, false, std::nullopt));
    }
  } else if (al_equal(name, "x-content-type-options") && al_equal(value, "nosniff")) {
    return al_bytes_byte(int64_t{253});
  } else if (al_equal(name, "content-type")) {
    if (al_equal(value, "application/json")) {
      return al_bytes_byte(int64_t{238});
    } else if (al_equal(value, "text/html; charset=utf-8")) {
      return al_bytes_byte(int64_t{244});
    } else if (al_equal(value, "text/plain")) {
      return al_bytes_byte(int64_t{245});
    } else if (al_equal(value, "application/json; charset=utf-8") ||
      al_equal(value, "text/plain; charset=utf-8")) {
      return al_cat(al_bytes_byte(int64_t{95}), al_bytes_byte(int64_t{29}), qpack_encode_str(int64_t{0}, int64_t{7}, value, false, std::nullopt));
    } else {
      return "";
    }
  } else {
    return "";
  }
}

/// Encode one field line using only the static table and raw literals.
// local
[[nodiscard]] std::string enc_field_static(std::string name, std::string value) {
  const auto fast = enc_field_fast(name, value);
  if (al_len(fast) > int64_t{0}) {
    return fast;
  } else {
    const auto exact = qpack_static_find(name, value, true);
    if (exact >= int64_t{0}) {
      return qpack_encode_int(int64_t{192}, int64_t{6}, exact);
    } else {
      const auto ni = qpack_static_find(name, "", false);
      if (ni >= int64_t{0}) {
        return al_cat(qpack_encode_int(int64_t{80}, int64_t{4}, ni), qpack_encode_str(int64_t{0}, int64_t{7}, value, false, std::nullopt));
      } else {
        return al_cat(qpack_encode_str(int64_t{32}, int64_t{3}, name, false, std::nullopt), qpack_encode_str(int64_t{0}, int64_t{7}, value, false, std::nullopt));
      }
    }
  }
}

/// Encode static-only field lines in order.
// local
[[nodiscard]] std::string enc_fields_static(std::vector<std::pair<std::string, std::string>> fs, std::vector<std::string> acc) {
  if (al_list_empty(fs)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    return enc_fields_static(
      al_tail(fs),
      al_cons(enc_field_static(al_head(al_head(fs)), al_tail(al_head(fs))), acc)
    );
  }
}

/// Encode a static-only field section (Required Insert Count = 0, Delta Base = 0).
[[nodiscard]] std::string qpack_encode_field_section_static(std::vector<std::pair<std::string, std::string>> fields) {
  return al_cat(al_bytes_byte(int64_t{0}), al_bytes_byte(int64_t{0}), enc_fields_static(fields, {}));
}

/// Decode one static-only field line at off (rejecting dynamic refs and Huffman literals), bounded by rem bytes.
// local
[[nodiscard]] std::optional<std::pair<std::pair<std::string, std::string>, int64_t>> dec_field_static(std::string s, int64_t off, int64_t rem) {
  if (rem < int64_t{0}) {
    return std::nullopt;
  } else {
    const auto b = al_at(s, off);
    if ((b & int64_t{192}) == int64_t{192}) {
      const auto r = qpack_decode_int(s, off, int64_t{6});
      if (al_is_null(r) || (al_head(r) < int64_t{0}) || (al_head(r) >= int64_t{99})) {
        return std::nullopt;
      } else {
        return al_cons(al_cons(qpack_static_name(al_head(r)), qpack_static_val(al_head(r))), al_tail(r));
      }
    } else if ((b & int64_t{208}) == int64_t{80}) {
      const auto r = qpack_decode_int(s, off, int64_t{4});
      if (al_is_null(r) || (al_head(r) < int64_t{0}) || (al_head(r) >= int64_t{99})) {
        return std::nullopt;
      } else {
        const auto nm = qpack_static_name(al_head(r));
        const auto vbud = al_fx_sub(rem, al_len(nm));
        if (vbud < int64_t{0}) {
          return std::nullopt;
        } else {
          const auto v = qpack_decode_str(s, al_tail(r), int64_t{7}, false, std::nullopt, vbud);
          if (al_is_null(v)) {
            return std::nullopt;
          } else {
            return al_cons(al_cons(nm, al_head(v)), al_tail(v));
          }
        }
      }
    } else if ((b & int64_t{224}) == int64_t{32}) {
      const auto nm = qpack_decode_str(s, off, int64_t{3}, false, std::nullopt, rem);
      if (al_is_null(nm)) {
        return std::nullopt;
      } else {
        const auto vbud = al_fx_sub(rem, al_len(al_head(nm)));
        if (vbud < int64_t{0}) {
          return std::nullopt;
        } else {
          const auto v = qpack_decode_str(s, al_tail(nm), int64_t{7}, false, std::nullopt, vbud);
          if (al_is_null(v)) {
            return std::nullopt;
          } else {
            return al_cons(al_cons(al_head(nm), al_head(v)), al_tail(v));
          }
        }
      }
    } else {
      return std::nullopt;
    }
  }
}

/// Decode static-only field lines enforcing RFC 9114 field section size and line limits before allocating literals.
// local
[[nodiscard]] std::optional<std::vector<std::pair<std::string, std::string>>> dec_fields_static(std::string s, int64_t off, int64_t size, int64_t n, std::vector<std::pair<std::string, std::string>> acc) {
  if (off >= al_len(s)) {
    return al_reverse(acc);
  } else if (n >= max_field_lines()) {
    return std::nullopt;
  } else {
    const auto r = dec_field_static(
      s,
      off,
      al_fx_sub(al_fx_sub(max_field_section_size(), size), int64_t{32})
    );
    if (al_is_null(r)) {
      return std::nullopt;
    } else {
      const auto sz = al_fx_add(size, al_fx_add(int64_t{32}, al_fx_add(al_len(al_head(al_head(r))), al_len(al_tail(al_head(r))))));
      if (sz > max_field_section_size()) {
        return std::nullopt;
      } else {
        return dec_fields_static(s, al_tail(r), sz, al_fx_add(n, int64_t{1}), al_cons(al_head(r), acc));
      }
    }
  }
}

/// Decode a static-only field section (zero RIC, non-negative base, no dynamic refs or Huffman).
[[nodiscard]] std::optional<std::vector<std::pair<std::string, std::string>>> qpack_decode_field_section_static(std::string s) {
  const auto ric = qpack_decode_int(s, int64_t{0}, int64_t{8});
  if (al_is_null(ric) ||
    (!(al_head(ric) == int64_t{0})) ||
    (al_tail(ric) >= al_len(s)) ||
    ((al_at(s, al_tail(ric)) & int64_t{128}) == int64_t{128})) {
    return std::nullopt;
  } else {
    const auto base = qpack_decode_int(s, al_tail(ric), int64_t{7});
    if (al_is_null(base)) {
      return std::nullopt;
    } else {
      return dec_fields_static(s, al_tail(base), int64_t{0}, int64_t{0}, {});
    }
  }
}

/// Minimum referenced absolute index across a stream's unacknowledged sections.
// local
[[nodiscard]] int64_t refs_min_abs(std::vector<QpackSecRef> rs, int64_t best) {
  if (al_list_empty(rs)) {
    return best;
  } else {
    const auto m = al_head(rs).min_ref;
    return refs_min_abs(
      al_tail(rs),
      al_if((m < best), [&]() { return m; }, [&]() { return best; })
    );
  }
}

/// Minimum referenced absolute index across all streams in unacked, bounded above by best.
// local
[[nodiscard]] int64_t unacked_min_abs(std::unordered_map<int64_t, std::vector<QpackSecRef>> ua, std::vector<int64_t> ks, int64_t best) {
  if (al_list_empty(ks)) {
    return best;
  } else {
    return unacked_min_abs(
      ua,
      al_tail(ks),
      refs_min_abs(al_narrow<std::vector<QpackSecRef>>(al_get(ua, al_head(ks))), best)
    );
  }
}

/// Exclusive upper bound on absolute indices safe to evict (never evict unacked or >= known-received).
// local
[[nodiscard]] int64_t safe_evict_limit(QpackTable tbl, int64_t cur_min_abs) {
  const auto kr = tbl.known_received;
  const auto u = al_if((tbl.unacked_count <= int64_t{0}), [&]() { return kr; }, [&]() { return unacked_min_abs(tbl.unacked, al_map_keys(tbl.unacked), kr); });
  if ((cur_min_abs >= int64_t{0}) && (cur_min_abs < u)) {
    return cur_min_abs;
  } else {
    return u;
  }
}

/// True when evicting only entries strictly below lim suffices to bring table size <= target.
// local
[[nodiscard]] bool can_evict_to(std::unordered_map<int64_t, QpackEntry> entries, int64_t size, int64_t dropped, int64_t lim, int64_t target) {
  if (size <= target) {
    return true;
  } else if ((dropped >= lim) || (!(al_has(entries, dropped)))) {
    return false;
  } else {
    const auto ns = al_fx_sub(size, (al_get(entries, dropped)).size);
    return can_evict_to(
      entries,
      al_if((ns < int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return ns; }),
      al_fx_add(dropped, int64_t{1}),
      lim,
      target
    );
  }
}

/// True when any unacknowledged section in rs has Required Insert Count > known-received.
// local
[[nodiscard]] bool refs_blocking_p(std::vector<QpackSecRef> rs, int64_t kr) {
  if (al_list_empty(rs)) {
    return false;
  } else if (al_head(rs).ric > kr) {
    return true;
  } else {
    return refs_blocking_p(al_tail(rs), kr);
  }
}

/// Count streams with at least one potentially blocking unacknowledged section.
// local
[[nodiscard]] int64_t count_blocked_loop(std::unordered_map<int64_t, std::vector<QpackSecRef>> ua, std::vector<int64_t> ks, int64_t kr, int64_t acc) {
  if (al_list_empty(ks)) {
    return acc;
  } else {
    return count_blocked_loop(
      ua,
      al_tail(ks),
      kr,
      al_if(refs_blocking_p(al_narrow<std::vector<QpackSecRef>>(al_get(ua, al_head(ks))), kr), [&]() { return al_fx_add(acc, int64_t{1}); }, [&]() { return acc; })
    );
  }
}

/// Number of currently potentially-blocking streams tracked by encoder table tbl (RFC 9204 Section 2.1.2).
[[nodiscard]] int64_t qpack_table_blocked_count(QpackTable tbl) {
  if (tbl.unacked_count <= int64_t{0}) {
    return int64_t{0};
  } else {
    return count_blocked_loop(
      tbl.unacked,
      al_map_keys(tbl.unacked),
      tbl.known_received,
      int64_t{0}
    );
  }
}

/// True when stream sid is permitted to emit a blocking section (RIC > known-received) under max-blocked.
// local
[[nodiscard]] bool can_block_stream(QpackTable tbl, int64_t sid) {
  const auto mb = tbl.max_blocked;
  if (mb <= int64_t{0}) {
    return false;
  } else if ((sid >= int64_t{0}) &&
    al_has(tbl.unacked, sid) &&
    refs_blocking_p(
      al_narrow<std::vector<QpackSecRef>>(al_get(tbl.unacked, sid)),
      tbl.known_received
    )) {
    return true;
  } else {
    return (qpack_table_blocked_count(tbl) < mb);
  }
}

/// Encode a literal field line with static name ref when available, else literal name.
// local
[[nodiscard]] std::string enc_lit_field(int64_t sni, std::string name, std::string value, bool use_huff, huff::Hufftable ht) {
  if (sni >= int64_t{0}) {
    return al_cat(qpack_encode_int(int64_t{80}, int64_t{4}, sni), qpack_encode_str(int64_t{0}, int64_t{7}, value, use_huff, ht));
  } else {
    return al_cat(qpack_encode_str(int64_t{32}, int64_t{3}, name, use_huff, ht), qpack_encode_str(int64_t{0}, int64_t{7}, value, use_huff, ht));
  }
}

/// Encode one field line with safe eviction and peer blocked-stream enforcement; tracks (max-abs . min-abs).
/// Returns (tbl . (inst-str . (field-line-str . (max-abs . min-abs)))).
// local
[[nodiscard]] std::pair<QpackTable, std::pair<std::string, std::pair<std::string, std::pair<int64_t, int64_t>>>> enc_field_dyn(QpackTable tbl, int64_t base, std::string name, std::string value, bool use_huff, bool can_block, int64_t max_abs, int64_t min_abs) {
  const auto ht = tbl.huff;
  const auto fast = enc_field_fast(name, value);
  const auto mm = al_cons(max_abs, min_abs);
  if (al_len(fast) > int64_t{0}) {
    return std::pair<QpackTable, std::pair<std::string, std::pair<std::string, std::pair<int64_t, int64_t>>>>{tbl, al_cons("", al_cons(fast, mm))};
  } else {
    const auto sexact = qpack_static_find(name, value, true);
    if (sexact >= int64_t{0}) {
      return std::pair<QpackTable, std::pair<std::string, std::pair<std::string, std::pair<int64_t, int64_t>>>>{tbl, al_cons("", al_cons(qpack_encode_int(int64_t{192}, int64_t{6}, sexact), mm))};
    } else {
      const auto max_ref = al_if(can_block, [&]() { return al_fx_sub(tbl.insert_count, int64_t{1}); }, [&]() { return al_fx_sub(tbl.known_received, int64_t{1}); });
      const auto dexact = dyn_find_loop(tbl.entries, max_ref, tbl.dropped_count, name, value, true);
      if (dexact >= int64_t{0}) {
        const auto line = [&]() -> AlVal {
          if (dexact < base) {
            return qpack_encode_int(
              int64_t{128},
              int64_t{6},
              al_fx_sub(al_fx_sub(base, int64_t{1}), dexact)
            );
          } else {
            return qpack_encode_int(int64_t{16}, int64_t{4}, al_fx_sub(dexact, base));
          }
        }();
        const auto nmax = al_if((dexact > max_abs), [&]() { return dexact; }, [&]() { return max_abs; });
        const auto nmin = al_if(((min_abs < int64_t{0}) || (dexact < min_abs)), [&]() { return dexact; }, [&]() { return min_abs; });
        return std::pair<QpackTable, std::pair<std::string, std::pair<std::string, std::pair<int64_t, int64_t>>>>{tbl, al_cons("", al_cons(line, al_cons(nmax, nmin)))};
      } else {
        const auto esz = qpack_entry_size(name, value);
        const auto cap = tbl.cap;
        const auto sni = qpack_static_find(name, "", false);
        const auto lit = enc_lit_field(sni, name, value, use_huff, ht);
        const auto already = ((!can_block) && (qpack_table_find(tbl, name, value, true) >= int64_t{0}));
        const auto ev_lim = safe_evict_limit(tbl, min_abs);
        const auto safe_ins = ((!al_truthy(already)) &&
          (cap > int64_t{0}) &&
          (esz <= cap) &&
          can_evict_to(tbl.entries, tbl.size, tbl.dropped_count, ev_lim, al_fx_sub(cap, esz)));
        if (!al_truthy(safe_ins)) {
          return std::pair<QpackTable, std::pair<std::string, std::pair<std::string, std::pair<int64_t, int64_t>>>>{tbl, al_cons("", al_cons(lit, mm))};
        } else {
          const auto dni = al_if((sni >= int64_t{0}), [&]() { return int64_t{-1}; }, [&]() { return qpack_table_find(tbl, name, "", false); });
          const auto inst = [&]() -> AlVal {
            if (sni >= int64_t{0}) {
              return qpack_enc_insert_name_ref(true, sni, value, use_huff, ht);
            } else if (dni >= int64_t{0}) {
              return qpack_enc_insert_name_ref(
                false,
                al_fx_sub(al_fx_sub(tbl.insert_count, int64_t{1}), dni),
                value,
                use_huff,
                ht
              );
            } else {
              return qpack_enc_insert_literal(name, value, use_huff, ht);
            }
          }();
          const auto t2 = qpack_table_insert(tbl, name, value);
          if (al_is_null(t2)) {
            return std::pair<QpackTable, std::pair<std::string, std::pair<std::string, std::pair<int64_t, int64_t>>>>{tbl, al_cons("", al_cons(lit, mm))};
          } else if (!can_block) {
            return std::pair<QpackTable, std::pair<std::string, std::pair<std::string, std::pair<int64_t, int64_t>>>>{t2, al_cons(inst, al_cons(lit, mm))};
          } else {
            const auto nabs = al_fx_sub(t2.insert_count, int64_t{1});
            const auto line = qpack_encode_int(int64_t{16}, int64_t{4}, al_fx_sub(nabs, base));
            const auto nmax = al_if((nabs > max_abs), [&]() { return nabs; }, [&]() { return max_abs; });
            const auto nmin = al_if(((min_abs < int64_t{0}) || (nabs < min_abs)), [&]() { return nabs; }, [&]() { return min_abs; });
            return std::pair<QpackTable, std::pair<std::string, std::pair<std::string, std::pair<int64_t, int64_t>>>>{t2, al_cons(inst, al_cons(line, al_cons(nmax, nmin)))};
          }
        }
      }
    }
  }
}

/// Fold dynamic field line encoding across fields with fixed Base = initial insert-count.
// local
[[nodiscard]] QpackEncRes enc_fields_dyn_loop(QpackTable tbl, int64_t sid, int64_t base, std::vector<std::pair<std::string, std::string>> fs, bool use_huff, bool can_block, std::vector<std::string> insts, std::vector<std::string> lines, int64_t max_abs, int64_t min_abs) {
  if (al_list_empty(fs)) {
    const auto ric = al_if((max_abs < int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return al_fx_add(max_abs, int64_t{1}); });
    const auto eric = qpack_encode_ric(tbl.peer_max_cap, ric);
    const auto prefix = [&]() -> AlVal {
      if (ric == int64_t{0}) {
        return al_cat(al_bytes_byte(int64_t{0}), al_bytes_byte(int64_t{0}));
      } else if (base >= ric) {
        return al_cat(qpack_encode_int(int64_t{0}, int64_t{8}, eric), qpack_encode_int(int64_t{0}, int64_t{7}, al_fx_sub(base, ric)));
      } else {
        return al_cat(qpack_encode_int(int64_t{0}, int64_t{8}, eric), qpack_encode_int(int64_t{128}, int64_t{7}, al_fx_sub(al_fx_sub(ric, base), int64_t{1})));
      }
    }();
    const auto tbl2 = [&]() -> AlVal {
      if (ric <= int64_t{0}) {
        return tbl;
      } else {
        const auto ua = tbl.unacked;
        const auto prev = al_if(al_has(ua, sid), [&]() { return al_get(ua, sid); }, [&]() { return nullptr; });
        return qpacktable_with_unacked_count(
          qpacktable_with_unacked(
            tbl,
            al_put(ua, sid, al_append(prev, al_list(make_qpacksecref(ric, min_abs))))
          ),
          al_fx_add(tbl.unacked_count, int64_t{1})
        );
      }
    }();
    return make_qpackencres(
      tbl2,
      al_bytes_concat(al_reverse(insts)),
      al_cat(prefix, al_bytes_concat(al_reverse(lines))),
      ric
    );
  } else {
    const auto f = al_head(fs);
    const auto r = enc_field_dyn(tbl, base, al_head(f), al_tail(f), use_huff, can_block, max_abs, min_abs);
    const auto t2 = al_head(r);
    const auto inst = al_head(al_tail(r));
    const auto line = al_head(al_tail(al_tail(r)));
    const auto mm = al_tail(al_tail(al_tail(r)));
    return enc_fields_dyn_loop(
      t2,
      sid,
      base,
      al_tail(fs),
      use_huff,
      can_block,
      al_if((al_len(inst) > int64_t{0}), [&]() { return al_cons(inst, insts); }, [&]() { return insts; }),
      al_cons(line, lines),
      al_head(mm),
      al_tail(mm)
    );
  }
}

/// Encode a field section for stream sid using QPACK dynamic table tbl (static-only when cap == 0
/// or when tracked unacknowledged sections reach max-unacked-sections).
[[nodiscard]] QpackEncRes qpack_encode_section_stream(QpackTable tbl, int64_t sid, std::vector<std::pair<std::string, std::string>> fields, bool use_huff) {
  if ((tbl.cap <= int64_t{0}) || (tbl.unacked_count >= max_unacked_sections())) {
    return make_qpackencres(tbl, "", qpack_encode_field_section_static(fields), int64_t{0});
  } else {
    return enc_fields_dyn_loop(
      tbl,
      sid,
      tbl.insert_count,
      fields,
      use_huff,
      can_block_stream(tbl, sid),
      {},
      {},
      int64_t{-1},
      int64_t{-1}
    );
  }
}

/// Encode a field section using QPACK dynamic table tbl without an explicit stream id (sid = -1).
[[nodiscard]] QpackEncRes qpack_encode_section_dyn(QpackTable tbl, std::vector<std::pair<std::string, std::string>> fields, bool use_huff) {
  return qpack_encode_section_stream(tbl, int64_t{-1}, fields, use_huff);
}

/// Look up a dynamic entry at abs-idx, verifying it is strictly below ric and not evicted.
// local
[[nodiscard]] std::optional<QpackEntry> dyn_checked(QpackTable tbl, int64_t abs, int64_t ric) {
  if ((abs < int64_t{0}) || (abs >= ric)) {
    return std::nullopt;
  } else {
    return qpack_table_get_abs(tbl, abs);
  }
}

/// Decode one dynamic-capable RFC 9204 Section 4.5 field line at off, validating indices and enforcing rem budget first.
// local
[[nodiscard]] std::optional<std::pair<std::pair<std::string, std::string>, int64_t>> dec_field_dyn(QpackTable tbl, int64_t base, int64_t ric, std::string s, int64_t off, int64_t rem) {
  if (rem < int64_t{0}) {
    return std::nullopt;
  } else {
    const auto b = al_at(s, off);
    const auto ht = tbl.huff;
    if ((b & int64_t{128}) == int64_t{128}) {
      const auto is_st = ((b & int64_t{64}) == int64_t{64});
      const auto r = qpack_decode_int(s, off, int64_t{6});
      if (al_is_null(r)) {
        return std::nullopt;
      } else if (al_truthy(is_st)) {
        if ((al_head(r) < int64_t{0}) || (al_head(r) >= int64_t{99})) {
          return std::nullopt;
        } else {
          return al_cons(al_cons(qpack_static_name(al_head(r)), qpack_static_val(al_head(r))), al_tail(r));
        }
      } else {
        const auto e = dyn_checked(tbl, al_fx_sub(al_fx_sub(base, int64_t{1}), al_head(r)), ric);
        if (al_is_null(e)) {
          return std::nullopt;
        } else {
          return al_cons(al_cons(e.name, e.value), al_tail(r));
        }
      }
    } else if ((b & int64_t{240}) == int64_t{16}) {
      const auto r = qpack_decode_int(s, off, int64_t{4});
      if (al_is_null(r)) {
        return std::nullopt;
      } else {
        const auto e = dyn_checked(tbl, al_fx_add(base, al_head(r)), ric);
        if (al_is_null(e)) {
          return std::nullopt;
        } else {
          return al_cons(al_cons(e.name, e.value), al_tail(r));
        }
      }
    } else if ((b & int64_t{192}) == int64_t{64}) {
      const auto is_st = ((b & int64_t{16}) == int64_t{16});
      const auto r = qpack_decode_int(s, off, int64_t{4});
      if (al_is_null(r)) {
        return std::nullopt;
      } else {
        const auto nm = [&]() -> AlVal {
          if (al_truthy(is_st)) {
            if ((al_head(r) < int64_t{0}) || (al_head(r) >= int64_t{99})) {
              return nullptr;
            } else {
              return qpack_static_name(al_head(r));
            }
          } else {
            const auto e = dyn_checked(tbl, al_fx_sub(al_fx_sub(base, int64_t{1}), al_head(r)), ric);
            if (al_is_null(e)) {
              return nullptr;
            } else {
              return e.name;
            }
          }
        }();
        if (al_is_null(nm)) {
          return std::nullopt;
        } else {
          const auto vbud = al_fx_sub(rem, al_len(nm));
          if (vbud < int64_t{0}) {
            return std::nullopt;
          } else {
            const auto v = qpack_decode_str(s, al_tail(r), int64_t{7}, true, ht, vbud);
            if (al_is_null(v)) {
              return std::nullopt;
            } else {
              return al_cons(al_cons(nm, al_head(v)), al_tail(v));
            }
          }
        }
      }
    } else if ((b & int64_t{224}) == int64_t{32}) {
      const auto nm = qpack_decode_str(s, off, int64_t{3}, true, ht, rem);
      if (al_is_null(nm)) {
        return std::nullopt;
      } else {
        const auto vbud = al_fx_sub(rem, al_len(al_head(nm)));
        if (vbud < int64_t{0}) {
          return std::nullopt;
        } else {
          const auto v = qpack_decode_str(s, al_tail(nm), int64_t{7}, true, ht, vbud);
          if (al_is_null(v)) {
            return std::nullopt;
          } else {
            return al_cons(al_cons(al_head(nm), al_head(v)), al_tail(v));
          }
        }
      }
    } else if ((b & int64_t{240}) == int64_t{0}) {
      const auto r = qpack_decode_int(s, off, int64_t{3});
      if (al_is_null(r)) {
        return std::nullopt;
      } else {
        const auto e = dyn_checked(tbl, al_fx_add(base, al_head(r)), ric);
        if (al_is_null(e)) {
          return std::nullopt;
        } else {
          const auto vbud = al_fx_sub(rem, al_len(e.name));
          if (vbud < int64_t{0}) {
            return std::nullopt;
          } else {
            const auto v = qpack_decode_str(s, al_tail(r), int64_t{7}, true, ht, vbud);
            if (al_is_null(v)) {
              return std::nullopt;
            } else {
              return al_cons(al_cons(e.name, al_head(v)), al_tail(v));
            }
          }
        }
      }
    } else {
      return std::nullopt;
    }
  }
}

/// Decode dynamic field lines until end of section, enforcing size and line-count limits before decoding literals.
// local
[[nodiscard]] QpackDecRes dec_fields_dyn_loop(QpackTable tbl, int64_t base, int64_t ric, std::string s, int64_t off, int64_t size, int64_t n, std::vector<std::pair<std::string, std::string>> acc) {
  if (off >= al_len(s)) {
    return make_qpackdecres(int64_t{0}, al_reverse(acc), ric, int64_t{0});
  } else if (n >= max_field_lines()) {
    return make_qpackdecres(int64_t{2}, nullptr, int64_t{0}, int64_t{512});
  } else {
    const auto r = dec_field_dyn(
      tbl,
      base,
      ric,
      s,
      off,
      al_fx_sub(al_fx_sub(max_field_section_size(), size), int64_t{32})
    );
    if (al_is_null(r)) {
      return make_qpackdecres(int64_t{2}, nullptr, int64_t{0}, int64_t{512});
    } else {
      const auto sz = al_fx_add(size, al_fx_add(int64_t{32}, al_fx_add(al_len(al_head(al_head(r))), al_len(al_tail(al_head(r))))));
      if (sz > max_field_section_size()) {
        return make_qpackdecres(int64_t{2}, nullptr, int64_t{0}, int64_t{512});
      } else {
        return dec_fields_dyn_loop(
          tbl,
          base,
          ric,
          s,
          al_tail(r),
          sz,
          al_fx_add(n, int64_t{1}),
          al_cons(al_head(r), acc)
        );
      }
    }
  }
}

/// Decode a QPACK field section against dynamic table tbl: returns status 0 (ok), 1 (blocked on ric),
/// or 2 (QPACK_DECOMPRESSION_FAILED = 512).
[[nodiscard]] QpackDecRes qpack_decode_section_dyn(QpackTable tbl, std::string s) {
  const auto eric = qpack_decode_int(s, int64_t{0}, int64_t{8});
  if (al_is_null(eric) || (al_tail(eric) >= al_len(s))) {
    return make_qpackdecres(int64_t{2}, nullptr, int64_t{0}, int64_t{512});
  } else {
    const auto ric = qpack_decode_ric(tbl.max_cap, tbl.insert_count, al_head(eric));
    if (ric < int64_t{0}) {
      return make_qpackdecres(int64_t{2}, nullptr, int64_t{0}, int64_t{512});
    } else if (ric > tbl.insert_count) {
      return make_qpackdecres(int64_t{1}, nullptr, ric, int64_t{0});
    } else {
      const auto sb = al_at(s, al_tail(eric));
      const auto neg = ((sb & int64_t{128}) == int64_t{128});
      const auto db = qpack_decode_int(s, al_tail(eric), int64_t{7});
      if (al_is_null(db)) {
        return make_qpackdecres(int64_t{2}, nullptr, int64_t{0}, int64_t{512});
      } else {
        const auto base = al_if(al_truthy(neg), [&]() { return al_fx_sub(al_fx_sub(ric, al_head(db)), int64_t{1}); }, [&]() { return al_fx_add(ric, al_head(db)); });
        if (base < int64_t{0}) {
          return make_qpackdecres(int64_t{2}, nullptr, int64_t{0}, int64_t{512});
        } else {
          return dec_fields_dyn_loop(tbl, base, ric, s, al_tail(db), int64_t{0}, int64_t{0}, {});
        }
      }
    }
  }
}

}  // namespace acr_h3_qpack

