// [Alien pure view (cpp) | 181 fns, 0 structs | 96 effectful]
// effects: sys-exec=1, spawn=1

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
template <typename C1, typename C2> inline auto al_append(C1 a, const C2& b) {
  if constexpr (requires { a.insert(a.end(), b.begin(), b.end()); }) a.insert(a.end(), b.begin(), b.end());
  else { (void)b; }
  return a;
}
template <typename X, typename C> inline bool al_member(const X& x, const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    for (const auto& e : xs) { if (al_equal(x, e)) return true; }
    return false;
  } else { (void)x; (void)xs; return false; }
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
inline AlVal al_recv() { return nullptr; }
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
inline int64_t al_string_find(const std::string& s, const std::string& pat, int64_t start) {
  if (start < 0 || static_cast<std::size_t>(start) > s.size()) return -1;
  const auto pos = s.find(pat, static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}
inline AlVal al_print(const AlVal&) { return nullptr; }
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
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
inline std::string al_read_file(const std::string&) { return {}; }
inline AlVal al_write_file(const std::string&, const std::string&) { return nullptr; }
inline AlVal al_print_err(const AlVal&) { return nullptr; }
inline std::vector<AlVal> al_sys_exec(const AlVal&, const std::string&) { return {}; }
inline int64_t al_sys_time_ns() { return 0; }
inline AlVal al_sys_stat(const std::string&) { return nullptr; }
inline std::vector<std::string> al_sys_argv() { return {}; }
inline int64_t al_sys_mkdir(const std::string&) { return 0; }
inline AlPid<> al_self() { return 0; }
template <typename... Args> inline AlPid<> al_spawn(Args&&...) { return 0; }
inline AlVal al_send(const AlVal&, const AlVal&) { return nullptr; }
inline AlVal al_monitor(const AlVal&) { return nullptr; }

// namespace s = str  (import str)
// namespace cli = cli  (import cli)
// namespace sh = sh  (import sh)
// namespace tk = testkit  (import testkit)
// namespace exp_manifest = xa_run_tests_lib  (import xa_run_tests_lib)

/// List of string tokens (argv, lines, file paths, tool names).
using XrtStrList = std::vector<std::string>;

/// Fixed-arity command result triple #(rc stdout stderr).
using XrtCmdRes = std::tuple<int64_t, std::string, std::string>;

/// Timed job execution result #(rc stdout stderr elapsed-ms).
using XrtJobRes = std::tuple<int64_t, std::string, std::string, int64_t>;

/// Immutable runner accounting state #(fails-rev skipped-rev skiplines-rev capture-p captured-rev).
using XrtState = std::tuple<XrtStrList, XrtStrList, XrtStrList, bool, XrtStrList>;

/// Tagged job specification #(kind label log-save payload).
using XrtJob = std::tuple<AlSym, std::string, std::string, AlVal>;

/// Indexed actor-wave work item #(idx job).
using XrtIdxJob = std::tuple<int64_t, XrtJob>;

/// Map from string keys to boolean membership flags.
using XrtStrSet = std::unordered_map<std::string, bool>;

/// Map from worker actor PID to boolean live-monitor membership.
using XrtPidSet = std::unordered_map<AlPid<>, bool>;

/// Map from worker actor PID to its active indexed job item.
using XrtActiveMap = std::unordered_map<AlPid<>, XrtIdxJob>;

/// Map from 0-based submission index to settled timed job result.
using XrtResMap = std::unordered_map<int64_t, XrtJobRes>;

/// Immutable runner configuration map.
using XrtCfg = std::unordered_map<std::string, AlVal>;

/// Convert a dynamic sh ExecRes vector into a statically checked #(rc stdout stderr) tuple.
[[nodiscard]] XrtCmdRes xrt_as_cmd_res(std::vector<AlVal> r) {
  return std::make_tuple(al_at_c<0>(r), al_at_c<1>(r), al_at_c<2>(r));
}

/// Write non-empty text to stdout without adding a duplicate trailing newline.
// effects: !io
[[nodiscard]] AlVal xrt_write_stdout(std::string text) {
  const auto n = al_len(text);
  if (n == int64_t{0}) {
    return nullptr;
  } else if (al_at(text, al_fx_sub(n, int64_t{1})) == int64_t{10}) {
    return al_print(al_sub(text, int64_t{0}, al_fx_sub(n, int64_t{1})));
  } else {
    return al_print(text);
  }
}

/// Write non-empty text to stderr via print-err without adding a duplicate trailing newline.
// effects: !io
[[nodiscard]] AlVal xrt_write_stderr(std::string text) {
  const auto n = al_len(text);
  if (n == int64_t{0}) {
    return nullptr;
  } else if (al_at(text, al_fx_sub(n, int64_t{1})) == int64_t{10}) {
    return al_print_err(al_sub(text, int64_t{0}, al_fx_sub(n, int64_t{1})));
  } else {
    return al_print_err(text);
  }
}

/// Combine captured stdout and stderr strings without gluing adjacent lines when stdout lacks a trailing LF.
[[nodiscard]] std::string xrt_combine_output(std::string out, std::string err) {
  if (al_len(err) == int64_t{0}) {
    return out;
  } else if (al_len(out) == int64_t{0}) {
    return err;
  } else if (al_at(out, al_fx_sub(al_len(out), int64_t{1})) == int64_t{10}) {
    return al_cat(out, err);
  } else {
    return al_cat(out, "\n", err);
  }
}

/// Check whether a string contains no unsafe control bytes (CR, LF, NUL) or '..' path segments.
[[nodiscard]] AlVal xrt_safe_home_p(auto home) {
  return (al_is_str(home) &&
    (al_len(home) > int64_t{0}) &&
    (al_at_c<0>(home) == int64_t{47}) &&
    (al_bytes_find_byte(home, int64_t{0}, int64_t{0}) < int64_t{0}) &&
    (al_bytes_find_byte(home, int64_t{0}, int64_t{10}) < int64_t{0}) &&
    (al_bytes_find_byte(home, int64_t{0}, int64_t{13}) < int64_t{0}) &&
    (!(al_truthy(s::ends_with(home, "/..")))) &&
    (!(al_truthy(s::contains(home, "/../")))));
}

/// Build the augmented PATH including rootless user tool directories.
[[nodiscard]] AlVal xrt_augment_path(auto home, auto base_path) {
  const auto base = al_if(al_is_str(base_path), [&]() { return base_path; }, [&]() { return "/usr/bin:/bin"; });
  if (!al_truthy(xrt_safe_home_p(home))) {
    return base;
  } else {
    return s::join_nonempty(
      al_list(
        al_cat(home, "/.local/bin"),
        al_cat(home, "/.local/lean4/bin"),
        al_cat(home, "/.elan/bin"),
        al_cat(home, "/.cargo/bin"),
        base
      ),
      ":"
    );
  }
}

/// Test whether dir looks like an Alien repository root containing compiler sources and CLI tool.
// effects: !fs-ro
[[nodiscard]] AlVal xrt_repo_root_p(auto dir) {
  return al_and(
    al_is_str(dir),
    [&]() -> AlVal {
      return al_and(
        (al_len(dir) > int64_t{0}),
        [&]() -> AlVal {
          return al_and(
            sh::file_p(sh::path_join(dir, "src/xa_ir_asm.aln")),
            [&]() -> AlVal {
              return sh::file_p(sh::path_join(dir, "tools/xa_cli.aln"));
            }
          );
        }
      );
    }
  );
}

/// Walk upward from dir (bounded to 16 levels) to locate an enclosing Alien repository root, or nil.
// effects: !fs-ro
[[nodiscard]] std::optional<std::string> xrt_walk_up_repo(std::optional<std::string> dir, int64_t depth) {
  if (al_is_null(dir) || (depth <= int64_t{0})) {
    return std::nullopt;
  } else if (al_truthy(xrt_repo_root_p(dir))) {
    return dir;
  } else {
    const auto parent = sh::dirname(dir);
    if (al_equal(parent, dir)) {
      return std::nullopt;
    } else {
      return xrt_walk_up_repo(parent, al_fx_sub(depth, int64_t{1}));
    }
  }
}

/// Scan colon-separated absolute PATH directories in order for an executable regular file matching name.
// effects: !fs-ro
[[nodiscard]] std::optional<std::string> xrt_which_in_dirs(std::string name, XrtStrList dirs) {
  if (al_list_empty(dirs)) {
    return std::nullopt;
  } else {
    const auto d = al_head(dirs);
    if ((al_len(d) == int64_t{0}) || (!(al_at_c<0>(d) == int64_t{47}))) {
      return xrt_which_in_dirs(name, al_tail(dirs));
    } else {
      const auto p = sh::path_join(d, name);
      if (al_truthy(sh::file_p(p)) && al_truthy(sh::exec_p(p))) {
        return p;
      } else {
        return xrt_which_in_dirs(name, al_tail(dirs));
      }
    }
  }
}

/// Locate a bare executable strictly along search-path in PATH precedence order with zero forks.
// effects: !fs-ro
[[nodiscard]] std::optional<std::string> xrt_which_in_path(auto name, auto search_path) {
  if ((!al_is_str(name)) ||
    (al_len(name) == int64_t{0}) ||
    al_equal(name, ".") ||
    al_equal(name, "..") ||
    al_truthy(s::contains(name, "/"))) {
    return std::nullopt;
  } else if ((!al_is_str(search_path)) || (al_len(search_path) == int64_t{0})) {
    return std::nullopt;
  } else {
    return xrt_which_in_dirs(al_narrow<std::string>(name), s::split_char(search_path, ":"));
  }
}

/// Resolve the canonical path of the running executable via /proc/self/exe with PATH/slash-safe argv0 fallback.
// effects: (!fs-ro !exec)
[[nodiscard]] std::string xrt_self_exe(std::string argv0, std::string base_path) {
  const auto lnk = sys_readlink("/proc/self/exe");
  if (al_is_str(lnk) &&
    (al_len(lnk) > int64_t{1}) &&
    (al_at_c<0>(lnk) == int64_t{47}) &&
    al_truthy(sh::file_p(lnk))) {
    return lnk;
  } else if ((al_len(argv0) > int64_t{0}) && al_truthy(s::contains(argv0, "/"))) {
    const auto rp = sh::realpath(argv0);
    if (al_is_str(rp) && al_truthy(sh::file_p(rp))) {
      return rp;
    } else {
      return "";
    }
  } else if (al_len(argv0) > int64_t{0}) {
    const auto hit = xrt_which_in_path(argv0, base_path);
    if (!al_is_null(hit)) {
      return (*hit);
    } else {
      return "";
    }
  } else {
    return "";
  }
}

/// Detect the Alien repository root from ALIEN_REPO_ROOT, CWD, ALIEN_SCRIPT_PATH ancestors, executable ancestors, or CWD ancestors.
// effects: !fs-ro
[[nodiscard]] std::string xrt_detect_repo_root(std::optional<std::string> env_repo, std::string cur_dir, std::string self_exe, std::optional<std::string> env_script) {
  const auto d_sp = al_if(((!al_is_null(env_script)) && (al_len(env_script) > int64_t{0})), [&]() { return sh::dirname(env_script); }, [&]() { return ""; });
  const auto d1 = al_if((al_len(self_exe) > int64_t{0}), [&]() { return sh::dirname(self_exe); }, [&]() { return ""; });
  if ((!al_is_null(env_repo)) &&
    (al_len(env_repo) > int64_t{0}) &&
    al_truthy(xrt_repo_root_p(env_repo))) {
    return (*env_repo);
  } else if (al_truthy(xrt_repo_root_p(cur_dir))) {
    return cur_dir;
  } else {
    const auto from_sp = al_if((al_len(d_sp) > int64_t{0}), [&]() { return xrt_walk_up_repo(d_sp, int64_t{16}); }, [&]() { return nullptr; });
    if (!al_is_null(from_sp)) {
      return from_sp;
    } else {
      const auto from_exe = al_if((al_len(d1) > int64_t{0}), [&]() { return xrt_walk_up_repo(d1, int64_t{16}); }, [&]() { return nullptr; });
      if (!al_is_null(from_exe)) {
        return from_exe;
      } else {
        const auto up = xrt_walk_up_repo(cur_dir, int64_t{16});
        if (!al_is_null(up)) {
          return (*up);
        } else {
          return cur_dir;
        }
      }
    }
  }
}

/// Test whether path is a non-symlink regular file with at least one read permission bit via sys-lstat.
// effects: !fs-ro
[[nodiscard]] AlVal xrt_plain_reg_file_p(auto path) {
  if ((!al_is_str(path)) || (al_len(path) == int64_t{0})) {
    return nullptr;
  } else {
    const auto st = sys_lstat(path);
    return ((!al_is_null(st)) &&
      (!(al_truthy(al_nth(int64_t{3}, st)))) &&
      ((al_nth(int64_t{2}, st) & int64_t{61440}) == int64_t{32768}) &&
      (!((al_nth(int64_t{2}, st) & int64_t{292}) == int64_t{0})));
  }
}

/// Filter sys-readdir entries (excluding hidden dotfiles) by prefix, suffix, exclusion, and regular-file status.
// effects: !fs-ro
[[nodiscard]] AlVal xrt_filter_dir_files(auto abs_dir, auto rel_dir, auto entries, auto pfx, auto sfx, auto excl, auto acc) {
  if (al_is_null(entries)) {
    return s::sort_strings(acc);
  } else {
    const auto nm = al_head(entries);
    if ((al_len(nm) > int64_t{0}) &&
      (!(al_at_c<0>(nm) == int64_t{46})) &&
      ((al_len(pfx) == int64_t{0}) || al_truthy(s::starts_with(nm, pfx))) &&
      ((al_len(sfx) == int64_t{0}) || al_truthy(s::ends_with(nm, sfx))) &&
      (al_is_null(excl) || (!(al_equal(nm, excl)))) &&
      al_truthy(sh::file_p(sh::path_join(abs_dir, nm)))) {
      return xrt_filter_dir_files(
        abs_dir,
        rel_dir,
        al_tail(entries),
        pfx,
        sfx,
        excl,
        al_cons(sh::path_join(rel_dir, nm), acc)
      );
    } else {
      return xrt_filter_dir_files(abs_dir, rel_dir, al_tail(entries), pfx, sfx, excl, acc);
    }
  }
}

/// List sorted repo-relative regular files under rel-dir matching optional prefix, suffix, and exclusion.
// effects: !fs-ro
[[nodiscard]] AlVal xrt_list_matching_files(auto repo_root, auto rel_dir, auto pfx, auto sfx, auto excl) {
  const auto abs_dir = sh::path_join(repo_root, rel_dir);
  if (!al_truthy(sh::dir_p(abs_dir))) {
    return nullptr;
  } else {
    return xrt_filter_dir_files(abs_dir, rel_dir, sys_readdir(abs_dir), pfx, sfx, excl, nullptr);
  }
}

/// Parse NUL-delimited /proc/self/environ into a map keeping only keys in want-set (zero forks).
// local
[[nodiscard]] std::unordered_map<std::string, std::string> xrt_parse_proc_env_loop(std::string buf, int64_t pos, int64_t n, XrtStrSet want, std::unordered_map<std::string, std::string> acc) {
  if (pos >= n) {
    return acc;
  } else {
    const auto nul = al_bytes_find_byte(buf, pos, int64_t{0});
    const auto end = al_if((nul < int64_t{0}), [&]() { return n; }, [&]() { return nul; });
    const auto eqp = al_bytes_find_byte(buf, pos, int64_t{61});
    if ((eqp > pos) && (eqp < end)) {
      const auto k = al_sub(buf, pos, eqp);
      if (al_has(want, k)) {
        return xrt_parse_proc_env_loop(
          buf,
          al_fx_add(end, int64_t{1}),
          n,
          want,
          al_put(acc, k, al_sub(buf, al_fx_add(eqp, int64_t{1}), end))
        );
      } else {
        return xrt_parse_proc_env_loop(buf, al_fx_add(end, int64_t{1}), n, want, acc);
      }
    } else {
      return xrt_parse_proc_env_loop(buf, al_fx_add(end, int64_t{1}), n, want, acc);
    }
  }
}

/// Build a membership map from a list of environment variable names.
// local
[[nodiscard]] XrtStrSet xrt_str_list_to_set(XrtStrList xs, XrtStrSet acc) {
  if (al_list_empty(xs)) {
    return acc;
  } else {
    return xrt_str_list_to_set(al_tail(xs), al_put(acc, al_head(xs), true));
  }
}

/// Read requested environment variables directly from /proc/self/environ without forking, falling back to sh/getenv-many.
// local
// effects: (!fs-ro !exec !try)
[[nodiscard]] std::unordered_map<std::string, std::string> xrt_getenv_many(XrtStrList names) {
  const auto r = al_try([=]() -> std::string {
    return al_read_file("/proc/self/environ");
  });
  if (al_is_vec(r) && al_eq(al_at_c<0>(r), al_sym("ok"))) {
    const auto buf = al_at_c<1>(r);
    return xrt_parse_proc_env_loop(
      buf,
      int64_t{0},
      al_len(buf),
      xrt_str_list_to_set(names, {}),
      {}
    );
  } else {
    return sh::getenv_many(names);
  }
}

/// Load runner environment variables without forking when procfs is available and construct the immutable config map.
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xrt_build_config(auto argv0) {
  const auto envm = xrt_getenv_many(
    XrtStrList{
      "HOME",
      "PATH",
      "ALIEN_TEST_JOBS",
      "ALIEN_DEPS_DONE",
      "CC",
      "MAKE",
      "FULL_A64_COMPILER",
      "ALIEN_REPO_ROOT",
      "ALIEN_SCRIPT_PATH",
      "OMP_NUM_THREADS",
      "OMP_THREAD_LIMIT",
    }
  );
  const auto cur = sys_getcwd();
  const auto home = al_if(al_has(envm, "HOME"), [&]() { return al_get(envm, "HOME"); }, [&]() { return ""; });
  const auto base_path = al_if(al_has(envm, "PATH"), [&]() { return al_get(envm, "PATH"); }, [&]() { return "/usr/bin:/bin"; });
  const auto aug_path = xrt_augment_path(home, base_path);
  const auto self_exe = xrt_self_exe(al_narrow<std::string>(argv0), aug_path);
  const auto env_repo = al_if(al_has(envm, "ALIEN_REPO_ROOT"), [&]() { return al_get(envm, "ALIEN_REPO_ROOT"); }, [&]() { return nullptr; });
  const auto env_script = al_if(al_has(envm, "ALIEN_SCRIPT_PATH"), [&]() { return al_get(envm, "ALIEN_SCRIPT_PATH"); }, [&]() { return nullptr; });
  const auto repo = xrt_detect_repo_root(env_repo, cur, self_exe, env_script);
  const auto script_path = s::join_nonempty(al_list(sh::path_join(repo, "build"), aug_path), ":");
  const auto cc_val = al_if(al_has(envm, "CC"), [&]() { return al_get(envm, "CC"); }, [&]() { return "cc"; });
  const auto make_val = al_if(al_has(envm, "MAKE"), [&]() { return al_get(envm, "MAKE"); }, [&]() { return "make"; });
  const auto full_a64 = [&]() -> AlVal {
    if (al_has(envm, "FULL_A64_COMPILER") &&
      (al_len(al_get(envm, "FULL_A64_COMPILER")) > int64_t{0})) {
      return al_get(envm, "FULL_A64_COMPILER");
    } else {
      return "1";
    }
  }();
  const auto deps_done = (al_has(envm, "ALIEN_DEPS_DONE") && (al_len(al_get(envm, "ALIEN_DEPS_DONE")) > int64_t{0}));
  const auto has_env_jobs = al_has(envm, "ALIEN_TEST_JOBS");
  const auto env_jobs = al_if(al_truthy(has_env_jobs), [&]() { return al_get(envm, "ALIEN_TEST_JOBS"); }, [&]() { return nullptr; });
  const auto has_omp_env = ((al_has(envm, "OMP_NUM_THREADS") && (al_len(al_get(envm, "OMP_NUM_THREADS")) > int64_t{0})) ||
    (al_has(envm, "OMP_THREAD_LIMIT") &&
      (al_len(al_get(envm, "OMP_THREAD_LIMIT")) > int64_t{0})));
  const auto need_cd = (!(al_equal(cur, repo)));
  return AlMap{
    {"repo", repo},
    {"cwd", cur},
    {"need-cd", need_cd},
    {"self-exe", self_exe},
    {"home", home},
    {"aug-path", aug_path},
    {"script-path", script_path},
    {"cc", cc_val},
    {"make", make_val},
    {"full-a64", full_a64},
    {"deps-done", deps_done},
    {"has-env-jobs", has_env_jobs},
    {"env-jobs", env_jobs},
    {"has-omp-env", has_omp_env},
  };
}

/// Declare CLI option specs parsed by cli (keeping jobs as string for strict 1..9999 validation).
[[nodiscard]] AlVal xrt_cli_specs() {
  return al_list(
    al_list(
      "jobs",
      al_sym("str"),
      "-j",
      nullptr,
      "Max parallel jobs (1..9999; default auto 1..8)"
    ),
    al_list(
      "gc-size",
      al_sym("str"),
      nullptr,
      nullptr,
      "Runtime GC nursery size in bytes (ELF _start flag)"
    ),
    al_list(
      "gc-thresh",
      al_sym("str"),
      nullptr,
      nullptr,
      "Runtime GC threshold in bytes (ELF _start flag)"
    ),
    al_list(
      "fast",
      al_sym("flag"),
      nullptr,
      nullptr,
      "Run the default AlienWeb suite (web only)"
    ),
    al_list(
      "full",
      al_sym("flag"),
      nullptr,
      nullptr,
      "Include long fuzz and DST suites (web only)"
    )
  );
}

/// Format the concise usage string plus cli option details.
[[nodiscard]] AlVal xrt_usage_text(auto prog) {
  const auto p = al_if((al_is_str(prog) && (al_len(prog) > int64_t{0})), [&]() { return prog; }, [&]() { return "alien-runner"; });
  return al_cat("usage: ", p, " [-j N|--jobs N] [deps|test|web|examples|verify|all|fuzz|summary-selftest]\n\n", cli::format_usage(
    p,
    "Native Alien test, examples, and verification runner.",
    xrt_cli_specs()
  ));
}

/// Scan past leading '0' bytes in an all-digit string, returning the index of the first non-zero digit.
[[nodiscard]] AlVal xrt_skip_zeros(auto raw, auto i, auto n) {
  if (i >= n) {
    return n;
  } else if (al_at(raw, i) == int64_t{48}) {
    return xrt_skip_zeros(raw, al_fx_add(i, int64_t{1}), n);
  } else {
    return i;
  }
}

/// Strictly validate a jobs string (digits only, 1..9999 after stripping leading zeros) without huge-int noise.
[[nodiscard]] AlVal xrt_validate_jobs(auto raw) {
  if ((!al_is_str(raw)) || (!al_truthy(s::digits_p(raw)))) {
    return cli::err(al_cat("ERROR: invalid jobs value '", al_if(al_is_str(raw), [&]() { return raw; }, [&]() { return ""; }), "' (expected positive integer >= 1)"));
  } else {
    const auto n = al_len(raw);
    const auto nz = xrt_skip_zeros(raw, int64_t{0}, n);
    const auto norm = al_sub(raw, nz, n);
    const auto nl = al_len(norm);
    if (nl > int64_t{4}) {
      return cli::err(al_cat("ERROR: invalid jobs value '", raw, "' (expected positive integer 1..9999)"));
    } else if (nl == int64_t{0}) {
      return cli::err(al_cat("ERROR: invalid jobs value '", raw, "' (expected positive integer >= 1)"));
    } else {
      const auto v = al_int(norm);
      if (v < int64_t{1}) {
        return cli::err(al_cat("ERROR: invalid jobs value '", raw, "' (expected positive integer >= 1)"));
      } else {
        return cli::ok(v);
      }
    }
  }
}

/// Strictly validate a --gc-size or --gc-thresh value (unsigned decimal integer 0..4294967296).
[[nodiscard]] AlVal xrt_validate_gc_opt(auto flag, auto raw) {
  if (al_is_null(raw)) {
    return cli::ok(nullptr);
  } else if ((!al_is_str(raw)) || (!al_truthy(s::digits_p(raw)))) {
    return cli::err(al_cat("ERROR: invalid value '", al_if(al_is_str(raw), [&]() { return raw; }, [&]() { return ""; }), "' for '", flag, "' (expected integer 0..4294967296)"));
  } else {
    const auto n = al_len(raw);
    const auto nz = xrt_skip_zeros(raw, int64_t{0}, n);
    const auto norm = al_sub(raw, nz, n);
    if (al_len(norm) == int64_t{0}) {
      return cli::ok(int64_t{0});
    } else if (al_len(norm) > int64_t{10}) {
      return cli::err(al_cat("ERROR: invalid value '", raw, "' for '", flag, "' (expected integer 0..4294967296)"));
    } else {
      const auto v = al_int(norm);
      if (v > int64_t{4294967296LL}) {
        return cli::err(al_cat("ERROR: invalid value '", raw, "' for '", flag, "' (expected integer 0..4294967296)"));
      } else {
        return cli::ok(v);
      }
    }
  }
}

/// Reject `--gc-size=...` or `--gc-thresh=...` forms before `--` because ELF `_start` only accepts space-separated values.
[[nodiscard]] AlVal xrt_check_raw_gc_eq(auto args) {
  if (al_is_null(args)) {
    return cli::ok(true);
  } else if (al_equal(al_head(args), "--")) {
    return cli::ok(true);
  } else if (al_truthy(s::starts_with(al_head(args), "--gc-size=")) ||
    al_truthy(s::starts_with(al_head(args), "--gc-thresh="))) {
    return cli::err(al_cat("ERROR: unsupported syntax '", al_head(args), "' (use space-separated --gc-size N / --gc-thresh N)"));
  } else {
    return xrt_check_raw_gc_eq(al_tail(args));
  }
}

/// Parse comma-separated strictly ascending Linux CPU range tokens (e.g. "0,2-3") into inclusive (lo . hi) pairs, or nil on invalid syntax.
// local
[[nodiscard]] std::optional<std::vector<std::pair<int64_t, int64_t>>> xrt_parse_cpu_range_list(XrtStrList parts, int64_t prev_hi, std::vector<std::pair<int64_t, int64_t>> acc) {
  if (al_list_empty(parts)) {
    if (al_list_empty(acc)) {
      return std::nullopt;
    } else {
      return al_reverse(acc);
    }
  } else {
    const auto seg = s::trim(al_head(parts));
    const auto dash = s::index_of(seg, "-");
    if (al_len(seg) == int64_t{0}) {
      return std::nullopt;
    } else if (dash < int64_t{0}) {
      if (al_truthy(s::digits_p(seg))) {
        const auto v = al_int(seg);
        if ((v >= int64_t{0}) && (v <= int64_t{65536}) && (v > prev_hi)) {
          return xrt_parse_cpu_range_list(al_tail(parts), v, al_cons(al_cons(v, v), acc));
        } else {
          return std::nullopt;
        }
      } else {
        return std::nullopt;
      }
    } else {
      const auto lo_s = al_sub(seg, int64_t{0}, dash);
      const auto hi_s = al_sub(seg, al_fx_add(dash, int64_t{1}), al_len(seg));
      if ((al_len(lo_s) > int64_t{0}) &&
        (al_len(hi_s) > int64_t{0}) &&
        al_truthy(s::digits_p(lo_s)) &&
        al_truthy(s::digits_p(hi_s))) {
        const auto lo = al_int(lo_s);
        const auto hi = al_int(hi_s);
        if ((lo >= int64_t{0}) && (hi >= lo) && (hi <= int64_t{65536}) && (lo > prev_hi)) {
          return xrt_parse_cpu_range_list(al_tail(parts), hi, al_cons(al_cons(lo, hi), acc));
        } else {
          return std::nullopt;
        }
      } else {
        return std::nullopt;
      }
    }
  }
}

/// Sum the number of CPUs covered by a list of inclusive (lo . hi) ranges.
// local
[[nodiscard]] int64_t xrt_sum_cpu_ranges(std::vector<std::pair<int64_t, int64_t>> rs, int64_t acc) {
  if (al_list_empty(rs)) {
    return acc;
  } else {
    const auto r = al_head(rs);
    return xrt_sum_cpu_ranges(
      al_tail(rs),
      al_fx_add(acc, al_fx_add(al_fx_sub(al_tail(r), al_head(r)), int64_t{1}))
    );
  }
}

/// Count CPUs in the intersection of two sorted disjoint inclusive (lo . hi) range lists in O(|a| + |b|).
// local
[[nodiscard]] int64_t xrt_intersect_cpu_ranges(std::vector<std::pair<int64_t, int64_t>> a, std::vector<std::pair<int64_t, int64_t>> b, int64_t acc) {
  if (al_list_empty(a) || al_list_empty(b)) {
    return acc;
  } else {
    const auto ra = al_head(a);
    const auto rb = al_head(b);
    const auto alo = al_head(ra);
    const auto ahi = al_tail(ra);
    const auto blo = al_head(rb);
    const auto bhi = al_tail(rb);
    const auto lo = al_if((alo > blo), [&]() { return alo; }, [&]() { return blo; });
    const auto hi = al_if((ahi < bhi), [&]() { return ahi; }, [&]() { return bhi; });
    const auto add = al_if((lo <= hi), [&]() { return al_fx_add(al_fx_sub(hi, lo), int64_t{1}); }, [&]() { return int64_t{0}; });
    if (ahi <= bhi) {
      return xrt_intersect_cpu_ranges(al_tail(a), b, al_fx_add(acc, add));
    } else {
      return xrt_intersect_cpu_ranges(a, al_tail(b), al_fx_add(acc, add));
    }
  }
}

/// Extract the trimmed Cpus_allowed_list value from /proc/self/status text, or nil.
// local
[[nodiscard]] std::optional<std::string> xrt_extract_cpus_allowed(std::string txt) {
  const auto key = "\nCpus_allowed_list:";
  const auto klen = al_len(key);
  const auto p0 = [&]() -> AlVal {
    if (al_truthy(s::starts_with(txt, "Cpus_allowed_list:"))) {
      return int64_t{18};
    } else {
      const auto hit = al_string_find(txt, key, int64_t{0});
      if (hit < int64_t{0}) {
        return int64_t{-1};
      } else {
        return al_fx_add(hit, klen);
      }
    }
  }();
  if (p0 < int64_t{0}) {
    return std::nullopt;
  } else {
    const auto nl = al_bytes_find_byte(txt, p0, int64_t{10});
    const auto end = al_if((nl < int64_t{0}), [&]() { return al_len(txt); }, [&]() { return nl; });
    const auto val = s::trim(al_sub(txt, p0, end));
    if (al_len(val) > int64_t{0}) {
      return val;
    } else {
      return std::nullopt;
    }
  }
}

/// Count effective affinity-allowed online CPUs via /proc/self/status Cpus_allowed_list intersected with sysfs online, or -1 if unavailable.
// local
// effects: (!fs-ro !try)
[[nodiscard]] int64_t xrt_detect_affinity_cpus() {
  const auto rs = al_try([=]() -> std::string {
    return al_read_file("/proc/self/status");
  });
  if (!(al_is_vec(rs) && al_eq(al_at_c<0>(rs), al_sym("ok")))) {
    return int64_t{-1};
  } else {
    const auto allowed_s = xrt_extract_cpus_allowed(al_at_c<1>(rs));
    if (al_is_null(allowed_s)) {
      return int64_t{-1};
    } else {
      const auto allowed = xrt_parse_cpu_range_list(s::split_char(allowed_s, ","), int64_t{-1}, {});
      if (al_list_empty(allowed)) {
        return int64_t{-1};
      } else {
        const auto ro = al_try([=]() -> std::string {
          return al_read_file("/sys/devices/system/cpu/online");
        });
        const auto online = [&]() -> AlVal {
          if (al_is_vec(ro) && al_eq(al_at_c<0>(ro), al_sym("ok"))) {
            const auto ot = s::trim(al_at_c<1>(ro));
            if (al_len(ot) > int64_t{0}) {
              return xrt_parse_cpu_range_list(s::split_char(ot, ","), int64_t{-1}, {});
            } else {
              return nullptr;
            }
          } else {
            return nullptr;
          }
        }();
        if (!al_is_null(online)) {
          return xrt_intersect_cpu_ranges((*allowed), online, int64_t{0});
        } else {
          return xrt_sum_cpu_ranges((*allowed), int64_t{0});
        }
      }
    }
  }
}

/// Auto-detect default parallel job count honoring process CPU affinity (taskset/cpuset) and OMP_* env vars, clamped to 1..8.
// local
// effects: (!fs-ro !exec !try)
[[nodiscard]] int64_t xrt_detect_jobs_with(bool has_omp_env) {
  const auto fast_n = al_if(has_omp_env, [&]() { return int64_t{-1}; }, [&]() { return xrt_detect_affinity_cpus(); });
  const auto n = al_if((fast_n > int64_t{0}), [&]() { return fast_n; }, [&]() { return sh::nproc(); });
  if (n < int64_t{1}) {
    return int64_t{4};
  } else if (n > int64_t{8}) {
    return int64_t{8};
  } else {
    return n;
  }
}

/// Auto-detect default parallel job count honoring process CPU affinity (falling back to sh/nproc), clamped to 1..8.
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xrt_detect_jobs() {
  return xrt_detect_jobs_with(false);
}

/// Clamp a parallel worker count to the 1..16 range accepted by Alien tool --jobs flags.
[[nodiscard]] AlVal xrt_cap16(auto n) {
  if (n > int64_t{16}) {
    return int64_t{16};
  } else if (n < int64_t{1}) {
    return int64_t{1};
  } else {
    return n;
  }
}

/// Clamp a parallel worker count to the 1..64 range accepted by alien-test --jobs.
[[nodiscard]] AlVal xrt_cap64(auto n) {
  if (n > int64_t{64}) {
    return int64_t{64};
  } else if (n < int64_t{1}) {
    return int64_t{1};
  } else {
    return n;
  }
}

/// Recognize a supported subcommand before probing the toolchain.
[[nodiscard]] AlVal xrt_valid_cmd_p(auto cmd) {
  return (al_equal(cmd, "deps") ||
    al_equal(cmd, "test") ||
    al_equal(cmd, "web") ||
    al_equal(cmd, "examples") ||
    al_equal(cmd, "verify") ||
    al_equal(cmd, "all") ||
    al_equal(cmd, "fuzz") ||
    al_equal(cmd, "summary-selftest"));
}

/// System-path optional tools probed strictly via sh/sys-which.
[[nodiscard]] AlVal xrt_sys_tools() {
  return al_list("as", "ld", "objdump", "ldd", "python3", "node", "gcc");
}

/// PATH/user-dir optional tools probed via sh/which (with specialized probes for lean and qemu-aarch64).
[[nodiscard]] AlVal xrt_path_tools() {
  return al_list(
    "rustc",
    "cargo",
    "lean",
    "make",
    "timeout",
    "qemu-aarch64",
    "go",
    "erlc",
    "erl"
  );
}

/// Required native binaries under build/ that must exist and be executable for any gate to run.
[[nodiscard]] AlVal xrt_required_bins() {
  return al_list(
    "alien-compiler",
    "alien",
    "alien-link",
    "alien-eval",
    "alien-air-eval",
    "alien-opt",
    "alien-test",
    "alien-lean",
    "alien-verify",
    "alien-render",
    "alien-fuzz",
    "alien-ir-verify",
    "alien-fmt",
    "alien-run",
    "alien-runner"
  );
}

/// Probe an optional tool along aug-path in PATH order (checking qemu-aarch64-static fallback for qemu-aarch64).
// effects: !fs-ro
[[nodiscard]] std::optional<std::string> xrt_probe_path_tool(std::string name, std::string aug_path) {
  const auto hit = xrt_which_in_path(name, aug_path);
  if (!al_is_null(hit)) {
    return al_narrow<std::optional<std::string>>(hit);
  } else if (al_equal(name, "qemu-aarch64")) {
    return xrt_which_in_path("qemu-aarch64-static", aug_path);
  } else {
    return std::nullopt;
  }
}

/// Probe and print status lines for system-path optional host tools.
// effects: (!io !fs-ro !exec)
[[nodiscard]] AlVal xrt_deps_sys_loop(auto tools) {
  if (al_is_null(tools)) {
    return nullptr;
  } else {
    const auto tname = al_head(tools);
    const auto hit = sh::sys_which(tname);
    if (al_is_str(hit)) {
      (void)(al_print(al_cat("  found    ", tname, ": ", hit)));
    } else {
      (void)(al_print(al_cat("  MISSING  ", tname, " (dependent checks will [SKIP]; checked /usr/bin, /bin, /usr/local/bin, ~/.local/bin)")));
    }
    return xrt_deps_sys_loop(al_tail(tools));
  }
}

/// Probe and print status lines for PATH/user-dir optional host tools in PATH precedence order.
// effects: (!io !fs-ro)
[[nodiscard]] AlVal xrt_deps_path_loop(auto tools, auto aug_path) {
  if (al_is_null(tools)) {
    return nullptr;
  } else {
    const auto tname = al_head(tools);
    const auto hit = xrt_probe_path_tool(tname, al_narrow<std::string>(aug_path));
    if (al_is_str(hit)) {
      (void)(al_print(al_cat("  found    ", tname, ": ", hit)));
    } else {
      (void)(al_print(al_cat("  MISSING  ", tname, " (dependent checks will [SKIP])")));
    }
    return xrt_deps_path_loop(al_tail(tools), aug_path);
  }
}

/// Check that every required build/<bin> artifact exists and is executable, returning missing names.
// effects: (!io !fs-ro)
[[nodiscard]] AlVal xrt_deps_bins_loop(auto repo_root, auto bins, auto missing_rev) {
  if (al_is_null(bins)) {
    return al_reverse(missing_rev);
  } else {
    const auto b = al_head(bins);
    const auto p = sh::path_join(repo_root, al_cat("build/", b));
    if (al_truthy(sh::file_p(p)) && al_truthy(sh::exec_p(p))) {
      return xrt_deps_bins_loop(repo_root, al_tail(bins), missing_rev);
    } else {
      (void)(al_print(al_cat("  MISSING  build/", b, " (REQUIRED: build it first, see Makefile)")));
      return xrt_deps_bins_loop(repo_root, al_tail(bins), al_cons(b, missing_rev));
    }
  }
}

/// Run the full dependency preflight; fail closed (exit 1) if any required build/ binary is missing.
// effects: (!io !fs-ro !exec)
[[nodiscard]] AlVal xrt_run_deps(auto repo_root, auto aug_path) {
  (void)(al_print("--- dependency preflight (kernel-only core; everything below is OPTIONAL) ---"));
  (void)(xrt_deps_sys_loop(xrt_sys_tools()));
  (void)(xrt_deps_path_loop(xrt_path_tools(), aug_path));
  const auto missing = xrt_deps_bins_loop(repo_root, xrt_required_bins(), nullptr);
  (void)(al_print("--- end preflight ---"));
  if (al_is_null(missing)) {
    return int64_t{0};
  } else {
    (void)(al_print_err(al_cat("FATAL: required build artifacts missing: ", al_string_join(missing, " "), " (not optional tools; nothing was verified)")));
    return int64_t{1};
  }
}

/// Construct a fresh immutable runner state #(fails-rev skipped-rev skiplines-rev capture-p captured-rev).
[[nodiscard]] XrtState xrt_new_state(bool capture_p) {
  return std::make_tuple({}, {}, {}, capture_p, {});
}

/// Emit one line either directly to stdout (normal mode) or into the state capture buffer (selftest mode).
// effects: !io
[[nodiscard]] XrtState xrt_emit_line(XrtState st, std::string line) {
  if (al_truthy(al_at_c<3>(st))) {
    return std::make_tuple(
      al_at_c<0>(st),
      al_at_c<1>(st),
      al_at_c<2>(st),
      true,
      al_cons(line, al_at_c<4>(st))
    );
  } else {
    (void)(al_print(line));
    return st;
  }
}

/// Emit captured multi-line step output directly to stdout or append its lines to the state capture buffer.
[[nodiscard]] XrtStrList xrt_emit_output_lines(XrtStrList lines, XrtStrList cap_rev) {
  if (al_list_empty(lines)) {
    return cap_rev;
  } else {
    return xrt_emit_output_lines(al_tail(lines), al_cons(al_head(lines), cap_rev));
  }
}

/// Emit a step's combined output string to stdout or into the selftest capture buffer without extra blank lines.
// effects: !io
[[nodiscard]] XrtState xrt_emit_output(XrtState st, std::string text) {
  if (al_len(text) == int64_t{0}) {
    return st;
  } else if (al_truthy(al_at_c<3>(st))) {
    return std::make_tuple(
      al_at_c<0>(st),
      al_at_c<1>(st),
      al_at_c<2>(st),
      true,
      xrt_emit_output_lines(s::split_lines(text), al_at_c<4>(st))
    );
  } else {
    (void)(xrt_write_stdout(text));
    return st;
  }
}

/// Return the full newline-joined text captured in a selftest state.
[[nodiscard]] std::string xrt_captured_text(XrtState st) {
  return al_string_join(al_reverse(al_at_c<4>(st)), "\n");
}

/// Prepend formatted "  (<label>) <skip-line>" entries onto skiplines-rev in submission order.
[[nodiscard]] XrtStrList xrt_append_skiplines(std::string label, XrtStrList skips, XrtStrList skiplines_rev) {
  if (al_list_empty(skips)) {
    return skiplines_rev;
  } else {
    return xrt_append_skiplines(
      label,
      al_tail(skips),
      al_cons(al_cat("  (", label, ") ", al_head(skips)), skiplines_rev)
    );
  }
}

/// Test whether path is a symbolic link without following it via sys-lstat (zero forks).
// effects: !fs-ro
[[nodiscard]] bool xrt_symlink_p(auto path) {
  if ((!al_is_str(path)) || (al_len(path) == int64_t{0})) {
    return false;
  } else {
    const auto st = sys_lstat(path);
    return ((!al_is_null(st)) && ((al_nth(int64_t{2}, st) & int64_t{61440}) == int64_t{40960}));
  }
}

/// Save step output and exit code sidecar (<path> and <path>.rc) safely, refusing symlinks and catching I/O errors.
// effects: (!io !fs !try)
[[nodiscard]] AlVal xrt_save_log(std::string log_save, std::string text, int64_t rc) {
  if (al_len(log_save) > int64_t{0}) {
    const auto rc_path = al_cat(log_save, ".rc");
    if (xrt_symlink_p(log_save) || xrt_symlink_p(rc_path)) {
      (void)(al_print_err(al_cat("WARNING: refusing to write log through symlink: ", log_save)));
      return nullptr;
    } else {
      const auto tr = al_try([=]() -> bool {
        (void)(al_write_file(log_save, text));
        (void)(al_write_file(rc_path, al_cat(al_str(rc), "\n")));
        return true;
      });
      if (al_eq(al_at_c<0>(tr), al_sym("ok"))) {
        return nullptr;
      } else {
        (void)(al_print_err(al_cat("WARNING: failed to save log ", log_save, ": ", al_str(al_at_c<1>(tr)))));
        return nullptr;
      }
    }
  } else {
    return nullptr;
  }
}

/// Emit a step's header, output, and [PASS]/[PASS-WITH-SKIPS]/[FAIL] verdict, updating runner state.
// effects: (!io !fs !try)
[[nodiscard]] XrtState xrt_record_step(XrtState st, std::string label, std::string combined, int64_t rc, std::string dur_str, std::string log_save) {
  [[maybe_unused]] const auto _sv = xrt_save_log(log_save, combined, rc);
  const auto st1 = xrt_emit_line(st, al_cat(">>> ", label));
  const auto st2 = xrt_emit_output(st1, combined);
  const auto skips = [&]() -> AlVal {
    if ((al_string_find(combined, "[SKIP]", int64_t{0}) >= int64_t{0}) ||
      (al_string_find(combined, "elf_vs_gas=SKIPPED(", int64_t{0}) >= int64_t{0})) {
      return tk::skip_scan(combined);
    } else {
      return nullptr;
    }
  }();
  const auto nsk = al_len(skips);
  const auto dur_sfx = al_if((al_len(dur_str) > int64_t{0}), [&]() { return al_cat(" (", dur_str, ")"); }, [&]() { return ""; });
  if (!(rc == int64_t{0})) {
    const auto st3 = xrt_emit_line(st2, al_cat("[FAIL] ", label, " (rc=", al_str(rc), ")"));
    return std::make_tuple(
      al_cons(label, al_at_c<0>(st3)),
      al_at_c<1>(st3),
      al_at_c<2>(st3),
      al_truthy(al_at_c<3>(st3)),
      al_at_c<4>(st3)
    );
  } else if (nsk > int64_t{0}) {
    const auto tools = tk::skip_tools(skips);
    const auto tools_disp = al_if((al_len(tools) > int64_t{0}), [&]() { return tools; }, [&]() { return "see [SKIP] lines"; });
    const auto tools_sum = al_if((al_len(tools) > int64_t{0}), [&]() { return tools; }, [&]() { return "unspecified"; });
    const auto verdict = al_cat("[PASS-WITH-SKIPS] ", label, " (", al_str(nsk), " skipped: ", tools_disp, "; skipped checks are NOT verified)", dur_sfx);
    const auto step_rec = al_cat("  ", label, ": ", al_str(nsk), " skipped (", tools_sum, ")");
    const auto st3 = xrt_emit_line(st2, verdict);
    return std::make_tuple(
      al_at_c<0>(st3),
      al_cons(step_rec, al_at_c<1>(st3)),
      xrt_append_skiplines(label, skips, al_at_c<2>(st3)),
      al_truthy(al_at_c<3>(st3)),
      al_at_c<4>(st3)
    );
  } else {
    return xrt_emit_line(st2, al_cat("[PASS] ", label, dur_sfx));
  }
}

/// Emit every string in xs sequentially through xrt-emit-line.
// effects: !io
[[nodiscard]] XrtState xrt_emit_list(XrtState st, XrtStrList xs) {
  if (al_list_empty(xs)) {
    return st;
  } else {
    return xrt_emit_list(xrt_emit_line(st, al_head(xs)), al_tail(xs));
  }
}

/// Emit failure labels prefixed with two spaces through xrt-emit-line.
// effects: !io
[[nodiscard]] XrtState xrt_emit_fails(XrtState st, XrtStrList xs) {
  if (al_list_empty(xs)) {
    return st;
  } else {
    return xrt_emit_fails(xrt_emit_line(st, al_cat("  ", al_head(xs))), al_tail(xs));
  }
}

/// Print the honest final runner summary and return (cons rc final-state); skips never yield plain all-passed.
// effects: !io
[[nodiscard]] std::pair<int64_t, XrtState> xrt_summary(XrtState st) {
  const auto fails = al_reverse(al_at_c<0>(st));
  const auto skipped = al_reverse(al_at_c<1>(st));
  const auto skiplines = al_reverse(al_at_c<2>(st));
  const auto nsteps = al_len(skipped);
  const auto nskips = al_len(skiplines);
  const auto st1 = xrt_emit_line(st, "=== alien-runner summary ===");
  const auto st2 = [&]() -> AlVal {
    if (nsteps > int64_t{0}) {
      const auto sa = xrt_emit_line(
        st1,
        al_cat("SKIPPED: ", al_str(nskips), " skipped check(s) in ", al_str(nsteps), " step(s) (optional tools missing; NOT verified):")
      );
      const auto sb = xrt_emit_list(sa, skipped);
      return xrt_emit_list(sb, skiplines);
    } else {
      return st1;
    }
  }();
  if (!al_is_null(fails)) {
    const auto st3 = xrt_emit_line(st2, "FAILED steps:");
    const auto st4 = xrt_emit_fails(st3, fails);
    return std::pair<int64_t, XrtState>{int64_t{1}, st4};
  } else if (nsteps > int64_t{0}) {
    const auto st3 = xrt_emit_line(
      st2,
      al_cat("PASSED-WITH-SKIPS: all executed steps passed, but ", al_str(nskips), " check(s) were skipped (see SKIPPED list above); this is NOT a full pass")
    );
    return std::pair<int64_t, XrtState>{int64_t{0}, st3};
  } else {
    const auto st3 = xrt_emit_line(st2, "all steps passed (0 checks skipped)");
    return std::pair<int64_t, XrtState>{int64_t{0}, st3};
  }
}

/// Whitelist of intentionally allowed duplicate top-level definitions (currently empty).
[[nodiscard]] AlVal xrt_dup_defs_allow() {
  return nullptr;
}

/// Test whether byte c is ASCII horizontal/vertical whitespace (space, tab, VT, FF, CR).
[[nodiscard]] AlVal xrt_hws_byte_p(auto c) {
  return ((c == int64_t{32}) ||
    (c == int64_t{9}) ||
    (c == int64_t{11}) ||
    (c == int64_t{12}) ||
    (c == int64_t{13}));
}

/// Test whether byte c belongs to [a-z0-9-] for matching def-* definition form keywords.
[[nodiscard]] AlVal xrt_def_dash_byte_p(auto c) {
  return (((c >= int64_t{97}) && (c <= int64_t{122})) ||
    ((c >= int64_t{48}) && (c <= int64_t{57})) ||
    (c == int64_t{45}));
}

/// Verify every byte in kw[i..n) is in [a-z0-9-].
[[nodiscard]] AlVal xrt_all_def_dash_p(auto kw, auto i, auto n) {
  if (i >= n) {
    return true;
  } else if (al_truthy(xrt_def_dash_byte_p(al_at(kw, i)))) {
    return xrt_all_def_dash_p(kw, al_fx_add(i, int64_t{1}), n);
  } else {
    return nullptr;
  }
}

/// Test whether a column-0 form head matches def|defun|defun-local|defmacro|defvar|defconst|defstruct|defn|def-[a-z0-9-]*.
[[nodiscard]] AlVal xrt_def_keyword_p(auto kw) {
  return al_or(
    al_equal(kw, "def"),
    [&]() -> AlVal {
      return al_or(
        al_equal(kw, "defun"),
        [&]() -> AlVal {
          return al_or(
            al_equal(kw, "defun-local"),
            [&]() -> AlVal {
              return al_or(
                al_equal(kw, "defmacro"),
                [&]() -> AlVal {
                  return al_or(
                    al_equal(kw, "defvar"),
                    [&]() -> AlVal {
                      return al_or(
                        al_equal(kw, "defconst"),
                        [&]() -> AlVal {
                          return al_or(
                            al_equal(kw, "defstruct"),
                            [&]() -> AlVal {
                              return al_or(
                                al_equal(kw, "defn"),
                                [&]() -> AlVal {
                                  return al_and(
                                    (al_len(kw) >= int64_t{4}),
                                    [&]() -> AlVal {
                                      return al_and(
                                        s::starts_with(kw, "def-"),
                                        [&]() -> AlVal {
                                          return xrt_all_def_dash_p(kw, int64_t{4}, al_len(kw));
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

/// Test whether byte c terminates the defined name token in dup_defs_check (whitespace or []()).
[[nodiscard]] AlVal xrt_name_delim_p(auto c) {
  return al_or(
    xrt_hws_byte_p(c),
    [&]() -> AlVal {
      return ((c == int64_t{10}) ||
        (c == int64_t{40}) ||
        (c == int64_t{41}) ||
        (c == int64_t{91}) ||
        (c == int64_t{93}));
    }
  );
}

/// Scan forward over non-whitespace bytes to find the end of a column-0 form keyword.
[[nodiscard]] AlVal xrt_scan_kw_end(auto ln, auto i, auto n) {
  if ((i < n) &&
    (!(al_truthy(xrt_hws_byte_p(al_at(ln, i))))) &&
    (!(al_at(ln, i) == int64_t{40})) &&
    (!(al_at(ln, i) == int64_t{41})) &&
    (!(al_at(ln, i) == int64_t{91})) &&
    (!(al_at(ln, i) == int64_t{93}))) {
    return xrt_scan_kw_end(ln, al_fx_add(i, int64_t{1}), n);
  } else {
    return i;
  }
}

/// Scan forward past horizontal whitespace bytes.
[[nodiscard]] AlVal xrt_skip_hws(auto ln, auto i, auto n) {
  if ((i < n) && al_truthy(xrt_hws_byte_p(al_at(ln, i)))) {
    return xrt_skip_hws(ln, al_fx_add(i, int64_t{1}), n);
  } else {
    return i;
  }
}

/// Scan forward over name token bytes (anything except whitespace, '[', ']', '(', ')').
[[nodiscard]] AlVal xrt_scan_name_end(auto ln, auto i, auto n) {
  if ((i < n) && (!(al_truthy(xrt_name_delim_p(al_at(ln, i)))))) {
    return xrt_scan_name_end(ln, al_fx_add(i, int64_t{1}), n);
  } else {
    return i;
  }
}

/// Extract the top-level defined symbol name from a column-0 source line (plain or generic header), or return nil if not a definition.
[[nodiscard]] std::optional<std::string> xrt_extract_def_name(std::string ln) {
  const auto n = al_len(ln);
  if ((n < int64_t{5}) || (!(al_at_c<0>(ln) == int64_t{40}))) {
    return std::nullopt;
  } else {
    const auto kw_end = xrt_scan_kw_end(ln, int64_t{1}, n);
    const auto kw = al_sub(ln, int64_t{1}, kw_end);
    if ((!al_truthy(xrt_def_keyword_p(kw))) ||
      (kw_end >= n) ||
      (!(al_truthy(xrt_hws_byte_p(al_at(ln, kw_end)))))) {
      return std::nullopt;
    } else {
      const auto nm0 = xrt_skip_hws(ln, kw_end, n);
      const auto nm_start = al_if(((nm0 < n) && (al_at(ln, nm0) == int64_t{40})), [&]() { return xrt_skip_hws(ln, al_fx_add(nm0, int64_t{1}), n); }, [&]() { return nm0; });
      const auto nm_end = xrt_scan_name_end(ln, nm_start, n);
      if (nm_end > nm_start) {
        return al_sub(ln, nm_start, nm_end);
      } else {
        return std::nullopt;
      }
    }
  }
}

/// Test whether byte c ends a bare atom for the builtin reader (xa-std-is-delim: tab, LF, CR, space, `"`, `'`, `(`,
/// `)`, `,`, `;`, backtick), so the duplicate-definition scanner opens literals exactly where parse-lisp does.
[[nodiscard]] bool xrt_reader_delim_p(int64_t c) {
  return ((c == int64_t{9}) ||
    (c == int64_t{10}) ||
    (c == int64_t{13}) ||
    (c == int64_t{32}) ||
    (c == int64_t{34}) ||
    (c == int64_t{39}) ||
    (c == int64_t{40}) ||
    (c == int64_t{41}) ||
    (c == int64_t{44}) ||
    (c == int64_t{59}) ||
    (c == int64_t{96}));
}

/// Test whether ln[i] exists and is byte b.
[[nodiscard]] bool xrt_byte_at_p(std::string ln, int64_t i, int64_t n, int64_t b) {
  return ((i < n) && (al_at(ln, i) == b));
}

/// Advance the reader's lexical state over ln[i..n): 0 = code, 34 = inside a "string", 124 = inside a |symbol| (both
/// span lines; a backslash escapes one byte). `at-tok` marks a token start, the only place `|` opens a symbol.
[[nodiscard]] int64_t xrt_lex_line_state(std::string ln, int64_t i, int64_t n, int64_t st, bool at_tok) {
  if (i >= n) {
    return st;
  } else {
    const auto c = al_at(ln, i);
    if (!(st == int64_t{0})) {
      if (c == int64_t{92}) {
        return xrt_lex_line_state(ln, al_fx_add(i, int64_t{2}), n, st, false);
      } else if (c == st) {
        return xrt_lex_line_state(ln, al_fx_add(i, int64_t{1}), n, int64_t{0}, true);
      } else {
        return xrt_lex_line_state(ln, al_fx_add(i, int64_t{1}), n, st, false);
      }
    } else if (!at_tok) {
      if (xrt_reader_delim_p(c)) {
        return xrt_lex_line_state(ln, i, n, int64_t{0}, true);
      } else {
        return xrt_lex_line_state(ln, al_fx_add(i, int64_t{1}), n, int64_t{0}, false);
      }
    } else if (c == int64_t{59}) {
      return int64_t{0};
    } else if ((c == int64_t{34}) || (c == int64_t{124})) {
      return xrt_lex_line_state(ln, al_fx_add(i, int64_t{1}), n, c, false);
    } else if (((c == int64_t{44}) && xrt_byte_at_p(ln, al_fx_add(i, int64_t{1}), n, int64_t{64})) ||
      ((c == int64_t{35}) && xrt_byte_at_p(ln, al_fx_add(i, int64_t{1}), n, int64_t{40}))) {
      return xrt_lex_line_state(ln, al_fx_add(i, int64_t{2}), n, int64_t{0}, true);
    } else if (xrt_reader_delim_p(c)) {
      return xrt_lex_line_state(ln, al_fx_add(i, int64_t{1}), n, int64_t{0}, true);
    } else {
      return xrt_lex_line_state(ln, al_fx_add(i, int64_t{1}), n, int64_t{0}, false);
    }
  }
}

/// Return the lexical state after one whole line, skipping the byte walk when no byte can change it.
[[nodiscard]] int64_t xrt_line_end_state(std::string ln, int64_t st) {
  if (st == int64_t{0}) {
    if ((al_bytes_find_byte(ln, int64_t{0}, int64_t{34}) < int64_t{0}) &&
      (al_bytes_find_byte(ln, int64_t{0}, int64_t{124}) < int64_t{0})) {
      return int64_t{0};
    } else {
      return xrt_lex_line_state(ln, int64_t{0}, al_len(ln), int64_t{0}, true);
    }
  } else if ((al_bytes_find_byte(ln, int64_t{0}, st) < int64_t{0}) &&
    (al_bytes_find_byte(ln, int64_t{0}, int64_t{92}) < int64_t{0})) {
    return st;
  } else {
    return xrt_lex_line_state(ln, int64_t{0}, al_len(ln), st, false);
  }
}

/// Collect column-0 definition names from lines that start outside every multi-line string or |symbol| literal
/// (embedded source payloads hold column-0 `(defun ...` text), returning (values names state-at-EOF).
[[nodiscard]] std::tuple<XrtStrList, int64_t> xrt_collect_def_names_lines(XrtStrList lines, int64_t st, XrtStrList acc) {
  if (al_list_empty(lines)) {
    return std::make_tuple(acc, st);
  } else {
    const auto ln = al_head(lines);
    const auto nm = al_if((st == int64_t{0}), [&]() { return xrt_extract_def_name(ln); }, [&]() { return nullptr; });
    return xrt_collect_def_names_lines(
      al_tail(lines),
      xrt_line_end_state(ln, st),
      al_if(al_is_null(nm), [&]() { return acc; }, [&]() { return al_cons(nm, acc); })
    );
  }
}

/// Drop a line-0 `#!` shebang, which the builtin reader skips as a comment.
[[nodiscard]] XrtStrList xrt_drop_shebang(XrtStrList lines) {
  if ((!al_list_empty(lines)) && al_truthy(s::starts_with(al_head(lines), "#!"))) {
    return al_tail(lines);
  } else {
    return lines;
  }
}

/// Collect column-0 definition names across repo-relative files via pure read-file, returning (values names bad)
/// where bad lists the files that end inside a string or |symbol| literal (their line states cannot be trusted).
// effects: !fs-ro
[[nodiscard]] std::tuple<XrtStrList, XrtStrList> xrt_collect_def_names_files(std::string root_dir, XrtStrList rel_files, XrtStrList acc, XrtStrList bad) {
  if (al_list_empty(rel_files)) {
    return std::make_tuple(acc, bad);
  } else {
    const auto rel = al_head(rel_files);
    const auto full = sh::path_join(root_dir, rel);
    const auto src = al_if(al_truthy(sh::file_p(full)), [&]() { return al_read_file(full); }, [&]() { return ""; });
    const auto [acc2, st] = xrt_collect_def_names_lines(xrt_drop_shebang(s::split_lines(src)), int64_t{0}, acc);
    return xrt_collect_def_names_files(
      root_dir,
      al_tail(rel_files),
      acc2,
      al_if((st == int64_t{0}), [&]() { return bad; }, [&]() { return al_cons(rel, bad); })
    );
  }
}

/// Format the failure for files whose source ends inside a string or |symbol| literal.
[[nodiscard]] std::string xrt_unterminated_msg(XrtStrList files) {
  return al_cat("unterminated string or |symbol| literal (duplicate-definition scan cannot trust its line state) in:\n", al_string_join(al_reverse(files), "\n"), "\n");
}

/// Scan a sorted list of strings and return sorted unique names that appear at least twice (excluding whitelist).
[[nodiscard]] XrtStrList xrt_find_sorted_dups(XrtStrList xs, std::optional<std::string> prev, bool prev_dup, XrtStrList allow, XrtStrList acc) {
  if (al_list_empty(xs)) {
    return al_reverse(acc);
  } else {
    const auto cur = al_head(xs);
    if ((!al_is_null(prev)) && al_equal(cur, prev)) {
      if (prev_dup || (!(al_is_null(al_member(cur, allow))))) {
        return xrt_find_sorted_dups(al_tail(xs), cur, true, allow, acc);
      } else {
        return xrt_find_sorted_dups(al_tail(xs), cur, true, allow, al_cons(cur, acc));
      }
    } else {
      return xrt_find_sorted_dups(al_tail(xs), cur, false, allow, acc);
    }
  }
}

/// Compute sorted unique duplicate definition names from an unsorted list of extracted names.
[[nodiscard]] XrtStrList xrt_dup_names_only(XrtStrList names) {
  return xrt_find_sorted_dups(
    s::sort_strings(names),
    std::nullopt,
    false,
    xrt_dup_defs_allow(),
    {}
  );
}

/// Check each tools/*.aln file individually for duplicate top-level definitions and unterminated literals.
// effects: !fs-ro
[[nodiscard]] std::tuple<bool, XrtStrList> xrt_dup_defs_tools_loop(std::string root_dir, XrtStrList files, XrtStrList out_rev, bool fail_p) {
  if (al_list_empty(files)) {
    return std::make_tuple(fail_p, out_rev);
  } else {
    const auto rel = al_head(files);
    const auto [names, bad] = xrt_collect_def_names_files(root_dir, XrtStrList{rel}, {}, {});
    const auto dups = xrt_dup_names_only(names);
    const auto out1 = al_if(al_is_null(bad), [&]() { return out_rev; }, [&]() { return al_cons(xrt_unterminated_msg(bad), out_rev); });
    const auto out2 = al_if(al_list_empty(dups), [&]() { return out1; }, [&]() { return al_cons(al_cat("duplicate top-level definition in ", rel, ":\n", al_string_join(dups, "\n"), "\n"), out1); });
    return xrt_dup_defs_tools_loop(
      root_dir,
      al_tail(files),
      out2,
      (fail_p || (!al_is_null(bad)) || (!al_list_empty(dups)))
    );
  }
}

/// Check tools/*.aln (per file) and src/xa_*.aln (across modules, excluding xa_compiler_all.aln) for duplicate defs.
// effects: !fs-ro
[[nodiscard]] XrtCmdRes xrt_dup_defs_check(std::string root_dir) {
  const auto tool_files = xrt_list_matching_files(root_dir, "tools", "", ".aln", nullptr);
  const auto src_files = xrt_list_matching_files(root_dir, "src", "xa_", ".aln", "xa_compiler_all.aln");
  const auto [fail1, out1] = xrt_dup_defs_tools_loop(root_dir, tool_files, {}, false);
  const auto [src_names, src_bad] = xrt_collect_def_names_files(root_dir, src_files, {}, {});
  const auto src_dups = xrt_dup_names_only(src_names);
  const auto out1b = al_if(al_is_null(src_bad), [&]() { return out1; }, [&]() { return al_cons(xrt_unterminated_msg(src_bad), out1); });
  const auto fail2 = al_or(
    fail1,
    [&]() -> AlVal {
      return ((!al_is_null(src_bad)) || (!al_list_empty(src_dups)));
    }
  );
  const auto out2 = al_if(al_list_empty(src_dups), [&]() { return out1b; }, [&]() { return al_cons(al_cat("duplicate top-level definition across src/xa_*.aln:\n", al_string_join(src_dups, "\n"), "\n"), out1b); });
  return std::make_tuple(
    (al_truthy(fail2) ? int64_t{1} : int64_t{0}),
    al_bytes_concat(al_reverse(out2)),
    ""
  );
}

/// Scan one line of tools/bootstrap/stage0_vm.c for every `reg_builtin(vm, "<nonempty>"` registration.
[[nodiscard]] AlVal xrt_scan_vm_builtins_line(auto ln, auto pos, auto n, auto have) {
  const auto hit = al_string_find(ln, "reg_builtin(vm,", pos);
  if (hit < int64_t{0}) {
    return have;
  } else {
    const auto p1 = xrt_skip_hws(ln, al_fx_add(hit, int64_t{15}), n);
    if ((p1 < n) && (al_at(ln, p1) == int64_t{34})) {
      const auto q2 = al_bytes_find_byte(ln, al_fx_add(p1, int64_t{1}), int64_t{34});
      if (q2 < int64_t{0}) {
        return have;
      } else if (q2 > al_fx_add(p1, int64_t{1})) {
        const auto nm = al_sub(ln, al_fx_add(p1, int64_t{1}), q2);
        return xrt_scan_vm_builtins_line(ln, al_fx_add(q2, int64_t{1}), n, al_put(have, nm, true));
      } else {
        return xrt_scan_vm_builtins_line(ln, al_fx_add(q2, int64_t{1}), n, have);
      }
    } else {
      return xrt_scan_vm_builtins_line(ln, al_fx_add(hit, int64_t{15}), n, have);
    }
  }
}

/// Scan tools/bootstrap/stage0_vm.c line-by-line for every `reg_builtin(vm, "<name>"` registration and return a HAMT set.
[[nodiscard]] AlVal xrt_scan_vm_builtins_lines(auto lines, auto have) {
  if (al_is_null(lines)) {
    return have;
  } else {
    const auto ln = al_head(lines);
    return xrt_scan_vm_builtins_lines(
      al_tail(lines),
      xrt_scan_vm_builtins_line(ln, int64_t{0}, al_len(ln), have)
    );
  }
}

/// Find the byte offset of the first unquoted ';' comment character on a Lisp line, or n if absent.
[[nodiscard]] AlVal xrt_lisp_comment_cut(auto ln, auto i, auto n, auto in_str, auto esc) {
  if (i >= n) {
    return n;
  } else {
    const auto c = al_at(ln, i);
    if (al_truthy(in_str)) {
      if (al_truthy(esc)) {
        return xrt_lisp_comment_cut(ln, al_fx_add(i, int64_t{1}), n, true, nullptr);
      } else if (c == int64_t{92}) {
        return xrt_lisp_comment_cut(ln, al_fx_add(i, int64_t{1}), n, true, true);
      } else if (c == int64_t{34}) {
        return xrt_lisp_comment_cut(ln, al_fx_add(i, int64_t{1}), n, nullptr, nullptr);
      } else {
        return xrt_lisp_comment_cut(ln, al_fx_add(i, int64_t{1}), n, true, nullptr);
      }
    } else if (c == int64_t{34}) {
      return xrt_lisp_comment_cut(ln, al_fx_add(i, int64_t{1}), n, true, nullptr);
    } else if (c == int64_t{59}) {
      return i;
    } else {
      return xrt_lisp_comment_cut(ln, al_fx_add(i, int64_t{1}), n, nullptr, nullptr);
    }
  }
}

/// Extract every double-quoted string literal on a comment-stripped line, deduplicating via seen map.
[[nodiscard]] std::tuple<XrtStrSet, XrtStrList> xrt_extract_quoted_loop(std::string ln, int64_t pos, int64_t n, XrtStrSet seen, XrtStrList acc_rev) {
  const auto q1 = al_bytes_find_byte(ln, pos, int64_t{34});
  if ((q1 < int64_t{0}) || (al_fx_add(q1, int64_t{1}) >= n)) {
    return std::make_tuple(seen, acc_rev);
  } else {
    const auto q2 = al_bytes_find_byte(ln, al_fx_add(q1, int64_t{1}), int64_t{34});
    if (q2 < int64_t{0}) {
      return std::make_tuple(seen, acc_rev);
    } else {
      const auto nm = al_sub(ln, al_fx_add(q1, int64_t{1}), q2);
      if ((al_len(nm) > int64_t{0}) && (!(al_has(seen, nm)))) {
        return xrt_extract_quoted_loop(
          ln,
          al_fx_add(q2, int64_t{1}),
          n,
          al_put(seen, nm, true),
          al_cons(nm, acc_rev)
        );
      } else {
        return xrt_extract_quoted_loop(ln, al_fx_add(q2, int64_t{1}), n, seen, acc_rev);
      }
    }
  }
}

/// Parse xat-stage0-vm-names and xat-stage0-native-only-names from tools/xa_self_test.aln lines.
[[nodiscard]] std::tuple<XrtStrList, XrtStrList> xrt_parse_stage0_lists(XrtStrList lines, int64_t sec, XrtStrSet seen_v, XrtStrList vmn_rev, XrtStrSet seen_n, XrtStrList nat_rev) {
  if (al_list_empty(lines)) {
    return std::make_tuple(al_reverse(vmn_rev), al_reverse(nat_rev));
  } else {
    const auto ln = al_head(lines);
    const auto sec2 = [&]() -> AlVal {
      if (al_truthy(s::contains(ln, "(def xat-stage0-vm-names"))) {
        return int64_t{1};
      } else if (al_truthy(s::contains(ln, "(def xat-stage0-native-only-names"))) {
        return int64_t{2};
      } else if (al_truthy(s::contains(ln, "(def xat-stage0-builtins-map"))) {
        return int64_t{0};
      } else {
        return sec;
      }
    }();
    if ((sec2 == int64_t{1}) || (sec2 == int64_t{2})) {
      const auto n = al_len(ln);
      const auto cut = xrt_lisp_comment_cut(ln, int64_t{0}, n, nullptr, nullptr);
      const auto clean = al_if((cut < n), [&]() { return al_sub(ln, int64_t{0}, cut); }, [&]() { return ln; });
      if (sec2 == int64_t{1}) {
        const auto [sv2, vr2] = xrt_extract_quoted_loop(clean, int64_t{0}, al_len(clean), seen_v, vmn_rev);
        return xrt_parse_stage0_lists(al_tail(lines), sec2, sv2, vr2, seen_n, nat_rev);
      } else {
        const auto [sn2, nr2] = xrt_extract_quoted_loop(clean, int64_t{0}, al_len(clean), seen_n, nat_rev);
        return xrt_parse_stage0_lists(al_tail(lines), sec2, seen_v, vmn_rev, sn2, nr2);
      }
    } else {
      return xrt_parse_stage0_lists(al_tail(lines), sec2, seen_v, vmn_rev, seen_n, nat_rev);
    }
  }
}

/// Partition names into those missing from have (want-present = nil) or unexpectedly present (want-present = t).
[[nodiscard]] XrtStrList xrt_filter_have(XrtStrList names, XrtStrSet have, bool want_present, XrtStrList acc) {
  if (al_list_empty(names)) {
    return al_reverse(acc);
  } else {
    const auto nm = al_head(names);
    const auto in_h = al_has(have, nm);
    if (al_truthy(al_if(want_present, [&]() { return in_h; }, [&]() { return (!al_truthy(in_h)); }))) {
      return xrt_filter_have(al_tail(names), have, want_present, al_cons(nm, acc));
    } else {
      return xrt_filter_have(al_tail(names), have, want_present, acc);
    }
  }
}

/// Pure Alien port of stage0_map_check: verify xat-stage0-vm-names vs tools/bootstrap/stage0_vm.c builtins.
// effects: !fs-ro
[[nodiscard]] XrtCmdRes xrt_stage0_map_check(std::string repo_root) {
  const auto vm_path = sh::path_join(repo_root, "tools/bootstrap/stage0_vm.c");
  const auto st_path = sh::path_join(repo_root, "tools/self_test/xa_st_core.aln");
  if (!al_truthy(sh::file_p(vm_path))) {
    return std::make_tuple(int64_t{1}, "", al_cat("missing ", vm_path, "\n"));
  } else if (!al_truthy(sh::file_p(st_path))) {
    return std::make_tuple(int64_t{1}, "", al_cat("missing ", st_path, "\n"));
  } else {
    const auto vm_src = al_read_file(vm_path);
    const auto have = xrt_scan_vm_builtins_lines(s::split_lines(vm_src), AlMap{});
    const auto st_src = al_read_file(st_path);
    const auto [vmn, nat] = xrt_parse_stage0_lists(s::split_lines(st_src), int64_t{0}, {}, {}, {}, {});
    const auto miss = xrt_filter_have(vmn, have, false, {});
    const auto both = xrt_filter_have(nat, have, true, {});
    const auto m1 = al_if(al_list_empty(miss), [&]() { return nullptr; }, [&]() { return al_list(al_cat("names in xat-stage0-vm-names missing from stage0_vm.c: ", al_string_join(miss, " "))); });
    const auto m2 = al_if(al_list_empty(both), [&]() { return m1; }, [&]() { return al_append(m1, al_list(al_cat("names in xat-stage0-native-only-names that stage0_vm.c provides (move them): ", al_string_join(both, " ")))); });
    const auto m3 = al_if((al_is_null(vmn) || al_is_null(nat)), [&]() { return al_append(m2, al_list("could not parse the stage0 name lists")); }, [&]() { return m2; });
    if (al_list_empty(m3)) {
      return std::make_tuple(int64_t{0}, "", "");
    } else {
      return std::make_tuple(int64_t{1}, al_cat(al_string_join(m3, "\n"), "\n"), "");
    }
  }
}

/// Resolve an executable command token (slash path or strict PATH-order lookup along search-path).
// effects: !fs-ro
[[nodiscard]] std::optional<std::string> xrt_resolve_bin_in_path(auto bin, std::string search_path) {
  if ((!al_is_str(bin)) || (al_len(bin) == int64_t{0})) {
    return std::nullopt;
  } else if (al_truthy(s::contains(bin, "/"))) {
    if (al_truthy(sh::file_p(bin)) && al_truthy(sh::exec_p(bin))) {
      return al_narrow<std::optional<std::string>>(bin);
    } else {
      return std::nullopt;
    }
  } else {
    return xrt_which_in_path(bin, search_path);
  }
}

/// Compile tools/bootstrap/stage0_vm.c with CC into a private temp dir and run --self-test ([SKIP] if CC absent).
// effects: (!fs !exec)
[[nodiscard]] XrtCmdRes xrt_stage0_vm_selftest(std::string repo_root, auto cc_cmd, std::string aug_path) {
  const auto parts0 = s::split_ws(al_if(al_is_str(cc_cmd), [&]() { return cc_cmd; }, [&]() { return ""; }));
  const auto parts = al_if(al_is_null(parts0), [&]() { return al_list("cc"); }, [&]() { return parts0; });
  const auto cc_bin = al_head(parts);
  const auto resolved = xrt_resolve_bin_in_path(cc_bin, aug_path);
  if (al_is_null(resolved)) {
    return std::make_tuple(
      int64_t{0},
      al_cat("[SKIP] stage0_vm --self-test: ", cc_bin, " not found\n"),
      ""
    );
  } else {
    const auto s0d = sh::mktemp_dir("alien-s0vm");
    if (al_is_null(s0d)) {
      return std::make_tuple(int64_t{1}, "", "stage0_vm_selftest: failed to create temp dir\n");
    } else {
      const auto out_bin = sh::path_join(s0d, "stage0_vm");
      const auto src_c = sh::path_join(repo_root, "tools/bootstrap/stage0_vm.c");
      const auto envp = al_list(al_cons("PATH", aug_path));
      const auto compile_argv = al_append(al_cons(resolved, al_tail(parts)), al_list("-O2", "-std=c11", "-Wall", "-Wextra", "-o", out_bin, src_c, "-lm"));
      const auto cr = xrt_as_cmd_res(sh::exec_env(envp, compile_argv, ""));
      if (!(al_at_c<0>(cr) == int64_t{0})) {
        (void)(sh::rm_rf(s0d));
        return cr;
      } else {
        const auto rr = xrt_as_cmd_res(sh::exec_env(envp, al_list(out_bin, "--self-test"), ""));
        (void)(sh::rm_rf(s0d));
        return std::make_tuple(
          al_at_c<0>(rr),
          xrt_combine_output(xrt_combine_output(al_at_c<1>(cr), al_at_c<2>(cr)), al_at_c<1>(rr)),
          al_at_c<2>(rr)
        );
      }
    }
  }
}

/// Canonical ordered list of the compiler modules matching Makefile COMPILER_MODULES.
[[nodiscard]] AlVal xrt_compiler_modules() {
  return al_list(
    "src/xa_ir_asm.aln",
    "src/xa_ir_asm_enc.aln",
    "src/xa_obj_elf.aln",
    "src/xa_obj_macho.aln",
    "src/xa_obj_coff.aln",
    "src/xa_obj_wasm.aln",
    "src/xa_stdlib.aln",
    "src/xa_stdlib_embed.aln",
    "src/xa_air.aln",
    "src/xa_air_fmt.aln",
    "src/xa_air_verify.aln",
    "src/xa_air_verify_term.aln",
    "src/xa_air_verify_b.aln",
    "src/xa_air_lower.aln",
    "src/xa_air_lower_plan.aln",
    "src/xa_air_lower_expr.aln",
    "src/xa_air_lower_mod.aln",
    "src/xa_air_lower_dual.aln",
    "src/xa_air_lower_h2l.aln",
    "src/xa_air_lower_h2l_ops.aln",
    "src/xa_air_lower_h2l_flow.aln",
    "src/xa_air_lower_tvec.aln",
    "src/xa_ffi_abi.aln",
    "src/xa_air_rt.aln",
    "src/xa_air_rt_expand.aln",
    "src/xa_air_rt_core.aln",
    "src/xa_air_rt_core_str.aln",
    "src/xa_air_rt_link.aln",
    "src/xa_air_rt_link_b.aln",
    "src/xa_air_rt_pal.aln",
    "src/xa_air_rt_pal_ffi.aln",
    "src/xa_air_rt_pal_lib.aln",
    "src/xa_air_rt_pal_win.aln",
    "src/xa_air_rt_w1_num.aln",
    "src/xa_air_rt_w1_num_big.aln",
    "src/xa_air_rt_w1_data.aln",
    "src/xa_air_rt_w1_data_hamt_a.aln",
    "src/xa_air_rt_w1_data_hamt_b.aln",
    "src/xa_air_rt_w1_data_str.aln",
    "src/xa_air_rt_w1_data_pvec.aln",
    "src/xa_air_rt_w1_data_bytes.aln",
    "src/xa_air_rt_w1_data_poly.aln",
    "src/xa_air_rt_w1_data_aead.aln",
    "src/xa_air_rt_w1_data_blake2b.aln",
    "src/xa_air_rt_w1_data_sha1.aln",
    "src/xa_air_rt_w1_data_hmac.aln",
    "src/xa_air_rt_w1_data_modexp.aln",
    "src/xa_air_rt_w1_data_siv.aln",
    "src/xa_air_rt_w1_sys.aln",
    "src/xa_air_rt_w1_sys_gc.aln",
    "src/xa_air_rt_w1_sys_gc_b.aln",
    "src/xa_air_rt_w1_sys_io.aln",
    "src/xa_air_rt_w1_fd.aln",
    "src/xa_air_rt_w1_r5.aln",
    "src/xa_air_rt_w1_uring.aln",
    "src/xa_air_rt_w2_sb.aln",
    "src/xa_air_rt_w2_sb_iso.aln",
    "src/xa_air_rt_w2_par.aln",
    "src/xa_air_rt_w2_par_lock.aln",
    "src/xa_air_rt_w2_par_pool.aln",
    "src/xa_air_rt_w2_par_tcp.aln",
    "src/xa_air_rt_x64_tmpl.aln",
    "src/xa_air_rt_x64_tmpl_core.aln",
    "src/xa_air_rt_x64_tmpl_num.aln",
    "src/xa_air_rt_x64_tmpl_data.aln",
    "src/xa_air_rt_x64_tmpl_sys.aln",
    "src/xa_air_rt_x64_tmpl_sb.aln",
    "src/xa_air_rt_x64_tmpl_par.aln",
    "src/xa_air_rt_x64_tmpl_pal.aln",
    "src/xa_air_opt.aln",
    "src/xa_air_opt_b.aln",
    "src/xa_air_opt_airh.aln",
    "src/xa_air_opt_sroa.aln",
    "src/xa_air_opt_ipa.aln",
    "src/xa_air_opt_ipa_ret.aln",
    "src/xa_air_opt_airl_a.aln",
    "src/xa_air_opt_airl_a2.aln",
    "src/xa_air_opt_licm.aln",
    "src/xa_air_opt_loop.aln",
    "src/xa_air_opt_loop_vec.aln",
    "src/xa_air_opt_loop_vec_u8.aln",
    "src/xa_air_opt_loop_slp.aln",
    "src/xa_air_opt_loop_bw.aln",
    "src/xa_air_opt_kb.aln",
    "src/xa_air_opt_airl_c.aln",
    "src/xa_air_opt_airl_b.aln",
    "src/xa_air_opt_pwf.aln",
    "src/xa_air_ra.aln",
    "src/xa_air_ra_live.aln",
    "src/xa_air_ra_alloc.aln",
    "src/xa_air_ra_emit.aln",
    "src/xa_be_x64.aln",
    "src/xa_be_x64_isel_a.aln",
    "src/xa_be_x64_isel_a2.aln",
    "src/xa_be_x64_isel_b.aln",
    "src/xa_be_x64_isel_c.aln",
    "src/xa_be_x64_term.aln",
    "src/xa_be_x64_peep.aln",
    "src/xa_be_x64_peep_b.aln",
    "src/xa_be_x64_opts_a.aln",
    "src/xa_be_x64_opts_a2.aln",
    "src/xa_be_x64_opts_b.aln",
    "src/xa_be_x64_api.aln",
    "src/xa_be_x64_api_b.aln",
    "src/xa_be_x64_tramp.aln",
    "src/xa_be_x64_leaf.aln",
    "src/xa_be_leaf_iv.aln",
    "src/xa_be_leaf_rw.aln",
    "src/xa_be_leaf_rw2.aln",
    "src/xa_be_leaf_rw3.aln",
    "src/xa_be_leaf_unify.aln",
    "src/xa_be_leaf_splice.aln",
    "src/xa_be_leaf_frame.aln",
    "src/xa_be_leaf_mir.aln",
    "src/xa_be_leaf_a64.aln",
    "src/xa_be_leaf_unwind.aln",
    "src/xa_be_leaf_meta.aln",
    "src/xa_be_x64_media_leaf.aln",
    "src/xa_be_x64_r5_leaf.aln",
    "src/xa_be_a64.aln",
    "src/xa_be_a64_asm_a.aln",
    "src/xa_be_a64_asm_b.aln",
    "src/xa_be_a64_elf.aln",
    "src/xa_be_a64_abi.aln",
    "src/xa_be_a64_isel_a.aln",
    "src/xa_be_a64_isel_b.aln",
    "src/xa_be_a64_term.aln",
    "src/xa_be_a64_api_a.aln",
    "src/xa_be_a64_api_b.aln",
    "src/xa_be_a64_peep.aln",
    "src/xa_be_a64_prog_a.aln",
    "src/xa_be_a64_prog_b.aln",
    "src/xa_be_a64_media_leaf.aln",
    "src/xa_be_a64_r5_leaf.aln",
    "src/xa_be_a64_r5_leaf_b.aln",
    "src/xa_be_a64_tramp.aln",
    "src/xa_be_wasm.aln",
    "src/xa_be_wasm_isel.aln",
    "src/xa_be_wasm_isel_b.aln",
    "src/xa_be_wasm_vec.aln",
    "src/xa_be_wasm_vec_b.aln",
    "src/xa_be_wasm_diet.aln",
    "src/xa_be_wasm_cfg.aln",
    "src/xa_be_wasm_media_leaf.aln",
    "src/xa_be_wasm_r5_leaf.aln",
    "src/xa_comp_mac.aln",
    "src/xa_comp_mac_struct.aln",
    "src/xa_comp_newtype.aln",
    "src/xa_comp_mac_match.aln",
    "src/xa_comp_mpat.aln",
    "src/xa_comp_mac_expand.aln",
    "src/xa_comp_mac_expand_b.aln",
    "src/xa_comp_mac_hygiene.aln",
    "src/xa_comp_mac_module.aln",
    "src/xa_comp_traits.aln",
    "src/xa_comp_traits_mono.aln",
    "src/xa_comp_traits_prepass.aln",
    "src/xa_comp_traits_mp.aln",
    "src/xa_comp_traits_at.aln",
    "src/xa_comp_traits_xu.aln",
    "src/xa_comp_tref.aln",
    "src/xa_comp_trdyn.aln",
    "src/xa_comp_types.aln",
    "src/xa_comp_types_unify.aln",
    "src/xa_comp_types_join.aln",
    "src/xa_comp_types_bipoly.aln",
    "src/xa_comp_types_apply.aln",
    "src/xa_comp_types_chk.aln",
    "src/xa_comp_types_strict.aln",
    "src/xa_comp_nt_erase.aln",
    "src/xa_comp_o2.aln",
    "src/xa_comp_o2_rewrite.aln",
    "src/xa_comp_o2_fbip.aln",
    "src/xa_air_opt_r2.aln",
    "src/xa_air_opt_r3.aln",
    "src/xa_air_opt_r4.aln",
    "src/xa_air_opt_lsr.aln",
    "src/xa_air_opt_r5.aln",
    "src/xa_air_opt_r6.aln",
    "src/xa_air_opt_r7.aln",
    "src/xa_air_opt_r8.aln",
    "src/xa_comp_o2_noalloc.aln",
    "src/xa_comp_caps.aln",
    "src/xa_comp_caps_check.aln",
    "src/xa_comp_borrow.aln",
    "src/xa_comp_effclaim.aln",
    "src/xa_comp_sym.aln",
    "src/xa_comp_vecn.aln",
    "src/xa_comp_vecn_lin.aln",
    "src/xa_comp_vecn_unify.aln",
    "src/xa_comp_refine.aln",
    "src/xa_comp_refine_ctr.aln",
    "src/xa_comp_rec.aln",
    "src/xa_comp_rec_ty.aln",
    "src/xa_comp_mty.aln",
    "src/xa_comp_mod.aln",
    "src/xa_comp_mod_b.aln",
    "src/xa_comp_mod_xao.aln",
    "src/xa_comp_mod_iface.aln",
    "src/xa_comp_mod_macro.aln",
    "src/xa_comp_mod_mprelude.aln",
    "src/xa_comp_mod_mir.aln",
    "src/xa_comp_mod_tramp.aln",
    "src/xa_comp_mod_m4b.aln",
    "src/xa_comp_mod_m4b_b.aln",
    "src/xa_comp_mod_obj.aln",
    "src/xa_comp_mod_freestanding.aln",
    "src/xa_comp_modscope.aln",
    "src/xa_comp_word.aln",
    "src/xa_comp_aead_x64.aln",
    "src/xa_comp_aead_simd_x64.aln",
    "src/xa_comp_aead_a64.aln",
    "src/xa_dwarf_cfi.aln",
    "src/xa_dwarf.aln",
    "src/xa_dwarf_obj.aln",
    "src/xa_dwarf_stmt.aln",
    "src/xa_dwarf_a64.aln",
    "src/xa_dwarf_loc.aln",
    "src/xa_acr_driver.aln",
    "src/xa_acr_x64_switch.aln",
    "src/xa_acr_a64_switch.aln",
    "src/xa_acr_links.aln",
    "src/xa_acr_runtime.aln",
    "src/xa_acr_runtime_core.aln",
    "src/xa_acr_runtime_sched.aln",
    "src/xa_acr_dirty_io.aln",
    "src/xa_acr_dirty_io_pool.aln",
    "src/xa_acr_reactor.aln",
    "src/xa_acr_reactor_uring.aln",
    "src/xa_acr_reactor_core.aln",
    "src/xa_acr_reactor_net.aln",
    "src/xa_acr_reactor_node.aln",
    "src/xa_acr_reactor_tcp.aln",
    "src/xa_acr_uring_pbuf.aln",
    "src/xa_acr_par.aln",
    "src/xa_acr_pass.aln",
    "src/xa_acr_compile.aln",
    "src/xa_acr_compile_a64.aln"
  );
}

/// Populate stub compiler module files under temp-dir/src for assemble atomicity verification.
// effects: !fs
[[nodiscard]] AlVal xrt_write_stub_modules(auto dir, auto mods) {
  if (al_is_null(mods)) {
    return nullptr;
  } else {
    const auto m = al_head(mods);
    (void)(al_write_file(sh::path_join(dir, m), al_cat(";; ", m, "\n")));
    return xrt_write_stub_modules(dir, al_tail(mods));
  }
}

/// Compare two regular files byte-for-byte without nesting xa-try (caller provides error boundary).
// effects: !fs-ro
[[nodiscard]] AlVal xrt_files_eq_raw(auto p1, auto p2) {
  return al_and(
    sh::file_p(p1),
    [&]() -> AlVal {
      return al_and(
        sh::file_p(p2),
        [&]() -> AlVal {
          return al_equal(al_read_file(p1), al_read_file(p2));
        }
      );
    }
  );
}

/// Run optional Makefile assemble stale-rebuild, failure-preservation, and SIGTERM interruption checks.
// effects: (!fs !exec)
[[nodiscard]] XrtCmdRes xrt_assemble_make_checks(std::string repo_root, std::string d, std::string out, std::string expected, std::string last, XrtStrList make_parts, std::string make_resolved, std::string to_resolved, std::string aug_path) {
  const auto envp = al_list(
    al_cons("PATH", aug_path),
    al_cons("MAKEFLAGS", nullptr),
    al_cons("MFLAGS", nullptr),
    al_cons("MAKELEVEL", nullptr)
  );
  const auto mk_argv = al_append(al_cons(make_resolved, al_tail(make_parts)), al_list("--no-print-directory", "-s", "-C", d, "assemble"));
  const auto cp_ok = sh::cp_file(sh::path_join(repo_root, "Makefile"), sh::path_join(d, "Makefile"));
  if (!al_truthy(cp_ok)) {
    return std::make_tuple(int64_t{1}, "", "assemble-atomicity: failed to copy Makefile\n");
  } else {
    const auto r1 = xrt_as_cmd_res(sh::exec_env(envp, mk_argv, ""));
    if (!(al_at_c<0>(r1) == int64_t{0})) {
      return r1;
    } else if (!(al_truthy(xrt_files_eq_raw(out, expected)))) {
      return std::make_tuple(int64_t{1}, "", "assemble-atomicity: make assemble output mismatch\n");
    } else {
      (void)(al_write_file(out, "stale\n"));
      const auto r2 = xrt_as_cmd_res(sh::exec_env(envp, mk_argv, ""));
      if (!(al_at_c<0>(r2) == int64_t{0})) {
        return r2;
      } else if (!(al_truthy(xrt_files_eq_raw(out, expected)))) {
        return std::make_tuple(
          int64_t{1},
          "",
          "assemble-atomicity: make assemble failed to rebuild stale output\n"
        );
      } else {
        const auto last_bak = sh::path_join(d, "last-module");
        if (!(al_truthy(sys_rename(last, last_bak)) && al_truthy(al_sys_mkdir(last)))) {
          return std::make_tuple(
            int64_t{1},
            "",
            "assemble-atomicity: failed to replace last module with directory\n"
          );
        } else {
          const auto r3 = xrt_as_cmd_res(sh::exec_env(envp, mk_argv, ""));
          if (al_at_c<0>(r3) == int64_t{0}) {
            return std::make_tuple(
              int64_t{1},
              "",
              "make assemble unexpectedly succeeded on directory module\n"
            );
          } else if (!(al_truthy(xrt_files_eq_raw(out, expected)))) {
            return std::make_tuple(
              int64_t{1},
              "",
              "assemble-atomicity: make assemble clobbered output on error\n"
            );
          } else {
            (void)(sh::rm_rf(last));
            const auto sig_sh = al_cat("set -eu; d=\"$1\"; last=\"$2\"; out=\"$3\"; exp=\"$4\"; to_bin=\"$5\"; shift 5; ", "writer=\"\"; cleanup_sig() { [ -z \"$writer\" ] || { kill -TERM \"$writer\" 2>/dev/null || true; wait \"$writer\" 2>/dev/null || true; }; rm -f -- \"$last\"; }; ", "trap 'cleanup_sig' EXIT; trap 'cleanup_sig; trap - EXIT; exit 1' HUP INT TERM; ", "mkfifo \"$last\"; ", "\"$to_bin\" 10s \"$@\" > \"$d/interruption\" 2>&1 & writer=$!; ", "while :; do set -- \"$d/src\"/.xa_compiler_all.*; [ ! -s \"$1\" ] || break; ", "if ! kill -0 \"$writer\" 2>/dev/null; then cat \"$d/interruption\"; exit 1; fi; ", "sleep 0.05 2>/dev/null || sleep 1; done; ", "kill -TERM \"$writer\"; if wait \"$writer\" 2>/dev/null; then exit 1; fi; writer=\"\"; ", "rm -f -- \"$last\"; cmp \"$out\" \"$exp\"");
            const auto sig_argv = al_append(al_list("/bin/sh", "-c", sig_sh, "_", d, last, out, expected, to_resolved), mk_argv);
            const auto r4 = xrt_as_cmd_res(sh::exec_env(envp, sig_argv, ""));
            (void)(sys_rename(last_bak, last));
            return r4;
          }
        }
      }
    }
  }
}

/// Return the final element of a non-empty list, or nil if empty.
// local
[[nodiscard]] AlVal xrt_last_item(auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_is_null(al_tail(xs))) {
    return al_head(xs);
  } else {
    return xrt_last_item(al_tail(xs));
  }
}

/// Port of assemble_atomicity_check: test build/alien --assemble atomicity + optional make assemble checks.
// effects: (!fs !exec)
[[nodiscard]] XrtCmdRes xrt_assemble_atomicity_check(std::string repo_root, auto make_cmd, std::string aug_path) {
  const auto d = sh::mktemp_dir("alien-asm");
  if (al_is_null(d)) {
    return std::make_tuple(int64_t{1}, "", "assemble-atomicity: failed to create temp dir\n");
  } else {
    const auto src_dir = sh::path_join(d, "src");
    const auto alien_bin = sh::path_join(repo_root, "build/alien");
    const auto out = sh::path_join(d, "src/xa_compiler_all.aln");
    const auto expected = sh::path_join(d, "expected");
    const auto mods = xrt_compiler_modules();
    const auto last_mod = xrt_last_item(mods);
    const auto last = sh::path_join(d, last_mod);
    const auto last_bak = sh::path_join(d, "last-module");
    const auto old_link = sh::path_join(d, "old");
    if (!al_truthy(al_sys_mkdir(src_dir))) {
      (void)(sh::rm_rf(d));
      return std::make_tuple(int64_t{1}, "", "assemble-atomicity: failed to create src dir\n");
    } else {
      (void)(xrt_write_stub_modules(d, mods));
      const auto r0 = xrt_as_cmd_res(sh::exec_cmd(al_list(alien_bin, "--assemble", src_dir), ""));
      if (!(al_at_c<0>(r0) == int64_t{0})) {
        (void)(sh::rm_rf(d));
        return r0;
      } else if (!al_truthy(sh::file_p(out))) {
        (void)(sh::rm_rf(d));
        return std::make_tuple(
          int64_t{1},
          "",
          "assemble-atomicity: build/alien --assemble produced no output\n"
        );
      } else {
        (void)(al_write_file(expected, al_read_file(out)));
        if (!(al_truthy(sys_rename(last, last_bak)) && al_truthy(al_sys_mkdir(last)))) {
          (void)(sh::rm_rf(d));
          return std::make_tuple(
            int64_t{1},
            "",
            "assemble-atomicity: failed to stage directory module\n"
          );
        } else {
          const auto r1 = xrt_as_cmd_res(sh::exec_cmd(al_list(alien_bin, "--assemble", src_dir), ""));
          if (al_at_c<0>(r1) == int64_t{0}) {
            (void)(sh::rm_rf(d));
            return std::make_tuple(
              int64_t{1},
              "",
              "build/alien --assemble unexpectedly succeeded on directory module\n"
            );
          } else if (!(al_truthy(xrt_files_eq_raw(out, expected)))) {
            (void)(sh::rm_rf(d));
            return std::make_tuple(
              int64_t{1},
              "",
              "assemble-atomicity: build/alien --assemble clobbered output on error\n"
            );
          } else {
            (void)(sh::rm_rf(last));
            if (!(al_truthy(sys_rename(last_bak, last)))) {
              (void)(sh::rm_rf(d));
              return std::make_tuple(int64_t{1}, "", "assemble-atomicity: failed to restore last module\n");
            } else {
              (void)(al_write_file(out, "previous\n"));
              const auto hl_ok = sh::hardlink(out, old_link);
              const auto r2 = al_if(al_truthy(hl_ok), [&]() { return xrt_as_cmd_res(sh::exec_cmd(al_list(alien_bin, "--assemble", src_dir), "")); }, [&]() { return std::vector<AlVal>{int64_t{1}, "", "assemble-atomicity: hardlink failed\n"}; });
              if (!(al_at_c<0>(r2) == int64_t{0})) {
                (void)(sh::rm_rf(d));
                return r2;
              } else if ((!al_truthy(sh::file_p(old_link))) || (!(al_equal(al_read_file(old_link), "previous\n")))) {
                (void)(sh::rm_rf(d));
                return std::make_tuple(
                  int64_t{1},
                  "",
                  "assemble-atomicity: build/alien --assemble overwrote hardlink in place\n"
                );
              } else if (!(al_truthy(xrt_files_eq_raw(out, expected)))) {
                (void)(sh::rm_rf(d));
                return std::make_tuple(
                  int64_t{1},
                  "",
                  "assemble-atomicity: hardlink replacement output mismatch\n"
                );
              } else {
                const auto mp0 = s::split_ws(al_if(al_is_str(make_cmd), [&]() { return make_cmd; }, [&]() { return ""; }));
                const auto mp = al_if(al_is_null(mp0), [&]() { return al_list("make"); }, [&]() { return mp0; });
                const auto mbin = al_head(mp);
                const auto mres = xrt_resolve_bin_in_path(mbin, aug_path);
                const auto tres = xrt_which_in_path("timeout", aug_path);
                if ((!al_is_null(mres)) && (!al_is_null(tres))) {
                  const auto rm = xrt_assemble_make_checks(
                    repo_root,
                    d,
                    out,
                    expected,
                    last,
                    mp,
                    (*mres),
                    (*tres),
                    aug_path
                  );
                  (void)(sh::rm_rf(d));
                  return rm;
                } else {
                  const auto sk = al_cat(al_if(al_is_null(mres), [&]() { return al_cat("[SKIP] assemble-atomicity (make assemble checks): ", mbin, " not found\n"); }, [&]() { return ""; }), (al_is_null(tres) ? "[SKIP] assemble-atomicity (make assemble checks): timeout not found\n" : ""));
                  (void)(sh::rm_rf(d));
                  return std::make_tuple(int64_t{0}, sk, "");
                }
              }
            }
          }
        }
      }
    }
  }
}

/// Build argv invoking a ported executable Alien script through build/alien-run.
[[nodiscard]] AlVal xrt_aln_script(auto repo_root, auto aln_rel, auto extra_args) {
  return al_cons(sh::path_join(repo_root, "build/alien-run"), al_cons(aln_rel, extra_args));
}

/// Build argv invoking one of the kept POSIX shell scripts through /bin/sh.
[[nodiscard]] AlVal xrt_sh_script(auto sh_rel, auto extra_args) {
  return al_cons("/bin/sh", al_cons(sh_rel, extra_args));
}

/// Execute argv inside repo-root with env-pairs, skipping the cd shell wrapper when already in repo-root.
// effects: !exec
[[nodiscard]] XrtCmdRes xrt_exec_in_repo(std::string repo_root, bool need_cd, auto env_pairs, XrtStrList argv) {
  return xrt_as_cmd_res(al_if(need_cd, [&]() { return sh::exec_in_dir(repo_root, env_pairs, argv, ""); }, [&]() { return sh::exec_env(env_pairs, argv, ""); }));
}

/// Run bench/verify/run_verify.aln --summary-selftest directly via build/alien-run (zero bash dependency).
// effects: (!fs-ro !exec)
[[nodiscard]] XrtCmdRes xrt_verify_summary_selftest(std::string repo_root, bool need_cd, std::string script_path) {
  const auto aln_abs = sh::path_join(repo_root, "bench/verify/run_verify.aln");
  const auto envp = al_list(al_cons("PATH", script_path));
  if (!al_truthy(sh::file_p(aln_abs))) {
    return std::make_tuple(int64_t{1}, "", "[FAIL] bench/verify/run_verify.aln: file not found\n");
  } else {
    return xrt_exec_in_repo(
      repo_root,
      need_cd,
      envp,
      xrt_aln_script(repo_root, "bench/verify/run_verify.aln", al_list("--summary-selftest"))
    );
  }
}

/// Run bench/verify/run_verify.aln directly via build/alien-run (zero bash dependency; fails closed if missing).
/// extra-env pairs are appended after PATH, e.g. UPDATE_BENCH_DOCS=0 so gate runs never rewrite tracked results or docs.
// effects: (!fs-ro !exec)
[[nodiscard]] XrtCmdRes xrt_run_verify_cmd(std::string repo_root, bool need_cd, std::string script_path, XrtStrList extra_args, auto extra_env) {
  const auto aln_abs = sh::path_join(repo_root, "bench/verify/run_verify.aln");
  const auto envp = al_cons(al_cons("PATH", script_path), extra_env);
  if (!al_truthy(sh::file_p(aln_abs))) {
    return std::make_tuple(int64_t{1}, "", "[FAIL] bench/verify/run_verify.aln: file not found\n");
  } else {
    return xrt_exec_in_repo(
      repo_root,
      need_cd,
      envp,
      xrt_aln_script(repo_root, "bench/verify/run_verify.aln", extra_args)
    );
  }
}

/// Build the pure-Alien raw-socket TCP wire/auth harness (tests/act_tcp_check.aln or tests/act_auth_check.aln) with
/// build/alien --acr into a private temp dir and run it for target be; the harness prints its own [SKIP] lines.
// effects: (!fs-ro !exec)
[[nodiscard]] XrtCmdRes xrt_tcp_check(std::string repo_root, bool need_cd, std::string script_path, std::string kind, std::string be) {
  const auto is_wire = al_equal(kind, "wire");
  const auto label_base = (al_truthy(is_wire) ? "tcp-wire-and-mailbox-cap" : "tcp-handshake-negative-auth");
  const auto src_rel = (al_truthy(is_wire) ? "tests/act_tcp_check.aln" : "tests/act_auth_check.aln");
  const auto pfx = (al_truthy(is_wire) ? "acttcp" : "actauth");
  const auto td = sh::mktemp_dir(pfx);
  if (al_is_null(td)) {
    return std::make_tuple(int64_t{1}, "", al_cat(label_base, ": failed to create temp dir\n"));
  } else {
    const auto bin = sh::path_join(td, "harness");
    const auto envp = al_list(al_cons("PATH", script_path), al_cons("TARGET", be));
    const auto cres = xrt_exec_in_repo(
      repo_root,
      need_cd,
      envp,
      XrtStrList{
        sh::path_join(repo_root, "build/alien"),
        "--acr",
        "--lib-dir",
        "lib",
        "--file",
        src_rel,
        "--out-elf",
        bin,
      }
    );
    const auto res = [&]() -> AlVal {
      if (al_at_c<0>(cres) == int64_t{0}) {
        return xrt_exec_in_repo(repo_root, need_cd, envp, XrtStrList{bin, "--target", be, td});
      } else {
        return std::vector<AlVal>{
          al_at_c<0>(cres),
          al_at_c<1>(cres),
          al_cat(label_base, " (", be, "): failed to build ", src_rel, "\n", al_at_c<2>(cres)),
        };
      }
    }();
    (void)(sh::rm_rf(td));
    return res;
  }
}

/// Run a script inside a private temp dir passed as its final argument, removing the temp dir afterward.
// effects: (!fs-ro !exec)
[[nodiscard]] XrtCmdRes xrt_temp_cmd(std::string repo_root, bool need_cd, std::string pfx, XrtStrList argv_prefix, auto env_pairs) {
  const auto td = sh::mktemp_dir(pfx);
  if (al_is_null(td)) {
    return std::make_tuple(int64_t{1}, "", al_cat(pfx, ": failed to create temp dir\n"));
  } else {
    const auto res = xrt_exec_in_repo(repo_root, need_cd, env_pairs, al_append(argv_prefix, al_list(td)));
    (void)(sh::rm_rf(td));
    return res;
  }
}

/// Run the ELF showcase after delaying the compiler beyond the old fixed startup wait.
// effects: (!fs !exec !try)
[[nodiscard]] XrtCmdRes xrt_run_remote_jit_elf(std::string repo_root, bool need_cd, std::string script_path, std::string bin, std::string work) {
  const auto ck = sh::rand_hex(int64_t{24});
  const auto env = al_list(al_cons("PATH", script_path), al_cons("ALIEN_NODE_COOKIE", ck));
  const auto sleep_bin = sh::sys_which("sleep");
  if (al_is_null(sleep_bin)) {
    const auto r = xrt_exec_in_repo(
      repo_root,
      need_cd,
      env,
      XrtStrList{bin, "--call", "demo", "--args", "(\"build/alien-compiler\")"}
    );
    return std::make_tuple(
      al_at_c<0>(r),
      al_cat("[SKIP] delayed remote JIT startup: sleep not found\n", al_at_c<1>(r)),
      al_at_c<2>(r)
    );
  } else {
    const auto comp = sh::path_join(work, "remote_jit_delayed_compiler");
    const auto wrapper = al_cat("#!/bin/sh\n", sleep_bin, " 1 || exit $?\nexec build/alien-compiler \"$@\"\n");
    if (al_truthy(sh::write_atomic(comp, wrapper, int64_t{448}))) {
      return xrt_exec_in_repo(
        repo_root,
        need_cd,
        env,
        XrtStrList{bin, "--call", "demo", "--args", al_format_sexp(al_list(comp))}
      );
    } else {
      return std::make_tuple(int64_t{1}, "", "remote_jit_tcp: failed to stage delayed compiler\n");
    }
  }
}

/// Check that a server launch failure reports the child exit and leaves no staged files behind.
// effects: (!fs-ro !exec)
[[nodiscard]] XrtCmdRes xrt_ex_remote_jit_cleanup(std::string repo_root, bool need_cd, std::string script_path, std::string bin) {
  const auto td = sh::mktemp_dir("rjitfail");
  if (al_is_null(td)) {
    return std::make_tuple(int64_t{1}, "", "remote_jit_tcp cleanup: failed to create temp dir");
  } else {
    const auto env = al_list(
      al_cons("PATH", script_path),
      al_cons("TMPDIR", td),
      al_cons("ALIEN_NODE_BIND", "127.0.0.1"),
      al_cons("ALIEN_NODE_COOKIE", sh::rand_hex(int64_t{24}))
    );
    const auto r = xrt_exec_in_repo(
      repo_root,
      need_cd,
      env,
      XrtStrList{
        bin,
        "--call",
        "demo",
        "--args",
        al_format_sexp(al_list(sh::path_join(td, "missing-compiler"))),
      }
    );
    const auto left = sys_readdir(td);
    const auto cleaned = sh::rm_rf(td);
    if (!((al_at_c<0>(r) == int64_t{1}) &&
      al_truthy(s::contains(al_at_c<2>(r), "Remote JIT server exited (rc=127):")))) {
      return std::make_tuple(
        int64_t{1},
        al_at_c<1>(r),
        al_cat("remote_jit_tcp cleanup: expected the server's launch failure: ", al_at_c<2>(r))
      );
    } else if (al_truthy(left)) {
      return std::make_tuple(
        int64_t{1},
        "",
        al_cat("remote_jit_tcp cleanup: staging directory leaked: ", al_format_sexp(left))
      );
    } else if (al_is_null(cleaned)) {
      return std::make_tuple(
        int64_t{1},
        "",
        "remote_jit_tcp cleanup: failed to remove test temp dir"
      );
    } else {
      return std::make_tuple(int64_t{0}, "", "");
    }
  }
}

/// Compile examples/remote_jit_tcp.aln into the runner's private work directory and run it against a delayed
/// build/alien-compiler JIT server, requiring the exact shipped-AST reply.
// effects: (!fs !exec !try)
[[nodiscard]] XrtCmdRes xrt_ex_remote_jit(std::string repo_root, bool need_cd, std::string script_path, std::string work) {
  const auto want = "(remote-jit-ok #<pid:1.1> (shipped-ast 2000000000000000000000000000000 4))";
  const auto bin = sh::path_join(work, "ex_remote_jit");
  const auto env0 = al_list(al_cons("PATH", script_path));
  const auto r1 = xrt_exec_in_repo(
    repo_root,
    need_cd,
    env0,
    XrtStrList{"build/alien", "--file", "examples/remote_jit_tcp.aln", "--out-elf", bin}
  );
  if (!(al_at_c<0>(r1) == int64_t{0})) {
    return r1;
  } else {
    const auto r2 = xrt_run_remote_jit_elf(repo_root, need_cd, script_path, bin, work);
    const auto out2 = s::rstrip_nl(al_at_c<1>(r2));
    const auto base_out = xrt_combine_output(al_at_c<1>(r1), al_cat(out2, "\n"));
    const auto base_err = xrt_combine_output(al_at_c<2>(r1), al_at_c<2>(r2));
    if (!(al_at_c<0>(r2) == int64_t{0})) {
      return std::make_tuple(
        al_at_c<0>(r2),
        xrt_combine_output(al_at_c<1>(r1), al_at_c<1>(r2)),
        base_err
      );
    } else if (!(al_truthy(s::ends_with(out2, want)))) {
      return std::make_tuple(
        int64_t{1},
        xrt_combine_output(
          al_at_c<1>(r1),
          al_cat("FAIL: remote_jit_tcp unexpected output: ", out2, "\n")
        ),
        base_err
      );
    } else {
      const auto r3 = xrt_ex_remote_jit_cleanup(repo_root, need_cd, script_path, bin);
      return std::make_tuple(
        al_at_c<0>(r3),
        xrt_combine_output(base_out, al_at_c<1>(r3)),
        xrt_combine_output(base_err, al_at_c<2>(r3))
      );
    }
  }
}

/// Compile and run the loopback exchange in both a native binary and two evaluator processes.
// effects: (!fs-ro !exec)
[[nodiscard]] XrtCmdRes xrt_ex_tcp_actors(std::string repo_root, bool need_cd, std::string script_path, std::string work) {
  const auto bin = sh::path_join(work, "ex_tcp_actors");
  const auto env0 = al_list(al_cons("PATH", script_path));
  const auto r1 = xrt_exec_in_repo(
    repo_root,
    need_cd,
    env0,
    XrtStrList{"build/alien", "--file", "examples/tcp_actors.aln", "--out-elf", bin}
  );
  if (!(al_at_c<0>(r1) == int64_t{0})) {
    return r1;
  } else {
    const auto env = al_cons(al_cons("ALIEN_NODE_BIND", "127.0.0.1"), al_cons(al_cons("ALIEN_NODE_COOKIE", sh::rand_hex(int64_t{24})), env0));
    const auto r2 = xrt_exec_in_repo(repo_root, need_cd, env, XrtStrList{bin, "--call", "demo"});
    if (!(al_at_c<0>(r2) == int64_t{0})) {
      return r2;
    } else {
      const auto r3 = xrt_exec_in_repo(
        repo_root,
        need_cd,
        env,
        XrtStrList{
          "build/alien-eval",
          "--eval-file",
          "examples/tcp_actors.aln",
          "--call",
          "demo-with-server",
          "--args",
          "((\"build/alien-eval\" \"--eval-file\" \"examples/tcp_actors.aln\"))",
        }
      );
      const auto want = "(tcp-actors-ok 2000000000000000000000000000000 4)";
      if (!(al_at_c<0>(r3) == int64_t{0})) {
        return r3;
      } else if (!(al_equal(s::rstrip_nl(al_at_c<1>(r2)), want) &&
        al_equal(s::rstrip_nl(al_at_c<1>(r3)), want))) {
        return std::make_tuple(
          int64_t{1},
          xrt_combine_output(al_at_c<1>(r2), al_at_c<1>(r3)),
          "TCP actor exchange returned an unexpected result"
        );
      } else {
        return std::make_tuple(
          int64_t{0},
          xrt_combine_output(al_at_c<1>(r1), al_at_c<1>(r2)),
          xrt_combine_output(al_at_c<2>(r1), al_at_c<2>(r2))
        );
      }
    }
  }
}

/// Construct a tagged job spec vector #(kind label log-save payload).
[[nodiscard]] XrtJob xrt_mk_job(AlSym kind, std::string label, std::string log_save, auto payload) {
  return std::make_tuple(kind, label, log_save, payload);
}

/// Construct a plain external command job spec #(cmd label log-save #(argv env-pairs cwd timeout-secs)).
[[nodiscard]] XrtJob xrt_cmd_job(std::string label, std::string log_save, XrtStrList argv, auto env_pairs, auto cwd, auto timeout_secs) {
  return xrt_mk_job(
    al_sym("cmd"),
    label,
    log_save,
    std::vector<AlVal>{argv, env_pairs, cwd, timeout_secs}
  );
}

/// Return the first n elements of xs in order.
// local
[[nodiscard]] AlVal xrt_take_n(auto xs, int64_t n, auto acc) {
  if (al_is_null(xs) || (n <= int64_t{0})) {
    return al_reverse(acc);
  } else {
    return xrt_take_n(al_tail(xs), al_fx_sub(n, int64_t{1}), al_cons(al_head(xs), acc));
  }
}

/// Drop the first n elements of xs and return the remaining tail.
// local
[[nodiscard]] AlVal xrt_drop_n(auto xs, int64_t n) {
  if (al_is_null(xs) || (n <= int64_t{0})) {
    return xs;
  } else {
    return xrt_drop_n(al_tail(xs), al_fx_sub(n, int64_t{1}));
  }
}

/// Run build/alien-fmt --check in bounded argv batches so large shard counts never overflow sys-exec argv limits.
// local
// effects: !exec
[[nodiscard]] XrtCmdRes xrt_fmt_check_batched(auto files, auto envp, auto dir, std::string out_acc, std::string err_acc, int64_t rc_acc) {
  if (al_is_null(files)) {
    return std::make_tuple(rc_acc, out_acc, err_acc);
  } else {
    const auto batch = xrt_take_n(files, int64_t{100}, nullptr);
    const auto rest = xrt_drop_n(files, int64_t{100});
    const auto argv = al_cons("build/alien-fmt", al_cons("--check", batch));
    const auto r = xrt_as_cmd_res(al_if(al_is_null(dir), [&]() { return sh::exec_env(envp, argv, ""); }, [&]() { return sh::exec_in_dir(dir, envp, argv, ""); }));
    const auto rc2 = al_if((!(al_at_c<0>(r) == int64_t{0})), [&]() { return al_at_c<0>(r); }, [&]() { return rc_acc; });
    return xrt_fmt_check_batched(
      rest,
      envp,
      dir,
      xrt_combine_output(out_acc, al_at_c<1>(r)),
      xrt_combine_output(err_acc, al_at_c<2>(r)),
      rc2
    );
  }
}

/// Execute one tagged job; the caller owns the outer error boundary for reporting unhandled failures.
// effects: (!io !fs !exec !try)
[[nodiscard]] XrtJobRes xrt_exec_job(XrtJob job) {
  const auto kind = al_at_c<0>(job);
  const auto pay = al_at_c<3>(job);
  const auto t0 = al_sys_time_ns();
  const auto res = [&]() -> AlVal {
    if (al_eq(kind, al_sym("cmd"))) {
      const auto argv = al_at_c<0>(pay);
      const auto envp = al_at_c<1>(pay);
      const auto dir = al_at_c<2>(pay);
      const auto tsecs = al_at_c<3>(pay);
      return xrt_as_cmd_res(
        [&]() -> AlVal {
          if (al_is_null(dir) && al_is_null(tsecs)) {
            return sh::exec_env(envp, argv, "");
          } else if (al_is_null(dir)) {
            return sh::exec_timeout(tsecs, envp, argv, "");
          } else if (al_is_null(tsecs)) {
            return sh::exec_in_dir(dir, envp, argv, "");
          } else {
            const auto sh_argv = al_cons("/bin/sh", al_cons("-c", al_cons("CDPATH=; d=\"$1\"; case \"$d\" in -) d=\"./-\";; esac; cd -- \"$d\" && shift && exec -- \"$@\"", al_cons("_", al_cons(dir, argv)))));
            return sh::exec_timeout(tsecs, envp, sh_argv, "");
          }
        }()
      );
    } else if (al_eq(kind, al_sym("temp-cmd"))) {
      return xrt_temp_cmd(
        al_at_c<0>(pay),
        al_truthy(al_at_c<1>(pay)),
        al_at_c<2>(pay),
        al_at_c<3>(pay),
        al_at_c<4>(pay)
      );
    } else if (al_eq(kind, al_sym("dup-defs"))) {
      return xrt_dup_defs_check(pay);
    } else if (al_eq(kind, al_sym("stage0-map"))) {
      return xrt_stage0_map_check(pay);
    } else if (al_eq(kind, al_sym("stage0-vm"))) {
      return xrt_stage0_vm_selftest(al_at_c<0>(pay), al_at_c<1>(pay), al_at_c<2>(pay));
    } else if (al_eq(kind, al_sym("assemble-atomicity"))) {
      return xrt_assemble_atomicity_check(al_at_c<0>(pay), al_at_c<1>(pay), al_at_c<2>(pay));
    } else if (al_eq(kind, al_sym("fmt-check"))) {
      return xrt_fmt_check_batched(
        al_at_c<0>(pay),
        al_at_c<1>(pay),
        al_at_c<2>(pay),
        "",
        "",
        int64_t{0}
      );
    } else if (al_eq(kind, al_sym("verify-selftest"))) {
      return xrt_verify_summary_selftest(
        al_at_c<0>(pay),
        al_truthy(al_at_c<1>(pay)),
        al_at_c<2>(pay)
      );
    } else if (al_eq(kind, al_sym("verify-cmd"))) {
      return xrt_run_verify_cmd(
        al_at_c<0>(pay),
        al_truthy(al_at_c<1>(pay)),
        al_at_c<2>(pay),
        al_at_c<3>(pay),
        al_at_c<4>(pay)
      );
    } else if (al_eq(kind, al_sym("tcp-check"))) {
      return xrt_tcp_check(
        al_at_c<0>(pay),
        al_truthy(al_at_c<1>(pay)),
        al_at_c<2>(pay),
        al_at_c<3>(pay),
        al_at_c<4>(pay)
      );
    } else if (al_eq(kind, al_sym("ex-remote-jit"))) {
      return xrt_ex_remote_jit(
        al_at_c<0>(pay),
        al_truthy(al_at_c<1>(pay)),
        al_at_c<2>(pay),
        al_at_c<3>(pay)
      );
    } else if (al_eq(kind, al_sym("ex-tcp-actors"))) {
      return xrt_ex_tcp_actors(
        al_at_c<0>(pay),
        al_truthy(al_at_c<1>(pay)),
        al_at_c<2>(pay),
        al_at_c<3>(pay)
      );
    } else {
      return std::vector<AlVal>{
        int64_t{1},
        "",
        al_cat("alien-runner: unknown job kind: ", al_str(kind)),
      };
    }
  }();
  const auto t1 = al_sys_time_ns();
  const auto ms = al_if((t1 > t0), [&]() { return al_div((t1 - t0), int64_t{1000000}); }, [&]() { return int64_t{0}; });
  return std::make_tuple(al_at_c<0>(res), al_at_c<1>(res), al_at_c<2>(res), ms);
}

/// Execute one job spec guarded by a single-depth xa-try boundary, returning #(rc out err elapsed-ms).
// effects: (!io !fs !exec !try)
[[nodiscard]] XrtJobRes xrt_exec_job_safe(XrtJob job) {
  const auto t0 = al_sys_time_ns();
  const auto tr = al_try([=]() -> XrtJobRes {
    return xrt_exec_job(job);
  });
  if (al_eq(al_at_c<0>(tr), al_sym("ok"))) {
    return al_at_c<1>(tr);
  } else {
    const auto t1 = al_sys_time_ns();
    const auto ms = al_if((t1 > t0), [&]() { return al_div((t1 - t0), int64_t{1000000}); }, [&]() { return int64_t{0}; });
    return std::make_tuple(
      int64_t{1},
      "",
      al_cat("alien-runner: unhandled step error: ", al_str(al_at_c<1>(tr)), "\n"),
      ms
    );
  }
}

/// Run one job serially and record its output and verdict in runner state (no duration suffix on serial runs).
// effects: (!io !fs !exec !try)
[[nodiscard]] XrtState xrt_run_serial_step(XrtState st, XrtJob job) {
  const auto res = xrt_exec_job_safe(job);
  const auto comb = xrt_combine_output(al_at_c<1>(res), al_at_c<2>(res));
  return xrt_record_step(st, al_at_c<1>(job), comb, al_at_c<0>(res), "", al_at_c<2>(job));
}

/// Run a list of jobs serially in order, threading runner state.
// effects: (!io !fs !exec !try)
[[nodiscard]] XrtState xrt_run_serial_list(XrtState st, std::vector<XrtJob> jobs) {
  if (al_list_empty(jobs)) {
    return st;
  } else {
    return xrt_run_serial_list(xrt_run_serial_step(st, al_head(jobs)), al_tail(jobs));
  }
}

/// Test whether every job in jobs has kind 'cmd so the wave can delegate directly to sh/run-parallel.
[[nodiscard]] bool xrt_all_cmd_jobs_p(std::vector<XrtJob> jobs) {
  if (al_list_empty(jobs)) {
    return true;
  } else if (al_eq(al_at_c<0>(al_head(jobs)), al_sym("cmd"))) {
    return xrt_all_cmd_jobs_p(al_tail(jobs));
  } else {
    return false;
  }
}

/// Convert a list of 'cmd jobs into sh/run-parallel 5-element spec vectors #(id argv env-pairs cwd timeout-secs).
[[nodiscard]] AlVal xrt_jobs_to_sh_specs(std::vector<XrtJob> jobs, auto acc) {
  if (al_list_empty(jobs)) {
    return al_reverse(acc);
  } else {
    const auto j = al_head(jobs);
    const auto pay = al_at_c<3>(j);
    return xrt_jobs_to_sh_specs(
      al_tail(jobs),
      al_cons(std::vector<AlVal>{
        al_at_c<1>(j),
        al_at_c<0>(pay),
        al_at_c<1>(pay),
        al_at_c<2>(pay),
        al_at_c<3>(pay),
      }, acc)
    );
  }
}

/// Replay ordered subprocess results; missing or mismatched records must never turn into a passing wave.
// effects: (!io !fs !try)
[[nodiscard]] XrtState xrt_record_sh_results(XrtState st, std::vector<XrtJob> jobs, auto results) {
  if (al_list_empty(jobs)) {
    if (al_is_null(results)) {
      return st;
    } else {
      return xrt_record_step(st, "unexpected extra wave result", "", int64_t{1}, "", "");
    }
  } else {
    const auto j = al_head(jobs);
    const auto label = al_at_c<1>(j);
    const auto r = al_head(results);
    const auto st2 = [&]() -> AlVal {
      if (al_is_null(results)) {
        return xrt_record_step(
          st,
          label,
          "[FAIL] wave job produced no result\n",
          int64_t{1},
          "",
          al_at_c<2>(j)
        );
      } else if (!(al_equal(al_at_c<0>(r), label))) {
        return xrt_record_step(
          st,
          label,
          "[FAIL] wave result does not match its job\n",
          int64_t{1},
          "",
          al_at_c<2>(j)
        );
      } else {
        const auto comb = xrt_combine_output(al_at_c<2>(r), al_at_c<3>(r));
        const auto sec_str = al_cat(al_str(al_div(al_at_c<4>(r), int64_t{1000})), "s");
        return xrt_record_step(st, label, comb, al_at_c<1>(r), sec_str, al_at_c<2>(j));
      }
    }();
    return xrt_record_sh_results(st2, al_tail(jobs), al_tail(results));
  }
}

/// OS-thread worker actor loop executing heterogeneous wave jobs until receiving a nil shutdown sentinel.
// effects: (!io !fs !exec !actors !try)
[[nodiscard]] AlVal xrt_wave_worker_loop(AlPid<> parent) {
  const auto msg = al_recv();
  if (al_is_null(msg)) {
    return nullptr;
  } else {
    const auto idx = al_at_c<0>(msg);
    const auto job = al_at_c<1>(msg);
    const auto res = xrt_exec_job_safe(job);
    (void)(al_send(parent, std::vector<AlVal>{al_sym("xrt-done"), al_self(), idx, res}));
    return xrt_wave_worker_loop(parent);
  }
}

/// Tag each job with its 0-based submission index, returning (values total indexed-items).
[[nodiscard]] std::tuple<int64_t, std::vector<XrtIdxJob>> xrt_index_jobs(std::vector<XrtJob> jobs, int64_t idx, std::vector<XrtIdxJob> acc) {
  if (al_list_empty(jobs)) {
    return std::make_tuple(idx, al_reverse(acc));
  } else {
    return xrt_index_jobs(
      al_tail(jobs),
      al_fx_add(idx, int64_t{1}),
      al_cons(std::vector<AlVal>{idx, al_head(jobs)}, acc)
    );
  }
}

/// Spawn and monitor nw bounded OS-thread worker actors reporting back to parent.
// effects: (!io !fs !exec !actors !try)
[[nodiscard]] std::vector<AlPid<>> xrt_spawn_workers(AlPid<> parent, int64_t nw, std::vector<AlPid<>> acc) {
  if (nw <= int64_t{0}) {
    return acc;
  } else {
    const auto pid = al_spawn(xrt_wave_worker_loop, al_list(parent));
    (void)(al_monitor(pid));
    return xrt_spawn_workers(parent, al_fx_sub(nw, int64_t{1}), al_cons(pid, acc));
  }
}

/// Build a HAMT membership set tracking monitored worker PIDs whose DOWN notices have not yet been drained.
[[nodiscard]] XrtPidSet xrt_init_live(std::vector<AlPid<>> pids, XrtPidSet acc) {
  if (al_list_empty(pids)) {
    return acc;
  } else {
    return xrt_init_live(al_tail(pids), al_put(acc, al_head(pids), true));
  }
}

/// Dispatch one initial job to each worker actor and return (values rem-jobs pending active-map).
// effects: !actors
[[nodiscard]] std::tuple<std::vector<XrtIdxJob>, int64_t, XrtActiveMap> xrt_dispatch_init(std::vector<AlPid<>> pids, std::vector<XrtIdxJob> items, int64_t pending, XrtActiveMap active) {
  if (al_list_empty(pids) || al_list_empty(items)) {
    return std::make_tuple(items, pending, active);
  } else {
    const auto wpid = al_head(pids);
    const auto item = al_head(items);
    (void)(al_send(wpid, item));
    return xrt_dispatch_init(
      al_tail(pids),
      al_tail(items),
      al_fx_add(pending, int64_t{1}),
      al_put(active, wpid, item)
    );
  }
}

/// Synthesize failure results for queued items if every monitored worker crashes unexpectedly.
[[nodiscard]] XrtResMap xrt_fail_remaining(std::vector<XrtIdxJob> rem_items, auto reason, XrtResMap results) {
  if (al_list_empty(rem_items)) {
    return results;
  } else {
    const auto item = al_head(rem_items);
    const auto idx = al_at_c<0>(item);
    const auto err_res = std::vector<AlVal>{
      int64_t{1},
      "",
      al_cat("[FAIL] wave job wrapper died without reporting a result: ", al_str(reason), "\n"),
      int64_t{0},
    };
    return xrt_fail_remaining(al_tail(rem_items), reason, al_put(results, idx, err_res));
  }
}

/// Coordinator loop collecting OS-thread worker results and monitor DOWN notices while feeding queued jobs.
// effects: !actors
[[nodiscard]] std::tuple<XrtResMap, XrtPidSet> xrt_wave_coord_loop(std::vector<XrtIdxJob> rem_items, int64_t pending, XrtResMap results, XrtActiveMap active, XrtPidSet live) {
  if (pending <= int64_t{0}) {
    return std::make_tuple(results, live);
  } else {
    const auto ev = [&]() -> AlVal {
      const auto xar_msg = al_recv(); // recv-match
      if (al_is_vec(xar_msg) && (al_len(xar_msg) == int64_t{4}) && al_eq(al_at_c<0>(xar_msg), al_sym("xrt-done")) && true && true && true) {
        const auto wpid = al_at_c<1>(xar_msg);
        const auto idx = al_at_c<2>(xar_msg);
        const auto res = al_at_c<3>(xar_msg);
        if (al_has(live, wpid)) {
          return std::vector<AlVal>{al_sym("done"), wpid, idx, res};
        }
      }
      if (al_is_pair(xar_msg) &&
        al_eq(al_head(xar_msg), al_sym("down")) &&
        (al_is_pair(al_tail(xar_msg)) &&
          (al_is_pair(al_tail(al_tail(xar_msg))) && al_is_null(al_tail(al_tail(al_tail(xar_msg))))))) {
        const auto wpid = al_head(al_tail(xar_msg));
        const auto reason = al_head(al_tail(al_tail(xar_msg)));
        if (al_has(live, wpid)) {
          return std::vector<AlVal>{al_sym("down"), wpid, reason};
        }
      }
      return nullptr;
    }();
    if (al_eq(al_at_c<0>(ev), al_sym("done"))) {
      const auto wpid = al_at_c<1>(ev);
      const auto idx = al_at_c<2>(ev);
      const auto res = al_at_c<3>(ev);
      const auto results1 = al_put(results, idx, res);
      const auto active1 = al_if(al_has(active, wpid), [&]() { return al_del(active, wpid); }, [&]() { return active; });
      if (al_list_empty(rem_items)) {
        (void)(al_send(wpid, nullptr));
        return xrt_wave_coord_loop({}, al_fx_sub(pending, int64_t{1}), results1, active1, live);
      } else {
        const auto nxt = al_head(rem_items);
        (void)(al_send(wpid, nxt));
        return xrt_wave_coord_loop(
          al_tail(rem_items),
          pending,
          results1,
          al_put(active1, wpid, nxt),
          live
        );
      }
    } else {
      const auto wpid = al_at_c<1>(ev);
      const auto reason = al_at_c<2>(ev);
      const auto live1 = al_del(live, wpid);
      if (!(al_has(active, wpid))) {
        return xrt_wave_coord_loop(rem_items, pending, results, active, live1);
      } else {
        const auto item = al_get(active, wpid);
        const auto idx = al_at_c<0>(item);
        const auto err_res = std::vector<AlVal>{
          int64_t{1},
          "",
          al_cat("[FAIL] wave job wrapper died without reporting a result: ", al_str(reason), "\n"),
          int64_t{0},
        };
        const auto results1 = al_put(results, idx, err_res);
        const auto active1 = al_del(active, wpid);
        const auto pending1 = al_fx_sub(pending, int64_t{1});
        if ((pending1 <= int64_t{0}) && al_is_pair(rem_items)) {
          return std::make_tuple(xrt_fail_remaining(rem_items, reason, results1), live1);
        } else {
          return xrt_wave_coord_loop(rem_items, pending1, results1, active1, live1);
        }
      }
    }
  }
}

/// Drain remaining worker monitor DOWN notices so none leak into subsequent wave calls.
// effects: !actors
[[nodiscard]] AlVal xrt_drain_downs(XrtPidSet live) {
  if (al_len(live) <= int64_t{0}) {
    return nullptr;
  } else {
    const auto wpid = [&]() -> AlVal {
      const auto xar_msg = al_recv(); // recv-match
      if (al_is_pair(xar_msg) &&
        al_eq(al_head(xar_msg), al_sym("down")) &&
        (al_is_pair(al_tail(xar_msg)) &&
          (al_is_pair(al_tail(al_tail(xar_msg))) && al_is_null(al_tail(al_tail(al_tail(xar_msg))))))) {
        const auto p = al_head(al_tail(xar_msg));
        if (al_has(live, p)) {
          return p;
        }
      }
      return nullptr;
    }();
    return xrt_drain_downs(al_del(live, wpid));
  }
}

/// Replay indexed actor-pool results 0..total-1 in deterministic submission order into runner state.
// effects: (!io !fs !try)
[[nodiscard]] XrtState xrt_record_actor_results(XrtState st, std::vector<XrtJob> jobs, int64_t idx, XrtResMap results) {
  if (al_list_empty(jobs)) {
    return st;
  } else {
    const auto j = al_head(jobs);
    const auto raw = al_if(al_has(results, idx), [&]() { return al_get(results, idx); }, [&]() { return nullptr; });
    const auto r = al_if((!al_is_null(raw)), [&]() { return raw; }, [&]() { return std::vector<AlVal>{int64_t{1}, "", "[FAIL] wave job produced no result\n", int64_t{0}}; });
    const auto comb = xrt_combine_output(al_at_c<1>(r), al_at_c<2>(r));
    const auto sec_str = al_cat(al_str(al_div(al_at_c<3>(r), int64_t{1000})), "s");
    const auto st2 = xrt_record_step(st, al_at_c<1>(j), comb, al_at_c<0>(r), sec_str, al_at_c<2>(j));
    return xrt_record_actor_results(st2, al_tail(jobs), al_fx_add(idx, int64_t{1}), results);
  }
}

/// Clamp a wave worker count to 1..64 so high -j values are not artificially capped to 16 on Wave 1.
[[nodiscard]] int64_t xrt_clamp_wave_jobs(auto n) {
  if (!al_is_int(n)) {
    return int64_t{1};
  } else if (n < int64_t{1}) {
    return int64_t{1};
  } else if (n > int64_t{64}) {
    return int64_t{64};
  } else {
    return al_narrow<int64_t>(n);
  }
}

/// Identify known multi-second Wave 1 and example jobs so LPT scheduling dispatches them first to minimize straggler tails.
// local
[[nodiscard]] bool xrt_heavy_job_p(std::string label) {
  return (al_equal(label, "air-m6-selfhost") ||
    al_equal(label, "air-m4b-selftest") ||
    al_equal(label, "air-m5b-selftest") ||
    al_equal(label, "alien-fmt --check") ||
    al_equal(label, "alien-ir-verify --self-test") ||
    al_equal(label, "cli-flag-handling") ||
    al_equal(label, "air-m3-selftest") ||
    al_equal(label, "air-m4b-jit-selftest") ||
    al_equal(label, "air-m6-features") ||
    al_equal(label, "alien-s-selftest") ||
    al_equal(label, "alien-s-num-selftest") ||
    al_equal(label, "sync-doc-links --check") ||
    al_equal(label, "stage0_vm --self-test") ||
    al_equal(label, "alien-opt --self-test") ||
    al_equal(label, "alien-render --self-test") ||
    al_equal(label, "alien-verify --self-test") ||
    al_equal(label, "run_sanitizers_test") ||
    al_equal(label, "fuzz_opt_parity (bounded)") ||
    al_equal(label, "p12-typefacts") ||
    al_equal(label, "example: remote_jit_tcp.aln") ||
    al_equal(label, "example: macros_demo.aln") ||
    al_equal(label, "example: tcp_actors.aln"));
}

/// Partition indexed wave items into heavy-first LPT dispatch order while keeping original 0-based indices for deterministic replay.
// local
[[nodiscard]] std::vector<XrtIdxJob> xrt_prioritize_items(std::vector<XrtIdxJob> items, std::vector<XrtIdxJob> heavy, std::vector<XrtIdxJob> light) {
  if (al_list_empty(items)) {
    return al_append(al_reverse(heavy), al_reverse(light));
  } else {
    const auto it = al_head(items);
    const auto lbl = al_at_c<1>(al_at_c<1>(it));
    if (xrt_heavy_job_p(lbl)) {
      return xrt_prioritize_items(al_tail(items), al_cons(it, heavy), light);
    } else {
      return xrt_prioritize_items(al_tail(items), heavy, al_cons(it, light));
    }
  }
}

/// Execute a wave of jobs using the monitored OS-thread actor pool with LPT dispatch and deterministic submission-order replay.
// effects: (!io !fs !exec !actors !try)
[[nodiscard]] XrtState xrt_run_wave_actors(XrtState st, auto max_jobs, std::vector<XrtJob> jobs) {
  if (al_list_empty(jobs)) {
    return st;
  } else {
    const auto mj = xrt_clamp_wave_jobs(max_jobs);
    const auto [total, items] = xrt_index_jobs(jobs, int64_t{0}, {});
    const auto dispatch_items = xrt_prioritize_items(items, {}, {});
    const auto nw = al_if((mj < total), [&]() { return mj; }, [&]() { return total; });
    const auto pids = xrt_spawn_workers(al_self(), nw, {});
    const auto live0 = xrt_init_live(pids, {});
    const auto [rem, pend, active] = xrt_dispatch_init(pids, dispatch_items, int64_t{0}, {});
    const auto [res_map, live_rem] = xrt_wave_coord_loop(rem, pend, {}, active, live0);
    [[maybe_unused]] const auto _drain = xrt_drain_downs(live_rem);
    return xrt_record_actor_results(st, jobs, int64_t{0}, res_map);
  }
}

/// Execute a wave of jobs with bounded concurrency (delegating pure-cmd waves to sh/run-parallel).
// effects: (!io !fs !exec !actors !try)
[[nodiscard]] XrtState xrt_run_wave(XrtState st, auto max_jobs, std::vector<XrtJob> jobs) {
  if (al_list_empty(jobs)) {
    return st;
  } else if (xrt_all_cmd_jobs_p(jobs)) {
    const auto mj = xrt_cap16(al_if(al_is_int(max_jobs), [&]() { return max_jobs; }, [&]() { return int64_t{1}; }));
    const auto specs = xrt_jobs_to_sh_specs(jobs, nullptr);
    const auto results = sh::run_parallel(mj, specs);
    return xrt_record_sh_results(st, jobs, results);
  } else {
    return xrt_run_wave_actors(st, max_jobs, jobs);
  }
}

/// Collect xa_*.aln files from tool shard subdirectories under tools/ (excluding cli, scripts, bootstrap, ci).
// local
// effects: !fs-ro
[[nodiscard]] AlVal xrt_tool_shard_files_loop(auto repo_root, auto tools_abs, auto entries, auto acc) {
  if (al_is_null(entries)) {
    return acc;
  } else {
    const auto e = al_head(entries);
    if (al_equal(e, ".") ||
      al_equal(e, "..") ||
      al_truthy(s::starts_with(e, ".")) ||
      al_equal(e, "cli") ||
      al_equal(e, "scripts") ||
      al_equal(e, "bootstrap") ||
      al_equal(e, "ci")) {
      return xrt_tool_shard_files_loop(repo_root, tools_abs, al_tail(entries), acc);
    } else {
      const auto sub_abs = sh::path_join(tools_abs, e);
      if (al_truthy(sh::dir_p(sub_abs))) {
        const auto rel_dir = al_cat("tools/", e);
        return xrt_tool_shard_files_loop(
          repo_root,
          tools_abs,
          al_tail(entries),
          al_append(acc, xrt_list_matching_files(repo_root, rel_dir, "xa_", ".aln", nullptr))
        );
      } else {
        return xrt_tool_shard_files_loop(repo_root, tools_abs, al_tail(entries), acc);
      }
    }
  }
}

/// Discover all xa_*.aln tool shard files across tools/<subdir>/ (excluding tools/cli/).
// local
// effects: !fs-ro
[[nodiscard]] AlVal xrt_tool_shard_files(auto repo_root) {
  const auto tools_abs = sh::path_join(repo_root, "tools");
  if (!al_truthy(sh::dir_p(tools_abs))) {
    return nullptr;
  } else {
    return xrt_tool_shard_files_loop(
      repo_root,
      tools_abs,
      s::sort_strings(sys_readdir(tools_abs)),
      nullptr
    );
  }
}

/// Collect all source files checked by alien-fmt --check (excluding the generated src/xa_compiler_all.aln). The
/// stack pillar lib dirs and tool entrypoints listed here are already formatter-clean; lib/dw is not yet.
// effects: !fs-ro
[[nodiscard]] AlVal xrt_fmt_check_files(auto repo_root) {
  const auto src_fs = xrt_list_matching_files(repo_root, "src", "xa_", ".aln", "xa_compiler_all.aln");
  const auto tool_fs = xrt_list_matching_files(repo_root, "tools", "xa_", ".aln", nullptr);
  const auto tool_shard_fs = xrt_tool_shard_files(repo_root);
  const auto tool_main_fs = al_list(
    "tools/cli/xa_compiler_main.aln",
    "tools/mvc/alien_mvc.aln",
    "tools/ml/alien_serve.aln",
    "tools/os_lean_extract.aln"
  );
  const auto lib_fs = xrt_list_matching_files(repo_root, "lib", "", ".aln", nullptr);
  const auto ml_fs = xrt_list_matching_files(repo_root, "lib/ml", "", ".aln", nullptr);
  const auto pillar_fs = al_append(al_append(al_append(al_append(xrt_list_matching_files(repo_root, "lib/db", "", ".aln", nullptr), xrt_list_matching_files(repo_root, "lib/mvc", "", ".aln", nullptr)), xrt_list_matching_files(repo_root, "lib/web", "", ".aln", nullptr)), xrt_list_matching_files(repo_root, "lib/browser", "", ".aln", nullptr)), xrt_list_matching_files(repo_root, "lib/touch", "", ".aln", nullptr));
  const auto ex_fs = xrt_list_matching_files(repo_root, "examples", "", ".aln", nullptr);
  const auto bench_fs = exp_manifest::xrt_fmt_check_bench_files();
  const auto script_fs = xrt_list_matching_files(repo_root, "tools/scripts", "", ".aln", nullptr);
  const auto test_fs = exp_manifest::xrt_fmt_check_test_files();
  return al_append(al_append(al_append(al_append(al_append(al_append(al_append(al_append(al_append(al_append(src_fs, tool_fs), tool_shard_fs), tool_main_fs), lib_fs), ml_fs), pillar_fs), ex_fs), bench_fs), script_fs), test_fs);
}

/// Turn pure library rows into ordinary runner command jobs, keeping submission order.
// local
[[nodiscard]] std::vector<XrtJob> xrt_lib_cmd_jobs(std::string repo, auto env_pairs, auto cwd, std::vector<exp_manifest::Xrtlibjobspec> specs, std::vector<XrtJob> acc) {
  if (al_list_empty(specs)) {
    return al_reverse(acc);
  } else {
    const auto spec = al_head(specs);
    const auto job = xrt_cmd_job(
      al_at_c<0>(spec),
      "",
      xrt_aln_script(repo, al_at_c<1>(spec), al_at_c<2>(spec)),
      env_pairs,
      cwd,
      nullptr
    );
    return xrt_lib_cmd_jobs(repo, env_pairs, cwd, al_tail(specs), al_cons(job, acc));
  }
}

/// Add the library compression gates after the regular test wave.
[[nodiscard]] AlVal xrt_compression_jobs(auto cfg) {
  const auto repo = al_get(cfg, "repo");
  const auto wd = al_if(al_truthy(al_get(cfg, "need-cd")), [&]() { return repo; }, [&]() { return nullptr; });
  const auto env = al_list(al_cons("PATH", al_get(cfg, "script-path")));
  return xrt_lib_cmd_jobs(repo, env, wd, exp_manifest::xrt_compression_manifest(), {});
}

/// Adds P10-MT1/P11-MT1 multi-target ML and P12-C3 wasm32 optimization checks.
[[nodiscard]] AlVal xrt_mt_ml_jobs(auto cfg) {
  const auto repo = al_get(cfg, "repo");
  const auto wd = al_if(al_truthy(al_get(cfg, "need-cd")), [&]() { return repo; }, [&]() { return nullptr; });
  const auto env = al_list(al_cons("PATH", al_get(cfg, "script-path")));
  return al_list(
    xrt_cmd_job(
      "p10-mt-apple-android-ml",
      "",
      xrt_aln_script(repo, "tests/multi_target/p10_mt_apple_android_ml_test.aln", nullptr),
      env,
      wd,
      int64_t{300}
    ),
    xrt_cmd_job(
      "p11-mt-gpu-fp16-wasm",
      "",
      xrt_aln_script(repo, "tests/multi_target/p11_mt_gpu_fp16_wasm_test.aln", nullptr),
      env,
      wd,
      int64_t{300}
    ),
    xrt_cmd_job(
      "p12-wasm32-opt-w2",
      "",
      xrt_aln_script(repo, "tests/multi_target/p12_wasm32_opt_w2_test.aln", nullptr),
      env,
      wd,
      int64_t{120}
    ),
    xrt_cmd_job(
      "p2b-wasm-diet-speed",
      "",
      xrt_aln_script(repo, "tests/multi_target/p2b_wasm_diet_speed_test.aln", nullptr),
      env,
      wd,
      int64_t{120}
    ),
    xrt_cmd_job(
      "p3-wasm-cfg-loop",
      "",
      xrt_aln_script(repo, "tests/multi_target/p3_wasm_cfg_loop_test.aln", nullptr),
      env,
      wd,
      int64_t{120}
    ),
    xrt_cmd_job(
      "p4-wasm-quotes-dwarf",
      "",
      xrt_aln_script(repo, "tests/multi_target/p4_wasm_quotes_dwarf_test.aln", nullptr),
      env,
      wd,
      int64_t{120}
    ),
    xrt_cmd_job(
      "p5-wasm-par-size",
      "",
      xrt_aln_script(repo, "tests/multi_target/p5_wasm_par_size_test.aln", nullptr),
      env,
      wd,
      int64_t{120}
    ),
    xrt_cmd_job(
      "p6-wasm-exact-liveness-size",
      "",
      xrt_aln_script(repo, "tests/multi_target/p6_wasm_exact_liveness_size_test.aln", nullptr),
      env,
      wd,
      int64_t{120}
    ),
    xrt_cmd_job(
      "p7-wasm-loadx-memlim",
      "",
      xrt_aln_script(repo, "tests/multi_target/p7_wasm_loadx_memlim_test.aln", nullptr),
      env,
      wd,
      int64_t{120}
    ),
    xrt_cmd_job(
      "wasm32-rt-diet",
      "",
      xrt_aln_script(repo, "tests/multi_target/wasm32_rt_diet_test.aln", nullptr),
      env,
      wd,
      int64_t{180}
    ),
    xrt_cmd_job(
      "wasm32-codegen-opt",
      "",
      xrt_aln_script(repo, "tests/multi_target/wasm32_codegen_opt_test.aln", nullptr),
      env,
      wd,
      int64_t{180}
    ),
    xrt_cmd_job(
      "wasm32-simd-2x128",
      "",
      xrt_aln_script(repo, "tests/multi_target/wasm32_simd_2x128_test.aln", nullptr),
      env,
      wd,
      int64_t{300}
    ),
    xrt_cmd_job(
      "native-elf-diet",
      "",
      xrt_aln_script(repo, "tests/multi_target/native_elf_diet_test.aln", nullptr),
      env,
      wd,
      int64_t{180}
    ),
    xrt_cmd_job(
      "wasm32-serial-par-r6",
      "",
      xrt_aln_script(repo, "tests/multi_target/wasm32_serial_par_r6_test.aln", nullptr),
      env,
      wd,
      int64_t{180}
    ),
    xrt_cmd_job(
      "r2-r3-crc32-adler32",
      "",
      xrt_aln_script(repo, "tests/multi_target/r2_r3_crc32_adler32_test.aln", nullptr),
      env,
      wd,
      int64_t{180}
    ),
    xrt_cmd_job(
      "w13a-csp-targets",
      "",
      xrt_aln_script(repo, "tests/multi_target/w13a_csp_targets_test.aln", nullptr),
      env,
      wd,
      int64_t{300}
    ),
    xrt_cmd_job(
      "a64-neon-autovec",
      "",
      xrt_aln_script(repo, "tests/multi_target/a64_neon_autovec_test.aln", nullptr),
      env,
      wd,
      int64_t{300}
    ),
    xrt_cmd_job(
      "a64-scalar-codegen",
      "",
      xrt_aln_script(repo, "tests/multi_target/a64_scalar_codegen_test.aln", nullptr),
      env,
      wd,
      int64_t{300}
    ),
    xrt_cmd_job(
      "a64-branch-mulovf-pairing",
      "",
      xrt_aln_script(repo, "tests/multi_target/a64_branch_mulovf_pairing_test.aln", nullptr),
      env,
      wd,
      int64_t{300}
    ),
    xrt_cmd_job(
      "a64-wasm32-codegen-opt",
      "",
      xrt_aln_script(repo, "tests/multi_target/a64_wasm32_codegen_opt_test.aln", nullptr),
      env,
      wd,
      int64_t{300}
    ),
    xrt_cmd_job(
      "r1-u8-vec-word-copy-fill",
      "",
      xrt_aln_script(repo, "tests/multi_target/r1_u8_vec_word_copy_fill_test.aln", nullptr),
      env,
      wd,
      int64_t{180}
    ),
    xrt_cmd_job(
      "gc-los-nonmoving",
      "",
      xrt_aln_script(repo, "tests/multi_target/gc_los_nonmoving_test.aln", nullptr),
      env,
      wd,
      int64_t{180}
    ),
    xrt_cmd_job(
      "rt-hamt-str-perf",
      "",
      xrt_aln_script(repo, "tests/multi_target/rt_hamt_str_perf_test.aln", nullptr),
      env,
      wd,
      int64_t{180}
    ),
    xrt_cmd_job(
      "rt-gc-num-perf",
      "",
      xrt_aln_script(repo, "tests/multi_target/rt_gc_num_perf_test.aln", nullptr),
      env,
      wd,
      int64_t{180}
    ),
    xrt_cmd_job(
      "rt-scan-strbuf-gc-fastpath",
      "",
      xrt_aln_script(repo, "tests/multi_target/rt_scan_strbuf_gc_fastpath_test.aln", nullptr),
      env,
      wd,
      int64_t{180}
    ),
    xrt_cmd_job(
      "rt-gc-hamt-pvec-speed",
      "",
      xrt_aln_script(repo, "tests/multi_target/rt_gc_hamt_pvec_speed_test.aln", nullptr),
      env,
      wd,
      int64_t{180}
    ),
    xrt_cmd_job(
      "r2-ext-bytes",
      "",
      xrt_aln_script(repo, "tests/multi_target/r2_ext_bytes_test.aln", nullptr),
      env,
      wd,
      int64_t{180}
    ),
    xrt_cmd_job(
      "lib-bss-gc-cap",
      "",
      xrt_aln_script(repo, "tests/multi_target/lib_bss_gc_cap_test.aln", nullptr),
      env,
      wd,
      int64_t{180}
    ),
    xrt_cmd_job(
      "p5-a64-leaf-export",
      "",
      xrt_aln_script(repo, "tests/multi_target/p5_a64_leaf_export_test.aln", nullptr),
      env,
      wd,
      int64_t{180}
    ),
    xrt_cmd_job(
      "p7-leaf-export-parity",
      "",
      xrt_aln_script(repo, "tests/multi_target/p7_leaf_export_parity_test.aln", nullptr),
      env,
      wd,
      int64_t{180}
    ),
    xrt_cmd_job(
      "leaf-cabi",
      "",
      xrt_aln_script(repo, "tests/multi_target/leaf_cabi_test.aln", nullptr),
      env,
      wd,
      int64_t{180}
    ),
    xrt_cmd_job(
      "export-c-zerocopy-cstr",
      "",
      xrt_aln_script(repo, "tests/multi_target/export_c_zerocopy_cstr_test.aln", nullptr),
      env,
      wd,
      int64_t{180}
    ),
    xrt_cmd_job(
      "export-c-mut-bytes",
      "",
      xrt_aln_script(repo, "tests/multi_target/export_c_mut_bytes_test.aln", nullptr),
      env,
      wd,
      int64_t{180}
    ),
    xrt_cmd_job(
      "lib-thread-trim",
      "",
      xrt_aln_script(repo, "tests/multi_target/lib_thread_trim_test.aln", nullptr),
      env,
      wd,
      int64_t{180}
    ),
    xrt_cmd_job(
      "a64-os-size-and-tramp",
      "",
      xrt_aln_script(repo, "tests/multi_target/a64_os_size_and_tramp_test.aln", nullptr),
      env,
      wd,
      int64_t{180}
    ),
    xrt_cmd_job(
      "alien-s-freestanding-core",
      "",
      xrt_aln_script(repo, "tests/multi_target/alien_s_freestanding_core_test.aln", nullptr),
      env,
      wd,
      int64_t{180}
    ),
    xrt_cmd_job(
      "alien-s-freestanding-e2e",
      "",
      xrt_aln_script(repo, "tests/multi_target/alien_s_freestanding_e2e_test.aln", nullptr),
      env,
      wd,
      int64_t{180}
    ),
    xrt_cmd_job(
      "lib-cold-attach-syscall",
      "",
      xrt_aln_script(repo, "tests/multi_target/lib_cold_attach_syscall_test.aln", nullptr),
      env,
      wd,
      int64_t{180}
    ),
    xrt_cmd_job(
      "lib-tc-r15-borrow",
      "",
      xrt_aln_script(repo, "tests/multi_target/lib_tc_r15_borrow_test.aln", nullptr),
      env,
      wd,
      int64_t{180}
    )
  );
}

/// Build Wave 1 DWARF debug-info and compiler-maturation jobs in deterministic order.
// local
[[nodiscard]] AlVal xrt_wave1_dwarf_jobs(auto repo, auto need_cd, auto env_s) {
  return al_list(
    xrt_mk_job(
      al_sym("temp-cmd"),
      "dwarf-debuginfo (-g)",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "dwarf",
        xrt_aln_script(repo, "tests/dwarf_debuginfo_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "p3-dwarf-a64-macho (-g)",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "p3dwarf",
        xrt_aln_script(repo, "tests/compiler/p3_dwarf_a64_macho_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "p4-dwarf-locals-inlined (-g)",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "p4dwarf",
        xrt_aln_script(repo, "tests/compiler/p4_dwarf_locals_inlined_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "p5-high-arity-leaf-inline",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "p5arity",
        xrt_aln_script(repo, "tests/compiler/p5_high_arity_leaf_inline_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "p6-a64-x64-ovf-mv",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "p6ovfmv",
        xrt_aln_script(repo, "tests/compiler/p6_a64_x64_ovf_mv_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "p5-dwarf-10target-structs (-g)",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "p5dwarf",
        xrt_aln_script(repo, "tests/compiler/p5_dwarf_10target_structs_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "p6-dwarf-param-ffi-cfi (-g)",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "p6dwarf",
        xrt_aln_script(repo, "tests/compiler/p6_dwarf_param_ffi_cfi_test.aln", nullptr),
        env_s,
      }
    )
  );
}

/// Build Wave 1 core, actor, TLS, Alien-S, and AIR selftest jobs in deterministic order.
// local
[[nodiscard]] AlVal xrt_wave1_core_jobs(auto repo, auto need_cd, auto wd, auto self_exe, auto script_path, auto env_s, auto env_m5b) {
  return al_append(xrt_wave1_dwarf_jobs(repo, need_cd, env_s), al_list(
    xrt_cmd_job(
      "alien-runner summary-selftest",
      "",
      XrtStrList{self_exe, "summary-selftest"},
      al_list(al_cons("PATH", script_path), al_cons("ALIEN_TEST_JOBS", nullptr)),
      wd,
      nullptr
    ),
    xrt_mk_job(
      al_sym("verify-selftest"),
      "run_verify --summary-selftest",
      "",
      std::vector<AlVal>{repo, need_cd, script_path}
    ),
    xrt_mk_job(al_sym("dup-defs"), "no-duplicate-toplevel-defs", "", repo),
    xrt_cmd_job(
      "cli-flag-handling",
      "",
      xrt_aln_script(repo, "tests/t2_cli_flags.aln", nullptr),
      env_s,
      wd,
      nullptr
    ),
    xrt_mk_job(
      al_sym("tcp-check"),
      "tcp-wire-and-mailbox-cap",
      "",
      std::vector<AlVal>{repo, need_cd, script_path, "wire", "x86-64"}
    ),
    xrt_mk_job(
      al_sym("tcp-check"),
      "tcp-wire-and-mailbox-cap (aarch64)",
      "",
      std::vector<AlVal>{repo, need_cd, script_path, "wire", "aarch64"}
    ),
    xrt_mk_job(
      al_sym("tcp-check"),
      "tcp-handshake-negative-auth",
      "",
      std::vector<AlVal>{repo, need_cd, script_path, "auth", "x86-64"}
    ),
    xrt_mk_job(
      al_sym("tcp-check"),
      "tcp-handshake-negative-auth (aarch64)",
      "",
      std::vector<AlVal>{repo, need_cd, script_path, "auth", "aarch64"}
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "actor-oom-isolation",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "actoom",
        xrt_aln_script(repo, "tests/act2_oom_check.aln", nullptr),
        al_list(al_cons("PATH", script_path), al_cons("TARGET", "x86-64")),
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "actor-oom-isolation (aarch64)",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "actoom",
        xrt_aln_script(repo, "tests/act2_oom_check.aln", nullptr),
        al_list(al_cons("PATH", script_path), al_cons("TARGET", "aarch64")),
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "tls-layout-sandbox",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "tlschk",
        xrt_aln_script(repo, "tests/rt3_tls_check.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "alien-s-selftest",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "alien-s",
        xrt_aln_script(repo, "tests/run_alien_s_selftest.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "alien-s-s2-mmio-test",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "alien-s-mmio",
        xrt_aln_script(repo, "tests/run_alien_s_s2_mmio_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "alien-s-s2-atomics-test",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "alien-s-atomics",
        xrt_aln_script(repo, "tests/run_alien_s_s2_atomics_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_cmd_job(
      "alien-s-num-selftest",
      "",
      xrt_aln_script(
        repo,
        "tests/run_alien_s_num_selftest.aln",
        al_list("--use-compiler", "build/alien-compiler")
      ),
      env_s,
      wd,
      nullptr
    ),
    xrt_cmd_job(
      "alien-s-lean-extract",
      "",
      xrt_aln_script(repo, "tests/run_alien_s_lean_extract_test.aln", nullptr),
      env_s,
      wd,
      int64_t{180}
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "air-selftest",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "air-st",
        xrt_aln_script(repo, "tests/run_air_selftest.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "air-m1-selftest",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "air-m1",
        xrt_aln_script(repo, "tests/run_air_m1_selftest.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "air-m2-selftest",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "air-m2",
        xrt_aln_script(repo, "tests/run_air_m2_selftest.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "air-m3-selftest",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "air-m3",
        xrt_aln_script(repo, "tests/run_air_m3_selftest.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "air-m4b-selftest",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "air-m4b",
        xrt_aln_script(repo, "tests/run_air_m4b_selftest.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "air-m4b-jit-selftest",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "air-m4b-jit",
        xrt_aln_script(repo, "tests/run_air_m4b_jit_selftest.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "air-m5a-selftest",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "air-m5a",
        xrt_aln_script(repo, "tests/run_air_m5a_selftest.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "air-m5b-selftest",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "air-m5b",
        xrt_aln_script(repo, "tests/run_air_m5b_selftest.aln", nullptr),
        env_m5b,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "air-m6-features",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "air-m6f",
        xrt_aln_script(repo, "tests/air_m6_features_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "air-m6-selfhost",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "air-m6s",
        xrt_aln_script(repo, "tests/air_m6_selfhost.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "p10-autovec-v3",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "p10-autovec-v3",
        xrt_aln_script(repo, "tests/compiler/p10_autovec_v3_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "p10-phi-clo-sroa",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "p10pcs",
        xrt_aln_script(repo, "tests/compiler/p10_phi_clo_sroa_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "p11-ipa-ret-sroa",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "p11ipa",
        xrt_aln_script(repo, "tests/compiler/p11_ipa_ret_sroa_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "p11-autovec-v4-wasm-simd",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "p11-autovec-v4",
        xrt_aln_script(repo, "tests/compiler/p11_autovec_v4_wasm_simd_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "p11-ra-loop-opt",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "p11rlo",
        xrt_aln_script(repo, "tests/compiler/p11_ra_loop_opt_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "p13-slp-divsqrt",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "p13sds",
        xrt_aln_script(repo, "tests/compiler/p13_slp_divsqrt_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "r16-f64vec-raw-entries",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "r16fre",
        xrt_aln_script(repo, "tests/compiler/r16_f64vec_raw_entries_airl_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "p13-simd-lane-emul",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "p13sle",
        xrt_aln_script(repo, "tests/compiler/p13_simd_lane_emul_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "x64-sib-vec",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "x64sibvec",
        xrt_aln_script(repo, "tests/compiler/x64_sib_vec_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "avx2-v4f64",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "avx2v4f64",
        xrt_aln_script(repo, "tests/compiler/avx2_v4f64_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "w13-x64-edge-table",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "w13edge",
        xrt_aln_script(repo, "tests/compiler/w13_x64_edge_table_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "avx2-wide-map",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "avx2wide",
        xrt_aln_script(repo, "tests/compiler/avx2_wide_map_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "w13a-a64-cold-call",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "w13acsp",
        xrt_aln_script(repo, "tests/compiler/w13a_a64_cold_call_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "w13c-wproof-airl",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "w13cwp",
        xrt_aln_script(repo, "tests/compiler/w13c_wproof_airl_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "w13c-abi-entry",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "w13cae",
        xrt_aln_script(repo, "tests/compiler/w13c_abi_entry_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "w13d-sdot",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "w13dsdot",
        xrt_aln_script(repo, "tests/compiler/w13d_sdot_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "w13d-builtins",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "w13dbi",
        xrt_aln_script(repo, "tests/compiler/w13d_builtins_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "w13d-contract",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "w13dfpc",
        xrt_aln_script(repo, "tests/compiler/w13d_contract_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "w13d-fpre-verify",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "w13dfpre",
        xrt_aln_script(repo, "tests/compiler/w13d_fpre_verify_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "p2-rt-shake",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "p2rtshake",
        xrt_aln_script(repo, "tests/compiler/p2_rt_shake_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "p2b-compile-speed-quote",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "p2bcsq",
        xrt_aln_script(repo, "tests/compiler/p2b_compile_speed_quote_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "p2b-native-diet",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "p2bdiet",
        xrt_aln_script(repo, "tests/compiler/p2b_native_diet_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "p3-a64-static-quote",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "p3a64qs",
        xrt_aln_script(repo, "tests/compiler/p3_a64_static_quote_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "w13b-layout-sites",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "w13bsite",
        xrt_aln_script(repo, "tests/compiler/w13b_layout_sites_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "w13b-mv-f64-abi",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "w13bmv",
        xrt_aln_script(repo, "tests/multi_target/w13b_mv_f64_abi_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "p12-typefacts",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "p12tf",
        xrt_aln_script(repo, "tests/compiler/p12_typefacts_debug_compat_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "p12-scalar-fp-los",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "p12sfl",
        xrt_aln_script(repo, "tests/compiler/p12_scalar_fp_los_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "p12-compile-speed-inliner",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "p12csi",
        xrt_aln_script(repo, "tests/compiler/p12_compile_speed_inliner_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "mt6-licm-remat",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "mt6lr",
        xrt_aln_script(repo, "tests/compiler/mt6_licm_remat_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "p8-struct-inline",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "p8si",
        xrt_aln_script(repo, "tests/compiler/p8_struct_inline_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "p9-sroa-inline",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "p9si",
        xrt_aln_script(repo, "tests/compiler/p9_sroa_inline_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "r16-fbip-if-join-airl",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "r16fbip",
        xrt_aln_script(repo, "tests/compiler/r16_fbip_if_join_airl_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "t14-vecn-bce-airl",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "t14bce",
        xrt_aln_script(repo, "tests/compiler/t14_vecn_bce_airl_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "t18c-fbip-join-airl",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "t18cfb",
        xrt_aln_script(repo, "tests/compiler/t18c_fbip_join_airl_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "t21c-bce-airl",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "t21cbce",
        xrt_aln_script(repo, "tests/compiler/t21c_bce_airl_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "p8-loop-opt",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "p8lo",
        xrt_aln_script(repo, "tests/compiler/p8_loop_opt_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "p9-loop-v2",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "p9lv2",
        xrt_aln_script(repo, "tests/compiler/p9_loop_v2_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "r16-bce-window-airl",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "r16bw",
        xrt_aln_script(repo, "tests/compiler/r16_bce_window_airl_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "u8-vec-blit-2d",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "u8blit2d",
        xrt_aln_script(repo, "tests/compiler/u8_vec_blit_2d_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "bytes-find-html-special",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "htmlspc",
        xrt_aln_script(repo, "tests/compiler/bytes_find_html_special_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "p3-par-o2-a64-xao",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "p3t4",
        xrt_aln_script(repo, "tests/compiler/p3_par_o2_a64_xao_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "p4-modcache-macho",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "p4t3",
        xrt_aln_script(repo, "tests/compiler/p4_modcache_macho_test.aln", nullptr),
        env_s,
      }
    )
  ));
}

/// Build Wave 1 tail compiler hardening and microarchitecture verification jobs in deterministic order.
// local
[[nodiscard]] AlVal xrt_wave1_core_tail_jobs(auto repo, auto need_cd, auto env_s) {
  return al_list(
    xrt_mk_job(
      al_sym("temp-cmd"),
      "p5-diag-macro-link",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "p5t4",
        xrt_aln_script(repo, "tests/compiler/p5_diag_macro_link_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "p6-warn-zero-waiver-xao-dbg",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "p6t4",
        xrt_aln_script(repo, "tests/compiler/p6_warn_zero_waiver_xao_dbg_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "p7-alien-link-dbg-parity",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "p7t3",
        xrt_aln_script(repo, "tests/multi_target/p7_alien_link_dbg_parity_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "p7-headroom-warn-unreach",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "p7t4",
        xrt_aln_script(repo, "tests/compiler/p7_headroom_warn_unreach_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "m8-opt-diff-fuzz",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "m8t2",
        xrt_aln_script(repo, "tests/compiler/m8_opt_diff_fuzz_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "m8-irv-parity-wasm",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "m8t1",
        xrt_aln_script(repo, "tests/compiler/m8_irv_parity_wasm_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "m8-xao-wasm-stack-warn",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "m8t3",
        xrt_aln_script(repo, "tests/multi_target/m8_xao_wasm_stack_warn_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "cache-conc-elf-parity",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "ccelf",
        xrt_aln_script(
          repo,
          "tests/multi_target/cache_concurrency_elf_parity_test.aln",
          nullptr
        ),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "p9-a64-lib-simd-ffi",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "p9a64lib",
        xrt_aln_script(repo, "tests/multi_target/p9_a64_lib_simd_ffi_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "p9-wasm-frame-f64-acr-obj",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "p9t1",
        xrt_aln_script(repo, "tests/multi_target/p9_wasm_frame_f64_acr_obj_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "m8-simd-copy-bce-a64",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "m8t4",
        xrt_aln_script(repo, "tests/compiler/m8_simd_copy_bce_a64_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "o2-licm-loopsroa-soundness",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "o2licmsroa",
        xrt_aln_script(repo, "tests/multi_target/o2_licm_loopsroa_soundness_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "o2-gvn-shl3-gcd-opt",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "o2gvnshl3",
        xrt_aln_script(repo, "tests/multi_target/o2_gvn_shl3_gcd_opt_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "o2-air-midlevel-opt",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "o2airmid",
        xrt_aln_script(repo, "tests/multi_target/o2_air_midlevel_opt_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "o2-air-rel-bce-uiv",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "o2airrelbce",
        xrt_aln_script(repo, "tests/multi_target/o2_air_rel_bce_uiv_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "o2-raw-i64vec-unbox",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "o2rawi64u",
        xrt_aln_script(repo, "tests/multi_target/o2_raw_i64vec_unbox_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "o2-multi-latch-iv-bce",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "o2mlivbce",
        xrt_aln_script(repo, "tests/multi_target/o2_multi_latch_iv_bce_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "x64-uarch-codegen",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "x64uarch",
        xrt_aln_script(repo, "tests/multi_target/x64_uarch_codegen_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "zero-gap-codegen",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "zerogapcg",
        xrt_aln_script(repo, "tests/multi_target/zero_gap_codegen_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "x64-avx2-u64-loop-vec",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "x64avx2u64",
        xrt_aln_script(repo, "tests/multi_target/x64_avx2_u64_loop_vec_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "o2-loop-vec-fma-mv",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "o2lvfmamv",
        xrt_aln_script(repo, "tests/multi_target/o2_loop_vec_fma_mv_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "o2-a64-w256-u64peel-r1w",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "o2w256u64r1",
        xrt_aln_script(repo, "tests/multi_target/o2_a64_w256_u64peel_r1w_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "r434-frontend-soundness-hygiene",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "r434fe",
        xrt_aln_script(repo, "tests/compiler/r434_frontend_soundness_hygiene_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "o0-target-gating",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "o0tgt",
        xrt_aln_script(repo, "tests/compiler/o0_target_gating_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "o1-mv-leaf-abi-r4",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "o1mvleaf",
        xrt_aln_script(repo, "tests/multi_target/o1_mv_leaf_and_abi_r4_test.aln", nullptr),
        env_s,
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "ra-coalesce-loop-spills",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "racoal",
        xrt_aln_script(repo, "tests/multi_target/ra_coalesce_loop_spills_test.aln", nullptr),
        env_s,
      }
    )
  );
}

/// Build Wave 1 tool self-test, stage0, sanitizer, bounded fuzz, formatting, hygiene, and doc-link check jobs in
/// deterministic order; alien-ir-verify gets an explicit worker count so it does not oversubscribe the wave.
// local
[[nodiscard]] AlVal xrt_wave1_tool_jobs(auto cfg, auto repo, auto need_cd, auto wd, auto aug_path, auto script_path, auto env_s, auto irv_log, auto fmt_files) {
  return al_list(
    xrt_cmd_job(
      "alien-run --self-test",
      "",
      XrtStrList{"build/alien-run", "--self-test"},
      env_s,
      wd,
      nullptr
    ),
    xrt_cmd_job(
      "alien-air-eval --self-test",
      "",
      XrtStrList{"build/alien-air-eval", "--self-test"},
      env_s,
      wd,
      nullptr
    ),
    xrt_cmd_job(
      "tooling-harness-check",
      "",
      xrt_aln_script(repo, "tests/tooling_harness_check.aln", nullptr),
      env_s,
      wd,
      nullptr
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "node-auth-negative",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "nodeauth",
        xrt_sh_script("tests/node_auth_check.sh", nullptr),
        al_list(al_cons("PATH", script_path), al_cons("TARGET", "x86-64")),
      }
    ),
    xrt_mk_job(
      al_sym("temp-cmd"),
      "node-auth-negative (aarch64)",
      "",
      std::vector<AlVal>{
        repo,
        need_cd,
        "nodeauth",
        xrt_sh_script("tests/node_auth_check.sh", nullptr),
        al_list(al_cons("PATH", script_path), al_cons("TARGET", "aarch64")),
      }
    ),
    xrt_mk_job(
      al_sym("assemble-atomicity"),
      "assemble-atomicity",
      "",
      std::vector<AlVal>{repo, al_get(cfg, "make"), aug_path}
    ),
    xrt_mk_job(al_sym("stage0-map"), "stage0-map-vs-vm", "", repo),
    xrt_mk_job(
      al_sym("stage0-vm"),
      "stage0_vm --self-test",
      "",
      std::vector<AlVal>{repo, al_get(cfg, "cc"), aug_path}
    ),
    xrt_cmd_job(
      "alien-opt --self-test",
      "",
      XrtStrList{"build/alien-opt", "--self-test"},
      env_s,
      wd,
      nullptr
    ),
    xrt_cmd_job(
      "alien-render --self-test",
      "",
      XrtStrList{"build/alien-render", "--self-test"},
      env_s,
      wd,
      nullptr
    ),
    xrt_cmd_job(
      "alien --reader-self-test",
      "",
      XrtStrList{"build/alien", "--reader-self-test"},
      env_s,
      wd,
      nullptr
    ),
    xrt_cmd_job(
      "alien-ir-verify --self-test",
      al_narrow<std::string>(irv_log),
      XrtStrList{"build/alien-ir-verify", "--self-test", "--jobs", "4"},
      env_s,
      wd,
      nullptr
    ),
    xrt_cmd_job(
      "loop-bce-eq-ct-o2 (x64)",
      "",
      XrtStrList{
        "build/alien-ir-verify",
        "--compiler",
        "build/alien-compiler",
        "--file",
        "tests/regress/loop_bce_eq_ct_o2.aln",
        "--ct-check",
        "ct-load-fold:0s",
        "--ct-check",
        "ct-load-fold-ne:0s",
        "--ct-check",
        "ct-load-fold-swap:0s",
      },
      env_s,
      wd,
      nullptr
    ),
    xrt_cmd_job(
      "loop-bce-eq-ct-o2 (a64)",
      "",
      XrtStrList{
        "build/alien-ir-verify",
        "--arch",
        "aarch64",
        "--compiler",
        "build/alien-compiler",
        "--file",
        "tests/regress/loop_bce_eq_ct_o2.aln",
        "--ct-check",
        "ct-load-fold:0s",
        "--ct-check",
        "ct-load-fold-ne:0s",
        "--ct-check",
        "ct-load-fold-swap:0s",
      },
      env_s,
      wd,
      nullptr
    ),
    xrt_cmd_job(
      "alien-verify --self-test",
      "",
      XrtStrList{"build/alien-verify", "--self-test"},
      env_s,
      wd,
      nullptr
    ),
    xrt_cmd_job(
      "alien-fmt --self-test",
      "",
      XrtStrList{"build/alien-fmt", "--self-test"},
      env_s,
      wd,
      nullptr
    ),
    xrt_mk_job(
      al_sym("fmt-check"),
      "alien-fmt --check",
      "",
      std::vector<AlVal>{fmt_files, env_s, wd}
    ),
    xrt_cmd_job(
      "run_sanitizers_test",
      "",
      xrt_aln_script(repo, "tests/run_sanitizers_test.aln", nullptr),
      env_s,
      wd,
      int64_t{600}
    ),
    xrt_cmd_job(
      "fuzz_opt_parity (bounded)",
      "",
      xrt_aln_script(
        repo,
        "tests/fuzz_opt_parity.aln",
        al_list("--per-area", "2", "--batch", "2")
      ),
      env_s,
      wd,
      int64_t{300}
    ),
    xrt_cmd_job(
      "check-test-hygiene",
      "",
      xrt_aln_script(repo, "tools/scripts/check-test-hygiene.aln", nullptr),
      env_s,
      wd,
      nullptr
    ),
    xrt_cmd_job(
      "render_iteration_gif --check",
      "",
      xrt_aln_script(repo, "bench/touch/render_iteration_gif.aln", al_list("--check")),
      env_s,
      wd,
      nullptr
    ),
    xrt_cmd_job(
      "sync-doc-links --check",
      "",
      xrt_aln_script(repo, "tools/scripts/sync-doc-links.aln", al_list("--check")),
      env_s,
      wd,
      nullptr
    ),
    xrt_cmd_job(
      "update-bench-docs --check",
      "",
      xrt_aln_script(repo, "tools/scripts/update-bench-docs.aln", al_list("--check")),
      env_s,
      wd,
      nullptr
    )
  );
}

/// Build the complete Wave 1 fast-check job list with exact parity plus Wave 1/2 scripting suites.
// effects: !fs-ro
[[nodiscard]] AlVal xrt_wave1_jobs(auto cfg, auto irv_log) {
  const auto repo = al_get(cfg, "repo");
  const auto need_cd = al_get(cfg, "need-cd");
  const auto wd = al_if(al_truthy(need_cd), [&]() { return repo; }, [&]() { return nullptr; });
  const auto self_exe = al_get(cfg, "self-exe");
  const auto aug_path = al_get(cfg, "aug-path");
  const auto script_path = al_get(cfg, "script-path");
  const auto env_s = al_list(al_cons("PATH", script_path));
  const auto env_m5b = al_list(
    al_cons("PATH", script_path),
    al_cons("FULL_A64_COMPILER", al_get(cfg, "full-a64"))
  );
  const auto fmt_files = xrt_fmt_check_files(repo);
  return al_append(xrt_wave1_core_jobs(repo, need_cd, wd, self_exe, script_path, env_s, env_m5b), al_append(xrt_wave1_core_tail_jobs(repo, need_cd, env_s), al_append(xrt_lib_cmd_jobs(repo, env_s, wd, exp_manifest::xrt_wave1_lib_jobs(), {}), xrt_wave1_tool_jobs(
    cfg,
    repo,
    need_cd,
    wd,
    aug_path,
    script_path,
    env_s,
    irv_log,
    fmt_files
  ))));
}

/// Build the Wave 2 heavy suite job list (alien-test, alien-lean, alien-fuzz) with per-suite sub-job counts and a fresh cookie.
// effects: !fs-ro
[[nodiscard]] AlVal xrt_wave2_jobs(auto cfg, auto test_config, auto test_jobs, auto lean_jobs, auto fuzz_jobs, auto lean_log) {
  const auto repo = al_get(cfg, "repo");
  const auto wd = al_if(al_truthy(al_get(cfg, "need-cd")), [&]() { return repo; }, [&]() { return nullptr; });
  const auto script_path = al_get(cfg, "script-path");
  const auto tj_str = al_str(xrt_cap64(test_jobs));
  const auto lj_str = al_str(xrt_cap16(lean_jobs));
  const auto fj_str = al_str(xrt_cap16(fuzz_jobs));
  const auto env_s = al_list(al_cons("PATH", script_path));
  const auto env_test = al_list(
    al_cons("PATH", script_path),
    al_cons("XDG_CONFIG_HOME", test_config),
    al_cons("ALIEN_XAO_KEY_FILE", ""),
    al_cons("ALIEN_NODE_COOKIE", sh::rand_hex(int64_t{24}))
  );
  return al_list(
    xrt_cmd_job(
      "alien-test",
      "",
      XrtStrList{
        "build/alien-test",
        "--jobs",
        tj_str,
        "--dir",
        "src",
        "--compiler",
        "build/alien-compiler",
        "--eval",
        "build/alien-eval",
        "--linker",
        "build/alien-link",
        "--cli",
        "build/alien",
      },
      env_test,
      wd,
      nullptr
    ),
    xrt_cmd_job(
      "alien-lean --self-test",
      al_narrow<std::string>(lean_log),
      XrtStrList{"build/alien-lean", "--self-test", "--jobs", lj_str},
      env_s,
      wd,
      nullptr
    ),
    xrt_cmd_job(
      "alien-fuzz --self-test --ir-verify",
      "",
      XrtStrList{"build/alien-fuzz", "--self-test", "--ir-verify", "--jobs", fj_str},
      env_s,
      wd,
      nullptr
    )
  );
}

/// Select native Mach-O tests only on the host for which the compiler and tools are built as Mach-O.
// local
// effects: !exec
[[nodiscard]] bool xrt_darwin_arm64_p() {
  const auto r = al_sys_exec(al_list("/usr/bin/uname", "-sm"), "");
  return ((al_head(r) == int64_t{0}) && al_equal(al_head(al_tail(r)), "Darwin arm64\n"));
}

/// Run the native phases, the host-independent tool self-tests, and source hygiene instead of executing Linux ELF
/// test drivers; the lean and ir-verify logs feed the same verified log reuse as the Linux suite.
// local
// effects: (!io !fs !exec !try)
[[nodiscard]] XrtState xrt_darwin_test_body(XrtState st, auto cfg, std::string lean_log, std::string irv_log) {
  const auto repo = al_get(cfg, "repo");
  const auto wd = al_if(al_truthy(al_get(cfg, "need-cd")), [&]() { return repo; }, [&]() { return nullptr; });
  const auto envp = al_list(al_cons("PATH", al_get(cfg, "script-path")));
  return xrt_run_serial_list(
    st,
    std::vector<XrtJob>{
      xrt_cmd_job(
        "alien-test (native Mach-O phases)",
        "",
        XrtStrList{"build/alien-test"},
        envp,
        wd,
        nullptr
      ),
      xrt_cmd_job(
        "alien-ir-verify --self-test",
        irv_log,
        XrtStrList{"build/alien-ir-verify", "--self-test", "--jobs", "4"},
        envp,
        wd,
        nullptr
      ),
      xrt_cmd_job(
        "alien-verify --self-test",
        "",
        XrtStrList{"build/alien-verify", "--self-test"},
        envp,
        wd,
        nullptr
      ),
      xrt_cmd_job(
        "alien-lean --self-test",
        lean_log,
        XrtStrList{"build/alien-lean", "--self-test", "--jobs", "4"},
        envp,
        wd,
        nullptr
      ),
      xrt_cmd_job(
        "check-test-hygiene",
        "",
        xrt_aln_script(repo, "tools/scripts/check-test-hygiene.aln", nullptr),
        envp,
        wd,
        nullptr
      ),
      xrt_mk_job(
        al_sym("fmt-check"),
        "alien-fmt --check",
        "",
        std::vector<AlVal>{xrt_fmt_check_files(repo), envp, wd}
      ),
      xrt_cmd_job(
        "sync-doc-links --check",
        "",
        xrt_aln_script(repo, "tools/scripts/sync-doc-links.aln", al_list("--check")),
        envp,
        wd,
        nullptr
      ),
      xrt_cmd_job(
        "update-bench-docs --check",
        "",
        xrt_aln_script(repo, "tools/scripts/update-bench-docs.aln", al_list("--check")),
        envp,
        wd,
        nullptr
      ),
    }
  );
}

/// Run Wave 1 and Wave 2 test suites with CPU partitioning (3-way Wave 2 concurrency when jobs >= 6), returning updated runner state.
// effects: (!io !fs !exec !actors !try)
[[nodiscard]] AlVal xrt_do_linux_test_body(auto st, auto cfg, auto jobs, auto lean_log, auto irv_log) {
  const auto test_config = sh::mktemp_dir("alien-tcfg");
  if (al_is_null(test_config)) {
    return xrt_record_step(
      al_narrow<XrtState>(st),
      "test-config",
      "failed to create temp XDG_CONFIG_HOME dir\n",
      int64_t{1},
      "",
      ""
    );
  } else {
    const auto w1 = al_append(xrt_wave1_jobs(cfg, irv_log), al_append(xrt_compression_jobs(cfg), xrt_mt_ml_jobs(cfg)));
    const auto st1 = al_if((jobs > int64_t{1}), [&]() { return xrt_run_wave(al_narrow<XrtState>(st), jobs, w1); }, [&]() { return xrt_run_serial_list(al_narrow<XrtState>(st), w1); });
    const auto st2 = [&]() -> AlVal {
      if (jobs >= int64_t{6}) {
        const auto q = al_div(jobs, int64_t{4});
        const auto lj = al_if((q < int64_t{2}), [&]() { return int64_t{2}; }, [&]() { return q; });
        const auto fj = lj;
        const auto r = (jobs - (lj + fj));
        const auto tj = al_if((r < int64_t{2}), [&]() { return int64_t{2}; }, [&]() { return r; });
        return xrt_run_wave(st1, int64_t{3}, xrt_wave2_jobs(cfg, test_config, tj, lj, fj, lean_log));
      } else if (jobs >= int64_t{4}) {
        const auto sj = al_div(jobs, int64_t{2});
        return xrt_run_wave(st1, int64_t{2}, xrt_wave2_jobs(cfg, test_config, sj, sj, sj, lean_log));
      } else if (jobs >= int64_t{2}) {
        return xrt_run_wave(
          st1,
          int64_t{1},
          xrt_wave2_jobs(cfg, test_config, jobs, jobs, jobs, lean_log)
        );
      } else {
        return xrt_run_serial_list(
          st1,
          xrt_wave2_jobs(cfg, test_config, int64_t{1}, int64_t{1}, int64_t{1}, lean_log)
        );
      }
    }();
    (void)(sh::rm_rf(test_config));
    return st2;
  }
}

/// Ordered list of evicted compiler selftest modules matching Makefile COMPILER_SELFTEST_MODULES.
// local
[[nodiscard]] AlVal xrt_compiler_selftest_modules() {
  return al_list(
    "tests/compiler/selftest/xa_air_selftest.aln",
    "tests/compiler/selftest/xa_air_opt_selftest_a.aln",
    "tests/compiler/selftest/xa_air_opt_selftest_b.aln",
    "tests/compiler/selftest/xa_air_opt_selftest_c.aln",
    "tests/compiler/selftest/xa_air_opt_selftest_d.aln",
    "tests/compiler/selftest/xa_air_ra_rt_selftest.aln",
    "tests/compiler/selftest/xa_be_x64_selftest_a.aln",
    "tests/compiler/selftest/xa_be_x64_selftest_b.aln",
    "tests/compiler/selftest/xa_be_a64_selftest_a.aln",
    "tests/compiler/selftest/xa_be_a64_selftest_b.aln",
    "tests/compiler/selftest/xa_be_wasm_selftest.aln",
    "tests/compiler/selftest/xa_be_misc_selftest.aln",
    "tests/compiler/selftest/xa_be_leaf_fixtures.aln",
    "tests/compiler/selftest/xa_be_leaf_tests.aln",
    "tests/compiler/selftest/xa_be_leaf_tests_b.aln",
    "tests/compiler/selftest/xa_be_leaf_tests_c.aln",
    "tests/compiler/selftest/xa_acr_selftest.aln"
  );
}

/// Concatenate `files` relative to `repo` with newline separators into one string.
// local
// effects: !fs-ro
[[nodiscard]] AlVal xrt_concat_files_loop(auto repo, auto files, auto acc) {
  if (al_is_null(files)) {
    const auto joined = al_string_join(al_reverse(acc), "\n");
    const auto n = al_len(joined);
    if ((n > int64_t{0}) && (al_at(joined, al_fx_sub(n, int64_t{1})) == int64_t{10})) {
      return joined;
    } else {
      return al_cat(joined, "\n");
    }
  } else {
    return xrt_concat_files_loop(
      repo,
      al_tail(files),
      al_cons(al_read_file(sh::path_join(repo, al_head(files))), acc)
    );
  }
}

/// Return the mtime (seconds) of `path` via sys-stat, or -1 if absent/unreadable.
// local
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xrt_path_mtime(auto path) {
  const auto r = al_try([=]() -> AlVal {
    return al_sys_stat(path);
  });
  const auto st = al_if(al_eq(al_at_c<0>(r), al_sym("ok")), [&]() { return al_at_c<1>(r); }, [&]() { return nullptr; });
  if (al_is_null(st)) {
    return int64_t{-1};
  } else {
    return al_nth(int64_t{1}, st);
  }
}

/// True when every repo-relative path in `inputs` exists and has mtime strictly older than `bin-mt`.
// local
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xrt_inputs_older_p(auto repo, auto inputs, auto bin_mt) {
  if (al_is_null(inputs)) {
    return true;
  } else {
    const auto mt = xrt_path_mtime(sh::path_join(repo, al_head(inputs)));
    if ((mt < int64_t{0}) || (mt >= bin_mt)) {
      return nullptr;
    } else {
      return xrt_inputs_older_p(repo, al_tail(inputs), bin_mt);
    }
  }
}

/// True when `st-bin` exists, is executable, and is strictly newer than the compiler and all selftest sources.
// local
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xrt_selftest_fresh_p(auto repo, auto st_bin) {
  if (!(al_truthy(sh::file_p(st_bin)) && al_truthy(sh::exec_p(st_bin)))) {
    return nullptr;
  } else {
    const auto bin_mt = xrt_path_mtime(st_bin);
    const auto inputs = al_cons("build/alien-compiler", al_cons("src/xa_compiler_all.aln", xrt_compiler_selftest_modules()));
    return al_and(
      (bin_mt > int64_t{0}),
      [&]() -> AlVal {
        return xrt_inputs_older_p(repo, inputs, bin_mt);
      }
    );
  }
}

/// Atomically rename src to dst via sys-rename (fails closed if dst is an existing directory).
// local
// effects: (!fs !try)
[[nodiscard]] AlVal xrt_rename_exact(auto src, auto dst) {
  const auto r = al_try([=]() -> AlVal {
    return sys_rename(src, dst);
  });
  return al_and(al_eq(al_at_c<0>(r), al_sym("ok")), [&]() -> AlVal { return al_at_c<1>(r); });
}

/// Ensure build/alien-compiler-selftest exists and is fresh before compiler selftest waves (atomic Make-free build).
// local
// effects: (!io !fs !exec !try)
[[nodiscard]] AlVal xrt_ensure_selftest_compiler(auto st, auto cfg) {
  const auto repo = al_get(cfg, "repo");
  const auto st_bin = sh::path_join(repo, "build/alien-compiler-selftest");
  if (al_truthy(xrt_selftest_fresh_p(repo, st_bin))) {
    return st;
  } else {
    const auto bdir = sh::path_join(repo, "build");
    const auto all_src = sh::path_join(repo, "build/xa_compiler_selftest_all.aln");
    const auto tmp_src = sh::mktemp_file(bdir, ".st_all");
    const auto tmp_bin = sh::mktemp_file(bdir, ".st_bin");
    const auto comp = sh::path_join(repo, "build/alien-compiler");
    const auto files = al_cons("src/xa_compiler_all.aln", xrt_compiler_selftest_modules());
    if (al_is_null(tmp_src) || al_is_null(tmp_bin)) {
      if (!al_is_null(tmp_src)) {
        (void)(sh::rm_rf(tmp_src));
      }
      if (!al_is_null(tmp_bin)) {
        (void)(sh::rm_rf(tmp_bin));
      }
      return xrt_record_step(
        al_narrow<XrtState>(st),
        "build alien-compiler-selftest",
        al_cat("failed to create temp files under ", bdir),
        int64_t{1},
        "",
        ""
      );
    } else {
      (void)(al_write_file(tmp_src, xrt_concat_files_loop(repo, files, nullptr)));
      const auto res = xrt_exec_in_repo(
        repo,
        al_truthy(al_get(cfg, "need-cd")),
        al_list(al_cons("PATH", al_get(cfg, "script-path"))),
        XrtStrList{
          comp,
          "--call",
          "xa-compile-air-m4b-elf-packed",
          "--aln-file-arg",
          tmp_src,
          "--out-elf",
          tmp_bin,
        }
      );
      if (!(al_at_c<0>(res) == int64_t{0})) {
        (void)(sh::rm_rf(tmp_src));
        (void)(sh::rm_rf(tmp_bin));
        return xrt_record_step(
          al_narrow<XrtState>(st),
          "build alien-compiler-selftest",
          al_cat("failed to build ", st_bin, "\n", al_at_c<1>(res), al_at_c<2>(res)),
          al_at_c<0>(res),
          "",
          ""
        );
      } else {
        const auto cm = sh::exec_cmd(al_list("chmod", "0755", tmp_bin), "");
        const auto ok_cm = (al_at_c<0>(cm) == int64_t{0});
        const auto ok_s = al_if(al_truthy(ok_cm), [&]() { return xrt_rename_exact(tmp_src, all_src); }, [&]() { return nullptr; });
        const auto ok_b = al_if(al_truthy(ok_s), [&]() { return xrt_rename_exact(tmp_bin, st_bin); }, [&]() { return nullptr; });
        if (al_truthy(ok_b)) {
          return st;
        } else {
          (void)(sh::rm_rf(tmp_src));
          (void)(sh::rm_rf(tmp_bin));
          return xrt_record_step(
            al_narrow<XrtState>(st),
            "build alien-compiler-selftest",
            al_cat("failed to install ", st_bin, " (exact rename refused or chmod failed)\n", al_at_c<1>(cm), al_at_c<2>(cm)),
            int64_t{1},
            "",
            ""
          );
        }
      }
    }
  }
}

/// Use the native phase dispatcher on Darwin and retain the full Linux suite elsewhere.
// effects: (!io !fs !exec !actors !try)
[[nodiscard]] AlVal xrt_do_test_body(auto st, auto cfg, auto jobs, auto lean_log, auto irv_log) {
  const auto st0 = al_if(xrt_darwin_arm64_p(), [&]() { return st; }, [&]() { return xrt_ensure_selftest_compiler(st, cfg); });
  if (xrt_darwin_arm64_p()) {
    return xrt_darwin_test_body(
      st0,
      cfg,
      al_narrow<std::string>(lean_log),
      al_narrow<std::string>(irv_log)
    );
  } else {
    return xrt_do_linux_test_body(st0, cfg, jobs, lean_log, irv_log);
  }
}

/// Build and execute the six showcase jobs inside a caller-owned private run directory, parallelizing when jobs > 1.
// effects: (!io !fs !exec !actors !try)
[[nodiscard]] AlVal xrt_run_examples_work(auto st, auto cfg, auto work, auto jobs) {
  const auto repo = al_get(cfg, "repo");
  const auto need_cd = al_get(cfg, "need-cd");
  const auto wd = al_if(al_truthy(need_cd), [&]() { return repo; }, [&]() { return nullptr; });
  const auto script_path = al_get(cfg, "script-path");
  const auto env_s = al_list(al_cons("PATH", script_path));
  const auto ex_jobs = al_list(
    xrt_cmd_job(
      "example: hello_pure.aln",
      "",
      XrtStrList{
        "build/alien",
        "--strict-types",
        "--file",
        "examples/hello_pure.aln",
        "--run",
        "demo",
      },
      env_s,
      wd,
      nullptr
    ),
    xrt_cmd_job(
      "example: macros_demo.aln",
      "",
      XrtStrList{
        "build/alien",
        "--lib-dir",
        "lib",
        "--file",
        "examples/macros_demo.aln",
        "--run",
        "demo",
      },
      env_s,
      wd,
      nullptr
    ),
    xrt_cmd_job(
      "example: traits_demo.aln",
      "",
      XrtStrList{
        "build/alien",
        "--strict-types",
        "--caps",
        "none",
        "--file",
        "examples/traits_demo.aln",
        "--run",
        "main",
      },
      env_s,
      wd,
      nullptr
    ),
    xrt_cmd_job(
      "example: multicore_actors.aln",
      "",
      XrtStrList{
        "build/alien",
        "--strict-types",
        "--file",
        "examples/multicore_actors.aln",
        "--run",
        "demo",
      },
      env_s,
      wd,
      nullptr
    ),
    xrt_mk_job(
      al_sym("ex-remote-jit"),
      "example: remote_jit_tcp.aln",
      "",
      std::vector<AlVal>{repo, need_cd, script_path, work}
    ),
    xrt_mk_job(
      al_sym("ex-tcp-actors"),
      "example: tcp_actors.aln",
      "",
      std::vector<AlVal>{repo, need_cd, script_path, work}
    )
  );
  if (jobs > int64_t{1}) {
    return xrt_run_wave(al_narrow<XrtState>(st), jobs, ex_jobs);
  } else {
    return xrt_run_serial_list(al_narrow<XrtState>(st), ex_jobs);
  }
}

/// Clean example binaries on both passing and failing steps, keeping concurrent runs independent.
// effects: (!io !fs !exec !actors !try)
[[nodiscard]] AlVal xrt_do_examples_body(auto st, auto cfg, auto jobs) {
  const auto work = sh::mktemp_dir("alien-examples");
  if (al_is_null(work)) {
    return xrt_record_step(
      al_narrow<XrtState>(st),
      "examples workspace",
      "failed to create temp dir",
      int64_t{1},
      "",
      ""
    );
  } else {
    const auto out = xrt_run_examples_work(st, cfg, work, jobs);
    if (al_truthy(sh::rm_rf(work))) {
      return out;
    } else {
      return xrt_record_step(
        out,
        "examples workspace",
        al_cat("could not clean ", work),
        int64_t{1},
        "",
        ""
      );
    }
  }
}

/// Validate that a string is a decimal number matching ^[0-9]+(\.[0-9]+)?$.
[[nodiscard]] AlVal xrt_dec_num_str_p(auto txt) {
  const auto dot = s::index_of(txt, ".");
  if (dot < int64_t{0}) {
    return s::digits_p(txt);
  } else {
    return al_and(
      s::digits_p(al_sub(txt, int64_t{0}, dot)),
      [&]() -> AlVal {
        return s::digits_p(al_sub(txt, al_fx_add(dot, int64_t{1}), al_len(txt)));
      }
    );
  }
}

/// Match anchored `^SELF-TEST ALL PASSED in [0-9]+(\.[0-9]+)? ms$` in an alien-lean log.
[[nodiscard]] AlVal xrt_lean_all_passed_line_p(auto ln) {
  const auto pfx = "SELF-TEST ALL PASSED in ";
  const auto sfx = " ms";
  return al_and(
    s::starts_with(ln, pfx),
    [&]() -> AlVal {
      return al_and(
        s::ends_with(ln, sfx),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto start = al_len(pfx);
            const auto end = al_fx_sub(al_len(ln), al_len(sfx));
            return al_and((end > start), [&]() -> AlVal { return xrt_dec_num_str_p(al_sub(ln, start, end)); });
          }();
        }
      );
    }
  );
}

/// Scan lines to check whether any line satisfies xrt-lean-all-passed-line-p.
[[nodiscard]] AlVal xrt_any_lean_all_passed_p(auto lines) {
  if (al_is_null(lines)) {
    return nullptr;
  } else if (al_truthy(xrt_lean_all_passed_line_p(al_head(lines)))) {
    return true;
  } else {
    return xrt_any_lean_all_passed_p(al_tail(lines));
  }
}

/// Verify that a saved alien-lean log represents a complete, skip-free, passing run eligible for reuse in `all`.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xrt_lean_log_reusable_p(auto log_path) {
  const auto rc_path = al_cat(log_path, ".rc");
  if (!(al_truthy(xrt_plain_reg_file_p(log_path)) && al_truthy(xrt_plain_reg_file_p(rc_path)))) {
    return nullptr;
  } else {
    const auto rc_raw = sh::read_file_or(rc_path, nullptr);
    if (al_is_null(rc_raw) || (!(al_equal(s::trim(rc_raw), "0")))) {
      return nullptr;
    } else {
      const auto body = sh::read_file_or(log_path, nullptr);
      return al_and(
        al_is_str(body),
        [&]() -> AlVal {
          return al_and(
            xrt_any_lean_all_passed_p(s::split_lines(body)),
            [&]() -> AlVal {
              return ((!(al_truthy(s::contains(body, "[SKIP]")))) &&
                (!(al_truthy(s::contains(body, "[FAIL]")))) &&
                (!(al_truthy(s::contains(body, "SELF-TEST FAILED")))) &&
                (!(al_truthy(s::contains(body, "SKIPPED CHECKS")))));
            }
          );
        }
      );
    }
  }
}

/// Verify that a saved alien-ir-verify log represents a clean passing run eligible for reuse in `all`.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xrt_irv_log_reusable_p(auto log_path) {
  const auto rc_path = al_cat(log_path, ".rc");
  if (!(al_truthy(xrt_plain_reg_file_p(log_path)) && al_truthy(xrt_plain_reg_file_p(rc_path)))) {
    return nullptr;
  } else {
    const auto rc_raw = sh::read_file_or(rc_path, nullptr);
    if (al_is_null(rc_raw) || (!(al_equal(s::trim(rc_raw), "0")))) {
      return nullptr;
    } else {
      const auto body = sh::read_file_or(log_path, nullptr);
      return (al_is_str(body) &&
        (!(al_truthy(s::contains(body, "IR-VERIFY FAIL")))) &&
        (!(al_truthy(s::contains(body, "[FAIL]")))));
    }
  }
}

/// Run deps preflight unless ALIEN_DEPS_DONE is set, returning 0 on success or 1 on fatal missing binaries.
// effects: (!io !fs-ro !exec)
[[nodiscard]] AlVal xrt_ensure_deps(auto cfg) {
  if (al_truthy(al_get(cfg, "deps-done"))) {
    return int64_t{0};
  } else {
    return xrt_run_deps(al_get(cfg, "repo"), al_get(cfg, "aug-path"));
  }
}

/// Run the `test` command: deps preflight, Wave 1 + Wave 2 test suites, and summary.
// effects: (!io !fs !exec !actors !try)
[[nodiscard]] AlVal xrt_cmd_test(auto cfg, auto jobs) {
  const auto drc = xrt_ensure_deps(cfg);
  if (!(drc == int64_t{0})) {
    return drc;
  } else {
    const auto st = xrt_do_test_body(xrt_new_state(false), cfg, jobs, "", "");
    return al_head(xrt_summary(st));
  }
}

/// Delegate the opt-in web gate without requiring the compiler self-test or proof tools.
// local
// effects: (!io !fs-ro !exec)
[[nodiscard]] AlVal xrt_cmd_web(auto cfg, auto jobs, auto opts) {
  const auto repo = al_get(cfg, "repo");
  const auto runner = sh::path_join(repo, "build/alien-run");
  const auto script = "tests/web/run_web_tests.aln";
  const auto args = al_append(al_append(al_list("--lib-dir", "lib", script, "--jobs", al_str(xrt_cap16(jobs))), al_if(al_truthy(al_get(opts, "fast")), [&]() { return al_list("--fast"); }, [&]() { return nullptr; })), al_if(al_truthy(al_get(opts, "full")), [&]() { return al_list("--full"); }, [&]() { return nullptr; }));
  if (!(al_truthy(sh::file_p(runner)) && al_truthy(sh::exec_p(runner)))) {
    (void)(al_print_err("[FAIL] web: build/alien-run not found or not executable"));
    return int64_t{1};
  } else {
    const auto r = xrt_exec_in_repo(
      repo,
      al_truthy(al_get(cfg, "need-cd")),
      al_list(al_cons("PATH", al_get(cfg, "script-path"))),
      al_cons(runner, args)
    );
    (void)(xrt_write_stdout(al_at_c<1>(r)));
    (void)(xrt_write_stderr(al_at_c<2>(r)));
    return al_at_c<0>(r);
  }
}

/// Run the `examples` command: deps preflight, all examples (parallel when jobs > 1), and summary.
// effects: (!io !fs !exec !actors !try)
[[nodiscard]] AlVal xrt_cmd_examples(auto cfg, auto jobs) {
  const auto drc = xrt_ensure_deps(cfg);
  if (!(drc == int64_t{0})) {
    return drc;
  } else {
    const auto st = xrt_do_examples_body(xrt_new_state(false), cfg, jobs);
    return al_head(xrt_summary(st));
  }
}

/// Run the `verify` command: deps preflight, bench/verify/run_verify, verify-alien-s-extract, and summary.
// effects: (!io !fs !exec !try)
[[nodiscard]] AlVal xrt_cmd_verify(auto cfg) {
  const auto drc = xrt_ensure_deps(cfg);
  if (!(drc == int64_t{0})) {
    return drc;
  } else {
    const auto job = xrt_mk_job(
      al_sym("verify-cmd"),
      "bench/verify/run_verify",
      "",
      std::vector<AlVal>{
        al_get(cfg, "repo"),
        al_get(cfg, "need-cd"),
        al_get(cfg, "script-path"),
        nullptr,
        nullptr,
      }
    );
    const auto st1 = xrt_run_serial_step(xrt_new_state(false), job);
    const auto as_job = xrt_mk_job(
      al_sym("verify-cmd"),
      "verify-alien-s-extract",
      "",
      std::vector<AlVal>{
        al_get(cfg, "repo"),
        al_get(cfg, "need-cd"),
        al_get(cfg, "script-path"),
        al_list("--alien-s-extract"),
        nullptr,
      }
    );
    const auto st2 = [&]() -> AlVal {
      if (al_is_null(sh::find_lean())) {
        return xrt_record_step(
          st1,
          "verify-alien-s-extract",
          "",
          int64_t{0},
          "[SKIP] verify-alien-s-extract: lean not found\n",
          ""
        );
      } else {
        return xrt_run_serial_step(st1, as_job);
      }
    }();
    return al_head(xrt_summary(st2));
  }
}

/// Run the `all` command: deps once, test + examples + verify with verified log reuse, and summary. Verify runs in
/// gate mode (UPDATE_BENCH_DOCS=0) so `make check` never rewrites verif_results.json, SVGs, or Markdown.
// effects: (!io !fs !exec !actors !try)
[[nodiscard]] AlVal xrt_cmd_all(auto cfg, auto jobs) {
  const auto drc = xrt_ensure_deps(cfg);
  if (!(drc == int64_t{0})) {
    return drc;
  } else {
    const auto vdir = sh::mktemp_dir("alien-vlogs");
    if (al_is_null(vdir)) {
      (void)(al_print_err("FATAL: failed to create verify logs temp dir"));
      return int64_t{1};
    } else {
      const auto lean_log = sh::path_join(vdir, "alien_lean_selftest.log");
      const auto irv_log = sh::path_join(vdir, "alien_ir_verify_selftest.log");
      const auto st1 = xrt_do_test_body(xrt_new_state(false), cfg, jobs, lean_log, irv_log);
      const auto st2 = xrt_do_examples_body(st1, cfg, jobs);
      const auto vargs1 = al_if(al_truthy(xrt_lean_log_reusable_p(lean_log)), [&]() { return al_list("--lean-selftest-log", lean_log); }, [&]() { return nullptr; });
      const auto vargs2 = al_if(al_truthy(xrt_irv_log_reusable_p(irv_log)), [&]() { return al_append(vargs1, al_list("--ir-verify-log", irv_log)); }, [&]() { return vargs1; });
      const auto vjob = xrt_mk_job(
        al_sym("verify-cmd"),
        "bench/verify/run_verify",
        "",
        std::vector<AlVal>{
          al_get(cfg, "repo"),
          al_get(cfg, "need-cd"),
          al_get(cfg, "script-path"),
          vargs2,
          al_list(al_cons("UPDATE_BENCH_DOCS", "0")),
        }
      );
      const auto st3 = xrt_run_serial_step(st2, vjob);
      const auto as_job = xrt_mk_job(
        al_sym("verify-cmd"),
        "verify-alien-s-extract",
        "",
        std::vector<AlVal>{
          al_get(cfg, "repo"),
          al_get(cfg, "need-cd"),
          al_get(cfg, "script-path"),
          al_list("--alien-s-extract"),
          nullptr,
        }
      );
      const auto st4 = [&]() -> AlVal {
        if (al_is_null(sh::find_lean())) {
          return xrt_record_step(
            st3,
            "verify-alien-s-extract",
            "",
            int64_t{0},
            "[SKIP] verify-alien-s-extract: lean not found\n",
            ""
          );
        } else {
          return xrt_run_serial_step(st3, as_job);
        }
      }();
      (void)(sh::rm_rf(vdir));
      return al_head(xrt_summary(st4));
    }
  }
}

/// Run the `fuzz` command: deps preflight, alien-fuzz --self-test --lean-oracle --ir-verify, and summary.
// effects: (!io !fs !exec !try)
[[nodiscard]] AlVal xrt_cmd_fuzz(auto cfg, auto jobs) {
  const auto drc = xrt_ensure_deps(cfg);
  if (!(drc == int64_t{0})) {
    return drc;
  } else {
    const auto wd = al_if(al_truthy(al_get(cfg, "need-cd")), [&]() { return al_get(cfg, "repo"); }, [&]() { return nullptr; });
    const auto env_s = al_list(al_cons("PATH", al_get(cfg, "script-path")));
    const auto job = xrt_cmd_job(
      "alien-fuzz --self-test --lean-oracle --ir-verify",
      "",
      XrtStrList{
        "build/alien-fuzz",
        "--self-test",
        "--lean-oracle",
        "--ir-verify",
        "--jobs",
        al_str(xrt_cap16(jobs)),
      },
      env_s,
      wd,
      nullptr
    );
    const auto st = xrt_run_serial_step(xrt_new_state(false), job);
    return al_head(xrt_summary(st));
  }
}

/// Scan lines to test whether any line equals exact-str.
[[nodiscard]] AlVal xrt_has_exact_line_p(auto lines, auto exact_str) {
  if (al_is_null(lines)) {
    return nullptr;
  } else if (al_equal(al_head(lines), exact_str)) {
    return true;
  } else {
    return xrt_has_exact_line_p(al_tail(lines), exact_str);
  }
}

/// Scan lines to test whether any line starts with pfx.
[[nodiscard]] AlVal xrt_has_prefix_line_p(auto lines, auto pfx) {
  if (al_is_null(lines)) {
    return nullptr;
  } else if (al_truthy(s::starts_with(al_head(lines), pfx))) {
    return true;
  } else {
    return xrt_has_prefix_line_p(al_tail(lines), pfx);
  }
}

/// Test whether line matches `[PASS] <label> (<digits>s)`.
[[nodiscard]] AlVal xrt_pass_dur_line_p(auto ln, auto label) {
  const auto pfx = al_cat("[PASS] ", label, " (");
  return al_and(
    s::starts_with(ln, pfx),
    [&]() -> AlVal {
      return al_and(
        s::ends_with(ln, "s)"),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto mid = al_sub(ln, al_len(pfx), al_fx_sub(al_len(ln), int64_t{2}));
            return s::digits_p(mid);
          }();
        }
      );
    }
  );
}

/// Scan lines to test whether any line matches `[PASS] <label> (<digits>s)`.
[[nodiscard]] AlVal xrt_has_pass_dur_line_p(auto lines, auto label) {
  if (al_is_null(lines)) {
    return nullptr;
  } else if (al_truthy(xrt_pass_dur_line_p(al_head(lines), label))) {
    return true;
  } else {
    return xrt_has_pass_dur_line_p(al_tail(lines), label);
  }
}

/// Test whether line matches `[FAIL] <label> (rc=<positive-int>)`.
[[nodiscard]] AlVal xrt_fail_pos_rc_line_p(auto ln, auto label) {
  const auto pfx = al_cat("[FAIL] ", label, " (rc=");
  return al_and(
    s::starts_with(ln, pfx),
    [&]() -> AlVal {
      return al_and(
        s::ends_with(ln, ")"),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto mid = al_sub(ln, al_len(pfx), al_fx_sub(al_len(ln), int64_t{1}));
            const auto v = s::parse_pos_int(mid);
            return (!al_is_null(v));
          }();
        }
      );
    }
  );
}

/// Scan lines to test whether any line matches `[FAIL] <label> (rc=<positive-int>)`.
[[nodiscard]] AlVal xrt_has_fail_pos_rc_line_p(auto lines, auto label) {
  if (al_is_null(lines)) {
    return nullptr;
  } else if (al_truthy(xrt_fail_pos_rc_line_p(al_head(lines), label))) {
    return true;
  } else {
    return xrt_has_fail_pos_rc_line_p(al_tail(lines), label);
  }
}

/// Return the 0-based line index of exact-str in lines, or -1 if not found.
[[nodiscard]] AlVal xrt_line_index(auto lines, auto exact_str, auto idx) {
  if (al_is_null(lines)) {
    return int64_t{-1};
  } else if (al_equal(al_head(lines), exact_str)) {
    return idx;
  } else {
    return xrt_line_index(al_tail(lines), exact_str, al_fx_add(idx, int64_t{1}));
  }
}

/// Assert condition ok in summary-selftest, printing a [FAIL] line on mismatch and returning updated fail count.
// effects: !io
[[nodiscard]] AlVal xrt_st_check(auto ok, auto desc, auto fail) {
  if (al_truthy(ok)) {
    return fail;
  } else {
    (void)(al_print(al_cat("[FAIL] summary-selftest: ", desc)));
    return al_fx_add(fail, int64_t{1});
  }
}

/// Run all invalid CLI flag tests against self-exe, verifying exit code 2 and zero arithmetic noise.
// effects: (!io !exec)
[[nodiscard]] AlVal xrt_st_bad_cli_loop(auto self_exe, auto cases, auto fail) {
  if (al_is_null(cases)) {
    return fail;
  } else {
    const auto c = al_head(cases);
    const auto desc = al_head(c);
    const auto argv = al_cons(self_exe, al_tail(c));
    const auto res = sh::exec_cmd(argv, "");
    const auto rc = al_at_c<0>(res);
    const auto comb = xrt_combine_output(al_at_c<1>(res), al_at_c<2>(res));
    [[maybe_unused]] const auto _x_th_1 = fail;
    [[maybe_unused]] const auto _x_th_2 = xrt_st_check(
      (rc == int64_t{2}),
      al_cat("'", desc, "' must exit 2 (got ", al_str(rc), ")"),
      _x_th_1
    );
    [[maybe_unused]] const auto _x_th_3 = xrt_st_check(
      ((!(al_truthy(s::contains(comb, "Illegal number")))) &&
        (!(al_truthy(s::contains(comb, "integer expression"))))),
      al_cat("no arithmetic noise for '", desc, "'"),
      _x_th_2
    );
    return xrt_st_bad_cli_loop(self_exe, al_tail(cases), _x_th_3);
  }
}

/// Run summary-selftest Cases 1-3 covering serial clean, skip-aware, and failing step accounting.
// local
// effects: (!io !fs !exec !try)
[[nodiscard]] AlVal xrt_st_serial_cases(auto f) {
  const auto s1a = xrt_run_serial_step(
    xrt_new_state(true),
    xrt_cmd_job(
      "fake-clean",
      "",
      XrtStrList{"/bin/sh", "-c", "echo ok"},
      nullptr,
      nullptr,
      nullptr
    )
  );
  const auto r1 = xrt_summary(s1a);
  const auto l1 = s::split_lines(xrt_captured_text(al_tail(r1)));
  const auto f0 = xrt_st_check(xrt_has_exact_line_p(l1, "[PASS] fake-clean"), "case1 clean PASS", f);
  const auto f1 = xrt_st_check(
    xrt_has_exact_line_p(l1, "all steps passed (0 checks skipped)"),
    "case1 clean headline",
    f0
  );
  const auto f2 = xrt_st_check((al_head(r1) == int64_t{0}), "case1 clean rc", f1);
  const auto s2a = xrt_run_serial_step(
    xrt_new_state(true),
    xrt_cmd_job(
      "fake-ir",
      "",
      XrtStrList{
        "/bin/sh",
        "-c",
        "echo \"IR-VERIFY PASS (1 ms): elf_vs_gas=SKIPPED(objdump not found)\"",
      },
      nullptr,
      nullptr,
      nullptr
    )
  );
  const auto s2b = xrt_run_serial_step(
    s2a,
    xrt_cmd_job(
      "fake-skip",
      "",
      XrtStrList{
        "/bin/sh",
        "-c",
        "echo \"  [SKIP] a check: node not found\"; echo \"  [SKIP] b check: as not found\"",
      },
      nullptr,
      nullptr,
      nullptr
    )
  );
  const auto r2 = xrt_summary(s2b);
  const auto l2 = s::split_lines(xrt_captured_text(al_tail(r2)));
  const auto f3 = xrt_st_check(
    xrt_has_prefix_line_p(l2, "[PASS-WITH-SKIPS] fake-ir (1 skipped: objdump"),
    "case2 ir skip not PASS",
    f2
  );
  const auto f4 = xrt_st_check(
    (!(al_truthy(xrt_has_prefix_line_p(l2, "[PASS] fake-ir")))),
    "case2 ir plain PASS absent",
    f3
  );
  const auto f5 = xrt_st_check(
    xrt_has_prefix_line_p(l2, "[PASS-WITH-SKIPS] fake-skip (2 skipped: as, node"),
    "case2 count and tools",
    f4
  );
  const auto f6 = xrt_st_check(
    xrt_has_prefix_line_p(l2, "SKIPPED: 3 skipped check(s) in 2 step(s)"),
    "case2 SKIPPED list",
    f5
  );
  const auto f7 = xrt_st_check(
    xrt_has_prefix_line_p(l2, "PASSED-WITH-SKIPS: "),
    "case2 final headline",
    f6
  );
  const auto f8 = xrt_st_check(
    (!(al_truthy(xrt_has_prefix_line_p(l2, "all steps passed")))),
    "case2 no plain all-passed",
    f7
  );
  const auto f9 = xrt_st_check((al_head(r2) == int64_t{0}), "case2 skip rc must stay 0", f8);
  const auto s3a = xrt_run_serial_step(
    xrt_new_state(true),
    xrt_cmd_job(
      "fake-bad",
      "",
      XrtStrList{"/bin/sh", "-c", "exit 3"},
      nullptr,
      nullptr,
      nullptr
    )
  );
  const auto r3 = xrt_summary(s3a);
  const auto l3 = s::split_lines(xrt_captured_text(al_tail(r3)));
  const auto f10 = xrt_st_check(xrt_has_exact_line_p(l3, "[FAIL] fake-bad (rc=3)"), "case3 fail line", f9);
  return xrt_st_check((al_head(r3) == int64_t{1}), "case3 fail rc", f10);
}

/// Run summary-selftest Cases 3b-3e covering dup-defs-check on clean, duplicate, multiline-literal, and unterminated trees.
// local
// effects: (!io !fs)
[[nodiscard]] AlVal xrt_st_dup_defs_cases(auto dd_root, auto dd_tools, auto dd_src, auto f) {
  [[maybe_unused]] const auto _m1 = sh::mkdir_p(dd_tools);
  [[maybe_unused]] const auto _m2 = sh::mkdir_p(dd_src);
  [[maybe_unused]] const auto _w1 = al_write_file(sh::path_join(dd_tools, "t.aln"), "(def a (x) 1)\n(defun b () 1)\n");
  [[maybe_unused]] const auto _w2 = al_write_file(sh::path_join(dd_src, "xa_a.aln"), "(def q () 1)\n");
  [[maybe_unused]] const auto _w3 = al_write_file(sh::path_join(dd_src, "xa_b.aln"), "(def r () 2)\n");
  [[maybe_unused]] const auto _w4 = al_write_file(sh::path_join(dd_src, "xa_compiler_all.aln"), "(def q () 1)\n(def r () 2)\n");
  const auto dd1 = xrt_dup_defs_check(al_narrow<std::string>(dd_root));
  const auto f12 = xrt_st_check(
    (al_at_c<0>(dd1) == int64_t{0}),
    "case3b dup_defs_check rejected a clean tree",
    f
  );
  [[maybe_unused]] const auto _w5 = al_write_file(sh::path_join(dd_tools, "t.aln"), "(def a (x) 1)\n(defun b () 1)\n(defmacro a (y) 2)\n");
  const auto dd2 = xrt_dup_defs_check(al_narrow<std::string>(dd_root));
  const auto f13 = xrt_st_check(
    (!(al_at_c<0>(dd2) == int64_t{0})),
    "case3b dup_defs_check missed a def/defmacro repeat in tools/",
    f12
  );
  [[maybe_unused]] const auto _w6 = al_write_file(sh::path_join(dd_tools, "t.aln"), "(def (g a) ((x a)) -> a x)\n(defun-local g (x) x)\n");
  const auto dd2b = xrt_dup_defs_check(al_narrow<std::string>(dd_root));
  const auto f13b = xrt_st_check(
    (!(al_at_c<0>(dd2b) == int64_t{0})),
    "case3b dup_defs_check missed generic def / defun-local repeat in tools/",
    f13
  );
  [[maybe_unused]] const auto _w6b = al_write_file(sh::path_join(dd_tools, "t.aln"), "(def (g a) ((x a)) -> a x)\n");
  [[maybe_unused]] const auto _w7 = al_write_file(sh::path_join(dd_src, "xa_b.aln"), "(def r () 2)\n(defun q () 2)\n");
  const auto dd3 = xrt_dup_defs_check(al_narrow<std::string>(dd_root));
  const auto f14a = xrt_st_check(
    (!(al_at_c<0>(dd3) == int64_t{0})),
    "case3b dup_defs_check missed a cross-module repeat in src/",
    f13b
  );
  [[maybe_unused]] const auto _w7b = al_write_file(sh::path_join(dd_src, "xa_b.aln"), "(def (q a) ((x a)) -> a x)\n");
  const auto dd3b = xrt_dup_defs_check(al_narrow<std::string>(dd_root));
  const auto f14 = xrt_st_check(
    (!(al_at_c<0>(dd3b) == int64_t{0})),
    "case3b dup_defs_check missed a generic cross-module repeat in src/",
    f14a
  );
  [[maybe_unused]] const auto _w7c = al_write_file(sh::path_join(dd_src, "xa_b.aln"), "(def r () 2)\n");
  const auto dd_embed = al_cat(";; payload whose column-0 lines are string bytes\n", "(def xa-c-embed () -> str\n", "  \"(def q () 1)\n", "(defun r () \\\"x\\\")\n", "(def s () \\\"(\\\")\")\n", ";; |bar| in a comment: \"quote\n", "(def xa-c-sym () '|a\n", "(def q () 2)|)\n", "(def xa-c-after () 1)\n");
  [[maybe_unused]] const auto _w7d = al_write_file(sh::path_join(dd_src, "xa_c.aln"), dd_embed);
  const auto dd3c = xrt_dup_defs_check(al_narrow<std::string>(dd_root));
  const auto f14c = xrt_st_check(
    (al_at_c<0>(dd3c) == int64_t{0}),
    "case3c dup_defs_check counted text inside a multi-line literal",
    f14
  );
  [[maybe_unused]] const auto _w7e = al_write_file(sh::path_join(dd_src, "xa_c.aln"), al_cat(dd_embed, "(def q () 9)\n"));
  const auto dd3d = xrt_dup_defs_check(al_narrow<std::string>(dd_root));
  const auto f14d = xrt_st_check(
    al_and(
      (!(al_at_c<0>(dd3d) == int64_t{0})),
      [&]() -> AlVal {
        return s::contains(al_at_c<1>(dd3d), "\nq\n");
      }
    ),
    "case3d dup_defs_check missed a repeat after a multi-line literal",
    f14c
  );
  [[maybe_unused]] const auto _w7f = al_write_file(sh::path_join(dd_src, "xa_c.aln"), "(def xa-c-bad () \"never closed\n(def q () 1)\n");
  const auto dd3e = xrt_dup_defs_check(al_narrow<std::string>(dd_root));
  const auto f14e = xrt_st_check(
    al_and(
      (!(al_at_c<0>(dd3e) == int64_t{0})),
      [&]() -> AlVal {
        return s::contains(al_at_c<1>(dd3e), "unterminated string");
      }
    ),
    "case3e dup_defs_check accepted a file that ends inside a string literal",
    f14d
  );
  [[maybe_unused]] const auto _w7g = al_write_file(sh::path_join(dd_src, "xa_c.aln"), dd_embed);
  return f14e;
}

/// Run summary-selftest Cases 4-6b covering parallel wave throttling, ordering, LOG_SAVE_PATH, failures, SIGKILL, and mixed actors.
// local
// effects: (!io !fs !exec !actors !try)
[[nodiscard]] AlVal xrt_st_wave_cases(auto tdir, auto dd_root, auto dd_src, auto f) {
  const auto p4_log = sh::path_join(tdir, "p4.log");
  const auto s4a = xrt_run_wave(
    xrt_new_state(true),
    int64_t{2},
    std::vector<XrtJob>{
      xrt_cmd_job(
        "fake-p1",
        "",
        XrtStrList{"/bin/sh", "-c", "sleep 0.25 2>/dev/null || true; echo ok1"},
        nullptr,
        nullptr,
        nullptr
      ),
      xrt_cmd_job(
        "fake-p2",
        "",
        XrtStrList{
          "/bin/sh",
          "-c",
          "sleep 0.1 2>/dev/null || true; echo \"IR-VERIFY PASS (1 ms): elf_vs_gas=SKIPPED(objdump not found)\"",
        },
        nullptr,
        nullptr,
        nullptr
      ),
      xrt_cmd_job(
        "fake-p3",
        "",
        XrtStrList{
          "/bin/sh",
          "-c",
          "echo \"  [SKIP] a check: node not found\"; echo \"  [SKIP] b check: as not found\"",
        },
        nullptr,
        nullptr,
        nullptr
      ),
      xrt_cmd_job(
        "fake-p4",
        p4_log,
        XrtStrList{"/bin/sh", "-c", "echo saved-line; exit 0"},
        nullptr,
        nullptr,
        nullptr
      ),
    }
  );
  const auto r4 = xrt_summary(s4a);
  const auto l4 = s::split_lines(xrt_captured_text(al_tail(r4)));
  const auto i4a = xrt_line_index(l4, ">>> fake-p1", int64_t{0});
  const auto i4b = xrt_line_index(l4, ">>> fake-p2", int64_t{0});
  const auto i4c = xrt_line_index(l4, ">>> fake-p3", int64_t{0});
  const auto i4d = xrt_line_index(l4, ">>> fake-p4", int64_t{0});
  const auto f15 = xrt_st_check(xrt_has_pass_dur_line_p(l4, "fake-p1"), "case4 wave clean PASS", f);
  const auto f16 = xrt_st_check(
    xrt_has_prefix_line_p(l4, "[PASS-WITH-SKIPS] fake-p2 (1 skipped: objdump"),
    "case4 wave ir skip",
    f15
  );
  const auto f17 = xrt_st_check(
    xrt_has_prefix_line_p(l4, "[PASS-WITH-SKIPS] fake-p3 (2 skipped: as, node"),
    "case4 wave two skips",
    f16
  );
  const auto f18 = xrt_st_check(
    xrt_has_pass_dur_line_p(l4, "fake-p4"),
    "case4 wave throttled 4th job",
    f17
  );
  const auto f19 = xrt_st_check(
    xrt_has_prefix_line_p(l4, "SKIPPED: 3 skipped check(s) in 2 step(s)"),
    "case4 wave SKIPPED list",
    f18
  );
  const auto f20 = xrt_st_check(
    xrt_has_prefix_line_p(l4, "PASSED-WITH-SKIPS: "),
    "case4 wave final headline",
    f19
  );
  const auto f21 = xrt_st_check(
    (!(al_truthy(xrt_has_prefix_line_p(l4, "all steps passed")))),
    "case4 wave no plain all-passed",
    f20
  );
  const auto f22 = xrt_st_check((al_head(r4) == int64_t{0}), "case4 wave skip rc must stay 0", f21);
  const auto f23 = xrt_st_check(
    ((i4a >= int64_t{0}) && (i4b > i4a) && (i4c > i4b) && (i4d > i4c)),
    "case4 wave ordering broken",
    f22
  );
  const auto p4_body = sh::read_file_or(p4_log, nullptr);
  const auto p4_rc = sh::read_file_or(al_cat(p4_log, ".rc"), nullptr);
  const auto p4_ok = al_and(
    al_is_str(p4_body),
    [&]() -> AlVal {
      return al_and(
        al_is_str(p4_rc),
        [&]() -> AlVal {
          return al_and(
            xrt_has_exact_line_p(s::split_lines(p4_body), "saved-line"),
            [&]() -> AlVal {
              return al_equal(s::trim(p4_rc), "0");
            }
          );
        }
      );
    }
  );
  const auto f24 = xrt_st_check(p4_ok, "case4 wave LOG_SAVE_PATH not captured", f23);
  const auto s5a = xrt_run_wave(
    xrt_new_state(true),
    int64_t{3},
    std::vector<XrtJob>{
      xrt_cmd_job(
        "fake-ok1",
        "",
        XrtStrList{"/bin/sh", "-c", "sleep 0.2 2>/dev/null || true; echo ok1"},
        nullptr,
        nullptr,
        nullptr
      ),
      xrt_cmd_job(
        "fake-bad2",
        "",
        XrtStrList{"/bin/sh", "-c", "sleep 0.05 2>/dev/null || true; echo boom; exit 3"},
        nullptr,
        nullptr,
        nullptr
      ),
      xrt_cmd_job(
        "fake-ok3",
        "",
        XrtStrList{"/bin/sh", "-c", "echo ok3"},
        nullptr,
        nullptr,
        nullptr
      ),
    }
  );
  const auto r5 = xrt_summary(s5a);
  const auto l5 = s::split_lines(xrt_captured_text(al_tail(r5)));
  const auto i5a = xrt_line_index(l5, ">>> fake-ok1", int64_t{0});
  const auto i5b = xrt_line_index(l5, ">>> fake-bad2", int64_t{0});
  const auto i5c = xrt_line_index(l5, ">>> fake-ok3", int64_t{0});
  const auto f25 = xrt_st_check(xrt_has_pass_dur_line_p(l5, "fake-ok1"), "case5 ok1", f24);
  const auto f26 = xrt_st_check(xrt_has_exact_line_p(l5, "[FAIL] fake-bad2 (rc=3)"), "case5 bad2", f25);
  const auto f27 = xrt_st_check(xrt_has_pass_dur_line_p(l5, "fake-ok3"), "case5 ok3", f26);
  const auto f28 = xrt_st_check(xrt_has_exact_line_p(l5, "FAILED steps:"), "case5 failed headline", f27);
  const auto f29 = xrt_st_check((al_head(r5) == int64_t{1}), "case5 wave fail rc must be 1", f28);
  const auto f30 = xrt_st_check(
    ((i5a >= int64_t{0}) && (i5b > i5a) && (i5c > i5b)),
    "case5 wave ordering broken",
    f29
  );
  const auto s6a = xrt_run_wave(
    xrt_new_state(true),
    int64_t{0},
    std::vector<XrtJob>{
      xrt_cmd_job(
        "fake-killed",
        "",
        XrtStrList{"/bin/sh", "-c", "kill -9 $$"},
        nullptr,
        nullptr,
        nullptr
      ),
      xrt_cmd_job(
        "fake-ok6",
        "",
        XrtStrList{"/bin/sh", "-c", "echo ok6"},
        nullptr,
        nullptr,
        nullptr
      ),
    }
  );
  const auto r6 = xrt_summary(s6a);
  const auto l6 = s::split_lines(xrt_captured_text(al_tail(r6)));
  const auto f31 = xrt_st_check(xrt_has_fail_pos_rc_line_p(l6, "fake-killed"), "case6 killed FAIL", f30);
  const auto f32 = xrt_st_check(xrt_has_pass_dur_line_p(l6, "fake-ok6"), "case6 ok PASS", f31);
  const auto f33 = xrt_st_check((al_head(r6) == int64_t{1}), "case6 SIGKILLed job rc must be 1", f32);
  [[maybe_unused]] const auto _w8 = al_write_file(sh::path_join(dd_src, "xa_b.aln"), "(def r () 2)\n");
  const auto s6b = xrt_run_wave(
    xrt_new_state(true),
    int64_t{2},
    std::vector<XrtJob>{
      xrt_cmd_job(
        "actor-cmd1",
        "",
        XrtStrList{"/bin/sh", "-c", "sleep 0.1 2>/dev/null || true; echo a1"},
        nullptr,
        nullptr,
        nullptr
      ),
      xrt_mk_job(al_sym("dup-defs"), "actor-dup-clean", "", dd_root),
      xrt_cmd_job(
        "actor-cmd2",
        "",
        XrtStrList{"/bin/sh", "-c", "echo a2"},
        nullptr,
        nullptr,
        nullptr
      ),
    }
  );
  const auto r6b = xrt_summary(s6b);
  const auto l6b = s::split_lines(xrt_captured_text(al_tail(r6b)));
  const auto i6a = xrt_line_index(l6b, ">>> actor-cmd1", int64_t{0});
  const auto i6b = xrt_line_index(l6b, ">>> actor-dup-clean", int64_t{0});
  const auto i6c = xrt_line_index(l6b, ">>> actor-cmd2", int64_t{0});
  return xrt_st_check(
    al_and(
      (al_head(r6b) == int64_t{0}),
      [&]() -> AlVal {
        return al_and(
          xrt_has_pass_dur_line_p(l6b, "actor-dup-clean"),
          [&]() -> AlVal {
            return ((i6a >= int64_t{0}) && (i6b > i6a) && (i6c > i6b));
          }
        );
      }
    ),
    "case6b heterogeneous actor wave",
    f33
  );
}

/// Run summary-selftest Cases 7-8 covering invalid CLI flags, empty ALIEN_TEST_JOBS, cap16, and result-list mismatches.
// local
// effects: (!io !fs !exec !try)
[[nodiscard]] AlVal xrt_st_cli_and_accounting_cases(auto self_exe, auto f) {
  const auto bad_cases = al_list(
    al_cons("-j ''", al_list("-j", "", "deps")),
    al_cons("--jobs ''", al_list("--jobs", "", "deps")),
    al_cons("-j 0", al_list("-j", "0", "deps")),
    al_cons("-j0", al_list("-j0", "deps")),
    al_cons("-j abc", al_list("-j", "abc", "deps")),
    al_cons("-j huge", al_list("-j", "100000000000000000000", "deps")),
    al_cons("--jobs=", al_list("--jobs=", "deps")),
    al_cons("--jobs 10000", al_list("--jobs", "10000", "deps")),
    al_cons("-j missing", al_list("-j")),
    al_cons("--jobs missing", al_list("--jobs")),
    al_cons("--gc-size abc", al_list("--gc-size", "abc", "deps")),
    al_cons("--gc-thresh -1", al_list("--gc-thresh", "-1", "deps")),
    al_cons("--gc-size=65536", al_list("--gc-size=65536", "deps"))
  );
  const auto f35 = xrt_st_bad_cli_loop(self_exe, bad_cases, f);
  const auto r7_env = sh::exec_env(al_list(al_cons("ALIEN_TEST_JOBS", "")), al_list(self_exe, "deps"), "");
  const auto f36 = xrt_st_check(
    (al_at_c<0>(r7_env) == int64_t{2}),
    al_cat("case7 empty ALIEN_TEST_JOBS must exit 2 (got ", al_str(al_at_c<0>(r7_env)), ")"),
    f35
  );
  const auto f37 = xrt_st_check(
    ((xrt_cap16(int64_t{34}) == int64_t{16}) &&
      (xrt_cap16(int64_t{3}) == int64_t{3}) &&
      (xrt_cap16(int64_t{0}) == int64_t{1}) &&
      (xrt_cap16(int64_t{-5}) == int64_t{1})),
    "case7 cap16 broken",
    f36
  );
  const auto probe_jobs = al_list(xrt_cmd_job("expected", "", {}, nullptr, nullptr, nullptr));
  const auto probe_results = al_list(std::vector<AlVal>{"wrong", int64_t{0}, "", "", int64_t{0}});
  const auto probe_state = xrt_new_state(true);
  return xrt_st_check(
    ((al_head(xrt_summary(xrt_record_sh_results(probe_state, probe_jobs, nullptr))) == int64_t{1}) &&
      (al_head(xrt_summary(xrt_record_sh_results(probe_state, probe_jobs, probe_results))) == int64_t{1}) &&
      (al_head(xrt_summary(xrt_record_sh_results(probe_state, {}, probe_results))) == int64_t{1})),
    "case8 missing, mismatched, or extra results must fail",
    f37
  );
}

/// Comprehensive regression test of serial/parallel accounting, dup_defs, SIGKILL, LOG_SAVE_PATH, and CLI exit 2.
// effects: (!io !fs !exec !actors !try)
[[nodiscard]] AlVal xrt_cmd_summary_selftest(auto cfg) {
  const auto tdir = sh::mktemp_dir("alien-sst");
  if (al_is_null(tdir)) {
    (void)(al_print("[FAIL] summary-selftest: failed to create temp dir"));
    return int64_t{1};
  } else {
    const auto self_exe = al_get(cfg, "self-exe");
    const auto dd_root = sh::path_join(tdir, "dd");
    const auto dd_tools = sh::path_join(dd_root, "tools");
    const auto dd_src = sh::path_join(dd_root, "src");
    const auto f1 = xrt_st_serial_cases(int64_t{0});
    const auto f2 = xrt_st_dup_defs_cases(dd_root, dd_tools, dd_src, f1);
    const auto f3 = xrt_st_wave_cases(tdir, dd_root, dd_src, f2);
    const auto f4 = xrt_st_cli_and_accounting_cases(self_exe, f3);
    (void)(sh::rm_rf(tdir));
    if (f4 == int64_t{0}) {
      (void)(al_print("[PASS] alien-runner summary-selftest (serial+parallel clean/skip/fail/throttle/SIGKILL/CLI accounting)"));
      return int64_t{0};
    } else {
      return int64_t{1};
    }
  }
}

/// Standalone entrypoint supporting both build/alien-run invocation and native ELF64 compilation.
// effects: (!io !fs !exec !actors !try)
[[nodiscard]] AlVal xa_cli_main() {
  const auto argv = al_sys_argv();
  const auto prog = al_if(al_is_null(argv), [&]() { return "alien-runner"; }, [&]() { return al_head(argv); });
  const auto args = al_if(al_is_null(argv), [&]() { return nullptr; }, [&]() { return al_tail(argv); });
  const auto gc_eq_res = xrt_check_raw_gc_eq(args);
  if (!al_truthy(cli::ok_p(gc_eq_res))) {
    (void)(al_print_err(al_tail(gc_eq_res)));
    (void)(al_print_err(xrt_usage_text(prog)));
    return int64_t{2};
  } else {
    const auto parsed = cli::parse_args(args, xrt_cli_specs());
    if (!al_truthy(cli::ok_p(parsed))) {
      (void)(al_print_err(al_cat("ERROR: ", al_tail(parsed))));
      (void)(al_print_err(xrt_usage_text(prog)));
      return int64_t{2};
    } else {
      const auto opts = al_tail(parsed);
      if (al_truthy(al_get(opts, "help"))) {
        (void)(al_print(xrt_usage_text(prog)));
        return int64_t{0};
      } else {
        const auto gc_sz_res = xrt_validate_gc_opt("--gc-size", al_get(opts, "gc-size"));
        const auto gc_th_res = xrt_validate_gc_opt("--gc-thresh", al_get(opts, "gc-thresh"));
        if (!al_truthy(cli::ok_p(gc_sz_res))) {
          (void)(al_print_err(al_tail(gc_sz_res)));
          return int64_t{2};
        } else if (!al_truthy(cli::ok_p(gc_th_res))) {
          (void)(al_print_err(al_tail(gc_th_res)));
          return int64_t{2};
        } else {
          const auto pos = al_get(opts, "_pos");
          if (al_is_pair(pos) && (!al_is_null(al_tail(pos)))) {
            (void)(al_print_err(al_cat("ERROR: unexpected extra argument '", al_head(al_tail(pos)), "'")));
            (void)(al_print_err(xrt_usage_text(prog)));
            return int64_t{2};
          } else {
            const auto cmd = al_if(al_is_null(pos), [&]() { return "test"; }, [&]() { return al_head(pos); });
            if (!al_truthy(xrt_valid_cmd_p(cmd))) {
              (void)(al_print_err(al_cat("ERROR: unknown command '", cmd, "'")));
              (void)(al_print_err(xrt_usage_text(prog)));
              return int64_t{2};
            } else {
              const auto cfg = xrt_build_config(prog);
              const auto cli_jobs = al_get(opts, "jobs");
              const auto jobs_res = [&]() -> AlVal {
                if (!al_is_null(cli_jobs)) {
                  return xrt_validate_jobs(cli_jobs);
                } else if (al_truthy(al_get(cfg, "has-env-jobs"))) {
                  return xrt_validate_jobs(al_get(cfg, "env-jobs"));
                } else {
                  return cli::ok(xrt_detect_jobs_with(al_truthy(al_get(cfg, "has-omp-env"))));
                }
              }();
              if (!al_truthy(cli::ok_p(jobs_res))) {
                (void)(al_print_err(al_tail(jobs_res)));
                return int64_t{2};
              } else {
                const auto jobs = al_tail(jobs_res);
                if (al_equal(cmd, "web")) {
                  return xrt_cmd_web(cfg, jobs, opts);
                } else if (al_truthy(al_get(opts, "fast")) || al_truthy(al_get(opts, "full"))) {
                  (void)(al_print_err("ERROR: --fast and --full are only supported by web"));
                  return int64_t{2};
                } else if (al_equal(cmd, "deps")) {
                  return xrt_run_deps(al_get(cfg, "repo"), al_get(cfg, "aug-path"));
                } else if (al_equal(cmd, "summary-selftest")) {
                  return xrt_cmd_summary_selftest(cfg);
                } else if (al_equal(cmd, "test")) {
                  return xrt_cmd_test(cfg, jobs);
                } else if (al_equal(cmd, "examples")) {
                  return xrt_cmd_examples(cfg, jobs);
                } else if (al_equal(cmd, "verify")) {
                  return xrt_cmd_verify(cfg);
                } else if (al_equal(cmd, "all")) {
                  return xrt_cmd_all(cfg, jobs);
                } else if (al_equal(cmd, "fuzz")) {
                  return xrt_cmd_fuzz(cfg, jobs);
                } else {
                  (void)(al_print_err(xrt_usage_text(prog)));
                  return int64_t{2};
                }
              }
            }
          }
        }
      }
    }
  }
}

