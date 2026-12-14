// [Alien pure view (cpp) | 128 fns, 0 structs | 41 effectful]
// effects: sys-exec=5, spawn=3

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
inline void al_assert(bool ok, const char* kind) { if (!ok) throw std::runtime_error(kind); }
inline AlVal al_recv() { return nullptr; }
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
inline std::string al_hmac_sha256(const std::string&, const std::string&) { return std::string(32, '\0'); }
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
inline std::string al_bytes_u32(int64_t) { return std::string(4, '\0'); }
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
inline std::vector<AlVal> al_try_parse_lisp(const std::string&) { return {}; }
inline std::string al_read_file(const std::string&) { return {}; }
inline std::vector<AlVal> al_sys_exec(const AlVal&, const std::string&) { return {}; }
inline int64_t al_sys_time_ns() { return 0; }
inline AlVal al_sys_stat(const std::string&) { return nullptr; }
inline int64_t al_sys_unlink(const std::string&) { return 0; }
inline AlPid<> al_self() { return 0; }
template <typename... Args> inline AlPid<> al_spawn(Args&&...) { return 0; }
inline AlVal al_send(const AlVal&, const AlVal&) { return nullptr; }

[[nodiscard]] AlVal xal_compile_one_xao_mode(XalStrlist cmd, std::string out_xao2, std::string label, std::string cache_dir, std::string tag, std::string key, std::string ts, XalStrlist dd);
[[nodiscard]] bool xal_xif_trait_method_shape_p(auto m);
[[nodiscard]] bool xal_xif_ref_mark_p(auto m);
[[nodiscard]] bool xal_xif_proper_list_p(auto xs);
[[nodiscard]] bool xal_xif_records_ok_p(auto stk, int64_t n);
[[nodiscard]] AlVal xal_xif_push_elems(auto xs, auto rem);
[[nodiscard]] AlVal xal_xif_stub_param_types(auto ps, auto acc);
[[nodiscard]] bool xal_xif_rec_head_p(auto h);

/// Send one initial job to each spawned actor worker and return remaining queued jobs plus active count.
// effects: !actors
template <typename A = AlVal>
[[nodiscard]] std::tuple<AlVal, AlVal> xal_dispatch_init(std::vector<AlPid<>> pids, std::vector<A> jobs, int64_t pending) {
  if (al_list_empty(pids) || al_list_empty(jobs)) {
    return std::make_tuple(jobs, pending);
  } else {
    (void)(al_send(al_head(pids), al_head(jobs)));
    return xal_dispatch_init(al_tail(pids), al_tail(jobs), al_fx_add(pending, int64_t{1}));
  }
}

/// 8a. Parallel Source Content Hashing (keeps 3.5MB+ source strings OFF main thread GC heap!)
/// Read a regular source file under xa-try, returning nil on missing, non-regular (dir/FIFO/device), or I/O error.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xal_read_input(std::string path) {
  if (!al_truthy(xal_reg_stat_p(xal_stat_quiet(path)))) {
    return nullptr;
  } else {
    const auto result = al_try([=]() -> AlVal {
      return al_read_file(path);
    });
    if (al_eq(al_at_c<0>(result), al_sym("ok"))) {
      return al_at_c<1>(result);
    } else {
      return nullptr;
    }
  }
}

/// Stat and read a regular file without !try for worker actor contexts (rejecting directories, FIFOs, and devices).
// effects: !fs-ro
[[nodiscard]] AlVal xal_read_input_notry(std::string path) {
  const auto st = al_sys_stat(path);
  if (!al_truthy(xal_reg_stat_p(st))) {
    return nullptr;
  } else {
    return al_read_file(path);
  }
}

/// Stat, read, and SHA-256 hash a worker's assigned batch of source files off the main heap.
// effects: (!fs-ro !try)
[[nodiscard]] std::vector<AlVal> xal_hash_batch_loop(std::vector<XalIntstrpair> items, XalVeclist acc) {
  if (al_list_empty(items)) {
    return std::vector<AlVal>{al_sym("ok"), al_reverse(acc)};
  } else {
    const auto it = al_head(items);
    const auto idx = al_head(it);
    const auto p = al_tail(it);
    const auto st = xal_stat_quiet(p);
    if (!al_truthy(xal_reg_stat_p(st))) {
      return std::vector<AlVal>{
        al_sym("err"),
        idx,
        al_cat("Source file not found or not a regular file: ", p),
      };
    } else {
      const auto sz = al_head(st);
      const auto mt = al_head(al_tail(st));
      const auto src = xal_read_input(p);
      if (al_is_null(src)) {
        return std::vector<AlVal>{al_sym("err"), idx, al_cat("Cannot read source file: ", p)};
      } else {
        return xal_hash_batch_loop(
          al_tail(items),
          al_cons(std::vector<AlVal>{idx, p, sz, mt, xal_hash16(src)}, acc)
        );
      }
    }
  }
}

/// Actor worker entrypoint that hashes a batch of source files and replies to the coordinator.
// effects: (!fs-ro !actors !try)
[[nodiscard]] AlVal xal_hash_worker_fn(AlPid<> parent, std::vector<XalIntstrpair> batch) {
  return al_send(parent, xal_hash_batch_loop(batch, nullptr));
}

/// Prepend an item into bucket bi of a round-robin worker batch vector.
template <typename A = AlVal>
[[nodiscard]] std::vector<std::vector<A>> xal_bucket_add(std::vector<std::vector<A>> bvec, int64_t bi, A item) {
  return al_put(bvec, bi, al_cons(item, al_at(bvec, bi)));
}

/// Partition manifest paths round-robin across nw worker buckets for parallel content hashing.
[[nodiscard]] std::vector<AlVal> xal_split_batches_loop(XalStrlist paths, int64_t idx, int64_t nw, std::vector<std::vector<XalIntstrpair>> bvec) {
  const std::vector<AlVal> result = [&]() -> std::vector<AlVal> {
    if (al_is_null(paths)) {
      return al_narrow<std::vector<AlVal>>(bvec);
    } else {
      const auto bi = al_mod(idx, nw);
      return xal_split_batches_loop(
        al_tail(paths),
        al_fx_add(idx, int64_t{1}),
        nw,
        xal_bucket_add(bvec, bi, al_cons(idx, al_head(paths)))
      );
    }
  }();
  al_assert((!al_list_empty(al_list(xal_intstrpair))), "ensures");
  return result;
}

/// Allocate a vector of n nil slots to hold worker job buckets.
[[nodiscard]] std::vector<AlVal> xal_make_nil_vec_loop(int64_t n, std::vector<std::vector<XalIntstrpair>> acc) {
  const std::vector<AlVal> result = [&]() -> std::vector<AlVal> {
    if (n <= int64_t{0}) {
      return al_vec_from_list(acc);
    } else {
      return xal_make_nil_vec_loop(al_fx_sub(n, int64_t{1}), al_cons(nullptr, acc));
    }
  }();
  al_assert((!al_list_empty(al_list(xal_intstrpair))), "ensures");
  return result;
}

/// Spawn one content-hashing actor per populated bucket.
// effects: (!fs-ro !actors !try)
[[nodiscard]] AlVal xal_spawn_hash_batches(std::vector<std::vector<XalIntstrpair>> bvec, int64_t i, int64_t nw, AlPid<> parent) {
  if (i >= nw) {
    return nullptr;
  } else {
    (void)(al_spawn(xal_hash_worker_fn, al_list(parent, al_reverse(al_at(bvec, i)))));
    return xal_spawn_hash_batches(bvec, al_fx_add(i, int64_t{1}), nw, parent);
  }
}

/// Merge a worker's returned (idx, path, size, mtime, hash16) records into the index map.
[[nodiscard]] XalIdxvecmap xal_insert_hash_batch(XalVeclist ents, XalIdxvecmap hmap) {
  if (al_is_null(ents)) {
    return hmap;
  } else {
    const auto e = al_head(ents);
    return xal_insert_hash_batch(al_tail(ents), al_put(hmap, al_at_c<0>(e), e));
  }
}

/// Collect results from all spawned hashing workers, preserving the lowest-index I/O error if any.
// effects: !actors
[[nodiscard]] std::tuple<AlVal, AlVal> xal_recv_hash_batches(int64_t rem, XalIdxvecmap hmap, int64_t best_idx, auto first_err) {
  if (rem <= int64_t{0}) {
    return std::make_tuple(hmap, first_err);
  } else {
    const auto res = [&]() -> AlVal {
      const auto xar_msg = al_recv(); // recv-match
      if (al_is_vec(xar_msg) && (al_len(xar_msg) == int64_t{3}) && al_eq(al_at_c<0>(xar_msg), al_sym("err")) && true && true) {
        const auto idx = al_at_c<1>(xar_msg);
        const auto msg = al_at_c<2>(xar_msg);
        return std::vector<AlVal>{nullptr, idx, msg};
      }
      if (al_is_vec(xar_msg) && (al_len(xar_msg) == int64_t{2}) && al_eq(al_at_c<0>(xar_msg), al_sym("ok")) && true) {
        const auto items = al_at_c<1>(xar_msg);
        return std::vector<AlVal>{true, int64_t{-1}, items};
      }
      return nullptr;
    }();
    if (al_truthy(al_at_c<0>(res))) {
      return xal_recv_hash_batches(
        al_fx_sub(rem, int64_t{1}),
        xal_insert_hash_batch(al_at_c<2>(res), hmap),
        best_idx,
        first_err
      );
    } else {
      const auto eidx = al_at_c<1>(res);
      if ((best_idx < int64_t{0}) || (eidx < best_idx)) {
        return xal_recv_hash_batches(al_fx_sub(rem, int64_t{1}), hmap, eidx, al_at_c<2>(res));
      } else {
        return xal_recv_hash_batches(al_fx_sub(rem, int64_t{1}), hmap, best_idx, first_err);
      }
    }
  }
}

/// Reconstruct the manifest-ordered fstats list from the index-keyed hash result map.
[[nodiscard]] XalVeclist xal_collect_ordered_fstats(XalIdxvecmap hmap, int64_t i, int64_t n, XalVeclist acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    return xal_collect_ordered_fstats(
      hmap,
      al_fx_add(i, int64_t{1}),
      n,
      al_cons(al_get(hmap, i), acc)
    );
  }
}

/// Stat, read, and SHA-256 hash manifest source files sequentially, retaining in-memory sources up to 4 MiB total.
// effects: (!fs-ro !try)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xal_hash_seq_fstats_srcs(XalStrlist paths, int64_t idx, XalVeclist acc, auto src_map, int64_t tot_sz) {
  if (al_is_null(paths)) {
    return std::make_tuple(al_reverse(acc), src_map, nullptr);
  } else {
    const auto p = al_head(paths);
    const auto st = xal_stat_quiet(p);
    if (!al_truthy(xal_reg_stat_p(st))) {
      return std::make_tuple(nullptr, nullptr, al_cat("Source file not found or not a regular file: ", p));
    } else {
      const auto sz = al_head(st);
      const auto mt = al_head(al_tail(st));
      const auto src = xal_read_input(p);
      if (al_is_null(src)) {
        return std::make_tuple(nullptr, nullptr, al_cat("Cannot read source file: ", p));
      } else {
        const auto ntot = al_fx_add(tot_sz, al_len(src));
        const auto nsmap = al_if(((!al_is_null(src_map)) && (ntot <= int64_t{4194304})), [&]() { return al_put(src_map, idx, src); }, [&]() { return nullptr; });
        return xal_hash_seq_fstats_srcs(
          al_tail(paths),
          al_fx_add(idx, int64_t{1}),
          al_cons(std::vector<AlVal>{idx, p, sz, mt, xal_hash16(src)}, acc),
          nsmap,
          ntot
        );
      }
    }
  }
}

/// Hash manifest sources sequentially reusing already-probed `(path . stat)` tuples (re-statting on any size change).
// local
// effects: (!fs-ro !try)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xal_hash_seq_fstats_pre(std::vector<AlVal> psts, int64_t idx, XalVeclist acc, auto src_map, int64_t tot_sz) {
  if (al_list_empty(psts)) {
    return std::make_tuple(al_reverse(acc), src_map, nullptr);
  } else {
    const auto ps = al_head(psts);
    const auto p = al_head(ps);
    const auto st0 = al_tail(ps);
    const auto src = xal_read_input(p);
    if (al_is_null(src)) {
      return std::make_tuple(nullptr, nullptr, al_cat("Cannot read source file: ", p));
    } else {
      const auto st = al_if((al_len(src) == al_head(st0)), [&]() { return st0; }, [&]() { return xal_stat_quiet(p); });
      if (!al_truthy(xal_reg_stat_p(st))) {
        return std::make_tuple(nullptr, nullptr, al_cat("Cannot stat source file: ", p));
      } else {
        const auto sz = al_head(st);
        const auto mt = al_head(al_tail(st));
        const auto ntot = al_fx_add(tot_sz, al_len(src));
        const auto nsmap = al_if(((!al_is_null(src_map)) && (ntot <= int64_t{4194304})), [&]() { return al_put(src_map, idx, src); }, [&]() { return nullptr; });
        return xal_hash_seq_fstats_pre(
          al_tail(psts),
          al_fx_add(idx, int64_t{1}),
          al_cons(std::vector<AlVal>{idx, p, sz, mt, xal_hash16(src)}, acc),
          nsmap,
          ntot
        );
      }
    }
  }
}

/// Collect `(path . stat)` tuples while total size stays below `remaining`; returns reversed list or nil when exceeded/missing.
// local
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xal_source_work_collect(XalStrlist paths, int64_t remaining, auto acc) {
  if (al_is_null(paths)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(paths);
    const auto st = xal_stat_quiet(p);
    if ((!al_truthy(xal_reg_stat_p(st))) || (al_head(st) >= remaining)) {
      return nullptr;
    } else {
      return xal_source_work_collect(
        al_tail(paths),
        al_fx_sub(remaining, al_head(st)),
        al_cons(al_cons(p, st), acc)
      );
    }
  }
}

/// Keep low-volume sources in RAM to avoid reading and hashing them again after a plan miss.
// effects: (!fs-ro !actors !try)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xal_hash_all_sources_with_srcs(XalStrlist paths, int64_t workers) {
  const auto n = xal_list_len(paths);
  if ((workers <= int64_t{1}) || (n < int64_t{16})) {
    return xal_hash_seq_fstats_srcs(paths, int64_t{0}, nullptr, AlMap{}, int64_t{0});
  } else if (n <= int64_t{64}) {
    const auto psts = xal_source_work_collect(paths, int64_t{1048576}, nullptr);
    if (!al_is_null(psts)) {
      return xal_hash_seq_fstats_pre(psts, int64_t{0}, nullptr, AlMap{}, int64_t{0});
    } else {
      const auto nw = xal_min2(workers, n);
      const auto bvec = xal_split_batches_loop(paths, int64_t{0}, nw, xal_make_nil_vec_loop(nw, {}));
      (void)(xal_spawn_hash_batches(bvec, int64_t{0}, nw, al_self()));
      const auto [hmap, err] = xal_recv_hash_batches(nw, AlMap{}, int64_t{-1}, nullptr);
      if (al_truthy(err)) {
        return std::make_tuple(nullptr, nullptr, err);
      } else {
        return std::make_tuple(xal_collect_ordered_fstats(hmap, int64_t{0}, n, nullptr), nullptr, nullptr);
      }
    }
  } else {
    const auto nw = xal_min2(workers, n);
    const auto bvec = xal_split_batches_loop(paths, int64_t{0}, nw, xal_make_nil_vec_loop(nw, {}));
    (void)(xal_spawn_hash_batches(bvec, int64_t{0}, nw, al_self()));
    const auto [hmap, err] = xal_recv_hash_batches(nw, AlMap{}, int64_t{-1}, nullptr);
    if (al_truthy(err)) {
      return std::make_tuple(nullptr, nullptr, err);
    } else {
      return std::make_tuple(xal_collect_ordered_fstats(hmap, int64_t{0}, n, nullptr), nullptr, nullptr);
    }
  }
}

/// 8a2. Parallel Signature Scanning (workers read their own file path, zero main-heap src garbage!)
/// Re-read a source file under xa-try and verify its SHA-256 still matches the pre-hashed expected digest (TOCTOU guard).
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xal_read_matching_source(std::string path, std::string expected) {
  const auto source = xal_read_input(path);
  if (al_truthy(source) && al_equal(xal_hash16(source), expected)) {
    return source;
  } else {
    return nullptr;
  }
}

/// Re-read a source file without !try and verify its SHA-256 matches the expected digest (TOCTOU guard).
// effects: !fs-ro
[[nodiscard]] AlVal xal_read_matching_source_notry(std::string path, std::string expected) {
  const auto source = xal_read_input_notry(path);
  if (al_truthy(source) && al_equal(xal_hash16(source), expected)) {
    return source;
  } else {
    return nullptr;
  }
}

/// Verify a job's source file has not changed (or reuse pre-verified src-map entry) and run the signature scanner.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xal_scan_matching_source_with(auto job, auto src_map) {
  const auto cached = al_if(al_truthy(src_map), [&]() { return al_get(src_map, al_at_c<0>(job)); }, [&]() { return nullptr; });
  const auto source = al_or(
    cached,
    [&]() -> AlVal {
      return xal_read_matching_source(al_at_c<1>(job), al_at_c<4>(job));
    }
  );
  if (al_is_null(source)) {
    return nullptr;
  } else {
    return xal_scan_summary(source, al_at_c<2>(job), al_at_c<3>(job), al_at_c<4>(job));
  }
}

/// Verify a job's source file has not changed and run the signature scanner to build its XSG8 summary.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xal_scan_matching_source(std::vector<AlVal> job) {
  return xal_scan_matching_source_with(job, nullptr);
}

/// Actor worker loop receiving signature-scan jobs and replying with scanned summaries until nil shutdown.
// effects: (!fs-ro !actors !try)
[[nodiscard]] AlVal xal_scan_worker_loop(AlPid<> parent) {
  const auto cont = [&]() -> AlVal {
    const auto xar_msg = al_recv(); // recv-match
    if (al_is_null(xar_msg)) {
      return nullptr;
    }
    const auto job = xar_msg;
    (void)(al_send(parent, std::vector<AlVal>{
      al_sym("ok"),
      al_self(),
      al_at_c<0>(job),
      xal_scan_matching_source(job),
    }));
    return true;
  }();
  if (al_truthy(cont)) {
    return xal_scan_worker_loop(parent);
  } else {
    return nullptr;
  }
}

/// Coordinator loop feeding signature-scan misses to workers and collecting indexed scan results.
// effects: !actors
[[nodiscard]] std::unordered_map<int64_t, AlVal> xal_scan_pool_loop(XalVeclist rem_jobs, int64_t pending, std::unordered_map<int64_t, AlVal> res_map) {
  if (pending <= int64_t{0}) {
    return res_map;
  } else {
    const auto msg = [&]() -> AlVal {
      const auto xar_msg = al_recv(); // recv-match
      if (al_is_vec(xar_msg) && (al_len(xar_msg) == int64_t{4}) && al_eq(al_at_c<0>(xar_msg), al_sym("ok")) && true && true && true) {
        const auto wpid = al_at_c<1>(xar_msg);
        const auto idx = al_at_c<2>(xar_msg);
        const auto sum = al_at_c<3>(xar_msg);
        return std::vector<AlVal>{wpid, idx, sum};
      }
      return nullptr;
    }();
    const auto wpid = al_at_c<0>(msg);
    const auto idx = al_at_c<1>(msg);
    const auto sum = al_at_c<2>(msg);
    const auto nmap = al_put(res_map, idx, sum);
    if (al_is_null(rem_jobs)) {
      (void)(al_send(wpid, nullptr));
      return xal_scan_pool_loop(nullptr, al_fx_sub(pending, int64_t{1}), nmap);
    } else {
      (void)(al_send(wpid, al_head(rem_jobs)));
      return xal_scan_pool_loop(al_tail(rem_jobs), pending, nmap);
    }
  }
}

/// Scan signature-cache misses sequentially, reusing in-memory src-map entries when available.
// effects: (!fs-ro !try)
[[nodiscard]] std::unordered_map<int64_t, AlVal> xal_run_scan_seq_with(XalVeclist misses, auto src_map, std::unordered_map<int64_t, AlVal> acc) {
  if (al_is_null(misses)) {
    return acc;
  } else {
    const auto job = al_head(misses);
    const auto sum = xal_scan_matching_source_with(job, src_map);
    return xal_run_scan_seq_with(al_tail(misses), src_map, al_put(acc, al_at_c<0>(job), sum));
  }
}

/// Spawn n actor workers for parallel Lisp signature scanning.
// effects: (!fs-ro !actors !try)
[[nodiscard]] std::vector<AlPid<>> xal_spawn_scan_workers(AlPid<> parent, int64_t n, std::vector<AlPid<>> acc) {
  if (n <= int64_t{0}) {
    return acc;
  } else {
    return xal_spawn_scan_workers(
      parent,
      al_fx_sub(n, int64_t{1}),
      al_cons(al_spawn(xal_scan_worker_loop, al_list(parent)), acc)
    );
  }
}

/// Scan all signature-cache misses sequentially (when src-map is available or small) or via an LPT-sorted actor pool.
// effects: (!fs-ro !actors !try)
[[nodiscard]] std::unordered_map<int64_t, AlVal> xal_run_scan_misses_with(XalVeclist misses, int64_t workers, auto src_map) {
  if (al_is_null(misses)) {
    return {};
  } else if ((!al_is_null(src_map)) || (workers <= int64_t{1}) || al_is_null(al_tail(misses))) {
    return xal_run_scan_seq_with(misses, src_map, {});
  } else {
    const auto sorted = xal_sort_vdesc(misses, int64_t{2});
    const auto nw = xal_min2(workers, xal_list_len(sorted));
    const auto pids = xal_spawn_scan_workers(al_self(), nw, {});
    const auto [rem, pend] = xal_dispatch_init(pids, sorted, int64_t{0});
    return xal_scan_pool_loop(rem, pend, {});
  }
}

/// 8b. Parallel XAO Compilation (sys-exec -> parse XAO1 -> encode XAO7 -> atomic write)
/// Return the last maxn bytes of compiler stdout/stderr for concise error diagnostics.
[[nodiscard]] std::string xal_tail_str(std::string s, int64_t maxn) {
  const auto n = al_len(s);
  if (n <= maxn) {
    return s;
  } else {
    return al_sub(s, al_fx_sub(n, maxn), n);
  }
}

/// Map an XAO1 text compiler entrypoint name to its direct binary XAO7 counterpart.
[[nodiscard]] AlVal xal_xao6_entry_name(std::string fn) {
  if (al_equal(fn, "xa-compile-xao-a64")) {
    return "xa-compile-xao7-a64";
  } else if (al_equal(fn, "xa-compile-xao-air-x64")) {
    return "xa-compile-xao7-air-x64";
  } else if (al_equal(fn, "xa-compile-xao-a64-xme")) {
    return "xa-compile-xao7-a64-xme";
  } else if (al_equal(fn, "xa-compile-xao-air-x64-xme")) {
    return "xa-compile-xao7-air-x64-xme";
  } else if (al_equal(fn, "xa-compile-stdlib-xao-a64")) {
    return "xa-compile-stdlib-xao7-a64";
  } else if (al_equal(fn, "xa-compile-stdlib-xao-air-x64")) {
    return "xa-compile-stdlib-xao7-air-x64";
  } else if (al_equal(fn, "xa-compile-rt-xao-a64")) {
    return "xa-compile-rt-xao7-a64";
  } else if (al_equal(fn, "xa-compile-rt-xao-air-x64")) {
    return "xa-compile-rt-xao7-air-x64";
  } else if (al_equal(fn, "xa-compile-rt-acr-xao-air-x64")) {
    return "xa-compile-rt-acr-xao7-air-x64";
  } else {
    return nullptr;
  }
}

/// Return whether a compiler argv token consumes the following argument as its value.
// local
[[nodiscard]] bool xal_xao6_val_flag_p(std::string a) {
  return (al_equal(a, "--arg") ||
    al_equal(a, "--args") ||
    al_equal(a, "--int-arg") ||
    al_equal(a, "--file-arg") ||
    al_equal(a, "--file-arg2") ||
    al_equal(a, "--aln-file-arg") ||
    al_equal(a, "--aln-manifest") ||
    al_equal(a, "--out") ||
    al_equal(a, "--out-elf") ||
    al_equal(a, "--out-elf-hex") ||
    al_equal(a, "--out-elf-raw") ||
    al_equal(a, "--jit-aln") ||
    al_equal(a, "--gc-size") ||
    al_equal(a, "--gc-thresh") ||
    al_equal(a, "-s") ||
    al_equal(a, "--bench"));
}

/// Scan compiler argv tokens after argv[0] for `--call <fn>` and rewrite `<fn>` to its direct XAO7 entrypoint.
// local
[[nodiscard]] XalStrlist xal_xao6_cmd_loop(XalStrlist args, XalStrlist rev_pfx) {
  if (al_is_null(args)) {
    return nullptr;
  } else {
    const auto a = al_head(args);
    const auto rest = al_tail(args);
    if (al_equal(a, "--")) {
      return nullptr;
    } else if (al_equal(a, "--call") && al_is_pair(rest)) {
      const auto x6 = xal_xao6_entry_name(al_head(rest));
      if (al_truthy(x6)) {
        return al_append(al_reverse(rev_pfx), al_cons("--call", al_cons(x6, al_tail(rest))));
      } else {
        return {};
      }
    } else if (xal_xao6_val_flag_p(a) && al_is_pair(rest)) {
      return xal_xao6_cmd_loop(al_tail(rest), al_cons(al_head(rest), al_cons(a, rev_pfx)));
    } else {
      return xal_xao6_cmd_loop(rest, al_cons(a, rev_pfx));
    }
  }
}

/// Rewrite a compiler argv list to try the direct binary XAO7 entrypoint when available.
[[nodiscard]] XalStrlist xal_xao6_cmd(XalStrlist cmd) {
  if (al_is_null(al_is_pair(cmd))) {
    return nullptr;
  } else {
    const auto tail = xal_xao6_cmd_loop(al_tail(cmd), nullptr);
    if (al_truthy(tail)) {
      return al_cons(al_head(cmd), tail);
    } else {
      return {};
    }
  }
}

/// Detect an 'Unknown exported/--call function' error indicating an older compiler lacking direct XAO7 entrypoints.
[[nodiscard]] bool xal_xao6_missing_err_p(std::string out_s, std::string err_s) {
  return ((al_string_find(err_s, "Unknown exported function", int64_t{0}) >= int64_t{0}) ||
    (al_string_find(out_s, "Unknown exported function", int64_t{0}) >= int64_t{0}) ||
    (al_string_find(err_s, "Unknown --call function", int64_t{0}) >= int64_t{0}) ||
    (al_string_find(out_s, "Unknown --call function", int64_t{0}) >= int64_t{0}));
}

/// Execute the compiler to emit an object file, preferring direct XAO7 with automatic fallback to XAO1.
/// `dd` lists the compiler flags passed after `--` (`--verify-ir`, `--fp-contract=fast`).
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xal_compile_one_xao_exec(XalStrlist cmd, std::string tmp_xao1, XalStrlist dd) {
  const auto tail = al_append(al_list("--raw", "--out", tmp_xao1), al_if(al_is_null(dd), [&]() { return nullptr; }, [&]() { return al_cons("--", dd); }));
  const auto x6_cmd = xal_xao6_cmd(cmd);
  if (al_is_null(x6_cmd)) {
    return al_sys_exec(al_append(cmd, tail), "");
  } else {
    const auto r6 = al_sys_exec(al_append(x6_cmd, tail), "");
    const auto rc6 = al_head(r6);
    if (rc6 == int64_t{0}) {
      return r6;
    } else if (xal_xao6_missing_err_p(al_head(al_tail(r6)), al_nth(int64_t{2}, r6))) {
      (void)(al_sys_unlink(tmp_xao1));
      return al_sys_exec(al_append(cmd, tail), "");
    } else {
      return r6;
    }
  }
}

/// Invoke the compiler into a temp file, convert XAO1 to XAO7 if needed, and atomically write an HMAC-signed .xao2.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xal_compile_one_xao_nt(XalStrlist cmd, std::string out_xao2, std::string label, std::string cache_dir, std::string tag, std::string key, std::string ts) {
  return xal_compile_one_xao_mode(cmd, out_xao2, label, cache_dir, tag, key, ts, nullptr);
}

/// Compile and authenticate a cache object under the job's explicit compiler flags `dd` (passed after `--`).
// local
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xal_compile_one_xao_mode(XalStrlist cmd, std::string out_xao2, std::string label, std::string cache_dir, std::string tag, std::string key, std::string ts, XalStrlist dd) {
  const auto tmp_xao1 = xal_path_join(cache_dir, al_cat(".tmp_x1_", tag, "_", ts, ".xao"));
  const auto res = xal_compile_one_xao_exec(cmd, tmp_xao1, dd);
  const auto rc = al_head(res);
  const auto out_s = al_head(al_tail(res));
  const auto err_s = al_nth(int64_t{2}, res);
  if (!(rc == int64_t{0})) {
    (void)(al_sys_unlink(tmp_xao1));
    return al_bytes_concat(al_list(
      "Compiler failed for ",
      label,
      " (rc=",
      al_str(rc),
      "):\nstdout: ",
      xal_tail_str(out_s, int64_t{800}),
      "\nstderr: ",
      xal_tail_str(err_s, int64_t{800})
    ));
  } else {
    const auto st = al_sys_stat(tmp_xao1);
    if (al_is_null(st) || (al_head(st) <= int64_t{0})) {
      (void)(al_sys_unlink(tmp_xao1));
      return al_cat("Compiler produced empty .xao for ", label);
    } else {
      const auto raw = al_read_file(tmp_xao1);
      if (((al_len(raw) >= int64_t{92}) && al_string_eq_at(raw, int64_t{0}, "XAO7")) ||
        al_truthy(xal_t18c_xao8_p(raw))) {
        (void)(xal_decode_xao2(raw));
        if (al_truthy(sys_rename(tmp_xao1, out_xao2)) &&
          al_truthy(xal_atomic_write_ts(
            al_hmac_sha256(key, xal_mac_msg(out_xao2, raw)),
            xal_mac_path(out_xao2),
            int64_t{384},
            al_cat(tag, "m"),
            ts
          ))) {
          return nullptr;
        } else {
          (void)(al_sys_unlink(tmp_xao1));
          return al_cat("Failed writing XAO2 for ", label);
        }
      } else {
        (void)(al_sys_unlink(tmp_xao1));
        const auto [obj, perr] = xal_parse_xao1(raw);
        if (al_truthy(perr)) {
          return al_cat("Failed parsing XAO1 for ", label, ": ", perr);
        } else {
          const auto x2 = xal_encode_xao2(obj);
          if (al_truthy(xal_atomic_write_auth_ts(key, x2, out_xao2, int64_t{420}, tag, ts))) {
            return nullptr;
          } else {
            return al_cat("Failed writing XAO2 for ", label);
          }
        }
      }
    }
  }
}

/// Compile job vec (7 slots): #(kind arg1 arg2 arg3 arg4 out-xao2 sort-size)
/// Execute an 'iface' job: TOCTOU-verify source, run xa-xao-iface (or, when slot 3 carries phase-2 sibling
/// `(xif-meta ...)` items, xa-xao-iface-with), and atomically write an HMAC-signed .xif file.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xal_exec_iface_job_nt(std::vector<AlVal> job, std::string ts) {
  const auto comp = al_at_c<1>(job);
  const auto src_path = al_at_c<2>(job);
  const auto items = al_at_c<3>(job);
  const auto meta = al_at_c<4>(job);
  const auto out = al_at_c<5>(job);
  const auto cdir = al_at_c<0>(meta);
  const auto idx = al_at_c<1>(meta);
  const auto orig_path = al_vec_get_or(meta, int64_t{3}, src_path);
  const auto source = xal_read_matching_source_notry(src_path, al_at_c<2>(meta));
  const auto suffix = al_cat("i", al_str(idx), "_", ts, ".aln");
  const auto src_tmp = xal_path_join(cdir, al_cat(".tmp_isrc_", suffix));
  const auto itm_tmp = xal_path_join(cdir, al_cat(".tmp_iitm_", suffix));
  const auto out_tmp = xal_path_join(cdir, al_cat(".tmp_xif_", suffix));
  if (al_is_null(source)) {
    return al_cat("Source changed during XAO build: ", orig_path);
  } else {
    (void)(bytes_write_file(source, src_tmp, int64_t{420}));
    if (al_truthy(items)) {
      (void)(bytes_write_file(items, itm_tmp, int64_t{420}));
    }
    const auto argv = [&]() -> AlVal {
      if (al_truthy(items)) {
        return al_list(
          comp,
          "--call",
          xal_xme_call_fn("xa-xao-iface-with", src_path),
          "--aln-file-arg",
          src_tmp,
          "--aln-file-arg",
          itm_tmp,
          "--raw",
          "--out",
          out_tmp
        );
      } else {
        return al_list(
          comp,
          "--call",
          xal_xme_call_fn("xa-xao-iface", src_path),
          "--aln-file-arg",
          src_tmp,
          "--raw",
          "--out",
          out_tmp
        );
      }
    }();
    const auto res = al_sys_exec(argv, "");
    const auto rc = al_head(res);
    (void)(al_sys_unlink(src_tmp));
    if (al_truthy(items)) {
      (void)(al_sys_unlink(itm_tmp));
    }
    if (!(rc == int64_t{0})) {
      (void)(al_sys_unlink(out_tmp));
      return al_bytes_concat(al_list(
        "Compiler failed for ",
        orig_path,
        " (interface, rc=",
        al_str(rc),
        "):\nstdout: ",
        xal_tail_str(al_head(al_tail(res)), int64_t{800}),
        "\nstderr: ",
        xal_tail_str(al_nth(int64_t{2}, res), int64_t{800})
      ));
    } else {
      const auto st = al_sys_stat(out_tmp);
      if (al_is_null(st) || (al_head(st) <= int64_t{0})) {
        (void)(al_sys_unlink(out_tmp));
        return al_cat("Compiler produced empty interface for ", orig_path);
      } else {
        const auto txt = al_read_file(out_tmp);
        (void)(al_sys_unlink(out_tmp));
        const auto [_rec, perr] = xal_xif_parse(txt);
        if (al_truthy(perr)) {
          return al_cat("Compiler produced malformed interface for ", orig_path, ": ", perr);
        } else if (al_truthy(xal_atomic_write_auth_ts(
          al_at_c<7>(job),
          txt,
          out,
          int64_t{420},
          al_cat("xif", al_str(idx)),
          ts
        ))) {
          return nullptr;
        } else {
          return al_cat("Failed writing interface for ", orig_path);
        }
      }
    }
  }
}

/// Execute an 'mexp' job: verify source and HMAC-authenticated macro prelude, run xa-xao-expand-unit, and cache .xme.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xal_exec_mexp_job_nt(std::vector<AlVal> job, std::string ts) {
  const auto comp = al_at_c<1>(job);
  const auto src_path = al_at_c<2>(job);
  const auto pre_path = al_at_c<3>(job);
  const auto meta = al_at_c<4>(job);
  const auto out = al_at_c<5>(job);
  const auto secret = al_at_c<7>(job);
  const auto cdir = al_at_c<0>(meta);
  const auto idx = al_at_c<1>(meta);
  const auto src_h16 = al_at_c<2>(meta);
  const auto src_sha = al_at_c<3>(meta);
  const auto pre_sha = al_at_c<4>(meta);
  const auto comp_key = al_at_c<5>(meta);
  const auto source = xal_read_matching_source_notry(src_path, src_h16);
  const auto pre_src = xal_read_authentic_notry(secret, pre_path);
  const auto suffix = al_cat("m", al_str(idx), "_", ts, ".aln");
  const auto src_tmp = xal_path_join(cdir, al_cat(".tmp_msrc_", suffix));
  const auto pre_tmp = xal_path_join(cdir, al_cat(".tmp_mpre_", suffix));
  const auto out_tmp = xal_path_join(cdir, al_cat(".tmp_xme_", suffix));
  if (al_is_null(source) || (!(al_equal(xal_sha256_hex(source), src_sha)))) {
    return al_cat("Source changed during XAO build: ", src_path);
  } else if (al_is_null(pre_src) ||
    (!(al_equal(xal_sha256_multi_hex(al_list(comp_key, "xmac2", pre_src)), pre_sha)))) {
    return al_cat("Macro prelude authentication failed: ", pre_path);
  } else {
    (void)(bytes_write_file(source, src_tmp, int64_t{420}));
    (void)(bytes_write_file(pre_src, pre_tmp, int64_t{420}));
    const auto res = al_sys_exec(al_list(
      comp,
      "--call",
      "xa-xao-expand-unit-xme",
      "--aln-file-arg",
      src_tmp,
      "--aln-file-arg",
      pre_tmp,
      "--arg",
      al_str(idx),
      "--raw",
      "--out",
      out_tmp
    ), "");
    const auto rc = al_head(res);
    (void)(al_sys_unlink(src_tmp));
    (void)(al_sys_unlink(pre_tmp));
    if (!(rc == int64_t{0})) {
      (void)(al_sys_unlink(out_tmp));
      return al_bytes_concat(al_list(
        "Compiler failed for ",
        src_path,
        " (macro expansion, rc=",
        al_str(rc),
        "):\nstdout: ",
        xal_tail_str(al_head(al_tail(res)), int64_t{800}),
        "\nstderr: ",
        xal_tail_str(al_nth(int64_t{2}, res), int64_t{800})
      ));
    } else {
      const auto st = al_sys_stat(out_tmp);
      if (al_is_null(st) || (al_head(st) < int64_t{0})) {
        (void)(al_sys_unlink(out_tmp));
        return al_cat("Compiler produced no macro expansion output for ", src_path);
      } else {
        const auto txt = al_if((al_head(st) == int64_t{0}), [&]() { return ""; }, [&]() { return al_read_file(out_tmp); });
        (void)(al_sys_unlink(out_tmp));
        if (al_is_null(xal_parse_xme_meta(txt)) ||
          (!(al_eq(al_at_c<0>(al_try_parse_lisp(txt)), al_sym("ok"))))) {
          return al_cat("Compiler produced malformed macro expansion for ", src_path);
        } else if (al_truthy(xal_atomic_write_auth_ts(secret, txt, out, int64_t{420}, al_cat("xme", al_str(idx)), ts))) {
          return nullptr;
        } else {
          return al_cat("Failed writing macro expansion for ", src_path);
        }
      }
    }
  }
}

/// Encode verification and float contraction in the compiler build mode used by both cache keys and worker jobs; the
/// `+fp-contract=fast` suffix mirrors the compiler's xa-xao-fp-contract-key and is absent for the default (off).
[[nodiscard]] std::string xal_compiler_build_mode(std::string tc_mode, bool verify_ir, std::string fpc) {
  const auto m = al_if(verify_ir, [&]() { return al_cat(tc_mode, "+verify-ir"); }, [&]() { return tc_mode; });
  if (al_equal(fpc, "fast")) {
    return al_cat(m, "+fp-contract=fast");
  } else {
    return m;
  }
}

/// Append `+a64-lse` or `+no-a64-lse` onto a compiler build mode when an AArch64 LSE override is active.
[[nodiscard]] std::string xal_compiler_build_mode_lse(std::string mode, std::string lse) {
  if (al_equal(lse, "on")) {
    return al_cat(mode, "+a64-lse");
  } else if (al_equal(lse, "off")) {
    return al_cat(mode, "+no-a64-lse");
  } else {
    return mode;
  }
}

/// Append `+a64-dotprod` or `+no-a64-dotprod` onto a compiler build mode when an AArch64 dotprod override is active.
[[nodiscard]] std::string xal_compiler_build_mode_dp(std::string mode, std::string dp) {
  if (al_equal(dp, "on")) {
    return al_cat(mode, "+a64-dotprod");
  } else if (al_equal(dp, "off")) {
    return al_cat(mode, "+no-a64-dotprod");
  } else {
    return mode;
  }
}

/// Detect the verification suffix in an internally constructed compiler build mode.
[[nodiscard]] bool xal_verify_ir_mode_p(std::string mode) {
  return (al_string_find(mode, "+verify-ir", int64_t{0}) >= int64_t{0});
}

/// Recover the typecheck mode (the text before the first `+` suffix) from an internally constructed build mode.
// local
[[nodiscard]] std::string xal_build_tc_mode(std::string mode) {
  const auto i = al_string_find(mode, "+", int64_t{0});
  if (i < int64_t{0}) {
    return mode;
  } else {
    return al_sub(mode, int64_t{0}, i);
  }
}

/// Compiler flags after `--` that a user-unit or stdlib job of build mode `mode` forwards (`--verify-ir`, `--fp-contract=fast`, `-O2`, `--acr`/`--acr-coop`).
// local
[[nodiscard]] XalStrlist xal_build_dd_flags(std::string mode) {
  return xal_build_dd_flags_ext(mode);
}

/// Execute a base (_runtime/_stdlib) or user-unit XAO compilation job with TOCTOU-checked temp inputs.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xal_exec_compile_job_xao_nt(std::vector<AlVal> job, std::string ts) {
  const auto kind = al_at_c<0>(job);
  const auto comp = al_at_c<1>(job);
  const auto out_xao2 = al_at_c<5>(job);
  if (al_eq(kind, al_sym("base"))) {
    const auto call_fn = al_at_c<2>(job);
    const auto label = al_at_c<3>(job);
    const auto cdir = al_at_c<4>(job);
    const auto bmode = al_vec_get_or(job, int64_t{8}, nullptr);
    const auto dd = [&]() -> AlVal {
      if (al_is_str(bmode)) {
        return xal_build_dd_flags_ext(bmode);
      } else if (al_truthy(bmode)) {
        return al_list("--verify-ir");
      } else {
        return nullptr;
      }
    }();
    return xal_compile_one_xao_mode(
      al_list(comp, "--call", call_fn),
      out_xao2,
      label,
      cdir,
      label,
      al_at_c<7>(job),
      ts,
      dd
    );
  } else {
    const auto src_path = al_at_c<2>(job);
    const auto obj_id = al_at_c<3>(job);
    const auto meta = al_at_c<4>(job);
    const auto stem = al_at_c<0>(meta);
    const auto ext_b = al_at_c<1>(meta);
    const auto cdir = al_at_c<2>(meta);
    const auto idx = al_at_c<3>(meta);
    const auto orig_path = al_vec_get_or(meta, int64_t{5}, src_path);
    const auto mode_tag = al_vec_get_or(meta, int64_t{6}, nullptr);
    const auto mode = al_vec_get_or(meta, int64_t{7}, "");
    const auto tc_mode = xal_build_tc_mode(mode);
    const auto call_fn = xal_xme_call_fn(
      [&]() -> AlVal {
        if (al_eq(mode_tag, true) || al_equal(mode_tag, "aarch64-linux")) {
          return "xa-compile-xao-a64";
        } else {
          return "xa-compile-xao-air-x64";
        }
      }(),
      src_path
    );
    const auto source = xal_read_matching_source_notry(src_path, al_at_c<4>(meta));
    const auto tag = al_cat("u", al_str(idx));
    const auto suffix = al_cat(tag, "_", ts, "_", obj_id, stem, ".aln");
    const auto ext_tmp = xal_path_join(cdir, al_cat(".tmp_ext_", suffix));
    const auto src_tmp = xal_path_join(cdir, al_cat(".tmp_source_", suffix));
    const auto tc_argv = [&]() -> AlVal {
      if (al_equal(tc_mode, "strict")) {
        return al_list(
          comp,
          "--call",
          call_fn,
          "--strict-types",
          "--aln-file-arg",
          src_tmp,
          "--arg",
          obj_id,
          "--aln-file-arg",
          ext_tmp
        );
      } else if (al_equal(tc_mode, "notc")) {
        return al_list(
          comp,
          "--call",
          call_fn,
          "--no-typecheck",
          "--aln-file-arg",
          src_tmp,
          "--arg",
          obj_id,
          "--aln-file-arg",
          ext_tmp
        );
      } else {
        return al_list(
          comp,
          "--call",
          call_fn,
          "--aln-file-arg",
          src_tmp,
          "--arg",
          obj_id,
          "--aln-file-arg",
          ext_tmp
        );
      }
    }();
    if (al_is_null(source)) {
      return al_cat("Source changed during XAO build: ", orig_path);
    } else {
      (void)(bytes_write_file(ext_b, ext_tmp, int64_t{420}));
      (void)(bytes_write_file(source, src_tmp, int64_t{420}));
      const auto err = xal_compile_one_xao_mode(
        tc_argv,
        out_xao2,
        al_cat(stem, " (", orig_path, ")"),
        cdir,
        tag,
        al_at_c<7>(job),
        ts,
        xal_build_dd_flags(mode)
      );
      (void)(al_sys_unlink(ext_tmp));
      (void)(al_sys_unlink(src_tmp));
      return err;
    }
  }
}

/// Unlink any leftover temporary data or .mac sidecar files from an aborted atomic cache write.
// effects: !fs
[[nodiscard]] AlVal xal_cleanup_atomic_tmps(std::string out_path, std::string tag, std::string ts) {
  const auto dir = xal_path_dirname(out_path);
  const auto base = xal_path_basename(out_path);
  const auto mpath = xal_mac_path(out_path);
  const auto mdir = xal_path_dirname(mpath);
  const auto mbase = xal_path_basename(mpath);
  (void)(al_sys_unlink(xal_path_join(dir, al_cat(".tmp_", tag, "_", ts, "_", base))));
  (void)(al_sys_unlink(xal_path_join(mdir, al_cat(".tmp_", tag, "m_", ts, "_", mbase))));
  return nullptr;
}

/// Clean up all temporary input/output/atomic files created by a failed or aborted compile/iface/mexp job.
// effects: !fs
[[nodiscard]] AlVal xal_cleanup_job_tmps(std::vector<AlVal> job, std::string ts) {
  const auto kind = al_at_c<0>(job);
  const auto out = al_at_c<5>(job);
  if (al_eq(kind, al_sym("iface"))) {
    const auto meta = al_at_c<4>(job);
    const auto cdir = al_at_c<0>(meta);
    const auto idx = al_at_c<1>(meta);
    const auto suffix = al_cat("i", al_str(idx), "_", ts, ".aln");
    (void)(al_sys_unlink(xal_path_join(cdir, al_cat(".tmp_isrc_", suffix))));
    (void)(al_sys_unlink(xal_path_join(cdir, al_cat(".tmp_iitm_", suffix))));
    (void)(al_sys_unlink(xal_path_join(cdir, al_cat(".tmp_xif_", suffix))));
    return xal_cleanup_atomic_tmps(out, al_cat("xif", al_str(idx)), ts);
  } else if (al_eq(kind, al_sym("mexp"))) {
    const auto meta = al_at_c<4>(job);
    const auto cdir = al_at_c<0>(meta);
    const auto idx = al_at_c<1>(meta);
    const auto suffix = al_cat("m", al_str(idx), "_", ts, ".aln");
    (void)(al_sys_unlink(xal_path_join(cdir, al_cat(".tmp_msrc_", suffix))));
    (void)(al_sys_unlink(xal_path_join(cdir, al_cat(".tmp_mpre_", suffix))));
    (void)(al_sys_unlink(xal_path_join(cdir, al_cat(".tmp_xme_", suffix))));
    return xal_cleanup_atomic_tmps(out, al_cat("xme", al_str(idx)), ts);
  } else if (al_eq(kind, al_sym("upre"))) {
    return xal_cleanup_upre_tmps(job, ts);
  } else if (al_eq(kind, al_sym("base"))) {
    const auto label = al_at_c<3>(job);
    const auto cdir = al_at_c<4>(job);
    (void)(al_sys_unlink(xal_path_join(cdir, al_cat(".tmp_x1_", label, "_", ts, ".xao"))));
    return xal_cleanup_atomic_tmps(out, label, ts);
  } else {
    const auto obj_id = al_at_c<3>(job);
    const auto meta = al_at_c<4>(job);
    const auto stem = al_at_c<0>(meta);
    const auto cdir = al_at_c<2>(meta);
    const auto idx = al_at_c<3>(meta);
    const auto tag = al_cat("u", al_str(idx));
    const auto suffix = al_cat(tag, "_", ts, "_", obj_id, stem, ".aln");
    (void)(al_sys_unlink(xal_path_join(cdir, al_cat(".tmp_ext_", suffix))));
    (void)(al_sys_unlink(xal_path_join(cdir, al_cat(".tmp_source_", suffix))));
    (void)(al_sys_unlink(xal_path_join(cdir, al_cat(".tmp_x1_", tag, "_", ts, ".xao"))));
    return xal_cleanup_atomic_tmps(out, tag, ts);
  }
}

/// Dispatch a tagged compile job ('iface, 'mexp, 'upre, 'base, or 'user) without !try.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xal_exec_compile_job_nt(std::vector<AlVal> job, std::string ts) {
  if (al_eq(al_at_c<0>(job), al_sym("iface"))) {
    return xal_exec_iface_job_nt(job, ts);
  } else if (al_eq(al_at_c<0>(job), al_sym("mexp"))) {
    return xal_exec_mexp_job_nt(job, ts);
  } else if (al_eq(al_at_c<0>(job), al_sym("upre"))) {
    return xal_exec_upre_job_nt(job, ts);
  } else {
    return xal_exec_compile_job_xao_nt(job, ts);
  }
}

/// Run a compile job under xa-try, cleaning up all temporary files if an exception occurs.
// effects: (!io !fs !exec !try)
[[nodiscard]] AlVal xal_exec_compile_job(std::vector<AlVal> job) {
  const auto ts = al_str(al_sys_time_ns());
  const auto tr = al_try([=]() -> AlVal {
    return xal_exec_compile_job_nt(job, ts);
  });
  if (al_eq(al_at_c<0>(tr), al_sym("ok"))) {
    return al_at_c<1>(tr);
  } else {
    (void)(xal_cleanup_job_tmps(job, ts));
    return al_at_c<1>(tr);
  }
}

/// Tag each compile job with its manifest-order index and size for LPT scheduling with deterministic error reporting.
[[nodiscard]] XalVeclist xal_tag_comp_jobs(XalVeclist jobs, int64_t idx, XalVeclist acc) {
  if (al_is_null(jobs)) {
    return al_reverse(acc);
  } else {
    const auto j = al_head(jobs);
    return xal_tag_comp_jobs(
      al_tail(jobs),
      al_fx_add(idx, int64_t{1}),
      al_cons(std::vector<AlVal>{idx, j, al_at_c<6>(j)}, acc)
    );
  }
}

/// Extract the lowest-index queued job strictly before `limit`, dropping all queued jobs at or after `limit`.
[[nodiscard]] std::pair<std::optional<std::vector<AlVal>>, XalVeclist> xal_comp_take_earliest(XalVeclist xs, int64_t limit, auto best, XalVeclist rest_rev) {
  if (al_is_null(xs)) {
    return std::pair<std::optional<std::vector<AlVal>>, XalVeclist>{best, al_reverse(rest_rev)};
  } else {
    const auto it = al_head(xs);
    const auto idx = al_at_c<0>(it);
    if (idx >= limit) {
      return xal_comp_take_earliest(al_tail(xs), limit, best, rest_rev);
    } else if (al_is_null(best) || (idx < al_at_c<0>(best))) {
      return xal_comp_take_earliest(
        al_tail(xs),
        limit,
        it,
        al_if(al_is_null(best), [&]() { return rest_rev; }, [&]() { return al_cons(best, rest_rev); })
      );
    } else {
      return xal_comp_take_earliest(al_tail(xs), limit, best, al_cons(it, rest_rev));
    }
  }
}

/// Actor worker loop executing indexed compile/iface/mexp jobs under xa-try and reporting ok/err with job index until nil shutdown.
// effects: (!io !fs !exec !actors !try)
[[nodiscard]] AlVal xal_comp_worker_loop(AlPid<> parent) {
  const auto cont = [&]() -> AlVal {
    const auto xar_msg = al_recv(); // recv-match
    if (al_is_null(xar_msg)) {
      return nullptr;
    }
    const auto item = xar_msg;
    const auto idx = al_at_c<0>(item);
    const auto job = al_at_c<1>(item);
    const auto ts = al_str(al_sys_time_ns());
    const auto tr = al_try([=]() -> AlVal {
      return xal_exec_compile_job_nt(job, ts);
    });
    const auto err = [&]() -> AlVal {
      if (al_eq(al_at_c<0>(tr), al_sym("ok"))) {
        return al_at_c<1>(tr);
      } else {
        (void)(xal_cleanup_job_tmps(job, ts));
        return al_at_c<1>(tr);
      }
    }();
    if (al_truthy(err)) {
      (void)(al_send(parent, std::vector<AlVal>{al_sym("err"), al_self(), idx, err}));
    } else {
      (void)(al_send(parent, std::vector<AlVal>{al_sym("ok"), al_self(), idx}));
    }
    return true;
  }();
  if (al_truthy(cont)) {
    return xal_comp_worker_loop(parent);
  } else {
    return nullptr;
  }
}

/// Coordinator loop feeding indexed compile jobs to workers and reporting the lowest-index failing job deterministically.
// effects: !actors
[[nodiscard]] AlVal xal_comp_pool_loop(XalVeclist rem_jobs, int64_t pending, int64_t best_idx, auto best_err) {
  if (pending <= int64_t{0}) {
    return best_err;
  } else {
    const auto msg = [&]() -> AlVal {
      const auto xar_msg = al_recv(); // recv-match
      if (al_is_vec(xar_msg) && (al_len(xar_msg) == int64_t{4}) && al_eq(al_at_c<0>(xar_msg), al_sym("err")) && true && true && true) {
        const auto wpid = al_at_c<1>(xar_msg);
        const auto idx = al_at_c<2>(xar_msg);
        const auto err = al_at_c<3>(xar_msg);
        return std::vector<AlVal>{wpid, idx, err};
      }
      if (al_is_vec(xar_msg) && (al_len(xar_msg) == int64_t{3}) && al_eq(al_at_c<0>(xar_msg), al_sym("ok")) && true && true) {
        const auto wpid = al_at_c<1>(xar_msg);
        const auto idx = al_at_c<2>(xar_msg);
        return std::vector<AlVal>{wpid, idx, nullptr};
      }
      return nullptr;
    }();
    const auto wpid = al_at_c<0>(msg);
    const auto idx = al_at_c<1>(msg);
    const auto err = al_at_c<2>(msg);
    const auto better = ((!al_is_null(err)) && ((best_idx < int64_t{0}) || (idx < best_idx)));
    const auto nbest_idx = al_if(al_truthy(better), [&]() { return idx; }, [&]() { return best_idx; });
    const auto nbest_err = al_if(al_truthy(better), [&]() { return err; }, [&]() { return best_err; });
    if (al_is_null(rem_jobs) || (nbest_idx == int64_t{0})) {
      (void)(al_send(wpid, nullptr));
      return xal_comp_pool_loop(nullptr, al_fx_sub(pending, int64_t{1}), nbest_idx, nbest_err);
    } else if (nbest_idx < int64_t{0}) {
      (void)(al_send(wpid, al_head(rem_jobs)));
      return xal_comp_pool_loop(al_tail(rem_jobs), pending, nbest_idx, nbest_err);
    } else {
      const auto pick = xal_comp_take_earliest(rem_jobs, nbest_idx, nullptr, nullptr);
      const auto nxt = al_head(pick);
      const auto nrem = al_tail(pick);
      if (al_is_null(nxt)) {
        (void)(al_send(wpid, nullptr));
        return xal_comp_pool_loop(nullptr, al_fx_sub(pending, int64_t{1}), nbest_idx, nbest_err);
      } else {
        (void)(al_send(wpid, nxt));
        return xal_comp_pool_loop(nrem, pending, nbest_idx, nbest_err);
      }
    }
  }
}

/// Execute compile jobs sequentially, stopping on the first error.
// effects: (!io !fs !exec !try)
[[nodiscard]] AlVal xal_run_compile_seq(XalVeclist jobs) {
  if (al_is_null(jobs)) {
    return nullptr;
  } else {
    const auto err = xal_exec_compile_job(al_head(jobs));
    if (al_truthy(err)) {
      return err;
    } else {
      return xal_run_compile_seq(al_tail(jobs));
    }
  }
}

/// Spawn n actor workers for parallel XAO/interface/macro-expansion compilation.
// effects: (!io !fs !exec !actors !try)
[[nodiscard]] std::vector<AlPid<>> xal_spawn_comp_workers(AlPid<> parent, int64_t n, std::vector<AlPid<>> acc) {
  if (n <= int64_t{0}) {
    return acc;
  } else {
    return xal_spawn_comp_workers(
      parent,
      al_fx_sub(n, int64_t{1}),
      al_cons(al_spawn(xal_comp_worker_loop, al_list(parent)), acc)
    );
  }
}

/// Run compile jobs sequentially or across an LPT-sorted multicore actor pool, reporting the lowest-index error deterministically.
// effects: (!io !fs !exec !actors !try)
[[nodiscard]] AlVal xal_run_compile_jobs(XalVeclist jobs, int64_t workers) {
  if (al_is_null(jobs)) {
    return nullptr;
  } else if ((workers <= int64_t{1}) || al_is_null(al_tail(jobs))) {
    return xal_run_compile_seq(jobs);
  } else {
    const auto sorted = xal_sort_vdesc(xal_tag_comp_jobs(jobs, int64_t{0}, nullptr), int64_t{2});
    const auto nw = xal_min2(workers, xal_list_len(sorted));
    const auto pids = xal_spawn_comp_workers(al_self(), nw, {});
    const auto [rem, pend] = xal_dispatch_init(pids, sorted, int64_t{0});
    return xal_comp_pool_loop(rem, pend, int64_t{-1}, nullptr);
  }
}

/// 8c. Fast Zero-Copy Direct XAO2 Loading (O(1) per file, zero actor msg copy overhead!)
/// Decode cached objects in manifest order, reusing authenticated bytes from a plan-hit list or an incremental path->bytes map.
// effects: (!fs-ro !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xal_load_xao2_seq_map(std::string key, XalStrlist paths, XalStrlist verified_raws, auto raws_map, XalVeclist acc) {
  if (al_is_null(paths)) {
    return std::make_tuple(al_reverse(acc), nullptr);
  } else {
    const auto p = al_head(paths);
    const auto raw = [&]() -> AlVal {
      if (al_truthy(verified_raws)) {
        return al_head(verified_raws);
      } else if (al_truthy(raws_map)) {
        return al_get(raws_map, p);
      } else {
        return nullptr;
      }
    }();
    const auto [obj, err] = [&]() -> std::tuple<AlVal, AlVal> {
      if (al_truthy(raw)) {
        return xal_decode_xao2_safe(raw);
      } else {
        return xal_load_xao2_file(key, p);
      }
    }();
    if (al_truthy(err)) {
      return std::make_tuple(nullptr, err);
    } else {
      return xal_load_xao2_seq_map(
        key,
        al_tail(paths),
        al_if(al_truthy(verified_raws), [&]() { return al_tail(verified_raws); }, [&]() { return nullptr; }),
        raws_map,
        al_cons(obj, acc)
      );
    }
  }
}

/// Manifest-level content-verified plan key: hashes comp-key + every (path, src-hash16)
/// Return the default x86-64 binary plan cache filename (_plan_v2.bin).
[[nodiscard]] std::string xal_plan_file_name() {
  return "_plan_v2.bin";
}

/// Return the default x86-64 binary signature cache filename (_sigs_v8.bin).
[[nodiscard]] std::string xal_sig_file_name() {
  return "_sigs_v8.bin";
}

/// Return the target-qualified binary plan cache filename so x86-64 and AArch64 caches stay isolated.
[[nodiscard]] std::string xal_plan_file_name_for(auto target) {
  if (al_is_null(target) || al_equal(target, "x86_64-linux")) {
    return "_plan_v2.bin";
  } else {
    return al_cat("_plan_v2_", target, ".bin");
  }
}

/// Return the target-qualified binary signature cache filename for the active target architecture.
[[nodiscard]] std::string xal_sig_file_name_for(auto target) {
  if (al_is_null(target) || al_equal(target, "x86_64-linux")) {
    return "_sigs_v8.bin";
  } else {
    return al_cat("_sigs_v8_", target, ".bin");
  }
}

/// Single source of truth for the .xao2 cache format version; bump whenever cached object metadata changes
/// meaning (CAP_CHECKED bit 9 !ffi and bit 16 did), so every pre-existing cached object and plan misses instead of being reused.
[[nodiscard]] std::string xal_cache_format_ver() {
  return "private-xao-v9";
}

/// Derive the compiler coherence key by SHA-256 hashing the format tag, target, and SHA-256 of compiler binary bytes (zero 16 MiB copy).
[[nodiscard]] std::string xal_compiler_cache_key(std::string target, std::string comp_bytes) {
  return xal_hash16_multi(al_list(xal_cache_format_ver(), target, al_sha256(comp_bytes)));
}

/// Derive the compiler coherence key with optional typecheck mode isolation (`""`, `"strict"`, `"notc"`).
[[nodiscard]] std::string xal_compiler_cache_key_tc(std::string target, std::string tc_mode, std::string comp_bytes) {
  if (al_is_null(tc_mode) || al_equal(tc_mode, "")) {
    return xal_compiler_cache_key(target, comp_bytes);
  } else {
    return xal_hash16_multi(al_list(xal_cache_format_ver(), target, al_cat("tc:", tc_mode), al_sha256(comp_bytes)));
  }
}

/// Accumulate (path, src-hash16) pairs from fstats into a multi-part manifest content hash.
[[nodiscard]] std::string xal_manifest_key_loop(XalVeclist fstats, XalStrlist acc) {
  if (al_is_null(fstats)) {
    return xal_hash16_multi(al_reverse(acc));
  } else {
    const auto fs = al_head(fstats);
    return xal_manifest_key_loop(
      al_tail(fstats),
      al_cons(al_at_c<4>(fs), al_cons(al_at_c<1>(fs), acc))
    );
  }
}

/// Compute the XPL2 manifest-level cache key over the scanner version, compiler key, and every source path and content hash.
[[nodiscard]] std::string xal_manifest_key(std::string comp_key, XalVeclist fstats) {
  return xal_manifest_key_loop(fstats, al_list("xpl2", xal_sig_scanner_ver(), comp_key));
}

/// Binary Plan Cache (_plan_v2.bin, magic "XPL2")
/// Atomically write and HMAC-sign the XPL2 manifest plan cache (_plan_v2*.bin).
// effects: (!io !fs)
[[nodiscard]] bool xal_save_plan(std::string key, std::string plan_path, std::string mkey, bool include_stdlib, XalStrlist all_x2_paths) {
  const auto hdr = al_list(
    al_bytes_u32(xal_list_len(all_x2_paths)),
    al_bytes_u32((include_stdlib ? int64_t{1} : int64_t{0})),
    mkey,
    "XPL2"
  );
  const auto blob = xal_pack_syms_loop(all_x2_paths, hdr);
  return al_truthy(xal_atomic_write_auth(key, blob, plan_path, int64_t{420}, "plan"));
}

/// Check whether a decoded cache path string contains an embedded NUL byte.
[[nodiscard]] bool xal_has_nul_p(std::string s, int64_t i, int64_t n) {
  if (i >= n) {
    return false;
  } else if (al_at(s, i) == int64_t{0}) {
    return true;
  } else {
    return xal_has_nul_p(s, al_fx_add(i, int64_t{1}), n);
  }
}

/// Compare a segment by length and bytes so validation never copies the path.
// local
[[nodiscard]] bool xal_bad_plan_segment_p(std::string s, int64_t start, int64_t end) {
  const auto width = al_fx_sub(end, start);
  return ((width == int64_t{0}) ||
    ((width <= int64_t{2}) &&
      (al_at(s, start) == int64_t{46}) &&
      ((width == int64_t{1}) || (al_at(s, al_fx_add(start, int64_t{1})) == int64_t{46}))));
}

/// Reject empty, '.', or '..' path segments by jumping from separator to separator.
// local
[[nodiscard]] bool xal_bad_rel_segs_p(std::string s, int64_t n, int64_t start) {
  const auto slash = al_bytes_find_byte(s, start, int64_t{47});
  if (slash < int64_t{0}) {
    return xal_bad_plan_segment_p(s, start, n);
  } else {
    return (xal_bad_plan_segment_p(s, start, slash) ||
      xal_bad_rel_segs_p(s, n, al_fx_add(slash, int64_t{1})));
  }
}

/// Validate plan paths without building a prefix or copying the basename out of the packed path.
// local
[[nodiscard]] bool xal_valid_plan_path_p(std::string p, std::string cache_dir) {
  const auto pn = al_len(p);
  const auto cn = al_len(cache_dir);
  if ((pn == int64_t{0}) || (al_bytes_find_byte(p, int64_t{0}, int64_t{0}) >= int64_t{0})) {
    return false;
  } else if ((cn == int64_t{0}) || al_equal(cache_dir, ".")) {
    return (!(xal_bad_rel_segs_p(p, pn, int64_t{0})));
  } else {
    const auto start = al_if((al_at(cache_dir, al_fx_sub(cn, int64_t{1})) == int64_t{47}), [&]() { return cn; }, [&]() { return al_fx_add(cn, int64_t{1}); });
    return ((start < pn) &&
      al_string_eq_at(p, int64_t{0}, cache_dir) &&
      (al_at(p, al_fx_sub(start, int64_t{1})) == int64_t{47}) &&
      (al_bytes_find_byte(p, start, int64_t{47}) < int64_t{0}) &&
      (!(xal_bad_plan_segment_p(p, start, pn))));
  }
}

/// Decode and validate each object path, rejecting plans copied outside their original cache directory.
/// Stat only while estimating parallel work; the authenticated reader handles absence on either path.
// local
// effects: (!fs-ro !try)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xal_dec_plan_paths(std::string buf, int64_t pos, int64_t n, int64_t rem, std::string cache_dir, XalStrlist acc, int64_t bytes_left) {
  if (rem <= int64_t{0}) {
    if (pos == n) {
      return std::make_tuple(al_reverse(acc), true, (bytes_left == int64_t{0}));
    } else {
      return std::make_tuple(nullptr, nullptr, nullptr);
    }
  } else if (pos >= n) {
    return std::make_tuple(nullptr, nullptr, nullptr);
  } else {
    const auto [p, np] = xal_read_str_at(buf, pos);
    if (!(xal_valid_plan_path_p(p, cache_dir))) {
      return std::make_tuple(nullptr, nullptr, nullptr);
    } else if (bytes_left == int64_t{0}) {
      return xal_dec_plan_paths(
        buf,
        np,
        n,
        al_fx_sub(rem, int64_t{1}),
        cache_dir,
        al_cons(p, acc),
        int64_t{0}
      );
    } else {
      const auto st = xal_stat_quiet(p);
      if (al_is_null(st)) {
        return std::make_tuple(nullptr, nullptr, nullptr);
      } else {
        const auto size = al_head(st);
        const auto left = al_if((size >= bytes_left), [&]() { return int64_t{0}; }, [&]() { return al_fx_sub(bytes_left, size); });
        return xal_dec_plan_paths(
          buf,
          np,
          n,
          al_fx_sub(rem, int64_t{1}),
          cache_dir,
          al_cons(p, acc),
          left
        );
      }
    }
  }
}

/// Validate an authenticated _plan_v2.bin header and decode its object paths: (values ok inc-std paths parallel-work).
/// A manifest-key mismatch or rejected path is a quiet miss (ok nil); a malformed header or count raises an error.
// local
// effects: (!fs-ro !try)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xal_plan_paths(std::string buf, std::string mkey, std::string cache_dir, int64_t workers) {
  if (al_len(buf) < int64_t{76}) {
    throw std::runtime_error(al_str("Truncated _plan_v2.bin header"));
  } else if (!(al_string_eq_at(buf, int64_t{0}, "XPL2"))) {
    throw std::runtime_error(al_str("Invalid _plan_v2.bin header"));
  } else if (!(al_string_eq_at(buf, int64_t{4}, mkey))) {
    return std::make_tuple(nullptr, nullptr, nullptr, nullptr);
  } else {
    const auto inc_std = (!(xal_read_u32_at(buf, int64_t{68}) == int64_t{0}));
    const auto cnt = xal_read_u32_at(buf, int64_t{72});
    if ((cnt < int64_t{0}) || (cnt > int64_t{1000000})) {
      throw std::runtime_error(al_str("Invalid _plan_v2.bin entry count"));
    } else {
      const auto [paths, ok, parallel_work] = xal_dec_plan_paths(
        buf,
        int64_t{76},
        al_len(buf),
        cnt,
        cache_dir,
        nullptr,
        (((workers > int64_t{1}) && (cnt >= int64_t{16})) ? int64_t{4194304} : int64_t{0})
      );
      return std::make_tuple(ok, inc_std, paths, parallel_work);
    }
  }
}

/// Authenticate _plan_v2.bin, match its manifest key, and verify every referenced .xao2 artifact passes HMAC verification in parallel.
// effects: (!fs-ro !actors !try)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xal_try_load_plan_par(auto key, auto plan_path, auto mkey, auto cache_dir, auto workers) {
  const auto buf = xal_read_authentic(key, plan_path);
  if (al_is_null(buf)) {
    return std::make_tuple(nullptr, nullptr, nullptr, nullptr);
  } else {
    const auto [ok, inc_std, paths, parallel_work] = xal_plan_paths(
      buf,
      al_narrow<std::string>(mkey),
      al_narrow<std::string>(cache_dir),
      al_narrow<int64_t>(workers)
    );
    if (!al_truthy(ok)) {
      return std::make_tuple(nullptr, nullptr, nullptr, nullptr);
    } else {
      const auto [raws, authentic] = xal_read_plan_objects_par(key, paths, workers, parallel_work);
      if (al_truthy(authentic)) {
        return std::make_tuple(true, inc_std, paths, raws);
      } else {
        return std::make_tuple(nullptr, nullptr, nullptr, nullptr);
      }
    }
  }
}

/// Authenticate _plan_v2.bin, match its manifest key, and verify every referenced .xao2 artifact passes HMAC verification.
// effects: (!fs-ro !try)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xal_try_load_plan(std::string key, std::string plan_path, std::string mkey, std::string cache_dir) {
  const auto buf = xal_read_authentic(key, plan_path);
  if (al_is_null(buf)) {
    return std::make_tuple(nullptr, nullptr, nullptr, nullptr);
  } else {
    const auto [ok, inc_std, paths, _parallel_work] = xal_plan_paths(buf, mkey, cache_dir, int64_t{1});
    if (!al_truthy(ok)) {
      return std::make_tuple(nullptr, nullptr, nullptr, nullptr);
    } else {
      const auto [raws, authentic] = xal_read_plan_objects(key, paths, nullptr);
      if (al_truthy(authentic)) {
        return std::make_tuple(true, inc_std, paths, raws);
      } else {
        return std::make_tuple(nullptr, nullptr, nullptr, nullptr);
      }
    }
  }
}

/// Stage 1 helper: check precomputed (idx, read-path, sz, mt, h16) against sig cache keyed by orig-path
[[nodiscard]] std::vector<AlVal> xal_prep_sources(XalStrlist orig_paths, XalVeclist fstats, XalVecmap sig_cache, XalStrlist hashes_rev, XalIntlist sizes_rev, XalIdxvecmap hits_map, XalVeclist misses_rev) {
  if (al_is_null(fstats)) {
    return std::vector<AlVal>{
      al_reverse(hashes_rev),
      al_reverse(sizes_rev),
      hits_map,
      al_reverse(misses_rev),
    };
  } else {
    const auto orig_p = al_head(orig_paths);
    const auto fs = al_head(fstats);
    const auto idx = al_at_c<0>(fs);
    const auto read_p = al_at_c<1>(fs);
    const auto sz = al_at_c<2>(fs);
    const auto mt = al_at_c<3>(fs);
    const auto h16 = al_at_c<4>(fs);
    const auto sig_h16 = xal_sig_entry_hash(h16);
    const auto ent = al_get(sig_cache, orig_p);
    if (al_truthy(ent) &&
      al_equal(al_at_c<0>(ent), sz) &&
      al_equal(al_at_c<1>(ent), mt) &&
      al_equal(al_at_c<2>(ent), sig_h16)) {
      return xal_prep_sources(
        al_tail(orig_paths),
        al_tail(fstats),
        sig_cache,
        al_cons(h16, hashes_rev),
        al_cons(sz, sizes_rev),
        al_put(hits_map, idx, ent),
        misses_rev
      );
    } else {
      return xal_prep_sources(
        al_tail(orig_paths),
        al_tail(fstats),
        sig_cache,
        al_cons(h16, hashes_rev),
        al_cons(sz, sizes_rev),
        hits_map,
        al_cons(std::vector<AlVal>{idx, read_p, sz, mt, h16, orig_p}, misses_rev)
      );
    }
  }
}

/// Split manifest sources into signature-cache hits and scan misses using size, mtime, and SHA-256 hash16.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xal_prep_all_sources(XalStrlist orig_paths, XalVeclist fstats, XalVecmap sig_cache) {
  const auto r = xal_prep_sources(orig_paths, fstats, sig_cache, nullptr, nullptr, AlMap{}, nullptr);
  return std::make_tuple(al_at_c<0>(r), al_at_c<1>(r), al_at_c<2>(r), al_at_c<3>(r));
}

/// Combine signature-cache hits and newly scanned summaries in manifest order, updating the sig cache and stdlib flag.
[[nodiscard]] std::vector<AlVal> xal_merge_summaries(XalStrlist paths, int64_t idx, XalIdxvecmap hit_map, std::unordered_map<int64_t, AlVal> miss_map, XalVecmap sig_cache, XalVeclist sums_rev, bool has_std) {
  if (al_is_null(paths)) {
    return std::vector<AlVal>{al_reverse(sums_rev), sig_cache, has_std};
  } else {
    const auto p = al_head(paths);
    const auto h = al_get(hit_map, idx);
    const auto sum = al_or(h, [&]() -> AlVal { return al_get(miss_map, idx); });
    const auto ncache = al_if(al_truthy(h), [&]() { return sig_cache; }, [&]() { return al_put(sig_cache, p, sum); });
    const auto nhstd = al_or(has_std, [&]() -> AlVal { return al_at_c<3>(sum); });
    return xal_merge_summaries(
      al_tail(paths),
      al_fx_add(idx, int64_t{1}),
      hit_map,
      miss_map,
      ncache,
      al_cons(sum, sums_rev),
      al_truthy(nhstd)
    );
  }
}

/// Merge all unit signature summaries and detect whether any user file defines xa-std-parse-lisp.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xal_merge_all_summaries(XalStrlist paths, XalIdxvecmap hit_map, std::unordered_map<int64_t, AlVal> miss_map, XalVecmap sig_cache) {
  const auto r = xal_merge_summaries(paths, int64_t{0}, hit_map, miss_map, sig_cache, nullptr, false);
  return std::make_tuple(al_at_c<0>(r), al_at_c<1>(r), al_at_c<2>(r));
}

/// Return the first source path whose parallel signature scan failed (e.g., source modified mid-build), or nil.
[[nodiscard]] AlVal xal_first_missing_scan(XalVeclist jobs, std::unordered_map<int64_t, AlVal> scans) {
  if (al_is_null(jobs)) {
    return nullptr;
  } else {
    const auto job = al_head(jobs);
    if (al_truthy(al_get(scans, al_at_c<0>(job)))) {
      return xal_first_missing_scan(al_tail(jobs), scans);
    } else {
      return al_vec_get_or(job, int64_t{5}, al_at_c<1>(job));
    }
  }
}

/// Advance past one packed EXPORT closure or cstring field (either local u32 offset or length-prefixed symbol).
[[nodiscard]] int64_t xal_skip_exp_field(std::string ebin, int64_t pos) {
  const auto off = xal_read_u32_at(ebin, pos);
  if (off == int64_t{4294967295LL}) {
    const auto slen = xal_read_u32_at(ebin, al_fx_add(pos, int64_t{4}));
    (void)(xal_check_range(ebin, al_fx_add(pos, int64_t{8}), slen, "export field"));
    return al_fx_add(pos, al_fx_add(int64_t{8}, slen));
  } else {
    return al_fx_add(pos, int64_t{4});
  }
}

/// Seed the global function-arity map from the compiled _stdlib .xao2 object's packed EXPORT table.
[[nodiscard]] XalUniqintmap xal_seed_stdlib_sigs(std::string ebin, int64_t pos, int64_t n, XalUniqintmap gmap) {
  if (pos >= n) {
    return gmap;
  } else {
    const auto [fn, p1] = xal_read_str_at(ebin, pos);
    const auto p2 = xal_skip_exp_field(ebin, p1);
    const auto p3 = xal_skip_exp_field(ebin, p2);
    const auto ar = xal_u32_to_i32(xal_read_u32_at(ebin, p3));
    return xal_seed_stdlib_sigs(
      ebin,
      al_fx_add(p3, int64_t{4}),
      n,
      al_put(gmap, al_string_downcase(fn), ar)
    );
  }
}

/// Merge one unit's ordered public definitions into global arity, uniqueness, and capability maps (last-def-wins).
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xal_merge_top_ord_bin(std::string tbin, int64_t pos, int64_t n, XalIntmap gmap, XalIntmap umap, XalIntmap cmap) {
  if (pos >= n) {
    return std::make_tuple(gmap, umap, cmap);
  } else {
    const auto [nm, p1] = xal_read_str_at(tbin, pos);
    const auto ar = xal_u32_to_i32(xal_read_u32_at(tbin, p1));
    return xal_merge_top_ord_bin(
      tbin,
      al_fx_add(p1, int64_t{4}),
      n,
      al_put(gmap, nm, ar),
      al_if(al_has(umap, nm), [&]() { return al_del(umap, nm); }, [&]() { return umap; }),
      xal_t18c_del_bor(
        al_if(al_has(cmap, nm), [&]() { return al_del(cmap, nm); }, [&]() { return cmap; }),
        nm
      )
    );
  }
}

/// Fold every unit's packed public definitions, !unique masks, and capability masks into the global signature maps. A
/// unit's Wave-T18 borrow masks ride in the capability map under the reserved `" ?b <name>"` keys (no symbol starts
/// with a space), so the extern channel needs no fourth map.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xal_merge_all_sigs_loop(XalVeclist sums, XalIntmap gmap, XalIntmap umap, XalIntmap cmap) {
  if (al_is_null(sums)) {
    return std::make_tuple(gmap, umap, cmap);
  } else {
    const auto sum = al_head(sums);
    const auto tbin = al_at_c<4>(sum);
    const auto ubin = al_at_c<8>(sum);
    const auto cpbin = al_at_c<9>(sum);
    const auto [gm1, um1, cm1] = xal_merge_top_ord_bin(tbin, int64_t{0}, al_len(tbin), gmap, umap, cmap);
    const auto um2 = al_if((al_len(ubin) == int64_t{0}), [&]() { return um1; }, [&]() { return xal_unpack_u64_map_loop(ubin, int64_t{0}, al_len(ubin), um1); });
    [[maybe_unused]] const auto _x_th_1 = al_if((al_len(cpbin) == int64_t{0}), [&]() { return cm1; }, [&]() { return xal_unpack_u64_map_loop(cpbin, int64_t{0}, al_len(cpbin), cm1); });
    [[maybe_unused]] const auto _x_th_2 = xal_t18c_merge_bor(xal_t18c_sum_bor(sum), _x_th_1);
    return xal_merge_all_sigs_loop(al_tail(sums), gm1, um2, _x_th_2);
  }
}

/// Build the merged cross-unit global arity, uniqueness, and capability maps from all unit summaries.
[[nodiscard]] AlVal xal_merge_all_sigs(XalVeclist sums, XalIntmap gmap, XalIntmap umap, XalIntmap cmap) {
  return xal_merge_all_sigs_loop(sums, gmap, umap, cmap);
}

/// Encode an extern signature entry as arity, (arity . umask), (arity umask . cmask) or, with a Wave-T18 borrow mask,
/// (arity umask cmask . bmask) depending on nonzero masks.
[[nodiscard]] AlVal xal_ext_sig_val(std::string sym, int64_t ar, XalIntmap umap, XalIntmap cmap) {
  const auto um = [&]() -> AlVal {
    const auto u = al_map_get_or(umap, sym, int64_t{0});
    if (u > int64_t{0}) {
      return u;
    } else {
      return int64_t{0};
    }
  }();
  const auto cm = [&]() -> AlVal {
    const auto c = al_map_get_or(cmap, sym, int64_t{0});
    if (c > int64_t{0}) {
      return c;
    } else {
      return int64_t{0};
    }
  }();
  const auto bm = xal_t18c_bor_of(cmap, sym);
  if (bm > int64_t{0}) {
    return al_cons(ar, al_cons(um, al_cons(cm, bm)));
  } else if (cm > int64_t{0}) {
    return al_cons(ar, al_cons(um, cm));
  } else if (um > int64_t{0}) {
    return al_cons(ar, um);
  } else {
    return ar;
  }
}

/// Resolve a unit's external candidate symbols against global signature maps into an externs alist.
[[nodiscard]] std::vector<XalStranypair> xal_collect_externs_bin(std::string cbin, int64_t pos, int64_t n, XalIntmap gmap, XalIntmap umap, XalIntmap cmap, std::vector<XalStranypair> acc) {
  if (pos >= n) {
    return acc;
  } else {
    const auto [sym, npos] = xal_read_str_at(cbin, pos);
    const auto v = al_get(gmap, sym);
    if (al_truthy(v)) {
      return xal_collect_externs_bin(
        cbin,
        npos,
        n,
        gmap,
        umap,
        cmap,
        al_cons(al_cons(sym, xal_ext_sig_val(sym, v, umap, cmap)), acc)
      );
    } else {
      return xal_collect_externs_bin(cbin, npos, n, gmap, umap, cmap, acc);
    }
  }
}

/// Check whether any manifest unit declares external (import ...) dependencies.
[[nodiscard]] bool xal_any_imports_p(XalVeclist sums) {
  if (al_is_null(sums)) {
    return false;
  } else if (al_len(al_at_c<6>(al_head(sums))) > int64_t{0}) {
    return true;
  } else {
    return xal_any_imports_p(al_tail(sums));
  }
}

/// Index '<module>/<fn>' global definitions by module prefix (supporting hierarchical modules a/b/fn) for fast import extern expansion.
[[nodiscard]] std::unordered_map<std::string, std::vector<XalStranypair>> xal_build_mod_sig_map_loop(XalStrlist keys, XalIntmap gmap, XalIntmap umap, XalIntmap cmap, std::unordered_map<std::string, std::vector<XalStranypair>> msm) {
  if (al_is_null(keys)) {
    return msm;
  } else {
    const auto k = al_head(keys);
    const auto sl = xal_xif_last_slash(k, int64_t{0}, al_len(k), int64_t{-1});
    if (sl <= int64_t{0}) {
      return xal_build_mod_sig_map_loop(al_tail(keys), gmap, umap, cmap, msm);
    } else {
      const auto mname = al_sub(k, int64_t{0}, sl);
      const auto ent = al_cons(k, xal_ext_sig_val(k, al_narrow<int64_t>(al_map_get_or(gmap, k, int64_t{0})), umap, cmap));
      const auto cur = al_map_get_or(msm, mname, nullptr);
      return xal_build_mod_sig_map_loop(
        al_tail(keys),
        gmap,
        umap,
        cmap,
        al_put(msm, mname, al_cons(ent, cur))
      );
    }
  }
}

/// Build the module->signatures index when at least one unit uses (import ...).
[[nodiscard]] std::unordered_map<std::string, std::vector<XalStranypair>> xal_build_mod_sig_map(XalVeclist sums, XalIntmap gmap, XalIntmap umap, XalIntmap cmap) {
  if (xal_any_imports_p(sums)) {
    return xal_build_mod_sig_map_loop(al_map_keys(gmap), gmap, umap, cmap, {});
  } else {
    return {};
  }
}

/// Build a set of a unit's own public definition names so imported module signatures never shadow self definitions.
[[nodiscard]] XalUniqstrset xal_collect_tbin_set(std::string tbin, int64_t pos, int64_t n, XalUniqstrset acc) {
  if (pos >= n) {
    return acc;
  } else {
    const auto [nm, p1] = xal_read_str_at(tbin, pos);
    return xal_collect_tbin_set(tbin, al_fx_add(p1, int64_t{4}), n, al_put(acc, nm, true));
  }
}

/// Resolve a unit's candidate symbol references into a deduplicated externs HAMT map.
[[nodiscard]] XalUniqanymap xal_collect_externs_map(std::string cbin, int64_t pos, int64_t n, XalIntmap gmap, XalIntmap umap, XalIntmap cmap, XalUniqanymap acc) {
  if (pos >= n) {
    return acc;
  } else {
    const auto [sym, npos] = xal_read_str_at(cbin, pos);
    const auto v = al_get(gmap, sym);
    if (al_truthy(v)) {
      return xal_collect_externs_map(
        cbin,
        npos,
        n,
        gmap,
        umap,
        cmap,
        al_put(acc, sym, xal_ext_sig_val(sym, v, umap, cmap))
      );
    } else {
      return xal_collect_externs_map(cbin, npos, n, gmap, umap, cmap, acc);
    }
  }
}

/// Add an imported module's exported signatures to a unit's externs map, skipping names defined by the unit itself.
[[nodiscard]] XalUniqanymap xal_add_mod_sigs(std::vector<XalStranypair> ents, XalStrset self_sigs, XalUniqanymap acc) {
  if (al_list_empty(ents)) {
    return acc;
  } else {
    const auto e = al_head(ents);
    const auto k = al_head(e);
    if (al_has(self_sigs, k)) {
      return xal_add_mod_sigs(al_tail(ents), self_sigs, acc);
    } else {
      return xal_add_mod_sigs(al_tail(ents), self_sigs, al_put(acc, k, al_tail(e)));
    }
  }
}

/// Expand all (import <mod>) declarations in a unit into its externs map.
[[nodiscard]] XalUniqanymap xal_collect_import_externs(std::string ibin, int64_t pos, int64_t n, std::unordered_map<std::string, std::vector<XalStranypair>> mod_sig_map, XalStrset self_sigs, XalUniqanymap acc) {
  if (pos >= n) {
    return acc;
  } else {
    const auto [imp_mod, npos] = xal_read_str_at(ibin, pos);
    const auto ents = al_map_get_or(mod_sig_map, imp_mod, nullptr);
    return xal_collect_import_externs(
      ibin,
      npos,
      n,
      mod_sig_map,
      self_sigs,
      xal_add_mod_sigs(ents, self_sigs, acc)
    );
  }
}

/// Convert a HAMT map into an association list over the given key list.
template <typename K = AlVal, typename V = AlVal>
[[nodiscard]] std::vector<std::pair<K, V>> xal_map_to_alist(std::vector<K> keys, std::unordered_map<K, V> mp, std::vector<std::pair<K, V>> acc) {
  if (al_list_empty(keys)) {
    return acc;
  } else {
    const auto key = al_head(keys);
    return xal_map_to_alist(al_tail(keys), mp, al_cons(al_cons(key, al_get(mp, key)), acc));
  }
}

/// The compiler itself derives each module's interface (`xa-xao-iface`, run once
/// per distinct source+compiler and cached as an authenticated xif_<key>.xif
/// file). Line protocol: "XIF1" / "T trig..." / "M <meta>" / "S <name> <ar> <stub>".
/// A dependent module receives (xif-meta ..)/(xif-sig ..) items for exactly the
/// sibling names it references; they are part of its object cache key, so a
/// changed interface recompiles precisely the dependents that use it.
/// Find the offset of the next LF byte or end-of-text in an XIF1 interface buffer.
[[nodiscard]] int64_t xal_xif_line_end(std::string text, int64_t pos, int64_t n) {
  const auto nl = al_string_find(text, "\n", pos);
  if (nl < int64_t{0}) {
    return n;
  } else {
    return nl;
  }
}

/// Split an XIF1 'T' trigger line on ASCII spaces and unescape each token, failing closed on malformed escapes.
[[nodiscard]] std::tuple<AlVal, AlVal> xal_xif_split_sp(std::string s, int64_t i, int64_t n, int64_t start, XalStrlist acc) {
  if (i >= n) {
    if (start < n) {
      const auto u = xal_unesc_slice(s, start, n);
      if (al_is_null(u)) {
        return std::make_tuple(nullptr, "Malformed interface trigger line");
      } else {
        return std::make_tuple(al_reverse(al_cons(u, acc)), nullptr);
      }
    } else {
      return std::make_tuple(al_reverse(acc), nullptr);
    }
  } else if (al_at(s, i) == int64_t{32}) {
    if (start < i) {
      const auto u = xal_unesc_slice(s, start, i);
      if (al_is_null(u)) {
        return std::make_tuple(nullptr, "Malformed interface trigger line");
      } else {
        return xal_xif_split_sp(
          s,
          al_fx_add(i, int64_t{1}),
          n,
          al_fx_add(i, int64_t{1}),
          al_cons(u, acc)
        );
      }
    } else {
      return xal_xif_split_sp(s, al_fx_add(i, int64_t{1}), n, al_fx_add(i, int64_t{1}), acc);
    }
  } else {
    return xal_xif_split_sp(s, al_fx_add(i, int64_t{1}), n, start, acc);
  }
}

/// Reverse single-line XIF1 payload escapes (\\, \n, \r) on s[a,b), returning nil on malformed escapes or raw CR/LF.
[[nodiscard]] AlVal xal_xif_unesc_line_loop(std::string s, int64_t i, int64_t b, int64_t start, XalStrlist acc) {
  if (i >= b) {
    return al_bytes_concat(al_reverse(al_cons(al_sub(s, start, b), acc)));
  } else if ((al_at(s, i) == int64_t{10}) || (al_at(s, i) == int64_t{13})) {
    return nullptr;
  } else if (!(al_at(s, i) == int64_t{92})) {
    return xal_xif_unesc_line_loop(s, al_fx_add(i, int64_t{1}), b, start, acc);
  } else if (al_fx_add(i, int64_t{1}) >= b) {
    return nullptr;
  } else {
    const auto c = al_at(s, al_fx_add(i, int64_t{1}));
    const auto rep = [&]() -> AlVal {
      if (c == int64_t{92}) {
        return "\\";
      } else if (c == int64_t{110}) {
        return "\n";
      } else if (c == int64_t{114}) {
        return "\r";
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(rep)) {
      return nullptr;
    } else {
      return xal_xif_unesc_line_loop(
        s,
        al_fx_add(i, int64_t{2}),
        b,
        al_fx_add(i, int64_t{2}),
        al_cons(rep, al_cons(al_sub(s, start, i), acc))
      );
    }
  }
}

/// Decode an escaped XIF1 'M' or 'S' payload slice, returning nil if framing escapes are malformed.
[[nodiscard]] AlVal xal_xif_unesc_line(std::string s, int64_t a, int64_t b) {
  if (a >= b) {
    return nullptr;
  } else {
    return xal_xif_unesc_line_loop(s, a, b, a, nullptr);
  }
}

/// Check that xs is a proper list of non-empty strings (for validating __xa_mod_meta export/nullary/macro lists).
[[nodiscard]] bool xal_xif_str_list_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs) && al_is_str(al_head(xs)) && (al_len(al_head(xs)) > int64_t{0})) {
    return xal_xif_str_list_p(al_tail(xs));
  } else {
    return false;
  }
}

/// Check that xs is a proper list of (non-empty-string . non-neg-int) pairs (for validating __xa_mod_meta type lists).
[[nodiscard]] bool xal_xif_typ_list_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs)) {
    const auto e = al_head(xs);
    if (al_is_pair(e) &&
      al_is_str(al_head(e)) &&
      (al_len(al_head(e)) > int64_t{0}) &&
      al_is_int(al_tail(e)) &&
      (al_tail(e) >= int64_t{0})) {
      return xal_xif_typ_list_p(al_tail(xs));
    } else {
      return false;
    }
  } else {
    return false;
  }
}

/// Check the parameter list of one Wave-T9C trait method: `(("<param>" <type>) ...)`, never dotted pairs, so a
/// record stays readable by the one reader every tool shares.
[[nodiscard]] bool xal_xif_trait_params_p(auto ps) {
  if (al_is_null(ps)) {
    return true;
  } else if (al_is_pair(ps)) {
    const auto p = al_head(ps);
    if (al_is_pair(p) &&
      xal_xif_proper_list_p(p) &&
      (xal_list_len(p) == int64_t{2}) &&
      al_is_str(al_head(p)) &&
      (al_len(al_head(p)) > int64_t{0})) {
      return xal_xif_trait_params_p(al_tail(ps));
    } else {
      return false;
    }
  } else {
    return false;
  }
}

/// Check the optional contract slot of a trait method: a non-empty proper list of `(requires e ...)` /
/// `(ensures e ...)` / `(decreases e ...)` clauses, mirroring the compiler's `xa-tr-valid-ctrs-p`.
[[nodiscard]] bool xal_xif_trait_ctrs_p(auto cs) {
  if (al_is_null(cs)) {
    return true;
  } else if (al_is_pair(cs)) {
    const auto c = al_head(cs);
    if (al_is_pair(c) &&
      xal_xif_proper_list_p(c) &&
      al_is_sym(al_head(c)) &&
      (!al_is_null(al_head(c))) &&
      al_is_pair(al_tail(c)) &&
      al_truthy([&]() -> AlVal {
        const auto h = al_string_downcase(al_str(al_head(c)));
        return (al_equal(h, "requires") || al_equal(h, "ensures") || al_equal(h, "decreases"));
      }())) {
      return xal_xif_trait_ctrs_p(al_tail(cs));
    } else {
      return false;
    }
  } else {
    return false;
  }
}

/// Check the method list of a __xa_trait_meta record: each entry is
/// `("<Method>" (("<param>" <type>) ...) <ret> ("<eff>" ...) [((requires ...) (ensures ...) ...)] [<default-p>])`
/// with a declared return type; the fifth slot carries the method's contracts to impls in sibling units and the
/// optional Wave-T11 sixth slot marks a method the trait declares a default body for.
[[nodiscard]] bool xal_xif_trait_methods_p(auto ms) {
  if (al_is_null(ms)) {
    return true;
  } else if (al_is_pair(ms)) {
    const auto m = al_head(ms);
    if (al_is_pair(m) &&
      xal_xif_proper_list_p(m) &&
      xal_xif_trait_method_shape_p(m) &&
      al_is_str(al_nth(int64_t{0}, m)) &&
      (al_len(al_nth(int64_t{0}, m)) > int64_t{0}) &&
      xal_xif_trait_params_p(al_nth(int64_t{1}, m)) &&
      (!(al_is_null(al_nth(int64_t{2}, m)))) &&
      xal_xif_str_list_p(al_nth(int64_t{3}, m))) {
      return xal_xif_trait_methods_p(al_tail(ms));
    } else {
      return false;
    }
  } else {
    return false;
  }
}

/// Check the slot count and optional tail slots of one trait method entry: 4 bare slots, a 5th carrying the
/// method's contract clauses, or a Wave-T11 6th marking a method the trait declares a default body for (whose
/// contract slot may be empty).
[[nodiscard]] bool xal_xif_trait_method_shape_p(auto m) {
  const auto n = xal_list_len(m);
  if (n == int64_t{4}) {
    return true;
  } else if (n == int64_t{5}) {
    return (al_is_pair(al_nth(int64_t{4}, m)) && xal_xif_trait_ctrs_p(al_nth(int64_t{4}, m)));
  } else if (n == int64_t{6}) {
    return ((al_is_null(al_nth(int64_t{4}, m)) ||
        (al_is_pair(al_nth(int64_t{4}, m)) && xal_xif_trait_ctrs_p(al_nth(int64_t{4}, m)))) &&
      (al_is_null(al_nth(int64_t{5}, m)) || al_equal(al_nth(int64_t{5}, m), true)));
  } else {
    return false;
  }
}

/// Check the optional Wave-T11 supertrait slot of a __xa_trait_meta record: a proper list of non-empty lowercased
/// trait names, so `(trait (Ord a) :super (Eq a) ...)` publishes the supertraits an impl of `Ord` also owes.
[[nodiscard]] bool xal_xif_trait_supers_p(auto ss) {
  if (al_is_null(ss)) {
    return true;
  } else if (al_is_pair(ss)) {
    if (al_is_str(al_head(ss)) && (al_len(al_head(ss)) > int64_t{0})) {
      return xal_xif_trait_supers_p(al_tail(ss));
    } else {
      return false;
    }
  } else {
    return false;
  }
}

/// Check the optional Wave-T11 constraint slot of a __xa_impl_meta record: a proper list of
/// `("<tparam>" "<trait>" ...)` entries, the obligations a parameterized `(impl ((a Ord)) (Ord (list a)) ...)`
/// places on its type arguments.
[[nodiscard]] bool xal_xif_impl_constraints_p(auto cs) {
  if (al_is_null(cs)) {
    return true;
  } else if (al_is_pair(cs)) {
    const auto c = al_head(cs);
    if (al_is_pair(c) &&
      xal_xif_proper_list_p(c) &&
      (xal_list_len(c) >= int64_t{2}) &&
      xal_xif_str_list_p(c)) {
      return xal_xif_impl_constraints_p(al_tail(cs));
    } else {
      return false;
    }
  } else {
    return false;
  }
}

/// Check the method list of a __xa_impl_meta record: each entry is `("<method>" "<mangled>")`, pairing a trait
/// method with the impl helper name the shared mangling contract gives it.
[[nodiscard]] bool xal_xif_impl_methods_p(auto ms) {
  if (al_is_null(ms)) {
    return true;
  } else if (al_is_pair(ms)) {
    const auto m = al_head(ms);
    if (al_is_pair(m) &&
      xal_xif_proper_list_p(m) &&
      (xal_list_len(m) == int64_t{2}) &&
      al_is_str(al_nth(int64_t{0}, m)) &&
      (al_len(al_nth(int64_t{0}, m)) > int64_t{0}) &&
      al_is_str(al_nth(int64_t{1}, m)) &&
      (al_len(al_nth(int64_t{1}, m)) > int64_t{0})) {
      return xal_xif_impl_methods_p(al_tail(ms));
    } else {
      return false;
    }
  } else {
    return false;
  }
}

/// Validate that an unescaped XIF1 'M' payload parses as one well-formed __xa_struct_meta, __xa_data_meta, __xa_data_base, __xa_type_meta, __xa_mod_meta,
/// Wave-T9C trait/impl, or Wave-T14 __xa_tgen_meta (`xal-tgen-valid-p`) / __xa_tgen_none / __xa_tgen_retry form.
/// A __xa_type_meta record must carry its type-parameter list (effect parameters included, as "!e") in slot
/// 3 with exactly `arity` entries, so a record with tparams and target swapped is rejected here rather than
/// reaching the compiler's own interface validation.
[[nodiscard]] bool xal_xif_valid_meta_p(std::string m) {
  const auto r = al_try_parse_lisp(m);
  if (!(al_eq(al_at_c<0>(r), al_sym("ok")))) {
    return false;
  } else {
    const auto fs = al_at_c<1>(r);
    return (al_is_pair(fs) &&
      al_is_null(al_tail(fs)) &&
      al_truthy([&]() -> AlVal {
        const auto f = al_head(fs);
        return al_and(
          al_is_pair(f),
          [&]() -> AlVal {
            return al_and(
              xal_xif_proper_list_p(f),
              [&]() -> AlVal {
                return al_and(
                  al_is_sym(al_head(f)),
                  [&]() -> AlVal {
                    return [&]() -> AlVal {
                      const auto h = al_string_downcase(al_str(al_head(f)));
                      if (al_equal(h, "__xa_struct_meta")) {
                        return ((xal_list_len(f) >= int64_t{4}) &&
                          al_is_str(al_nth(int64_t{1}, f)) &&
                          (al_len(al_nth(int64_t{1}, f)) > int64_t{0}) &&
                          al_is_int(al_nth(int64_t{2}, f)) &&
                          (!(al_is_f64(al_nth(int64_t{2}, f)))) &&
                          (al_nth(int64_t{2}, f) >= int64_t{0}) &&
                          xal_xif_proper_list_p(al_nth(int64_t{3}, f)));
                      } else if (al_equal(h, "__xa_data_meta")) {
                        return ((xal_list_len(f) >= int64_t{4}) &&
                          al_is_str(al_nth(int64_t{1}, f)) &&
                          (al_len(al_nth(int64_t{1}, f)) > int64_t{0}) &&
                          al_is_int(al_nth(int64_t{2}, f)) &&
                          (!(al_is_f64(al_nth(int64_t{2}, f)))) &&
                          xal_xif_proper_list_p(al_nth(int64_t{3}, f)));
                      } else if (al_equal(h, "__xa_data_base")) {
                        return ((xal_list_len(f) == int64_t{3}) &&
                          al_is_str(al_nth(int64_t{1}, f)) &&
                          (al_len(al_nth(int64_t{1}, f)) > int64_t{0}) &&
                          al_is_int(al_nth(int64_t{2}, f)) &&
                          (!(al_is_f64(al_nth(int64_t{2}, f)))) &&
                          (al_nth(int64_t{2}, f) >= int64_t{1000}) &&
                          (al_nth(int64_t{2}, f) < int64_t{6401000}) &&
                          (al_mod(al_fx_sub(al_nth(int64_t{2}, f), int64_t{1000}), int64_t{64}) == int64_t{0}));
                      } else if (al_equal(h, "__xa_type_meta")) {
                        return al_and(
                          al_or(
                            (xal_list_len(f) == int64_t{5}),
                            [&]() -> AlVal {
                              return al_and(
                                (xal_list_len(f) == int64_t{6}),
                                [&]() -> AlVal {
                                  return (al_eq(al_nth(int64_t{5}, f), true) || xal_xif_ref_mark_p(al_nth(int64_t{5}, f)));
                                }
                              );
                            }
                          ),
                          [&]() -> AlVal {
                            return (al_is_str(al_nth(int64_t{1}, f)) &&
                              (al_len(al_nth(int64_t{1}, f)) > int64_t{0}) &&
                              al_is_int(al_nth(int64_t{2}, f)) &&
                              (!(al_is_f64(al_nth(int64_t{2}, f)))) &&
                              (al_nth(int64_t{2}, f) >= int64_t{0}) &&
                              xal_xif_str_list_p(al_nth(int64_t{3}, f)) &&
                              (xal_list_len(al_nth(int64_t{3}, f)) == al_nth(int64_t{2}, f)));
                          }
                        );
                      } else if (al_equal(h, "__xa_trait_meta")) {
                        return al_and(
                          (xal_list_len(f) >= int64_t{5}),
                          [&]() -> AlVal {
                            return al_and(
                              (xal_list_len(f) <= int64_t{6}),
                              [&]() -> AlVal {
                                return al_and(
                                  al_is_str(al_nth(int64_t{1}, f)),
                                  [&]() -> AlVal {
                                    return al_and(
                                      (al_len(al_nth(int64_t{1}, f)) > int64_t{0}),
                                      [&]() -> AlVal {
                                        return al_and(
                                          al_is_str(al_nth(int64_t{2}, f)),
                                          [&]() -> AlVal {
                                            return al_and(
                                              (al_len(al_nth(int64_t{2}, f)) > int64_t{0}),
                                              [&]() -> AlVal {
                                                return al_and(
                                                  al_is_str(al_nth(int64_t{3}, f)),
                                                  [&]() -> AlVal {
                                                    return al_and(
                                                      (al_len(al_nth(int64_t{3}, f)) > int64_t{0}),
                                                      [&]() -> AlVal {
                                                        return al_and(
                                                          xal_xif_proper_list_p(al_nth(int64_t{4}, f)),
                                                          [&]() -> AlVal {
                                                            return al_and(
                                                              al_is_pair(al_nth(int64_t{4}, f)),
                                                              [&]() -> AlVal {
                                                                return al_and(
                                                                  xal_xif_trait_methods_p(al_nth(int64_t{4}, f)),
                                                                  [&]() -> AlVal {
                                                                    return al_or(
                                                                      (xal_list_len(f) == int64_t{5}),
                                                                      [&]() -> AlVal {
                                                                        return (xal_xif_proper_list_p(al_nth(int64_t{5}, f)) &&
                                                                          xal_xif_trait_supers_p(al_nth(int64_t{5}, f)));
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
                      } else if (al_equal(h, "__xa_impl_meta")) {
                        return al_and(
                          (xal_list_len(f) >= int64_t{4}),
                          [&]() -> AlVal {
                            return al_and(
                              (xal_list_len(f) <= int64_t{5}),
                              [&]() -> AlVal {
                                return al_and(
                                  al_is_str(al_nth(int64_t{1}, f)),
                                  [&]() -> AlVal {
                                    return al_and(
                                      (al_len(al_nth(int64_t{1}, f)) > int64_t{0}),
                                      [&]() -> AlVal {
                                        return al_and(
                                          al_is_str(al_nth(int64_t{2}, f)),
                                          [&]() -> AlVal {
                                            return al_and(
                                              (al_len(al_nth(int64_t{2}, f)) > int64_t{0}),
                                              [&]() -> AlVal {
                                                return al_and(
                                                  xal_xif_proper_list_p(al_nth(int64_t{3}, f)),
                                                  [&]() -> AlVal {
                                                    return al_and(
                                                      al_is_pair(al_nth(int64_t{3}, f)),
                                                      [&]() -> AlVal {
                                                        return al_and(
                                                          xal_xif_impl_methods_p(al_nth(int64_t{3}, f)),
                                                          [&]() -> AlVal {
                                                            return al_or(
                                                              (xal_list_len(f) == int64_t{4}),
                                                              [&]() -> AlVal {
                                                                return (xal_xif_proper_list_p(al_nth(int64_t{4}, f)) &&
                                                                  xal_xif_impl_constraints_p(al_nth(int64_t{4}, f)));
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
                      } else if (al_equal(h, "__xa_tgen_meta")) {
                        return al_and(
                          al_string_eq_at(m, int64_t{0}, "(__xa_tgen_meta "),
                          [&]() -> AlVal {
                            return xal_tgen_valid_p(f);
                          }
                        );
                      } else if (al_equal(h, "__xa_tgen_retry")) {
                        return (al_equal(m, "(__xa_tgen_retry)") && (xal_list_len(f) == int64_t{1}));
                      } else if (al_equal(h, "__xa_tgen_none")) {
                        return al_and(
                          al_string_eq_at(m, int64_t{0}, "(__xa_tgen_none "),
                          [&]() -> AlVal {
                            return al_and(
                              (xal_list_len(f) == int64_t{3}),
                              [&]() -> AlVal {
                                return al_and(
                                  xal_tgen_name_p(al_nth(int64_t{1}, f)),
                                  [&]() -> AlVal {
                                    return (al_is_str(al_nth(int64_t{2}, f)) && (al_len(al_nth(int64_t{2}, f)) > int64_t{0}));
                                  }
                                );
                              }
                            );
                          }
                        );
                      } else if (al_equal(h, "__xa_xif_feat")) {
                        return al_and(xal_t18_feat_marker_p(m), [&]() -> AlVal { return (xal_list_len(f) == int64_t{2}); });
                      } else if (al_equal(h, "__xa_mod_meta")) {
                        return ((xal_list_len(f) == int64_t{6}) &&
                          al_is_str(al_nth(int64_t{1}, f)) &&
                          (al_len(al_nth(int64_t{1}, f)) > int64_t{0}) &&
                          xal_xif_str_list_p(al_nth(int64_t{2}, f)) &&
                          xal_xif_typ_list_p(al_nth(int64_t{3}, f)) &&
                          xal_xif_str_list_p(al_nth(int64_t{4}, f)) &&
                          xal_xif_str_list_p(al_nth(int64_t{5}, f)));
                      } else if (al_truthy(xal_t15_member_p(
                        h,
                        al_list("__xa_trait_meta2", "__xa_impl_meta2", "__xa_xif_feat", "__xa_newtype_meta")
                      ))) {
                        return xal_xif_valid_meta2_p(h, m, f);
                      } else if (al_truthy(xal_xu_head_p(h))) {
                        return xal_xu_valid_p(h, m, f);
                      } else if (al_equal(h, "abi-entry")) {
                        return xa_xao_abi_entry_form_ok_p(f);
                      } else {
                        return nullptr;
                      }
                    }();
                  }
                );
              }
            );
          }
        );
      }()));
  }
}

/// Check that xs is a proper list of non-nil symbols (generic/effect-polymorphic def header params).
[[nodiscard]] bool xal_xif_sym_list_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs) && al_is_sym(al_head(xs)) && (!al_is_null(al_head(xs)))) {
    return xal_xif_sym_list_p(al_tail(xs));
  } else {
    return false;
  }
}

/// Check one def header type-parameter entry: a bare `a`/`!e` symbol, a `(a Trait ...)` constraint, or a constraint with list effect args like `(Store a (!io !fs))`.
[[nodiscard]] bool xal_xif_hdr_tparam_p(auto x) {
  return ((al_is_sym(x) && (!al_is_null(x))) ||
    (al_is_pair(x) &&
      xal_xif_proper_list_p(x) &&
      al_is_pair(al_tail(x)) &&
      al_is_sym(al_head(x)) &&
      (!al_is_null(al_head(x))) &&
      al_truthy(xal_t18_hdr_entry_args_p(al_tail(x)))));
}

/// Check a def header's type-parameter list, accepting trait-constrained entries and Wave-T15/T18 `:where` tails beside plain tparams.
[[nodiscard]] bool xal_xif_hdr_tparam_list_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs) &&
    al_is_sym(al_head(xs)) &&
    (!al_is_null(al_head(xs))) &&
    al_equal(al_string_downcase(al_str(al_head(xs))), ":where")) {
    return al_truthy(xal_t15_where_p(al_tail(xs)));
  } else if (al_is_pair(xs) && xal_xif_hdr_tparam_p(al_head(xs))) {
    return xal_xif_hdr_tparam_list_p(al_tail(xs));
  } else {
    return false;
  }
}

/// True for a refinement binder symbol, exactly as the compiler's `xa-ref-binder-sym-p`: not nil, `t`, `_`, a keyword,
/// a `!` effect token or a module-qualified `a/b` name (the reserved `__xa_` space is rejected by the clean check).
// local
[[nodiscard]] bool xal_xif_binder_p(auto b) {
  return (al_is_sym(b) &&
    (!al_is_null(b)) &&
    (!(al_eq(b, true))) &&
    al_truthy([&]() -> AlVal {
      const auto s = al_string_downcase(al_str(b));
      return ((al_len(s) > int64_t{0}) &&
        (!(al_at_c<0>(s) == int64_t{58})) &&
        (!(al_at_c<0>(s) == int64_t{33})) &&
        (!(al_equal(s, "t"))) &&
        (!(al_equal(s, "nil"))) &&
        (!(al_equal(s, "_"))) &&
        (al_string_find(s, "/", int64_t{0}) < int64_t{0}));
    }()));
}

/// True when every element of `ps` is a call-shaped predicate `(head ...)` with a symbol head.
// local
[[nodiscard]] bool xal_xif_preds_p(auto ps) {
  if (al_is_null(ps)) {
    return true;
  } else if (al_is_pair(ps) &&
    al_is_pair(al_head(ps)) &&
    al_is_sym(al_head(al_head(ps))) &&
    (!al_is_null(al_head(al_head(ps))))) {
    return xal_xif_preds_p(al_tail(ps));
  } else {
    return false;
  }
}

/// True when every chain level is `(binder pred ...)` with at least one predicate.
// local
[[nodiscard]] bool xal_xif_levels_p(auto lvs) {
  if (al_is_null(lvs)) {
    return true;
  } else if (al_is_pair(lvs) &&
    al_is_pair(al_head(lvs)) &&
    xal_xif_binder_p(al_head(al_head(lvs))) &&
    al_is_pair(al_tail(al_head(lvs))) &&
    xal_xif_preds_p(al_tail(al_head(lvs)))) {
    return xal_xif_levels_p(al_tail(lvs));
  } else {
    return false;
  }
}

/// Head of a container type node of a `(ctr T)` mark (`list`, `vec`, `vector`, `pvec`, `map`), or "".
// local
[[nodiscard]] std::string xal_xif_ctr_head(auto x) {
  if (al_is_pair(x) && al_is_sym(al_head(x)) && (!al_is_null(al_head(x)))) {
    const auto h = al_string_downcase(al_str(al_head(x)));
    const auto n = xal_list_len(x);
    if ((n == int64_t{2}) &&
      (al_equal(h, "list") || al_equal(h, "vec") || al_equal(h, "vector") || al_equal(h, "pvec"))) {
      return h;
    } else if ((n == int64_t{3}) &&
      (al_equal(h, "vec") || al_equal(h, "vector")) &&
      (al_is_sym(al_nth(int64_t{2}, x)) ||
        (al_is_int(al_nth(int64_t{2}, x)) && (!(al_is_f64(al_nth(int64_t{2}, x))))))) {
      return h;
    } else if ((n == int64_t{3}) && al_equal(h, "map")) {
      return h;
    } else {
      return "";
    }
  } else {
    return "";
  }
}

/// True for a record type node `(record item ...)`.
// local
[[nodiscard]] bool xal_xif_rec_p(auto x) {
  return (al_is_pair(x) &&
    al_is_sym(al_head(x)) &&
    al_equal(al_string_downcase(al_str(al_head(x))), "record"));
}

/// True for a nullable type node `(? T)`.
// local
[[nodiscard]] bool xal_xif_opt_p(auto x) {
  return (al_is_pair(x) &&
    al_is_sym(al_head(x)) &&
    al_equal(al_str(al_head(x)), "?") &&
    (xal_list_len(x) == int64_t{2}));
}

/// True for the top of a `(ctr T)` mark: a container, a nullable container or alias name `(? Name)`, or a record.
// local
[[nodiscard]] bool xal_xif_ctr_top_p(auto x) {
  const auto t0 = al_if(xal_xif_opt_p(x), [&]() { return al_nth(int64_t{1}, x); }, [&]() { return x; });
  return (xal_xif_rec_p(t0) ||
    (!(al_equal(xal_xif_ctr_head(t0), ""))) ||
    (xal_xif_opt_p(x) && al_is_sym(t0) && (!al_is_null(t0)) && (!(al_eq(t0, true)))));
}

/// Field types of a record's items `(:k T)` / `(:k :opt T)` pushed onto `stk`; `&open` and its row stay out.
// local
[[nodiscard]] std::vector<AlVal> xal_xif_rec_items(AlVal items, std::vector<AlVal> stk) {
  if (!al_is_pair(items)) {
    return stk;
  } else if (al_is_pair(al_head(items)) && (xal_list_len(al_head(items)) >= int64_t{2})) {
    return xal_xif_rec_items(al_tail(items), al_cons(al_head(al_reverse(al_head(items))), stk));
  } else {
    return xal_xif_rec_items(al_tail(items), stk);
  }
}

/// Validates every type node of a `(ctr T)` mark: names, length indices, containers, `(? T)`, record forms, and
/// inline refinement specs `(Base binder pred ...)` with a valid binder and call-shaped predicates.
// local
[[nodiscard]] bool xal_xif_ctr_types_p(std::vector<AlVal> stk, int64_t n) {
  if (al_list_empty(stk)) {
    return true;
  } else if (n > int64_t{4096}) {
    return false;
  } else if (al_is_sym(al_head(stk)) || (al_is_int(al_head(stk)) && (!al_is_f64(al_head(stk))))) {
    return xal_xif_ctr_types_p(al_tail(stk), al_fx_add(n, int64_t{1}));
  } else if (!(al_is_pair(al_head(stk)) && xal_xif_proper_list_p(al_head(stk)))) {
    return false;
  } else if (!(al_equal(xal_xif_ctr_head(al_head(stk)), ""))) {
    return xal_xif_ctr_types_p(
      al_append(al_tail(al_head(stk)), al_tail(stk)),
      al_fx_add(n, int64_t{1})
    );
  } else if (xal_xif_opt_p(al_head(stk))) {
    return xal_xif_ctr_types_p(
      al_cons(al_nth(int64_t{1}, al_head(stk)), al_tail(stk)),
      al_fx_add(n, int64_t{1})
    );
  } else if (xal_xif_rec_p(al_head(stk))) {
    return xal_xif_ctr_types_p(
      xal_xif_rec_items(al_tail(al_head(stk)), al_tail(stk)),
      al_fx_add(n, int64_t{1})
    );
  } else if ((xal_list_len(al_head(stk)) >= int64_t{3}) &&
    al_is_sym(al_head(al_head(stk))) &&
    xal_xif_binder_p(al_nth(int64_t{1}, al_head(stk))) &&
    xal_xif_preds_p(al_tail(al_tail(al_head(stk))))) {
    return xal_xif_ctr_types_p(al_tail(stk), al_fx_add(n, int64_t{1}));
  } else {
    return false;
  }
}

/// Strict check of slot 5 of a `__xa_type_meta` record: `(refine (binder pred ...) ...)`, the base-first chain
/// levels of a refined alias, or `(ctr T)`, the raw container, nullable container or record target of an alias that
/// carries a refinement inside.
// local
[[nodiscard]] bool xal_xif_ref_mark_p(auto m) {
  return (al_is_pair(m) &&
    xal_xif_proper_list_p(m) &&
    al_is_sym(al_head(m)) &&
    al_is_pair(al_tail(m)) &&
    al_truthy(xal_t21a_clean_p(al_list(m), int64_t{0})) &&
    al_truthy([&]() -> AlVal {
      const auto h = al_string_downcase(al_str(al_head(m)));
      if (al_equal(h, "refine")) {
        return xal_xif_levels_p(al_tail(m));
      } else if (al_equal(h, "ctr")) {
        return (al_is_null(al_tail(al_tail(m))) &&
          xal_xif_ctr_top_p(al_nth(int64_t{1}, m)) &&
          xal_xif_ctr_types_p(std::vector<AlVal>{al_nth(int64_t{1}, m)}, int64_t{0}));
      } else {
        return nullptr;
      }
    }()));
}

/// Check that xs is a proper nil-terminated list (rejecting dotted tails on XIF1 stubs).
[[nodiscard]] bool xal_xif_proper_list_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs)) {
    return xal_xif_proper_list_p(al_tail(xs));
  } else {
    return false;
  }
}

/// Count bound parameters in an XIF1 stub parameter list, excluding the `&rest` variadic marker.
[[nodiscard]] int64_t xal_xif_param_count(auto ps, int64_t acc) {
  if (al_is_null(ps)) {
    return acc;
  } else if (al_is_sym(al_head(ps)) &&
    (!al_is_null(al_head(ps))) &&
    al_equal(al_string_downcase(al_str(al_head(ps))), "&rest")) {
    return xal_xif_param_count(al_tail(ps), acc);
  } else {
    return xal_xif_param_count(al_tail(ps), al_fx_add(acc, int64_t{1}));
  }
}

/// Validate that an unescaped XIF1 'S' stub parses as one plain or generic/effect-poly def/defun matching the declared name, with optional expected arity (`< 0` skips arity match).
[[nodiscard]] bool xal_xif_valid_stub_ar_p(std::string name, int64_t ar, std::string stub) {
  const auto r = al_try_parse_lisp(stub);
  if (!(al_eq(al_at_c<0>(r), al_sym("ok")))) {
    return false;
  } else {
    const auto fs = al_at_c<1>(r);
    return (al_is_pair(fs) &&
      al_is_null(al_tail(fs)) &&
      al_truthy([&]() -> AlVal {
        const auto f = al_head(fs);
        return al_and(
          al_is_pair(f),
          [&]() -> AlVal {
            return al_and(
              xal_xif_proper_list_p(f),
              [&]() -> AlVal {
                return al_and(
                  al_is_sym(al_head(f)),
                  [&]() -> AlVal {
                    return al_and(
                      [&]() -> AlVal {
                        const auto h = al_string_downcase(al_str(al_head(f)));
                        return (al_equal(h, "def") || al_equal(h, "defun"));
                      }(),
                      [&]() -> AlVal {
                        return al_and(
                          al_is_pair(al_tail(f)),
                          [&]() -> AlVal {
                            return al_and(
                              al_is_pair(al_tail(al_tail(f))),
                              [&]() -> AlVal {
                                return al_and(
                                  al_is_pair(al_tail(al_tail(al_tail(f)))),
                                  [&]() -> AlVal {
                                    return al_and(
                                      xal_xif_proper_list_p(al_nth(int64_t{2}, f)),
                                      [&]() -> AlVal {
                                        return al_and(
                                          xal_xif_records_ok_p(
                                            xal_xif_stub_param_types(al_nth(int64_t{2}, f), al_list(al_tail(al_tail(al_tail(f))))),
                                            int64_t{0}
                                          ),
                                          [&]() -> AlVal {
                                            return al_and(
                                              ((ar < int64_t{0}) || (xal_xif_param_count(al_nth(int64_t{2}, f), int64_t{0}) == ar)),
                                              [&]() -> AlVal {
                                                return [&]() -> AlVal {
                                                  const auto hdr = al_nth(int64_t{1}, f);
                                                  if (al_is_sym(hdr) && (!al_is_null(hdr))) {
                                                    return al_equal(al_string_downcase(al_str(hdr)), al_string_downcase(name));
                                                  } else if (al_is_pair(hdr) &&
                                                    al_is_sym(al_head(hdr)) &&
                                                    (!al_is_null(al_head(hdr))) &&
                                                    al_is_pair(al_tail(hdr)) &&
                                                    xal_xif_hdr_tparam_list_p(al_tail(hdr))) {
                                                    return al_equal(al_string_downcase(al_str(al_head(hdr))), al_string_downcase(name));
                                                  } else {
                                                    return nullptr;
                                                  }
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
                        );
                      }
                    );
                  }
                );
              }
            );
          }
        );
      }()));
  }
}

/// Wave-T15: every `(record ...)` / `(!record ...)` form inside a stub's parameter list and return spec must follow
/// the record grammar (keyword keys, `(:k T)` or `(:k :opt T)`, no duplicate key, `&open [r]` last), so a hand-edited
/// `(record (:k))` is rejected rather than accepted as a well-formed list. Explicit stack; bounded node count.
[[nodiscard]] bool xal_xif_records_ok_p(auto stk, int64_t n) {
  if (al_is_null(stk)) {
    return true;
  } else if (n > int64_t{100000}) {
    return false;
  } else if (!al_is_pair(al_head(stk))) {
    return xal_xif_records_ok_p(al_tail(stk), al_fx_add(n, int64_t{1}));
  } else if (xal_xif_rec_head_p(al_head(al_head(stk)))) {
    return (al_truthy(xal_xif_rec_items_ok_p(al_tail(al_head(stk)), nullptr)) &&
      al_truthy(xal_t21_rec_fields_ok_p(al_tail(al_head(stk)))) &&
      xal_xif_records_ok_p(
        xal_xif_rec_push_types(al_tail(al_head(stk)), al_tail(stk)),
        al_fx_add(n, int64_t{1})
      ));
  } else if (al_truthy(xal_t18_dyn_head_p(al_head(al_head(stk))))) {
    return (al_truthy(xal_t18_dyn_type_p(al_head(stk))) &&
      xal_xif_records_ok_p(
        xal_t18_dyn_push_types(al_head(stk), al_tail(stk)),
        al_fx_add(n, int64_t{1})
      ));
  } else if (al_truthy(xal_t21_vec_form_p(al_head(stk)))) {
    return (al_truthy(xal_t21_vec_type_ok_p(al_head(stk))) &&
      xal_xif_records_ok_p(
        xal_t21_vec_push_types(al_head(stk), al_tail(stk)),
        al_fx_add(n, int64_t{1})
      ));
  } else {
    return xal_xif_records_ok_p(
      xal_xif_push_elems(al_head(stk), al_tail(stk)),
      al_fx_add(n, int64_t{1})
    );
  }
}

/// Pushes every element of list `xs` (and an improper tail atom) onto the walk stack `rem`.
[[nodiscard]] AlVal xal_xif_push_elems(auto xs, auto rem) {
  if (al_is_null(xs)) {
    return rem;
  } else if (!al_is_pair(xs)) {
    return al_cons(xs, rem);
  } else {
    return xal_xif_push_elems(al_tail(xs), al_cons(al_head(xs), rem));
  }
}

/// Type positions of a stub: each typed parameter's annotation (never a binder name, so a parameter called `record`
/// is not read as a type), pushed in front of `acc` (the return spec and capability tail).
[[nodiscard]] AlVal xal_xif_stub_param_types(auto ps, auto acc) {
  if (!al_is_pair(ps)) {
    return acc;
  } else if (al_is_pair(al_head(ps)) && al_is_pair(al_tail(al_head(ps)))) {
    return xal_xif_stub_param_types(al_tail(ps), al_cons(al_tail(al_head(ps)), acc));
  } else {
    return xal_xif_stub_param_types(al_tail(ps), acc);
  }
}

/// True for the `record` / `!record` type heads.
[[nodiscard]] bool xal_xif_rec_head_p(auto h) {
  return (al_is_sym(h) &&
    (!al_is_null(h)) &&
    (al_equal(al_string_downcase(al_str(h)), "record") ||
      al_equal(al_string_downcase(al_str(h)), "!record")));
}

/// True for a keyword record key symbol (`:k`, at least one byte after the colon).
[[nodiscard]] bool xal_xif_rec_kw_p(auto k) {
  return (al_is_sym(k) &&
    (!al_is_null(k)) &&
    (al_len(al_str(k)) >= int64_t{2}) &&
    (al_at_c<0>(al_str(k)) == int64_t{58}));
}

