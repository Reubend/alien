// [Alien pure view (cpp) | 206 fns, 0 structs | 0 effectful]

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
inline std::vector<int64_t> al_i64_vec_make(int64_t n, int64_t v) { return std::vector<int64_t>(static_cast<std::size_t>(n > 0 ? n : 0), v); }
template <typename C, typename I, typename V> inline C al_vec_set(C c, const I& idx, const V& v) {
  if constexpr (requires { c.size(); c[std::size_t{0}]; typename C::value_type; }) {
    using E = typename C::value_type;
    const int64_t k = al_int(idx);
    if (k >= 0 && k < static_cast<int64_t>(c.size())) {
      if constexpr (std::is_integral_v<E> && !std::is_same_v<E, bool>) c[static_cast<std::size_t>(k)] = static_cast<E>(al_int(v));
      else if constexpr (std::is_floating_point_v<E>) c[static_cast<std::size_t>(k)] = static_cast<E>(al_f64(v));
      else c[static_cast<std::size_t>(k)] = static_cast<E>(v);
    }
  } else { (void)idx; (void)v; }
  return c;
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
template <typename F, typename A, typename M> inline auto al_map_fold(F&& fn, A acc, const M& m) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; typename DM::mapped_type; }) {
    for (const auto& kv : m) acc = fn(acc, kv.first, kv.second);
    return acc;
  } else if constexpr (std::is_same_v<DM, AlVal>) {
    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_map_fold(std::forward<F>(fn), std::move(acc), *mp);
    throw std::runtime_error("Expected map");
  } else { (void)fn; (void)acc; (void)m; throw std::runtime_error("Expected map"); }
}
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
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
inline std::vector<AlVal> al_pmap(const AlVal&, const AlVal&) { return {}; }

[[nodiscard]] AlVal xa_air_opt_l_flush_members(auto members, auto batch_map);
[[nodiscard]] AlVal xa_air_opt_l_cbr_want_names(auto names, auto want, int64_t nw);
[[nodiscard]] AlVal xa_air_ipa_pl_rw_blks(auto nm, auto blks, auto rpo, auto cands, auto ppl, auto rpl, auto bpl, auto lm, auto edits, auto chg);
[[nodiscard]] AlVal xa_air_ipa_lr_i64_op(auto d0, auto op, auto args, auto valtbl, auto lm1, auto rm, auto addk_m);
[[nodiscard]] AlVal xa_air_ipa_lr_drop_rng(auto fs, auto acc);
[[nodiscard]] AlVal xa_air_ipa_svnm_x64_merge(auto ks, auto clean_m, auto ok_m);
[[nodiscard]] AlVal xa_air_ipa_svnm_x64_clean_map(auto fns);
[[nodiscard]] AlVal xa_air_ipa_svnm_promote_loop(auto fns, auto clean_m, auto acc);
[[nodiscard]] AlVal xa_air_r2u64_tq_is(std::vector<AlVal> iv, int64_t i, int64_t n, auto zq, auto aq);
[[nodiscard]] AlVal xa_air_r2u64_gd_mark(auto vs, auto w_m, auto bad_m);

/// src/xa_air_opt_airl_a2.aln -- AIR-L Allocation Coalescing and Jump Threading (companion shard of src/xa_air_opt_airl_a.aln)
/// Allocation Coalescing (straight-line barrier-free runs, total <= YOUNG_MAX=32768)
/// Extracts the constant 8-byte-aligned size (8..YOUNG_MAX) of an l.alloc eligible for coalescing, or -1.
[[nodiscard]] AlVal xa_air_opt_l_const_alloc_size(auto ins) {
  const auto op = xa_air_inst_op(ins);
  if (al_equal(al_if(al_is_str(op), [&]() { return op; }, [&]() { return al_str(op); }), "l.alloc")) {
    const auto args = xa_air_inst_args(ins);
    if (al_is_pair(args) &&
      al_is_pair(al_tail(args)) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("imm-i")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("imm-i"))) {
      const auto sz = xa_air_v_op_arg1(al_nth(int64_t{0}, args));
      if ((sz >= int64_t{8}) && (sz <= xa_air_young_max()) && (al_mod(sz, int64_t{8}) == int64_t{0})) {
        return sz;
      } else {
        return int64_t{-1};
      }
    } else {
      return int64_t{-1};
    }
  } else {
    return int64_t{-1};
  }
}

/// Identifies instructions that may GC, trap, call, or write-barrier, terminating an allocation-coalescing run.
[[nodiscard]] AlVal xa_air_opt_l_coalesce_barrier_p(auto ins) {
  const auto op = xa_air_inst_op(ins);
  const auto opstr = al_str(op);
  const auto info = xa_air_op_info(op);
  if (al_is_null(info)) {
    return true;
  } else {
    const auto flags = xa_air_v_op_flags(info);
    const auto eff = xa_air_opt_inst_eff_with_info(ins, info);
    return al_or(
      (!((eff & int64_t{508}) == int64_t{0})),
      [&]() -> AlVal {
        return al_or(
          (!((flags & int64_t{1001}) == int64_t{0})),
          [&]() -> AlVal {
            return al_or(
              xa_air_v_any_call_op_p(opstr),
              [&]() -> AlVal {
                return (al_equal(opstr, "h.mv.call") ||
                  al_equal(opstr, "l.alloc") ||
                  al_equal(opstr, "l.alloc.fill") ||
                  al_equal(opstr, "l.store.wb") ||
                  al_equal(opstr, "l.memcpy") ||
                  al_equal(opstr, "l.memset") ||
                  al_equal(opstr, "l.tc.store") ||
                  al_equal(opstr, "l.sys") ||
                  al_equal(opstr, "h.arena.enter") ||
                  al_equal(opstr, "h.arena.exit") ||
                  al_equal(opstr, "h.catch.enter") ||
                  al_equal(opstr, "h.catch.exit") ||
                  al_equal(opstr, "h.fuel"));
              }
            );
          }
        );
      }
    );
  }
}

/// Strips prior alloc-batch-total and alloc-batch-member attributes so coalescing annotation stays idempotent.
[[nodiscard]] AlVal xa_air_opt_l_strip_batch_attrs(auto attrs) {
  return xa_air_opt_attrs_del(
    xa_air_opt_attrs_del(attrs, "alloc-batch-total"),
    "alloc-batch-member"
  );
}

/// Clears stale allocation-coalescing attributes from an l.alloc instruction before re-marking.
[[nodiscard]] AlVal xa_air_opt_l_clear_batch_inst(auto ins) {
  if (al_equal(al_str(xa_air_inst_op(ins)), "l.alloc")) {
    return xa_air_mk_inst(
      xa_air_inst_dsts(ins),
      xa_air_inst_op(ins),
      xa_air_inst_args(ins),
      xa_air_inst_facts(ins),
      xa_air_inst_src(ins),
      xa_air_opt_l_strip_batch_attrs(xa_air_inst_attrs(ins))
    );
  } else {
    return ins;
  }
}

/// Rewrites a block's instructions to stamp coalesced l.alloc leaders with alloc-batch-total and followers with alloc-batch-member.
[[nodiscard]] AlVal xa_air_opt_l_mark_batch_insts(auto insts, auto i, auto n, auto batch_map, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto ins = xa_air_opt_l_clear_batch_inst(al_vec_ref(insts, i));
    const auto bval = al_if(al_is_null(batch_map), [&]() { return nullptr; }, [&]() { return al_get(batch_map, i); });
    const auto nins = [&]() -> AlVal {
      if (al_is_null(bval)) {
        return ins;
      } else {
        const auto nattrs = al_if(al_eq(bval, al_sym("member")), [&]() { return xa_air_opt_attrs_set(xa_air_inst_attrs(ins), "alloc-batch-member", true); }, [&]() { return xa_air_opt_attrs_set(xa_air_inst_attrs(ins), "alloc-batch-total", bval); });
        return xa_air_mk_inst(
          xa_air_inst_dsts(ins),
          xa_air_inst_op(ins),
          xa_air_inst_args(ins),
          xa_air_inst_facts(ins),
          xa_air_inst_src(ins),
          nattrs
        );
      }
    }();
    return xa_air_opt_l_mark_batch_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      batch_map,
      al_cons(nins, acc)
    );
  }
}

/// Records a completed run of 2+ barrier-free l.alloc instructions into the batch-annotation map.
[[nodiscard]] AlVal xa_air_opt_l_flush_batch(auto leader_idx, auto members, auto total, auto batch_map) {
  if ((leader_idx < int64_t{0}) || al_is_null(members)) {
    return batch_map;
  } else {
    return xa_air_opt_l_flush_members(
      members,
      al_put(al_if(al_is_null(batch_map), [&]() { return AlMap{}; }, [&]() { return batch_map; }), leader_idx, total)
    );
  }
}

/// Marks every follower instruction index of a coalesced allocation batch as 'member.
[[nodiscard]] AlVal xa_air_opt_l_flush_members(auto members, auto batch_map) {
  if (al_is_null(members)) {
    return batch_map;
  } else {
    return xa_air_opt_l_flush_members(
      al_tail(members),
      al_put(batch_map, al_head(members), al_sym("member"))
    );
  }
}

/// Scans a block linearly to partition barrier-free constant l.alloc runs whose total size fits in YOUNG_MAX.
[[nodiscard]] AlVal xa_air_opt_l_scan_coalesce(auto insts, auto i, auto n, auto leader_idx, auto members, auto total, auto batch_map) {
  if (i >= n) {
    return xa_air_opt_l_flush_batch(leader_idx, members, total, batch_map);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto sz = xa_air_opt_l_const_alloc_size(ins);
    if (sz > int64_t{0}) {
      if ((leader_idx >= int64_t{0}) && ((total + sz) <= xa_air_young_max())) {
        return xa_air_opt_l_scan_coalesce(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          leader_idx,
          al_cons(i, members),
          (total + sz),
          batch_map
        );
      } else {
        const auto bm1 = xa_air_opt_l_flush_batch(leader_idx, members, total, batch_map);
        return xa_air_opt_l_scan_coalesce(insts, al_fx_add(i, int64_t{1}), n, i, nullptr, sz, bm1);
      }
    } else if ((leader_idx >= int64_t{0}) && al_truthy(xa_air_opt_l_coalesce_barrier_p(ins))) {
      const auto bm1 = xa_air_opt_l_flush_batch(leader_idx, members, total, batch_map);
      return xa_air_opt_l_scan_coalesce(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        int64_t{-1},
        nullptr,
        int64_t{0},
        bm1
      );
    } else {
      return xa_air_opt_l_scan_coalesce(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        leader_idx,
        members,
        total,
        batch_map
      );
    }
  }
}

/// True when any l.alloc in insts[i..n) carries a prior alloc-batch-total or alloc-batch-member attribute.
[[nodiscard]] AlVal xa_air_opt_l_has_batch_attr_p(auto insts, auto i, auto n) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(insts, i);
    if (al_equal(al_str(xa_air_inst_op(ins)), "l.alloc") &&
      al_truthy([&]() -> AlVal {
        const auto at = xa_air_inst_attrs(ins);
        return al_and(
          al_is_pair(at),
          [&]() -> AlVal {
            return al_or(
              xa_air_v_has_attr_p(at, "alloc-batch-total"),
              [&]() -> AlVal {
                return xa_air_v_has_attr_p(at, "alloc-batch-member");
              }
            );
          }
        );
      }())) {
      return true;
    } else {
      return xa_air_opt_l_has_batch_attr_p(insts, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// Annotates coalesced allocation batches within a single basic block, stripping any stale batch attributes.
[[nodiscard]] AlVal xa_air_opt_l_coalesce_blk(auto blk) {
  const auto insts = xa_air_blk_insts(blk);
  const auto n = al_len(insts);
  const auto bm = [&]() -> AlVal {
    if (n < int64_t{2}) {
      return nullptr;
    } else {
      return xa_air_opt_l_scan_coalesce(
        insts,
        int64_t{0},
        n,
        int64_t{-1},
        nullptr,
        int64_t{0},
        nullptr
      );
    }
  }();
  if (al_is_null(bm) && (!(al_truthy(xa_air_opt_l_has_batch_attr_p(insts, int64_t{0}, n))))) {
    return al_cons(blk, nullptr);
  } else {
    const auto ninsts = xa_air_opt_l_mark_batch_insts(insts, int64_t{0}, n, bm, nullptr);
    return al_cons(xa_air_mk_blk(
      xa_air_blk_id(blk),
      xa_air_blk_name(blk),
      xa_air_blk_params(blk),
      ninsts,
      xa_air_blk_term(blk),
      xa_air_blk_attrs(blk)
    ), true);
  }
}

/// Runs allocation-coalescing batch annotation across every block in a block vector.
[[nodiscard]] AlVal xa_air_opt_l_coalesce_blks(auto blocks, auto b, auto nb, auto acc, auto changed) {
  if (b >= nb) {
    if (al_is_null(changed)) {
      return al_cons(blocks, nullptr);
    } else {
      return al_cons(xa_air_list_to_vec(al_reverse(acc)), true);
    }
  } else {
    const auto br = xa_air_opt_l_coalesce_blk(al_vec_ref(blocks, b));
    return xa_air_opt_l_coalesce_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      al_cons(al_head(br), acc),
      al_or(changed, [&]() -> AlVal { return al_tail(br); })
    );
  }
}

/// L-level Jump Threading, Unreachable Block Pruning & Effect-Safe DCE
/// Detects an empty, parameterless, non-entry/non-handler/non-loop-header jump-only block and returns its target 'blk-ref.
[[nodiscard]] AlVal xa_air_opt_l_passthru_target(auto blk) {
  const auto bparams = xa_air_blk_params(blk);
  const auto binsts = xa_air_blk_insts(blk);
  if ((xa_air_blk_id(blk) == int64_t{0}) ||
    al_is_pair(bparams) ||
    (!(al_len(binsts) == int64_t{0}))) {
    return nullptr;
  } else {
    const auto term = xa_air_blk_term(blk);
    const auto battrs = xa_air_blk_attrs(blk);
    const auto targs = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); });
    if ((!al_is_null(term)) &&
      al_truthy([&]() -> AlVal {
        const auto top = xa_air_term_op(term);
        return al_equal(al_if(al_is_str(top), [&]() { return top; }, [&]() { return al_str(top); }), "jump");
      }()) &&
      al_is_pair(targs) &&
      (!(al_truthy(xa_air_opt_tags_has_p(battrs, "handler")))) &&
      (!(al_truthy(xa_air_opt_tags_has_p(battrs, "loop-header"))))) {
      const auto tgt = al_head(targs);
      if (al_eq(xa_air_v_op_tag(tgt), al_sym("blk-ref")) &&
        (!(al_equal(xa_air_v_op_arg1(tgt), xa_air_blk_name(blk))))) {
        return tgt;
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Shares a whole-function use count lazily across the structurally eligible branch joins and identity forwarders.
[[nodiscard]] AlVal xa_air_opt_l_build_pt_cbr_maps(auto blocks, auto b, auto nb, auto uses_m, auto pt_m, auto cbr_m) {
  if (b >= nb) {
    return al_cons(pt_m, cbr_m);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto bname = xa_air_blk_name(blk);
    const auto pt = xa_air_opt_l_passthru_target(blk);
    const auto fwd = al_if(al_is_null(pt), [&]() { return xa_air_opt_l_fwd_id_cand(blk); }, [&]() { return nullptr; });
    const auto cand = al_if((al_is_null(pt) && al_is_null(fwd)), [&]() { return xa_air_opt_l_cbr_candidate(blk); }, [&]() { return nullptr; });
    const auto nu = al_if((((!al_is_null(fwd)) || (!al_is_null(cand))) && al_is_null(uses_m)), [&]() { return xa_air_opt_count_uses_blks(blocks, int64_t{0}, nb, AlMap{}); }, [&]() { return uses_m; });
    const auto npt = [&]() -> AlVal {
      if (!al_is_null(pt)) {
        return al_put(pt_m, bname, pt);
      } else if ((!al_is_null(fwd)) && al_truthy(xa_air_opt_l_cbr_single_uses_p(al_tail(fwd), nu))) {
        return al_put(pt_m, bname, al_head(fwd));
      } else {
        return pt_m;
      }
    }();
    const auto ncbr = al_if(((!al_is_null(cand)) && al_truthy(xa_air_opt_l_cbr_single_uses_p(al_tail(cand), nu))), [&]() { return al_put(cbr_m, bname, al_head(cand)); }, [&]() { return cbr_m; });
    return xa_air_opt_l_build_pt_cbr_maps(blocks, al_fx_add(b, int64_t{1}), nb, nu, npt, ncbr);
  }
}

/// First pass of xa-air-opt-l-pt-cbr-maps: the passthrough map plus the threading/forwarder candidates in block order.
/// Returns `(pt-m cands-rev want nw)`.
[[nodiscard]] AlVal xa_air_opt_l_pt_cbr_scan(auto blocks, auto b, auto nb, auto pt_m, auto cands, auto want, int64_t nw) {
  if (b >= nb) {
    return al_list(pt_m, cands, want, nw);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto bname = xa_air_blk_name(blk);
    const auto pt = xa_air_opt_l_passthru_target(blk);
    const auto fwd = al_if(al_is_null(pt), [&]() { return xa_air_opt_l_fwd_id_cand(blk); }, [&]() { return nullptr; });
    const auto cand = al_if((al_is_null(pt) && al_is_null(fwd)), [&]() { return xa_air_opt_l_cbr_candidate(blk); }, [&]() { return nullptr; });
    if (!al_is_null(pt)) {
      return xa_air_opt_l_pt_cbr_scan(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        al_put(pt_m, bname, pt),
        cands,
        want,
        nw
      );
    } else if (!al_is_null(fwd)) {
      const auto wr = xa_air_opt_l_cbr_want_names(al_tail(fwd), want, nw);
      return xa_air_opt_l_pt_cbr_scan(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        pt_m,
        al_cons(al_cons(bname, al_cons(al_sym("fwd-cand"), fwd)), cands),
        al_head(wr),
        al_tail(wr)
      );
    } else if (al_is_null(cand)) {
      return xa_air_opt_l_pt_cbr_scan(blocks, al_fx_add(b, int64_t{1}), nb, pt_m, cands, want, nw);
    } else {
      const auto wr = xa_air_opt_l_cbr_want_names(al_tail(cand), want, nw);
      return xa_air_opt_l_pt_cbr_scan(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        pt_m,
        al_cons(al_cons(bname, cand), cands),
        al_head(wr),
        al_tail(wr)
      );
    }
  }
}

/// Gives each not yet wanted name a fresh counter slot; returns `(want . nw)`.
[[nodiscard]] AlVal xa_air_opt_l_cbr_want_names(auto names, auto want, int64_t nw) {
  if (al_is_null(names)) {
    return al_cons(want, nw);
  } else if (al_has(want, al_head(names))) {
    return xa_air_opt_l_cbr_want_names(al_tail(names), want, nw);
  } else {
    return xa_air_opt_l_cbr_want_names(
      al_tail(names),
      al_put(want, al_head(names), nw),
      al_fx_add(nw, int64_t{1})
    );
  }
}

/// Counts the uses of wanted names into their slots of `cnt` in place, walking operands exactly like
/// xa-air-opt-count-uses-ops (edge arguments of `blk-ref` and `sw-arm` operands included).
// local
// !unique: cnt: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> xa_air_opt_l_cbr_count_ops(auto wl, auto want, std::vector<int64_t> cnt) {
  if (al_is_null(wl)) {
    return cnt;
  } else {
    const auto op = al_head(wl);
    const auto rem = al_tail(wl);
    if (!al_is_pair(op)) {
      return xa_air_opt_l_cbr_count_ops(rem, want, cnt);
    } else {
      const auto tag = al_head(op);
      if (al_eq(tag, al_sym("var"))) {
        const auto k = al_get(want, al_head(al_tail(op)));
        if (al_is_null(k)) {
          return xa_air_opt_l_cbr_count_ops(rem, want, cnt);
        } else {
          return xa_air_opt_l_cbr_count_ops(
            rem,
            want,
            al_vec_set(cnt, k, al_fx_add(al_vec_ref(cnt, k), int64_t{1}))
          );
        }
      } else if (al_eq(tag, al_sym("blk-ref"))) {
        const auto args = al_nth(int64_t{2}, op);
        return xa_air_opt_l_cbr_count_ops(
          al_if(al_is_null(rem), [&]() { return args; }, [&]() { return xa_rev_prepend(args, rem); }),
          want,
          cnt
        );
      } else if (al_eq(tag, al_sym("sw-arm"))) {
        const auto bref = al_nth(int64_t{2}, op);
        if (al_is_pair(bref) && al_eq(al_head(bref), al_sym("blk-ref"))) {
          const auto args = al_nth(int64_t{2}, bref);
          return xa_air_opt_l_cbr_count_ops(
            al_if(al_is_null(rem), [&]() { return args; }, [&]() { return xa_rev_prepend(args, rem); }),
            want,
            cnt
          );
        } else {
          return xa_air_opt_l_cbr_count_ops(rem, want, cnt);
        }
      } else {
        return xa_air_opt_l_cbr_count_ops(rem, want, cnt);
      }
    }
  }
}

/// Counts wanted-name uses over one block's instruction arguments.
// local
// !unique: cnt: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> xa_air_opt_l_cbr_count_insts(auto insts, int64_t i, int64_t n, auto want, std::vector<int64_t> cnt) {
  if (i >= n) {
    return cnt;
  } else {
    return xa_air_opt_l_cbr_count_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      want,
      xa_air_opt_l_cbr_count_ops(xa_air_inst_args(al_vec_ref(insts, i)), want, cnt)
    );
  }
}

/// Counts wanted-name uses over every block's instructions and terminator, like xa-air-opt-count-uses-blks.
// local
// !unique: cnt: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> xa_air_opt_l_cbr_count_blks(auto blocks, int64_t b, int64_t nb, auto want, std::vector<int64_t> cnt) {
  if (b >= nb) {
    return cnt;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto term = xa_air_blk_term(blk);
    return xa_air_opt_l_cbr_count_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      want,
      xa_air_opt_l_cbr_count_ops(
        al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); }),
        want,
        xa_air_opt_l_cbr_count_insts(insts, int64_t{0}, al_len(insts), want, cnt)
      )
    );
  }
}

/// True when every name of a candidate has exactly one use in the counter slots.
[[nodiscard]] AlVal xa_air_opt_l_cbr_single_slots_p(auto names, auto want, auto cnt) {
  return al_or(
    al_is_null(names),
    [&]() -> AlVal {
      return al_and(
        (al_vec_ref(cnt, al_get(want, al_head(names))) == int64_t{1}),
        [&]() -> AlVal {
          return xa_air_opt_l_cbr_single_slots_p(al_tail(names), want, cnt);
        }
      );
    }
  );
}

/// Records each candidate whose names are all single-use into `(pt-m . cbr-m)`.
[[nodiscard]] AlVal xa_air_opt_l_cbr_collect_ex(auto cands_rev, auto want, auto cnt, auto pt_m, auto cbr_m) {
  if (al_is_null(cands_rev)) {
    return al_cons(pt_m, cbr_m);
  } else {
    const auto c = al_head(cands_rev);
    if (al_eq(al_head(al_tail(c)), al_sym("fwd-cand"))) {
      const auto fc = al_tail(al_tail(c));
      return xa_air_opt_l_cbr_collect_ex(
        al_tail(cands_rev),
        want,
        cnt,
        al_if(al_truthy(xa_air_opt_l_cbr_single_slots_p(al_tail(fc), want, cnt)), [&]() { return al_put(pt_m, al_head(c), al_head(fc)); }, [&]() { return pt_m; }),
        cbr_m
      );
    } else {
      return xa_air_opt_l_cbr_collect_ex(
        al_tail(cands_rev),
        want,
        cnt,
        pt_m,
        al_if(al_truthy(xa_air_opt_l_cbr_single_slots_p(al_tail(al_tail(c)), want, cnt)), [&]() { return al_put(cbr_m, al_head(c), al_head(al_tail(c))); }, [&]() { return cbr_m; })
      );
    }
  }
}

/// Passthrough and boolean-select threading maps `(pt-m . cbr-m)`, equal to xa-air-opt-l-build-pt-cbr-maps' but counting
/// only the uses of the candidates' single-use names (in a dense counter vector) instead of every SSA name.
[[nodiscard]] AlVal xa_air_opt_l_pt_cbr_maps(auto blocks, int64_t nb) {
  const auto sc = xa_air_opt_l_pt_cbr_scan(blocks, int64_t{0}, nb, AlMap{}, nullptr, AlMap{}, int64_t{0});
  const auto cands = al_nth(int64_t{1}, sc);
  const auto nw = al_nth(int64_t{3}, sc);
  if (al_is_null(cands)) {
    return al_cons(al_nth(int64_t{0}, sc), AlMap{});
  } else if (nw > xa_air_opt_dense_cap()) {
    return xa_air_opt_l_build_pt_cbr_maps(blocks, int64_t{0}, nb, nullptr, AlMap{}, AlMap{});
  } else {
    const auto cnt = xa_air_opt_l_cbr_count_blks(
      blocks,
      int64_t{0},
      nb,
      al_nth(int64_t{2}, sc),
      al_i64_vec_make(al_if((nw == int64_t{0}), [&]() { return int64_t{1}; }, [&]() { return nw; }), int64_t{0})
    );
    return xa_air_opt_l_cbr_collect_ex(
      cands,
      al_nth(int64_t{2}, sc),
      cnt,
      al_nth(int64_t{0}, sc),
      AlMap{}
    );
  }
}

/// Scans a predecessor for selected booleans and local constants; resolves the truth of the given edge argument.
[[nodiscard]] AlVal xa_air_opt_l_scan_pred_selects(auto insts, auto i, auto n, auto def_m, auto sel_m, auto arg_op) {
  if (i >= n) {
    const auto kind = xa_air_opt_val_kind(arg_op, def_m);
    if (al_eq(kind, al_sym("k-nil"))) {
      return al_sym("nil-val");
    } else if (al_eq(kind, al_sym("k-non-nil"))) {
      return al_sym("non-nil-val");
    } else {
      return al_get(sel_m, xa_air_v_op_arg1(arg_op));
    }
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = xa_air_inst_op(ins);
    const auto opstr = al_if(al_is_str(op), [&]() { return op; }, [&]() { return al_str(op); });
    const auto dsts = xa_air_inst_dsts(ins);
    const auto args = xa_air_inst_args(ins);
    const auto d0 = al_if(al_is_pair(dsts), [&]() { return xa_air_v_dst_name(al_head(dsts)); }, [&]() { return nullptr; });
    if (!al_is_str(d0)) {
      return xa_air_opt_l_scan_pred_selects(insts, al_fx_add(i, int64_t{1}), n, def_m, sel_m, arg_op);
    } else if (al_equal(opstr, "h.const") && al_is_pair(args)) {
      const auto atag = xa_air_v_op_tag(al_nth(int64_t{0}, args));
      if (al_eq(atag, al_sym("imm-nil"))) {
        return xa_air_opt_l_scan_pred_selects(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          al_put(def_m, d0, al_list(al_sym("const-nil"))),
          sel_m,
          arg_op
        );
      } else if (al_eq(atag, al_sym("imm-t")) ||
        al_eq(atag, al_sym("imm-sym")) ||
        al_eq(atag, al_sym("imm-i")) ||
        al_eq(atag, al_sym("imm-f")) ||
        al_eq(atag, al_sym("imm-str")) ||
        al_eq(atag, al_sym("imm-data"))) {
        return xa_air_opt_l_scan_pred_selects(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          al_put(def_m, d0, al_list(al_sym("const-non-nil"))),
          sel_m,
          arg_op
        );
      } else {
        return xa_air_opt_l_scan_pred_selects(insts, al_fx_add(i, int64_t{1}), n, def_m, sel_m, arg_op);
      }
    } else if (al_equal(opstr, "l.tag")) {
      return xa_air_opt_l_scan_pred_selects(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        al_put(def_m, d0, al_list(al_sym("const-non-nil"))),
        sel_m,
        arg_op
      );
    } else if (al_equal(opstr, "l.select") &&
      al_is_pair(args) &&
      al_is_pair(al_tail(args)) &&
      al_is_pair(al_tail(al_tail(args)))) {
      const auto c_op = al_nth(int64_t{0}, args);
      const auto tk = xa_air_opt_val_kind(al_nth(int64_t{1}, args), def_m);
      const auto fk = xa_air_opt_val_kind(al_nth(int64_t{2}, args), def_m);
      const auto nsel = [&]() -> AlVal {
        if (al_eq(xa_air_v_op_tag(c_op), al_sym("var")) &&
          (!al_is_null(tk)) &&
          (!al_is_null(fk)) &&
          (!(al_eq(tk, fk)))) {
          return al_put(sel_m, d0, al_list(c_op, al_eq(tk, al_sym("k-non-nil"))));
        } else {
          return sel_m;
        }
      }();
      return xa_air_opt_l_scan_pred_selects(insts, al_fx_add(i, int64_t{1}), n, def_m, nsel, arg_op);
    } else {
      return xa_air_opt_l_scan_pred_selects(insts, al_fx_add(i, int64_t{1}), n, def_m, sel_m, arg_op);
    }
  }
}

/// Follows chains of parameterless and identity-forwarding passthrough-jump blocks (up to 32 hops, cycle-guarded).
[[nodiscard]] AlVal xa_air_opt_l_resolve_blkref(auto bref, auto pt_m, auto visited, auto steps) {
  if ((steps >= int64_t{32}) || (!(al_is_pair(bref) && al_eq(al_head(bref), al_sym("blk-ref"))))) {
    return bref;
  } else {
    const auto bname = al_nth(int64_t{1}, bref);
    const auto bargs = al_nth(int64_t{2}, bref);
    if (al_has(visited, bname)) {
      return bref;
    } else {
      const auto tgt = al_get(pt_m, bname);
      if (al_is_null(tgt)) {
        return bref;
      } else if (al_is_null(bargs) && al_is_pair(tgt) && al_eq(al_head(tgt), al_sym("blk-ref"))) {
        return xa_air_opt_l_resolve_blkref(
          tgt,
          pt_m,
          al_put(visited, bname, true),
          al_fx_add(steps, int64_t{1})
        );
      } else if (al_is_pair(bargs) &&
        al_is_pair(tgt) &&
        al_eq(al_head(tgt), al_sym("fwd-id")) &&
        (xa_list_len(bargs) == al_head(al_tail(tgt)))) {
        return xa_air_opt_l_resolve_blkref(
          al_list(al_sym("blk-ref"), al_tail(al_tail(tgt)), bargs),
          pt_m,
          al_put(visited, bname, true),
          al_fx_add(steps, int64_t{1})
        );
      } else {
        return bref;
      }
    }
  }
}

/// Threads passthrough targets inside a single 'blk-ref or 'sw-arm operand.
[[nodiscard]] AlVal xa_air_opt_l_thread_op(auto opnd, auto pt_m) {
  if (!al_is_pair(opnd)) {
    return al_cons(opnd, nullptr);
  } else {
    const auto tag = al_head(opnd);
    if (al_eq(tag, al_sym("blk-ref"))) {
      const auto res = xa_air_opt_l_resolve_blkref(opnd, pt_m, AlMap{}, int64_t{0});
      return al_cons(res, (!(al_eq(res, opnd))));
    } else if (al_eq(tag, al_sym("sw-arm"))) {
      const auto bref = al_nth(int64_t{2}, opnd);
      const auto res = xa_air_opt_l_resolve_blkref(bref, pt_m, AlMap{}, int64_t{0});
      if (al_eq(res, bref)) {
        return al_cons(opnd, nullptr);
      } else {
        return al_cons(al_list(al_sym("sw-arm"), al_nth(int64_t{1}, opnd), res), true);
      }
    } else {
      return al_cons(opnd, nullptr);
    }
  }
}

/// Threads passthrough targets across an operand list for terminators or h.case instructions.
[[nodiscard]] AlVal xa_air_opt_l_thread_ops(auto ops, auto pt_m, auto acc, auto chg) {
  if (al_is_null(ops)) {
    return al_cons(al_reverse(acc), chg);
  } else {
    const auto r = xa_air_opt_l_thread_op(al_head(ops), pt_m);
    return xa_air_opt_l_thread_ops(
      al_tail(ops),
      pt_m,
      al_cons(al_head(r), acc),
      al_or(chg, [&]() -> AlVal { return al_tail(r); })
    );
  }
}

/// Threads one `br` arm passing branch condition `cname` (known `truth-p` on this arm) into a `b1-direct` cbr block.
[[nodiscard]] AlVal xa_air_opt_l_thread_br_arm(auto bref, auto cname, auto truth_p, auto pt_m, auto cbr_m) {
  if (!(al_eq(xa_air_v_op_tag(bref), al_sym("blk-ref")))) {
    return al_cons(bref, nullptr);
  } else {
    const auto bname = xa_air_v_op_arg1(bref);
    const auto bargs = xa_air_v_op_arg2(bref);
    if (al_is_pair(bargs) &&
      al_is_null(al_tail(bargs)) &&
      al_eq(xa_air_v_op_tag(al_head(bargs)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_head(bargs)), cname)) {
      const auto cbr = al_get(cbr_m, bname);
      if ((!al_is_null(cbr)) && al_eq(al_nth(int64_t{0}, cbr), al_sym("b1-direct"))) {
        const auto raw = al_if(al_truthy(truth_p), [&]() { return al_nth(int64_t{1}, cbr); }, [&]() { return al_nth(int64_t{2}, cbr); });
        const auto res = al_if((al_len(pt_m) == int64_t{0}), [&]() { return raw; }, [&]() { return xa_air_opt_l_resolve_blkref(raw, pt_m, AlMap{}, int64_t{0}); });
        return al_cons(res, true);
      } else {
        return al_cons(bref, nullptr);
      }
    } else {
      return al_cons(bref, nullptr);
    }
  }
}

/// Rewrites a jump passing a b1 or boolean-selected val, or a br arm passing its own condition, into a cbr-m join block.
[[nodiscard]] AlVal xa_air_opt_l_thread_cbr_term(auto term, auto insts, auto pt_m, auto cbr_m) {
  if (al_is_null(term) || (al_len(cbr_m) == int64_t{0})) {
    return al_cons(term, nullptr);
  } else {
    const auto top = al_str(xa_air_term_op(term));
    const auto targs = xa_air_term_args(term);
    if (al_equal(top, "br") &&
      al_is_pair(targs) &&
      al_is_pair(al_tail(targs)) &&
      al_is_pair(al_tail(al_tail(targs))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, targs)), al_sym("var"))) {
      const auto cname = xa_air_v_op_arg1(al_nth(int64_t{0}, targs));
      const auto tr = xa_air_opt_l_thread_br_arm(al_nth(int64_t{1}, targs), cname, true, pt_m, cbr_m);
      const auto fr = xa_air_opt_l_thread_br_arm(al_nth(int64_t{2}, targs), cname, nullptr, pt_m, cbr_m);
      if (al_truthy(al_tail(tr)) || al_truthy(al_tail(fr))) {
        return al_cons(xa_air_mk_term(
          "br",
          al_list(al_nth(int64_t{0}, targs), al_head(tr), al_head(fr)),
          xa_air_term_src(term),
          xa_air_term_attrs(term)
        ), true);
      } else {
        return al_cons(term, nullptr);
      }
    } else if (!(al_equal(top, "jump") &&
      al_is_pair(targs) &&
      al_is_null(al_tail(targs)) &&
      al_eq(xa_air_v_op_tag(al_head(targs)), al_sym("blk-ref")))) {
      return al_cons(term, nullptr);
    } else {
      const auto bref0 = al_head(targs);
      const auto bref = al_if((al_len(pt_m) == int64_t{0}), [&]() { return bref0; }, [&]() { return xa_air_opt_l_resolve_blkref(bref0, pt_m, AlMap{}, int64_t{0}); });
      const auto bname = xa_air_v_op_arg1(bref);
      const auto bargs = xa_air_v_op_arg2(bref);
      const auto cbr = al_if((al_is_pair(bargs) && al_is_null(al_tail(bargs))), [&]() { return al_get(cbr_m, bname); }, [&]() { return nullptr; });
      if (al_is_null(cbr)) {
        return al_cons(term, nullptr);
      } else {
        const auto arg_op = al_head(bargs);
        const auto ckind = al_nth(int64_t{0}, cbr);
        const auto t_ref0 = al_nth(int64_t{1}, cbr);
        const auto f_ref0 = al_nth(int64_t{2}, cbr);
        const auto t_ref = al_if((al_len(pt_m) == int64_t{0}), [&]() { return t_ref0; }, [&]() { return xa_air_opt_l_resolve_blkref(t_ref0, pt_m, AlMap{}, int64_t{0}); });
        const auto f_ref = al_if((al_len(pt_m) == int64_t{0}), [&]() { return f_ref0; }, [&]() { return xa_air_opt_l_resolve_blkref(f_ref0, pt_m, AlMap{}, int64_t{0}); });
        if (!(al_eq(xa_air_v_op_tag(arg_op), al_sym("var")))) {
          return al_cons(term, nullptr);
        } else if (al_eq(ckind, al_sym("b1-direct"))) {
          return al_cons(xa_air_mk_term(
            "br",
            al_list(arg_op, t_ref, f_ref),
            xa_air_term_src(term),
            xa_air_term_attrs(term)
          ), true);
        } else {
          const auto si = xa_air_opt_l_scan_pred_selects(
            insts,
            int64_t{0},
            al_len(insts),
            AlMap{},
            AlMap{},
            arg_op
          );
          const auto want_non_nil_for_t = al_eq(ckind, al_sym("val-not-nil"));
          if (al_is_null(si)) {
            return al_cons(term, nullptr);
          } else if (al_eq(si, al_sym("nil-val")) || al_eq(si, al_sym("non-nil-val"))) {
            const auto target = al_if(al_eq(al_eq(si, al_sym("non-nil-val")), want_non_nil_for_t), [&]() { return t_ref; }, [&]() { return f_ref; });
            return al_cons(xa_air_mk_term("jump", al_list(target), xa_air_term_src(term), xa_air_term_attrs(term)), true);
          } else {
            const auto flag_op = al_nth(int64_t{0}, si);
            const auto flag_to_t = al_eq(al_nth(int64_t{1}, si), want_non_nil_for_t);
            return al_cons(xa_air_mk_term(
              "br",
              al_list(
                flag_op,
                al_if(al_truthy(flag_to_t), [&]() { return t_ref; }, [&]() { return f_ref; }),
                al_if(al_truthy(flag_to_t), [&]() { return f_ref; }, [&]() { return t_ref; })
              ),
              xa_air_term_src(term),
              xa_air_term_attrs(term)
            ), true);
          }
        }
      }
    }
  }
}

/// Applies conditional-branch threading first and falls back to passthrough threading on jump/br/switch terminators.
[[nodiscard]] AlVal xa_air_opt_l_thread_term(auto term, auto insts, auto pt_m, auto cbr_m) {
  if (al_is_null(term)) {
    return al_cons(nullptr, nullptr);
  } else {
    const auto cr = xa_air_opt_l_thread_cbr_term(term, insts, pt_m, cbr_m);
    const auto t1 = al_head(cr);
    const auto cchg = al_tail(cr);
    if (!al_is_null(cchg)) {
      return al_cons(xa_air_opt_collapse_same_br(t1), true);
    } else {
      const auto opstr = al_str(xa_air_term_op(t1));
      if ((al_len(pt_m) > int64_t{0}) &&
        (al_equal(opstr, "jump") || al_equal(opstr, "br") || al_equal(opstr, "switch"))) {
        const auto r = xa_air_opt_l_thread_ops(xa_air_term_args(t1), pt_m, nullptr, nullptr);
        if (al_is_null(al_tail(r))) {
          return al_cons(t1, nullptr);
        } else {
          const auto nt = xa_air_mk_term(
            xa_air_term_op(t1),
            al_head(r),
            xa_air_term_src(t1),
            xa_air_term_attrs(t1)
          );
          return al_cons(al_if(al_equal(opstr, "br"), [&]() { return xa_air_opt_collapse_same_br(nt); }, [&]() { return nt; }), true);
        }
      } else {
        return al_cons(t1, nullptr);
      }
    }
  }
}

/// Threads passthrough block references embedded inside h.case instructions within a block.
[[nodiscard]] AlVal xa_air_opt_l_thread_insts(auto insts, auto i, auto n, auto pt_m, auto acc, auto chg) {
  if ((i >= n) || (al_len(pt_m) == int64_t{0})) {
    if (al_is_null(chg) || (al_len(pt_m) == int64_t{0})) {
      return al_cons(insts, nullptr);
    } else {
      return al_cons(xa_air_list_to_vec(al_reverse(acc)), chg);
    }
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = xa_air_inst_op(ins);
    const auto ir = [&]() -> AlVal {
      if (al_equal(op, "h.case") || al_eq(op, al_sym("h.case"))) {
        const auto r = xa_air_opt_l_thread_ops(xa_air_inst_args(ins), pt_m, nullptr, nullptr);
        if (al_is_null(al_tail(r))) {
          return al_cons(ins, nullptr);
        } else {
          return al_cons(xa_air_mk_inst(
            xa_air_inst_dsts(ins),
            op,
            al_head(r),
            xa_air_inst_facts(ins),
            xa_air_inst_src(ins),
            xa_air_inst_attrs(ins)
          ), true);
        }
      } else {
        return al_cons(ins, nullptr);
      }
    }();
    return xa_air_opt_l_thread_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      pt_m,
      al_cons(al_head(ir), acc),
      al_or(chg, [&]() -> AlVal { return al_tail(ir); })
    );
  }
}

/// Applies instruction (optional h.case scan) and terminator jump threading across every block in a function.
[[nodiscard]] AlVal xa_air_opt_l_thread_blks_opt(auto blocks, auto b, auto nb, auto pt_m, auto cbr_m, auto scan_insts_p, auto acc, auto chg) {
  if (b >= nb) {
    return al_cons(xa_air_list_to_vec(al_reverse(acc)), chg);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto ir = al_if(al_truthy(scan_insts_p), [&]() { return xa_air_opt_l_thread_insts(insts, int64_t{0}, al_len(insts), pt_m, nullptr, nullptr); }, [&]() { return al_cons(insts, nullptr); });
    const auto tr = xa_air_opt_l_thread_term(xa_air_blk_term(blk), insts, pt_m, cbr_m);
    const auto bchg = al_or(al_tail(ir), [&]() -> AlVal { return al_tail(tr); });
    const auto nblk = [&]() -> AlVal {
      if (al_is_null(bchg)) {
        return blk;
      } else {
        return xa_air_mk_blk(
          xa_air_blk_id(blk),
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          al_head(ir),
          al_head(tr),
          xa_air_blk_attrs(blk)
        );
      }
    }();
    return xa_air_opt_l_thread_blks_opt(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      pt_m,
      cbr_m,
      scan_insts_p,
      al_cons(nblk, acc),
      al_or(chg, [&]() -> AlVal { return bchg; })
    );
  }
}

/// Orchestrates AIR-L passthrough and boolean-select conditional jump threading, optionally skipping h.case scans.
[[nodiscard]] AlVal xa_air_opt_l_jump_thread_core_opt(auto blocks, auto scan_insts_p) {
  const auto nb = al_len(blocks);
  const auto maps = xa_air_opt_l_pt_cbr_maps(blocks, nb);
  const auto pt_m = al_head(maps);
  const auto cbr_m = al_tail(maps);
  if ((al_len(pt_m) == int64_t{0}) && (al_len(cbr_m) == int64_t{0})) {
    return al_cons(blocks, nullptr);
  } else {
    return xa_air_opt_l_thread_blks_opt(
      blocks,
      int64_t{0},
      nb,
      pt_m,
      cbr_m,
      scan_insts_p,
      nullptr,
      nullptr
    );
  }
}

/// Orchestrates AIR-L passthrough and boolean-select conditional jump threading over a block vector.
[[nodiscard]] AlVal xa_air_opt_l_jump_thread_core(auto blocks) {
  return xa_air_opt_l_jump_thread_core_opt(blocks, true);
}

/// Combined AIR-L CFG cleanup pass: jump threading -> unreachable block pruning -> `!map` reverse-RPO DCE (reusing RPO & `blkidx`,
/// falling back to use-count DCE whenever handler blocks or `h.case` instructions exist).
[[nodiscard]] AlVal xa_air_opt_l_cfg_dce(auto fn) {
  const auto blocks0 = xa_air_fn_blocks(fn);
  const auto blkidx0 = xa_air_fn_blkidx(fn);
  const auto tr = xa_air_opt_l_jump_thread_core(blocks0);
  const auto pr = xa_air_opt_prune_unreachable_with_rpo(al_head(tr), blkidx0, nullptr);
  const auto pblks = al_nth(int64_t{0}, pr);
  const auto exc = al_or(
    xa_air_opt_has_handler_p(pblks, int64_t{0}, al_len(pblks)),
    [&]() -> AlVal {
      return xa_air_opt_rpo_has_hcase_p(al_nth(int64_t{3}, pr), pblks);
    }
  );
  const auto dr = xa_air_opt_dce_after_prune(pr, exc);
  if (al_truthy(al_tail(tr)) || al_truthy(al_nth(int64_t{2}, pr)) || al_truthy(al_tail(dr))) {
    return xa_air_opt_rebuild_fn_bi(fn, al_head(dr), al_nth(int64_t{1}, pr));
  } else {
    return fn;
  }
}

/// Zero-live-range boolean constant folding for dominated `sandbox != 2` and `wp > 0` guards in AIR-L.
/// Every folded predicate becomes a compile-time b1 constant without extending any SSA live range (MIR Rule R1).
/// True for FFI runtime calls that enforce the Tier-1 `sandbox == 2` trap on entry and never mutate TC[sandbox].
[[nodiscard]] AlVal xa_air_opt_l_sbpos_rt_gated_p(auto rtn) {
  return (al_equal(rtn, "rt_ffi_find_json_special") ||
    al_equal(rtn, "rt_ffi_skip_json_ws") ||
    al_equal(rtn, "rt_ffi_span_eq") ||
    al_equal(rtn, "rt_ffi_memeq") ||
    al_equal(rtn, "rt_ffi_copy_at") ||
    al_equal(rtn, "rt_ffi_memcpy") ||
    al_equal(rtn, "rt_ffi_memset") ||
    al_equal(rtn, "rt_ffi_read_u8") ||
    al_equal(rtn, "rt_ffi_write_u8") ||
    al_equal(rtn, "rt_ffi_read_i64") ||
    al_equal(rtn, "rt_ffi_read_i64_fx") ||
    al_equal(rtn, "rt_ffi_write_i64") ||
    al_equal(rtn, "rt_ffi_read_i32") ||
    al_equal(rtn, "rt_ffi_read_u32") ||
    al_equal(rtn, "rt_ffi_write_i32") ||
    al_equal(rtn, "rt_ffi_read_u32_be") ||
    al_equal(rtn, "rt_ffi_write_u32_be") ||
    al_equal(rtn, "rt_ffi_read_u64_be") ||
    al_equal(rtn, "rt_ffi_write_u64_be") ||
    al_equal(rtn, "rt_ffi_read_f64") ||
    al_equal(rtn, "rt_ffi_write_f64") ||
    al_equal(rtn, "rt_ffi_read_f32") ||
    al_equal(rtn, "rt_ffi_write_f32") ||
    al_equal(rtn, "rt_ffi_f64_dot_ptr_u") ||
    al_equal(rtn, "rt_ffi_parse_f64_to") ||
    al_equal(rtn, "rt_ffi_scan_copy_json_str") ||
    al_equal(rtn, "rt_ffi_parse_i64_to") ||
    al_equal(rtn, "rt_ffi_read_leb128_to") ||
    al_equal(rtn, "rt_ffi_read_zigzag_to") ||
    al_equal(rtn, "rt_ffi_read_zigzag_array") ||
    al_equal(rtn, "rt_ffi_write_leb128") ||
    al_equal(rtn, "rt_ffi_write_zigzag") ||
    al_equal(rtn, "rt_ffi_write_zigzag_from") ||
    al_equal(rtn, "rt_ffi_write_zigzag_array") ||
    al_equal(rtn, "rt_ffi_write_bytes") ||
    al_equal(rtn, "rt_ffi_write_i64_dec"));
}

/// True for verified call.rt targets that cannot mutate TC[sandbox] (Tier-1 FFI, read-only scan/string, pure numeric).
[[nodiscard]] AlVal xa_air_opt_l_sbpos_rt_pure_p(auto rtn) {
  return al_or(
    xa_air_opt_l_sbpos_rt_gated_p(rtn),
    [&]() -> AlVal {
      return (al_equal(rtn, "rt_b_bytes_find_json_special") ||
        al_equal(rtn, "rt_b_bytes_skip_json_ws") ||
        al_equal(rtn, "rt_b_bytes_find_byte") ||
        al_equal(rtn, "rt_b_bytes_find_byte_in") ||
        al_equal(rtn, "rt_b_bytes_find_html_special") ||
        al_equal(rtn, "rt_b_bytes_u32_at") ||
        al_equal(rtn, "rt_b_string_eq_at") ||
        al_equal(rtn, "rt_b_char_code_at") ||
        al_equal(rtn, "rt_add2") ||
        al_equal(rtn, "rt_sub2") ||
        al_equal(rtn, "rt_mul2") ||
        al_equal(rtn, "rt_add2_fold") ||
        al_equal(rtn, "rt_sub2_fold") ||
        al_equal(rtn, "rt_mul2_fold") ||
        al_equal(rtn, "rt_b_lt") ||
        al_equal(rtn, "rt_b_le") ||
        al_equal(rtn, "rt_b_gt") ||
        al_equal(rtn, "rt_b_ge") ||
        al_equal(rtn, "rt_b_eq") ||
        al_equal(rtn, "rt_f64_unbox"));
    }
  );
}

/// Allowlist of non-call AIR-L/AIR-H instructions that cannot mutate TC[sandbox] (all stores/calls clear by default).
[[nodiscard]] AlVal xa_air_opt_l_sbpos_safe_op_p(auto op) {
  if (al_len(op) < int64_t{3}) {
    return nullptr;
  } else {
    const auto c0 = al_at_c<0>(op);
    const auto c2 = al_at_c<2>(op);
    if (c0 == int64_t{104}) {
      return (al_equal(op, "h.const") ||
        al_equal(op, "h.refine") ||
        al_equal(op, "h.check") ||
        al_equal(op, "h.is") ||
        al_equal(op, "h.copy"));
    } else if (!(c0 == int64_t{108})) {
      return nullptr;
    } else if (c2 == int64_t{97}) {
      return (al_equal(op, "l.add") || al_equal(op, "l.add.ovf") || al_equal(op, "l.and"));
    } else if (c2 == int64_t{98}) {
      return (al_equal(op, "l.bits.f64") || al_equal(op, "l.bitcast") || al_equal(op, "l.bswap"));
    } else if (c2 == int64_t{99}) {
      return (al_equal(op, "l.copy") ||
        al_equal(op, "l.clz") ||
        al_equal(op, "l.ctz") ||
        al_equal(op, "l.cvt.f64.f32") ||
        al_equal(op, "l.cvt.f32.f64") ||
        al_equal(op, "l.cvt.f64.i64") ||
        al_equal(op, "l.cvt.i64.f64"));
    } else if (c2 == int64_t{101}) {
      return al_equal(op, "l.eq");
    } else if (c2 == int64_t{102}) {
      return (al_equal(op, "l.fix.word") ||
        al_equal(op, "l.fadd") ||
        al_equal(op, "l.fsub") ||
        al_equal(op, "l.fmul") ||
        al_equal(op, "l.fdiv") ||
        al_equal(op, "l.feq") ||
        al_equal(op, "l.flt") ||
        al_equal(op, "l.fle") ||
        al_equal(op, "l.fgt") ||
        al_equal(op, "l.fge") ||
        al_equal(op, "l.fne") ||
        al_equal(op, "l.f64.to.i64") ||
        al_equal(op, "l.f64.bits") ||
        al_equal(op, "l.fmin") ||
        al_equal(op, "l.fmax") ||
        al_equal(op, "l.fcmp") ||
        al_equal(op, "l.fsqrt") ||
        al_equal(op, "l.ffloor") ||
        al_equal(op, "l.fceil") ||
        al_equal(op, "l.ftrunc") ||
        al_equal(op, "l.fma") ||
        al_equal(op, "l.fmsub"));
    } else if (c2 == int64_t{103}) {
      return (al_equal(op, "l.gt") || al_equal(op, "l.ge"));
    } else if (c2 == int64_t{105}) {
      return (al_equal(op, "l.i64.to.ptr") || al_equal(op, "l.i64.to.f64"));
    } else if (c2 == int64_t{108}) {
      return (al_equal(op, "l.load") ||
        al_equal(op, "l.loadx") ||
        al_equal(op, "l.load.imm") ||
        al_equal(op, "l.lt") ||
        al_equal(op, "l.le"));
    } else if (c2 == int64_t{109}) {
      return (al_equal(op, "l.mul") || al_equal(op, "l.mul.ovf") || al_equal(op, "l.memcpy"));
    } else if (c2 == int64_t{110}) {
      return (al_equal(op, "l.ne") ||
        al_equal(op, "l.neg") ||
        al_equal(op, "l.not") ||
        al_equal(op, "l.nop"));
    } else if (c2 == int64_t{111}) {
      return al_equal(op, "l.or");
    } else if (c2 == int64_t{112}) {
      return (al_equal(op, "l.ptr.to.i64") || al_equal(op, "l.popcnt"));
    } else if (c2 == int64_t{115}) {
      return (al_equal(op, "l.sub") ||
        al_equal(op, "l.sub.ovf") ||
        al_equal(op, "l.shl") ||
        al_equal(op, "l.shr") ||
        al_equal(op, "l.sar") ||
        al_equal(op, "l.select") ||
        al_equal(op, "l.sext") ||
        al_equal(op, "l.store") ||
        al_equal(op, "l.storex"));
    } else if (c2 == int64_t{116}) {
      return (al_equal(op, "l.tag") || al_equal(op, "l.tc.load") || al_equal(op, "l.trunc"));
    } else if (c2 == int64_t{117}) {
      return (al_equal(op, "l.untag") ||
        al_equal(op, "l.ult") ||
        al_equal(op, "l.ule") ||
        al_equal(op, "l.ugt") ||
        al_equal(op, "l.uge"));
    } else if (c2 == int64_t{118}) {
      return al_equal(op, "l.val.bits");
    } else if (c2 == int64_t{120}) {
      return al_equal(op, "l.xor");
    } else if (c2 == int64_t{122}) {
      return al_equal(op, "l.zext");
    } else {
      return nullptr;
    }
  }
}

/// True when an instruction is a canonical unindexed `(l.tc.load (type i64) (sym sandbox))` with no special attrs.
[[nodiscard]] AlVal xa_air_opt_l_sbpos_tc_sb_p(auto op, auto args, auto attrs) {
  return (al_equal(op, "l.tc.load") &&
    al_is_null(attrs) &&
    al_is_pair(args) &&
    al_is_pair(al_tail(args)) &&
    al_is_null(al_tail(al_tail(args))) &&
    al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")) &&
    al_equal(al_str(xa_air_v_op_arg1(al_head(args))), "i64") &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("imm-sym")) &&
    al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, args))), "sandbox"));
}

/// Returns the SSA var name when `args` holds one `'var` and one `(imm-i want)` in either order, else nil.
[[nodiscard]] AlVal xa_air_opt_l_sbpos_var_imm(auto args, auto want) {
  if (al_is_pair(args) && al_is_pair(al_tail(args)) && al_is_null(al_tail(al_tail(args)))) {
    const auto a = al_head(args);
    const auto b = al_nth(int64_t{1}, args);
    if (al_eq(xa_air_v_op_tag(a), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(b), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(b), want)) {
      return xa_air_v_op_arg1(a);
    } else if (al_eq(xa_air_v_op_tag(b), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(a), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(a), want)) {
      return xa_air_v_op_arg1(b);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Returns the SSA var name `v` for `(l.gt v (i 0))` or `(l.lt (i 0) v)`, else nil.
[[nodiscard]] AlVal xa_air_opt_l_sbpos_gt0_var(auto op, auto args) {
  if (al_is_pair(args) && al_is_pair(al_tail(args)) && al_is_null(al_tail(al_tail(args)))) {
    const auto a = al_head(args);
    const auto b = al_nth(int64_t{1}, args);
    if (al_equal(op, "l.gt") &&
      al_eq(xa_air_v_op_tag(a), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(b), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(b), int64_t{0})) {
      return xa_air_v_op_arg1(a);
    } else if (al_equal(op, "l.lt") &&
      al_eq(xa_air_v_op_tag(a), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(a), int64_t{0}) &&
      al_eq(xa_air_v_op_tag(b), al_sym("var"))) {
      return xa_air_v_op_arg1(b);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Extracts an SSA var name from `(nth k args)` when the operand is `'var`, else nil. Used to record proven
/// non-null pointer slots on return from verified FFI runtime calls.
[[nodiscard]] AlVal xa_air_opt_l_sbpos_nth_var_name(auto args, auto k) {
  const auto n = xa_list_len(args);
  if (k < n) {
    const auto a = al_nth(k, args);
    if ((!al_is_null(a)) && al_eq(xa_air_v_op_tag(a), al_sym("var"))) {
      return xa_air_v_op_arg1(a);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Puts `v` into `m` when `v` is non-nil; returns `m` unchanged otherwise.
[[nodiscard]] AlVal xa_air_opt_l_sbpos_maybe_put(auto m, auto v) {
  if (al_is_null(v)) {
    return m;
  } else {
    return al_put(m, v, true);
  }
}

/// Records proven (val.bits p) > 0 on canonical user-space platforms (< 2^63); never populate with weaker !=0 facts pointer arguments guaranteed on normal return from verified FFI runtime calls.
[[nodiscard]] AlVal xa_air_opt_l_sbpos_rt_nz_args(auto rtn, auto args, [[maybe_unused]] auto zero_m, auto nz_m) {
  const auto a1 = al_if(al_is_pair(al_tail(args)), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return nullptr; });
  const auto p1 = al_if(((!al_is_null(a1)) && al_eq(xa_air_v_op_tag(a1), al_sym("var"))), [&]() { return xa_air_v_op_arg1(a1); }, [&]() { return nullptr; });
  if (al_is_null(p1)) {
    return nz_m;
  } else if (al_equal(rtn, "rt_ffi_find_json_special") ||
    al_equal(rtn, "rt_ffi_skip_json_ws") ||
    al_equal(rtn, "rt_ffi_span_eq") ||
    al_equal(rtn, "rt_ffi_memset")) {
    return al_put(nz_m, p1, true);
  } else if (al_equal(rtn, "rt_ffi_memcpy")) {
    const auto m1 = al_put(nz_m, p1, true);
    const auto a2 = al_if(al_is_pair(al_tail(al_tail(args))), [&]() { return al_nth(int64_t{2}, args); }, [&]() { return nullptr; });
    if ((!al_is_null(a2)) && al_eq(xa_air_v_op_tag(a2), al_sym("var"))) {
      return al_put(m1, xa_air_v_op_arg1(a2), true);
    } else {
      return m1;
    }
  } else if (al_equal(rtn, "rt_ffi_copy_at") ||
    al_equal(rtn, "rt_ffi_memeq") ||
    al_equal(rtn, "rt_ffi_write_zigzag_from") ||
    al_equal(rtn, "rt_ffi_write_zigzag_array")) {
    const auto m1 = al_put(nz_m, p1, true);
    const auto a3 = al_if((al_is_pair(al_tail(al_tail(args))) && al_is_pair(al_tail(al_tail(al_tail(args))))), [&]() { return al_nth(int64_t{3}, args); }, [&]() { return nullptr; });
    if ((!al_is_null(a3)) && al_eq(xa_air_v_op_tag(a3), al_sym("var"))) {
      return al_put(m1, xa_air_v_op_arg1(a3), true);
    } else {
      return m1;
    }
  } else if (al_equal(rtn, "rt_ffi_scan_copy_json_str") ||
    al_equal(rtn, "rt_ffi_parse_i64_to") ||
    al_equal(rtn, "rt_ffi_parse_f64_to") ||
    al_equal(rtn, "rt_ffi_read_leb128_to") ||
    al_equal(rtn, "rt_ffi_read_zigzag_to") ||
    al_equal(rtn, "rt_ffi_read_zigzag_array")) {
    const auto m1 = al_put(nz_m, p1, true);
    return xa_air_opt_l_sbpos_maybe_put(m1, xa_air_opt_l_sbpos_nth_var_name(args, int64_t{4}));
  } else if (al_equal(rtn, "rt_ffi_read_u8") ||
    al_equal(rtn, "rt_ffi_write_u8") ||
    al_equal(rtn, "rt_ffi_read_i64") ||
    al_equal(rtn, "rt_ffi_read_i64_fx") ||
    al_equal(rtn, "rt_ffi_write_i64") ||
    al_equal(rtn, "rt_ffi_read_i32") ||
    al_equal(rtn, "rt_ffi_read_u32") ||
    al_equal(rtn, "rt_ffi_write_i32") ||
    al_equal(rtn, "rt_ffi_read_u32_be") ||
    al_equal(rtn, "rt_ffi_write_u32_be") ||
    al_equal(rtn, "rt_ffi_read_u64_be") ||
    al_equal(rtn, "rt_ffi_write_u64_be") ||
    al_equal(rtn, "rt_ffi_read_f64") ||
    al_equal(rtn, "rt_ffi_write_f64") ||
    al_equal(rtn, "rt_ffi_read_f32") ||
    al_equal(rtn, "rt_ffi_write_f32") ||
    al_equal(rtn, "rt_ffi_write_leb128") ||
    al_equal(rtn, "rt_ffi_write_zigzag") ||
    al_equal(rtn, "rt_ffi_write_bytes") ||
    al_equal(rtn, "rt_ffi_write_i64_dec") ||
    al_equal(rtn, "rt_ffi_ptr_add")) {
    return al_put(nz_m, p1, true);
  } else {
    return nz_m;
  }
}

/// True when a `call.rt` target is verified to return a tagged fixnum on every normal-return path.
[[nodiscard]] AlVal xa_air_opt_l_sbpos_rt_fix_ret_p(auto rtn) {
  return (al_equal(rtn, "rt_ffi_read_u8") ||
    al_equal(rtn, "rt_ffi_read_i64_fx") ||
    al_equal(rtn, "rt_ffi_read_i32") ||
    al_equal(rtn, "rt_ffi_read_u32") ||
    al_equal(rtn, "rt_ffi_read_u32_be") ||
    al_equal(rtn, "rt_ffi_scan_copy_json_str") ||
    al_equal(rtn, "rt_ffi_parse_i64_to") ||
    al_equal(rtn, "rt_ffi_parse_f64_to") ||
    al_equal(rtn, "rt_ffi_read_leb128_to") ||
    al_equal(rtn, "rt_ffi_read_zigzag_to") ||
    al_equal(rtn, "rt_ffi_read_zigzag_array") ||
    al_equal(rtn, "rt_ffi_write_leb128") ||
    al_equal(rtn, "rt_ffi_write_zigzag") ||
    al_equal(rtn, "rt_ffi_write_zigzag_from") ||
    al_equal(rtn, "rt_ffi_write_zigzag_array") ||
    al_equal(rtn, "rt_ffi_write_bytes") ||
    al_equal(rtn, "rt_ffi_write_i64_dec") ||
    al_equal(rtn, "rt_ffi_find_json_special") ||
    al_equal(rtn, "rt_ffi_skip_json_ws"));
}

/// True when operand `opnd` is a proven fixnum SSA variable under `fix-v` (raw `'imm-i` immediates are never
/// treated as tagged `val` fixnums, preventing any unboxed-immediate confusion on `l.select` or block edges).
[[nodiscard]] AlVal xa_air_opt_l_sbpos_op_is_fix_p(auto opnd, [[maybe_unused]] auto ptype, auto fix_v) {
  return (al_eq(xa_air_v_op_tag(opnd), al_sym("var")) && al_has(fix_v, xa_air_v_op_arg1(opnd)));
}

/// True for instruction forms that introduce a fresh provably-fix-tagged value: `l.fix.word`, any
/// instruction whose refinement facts already carry the "fix" bit, fixnum `h.const` / copy / refine / select,
/// or single-dst `call.rt` to a runtime routine proven to always return a tagged fixnum on normal return.
[[nodiscard]] AlVal xa_air_opt_l_sbpos_def_adds_fix_p(auto op, auto ins, auto fix_v) {
  if (al_equal(op, "l.fix.word")) {
    return true;
  } else if (al_truthy(xa_air_v_has_fact_p(xa_air_inst_facts(ins), "fix"))) {
    return true;
  } else if (al_equal(op, "h.const")) {
    const auto dsts = xa_air_inst_dsts(ins);
    const auto args = xa_air_inst_args(ins);
    return al_and(
      al_is_pair(dsts),
      [&]() -> AlVal {
        return al_and(
          al_is_null(al_tail(dsts)),
          [&]() -> AlVal {
            return al_and(
              al_is_pair(args),
              [&]() -> AlVal {
                return al_and(
                  al_is_null(al_tail(args)),
                  [&]() -> AlVal {
                    return al_and(
                      al_equal(al_str(xa_air_v_param_type(al_head(dsts))), "val"),
                      [&]() -> AlVal {
                        return al_and(
                          al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-i")),
                          [&]() -> AlVal {
                            return xa_air_l_fixnum_fits(xa_air_v_op_arg1(al_head(args)));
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
  } else if (al_equal(op, "h.refine") || al_equal(op, "h.copy") || al_equal(op, "l.copy")) {
    const auto args = xa_air_inst_args(ins);
    return (al_is_pair(args) &&
      al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var")) &&
      al_has(fix_v, xa_air_v_op_arg1(al_head(args))));
  } else if (al_equal(op, "l.select")) {
    const auto dsts = xa_air_inst_dsts(ins);
    const auto args = xa_air_inst_args(ins);
    return al_and(
      al_is_pair(dsts),
      [&]() -> AlVal {
        return al_and(
          al_is_null(al_tail(dsts)),
          [&]() -> AlVal {
            return al_and(
              al_is_pair(args),
              [&]() -> AlVal {
                return al_and(
                  al_is_pair(al_tail(args)),
                  [&]() -> AlVal {
                    return al_and(
                      al_is_pair(al_tail(al_tail(args))),
                      [&]() -> AlVal {
                        return [&]() -> AlVal {
                          const auto dty = xa_air_v_param_type(al_head(dsts));
                          return al_and(
                            al_equal(al_str(dty), "val"),
                            [&]() -> AlVal {
                              return al_and(
                                xa_air_opt_l_sbpos_op_is_fix_p(al_nth(int64_t{1}, args), dty, fix_v),
                                [&]() -> AlVal {
                                  return xa_air_opt_l_sbpos_op_is_fix_p(al_nth(int64_t{2}, args), dty, fix_v);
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
        );
      }
    );
  } else if (al_equal(op, "call.rt")) {
    const auto args = xa_air_inst_args(ins);
    const auto a0 = al_if(al_is_pair(args), [&]() { return al_head(args); }, [&]() { return nullptr; });
    return al_and(
      (!al_is_null(a0)),
      [&]() -> AlVal {
        return al_and(
          al_eq(xa_air_v_op_tag(a0), al_sym("imm-sym")),
          [&]() -> AlVal {
            return xa_air_opt_l_sbpos_rt_fix_ret_p(al_str(xa_air_v_op_arg1(a0)));
          }
        );
      }
    );
  } else {
    return nullptr;
  }
}

/// Seeds the entry fix-v set from function parameters (block 0's params) that carry the "fix" refinement fact,
/// so closed-world guard-elided `i64`/fixnum params participate in the `(l.gt (l.val.bits p) 0)` fold.
[[nodiscard]] AlVal xa_air_opt_l_sbpos_init_fix_v_params(auto params, auto acc) {
  if (al_is_null(params)) {
    return acc;
  } else {
    const auto p = al_head(params);
    return xa_air_opt_l_sbpos_init_fix_v_params(
      al_tail(params),
      al_if(al_truthy(xa_air_v_has_fact_p(xa_air_v_param_facts(p), "fix")), [&]() { return al_put(acc, xa_air_v_param_name(p), true); }, [&]() { return acc; })
    );
  }
}

/// Unified in-place `!map` prescan over reachable blocks in RPO order, tracking `has-cand` and `has-sb` (`l.tc.load sandbox`).
// local
// !unique: zero_m: !map, vb_m: !map, a7_m: !map, fix_m: !map, nfix_m: !map, gt0_m: !map
[[nodiscard]] AlVal xa_air_opt_l_sbpos_prescan_u(auto rpo, std::vector<AlVal> blocks, auto insts, int64_t i, int64_t ni, auto has_cand, auto has_sb, AlMap zero_m, AlMap vb_m, AlMap a7_m, AlMap fix_m, AlMap nfix_m, AlMap gt0_m) {
  if (i < ni) {
    const auto ins = al_vec_ref(insts, i);
    const auto op0 = xa_air_inst_op(ins);
    const auto op = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
    const auto c0 = al_if((al_len(op) > int64_t{2}), [&]() { return al_at_c<0>(op); }, [&]() { return int64_t{0}; });
    const auto c2 = al_if((al_len(op) > int64_t{2}), [&]() { return al_at_c<2>(op); }, [&]() { return int64_t{0}; });
    if (!(((c0 == int64_t{104}) && (c2 == int64_t{99})) ||
      ((c0 == int64_t{108}) &&
        ((c2 == int64_t{118}) ||
          (c2 == int64_t{97}) ||
          (c2 == int64_t{101}) ||
          (c2 == int64_t{110}) ||
          (c2 == int64_t{103}) ||
          (c2 == int64_t{108}) ||
          (c2 == int64_t{116}))))) {
      return xa_air_opt_l_sbpos_prescan_u(
        rpo,
        blocks,
        insts,
        al_fx_add(i, int64_t{1}),
        ni,
        has_cand,
        has_sb,
        zero_m,
        vb_m,
        a7_m,
        fix_m,
        nfix_m,
        gt0_m
      );
    } else {
      const auto dsts = xa_air_inst_dsts(ins);
      const auto d0 = al_if((al_is_pair(dsts) && al_is_null(al_tail(dsts))), [&]() { return xa_air_v_dst_name(al_head(dsts)); }, [&]() { return nullptr; });
      const auto args = xa_air_inst_args(ins);
      const auto z_hit = ((!al_is_null(d0)) &&
        (c0 == int64_t{104}) &&
        al_equal(op, "h.const") &&
        al_is_pair(args) &&
        al_is_null(al_tail(args)) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-i")) &&
        al_equal(xa_air_v_op_arg1(al_head(args)), int64_t{0}));
      const auto vb_hit = ((!al_is_null(d0)) &&
        (c2 == int64_t{118}) &&
        al_equal(op, "l.val.bits") &&
        al_is_pair(args) &&
        al_is_null(al_tail(args)) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var")));
      const AlMap vb1 = al_if(al_truthy(vb_hit), [&]() { return al_put(vb_m, d0, xa_air_v_op_arg1(al_head(args))); }, [&]() { return vb_m; }); // !unique
      const auto a7v = al_if(((!al_is_null(d0)) && (c2 == int64_t{97}) && al_equal(op, "l.and")), [&]() { return xa_air_opt_l_sbpos_var_imm(args, int64_t{7}); }, [&]() { return nullptr; });
      const AlMap a71 = al_if(((!al_is_null(a7v)) && al_has(vb1, a7v)), [&]() { return al_put(a7_m, d0, al_get(vb1, a7v)); }, [&]() { return a7_m; }); // !unique
      const auto eq0v = al_if(((!al_is_null(d0)) && (c2 == int64_t{101}) && al_equal(op, "l.eq")), [&]() { return xa_air_opt_l_sbpos_var_imm(args, int64_t{0}); }, [&]() { return nullptr; });
      const auto fix_val = al_if((!al_is_null(eq0v)), [&]() { return al_get(a71, eq0v); }, [&]() { return nullptr; });
      const auto fix_hit = (!al_is_null(fix_val));
      const auto ne0v = al_if(((!al_is_null(d0)) && (c2 == int64_t{110}) && al_equal(op, "l.ne")), [&]() { return xa_air_opt_l_sbpos_var_imm(args, int64_t{0}); }, [&]() { return nullptr; });
      const auto nfix_val = al_if((!al_is_null(ne0v)), [&]() { return al_get(a71, ne0v); }, [&]() { return nullptr; });
      const auto nfix_hit = (!al_is_null(nfix_val));
      const auto gtv = al_if((((c2 == int64_t{103}) || (c2 == int64_t{108})) && (!al_is_null(d0))), [&]() { return xa_air_opt_l_sbpos_gt0_var(op, args); }, [&]() { return nullptr; });
      const auto sb_hit = al_and(
        (c2 == int64_t{116}),
        [&]() -> AlVal {
          return xa_air_opt_l_sbpos_tc_sb_p(op, args, xa_air_inst_attrs(ins));
        }
      );
      return xa_air_opt_l_sbpos_prescan_u(
        rpo,
        blocks,
        insts,
        al_fx_add(i, int64_t{1}),
        ni,
        al_or(
          has_cand,
          [&]() -> AlVal {
            return al_or(
              sb_hit,
              [&]() -> AlVal {
                return al_or(
                  (!al_is_null(gtv)),
                  [&]() -> AlVal {
                    return al_or(fix_hit, [&]() -> AlVal { return nfix_hit; });
                  }
                );
              }
            );
          }
        ),
        al_or(has_sb, [&]() -> AlVal { return sb_hit; }),
        al_if(al_truthy(z_hit), [&]() { return al_put(zero_m, d0, true); }, [&]() { return zero_m; }),
        vb1,
        a71,
        al_if(al_truthy(fix_hit), [&]() { return al_put(fix_m, d0, fix_val); }, [&]() { return fix_m; }),
        al_if(al_truthy(nfix_hit), [&]() { return al_put(nfix_m, d0, nfix_val); }, [&]() { return nfix_m; }),
        al_if((!al_is_null(gtv)), [&]() { return al_put(gt0_m, d0, gtv); }, [&]() { return gt0_m; })
      );
    }
  } else if (al_is_null(rpo)) {
    return al_list(has_cand, zero_m, vb_m, fix_m, nfix_m, gt0_m, has_sb);
  } else {
    const auto nis = xa_air_blk_insts(al_vec_ref(blocks, al_head(rpo)));
    return xa_air_opt_l_sbpos_prescan_u(
      al_tail(rpo),
      blocks,
      nis,
      int64_t{0},
      al_len(nis),
      has_cand,
      has_sb,
      zero_m,
      vb_m,
      a7_m,
      fix_m,
      nfix_m,
      gt0_m
    );
  }
}

/// Prescans all reachable blocks in RPO order using in-place `!map`s so every SSA def is seen before its uses.
[[nodiscard]] AlVal xa_air_opt_l_sbpos_prescan_rpo(auto rpo, auto blocks, auto has_cand, [[maybe_unused]] auto zero_m, [[maybe_unused]] auto vb_m, [[maybe_unused]] auto a7_m, [[maybe_unused]] auto fix_m, [[maybe_unused]] auto nfix_m, [[maybe_unused]] auto gt0_m) {
  return xa_air_opt_l_sbpos_prescan_u(
    rpo,
    al_narrow<std::vector<AlVal>>(blocks),
    nullptr,
    int64_t{0},
    int64_t{0},
    has_cand,
    nullptr,
    {},
    {},
    {},
    {},
    {},
    {}
  );
}

/// Intersects keys of `ks` against `other`, accumulating matching entries into `acc`.
/// Unordered `map-fold` intersection of two boolean fact maps (order-independent, zero `map-keys` sort).
// local
[[nodiscard]] AlVal xa_air_opt_l_sbpos_map_inter_fold(auto m1, auto other) {
  return al_map_fold([=](auto acc, auto k, [[maybe_unused]] auto _v) -> AlVal {
    if (al_has(other, k)) {
      return al_put(acc, k, true);
    } else {
      return acc;
    }
  }, AlMap{}, m1);
}

/// Computes the key intersection of two boolean fact maps (every value is `t`): an operand contained in the other is
/// the result as is; otherwise the smaller map's keys are folded.
[[nodiscard]] AlVal xa_air_opt_l_sbpos_map_inter(auto m1, auto m2) {
  const auto n1 = al_len(m1);
  const auto n2 = al_len(m2);
  if (al_eq(m1, m2)) {
    return m1;
  } else if ((n1 == int64_t{0}) || (n2 == int64_t{0})) {
    return AlMap{};
  } else if (n1 <= n2) {
    if (al_truthy(xa_air_v_set_keys_sub_p(m1, m2))) {
      return m1;
    } else {
      return xa_air_opt_l_sbpos_map_inter_fold(m1, m2);
    }
  } else if (al_truthy(xa_air_v_set_keys_sub_p(m2, m1))) {
    return m2;
  } else {
    return xa_air_opt_l_sbpos_map_inter_fold(m2, m1);
  }
}

/// True when two boolean fact maps contain the exact same key set.
[[nodiscard]] AlVal xa_air_opt_l_sbpos_map_eq_p(auto m1, auto m2) {
  return al_and(
    (al_len(m1) == al_len(m2)),
    [&]() -> AlVal {
      return xa_air_v_set_keys_sub_p(m1, m2);
    }
  );
}

/// Lattice meet of two dataflow states (`'top` is the identity element).
[[nodiscard]] AlVal xa_air_opt_l_sbpos_meet(auto s1, auto s2) {
  if (al_eq(s1, al_sym("top")) || al_eq(s1, s2)) {
    return s2;
  } else if (al_eq(s2, al_sym("top"))) {
    return s1;
  } else {
    return al_list(
      al_and(al_nth(int64_t{0}, s1), [&]() -> AlVal { return al_nth(int64_t{0}, s2); }),
      xa_air_opt_l_sbpos_map_inter(al_nth(int64_t{1}, s1), al_nth(int64_t{1}, s2)),
      xa_air_opt_l_sbpos_map_inter(al_nth(int64_t{2}, s1), al_nth(int64_t{2}, s2)),
      xa_air_opt_l_sbpos_map_inter(al_nth(int64_t{3}, s1), al_nth(int64_t{3}, s2)),
      xa_air_opt_l_sbpos_map_inter(al_nth(int64_t{4}, s1), al_nth(int64_t{4}, s2))
    );
  }
}

/// Exact structural equality on two concrete dataflow states (for fixpoint convergence).
[[nodiscard]] AlVal xa_air_opt_l_sbpos_state_eq_p(auto s1, auto s2) {
  if (al_eq(s1, s2)) {
    return true;
  } else if (al_eq(s1, al_sym("top")) || al_eq(s2, al_sym("top"))) {
    return nullptr;
  } else {
    return al_and(
      al_eq(al_nth(int64_t{0}, s1), al_nth(int64_t{0}, s2)),
      [&]() -> AlVal {
        return al_and(
          xa_air_opt_l_sbpos_map_eq_p(al_nth(int64_t{1}, s1), al_nth(int64_t{1}, s2)),
          [&]() -> AlVal {
            return al_and(
              xa_air_opt_l_sbpos_map_eq_p(al_nth(int64_t{2}, s1), al_nth(int64_t{2}, s2)),
              [&]() -> AlVal {
                return al_and(
                  xa_air_opt_l_sbpos_map_eq_p(al_nth(int64_t{3}, s1), al_nth(int64_t{3}, s2)),
                  [&]() -> AlVal {
                    return xa_air_opt_l_sbpos_map_eq_p(al_nth(int64_t{4}, s1), al_nth(int64_t{4}, s2));
                  }
                );
              }
            );
          }
        );
      }
    );
  }
}

/// Transfers `(sb-not2 pos-m pos-v nz-v fix-v)` plus intra-block `sb-loads`/`sb-eq2s` across one block's instructions.
[[nodiscard]] AlVal xa_air_opt_l_sbpos_xfer_insts(auto insts, auto i, auto n, auto sb, auto pos_m, auto pos_v, auto nz_v, auto fix_v, auto sb_loads, auto sb_eq2s, auto zero_m) {
  if (i >= n) {
    return al_cons(al_list(sb, pos_m, pos_v, nz_v, fix_v), sb_eq2s);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op0 = xa_air_inst_op(ins);
    const auto op = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
    const auto dsts = xa_air_inst_dsts(ins);
    const auto d0 = al_if((al_is_pair(dsts) && al_is_null(al_tail(dsts))), [&]() { return xa_air_v_dst_name(al_head(dsts)); }, [&]() { return nullptr; });
    const auto args = xa_air_inst_args(ins);
    const auto attrs = xa_air_inst_attrs(ins);
    const auto fix_v_2 = al_if(((!al_is_null(d0)) && al_truthy(xa_air_opt_l_sbpos_def_adds_fix_p(op, ins, fix_v))), [&]() { return al_put(fix_v, d0, true); }, [&]() { return fix_v; });
    if ((!al_is_null(d0)) &&
      al_equal(op, "call.rt") &&
      al_is_pair(args) &&
      al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym"))) {
      const auto rtn = al_str(xa_air_v_op_arg1(al_head(args)));
      const auto nz1 = xa_air_opt_l_sbpos_rt_nz_args(rtn, args, zero_m, nz_v);
      if (al_truthy(xa_air_opt_l_sbpos_rt_gated_p(rtn))) {
        return xa_air_opt_l_sbpos_xfer_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          true,
          pos_m,
          pos_v,
          nz1,
          fix_v_2,
          sb_loads,
          sb_eq2s,
          zero_m
        );
      } else if (al_truthy(xa_air_opt_l_sbpos_rt_pure_p(rtn))) {
        return xa_air_opt_l_sbpos_xfer_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          sb,
          pos_m,
          pos_v,
          nz1,
          fix_v_2,
          sb_loads,
          sb_eq2s,
          zero_m
        );
      } else {
        return xa_air_opt_l_sbpos_xfer_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          nullptr,
          pos_m,
          pos_v,
          nz1,
          fix_v_2,
          AlMap{},
          AlMap{},
          zero_m
        );
      }
    } else if ((!al_is_null(d0)) && al_truthy(xa_air_opt_l_sbpos_tc_sb_p(op, args, attrs))) {
      return xa_air_opt_l_sbpos_xfer_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        sb,
        pos_m,
        pos_v,
        nz_v,
        fix_v_2,
        al_put(sb_loads, d0, true),
        sb_eq2s,
        zero_m
      );
    } else if ((!al_is_null(d0)) && al_equal(op, "l.eq")) {
      const auto sbm = xa_air_opt_l_sbpos_var_imm(args, int64_t{2});
      const auto eq1 = al_if(((!al_is_null(sbm)) && al_has(sb_loads, sbm)), [&]() { return al_put(sb_eq2s, d0, true); }, [&]() { return sb_eq2s; });
      return xa_air_opt_l_sbpos_xfer_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        sb,
        pos_m,
        pos_v,
        nz_v,
        fix_v_2,
        sb_loads,
        eq1,
        zero_m
      );
    } else if (al_truthy(xa_air_opt_l_sbpos_safe_op_p(op))) {
      return xa_air_opt_l_sbpos_xfer_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        sb,
        pos_m,
        pos_v,
        nz_v,
        fix_v_2,
        sb_loads,
        sb_eq2s,
        zero_m
      );
    } else {
      return xa_air_opt_l_sbpos_xfer_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        nullptr,
        pos_m,
        pos_v,
        nz_v,
        fix_v_2,
        AlMap{},
        AlMap{},
        zero_m
      );
    }
  }
}

/// Removes all block-parameter names in `params` from `fix-v` (conservative fallback for unmatched/mismatched edges).
[[nodiscard]] AlVal xa_air_opt_l_sbpos_del_params(auto params, auto fix_v) {
  if (al_is_null(params)) {
    return fix_v;
  } else {
    const auto pn = xa_air_v_param_name(al_head(params));
    return xa_air_opt_l_sbpos_del_params(
      al_tail(params),
      al_if(al_has(fix_v, pn), [&]() { return al_del(fix_v, pn); }, [&]() { return fix_v; })
    );
  }
}

/// Simultaneously binds `params` from incoming `eargs` against snapshot `old-fix`, setting proven-fix params and
/// clearing non-fix params so backedges cannot retain stale loop-header facts from prior fixpoint iterations.
[[nodiscard]] AlVal xa_air_opt_l_sbpos_bind_params_loop(auto params, auto eargs, auto old_fix, auto cur_fix) {
  if (al_is_null(params)) {
    return cur_fix;
  } else {
    const auto p = al_head(params);
    const auto pn = xa_air_v_param_name(p);
    const auto pt = xa_air_v_param_type(p);
    const auto ok = al_or(
      xa_air_v_has_fact_p(xa_air_v_param_facts(p), "fix"),
      [&]() -> AlVal {
        return xa_air_opt_l_sbpos_op_is_fix_p(al_head(eargs), pt, old_fix);
      }
    );
    const auto nf = [&]() -> AlVal {
      if (al_truthy(ok)) {
        return al_put(cur_fix, pn, true);
      } else if (al_has(cur_fix, pn)) {
        return al_del(cur_fix, pn);
      } else {
        return cur_fix;
      }
    }();
    return xa_air_opt_l_sbpos_bind_params_loop(al_tail(params), al_tail(eargs), old_fix, nf);
  }
}

/// Applies incoming edge argument list `eargs` to target block parameters `bparams` on state `st`.
[[nodiscard]] AlVal xa_air_opt_l_sbpos_with_edge_params(auto st, auto bparams, auto eargs) {
  if (al_is_null(bparams)) {
    return st;
  } else {
    const auto old_fx = al_nth(int64_t{4}, st);
    const auto new_fx = al_if((xa_list_len(bparams) == xa_list_len(eargs)), [&]() { return xa_air_opt_l_sbpos_bind_params_loop(bparams, eargs, old_fx, old_fx); }, [&]() { return xa_air_opt_l_sbpos_del_params(bparams, old_fx); });
    return al_list(
      al_nth(int64_t{0}, st),
      al_nth(int64_t{1}, st),
      al_nth(int64_t{2}, st),
      al_nth(int64_t{3}, st),
      new_fx
    );
  }
}

/// Conservatively clears all `bparams` from `st`'s `fix-v` when no matching edge-argument list is available.
[[nodiscard]] AlVal xa_air_opt_l_sbpos_clear_edge_params(auto st, auto bparams) {
  if (al_is_null(bparams)) {
    return st;
  } else {
    return al_list(
      al_nth(int64_t{0}, st),
      al_nth(int64_t{1}, st),
      al_nth(int64_t{2}, st),
      al_nth(int64_t{3}, st),
      xa_air_opt_l_sbpos_del_params(bparams, al_nth(int64_t{4}, st))
    );
  }
}

/// Refines a `br` predecessor's exit state for its true (`is-true-p=t`) or false arm when `bt != bf`.
[[nodiscard]] AlVal xa_air_opt_l_sbpos_br_arm_state(auto out_pair, auto c_op, auto is_true_p, auto bt, auto bf, auto info) {
  const auto st = al_head(out_pair);
  const auto sb_eq2s = al_tail(out_pair);
  if ((!(al_eq(xa_air_v_op_tag(c_op), al_sym("var")))) ||
    al_is_null(bt) ||
    al_is_null(bf) ||
    (bt == bf)) {
    return st;
  } else {
    const auto cn = xa_air_v_op_arg1(c_op);
    const auto sb = al_nth(int64_t{0}, st);
    const auto pos_m = al_nth(int64_t{1}, st);
    const auto pos_v = al_nth(int64_t{2}, st);
    const auto nz_v = al_nth(int64_t{3}, st);
    const auto fix_v = al_nth(int64_t{4}, st);
    const auto vb_m = al_nth(int64_t{2}, info);
    const auto fix_m = al_nth(int64_t{3}, info);
    const auto gt0_m = al_nth(int64_t{5}, info);
    if (!al_truthy(is_true_p)) {
      if (al_has(sb_eq2s, cn)) {
        return al_list(true, pos_m, pos_v, nz_v, fix_v);
      } else {
        return st;
      }
    } else {
      const auto gv = al_get(gt0_m, cn);
      const auto gp = al_if(al_is_null(gv), [&]() { return nullptr; }, [&]() { return al_get(vb_m, gv); });
      const auto pos1 = al_if(al_is_null(gv), [&]() { return pos_m; }, [&]() { return al_put(pos_m, gv, true); });
      const auto pv1 = al_if(al_is_null(gp), [&]() { return pos_v; }, [&]() { return al_put(pos_v, gp, true); });
      const auto nz1 = al_if(al_is_null(gp), [&]() { return nz_v; }, [&]() { return al_put(nz_v, gp, true); });
      const auto fp = al_get(fix_m, cn);
      const auto fx1 = al_if(al_is_null(fp), [&]() { return fix_v; }, [&]() { return al_put(fix_v, fp, true); });
      return al_list(sb, pos1, pv1, nz1, fx1);
    }
  }
}

/// Meets all `switch` outgoing arms targeting `dst-b` (with their edge argument lists) into `acc`, returning `(cons acc hit-p)`.
[[nodiscard]] AlVal xa_air_opt_l_sbpos_meet_sw_edges(auto sargs, auto st, auto blkidx, auto dst_b, auto bparams, auto acc, auto hit_p) {
  if (al_is_null(sargs)) {
    return al_cons(acc, hit_p);
  } else {
    const auto a = al_head(sargs);
    const auto tag = xa_air_v_op_tag(a);
    const auto bref = [&]() -> AlVal {
      if (al_eq(tag, al_sym("blk-ref"))) {
        return a;
      } else if (al_eq(tag, al_sym("sw-arm"))) {
        return xa_air_v_op_arg2(a);
      } else {
        return nullptr;
      }
    }();
    if ((!al_is_null(bref)) &&
      al_eq(xa_air_v_op_tag(bref), al_sym("blk-ref")) &&
      al_equal(al_get(blkidx, xa_air_v_op_arg1(bref)), dst_b)) {
      return xa_air_opt_l_sbpos_meet_sw_edges(
        al_tail(sargs),
        st,
        blkidx,
        dst_b,
        bparams,
        xa_air_opt_l_sbpos_meet(
          acc,
          xa_air_opt_l_sbpos_with_edge_params(st, bparams, xa_air_v_op_arg2(bref))
        ),
        true
      );
    } else {
      return xa_air_opt_l_sbpos_meet_sw_edges(al_tail(sargs), st, blkidx, dst_b, bparams, acc, hit_p);
    }
  }
}

/// Meets every outgoing CFG edge from one predecessor `term` targeting `dst-b`, refining branch guards before
/// binding `bparams` from each edge's argument list (handling multi-edge `br`/`switch` joins soundly).
[[nodiscard]] AlVal xa_air_opt_l_sbpos_meet_pred_edges(auto out_pair, auto term, auto blkidx, auto info, auto dst_b, auto bparams, auto acc) {
  const auto st = al_head(out_pair);
  const auto top = al_if(al_is_null(term), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(term)); });
  const auto targs = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); });
  if (al_equal(top, "jump") &&
    al_is_pair(targs) &&
    al_eq(xa_air_v_op_tag(al_head(targs)), al_sym("blk-ref")) &&
    al_equal(al_get(blkidx, xa_air_v_op_arg1(al_head(targs))), dst_b)) {
    return xa_air_opt_l_sbpos_meet(
      acc,
      xa_air_opt_l_sbpos_with_edge_params(st, bparams, xa_air_v_op_arg2(al_head(targs)))
    );
  } else if (al_equal(top, "br") &&
    al_is_pair(targs) &&
    al_is_pair(al_tail(targs)) &&
    al_is_pair(al_tail(al_tail(targs)))) {
    const auto c_op = al_nth(int64_t{0}, targs);
    const auto bt_op = al_nth(int64_t{1}, targs);
    const auto bf_op = al_nth(int64_t{2}, targs);
    const auto bt = al_if(al_eq(xa_air_v_op_tag(bt_op), al_sym("blk-ref")), [&]() { return al_get(blkidx, xa_air_v_op_arg1(bt_op)); }, [&]() { return nullptr; });
    const auto bf = al_if(al_eq(xa_air_v_op_tag(bf_op), al_sym("blk-ref")), [&]() { return al_get(blkidx, xa_air_v_op_arg1(bf_op)); }, [&]() { return nullptr; });
    const auto hit_t = al_equal(bt, dst_b);
    const auto hit_f = al_equal(bf, dst_b);
    const auto acc1 = [&]() -> AlVal {
      if (al_truthy(hit_t)) {
        return xa_air_opt_l_sbpos_meet(
          acc,
          xa_air_opt_l_sbpos_with_edge_params(
            xa_air_opt_l_sbpos_br_arm_state(out_pair, c_op, true, bt, bf, info),
            bparams,
            xa_air_v_op_arg2(bt_op)
          )
        );
      } else {
        return acc;
      }
    }();
    const auto acc2 = [&]() -> AlVal {
      if (al_truthy(hit_f)) {
        return xa_air_opt_l_sbpos_meet(
          acc1,
          xa_air_opt_l_sbpos_with_edge_params(
            xa_air_opt_l_sbpos_br_arm_state(out_pair, c_op, nullptr, bt, bf, info),
            bparams,
            xa_air_v_op_arg2(bf_op)
          )
        );
      } else {
        return acc1;
      }
    }();
    if (al_truthy(hit_t) || al_truthy(hit_f)) {
      return acc2;
    } else {
      return xa_air_opt_l_sbpos_meet(acc, xa_air_opt_l_sbpos_clear_edge_params(st, bparams));
    }
  } else if (al_equal(top, "switch") && al_is_pair(targs)) {
    const auto r = xa_air_opt_l_sbpos_meet_sw_edges(
      al_tail(targs),
      st,
      blkidx,
      dst_b,
      bparams,
      acc,
      nullptr
    );
    if (al_truthy(al_tail(r))) {
      return al_head(r);
    } else {
      return xa_air_opt_l_sbpos_meet(acc, xa_air_opt_l_sbpos_clear_edge_params(st, bparams));
    }
  } else {
    return xa_air_opt_l_sbpos_meet(acc, xa_air_opt_l_sbpos_clear_edge_params(st, bparams));
  }
}

/// Meets incoming edge states from predecessor list `ps` into accumulator `acc` (`'top` until a visited pred is seen).
[[nodiscard]] AlVal xa_air_opt_l_sbpos_meet_preds(auto ps, auto dst_b, auto bparams, auto blocks, auto out_m, auto blkidx, auto info, auto acc) {
  if (al_is_null(ps)) {
    return acc;
  } else {
    const auto p = al_head(ps);
    const auto op = al_get(out_m, p);
    if (al_is_null(op)) {
      return xa_air_opt_l_sbpos_meet_preds(
        al_tail(ps),
        dst_b,
        bparams,
        blocks,
        out_m,
        blkidx,
        info,
        acc
      );
    } else {
      return xa_air_opt_l_sbpos_meet_preds(
        al_tail(ps),
        dst_b,
        bparams,
        blocks,
        out_m,
        blkidx,
        info,
        xa_air_opt_l_sbpos_meet_pred_edges(
          op,
          xa_air_blk_term(al_vec_ref(blocks, p)),
          blkidx,
          info,
          dst_b,
          bparams,
          acc
        )
      );
    }
  }
}

/// Entry/handler/unreachable fallback: carries the per-fn `init-fix-v` seeded from (facts fix) params so
/// immutable parameter facts hold on every reachable block including handlers.
[[nodiscard]] AlVal xa_air_opt_l_sbpos_bot_init(auto init_fix_v) {
  return al_list(nullptr, AlMap{}, AlMap{}, AlMap{}, init_fix_v);
}

/// Fast transfer over one block when `has-sb == nil` and `gt0-m` is empty: only tracks `fix-v` additions (zero map allocs).
// local
[[nodiscard]] AlVal xa_air_opt_l_sbpos_xfer_fix_only(auto insts, int64_t i, int64_t n, auto fix_v) {
  if (i >= n) {
    return fix_v;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto dsts = xa_air_inst_dsts(ins);
    const auto d0 = al_if((al_is_pair(dsts) && al_is_null(al_tail(dsts))), [&]() { return xa_air_v_dst_name(al_head(dsts)); }, [&]() { return nullptr; });
    if (al_is_null(d0)) {
      return xa_air_opt_l_sbpos_xfer_fix_only(insts, al_fx_add(i, int64_t{1}), n, fix_v);
    } else {
      const auto op0 = xa_air_inst_op(ins);
      const auto op = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
      return xa_air_opt_l_sbpos_xfer_fix_only(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        al_if(al_truthy(xa_air_opt_l_sbpos_def_adds_fix_p(op, ins, fix_v)), [&]() { return al_put(fix_v, d0, true); }, [&]() { return fix_v; })
      );
    }
  }
}

/// Fused `!map` (`in-m`) bounded optimistic fixpoint solver (up to `max-iter` RPO sweeps).
// local
// !unique: in_m: !map
[[nodiscard]] AlVal xa_air_opt_l_sbpos_fix_u(auto iter, auto max_iter, auto full_rpo, auto rpo, auto blocks, auto preds, auto blkidx, auto info, auto init_bot, AlMap in_m, auto out_m, auto chg) {
  if (al_is_null(rpo)) {
    if (!al_truthy(chg)) {
      return al_cons(in_m, out_m);
    } else if (al_fx_add(iter, int64_t{1}) >= max_iter) {
      return nullptr;
    } else {
      return xa_air_opt_l_sbpos_fix_u(
        al_fx_add(iter, int64_t{1}),
        max_iter,
        full_rpo,
        full_rpo,
        blocks,
        preds,
        blkidx,
        info,
        init_bot,
        in_m,
        out_m,
        nullptr
      );
    }
  } else {
    const auto b = al_head(rpo);
    const auto ps = al_get(preds, b);
    const auto bparams = al_if((b == int64_t{0}), [&]() { return nullptr; }, [&]() { return xa_air_blk_params(al_vec_ref(blocks, b)); });
    const auto st_in0 = [&]() -> AlVal {
      if ((b == int64_t{0}) || al_eq(ps, al_sym("handler")) || al_is_null(ps)) {
        return init_bot;
      } else {
        const auto m = xa_air_opt_l_sbpos_meet_preds(
          ps,
          b,
          bparams,
          blocks,
          out_m,
          blkidx,
          info,
          al_sym("top")
        );
        if (al_eq(m, al_sym("top"))) {
          return init_bot;
        } else {
          return m;
        }
      }
    }();
    const auto st_in = [&]() -> AlVal {
      if (al_is_null(bparams)) {
        return st_in0;
      } else {
        return al_list(
          al_nth(int64_t{0}, st_in0),
          al_nth(int64_t{1}, st_in0),
          al_nth(int64_t{2}, st_in0),
          al_nth(int64_t{3}, st_in0),
          xa_air_opt_l_sbpos_init_fix_v_params(bparams, al_nth(int64_t{4}, st_in0))
        );
      }
    }();
    const auto prev_in = al_get(in_m, b);
    const auto bchg = (al_is_null(prev_in) || (!(al_truthy(xa_air_opt_l_sbpos_state_eq_p(prev_in, st_in)))));
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, b));
    const auto fix_only = ((!(al_truthy(al_nth(int64_t{6}, info)))) &&
      (al_len(al_nth(int64_t{5}, info)) == int64_t{0}));
    const auto out_pair = [&]() -> AlVal {
      if (al_truthy(bchg) || al_is_null(al_get(out_m, b))) {
        if (al_truthy(fix_only)) {
          const auto fx1 = xa_air_opt_l_sbpos_xfer_fix_only(
            insts,
            int64_t{0},
            al_len(insts),
            al_nth(int64_t{4}, st_in)
          );
          return al_cons([&]() -> AlVal {
            if (al_eq(fx1, al_nth(int64_t{4}, st_in))) {
              return st_in;
            } else {
              return al_list(
                nullptr,
                al_nth(int64_t{1}, st_in),
                al_nth(int64_t{2}, st_in),
                al_nth(int64_t{3}, st_in),
                fx1
              );
            }
          }(), AlMap{});
        } else {
          return xa_air_opt_l_sbpos_xfer_insts(
            insts,
            int64_t{0},
            al_len(insts),
            al_nth(int64_t{0}, st_in),
            al_nth(int64_t{1}, st_in),
            al_nth(int64_t{2}, st_in),
            al_nth(int64_t{3}, st_in),
            al_nth(int64_t{4}, st_in),
            AlMap{},
            AlMap{},
            al_nth(int64_t{1}, info)
          );
        }
      } else {
        return al_get(out_m, b);
      }
    }();
    return xa_air_opt_l_sbpos_fix_u(
      iter,
      max_iter,
      full_rpo,
      al_tail(rpo),
      blocks,
      preds,
      blkidx,
      info,
      init_bot,
      al_if(al_truthy(bchg), [&]() { return al_put(in_m, b, st_in); }, [&]() { return in_m; }),
      al_if(al_truthy(bchg), [&]() { return al_put(out_m, b, out_pair); }, [&]() { return out_m; }),
      al_or(chg, [&]() -> AlVal { return bchg; })
    );
  }
}

/// Bounded optimistic fixpoint solver (up to `max-iter` RPO sweeps); returns `(cons in-m out-m)` or nil.
[[nodiscard]] AlVal xa_air_opt_l_sbpos_fixpoint(auto iter, auto max_iter, auto rpo, auto blocks, auto preds, auto blkidx, auto info, auto init_bot, auto in_m, auto out_m) {
  if (iter >= max_iter) {
    return nullptr;
  } else {
    return xa_air_opt_l_sbpos_fix_u(
      iter,
      max_iter,
      rpo,
      rpo,
      blocks,
      preds,
      blkidx,
      info,
      init_bot,
      al_if((al_len(in_m) == int64_t{0}), [&]() { return AlMap{}; }, [&]() { return xa_air_copy_to_umap(al_map_keys(in_m), in_m, AlMap{}); }),
      out_m,
      nullptr
    );
  }
}

/// True when `(signed-i64 v) > 0` is guaranteed by `pos-m`, `pos-v`, or `nz-v` + `fix-v`.
[[nodiscard]] AlVal xa_air_opt_l_sbpos_pos_proven_p(auto v, auto pos_m, auto pos_v, auto nz_v, auto fix_v, auto vb_m) {
  if (al_has(pos_m, v)) {
    return true;
  } else {
    const auto p = al_get(vb_m, v);
    if (al_is_null(p)) {
      return nullptr;
    } else {
      return (al_has(pos_v, p) || (al_has(nz_v, p) && al_has(fix_v, p)));
    }
  }
}

/// Rewrites one block's instructions using the converged entry state, folding proven `sandbox == 2` and `v > 0` tests.
[[nodiscard]] AlVal xa_air_opt_l_sbpos_rw_insts(auto insts, auto i, auto n, auto sb, auto pos_m, auto pos_v, auto nz_v, auto fix_v, auto sb_loads, auto info, auto folded_b1, auto acc, auto chg) {
  if (i >= n) {
    return al_list(
      al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return insts; }),
      folded_b1,
      chg
    );
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op0 = xa_air_inst_op(ins);
    const auto op = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
    const auto dsts = xa_air_inst_dsts(ins);
    const auto d0 = al_if((al_is_pair(dsts) && al_is_null(al_tail(dsts))), [&]() { return xa_air_v_dst_name(al_head(dsts)); }, [&]() { return nullptr; });
    const auto args = xa_air_inst_args(ins);
    const auto attrs = xa_air_inst_attrs(ins);
    const auto zero_m = al_nth(int64_t{1}, info);
    const auto vb_m = al_nth(int64_t{2}, info);
    const auto fix_v_2 = al_if(((!al_is_null(d0)) && al_truthy(xa_air_opt_l_sbpos_def_adds_fix_p(op, ins, fix_v))), [&]() { return al_put(fix_v, d0, true); }, [&]() { return fix_v; });
    if ((!al_is_null(d0)) &&
      al_truthy(sb) &&
      al_equal(op, "l.eq") &&
      al_truthy([&]() -> AlVal {
        const auto sbm = xa_air_opt_l_sbpos_var_imm(args, int64_t{2});
        return ((!al_is_null(sbm)) && al_has(sb_loads, sbm));
      }())) {
      const auto acc0 = al_if(al_truthy(chg), [&]() { return acc; }, [&]() { return xa_air_opt_gvn_prefix(insts, int64_t{0}, i, nullptr); });
      const auto nins = xa_air_opt_l_b1_fold_inst(dsts, xa_air_inst_src(ins), attrs, nullptr);
      return xa_air_opt_l_sbpos_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        sb,
        pos_m,
        pos_v,
        nz_v,
        fix_v_2,
        sb_loads,
        info,
        al_put(folded_b1, d0, al_sym("false")),
        al_cons(nins, acc0),
        true
      );
    } else if ((!al_is_null(d0)) &&
      al_truthy([&]() -> AlVal {
        const auto gv = xa_air_opt_l_sbpos_gt0_var(op, args);
        return al_and(
          (!al_is_null(gv)),
          [&]() -> AlVal {
            return xa_air_opt_l_sbpos_pos_proven_p(gv, pos_m, pos_v, nz_v, fix_v_2, vb_m);
          }
        );
      }())) {
      const auto acc0 = al_if(al_truthy(chg), [&]() { return acc; }, [&]() { return xa_air_opt_gvn_prefix(insts, int64_t{0}, i, nullptr); });
      const auto nins = xa_air_opt_l_b1_fold_inst(dsts, xa_air_inst_src(ins), attrs, true);
      return xa_air_opt_l_sbpos_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        sb,
        pos_m,
        pos_v,
        nz_v,
        fix_v_2,
        sb_loads,
        info,
        al_put(folded_b1, d0, al_sym("true")),
        al_cons(nins, acc0),
        true
      );
    } else if ((!al_is_null(d0)) &&
      al_truthy([&]() -> AlVal {
        const auto fix_m = al_nth(int64_t{3}, info);
        const auto fv = al_get(fix_m, d0);
        return ((!al_is_null(fv)) && al_has(fix_v_2, fv));
      }())) {
      const auto acc0 = al_if(al_truthy(chg), [&]() { return acc; }, [&]() { return xa_air_opt_gvn_prefix(insts, int64_t{0}, i, nullptr); });
      const auto nins = xa_air_opt_l_b1_fold_inst(dsts, xa_air_inst_src(ins), attrs, true);
      return xa_air_opt_l_sbpos_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        sb,
        pos_m,
        pos_v,
        nz_v,
        fix_v_2,
        sb_loads,
        info,
        al_put(folded_b1, d0, al_sym("true")),
        al_cons(nins, acc0),
        true
      );
    } else if ((!al_is_null(d0)) &&
      al_truthy([&]() -> AlVal {
        const auto nfix_m = al_nth(int64_t{4}, info);
        const auto nfv = al_get(nfix_m, d0);
        return ((!al_is_null(nfv)) && al_has(fix_v_2, nfv));
      }())) {
      const auto acc0 = al_if(al_truthy(chg), [&]() { return acc; }, [&]() { return xa_air_opt_gvn_prefix(insts, int64_t{0}, i, nullptr); });
      const auto nins = xa_air_opt_l_b1_fold_inst(dsts, xa_air_inst_src(ins), attrs, nullptr);
      return xa_air_opt_l_sbpos_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        sb,
        pos_m,
        pos_v,
        nz_v,
        fix_v_2,
        sb_loads,
        info,
        al_put(folded_b1, d0, al_sym("false")),
        al_cons(nins, acc0),
        true
      );
    } else if ((!al_is_null(d0)) &&
      al_equal(op, "call.rt") &&
      al_is_pair(args) &&
      al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym"))) {
      const auto rtn = al_str(xa_air_v_op_arg1(al_head(args)));
      const auto nz1 = xa_air_opt_l_sbpos_rt_nz_args(rtn, args, zero_m, nz_v);
      const auto sb1 = [&]() -> AlVal {
        if (al_truthy(xa_air_opt_l_sbpos_rt_gated_p(rtn))) {
          return true;
        } else if (al_truthy(xa_air_opt_l_sbpos_rt_pure_p(rtn))) {
          return sb;
        } else {
          return nullptr;
        }
      }();
      const auto sl1 = al_if(al_truthy(xa_air_opt_l_sbpos_rt_pure_p(rtn)), [&]() { return sb_loads; }, [&]() { return AlMap{}; });
      return xa_air_opt_l_sbpos_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        sb1,
        pos_m,
        pos_v,
        nz1,
        fix_v_2,
        sl1,
        info,
        folded_b1,
        al_if(al_truthy(chg), [&]() { return al_cons(ins, acc); }, [&]() { return acc; }),
        chg
      );
    } else if ((!al_is_null(d0)) && al_truthy(xa_air_opt_l_sbpos_tc_sb_p(op, args, attrs))) {
      return xa_air_opt_l_sbpos_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        sb,
        pos_m,
        pos_v,
        nz_v,
        fix_v_2,
        al_put(sb_loads, d0, true),
        info,
        folded_b1,
        al_if(al_truthy(chg), [&]() { return al_cons(ins, acc); }, [&]() { return acc; }),
        chg
      );
    } else if (al_truthy(xa_air_opt_l_sbpos_safe_op_p(op))) {
      return xa_air_opt_l_sbpos_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        sb,
        pos_m,
        pos_v,
        nz_v,
        fix_v_2,
        sb_loads,
        info,
        folded_b1,
        al_if(al_truthy(chg), [&]() { return al_cons(ins, acc); }, [&]() { return acc; }),
        chg
      );
    } else {
      return xa_air_opt_l_sbpos_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        nullptr,
        pos_m,
        pos_v,
        nz_v,
        fix_v_2,
        AlMap{},
        info,
        folded_b1,
        al_if(al_truthy(chg), [&]() { return al_cons(ins, acc); }, [&]() { return acc; }),
        chg
      );
    }
  }
}

/// Rewrites all reachable blocks in RPO order using the converged dataflow states and folds `br` on folded b1s.
[[nodiscard]] AlVal xa_air_opt_l_sbpos_rw_rpo(auto rpo, auto blocks, auto in_m, auto info, auto folded_b1, auto blks_m) {
  if (al_is_null(rpo)) {
    return blks_m;
  } else {
    const auto b = al_head(rpo);
    const auto blk = al_vec_ref(blocks, b);
    const auto st = al_get(in_m, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto rr = xa_air_opt_l_sbpos_rw_insts(
      insts,
      int64_t{0},
      al_len(insts),
      al_nth(int64_t{0}, st),
      al_nth(int64_t{1}, st),
      al_nth(int64_t{2}, st),
      al_nth(int64_t{3}, st),
      al_nth(int64_t{4}, st),
      AlMap{},
      info,
      folded_b1,
      nullptr,
      nullptr
    );
    const auto ninsts = al_nth(int64_t{0}, rr);
    const auto fb1 = al_nth(int64_t{1}, rr);
    const auto ichg = al_nth(int64_t{2}, rr);
    const auto term = xa_air_blk_term(blk);
    const auto nterm = al_if((al_len(fb1) == int64_t{0}), [&]() { return term; }, [&]() { return xa_air_opt_cfold_term(term, fb1); });
    const auto tchg = (!(al_eq(nterm, term)));
    const auto bm1 = [&]() -> AlVal {
      if (al_truthy(ichg) || al_truthy(tchg)) {
        return al_put(blks_m, b, xa_air_mk_blk(
          xa_air_blk_id(blk),
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          ninsts,
          nterm,
          xa_air_blk_attrs(blk)
        ));
      } else {
        return blks_m;
      }
    }();
    return xa_air_opt_l_sbpos_rw_rpo(al_tail(rpo), blocks, in_m, info, fb1, bm1);
  }
}

/// Copies `blocks[0..nb)` into a list with `extra` appended.
[[nodiscard]] AlVal xa_air_opt_l_append_blks(auto blocks, auto i, auto nb, auto extra, auto acc) {
  if (i >= nb) {
    return xa_air_list_to_vec(xa_append_fast(al_reverse(acc), extra));
  } else {
    return xa_air_opt_l_append_blks(
      blocks,
      al_fx_add(i, int64_t{1}),
      nb,
      extra,
      al_cons(al_vec_ref(blocks, i), acc)
    );
  }
}

/// True when operand list `ops` references SSA name `v1` or `v2` (strictly tail-recursive worklist).
[[nodiscard]] AlVal xa_air_opt_l_sbpos_ops_use2_p(auto ops, auto v1, auto v2) {
  if (al_is_null(ops)) {
    return nullptr;
  } else {
    const auto o = al_head(ops);
    const auto tg = xa_air_v_op_tag(o);
    if (al_eq(tg, al_sym("var")) &&
      al_truthy([&]() -> AlVal {
        const auto nm = xa_air_v_op_arg1(o);
        return (al_equal(nm, v1) || al_equal(nm, v2));
      }())) {
      return true;
    } else if (al_eq(tg, al_sym("blk-ref"))) {
      return xa_air_opt_l_sbpos_ops_use2_p(xa_append_fast(xa_air_v_op_arg2(o), al_tail(ops)), v1, v2);
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      return xa_air_opt_l_sbpos_ops_use2_p(al_cons(xa_air_v_op_arg2(o), al_tail(ops)), v1, v2);
    } else {
      return xa_air_opt_l_sbpos_ops_use2_p(al_tail(ops), v1, v2);
    }
  }
}

/// True when any instruction in `insts[i..n)` references SSA name `v1` or `v2`.
// local
[[nodiscard]] AlVal xa_air_opt_l_sbpos_insts_use2_p(auto insts, auto i, auto n, auto v1, auto v2) {
  if (i >= n) {
    return nullptr;
  } else if (al_truthy(xa_air_opt_l_sbpos_ops_use2_p(xa_air_inst_args(al_vec_ref(insts, i)), v1, v2))) {
    return true;
  } else {
    return xa_air_opt_l_sbpos_insts_use2_p(insts, al_fx_add(i, int64_t{1}), n, v1, v2);
  }
}

/// True when any name in `(name ...)` entry list `es` starts with `pfx` or equals `v1` or `v2` (allocation-free prefix
/// test: this scan runs over every SSA definition once per sandbox-peeling candidate header).
// local
[[nodiscard]] AlVal xa_air_opt_l_sbpos_entries_hit_p(auto es, auto pfx, auto pn, auto v1, auto v2) {
  if (al_is_null(es)) {
    return nullptr;
  } else {
    const auto nm = al_head(al_head(es));
    if (al_equal(nm, v1) ||
      al_equal(nm, v2) ||
      (al_is_str(nm) && (al_len(nm) >= pn) && al_string_eq_at(nm, int64_t{0}, pfx))) {
      return true;
    } else {
      return xa_air_opt_l_sbpos_entries_hit_p(al_tail(es), pfx, pn, v1, v2);
    }
  }
}

/// True when any instruction in `insts[i..n)` defines a name hitting `pfx`/`v1`/`v2`.
// local
[[nodiscard]] AlVal xa_air_opt_l_sbpos_insts_def_hit_p(auto insts, auto i, auto n, auto pfx, auto pn, auto v1, auto v2) {
  if (i >= n) {
    return nullptr;
  } else if (al_truthy(xa_air_opt_l_sbpos_entries_hit_p(
    xa_air_inst_dsts(al_vec_ref(insts, i)),
    pfx,
    pn,
    v1,
    v2
  ))) {
    return true;
  } else {
    return xa_air_opt_l_sbpos_insts_def_hit_p(insts, al_fx_add(i, int64_t{1}), n, pfx, pn, v1, v2);
  }
}

/// True when any block in `blocks[i..nb)` defines an SSA param/dst colliding with `pfx`/`v1`/`v2`.
[[nodiscard]] AlVal xa_air_opt_l_sbpos_ssa_clash_p(auto blocks, auto i, auto nb, auto pfx, auto pn, auto v1, auto v2) {
  if (i >= nb) {
    return nullptr;
  } else {
    const auto blk = al_vec_ref(blocks, i);
    const auto insts = xa_air_blk_insts(blk);
    if (al_truthy(xa_air_opt_l_sbpos_entries_hit_p(xa_air_blk_params(blk), pfx, pn, v1, v2)) ||
      al_truthy(xa_air_opt_l_sbpos_insts_def_hit_p(insts, int64_t{0}, al_len(insts), pfx, pn, v1, v2))) {
      return true;
    } else {
      return xa_air_opt_l_sbpos_ssa_clash_p(blocks, al_fx_add(i, int64_t{1}), nb, pfx, pn, v1, v2);
    }
  }
}

/// True when any block other than `skip-b` references `v1` or `v2`.
[[nodiscard]] AlVal xa_air_opt_l_sbpos_used_other_p(auto blocks, auto i, auto nb, auto skip_b, auto v1, auto v2) {
  if (i >= nb) {
    return nullptr;
  } else if (i == skip_b) {
    return xa_air_opt_l_sbpos_used_other_p(blocks, al_fx_add(i, int64_t{1}), nb, skip_b, v1, v2);
  } else {
    const auto blk = al_vec_ref(blocks, i);
    const auto insts = xa_air_blk_insts(blk);
    const auto term = xa_air_blk_term(blk);
    if (al_truthy(xa_air_opt_l_sbpos_insts_use2_p(insts, int64_t{0}, al_len(insts), v1, v2)) ||
      ((!al_is_null(term)) &&
        al_truthy(xa_air_opt_l_sbpos_ops_use2_p(xa_air_term_args(term), v1, v2)))) {
      return true;
    } else {
      return xa_air_opt_l_sbpos_used_other_p(blocks, al_fx_add(i, int64_t{1}), nb, skip_b, v1, v2);
    }
  }
}

/// Scans `insts[i..n)` skipping pure ops (`xa-air-opt-l-sbpos-safe-op-p`) for a leading sandbox-gated `call.rt`.
// local
[[nodiscard]] AlVal xa_air_opt_l_sbpos_lead_gated_call_p(auto insts, auto i, auto n) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    if ((al_equal(op, "call.rt") || al_equal(op, "tailcall.rt")) &&
      al_is_pair(args) &&
      al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym"))) {
      return xa_air_opt_l_sbpos_rt_gated_p(al_str(xa_air_v_op_arg1(al_head(args))));
    } else if (al_truthy(xa_air_opt_l_sbpos_safe_op_p(op))) {
      return xa_air_opt_l_sbpos_lead_gated_call_p(insts, al_fx_add(i, int64_t{1}), n);
    } else {
      return nullptr;
    }
  }
}

/// True when block `lt-idx` unconditionally raises a Tier-1 sandbox capability trap when `sandbox == 2`.
[[nodiscard]] AlVal xa_air_opt_l_sbpos_is_sbtrap_blk_p(auto blocks, auto lt_idx) {
  if (al_is_null(lt_idx)) {
    return nullptr;
  } else {
    const auto blk = al_vec_ref(blocks, lt_idx);
    const auto insts = xa_air_blk_insts(blk);
    const auto n = al_len(insts);
    const auto term = xa_air_blk_term(blk);
    if ((n == int64_t{0}) &&
      (!al_is_null(term)) &&
      al_equal(al_str(xa_air_term_op(term)), "trap") &&
      al_is_pair(xa_air_term_args(term)) &&
      al_eq(xa_air_v_op_tag(al_head(xa_air_term_args(term))), al_sym("imm-sym")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_head(xa_air_term_args(term)))), "cap")) {
      return true;
    } else if (n >= int64_t{1}) {
      return xa_air_opt_l_sbpos_lead_gated_call_p(insts, int64_t{0}, n);
    } else {
      return nullptr;
    }
  }
}

/// Inspects all incoming edges from `ps` into `dst-b`: returns `(cons has-t has-nil)` if every edge is `jump`/`br`
/// with computed exit state, else `nil`.
[[nodiscard]] AlVal xa_air_opt_l_sbpos_pred_sb_mix(auto ps, auto dst_b, auto blocks, auto out_m, auto blkidx, auto info, auto has_t, auto has_nil) {
  if (al_is_null(ps)) {
    if (al_truthy(has_t) && al_truthy(has_nil)) {
      return al_cons(has_t, has_nil);
    } else {
      return nullptr;
    }
  } else {
    const auto p = al_head(ps);
    const auto op = al_get(out_m, p);
    const auto term = xa_air_blk_term(al_vec_ref(blocks, p));
    const auto top = al_if(al_is_null(term), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(term)); });
    const auto targs = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); });
    if (al_is_null(op)) {
      return nullptr;
    } else if (al_equal(top, "jump") &&
      al_is_pair(targs) &&
      al_eq(xa_air_v_op_tag(al_head(targs)), al_sym("blk-ref")) &&
      al_equal(al_get(blkidx, xa_air_v_op_arg1(al_head(targs))), dst_b)) {
      const auto sb = al_nth(int64_t{0}, al_head(op));
      return xa_air_opt_l_sbpos_pred_sb_mix(
        al_tail(ps),
        dst_b,
        blocks,
        out_m,
        blkidx,
        info,
        al_or(has_t, [&]() -> AlVal { return sb; }),
        al_or(has_nil, [&]() -> AlVal { return (!al_truthy(sb)); })
      );
    } else if (al_equal(top, "br") &&
      al_is_pair(targs) &&
      al_is_pair(al_tail(targs)) &&
      al_is_pair(al_tail(al_tail(targs)))) {
      const auto c_op = al_nth(int64_t{0}, targs);
      const auto bt = al_if(al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, targs)), al_sym("blk-ref")), [&]() { return al_get(blkidx, xa_air_v_op_arg1(al_nth(int64_t{1}, targs))); }, [&]() { return nullptr; });
      const auto bf = al_if(al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, targs)), al_sym("blk-ref")), [&]() { return al_get(blkidx, xa_air_v_op_arg1(al_nth(int64_t{2}, targs))); }, [&]() { return nullptr; });
      const auto ht = al_equal(bt, dst_b);
      const auto hf = al_equal(bf, dst_b);
      const auto sbt = al_if(al_truthy(ht), [&]() { return al_nth(int64_t{0}, xa_air_opt_l_sbpos_br_arm_state(op, c_op, true, bt, bf, info)); }, [&]() { return nullptr; });
      const auto sbf = al_if(al_truthy(hf), [&]() { return al_nth(int64_t{0}, xa_air_opt_l_sbpos_br_arm_state(op, c_op, nullptr, bt, bf, info)); }, [&]() { return nullptr; });
      if (!(al_truthy(ht) || al_truthy(hf))) {
        return nullptr;
      } else {
        return xa_air_opt_l_sbpos_pred_sb_mix(
          al_tail(ps),
          dst_b,
          blocks,
          out_m,
          blkidx,
          info,
          al_or(
            has_t,
            [&]() -> AlVal {
              return al_or(
                al_and(ht, [&]() -> AlVal { return sbt; }),
                [&]() -> AlVal {
                  return al_and(hf, [&]() -> AlVal { return sbf; });
                }
              );
            }
          ),
          al_or(
            has_nil,
            [&]() -> AlVal {
              return al_or(
                al_and(ht, [&]() -> AlVal { return (!al_truthy(sbt)); }),
                [&]() -> AlVal {
                  return al_and(hf, [&]() -> AlVal { return (!al_truthy(sbf)); });
                }
              );
            }
          )
        );
      }
    } else {
      return nullptr;
    }
  }
}

/// Builds fresh pre-check block params and forwarding var args mirroring `bparams`.
[[nodiscard]] AlVal xa_air_opt_l_sbpos_mk_pre_params(auto bparams, auto pfx, auto k, auto pacc, auto aacc) {
  if (al_is_null(bparams)) {
    return al_cons(al_reverse(pacc), al_reverse(aacc));
  } else {
    const auto p = al_head(bparams);
    const auto qnm = al_cat(pfx, al_str(k));
    const auto pt = xa_air_v_param_type(p);
    const auto pf = xa_air_v_param_facts(p);
    const auto qp = al_if(al_is_null(pf), [&]() { return al_list(qnm, pt); }, [&]() { return al_list(qnm, pt, pf); });
    return xa_air_opt_l_sbpos_mk_pre_params(
      al_tail(bparams),
      pfx,
      al_fx_add(k, int64_t{1}),
      al_cons(qp, pacc),
      al_cons(al_list(al_sym("var"), qnm), aacc)
    );
  }
}

/// Redirects `sb == nil` edges targeting `dst-b` inside predecessor `p` to `pre-name`.
[[nodiscard]] AlVal xa_air_opt_l_sbpos_redir_preds(auto ps, auto dst_b, auto pre_name, auto blocks, auto out_m, auto blkidx, auto info, auto blks_m) {
  if (al_is_null(ps)) {
    return blks_m;
  } else {
    const auto p = al_head(ps);
    const auto blk = [&]() -> AlVal {
      const auto m = al_get(blks_m, p);
      if (al_is_null(m)) {
        return al_vec_ref(blocks, p);
      } else {
        return m;
      }
    }();
    const auto op = al_get(out_m, p);
    const auto term = xa_air_blk_term(blk);
    const auto top = al_str(xa_air_term_op(term));
    const auto targs = xa_air_term_args(term);
    const auto nterm = [&]() -> AlVal {
      if (al_equal(top, "jump")) {
        if (al_truthy(al_nth(int64_t{0}, al_head(op))) ||
          (!(al_is_pair(targs) &&
            al_eq(xa_air_v_op_tag(al_head(targs)), al_sym("blk-ref")) &&
            al_equal(al_get(blkidx, xa_air_v_op_arg1(al_head(targs))), dst_b)))) {
          return term;
        } else {
          return xa_air_mk_term(
            "jump",
            al_list(al_list(al_sym("blk-ref"), pre_name, xa_air_v_op_arg2(al_head(targs)))),
            xa_air_term_src(term),
            xa_air_term_attrs(term)
          );
        }
      } else if (al_equal(top, "br")) {
        const auto c_op = al_nth(int64_t{0}, targs);
        const auto bt_op = al_nth(int64_t{1}, targs);
        const auto bf_op = al_nth(int64_t{2}, targs);
        const auto bt = al_get(blkidx, xa_air_v_op_arg1(bt_op));
        const auto bf = al_get(blkidx, xa_air_v_op_arg1(bf_op));
        const auto rt = (al_equal(bt, dst_b) &&
          (!(al_truthy(al_nth(int64_t{0}, xa_air_opt_l_sbpos_br_arm_state(op, c_op, true, bt, bf, info))))));
        const auto rf = (al_equal(bf, dst_b) &&
          (!(al_truthy(al_nth(int64_t{0}, xa_air_opt_l_sbpos_br_arm_state(op, c_op, nullptr, bt, bf, info))))));
        if (al_truthy(rt) || al_truthy(rf)) {
          return xa_air_mk_term(
            "br",
            al_list(
              c_op,
              al_if(al_truthy(rt), [&]() { return al_list(al_sym("blk-ref"), pre_name, xa_air_v_op_arg2(bt_op)); }, [&]() { return bt_op; }),
              al_if(al_truthy(rf), [&]() { return al_list(al_sym("blk-ref"), pre_name, xa_air_v_op_arg2(bf_op)); }, [&]() { return bf_op; })
            ),
            xa_air_term_src(term),
            xa_air_term_attrs(term)
          );
        } else {
          return term;
        }
      } else {
        return term;
      }
    }();
    return xa_air_opt_l_sbpos_redir_preds(
      al_tail(ps),
      dst_b,
      pre_name,
      blocks,
      out_m,
      blkidx,
      info,
      [&]() -> AlVal {
        if (al_eq(nterm, term)) {
          return blks_m;
        } else {
          return al_put(blks_m, p, xa_air_mk_blk(
            xa_air_blk_id(blk),
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            xa_air_blk_insts(blk),
            nterm,
            xa_air_blk_attrs(blk)
          ));
        }
      }()
    );
  }
}

/// Finds the first loop-header sandbox-check block with mixed `sb == nil` (entry) and `sb == t` (back-edge)
/// predecessors and peels a pre-check block on entry edges so back-edges skip `tc.load sandbox` (W12C).
// local
[[nodiscard]] AlVal xa_air_opt_l_sbpos_try_split_loop(auto rpo, auto blocks, auto preds, auto in_m, auto out_m, auto blkidx, auto info, auto nb) {
  if (al_is_null(rpo)) {
    return nullptr;
  } else {
    const auto b = al_head(rpo);
    const auto st = al_get(in_m, b);
    const auto ps = al_get(preds, b);
    if ((b == int64_t{0}) ||
      al_is_null(st) ||
      al_truthy(al_nth(int64_t{0}, st)) ||
      al_eq(ps, al_sym("handler")) ||
      (!al_is_pair(ps)) ||
      (!al_is_pair(al_tail(ps)))) {
      return xa_air_opt_l_sbpos_try_split_loop(
        al_tail(rpo),
        blocks,
        preds,
        in_m,
        out_m,
        blkidx,
        info,
        nb
      );
    } else {
      const auto blk = al_vec_ref(blocks, b);
      const auto bn = xa_air_blk_name(blk);
      const auto insts = xa_air_blk_insts(blk);
      const auto term = xa_air_blk_term(blk);
      const auto pre_name = al_cat("__sbpre_", al_str(nb));
      const auto trp_name = al_cat("__sbtrp_", al_str(nb));
      const auto ppfx = al_cat("__sbp_", al_str(nb), "_");
      const auto v_sb2 = al_cat("__sbv_", al_str(nb));
      const auto v_eq2 = al_cat("__sbe_", al_str(nb));
      if ((!(al_len(insts) == int64_t{2})) ||
        al_is_null(term) ||
        (!(al_equal(al_str(xa_air_term_op(term)), "br"))) ||
        al_has(blkidx, pre_name) ||
        al_has(blkidx, trp_name)) {
        return xa_air_opt_l_sbpos_try_split_loop(
          al_tail(rpo),
          blocks,
          preds,
          in_m,
          out_m,
          blkidx,
          info,
          nb
        );
      } else {
        const auto i0 = al_at_c<0>(insts);
        const auto i1 = al_at_c<1>(insts);
        const auto d0s = xa_air_inst_dsts(i0);
        const auto d1s = xa_air_inst_dsts(i1);
        const auto vsb = al_if((al_is_pair(d0s) && al_is_null(al_tail(d0s))), [&]() { return xa_air_v_dst_name(al_head(d0s)); }, [&]() { return nullptr; });
        const auto veq = al_if((al_is_pair(d1s) && al_is_null(al_tail(d1s))), [&]() { return xa_air_v_dst_name(al_head(d1s)); }, [&]() { return nullptr; });
        const auto targs = xa_air_term_args(term);
        const auto c_op = al_nth(int64_t{0}, targs);
        const auto bt_op = al_nth(int64_t{1}, targs);
        const auto bf_op = al_nth(int64_t{2}, targs);
        if ((!al_is_null(vsb)) &&
          (!al_is_null(veq)) &&
          al_truthy(xa_air_opt_l_sbpos_tc_sb_p(
            al_str(xa_air_inst_op(i0)),
            xa_air_inst_args(i0),
            xa_air_inst_attrs(i0)
          )) &&
          al_equal(al_str(xa_air_inst_op(i1)), "l.eq") &&
          al_equal(xa_air_opt_l_sbpos_var_imm(xa_air_inst_args(i1), int64_t{2}), vsb) &&
          al_eq(xa_air_v_op_tag(c_op), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(c_op), veq) &&
          al_eq(xa_air_v_op_tag(bt_op), al_sym("blk-ref")) &&
          al_eq(xa_air_v_op_tag(bf_op), al_sym("blk-ref")) &&
          (!(al_equal(xa_air_v_op_arg1(bt_op), bn))) &&
          (!(al_equal(xa_air_v_op_arg1(bf_op), bn))) &&
          (!(al_equal(xa_air_v_op_arg1(bt_op), xa_air_v_op_arg1(bf_op)))) &&
          al_truthy(xa_air_opt_l_sbpos_is_sbtrap_blk_p(blocks, al_get(blkidx, xa_air_v_op_arg1(bt_op)))) &&
          (!(al_truthy(xa_air_opt_l_sbpos_ops_use2_p(xa_air_v_op_arg2(bt_op), vsb, veq)))) &&
          (!(al_truthy(xa_air_opt_l_sbpos_ops_use2_p(xa_air_v_op_arg2(bf_op), vsb, veq)))) &&
          (!(al_truthy(xa_air_opt_l_sbpos_used_other_p(blocks, int64_t{0}, nb, b, vsb, veq)))) &&
          (!(al_is_null(xa_air_opt_l_sbpos_pred_sb_mix(ps, b, blocks, out_m, blkidx, info, nullptr, nullptr)))) &&
          (!(al_truthy(xa_air_opt_l_sbpos_ssa_clash_p(blocks, int64_t{0}, nb, ppfx, al_len(ppfx), v_sb2, v_eq2))))) {
          const auto pp = xa_air_opt_l_sbpos_mk_pre_params(
            xa_air_blk_params(blk),
            ppfx,
            int64_t{0},
            nullptr,
            nullptr
          );
          const auto pi0 = xa_air_mk_inst(
            al_list(al_list(v_sb2, "i64")),
            "l.tc.load",
            al_list(al_list(al_sym("imm-type"), "i64"), al_list(al_sym("imm-sym"), "sandbox")),
            nullptr,
            nullptr,
            nullptr
          );
          const auto pi1 = xa_air_mk_inst(
            al_list(al_list(v_eq2, "b1")),
            "l.eq",
            al_list(al_list(al_sym("var"), v_sb2), al_list(al_sym("imm-i"), int64_t{2})),
            nullptr,
            nullptr,
            nullptr
          );
          const auto pterm = xa_air_mk_term(
            "br",
            al_list(
              al_list(al_sym("var"), v_eq2),
              al_list(al_sym("blk-ref"), trp_name, nullptr),
              al_list(al_sym("blk-ref"), bn, al_tail(pp))
            ),
            nullptr,
            nullptr
          );
          const auto b_pre = xa_air_mk_blk(
            nb,
            pre_name,
            al_head(pp),
            xa_air_list_to_vec(al_list(pi0, pi1)),
            pterm,
            nullptr
          );
          const auto b_trp = xa_air_mk_blk(
            al_fx_add(nb, int64_t{1}),
            trp_name,
            nullptr,
            xa_air_list_to_vec(nullptr),
            xa_air_mk_term("trap", al_list(al_list(al_sym("imm-sym"), "cap")), nullptr, nullptr),
            al_list("cold")
          );
          const auto b_new = xa_air_mk_blk(
            xa_air_blk_id(blk),
            bn,
            xa_air_blk_params(blk),
            xa_air_list_to_vec(nullptr),
            xa_air_mk_term("jump", al_list(bf_op), xa_air_term_src(term), xa_air_term_attrs(term)),
            xa_air_blk_attrs(blk)
          );
          const auto bm0 = xa_air_opt_l_sbpos_redir_preds(
            ps,
            b,
            pre_name,
            blocks,
            out_m,
            blkidx,
            info,
            al_put(AlMap{}, b, b_new)
          );
          const auto merged = xa_air_opt_h_merge_blks(blocks, int64_t{0}, nb, bm0, nullptr);
          return xa_air_opt_l_append_blks(merged, int64_t{0}, nb, al_list(b_pre, b_trp), nullptr);
        } else {
          return xa_air_opt_l_sbpos_try_split_loop(
            al_tail(rpo),
            blocks,
            preds,
            in_m,
            out_m,
            blkidx,
            info,
            nb
          );
        }
      }
    }
  }
}

/// Forward dataflow pass folding dominated `sandbox == 2` and `wp > 0` guards to compile-time b1 constants,
/// plus W12C loop-header sandbox pre-check peeling when entry has `sb=nil` and back-edges prove `sb=t`.
[[nodiscard]] AlVal xa_air_opt_l_sb_pos_core(auto blocks, auto blkidx, auto rr_opt, auto has_hnd, auto has_hcase) {
  const auto nb = al_len(blocks);
  if ((nb <= int64_t{1}) || al_truthy(has_hcase)) {
    return al_cons(blocks, nullptr);
  } else {
    const auto rr = al_if(al_is_null(rr_opt), [&]() { return xa_air_opt_blks_rpo_opt(blocks, blkidx, has_hnd); }, [&]() { return rr_opt; });
    const auto rpo = al_head(rr);
    const auto info = xa_air_opt_l_sbpos_prescan_rpo(
      rpo,
      blocks,
      nullptr,
      AlMap{},
      AlMap{},
      AlMap{},
      AlMap{},
      AlMap{},
      AlMap{}
    );
    if (!(al_truthy(al_nth(int64_t{0}, info)))) {
      return al_cons(blocks, nullptr);
    } else {
      const auto preds = xa_air_opt_gvn_preds_opt(
        rpo,
        blocks,
        blkidx,
        AlMap{},
        al_or(has_hnd, [&]() -> AlVal { return has_hcase; })
      );
      if (al_is_null(preds)) {
        return al_cons(blocks, nullptr);
      } else {
        const auto init_fix_v = xa_air_opt_l_sbpos_init_fix_v_params(xa_air_blk_params(al_at_c<0>(blocks)), AlMap{});
        const auto init_bot = xa_air_opt_l_sbpos_bot_init(init_fix_v);
        const auto fxp = xa_air_opt_l_sbpos_fixpoint(
          int64_t{0},
          int64_t{12},
          rpo,
          blocks,
          preds,
          blkidx,
          info,
          init_bot,
          AlMap{},
          AlMap{}
        );
        if (al_is_null(fxp)) {
          return al_cons(blocks, nullptr);
        } else {
          const auto in_m = al_head(fxp);
          const auto out_m = al_tail(fxp);
          const auto blks_m = xa_air_opt_l_sbpos_rw_rpo(rpo, blocks, in_m, info, AlMap{}, AlMap{});
          if (al_len(blks_m) > int64_t{0}) {
            return al_cons(xa_air_opt_h_merge_blks(blocks, int64_t{0}, nb, blks_m, nullptr), true);
          } else if (!(al_truthy(al_nth(int64_t{6}, info)))) {
            return al_cons(blocks, nullptr);
          } else {
            const auto cands = xa_air_opt_l_sbpos_split_cands(rpo, blocks, preds, in_m, out_m, blkidx, info, nullptr);
            const auto s1 = al_if(al_is_null(cands), [&]() { return nullptr; }, [&]() { return xa_air_opt_l_sbpos_try_split_loop(cands, blocks, preds, in_m, out_m, blkidx, info, nb); });
            const auto sblks = al_if((al_truthy(s1) || al_is_null(cands)), [&]() { return s1; }, [&]() { return xa_air_opt_l_sbpos_try_split_hdr(cands, blocks, preds, in_m, out_m, blkidx, info, nb); });
            if (al_is_null(sblks)) {
              return al_cons(blocks, nullptr);
            } else {
              return al_cons(sblks, true);
            }
          }
        }
      }
    }
  }
}

/// Push every incoming `'var` argument at slot `j` across `edges` onto `(wl . m)` when not yet visited.
// local
[[nodiscard]] AlVal xa_air_opt_l_sc_push_edges(auto edges, auto j, auto wl, auto m) {
  if (al_is_null(edges)) {
    return al_cons(wl, m);
  } else {
    const auto ea = al_head(edges);
    const auto arg = al_if((j < xa_list_len(ea)), [&]() { return al_nth(j, ea); }, [&]() { return nullptr; });
    if ((!al_is_null(arg)) && al_eq(xa_air_v_op_tag(arg), al_sym("var"))) {
      const auto an = xa_air_v_op_arg1(arg);
      if (al_has(m, an)) {
        return xa_air_opt_l_sc_push_edges(al_tail(edges), j, wl, m);
      } else {
        return xa_air_opt_l_sc_push_edges(al_tail(edges), j, al_cons(an, wl), al_put(m, an, true));
      }
    } else {
      return xa_air_opt_l_sc_push_edges(al_tail(edges), j, wl, m);
    }
  }
}

/// Full O(V+E) backward worklist closure from mutating base vars across both `h.refine` origins and CFG block-param
/// edges (`in-edges-m`), guaranteeing no single or composed substitution can feed an immutable value to `l.store.wb`,
/// `l.memcpy`, or `l.memset`.
// local
[[nodiscard]] AlVal xa_air_opt_l_sc_mut_wl(auto wl, auto m, auto valtbl, auto orig_blocks, auto in_edges_m) {
  if (al_is_null(wl)) {
    return m;
  } else {
    const auto vn = al_head(wl);
    const auto rest = al_tail(wl);
    const auto ri = xa_air_v_refine_info(vn, valtbl, orig_blocks);
    const auto p1 = al_if(((!al_is_null(ri)) && (!al_is_null(al_head(ri))) && (!(al_has(m, al_head(ri))))), [&]() { return al_cons(al_cons(al_head(ri), rest), al_put(m, al_head(ri), true)); }, [&]() { return al_cons(rest, m); });
    const auto ve = al_get(valtbl, vn);
    if ((!al_is_null(ve)) && al_equal(al_str(al_nth(int64_t{5}, ve)), "param")) {
      const auto b = al_nth(int64_t{3}, ve);
      const auto edges = al_get(in_edges_m, b);
      const auto j = al_if(al_is_null(edges), [&]() { return int64_t{-1}; }, [&]() { return xa_air_h2l_bparam_pos(xa_air_blk_params(al_vec_ref(orig_blocks, b)), vn, int64_t{0}); });
      const auto p2 = al_if((j >= int64_t{0}), [&]() { return xa_air_opt_l_sc_push_edges(edges, j, al_head(p1), al_tail(p1)); }, [&]() { return p1; });
      return xa_air_opt_l_sc_mut_wl(al_head(p2), al_tail(p2), valtbl, orig_blocks, in_edges_m);
    } else {
      return xa_air_opt_l_sc_mut_wl(al_head(p1), al_tail(p1), valtbl, orig_blocks, in_edges_m);
    }
  }
}

/// Collect direct `'var` base operands of `l.store.wb`/`l.memcpy`/`l.memset` in instructions `[i, ni)` onto `(wl . m)`.
// local
[[nodiscard]] AlVal xa_air_opt_l_sc_seed_insts(auto insts, auto i, auto ni, auto wl, auto m) {
  if (i >= ni) {
    return al_cons(wl, m);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    const auto base = [&]() -> AlVal {
      if (al_equal(op, "l.store.wb")) {
        return al_nth(int64_t{1}, xa_air_v_mem_operands(args));
      } else if (al_equal(op, "l.memcpy") || al_equal(op, "l.memset")) {
        if (al_is_pair(args)) {
          return al_head(args);
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    }();
    if ((!al_is_null(base)) && al_eq(xa_air_v_op_tag(base), al_sym("var"))) {
      const auto bn = xa_air_v_op_arg1(base);
      if (al_has(m, bn)) {
        return xa_air_opt_l_sc_seed_insts(insts, al_fx_add(i, int64_t{1}), ni, wl, m);
      } else {
        return xa_air_opt_l_sc_seed_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          ni,
          al_cons(bn, wl),
          al_put(m, bn, true)
        );
      }
    } else {
      return xa_air_opt_l_sc_seed_insts(insts, al_fx_add(i, int64_t{1}), ni, wl, m);
    }
  }
}

/// Scan all blocks `[b, nb)` once to collect initial mutating base seeds.
// local
[[nodiscard]] AlVal xa_air_opt_l_sc_seed_blks(auto blocks, auto b, auto nb, auto wl, auto m) {
  if (b >= nb) {
    return al_cons(wl, m);
  } else {
    const auto is = xa_air_blk_insts(al_vec_ref(blocks, b));
    const auto p = xa_air_opt_l_sc_seed_insts(is, int64_t{0}, al_len(is), wl, m);
    return xa_air_opt_l_sc_seed_blks(blocks, al_fx_add(b, int64_t{1}), nb, al_head(p), al_tail(p));
  }
}

/// Compute once per function the backward closure of all SSA vars that can reach `l.store.wb`/`l.memcpy`/`l.memset`.
[[nodiscard]] AlVal xa_air_opt_l_sc_build_mut_set(auto orig_blocks, auto in_edges_m, auto valtbl) {
  const auto seeds = xa_air_opt_l_sc_seed_blks(
    orig_blocks,
    int64_t{0},
    al_len(orig_blocks),
    nullptr,
    AlMap{}
  );
  if (al_is_null(al_head(seeds))) {
    return al_tail(seeds);
  } else {
    return xa_air_opt_l_sc_mut_wl(al_head(seeds), al_tail(seeds), valtbl, orig_blocks, in_edges_m);
  }
}

/// True when substituting `pname` with `root-nm` preserves AIR verifier immutability rules: always true for non-immutable
/// values, and also true for immediate scalar constants (`fix`, `nil` tag 7, or `symbol` such as `t`) provided `pname`
/// is not in `mut-m`.
[[nodiscard]] AlVal xa_air_opt_l_sc_imm_ok_p(auto pname, auto root_nm, auto ve, auto valtbl, auto orig_blocks, auto mut_m) {
  if (!(al_truthy(xa_air_v_val_immutable_p(root_nm, valtbl, orig_blocks)))) {
    return true;
  } else {
    return al_and(
      (!(al_has(mut_m, pname))),
      [&]() -> AlVal {
        return [&]() -> AlVal {
          const auto vf = al_nth(int64_t{2}, ve);
          return al_or(
            xa_air_opt_tags_has_p(vf, "fix"),
            [&]() -> AlVal {
              return al_or(
                [&]() -> AlVal {
                  const auto tf = xa_air_v_get_fact(vf, "tag");
                  return (al_is_pair(tf) && al_equal(al_tail(tf), int64_t{7}));
                }(),
                [&]() -> AlVal {
                  return [&]() -> AlVal {
                    const auto kf = xa_air_v_get_fact(vf, "kind");
                    return (al_is_pair(kf) && al_equal(al_str(al_tail(kf)), "symbol"));
                  }();
                }
              );
            }
          );
        }();
      }
    );
  }
}

/// Fold `(l.storex (type T) base (l.add idx (i k)) (i sc) [(i d)] val)` to `(l.storex (type T) base idx (i sc) (i k*sc+d) val)`.
/// Requires null `facts`/`attrs` so no index-dependent attribute can become stale.
[[nodiscard]] AlVal xa_word_l_fold_storex_add(auto args, auto facts, auto isrc, auto attrs, auto def_m) {
  const auto n = xa_list_len(args);
  if ((!al_is_null(facts)) ||
    (!al_is_null(attrs)) ||
    (n < int64_t{5}) ||
    (n > int64_t{6}) ||
    (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("imm-type")))) ||
    (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, args)), al_sym("var")))) ||
    (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{3}, args)), al_sym("imm-i"))))) {
    return nullptr;
  } else {
    const auto di = al_get(def_m, xa_air_v_op_arg1(al_nth(int64_t{2}, args)));
    if (al_is_null(di) ||
      (!(al_eq(al_head(di), al_sym("add-imm")))) ||
      (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, di)), al_sym("var"))))) {
      return nullptr;
    } else {
      const auto k = al_nth(int64_t{2}, di);
      const auto sc = xa_air_v_op_arg1(al_nth(int64_t{3}, args));
      const auto d = [&]() -> AlVal {
        if (n == int64_t{6}) {
          if (al_eq(xa_air_v_op_tag(al_nth(int64_t{4}, args)), al_sym("imm-i"))) {
            return xa_air_v_op_arg1(al_nth(int64_t{4}, args));
          } else {
            return nullptr;
          }
        } else {
          return int64_t{0};
        }
      }();
      const auto val_op = al_if((n == int64_t{6}), [&]() { return al_nth(int64_t{5}, args); }, [&]() { return al_nth(int64_t{4}, args); });
      if (al_is_null(d) ||
        (!al_is_int(k)) ||
        al_is_f64(k) ||
        (!al_truthy(xa_air_s3_fixnum_p(sc))) ||
        (sc < int64_t{1}) ||
        (sc > int64_t{8}) ||
        (k < int64_t{-268435456}) ||
        (k > int64_t{268435456})) {
        return nullptr;
      } else {
        const auto comb = ((k * sc) + d);
        if ((comb >= int64_t{0}) && (comb <= int64_t{2147483647})) {
          return xa_air_mk_inst(
            nullptr,
            "l.storex",
            al_list(
              al_nth(int64_t{0}, args),
              al_nth(int64_t{1}, args),
              al_nth(int64_t{1}, di),
              al_nth(int64_t{3}, args),
              al_list(al_sym("imm-i"), comb),
              val_op
            ),
            facts,
            isrc,
            attrs
          );
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Extract exact non-negative `(len-is K)` constant from a fact list, or nil.
// local
[[nodiscard]] AlVal xa_air_dp_len_is_fact(auto fs) {
  if (al_is_null(fs)) {
    return nullptr;
  } else if (al_is_pair(al_head(fs)) &&
    al_equal(al_str(al_head(al_head(fs))), "len-is") &&
    al_is_pair(al_tail(al_head(fs))) &&
    al_is_int(al_nth(int64_t{1}, al_head(fs))) &&
    (!(al_is_f64(al_nth(int64_t{1}, al_head(fs))))) &&
    (al_nth(int64_t{1}, al_head(fs)) >= int64_t{0}) &&
    (al_nth(int64_t{1}, al_head(fs)) <= int64_t{1125899906842623LL})) {
    return al_nth(int64_t{1}, al_head(fs));
  } else {
    return xa_air_dp_len_is_fact(al_tail(fs));
  }
}

/// True when `fs` proves a vector kind whose element count lives at tagged offset `+3`.
// local
[[nodiscard]] AlVal xa_air_dp_vec_kind_p(auto fs) {
  if (al_is_null(fs)) {
    return nullptr;
  } else if (al_is_pair(al_head(fs)) &&
    al_equal(al_str(al_head(al_head(fs))), "kind") &&
    al_is_pair(al_tail(al_head(fs))) &&
    al_truthy([&]() -> AlVal {
      const auto k = al_str(al_nth(int64_t{1}, al_head(fs)));
      return (al_equal(k, "vec") ||
        al_equal(k, "i64-vec") ||
        al_equal(k, "i32-vec") ||
        al_equal(k, "f64-vec") ||
        al_equal(k, "f32-vec") ||
        al_equal(k, "u8-vec"));
    }())) {
    return true;
  } else {
    return xa_air_dp_vec_kind_p(al_tail(fs));
  }
}

/// True when `fs` proves a packed vector kind (excluding plain `vec` which admits raw structs 120/152) whose element count always lives at `+3`.
// local
[[nodiscard]] AlVal xa_air_dp_packed_vec_kind_p(auto fs) {
  if (al_is_null(fs)) {
    return nullptr;
  } else if (al_is_pair(al_head(fs)) &&
    al_equal(al_str(al_head(al_head(fs))), "kind") &&
    al_is_pair(al_tail(al_head(fs))) &&
    al_truthy([&]() -> AlVal {
      const auto k = al_str(al_nth(int64_t{1}, al_head(fs)));
      return (al_equal(k, "i64-vec") ||
        al_equal(k, "i32-vec") ||
        al_equal(k, "f64-vec") ||
        al_equal(k, "f32-vec") ||
        al_equal(k, "u8-vec"));
    }())) {
    return true;
  } else {
    return xa_air_dp_packed_vec_kind_p(al_tail(fs));
  }
}

/// Largest power-of-two factor <= 2^16 dividing nonzero mask `m` (so every value matching `m` is a multiple of it).
[[nodiscard]] AlVal xa_air_opt_kb_low_step(auto m, int64_t step) {
  if ((step >= int64_t{65536}) || (!(al_mod(m, al_fx_mul(step, int64_t{2})) == int64_t{0}))) {
    return step;
  } else {
    return xa_air_opt_kb_low_step(m, al_fx_mul(step, int64_t{2}));
  }
}

/// Align non-negative `lo` up to the next multiple of `step` (`2^k >= 2`, dividing mask `m`).
[[nodiscard]] AlVal xa_air_opt_kb_align_lo(auto lo, auto step) {
  if (al_is_null(lo) || (lo < int64_t{0}) || (step <= int64_t{1})) {
    return lo;
  } else {
    const auto r = al_mod(lo, step);
    if (r == int64_t{0}) {
      return lo;
    } else {
      return (lo + (step - r));
    }
  }
}

/// Align non-negative `hi` down to the previous multiple of `step` (`2^k >= 2`, dividing mask `m`).
[[nodiscard]] AlVal xa_air_opt_kb_align_hi(auto hi, auto step) {
  if (al_is_null(hi) || (hi < int64_t{0}) || (step <= int64_t{1})) {
    return hi;
  } else {
    return (hi - al_mod(hi, step));
  }
}

/// Fast-path dom-prop hook: folds fact-free `(l.load (type i64) vec 3)` -> `(imm . K)` for `(len-is K)` vectors,
/// CSEs immutable fixed-length vector length loads via `"vl:"`, scaled length shifts `(l.shl lv 3)` via `"s3:"`, and
/// pure `(l.val.bits fix_v)` within call-free regions via `"vb:"` (`(hit . prev)` / `(rec . key)`).
[[nodiscard]] AlVal xa_air_opt_dp_fast_sub(auto one, auto op, auto dty, auto args, auto facts, auto attrs, auto valtbl, auto ptr_m, auto add_m0) {
  if (!(al_truthy(one) && al_equal(dty, "i64") && al_is_null(facts) && al_is_null(attrs))) {
    return nullptr;
  } else if (al_equal(op, "l.load") &&
    al_is_pair(args) &&
    al_is_pair(al_tail(args)) &&
    al_is_pair(al_tail(al_tail(args))) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("imm-type")) &&
    al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, args))), "i64") &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("var")) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, args)), al_sym("imm-i")) &&
    (xa_air_v_op_arg1(al_nth(int64_t{2}, args)) == int64_t{3})) {
    const auto vn = xa_air_v_op_arg1(al_nth(int64_t{1}, args));
    const auto rv = [&]() -> AlVal {
      const auto r = al_if((al_len(ptr_m) > int64_t{0}), [&]() { return al_get(ptr_m, al_cat("ref:", vn)); }, [&]() { return nullptr; });
      if (al_is_null(r)) {
        return vn;
      } else {
        return r;
      }
    }();
    const auto fs = xa_air_v_val_facts(vn, valtbl);
    const auto rfs = al_if(al_equal(rv, vn), [&]() { return fs; }, [&]() { return xa_air_v_val_facts(rv, valtbl); });
    const auto k0 = al_if(al_truthy(xa_air_dp_vec_kind_p(fs)), [&]() { return xa_air_dp_len_is_fact(fs); }, [&]() { return nullptr; });
    const auto k = [&]() -> AlVal {
      if (!al_is_null(k0)) {
        return k0;
      } else if (al_truthy(xa_air_dp_vec_kind_p(rfs))) {
        return xa_air_dp_len_is_fact(rfs);
      } else {
        return nullptr;
      }
    }();
    if (!al_is_null(k)) {
      return al_cons(al_sym("imm"), k);
    } else if (al_truthy(xa_air_dp_packed_vec_kind_p(fs)) ||
      al_truthy(xa_air_dp_packed_vec_kind_p(rfs)) ||
      ((al_len(ptr_m) > int64_t{0}) &&
        (al_has(ptr_m, al_cat("pv:", vn)) ||
          al_has(ptr_m, al_cat("pv:", rv)) ||
          al_has(ptr_m, al_cat("s104:", vn)) ||
          al_has(ptr_m, al_cat("s104:", rv))))) {
      const auto ck = al_cat("vl:", rv);
      const auto hit = al_get(add_m0, ck);
      if (al_is_null(hit)) {
        return al_cons(al_sym("rec"), ck);
      } else {
        return al_cons(al_sym("hit"), hit);
      }
    } else {
      return nullptr;
    }
  } else if (al_equal(op, "l.shl") &&
    al_is_pair(args) &&
    al_is_pair(al_tail(args)) &&
    al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var")) &&
    al_equal(al_nth(int64_t{1}, args), sexp(al_sym("imm-i"), int64_t{3})) &&
    (al_len(ptr_m) > int64_t{0}) &&
    al_has(ptr_m, al_cat("lv:", xa_air_v_op_arg1(al_head(args))))) {
    const auto k = al_cat("s3:", xa_air_v_op_arg1(al_head(args)));
    const auto hit = al_get(add_m0, k);
    if (al_is_null(hit)) {
      return al_cons(al_sym("rec"), k);
    } else {
      return al_cons(al_sym("hit"), hit);
    }
  } else if (al_equal(op, "l.val.bits") &&
    al_is_pair(args) &&
    al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var"))) {
    const auto vn = xa_air_v_op_arg1(al_head(args));
    const auto fs = xa_air_v_val_facts(vn, valtbl);
    if (!(al_truthy(xa_air_v_has_fact_p(fs, "fix")))) {
      return nullptr;
    } else {
      const auto k = al_cat("vb:", vn);
      const auto hit = al_get(add_m0, k);
      if (al_is_null(hit)) {
        return al_cons(al_sym("rec"), k);
      } else {
        return al_cons(al_sym("hit"), hit);
      }
    }
  } else {
    return xa_air_opt_r2_dp_bw_mul_sub(op, args, valtbl, add_m0);
  }
}

/// ---- Shared Closed-World Candidate & Escape Scanner (AIR-H and AIR-L) ----
/// Mark any `(sym name)` / `(imm-sym name)` / `(sym-addr name)` or closure/raw data payload name in `stk` as escaped.
[[nodiscard]] AlVal xa_air_ipa2_scan_data(auto stk, auto esc_m) {
  if (al_is_null(stk)) {
    return esc_m;
  } else {
    const auto x = al_head(stk);
    const auto r = al_tail(stk);
    if (!al_is_pair(x)) {
      return xa_air_ipa2_scan_data(r, esc_m);
    } else if ((al_eq(al_head(x), al_sym("sym")) ||
        al_eq(al_head(x), al_sym("imm-sym")) ||
        al_eq(al_head(x), al_sym("sym-addr"))) &&
      al_is_pair(al_tail(x))) {
      return xa_air_ipa2_scan_data(r, al_put(esc_m, al_str(al_head(al_tail(x))), true));
    } else if (al_is_pair(al_tail(x)) &&
      al_is_pair(al_tail(al_tail(x))) &&
      al_truthy([&]() -> AlVal {
        const auto k = al_str(al_nth(int64_t{1}, x));
        return (al_equal(k, "closure") || al_equal(k, "raw"));
      }())) {
      return xa_air_ipa2_scan_data(r, xa_air_dbp_mark_facts(al_list(al_nth(int64_t{2}, x)), esc_m));
    } else {
      return xa_air_ipa2_scan_data(al_cons(al_head(x), al_cons(al_tail(x), r)), esc_m);
    }
  }
}

/// Mark any `imm-sym` (and its checked wproof partner, if a worker symbol) inside operand list `ops` as escaped.
// local
[[nodiscard]] AlVal xa_air_ipa2_esc_ops(auto ops, auto esc_m) {
  if (al_is_null(ops)) {
    return esc_m;
  } else {
    const auto op = al_head(ops);
    const auto tg = al_if(al_is_pair(op), [&]() { return al_head(op); }, [&]() { return nullptr; });
    if (al_eq(tg, al_sym("imm-sym"))) {
      const auto s = al_str(al_nth(int64_t{1}, op));
      const auto pt = xa_air_wproof_partner(s);
      const auto e1 = al_put(esc_m, s, true);
      return xa_air_ipa2_esc_ops(
        al_tail(ops),
        al_if(al_is_null(pt), [&]() { return e1; }, [&]() { return al_put(e1, pt, true); })
      );
    } else if (al_eq(tg, al_sym("blk-ref"))) {
      return xa_air_ipa2_esc_ops(xa_append_fast(al_nth(int64_t{2}, op), al_tail(ops)), esc_m);
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      return xa_air_ipa2_esc_ops(al_cons(al_nth(int64_t{2}, op), al_tail(ops)), esc_m);
    } else {
      return xa_air_ipa2_esc_ops(al_tail(ops), esc_m);
    }
  }
}

/// Scan instructions of one block for symbol escapes and direct call targets.
// local
[[nodiscard]] AlVal xa_air_ipa2_scan_insts(auto insts, int64_t i, int64_t n, auto esc_m, auto called_m) {
  if (i >= n) {
    return al_cons(esc_m, called_m);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    if ((al_equal(op, "call") || al_equal(op, "call.u")) &&
      al_is_pair(args) &&
      al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym"))) {
      const auto tgt = al_str(xa_air_v_op_arg1(al_head(args)));
      return xa_air_ipa2_scan_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        xa_air_ipa2_esc_ops(al_tail(args), esc_m),
        al_put(called_m, tgt, true)
      );
    } else {
      return xa_air_ipa2_scan_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        xa_air_ipa2_esc_ops(args, esc_m),
        called_m
      );
    }
  }
}

/// Scan all blocks of one function for symbol escapes and direct call/tailcall targets.
// local
[[nodiscard]] AlVal xa_air_ipa2_scan_blks(auto blks, int64_t b, int64_t nb, auto esc_m, auto called_m) {
  if (b >= nb) {
    return al_cons(esc_m, called_m);
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto ir = xa_air_ipa2_scan_insts(insts, int64_t{0}, al_len(insts), esc_m, called_m);
    const auto tm = xa_air_blk_term(blk);
    const auto top = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
    const auto targs = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
    if ((al_equal(top, "tailcall") || al_equal(top, "tailcall.u")) &&
      al_is_pair(targs) &&
      al_eq(xa_air_v_op_tag(al_head(targs)), al_sym("imm-sym"))) {
      const auto tgt = al_str(xa_air_v_op_arg1(al_head(targs)));
      return xa_air_ipa2_scan_blks(
        blks,
        al_fx_add(b, int64_t{1}),
        nb,
        xa_air_ipa2_esc_ops(al_tail(targs), al_head(ir)),
        al_put(al_tail(ir), tgt, true)
      );
    } else {
      return xa_air_ipa2_scan_blks(
        blks,
        al_fx_add(b, int64_t{1}),
        nb,
        xa_air_ipa2_esc_ops(targs, al_head(ir)),
        al_tail(ir)
      );
    }
  }
}

/// Scan all functions for escapes and direct call targets.
// local
[[nodiscard]] AlVal xa_air_ipa2_scan_fns(auto fns, auto esc_m, auto called_m) {
  if (al_is_null(fns)) {
    return al_cons(esc_m, called_m);
  } else {
    const auto blks = xa_air_fn_blocks(al_head(fns));
    const auto r = xa_air_ipa2_scan_blks(blks, int64_t{0}, al_len(blks), esc_m, called_m);
    return xa_air_ipa2_scan_fns(al_tail(fns), al_head(r), al_tail(r));
  }
}

/// True when `fn` is a non-escaping `mod-local` (or `ipa-owner` / PTW twin) candidate called directly.
// local
[[nodiscard]] AlVal xa_air_ipa2_cand_p(auto fn, auto esc_m, auto called_m) {
  const auto nm = al_str(xa_air_fn_name(fn));
  const auto attrs = xa_air_fn_attrs(fn);
  const auto blks = xa_air_fn_blocks(fn);
  return al_and(
    (al_len(blks) > int64_t{0}),
    [&]() -> AlVal {
      return al_and(
        al_or(
          xa_air_v_has_attr_p(attrs, "mod-local"),
          [&]() -> AlVal {
            return (!(al_is_null(xa_air_v_get_attr(attrs, "ipa-owner"))));
          }
        ),
        [&]() -> AlVal {
          return ((!(al_truthy(xa_air_v_has_attr_p(attrs, "entry")))) &&
            (!(al_truthy(xa_air_v_has_attr_p(attrs, "ffi-export")))) &&
            (!(al_truthy(xa_air_v_has_attr_p(attrs, "isr")))) &&
            (!(al_truthy(xa_air_v_has_attr_p(attrs, "no-tc")))) &&
            (!(al_truthy(xa_air_v_has_attr_p(attrs, "noguard")))) &&
            (!(al_has(esc_m, nm))) &&
            al_has(called_m, nm));
        }
      );
    }
  );
}

/// Build map of eligible candidate function names -> fn.
// local
[[nodiscard]] AlVal xa_air_ipa2_build_cands(auto fns, auto esc_m, auto called_m, auto cands) {
  if (al_is_null(fns)) {
    return cands;
  } else {
    const auto fn = al_head(fns);
    return xa_air_ipa2_build_cands(
      al_tail(fns),
      esc_m,
      called_m,
      al_if(al_truthy(xa_air_ipa2_cand_p(fn, esc_m, called_m)), [&]() { return al_put(cands, al_str(xa_air_fn_name(fn)), fn); }, [&]() { return cands; })
    );
  }
}

/// ---- 1. Closed-World AIR-H Proper-List (`plist`) GFP ----
/// Seed optimistic `t` for candidate val params, candidate returns, and non-handler val block params.
// local
[[nodiscard]] AlVal xa_air_ipa_pl_seed_params(auto ps, auto key_pfx, int64_t idx, auto pm) {
  if (al_is_null(ps)) {
    return pm;
  } else {
    const auto p = al_head(ps);
    return xa_air_ipa_pl_seed_params(
      al_tail(ps),
      key_pfx,
      al_fx_add(idx, int64_t{1}),
      al_if(al_equal(al_str(xa_air_v_param_type(p)), "val"), [&]() { return al_put(pm, al_cat(key_pfx, al_str(idx)), true); }, [&]() { return pm; })
    );
  }
}

/// Seed optimistic `bpl` entries for blocks `b..nb-1` of function `nm` (never handler or `h.case`/`inst-tgts` blocks).
// local
[[nodiscard]] AlVal xa_air_ipa_pl_seed_blks(auto nm, auto blks, int64_t b, int64_t nb, auto inst_tgts, auto bpl) {
  if (b >= nb) {
    return bpl;
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto bn = al_str(xa_air_blk_name(blk));
    const auto nbpl = [&]() -> AlVal {
      if ((b == int64_t{0}) ||
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")) ||
        al_has(inst_tgts, bn)) {
        return bpl;
      } else {
        return xa_air_ipa_pl_seed_params(
          xa_air_blk_params(blk),
          al_cat(nm, ":", al_cat(bn, ":")),
          int64_t{0},
          bpl
        );
      }
    }();
    return xa_air_ipa_pl_seed_blks(nm, blks, al_fx_add(b, int64_t{1}), nb, inst_tgts, nbpl);
  }
}

/// Seed initial optimistic `(param-pl ret-pl bpl)` across all functions, honoring `rpos` `(rpo . inst-tgts)` maps.
// local
[[nodiscard]] AlVal xa_air_ipa_pl_seed_fns(auto fns, auto rpos, auto cands, auto ppl, auto rpl, auto bpl) {
  if (al_is_null(fns)) {
    return al_list(ppl, rpl, bpl);
  } else {
    const auto fn = al_head(fns);
    const auto nm = al_str(xa_air_fn_name(fn));
    const auto blks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blks);
    const auto ri = al_get(rpos, nm);
    const auto it = al_if(al_is_pair(ri), [&]() { return al_tail(ri); }, [&]() { return AlMap{}; });
    const auto b0_it = ((nb > int64_t{0}) && al_has(it, al_str(xa_air_blk_name(al_at_c<0>(blks)))));
    const auto is_c = (al_has(cands, nm) && (!al_truthy(b0_it)));
    const auto ppl1 = al_if(al_truthy(is_c), [&]() { return xa_air_ipa_pl_seed_params(xa_air_fn_params(fn), al_cat(nm, ":"), int64_t{0}, ppl); }, [&]() { return ppl; });
    const auto rpl1 = [&]() -> AlVal {
      if (al_truthy(is_c) &&
        (xa_list_len(xa_air_fn_rets(fn)) == int64_t{1}) &&
        al_equal(al_str(al_head(xa_air_fn_rets(fn))), "val")) {
        return al_put(rpl, nm, true);
      } else {
        return rpl;
      }
    }();
    const auto bpl1 = xa_air_ipa_pl_seed_blks(nm, blks, int64_t{0}, nb, it, bpl);
    return xa_air_ipa_pl_seed_fns(al_tail(fns), rpos, cands, ppl1, rpl1, bpl1);
  }
}

/// True when operand `op` is proven proper-list under local `lm`.
// local
[[nodiscard]] AlVal xa_air_ipa_pl_op_p(auto op, auto lm) {
  const auto tg = xa_air_v_op_tag(op);
  if (al_eq(tg, al_sym("imm-nil"))) {
    return true;
  } else if (al_eq(tg, al_sym("var"))) {
    return (!(al_is_null(al_get(lm, xa_air_v_op_arg1(op)))));
  } else {
    return nullptr;
  }
}

/// Load block `b`'s entry params into local `lm` from frozen `ppl`/`bpl`.
// local
[[nodiscard]] AlVal xa_air_ipa_pl_load_bp(auto ps, auto key_pfx, int64_t idx, auto src_m, auto lm) {
  if (al_is_null(ps)) {
    return lm;
  } else {
    const auto p = al_head(ps);
    return xa_air_ipa_pl_load_bp(
      al_tail(ps),
      key_pfx,
      al_fx_add(idx, int64_t{1}),
      src_m,
      al_if((!(al_is_null(al_get(src_m, al_cat(key_pfx, al_str(idx)))))), [&]() { return al_put(lm, xa_air_v_param_name(p), true); }, [&]() { return lm; })
    );
  }
}

/// Prune target key-prefix entries for any arg in `args` not proven `plist` in `lm`.
// local
[[nodiscard]] AlVal xa_air_ipa_pl_check_args(auto args, auto key_pfx, int64_t idx, int64_t arity, auto lm, auto m, auto chg) {
  if (idx >= arity) {
    return al_cons(m, chg);
  } else {
    const auto k = al_cat(key_pfx, al_str(idx));
    const auto ok = al_and(al_is_pair(args), [&]() -> AlVal { return xa_air_ipa_pl_op_p(al_head(args), lm); });
    const auto was = (!(al_is_null(al_get(m, k))));
    return xa_air_ipa_pl_check_args(
      al_if(al_is_pair(args), [&]() { return al_tail(args); }, [&]() { return nullptr; }),
      key_pfx,
      al_fx_add(idx, int64_t{1}),
      arity,
      lm,
      al_if((al_truthy(was) && (!al_truthy(ok))), [&]() { return al_del(m, k); }, [&]() { return m; }),
      al_or(
        chg,
        [&]() -> AlVal {
          return al_and(was, [&]() -> AlVal { return (!al_truthy(ok)); });
        }
      )
    );
  }
}

/// Prune `plist` param facts on candidate `tgt` and, for a W13-C worker symbol, its checked fallback partner.
// local
[[nodiscard]] AlVal xa_air_ipa_pl_check_site(auto tgt, auto args, auto cands, auto lm, auto nppl, auto chg) {
  const auto cfn = al_get(cands, tgt);
  const auto pr1 = [&]() -> AlVal {
    if (al_is_null(cfn)) {
      return al_cons(nppl, chg);
    } else {
      return xa_air_ipa_pl_check_args(
        args,
        al_cat(tgt, ":"),
        int64_t{0},
        xa_list_len(xa_air_fn_params(cfn)),
        lm,
        nppl,
        chg
      );
    }
  }();
  const auto pt = xa_air_wproof_partner(tgt);
  const auto pfn = al_if(al_is_null(pt), [&]() { return nullptr; }, [&]() { return al_get(cands, pt); });
  if (al_is_null(pfn)) {
    return pr1;
  } else {
    return xa_air_ipa_pl_check_args(
      args,
      al_cat(pt, ":"),
      int64_t{0},
      xa_list_len(xa_air_fn_params(pfn)),
      lm,
      al_head(pr1),
      al_tail(pr1)
    );
  }
}

/// Transfer one block's instructions for `plist` GFP, pruning callee params in `nppl`.
// local
[[nodiscard]] AlVal xa_air_ipa_pl_insts(auto insts, int64_t i, int64_t n, auto cands, auto rpl, auto lm, auto nppl, auto chg) {
  if (i >= n) {
    return al_list(lm, nppl, chg);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    const auto dsts = xa_air_inst_dsts(ins);
    const auto one = (al_is_pair(dsts) && al_is_null(al_tail(dsts)));
    const auto d0 = al_if(al_truthy(one), [&]() { return xa_air_v_dst_name(al_head(dsts)); }, [&]() { return nullptr; });
    const auto is_call = ((al_equal(op, "call") || al_equal(op, "call.u")) &&
      al_is_pair(args) &&
      al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym")));
    const auto tgt = al_if(al_truthy(is_call), [&]() { return al_str(xa_air_v_op_arg1(al_head(args))); }, [&]() { return nullptr; });
    const auto cfn = al_if(al_is_null(tgt), [&]() { return nullptr; }, [&]() { return al_get(cands, tgt); });
    const auto pr = al_if(al_is_null(tgt), [&]() { return al_cons(nppl, chg); }, [&]() { return xa_air_ipa_pl_check_site(tgt, al_tail(args), cands, lm, nppl, chg); });
    const auto is_pl = [&]() -> AlVal {
      if (!al_truthy(one)) {
        return nullptr;
      } else if (al_equal(op, "h.const") &&
        al_is_pair(args) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-nil"))) {
        return true;
      } else if (al_equal(op, "h.cons") && al_is_pair(args) && al_is_pair(al_tail(args))) {
        return xa_air_ipa_pl_op_p(al_nth(int64_t{1}, args), lm);
      } else if ((al_equal(op, "h.cdr") || al_equal(op, "h.refine")) && al_is_pair(args)) {
        return xa_air_ipa_pl_op_p(al_head(args), lm);
      } else if (!al_is_null(cfn)) {
        return (!(al_is_null(al_get(rpl, tgt))));
      } else {
        return nullptr;
      }
    }();
    return xa_air_ipa_pl_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      cands,
      rpl,
      al_if(al_truthy(is_pl), [&]() { return al_put(lm, d0, true); }, [&]() { return lm; }),
      al_head(pr),
      al_tail(pr)
    );
  }
}

/// Prune `nppl` (for block-0 back-edges!) and `nbpl` across all `blk-ref`/`sw-arm` outgoing edges in `ops`.
// local
[[nodiscard]] AlVal xa_air_ipa_pl_term_edges(auto nm, auto ops, auto blkidx, auto blks, auto lm, auto nppl, auto nbpl, auto chg) {
  if (al_is_null(ops)) {
    return al_list(nppl, nbpl, chg);
  } else {
    const auto op = al_head(ops);
    const auto tg = xa_air_v_op_tag(op);
    if (al_eq(tg, al_sym("blk-ref"))) {
      const auto tbn = al_str(xa_air_v_op_arg1(op));
      const auto tbi = al_get(blkidx, tbn);
      const auto targs = al_nth(int64_t{2}, op);
      if (al_is_null(tbi)) {
        return xa_air_ipa_pl_term_edges(nm, al_tail(ops), blkidx, blks, lm, nppl, nbpl, chg);
      } else if (tbi == int64_t{0}) {
        const auto pr = xa_air_ipa_pl_check_args(
          targs,
          al_cat(nm, ":"),
          int64_t{0},
          xa_list_len(xa_air_blk_params(al_at_c<0>(blks))),
          lm,
          nppl,
          chg
        );
        return xa_air_ipa_pl_term_edges(
          nm,
          al_tail(ops),
          blkidx,
          blks,
          lm,
          al_head(pr),
          nbpl,
          al_tail(pr)
        );
      } else {
        const auto pr = xa_air_ipa_pl_check_args(
          targs,
          al_cat(nm, ":", al_cat(tbn, ":")),
          int64_t{0},
          xa_list_len(xa_air_blk_params(al_vec_ref(blks, tbi))),
          lm,
          nbpl,
          chg
        );
        return xa_air_ipa_pl_term_edges(
          nm,
          al_tail(ops),
          blkidx,
          blks,
          lm,
          nppl,
          al_head(pr),
          al_tail(pr)
        );
      }
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      return xa_air_ipa_pl_term_edges(
        nm,
        al_cons(al_nth(int64_t{2}, op), al_tail(ops)),
        blkidx,
        blks,
        lm,
        nppl,
        nbpl,
        chg
      );
    } else {
      return xa_air_ipa_pl_term_edges(nm, al_tail(ops), blkidx, blks, lm, nppl, nbpl, chg);
    }
  }
}

/// Transfer one block (and its terminator) during one `plist` GFP round.
// local
[[nodiscard]] AlVal xa_air_ipa_pl_blk(auto fn, auto b, auto cands, auto ppl, auto rpl, auto bpl, auto nppl, auto nrpl, auto nbpl, auto chg, auto lm) {
  const auto nm = al_str(xa_air_fn_name(fn));
  const auto blks = xa_air_fn_blocks(fn);
  const auto blk = al_vec_ref(blks, b);
  const auto bp = xa_air_blk_params(blk);
  const auto pfx = al_if((b == int64_t{0}), [&]() { return al_cat(nm, ":"); }, [&]() { return al_cat(nm, ":", al_cat(al_str(xa_air_blk_name(blk)), ":")); });
  const auto lm0 = xa_air_ipa_pl_load_bp(
    bp,
    pfx,
    int64_t{0},
    al_if((b == int64_t{0}), [&]() { return ppl; }, [&]() { return bpl; }),
    lm
  );
  const auto insts = xa_air_blk_insts(blk);
  const auto ir = xa_air_ipa_pl_insts(insts, int64_t{0}, al_len(insts), cands, rpl, lm0, nppl, chg);
  const auto lm1 = al_nth(int64_t{0}, ir);
  const auto np1 = al_nth(int64_t{1}, ir);
  const auto ch1 = al_nth(int64_t{2}, ir);
  const auto tm = xa_air_blk_term(blk);
  const auto top = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
  const auto targs = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
  const auto er = xa_air_ipa_pl_term_edges(nm, targs, xa_air_fn_blkidx(fn), blks, lm1, np1, nbpl, ch1);
  const auto np2 = al_nth(int64_t{0}, er);
  const auto nb1 = al_nth(int64_t{1}, er);
  const auto ch2 = al_nth(int64_t{2}, er);
  const auto is_tc = ((al_equal(top, "tailcall") || al_equal(top, "tailcall.u")) &&
    al_is_pair(targs) &&
    al_eq(xa_air_v_op_tag(al_head(targs)), al_sym("imm-sym")));
  const auto tgt = al_if(al_truthy(is_tc), [&]() { return al_str(xa_air_v_op_arg1(al_head(targs))); }, [&]() { return nullptr; });
  const auto cfn = al_if(al_is_null(tgt), [&]() { return nullptr; }, [&]() { return al_get(cands, tgt); });
  const auto tc_pr = al_if(al_is_null(tgt), [&]() { return al_cons(np2, ch2); }, [&]() { return xa_air_ipa_pl_check_site(tgt, al_tail(targs), cands, lm1, np2, ch2); });
  const auto was_r = (!(al_is_null(al_get(nrpl, nm))));
  const auto bad_r = al_and(
    was_r,
    [&]() -> AlVal {
      return [&]() -> AlVal {
        if (al_equal(top, "ret")) {
          return (!(al_is_pair(targs) &&
            al_is_null(al_tail(targs)) &&
            al_truthy(xa_air_ipa_pl_op_p(al_head(targs), lm1))));
        } else if (al_truthy(is_tc)) {
          return (al_is_null(cfn) || al_is_null(al_get(rpl, tgt)));
        } else if (al_equal(top, "jump") ||
          al_equal(top, "br") ||
          al_equal(top, "switch") ||
          al_equal(top, "trap") ||
          al_equal(top, "unreachable") ||
          al_equal(top, "")) {
          return nullptr;
        } else {
          return true;
        }
      }();
    }
  );
  return al_list(
    lm1,
    al_head(tc_pr),
    al_if(al_truthy(bad_r), [&]() { return al_del(nrpl, nm); }, [&]() { return nrpl; }),
    nb1,
    al_or(al_tail(tc_pr), [&]() -> AlVal { return bad_r; })
  );
}

/// Transfer all blocks of one function in RPO order for one `plist` GFP round.
// local
[[nodiscard]] AlVal xa_air_ipa_pl_fn_rpo(auto fn, auto rpo, auto cands, auto ppl, auto rpl, auto bpl, auto nppl, auto nrpl, auto nbpl, auto chg, auto lm) {
  if (al_is_null(rpo)) {
    return al_list(nppl, nrpl, nbpl, chg);
  } else {
    const auto r = xa_air_ipa_pl_blk(fn, al_head(rpo), cands, ppl, rpl, bpl, nppl, nrpl, nbpl, chg, lm);
    return xa_air_ipa_pl_fn_rpo(
      fn,
      al_tail(rpo),
      cands,
      ppl,
      rpl,
      bpl,
      al_nth(int64_t{1}, r),
      al_nth(int64_t{2}, r),
      al_nth(int64_t{3}, r),
      al_nth(int64_t{4}, r),
      al_nth(int64_t{0}, r)
    );
  }
}

/// One synchronous GFP round over all module functions.
// local
[[nodiscard]] AlVal xa_air_ipa_pl_round(auto fns, auto rpos, auto cands, auto ppl, auto rpl, auto bpl, auto nppl, auto nrpl, auto nbpl, auto chg) {
  if (al_is_null(fns)) {
    return al_list(nppl, nrpl, nbpl, chg);
  } else {
    const auto fn = al_head(fns);
    const auto nm = al_str(xa_air_fn_name(fn));
    const auto ri = al_get(rpos, nm);
    const auto rpo = al_if(al_is_pair(ri), [&]() { return al_head(ri); }, [&]() { return nullptr; });
    const auto r = al_if(al_is_null(rpo), [&]() { return al_list(nppl, nrpl, nbpl, chg); }, [&]() { return xa_air_ipa_pl_fn_rpo(fn, rpo, cands, ppl, rpl, bpl, nppl, nrpl, nbpl, chg, AlMap{}); });
    return xa_air_ipa_pl_round(
      al_tail(fns),
      rpos,
      cands,
      ppl,
      rpl,
      bpl,
      al_nth(int64_t{0}, r),
      al_nth(int64_t{1}, r),
      al_nth(int64_t{2}, r),
      al_nth(int64_t{3}, r)
    );
  }
}

/// Build map `fn-name -> (rpo . inst-tgts)` (including handler AND `h.case`-reachable blocks!) once before the GFP loop.
// local
[[nodiscard]] AlVal xa_air_ipa_pl_rpos(auto fns, auto acc) {
  if (al_is_null(fns)) {
    return acc;
  } else {
    const auto fn = al_head(fns);
    const auto blks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blks);
    return xa_air_ipa_pl_rpos(
      al_tail(fns),
      [&]() -> AlVal {
        if (nb == int64_t{0}) {
          return acc;
        } else {
          const auto it = xa_air_dbp_inst_tgts_blks(blks, int64_t{0}, nb, AlMap{});
          const auto scan_i = al_or(
            xa_air_opt_has_handler_p(blks, int64_t{0}, nb),
            [&]() -> AlVal {
              return (al_len(it) > int64_t{0});
            }
          );
          return al_put(acc, al_str(xa_air_fn_name(fn)), al_cons(al_head(xa_air_opt_blks_rpo_opt(blks, xa_air_fn_blkidx(fn), scan_i)), it));
        }
      }()
    );
  }
}

/// Run synchronous `plist` GFP up to 12 rounds; fail-closed returning nil if unconverged.
// local
[[nodiscard]] AlVal xa_air_ipa_pl_gfp(auto fns, auto rpos, auto cands, auto ppl, auto rpl, auto bpl, int64_t rem) {
  if (rem <= int64_t{0}) {
    return nullptr;
  } else {
    const auto r = xa_air_ipa_pl_round(fns, rpos, cands, ppl, rpl, bpl, ppl, rpl, bpl, nullptr);
    if (al_truthy(al_nth(int64_t{3}, r))) {
      return xa_air_ipa_pl_gfp(
        fns,
        rpos,
        cands,
        al_nth(int64_t{0}, r),
        al_nth(int64_t{1}, r),
        al_nth(int64_t{2}, r),
        al_fx_sub(rem, int64_t{1})
      );
    } else {
      return al_list(al_nth(int64_t{0}, r), al_nth(int64_t{1}, r), al_nth(int64_t{2}, r));
    }
  }
}

/// Add `(kind list)` fact to param list `ps` for indices marked in `src-m` under `key-pfx`.
// local
[[nodiscard]] AlVal xa_air_ipa_pl_stamp_ps(auto ps, auto key_pfx, int64_t idx, auto src_m, auto acc, auto chg) {
  if (al_is_null(ps)) {
    return al_cons(al_reverse(acc), chg);
  } else {
    const auto p = al_head(ps);
    const auto k = al_cat(key_pfx, al_str(idx));
    const auto fs = xa_air_v_param_facts(p);
    const auto add_p = ((!(al_is_null(al_get(src_m, k)))) &&
      (!(al_truthy(xa_air_sbb_has_kind_p(fs, "list")))) &&
      (!(al_truthy(xa_air_sbb_has_kind_p(fs, "pair")))));
    return xa_air_ipa_pl_stamp_ps(
      al_tail(ps),
      key_pfx,
      al_fx_add(idx, int64_t{1}),
      src_m,
      al_cons([&]() -> AlVal {
        if (al_truthy(add_p)) {
          return al_list(
            xa_air_v_param_name(p),
            xa_air_v_param_type(p),
            al_cons(al_list("kind", "list"), fs)
          );
        } else {
          return p;
        }
      }(), acc),
      al_or(chg, [&]() -> AlVal { return add_p; })
    );
  }
}

/// Stamp `(kind list)` on proven-`plist` `h.cdr` instructions in one block.
// local
[[nodiscard]] AlVal xa_air_ipa_pl_rw_insts(auto insts, int64_t i, int64_t n, auto cands, auto rpl, auto lm, auto acc, auto chg) {
  if (i >= n) {
    return al_list(
      lm,
      al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return insts; }),
      chg
    );
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    const auto dsts = xa_air_inst_dsts(ins);
    const auto one = (al_is_pair(dsts) && al_is_null(al_tail(dsts)));
    const auto d0 = al_if(al_truthy(one), [&]() { return xa_air_v_dst_name(al_head(dsts)); }, [&]() { return nullptr; });
    const auto is_call = ((al_equal(op, "call") || al_equal(op, "call.u")) &&
      al_is_pair(args) &&
      al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym")));
    const auto tgt = al_if(al_truthy(is_call), [&]() { return al_str(xa_air_v_op_arg1(al_head(args))); }, [&]() { return nullptr; });
    const auto is_pl = [&]() -> AlVal {
      if (!al_truthy(one)) {
        return nullptr;
      } else if (al_equal(op, "h.const") &&
        al_is_pair(args) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-nil"))) {
        return true;
      } else if (al_equal(op, "h.cons") && al_is_pair(args) && al_is_pair(al_tail(args))) {
        return xa_air_ipa_pl_op_p(al_nth(int64_t{1}, args), lm);
      } else if ((al_equal(op, "h.cdr") || al_equal(op, "h.refine")) && al_is_pair(args)) {
        return xa_air_ipa_pl_op_p(al_head(args), lm);
      } else if ((!al_is_null(tgt)) && al_has(cands, tgt)) {
        return (!(al_is_null(al_get(rpl, tgt))));
      } else {
        return nullptr;
      }
    }();
    const auto fs = xa_air_inst_facts(ins);
    const auto stamp_p = al_and(
      is_pl,
      [&]() -> AlVal {
        return (al_equal(op, "h.cdr") &&
          (!(al_truthy(xa_air_sbb_has_kind_p(fs, "list")))) &&
          (!(al_truthy(xa_air_sbb_has_kind_p(fs, "pair")))));
      }
    );
    const auto nins = [&]() -> AlVal {
      if (al_truthy(stamp_p)) {
        return xa_air_mk_inst(
          dsts,
          xa_air_inst_op(ins),
          args,
          al_cons(al_list("kind", "list"), fs),
          xa_air_inst_src(ins),
          xa_air_inst_attrs(ins)
        );
      } else {
        return ins;
      }
    }();
    const auto nacc = [&]() -> AlVal {
      if (al_truthy(chg)) {
        return al_cons(nins, acc);
      } else if (al_truthy(stamp_p)) {
        return al_cons(nins, xa_air_opt_gvn_prefix(insts, int64_t{0}, i, nullptr));
      } else {
        return nullptr;
      }
    }();
    return xa_air_ipa_pl_rw_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      cands,
      rpl,
      al_if(al_truthy(is_pl), [&]() { return al_put(lm, d0, true); }, [&]() { return lm; }),
      nacc,
      al_or(chg, [&]() -> AlVal { return stamp_p; })
    );
  }
}

/// Rewrite all blocks of one function with converged `plist` facts.
// local
[[nodiscard]] AlVal xa_air_ipa_pl_rw_fn(auto fn, auto rpo, auto cands, auto ppl, auto rpl, auto bpl) {
  const auto nm = al_str(xa_air_fn_name(fn));
  const auto blks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blks);
  const auto fp_r = [&]() -> AlVal {
    if (al_has(cands, nm)) {
      return xa_air_ipa_pl_stamp_ps(
        xa_air_fn_params(fn),
        al_cat(nm, ":"),
        int64_t{0},
        ppl,
        nullptr,
        nullptr
      );
    } else {
      return al_cons(xa_air_fn_params(fn), nullptr);
    }
  }();
  const auto edits = xa_air_ipa_pl_rw_blks(nm, blks, rpo, cands, ppl, rpl, bpl, AlMap{}, AlMap{}, nullptr);
  if ((!al_truthy(al_tail(fp_r))) && (al_len(al_head(edits)) == int64_t{0})) {
    return fn;
  } else {
    const auto nblks = al_if((al_len(al_head(edits)) == int64_t{0}), [&]() { return blks; }, [&]() { return xa_air_opt_h_merge_blks(blks, int64_t{0}, nb, al_head(edits), nullptr); });
    const auto fn1 = xa_air_mk_fn(
      xa_air_fn_name(fn),
      al_head(fp_r),
      xa_air_fn_rets(fn),
      xa_air_fn_effects(fn),
      xa_air_fn_caps(fn),
      nblks,
      AlMap{},
      nullptr,
      AlMap{},
      xa_air_fn_attrs(fn)
    );
    return xa_air_opt_rebuild_fn(fn1, nblks);
  }
}

/// RPO rewrite loop over blocks of `nm`.
// local
[[nodiscard]] AlVal xa_air_ipa_pl_rw_blks(auto nm, auto blks, auto rpo, auto cands, auto ppl, auto rpl, auto bpl, auto lm, auto edits, auto chg) {
  if (al_is_null(rpo)) {
    return al_cons(edits, chg);
  } else {
    const auto b = al_head(rpo);
    const auto blk = al_vec_ref(blks, b);
    const auto pfx = al_if((b == int64_t{0}), [&]() { return al_cat(nm, ":"); }, [&]() { return al_cat(nm, ":", al_cat(al_str(xa_air_blk_name(blk)), ":")); });
    const auto src_m = al_if((b == int64_t{0}), [&]() { return ppl; }, [&]() { return bpl; });
    const auto bp_r = xa_air_ipa_pl_stamp_ps(xa_air_blk_params(blk), pfx, int64_t{0}, src_m, nullptr, nullptr);
    const auto lm0 = xa_air_ipa_pl_load_bp(xa_air_blk_params(blk), pfx, int64_t{0}, src_m, lm);
    const auto insts = xa_air_blk_insts(blk);
    const auto ir = xa_air_ipa_pl_rw_insts(
      insts,
      int64_t{0},
      al_len(insts),
      cands,
      rpl,
      lm0,
      nullptr,
      nullptr
    );
    const auto bchg = al_or(al_tail(bp_r), [&]() -> AlVal { return al_nth(int64_t{2}, ir); });
    const auto ned = [&]() -> AlVal {
      if (al_truthy(bchg)) {
        return al_put(edits, b, xa_air_mk_blk(
          b,
          xa_air_blk_name(blk),
          al_head(bp_r),
          al_nth(int64_t{1}, ir),
          xa_air_blk_term(blk),
          xa_air_blk_attrs(blk)
        ));
      } else {
        return edits;
      }
    }();
    return xa_air_ipa_pl_rw_blks(
      nm,
      blks,
      al_tail(rpo),
      cands,
      ppl,
      rpl,
      bpl,
      al_nth(int64_t{0}, ir),
      ned,
      al_or(chg, [&]() -> AlVal { return bchg; })
    );
  }
}

/// Apply `xa-air-ipa-pl-rw-fn` over all module functions.
// local
[[nodiscard]] AlVal xa_air_ipa_pl_apply_fns(auto fns, auto rpos, auto cands, auto ppl, auto rpl, auto bpl, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    const auto fn = al_head(fns);
    const auto ri = al_get(rpos, al_str(xa_air_fn_name(fn)));
    const auto rpo = al_if(al_is_pair(ri), [&]() { return al_head(ri); }, [&]() { return nullptr; });
    return xa_air_ipa_pl_apply_fns(
      al_tail(fns),
      rpos,
      cands,
      ppl,
      rpl,
      bpl,
      al_cons(al_if(al_is_null(rpo), [&]() { return fn; }, [&]() { return xa_air_ipa_pl_rw_fn(fn, rpo, cands, ppl, rpl, bpl); }), acc)
    );
  }
}

/// Whole-module AIR-H proper-list GFP pass: stamps `(kind list)` onto proven proper-list params and `h.cdr` results,
/// honoring module-data symbol escapes from `data-kinds` and abnormal `h.case`/handler control flow.
[[nodiscard]] AlVal xa_air_ipa_plist_mod(auto funcs, auto data_kinds) {
  if (al_is_null(funcs)) {
    return funcs;
  } else {
    const auto esc0 = [&]() -> AlVal {
      if (al_is_null(data_kinds)) {
        return AlMap{};
      } else {
        const auto de = al_get(data_kinds, al_sym("data-esc"));
        if (al_is_null(de)) {
          return AlMap{};
        } else {
          return de;
        }
      }
    }();
    const auto sc = xa_air_ipa2_scan_fns(funcs, esc0, AlMap{});
    const auto cands = xa_air_ipa2_build_cands(funcs, al_head(sc), al_tail(sc), AlMap{});
    if (al_len(cands) == int64_t{0}) {
      return funcs;
    } else {
      const auto rpos = xa_air_ipa_pl_rpos(funcs, AlMap{});
      const auto sd = xa_air_ipa_pl_seed_fns(funcs, rpos, cands, AlMap{}, AlMap{}, AlMap{});
      const auto fxp = xa_air_ipa_pl_gfp(
        funcs,
        rpos,
        cands,
        al_nth(int64_t{0}, sd),
        al_nth(int64_t{1}, sd),
        al_nth(int64_t{2}, sd),
        int64_t{12}
      );
      if (al_is_null(fxp)) {
        return funcs;
      } else {
        return xa_air_ipa_pl_apply_fns(
          funcs,
          rpos,
          cands,
          al_nth(int64_t{0}, fxp),
          al_nth(int64_t{1}, fxp),
          al_nth(int64_t{2}, fxp),
          nullptr
        );
      }
    }
  }
}

/// ---- 2. Closed-World AIR-L Exact Vector Length `(len-is K)` + Interval `(range lo hi)` IPA ----
/// True when `rtn` is a runtime vector constructor taking length `n` as arg1.
// local
[[nodiscard]] AlVal xa_air_ipa_lr_make_rt_p(auto rtn) {
  return (al_equal(rtn, "rt_b_vec_make") ||
    al_equal(rtn, "rt_b_i64_vec_make") ||
    al_equal(rtn, "rt_b_i32_vec_make") ||
    al_equal(rtn, "rt_b_f64_vec_make") ||
    al_equal(rtn, "rt_b_f32_vec_make") ||
    al_equal(rtn, "rt_b_u8_vec_make"));
}

/// True when `rtn` is a runtime vector element setter/mutator preserving arg0's exact length.
// local
[[nodiscard]] AlVal xa_air_ipa_lr_set_rt_p(auto rtn) {
  return al_or(
    al_equal(rtn, "rt_b_vec_set"),
    [&]() -> AlVal {
      return al_or(
        al_equal(rtn, "rt_fbip_vec_set"),
        [&]() -> AlVal {
          return xa_air_opt_dp_len_pres_rt_p(rtn);
        }
      );
    }
  );
}

/// Meet two exact-length lattice values (`'top`, `(len . K)`, `'bot`).
// local
[[nodiscard]] AlVal xa_air_ipa_lr_len_meet(auto a, auto b) {
  if (al_is_null(a) || al_eq(a, al_sym("top"))) {
    return b;
  } else if (al_is_null(b) || al_eq(b, al_sym("top"))) {
    return a;
  } else if (al_eq(a, al_sym("bot")) || al_eq(b, al_sym("bot"))) {
    return al_sym("bot");
  } else if (al_is_pair(a) && al_is_pair(b) && (al_tail(a) == al_tail(b))) {
    return a;
  } else {
    return al_sym("bot");
  }
}

/// Join two half-bounded signed intervals (`'bot` = unseen, `(lo . hi)` where `nil` = `±∞`, `'top` = `(-∞, +∞)`).
/// Sound directional widening sends any moving bound directly to `nil` (`±∞`), never a fake finite cap.
[[nodiscard]] AlVal xa_air_ipa_lr_rng_join(auto a, auto b, bool widen_p) {
  if (al_is_null(a) || al_eq(a, al_sym("bot"))) {
    return b;
  } else if (al_is_null(b) || al_eq(b, al_sym("bot"))) {
    return a;
  } else if (al_eq(a, al_sym("top")) || al_eq(b, al_sym("top"))) {
    return al_sym("top");
  } else {
    const auto lo1 = al_head(a);
    const auto hi1 = al_tail(a);
    const auto lo2 = al_head(b);
    const auto hi2 = al_tail(b);
    const auto lo_moved = [&]() -> AlVal {
      if (al_is_null(lo1)) {
        return nullptr;
      } else if (al_is_null(lo2)) {
        return true;
      } else {
        return (lo2 < lo1);
      }
    }();
    const auto hi_moved = [&]() -> AlVal {
      if (al_is_null(hi1)) {
        return nullptr;
      } else if (al_is_null(hi2)) {
        return true;
      } else {
        return (hi2 > hi1);
      }
    }();
    if ((!al_truthy(lo_moved)) && (!al_truthy(hi_moved))) {
      return a;
    } else {
      const auto nlo = [&]() -> AlVal {
        if (al_is_null(lo1) || al_is_null(lo2)) {
          return nullptr;
        } else if (al_truthy(lo_moved)) {
          if (widen_p) {
            if (lo2 >= int64_t{-1048576}) {
              return int64_t{-1048576};
            } else if (lo2 >= int64_t{-2147483648}) {
              return int64_t{-2147483648};
            } else if (lo2 >= int64_t{-1152921504606846976LL}) {
              return int64_t{-1152921504606846976LL};
            } else {
              return nullptr;
            }
          } else {
            return lo2;
          }
        } else {
          return lo1;
        }
      }();
      const auto nhi = [&]() -> AlVal {
        if (al_is_null(hi1) || al_is_null(hi2)) {
          return nullptr;
        } else if (al_truthy(hi_moved)) {
          if (widen_p) {
            if (hi2 <= int64_t{1048576}) {
              return int64_t{1048576};
            } else if (hi2 <= int64_t{2147483647}) {
              return int64_t{2147483647};
            } else if (hi2 <= int64_t{1152921504606846975LL}) {
              return int64_t{1152921504606846975LL};
            } else {
              return nullptr;
            }
          } else {
            return hi2;
          }
        } else {
          return hi1;
        }
      }();
      if (al_is_null(nlo) && al_is_null(nhi)) {
        return al_sym("top");
      } else {
        return al_cons(nlo, nhi);
      }
    }
  }
}

/// True when half-bounded interval `v` has finite `lo <= hi` (or at least one side unbounded).
[[nodiscard]] AlVal xa_air_ipa_lr_rng_ok_p(auto lo, auto hi) {
  return ((!(al_is_null(lo) && al_is_null(hi))) && (al_is_null(lo) || al_is_null(hi) || (lo <= hi)));
}

/// Shift a bounded interval `(lo . hi)` by constant `k`; returns nil (`'top`) if either input bound is `nil`
/// (unbounded) or either shifted bound leaves `±2^62`, preventing 64-bit wraparound from leaving a false half-bound.
// local
[[nodiscard]] AlVal xa_air_ipa_lr_shift_rng(auto r, auto k) {
  if (al_is_null(al_head(r)) || al_is_null(al_tail(r))) {
    return nullptr;
  } else {
    const auto lo0 = (al_head(r) + k);
    const auto hi0 = (al_tail(r) + k);
    if ((lo0 >= int64_t{-4611686018427387904LL}) && (hi0 <= int64_t{4611686018427387903LL})) {
      return al_cons(lo0, hi0);
    } else {
      return nullptr;
    }
  }
}

/// Intersect two half-bounded intervals `(lo0 . hi0)` and `(lo1 . hi1)`.
// local
[[nodiscard]] AlVal xa_air_ipa_lr_inter_rng(auto v0, auto v1) {
  const auto lo = [&]() -> AlVal {
    if (al_is_null(al_head(v0))) {
      return al_head(v1);
    } else if (al_is_null(al_head(v1))) {
      return al_head(v0);
    } else if (al_head(v0) > al_head(v1)) {
      return al_head(v0);
    } else {
      return al_head(v1);
    }
  }();
  const auto hi = [&]() -> AlVal {
    if (al_is_null(al_tail(v0))) {
      return al_tail(v1);
    } else if (al_is_null(al_tail(v1))) {
      return al_tail(v0);
    } else if (al_tail(v0) < al_tail(v1)) {
      return al_tail(v0);
    } else {
      return al_tail(v1);
    }
  }();
  if (al_truthy(xa_air_ipa_lr_rng_ok_p(lo, hi))) {
    return al_cons(lo, hi);
  } else {
    return v0;
  }
}

/// Evaluate an `i64` operand's half-bounded signed interval under `rm` and `addk-m` (`'bot`, `(lo . hi)`, or `'top`).
// local
[[nodiscard]] AlVal xa_air_ipa_lr_i64_rng(auto op, auto rm, auto addk_m) {
  const auto tg = xa_air_v_op_tag(op);
  if (al_eq(tg, al_sym("imm-i"))) {
    const auto k = xa_air_v_op_arg1(op);
    if (al_is_int(k) && (!al_is_f64(k))) {
      return al_cons(k, k);
    } else {
      return al_sym("top");
    }
  } else if (al_eq(tg, al_sym("var"))) {
    const auto vn = xa_air_v_op_arg1(op);
    const auto v0 = al_get(rm, vn);
    const auto ak = al_if(al_is_null(addk_m), [&]() { return nullptr; }, [&]() { return al_get(addk_m, vn); });
    const auto v1 = [&]() -> AlVal {
      if (al_is_null(ak)) {
        return nullptr;
      } else {
        const auto br = al_get(rm, al_head(ak));
        if (al_eq(br, al_sym("bot"))) {
          return al_sym("bot");
        } else if (al_is_pair(br)) {
          return xa_air_ipa_lr_shift_rng(br, al_tail(ak));
        } else {
          return nullptr;
        }
      }
    }();
    if (al_eq(v0, al_sym("bot")) || al_eq(v1, al_sym("bot"))) {
      return al_sym("bot");
    } else if (al_is_pair(v0) && al_is_pair(v1)) {
      return xa_air_ipa_lr_inter_rng(v0, v1);
    } else if (al_is_pair(v1)) {
      return v1;
    } else if (al_is_pair(v0)) {
      return v0;
    } else {
      return al_sym("top");
    }
  } else {
    return al_sym("top");
  }
}

/// Evaluate a `val` fixnum operand's half-bounded untagged integer interval (`'bot`, `(lo . hi)`, or `'top`) under `vrm`.
[[nodiscard]] AlVal xa_air_ipa_lr_val_rng(auto op, auto vrm) {
  if (al_eq(xa_air_v_op_tag(op), al_sym("var"))) {
    const auto v = al_get(vrm, xa_air_v_op_arg1(op));
    if (al_eq(v, al_sym("bot"))) {
      return al_sym("bot");
    } else if (al_is_pair(v)) {
      return v;
    } else {
      return al_sym("top");
    }
  } else {
    return al_sym("top");
  }
}

/// Evaluate a `val` vector operand's exact length lattice value under `lm`.
// local
[[nodiscard]] AlVal xa_air_ipa_lr_val_len(auto op, auto lm) {
  if (al_eq(xa_air_v_op_tag(op), al_sym("var"))) {
    const auto v = al_get(lm, xa_air_v_op_arg1(op));
    if (al_is_null(v)) {
      return al_sym("bot");
    } else {
      return v;
    }
  } else {
    return al_sym("bot");
  }
}

/// Refine half-bounded interval `rm` along true (`pol=t`) or false (`pol=nil`) branch edge of `(op a b)`.
/// Never fabricates a finite bound on an unbounded (`nil`) side except from an explicit comparison bound.
[[nodiscard]] AlVal xa_air_ipa_lr_edge_rm(auto ci, auto pol, auto rm, auto addk_m) {
  if (!al_is_pair(ci)) {
    return rm;
  } else {
    const auto op0 = al_nth(int64_t{0}, ci);
    const auto op = [&]() -> AlVal {
      if (al_truthy(pol)) {
        return op0;
      } else if (al_equal(op0, "l.lt")) {
        return "l.ge";
      } else if (al_equal(op0, "l.ge")) {
        return "l.lt";
      } else if (al_equal(op0, "l.le")) {
        return "l.gt";
      } else if (al_equal(op0, "l.gt")) {
        return "l.le";
      } else if (al_equal(op0, "l.eq")) {
        return "l.ne";
      } else if (al_equal(op0, "l.ne")) {
        return "l.eq";
      } else {
        return "";
      }
    }();
    const auto a = al_nth(int64_t{1}, ci);
    const auto b = al_nth(int64_t{2}, ci);
    const auto ra = xa_air_ipa_lr_i64_rng(a, rm, addk_m);
    const auto rb = xa_air_ipa_lr_i64_rng(b, rm, addk_m);
    const auto av = al_if(al_eq(xa_air_v_op_tag(a), al_sym("var")), [&]() { return xa_air_v_op_arg1(a); }, [&]() { return nullptr; });
    const auto bv = al_if(al_eq(xa_air_v_op_tag(b), al_sym("var")), [&]() { return xa_air_v_op_arg1(b); }, [&]() { return nullptr; });
    if (al_equal(op, "") ||
      al_eq(ra, al_sym("bot")) ||
      al_eq(rb, al_sym("bot")) ||
      (al_is_null(av) && al_is_null(bv))) {
      return rm;
    } else if ((!al_is_null(av)) && al_is_pair(rb)) {
      const auto lo0 = al_if(al_is_pair(ra), [&]() { return al_head(ra); }, [&]() { return nullptr; });
      const auto hi0 = al_if(al_is_pair(ra), [&]() { return al_tail(ra); }, [&]() { return nullptr; });
      const auto blo = al_head(rb);
      const auto bhi = al_tail(rb);
      const auto nlo = [&]() -> AlVal {
        if ((al_equal(op, "l.ge") || al_equal(op, "l.eq")) && (!al_is_null(blo))) {
          if (al_is_null(lo0) || (blo > lo0)) {
            return blo;
          } else {
            return lo0;
          }
        } else if (al_equal(op, "l.gt") && (!al_is_null(blo)) && (blo < int64_t{4611686018427387903LL})) {
          const auto tlo = (blo + int64_t{1});
          if (al_is_null(lo0) || (tlo > lo0)) {
            return tlo;
          } else {
            return lo0;
          }
        } else if (al_equal(op, "l.ne") &&
          (!al_is_null(blo)) &&
          (!al_is_null(bhi)) &&
          (blo == bhi) &&
          (!al_is_null(lo0)) &&
          (lo0 == blo)) {
          return (lo0 + int64_t{1});
        } else {
          return lo0;
        }
      }();
      const auto nhi = [&]() -> AlVal {
        if ((al_equal(op, "l.le") || al_equal(op, "l.eq")) && (!al_is_null(bhi))) {
          if (al_is_null(hi0) || (bhi < hi0)) {
            return bhi;
          } else {
            return hi0;
          }
        } else if (al_equal(op, "l.lt") && (!al_is_null(bhi)) && (bhi > int64_t{-4611686018427387904LL})) {
          const auto thi = (bhi - int64_t{1});
          if (al_is_null(hi0) || (thi < hi0)) {
            return thi;
          } else {
            return hi0;
          }
        } else if (al_equal(op, "l.ne") &&
          (!al_is_null(blo)) &&
          (!al_is_null(bhi)) &&
          (blo == bhi) &&
          (!al_is_null(hi0)) &&
          (hi0 == bhi)) {
          return (hi0 - int64_t{1});
        } else {
          return hi0;
        }
      }();
      if (al_truthy(xa_air_ipa_lr_rng_ok_p(nlo, nhi))) {
        return al_put(rm, av, al_cons(nlo, nhi));
      } else {
        return rm;
      }
    } else if ((!al_is_null(bv)) && al_is_pair(ra)) {
      return xa_air_ipa_lr_edge_rm(
        al_list(
          [&]() -> AlVal {
            if (al_equal(op, "l.lt")) {
              return "l.gt";
            } else if (al_equal(op, "l.le")) {
              return "l.ge";
            } else if (al_equal(op, "l.gt")) {
              return "l.lt";
            } else if (al_equal(op, "l.ge")) {
              return "l.le";
            } else {
              return op;
            }
          }(),
          b,
          a
        ),
        true,
        rm,
        addk_m
      );
    } else {
      return rm;
    }
  }
}

/// Align finite endpoints of `l.val.bits(fix)` bounds in `rm` to multiples of 8 and propagate back to `vrm`.
// local
[[nodiscard]] AlVal xa_air_ipa_lr_sync_one(auto an, auto rm, auto vbits_m, auto vrm) {
  const auto v1 = al_if(al_is_null(an), [&]() { return nullptr; }, [&]() { return al_get(vbits_m, an); });
  const auto r1 = al_if(al_is_null(v1), [&]() { return nullptr; }, [&]() { return al_get(rm, an); });
  if (!((!al_is_null(v1)) && al_is_pair(r1))) {
    return al_cons(rm, vrm);
  } else {
    const auto lo = al_if(al_is_null(al_head(r1)), [&]() { return nullptr; }, [&]() { return xa_air_dp_sar_exact((al_head(r1) + int64_t{7}), int64_t{3}); });
    const auto hi = al_if(al_is_null(al_tail(r1)), [&]() { return nullptr; }, [&]() { return xa_air_dp_sar_exact(al_tail(r1), int64_t{3}); });
    if (al_truthy(xa_air_ipa_lr_rng_ok_p(lo, hi))) {
      return al_cons(al_put(rm, an, al_cons(al_if(al_is_null(lo), [&]() { return nullptr; }, [&]() { return (lo * int64_t{8}); }), al_if(al_is_null(hi), [&]() { return nullptr; }, [&]() { return (hi * int64_t{8}); }))), al_put(vrm, v1, al_cons(lo, hi)));
    } else {
      return al_cons(rm, vrm);
    }
  }
}

/// Sync both operands of comparison `ci` between `rm` and `vrm`, returning `(rm . vrm)`.
// local
[[nodiscard]] AlVal xa_air_ipa_lr_sync_vrm(auto ci, auto rm, auto vbits_m, auto vrm) {
  if (!al_is_pair(ci)) {
    return al_cons(rm, vrm);
  } else {
    const auto a = al_nth(int64_t{1}, ci);
    const auto b = al_nth(int64_t{2}, ci);
    const auto an = al_if(al_eq(xa_air_v_op_tag(a), al_sym("var")), [&]() { return xa_air_v_op_arg1(a); }, [&]() { return nullptr; });
    const auto bn = al_if(al_eq(xa_air_v_op_tag(b), al_sym("var")), [&]() { return xa_air_v_op_arg1(b); }, [&]() { return nullptr; });
    const auto p1 = xa_air_ipa_lr_sync_one(an, rm, vbits_m, vrm);
    return xa_air_ipa_lr_sync_one(bn, al_head(p1), vbits_m, al_tail(p1));
  }
}

/// Load block 0 entry params from frozen `(plen-m prng-m)` into `(lm vrm)`; unseen candidate params stay `'top`/`'bot`.
[[nodiscard]] AlVal xa_air_ipa_lr_load_entry(auto nm, auto is_cand, auto ps, int64_t idx, auto plen_m, auto prng_m, auto lm, auto vrm) {
  if (al_is_null(ps)) {
    return al_cons(lm, vrm);
  } else {
    const auto p = al_head(ps);
    const auto pn = xa_air_v_param_name(p);
    const auto pfs = xa_air_v_param_facts(p);
    const auto k = al_cat(nm, ":", al_str(idx));
    const auto lv = al_if(al_truthy(is_cand), [&]() { return al_get(plen_m, k); }, [&]() { return nullptr; });
    const auto rv = al_if(al_truthy(is_cand), [&]() { return al_get(prng_m, k); }, [&]() { return nullptr; });
    const auto lm1 = [&]() -> AlVal {
      if (al_is_pair(lv) && al_eq(al_head(lv), al_sym("len"))) {
        return al_put(lm, pn, lv);
      } else if (al_truthy(is_cand) &&
        (al_is_null(lv) || al_eq(lv, al_sym("top"))) &&
        al_truthy(xa_air_dp_vec_kind_p(pfs))) {
        return al_put(lm, pn, al_sym("top"));
      } else if (!al_is_null(xa_air_dp_len_is_fact(pfs))) {
        return al_put(lm, pn, al_cons(al_sym("len"), xa_air_dp_len_is_fact(pfs)));
      } else {
        return lm;
      }
    }();
    const auto vrm1 = [&]() -> AlVal {
      if (al_is_pair(rv)) {
        return al_put(vrm, pn, rv);
      } else if (al_truthy(is_cand) &&
        (al_is_null(rv) || al_eq(rv, al_sym("bot"))) &&
        al_truthy(xa_air_v_has_fact_p(pfs, "fix"))) {
        return al_put(vrm, pn, al_sym("bot"));
      } else if ((!al_truthy(is_cand)) &&
        al_truthy(xa_air_v_has_fact_p(pfs, "fix")) &&
        al_is_pair(xa_air_opt_kb_param_rng(pfs))) {
        return al_put(vrm, pn, xa_air_opt_kb_param_rng(pfs));
      } else {
        return vrm;
      }
    }();
    return xa_air_ipa_lr_load_entry(
      nm,
      is_cand,
      al_tail(ps),
      al_fx_add(idx, int64_t{1}),
      plen_m,
      prng_m,
      lm1,
      vrm1
    );
  }
}

/// Load non-entry block params from `(blen-m brng-m)`; handler blocks ALWAYS load conservative `'bot`-len / `'top`-range!
[[nodiscard]] AlVal xa_air_ipa_lr_load_bp(auto pfx, auto is_handler, auto ps, int64_t idx, auto blen_m, auto brng_m, auto lm, auto vrm) {
  if (al_truthy(is_handler) || al_is_null(ps)) {
    return al_cons(lm, vrm);
  } else {
    const auto p = al_head(ps);
    const auto pn = xa_air_v_param_name(p);
    const auto pty = al_str(xa_air_v_param_type(p));
    const auto pfs = xa_air_v_param_facts(p);
    const auto k = al_cat(pfx, al_str(idx));
    const auto lv = al_get(blen_m, k);
    const auto rv = al_get(brng_m, k);
    const auto lm1 = [&]() -> AlVal {
      if (al_is_pair(lv) && al_eq(al_head(lv), al_sym("len"))) {
        return al_put(lm, pn, lv);
      } else if ((al_is_null(lv) || al_eq(lv, al_sym("top"))) && al_equal(pty, "val")) {
        return al_put(lm, pn, al_sym("top"));
      } else {
        return lm;
      }
    }();
    const auto vrm1 = [&]() -> AlVal {
      if (al_is_pair(rv)) {
        return al_put(vrm, pn, rv);
      } else if ((al_is_null(rv) || al_eq(rv, al_sym("bot"))) && al_equal(pty, "val")) {
        return al_put(vrm, pn, al_sym("bot"));
      } else {
        return vrm;
      }
    }();
    return xa_air_ipa_lr_load_bp(
      pfx,
      nullptr,
      al_tail(ps),
      al_fx_add(idx, int64_t{1}),
      blen_m,
      brng_m,
      lm1,
      vrm1
    );
  }
}

/// Merge one call (`blk-edge-p = nil`) or intra-function block edge (`blk-edge-p = t`) into `(nplen nprng chg)`.
/// `self-id` (`x := x`) is ONLY permitted on intra-function block edges (never across distinct functions!).
[[nodiscard]] AlVal xa_air_ipa_lr_merge_call(auto tgt, auto blk_edge_p, auto args, auto ps, int64_t idx, auto lm, auto vrm, auto nplen, auto nprng, auto widen_p, auto chg) {
  if (al_is_null(ps)) {
    return al_list(nplen, nprng, chg);
  } else {
    const auto p = al_head(ps);
    const auto pn = xa_air_v_param_name(p);
    const auto pty = al_str(xa_air_v_param_type(p));
    const auto pfs = xa_air_v_param_facts(p);
    const auto k = al_cat(tgt, ":", al_str(idx));
    const auto has_a = al_is_pair(args);
    const auto a = al_if(al_truthy(has_a), [&]() { return al_head(args); }, [&]() { return nullptr; });
    const auto self_id = al_and(
      blk_edge_p,
      [&]() -> AlVal {
        return al_and(
          has_a,
          [&]() -> AlVal {
            return (al_eq(xa_air_v_op_tag(a), al_sym("var")) && al_equal(xa_air_v_op_arg1(a), pn));
          }
        );
      }
    );
    const auto old_l = al_get(nplen, k);
    const auto new_l = [&]() -> AlVal {
      if (al_truthy(self_id)) {
        return old_l;
      } else if (al_equal(pty, "val")) {
        return xa_air_ipa_lr_len_meet(
          old_l,
          al_if(al_truthy(has_a), [&]() { return xa_air_ipa_lr_val_len(a, lm); }, [&]() { return al_sym("bot"); })
        );
      } else {
        return al_sym("bot");
      }
    }();
    const auto l_chg = (!(al_equal(old_l, new_l)));
    const auto old_r = al_get(nprng, k);
    const auto new_r = [&]() -> AlVal {
      if (al_truthy(self_id)) {
        return old_r;
      } else if (al_equal(pty, "val") &&
        (al_truthy(blk_edge_p) || al_truthy(xa_air_v_has_fact_p(pfs, "fix")))) {
        return xa_air_ipa_lr_rng_join(
          old_r,
          al_if(al_truthy(has_a), [&]() { return xa_air_ipa_lr_val_rng(a, vrm); }, [&]() { return al_sym("top"); }),
          al_truthy(widen_p)
        );
      } else {
        return al_sym("top");
      }
    }();
    const auto r_chg = (!(al_equal(old_r, new_r)));
    return xa_air_ipa_lr_merge_call(
      tgt,
      blk_edge_p,
      al_if(al_truthy(has_a), [&]() { return al_tail(args); }, [&]() { return nullptr; }),
      al_tail(ps),
      al_fx_add(idx, int64_t{1}),
      lm,
      vrm,
      al_if(al_truthy(l_chg), [&]() { return al_put(nplen, k, new_l); }, [&]() { return nplen; }),
      al_if(al_truthy(r_chg), [&]() { return al_put(nprng, k, new_r); }, [&]() { return nprng; }),
      widen_p,
      al_or(chg, [&]() -> AlVal { return al_or(l_chg, [&]() -> AlVal { return r_chg; }); })
    );
  }
}

/// Merge call arguments into candidate `tgt` and, for a W13-C worker symbol, its checked fallback partner so any
/// later `xa-air-wproof-l-check` demotion cannot invalidate inferred `(len-is K)` or `(range lo hi)` facts.
[[nodiscard]] AlVal xa_air_ipa_lr_merge_site(auto tgt, auto args, auto cands, auto lm, auto vrm, auto nplen, auto nprng, auto widen_p, auto chg) {
  const auto cfn = al_get(cands, tgt);
  const auto mr1 = [&]() -> AlVal {
    if (al_is_null(cfn)) {
      return al_list(nplen, nprng, chg);
    } else {
      return xa_air_ipa_lr_merge_call(
        tgt,
        nullptr,
        args,
        xa_air_fn_params(cfn),
        int64_t{0},
        lm,
        vrm,
        nplen,
        nprng,
        widen_p,
        chg
      );
    }
  }();
  const auto pt = xa_air_wproof_partner(tgt);
  const auto pfn = al_if(al_is_null(pt), [&]() { return nullptr; }, [&]() { return al_get(cands, pt); });
  if (al_is_null(pfn)) {
    return mr1;
  } else {
    return xa_air_ipa_lr_merge_call(
      pt,
      nullptr,
      args,
      xa_air_fn_params(pfn),
      int64_t{0},
      lm,
      vrm,
      al_nth(int64_t{0}, mr1),
      al_nth(int64_t{1}, mr1),
      widen_p,
      al_nth(int64_t{2}, mr1)
    );
  }
}

/// Transfer instructions in one AIR-L block for `(len-is K)` + `(range lo hi)` IPA.
// local
[[nodiscard]] AlVal xa_air_ipa_lr_insts(auto insts, int64_t i, int64_t n, auto valtbl, auto cands, auto lpres, auto rlen_m, auto rrng_m, auto lm, auto rm, auto vrm, auto vbits_m, auto addk_m, auto cmp_m, auto nplen, auto nprng, auto widen_p, auto chg) {
  if (i >= n) {
    return al_list(lm, rm, vrm, vbits_m, addk_m, cmp_m, nplen, nprng, chg);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    const auto dsts = xa_air_inst_dsts(ins);
    const auto one = (al_is_pair(dsts) && al_is_null(al_tail(dsts)));
    const auto d0 = al_if(al_truthy(one), [&]() { return xa_air_v_dst_name(al_head(dsts)); }, [&]() { return nullptr; });
    const auto is_call = ((al_equal(op, "call") || al_equal(op, "call.u")) &&
      al_is_pair(args) &&
      al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym")));
    const auto tgt = al_if(al_truthy(is_call), [&]() { return al_str(xa_air_v_op_arg1(al_head(args))); }, [&]() { return nullptr; });
    const auto cfn = al_if(al_is_null(tgt), [&]() { return nullptr; }, [&]() { return al_get(cands, tgt); });
    const auto mr = al_if(al_is_null(tgt), [&]() { return al_list(nplen, nprng, chg); }, [&]() { return xa_air_ipa_lr_merge_site(tgt, al_tail(args), cands, lm, vrm, nplen, nprng, widen_p, chg); });
    const auto lm1 = [&]() -> AlVal {
      if (!al_truthy(one)) {
        return lm;
      } else if (al_equal(op, "call.rt") &&
        al_is_pair(args) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym"))) {
        const auto rtn = al_str(xa_air_v_op_arg1(al_head(args)));
        if (al_truthy(xa_air_ipa_lr_make_rt_p(rtn)) && al_is_pair(al_tail(args))) {
          const auto nr = xa_air_ipa_lr_val_rng(al_nth(int64_t{1}, args), vrm);
          if (al_is_pair(nr) &&
            (!al_is_null(al_head(nr))) &&
            (!al_is_null(al_tail(nr))) &&
            (al_head(nr) == al_tail(nr)) &&
            (al_head(nr) >= int64_t{0}) &&
            (al_head(nr) <= int64_t{1048576})) {
            return al_put(lm, d0, al_cons(al_sym("len"), al_head(nr)));
          } else {
            return lm;
          }
        } else if (al_truthy(xa_air_ipa_lr_set_rt_p(rtn)) && al_is_pair(al_tail(args))) {
          const auto lv = xa_air_ipa_lr_val_len(al_nth(int64_t{1}, args), lm);
          if (al_eq(lv, al_sym("top")) || (al_is_pair(lv) && al_eq(al_head(lv), al_sym("len")))) {
            return al_put(lm, d0, lv);
          } else {
            return lm;
          }
        } else {
          return lm;
        }
      } else if (al_equal(op, "h.refine") && al_is_pair(args)) {
        const auto lv = xa_air_ipa_lr_val_len(al_head(args), lm);
        if (al_eq(lv, al_sym("top")) || (al_is_pair(lv) && al_eq(al_head(lv), al_sym("len")))) {
          return al_put(lm, d0, lv);
        } else {
          return lm;
        }
      } else if ((!al_is_null(tgt)) && al_has(lpres, tgt) && al_is_pair(al_tail(args))) {
        const auto lv = xa_air_ipa_lr_val_len(al_nth(int64_t{1}, args), lm);
        if (al_eq(lv, al_sym("top")) || (al_is_pair(lv) && al_eq(al_head(lv), al_sym("len")))) {
          return al_put(lm, d0, lv);
        } else {
          return lm;
        }
      } else if (!al_is_null(cfn)) {
        const auto rl = al_get(rlen_m, tgt);
        if (al_is_null(rl) || al_eq(rl, al_sym("top"))) {
          return al_put(lm, d0, al_sym("top"));
        } else if (al_is_pair(rl) && al_eq(al_head(rl), al_sym("len"))) {
          return al_put(lm, d0, rl);
        } else {
          return lm;
        }
      } else {
        return lm;
      }
    }();
    const auto vrm1 = [&]() -> AlVal {
      if (!al_truthy(one)) {
        return vrm;
      } else if (al_equal(op, "h.const") &&
        al_is_pair(args) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-i"))) {
        const auto k = xa_air_v_op_arg1(al_head(args));
        if (al_is_int(k) &&
          (!al_is_f64(k)) &&
          (k >= int64_t{-1152921504606846976LL}) &&
          (k <= int64_t{1152921504606846975LL})) {
          return al_put(vrm, d0, al_cons(k, k));
        } else {
          return vrm;
        }
      } else if (al_equal(op, "l.fix.word") && al_is_pair(args)) {
        const auto ir = xa_air_ipa_lr_i64_rng(al_head(args), rm, addk_m);
        if (al_eq(ir, al_sym("bot"))) {
          return al_put(vrm, d0, al_sym("bot"));
        } else if (al_is_pair(ir)) {
          const auto lo = al_if(al_is_null(al_head(ir)), [&]() { return nullptr; }, [&]() { return xa_air_dp_sar_exact(al_head(ir), int64_t{3}); });
          const auto hi = al_if(al_is_null(al_tail(ir)), [&]() { return nullptr; }, [&]() { return xa_air_dp_sar_exact(al_tail(ir), int64_t{3}); });
          const auto lo1 = [&]() -> AlVal {
            if ((!al_is_null(lo)) &&
              (lo >= int64_t{-1152921504606846976LL}) &&
              (lo <= int64_t{1152921504606846975LL})) {
              return lo;
            } else {
              return nullptr;
            }
          }();
          const auto hi1 = [&]() -> AlVal {
            if ((!al_is_null(hi)) &&
              (hi >= int64_t{-1152921504606846976LL}) &&
              (hi <= int64_t{1152921504606846975LL})) {
              return hi;
            } else {
              return nullptr;
            }
          }();
          if (al_truthy(xa_air_ipa_lr_rng_ok_p(lo1, hi1))) {
            return al_put(vrm, d0, al_cons(lo1, hi1));
          } else {
            return vrm;
          }
        } else {
          return vrm;
        }
      } else if (al_equal(op, "h.refine") && al_is_pair(args)) {
        const auto vr = xa_air_ipa_lr_val_rng(al_head(args), vrm);
        if (al_eq(vr, al_sym("bot")) || al_is_pair(vr)) {
          return al_put(vrm, d0, vr);
        } else {
          return vrm;
        }
      } else if (al_equal(op, "l.select") &&
        al_is_pair(args) &&
        al_is_pair(al_tail(args)) &&
        al_is_pair(al_tail(al_tail(args)))) {
        const auto vr = xa_air_ipa_lr_rng_join(
          xa_air_ipa_lr_val_rng(al_nth(int64_t{1}, args), vrm),
          xa_air_ipa_lr_val_rng(al_nth(int64_t{2}, args), vrm),
          false
        );
        if (al_eq(vr, al_sym("bot")) || al_is_pair(vr)) {
          return al_put(vrm, d0, vr);
        } else {
          return vrm;
        }
      } else if (!al_is_null(cfn)) {
        const auto rr = al_get(rrng_m, tgt);
        if (al_is_null(rr) || al_eq(rr, al_sym("bot"))) {
          return al_put(vrm, d0, al_sym("bot"));
        } else if (al_is_pair(rr)) {
          return al_put(vrm, d0, rr);
        } else {
          return vrm;
        }
      } else {
        return vrm;
      }
    }();
    const auto vbits1 = [&]() -> AlVal {
      if (al_truthy(one) &&
        al_equal(op, "l.val.bits") &&
        al_is_pair(args) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var")) &&
        al_truthy(xa_air_v_has_fact_p(xa_air_v_val_facts(xa_air_v_op_arg1(al_head(args)), valtbl), "fix"))) {
        return al_put(vbits_m, d0, xa_air_v_op_arg1(al_head(args)));
      } else {
        return vbits_m;
      }
    }();
    const auto addk1 = [&]() -> AlVal {
      if (al_truthy(one) &&
        (al_equal(op, "l.add") || al_equal(op, "l.sub")) &&
        al_is_pair(args) &&
        al_is_pair(al_tail(args))) {
        const auto a0 = al_nth(int64_t{0}, args);
        const auto a1 = al_nth(int64_t{1}, args);
        if (al_eq(xa_air_v_op_tag(a0), al_sym("var")) &&
          al_eq(xa_air_v_op_tag(a1), al_sym("imm-i")) &&
          al_is_int(xa_air_v_op_arg1(a1)) &&
          (!al_is_f64(xa_air_v_op_arg1(a1)))) {
          const auto k = xa_air_v_op_arg1(a1);
          return al_put(addk_m, d0, al_cons(xa_air_v_op_arg1(a0), al_if(al_equal(op, "l.add"), [&]() { return k; }, [&]() { return (int64_t{0} - k); })));
        } else if (al_equal(op, "l.add") &&
          al_eq(xa_air_v_op_tag(a1), al_sym("var")) &&
          al_eq(xa_air_v_op_tag(a0), al_sym("imm-i")) &&
          al_is_int(xa_air_v_op_arg1(a0)) &&
          (!al_is_f64(xa_air_v_op_arg1(a0)))) {
          return al_put(addk_m, d0, al_cons(xa_air_v_op_arg1(a1), xa_air_v_op_arg1(a0)));
        } else {
          return addk_m;
        }
      } else {
        return addk_m;
      }
    }();
    const auto rm1 = [&]() -> AlVal {
      if (!al_truthy(one)) {
        return rm;
      } else if (al_equal(op, "l.val.bits") && al_is_pair(args)) {
        const auto vr = xa_air_ipa_lr_val_rng(al_head(args), vrm1);
        if (al_eq(vr, al_sym("bot"))) {
          return al_put(rm, d0, al_sym("bot"));
        } else if (al_is_pair(vr)) {
          const auto lo = al_if(al_is_null(al_head(vr)), [&]() { return nullptr; }, [&]() { return (al_head(vr) * int64_t{8}); });
          const auto hi = al_if(al_is_null(al_tail(vr)), [&]() { return nullptr; }, [&]() { return (al_tail(vr) * int64_t{8}); });
          if (al_truthy(xa_air_ipa_lr_rng_ok_p(lo, hi))) {
            return al_put(rm, d0, al_cons(lo, hi));
          } else {
            return rm;
          }
        } else {
          return rm;
        }
      } else {
        return xa_air_ipa_lr_i64_op(d0, op, args, valtbl, lm1, rm, addk_m);
      }
    }();
    const auto cmp1 = [&]() -> AlVal {
      if (al_truthy(one) &&
        al_is_pair(args) &&
        al_is_pair(al_tail(args)) &&
        (al_equal(op, "l.lt") ||
          al_equal(op, "l.le") ||
          al_equal(op, "l.gt") ||
          al_equal(op, "l.ge") ||
          al_equal(op, "l.eq") ||
          al_equal(op, "l.ne"))) {
        return al_put(cmp_m, d0, al_list(op, al_nth(int64_t{0}, args), al_nth(int64_t{1}, args)));
      } else {
        return cmp_m;
      }
    }();
    return xa_air_ipa_lr_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      valtbl,
      cands,
      lpres,
      rlen_m,
      rrng_m,
      lm1,
      rm1,
      vrm1,
      vbits1,
      addk1,
      cmp1,
      al_nth(int64_t{0}, mr),
      al_nth(int64_t{1}, mr),
      widen_p,
      al_nth(int64_t{2}, mr)
    );
  }
}

/// Interval transfer for one `i64`-producing AIR-L instruction (load len, bitops, shifts, add/sub, sext/zext, select).
// local
[[nodiscard]] AlVal xa_air_ipa_lr_i64_op(auto d0, auto op, auto args, auto valtbl, auto lm1, auto rm, auto addk_m) {
  if (al_equal(op, "l.load") &&
    (xa_list_len(args) == int64_t{3}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("imm-type")) &&
    al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, args))), "i64") &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, args)), al_sym("imm-i"))) {
    const auto off = xa_air_v_op_arg1(al_nth(int64_t{2}, args));
    if (off == int64_t{3}) {
      const auto lv = xa_air_ipa_lr_val_len(al_nth(int64_t{1}, args), lm1);
      if (al_eq(lv, al_sym("top"))) {
        return al_put(rm, d0, al_sym("bot"));
      } else if (al_is_pair(lv) && al_eq(al_head(lv), al_sym("len"))) {
        return al_put(rm, d0, al_cons(al_tail(lv), al_tail(lv)));
      } else if (al_truthy(xa_air_opt_licm_vec_len_args_p(args, valtbl))) {
        return al_put(rm, d0, al_cons(int64_t{0}, int64_t{1152921504606846975LL}));
      } else {
        return rm;
      }
    } else if ((off == int64_t{6}) && al_truthy(xa_air_opt_licm_vec_len_args_p(args, valtbl))) {
      return al_put(rm, d0, al_cons(int64_t{0}, int64_t{1152921504606846975LL}));
    } else {
      return rm;
    }
  } else if (al_equal(op, "l.ctz") || al_equal(op, "l.clz") || al_equal(op, "l.popcnt")) {
    return al_put(rm, d0, al_cons(int64_t{0}, int64_t{64}));
  } else if (al_equal(op, "l.sext") || al_equal(op, "l.zext")) {
    const auto s = al_if((al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type"))), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return al_head(args); });
    const auto sty = al_if(al_is_null(s), [&]() { return ""; }, [&]() { return al_str(xa_air_v_op_type(s, valtbl)); });
    const auto sp = al_equal(op, "l.sext");
    if ((!al_truthy(sp)) && al_equal(sty, "b1")) {
      return al_put(rm, d0, al_cons(int64_t{0}, int64_t{1}));
    } else if (al_equal(sty, "i8")) {
      return al_put(rm, d0, al_if(al_truthy(sp), [&]() { return al_cons(int64_t{-128}, int64_t{127}); }, [&]() { return al_cons(int64_t{0}, int64_t{255}); }));
    } else if (al_equal(sty, "i16")) {
      return al_put(rm, d0, al_if(al_truthy(sp), [&]() { return al_cons(int64_t{-32768}, int64_t{32767}); }, [&]() { return al_cons(int64_t{0}, int64_t{65535}); }));
    } else if (al_equal(sty, "i32")) {
      return al_put(rm, d0, al_if(al_truthy(sp), [&]() { return al_cons(int64_t{-2147483648}, int64_t{2147483647}); }, [&]() { return al_cons(int64_t{0}, int64_t{4294967295LL}); }));
    } else {
      return rm;
    }
  } else if (al_equal(op, "l.and") && al_is_pair(args) && al_is_pair(al_tail(args))) {
    const auto a0 = al_nth(int64_t{0}, args);
    const auto a1 = al_nth(int64_t{1}, args);
    const auto r0 = xa_air_ipa_lr_i64_rng(a0, rm, addk_m);
    const auto r1 = xa_air_ipa_lr_i64_rng(a1, rm, addk_m);
    const auto k = [&]() -> AlVal {
      if (al_eq(xa_air_v_op_tag(a1), al_sym("imm-i")) &&
        al_truthy(xa_air_opt_kb_word_p(xa_air_v_op_arg1(a1))) &&
        (xa_air_v_op_arg1(a1) >= int64_t{0})) {
        return xa_air_v_op_arg1(a1);
      } else if (al_eq(xa_air_v_op_tag(a0), al_sym("imm-i")) &&
        al_truthy(xa_air_opt_kb_word_p(xa_air_v_op_arg1(a0))) &&
        (xa_air_v_op_arg1(a0) >= int64_t{0})) {
        return xa_air_v_op_arg1(a0);
      } else {
        return nullptr;
      }
    }();
    const auto nn0 = (al_is_pair(r0) && (!al_is_null(al_head(r0))) && (al_head(r0) >= int64_t{0}));
    const auto nn1 = (al_is_pair(r1) && (!al_is_null(al_head(r1))) && (al_head(r1) >= int64_t{0}));
    const auto nhi = [&]() -> AlVal {
      if ((!al_is_null(k)) && al_truthy(nn0) && (!al_is_null(al_tail(r0)))) {
        if (al_tail(r0) < k) {
          return al_tail(r0);
        } else {
          return k;
        }
      } else if ((!al_is_null(k)) && al_truthy(nn1) && (!al_is_null(al_tail(r1)))) {
        if (al_tail(r1) < k) {
          return al_tail(r1);
        } else {
          return k;
        }
      } else if (!al_is_null(k)) {
        return k;
      } else if (al_truthy(nn0) && (!al_is_null(al_tail(r0)))) {
        return al_tail(r0);
      } else if (al_truthy(nn1) && (!al_is_null(al_tail(r1)))) {
        return al_tail(r1);
      } else {
        return nullptr;
      }
    }();
    if ((!al_is_null(nhi)) || al_truthy(nn0) || al_truthy(nn1)) {
      return al_put(rm, d0, al_cons(int64_t{0}, nhi));
    } else {
      return rm;
    }
  } else if (al_equal(op, "l.sar") &&
    al_is_pair(args) &&
    al_is_pair(al_tail(args)) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("imm-i")) &&
    al_truthy(xa_air_opt_kb_word_p(xa_air_v_op_arg1(al_nth(int64_t{1}, args))))) {
    const auto ra = xa_air_ipa_lr_i64_rng(al_nth(int64_t{0}, args), rm, addk_m);
    const auto k = xa_air_opt_kb_shcount(xa_air_v_op_arg1(al_nth(int64_t{1}, args)));
    if (al_eq(ra, al_sym("bot"))) {
      return al_put(rm, d0, al_sym("bot"));
    } else if (al_is_pair(ra)) {
      const auto lo0 = al_if(al_is_null(al_head(ra)), [&]() { return nullptr; }, [&]() { return xa_air_dp_sar_exact(al_head(ra), k); });
      const auto hi0 = al_if(al_is_null(al_tail(ra)), [&]() { return nullptr; }, [&]() { return xa_air_dp_sar_exact(al_tail(ra), k); });
      if (al_truthy(xa_air_ipa_lr_rng_ok_p(lo0, hi0))) {
        return al_put(rm, d0, al_cons(lo0, hi0));
      } else {
        return rm;
      }
    } else {
      return rm;
    }
  } else if (al_equal(op, "l.shl") &&
    al_is_pair(args) &&
    al_is_pair(al_tail(args)) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("imm-i")) &&
    (xa_air_v_op_arg1(al_nth(int64_t{1}, args)) == int64_t{3})) {
    const auto ra = xa_air_ipa_lr_i64_rng(al_nth(int64_t{0}, args), rm, addk_m);
    if (al_eq(ra, al_sym("bot"))) {
      return al_put(rm, d0, al_sym("bot"));
    } else if (al_is_pair(ra) && (!al_is_null(al_head(ra))) && (!al_is_null(al_tail(ra)))) {
      const auto lo0 = (al_head(ra) * int64_t{8});
      const auto hi0 = (al_tail(ra) * int64_t{8});
      if ((lo0 >= int64_t{-9223372036854775807LL-1}) && (hi0 <= int64_t{9223372036854775807LL})) {
        return al_put(rm, d0, al_cons(lo0, hi0));
      } else {
        return rm;
      }
    } else {
      return rm;
    }
  } else if ((al_equal(op, "l.add") || al_equal(op, "l.sub")) &&
    al_is_pair(args) &&
    al_is_pair(al_tail(args))) {
    const auto ra = xa_air_ipa_lr_i64_rng(al_nth(int64_t{0}, args), rm, addk_m);
    const auto rb = xa_air_ipa_lr_i64_rng(al_nth(int64_t{1}, args), rm, addk_m);
    if (al_eq(ra, al_sym("bot")) || al_eq(rb, al_sym("bot"))) {
      return al_put(rm, d0, al_sym("bot"));
    } else if (al_is_pair(ra) &&
      al_is_pair(rb) &&
      (!al_is_null(al_head(ra))) &&
      (!al_is_null(al_tail(ra))) &&
      (!al_is_null(al_head(rb))) &&
      (!al_is_null(al_tail(rb)))) {
      const auto sub_p = al_equal(op, "l.sub");
      const auto lo0 = al_if(al_truthy(sub_p), [&]() { return (al_head(ra) - al_tail(rb)); }, [&]() { return (al_head(ra) + al_head(rb)); });
      const auto hi0 = al_if(al_truthy(sub_p), [&]() { return (al_tail(ra) - al_head(rb)); }, [&]() { return (al_tail(ra) + al_tail(rb)); });
      if ((lo0 >= int64_t{-9223372036854775807LL-1}) && (hi0 <= int64_t{9223372036854775807LL})) {
        return al_put(rm, d0, al_cons(lo0, hi0));
      } else {
        return rm;
      }
    } else {
      return rm;
    }
  } else if (al_equal(op, "l.select") &&
    al_is_pair(args) &&
    al_is_pair(al_tail(args)) &&
    al_is_pair(al_tail(al_tail(args)))) {
    const auto r = xa_air_ipa_lr_rng_join(
      xa_air_ipa_lr_i64_rng(al_nth(int64_t{1}, args), rm, addk_m),
      xa_air_ipa_lr_i64_rng(al_nth(int64_t{2}, args), rm, addk_m),
      false
    );
    if (al_eq(r, al_sym("bot")) || al_is_pair(r)) {
      return al_put(rm, d0, r);
    } else {
      return rm;
    }
  } else {
    return rm;
  }
}

/// Merge outgoing edge args into block-entry maps `(nplen nprng blen brng)` and per-block predecessor state `pred-st`.
/// Back-edges to block 0 (entry-block loop headers!) merge into `nplen`/`nprng` so entry params soundly include loop values.
// local
[[nodiscard]] AlVal xa_air_ipa_lr_push_edge(auto nm, auto tref, auto blkidx, auto blks, auto lm, auto rm, auto vrm, auto vbits_m, auto addk_m, auto nplen, auto nprng, auto blen, auto brng, auto pred_st, auto widen_p, auto chg) {
  const auto tbn = al_str(xa_air_v_op_arg1(tref));
  const auto tbi = al_get(blkidx, tbn);
  const auto targs = al_nth(int64_t{2}, tref);
  if (al_is_null(tbi)) {
    return al_list(nplen, nprng, blen, brng, pred_st, chg);
  } else if (tbi == int64_t{0}) {
    const auto bps = xa_air_blk_params(al_at_c<0>(blks));
    const auto mr = xa_air_ipa_lr_merge_call(
      nm,
      true,
      targs,
      bps,
      int64_t{0},
      lm,
      vrm,
      nplen,
      nprng,
      widen_p,
      chg
    );
    return al_list(
      al_nth(int64_t{0}, mr),
      al_nth(int64_t{1}, mr),
      blen,
      brng,
      al_put(pred_st, int64_t{0}, al_sym("multi")),
      al_nth(int64_t{2}, mr)
    );
  } else {
    const auto tblk = al_vec_ref(blks, tbi);
    const auto bps = xa_air_blk_params(tblk);
    const auto mr = [&]() -> AlVal {
      if (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(tblk), "handler"))) {
        return al_list(blen, brng, chg);
      } else {
        return xa_air_ipa_lr_merge_call(
          al_cat(nm, ":", tbn),
          true,
          targs,
          bps,
          int64_t{0},
          lm,
          vrm,
          blen,
          brng,
          widen_p,
          chg
        );
      }
    }();
    const auto ps1 = [&]() -> AlVal {
      const auto old = al_get(pred_st, tbi);
      if (al_is_null(old)) {
        return al_put(pred_st, tbi, al_list(lm, rm, vrm, vbits_m, addk_m));
      } else {
        return al_put(pred_st, tbi, al_sym("multi"));
      }
    }();
    return al_list(
      nplen,
      nprng,
      al_nth(int64_t{0}, mr),
      al_nth(int64_t{1}, mr),
      ps1,
      al_nth(int64_t{2}, mr)
    );
  }
}

/// Push all switch target edges in `ops` into `(nplen nprng blen brng pred-st chg)`.
// local
[[nodiscard]] AlVal xa_air_ipa_lr_push_sw(auto nm, auto ops, auto blkidx, auto blks, auto lm, auto rm, auto vrm, auto vbits_m, auto addk_m, auto nplen, auto nprng, auto blen, auto brng, auto pred_st, auto widen_p, auto chg) {
  if (al_is_null(ops)) {
    return al_list(nplen, nprng, blen, brng, pred_st, chg);
  } else {
    const auto op = al_head(ops);
    const auto tg = xa_air_v_op_tag(op);
    if (al_eq(tg, al_sym("blk-ref"))) {
      const auto e = xa_air_ipa_lr_push_edge(
        nm,
        op,
        blkidx,
        blks,
        lm,
        rm,
        vrm,
        vbits_m,
        addk_m,
        nplen,
        nprng,
        blen,
        brng,
        pred_st,
        widen_p,
        chg
      );
      return xa_air_ipa_lr_push_sw(
        nm,
        al_tail(ops),
        blkidx,
        blks,
        lm,
        rm,
        vrm,
        vbits_m,
        addk_m,
        al_nth(int64_t{0}, e),
        al_nth(int64_t{1}, e),
        al_nth(int64_t{2}, e),
        al_nth(int64_t{3}, e),
        al_nth(int64_t{4}, e),
        widen_p,
        al_nth(int64_t{5}, e)
      );
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      return xa_air_ipa_lr_push_sw(
        nm,
        al_cons(al_nth(int64_t{2}, op), al_tail(ops)),
        blkidx,
        blks,
        lm,
        rm,
        vrm,
        vbits_m,
        addk_m,
        nplen,
        nprng,
        blen,
        brng,
        pred_st,
        widen_p,
        chg
      );
    } else {
      return xa_air_ipa_lr_push_sw(
        nm,
        al_tail(ops),
        blkidx,
        blks,
        lm,
        rm,
        vrm,
        vbits_m,
        addk_m,
        nplen,
        nprng,
        blen,
        brng,
        pred_st,
        widen_p,
        chg
      );
    }
  }
}

/// Mark any target block `tbi` with `rpo-pos(b) >= rpo-pos(tbi)` as a back-edge target in `be-m`.
// local
[[nodiscard]] AlVal xa_air_ipa_lr_be_ops(auto ops, int64_t b_pos, auto blkidx, auto rpo_pos, auto be_m) {
  if (al_is_null(ops)) {
    return be_m;
  } else {
    const auto op = al_head(ops);
    const auto tg = xa_air_v_op_tag(op);
    if (al_eq(tg, al_sym("blk-ref"))) {
      const auto tbi = al_get(blkidx, al_str(xa_air_v_op_arg1(op)));
      const auto tpos = al_if(al_is_null(tbi), [&]() { return nullptr; }, [&]() { return al_get(rpo_pos, tbi); });
      return xa_air_ipa_lr_be_ops(
        al_tail(ops),
        b_pos,
        blkidx,
        rpo_pos,
        al_if(((!al_is_null(tpos)) && (b_pos >= tpos)), [&]() { return al_put(be_m, tbi, true); }, [&]() { return be_m; })
      );
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      return xa_air_ipa_lr_be_ops(
        al_cons(al_nth(int64_t{2}, op), al_tail(ops)),
        b_pos,
        blkidx,
        rpo_pos,
        be_m
      );
    } else {
      return xa_air_ipa_lr_be_ops(al_tail(ops), b_pos, blkidx, rpo_pos, be_m);
    }
  }
}

/// Collect exact set of back-edge target block IDs in `blks` from RPO numbering (never trusting `loop-header` attrs).
// local
[[nodiscard]] AlVal xa_air_ipa_lr_be_scan(auto rpo, auto blks, auto blkidx, auto rpo_pos, auto be_m) {
  if (al_is_null(rpo)) {
    return be_m;
  } else {
    const auto b = al_head(rpo);
    const auto tm = xa_air_blk_term(al_vec_ref(blks, b));
    const auto bpos = al_get(rpo_pos, b);
    return xa_air_ipa_lr_be_scan(
      al_tail(rpo),
      blks,
      blkidx,
      rpo_pos,
      al_if((al_is_null(tm) || al_is_null(bpos)), [&]() { return be_m; }, [&]() { return xa_air_ipa_lr_be_ops(xa_air_term_args(tm), bpos, blkidx, rpo_pos, be_m); })
    );
  }
}

/// Transfer one AIR-L function in RPO during one IPA round (inheriting strict-dominator exit state at joins).
/// `pi = (rpo idom be-m inst-tgts)`; back-edge targets load frozen `blen`/`brng`, and handler/`inst-tgts` blocks stay top/bot.
// local
[[nodiscard]] AlVal xa_air_ipa_lr_fn_rpo(auto fn, auto rpo, auto pi, auto cands, auto lpres, auto plen, auto rlen, auto blen, auto prng, auto brng, auto rrng, auto pred_st, auto exit_st, auto nplen, auto nrlen, auto nblen, auto nprng, auto nbrng, auto nrrng, auto widen_p, auto chg) {
  if (al_is_null(rpo)) {
    return al_list(nplen, nrlen, nblen, nprng, nbrng, nrrng, chg);
  } else {
    const auto b = al_head(rpo);
    const auto nm = al_str(xa_air_fn_name(fn));
    const auto blks = xa_air_fn_blocks(fn);
    const auto blk = al_vec_ref(blks, b);
    const auto blkidx = xa_air_fn_blkidx(fn);
    const auto idom = al_nth(int64_t{1}, pi);
    const auto be_m = al_nth(int64_t{2}, pi);
    const auto inst_tgts = al_nth(int64_t{3}, pi);
    const auto bn = al_str(xa_air_blk_name(blk));
    const auto pst0 = al_get(pred_st, b);
    const auto is_be = al_has(be_m, b);
    const auto is_hnd = al_or(
      xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"),
      [&]() -> AlVal {
        return al_has(inst_tgts, bn);
      }
    );
    const auto pst = [&]() -> AlVal {
      if (al_truthy(is_hnd)) {
        return nullptr;
      } else if ((!al_truthy(is_be)) && al_is_pair(pst0)) {
        return pst0;
      } else if (b > int64_t{0}) {
        const auto d = al_get(idom, b);
        if (al_is_null(d)) {
          return nullptr;
        } else {
          return al_get(exit_st, d);
        }
      } else {
        return nullptr;
      }
    }();
    const auto lm0 = al_if(al_is_pair(pst), [&]() { return al_nth(int64_t{0}, pst); }, [&]() { return AlMap{}; });
    const auto rm0 = al_if(al_is_pair(pst), [&]() { return al_nth(int64_t{1}, pst); }, [&]() { return AlMap{}; });
    const auto vrm0 = al_if(al_is_pair(pst), [&]() { return al_nth(int64_t{2}, pst); }, [&]() { return AlMap{}; });
    const auto vb0 = al_if(al_is_pair(pst), [&]() { return al_nth(int64_t{3}, pst); }, [&]() { return AlMap{}; });
    const auto ak0 = al_if(al_is_pair(pst), [&]() { return al_nth(int64_t{4}, pst); }, [&]() { return AlMap{}; });
    const auto bpr = [&]() -> AlVal {
      if (b == int64_t{0}) {
        return xa_air_ipa_lr_load_entry(
          nm,
          (al_has(cands, nm) && (!al_truthy(is_hnd))),
          xa_air_blk_params(blk),
          int64_t{0},
          plen,
          prng,
          lm0,
          vrm0
        );
      } else if (al_truthy(is_be)) {
        return xa_air_ipa_lr_load_bp(
          al_cat(nm, ":", al_cat(bn, ":")),
          is_hnd,
          xa_air_blk_params(blk),
          int64_t{0},
          blen,
          brng,
          lm0,
          vrm0
        );
      } else {
        return xa_air_ipa_lr_load_bp(
          al_cat(nm, ":", al_cat(bn, ":")),
          is_hnd,
          xa_air_blk_params(blk),
          int64_t{0},
          nblen,
          nbrng,
          lm0,
          vrm0
        );
      }
    }();
    const auto insts = xa_air_blk_insts(blk);
    const auto ir = xa_air_ipa_lr_insts(
      insts,
      int64_t{0},
      al_len(insts),
      xa_air_fn_valtbl(fn),
      cands,
      lpres,
      rlen,
      rrng,
      al_head(bpr),
      rm0,
      al_tail(bpr),
      vb0,
      ak0,
      AlMap{},
      nplen,
      nprng,
      widen_p,
      chg
    );
    const auto lm1 = al_nth(int64_t{0}, ir);
    const auto rm1 = al_nth(int64_t{1}, ir);
    const auto vrm1 = al_nth(int64_t{2}, ir);
    const auto vb1 = al_nth(int64_t{3}, ir);
    const auto ak1 = al_nth(int64_t{4}, ir);
    const auto cm1 = al_nth(int64_t{5}, ir);
    const auto np1 = al_nth(int64_t{6}, ir);
    const auto npr1 = al_nth(int64_t{7}, ir);
    const auto ch1 = al_nth(int64_t{8}, ir);
    const auto ex1 = al_put(exit_st, b, al_list(lm1, rm1, vrm1, vb1, ak1));
    const auto tm = xa_air_blk_term(blk);
    const auto top = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
    const auto targs = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
    if (al_equal(top, "br") &&
      al_is_pair(targs) &&
      al_is_pair(al_tail(targs)) &&
      al_is_pair(al_tail(al_tail(targs)))) {
      const auto cop = al_nth(int64_t{0}, targs);
      const auto ci = al_if(al_eq(xa_air_v_op_tag(cop), al_sym("var")), [&]() { return al_get(cm1, xa_air_v_op_arg1(cop)); }, [&]() { return nullptr; });
      const auto pt = xa_air_ipa_lr_sync_vrm(ci, xa_air_ipa_lr_edge_rm(ci, true, rm1, ak1), vb1, vrm1);
      const auto pf = xa_air_ipa_lr_sync_vrm(ci, xa_air_ipa_lr_edge_rm(ci, nullptr, rm1, ak1), vb1, vrm1);
      const auto e1 = xa_air_ipa_lr_push_edge(
        nm,
        al_nth(int64_t{1}, targs),
        blkidx,
        blks,
        lm1,
        al_head(pt),
        al_tail(pt),
        vb1,
        ak1,
        np1,
        npr1,
        nblen,
        nbrng,
        pred_st,
        widen_p,
        ch1
      );
      const auto e2 = xa_air_ipa_lr_push_edge(
        nm,
        al_nth(int64_t{2}, targs),
        blkidx,
        blks,
        lm1,
        al_head(pf),
        al_tail(pf),
        vb1,
        ak1,
        al_nth(int64_t{0}, e1),
        al_nth(int64_t{1}, e1),
        al_nth(int64_t{2}, e1),
        al_nth(int64_t{3}, e1),
        al_nth(int64_t{4}, e1),
        widen_p,
        al_nth(int64_t{5}, e1)
      );
      return xa_air_ipa_lr_fn_rpo(
        fn,
        al_tail(rpo),
        pi,
        cands,
        lpres,
        plen,
        rlen,
        blen,
        prng,
        brng,
        rrng,
        al_nth(int64_t{4}, e2),
        ex1,
        al_nth(int64_t{0}, e2),
        nrlen,
        al_nth(int64_t{2}, e2),
        al_nth(int64_t{1}, e2),
        al_nth(int64_t{3}, e2),
        nrrng,
        widen_p,
        al_nth(int64_t{5}, e2)
      );
    } else if (al_equal(top, "jump") && al_is_pair(targs)) {
      const auto e1 = xa_air_ipa_lr_push_edge(
        nm,
        al_head(targs),
        blkidx,
        blks,
        lm1,
        rm1,
        vrm1,
        vb1,
        ak1,
        np1,
        npr1,
        nblen,
        nbrng,
        pred_st,
        widen_p,
        ch1
      );
      return xa_air_ipa_lr_fn_rpo(
        fn,
        al_tail(rpo),
        pi,
        cands,
        lpres,
        plen,
        rlen,
        blen,
        prng,
        brng,
        rrng,
        al_nth(int64_t{4}, e1),
        ex1,
        al_nth(int64_t{0}, e1),
        nrlen,
        al_nth(int64_t{2}, e1),
        al_nth(int64_t{1}, e1),
        al_nth(int64_t{3}, e1),
        nrrng,
        widen_p,
        al_nth(int64_t{5}, e1)
      );
    } else if (al_equal(top, "switch")) {
      const auto e1 = xa_air_ipa_lr_push_sw(
        nm,
        targs,
        blkidx,
        blks,
        lm1,
        rm1,
        vrm1,
        vb1,
        ak1,
        np1,
        npr1,
        nblen,
        nbrng,
        pred_st,
        widen_p,
        ch1
      );
      return xa_air_ipa_lr_fn_rpo(
        fn,
        al_tail(rpo),
        pi,
        cands,
        lpres,
        plen,
        rlen,
        blen,
        prng,
        brng,
        rrng,
        al_nth(int64_t{4}, e1),
        ex1,
        al_nth(int64_t{0}, e1),
        nrlen,
        al_nth(int64_t{2}, e1),
        al_nth(int64_t{1}, e1),
        al_nth(int64_t{3}, e1),
        nrrng,
        widen_p,
        al_nth(int64_t{5}, e1)
      );
    } else if ((al_equal(top, "tailcall") || al_equal(top, "tailcall.u")) &&
      al_is_pair(targs) &&
      al_eq(xa_air_v_op_tag(al_head(targs)), al_sym("imm-sym"))) {
      const auto tgt = al_str(xa_air_v_op_arg1(al_head(targs)));
      const auto cfn = al_get(cands, tgt);
      const auto mr = xa_air_ipa_lr_merge_site(tgt, al_tail(targs), cands, lm1, vrm1, np1, npr1, widen_p, ch1);
      const auto old_rl = al_get(nrlen, nm);
      const auto new_rl = [&]() -> AlVal {
        if (al_has(cands, nm)) {
          return xa_air_ipa_lr_len_meet(
            old_rl,
            al_if(al_is_null(cfn), [&]() { return al_sym("bot"); }, [&]() { return al_get(rlen, tgt); })
          );
        } else {
          return al_sym("bot");
        }
      }();
      const auto rl_chg = (al_has(cands, nm) && (!(al_equal(old_rl, new_rl))));
      const auto old_rr = al_get(nrrng, nm);
      const auto trr = [&]() -> AlVal {
        if (al_is_null(cfn)) {
          return al_sym("top");
        } else {
          const auto v = al_get(rrng, tgt);
          if (al_is_null(v)) {
            return al_sym("bot");
          } else {
            return v;
          }
        }
      }();
      const auto new_rr = al_if(al_has(cands, nm), [&]() { return xa_air_ipa_lr_rng_join(old_rr, trr, al_truthy(widen_p)); }, [&]() { return al_sym("top"); });
      const auto rr_chg = (al_has(cands, nm) && (!(al_equal(old_rr, new_rr))));
      return xa_air_ipa_lr_fn_rpo(
        fn,
        al_tail(rpo),
        pi,
        cands,
        lpres,
        plen,
        rlen,
        blen,
        prng,
        brng,
        rrng,
        pred_st,
        ex1,
        al_nth(int64_t{0}, mr),
        al_if(al_truthy(rl_chg), [&]() { return al_put(nrlen, nm, new_rl); }, [&]() { return nrlen; }),
        nblen,
        al_nth(int64_t{1}, mr),
        nbrng,
        al_if(al_truthy(rr_chg), [&]() { return al_put(nrrng, nm, new_rr); }, [&]() { return nrrng; }),
        widen_p,
        al_or(
          al_nth(int64_t{2}, mr),
          [&]() -> AlVal {
            return al_or(rl_chg, [&]() -> AlVal { return rr_chg; });
          }
        )
      );
    } else if (al_equal(top, "ret")) {
      const auto old_rl = al_get(nrlen, nm);
      const auto ret_l = al_if((al_is_pair(targs) && al_is_null(al_tail(targs))), [&]() { return xa_air_ipa_lr_val_len(al_head(targs), lm1); }, [&]() { return al_sym("bot"); });
      const auto new_rl = al_if(al_has(cands, nm), [&]() { return xa_air_ipa_lr_len_meet(old_rl, ret_l); }, [&]() { return al_sym("bot"); });
      const auto rl_chg = (al_has(cands, nm) && (!(al_equal(old_rl, new_rl))));
      const auto old_rr = al_get(nrrng, nm);
      const auto ret_r = al_if((al_is_pair(targs) && al_is_null(al_tail(targs))), [&]() { return xa_air_ipa_lr_val_rng(al_head(targs), vrm1); }, [&]() { return al_sym("top"); });
      const auto new_rr = al_if(al_has(cands, nm), [&]() { return xa_air_ipa_lr_rng_join(old_rr, ret_r, al_truthy(widen_p)); }, [&]() { return al_sym("top"); });
      const auto rr_chg = (al_has(cands, nm) && (!(al_equal(old_rr, new_rr))));
      return xa_air_ipa_lr_fn_rpo(
        fn,
        al_tail(rpo),
        pi,
        cands,
        lpres,
        plen,
        rlen,
        blen,
        prng,
        brng,
        rrng,
        pred_st,
        ex1,
        np1,
        al_if(al_truthy(rl_chg), [&]() { return al_put(nrlen, nm, new_rl); }, [&]() { return nrlen; }),
        nblen,
        npr1,
        nbrng,
        al_if(al_truthy(rr_chg), [&]() { return al_put(nrrng, nm, new_rr); }, [&]() { return nrrng; }),
        widen_p,
        al_or(ch1, [&]() -> AlVal { return al_or(rl_chg, [&]() -> AlVal { return rr_chg; }); })
      );
    } else {
      const auto old_rl = al_get(nrlen, nm);
      const auto bad_r = (al_has(cands, nm) &&
        (!(al_equal(top, "trap") || al_equal(top, "unreachable") || al_equal(top, ""))));
      const auto rl_chg = al_and(bad_r, [&]() -> AlVal { return (!(al_eq(old_rl, al_sym("bot")))); });
      const auto old_rr = al_get(nrrng, nm);
      const auto rr_chg = al_and(bad_r, [&]() -> AlVal { return (!(al_eq(old_rr, al_sym("top")))); });
      return xa_air_ipa_lr_fn_rpo(
        fn,
        al_tail(rpo),
        pi,
        cands,
        lpres,
        plen,
        rlen,
        blen,
        prng,
        brng,
        rrng,
        pred_st,
        ex1,
        np1,
        al_if(al_truthy(rl_chg), [&]() { return al_put(nrlen, nm, al_sym("bot")); }, [&]() { return nrlen; }),
        nblen,
        npr1,
        nbrng,
        al_if(al_truthy(rr_chg), [&]() { return al_put(nrrng, nm, al_sym("top")); }, [&]() { return nrrng; }),
        widen_p,
        al_or(ch1, [&]() -> AlVal { return al_or(rl_chg, [&]() -> AlVal { return rr_chg; }); })
      );
    }
  }
}

/// Build map `fn-name -> (list rpo idom be-m inst-tgts)` once before the AIR-L IPA fixpoint loop.
/// Functions with non-handler `h.case` targets include all body-referenced blocks in `rpo` with empty conservative `idom`.
/// Compute `(fn-name . (list rpo idom be-m inst-tgts))` for one function (pure, order-independent).
// local
[[nodiscard]] AlVal xa_air_ipa_lr_pri_one(auto fn) {
  const auto blks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blks);
  const auto blkidx = xa_air_fn_blkidx(fn);
  if (nb == int64_t{0}) {
    return nullptr;
  } else {
    const auto it = xa_air_dbp_inst_tgts_blks(blks, int64_t{0}, nb, AlMap{});
    const auto has_it = (al_len(it) > int64_t{0});
    const auto nm = al_str(xa_air_fn_name(fn));
    if (nb == int64_t{1}) {
      const auto rpo = al_list(int64_t{0});
      const auto rpos = al_put(AlMap{}, int64_t{0}, int64_t{0});
      return al_cons(nm, al_list(
        rpo,
        al_put(AlMap{}, int64_t{0}, int64_t{0}),
        xa_air_ipa_lr_be_scan(rpo, blks, blkidx, rpos, AlMap{}),
        it
      ));
    } else if (al_truthy(has_it) && (!(al_truthy(xa_air_opt_has_handler_p(blks, int64_t{0}, nb))))) {
      const auto rpo = al_head(xa_air_opt_blks_rpo_opt(blks, blkidx, true));
      const auto rpos = xa_air_opt_build_rpo_num(rpo, int64_t{0}, AlMap{});
      return al_cons(nm, al_list(rpo, AlMap{}, xa_air_ipa_lr_be_scan(rpo, blks, blkidx, rpos, AlMap{}), it));
    } else {
      const auto pri = xa_air_opt_blks_pri(blks, blkidx);
      const auto rpo = al_nth(int64_t{1}, pri);
      const auto rpos = xa_air_opt_build_rpo_num(rpo, int64_t{0}, AlMap{});
      return al_cons(nm, al_list(
        rpo,
        al_nth(int64_t{2}, pri),
        xa_air_ipa_lr_be_scan(rpo, blks, blkidx, rpos, AlMap{}),
        it
      ));
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_ipa_lr_pris_put(std::vector<AlVal> v, int64_t i, int64_t n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto p = al_vec_ref(v, i);
    return xa_air_ipa_lr_pris_put(
      v,
      al_fx_add(i, int64_t{1}),
      n,
      al_if(al_is_null(p), [&]() { return acc; }, [&]() { return al_put(acc, al_head(p), al_tail(p)); })
    );
  }
}

[[nodiscard]] AlVal xa_air_ipa_lr_pris(auto fns, auto acc) {
  if ((al_len(acc) == int64_t{0}) && (xa_list_len(fns) >= int64_t{8})) {
    const auto rv = al_pmap(xa_air_ipa_lr_pri_one, xa_air_list_to_vec(fns));
    return xa_air_ipa_lr_pris_put(rv, int64_t{0}, al_len(rv), AlMap{});
  } else if (al_is_null(fns)) {
    return acc;
  } else {
    const auto p = xa_air_ipa_lr_pri_one(al_head(fns));
    return xa_air_ipa_lr_pris(
      al_tail(fns),
      al_if(al_is_null(p), [&]() { return acc; }, [&]() { return al_put(acc, al_head(p), al_tail(p)); })
    );
  }
}

/// True when no function name in `fns` contains `:` (guarantees first-`:` prefix slicing in `xa-air-ipa-lr-slice-by-fn` is injective).
// local
[[nodiscard]] bool xa_air_ipa_lr_no_colon_fns_p(auto fns) {
  if (al_is_null(fns)) {
    return true;
  } else if (al_string_find(al_str(xa_air_fn_name(al_head(fns))), ":", int64_t{0}) >= int64_t{0}) {
    return false;
  } else {
    return xa_air_ipa_lr_no_colon_fns_p(al_tail(fns));
  }
}

/// Group `nm:bn:idx -> v` entries of `bm` by function-name prefix `nm` (before first `:`) in O(|bm|) once per round,
/// so each parallel `xa-air-ipa-lr-round-one` worker receives its exact seeded `nblen`/`nbrng` slice (100% sequential parity).
// local
[[nodiscard]] AlVal xa_air_ipa_lr_slice_by_fn(auto bm) {
  if (al_len(bm) == int64_t{0}) {
    return AlMap{};
  } else {
    return al_map_fold([=](auto acc, auto k, auto v) -> AlVal {
      const auto s = al_if(al_is_str(k), [&]() { return k; }, [&]() { return al_str(k); });
      const auto p = al_string_find(s, ":", int64_t{0});
      if (p < int64_t{0}) {
        return acc;
      } else {
        const auto fnm = al_sub(s, int64_t{0}, p);
        const auto old = al_get(acc, fnm);
        return al_put(acc, fnm, al_put(al_if(al_is_null(old), [&]() { return AlMap{}; }, [&]() { return old; }), k, v));
      }
    }, AlMap{}, bm);
  }
}

/// Merge one worker's delta length/range maps into `(nplen nrlen nblen nprng nbrng nrrng chg)` deterministically.
// local
[[nodiscard]] AlVal xa_air_ipa_lr_merge_len_m(auto dm, auto acc, auto chg) {
  return al_map_fold([=](auto st, auto k, auto v) -> AlVal {
    const auto m = al_head(st);
    const auto old = al_get(m, k);
    const auto nv = xa_air_ipa_lr_len_meet(old, v);
    if (al_equal(old, nv)) {
      return st;
    } else {
      return al_cons(al_put(m, k, nv), true);
    }
  }, al_cons(acc, chg), dm);
}

// local
[[nodiscard]] AlVal xa_air_ipa_lr_merge_rng_m(auto dm, auto acc, auto widen_p, auto chg) {
  return al_map_fold([=](auto st, auto k, auto v) -> AlVal {
    const auto m = al_head(st);
    const auto old = al_get(m, k);
    const auto nv = xa_air_ipa_lr_rng_join(old, v, al_truthy(widen_p));
    if (al_equal(old, nv)) {
      return st;
    } else {
      return al_cons(al_put(m, k, nv), true);
    }
  }, al_cons(acc, chg), dm);
}

// local
[[nodiscard]] AlVal xa_air_ipa_lr_round_one(auto t0) {
  const auto fn = al_nth(int64_t{0}, t0);
  const auto sh = al_nth(int64_t{1}, t0);
  const auto nm = al_str(xa_air_fn_name(fn));
  const auto pi = al_get(al_nth(int64_t{0}, sh), nm);
  if (al_is_null(pi)) {
    return nullptr;
  } else {
    const auto bl0 = [&]() -> AlVal {
      const auto m = al_get(al_nth(int64_t{10}, sh), nm);
      if (al_is_null(m)) {
        return AlMap{};
      } else {
        return m;
      }
    }();
    const auto br0 = [&]() -> AlVal {
      const auto m = al_get(al_nth(int64_t{11}, sh), nm);
      if (al_is_null(m)) {
        return AlMap{};
      } else {
        return m;
      }
    }();
    return xa_air_ipa_lr_fn_rpo(
      fn,
      al_nth(int64_t{0}, pi),
      pi,
      al_nth(int64_t{1}, sh),
      al_nth(int64_t{2}, sh),
      al_nth(int64_t{3}, sh),
      al_nth(int64_t{4}, sh),
      al_nth(int64_t{5}, sh),
      al_nth(int64_t{6}, sh),
      al_nth(int64_t{7}, sh),
      al_nth(int64_t{8}, sh),
      AlMap{},
      AlMap{},
      AlMap{},
      AlMap{},
      bl0,
      AlMap{},
      br0,
      AlMap{},
      al_nth(int64_t{9}, sh),
      nullptr
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_ipa_lr_round_mk(auto fns, auto sh, auto acc) {
  if (al_is_null(fns)) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    return xa_air_ipa_lr_round_mk(al_tail(fns), sh, al_cons(al_list(al_head(fns), sh), acc));
  }
}

// local
[[nodiscard]] AlVal xa_air_ipa_lr_round_merge(std::vector<AlVal> rv, int64_t i, int64_t n, auto nplen, auto nrlen, auto nblen, auto nprng, auto nbrng, auto nrrng, auto widen_p, auto chg) {
  if (i >= n) {
    return al_list(nplen, nrlen, nblen, nprng, nbrng, nrrng, chg);
  } else {
    const auto r = al_vec_ref(rv, i);
    if (al_is_null(r)) {
      return xa_air_ipa_lr_round_merge(
        rv,
        al_fx_add(i, int64_t{1}),
        n,
        nplen,
        nrlen,
        nblen,
        nprng,
        nbrng,
        nrrng,
        widen_p,
        chg
      );
    } else {
      const auto p1 = xa_air_ipa_lr_merge_len_m(al_nth(int64_t{0}, r), nplen, chg);
      const auto p2 = xa_air_ipa_lr_merge_len_m(al_nth(int64_t{1}, r), nrlen, al_tail(p1));
      const auto p3 = xa_air_ipa_lr_merge_len_m(al_nth(int64_t{2}, r), nblen, al_tail(p2));
      const auto p4 = xa_air_ipa_lr_merge_rng_m(al_nth(int64_t{3}, r), nprng, widen_p, al_tail(p3));
      const auto p5 = xa_air_ipa_lr_merge_rng_m(al_nth(int64_t{4}, r), nbrng, widen_p, al_tail(p4));
      const auto p6 = xa_air_ipa_lr_merge_rng_m(al_nth(int64_t{5}, r), nrrng, widen_p, al_tail(p5));
      return xa_air_ipa_lr_round_merge(
        rv,
        al_fx_add(i, int64_t{1}),
        n,
        al_head(p1),
        al_head(p2),
        al_head(p3),
        al_head(p4),
        al_head(p5),
        al_head(p6),
        widen_p,
        al_tail(p6)
      );
    }
  }
}

/// Sequential fallback loop for `xa-air-ipa-lr-round` (used on widening rounds, < 8 fns, or colon-bearing fn names).
// local
[[nodiscard]] AlVal xa_air_ipa_lr_round_seq(auto fns, auto pris, auto cands, auto lpres, auto plen, auto rlen, auto blen, auto prng, auto brng, auto rrng, auto nplen, auto nrlen, auto nblen, auto nprng, auto nbrng, auto nrrng, auto widen_p, auto chg) {
  if (al_is_null(fns)) {
    return al_list(nplen, nrlen, nblen, nprng, nbrng, nrrng, chg);
  } else {
    const auto fn = al_head(fns);
    const auto nm = al_str(xa_air_fn_name(fn));
    const auto pi = al_get(pris, nm);
    const auto r = [&]() -> AlVal {
      if (al_is_null(pi)) {
        return al_list(nplen, nrlen, nblen, nprng, nbrng, nrrng, chg);
      } else {
        return xa_air_ipa_lr_fn_rpo(
          fn,
          al_nth(int64_t{0}, pi),
          pi,
          cands,
          lpres,
          plen,
          rlen,
          blen,
          prng,
          brng,
          rrng,
          AlMap{},
          AlMap{},
          nplen,
          nrlen,
          nblen,
          nprng,
          nbrng,
          nrrng,
          widen_p,
          chg
        );
      }
    }();
    return xa_air_ipa_lr_round_seq(
      al_tail(fns),
      pris,
      cands,
      lpres,
      plen,
      rlen,
      blen,
      prng,
      brng,
      rrng,
      al_nth(int64_t{0}, r),
      al_nth(int64_t{1}, r),
      al_nth(int64_t{2}, r),
      al_nth(int64_t{3}, r),
      al_nth(int64_t{4}, r),
      al_nth(int64_t{5}, r),
      widen_p,
      al_nth(int64_t{6}, r)
    );
  }
}

/// One synchronous IPA round over all module functions (exact parallel `pmap-vec` for `not widen-p` rounds >= 8 fns
/// with colon-free function names, pre-slicing `nblen`/`nbrng` per function for 100% sequential parity).
[[nodiscard]] AlVal xa_air_ipa_lr_round(auto fns, auto pris, auto cands, auto lpres, auto plen, auto rlen, auto blen, auto prng, auto brng, auto rrng, auto nplen, auto nrlen, auto nblen, auto nprng, auto nbrng, auto nrrng, auto widen_p, auto chg) {
  if ((!al_truthy(widen_p)) &&
    (xa_list_len(fns) >= int64_t{8}) &&
    xa_air_ipa_lr_no_colon_fns_p(fns)) {
    const auto bl_by = xa_air_ipa_lr_slice_by_fn(nblen);
    const auto br_by = xa_air_ipa_lr_slice_by_fn(nbrng);
    const auto sh = al_list(pris, cands, lpres, plen, rlen, blen, prng, brng, rrng, nullptr, bl_by, br_by);
    const auto rv = al_pmap(xa_air_ipa_lr_round_one, xa_air_ipa_lr_round_mk(fns, sh, nullptr));
    return xa_air_ipa_lr_round_merge(
      rv,
      int64_t{0},
      al_len(rv),
      nplen,
      nrlen,
      nblen,
      nprng,
      nbrng,
      nrrng,
      nullptr,
      chg
    );
  } else {
    return xa_air_ipa_lr_round_seq(
      fns,
      pris,
      cands,
      lpres,
      plen,
      rlen,
      blen,
      prng,
      brng,
      rrng,
      nplen,
      nrlen,
      nblen,
      nprng,
      nbrng,
      nrrng,
      widen_p,
      chg
    );
  }
}

/// Unordered `map-fold` Cousot narrowing intersection (exact equivalent of `xa-air-ipa-lr-narrow-inter`, zero `map-keys`).
// local
[[nodiscard]] AlVal xa_air_ipa_lr_narrow_inter_fold(auto m_old, auto m_new) {
  return al_map_fold([=](auto out, auto k, auto ov) -> AlVal {
    if (al_is_null(out)) {
      return nullptr;
    } else {
      const auto nv = al_get(m_new, k);
      if (al_is_null(ov) || al_eq(ov, al_sym("bot"))) {
        return out;
      } else if (al_is_null(nv) || al_eq(nv, al_sym("bot")) || al_eq(nv, al_sym("top"))) {
        return al_put(out, k, ov);
      } else if (al_eq(ov, al_sym("top"))) {
        return al_put(out, k, nv);
      } else if (al_is_pair(ov) && al_is_pair(nv)) {
        const auto lo = [&]() -> AlVal {
          if (al_is_null(al_head(ov))) {
            return al_head(nv);
          } else if (al_is_null(al_head(nv))) {
            return al_head(ov);
          } else if (al_head(nv) > al_head(ov)) {
            return al_head(nv);
          } else {
            return al_head(ov);
          }
        }();
        const auto hi = [&]() -> AlVal {
          if (al_is_null(al_tail(ov))) {
            return al_tail(nv);
          } else if (al_is_null(al_tail(nv))) {
            return al_tail(ov);
          } else if (al_tail(nv) < al_tail(ov)) {
            return al_tail(nv);
          } else {
            return al_tail(ov);
          }
        }();
        if (al_truthy(xa_air_ipa_lr_rng_ok_p(lo, hi))) {
          return al_put(out, k, al_cons(lo, hi));
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    }
  }, AlMap{}, m_old);
}

/// Sound Cousot narrowing loop (`rem` steps) `X_{k+1} = X_k ∩ F(X_k)` from verified post-fixpoint `X_0`.
[[nodiscard]] AlVal xa_air_ipa_lr_narrow(auto fns, auto pris, auto cands, auto lpres, auto plen, auto rlen, auto blen, auto prng, auto brng, auto rrng, int64_t rem) {
  if (rem <= int64_t{0}) {
    return al_list(plen, rlen, blen, prng, brng, rrng);
  } else {
    const auto nr = xa_air_ipa_lr_round(
      fns,
      pris,
      cands,
      lpres,
      plen,
      rlen,
      blen,
      prng,
      brng,
      rrng,
      plen,
      rlen,
      blen,
      AlMap{},
      AlMap{},
      AlMap{},
      nullptr,
      nullptr
    );
    const auto pr1 = xa_air_ipa_lr_narrow_inter_fold(prng, al_nth(int64_t{3}, nr));
    const auto br1 = al_if(al_is_null(pr1), [&]() { return nullptr; }, [&]() { return xa_air_ipa_lr_narrow_inter_fold(brng, al_nth(int64_t{4}, nr)); });
    const auto rr1 = al_if(al_is_null(br1), [&]() { return nullptr; }, [&]() { return xa_air_ipa_lr_narrow_inter_fold(rrng, al_nth(int64_t{5}, nr)); });
    if (al_is_null(pr1) || al_is_null(br1) || al_is_null(rr1)) {
      return al_list(plen, rlen, blen, AlMap{}, AlMap{}, AlMap{});
    } else if (al_equal(pr1, prng) && al_equal(br1, brng) && al_equal(rr1, rrng)) {
      return al_list(plen, rlen, blen, pr1, br1, rr1);
    } else {
      return xa_air_ipa_lr_narrow(
        fns,
        pris,
        cands,
        lpres,
        plen,
        rlen,
        blen,
        pr1,
        br1,
        rr1,
        al_fx_sub(rem, int64_t{1})
      );
    }
  }
}

/// Iterate AIR-L IPA fixpoint (exact rounds 0..11, directional widening 12..35, then 8 Cousot narrowing steps).
// local
[[nodiscard]] AlVal xa_air_ipa_lr_fixpoint(auto fns, auto pris, auto cands, auto lpres, auto plen, auto rlen, auto blen, auto prng, auto brng, auto rrng, int64_t rnd) {
  if (rnd >= int64_t{36}) {
    return nullptr;
  } else {
    const auto widen_p = (rnd >= int64_t{12});
    const auto r = xa_air_ipa_lr_round(
      fns,
      pris,
      cands,
      lpres,
      plen,
      rlen,
      blen,
      prng,
      brng,
      rrng,
      plen,
      rlen,
      blen,
      prng,
      brng,
      rrng,
      widen_p,
      nullptr
    );
    if (al_truthy(al_nth(int64_t{6}, r))) {
      return xa_air_ipa_lr_fixpoint(
        fns,
        pris,
        cands,
        lpres,
        al_nth(int64_t{0}, r),
        al_nth(int64_t{1}, r),
        al_nth(int64_t{2}, r),
        al_nth(int64_t{3}, r),
        al_nth(int64_t{4}, r),
        al_nth(int64_t{5}, r),
        al_fx_add(rnd, int64_t{1})
      );
    } else {
      return xa_air_ipa_lr_narrow(
        fns,
        pris,
        cands,
        lpres,
        al_nth(int64_t{0}, r),
        al_nth(int64_t{1}, r),
        al_nth(int64_t{2}, r),
        al_nth(int64_t{3}, r),
        al_nth(int64_t{4}, r),
        al_nth(int64_t{5}, r),
        int64_t{8}
      );
    }
  }
}

/// Check whether length maps `(plen rlen blen)` stabilized between two rounds.
// local
[[nodiscard]] AlVal xa_air_ipa_lr_len_only_fp(auto fns, auto pris, auto cands, auto lpres, auto plen, auto rlen, auto blen, int64_t rnd) {
  if (rnd >= int64_t{18}) {
    return nullptr;
  } else {
    const auto r = xa_air_ipa_lr_round(
      fns,
      pris,
      cands,
      lpres,
      plen,
      rlen,
      blen,
      AlMap{},
      AlMap{},
      AlMap{},
      plen,
      rlen,
      blen,
      AlMap{},
      AlMap{},
      AlMap{},
      true,
      nullptr
    );
    if (al_equal(plen, al_nth(int64_t{0}, r)) &&
      al_equal(rlen, al_nth(int64_t{1}, r)) &&
      al_equal(blen, al_nth(int64_t{2}, r))) {
      return al_list(
        al_nth(int64_t{0}, r),
        al_nth(int64_t{1}, r),
        al_nth(int64_t{2}, r),
        AlMap{},
        AlMap{},
        AlMap{}
      );
    } else {
      return xa_air_ipa_lr_len_only_fp(
        fns,
        pris,
        cands,
        lpres,
        al_nth(int64_t{0}, r),
        al_nth(int64_t{1}, r),
        al_nth(int64_t{2}, r),
        al_fx_add(rnd, int64_t{1})
      );
    }
  }
}

/// Replace or insert `(range lo hi)` in fact list `fs`, returning `(fs1 . chg)` only if strictly tighter.
// local
[[nodiscard]] AlVal xa_air_ipa_lr_add_rng(auto fs, auto lo, auto hi) {
  const auto old = xa_air_opt_kb_param_rng(fs);
  if (al_is_pair(old) && (al_head(old) >= lo) && (al_tail(old) <= hi)) {
    return al_cons(fs, nullptr);
  } else {
    const auto nlo = [&]() -> AlVal {
      if (al_is_pair(old)) {
        if (lo > al_head(old)) {
          return lo;
        } else {
          return al_head(old);
        }
      } else {
        return lo;
      }
    }();
    const auto nhi = [&]() -> AlVal {
      if (al_is_pair(old)) {
        if (hi < al_tail(old)) {
          return hi;
        } else {
          return al_tail(old);
        }
      } else {
        return hi;
      }
    }();
    if (nlo > nhi) {
      return al_cons(fs, nullptr);
    } else {
      return al_cons(al_cons(al_list("range", nlo, nhi), xa_air_ipa_lr_drop_rng(fs, nullptr)), true);
    }
  }
}

/// Remove existing `(range ...)` facts from `fs`.
[[nodiscard]] AlVal xa_air_ipa_lr_drop_rng(auto fs, auto acc) {
  if (al_is_null(fs)) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(fs)) && al_equal(al_str(al_head(al_head(fs))), "range")) {
    return xa_air_ipa_lr_drop_rng(al_tail(fs), acc);
  } else {
    return xa_air_ipa_lr_drop_rng(al_tail(fs), al_cons(al_head(fs), acc));
  }
}

/// Stamp converged `(len-is K)` and `(range lo hi)` onto param list `ps` under `key-pfx`.
[[nodiscard]] AlVal xa_air_ipa_lr_stamp_ps(auto ps, auto key_pfx, int64_t idx, auto len_m, auto rng_m, auto acc, auto chg) {
  if (al_is_null(ps)) {
    return al_cons(al_reverse(acc), chg);
  } else {
    const auto p = al_head(ps);
    const auto k = al_cat(key_pfx, ":", al_str(idx));
    const auto fs0 = xa_air_v_param_facts(p);
    const auto lv = al_get(len_m, k);
    const auto add_l = al_and(
      al_is_pair(lv),
      [&]() -> AlVal {
        return al_and(
          al_eq(al_head(lv), al_sym("len")),
          [&]() -> AlVal {
            return al_and(
              xa_air_dp_vec_kind_p(fs0),
              [&]() -> AlVal {
                return al_is_null(xa_air_dp_len_is_fact(fs0));
              }
            );
          }
        );
      }
    );
    const auto fs1 = al_if(al_truthy(add_l), [&]() { return al_cons(al_list("len-is", al_tail(lv)), fs0); }, [&]() { return fs0; });
    const auto rv = al_get(rng_m, k);
    const auto rr = [&]() -> AlVal {
      if (al_is_pair(rv) && al_truthy(xa_air_v_has_fact_p(fs1, "fix"))) {
        const auto rlo = al_if(al_is_null(al_head(rv)), [&]() { return int64_t{-1152921504606846976LL}; }, [&]() { return al_head(rv); });
        const auto rhi = al_if(al_is_null(al_tail(rv)), [&]() { return int64_t{1152921504606846975LL}; }, [&]() { return al_tail(rv); });
        if ((rlo <= rhi) &&
          ((rlo > int64_t{-1152921504606846976LL}) || (rhi < int64_t{1152921504606846975LL}))) {
          return xa_air_ipa_lr_add_rng(fs1, rlo, rhi);
        } else {
          return al_cons(fs1, nullptr);
        }
      } else {
        return al_cons(fs1, nullptr);
      }
    }();
    const auto pchg = al_or(add_l, [&]() -> AlVal { return al_tail(rr); });
    return xa_air_ipa_lr_stamp_ps(
      al_tail(ps),
      key_pfx,
      al_fx_add(idx, int64_t{1}),
      len_m,
      rng_m,
      al_cons(al_if(al_truthy(pchg), [&]() { return al_list(xa_air_v_param_name(p), xa_air_v_param_type(p), al_head(rr)); }, [&]() { return p; }), acc),
      al_or(chg, [&]() -> AlVal { return pchg; })
    );
  }
}

/// Stamp converged facts onto non-entry, non-handler, non-`inst-tgts` blocks (params + call-result lengths/ranges) of `fn`.
[[nodiscard]] AlVal xa_air_ipa_lr_stamp_blks(auto nm, auto blks, int64_t b, int64_t nb, auto is_cand, auto inst_tgts, auto rlen, auto rrng, auto blen, auto brng, auto edits) {
  if (b >= nb) {
    return edits;
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto bn = al_str(xa_air_blk_name(blk));
    const auto bps = xa_air_blk_params(blk);
    const auto bp_r = [&]() -> AlVal {
      if ((!al_truthy(is_cand)) ||
        al_is_null(bps) ||
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")) ||
        al_has(inst_tgts, bn)) {
        return al_cons(bps, nullptr);
      } else {
        return xa_air_ipa_lr_stamp_ps(
          bps,
          al_cat(nm, ":", bn),
          int64_t{0},
          blen,
          brng,
          nullptr,
          nullptr
        );
      }
    }();
    const auto insts = xa_air_blk_insts(blk);
    const auto ir = xa_air_ipa_lr_stamp_insts(
      insts,
      int64_t{0},
      al_len(insts),
      rlen,
      rrng,
      nullptr,
      nullptr
    );
    return xa_air_ipa_lr_stamp_blks(
      nm,
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      is_cand,
      inst_tgts,
      rlen,
      rrng,
      blen,
      brng,
      [&]() -> AlVal {
        if (al_truthy(al_tail(bp_r)) || al_truthy(al_tail(ir))) {
          return al_put(edits, b, xa_air_mk_blk(
            b,
            xa_air_blk_name(blk),
            al_head(bp_r),
            al_head(ir),
            xa_air_blk_term(blk),
            xa_air_blk_attrs(blk)
          ));
        } else {
          return edits;
        }
      }()
    );
  }
}

/// Stamp converged facts onto entry/loop params and call-result lengths/ranges, applying `rel-m` `len-sub` seeds via `dom-prop`.
/// Apply inferred IPA facts to one function (pure, order-preserving `pmap-vec` worker for >= 8 fns).
// local
[[nodiscard]] AlVal xa_air_ipa_lr_apply_one(auto t0) {
  const auto fn = al_head(t0);
  const auto sh = al_tail(t0);
  const auto pris = al_nth(int64_t{0}, sh);
  const auto cands = al_nth(int64_t{1}, sh);
  const auto plen = al_nth(int64_t{2}, sh);
  const auto rlen = al_nth(int64_t{3}, sh);
  const auto blen = al_nth(int64_t{4}, sh);
  const auto prng = al_nth(int64_t{5}, sh);
  const auto brng = al_nth(int64_t{6}, sh);
  const auto rrng = al_nth(int64_t{7}, sh);
  const auto rel_m = al_nth(int64_t{8}, sh);
  const auto nm = al_str(xa_air_fn_name(fn));
  const auto is_cand = al_has(cands, nm);
  const auto pi = al_get(pris, nm);
  const auto inst_tgts = al_if(al_is_pair(pi), [&]() { return al_nth(int64_t{3}, pi); }, [&]() { return AlMap{}; });
  const auto blks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blks);
  if (nb == int64_t{0}) {
    return fn;
  } else {
    const auto b0 = al_at_c<0>(blks);
    const auto b0_ok = al_and(
      is_cand,
      [&]() -> AlVal {
        return (!(al_has(inst_tgts, al_str(xa_air_blk_name(b0)))));
      }
    );
    const auto rseed = [&]() -> AlVal {
      if (al_truthy(b0_ok)) {
        return xa_air_ipa_lsub_seed_ps(
          nm,
          xa_air_blk_params(b0),
          int64_t{0},
          xa_air_blk_params(b0),
          rel_m,
          nullptr,
          AlMap{}
        );
      } else {
        return AlMap{};
      }
    }();
    const auto has_rel = (al_len(rseed) > int64_t{0});
    const auto fp_r = [&]() -> AlVal {
      if (al_truthy(b0_ok)) {
        return xa_air_ipa_lr_stamp_ps(
          xa_air_fn_params(fn),
          nm,
          int64_t{0},
          plen,
          prng,
          nullptr,
          nullptr
        );
      } else {
        return al_cons(xa_air_fn_params(fn), nullptr);
      }
    }();
    const auto bp_r = [&]() -> AlVal {
      if (al_truthy(b0_ok)) {
        return xa_air_ipa_lr_stamp_ps(
          xa_air_blk_params(b0),
          nm,
          int64_t{0},
          plen,
          prng,
          nullptr,
          nullptr
        );
      } else {
        return al_cons(xa_air_blk_params(b0), nullptr);
      }
    }();
    const auto i0 = xa_air_blk_insts(b0);
    const auto ir0 = xa_air_ipa_lr_stamp_insts(i0, int64_t{0}, al_len(i0), rlen, rrng, nullptr, nullptr);
    const auto ed0 = [&]() -> AlVal {
      if (al_truthy(al_tail(bp_r)) || al_truthy(al_tail(ir0))) {
        return al_put(AlMap{}, int64_t{0}, xa_air_mk_blk(
          int64_t{0},
          xa_air_blk_name(b0),
          al_head(bp_r),
          al_head(ir0),
          xa_air_blk_term(b0),
          xa_air_blk_attrs(b0)
        ));
      } else {
        return AlMap{};
      }
    }();
    const auto edits = xa_air_ipa_lr_stamp_blks(
      nm,
      blks,
      int64_t{1},
      nb,
      is_cand,
      inst_tgts,
      rlen,
      rrng,
      blen,
      brng,
      ed0
    );
    if ((!al_truthy(al_tail(fp_r))) && (al_len(edits) == int64_t{0}) && (!al_truthy(has_rel))) {
      return fn;
    } else {
      const auto nblks = al_if((al_len(edits) == int64_t{0}), [&]() { return blks; }, [&]() { return xa_air_opt_h_merge_blks(blks, int64_t{0}, nb, edits, nullptr); });
      const auto fn1 = [&]() -> AlVal {
        if ((!al_truthy(al_tail(fp_r))) && (al_len(edits) == int64_t{0})) {
          return fn;
        } else {
          return xa_air_opt_rebuild_fn(
            xa_air_mk_fn(
              xa_air_fn_name(fn),
              al_head(fp_r),
              xa_air_fn_rets(fn),
              xa_air_fn_effects(fn),
              xa_air_fn_caps(fn),
              nblks,
              AlMap{},
              nullptr,
              AlMap{},
              xa_air_fn_attrs(fn)
            ),
            nblks
          );
        }
      }();
      const auto fn1r = al_if(al_truthy(has_rel), [&]() { return xa_air_opt_l_dom_prop_core_rel(fn1, rseed); }, [&]() { return fn1; });
      if (al_eq(fn1r, fn) && (!al_truthy(al_tail(fp_r))) && (al_len(edits) == int64_t{0})) {
        return fn;
      } else {
        return xa_air_opt_unbox_tag_iv_fn(xa_air_opt_drop_dead_bp_fn(xa_air_opt_licm_fn(xa_air_opt_l_fn_pre(fn1r))));
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_ipa_lr_apply_fns(auto fns, auto pris, auto cands, auto plen, auto rlen, auto blen, auto prng, auto brng, auto rrng, auto rel_m, auto acc) {
  const auto sh = al_list(pris, cands, plen, rlen, blen, prng, brng, rrng, rel_m);
  if (al_is_null(acc) && (xa_list_len(fns) >= int64_t{8})) {
    return xa_be_x64_vec_to_list(al_pmap(xa_air_ipa_lr_apply_one, xa_air_opt_par_mk_tasks(fns, sh, nullptr)));
  } else if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    return xa_air_ipa_lr_apply_fns(
      al_tail(fns),
      pris,
      cands,
      plen,
      rlen,
      blen,
      prng,
      brng,
      rrng,
      rel_m,
      al_cons(xa_air_ipa_lr_apply_one(al_cons(al_head(fns), sh)), acc)
    );
  }
}

/// Whole-module AIR-L IPA pass inferring exact `(len-is K)`, `(range lo hi)`, and relational `len(s) - K` bounds.
[[nodiscard]] AlVal xa_air_ipa_len_range_l_mod(auto fns, auto mod_data) {
  if (al_is_null(fns)) {
    return fns;
  } else {
    const auto sc = xa_air_ipa2_scan_fns(fns, xa_air_ipa2_scan_data(mod_data, AlMap{}), AlMap{});
    const auto cands = xa_air_ipa2_build_cands(fns, al_head(sc), al_tail(sc), AlMap{});
    if (al_len(cands) == int64_t{0}) {
      return fns;
    } else {
      const auto pris = xa_air_ipa_lr_pris(fns, AlMap{});
      const auto lpres = xa_air_ipa_lr_lpres(fns, pris, AlMap{});
      const auto fxp0 = xa_air_ipa_lr_fixpoint(
        fns,
        pris,
        cands,
        lpres,
        AlMap{},
        AlMap{},
        AlMap{},
        AlMap{},
        AlMap{},
        AlMap{},
        int64_t{0}
      );
      const auto fxp = [&]() -> AlVal {
        if (al_is_null(fxp0)) {
          return xa_air_ipa_lr_len_only_fp(
            fns,
            pris,
            cands,
            lpres,
            AlMap{},
            AlMap{},
            AlMap{},
            int64_t{0}
          );
        } else {
          return fxp0;
        }
      }();
      const auto rel_m = xa_air_ipa_lsub_mod(fns, pris, cands);
      if (al_is_null(fxp) && (al_len(rel_m) == int64_t{0})) {
        return fns;
      } else {
        return xa_air_ipa_lr_apply_fns(
          fns,
          pris,
          cands,
          al_if(al_is_null(fxp), [&]() { return AlMap{}; }, [&]() { return al_nth(int64_t{0}, fxp); }),
          al_if(al_is_null(fxp), [&]() { return AlMap{}; }, [&]() { return al_nth(int64_t{1}, fxp); }),
          al_if(al_is_null(fxp), [&]() { return AlMap{}; }, [&]() { return al_nth(int64_t{2}, fxp); }),
          al_if(al_is_null(fxp), [&]() { return AlMap{}; }, [&]() { return al_nth(int64_t{3}, fxp); }),
          al_if(al_is_null(fxp), [&]() { return AlMap{}; }, [&]() { return al_nth(int64_t{4}, fxp); }),
          al_if(al_is_null(fxp), [&]() { return AlMap{}; }, [&]() { return al_nth(int64_t{5}, fxp); }),
          rel_m,
          nullptr
        );
      }
    }
  }
}

/// ---- 5. Callee-Clean x86-64 `"sv-nomv"` Promotion ----
/// Audited single-value, non-closure runtime entries guaranteed never to write a non-zero `gs:[224]` MV marker.
/// Excludes all closure/HOF/JIT/try/parallel/unwind/MV entries (`rt_call_clo*`, `rt_apply*`, `rt_b_apply`,
/// `rt_b_funcall`, `rt_b_xa_*`, `rt_b_map_fold`, `rt_b_pvec_fold`, `rt_b_pmap*`, `rt_b_pfold*`, `rt_ffi_f64_dot_norm_ptr`,
/// `rt_unwind_return`, `rt_tail_guard`, `rt_w2s_*`, `rt_w2p_*`, `rt_pool_*`, `rt_acr_*`).
// local
[[nodiscard]] AlVal xa_air_ipa_svnm_rt_set(auto xs, auto m) {
  if (al_is_null(xs)) {
    return m;
  } else {
    return xa_air_ipa_svnm_rt_set(al_tail(xs), al_put(m, al_head(xs), true));
  }
}

/// O(1) membership map of audited single-value non-closure runtime entries (built once per module pass).
[[nodiscard]] AlVal xa_air_ipa_svnm_x64_rt_map() {
  return xa_air_ipa_svnm_rt_set(
    sexp(
      "rt_prim_oob",
      "rt_prim_oob_val",
      "rt_err_i32_rng",
      "rt_err_u8_rng",
      "rt_err_type",
      "rt_err_type_val",
      "rt_err_pair",
      "rt_err_pair_val",
      "rt_err_not_num",
      "rt_err_not_num_val",
      "rt_err_not_str",
      "rt_err_not_str_val",
      "rt_err_not_vec",
      "rt_err_arity",
      "rt_err_notfn",
      "rt_err_i64_val",
      "rt_err_len_type",
      "rt_err_str_big",
      "rt_div_zero",
      "rt_sb_stack_err",
      "rt_sb_cap_err",
      "rt_b_error",
      "rt_fatal_str",
      "rt_rem_slot",
      "rt_alloc",
      "rt_alloc_slow",
      "rt_alloc_clo",
      "rt_cons_slow",
      "rt_str_alloc",
      "rt_str_alloc_slow",
      "rt_vec_slow",
      "rt_f64_box",
      "rt_i64_to_val",
      "rt_val_to_i64",
      "rt_val_to_raw_i64",
      "rt_try_unbox_i64",
      "rt_w1d_vec_writable",
      "rt_w1d_in_nursery",
      "rt_arena_enter",
      "rt_arena_exit",
      "rt_b_car",
      "rt_b_cdr",
      "rt_b_list",
      "rt_b_length",
      "rt_b_len",
      "rt_b_nth",
      "rt_b_elt",
      "rt_b_append",
      "rt_b_member",
      "rt_b_assoc",
      "rt_b_vec",
      "rt_b_vec_len",
      "rt_b_vec_set",
      "rt_fbip_vec_set",
      "rt_b_list_to_vec",
      "rt_b_put",
      "rt_b_make_map",
      "rt_b_map_has",
      "rt_b_map_del",
      "rt_b_map_keys",
      "rt_b_map_len",
      "rt_fbip_map_put",
      "rt_b_string_length",
      "rt_b_string_append",
      "rt_b_string_join",
      "rt_b_string_ref",
      "rt_b_char_code",
      "rt_b_char_code_at",
      "rt_b_string_downcase",
      "rt_b_string_eq_at",
      "rt_b_string_find",
      "rt_b_symbol_to_string",
      "rt_b_string_to_symbol",
      "rt_b_number_to_string",
      "rt_b_string_to_number",
      "rt_b_int",
      "rt_b_str",
      "rt_b_sym",
      "rt_b_f64",
      "rt_b_format_sexp",
      "rt_b_format_program",
      "rt_b_parse_lisp",
      "rt_b_print",
      "rt_b_print_str",
      "rt_b_print_err",
      "rt_b_print_err_str",
      "rt_b_write_stdout",
      "rt_b_read_file",
      "rt_b_write_file",
      "rt_b_read_line",
      "rt_b_bytes_write_file",
      "rt_b_write_elf_raw",
      "rt_b_sys_time_ns",
      "rt_b_sys_wall_seconds",
      "rt_b_sys_argv",
      "rt_b_cli_args",
      "rt_b_sys_stat",
      "rt_b_sys_exec",
      "rt_b_add",
      "rt_b_sub",
      "rt_b_mul",
      "rt_b_lt",
      "rt_b_gt",
      "rt_b_le",
      "rt_b_ge",
      "rt_b_num_eq",
      "rt_b_numberp",
      "rt_b_null",
      "rt_b_not",
      "rt_b_pairp",
      "rt_b_symbolp",
      "rt_b_stringp",
      "rt_b_functionp",
      "rt_b_vecp",
      "rt_b_eq",
      "rt_b_fx_add",
      "rt_b_fx_sub",
      "rt_b_fx_mul",
      "rt_b_fx_div",
      "rt_b_fx_mod",
      "rt_b_fx_lt",
      "rt_b_fx_gt",
      "rt_b_fx_le",
      "rt_b_fx_ge",
      "rt_b_fx_eq",
      "rt_b_fxand",
      "rt_b_fxor",
      "rt_b_fxxor",
      "rt_b_fxshl",
      "rt_b_fxshr",
      "rt_b_fxmulhi",
      "rt_b_i64_vec_make",
      "rt_b_i64_vec_len",
      "rt_b_i64_vec_ref",
      "rt_b_i64_vec_set",
      "rt_fbip_i64_vec_set",
      "rt_b_i32_vec_make",
      "rt_b_i32_vec_len",
      "rt_b_i32_vec_ref",
      "rt_b_i32_vec_set",
      "rt_fbip_i32_vec_set",
      "rt_b_u8_vec_make",
      "rt_b_u8_vec_len",
      "rt_b_u8_vec_ref",
      "rt_b_u8_vec_set",
      "rt_fbip_u8_vec_set",
      "rt_b_u8_vec_copy",
      "rt_fbip_u8_vec_copy",
      "rt_b_f64_vec_make",
      "rt_b_f64_vec_len",
      "rt_b_f64_vec_ref",
      "rt_b_f64_vec_set",
      "rt_fbip_f64_vec_set",
      "rt_b_f32_vec_make",
      "rt_b_f32_vec_len",
      "rt_b_f32_vec_ref",
      "rt_b_f32_vec_set",
      "rt_fbip_f32_vec_set",
      "rt_b_strbuf_make",
      "rt_b_strbuf_push",
      "rt_b_strbuf_push_byte",
      "rt_b_strbuf_finish",
      "rt_fbip_strbuf_push",
      "rt_fbip_strbuf_push_byte",
      "rt_b_bytes_len",
      "rt_b_bytes_byte",
      "rt_b_bytes_concat",
      "rt_b_bytes_u32",
      "rt_b_bytes_u64",
      "rt_b_bytes_from_str",
      "rt_b_bytes_to_str",
      "rt_b_bytes_sub",
      "rt_b_pvec_make",
      "rt_b_pvec_len",
      "rt_b_pvec_get",
      "rt_b_pvec_set",
      "rt_b_pvec_push",
      "rt_b_slice_len",
      "rt_b_slice_ref",
      "rt_b_slice_to_string"
    ),
    AlMap{}
  );
}

/// Strict O(1) allowlist check for runtime entries proven single-value and `gs:[224]`-neutral.
// local
[[nodiscard]] AlVal xa_air_ipa_svnm_x64_rt_ok_p(auto rtn, auto rt_m) {
  return al_or(xa_be_x64_peep_rt_sv_p(rtn), [&]() -> AlVal { return al_has(rt_m, rtn); });
}

/// Record callee `tgt` and, for a W13-C worker symbol, its checked fallback partner in `deps`.
// local
[[nodiscard]] AlVal xa_air_ipa_svnm_add_dep(auto tgt, auto deps) {
  const auto pt = xa_air_wproof_partner(tgt);
  if (al_is_null(pt)) {
    return al_cons(tgt, deps);
  } else {
    return al_cons(pt, al_cons(tgt, deps));
  }
}

/// Strict positive allowlist for instructions guaranteed never to dirty `gs:[224]`:
/// non-TLS/non-syscall `l.*`, SIMD `v.*`, `h.const`, `h.refine`, direct `call`/`call.u`, and audited `call.rt`.
// local
[[nodiscard]] AlVal xa_air_ipa_svnm_x64_insts(auto insts, int64_t i, int64_t n, auto rt_m, auto deps) {
  if (al_eq(deps, al_sym("bad")) || (i >= n)) {
    return deps;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    if (al_equal(op, "call") || al_equal(op, "call.u")) {
      if (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym"))) {
        return xa_air_ipa_svnm_x64_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          rt_m,
          xa_air_ipa_svnm_add_dep(al_str(xa_air_v_op_arg1(al_head(args))), deps)
        );
      } else {
        return al_sym("bad");
      }
    } else if (al_equal(op, "call.rt")) {
      const auto rtn = al_if((al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym"))), [&]() { return al_str(xa_air_v_op_arg1(al_head(args))); }, [&]() { return nullptr; });
      if ((!al_is_null(rtn)) && al_truthy(xa_air_ipa_svnm_x64_rt_ok_p(rtn, rt_m))) {
        return xa_air_ipa_svnm_x64_insts(insts, al_fx_add(i, int64_t{1}), n, rt_m, deps);
      } else {
        return al_sym("bad");
      }
    } else if (al_equal(op, "h.const") ||
      al_equal(op, "h.refine") ||
      al_string_eq_at(op, int64_t{0}, "v.") ||
      al_truthy([&]() -> AlVal {
        const auto info = xa_air_op_info(op);
        return ((!al_is_null(info)) &&
          al_equal(al_nth(int64_t{0}, info), "l") &&
          (!(al_equal(op, "l.tc.store"))) &&
          (!(al_equal(op, "l.sys"))) &&
          (!(al_equal(op, "l.arena.exit"))));
      }())) {
      return xa_air_ipa_svnm_x64_insts(insts, al_fx_add(i, int64_t{1}), n, rt_m, deps);
    } else {
      return al_sym("bad");
    }
  }
}

/// Strict positive allowlist for blocks/terminators guaranteed never to dirty `gs:[224]`.
// local
[[nodiscard]] AlVal xa_air_ipa_svnm_x64_blks(auto blks, int64_t b, int64_t nb, auto raw_mv_p, auto rt_m, auto deps) {
  if (al_eq(deps, al_sym("bad")) || (b >= nb)) {
    return deps;
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto d1 = al_if(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")), [&]() { return al_sym("bad"); }, [&]() { return xa_air_ipa_svnm_x64_insts(insts, int64_t{0}, al_len(insts), rt_m, deps); });
    const auto tm = xa_air_blk_term(blk);
    const auto top = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
    const auto targs = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
    const auto d2 = [&]() -> AlVal {
      if (al_eq(d1, al_sym("bad"))) {
        return al_sym("bad");
      } else if (al_equal(top, "tailcall") || al_equal(top, "tailcall.u")) {
        if (al_is_pair(targs) && al_eq(xa_air_v_op_tag(al_head(targs)), al_sym("imm-sym"))) {
          return xa_air_ipa_svnm_add_dep(al_str(xa_air_v_op_arg1(al_head(targs))), d1);
        } else {
          return al_sym("bad");
        }
      } else if (al_equal(top, "ret") &&
        (xa_list_len(targs) <= (al_truthy(raw_mv_p) ? int64_t{4} : int64_t{1}))) {
        return d1;
      } else if (al_equal(top, "jump") ||
        al_equal(top, "br") ||
        al_equal(top, "switch") ||
        al_equal(top, "trap") ||
        al_equal(top, "unreachable")) {
        return d1;
      } else {
        return al_sym("bad");
      }
    }();
    return xa_air_ipa_svnm_x64_blks(blks, al_fx_add(b, int64_t{1}), nb, raw_mv_p, rt_m, d2);
  }
}

/// Seed `(clean-m deps-al)` for all non-empty single-value (or `raw-mv` `<= 4` ret) functions whose direct body cannot dirty `gs:[224]`.
// local
[[nodiscard]] AlVal xa_air_ipa_svnm_x64_seed(auto fns, auto rt_m, auto clean_m, auto deps_al) {
  if (al_is_null(fns)) {
    return al_cons(clean_m, deps_al);
  } else {
    const auto fn = al_head(fns);
    const auto nm = al_str(xa_air_fn_name(fn));
    const auto attrs = xa_air_fn_attrs(fn);
    const auto blks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blks);
    const auto raw_mv_p = xa_air_v_has_attr_p(attrs, "raw-mv");
    const auto sv_p = al_and(
      (nb > int64_t{0}),
      [&]() -> AlVal {
        return al_and(
          (!(al_truthy(xa_air_v_has_attr_p(attrs, "var-results")))),
          [&]() -> AlVal {
            return (al_truthy(raw_mv_p) ? (xa_list_len(xa_air_fn_rets(fn)) <= int64_t{4}) : (xa_list_len(xa_air_fn_rets(fn)) <= int64_t{1}));
          }
        );
      }
    );
    const auto ds = al_if(al_truthy(sv_p), [&]() { return xa_air_ipa_svnm_x64_blks(blks, int64_t{0}, nb, raw_mv_p, rt_m, nullptr); }, [&]() { return al_sym("bad"); });
    if (al_eq(ds, al_sym("bad"))) {
      return xa_air_ipa_svnm_x64_seed(al_tail(fns), rt_m, clean_m, deps_al);
    } else {
      return xa_air_ipa_svnm_x64_seed(
        al_tail(fns),
        rt_m,
        al_put(clean_m, nm, true),
        al_if(al_is_null(ds), [&]() { return deps_al; }, [&]() { return al_cons(al_cons(nm, ds), deps_al); })
      );
    }
  }
}

/// GFP prune of callee-clean functions that cannot leave a non-zero `gs:[224]` MV marker.
// local
[[nodiscard]] AlVal xa_air_ipa_svnm_x64_prune(auto al, auto clean_m, auto keep, auto chg) {
  if (al_is_null(al)) {
    if (al_truthy(chg)) {
      return xa_air_ipa_svnm_x64_prune(keep, clean_m, nullptr, nullptr);
    } else {
      return clean_m;
    }
  } else {
    const auto nm = al_head(al_head(al));
    const auto ds = al_tail(al_head(al));
    if (!(al_has(clean_m, nm))) {
      return xa_air_ipa_svnm_x64_prune(al_tail(al), clean_m, keep, chg);
    } else if (al_truthy(xa_air_pwf_ro_cs_in_p(ds, clean_m))) {
      return xa_air_ipa_svnm_x64_prune(al_tail(al), clean_m, al_cons(al_head(al), keep), chg);
    } else {
      return xa_air_ipa_svnm_x64_prune(al_tail(al), al_del(clean_m, nm), keep, true);
    }
  }
}

/// Promote `"sv-nomv-a64"` functions into x86-64 `"sv-nomv"` `ok-m` when every transitive callee is single-value
/// clean (so the function can never leave a non-zero `gs:[224]` marker and has zero MV callers).
[[nodiscard]] AlVal xa_air_ipa_svnm_x64_clean(auto fns, auto a64_m, auto ok_m) {
  return xa_air_ipa_svnm_x64_merge(al_map_keys(a64_m), xa_air_ipa_svnm_x64_clean_map(fns), ok_m);
}

/// Add every key of `a64-m` present in `clean-m` into `ok-m`.
// local
[[nodiscard]] AlVal xa_air_ipa_svnm_x64_merge(auto ks, auto clean_m, auto ok_m) {
  if (al_is_null(ks)) {
    return ok_m;
  } else {
    const auto k = al_head(ks);
    return xa_air_ipa_svnm_x64_merge(
      al_tail(ks),
      clean_m,
      al_if(al_has(clean_m, k), [&]() { return al_put(ok_m, k, true); }, [&]() { return ok_m; })
    );
  }
}

/// Replace `"sv-nomv-a64"` with `"sv-nomv"` in `attrs`.
// local
[[nodiscard]] AlVal xa_air_ipa_svnm_upgrade_attrs(auto attrs, auto acc) {
  if (al_is_null(attrs)) {
    return al_cons("sv-nomv", al_reverse(acc));
  } else if (al_equal(al_head(attrs), "sv-nomv-a64")) {
    return xa_air_ipa_svnm_upgrade_attrs(al_tail(attrs), acc);
  } else {
    return xa_air_ipa_svnm_upgrade_attrs(al_tail(attrs), al_cons(al_head(attrs), acc));
  }
}

/// Compute the greatest-fixpoint map of functions whose transitive call graph never writes a non-zero `gs:[224]`.
[[nodiscard]] AlVal xa_air_ipa_svnm_x64_clean_map(auto fns) {
  const auto sd = xa_air_ipa_svnm_x64_seed(fns, xa_air_ipa_svnm_x64_rt_map(), AlMap{}, nullptr);
  return xa_air_ipa_svnm_x64_prune(al_tail(sd), al_head(sd), nullptr, nullptr);
}

/// Post-PTW pass upgrading `"sv-nomv-a64"` functions (incl. freshly expanded `nogc` `__pwf` twins) to `"sv-nomv"`
/// once their transitive call graph is proven single-value clean.
[[nodiscard]] AlVal xa_air_ipa_svnm_promote_x64(auto fns) {
  return xa_air_ipa_svnm_promote_loop(fns, xa_air_ipa_svnm_x64_clean_map(fns), nullptr);
}

/// Upgrade each `"sv-nomv-a64"` function proven single-value clean in `clean-m` to `"sv-nomv"`.
// local
[[nodiscard]] AlVal xa_air_ipa_svnm_promote_loop(auto fns, auto clean_m, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    const auto fn = al_head(fns);
    const auto nm = al_str(xa_air_fn_name(fn));
    const auto attrs = xa_air_fn_attrs(fn);
    const auto up_p = al_and(
      al_has(clean_m, nm),
      [&]() -> AlVal {
        return al_and(
          xa_air_v_has_attr_p(attrs, "sv-nomv-a64"),
          [&]() -> AlVal {
            return (!(al_truthy(xa_air_v_has_attr_p(attrs, "sv-nomv"))));
          }
        );
      }
    );
    return xa_air_ipa_svnm_promote_loop(
      al_tail(fns),
      clean_m,
      al_cons([&]() -> AlVal {
        if (al_truthy(up_p)) {
          return xa_air_mk_fn(
            xa_air_fn_name(fn),
            xa_air_fn_params(fn),
            xa_air_fn_rets(fn),
            xa_air_fn_effects(fn),
            xa_air_fn_caps(fn),
            xa_air_fn_blocks(fn),
            xa_air_fn_valtbl(fn),
            xa_air_fn_valord(fn),
            xa_air_fn_blkidx(fn),
            xa_air_ipa_svnm_upgrade_attrs(attrs, nullptr)
          );
        } else {
          return fn;
        }
      }(), acc)
    );
  }
}

/// Re-runs strength reduction, jump threading, and CFG/param simplification up to `rem` rounds on `-O2` functions
/// after `sc` merges single-pred blocks and exposes new local constant folds (such as `l.val.bits (h.const ...)`).
[[nodiscard]] AlVal xa_air_opt_l_sc_sr_cascade(auto blks, auto blkidx, auto valtbl, auto rr, auto has_hnd, auto has_hcase, auto chg, auto rem) {
  if ((rem <= int64_t{0}) || (al_len(blks) <= int64_t{1})) {
    return al_list(blks, blkidx, chg, rr);
  } else {
    const auto vr0 = xa_air_opt_rebuild_vt_loop(blks, int64_t{0}, al_len(blks), AlMap{}, nullptr, int64_t{0});
    const auto vt0 = al_if(al_is_null(vr0), [&]() { return valtbl; }, [&]() { return al_nth(int64_t{0}, vr0); });
    const auto sr = xa_air_opt_l_sr_with_rpo_opt(blks, vt0, blkidx, has_hnd);
    const auto sr_blks = al_nth(int64_t{0}, sr);
    const auto sr_chg = al_nth(int64_t{1}, sr);
    if (!al_truthy(sr_chg)) {
      return al_list(blks, blkidx, chg, rr);
    } else {
      const auto tr = xa_air_opt_l_jump_thread_core_opt(sr_blks, has_hcase);
      const auto sc = xa_air_opt_l_simp_cfg_core(
        al_head(tr),
        blks,
        blkidx,
        vt0,
        nullptr,
        al_or(has_hnd, [&]() -> AlVal { return has_hcase; }),
        has_hcase
      );
      const auto sc_blks = al_nth(int64_t{0}, sc);
      const auto sc_bi = al_nth(int64_t{1}, sc);
      const auto sc_chg = al_nth(int64_t{2}, sc);
      const auto sc_rr = al_nth(int64_t{3}, sc);
      if (al_truthy(al_tail(tr)) || al_truthy(sc_chg)) {
        return xa_air_opt_l_sc_sr_cascade(
          sc_blks,
          sc_bi,
          vt0,
          sc_rr,
          has_hnd,
          has_hcase,
          true,
          al_fx_sub(rem, int64_t{1})
        );
      } else {
        return al_list(sc_blks, sc_bi, true, sc_rr);
      }
    }
  }
}

/// Collects vars consumed outside `(l.eq|l.ne X 0)` (car) and outside `(l.and X 7)` (cdr) across all blocks.
[[nodiscard]] AlVal xa_air_r2u64_tq_blks(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto zq, auto aq) {
  if (b >= nb) {
    return al_cons(zq, aq);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto tm = xa_air_blk_term(blk);
    const auto r = xa_air_r2u64_tq_is(iv, int64_t{0}, al_len(iv), zq, aq);
    const auto ta = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
    return xa_air_r2u64_tq_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_air_dbp_mark_ops(ta, al_head(r)),
      xa_air_dbp_mark_ops(ta, al_tail(r))
    );
  }
}

/// Instruction loop for `xa-air-r2u64-tq-blks`.
// local
[[nodiscard]] AlVal xa_air_r2u64_tq_is(std::vector<AlVal> iv, int64_t i, int64_t n, auto zq, auto aq) {
  if (i >= n) {
    return al_cons(zq, aq);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto two = (xa_list_len(as) == int64_t{2});
    const auto zt = al_and(
      two,
      [&]() -> AlVal {
        return ((al_equal(op, "l.eq") || al_equal(op, "l.ne")) &&
          (al_equal(al_nth(int64_t{0}, as), sexp(al_sym("imm-i"), int64_t{0})) ||
            al_equal(al_nth(int64_t{1}, as), sexp(al_sym("imm-i"), int64_t{0}))));
      }
    );
    const auto at = al_and(
      two,
      [&]() -> AlVal {
        return (al_equal(op, "l.and") &&
          (al_equal(al_nth(int64_t{0}, as), sexp(al_sym("imm-i"), int64_t{7})) ||
            al_equal(al_nth(int64_t{1}, as), sexp(al_sym("imm-i"), int64_t{7}))));
      }
    );
    return xa_air_r2u64_tq_is(
      iv,
      al_fx_add(i, int64_t{1}),
      n,
      al_if(al_truthy(zt), [&]() { return zq; }, [&]() { return xa_air_dbp_mark_ops(as, zq); }),
      al_if(al_truthy(at), [&]() { return aq; }, [&]() { return xa_air_dbp_mark_ops(as, aq); })
    );
  }
}

/// Marks web operands bad when a guard's tag word (or two-var `l.or`) feeds anything but a fixnum test.
[[nodiscard]] AlVal xa_air_r2u64_gd_bad(auto ks, auto m, auto def_m, auto vb_m, auto w_m, auto tq, int64_t two, auto bad_m) {
  if (al_is_null(ks)) {
    return bad_m;
  } else {
    const auto g = al_get(m, al_head(ks));
    const auto andv = xa_air_r2u64_def_bin(
      def_m,
      al_nth(int64_t{0}, g),
      "l.eq",
      sexp(al_sym("imm-i"), int64_t{0})
    );
    const auto orv = al_if((two == int64_t{1}), [&]() { return al_nth(int64_t{1}, g); }, [&]() { return nullptr; });
    const auto ok = ((!al_is_null(andv)) &&
      (!(al_has(al_head(tq), andv))) &&
      (al_is_null(orv) || (!(al_has(al_tail(tq), orv)))));
    const auto vs = al_if((two == int64_t{1}), [&]() { return al_list(al_nth(int64_t{4}, g), al_nth(int64_t{5}, g)); }, [&]() { return al_list(al_get(vb_m, al_nth(int64_t{5}, g))); });
    return xa_air_r2u64_gd_bad(
      al_tail(ks),
      m,
      def_m,
      vb_m,
      w_m,
      tq,
      two,
      al_if(al_truthy(ok), [&]() { return bad_m; }, [&]() { return xa_air_r2u64_gd_mark(vs, w_m, bad_m); })
    );
  }
}

/// Puts every web member name of `vs` into `bad-m`.
// local
[[nodiscard]] AlVal xa_air_r2u64_gd_mark(auto vs, auto w_m, auto bad_m) {
  if (al_is_null(vs)) {
    return bad_m;
  } else if ((!al_is_pair(al_head(vs))) && (!al_is_null(al_head(vs))) && al_has(w_m, al_head(vs))) {
    return xa_air_r2u64_gd_mark(al_tail(vs), w_m, al_put(bad_m, al_head(vs), true));
  } else {
    return xa_air_r2u64_gd_mark(al_tail(vs), w_m, bad_m);
  }
}

/// Canonical operand for arm equivalence: an `h.const` fixnum var becomes its immediate.
// local
[[nodiscard]] AlVal xa_air_r2u64_cq(auto op, auto hc_m) {
  if (al_eq(xa_air_v_op_tag(op), al_sym("var")) && al_has(hc_m, xa_air_v_op_arg1(op))) {
    return al_list(al_sym("imm-i"), al_get(hc_m, xa_air_v_op_arg1(op)));
  } else {
    return op;
  }
}

/// True when operand `op` is `(var vn)`.
// local
[[nodiscard]] AlVal xa_air_r2u64_isv(auto op, auto vn) {
  return ((!al_is_null(vn)) &&
    al_eq(xa_air_v_op_tag(op), al_sym("var")) &&
    al_equal(xa_air_v_op_arg1(op), vn));
}

/// Reversed `(dst a b)` selects of arm `iv` on condition `cv`, or 'bad when the arm holds unexpected ops or >1 store/call
/// (`mode`: 0=fast cmp, 1=slow cmp, 2=fast vec-set, 3=slow vec-set).
// local
[[nodiscard]] AlVal xa_air_r2u64_arm_sels(std::vector<AlVal> iv, int64_t i, int64_t n, auto cv, auto stv, int64_t mode, auto seen, auto hc_m, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto ds = xa_air_inst_dsts(ins);
    const auto d0 = al_if((al_is_pair(ds) && al_is_null(al_tail(ds))), [&]() { return xa_air_v_dst_name(al_head(ds)); }, [&]() { return nullptr; });
    const auto na = xa_list_len(as);
    const auto rn = al_if((al_is_pair(as) && al_eq(xa_air_v_op_tag(al_head(as)), al_sym("imm-sym"))), [&]() { return al_str(xa_air_v_op_arg1(al_head(as))); }, [&]() { return ""; });
    if ((mode < int64_t{2}) &&
      (!al_is_null(d0)) &&
      al_equal(op, "l.select") &&
      (na == int64_t{3}) &&
      al_truthy(xa_air_r2u64_isv(al_nth(int64_t{0}, as), cv))) {
      return xa_air_r2u64_arm_sels(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        cv,
        stv,
        mode,
        seen,
        hc_m,
        al_cons(al_list(
          d0,
          xa_air_r2u64_cq(al_nth(int64_t{1}, as), hc_m),
          xa_air_r2u64_cq(al_nth(int64_t{2}, as), hc_m)
        ), acc)
      );
    } else if ((!al_is_null(d0)) && al_truthy(xa_air_r2u64_pure_op_p(op))) {
      return xa_air_r2u64_arm_sels(iv, al_fx_add(i, int64_t{1}), n, cv, stv, mode, seen, hc_m, acc);
    } else if ((mode == int64_t{2}) &&
      (!al_truthy(seen)) &&
      (al_equal(op, "l.storex") || al_equal(op, "l.store")) &&
      (na > int64_t{0}) &&
      al_truthy(xa_air_r2u64_isv(al_nth(al_fx_sub(na, int64_t{1}), as), stv))) {
      return xa_air_r2u64_arm_sels(iv, al_fx_add(i, int64_t{1}), n, cv, stv, mode, true, hc_m, acc);
    } else if ((!al_truthy(seen)) &&
      (!al_is_null(d0)) &&
      al_equal(op, "call.rt") &&
      (((mode == int64_t{1}) && (!al_is_null(xa_air_r2u64_gen_cmp_op(rn)))) ||
        ((mode == int64_t{3}) &&
          (al_equal(rn, "rt_fbip_i64_vec_set") || al_equal(rn, "rt_b_i64_vec_set"))))) {
      return xa_air_r2u64_arm_sels(iv, al_fx_add(i, int64_t{1}), n, cv, stv, mode, true, hc_m, acc);
    } else {
      return al_sym("bad");
    }
  }
}

/// Slow-arm boolean: dst of `(l.ne (l.val.bits r) (i 7))` over a generic-compare result `r`, else nil.
// local
[[nodiscard]] AlVal xa_air_r2u64_slow_bool(std::vector<AlVal> iv, int64_t i, int64_t n, auto r, auto b) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto ds = xa_air_inst_dsts(ins);
    const auto d0 = al_if((al_is_pair(ds) && al_is_null(al_tail(ds))), [&]() { return xa_air_v_dst_name(al_head(ds)); }, [&]() { return nullptr; });
    if ((!al_is_null(d0)) &&
      al_is_null(r) &&
      al_equal(op, "call.rt") &&
      al_is_pair(as) &&
      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("imm-sym")) &&
      (!al_is_null(xa_air_r2u64_gen_cmp_op(al_str(xa_air_v_op_arg1(al_head(as))))))) {
      return xa_air_r2u64_slow_bool(iv, al_fx_add(i, int64_t{1}), n, d0, b);
    } else if ((!al_is_null(d0)) &&
      al_is_null(b) &&
      al_equal(op, "l.val.bits") &&
      al_is_pair(as) &&
      al_truthy(xa_air_r2u64_isv(al_head(as), r))) {
      return xa_air_r2u64_slow_bool(iv, al_fx_add(i, int64_t{1}), n, r, d0);
    } else if ((!al_is_null(d0)) &&
      al_equal(op, "l.ne") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_truthy(xa_air_r2u64_isv(al_nth(int64_t{0}, as), b)) &&
      al_equal(al_nth(int64_t{1}, as), sexp(al_sym("imm-i"), int64_t{7}))) {
      return d0;
    } else {
      return xa_air_r2u64_slow_bool(iv, al_fx_add(i, int64_t{1}), n, r, b);
    }
  }
}

/// `(list dst vec idx)` of the first `rt_fbip_i64_vec_set` / `rt_b_i64_vec_set` call in `iv`, else nil.
// local
[[nodiscard]] AlVal xa_air_r2u64_vset_call(std::vector<AlVal> iv, int64_t i, int64_t n) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto as = xa_air_inst_args(ins);
    const auto ds = xa_air_inst_dsts(ins);
    if (al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "call.rt") &&
      al_is_pair(ds) &&
      al_is_null(al_tail(ds)) &&
      (xa_list_len(as) == int64_t{4}) &&
      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("imm-sym")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("var")) &&
      al_truthy([&]() -> AlVal {
        const auto rn = al_str(xa_air_v_op_arg1(al_head(as)));
        return (al_equal(rn, "rt_fbip_i64_vec_set") || al_equal(rn, "rt_b_i64_vec_set"));
      }())) {
      return al_list(
        xa_air_v_dst_name(al_head(ds)),
        xa_air_v_op_arg1(al_nth(int64_t{1}, as)),
        xa_air_v_op_arg1(al_nth(int64_t{2}, as))
      );
    } else {
      return xa_air_r2u64_vset_call(iv, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// Pairs fast/slow selects position-wise (equal canonical arms) into `sp` (fast dst -> slow dst), or nil.
// local
[[nodiscard]] AlVal xa_air_r2u64_pair_sels(auto fs, auto ss, auto sp) {
  if (al_is_null(fs) && al_is_null(ss)) {
    return sp;
  } else if (al_is_null(fs) || al_is_null(ss)) {
    return nullptr;
  } else if (al_equal(al_nth(int64_t{1}, al_head(fs)), al_nth(int64_t{1}, al_head(ss))) &&
    al_equal(al_nth(int64_t{2}, al_head(fs)), al_nth(int64_t{2}, al_head(ss)))) {
    return xa_air_r2u64_pair_sels(
      al_tail(fs),
      al_tail(ss),
      al_put(sp, al_nth(int64_t{0}, al_head(fs)), al_nth(int64_t{0}, al_head(ss)))
    );
  } else {
    return nullptr;
  }
}

/// Operand equality across arms: canonical equality, the arm conditions, paired selects, or vec-set result vs vector.
// local
[[nodiscard]] AlVal xa_air_r2u64_op_eq(auto f, auto s, auto fc, auto sc, auto sp, auto vs) {
  const auto fv = al_if(al_eq(xa_air_v_op_tag(f), al_sym("var")), [&]() { return xa_air_v_op_arg1(f); }, [&]() { return nullptr; });
  const auto sv = al_if(al_eq(xa_air_v_op_tag(s), al_sym("var")), [&]() { return xa_air_v_op_arg1(s); }, [&]() { return nullptr; });
  return (al_equal(f, s) ||
    ((!al_is_null(fv)) &&
      (!al_is_null(sv)) &&
      (((!al_is_null(fc)) && al_equal(fv, fc) && al_equal(sv, sc)) ||
        (al_has(sp, fv) && al_equal(al_get(sp, fv), sv)) ||
        ((!al_is_null(vs)) && al_equal(sv, al_head(vs)) && al_equal(fv, al_nth(int64_t{1}, vs))))));
}

/// Edge args equal across arms; a slow `(i 0)` may feed a `pwf_` writable-flag param (a conservative flag).
// local
[[nodiscard]] AlVal xa_air_r2u64_eargs_eq(auto fa, auto sa, auto ps, auto fc, auto sc, auto sp, auto vs, auto hc_m) {
  if (al_is_null(fa) && al_is_null(sa)) {
    return true;
  } else if (al_is_null(fa) || al_is_null(sa)) {
    return nullptr;
  } else if (al_truthy(xa_air_r2u64_op_eq(
      xa_air_r2u64_cq(al_head(fa), hc_m),
      xa_air_r2u64_cq(al_head(sa), hc_m),
      fc,
      sc,
      sp,
      vs
    )) ||
    (al_equal(al_head(sa), sexp(al_sym("imm-i"), int64_t{0})) &&
      al_is_pair(ps) &&
      al_truthy([&]() -> AlVal {
        const auto pn = al_str(xa_air_v_param_name(al_head(ps)));
        return ((al_len(pn) > int64_t{4}) && al_equal(al_sub(pn, int64_t{0}, int64_t{4}), "pwf_"));
      }()))) {
    return xa_air_r2u64_eargs_eq(
      al_tail(fa),
      al_tail(sa),
      al_if(al_is_pair(ps), [&]() { return al_tail(ps); }, [&]() { return nullptr; }),
      fc,
      sc,
      sp,
      vs,
      hc_m
    );
  } else {
    return nullptr;
  }
}

/// Terminator operands equal across arms (same targets; see `xa-air-r2u64-eargs-eq` / `xa-air-r2u64-op-eq`).
// local
[[nodiscard]] AlVal xa_air_r2u64_tm_eq(auto fo, auto so, auto fc, auto sc, auto sp, auto vs, auto hc_m, auto blkidx, std::vector<AlVal> blocks) {
  if (al_is_null(fo) && al_is_null(so)) {
    return true;
  } else if (al_is_null(fo) || al_is_null(so)) {
    return nullptr;
  } else if (al_eq(xa_air_v_op_tag(al_head(fo)), al_sym("blk-ref"))) {
    const auto tb = al_get(blkidx, al_str(xa_air_v_op_arg1(al_head(fo))));
    return al_and(
      (!al_is_null(tb)),
      [&]() -> AlVal {
        return al_and(
          al_eq(xa_air_v_op_tag(al_head(so)), al_sym("blk-ref")),
          [&]() -> AlVal {
            return al_and(
              al_equal(al_str(xa_air_v_op_arg1(al_head(fo))), al_str(xa_air_v_op_arg1(al_head(so)))),
              [&]() -> AlVal {
                return al_and(
                  xa_air_r2u64_eargs_eq(
                    xa_air_v_op_arg2(al_head(fo)),
                    xa_air_v_op_arg2(al_head(so)),
                    xa_air_blk_params(al_vec_ref(blocks, tb)),
                    fc,
                    sc,
                    sp,
                    vs,
                    hc_m
                  ),
                  [&]() -> AlVal {
                    return xa_air_r2u64_tm_eq(al_tail(fo), al_tail(so), fc, sc, sp, vs, hc_m, blkidx, blocks);
                  }
                );
              }
            );
          }
        );
      }
    );
  } else if (al_truthy(xa_air_r2u64_op_eq(
    xa_air_r2u64_cq(al_head(fo), hc_m),
    xa_air_r2u64_cq(al_head(so), hc_m),
    fc,
    sc,
    sp,
    vs
  ))) {
    return xa_air_r2u64_tm_eq(al_tail(fo), al_tail(so), fc, sc, sp, vs, hc_m, blkidx, blocks);
  } else {
    return nullptr;
  }
}

/// True when guard arms `fb` (fast compare `fc` / store of `stv`) and `sb` (runtime slow path) reach the same
/// continuation once the compare/store is exact, so the guard may fold to `jump fb` (path-specialized arms keep guard).
// local
[[nodiscard]] AlVal xa_air_r2u64_arms_eq_p(std::vector<AlVal> blocks, auto blkidx, int64_t fb, int64_t sb, auto fc, auto stv, auto def_m, auto vb_m, auto hc_m) {
  const auto fbk = al_vec_ref(blocks, fb);
  const auto sbk = al_vec_ref(blocks, sb);
  const auto fiv = xa_air_blk_insts(fbk);
  const auto siv = xa_air_blk_insts(sbk);
  const auto sc = xa_air_r2u64_slow_bool(siv, int64_t{0}, al_len(siv), nullptr, nullptr);
  const auto vs = al_if(al_is_null(stv), [&]() { return nullptr; }, [&]() { return xa_air_r2u64_vset_call(siv, int64_t{0}, al_len(siv)); });
  const auto fm = (al_is_null(stv) ? int64_t{0} : int64_t{2});
  const auto sm = (al_is_null(stv) ? int64_t{1} : int64_t{3});
  const auto fs = xa_air_r2u64_arm_sels(fiv, int64_t{0}, al_len(fiv), fc, stv, fm, nullptr, hc_m, nullptr);
  const auto ss = xa_air_r2u64_arm_sels(
    siv,
    int64_t{0},
    al_len(siv),
    sc,
    nullptr,
    sm,
    nullptr,
    hc_m,
    nullptr
  );
  const auto ft = xa_air_blk_term(fbk);
  const auto st = xa_air_blk_term(sbk);
  const auto sp = al_if((al_eq(fs, al_sym("bad")) || al_eq(ss, al_sym("bad"))), [&]() { return nullptr; }, [&]() { return xa_air_r2u64_pair_sels(fs, ss, AlMap{}); });
  return al_and(
    (!al_is_null(sp)),
    [&]() -> AlVal {
      return al_and(
        (!al_is_null(ft)),
        [&]() -> AlVal {
          return al_and(
            (!al_is_null(st)),
            [&]() -> AlVal {
              return al_and(
                al_equal(al_str(xa_air_term_op(ft)), al_str(xa_air_term_op(st))),
                [&]() -> AlVal {
                  return al_and(
                    (al_is_null(fc) || (!al_is_null(sc))),
                    [&]() -> AlVal {
                      return al_and(
                        al_or(
                          al_is_null(stv),
                          [&]() -> AlVal {
                            return al_and(
                              (!al_is_null(vs)),
                              [&]() -> AlVal {
                                return xa_air_r2u64_store_match_p(
                                  fiv,
                                  int64_t{0},
                                  al_len(fiv),
                                  stv,
                                  al_nth(int64_t{1}, vs),
                                  al_nth(int64_t{2}, vs),
                                  def_m,
                                  vb_m,
                                  hc_m
                                );
                              }
                            );
                          }
                        ),
                        [&]() -> AlVal {
                          return xa_air_r2u64_tm_eq(
                            xa_air_term_args(ft),
                            xa_air_term_args(st),
                            fc,
                            sc,
                            sp,
                            vs,
                            hc_m,
                            blkidx,
                            blocks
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

/// Guard blocks whose arms are equivalent: `b -> fb name` over `m` entries (`iset` 1 = vec-set entries).
[[nodiscard]] AlVal xa_air_r2u64_eqb(auto ks, auto m, int64_t iset, std::vector<AlVal> blocks, auto blkidx, auto def_m, auto vb_m, auto hc_m, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto e = al_get(m, al_head(ks));
    const auto bo = ((iset == int64_t{1}) ? int64_t{2} : int64_t{9});
    const auto b = al_nth(bo, e);
    const auto fb = al_nth(al_fx_add(bo, int64_t{1}), e);
    const auto sb = al_nth(al_fx_add(bo, int64_t{2}), e);
    const auto ok = xa_air_r2u64_arms_eq_p(
      blocks,
      blkidx,
      fb,
      sb,
      al_if((iset == int64_t{1}), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{6}, e); }),
      al_if((iset == int64_t{1}), [&]() { return al_nth(int64_t{1}, e); }, [&]() { return nullptr; }),
      def_m,
      vb_m,
      hc_m
    );
    return xa_air_r2u64_eqb(
      al_tail(ks),
      m,
      iset,
      blocks,
      blkidx,
      def_m,
      vb_m,
      hc_m,
      al_if(al_truthy(ok), [&]() { return al_put(acc, b, al_str(xa_air_blk_name(al_vec_ref(blocks, fb)))); }, [&]() { return acc; })
    );
  }
}

/// True when generic-compare operand `v` is a raw web member or a proven fixnum.
// local
[[nodiscard]] AlVal xa_air_r2u64_fxop_p(auto v, auto rmap, auto valtbl, auto hc_m) {
  return al_and(
    (!al_is_null(v)),
    [&]() -> AlVal {
      return al_and(
        (!al_is_pair(v)),
        [&]() -> AlVal {
          return al_or(
            al_has(rmap, v),
            [&]() -> AlVal {
              return xa_air_r2u64_val_fix_p(al_list(al_sym("var"), v), valtbl, hc_m);
            }
          );
        }
      );
    }
  );
}

/// Counts `(var x)` operand uses in `ops` (edge args and switch arms included) into `m`.
[[nodiscard]] AlVal xa_air_r2u64_ucnt_ops(auto ops, auto m) {
  if (al_is_null(ops)) {
    return m;
  } else {
    const auto op = al_head(ops);
    const auto tg = xa_air_v_op_tag(op);
    if (al_eq(tg, al_sym("var"))) {
      const auto vn = xa_air_v_op_arg1(op);
      const auto c = al_get(m, vn);
      return xa_air_r2u64_ucnt_ops(
        al_tail(ops),
        al_put(m, vn, al_if(al_is_null(c), [&]() { return int64_t{1}; }, [&]() { return al_fx_add(c, int64_t{1}); }))
      );
    } else if (al_eq(tg, al_sym("blk-ref"))) {
      return xa_air_r2u64_ucnt_ops(xa_append_fast(al_nth(int64_t{2}, op), al_tail(ops)), m);
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      return xa_air_r2u64_ucnt_ops(al_cons(al_nth(int64_t{2}, op), al_tail(ops)), m);
    } else {
      return xa_air_r2u64_ucnt_ops(al_tail(ops), m);
    }
  }
}

/// Operand use counts over all instructions and terminators of `blocks[b..nb)`.
[[nodiscard]] AlVal xa_air_r2u64_ucnt_blks(std::vector<AlVal> blocks, int64_t b, int64_t nb, int64_t i, auto m) {
  if (b >= nb) {
    return m;
  } else if (i >= al_len(xa_air_blk_insts(al_vec_ref(blocks, b)))) {
    const auto tm = xa_air_blk_term(al_vec_ref(blocks, b));
    return xa_air_r2u64_ucnt_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      int64_t{0},
      al_if(al_is_null(tm), [&]() { return m; }, [&]() { return xa_air_r2u64_ucnt_ops(xa_air_term_args(tm), m); })
    );
  } else {
    return xa_air_r2u64_ucnt_blks(
      blocks,
      b,
      nb,
      al_fx_add(i, int64_t{1}),
      xa_air_r2u64_ucnt_ops(
        xa_air_inst_args(al_vec_ref(xa_air_blk_insts(al_vec_ref(blocks, b)), i)),
        m
      )
    );
  }
}

/// Equivalent-arm generic-compare sites per guard `eqv`.
[[nodiscard]] AlVal xa_air_r2u64_gvc(auto ks, auto gc_m, auto eqb, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto e = al_nth(int64_t{0}, al_get(gc_m, al_head(ks)));
    const auto c = al_get(acc, e);
    return xa_air_r2u64_gvc(
      al_tail(ks),
      gc_m,
      eqb,
      al_if(al_has(eqb, al_head(ks)), [&]() { return al_put(acc, e, al_if(al_is_null(c), [&]() { return int64_t{1}; }, [&]() { return al_fx_add(c, int64_t{1}); })); }, [&]() { return acc; })
    );
  }
}

/// Guard plan over equivalent-arm compare guards: fold (`jf`: `b -> fb name`) when both operands are exact; else drop
/// the exact operand's tag from a two-var guard (`go`: orv -> kept bits var) when its chain feeds only such branches.
[[nodiscard]] AlVal xa_air_r2u64_gplan(auto ks, auto gc_m, auto eqb, auto rmap, auto valtbl, auto hc_m, auto def_m, auto ucnt, auto vc, auto jf, auto go) {
  if (al_is_null(ks)) {
    return al_cons(jf, go);
  } else {
    const auto b = al_head(ks);
    const auto e = al_get(gc_m, b);
    const auto eqv = al_nth(int64_t{0}, e);
    const auto orv = al_nth(int64_t{1}, e);
    const auto f0 = xa_air_r2u64_fxop_p(al_nth(int64_t{4}, e), rmap, valtbl, hc_m);
    const auto f1 = al_or(
      al_is_null(al_nth(int64_t{3}, e)),
      [&]() -> AlVal {
        return xa_air_r2u64_fxop_p(al_nth(int64_t{5}, e), rmap, valtbl, hc_m);
      }
    );
    const auto andv = xa_air_r2u64_def_bin(def_m, eqv, "l.eq", sexp(al_sym("imm-i"), int64_t{0}));
    const auto solo = ((!al_is_null(andv)) &&
      (!al_is_null(orv)) &&
      al_equal(al_get(ucnt, eqv), al_get(vc, eqv)) &&
      al_equal(al_get(ucnt, andv), int64_t{1}) &&
      al_equal(al_get(ucnt, orv), int64_t{1}));
    return xa_air_r2u64_gplan(
      al_tail(ks),
      gc_m,
      eqb,
      rmap,
      valtbl,
      hc_m,
      def_m,
      ucnt,
      vc,
      al_if((al_has(eqb, b) && al_truthy(f0) && al_truthy(f1)), [&]() { return al_put(jf, b, al_get(eqb, b)); }, [&]() { return jf; }),
      [&]() -> AlVal {
        if ((!(al_has(eqb, b))) || (al_truthy(f0) && al_truthy(f1)) || (!al_truthy(solo))) {
          return go;
        } else if (al_has(rmap, al_nth(int64_t{4}, e))) {
          return al_put(go, orv, al_nth(int64_t{3}, e));
        } else if (al_has(rmap, al_nth(int64_t{5}, e))) {
          return al_put(go, orv, al_nth(int64_t{2}, e));
        } else {
          return go;
        }
      }()
    );
  }
}

