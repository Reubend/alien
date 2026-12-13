// [Alien pure view (cpp) | 164 fns, 0 structs | 0 effectful]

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
template <typename T> inline bool al_is_map(const T& x) {
  if constexpr (requires { typename std::decay_t<T>::mapped_type; }) { (void)x; return true; }
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_map(*x);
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
template <typename T> inline double al_f64(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (std::is_arithmetic_v<D> && !std::is_same_v<D, bool>) return static_cast<double>(x);
  else if constexpr (std::is_same_v<D, AlVal>) return static_cast<double>(x);
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() ? al_f64(*x) : 0.0;
  else { (void)x; return 0.0; }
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
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}

[[nodiscard]] AlVal xa_air_l_eval_call_control(auto expr, auto hd, auto argc, auto args, auto env, auto fn_sigs, auto in_tail, auto want_mv, auto kstk, auto st);
[[nodiscard]] AlVal xa_air_l_eval_call_region(auto hd, auto argc, auto args, auto env, auto fn_sigs, auto in_tail, auto want_mv, auto kstk, auto st);
[[nodiscard]] AlVal xa_air_l_eval_call_planned(auto hd, auto hn, auto argc, auto args, auto env, auto fn_sigs, auto in_tail, auto want_mv, auto kstk, auto st);
[[nodiscard]] AlVal xa_air_l_send_move_kind(auto e, auto env, auto st);
[[nodiscard]] AlVal xa_air_l_fbip_var_p(auto kind_idx, auto arg_expr, auto env, auto st);
[[nodiscard]] AlVal xa_air_l_ro_upd_idx(auto bn, auto argc);
[[nodiscard]] AlVal xa_air_l_uniq_expr_base(auto e, auto env, auto st);
[[nodiscard]] AlVal xa_air_l_apply_vec_p(auto bn, auto args, auto env, auto st);
[[nodiscard]] AlVal xa_air_l_fbip_upd_lbl(auto hn, auto args, auto env, auto st);
[[nodiscard]] AlVal xa_air_l_apply_dispatch(auto args, auto env, auto fn_sigs);
[[nodiscard]] AlVal xa_air_l_apply_spread_p(auto args, auto env, auto fn_sigs);
[[nodiscard]] AlVal xa_air_l_apply_spread_args(auto args, auto acc);
[[nodiscard]] AlVal xa_air_l_eval(auto expr, auto env, auto in_tail, auto want_mv, auto kstk, auto st);
[[nodiscard]] AlVal xa_air_l_cont(auto vres, auto kstk, auto st);
[[nodiscard]] AlVal xa_air_l_params_add_nil_facts(auto dsts, auto acc);
[[nodiscard]] AlVal xa_air_l_build_blks_u(auto raw_blks, int64_t blk_id, auto lh_tgt, auto blk_acc, int64_t cur_b, auto insts, int64_t i, int64_t ni, AlMap valtbl, auto valord_rev, int64_t vid, AlMap blkidx);
[[nodiscard]] AlVal xa_air_l_def_fn_attrs(auto def_item, auto retcnt);
[[nodiscard]] AlVal xa_air_l_s1_col(auto ps, auto i, auto acc);
[[nodiscard]] AlVal xa_air_l_s1_plan(auto fname, auto body, auto params, auto raw_pnames, auto ptys, auto sq, auto is_main);
[[nodiscard]] AlVal xa_air_l_s1_open(auto x, auto env, auto in_tail, auto want_mv, auto kstk, auto st);
[[nodiscard]] AlVal xa_air_l_s1_pick_set(auto xs, auto mask, auto acc);
[[nodiscard]] AlVal xa_air_l_s1_mark_hdr(auto raw_blks, auto plan);
[[nodiscard]] AlVal xa_air_l_s1_mark_loop(auto bs, auto nm, auto acc);
[[nodiscard]] AlVal xa_air_l_lower_ffi_cb(auto expr, auto in_tail, auto want_mv, auto kstk, auto st);

/// True when leading byte `c0` can begin a special form dispatched by `xa-air-l-eval-call`.
[[nodiscard]] AlVal xa_air_l_special_c0_p(auto c0) {
  return ((c0 == int64_t{45}) ||
    ((c0 >= int64_t{95}) &&
      (c0 <= int64_t{119}) &&
      ((al_shr(int64_t{26174493}, al_fx_sub(c0, int64_t{95})) & int64_t{1}) == int64_t{1})));
}

/// Rewrite a closure call with more than 1030 arguments (past the register + 1024-qword call ABI) into
/// `(apply f (list a...))`, spelled with the shadow-proof `__xa_b_` builtin aliases.
[[nodiscard]] AlVal xa_air_l_wide_call_form(auto fexpr, auto args) {
  return al_list(al_sym("__xa_b_apply"), fexpr, al_cons(al_sym("__xa_b_list"), args));
}

/// Lower list expressions, sending special forms and ordinary calls through separate dispatchers.
[[nodiscard]] AlVal xa_air_l_eval_call(auto expr, auto env, auto in_tail, auto want_mv, auto kstk, auto st) {
  const auto hd = al_head(expr);
  const auto args = al_tail(expr);
  const auto argc = xa_air_l_cw_plen(args, int64_t{0});
  if (argc < int64_t{0}) {
    return xa_air_l_cont(al_list(al_sym("err"), "air-lower: improper list in call"), kstk, st);
  } else if (!al_is_sym(hd)) {
    if (argc > int64_t{1030}) {
      return xa_air_l_eval(xa_air_l_wide_call_form(hd, args), env, in_tail, want_mv, kstk, st);
    } else {
      return xa_air_l_eval_args(
        al_cons(hd, args),
        env,
        al_sym("call-clo"),
        al_list(in_tail, want_mv),
        kstk,
        st
      );
    }
  } else {
    const auto fn_sigs = xa_air_l_st_fnsigs(st);
    return xa_air_l_eval_call_control(
      expr,
      hd,
      argc,
      args,
      env,
      fn_sigs,
      in_tail,
      want_mv,
      kstk,
      st
    );
  }
}

/// Lower literals, lambdas and internal forms before falling through to region/planned calls.
/// Preserves the original `expr` cons identity for `__xa_vec_lit` data-label deduplication.
[[nodiscard]] AlVal xa_air_l_eval_call_literal(auto expr, auto hd, auto argc, auto args, auto env, auto fn_sigs, auto in_tail, auto want_mv, auto kstk, auto st) {
  if (al_eq(hd, al_sym("quote"))) {
    if (!(argc == int64_t{1})) {
      return xa_air_l_cont(al_list(al_sym("err"), "air-lower: quote expects 1 arg"), kstk, st);
    } else {
      const auto qr = xa_air_l_quote_eval(al_head(args), st);
      return xa_air_l_return(al_list(al_sym("ok"), al_head(qr)), in_tail, want_mv, kstk, al_tail(qr));
    }
  } else if (al_eq(hd, al_sym("__xa_vec_lit")) &&
    al_truthy([&]() -> AlVal {
      const auto hn = "__xa_vec_lit";
      return al_equal(hn, "__xa_vec_lit");
    }())) {
    const auto r = xa_air_l_emit_vec_data_src(expr, xa_air_list_to_vec(args), st);
    return xa_air_l_return(al_list(al_sym("ok"), al_head(r)), in_tail, want_mv, kstk, al_tail(r));
  } else if (al_eq(hd, al_sym("__xa_ffi_cb"))) {
    return xa_air_l_lower_ffi_cb(expr, in_tail, want_mv, kstk, st);
  } else if (al_eq(hd, al_sym("__xa_uniq"))) {
    if (argc < int64_t{2}) {
      return xa_air_l_cont(al_list(al_sym("err"), "air-lower: malformed __xa_uniq"), kstk, st);
    } else if (al_truthy(in_tail) ||
      (!(al_equal(want_mv, int64_t{1}))) ||
      (!al_is_str(al_head(args))) ||
      al_truthy(xa_cc_borrow_read_p(al_nth(int64_t{1}, args)))) {
      return xa_air_l_eval(al_nth(int64_t{1}, args), env, in_tail, want_mv, kstk, st);
    } else {
      return xa_air_l_eval(
        al_nth(int64_t{1}, args),
        env,
        nullptr,
        int64_t{1},
        al_cons(al_list(al_sym("uniq-mark"), al_head(args)), kstk),
        st
      );
    }
  } else if (al_eq(hd, al_sym("lambda"))) {
    if (argc < int64_t{2}) {
      return xa_air_l_cont(
        al_list(al_sym("err"), "air-lower: lambda requires params and body"),
        kstk,
        st
      );
    } else {
      const auto lr = xa_air_l_lower_lambda(al_head(args), al_tail(args), env, st);
      if (al_truthy(xa_air_err_p(al_head(lr)))) {
        return xa_air_l_cont(al_list(al_sym("err"), al_tail(al_head(lr))), kstk, al_tail(lr));
      } else {
        return xa_air_l_return(
          al_list(al_sym("ok"), al_tail(al_head(lr))),
          in_tail,
          want_mv,
          kstk,
          al_tail(lr)
        );
      }
    }
  } else if (al_eq(hd, al_sym("__xa_while"))) {
    if (argc < int64_t{1}) {
      return xa_air_l_cont(
        al_list(al_sym("err"), "air-lower: __xa_while requires condition"),
        kstk,
        st
      );
    } else {
      const auto brh = xa_air_l_fresh_blk("wh_", st);
      const auto hdr_b = al_head(brh);
      const auto brb = xa_air_l_fresh_blk("wb_", al_tail(brh));
      const auto body_b = al_head(brb);
      const auto brx = xa_air_l_fresh_blk("wx_", al_tail(brb));
      const auto exit_b = al_head(brx);
      const auto st1 = al_tail(brx);
      [[maybe_unused]] const auto _x_th_1 = st1;
      [[maybe_unused]] const auto _x_th_2 = xa_air_l_close_blk(xa_air_l_jump_term(hdr_b, nullptr, st1), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_air_l_open_blk_mut(hdr_b, nullptr, al_list("loop-header"), _x_th_2);
      return xa_air_l_eval_cond(
        al_head(args),
        env,
        body_b,
        exit_b,
        true,
        true,
        al_cons(al_list(
          al_sym("while-after-cond"),
          body_b,
          exit_b,
          al_tail(args),
          env,
          in_tail,
          want_mv,
          hdr_b
        ), kstk),
        _x_th_3
      );
    }
  } else if (al_eq(hd, al_sym("__xa_setq"))) {
    if (!((argc == int64_t{2}) && al_is_sym(al_head(args)))) {
      return xa_air_l_cont(
        al_list(al_sym("err"), "air-lower: __xa_setq requires var and expr"),
        kstk,
        st
      );
    } else {
      const auto nm = al_str(al_head(args));
      const auto vh = xa_sb_get_val(nm, env);
      if (!(al_is_pair(vh) && al_eq(al_head(vh), al_sym("mut")))) {
        return xa_air_l_cont(
          al_list(
            al_sym("err"),
            al_cat("air-lower: __xa_setq on non-mutable or unbound var ", nm)
          ),
          kstk,
          st
        );
      } else {
        return xa_air_l_eval(
          al_nth(int64_t{1}, args),
          env,
          nullptr,
          int64_t{1},
          al_cons(al_list(al_sym("setq-val"), al_nth(int64_t{1}, vh), in_tail, want_mv), kstk),
          st
        );
      }
    }
  } else if (al_eq(hd, al_sym("__xa_raw_f64_struct"))) {
    if (argc < int64_t{1}) {
      return xa_air_l_cont(
        al_list(al_sym("err"), "air-lower: __xa_raw_f64_struct expects tag"),
        kstk,
        st
      );
    } else {
      return xa_air_l_eval_args(
        al_tail(args),
        env,
        al_sym("raw-f64-struct"),
        al_list(al_head(args), in_tail, want_mv),
        kstk,
        st
      );
    }
  } else if (al_eq(hd, al_sym("__xa_raw_i64_struct"))) {
    if (argc < int64_t{1}) {
      return xa_air_l_cont(
        al_list(al_sym("err"), "air-lower: __xa_raw_i64_struct expects tag"),
        kstk,
        st
      );
    } else {
      return xa_air_l_eval_args(
        al_tail(args),
        env,
        al_sym("raw-i64-struct"),
        al_list(al_head(args), in_tail, want_mv),
        kstk,
        st
      );
    }
  } else if (al_eq(hd, al_sym("__xa_raw_f64_ref"))) {
    if (!(argc == int64_t{2})) {
      return xa_air_l_cont(
        al_list(al_sym("err"), "air-lower: __xa_raw_f64_ref expects 2 args"),
        kstk,
        st
      );
    } else {
      const auto idx_e = al_nth(int64_t{1}, args);
      const auto ci = al_if((al_is_int(idx_e) && (idx_e >= int64_t{1}) && (idx_e <= int64_t{6})), [&]() { return idx_e; }, [&]() { return nullptr; });
      const auto knf = al_if(al_is_null(ci), [&]() { return nullptr; }, [&]() { return xa_air_l_known_raw_struct_nf(int64_t{120}, al_head(args), env, st); });
      const auto eval_list = al_if(al_is_null(ci), [&]() { return args; }, [&]() { return al_list(al_head(args)); });
      return xa_air_l_eval_args(
        eval_list,
        env,
        al_sym("raw-f64-ref"),
        al_list(ci, in_tail, want_mv, (al_is_int(knf) && (ci <= knf))),
        kstk,
        st
      );
    }
  } else if (al_eq(hd, al_sym("__xa_raw_i64_ref"))) {
    if (!(argc == int64_t{2})) {
      return xa_air_l_cont(
        al_list(al_sym("err"), "air-lower: __xa_raw_i64_ref expects 2 args"),
        kstk,
        st
      );
    } else {
      const auto idx_e = al_nth(int64_t{1}, args);
      const auto ci = al_if((al_is_int(idx_e) && (idx_e >= int64_t{1}) && (idx_e <= int64_t{6})), [&]() { return idx_e; }, [&]() { return nullptr; });
      const auto knf = al_if(al_is_null(ci), [&]() { return nullptr; }, [&]() { return xa_air_l_known_raw_struct_nf(int64_t{152}, al_head(args), env, st); });
      const auto eval_list = al_if(al_is_null(ci), [&]() { return args; }, [&]() { return al_list(al_head(args)); });
      return xa_air_l_eval_args(
        eval_list,
        env,
        al_sym("raw-i64-ref"),
        al_list(ci, in_tail, want_mv, (al_is_int(knf) && (ci <= knf))),
        kstk,
        st
      );
    }
  } else if (al_eq(hd, al_sym("__xa_self_hdr")) && (argc == int64_t{1})) {
    return xa_air_l_s1_open(al_head(args), env, in_tail, want_mv, kstk, st);
  } else if (al_eq(hd, al_sym("__xa_lam_ret"))) {
    const auto nr = xa_air_l_emit_nil(st);
    return xa_air_l_return(al_list(al_sym("ok"), al_head(nr)), in_tail, want_mv, kstk, al_tail(nr));
  } else if (al_eq(hd, al_sym("__xa_plain_vec_p"))) {
    if (!(argc == int64_t{1})) {
      return xa_air_l_cont(
        al_list(al_sym("err"), "air-lower: __xa_plain_vec_p expects 1 arg"),
        kstk,
        st
      );
    } else {
      return xa_air_l_eval(
        al_nth(int64_t{0}, args),
        env,
        nullptr,
        int64_t{1},
        al_cons(al_list(al_sym("plain-vec-p"), in_tail, want_mv), kstk),
        st
      );
    }
  } else if (al_eq(hd, al_sym("__xa_raw_f64_struct_p")) || al_eq(hd, al_sym("__xa_raw_i64_struct_p"))) {
    const auto sub = (al_eq(hd, al_sym("__xa_raw_f64_struct_p")) ? int64_t{120} : int64_t{152});
    const auto hn = al_str(hd);
    if (!(argc == int64_t{3})) {
      return xa_air_l_cont(
        al_list(al_sym("err"), al_cat("air-lower: ", al_cat(hn, " expects 3 args"))),
        kstk,
        st
      );
    } else {
      const auto nf = al_nth(int64_t{1}, args);
      const auto tag_sym = xa_air_l_unwrap_tag_sym(al_nth(int64_t{2}, args));
      if ((!al_is_int(nf)) ||
        al_is_f64(nf) ||
        (nf < int64_t{0}) ||
        (!(al_truthy(xa_air_l_fixnum_fits((nf + int64_t{1})))))) {
        return xa_air_l_cont(
          al_list(al_sym("err"), al_cat("air-lower: ", al_cat(hn, " expects valid field count"))),
          kstk,
          st
        );
      } else if (!al_is_sym(tag_sym)) {
        return xa_air_l_cont(
          al_list(al_sym("err"), al_cat("air-lower: ", al_cat(hn, " expects quoted symbol tag"))),
          kstk,
          st
        );
      } else {
        return xa_air_l_eval(
          al_nth(int64_t{0}, args),
          env,
          nullptr,
          int64_t{1},
          al_cons(al_list(al_sym("raw-struct-p"), sub, nf, tag_sym, in_tail, want_mv), kstk),
          st
        );
      }
    }
  } else {
    return xa_air_l_eval_call_region(hd, argc, args, env, fn_sigs, in_tail, want_mv, kstk, st);
  }
}

/// Lower lexical bindings, branches, sequencing and multiple-value forms via pointer-`eq` symbol dispatch.
[[nodiscard]] AlVal xa_air_l_eval_call_control(auto expr, auto hd, auto argc, auto args, auto env, auto fn_sigs, auto in_tail, auto want_mv, auto kstk, auto st) {
  if (al_eq(hd, al_sym("if"))) {
    if ((argc < int64_t{2}) || (argc > int64_t{3})) {
      return xa_air_l_cont(
        al_list(al_sym("err"), "air-lower: if expects 2 or 3 arguments"),
        kstk,
        st
      );
    } else {
      const auto tst = al_nth(int64_t{0}, args);
      const auto thn = al_nth(int64_t{1}, args);
      const auto els = al_if((argc == int64_t{3}), [&]() { return al_nth(int64_t{2}, args); }, [&]() { return nullptr; });
      const auto brt = xa_air_l_fresh_blk("thn_", st);
      const auto thn_b = al_head(brt);
      const auto bre = xa_air_l_fresh_blk("els_", al_tail(brt));
      const auto els_b = al_head(bre);
      const auto st1 = xa_air_opt_kb_sp_guard(tst, env, thn_b, al_tail(bre));
      const auto vg = xa_vlin_sv_if_guard(tst, env, fn_sigs, st1);
      return xa_air_l_eval_cond(
        tst,
        env,
        thn_b,
        els_b,
        true,
        true,
        al_cons(al_list(al_sym("if-after-test"), thn_b, els_b, thn, els, env, in_tail, want_mv, vg), kstk),
        st1
      );
    }
  } else if (al_eq(hd, al_sym("let"))) {
    if (argc < int64_t{1}) {
      return xa_air_l_cont(al_list(al_sym("err"), "air-lower: let requires bindings"), kstk, st);
    } else if (!al_truthy(xa_air_proper_list_p(al_head(args)))) {
      return xa_air_l_cont(
        al_list(al_sym("err"), "air-lower: let bindings must be proper list"),
        kstk,
        st
      );
    } else {
      const auto cr = xa_air_l_check_let_binds(al_head(args), AlMap{});
      if (al_truthy(xa_air_err_p(cr))) {
        return xa_air_l_cont(al_list(al_sym("err"), al_tail(cr)), kstk, st);
      } else if (al_is_null(al_head(args))) {
        return xa_air_l_eval_seq(al_tail(args), env, in_tail, want_mv, kstk, st);
      } else {
        const auto b0 = xa_air_l_let_bind_name(al_head(al_head(args)));
        return xa_air_l_eval(
          al_nth(int64_t{1}, b0),
          env,
          nullptr,
          int64_t{1},
          al_cons(al_list(
            al_sym("let-rhs"),
            al_head(b0),
            al_tail(al_head(args)),
            nullptr,
            al_tail(args),
            env,
            in_tail,
            want_mv
          ), kstk),
          st
        );
      }
    }
  } else if (al_eq(hd, al_sym("let*"))) {
    if (argc < int64_t{1}) {
      return xa_air_l_cont(al_list(al_sym("err"), "air-lower: let* requires bindings"), kstk, st);
    } else if (!al_truthy(xa_air_proper_list_p(al_head(args)))) {
      return xa_air_l_cont(
        al_list(al_sym("err"), "air-lower: let* bindings must be proper list"),
        kstk,
        st
      );
    } else if (al_is_null(al_head(args))) {
      return xa_air_l_eval_seq(al_tail(args), env, in_tail, want_mv, kstk, st);
    } else {
      const auto b0 = xa_air_l_let_bind_name(al_head(al_head(args)));
      if (al_is_null(b0)) {
        return xa_air_l_cont(al_list(al_sym("err"), "air-lower: malformed let* binding"), kstk, st);
      } else {
        const auto k1 = al_if(al_is_null(xa_air_l_st_setqnames(st)), [&]() { return kstk; }, [&]() { return al_cons(al_list(al_sym("restore-mkeys"), xa_air_l_st_mutkeys(st)), kstk); });
        return xa_air_l_eval(
          al_nth(int64_t{1}, b0),
          env,
          nullptr,
          int64_t{1},
          al_cons(al_list(
            al_sym("letstar-rhs"),
            al_head(b0),
            al_tail(al_head(args)),
            al_tail(args),
            env,
            in_tail,
            want_mv
          ), k1),
          st
        );
      }
    }
  } else if (al_eq(hd, al_sym("cond"))) {
    if (al_is_null(args)) {
      const auto nr = xa_air_l_emit_nil(st);
      return xa_air_l_return(al_list(al_sym("ok"), al_head(nr)), in_tail, want_mv, kstk, al_tail(nr));
    } else {
      const auto brj = xa_air_l_fresh_blk("cdj_", st);
      const auto jblk = al_head(brj);
      const auto st1 = al_tail(brj);
      return xa_air_l_step_cond_clause(args, env, in_tail, want_mv, jblk, int64_t{0}, kstk, st1);
    }
  } else if (al_eq(hd, al_sym("and"))) {
    if (al_is_null(args)) {
      const auto tr = xa_air_l_emit_t(st);
      return xa_air_l_return(al_list(al_sym("ok"), al_head(tr)), in_tail, want_mv, kstk, al_tail(tr));
    } else if (al_is_null(al_tail(args))) {
      return xa_air_l_eval(al_head(args), env, in_tail, want_mv, kstk, st);
    } else {
      const auto brj = xa_air_l_fresh_blk("anj_", st);
      const auto jblk = al_head(brj);
      const auto st1 = al_tail(brj);
      return xa_air_l_eval(
        al_head(args),
        env,
        nullptr,
        int64_t{1},
        al_cons(al_list(al_sym("and-next"), al_tail(args), env, in_tail, want_mv, jblk, int64_t{0}), kstk),
        st1
      );
    }
  } else if (al_eq(hd, al_sym("or"))) {
    if (al_is_null(args)) {
      const auto nr = xa_air_l_emit_nil(st);
      return xa_air_l_return(al_list(al_sym("ok"), al_head(nr)), in_tail, want_mv, kstk, al_tail(nr));
    } else if (al_is_null(al_tail(args))) {
      return xa_air_l_eval(al_head(args), env, in_tail, want_mv, kstk, st);
    } else {
      const auto brj = xa_air_l_fresh_blk("orj_", st);
      const auto jblk = al_head(brj);
      const auto st1 = al_tail(brj);
      return xa_air_l_eval(
        al_head(args),
        env,
        nullptr,
        int64_t{1},
        al_cons(al_list(al_sym("or-next"), al_tail(args), env, in_tail, want_mv, jblk, int64_t{0}), kstk),
        st1
      );
    }
  } else if (al_eq(hd, al_sym("progn"))) {
    return xa_air_l_eval_seq(args, env, in_tail, want_mv, kstk, st);
  } else if (al_eq(hd, al_sym("case"))) {
    if (argc < int64_t{1}) {
      return xa_air_l_cont(al_list(al_sym("err"), "air-lower: case expects subject"), kstk, st);
    } else {
      return xa_air_l_eval(
        al_head(args),
        env,
        nullptr,
        int64_t{1},
        al_cons(al_list(al_sym("case-subj"), al_tail(args), env, in_tail, want_mv), kstk),
        st
      );
    }
  } else if (al_eq(hd, al_sym("->>"))) {
    if (argc < int64_t{1}) {
      return xa_air_l_cont(
        al_list(al_sym("err"), "air-lower: ->> requires at least 1 argument"),
        kstk,
        st
      );
    } else {
      const auto vr = xa_air_l_validate_thread_steps(al_tail(args));
      if (al_truthy(xa_air_err_p(vr))) {
        return xa_air_l_cont(al_list(al_sym("err"), al_tail(vr)), kstk, st);
      } else if (al_is_null(al_tail(args))) {
        return xa_air_l_eval(al_head(args), env, in_tail, want_mv, kstk, st);
      } else {
        return xa_air_l_eval(
          al_head(args),
          env,
          nullptr,
          int64_t{1},
          al_cons(al_list(al_sym("thread-step"), al_tail(args), env, in_tail, want_mv), kstk),
          st
        );
      }
    }
  } else if (al_eq(hd, al_sym("values"))) {
    if (argc > int64_t{8}) {
      return xa_air_l_cont(
        al_list(al_sym("err"), "values: more than 8 return values not supported"),
        kstk,
        st
      );
    } else {
      return xa_air_l_eval_args(args, env, al_sym("values"), al_list(in_tail, want_mv), kstk, st);
    }
  } else if (al_eq(hd, al_sym("mv-let")) || al_eq(hd, al_sym("bind"))) {
    if ((argc < int64_t{2}) || (!al_truthy(xa_air_proper_list_p(al_head(args))))) {
      return xa_air_l_cont(
        al_list(al_sym("err"), "air-lower: mv-let requires var list and producer"),
        kstk,
        st
      );
    } else {
      const auto vars = al_head(args);
      const auto vr = xa_air_l_check_mv_vars(vars, AlMap{});
      if (al_truthy(xa_air_err_p(vr))) {
        return xa_air_l_cont(al_list(al_sym("err"), al_tail(vr)), kstk, st);
      } else {
        const auto nv = xa_list_len(vars);
        const auto prod = al_nth(int64_t{1}, args);
        const auto body = al_tail(al_tail(args));
        return xa_air_l_eval(
          prod,
          env,
          nullptr,
          [&]() -> AlVal {
            if (nv > int64_t{8}) {
              return int64_t{8};
            } else if (nv > int64_t{0}) {
              return nv;
            } else {
              return int64_t{1};
            }
          }(),
          al_cons(al_list(al_sym("mvlet-prod"), vars, nv, body, env, in_tail, want_mv), kstk),
          st
        );
      }
    }
  } else {
    return xa_air_l_eval_call_literal(
      expr,
      hd,
      argc,
      args,
      env,
      fn_sigs,
      in_tail,
      want_mv,
      kstk,
      st
    );
  }
}

/// Lower regions and nonlocal returns, preserving ordinary call precedence when no special form matches.
[[nodiscard]] AlVal xa_air_l_eval_call_region(auto hd, auto argc, auto args, auto env, auto fn_sigs, auto in_tail, auto want_mv, auto kstk, auto st) {
  if (al_eq(hd, al_sym("with-arena"))) {
    if (al_is_null(args)) {
      const auto nr = xa_air_l_emit_nil(st);
      return xa_air_l_return(al_list(al_sym("ok"), al_head(nr)), in_tail, want_mv, kstk, al_tail(nr));
    } else {
      const auto old_ad = xa_air_l_st_adepth(st);
      const auto st1 = xa_air_l_emit_0("h.arena.enter", nullptr, st);
      const auto st2 = xa_air_l_st_set_adepth(st1, al_fx_add(old_ad, int64_t{1}));
      const auto bmv = al_if(al_truthy(in_tail), [&]() { return xa_air_l_retcnt_capacity(xa_air_l_st_retcnt(st2)); }, [&]() { return want_mv; });
      return xa_air_l_eval_seq(
        args,
        env,
        nullptr,
        bmv,
        al_cons(al_list(al_sym("arena-end"), old_ad, in_tail, want_mv), kstk),
        st2
      );
    }
  } else if (al_eq(hd, al_sym("catch-return"))) {
    if (al_is_null(args)) {
      const auto nr = xa_air_l_emit_nil(st);
      return xa_air_l_return(al_list(al_sym("ok"), al_head(nr)), in_tail, want_mv, kstk, al_tail(nr));
    } else {
      const auto bmv = al_if(al_truthy(in_tail), [&]() { return xa_air_l_retcnt_capacity(xa_air_l_st_retcnt(st)); }, [&]() { return want_mv; });
      if (bmv > int64_t{8}) {
        return xa_air_l_cont(
          al_list(al_sym("err"), "air-lower: catch-return exceeds max 8 values"),
          kstk,
          st
        );
      } else {
        const auto brh = xa_air_l_fresh_blk("ch_", st);
        const auto hblk = al_head(brh);
        const auto brj = xa_air_l_fresh_blk("cj_", al_tail(brh));
        const auto jblk = al_head(brj);
        const auto st1 = al_tail(brj);
        const auto old_cs = xa_air_l_st_cstack(st1);
        const auto cur_ad = xa_air_l_st_adepth(st1);
        const auto catch_mkeys = xa_air_l_st_mutkeys(st1);
        const auto pre_mvals = xa_air_l_st_mutvals(st1);
        const auto st2 = xa_air_l_emit_0(
          "h.catch.enter",
          al_list(al_list(al_sym("blk-ref"), hblk, nullptr)),
          st1
        );
        const auto handler = al_if((bmv > int64_t{1}), [&]() { return hblk; }, [&]() { return nullptr; });
        const auto st3 = xa_air_l_st_set_cstack(
          st2,
          al_cons(al_list(jblk, cur_ad, bmv, catch_mkeys, handler), old_cs)
        );
        return xa_air_l_eval_seq(
          args,
          env,
          nullptr,
          bmv,
          al_cons(al_list(
            al_sym("catch-end"),
            hblk,
            jblk,
            bmv,
            old_cs,
            in_tail,
            want_mv,
            catch_mkeys,
            pre_mvals
          ), kstk),
          st3
        );
      }
    }
  } else if (al_eq(hd, al_sym("return-val"))) {
    const auto cs = xa_air_l_st_cstack(st);
    if (argc > int64_t{1}) {
      return xa_air_l_cont(
        al_list(al_sym("err"), "air-lower: return-val expects at most 1 arg"),
        kstk,
        st
      );
    } else if (al_is_null(args)) {
      const auto nr = xa_air_l_emit_nil(st);
      return xa_air_l_cont(
        al_list(al_sym("ok"), al_head(nr)),
        al_cons(al_list(al_sym("ret-val-done")), kstk),
        al_tail(nr)
      );
    } else if (!al_is_null(cs)) {
      const auto cmv = al_nth(int64_t{2}, al_head(cs));
      return xa_air_l_eval(
        al_head(args),
        env,
        nullptr,
        cmv,
        al_cons(al_list(al_sym("ret-val-done")), kstk),
        st
      );
    } else {
      const auto rmv = xa_air_l_retcnt_capacity(xa_air_l_infer_expr_retcnt(al_head(args), env, al_cons(fn_sigs, true)));
      if (rmv > int64_t{8}) {
        return xa_air_l_cont(
          al_list(al_sym("err"), "air-lower: return-val exceeds max 8 return values"),
          kstk,
          st
        );
      } else {
        return xa_air_l_eval(
          al_head(args),
          env,
          nullptr,
          rmv,
          al_cons(al_list(al_sym("ret-val-done")), kstk),
          st
        );
      }
    }
  } else {
    return xa_air_l_eval_call_planned(
      hd,
      al_str(hd),
      argc,
      args,
      env,
      fn_sigs,
      in_tail,
      want_mv,
      kstk,
      st
    );
  }
}

/// Plan and lower a non-special-form symbol-headed call (direct function, builtin, FBIP, or closure).
[[nodiscard]] AlVal xa_air_l_eval_call_planned(auto hd, auto hn, auto argc, auto args, auto env, auto fn_sigs, auto in_tail, auto want_mv, auto kstk, auto st) {
  if ((argc > int64_t{1030}) &&
    (!al_truthy(xa_bi_alias_p(hn))) &&
    al_truthy(xa_sb_has_p(hn, env))) {
    return xa_air_l_eval(xa_air_l_wide_call_form(hd, args), env, in_tail, want_mv, kstk, st);
  } else if ((argc > int64_t{1031}) &&
    (al_equal(hn, "__xa_b_funcall") ||
      (al_equal(hn, "funcall") &&
        al_is_null(xa_sb_has_p(hn, env)) &&
        al_is_null(xa_sb_has_p(hn, fn_sigs))))) {
    return xa_air_l_eval(
      xa_air_l_wide_call_form(al_head(args), al_tail(args)),
      env,
      in_tail,
      want_mv,
      kstk,
      st
    );
  } else {
    const auto pr = xa_air_l_plan_call_opts(
      hn,
      argc,
      args,
      env,
      fn_sigs,
      in_tail,
      want_mv,
      xa_air_l_pure_clo_ok_p(st)
    );
    if (al_truthy(xa_air_err_p(pr))) {
      return xa_air_l_cont(al_list(al_sym("err"), al_tail(pr)), kstk, st);
    } else {
      const auto plan = al_tail(pr);
      const auto tag = al_nth(int64_t{0}, plan);
      const auto data = al_nth(int64_t{1}, plan);
      if (al_eq(tag, al_sym("call-clo-sym"))) {
        return xa_air_l_eval_args(al_cons(hd, args), env, al_sym("call-clo"), data, kstk, st);
      } else if (al_eq(tag, al_sym("prim-call-rt")) &&
        al_equal(al_nth(int64_t{0}, data), "rt_b_funcall") &&
        al_is_pair(args) &&
        al_is_sym(al_head(args)) &&
        (!al_is_null(al_head(args))) &&
        (!(al_eq(al_head(args), true))) &&
        al_truthy([&]() -> AlVal {
          const auto fnm = al_str(al_head(args));
          const auto sig = al_if((al_truthy(xa_bi_alias_p(fnm)) || al_truthy(xa_sb_has_p(fnm, env))), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(fnm, fn_sigs); });
          return ((!al_is_null(sig)) && (xa_list_len(al_tail(args)) == al_nth(int64_t{0}, sig)));
        }())) {
        const auto fnm = al_str(al_head(args));
        const auto sig = xa_sb_get_val(fnm, fn_sigs);
        return xa_air_l_eval_args(
          al_tail(args),
          env,
          al_sym("call-fn"),
          al_list(
            fnm,
            al_nth(int64_t{1}, sig),
            al_nth(int64_t{2}, sig),
            in_tail,
            want_mv,
            al_nth(int64_t{3}, sig),
            al_nth(int64_t{4}, sig)
          ),
          kstk,
          st
        );
      } else if (al_eq(tag, al_sym("prim-call-rt")) &&
        al_equal(al_nth(int64_t{0}, data), "rt_b_apply") &&
        al_truthy(in_tail) &&
        al_truthy(xa_air_l_apply_spread_p(args, env, fn_sigs))) {
        return xa_air_l_eval(
          al_cons(al_sym("__xa_b_funcall"), xa_air_l_apply_spread_args(args, nullptr)),
          env,
          in_tail,
          want_mv,
          kstk,
          st
        );
      } else if (al_eq(tag, al_sym("prim-call-rt")) &&
        al_equal(al_nth(int64_t{0}, data), "rt_b_apply") &&
        (argc == int64_t{2}) &&
        al_truthy(xa_air_l_apply_vec_p("apply", args, env, st))) {
        return xa_air_l_eval_args(
          al_tail(args),
          env,
          al_sym("prim-call-rt"),
          al_list("rt_b_list_to_vec", nullptr, in_tail, want_mv),
          kstk,
          st
        );
      } else if (al_eq(tag, al_sym("prim-call-rt")) &&
        al_equal(hn, "apply") &&
        al_truthy(in_tail) &&
        al_is_pair(args) &&
        al_is_pair(al_tail(args)) &&
        al_truthy(xa_air_proper_list_p(args)) &&
        (xa_list_len(args) <= int64_t{7}) &&
        (xa_air_l_st_adepth(st) == int64_t{0}) &&
        al_is_null(xa_air_l_st_cstack(st)) &&
        (al_truthy(xa_air_l_pure_clo_ok_p(st)) ||
          (!(al_is_null(al_nth(int64_t{1}, data)))) ||
          al_truthy(xa_air_l_direct_callee_sym_p(al_head(args), env, fn_sigs))) &&
        al_truthy([&]() -> AlVal {
          const auto tg = xa_air_l_tail_retguard_kind(st);
          return (al_is_null(tg) || al_is_str(tg));
        }())) {
        return xa_air_l_eval(
          xa_air_l_apply_dispatch(args, env, fn_sigs),
          env,
          in_tail,
          want_mv,
          kstk,
          st
        );
      } else if (al_eq(tag, al_sym("prim-call-rt")) &&
        al_equal(al_nth(int64_t{0}, data), "rt_b_f64") &&
        (argc == int64_t{1}) &&
        al_truthy([&]() -> AlVal {
          const auto a0 = al_head(args);
          return al_or(
            al_is_f64(a0),
            [&]() -> AlVal {
              return al_and(al_is_int(a0), [&]() -> AlVal { return xa_air_l_fixnum_fits(a0); });
            }
          );
        }())) {
        const auto a0 = al_head(args);
        const auto r = xa_air_l_emit_f64(
          al_if(al_is_f64(a0), [&]() { return a0; }, [&]() { return al_f64(a0); }),
          st
        );
        return xa_air_l_return(al_list(al_sym("ok"), al_head(r)), in_tail, want_mv, kstk, al_tail(r));
      } else if (al_eq(tag, al_sym("prim-h")) &&
        (al_equal(al_nth(int64_t{0}, data), "h.fx.shl") ||
          al_equal(al_nth(int64_t{0}, data), "h.fx.shr")) &&
        (argc == int64_t{2}) &&
        al_is_int(al_nth(int64_t{1}, args)) &&
        (!(al_is_f64(al_nth(int64_t{1}, args)))) &&
        (!(al_equal(al_nth(int64_t{1}, args), al_mod(al_nth(int64_t{1}, args), int64_t{64}))))) {
        return xa_air_l_eval_args(
          al_list(al_head(args), al_mod(al_nth(int64_t{1}, args), int64_t{64})),
          env,
          tag,
          data,
          kstk,
          st
        );
      } else if (al_eq(tag, al_sym("prim-call-rt")) &&
        al_equal(al_nth(int64_t{0}, data), "rt_b_reverse") &&
        (argc == int64_t{1}) &&
        al_truthy(xa_air_l_fbip_var_p(int64_t{0}, al_head(args), env, st))) {
        return xa_air_l_eval_args(
          args,
          env,
          al_sym("prim-call-rt"),
          al_list("rt_fbip_reverse", nullptr, in_tail, want_mv),
          kstk,
          st
        );
      } else if (al_eq(tag, al_sym("prim-h")) &&
        al_equal(al_nth(int64_t{0}, data), "h.map.put") &&
        (argc == int64_t{3}) &&
        al_truthy(xa_air_l_fbip_var_p(int64_t{1}, al_head(args), env, st))) {
        return xa_air_l_eval_args(
          args,
          env,
          al_sym("prim-call-rt"),
          al_list("rt_fbip_map_put", nullptr, in_tail, want_mv),
          kstk,
          st
        );
      } else if ((argc == int64_t{1}) &&
        ((al_eq(tag, al_sym("prim-h")) && al_equal(al_nth(int64_t{0}, data), "h.vec.len")) ||
          (al_eq(tag, al_sym("prim-call-rt")) && al_equal(al_nth(int64_t{0}, data), "rt_b_len"))) &&
        al_is_int(xa_air_l_known_raw_struct_nf(int64_t{104}, al_head(args), env, st))) {
        const auto r = xa_air_l_emit_int(
          xa_air_l_known_raw_struct_nf(int64_t{104}, al_head(args), env, st),
          st
        );
        return xa_air_l_return(al_list(al_sym("ok"), al_head(r)), in_tail, want_mv, kstk, al_tail(r));
      } else if ((argc == int64_t{2}) &&
        ((al_eq(tag, al_sym("prim-h")) && al_equal(al_nth(int64_t{0}, data), "h.vec.ref")) ||
          (al_eq(tag, al_sym("prim-call-rt")) && al_equal(al_nth(int64_t{0}, data), "rt_b_at"))) &&
        al_is_int(al_nth(int64_t{1}, args)) &&
        (!(al_is_f64(al_nth(int64_t{1}, args)))) &&
        al_truthy([&]() -> AlVal {
          const auto kn = xa_air_l_known_raw_struct_nf(int64_t{104}, al_head(args), env, st);
          const auto idx = al_nth(int64_t{1}, args);
          const auto is_at = al_eq(tag, al_sym("prim-call-rt"));
          return al_and(
            al_is_int(kn),
            [&]() -> AlVal {
              return al_or(
                ((idx >= int64_t{0}) && (idx < kn)),
                [&]() -> AlVal {
                  return al_and(is_at, [&]() -> AlVal { return ((idx < int64_t{0}) && ((kn + idx) >= int64_t{0})); });
                }
              );
            }
          );
        }())) {
        const auto kn = xa_air_l_known_raw_struct_nf(int64_t{104}, al_head(args), env, st);
        const auto idx = al_nth(int64_t{1}, args);
        const auto slot = al_if((idx < int64_t{0}), [&]() { return al_fx_add(kn, idx); }, [&]() { return idx; });
        const auto vn = xa_sb_get_val(al_str(al_head(args)), env);
        const auto r = xa_air_l_emit1(
          "tv",
          "val",
          "l.load",
          al_list(
            al_list(al_sym("imm-type"), "val"),
            al_list(al_sym("var"), vn),
            al_list(al_sym("imm-i"), al_fx_add(int64_t{11}, al_fx_mul(int64_t{8}, slot)))
          ),
          st
        );
        return xa_air_l_return(al_list(al_sym("ok"), al_head(r)), in_tail, want_mv, kstk, al_tail(r));
      } else if ((al_eq(tag, al_sym("prim-h")) || al_eq(tag, al_sym("prim-call-rt"))) &&
        ((argc == int64_t{3}) ||
          al_string_eq_at(xa_bi_name(hn), int64_t{0}, "strbuf-") ||
          (xa_air_l_ro_upd_idx(xa_bi_name(hn), argc) >= int64_t{0}) ||
          ((argc == int64_t{4}) && al_equal(xa_bi_name(hn), "u8-vec-fill")) ||
          ((argc == int64_t{5}) && al_equal(xa_bi_name(hn), "u8-vec-copy-str-2d"))) &&
        (!(al_is_null(xa_air_l_fbip_upd_lbl(hn, args, env, st))))) {
        return xa_air_l_eval_args(
          args,
          env,
          al_sym("prim-call-rt"),
          al_list(
            xa_air_l_fbip_upd_lbl(hn, args, env, st),
            al_if(al_eq(tag, al_sym("prim-call-rt")), [&]() { return al_nth(int64_t{1}, data); }, [&]() { return nullptr; }),
            in_tail,
            want_mv
          ),
          kstk,
          st
        );
      } else if (al_eq(tag, al_sym("prim-call-rt")) &&
        al_equal(al_nth(int64_t{0}, data), "rt_b_send") &&
        (argc == int64_t{2}) &&
        (!(al_is_null(xa_air_l_send_move_kind(al_nth(int64_t{1}, args), env, st))))) {
        return xa_air_l_eval_args(
          args,
          env,
          al_sym("prim-call-rt"),
          al_list(
            "rt_b_send",
            al_nth(int64_t{1}, data),
            in_tail,
            want_mv,
            al_list(al_list("send-move", xa_air_l_send_move_kind(al_nth(int64_t{1}, args), env, st)))
          ),
          kstk,
          st
        );
      } else {
        return xa_air_l_eval_args(args, env, tag, data, kstk, st);
      }
    }
  }
}

/// Packed vector kind ("i64-vec" or "f64-vec") of a uniquely owned `send` message, else nil. Only stock-inert
/// metadata: the `send-move` attr it yields is read solely by the opt-in ACR pass (`rt_acr_send_move`).
[[nodiscard]] AlVal xa_air_l_send_move_kind(auto e, auto env, auto st) {
  const auto ub = xa_air_l_uniq_expr_base(e, env, st);
  if (al_equal(ub, "i64-vec") || al_equal(ub, "f64-vec")) {
    return ub;
  } else {
    return nullptr;
  }
}

/// Test whether symbol expression `arg-expr` resolves in `env` to an unshadowed FBIP linear-ownership parameter
/// in slot `kind-idx` (0=rlin, 1=mlin) of the current function's FBIP table.
[[nodiscard]] AlVal xa_air_l_fbip_var_p(auto kind_idx, auto arg_expr, auto env, auto st) {
  const auto fb = xa_air_l_st_fbip(st);
  if (al_is_null(fb) || (!al_is_sym(arg_expr))) {
    return nullptr;
  } else {
    const auto fm = al_nth(kind_idx, fb);
    if (al_is_null(fm)) {
      return nullptr;
    } else {
      const auto vh = xa_sb_get_val(al_str(arg_expr), env);
      return al_and(al_is_str(vh), [&]() -> AlVal { return xa_sb_has_p(vh, fm); });
    }
  }
}

/// Element `i` of a list, or nil past its end.
[[nodiscard]] AlVal xa_air_l_nth_or_nil(auto xs, auto i) {
  if (!al_is_pair(xs)) {
    return nullptr;
  } else if (i <= int64_t{0}) {
    return al_head(xs);
  } else {
    return xa_air_l_nth_or_nil(al_tail(xs), al_fx_sub(i, int64_t{1}));
  }
}

/// The function's FBIP slot `(rlin-map mlin-map known-struct-map uniq-map uniq-pending uret-tbl)` with element `i`
/// replaced.
[[nodiscard]] AlVal xa_air_l_st_set_fbip_at(auto st, auto i, auto v) {
  const auto fb = xa_air_l_st_fbip(st);
  return xa_air_l_st_set_fbip(
    st,
    al_list(
      al_if((i == int64_t{0}), [&]() { return v; }, [&]() { return xa_air_l_nth_or_nil(fb, int64_t{0}); }),
      al_if((i == int64_t{1}), [&]() { return v; }, [&]() { return xa_air_l_nth_or_nil(fb, int64_t{1}); }),
      al_if((i == int64_t{2}), [&]() { return v; }, [&]() { return xa_air_l_nth_or_nil(fb, int64_t{2}); }),
      al_if((i == int64_t{3}), [&]() { return v; }, [&]() { return xa_air_l_nth_or_nil(fb, int64_t{3}); }),
      al_if((i == int64_t{4}), [&]() { return v; }, [&]() { return xa_air_l_nth_or_nil(fb, int64_t{4}); }),
      al_if((i == int64_t{5}), [&]() { return v; }, [&]() { return xa_air_l_nth_or_nil(fb, int64_t{5}); })
    )
  );
}

/// Key of a uniquely owned binding: the variable name and the SSA value it is bound to (so an alias under another
/// name, or a rebinding, never inherits the ownership).
[[nodiscard]] AlVal xa_air_l_uniq_key(auto nm, auto v) {
  return al_cat(nm, al_cat(" ", v));
}

/// Record that the `__xa_uniq` (`!T` let initializer) result `v` owns a container of `base` at the current arena
/// depth; the binding that receives it (`xa-air-l-uniq-bind`) claims the ownership.
[[nodiscard]] AlVal xa_air_l_uniq_pend(auto st, auto v, auto base) {
  const auto pm = xa_air_l_nth_or_nil(xa_air_l_st_fbip(st), int64_t{4});
  return xa_air_l_st_set_fbip_at(
    st,
    int64_t{4},
    xa_sb_put(
      v,
      al_cons(base, xa_air_l_st_adepth(st)),
      al_if(al_is_null(pm), [&]() { return AlMap{}; }, [&]() { return pm; })
    )
  );
}

/// Track unique ownership through a lexical binding of `nm` to `v`, mirroring the `__u:` entries: binding a
/// pending `__xa_uniq` result makes `nm` its owner; any other binding of `nm` to `v` drops a stale ownership.
[[nodiscard]] AlVal xa_air_l_uniq_bind(auto st, auto nm, auto v) {
  const auto fb = xa_air_l_st_fbip(st);
  const auto um = xa_air_l_nth_or_nil(fb, int64_t{3});
  const auto pm = xa_air_l_nth_or_nil(fb, int64_t{4});
  if (!al_is_str(v)) {
    return st;
  } else if ((!al_is_null(pm)) && al_truthy(xa_sb_has_p(v, pm))) {
    return xa_air_l_st_set_fbip_at(
      xa_air_l_st_set_fbip_at(st, int64_t{4}, al_del(pm, v)),
      int64_t{3},
      xa_sb_put(
        xa_air_l_uniq_key(nm, v),
        xa_sb_get_val(v, pm),
        al_if(al_is_null(um), [&]() { return AlMap{}; }, [&]() { return um; })
      )
    );
  } else if ((!al_is_null(um)) && al_truthy(xa_sb_has_p(xa_air_l_uniq_key(nm, v), um))) {
    return xa_air_l_st_set_fbip_at(st, int64_t{3}, al_del(um, xa_air_l_uniq_key(nm, v)));
  } else {
    return st;
  }
}

/// Carry the ownership facts of SSA value `v` bound to `sym` onto its flow refinement `nv` (the same object, which the
/// branch now binds to `sym` instead): `-O2` linear-ownership membership (slots 0 and 1) and a `!T` owner entry (slot 3),
/// so a guarded record parameter refined to kind `map` still updates in place.
[[nodiscard]] AlVal xa_air_l_refine_own_copy(auto sym, auto v, auto nv, auto st) {
  const auto fb = xa_air_l_st_fbip(st);
  const auto rm = xa_air_l_nth_or_nil(fb, int64_t{0});
  const auto mm = xa_air_l_nth_or_nil(fb, int64_t{1});
  const auto um = xa_air_l_nth_or_nil(fb, int64_t{3});
  const auto uk = xa_air_l_uniq_key(sym, v);
  const auto st1 = al_if(((!al_is_null(rm)) && al_truthy(xa_sb_has_p(v, rm))), [&]() { return xa_air_l_st_set_fbip_at(st, int64_t{0}, xa_sb_put(nv, true, rm)); }, [&]() { return st; });
  const auto st2 = al_if(((!al_is_null(mm)) && al_truthy(xa_sb_has_p(v, mm))), [&]() { return xa_air_l_st_set_fbip_at(st1, int64_t{1}, xa_sb_put(nv, true, mm)); }, [&]() { return st1; });
  if ((!al_is_null(um)) && al_truthy(xa_sb_has_p(uk, um))) {
    return xa_air_l_st_set_fbip_at(
      st2,
      int64_t{3},
      xa_sb_put(xa_air_l_uniq_key(sym, nv), xa_sb_get_val(uk, um), um)
    );
  } else {
    return st2;
  }
}

/// Container kind owned by the immutable variable `e` names in `env`, when it was created at the current arena depth.
[[nodiscard]] AlVal xa_air_l_uniq_sym_base(auto e, auto env, auto st) {
  const auto um = xa_air_l_nth_or_nil(xa_air_l_st_fbip(st), int64_t{3});
  if (al_is_null(um) || (!al_is_sym(e)) || al_is_null(e) || al_eq(e, true)) {
    return nullptr;
  } else {
    const auto nm = al_str(e);
    const auto vh = xa_sb_get_val(nm, env);
    const auto ent = al_if(al_is_str(vh), [&]() { return xa_sb_get_val(xa_air_l_uniq_key(nm, vh), um); }, [&]() { return nullptr; });
    if (al_is_pair(ent) && al_equal(al_tail(ent), xa_air_l_st_adepth(st))) {
      return al_head(ent);
    } else {
      return nullptr;
    }
  }
}

/// Builtins always allocating a fresh container (any even-arity `map` literal, as xa-uq-fresh-prod-type), mapped to its
/// kind, else nil.
[[nodiscard]] AlVal xa_air_l_uniq_fresh_base(auto bn, auto argc) {
  if ((argc == int64_t{1}) && al_equal(bn, "strbuf-new")) {
    return "strbuf";
  } else if (al_equal(bn, "vec") || ((argc == int64_t{2}) && al_equal(bn, "vec-make"))) {
    return "vec";
  } else if ((al_equal(bn, "make-map") && (argc == int64_t{0})) ||
    (al_equal(bn, "map") && (al_mod(argc, int64_t{2}) == int64_t{0}))) {
    return "map";
  } else if (((argc == int64_t{2}) && (al_equal(bn, "i64-vec-make") || al_equal(bn, "ffi-read-i64-vec"))) ||
    ((argc == int64_t{1}) && al_equal(bn, "i64-vec-from-list"))) {
    return "i64-vec";
  } else if (((argc == int64_t{1}) && al_equal(bn, "f64-vec-from-list")) ||
    ((argc == int64_t{2}) &&
      (al_equal(bn, "f64-vec-make") ||
        al_equal(bn, "f64-vec-add") ||
        al_equal(bn, "f64-vec-mul") ||
        al_equal(bn, "f64-vec-scale") ||
        al_equal(bn, "ffi-read-f64-vec")))) {
    return "f64-vec";
  } else if (((argc == int64_t{1}) && al_equal(bn, "f32-vec-from-list")) ||
    ((argc == int64_t{2}) &&
      (al_equal(bn, "f32-vec-make") ||
        al_equal(bn, "f32-vec-add") ||
        al_equal(bn, "f32-vec-scale")))) {
    return "f32-vec";
  } else if (((argc == int64_t{1}) && al_equal(bn, "i32-vec-from-list")) ||
    ((argc == int64_t{2}) && (al_equal(bn, "i32-vec-make") || al_equal(bn, "i32-vec-add")))) {
    return "i32-vec";
  } else if (((argc == int64_t{1}) && al_equal(bn, "u8-vec-from-list")) ||
    ((argc == int64_t{2}) &&
      (al_equal(bn, "u8-vec-make") ||
        al_equal(bn, "ffi-read-bytes") ||
        al_equal(bn, "sys-fd-read-bytes")))) {
    return "u8-vec";
  } else {
    return nullptr;
  }
}

/// Index of the packed vector an in-place SIMD builtin updates and returns (the trailing out f64-vec of the f32
/// gather-dot builtins, the leading f64-vec of the f64 beam builtins and beam step, the leading i32-vec of the
/// diversity selection, the destination u8-vec of `u8-vec-blit-2d`), else -1.
[[nodiscard]] AlVal xa_air_l_ro_upd_idx(auto bn, auto argc) {
  if ((argc == int64_t{8}) && al_equal(bn, "f32-vec-dot-batch")) {
    return int64_t{7};
  } else if ((argc == int64_t{9}) && al_equal(bn, "ext-bytes-f32-dot-batch")) {
    return int64_t{8};
  } else if ((argc == int64_t{4}) && al_equal(bn, "ext-bytes-f32-beam-search")) {
    return int64_t{3};
  } else if ((argc == int64_t{9}) && al_equal(bn, "u8-vec-png-unfilter-row")) {
    return int64_t{2};
  } else if (((argc == int64_t{8}) && al_equal(bn, "u8-vec-byte-op")) ||
    ((argc == int64_t{6}) &&
      (al_equal(bn, "i32-vec-vp8l-xform") || al_equal(bn, "u8-vec-vp8-lpf")))) {
    return int64_t{1};
  } else if (((argc == int64_t{8}) &&
      (al_equal(bn, "u8-vec-blit-2d") ||
        al_equal(bn, "u8-vec-macc-u8") ||
        al_equal(bn, "u8-vec-resample-h") ||
        al_equal(bn, "u8-vec-resample-v16"))) ||
    ((argc == int64_t{7}) &&
      (al_equal(bn, "u8-vec-deinterleave") ||
        al_equal(bn, "u8-vec-interleave") ||
        al_equal(bn, "secret-slot-aead-seal-into") ||
        al_equal(bn, "secret-slot-aead-open-into") ||
        al_equal(bn, "i32-vec-argon2-fill-block") ||
        al_equal(bn, "i64-vec-jpeg-fdct8x8"))) ||
    ((argc == int64_t{6}) && (al_equal(bn, "u8-vec-lut256") || al_equal(bn, "u8-vec-swizzle4"))) ||
    ((argc == int64_t{5}) &&
      (al_equal(bn, "u8-vec-copy") || al_equal(bn, "i32-vec-jpeg-idct8x8")))) {
    return int64_t{0};
  } else if ((argc == int64_t{7}) && al_equal(bn, "f32-vec-dot-rows")) {
    return int64_t{6};
  } else if ((argc == int64_t{6}) &&
    (al_equal(bn, "u8-vec-hamming-rows") || al_equal(bn, "u8-vec-adc-rows"))) {
    return int64_t{5};
  } else if (((argc == int64_t{4}) && al_equal(bn, "f64-beam-reset")) ||
    ((argc == int64_t{7}) && al_equal(bn, "f64-beam-merge")) ||
    ((argc == int64_t{2}) && al_equal(bn, "f64-beam-pop")) ||
    ((argc == int64_t{3}) && al_equal(bn, "f64-beam-sort")) ||
    ((argc == int64_t{10}) && al_equal(bn, "f32-vec-rng-select")) ||
    ((argc == int64_t{10}) && al_equal(bn, "f32-beam-step")) ||
    ((argc == int64_t{10}) && al_equal(bn, "f32-beam-search")) ||
    ((argc == int64_t{4}) &&
      (al_equal(bn, "i64-vec-ntt") ||
        al_equal(bn, "i64-vec-pqmul") ||
        al_equal(bn, "i64-vec-ecc")))) {
    return int64_t{0};
  } else {
    return int64_t{-1};
  }
}

/// Packed vector kind an xa-air-l-ro-upd-idx builtin updates: i32-vec for the diversity selection, i64-vec for
/// `i64-vec-ntt`, `i64-vec-pqmul` and `i64-vec-ecc`, u8-vec for `u8-vec-blit-2d` and `u8-vec-copy`, else f64-vec.
[[nodiscard]] AlVal xa_air_l_ro_upd_base(auto bn) {
  if (al_equal(bn, "f32-vec-rng-select") ||
    al_equal(bn, "u8-vec-resample-h") ||
    al_equal(bn, "i32-vec-argon2-fill-block") ||
    al_equal(bn, "i32-vec-vp8l-xform") ||
    al_equal(bn, "i32-vec-jpeg-idct8x8")) {
    return "i32-vec";
  } else if (al_equal(bn, "u8-vec-blit-2d") ||
    al_equal(bn, "u8-vec-copy") ||
    al_equal(bn, "u8-vec-byte-op") ||
    al_equal(bn, "u8-vec-lut256") ||
    al_equal(bn, "u8-vec-swizzle4") ||
    al_equal(bn, "u8-vec-deinterleave") ||
    al_equal(bn, "u8-vec-interleave") ||
    al_equal(bn, "u8-vec-macc-u8") ||
    al_equal(bn, "u8-vec-resample-v16") ||
    al_equal(bn, "u8-vec-png-unfilter-row") ||
    al_equal(bn, "u8-vec-vp8-lpf") ||
    al_equal(bn, "secret-slot-aead-seal-into") ||
    al_equal(bn, "secret-slot-aead-open-into")) {
    return "u8-vec";
  } else if (al_equal(bn, "i64-vec-ntt") ||
    al_equal(bn, "i64-vec-pqmul") ||
    al_equal(bn, "i64-vec-ecc") ||
    al_equal(bn, "i64-vec-jpeg-fdct8x8")) {
    return "i64-vec";
  } else {
    return "f64-vec";
  }
}

/// Argument index of the container an ownership-preserving update builtin returns, else -1.
[[nodiscard]] AlVal xa_air_l_uniq_upd_idx(auto bn, auto argc) {
  if (al_truthy(xa_strbuf_update_p(bn, argc)) ||
    ((argc == int64_t{1}) && al_equal(bn, "strbuf-clear!"))) {
    return int64_t{0};
  } else if ((argc == int64_t{3}) && al_equal(bn, "f64-vec-axpy")) {
    return int64_t{2};
  } else if (xa_air_l_ro_upd_idx(bn, argc) >= int64_t{0}) {
    return xa_air_l_ro_upd_idx(bn, argc);
  } else if ((argc == int64_t{3}) &&
    (al_equal(bn, "put") ||
      al_equal(bn, "vec-set") ||
      al_equal(bn, "i64-vec-set") ||
      al_equal(bn, "f64-vec-set") ||
      al_equal(bn, "f32-vec-set") ||
      al_equal(bn, "i32-vec-set") ||
      al_equal(bn, "u8-vec-set") ||
      al_equal(bn, "u8-vec-set-u16") ||
      al_equal(bn, "u8-vec-set-u32") ||
      al_equal(bn, "u8-vec-set-u56") ||
      al_equal(bn, "u8-vec-copy-str") ||
      al_equal(bn, "map-put") ||
      al_equal(bn, "ffi-read-f64-vec-into!"))) {
    return int64_t{0};
  } else if ((argc == int64_t{4}) && al_equal(bn, "u8-vec-fill")) {
    return int64_t{0};
  } else if ((argc == int64_t{5}) && al_equal(bn, "u8-vec-copy-str-2d")) {
    return int64_t{0};
  } else {
    return int64_t{-1};
  }
}

/// Container kind of a uniquely owned value an expression yields: an owning variable, a `__xa_uniq` initializer, a
/// fresh-container builtin, a direct call of a `!T`-returning module function, an update chain on one, or an
/// `if`/`cond`/`case`/`progn`/`let`/`let*`/`mv-let` join (an ADT `match` expansion included) whose every value arm
/// yields that kind (the uniqueness checker's `ufresh` join, where each arm consumes its owner); else nil.
[[nodiscard]] AlVal xa_air_l_uniq_expr_base(auto e, auto env, auto st) {
  return xa_air_l_uniq_walk(al_list(al_cons(e, nullptr)), nullptr, env, st);
}

/// `(apply vec ...)` calling the builtin `vec` (its `__xa_b_vec` alias, or a bare `vec` no binding or module function
/// shadows): rt_b_apply then always returns a freshly allocated vector, matching xa-uq-apply-vec-p.
[[nodiscard]] AlVal xa_air_l_apply_vec_p(auto bn, auto args, auto env, auto st) {
  return al_and(
    al_equal(bn, "apply"),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(args),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(al_tail(args)),
            [&]() -> AlVal {
              return al_and(
                al_is_sym(al_head(args)),
                [&]() -> AlVal {
                  return al_and(
                    (!al_is_null(al_head(args))),
                    [&]() -> AlVal {
                      return [&]() -> AlVal {
                        const auto fnm = al_str(al_head(args));
                        return (al_equal(fnm, "__xa_b_vec") ||
                          (al_equal(fnm, "vec") &&
                            (!(al_truthy(xa_sb_has_p(fnm, env)))) &&
                            (!(al_truthy(xa_sb_has_p(fnm, xa_air_l_st_fnsigs(st)))))));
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

/// Container kind a direct call of module function `hn` returns uniquely: its declared `!T` return base in the
/// uniqueness table (FBIP slot 5), whose checker proved every result of that body an unaliased unique value, else nil.
[[nodiscard]] AlVal xa_air_l_uniq_call_base(auto hn, auto st) {
  const auto ut = xa_air_l_nth_or_nil(xa_air_l_st_fbip(st), int64_t{5});
  if (al_is_null(ut)) {
    return nullptr;
  } else {
    const auto uhit = xa_uq_utbl_get(hn, ut);
    const auto ru = al_if((al_is_pair(uhit) && al_is_pair(al_tail(uhit))), [&]() { return al_tail(al_tail(uhit)); }, [&]() { return nullptr; });
    if (al_is_str(ru) && al_truthy(xa_type_fbip_base_p(ru))) {
      return ru;
    } else {
      return nullptr;
    }
  }
}

/// Lambda lowering state `st-lam` given the enclosing function's uniqueness table, so a `!T`-returning call result
/// inside the closure body also updates in place (the closure's own ownership maps start empty).
[[nodiscard]] AlVal xa_air_l_st_inherit_uret(auto st, auto st_lam) {
  const auto ut = xa_air_l_nth_or_nil(xa_air_l_st_fbip(st), int64_t{5});
  const auto km = al_if(al_truthy(xa_vlin_sv_notc_p(st)), [&]() { return xa_sb_put(" ?notc", true, AlMap{}); }, [&]() { return nullptr; });
  if (al_is_null(ut) && al_is_null(km)) {
    return st_lam;
  } else {
    return xa_air_l_st_set_fbip(st_lam, al_list(nullptr, nullptr, km, nullptr, nullptr, ut));
  }
}

/// In-place `rt_fbip_*` routine for an update on a uniquely owned container, else nil. A uniquely owned builder's
/// `strbuf-to-str` gets the consuming `rt_fbip_strbuf_to_str`, which xa-air-sbf-fn keeps only where the builder is
/// dead after the call.
[[nodiscard]] AlVal xa_air_l_fbip_upd_lbl(auto hn, auto args, auto env, auto st) {
  const auto bn = xa_bi_name(hn);
  if (al_string_eq_at(bn, int64_t{0}, "strbuf-") &&
    (al_truthy(xa_strbuf_update_p(bn, xa_list_len(args))) ||
      ((al_equal(bn, "strbuf-clear!") || al_equal(bn, "strbuf-to-str")) &&
        (xa_list_len(args) == int64_t{1})))) {
    if (al_equal(xa_air_l_uniq_expr_base(al_head(args), env, st), "strbuf")) {
      return al_cat("rt_fbip", al_sub(al_nth(int64_t{1}, xa_builtin_info(bn)), int64_t{4}, al_len(al_nth(int64_t{1}, xa_builtin_info(bn)))));
    } else {
      return nullptr;
    }
  } else if (al_equal(bn, "put")) {
    const auto ub = xa_air_l_uniq_expr_base(al_head(args), env, st);
    if (al_equal(ub, "map")) {
      return "rt_fbip_map_put";
    } else if (al_equal(ub, "i64-vec")) {
      return "rt_fbip_i64_vec_set";
    } else if (al_equal(ub, "f64-vec")) {
      return "rt_fbip_f64_vec_set";
    } else if (al_equal(ub, "f32-vec")) {
      return "rt_fbip_f32_vec_set";
    } else if (al_equal(ub, "i32-vec")) {
      return "rt_fbip_i32_vec_set";
    } else if (al_equal(ub, "u8-vec")) {
      return "rt_fbip_u8_vec_set";
    } else if (al_equal(ub, "vec")) {
      return "rt_fbip_vec_set";
    } else {
      return nullptr;
    }
  } else if (al_equal(bn, "f64-vec-axpy")) {
    if (al_is_null(xa_air_l_uniq_expr_base(al_nth(int64_t{2}, args), env, st))) {
      return nullptr;
    } else {
      return "rt_fbip_f64_vec_axpy";
    }
  } else if (xa_air_l_ro_upd_idx(bn, xa_list_len(args)) >= int64_t{0}) {
    if (al_equal(xa_air_l_uniq_expr_base(
      al_nth(xa_air_l_ro_upd_idx(bn, xa_list_len(args)), args),
      env,
      st
    ), xa_air_l_ro_upd_base(bn))) {
      return al_cat("rt_fbip_", al_sub(al_nth(int64_t{1}, xa_builtin_info(bn)), int64_t{5}, al_len(al_nth(int64_t{1}, xa_builtin_info(bn)))));
    } else {
      return nullptr;
    }
  } else if (al_equal(bn, "u8-vec-copy-str")) {
    if (al_equal(xa_air_l_uniq_expr_base(al_head(args), env, st), "u8-vec")) {
      return "rt_fbip_u8_vec_copy_str";
    } else {
      return nullptr;
    }
  } else if (al_equal(bn, "u8-vec-copy-str-2d")) {
    if (al_equal(xa_air_l_uniq_expr_base(al_head(args), env, st), "u8-vec")) {
      return "rt_fbip_u8_vec_copy_str_2d";
    } else {
      return nullptr;
    }
  } else if (al_equal(bn, "u8-vec-fill")) {
    if (al_equal(xa_air_l_uniq_expr_base(al_head(args), env, st), "u8-vec")) {
      return "rt_fbip_u8_vec_fill";
    } else {
      return nullptr;
    }
  } else if (al_equal(bn, "u8-vec-set-u16") ||
    al_equal(bn, "u8-vec-set-u32") ||
    al_equal(bn, "u8-vec-set-u56")) {
    if (al_equal(xa_air_l_uniq_expr_base(al_head(args), env, st), "u8-vec")) {
      return al_cat("rt_fbip_", al_sub(al_nth(int64_t{1}, xa_builtin_info(bn)), int64_t{5}, al_len(al_nth(int64_t{1}, xa_builtin_info(bn)))));
    } else {
      return nullptr;
    }
  } else if (al_equal(bn, "ffi-read-f64-vec-into!")) {
    if (al_equal(xa_air_l_uniq_expr_base(al_head(args), env, st), "f64-vec")) {
      return "rt_fbip_ffi_read_f64_vec_into";
    } else {
      return nullptr;
    }
  } else if (!(al_equal(bn, "vec-set") ||
    al_equal(bn, "i64-vec-set") ||
    al_equal(bn, "f64-vec-set") ||
    al_equal(bn, "f32-vec-set") ||
    al_equal(bn, "i32-vec-set") ||
    al_equal(bn, "u8-vec-set") ||
    al_equal(bn, "map-put"))) {
    return nullptr;
  } else if (al_is_null(xa_air_l_uniq_expr_base(al_head(args), env, st))) {
    return nullptr;
  } else if (al_equal(bn, "vec-set")) {
    return "rt_fbip_vec_set";
  } else if (al_equal(bn, "map-put")) {
    return "rt_fbip_map_put";
  } else {
    return al_cat("rt_fbip_", al_cat(al_sub(bn, int64_t{0}, al_fx_sub(al_len(bn), int64_t{8})), "_vec_set"));
  }
}

/// Map a list of certified FBIP parameter names through the function's entry environment into SSA-name lookup maps.
[[nodiscard]] AlVal xa_air_l_fbip_bind_map(auto pnames, auto env, auto acc) {
  if (al_is_null(pnames)) {
    return acc;
  } else {
    const auto vh = xa_sb_get_val(al_head(pnames), env);
    return xa_air_l_fbip_bind_map(
      al_tail(pnames),
      env,
      al_if(al_is_str(vh), [&]() { return xa_sb_put(vh, true, acc); }, [&]() { return acc; })
    );
  }
}

/// Collect certified FBIP linear-ownership parameter names `(rlin-names mlin-names)` for `fname` from `-O2` `lintbl`.
[[nodiscard]] AlVal xa_air_l_cmod_fbip_pnames_loop(auto fname, auto pnames, auto cmod, auto r_acc, auto m_acc) {
  if (al_is_null(pnames)) {
    if (al_is_null(r_acc) && al_is_null(m_acc)) {
      return nullptr;
    } else {
      return al_list(r_acc, m_acc);
    }
  } else {
    const auto pn = al_head(pnames);
    return xa_air_l_cmod_fbip_pnames_loop(
      fname,
      al_tail(pnames),
      cmod,
      al_if(al_truthy(xa_o2_param_rlin_p(fname, pn, cmod)), [&]() { return al_cons(pn, r_acc); }, [&]() { return r_acc; }),
      al_if(al_truthy(xa_o2_param_mlin_p(fname, pn, cmod)), [&]() { return al_cons(pn, m_acc); }, [&]() { return m_acc; })
    );
  }
}

/// Desugar of a tail (apply f p1..pk L) with runtime list L. f/p/L are evaluated once, in order.
/// Synthesize a numbered temporary symbol (`pfx + i`) used in tail `apply` desugaring.
[[nodiscard]] AlVal xa_air_l_ap_sym(auto pfx, auto i) {
  return al_sym(al_cat(pfx, al_str(i)));
}

/// Generate a list of `n` numbered temporary parameter symbols for tail `apply` prefix arguments.
[[nodiscard]] AlVal xa_air_l_ap_names(auto pfx, auto i, auto n, auto acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    return xa_air_l_ap_names(
      pfx,
      al_fx_add(i, int64_t{1}),
      n,
      al_cons(xa_air_l_ap_sym(pfx, i), acc)
    );
  }
}

/// Pair temporary symbols with prefix argument expressions into `let*` binding forms.
[[nodiscard]] AlVal xa_air_l_ap_binds(auto names, auto exprs, auto acc) {
  if (al_is_null(names)) {
    return al_reverse(acc);
  } else {
    return xa_air_l_ap_binds(
      al_tail(names),
      al_tail(exprs),
      al_cons(al_list(al_head(names), al_head(exprs)), acc)
    );
  }
}

/// (cdr^i lv)
/// Build nested `__xa_b_cdr` calls indexing the i-th tail of a runtime `apply` argument list.
[[nodiscard]] AlVal xa_air_l_ap_tail_expr(auto lv, auto i) {
  if (i == int64_t{0}) {
    return lv;
  } else {
    return xa_air_l_ap_tail_expr(al_list(al_sym("__xa_b_cdr"), lv), al_fx_sub(i, int64_t{1}));
  }
}

/// Build `(__xa_b_car (cdr^i lv))` extraction forms for elements `0..n-1` of a runtime `apply` list.
[[nodiscard]] AlVal xa_air_l_ap_elems(auto lv, auto i, auto n, auto acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    return xa_air_l_ap_elems(
      lv,
      al_fx_add(i, int64_t{1}),
      n,
      al_cons(al_list(al_sym("__xa_b_car"), xa_air_l_ap_tail_expr(lv, i)), acc)
    );
  }
}

/// Build `(__xa_b_pairp (cdr^i lv))` guards verifying a runtime `apply` list has at least `n` cons cells.
[[nodiscard]] AlVal xa_air_l_ap_pairs(auto lv, auto i, auto n, auto acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    return xa_air_l_ap_pairs(
      lv,
      al_fx_add(i, int64_t{1}),
      n,
      al_cons(al_list(al_sym("__xa_b_pairp"), xa_air_l_ap_tail_expr(lv, i)), acc)
    );
  }
}

/// Construct one `cond` branch matching an exact `n`-element runtime list and tail-calling via `__xa_b_funcall`.
[[nodiscard]] AlVal xa_air_l_ap_clause(auto fv, auto pnames, auto lv, auto n) {
  return al_list(
    al_cons(al_sym("and"), al_append(xa_air_l_ap_pairs(lv, int64_t{0}, n, nullptr), al_list(al_list(al_sym("__xa_b_null"), xa_air_l_ap_tail_expr(lv, n))))),
    al_cons(al_sym("__xa_b_funcall"), al_cons(fv, al_append(pnames, xa_air_l_ap_elems(lv, int64_t{0}, n, nullptr))))
  );
}

/// Generate `cond` dispatch clauses for runtime `apply` list lengths from `n` up to `max`.
[[nodiscard]] AlVal xa_air_l_ap_clauses(auto fv, auto pnames, auto lv, auto n, auto max, auto acc) {
  if (n > max) {
    return al_reverse(acc);
  } else {
    return xa_air_l_ap_clauses(
      fv,
      pnames,
      lv,
      al_fx_add(n, int64_t{1}),
      max,
      al_cons(xa_air_l_ap_clause(fv, pnames, lv, n), acc)
    );
  }
}

/// Desugar a tail `(apply f p1..pk L)` into a `let*` + `cond` dispatching list lengths up to 6 total args
/// to guaranteed tail `__xa_b_funcall` calls.
[[nodiscard]] AlVal xa_air_l_apply_dispatch(auto args, auto env, auto fn_sigs) {
  const auto f = al_head(args);
  const auto k = al_fx_sub(xa_list_len(args), int64_t{2});
  const auto ps = al_tail(al_reverse(al_tail(al_reverse(args))));
  const auto lexpr = al_head(al_reverse(args));
  const auto direct = xa_air_l_direct_callee_sym_p(f, env, fn_sigs);
  const auto fsym = al_sym("__xa_ap_f");
  const auto fv = al_if(al_truthy(direct), [&]() { return f; }, [&]() { return fsym; });
  const auto pnames = xa_air_l_ap_names("__xa_ap_a", int64_t{0}, k, nullptr);
  const auto lv = al_sym("__xa_ap_l");
  const auto binds = al_append(al_if(al_truthy(direct), [&]() { return nullptr; }, [&]() { return al_list(al_list(fsym, f)); }), al_append(xa_air_l_ap_binds(pnames, ps, nullptr), al_list(al_list(lv, lexpr))));
  const auto clauses = xa_air_l_ap_clauses(fv, pnames, lv, int64_t{0}, al_fx_sub(int64_t{6}, k), nullptr);
  const auto fallback = al_list(
    int64_t{1},
    al_cons(al_sym("__xa_b_apply"), al_cons(fv, al_append(pnames, al_list(lv))))
  );
  return al_list(
    al_sym("let*"),
    binds,
    al_cons(al_sym("cond"), al_append(clauses, al_list(fallback)))
  );
}

/// (apply f p... (list e...)) whose last argument is a literal (list ...) call of the builtin list
[[nodiscard]] AlVal xa_air_l_apply_spread_p(auto args, auto env, auto fn_sigs) {
  return al_and(
    al_is_pair(args),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(al_tail(args)),
        [&]() -> AlVal {
          return al_and(
            xa_air_proper_list_p(args),
            [&]() -> AlVal {
              return [&]() -> AlVal {
                const auto l = al_head(al_reverse(args));
                return al_and(
                  al_is_pair(l),
                  [&]() -> AlVal {
                    return al_and(
                      xa_air_proper_list_p(l),
                      [&]() -> AlVal {
                        return (al_is_sym(al_head(l)) &&
                          al_equal(al_str(al_head(l)), "list") &&
                          al_is_null(xa_sb_has_p("list", env)) &&
                          al_is_null(xa_sb_has_p("list", fn_sigs)) &&
                          (al_fx_add(xa_list_len(args), xa_list_len(al_tail(l))) <= int64_t{1031}));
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

/// Splice the trailing literal `(list ...)` elements directly into the preceding `apply` argument list.
[[nodiscard]] AlVal xa_air_l_apply_spread_args(auto args, auto acc) {
  if (al_is_null(al_tail(args))) {
    return al_append(al_reverse(acc), al_tail(al_head(args)));
  } else {
    return xa_air_l_apply_spread_args(al_tail(args), al_cons(al_head(args), acc));
  }
}

/// Populate a `name -> retcnt` map by iterating over all keys of the module function signature table.
[[nodiscard]] AlVal xa_air_l_fnsigs_retmap_keys(auto ks, auto fn_sigs, auto m) {
  if (al_is_null(ks)) {
    return m;
  } else {
    const auto k = al_head(ks);
    const auto sig = xa_sb_get_val(k, fn_sigs);
    return xa_air_l_fnsigs_retmap_keys(
      al_tail(ks),
      fn_sigs,
      al_if(al_is_pair(sig), [&]() { return xa_sb_put(k, al_nth(int64_t{1}, sig), m); }, [&]() { return m; })
    );
  }
}

/// Project the module `fn-sigs` table down to a `name -> retcnt` map for return-arity inference.
[[nodiscard]] AlVal xa_air_l_fnsigs_to_retmap(auto fn_sigs) {
  return xa_air_l_fnsigs_retmap_keys(al_map_keys(fn_sigs), fn_sigs, AlMap{});
}

/// Check whether a symbol name denotes any recognized builtin or primitive (used for first-class builtin
/// closure references and purity checks).
[[nodiscard]] AlVal xa_air_l_builtin_sym_p(auto hn) {
  return ((!al_is_null(xa_air_l_pred_kind(hn))) ||
    (!al_is_null(xa_air_l_cmp_op(hn))) ||
    (!al_is_null(xa_air_l_unary_h_op(hn))) ||
    (!al_is_null(xa_air_l_compound_pair_ops(hn))) ||
    (!al_is_null(xa_air_l_binary_h_op(hn))) ||
    (!al_is_null(xa_air_l_ternary_h_op(hn))) ||
    (!al_is_null(xa_air_l_rt_builtin(hn))) ||
    al_equal(hn, "+") ||
    al_equal(hn, "-") ||
    al_equal(hn, "*") ||
    al_equal(hn, "/") ||
    al_equal(hn, "fx-") ||
    al_equal(hn, "list") ||
    al_equal(hn, "vec") ||
    al_equal(hn, "map") ||
    al_equal(hn, "cat") ||
    al_equal(hn, "string-append") ||
    al_equal(hn, "not") ||
    al_equal(hn, "null") ||
    al_equal(hn, "error") ||
    al_equal(hn, "__xa_contract_fail"));
}

/// Main AST expression lowering entry: emit constants, resolve variables/functions/builtins as values, or
/// dispatch list forms to `xa-air-l-eval-call`.
[[nodiscard]] AlVal xa_air_l_eval(auto expr, auto env, auto in_tail, auto want_mv, auto kstk, auto st) {
  if (al_is_null(expr)) {
    const auto r = xa_air_l_emit_nil(st);
    return xa_air_l_return(al_list(al_sym("ok"), al_head(r)), in_tail, want_mv, kstk, al_tail(r));
  } else if (al_eq(expr, true) && al_is_null(xa_sb_has_p("t", env))) {
    const auto r = xa_air_l_emit_t(st);
    return xa_air_l_return(al_list(al_sym("ok"), al_head(r)), in_tail, want_mv, kstk, al_tail(r));
  } else if (al_is_int(expr)) {
    const auto r = xa_air_l_emit_int(expr, st);
    return xa_air_l_return(al_list(al_sym("ok"), al_head(r)), in_tail, want_mv, kstk, al_tail(r));
  } else if (al_is_f64(expr)) {
    const auto r = xa_air_l_emit_f64(expr, st);
    return xa_air_l_return(al_list(al_sym("ok"), al_head(r)), in_tail, want_mv, kstk, al_tail(r));
  } else if (al_is_str(expr)) {
    const auto r = xa_air_l_emit_str_const(expr, st);
    return xa_air_l_return(al_list(al_sym("ok"), al_head(r)), in_tail, want_mv, kstk, al_tail(r));
  } else if (al_is_vec(expr)) {
    const auto r = xa_air_l_emit_vec_data(expr, st);
    return xa_air_l_return(al_list(al_sym("ok"), al_head(r)), in_tail, want_mv, kstk, al_tail(r));
  } else if (al_is_sym(expr)) {
    const auto nm = al_str(expr);
    const auto is_alias = al_and(
      (al_len(nm) > int64_t{0}),
      [&]() -> AlVal {
        return al_and((al_at_c<0>(nm) == int64_t{95}), [&]() -> AlVal { return xa_bi_alias_p(nm); });
      }
    );
    const auto vh = al_if(al_truthy(is_alias), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(nm, env); });
    if (!al_is_null(vh)) {
      return xa_air_l_return(
        al_list(al_sym("ok"), xa_air_l_lookup_var(vh, st)),
        in_tail,
        want_mv,
        kstk,
        st
      );
    } else {
      const auto bnm = al_if(al_truthy(is_alias), [&]() { return xa_bi_name(nm); }, [&]() { return nm; });
      const auto fh = al_if(al_truthy(is_alias), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(nm, xa_air_l_st_fnsigs(st)); });
      if (!al_is_null(fh)) {
        const auto fcaps = al_if(al_truthy(xa_air_v_dyn_thunk_p(nm)), [&]() { return int64_t{0}; }, [&]() { return al_nth(int64_t{2}, fh); });
        const auto attrs = xa_air_l_caps_attrs(fcaps);
        const auto st0 = xa_air_l_st_add_cap(st, fcaps);
        const auto r = xa_air_l_emit1_attrs(
          "clo",
          "val",
          "h.clo.new",
          al_list(al_list(al_sym("imm-sym"), nm)),
          attrs,
          st0
        );
        return xa_air_l_return(al_list(al_sym("ok"), al_head(r)), in_tail, want_mv, kstk, al_tail(r));
      } else if (al_truthy(xa_air_l_builtin_sym_p(bnm)) && al_truthy(xa_air_l_inline_only_builtin_p(bnm))) {
        const auto lr = xa_air_l_lower_lambda(
          al_list(al_sym("__xa_fp_x")),
          al_list(al_list(al_sym(al_cat("__xa_b_", bnm)), al_sym("__xa_fp_x"))),
          nullptr,
          st
        );
        if (al_truthy(xa_air_err_p(al_head(lr)))) {
          return xa_air_l_cont(al_list(al_sym("err"), al_tail(al_head(lr))), kstk, al_tail(lr));
        } else {
          return xa_air_l_return(
            al_list(al_sym("ok"), al_tail(al_head(lr))),
            in_tail,
            want_mv,
            kstk,
            al_tail(lr)
          );
        }
      } else if (al_truthy(xa_air_l_builtin_sym_p(bnm)) &&
        al_equal(bnm, "ffi-ext-bytes-wrap") &&
        al_truthy(xa_sb_has_p(" ?wasm", xa_air_l_st_fnsigs(st)))) {
        return xa_air_l_cont(
          al_list(al_sym("err"), "ffi-ext-bytes-wrap is not supported on wasm32"),
          kstk,
          st
        );
      } else if (al_truthy(xa_air_l_builtin_sym_p(bnm))) {
        const auto bi = xa_air_l_rt_builtin(bnm);
        const auto cap0 = al_if(al_is_null(bi), [&]() { return xa_op_required_cap(bnm); }, [&]() { return al_nth(int64_t{3}, bi); });
        const auto cap = al_if((al_equal(cap0, "dyn") && al_truthy(xa_air_l_pure_clo_ok_p(st))), [&]() { return nullptr; }, [&]() { return cap0; });
        const auto attrs = al_if(al_is_null(cap), [&]() { return nullptr; }, [&]() { return al_list(al_list("cap", cap)); });
        const auto st0 = al_if(al_is_null(cap), [&]() { return st; }, [&]() { return xa_air_l_st_add_cap(st, xa_air_cap_bit(cap)); });
        const auto r = xa_air_l_emit1_attrs(
          "clo",
          "val",
          "h.clo.new",
          al_list(al_list(al_sym("imm-sym"), nm)),
          attrs,
          st0
        );
        return xa_air_l_return(al_list(al_sym("ok"), al_head(r)), in_tail, want_mv, kstk, al_tail(r));
      } else if (al_equal(nm, "t")) {
        const auto r = xa_air_l_emit_t(st);
        return xa_air_l_return(al_list(al_sym("ok"), al_head(r)), in_tail, want_mv, kstk, al_tail(r));
      } else if (al_equal(nm, "nil")) {
        const auto r = xa_air_l_emit_nil(st);
        return xa_air_l_return(al_list(al_sym("ok"), al_head(r)), in_tail, want_mv, kstk, al_tail(r));
      } else {
        return xa_air_l_cont(al_list(al_sym("err"), al_cat("Unbound variable: ", nm)), kstk, st);
      }
    }
  } else if (al_is_pair(expr)) {
    if (al_is_null(xa_air_l_st_dbg(st))) {
      return xa_air_l_eval_call(expr, env, in_tail, want_mv, kstk, st);
    } else {
      return xa_dws_l_eval_call(expr, env, in_tail, want_mv, kstk, st);
    }
  } else {
    return xa_air_l_cont(
      al_list(al_sym("err"), "air-lower: unsupported expression form"),
      kstk,
      st
    );
  }
}

/// Identify continuation frame tags that simply propagate an already-terminated (`term`) control-flow
/// result upward without emitting dead code.
[[nodiscard]] AlVal xa_air_l_cont_term_pass_p(auto tag) {
  return (al_eq(tag, al_sym("seq")) ||
    al_eq(tag, al_sym("args-next")) ||
    al_eq(tag, al_sym("thread-step")) ||
    al_eq(tag, al_sym("let-rhs")) ||
    al_eq(tag, al_sym("letstar-rhs")) ||
    al_eq(tag, al_sym("mvlet-prod")) ||
    al_eq(tag, al_sym("setq-val")) ||
    al_eq(tag, al_sym("cond-val")) ||
    al_eq(tag, al_sym("cond-null")) ||
    al_eq(tag, al_sym("cond-cmp-l")) ||
    al_eq(tag, al_sym("cond-cmp-r")) ||
    al_eq(tag, al_sym("cond-is")) ||
    al_eq(tag, al_sym("cond-plain-vec-p")) ||
    al_eq(tag, al_sym("cond-raw-struct-p")) ||
    al_eq(tag, al_sym("cond-seq")) ||
    al_eq(tag, al_sym("cond-env-exit")) ||
    al_eq(tag, al_sym("cond-let-rhs")) ||
    al_eq(tag, al_sym("cond-letstar-rhs")) ||
    al_eq(tag, al_sym("case-subj")) ||
    al_eq(tag, al_sym("ret-val-done")) ||
    al_eq(tag, al_sym("val-null")) ||
    al_eq(tag, al_sym("val-is")) ||
    al_eq(tag, al_sym("val-cmp")) ||
    al_eq(tag, al_sym("bin-with-val")) ||
    al_eq(tag, al_sym("pair2")) ||
    al_eq(tag, al_sym("plain-vec-p")) ||
    al_eq(tag, al_sym("raw-struct-p")));
}

/// Lower `__xa_plain_vec_p`: return `t` iff `v` is a tag-5 boxed vector with subtag 104 (excluding raw structs
/// 120/152). The vec-family test uses `h.is` and the subtag read goes through an `h.refine (kind vec)` justified
/// by it, so the `-5` header offset stays inside a verified AIR-H kind window.
[[nodiscard]] AlVal xa_air_l_emit_plain_vec_p(auto v, auto in_tail, auto want_mv, auto rem, auto st) {
  const auto kr = xa_air_l_emit1(
    "pvk",
    "b1",
    "h.is",
    al_list(al_list(al_sym("imm-kind"), "vec"), al_list(al_sym("var"), v)),
    st
  );
  const auto bh = xa_air_l_fresh_blk("pvh_", al_tail(kr));
  const auto bok = xa_air_l_fresh_blk("pvo_", al_tail(bh));
  const auto bf = xa_air_l_fresh_blk("pvf_", al_tail(bok));
  const auto bj = xa_air_l_fresh_blk("pvj_", al_tail(bf));
  const auto st1 = xa_air_l_close_blk(
    xa_air_l_br_term(al_head(kr), al_head(bh), al_head(bf), al_tail(bj)),
    al_tail(bj)
  );
  const auto st2 = xa_air_l_open_blk_mut(al_head(bh), nullptr, nullptr, st1);
  const auto vvr = xa_air_l_emit1(
    "pvv",
    "val",
    "h.refine",
    al_list(al_list(al_sym("var"), v), al_list(al_sym("imm-fact"), al_list("kind", "vec"))),
    st2
  );
  const auto hdr = xa_air_l_emit1(
    "pvhd",
    "i64",
    "l.load",
    al_list(
      al_list(al_sym("imm-type"), "i64"),
      al_list(al_sym("var"), al_head(vvr)),
      al_list(al_sym("imm-i"), int64_t{-5})
    ),
    al_tail(vvr)
  );
  const auto subr = xa_air_l_emit1(
    "pvsb",
    "i64",
    "l.and",
    al_list(al_list(al_sym("var"), al_head(hdr)), al_list(al_sym("imm-i"), int64_t{248})),
    al_tail(hdr)
  );
  const auto i104 = xa_air_l_emit1(
    "pv104",
    "b1",
    "l.eq",
    al_list(al_list(al_sym("var"), al_head(subr)), al_list(al_sym("imm-i"), int64_t{104})),
    al_tail(subr)
  );
  const auto st3 = xa_air_l_close_blk(
    xa_air_l_br_term(al_head(i104), al_head(bok), al_head(bf), al_tail(i104)),
    al_tail(i104)
  );
  const auto st4 = xa_air_l_open_blk_mut(al_head(bok), nullptr, nullptr, st3);
  const auto tvr = xa_air_l_emit_t(st4);
  const auto st5 = xa_air_l_close_blk(
    xa_air_l_jump_term(al_head(bj), al_list(al_head(tvr)), al_tail(tvr)),
    al_tail(tvr)
  );
  const auto st6 = xa_air_l_open_blk_mut(al_head(bf), nullptr, nullptr, st5);
  const auto nvr = xa_air_l_emit_nil(st6);
  const auto st7 = xa_air_l_close_blk(
    xa_air_l_jump_term(al_head(bj), al_list(al_head(nvr)), al_tail(nvr)),
    al_tail(nvr)
  );
  const auto vr = xa_air_l_fresh_vals_loop("mr_", int64_t{1}, st7, nullptr);
  const auto pnames = al_head(vr);
  const auto jparams = xa_air_l_params_add_nil_facts(xa_air_l_mk_dst_specs(pnames, nullptr), nullptr);
  const auto st8 = xa_air_l_open_blk_mut(al_head(bj), jparams, nullptr, al_tail(vr));
  return xa_air_l_return(al_list(al_sym("ok"), al_head(pnames)), in_tail, want_mv, rem, st8);
}

/// Lower `__xa_raw_{f64,i64}_struct_p`: emit short-circuiting kind (`h.is`, foldable by facts), exact header size
/// (`8 * (nf + 2)` bytes, i.e. `nf + 1` slots) and slot-0 tag checks, reading the object directly; returns `t` or `nil`.
/// The header and slot reads go through an `h.refine` justified by the kind test just branched on, so their negative
/// and positive offsets stay in bounds for `xa-air-verify-mod` even when `v` still carries a disjoint static kind.
[[nodiscard]] AlVal xa_air_l_emit_raw_struct_p(auto v, auto sub, auto nf, auto tag_sym, auto in_tail, auto want_mv, auto rem, auto st) {
  const auto kind_str = ((sub == int64_t{120}) ? "raw-f64-struct" : "raw-i64-struct");
  const auto kr = xa_air_l_emit1(
    "rk",
    "b1",
    "h.is",
    al_list(al_list(al_sym("imm-kind"), kind_str), al_list(al_sym("var"), v)),
    st
  );
  const auto bl = xa_air_l_fresh_blk("rsl_", al_tail(kr));
  const auto bt = xa_air_l_fresh_blk("rst_", al_tail(bl));
  const auto bok = xa_air_l_fresh_blk("rso_", al_tail(bt));
  const auto bf = xa_air_l_fresh_blk("rsf_", al_tail(bok));
  const auto bj = xa_air_l_fresh_blk("rsj_", al_tail(bf));
  const auto st1 = xa_air_l_close_blk(
    xa_air_l_br_term(al_head(kr), al_head(bl), al_head(bf), al_tail(bj)),
    al_tail(bj)
  );
  const auto st2 = xa_air_l_open_blk_mut(al_head(bl), nullptr, nullptr, st1);
  const auto vvr = xa_air_l_emit1(
    "rsv",
    "val",
    "h.refine",
    al_list(
      al_list(al_sym("var"), v),
      al_list(al_sym("imm-fact"), al_list("kind", kind_str))
    ),
    st2
  );
  const auto sv = al_head(vvr);
  const auto hdr = xa_air_l_emit1(
    "rhd",
    "i64",
    "l.load",
    al_list(
      al_list(al_sym("imm-type"), "i64"),
      al_list(al_sym("var"), sv),
      al_list(al_sym("imm-i"), int64_t{-5})
    ),
    al_tail(vvr)
  );
  const auto szr = xa_air_l_emit1(
    "rsz",
    "i64",
    "l.shr",
    al_list(al_list(al_sym("var"), al_head(hdr)), al_list(al_sym("imm-i"), int64_t{8})),
    al_tail(hdr)
  );
  const auto lck = xa_air_l_emit1(
    "rlk",
    "b1",
    "l.eq",
    al_list(
      al_list(al_sym("var"), al_head(szr)),
      al_list(al_sym("imm-i"), al_fx_mul(int64_t{8}, al_fx_add(nf, int64_t{2})))
    ),
    al_tail(szr)
  );
  const auto st3 = xa_air_l_close_blk(
    xa_air_l_br_term(al_head(lck), al_head(bt), al_head(bf), al_tail(lck)),
    al_tail(lck)
  );
  const auto st4 = xa_air_l_open_blk_mut(al_head(bt), nullptr, nullptr, st3);
  const auto t0r = xa_air_l_emit1(
    "rt0_",
    "val",
    "l.load",
    al_list(
      al_list(al_sym("imm-type"), "val"),
      al_list(al_sym("var"), sv),
      al_list(al_sym("imm-i"), int64_t{3})
    ),
    st4
  );
  const auto tgr = xa_air_l_quote_eval(tag_sym, al_tail(t0r));
  const auto tck = xa_air_l_emit1(
    "rtk",
    "b1",
    "h.eq",
    al_list(al_list(al_sym("var"), al_head(t0r)), al_list(al_sym("var"), al_head(tgr))),
    al_tail(tgr)
  );
  const auto st5 = xa_air_l_close_blk(
    xa_air_l_br_term(al_head(tck), al_head(bok), al_head(bf), al_tail(tck)),
    al_tail(tck)
  );
  const auto st6 = xa_air_l_open_blk_mut(al_head(bok), nullptr, nullptr, st5);
  const auto tvr = xa_air_l_emit_t(st6);
  const auto st7 = xa_air_l_close_blk(
    xa_air_l_jump_term(al_head(bj), al_list(al_head(tvr)), al_tail(tvr)),
    al_tail(tvr)
  );
  const auto st8 = xa_air_l_open_blk_mut(al_head(bf), nullptr, nullptr, st7);
  const auto nvr = xa_air_l_emit_nil(st8);
  const auto st9 = xa_air_l_close_blk(
    xa_air_l_jump_term(al_head(bj), al_list(al_head(nvr)), al_tail(nvr)),
    al_tail(nvr)
  );
  const auto vr = xa_air_l_fresh_vals_loop("mr_", int64_t{1}, st9, nullptr);
  const auto pnames = al_head(vr);
  const auto jparams = xa_air_l_params_add_nil_facts(xa_air_l_mk_dst_specs(pnames, nullptr), nullptr);
  const auto st10 = xa_air_l_open_blk_mut(al_head(bj), jparams, nullptr, al_tail(vr));
  return xa_air_l_return(al_list(al_sym("ok"), al_head(pnames)), in_tail, want_mv, rem, st10);
}

/// Resume left-to-right argument evaluation, or emit the planned call once all values are available.
// local
[[nodiscard]] AlVal xa_air_l_cont_args_next(auto vres, auto fr, auto rem, auto st) {
  const auto todo = al_nth(int64_t{1}, fr);
  const auto env = al_nth(int64_t{2}, fr);
  const auto done = al_cons(al_nth(int64_t{1}, vres), al_nth(int64_t{3}, fr));
  const auto ctag = al_nth(int64_t{4}, fr);
  const auto cdata = al_nth(int64_t{5}, fr);
  const auto last_vs = al_nth(int64_t{6}, fr);
  if (al_is_null(todo)) {
    return xa_air_opt_kb_sp_call(
      ctag,
      cdata,
      xa_append_fast(al_reverse(done), last_vs),
      env,
      rem,
      st
    );
  } else {
    return xa_air_l_eval(
      al_head(todo),
      env,
      nullptr,
      int64_t{1},
      al_cons(al_list(al_sym("args-next"), al_tail(todo), env, done, ctag, cdata, last_vs), rem),
      st
    );
  }
}

/// Pass the previous result to the next pipeline step, preserving tail context only for the final step.
// local
[[nodiscard]] AlVal xa_air_l_cont_thread_step(auto vres, auto fr, auto rem, auto st) {
  const auto steps = al_nth(int64_t{1}, fr);
  const auto env = al_nth(int64_t{2}, fr);
  const auto in_tail = al_nth(int64_t{3}, fr);
  const auto want_mv = al_nth(int64_t{4}, fr);
  const auto step = al_head(steps);
  const auto rsteps = al_tail(steps);
  if (al_is_null(rsteps)) {
    return xa_air_l_eval_thread_step(
      step,
      al_nth(int64_t{1}, vres),
      env,
      in_tail,
      want_mv,
      rem,
      st
    );
  } else {
    return xa_air_l_eval_thread_step(
      step,
      al_nth(int64_t{1}, vres),
      env,
      nullptr,
      int64_t{1},
      al_cons(al_list(al_sym("thread-step"), rsteps, env, in_tail, want_mv), rem),
      st
    );
  }
}

/// Collect parallel binding values before extending the environment and entering the body.
// local
[[nodiscard]] AlVal xa_air_l_cont_let_rhs(auto vres, auto fr, auto rem, auto st) {
  const auto nm = al_nth(int64_t{1}, fr);
  const auto todo = al_nth(int64_t{2}, fr);
  const auto done = al_cons(al_cons(nm, al_nth(int64_t{1}, vres)), al_nth(int64_t{3}, fr));
  const auto body = al_nth(int64_t{4}, fr);
  const auto env = al_nth(int64_t{5}, fr);
  const auto in_tail = al_nth(int64_t{6}, fr);
  const auto want_mv = al_nth(int64_t{7}, fr);
  if (al_is_null(todo)) {
    const auto old_mkeys = xa_air_l_st_mutkeys(st);
    const auto br = xa_air_l_bind_parallel_env_st(al_reverse(done), env, st);
    const auto nenv = al_head(br);
    const auto st1 = al_tail(br);
    const auto rem1 = al_if((xa_list_len(xa_air_l_st_mutkeys(st1)) == xa_list_len(old_mkeys)), [&]() { return rem; }, [&]() { return al_cons(al_list(al_sym("restore-mkeys"), old_mkeys), rem); });
    return xa_air_l_eval_seq(body, nenv, in_tail, want_mv, rem1, st1);
  } else {
    const auto bn = xa_air_l_let_bind_name(al_head(todo));
    return xa_air_l_eval(
      al_nth(int64_t{1}, bn),
      env,
      nullptr,
      int64_t{1},
      al_cons(al_list(
        al_sym("let-rhs"),
        al_head(bn),
        al_tail(todo),
        done,
        body,
        env,
        in_tail,
        want_mv
      ), rem),
      st
    );
  }
}

/// Bind the latest value before evaluating the next sequential initializer or the body.
// local
[[nodiscard]] AlVal xa_air_l_cont_letstar_rhs(auto vres, auto fr, auto rem, auto st) {
  const auto nm = al_nth(int64_t{1}, fr);
  const auto todo = al_nth(int64_t{2}, fr);
  const auto body = al_nth(int64_t{3}, fr);
  const auto br = xa_air_l_bind_lex(nm, al_nth(int64_t{1}, vres), al_nth(int64_t{4}, fr), st);
  const auto nenv = al_head(br);
  const auto st1 = al_tail(br);
  const auto in_tail = al_nth(int64_t{5}, fr);
  const auto want_mv = al_nth(int64_t{6}, fr);
  if (al_is_null(todo)) {
    return xa_air_l_eval_seq(body, nenv, in_tail, want_mv, rem, st1);
  } else {
    const auto bn = xa_air_l_let_bind_name(al_head(todo));
    if (al_is_null(bn)) {
      return xa_air_l_cont(al_list(al_sym("err"), "air-lower: malformed let* binding"), rem, st1);
    } else {
      return xa_air_l_eval(
        al_nth(int64_t{1}, bn),
        nenv,
        nullptr,
        int64_t{1},
        al_cons(al_list(al_sym("letstar-rhs"), al_head(bn), al_tail(todo), body, nenv, in_tail, want_mv), rem),
        st1
      );
    }
  }
}

/// Bind the requested results of a multiple-value producer before lowering the body.
// local
[[nodiscard]] AlVal xa_air_l_cont_mvlet_prod(auto vres, auto fr, auto rem, auto st) {
  const auto vars = al_nth(int64_t{1}, fr);
  const auto nv = al_nth(int64_t{2}, fr);
  const auto body = al_nth(int64_t{3}, fr);
  const auto env = al_nth(int64_t{4}, fr);
  const auto in_tail = al_nth(int64_t{5}, fr);
  const auto want_mv = al_nth(int64_t{6}, fr);
  const auto pr = xa_air_l_res_to_vars(vres, nv, st);
  const auto old_mkeys = xa_air_l_st_mutkeys(al_tail(pr));
  const auto br = xa_air_l_bind_mv_env_st(vars, al_head(pr), env, al_tail(pr));
  const auto nenv = al_head(br);
  const auto st1 = al_tail(br);
  const auto rem1 = al_if((xa_list_len(xa_air_l_st_mutkeys(st1)) == xa_list_len(old_mkeys)), [&]() { return rem; }, [&]() { return al_cons(al_list(al_sym("restore-mkeys"), old_mkeys), rem); });
  return xa_air_l_eval_seq(body, nenv, in_tail, want_mv, rem1, st1);
}

/// Record the assigned SSA value in the mutable environment and return it.
// local
[[nodiscard]] AlVal xa_air_l_cont_setq_val(auto vres, auto fr, auto rem, auto st) {
  const auto mkey = al_nth(int64_t{1}, fr);
  const auto in_tail = al_nth(int64_t{2}, fr);
  const auto want_mv = al_nth(int64_t{3}, fr);
  const auto v = al_nth(int64_t{1}, vres);
  const auto st1 = xa_air_l_st_set_mut(
    st,
    xa_air_l_st_mutkeys(st),
    xa_sb_put(mkey, v, xa_air_l_st_mutvals(st)),
    xa_air_l_st_mutid(st)
  );
  return xa_air_l_return(al_list(al_sym("ok"), v), in_tail, want_mv, rem, st1);
}

/// Lower the reachable loop body or exit after the condition has emitted its branches.
// local
[[nodiscard]] AlVal xa_air_l_cont_while_after_cond(auto vres, auto fr, auto rem, auto st) {
  if (al_eq(al_head(vres), al_sym("term"))) {
    return xa_air_l_cont(vres, rem, st);
  } else {
    const auto body_b = al_nth(int64_t{1}, fr);
    const auto exit_b = al_nth(int64_t{2}, fr);
    const auto body = al_nth(int64_t{3}, fr);
    const auto in_tail = al_nth(int64_t{5}, fr);
    const auto want_mv = al_nth(int64_t{6}, fr);
    const auto hdr_b = al_nth(int64_t{7}, fr);
    const auto rinfo = al_nth(int64_t{1}, vres);
    const auto ht = al_nth(int64_t{2}, vres);
    const auto hf = al_nth(int64_t{3}, vres);
    const auto tenv = al_nth(int64_t{4}, vres);
    const auto fenv = al_nth(int64_t{5}, vres);
    if (al_truthy(ht)) {
      const auto st1 = xa_air_l_open_blk_mut(body_b, nullptr, nullptr, st);
      const auto ar = xa_air_l_apply_refine(body_b, rinfo, tenv, st1);
      return xa_air_l_eval_seq(
        body,
        al_head(ar),
        nullptr,
        int64_t{1},
        al_cons(al_list(al_sym("while-after-body"), hdr_b, exit_b, hf, in_tail, want_mv, fenv, rinfo), rem),
        al_tail(ar)
      );
    } else if (al_truthy(hf)) {
      const auto st1 = xa_air_l_open_blk_mut(exit_b, nullptr, nullptr, st);
      const auto ar = xa_air_l_apply_refine(exit_b, rinfo, fenv, st1);
      const auto nr = xa_air_l_emit_nil(al_tail(ar));
      return xa_air_l_return(al_list(al_sym("ok"), al_head(nr)), in_tail, want_mv, rem, al_tail(nr));
    } else {
      return xa_air_l_cont(al_list(al_sym("term")), rem, st);
    }
  }
}

/// Close the loop back edge unless the body terminated, then open any reachable exit.
// local
[[nodiscard]] AlVal xa_air_l_cont_while_after_body(auto vres, auto fr, auto rem, auto st) {
  const auto hdr_b = al_nth(int64_t{1}, fr);
  const auto exit_b = al_nth(int64_t{2}, fr);
  const auto hf = al_nth(int64_t{3}, fr);
  const auto in_tail = al_nth(int64_t{4}, fr);
  const auto want_mv = al_nth(int64_t{5}, fr);
  const auto st1 = al_if(al_eq(al_head(vres), al_sym("term")), [&]() { return st; }, [&]() { return xa_air_l_close_blk(xa_air_l_jump_term(hdr_b, nullptr, st), st); });
  if (al_is_null(hf)) {
    return xa_air_l_cont(al_list(al_sym("term")), rem, st1);
  } else {
    const auto st2 = xa_air_l_open_blk_mut(exit_b, nullptr, nullptr, st1);
    const auto nr = xa_air_l_emit_nil(st2);
    return xa_air_l_return(al_list(al_sym("ok"), al_head(nr)), in_tail, want_mv, rem, al_tail(nr));
  }
}

/// Test a value for truthiness and refine its kind on the true edge when justified.
// local
[[nodiscard]] AlVal xa_air_l_cont_cond_val(auto vres, auto fr, auto rem, auto st) {
  const auto tv = al_nth(int64_t{1}, vres);
  const auto tb = al_nth(int64_t{1}, fr);
  const auto fb = al_nth(int64_t{2}, fr);
  const auto env = al_nth(int64_t{3}, fr);
  const auto rsym = al_if((xa_list_len(fr) > int64_t{4}), [&]() { return al_nth(int64_t{4}, fr); }, [&]() { return nullptr; });
  const auto okind = al_if((xa_list_len(fr) > int64_t{5}), [&]() { return al_nth(int64_t{5}, fr); }, [&]() { return nullptr; });
  const auto rc = xa_air_l_emit1(
    "c",
    "b1",
    "h.null?",
    al_list(al_list(al_sym("var"), tv)),
    xa_air_opt_kb_sp_narrow(tv, tb, fb, st)
  );
  const auto st1 = xa_air_l_close_blk(xa_air_l_br_term(al_head(rc), fb, tb, al_tail(rc)), al_tail(rc));
  const auto rinfo = al_if(((!al_is_null(rsym)) && (!al_is_null(okind))), [&]() { return al_list(tb, rsym, tv, okind); }, [&]() { return nullptr; });
  return xa_air_l_cont(al_list(al_sym("cond-done"), rinfo, true, true, env, env), rem, st1);
}

/// Branch on nil and refine the non-nil value on the false edge when justified.
// local
[[nodiscard]] AlVal xa_air_l_cont_cond_null(auto vres, auto fr, auto rem, auto st) {
  const auto tv = al_nth(int64_t{1}, vres);
  const auto tb = al_nth(int64_t{1}, fr);
  const auto fb = al_nth(int64_t{2}, fr);
  const auto env = al_nth(int64_t{3}, fr);
  const auto rsym = al_if((xa_list_len(fr) > int64_t{4}), [&]() { return al_nth(int64_t{4}, fr); }, [&]() { return nullptr; });
  const auto okind = al_if((xa_list_len(fr) > int64_t{5}), [&]() { return al_nth(int64_t{5}, fr); }, [&]() { return nullptr; });
  const auto rc = xa_air_l_emit1(
    "c",
    "b1",
    "h.null?",
    al_list(al_list(al_sym("var"), tv)),
    xa_air_opt_kb_sp_narrow(tv, fb, tb, st)
  );
  const auto st1 = xa_air_l_close_blk(xa_air_l_br_term(al_head(rc), tb, fb, al_tail(rc)), al_tail(rc));
  const auto rinfo = al_if(((!al_is_null(rsym)) && (!al_is_null(okind))), [&]() { return al_list(fb, rsym, tv, okind); }, [&]() { return nullptr; });
  return xa_air_l_cont(al_list(al_sym("cond-done"), rinfo, true, true, env, env), rem, st1);
}

/// Branch on a verified vector header subtag and propagate the kind on the true edge.
// local
[[nodiscard]] AlVal xa_air_l_cont_cond_plain_vec_p(auto vres, auto fr, auto rem, auto st) {
  const auto ref_sym = al_nth(int64_t{1}, fr);
  const auto tb = al_nth(int64_t{2}, fr);
  const auto fb = al_nth(int64_t{3}, fr);
  const auto env = al_nth(int64_t{4}, fr);
  const auto va = al_nth(int64_t{1}, vres);
  const auto kr = xa_air_l_emit1(
    "pvk",
    "b1",
    "h.is",
    al_list(al_list(al_sym("imm-kind"), "vec"), al_list(al_sym("var"), va)),
    st
  );
  const auto bh = xa_air_l_fresh_blk("pvh_", al_tail(kr));
  const auto st1 = xa_air_l_close_blk(
    xa_air_l_br_term(al_head(kr), al_head(bh), fb, al_tail(bh)),
    al_tail(bh)
  );
  const auto st2 = xa_air_l_open_blk_mut(al_head(bh), nullptr, nullptr, st1);
  const auto vvr = xa_air_l_emit1(
    "pvv",
    "val",
    "h.refine",
    al_list(al_list(al_sym("var"), va), al_list(al_sym("imm-fact"), al_list("kind", "vec"))),
    st2
  );
  const auto hdr = xa_air_l_emit1(
    "pvhd",
    "i64",
    "l.load",
    al_list(
      al_list(al_sym("imm-type"), "i64"),
      al_list(al_sym("var"), al_head(vvr)),
      al_list(al_sym("imm-i"), int64_t{-5})
    ),
    al_tail(vvr)
  );
  const auto subr = xa_air_l_emit1(
    "pvsb",
    "i64",
    "l.and",
    al_list(al_list(al_sym("var"), al_head(hdr)), al_list(al_sym("imm-i"), int64_t{248})),
    al_tail(hdr)
  );
  const auto i104 = xa_air_l_emit1(
    "pv104",
    "b1",
    "l.eq",
    al_list(al_list(al_sym("var"), al_head(subr)), al_list(al_sym("imm-i"), int64_t{104})),
    al_tail(subr)
  );
  const auto st3 = xa_air_l_close_blk(
    xa_air_l_br_term(al_head(i104), tb, fb, al_tail(i104)),
    al_tail(i104)
  );
  const auto rinfo = al_if(al_is_null(ref_sym), [&]() { return nullptr; }, [&]() { return al_list(tb, ref_sym, va, "vec"); });
  return xa_air_l_cont(al_list(al_sym("cond-done"), rinfo, true, true, env, env), rem, st3);
}

/// Branch on the raw struct kind, size, and tag before publishing its true-edge refinement.
// local
[[nodiscard]] AlVal xa_air_l_cont_cond_raw_struct_p(auto vres, auto fr, auto rem, auto st) {
  const auto sub = al_nth(int64_t{1}, fr);
  const auto nf = al_nth(int64_t{2}, fr);
  const auto tag_sym = al_nth(int64_t{3}, fr);
  const auto ref_sym = al_nth(int64_t{4}, fr);
  const auto tb = al_nth(int64_t{5}, fr);
  const auto fb = al_nth(int64_t{6}, fr);
  const auto env = al_nth(int64_t{7}, fr);
  const auto va = al_nth(int64_t{1}, vres);
  const auto kind_str = ((sub == int64_t{120}) ? "raw-f64-struct" : "raw-i64-struct");
  const auto kr = xa_air_l_emit1(
    "rk",
    "b1",
    "h.is",
    al_list(al_list(al_sym("imm-kind"), kind_str), al_list(al_sym("var"), va)),
    st
  );
  const auto bl = xa_air_l_fresh_blk("rsl_", al_tail(kr));
  const auto bt = xa_air_l_fresh_blk("rst_", al_tail(bl));
  const auto st1 = xa_air_l_close_blk(
    xa_air_l_br_term(al_head(kr), al_head(bl), fb, al_tail(bt)),
    al_tail(bt)
  );
  const auto st2 = xa_air_l_open_blk_mut(al_head(bl), nullptr, nullptr, st1);
  const auto vvr = xa_air_l_emit1(
    "rsv",
    "val",
    "h.refine",
    al_list(
      al_list(al_sym("var"), va),
      al_list(al_sym("imm-fact"), al_list("kind", kind_str))
    ),
    st2
  );
  const auto sv = al_head(vvr);
  const auto hdr = xa_air_l_emit1(
    "rhd",
    "i64",
    "l.load",
    al_list(
      al_list(al_sym("imm-type"), "i64"),
      al_list(al_sym("var"), sv),
      al_list(al_sym("imm-i"), int64_t{-5})
    ),
    al_tail(vvr)
  );
  const auto szr = xa_air_l_emit1(
    "rsz",
    "i64",
    "l.shr",
    al_list(al_list(al_sym("var"), al_head(hdr)), al_list(al_sym("imm-i"), int64_t{8})),
    al_tail(hdr)
  );
  const auto lck = xa_air_l_emit1(
    "rlk",
    "b1",
    "l.eq",
    al_list(
      al_list(al_sym("var"), al_head(szr)),
      al_list(al_sym("imm-i"), al_fx_mul(int64_t{8}, al_fx_add(nf, int64_t{2})))
    ),
    al_tail(szr)
  );
  const auto st3 = xa_air_l_close_blk(
    xa_air_l_br_term(al_head(lck), al_head(bt), fb, al_tail(lck)),
    al_tail(lck)
  );
  const auto st4 = xa_air_l_open_blk_mut(al_head(bt), nullptr, nullptr, st3);
  const auto t0r = xa_air_l_emit1(
    "rt0_",
    "val",
    "l.load",
    al_list(
      al_list(al_sym("imm-type"), "val"),
      al_list(al_sym("var"), sv),
      al_list(al_sym("imm-i"), int64_t{3})
    ),
    st4
  );
  const auto tgr = xa_air_l_quote_eval(tag_sym, al_tail(t0r));
  const auto tck = xa_air_l_emit1(
    "rtk",
    "b1",
    "h.eq",
    al_list(al_list(al_sym("var"), al_head(t0r)), al_list(al_sym("var"), al_head(tgr))),
    al_tail(tgr)
  );
  const auto st5 = xa_air_l_close_blk(xa_air_l_br_term(al_head(tck), tb, fb, al_tail(tck)), al_tail(tck));
  const auto rinfo = al_if(al_is_null(ref_sym), [&]() { return nullptr; }, [&]() { return al_list(tb, ref_sym, va, kind_str); });
  return xa_air_l_cont(al_list(al_sym("cond-done"), rinfo, true, true, env, env), rem, st5);
}

/// Evaluate the right operand of a condition comparison with the left result saved in its frame.
// local
[[nodiscard]] AlVal xa_air_l_cont_cond_cmp_l(auto vres, auto fr, auto rem, auto st) {
  const auto cop = al_nth(int64_t{1}, fr);
  const auto e2 = al_nth(int64_t{2}, fr);
  const auto env = al_nth(int64_t{3}, fr);
  const auto tb = al_nth(int64_t{4}, fr);
  const auto fb = al_nth(int64_t{5}, fr);
  return xa_air_l_eval(
    e2,
    env,
    nullptr,
    int64_t{1},
    al_cons(al_list(al_sym("cond-cmp-r"), cop, al_nth(int64_t{1}, vres), tb, fb, env), rem),
    st
  );
}

/// Emit the comparison and close its conditional branch once both operands are available.
// local
[[nodiscard]] AlVal xa_air_l_cont_cond_cmp_r(auto vres, auto fr, auto rem, auto st) {
  const auto cop = al_nth(int64_t{1}, fr);
  const auto v1 = al_nth(int64_t{2}, fr);
  const auto v2 = al_nth(int64_t{1}, vres);
  const auto tb = al_nth(int64_t{3}, fr);
  const auto fb = al_nth(int64_t{4}, fr);
  const auto env = al_nth(int64_t{5}, fr);
  const auto rc = xa_air_l_emit1(
    "c",
    "b1",
    cop,
    al_list(al_list(al_sym("var"), v1), al_list(al_sym("var"), v2)),
    st
  );
  const auto st1 = xa_air_l_close_blk(xa_air_l_br_term(al_head(rc), tb, fb, al_tail(rc)), al_tail(rc));
  return xa_air_l_cont(al_list(al_sym("cond-done"), nullptr, true, true, env, env), rem, st1);
}

/// Emit a kind-test branch and propagate its true-edge refinement.
// local
[[nodiscard]] AlVal xa_air_l_cont_cond_is(auto vres, auto fr, auto rem, auto st) {
  const auto pk = al_nth(int64_t{1}, fr);
  const auto ref_sym = al_nth(int64_t{2}, fr);
  const auto tb = al_nth(int64_t{3}, fr);
  const auto fb = al_nth(int64_t{4}, fr);
  const auto env = al_nth(int64_t{5}, fr);
  const auto va = al_nth(int64_t{1}, vres);
  const auto rc = xa_air_l_emit1(
    "c",
    "b1",
    "h.is",
    al_list(al_list(al_sym("imm-kind"), pk), al_list(al_sym("var"), va)),
    st
  );
  const auto st1 = xa_air_l_close_blk(xa_air_l_br_term(al_head(rc), tb, fb, al_tail(rc)), al_tail(rc));
  const auto rinfo = al_if(al_is_null(ref_sym), [&]() { return nullptr; }, [&]() { return al_list(tb, ref_sym, va, pk); });
  return xa_air_l_cont(al_list(al_sym("cond-done"), rinfo, true, true, env, env), rem, st1);
}

/// Lower the next test on the true edge while retaining previously reachable false edges.
// local
[[nodiscard]] AlVal xa_air_l_cont_cond_and_next(auto vres, auto fr, auto rem, auto st) {
  if (al_eq(al_head(vres), al_sym("term"))) {
    return xa_air_l_cont(vres, rem, st);
  } else if (al_is_null(al_nth(int64_t{2}, vres))) {
    return xa_air_l_cont(
      al_list(
        al_sym("cond-done"),
        nullptr,
        nullptr,
        al_nth(int64_t{3}, vres),
        al_nth(int64_t{3}, fr),
        al_nth(int64_t{3}, fr)
      ),
      rem,
      st
    );
  } else {
    const auto nxt = al_nth(int64_t{1}, fr);
    const auto args = al_nth(int64_t{2}, fr);
    const auto env = al_nth(int64_t{3}, fr);
    const auto tb = al_nth(int64_t{4}, fr);
    const auto fb = al_nth(int64_t{5}, fr);
    const auto at = al_nth(int64_t{6}, fr);
    const auto af = al_nth(int64_t{7}, fr);
    const auto rinfo = al_nth(int64_t{1}, vres);
    const auto had_f = al_nth(int64_t{3}, vres);
    const auto st1 = xa_air_l_open_blk_mut(nxt, nullptr, nullptr, st);
    const auto ar = xa_air_l_apply_refine(nxt, rinfo, al_nth(int64_t{4}, vres), st1);
    const auto env1 = al_head(ar);
    const auto st2 = al_tail(ar);
    if (al_is_null(al_tail(args))) {
      return xa_air_l_eval_cond(
        al_head(args),
        env1,
        tb,
        fb,
        at,
        nullptr,
        al_cons(al_list(al_sym("cond-join-hf"), had_f, env), rem),
        st2
      );
    } else {
      const auto br = xa_air_l_fresh_blk("and_", st2);
      const auto nxt2 = al_head(br);
      return xa_air_l_eval_cond(
        al_head(args),
        env1,
        nxt2,
        fb,
        true,
        nullptr,
        al_cons(al_list(al_sym("cond-and-next"), nxt2, al_tail(args), env1, tb, fb, at, af), al_cons(al_list(al_sym("cond-join-hf"), had_f, env), rem)),
        al_tail(br)
      );
    }
  }
}

/// Lower the next test on the false edge while retaining previously reachable true edges.
// local
[[nodiscard]] AlVal xa_air_l_cont_cond_or_next(auto vres, auto fr, auto rem, auto st) {
  if (al_eq(al_head(vres), al_sym("term"))) {
    return xa_air_l_cont(vres, rem, st);
  } else if (al_is_null(al_nth(int64_t{3}, vres))) {
    return xa_air_l_cont(
      al_list(
        al_sym("cond-done"),
        nullptr,
        al_nth(int64_t{2}, vres),
        nullptr,
        al_nth(int64_t{3}, fr),
        al_nth(int64_t{3}, fr)
      ),
      rem,
      st
    );
  } else {
    const auto nxt = al_nth(int64_t{1}, fr);
    const auto args = al_nth(int64_t{2}, fr);
    const auto env = al_nth(int64_t{3}, fr);
    const auto tb = al_nth(int64_t{4}, fr);
    const auto fb = al_nth(int64_t{5}, fr);
    const auto at = al_nth(int64_t{6}, fr);
    const auto af = al_nth(int64_t{7}, fr);
    const auto rinfo = al_nth(int64_t{1}, vres);
    const auto had_t = al_nth(int64_t{2}, vres);
    const auto st1 = xa_air_l_open_blk_mut(nxt, nullptr, nullptr, st);
    const auto ar = xa_air_l_apply_refine(nxt, rinfo, al_nth(int64_t{5}, vres), st1);
    const auto env1 = al_head(ar);
    const auto st2 = al_tail(ar);
    if (al_is_null(al_tail(args))) {
      return xa_air_l_eval_cond(
        al_head(args),
        env1,
        tb,
        fb,
        nullptr,
        af,
        al_cons(al_list(al_sym("cond-join-ht"), had_t, env), rem),
        st2
      );
    } else {
      const auto br = xa_air_l_fresh_blk("or_", st2);
      const auto nxt2 = al_head(br);
      return xa_air_l_eval_cond(
        al_head(args),
        env1,
        tb,
        nxt2,
        nullptr,
        true,
        al_cons(al_list(al_sym("cond-or-next"), nxt2, al_tail(args), env1, tb, fb, at, af), al_cons(al_list(al_sym("cond-join-ht"), had_t, env), rem)),
        al_tail(br)
      );
    }
  }
}

/// Merge the false-edge reachability from the preceding test, discarding branch-local bindings.
// local
[[nodiscard]] AlVal xa_air_l_cont_cond_join_hf(auto vres, auto fr, auto rem, auto st) {
  const auto had_f = al_nth(int64_t{1}, fr);
  const auto orig_env = al_nth(int64_t{2}, fr);
  if (al_eq(al_head(vres), al_sym("term"))) {
    if (al_truthy(had_f)) {
      return xa_air_l_cont(
        al_list(al_sym("cond-done"), nullptr, nullptr, true, orig_env, orig_env),
        rem,
        st
      );
    } else {
      return xa_air_l_cont(vres, rem, st);
    }
  } else {
    return xa_air_l_cont(
      al_list(
        al_sym("cond-done"),
        al_nth(int64_t{1}, vres),
        al_nth(int64_t{2}, vres),
        al_or(had_f, [&]() -> AlVal { return al_nth(int64_t{3}, vres); }),
        al_nth(int64_t{4}, vres),
        orig_env
      ),
      rem,
      st
    );
  }
}

/// Merge the true-edge reachability from the preceding test, discarding branch-local bindings.
// local
[[nodiscard]] AlVal xa_air_l_cont_cond_join_ht(auto vres, auto fr, auto rem, auto st) {
  const auto had_t = al_nth(int64_t{1}, fr);
  const auto orig_env = al_nth(int64_t{2}, fr);
  if (al_eq(al_head(vres), al_sym("term"))) {
    if (al_truthy(had_t)) {
      return xa_air_l_cont(
        al_list(al_sym("cond-done"), nullptr, true, nullptr, orig_env, orig_env),
        rem,
        st
      );
    } else {
      return xa_air_l_cont(vres, rem, st);
    }
  } else {
    return xa_air_l_cont(
      al_list(
        al_sym("cond-done"),
        al_nth(int64_t{1}, vres),
        al_or(had_t, [&]() -> AlVal { return al_nth(int64_t{2}, vres); }),
        al_nth(int64_t{3}, vres),
        orig_env,
        al_nth(int64_t{5}, vres)
      ),
      rem,
      st
    );
  }
}

/// Collect parallel initializers before evaluating a binding body in condition position.
// local
[[nodiscard]] AlVal xa_air_l_cont_cond_let_rhs(auto vres, auto fr, auto rem, auto st) {
  const auto todo = al_nth(int64_t{2}, fr);
  const auto done = al_cons(al_cons(al_nth(int64_t{1}, fr), al_nth(int64_t{1}, vres)), al_nth(int64_t{3}, fr));
  const auto env = al_nth(int64_t{5}, fr);
  if (al_is_null(todo)) {
    const auto br = xa_air_l_bind_parallel_env_st(al_reverse(done), env, st);
    return xa_air_l_eval_cond_body(
      al_nth(int64_t{4}, fr),
      al_head(br),
      al_nth(int64_t{6}, fr),
      al_nth(int64_t{7}, fr),
      al_nth(int64_t{8}, fr),
      al_nth(int64_t{9}, fr),
      env,
      rem,
      al_tail(br)
    );
  } else {
    const auto bn = xa_air_l_let_bind_name(al_head(todo));
    return xa_air_l_eval(
      al_nth(int64_t{1}, bn),
      env,
      nullptr,
      int64_t{1},
      al_cons(al_list(
        al_sym("cond-let-rhs"),
        al_head(bn),
        al_tail(todo),
        done,
        al_nth(int64_t{4}, fr),
        env,
        al_nth(int64_t{6}, fr),
        al_nth(int64_t{7}, fr),
        al_nth(int64_t{8}, fr),
        al_nth(int64_t{9}, fr)
      ), rem),
      st
    );
  }
}

/// Extend the condition environment before the next sequential initializer or body test.
// local
[[nodiscard]] AlVal xa_air_l_cont_cond_letstar_rhs(auto vres, auto fr, auto rem, auto st) {
  const auto todo = al_nth(int64_t{2}, fr);
  const auto br = xa_air_l_bind_lex(
    al_nth(int64_t{1}, fr),
    al_nth(int64_t{1}, vres),
    al_nth(int64_t{4}, fr),
    st
  );
  const auto nenv = al_head(br);
  const auto st1 = al_tail(br);
  if (al_is_null(todo)) {
    return xa_air_l_eval_cond_body(
      al_nth(int64_t{3}, fr),
      nenv,
      al_nth(int64_t{5}, fr),
      al_nth(int64_t{6}, fr),
      al_nth(int64_t{7}, fr),
      al_nth(int64_t{8}, fr),
      al_nth(int64_t{9}, fr),
      rem,
      st1
    );
  } else {
    const auto bn = xa_air_l_let_bind_name(al_head(todo));
    return xa_air_l_eval(
      al_nth(int64_t{1}, bn),
      nenv,
      nullptr,
      int64_t{1},
      al_cons(al_list(
        al_sym("cond-letstar-rhs"),
        al_head(bn),
        al_tail(todo),
        al_nth(int64_t{3}, fr),
        nenv,
        al_nth(int64_t{5}, fr),
        al_nth(int64_t{6}, fr),
        al_nth(int64_t{7}, fr),
        al_nth(int64_t{8}, fr),
        al_nth(int64_t{9}, fr)
      ), rem),
      st1
    );
  }
}

/// Enter the reachable if arms with their condition-edge refinements.
// local
[[nodiscard]] AlVal xa_air_l_cont_if_after_test(auto vres, auto fr, auto rem, auto st) {
  if (al_eq(al_head(vres), al_sym("term"))) {
    return xa_air_l_cont(vres, rem, st);
  } else {
    const auto thn_b = al_nth(int64_t{1}, fr);
    const auto els_b = al_nth(int64_t{2}, fr);
    const auto thn = al_nth(int64_t{3}, fr);
    const auto els = al_nth(int64_t{4}, fr);
    const auto in_tail = al_nth(int64_t{6}, fr);
    const auto want_mv = al_nth(int64_t{7}, fr);
    const auto rinfo = al_nth(int64_t{1}, vres);
    const auto ht = al_nth(int64_t{2}, vres);
    const auto hf = al_nth(int64_t{3}, vres);
    const auto tenv = al_nth(int64_t{4}, vres);
    const auto fenv = al_nth(int64_t{5}, vres);
    if (al_truthy(ht) && al_truthy(hf)) {
      const auto st1 = xa_air_l_open_blk_mut(thn_b, nullptr, nullptr, st);
      const auto ar0 = xa_air_l_apply_refine(thn_b, rinfo, tenv, st1);
      const auto ar = xa_vlin_sv_apply_if_guard(
        xa_air_l_nth_or_nil(fr, int64_t{8}),
        al_head(ar0),
        al_tail(ar0)
      );
      return xa_air_l_eval(
        thn,
        al_head(ar),
        in_tail,
        want_mv,
        al_cons(al_list(al_sym("if-after-then"), els_b, els, fenv, rinfo, in_tail, want_mv), rem),
        al_tail(ar)
      );
    } else if (al_truthy(ht)) {
      const auto st1 = xa_air_l_open_blk_mut(thn_b, nullptr, nullptr, st);
      const auto ar0 = xa_air_l_apply_refine(thn_b, rinfo, tenv, st1);
      const auto ar = xa_vlin_sv_apply_if_guard(
        xa_air_l_nth_or_nil(fr, int64_t{8}),
        al_head(ar0),
        al_tail(ar0)
      );
      return xa_air_l_eval(thn, al_head(ar), in_tail, want_mv, rem, al_tail(ar));
    } else if (al_truthy(hf)) {
      const auto st1 = xa_air_l_open_blk_mut(els_b, nullptr, nullptr, st);
      const auto ar = xa_air_l_apply_refine(els_b, rinfo, fenv, st1);
      return xa_air_l_eval(els, al_head(ar), in_tail, want_mv, rem, al_tail(ar));
    } else {
      return xa_air_l_cont(al_list(al_sym("term")), rem, st);
    }
  }
}

/// Save the then result if it needs a join, and lower the else arm.
// local
[[nodiscard]] AlVal xa_air_l_cont_if_after_then(auto vres, auto fr, auto rem, auto st) {
  const auto els_b = al_nth(int64_t{1}, fr);
  const auto els = al_nth(int64_t{2}, fr);
  const auto env = al_nth(int64_t{3}, fr);
  const auto rinfo = al_nth(int64_t{4}, fr);
  const auto in_tail = al_nth(int64_t{5}, fr);
  const auto want_mv = al_nth(int64_t{6}, fr);
  if (al_truthy(in_tail) || al_eq(al_head(vres), al_sym("term"))) {
    const auto st1 = xa_air_l_open_blk_mut(els_b, nullptr, nullptr, st);
    const auto ar = xa_air_l_apply_refine(els_b, rinfo, env, st1);
    return xa_air_l_eval(
      els,
      al_head(ar),
      in_tail,
      want_mv,
      al_cons(al_list(al_sym("if-after-else"), nullptr, nullptr, want_mv), rem),
      al_tail(ar)
    );
  } else {
    const auto brj = xa_air_l_fresh_blk("ifj_", st);
    const auto jblk = al_head(brj);
    const auto pr = xa_air_l_res_to_vars(vres, want_mv, al_tail(brj));
    const auto tvs = al_head(pr);
    const auto st1 = xa_air_l_close_blk(
      xa_air_l_jump_result(jblk, tvs, vres, want_mv, al_tail(pr)),
      al_tail(pr)
    );
    const auto st2 = xa_air_l_open_blk_mut(els_b, nullptr, nullptr, st1);
    const auto ar = xa_air_l_apply_refine(els_b, rinfo, env, st2);
    return xa_air_l_eval(
      els,
      al_head(ar),
      nullptr,
      want_mv,
      al_cons(al_list(al_sym("if-after-else"), jblk, true, want_mv), rem),
      al_tail(ar)
    );
  }
}

/// Return the standalone else result or open the join for the reachable if results.
// local
[[nodiscard]] AlVal xa_air_l_cont_if_after_else(auto vres, auto fr, auto rem, auto st) {
  const auto jblk = al_nth(int64_t{1}, fr);
  const auto thn_joined = al_nth(int64_t{2}, fr);
  const auto want_mv = al_nth(int64_t{3}, fr);
  if (al_is_null(thn_joined)) {
    return xa_air_l_cont(vres, rem, st);
  } else if (al_eq(al_head(vres), al_sym("term"))) {
    return xa_air_l_open_join_return(jblk, want_mv, nullptr, rem, st);
  } else {
    const auto pr = xa_air_l_res_to_vars(vres, want_mv, st);
    const auto evs = al_head(pr);
    const auto st1 = xa_air_l_close_blk(
      xa_air_l_jump_result(jblk, evs, vres, want_mv, al_tail(pr)),
      al_tail(pr)
    );
    return xa_air_l_open_join_return(jblk, want_mv, nullptr, rem, st1);
  }
}

/// Lower a reachable cond body or proceed to the next clause using the false-edge refinement.
// local
[[nodiscard]] AlVal xa_air_l_cont_cond_after_test(auto vres, auto fr, auto rem, auto st) {
  if (al_eq(al_head(vres), al_sym("term"))) {
    const auto in_tail = al_nth(int64_t{6}, fr);
    const auto want_mv = al_nth(int64_t{7}, fr);
    const auto jblk = al_nth(int64_t{8}, fr);
    const auto jcnt = al_nth(int64_t{9}, fr);
    if (al_is_null(in_tail) && (jcnt > int64_t{0})) {
      return xa_air_l_open_join_return(jblk, want_mv, nullptr, rem, st);
    } else {
      return xa_air_l_cont(vres, rem, st);
    }
  } else {
    const auto thn_b = al_nth(int64_t{1}, fr);
    const auto els_b = al_nth(int64_t{2}, fr);
    const auto body = al_nth(int64_t{3}, fr);
    const auto remcls = al_nth(int64_t{4}, fr);
    const auto in_tail = al_nth(int64_t{6}, fr);
    const auto want_mv = al_nth(int64_t{7}, fr);
    const auto jblk = al_nth(int64_t{8}, fr);
    const auto jcnt = al_nth(int64_t{9}, fr);
    const auto rinfo = al_nth(int64_t{1}, vres);
    const auto ht = al_nth(int64_t{2}, vres);
    const auto hf = al_nth(int64_t{3}, vres);
    const auto tenv = al_nth(int64_t{4}, vres);
    const auto fenv = al_nth(int64_t{5}, vres);
    if (al_truthy(ht) && al_truthy(hf)) {
      const auto st1 = xa_air_l_open_blk_mut(thn_b, nullptr, nullptr, st);
      const auto ar = xa_air_l_apply_refine(thn_b, rinfo, tenv, st1);
      return xa_air_l_eval_seq(
        body,
        al_head(ar),
        in_tail,
        want_mv,
        al_cons(al_list(
          al_sym("cond-after-body"),
          els_b,
          remcls,
          fenv,
          rinfo,
          in_tail,
          want_mv,
          jblk,
          jcnt
        ), rem),
        al_tail(ar)
      );
    } else if (al_truthy(ht)) {
      const auto st1 = xa_air_l_open_blk_mut(thn_b, nullptr, nullptr, st);
      const auto ar = xa_air_l_apply_refine(thn_b, rinfo, tenv, st1);
      return xa_air_l_eval_seq(
        body,
        al_head(ar),
        in_tail,
        want_mv,
        al_cons(al_list(al_sym("cond-def-end"), in_tail, want_mv, jblk, jcnt), rem),
        al_tail(ar)
      );
    } else if (al_truthy(hf)) {
      const auto st1 = xa_air_l_open_blk_mut(els_b, nullptr, nullptr, st);
      const auto ar = xa_air_l_apply_refine(els_b, rinfo, fenv, st1);
      return xa_air_l_step_cond_clause(
        remcls,
        al_head(ar),
        in_tail,
        want_mv,
        jblk,
        jcnt,
        rem,
        al_tail(ar)
      );
    } else {
      return xa_air_l_cont(al_list(al_sym("term")), rem, st);
    }
  }
}

/// Send a non-tail clause result to the join, then lower the remaining cond clauses.
// local
[[nodiscard]] AlVal xa_air_l_cont_cond_after_body(auto vres, auto fr, auto rem, auto st) {
  const auto els_b = al_nth(int64_t{1}, fr);
  const auto remcls = al_nth(int64_t{2}, fr);
  const auto env = al_nth(int64_t{3}, fr);
  const auto rinfo = al_nth(int64_t{4}, fr);
  const auto in_tail = al_nth(int64_t{5}, fr);
  const auto want_mv = al_nth(int64_t{6}, fr);
  const auto jblk = al_nth(int64_t{7}, fr);
  const auto jcnt = al_nth(int64_t{8}, fr);
  if (al_truthy(in_tail) || al_eq(al_head(vres), al_sym("term"))) {
    const auto st1 = xa_air_l_open_blk_mut(els_b, nullptr, nullptr, st);
    const auto ar = xa_air_l_apply_refine(els_b, rinfo, env, st1);
    return xa_air_l_step_cond_clause(
      remcls,
      al_head(ar),
      in_tail,
      want_mv,
      jblk,
      jcnt,
      rem,
      al_tail(ar)
    );
  } else {
    const auto pr = xa_air_l_res_to_vars(vres, want_mv, st);
    const auto st1 = xa_air_l_close_blk(
      xa_air_l_jump_result(jblk, al_head(pr), vres, want_mv, al_tail(pr)),
      al_tail(pr)
    );
    const auto st2 = xa_air_l_open_blk_mut(els_b, nullptr, nullptr, st1);
    const auto ar = xa_air_l_apply_refine(els_b, rinfo, env, st2);
    return xa_air_l_step_cond_clause(
      remcls,
      al_head(ar),
      nullptr,
      want_mv,
      jblk,
      al_fx_add(jcnt, int64_t{1}),
      rem,
      al_tail(ar)
    );
  }
}

/// Return a successful single-test clause value or continue with the remaining clauses.
// local
[[nodiscard]] AlVal xa_air_l_cont_cond_1test(auto vres, auto fr, auto rem, auto st) {
  const auto remcls = al_nth(int64_t{1}, fr);
  const auto env = al_nth(int64_t{2}, fr);
  const auto in_tail = al_nth(int64_t{3}, fr);
  const auto want_mv = al_nth(int64_t{4}, fr);
  const auto jblk = al_nth(int64_t{5}, fr);
  const auto jcnt = al_nth(int64_t{6}, fr);
  if (al_eq(al_head(vres), al_sym("term"))) {
    if (al_is_null(in_tail) && (jcnt > int64_t{0})) {
      return xa_air_l_open_join_return(jblk, want_mv, nullptr, rem, st);
    } else {
      return xa_air_l_cont(vres, rem, st);
    }
  } else {
    const auto tv = al_nth(int64_t{1}, vres);
    const auto brh = xa_air_l_fresh_blk("ch1_", st);
    const auto hblk = al_head(brh);
    const auto brn = xa_air_l_fresh_blk("cn1_", al_tail(brh));
    const auto nblk = al_head(brn);
    const auto rc = xa_air_l_emit1("c", "b1", "h.null?", al_list(al_list(al_sym("var"), tv)), al_tail(brn));
    const auto st1 = xa_air_l_close_blk(xa_air_l_br_term(al_head(rc), nblk, hblk, al_tail(rc)), al_tail(rc));
    const auto st2 = xa_air_l_open_blk_mut(hblk, nullptr, nullptr, st1);
    if (al_truthy(in_tail)) {
      [[maybe_unused]] const auto _x_th_1 = st2;
      [[maybe_unused]] const auto _x_th_2 = xa_air_l_finish_val(al_list(al_sym("ok"), tv), true, want_mv, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_tail(_x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_air_l_open_blk_mut(nblk, nullptr, nullptr, _x_th_3);
      return xa_air_l_step_cond_clause(remcls, env, true, want_mv, jblk, jcnt, rem, _x_th_4);
    } else {
      const auto pr = xa_air_l_res_to_vars(al_list(al_sym("ok"), tv), want_mv, st2);
      [[maybe_unused]] const auto _x_th_1 = xa_air_l_close_blk(
        xa_air_l_jump_result(jblk, al_head(pr), al_list(al_sym("ok"), tv), want_mv, al_tail(pr)),
        al_tail(pr)
      );
      [[maybe_unused]] const auto _x_th_2 = xa_air_l_open_blk_mut(nblk, nullptr, nullptr, _x_th_1);
      return xa_air_l_step_cond_clause(
        remcls,
        env,
        nullptr,
        want_mv,
        jblk,
        al_fx_add(jcnt, int64_t{1}),
        rem,
        _x_th_2
      );
    }
  }
}

/// Finish the last cond or case arm, opening the result join only when earlier arms reach it.
// local
[[nodiscard]] AlVal xa_air_l_cont_arm_end(auto tag, auto vres, auto fr, auto rem, auto st) {
  const auto in_tail = al_if(al_eq(tag, al_sym("cond-arm-end")), [&]() { return al_nth(int64_t{3}, fr); }, [&]() { return al_nth(int64_t{1}, fr); });
  const auto want_mv = al_if(al_eq(tag, al_sym("cond-arm-end")), [&]() { return al_nth(int64_t{4}, fr); }, [&]() { return al_nth(int64_t{2}, fr); });
  const auto jblk = al_if(al_eq(tag, al_sym("cond-arm-end")), [&]() { return al_nth(int64_t{5}, fr); }, [&]() { return al_nth(int64_t{3}, fr); });
  const auto jcnt = al_if(al_eq(tag, al_sym("cond-arm-end")), [&]() { return al_nth(int64_t{6}, fr); }, [&]() { return al_nth(int64_t{4}, fr); });
  const auto res = al_if(al_eq(tag, al_sym("cond-arm-end")), [&]() { return al_nth(int64_t{1}, fr); }, [&]() { return vres; });
  if (al_eq(al_head(res), al_sym("term"))) {
    if (jcnt == int64_t{0}) {
      return xa_air_l_cont(res, rem, st);
    } else {
      return xa_air_l_open_join_return(jblk, want_mv, in_tail, rem, st);
    }
  } else if (jcnt == int64_t{0}) {
    return xa_air_l_return(res, in_tail, want_mv, rem, st);
  } else {
    const auto pr = xa_air_l_res_to_vars(res, want_mv, st);
    const auto st1 = xa_air_l_close_blk(
      xa_air_l_jump_result(jblk, al_head(pr), res, want_mv, al_tail(pr)),
      al_tail(pr)
    );
    return xa_air_l_open_join_return(jblk, want_mv, in_tail, rem, st1);
  }
}

/// Choose a case dispatch plan after the scrutinee is available, falling back to the linear chain.
// local
[[nodiscard]] AlVal xa_air_l_cont_case_subj(auto vres, auto fr, auto rem, auto st) {
  const auto cls = al_nth(int64_t{1}, fr);
  const auto env = al_nth(int64_t{2}, fr);
  const auto in_tail = al_nth(int64_t{3}, fr);
  const auto want_mv = al_nth(int64_t{4}, fr);
  const auto subj = al_nth(int64_t{1}, vres);
  if (al_is_null(cls)) {
    const auto nr = xa_air_l_emit_nil(st);
    return xa_air_l_return(al_list(al_sym("ok"), al_head(nr)), in_tail, want_mv, rem, al_tail(nr));
  } else {
    const auto plan = xa_air_l_case_plan(cls);
    if (!al_is_null(plan)) {
      return xa_air_l_emit_case_plan(subj, plan, env, in_tail, want_mv, rem, st);
    } else {
      const auto brj = xa_air_l_fresh_blk("csj_", st);
      return xa_air_l_step_case_clause(
        cls,
        subj,
        env,
        in_tail,
        want_mv,
        al_head(brj),
        int64_t{0},
        rem,
        al_tail(brj)
      );
    }
  }
}

/// Join a non-tail switch arm result and advance to the remaining arms.
// local
[[nodiscard]] AlVal xa_air_l_cont_switch_after_arm(auto vres, auto fr, auto rem, auto st) {
  const auto rem_arms = al_nth(int64_t{1}, fr);
  const auto def_b = al_nth(int64_t{2}, fr);
  const auto def_body = al_nth(int64_t{3}, fr);
  const auto env = al_nth(int64_t{4}, fr);
  const auto in_tail = al_nth(int64_t{5}, fr);
  const auto want_mv = al_nth(int64_t{6}, fr);
  const auto jblk = al_nth(int64_t{7}, fr);
  const auto jcnt = al_nth(int64_t{8}, fr);
  if (al_truthy(in_tail) || al_eq(al_head(vres), al_sym("term"))) {
    return xa_air_l_step_sw_arm(
      rem_arms,
      def_b,
      def_body,
      env,
      in_tail,
      want_mv,
      jblk,
      jcnt,
      rem,
      st
    );
  } else {
    const auto pr = xa_air_l_res_to_vars(vres, want_mv, st);
    const auto st1 = xa_air_l_close_blk(
      xa_air_l_jump_result(jblk, al_head(pr), vres, want_mv, al_tail(pr)),
      al_tail(pr)
    );
    return xa_air_l_step_sw_arm(
      rem_arms,
      def_b,
      def_body,
      env,
      nullptr,
      want_mv,
      jblk,
      al_fx_add(jcnt, int64_t{1}),
      rem,
      st1
    );
  }
}

/// Open the matching case body, supplying nil for a clause with no body.
// local
[[nodiscard]] AlVal xa_air_l_cont_case_after_keys(auto fr, auto rem, auto st) {
  const auto hit_b = al_nth(int64_t{1}, fr);
  const auto nxt_b = al_nth(int64_t{2}, fr);
  const auto body = al_nth(int64_t{3}, fr);
  const auto remcls = al_nth(int64_t{4}, fr);
  const auto subj = al_nth(int64_t{5}, fr);
  const auto env = al_nth(int64_t{6}, fr);
  const auto in_tail = al_nth(int64_t{7}, fr);
  const auto want_mv = al_nth(int64_t{8}, fr);
  const auto jblk = al_nth(int64_t{9}, fr);
  const auto jcnt = al_nth(int64_t{10}, fr);
  const auto st1 = xa_air_l_open_blk_mut(hit_b, nullptr, nullptr, st);
  if (al_is_null(body)) {
    const auto nr = xa_air_l_emit_nil(st1);
    return xa_air_l_return(
      al_list(al_sym("ok"), al_head(nr)),
      in_tail,
      want_mv,
      al_cons(al_list(
        al_sym("case-after-body"),
        nxt_b,
        remcls,
        subj,
        env,
        in_tail,
        want_mv,
        jblk,
        jcnt
      ), rem),
      al_tail(nr)
    );
  } else {
    return xa_air_l_eval_seq(
      body,
      env,
      in_tail,
      want_mv,
      al_cons(al_list(
        al_sym("case-after-body"),
        nxt_b,
        remcls,
        subj,
        env,
        in_tail,
        want_mv,
        jblk,
        jcnt
      ), rem),
      st1
    );
  }
}

/// Join the completed case result if needed and lower the next clause.
// local
[[nodiscard]] AlVal xa_air_l_cont_case_after_body(auto vres, auto fr, auto rem, auto st) {
  const auto nxt_b = al_nth(int64_t{1}, fr);
  const auto remcls = al_nth(int64_t{2}, fr);
  const auto subj = al_nth(int64_t{3}, fr);
  const auto env = al_nth(int64_t{4}, fr);
  const auto in_tail = al_nth(int64_t{5}, fr);
  const auto want_mv = al_nth(int64_t{6}, fr);
  const auto jblk = al_nth(int64_t{7}, fr);
  const auto jcnt = al_nth(int64_t{8}, fr);
  if (al_truthy(in_tail) || al_eq(al_head(vres), al_sym("term"))) {
    const auto st1 = xa_air_l_open_blk_mut(nxt_b, nullptr, nullptr, st);
    return xa_air_l_step_case_clause(remcls, subj, env, in_tail, want_mv, jblk, jcnt, rem, st1);
  } else {
    const auto pr = xa_air_l_res_to_vars(vres, want_mv, st);
    [[maybe_unused]] const auto _x_th_1 = xa_air_l_close_blk(
      xa_air_l_jump_result(jblk, al_head(pr), vres, want_mv, al_tail(pr)),
      al_tail(pr)
    );
    [[maybe_unused]] const auto _x_th_2 = xa_air_l_open_blk_mut(nxt_b, nullptr, nullptr, _x_th_1);
    return xa_air_l_step_case_clause(
      remcls,
      subj,
      env,
      nullptr,
      want_mv,
      jblk,
      al_fx_add(jcnt, int64_t{1}),
      rem,
      _x_th_2
    );
  }
}

/// Short-circuit on nil or continue lowering the remaining conjunction operands.
// local
[[nodiscard]] AlVal xa_air_l_cont_and_next(auto vres, auto fr, auto rem, auto st) {
  const auto todo = al_nth(int64_t{1}, fr);
  const auto env = al_nth(int64_t{2}, fr);
  const auto in_tail = al_nth(int64_t{3}, fr);
  const auto want_mv = al_nth(int64_t{4}, fr);
  const auto jblk = al_nth(int64_t{5}, fr);
  const auto jcnt = al_nth(int64_t{6}, fr);
  if (al_eq(al_head(vres), al_sym("term"))) {
    if (al_truthy(in_tail) || (jcnt == int64_t{0})) {
      return xa_air_l_cont(vres, rem, st);
    } else {
      return xa_air_l_open_join_return(jblk, want_mv, nullptr, rem, st);
    }
  } else {
    const auto v = al_nth(int64_t{1}, vres);
    const auto rc = xa_air_l_emit1("c", "b1", "h.null?", al_list(al_list(al_sym("var"), v)), st);
    const auto brf = xa_air_l_fresh_blk("af_", al_tail(rc));
    const auto fblk = al_head(brf);
    const auto brn = xa_air_l_fresh_blk("an_", al_tail(brf));
    const auto nblk = al_head(brn);
    const auto st1 = xa_air_l_close_blk(
      xa_air_l_br_term(al_head(rc), fblk, nblk, al_tail(brn)),
      al_tail(brn)
    );
    const auto st2 = xa_air_l_open_blk_mut(fblk, nullptr, nullptr, st1);
    if (al_truthy(in_tail)) {
      const auto fr1 = xa_air_l_finish_val(al_list(al_sym("ok"), v), true, want_mv, st2);
      const auto st3 = xa_air_l_open_blk_mut(nblk, nullptr, nullptr, al_tail(fr1));
      if (al_is_null(al_tail(todo))) {
        return xa_air_l_eval(al_head(todo), env, true, want_mv, rem, st3);
      } else {
        return xa_air_l_eval(
          al_head(todo),
          env,
          nullptr,
          int64_t{1},
          al_cons(al_list(al_sym("and-next"), al_tail(todo), env, true, want_mv, jblk, jcnt), rem),
          st3
        );
      }
    } else {
      const auto pr = xa_air_l_res_to_vars(al_list(al_sym("ok"), v), want_mv, st2);
      const auto st3 = xa_air_l_close_blk(
        xa_air_l_jump_result(jblk, al_head(pr), al_list(al_sym("ok"), v), want_mv, al_tail(pr)),
        al_tail(pr)
      );
      const auto st4 = xa_air_l_open_blk_mut(nblk, nullptr, nullptr, st3);
      if (al_is_null(al_tail(todo))) {
        return xa_air_l_eval(
          al_head(todo),
          env,
          nullptr,
          want_mv,
          al_cons(al_list(al_sym("cond-def-end"), nullptr, want_mv, jblk, al_fx_add(jcnt, int64_t{1})), rem),
          st4
        );
      } else {
        return xa_air_l_eval(
          al_head(todo),
          env,
          nullptr,
          int64_t{1},
          al_cons(al_list(
            al_sym("and-next"),
            al_tail(todo),
            env,
            nullptr,
            want_mv,
            jblk,
            al_fx_add(jcnt, int64_t{1})
          ), rem),
          st4
        );
      }
    }
  }
}

/// Short-circuit on a non-nil value or continue lowering the remaining disjunction operands.
// local
[[nodiscard]] AlVal xa_air_l_cont_or_next(auto vres, auto fr, auto rem, auto st) {
  const auto todo = al_nth(int64_t{1}, fr);
  const auto env = al_nth(int64_t{2}, fr);
  const auto in_tail = al_nth(int64_t{3}, fr);
  const auto want_mv = al_nth(int64_t{4}, fr);
  const auto jblk = al_nth(int64_t{5}, fr);
  const auto jcnt = al_nth(int64_t{6}, fr);
  if (al_eq(al_head(vres), al_sym("term"))) {
    if (al_truthy(in_tail) || (jcnt == int64_t{0})) {
      return xa_air_l_cont(vres, rem, st);
    } else {
      return xa_air_l_open_join_return(jblk, want_mv, nullptr, rem, st);
    }
  } else {
    const auto v = al_nth(int64_t{1}, vres);
    const auto rc = xa_air_l_emit1("c", "b1", "h.null?", al_list(al_list(al_sym("var"), v)), st);
    const auto brh = xa_air_l_fresh_blk("oh_", al_tail(rc));
    const auto hblk = al_head(brh);
    const auto brn = xa_air_l_fresh_blk("on_", al_tail(brh));
    const auto nblk = al_head(brn);
    const auto st1 = xa_air_l_close_blk(
      xa_air_l_br_term(al_head(rc), nblk, hblk, al_tail(brn)),
      al_tail(brn)
    );
    const auto st2 = xa_air_l_open_blk_mut(hblk, nullptr, nullptr, st1);
    if (al_truthy(in_tail)) {
      const auto fr1 = xa_air_l_finish_val(al_list(al_sym("ok"), v), true, want_mv, st2);
      const auto st3 = xa_air_l_open_blk_mut(nblk, nullptr, nullptr, al_tail(fr1));
      if (al_is_null(al_tail(todo))) {
        return xa_air_l_eval(al_head(todo), env, true, want_mv, rem, st3);
      } else {
        return xa_air_l_eval(
          al_head(todo),
          env,
          nullptr,
          int64_t{1},
          al_cons(al_list(al_sym("or-next"), al_tail(todo), env, true, want_mv, jblk, jcnt), rem),
          st3
        );
      }
    } else {
      const auto pr = xa_air_l_res_to_vars(al_list(al_sym("ok"), v), want_mv, st2);
      const auto st3 = xa_air_l_close_blk(
        xa_air_l_jump_result(jblk, al_head(pr), al_list(al_sym("ok"), v), want_mv, al_tail(pr)),
        al_tail(pr)
      );
      const auto st4 = xa_air_l_open_blk_mut(nblk, nullptr, nullptr, st3);
      if (al_is_null(al_tail(todo))) {
        return xa_air_l_eval(
          al_head(todo),
          env,
          nullptr,
          want_mv,
          al_cons(al_list(al_sym("cond-def-end"), nullptr, want_mv, jblk, al_fx_add(jcnt, int64_t{1})), rem),
          st4
        );
      } else {
        return xa_air_l_eval(
          al_head(todo),
          env,
          nullptr,
          int64_t{1},
          al_cons(al_list(
            al_sym("or-next"),
            al_tail(todo),
            env,
            nullptr,
            want_mv,
            jblk,
            al_fx_add(jcnt, int64_t{1})
          ), rem),
          st4
        );
      }
    }
  }
}

/// Restore the enclosing arena depth and preserve results across the arena exit.
// local
[[nodiscard]] AlVal xa_air_l_cont_arena_end(auto vres, auto fr, auto rem, auto st) {
  const auto old_ad = al_nth(int64_t{1}, fr);
  const auto in_tail = al_nth(int64_t{2}, fr);
  const auto want_mv = al_nth(int64_t{3}, fr);
  const auto st1 = xa_air_l_st_set_adepth(st, old_ad);
  if (al_eq(al_head(vres), al_sym("term"))) {
    return xa_air_l_cont(vres, rem, st1);
  } else {
    const auto vs = al_if(al_eq(al_head(vres), al_sym("ok")), [&]() { return al_list(al_nth(int64_t{1}, vres)); }, [&]() { return al_nth(int64_t{1}, vres); });
    const auto nvs = xa_list_len(vs);
    if (nvs == int64_t{0}) {
      const auto nr = xa_air_l_emit_nil(st1);
      const auto er = xa_air_l_emit1(
        "ev",
        "val",
        "h.arena.exit",
        al_list(al_list(al_sym("var"), al_head(nr))),
        al_tail(nr)
      );
      return xa_air_l_return(al_list(al_sym("mv"), nullptr), in_tail, want_mv, rem, al_tail(er));
    } else {
      const auto attrs = al_if((nvs > int64_t{1}), [&]() { return al_list(al_list("catch-result-count", xa_air_l_result_count(vres))); }, [&]() { return nullptr; });
      const auto er = xa_air_l_emit_mv("ev", nvs, "h.arena.exit", xa_air_l_map_vars(vs, nullptr), attrs, st1);
      return xa_air_l_return(
        al_if((nvs == int64_t{1}), [&]() { return al_list(al_sym("ok"), al_head(al_head(er))); }, [&]() { return al_list(al_sym("mv"), al_head(er), nullptr, "call"); }),
        in_tail,
        want_mv,
        rem,
        al_tail(er)
      );
    }
  }
}

/// Restore the enclosing handler stack and join normal completion with the catch handler results.
// local
[[nodiscard]] AlVal xa_air_l_cont_catch_end(auto vres, auto fr, auto rem, auto st) {
  const auto hblk = al_nth(int64_t{1}, fr);
  const auto jblk = al_nth(int64_t{2}, fr);
  const auto bmv = al_nth(int64_t{3}, fr);
  const auto old_cs = al_nth(int64_t{4}, fr);
  const auto in_tail = al_nth(int64_t{5}, fr);
  const auto want_mv = al_nth(int64_t{6}, fr);
  const auto catch_mkeys = al_nth(int64_t{7}, fr);
  const auto pre_mvals = al_nth(int64_t{8}, fr);
  const auto st1 = xa_air_l_st_set_cstack(st, old_cs);
  const auto st2 = [&]() -> AlVal {
    if (al_eq(al_head(vres), al_sym("term"))) {
      return st1;
    } else {
      const auto pr = xa_air_l_res_to_vars(vres, bmv, st1);
      const auto handler = al_if((bmv > int64_t{1}), [&]() { return hblk; }, [&]() { return nullptr; });
      const auto st_ex = xa_air_l_emit_catch_exit(handler, vres, al_tail(pr));
      const auto vargs = xa_air_l_map_vars(al_head(pr), nullptr);
      const auto margs = al_if(al_is_null(catch_mkeys), [&]() { return nullptr; }, [&]() { return xa_air_l_mut_blk_args_keys(catch_mkeys, xa_air_l_st_mutvals(st_ex), nullptr); });
      const auto jargs = al_if(al_is_null(margs), [&]() { return vargs; }, [&]() { return xa_append_fast(vargs, margs); });
      return xa_air_l_close_blk(
        xa_air_mk_term(
          "jump",
          al_list(al_list(al_sym("blk-ref"), jblk, jargs)),
          nullptr,
          nullptr
        ),
        st_ex
      );
    }
  }();
  const auto hvr = xa_air_l_fresh_vals_loop("ch_", bmv, st2, nullptr);
  const auto hpnames = al_head(hvr);
  const auto hparams = xa_air_l_params_add_nil_facts(xa_air_l_mk_dst_specs(hpnames, nullptr), nullptr);
  const auto st3 = xa_air_l_open_blk(hblk, hparams, al_list("handler"), al_tail(hvr));
  const auto hvargs = xa_air_l_map_vars(hpnames, nullptr);
  const auto hmargs = al_if(al_is_null(catch_mkeys), [&]() { return nullptr; }, [&]() { return xa_air_l_mut_blk_args_keys(catch_mkeys, pre_mvals, nullptr); });
  const auto hjargs = al_if(al_is_null(hmargs), [&]() { return hvargs; }, [&]() { return xa_append_fast(hvargs, hmargs); });
  const auto st4 = xa_air_l_close_blk(
    xa_air_mk_term(
      "jump",
      al_list(al_list(al_sym("blk-ref"), jblk, hjargs)),
      nullptr,
      nullptr
    ),
    st3
  );
  const auto st4m = xa_air_l_st_set_mut(st4, catch_mkeys, xa_air_l_st_mutvals(st4), xa_air_l_st_mutid(st4));
  const auto vr = xa_air_l_fresh_vals_loop("cr_", bmv, st4m, nullptr);
  const auto pnames = al_head(vr);
  const auto jparams = xa_air_l_params_add_nil_facts(xa_air_l_mk_dst_specs(pnames, nullptr), nullptr);
  const auto st5 = xa_air_l_open_blk_mut(jblk, jparams, nullptr, al_tail(vr));
  return xa_air_l_return(
    [&]() -> AlVal {
      if (bmv == int64_t{1}) {
        return al_list(al_sym("ok"), al_head(pnames));
      } else {
        return al_list(
          al_sym("mv"),
          pnames,
          al_list(al_list("catch-result-handler", hblk)),
          al_list("handler", hblk)
        );
      }
    }(),
    in_tail,
    want_mv,
    rem,
    st5
  );
}

/// Unwind to a lexical catch join or emit a dynamic return to a caller's handler.
// local
[[nodiscard]] AlVal xa_air_l_cont_ret_val_done(auto vres, auto rem, auto st) {
  const auto cs = xa_air_l_st_cstack(st);
  if (al_is_null(cs)) {
    const auto vs = al_if(al_eq(al_head(vres), al_sym("ok")), [&]() { return al_list(al_nth(int64_t{1}, vres)); }, [&]() { return al_nth(int64_t{1}, vres); });
    if (xa_list_len(vs) > int64_t{8}) {
      return xa_air_l_cont(
        al_list(al_sym("err"), "air-lower: h.catch-ret exceeds max 8 return values"),
        rem,
        st
      );
    } else {
      const auto st1 = xa_air_l_close_blk(
        xa_air_mk_term(
          "h.catch-ret",
          xa_air_l_map_vars(vs, nullptr),
          nullptr,
          al_if(al_is_null(al_nth(int64_t{3}, vres)), [&]() { return nullptr; }, [&]() { return al_list(al_list("catch-result-count", al_nth(int64_t{3}, vres))); })
        ),
        st
      );
      return xa_air_l_cont(al_list(al_sym("term")), rem, st1);
    }
  } else {
    const auto cf = al_head(cs);
    const auto jblk = al_nth(int64_t{0}, cf);
    const auto catch_ad = al_nth(int64_t{1}, cf);
    const auto catch_mv = al_nth(int64_t{2}, cf);
    const auto catch_mkeys = al_nth(int64_t{3}, cf);
    const auto cur_ad = xa_air_l_st_adepth(st);
    const auto unwind_cnt = al_fx_sub(cur_ad, catch_ad);
    const auto pr = xa_air_l_res_to_vars(vres, catch_mv, st);
    const auto ur = xa_air_l_unwind_arenas_loop(unwind_cnt, al_head(pr), al_tail(pr));
    const auto st1 = xa_air_l_emit_catch_exit(al_nth(int64_t{4}, cf), vres, al_tail(ur));
    const auto vargs = xa_air_l_map_vars(al_head(ur), nullptr);
    const auto margs = al_if(al_is_null(catch_mkeys), [&]() { return nullptr; }, [&]() { return xa_air_l_mut_blk_args_keys(catch_mkeys, xa_air_l_st_mutvals(st1), nullptr); });
    const auto jargs = al_if(al_is_null(margs), [&]() { return vargs; }, [&]() { return xa_append_fast(vargs, margs); });
    const auto st2 = xa_air_l_close_blk(
      xa_air_mk_term(
        "jump",
        al_list(al_list(al_sym("blk-ref"), jblk, jargs)),
        nullptr,
        nullptr
      ),
      st1
    );
    return xa_air_l_cont(al_list(al_sym("term")), rem, st2);
  }
}

/// Resume the top continuation frame without growing the host stack.
[[nodiscard]] AlVal xa_air_l_cont(auto vres, auto kstk, auto st) {
  if (al_is_null(kstk)) {
    return al_cons(vres, st);
  } else if (al_eq(al_head(vres), al_sym("err"))) {
    return al_cons(vres, st);
  } else {
    const auto fr = al_head(kstk);
    const auto rem = al_tail(kstk);
    const auto tag = al_head(fr);
    if (al_eq(tag, al_sym("dbg-src"))) {
      return xa_air_l_cont(vres, rem, xa_dws_l_restore(st, al_nth(int64_t{1}, fr)));
    } else if (al_eq(al_head(vres), al_sym("term")) && al_truthy(xa_air_l_cont_term_pass_p(tag))) {
      return xa_air_l_cont(vres, rem, st);
    } else if (al_eq(tag, al_sym("restore-mkeys"))) {
      const auto st1 = xa_air_l_st_set_mut(
        st,
        al_nth(int64_t{1}, fr),
        xa_air_l_st_mutvals(st),
        xa_air_l_st_mutid(st)
      );
      return xa_air_l_cont(vres, rem, st1);
    } else if (al_eq(tag, al_sym("uniq-mark"))) {
      return xa_air_l_cont(
        vres,
        rem,
        al_if((al_eq(al_head(vres), al_sym("ok")) && al_is_str(al_nth(int64_t{1}, vres))), [&]() { return xa_air_l_uniq_pend(st, al_nth(int64_t{1}, vres), al_nth(int64_t{1}, fr)); }, [&]() { return st; })
      );
    } else if (al_eq(tag, al_sym("seq"))) {
      return xa_air_l_eval_seq(
        al_nth(int64_t{1}, fr),
        al_nth(int64_t{2}, fr),
        al_nth(int64_t{3}, fr),
        al_nth(int64_t{4}, fr),
        rem,
        st
      );
    } else if (al_eq(tag, al_sym("args-next"))) {
      return xa_air_l_cont_args_next(vres, fr, rem, st);
    } else if (al_eq(tag, al_sym("thread-step"))) {
      return xa_air_l_cont_thread_step(vres, fr, rem, st);
    } else if (al_eq(tag, al_sym("let-rhs"))) {
      return xa_air_l_cont_let_rhs(vres, fr, rem, st);
    } else if (al_eq(tag, al_sym("letstar-rhs"))) {
      return xa_air_l_cont_letstar_rhs(vres, fr, rem, st);
    } else if (al_eq(tag, al_sym("mvlet-prod"))) {
      return xa_air_l_cont_mvlet_prod(vres, fr, rem, st);
    } else if (al_eq(tag, al_sym("setq-val"))) {
      return xa_air_l_cont_setq_val(vres, fr, rem, st);
    } else if (al_eq(tag, al_sym("while-after-cond"))) {
      return xa_air_l_cont_while_after_cond(vres, fr, rem, st);
    } else if (al_eq(tag, al_sym("while-after-body"))) {
      return xa_air_l_cont_while_after_body(vres, fr, rem, st);
    } else if (al_eq(tag, al_sym("cond-swap"))) {
      if (al_eq(al_head(vres), al_sym("term"))) {
        return xa_air_l_cont(vres, rem, st);
      } else {
        return xa_air_l_cont(
          al_list(
            al_sym("cond-done"),
            al_nth(int64_t{1}, vres),
            al_nth(int64_t{3}, vres),
            al_nth(int64_t{2}, vres),
            al_nth(int64_t{5}, vres),
            al_nth(int64_t{4}, vres)
          ),
          rem,
          st
        );
      }
    } else if (al_eq(tag, al_sym("cond-val"))) {
      return xa_air_l_cont_cond_val(vres, fr, rem, st);
    } else if (al_eq(tag, al_sym("cond-null"))) {
      return xa_air_l_cont_cond_null(vres, fr, rem, st);
    } else if (al_eq(tag, al_sym("cond-plain-vec-p"))) {
      return xa_air_l_cont_cond_plain_vec_p(vres, fr, rem, st);
    } else if (al_eq(tag, al_sym("cond-raw-struct-p"))) {
      return xa_air_l_cont_cond_raw_struct_p(vres, fr, rem, st);
    } else if (al_eq(tag, al_sym("cond-cmp-l"))) {
      return xa_air_l_cont_cond_cmp_l(vres, fr, rem, st);
    } else if (al_eq(tag, al_sym("cond-cmp-r"))) {
      return xa_air_l_cont_cond_cmp_r(vres, fr, rem, st);
    } else if (al_eq(tag, al_sym("cond-is"))) {
      return xa_air_l_cont_cond_is(vres, fr, rem, st);
    } else if (al_eq(tag, al_sym("cond-and-next"))) {
      return xa_air_l_cont_cond_and_next(vres, fr, rem, st);
    } else if (al_eq(tag, al_sym("cond-or-next"))) {
      return xa_air_l_cont_cond_or_next(vres, fr, rem, st);
    } else if (al_eq(tag, al_sym("cond-join-hf"))) {
      return xa_air_l_cont_cond_join_hf(vres, fr, rem, st);
    } else if (al_eq(tag, al_sym("cond-join-ht"))) {
      return xa_air_l_cont_cond_join_ht(vres, fr, rem, st);
    } else if (al_eq(tag, al_sym("cond-seq"))) {
      return xa_air_l_eval_cond_body(
        al_nth(int64_t{1}, fr),
        al_nth(int64_t{2}, fr),
        al_nth(int64_t{3}, fr),
        al_nth(int64_t{4}, fr),
        al_nth(int64_t{5}, fr),
        al_nth(int64_t{6}, fr),
        al_nth(int64_t{7}, fr),
        rem,
        st
      );
    } else if (al_eq(tag, al_sym("cond-env-exit"))) {
      return xa_air_l_cont(
        al_list(
          al_sym("cond-done"),
          nullptr,
          al_nth(int64_t{2}, vres),
          al_nth(int64_t{3}, vres),
          al_nth(int64_t{1}, fr),
          al_nth(int64_t{1}, fr)
        ),
        rem,
        st
      );
    } else if (al_eq(tag, al_sym("cond-let-rhs"))) {
      return xa_air_l_cont_cond_let_rhs(vres, fr, rem, st);
    } else if (al_eq(tag, al_sym("cond-letstar-rhs"))) {
      return xa_air_l_cont_cond_letstar_rhs(vres, fr, rem, st);
    } else if (al_eq(tag, al_sym("if-after-test"))) {
      return xa_air_l_cont_if_after_test(vres, fr, rem, st);
    } else if (al_eq(tag, al_sym("if-after-then"))) {
      return xa_air_l_cont_if_after_then(vres, fr, rem, st);
    } else if (al_eq(tag, al_sym("if-after-else"))) {
      return xa_air_l_cont_if_after_else(vres, fr, rem, st);
    } else if (al_eq(tag, al_sym("cond-after-test"))) {
      return xa_air_l_cont_cond_after_test(vres, fr, rem, st);
    } else if (al_eq(tag, al_sym("cond-after-body"))) {
      return xa_air_l_cont_cond_after_body(vres, fr, rem, st);
    } else if (al_eq(tag, al_sym("cond-1test"))) {
      return xa_air_l_cont_cond_1test(vres, fr, rem, st);
    } else if (al_eq(tag, al_sym("cond-arm-end")) ||
      al_eq(tag, al_sym("cond-def-end")) ||
      al_eq(tag, al_sym("case-arm-end"))) {
      return xa_air_l_cont_arm_end(tag, vres, fr, rem, st);
    } else if (al_eq(tag, al_sym("case-subj"))) {
      return xa_air_l_cont_case_subj(vres, fr, rem, st);
    } else if (al_eq(tag, al_sym("switch-after-arm"))) {
      return xa_air_l_cont_switch_after_arm(vres, fr, rem, st);
    } else if (al_eq(tag, al_sym("case-after-keys"))) {
      return xa_air_l_cont_case_after_keys(fr, rem, st);
    } else if (al_eq(tag, al_sym("case-after-body"))) {
      return xa_air_l_cont_case_after_body(vres, fr, rem, st);
    } else if (al_eq(tag, al_sym("and-next"))) {
      return xa_air_l_cont_and_next(vres, fr, rem, st);
    } else if (al_eq(tag, al_sym("or-next"))) {
      return xa_air_l_cont_or_next(vres, fr, rem, st);
    } else if (al_eq(tag, al_sym("arena-end"))) {
      return xa_air_l_cont_arena_end(vres, fr, rem, st);
    } else if (al_eq(tag, al_sym("catch-end"))) {
      return xa_air_l_cont_catch_end(vres, fr, rem, st);
    } else if (al_eq(tag, al_sym("ret-val-done"))) {
      return xa_air_l_cont_ret_val_done(vres, rem, st);
    } else if (al_eq(tag, al_sym("sp-call"))) {
      return xa_air_opt_kb_sp_call_done(vres, fr, rem, st);
    } else if (al_eq(tag, al_sym("plain-vec-p"))) {
      return xa_air_l_emit_plain_vec_p(
        al_nth(int64_t{1}, vres),
        al_nth(int64_t{1}, fr),
        al_nth(int64_t{2}, fr),
        rem,
        st
      );
    } else if (al_eq(tag, al_sym("raw-struct-p"))) {
      return xa_air_l_emit_raw_struct_p(
        al_nth(int64_t{1}, vres),
        al_nth(int64_t{1}, fr),
        al_nth(int64_t{2}, fr),
        al_nth(int64_t{3}, fr),
        al_nth(int64_t{4}, fr),
        al_nth(int64_t{5}, fr),
        rem,
        st
      );
    } else {
      return xa_air_l_cont(al_list(al_sym("err"), "air-lower: unknown continuation frame"), rem, st);
    }
  }
}

/// Upgrade `(name type)` destination specs into `(name type nil)` block-parameter triples with empty fact lists.
[[nodiscard]] AlVal xa_air_l_params_add_nil_facts(auto dsts, auto acc) {
  if (al_is_null(dsts)) {
    return al_reverse(acc);
  } else {
    const auto d = al_head(dsts);
    return xa_air_l_params_add_nil_facts(
      al_tail(dsts),
      al_cons(al_list(al_nth(int64_t{0}, d), al_nth(int64_t{1}, d), nullptr), acc)
    );
  }
}

/// Register a basic block's SSA parameters into the function value table (`valtbl`) and definition-order
/// list (`valord`).
[[nodiscard]] AlVal xa_air_l_reg_params_vt(auto params, auto blk_id, auto valtbl, auto valord_rev, auto vid) {
  if (al_is_null(params)) {
    return al_list(valtbl, valord_rev, vid);
  } else {
    const auto p = al_head(params);
    const auto pname = al_nth(int64_t{0}, p);
    const auto pty = al_nth(int64_t{1}, p);
    const auto pfacts = al_nth(int64_t{2}, p);
    return xa_air_l_reg_params_vt(
      al_tail(params),
      blk_id,
      al_put(valtbl, pname, al_list(vid, pty, pfacts, blk_id, int64_t{-1}, "param")),
      al_cons(pname, valord_rev),
      al_fx_add(vid, int64_t{1})
    );
  }
}

/// Register an instruction's SSA destinations into the function value table and definition-order list.
[[nodiscard]] AlVal xa_air_l_reg_dsts_vt(auto dsts, auto op, auto facts, auto blk_id, auto idx, auto valtbl, auto valord_rev, auto vid) {
  if (al_is_null(dsts)) {
    return al_list(valtbl, valord_rev, vid);
  } else {
    const auto d = al_head(dsts);
    const auto dname = al_nth(int64_t{0}, d);
    const auto dty = al_nth(int64_t{1}, d);
    return xa_air_l_reg_dsts_vt(
      al_tail(dsts),
      op,
      facts,
      blk_id,
      idx,
      al_put(valtbl, dname, al_list(vid, dty, facts, blk_id, idx, op)),
      al_cons(dname, valord_rev),
      al_fx_add(vid, int64_t{1})
    );
  }
}

/// Iterate over a block's instruction vector to populate `valtbl` and `valord`, inlining the common 0-dst and
/// 1-dst cases directly without tuple allocation and walking the air-inst spine once for dsts, op and facts.
[[nodiscard]] AlVal xa_air_l_reg_insts_vt(auto insts, auto i, auto n, auto blk_id, auto valtbl, auto valord_rev, auto vid) {
  if (i >= n) {
    return al_list(valtbl, valord_rev, vid);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto dsts = xa_air_inst_dsts(ins);
    if (al_is_null(dsts)) {
      return xa_air_l_reg_insts_vt(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        blk_id,
        valtbl,
        valord_rev,
        vid
      );
    } else {
      const auto op = xa_air_inst_op(ins);
      const auto facts = xa_air_inst_facts(ins);
      if (al_is_null(al_tail(dsts))) {
        const auto d = al_head(dsts);
        const auto dname = al_head(d);
        return xa_air_l_reg_insts_vt(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          blk_id,
          al_put(valtbl, dname, al_list(vid, al_head(al_tail(d)), facts, blk_id, i, op)),
          al_cons(dname, valord_rev),
          al_fx_add(vid, int64_t{1})
        );
      } else {
        const auto st = xa_air_l_reg_dsts_vt(dsts, op, facts, blk_id, i, valtbl, valord_rev, vid);
        return xa_air_l_reg_insts_vt(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          blk_id,
          al_nth(int64_t{0}, st),
          al_nth(int64_t{1}, st),
          al_nth(int64_t{2}, st)
        );
      }
    }
  }
}

/// Drain multi-destination instruction `dsts` into `!map` `valtbl` and `valord-rev`, then resume `xa-air-l-build-blks-u`.
// local
// !unique: valtbl: !map, blkidx: !map
[[nodiscard]] AlVal xa_air_l_build_blks_md(auto raw_blks, int64_t blk_id, auto lh_tgt, auto blk_acc, int64_t cur_b, auto insts, int64_t i, int64_t ni, auto dsts, auto iop, auto ifacts, AlMap valtbl, auto valord_rev, int64_t vid, AlMap blkidx) {
  if (al_is_pair(dsts)) {
    const auto d = al_head(dsts);
    return xa_air_l_build_blks_md(
      raw_blks,
      blk_id,
      lh_tgt,
      blk_acc,
      cur_b,
      insts,
      i,
      ni,
      al_tail(dsts),
      iop,
      ifacts,
      al_put(valtbl, al_head(d), al_list(vid, al_head(al_tail(d)), ifacts, cur_b, al_fx_sub(i, int64_t{1}), iop)),
      al_cons(al_head(d), valord_rev),
      al_fx_add(vid, int64_t{1}),
      blkidx
    );
  } else {
    return xa_air_l_build_blks_u(
      raw_blks,
      blk_id,
      lh_tgt,
      blk_acc,
      cur_b,
      insts,
      i,
      ni,
      valtbl,
      valord_rev,
      vid,
      blkidx
    );
  }
}

/// Drain block parameters `bparams` into `!map` `valtbl` and `valord-rev`, then resume `xa-air-l-build-blks-u`.
// local
// !unique: valtbl: !map, blkidx: !map
[[nodiscard]] AlVal xa_air_l_build_blks_bp(auto raw_blks, int64_t blk_id, auto lh_tgt, auto blk_acc, auto bparams, int64_t cur_b, auto insts, int64_t ni, AlMap valtbl, auto valord_rev, int64_t vid, AlMap blkidx) {
  if (al_is_pair(bparams)) {
    const auto p = al_head(bparams);
    return xa_air_l_build_blks_bp(
      raw_blks,
      blk_id,
      lh_tgt,
      blk_acc,
      al_tail(bparams),
      cur_b,
      insts,
      ni,
      al_put(valtbl, al_head(p), al_list(vid, al_head(al_tail(p)), al_nth(int64_t{2}, p), cur_b, int64_t{-1}, "param")),
      al_cons(al_head(p), valord_rev),
      al_fx_add(vid, int64_t{1}),
      blkidx
    );
  } else {
    return xa_air_l_build_blks_u(
      raw_blks,
      blk_id,
      lh_tgt,
      blk_acc,
      cur_b,
      insts,
      int64_t{0},
      ni,
      valtbl,
      valord_rev,
      vid,
      blkidx
    );
  }
}

/// Unified in-place `!map` builder for `xa-air-l-build-blks-loop`: 12-arg hot per-instruction loop (`(fx< i ni)` first)
/// with `bparams` and rare multi-dst split to sibling tail-recursive helpers to cut stack spills and branches.
// local
// !unique: valtbl: !map, blkidx: !map
[[nodiscard]] AlVal xa_air_l_build_blks_u(auto raw_blks, int64_t blk_id, auto lh_tgt, auto blk_acc, int64_t cur_b, auto insts, int64_t i, int64_t ni, AlMap valtbl, auto valord_rev, int64_t vid, AlMap blkidx) {
  if (i < ni) {
    const auto ins = al_vec_ref(insts, i);
    const auto isv = al_is_vec(ins);
    const auto ds = al_if(al_truthy(isv), [&]() { return al_at_c<1>(ins); }, [&]() { return xa_air_inst_dsts(ins); });
    if (al_is_null(ds)) {
      return xa_air_l_build_blks_u(
        raw_blks,
        blk_id,
        lh_tgt,
        blk_acc,
        cur_b,
        insts,
        al_fx_add(i, int64_t{1}),
        ni,
        valtbl,
        valord_rev,
        vid,
        blkidx
      );
    } else {
      const auto op = al_if(al_truthy(isv), [&]() { return al_at_c<2>(ins); }, [&]() { return xa_air_inst_op(ins); });
      const auto facts = al_if(al_truthy(isv), [&]() { return al_at_c<4>(ins); }, [&]() { return xa_air_inst_facts(ins); });
      const auto d0 = al_head(ds);
      if (al_is_null(al_tail(ds))) {
        return xa_air_l_build_blks_u(
          raw_blks,
          blk_id,
          lh_tgt,
          blk_acc,
          cur_b,
          insts,
          al_fx_add(i, int64_t{1}),
          ni,
          al_put(valtbl, al_head(d0), al_list(vid, al_head(al_tail(d0)), facts, cur_b, i, op)),
          al_cons(al_head(d0), valord_rev),
          al_fx_add(vid, int64_t{1}),
          blkidx
        );
      } else {
        return xa_air_l_build_blks_md(
          raw_blks,
          blk_id,
          lh_tgt,
          blk_acc,
          cur_b,
          insts,
          al_fx_add(i, int64_t{1}),
          ni,
          ds,
          op,
          facts,
          valtbl,
          valord_rev,
          vid,
          blkidx
        );
      }
    }
  } else if (al_is_null(raw_blks)) {
    return al_list(al_reverse(blk_acc), valtbl, al_reverse(valord_rev), blkidx);
  } else {
    const auto rb = al_head(raw_blks);
    const auto r1 = al_if(al_is_pair(rb), [&]() { return al_tail(rb); }, [&]() { return nullptr; });
    const auto r2 = al_if(al_is_pair(r1), [&]() { return al_tail(r1); }, [&]() { return nullptr; });
    const auto r3 = al_if(al_is_pair(r2), [&]() { return al_tail(r2); }, [&]() { return nullptr; });
    const auto r4 = al_if(al_is_pair(r3), [&]() { return al_tail(r3); }, [&]() { return nullptr; });
    const auto bname = al_if(al_is_pair(rb), [&]() { return al_head(rb); }, [&]() { return nullptr; });
    const auto bps = al_if(al_is_pair(r1), [&]() { return al_head(r1); }, [&]() { return nullptr; });
    const auto insts_vec = xa_air_list_to_vec(al_if(al_is_pair(r2), [&]() { return al_head(r2); }, [&]() { return nullptr; }));
    const auto term = al_if(al_is_pair(r3), [&]() { return al_head(r3); }, [&]() { return nullptr; });
    const auto battrs0 = al_head(r4);
    const auto battrs = al_if(((!al_is_null(lh_tgt)) && al_equal(bname, lh_tgt)), [&]() { return al_cons("loop-header", battrs0); }, [&]() { return battrs0; });
    const auto blk = xa_air_mk_blk(blk_id, bname, bps, insts_vec, term, battrs);
    const auto nv = al_len(insts_vec);
    const AlMap bidx1 = al_put(blkidx, bname, blk_id); // !unique
    if (al_is_pair(bps)) {
      return xa_air_l_build_blks_bp(
        al_tail(raw_blks),
        al_fx_add(blk_id, int64_t{1}),
        lh_tgt,
        al_cons(blk, blk_acc),
        bps,
        blk_id,
        insts_vec,
        nv,
        valtbl,
        valord_rev,
        vid,
        bidx1
      );
    } else {
      return xa_air_l_build_blks_u(
        al_tail(raw_blks),
        al_fx_add(blk_id, int64_t{1}),
        lh_tgt,
        al_cons(blk, blk_acc),
        blk_id,
        insts_vec,
        int64_t{0},
        nv,
        valtbl,
        valord_rev,
        vid,
        bidx1
      );
    }
  }
}

/// Finalize raw lowered blocks into indexed AIR block records, attaching `loop-header` where needed and
/// building `valtbl`, `valord`, and `blkidx`.
[[nodiscard]] AlVal xa_air_l_build_blks_loop(auto raw_blks, auto blk_id, auto loophdr, auto self_tgt, auto blk_acc, auto valtbl, auto valord_rev, auto vid, auto blkidx) {
  return xa_air_l_build_blks_u(
    raw_blks,
    al_narrow<int64_t>(blk_id),
    al_if(al_truthy(loophdr), [&]() { return self_tgt; }, [&]() { return nullptr; }),
    blk_acc,
    al_narrow<int64_t>(blk_id),
    nullptr,
    int64_t{0},
    int64_t{0},
    al_if((al_len(valtbl) == int64_t{0}), [&]() { return AlMap{}; }, [&]() { return xa_air_copy_to_umap(al_map_keys(valtbl), valtbl, AlMap{}); }),
    valord_rev,
    al_narrow<int64_t>(vid),
    al_if((al_len(blkidx) == int64_t{0}), [&]() { return AlMap{}; }, [&]() { return xa_air_copy_to_umap(al_map_keys(blkidx), blkidx, AlMap{}); })
  );
}

/// Populate an identity lexical environment and reserved-name set from a function's SSA parameter specs.
[[nodiscard]] AlVal xa_air_l_seed_param_env(auto params, auto env, auto used) {
  if (al_is_null(params)) {
    return al_cons(env, used);
  } else {
    const auto nm = al_nth(int64_t{0}, al_head(params));
    return xa_air_l_seed_param_env(al_tail(params), al_put(env, nm, nm), al_put(used, nm, true));
  }
}

/// Check whether a guard-kind list contains at least one non-nil runtime check.
[[nodiscard]] AlVal xa_air_l_has_nonnil_p(auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (!al_is_null(al_head(xs))) {
    return true;
  } else {
    return xa_air_l_has_nonnil_p(al_tail(xs));
  }
}

/// Emit `h.check` instructions in the entry block for each typed parameter guard, passing checked SSA
/// values into `body_0`. A descriptor with no single AIR kind (the `int` union) lowers to the same
/// short-circuiting member chain a return guard uses, trapping `type` when no member accepts the value.
[[nodiscard]] AlVal xa_air_l_emit_param_guards_loop(auto params, auto pguards, auto st, auto arg_acc) {
  if (al_is_null(params)) {
    return al_cons(al_reverse(arg_acc), st);
  } else {
    const auto pnm = al_nth(int64_t{0}, al_head(params));
    const auto gk = xa_air_l_gk_expand(al_head(pguards));
    if (al_is_null(gk)) {
      return xa_air_l_emit_param_guards_loop(
        al_tail(params),
        al_tail(pguards),
        st,
        al_cons(pnm, arg_acc)
      );
    } else if (al_is_str(gk)) {
      const auto r = xa_air_l_emit1(
        al_cat(pnm, "_g"),
        "val",
        "h.check",
        al_list(al_list(al_sym("imm-kind"), gk), al_list(al_sym("var"), pnm)),
        st
      );
      return xa_air_l_emit_param_guards_loop(
        al_tail(params),
        al_tail(pguards),
        al_tail(r),
        al_cons(al_head(r), arg_acc)
      );
    } else {
      const auto r = xa_air_l_emit_one_retguard_nonopt(pnm, gk, st);
      return xa_air_l_emit_param_guards_loop(
        al_tail(params),
        al_tail(pguards),
        al_tail(r),
        al_cons(al_head(r), arg_acc)
      );
    }
  }
}

/// Map original parameter names to post-guard `body_0` SSA parameter names and construct `body_0`'s
/// block-parameter specs.
[[nodiscard]] AlVal xa_air_l_bind_body_params_loop(auto params, auto bnames, auto env, auto bparams_acc) {
  if (al_is_null(params)) {
    return al_cons(env, al_reverse(bparams_acc));
  } else {
    const auto pnm = al_nth(int64_t{0}, al_head(params));
    const auto bnm = al_head(bnames);
    return xa_air_l_bind_body_params_loop(
      al_tail(params),
      al_tail(bnames),
      xa_sb_put(pnm, bnm, env),
      al_cons(al_list(bnm, "val", nullptr), bparams_acc)
    );
  }
}

/// True when some parameter carries an imported `f64` fact (a closed-world elided guard); such a function keeps a
/// separate `body_0` self-tail-call header so the loop-carried f64 stays an unboxable block parameter.
[[nodiscard]] AlVal xa_air_l_params_have_facts_p(auto params) {
  if (al_is_null(params)) {
    return nullptr;
  } else if (al_truthy(xa_air_v_in_list_p(al_list("kind", "f64"), al_nth(int64_t{2}, al_head(params))))) {
    return true;
  } else {
    return xa_air_l_params_have_facts_p(al_tail(params));
  }
}

/// Copy each function parameter's imported facts (closed-world elided guards) onto the matching `body_0` parameter.
[[nodiscard]] AlVal xa_air_l_copy_param_facts(auto bparams, auto params, auto acc) {
  if (al_is_null(bparams)) {
    return al_reverse(acc);
  } else {
    const auto bp = al_head(bparams);
    const auto pf = al_if(al_is_pair(params), [&]() { return al_nth(int64_t{2}, al_head(params)); }, [&]() { return nullptr; });
    return xa_air_l_copy_param_facts(
      al_tail(bparams),
      al_if(al_is_pair(params), [&]() { return al_tail(params); }, [&]() { return nullptr; }),
      al_cons(al_if(al_is_null(pf), [&]() { return bp; }, [&]() { return al_list(al_nth(int64_t{0}, bp), al_nth(int64_t{1}, bp), pf); }), acc)
    );
  }
}

/// Parameter specs with each raw-`f64` position (per `ptys`) retyped `f64` (facts dropped: the value is raw).
[[nodiscard]] AlVal xa_air_l_rcc_param_specs(auto params, auto ptys, auto acc) {
  if (al_is_null(params)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(params);
    return xa_air_l_rcc_param_specs(
      al_tail(params),
      al_if(al_is_pair(ptys), [&]() { return al_tail(ptys); }, [&]() { return nullptr; }),
      al_cons(al_if((al_is_pair(ptys) && al_equal(al_head(ptys), "f64")), [&]() { return al_list(al_nth(int64_t{0}, p), "f64", nullptr); }, [&]() { return p; }), acc)
    );
  }
}

/// `body_0` parameter specs under the original `bp_*` names (the bound names differ for raw positions).
[[nodiscard]] AlVal xa_air_l_rcc_bp_specs(auto bpnames, auto bspecs, auto acc) {
  if (al_is_null(bpnames)) {
    return al_reverse(acc);
  } else {
    return xa_air_l_rcc_bp_specs(
      al_tail(bpnames),
      al_if(al_is_pair(bspecs), [&]() { return al_tail(bspecs); }, [&]() { return nullptr; }),
      al_cons(al_list(
        al_head(bpnames),
        "val",
        al_if(al_is_pair(bspecs), [&]() { return al_nth(int64_t{2}, al_head(bspecs)); }, [&]() { return nullptr; })
      ), acc)
    );
  }
}

/// Names the body binds to `body_0` parameters: a fresh `pb_*` box name for each raw-`f64` position, else the
/// parameter itself. Returns `(names . st)`.
[[nodiscard]] AlVal xa_air_l_rcc_box_names(auto bpnames, auto ptys, auto st, auto acc) {
  if (al_is_null(bpnames)) {
    return al_cons(al_reverse(acc), st);
  } else if (al_is_pair(ptys) && al_equal(al_head(ptys), "f64")) {
    const auto r = xa_air_l_fresh_val("pb_", st);
    return xa_air_l_rcc_box_names(
      al_tail(bpnames),
      al_tail(ptys),
      al_tail(r),
      al_cons(al_head(r), acc)
    );
  } else {
    return xa_air_l_rcc_box_names(
      al_tail(bpnames),
      al_if(al_is_pair(ptys), [&]() { return al_tail(ptys); }, [&]() { return nullptr; }),
      st,
      al_cons(al_head(bpnames), acc)
    );
  }
}

/// Box each raw-`f64` `body_0` parameter into its bound name at the top of `body_0` (a known boxed f64).
[[nodiscard]] AlVal xa_air_l_rcc_emit_boxes(auto bpnames, auto bxnames, auto ptys, auto st) {
  if (al_is_null(bpnames)) {
    return st;
  } else if (al_is_pair(ptys) && al_equal(al_head(ptys), "f64")) {
    return xa_air_l_rcc_emit_boxes(
      al_tail(bpnames),
      al_tail(bxnames),
      al_tail(ptys),
      xa_air_l_emit_inst(
        xa_air_mk_inst(
          al_list(al_list(al_head(bxnames), "val")),
          "h.f64.box",
          al_list(al_list(al_sym("var"), al_head(bpnames))),
          al_list(al_list("kind", "f64")),
          nullptr,
          nullptr
        ),
        st
      )
    );
  } else {
    return xa_air_l_rcc_emit_boxes(
      al_tail(bpnames),
      al_tail(bxnames),
      al_if(al_is_pair(ptys), [&]() { return al_tail(ptys); }, [&]() { return nullptr; }),
      st
    );
  }
}

/// Convert call arguments to a callee's representations: `h.f64.unbox` each raw-`f64` position. Returns
/// `(arg-operands . st)`.
[[nodiscard]] AlVal xa_air_l_rcc_conv_args(auto vnames, auto ptys, auto st, auto acc) {
  if (al_is_null(vnames)) {
    return al_cons(al_reverse(acc), st);
  } else if (al_is_pair(ptys) && al_equal(al_head(ptys), "f64")) {
    const auto r = xa_air_l_emit1(
      "ua",
      "f64",
      "h.f64.unbox",
      al_list(al_list(al_sym("var"), al_head(vnames))),
      st
    );
    return xa_air_l_rcc_conv_args(
      al_tail(vnames),
      al_tail(ptys),
      al_tail(r),
      al_cons(al_list(al_sym("var"), al_head(r)), acc)
    );
  } else {
    return xa_air_l_rcc_conv_args(
      al_tail(vnames),
      al_if(al_is_pair(ptys), [&]() { return al_tail(ptys); }, [&]() { return nullptr; }),
      st,
      al_cons(al_list(al_sym("var"), al_head(vnames)), acc)
    );
  }
}

/// Return representation of the function being lowered ("f64" for a raw `f64` return, else "val").
[[nodiscard]] AlVal xa_air_l_rcc_cur_rty(auto st) {
  const auto rcc = xa_air_l_rcc_of(xa_air_l_st_fn(st), xa_air_l_st_fnsigs(st));
  if (al_is_null(rcc)) {
    return "val";
  } else {
    return al_tail(rcc);
  }
}

/// Populate reserved SSA parameter-name set using in-place `!map` without allocating an unused identity env map.
// local
// !unique: used: !map, -> !map
[[nodiscard]] AlMap xa_air_l_seed_param_used(auto params, AlMap used) {
  if (al_is_null(params)) {
    return used;
  } else {
    return xa_air_l_seed_param_used(al_tail(params), al_put(used, al_head(al_head(params)), true));
  }
}

/// Lower one top-level function definition into a complete AIR-H function record, including parameter
/// guards, body lowering, and block finalization.
[[nodiscard]] AlVal xa_air_l_lower_def(auto def_item, auto st) {
  const auto fname = al_nth(int64_t{0}, def_item);
  const auto params = al_nth(int64_t{1}, def_item);
  const auto retcnt = al_nth(int64_t{2}, def_item);
  const auto caps = al_nth(int64_t{3}, def_item);
  const auto body = al_nth(int64_t{4}, def_item);
  const auto is_main = al_nth(int64_t{5}, def_item);
  const auto pguards = al_nth(int64_t{6}, def_item);
  const auto rguards = al_nth(int64_t{7}, def_item);
  const auto raw_pnames = al_nth(int64_t{9}, def_item);
  const auto dlen = xa_list_len(def_item);
  const auto plen = xa_list_len(params);
  const auto fbip_pnames = al_if((dlen > int64_t{10}), [&]() { return al_nth(int64_t{10}, def_item); }, [&]() { return nullptr; });
  const auto kst = al_if((dlen > int64_t{11}), [&]() { return al_nth(int64_t{11}, def_item); }, [&]() { return nullptr; });
  if (plen > int64_t{1030}) {
    return al_cons(xa_air_err(al_cat("air-lower: Too many function parameters (max 1030) in ", fname)), st);
  } else if (retcnt > int64_t{8}) {
    return al_cons(xa_air_err("values: more than 8 return values not supported"), st);
  } else {
    const auto rcc = xa_air_l_rcc_of(fname, xa_air_l_st_fnsigs(st));
    const auto ptys = al_if(al_is_null(rcc), [&]() { return nullptr; }, [&]() { return al_head(rcc); });
    const auto raw_p = xa_air_l_rcc_any_f64_p(ptys);
    const auto eparams = al_if(al_truthy(raw_p), [&]() { return xa_air_l_rcc_param_specs(params, ptys, nullptr); }, [&]() { return params; });
    const auto has_pguards = xa_air_l_has_nonnil_p(pguards);
    const auto use_body0 = al_or(
      has_pguards,
      [&]() -> AlVal {
        return al_or(raw_p, [&]() -> AlVal { return xa_air_l_params_have_facts_p(params); });
      }
    );
    const auto self_tgt = (al_truthy(use_body0) ? "body_0" : "entry");
    const auto sqm = al_get(xa_air_l_st_fnsigs(st), int64_t{0});
    const auto sqh = al_if(al_is_map(sqm), [&]() { return xa_sb_get_val(fname, sqm); }, [&]() { return nullptr; });
    const auto sq = [&]() -> AlVal {
      if (al_eq(sqh, true)) {
        return nullptr;
      } else if (!al_is_null(sqh)) {
        return sqh;
      } else {
        return xa_air_l_scan_setq_names(body);
      }
    }();
    const auto root = xa_air_l_dual_root(fname, xa_air_l_st_fnsigs(st));
    const auto s1 = xa_air_l_s1_plan(root, body, params, raw_pnames, ptys, sq, is_main);
    const auto used0 = xa_air_l_seed_param_used(params, {});
    const auto st0 = xa_air_l_st_reset_fn(
      st,
      fname,
      plen,
      retcnt,
      used0,
      caps,
      rguards,
      self_tgt,
      al_if(al_truthy(has_pguards), [&]() { return pguards; }, [&]() { return nullptr; })
    );
    const auto st0b = xa_air_l_st_set_opts(st0, xa_air_l_st_pureclop(st0), is_main, sq, root);
    const auto st0a = al_if((dlen > int64_t{13}), [&]() { return xa_air_l_st_set_dbg(st0b, al_nth(int64_t{13}, def_item)); }, [&]() { return st0b; });
    const auto st_ent = xa_air_l_open_blk("entry", eparams, nullptr, st0a);
    const auto prep = [&]() -> AlVal {
      if (!al_truthy(use_body0)) {
        const auto eu = xa_air_l_seed_param_env_mut(params, raw_pnames, AlMap{}, used0, st_ent);
        return al_cons(al_nth(int64_t{0}, eu), al_nth(int64_t{2}, eu));
      } else {
        const auto gr = xa_air_l_emit_param_guards_loop(params, pguards, st_ent, nullptr);
        const auto gvars = al_head(gr);
        const auto st1 = xa_air_l_close_blk(
          xa_air_mk_term(
            "jump",
            al_list(al_list(al_sym("blk-ref"), "body_0", xa_air_l_map_vars(gvars, nullptr))),
            nullptr,
            nullptr
          ),
          al_tail(gr)
        );
        const auto bvr = xa_air_l_fresh_vals_loop("bp_", plen, st1, nullptr);
        const auto bpnames = al_head(bvr);
        const auto bxr = al_if(al_truthy(raw_p), [&]() { return xa_air_l_rcc_box_names(bpnames, ptys, al_tail(bvr), nullptr); }, [&]() { return al_cons(bpnames, al_tail(bvr)); });
        const auto st2 = al_tail(bxr);
        const auto bb = xa_air_l_bind_body_params_mut(raw_pnames, al_head(bxr), AlMap{}, nullptr, st2);
        const auto bspecs = xa_air_l_copy_param_facts(al_nth(int64_t{1}, bb), params, nullptr);
        const auto st3 = xa_air_l_open_blk(
          "body_0",
          al_if(al_truthy(raw_p), [&]() { return xa_air_l_rcc_param_specs(xa_air_l_rcc_bp_specs(bpnames, bspecs, nullptr), ptys, nullptr); }, [&]() { return bspecs; }),
          nullptr,
          al_nth(int64_t{2}, bb)
        );
        const auto st4 = al_if(al_truthy(raw_p), [&]() { return xa_air_l_rcc_emit_boxes(bpnames, al_head(bxr), ptys, st3); }, [&]() { return st3; });
        return al_cons(al_nth(int64_t{0}, bb), st4);
      }
    }();
    const auto st_body = [&]() -> AlVal {
      if (al_is_null(fbip_pnames) && al_is_null(kst)) {
        return al_tail(prep);
      } else {
        const auto env0 = al_head(prep);
        const auto rm = al_if(al_is_null(al_nth(int64_t{0}, fbip_pnames)), [&]() { return nullptr; }, [&]() { return xa_air_l_fbip_bind_map(al_nth(int64_t{0}, fbip_pnames), env0, AlMap{}); });
        const auto mm = al_if(al_is_null(al_nth(int64_t{1}, fbip_pnames)), [&]() { return nullptr; }, [&]() { return xa_air_l_fbip_bind_map(al_nth(int64_t{1}, fbip_pnames), env0, AlMap{}); });
        const auto km = al_if(al_is_null(kst), [&]() { return nullptr; }, [&]() { return xa_air_l_known_struct_map(kst, env0, AlMap{}); });
        const auto um = al_if(al_is_null(kst), [&]() { return nullptr; }, [&]() { return xa_air_l_uniq_param_map(kst, env0, AlMap{}); });
        return xa_air_l_st_set_fbip(
          al_tail(prep),
          al_list(rm, mm, km, um, nullptr, xa_air_l_nth_or_nil(fbip_pnames, int64_t{2}))
        );
      }
    }();
    const auto res = xa_air_l_eval_seq(
      al_if(al_is_null(s1), [&]() { return body; }, [&]() { return al_head(s1); }),
      al_head(prep),
      true,
      xa_air_l_retcnt_capacity(retcnt),
      nullptr,
      al_if(al_is_null(s1), [&]() { return st_body; }, [&]() { return xa_air_l_st_set_self1(st_body, al_tail(s1)); })
    );
    const auto vres = al_head(res);
    const auto st2 = al_tail(res);
    if (al_eq(al_head(vres), al_sym("err"))) {
      return al_cons(xa_air_err(al_nth(int64_t{1}, vres)), st2);
    } else {
      const auto raw_blks = xa_air_l_s1_mark_hdr(al_reverse(xa_air_l_st_fblks(st2)), xa_air_l_st_self1(st2));
      const auto bi = xa_air_l_build_blks_loop(
        raw_blks,
        int64_t{0},
        xa_air_l_st_loophdr(st2),
        self_tgt,
        nullptr,
        AlMap{},
        nullptr,
        int64_t{0},
        AlMap{}
      );
      const auto rets = al_if(((!al_is_null(rcc)) && al_equal(al_tail(rcc), "f64")), [&]() { return al_list("f64"); }, [&]() { return xa_air_l_n_vals(xa_air_l_retcnt_capacity(retcnt), nullptr); });
      const auto final_caps = al_if(al_truthy(is_main), [&]() { return xa_air_l_st_rcaps(st2); }, [&]() { return caps; });
      const auto fn = xa_air_mk_fn(
        fname,
        eparams,
        rets,
        int64_t{0},
        final_caps,
        xa_air_list_to_vec(al_nth(int64_t{0}, bi)),
        al_nth(int64_t{1}, bi),
        al_nth(int64_t{2}, bi),
        al_nth(int64_t{3}, bi),
        xa_dws_l_attach_locals(
          st2,
          xa_air_w13b_def_attrs(
            fname,
            xa_air_l_st_fnsigs(st),
            xa_air_l_def_fn_attrs(def_item, retcnt)
          )
        )
      );
      return al_cons(xa_air_ok(fn), st2);
    }
  }
}

/// Function attributes of a lowered definition: `var-results` for a callee-forwarded return arity, and `loop-opt`
/// (plus `no-loop-vec` for a `'no-vec` mark, `acr-preempt` under preemptive ACR) when `-O2` marked field 14.
[[nodiscard]] AlVal xa_air_l_def_fn_attrs(auto def_item, auto retcnt) {
  const auto tag = al_if((xa_list_len(def_item) > int64_t{14}), [&]() { return al_nth(int64_t{14}, def_item); }, [&]() { return nullptr; });
  const auto fast = (al_is_pair(tag) && al_eq(al_head(tag), al_sym("fp-contract-fast")));
  const auto lo1 = al_if(al_truthy(fast), [&]() { return al_tail(tag); }, [&]() { return tag; });
  const auto sz = (al_is_pair(lo1) && al_eq(al_head(lo1), al_sym("size")));
  const auto lo = al_if(al_truthy(sz), [&]() { return al_tail(lo1); }, [&]() { return lo1; });
  const auto a0 = [&]() -> AlVal {
    if (al_eq(lo, al_sym("no-vec"))) {
      return al_list("loop-opt", "no-loop-vec");
    } else if (al_eq(lo, al_sym("acr-preempt"))) {
      return al_list("loop-opt", "acr-preempt");
    } else if (!al_is_null(lo)) {
      return al_list("loop-opt");
    } else {
      return nullptr;
    }
  }();
  const auto a1 = al_if(al_truthy(sz), [&]() { return al_cons("opt-size", a0); }, [&]() { return a0; });
  const auto a = al_if(al_truthy(fast), [&]() { return al_cons("fp-contract-fast", a1); }, [&]() { return a1; });
  if (retcnt < int64_t{0}) {
    return al_cons("var-results", a);
  } else {
    return a;
  }
}

/// Lower all top-level module definitions in order, appending any lifted lambda functions and finalized
/// module data entries.
[[nodiscard]] AlVal xa_air_l_lower_defs_loop(auto defs, auto st, auto acc) {
  if (al_is_null(defs)) {
    const auto lifted = al_reverse(xa_air_l_st_lifted(st));
    const auto all_fns = xa_append_fast(al_reverse(acc), lifted);
    return xa_air_ok(al_cons(all_fns, al_reverse(xa_air_l_st_datarev(st))));
  } else {
    const auto r = xa_air_l_lower_def(al_head(defs), st);
    const auto fres = al_head(r);
    const auto st1 = al_tail(r);
    if (al_truthy(xa_air_err_p(fres))) {
      return fres;
    } else {
      return xa_air_l_lower_defs_loop(al_tail(defs), st1, al_cons(al_tail(fres), acc));
    }
  }
}

/// True for the failure arm every synthesized parameter guard ends in.
[[nodiscard]] AlVal xa_air_l_s1_err_p(auto e) {
  return al_equal(e, al_list(al_sym("__xa_b_error"), "Runtime type error\n"));
}

/// Push the initializer of each `(name init)` binding of a synthesized guard `let` onto worklist `stk`.
[[nodiscard]] AlVal xa_air_l_s1_push_binds(auto bs, auto stk) {
  if (!al_is_pair(bs)) {
    return stk;
  } else if (al_is_pair(al_head(bs)) && al_is_pair(al_tail(al_head(bs)))) {
    return xa_air_l_s1_push_binds(al_tail(bs), al_cons(al_nth(int64_t{1}, al_head(bs)), stk));
  } else {
    return xa_air_l_s1_push_binds(al_tail(bs), stk);
  }
}

/// True when every call head in the guard expressions of worklist `stk` is a synthesized guard operator (a
/// `xa-air-l-cmod-guard-reserved-names` entry other than `__xa_b_error`, or a unit record predicate `__xa_recg_*`), so the
/// guards are pure tests of their operands that may be skipped for unchanged operands.
[[nodiscard]] AlVal xa_air_l_s1_pure_p(auto stk) {
  if (al_is_null(stk)) {
    return true;
  } else if (!al_is_pair(al_head(stk))) {
    return xa_air_l_s1_pure_p(al_tail(stk));
  } else {
    const auto e = al_head(stk);
    const auto hd = al_head(e);
    const auto hn = al_if((al_is_sym(hd) && (!al_is_null(hd))), [&]() { return al_str(hd); }, [&]() { return ""; });
    if (!al_truthy(xa_air_proper_list_p(e))) {
      return nullptr;
    } else if (al_equal(hn, "quote")) {
      return xa_air_l_s1_pure_p(al_tail(stk));
    } else if (al_equal(hn, "let")) {
      if (al_is_pair(al_tail(e))) {
        return xa_air_l_s1_pure_p(
          xa_air_l_s1_push_binds(
            al_nth(int64_t{1}, e),
            xa_append_fast(al_tail(al_tail(e)), al_tail(stk))
          )
        );
      } else {
        return nullptr;
      }
    } else if (al_equal(hn, "") || al_equal(hn, "__xa_b_error")) {
      return nullptr;
    } else if (al_truthy(xa_air_l_cmod_in_str_list_p(hn, xa_air_l_cmod_guard_reserved_names())) ||
      ((al_len(hn) > int64_t{10}) && al_equal(al_sub(hn, int64_t{0}, int64_t{10}), "__xa_recg_"))) {
      return xa_air_l_s1_pure_p(xa_append_fast(al_tail(e), al_tail(stk)));
    } else {
      return nullptr;
    }
  }
}

/// True when symbol `sym` occurs anywhere in the trees of worklist `stk`.
[[nodiscard]] AlVal xa_air_l_s1_mentions_p(auto stk, auto sym) {
  if (al_is_null(stk)) {
    return nullptr;
  } else if (al_eq(al_head(stk), sym)) {
    return true;
  } else if (al_is_pair(al_head(stk))) {
    return xa_air_l_s1_mentions_p(
      al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))),
      sym
    );
  } else {
    return xa_air_l_s1_mentions_p(al_tail(stk), sym);
  }
}

/// Peel the synthesized guard chain off a body form: `(guards-outermost-first . core)`.
[[nodiscard]] AlVal xa_air_l_s1_peel(auto e, auto acc) {
  if (al_is_pair(e) &&
    al_truthy(xa_air_proper_list_p(e)) &&
    (xa_list_len(e) == int64_t{4}) &&
    al_eq(al_head(e), al_sym("if")) &&
    al_truthy(xa_air_l_s1_err_p(al_nth(int64_t{3}, e)))) {
    return xa_air_l_s1_peel(al_nth(int64_t{2}, e), al_cons(al_nth(int64_t{1}, e), acc));
  } else {
    return al_cons(al_reverse(acc), e);
  }
}

/// Rewrap guards (innermost first) around `core` exactly as the parameter guard synthesis nests them.
[[nodiscard]] AlVal xa_air_l_s1_wrap(auto rgs, auto core) {
  if (al_is_null(rgs)) {
    return core;
  } else {
    return xa_air_l_s1_wrap(
      al_tail(rgs),
      al_list(
        al_sym("if"),
        al_head(rgs),
        core,
        al_list(al_sym("__xa_b_error"), "Runtime type error\n")
      )
    );
  }
}

/// Per-parameter flags: the parameter's name occurs in some guard.
[[nodiscard]] AlVal xa_air_l_s1_mask(auto names, auto gs, auto acc) {
  if (al_is_null(names)) {
    return al_reverse(acc);
  } else {
    return xa_air_l_s1_mask(
      al_tail(names),
      gs,
      al_cons(xa_air_l_s1_mentions_p(gs, al_sym(al_head(names))), acc)
    );
  }
}

/// Elements of `xs` at the positions `mask` leaves unset (`xs` may be shorter: missing elements read as nil).
[[nodiscard]] AlVal xa_air_l_s1_pick(auto xs, auto mask, auto acc) {
  if (al_is_null(mask)) {
    return al_reverse(acc);
  } else if (al_truthy(al_head(mask))) {
    return xa_air_l_s1_pick(
      al_if(al_is_pair(xs), [&]() { return al_tail(xs); }, [&]() { return nullptr; }),
      al_tail(mask),
      acc
    );
  } else {
    return xa_air_l_s1_pick(
      al_if(al_is_pair(xs), [&]() { return al_tail(xs); }, [&]() { return nullptr; }),
      al_tail(mask),
      al_cons(al_if(al_is_pair(xs), [&]() { return al_head(xs); }, [&]() { return nullptr; }), acc)
    );
  }
}

/// Source names of a definition's parameters (the environment keys): the raw names when complete, else the SSA names.
[[nodiscard]] AlVal xa_air_l_s1_names(auto params, auto raw_pnames) {
  if (al_is_pair(raw_pnames) && (xa_list_len(raw_pnames) == xa_list_len(params))) {
    return raw_pnames;
  } else {
    return xa_air_l_s1_col(params, int64_t{0}, nullptr);
  }
}

/// Column `i` of a list of parameter specs `(name type facts)` (nil where absent).
[[nodiscard]] AlVal xa_air_l_s1_col(auto ps, auto i, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    return xa_air_l_s1_col(al_tail(ps), i, al_cons(xa_air_l_nth_or_nil(al_head(ps), i), acc));
  }
}

/// Self-tail guard-bypass plan of a definition, or nil: `(new-body . plan)`, where the new body is the guard chain around
/// `(__xa_self_hdr core)` and the plan is `(self1 gmask names ptys pfacts label gvals used)` with the header label, the
/// guarded SSA values and the use flag filled in during lowering. Needs a single-form guarded body that mentions the
/// definition's name, pure guards, and no `__xa_setq` (no threaded mutable variables).
[[nodiscard]] AlVal xa_air_l_s1_plan(auto fname, auto body, auto params, auto raw_pnames, auto ptys, auto sq, auto is_main) {
  if (al_truthy(is_main) ||
    (!(al_is_null(sq) || (al_len(sq) == int64_t{0}))) ||
    (!al_is_pair(body)) ||
    (!al_is_null(al_tail(body)))) {
    return nullptr;
  } else {
    const auto pc = xa_air_l_s1_peel(al_head(body), nullptr);
    const auto gs = al_head(pc);
    const auto names = xa_air_l_s1_names(params, raw_pnames);
    const auto gmask = al_if(al_is_null(gs), [&]() { return nullptr; }, [&]() { return xa_air_l_s1_mask(names, gs, nullptr); });
    if (al_is_null(gs) ||
      (!al_truthy(xa_air_l_has_nonnil_p(gmask))) ||
      (!al_truthy(xa_air_l_s1_pure_p(gs))) ||
      (!(al_truthy(xa_air_l_s1_mentions_p(al_list(al_tail(pc)), al_sym(fname)))))) {
      return nullptr;
    } else {
      return al_cons(al_list(xa_air_l_s1_wrap(al_reverse(gs), al_list(al_sym("__xa_self_hdr"), al_tail(pc)))), al_list(
        al_sym("self1"),
        gmask,
        names,
        ptys,
        xa_air_l_s1_col(params, int64_t{2}, nullptr),
        nullptr,
        nullptr,
        nullptr
      ));
    }
  }
}

/// SSA values the environment binds to `names`, or `'bad` when one is unbound or a mutable cell.
[[nodiscard]] AlVal xa_air_l_s1_env_vals(auto names, auto env, auto acc) {
  if (al_is_null(names)) {
    return al_reverse(acc);
  } else {
    const auto v = xa_sb_get_val(al_head(names), env);
    if (al_is_str(v)) {
      return xa_air_l_s1_env_vals(al_tail(names), env, al_cons(v, acc));
    } else {
      return al_sym("bad");
    }
  }
}

/// `s1_*` block parameter specs: raw `f64` positions typed `f64`, the others `val` with the parameter's imported facts.
[[nodiscard]] AlVal xa_air_l_s1_specs(auto names, auto ptys, auto facts, auto acc) {
  if (al_is_null(names)) {
    return al_reverse(acc);
  } else {
    return xa_air_l_s1_specs(
      al_tail(names),
      al_if(al_is_pair(ptys), [&]() { return al_tail(ptys); }, [&]() { return nullptr; }),
      al_if(al_is_pair(facts), [&]() { return al_tail(facts); }, [&]() { return nullptr; }),
      al_cons([&]() -> AlVal {
        if (al_is_pair(ptys) && al_equal(al_head(ptys), "f64")) {
          return al_list(al_head(names), "f64", nullptr);
        } else {
          return al_list(
            al_head(names),
            "val",
            al_if(al_is_pair(facts), [&]() { return al_head(facts); }, [&]() { return nullptr; })
          );
        }
      }(), acc)
    );
  }
}

/// Carry the known-struct entries of SSA value `v` (`xa-air-l-known-struct-map`) onto `nv`.
[[nodiscard]] AlVal xa_air_l_s1_km_copy(auto v, auto nv, auto st) {
  const auto km = xa_air_l_nth_or_nil(xa_air_l_st_fbip(st), int64_t{2});
  const auto hit = al_if(al_is_null(km), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(v, km); });
  return xa_vlin_sv_copy_vs(
    v,
    nv,
    xa_air_l_sacc_copy(
      v,
      nv,
      al_if(al_is_null(hit), [&]() { return st; }, [&]() { return xa_air_l_st_set_fbip_at(st, int64_t{2}, xa_sb_put(nv, hit, km)); })
    )
  );
}

/// Carry every ownership and known-struct fact of the unguarded parameters' incoming values onto the header's values:
/// the header receives exactly the values `body_0` receives (the same calls feed both), so the facts hold there too.
[[nodiscard]] AlVal xa_air_l_s1_own_copy(auto names, auto olds, auto news, auto st) {
  if (al_is_null(names) || al_is_null(olds) || al_is_null(news)) {
    return st;
  } else {
    return xa_air_l_s1_own_copy(
      al_tail(names),
      al_tail(olds),
      al_tail(news),
      xa_air_l_s1_km_copy(
        al_head(olds),
        al_head(news),
        xa_air_l_refine_own_copy(al_head(names), al_head(olds), al_head(news), st)
      )
    );
  }
}

/// Environment with each name rebound to its new SSA value.
[[nodiscard]] AlVal xa_air_l_s1_rebind(auto names, auto news, auto env) {
  if (al_is_null(names) || al_is_null(news)) {
    return env;
  } else {
    return xa_air_l_s1_rebind(
      al_tail(names),
      al_tail(news),
      xa_sb_put(al_head(names), al_head(news), env)
    );
  }
}

/// Lower the `(__xa_self_hdr core)` marker: jump to a fresh `s1_*` header taking the unguarded parameters (raw `f64` ones
/// unboxed, as `body_0` takes them), rebind those, record the guarded parameters' SSA values in the plan, and lower `core`
/// in tail position there. Without an installed plan, outside a constant-stack tail position, or for a second marker,
/// `core` lowers in place.
[[nodiscard]] AlVal xa_air_l_s1_open(auto x, auto env, auto in_tail, auto want_mv, auto kstk, auto st) {
  const auto plan = xa_air_l_st_self1(st);
  const auto vals = al_if(al_is_null(plan), [&]() { return al_sym("bad"); }, [&]() { return xa_air_l_s1_env_vals(al_nth(int64_t{2}, plan), env, nullptr); });
  if (al_eq(vals, al_sym("bad")) ||
    (!al_truthy(in_tail)) ||
    (xa_air_l_st_adepth(st) > int64_t{0}) ||
    (!al_is_null(xa_air_l_st_cstack(st))) ||
    (!(al_is_null(al_nth(int64_t{5}, plan))))) {
    return xa_air_l_eval(x, env, in_tail, want_mv, kstk, st);
  } else {
    const auto gm = al_nth(int64_t{1}, plan);
    const auto ngv = xa_air_l_s1_pick(vals, gm, nullptr);
    const auto ngt = xa_air_l_s1_pick(al_nth(int64_t{3}, plan), gm, nullptr);
    const auto ngn = xa_air_l_s1_pick(al_nth(int64_t{2}, plan), gm, nullptr);
    const auto cr = xa_air_l_rcc_conv_args(ngv, ngt, st, nullptr);
    const auto br = xa_air_l_fresh_blk("s1_", al_tail(cr));
    const auto st1 = xa_air_l_close_blk(
      xa_air_mk_term(
        "jump",
        al_list(al_list(al_sym("blk-ref"), al_head(br), al_head(cr))),
        nullptr,
        nullptr
      ),
      al_tail(br)
    );
    const auto pr = xa_air_l_fresh_vals_loop("s1p_", xa_list_len(ngv), st1, nullptr);
    const auto bxr = xa_air_l_rcc_box_names(al_head(pr), ngt, al_tail(pr), nullptr);
    const auto st2 = xa_air_l_open_blk(
      al_head(br),
      xa_air_l_s1_specs(
        al_head(pr),
        ngt,
        xa_air_l_s1_pick(al_nth(int64_t{4}, plan), gm, nullptr),
        nullptr
      ),
      nullptr,
      al_tail(bxr)
    );
    const auto st3 = xa_air_l_s1_own_copy(
      ngn,
      ngv,
      al_head(bxr),
      xa_air_l_rcc_emit_boxes(al_head(pr), al_head(bxr), ngt, st2)
    );
    const auto gvals = xa_air_l_s1_pick_set(vals, gm, nullptr);
    return xa_air_l_eval(
      x,
      xa_air_l_s1_rebind(ngn, al_head(bxr), env),
      in_tail,
      want_mv,
      kstk,
      xa_air_l_st_set_self1(
        st3,
        al_list(
          al_sym("self1"),
          gm,
          al_nth(int64_t{2}, plan),
          al_nth(int64_t{3}, plan),
          al_nth(int64_t{4}, plan),
          al_head(br),
          gvals,
          nullptr
        )
      )
    );
  }
}

/// Elements of `xs` at the positions `mask` sets, nil at the others.
[[nodiscard]] AlVal xa_air_l_s1_pick_set(auto xs, auto mask, auto acc) {
  if (al_is_null(mask)) {
    return al_reverse(acc);
  } else {
    return xa_air_l_s1_pick_set(
      al_if(al_is_pair(xs), [&]() { return al_tail(xs); }, [&]() { return nullptr; }),
      al_tail(mask),
      al_cons(al_if((al_truthy(al_head(mask)) && al_is_pair(xs)), [&]() { return al_head(xs); }, [&]() { return nullptr; }), acc)
    );
  }
}

/// True when the argument SSA names `vnames` repeat the recorded guarded values at every guarded position.
[[nodiscard]] AlVal xa_air_l_s1_verbatim_p(auto vnames, auto gvals, auto mask) {
  if (al_is_null(mask)) {
    return true;
  } else if (!al_is_pair(vnames)) {
    return nullptr;
  } else if (al_truthy(al_head(mask)) &&
    (!(al_is_str(al_head(vnames)) && al_equal(al_head(vnames), al_head(gvals))))) {
    return nullptr;
  } else {
    return xa_air_l_s1_verbatim_p(
      al_tail(vnames),
      al_if(al_is_pair(gvals), [&]() { return al_tail(gvals); }, [&]() { return nullptr; }),
      al_tail(mask)
    );
  }
}

/// Close a self tail call: a jump to the plan's `s1_*` header with only the unguarded (converted) arguments when every
/// guarded argument is the value that passed the guards, else the ordinary back edge to `self-tgt` with all arguments.
[[nodiscard]] AlVal xa_air_l_s1_self_jump(auto vnames, auto cvargs, auto self_tgt, auto st) {
  const auto plan = xa_air_l_st_self1(st);
  if ((!al_is_null(plan)) &&
    al_is_str(al_nth(int64_t{5}, plan)) &&
    al_truthy(xa_air_l_s1_verbatim_p(vnames, al_nth(int64_t{6}, plan), al_nth(int64_t{1}, plan)))) {
    return xa_air_l_close_blk(
      xa_air_mk_term(
        "jump",
        al_list(
          al_list(
            al_sym("blk-ref"),
            al_nth(int64_t{5}, plan),
            xa_air_l_s1_pick(cvargs, al_nth(int64_t{1}, plan), nullptr)
          )
        ),
        nullptr,
        nullptr
      ),
      xa_air_l_st_set_self1(
        st,
        xa_append_fast(xa_air_l_cw_first_n(plan, int64_t{7}, nullptr), al_list(true))
      )
    );
  } else {
    return xa_air_l_close_blk(
      xa_air_mk_term(
        "jump",
        al_list(al_list(al_sym("blk-ref"), self_tgt, cvargs)),
        nullptr,
        nullptr
      ),
      xa_air_l_st_set_loophdr(st)
    );
  }
}

/// Raw blocks with `loop-header` added to the plan's `s1_*` header once some self tail call jumped to it.
[[nodiscard]] AlVal xa_air_l_s1_mark_hdr(auto raw_blks, auto plan) {
  if (al_is_null(plan) || (!(al_truthy(al_nth(int64_t{7}, plan))))) {
    return raw_blks;
  } else {
    return xa_air_l_s1_mark_loop(raw_blks, al_nth(int64_t{5}, plan), nullptr);
  }
}

/// Worker of `xa-air-l-s1-mark-hdr` over raw `(name params insts term attrs)` blocks.
[[nodiscard]] AlVal xa_air_l_s1_mark_loop(auto bs, auto nm, auto acc) {
  if (al_is_null(bs)) {
    return al_reverse(acc);
  } else {
    const auto b = al_head(bs);
    return xa_air_l_s1_mark_loop(
      al_tail(bs),
      nm,
      al_cons([&]() -> AlVal {
        if (al_equal(al_nth(int64_t{0}, b), nm)) {
          return al_list(
            al_nth(int64_t{0}, b),
            al_nth(int64_t{1}, b),
            al_nth(int64_t{2}, b),
            al_nth(int64_t{3}, b),
            al_cons("loop-header", al_nth(int64_t{4}, b))
          );
        } else {
          return b;
        }
      }(), acc)
    );
  }
}

/// Accumulate the local effect bitmask of one AIR op/terminator (including non-tail call trap bit 32 and
/// self-recursion divergence bit 64) and record intra-module callees.
/// Read the effect attribute once: `call.rt`/`tailcall.rt` honor an explicit override only when
/// `priv-p` is true, matching `xa-air-v-check-op-caps-eff`.
[[nodiscard]] AlVal xa_air_l_op_local_eff(auto op, auto args, auto attrs, auto fn_name, auto fn_map, auto priv_p, auto acc_eff, auto callees) {
  const auto opstr = al_str(op);
  const auto info = xa_air_op_info(op);
  const auto op_eff = xa_air_v_op_eff(info);
  const auto ae = al_if(al_is_null(attrs), [&]() { return al_cons(nullptr, int64_t{0}); }, [&]() { return xa_air_v_attr_eff_mask(attrs, int64_t{0}, nullptr); });
  const auto attr_eff = al_tail(ae);
  const auto rg_attr = al_if(al_is_null(attrs), [&]() { return nullptr; }, [&]() { return xa_air_v_get_attr(attrs, "ret-guard"); });
  const auto rg_trap = (((!al_is_null(rg_attr)) && (!(al_equal(al_tail(rg_attr), "any")))) ? int64_t{32} : int64_t{0});
  if (al_truthy(xa_air_v_call_op_p(opstr))) {
    const auto cname = xa_air_v_callee_name(args);
    const auto is_nontail = (al_equal(opstr, "call") || al_equal(opstr, "call.u"));
    const auto call_trap = ((al_truthy(is_nontail) ? int64_t{32} : int64_t{0}) | rg_trap);
    const auto rec_div = (al_equal(cname, fn_name) ? int64_t{64} : int64_t{0});
    const auto ch = al_if(al_is_null(cname), [&]() { return nullptr; }, [&]() { return xa_sb_has_p(cname, fn_map); });
    if (al_is_null(ch)) {
      return al_cons((((acc_eff | op_eff) | attr_eff) | call_trap), callees);
    } else {
      return al_cons((((acc_eff | attr_eff) | call_trap) | rec_div), al_cons(cname, callees));
    }
  } else if (al_equal(opstr, "call.rt") || al_equal(opstr, "tailcall.rt")) {
    const auto call_trap = ((al_equal(opstr, "call.rt") ? int64_t{32} : int64_t{0}) | rg_trap);
    const auto use_eff = al_if((al_truthy(priv_p) && al_truthy(al_head(ae))), [&]() { return attr_eff; }, [&]() { return (op_eff | attr_eff); });
    return al_cons(((acc_eff | use_eff) | call_trap), callees);
  } else if (al_equal(opstr, "call.clo") || al_equal(opstr, "h.mv.call")) {
    return al_cons((((acc_eff | op_eff) | attr_eff) | int64_t{32}), callees);
  } else {
    return al_cons((((acc_eff | op_eff) | attr_eff) | rg_trap), callees);
  }
}

/// Scan a block's instruction vector to aggregate local effects and intra-module call targets.
[[nodiscard]] AlVal xa_air_l_scan_insts_eff(auto insts, auto i, auto n, auto fn_name, auto fn_map, auto priv_p, auto eff, auto callees) {
  if (i >= n) {
    return al_cons(eff, callees);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto r = xa_air_l_op_local_eff(
      xa_air_inst_op(ins),
      xa_air_inst_args(ins),
      xa_air_inst_attrs(ins),
      fn_name,
      fn_map,
      priv_p,
      eff,
      callees
    );
    return xa_air_l_scan_insts_eff(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      fn_name,
      fn_map,
      priv_p,
      al_head(r),
      al_tail(r)
    );
  }
}

/// Scan all blocks and terminators of a function to collect its local effect bitmask and intra-module callee list.
[[nodiscard]] AlVal xa_air_l_scan_blks_eff(auto blocks, auto b, auto nb, auto fn_name, auto fn_map, auto priv_p, auto eff, auto callees) {
  if (b >= nb) {
    return al_cons(eff, callees);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto r1 = xa_air_l_scan_insts_eff(
      insts,
      int64_t{0},
      al_len(insts),
      fn_name,
      fn_map,
      priv_p,
      eff,
      callees
    );
    const auto term = xa_air_blk_term(blk);
    const auto r2 = [&]() -> AlVal {
      if (al_is_null(term)) {
        return r1;
      } else {
        return xa_air_l_op_local_eff(
          xa_air_term_op(term),
          xa_air_term_args(term),
          xa_air_term_attrs(term),
          fn_name,
          fn_map,
          priv_p,
          al_head(r1),
          al_tail(r1)
        );
      }
    }();
    return xa_air_l_scan_blks_eff(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      fn_name,
      fn_map,
      priv_p,
      al_head(r2),
      al_tail(r2)
    );
  }
}

/// Extract successor block indices referenced by `blk-ref` and `sw-arm` operands of a block terminator.
[[nodiscard]] AlVal xa_air_l_term_succs(auto args, auto blkidx, auto acc) {
  if (al_is_null(args)) {
    return acc;
  } else {
    const auto a = al_head(args);
    const auto tag = xa_air_v_op_tag(a);
    if (al_eq(tag, al_sym("blk-ref"))) {
      const auto b = xa_sb_get_val(xa_air_v_op_arg1(a), blkidx);
      return xa_air_l_term_succs(
        al_tail(args),
        blkidx,
        al_if(al_is_null(b), [&]() { return acc; }, [&]() { return al_cons(b, acc); })
      );
    } else if (al_eq(tag, al_sym("sw-arm"))) {
      const auto bref = xa_air_v_op_arg2(a);
      if (al_eq(xa_air_v_op_tag(bref), al_sym("blk-ref"))) {
        const auto b = xa_sb_get_val(xa_air_v_op_arg1(bref), blkidx);
        return xa_air_l_term_succs(
          al_tail(args),
          blkidx,
          al_if(al_is_null(b), [&]() { return acc; }, [&]() { return al_cons(b, acc); })
        );
      } else {
        return xa_air_l_term_succs(al_tail(args), blkidx, acc);
      }
    } else {
      return xa_air_l_term_succs(al_tail(args), blkidx, acc);
    }
  }
}

/// Extract exceptional CFG successors from `h.catch.enter` instructions in a block.
/// It is the only instruction that carries the catch-entry flag used by the opcode table.
[[nodiscard]] AlVal xa_air_l_catch_succs(auto insts, auto i, auto n, auto blkidx, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto inst = al_vec_ref(insts, i);
    const auto op = xa_air_inst_op(inst);
    if (al_equal(al_if(al_is_str(op), [&]() { return op; }, [&]() { return al_str(op); }), "h.catch.enter")) {
      const auto args = xa_air_inst_args(inst);
      const auto a0 = al_if(al_is_pair(args), [&]() { return al_head(args); }, [&]() { return nullptr; });
      const auto b = al_if(((!al_is_null(a0)) && al_eq(xa_air_v_op_tag(a0), al_sym("blk-ref"))), [&]() { return xa_sb_get_val(xa_air_v_op_arg1(a0), blkidx); }, [&]() { return nullptr; });
      return xa_air_l_catch_succs(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        blkidx,
        al_if(al_is_null(b), [&]() { return acc; }, [&]() { return al_cons(b, acc); })
      );
    } else {
      return xa_air_l_catch_succs(insts, al_fx_add(i, int64_t{1}), n, blkidx, acc);
    }
  }
}

/// Collect all CFG successor block indices of a block from both `h.catch.enter` handlers and its terminator.
[[nodiscard]] AlVal xa_air_l_blk_succs(auto blk, auto blkidx) {
  const auto insts = xa_air_blk_insts(blk);
  const auto term = xa_air_blk_term(blk);
  const auto acc0 = xa_air_l_catch_succs(insts, int64_t{0}, al_len(insts), blkidx, nullptr);
  if (al_is_null(term)) {
    return acc0;
  } else {
    return xa_air_l_term_succs(xa_air_term_args(term), blkidx, acc0);
  }
}

/// Iterative DFS over a function's CFG detecting any cycle/back-edge (which implies potential divergence).
[[nodiscard]] AlVal xa_air_l_has_back_edge_dfs(auto stk, auto vis, auto on_stk, auto blocks, auto blkidx) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto top = al_head(stk);
    const auto b = al_head(top);
    const auto rem = al_tail(top);
    if (al_is_null(rem)) {
      return xa_air_l_has_back_edge_dfs(al_tail(stk), vis, al_del(on_stk, b), blocks, blkidx);
    } else {
      const auto s = al_head(rem);
      const auto nstk = al_cons(al_cons(b, al_tail(rem)), al_tail(stk));
      if (al_truthy(xa_sb_has_p(s, on_stk))) {
        return true;
      } else if (al_is_null(xa_sb_has_p(s, vis))) {
        return xa_air_l_has_back_edge_dfs(
          al_cons(al_cons(s, xa_air_l_blk_succs(al_vec_ref(blocks, s), blkidx)), nstk),
          xa_sb_put(s, true, vis),
          xa_sb_put(s, true, on_stk),
          blocks,
          blkidx
        );
      } else {
        return xa_air_l_has_back_edge_dfs(nstk, vis, on_stk, blocks, blkidx);
      }
    }
  }
}

/// Test whether a function's CFG reachable from block 0 contains a loop back-edge.
[[nodiscard]] AlVal xa_air_l_has_back_edge_fast_p(auto blocks, auto blkidx) {
  const auto s0 = xa_air_l_blk_succs(al_at_c<0>(blocks), blkidx);
  if (al_is_null(s0)) {
    return nullptr;
  } else {
    return xa_air_l_has_back_edge_dfs(
      al_list(al_cons(int64_t{0}, s0)),
      xa_sb_put(int64_t{0}, true, AlMap{}),
      xa_sb_put(int64_t{0}, true, AlMap{}),
      blocks,
      blkidx
    );
  }
}

/// Compute `(fn-name local-eff callees)` for one AIR function, adding divergence bit 64 when its CFG has
/// a back-edge.
[[nodiscard]] AlVal xa_air_l_fn_local_info(auto fn, auto fn_map, auto priv_p) {
  const auto fname = xa_air_fn_name(fn);
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  const auto blkidx = xa_air_fn_blkidx(fn);
  const auto r = xa_air_l_scan_blks_eff(
    blocks,
    int64_t{0},
    nb,
    fname,
    fn_map,
    priv_p,
    int64_t{0},
    nullptr
  );
  const auto leff0 = al_head(r);
  const auto loop_div = [&]() -> AlVal {
    if ((nb <= int64_t{0}) || (!((leff0 & int64_t{64}) == int64_t{0}))) {
      return int64_t{0};
    } else if (al_truthy(xa_air_l_has_back_edge_fast_p(blocks, blkidx))) {
      return int64_t{64};
    } else {
      return int64_t{0};
    }
  }();
  return al_list(fname, (leff0 | loop_div), al_tail(r));
}

/// Index all AIR functions in a module by name for intra-module call lookup during effect analysis.
[[nodiscard]] AlVal xa_air_l_build_fn_map(auto fns, auto m) {
  if (al_is_null(fns)) {
    return m;
  } else {
    const auto fn = al_head(fns);
    return xa_air_l_build_fn_map(al_tail(fns), xa_sb_put(xa_air_fn_name(fn), fn, m));
  }
}

/// Compute local effect masks and callee lists for every function in the module.
[[nodiscard]] AlVal xa_air_l_collect_local_infos(auto fns, auto fn_map, auto priv_p, auto info_acc) {
  if (al_is_null(fns)) {
    return al_reverse(info_acc);
  } else {
    return xa_air_l_collect_local_infos(
      al_tail(fns),
      fn_map,
      priv_p,
      al_cons(xa_air_l_fn_local_info(al_head(fns), fn_map, priv_p), info_acc)
    );
  }
}

/// Split per-function local info records into separate `name -> local-eff` and call-graph adjacency maps.
[[nodiscard]] AlVal xa_air_l_build_leff_adj(auto infos, auto leff_m, auto adj_m) {
  if (al_is_null(infos)) {
    return al_cons(leff_m, adj_m);
  } else {
    const auto info = al_head(infos);
    return xa_air_l_build_leff_adj(
      al_tail(infos),
      xa_sb_put(al_nth(int64_t{0}, info), al_nth(int64_t{1}, info), leff_m),
      xa_sb_put(al_nth(int64_t{0}, info), al_nth(int64_t{2}, info), adj_m)
    );
  }
}

/// Linear membership test for a string in a callee list (used to detect direct self-recursion cycles).
[[nodiscard]] bool xa_air_l_has_str_p(XaAirLStrList xs, std::string target) {
  if (al_is_null(xs)) {
    return false;
  } else if (al_equal(al_head(xs), target)) {
    return true;
  } else {
    return xa_air_l_has_str_p(al_tail(xs), target);
  }
}

/// Pop nodes off Tarjan's SCC stack down to the component root and remove them from the on-stack set.
[[nodiscard]] std::vector<AlVal> xa_air_l_tarjan_pop_scc(XaAirLStrList scc_stk, XaAirLStrSet on_scc, std::string root, XaAirLStrList scc_acc) {
  if (al_is_null(scc_stk)) {
    return std::vector<AlVal>{scc_acc, nullptr, on_scc};
  } else {
    const auto x = al_head(scc_stk);
    const auto rem_stk = al_tail(scc_stk);
    const auto on1 = al_del(on_scc, x);
    const auto acc1 = al_cons(x, scc_acc);
    if (al_equal(x, root)) {
      return std::vector<AlVal>{acc1, rem_stk, on1};
    } else {
      return xa_air_l_tarjan_pop_scc(rem_stk, on1, root, acc1);
    }
  }
}

/// Bitwise-OR the already-solved effect summaries of all outgoing callees from a node in an SCC.
[[nodiscard]] int64_t xa_air_l_scc_callees_eff(XaAirLStrList callees, XaAirLEffMap eff_m, int64_t acc) {
  if (al_is_null(callees)) {
    return acc;
  } else {
    const auto e = xa_sb_get_val(al_head(callees), eff_m);
    return xa_air_l_scc_callees_eff(
      al_tail(callees),
      eff_m,
      al_if(al_is_null(e), [&]() { return acc; }, [&]() { return (acc | e); })
    );
  }
}

/// Compute the combined effect bitmask for an entire strongly connected component from its local effects
/// and outgoing callee summaries.
[[nodiscard]] AlVal xa_air_l_scc_compute_eff(auto nodes, auto leff_m, auto adj_m, auto eff_m, auto acc) {
  if (al_is_null(nodes)) {
    return acc;
  } else {
    const auto u = al_head(nodes);
    const auto le = xa_sb_get_val(u, leff_m);
    const auto ah = xa_sb_get(u, adj_m);
    const auto acc1 = al_if(al_is_null(le), [&]() { return acc; }, [&]() { return (acc | le); });
    const auto acc2 = al_if(al_is_null(ah), [&]() { return acc1; }, [&]() { return xa_air_l_scc_callees_eff(al_tail(ah), al_narrow<XaAirLEffMap>(eff_m), acc1); });
    return xa_air_l_scc_compute_eff(al_tail(nodes), leff_m, adj_m, eff_m, acc2);
  }
}

/// Record the solved SCC effect summary for every function belonging to the component.
[[nodiscard]] AlVal xa_air_l_scc_store_eff(auto nodes, auto scc_eff, auto eff_m) {
  if (al_is_null(nodes)) {
    return eff_m;
  } else {
    return xa_air_l_scc_store_eff(
      al_tail(nodes),
      scc_eff,
      xa_sb_put(al_head(nodes), scc_eff, eff_m)
    );
  }
}

/// Iterative Tarjan's SCC traversal over the call graph, solving effect summaries bottom-up and marking
/// cyclic SCCs with divergence bit 64.
[[nodiscard]] AlVal xa_air_l_tarjan_dfs(auto dfs_stk, auto leff_m, auto adj_m, auto idx_m, auto low_m, auto next_idx, auto scc_stk, auto on_scc, auto eff_m) {
  if (al_is_null(dfs_stk)) {
    return al_list(idx_m, low_m, next_idx, scc_stk, on_scc, eff_m);
  } else {
    const auto top = al_head(dfs_stk);
    const auto u = al_nth(int64_t{0}, top);
    const auto rem = al_nth(int64_t{1}, top);
    if (al_is_pair(rem)) {
      const auto v = al_head(rem);
      const auto dfs1 = al_cons(al_list(u, al_tail(rem)), al_tail(dfs_stk));
      const auto v_idx = xa_sb_get_val(v, idx_m);
      if (al_is_null(v_idx)) {
        const auto ah = xa_sb_get(v, adj_m);
        const auto vc = al_if(al_is_null(ah), [&]() { return nullptr; }, [&]() { return al_tail(ah); });
        return xa_air_l_tarjan_dfs(
          al_cons(al_list(v, vc), dfs1),
          leff_m,
          adj_m,
          xa_sb_put(v, next_idx, idx_m),
          xa_sb_put(v, next_idx, low_m),
          al_fx_add(next_idx, int64_t{1}),
          al_cons(v, scc_stk),
          xa_sb_put(v, true, on_scc),
          eff_m
        );
      } else if (al_truthy(xa_sb_has_p(v, on_scc))) {
        const auto u_low = xa_sb_get_val(u, low_m);
        const auto low1 = al_if((v_idx < u_low), [&]() { return xa_sb_put(u, v_idx, low_m); }, [&]() { return low_m; });
        return xa_air_l_tarjan_dfs(dfs1, leff_m, adj_m, idx_m, low1, next_idx, scc_stk, on_scc, eff_m);
      } else {
        return xa_air_l_tarjan_dfs(dfs1, leff_m, adj_m, idx_m, low_m, next_idx, scc_stk, on_scc, eff_m);
      }
    } else {
      const auto rem_dfs = al_tail(dfs_stk);
      const auto u_idx = xa_sb_get_val(u, idx_m);
      const auto u_low = xa_sb_get_val(u, low_m);
      const auto low1 = [&]() -> AlVal {
        if (al_is_pair(rem_dfs)) {
          const auto p = al_nth(int64_t{0}, al_head(rem_dfs));
          const auto p_low = xa_sb_get_val(p, low_m);
          if (u_low < p_low) {
            return xa_sb_put(p, u_low, low_m);
          } else {
            return low_m;
          }
        } else {
          return low_m;
        }
      }();
      if (!(u_low == u_idx)) {
        return xa_air_l_tarjan_dfs(
          rem_dfs,
          leff_m,
          adj_m,
          idx_m,
          low1,
          next_idx,
          scc_stk,
          on_scc,
          eff_m
        );
      } else {
        const auto pr = xa_air_l_tarjan_pop_scc(
          al_narrow<XaAirLStrList>(scc_stk),
          al_narrow<XaAirLStrSet>(on_scc),
          u,
          nullptr
        );
        const auto nodes = al_nth(int64_t{0}, pr);
        const auto scc_stk1 = al_nth(int64_t{1}, pr);
        const auto on_scc1 = al_nth(int64_t{2}, pr);
        const auto cyc_p = al_or(
          al_is_pair(al_tail(nodes)),
          [&]() -> AlVal {
            return [&]() -> AlVal {
              const auto ah = xa_sb_get(u, adj_m);
              return ((!al_is_null(ah)) && xa_air_l_has_str_p(al_tail(ah), u));
            }();
          }
        );
        const auto base_eff = (al_truthy(cyc_p) ? int64_t{64} : int64_t{0});
        const auto scc_eff = xa_air_l_scc_compute_eff(nodes, leff_m, adj_m, eff_m, base_eff);
        const auto eff_m1 = xa_air_l_scc_store_eff(nodes, scc_eff, eff_m);
        return xa_air_l_tarjan_dfs(
          rem_dfs,
          leff_m,
          adj_m,
          idx_m,
          low1,
          next_idx,
          scc_stk1,
          on_scc1,
          eff_m1
        );
      }
    }
  }
}

/// Drive Tarjan's SCC effect propagation across all unvisited functions in the module.
[[nodiscard]] AlVal xa_air_l_tarjan_outer(auto infos, auto leff_m, auto adj_m, auto idx_m, auto low_m, auto next_idx, auto scc_stk, auto on_scc, auto eff_m) {
  if (al_is_null(infos)) {
    return eff_m;
  } else {
    const auto u = al_nth(int64_t{0}, al_head(infos));
    if (al_truthy(xa_sb_has_p(u, idx_m))) {
      return xa_air_l_tarjan_outer(
        al_tail(infos),
        leff_m,
        adj_m,
        idx_m,
        low_m,
        next_idx,
        scc_stk,
        on_scc,
        eff_m
      );
    } else {
      const auto ah = xa_sb_get(u, adj_m);
      const auto uc = al_if(al_is_null(ah), [&]() { return nullptr; }, [&]() { return al_tail(ah); });
      const auto st = xa_air_l_tarjan_dfs(
        al_list(al_list(u, uc)),
        leff_m,
        adj_m,
        xa_sb_put(u, next_idx, idx_m),
        xa_sb_put(u, next_idx, low_m),
        al_fx_add(next_idx, int64_t{1}),
        al_cons(u, scc_stk),
        xa_sb_put(u, true, on_scc),
        eff_m
      );
      return xa_air_l_tarjan_outer(
        al_tail(infos),
        leff_m,
        adj_m,
        al_nth(int64_t{0}, st),
        al_nth(int64_t{1}, st),
        al_nth(int64_t{2}, st),
        al_nth(int64_t{3}, st),
        al_nth(int64_t{4}, st),
        al_nth(int64_t{5}, st)
      );
    }
  }
}

/// Rebuild each AIR function record with its converged interprocedural effect summary bitmask.
[[nodiscard]] AlVal xa_air_l_apply_effs(auto fns, auto eff_m, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    const auto fn = al_head(fns);
    const auto fname = xa_air_fn_name(fn);
    const auto eff = xa_sb_get_val(fname, eff_m);
    const auto nfn = xa_air_mk_fn(
      fname,
      xa_air_fn_params(fn),
      xa_air_fn_rets(fn),
      eff,
      xa_air_fn_caps(fn),
      xa_air_fn_blocks(fn),
      xa_air_fn_valtbl(fn),
      xa_air_fn_valord(fn),
      xa_air_fn_blkidx(fn),
      xa_air_fn_attrs(fn)
    );
    return xa_air_l_apply_effs(al_tail(fns), eff_m, al_cons(nfn, acc));
  }
}

/// Run the call-graph SCC effect summary fixpoint pass with explicit privilege flag (`priv-p`).
[[nodiscard]] AlVal xa_air_l_fix_effects_opts(auto fns, auto priv_p) {
  const auto fns0 = al_if(al_truthy(priv_p), [&]() { return fns; }, [&]() { return xa_air_rt_r5_split_fns(fns); });
  const auto fn_map = xa_air_l_build_fn_map(fns0, AlMap{});
  const auto infos = xa_air_l_collect_local_infos(fns0, fn_map, priv_p, nullptr);
  const auto maps = xa_air_l_build_leff_adj(infos, AlMap{}, AlMap{});
  const auto eff_m = xa_air_l_tarjan_outer(
    infos,
    al_head(maps),
    al_tail(maps),
    AlMap{},
    AlMap{},
    int64_t{0},
    nullptr,
    AlMap{},
    AlMap{}
  );
  return xa_air_l_apply_effs(fns0, eff_m, nullptr);
}

/// Run the call-graph SCC effect summary fixpoint pass (unprivileged default) and attach effect masks to all functions.
[[nodiscard]] AlVal xa_air_l_fix_effects(auto fns) {
  return xa_air_l_fix_effects_opts(fns, nullptr);
}

/// Marshal one evaluated Alien `val` argument into its raw C-ABI AIR scalar for `call.ext`.
[[nodiscard]] AlVal xa_air_l_ext_marshal_one(auto v, auto ty, auto st) {
  if (al_equal(ty, "i64")) {
    return xa_air_l_emit1(
      "fa",
      "i64",
      "call.rt",
      al_list(al_list(al_sym("imm-sym"), "rt_ffi_val_to_i64"), al_list(al_sym("var"), v)),
      st
    );
  } else if (al_equal(ty, "u64") || al_equal(ty, "c-ptr")) {
    return xa_air_l_emit1(
      "fa",
      "i64",
      "call.rt",
      al_list(al_list(al_sym("imm-sym"), "rt_ffi_val_to_u64"), al_list(al_sym("var"), v)),
      st
    );
  } else if (al_equal(ty, "i32")) {
    return xa_air_l_emit1(
      "fa",
      "i64",
      "call.rt",
      al_list(al_list(al_sym("imm-sym"), "rt_ffi_val_to_i32"), al_list(al_sym("var"), v)),
      st
    );
  } else if (al_equal(ty, "u32")) {
    return xa_air_l_emit1(
      "fa",
      "i64",
      "call.rt",
      al_list(al_list(al_sym("imm-sym"), "rt_ffi_val_to_u32"), al_list(al_sym("var"), v)),
      st
    );
  } else if (al_equal(ty, "f64")) {
    return xa_air_l_emit1(
      "fa",
      "f64",
      "call.rt",
      al_list(al_list(al_sym("imm-sym"), "rt_ffi_val_to_f64"), al_list(al_sym("var"), v)),
      st
    );
  } else if (al_equal(ty, "f32")) {
    return xa_air_l_emit1(
      "fa",
      "f32",
      "call.rt",
      al_list(al_list(al_sym("imm-sym"), "rt_ffi_val_to_f32"), al_list(al_sym("var"), v)),
      st
    );
  } else if (al_equal(ty, "bool")) {
    return xa_air_l_emit1(
      "fa",
      "i64",
      "call.rt",
      al_list(al_list(al_sym("imm-sym"), "rt_ffi_val_to_bool"), al_list(al_sym("var"), v)),
      st
    );
  } else if (al_equal(ty, "c-str")) {
    return xa_air_l_emit1(
      "fa",
      "i64",
      "call.rt",
      al_list(al_list(al_sym("imm-sym"), "rt_ffi_val_to_cstr_buf"), al_list(al_sym("var"), v)),
      st
    );
  } else if (al_truthy(xa_ffi_c_fn_ty_p(ty))) {
    return xa_air_l_emit1(
      "fa",
      "i64",
      "call.rt",
      al_list(al_list(al_sym("imm-sym"), "rt_ffi_val_to_u64"), al_list(al_sym("var"), v)),
      st
    );
  } else {
    return xa_air_l_emit1(
      "fa",
      "i64",
      "call.rt",
      al_list(al_list(al_sym("imm-sym"), "rt_ffi_val_to_i64"), al_list(al_sym("var"), v)),
      st
    );
  }
}

/// Lower a canonical `(__xa_ffi_cb "afn" "names" "sig")` form, behind the Tier-1 gate, to the address of its static C-ABI
/// trampoline label (`l.sym.addr`, privileged) boxed as a `c-ptr` value; the label comes from the module callback table.
[[nodiscard]] AlVal xa_air_l_lower_ffi_cb(auto expr, auto in_tail, auto want_mv, auto kstk, auto st) {
  if (!al_truthy(xa_ffi_cb_canon_p(expr))) {
    return xa_air_l_cont(
      al_list(al_sym("err"), "air-lower: malformed internal ffi-callback form"),
      kstk,
      st
    );
  } else {
    const auto cb = xa_ffi_cb_decode(expr);
    const auto lbl = al_get(xa_air_l_st_datatbl(st), al_cat("CB:", xa_ffi_cb_sig_key(
      al_nth(int64_t{1}, cb),
      al_nth(int64_t{2}, cb),
      al_nth(int64_t{3}, cb)
    )));
    if (!al_is_str(lbl)) {
      return xa_air_l_cont(
        al_list(
          al_sym("err"),
          al_cat("air-lower: ffi-callback trampoline label not registered for ", al_nth(int64_t{1}, cb))
        ),
        kstk,
        st
      );
    } else {
      const auto st0 = xa_air_l_emit_ffi_sb_gate(xa_air_l_st_add_cap(st, int64_t{512}));
      const auto ra = xa_air_l_emit1_attrs(
        "cba",
        "i64",
        "l.sym.addr",
        al_list(al_list(al_sym("imm-sym"), lbl)),
        al_list(al_list("cap", "ffi")),
        st0
      );
      const auto rv = xa_air_l_emit1(
        "cbv",
        "val",
        "call.rt",
        al_list(
          al_list(al_sym("imm-sym"), "rt_ffi_u64_to_val"),
          al_list(al_sym("var"), al_head(ra))
        ),
        al_tail(ra)
      );
      return xa_air_l_return(al_list(al_sym("ok"), al_head(rv)), in_tail, want_mv, kstk, al_tail(rv));
    }
  }
}

/// Seed a lowering data table with `"CB:<sig-key>" -> "__alien_cb_<N>_<fn>"` entries from a callback key map.
[[nodiscard]] AlVal xa_air_l_seed_cb_tbl(auto ks, auto cb_map, auto tbl) {
  if (al_is_null(ks)) {
    return tbl;
  } else {
    return xa_air_l_seed_cb_tbl(
      al_tail(ks),
      cb_map,
      al_put(tbl, al_cat("CB:", al_head(ks)), al_get(cb_map, al_head(ks)))
    );
  }
}

/// Build the initial lowering data table holding the module's callback labels (empty map when there are none).
[[nodiscard]] AlVal xa_air_l_cb_data_tbl(auto cb_map) {
  if (al_is_null(cb_map) || (al_len(cb_map) == int64_t{0})) {
    return AlMap{};
  } else {
    return xa_air_l_seed_cb_tbl(al_map_keys(cb_map), cb_map, AlMap{});
  }
}

/// Tail-recursively marshal all evaluated Alien arguments of an `extern-c` call into raw AIR operands, counting `c-str` args.
[[nodiscard]] AlVal xa_air_l_ext_marshal_args(auto vnames, auto params, auto acc, auto cstr_cnt, auto st) {
  if (al_is_null(vnames) || al_is_null(params)) {
    return al_list(al_reverse(acc), cstr_cnt, st);
  } else {
    const auto ty = al_tail(al_head(params));
    const auto r = xa_air_l_ext_marshal_one(al_head(vnames), ty, st);
    const auto nc = al_if(al_equal(ty, "c-str"), [&]() { return al_fx_add(cstr_cnt, int64_t{1}); }, [&]() { return cstr_cnt; });
    return xa_air_l_ext_marshal_args(
      al_tail(vnames),
      al_tail(params),
      al_cons(al_list(al_sym("var"), al_head(r)), acc),
      nc,
      al_tail(r)
    );
  }
}

/// Emit the `call.ext` instruction with raw return type matching `rty` (or 0 dsts for `"void"`).
[[nodiscard]] AlVal xa_air_l_ext_emit_call(auto rty, auto cargs, auto attrs, auto st) {
  if (al_equal(rty, "void")) {
    return al_cons(nullptr, xa_air_l_emit_inst(
      xa_air_mk_inst(nullptr, "call.ext", cargs, nullptr, nullptr, attrs),
      st
    ));
  } else if (al_equal(rty, "f64")) {
    return xa_air_l_emit1_attrs("er", "f64", "call.ext", cargs, attrs, st);
  } else if (al_equal(rty, "f32")) {
    return xa_air_l_emit1_attrs("er", "f32", "call.ext", cargs, attrs, st);
  } else {
    return xa_air_l_emit1_attrs("er", "i64", "call.ext", cargs, attrs, st);
  }
}

/// Emit `cnt` calls to `rt_ffi_cleanup_pop_one` to unwind temporary `c-str` argument buffers after `call.ext`.
[[nodiscard]] AlVal xa_air_l_ext_emit_cleanups(auto cnt, auto st) {
  if (cnt <= int64_t{0}) {
    return st;
  } else {
    return xa_air_l_ext_emit_cleanups(
      al_fx_sub(cnt, int64_t{1}),
      xa_air_l_emit_0(
        "call.rt",
        al_list(al_list(al_sym("imm-sym"), "rt_ffi_cleanup_pop_one")),
        st
      )
    );
  }
}

/// Unmarshal the raw C-ABI return value of `call.ext` back into a tagged Alien `val` (a C `bool` keeps only its
/// ABI-defined low byte, so garbage above bit 7 in x0/rax never reads as true).
[[nodiscard]] AlVal xa_air_l_ext_unmarshal_ret(auto rty, auto raw_v, auto st) {
  if (al_equal(rty, "void")) {
    return xa_air_l_emit_nil(st);
  } else if (al_equal(rty, "i64")) {
    return xa_air_l_emit1(
      "rv",
      "val",
      "call.rt",
      al_list(al_list(al_sym("imm-sym"), "rt_ffi_i64_to_val"), al_list(al_sym("var"), raw_v)),
      st
    );
  } else if (al_equal(rty, "u64") || al_equal(rty, "c-ptr")) {
    return xa_air_l_emit1(
      "rv",
      "val",
      "call.rt",
      al_list(al_list(al_sym("imm-sym"), "rt_ffi_u64_to_val"), al_list(al_sym("var"), raw_v)),
      st
    );
  } else if (al_equal(rty, "i32")) {
    const auto r1 = xa_air_l_emit1(
      "s1",
      "i64",
      "l.shl",
      al_list(al_list(al_sym("var"), raw_v), al_list(al_sym("imm-i"), int64_t{32})),
      st
    );
    const auto r2 = xa_air_l_emit1(
      "s2",
      "i64",
      "l.sar",
      al_list(al_list(al_sym("var"), al_head(r1)), al_list(al_sym("imm-i"), int64_t{32})),
      al_tail(r1)
    );
    return xa_air_l_emit1(
      "rv",
      "val",
      "call.rt",
      al_list(
        al_list(al_sym("imm-sym"), "rt_ffi_i64_to_val"),
        al_list(al_sym("var"), al_head(r2))
      ),
      al_tail(r2)
    );
  } else if (al_equal(rty, "u32")) {
    const auto r1 = xa_air_l_emit1(
      "u1",
      "i64",
      "l.and",
      al_list(al_list(al_sym("var"), raw_v), al_list(al_sym("imm-i"), int64_t{4294967295LL})),
      st
    );
    return xa_air_l_emit1(
      "rv",
      "val",
      "call.rt",
      al_list(
        al_list(al_sym("imm-sym"), "rt_ffi_u64_to_val"),
        al_list(al_sym("var"), al_head(r1))
      ),
      al_tail(r1)
    );
  } else if (al_equal(rty, "f64")) {
    return xa_air_l_emit1(
      "rv",
      "val",
      "call.rt",
      al_list(al_list(al_sym("imm-sym"), "rt_ffi_box_f64"), al_list(al_sym("var"), raw_v)),
      st
    );
  } else if (al_equal(rty, "f32")) {
    const auto r1 = xa_air_l_emit1("fd", "f64", "l.cvt.f64.f32", al_list(al_list(al_sym("var"), raw_v)), st);
    return xa_air_l_emit1(
      "rv",
      "val",
      "call.rt",
      al_list(
        al_list(al_sym("imm-sym"), "rt_ffi_box_f64"),
        al_list(al_sym("var"), al_head(r1))
      ),
      al_tail(r1)
    );
  } else if (al_equal(rty, "bool")) {
    const auto r1 = xa_air_l_emit1(
      "b8",
      "i64",
      "l.and",
      al_list(al_list(al_sym("var"), raw_v), al_list(al_sym("imm-i"), int64_t{255})),
      st
    );
    return xa_air_l_emit1(
      "rv",
      "val",
      "call.rt",
      al_list(
        al_list(al_sym("imm-sym"), "rt_ffi_bool_to_val"),
        al_list(al_sym("var"), al_head(r1))
      ),
      al_tail(r1)
    );
  } else {
    return xa_air_l_emit_nil(st);
  }
}

/// Test whether any signature entry in `fn-sigs` represents an `(extern-c ...)` declaration.
[[nodiscard]] AlVal xa_air_l_has_extern_c_sigs_loop(auto ks, auto fn_sigs) {
  if (al_is_null(ks)) {
    return nullptr;
  } else {
    const auto sig = xa_sb_get_val(al_head(ks), fn_sigs);
    if (al_is_pair(sig) &&
      (xa_list_len(sig) > int64_t{6}) &&
      al_eq(al_nth(int64_t{6}, sig), al_sym("extern-c"))) {
      return true;
    } else {
      return xa_air_l_has_extern_c_sigs_loop(al_tail(ks), fn_sigs);
    }
  }
}

/// Return true when `fn-sigs` contains at least one `(extern-c ...)` declaration.
[[nodiscard]] AlVal xa_air_l_has_extern_c_sigs_p(auto fn_sigs) {
  if (al_is_null(fn_sigs)) {
    return nullptr;
  } else {
    return xa_air_l_has_extern_c_sigs_loop(al_map_keys(fn_sigs), fn_sigs);
  }
}

/// Seed `fn-sigs` with `(extern-c ...)` declarations collected on `cmod`.
[[nodiscard]] AlVal xa_air_l_cmod_add_externs(auto exts, auto fn_sigs) {
  if (al_is_null(exts)) {
    return fn_sigs;
  } else {
    const auto d = al_head(exts);
    const auto anm = xa_ffi_ext_alien_name(d);
    const auto csym = xa_ffi_ext_c_sym(d);
    const auto ps = xa_ffi_ext_params(d);
    const auto rty = xa_ffi_ext_ret(d);
    return xa_air_l_cmod_add_externs(
      al_tail(exts),
      xa_sb_put(
        anm,
        al_list(
          xa_ffi_list_len(ps),
          int64_t{1},
          int64_t{512},
          nullptr,
          nullptr,
          nullptr,
          al_sym("extern-c"),
          csym,
          ps,
          rty
        ),
        fn_sigs
      )
    );
  }
}

/// Lower a module's top-level S-expression forms into an AIR-H module, supporting custom entry name,
/// pure-closure flag, and external function signatures.
[[nodiscard]] AlVal xa_air_lower_mod_forms_ext(auto mod_name, auto forms0, auto top_fn_name, auto pure_clo_verified, auto ext_sigs) {
  const auto mn = [&]() -> AlVal {
    const auto s = xa_air_ident_str(mod_name);
    if (al_is_str(s)) {
      return s;
    } else {
      return "module";
    }
  }();
  const auto tfn = [&]() -> AlVal {
    if (al_is_null(top_fn_name)) {
      return "xa_main";
    } else if (al_is_str(top_fn_name) && (al_len(top_fn_name) > int64_t{0})) {
      return top_fn_name;
    } else {
      const auto ts = xa_air_ident_str(top_fn_name);
      if (al_is_str(ts)) {
        return ts;
      } else {
        return "xa_main";
      }
    }
  }();
  if (!al_truthy(xa_air_proper_list_p(forms0))) {
    return xa_air_err("air-lower: forms must be a proper list");
  } else {
    const auto forms = al_head(xa_ffi_cb_rewrite_body(forms0));
    const auto cb_map = al_tail(xa_ffi_collect_callbacks_forms(forms));
    const auto sr = xa_air_l_scan_top_loop(
      forms,
      al_if(al_is_null(ext_sigs), [&]() { return AlMap{}; }, [&]() { return ext_sigs; }),
      nullptr,
      nullptr,
      tfn
    );
    if (al_truthy(xa_air_err_p(sr))) {
      return sr;
    } else {
      const auto fn_sigs = al_nth(int64_t{0}, al_tail(sr));
      const auto defs = al_nth(int64_t{1}, al_tail(sr));
      const auto has_ext = al_or(
        xa_air_l_has_extern_c_sigs_p(fn_sigs),
        [&]() -> AlVal {
          return (al_len(cb_map) > int64_t{0});
        }
      );
      const auto st0 = xa_air_l_mk_st(fn_sigs, xa_air_l_cb_data_tbl(cb_map), nullptr, int64_t{0});
      const auto st0a = xa_air_l_st_set_opts(st0, pure_clo_verified, nullptr, nullptr, tfn);
      const auto lr = xa_air_l_lower_defs_loop(defs, st0a, nullptr);
      if (al_truthy(xa_air_err_p(lr))) {
        return lr;
      } else {
        const auto fns0 = al_head(al_tail(lr));
        const auto data = al_tail(al_tail(lr));
        const auto fns = xa_air_l_fix_effects_opts(fns0, nullptr);
        const auto mattrs = al_list("target-independent");
        return xa_air_ok(xa_air_mk_mod(mn, data, fns, mattrs));
      }
    }
  }
}

/// Internal wrapper forwarding module-form lowering with no external signatures.
[[nodiscard]] AlVal xa_air_l_lower_mod_forms_opts(auto mod_name, auto forms, auto top_fn_name, auto pure_clo_verified) {
  return xa_air_lower_mod_forms_ext(mod_name, forms, top_fn_name, pure_clo_verified, nullptr);
}

