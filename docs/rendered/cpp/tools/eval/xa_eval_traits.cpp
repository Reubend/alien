// [Alien pure view (cpp) | 237 fns, 0 structs | 0 effectful]
// effects: pmap=1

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
inline int64_t al_string_find(const std::string& s, const std::string& pat, int64_t start) {
  if (start < 0 || static_cast<std::size_t>(start) > s.size()) return -1;
  const auto pos = s.find(pat, static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}
inline std::string al_bytes_byte(int64_t b) { return std::string(1, static_cast<char>(b & 255)); }

[[nodiscard]] bool xae_trait_tup_chk(auto x, int64_t i, auto ds, auto names, auto trss, std::string tr, std::string key, auto smap);
[[nodiscard]] bool xae_trait_par_chk(std::string tr, std::string key, auto v, auto smap);
[[nodiscard]] AlVal xae_trait_supers_of(std::string tr, auto smap);
[[nodiscard]] bool xae_trait_super_par_chk(auto sups, auto v, auto smap);
[[nodiscard]] AlVal xae_list_head(auto xs, int64_t n);
[[nodiscard]] bool xae_eff_member_p(std::string e, auto xs);
[[nodiscard]] AlVal xae_eff_drop_pure(auto xs, auto acc);
[[nodiscard]] bool xae_ty_flows_p(auto src, auto dst, auto smap);
[[nodiscard]] AlVal xae_syms_of(auto xs, auto acc);
[[nodiscard]] AlVal xae_evar_walk(auto ty, int64_t pol, auto effps, std::string self, auto smap, auto acc);
[[nodiscard]] AlVal xae_evar_effps(auto tparams, auto acc);
[[nodiscard]] AlVal xae_evar_expand(auto ts, auto smap, auto tpset, auto acc);
[[nodiscard]] bool xae_type_list_has_unique_p(auto xs, bool eff_ok);
[[nodiscard]] bool xae_trait_chk_unique(auto params, auto ret, std::string mlow, std::string tname);
[[nodiscard]] bool xae_impl_def_head_p(auto hd);
[[nodiscard]] AlVal xae_type_unstruct_list(auto xs, auto acc);
[[nodiscard]] bool xae_params_bind_result_p(auto ps);
[[nodiscard]] AlVal xae_t12_sig_pred(auto rawret, auto smap, auto tpset);
[[nodiscard]] AlVal xae_trait_capture_hit(auto cs, auto tset, auto iset, auto smap, bool refs);
[[nodiscard]] AlVal xae_trait_capture_key(auto ks, auto tset, auto iset);
[[nodiscard]] bool xae_t15_entail_tuple_p(std::string tr, auto req, auto tpset, auto cns, auto smap, int64_t depth);
[[nodiscard]] AlVal xae_impl_chk_complete(auto ms, auto tbl, std::string tname, std::string ty);
[[nodiscard]] bool xae_impl_par_form_p(auto args);
[[nodiscard]] bool xae_impl_plain_hdr_p(auto h, auto smap);
[[nodiscard]] AlVal xae_impl_first_unknown_trait(auto trs, auto smap);
[[nodiscard]] AlVal xae_eval_impl_par(auto args, auto genv);
[[nodiscard]] bool xae_tcon_val_traits_chk(auto v, auto traits, std::string tp, auto smap);
[[nodiscard]] AlVal xae_tcon_traits_of(auto cs, std::string tp);
[[nodiscard]] AlVal xae_tcall_walk_one(auto f, auto pmap, auto smap);
[[nodiscard]] AlVal xae_tcall_chk_body(auto body, auto params, auto tpset, auto cs, auto smap);
[[nodiscard]] std::string xae_xat_impl_name(std::string tr, std::string ty, std::string m);
[[nodiscard]] AlVal xae_xat_comp_prim(std::string comp, auto cands);
[[nodiscard]] AlVal xae_xat_comp_decl(std::string comp, auto ks);
[[nodiscard]] AlVal xae_xat_heads_l(auto fs, auto acc);
[[nodiscard]] std::string xae_xat_decl_tyname(auto texpr, auto tpset, auto smap);
[[nodiscard]] AlVal xae_xat_shadow_params(auto ps, auto sh, auto tpset, auto smap);
[[nodiscard]] std::string xae_xat_arg_key(std::string tr, std::string ty, auto smap);
[[nodiscard]] std::string xae_xat_audit_form(auto f, auto sh, auto smap, bool chk_impls);
[[nodiscard]] std::string xae_xat_audit_seq(auto fs, auto sh, auto smap, bool chk_impls);
[[nodiscard]] AlVal xae_xat_audit_def_parts(auto body, auto reqs, auto ens, auto decs, auto sh, std::string rty, auto smap, bool chk_impls);

/// Registry key of a declared trait record inside the struct/type metadata map.
[[nodiscard]] AlSym xae_trait_key(std::string nm) {
  return al_sym(al_cat("__trait:", nm));
}

/// Registry key mapping one trait method name back to the trait that declares it.
[[nodiscard]] AlSym xae_trait_m_key(std::string nm) {
  return al_sym(al_cat("__trait_m:", nm));
}

/// Registry key of the method table of one (trait, concrete type) impl.
[[nodiscard]] AlSym xae_impl_key(std::string tr, std::string ty) {
  return al_sym(al_cat("__impl:", tr, ":", ty));
}

/// Reads a registered trait record #(name tparam methods), or nil when no trait owns the name.
[[nodiscard]] AlVal xae_lookup_trait(std::string nm, auto smap) {
  return al_get(smap, xae_trait_key(nm));
}

/// Reads the trait that declares a method name, or nil when the symbol is not a trait method.
[[nodiscard]] AlVal xae_trait_of_method(std::string nm, auto smap) {
  return al_get(smap, xae_trait_m_key(nm));
}

/// Global binding symbol holding one impl method's closure. The `__xae_b_` prefix is rejected in user source, so
/// the binding is unforgeable, and keeping the closure in the binding map (not in the type registry) leaves the
/// registry pure data that can cross an OS-thread actor snapshot.
[[nodiscard]] AlSym xae_impl_fn_sym(std::string tr, std::string ty, std::string m) {
  return al_sym(al_cat("__xae_b_impl:", tr, ":", ty, ":", m));
}

/// Reads the method-name set of one impl, or nil when the type does not implement the trait.
[[nodiscard]] AlVal xae_lookup_impl(std::string tr, std::string ty, auto smap) {
  return al_get(smap, xae_impl_key(tr, ty));
}

/// Finds one method record #(name params ret eff self-idx arity) of a trait by lowercase method name.
[[nodiscard]] AlVal xae_trait_method_rec(auto ms, std::string nm) {
  if (!al_is_pair(ms)) {
    return nullptr;
  } else if (al_equal(al_at_c<0>(al_head(ms)), nm)) {
    return al_head(ms);
  } else if (al_equal(xae_base_name(al_at_c<0>(al_head(ms))), xae_base_name(nm))) {
    return al_head(ms);
  } else {
    return xae_trait_method_rec(al_tail(ms), nm);
  }
}

/// Impl targets are the five primitive type names, the Wave-T11 numeric types int and num, and any struct or data
/// type already declared.
[[nodiscard]] bool xae_impl_target_ok_p(std::string ty, auto smap) {
  return (al_equal(ty, "i64") ||
    al_equal(ty, "f64") ||
    al_equal(ty, "str") ||
    al_equal(ty, "sym") ||
    al_equal(ty, "bool") ||
    al_equal(ty, "int") ||
    al_equal(ty, "num") ||
    (!(al_is_null(al_get(smap, al_sym(al_cat("__stype:", ty)))))) ||
    (!(al_is_null(al_get(smap, al_sym(al_cat("__dtype:", ty)))))));
}

/// Maps a struct tag symbol or ADT variant tag integer back to the declared type name used for impl lookup.
[[nodiscard]] std::string xae_trait_tag_tyname(auto tg, auto smap) {
  if (al_is_sym(tg)) {
    const auto s = al_string_downcase(al_str(tg));
    if ((al_len(s) > int64_t{9}) && al_equal(al_sub(s, int64_t{0}, int64_t{9}), "__struct_")) {
      return al_sub(s, int64_t{9}, al_len(s));
    } else {
      return "vec";
    }
  } else if (al_is_int(tg) && (!al_is_f64(tg)) && al_truthy(xae_fix61p(tg)) && (tg >= int64_t{1000})) {
    const auto base = (tg - al_mod((tg - int64_t{1000}), int64_t{64}));
    const auto nm = al_get(smap, al_sym(al_cat("__data_base:", al_str(base))));
    if (al_is_str(nm)) {
      return nm;
    } else {
      return "vec";
    }
  } else {
    return "vec";
  }
}

/// Concrete type name a value dispatches on: the five primitives plus the declared struct/data type of a tagged
/// instance (a BigInt names int). t and nil dispatch as bool (never as sym), matching the typechecker's view of
/// boolean literals. A persistent vector names pvec, never vec, since the compiler types it `(pvec T)`.
[[nodiscard]] std::string xae_trait_val_tyname(auto v, auto smap) {
  if (al_is_null(v)) {
    return "bool";
  } else if (al_eq(v, true)) {
    return "bool";
  } else if (al_is_f64(v)) {
    return "f64";
  } else if (al_is_int(v)) {
    if (al_truthy(xae_fix61p(v))) {
      return "i64";
    } else {
      return "int";
    }
  } else if (al_is_str(v)) {
    return "str";
  } else if (al_is_sym(v)) {
    return "sym";
  } else if (al_truthy(xae_raw_struct_p(v))) {
    const auto iv = xae_raw_struct_inner(v);
    if (al_len(iv) >= int64_t{1}) {
      return xae_trait_tag_tyname(al_at_c<0>(iv), smap);
    } else {
      return xae_type_name(v);
    }
  } else if (al_truthy(xae_plain_vec_p(v)) && al_truthy(al_is_vec(v))) {
    return "pvec";
  } else if (al_truthy(xae_plain_vec_p(v))) {
    if (al_len(v) >= int64_t{1}) {
      return xae_trait_tag_tyname(al_at_c<0>(v), smap);
    } else {
      return xae_type_name(v);
    }
  } else {
    return xae_type_name(v);
  }
}

/// Wave-T11 most-specific-impl rule. A value may dispatch to several impl keys; the candidates are listed most
/// specific first and the first registered impl wins: an exact i64 or f64 impl beats int, int beats num (a BigInt
/// starts at int and falls back to an i64 impl last, whose parameter guard then reports the i64 overflow as before),
/// nil is a bool before it is the empty list, and a cons is a list (only when it is a proper list, see
/// xae-trait-cand-ok-p) before it is a pair. A persistent vector is only a pvec: as in compiled code, an impl over
/// `(vec a)` never answers it.
[[nodiscard]] AlVal xae_trait_val_cands(auto v, auto smap) {
  if (al_is_null(v)) {
    return al_list("bool", "list");
  } else if (al_eq(v, true)) {
    return al_list("bool");
  } else if (al_is_f64(v)) {
    return al_list("f64", "num");
  } else if (al_is_int(v)) {
    if (al_truthy(xae_fix61p(v))) {
      return al_list("i64", "int", "num");
    } else {
      return al_list("int", "num", "i64");
    }
  } else if (al_is_str(v)) {
    return al_list("str");
  } else if (al_is_sym(v)) {
    return al_list("sym");
  } else if (al_is_pair(v)) {
    return al_list("list", "pair");
  } else {
    return al_list(xae_trait_val_tyname(v, smap));
  }
}

/// Whether candidate key `c` really applies to the value: the list key takes nil and a cons whose cdr is nil or another
/// cons (one step, O(1), the same shallow view the `list` parameter guard takes), so a dotted `(cons 1 2)` is a pair.
[[nodiscard]] bool xae_trait_cand_ok_p(std::string c, auto v) {
  return ((!(al_equal(c, "list"))) ||
    (!al_is_pair(v)) ||
    al_is_null(al_tail(v)) ||
    al_is_pair(al_tail(v)));
}

/// First candidate key with a registered impl of the trait that applies to the runtime value, or nil.
[[nodiscard]] AlVal xae_trait_pick_impl_val(std::string tr, auto cands, auto v, auto smap) {
  if (!al_is_pair(cands)) {
    return nullptr;
  } else if ((!(al_is_null(xae_lookup_impl(tr, al_head(cands), smap)))) &&
    xae_trait_cand_ok_p(al_head(cands), v)) {
    return al_head(cands);
  } else {
    return xae_trait_pick_impl_val(tr, al_tail(cands), v, smap);
  }
}

/// Static mirror of xae-trait-val-cands: the impl keys a value statically typed `ty` may select, most specific first.
[[nodiscard]] AlVal xae_trait_name_cands(std::string ty) {
  if (al_equal(ty, "i64")) {
    return al_list("i64", "int", "num");
  } else if (al_equal(ty, "int")) {
    return al_list("int", "num");
  } else if (al_equal(ty, "f64")) {
    return al_list("f64", "num");
  } else {
    return al_list(ty);
  }
}

/// First candidate key holding a registered impl of the trait, or nil when none does.
[[nodiscard]] AlVal xae_trait_pick_impl(std::string tr, auto cands, auto smap) {
  if (!al_is_pair(cands)) {
    return nullptr;
  } else if (!(al_is_null(xae_lookup_impl(tr, al_head(cands), smap)))) {
    return al_head(cands);
  } else {
    return xae_trait_pick_impl(tr, al_tail(cands), smap);
  }
}

/// Impl key a statically typed value selects for a trait under the most-specific rule, or nil.
[[nodiscard]] AlVal xae_trait_resolve_name(std::string tr, std::string ty, auto smap) {
  return xae_trait_pick_impl(tr, xae_trait_name_cands(ty), smap);
}

/// Impl key a runtime value selects for a trait under the most-specific rule, or nil.
[[nodiscard]] AlVal xae_trait_resolve_val(std::string tr, auto v, auto smap) {
  return xae_trait_pick_impl_val(tr, xae_trait_val_cands(v, smap), v, smap);
}

/// Static numeric subtype order of type names (i64 <: int <: num, f64 <: num); any other name is only itself.
[[nodiscard]] bool xae_tyname_sub_p(std::string a, std::string b) {
  return (al_equal(a, b) ||
    (al_equal(b, "int") && al_equal(a, "i64")) ||
    (al_equal(b, "num") && (al_equal(a, "i64") || al_equal(a, "int") || al_equal(a, "f64"))));
}

/// Least upper bound of two type names in that order, or "" when they do not join (i64 and f64 stay a conflict).
[[nodiscard]] std::string xae_tyname_join(std::string a, std::string b) {
  if (xae_tyname_sub_p(a, b)) {
    return b;
  } else if (xae_tyname_sub_p(b, a)) {
    return a;
  } else {
    return "";
  }
}

/// Whether a runtime value may stand where a trait signature demands type key `want`. An i64 slot takes any exact
/// integer so the impl's own parameter guard still reports a BigInt with the i64 overflow message.
[[nodiscard]] bool xae_trait_val_fits_p(auto v, std::string want, auto smap) {
  return ((xae_eff_member_p(want, xae_trait_val_cands(v, smap)) && xae_trait_cand_ok_p(want, v)) ||
    (al_equal(want, "i64") && al_is_int(v)));
}

/// Impl key of one argument for a trait: the impl it selects, else its own runtime type name.
[[nodiscard]] std::string xae_trait_arg_key(std::string tr, auto v, auto smap) {
  const auto k = xae_trait_resolve_val(tr, v, smap);
  if (al_is_null(k)) {
    return xae_trait_val_tyname(v, smap);
  } else {
    return k;
  }
}

/// Joins the impl keys of every argument a trait method declares with the trait's type variable, or "" on conflict.
[[nodiscard]] std::string xae_trait_join_keys(auto ps, auto args, std::string tp, std::string tr, auto smap, std::string acc) {
  if ((!al_is_pair(ps)) || (!al_is_pair(args))) {
    return acc;
  } else {
    const auto p = al_head(ps);
    if (al_is_pair(p) &&
      al_is_pair(al_tail(p)) &&
      al_is_sym(al_head(al_tail(p))) &&
      (!al_is_null(al_head(al_tail(p)))) &&
      al_equal(al_string_downcase(al_str(al_head(al_tail(p)))), tp)) {
      const auto k = xae_trait_arg_key(tr, al_head(args), smap);
      const auto j = al_if(al_equal(acc, ""), [&]() { return k; }, [&]() { return xae_tyname_join(acc, k); });
      if (al_equal(j, "")) {
        return "";
      } else {
        return xae_trait_join_keys(al_tail(ps), al_tail(args), tp, tr, smap, j);
      }
    } else {
      return xae_trait_join_keys(al_tail(ps), al_tail(args), tp, tr, smap, acc);
    }
  }
}

/// Wave-T11 order-independent dispatch: the impl is chosen from every argument declared with the trait's type
/// variable, joining their keys with the most-specific join of xae-tcon-bind-loop (fixnum with BigInt selects int,
/// an int or i64 with an f64 under a num impl selects num). When the keys do not join (or the join has no impl) the
/// self argument decides, and the argument checks then report the mismatch. Returns nil when no impl applies.
/// Fast trait dispatch helper reusing pre-fetched `trec` to avoid duplicate trait registry lookups and symbol interning.
[[nodiscard]] AlVal xae_trait_disp_key_trec(auto trec, std::string tr, std::string m, int64_t self, auto arg_vals, auto smap) {
  const auto rec = al_if(al_is_null(trec), [&]() { return nullptr; }, [&]() { return xae_trait_method_rec(al_at_c<2>(trec), m); });
  const auto j = al_if(al_is_null(rec), [&]() { return ""; }, [&]() { return xae_trait_join_keys(al_at_c<1>(rec), arg_vals, al_at_c<1>(trec), tr, smap, ""); });
  if ((!(al_equal(j, ""))) && (!(al_is_null(xae_lookup_impl(tr, j, smap))))) {
    return j;
  } else {
    return xae_trait_resolve_val(tr, al_nth(self, arg_vals), smap);
  }
}

/// Resolves the concrete impl type name for a trait method call via `xae-lookup-trait` and `xae-trait-disp-key-trec`.
[[nodiscard]] AlVal xae_trait_disp_key(std::string tr, std::string m, int64_t self, auto arg_vals, auto smap) {
  return xae_trait_disp_key_trec(xae_lookup_trait(tr, smap), tr, m, self, arg_vals, smap);
}

/// Registry key of a parameterized impl's element constraints #(kind position-names position-traits).
[[nodiscard]] AlSym xae_impl_par_key(std::string tr, std::string ty) {
  return al_sym(al_cat("__impl_par:", tr, ":", ty));
}

/// Rejects a value at one parameterized-impl position whose type lacks an impl of a constraint trait, then checks the
/// selected impl's own element constraints, so `(list (list Point))` is validated down its head elements.
[[nodiscard]] bool xae_trait_sat_chk(auto v, std::string tpn, auto traits, std::string tr, std::string key, auto smap) {
  if (!al_is_pair(traits)) {
    return true;
  } else {
    const auto k = xae_trait_resolve_val(al_head(traits), v, smap);
    if (al_is_null(k)) {
      return al_truthy(xae_raise(al_cat("Type error: type ", xae_trait_val_tyname(v, smap), " does not implement trait ", al_head(traits), " (required by type parameter ", tpn, " of impl ", tr, " for ", key, ")")));
    } else {
      (void)(xae_trait_par_chk(al_head(traits), k, v, smap));
      return xae_trait_sat_chk(v, tpn, al_tail(traits), tr, key, smap);
    }
  }
}

/// First value of a host map or wrapped nan-map (enumerating its keys), or the unbound sentinel when it is empty.
[[nodiscard]] AlVal xae_map_first_val(auto m) {
  const auto ks = al_map_keys(al_if(al_truthy(xae_nan_map_p(m)), [&]() { return xae_nan_map_base(m); }, [&]() { return m; }));
  if (al_is_pair(ks)) {
    return al_get(al_if(al_truthy(xae_nan_map_p(m)), [&]() { return xae_nan_map_base(m); }, [&]() { return m; }), al_head(ks));
  } else if (al_truthy(xae_nan_map_p(m)) && al_is_pair(xae_nan_map_entries(m))) {
    return al_tail(al_head(xae_nan_map_entries(m)));
  } else {
    return xae_unbound_sentinel;
  }
}

/// Head element a container-shaped slot is probed through (list car, vec/pvec slot 0, first map value), or the unbound
/// sentinel for an empty or mis-shaped container.
[[nodiscard]] AlVal xae_trait_desc_head(AlSym kind, auto x) {
  if (al_eq(kind, al_sym("list"))) {
    if (al_is_pair(x)) {
      return al_head(x);
    } else {
      return xae_unbound_sentinel;
    }
  } else if (al_eq(kind, al_sym("map"))) {
    if (al_truthy(xae_mapp(x))) {
      return xae_map_first_val(x);
    } else {
      return xae_unbound_sentinel;
    }
  } else if (al_truthy(al_is_vec(x))) {
    return al_vec_get_or(x, int64_t{0}, xae_unbound_sentinel);
  } else if (al_truthy(xae_plain_vec_p(x)) && (al_len(x) > int64_t{0})) {
    return al_at_c<0>(x);
  } else {
    return xae_unbound_sentinel;
  }
}

/// Checks one slot value against its descriptor (see xae-gslot-desc). Directly typed positions (a bare parameter,
/// `(? u)`, the car and cdr of `(pair ...)`, tuple slots) are checked in full; a list/vec/pvec/map-valued position
/// probes only its head element (O(1) in its length); a later element is checked when dispatch reaches it.
[[nodiscard]] bool xae_trait_desc_chk(auto x, auto d, auto names, auto trss, std::string tr, std::string key, auto smap) {
  if (al_is_int(d) && (d >= int64_t{0})) {
    return xae_trait_sat_chk(x, al_nth(d, names), al_nth(d, trss), tr, key, smap);
  } else if (!al_is_pair(d)) {
    return true;
  } else if (al_eq(al_head(d), al_sym("opt"))) {
    if (al_is_null(x)) {
      return true;
    } else {
      return xae_trait_desc_chk(x, al_tail(d), names, trss, tr, key, smap);
    }
  } else if (al_eq(al_head(d), al_sym("pair"))) {
    if (al_is_pair(x)) {
      return (xae_trait_desc_chk(al_head(x), al_head(al_tail(d)), names, trss, tr, key, smap) &&
        xae_trait_desc_chk(al_tail(x), al_tail(al_tail(d)), names, trss, tr, key, smap));
    } else {
      return true;
    }
  } else if (al_eq(al_head(d), al_sym("tup"))) {
    if (al_truthy(xae_plain_vec_p(x))) {
      return xae_trait_tup_chk(x, int64_t{0}, al_tail(d), names, trss, tr, key, smap);
    } else {
      return true;
    }
  } else {
    const auto h = xae_trait_desc_head(al_head(d), x);
    if (al_eq(h, xae_unbound_sentinel)) {
      return true;
    } else {
      return xae_trait_desc_chk(h, al_tail(d), names, trss, tr, key, smap);
    }
  }
}

/// Checks the slots of a tuple value against per-position descriptors.
[[nodiscard]] bool xae_trait_tup_chk(auto x, int64_t i, auto ds, auto names, auto trss, std::string tr, std::string key, auto smap) {
  if ((!al_is_pair(ds)) || (i >= al_len(x))) {
    return true;
  } else {
    return (xae_trait_desc_chk(al_at(x, i), al_head(ds), names, trss, tr, key, smap) &&
      xae_trait_tup_chk(x, al_fx_add(i, int64_t{1}), al_tail(ds), names, trss, tr, key, smap));
  }
}

/// Checks the field slots of a generic struct/ADT instance from slot i against their descriptors.
[[nodiscard]] bool xae_trait_slots_chk(auto v, auto descs, int64_t i, auto names, auto trss, std::string tr, std::string key, auto smap) {
  if ((!al_is_pair(descs)) || (i >= al_len(v))) {
    return true;
  } else {
    return (xae_trait_desc_chk(al_at(v, i), al_head(descs), names, trss, tr, key, smap) &&
      xae_trait_slots_chk(
        v,
        al_tail(descs),
        al_fx_add(i, int64_t{1}),
        names,
        trss,
        tr,
        key,
        smap
      ));
  }
}

/// Element-constraint check of a generic struct or ADT value through its `__gslots:` descriptors.
[[nodiscard]] bool xae_trait_user_par_chk(auto v, std::string key, auto names, auto trss, std::string tr, auto smap) {
  const auto gs = al_get(smap, al_sym(al_cat("__gslots:", key)));
  if (al_is_null(gs) || (!al_truthy(xae_plain_vec_p(v))) || (al_len(v) < int64_t{1})) {
    return true;
  } else if (al_eq(al_at_c<0>(gs), al_sym("struct"))) {
    return xae_trait_slots_chk(v, al_at_c<1>(gs), int64_t{1}, names, trss, tr, key, smap);
  } else {
    const auto tg = al_at_c<0>(v);
    const auto dt = al_get(smap, al_sym(al_cat("__dtype:", key)));
    if (al_is_int(tg) &&
      (!al_is_f64(tg)) &&
      al_is_pair(dt) &&
      (tg >= al_head(dt)) &&
      (tg < (al_head(dt) + al_tail(dt)))) {
      return xae_trait_slots_chk(
        v,
        al_nth((tg - al_head(dt)), al_at_c<1>(gs)),
        int64_t{1},
        names,
        trss,
        tr,
        key,
        smap
      );
    } else {
      return true;
    }
  }
}

/// Validates, for one value a trait dispatches through impl `key`, the element constraints of that impl and of the
/// impls the trait's supertraits select for the same value (so a `(Ord (list e))` call also meets the constraints of
/// the `(Eq (list e))` impl its supertrait needs). Wave-T11 rule: each dispatch to a parameterized impl checks the
/// values in directly typed positions in full and only the first element of each list, vector, pvec or map-valued
/// position (recursively through nested parameterized impls), so the check is O(1) in container length; any later
/// element of the wrong type is rejected when a trait method is dispatched on it. An empty container is vacuously valid.
[[nodiscard]] bool xae_trait_par_chk(std::string tr, std::string key, auto v, auto smap) {
  const auto par = al_get(smap, xae_impl_par_key(tr, key));
  if (al_is_null(par)) {
    (void)(true);
  } else {
    const auto kind = al_at_c<0>(par);
    const auto names = al_at_c<1>(par);
    const auto trss = al_at_c<2>(par);
    if (al_equal(kind, "list")) {
      (void)(xae_trait_desc_chk(v, al_cons(al_sym("list"), int64_t{0}), names, trss, tr, key, smap));
    } else if (al_equal(kind, "vec") || al_equal(kind, "pvec")) {
      (void)(xae_trait_desc_chk(v, al_cons(al_sym("vec"), int64_t{0}), names, trss, tr, key, smap));
    } else if (al_equal(kind, "?")) {
      (void)(xae_trait_desc_chk(v, al_cons(al_sym("opt"), int64_t{0}), names, trss, tr, key, smap));
    } else if (al_equal(kind, "pair")) {
      (void)(xae_trait_desc_chk(
        v,
        al_cons(al_sym("pair"), al_cons(int64_t{0}, int64_t{1})),
        names,
        trss,
        tr,
        key,
        smap
      ));
    } else {
      (void)(xae_trait_user_par_chk(v, key, names, trss, tr, smap));
    }
  }
  return xae_trait_super_par_chk(xae_trait_supers_of(tr, smap), v, smap);
}

/// Direct supertraits of a declared trait (nil for an unknown one).
[[nodiscard]] AlVal xae_trait_supers_of(std::string tr, auto smap) {
  const auto trec = xae_lookup_trait(tr, smap);
  if (al_is_vec(trec) && (al_len(trec) >= int64_t{4})) {
    return al_at_c<3>(trec);
  } else {
    return nullptr;
  }
}

/// Runs the element-constraint check of the impl each supertrait selects for the value (a missing supertrait impl is
/// reported by the end-of-program supertrait audit instead).
[[nodiscard]] bool xae_trait_super_par_chk(auto sups, auto v, auto smap) {
  if (!al_is_pair(sups)) {
    return true;
  } else {
    const auto k = xae_trait_resolve_val(al_head(sups), v, smap);
    if (al_is_null(k)) {
      (void)(true);
    } else {
      (void)(xae_trait_par_chk(al_head(sups), k, v, smap));
    }
    return xae_trait_super_par_chk(al_tail(sups), v, smap);
  }
}

/// Concrete type one trait method parameter demands at a dispatched call, or "" when the evaluator cannot compare
/// it against a runtime value: the trait's own type parameter resolves to the impl target, a bare primitive or
/// declared struct/data name stands for itself, and anything else (container, fn type, alias) is left to the
/// ordinary parameter guard.
[[nodiscard]] std::string xae_trait_param_want(auto pty, std::string tp, std::string ty, auto smap) {
  if ((!al_is_sym(pty)) || al_is_null(pty)) {
    return "";
  } else {
    const auto nm = al_string_downcase(al_str(pty));
    if (al_equal(nm, tp)) {
      return ty;
    } else if (!(al_is_null(xae_lookup_alias(nm, smap)))) {
      return "";
    } else if (xae_impl_target_ok_p(nm, smap)) {
      return nm;
    } else {
      return "";
    }
  }
}

/// Rejects an argument whose runtime type cannot stand where the trait signature demands at a dispatched call: one
/// argument picks the impl, every comparable parameter must then fit the instantiated signature, and every
/// argument at the impl's own type is checked against a parameterized impl's element constraints.
[[nodiscard]] bool xae_trait_chk_arg_loop(auto ps, auto args, std::string tp, std::string ty, std::string tr, std::string m, int64_t i, auto smap) {
  if ((!al_is_pair(ps)) || (!al_is_pair(args))) {
    return true;
  } else {
    const auto p = al_head(ps);
    const auto v = al_head(args);
    const auto want = al_if((al_is_pair(p) && al_is_pair(al_tail(p))), [&]() { return xae_trait_param_want(al_head(al_tail(p)), tp, ty, smap); }, [&]() { return ""; });
    if (al_equal(want, "")) {
      return xae_trait_chk_arg_loop(
        al_tail(ps),
        al_tail(args),
        tp,
        ty,
        tr,
        m,
        al_fx_add(i, int64_t{1}),
        smap
      );
    } else if (!(xae_trait_val_fits_p(v, want, smap))) {
      return al_truthy(xae_raise(al_cat("Type error: argument ", al_str(i), " of trait method ", m, " expects ", want, " but got ", xae_trait_val_tyname(v, smap))));
    } else {
      if (al_equal(want, ty)) {
        (void)(xae_trait_par_chk(tr, ty, v, smap));
      } else {
        (void)(true);
      }
      return xae_trait_chk_arg_loop(
        al_tail(ps),
        al_tail(args),
        tp,
        ty,
        tr,
        m,
        al_fx_add(i, int64_t{1}),
        smap
      );
    }
  }
}

/// Gives a dispatched trait-method call the typechecker's argument-type diagnostic instead of the generic
/// parameter guard, so `alien-eval` rejects a mixed-type call with the same message the compiler emits.
/// Fast argument-type check reusing pre-fetched `trec` to skip redundant trait table interning.
[[nodiscard]] bool xae_trait_chk_arg_tys_trec(auto trec, std::string tr, std::string m, std::string ty, auto arg_vals, auto smap) {
  if (al_is_null(trec)) {
    return true;
  } else {
    const auto rec = xae_trait_method_rec(al_at_c<2>(trec), m);
    if (al_is_null(rec)) {
      return true;
    } else {
      return xae_trait_chk_arg_loop(
        al_at_c<1>(rec),
        arg_vals,
        al_at_c<1>(trec),
        ty,
        tr,
        m,
        int64_t{1},
        smap
      );
    }
  }
}

/// Checks dispatched trait-method arguments against the trait signature, delegating to `xae-trait-chk-arg-tys-trec`.
[[nodiscard]] bool xae_trait_chk_arg_tys(std::string tr, std::string m, std::string ty, auto arg_vals, auto smap) {
  return xae_trait_chk_arg_tys_trec(xae_lookup_trait(tr, smap), tr, m, ty, arg_vals, smap);
}

/// Wraps a trait method in a dispatcher descriptor closure with pre-interned trait registry key and method symbol.
[[nodiscard]] XaeCallable xae_make_trait_disp(std::string tr, std::string m, int64_t self, int64_t ar) {
  const auto desc = std::vector<AlVal>{
    al_sym("xae-trait-disp"),
    tr,
    m,
    self,
    ar,
    xae_trait_key(tr),
    al_sym(m),
  };
  return [=]() -> AlVal {
    return desc;
  };
}

/// Validates the `(Name a)` header of a trait declaration, returning (values lowercase-name tparam).
[[nodiscard]] std::tuple<AlVal, AlVal> xae_parse_trait_hdr(auto hdr, auto smap) {
  if ((!al_is_pair(hdr)) ||
    (!al_truthy(xae_proper_list_p(hdr))) ||
    (!al_is_sym(al_head(hdr))) ||
    al_is_null(al_head(hdr))) {
    return xae_raise("Trait error: expected (trait (Name a) (method ((x a) ...) -> T) ...)");
  } else {
    const auto raw = al_str(al_head(hdr));
    [[maybe_unused]] const auto _sp = xae_t15_chk_no_lead_space(raw);
    const auto low = al_string_downcase(raw);
    const auto one = ((xae_proper_list_len_loop(hdr, int64_t{0}) == int64_t{2}) &&
      al_is_sym(al_head(al_tail(hdr))) &&
      (!al_is_null(al_head(al_tail(hdr)))));
    const auto tplow = al_if(al_truthy(one), [&]() { return al_string_downcase(al_str(al_head(al_tail(hdr)))); }, [&]() { return ""; });
    if (!al_truthy(one)) {
      return xae_raise(al_cat("Trait error: trait ", low, " expects exactly 1 type parameter"));
    } else if (al_truthy(xae_sym_bang_p(al_head(al_tail(hdr))))) {
      return xae_raise(al_cat("Trait error: effect parameters are not supported in the header of trait ", low));
    } else if (al_truthy(xae_known_type_sym_p(al_head(al_tail(hdr))))) {
      return xae_raise(al_cat("Trait error: invalid type parameter ", tplow, " in trait ", low));
    } else if (al_truthy(xae_sym_bang_p(al_head(hdr))) ||
      al_truthy(xae_user_type_name_clash_p(al_sym(xae_base_name(low)))) ||
      al_truthy(xae_t15_kw_sym_p(xae_base_name(low))) ||
      (!al_truthy(xae_qual_name_ok_p(low)))) {
      return xae_raise(al_cat("Trait error: invalid trait name ", low));
    } else if (!(al_is_null(xae_lookup_trait(low, smap)))) {
      return xae_raise(al_cat("Trait error: duplicate trait ", low));
    } else if ((!(al_is_null(al_get(smap, al_sym(al_cat("__stype:", low)))))) ||
      (!(al_is_null(al_get(smap, al_sym(al_cat("__dtype:", low)))))) ||
      (!(al_is_null(xae_lookup_alias(low, smap))))) {
      return xae_raise(al_cat("Trait error: trait ", low, " conflicts with an existing type"));
    } else {
      return std::make_tuple(low, tplow);
    }
  }
}

/// Index of the first parameter declared with the trait's own type parameter (the dispatch position), or -1.
[[nodiscard]] int64_t xae_trait_self_idx(auto ps, std::string tp, int64_t i) {
  if (!al_is_pair(ps)) {
    return int64_t{-1};
  } else if (al_is_pair(al_head(ps)) &&
    al_is_pair(al_tail(al_head(ps))) &&
    al_is_sym(al_head(al_tail(al_head(ps)))) &&
    (!al_is_null(al_head(al_tail(al_head(ps))))) &&
    al_equal(al_string_downcase(al_str(al_head(al_tail(al_head(ps))))), tp)) {
    return i;
  } else {
    return xae_trait_self_idx(al_tail(ps), tp, al_fx_add(i, int64_t{1}));
  }
}

/// Validates every `(name type)` entry of a trait method signature inside the trait's type-parameter scope.
[[nodiscard]] AlVal xae_trait_chk_params(auto ps, std::string mlow, std::string tname, auto smap, auto tpset) {
  if (al_is_null(ps)) {
    return true;
  } else if (!al_is_pair(ps)) {
    return xae_raise(al_cat("Trait error: malformed parameter list of method ", mlow, " in trait ", tname));
  } else {
    const auto p = al_head(ps);
    if ((!al_is_pair(p)) ||
      (!(xae_proper_list_len_loop(p, int64_t{0}) == int64_t{2})) ||
      (!al_is_sym(al_head(p))) ||
      al_is_null(al_head(p))) {
      return xae_raise(al_cat("Trait error: method ", mlow, " of trait ", tname, " requires typed parameters ((x a) ...)"));
    } else {
      (void)(xae_validate_and_expand_ret_type(al_head(al_tail(p)), smap, tpset, AlMap{}));
      return xae_trait_chk_params(al_tail(ps), mlow, tname, smap, tpset);
    }
  }
}

/// Tests whether a datum is a capability clause: a `!cap` symbol or a list headed by one.
[[nodiscard]] bool xae_trait_cap_form_p(auto x) {
  return (al_truthy(xae_sym_bang_p(x)) || (al_is_pair(x) && al_truthy(xae_sym_bang_p(al_head(x)))));
}

/// Validates the `(requires e)` / `(ensures e)` / `(decreases e ...)` clauses that may follow a trait method's return
/// type and effect clause, with the compiler's diagnostic for anything else.
[[nodiscard]] bool xae_trait_chk_contracts(auto cs, std::string mlow, std::string tname) {
  if (!al_is_pair(cs)) {
    return true;
  } else if (al_is_pair(al_head(cs)) &&
    al_truthy(xae_proper_list_p(al_head(cs))) &&
    al_is_sym(al_head(al_head(cs))) &&
    al_is_pair(al_tail(al_head(cs))) &&
    al_truthy([&]() -> AlVal {
      const auto h = al_string_downcase(al_str(al_head(al_head(cs))));
      return (al_equal(h, "requires") || al_equal(h, "ensures") || al_equal(h, "decreases"));
    }())) {
    return xae_trait_chk_contracts(al_tail(cs), mlow, tname);
  } else {
    return al_truthy(xae_raise(al_cat("Trait error: method ", mlow, " of trait ", tname, " has a malformed effect clause")));
  }
}

/// Parses one `(m ((x a) ...) -> T [!eff] [contracts ...])` trait method signature into
/// #(name params ret eff self-idx arity contracts), rejecting duplicates, names another trait already owns, and
/// signatures with no dispatchable parameter. Refined parameters and returns are kept at their base types with their
/// predicates moved into the contracts every impl inherits (`xae-t12-trait-sig`).
[[nodiscard]] AlVal xae_parse_trait_method(auto msig, std::string tname, std::string tp, auto seen, auto smap) {
  const auto n = xae_proper_list_len_loop(msig, int64_t{0});
  if ((!al_is_pair(msig)) || (!al_is_sym(al_head(msig))) || al_is_null(al_head(msig))) {
    return xae_raise(al_cat("Trait error: malformed method signature in trait ", tname));
  } else {
    const auto mraw = al_str(al_head(msig));
    const auto mlow = al_string_downcase(mraw);
    const auto params = al_if((n >= int64_t{2}), [&]() { return al_head(al_tail(msig)); }, [&]() { return nullptr; });
    const auto arrow = al_if((n >= int64_t{3}), [&]() { return al_nth(int64_t{2}, msig); }, [&]() { return nullptr; });
    const auto ret = al_if((n >= int64_t{4}), [&]() { return al_nth(int64_t{3}, msig); }, [&]() { return nullptr; });
    const auto tail = al_if((n >= int64_t{4}), [&]() { return al_tail(al_tail(al_tail(al_tail(msig)))); }, [&]() { return nullptr; });
    const auto has_eff = (al_is_pair(tail) && xae_trait_cap_form_p(al_head(tail)));
    const auto eff = al_if(al_truthy(has_eff), [&]() { return al_head(tail); }, [&]() { return nullptr; });
    const auto ctrs = al_if(al_truthy(has_eff), [&]() { return al_tail(tail); }, [&]() { return tail; });
    const auto tpset = xae_tparam_set(al_list(tp), AlMap{});
    const auto owner = xae_trait_of_method(mlow, smap);
    if ((al_len(mraw) == int64_t{0}) ||
      (!al_truthy(xae_qual_name_ok_p(mlow))) ||
      al_truthy(xae_sym_bang_p(al_head(msig)))) {
      return xae_raise(al_cat("Trait error: invalid method name ", mlow, " in trait ", tname));
    } else if (al_has(seen, mlow)) {
      return xae_raise(al_cat("Trait error: duplicate method ", mlow, " in trait ", tname));
    } else if (!al_is_null(owner)) {
      return xae_raise(al_cat("Trait error: method ", mlow, " of trait ", tname, " collides with trait ", owner));
    } else if ((n < int64_t{4}) ||
      (!al_is_sym(arrow)) ||
      (!(al_equal(al_string_downcase(al_str(arrow)), "->")))) {
      return xae_raise(al_cat("Trait error: method ", mlow, " of trait ", tname, " must declare a return type"));
    } else if (xae_proper_list_len_loop(params, int64_t{0}) < int64_t{1}) {
      return xae_raise(al_cat("Trait error: method ", mlow, " of trait ", tname, " requires at least 1 parameter"));
    } else if (xae_params_bind_result_p(params)) {
      return xae_raise(al_cat("Trait error: method ", mlow, " of trait ", tname, " may not name a parameter result (result names the return value in contracts)"));
    } else {
      [[maybe_unused]] const auto _rn = xae_chk_reserved_name(al_sym(mlow));
      [[maybe_unused]] const auto _ct = xae_trait_chk_contracts(ctrs, mlow, tname);
      [[maybe_unused]] const auto _ef = xae_t18b_chk_method_eff(eff, AlMap{}, mlow, tname);
      [[maybe_unused]] const auto _uq = xae_trait_chk_unique(params, ret, mlow, tname);
      [[maybe_unused]] const auto _pc = xae_trait_chk_params(params, mlow, tname, smap, tpset);
      [[maybe_unused]] const auto _rt = xae_validate_and_expand_ret_type(
        al_head(xae_split_ret_refinement(ret, smap, tpset)),
        smap,
        tpset,
        AlMap{}
      );
      const auto self = xae_trait_self_idx(params, tp, int64_t{0});
      if (self < int64_t{0}) {
        return xae_raise(al_cat("Trait error: method ", mlow, " of trait ", tname, " must take a parameter of type ", tp));
      } else {
        const auto ds = xae_t12_trait_sig(params, ret, ctrs, smap, tpset);
        return std::vector<AlVal>{
          mlow,
          al_at_c<0>(ds),
          al_at_c<1>(ds),
          eff,
          self,
          xae_proper_list_len_loop(params, int64_t{0}),
          al_at_c<2>(ds),
        };
      }
    }
  }
}

/// Splits the leading `(requires e)` / `(ensures e)` / `(decreases e ...)` clauses off a default method's body.
[[nodiscard]] std::tuple<AlVal, AlVal> xae_trait_split_ctrs(auto xs, auto acc) {
  if (al_is_pair(xs) &&
    al_is_pair(al_head(xs)) &&
    al_is_sym(al_head(al_head(xs))) &&
    (!al_is_null(al_head(al_head(xs)))) &&
    al_truthy([&]() -> AlVal {
      const auto h = al_string_downcase(al_str(al_head(al_head(xs))));
      return (al_equal(h, "requires") || al_equal(h, "ensures") || al_equal(h, "decreases"));
    }())) {
    return xae_trait_split_ctrs(al_tail(xs), al_cons(al_head(xs), acc));
  } else {
    return std::make_tuple(al_reverse(acc), xs);
  }
}

/// Parses a Wave-T11 default method `(def m ((x a) ...) -> R [!eff] [contracts ...] body ...)`: its signature gets
/// every check a bodyless one gets, its body is validated in the trait's type scope, and the record gains slot 7
/// #(effect-clause-list body) that an impl omitting the method inherits. A capability form right after the return
/// type is always the effect clause, so `(def m ((x a)) -> i64 !io)` is a default with no body.
[[nodiscard]] AlVal xae_parse_trait_default(auto dform, std::string tname, std::string tp, auto seen, auto smap) {
  if ((xae_proper_list_len_loop(dform, int64_t{0}) < int64_t{3}) ||
    (!al_is_sym(al_head(al_tail(dform)))) ||
    al_is_null(al_head(al_tail(dform)))) {
    return xae_raise(al_cat("Trait error: default method of trait ", tname, " expects (def <method> ((x a) ...) -> R body ...)"));
  } else {
    const auto after = al_tail(al_tail(al_tail(dform)));
    const auto tail = al_if((al_is_pair(after) && al_is_pair(al_tail(after))), [&]() { return al_tail(al_tail(after)); }, [&]() { return nullptr; });
    const auto has_eff = (al_is_pair(tail) && xae_trait_cap_form_p(al_head(tail)));
    const auto eff_l = al_if(al_truthy(has_eff), [&]() { return al_list(al_head(tail)); }, [&]() { return nullptr; });
    const auto rest = al_if(al_truthy(has_eff), [&]() { return al_tail(tail); }, [&]() { return tail; });
    const auto [ctrs, body] = xae_trait_split_ctrs(rest, nullptr);
    const auto sig = al_append(al_list(al_head(al_tail(dform)), al_nth(int64_t{2}, dform)), al_append(xae_list_head(after, int64_t{2}), al_append(eff_l, ctrs)));
    const auto rec = xae_parse_trait_method(sig, tname, tp, seen, smap);
    if (!al_is_pair(body)) {
      return xae_raise(al_cat("Trait error: default method ", al_at_c<0>(rec), " of trait ", tname, " has no body"));
    } else {
      [[maybe_unused]] const auto _bv = xae_validate_exprs_types(body, smap, xae_tparam_set(al_list(tp), AlMap{}), AlMap{});
      return std::vector<AlVal>{
        al_at_c<0>(rec),
        al_at_c<1>(rec),
        al_at_c<2>(rec),
        al_at_c<3>(rec),
        al_at_c<4>(rec),
        al_at_c<5>(rec),
        al_at_c<6>(rec),
        std::vector<AlVal>{eff_l, body},
      };
    }
  }
}

/// First n elements of a list (fewer when it is shorter).
[[nodiscard]] AlVal xae_list_head(auto xs, int64_t n) {
  if ((n <= int64_t{0}) || (!al_is_pair(xs))) {
    return nullptr;
  } else {
    return al_cons(al_head(xs), xae_list_head(al_tail(xs), al_fx_sub(n, int64_t{1})));
  }
}

/// Parses every method signature or default method of a trait declaration in order, threading the duplicate set.
[[nodiscard]] AlVal xae_parse_trait_methods(auto sigs, std::string tname, std::string tp, auto seen, auto smap, auto acc) {
  if (al_is_null(sigs)) {
    return al_reverse(acc);
  } else if (!al_is_pair(sigs)) {
    return xae_raise(al_cat("Trait error: malformed method list in trait ", tname));
  } else {
    const auto rec = al_if((al_is_pair(al_head(sigs)) && xae_impl_def_head_p(al_head(al_head(sigs)))), [&]() { return xae_parse_trait_default(al_head(sigs), tname, tp, seen, smap); }, [&]() { return xae_parse_trait_method(al_head(sigs), tname, tp, seen, smap); });
    return xae_parse_trait_methods(
      al_tail(sigs),
      tname,
      tp,
      al_put(seen, al_at_c<0>(rec), true),
      smap,
      al_cons(rec, acc)
    );
  }
}

/// Registers each method of a newly declared trait: its owning-trait metadata plus a global dispatcher binding.
[[nodiscard]] AlVal xae_trait_register_methods(auto ms, std::string tname, auto genv) {
  if (al_is_null(ms)) {
    return genv;
  } else {
    const auto rec = al_head(ms);
    const auto mlow = al_at_c<0>(rec);
    [[maybe_unused]] const auto _x_th_1 = xae_genv_with_structs(
      genv,
      al_put(xae_genv_structs(genv), xae_trait_m_key(mlow), tname)
    );
    [[maybe_unused]] const auto _x_th_2 = xae_env_define_global(
      al_sym(mlow),
      xae_make_trait_disp(tname, mlow, al_at_c<4>(rec), al_at_c<5>(rec)),
      _x_th_1
    );
    return xae_trait_register_methods(al_tail(ms), tname, _x_th_2);
  }
}

/// Rejects a trait method that would take over a special form or an existing global binding (a builtin, a
/// definition, an FFI import, a struct or ADT helper): its dispatcher would silently replace the binding, the
/// capture the compiler refuses with the same diagnostics.
[[nodiscard]] AlVal xae_trait_chk_free(auto ms, std::string tname, auto genv) {
  if (!al_is_pair(ms)) {
    return true;
  } else {
    const auto mlow = al_at_c<0>(al_head(ms));
    const auto mbase = xae_base_name(mlow);
    const auto v = al_map_get_or(xae_genv_bindings(genv), al_sym(mlow), xae_unbound_sentinel);
    const auto bv = al_map_get_or(xae_genv_bindings(genv), al_sym(mbase), xae_unbound_sentinel);
    if (al_truthy(xae_mac_reserved_p(mbase)) ||
      (al_truthy(functionp(bv)) &&
        (!(al_eq(bv, xae_unbound_sentinel))) &&
        al_eq(al_at_c<0>(bv()), al_sym("xae-builtin"))) ||
      (al_truthy(functionp(v)) &&
        (!(al_eq(v, xae_unbound_sentinel))) &&
        al_eq(al_at_c<0>(v()), al_sym("xae-builtin")))) {
      return xae_raise(al_cat("Trait error: method ", mlow, " of trait ", tname, " may not take the name of a builtin, special form or keyword"));
    } else if (!(al_eq(v, xae_unbound_sentinel))) {
      return xae_raise(al_cat("Trait error: method ", mlow, " of trait ", tname, " collides with the definition of ", mlow, " in this unit"));
    } else {
      return xae_trait_chk_free(al_tail(ms), tname, genv);
    }
  }
}

/// Fails closed when a trait method is not owned by the module declaring the trait: module flattening qualifies
/// every method of a trait declared inside `(module m ...)` with that module, so a method naming another one
/// could only come from a forged flattened form.
[[nodiscard]] bool xae_trait_chk_method_mods(auto ms, std::string tname) {
  if (!al_is_pair(ms)) {
    return true;
  } else if (al_equal(xae_name_mod(al_at_c<0>(al_head(ms))), xae_name_mod(tname))) {
    return xae_trait_chk_method_mods(al_tail(ms), tname);
  } else {
    return al_truthy(xae_raise(al_cat("Trait error: method ", al_at_c<0>(al_head(ms)), " of trait ", tname, " is not owned by the module declaring the trait")));
  }
}

/// Recognizes the `:super` keyword that introduces a trait's supertrait clause.
[[nodiscard]] bool xae_super_kw_p(auto x) {
  return (al_is_sym(x) && (!al_is_null(x)) && al_equal(al_string_downcase(al_str(x)), ":super"));
}

/// Method items of a trait body with its leading `:super <spec>` clause removed.
[[nodiscard]] AlVal xae_trait_body_items(auto xs) {
  if (al_is_pair(xs) && xae_super_kw_p(al_head(xs))) {
    if (al_is_pair(al_tail(xs))) {
      return al_tail(al_tail(xs));
    } else {
      return nullptr;
    }
  } else {
    return xs;
  }
}

/// Name symbol one trait body item declares: a signature's head, an associated type `(:type Name ...)`,
/// or a default `(def m ...)`'s method name, or nil.
[[nodiscard]] AlVal xae_trait_item_head(auto m) {
  if (!al_is_pair(m)) {
    return nullptr;
  } else if (al_is_sym(al_head(m)) &&
    (!al_is_null(al_head(m))) &&
    al_equal(al_string_downcase(al_str(al_head(m))), ":type") &&
    al_is_pair(al_tail(m)) &&
    al_is_sym(al_head(al_tail(m))) &&
    (!al_is_null(al_head(al_tail(m))))) {
    return al_head(al_tail(m));
  } else if (xae_impl_def_head_p(al_head(m)) &&
    al_is_pair(al_tail(m)) &&
    al_is_sym(al_head(al_tail(m))) &&
    (!al_is_null(al_head(al_tail(m))))) {
    return al_head(al_tail(m));
  } else if (al_is_sym(al_head(m))) {
    return al_head(m);
  } else {
    return nullptr;
  }
}

/// Normalizes a `:super` spec, either one `(Eq a)` or a list `((Eq a) (Show a))`, into its list of entries.
[[nodiscard]] AlVal xae_super_spec_entries(auto spec) {
  if (al_is_pair(spec) && al_is_sym(al_head(spec)) && (!al_is_null(al_head(spec)))) {
    return al_list(spec);
  } else if (al_is_pair(spec) && al_truthy(xae_proper_list_p(spec))) {
    return spec;
  } else {
    return nullptr;
  }
}

/// Validates each `(Name a)` supertrait entry (applied to the trait's own type parameter, no repeats) and returns the
/// lowercase supertrait names in declaration order.
[[nodiscard]] AlVal xae_parse_super_entries(auto es, std::string tname, std::string tp, auto seen, auto acc) {
  if (!al_is_pair(es)) {
    return al_reverse(acc);
  } else {
    const auto e = al_head(es);
    if (!(al_is_pair(e) &&
      (xae_proper_list_len_loop(e, int64_t{0}) == int64_t{2}) &&
      al_is_sym(al_head(e)) &&
      (!al_is_null(al_head(e))) &&
      al_is_sym(al_head(al_tail(e))) &&
      (!al_is_null(al_head(al_tail(e)))))) {
      return xae_raise(al_cat("Trait error: malformed supertrait ", xae_format_sexp(e), " in trait ", tname, " (expected (Super ", tp, "))"));
    } else {
      const auto sn = al_string_downcase(al_str(al_head(e)));
      if (!(al_equal(al_string_downcase(al_str(al_head(al_tail(e)))), tp))) {
        return xae_raise(al_cat("Trait error: supertrait ", sn, " of trait ", tname, " must be applied to type parameter ", tp));
      } else if (al_has(seen, sn)) {
        return xae_raise(al_cat("Trait error: duplicate supertrait ", sn, " in trait ", tname));
      } else {
        return xae_parse_super_entries(
          al_tail(es),
          tname,
          tp,
          al_put(seen, sn, true),
          al_cons(sn, acc)
        );
      }
    }
  }
}

/// Splits a trait body into (values supertrait-names method-items), parsing its optional leading `:super` clause.
[[nodiscard]] std::tuple<AlVal, AlVal> xae_trait_split_super(auto body, std::string tname, std::string tp) {
  if (al_is_pair(body) && xae_super_kw_p(al_head(body))) {
    if (!al_is_pair(al_tail(body))) {
      return xae_raise(al_cat("Trait error: :super of trait ", tname, " names no supertrait"));
    } else {
      const auto es = xae_super_spec_entries(al_head(al_tail(body)));
      if (al_is_null(es)) {
        return xae_raise(al_cat("Trait error: malformed :super clause in trait ", tname));
      } else {
        return std::make_tuple(xae_parse_super_entries(es, tname, tp, AlMap{}, nullptr), al_tail(al_tail(body)));
      }
    }
  } else {
    return std::make_tuple(nullptr, body);
  }
}

/// Rejects a supertrait naming the trait itself or a trait that is not declared. Declared traits form an acyclic
/// graph (each is registered after its supertraits), so a longer cycle is caught by xae-trait-order before any
/// trait runs and can only reach here as an undeclared name.
[[nodiscard]] bool xae_trait_chk_supers(auto sups, std::string tname, auto smap) {
  if (!al_is_pair(sups)) {
    return true;
  } else if (al_equal(al_head(sups), tname)) {
    return al_truthy(xae_raise(al_cat("Trait error: supertrait cycle: ", tname, " -> ", tname)));
  } else if (al_is_null(xae_lookup_trait(al_head(sups), smap))) {
    return al_truthy(xae_raise(al_cat("Trait error: unknown supertrait ", al_head(sups), " of trait ", tname)));
  } else {
    return xae_trait_chk_supers(al_tail(sups), tname, smap);
  }
}

/// Audits every default method body of a newly registered trait for trait calls on its type parameter: the trait
/// itself and its transitive supertraits are granted, any other trait's method is the unconstrained-call error.
[[nodiscard]] bool xae_trait_chk_defaults(auto ms, std::string tname, std::string tp, auto sups, auto smap) {
  if (!al_is_pair(ms)) {
    return true;
  } else if ((al_len(al_head(ms)) >= int64_t{8}) && al_is_vec(al_at_c<7>(al_head(ms)))) {
    (void)(xae_tcall_chk_body(
      al_at_c<1>(al_at_c<7>(al_head(ms))),
      al_at_c<1>(al_head(ms)),
      xae_tparam_set(al_list(tp), AlMap{}),
      al_list(al_cons(tp, al_cons(tname, sups))),
      smap
    ));
    return xae_trait_chk_defaults(al_tail(ms), tname, tp, sups, smap);
  } else {
    return xae_trait_chk_defaults(al_tail(ms), tname, tp, sups, smap);
  }
}

/// Evaluates a `(trait (Name a) [:super spec] (m ((x a) ...) -> T) (def d ((x a) ...) -> T body) ...)` declaration,
/// registering the trait record #(name tparam methods supertraits), its method signatures and default bodies, and
/// one dispatcher per method. A trait with supertraits may declare no methods of its own.
[[nodiscard]] std::tuple<AlVal, AlVal> xae_eval_trait(auto args, auto genv) {
  if ((!al_is_pair(args)) || (!al_truthy(xae_proper_list_p(args)))) {
    return xae_raise("Trait error: expected (trait (Name a) (method ((x a) ...) -> T) ...)");
  } else if (al_truthy(xae_t18b_trait_has_eff_p(args))) {
    return xae_t18b_eval_trait(args, genv);
  } else if (al_truthy(xae_t15_trait_needs_mp_p(args))) {
    return xae_t15_eval_trait(args, genv);
  } else {
    const auto smap = xae_genv_structs(genv);
    const auto [tname, tp] = xae_parse_trait_hdr(al_head(args), smap);
    const auto [sups, items] = xae_trait_split_super(al_tail(args), tname, tp);
    if ((!al_is_pair(items)) && al_is_null(sups)) {
      return xae_raise(al_cat("Trait error: trait ", tname, " declares no methods"));
    } else {
      [[maybe_unused]] const auto _sp = xae_trait_chk_supers(sups, tname, smap);
      const auto ms = xae_parse_trait_methods(items, tname, tp, AlMap{}, smap, nullptr);
      [[maybe_unused]] const auto _mm = xae_trait_chk_method_mods(ms, tname);
      [[maybe_unused]] const auto _fr = xae_trait_chk_free(ms, tname, genv);
      const auto g1 = xae_genv_with_structs(
        genv,
        al_put(al_put(smap, al_sym("__xat_any_trait"), true), xae_trait_key(tname), std::vector<AlVal>{tname, tp, ms, sups})
      );
      const auto g2 = xae_trait_register_methods(ms, tname, g1);
      [[maybe_unused]] const auto _dc = xae_trait_chk_defaults(ms, tname, tp, sups, xae_genv_structs(g2));
      return std::make_tuple(al_sym(tname), g2);
    }
  }
}

/// Substitutes a trait's type parameter with the impl's concrete type inside a surface type expression.
[[nodiscard]] AlVal xae_subst_tparam(auto texpr, std::string tp, auto tysym) {
  if (al_is_sym(texpr) &&
    (!al_is_null(texpr)) &&
    al_equal(al_string_downcase(al_str(texpr)), tp)) {
    return tysym;
  } else if (al_is_pair(texpr)) {
    return al_cons(xae_subst_tparam(al_head(texpr), tp, tysym), xae_subst_tparam(al_tail(texpr), tp, tysym));
  } else {
    return texpr;
  }
}

/// Flattens a capability specification into the list of effect names it mentions.
[[nodiscard]] AlVal xae_eff_names(auto c0, auto acc) {
  if (al_is_null(c0)) {
    return acc;
  } else if (al_is_sym(c0)) {
    return al_cons(al_string_downcase(al_str(c0)), acc);
  } else if (al_is_pair(c0)) {
    return xae_eff_names(al_tail(c0), xae_eff_names(al_head(c0), acc));
  } else {
    return acc;
  }
}

/// Membership test over flattened effect names.
[[nodiscard]] bool xae_eff_member_p(std::string e, auto xs) {
  if (!al_is_pair(xs)) {
    return false;
  } else if (al_equal(e, al_head(xs))) {
    return true;
  } else {
    return xae_eff_member_p(e, al_tail(xs));
  }
}

/// Containment test over flattened effect names.
[[nodiscard]] bool xae_eff_subset_p(auto as, auto bs) {
  if (!al_is_pair(as)) {
    return true;
  } else if (!(xae_eff_member_p(al_head(as), bs))) {
    return false;
  } else {
    return xae_eff_subset_p(al_tail(as), bs);
  }
}

/// Compares two capability specifications as sets, so declaration order never decides agreement.
[[nodiscard]] bool xae_eff_same_p(auto a, auto b) {
  const auto xs = xae_eff_names(a, nullptr);
  const auto ys = xae_eff_names(b, nullptr);
  return (xae_eff_subset_p(xs, ys) && xae_eff_subset_p(ys, xs));
}

/// Effect set of a capability specification or effect type argument: its effect names in source order with `!pure`
/// (no effect) dropped, so `!pure`, `()` and an absent clause all denote the empty set.
[[nodiscard]] AlVal xae_eff_set(auto c0) {
  return xae_eff_drop_pure(al_reverse(xae_eff_names(c0, nullptr)), nullptr);
}

/// Removes `!pure` from a flattened effect-name list.
[[nodiscard]] AlVal xae_eff_drop_pure(auto xs, auto acc) {
  if (!al_is_pair(xs)) {
    return al_reverse(acc);
  } else if (al_equal(al_head(xs), "!pure")) {
    return xae_eff_drop_pure(al_tail(xs), acc);
  } else {
    return xae_eff_drop_pure(al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Wave-T11 covariant effects: whether effect argument `a` (a value's) performs no effect outside `b` (the expected
/// position's).
[[nodiscard]] bool xae_eff_sub_spec_p(auto a, auto b) {
  return xae_eff_subset_p(xae_eff_set(a), xae_eff_set(b));
}

/// Case-insensitive structural identity of two type expressions (the pre-T11 impl signature comparison).
[[nodiscard]] bool xae_ty_same_p(auto a, auto b) {
  return al_equal(al_string_downcase(xae_format_sexp(a)), al_string_downcase(xae_format_sexp(b)));
}

/// Pairwise xae-ty-flows-p over two type-argument lists of equal length.
[[nodiscard]] bool xae_ty_list_flows_p(auto xs, auto ys, auto smap) {
  if (al_is_null(xs) && al_is_null(ys)) {
    return true;
  } else if (al_is_pair(xs) && al_is_pair(ys)) {
    return (xae_ty_flows_p(al_head(xs), al_head(ys), smap) &&
      xae_ty_list_flows_p(al_tail(xs), al_tail(ys), smap));
  } else {
    return false;
  }
}

/// Registry key of the per-type-parameter variance list of a struct or data type ('co for an effect parameter that
/// occurs only in positive positions of its fields, 'inv otherwise; value type parameters are always 'inv).
[[nodiscard]] AlSym xae_evar_key(std::string nm) {
  return al_sym(al_cat("__eff_var:", nm));
}

/// Type-argument lists of one constructor under its variance list `vl`: an effect argument at a 'co position may widen
/// (subset), any other effect argument and every value type argument must match exactly.
[[nodiscard]] bool xae_ty_args_flows_p(auto xs, auto ys, auto vl) {
  if (al_is_null(xs) && al_is_null(ys)) {
    return true;
  } else if (al_is_pair(xs) && al_is_pair(ys)) {
    return (al_truthy([&]() -> AlVal {
        if (al_truthy(xae_eff_arg_shape_p(al_head(xs))) && al_truthy(xae_eff_arg_shape_p(al_head(ys)))) {
          if (al_is_pair(vl) && al_eq(al_head(vl), al_sym("co"))) {
            return xae_eff_sub_spec_p(al_head(xs), al_head(ys));
          } else {
            return (xae_eff_sub_spec_p(al_head(xs), al_head(ys)) &&
              xae_eff_sub_spec_p(al_head(ys), al_head(xs)));
          }
        } else {
          return xae_ty_same_p(al_head(xs), al_head(ys));
        }
      }()) &&
      xae_ty_args_flows_p(
        al_tail(xs),
        al_tail(ys),
        al_if(al_is_pair(vl), [&]() { return al_tail(vl); }, [&]() { return nullptr; })
      ));
  } else {
    return false;
  }
}

/// Flow check of `(fn (A ...) R [eff])` bodies: parameters are contravariant, the result covariant, and the effect
/// clause covariant (an absent clause is the empty effect set).
[[nodiscard]] bool xae_fn_ty_flows_p(auto sa, auto da, auto smap) {
  return (al_is_pair(sa) &&
    al_is_pair(da) &&
    al_is_pair(al_tail(sa)) &&
    al_is_pair(al_tail(da)) &&
    (al_is_null(al_head(sa)) || al_is_pair(al_head(sa))) &&
    (al_is_null(al_head(da)) || al_is_pair(al_head(da))) &&
    (xae_proper_list_len_loop(sa, int64_t{0}) <= int64_t{3}) &&
    (xae_proper_list_len_loop(da, int64_t{0}) <= int64_t{3}) &&
    xae_ty_list_flows_p(al_head(da), al_head(sa), smap) &&
    xae_ty_flows_p(al_head(al_tail(sa)), al_head(al_tail(da)), smap) &&
    xae_eff_sub_spec_p(
      al_if(al_is_pair(al_tail(al_tail(sa))), [&]() { return al_head(al_tail(al_tail(sa))); }, [&]() { return nullptr; }),
      al_if(al_is_pair(al_tail(al_tail(da))), [&]() { return al_head(al_tail(al_tail(da))); }, [&]() { return nullptr; })
    ));
}

/// Wave-T11 covariant `!e`: whether a value of type `src` may flow where type `dst` is expected. Types agree by
/// case-insensitive structure except that an effect argument may widen (src's effect set a subset of dst's) only at a
/// position the declared type's variance marks 'co (its effect parameter occurs only positively, xae-evar-of), and a
/// fn type is contravariant in its parameters and covariant in its result and effects; every other effect argument
/// and every value type argument stays invariant. A narrower effect set flows into a wider position, never the reverse.
[[nodiscard]] bool xae_ty_flows_p(auto src, auto dst, auto smap) {
  if (al_is_pair(src) &&
    al_is_pair(dst) &&
    al_is_sym(al_head(src)) &&
    al_is_sym(al_head(dst)) &&
    (!al_is_null(al_head(src))) &&
    (!al_is_null(al_head(dst))) &&
    al_truthy(xae_proper_list_p(src)) &&
    al_truthy(xae_proper_list_p(dst)) &&
    al_equal(al_string_downcase(al_str(al_head(src))), al_string_downcase(al_str(al_head(dst))))) {
    const auto h = al_string_downcase(al_str(al_head(src)));
    if (al_equal(h, "fn") || al_equal(h, "function")) {
      return xae_fn_ty_flows_p(al_tail(src), al_tail(dst), smap);
    } else {
      return xae_ty_args_flows_p(al_tail(src), al_tail(dst), al_get(smap, xae_evar_key(h)));
    }
  } else {
    return xae_ty_same_p(src, dst);
  }
}

/// Union of two effect sets as an effect argument: `!pure` when empty, the single effect, or the effect list.
[[nodiscard]] AlVal xae_eff_union_arg(auto a, auto b) {
  const auto xs = xae_pt_dedup(al_append(xae_eff_set(a), xae_eff_set(b)), nullptr);
  if (al_is_null(xs)) {
    return al_sym("!pure");
  } else if (al_is_null(al_tail(xs))) {
    return al_sym(al_head(xs));
  } else {
    return xae_syms_of(xs, nullptr);
  }
}

/// Interns a list of effect-name strings as symbols.
[[nodiscard]] AlVal xae_syms_of(auto xs, auto acc) {
  if (!al_is_pair(xs)) {
    return al_reverse(acc);
  } else {
    return xae_syms_of(al_tail(xs), al_cons(al_sym(al_head(xs)), acc));
  }
}

/// Joins the type arguments of one constructor under its variance list: effect arguments at 'co positions union
/// their sets, every other argument must be identical (equal effect sets for an invariant effect argument);
/// returns the marker 'xae-no-join when one argument pair has no join.
[[nodiscard]] AlVal xae_ty_list_join(auto xs, auto ys, auto vl, auto acc) {
  if (al_is_null(xs) && al_is_null(ys)) {
    return al_reverse(acc);
  } else if (al_is_pair(xs) && al_is_pair(ys)) {
    const auto co = (al_is_pair(vl) && al_eq(al_head(vl), al_sym("co")));
    const auto j = [&]() -> AlVal {
      if (al_truthy(xae_eff_arg_shape_p(al_head(xs))) && al_truthy(xae_eff_arg_shape_p(al_head(ys)))) {
        if (al_truthy(co) ||
          (xae_eff_sub_spec_p(al_head(xs), al_head(ys)) &&
            xae_eff_sub_spec_p(al_head(ys), al_head(xs)))) {
          return xae_eff_union_arg(al_head(xs), al_head(ys));
        } else {
          return al_sym("xae-no-join");
        }
      } else if (xae_ty_same_p(al_head(xs), al_head(ys))) {
        return al_head(xs);
      } else {
        return al_sym("xae-no-join");
      }
    }();
    if (al_eq(j, al_sym("xae-no-join"))) {
      return j;
    } else {
      return xae_ty_list_join(
        al_tail(xs),
        al_tail(ys),
        al_if(al_is_pair(vl), [&]() { return al_tail(vl); }, [&]() { return nullptr; }),
        al_cons(j, acc)
      );
    }
  } else {
    return al_sym("xae-no-join");
  }
}

/// Wave-T11 join of two effect-parameterized types under covariant `!e`: effect arguments of a shared constructor
/// join to the union of their effect sets where the constructor's variance allows it ('co), value type arguments must
/// agree (invariant), and anything else (fn types included) joins only when identical. Returns 'xae-no-join when the
/// types have no join.
[[nodiscard]] AlVal xae_ty_join(auto a, auto b, auto smap) {
  if (xae_ty_same_p(a, b)) {
    return a;
  } else if (al_is_pair(a) &&
    al_is_pair(b) &&
    al_is_sym(al_head(a)) &&
    al_is_sym(al_head(b)) &&
    (!al_is_null(al_head(a))) &&
    (!al_is_null(al_head(b))) &&
    al_truthy(xae_proper_list_p(a)) &&
    al_truthy(xae_proper_list_p(b)) &&
    al_equal(al_string_downcase(al_str(al_head(a))), al_string_downcase(al_str(al_head(b)))) &&
    (!(al_truthy([&]() -> AlVal {
      const auto h = al_string_downcase(al_str(al_head(a)));
      return (al_equal(h, "fn") || al_equal(h, "function"));
    }())))) {
    const auto js = xae_ty_list_join(
      al_tail(a),
      al_tail(b),
      al_get(smap, xae_evar_key(al_string_downcase(al_str(al_head(a))))),
      nullptr
    );
    if (al_eq(js, al_sym("xae-no-join"))) {
      return js;
    } else {
      return al_cons(al_head(a), js);
    }
  } else {
    return al_sym("xae-no-join");
  }
}

/// Combines a recorded polarity (0 none, 1 positive, 2 negative, 3 both) with a new occurrence.
[[nodiscard]] int64_t xae_evar_pol_or(int64_t old, int64_t pol) {
  if ((old == int64_t{0}) || (old == pol)) {
    return pol;
  } else {
    return int64_t{3};
  }
}

/// Opposite polarity of a contravariant position (both stays both).
[[nodiscard]] int64_t xae_evar_flip(int64_t pol) {
  if (pol == int64_t{1}) {
    return int64_t{2};
  } else if (pol == int64_t{2}) {
    return int64_t{1};
  } else {
    return int64_t{3};
  }
}

/// Records one occurrence of an effect symbol at a polarity when it is one of the declaration's effect parameters.
[[nodiscard]] AlVal xae_evar_mark(auto x, int64_t pol, auto effps, auto acc) {
  const auto low = al_string_downcase(al_str(x));
  if (al_has(effps, low)) {
    return al_put(acc, low, xae_evar_pol_or(al_narrow<int64_t>(al_map_get_or(acc, low, int64_t{0})), pol));
  } else {
    return acc;
  }
}

/// Walks a list of type expressions at one polarity.
[[nodiscard]] AlVal xae_evar_walk_l(auto ts, int64_t pol, auto effps, std::string self, auto smap, auto acc) {
  if (!al_is_pair(ts)) {
    return acc;
  } else {
    return xae_evar_walk_l(
      al_tail(ts),
      pol,
      effps,
      self,
      smap,
      xae_evar_walk(al_head(ts), pol, effps, self, smap, acc)
    );
  }
}

/// Walks the arguments of a user type application: an effect argument at a 'co position of that type keeps the
/// polarity (the declaration being registered, `self`, is assumed covariant: positivity is then checked by its own
/// fields), any other effect argument and every value argument occur both ways (invariant).
[[nodiscard]] AlVal xae_evar_walk_args(auto as, auto vl, int64_t pol, auto effps, std::string self, bool isself, auto smap, auto acc) {
  if (!al_is_pair(as)) {
    return acc;
  } else {
    const auto p = [&]() -> AlVal {
      if (al_truthy(xae_eff_arg_shape_p(al_head(as))) &&
        (isself || (al_is_pair(vl) && al_eq(al_head(vl), al_sym("co"))))) {
        return pol;
      } else {
        return int64_t{3};
      }
    }();
    return xae_evar_walk_args(
      al_tail(as),
      al_if(al_is_pair(vl), [&]() { return al_tail(vl); }, [&]() { return nullptr; }),
      pol,
      effps,
      self,
      isself,
      smap,
      xae_evar_walk(al_head(as), p, effps, self, smap, acc)
    );
  }
}

/// Polarity walk of one alias-expanded field type for effect-parameter variance: fn parameters are negative, a fn
/// result and effect clause keep the polarity, the mutable vec/map containers are invariant, the other builtin
/// constructors keep it, and user type arguments follow that type's own variance.
[[nodiscard]] AlVal xae_evar_walk(auto ty, int64_t pol, auto effps, std::string self, auto smap, auto acc) {
  if (al_truthy(xae_sym_bang_p(ty))) {
    return xae_evar_mark(ty, pol, effps, acc);
  } else if (!al_is_pair(ty)) {
    return acc;
  } else if (!al_truthy(xae_proper_list_p(ty))) {
    return acc;
  } else if (al_truthy(xae_eff_arg_shape_p(ty))) {
    return xae_evar_walk_l(ty, pol, effps, self, smap, acc);
  } else if (!(al_is_sym(al_head(ty)) && (!al_is_null(al_head(ty))))) {
    return xae_evar_walk_l(ty, int64_t{3}, effps, self, smap, acc);
  } else {
    const auto h = xae_unbang_type_str(al_head(ty));
    const auto as = al_tail(ty);
    if (al_equal(h, "fn") || al_equal(h, "function")) {
      const auto a1 = xae_evar_walk_l(
        al_if((al_is_pair(as) && al_is_pair(al_head(as))), [&]() { return al_head(as); }, [&]() { return nullptr; }),
        xae_evar_flip(pol),
        effps,
        self,
        smap,
        acc
      );
      const auto a2 = al_if((al_is_pair(as) && al_is_pair(al_tail(as))), [&]() { return xae_evar_walk(al_head(al_tail(as)), pol, effps, self, smap, a1); }, [&]() { return a1; });
      if (al_is_pair(as) && al_is_pair(al_tail(as)) && al_is_pair(al_tail(al_tail(as)))) {
        return xae_evar_walk(al_head(al_tail(al_tail(as))), pol, effps, self, smap, a2);
      } else {
        return a2;
      }
    } else if (al_equal(h, "vec") || al_equal(h, "map")) {
      return xae_evar_walk_l(as, int64_t{3}, effps, self, smap, acc);
    } else if (al_truthy(xae_builtin_type_ctor_p(h))) {
      return xae_evar_walk_l(as, pol, effps, self, smap, acc);
    } else {
      return xae_evar_walk_args(
        as,
        al_get(smap, xae_evar_key(h)),
        pol,
        effps,
        self,
        al_equal(h, self),
        smap,
        acc
      );
    }
  }
}

/// Variance list of a declaration's type parameters from the polarities recorded for its effect parameters.
[[nodiscard]] AlVal xae_evar_list(auto tparams, auto pols, auto acc) {
  if (!al_is_pair(tparams)) {
    return al_reverse(acc);
  } else {
    return xae_evar_list(
      al_tail(tparams),
      pols,
      al_cons([&]() -> AlVal {
        if ((al_len(al_head(tparams)) > int64_t{0}) &&
          (al_at_c<0>(al_head(tparams)) == int64_t{33}) &&
          (al_map_get_or(pols, al_head(tparams), int64_t{0}) <= int64_t{1})) {
          return al_sym("co");
        } else {
          return al_sym("inv");
        }
      }(), acc)
    );
  }
}

/// Registers the variance of a struct/data declaration's effect parameters (nothing for one without any): an effect
/// parameter is covariant only when every occurrence in the alias-expanded field types is positive, and invariant as
/// soon as one occurrence is negative (a fn parameter) or under a mutable container (conservative, never inferred
/// partially).
[[nodiscard]] AlVal xae_evar_register(auto smap, std::string nm, auto tparams, auto ftypes) {
  const auto effps = xae_evar_effps(tparams, AlMap{});
  if (al_len(effps) == int64_t{0}) {
    return smap;
  } else {
    const auto pols = xae_evar_walk_l(
      xae_evar_expand(ftypes, smap, xae_tparam_set(tparams, AlMap{}), nullptr),
      int64_t{1},
      effps,
      nm,
      smap,
      AlMap{}
    );
    return al_put(smap, xae_evar_key(nm), xae_evar_list(tparams, pols, nullptr));
  }
}

/// The `!`-prefixed effect parameters of a declaration header as a set.
[[nodiscard]] AlVal xae_evar_effps(auto tparams, auto acc) {
  if (!al_is_pair(tparams)) {
    return acc;
  } else if ((al_len(al_head(tparams)) > int64_t{0}) && (al_at_c<0>(al_head(tparams)) == int64_t{33})) {
    return xae_evar_effps(al_tail(tparams), al_put(acc, al_head(tparams), true));
  } else {
    return xae_evar_effps(al_tail(tparams), acc);
  }
}

/// Alias-expands each field type so an alias such as `(Cb !e)` contributes its fn type's polarities.
[[nodiscard]] AlVal xae_evar_expand(auto ts, auto smap, auto tpset, auto acc) {
  if (!al_is_pair(ts)) {
    return al_reverse(acc);
  } else {
    return xae_evar_expand(
      al_tail(ts),
      smap,
      tpset,
      al_cons(xae_expand_type(al_head(ts), smap, tpset, AlMap{}, AlMap{}), acc)
    );
  }
}

/// Declared field types of a struct's or variant's raw field list (untyped fields contribute nothing).
[[nodiscard]] AlVal xae_field_types(auto fields, auto acc) {
  if (!al_is_pair(fields)) {
    return acc;
  } else {
    return xae_field_types(
      al_tail(fields),
      al_if((al_is_pair(al_head(fields)) && al_is_pair(al_tail(al_head(fields)))), [&]() { return al_cons(al_head(al_tail(al_head(fields))), acc); }, [&]() { return acc; })
    );
  }
}

/// Declared field types of every variant of a data declaration.
[[nodiscard]] AlVal xae_variant_field_types(auto vs, auto acc) {
  if (!al_is_pair(vs)) {
    return acc;
  } else {
    return xae_variant_field_types(
      al_tail(vs),
      al_if(al_is_pair(al_head(vs)), [&]() { return xae_field_types(al_tail(al_head(vs)), acc); }, [&]() { return acc; })
    );
  }
}

/// Reads back the optional capability specification xae-split-defun-cap consumes, without validating it twice.
[[nodiscard]] AlVal xae_defun_cap_spec(auto rest) {
  if (al_is_pair(rest) && al_is_pair(al_tail(rest))) {
    const auto c0 = al_head(rest);
    if (al_truthy(xae_sym_bang_p(c0)) ||
      (al_is_pair(c0) && al_truthy(xae_sym_bang_p(al_head(c0))))) {
      return c0;
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Tests whether a surface type expression mentions a `!` uniqueness annotation anywhere inside it. Any `!` type in a
/// type position (`!io` or `!vec` as a whole type, a `(!vec T)` head) counts, as in the compiler; only an effect
/// argument of a user-declared type (`(Router !io)`, `(Router (!io !fs))`) and a fn effect clause are not annotations.
[[nodiscard]] bool xae_type_has_unique_p(auto texpr) {
  if (al_truthy(xae_sym_bang_p(texpr))) {
    return true;
  } else if (!al_is_pair(texpr)) {
    return false;
  } else if (!al_truthy(xae_proper_list_p(texpr))) {
    return (xae_type_has_unique_p(al_head(texpr)) || xae_type_has_unique_p(al_tail(texpr)));
  } else if (al_truthy(xae_sym_bang_p(al_head(texpr)))) {
    return true;
  } else if (al_truthy(xae_t18b_dyn_form_p(texpr))) {
    return al_truthy(xae_t18b_dyn_has_unique_p(texpr));
  } else if (al_is_sym(al_head(texpr)) &&
    (!al_is_null(al_head(texpr))) &&
    al_truthy([&]() -> AlVal {
      const auto h = al_string_downcase(al_str(al_head(texpr)));
      return (al_equal(h, "fn") || al_equal(h, "function"));
    }())) {
    return (xae_type_list_has_unique_p(
        al_if(al_is_pair(al_tail(texpr)), [&]() { return al_head(al_tail(texpr)); }, [&]() { return nullptr; }),
        false
      ) ||
      (al_is_pair(al_tail(texpr)) &&
        al_is_pair(al_tail(al_tail(texpr))) &&
        xae_type_has_unique_p(al_head(al_tail(al_tail(texpr))))));
  } else if (al_is_sym(al_head(texpr)) &&
    (!al_is_null(al_head(texpr))) &&
    (!al_truthy(xae_builtin_type_ctor_p(al_string_downcase(al_str(al_head(texpr))))))) {
    return xae_type_list_has_unique_p(al_tail(texpr), true);
  } else {
    return xae_type_list_has_unique_p(texpr, false);
  }
}

/// Tests whether any `(name type)` entry of a signature parameter list has a uniqueness annotation in its type (a
/// malformed entry is checked as a whole, as before).
[[nodiscard]] bool xae_params_have_unique_p(auto ps) {
  if (!al_is_pair(ps)) {
    return xae_type_has_unique_p(ps);
  } else if (al_is_pair(al_head(ps)) &&
    al_is_sym(al_head(al_head(ps))) &&
    al_is_pair(al_tail(al_head(ps)))) {
    return (xae_type_has_unique_p(al_tail(al_head(ps))) || xae_params_have_unique_p(al_tail(ps)));
  } else {
    return (xae_type_has_unique_p(al_head(ps)) || xae_params_have_unique_p(al_tail(ps)));
  }
}

/// Element walk of xae-type-has-unique-p; with `eff-ok` an effect-argument element (a user type's `!e` slot) is skipped.
[[nodiscard]] bool xae_type_list_has_unique_p(auto xs, bool eff_ok) {
  if (!al_is_pair(xs)) {
    return xae_type_has_unique_p(xs);
  } else if (eff_ok && al_truthy(xae_eff_arg_shape_p(al_head(xs)))) {
    return xae_type_list_has_unique_p(al_tail(xs), eff_ok);
  } else if (xae_type_has_unique_p(al_head(xs))) {
    return true;
  } else {
    return xae_type_list_has_unique_p(al_tail(xs), eff_ok);
  }
}

/// Rejects a uniqueness annotation in a trait method signature: a trait method is dispatched, so no impl could
/// honour the affine ownership transfer the annotation promises.
[[nodiscard]] bool xae_trait_chk_unique(auto params, auto ret, std::string mlow, std::string tname) {
  if (xae_params_have_unique_p(params) || xae_type_has_unique_p(ret)) {
    return al_truthy(xae_raise(al_cat("Trait error: uniqueness annotation ! is not supported in the signature of method ", mlow, " of trait ", tname)));
  } else {
    return true;
  }
}

/// Recognizes the def spellings accepted for an impl method clause.
[[nodiscard]] bool xae_impl_def_head_p(auto hd) {
  return (al_is_sym(hd) &&
    (!al_is_null(hd)) &&
    al_truthy([&]() -> AlVal {
      const auto s = al_string_downcase(al_str(hd));
      return (al_equal(s, "def") ||
        al_equal(s, "def-") ||
        al_equal(s, "defun") ||
        al_equal(s, "defun-local"));
    }()));
}

/// Rejects an impl method whose parameter count differs from the trait signature.
[[nodiscard]] AlVal xae_impl_chk_arity(auto params, auto rec, std::string mlow, std::string tname, std::string ty) {
  const auto n = xae_proper_list_len_loop(params, int64_t{0});
  if (n == al_at_c<5>(rec)) {
    return true;
  } else {
    return xae_raise(al_cat("Impl error: method ", mlow, " of trait ", tname, " for ", ty, " has the wrong parameter count (takes ", al_str(n), ", trait declares ", al_str(al_at_c<5>(rec)), ")"));
  }
}

/// Tests whether every list in a worklist of type annotation trees is proper: the alias expander walks nested lists
/// with car/cdr, so an unvalidated annotation holding a dotted pair anywhere must not reach it.
[[nodiscard]] bool xae_type_tree_proper_p(auto stk) {
  if (!al_is_pair(stk)) {
    return true;
  } else if (!al_is_pair(al_head(stk))) {
    return xae_type_tree_proper_p(al_tail(stk));
  } else if (xae_proper_list_len_loop(al_head(stk), int64_t{0}) < int64_t{0}) {
    return false;
  } else {
    return xae_type_tree_proper_p(al_append(al_head(stk), al_tail(stk)));
  }
}

/// Recognizes a `(struct X)` reference, the spelling alias expansion writes for a struct type.
[[nodiscard]] bool xae_struct_ref_type_p(auto ty) {
  return (al_is_pair(ty) &&
    al_is_sym(al_head(ty)) &&
    (!al_is_null(al_head(ty))) &&
    al_equal(al_string_downcase(al_str(al_head(ty))), "struct") &&
    al_is_pair(al_tail(ty)) &&
    al_is_null(al_tail(al_tail(ty))) &&
    al_is_sym(al_head(al_tail(ty))) &&
    (!al_is_null(al_head(al_tail(ty)))));
}

/// Replaces every `(struct X)` reference inside a type expression with `X`, as the compiler's xa-tr-unstruct does
/// before it compares signature types (a dotted tail is kept as it is).
[[nodiscard]] AlVal xae_type_unstruct(auto ty) {
  if (xae_struct_ref_type_p(ty)) {
    return al_head(al_tail(ty));
  } else if (al_is_pair(ty)) {
    return xae_type_unstruct_list(ty, nullptr);
  } else {
    return ty;
  }
}

/// Spine walk of xae-type-unstruct over the elements of one type expression.
[[nodiscard]] AlVal xae_type_unstruct_list(auto xs, auto acc) {
  if (al_is_pair(xs)) {
    return xae_type_unstruct_list(al_tail(xs), al_cons(xae_type_unstruct(al_head(xs)), acc));
  } else {
    return xae_rev_onto(acc, xs);
  }
}

/// Alias-expanded, struct-unwrapped and refinement-stripped form of one side of an impl signature check, the type the
/// compiler's xa-tr-exp-ty gives it after desugaring refinements into contracts, with record fields in canonical key
/// order (records are field-order insensitive). A malformed annotation comes back unexpanded (the expander leaves it
/// to validation). The variables of `tpset` (a parameterized impl's own) shadow aliases of the same name, as in the
/// compiler.
[[nodiscard]] AlVal xae_impl_sig_type(auto texpr, auto smap, auto tpset) {
  return xae_t15_canon_ty(
    xae_t12_unrefine(
      xae_type_unstruct(xae_expand_type(texpr, smap, tpset, AlMap{}, AlMap{})),
      smap
    )
  );
}

/// Rejects an impl parameter or return type that is not the trait signature type with the type parameter bound
/// to the impl's concrete type. Both sides are compared as the compiler's xa-tr-ty-key compares them, by the
/// case-insensitive structure of their alias-expanded, struct-unwrapped forms: aliases and `(struct X)` spellings
/// agree, while a different type and a malformed one (`(fn i64 str)`, `(fn i64)`, `(list Bogus 1 2)`, `(1 2)`, an
/// annotation holding a dotted pair) never equal the validated trait type and are the compiler's mismatch, reported
/// before any later parameter validation. An alias arity error in the annotation is raised by the expansion, as
/// in the compiler. `pre` names the offending position and `verb` carries the compiler's wording for it. Wave-T11
/// makes positively occurring effect arguments covariant: an impl return may narrow the trait's effects and an impl
/// parameter may widen them (xae-ty-flows-p), so only the unsound direction is the mismatch. As in the compiler, the
/// trait type is alias-expanded with its own parameter shadowing aliases before the target is substituted, and the
/// impl's variables `btp` shadow aliases on the impl side.
[[nodiscard]] AlVal xae_impl_chk_type(auto actual, auto expected, std::string pre, std::string verb, std::string tname, std::string ty, std::string tp, auto tysym, auto smap, bool is_ret, auto btp) {
  const auto want = xae_impl_sig_type(
    xae_subst_tparam(
      xae_expand_type(
        xae_t15r_strip_refine(expected, smap, al_put(AlMap{}, tp, true)),
        smap,
        al_put(AlMap{}, tp, true),
        AlMap{},
        AlMap{}
      ),
      tp,
      tysym
    ),
    smap,
    btp
  );
  if (xae_type_tree_proper_p(al_list(actual)) &&
    al_truthy([&]() -> AlVal {
      const auto got = xae_impl_sig_type(xae_t15r_strip_refine(actual, smap, btp), smap, btp);
      if (is_ret) {
        return xae_ty_flows_p(got, want, smap);
      } else {
        return xae_ty_flows_p(want, got, smap);
      }
    }())) {
    return true;
  } else {
    return xae_raise(al_cat("Impl error: ", pre, " of trait ", tname, " for ", ty, " ", verb, " ", xae_format_sexp(want), ", got ", xae_format_sexp(actual)));
  }
}

/// Checks each parameter type of an impl method against the substituted trait signature in declaration order.
/// A `(name type pred)` entry is an inline parameter refinement (Wave-T11): its type is checked here and the
/// predicate becomes a `requires` of the lowered method, exactly as it does on a plain typed `def`.
[[nodiscard]] AlVal xae_impl_chk_param_types(auto ps, auto sigs, std::string mlow, std::string tname, std::string ty, std::string tp, auto tysym, auto smap, auto btp) {
  if ((!al_is_pair(ps)) || (!al_is_pair(sigs))) {
    return true;
  } else if ((!al_is_pair(al_head(ps))) ||
    (!(al_truthy([&]() -> AlVal {
      const auto pn = xae_proper_list_len_loop(al_head(ps), int64_t{0});
      return ((pn == int64_t{2}) || ((pn == int64_t{3}) && al_is_pair(al_nth(int64_t{2}, al_head(ps)))));
    }()))) ||
    (!al_is_sym(al_head(al_head(ps)))) ||
    al_is_null(al_head(al_head(ps)))) {
    return xae_raise(al_cat("Impl error: method ", mlow, " of trait ", tname, " for ", ty, " requires typed parameters"));
  } else {
    (void)(xae_impl_chk_type(
      al_head(al_tail(al_head(ps))),
      al_head(al_tail(al_head(sigs))),
      al_cat("parameter ", al_string_downcase(al_str(al_head(al_head(ps)))), " of method ", mlow),
      "must have type",
      tname,
      ty,
      tp,
      tysym,
      smap,
      false,
      btp
    ));
    return xae_impl_chk_param_types(
      al_tail(ps),
      al_tail(sigs),
      mlow,
      tname,
      ty,
      tp,
      tysym,
      smap,
      btp
    );
  }
}

/// Tests whether a parameter list binds the name `result`, the name contracts give the return value: a trait or impl
/// method parameter so named would be read by every `ensures` clause instead of the return value.
[[nodiscard]] bool xae_params_bind_result_p(auto ps) {
  if (!al_is_pair(ps)) {
    return false;
  } else if (al_is_sym(al_head(ps)) &&
    (!al_is_null(al_head(ps))) &&
    al_equal(al_string_downcase(al_str(al_head(ps))), "result")) {
    return true;
  } else if (al_is_pair(al_head(ps)) &&
    al_is_sym(al_head(al_head(ps))) &&
    (!al_is_null(al_head(al_head(ps)))) &&
    al_equal(al_string_downcase(al_str(al_head(al_head(ps)))), "result")) {
    return true;
  } else {
    return xae_params_bind_result_p(al_tail(ps));
  }
}

/// Positional `let` bindings carrying a trait method's parameters onto one impl's: `(x n)` binds the trait's name
/// `x` to the impl parameter `n` in the same slot. Slots whose names agree, and `result`, need no binding.
[[nodiscard]] AlVal xae_trait_ctr_binds(auto tps, auto ips, auto acc) {
  if ((!al_is_pair(tps)) || (!al_is_pair(ips))) {
    return al_reverse(acc);
  } else {
    const auto tq = al_head(tps);
    const auto iq = al_head(ips);
    const auto tn = al_if((al_is_pair(tq) && al_is_sym(al_head(tq)) && (!al_is_null(al_head(tq)))), [&]() { return al_head(tq); }, [&]() { return nullptr; });
    const auto in = al_if((al_is_pair(iq) && al_is_sym(al_head(iq)) && (!al_is_null(al_head(iq)))), [&]() { return al_head(iq); }, [&]() { return nullptr; });
    return xae_trait_ctr_binds(
      al_tail(tps),
      al_tail(ips),
      [&]() -> AlVal {
        if (al_is_null(tn) ||
          al_is_null(in) ||
          al_equal(al_string_downcase(al_str(tn)), al_string_downcase(al_str(in))) ||
          al_equal(al_string_downcase(al_str(tn)), "result")) {
          return acc;
        } else {
          return al_cons(al_list(tn, in), acc);
        }
      }()
    );
  }
}

/// Wraps each contract predicate in the `let` of `binds` (when there is any).
[[nodiscard]] AlVal xae_trait_wrap_preds(auto ps, auto binds, auto acc) {
  if (!al_is_pair(ps)) {
    return al_reverse(acc);
  } else {
    return xae_trait_wrap_preds(
      al_tail(ps),
      binds,
      al_cons(al_if(al_is_null(binds), [&]() { return al_head(ps); }, [&]() { return al_list(al_sym("let"), binds, al_head(ps)); }), acc)
    );
  }
}

/// The predicates of every `requires` (kind "requires") or `ensures` clause of a trait method, in order, each in
/// scope of the trait's parameter names bound to the impl's: capture-free by construction, the meaning the
/// compiler and alien-lean's capture-avoiding substitution give the same contract.
[[nodiscard]] AlVal xae_trait_ctr_preds(auto cs, std::string kind, auto binds, auto acc) {
  if (!al_is_pair(cs)) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(cs)) &&
    al_is_sym(al_head(al_head(cs))) &&
    al_equal(al_string_downcase(al_str(al_head(al_head(cs)))), kind)) {
    return xae_trait_ctr_preds(
      al_tail(cs),
      kind,
      binds,
      xae_rev_append(xae_trait_wrap_preds(al_tail(al_head(cs)), binds, nullptr), acc)
    );
  } else {
    return xae_trait_ctr_preds(al_tail(cs), kind, binds, acc);
  }
}

/// Rejects an impl whose return does not carry exactly the signature predicate of the trait method's return, as the
/// compiler's signature check does: a plain two-element `-> (T pred)` predicate is part of a method signature, never
/// carried onto an impl, so an impl declared `-> T` was accepted with the trait's predicate silently dropped, and an impl
/// declared `-> (i64 (> result 0))` against a trait's `-> i64` or `-> Even` was accepted though every compiled build
/// refuses it. A refinement (`-> Even`, `-> (i64 r (> r 0))`) is an `ensures`, never part of the signature. The trait's
/// return is read in the trait's own type scope, where its parameter `a` never names a refined alias `A`.
[[nodiscard]] AlVal xae_impl_chk_ret_pred(auto rawret, auto tret, std::string mlow, std::string tname, std::string ty, std::string tp, auto tysym, auto smap, auto btp) {
  if (al_equal(xae_t12_sig_pred(rawret, smap, btp), xae_t12_sig_pred(tret, smap, al_put(btp, tp, true)))) {
    return true;
  } else {
    return xae_raise(al_cat("Impl error: method ", mlow, " of trait ", tname, " for ", ty, " must return ", xae_format_sexp(xae_subst_tparam(tret, tp, tysym)), ", got ", xae_format_sexp(rawret)));
  }
}

/// The predicate a `->` return keeps in a method signature: that of the plain two-element Wave-T11 `(T pred)` shape,
/// nil for a refinement the compiler carries as an `ensures` instead (`xae-t12-trait-ret`) and for any other return.
[[nodiscard]] AlVal xae_t12_sig_pred(auto rawret, auto smap, auto tpset) {
  if (al_is_null(xae_t12_trait_ret(rawret, smap, tpset))) {
    return al_tail(xae_split_ret_refinement_tp(rawret, smap, tpset));
  } else {
    return nullptr;
  }
}

/// Rejects an impl method parameter named like a function the trait's carried `requires` / `ensures` clauses call, or
/// like any other free name they read, with the compiler's diagnostic (`xa-tr-chk-ctr-capture`): the clauses run inside
/// the impl, where that parameter shadows the name, so a trait method refined with `Even` (or written `(requires (even-p
/// y))` or `(requires (funcall even-p y))`) reached an impl parameter `even-p` instead. A trait parameter's name is
/// exempt: the carried clause rebinds it to the impl argument in its slot.
[[nodiscard]] AlVal xae_trait_chk_ctr_capture(auto cs, auto tps, auto ips, std::string mlow, std::string tname, std::string ty, auto smap) {
  const auto tset = xae_t12_fv_add_names(tps, AlMap{});
  const auto iset = xae_t12_fv_add_names(ips, AlMap{});
  const auto hit = xae_trait_capture_hit(cs, tset, iset, smap, false);
  const auto vhit = al_if(al_is_null(hit), [&]() { return xae_trait_capture_hit(cs, tset, iset, smap, true); }, [&]() { return nullptr; });
  if (al_is_null(hit) && al_is_null(vhit)) {
    return true;
  } else {
    return xae_raise(al_cat("Impl error: a contract of method ", mlow, " of trait ", tname, " carried onto its impl for ", ty, (al_is_null(hit) ? " references " : " calls "), al_if(al_is_null(hit), [&]() { return vhit; }, [&]() { return hit; }), ", which an impl parameter of the same name shadows there; rename that parameter"));
  }
}

/// First function name a `requires` / `ensures` clause of `cs` calls (or, with `refs`, first free name it calls or reads)
/// that `iset` binds and `tset` does not, or nil.
[[nodiscard]] AlVal xae_trait_capture_hit(auto cs, auto tset, auto iset, auto smap, bool refs) {
  if (!al_is_pair(cs)) {
    return nullptr;
  } else if (al_is_pair(al_head(cs)) &&
    al_is_sym(al_head(al_head(cs))) &&
    (!al_is_null(al_head(al_head(cs)))) &&
    al_truthy([&]() -> AlVal {
      const auto h = al_string_downcase(al_str(al_head(al_head(cs))));
      return (al_equal(h, "requires") || al_equal(h, "ensures"));
    }())) {
    const auto ns = al_if(refs, [&]() { return xae_t12_free_refs(al_tail(al_head(cs)), smap, AlMap{}); }, [&]() { return xae_t12_hy_heads(al_tail(al_head(cs)), smap, AlMap{}); });
    const auto hit = xae_trait_capture_key(al_map_keys(ns), tset, iset);
    if (al_is_null(hit)) {
      return xae_trait_capture_hit(al_tail(cs), tset, iset, smap, refs);
    } else {
      return hit;
    }
  } else {
    return xae_trait_capture_hit(al_tail(cs), tset, iset, smap, refs);
  }
}

/// First key of `ks` that `iset` binds and `tset` does not, or nil.
[[nodiscard]] AlVal xae_trait_capture_key(auto ks, auto tset, auto iset) {
  if (!al_is_pair(ks)) {
    return nullptr;
  } else if (al_has(iset, al_head(ks)) && (!(al_has(tset, al_head(ks))))) {
    return al_head(ks);
  } else {
    return xae_trait_capture_key(al_tail(ks), tset, iset);
  }
}

/// Builds the closure of one `(def m ((x T) ...) -> R body ...)` impl clause after checking it against the trait
/// signature, giving it the same runtime parameter and return guards an ordinary typed def gets. `btp` is the type
/// scope of a parameterized impl's type parameters (and a default body's trait parameter). Its declared effects must
/// equal the trait method's as a set (compiler parity; covariance applies to effect type arguments only). Its own
/// `requires`/`ensures`/`decreases` clauses are split off like a def's, and the trait's contracts (renamed onto the
/// impl's parameters) precede them, so `--check-contracts` checks an impl exactly as the compiler does.
[[nodiscard]] AlVal xae_impl_build_method(auto dform, auto rec, std::string tname, std::string ty, auto tysym, std::string tp, auto btp, auto genv) {
  const auto n = xae_proper_list_len_loop(dform, int64_t{0});
  if ((n < int64_t{4}) || (!xae_impl_def_head_p(al_head(dform)))) {
    return xae_raise(al_cat("Impl error: impl of trait ", tname, " for ", ty, " expects (def <method> ((x T) ...) -> R body ...)"));
  } else {
    const auto hdr = al_head(al_tail(dform));
    const auto params = al_nth(int64_t{2}, dform);
    const auto after = al_tail(al_tail(al_tail(dform)));
    const auto mlow = al_at_c<0>(rec);
    if ((!al_is_sym(hdr)) || al_is_null(hdr)) {
      return xae_raise(al_cat("Impl error: impl method of trait ", tname, " for ", ty, " must have a plain name"));
    } else if (!(al_equal(xae_base_name(al_string_downcase(al_str(hdr))), xae_base_name(mlow)))) {
      return xae_raise(al_cat("Impl error: expected method ", mlow, " of trait ", tname));
    } else if (xae_params_bind_result_p(params)) {
      return xae_raise(al_cat("Impl error: method ", mlow, " of trait ", tname, " for ", ty, " may not name a parameter result (result names the return value in contracts)"));
    } else if (!(al_is_pair(after) &&
      al_is_sym(al_head(after)) &&
      al_equal(al_string_downcase(al_str(al_head(after))), "->") &&
      al_is_pair(al_tail(after)) &&
      al_is_pair(al_tail(al_tail(after))))) {
      return xae_raise(al_cat("Impl error: method ", mlow, " of trait ", tname, " for ", ty, " requires a -> return type and a body"));
    } else {
      const auto smap = xae_genv_structs(genv);
      const auto rawret = al_head(al_tail(after));
      const auto rpair = xae_split_ret_refinement(rawret, smap, btp);
      const auto ret = al_head(rpair);
      const auto rpred = al_tail(rpair);
      const auto rem = xae_split_defun_cap(al_tail(al_tail(after)), AlMap{});
      const auto cinfo = xae_split_contracts_loop(rem, nullptr, nullptr, nullptr);
      const auto body = al_at_c<3>(cinfo);
      const auto binds = xae_trait_ctr_binds(al_at_c<1>(rec), params, nullptr);
      const auto tctrs = al_if((al_len(rec) >= int64_t{7}), [&]() { return al_at_c<6>(rec); }, [&]() { return nullptr; });
      [[maybe_unused]] const auto _cc = xae_trait_chk_ctr_capture(tctrs, al_at_c<1>(rec), params, mlow, tname, ty, smap);
      const auto treqs = xae_trait_ctr_preds(tctrs, "requires", binds, nullptr);
      const auto tens = xae_trait_ctr_preds(tctrs, "ensures", binds, nullptr);
      [[maybe_unused]] const auto _ar = xae_impl_chk_arity(params, rec, mlow, tname, ty);
      [[maybe_unused]] const auto _pt = xae_impl_chk_param_types(params, al_at_c<1>(rec), mlow, tname, ty, tp, tysym, smap, btp);
      [[maybe_unused]] const auto _rt = xae_impl_chk_type(
        ret,
        al_head(xae_split_ret_refinement(al_at_c<2>(rec), smap, btp)),
        al_cat("method ", mlow),
        "must return",
        tname,
        ty,
        tp,
        tysym,
        smap,
        true,
        btp
      );
      [[maybe_unused]] const auto _r2 = xae_impl_chk_ret_pred(rawret, al_at_c<2>(rec), mlow, tname, ty, tp, tysym, smap, btp);
      [[maybe_unused]] const auto _ec = al_if(xae_eff_same_p(xae_defun_cap_spec(al_tail(al_tail(after))), al_at_c<3>(rec)), [&]() { return true; }, [&]() { return xae_raise(al_cat("Impl error: method ", mlow, " of trait ", tname, " for ", ty, " declares effects that differ from the trait")); });
      const auto pinfo = xae_parse_params_with_reqs(params, "impl method", smap, btp, AlMap{});
      [[maybe_unused]] const auto _rv = al_if((al_at_c<2>(pinfo) >= int64_t{0}), [&]() { return xae_raise(al_cat("Impl error: method ", mlow, " of trait ", tname, " cannot take &rest parameters")); }, [&]() { return true; });
      const auto reqs = al_append(al_at_c<1>(pinfo), al_append(treqs, al_at_c<0>(cinfo)));
      const auto ens = al_append(tens, al_append(al_at_c<1>(cinfo), al_if(al_is_null(rpred), [&]() { return nullptr; }, [&]() { return al_list(rpred); })));
      const auto decs = al_at_c<2>(cinfo);
      [[maybe_unused]] const auto _bv = xae_validate_exprs_types(body, smap, btp, AlMap{});
      [[maybe_unused]] const auto _qv = xae_validate_exprs_types(reqs, smap, btp, AlMap{});
      [[maybe_unused]] const auto _ev = xae_validate_exprs_types(ens, smap, btp, AlMap{});
      [[maybe_unused]] const auto _dv = xae_validate_exprs_types(decs, smap, btp, AlMap{});
      const auto sh0 = xae_xat_shadow_params(params, AlMap{}, btp, smap);
      [[maybe_unused]] const auto _au = xae_xat_audit_def_parts(
        body,
        reqs,
        ens,
        decs,
        sh0,
        xae_xat_decl_tyname(ret, btp, smap),
        smap,
        false
      );
      return xae_make_clo_trc(
        al_at_c<0>(pinfo),
        body,
        al_if((al_len(btp) == int64_t{0}), [&]() { return nullptr; }, [&]() { return al_list(al_cons(al_sym("__xa_tscope"), al_cons(btp, AlMap{}))); }),
        genv,
        mlow,
        reqs,
        ens,
        decs,
        xae_opt_pts(xae_params_ptypes(params, btp, smap)),
        xae_ret_marker(ret, btp, smap),
        int64_t{-1},
        xae_caps_spec_mask(xae_defun_cap_spec(al_tail(al_tail(after))), AlMap{}, true)
      );
    }
  }
}

/// Builds the method-name set of an impl and defines each method closure in the global binding map, rejecting
/// unknown method names and duplicate definitions.
[[nodiscard]] std::tuple<AlVal, AlVal> xae_impl_methods_loop(auto dfs, auto trec, std::string tname, std::string ty, auto tysym, std::string tp, auto btp, auto genv, auto acc) {
  if (al_is_null(dfs)) {
    return std::make_tuple(acc, genv);
  } else if (!al_is_pair(dfs)) {
    return xae_raise(al_cat("Impl error: malformed impl of trait ", tname, " for ", ty));
  } else {
    const auto dform = al_head(dfs);
    const auto mraw = [&]() -> AlVal {
      if (al_is_pair(dform) &&
        al_is_pair(al_tail(dform)) &&
        al_is_sym(al_head(al_tail(dform))) &&
        (!al_is_null(al_head(al_tail(dform))))) {
        return al_string_downcase(al_str(al_head(al_tail(dform))));
      } else {
        return "";
      }
    }();
    const auto rec = al_if(al_equal(mraw, ""), [&]() { return nullptr; }, [&]() { return xae_trait_method_rec(al_at_c<2>(trec), mraw); });
    const auto mnm = al_if(al_is_null(rec), [&]() { return mraw; }, [&]() { return al_at_c<0>(rec); });
    if (al_equal(mraw, "")) {
      return xae_raise(al_cat("Impl error: malformed method clause in impl of trait ", tname, " for ", ty));
    } else if (al_is_null(rec)) {
      return xae_raise(al_cat("Impl error: trait ", tname, " has no method ", mraw));
    } else if (al_has(acc, al_sym(mnm))) {
      return xae_raise(al_cat("Impl error: duplicate method ", mnm, " in impl of trait ", tname, " for ", ty));
    } else {
      const auto clo = xae_impl_build_method(dform, rec, tname, ty, tysym, tp, btp, genv);
      return xae_impl_methods_loop(
        al_tail(dfs),
        trec,
        tname,
        ty,
        tysym,
        tp,
        btp,
        xae_env_define_global(
          al_sym(xae_xat_impl_name(tname, ty, mnm)),
          clo,
          xae_env_define_global(xae_impl_fn_sym(tname, ty, mnm), clo, genv)
        ),
        al_put(acc, al_sym(mnm), true)
      );
    }
  }
}

/// Substitutes the trait's type parameter inside the type of every `(name type)` parameter (never inside a name).
[[nodiscard]] AlVal xae_subst_param_types(auto ps, std::string tp, auto tysym, auto acc) {
  if (!al_is_pair(ps)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(ps);
    return xae_subst_param_types(
      al_tail(ps),
      tp,
      tysym,
      al_cons(al_if((al_is_pair(p) && al_is_pair(al_tail(p))), [&]() { return al_cons(al_head(p), al_cons(xae_subst_tparam(al_head(al_tail(p)), tp, tysym), al_tail(al_tail(p)))); }, [&]() { return p; }), acc)
    );
  }
}

/// The impl clause a trait's default method stands for at one impl: `(def m <params> -> <ret> [eff] body ...)` with
/// the trait's type parameter bound to the impl target in its signature.
[[nodiscard]] AlVal xae_trait_default_form(auto rec, std::string tp, auto tysym) {
  const auto dflt = al_at_c<7>(rec);
  return al_append(al_list(
    al_sym("def"),
    al_sym(al_at_c<0>(rec)),
    xae_subst_param_types(al_at_c<1>(rec), tp, tysym, nullptr),
    al_sym("->"),
    xae_subst_tparam(al_at_c<2>(rec), tp, tysym)
  ), al_append(al_at_c<0>(dflt), al_at_c<1>(dflt)));
}

/// Inherits every default method an impl omits: each is built as the impl's own clause (same checks, guards and
/// published names), and a method the impl defines overrides its default.
[[nodiscard]] std::tuple<AlVal, AlVal> xae_impl_fill_defaults(auto ms, std::string tname, std::string ty, auto tysym, std::string tp, auto btp, auto genv, auto tbl) {
  if (!al_is_pair(ms)) {
    return std::make_tuple(tbl, genv);
  } else {
    const auto rec = al_head(ms);
    const auto mnm = al_at_c<0>(rec);
    if (al_has(tbl, al_sym(mnm)) || (al_len(rec) < int64_t{8}) || (!al_is_vec(al_at_c<7>(rec)))) {
      return xae_impl_fill_defaults(al_tail(ms), tname, ty, tysym, tp, btp, genv, tbl);
    } else {
      const auto clo = xae_impl_build_method(
        xae_t21n_default_form(rec, tp, tysym, tname, ty, xae_genv_structs(genv)),
        rec,
        tname,
        ty,
        tysym,
        tp,
        al_put(btp, tp, true),
        genv
      );
      return xae_impl_fill_defaults(
        al_tail(ms),
        tname,
        ty,
        tysym,
        tp,
        btp,
        xae_env_define_global(
          al_sym(xae_xat_impl_name(tname, ty, mnm)),
          clo,
          xae_env_define_global(xae_impl_fn_sym(tname, ty, mnm), clo, genv)
        ),
        al_put(tbl, al_sym(mnm), true)
      );
    }
  }
}

/// True when every method of a trait carries a default body, so an impl block may define none of them.
[[nodiscard]] bool xae_trait_all_default_p(auto ms) {
  if (!al_is_pair(ms)) {
    return true;
  } else if ((al_len(al_head(ms)) >= int64_t{8}) && al_is_vec(al_at_c<7>(al_head(ms)))) {
    return xae_trait_all_default_p(al_tail(ms));
  } else {
    return false;
  }
}

/// Rejects an impl whose target lacks an impl of a direct supertrait (each supertrait impl is itself checked against
/// its own supertraits, so the whole chain holds).
[[nodiscard]] bool xae_impl_chk_supers(auto sups, std::string tname, std::string ty, auto smap) {
  if (!al_is_pair(sups)) {
    return true;
  } else if (al_is_null(xae_trait_resolve_name(al_head(sups), ty, smap))) {
    return al_truthy(xae_raise(al_cat("Impl error: impl of trait ", tname, " for ", ty, " requires an impl of supertrait ", al_head(sups), " for ", ty)));
  } else {
    return xae_impl_chk_supers(al_tail(sups), tname, ty, smap);
  }
}

/// Records an impl whose supertraits must have impls once every top-level impl is registered (impls are evaluated in
/// source order, so the check is deferred to xae-impl-chk-pending and declaration order never matters).
[[nodiscard]] AlVal xae_impl_defer_supers(auto sups, std::string tname, std::string ty, auto smap) {
  if (!al_is_pair(sups)) {
    return smap;
  } else {
    return al_put(smap, al_sym("__xat_pending_sup"), al_cons(std::vector<AlVal>{tname, ty, sups}, al_map_get_or(smap, al_sym("__xat_pending_sup"), nullptr)));
  }
}

/// End-of-load supertrait audit over every deferred impl, in source order.
[[nodiscard]] bool xae_impl_chk_pending(auto ps, auto smap) {
  if (!al_is_pair(ps)) {
    return true;
  } else {
    (void)(xae_impl_chk_supers(
      al_at_c<2>(al_head(ps)),
      al_at_c<0>(al_head(ps)),
      al_at_c<1>(al_head(ps)),
      smap
    ));
    return xae_impl_chk_pending(al_tail(ps), smap);
  }
}

/// Picks elements from `xs` at 0-based indices `idxs` in order for index-mapped supertrait obligations.
// local
[[nodiscard]] AlVal xae_t15_pick_idxs(auto xs, auto idxs, auto acc) {
  if (!al_is_pair(idxs)) {
    return al_reverse(acc);
  } else {
    return xae_t15_pick_idxs(xs, al_tail(idxs), al_cons(xae_list_nth(xs, al_head(idxs)), acc));
  }
}

/// True when `want` is in `trs` or in the transitive supertraits of any trait in `trs`.
// local
[[nodiscard]] bool xae_t15_traits_cover_p(auto trs, std::string want, auto smap, int64_t depth) {
  if ((!al_is_pair(trs)) || (depth > int64_t{16})) {
    return false;
  } else if (al_equal(al_head(trs), want)) {
    return true;
  } else {
    const auto trec = xae_lookup_trait(al_head(trs), smap);
    const auto sups = al_if(((!al_is_null(trec)) && (al_len(trec) >= int64_t{4})), [&]() { return al_at_c<3>(trec); }, [&]() { return nullptr; });
    if (xae_t15_traits_cover_p(sups, want, smap, al_fx_add(depth, int64_t{1}))) {
      return true;
    } else {
      return xae_t15_traits_cover_p(al_tail(trs), want, smap, depth);
    }
  }
}

/// Expands non-variable type aliases on a single target expression while leaving impl variables intact.
// local
[[nodiscard]] AlVal xae_t15_expand_req_ty(auto ty, auto tpset, auto smap) {
  if (al_is_sym(ty) && (!al_is_null(ty)) && al_has(tpset, al_string_downcase(al_str(ty)))) {
    return ty;
  } else {
    return xae_expand_type(ty, smap, tpset, AlMap{}, AlMap{});
  }
}

/// Expands non-variable elements across a target tuple.
// local
[[nodiscard]] AlVal xae_t15_expand_req_tuple(auto xs, auto tpset, auto smap, auto acc) {
  if (!al_is_pair(xs)) {
    return al_reverse(acc);
  } else {
    return xae_t15_expand_req_tuple(
      al_tail(xs),
      tpset,
      smap,
      al_cons(xae_t15_expand_req_ty(al_head(xs), tpset, smap), acc)
    );
  }
}

/// True when every element of `xs` is a concrete symbol not in `tpset`.
// local
[[nodiscard]] bool xae_t15_all_conc_syms_p(auto xs, auto tpset) {
  if (!al_is_pair(xs)) {
    return true;
  } else if (al_is_sym(al_head(xs)) &&
    (!al_is_null(al_head(xs))) &&
    (!(al_has(tpset, al_string_downcase(al_str(al_head(xs))))))) {
    return xae_t15_all_conc_syms_p(al_tail(xs), tpset);
  } else {
    return false;
  }
}

/// Binds constructor pattern variables `vars` to argument types `args` in `sub`.
// local
[[nodiscard]] AlVal xae_t15_bind_pat_vars(auto vars, auto args, auto sub) {
  if ((!al_is_pair(vars)) || (!al_is_pair(args))) {
    return sub;
  } else {
    return xae_t15_bind_pat_vars(
      al_tail(vars),
      al_tail(args),
      al_put(sub, al_head(vars), al_head(args))
    );
  }
}

/// Matches a registered impl pattern tuple `epats` against `req`, returning `(values ok sub)`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t15_match_epats(auto epats, auto req, auto tpset, auto smap, auto sub) {
  if (al_is_null(epats) && al_is_null(req)) {
    return std::make_tuple(true, sub);
  } else if (al_is_null(epats) || al_is_null(req)) {
    return std::make_tuple(nullptr, sub);
  } else {
    const auto pat = al_head(epats);
    const auto k = al_at_c<0>(pat);
    const auto a = xae_t15_expand_req_ty(al_head(req), tpset, smap);
    if (al_eq(k, al_sym("var"))) {
      return xae_t15_match_epats(
        al_tail(epats),
        al_tail(req),
        tpset,
        smap,
        al_put(sub, al_at_c<1>(pat), a)
      );
    } else if (al_eq(k, al_sym("conc"))) {
      if (al_is_sym(a) &&
        (!al_is_null(a)) &&
        (!(al_has(tpset, al_string_downcase(al_str(a))))) &&
        al_equal(al_string_downcase(al_str(a)), al_at_c<1>(pat))) {
        return xae_t15_match_epats(al_tail(epats), al_tail(req), tpset, smap, sub);
      } else {
        return std::make_tuple(nullptr, sub);
      }
    } else if (al_eq(k, al_sym("ctor"))) {
      if (al_is_pair(a) &&
        al_truthy(xae_proper_list_p(a)) &&
        al_is_sym(al_head(a)) &&
        (!al_is_null(al_head(a))) &&
        al_equal(al_string_downcase(al_str(al_head(a))), al_at_c<1>(pat)) &&
        (xae_proper_list_len_loop(al_tail(a), int64_t{0}) == xae_proper_list_len_loop(al_at_c<2>(pat), int64_t{0}))) {
        return xae_t15_match_epats(
          al_tail(epats),
          al_tail(req),
          tpset,
          smap,
          xae_t15_bind_pat_vars(al_at_c<2>(pat), al_tail(a), sub)
        );
      } else {
        return std::make_tuple(nullptr, sub);
      }
    } else {
      return std::make_tuple(nullptr, sub);
    }
  }
}

/// Checks every trait in `trs` is entailed for single type `ty` under `tpset`/`cns`.
// local
[[nodiscard]] bool xae_t15_entail_ty_traits_p(auto trs, auto ty, auto tpset, auto cns, auto smap, int64_t depth) {
  if (!al_is_pair(trs)) {
    return true;
  } else if (xae_t15_entail_tuple_p(al_head(trs), al_list(ty), tpset, cns, smap, depth)) {
    return xae_t15_entail_ty_traits_p(al_tail(trs), ty, tpset, cns, smap, depth);
  } else {
    return false;
  }
}

/// Checks every element constraint `(var tr ...)` of a matched parameterized impl against `sub`.
// local
[[nodiscard]] bool xae_t15_entail_cns_p(auto ecns, auto sub, auto tpset, auto cns, auto smap, int64_t depth) {
  if (!al_is_pair(ecns)) {
    return true;
  } else if (xae_t15_entail_ty_traits_p(
    al_tail(al_head(ecns)),
    al_get(sub, al_head(al_head(ecns))),
    tpset,
    cns,
    smap,
    depth
  )) {
    return xae_t15_entail_cns_p(al_tail(ecns), sub, tpset, cns, smap, depth);
  } else {
    return false;
  }
}

/// Checks Wave-T11 parameterized impl element trait lists against constructor argument types.
// local
[[nodiscard]] bool xae_t15_entail_par_args_p(auto args, auto traits_list, auto tpset, auto cns, auto smap, int64_t depth) {
  if ((!al_is_pair(args)) || (!al_is_pair(traits_list))) {
    return true;
  } else if (xae_t15_entail_ty_traits_p(al_head(traits_list), al_head(args), tpset, cns, smap, depth)) {
    return xae_t15_entail_par_args_p(al_tail(args), al_tail(traits_list), tpset, cns, smap, depth);
  } else {
    return false;
  }
}

/// Searches T15 `__impl_pats` entries for a matching impl whose own element constraints hold under `tpset`/`cns`.
// local
[[nodiscard]] bool xae_t15_entail_pats_loop(auto entries, auto req, auto tpset, auto cns, auto smap, int64_t depth) {
  if (!al_is_pair(entries)) {
    return false;
  } else {
    const auto e = al_head(entries);
    const auto [ok, sub] = xae_t15_match_epats(al_at_c<1>(e), req, tpset, smap, AlMap{});
    if (al_truthy(ok) &&
      xae_t15_entail_cns_p(al_at_c<2>(e), sub, tpset, cns, smap, al_fx_add(depth, int64_t{1}))) {
      return true;
    } else {
      return xae_t15_entail_pats_loop(al_tail(entries), req, tpset, cns, smap, depth);
    }
  }
}

/// Lowercases concrete symbol elements into a list of strings for tuple-key lookup.
// local
[[nodiscard]] AlVal xae_t15_req_sym_strs(auto xs, auto acc) {
  if (!al_is_pair(xs)) {
    return al_reverse(acc);
  } else {
    return xae_t15_req_sym_strs(al_tail(xs), al_cons(al_string_downcase(al_str(al_head(xs))), acc));
  }
}

/// True when target tuple `req` implements trait `tr` under impl variables `tpset` and bounds `cns`.
// local
[[nodiscard]] bool xae_t15_entail_tuple_p(std::string tr, auto req, auto tpset, auto cns, auto smap, int64_t depth) {
  if ((depth > int64_t{16}) || (!al_is_pair(req))) {
    return false;
  } else if (al_is_null(al_tail(req))) {
    const auto ty = xae_t15_expand_req_ty(al_head(req), tpset, smap);
    if (al_is_sym(ty) && (!al_is_null(ty)) && al_has(tpset, al_string_downcase(al_str(ty)))) {
      return xae_t15_traits_cover_p(
        xae_tcon_traits_of(cns, al_string_downcase(al_str(ty))),
        tr,
        smap,
        int64_t{0}
      );
    } else if (al_is_sym(ty) && (!al_is_null(ty))) {
      return ((!(al_is_null(xae_trait_resolve_name(tr, al_string_downcase(al_str(ty)), smap)))) ||
        xae_t15_entail_pats_loop(
          al_map_get_or(smap, al_sym(al_cat("__impl_pats:", tr)), nullptr),
          al_list(ty),
          tpset,
          cns,
          smap,
          depth
        ));
    } else if (al_is_pair(ty) &&
      al_truthy(xae_proper_list_p(ty)) &&
      al_is_sym(al_head(ty)) &&
      (!al_is_null(al_head(ty)))) {
      const auto ctor = al_string_downcase(al_str(al_head(ty)));
      const auto par = al_get(smap, xae_impl_par_key(tr, ctor));
      if ((!al_is_null(par)) &&
        (xae_proper_list_len_loop(al_at_c<1>(par), int64_t{0}) == xae_proper_list_len_loop(al_tail(ty), int64_t{0})) &&
        xae_t15_entail_par_args_p(
          al_tail(ty),
          al_at_c<2>(par),
          tpset,
          cns,
          smap,
          al_fx_add(depth, int64_t{1})
        )) {
        return true;
      } else {
        return xae_t15_entail_pats_loop(
          al_map_get_or(smap, al_sym(al_cat("__impl_pats:", tr)), nullptr),
          al_list(ty),
          tpset,
          cns,
          smap,
          depth
        );
      }
    } else {
      return false;
    }
  } else {
    const auto ereq = xae_t15_expand_req_tuple(req, tpset, smap, nullptr);
    return ((xae_t15_all_conc_syms_p(ereq, tpset) &&
        (!(al_is_null(xae_lookup_impl(tr, xae_t15_tuple_key(xae_t15_req_sym_strs(ereq, nullptr)), smap))))) ||
      xae_t15_entail_pats_loop(
        al_map_get_or(smap, al_sym(al_cat("__impl_pats:", tr)), nullptr),
        ereq,
        tpset,
        cns,
        smap,
        depth
      ));
  }
}

/// Checks all index-mapped supertrait obligations of one Wave-T15 impl.
// local
[[nodiscard]] bool xae_t15_chk_pending_supers(auto smaps, std::string tname, auto targets, auto tpset, auto cns, auto smap) {
  if (!al_is_pair(smaps)) {
    return true;
  } else {
    const auto sm = al_head(smaps);
    const auto slow = al_head(sm);
    const auto req = xae_t15_pick_idxs(targets, al_tail(sm), nullptr);
    if (xae_t15_entail_tuple_p(slow, req, tpset, cns, smap, int64_t{0})) {
      return xae_t15_chk_pending_supers(al_tail(smaps), tname, targets, tpset, cns, smap);
    } else {
      return al_truthy(xae_raise(al_cat("Impl error: ", al_if(al_is_null(al_tail(req)), [&]() { return al_cat("type ", xae_format_sexp(al_head(req))); }, [&]() { return al_cat("types ", xae_format_sexp(req)); }), " must implement supertrait ", slow, " required by ", tname)));
    }
  }
}

/// Checks one associated type's declared trait bounds against the type an impl bound it to.
// local
[[nodiscard]] bool xae_t15_chk_one_abound(auto bnds, std::string anm, std::string tname, std::string key, auto bty, auto tpset, auto cns, auto smap) {
  if (!al_is_pair(bnds)) {
    return true;
  } else if (xae_t15_entail_tuple_p(al_head(bnds), al_list(bty), tpset, cns, smap, int64_t{0})) {
    return xae_t15_chk_one_abound(al_tail(bnds), anm, tname, key, bty, tpset, cns, smap);
  } else {
    return al_truthy(xae_raise(al_cat("Impl error: associated type ", anm, " of impl of trait ", tname, " for ", key, " is bound to ", xae_format_sexp(bty), ", which does not implement its bound ", al_head(bnds))));
  }
}

/// Checks all declared associated-type bounds for one Wave-T15 impl.
// local
[[nodiscard]] bool xae_t15_chk_pending_abounds(auto assocs, std::string tname, std::string key, auto abinds, auto tpset, auto cns, auto smap) {
  if (!al_is_pair(assocs)) {
    return true;
  } else {
    const auto a = al_head(assocs);
    const auto anm = al_at_c<0>(a);
    const auto bnds = al_at_c<1>(a);
    const auto bty = al_if(al_has(abinds, anm), [&]() { return al_get(abinds, anm); }, [&]() { return al_get(abinds, xae_base_name(anm)); });
    if (al_is_pair(bnds) && (!al_is_null(bty))) {
      (void)(xae_t15_chk_one_abound(bnds, anm, tname, key, bty, tpset, cns, smap));
    } else {
      (void)(true);
    }
    return xae_t15_chk_pending_abounds(al_tail(assocs), tname, key, abinds, tpset, cns, smap);
  }
}

/// End-of-load audit verifying index-mapped supertraits and associated-type bounds for every Wave-T15 impl.
[[nodiscard]] bool xae_t15_chk_pending(auto ps, auto smap) {
  if (!al_is_pair(ps)) {
    return true;
  } else {
    const auto p = al_head(ps);
    const auto tname = al_at_c<0>(p);
    const auto key = al_at_c<1>(p);
    const auto targets = al_at_c<2>(p);
    const auto tpset = al_at_c<3>(p);
    const auto cns = al_at_c<4>(p);
    const auto abinds = al_at_c<5>(p);
    const auto trec = al_at_c<6>(p);
    const auto smaps = al_if((al_len(trec) >= int64_t{7}), [&]() { return al_at_c<6>(trec); }, [&]() { return nullptr; });
    const auto assocs = xae_t15_trec_assocs(trec);
    (void)(xae_t15_chk_pending_supers(smaps, tname, targets, tpset, cns, smap));
    (void)(xae_t15_chk_pending_abounds(assocs, tname, key, abinds, tpset, cns, smap));
    return xae_t15_chk_pending(al_tail(ps), smap);
  }
}

/// Shared tail of plain and parameterized impls: method clauses, inherited defaults, completeness, then registration
/// of the method table (and of a parameterized impl's element constraints `par`) plus the deferred supertrait audit.
[[nodiscard]] std::tuple<AlVal, AlVal> xae_impl_finish(auto dfs, auto trec, std::string tname, std::string ty, auto tysym, auto btp, auto par, auto genv) {
  const auto smap = xae_genv_structs(genv);
  [[maybe_unused]] const auto _nm = al_if(((!al_is_pair(dfs)) && (!xae_trait_all_default_p(al_at_c<2>(trec)))), [&]() { return xae_raise(al_cat("Impl error: impl of trait ", tname, " for ", ty, " defines no methods")); }, [&]() { return true; });
  const auto [tbl, g1] = xae_impl_methods_loop(dfs, trec, tname, ty, tysym, al_at_c<1>(trec), btp, genv, AlMap{});
  const auto [tbl2, g2] = xae_impl_fill_defaults(
    al_at_c<2>(trec),
    tname,
    ty,
    tysym,
    al_at_c<1>(trec),
    btp,
    g1,
    tbl
  );
  [[maybe_unused]] const auto _cc = xae_impl_chk_complete(al_at_c<2>(trec), tbl2, tname, ty);
  const auto s2 = xae_impl_defer_supers(
    al_if((al_len(trec) >= int64_t{4}), [&]() { return al_at_c<3>(trec); }, [&]() { return nullptr; }),
    tname,
    ty,
    al_put(xae_genv_structs(g2), xae_impl_key(tname, ty), tbl2)
  );
  return std::make_tuple(al_sym(al_cat(tname, "/", ty)), xae_genv_with_structs(
    g2,
    al_if(al_is_null(par), [&]() { return s2; }, [&]() { return al_put(s2, xae_impl_par_key(tname, ty), par); })
  ));
}

/// Rejects an impl that omits any method the trait declares.
[[nodiscard]] AlVal xae_impl_chk_complete(auto ms, auto tbl, std::string tname, std::string ty) {
  if (!al_is_pair(ms)) {
    return true;
  } else if (!(al_has(tbl, al_sym(al_at_c<0>(al_head(ms)))))) {
    return xae_raise(al_cat("Impl error: impl of trait ", tname, " for ", ty, " is missing method ", al_at_c<0>(al_head(ms))));
  } else {
    return xae_impl_chk_complete(al_tail(ms), tbl, tname, ty);
  }
}

/// Evaluates an `(impl (Trait Type) (def m ...) ...)` declaration: validates the target type, rejects duplicate or
/// unknown traits, checks every method against the trait signature, and registers the impl for dispatch. The
/// parameterized `(impl ((a Ord) ...) (Trait (Ctor a ...)) ...)` shape is handled by xae-eval-impl-par. A structural
/// record target is rejected first, with the compiler's wording, whichever shape the impl has.
[[nodiscard]] AlVal xae_eval_impl(auto args, auto genv) {
  if (al_truthy([&]() -> AlVal {
    (void)(xae_t15r_chk_rec_targets(args, xae_genv_structs(genv)));
    return nullptr;
  }())) {
    return nullptr;
  } else if (al_truthy(xae_t18b_impl_needs_p(args, xae_genv_structs(genv)))) {
    return xae_t18b_eval_impl(args, genv);
  } else if (al_truthy(xae_t15_impl_needs_mp_p(args, xae_genv_structs(genv)))) {
    return xae_t15_eval_impl(args, genv);
  } else if (xae_impl_par_form_p(args) &&
    (!(xae_impl_plain_hdr_p(al_head(args), xae_genv_structs(genv))))) {
    return xae_eval_impl_par(args, genv);
  } else if ((!al_is_pair(args)) ||
    (!al_truthy(xae_proper_list_p(args))) ||
    (!al_is_pair(al_head(args))) ||
    (!(xae_proper_list_len_loop(al_head(args), int64_t{0}) == int64_t{2})) ||
    (!al_is_sym(al_head(al_head(args)))) ||
    al_is_null(al_head(al_head(args)))) {
    return xae_raise("Impl error: expected (impl (Trait Type) (def method ((x Type) ...) -> R body ...) ...)");
  } else {
    const auto smap = xae_genv_structs(genv);
    const auto tname = al_string_downcase(al_str(al_head(al_head(args))));
    const auto tysym = al_head(al_tail(al_head(args)));
    const auto tyok = (al_is_sym(tysym) && (!al_is_null(tysym)));
    const auto ty = al_if(al_truthy(tyok), [&]() { return al_string_downcase(al_str(tysym)); }, [&]() { return ""; });
    const auto trec = xae_lookup_trait(tname, smap);
    if (al_is_null(trec)) {
      return xae_raise(al_cat("Impl error: unknown trait ", tname));
    } else if (!al_truthy(tyok)) {
      return xae_raise(al_cat("Impl error: invalid target type ", xae_format_sexp(tysym), " for trait ", tname));
    } else if (!(xae_impl_target_ok_p(ty, smap))) {
      return xae_raise(al_cat("Impl error: invalid target type ", ty, " for trait ", tname));
    } else if (!(al_is_null(xae_lookup_impl(tname, ty, smap)))) {
      return xae_raise(al_cat("Impl error: duplicate impl of trait ", tname, " for ", ty));
    } else {
      return xae_impl_finish(al_tail(args), trec, tname, ty, tysym, AlMap{}, nullptr, genv);
    }
  }
}

/// Recognizes a parameterized impl using the shared Section 2.2 rule: the second element is a proper list
/// whose head is a symbol whose base name is none of def/defun/def-/defun-local and is not a keyword.
[[nodiscard]] bool xae_impl_par_form_p(auto args) {
  return al_truthy(xae_t15_impl_par_form_p(args));
}

/// Recognizes a plain `(KnownTrait Type)` impl header, so a malformed plain impl whose first method clause happens to
/// look like a `(Trait (Ctor a))` header still reports the plain impl's own diagnostic.
[[nodiscard]] bool xae_impl_plain_hdr_p(auto h, auto smap) {
  return (al_is_pair(h) &&
    (xae_proper_list_len_loop(h, int64_t{0}) == int64_t{2}) &&
    al_is_sym(al_head(h)) &&
    (!al_is_null(al_head(h))) &&
    al_is_sym(al_head(al_tail(h))) &&
    (!al_is_null(al_head(al_tail(h)))) &&
    (!(al_is_null(xae_lookup_trait(al_string_downcase(al_str(al_head(h))), smap)))));
}

/// Kind and type-argument count of a parameterized impl's type constructor: list, vec, pvec, the option `?` and pair
/// are built in (the compiler's `xa-tr-ctor-arity`), any other name must be a declared generic struct or data type;
/// (values "" 0) when it is none of them.
[[nodiscard]] std::tuple<AlVal, AlVal> xae_impl_par_ctor(std::string ctor, auto smap) {
  if (al_equal(ctor, "list") ||
    al_equal(ctor, "vec") ||
    al_equal(ctor, "pvec") ||
    al_equal(ctor, "?")) {
    return std::make_tuple(ctor, int64_t{1});
  } else if (al_equal(ctor, "pair")) {
    return std::make_tuple(ctor, int64_t{2});
  } else if (((!(al_is_null(al_get(smap, al_sym(al_cat("__stype:", ctor)))))) ||
      (!(al_is_null(al_get(smap, al_sym(al_cat("__dtype:", ctor))))))) &&
    al_is_int(xae_lookup_tdecl_arity(ctor, smap)) &&
    (xae_lookup_tdecl_arity(ctor, smap) > int64_t{0})) {
    return std::make_tuple("user", xae_lookup_tdecl_arity(ctor, smap));
  } else {
    return std::make_tuple("", int64_t{0});
  }
}

/// Rejects a constraint naming an undeclared trait in a parameterized impl's type-parameter list.
[[nodiscard]] bool xae_impl_par_chk_cons(auto cns, std::string tname, std::string key, auto smap) {
  if (!al_is_pair(cns)) {
    return true;
  } else {
    const auto bad = xae_impl_first_unknown_trait(al_tail(al_head(cns)), smap);
    if (al_is_null(bad)) {
      return xae_impl_par_chk_cons(al_tail(cns), tname, key, smap);
    } else {
      return al_truthy(xae_raise(al_cat("Impl error: unknown trait ", bad, " in constraint on type parameter ", al_head(al_head(cns)), " of impl ", tname, " for ", key)));
    }
  }
}

/// First trait of a list that is not declared, or nil.
[[nodiscard]] AlVal xae_impl_first_unknown_trait(auto trs, auto smap) {
  if (!al_is_pair(trs)) {
    return nullptr;
  } else if (al_is_null(xae_lookup_trait(al_head(trs), smap))) {
    return al_head(trs);
  } else {
    return xae_impl_first_unknown_trait(al_tail(trs), smap);
  }
}

/// Validates the type arguments of a parameterized impl target, each a distinct impl type parameter (an effect
/// argument such as `!e` is erased and binds nothing), returning the per-position parameter names ("" for effects).
[[nodiscard]] AlVal xae_impl_par_targs(auto targs, auto tpset, std::string tname, std::string key, auto seen, auto acc) {
  if (!al_is_pair(targs)) {
    return al_reverse(acc);
  } else {
    const auto a = al_head(targs);
    if (al_truthy(xae_eff_sym_shape_p(a))) {
      return xae_impl_par_targs(al_tail(targs), tpset, tname, key, seen, al_cons("", acc));
    } else if (al_is_sym(a) &&
      (!al_is_null(a)) &&
      al_has(tpset, al_string_downcase(al_str(a))) &&
      (!(al_has(seen, al_string_downcase(al_str(a)))))) {
      const auto nm = al_string_downcase(al_str(a));
      return xae_impl_par_targs(
        al_tail(targs),
        tpset,
        tname,
        key,
        al_put(seen, nm, true),
        al_cons(nm, acc)
      );
    } else {
      return xae_raise(al_cat("Impl error: type argument ", xae_format_sexp(a), " of the target of impl ", tname, " for ", key, " must be a distinct type parameter of the impl"));
    }
  }
}

/// Rejects a parameterized impl type parameter that its target type never mentions (nothing could bind it).
[[nodiscard]] bool xae_impl_par_chk_used(auto tps, auto names, std::string tname, std::string key) {
  if (!al_is_pair(tps)) {
    return true;
  } else if (xae_eff_member_p(al_head(tps), names)) {
    return xae_impl_par_chk_used(al_tail(tps), names, tname, key);
  } else {
    return al_truthy(xae_raise(al_cat("Impl error: type parameter ", al_head(tps), " of impl ", tname, " for ", key, " does not appear in its target type")));
  }
}

/// Constraint traits of each target position (nil for an unconstrained parameter or an effect argument).
[[nodiscard]] AlVal xae_impl_par_traits(auto names, auto cns, auto acc) {
  if (!al_is_pair(names)) {
    return al_reverse(acc);
  } else {
    return xae_impl_par_traits(
      al_tail(names),
      cns,
      al_cons(al_if(al_equal(al_head(names), ""), [&]() { return nullptr; }, [&]() { return xae_tcon_traits_of(cns, al_head(names)); }), acc)
    );
  }
}

/// Evaluates a Wave-T11 parameterized impl `(impl ((a Ord) ...) (Trait (Ctor a ...)) defs ...)`. The impl is keyed by
/// its type constructor (list, vec, pair or a generic struct/ADT), so a second impl of the same trait for the same
/// constructor (parameterized or not) is the duplicate-impl coherence error. Each dispatch validates the elements
/// the constrained positions hold against their traits (xae-trait-par-chk); an empty container is vacuously valid.
[[nodiscard]] AlVal xae_eval_impl_par(auto args, auto genv) {
  const auto smap = xae_genv_structs(genv);
  const auto hdr = al_head(al_tail(args));
  const auto tname = al_string_downcase(al_str(al_head(hdr)));
  const auto tysym = al_head(al_tail(hdr));
  const auto trec = xae_lookup_trait(tname, smap);
  if (al_is_null(trec)) {
    return xae_raise(al_cat("Impl error: unknown trait ", tname));
  } else if ((!al_truthy(xae_proper_list_p(tysym))) ||
    (!al_is_sym(al_head(tysym))) ||
    al_is_null(al_head(tysym))) {
    return xae_raise(al_cat("Impl error: invalid target type ", xae_format_sexp(tysym), " for trait ", tname));
  } else {
    const auto key = al_string_downcase(al_str(al_head(tysym)));
    const auto [kind, arity] = xae_impl_par_ctor(key, smap);
    const auto [tps, eps, cns, _wc] = xae_parse_fn_tparams_loop(
      al_head(args),
      al_cat("impl ", tname),
      AlMap{},
      nullptr,
      nullptr,
      nullptr
    );
    if (al_equal(kind, "")) {
      return xae_raise(al_cat("Impl error: invalid target type ", xae_format_sexp(tysym), " for trait ", tname));
    } else if (al_is_pair(eps)) {
      return xae_raise(al_cat("Impl error: effect parameters are not supported in the type parameters of impl ", tname, " for ", key));
    } else if (al_is_null(tps)) {
      return xae_raise(al_cat("Impl error: parameterized impl of trait ", tname, " for ", key, " declares no type parameters"));
    } else if (!(xae_proper_list_len_loop(al_tail(tysym), int64_t{0}) == arity)) {
      return xae_raise(al_cat("Impl error: target type ", xae_format_sexp(tysym), " of impl ", tname, " expects ", al_str(arity), " type arguments"));
    } else if (!(al_is_null(xae_lookup_impl(tname, key, smap)))) {
      return xae_raise(al_cat("Impl error: duplicate impl of trait ", tname, " for ", key));
    } else {
      [[maybe_unused]] const auto _cv = xae_impl_par_chk_cons(cns, tname, key, smap);
      const auto tpset = xae_tparam_set(tps, AlMap{});
      const auto names = xae_impl_par_targs(al_tail(tysym), tpset, tname, key, AlMap{}, nullptr);
      [[maybe_unused]] const auto _us = xae_impl_par_chk_used(tps, names, tname, key);
      const auto par = std::vector<AlVal>{kind, names, xae_impl_par_traits(names, cns, nullptr)};
      return xae_impl_finish(al_tail(al_tail(args)), trec, tname, key, tysym, tpset, par, genv);
    }
  }
}

/// Collects the parameter names a constrained generic header declares with exactly one type parameter.
[[nodiscard]] AlVal xae_tcon_params_of(auto ps, std::string tp, auto acc) {
  if (!al_is_pair(ps)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(ps);
    return xae_tcon_params_of(
      al_tail(ps),
      tp,
      [&]() -> AlVal {
        if (al_is_pair(p) &&
          al_is_sym(al_head(p)) &&
          (!al_is_null(al_head(p))) &&
          al_is_pair(al_tail(p)) &&
          al_is_sym(al_head(al_tail(p))) &&
          (!al_is_null(al_head(al_tail(p)))) &&
          al_equal(al_string_downcase(al_str(al_head(al_tail(p)))), tp)) {
          return al_cons(al_head(p), acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Builds the runtime spec `((tp (trait ...) (param ...)) ...)` a constrained generic checks on entry, skipping
/// constraints whose type parameter types no parameter (nothing observable to check).
[[nodiscard]] AlVal xae_tcon_spec(auto cs, auto params, auto acc) {
  if (!al_is_pair(cs)) {
    return al_reverse(acc);
  } else {
    const auto c = al_head(cs);
    const auto names = xae_tcon_params_of(params, al_head(c), nullptr);
    return xae_tcon_spec(
      al_tail(cs),
      params,
      al_if(al_is_null(names), [&]() { return acc; }, [&]() { return al_cons(al_list(al_head(c), al_tail(c), names), acc); })
    );
  }
}

/// Rejects a constrained generic header naming a trait that is not declared.
[[nodiscard]] AlVal xae_validate_constraint_traits(auto traits, std::string tp, std::string fname, auto smap) {
  if (!al_is_pair(traits)) {
    return true;
  } else if (al_is_null(xae_lookup_trait(al_head(traits), smap))) {
    return xae_raise(al_cat("Type error: unknown trait ", al_head(traits), " in constraint on type parameter ", tp, " of ", fname));
  } else {
    return xae_validate_constraint_traits(al_tail(traits), tp, fname, smap);
  }
}

/// Validates every trait constraint of a def/defun header against the declared traits.
[[nodiscard]] AlVal xae_validate_constraints(auto cs, std::string fname, auto smap) {
  if (!al_is_pair(cs)) {
    return true;
  } else {
    (void)(xae_validate_constraint_traits(al_tail(al_head(cs)), al_head(al_head(cs)), fname, smap));
    return xae_validate_constraints(al_tail(cs), fname, smap);
  }
}

/// Rejects a constrained generic call whose concrete type implements none of the required traits (an int or num
/// impl covers a narrower numeric type under the most-specific-impl rule).
[[nodiscard]] AlVal xae_tcon_chk_traits(auto traits, std::string tp, std::string ty, auto smap) {
  if (!al_is_pair(traits)) {
    return true;
  } else if (al_is_null(xae_trait_resolve_name(al_head(traits), ty, smap))) {
    return xae_raise(al_cat("Type error: type ", ty, " does not implement trait ", al_head(traits), " (required by type parameter ", tp, ")"));
  } else {
    return xae_tcon_chk_traits(al_tail(traits), tp, ty, smap);
  }
}

/// Collects the values the calling frame binds to the parameters declared with one constrained type parameter.
[[nodiscard]] AlVal xae_tcon_arg_vals(auto names, auto lenv, auto acc) {
  if (!al_is_pair(names)) {
    return al_reverse(acc);
  } else {
    const auto ent = xae_lenv_find(al_head(names), lenv);
    return xae_tcon_arg_vals(
      al_tail(names),
      lenv,
      al_if(al_is_null(ent), [&]() { return acc; }, [&]() { return al_cons(al_tail(ent), acc); })
    );
  }
}

/// Type key one argument binds a constrained type parameter to: the impl its first trait selects, else its own
/// runtime type name.
[[nodiscard]] std::string xae_tcon_bind_key(auto v, auto traits, auto smap) {
  const auto k = al_if(al_is_pair(traits), [&]() { return xae_trait_resolve_val(al_head(traits), v, smap); }, [&]() { return nullptr; });
  if (al_is_null(k)) {
    return xae_trait_val_tyname(v, smap);
  } else {
    return k;
  }
}

/// Resolves the single type a constrained type parameter is bound to in this call, joining fixnum and BigInt
/// arguments to int and rejecting a call that binds the parameter to two types that do not join.
[[nodiscard]] std::string xae_tcon_bind_loop(auto vals, auto traits, std::string tp, auto smap, std::string found) {
  if (!al_is_pair(vals)) {
    return found;
  } else {
    const auto k = xae_tcon_bind_key(al_head(vals), traits, smap);
    const auto j = al_if(al_equal(found, ""), [&]() { return k; }, [&]() { return xae_tyname_join(found, k); });
    if (al_equal(j, "")) {
      return xae_raise(al_cat("Type error: type parameter ", tp, " is bound to both ", found, " and ", k, " in the same call"));
    } else {
      return xae_tcon_bind_loop(al_tail(vals), traits, tp, smap, j);
    }
  }
}

/// Checks every argument bound to one constrained type parameter against each required trait, including the
/// element constraints of a parameterized impl it selects.
[[nodiscard]] bool xae_tcon_vals_chk(auto vals, auto traits, std::string tp, auto smap) {
  if (!al_is_pair(vals)) {
    return true;
  } else {
    (void)(xae_tcon_val_traits_chk(al_head(vals), traits, tp, smap));
    return xae_tcon_vals_chk(al_tail(vals), traits, tp, smap);
  }
}

/// Checks one argument against each trait a constrained type parameter requires.
[[nodiscard]] bool xae_tcon_val_traits_chk(auto v, auto traits, std::string tp, auto smap) {
  if (!al_is_pair(traits)) {
    return true;
  } else {
    const auto k = xae_trait_resolve_val(al_head(traits), v, smap);
    if (al_is_null(k)) {
      return al_truthy(xae_raise(al_cat("Type error: type ", xae_trait_val_tyname(v, smap), " does not implement trait ", al_head(traits), " (required by type parameter ", tp, ")")));
    } else {
      (void)(xae_trait_par_chk(al_head(traits), k, v, smap));
      return xae_tcon_val_traits_chk(v, al_tail(traits), tp, smap);
    }
  }
}

/// Checks one constrained type parameter of the calling frame: a consistent binding first, then its traits.
[[nodiscard]] AlVal xae_tcon_check_one(auto ent, auto lenv, auto genv) {
  const auto smap = xae_genv_structs(genv);
  const auto vals = xae_tcon_arg_vals(al_nth(int64_t{2}, ent), lenv, nullptr);
  [[maybe_unused]] const auto _b = xae_tcon_bind_loop(vals, al_head(al_tail(ent)), al_head(ent), smap, "");
  return xae_tcon_vals_chk(vals, al_head(al_tail(ent)), al_head(ent), smap);
}

/// Verifies every trait constraint of a constrained generic call before its body runs.
[[nodiscard]] AlVal xae_tcon_check(auto spec, auto lenv, auto genv) {
  if (!al_is_pair(spec)) {
    return true;
  } else {
    (void)(xae_tcon_check_one(al_head(spec), lenv, genv));
    return xae_tcon_check(al_tail(spec), lenv, genv);
  }
}

/// Reads the trait list of one type parameter from a parsed constraint list.
[[nodiscard]] AlVal xae_tcon_traits_of(auto cs, std::string tp) {
  if (!al_is_pair(cs)) {
    return nullptr;
  } else if (al_equal(al_head(al_head(cs)), tp)) {
    return al_tail(al_head(cs));
  } else {
    return xae_tcon_traits_of(al_tail(cs), tp);
  }
}

/// Tests whether a trait name appears in a constraint's trait list.
[[nodiscard]] bool xae_tcon_has_trait_p(std::string tr, auto xs) {
  if (!al_is_pair(xs)) {
    return false;
  } else if (al_equal(al_head(xs), tr)) {
    return true;
  } else {
    return xae_tcon_has_trait_p(tr, al_tail(xs));
  }
}

/// Transitive supertrait closure of a trait list, deduplicated: a `(a Ord)` constraint grants every trait Ord inherits.
[[nodiscard]] AlVal xae_trait_closure(auto todo, auto smap, auto acc) {
  if (!al_is_pair(todo)) {
    return al_reverse(acc);
  } else if (xae_eff_member_p(al_head(todo), acc)) {
    return xae_trait_closure(al_tail(todo), smap, acc);
  } else {
    const auto trec = xae_lookup_trait(al_head(todo), smap);
    return xae_trait_closure(
      al_append(al_if((al_is_vec(trec) && (al_len(trec) >= int64_t{4})), [&]() { return al_at_c<3>(trec); }, [&]() { return nullptr; }), al_tail(todo)),
      smap,
      al_cons(al_head(todo), acc)
    );
  }
}

/// Maps each parameter whose declared type is a generic type parameter to `(tparam . traits)` for the audit below,
/// the traits being the transitive supertrait closure of the declared constraints.
[[nodiscard]] AlVal xae_tcall_pmap(auto ps, auto tpset, auto cs, auto smap, auto acc) {
  if (!al_is_pair(ps)) {
    return acc;
  } else {
    const auto p = al_head(ps);
    return xae_tcall_pmap(
      al_tail(ps),
      tpset,
      cs,
      smap,
      [&]() -> AlVal {
        if (al_is_pair(p) &&
          al_is_sym(al_head(p)) &&
          (!al_is_null(al_head(p))) &&
          al_is_pair(al_tail(p)) &&
          al_is_sym(al_head(al_tail(p))) &&
          (!al_is_null(al_head(al_tail(p)))) &&
          al_has(tpset, al_string_downcase(al_str(al_head(al_tail(p)))))) {
          const auto tp = al_string_downcase(al_str(al_head(al_tail(p))));
          return al_put(acc, al_string_downcase(al_str(al_head(p))), al_cons(tp, xae_trait_closure(xae_tcon_traits_of(cs, tp), smap, nullptr)));
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Removes let/let*/par-let binder names from the trait-call audit scope.
[[nodiscard]] AlVal xae_tcall_drop_let(auto bnds, auto pmap) {
  if (!al_is_pair(bnds)) {
    return pmap;
  } else {
    const auto b = al_head(bnds);
    return xae_tcall_drop_let(
      al_tail(bnds),
      [&]() -> AlVal {
        if (!al_is_pair(b)) {
          return pmap;
        } else if (al_is_sym(al_head(b)) && (!al_is_null(al_head(b)))) {
          return al_del(pmap, al_string_downcase(al_str(al_head(b))));
        } else if (al_is_pair(al_head(b)) &&
          al_is_sym(al_head(al_head(b))) &&
          (!al_is_null(al_head(al_head(b))))) {
          return al_del(pmap, al_string_downcase(al_str(al_head(al_head(b)))));
        } else {
          return pmap;
        }
      }()
    );
  }
}

/// Removes lambda/bind/mv-let binder names from the trait-call audit scope.
[[nodiscard]] AlVal xae_tcall_drop_params(auto ps, auto pmap) {
  if (!al_is_pair(ps)) {
    return pmap;
  } else {
    const auto p = al_head(ps);
    return xae_tcall_drop_params(
      al_tail(ps),
      [&]() -> AlVal {
        if (al_is_sym(p) && (!al_is_null(p))) {
          return al_del(pmap, al_string_downcase(al_str(p)));
        } else if (al_is_pair(p) && al_is_sym(al_head(p)) && (!al_is_null(al_head(p)))) {
          return al_del(pmap, al_string_downcase(al_str(al_head(p))));
        } else {
          return pmap;
        }
      }()
    );
  }
}

/// Rejects a trait method applied to a value whose declared type is a type parameter the header does not constrain
/// with that trait: no instantiation could pick an impl, so the typechecker rejects it and so does the evaluator.
[[nodiscard]] AlVal xae_tcall_chk_args(auto args, std::string hn, std::string tr, auto pmap) {
  if (!al_is_pair(args)) {
    return true;
  } else {
    const auto a = al_head(args);
    const auto ent = al_if((al_is_sym(a) && (!al_is_null(a))), [&]() { return al_get(pmap, al_string_downcase(al_str(a))); }, [&]() { return nullptr; });
    if ((!al_is_null(ent)) && al_is_null(xae_tcon_has_trait_p(tr, al_tail(ent)))) {
      return xae_raise(al_cat("Type error: type parameter ", al_head(ent), " lacks required trait constraint ", tr));
    } else {
      return xae_tcall_chk_args(al_tail(args), hn, tr, pmap);
    }
  }
}

/// Audits one call head: only a registered trait method can make its arguments an unconstrained trait call.
[[nodiscard]] AlVal xae_tcall_chk_call(std::string hn, auto args, auto pmap, auto smap) {
  const auto tr = xae_trait_of_method(hn, smap);
  if (al_is_null(tr)) {
    return true;
  } else {
    return xae_tcall_chk_args(args, hn, tr, pmap);
  }
}

/// Walks a list of body forms for unconstrained trait calls.
[[nodiscard]] AlVal xae_tcall_walk(auto forms, auto pmap, auto smap) {
  if (!al_is_pair(forms)) {
    return true;
  } else {
    (void)(xae_tcall_walk_one(al_head(forms), pmap, smap));
    return xae_tcall_walk(al_tail(forms), pmap, smap);
  }
}

/// Walks `let` / `par-let` binding RHS forms under outer `pmap`, then returns `pmap` with bound names dropped.
[[nodiscard]] AlVal xae_tcall_walk_let_bnds(auto bnds, auto pmap, auto bmap, auto is_star, auto smap) {
  if (!al_is_pair(bnds)) {
    return bmap;
  } else {
    const auto b = al_head(bnds);
    const auto rhs = al_if((al_is_pair(b) && al_is_pair(al_tail(b))), [&]() { return al_tail(b); }, [&]() { return nullptr; });
    [[maybe_unused]] const auto _r = [&]() -> AlVal {
      if (al_is_null(rhs)) {
        return true;
      } else {
        return xae_tcall_walk(
          rhs,
          al_if(al_truthy(is_star), [&]() { return bmap; }, [&]() { return pmap; }),
          smap
        );
      }
    }();
    const auto nbmap = xae_tcall_drop_let(al_list(b), bmap);
    return xae_tcall_walk_let_bnds(al_tail(bnds), pmap, nbmap, is_star, smap);
  }
}

/// Walks `cond` clauses as expression lists rather than calls.
[[nodiscard]] AlVal xae_tcall_walk_cond(auto cls, auto pmap, auto smap) {
  if (!al_is_pair(cls)) {
    return true;
  } else {
    if (al_is_pair(al_head(cls))) {
      (void)(xae_tcall_walk(al_head(cls), pmap, smap));
    } else {
      (void)(true);
    }
    return xae_tcall_walk_cond(al_tail(cls), pmap, smap);
  }
}

/// Walks `case` clause bodies without mistaking datum keys for calls.
[[nodiscard]] AlVal xae_tcall_walk_case(auto cls, auto pmap, auto smap) {
  if (!al_is_pair(cls)) {
    return true;
  } else {
    if (al_is_pair(al_head(cls))) {
      (void)(xae_tcall_walk(al_tail(al_head(cls)), pmap, smap));
    } else {
      (void)(true);
    }
    return xae_tcall_walk_case(al_tail(cls), pmap, smap);
  }
}

/// Removes every pattern-bound variable (skipping quoted data, wildcards, and ADT constructors) from `pmap`.
[[nodiscard]] AlVal xae_tcall_drop_pat_loop(auto pat, auto pmap, auto smap) {
  if (al_is_null(pat) || al_eq(pat, true) || al_is_int(pat) || al_is_str(pat)) {
    return pmap;
  } else if (al_is_sym(pat)) {
    const auto s = al_string_downcase(al_str(pat));
    if (al_equal(s, "_") ||
      al_equal(s, "nil") ||
      al_equal(s, "t") ||
      (!(al_is_null(xae_dvar_lookup(pat, smap))))) {
      return pmap;
    } else {
      return al_del(pmap, s);
    }
  } else if (al_is_pair(pat)) {
    if (al_is_sym(al_head(pat)) &&
      (!al_is_null(al_head(pat))) &&
      al_truthy([&]() -> AlVal {
        const auto h = al_string_downcase(al_str(al_head(pat)));
        return (al_equal(h, "quote") || al_equal(h, "quasiquote") || al_equal(h, "__xa_vec_lit"));
      }())) {
      return pmap;
    } else {
      return xae_tcall_drop_pat_loop(
        al_tail(pat),
        xae_tcall_drop_pat_loop(al_head(pat), pmap, smap),
        smap
      );
    }
  } else {
    return pmap;
  }
}

/// Drops pattern-bound names of a match/recv-match arm (`else` catch-all binds nothing).
[[nodiscard]] AlVal xae_tcall_drop_pat(auto pat, auto pmap, auto smap) {
  if (al_is_sym(pat) && (!al_is_null(pat)) && al_equal(al_string_downcase(al_str(pat)), "else")) {
    return pmap;
  } else {
    return xae_tcall_drop_pat_loop(pat, pmap, smap);
  }
}

/// Audits `match` / `recv-match` arms, dropping each clause's pattern binders for its guard and body.
[[nodiscard]] AlVal xae_tcall_walk_match_cls(auto cls, bool is_recv, auto pmap, auto smap) {
  if (!al_is_pair(cls)) {
    return true;
  } else {
    const auto c = al_head(cls);
    if (al_is_pair(c)) {
      const auto pat = al_head(c);
      const auto crem = al_tail(c);
      if (is_recv &&
        al_is_pair(pat) &&
        al_is_sym(al_head(pat)) &&
        (!al_is_null(al_head(pat))) &&
        al_equal(al_string_downcase(al_str(al_head(pat))), ":after")) {
        (void)(xae_tcall_walk(al_tail(pat), pmap, smap));
        (void)(xae_tcall_walk(crem, pmap, smap));
      } else {
        const auto pm2 = xae_tcall_drop_pat(pat, pmap, smap);
        if (al_is_pair(crem) &&
          al_is_sym(al_head(crem)) &&
          (!al_is_null(al_head(crem))) &&
          al_equal(al_string_downcase(al_str(al_head(crem))), ":when") &&
          al_is_pair(al_tail(crem))) {
          (void)(xae_tcall_walk_one(al_head(al_tail(crem)), pm2, smap));
          (void)(xae_tcall_walk(al_tail(al_tail(crem)), pm2, smap));
        } else {
          (void)(xae_tcall_walk(crem, pm2, smap));
        }
      }
    } else {
      (void)(true);
    }
    return xae_tcall_walk_match_cls(al_tail(cls), is_recv, pmap, smap);
  }
}

/// Audits depth-0 unquote holes inside a quasiquote template for unconstrained trait-method calls.
[[nodiscard]] AlVal xae_tcall_walk_qq(auto q, int64_t depth, auto pmap, auto smap) {
  if (!al_is_pair(q)) {
    return true;
  } else if (al_is_sym(al_head(q)) &&
    (!al_is_null(al_head(q))) &&
    al_is_pair(al_tail(q)) &&
    al_is_null(al_tail(al_tail(q)))) {
    const auto hn = al_string_downcase(al_str(al_head(q)));
    if (al_equal(hn, "unquote") || al_equal(hn, "unquote-splicing")) {
      if (depth == int64_t{0}) {
        return xae_tcall_walk_one(al_head(al_tail(q)), pmap, smap);
      } else {
        return xae_tcall_walk_qq(al_head(al_tail(q)), al_fx_sub(depth, int64_t{1}), pmap, smap);
      }
    } else if (al_equal(hn, "quasiquote")) {
      return xae_tcall_walk_qq(al_head(al_tail(q)), al_fx_add(depth, int64_t{1}), pmap, smap);
    } else {
      (void)(xae_tcall_walk_qq(al_head(q), depth, pmap, smap));
      return xae_tcall_walk_qq(al_tail(q), depth, pmap, smap);
    }
  } else {
    (void)(xae_tcall_walk_qq(al_head(q), depth, pmap, smap));
    return xae_tcall_walk_qq(al_tail(q), depth, pmap, smap);
  }
}

/// Walks one body form, auditing initializers, RHSes, scrutinees, and unquoted quasiquote holes in their true
/// lexical scope and dropping names rebound by let/let*/par-let/lambda/bind/mv-let/match/recv-match.
[[nodiscard]] AlVal xae_tcall_walk_one(auto f, auto pmap, auto smap) {
  if (al_len(pmap) == int64_t{0}) {
    return true;
  } else if (!al_is_pair(f)) {
    return true;
  } else if (!al_truthy(xae_proper_list_p(f))) {
    return true;
  } else if (!(al_is_sym(al_head(f)) && (!al_is_null(al_head(f))))) {
    return xae_tcall_walk(f, pmap, smap);
  } else {
    const auto hn = al_string_downcase(al_str(al_head(f)));
    const auto rest = al_tail(f);
    if (al_equal(hn, "quote")) {
      return true;
    } else if (al_equal(hn, "pack-dyn")) {
      if (al_is_pair(rest) && al_is_pair(al_tail(rest))) {
        return xae_tcall_walk_one(al_head(al_tail(rest)), pmap, smap);
      } else {
        return true;
      }
    } else if (al_equal(hn, "quasiquote")) {
      if (al_is_pair(rest)) {
        return xae_tcall_walk_qq(al_head(rest), int64_t{0}, pmap, smap);
      } else {
        return true;
      }
    } else if (al_equal(hn, "match")) {
      if (al_is_pair(rest)) {
        (void)(xae_tcall_walk_one(al_head(rest), pmap, smap));
        return xae_tcall_walk_match_cls(al_tail(rest), false, pmap, smap);
      } else {
        return true;
      }
    } else if (al_equal(hn, "recv-match")) {
      return xae_tcall_walk_match_cls(rest, true, pmap, smap);
    } else if (al_equal(hn, "case")) {
      if (al_is_pair(rest)) {
        (void)(xae_tcall_walk_one(al_head(rest), pmap, smap));
        return xae_tcall_walk_case(al_tail(rest), pmap, smap);
      } else {
        return true;
      }
    } else if (al_equal(hn, "cond")) {
      return xae_tcall_walk_cond(rest, pmap, smap);
    } else if (al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) {
      if (al_is_pair(rest)) {
        const auto bmap = xae_tcall_walk_let_bnds(al_head(rest), pmap, pmap, al_equal(hn, "let*"), smap);
        return xae_tcall_walk(al_tail(rest), bmap, smap);
      } else {
        return true;
      }
    } else if (al_equal(hn, "bind") || al_equal(hn, "mv-let")) {
      if (al_is_pair(rest) && al_is_pair(al_tail(rest))) {
        (void)(xae_tcall_walk_one(al_head(al_tail(rest)), pmap, smap));
        return xae_tcall_walk(al_tail(al_tail(rest)), xae_tcall_drop_params(al_head(rest), pmap), smap);
      } else {
        return true;
      }
    } else if (al_equal(hn, "lambda")) {
      if (al_is_pair(rest)) {
        return xae_tcall_walk(al_tail(rest), xae_tcall_drop_params(al_head(rest), pmap), smap);
      } else {
        return true;
      }
    } else {
      (void)(xae_tcall_chk_call(hn, rest, pmap, smap));
      return xae_tcall_walk(rest, pmap, smap);
    }
  }
}

/// Audits a generic def body for trait calls on unconstrained type parameters (a no-op without type parameters).
[[nodiscard]] AlVal xae_tcall_chk_body(auto body, auto params, auto tpset, auto cs, auto smap) {
  const auto pmap = xae_tcall_pmap(params, tpset, cs, smap, AlMap{});
  if (al_len(pmap) == int64_t{0}) {
    return true;
  } else {
    return xae_tcall_walk(body, pmap, smap);
  }
}

/// Rejects a top-level definition that would replace a trait method's dispatcher with an ordinary function, with
/// the compiler's diagnostic for the same collision.
[[nodiscard]] bool xae_chk_not_trait_method(AlSym nm, auto smap) {
  const auto low = al_string_downcase(al_str(nm));
  const auto tr = xae_trait_of_method(low, smap);
  if (al_is_null(tr)) {
    return true;
  } else {
    return al_truthy(xae_raise(al_cat("Trait error: method ", low, " of trait ", tr, " collides with the definition of ", low, " in this unit")));
  }
}

/// Lowercase hex digit of one nibble, the alphabet of the `z<hh>` byte escape.
[[nodiscard]] std::string xae_xat_hex(int64_t v) {
  return al_sub("0123456789abcdef", v, al_fx_add(v, int64_t{1}));
}

/// Z-encodes one already lowercased name component in O(N) time using chunk accumulation and `bytes-concat`.
// local
[[nodiscard]] std::string xae_xat_sanitize_chunks(std::string s, int64_t i, int64_t n, int64_t seg, auto acc) {
  if (i >= n) {
    if (al_is_null(acc) && (seg == int64_t{0})) {
      return s;
    } else {
      return al_bytes_concat(al_reverse(al_if((seg < n), [&]() { return al_cons(al_sub(s, seg, n), acc); }, [&]() { return acc; })));
    }
  } else {
    const auto c = al_at(s, i);
    if ((!(c == int64_t{122})) &&
      (((c >= int64_t{97}) && (c <= int64_t{122})) || ((c >= int64_t{48}) && (c <= int64_t{57})))) {
      return xae_xat_sanitize_chunks(s, al_fx_add(i, int64_t{1}), n, seg, acc);
    } else {
      const auto acc1 = al_if((i > seg), [&]() { return al_cons(al_sub(s, seg, i), acc); }, [&]() { return acc; });
      const auto esc = al_if((c == int64_t{122}), [&]() { return "zz"; }, [&]() { return al_cat("z", xae_xat_hex(al_shr(c, int64_t{4})), xae_xat_hex((c & int64_t{15}))); });
      return xae_xat_sanitize_chunks(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        al_fx_add(i, int64_t{1}),
        al_cons(esc, acc1)
      );
    }
  }
}

/// Z-encodes one already lowercased name component, the compiler's shared mangling contract (`xa-tr-zenc`).
[[nodiscard]] std::string xae_xat_sanitize_loop(std::string s, int64_t i, int64_t n, std::string acc) {
  const auto body = xae_xat_sanitize_chunks(s, i, n, i, nullptr);
  if (al_len(acc) == int64_t{0}) {
    return body;
  } else {
    return al_cat(acc, body);
  }
}

/// Lowercases and z-encodes a trait, type or method component of a generated name.
[[nodiscard]] std::string xae_xat_sanitize(std::string s) {
  const auto low = al_string_downcase(s);
  return xae_xat_sanitize_chunks(low, int64_t{0}, al_len(low), int64_t{0}, nullptr);
}

/// Value of one lowercase hex digit of a `z<hh>` escape, or -1 for any other byte.
[[nodiscard]] int64_t xae_xat_hex_val(int64_t c) {
  if ((c >= int64_t{48}) && (c <= int64_t{57})) {
    return al_fx_sub(c, int64_t{48});
  } else if ((c >= int64_t{97}) && (c <= int64_t{102})) {
    return al_fx_sub(c, int64_t{87});
  } else {
    return int64_t{-1};
  }
}

/// Decodes one z-encoded component left to right in O(N) time using chunk accumulation; nil on malformed input.
// local
[[nodiscard]] AlVal xae_xat_unsanitize_chunks(std::string s, int64_t i, int64_t n, int64_t seg, auto acc) {
  if (i >= n) {
    if (al_is_null(acc) && (seg == int64_t{0})) {
      return s;
    } else {
      return al_bytes_concat(al_reverse(al_if((seg < n), [&]() { return al_cons(al_sub(s, seg, n), acc); }, [&]() { return acc; })));
    }
  } else if (!(al_at(s, i) == int64_t{122})) {
    return xae_xat_unsanitize_chunks(s, al_fx_add(i, int64_t{1}), n, seg, acc);
  } else if ((al_fx_add(i, int64_t{1}) < n) && (al_at(s, al_fx_add(i, int64_t{1})) == int64_t{122})) {
    const auto acc1 = al_if((i > seg), [&]() { return al_cons(al_sub(s, seg, i), acc); }, [&]() { return acc; });
    return xae_xat_unsanitize_chunks(
      s,
      al_fx_add(i, int64_t{2}),
      n,
      al_fx_add(i, int64_t{2}),
      al_cons("z", acc1)
    );
  } else if (al_fx_add(i, int64_t{2}) >= n) {
    return nullptr;
  } else {
    const auto hi = xae_xat_hex_val(al_at(s, al_fx_add(i, int64_t{1})));
    const auto lo = xae_xat_hex_val(al_at(s, al_fx_add(i, int64_t{2})));
    if ((hi < int64_t{0}) || (lo < int64_t{0})) {
      return nullptr;
    } else {
      const auto acc1 = al_if((i > seg), [&]() { return al_cons(al_sub(s, seg, i), acc); }, [&]() { return acc; });
      return xae_xat_unsanitize_chunks(
        s,
        al_fx_add(i, int64_t{3}),
        n,
        al_fx_add(i, int64_t{3}),
        al_cons(al_bytes_byte(al_fx_add(al_fx_mul(hi, int64_t{16}), lo)), acc1)
      );
    }
  }
}

/// Decodes one z-encoded component left to right, the inverse of `xae-xat-sanitize-loop` (the compiler's
/// `xa-tr-zdec-loop`); nil when the component is not a well-formed encoding.
[[nodiscard]] AlVal xae_xat_unsanitize_loop(std::string s, int64_t i, int64_t n, std::string acc) {
  const auto body = xae_xat_unsanitize_chunks(s, i, n, i, nullptr);
  if (al_is_null(body)) {
    return nullptr;
  } else if (al_len(acc) == int64_t{0}) {
    return body;
  } else {
    return al_cat(acc, body);
  }
}

/// Trait an impl helper `__xat_impl_<trait>_<type>_<method>` implements a method of (`mz2ford` -> `m/ord`), or nil for
/// any other name; module privacy checks a helper reference as this trait (the compiler's `xa-tr-helper-trait`).
[[nodiscard]] AlVal xae_xat_helper_trait(std::string nm) {
  if ((al_len(nm) > int64_t{11}) &&
    (al_at_c<0>(nm) == int64_t{95}) &&
    (al_at_c<4>(nm) == int64_t{116}) &&
    al_equal(al_sub(nm, int64_t{0}, int64_t{11}), "__xat_impl_")) {
    const auto e = al_string_find(nm, "_", int64_t{11});
    if (e < int64_t{12}) {
      return nullptr;
    } else {
      return xae_xat_unsanitize_loop(
        al_sub(nm, int64_t{11}, e),
        int64_t{0},
        al_fx_sub(e, int64_t{11}),
        ""
      );
    }
  } else {
    return nullptr;
  }
}

/// Builds the impl helper name `__xat_impl_<trait>_<type>_<method>` an impl method is also bound to. The method
/// component is the trait's base name: a trait declared inside `(module m ...)` names its methods `m/cmp` and an
/// impl written in another module defines them under its own prefix, while both describe the one method `cmp`
/// of the one trait `m/Ord`, whose qualified name already keeps the helper apart from every other trait's.
[[nodiscard]] std::string xae_xat_impl_name(std::string tr, std::string ty, std::string m) {
  return al_cat("__xat_impl_", xae_xat_sanitize(tr), "_", xae_xat_sanitize(ty), "_", xae_xat_sanitize(xae_base_name(m)));
}

/// Last start index of `pat` in `s`, or -1: the split point of a `<fn>__xat_<type>` specialization name.
[[nodiscard]] int64_t xae_xat_rfind_loop(std::string s, std::string pat, int64_t i, int64_t best) {
  if (i < int64_t{0}) {
    return best;
  } else {
    return xae_xat_rfind_loop(s, pat, al_string_find(s, pat, al_fx_add(i, int64_t{1})), i);
  }
}

/// Entry point of the reverse search, seeded with the first occurrence.
[[nodiscard]] int64_t xae_xat_rfind(std::string s, std::string pat) {
  return xae_xat_rfind_loop(s, pat, al_string_find(s, pat, int64_t{0}), int64_t{-1});
}

/// Splits a mangled type suffix on `_`, one component per constrained type parameter of the specialization.
[[nodiscard]] AlVal xae_xat_split_us(std::string s, int64_t i, int64_t st, auto acc) {
  if (i >= al_len(s)) {
    return al_reverse(al_cons(al_sub(s, st, i), acc));
  } else if (al_at(s, i) == int64_t{95}) {
    return xae_xat_split_us(
      s,
      al_fx_add(i, int64_t{1}),
      al_fx_add(i, int64_t{1}),
      al_cons(al_sub(s, st, i), acc)
    );
  } else {
    return xae_xat_split_us(s, al_fx_add(i, int64_t{1}), st, acc);
  }
}

/// Tests that a concrete type implements every trait one constrained type parameter requires.
[[nodiscard]] bool xae_xat_impls_all_p(auto traits, std::string ty, auto smap) {
  if (!al_is_pair(traits)) {
    return true;
  } else if (al_is_null(xae_trait_resolve_name(al_head(traits), ty, smap))) {
    return false;
  } else {
    return xae_xat_impls_all_p(al_tail(traits), ty, smap);
  }
}

/// Tests that the type components of a specialization name match the generic's constraints one for one.
[[nodiscard]] bool xae_xat_spec_tys_ok_p(auto cns, auto tys, auto smap) {
  if ((!al_is_pair(cns)) && (!al_is_pair(tys))) {
    return true;
  } else if ((!al_is_pair(cns)) || (!al_is_pair(tys))) {
    return false;
  } else if (!(xae_xat_impls_all_p(al_tail(al_head(cns)), al_head(tys), smap))) {
    return false;
  } else {
    return xae_xat_spec_tys_ok_p(al_tail(cns), al_tail(tys), smap);
  }
}

/// Concrete type one z-encoded component of a specialization name denotes: a primitive or a declared struct or data
/// type whose encoded name equals it (the encoding is injective, so at most one does), or nil.
[[nodiscard]] AlVal xae_xat_comp_type(std::string comp, auto smap) {
  const auto prim = xae_xat_comp_prim(comp, al_list("i64", "f64", "str", "sym", "bool", "int", "num"));
  if (al_is_null(prim)) {
    return xae_xat_comp_decl(comp, al_map_keys(smap));
  } else {
    return prim;
  }
}

/// Primitive type whose encoded name equals a component, or nil.
[[nodiscard]] AlVal xae_xat_comp_prim(std::string comp, auto cands) {
  if (!al_is_pair(cands)) {
    return nullptr;
  } else if (al_equal(xae_xat_sanitize(al_head(cands)), comp)) {
    return al_head(cands);
  } else {
    return xae_xat_comp_prim(comp, al_tail(cands));
  }
}

/// Declared struct or data type (an `__stype:` / `__dtype:` registry key) whose encoded name equals a component.
[[nodiscard]] AlVal xae_xat_comp_decl(std::string comp, auto ks) {
  if (!al_is_pair(ks)) {
    return nullptr;
  } else {
    const auto k = al_str(al_head(ks));
    const auto ty = [&]() -> AlVal {
      if ((al_len(k) > int64_t{8}) &&
        (al_equal(al_sub(k, int64_t{0}, int64_t{8}), "__stype:") ||
          al_equal(al_sub(k, int64_t{0}, int64_t{8}), "__dtype:"))) {
        return al_sub(k, int64_t{8}, al_len(k));
      } else {
        return nullptr;
      }
    }();
    if ((!al_is_null(ty)) && al_equal(xae_xat_sanitize(ty), comp)) {
      return ty;
    } else {
      return xae_xat_comp_decl(comp, al_tail(ks));
    }
  }
}

/// Concrete types of every component of a specialization suffix, or nil when one denotes no type.
[[nodiscard]] AlVal xae_xat_comp_types(auto comps, auto smap, auto acc) {
  if (!al_is_pair(comps)) {
    return al_reverse(acc);
  } else {
    const auto ty = xae_xat_comp_type(al_head(comps), smap);
    if (al_is_null(ty)) {
      return nullptr;
    } else {
      return xae_xat_comp_types(al_tail(comps), smap, al_cons(ty, acc));
    }
  }
}

/// Resolves a `<fn>__xat_<type>...` specialization name to the constrained generic it instantiates, so source
/// written against the compiler's naming contract runs unchanged. The last `__xat_` splits the name (z-encoded
/// components never contain `_`, so a suffix never holds another marker), and only a name whose components all
/// denote types satisfying the generic's constraints resolves; anything else stays an unbound symbol.
[[nodiscard]] AlVal xae_xat_spec_lookup(AlSym s, std::vector<AlVal> genv) {
  const auto nm = al_string_downcase(al_str(s));
  const auto i = xae_xat_rfind(nm, "__xat_");
  if (i <= int64_t{0}) {
    return nullptr;
  } else {
    const auto fnm = al_sub(nm, int64_t{0}, i);
    const auto sfx = al_sub(nm, al_fx_add(i, int64_t{6}), al_len(nm));
    const auto smap = xae_genv_structs(genv);
    const auto cns = al_get(smap, al_sym(al_cat("__xat_gcons:", fnm)));
    const auto clo = al_map_get_or(xae_genv_bindings(genv), al_sym(fnm), xae_unbound_sentinel);
    const auto tys = [&]() -> AlVal {
      if (al_is_null(cns)) {
        return nullptr;
      } else {
        return xae_xat_comp_types(
          xae_xat_split_us(sfx, int64_t{0}, int64_t{0}, nullptr),
          smap,
          nullptr
        );
      }
    }();
    if (al_is_null(cns) ||
      al_eq(clo, xae_unbound_sentinel) ||
      (!(xae_xat_spec_tys_ok_p(cns, tys, smap)))) {
      return nullptr;
    } else {
      return clo;
    }
  }
}

/// Collects the head name of every call form in one expression, leaving quoted data alone.
[[nodiscard]] AlVal xae_xat_heads(auto f, auto acc) {
  if (!al_is_pair(f)) {
    return acc;
  } else if (!al_truthy(xae_proper_list_p(f))) {
    return acc;
  } else if (!(al_is_sym(al_head(f)) && (!al_is_null(al_head(f))))) {
    return xae_xat_heads_l(f, acc);
  } else {
    const auto hn = al_string_downcase(al_str(al_head(f)));
    if (al_equal(hn, "quote") || al_equal(hn, "quasiquote")) {
      return acc;
    } else {
      return xae_xat_heads_l(al_tail(f), al_cons(hn, acc));
    }
  }
}

/// Walks a list of forms for call heads.
[[nodiscard]] AlVal xae_xat_heads_l(auto fs, auto acc) {
  if (!al_is_pair(fs)) {
    return acc;
  } else {
    return xae_xat_heads_l(al_tail(fs), xae_xat_heads(al_head(fs), acc));
  }
}

/// All call heads of a def body, the raw edge list the specialization-depth audit filters later (a callee defined
/// after this def is still an edge, so the list is kept unfiltered).
[[nodiscard]] AlVal xae_xat_heads_all(auto body) {
  return xae_xat_heads_l(body, nullptr);
}

/// Tests whether the compiler can see a static type for one argument expression. Only a call to a user def that
/// declares no return type is opaque; literals, variables, builtins and typed defs all carry a type.
[[nodiscard]] bool xae_xat_ty_known_p(auto e, auto smap) {
  if (!al_is_pair(e)) {
    return true;
  } else if (!al_truthy(xae_proper_list_p(e))) {
    return true;
  } else if (!(al_is_sym(al_head(e)) && (!al_is_null(al_head(e))))) {
    return true;
  } else {
    return al_is_null(al_get(smap, al_sym(al_cat("__xat_noret:", al_string_downcase(al_str(al_head(e)))))));
  }
}

/// Tests whether some argument sitting at a parameter declared with type parameter `tp` has a visible type.
[[nodiscard]] bool xae_xat_tp_inferable_p(auto ps, auto args, std::string tp, auto smap) {
  if ((!al_is_pair(ps)) || (!al_is_pair(args))) {
    return false;
  } else if (al_is_pair(al_head(ps)) &&
    al_is_pair(al_tail(al_head(ps))) &&
    al_is_sym(al_head(al_tail(al_head(ps)))) &&
    (!al_is_null(al_head(al_tail(al_head(ps))))) &&
    al_equal(al_string_downcase(al_str(al_head(al_tail(al_head(ps))))), tp) &&
    xae_xat_ty_known_p(al_head(args), smap)) {
    return true;
  } else {
    return xae_xat_tp_inferable_p(al_tail(ps), al_tail(args), tp, smap);
  }
}

/// Rejects a call that leaves a constrained type parameter undetermined: with no call-site type to unify against,
/// the monomorphizer has no instance to emit, so this is a compile-time error and never a run-time dispatch.
[[nodiscard]] AlVal xae_xat_chk_cons(auto cns, auto ps, auto args, std::string hn, auto smap) {
  if (!al_is_pair(cns)) {
    return true;
  } else {
    const auto tp = al_head(al_head(cns));
    const auto pos = xae_tcon_params_of(ps, tp, nullptr);
    if (al_is_null(pos) || xae_xat_tp_inferable_p(ps, args, tp, smap)) {
      return xae_xat_chk_cons(al_tail(cns), ps, args, hn, smap);
    } else {
      return xae_raise(al_cat("Type error: cannot infer type argument ", tp, " of constrained generic ", hn));
    }
  }
}

/// Resolves a declared type expression to a concrete impl target type name (expanding aliases and ignoring active
/// type parameters), or "" when the type is generic, container-shaped, unknown, or not well formed. The prescan and
/// the audits read unvalidated annotations, so a malformed one (dotted, bad arity) is left to the def's own check.
[[nodiscard]] std::string xae_xat_decl_tyname(auto texpr, auto tpset, auto smap) {
  if (al_is_null(texpr) || (!(al_truthy(xae_type_expr_p(texpr, smap, tpset))))) {
    return "";
  } else {
    const auto typ = xae_expand_type(texpr, smap, tpset, AlMap{}, AlMap{});
    if (al_is_sym(typ) && (!al_is_null(typ))) {
      const auto nm = al_string_downcase(al_str(typ));
      if (al_has(tpset, nm)) {
        return "";
      } else if (al_equal(nm, "fixnum")) {
        return "i64";
      } else if (al_equal(nm, "number")) {
        return "num";
      } else if (al_equal(nm, "float")) {
        return "f64";
      } else if (al_equal(nm, "string")) {
        return "str";
      } else if (al_equal(nm, "symbol")) {
        return "sym";
      } else if (al_equal(nm, "boolean")) {
        return "bool";
      } else if (xae_impl_target_ok_p(nm, smap)) {
        return nm;
      } else if (al_is_null(xae_lookup_alias(nm, smap)) &&
        al_equal(al_get(smap, al_sym(al_cat("__typ_decl:", nm))), int64_t{0})) {
        return nm;
      } else {
        return "";
      }
    } else {
      return "";
    }
  }
}

/// Returns the owning ADT type name of a registered variant symbol, or "" when `s` is not an ADT variant.
[[nodiscard]] std::string xae_xat_dvar_owner(AlSym s, auto smap) {
  const auto hit = xae_dvar_lookup(s, smap);
  if (al_is_null(hit)) {
    return "";
  } else {
    const auto tg = al_head(hit);
    const auto base = al_if((al_is_int(tg) && (!al_is_f64(tg)) && al_truthy(xae_fix61p(tg)) && (tg >= int64_t{1000})), [&]() { return (tg - al_mod((tg - int64_t{1000}), int64_t{64})); }, [&]() { return int64_t{-1}; });
    const auto nm = al_if((base >= int64_t{0}), [&]() { return al_get(smap, al_sym(al_cat("__data_base:", al_str(base)))); }, [&]() { return nullptr; });
    if (al_is_str(nm)) {
      return nm;
    } else {
      return "";
    }
  }
}

/// Concrete type of a quoted literal datum, matching xa-tr-quote-ty in src/xa_comp_traits.aln.
[[nodiscard]] std::string xae_xat_quote_ty(auto args) {
  if (!al_is_pair(args)) {
    return "";
  } else {
    const auto q = al_head(args);
    if (al_is_null(q)) {
      return "";
    } else if (al_is_str(q)) {
      return "str";
    } else if (al_is_f64(q)) {
      return "f64";
    } else if (al_is_int(q)) {
      if (al_truthy(xae_fix61p(q))) {
        return "i64";
      } else {
        return "";
      }
    } else if (al_is_sym(q)) {
      return "sym";
    } else {
      return "";
    }
  }
}

/// Tests whether every inferred type in a non-empty list equals `want`.
[[nodiscard]] bool xae_xat_all_ty_p(auto tys, std::string want) {
  if (!al_is_pair(tys)) {
    return true;
  } else if (al_equal(al_head(tys), want)) {
    return xae_xat_all_ty_p(al_tail(tys), want);
  } else {
    return false;
  }
}

/// Conservative static return type of an ordinary call: checks user-defined functions first (including
/// untyped/forward definitions that shadow builtins), then constructors, ADT variants, and core builtins.
[[nodiscard]] std::string xae_xat_call_ret_ty(std::string hn, auto atys, auto smap) {
  const auto fk = al_sym(al_cat("__xat_fn:", hn));
  if (al_has(smap, fk)) {
    const auto ret = al_get(smap, fk);
    if (al_is_str(ret)) {
      return ret;
    } else {
      return "";
    }
  } else if ((al_len(hn) > int64_t{5}) &&
    al_equal(al_sub(hn, int64_t{0}, int64_t{5}), "make-") &&
    (!(al_is_null(al_get(smap, al_sym(al_cat("__stype:", al_sub(hn, int64_t{5}, al_len(hn))))))))) {
    return al_sub(hn, int64_t{5}, al_len(hn));
  } else {
    const auto own = xae_xat_dvar_owner(al_sym(hn), smap);
    if (!(al_equal(own, ""))) {
      return own;
    } else if (al_equal(hn, "len") ||
      al_equal(hn, "fx+") ||
      al_equal(hn, "fx-") ||
      al_equal(hn, "fx*") ||
      al_equal(hn, "fx/") ||
      al_equal(hn, "string-find") ||
      al_equal(hn, "int") ||
      al_equal(hn, "byte")) {
      return "i64";
    } else if (al_equal(hn, "cat") ||
      al_equal(hn, "str") ||
      al_equal(hn, "sub") ||
      al_equal(hn, "string-downcase") ||
      al_equal(hn, "string-upcase") ||
      al_equal(hn, "format-sexp")) {
      return "str";
    } else if (al_equal(hn, "sym")) {
      return "sym";
    } else if (al_equal(hn, "f64+") ||
      al_equal(hn, "f64-") ||
      al_equal(hn, "f64*") ||
      al_equal(hn, "f64/") ||
      al_equal(hn, "float")) {
      return "f64";
    } else if (al_equal(hn, "null") ||
      al_equal(hn, "pairp") ||
      al_equal(hn, "vecp") ||
      al_equal(hn, "mapp") ||
      al_equal(hn, "numberp") ||
      al_equal(hn, "stringp") ||
      al_equal(hn, "symbolp") ||
      al_equal(hn, "f64p") ||
      al_equal(hn, "not") ||
      al_equal(hn, "equal") ||
      al_equal(hn, "eq") ||
      al_equal(hn, "<") ||
      al_equal(hn, ">") ||
      al_equal(hn, "<=") ||
      al_equal(hn, ">=") ||
      al_equal(hn, "=") ||
      al_equal(hn, "fx<") ||
      al_equal(hn, "fx>") ||
      al_equal(hn, "fx<=") ||
      al_equal(hn, "fx>=") ||
      al_equal(hn, "fx=") ||
      al_equal(hn, "f64<") ||
      al_equal(hn, "f64>") ||
      al_equal(hn, "f64=")) {
      return "bool";
    } else if ((al_equal(hn, "+") || al_equal(hn, "-") || al_equal(hn, "*")) && al_is_pair(atys)) {
      if (xae_xat_all_ty_p(atys, "i64")) {
        return "i64";
      } else if (xae_xat_all_ty_p(atys, "f64")) {
        return "f64";
      } else {
        return "";
      }
    } else {
      return "";
    }
  }
}

/// Adds the names a def/lambda/bind/mv-let parameter list introduces to the shadow/type map (skipping &rest).
[[nodiscard]] AlVal xae_xat_shadow_params(auto ps, auto sh, auto tpset, auto smap) {
  if (!al_is_pair(ps)) {
    return sh;
  } else {
    const auto p = al_head(ps);
    return xae_xat_shadow_params(
      al_tail(ps),
      [&]() -> AlVal {
        if (al_truthy(xae_rest_marker_p(p))) {
          return sh;
        } else if (al_is_sym(p) && (!al_is_null(p))) {
          return al_put(sh, al_string_downcase(al_str(p)), "");
        } else if (al_is_pair(p) && al_is_sym(al_head(p)) && (!al_is_null(al_head(p)))) {
          const auto ty = al_if(al_is_pair(al_tail(p)), [&]() { return xae_xat_decl_tyname(al_head(al_tail(p)), tpset, smap); }, [&]() { return ""; });
          return al_put(sh, al_string_downcase(al_str(al_head(p))), ty);
        } else {
          return sh;
        }
      }(),
      tpset,
      smap
    );
  }
}

/// Pushes every element (and dotted tail) of a sub-pattern list onto the pattern-binder extraction stack.
[[nodiscard]] AlVal xae_xat_pat_push(auto xs, auto stk) {
  if (al_is_null(xs)) {
    return stk;
  } else if (al_is_pair(xs)) {
    return xae_xat_pat_push(al_tail(xs), al_cons(al_head(xs), stk));
  } else {
    return al_cons(xs, stk);
  }
}

/// Extracts pattern-bound variable names into `sh` (mapped to unknown type "") so match/recv-match binders
/// shadow generics, trait methods, and outer typed bindings without treating constructors or literals as binders.
[[nodiscard]] AlVal xae_xat_shadow_pat_loop(auto stk, auto sh, auto smap) {
  if (al_is_null(stk)) {
    return sh;
  } else {
    const auto p = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_null(p) || al_eq(p, true) || al_is_int(p) || al_is_str(p)) {
      return xae_xat_shadow_pat_loop(rem, sh, smap);
    } else if (al_is_sym(p)) {
      const auto s = al_string_downcase(al_str(p));
      if (al_equal(s, "_") ||
        al_equal(s, "nil") ||
        al_equal(s, "t") ||
        (!(al_is_null(xae_dvar_lookup(p, smap))))) {
        return xae_xat_shadow_pat_loop(rem, sh, smap);
      } else {
        return xae_xat_shadow_pat_loop(rem, al_put(sh, s, ""), smap);
      }
    } else if (al_is_pair(p)) {
      if (al_is_sym(al_head(p)) &&
        al_truthy([&]() -> AlVal {
          const auto hn = al_string_downcase(al_str(al_head(p)));
          return (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"));
        }())) {
        return xae_xat_shadow_pat_loop(rem, sh, smap);
      } else {
        return xae_xat_shadow_pat_loop(xae_xat_pat_push(al_tail(p), rem), sh, smap);
      }
    } else {
      return xae_xat_shadow_pat_loop(rem, sh, smap);
    }
  }
}

/// Shadowing scope of one match/recv-match arm pattern: a bare top-level `else` catch-all binds nothing.
[[nodiscard]] AlVal xae_xat_shadow_pat(auto pat, auto sh, auto smap) {
  if (al_is_sym(pat) && (!al_is_null(pat)) && al_equal(al_string_downcase(al_str(pat)), "else")) {
    return sh;
  } else {
    return xae_xat_shadow_pat_loop(al_list(pat), sh, smap);
  }
}

/// Concrete type one trait parameter or return demands at a statically known dispatch type `dty`, or "".
[[nodiscard]] std::string xae_xat_trait_param_want(auto pty, std::string tp, std::string dty, auto smap) {
  if (al_is_sym(pty) && (!al_is_null(pty)) && al_equal(al_string_downcase(al_str(pty)), tp)) {
    return dty;
  } else {
    return xae_xat_decl_tyname(pty, AlMap{}, smap);
  }
}

/// Rejects a trait-method call whose statically known arguments disagree with the trait signature at `dty`.
[[nodiscard]] AlVal xae_xat_chk_trait_args(auto ps, auto atys, std::string tp, std::string dty, std::string hn, int64_t i, auto smap) {
  if ((!al_is_pair(ps)) || (!al_is_pair(atys))) {
    return true;
  } else {
    const auto p = al_head(ps);
    const auto want = al_if((al_is_pair(p) && al_is_pair(al_tail(p))), [&]() { return xae_xat_trait_param_want(al_head(al_tail(p)), tp, dty, smap); }, [&]() { return ""; });
    const auto got = al_head(atys);
    if ((!(al_equal(want, ""))) && (!(al_equal(got, ""))) && (!(xae_tyname_sub_p(got, want)))) {
      return xae_raise(al_cat("Type error: argument ", al_str(i), " of trait method ", hn, " expects ", want, " but got ", got));
    } else {
      return xae_xat_chk_trait_args(
        al_tail(ps),
        al_tail(atys),
        tp,
        dty,
        hn,
        al_fx_add(i, int64_t{1}),
        smap
      );
    }
  }
}

/// Resolves the unique type a constrained generic type parameter is bound to by statically typed args, each argument
/// standing for the impl key its type selects under the first constraint trait (as at run time), joined up the
/// i64 <: int <: num order; two keys that do not join (i64 and f64 impls both present) are the conflict error.
[[nodiscard]] std::string xae_xat_chk_gen_tp_ty(auto ps, auto atys, std::string tp, auto traits, auto smap, std::string found) {
  if ((!al_is_pair(ps)) || (!al_is_pair(atys))) {
    return found;
  } else {
    const auto p = al_head(ps);
    const auto matches = (al_is_pair(p) &&
      al_is_pair(al_tail(p)) &&
      al_is_sym(al_head(al_tail(p))) &&
      (!al_is_null(al_head(al_tail(p)))) &&
      al_equal(al_string_downcase(al_str(al_head(al_tail(p)))), tp));
    const auto got = [&]() -> AlVal {
      if (al_truthy(matches) && al_is_pair(traits)) {
        return xae_xat_arg_key(al_head(traits), al_head(atys), smap);
      } else if (al_truthy(matches)) {
        return al_head(atys);
      } else {
        return "";
      }
    }();
    if (al_equal(got, "")) {
      return xae_xat_chk_gen_tp_ty(al_tail(ps), al_tail(atys), tp, traits, smap, found);
    } else if (al_equal(found, "")) {
      return xae_xat_chk_gen_tp_ty(al_tail(ps), al_tail(atys), tp, traits, smap, got);
    } else if (!(al_equal(xae_tyname_join(found, got), ""))) {
      return xae_xat_chk_gen_tp_ty(
        al_tail(ps),
        al_tail(atys),
        tp,
        traits,
        smap,
        xae_tyname_join(found, got)
      );
    } else {
      return xae_raise(al_cat("Type error: type parameter ", tp, " is bound to both ", found, " and ", got, " in the same call"));
    }
  }
}

/// Checks statically known type-parameter bindings of a constrained generic call for conflicts and missing impls.
[[nodiscard]] AlVal xae_xat_chk_gen_impls(auto cns, auto ps, auto atys, auto smap, bool chk_impls) {
  if (!al_is_pair(cns)) {
    return true;
  } else {
    const auto tp = al_head(al_head(cns));
    const auto ty = xae_xat_chk_gen_tp_ty(ps, atys, tp, al_tail(al_head(cns)), smap, "");
    if (chk_impls && (!(al_equal(ty, "")))) {
      (void)(xae_tcon_chk_traits(al_tail(al_head(cns)), tp, ty, smap));
    } else {
      (void)(true);
    }
    return xae_xat_chk_gen_impls(al_tail(cns), ps, atys, smap, chk_impls);
  }
}

/// Static impl key of one statically typed argument: the impl its type selects, else the type itself ("" unknown).
[[nodiscard]] std::string xae_xat_arg_key(std::string tr, std::string ty, auto smap) {
  if (al_equal(ty, "")) {
    return "";
  } else {
    const auto k = xae_trait_resolve_name(tr, ty, smap);
    if (al_is_null(k)) {
      return ty;
    } else {
      return k;
    }
  }
}

/// Joins the static impl keys of the arguments declared with the trait's type variable (unknown ones skipped), or ""
/// on conflict; the static mirror of xae-trait-join-keys.
[[nodiscard]] std::string xae_xat_join_keys(auto ps, auto atys, std::string tp, std::string tr, auto smap, std::string acc) {
  if ((!al_is_pair(ps)) || (!al_is_pair(atys))) {
    return acc;
  } else {
    const auto p = al_head(ps);
    const auto k = [&]() -> AlVal {
      if (al_is_pair(p) &&
        al_is_pair(al_tail(p)) &&
        al_is_sym(al_head(al_tail(p))) &&
        (!al_is_null(al_head(al_tail(p)))) &&
        al_equal(al_string_downcase(al_str(al_head(al_tail(p)))), tp)) {
        return xae_xat_arg_key(tr, al_head(atys), smap);
      } else {
        return "";
      }
    }();
    if (al_equal(k, "")) {
      return xae_xat_join_keys(al_tail(ps), al_tail(atys), tp, tr, smap, acc);
    } else if (al_equal(acc, "")) {
      return xae_xat_join_keys(al_tail(ps), al_tail(atys), tp, tr, smap, k);
    } else if (al_equal(xae_tyname_join(acc, k), "")) {
      return "";
    } else {
      return xae_xat_join_keys(al_tail(ps), al_tail(atys), tp, tr, smap, xae_tyname_join(acc, k));
    }
  }
}

/// Static dispatch type of a trait call, mirroring xae-trait-disp-key: the joined key of the type-variable arguments
/// when it joins, else the self argument's static type ("" when unknown).
[[nodiscard]] std::string xae_xat_disp_ty(auto ps, auto atys, std::string tp, std::string tr, int64_t self, int64_t got, auto smap) {
  const auto j = xae_xat_join_keys(ps, atys, tp, tr, smap, "");
  if (!(al_equal(j, ""))) {
    return j;
  } else if ((self >= int64_t{0}) && (self < got)) {
    return al_nth(self, atys);
  } else {
    return "";
  }
}

/// Audits one call head: checks unshadowed trait methods (arity, missing impl when `chk-impls`, arg types) and
/// constrained generics (arity, inferability, conflicting/missing impls), returning the inferred concrete type.
[[nodiscard]] std::string xae_xat_audit_call(std::string hn, auto args, auto atys, auto sh, auto smap, bool chk_impls) {
  if (al_has(sh, hn)) {
    return "";
  } else {
    const auto tr = xae_trait_of_method(hn, smap);
    if (!al_is_null(tr)) {
      const auto trec = xae_lookup_trait(tr, smap);
      const auto mrec = al_if(al_is_null(trec), [&]() { return nullptr; }, [&]() { return xae_trait_method_rec(al_at_c<2>(trec), hn); });
      if (al_is_null(mrec)) {
        return "";
      } else {
        const auto ps = al_at_c<1>(mrec);
        const auto ret = al_at_c<2>(mrec);
        const auto self = al_at_c<4>(mrec);
        const auto ar = al_at_c<5>(mrec);
        const auto tp = al_at_c<1>(trec);
        const auto got = xae_proper_list_len_loop(args, int64_t{0});
        if (!(got == ar)) {
          return xae_raise(al_cat("Type error: trait method ", hn, " expects ", al_str(ar), " arguments"));
        } else if (al_truthy(xae_t15_mp_trait_p(trec))) {
          return "";
        } else {
          const auto dty = xae_xat_disp_ty(ps, atys, tp, tr, self, got, smap);
          if (chk_impls && (!(al_equal(dty, ""))) && al_is_null(xae_trait_resolve_name(tr, dty, smap))) {
            (void)(xae_raise(al_cat("Type error: type ", dty, " does not implement trait ", tr, " (calling trait method ", hn, ")")));
          } else {
            (void)(true);
          }
          (void)(xae_xat_chk_trait_args(ps, atys, tp, dty, hn, int64_t{1}, smap));
          return xae_xat_trait_param_want(ret, tp, dty, smap);
        }
      }
    } else {
      const auto cns = al_get(smap, al_sym(al_cat("__xat_gcons:", hn)));
      if (al_is_null(cns)) {
        return xae_xat_call_ret_ty(hn, atys, smap);
      } else {
        const auto ps = al_get(smap, al_sym(al_cat("__xat_gparams:", hn)));
        const auto declared = xae_proper_list_len_loop(ps, int64_t{0});
        const auto got = xae_proper_list_len_loop(args, int64_t{0});
        if (!(declared == got)) {
          return xae_raise(al_cat("Type error: constrained generic ", hn, " expects ", al_str(declared), " arguments"));
        } else {
          (void)(xae_xat_chk_cons(cns, ps, args, hn, smap));
          (void)(xae_xat_chk_gen_impls(cns, ps, atys, smap, chk_impls));
          const auto ret = al_get(smap, al_sym(al_cat("__xat_fn:", hn)));
          if (al_is_str(ret)) {
            return ret;
          } else {
            return "";
          }
        }
      }
    }
  }
}

/// Audits a list of call arguments in order, returning their inferred static type names.
[[nodiscard]] AlVal xae_xat_audit_args(auto fs, auto sh, auto smap, bool chk_impls, auto acc) {
  if (!al_is_pair(fs)) {
    return al_reverse(acc);
  } else {
    const auto ty = xae_xat_audit_form(al_head(fs), sh, smap, chk_impls);
    return xae_xat_audit_args(al_tail(fs), sh, smap, chk_impls, al_cons(ty, acc));
  }
}

/// Audits the steps of a `->>` pipeline, including bare-symbol steps, threading the prior expression and type as
/// each step's trailing argument.
[[nodiscard]] std::string xae_xat_audit_thread(auto steps, auto cur_expr, std::string cur_ty, auto sh, auto smap, bool chk_impls) {
  if (!al_is_pair(steps)) {
    return cur_ty;
  } else {
    const auto s = al_head(steps);
    if (al_is_sym(s) && (!al_is_null(s))) {
      const auto hn = al_string_downcase(al_str(s));
      const auto nt = xae_xat_audit_call(hn, al_list(cur_expr), al_list(cur_ty), sh, smap, chk_impls);
      return xae_xat_audit_thread(al_tail(steps), al_list(s, cur_expr), nt, sh, smap, chk_impls);
    } else if (al_is_pair(s) &&
      al_truthy(xae_proper_list_p(s)) &&
      al_is_sym(al_head(s)) &&
      (!al_is_null(al_head(s)))) {
      const auto hn = al_string_downcase(al_str(al_head(s)));
      if (al_equal(hn, "quote") || al_equal(hn, "quasiquote")) {
        return xae_xat_audit_thread(al_tail(steps), s, "", sh, smap, chk_impls);
      } else {
        const auto atys0 = xae_xat_audit_args(al_tail(s), sh, smap, chk_impls, nullptr);
        const auto args = al_append(al_tail(s), al_list(cur_expr));
        const auto atys = al_append(atys0, al_list(cur_ty));
        const auto nt = xae_xat_audit_call(hn, args, atys, sh, smap, chk_impls);
        return xae_xat_audit_thread(al_tail(steps), al_cons(al_head(s), args), nt, sh, smap, chk_impls);
      }
    } else {
      (void)(xae_xat_audit_form(s, sh, smap, chk_impls));
      return xae_xat_audit_thread(al_tail(steps), s, "", sh, smap, chk_impls);
    }
  }
}

/// Audits `case` clause bodies while leaving each clause's literal datum key list alone.
[[nodiscard]] AlVal xae_xat_audit_case_cls(auto cls, auto sh, auto smap, bool chk_impls) {
  if (!al_is_pair(cls)) {
    return true;
  } else {
    if (al_is_pair(al_head(cls))) {
      (void)(xae_xat_audit_seq(al_tail(al_head(cls)), sh, smap, chk_impls));
    } else {
      (void)("");
    }
    return xae_xat_audit_case_cls(al_tail(cls), sh, smap, chk_impls);
  }
}

/// Audits `cond` clauses as expression lists rather than calls, returning the common type if all arms agree.
[[nodiscard]] std::string xae_xat_audit_cond_cls(auto cls, auto sh, auto smap, bool chk_impls, std::string cur, bool first) {
  if (!al_is_pair(cls)) {
    if (first) {
      return "";
    } else {
      return cur;
    }
  } else {
    const auto cl = al_head(cls);
    const auto ty = al_if(al_is_pair(cl), [&]() { return xae_xat_audit_seq(cl, sh, smap, chk_impls); }, [&]() { return ""; });
    const auto next = [&]() -> AlVal {
      if (first) {
        return ty;
      } else if ((!(al_equal(cur, ""))) && al_equal(cur, ty)) {
        return cur;
      } else {
        return "";
      }
    }();
    return xae_xat_audit_cond_cls(al_tail(cls), sh, smap, chk_impls, next, false);
  }
}

/// Audits `match` / `recv-match` arms (including `:when` guards and `recv-match` `(:after ms)` timeouts) with
/// per-arm pattern-bound variables shadowing outer generics, trait methods, and typed locals.
[[nodiscard]] AlVal xae_xat_audit_match_cls(auto cls, bool is_recv, auto sh, auto smap, bool chk_impls) {
  if (!al_is_pair(cls)) {
    return true;
  } else {
    const auto cl = al_head(cls);
    if (al_is_pair(cl)) {
      const auto pat = al_head(cl);
      const auto crem = al_tail(cl);
      if (is_recv &&
        al_is_pair(pat) &&
        al_is_sym(al_head(pat)) &&
        al_equal(al_string_downcase(al_str(al_head(pat))), ":after") &&
        al_is_pair(al_tail(pat))) {
        (void)(xae_xat_audit_form(al_head(al_tail(pat)), sh, smap, chk_impls));
        (void)(xae_xat_audit_seq(crem, sh, smap, chk_impls));
      } else {
        const auto sh2 = xae_xat_shadow_pat(pat, sh, smap);
        if (al_is_pair(crem) &&
          al_is_sym(al_head(crem)) &&
          al_equal(al_string_downcase(al_str(al_head(crem))), ":when") &&
          al_is_pair(al_tail(crem))) {
          (void)(xae_xat_audit_form(al_head(al_tail(crem)), sh2, smap, chk_impls));
          (void)(xae_xat_audit_seq(al_tail(al_tail(crem)), sh2, smap, chk_impls));
        } else {
          (void)(xae_xat_audit_seq(crem, sh2, smap, chk_impls));
        }
      }
    } else {
      (void)("");
    }
    return xae_xat_audit_match_cls(al_tail(cls), is_recv, sh, smap, chk_impls);
  }
}

/// Audits `let` / `par-let` / `let*` bindings: `let` and `par-let` audit every RHS under `outer-sh` before adding
/// any new name, while `let*` adds each name sequentially after auditing its own RHS.
[[nodiscard]] AlVal xae_xat_audit_let_bnds(auto bnds, auto outer_sh, auto cur_sh, bool is_star, auto smap, bool chk_impls) {
  if (!al_is_pair(bnds)) {
    return cur_sh;
  } else {
    const auto b = al_head(bnds);
    if (!al_is_pair(b)) {
      return xae_xat_audit_let_bnds(al_tail(bnds), outer_sh, cur_sh, is_star, smap, chk_impls);
    } else {
      const auto lhs = al_head(b);
      const auto nm = [&]() -> AlVal {
        if (al_is_sym(lhs) && (!al_is_null(lhs))) {
          return al_string_downcase(al_str(lhs));
        } else if (al_is_pair(lhs) && al_is_sym(al_head(lhs)) && (!al_is_null(al_head(lhs)))) {
          return al_string_downcase(al_str(al_head(lhs)));
        } else {
          return "";
        }
      }();
      const auto dty = al_if((al_is_pair(lhs) && al_is_pair(al_tail(lhs))), [&]() { return xae_xat_decl_tyname(al_head(al_tail(lhs)), AlMap{}, smap); }, [&]() { return ""; });
      const auto rhs_sh = al_if(is_star, [&]() { return cur_sh; }, [&]() { return outer_sh; });
      const auto rhs_ty = al_if(al_is_pair(al_tail(b)), [&]() { return xae_xat_audit_seq(al_tail(b), rhs_sh, smap, chk_impls); }, [&]() { return ""; });
      const auto vty = al_if((!(al_equal(dty, ""))), [&]() { return dty; }, [&]() { return rhs_ty; });
      const auto next_sh = al_if(al_equal(nm, ""), [&]() { return cur_sh; }, [&]() { return al_put(cur_sh, nm, vty); });
      return xae_xat_audit_let_bnds(al_tail(bnds), outer_sh, next_sh, is_star, smap, chk_impls);
    }
  }
}

/// Walks depth-0 unquote holes inside a quasiquote template for static trait/generic checks.
[[nodiscard]] AlVal xae_xat_audit_qq(auto q, int64_t depth, auto sh, auto smap, bool chk_impls) {
  if (!al_is_pair(q)) {
    return true;
  } else if (al_is_sym(al_head(q)) && al_is_pair(al_tail(q)) && al_is_null(al_tail(al_tail(q)))) {
    const auto hn = al_string_downcase(al_str(al_head(q)));
    if (al_equal(hn, "unquote") || al_equal(hn, "unquote-splicing")) {
      if (depth == int64_t{0}) {
        (void)(xae_xat_audit_form(al_head(al_tail(q)), sh, smap, chk_impls));
        return true;
      } else {
        return xae_xat_audit_qq(al_head(al_tail(q)), al_fx_sub(depth, int64_t{1}), sh, smap, chk_impls);
      }
    } else if (al_equal(hn, "quasiquote")) {
      return xae_xat_audit_qq(al_head(al_tail(q)), al_fx_add(depth, int64_t{1}), sh, smap, chk_impls);
    } else {
      (void)(xae_xat_audit_qq(al_head(q), depth, sh, smap, chk_impls));
      return xae_xat_audit_qq(al_tail(q), depth, sh, smap, chk_impls);
    }
  } else {
    (void)(xae_xat_audit_qq(al_head(q), depth, sh, smap, chk_impls));
    return xae_xat_audit_qq(al_tail(q), depth, sh, smap, chk_impls);
  }
}

/// Walks one body form for static trait/generic checks (bare trait/generic values, wrong arity, arg-type
/// mismatches, uninferable generics, and missing impls) while respecting every lexical binding scope.
[[nodiscard]] std::string xae_xat_audit_form(auto f, auto sh, auto smap, bool chk_impls) {
  if (al_is_null(f)) {
    return "";
  } else if (al_eq(f, true)) {
    return "bool";
  } else if (al_is_str(f)) {
    return "str";
  } else if (al_is_f64(f)) {
    return "f64";
  } else if (al_is_int(f)) {
    if (al_truthy(xae_fix61p(f))) {
      return "i64";
    } else {
      return "";
    }
  } else if (al_is_sym(f)) {
    const auto s = al_string_downcase(al_str(f));
    if (al_has(sh, s)) {
      return al_narrow<std::string>(al_map_get_or(sh, s, ""));
    } else if (!(al_is_null(xae_trait_of_method(s, smap)))) {
      return xae_raise(al_cat("Unbound variable: ", al_str(f)));
    } else if (!(al_is_null(al_get(smap, al_sym(al_cat("__xat_gcons:", s)))))) {
      return xae_raise(al_cat("Unbound variable: ", al_str(f)));
    } else {
      return "";
    }
  } else if (!al_is_pair(f)) {
    return "";
  } else if (!al_truthy(xae_proper_list_p(f))) {
    return "";
  } else if (!(al_is_sym(al_head(f)) && (!al_is_null(al_head(f))))) {
    (void)(xae_xat_audit_seq(f, sh, smap, chk_impls));
    return "";
  } else {
    const auto hn = al_string_downcase(al_str(al_head(f)));
    const auto rest = al_tail(f);
    if (al_equal(hn, "quote")) {
      return xae_xat_quote_ty(rest);
    } else if (al_equal(hn, "pack-dyn")) {
      if (al_is_pair(rest) && al_is_pair(al_tail(rest))) {
        (void)(xae_xat_audit_form(al_head(al_tail(rest)), sh, smap, chk_impls));
      } else {
        (void)("");
      }
      return "";
    } else if (al_equal(hn, "__xa_vec_lit") || al_equal(hn, "ffi-callback")) {
      return "";
    } else if (al_equal(hn, "quasiquote")) {
      if (al_is_pair(rest)) {
        (void)(xae_xat_audit_qq(al_head(rest), int64_t{0}, sh, smap, chk_impls));
      } else {
        (void)(true);
      }
      return "";
    } else if (al_equal(hn, "match")) {
      if (al_is_pair(rest)) {
        (void)(xae_xat_audit_form(al_head(rest), sh, smap, chk_impls));
        (void)(xae_xat_audit_match_cls(al_tail(rest), false, sh, smap, chk_impls));
      } else {
        (void)(true);
      }
      return "";
    } else if (al_equal(hn, "recv-match")) {
      (void)(xae_xat_audit_match_cls(rest, true, sh, smap, chk_impls));
      return "";
    } else if (al_equal(hn, "case")) {
      if (al_is_pair(rest)) {
        (void)(xae_xat_audit_form(al_head(rest), sh, smap, chk_impls));
        (void)(xae_xat_audit_case_cls(al_tail(rest), sh, smap, chk_impls));
      } else {
        (void)(true);
      }
      return "";
    } else if (al_equal(hn, "cond")) {
      return xae_xat_audit_cond_cls(rest, sh, smap, chk_impls, "", true);
    } else if (al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) {
      if (al_is_pair(rest)) {
        const auto sh2 = xae_xat_audit_let_bnds(al_head(rest), sh, sh, al_equal(hn, "let*"), smap, chk_impls);
        return xae_xat_audit_seq(al_tail(rest), sh2, smap, chk_impls);
      } else {
        return "";
      }
    } else if (al_equal(hn, "bind") || al_equal(hn, "mv-let")) {
      if (al_is_pair(rest) && al_is_pair(al_tail(rest))) {
        (void)(xae_xat_audit_form(al_head(al_tail(rest)), sh, smap, chk_impls));
        return xae_xat_audit_seq(
          al_tail(al_tail(rest)),
          xae_xat_shadow_params(al_head(rest), sh, AlMap{}, smap),
          smap,
          chk_impls
        );
      } else {
        return "";
      }
    } else if (al_equal(hn, "lambda")) {
      if (al_is_pair(rest)) {
        const auto after = al_tail(rest);
        const auto body = [&]() -> AlVal {
          if (al_is_pair(after) &&
            al_is_sym(al_head(after)) &&
            al_equal(al_string_downcase(al_str(al_head(after))), "->") &&
            al_is_pair(al_tail(after))) {
            return al_tail(al_tail(after));
          } else {
            return after;
          }
        }();
        (void)(xae_xat_audit_seq(
          body,
          xae_xat_shadow_params(al_head(rest), sh, AlMap{}, smap),
          smap,
          chk_impls
        ));
      } else {
        (void)("");
      }
      return "";
    } else if (al_equal(hn, "->>")) {
      if (al_is_pair(rest)) {
        const auto t0 = xae_xat_audit_form(al_head(rest), sh, smap, chk_impls);
        return xae_xat_audit_thread(al_tail(rest), al_head(rest), t0, sh, smap, chk_impls);
      } else {
        return "";
      }
    } else if (al_equal(hn, "if")) {
      const auto atys = xae_xat_audit_args(rest, sh, smap, chk_impls, nullptr);
      if ((xae_proper_list_len_loop(atys, int64_t{0}) == int64_t{3}) &&
        (!(al_equal(al_head(al_tail(atys)), ""))) &&
        al_equal(al_head(al_tail(atys)), al_nth(int64_t{2}, atys))) {
        return al_head(al_tail(atys));
      } else {
        return "";
      }
    } else if (al_equal(hn, "progn") || al_equal(hn, "with-arena") || al_equal(hn, "catch-return")) {
      return xae_xat_audit_seq(rest, sh, smap, chk_impls);
    } else if (al_equal(hn, "and") || al_equal(hn, "or")) {
      (void)(xae_xat_audit_seq(rest, sh, smap, chk_impls));
      return "";
    } else {
      const auto atys = xae_xat_audit_args(rest, sh, smap, chk_impls, nullptr);
      return xae_xat_audit_call(hn, rest, atys, sh, smap, chk_impls);
    }
  }
}

/// Walks a sequence of expression forms, returning the inferred static type of the last expression (or "").
[[nodiscard]] std::string xae_xat_audit_seq(auto fs, auto sh, auto smap, bool chk_impls) {
  if (!al_is_pair(fs)) {
    return "";
  } else {
    const auto ty = xae_xat_audit_form(al_head(fs), sh, smap, chk_impls);
    if (al_is_pair(al_tail(fs))) {
      return xae_xat_audit_seq(al_tail(fs), sh, smap, chk_impls);
    } else {
      return ty;
    }
  }
}

/// Audits the body and contract clauses of one def or impl method under its parameter shadow/type map.
[[nodiscard]] AlVal xae_xat_audit_def_parts(auto body, auto reqs, auto ens, auto decs, auto sh, std::string rty, auto smap, bool chk_impls) {
  (void)(xae_xat_audit_seq(reqs, sh, smap, chk_impls));
  (void)(xae_xat_audit_seq(decs, sh, smap, chk_impls));
  (void)(xae_xat_audit_seq(body, sh, smap, chk_impls));
  if (al_is_pair(ens)) {
    (void)(xae_xat_audit_seq(ens, al_put(sh, "result", rty), smap, chk_impls));
  } else {
    (void)("");
  }
  return true;
}

