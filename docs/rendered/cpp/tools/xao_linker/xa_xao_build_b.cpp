// [Alien pure view (cpp) | 139 fns, 0 structs | 34 effectful]
// effects: sys-exec=10, spawn=1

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

template <typename M = void>
struct AlPid {
  int64_t id{};
  AlPid() = default;
  AlPid(int64_t v) : id(v) {}
  template <typename U, std::enable_if_t<!std::is_same_v<U, M> && (std::is_void_v<U> || std::is_void_v<M>), int> = 0>
  AlPid(const AlPid<U>& o) : id(o.id) {}
  operator int64_t() const { return id; }
  bool operator==(const AlPid&) const = default;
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
inline AlVal al_recv() { return nullptr; }
inline AlVal al_values() { return {}; }
template <typename First, typename... Rest> inline std::decay_t<First> al_values(First&& first, Rest&&...) { return std::forward<First>(first); }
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
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}
inline std::string al_sha256(const std::string&) { return std::string(32, '\0'); }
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
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
inline std::vector<AlVal> al_try_parse_lisp(const std::string&) { return {}; }
inline std::string al_read_file(const std::string&) { return {}; }
inline std::vector<AlVal> al_sys_exec(const AlVal&, const std::string&) { return {}; }
inline int64_t al_sys_time_ns() { return 0; }
inline int64_t al_sys_mkdir(const std::string&) { return 0; }
inline int64_t al_sys_unlink(const std::string&) { return 0; }
inline AlPid<> al_self() { return 0; }
template <typename... Args> inline AlPid<> al_spawn(Args&&...) { return 0; }
inline AlVal al_send(const AlVal&, const AlVal&) { return nullptr; }

[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal, AlVal> xal_preflight_build_sh(std::string cdir_clean, std::string cdir_r, std::string raw_kd, std::string kdir_r, std::string kf_r, std::string od_r);
[[nodiscard]] std::vector<AlVal> xal_pipe_fail(auto err);
[[nodiscard]] AlVal xal_run_miss_build_checked(auto user_paths, auto fstats, auto src_map, auto mkey, auto plan_path, auto manifest_path, auto out_elf, auto compiler_bin, auto comp_bytes, auto comp_key, auto compiler_label, auto secret, auto target, auto is_a64, auto cache_dir, auto nw, auto bss_size, auto t_tot0, auto t_scan0, auto stage_info, auto tc_mode);
[[nodiscard]] AlVal xal_build_manifest_private(std::string manifest_path, std::string out_elf, std::vector<AlVal> compiler, std::string cache_dir, XalIntpair wb_pair);
[[nodiscard]] bool xal_tgen_cap_spec_p(auto x);
[[nodiscard]] bool xal_tgen_bang_p(auto x);
[[nodiscard]] bool xal_tgen_all_bang_p(auto xs);
[[nodiscard]] bool xal_tgen_has_body_p(auto xs);
[[nodiscard]] bool xal_tgen_stub_p(auto st, std::string nm, int64_t ar);
[[nodiscard]] bool xal_tgen_has_rest_p(auto ps);
[[nodiscard]] bool xal_tgen_frees_p(auto xs);
[[nodiscard]] std::unordered_map<std::string, AlVal> xal_tgen_link_map_one(auto ls, std::unordered_map<std::string, AlVal> acc);
[[nodiscard]] XalStrset xal_tgen_ext_names(std::vector<XalStranypair> exts, XalStrset acc);
[[nodiscard]] std::vector<XalStranypair> xal_tgen_add_externs_loop(XalStrlist ks, std::unordered_map<std::string, AlVal> lm, XalStrset have, std::vector<XalStranypair> acc);
[[nodiscard]] int64_t xal_stub_cap_list_mask(auto cs, int64_t acc);
[[nodiscard]] XalIntmap xal_xif_seed_impl_caps(XalStrlist names, XalVecmap smap, XalIntmap cmap);
[[nodiscard]] XalStrset xal_sig_stdlib_overrides(int64_t i, int64_t n, XalIdxvecmap imap, XalIntmap std_, XalStrset acc);
[[nodiscard]] XalStrset xal_sig_overrides_of(XalVeclist sigs, XalIntmap std_, XalStrset acc);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xal_sig_override_sigs(XalStrlist names, XalVecmap smap, XalStrset ovr, XalStrset sovr, XalIntmap gmap, XalIntmap umap, XalIntmap cmap);
[[nodiscard]] std::tuple<AlVal, AlVal> xal_build_ext_target_manifest(std::string target, std::string manifest_path, std::string out_path, std::vector<AlVal> compiler, std::string cache_dir, XalIntpair wb_pair, int64_t t_tot0);
[[nodiscard]] bool xal_dbg_mode_p(std::string tc_mode);
[[nodiscard]] std::string xal_dbg_cwd();
[[nodiscard]] XalStrlist xal_dbg_abs_paths(std::string cwd, XalStrlist ps, XalStrlist acc);
[[nodiscard]] AlVal xal_build_linux_dbg_manifest(std::string target, std::string manifest_path, std::string out_elf, std::vector<AlVal> compiler, std::string cache_dir, XalIntpair wb_pair, int64_t t_tot0);

/// Parse an ASCII unsigned octal mode string (e.g. "700", "2700", "1777") into an integer, or -1 on invalid input.
// local
[[nodiscard]] int64_t xal_parse_octal_loop(std::string s, int64_t i, int64_t n, int64_t acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto c = al_at(s, i);
    if ((c >= int64_t{48}) && (c <= int64_t{55})) {
      return xal_parse_octal_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        al_fx_add(al_shl(acc, int64_t{3}), al_fx_sub(c, int64_t{48}))
      );
    } else {
      return int64_t{-1};
    }
  }
}

/// Parse a non-empty octal permission string to an integer, returning -1 if malformed.
// local
[[nodiscard]] int64_t xal_parse_octal(std::string s) {
  if ((al_len(s) == int64_t{0}) || (al_len(s) > int64_t{6})) {
    return int64_t{-1};
  } else {
    return xal_parse_octal_loop(s, int64_t{0}, al_len(s), int64_t{0});
  }
}

/// Read the current process's effective UID decimal string from `/proc/self/status`, or nil on non-Linux hosts.
// local
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xal_read_proc_euid() {
  const auto r = al_try([=]() -> AlVal {
    return al_read_file("/proc/self/status");
  });
  if (!(al_eq(al_at_c<0>(r), al_sym("ok")) && al_is_str(al_at_c<1>(r)))) {
    return nullptr;
  } else {
    const auto txt = al_at_c<1>(r);
    const auto n = al_len(txt);
    const auto pos = al_string_find(txt, "\nUid:\t", int64_t{0});
    if (pos < int64_t{0}) {
      return nullptr;
    } else {
      const auto p0 = al_fx_add(pos, int64_t{6});
      const auto t1 = al_bytes_find_byte(txt, p0, int64_t{9});
      if ((t1 < int64_t{0}) || (al_fx_add(t1, int64_t{1}) >= n)) {
        return nullptr;
      } else {
        const auto p1 = al_fx_add(t1, int64_t{1});
        const auto t2 = al_bytes_find_byte(txt, p1, int64_t{9});
        const auto euid = al_if((t2 > p1), [&]() { return al_sub(txt, p1, t2); }, [&]() { return ""; });
        if ((al_len(euid) > int64_t{0}) &&
          al_truthy(xal_all_digits_slice(euid, int64_t{0}, al_len(euid)))) {
          return euid;
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Collect all ancestor directories of canonical absolute path `p` up to and including `"/"`.
// local
[[nodiscard]] XalStrlist xal_ancestors_list(std::string p, XalStrlist acc) {
  if (al_equal(p, "/")) {
    return al_reverse(al_cons("/", acc));
  } else {
    const auto sl = xal_rfind_byte(p, int64_t{47}, al_fx_sub(al_len(p), int64_t{1}));
    const auto par = al_if((sl <= int64_t{0}), [&]() { return "/"; }, [&]() { return al_sub(p, int64_t{0}, sl); });
    return xal_ancestors_list(par, al_cons(p, acc));
  }
}

/// Join directory `dir` with each child entry name in `names`, returning reversed full paths.
// local
[[nodiscard]] XalStrlist xal_join_dir_entries(std::string dir, XalStrlist names, XalStrlist acc) {
  if (al_is_null(names)) {
    return al_reverse(acc);
  } else {
    return xal_join_dir_entries(
      dir,
      al_tail(names),
      al_cons(xal_path_join(dir, al_head(names)), acc)
    );
  }
}

/// Split non-empty `\n`-terminated lines from `/usr/bin/stat` stdout into a list of strings.
// local
[[nodiscard]] XalStrlist xal_split_stat_lines(std::string s, int64_t i, int64_t n, XalStrlist acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    const auto nl = al_bytes_find_byte(s, i, int64_t{10});
    const auto end = al_if((nl < int64_t{0}), [&]() { return n; }, [&]() { return nl; });
    return xal_split_stat_lines(
      s,
      al_if((nl < int64_t{0}), [&]() { return n; }, [&]() { return al_fx_add(nl, int64_t{1}); }),
      n,
      al_cons(al_sub(s, i, end), acc)
    );
  }
}

/// Take up to `k` elements from `xs`, returning `(cons taken-rev rest)`.
// local
[[nodiscard]] std::pair<XalStrlist, XalStrlist> xal_take_batch(XalStrlist xs, int64_t k, XalStrlist acc) {
  if (al_is_null(xs) || (k <= int64_t{0})) {
    return std::pair<XalStrlist, XalStrlist>{al_reverse(acc), xs};
  } else {
    return xal_take_batch(al_tail(xs), al_fx_sub(k, int64_t{1}), al_cons(al_head(xs), acc));
  }
}

/// Run `/usr/bin/stat -c '%u|%a|%h|%d:%i:%s:%y:%z:%f|%F' -- ...` directly (no shell) in 1000-path chunks.
// local
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xal_stat_linux_batched(XalStrlist paths, XalStrlist acc_rev) {
  if (al_is_null(paths)) {
    return al_reverse(acc_rev);
  } else {
    const auto sp = xal_take_batch(paths, int64_t{1000}, nullptr);
    const auto batch = al_head(sp);
    const auto ex = al_sys_exec(al_cons("/usr/bin/stat", al_cons("-c", al_cons("%u|%a|%h|%d:%i:%s:%y:%z:%f|%F", al_cons("--", batch)))), "");
    if (!(al_head(ex) == int64_t{0})) {
      return nullptr;
    } else {
      const auto out = al_head(al_tail(ex));
      const auto lines = xal_split_stat_lines(out, int64_t{0}, al_len(out), nullptr);
      if (!(xal_list_len(lines) == xal_list_len(batch))) {
        return nullptr;
      } else {
        return xal_stat_linux_batched(al_tail(sp), xal_rev_append(lines, acc_rev));
      }
    }
  }
}

/// Parse one `%u|%a|%h|%d:%i:%s:%y:%z:%f|%F` stat line into `#(uid mode-str mode-oct nlink sfp ftype)` or nil.
// local
[[nodiscard]] AlVal xal_parse_pf_stat(std::string ln) {
  const auto n = al_len(ln);
  const auto p1 = al_bytes_find_byte(ln, int64_t{0}, int64_t{124});
  const auto p2 = ((p1 > int64_t{0}) ? al_bytes_find_byte(ln, al_fx_add(p1, int64_t{1}), int64_t{124}) : int64_t{-1});
  const auto p3 = ((p2 > p1) ? al_bytes_find_byte(ln, al_fx_add(p2, int64_t{1}), int64_t{124}) : int64_t{-1});
  const auto p4 = ((p3 > p2) ? al_bytes_find_byte(ln, al_fx_add(p3, int64_t{1}), int64_t{124}) : int64_t{-1});
  if ((p4 < int64_t{0}) || (al_fx_add(p4, int64_t{1}) >= n)) {
    return nullptr;
  } else {
    const auto ms = al_sub(ln, al_fx_add(p1, int64_t{1}), p2);
    const auto mo = xal_parse_octal(ms);
    if (mo < int64_t{0}) {
      return nullptr;
    } else {
      return std::vector<AlVal>{
        al_sub(ln, int64_t{0}, p1),
        ms,
        mo,
        al_sub(ln, al_fx_add(p2, int64_t{1}), p3),
        al_sub(ln, al_fx_add(p3, int64_t{1}), p4),
        al_sub(ln, al_fx_add(p4, int64_t{1}), n),
      };
    }
  }
}

/// True when stat `%F` describes a regular file (empty or non-empty).
// local
[[nodiscard]] bool xal_pf_reg_ftype_p(std::string ft) {
  return (al_equal(ft, "regular file") || al_equal(ft, "regular empty file"));
}

/// Validate `cnt` ancestor stat lines for ownership (`me` or root) and safe permissions; returns `'ok`, `bad-sym`, or `'fallback` (for UPG pgsafe).
// local
[[nodiscard]] std::pair<AlSym, XalStrlist> xal_pf_check_ancs(XalStrlist lines, int64_t cnt, std::string me, AlSym bad_sym) {
  if (cnt <= int64_t{0}) {
    return std::pair<AlSym, XalStrlist>{al_sym("ok"), lines};
  } else if (al_is_null(lines)) {
    return std::pair<AlSym, XalStrlist>{al_sym("fallback"), nullptr};
  } else {
    const auto rec = xal_parse_pf_stat(al_head(lines));
    if (al_is_null(rec)) {
      return std::pair<AlSym, XalStrlist>{al_sym("fallback"), nullptr};
    } else if ((!(al_equal(al_at_c<5>(rec), "directory"))) ||
      ((!(al_equal(al_at_c<0>(rec), me))) && (!(al_equal(al_at_c<0>(rec), "0"))))) {
      return std::pair<AlSym, XalStrlist>{bad_sym, nullptr};
    } else if (((al_at_c<2>(rec) & int64_t{18}) == int64_t{0}) ||
      (!((al_at_c<2>(rec) & int64_t{512}) == int64_t{0}))) {
      return xal_pf_check_ancs(al_tail(lines), al_fx_sub(cnt, int64_t{1}), me, bad_sym);
    } else {
      return std::pair<AlSym, XalStrlist>{al_sym("fallback"), nullptr};
    }
  }
}

/// Validate all remaining cache-entry stat lines (regular file, owned by `me`, non-group/world-writable, nlink == 1).
// local
[[nodiscard]] AlSym xal_pf_check_entries(XalStrlist lines, std::string me) {
  if (al_is_null(lines)) {
    return al_sym("ok");
  } else {
    const auto rec = xal_parse_pf_stat(al_head(lines));
    if (al_is_null(rec)) {
      return al_sym("fallback");
    } else if (al_equal(al_at_c<0>(rec), me) &&
      ((al_at_c<2>(rec) & int64_t{18}) == int64_t{0}) &&
      al_equal(al_at_c<3>(rec), "1") &&
      xal_pf_reg_ftype_p(al_at_c<5>(rec))) {
      return xal_pf_check_entries(al_tail(lines), me);
    } else {
      return al_sym("bad-cache");
    }
  }
}

/// Validate parsed stat lines for the zero-shell Linux preflight and return `(values status cdir kf sec sinfo comp-sfp)`.
// local
// effects: (!fs-ro !exec !try)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal, AlVal> xal_preflight_linux_verify(std::string cdir_r, std::string kf_r, std::string od_r, std::string me, bool has_c, int64_t nc, int64_t nk, int64_t no, XalStrlist lines) {
  const auto r_cd = xal_parse_pf_stat(al_nth(int64_t{0}, lines));
  const auto r_kd = xal_parse_pf_stat(al_nth(int64_t{1}, lines));
  const auto r_kf = xal_parse_pf_stat(al_nth(int64_t{2}, lines));
  const auto r_od = xal_parse_pf_stat(al_nth(int64_t{3}, lines));
  const auto rem0 = al_tail(al_tail(al_tail(al_tail(lines))));
  const auto r_cp = al_if(has_c, [&]() { return xal_parse_pf_stat(al_head(rem0)); }, [&]() { return nullptr; });
  const auto rem1 = al_if(has_c, [&]() { return al_tail(rem0); }, [&]() { return rem0; });
  if (al_is_null(r_cd) || al_is_null(r_kd) || al_is_null(r_kf) || al_is_null(r_od)) {
    return std::make_tuple(al_sym("fallback"), nullptr, nullptr, nullptr, nullptr, nullptr);
  } else if (!(al_equal(al_at_c<5>(r_cd), "directory") &&
    al_equal(al_at_c<0>(r_cd), me) &&
    (al_equal(al_at_c<1>(r_cd), "700") || al_equal(al_at_c<1>(r_cd), "2700")))) {
    return std::make_tuple(al_sym("bad-cache"), nullptr, nullptr, nullptr, nullptr, nullptr);
  } else if (!(al_equal(al_at_c<5>(r_kd), "directory") &&
    al_equal(al_at_c<0>(r_kd), me) &&
    ((al_at_c<2>(r_kd) & int64_t{18}) == int64_t{0}))) {
    return std::make_tuple(al_sym("bad-key"), nullptr, nullptr, nullptr, nullptr, nullptr);
  } else if (!(al_equal(al_at_c<0>(r_kf), me) &&
    ((al_at_c<2>(r_kf) & int64_t{63}) == int64_t{0}) &&
    al_equal(al_at_c<3>(r_kf), "1") &&
    xal_pf_reg_ftype_p(al_at_c<5>(r_kf)))) {
    return std::make_tuple(al_sym("bad-key"), nullptr, nullptr, nullptr, nullptr, nullptr);
  } else if (!(al_equal(al_at_c<5>(r_od), "directory"))) {
    return std::make_tuple(al_sym("bad-out"), nullptr, nullptr, nullptr, nullptr, nullptr);
  } else {
    const auto ac = xal_pf_check_ancs(rem1, nc, me, al_sym("bad-cache"));
    const auto ak = al_if(al_eq(al_head(ac), al_sym("ok")), [&]() { return xal_pf_check_ancs(al_tail(ac), nk, me, al_sym("bad-key")); }, [&]() { return ac; });
    const auto ao = al_if(al_eq(al_head(ak), al_sym("ok")), [&]() { return xal_pf_check_ancs(al_tail(ak), no, me, al_sym("bad-out")); }, [&]() { return ak; });
    const auto ae = al_if(al_eq(al_head(ao), al_sym("ok")), [&]() { return xal_pf_check_entries(al_tail(ao), me); }, [&]() { return al_head(ao); });
    if (!(al_eq(ae, al_sym("ok")))) {
      return std::make_tuple(ae, nullptr, nullptr, nullptr, nullptr, nullptr);
    } else {
      const auto raw_sec = xal_read_input(kf_r);
      const auto sec = al_if(al_truthy(raw_sec), [&]() { return xal_trim_trail_lf(raw_sec, al_len(raw_sec)); }, [&]() { return nullptr; });
      const auto comp_sfp = al_if((al_truthy(r_cp) && xal_pf_reg_ftype_p(al_at_c<5>(r_cp))), [&]() { return al_at_c<4>(r_cp); }, [&]() { return nullptr; });
      if (al_is_null(sec) || (al_len(sec) < int64_t{32})) {
        return std::make_tuple(al_sym("bad-key"), nullptr, nullptr, nullptr, nullptr, nullptr);
      } else if (al_equal(al_at_c<0>(r_od), me) && ((al_at_c<2>(r_od) & int64_t{18}) == int64_t{0})) {
        return std::make_tuple(al_sym("ok"), cdir_r, kf_r, sec, std::vector<AlVal>{al_sym("priv"), od_r, ""}, comp_sfp);
      } else {
        const auto mk = al_sys_exec(al_list("/usr/bin/mktemp", "-d", "--", al_cat(od_r, "/.alien-xao.XXXXXXXX")), "");
        if ((al_head(mk) == int64_t{0}) && (al_len(al_head(al_tail(mk))) > int64_t{1})) {
          return std::make_tuple(al_sym("ok"), cdir_r, kf_r, sec, std::vector<AlVal>{
            al_sym("stage"),
            xal_trim_trail_lf(al_head(al_tail(mk)), al_len(al_head(al_tail(mk)))),
          }, comp_sfp);
        } else {
          return std::make_tuple(al_sym("bad-out"), nullptr, nullptr, nullptr, nullptr, nullptr);
        }
      }
    }
  }
}

/// Popcount one lowercase/uppercase ASCII hex nibble for `/proc/self/status` `Cpus_allowed:` masks, or -1 if invalid.
// local
[[nodiscard]] int64_t xal_hex_popcnt(int64_t c) {
  const auto v = [&]() -> AlVal {
    if ((c >= int64_t{48}) && (c <= int64_t{57})) {
      return al_fx_sub(c, int64_t{48});
    } else if ((c >= int64_t{97}) && (c <= int64_t{102})) {
      return al_fx_sub(c, int64_t{87});
    } else if ((c >= int64_t{65}) && (c <= int64_t{70})) {
      return al_fx_sub(c, int64_t{55});
    } else {
      return int64_t{-1};
    }
  }();
  if (v < int64_t{0}) {
    return int64_t{-1};
  } else {
    return al_fx_add(al_fx_add((v & int64_t{1}), (al_shr(v, int64_t{1}) & int64_t{1})), al_fx_add((al_shr(v, int64_t{2}) & int64_t{1}), (al_shr(v, int64_t{3}) & int64_t{1})));
  }
}

/// Count set bits in the `Cpus_allowed:` hex bitmask slice `txt[i..n)`, returning 0 on unexpected characters.
// local
[[nodiscard]] int64_t xal_count_cpus_mask(std::string txt, int64_t i, int64_t n, int64_t acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto c = al_at(txt, i);
    if ((c == int64_t{10}) || (c == int64_t{13})) {
      return acc;
    } else if ((c == int64_t{44}) || (c == int64_t{9}) || (c == int64_t{32})) {
      return xal_count_cpus_mask(txt, al_fx_add(i, int64_t{1}), n, acc);
    } else {
      const auto pc = xal_hex_popcnt(c);
      if (pc < int64_t{0}) {
        return int64_t{0};
      } else {
        return xal_count_cpus_mask(txt, al_fx_add(i, int64_t{1}), n, al_fx_add(acc, pc));
      }
    }
  }
}

/// True when ASCII byte `c` is space, tab, LF, or CR.
// local
[[nodiscard]] bool xal_cg_ws_p(int64_t c) {
  return ((c == int64_t{32}) || (c == int64_t{9}) || (c == int64_t{10}) || (c == int64_t{13}));
}

/// Advance `i` past ASCII spaces and tabs in `txt[i..n)`.
// local
[[nodiscard]] int64_t xal_cg_skip_hws(std::string txt, int64_t i, int64_t n) {
  if ((i < n) && ((al_at(txt, i) == int64_t{32}) || (al_at(txt, i) == int64_t{9}))) {
    return xal_cg_skip_hws(txt, al_fx_add(i, int64_t{1}), n);
  } else {
    return i;
  }
}

/// Advance `i` past ASCII whitespace (space, tab, LF, CR) in `txt[i..n)`.
// local
[[nodiscard]] int64_t xal_cg_skip_ws(std::string txt, int64_t i, int64_t n) {
  if ((i < n) && xal_cg_ws_p(al_at(txt, i))) {
    return xal_cg_skip_ws(txt, al_fx_add(i, int64_t{1}), n);
  } else {
    return i;
  }
}

/// True when `txt[i..n)` holds only ASCII whitespace (rejecting malformed trailing tokens).
// local
[[nodiscard]] bool xal_cg_trailing_ws_p(std::string txt, int64_t i, int64_t n) {
  return (xal_cg_skip_ws(txt, i, n) >= n);
}

/// Overflow-safe non-negative ASCII integer token parser returning `(cons val end-idx)`.
/// Returns `val >= 0` for exact values <= 10^16, `-2` for valid integers > 10^16 (no 61-bit wrap or BigInt), and `-1` if malformed.
[[nodiscard]] std::pair<int64_t, int64_t> xal_parse_u60_tok(std::string txt, int64_t i, int64_t n, int64_t acc, bool seen, bool ov) {
  if (i >= n) {
    return std::pair<int64_t, int64_t>{[&]() -> AlVal {
      if (seen) {
        if (ov) {
          return int64_t{-2};
        } else {
          return acc;
        }
      } else {
        return int64_t{-1};
      }
    }(), i};
  } else {
    const auto c = al_at(txt, i);
    if ((c >= int64_t{48}) && (c <= int64_t{57})) {
      if (ov || (acc > int64_t{10000000000000000LL})) {
        return xal_parse_u60_tok(txt, al_fx_add(i, int64_t{1}), n, acc, true, true);
      } else {
        return xal_parse_u60_tok(
          txt,
          al_fx_add(i, int64_t{1}),
          n,
          al_fx_add(al_fx_mul(acc, int64_t{10}), al_fx_sub(c, int64_t{48})),
          true,
          false
        );
      }
    } else if (xal_cg_ws_p(c)) {
      return std::pair<int64_t, int64_t>{[&]() -> AlVal {
        if (seen) {
          if (ov) {
            return int64_t{-2};
          } else {
            return acc;
          }
        } else {
          return int64_t{-1};
        }
      }(), i};
    } else {
      return std::pair<int64_t, int64_t>{int64_t{-1}, i};
    }
  }
}

/// Parse one cgroup memory limit file (`memory.max` or `memory.limit_in_bytes`) as exact bytes (`>= 0`),
/// `-2` for valid overflow/unlimited values (> 10^16 bytes), or `-1` for `max`, empty, or malformed text.
[[nodiscard]] int64_t xal_parse_cg_mem_bytes(std::string txt) {
  const auto n = al_len(txt);
  const auto i0 = xal_cg_skip_ws(txt, int64_t{0}, n);
  if (i0 >= n) {
    return int64_t{-1};
  } else {
    const auto pr = xal_parse_u60_tok(txt, i0, n, int64_t{0}, false, false);
    const auto v = al_head(pr);
    if ((!(v == int64_t{-1})) && xal_cg_trailing_ws_p(txt, al_tail(pr), n)) {
      return v;
    } else {
      return int64_t{-1};
    }
  }
}

/// Parse cgroup v2 `cpu.max` (`"<quota|max> <period>"`) into effective integer CPU count `>= 1`, or `-1` if unlimited/invalid.
/// Clamps zero or fractional (< 1 CPU) quotas to `1` and rejects period `<= 0` without dividing by zero.
[[nodiscard]] int64_t xal_parse_cg2_cpu_max(std::string txt) {
  const auto n = al_len(txt);
  const auto i0 = xal_cg_skip_ws(txt, int64_t{0}, n);
  if (i0 >= n) {
    return int64_t{-1};
  } else if ((al_fx_add(i0, int64_t{3}) <= n) &&
    al_string_eq_at(txt, i0, "max") &&
    ((al_fx_add(i0, int64_t{3}) == n) || xal_cg_ws_p(al_at(txt, al_fx_add(i0, int64_t{3}))))) {
    return int64_t{-1};
  } else {
    const auto qr = xal_parse_u60_tok(txt, i0, n, int64_t{0}, false, false);
    const auto qv = al_head(qr);
    const auto i1 = al_tail(qr);
    const auto i2 = xal_cg_skip_hws(txt, i1, n);
    if ((qv == int64_t{-1}) || (i2 == i1) || (i2 >= n)) {
      return int64_t{-1};
    } else {
      const auto pr = xal_parse_u60_tok(txt, i2, n, int64_t{0}, false, false);
      const auto pv = al_head(pr);
      if ((pv <= int64_t{0}) || (!(xal_cg_trailing_ws_p(txt, al_tail(pr), n)))) {
        return int64_t{-1};
      } else if (qv == int64_t{-2}) {
        return int64_t{-1};
      } else {
        const auto cpus = al_fx_div(qv, pv);
        if (cpus < int64_t{1}) {
          return int64_t{1};
        } else {
          return cpus;
        }
      }
    }
  }
}

/// Parse cgroup v1 `cpu.cfs_quota_us` and `cpu.cfs_period_us` texts into effective CPU count `>= 1`, or `-1` if unlimited/invalid.
/// Treats negative quotas (e.g. `-1`) and huge overflows as unlimited, clamps `0`/fractional quotas to `1`, and guards `period <= 0`.
[[nodiscard]] int64_t xal_parse_cg1_cpu_quota(std::string qtxt, std::string ptxt) {
  const auto qn = al_len(qtxt);
  const auto qi = xal_cg_skip_ws(qtxt, int64_t{0}, qn);
  const auto pn = al_len(ptxt);
  const auto pi = xal_cg_skip_ws(ptxt, int64_t{0}, pn);
  if ((qi >= qn) || (pi >= pn)) {
    return int64_t{-1};
  } else if (al_at(qtxt, qi) == int64_t{45}) {
    return int64_t{-1};
  } else {
    const auto qr = xal_parse_u60_tok(qtxt, qi, qn, int64_t{0}, false, false);
    const auto qv = al_head(qr);
    const auto pr = xal_parse_u60_tok(ptxt, pi, pn, int64_t{0}, false, false);
    const auto pv = al_head(pr);
    if ((qv == int64_t{-1}) ||
      (qv == int64_t{-2}) ||
      (!(xal_cg_trailing_ws_p(qtxt, al_tail(qr), qn)))) {
      return int64_t{-1};
    } else if ((pv <= int64_t{0}) || (!(xal_cg_trailing_ws_p(ptxt, al_tail(pr), pn)))) {
      return int64_t{-1};
    } else {
      const auto cpus = al_fx_div(qv, pv);
      if (cpus < int64_t{1}) {
        return int64_t{1};
      } else {
        return cpus;
      }
    }
  }
}

/// Trim trailing CR and `/` bytes from a cgroup relative path slice.
// local
[[nodiscard]] int64_t xal_cg_trim_end(std::string s, int64_t e) {
  if ((e > int64_t{0}) &&
    ((al_at(s, al_fx_sub(e, int64_t{1})) == int64_t{13}) ||
      (al_at(s, al_fx_sub(e, int64_t{1})) == int64_t{47}))) {
    return xal_cg_trim_end(s, al_fx_sub(e, int64_t{1}));
  } else {
    return e;
  }
}

/// Sanitize a relative cgroup path from `/proc/self/cgroup` into `""` (root) or `"/..."`, returning nil on traversal/NUL.
[[nodiscard]] std::optional<std::string> xal_cg_sanitize_path(std::string raw) {
  const auto e = xal_cg_trim_end(raw, al_len(raw));
  const auto p = al_sub(raw, int64_t{0}, e);
  if (e == int64_t{0}) {
    return "";
  } else if (!(al_at_c<0>(p) == int64_t{47})) {
    return std::nullopt;
  } else if (al_bytes_find_byte(p, int64_t{0}, int64_t{0}) >= int64_t{0}) {
    return std::nullopt;
  } else if (al_equal(p, "/..") ||
    (al_string_find(p, "/../", int64_t{0}) >= int64_t{0}) ||
    ((e >= int64_t{3}) && al_string_eq_at(p, al_fx_sub(e, int64_t{3}), "/.."))) {
    return std::nullopt;
  } else {
    return p;
  }
}

/// True when comma-separated cgroup v1 controller list `ctrls[i..n)` contains an exact match for `want`.
// local
[[nodiscard]] bool xal_cg_ctrl_has_p(std::string ctrls, int64_t i, int64_t n, std::string want) {
  if (i >= n) {
    return false;
  } else {
    const auto cm = al_bytes_find_byte(ctrls, i, int64_t{44});
    const auto end = al_if((cm < int64_t{0}), [&]() { return n; }, [&]() { return cm; });
    if ((al_fx_sub(end, i) == al_len(want)) && al_string_eq_at(ctrls, i, want)) {
      return true;
    } else if (cm < int64_t{0}) {
      return false;
    } else {
      return xal_cg_ctrl_has_p(ctrls, al_fx_add(cm, int64_t{1}), n, want);
    }
  }
}

/// Extract the sanitized cgroup v2 (`0::`) relative path from `/proc/self/cgroup` text, or nil if absent/invalid.
[[nodiscard]] std::optional<std::string> xal_cg_find_v2_path(std::string txt) {
  const auto pos = [&]() -> AlVal {
    if (al_string_eq_at(txt, int64_t{0}, "0::")) {
      return int64_t{0};
    } else {
      const auto p = al_string_find(txt, "\n0::", int64_t{0});
      if (p < int64_t{0}) {
        return int64_t{-1};
      } else {
        return al_fx_add(p, int64_t{1});
      }
    }
  }();
  if (pos < int64_t{0}) {
    return std::nullopt;
  } else {
    const auto st = al_fx_add(pos, int64_t{3});
    const auto nl = al_bytes_find_byte(txt, st, int64_t{10});
    return xal_cg_sanitize_path(al_sub(txt, st, al_if((nl < int64_t{0}), [&]() { return al_len(txt); }, [&]() { return nl; })));
  }
}

/// Scan `/proc/self/cgroup` lines `i..n` for a cgroup v1 hierarchy line naming controller `ctrl`, returning its sanitized path or nil.
[[nodiscard]] std::optional<std::string> xal_cg_find_v1_path_loop(std::string txt, int64_t i, int64_t n, std::string ctrl) {
  if (i >= n) {
    return std::nullopt;
  } else {
    const auto nl = al_bytes_find_byte(txt, i, int64_t{10});
    const auto le = al_if((nl < int64_t{0}), [&]() { return n; }, [&]() { return nl; });
    const auto nxt = al_if((nl < int64_t{0}), [&]() { return n; }, [&]() { return al_fx_add(nl, int64_t{1}); });
    const auto c1 = al_bytes_find_byte(txt, i, int64_t{58});
    const auto c2 = (((c1 > i) && (c1 < le)) ? al_bytes_find_byte(txt, al_fx_add(c1, int64_t{1}), int64_t{58}) : int64_t{-1});
    if ((c2 > c1) &&
      (c2 < le) &&
      (!((al_fx_sub(c1, i) == int64_t{1}) && (al_at(txt, i) == int64_t{48}))) &&
      xal_cg_ctrl_has_p(txt, al_fx_add(c1, int64_t{1}), c2, ctrl)) {
      return xal_cg_sanitize_path(al_sub(txt, al_fx_add(c2, int64_t{1}), le));
    } else {
      return xal_cg_find_v1_path_loop(txt, nxt, n, ctrl);
    }
  }
}

/// Extract the sanitized cgroup v1 relative path for controller `ctrl` from `/proc/self/cgroup` text, or nil if absent.
[[nodiscard]] std::optional<std::string> xal_cg_find_v1_path(std::string txt, std::string ctrl) {
  return xal_cg_find_v1_path_loop(txt, int64_t{0}, al_len(txt), ctrl);
}

/// Read one cgroup memory limit file as exact bytes (`>= 0`), or `-1` for `max`, overflow (> 10^16 B), missing, or bad text.
// local
// effects: (!fs-ro !try)
[[nodiscard]] int64_t xal_cg_read_mem_limit(std::string path) {
  const auto r = al_try([=]() -> AlVal {
    return al_read_file(path);
  });
  if (al_eq(al_at_c<0>(r), al_sym("ok")) && al_is_str(al_at_c<1>(r))) {
    const auto v = xal_parse_cg_mem_bytes(al_at_c<1>(r));
    if (v >= int64_t{0}) {
      return v;
    } else {
      return int64_t{-1};
    }
  } else {
    return int64_t{-1};
  }
}

/// Drop the last `/` component of cgroup path `cg`, reaching "" at the root.
// local
[[nodiscard]] std::string xal_cg_parent(std::string cg) {
  const auto sl = xal_xif_last_slash(cg, int64_t{0}, al_len(cg), int64_t{-1});
  if (sl <= int64_t{0}) {
    return "";
  } else {
    return al_sub(cg, int64_t{0}, sl);
  }
}

/// Smallest finite cgroup memory limit (`base + cg + "/" + fname`) from `cg` up to root, or `-1`.
// local
// effects: (!fs-ro !try)
[[nodiscard]] int64_t xal_cg_mem_walk(std::string base, std::string cg, std::string fname, int64_t best) {
  const auto v = xal_cg_read_mem_limit(al_cat(base, cg, "/", fname));
  const auto nb = al_if(((v >= int64_t{0}) && ((best < int64_t{0}) || (v < best))), [&]() { return v; }, [&]() { return best; });
  if (al_equal(cg, "")) {
    return nb;
  } else {
    return xal_cg_mem_walk(base, xal_cg_parent(cg), fname, nb);
  }
}

/// Smallest finite cgroup v2 `cpu.max` CPU count (`>= 1`) from `cg` up to root, or `-1`.
// local
// effects: (!fs-ro !try)
[[nodiscard]] int64_t xal_cg2_cpu_walk(std::string cg, int64_t best) {
  const auto r = al_try([=]() -> AlVal {
    return al_read_file(al_cat("/sys/fs/cgroup", cg, "/cpu.max"));
  });
  const auto v = al_if((al_eq(al_at_c<0>(r), al_sym("ok")) && al_is_str(al_at_c<1>(r))), [&]() { return xal_parse_cg2_cpu_max(al_at_c<1>(r)); }, [&]() { return int64_t{-1}; });
  const auto nb = al_if(((v >= int64_t{1}) && ((best < int64_t{1}) || (v < best))), [&]() { return v; }, [&]() { return best; });
  if (al_equal(cg, "")) {
    return nb;
  } else {
    return xal_cg2_cpu_walk(xal_cg_parent(cg), nb);
  }
}

/// Smallest finite cgroup v1 `cpu.cfs_quota_us` / `cpu.cfs_period_us` CPU count (`>= 1`) from `cg` up to root, or `-1`.
// local
// effects: (!fs-ro !try)
[[nodiscard]] int64_t xal_cg1_cpu_walk(std::string base, std::string cg, int64_t best) {
  const auto rq = al_try([=]() -> AlVal {
    return al_read_file(al_cat(base, cg, "/cpu.cfs_quota_us"));
  });
  const auto rp = [&]() -> AlVal {
    if (al_eq(al_at_c<0>(rq), al_sym("ok")) && al_is_str(al_at_c<1>(rq))) {
      return al_try([=]() -> AlVal {
        return al_read_file(al_cat(base, cg, "/cpu.cfs_period_us"));
      });
    } else {
      return std::vector<AlVal>{al_sym("err"), ""};
    }
  }();
  const auto v = [&]() -> AlVal {
    if (al_eq(al_at_c<0>(rq), al_sym("ok")) &&
      al_is_str(al_at_c<1>(rq)) &&
      al_eq(al_at_c<0>(rp), al_sym("ok")) &&
      al_is_str(al_at_c<1>(rp))) {
      return xal_parse_cg1_cpu_quota(al_at_c<1>(rq), al_at_c<1>(rp));
    } else {
      return int64_t{-1};
    }
  }();
  const auto nb = al_if(((v >= int64_t{1}) && ((best < int64_t{1}) || (v < best))), [&]() { return v; }, [&]() { return best; });
  if (al_equal(cg, "")) {
    return nb;
  } else {
    return xal_cg1_cpu_walk(base, xal_cg_parent(cg), nb);
  }
}

/// Effective `(cons mem-kb cpu-quota)` from cgroup v2 (`memory.max`, `cpu.max`) with cgroup v1 fallback, or `(-1 . -1)`.
// local
// effects: (!fs-ro !try)
[[nodiscard]] std::pair<int64_t, int64_t> xal_cg_limits() {
  const auto r = al_try([=]() -> AlVal {
    return al_read_file("/proc/self/cgroup");
  });
  if (!(al_eq(al_at_c<0>(r), al_sym("ok")) && al_is_str(al_at_c<1>(r)))) {
    return std::pair<int64_t, int64_t>{int64_t{-1}, int64_t{-1}};
  } else {
    const auto txt = al_at_c<1>(r);
    const auto v2 = xal_cg_find_v2_path(txt);
    const auto m2 = al_if(al_is_null(v2), [&]() { return int64_t{-1}; }, [&]() { return xal_cg_mem_walk("/sys/fs/cgroup", (*v2), "memory.max", int64_t{-1}); });
    const auto c2 = al_if(al_is_null(v2), [&]() { return int64_t{-1}; }, [&]() { return xal_cg2_cpu_walk((*v2), int64_t{-1}); });
    const auto m1 = [&]() -> AlVal {
      if (m2 >= int64_t{0}) {
        return m2;
      } else {
        const auto mp = xal_cg_find_v1_path(txt, "memory");
        if (al_is_null(mp)) {
          return int64_t{-1};
        } else {
          return xal_cg_mem_walk("/sys/fs/cgroup/memory", (*mp), "memory.limit_in_bytes", int64_t{-1});
        }
      }
    }();
    const auto c1 = [&]() -> AlVal {
      if (c2 >= int64_t{1}) {
        return c2;
      } else {
        const auto cp = xal_cg_find_v1_path(txt, "cpu");
        if (al_is_null(cp)) {
          return int64_t{-1};
        } else {
          const auto q0 = xal_cg1_cpu_walk("/sys/fs/cgroup/cpu", (*cp), int64_t{-1});
          if (q0 >= int64_t{1}) {
            return q0;
          } else {
            return xal_cg1_cpu_walk("/sys/fs/cgroup/cpu,cpuacct", (*cp), int64_t{-1});
          }
        }
      }
    }();
    return std::pair<int64_t, int64_t>{al_if((m1 < int64_t{0}), [&]() { return int64_t{-1}; }, [&]() { return al_fx_div(m1, int64_t{1024}); }), c1};
  }
}

/// Return the byte offset right after line-anchored `key` in `txt` (at offset 0 or after `\n`), or `-1`.
// local
[[nodiscard]] int64_t xal_find_line_val_pos(std::string txt, std::string key) {
  if (al_string_eq_at(txt, int64_t{0}, key)) {
    return al_len(key);
  } else {
    const auto p = al_string_find(txt, al_cat("\n", key), int64_t{0});
    if (p < int64_t{0}) {
      return int64_t{-1};
    } else {
      return al_fx_add(al_fx_add(p, int64_t{1}), al_len(key));
    }
  }
}

/// Pure worker-count computation combining CPU affinity (`ncpu`), host `MemAvailable:` KiB (`avail-kb`, `-2` = >10^16, `-1` = unknown),
/// cgroup memory KiB (`cg-mem-kb`, `-1` = none), and cgroup CPU quota (`cg-cpu`, `-1` = none); always returns `1..12`.
[[nodiscard]] int64_t xal_compute_default_workers(int64_t ncpu, int64_t avail_kb, int64_t cg_mem_kb, int64_t cg_cpu) {
  const auto eff_mem = [&]() -> AlVal {
    if (cg_mem_kb >= int64_t{0}) {
      if ((avail_kb == int64_t{-1}) || (avail_kb == int64_t{-2}) || (cg_mem_kb < avail_kb)) {
        return cg_mem_kb;
      } else {
        return avail_kb;
      }
    } else {
      return avail_kb;
    }
  }();
  const auto cap = (((eff_mem == int64_t{-2}) || (eff_mem >= int64_t{16777216})) ? int64_t{12} : int64_t{4});
  const auto base_cpu = ((ncpu <= int64_t{0}) ? int64_t{4} : ncpu);
  const auto eff_cpu = al_if(((cg_cpu >= int64_t{1}) && (cg_cpu < base_cpu)), [&]() { return cg_cpu; }, [&]() { return base_cpu; });
  const auto res = al_if((eff_cpu > cap), [&]() { return cap; }, [&]() { return eff_cpu; });
  if (res < int64_t{1}) {
    return int64_t{1};
  } else {
    return res;
  }
}

/// Auto-scale default `--workers 0` from `/proc/self/status` `Cpus_allowed:`, `/proc/meminfo` `MemAvailable:`,
/// and cgroup v2/v1 CPU & memory limits; always clamped to `1..12` (or `1..4` under < 16 GiB).
// effects: (!fs-ro !try)
[[nodiscard]] int64_t xal_default_workers() {
  const auto rs = al_try([=]() -> AlVal {
    return al_read_file("/proc/self/status");
  });
  const auto ncpu = [&]() -> AlVal {
    if (al_eq(al_at_c<0>(rs), al_sym("ok")) && al_is_str(al_at_c<1>(rs))) {
      const auto txt = al_at_c<1>(rs);
      const auto pos = xal_find_line_val_pos(txt, "Cpus_allowed:");
      if (pos < int64_t{0}) {
        return int64_t{0};
      } else {
        return xal_count_cpus_mask(txt, pos, al_len(txt), int64_t{0});
      }
    } else {
      return int64_t{0};
    }
  }();
  const auto rm = al_try([=]() -> AlVal {
    return al_read_file("/proc/meminfo");
  });
  const auto avail = [&]() -> AlVal {
    if (al_eq(al_at_c<0>(rm), al_sym("ok")) && al_is_str(al_at_c<1>(rm))) {
      const auto txt = al_at_c<1>(rm);
      const auto pos = xal_find_line_val_pos(txt, "MemAvailable:");
      if (pos < int64_t{0}) {
        return int64_t{-1};
      } else {
        const auto st = xal_cg_skip_hws(txt, pos, al_len(txt));
        return al_head(xal_parse_u60_tok(txt, st, al_len(txt), int64_t{0}, false, false));
      }
    } else {
      return int64_t{-1};
    }
  }();
  const auto cg = xal_cg_limits();
  return xal_compute_default_workers(ncpu, avail, al_head(cg), al_tail(cg));
}

/// Deduplicate path list `xs` preserving first-seen order so `/usr/bin/stat` never stats shared ancestors repeatedly.
// local
[[nodiscard]] XalStrlist xal_dedup_paths(XalStrlist xs, XalStrset seen, XalStrlist acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(xs);
    if (al_has(seen, p)) {
      return xal_dedup_paths(al_tail(xs), seen, acc);
    } else {
      return xal_dedup_paths(al_tail(xs), al_put(seen, p, true), al_cons(p, acc));
    }
  }
}

/// Zip unique paths `ps` with their `/usr/bin/stat` output lines `ls` into a path -> line map.
// local
[[nodiscard]] std::unordered_map<std::string, std::string> xal_zip_stat_map(XalStrlist ps, XalStrlist ls, std::unordered_map<std::string, std::string> acc) {
  if (al_is_null(ps) || al_is_null(ls)) {
    return acc;
  } else {
    return xal_zip_stat_map(al_tail(ps), al_tail(ls), al_put(acc, al_head(ps), al_head(ls)));
  }
}

/// Reconstruct stat lines in exact `all-p` order from deduplicated map `smap` (nil if any lookup fails).
// local
[[nodiscard]] AlVal xal_expand_stat_lines(XalStrlist ps, std::unordered_map<std::string, std::string> smap, XalStrlist acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    const auto ln = al_get(smap, al_head(ps));
    if (al_is_null(ln)) {
      return nullptr;
    } else {
      return xal_expand_stat_lines(al_tail(ps), smap, al_cons(ln, acc));
    }
  }
}

/// Zero-shell Linux fast-path preflight using one direct deduplicated `/usr/bin/stat` call (plus optional direct `mktemp -d` if `odir` is shared).
/// Returns `(values status private-dir key-path secret stage-info comp-sfp)`.
// local
// effects: (!fs-ro !exec !try)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal, AlVal> xal_preflight_linux_fast(std::string cdir_clean, std::string cdir_r, std::string raw_kd, std::string kdir_r, std::string kf_r, std::string od_r, AlVal comp_r, std::string me) {
  const auto rd = al_try([=]() -> AlVal {
    return sys_readdir(cdir_r);
  });
  const auto bad_pfx = (((!(al_equal(cdir_r, cdir_clean))) && (!al_is_null(xal_path_symlink_hit(cdir_r)))) ||
    (!al_is_null(xal_path_symlink_hit(raw_kd))) ||
    ((!(al_equal(kdir_r, raw_kd))) && (!al_is_null(xal_path_symlink_hit(kdir_r)))));
  if (al_truthy(bad_pfx) || (!(al_eq(al_at_c<0>(rd), al_sym("ok"))))) {
    return std::make_tuple(al_sym("fallback"), nullptr, nullptr, nullptr, nullptr, nullptr);
  } else {
    const auto ents = al_at_c<1>(rd);
    const auto [need_tmp, need_old] = xal_scan_reap_needs_loop(ents, nullptr, nullptr);
    if (al_truthy(need_tmp) || al_truthy(need_old)) {
      return std::make_tuple(al_sym("fallback"), nullptr, nullptr, nullptr, nullptr, nullptr);
    } else {
      const auto anc_c = xal_ancestors_list(cdir_r, nullptr);
      const auto anc_k = xal_ancestors_list(kdir_r, nullptr);
      const auto anc_o = xal_ancestors_list(od_r, nullptr);
      const auto epaths = xal_join_dir_entries(cdir_r, ents, nullptr);
      const auto has_c = (al_is_str(comp_r) && (al_len(comp_r) > int64_t{0}));
      const auto core = al_if(al_truthy(has_c), [&]() { return al_list(cdir_r, kdir_r, kf_r, od_r, comp_r); }, [&]() { return al_list(cdir_r, kdir_r, kf_r, od_r); });
      const auto all_p = al_append(core, al_append(anc_c, al_append(anc_k, al_append(anc_o, epaths))));
      const auto uniq_p = xal_dedup_paths(all_p, AlMap{}, nullptr);
      const auto ulines = xal_stat_linux_batched(uniq_p, nullptr);
      const auto lines = al_if(al_is_null(ulines), [&]() { return nullptr; }, [&]() { return xal_expand_stat_lines(all_p, xal_zip_stat_map(uniq_p, ulines, {}), nullptr); });
      if (al_is_null(lines)) {
        return std::make_tuple(al_sym("fallback"), nullptr, nullptr, nullptr, nullptr, nullptr);
      } else {
        return xal_preflight_linux_verify(
          cdir_r,
          kf_r,
          od_r,
          me,
          al_truthy(has_c),
          xal_list_len(anc_c),
          xal_list_len(anc_k),
          xal_list_len(anc_o),
          lines
        );
      }
    }
  }
}

/// Combined fast-path preflight verifying cache-dir, key-file, cache entries, out-dir ancestors, and optional compiler stat fp.
/// Uses direct zero-shell `/usr/bin/stat` on Linux and falls back to the portable POSIX shell script on macOS/reap/UPG cases.
// local
// effects: (!fs-ro !exec !try)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal, AlVal> xal_preflight_build_ex(auto cache_dir, auto out_elf, auto comp_r) {
  if (al_is_null(cache_dir) ||
    (al_len(cache_dir) == int64_t{0}) ||
    al_truthy(xal_has_bad_ctrl_p(cache_dir)) ||
    (!al_is_null(xal_path_symlink_hit(cache_dir)))) {
    return std::make_tuple(al_sym("bad-cache"), nullptr, nullptr, nullptr, nullptr, nullptr);
  } else {
    const auto env_buf = xal_read_proc_env();
    const auto cdir_clean = xal_strip_trail_slashes(cache_dir);
    const auto cdir_lst = xal_lstat_or_err(cdir_clean);
    if (al_is_null(env_buf)) {
      return std::make_tuple(al_sym("fallback"), nullptr, nullptr, nullptr, nullptr, nullptr);
    } else if (al_eq(cdir_lst, al_sym("err")) ||
      (al_truthy(cdir_lst) && ((al_nth(int64_t{2}, cdir_lst) & int64_t{61440}) == int64_t{40960}))) {
      return std::make_tuple(al_sym("bad-cache"), nullptr, nullptr, nullptr, nullptr, nullptr);
    } else {
      const auto [raw_kf, _exp_kf] = xal_default_key_from_env(env_buf);
      const auto raw_kd = al_if((al_truthy(raw_kf) && (al_len(raw_kf) > int64_t{1}) && (al_at_c<0>(raw_kf) == int64_t{47})), [&]() { return xal_strip_trail_slashes(xal_path_dirname(raw_kf)); }, [&]() { return nullptr; });
      const auto raw_od = xal_path_dirname(out_elf);
      const auto cdir_r = al_if((al_truthy(cdir_lst) && al_truthy(al_nth(int64_t{3}, cdir_lst))), [&]() { return xal_realpath_missing(cdir_clean); }, [&]() { return nullptr; });
      const auto kd_lst = al_if(al_truthy(raw_kd), [&]() { return xal_lstat_quiet(raw_kd); }, [&]() { return nullptr; });
      const auto kd_sym = al_and(
        kd_lst,
        [&]() -> AlVal {
          return ((al_nth(int64_t{2}, kd_lst) & int64_t{61440}) == int64_t{40960});
        }
      );
      const auto kdir_r = al_if((al_truthy(kd_lst) && al_truthy(al_nth(int64_t{3}, kd_lst)) && (!al_truthy(kd_sym))), [&]() { return xal_realpath_missing(raw_kd); }, [&]() { return nullptr; });
      const auto kf_r = al_if(al_truthy(kdir_r), [&]() { return xal_path_join(kdir_r, xal_path_basename(raw_kf)); }, [&]() { return nullptr; });
      const auto kf_lst = al_if(al_truthy(kf_r), [&]() { return xal_lstat_quiet(kf_r); }, [&]() { return nullptr; });
      const auto od_r = xal_realpath_missing(raw_od);
      const auto od_st = al_if(al_truthy(od_r), [&]() { return xal_stat_quiet(od_r); }, [&]() { return nullptr; });
      if (al_truthy(kd_sym)) {
        return std::make_tuple(al_sym("bad-key"), nullptr, nullptr, nullptr, nullptr, nullptr);
      } else if (al_is_null(cdir_r) ||
        al_is_null(kdir_r) ||
        al_is_null(kf_r) ||
        al_is_null(kf_lst) ||
        (!((al_nth(int64_t{2}, kf_lst) & int64_t{61440}) == int64_t{32768})) ||
        al_is_null(od_r) ||
        al_is_null(od_st) ||
        (!(al_truthy(al_nth(int64_t{3}, od_st))))) {
        return std::make_tuple(al_sym("fallback"), nullptr, nullptr, nullptr, nullptr, nullptr);
      } else {
        const auto me = xal_read_proc_euid();
        if (al_is_str(me)) {
          const auto [lst, ldir, lkp, lsec, lsinfo, lcfp] = xal_preflight_linux_fast(cdir_clean, cdir_r, raw_kd, kdir_r, kf_r, od_r, comp_r, me);
          if (!(al_eq(lst, al_sym("fallback")))) {
            return std::make_tuple(lst, ldir, lkp, lsec, lsinfo, lcfp);
          } else {
            return xal_preflight_build_sh(cdir_clean, cdir_r, raw_kd, kdir_r, kf_r, od_r);
          }
        } else {
          return xal_preflight_build_sh(cdir_clean, cdir_r, raw_kd, kdir_r, kf_r, od_r);
        }
      }
    }
  }
}

/// Single-shell portable preflight fallback (used on macOS/BSD, UPG ancestors, reaping, or concurrent stat races).
// local
// effects: (!fs-ro !exec !try)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal, AlVal> xal_preflight_build_sh(std::string cdir_clean, std::string cdir_r, std::string raw_kd, std::string kdir_r, std::string kf_r, std::string od_r) {
  const auto [need_tmp, need_old] = xal_cache_reap_needs(cdir_r);
  const auto script = al_cat("set -eu; umask 077; LC_ALL=C; export LC_ALL; ", "rc=$1; cdir=$2; rkd=$3; kdir=$4; kf=$5; odir=$6; ", xal_bsd_host_script(), xal_chk_pfx_script(), xal_sh_me_script(), xal_pgsafe_defs_script(), "chk_pfx \"$rc\" && { [ \"$rc\" = \"$cdir\" ] || chk_pfx \"$cdir\"; } || exit 11; ", "[ ! -L \"$rc\" ] && [ -d \"$cdir\" ] && [ ! -L \"$cdir\" ] || exit 11; ", "[ ! -L \"$rkd\" ] && [ -d \"$kdir\" ] && [ ! -L \"$kdir\" ] && [ -f \"$kf\" ] && [ ! -L \"$kf\" ] || exit 12; ", "[ -d \"$odir\" ] && [ ! -L \"$odir\" ] || exit 10; ", "set -- \"$cdir\" \"$kdir\" \"$kf\" \"$odir\"; ", "_n_c=0; _p=$cdir; while :; do set -- \"$@\" \"$_p\"; _n_c=$((_n_c+1)); [ \"$_p\" != / ] || break; _p=${_p%/*}; _p=${_p:-/}; done; ", "_n_k=0; _p=$kdir; while :; do set -- \"$@\" \"$_p\"; _n_k=$((_n_k+1)); [ \"$_p\" != / ] || break; _p=${_p%/*}; _p=${_p:-/}; done; ", "_n_o=0; _p=$odir; while :; do set -- \"$@\" \"$_p\"; _n_o=$((_n_o+1)); [ \"$_p\" != / ] || break; _p=${_p%/*}; _p=${_p:-/}; done; ", "_n_e=0; _over=0; ", "for _e in \"$cdir\"/* \"$cdir\"/.[!.]* \"$cdir\"/..?*; do ", "case \"${_e##*/}\" in '*'|'.[!.]*'|'..?*') [ -e \"$_e\" ] || [ -L \"$_e\" ] || continue;; esac; ", "_n_e=$((_n_e+1)); if [ \"$_n_e\" -gt 200 ]; then _over=1; break; fi; ", "set -- \"$@\" \"$_e\"; done; ", "if [ \"$_over\" -eq 1 ]; then exit 10; fi; ", "_st=$(/usr/bin/stat -c '%u %a %h %F' -- \"$@\" 2>/dev/null) || exit 10; ", "_nl=$(printf '\\n_'); _nl=${_nl%_}; ", "_k=0; _e1=$((4+_n_c)); _e2=$((_e1+_n_k)); _e3=$((_e2+_n_o)); _ou=; _oa=; ", "chk_anc() { [ \"$_f\" = directory ] || exit $2; ", "[ \"$_u\" = \"$me\" ] || [ \"$_u\" = 0 ] || exit $2; ", "[ $((0$_a & 022)) -eq 0 ] || [ $((0$_a & 01000)) -ne 0 ] || pgsafe \"$1\" \"$_a\" || exit $2; }; ", "set -f; IFS=$_nl; for _ln in $_st; do _k=$((_k+1)); [ $# -gt 0 ] || exit 10; ", "_u=${_ln%% *}; _r=${_ln#* }; _a=${_r%% *}; _r=${_r#* }; _h=${_r%% *}; _f=${_r#* }; ", "if [ \"$_k\" -eq 1 ]; then [ \"$_f\" = directory ] && [ \"$_u\" = \"$me\" ] && { [ \"$_a\" = 700 ] || [ \"$_a\" = 2700 ]; } || exit 11; ", "elif [ \"$_k\" -eq 2 ]; then [ \"$_f\" = directory ] && [ \"$_u\" = \"$me\" ] && [ $((0$_a & 022)) -eq 0 ] || exit 12; ", "elif [ \"$_k\" -eq 3 ]; then [ \"$_u\" = \"$me\" ] && [ $((0$_a & 077)) -eq 0 ] && [ \"$_h\" = 1 ] && ", "{ [ \"$_f\" = 'regular file' ] || [ \"$_f\" = 'regular empty file' ]; } || exit 12; ", "elif [ \"$_k\" -eq 4 ]; then [ \"$_f\" = directory ] || exit 13; _ou=$_u; _oa=$_a; ", "elif [ \"$_k\" -le \"$_e1\" ]; then chk_anc \"$1\" 11; ", "elif [ \"$_k\" -le \"$_e2\" ]; then chk_anc \"$1\" 12; ", "elif [ \"$_k\" -le \"$_e3\" ]; then chk_anc \"$1\" 13; ", "else [ \"$_u\" = \"$me\" ] && [ $((0$_a & 022)) -eq 0 ] && [ \"$_h\" = 1 ] && ", "{ [ \"$_f\" = 'regular file' ] || [ \"$_f\" = 'regular empty file' ]; } || exit 11; fi; ", "shift; done; unset IFS; set +f; ", "[ \"$_k\" -eq $((_e3+_n_e)) ] && [ $# -eq 0 ] || exit 10; ", "directory=$cdir; ", al_if(al_truthy(need_tmp), [&]() { return xal_reap_stale_tmps_script(); }, [&]() { return ""; }), al_if(al_truthy(need_old), [&]() { return xal_reap_old_format_script(); }, [&]() { return ""; }), "if [ \"$_ou\" = \"$me\" ] && [ $((0$_oa & 022)) -eq 0 ]; then ", "printf 'P%s' \"$odir\"; ", "else _sd=$(/usr/bin/mktemp -d -- \"$odir/.alien-xao.XXXXXXXX\") || exit 13; printf 'S%s' \"$_sd\"; fi");
  const auto res = al_sys_exec(al_list("/bin/sh", "-c", script, "_", cdir_clean, cdir_r, raw_kd, kdir_r, kf_r, od_r), "");
  const auto rc = al_head(res);
  const auto out = al_head(al_tail(res));
  if (rc == int64_t{11}) {
    return std::make_tuple(al_sym("bad-cache"), nullptr, nullptr, nullptr, nullptr, nullptr);
  } else if (rc == int64_t{12}) {
    return std::make_tuple(al_sym("bad-key"), nullptr, nullptr, nullptr, nullptr, nullptr);
  } else if (rc == int64_t{13}) {
    return std::make_tuple(al_sym("bad-out"), nullptr, nullptr, nullptr, nullptr, nullptr);
  } else if ((!(rc == int64_t{0})) || (al_len(out) < int64_t{2})) {
    return std::make_tuple(al_sym("fallback"), nullptr, nullptr, nullptr, nullptr, nullptr);
  } else {
    const auto raw_sec = xal_read_input(kf_r);
    const auto sec = al_if(al_truthy(raw_sec), [&]() { return xal_trim_trail_lf(raw_sec, al_len(raw_sec)); }, [&]() { return nullptr; });
    const auto tag = al_at_c<0>(out);
    const auto spath = al_sub(out, int64_t{1}, al_len(out));
    const auto sinfo = al_if((tag == int64_t{80}), [&]() { return std::vector<AlVal>{al_sym("priv"), spath, ""}; }, [&]() { return std::vector<AlVal>{al_sym("stage"), spath}; });
    if (al_is_null(sec) || (al_len(sec) < int64_t{32})) {
      (void)(xal_cleanup_stage_info(sinfo));
      return std::make_tuple(al_sym("bad-key"), nullptr, nullptr, nullptr, nullptr, nullptr);
    } else {
      return std::make_tuple(al_sym("ok"), cdir_r, kf_r, sec, sinfo, nullptr);
    }
  }
}

/// Single-shell/native combined fast-path preflight verifying cache-dir, key-file, cache entries, and out-dir ancestors.
/// Returns (values status private-dir key-path secret stage-info) where status is 'ok, 'fallback, 'bad-cache, 'bad-key, or 'bad-out.
// effects: (!fs-ro !exec !try)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal> xal_preflight_build(auto cache_dir, auto out_elf) {
  const auto [st, dir, kp, sec, sinfo, _cfp] = xal_preflight_build_ex(cache_dir, out_elf, nullptr);
  return std::make_tuple(st, dir, kp, sec, sinfo);
}

/// Diagnose a --cache-dir that exists but cannot be searched, or that sits below a directory that cannot be searched,
/// returning a clear error string (nil when the directory is accessible or does not exist yet).
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xal_cache_dir_access_err(std::string cache_dir) {
  const auto c = xal_strip_trail_slashes(cache_dir);
  const auto st = xal_lstat_or_err(c);
  if (al_eq(st, al_sym("err"))) {
    return al_cat("Cannot access XAO cache directory (permission denied or not a directory): ", cache_dir);
  } else if (al_truthy(st) &&
    al_truthy(al_nth(int64_t{3}, st)) &&
    al_eq(xal_lstat_or_err(xal_path_join(c, ".")), al_sym("err"))) {
    return al_cat("Cannot access XAO cache directory (permission denied): ", cache_dir);
  } else {
    return nullptr;
  }
}

/// Encode typechecking, verification, float contraction, `-O2`, `--acr`/`--acr-coop`, and AArch64 LSE into the cache key.
[[nodiscard]] std::string xal_compiler_build_mode_ex(std::string tc_mode, bool verify_ir, std::string fpc, bool o2, std::string acr_mode, std::string a64_lse) {
  const auto m0 = xal_compiler_build_mode(tc_mode, verify_ir, fpc);
  const auto m1 = al_if(o2, [&]() { return al_cat(m0, "+O2"); }, [&]() { return m0; });
  const auto m2 = [&]() -> AlVal {
    if (al_equal(acr_mode, "acr")) {
      return al_cat(m1, "+acr");
    } else if (al_equal(acr_mode, "acr-coop")) {
      return al_cat(m1, "+acr-coop");
    } else {
      return m1;
    }
  }();
  return xal_compiler_build_mode_lse(m2, a64_lse);
}

/// Detect the `+O2` optimization suffix in a compiler build mode.
[[nodiscard]] bool xal_o2_mode_p(std::string mode) {
  return (al_string_find(mode, "+O2", int64_t{0}) >= int64_t{0});
}

/// Recover the ACR runtime mode (`"acr-coop"`, `"acr"`, or `""`) from a compiler build mode.
[[nodiscard]] std::string xal_acr_mode_of(std::string mode) {
  if (al_string_find(mode, "+acr-coop", int64_t{0}) >= int64_t{0}) {
    return "acr-coop";
  } else if (al_string_find(mode, "+acr", int64_t{0}) >= int64_t{0}) {
    return "acr";
  } else {
    return "";
  }
}

/// Recover the AArch64 LSE override flag (`"--no-a64-lse"`, `"--a64-lse"`, or `nil`) from a compiler build mode.
// local
[[nodiscard]] AlVal xal_a64_lse_dd_flag(std::string mode) {
  if (al_string_find(mode, "+no-a64-lse", int64_t{0}) >= int64_t{0}) {
    return "--no-a64-lse";
  } else if (al_string_find(mode, "+a64-lse", int64_t{0}) >= int64_t{0}) {
    return "--a64-lse";
  } else {
    return nullptr;
  }
}

/// Recover the AArch64 dotprod override flag (`"--no-a64-dotprod"`, `"--a64-dotprod"`, or `nil`) from a build mode.
// local
[[nodiscard]] AlVal xal_a64_dp_dd_flag(std::string mode) {
  if (al_string_find(mode, "+no-a64-dotprod", int64_t{0}) >= int64_t{0}) {
    return "--no-a64-dotprod";
  } else if (al_string_find(mode, "+a64-dotprod", int64_t{0}) >= int64_t{0}) {
    return "--a64-dotprod";
  } else {
    return nullptr;
  }
}

/// Compiler flags after `--` forwarded to user and stdlib compilation jobs (`--verify-ir` first for `xa-cli-verify-ir-p`).
[[nodiscard]] XalStrlist xal_build_dd_flags_ext(std::string mode) {
  const auto acr = xal_acr_mode_of(mode);
  const auto lse = xal_a64_lse_dd_flag(mode);
  const auto dp = xal_a64_dp_dd_flag(mode);
  return al_append(al_if(al_truthy(xal_verify_ir_mode_p(mode)), [&]() { return al_list("--verify-ir"); }, [&]() { return nullptr; }), al_append(al_if((al_string_find(mode, "+fp-contract=fast", int64_t{0}) >= int64_t{0}), [&]() { return al_list("--fp-contract=fast"); }, [&]() { return nullptr; }), al_append(al_if(xal_o2_mode_p(mode), [&]() { return al_list("-O2"); }, [&]() { return nullptr; }), al_append([&]() -> AlVal {
    if (al_equal(acr, "acr")) {
      return al_list("--acr");
    } else if (al_equal(acr, "acr-coop")) {
      return al_list("--acr-coop");
    } else {
      return nullptr;
    }
  }(), al_append(al_if(al_truthy(lse), [&]() { return al_list(lse); }, [&]() { return nullptr; }), al_if(al_truthy(dp), [&]() { return al_list(dp); }, [&]() { return nullptr; }))))));
}

/// Derive the exact compiler cache key directly from a 32-byte raw SHA-256 digest (identical to `xal-compiler-cache-key-tc`).
// local
[[nodiscard]] std::string xal_compiler_cache_key_sha(std::string target, std::string tc_mode, std::string raw_sha) {
  if (al_is_null(tc_mode) || al_equal(tc_mode, "")) {
    return xal_hash16_multi(al_list(xal_cache_format_ver(), target, raw_sha));
  } else {
    return xal_hash16_multi(al_list(xal_cache_format_ver(), target, al_cat("tc:", tc_mode), raw_sha));
  }
}

/// Query one Linux path's `dev:ino:size:mtime_ns:ctime_ns:mode_hex` stat fingerprint via direct `/usr/bin/stat`, or nil.
// local
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xal_stat_fp_one(std::string path) {
  const auto ex = al_sys_exec(al_list("/usr/bin/stat", "-c", "%d:%i:%s:%y:%z:%f", "--", path), "");
  if (al_head(ex) == int64_t{0}) {
    const auto out = al_head(al_tail(ex));
    const auto s = xal_trim_trail_lf(out, al_len(out));
    if (al_len(s) > int64_t{0}) {
      return s;
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Resolve the compiler's 32-byte raw SHA-256 digest via an HMAC-authenticated sidecar keyed by `(canon-path, stat-fp)`
/// to avoid re-reading and hashing the 32 MiB compiler binary on warm links; returns `(values raw-sha bytes-or-nil err)`.
// local
// effects: (!io !fs !try)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xal_resolve_comp_sha(std::string cache_dir, std::string secret, std::string compiler_bin, AlVal comp_r, AlVal comp_sfp) {
  const auto comp_st0 = al_if(al_is_str(comp_r), [&]() { return xal_stat_quiet(comp_r); }, [&]() { return nullptr; });
  const auto can_fp = (al_is_str(comp_r) && al_is_str(comp_sfp) && (!al_is_null(comp_st0)));
  const auto fp_path = [&]() -> AlVal {
    if (al_truthy(can_fp)) {
      return xal_path_join(
        cache_dir,
        al_cat("_compfp_", xal_hash16_multi(al_list("comp-fp-v1", comp_r, comp_sfp)), ".fp")
      );
    } else {
      return nullptr;
    }
  }();
  const auto hit = al_if(al_truthy(fp_path), [&]() { return xal_read_authentic(secret, fp_path); }, [&]() { return nullptr; });
  if (al_is_str(hit) &&
    (al_len(hit) == int64_t{32}) &&
    al_equal(comp_st0, xal_stat_quiet(comp_r))) {
    return std::make_tuple(hit, nullptr, nullptr);
  } else {
    const auto bytes = xal_read_input(compiler_bin);
    if (al_is_null(bytes)) {
      return std::make_tuple(nullptr, nullptr, al_cat("Cannot read native compiler: ", compiler_bin));
    } else {
      const auto raw_sha = al_sha256(bytes);
      if (al_truthy(fp_path) && al_equal(comp_st0, xal_stat_quiet(comp_r))) {
        [[maybe_unused]] const auto _w = al_try([=]() -> AlVal {
          return xal_atomic_write_auth(secret, raw_sha, fp_path, int64_t{384}, "cfp");
        });
        (void)(nullptr);
      }
      return std::make_tuple(raw_sha, bytes, nullptr);
    }
  }
}

/// Cache key for `_runtime_acr_<sha>.xao2`: keyed per compiler binary and target so one ACR runtime serves all modes.
[[nodiscard]] std::string xal_rt_acr_key(std::string target, std::string comp_key, auto comp_bytes_or_sha) {
  if (al_is_str(comp_bytes_or_sha) && (al_len(comp_bytes_or_sha) == int64_t{32})) {
    return xal_hash16_multi(al_list(xal_cache_format_ver(), target, "acr-rt1", comp_bytes_or_sha));
  } else if (al_is_str(comp_bytes_or_sha)) {
    return xal_hash16_multi(al_list(xal_cache_format_ver(), target, "acr-rt1", al_sha256(comp_bytes_or_sha)));
  } else {
    return comp_key;
  }
}

/// Probe before using the post-delimiter flag that older compilers would silently ignore.
// local
// effects: !exec
[[nodiscard]] bool xal_compiler_verify_ir_p(std::string compiler) {
  const auto r = al_sys_exec(al_list(compiler, "--call", "xa-cli-verify-ir-p", "--", "--verify-ir"), "");
  return ((al_head(r) == int64_t{0}) && al_equal(al_nth(int64_t{1}, r), "t\n"));
}

/// Build with a compiler mode that encodes typechecking and optional IR verification for the cache.
// effects: (!io !fs !exec !actors !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xal_build_manifest_target_tc(auto manifest_path, auto out_elf, auto compiler_bin, auto cache_dir, auto wb_pair, auto target, auto tc_mode) {
  const auto ntgt = xal_norm_target(al_if((al_is_null(target) || al_equal(target, "")), [&]() { return "x86_64-linux"; }, [&]() { return target; }));
  const auto tcm = al_if((al_is_null(tc_mode) || al_equal(tc_mode, "")), [&]() { return ""; }, [&]() { return tc_mode; });
  const auto cacc = al_if((al_is_null(cache_dir) || al_equal(cache_dir, "")), [&]() { return nullptr; }, [&]() { return xal_cache_dir_access_err(al_narrow<std::string>(cache_dir)); });
  if (al_is_null(ntgt)) {
    return std::make_tuple(nullptr, al_cat("Invalid target (expected x86_64-linux, aarch64-linux, aarch64-apple-darwin, aarch64-apple-ios, aarch64-apple-ios-sim, or x86_64-pc-windows-msvc): ", target));
  } else if (al_truthy(cacc)) {
    return std::make_tuple(nullptr, cacc);
  } else {
    const auto comp_st = xal_stat_quiet(compiler_bin);
    const auto comp_reg = al_and(
      comp_st,
      [&]() -> AlVal {
        return ((!(al_truthy(al_nth(int64_t{3}, comp_st)))) &&
          ((al_nth(int64_t{2}, comp_st) & int64_t{61440}) == int64_t{32768}));
      }
    );
    const auto comp_r = al_if(al_truthy(comp_reg), [&]() { return xal_realpath_missing(compiler_bin); }, [&]() { return nullptr; });
    if (!al_truthy(comp_reg)) {
      return std::make_tuple(nullptr, al_cat("Cannot read native compiler: ", compiler_bin));
    } else {
      const auto pre_plan = xal_path_join(cache_dir, xal_plan_file_name_for(ntgt));
      const auto [calias, cerr] = xal_output_cache_alias(out_elf, cache_dir, nullptr, pre_plan, nullptr);
      if (al_truthy(cerr)) {
        return std::make_tuple(nullptr, cerr);
      } else if (al_truthy(calias)) {
        return std::make_tuple(nullptr, calias);
      } else {
        const auto [upaths, merr] = xal_read_manifest(manifest_path);
        const auto [ialias, ierr] = [&]() -> std::tuple<AlVal, AlVal> {
          if (!al_truthy(merr)) {
            return xal_output_input_alias(out_elf, al_cons(compiler_bin, al_cons(manifest_path, upaths)));
          } else {
            return std::make_tuple(nullptr, nullptr);
          }
        }();
        if (al_truthy(merr)) {
          return std::make_tuple(nullptr, merr);
        } else if (al_truthy(ierr)) {
          return std::make_tuple(nullptr, ierr);
        } else if (al_truthy(ialias)) {
          return std::make_tuple(nullptr, al_cat("XAO output aliases a build input: ", ialias));
        } else {
          const auto [pstat, pdir, kp, sec, sinfo, comp_sfp] = xal_preflight_build_ex(cache_dir, out_elf, comp_r);
          if (al_eq(pstat, al_sym("bad-cache"))) {
            return std::make_tuple(nullptr, "XAO cache must be a private, user-owned directory containing regular cache files");
          } else if (al_eq(pstat, al_sym("bad-key"))) {
            return std::make_tuple(nullptr, "Cannot establish the private XAO cache authentication key (set ALIEN_XAO_KEY_FILE to a 0600 user-owned file in a private directory)");
          } else if (al_eq(pstat, al_sym("bad-out"))) {
            return std::make_tuple(nullptr, "Cannot stage XAO output under an untrusted or inaccessible directory");
          } else if (al_eq(pstat, al_sym("ok"))) {
            const auto [raw_sha, bytes, rerr] = xal_resolve_comp_sha(pdir, sec, al_narrow<std::string>(compiler_bin), comp_r, comp_sfp);
            if (al_truthy(rerr)) {
              return xal_fail_staged(sinfo, rerr);
            } else {
              const auto key = xal_compiler_cache_key_sha(ntgt, tcm, raw_sha);
              const auto sdir = al_if((al_truthy(sinfo) && al_eq(al_at_c<0>(sinfo), al_sym("stage"))), [&]() { return al_at_c<1>(sinfo); }, [&]() { return nullptr; });
              const auto need_bytes = ((!(al_equal(ntgt, "x86_64-linux") || al_equal(ntgt, "aarch64-linux"))) ||
                xal_dbg_mode_p(tcm));
              const auto eff_bytes = al_if((al_truthy(need_bytes) && al_is_null(bytes)), [&]() { return xal_read_input(compiler_bin); }, [&]() { return bytes; });
              if (al_truthy(need_bytes) && al_is_null(eff_bytes)) {
                return xal_fail_staged(sinfo, al_cat("Cannot read native compiler: ", compiler_bin));
              } else {
                return xal_build_manifest_private(
                  al_narrow<std::string>(manifest_path),
                  al_narrow<std::string>(out_elf),
                  std::vector<AlVal>{
                    nullptr,
                    key,
                    compiler_bin,
                    sec,
                    ntgt,
                    kp,
                    sdir,
                    eff_bytes,
                    sinfo,
                    upaths,
                    tcm,
                    raw_sha,
                  },
                  pdir,
                  al_narrow<XalIntpair>(wb_pair)
                );
              }
            }
          } else {
            const auto bytes = xal_read_input(compiler_bin);
            if (al_is_null(bytes)) {
              return std::make_tuple(nullptr, al_cat("Cannot read native compiler: ", compiler_bin));
            } else {
              const auto private_dir = xal_prepare_cache_dir(cache_dir);
              if (al_is_null(private_dir)) {
                return std::make_tuple(nullptr, "XAO cache must be a private, user-owned directory containing regular cache files");
              } else {
                const auto [secret, key_path, serr] = xal_resolve_cache_secret_with_path();
                if (al_truthy(serr)) {
                  return std::make_tuple(nullptr, serr);
                } else {
                  const auto raw_sha = al_sha256(bytes);
                  const auto key = xal_compiler_cache_key_sha(ntgt, tcm, raw_sha);
                  return xal_build_manifest_private(
                    al_narrow<std::string>(manifest_path),
                    al_narrow<std::string>(out_elf),
                    std::vector<AlVal>{
                      nullptr,
                      key,
                      compiler_bin,
                      secret,
                      ntgt,
                      key_path,
                      nullptr,
                      bytes,
                      nullptr,
                      upaths,
                      tcm,
                      raw_sha,
                    },
                    private_dir,
                    al_narrow<XalIntpair>(wb_pair)
                  );
                }
              }
            }
          }
        }
      }
    }
  }
}

/// Top-level incremental manifest builder defaulting to normal typechecking.
// effects: (!io !fs !exec !actors !try)
[[nodiscard]] AlVal xal_build_manifest_target(auto manifest_path, auto out_elf, auto compiler_bin, auto cache_dir, auto wb_pair, auto target) {
  return xal_build_manifest_target_tc(
    manifest_path,
    out_elf,
    compiler_bin,
    cache_dir,
    wb_pair,
    target,
    ""
  );
}

/// Dedicated background actor compiling _runtime.xao2 concurrently with macro expansion, signature scanning, and _stdlib.
// effects: (!io !fs !exec !actors !try)
[[nodiscard]] AlVal xal_rt_compile_worker(AlPid<> parent, std::vector<AlVal> job) {
  const auto err = xal_exec_compile_job(job);
  return al_send(parent, std::vector<AlVal>{al_sym("rt-done"), al_self(), err});
}

/// Wait for the background _runtime compilation actor (if spawned) and return its error status.
// effects: !actors
[[nodiscard]] AlVal xal_join_rt_actor(auto rt_pid) {
  if (al_is_null(rt_pid)) {
    return nullptr;
  } else {
    const auto xar_msg = al_recv(); // recv-match
    if (al_is_vec(xar_msg) && (al_len(xar_msg) == int64_t{3}) && al_eq(al_at_c<0>(xar_msg), al_sym("rt-done")) && true && true) {
      const auto pid = al_at_c<1>(xar_msg);
      const auto err = al_at_c<2>(xar_msg);
      if (al_equal(pid, rt_pid)) {
        return err;
      }
    }
    return nullptr;
  }
}

/// Execute the full incremental cache-miss pipeline: macro expansion, XSG8 sig scan, overlapped _stdlib + XIF1 interfaces, and parallel user .xao2 builds.
// effects: (!io !fs !exec !actors !try)
[[nodiscard]] AlVal xal_incr_pipeline(auto user_paths, auto fstats, auto src_map, auto rt_x2, auto rt_hit, auto rt_raw, auto rt_seq_job, auto manifest_path, auto out_elf, auto compiler_bin, auto comp_key, auto compiler_label, auto secret, auto target, [[maybe_unused]] auto is_a64, auto cache_dir, auto nw, auto bss_size, auto t_scan0, auto tc_mode) {
  return xal_let_chain(
    xal_pipe_fail(),
    n_user(xal_list_len(user_paths))(bind_ok(
      eff_paths(eff_fstats, eff_src_map, pre_txt, xme_mowners, xme_iowners, mac_err),
      xal_prepare_macro_fstats_with(
        user_paths,
        fstats,
        src_map,
        comp_key,
        cache_dir,
        compiler_bin,
        secret,
        nw
      )
    ), sig_cache_path(xal_path_join(cache_dir, xal_sig_file_name_for(target))), sig_cache0(xal_load_sig_cache(secret, sig_cache_path)), [&]() -> AlVal {
      const auto [hashes, sizes, hit_map, misses] = xal_prep_all_sources(user_paths, eff_fstats, sig_cache0);
      return nullptr;
    }(), miss_map(xal_run_scan_misses_with(misses, nw, eff_src_map)), changed(xal_first_missing_scan(misses, miss_map)), fail_when(changed, al_cat("Source changed during XAO build: ", changed)), [&]() -> AlVal {
      const auto [sums, sig_cache1, has_std_parse] = xal_merge_all_summaries(user_paths, hit_map, miss_map, sig_cache0);
      return nullptr;
    }(), _sv(al_if((!al_is_null(misses)), [&]() { return xal_save_sig_cache(secret, sig_cache_path, sig_cache1); }, [&]() { return nullptr; })), include_stdlib((!al_truthy(has_std_parse))), scan_ns(al_fx_sub(al_sys_time_ns(), t_scan0)), t_comp0(al_sys_time_ns()), std_x2(xal_path_join(cache_dir, al_cat("_stdlib_", comp_key, ".xao2"))), std_raw0(al_if(al_truthy(include_stdlib), [&]() { return xal_read_authentic(secret, std_x2); }, [&]() { return nullptr; })), std_hit((al_truthy(include_stdlib) ? (!al_is_null(std_raw0)) : true)), std_entry(
      [&]() -> AlVal {
        if (al_equal(target, "aarch64-linux")) {
          return "xa-compile-stdlib-xao-a64";
        } else {
          return "xa-compile-stdlib-xao-air-x64";
        }
      }()
    ), bj0(
      [&]() -> AlVal {
        if (al_truthy(include_stdlib) && (!al_truthy(std_hit))) {
          return al_list(
            std::vector<AlVal>{
              al_sym("base"),
              compiler_bin,
              std_entry,
              "_stdlib",
              cache_dir,
              std_x2,
              int64_t{500000},
              secret,
              tc_mode,
            }
          );
        } else {
          return nullptr;
        }
      }()
    ), base_jobs(al_if(al_truthy(rt_seq_job), [&]() { return al_cons(rt_seq_job, bj0); }, [&]() { return bj0; })), [&]() -> AlVal {
      const auto [xif_jobs, xif_xps] = xal_xif_collect_loop_with(
        user_paths,
        eff_paths,
        hashes,
        sizes,
        int64_t{0},
        comp_key,
        cache_dir,
        compiler_bin,
        secret,
        eff_src_map,
        nullptr,
        nullptr
      );
      return nullptr;
    }(), fail_if(xal_run_compile_jobs(al_append(base_jobs, xif_jobs), nw)), std_raw(al_if((al_truthy(include_stdlib) && al_is_null(std_raw0)), [&]() { return xal_read_authentic(secret, std_x2); }, [&]() { return std_raw0; })), bind_ok(
      std_obj(serr),
      [&]() -> AlVal {
        if (al_truthy(include_stdlib)) {
          if (al_is_null(std_raw)) {
            return al_values(nullptr, al_cat("Missing or unauthenticated XAO2 cache file: ", std_x2));
          } else {
            return xal_decode_xao2_safe(std_raw);
          }
        } else {
          return al_values(nullptr, nullptr);
        }
      }()
    ), gmap0(
      [&]() -> AlVal {
        if (al_truthy(include_stdlib)) {
          const auto eb = al_at_c<14>(std_obj);
          return xal_seed_stdlib_sigs(eb, int64_t{0}, al_len(eb), AlMap{});
        } else {
          return AlMap{};
        }
      }()
    ), umap0(al_if(al_truthy(include_stdlib), [&]() { return xal_unpack_u64_map(al_at_c<16>(std_obj)); }, [&]() { return AlMap{}; })), cmap0(al_if(al_truthy(include_stdlib), [&]() { return xal_unpack_u64_map(al_at_c<18>(std_obj)); }, [&]() { return AlMap{}; })), [&]() -> AlVal {
      const auto [gmap1, umap, cmap] = xal_merge_all_sigs(sums, gmap0, umap0, cmap0);
      return nullptr;
    }(), bind_ok(imap0(lerr), xal_xif_load_all(xif_xps, secret, int64_t{0}, AlMap{})), fail_if(
      al_or(
        xal_xif_dup_check(int64_t{0}, al_len(xif_xps), imap0, user_paths, AlMap{}),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            if (al_truthy(xal_xif_any_trait_p(int64_t{0}, al_len(xif_xps), imap0))) {
              const auto n_u = al_len(xif_xps);
              const auto mod_exps = xal_prelude_mod_exports(pre_txt, xal_imap_mod_exports(int64_t{0}, n_u, imap0, AlMap{}));
              const auto mowners = xal_merge_owner_map(
                xme_mowners,
                xal_prelude_macro_owners(
                  pre_txt,
                  n_user,
                  xal_macro_owner_map(user_paths, int64_t{0}, AlMap{})
                )
              );
              const auto iowners = xal_merge_owner_map(
                xme_iowners,
                xal_import_owner_map(user_paths, mod_exps, int64_t{0}, AlMap{})
              );
              const auto sowners = xal_scope_owner_map(user_paths, mod_exps, int64_t{0}, AlMap{});
              return xal_xif_trait_collide_check_with(
                imap0,
                sums,
                n_u,
                user_paths,
                mowners,
                iowners,
                sowners
              );
            } else {
              return nullptr;
            }
          }();
        }
      )
    ), bind_ok(
      imap(rerr),
      xal_xif_refine(
        imap0,
        xal_xif_context(imap0, n_user, AlMap{}),
        sums,
        user_paths,
        eff_paths,
        hashes,
        sizes,
        comp_key,
        cache_dir,
        compiler_bin,
        secret,
        eff_src_map,
        nw
      )
    ), sovr(xal_stdlib_overrides(sums, gmap0, AlMap{})), ictx(
      xal_xif_with_pins(
        xal_xif_context(
          imap,
          n_user,
          xal_sig_stdlib_overrides(int64_t{0}, n_user, imap, gmap0, sovr)
        ),
        xal_dbase_pins(imap0, n_user)
      )
    ), [&]() -> AlVal {
      const auto [gmap, umap2, cmap1] = xal_sig_override_sigs(
        al_map_keys(al_at_c<2>(ictx)),
        al_at_c<2>(ictx),
        al_at_c<4>(ictx),
        sovr,
        xal_xif_seed_gmap(al_map_keys(al_at_c<2>(ictx)), al_at_c<2>(ictx), gmap1),
        umap,
        cmap
      );
      return nullptr;
    }(), cmap2(xal_xif_seed_impl_caps(al_map_keys(al_at_c<2>(ictx)), al_at_c<2>(ictx), cmap1)), raws0(
      [&]() -> AlVal {
        const auto m0 = al_if(al_truthy(rt_raw), [&]() { return al_put(AlMap{}, rt_x2, rt_raw); }, [&]() { return AlMap{}; });
        if (al_truthy(std_raw)) {
          return al_put(m0, std_x2, std_raw);
        } else {
          return m0;
        }
      }()
    ), [&]() -> AlVal {
      const auto [user_x2s, comp_jobs, uhits, umisses, raws_map] = xal_plan_all_objs(
        user_paths,
        eff_paths,
        hashes,
        sizes,
        sums,
        std::vector<AlVal>{
          compiler_bin,
          comp_key,
          cache_dir,
          gmap,
          umap2,
          cmap2,
          secret,
          ictx,
          al_cons(target, tc_mode),
        },
        raws0
      );
      return nullptr;
    }(), fail_if(xal_run_compile_jobs(comp_jobs, nw)), all_x2s(al_cons(rt_x2, al_if(al_truthy(include_stdlib), [&]() { return al_cons(std_x2, user_x2s); }, [&]() { return user_x2s; }))), btot(al_fx_add(int64_t{1}, (al_truthy(include_stdlib) ? int64_t{1} : int64_t{0}))), bhits(al_fx_add((al_truthy(rt_hit) ? int64_t{1} : int64_t{0}), ((al_truthy(include_stdlib) && al_truthy(std_hit)) ? int64_t{1} : int64_t{0}))), hits(al_fx_add(bhits, uhits)), misses_tot(al_fx_add(al_fx_sub(btot, bhits), umisses)), meta(
      std::vector<AlVal>{
        out_elf,
        manifest_path,
        compiler_label,
        cache_dir,
        n_user,
        include_stdlib,
        hits,
        misses_tot,
        uhits,
        umisses,
        rt_hit,
        std_hit,
        nw,
        bss_size,
        secret,
      }
    )),
    std::vector<AlVal>{all_x2s, meta, scan_ns, t_comp0, nullptr, raws_map}
  );
}

/// Wrap an incremental-pipeline error in its 6-slot result vector `#(nil nil 0 0 err nil)`.
// local
[[nodiscard]] std::vector<AlVal> xal_pipe_fail(auto err) {
  return std::vector<AlVal>{nullptr, nullptr, int64_t{0}, int64_t{0}, err, nullptr};
}

/// Validate target/mode flags (`-O2` works on x86_64-linux and aarch64-linux; `--acr` is x86_64-linux only)
/// and probe the exact compiler snapshot before enabling verified jobs.
// effects: (!io !fs !exec !actors !try)
[[nodiscard]] AlVal xal_run_miss_build(auto user_paths, auto fstats, auto src_map, auto mkey, auto plan_path, auto manifest_path, auto out_elf, auto compiler_bin, auto comp_bytes, auto comp_key, auto compiler_label, auto secret, auto target, auto is_a64, auto cache_dir, auto nw, auto bss_size, auto t_tot0, auto t_scan0, auto stage_info, auto tc_mode) {
  if (al_truthy(is_a64) && (!(al_equal(xal_acr_mode_of(al_narrow<std::string>(tc_mode)), "")))) {
    return xal_fail_staged(
      stage_info,
      "--acr / --acr-coop in alien-link is currently supported for x86_64-linux only"
    );
  } else if (al_truthy(xal_verify_ir_mode_p(tc_mode)) &&
    (!xal_compiler_verify_ir_p(al_narrow<std::string>(compiler_bin)))) {
    return xal_fail_staged(stage_info, "Compiler does not support --verify-ir");
  } else {
    return xal_run_miss_build_checked(
      user_paths,
      fstats,
      src_map,
      mkey,
      plan_path,
      manifest_path,
      out_elf,
      compiler_bin,
      comp_bytes,
      comp_key,
      compiler_label,
      secret,
      target,
      is_a64,
      cache_dir,
      nw,
      bss_size,
      t_tot0,
      t_scan0,
      stage_info,
      tc_mode
    );
  }
}

/// Execute the object pipeline with the accepted compiler and save the authenticated plan.
// local
// effects: (!io !fs !exec !actors !try)
[[nodiscard]] AlVal xal_run_miss_build_checked(auto user_paths, auto fstats, auto src_map, auto mkey, auto plan_path, auto manifest_path, auto out_elf, auto compiler_bin, auto comp_bytes, auto comp_key, auto compiler_label, auto secret, auto target, auto is_a64, auto cache_dir, auto nw, auto bss_size, auto t_tot0, auto t_scan0, auto stage_info, auto tc_mode) {
  const auto acr_p = (!(al_equal(xal_acr_mode_of(al_narrow<std::string>(tc_mode)), "")));
  const auto rt_x2 = [&]() -> AlVal {
    if (al_truthy(acr_p)) {
      return xal_path_join(
        cache_dir,
        al_cat("_runtime_acr_", xal_rt_acr_key(
          al_narrow<std::string>(target),
          al_narrow<std::string>(comp_key),
          comp_bytes
        ), ".xao2")
      );
    } else {
      return xal_path_join(cache_dir, al_cat("_runtime_", comp_key, ".xao2"));
    }
  }();
  const auto rt_raw = xal_read_authentic(secret, rt_x2);
  const auto rt_hit = (!al_is_null(rt_raw));
  const auto rt_entry = [&]() -> AlVal {
    if (al_equal(target, "aarch64-linux")) {
      return "xa-compile-rt-xao-a64";
    } else if (al_truthy(acr_p)) {
      return "xa-compile-rt-acr-xao-air-x64";
    } else {
      return "xa-compile-rt-xao-air-x64";
    }
  }();
  const auto rt_bmode = [&]() -> AlVal {
    if (al_truthy(is_a64)) {
      const auto m0 = [&]() -> AlVal {
        if (al_string_find(tc_mode, "+no-a64-lse", int64_t{0}) >= int64_t{0}) {
          return "+no-a64-lse";
        } else if (al_string_find(tc_mode, "+a64-lse", int64_t{0}) >= int64_t{0}) {
          return "+a64-lse";
        } else {
          return "";
        }
      }();
      const auto m1 = [&]() -> AlVal {
        if (al_string_find(tc_mode, "+no-a64-dotprod", int64_t{0}) >= int64_t{0}) {
          return al_cat(m0, "+no-a64-dotprod");
        } else if (al_string_find(tc_mode, "+a64-dotprod", int64_t{0}) >= int64_t{0}) {
          return al_cat(m0, "+a64-dotprod");
        } else {
          return m0;
        }
      }();
      if (al_equal(m1, "")) {
        return nullptr;
      } else {
        return m1;
      }
    } else {
      return nullptr;
    }
  }();
  const auto rt_job = [&]() -> AlVal {
    if (!al_truthy(rt_hit)) {
      if (al_truthy(rt_bmode)) {
        return std::vector<AlVal>{
          al_sym("base"),
          compiler_bin,
          rt_entry,
          (al_truthy(acr_p) ? "_runtime_acr" : "_runtime"),
          cache_dir,
          rt_x2,
          int64_t{200000},
          secret,
          rt_bmode,
        };
      } else {
        return std::vector<AlVal>{
          al_sym("base"),
          compiler_bin,
          rt_entry,
          (al_truthy(acr_p) ? "_runtime_acr" : "_runtime"),
          cache_dir,
          rt_x2,
          int64_t{200000},
          secret,
        };
      }
    } else {
      return nullptr;
    }
  }();
  const auto rt_pid = al_if((al_truthy(rt_job) && (nw > int64_t{1})), [&]() { return al_spawn(xal_rt_compile_worker, al_list(al_self(), rt_job)); }, [&]() { return nullptr; });
  const auto rt_seq_job = al_if((al_truthy(rt_job) && (nw <= int64_t{1})), [&]() { return rt_job; }, [&]() { return nullptr; });
  const auto pres = xal_t21a_run_pipe(
    [=]() -> AlVal {
      return xal_incr_pipeline(
        user_paths,
        fstats,
        src_map,
        rt_x2,
        rt_hit,
        rt_raw,
        rt_seq_job,
        manifest_path,
        out_elf,
        compiler_bin,
        comp_key,
        compiler_label,
        secret,
        target,
        is_a64,
        cache_dir,
        nw,
        bss_size,
        t_scan0,
        tc_mode
      );
    }
  );
  const auto rt_err = xal_join_rt_actor(rt_pid);
  const auto pipe_err = al_at_c<4>(pres);
  if (al_truthy(pipe_err)) {
    return xal_fail_staged(stage_info, pipe_err);
  } else if (al_truthy(rt_err)) {
    return xal_fail_staged(stage_info, rt_err);
  } else {
    const auto all_x2s = al_at_c<0>(pres);
    const auto meta = al_at_c<1>(pres);
    const auto scan_ns = al_at_c<2>(pres);
    const auto comp_ns = al_fx_sub(al_sys_time_ns(), al_at_c<3>(pres));
    const auto raws_map = al_at_c<5>(pres);
    [[maybe_unused]] const auto _sp = xal_save_plan(secret, plan_path, mkey, al_at_c<5>(meta), all_x2s);
    return xal_finish_build_staged(
      all_x2s,
      nullptr,
      raws_map,
      meta,
      t_tot0,
      scan_ns,
      comp_ns,
      stage_info
    );
  }
}

/// Ensure a bit-for-bit verified content-addressed compiler snapshot exists in the private 0700 cache-dir (mode 0700).
// effects: (!io !fs !try)
[[nodiscard]] AlVal xal_ensure_cached_compiler_snap(auto cache_dir, auto comp_key, auto comp_bytes) {
  const auto snap = xal_path_join(cache_dir, al_cat("_compiler_", comp_key, ".bin"));
  const auto st = xal_lstat_quiet(snap);
  if (al_truthy(st) &&
    ((al_nth(int64_t{2}, st) & int64_t{61440}) == int64_t{32768}) &&
    (al_head(st) == al_len(comp_bytes)) &&
    (!((al_nth(int64_t{2}, st) & int64_t{64}) == int64_t{0})) &&
    al_truthy([&]() -> AlVal {
      const auto existing = xal_read_input(snap);
      return al_and(existing, [&]() -> AlVal { return al_equal(existing, comp_bytes); });
    }())) {
    return snap;
  } else {
    const auto wr = al_try([=]() -> AlVal {
      return xal_atomic_write(comp_bytes, snap, int64_t{448}, "comp");
    });
    if (al_eq(al_at_c<0>(wr), al_sym("ok")) && al_truthy(al_at_c<1>(wr))) {
      return snap;
    } else {
      return nullptr;
    }
  }
}

/// Verify or materialize `_compiler_<comp-key>.bin` using an HMAC-authenticated stat sidecar so incremental builds
/// skip re-reading and byte-comparing 65 MiB of compiler+snapshot bytes on every miss.
// local
// effects: (!io !fs !exec !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xal_ensure_cached_compiler_snap_fast(auto cache_dir, auto secret, auto comp_key, auto compiler_label, auto comp_bytes, auto comp_raw_sha) {
  const auto snap = xal_path_join(cache_dir, al_cat("_compiler_", comp_key, ".bin"));
  const auto sfp_path = xal_path_join(cache_dir, al_cat("_compfp_snap_", comp_key, ".fp"));
  const auto st = xal_lstat_quiet(snap);
  const auto snap_ok = al_and(
    st,
    [&]() -> AlVal {
      return (((al_nth(int64_t{2}, st) & int64_t{61440}) == int64_t{32768}) &&
        (!((al_nth(int64_t{2}, st) & int64_t{64}) == int64_t{0})));
    }
  );
  const auto auth = al_if((al_truthy(snap_ok) && al_is_str(comp_raw_sha) && (al_len(comp_raw_sha) == int64_t{32})), [&]() { return xal_read_authentic(secret, sfp_path); }, [&]() { return nullptr; });
  const auto live_sfp = al_if(al_is_str(auth), [&]() { return xal_stat_fp_one(snap); }, [&]() { return nullptr; });
  if (al_is_str(live_sfp) &&
    al_equal(auth, al_cat(live_sfp, "\n", comp_raw_sha)) &&
    al_equal(st, xal_lstat_quiet(snap))) {
    return std::make_tuple(snap, comp_bytes);
  } else {
    const auto bytes = al_or(comp_bytes, [&]() -> AlVal { return xal_read_input(compiler_label); });
    if (al_is_null(bytes) ||
      (al_is_str(comp_raw_sha) &&
        (al_len(comp_raw_sha) == int64_t{32}) &&
        (!(al_equal(al_sha256(bytes), comp_raw_sha))))) {
      return std::make_tuple(nullptr, nullptr);
    } else {
      const auto s = xal_ensure_cached_compiler_snap(cache_dir, comp_key, bytes);
      if (al_is_str(s) && al_is_str(comp_raw_sha) && (al_len(comp_raw_sha) == int64_t{32})) {
        const auto st2 = xal_lstat_quiet(s);
        const auto sfp2 = xal_stat_fp_one(s);
        if (al_is_str(sfp2) && al_truthy(st2) && al_equal(st2, xal_lstat_quiet(s))) {
          [[maybe_unused]] const auto _w = al_try([=]() -> AlVal {
            return xal_atomic_write_auth(
              secret,
              al_cat(sfp2, "\n", comp_raw_sha),
              sfp_path,
              int64_t{384},
              "sfp"
            );
          });
          (void)(nullptr);
        }
      }
      return std::make_tuple(s, bytes);
    }
  }
}

/// Materialize the in-memory compiler bytes into a persistent content-addressed cache snapshot (or staging fallback) on plan miss, then run the build.
// effects: (!io !fs !exec !actors !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xal_run_miss_with_compiler(auto user_paths, auto fstats, auto src_map, auto mkey, auto plan_path, auto manifest_path, auto out_elf, auto compiler_bin, auto comp_bytes, auto comp_key, auto compiler_label, auto secret, auto target, auto is_a64, auto cache_dir, auto nw, auto bss_size, auto t_tot0, auto t_scan0, auto stage_info, auto tc_mode, auto comp_raw_sha) {
  if (!al_is_null(compiler_bin)) {
    return xal_run_miss_build(
      user_paths,
      fstats,
      src_map,
      mkey,
      plan_path,
      manifest_path,
      out_elf,
      compiler_bin,
      al_or(comp_raw_sha, [&]() -> AlVal { return comp_bytes; }),
      comp_key,
      compiler_label,
      secret,
      target,
      is_a64,
      cache_dir,
      nw,
      bss_size,
      t_tot0,
      t_scan0,
      stage_info,
      tc_mode
    );
  } else if (al_is_null(comp_bytes) && al_is_null(comp_raw_sha)) {
    return xal_fail_staged(stage_info, "Cannot write the native compiler snapshot");
  } else {
    const auto [cached_snap, eff_bytes] = xal_ensure_cached_compiler_snap_fast(
      cache_dir,
      secret,
      comp_key,
      compiler_label,
      comp_bytes,
      comp_raw_sha
    );
    if (al_truthy(cached_snap)) {
      return xal_run_miss_build(
        user_paths,
        fstats,
        src_map,
        mkey,
        plan_path,
        manifest_path,
        out_elf,
        cached_snap,
        al_or(comp_raw_sha, [&]() -> AlVal { return eff_bytes; }),
        comp_key,
        compiler_label,
        secret,
        target,
        is_a64,
        cache_dir,
        nw,
        bss_size,
        t_tot0,
        t_scan0,
        stage_info,
        tc_mode
      );
    } else {
      const auto bytes0 = al_or(eff_bytes, [&]() -> AlVal { return xal_read_input(compiler_label); });
      const auto bytes = [&]() -> AlVal {
        if (al_is_str(bytes0) &&
          al_is_str(comp_raw_sha) &&
          (al_len(comp_raw_sha) == int64_t{32}) &&
          (!(al_equal(al_sha256(bytes0), comp_raw_sha)))) {
          return nullptr;
        } else {
          return bytes0;
        }
      }();
      if (al_is_null(bytes)) {
        return xal_fail_staged(
          stage_info,
          "Native compiler changed during the XAO build; rerun alien-link"
        );
      } else {
        const auto [dir, err] = xal_output_staging(out_elf);
        if (al_truthy(err)) {
          return xal_fail_staged(stage_info, err);
        } else {
          const auto snapshot = xal_path_join(dir, "compiler");
          const auto written = al_try([=]() -> AlVal {
            return bytes_write_file(bytes, snapshot, int64_t{448});
          });
          if (al_eq(al_at_c<0>(written), al_sym("ok"))) {
            const auto [stats, build_err] = xal_run_miss_build(
              user_paths,
              fstats,
              src_map,
              mkey,
              plan_path,
              manifest_path,
              out_elf,
              snapshot,
              al_or(comp_raw_sha, [&]() -> AlVal { return bytes; }),
              comp_key,
              compiler_label,
              secret,
              target,
              is_a64,
              cache_dir,
              nw,
              bss_size,
              t_tot0,
              t_scan0,
              stage_info,
              tc_mode
            );
            (void)(xal_rm_temp_dir(dir));
            return std::make_tuple(stats, build_err);
          } else {
            (void)(xal_rm_temp_dir(dir));
            (void)(xal_cleanup_stage_info(stage_info));
            return std::make_tuple(nullptr, "Cannot write the native compiler snapshot");
          }
        }
      }
    }
  }
}

/// Run an incremental manifest build using a private compiler snapshot (lazy on plan hit), checking aliases, trying the XPL2 plan fast path, and linking.
// effects: (!io !fs !exec !actors !try)
[[nodiscard]] AlVal xal_build_manifest_private(std::string manifest_path, std::string out_elf, std::vector<AlVal> compiler, std::string cache_dir, XalIntpair wb_pair) {
  const auto workers = al_head(wb_pair);
  const auto bss_size = al_tail(wb_pair);
  const auto t_tot0 = al_sys_time_ns();
  const auto compiler_bin = al_at_c<0>(compiler);
  const auto comp_key = al_at_c<1>(compiler);
  const auto compiler_label = al_at_c<2>(compiler);
  const auto secret = al_at_c<3>(compiler);
  const auto raw_target = al_vec_get_or(compiler, int64_t{4}, "x86_64-linux");
  const auto key_path = al_vec_get_or(compiler, int64_t{5}, nullptr);
  const auto staging_dir = al_vec_get_or(compiler, int64_t{6}, nullptr);
  const auto comp_bytes = al_vec_get_or(compiler, int64_t{7}, nullptr);
  const auto stage_info = al_vec_get_or(compiler, int64_t{8}, nullptr);
  const auto pre_upaths = al_vec_get_or(compiler, int64_t{9}, nullptr);
  const auto tc_mode = al_vec_get_or(compiler, int64_t{10}, "");
  const auto comp_raw_sha = al_vec_get_or(compiler, int64_t{11}, nullptr);
  const auto target = xal_norm_target(al_if((al_is_null(raw_target) || al_equal(raw_target, "")), [&]() { return "x86_64-linux"; }, [&]() { return raw_target; }));
  const auto is_a64 = al_equal(target, "aarch64-linux");
  if (al_is_null(target)) {
    return xal_fail_staged(
      stage_info,
      al_cat("Invalid target (expected x86_64-linux, aarch64-linux, aarch64-apple-darwin, aarch64-apple-ios, aarch64-apple-ios-sim, or x86_64-pc-windows-msvc): ", raw_target)
    );
  } else if ((workers < int64_t{0}) || (workers > int64_t{64})) {
    return xal_fail_staged(stage_info, "Invalid workers (must be 0..64)");
  } else if ((bss_size < int64_t{0}) || (bss_size > int64_t{268435456})) {
    return xal_fail_staged(stage_info, "Invalid bss-size (must be 0..268435456)");
  } else if (al_equal(target, "aarch64-apple-darwin")) {
    return xal_build_macho_manifest(manifest_path, out_elf, compiler, cache_dir, wb_pair, t_tot0);
  } else if (al_equal(target, "aarch64-apple-ios") ||
    al_equal(target, "aarch64-apple-ios-sim") ||
    al_equal(target, "x86_64-pc-windows-msvc")) {
    return xal_build_ext_target_manifest(
      target,
      manifest_path,
      out_elf,
      compiler,
      cache_dir,
      wb_pair,
      t_tot0
    );
  } else if (xal_dbg_mode_p(tc_mode)) {
    return xal_build_linux_dbg_manifest(
      target,
      manifest_path,
      out_elf,
      compiler,
      cache_dir,
      wb_pair,
      t_tot0
    );
  } else {
    return xal_let_chain(
      xal_fail_staged(stage_info),
      (nw(al_if((workers <= int64_t{0}), [&]() { return xal_default_workers(); }, [&]() { return workers; })))(t_scan0(al_sys_time_ns()), plan_path(xal_path_join(cache_dir, xal_plan_file_name_for(target))), bind_ok(
        calias(cerr),
        xal_output_cache_alias(out_elf, cache_dir, key_path, plan_path, staging_dir)
      ), fail_if(calias), [&]() -> AlVal {
        const auto [user_paths, merr] = [&]() -> std::tuple<AlVal, AlVal> {
          if (al_truthy(pre_upaths)) {
            return std::make_tuple(pre_upaths, nullptr);
          } else {
            return xal_read_manifest(manifest_path);
          }
        }();
        return nullptr;
      }(), [&]() -> AlVal {
        const auto [alias, alias_err] = [&]() -> std::tuple<AlVal, AlVal> {
          if ((!al_truthy(merr)) && al_is_null(pre_upaths)) {
            return xal_output_input_alias(
              out_elf,
              al_cons(compiler_label, al_cons(manifest_path, user_paths))
            );
          } else {
            return std::make_tuple(nullptr, nullptr);
          }
        }();
        return nullptr;
      }(), fail_if(merr), fail_if(alias_err), fail_when(alias, al_cat("XAO output aliases a build input: ", alias)), bind_ok(fstats(src_map, ferr), xal_hash_all_sources_with_srcs(user_paths, nw)), n_user(xal_list_len(user_paths)), mkey(xal_manifest_key(comp_key, fstats)), [&]() -> AlVal {
        const auto [plan_ok, p_inc_std, p_x2s, p_raws] = xal_try_load_plan_par(secret, plan_path, mkey, cache_dir, nw);
        return nullptr;
      }()),
      [&]() -> AlVal {
        if (al_truthy(plan_ok)) {
          const auto scan_ns = al_fx_sub(al_sys_time_ns(), t_scan0);
          const auto n_all = xal_list_len(p_x2s);
          const auto meta = std::vector<AlVal>{
            out_elf,
            manifest_path,
            compiler_label,
            cache_dir,
            n_user,
            p_inc_std,
            n_all,
            int64_t{0},
            n_user,
            int64_t{0},
            true,
            true,
            nw,
            bss_size,
            secret,
          };
          return xal_finish_build_staged(
            p_x2s,
            p_raws,
            nullptr,
            meta,
            t_tot0,
            scan_ns,
            int64_t{0},
            stage_info
          );
        } else {
          const auto dup_err = xal_manifest_dup_err_with_srcs(user_paths, nw, src_map);
          if (al_is_str(dup_err)) {
            return xal_fail_staged(stage_info, dup_err);
          } else {
            return xal_run_miss_with_compiler(
              user_paths,
              fstats,
              src_map,
              mkey,
              plan_path,
              manifest_path,
              out_elf,
              compiler_bin,
              comp_bytes,
              comp_key,
              compiler_label,
              secret,
              target,
              is_a64,
              cache_dir,
              nw,
              bss_size,
              t_tot0,
              t_scan0,
              stage_info,
              tc_mode,
              comp_raw_sha
            );
          }
        }
      }()
    );
  }
}

/// Module prefix of a qualified name (`m` of `m/f`), or "" for an unqualified name, as `xa-tr-name-mod` reads it.
[[nodiscard]] std::string xal_tgen_mod_of(std::string nm) {
  const auto sl = xal_xif_last_slash(nm, int64_t{0}, al_len(nm), int64_t{-1});
  if (sl <= int64_t{0}) {
    return "";
  } else {
    return al_sub(nm, int64_t{0}, sl);
  }
}

/// A published name: non-empty, lowercase, outside the reserved `__xat_` namespace.
[[nodiscard]] bool xal_tgen_name_p(auto nm) {
  return (al_is_str(nm) &&
    (al_len(nm) > int64_t{0}) &&
    al_equal(nm, al_string_downcase(nm)) &&
    (al_string_find(nm, "__xat_", int64_t{0}) < int64_t{0}));
}

/// An integer in `[lo, hi)`.
[[nodiscard]] bool xal_tgen_int_in_p(auto x, int64_t lo, int64_t hi) {
  return (al_is_int(x) && (!al_is_f64(x)) && (x >= lo) && (x < hi));
}

/// One generic header entry: a bare type or effect parameter, or a constrained `(a Trait ...)` list of symbols.
[[nodiscard]] bool xal_tgen_tp_p(auto x) {
  return ((al_is_sym(x) && (!al_is_null(x))) ||
    (al_is_pair(x) &&
      al_truthy(xal_xif_proper_list_p(x)) &&
      al_is_pair(al_tail(x)) &&
      al_truthy(xal_xif_sym_list_p(x))));
}

/// Every entry of a header tail is a valid generic parameter, and at least one (`seen`) carries a trait constraint.
[[nodiscard]] bool xal_tgen_tps_p(auto xs, bool seen) {
  if (al_is_null(xs)) {
    return seen;
  } else if (al_is_pair(xs) &&
    al_is_sym(al_head(xs)) &&
    al_equal(al_string_downcase(al_str(al_head(xs))), ":where")) {
    return al_truthy(xal_t15_where_p(al_tail(xs)));
  } else if (al_is_pair(xs) && xal_tgen_tp_p(al_head(xs))) {
    return xal_tgen_tps_p(al_tail(xs), (seen || al_is_pair(al_head(xs))));
  } else {
    return false;
  }
}

/// The template definition: a proper `def`/`def-`/`defun`/`defun-local` form defining exactly `nm` under a
/// constrained generic header, with a proper parameter list and a body.
[[nodiscard]] bool xal_tgen_def_p(auto f, std::string nm) {
  return (al_is_pair(f) &&
    al_truthy(xal_xif_proper_list_p(f)) &&
    (xal_list_len(f) >= int64_t{4}) &&
    al_is_sym(al_head(f)) &&
    (!al_is_null(al_head(f))) &&
    al_truthy([&]() -> AlVal {
      const auto h = al_string_downcase(al_str(al_head(f)));
      return (al_equal(h, "def") ||
        al_equal(h, "def-") ||
        al_equal(h, "defun") ||
        al_equal(h, "defun-local"));
    }()) &&
    al_truthy([&]() -> AlVal {
      const auto hdr = al_nth(int64_t{1}, f);
      return al_and(
        al_is_pair(hdr),
        [&]() -> AlVal {
          return al_and(
            xal_xif_proper_list_p(hdr),
            [&]() -> AlVal {
              return (al_is_sym(al_head(hdr)) &&
                (!al_is_null(al_head(hdr))) &&
                al_equal(al_string_downcase(al_str(al_head(hdr))), nm) &&
                xal_tgen_tps_p(al_tail(hdr), false));
            }
          );
        }
      );
    }()) &&
    al_truthy(xal_xif_proper_list_p(al_nth(int64_t{2}, f))) &&
    xal_tgen_has_body_p(al_tail(al_tail(al_tail(f)))));
}

/// The link list: `("<fn>" <ar> <umask> <cmask> <pub> <stub>)` entries naming functions of the template's own module
/// (a top-level template links only public top-level functions), an arity below 4096, a non-negative fixnum unique
/// mask, a capability mask of defined bits (0..9) and a body-less `defun` stub of exactly that name and arity.
[[nodiscard]] bool xal_tgen_links_p(auto ls, std::string mod) {
  if (al_is_null(ls)) {
    return true;
  } else if (!al_is_pair(ls)) {
    return false;
  } else {
    const auto e = al_head(ls);
    return (al_is_pair(e) &&
      al_truthy(xal_xif_proper_list_p(e)) &&
      (xal_list_len(e) == int64_t{6}) &&
      xal_tgen_name_p(al_nth(int64_t{0}, e)) &&
      al_equal(xal_tgen_mod_of(al_nth(int64_t{0}, e)), mod) &&
      xal_tgen_int_in_p(al_nth(int64_t{1}, e), int64_t{0}, int64_t{4096}) &&
      al_is_int(al_nth(int64_t{2}, e)) &&
      (!(al_is_f64(al_nth(int64_t{2}, e)))) &&
      (al_nth(int64_t{2}, e) >= int64_t{0}) &&
      (al_nth(int64_t{2}, e) <= int64_t{1152921504606846975LL}) &&
      xal_tgen_int_in_p(al_nth(int64_t{3}, e), int64_t{0}, int64_t{1024}) &&
      (al_is_null(al_nth(int64_t{4}, e)) || al_eq(al_nth(int64_t{4}, e), true)) &&
      ((!(al_equal(mod, ""))) || al_eq(al_nth(int64_t{4}, e), true)) &&
      xal_tgen_stub_p(al_nth(int64_t{5}, e), al_nth(int64_t{0}, e), al_nth(int64_t{1}, e)) &&
      xal_tgen_links_p(al_tail(ls), mod));
  }
}

/// The tail of a stub after its parameters: an optional `-> <ret>`, an optional capability spec, then the `nil` body.
[[nodiscard]] bool xal_tgen_stub_tail_p(auto xs) {
  const auto r1 = al_if((al_is_pair(xs) && al_eq(al_head(xs), al_sym("->")) && al_is_pair(al_tail(xs))), [&]() { return al_tail(al_tail(xs)); }, [&]() { return xs; });
  const auto r2 = al_if((al_is_pair(r1) && al_is_pair(al_tail(r1)) && xal_tgen_cap_spec_p(al_head(r1))), [&]() { return al_tail(r1); }, [&]() { return r1; });
  return (al_is_pair(r2) && al_is_null(al_head(r2)) && al_is_null(al_tail(r2)));
}

/// A capability spec: a `!cap` symbol or a non-empty proper list of them.
[[nodiscard]] bool xal_tgen_cap_spec_p(auto x) {
  return (xal_tgen_bang_p(x) ||
    (al_is_pair(x) && al_truthy(xal_xif_proper_list_p(x)) && xal_tgen_all_bang_p(x)));
}

/// A non-nil symbol spelled with a leading `!`.
[[nodiscard]] bool xal_tgen_bang_p(auto x) {
  return (al_is_sym(x) &&
    (!al_is_null(x)) &&
    (al_len(al_str(x)) > int64_t{1}) &&
    (al_at_c<0>(al_str(x)) == int64_t{33}));
}

/// Every element of a proper list is a `!` symbol.
[[nodiscard]] bool xal_tgen_all_bang_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (xal_tgen_bang_p(al_head(xs))) {
    return xal_tgen_all_bang_p(al_tail(xs));
  } else {
    return false;
  }
}

/// A template body follows the parameters, an optional `-> <ret>` and an optional capability spec.
[[nodiscard]] bool xal_tgen_has_body_p(auto xs) {
  const auto r1 = al_if((al_is_pair(xs) && al_eq(al_head(xs), al_sym("->")) && al_is_pair(al_tail(xs))), [&]() { return al_tail(al_tail(xs)); }, [&]() { return xs; });
  const auto r2 = al_if((al_is_pair(r1) && al_is_pair(al_tail(r1)) && xal_tgen_cap_spec_p(al_head(r1))), [&]() { return al_tail(r1); }, [&]() { return r1; });
  return al_is_pair(r2);
}

/// A link-list signature stub: `(defun <hdr> (<params>) [-> <ret>] [<caps>] nil)` defining exactly `nm` under a plain
/// or unconstrained generic header, with `ar` parameters and no `&rest` tail.
[[nodiscard]] bool xal_tgen_stub_p(auto st, std::string nm, int64_t ar) {
  return (al_is_pair(st) &&
    al_truthy(xal_xif_proper_list_p(st)) &&
    al_eq(al_head(st), al_sym("defun")) &&
    (xal_list_len(st) >= int64_t{4}) &&
    xal_tgen_stub_tail_p(al_tail(al_tail(al_tail(st)))) &&
    al_truthy([&]() -> AlVal {
      const auto hdr = al_nth(int64_t{1}, st);
      return al_or(
        (al_is_sym(hdr) && (!al_is_null(hdr)) && al_equal(al_string_downcase(al_str(hdr)), nm)),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(hdr),
            [&]() -> AlVal {
              return al_and(
                xal_xif_proper_list_p(hdr),
                [&]() -> AlVal {
                  return al_and(
                    al_is_sym(al_head(hdr)),
                    [&]() -> AlVal {
                      return al_and(
                        (!al_is_null(al_head(hdr))),
                        [&]() -> AlVal {
                          return al_and(
                            al_equal(al_string_downcase(al_str(al_head(hdr))), nm),
                            [&]() -> AlVal {
                              return xal_xif_sym_list_p(al_tail(hdr));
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
    }()) &&
    al_truthy(xal_xif_proper_list_p(al_nth(int64_t{2}, st))) &&
    (!(xal_tgen_has_rest_p(al_nth(int64_t{2}, st)))) &&
    (xal_xif_param_count(al_nth(int64_t{2}, st), int64_t{0}) == ar));
}

/// Whether a parameter list carries an `&rest` marker.
[[nodiscard]] bool xal_tgen_has_rest_p(auto ps) {
  if (!al_is_pair(ps)) {
    return false;
  } else if (al_is_sym(al_head(ps)) &&
    (!al_is_null(al_head(ps))) &&
    al_equal(al_string_downcase(al_str(al_head(ps))), "&rest")) {
    return true;
  } else {
    return xal_tgen_has_rest_p(al_tail(ps));
  }
}

/// Validate one parsed `__xa_tgen_meta` record, mirroring `xa-tgx-valid-meta-p` in src/xa_comp_traits.aln.
[[nodiscard]] bool xal_tgen_valid_p(auto f) {
  return (al_is_pair(f) &&
    al_truthy(xal_xif_proper_list_p(f)) &&
    (xal_list_len(f) == int64_t{6}) &&
    xal_tgen_name_p(al_nth(int64_t{1}, f)) &&
    (al_is_null(al_nth(int64_t{2}, f)) || al_eq(al_nth(int64_t{2}, f), true)) &&
    xal_tgen_def_p(al_nth(int64_t{3}, f), al_nth(int64_t{1}, f)) &&
    xal_tgen_links_p(al_nth(int64_t{4}, f), xal_tgen_mod_of(al_nth(int64_t{1}, f))) &&
    xal_tgen_frees_p(al_nth(int64_t{5}, f)));
}

/// The free-reference list: a proper list of published names.
[[nodiscard]] bool xal_tgen_frees_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs) && xal_tgen_name_p(al_head(xs))) {
    return xal_tgen_frees_p(al_tail(xs));
  } else {
    return false;
  }
}

/// Parsed `__xa_tgen_meta` records among a list of pulled metadata texts, plus the import shape of the Wave-T18E
/// parameterized-impl and default-method records (`xal-xu-tgen-forms`), whose link and free lists work the same way.
[[nodiscard]] std::vector<AlVal> xal_tgen_forms(XalStrlist metas, std::vector<AlVal> acc) {
  if (al_is_null(metas)) {
    return acc;
  } else {
    return xal_tgen_forms(
      al_tail(metas),
      [&]() -> AlVal {
        if (al_string_eq_at(al_head(metas), int64_t{0}, "(__xa_tgen_meta")) {
          const auto r = al_try_parse_lisp(al_head(metas));
          if (al_eq(al_at_c<0>(r), al_sym("ok")) && al_is_pair(al_at_c<1>(r))) {
            return al_cons(al_head(al_at_c<1>(r)), acc);
          } else {
            return acc;
          }
        } else {
          return xal_xu_tgen_forms(al_head(metas), acc);
        }
      }()
    );
  }
}

/// Adds every string of a list to a set unless `self` (the caller's own definitions) holds it.
[[nodiscard]] XalStrset xal_tgen_add_names(auto xs, XalStrset self, XalStrset acc) {
  if (!al_is_pair(xs)) {
    return acc;
  } else if (al_has(self, al_head(xs))) {
    return xal_tgen_add_names(al_tail(xs), self, acc);
  } else {
    return xal_tgen_add_names(al_tail(xs), self, al_put(acc, al_head(xs), true));
  }
}

/// Adds the link-list names of one record to a set unless `self` holds them.
[[nodiscard]] XalStrset xal_tgen_add_links(auto ls, XalStrset self, XalStrset acc) {
  if (!al_is_pair(ls)) {
    return acc;
  } else if (al_has(self, al_nth(int64_t{0}, al_head(ls)))) {
    return xal_tgen_add_links(al_tail(ls), self, acc);
  } else {
    return xal_tgen_add_links(
      al_tail(ls),
      self,
      al_put(acc, al_nth(int64_t{0}, al_head(ls)), true)
    );
  }
}

/// The candidate references the imported templates of a record list add to a caller: each record's free
/// references and linked functions, never a name the caller defines itself (a caller definition must not be
/// overridden by an extern, and one that collides with a template reference is refused by the caller's compile).
[[nodiscard]] XalStrset xal_tgen_tokens(std::vector<AlVal> fs, XalStrset self, XalStrset acc) {
  if (al_list_empty(fs)) {
    return acc;
  } else {
    return xal_tgen_tokens(
      al_tail(fs),
      self,
      xal_tgen_add_links(
        al_nth(int64_t{4}, al_head(fs)),
        self,
        xal_tgen_add_names(al_nth(int64_t{5}, al_head(fs)), self, acc)
      )
    );
  }
}

/// Extern entry value of one link-list entry, in the `xal-ext-sig-val` shape.
[[nodiscard]] AlVal xal_tgen_ext_val(auto e) {
  const auto ar = al_nth(int64_t{1}, e);
  const auto um = al_nth(int64_t{2}, e);
  const auto cm = al_nth(int64_t{3}, e);
  if (cm > int64_t{0}) {
    return al_cons(ar, al_cons(um, cm));
  } else if (um > int64_t{0}) {
    return al_cons(ar, um);
  } else {
    return ar;
  }
}

/// Map of the externs the link lists of a record list declare, `name -> extern value`.
[[nodiscard]] std::unordered_map<std::string, AlVal> xal_tgen_link_map(std::vector<AlVal> fs, std::unordered_map<std::string, AlVal> acc) {
  if (al_list_empty(fs)) {
    return acc;
  } else {
    return xal_tgen_link_map(
      al_tail(fs),
      xal_tgen_link_map_one(al_nth(int64_t{4}, al_head(fs)), acc)
    );
  }
}

/// Adds one record's link-list entries to an extern map.
[[nodiscard]] std::unordered_map<std::string, AlVal> xal_tgen_link_map_one(auto ls, std::unordered_map<std::string, AlVal> acc) {
  if (!al_is_pair(ls)) {
    return acc;
  } else {
    return xal_tgen_link_map_one(
      al_tail(ls),
      al_put(acc, al_nth(int64_t{0}, al_head(ls)), xal_tgen_ext_val(al_head(ls)))
    );
  }
}

/// Pull closure of a unit's imported templates: their symbols are scanned like the unit's own candidate references,
/// pulling the sibling units and signatures they name, until no new symbol appears (bounded, since each round only
/// grows `toks`). Returns (vec mods sigs toks forms).
[[nodiscard]] std::vector<AlVal> xal_tgen_extend(int64_t self, std::vector<AlVal> ictx, auto mods, auto sigs, XalStrset toks, int64_t rounds, XalStrset own) {
  const auto fs = xal_tgen_forms(
    xal_xif_mods_metas(xal_xif_sort_fx(al_map_keys(mods)), al_at_c<0>(ictx), nullptr),
    {}
  );
  const auto ntoks = xal_tgen_tokens(fs, own, toks);
  if (al_list_empty(fs) || (al_len(ntoks) == al_len(toks)) || (rounds > int64_t{64})) {
    return std::vector<AlVal>{mods, sigs, ntoks, fs};
  } else {
    const auto bin = xal_xif_names_bin(xal_sort_str_list(al_map_keys(ntoks)), nullptr);
    const auto r = xal_xif_scan_cands(bin, int64_t{0}, al_len(bin), self, ictx, mods, sigs);
    const auto seed = xal_xif_closure_seed(
      al_map_keys(al_at_c<1>(r)),
      al_at_c<2>(ictx),
      al_map_keys(al_at_c<0>(r)),
      al_at_c<0>(ictx),
      nullptr
    );
    const auto m2 = xal_xif_meta_closure(seed, self, ictx, al_at_c<0>(r));
    return xal_tgen_extend(
      self,
      ictx,
      m2,
      al_at_c<1>(r),
      ntoks,
      al_fx_add(rounds, int64_t{1}),
      own
    );
  }
}

/// Adds the names of a packed `[u32 len, name]*` table to a set: applied to a unit's XSG8 pruned references, the
/// names it both references and defines itself (public, `def-` and module members alike).
[[nodiscard]] XalStrset xal_tgen_bin_names(std::string bin, int64_t pos, int64_t n, auto acc) {
  if (pos >= n) {
    return al_narrow<XalStrset>(acc);
  } else {
    const auto [nm, np] = xal_read_str_at(bin, pos);
    return xal_tgen_bin_names(bin, np, n, al_put(acc, nm, true));
  }
}

/// Adds the extern entries of a template link map that a unit's externs alist does not already carry.
[[nodiscard]] std::vector<XalStranypair> xal_tgen_add_externs(std::vector<XalStranypair> exts, std::unordered_map<std::string, AlVal> lm) {
  if (al_len(lm) == int64_t{0}) {
    return exts;
  } else {
    const auto have = xal_tgen_ext_names(exts, AlMap{});
    return xal_tgen_add_externs_loop(al_map_keys(lm), lm, have, exts);
  }
}

/// The names of an externs alist.
[[nodiscard]] XalStrset xal_tgen_ext_names(std::vector<XalStranypair> exts, XalStrset acc) {
  if (al_list_empty(exts)) {
    return acc;
  } else {
    return xal_tgen_ext_names(al_tail(exts), al_put(acc, al_head(al_head(exts)), true));
  }
}

/// Appends every link-map entry whose name `have` lacks.
[[nodiscard]] std::vector<XalStranypair> xal_tgen_add_externs_loop(XalStrlist ks, std::unordered_map<std::string, AlVal> lm, XalStrset have, std::vector<XalStranypair> acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    return xal_tgen_add_externs_loop(
      al_tail(ks),
      lm,
      have,
      al_if(al_has(have, al_head(ks)), [&]() { return acc; }, [&]() { return al_cons(al_cons(al_head(ks), al_get(lm, al_head(ks))), acc); })
    );
  }
}

/// A COMDAT symbol: the function or closure symbol of a compiler-generated `__xat_` definition (a template instance
/// or impl helper). No source definition can spell such a name (compiler and linker reject it), and every unit derives
/// it identically from one published template and the manifest's single impl per `(trait, type)`.
[[nodiscard]] bool xal_comdat_sym_p(std::string sym) {
  return ((al_string_eq_at(sym, int64_t{0}, "xfn:") || al_string_eq_at(sym, int64_t{0}, "xclo:")) &&
    (al_string_find(sym, "__xat_", int64_t{0}) >= int64_t{0}));
}

/// Lowercase function name a `xfn:` / `xclo:` symbol carries (the CAP_EXPORT / UNIQ_EXPORT key).
[[nodiscard]] std::string xal_dup_sym_fn(std::string sym) {
  return al_string_downcase(al_sub(sym, (al_string_eq_at(sym, int64_t{0}, "xfn:") ? int64_t{4} : int64_t{5}), al_len(sym)));
}

/// Two definers of one COMDAT symbol must export the same capability, uniqueness and (Wave-T18) borrow masks for it.
[[nodiscard]] bool xal_comdat_agree_p(std::string sym, std::vector<AlVal> a, std::vector<AlVal> b) {
  const auto fn = xal_dup_sym_fn(sym);
  return (al_truthy(xal_t18c_comdat_bor_agree_p(fn, a, b)) &&
    al_equal(al_get(xal_unpack_u64_map(al_at_c<18>(a)), fn), al_get(xal_unpack_u64_map(al_at_c<18>(b)), fn)) &&
    al_equal(al_get(xal_unpack_u64_map(al_at_c<16>(a)), fn), al_get(xal_unpack_u64_map(al_at_c<16>(b)), fn)));
}

/// Wave-T15 (Section 3.6): two definers of one COMDAT symbol fold only when both record a generated-body identity
/// for it and the identities are equal; a missing or differing identity is a link error, never a fold. The compiler
/// records the identity as the `__xat_gid:<fn>` entry of the object's CAP_EXPORT table (`xa-trmp-fmt-gen-idents`),
/// a name no function can take, so every object format and cache path carries it unchanged.
[[nodiscard]] bool xal_comdat_ident_p(std::string sym, std::vector<AlVal> a, std::vector<AlVal> b) {
  const auto k = al_cat("__xat_gid:", xal_dup_sym_fn(sym));
  const auto ia = al_get(xal_unpack_u64_map(al_at_c<18>(a)), k);
  const auto ib = al_get(xal_unpack_u64_map(al_at_c<18>(b)), k);
  return ((!al_is_null(ia)) && (!al_is_null(ib)) && al_equal(ia, ib));
}

/// Checks one packed `[u32 off, u32 slen, sym]*` definition table of user object `idx` against the owners seen so far.
[[nodiscard]] std::vector<AlVal> xal_dup_syms_bin(std::string bin, int64_t pos, int64_t n, int64_t idx, std::vector<AlVal> obj, XalIntmap owners, XalIdxvecmap objs) {
  if (pos >= n) {
    return std::vector<AlVal>{owners, nullptr};
  } else {
    const auto slen = xal_read_u32_at(bin, al_fx_add(pos, int64_t{4}));
    const auto s0 = al_fx_add(pos, int64_t{8});
    const auto sym = xal_read_slice_at(bin, s0, slen, "def sym");
    const auto prev = al_if((al_string_eq_at(sym, int64_t{0}, "xfn:") || al_string_eq_at(sym, int64_t{0}, "xclo:")), [&]() { return al_get(owners, sym); }, [&]() { return nullptr; });
    if (al_is_null(prev) || (prev == idx)) {
      return xal_dup_syms_bin(
        bin,
        al_fx_add(s0, slen),
        n,
        idx,
        obj,
        al_if((al_string_eq_at(sym, int64_t{0}, "xfn:") || al_string_eq_at(sym, int64_t{0}, "xclo:")), [&]() { return al_put(owners, sym, idx); }, [&]() { return owners; }),
        objs
      );
    } else if (!xal_comdat_sym_p(sym)) {
      return std::vector<AlVal>{
        owners,
        al_cat("Link error: symbol ", sym, " is defined by both units ", al_at_c<0>(al_get(objs, prev)), " and ", al_at_c<0>(obj)),
      };
    } else if (!(xal_comdat_agree_p(sym, al_narrow<std::vector<AlVal>>(al_get(objs, prev)), obj))) {
      return std::vector<AlVal>{
        owners,
        al_cat("Link error: template instance ", sym, " has different capability or uniqueness exports in units ", al_at_c<0>(al_get(objs, prev)), " and ", al_at_c<0>(obj)),
      };
    } else if (!(xal_comdat_ident_p(sym, al_narrow<std::vector<AlVal>>(al_get(objs, prev)), obj))) {
      return std::vector<AlVal>{
        owners,
        al_cat("Link error: generated symbol ", sym, " differs between ", al_at_c<0>(al_get(objs, prev)), " and ", al_at_c<0>(obj)),
      };
    } else {
      return xal_dup_syms_bin(bin, al_fx_add(s0, slen), n, idx, obj, owners, objs);
    }
  }
}

/// Walks every user object's global text and deferred closure definitions in manifest order (`xal-check-dup-syms`).
[[nodiscard]] AlVal xal_dup_syms_loop(std::vector<XalIdxobjpair> iobjs, XalIntmap owners, XalIdxvecmap objs) {
  if (al_list_empty(iobjs)) {
    return nullptr;
  } else {
    const auto idx = al_head(al_head(iobjs));
    const auto obj = al_tail(al_head(iobjs));
    if (al_truthy(al_at_c<2>(obj)) || (!al_truthy(xal_obj_has_local_pfx(al_at_c<0>(obj))))) {
      return xal_dup_syms_loop(al_tail(iobjs), owners, objs);
    } else {
      const auto objs1 = al_put(objs, idx, obj);
      const auto r1 = xal_dup_syms_bin(
        al_at_c<7>(obj),
        int64_t{0},
        al_len(al_at_c<7>(obj)),
        idx,
        obj,
        owners,
        objs1
      );
      const auto r2 = [&]() -> AlVal {
        if (al_truthy(al_at_c<1>(r1))) {
          return r1;
        } else {
          return xal_dup_syms_bin(
            al_at_c<15>(obj),
            int64_t{0},
            al_len(al_at_c<15>(obj)),
            idx,
            obj,
            al_at_c<0>(r1),
            objs1
          );
        }
      }();
      if (al_truthy(al_at_c<1>(r2))) {
        return al_at_c<1>(r2);
      } else {
        return xal_dup_syms_loop(al_tail(iobjs), al_at_c<0>(r2), objs1);
      }
    }
  }
}

/// Rejects a function or closure symbol two user units both define, except a COMDAT `__xat_` duplicate whose
/// exports agree; the layout passes then keep its first definition (`xal-reg-defs-loop`, `xal-scan-xclo-defs-loop`).
/// Returns an error string or nil.
[[nodiscard]] AlVal xal_check_dup_syms(std::vector<XalIdxobjpair> iobjs) {
  return xal_dup_syms_loop(iobjs, AlMap{}, AlMap{});
}

/// Capability mask of an `S` stub's trailing capability spec (the form before its `nil` body), or 0.
[[nodiscard]] int64_t xal_stub_cap_mask(auto stub) {
  const auto n = al_if(al_truthy(xal_xif_proper_list_p(stub)), [&]() { return xal_list_len(stub); }, [&]() { return int64_t{0}; });
  const auto c = al_if((n >= int64_t{5}), [&]() { return al_nth(al_fx_sub(n, int64_t{2}), stub); }, [&]() { return nullptr; });
  if (xal_tgen_bang_p(c)) {
    return xal_cap_tok_mask(al_string_downcase(al_str(c)));
  } else if (al_is_pair(c) && xal_tgen_cap_spec_p(c)) {
    return xal_stub_cap_list_mask(c, int64_t{0});
  } else {
    return int64_t{0};
  }
}

/// Sum of the masks of a list of `!cap` symbols.
[[nodiscard]] int64_t xal_stub_cap_list_mask(auto cs, int64_t acc) {
  if (al_is_null(cs)) {
    return acc;
  } else {
    return xal_stub_cap_list_mask(
      al_tail(cs),
      (acc | xal_cap_tok_mask(al_string_downcase(al_str(al_head(cs)))))
    );
  }
}

/// Seeds the capability masks of the Wave-T9C impl helpers (`__xat_impl_*`) from their `S` stubs. No source scan sees a
/// lowered impl name, so without this a caller's extern for an effectful impl method carries mask 0 and either fails
/// the link-time CAP_EXPORT equality or misses the caller's compile-time capability check.
[[nodiscard]] XalIntmap xal_xif_seed_impl_caps(XalStrlist names, XalVecmap smap, XalIntmap cmap) {
  if (al_is_null(names)) {
    return cmap;
  } else {
    const auto nm = al_head(names);
    return xal_xif_seed_impl_caps(
      al_tail(names),
      smap,
      [&]() -> AlVal {
        if (al_string_eq_at(nm, int64_t{0}, "__xat_impl_") && (!(al_has(cmap, nm)))) {
          const auto r = al_try_parse_lisp(al_at_c<2>(al_get(smap, nm)));
          const auto st = al_if((al_eq(al_at_c<0>(r), al_sym("ok")) && al_is_pair(al_at_c<1>(r))), [&]() { return al_head(al_at_c<1>(r)); }, [&]() { return nullptr; });
          const auto cm = al_if(al_is_null(st), [&]() { return int64_t{0}; }, [&]() { return xal_stub_cap_mask(st); });
          if (cm > int64_t{0}) {
            return al_put(cmap, nm, cm);
          } else {
            return cmap;
          }
        } else {
          return cmap;
        }
      }()
    );
  }
}

/// Stdlib-override set `acc` plus every XIF1 signature name that user units `i..n-1` publish over a stdlib export. A
/// generated struct, ADT or newtype helper (`get-or` of `(newtype Get i64 or)`) overrides the stdlib function at link
/// time like a top-level `def`, but only the `def` reaches the source scan's override set.
[[nodiscard]] XalStrset xal_sig_stdlib_overrides(int64_t i, int64_t n, XalIdxvecmap imap, XalIntmap std_, XalStrset acc) {
  if (i >= n) {
    return acc;
  } else {
    return xal_sig_stdlib_overrides(
      al_fx_add(i, int64_t{1}),
      n,
      imap,
      std_,
      xal_sig_overrides_of(al_at_c<2>(al_get(imap, i)), std_, acc)
    );
  }
}

/// One unit's signature loop of `xal-sig-stdlib-overrides`.
[[nodiscard]] XalStrset xal_sig_overrides_of(XalVeclist sigs, XalIntmap std_, XalStrset acc) {
  if (al_is_null(sigs)) {
    return acc;
  } else {
    const auto low = al_string_downcase(al_at_c<0>(al_head(sigs)));
    return xal_sig_overrides_of(
      al_tail(sigs),
      std_,
      al_if(al_has(std_, low), [&]() { return al_put(acc, low, true); }, [&]() { return acc; })
    );
  }
}

/// Gives each signature of `smap` that overrides a stdlib function without a scanned `def` (in `ovr`, not in `sovr`) its
/// own arity and drops the stdlib's unique, capability and borrow masks, as `xal-merge-top-ord-bin` does for a `def`,
/// so a caller's extern for such a helper is checked against the helper it links to, not the stdlib function.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xal_sig_override_sigs(XalStrlist names, XalVecmap smap, XalStrset ovr, XalStrset sovr, XalIntmap gmap, XalIntmap umap, XalIntmap cmap) {
  if (al_is_null(names)) {
    return std::make_tuple(gmap, umap, cmap);
  } else {
    const auto nm = al_head(names);
    const auto low = al_string_downcase(nm);
    if (al_has(ovr, low) && (!(al_has(sovr, low)))) {
      return xal_sig_override_sigs(
        al_tail(names),
        smap,
        ovr,
        sovr,
        al_put(gmap, nm, al_at_c<1>(al_get(smap, nm))),
        al_if(al_has(umap, nm), [&]() { return al_del(umap, nm); }, [&]() { return umap; }),
        xal_t18c_del_bor(
          al_if(al_has(cmap, nm), [&]() { return al_del(cmap, nm); }, [&]() { return cmap; }),
          nm
        )
      );
    } else {
      return xal_sig_override_sigs(al_tail(names), smap, ovr, sovr, gmap, umap, cmap);
    }
  }
}

/// Encode an unsigned 32-bit big-endian integer as a 4-byte binary string for COFF `.lib` linker member `/`.
// local
[[nodiscard]] std::string xal_coff_u32be(int64_t v) {
  return xal_bytes_of(
    al_list(
      (al_shr(v, int64_t{24}) & int64_t{255}),
      (al_shr(v, int64_t{16}) & int64_t{255}),
      (al_shr(v, int64_t{8}) & int64_t{255}),
      (v & int64_t{255})
    )
  );
}

/// Validate a Win64 x86-64 COFF `.obj` header (`IMAGE_FILE_MACHINE_AMD64 == 0x8664` and in-bounds symbol table).
// local
[[nodiscard]] bool xal_coff_x64_valid_p(std::string bs) {
  const auto n = al_len(bs);
  if (n < int64_t{20}) {
    return false;
  } else {
    const auto mach = xal_elf_u16le(bs, int64_t{0});
    const auto sym_off = xal_u32_le(bs, int64_t{8});
    const auto nsyms = xal_u32_le(bs, int64_t{12});
    return ((mach == int64_t{34404}) &&
      ((sym_off == int64_t{0}) ||
        ((sym_off >= int64_t{20}) && (al_fx_add(sym_off, al_fx_mul(nsyms, int64_t{18})) <= n))));
  }
}

/// Decode a COFF symbol name at `pos` (8-byte inline short name or `strtab-off + offset` long name within `strtab-end`).
// local
[[nodiscard]] std::string xal_coff_sym_name(std::string bs, int64_t pos, int64_t strtab_off, int64_t strtab_end) {
  if (xal_u32_le(bs, pos) == int64_t{0}) {
    const auto rel = xal_u32_le(bs, al_fx_add(pos, int64_t{4}));
    const auto soff = al_fx_add(strtab_off, rel);
    if ((rel < int64_t{4}) || (soff >= strtab_end)) {
      return "";
    } else {
      const auto nul = bytes_find_byte_in(bs, soff, strtab_end, int64_t{0});
      return al_sub(bs, soff, al_if((nul >= soff), [&]() { return nul; }, [&]() { return strtab_end; }));
    }
  } else {
    const auto lim = al_fx_add(pos, int64_t{8});
    const auto nul = bytes_find_byte_in(bs, pos, lim, int64_t{0});
    return al_sub(bs, pos, al_if((nul >= pos), [&]() { return nul; }, [&]() { return lim; }));
  }
}

/// Collect defined external COFF symbol names (`SectionNumber > 0`, `StorageClass == 2`), deduplicating strtab offsets
/// and symbol names and bounding total extracted bytes to O(N) against overlapping strtab OOM bombs.
// local
[[nodiscard]] XalStrlist xal_coff_ext_syms_go(std::string bs, int64_t sym_off, int64_t nsyms, int64_t strtab_off, int64_t strtab_end, int64_t idx, std::unordered_map<int64_t, bool> seen_rel, XalStrset seen_nm, int64_t rem, XalStrlist acc) {
  if ((idx >= nsyms) || (rem <= int64_t{0})) {
    return al_reverse(acc);
  } else {
    const auto pos = al_fx_add(sym_off, al_fx_mul(idx, int64_t{18}));
    const auto sec = xal_elf_u16le(bs, al_fx_add(pos, int64_t{12}));
    const auto sclass = al_at(bs, al_fx_add(pos, int64_t{16}));
    const auto naux = al_at(bs, al_fx_add(pos, int64_t{17}));
    const auto next_idx = al_fx_add(idx, al_fx_add(int64_t{1}, naux));
    if ((sec > int64_t{0}) && (sec < int64_t{32768}) && (sclass == int64_t{2})) {
      if (xal_u32_le(bs, pos) == int64_t{0}) {
        const auto rel = xal_u32_le(bs, al_fx_add(pos, int64_t{4}));
        const auto soff = al_fx_add(strtab_off, rel);
        if ((rel < int64_t{4}) || (soff >= strtab_end) || al_has(seen_rel, rel)) {
          return xal_coff_ext_syms_go(
            bs,
            sym_off,
            nsyms,
            strtab_off,
            strtab_end,
            next_idx,
            seen_rel,
            seen_nm,
            rem,
            acc
          );
        } else {
          const auto nul = bytes_find_byte_in(bs, soff, strtab_end, int64_t{0});
          const auto s1 = al_if((nul >= soff), [&]() { return nul; }, [&]() { return strtab_end; });
          const auto slen = al_fx_sub(s1, soff);
          const auto seen_rel1 = al_put(seen_rel, rel, true);
          if ((slen <= int64_t{0}) || (slen > rem)) {
            return xal_coff_ext_syms_go(
              bs,
              sym_off,
              nsyms,
              strtab_off,
              strtab_end,
              next_idx,
              seen_rel1,
              seen_nm,
              ((slen > rem) ? int64_t{0} : rem),
              acc
            );
          } else {
            const auto nm = al_sub(bs, soff, s1);
            if (al_has(seen_nm, nm)) {
              return xal_coff_ext_syms_go(
                bs,
                sym_off,
                nsyms,
                strtab_off,
                strtab_end,
                next_idx,
                seen_rel1,
                seen_nm,
                rem,
                acc
              );
            } else {
              return xal_coff_ext_syms_go(
                bs,
                sym_off,
                nsyms,
                strtab_off,
                strtab_end,
                next_idx,
                seen_rel1,
                al_put(seen_nm, nm, true),
                al_fx_sub(rem, slen),
                al_cons(nm, acc)
              );
            }
          }
        }
      } else {
        const auto nm = xal_coff_sym_name(bs, pos, strtab_off, strtab_end);
        if ((al_len(nm) <= int64_t{0}) || al_has(seen_nm, nm) || (al_len(nm) > rem)) {
          return xal_coff_ext_syms_go(
            bs,
            sym_off,
            nsyms,
            strtab_off,
            strtab_end,
            next_idx,
            seen_rel,
            seen_nm,
            ((al_len(nm) > rem) ? int64_t{0} : rem),
            acc
          );
        } else {
          return xal_coff_ext_syms_go(
            bs,
            sym_off,
            nsyms,
            strtab_off,
            strtab_end,
            next_idx,
            seen_rel,
            al_put(seen_nm, nm, true),
            al_fx_sub(rem, al_len(nm)),
            al_cons(nm, acc)
          );
        }
      }
    } else {
      return xal_coff_ext_syms_go(
        bs,
        sym_off,
        nsyms,
        strtab_off,
        strtab_end,
        next_idx,
        seen_rel,
        seen_nm,
        rem,
        acc
      );
    }
  }
}

/// Collect all defined external symbol names (`SectionNumber > 0`, `StorageClass == 2`) from a COFF `.obj`.
// local
[[nodiscard]] XalStrlist xal_coff_ext_syms_loop(std::string bs, int64_t sym_off, int64_t nsyms, int64_t strtab_off, int64_t strtab_end, int64_t idx, XalStrlist acc) {
  return xal_coff_ext_syms_go(
    bs,
    sym_off,
    nsyms,
    strtab_off,
    strtab_end,
    idx,
    {},
    AlMap{},
    al_fx_add(al_fx_mul(al_len(bs), int64_t{2}), int64_t{65536}),
    acc
  );
}

/// Right-pad `s` with ASCII spaces to exact width `w` (truncating if longer) for `ar` headers.
// local
[[nodiscard]] std::string xal_coff_sp_pad(std::string s, int64_t w, XalStrlist acc) {
  const auto n = al_len(s);
  if (n >= w) {
    return al_sub(s, int64_t{0}, w);
  } else if (al_fx_add(n, xal_list_len(acc)) == w) {
    return al_cat(s, al_bytes_concat(acc));
  } else {
    return xal_coff_sp_pad(s, w, al_cons(" ", acc));
  }
}

/// Format a 60-byte standard `ar` member header for COFF `.lib` archives.
// local
[[nodiscard]] std::string xal_coff_ar_hdr(std::string name, int64_t sz, std::string mode) {
  return al_cat(xal_coff_sp_pad(name, int64_t{16}, nullptr), "0           ", "0     ", "0     ", xal_coff_sp_pad(mode, int64_t{8}, nullptr), xal_coff_sp_pad(al_str(sz), int64_t{10}, nullptr), "`\n");
}

/// Repeat `u32be(off)` `cnt` times for the COFF `.lib` first-linker member offset table.
// local
[[nodiscard]] std::string xal_coff_rep_off(std::string off_b, int64_t cnt, XalStrlist acc) {
  if (cnt <= int64_t{0}) {
    return al_bytes_concat(acc);
  } else {
    return xal_coff_rep_off(off_b, al_fx_sub(cnt, int64_t{1}), al_cons(off_b, acc));
  }
}

/// Concatenate `syms` as NUL-terminated strings for the COFF `.lib` first-linker member string table.
// local
[[nodiscard]] std::string xal_coff_nul_join(XalStrlist syms, XalStrlist acc) {
  if (al_is_null(syms)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    return xal_coff_nul_join(
      al_tail(syms),
      al_cons(al_bytes_byte(int64_t{0}), al_cons(al_head(syms), acc))
    );
  }
}

/// Pack a single Win64 COFF `.obj` into a standard COFF `.lib` archive (`!<arch>\n` + `/` linker member + `<name>/`).
// local
[[nodiscard]] std::string xal_coff_lib_pack(std::string member_name, std::string obj_bytes) {
  const auto n = al_len(obj_bytes);
  const auto sym_off = xal_u32_le(obj_bytes, int64_t{8});
  const auto nsyms = xal_u32_le(obj_bytes, int64_t{12});
  const auto strtab_off = al_fx_add(sym_off, al_fx_mul(nsyms, int64_t{18}));
  const auto strtab_sz = al_if((al_fx_add(strtab_off, int64_t{4}) <= n), [&]() { return xal_u32_le(obj_bytes, strtab_off); }, [&]() { return int64_t{0}; });
  const auto strtab_end = [&]() -> AlVal {
    if (strtab_sz < int64_t{4}) {
      return strtab_off;
    } else {
      const auto e = al_fx_add(strtab_off, strtab_sz);
      if (e < n) {
        return e;
      } else {
        return n;
      }
    }
  }();
  const auto syms = [&]() -> AlVal {
    if ((sym_off > int64_t{0}) && (nsyms > int64_t{0})) {
      return xal_coff_ext_syms_loop(
        obj_bytes,
        sym_off,
        nsyms,
        strtab_off,
        strtab_end,
        int64_t{0},
        nullptr
      );
    } else {
      return nullptr;
    }
  }();
  const auto cnt = xal_list_len(syms);
  const auto str_tbl = xal_coff_nul_join(syms, nullptr);
  const auto toc_len = al_fx_add(int64_t{4}, al_fx_add(al_fx_mul(cnt, int64_t{4}), al_len(str_tbl)));
  const auto toc_pad = (((toc_len & int64_t{1}) == int64_t{1}) ? "\n" : "");
  const auto mem_off = al_fx_add(int64_t{68}, al_fx_add(toc_len, al_len(toc_pad)));
  const auto toc_body = al_cat(xal_coff_u32be(cnt), xal_coff_rep_off(xal_coff_u32be(mem_off), cnt, nullptr), str_tbl);
  const auto obj_pad = (((n & int64_t{1}) == int64_t{1}) ? "\n" : "");
  return al_bytes_concat(al_list(
    "!<arch>\n",
    xal_coff_ar_hdr("/", toc_len, "0"),
    toc_body,
    toc_pad,
    xal_coff_ar_hdr(al_cat(member_name, "/"), n, "100644"),
    obj_bytes,
    obj_pad
  ));
}

/// Build `xa-compile-air-obj-cli` argv for iOS (`--lib` enforced), iOS-Sim (`--lib`), or Win64 COFF targets.
// local
[[nodiscard]] XalStrlist xal_ext_obj_argv(std::string comp_bin, std::string target, std::string tc_mode, std::string in_flag, std::string in_val, std::string out_obj, std::string cwd, XalStrlist dbg_srcs) {
  const auto is_ios = (al_equal(target, "aarch64-apple-ios") || al_equal(target, "aarch64-apple-ios-sim"));
  const auto b0 = al_append(al_list(comp_bin, "--call", "xa-compile-air-obj-cli", "--", "--target", target), al_if(al_truthy(is_ios), [&]() { return al_list("--lib", "--out-obj", out_obj); }, [&]() { return al_list("--out-obj", out_obj); }));
  const auto b1 = al_if(xal_o2_mode_p(tc_mode), [&]() { return al_append(b0, al_list("-O2")); }, [&]() { return al_append(b0, al_list("-O1")); });
  const auto b2 = [&]() -> AlVal {
    if (al_string_find(tc_mode, "strict", int64_t{0}) >= int64_t{0}) {
      return al_append(b1, al_list("--strict-types"));
    } else if (al_string_find(tc_mode, "notc", int64_t{0}) >= int64_t{0}) {
      return al_append(b1, al_list("--no-typecheck"));
    } else {
      return b1;
    }
  }();
  const auto b3 = al_if((al_string_find(tc_mode, "verify-ir", int64_t{0}) >= int64_t{0}), [&]() { return al_append(b2, al_list("--verify-ir")); }, [&]() { return b2; });
  const auto b4 = al_if((al_string_find(tc_mode, "+fp-contract=fast", int64_t{0}) >= int64_t{0}), [&]() { return al_append(b3, al_list("--fp-contract=fast")); }, [&]() { return b3; });
  const auto lse = al_if(al_truthy(is_ios), [&]() { return xal_a64_lse_dd_flag(tc_mode); }, [&]() { return nullptr; });
  const auto dp = al_if(al_truthy(is_ios), [&]() { return xal_a64_dp_dd_flag(tc_mode); }, [&]() { return nullptr; });
  const auto b5 = al_if(al_truthy(lse), [&]() { return al_append(b4, al_list(lse)); }, [&]() { return b4; });
  const auto b6 = al_if(al_truthy(dp), [&]() { return al_append(b5, al_list(dp)); }, [&]() { return b5; });
  const auto dflags = xal_dbg_obj_cli_flags(tc_mode, cwd, dbg_srcs);
  const auto b7 = al_if(al_truthy(dflags), [&]() { return al_append(b6, dflags); }, [&]() { return b6; });
  return al_append(b7, al_list(in_flag, in_val));
}

/// Compile or reuse the cached iOS Mach-O `.o` or Win64 COFF `.obj` using the verified compiler snapshot and
/// TOCTOU-free staged source copies, with key-bound SHA-256 verification and mode-0600 atomic cache publication.
// local
// effects: (!io !fs !exec !try)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xal_ext_ensure_obj(std::string target, std::vector<int64_t> topo_idxs, std::vector<AlVal> fvec, XalStrlist ord_hashes, AlVal src_map, std::vector<AlVal> compiler, std::string tc_mode, std::string cache_dir) {
  const auto is_win = al_equal(target, "x86_64-pc-windows-msvc");
  const auto comp_key = al_at_c<1>(compiler);
  const auto dbg_p = xal_dbg_mode_p(tc_mode);
  const auto cwd = al_if(al_truthy(dbg_p), [&]() { return xal_dbg_cwd(); }, [&]() { return ""; });
  const auto abs_paths = [&]() -> AlVal {
    if (al_truthy(dbg_p)) {
      return xal_dbg_abs_paths(
        cwd,
        xal_macho_idx_field(topo_idxs, fvec, int64_t{1}, nullptr),
        nullptr
      );
    } else {
      return nullptr;
    }
  }();
  const auto dbg_srcs = al_if(al_truthy(dbg_p), [&]() { return al_reverse(abs_paths); }, [&]() { return nullptr; });
  const auto okey = al_if(al_truthy(dbg_p), [&]() { return xal_hash16_multi(al_cons("ext-obj-dbg-v1", al_cons(comp_key, al_cons(target, al_cons(tc_mode, al_cons(cwd, al_append(abs_paths, ord_hashes))))))); }, [&]() { return xal_hash16_multi(al_cons("ext-obj-v1", al_cons(comp_key, al_cons(target, al_cons(tc_mode, ord_hashes))))); });
  const auto pfx = (al_truthy(is_win) ? "coff_" : "ios_");
  const auto ext = (al_truthy(is_win) ? ".obj" : ".o");
  const auto dom = (al_truthy(is_win) ? "COFF-OBJ-V1\n" : "IOS-OBJ-V1\n");
  const auto obj_path = xal_path_join(cache_dir, al_cat(pfx, okey, ext));
  const auto sha_path = xal_path_join(cache_dir, al_cat(pfx, okey, ".sha256"));
  const auto c_obj = xal_read_input(obj_path);
  const auto c_sha = xal_read_input(sha_path);
  const auto valid_c = al_and(
    al_is_str(c_obj),
    [&]() -> AlVal {
      return al_if(al_truthy(is_win), [&]() { return xal_coff_x64_valid_p(c_obj); }, [&]() { return xal_macho_arm64_valid_p(c_obj); });
    }
  );
  const auto hit_p = al_and(
    valid_c,
    [&]() -> AlVal {
      return (al_is_str(c_sha) && al_equal(xal_sha256_hex(al_cat(dom, okey, "\n", c_obj)), c_sha));
    }
  );
  if (al_truthy(hit_p)) {
    return std::make_tuple(obj_path, c_obj, true, nullptr);
  } else {
    const auto snap0 = al_at_c<0>(compiler);
    const auto comp_bytes = al_vec_get_or(compiler, int64_t{7}, nullptr);
    const auto comp_bin = [&]() -> AlVal {
      if (al_is_str(snap0) && (al_len(snap0) > int64_t{0})) {
        return snap0;
      } else if (al_is_str(comp_bytes)) {
        return xal_ensure_cached_compiler_snap(cache_dir, comp_key, comp_bytes);
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(comp_bin)) {
      return std::make_tuple(nullptr, nullptr, nullptr, al_cat("Cannot materialize private compiler snapshot for ", target, " build"));
    } else {
      const auto tmp_tag = al_str(al_sys_time_ns());
      const auto stage_dir = al_cat(obj_path, ".src.", tmp_tag);
      if (!al_truthy(al_sys_mkdir(stage_dir))) {
        return std::make_tuple(nullptr, nullptr, nullptr, al_cat("Cannot create private source staging directory: ", stage_dir));
      } else {
        const auto [staged_paths, serr] = xal_macho_stage_srcs(topo_idxs, fvec, src_map, stage_dir, int64_t{0}, nullptr);
        if (al_truthy(serr)) {
          (void)(xal_macho_unlink_list(staged_paths));
          (void)(xal_rm_empty_stage(stage_dir));
          return std::make_tuple(nullptr, nullptr, nullptr, serr);
        } else {
          const auto tmp_obj = al_cat(obj_path, ".tmp.", tmp_tag);
          const auto single_p = (al_is_pair(staged_paths) && al_is_null(al_tail(staged_paths)));
          const auto tmp_man = al_if(al_truthy(single_p), [&]() { return nullptr; }, [&]() { return al_cat(obj_path, ".man.", tmp_tag); });
          [[maybe_unused]] const auto _wm = [&]() -> AlVal {
            if (al_truthy(tmp_man)) {
              return bytes_write_file(
                al_bytes_concat(xal_macho_man_lines(staged_paths, nullptr)),
                tmp_man,
                int64_t{384}
              );
            } else {
              return nullptr;
            }
          }();
          const auto argv = xal_ext_obj_argv(
            comp_bin,
            target,
            tc_mode,
            (al_truthy(tmp_man) ? al_str("--aln-manifest") : al_str("--file")),
            al_or(tmp_man, [&]() -> AlVal { return al_head(staged_paths); }),
            tmp_obj,
            cwd,
            dbg_srcs
          );
          const auto ex = al_sys_exec(argv, "");
          if (al_truthy(tmp_man)) {
            (void)(al_sys_unlink(tmp_man));
          }
          (void)(xal_macho_unlink_list(staged_paths));
          (void)(xal_rm_empty_stage(stage_dir));
          if (!(al_head(ex) == int64_t{0})) {
            (void)(al_sys_unlink(tmp_obj));
            return std::make_tuple(nullptr, nullptr, nullptr, al_cat(target, " object compile failed: ", al_nth(int64_t{2}, ex), al_head(al_tail(ex))));
          } else {
            const auto bs = xal_read_input(tmp_obj);
            if (!(al_is_str(bs) &&
              al_truthy(al_if(al_truthy(is_win), [&]() { return xal_coff_x64_valid_p(bs); }, [&]() { return xal_macho_arm64_valid_p(bs); })))) {
              (void)(al_sys_unlink(tmp_obj));
              return std::make_tuple(nullptr, nullptr, nullptr, al_cat("Invalid object emitted for ", target));
            } else {
              const auto dig = xal_sha256_hex(al_cat(dom, okey, "\n", bs));
              const auto tmp_sha = al_cat(sha_path, ".tmp.", tmp_tag);
              const auto ch_ok = (al_head(al_sys_exec(al_list("/bin/chmod", "0600", tmp_obj), "")) == int64_t{0});
              const auto pub_ok = al_and(
                ch_ok,
                [&]() -> AlVal {
                  return al_and(
                    bytes_write_file(dig, tmp_sha, int64_t{384}),
                    [&]() -> AlVal {
                      return al_and(
                        sys_rename(tmp_obj, obj_path),
                        [&]() -> AlVal {
                          return sys_rename(tmp_sha, sha_path);
                        }
                      );
                    }
                  );
                }
              );
              if (al_truthy(pub_ok)) {
                return std::make_tuple(obj_path, bs, nullptr, nullptr);
              } else {
                (void)(al_try([=]() -> AlVal {
                  return al_sys_unlink(tmp_obj);
                }));
                (void)(al_try([=]() -> AlVal {
                  return al_sys_unlink(tmp_sha);
                }));
                return std::make_tuple(nullptr, nullptr, nullptr, al_cat("Cannot publish cached object: ", obj_path));
              }
            }
          }
        }
      }
    }
  }
}

/// Build deterministic JSON link plan sidecar for iOS, iOS-Sim, or Win64 cached static libraries.
// local
[[nodiscard]] std::string xal_ext_link_plan_json(std::string target, std::string out_path, std::string obj_path, int64_t parse_hits, int64_t parse_misses, bool obj_hit, bool dbg_p) {
  const auto cmd = [&]() -> AlVal {
    if (al_equal(target, "aarch64-apple-ios")) {
      return al_list(
        "clang",
        "-arch",
        "arm64",
        "-mios-version-min=17.0",
        "-Wl,-dead_strip",
        out_path
      );
    } else if (al_equal(target, "aarch64-apple-ios-sim")) {
      return al_list(
        "clang",
        "-arch",
        "arm64",
        "-mios-simulator-version-min=17.0",
        "-Wl,-dead_strip",
        out_path
      );
    } else if (dbg_p) {
      return al_list(
        "lld-link",
        "/nologo",
        "/debug:dwarf",
        "/subsystem:console",
        out_path,
        "kernel32.lib",
        "ws2_32.lib",
        "bcrypt.lib",
        "libcmt.lib"
      );
    } else {
      return al_list(
        "lld-link",
        "/nologo",
        "/subsystem:console",
        out_path,
        "kernel32.lib",
        "ws2_32.lib",
        "bcrypt.lib",
        "libcmt.lib"
      );
    }
  }();
  return al_bytes_concat(al_list(
    "{\n",
    "  \"target\": ",
    xal_json_str(target),
    ",\n",
    "  \"archive\": ",
    xal_json_str(out_path),
    ",\n",
    "  \"object\": ",
    xal_json_str(obj_path),
    ",\n",
    "  \"link_cmd\": ",
    xal_macho_json_arr(cmd, nullptr),
    ",\n",
    "  \"mod_parse_hits\": ",
    al_str(parse_hits),
    ",\n",
    "  \"mod_parse_misses\": ",
    al_str(parse_misses),
    ",\n",
    "  \"obj_hit\": ",
    (obj_hit ? "true" : "false"),
    ",\n",
    "  \"debug\": ",
    (dbg_p ? "true" : "false"),
    "\n",
    "}\n"
  ));
}

/// Incremental cached static-library builder for `aarch64-apple-ios`, `aarch64-apple-ios-sim`, and `x86_64-pc-windows-msvc`.
/// Emits an 8-byte aligned Apple/BSD `__.SYMDEF SORTED` `.a` (iOS/iOS-sim, `--lib`) or standard COFF `.lib` (Win64).
// effects: (!io !fs !exec !actors !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xal_build_ext_target_manifest(std::string target, std::string manifest_path, std::string out_path, std::vector<AlVal> compiler, std::string cache_dir, XalIntpair wb_pair, int64_t t_tot0) {
  const auto nw = al_if((al_head(wb_pair) <= int64_t{0}), [&]() { return xal_default_workers(); }, [&]() { return al_head(wb_pair); });
  const auto comp_key = al_at_c<1>(compiler);
  const auto compiler_label = al_at_c<2>(compiler);
  const auto key_path = al_vec_get_or(compiler, int64_t{5}, nullptr);
  const auto staging_dir = al_vec_get_or(compiler, int64_t{6}, nullptr);
  const auto stage_info = al_vec_get_or(compiler, int64_t{8}, nullptr);
  const auto pre_upaths = al_vec_get_or(compiler, int64_t{9}, nullptr);
  const auto tc_mode = al_vec_get_or(compiler, int64_t{10}, "");
  const auto acr_m = xal_acr_mode_of(tc_mode);
  const auto is_win = al_equal(target, "x86_64-pc-windows-msvc");
  const auto t_scan0 = al_sys_time_ns();
  if (!(al_equal(acr_m, ""))) {
    return xal_fail_staged(
      stage_info,
      al_cat("--acr / --acr-coop is not supported on --target ", target, " in alien-link")
    );
  } else {
    const auto [user_paths, merr] = [&]() -> std::tuple<AlVal, AlVal> {
      if (al_truthy(pre_upaths)) {
        return std::make_tuple(pre_upaths, nullptr);
      } else {
        return xal_read_manifest(manifest_path);
      }
    }();
    if (al_truthy(merr)) {
      return xal_fail_staged(stage_info, merr);
    } else {
      const auto plan_p = al_cat(out_path, (al_truthy(is_win) ? ".win64-link.json" : ".ios-link.json"));
      const auto plan_err = xal_macho_plan_safe_err(
        plan_p,
        cache_dir,
        key_path,
        staging_dir,
        compiler_label,
        manifest_path,
        user_paths
      );
      if (al_truthy(plan_err)) {
        return xal_fail_staged(stage_info, plan_err);
      } else {
        const auto [fstats, src_map, ferr] = xal_hash_all_sources_with_srcs(user_paths, nw);
        if (al_truthy(ferr)) {
          return xal_fail_staged(stage_info, ferr);
        } else {
          const auto fvec = al_vec_from_list(fstats);
          const auto n_user = al_len(fvec);
          const auto [metas, mod_owner, parse_hits, parse_misses] = xal_macho_load_metas_loop(
            int64_t{0},
            n_user,
            fvec,
            src_map,
            comp_key,
            cache_dir,
            nullptr,
            AlMap{},
            int64_t{0},
            int64_t{0}
          );
          const auto scan_ns = al_fx_sub(al_sys_time_ns(), t_scan0);
          const auto t_comp0 = al_sys_time_ns();
          const auto topo_idxs = xal_macho_topo_all(int64_t{0}, n_user, metas, mod_owner, AlMap{}, nullptr);
          const auto ord_hashes = xal_macho_idx_field(topo_idxs, fvec, int64_t{4}, nullptr);
          const auto [obj_path, obj_bytes, obj_hit, oerr] = xal_ext_ensure_obj(
            target,
            topo_idxs,
            fvec,
            ord_hashes,
            src_map,
            compiler,
            tc_mode,
            cache_dir
          );
          if (al_truthy(oerr)) {
            return xal_fail_staged(stage_info, oerr);
          } else {
            const auto comp_ns = al_fx_sub(al_sys_time_ns(), t_comp0);
            const auto t_lnk0 = al_sys_time_ns();
            const auto ar_bytes = al_if(al_truthy(is_win), [&]() { return xal_coff_lib_pack("app.obj", obj_bytes); }, [&]() { return xal_bsd_ar_pack("app.o", obj_bytes); });
            const auto plan_json = xal_ext_link_plan_json(
              target,
              out_path,
              obj_path,
              parse_hits,
              parse_misses,
              al_truthy(obj_hit),
              xal_dbg_mode_p(tc_mode)
            );
            const auto link_err = xal_macho_publish_pair(out_path, ar_bytes, plan_p, plan_json, stage_info);
            if (al_truthy(link_err)) {
              return xal_fail_staged(stage_info, link_err);
            } else {
              const auto lnk_ns = al_fx_sub(al_sys_time_ns(), t_lnk0);
              const auto tot_ns = al_fx_sub(al_sys_time_ns(), t_tot0);
              const auto out_bs = al_or(xal_read_input(out_path), [&]() -> AlVal { return ""; });
              const auto out_sz = al_len(out_bs);
              (void)(xal_cleanup_stage_info(stage_info));
              return std::make_tuple(std::vector<AlVal>{
                out_path,
                manifest_path,
                compiler_label,
                cache_dir,
                n_user,
                n_user,
                nullptr,
                parse_hits,
                parse_misses,
                parse_hits,
                parse_misses,
                obj_hit,
                nullptr,
                al_fx_div(al_fx_add(scan_ns, int64_t{50000}), int64_t{100000}),
                al_fx_div(al_fx_add(comp_ns, int64_t{50000}), int64_t{100000}),
                int64_t{0},
                al_fx_div(al_fx_add(lnk_ns, int64_t{50000}), int64_t{100000}),
                al_fx_div(al_fx_add(tot_ns, int64_t{50000}), int64_t{100000}),
                out_sz,
                al_len(obj_bytes),
                int64_t{0},
                int64_t{0},
                int64_t{0},
                int64_t{0},
                int64_t{0},
                target,
                plan_p,
              }, nullptr);
            }
          }
        }
      }
    }
  }
}

/// True when `tc-mode` carries the `-g` / `--debug-info` (`+dbg`) flag.
[[nodiscard]] bool xal_dbg_mode_p(std::string tc_mode) {
  return (al_string_find(tc_mode, "+dbg", int64_t{0}) >= int64_t{0});
}

/// Decode a hex-encoded byte string `s` from `i` to `n`.
// local
[[nodiscard]] std::string xal_dbg_hex_decode(std::string s, int64_t i, int64_t n, XalStrlist acc) {
  if (al_fx_add(i, int64_t{1}) >= n) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto hi = xal_hex_nib(al_at(s, i));
    const auto lo = xal_hex_nib(al_at(s, al_fx_add(i, int64_t{1})));
    if ((hi < int64_t{0}) || (lo < int64_t{0})) {
      return al_bytes_concat(al_reverse(acc));
    } else {
      return xal_dbg_hex_decode(
        s,
        al_fx_add(i, int64_t{2}),
        n,
        al_cons(al_bytes_byte((al_shl(hi, int64_t{4}) | lo)), acc)
      );
    }
  }
}

/// Extract all `+dmap:<hex>` `--debug-prefix-map` `(old . new)` pairs from `tc-mode` in CLI order.
// local
[[nodiscard]] std::vector<XalStrpair> xal_dbg_extract_maps(std::string tc_mode, int64_t pos, std::vector<XalStrpair> acc) {
  const auto hit = al_string_find(tc_mode, "+dmap:", pos);
  if (hit < int64_t{0}) {
    return al_reverse(acc);
  } else {
    const auto hs = al_fx_add(hit, int64_t{6});
    const auto nxt = al_string_find(tc_mode, "+", hs);
    const auto he = al_if((nxt < int64_t{0}), [&]() { return al_len(tc_mode); }, [&]() { return nxt; });
    const auto raw = xal_dbg_hex_decode(al_sub(tc_mode, hs, he), int64_t{0}, al_fx_sub(he, hs), nullptr);
    const auto eqp = al_string_find(raw, "=", int64_t{0});
    const auto acc2 = al_if((eqp > int64_t{0}), [&]() { return al_cons(al_cons(al_sub(raw, int64_t{0}, eqp), al_sub(raw, al_fx_add(eqp, int64_t{1}), al_len(raw))), acc); }, [&]() { return acc; });
    return xal_dbg_extract_maps(tc_mode, he, acc2);
  }
}

/// Format `s` as an Alien double-quoted string literal escaping `\`, `"`, `\n`, `\r`, `\t` and dropping raw controls.
// local
[[nodiscard]] std::string xal_dbg_lisp_str_loop(std::string s, int64_t i, int64_t n, XalStrlist acc) {
  if (i >= n) {
    return al_cat("\"", al_bytes_concat(al_reverse(acc)), "\"");
  } else {
    const auto c = al_at(s, i);
    return xal_dbg_lisp_str_loop(
      s,
      al_fx_add(i, int64_t{1}),
      n,
      [&]() -> AlVal {
        if (c == int64_t{92}) {
          return al_cons("\\\\", acc);
        } else if (c == int64_t{34}) {
          return al_cons("\\\"", acc);
        } else if (c == int64_t{10}) {
          return al_cons("\\n", acc);
        } else if (c == int64_t{13}) {
          return al_cons("\\r", acc);
        } else if (c == int64_t{9}) {
          return al_cons("\\t", acc);
        } else if ((c < int64_t{32}) || (c == int64_t{127})) {
          return acc;
        } else {
          return al_cons(al_bytes_byte(c), acc);
        }
      }()
    );
  }
}

/// Format a list of strings as an Alien string list literal `("a" "b" ...)`.
// local
[[nodiscard]] std::string xal_dbg_lisp_slist(XalStrlist xs, XalStrlist acc) {
  if (al_is_null(xs)) {
    return al_cat("(", al_bytes_concat(al_reverse(acc)), ")");
  } else {
    return xal_dbg_lisp_slist(
      al_tail(xs),
      al_cons(al_cat((al_is_null(acc) ? "" : " "), xal_dbg_lisp_str_loop(al_head(xs), int64_t{0}, al_len(al_head(xs)), nullptr)), acc)
    );
  }
}

/// Format a list of `(old . new)` pairs as an Alien alist literal `(("old" . "new") ...)`.
// local
[[nodiscard]] std::string xal_dbg_lisp_plist(std::vector<XalStrpair> ps, XalStrlist acc) {
  if (al_list_empty(ps)) {
    return al_cat("(", al_bytes_concat(al_reverse(acc)), ")");
  } else {
    const auto p = al_head(ps);
    return xal_dbg_lisp_plist(
      al_tail(ps),
      al_cons(al_cat((al_is_null(acc) ? "" : " "), "(", xal_dbg_lisp_str_loop(al_head(p), int64_t{0}, al_len(al_head(p)), nullptr), " . ", xal_dbg_lisp_str_loop(al_tail(p), int64_t{0}, al_len(al_tail(p)), nullptr), ")"), acc)
    );
  }
}

/// Resolve the current working directory via `pwd`, falling back to `"/"`.
// local
// effects: (!exec !try)
[[nodiscard]] std::string xal_dbg_cwd() {
  const auto r = al_sys_exec(al_list("pwd"), "");
  const auto o = al_head(al_tail(r));
  if ((al_head(r) == int64_t{0}) && (al_len(o) > int64_t{1})) {
    return al_sub(o, int64_t{0}, al_fx_sub(al_len(o), int64_t{1}));
  } else {
    return "/";
  }
}

/// Make relative paths absolute against `cwd` while preserving manifest order.
// local
[[nodiscard]] XalStrlist xal_dbg_abs_paths(std::string cwd, XalStrlist ps, XalStrlist acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(ps);
    const auto ap = al_if(((al_len(p) > int64_t{0}) && (al_at_c<0>(p) == int64_t{47})), [&]() { return p; }, [&]() { return xal_path_join(cwd, p); });
    return xal_dbg_abs_paths(cwd, al_tail(ps), al_cons(ap, acc));
  }
}

/// Collect source hashes from `fvec` in manifest order `0..n-1`.
// local
[[nodiscard]] XalStrlist xal_dbg_ordered_hashes(std::vector<AlVal> fvec, int64_t i, int64_t n, XalStrlist acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    return xal_dbg_ordered_hashes(
      fvec,
      al_fx_add(i, int64_t{1}),
      n,
      al_cons(al_at_c<4>(al_at(fvec, i)), acc)
    );
  }
}

/// True when `bs` begins with a valid 64-byte ELF header (`\x7fELF`).
// local
[[nodiscard]] bool xal_dbg_elf_valid_p(AlVal bs) {
  return (al_is_str(bs) &&
    (al_len(bs) >= int64_t{64}) &&
    (al_at_c<0>(bs) == int64_t{127}) &&
    (al_at_c<1>(bs) == int64_t{69}) &&
    (al_at_c<2>(bs) == int64_t{76}) &&
    (al_at_c<3>(bs) == int64_t{70}));
}

/// Build compiler argv for Linux ELF64 `-g` build using the verified compiler snapshot, placing compiler-side flags after `--`.
// local
[[nodiscard]] XalStrlist xal_dbg_compile_argv(std::string comp_bin, std::string target, std::string tc_mode, std::string man_path, std::string out_elf, std::string dbg_spec) {
  const auto is_a64 = al_equal(target, "aarch64-linux");
  const auto o2 = xal_o2_mode_p(tc_mode);
  const auto acr = xal_acr_mode_of(tc_mode);
  const auto vir = xal_verify_ir_mode_p(tc_mode);
  const auto plus = al_string_find(tc_mode, "+", int64_t{0});
  const auto tcm = al_if((plus < int64_t{0}), [&]() { return tc_mode; }, [&]() { return al_sub(tc_mode, int64_t{0}, plus); });
  const auto entry = [&]() -> AlVal {
    if (!(al_equal(acr, ""))) {
      if (al_truthy(is_a64)) {
        return "xa-acr-compile-a64-elf-opts";
      } else {
        return "xa-acr-compile-elf-opts";
      }
    } else if (al_truthy(vir)) {
      return "xa-compile-air-elf-verified";
    } else if (al_truthy(is_a64)) {
      return "xa-compile-air-a64-elf-dbg";
    } else {
      return "xa-compile-air-m4b-elf-dbg";
    }
  }();
  const auto args_s = [&]() -> AlVal {
    if (!(al_equal(acr, ""))) {
      return al_cat("(", (al_truthy(o2) ? "t " : "nil "), (al_equal(acr, "acr-coop") ? "nil " : "t "), "nil \"all\" nil ", dbg_spec, ")");
    } else if (al_truthy(vir)) {
      return al_cat("(\"all\" t nil t ", (al_truthy(o2) ? "t " : "nil "), "nil nil ", (al_truthy(is_a64) ? "t " : "nil "), dbg_spec, ")");
    } else {
      return al_cat("(\"all\" t nil t ", (al_truthy(o2) ? "t " : "nil "), "nil nil ", dbg_spec, ")");
    }
  }();
  const auto b0 = al_list(
    comp_bin,
    "--call",
    entry,
    "--aln-manifest",
    man_path,
    "--args",
    args_s,
    "--out-elf",
    out_elf
  );
  const auto b1 = [&]() -> AlVal {
    if (al_equal(tcm, "strict")) {
      return al_append(b0, al_list("--strict-types"));
    } else if (al_equal(tcm, "notc")) {
      return al_append(b0, al_list("--no-typecheck"));
    } else {
      return b0;
    }
  }();
  const auto lse = al_if(al_truthy(is_a64), [&]() { return xal_a64_lse_dd_flag(tc_mode); }, [&]() { return nullptr; });
  const auto dp = al_if(al_truthy(is_a64), [&]() { return xal_a64_dp_dd_flag(tc_mode); }, [&]() { return nullptr; });
  const auto fpc = (al_string_find(tc_mode, "+fp-contract=fast", int64_t{0}) >= int64_t{0});
  const auto extra = al_append(al_if(al_truthy(vir), [&]() { return al_list("--verify-ir"); }, [&]() { return nullptr; }), al_append(al_if(al_truthy(fpc), [&]() { return al_list("--fp-contract=fast"); }, [&]() { return nullptr; }), al_append(al_if(al_truthy(lse), [&]() { return al_list(lse); }, [&]() { return nullptr; }), al_if(al_truthy(dp), [&]() { return al_list(dp); }, [&]() { return nullptr; }))));
  if (!al_list_empty(extra)) {
    return al_append(b1, al_cons("--", extra));
  } else {
    return b1;
  }
}

/// Re-verify every manifest source file still matches its pre-compile digest before publishing to the cache.
// local
// effects: (!fs-ro !try)
[[nodiscard]] bool xal_dbg_hashes_match_p(XalStrlist ps, XalStrlist hs) {
  if (al_is_null(ps)) {
    return al_is_null(hs);
  } else if (al_is_null(hs)) {
    return false;
  } else if (al_is_null(xal_read_matching_source(al_head(ps), al_head(hs)))) {
    return false;
  } else {
    return xal_dbg_hashes_match_p(al_tail(ps), al_tail(hs));
  }
}

/// Expand both RW `PT_LOAD` `p_memsz` and the `.bss` `Elf64_Shdr` `sh_size` when `--bss-size > 180224`.
// local
[[nodiscard]] std::optional<std::string> xal_dbg_patch_bss_size(std::string bs, int64_t bss_size) {
  return xal_dbg_patch_elf_bss_size(bs, bss_size);
}

/// Compile or reuse a content-addressed whole-program Linux ELF64 `-g` executable in `cache-dir` with key-bound SHA-256 verification.
// local
// effects: (!io !fs !exec !try)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xal_dbg_ensure_elf(std::string target, XalStrlist abs_paths, XalStrlist ord_hashes, std::vector<AlVal> compiler, std::string tc_mode, int64_t bss_size, std::string cache_dir, std::string cwd) {
  const auto comp_key = al_at_c<1>(compiler);
  const auto dkey = xal_hash16_multi(al_cons("elf-dbg-v2", al_cons(comp_key, al_cons(target, al_cons(tc_mode, al_cons(al_str(bss_size), al_cons(cwd, al_append(abs_paths, ord_hashes))))))));
  const auto elf_path = xal_path_join(cache_dir, al_cat("elfdbg_", dkey, ".elf"));
  const auto sha_path = xal_path_join(cache_dir, al_cat("elfdbg_", dkey, ".sha256"));
  const auto c_elf = xal_read_input(elf_path);
  const auto c_sha = xal_read_input(sha_path);
  const auto hit_p = (xal_dbg_elf_valid_p(c_elf) &&
    al_is_str(c_sha) &&
    al_equal(xal_sha256_hex(al_cat("ELF-DBG-V2\n", dkey, "\n", c_elf)), c_sha));
  if (al_truthy(hit_p)) {
    return std::make_tuple(c_elf, true, nullptr);
  } else {
    const auto snap0 = al_at_c<0>(compiler);
    const auto comp_bytes = al_vec_get_or(compiler, int64_t{7}, nullptr);
    const auto comp_bin = [&]() -> AlVal {
      if (al_is_str(snap0) && (al_len(snap0) > int64_t{0})) {
        return snap0;
      } else if (al_is_str(comp_bytes)) {
        return xal_ensure_cached_compiler_snap(cache_dir, comp_key, comp_bytes);
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(comp_bin)) {
      return std::make_tuple(nullptr, nullptr, "Cannot materialize private compiler snapshot for -g ELF64 build");
    } else {
      const auto tag = al_str(al_sys_time_ns());
      const auto tmp_man = al_cat(elf_path, ".man.", tag);
      const auto tmp_elf = al_cat(elf_path, ".tmp.", tag);
      const auto tmp_sha = al_cat(sha_path, ".tmp.", tag);
      const auto pmaps = xal_dbg_extract_maps(tc_mode, int64_t{0}, {});
      const auto dspec = al_cat("(", xal_dbg_lisp_str_loop(cwd, int64_t{0}, al_len(cwd), nullptr), " ", xal_dbg_lisp_slist(al_reverse(abs_paths), nullptr), " () ", xal_dbg_lisp_plist(pmaps, nullptr), " nil)");
      const auto wm_ok = bytes_write_file(
        al_bytes_concat(xal_macho_man_lines(abs_paths, nullptr)),
        tmp_man,
        int64_t{384}
      );
      if (!al_truthy(wm_ok)) {
        (void)(al_try([=]() -> AlVal {
          return al_sys_unlink(tmp_man);
        }));
        return std::make_tuple(nullptr, nullptr, "Cannot write temporary manifest for -g ELF64 build");
      } else {
        const auto ex = al_sys_exec(xal_dbg_compile_argv(comp_bin, target, tc_mode, tmp_man, tmp_elf, dspec), "");
        (void)(al_try([=]() -> AlVal {
          return al_sys_unlink(tmp_man);
        }));
        if (!(al_head(ex) == int64_t{0})) {
          (void)(al_try([=]() -> AlVal {
            return al_sys_unlink(tmp_elf);
          }));
          return std::make_tuple(nullptr, nullptr, al_cat("-g ELF64 compile failed: ", al_nth(int64_t{2}, ex), al_head(al_tail(ex))));
        } else if (!(xal_dbg_hashes_match_p(abs_paths, ord_hashes))) {
          (void)(al_try([=]() -> AlVal {
            return al_sys_unlink(tmp_elf);
          }));
          return std::make_tuple(nullptr, nullptr, "Source changed during -g ELF64 build");
        } else {
          const auto bs0 = xal_read_input(tmp_elf);
          if (!xal_dbg_elf_valid_p(bs0)) {
            (void)(al_try([=]() -> AlVal {
              return al_sys_unlink(tmp_elf);
            }));
            return std::make_tuple(nullptr, nullptr, "Invalid ELF64 binary emitted for -g build");
          } else {
            const auto bs = xal_dbg_patch_bss_size(bs0, bss_size);
            if (al_is_null(bs)) {
              (void)(al_try([=]() -> AlVal {
                return al_sys_unlink(tmp_elf);
              }));
              return std::make_tuple(nullptr, nullptr, "Cannot patch RW PT_LOAD p_memsz and .bss sh_size for --bss-size in -g ELF64");
            } else {
              const auto wrote_p = al_or(
                (bss_size == int64_t{180224}),
                [&]() -> AlVal {
                  return bytes_write_file(bs, tmp_elf, int64_t{384});
                }
              );
              const auto dig = xal_sha256_hex(al_cat("ELF-DBG-V2\n", dkey, "\n", bs));
              const auto ch_ok = al_and(
                wrote_p,
                [&]() -> AlVal {
                  return (al_head(al_sys_exec(al_list("/bin/chmod", "0600", tmp_elf), "")) == int64_t{0});
                }
              );
              const auto pub_ok = al_and(
                ch_ok,
                [&]() -> AlVal {
                  return al_and(
                    bytes_write_file(dig, tmp_sha, int64_t{384}),
                    [&]() -> AlVal {
                      return al_and(
                        sys_rename(tmp_elf, elf_path),
                        [&]() -> AlVal {
                          return sys_rename(tmp_sha, sha_path);
                        }
                      );
                    }
                  );
                }
              );
              if (al_truthy(pub_ok)) {
                return std::make_tuple(bs, nullptr, nullptr);
              } else {
                (void)(al_try([=]() -> AlVal {
                  return al_sys_unlink(tmp_elf);
                }));
                (void)(al_try([=]() -> AlVal {
                  return al_sys_unlink(tmp_sha);
                }));
                return std::make_tuple(nullptr, nullptr, al_cat("Cannot publish cached -g ELF64 binary: ", elf_path));
              }
            }
          }
        }
      }
    }
  }
}

/// Whole-program cached Linux ELF64 `-g` builder preserving full DWARF sections across all manifest modules.
// effects: (!io !fs !exec !actors !try)
[[nodiscard]] AlVal xal_build_linux_dbg_manifest(std::string target, std::string manifest_path, std::string out_elf, std::vector<AlVal> compiler, std::string cache_dir, XalIntpair wb_pair, int64_t t_tot0) {
  const auto nw = al_if((al_head(wb_pair) <= int64_t{0}), [&]() { return xal_default_workers(); }, [&]() { return al_head(wb_pair); });
  const auto bss_size = al_tail(wb_pair);
  const auto compiler_label = al_at_c<2>(compiler);
  const auto key_path = al_vec_get_or(compiler, int64_t{5}, nullptr);
  const auto staging_dir = al_vec_get_or(compiler, int64_t{6}, nullptr);
  const auto stage_info = al_vec_get_or(compiler, int64_t{8}, nullptr);
  const auto pre_upaths = al_vec_get_or(compiler, int64_t{9}, nullptr);
  const auto tc_mode = al_vec_get_or(compiler, int64_t{10}, "");
  const auto t_scan0 = al_sys_time_ns();
  const auto plan_path = xal_path_join(cache_dir, xal_plan_file_name_for(target));
  if (bss_size < int64_t{180224}) {
    return xal_fail_staged(
      stage_info,
      "--bss-size < 180224 is not supported with -g (minimum runtime BSS is 180224)"
    );
  } else {
    return xal_let_chain(
      xal_fail_staged(stage_info),
      (bind_ok(
        calias(cerr),
        xal_output_cache_alias(out_elf, cache_dir, key_path, plan_path, staging_dir)
      ))(fail_if(calias), [&]() -> AlVal {
        const auto [user_paths, merr] = [&]() -> std::tuple<AlVal, AlVal> {
          if (al_truthy(pre_upaths)) {
            return std::make_tuple(pre_upaths, nullptr);
          } else {
            return xal_read_manifest(manifest_path);
          }
        }();
        return nullptr;
      }(), [&]() -> AlVal {
        const auto [alias, alias_err] = [&]() -> std::tuple<AlVal, AlVal> {
          if ((!al_truthy(merr)) && al_is_null(pre_upaths)) {
            return xal_output_input_alias(
              out_elf,
              al_cons(compiler_label, al_cons(manifest_path, user_paths))
            );
          } else {
            return std::make_tuple(nullptr, nullptr);
          }
        }();
        return nullptr;
      }(), fail_if(merr), fail_if(alias_err), fail_when(alias, al_cat("XAO output aliases a build input: ", alias)), bind_ok(fstats(src_map, ferr), xal_hash_all_sources_with_srcs(user_paths, nw))),
      [&]() -> AlVal {
        const auto dup_err = xal_manifest_dup_err_with_srcs(user_paths, nw, src_map);
        if (al_is_str(dup_err)) {
          return xal_fail_staged(stage_info, dup_err);
        } else {
          const auto fvec = al_vec_from_list(fstats);
          const auto n_user = al_len(fvec);
          const auto cwd = xal_dbg_cwd();
          const auto abs_paths = xal_dbg_abs_paths(cwd, user_paths, nullptr);
          const auto ord_hashes = xal_dbg_ordered_hashes(fvec, int64_t{0}, n_user, nullptr);
          const auto scan_ns = al_fx_sub(al_sys_time_ns(), t_scan0);
          const auto t_comp0 = al_sys_time_ns();
          const auto [elf_bytes, hit_p, cerr2] = xal_dbg_ensure_elf(
            target,
            abs_paths,
            ord_hashes,
            compiler,
            tc_mode,
            bss_size,
            cache_dir,
            cwd
          );
          if (al_truthy(cerr2)) {
            return xal_fail_staged(stage_info, cerr2);
          } else {
            const auto comp_ns = al_fx_sub(al_sys_time_ns(), t_comp0);
            const auto t_lnk0 = al_sys_time_ns();
            if (!(al_truthy(xal_publish_elf_with_stage(elf_bytes, out_elf, stage_info)))) {
              return xal_fail_staged(
                stage_info,
                al_cat("Failed to publish -g ELF64 atomically to ", out_elf)
              );
            } else {
              const auto lnk_ns = al_fx_sub(al_sys_time_ns(), t_lnk0);
              const auto tot_ns = al_fx_sub(al_sys_time_ns(), t_tot0);
              const auto hits = (al_truthy(hit_p) ? int64_t{1} : int64_t{0});
              const auto misses = (al_truthy(hit_p) ? int64_t{0} : int64_t{1});
              (void)(xal_cleanup_stage_info(stage_info));
              return al_values(std::vector<AlVal>{
                out_elf,
                manifest_path,
                compiler_label,
                cache_dir,
                n_user,
                n_user,
                true,
                hits,
                misses,
                hits,
                misses,
                hit_p,
                true,
                al_fx_div(al_fx_add(scan_ns, int64_t{50000}), int64_t{100000}),
                al_fx_div(al_fx_add(comp_ns, int64_t{50000}), int64_t{100000}),
                int64_t{0},
                al_fx_div(al_fx_add(lnk_ns, int64_t{50000}), int64_t{100000}),
                al_fx_div(al_fx_add(tot_ns, int64_t{50000}), int64_t{100000}),
                al_len(elf_bytes),
                int64_t{0},
                int64_t{0},
                int64_t{0},
                int64_t{0},
                int64_t{0},
                int64_t{0},
                "linux-dbg-elf",
                target,
              }, nullptr);
            }
          }
        }
      }()
    );
  }
}

