// [Alien pure view (cpp) | 82 fns, 3 structs | 0 effectful]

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
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
}
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}
inline std::string al_bytes_byte(int64_t b) { return std::string(1, static_cast<char>(b & 255)); }
inline int64_t al_bytes_find_byte(const std::string& s, int64_t start, int64_t b) {
  if (start < 0 || static_cast<std::size_t>(start) >= s.size()) return -1;
  const auto pos = s.find(static_cast<char>(b & 255), static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}

namespace acr_grpc_codec {

// export: imin, ms-until, u32-be, u16-be, rd-u16, rd-u32, starts-with, ends-with, grpc-pct-encode, grpc-pct-decode, grpc-base64-encode, grpc-base64-decode, grpc-binary-metadata-values, grpc-parse-timeout, grpc-format-timeout, grpc-http-status-to-code, parse-digits, md-to-wire, md-decode, pairs-to-map, grpc-content-type-p, gsreqhdrs, make-gsreqhdrs, gsreqhdrs-err, gsreqhdrs-pseudo, gsreqhdrs-headers, gsflood, gs-flood-new, gs-flood-ctl, gs-flood-open, gs-flood-reset, gs-parse-hdrs, gs-req-hdrs, gs-hdr-clen, gs-hpack-decode, strip-headers, strip-data, chunks-len, header-frames, status-pairs, resp-pairs, call-headers, parse-status, grpc-path-ok, grpcsettings, grpcsettings-err, grpcsettings-has-ht, grpcsettings-ht, grpcsettings-min-ht, grpcsettings-iw, grpcsettings-mf, grpcsettings-ms, grpc-settings-has-iws-p, grpc-parse-settings

// namespace h2 = acr_h2  (import acr_h2)
// namespace h1x = http1_lex  (import http1_lex)

/// Validated request header block: err is "" when well-formed.
struct GsReqHdrs {
  std::string err;
  std::unordered_map<std::string, std::string> pseudo;
  std::unordered_map<std::string, std::string> headers;
};

[[nodiscard]] inline GsReqHdrs make_gsreqhdrs(std::string err, std::unordered_map<std::string, std::string> pseudo, std::unordered_map<std::string, std::string> headers) {
  return GsReqHdrs{std::move(err), std::move(pseudo), std::move(headers)};
}

/// Per-connection HTTP/2 control-frame and rapid-reset flood counters (CVE-2019-9512/9515, CVE-2023-44487).
struct GsFlood {
  int64_t ctl_frames;
  int64_t opened;
  int64_t resets;
};

[[nodiscard]] inline GsFlood make_gsflood(int64_t ctl_frames, int64_t opened, int64_t resets) {
  return GsFlood{std::move(ctl_frames), std::move(opened), std::move(resets)};
}

/// Summary of one validated RFC 9113 SETTINGS frame applied in O(K + M) instead of O(K * M).
struct GrpcSettings {
  int64_t err;
  bool has_ht;
  int64_t ht;
  int64_t min_ht;
  int64_t iw;
  int64_t mf;
  int64_t ms;
};

[[nodiscard]] inline GrpcSettings make_grpcsettings(int64_t err, bool has_ht, int64_t ht, int64_t min_ht, int64_t iw, int64_t mf, int64_t ms) {
  return GrpcSettings{std::move(err), std::move(has_ht), std::move(ht), std::move(min_ht), std::move(iw), std::move(mf), std::move(ms)};
}

struct GsReqHdrs;
struct GsFlood;
struct GrpcSettings;
[[nodiscard]] int64_t md_left(std::string s, int64_t i, int64_t end);
[[nodiscard]] int64_t md_right(std::string s, int64_t start, int64_t end);
[[nodiscard]] bool path_ok_loop(std::string s, int64_t i, int64_t n);

/// Smaller of two integers.
[[nodiscard]] int64_t imin(int64_t a, int64_t b) {
  if (a < b) {
    return a;
  } else {
    return b;
  }
}

/// Convert a monotonic deadline to a receive timeout without expiring early or wrapping 61-bit fixnums.
[[nodiscard]] int64_t ms_until(int64_t deadline, int64_t now) {
  if (deadline <= now) {
    return int64_t{0};
  } else if ((deadline >= int64_t{0}) && (now < int64_t{0})) {
    const auto d1 = al_fx_div(deadline, int64_t{1000000});
    const auto r1 = al_mod(deadline, int64_t{1000000});
    const auto a2 = al_fx_sub(int64_t{-1}, now);
    const auto q2 = al_fx_div(a2, int64_t{1000000});
    const auto r2 = al_fx_add(al_mod(a2, int64_t{1000000}), int64_t{1});
    const auto rs = al_fx_add(r1, r2);
    return al_fx_add(al_fx_add(d1, q2), [&]() -> AlVal {
      if (rs == int64_t{0}) {
        return int64_t{0};
      } else if (rs <= int64_t{1000000}) {
        return int64_t{1};
      } else {
        return int64_t{2};
      }
    }());
  } else {
    const auto diff = al_fx_sub(deadline, now);
    const auto q = al_fx_div(diff, int64_t{1000000});
    if (al_mod(diff, int64_t{1000000}) == int64_t{0}) {
      return q;
    } else {
      return al_fx_add(q, int64_t{1});
    }
  }
}

/// Encode v as 4 big-endian bytes.
[[nodiscard]] std::string u32_be(int64_t v) {
  return al_cat(al_bytes_byte((al_shr(v, int64_t{24}) & int64_t{255})), al_bytes_byte((al_shr(v, int64_t{16}) & int64_t{255})), al_bytes_byte((al_shr(v, int64_t{8}) & int64_t{255})), al_bytes_byte((v & int64_t{255})));
}

/// Encode v as 2 big-endian bytes.
[[nodiscard]] std::string u16_be(int64_t v) {
  return al_cat(al_bytes_byte((al_shr(v, int64_t{8}) & int64_t{255})), al_bytes_byte((v & int64_t{255})));
}

/// Read a big-endian 16-bit integer at off.
[[nodiscard]] int64_t rd_u16(std::string s, int64_t off) {
  return (al_shl(al_at(s, off), int64_t{8}) | al_at(s, al_fx_add(off, int64_t{1})));
}

/// Read a big-endian 32-bit integer at off.
[[nodiscard]] int64_t rd_u32(std::string s, int64_t off) {
  return (al_shl(al_at(s, off), int64_t{24}) | (al_shl(al_at(s, al_fx_add(off, int64_t{1})), int64_t{16}) | (al_shl(al_at(s, al_fx_add(off, int64_t{2})), int64_t{8}) | al_at(s, al_fx_add(off, int64_t{3})))));
}

/// True when s begins with prefix.
[[nodiscard]] bool starts_with(std::string s, std::string prefix) {
  return ((al_len(s) >= al_len(prefix)) && al_equal(al_sub(s, int64_t{0}, al_len(prefix)), prefix));
}

/// True when s ends with suffix.
[[nodiscard]] bool ends_with(std::string s, std::string suffix) {
  const auto n = al_len(s);
  const auto k = al_len(suffix);
  return ((n >= k) && al_equal(al_sub(s, al_fx_sub(n, k), n), suffix));
}

/// Upper-case hexadecimal digit for a nibble.
// local
[[nodiscard]] std::string hex_char(int64_t n) {
  return al_sub("0123456789ABCDEF", n, al_fx_add(n, int64_t{1}));
}

/// Value of an ASCII hexadecimal digit, or -1.
// local
[[nodiscard]] int64_t hex_val(int64_t c) {
  if ((c >= int64_t{48}) && (c <= int64_t{57})) {
    return al_fx_sub(c, int64_t{48});
  } else if ((c >= int64_t{65}) && (c <= int64_t{70})) {
    return al_fx_sub(c, int64_t{55});
  } else if ((c >= int64_t{97}) && (c <= int64_t{102})) {
    return al_fx_sub(c, int64_t{87});
  } else {
    return int64_t{-1};
  }
}

/// Percent-encode bytes outside printable ASCII and '%' (gRPC grpc-message encoding), plus a leading
/// or trailing space, which RFC 9113 Section 8.2.1 forbids at the edges of a field value.
// local
[[nodiscard]] std::string pct_enc_loop(std::string s, int64_t i, int64_t n, std::vector<std::string> acc) {
  if (i >= n) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto c = al_at(s, i);
    return pct_enc_loop(
      s,
      al_fx_add(i, int64_t{1}),
      n,
      al_cons([&]() -> AlVal {
        if ((c < int64_t{32}) ||
          (c > int64_t{126}) ||
          (c == int64_t{37}) ||
          ((c == int64_t{32}) && ((i == int64_t{0}) || (i == al_fx_sub(n, int64_t{1}))))) {
          return al_cat("%", hex_char(al_shr(c, int64_t{4})), hex_char((c & int64_t{15})));
        } else {
          return al_sub(s, i, al_fx_add(i, int64_t{1}));
        }
      }(), acc)
    );
  }
}

/// Percent-encode a status message for the grpc-message header.
[[nodiscard]] std::string grpc_pct_encode(std::string s) {
  return pct_enc_loop(s, int64_t{0}, al_len(s), {});
}

/// Decode %XX escapes; malformed escapes are kept verbatim as the gRPC spec requires.
// local
[[nodiscard]] std::string pct_dec_loop(std::string s, int64_t i, int64_t n, std::vector<std::string> acc) {
  if (i >= n) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto c = al_at(s, i);
    if ((c == int64_t{37}) &&
      (al_fx_add(i, int64_t{2}) < n) &&
      (hex_val(al_at(s, al_fx_add(i, int64_t{1}))) >= int64_t{0}) &&
      (hex_val(al_at(s, al_fx_add(i, int64_t{2}))) >= int64_t{0})) {
      return pct_dec_loop(
        s,
        al_fx_add(i, int64_t{3}),
        n,
        al_cons(al_bytes_byte((al_shl(hex_val(al_at(s, al_fx_add(i, int64_t{1}))), int64_t{4}) | hex_val(al_at(s, al_fx_add(i, int64_t{2}))))), acc)
      );
    } else {
      return pct_dec_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        al_cons(al_sub(s, i, al_fx_add(i, int64_t{1})), acc)
      );
    }
  }
}

/// Decode a percent-encoded grpc-message value.
[[nodiscard]] std::string grpc_pct_decode(std::string s) {
  return pct_dec_loop(s, int64_t{0}, al_len(s), {});
}

/// The standard Base64 alphabet.
// local
[[nodiscard]] std::string b64_alpha() {
  return "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
}

/// One Base64 output character for a 6-bit value.
// local
[[nodiscard]] std::string b64_char(int64_t v) {
  return al_sub(b64_alpha(), v, al_fx_add(v, int64_t{1}));
}

/// Padded Base64 encoding, three input bytes per step.
// local
[[nodiscard]] std::string b64_enc_loop(std::string s, int64_t i, int64_t n, std::vector<std::string> acc) {
  if (i >= n) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto r = al_fx_sub(n, i);
    const auto b0 = al_at(s, i);
    const auto b1 = al_if((r > int64_t{1}), [&]() { return al_at(s, al_fx_add(i, int64_t{1})); }, [&]() { return int64_t{0}; });
    const auto b2 = al_if((r > int64_t{2}), [&]() { return al_at(s, al_fx_add(i, int64_t{2})); }, [&]() { return int64_t{0}; });
    const auto chunk = al_cat(b64_char(al_shr(b0, int64_t{2})), b64_char((al_shl((b0 & int64_t{3}), int64_t{4}) | al_shr(b1, int64_t{4}))), al_if((r > int64_t{1}), [&]() { return b64_char((al_shl((b1 & int64_t{15}), int64_t{2}) | al_shr(b2, int64_t{6}))); }, [&]() { return "="; }), al_if((r > int64_t{2}), [&]() { return b64_char((b2 & int64_t{63})); }, [&]() { return "="; }));
    return b64_enc_loop(s, al_fx_add(i, int64_t{3}), n, al_cons(chunk, acc));
  }
}

/// Base64-encode binary metadata ("-bin" header values).
[[nodiscard]] std::string grpc_base64_encode(std::string s) {
  return b64_enc_loop(s, int64_t{0}, al_len(s), {});
}

/// Value of a standard RFC 4648 Base64 character, or -1.
// local
[[nodiscard]] int64_t b64_val(int64_t c) {
  if ((c >= int64_t{65}) && (c <= int64_t{90})) {
    return al_fx_sub(c, int64_t{65});
  } else if ((c >= int64_t{97}) && (c <= int64_t{122})) {
    return al_fx_sub(c, int64_t{71});
  } else if ((c >= int64_t{48}) && (c <= int64_t{57})) {
    return al_fx_add(c, int64_t{4});
  } else if (c == int64_t{43}) {
    return int64_t{62};
  } else if (c == int64_t{47}) {
    return int64_t{63};
  } else {
    return int64_t{-1};
  }
}

/// Decode Base64 sextets from i, accumulating bits; nil on any invalid character.
// local
[[nodiscard]] std::optional<std::string> b64_dec_loop(std::string s, int64_t i, int64_t n, int64_t bits, int64_t nbits, std::vector<std::string> acc) {
  if (i >= n) {
    if ((nbits >= int64_t{6}) ||
      (!((bits & al_fx_sub(al_shl(int64_t{1}, nbits), int64_t{1})) == int64_t{0}))) {
      return std::nullopt;
    } else {
      return al_bytes_concat(al_reverse(acc));
    }
  } else {
    const auto v = b64_val(al_at(s, i));
    if (v < int64_t{0}) {
      return std::nullopt;
    } else {
      const auto b = ((al_shl(bits, int64_t{6}) | v) & int64_t{4095});
      const auto nb = al_fx_add(nbits, int64_t{6});
      if (nb >= int64_t{8}) {
        return b64_dec_loop(
          s,
          al_fx_add(i, int64_t{1}),
          n,
          b,
          al_fx_sub(nb, int64_t{8}),
          al_cons(al_bytes_byte((al_shr(b, al_fx_sub(nb, int64_t{8})) & int64_t{255})), acc)
        );
      } else {
        return b64_dec_loop(s, al_fx_add(i, int64_t{1}), n, b, nb, acc);
      }
    }
  }
}

/// Strip trailing '=' padding (at most two) before decoding.
// local
[[nodiscard]] int64_t b64_unpadded_len(std::string s, int64_t n, int64_t k) {
  if ((n > int64_t{0}) &&
    (k < int64_t{2}) &&
    (al_at(s, al_fx_sub(n, int64_t{1})) == int64_t{61})) {
    return b64_unpadded_len(s, al_fx_sub(n, int64_t{1}), al_fx_add(k, int64_t{1}));
  } else {
    return n;
  }
}

/// Decode padded or unpadded Base64 (gRPC binary metadata); nil when malformed.
[[nodiscard]] std::optional<std::string> grpc_base64_decode(std::string s) {
  const auto n = b64_unpadded_len(s, al_len(s), int64_t{0});
  const auto r = al_mod(n, int64_t{4});
  const auto pad = al_fx_sub(al_len(s), n);
  if ((r == int64_t{1}) ||
    ((pad > int64_t{0}) && ((r < int64_t{2}) || (!(pad == al_fx_sub(int64_t{4}, r)))))) {
    return std::nullopt;
  } else {
    return b64_dec_loop(s, int64_t{0}, n, int64_t{0}, int64_t{0}, {});
  }
}

/// Parse decimal digits s[i..n) into a 61-bit fixnum; -1 on any non-digit or overflow.
[[nodiscard]] int64_t parse_digits(std::string s, int64_t i, int64_t n, int64_t acc) {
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
        return parse_digits(s, al_fx_add(i, int64_t{1}), n, al_fx_add(al_fx_mul(acc, int64_t{10}), d));
      }
    } else {
      return int64_t{-1};
    }
  }
}

/// Ceiling division for non-negative operands.
// local
[[nodiscard]] int64_t ceil_div(int64_t a, int64_t b) {
  return al_fx_div(al_fx_add(a, al_fx_sub(b, int64_t{1})), b);
}

/// Parse a grpc-timeout value (1..8 ASCII digits plus unit H, M, S, m, u or n) into milliseconds,
/// rounding sub-millisecond units up; -1 when malformed.
[[nodiscard]] int64_t grpc_parse_timeout(std::string s) {
  const auto n = al_len(s);
  if ((n < int64_t{2}) || (n > int64_t{9})) {
    return int64_t{-1};
  } else {
    const auto v = parse_digits(s, int64_t{0}, al_fx_sub(n, int64_t{1}), int64_t{0});
    const auto unit = al_at(s, al_fx_sub(n, int64_t{1}));
    if (v < int64_t{0}) {
      return int64_t{-1};
    } else if (unit == int64_t{72}) {
      return al_fx_mul(v, int64_t{3600000});
    } else if (unit == int64_t{77}) {
      return al_fx_mul(v, int64_t{60000});
    } else if (unit == int64_t{83}) {
      return al_fx_mul(v, int64_t{1000});
    } else if (unit == int64_t{109}) {
      return v;
    } else if (unit == int64_t{117}) {
      return ceil_div(v, int64_t{1000});
    } else if (unit == int64_t{110}) {
      return ceil_div(v, int64_t{1000000});
    } else {
      return int64_t{-1};
    }
  }
}

/// Format a millisecond deadline as grpc-timeout ("250m", or whole seconds when too large); a non-positive
/// one is "0m" and seconds round up without overflowing, so the value is always 1..8 digits plus a unit.
[[nodiscard]] std::string grpc_format_timeout(int64_t ms) {
  if (ms <= int64_t{0}) {
    return "0m";
  } else if (ms <= int64_t{99999999}) {
    return al_cat(al_str(ms), "m");
  } else {
    return al_cat(al_str(imin(
      al_fx_add(al_fx_div(ms, int64_t{1000}), ((al_mod(ms, int64_t{1000}) == int64_t{0}) ? int64_t{0} : int64_t{1})),
      int64_t{99999999}
    )), "S");
  }
}

/// Map a non-200 HTTP status to a gRPC code (gRPC HTTP-to-gRPC status mapping).
[[nodiscard]] int64_t grpc_http_status_to_code(int64_t status) {
  if (status == int64_t{400}) {
    return int64_t{13};
  } else if (status == int64_t{401}) {
    return int64_t{16};
  } else if (status == int64_t{403}) {
    return int64_t{7};
  } else if (status == int64_t{404}) {
    return int64_t{12};
  } else if ((status == int64_t{429}) ||
    (status == int64_t{502}) ||
    (status == int64_t{503}) ||
    (status == int64_t{504})) {
    return int64_t{14};
  } else {
    return int64_t{2};
  }
}

/// True for a valid lowercase metadata name byte: a-z, 0-9, '-', '_', '.'.
// local
[[nodiscard]] bool md_name_byte_ok(int64_t c) {
  return (((c >= int64_t{97}) && (c <= int64_t{122})) ||
    ((c >= int64_t{48}) && (c <= int64_t{57})) ||
    (c == int64_t{45}) ||
    (c == int64_t{95}) ||
    (c == int64_t{46}));
}

/// Check every byte of a metadata name from i.
// local
[[nodiscard]] bool md_name_loop(std::string s, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else if (md_name_byte_ok(al_at(s, i))) {
    return md_name_loop(s, al_fx_add(i, int64_t{1}), n);
  } else {
    return false;
  }
}

/// True for a non-empty, lowercase gRPC metadata name.
// local
[[nodiscard]] bool md_name_ok(std::string s) {
  return ((al_len(s) > int64_t{0}) && md_name_loop(s, int64_t{0}, al_len(s)));
}

/// Check every byte of an ASCII metadata value from i (printable ASCII and space only).
// local
[[nodiscard]] bool md_value_loop(std::string s, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else if ((al_at(s, i) >= int64_t{32}) && (al_at(s, i) <= int64_t{126})) {
    return md_value_loop(s, al_fx_add(i, int64_t{1}), n);
  } else {
    return false;
  }
}

/// True for a printable-ASCII metadata value.
// local
[[nodiscard]] bool md_value_ok(std::string s) {
  return md_value_loop(s, int64_t{0}, al_len(s));
}

/// Names an application may never set as custom metadata (transport and gRPC-reserved headers).
// local
[[nodiscard]] bool md_reserved(std::string k) {
  return (starts_with(k, "grpc-") ||
    al_equal(k, "content-type") ||
    al_equal(k, "te") ||
    al_equal(k, "user-agent") ||
    al_equal(k, "host") ||
    al_equal(k, "connection") ||
    al_equal(k, "keep-alive") ||
    al_equal(k, "proxy-connection") ||
    al_equal(k, "transfer-encoding") ||
    al_equal(k, "upgrade") ||
    al_equal(k, "content-length"));
}

/// Encode custom metadata into wire header pairs: names are lowercased, reserved or invalid names
/// are dropped, "-bin" values are Base64-encoded, and other values have surrounding SP/HTAB trimmed
/// (RFC 9113 Section 8.2.1 forbids them on the wire) and must be printable ASCII.
[[nodiscard]] std::vector<std::pair<std::string, std::string>> md_to_wire(std::unordered_map<std::string, std::string> md, std::vector<std::string> keys, std::vector<std::pair<std::string, std::string>> acc) {
  if (al_list_empty(keys)) {
    return al_reverse(acc);
  } else {
    const auto k0 = al_head(keys);
    const auto k = al_string_downcase(k0);
    const auto v0 = al_get(md, k0);
    const auto start = md_left(v0, int64_t{0}, al_len(v0));
    const auto v = al_if(ends_with(k, "-bin"), [&]() { return v0; }, [&]() { return al_sub(v0, start, md_right(v0, start, al_len(v0))); });
    if ((!md_name_ok(k)) || md_reserved(k)) {
      return md_to_wire(md, al_tail(keys), acc);
    } else if (ends_with(k, "-bin")) {
      return md_to_wire(md, al_tail(keys), al_cons(al_cons(k, grpc_base64_encode(v)), acc));
    } else if (md_value_ok(v)) {
      return md_to_wire(md, al_tail(keys), al_cons(al_cons(k, v), acc));
    } else {
      return md_to_wire(md, al_tail(keys), acc);
    }
  }
}

/// Trim HTTP optional whitespace from the left of one metadata value.
// local
[[nodiscard]] int64_t md_left(std::string s, int64_t i, int64_t end) {
  if ((i < end) && ((al_at(s, i) == int64_t{32}) || (al_at(s, i) == int64_t{9}))) {
    return md_left(s, al_fx_add(i, int64_t{1}), end);
  } else {
    return i;
  }
}

/// Trim HTTP optional whitespace from the right of one metadata value.
// local
[[nodiscard]] int64_t md_right(std::string s, int64_t start, int64_t end) {
  if ((start < end) &&
    ((al_at(s, al_fx_sub(end, int64_t{1})) == int64_t{32}) ||
      (al_at(s, al_fx_sub(end, int64_t{1})) == int64_t{9}))) {
    return md_right(s, start, al_fx_sub(end, int64_t{1}));
  } else {
    return end;
  }
}

/// Decode each comma-separated binary metadata occurrence; nil if any occurrence is malformed.
// local
[[nodiscard]] std::vector<std::string> md_bin_decode(std::string s, int64_t i, std::vector<std::string> acc) {
  const auto comma = al_bytes_find_byte(s, i, int64_t{44});
  const auto end = al_if((comma < int64_t{0}), [&]() { return al_len(s); }, [&]() { return comma; });
  const auto start = md_left(s, i, end);
  const auto v = grpc_base64_decode(al_sub(s, start, md_right(s, start, end)));
  if (al_is_null(v)) {
    return {};
  } else if (comma < int64_t{0}) {
    return al_reverse(al_cons(v, acc));
  } else {
    return md_bin_decode(s, al_fx_add(comma, int64_t{1}), al_cons(v, acc));
  }
}

/// Use a key that cannot occur on the wire to retain repeated binary values alongside the first.
// local
[[nodiscard]] std::string md_bin_key(std::string k) {
  return al_cat(":grpc-bin:", k);
}

/// Read all decoded occurrences of a binary metadata key, in wire order.
/// The ordinary metadata lookup still returns the first occurrence for compatibility.
[[nodiscard]] std::vector<std::string> grpc_binary_metadata_values(std::unordered_map<std::string, std::string> md, std::string k) {
  const auto multi = md_bin_key(k);
  if (al_has(md, multi)) {
    return md_bin_decode(al_narrow<std::string>(al_get(md, multi)), int64_t{0}, {});
  } else if (ends_with(k, "-bin") && al_has(md, k)) {
    return std::vector<std::string>{al_get(md, k)};
  } else {
    return {};
  }
}

/// Decode binary metadata, retaining repeated occurrences and dropping malformed values.
// local
[[nodiscard]] std::unordered_map<std::string, std::string> md_from_wire(std::unordered_map<std::string, std::string> hdrs, std::vector<std::string> keys, std::unordered_map<std::string, std::string> acc) {
  if (al_list_empty(keys)) {
    return acc;
  } else {
    const auto k = al_head(keys);
    const auto v = al_get(hdrs, k);
    if (ends_with(k, "-bin")) {
      const auto ds = md_bin_decode(v, int64_t{0}, {});
      return md_from_wire(
        hdrs,
        al_tail(keys),
        [&]() -> AlVal {
          if (al_list_empty(ds)) {
            return acc;
          } else if (al_list_empty(al_tail(ds))) {
            return al_put(acc, k, al_head(ds));
          } else {
            return al_put(al_put(acc, k, al_head(ds)), md_bin_key(k), v);
          }
        }()
      );
    } else {
      return md_from_wire(hdrs, al_tail(keys), al_put(acc, k, v));
    }
  }
}

/// Decode all "-bin" values of a header map.
[[nodiscard]] std::unordered_map<std::string, std::string> md_decode(std::unordered_map<std::string, std::string> hdrs) {
  return md_from_wire(hdrs, al_map_keys(hdrs), {});
}

/// Convert a list of header pairs into a map (later duplicates overwrite earlier ones).
[[nodiscard]] std::unordered_map<std::string, std::string> pairs_to_map(std::vector<std::pair<std::string, std::string>> ps, std::unordered_map<std::string, std::string> acc) {
  if (al_list_empty(ps)) {
    return acc;
  } else {
    return pairs_to_map(al_tail(ps), al_put(acc, al_head(al_head(ps)), al_tail(al_head(ps))));
  }
}

/// True when a content-type names the gRPC protocol ("application/grpc", "+proto", ";params").
[[nodiscard]] bool grpc_content_type_p(std::string ct) {
  const auto c = al_string_downcase(ct);
  return (al_equal(c, "application/grpc") ||
    starts_with(c, "application/grpc+") ||
    starts_with(c, "application/grpc;"));
}

/// Construct zeroed flood counters for a fresh gRPC HTTP/2 connection.
[[nodiscard]] GsFlood gs_flood_new() {
  return make_gsflood(int64_t{0}, int64_t{0}, int64_t{0});
}

/// Count one non-ACK PING or SETTINGS control frame; returns nil once the 1024-frame flood cap is exceeded.
[[nodiscard]] std::optional<GsFlood> gs_flood_ctl(GsFlood fl) {
  const auto n = al_fx_add(fl.ctl_frames, int64_t{1});
  if (n > int64_t{1024}) {
    return std::nullopt;
  } else {
    return gsflood_with_ctl_frames(fl, n);
  }
}

/// Count one newly opened peer stream for rapid-reset ratio accounting.
[[nodiscard]] GsFlood gs_flood_open(GsFlood fl) {
  return gsflood_with_opened(fl, al_fx_add(fl.opened, int64_t{1}));
}

/// Count one peer RST_STREAM; returns nil once resets exceed opened/2 + 100 (CVE-2023-44487 rapid-reset cap).
[[nodiscard]] std::optional<GsFlood> gs_flood_reset(GsFlood fl) {
  const auto nr = al_fx_add(fl.resets, int64_t{1});
  if (nr > al_fx_add(al_shr(fl.opened, int64_t{1}), int64_t{100})) {
    return std::nullopt;
  } else {
    return gsflood_with_resets(fl, nr);
  }
}

/// Connection-specific header names forbidden in HTTP/2 (RFC 9113 Section 8.2.2).
// local
[[nodiscard]] bool conn_specific_p(std::string k) {
  return (al_equal(k, "connection") ||
    al_equal(k, "keep-alive") ||
    al_equal(k, "proxy-connection") ||
    al_equal(k, "transfer-encoding") ||
    al_equal(k, "upgrade"));
}

/// True when a header value holds only RFC 9110 field-content bytes (HTAB, SP, VCHAR, obs-text; no CTL/DEL).
// local
[[nodiscard]] bool hv_ok_loop(std::string v, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto c = al_at(v, i);
    return (((c < int64_t{32}) && (!(c == int64_t{9}))) || (c == int64_t{127}));
  }())) {
    return false;
  } else {
    return hv_ok_loop(v, al_fx_add(i, int64_t{1}), n);
  }
}

/// True for ASCII SP or HTAB.
// local
[[nodiscard]] bool ws_byte_p(int64_t c) {
  return ((c == int64_t{32}) || (c == int64_t{9}));
}

/// RFC 9113 Section 8.2.1 field value check: valid field-content bytes only and no leading or trailing SP/HTAB.
// local
[[nodiscard]] bool hv_ok(std::string v) {
  const auto n = al_len(v);
  return (hv_ok_loop(v, int64_t{0}, n) &&
    ((n == int64_t{0}) ||
      (!(ws_byte_p(al_at_c<0>(v)) || ws_byte_p(al_at(v, al_fx_sub(n, int64_t{1})))))));
}

/// True for a lowercase RFC 9110 tchar byte (RFC 9113 Section 8.2.1 regular field-name alphabet).
// local
[[nodiscard]] bool hn_tchar_lower_p(int64_t c) {
  return (((c >= int64_t{97}) && (c <= int64_t{122})) ||
    ((c >= int64_t{48}) && (c <= int64_t{57})) ||
    (c == int64_t{45}) ||
    (c == int64_t{95}) ||
    (c == int64_t{46}) ||
    (c == int64_t{33}) ||
    (c == int64_t{35}) ||
    (c == int64_t{36}) ||
    (c == int64_t{37}) ||
    (c == int64_t{38}) ||
    (c == int64_t{39}) ||
    (c == int64_t{42}) ||
    (c == int64_t{43}) ||
    (c == int64_t{94}) ||
    (c == int64_t{96}) ||
    (c == int64_t{124}) ||
    (c == int64_t{126}));
}

/// True when a header name consists strictly of lowercase RFC 9110 tchar bytes.
// local
[[nodiscard]] bool hn_ok_loop(std::string k, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else if (hn_tchar_lower_p(al_at(k, i))) {
    return hn_ok_loop(k, al_fx_add(i, int64_t{1}), n);
  } else {
    return false;
  }
}

/// True for a non-empty RFC 9110 token (tchar including A-Z, for :method).
// local
[[nodiscard]] bool pseudo_token_loop(std::string s, int64_t i, int64_t n) {
  if (i >= n) {
    return (n > int64_t{0});
  } else if (al_truthy([&]() -> AlVal {
    const auto c = al_at(s, i);
    return (((c >= int64_t{65}) && (c <= int64_t{90})) || hn_tchar_lower_p(c));
  }())) {
    return pseudo_token_loop(s, al_fx_add(i, int64_t{1}), n);
  } else {
    return false;
  }
}

/// True for an ASCII letter (A-Z or a-z).
// local
[[nodiscard]] bool ascii_alpha_p(int64_t c) {
  return (((c >= int64_t{65}) && (c <= int64_t{90})) || ((c >= int64_t{97}) && (c <= int64_t{122})));
}

/// True for an RFC 3986 Section 3.1 scheme tail: *(ALPHA / DIGIT / "+" / "-" / ".").
// local
[[nodiscard]] bool pseudo_scheme_loop(std::string s, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto c = al_at(s, i);
    return (ascii_alpha_p(c) ||
      ((c >= int64_t{48}) && (c <= int64_t{57})) ||
      (c == int64_t{43}) ||
      (c == int64_t{45}) ||
      (c == int64_t{46}));
  }())) {
    return pseudo_scheme_loop(s, al_fx_add(i, int64_t{1}), n);
  } else {
    return false;
  }
}

/// True for a valid RFC 3986 :scheme pseudo-header.
// local
[[nodiscard]] bool pseudo_scheme_ok(std::string s) {
  return ((al_len(s) > int64_t{0}) &&
    ascii_alpha_p(al_at_c<0>(s)) &&
    pseudo_scheme_loop(s, int64_t{1}, al_len(s)));
}

/// True for a valid RFC 9113 Section 8.3.1 :authority or host value (non-empty host[:port]).
// local
[[nodiscard]] bool pseudo_authority_ok(std::string a) {
  return ((al_len(a) > int64_t{0}) && al_truthy(h1x::valid_host_value_p(a)));
}

/// True for message-framing/routing headers forbidden in trailers (RFC 9110 Section 6.5.1).
// local
[[nodiscard]] bool gs_forbidden_trailer_p(std::string k) {
  return (al_equal(k, "content-length") || al_equal(k, "host") || al_equal(k, "te"));
}

/// Parse a non-empty decimal content-length value, or -1 if malformed or overflowing.
// local
[[nodiscard]] int64_t gs_parse_clen(std::string v) {
  if (al_len(v) == int64_t{0}) {
    return int64_t{-1};
  } else {
    return parse_digits(v, int64_t{0}, al_len(v), int64_t{0});
  }
}

/// Declared request content-length from validated headers, or -1 when absent.
[[nodiscard]] int64_t gs_hdr_clen(std::unordered_map<std::string, std::string> hs) {
  if (al_has(hs, "content-length")) {
    return gs_parse_clen(al_narrow<std::string>(al_get(hs, "content-length")));
  } else {
    return int64_t{-1};
  }
}

/// True for a valid RFC 9113 Section 8.3.1 :path (visible non-space ASCII; starts with '/' or '*' for OPTIONS).
// local
[[nodiscard]] bool pseudo_path_ok(std::string method, std::string scheme, std::string path) {
  const auto n = al_len(path);
  const auto sl = al_string_downcase(scheme);
  return ((n > int64_t{0}) &&
    path_ok_loop(path, int64_t{0}, n) &&
    ((!(al_equal(sl, "http") || al_equal(sl, "https"))) ||
      (al_at_c<0>(path) == int64_t{47}) ||
      (al_equal(method, "OPTIONS") && al_equal(path, "*"))));
}

/// A failed header validation result carrying detail d.
[[nodiscard]] GsReqHdrs make_gsreqhdrs_err(std::unordered_map<std::string, std::string> ps, std::unordered_map<std::string, std::string> hs, std::string d) {
  return make_gsreqhdrs(d, ps, hs);
}

/// Join each field once, in wire order, keeping cookies' distinct HTTP/2 separator.
// local
[[nodiscard]] std::unordered_map<std::string, std::string> gs_join_hdrs(std::unordered_map<std::string, std::vector<std::string>> frags, std::vector<std::string> ks, std::unordered_map<std::string, std::string> out) {
  if (al_list_empty(ks)) {
    return out;
  } else {
    const auto k = al_head(ks);
    const auto parts = al_get(frags, k);
    return gs_join_hdrs(frags, al_tail(ks), al_put(out, k, al_bytes_concat(al_reverse(parts))));
  }
}

/// Validate decoded fields in wire order; hold duplicates as fragments until the entire list is valid.
[[nodiscard]] GsReqHdrs gs_parse_hdrs(std::vector<std::pair<std::string, std::string>> pairs, bool trailers_p, bool seen_reg, GsReqHdrs r, std::unordered_map<std::string, std::vector<std::string>> frags) {
  if (al_list_empty(pairs)) {
    return gsreqhdrs_with_headers(
      r,
      al_if(trailers_p, [&]() { return AlMap{}; }, [&]() { return gs_join_hdrs(frags, al_map_keys(frags), {}); })
    );
  } else {
    const auto k = al_head(al_head(pairs));
    const auto v = al_tail(al_head(pairs));
    const auto ps = r.pseudo;
    const auto hs = r.headers;
    if (al_len(k) == int64_t{0}) {
      return make_gsreqhdrs_err(ps, hs, "empty header name");
    } else if (!hv_ok(v)) {
      return make_gsreqhdrs_err(ps, hs, "invalid header value");
    } else if (al_at_c<0>(k) == int64_t{58}) {
      if (trailers_p) {
        return make_gsreqhdrs_err(ps, hs, "pseudo-header in trailers");
      } else if (seen_reg) {
        return make_gsreqhdrs_err(ps, hs, "pseudo-header after regular header");
      } else if (!(al_equal(k, ":method") ||
        al_equal(k, ":scheme") ||
        al_equal(k, ":path") ||
        al_equal(k, ":authority"))) {
        return make_gsreqhdrs_err(ps, hs, al_cat("unknown pseudo-header ", k));
      } else if (al_has(ps, k)) {
        return make_gsreqhdrs_err(ps, hs, al_cat("duplicate pseudo-header ", k));
      } else {
        return gs_parse_hdrs(
          al_tail(pairs),
          trailers_p,
          false,
          gsreqhdrs_with_pseudo(r, al_put(ps, k, v)),
          frags
        );
      }
    } else if (!(hn_ok_loop(k, int64_t{0}, al_len(k)))) {
      return make_gsreqhdrs_err(ps, hs, "invalid header name");
    } else if (conn_specific_p(k)) {
      return make_gsreqhdrs_err(ps, hs, al_cat("connection-specific header ", k));
    } else if (trailers_p && gs_forbidden_trailer_p(k)) {
      return make_gsreqhdrs_err(ps, hs, al_cat("forbidden trailer header ", k));
    } else if (al_equal(k, "te")) {
      if ((!(al_equal(v, "trailers"))) || al_has(frags, "te")) {
        return make_gsreqhdrs_err(ps, hs, "te other than single trailers");
      } else {
        return gs_parse_hdrs(al_tail(pairs), trailers_p, true, r, al_put(frags, k, al_list(v)));
      }
    } else if ((!trailers_p) && al_equal(k, "host")) {
      if (al_has(frags, "host") || (!pseudo_authority_ok(v))) {
        return make_gsreqhdrs_err(ps, hs, "duplicate or invalid host header");
      } else {
        return gs_parse_hdrs(al_tail(pairs), trailers_p, true, r, al_put(frags, k, al_list(v)));
      }
    } else if ((!trailers_p) && al_equal(k, "content-length")) {
      const auto n = gs_parse_clen(v);
      const auto prev = al_map_get_or(frags, "content-length", nullptr);
      if (n < int64_t{0}) {
        return make_gsreqhdrs_err(ps, hs, "invalid content-length");
      } else if ((!al_is_null(prev)) && (!(gs_parse_clen(al_head(prev)) == n))) {
        return make_gsreqhdrs_err(ps, hs, "conflicting content-length");
      } else {
        return gs_parse_hdrs(
          al_tail(pairs),
          trailers_p,
          true,
          r,
          al_if(al_is_null(prev), [&]() { return al_put(frags, k, al_list(v)); }, [&]() { return frags; })
        );
      }
    } else {
      const auto prev = al_map_get_or(frags, k, nullptr);
      const auto parts = al_if(al_is_null(prev), [&]() { return al_list(v); }, [&]() { return al_cons(v, al_cons((al_equal(k, "cookie") ? "; " : ", "), prev)); });
      return gs_parse_hdrs(
        al_tail(pairs),
        trailers_p,
        true,
        r,
        al_if(trailers_p, [&]() { return frags; }, [&]() { return al_put(frags, k, parts); })
      );
    }
  }
}

/// Check required request pseudo-headers and their syntax after parsing (RFC 9113 Section 8.3.1).
[[nodiscard]] GsReqHdrs gs_req_hdrs(std::vector<std::pair<std::string, std::string>> pairs) {
  const auto r = gs_parse_hdrs(pairs, false, false, make_gsreqhdrs("", AlMap{}, AlMap{}), {});
  const auto ps = r.pseudo;
  const auto hs = r.headers;
  if (!(al_equal(r.err, ""))) {
    return r;
  } else if (!(al_has(ps, ":method") && al_has(ps, ":scheme") && al_has(ps, ":path"))) {
    return gsreqhdrs_with_err(r, "missing required pseudo-header");
  } else {
    const auto m = al_get(ps, ":method");
    const auto sc = al_get(ps, ":scheme");
    const auto p = al_get(ps, ":path");
    if (!(pseudo_token_loop(m, int64_t{0}, al_len(m)))) {
      return gsreqhdrs_with_err(r, "invalid :method pseudo-header");
    } else if (!pseudo_scheme_ok(sc)) {
      return gsreqhdrs_with_err(r, "invalid :scheme pseudo-header");
    } else if (!(pseudo_path_ok(m, sc, p))) {
      return gsreqhdrs_with_err(r, "invalid :path pseudo-header");
    } else if (al_has(ps, ":authority") &&
      (!(pseudo_authority_ok(al_narrow<std::string>(al_get(ps, ":authority")))))) {
      return gsreqhdrs_with_err(r, "invalid :authority pseudo-header");
    } else if (al_has(ps, ":authority") &&
      al_has(hs, "host") &&
      (!(al_equal(al_string_downcase(al_get(ps, ":authority")), al_string_downcase(al_get(hs, "host")))))) {
      return gsreqhdrs_with_err(r, "conflicting :authority and host");
    } else {
      return r;
    }
  }
}

/// Skip a length-prefixed HPACK literal without decoding its string bytes.
// local
[[nodiscard]] int64_t gs_hpack_skip_str(std::string block, int64_t pos) {
  (void)(h2::acr_h2_hpack_int_decode(block, pos, int64_t{7}));
  if (false) {
    return int64_t{-1};
  }
  if (false) {
    if (size > al_fx_sub(al_len(block), start)) {
      return int64_t{-1};
    } else {
      return al_fx_add(start, size);
    }
  }
  return {};
}

/// Locate the end of a literal field; indexed fields and size updates end at the prefix integer.
// local
[[nodiscard]] int64_t gs_hpack_field_end(std::string block, int64_t pos, int64_t prefix) {
  (void)(h2::acr_h2_hpack_int_decode(block, pos, prefix));
  if (false) {
    return int64_t{-1};
  }
  if (false) {
    if ((prefix == int64_t{7}) || (prefix == int64_t{5})) {
      return next;
    } else {
      const auto val = al_if((idx == int64_t{0}), [&]() { return gs_hpack_skip_str(block, next); }, [&]() { return next; });
      if (val < int64_t{0}) {
        return int64_t{-1};
      } else {
        return gs_hpack_skip_str(block, val);
      }
    }
  }
  return {};
}

/// Decode one representation at a time, charging RFC 7541 field sizes and bounding leading dynamic
/// table size updates before retaining any pair. On overflow close the connection.
[[nodiscard]] h2::Hpackdecoderes gs_hpack_decode(h2::Hpackctx ctx, std::string block, int64_t pos, int64_t size, int64_t count, int64_t upds, std::vector<std::pair<std::string, std::string>> acc) {
  if (pos == al_len(block)) {
    return h2::hpackok(al_reverse(acc), ctx);
  } else {
    const auto b = al_at(block, pos);
    const auto prefix = [&]() -> AlVal {
      if (b >= int64_t{128}) {
        return int64_t{7};
      } else if (b >= int64_t{64}) {
        return int64_t{6};
      } else if (b >= int64_t{32}) {
        return int64_t{5};
      } else {
        return int64_t{4};
      }
    }();
    const auto next = gs_hpack_field_end(block, pos, prefix);
    if (next < int64_t{0}) {
      return h2::hpackerr("truncated HPACK representation");
    } else if ((prefix == int64_t{5}) && (count > int64_t{0})) {
      return h2::hpackerr("HPACK size update after header field");
    } else if ((prefix == int64_t{5}) && (upds >= int64_t{32})) {
      return h2::hpackerr("too many HPACK dynamic table size updates");
    } else if ((!(prefix == int64_t{5})) && (count >= int64_t{128})) {
      return h2::hpackerr("too many decoded header fields");
    } else {
      (void)(h2::acr_h2_hpack_decode(ctx, al_sub(block, pos, next)));
      if (false) {
        return h2::hpackerr(detail);
      }
      if (false) {
        if (al_is_null(fields)) {
          return gs_hpack_decode(ctx1, block, next, size, count, al_fx_add(upds, int64_t{1}), acc);
        } else {
          const auto p = al_head(fields);
          const auto total = al_fx_add(size, al_fx_add(int64_t{32}, al_fx_add(al_len(al_head(p)), al_len(al_tail(p)))));
          if (total > int64_t{65536}) {
            return h2::hpackerr("decoded header list exceeds 64 KiB");
          } else {
            return gs_hpack_decode(
              ctx1,
              block,
              next,
              total,
              al_fx_add(count, int64_t{1}),
              upds,
              al_cons(p, acc)
            );
          }
        }
      }
      return {};
    }
  }
}

/// Strip PADDED and PRIORITY fields from a HEADERS payload, failing closed to "" if truncated or over-padded.
[[nodiscard]] std::string strip_headers(int64_t flags, std::string payload) {
  const auto n = al_len(payload);
  const auto padded = (!((flags & int64_t{8}) == int64_t{0}));
  const auto prio = (!((flags & int64_t{32}) == int64_t{0}));
  const auto start = al_fx_add((al_truthy(padded) ? int64_t{1} : int64_t{0}), (al_truthy(prio) ? int64_t{5} : int64_t{0}));
  if (start > n) {
    return "";
  } else {
    const auto pad = al_if(al_truthy(padded), [&]() { return al_at_c<0>(payload); }, [&]() { return int64_t{0}; });
    const auto end = al_fx_sub(n, pad);
    if (end <= start) {
      return "";
    } else {
      return al_sub(payload, start, end);
    }
  }
}

/// Strip PADDED bytes from a DATA payload, failing closed to "" if empty or over-padded.
[[nodiscard]] std::string strip_data(int64_t flags, std::string payload) {
  if ((flags & int64_t{8}) == int64_t{0}) {
    return payload;
  } else {
    const auto n = al_len(payload);
    if (n <= int64_t{0}) {
      return "";
    } else {
      const auto end = al_fx_sub(n, al_at_c<0>(payload));
      if (end <= int64_t{1}) {
        return "";
      } else {
        return al_sub(payload, int64_t{1}, end);
      }
    }
  }
}

/// Sum of fragment lengths.
[[nodiscard]] int64_t chunks_len(std::vector<std::string> xs, int64_t acc) {
  if (al_list_empty(xs)) {
    return acc;
  } else {
    return chunks_len(al_tail(xs), al_fx_add(acc, al_len(al_head(xs))));
  }
}

/// Split an HPACK block into HEADERS + CONTINUATION frames no larger than max-frame (clamped >= 1 to guarantee progress).
[[nodiscard]] std::string header_frames(int64_t sid, std::string block, int64_t off, int64_t max_frame, bool es, bool first, std::vector<std::string> acc) {
  const auto n = al_len(block);
  const auto pos = [&]() -> AlVal {
    if (off < int64_t{0}) {
      return int64_t{0};
    } else if (off > n) {
      return n;
    } else {
      return off;
    }
  }();
  const auto mf = ((max_frame < int64_t{1}) ? int64_t{16384} : max_frame);
  const auto take = imin(al_fx_sub(n, pos), mf);
  const auto last = (al_fx_add(pos, take) >= n);
  const auto flags = (((first && es) ? int64_t{1} : int64_t{0}) | (al_truthy(last) ? int64_t{4} : int64_t{0}));
  const auto frame = h2::acr_h2_encode_frame(
    (first ? int64_t{1} : int64_t{9}),
    flags,
    sid,
    al_sub(block, pos, al_fx_add(pos, take))
  );
  const auto acc1 = al_cons(frame, acc);
  if (al_truthy(last)) {
    return al_bytes_concat(al_reverse(acc1));
  } else {
    return header_frames(sid, block, al_fx_add(pos, take), mf, es, false, acc1);
  }
}

/// Trailer pairs carrying grpc-status, an optional percent-encoded grpc-message, and validated custom
/// metadata (the same rules as client metadata).
[[nodiscard]] std::vector<std::pair<std::string, std::string>> status_pairs(int64_t status, std::string message, std::unordered_map<std::string, std::string> md) {
  const auto base = [&]() -> AlVal {
    if (al_len(message) == int64_t{0}) {
      return al_list(al_cons("grpc-status", al_str(status)));
    } else {
      return al_list(
        al_cons("grpc-status", al_str(status)),
        al_cons("grpc-message", grpc_pct_encode(message))
      );
    }
  }();
  return al_append(base, md_to_wire(md, al_map_keys(md), {}));
}

/// Initial response header pairs for a gRPC response.
[[nodiscard]] std::vector<std::pair<std::string, std::string>> resp_pairs() {
  return std::vector<std::pair<std::string, std::string>>{
    al_cons(":status", "200"),
    al_cons("content-type", "application/grpc"),
    al_cons("grpc-accept-encoding", "identity"),
  };
}

/// Request headers for a call: gRPC content-type, te: trailers, optional grpc-timeout, user agent,
/// and validated custom metadata.
[[nodiscard]] std::unordered_map<std::string, std::string> call_headers(std::unordered_map<std::string, std::string> md, int64_t timeout_ms) {
  const auto base = AlMap{
    {"content-type", "application/grpc"},
    {"te", "trailers"},
    {"user-agent", "alien-grpc/1.0"},
  };
  const auto b1 = al_if((timeout_ms > int64_t{0}), [&]() { return al_put(base, "grpc-timeout", grpc_format_timeout(timeout_ms)); }, [&]() { return base; });
  return pairs_to_map(md_to_wire(md, al_map_keys(md), {}), b1);
}

/// Parse a grpc-status value: a decimal code, or -1 when malformed.
[[nodiscard]] int64_t parse_status(std::string s) {
  if ((al_len(s) == int64_t{0}) || (al_len(s) > int64_t{2})) {
    return int64_t{-1};
  } else {
    const auto v = parse_digits(s, int64_t{0}, al_len(s), int64_t{0});
    if (v > int64_t{16}) {
      return int64_t{-1};
    } else {
      return v;
    }
  }
}

/// Check every byte of a request :path from i (visible non-space ASCII only, preventing header injection).
// local
[[nodiscard]] bool path_ok_loop(std::string s, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto c = al_at(s, i);
    return ((c >= int64_t{33}) && (c <= int64_t{126}));
  }())) {
    return path_ok_loop(s, al_fx_add(i, int64_t{1}), n);
  } else {
    return false;
  }
}

/// True for a non-empty HTTP/2 :path beginning with '/' and holding only visible ASCII bytes.
[[nodiscard]] bool grpc_path_ok(std::string path) {
  return ((al_len(path) > int64_t{0}) &&
    (al_at_c<0>(path) == int64_t{47}) &&
    path_ok_loop(path, int64_t{0}, al_len(path)));
}

/// Return t iff SETTINGS payload p[off..n) contains any SETTINGS_INITIAL_WINDOW_SIZE (id 4) entry.
[[nodiscard]] bool grpc_settings_has_iws_p(std::string p, int64_t off, int64_t n) {
  if (off >= n) {
    return false;
  } else if (rd_u16(p, off) == int64_t{4}) {
    return true;
  } else {
    return grpc_settings_has_iws_p(p, al_fx_add(off, int64_t{6}), n);
  }
}

/// Single-pass RFC 9113 Section 6.5.2/6.5.3 SETTINGS validator checking in-order window overflow
/// against max-win and tracking min HEADER_TABLE_SIZE so callers adjust streams and HPACK once.
// local
[[nodiscard]] GrpcSettings parse_settings_go(std::string p, int64_t off, int64_t n, int64_t old_iw, int64_t max_win, bool from_server, bool has_ht, int64_t ht, int64_t min_ht, int64_t iw, int64_t mf, int64_t ms) {
  if (off >= n) {
    return make_grpcsettings(int64_t{0}, has_ht, ht, min_ht, iw, mf, ms);
  } else {
    const auto id = rd_u16(p, off);
    const auto v = rd_u32(p, al_fx_add(off, int64_t{2}));
    const auto next = al_fx_add(off, int64_t{6});
    if (id == int64_t{1}) {
      return parse_settings_go(
        p,
        next,
        n,
        old_iw,
        max_win,
        from_server,
        true,
        v,
        al_if(has_ht, [&]() { return imin(min_ht, v); }, [&]() { return v; }),
        iw,
        mf,
        ms
      );
    } else if (id == int64_t{2}) {
      if (al_truthy((from_server ? (!(v == int64_t{0})) : (v > int64_t{1})))) {
        return make_grpcsettings(int64_t{1}, nullptr, int64_t{0}, int64_t{0}, iw, mf, ms);
      } else {
        return parse_settings_go(
          p,
          next,
          n,
          old_iw,
          max_win,
          from_server,
          has_ht,
          ht,
          min_ht,
          iw,
          mf,
          ms
        );
      }
    } else if (id == int64_t{3}) {
      return parse_settings_go(
        p,
        next,
        n,
        old_iw,
        max_win,
        from_server,
        has_ht,
        ht,
        min_ht,
        iw,
        mf,
        v
      );
    } else if (id == int64_t{4}) {
      if ((v > int64_t{2147483647}) ||
        (al_fx_add(max_win, al_fx_sub(v, old_iw)) > int64_t{2147483647})) {
        return make_grpcsettings(int64_t{3}, nullptr, int64_t{0}, int64_t{0}, iw, mf, ms);
      } else {
        return parse_settings_go(
          p,
          next,
          n,
          old_iw,
          max_win,
          from_server,
          has_ht,
          ht,
          min_ht,
          v,
          mf,
          ms
        );
      }
    } else if (id == int64_t{5}) {
      if ((v < int64_t{16384}) || (v > int64_t{16777215})) {
        return make_grpcsettings(int64_t{1}, nullptr, int64_t{0}, int64_t{0}, iw, mf, ms);
      } else {
        return parse_settings_go(
          p,
          next,
          n,
          old_iw,
          max_win,
          from_server,
          has_ht,
          ht,
          min_ht,
          iw,
          v,
          ms
        );
      }
    } else {
      return parse_settings_go(
        p,
        next,
        n,
        old_iw,
        max_win,
        from_server,
        has_ht,
        ht,
        min_ht,
        iw,
        mf,
        ms
      );
    }
  }
}

/// Validate SETTINGS payload p in O(K), checking intermediate INITIAL_WINDOW_SIZE overflow against max-win.
[[nodiscard]] GrpcSettings grpc_parse_settings(std::string p, int64_t old_iw, int64_t max_win, int64_t old_mf, int64_t old_ms, bool from_server) {
  return parse_settings_go(
    p,
    int64_t{0},
    al_len(p),
    old_iw,
    max_win,
    from_server,
    false,
    int64_t{0},
    int64_t{0},
    old_iw,
    old_mf,
    old_ms
  );
}

}  // namespace acr_grpc_codec

