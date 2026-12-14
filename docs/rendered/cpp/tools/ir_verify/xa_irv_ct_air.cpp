// [Alien pure view (cpp) | 261 fns, 0 structs | 0 effectful]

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
inline int64_t al_string_find(const std::string& s, const std::string& pat, int64_t start) {
  if (start < 0 || static_cast<std::size_t>(start) > s.size()) return -1;
  const auto pos = s.find(pat, static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}

/// Maps keyed by registers, stack offsets, parameter indices or instruction indices.
using XctAmap = std::unordered_map<AlVal, AlVal>;

[[nodiscard]] bool xct_known_p(auto v);
[[nodiscard]] AlVal xct_po_join(auto a, auto b);
[[nodiscard]] bool xct_same_p(auto a, auto b);
[[nodiscard]] bool xct_scalar_p(auto v);
[[nodiscard]] AlVal xct_lb_sub(auto a, auto b, bool sub_p, auto r);
[[nodiscard]] bool xct_nfx_k_p(auto a, auto b);
[[nodiscard]] int64_t xct_tz(AlVal v, int64_t i);
[[nodiscard]] std::tuple<AlVal, AlVal> xct_rg_read_word(XaiCfgMap c, XaiStrList ids, auto objrel, int64_t w);
[[nodiscard]] XaiCfgMap xct_rg_join_loop(XaiCfgMap c, XaiStrList ids, auto objrel, auto s, auto fx);
[[nodiscard]] XaiCfgMap xct_hp_join_all(XaiCfgMap c, auto s, auto fx);
[[nodiscard]] XaiCfgMap xct_rg_write_all(XaiCfgMap c, XaiStrList ids, auto s, auto fx);
[[nodiscard]] XaiCfgMap xct_fld_kill(XaiCfgMap c, std::string id);
[[nodiscard]] AlVal xct_fld_load(XaiCfgMap c, XaiStrList ids, auto objrel, int64_t w);
[[nodiscard]] bool xct_tc_val_slot_p(int64_t off);
[[nodiscard]] bool xct_const_cell_p(auto lbl);
[[nodiscard]] AlVal xct_ptr_av(std::string id, std::string kind);
[[nodiscard]] std::tuple<AlVal, AlVal> xct_rt_sbpush_span(XaiCfgMap c, bool slice_p, std::string name, std::vector<AlVal> args, std::string site, std::string where);
[[nodiscard]] std::tuple<AlVal, AlVal> xct_rt_sbstr(XaiCfgMap c, std::string name, auto a0, std::string site, std::string where);
[[nodiscard]] std::tuple<AlVal, AlVal> xct_rt_strcopy(XaiCfgMap c, std::string name, std::vector<AlVal> args, std::string site, std::string where);
[[nodiscard]] AlVal xct_ln_sums(auto a, auto b);
[[nodiscard]] AlVal xct_sub_lens(auto ln, auto a1, auto a2);
[[nodiscard]] std::tuple<AlVal, AlVal> xct_rt_ntt(XaiCfgMap c, std::string name, std::vector<AlVal> args, std::string site, std::string where);
[[nodiscard]] std::tuple<AlVal, AlVal> xct_rt_pqmul(XaiCfgMap c, std::string name, std::vector<AlVal> args, std::string site, std::string where);
[[nodiscard]] std::tuple<AlVal, AlVal> xct_rt_ecc(XaiCfgMap c, std::string name, std::vector<AlVal> args, std::string site, std::string where);
[[nodiscard]] std::tuple<AlVal, AlVal> xct_rt_keccak(XaiCfgMap c, std::string name, std::vector<AlVal> args, std::string site, std::string where);
[[nodiscard]] std::tuple<AlVal, AlVal> xct_rt_hmac(XaiCfgMap c, std::string name, std::vector<AlVal> args, std::string site, std::string where);
[[nodiscard]] std::tuple<AlVal, AlVal> xct_rt_sha256_mid(XaiCfgMap c, std::string name, std::vector<AlVal> args, std::string site, std::string where);
[[nodiscard]] std::tuple<AlVal, AlVal> xct_rt_blake2b(XaiCfgMap c, std::string name, std::vector<AlVal> args, std::string site, std::string where);
[[nodiscard]] std::tuple<AlVal, AlVal> xct_rt_aead(XaiCfgMap c, std::string kind, std::string name, std::vector<AlVal> args, std::string site, std::string where);
[[nodiscard]] bool xct_exact_nil_p(auto v);
[[nodiscard]] std::tuple<AlVal, AlVal> xct_rt_argon2_fill(XaiCfgMap c, std::string name, std::vector<AlVal> args, std::string site, std::string where);
[[nodiscard]] std::tuple<AlVal, AlVal> xct_rt_sslot_aead_into(XaiCfgMap c, bool opn, std::string name, std::vector<AlVal> args, std::string site, std::string where);
[[nodiscard]] std::tuple<AlVal, AlVal> xct_rt_sslot_quic(XaiCfgMap c, bool opn, std::string name, std::vector<AlVal> args, std::string site, std::string where);
[[nodiscard]] std::tuple<AlVal, AlVal> xct_rt_sslot_tls13(XaiCfgMap c, bool opn, std::string name, std::vector<AlVal> args, std::string site, std::string where);
[[nodiscard]] std::tuple<AlVal, AlVal> xct_rt_modexp(XaiCfgMap c, std::string name, std::vector<AlVal> args, std::string site, std::string where);
[[nodiscard]] AlVal xct_hash_ln(std::string name, auto a3);
[[nodiscard]] int64_t xct_last_colon(std::string s, int64_t i);
[[nodiscard]] AlVal xct_parse_idx_list(std::string s, int64_t i, int64_t acc, bool have, std::vector<AlVal> out, XctAmap ovr);
[[nodiscard]] bool xct_struct_open_p(std::string s, int64_t i);
[[nodiscard]] AlVal xct_parse_struct(std::string s, int64_t i);
[[nodiscard]] AlVal xct_parse_fields(std::string s, int64_t i, auto mode, std::vector<AlVal> acc);
[[nodiscard]] bool xct_facts_has_p(auto fs, std::string key);
[[nodiscard]] bool xct_facts_kind_p(auto fs, std::string k);
[[nodiscard]] std::tuple<AlVal, AlVal> xct_entry_av(XaiCfgMap c, auto kind, std::string id, bool secret);
[[nodiscard]] std::tuple<AlVal, AlVal> xct_entry_struct(XaiCfgMap c, auto spec, std::string id);
[[nodiscard]] std::tuple<AlVal, AlVal> xct_entry_fields(XaiCfgMap c, std::vector<AlVal> fs, std::string id, bool raw_p, int64_t off, int64_t k, XctAmap m);
[[nodiscard]] std::tuple<AlVal, AlVal> xct_entry_field(XaiCfgMap c, auto f, std::string id, bool raw_p);
[[nodiscard]] AlVal xct_parse_blocks_loop(std::vector<AlVal> bs, std::vector<AlVal> acc, XaiCfgMap bm, std::string name, auto params);
[[nodiscard]] AlVal xct_ssa_err(std::vector<AlVal> blocks);
[[nodiscard]] AlVal xct_ssa_names_err(std::vector<AlVal> names, XctAmap seen);
[[nodiscard]] AlVal xct_tag0_refine(XaiCfgMap c, std::string n, auto v);
[[nodiscard]] std::vector<AlVal> xct_cars(std::vector<AlVal> xs, std::vector<AlVal> acc);
[[nodiscard]] bool xct_word_ty_p(std::string ty);
[[nodiscard]] bool xct_idx_nn_p(XaiCfgMap c, auto x, auto idx);
[[nodiscard]] bool xct_store_taint(XaiCfgMap c, auto v);
[[nodiscard]] bool xct_off_nn_p(XaiCfgMap c, std::string vn);
[[nodiscard]] XaiCfgMap xct_eval_alloc_fill(XaiCfgMap c, std::string dst, std::string site, std::vector<AlVal> args);
[[nodiscard]] AlVal xct_hconst_int(auto n);
[[nodiscard]] AlVal xct_eval_multi(XaiCfgMap c, std::string op, std::vector<AlVal> dsts, std::vector<AlVal> args);
[[nodiscard]] AlVal xct_eval_tcstore(XaiCfgMap c, std::vector<AlVal> args);
[[nodiscard]] AlVal xct_eval_mem(XaiCfgMap c, std::string op, std::vector<AlVal> args);
[[nodiscard]] AlVal xct_sym_name(auto x);
[[nodiscard]] AlVal xct_eval_call(XaiCfgMap c, std::string op, std::vector<AlVal> dsts, std::vector<AlVal> args);
[[nodiscard]] std::tuple<AlVal, AlVal> xct_do_call(XaiCfgMap c, std::string op, std::vector<AlVal> args, std::string dst);
[[nodiscard]] std::vector<AlVal> xct_param_nn(XaiCfgMap c, std::vector<AlVal> ps, std::vector<AlVal> args, std::vector<AlVal> avs, std::vector<AlVal> acc);
[[nodiscard]] XaiCfgMap xct_edge_facts(XaiCfgMap c, std::string bname, std::vector<AlVal> extra, XctAmap ps);
[[nodiscard]] XaiCfgMap xct_bind_params(XaiCfgMap c, std::vector<AlVal> ps, std::vector<AlVal> avs);
[[nodiscard]] std::pair<std::vector<AlVal>, std::vector<AlVal>> xct_br_facts(XaiCfgMap c, auto cond_x);
[[nodiscard]] bool xct_fact_redef_p(XctAmap defs, std::string k);
[[nodiscard]] std::tuple<AlVal, AlVal> xct_call_fn(XaiCfgMap c, std::string name, std::vector<AlVal> avs0);
[[nodiscard]] XaiCfgMap xct_noret_check(XaiCfgMap c, std::string who, auto r);

/// True for an integer that fits the 61-bit fixnum range (BigInt literals and floats are never fixnums).
[[nodiscard]] bool xct_fix_p(auto x) {
  return (al_is_int(x) &&
    (x >= int64_t{-1152921504606846976LL}) &&
    (x < int64_t{1152921504606846976LL}));
}

/// Build a normalized abstract value: a fully known value is always public.
[[nodiscard]] AlVal xct_mk(auto s, int64_t kz, int64_t ko, auto hz, auto fx, auto rs, auto so) {
  const auto full = al_and(hz, [&]() -> AlVal { return ((kz | ko) == int64_t{65535}); });
  return std::vector<AlVal>{
    al_if(al_truthy(full), [&]() { return nullptr; }, [&]() { return s; }),
    kz,
    ko,
    hz,
    al_if(al_truthy(full), [&]() { return true; }, [&]() { return fx; }),
    rs,
    so,
    hz,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
  };
}

/// Secret flag of an abstract value.
[[nodiscard]] AlVal xct_s(auto v) {
  return al_at_c<0>(v);
}

/// Known-zero mask of bits 0..15.
[[nodiscard]] int64_t xct_kz(auto v) {
  return al_at_c<1>(v);
}

/// Known-one mask of bits 0..15.
[[nodiscard]] int64_t xct_ko(auto v) {
  return al_at_c<2>(v);
}

/// True when bits 16..63 are known zero.
[[nodiscard]] AlVal xct_hz(auto v) {
  return al_at_c<3>(v);
}

/// True when the value lies in the signed 61-bit fixnum range.
[[nodiscard]] AlVal xct_fx(auto v) {
  return al_at_c<4>(v);
}

/// Region set the value may point into (nil = not a pointer).
[[nodiscard]] AlVal xct_rs(auto v) {
  return al_at_c<5>(v);
}

/// Stack offset of a stack pointer (Level B), or nil.
[[nodiscard]] AlVal xct_so(auto v) {
  return al_at_c<6>(v);
}

/// True when the value is known non-negative.
[[nodiscard]] AlVal xct_nn(auto v) {
  return al_at_c<7>(v);
}

/// Object position of a pointer (exact, (lb) or nil).
[[nodiscard]] AlVal xct_po(auto v) {
  return al_at_c<8>(v);
}

/// Possible exact byte lengths of the string v points to, when v is a tagged string pointer (object position 2).
[[nodiscard]] AlVal xct_ln(auto v) {
  if (al_equal(xct_po(v), int64_t{2})) {
    return al_at_c<9>(v);
  } else {
    return nullptr;
  }
}

/// True for an object length/capacity word: it counts elements of an allocated object, so it is below 2^57 (no
/// virtual address space holds 2^57 bytes) and shifting it left by at most 3 stays a non-negative fixnum.
[[nodiscard]] AlVal xct_sm(auto v) {
  return al_at_c<10>(v);
}

/// Known signed lower bound of a non-negative fixnum scalar (Level B `xcb-sgn-refine`), or nil.
[[nodiscard]] AlVal xct_lb(auto v) {
  return al_at_c<11>(v);
}

/// Proven exclusive unsigned upper bound u > 0 (0 <=u v < u, Level B `xcb-uub-refine`), or nil.
[[nodiscard]] AlVal xct_uub(auto v) {
  return al_at_c<12>(v);
}

/// Effective exclusive unsigned upper bound u > 0 (0 <=u v < u) from slot 12 and known bits (hz + kz), or nil.
[[nodiscard]] AlVal xct_uub_of(auto v) {
  const auto u0 = xct_uub(v);
  const auto kb = al_if(al_truthy(xct_hz(v)), [&]() { return al_fx_add((xct_kz(v) ^ int64_t{65535}), int64_t{1}); }, [&]() { return nullptr; });
  if (al_is_int(u0) && al_is_int(kb)) {
    if (u0 < kb) {
      return u0;
    } else {
      return kb;
    }
  } else if (al_is_int(u0)) {
    return u0;
  } else if (al_is_int(kb)) {
    return kb;
  } else {
    return nullptr;
  }
}

/// Effective lower bound of a non-negative scalar `v` (from slot 11 or exact known constant), or nil.
[[nodiscard]] AlVal xct_lb_of(auto v) {
  if (al_is_int(xct_lb(v))) {
    return xct_lb(v);
  } else if (xct_known_p(v)) {
    return xct_ko(v);
  } else {
    return nullptr;
  }
}

/// Align an inclusive non-negative bound `m` down using trailing known-zero bits `kz` (up to 64-byte stride).
// local
[[nodiscard]] int64_t xct_align_max(int64_t m, int64_t kz) {
  if ((kz & int64_t{63}) == int64_t{63}) {
    return (m & int64_t{-64});
  } else if ((kz & int64_t{31}) == int64_t{31}) {
    return (m & int64_t{-32});
  } else if ((kz & int64_t{15}) == int64_t{15}) {
    return (m & int64_t{-16});
  } else if ((kz & int64_t{7}) == int64_t{7}) {
    return (m & int64_t{-8});
  } else if ((kz & int64_t{3}) == int64_t{3}) {
    return (m & int64_t{-4});
  } else if ((kz & int64_t{1}) == int64_t{1}) {
    return (m & int64_t{-2});
  } else {
    return m;
  }
}

/// Inclusive upper bound of a proven non-negative scalar `v` (from exclusive `xct-uub-of` and trailing known-zero
/// alignment bits in `kz`), or nil when unbounded.
[[nodiscard]] AlVal xct_max_of(auto v) {
  const auto u = xct_uub_of(v);
  if ((!al_is_int(u)) || (u <= int64_t{0})) {
    return nullptr;
  } else {
    return xct_align_max(al_fx_sub(u, int64_t{1}), xct_kz(v));
  }
}

/// Copy v with length set ln.
[[nodiscard]] AlVal xct_with_ln(auto v, auto ln) {
  return al_put(v, int64_t{9}, ln);
}

/// Join of two length sets: their union, or unknown (nil) when either is unknown or the union exceeds 8 lengths.
[[nodiscard]] AlVal xct_ln_join(auto a, auto b) {
  if (al_is_null(a) || al_is_null(b)) {
    return nullptr;
  } else {
    const auto u = xav_list_fold(
      [=](auto acc, auto k) -> AlVal {
        return al_put(acc, k, true);
      },
      a,
      al_map_keys(b)
    );
    if (al_len(u) > int64_t{8}) {
      return nullptr;
    } else {
      return u;
    }
  }
}

/// Copy v marked non-negative.
[[nodiscard]] AlVal xct_with_nn(auto v) {
  return al_put(v, int64_t{7}, true);
}

/// Copy v with object position po.
[[nodiscard]] AlVal xct_with_po(auto v, auto po) {
  return al_put(v, int64_t{8}, po);
}

/// The region set of an unattributed pointer.
[[nodiscard]] AlVal xct_unk_rs() {
  return al_put(AlMap{}, "unk", true);
}

/// A public value with no known bits that is not a pointer.
[[nodiscard]] AlVal xct_pub() {
  return xct_mk(nullptr, int64_t{0}, int64_t{0}, nullptr, nullptr, nullptr, nullptr);
}

/// Fail-closed top: a secret value that may point anywhere.
[[nodiscard]] AlVal xct_top() {
  return xct_mk(true, int64_t{0}, int64_t{0}, nullptr, nullptr, xct_unk_rs(), nullptr);
}

/// A secret scalar with no known bits.
[[nodiscard]] AlVal xct_sec() {
  return xct_mk(true, int64_t{0}, int64_t{0}, nullptr, nullptr, nullptr, nullptr);
}

/// Abstract value of an integer constant (BigInt constants are public with no known bits).
[[nodiscard]] AlVal xct_const(auto c) {
  if (xct_fix_p(c)) {
    const auto lo = (c & int64_t{65535});
    const auto v = xct_mk(
      nullptr,
      (lo ^ int64_t{65535}),
      lo,
      ((c >= int64_t{0}) && (c < int64_t{65536})),
      true,
      nullptr,
      nullptr
    );
    if (c >= int64_t{0}) {
      return xct_with_nn(v);
    } else {
      return v;
    }
  } else {
    return xct_pub();
  }
}

/// Copy v with a new secret flag.
[[nodiscard]] AlVal xct_with_s(auto v, auto s) {
  return al_put(v, int64_t{0}, al_if(xct_known_p(v), [&]() { return nullptr; }, [&]() { return s; }));
}

/// Copy v with a new region set and stack offset.
[[nodiscard]] AlVal xct_with_rs(auto v, auto rs, auto so) {
  return al_put(al_put(v, int64_t{5}, rs), int64_t{6}, so);
}

/// True when every bit of v is known (v is a public constant).
[[nodiscard]] bool xct_known_p(auto v) {
  return (al_truthy(xct_hz(v)) && ((xct_kz(v) | xct_ko(v)) == int64_t{65535}));
}

/// The low 3 bits (object tag) of v when all three are known, else -1.
[[nodiscard]] int64_t xct_low3(auto v) {
  if (((xct_kz(v) | xct_ko(v)) & int64_t{7}) == int64_t{7}) {
    return (xct_ko(v) & int64_t{7});
  } else {
    return int64_t{-1};
  }
}

/// True when v is statically a tagged fixnum (low 3 bits known zero), so type dispatch on it is public.
[[nodiscard]] bool xct_fixnum_p(auto v) {
  return (xct_low3(v) == int64_t{0});
}

/// Number of consecutive known low bits of v (0..16).
[[nodiscard]] int64_t xct_tknown(AlVal v, int64_t i) {
  if (i >= int64_t{16}) {
    return int64_t{16};
  } else if ((al_shr((xct_kz(v) | xct_ko(v)), i) & int64_t{1}) == int64_t{0}) {
    return i;
  } else {
    return xct_tknown(v, al_fx_add(i, int64_t{1}));
  }
}

/// Mask with the low n bits set (0 <= n <= 16).
[[nodiscard]] int64_t xct_lomask(int64_t n) {
  return al_fx_sub(al_shl(int64_t{1}, n), int64_t{1});
}

/// Union of two region sets where nil means not a pointer.
[[nodiscard]] AlVal xct_rs_union(auto a, auto b) {
  if (al_is_null(a)) {
    return b;
  } else if (al_is_null(b)) {
    return a;
  } else {
    return xav_map_union(a, b);
  }
}

/// Add the unattributed region to a region set.
[[nodiscard]] AlVal xct_rs_add_unk(auto rs) {
  return al_put(al_if(al_is_null(rs), [&]() { return AlMap{}; }, [&]() { return rs; }), "unk", true);
}

/// Region set of v once its bytes round-trip through memory or a partial rewrite: its own regions, plus the
/// unattributed region for a stack address (the frame offset is lost).
[[nodiscard]] AlVal xct_mem_rs(auto v) {
  if (al_is_null(xct_so(v))) {
    return xct_rs(v);
  } else {
    return xct_rs_add_unk(xct_rs(v));
  }
}

/// Region set rs of the words a memory access at byte offset off overlaps, as the accessed bytes carry it: an
/// unaligned access mixes the bytes of a pointer with its neighbour's, so any pointer there becomes unattributed.
[[nodiscard]] AlVal xct_span_rs(auto rs, int64_t off) {
  if (al_is_null(rs) || ((off & int64_t{7}) == int64_t{0})) {
    return rs;
  } else {
    return xct_rs_add_unk(rs);
  }
}

/// Join of two region sets at a control-flow merge: a pointer joined with a non-pointer becomes unattributed.
[[nodiscard]] AlVal xct_rs_join(auto a, auto b) {
  if (al_is_null(a) && al_is_null(b)) {
    return nullptr;
  } else if (al_is_null(a) || al_is_null(b)) {
    return al_put(xct_rs_union(a, b), "unk", true);
  } else {
    return xav_map_union(a, b);
  }
}

/// Monotonic finite-height upper-bound join for `slot 12` (`uub`): preserves exact `u` when both sides agree or one
/// side is a known constant `< u`, otherwise jumps up through a 9-level power-of-two ladder to guarantee O(1) fixpoint.
// local
[[nodiscard]] AlVal xct_uub_ladder(int64_t u) {
  if (u <= int64_t{16}) {
    return int64_t{16};
  } else if (u <= int64_t{32}) {
    return int64_t{32};
  } else if (u <= int64_t{64}) {
    return int64_t{64};
  } else if (u <= int64_t{128}) {
    return int64_t{128};
  } else if (u <= int64_t{256}) {
    return int64_t{256};
  } else if (u <= int64_t{512}) {
    return int64_t{512};
  } else if (u <= int64_t{1024}) {
    return int64_t{1024};
  } else if (u <= int64_t{4096}) {
    return int64_t{4096};
  } else {
    return nullptr;
  }
}

/// Join two optional exclusive unsigned upper bounds (`a`/`b` abstract values, `ua`/`ub` effective `xct-uub-of`).
/// Keeps slot 12 nil when neither side carries an explicit bound (known bits already capture `0|k`), adopts an explicit
/// bound `sb`/`sa` verbatim when it covers the other side's known-bit bound, and ladders distinct explicit bounds.
// local
[[nodiscard]] AlVal xct_uub_join(auto a, auto b, auto ua, auto ub) {
  const auto sa = xct_uub(a);
  const auto sb = xct_uub(b);
  if ((!al_is_int(ua)) || (!al_is_int(ub))) {
    return nullptr;
  } else if (al_is_null(sa) && al_is_null(sb)) {
    return nullptr;
  } else if (al_is_int(sa) && (al_is_null(sb) || (sb <= sa)) && (ub <= sa)) {
    return sa;
  } else if (al_is_null(sa) && al_is_int(sb) && (ua <= sb)) {
    return sb;
  } else if (al_is_int(sa) && al_is_int(sb) && (sa == sb)) {
    return sa;
  } else if (ua == ub) {
    return ua;
  } else if (xct_known_p(a) && (xct_ko(a) < ub)) {
    return ub;
  } else if (xct_known_p(b) && (xct_ko(b) < ua)) {
    return ua;
  } else {
    return xct_uub_ladder(al_if((ua > ub), [&]() { return ua; }, [&]() { return ub; }));
  }
}

/// Least upper bound of two abstract values (nil is bottom = not yet reached).
/// Joining a heap pointer with the exact tagged nil sentinel (word 7, modeled as "const" at Level A) keeps
/// its region set plus "const" rather than widening to "unk".
[[nodiscard]] AlVal xct_join(auto a, auto b) {
  if (al_is_null(a)) {
    return b;
  } else if (al_is_null(b)) {
    return a;
  } else if (xct_same_p(a, b)) {
    return a;
  } else {
    const auto so_a = xct_so(a);
    const auto so_b = xct_so(b);
    const auto so_eq = ((!al_is_null(so_a)) && (!al_is_null(so_b)) && (so_a == so_b));
    const auto ra = al_if((xct_exact_nil_p(a) && (!al_is_null(xct_rs(b)))), [&]() { return al_put(AlMap{}, "const", true); }, [&]() { return xct_rs(a); });
    const auto rb = al_if((xct_exact_nil_p(b) && (!al_is_null(xct_rs(a)))), [&]() { return al_put(AlMap{}, "const", true); }, [&]() { return xct_rs(b); });
    const auto rs = xct_rs_join(ra, rb);
    const auto rs2 = al_if(((!al_truthy(so_eq)) && ((!al_is_null(so_a)) || (!al_is_null(so_b)))), [&]() { return xct_rs_add_unk(rs); }, [&]() { return rs; });
    const auto r = xct_mk(
      al_or(xct_s(a), [&]() -> AlVal { return xct_s(b); }),
      (xct_kz(a) & xct_kz(b)),
      (xct_ko(a) & xct_ko(b)),
      al_and(xct_hz(a), [&]() -> AlVal { return xct_hz(b); }),
      al_and(xct_fx(a), [&]() -> AlVal { return xct_fx(b); }),
      rs2,
      al_if(al_truthy(so_eq), [&]() { return so_a; }, [&]() { return nullptr; })
    );
    const auto la = xct_lb_of(a);
    const auto lb = xct_lb_of(b);
    const auto ua = xct_uub_of(a);
    const auto ub = xct_uub_of(b);
    return al_put(al_put(al_put(xct_with_ln(
      xct_with_po(
        al_if((al_truthy(xct_nn(a)) && al_truthy(xct_nn(b))), [&]() { return xct_with_nn(r); }, [&]() { return r; }),
        xct_po_join(xct_po(a), xct_po(b))
      ),
      xct_ln_join(xct_ln(a), xct_ln(b))
    ), int64_t{10}, al_and(xct_sm(a), [&]() -> AlVal { return xct_sm(b); })), int64_t{11}, [&]() -> AlVal {
      if (al_is_int(la) &&
        al_is_int(lb) &&
        (al_is_int(xct_lb(a)) || al_is_int(xct_lb(b)) || (!(la == lb)))) {
        if (la < lb) {
          return la;
        } else {
          return lb;
        }
      } else {
        return nullptr;
      }
    }()), int64_t{12}, xct_uub_join(a, b, ua, ub));
  }
}

/// Lower bound of an object position (nil when unknown).
[[nodiscard]] AlVal xct_po_lb(auto p) {
  if (al_is_null(p)) {
    return nullptr;
  } else if (al_is_pair(p)) {
    return al_head(p);
  } else {
    return p;
  }
}

/// Upper bound of an object position (exact integer or `(lo . hi)` finite interval; nil when unbounded/unknown).
[[nodiscard]] AlVal xct_po_ub(auto p) {
  if (al_is_int(p)) {
    return p;
  } else if (al_is_pair(p) && al_is_int(al_tail(p))) {
    return al_tail(p);
  } else {
    return nullptr;
  }
}

/// Join of two object positions: equal exact or interval positions stay unchanged, otherwise the smaller lower bound.
[[nodiscard]] AlVal xct_po_join(auto a, auto b) {
  if (al_is_null(a) || al_is_null(b)) {
    return nullptr;
  } else if (al_equal(a, b)) {
    return a;
  } else {
    return al_list(al_if((xct_po_lb(a) < xct_po_lb(b)), [&]() { return xct_po_lb(a); }, [&]() { return xct_po_lb(b); }));
  }
}

/// Add two fixnums, returning nil if either operand or the sum leaves [-2^58, 2^58] so object positions stay below 2^63.
[[nodiscard]] AlVal xct_po_sum(int64_t a, int64_t b) {
  const auto lim = int64_t{288230376151711744LL};
  if ((a < al_fx_sub(int64_t{0}, lim)) ||
    (a > lim) ||
    (b < al_fx_sub(int64_t{0}, lim)) ||
    (b > lim)) {
    return nullptr;
  } else {
    const auto s = al_fx_add(a, b);
    if ((s < al_fx_sub(int64_t{0}, lim)) || (s > lim)) {
      return nullptr;
    } else {
      return s;
    }
  }
}

/// Shift an object position by a constant (preserving exact integers and `(lo . hi)` intervals).
[[nodiscard]] AlVal xct_po_add(auto p, int64_t k) {
  if (al_is_null(p)) {
    return nullptr;
  } else {
    const auto s = xct_po_sum(xct_po_lb(p), k);
    const auto u = xct_po_ub(p);
    if (al_is_null(s)) {
      return nullptr;
    } else if (!al_is_pair(p)) {
      return s;
    } else if (al_is_int(u)) {
      const auto su = xct_po_sum(u, k);
      if (al_is_null(su)) {
        return al_list(s);
      } else {
        return al_cons(s, su);
      }
    } else {
      return al_list(s);
    }
  }
}

/// Position of a + b (or a - b): pointer plus a known constant shifts it; a pointer with a known upper bound plus a
/// bounded non-negative scalar keeps an exact `(lo . hi)` interval; an exact pointer plus an unbounded nn scalar
/// keeps a lower bound `(lo)` (chaining a second unbounded nn offset fails closed against 2^64 wrap).
[[nodiscard]] AlVal xct_po_addsub(auto a, auto b, bool sub_p) {
  const auto pa = xct_po(a);
  const auto pb = xct_po(b);
  if ((!al_is_null(pa)) && al_is_null(pb) && xct_known_p(b)) {
    return xct_po_add(
      pa,
      al_if(sub_p, [&]() { return al_fx_sub(int64_t{0}, xct_ko(b)); }, [&]() { return xct_ko(b); })
    );
  } else if ((!al_is_null(pa)) &&
    al_is_null(pb) &&
    (!sub_p) &&
    al_truthy(xct_nn(b)) &&
    al_is_null(xct_rs(b))) {
    const auto ua = xct_po_ub(pa);
    const auto mb = xct_max_of(b);
    const auto lbb = xct_lb_of(b);
    if (al_is_int(ua) && al_is_int(mb) && (mb <= int64_t{67108864})) {
      const auto lo0 = al_if((al_is_int(lbb) && (lbb >= int64_t{0})), [&]() { return xct_po_sum(xct_po_lb(pa), lbb); }, [&]() { return xct_po_lb(pa); });
      const auto lo = al_if(al_is_null(lo0), [&]() { return xct_po_lb(pa); }, [&]() { return lo0; });
      const auto hi = xct_po_sum(ua, mb);
      if (al_is_null(hi)) {
        return al_list(lo);
      } else {
        return al_cons(lo, hi);
      }
    } else if (al_is_int(pa)) {
      return al_list(pa);
    } else {
      return nullptr;
    }
  } else if ((!sub_p) && (!al_is_null(pb)) && al_is_null(pa) && xct_known_p(a)) {
    return xct_po_add(pb, xct_ko(a));
  } else if ((!sub_p) &&
    (!al_is_null(pb)) &&
    al_is_null(pa) &&
    al_truthy(xct_nn(a)) &&
    al_is_null(xct_rs(a))) {
    const auto ub = xct_po_ub(pb);
    const auto ma = xct_max_of(a);
    const auto lba = xct_lb_of(a);
    if (al_is_int(ub) && al_is_int(ma) && (ma <= int64_t{67108864})) {
      const auto lo0 = al_if((al_is_int(lba) && (lba >= int64_t{0})), [&]() { return xct_po_sum(xct_po_lb(pb), lba); }, [&]() { return xct_po_lb(pb); });
      const auto lo = al_if(al_is_null(lo0), [&]() { return xct_po_lb(pb); }, [&]() { return lo0; });
      const auto hi = xct_po_sum(ub, ma);
      if (al_is_null(hi)) {
        return al_list(lo);
      } else {
        return al_cons(lo, hi);
      }
    } else if (al_is_int(pb)) {
      return al_list(pb);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Canonical string of a region set.
[[nodiscard]] std::string xct_rs_ser(auto rs) {
  if (al_is_null(rs)) {
    return "-";
  } else {
    return al_str(al_map_keys(rs));
  }
}

/// Canonical string of an abstract value, used for change detection and call-context keys.
[[nodiscard]] std::string xct_ser(auto v) {
  if (al_is_null(v)) {
    return "_";
  } else {
    return al_cat((al_truthy(xct_s(v)) ? "S" : "P"), al_str(xct_kz(v)), "/", al_str(xct_ko(v)), (al_truthy(xct_hz(v)) ? "h" : ""), (al_truthy(xct_fx(v)) ? "f" : ""), xct_rs_ser(xct_rs(v)), al_if(al_is_null(xct_so(v)), [&]() { return ""; }, [&]() { return al_cat("@", al_str(xct_so(v))); }), (al_truthy(xct_nn(v)) ? "n" : ""), al_if(al_is_null(xct_po(v)), [&]() { return ""; }, [&]() { return al_cat("p", al_str(xct_po(v))); }), al_if(al_is_null(xct_ln(v)), [&]() { return ""; }, [&]() { return al_cat("l", al_str(al_map_keys(xct_ln(v)))); }), (al_truthy(xct_sm(v)) ? "q" : ""), al_if(al_is_null(xct_lb(v)), [&]() { return ""; }, [&]() { return al_cat("b", al_str(xct_lb(v))); }), al_if(al_is_null(xct_uub(v)), [&]() { return ""; }, [&]() { return al_cat("u", al_str(xct_uub(v))); }));
  }
}

/// True when two abstract values are identical.
[[nodiscard]] bool xct_same_p(auto a, auto b) {
  return al_equal(xct_ser(a), xct_ser(b));
}

/// Bitwise and: a bit is known zero when either side is, known one when both are. Masking with a value known to be
/// a non-negative fixnum m gives a result in [0, m], and for any non-negative scalar `a` with `0 <= a < u`,
/// `(a & b) <= a < u` preserves the exclusive upper bound `u` (and symmetrically for `b`).
[[nodiscard]] AlVal xct_and(auto a, auto b) {
  const auto hz = al_or(xct_hz(a), [&]() -> AlVal { return xct_hz(b); });
  const auto nfx = al_or(
    al_and(xct_nn(a), [&]() -> AlVal { return xct_fx(a); }),
    [&]() -> AlVal {
      return al_and(xct_nn(b), [&]() -> AlVal { return xct_fx(b); });
    }
  );
  const auto r = xct_mk(
    al_or(xct_s(a), [&]() -> AlVal { return xct_s(b); }),
    (xct_kz(a) | xct_kz(b)),
    (xct_ko(a) & xct_ko(b)),
    hz,
    al_or(
      hz,
      [&]() -> AlVal {
        return al_or(
          nfx,
          [&]() -> AlVal {
            return al_and(xct_fx(a), [&]() -> AlVal { return xct_fx(b); });
          }
        );
      }
    ),
    xct_rs_union(xct_mem_rs(a), xct_mem_rs(b)),
    nullptr
  );
  const auto r1 = al_if((al_truthy(xct_nn(a)) || al_truthy(xct_nn(b))), [&]() { return xct_with_nn(r); }, [&]() { return r; });
  const auto ua = al_if((al_truthy(xct_nn(a)) && xct_scalar_p(a) && xct_scalar_p(b)), [&]() { return xct_uub(a); }, [&]() { return nullptr; });
  const auto ub = al_if((al_truthy(xct_nn(b)) && xct_scalar_p(a) && xct_scalar_p(b)), [&]() { return xct_uub(b); }, [&]() { return nullptr; });
  const auto u = [&]() -> AlVal {
    if (al_is_int(ua) && al_is_int(ub)) {
      if (ua < ub) {
        return ua;
      } else {
        return ub;
      }
    } else if (al_is_int(ua)) {
      return ua;
    } else if (al_is_int(ub)) {
      return ub;
    } else {
      return nullptr;
    }
  }();
  if (al_is_int(u) && (!xct_known_p(r1))) {
    return al_put(r1, int64_t{12}, u);
  } else {
    return r1;
  }
}

/// Bitwise or.
[[nodiscard]] AlVal xct_or(auto a, auto b) {
  return xct_mk(
    al_or(xct_s(a), [&]() -> AlVal { return xct_s(b); }),
    (xct_kz(a) & xct_kz(b)),
    (xct_ko(a) | xct_ko(b)),
    al_and(xct_hz(a), [&]() -> AlVal { return xct_hz(b); }),
    al_and(xct_fx(a), [&]() -> AlVal { return xct_fx(b); }),
    xct_rs_union(xct_mem_rs(a), xct_mem_rs(b)),
    nullptr
  );
}

/// Bitwise xor.
[[nodiscard]] AlVal xct_xor(auto a, auto b) {
  const auto kz = ((xct_kz(a) & xct_kz(b)) | (xct_ko(a) & xct_ko(b)));
  const auto ko = ((xct_kz(a) & xct_ko(b)) | (xct_ko(a) & xct_kz(b)));
  return xct_mk(
    al_or(xct_s(a), [&]() -> AlVal { return xct_s(b); }),
    kz,
    ko,
    al_and(xct_hz(a), [&]() -> AlVal { return xct_hz(b); }),
    al_and(xct_fx(a), [&]() -> AlVal { return xct_fx(b); }),
    xct_rs_union(xct_mem_rs(a), xct_mem_rs(b)),
    nullptr
  );
}

/// True when v carries no pointer provenance (neither heap/global/TCB region set nor stack offset).
[[nodiscard]] bool xct_scalar_p(auto v) {
  return (al_is_null(xct_rs(v)) && al_is_null(xct_so(v)));
}

/// Addition or subtraction: low bits stay known up to the first unknown bit of either operand. For pure non-pointer
/// 64-bit scalars, adding two [0, 2^16) values stays in [0, 2^17 - 2] (nn and fx, not hz), and adding two non-negative
/// fixnums [0, 2^60) stays in [0, 2^61 - 2] < 2^63 (nn only, fx cleared so sums cannot chain toward 2^63).
[[nodiscard]] AlVal xct_addsub(auto a, auto b, bool sub_p) {
  const auto n = al_if((xct_tknown(a, int64_t{0}) < xct_tknown(b, int64_t{0})), [&]() { return xct_tknown(a, int64_t{0}); }, [&]() { return xct_tknown(b, int64_t{0}); });
  const auto m = xct_lomask(n);
  const auto r = (al_if(sub_p, [&]() { return al_fx_sub(xct_ko(a), xct_ko(b)); }, [&]() { return al_fx_add(xct_ko(a), xct_ko(b)); }) & m);
  const auto so = [&]() -> AlVal {
    if ((!al_is_null(xct_so(a))) && xct_known_p(b)) {
      if (sub_p) {
        return xcb_fx_sub(xct_so(a), xct_ko(b));
      } else {
        return xcb_fx_add(xct_so(a), xct_ko(b));
      }
    } else if ((!sub_p) && (!al_is_null(xct_so(b))) && xct_known_p(a)) {
      return xcb_fx_add(xct_so(b), xct_ko(a));
    } else {
      return nullptr;
    }
  }();
  const auto rs = xct_rs_union(xct_rs(a), xct_rs(b));
  const auto rs2 = al_if((al_is_null(so) && ((!al_is_null(xct_so(a))) || (!al_is_null(xct_so(b))))), [&]() { return xct_rs_add_unk(rs); }, [&]() { return rs; });
  const auto pure = (al_is_null(rs2) && al_is_null(so) && xct_scalar_p(a) && xct_scalar_p(b));
  const auto s = al_or(xct_s(a), [&]() -> AlVal { return xct_s(b); });
  const auto kz = ((r ^ m) & m);
  return xct_lb_sub(
    a,
    b,
    sub_p,
    xct_with_po(
      [&]() -> AlVal {
        if (xct_known_p(a) && xct_known_p(b)) {
          return xct_with_rs(
            xct_const(al_if(sub_p, [&]() { return (xct_ko(a) - xct_ko(b)); }, [&]() { return (xct_ko(a) + xct_ko(b)); })),
            rs2,
            so
          );
        } else if (xct_known_p(b) && (xct_ko(b) == int64_t{0}) && (!al_truthy(xct_s(b))) && xct_scalar_p(b)) {
          return a;
        } else if ((!sub_p) &&
          xct_known_p(a) &&
          (xct_ko(a) == int64_t{0}) &&
          (!al_truthy(xct_s(a))) &&
          xct_scalar_p(a)) {
          return b;
        } else if ((!sub_p) && al_truthy(pure) && al_truthy(xct_hz(a)) && al_truthy(xct_hz(b))) {
          return xct_with_nn(xct_mk(s, kz, r, nullptr, true, nullptr, nullptr));
        } else if ((!sub_p) &&
          al_truthy(pure) &&
          al_truthy(xct_nn(a)) &&
          al_truthy(xct_fx(a)) &&
          al_truthy(xct_nn(b)) &&
          al_truthy(xct_fx(b))) {
          return xct_with_nn(xct_mk(s, kz, r, nullptr, nullptr, nullptr, nullptr));
        } else {
          return xct_mk(s, kz, r, nullptr, nullptr, rs2, so);
        }
      }(),
      xct_po_addsub(a, b, sub_p)
    )
  );
}

/// Propagate lower bound (`lb`, slot 11) and exclusive unsigned upper bound (`uub`, slot 12) for pure scalar
/// `a - k` (when `lb(a) >= k >= 0`) and `a + b` (when both `a` and `b` are non-negative with bounded `xct-max-of`).
[[nodiscard]] AlVal xct_lb_sub(auto a, auto b, bool sub_p, auto r) {
  const auto pure = (xct_scalar_p(a) && xct_scalar_p(b));
  const auto la = xct_lb_of(a);
  const auto r1 = [&]() -> AlVal {
    if (sub_p && xct_nfx_k_p(a, b) && al_is_int(la) && (la >= xct_ko(b))) {
      const auto k = xct_ko(b);
      const auto r0 = al_put(xct_with_nn(al_put(r, int64_t{4}, true)), int64_t{11}, al_fx_sub(la, k));
      const auto ma = xct_max_of(a);
      if (al_is_int(ma) && (ma <= int64_t{67108864}) && (ma >= k)) {
        return al_put(r0, int64_t{12}, al_fx_add(al_fx_sub(ma, k), int64_t{1}));
      } else {
        return r0;
      }
    } else if ((!sub_p) &&
      xct_nfx_k_p(a, b) &&
      al_is_int(la) &&
      (la >= int64_t{0}) &&
      (xct_ko(b) >= int64_t{0}) &&
      (!xct_known_p(r))) {
      return al_put(r, int64_t{11}, la);
    } else {
      return r;
    }
  }();
  if ((!sub_p) &&
    al_truthy(pure) &&
    al_truthy(xct_nn(a)) &&
    al_truthy(xct_nn(b)) &&
    (!xct_known_p(r1))) {
    const auto ma = xct_max_of(a);
    const auto mb = xct_max_of(b);
    if (al_is_int(ma) && al_is_int(mb) && (ma <= int64_t{67108864}) && (mb <= int64_t{67108864})) {
      const auto sm = al_fx_add(ma, mb);
      const auto r2 = al_put(xct_with_nn(r1), int64_t{4}, true);
      const auto r3 = al_if((sm < int64_t{65536}), [&]() { return al_put(r2, int64_t{3}, true); }, [&]() { return r2; });
      if ((al_is_int(xct_uub(a)) || al_is_int(xct_uub(b))) && (sm <= int64_t{4096})) {
        const auto ea = al_if(al_is_int(xct_uub(a)), [&]() { return xct_align_max(al_fx_sub(xct_uub(a), int64_t{1}), xct_kz(a)); }, [&]() { return ma; });
        const auto eb = al_if(al_is_int(xct_uub(b)), [&]() { return xct_align_max(al_fx_sub(xct_uub(b), int64_t{1}), xct_kz(b)); }, [&]() { return mb; });
        const auto es = al_fx_add(ea, eb);
        if (es <= int64_t{4096}) {
          return al_put(r3, int64_t{12}, al_fx_add(es, int64_t{1}));
        } else {
          return r3;
        }
      } else {
        return r3;
      }
    } else {
      return r1;
    }
  } else {
    return r1;
  }
}

/// True when a is a non-negative fixnum scalar and b a known constant in [0, 2^16): a + b < 2^61 stays non-negative.
[[nodiscard]] bool xct_nfx_k_p(auto a, auto b) {
  return (al_truthy(xct_nn(a)) &&
    al_truthy(xct_fx(a)) &&
    al_is_null(xct_rs(a)) &&
    al_is_null(xct_so(a)) &&
    xct_known_p(b) &&
    al_is_null(xct_rs(b)) &&
    al_is_null(xct_so(b)));
}

/// Multiplication: trailing known-zero bits add up.
[[nodiscard]] AlVal xct_mul(auto a, auto b) {
  const auto za = xct_tz(a, int64_t{0});
  const auto zb = xct_tz(b, int64_t{0});
  const auto z = al_if((al_fx_add(za, zb) > int64_t{16}), [&]() { return int64_t{16}; }, [&]() { return al_fx_add(za, zb); });
  const auto rs = xct_rs_union(xct_mem_rs(a), xct_mem_rs(b));
  if (xct_known_p(a) && xct_known_p(b)) {
    return xct_with_rs(xct_const((xct_ko(a) * xct_ko(b))), rs, nullptr);
  } else {
    return xct_mk(
      al_or(xct_s(a), [&]() -> AlVal { return xct_s(b); }),
      xct_lomask(z),
      int64_t{0},
      nullptr,
      nullptr,
      rs,
      nullptr
    );
  }
}

/// Number of consecutive known-zero low bits of v (0..16).
[[nodiscard]] int64_t xct_tz(AlVal v, int64_t i) {
  if (i >= int64_t{16}) {
    return int64_t{16};
  } else if ((al_shr(xct_kz(v), i) & int64_t{1}) == int64_t{0}) {
    return i;
  } else {
    return xct_tz(v, al_fx_add(i, int64_t{1}));
  }
}

/// Shift a scalar by constant k, preserving non-negativity when the sign bit is proved zero.
/// Keep the 16-bit bound only when the source bits that would leave the low 16 are also known zero.
[[nodiscard]] AlVal xct_shl_k(auto a, int64_t k) {
  if (k <= int64_t{0}) {
    return a;
  } else if (xct_known_p(a) && (k < int64_t{32}) && al_is_null(xct_rs(a)) && al_is_null(xct_so(a))) {
    return xct_const(al_shl(xct_ko(a), k));
  } else if (k >= int64_t{16}) {
    return xct_mk(xct_s(a), int64_t{65535}, int64_t{0}, nullptr, nullptr, xct_mem_rs(a), nullptr);
  } else {
    const auto hz_nn = al_and(
      xct_hz(a),
      [&]() -> AlVal {
        return (al_is_null(xct_rs(a)) && al_is_null(xct_so(a)));
      }
    );
    const auto hz = al_and(
      hz_nn,
      [&]() -> AlVal {
        return (al_shr(xct_kz(a), al_fx_sub(int64_t{16}, k)) == xct_lomask(k));
      }
    );
    const auto fx_nn = al_and(
      (k <= int64_t{3}),
      [&]() -> AlVal {
        return al_and(
          xct_nn(a),
          [&]() -> AlVal {
            return al_and(
              xct_fx(a),
              [&]() -> AlVal {
                return (al_is_null(xct_rs(a)) && al_is_null(xct_so(a)));
              }
            );
          }
        );
      }
    );
    const auto r = xct_mk(
      xct_s(a),
      ((al_shl(xct_kz(a), k) | xct_lomask(k)) & int64_t{65535}),
      (al_shl(xct_ko(a), k) & int64_t{65535}),
      hz,
      al_or(hz_nn, [&]() -> AlVal { return al_and(fx_nn, [&]() -> AlVal { return xct_sm(a); }); }),
      xct_mem_rs(a),
      nullptr
    );
    const auto ua = [&]() -> AlVal {
      if (al_truthy(xct_nn(a)) && al_is_null(xct_rs(a)) && al_is_null(xct_so(a))) {
        if (al_is_int(xct_uub(a))) {
          return xct_uub(a);
        } else {
          return xct_uub_of(a);
        }
      } else {
        return nullptr;
      }
    }();
    const auto nu = [&]() -> AlVal {
      if (al_is_int(ua) &&
        (ua > int64_t{0}) &&
        (ua <= int64_t{67108864}) &&
        (al_shl(ua, k) <= int64_t{67108864})) {
        return al_shl(ua, k);
      } else {
        return nullptr;
      }
    }();
    const auto r1 = al_if((al_truthy(hz_nn) || al_truthy(fx_nn) || al_is_int(nu)), [&]() { return xct_with_nn(r); }, [&]() { return r; });
    if (al_is_int(nu)) {
      return al_put(r1, int64_t{12}, nu);
    } else {
      return r1;
    }
  }
}

/// Arithmetic (arith-p) or logical right shift by the constant k; either shift keeps a non-negative value
/// non-negative (the sign bit shifted in by sar is 0) and tightens any proven `uub`.
[[nodiscard]] AlVal xct_shr_k(auto a, int64_t k, bool arith_p) {
  const auto fx = al_or(
    al_and(arith_p, [&]() -> AlVal { return (k >= int64_t{3}); }),
    [&]() -> AlVal {
      return al_or(
        (k >= int64_t{4}),
        [&]() -> AlVal {
          return al_or(
            xct_hz(a),
            [&]() -> AlVal {
              return al_and(arith_p, [&]() -> AlVal { return xct_fx(a); });
            }
          );
        }
      );
    }
  );
  const auto rs = xct_mem_rs(a);
  const auto ua = al_if((al_truthy(xct_nn(a)) && al_is_null(xct_rs(a)) && al_is_null(xct_so(a))), [&]() { return xct_uub_of(a); }, [&]() { return nullptr; });
  const auto nu = al_if((al_is_int(ua) && (ua > int64_t{0}) && (k < int64_t{16})), [&]() { return al_fx_add(al_shr(al_fx_sub(ua, int64_t{1}), k), int64_t{1}); }, [&]() { return nullptr; });
  const auto r = [&]() -> AlVal {
    if (k <= int64_t{0}) {
      return a;
    } else if ((k >= int64_t{16}) && al_truthy(xct_hz(a))) {
      return xct_with_rs(xct_const(int64_t{0}), rs, nullptr);
    } else if (k >= int64_t{16}) {
      return xct_mk(xct_s(a), int64_t{0}, int64_t{0}, nullptr, fx, rs, nullptr);
    } else if (al_truthy(xct_hz(a))) {
      return xct_mk(
        xct_s(a),
        (al_shr(xct_kz(a), k) | (int64_t{65535} ^ al_shr(int64_t{65535}, k))),
        al_shr(xct_ko(a), k),
        true,
        true,
        rs,
        nullptr
      );
    } else if (!al_truthy(xct_nn(a))) {
      return xct_mk(xct_s(a), al_shr(xct_kz(a), k), al_shr(xct_ko(a), k), nullptr, fx, rs, nullptr);
    } else {
      return xct_with_nn(xct_mk(xct_s(a), al_shr(xct_kz(a), k), al_shr(xct_ko(a), k), nullptr, fx, rs, nullptr));
    }
  }();
  if ((k > int64_t{0}) && al_is_int(nu)) {
    return al_put(r, int64_t{12}, nu);
  } else {
    return r;
  }
}

/// Bitwise not.
[[nodiscard]] AlVal xct_not(auto a) {
  return xct_mk(xct_s(a), xct_ko(a), xct_kz(a), nullptr, xct_fx(a), xct_mem_rs(a), nullptr);
}

/// A data-dependent scalar result of the given operands with no known bits.
[[nodiscard]] AlVal xct_data(std::vector<AlVal> avs) {
  const auto rs = xav_list_fold(
    [=](auto acc, auto v) -> AlVal {
      return xct_rs_union(acc, xct_mem_rs(v));
    },
    nullptr,
    avs
  );
  return xct_mk(
    xav_list_any_p(
      [=](auto v) -> bool {
        return (!al_is_null(xct_s(v)));
      },
      avs
    ),
    int64_t{0},
    int64_t{0},
    nullptr,
    nullptr,
    rs,
    nullptr
  );
}

/// Zero-extension from a width in bits (8, 16 or 32; 1 for booleans).
[[nodiscard]] AlVal xct_zext(auto a, int64_t w) {
  const auto rs = xct_mem_rs(a);
  if (w <= int64_t{1}) {
    return xct_mk(
      xct_s(a),
      (xct_kz(a) | int64_t{65534}),
      (xct_ko(a) & int64_t{1}),
      true,
      true,
      rs,
      nullptr
    );
  } else if (w <= int64_t{8}) {
    return xct_mk(
      xct_s(a),
      (xct_kz(a) | int64_t{65280}),
      (xct_ko(a) & int64_t{255}),
      true,
      true,
      rs,
      nullptr
    );
  } else if (w <= int64_t{16}) {
    return xct_mk(xct_s(a), xct_kz(a), xct_ko(a), true, true, rs, nullptr);
  } else if (w <= int64_t{32}) {
    return xct_with_nn(xct_mk(xct_s(a), xct_kz(a), xct_ko(a), nullptr, true, rs, nullptr));
  } else {
    return a;
  }
}

/// Width in bits of an AIR scalar type name (64 when unknown).
[[nodiscard]] int64_t xct_ty_width(auto ty) {
  if (al_equal(ty, "b1")) {
    return int64_t{1};
  } else if (al_equal(ty, "i8") || al_equal(ty, "u8")) {
    return int64_t{8};
  } else if (al_equal(ty, "i16") || al_equal(ty, "u16")) {
    return int64_t{16};
  } else if (al_equal(ty, "i32") || al_equal(ty, "u32") || al_equal(ty, "f32")) {
    return int64_t{32};
  } else {
    return int64_t{64};
  }
}

/// Decide a comparison: 1 = always true, 0 = always false, -1 = data dependent. same-p means both operands are the
/// same dynamic value. Fully known operands are small non-negative integers, so signed and unsigned orders agree.
[[nodiscard]] int64_t xct_cmp_decide(std::string op, auto a, auto b, bool same_p) {
  const auto eqk = [&]() -> AlVal {
    if (same_p) {
      return int64_t{1};
    } else if (xct_known_p(a) && xct_known_p(b)) {
      if (xct_ko(a) == xct_ko(b)) {
        return int64_t{1};
      } else {
        return int64_t{0};
      }
    } else if (!(((xct_kz(a) & xct_ko(b)) | (xct_ko(a) & xct_kz(b))) == int64_t{0})) {
      return int64_t{0};
    } else {
      return int64_t{-1};
    }
  }();
  const auto lt = [&]() -> AlVal {
    if (same_p) {
      return int64_t{0};
    } else if (xct_known_p(a) && xct_known_p(b)) {
      if (xct_ko(a) < xct_ko(b)) {
        return int64_t{1};
      } else {
        return int64_t{0};
      }
    } else {
      return int64_t{-1};
    }
  }();
  if (al_equal(op, "eq")) {
    return eqk;
  } else if (al_equal(op, "ne")) {
    if (eqk < int64_t{0}) {
      return int64_t{-1};
    } else {
      return al_fx_sub(int64_t{1}, eqk);
    }
  } else if (lt < int64_t{0}) {
    return int64_t{-1};
  } else if (al_equal(op, "lt") || al_equal(op, "ult")) {
    return lt;
  } else if (al_equal(op, "ge") || al_equal(op, "uge")) {
    return al_fx_sub(int64_t{1}, lt);
  } else if (al_equal(op, "le") || al_equal(op, "ule")) {
    if ((lt == int64_t{1}) || (eqk == int64_t{1})) {
      return int64_t{1};
    } else {
      return int64_t{0};
    }
  } else if (al_equal(op, "gt") || al_equal(op, "ugt")) {
    if ((lt == int64_t{1}) || (eqk == int64_t{1})) {
      return int64_t{0};
    } else {
      return int64_t{1};
    }
  } else {
    return int64_t{-1};
  }
}

/// Boolean (b1) result of a comparison with decision d over operands a and b.
[[nodiscard]] AlVal xct_bool_av(int64_t d, auto a, auto b) {
  if (d == int64_t{1}) {
    return xct_const(int64_t{1});
  } else if (d == int64_t{0}) {
    return xct_const(int64_t{0});
  } else {
    return xct_mk(
      al_or(xct_s(a), [&]() -> AlVal { return xct_s(b); }),
      int64_t{65534},
      int64_t{0},
      true,
      true,
      nullptr,
      nullptr
    );
  }
}

/// Decide a b1 branch condition: 1 / 0 when the low bit is known, -1 otherwise.
[[nodiscard]] int64_t xct_b1_decide(auto c) {
  if ((xct_ko(c) & int64_t{1}) == int64_t{1}) {
    return int64_t{1};
  } else if ((xct_kz(c) & int64_t{1}) == int64_t{1}) {
    return int64_t{0};
  } else {
    return int64_t{-1};
  }
}

/// Record a violation when the context is in its checking pass (deduplicated, insertion ordered).
[[nodiscard]] XaiCfgMap xct_viol(XaiCfgMap c, std::string msg) {
  if (!(al_truthy(al_get(c, "check")))) {
    return c;
  } else if (al_has(al_get(c, "vseen"), msg)) {
    return c;
  } else {
    return al_put(al_put(c, "vseen", al_put(al_get(c, "vseen"), msg, true)), "viol", al_cons(msg, al_get(c, "viol")));
  }
}

/// Region record for id: unattributed and unknown regions are fully secret; immutable constants default public,
/// and absent mutable globals ("g:*") default public only while no unattributed secret store ("unkst") occurred.
/// The thread control block ("tcb") always reads as fully secret: its record joins only stores through TCB pointers,
/// while secrets stored at exact offsets live in the "gs" map, and a read through a TCB pointer at an offset a runtime
/// helper picks may leave the 128 KiB block (exact TCB loads read "gs" instead, xcb-tc-load-w).
[[nodiscard]] AlVal xct_rg_get(XaiCfgMap c, std::string id) {
  const auto r = al_get(al_get(c, "store"), id);
  if (al_equal(id, "tcb")) {
    return std::vector<AlVal>{true, true, nullptr, "obj"};
  } else if (!al_is_null(r)) {
    return r;
  } else if (al_equal(id, "const")) {
    return std::vector<AlVal>{nullptr, nullptr, true, "obj"};
  } else if (al_equal(id, "cstr")) {
    return std::vector<AlVal>{nullptr, nullptr, true, "str"};
  } else if (al_truthy(xav_str_starts_with_p(id, "g:")) &&
    (xct_const_cell_p(al_sub(id, int64_t{2}, al_len(id))) || (!(al_truthy(al_get(c, "unkst")))))) {
    return std::vector<AlVal>{nullptr, nullptr, true, "obj"};
  } else {
    return std::vector<AlVal>{true, true, nullptr, "obj"};
  }
}

/// Weakly join a region record into the store, flagging a store change.
[[nodiscard]] XaiCfgMap xct_rg_put(XaiCfgMap c, std::string id, auto ms, auto cs, auto cfx, std::string kind) {
  if (al_equal(id, "unk")) {
    return c;
  } else {
    const auto old = al_get(al_get(c, "store"), id);
    const auto nr = [&]() -> AlVal {
      if (al_is_null(old)) {
        return std::vector<AlVal>{ms, cs, cfx, kind};
      } else {
        return std::vector<AlVal>{
          al_or(ms, [&]() -> AlVal { return al_at_c<0>(old); }),
          al_or(cs, [&]() -> AlVal { return al_at_c<1>(old); }),
          al_and(cfx, [&]() -> AlVal { return al_at_c<2>(old); }),
          al_if(al_equal(kind, al_at_c<3>(old)), [&]() { return kind; }, [&]() { return "obj"; }),
        };
      }
    }();
    if ((!al_is_null(old)) && al_equal(old, nr)) {
      return c;
    } else {
      return al_put(al_put(c, "store", al_put(al_get(c, "store"), id, nr)), "sver", al_fx_add(al_map_get_or(c, "sver", int64_t{0}), int64_t{1}));
    }
  }
}

/// True for region kinds whose header and length words are laid out separately from the content.
[[nodiscard]] bool xct_meta_kind_p(auto kind) {
  return (al_equal(kind, "str") || al_equal(kind, "i64vec") || al_equal(kind, "sbuf"));
}

/// End of the header/length words of a region kind (strbufs also keep their capacity in the header).
[[nodiscard]] int64_t xct_meta_end(std::string kind) {
  if (al_equal(kind, "sbuf")) {
    return int64_t{24};
  } else {
    return int64_t{16};
  }
}

/// Classify an access at object-relative offset objrel (an exact offset, (lb) for an indexed access known to lie at
/// or above lb, or nil when unknown) into 0 meta, 1 content or 2 both.
[[nodiscard]] int64_t xct_cls(std::string kind, auto objrel) {
  if (!xct_meta_kind_p(kind)) {
    return int64_t{2};
  } else if (al_is_null(objrel)) {
    return int64_t{2};
  } else if (al_is_pair(objrel)) {
    if (al_head(objrel) >= xct_meta_end(kind)) {
      return int64_t{1};
    } else {
      return int64_t{2};
    }
  } else if (objrel < int64_t{0}) {
    return int64_t{2};
  } else if (objrel < xct_meta_end(kind)) {
    return int64_t{0};
  } else {
    return int64_t{1};
  }
}

/// Object-relative offset of [base + disp (+ idx*scale)] from the base's object position: exact, (lb) when adding
/// one proven non-negative index to an exact base position (never chaining onto a lower-bounded base), or nil.
[[nodiscard]] AlVal xct_objrel(auto base, auto disp, bool idx_p, bool idx_nn) {
  const auto p = xct_po(base);
  if (al_is_null(p) || (!xct_fix_p(disp))) {
    return nullptr;
  } else if (idx_p && (!idx_nn)) {
    return nullptr;
  } else if (idx_p) {
    if (al_is_int(p)) {
      const auto s = xct_po_sum(p, al_narrow<int64_t>(disp));
      if (al_is_null(s)) {
        return nullptr;
      } else {
        return al_list(s);
      }
    } else {
      return nullptr;
    }
  } else {
    return xct_po_add(p, al_narrow<int64_t>(disp));
  }
}

/// Widen an exact object-relative offset of a w-byte access that straddles a header/content boundary (16 for
/// strings and i64 vectors, 24 for strbufs) to the lower bound (lb), so it touches both header and content.
[[nodiscard]] AlVal xct_orel_w(auto objrel, int64_t w) {
  if (!al_is_int(objrel)) {
    return objrel;
  } else if (objrel < int64_t{0}) {
    return nullptr;
  } else if (((objrel < int64_t{16}) && (al_fx_add(objrel, w) > int64_t{16})) ||
    ((objrel < int64_t{24}) && (al_fx_add(objrel, w) > int64_t{24}))) {
    return al_list(objrel);
  } else {
    return objrel;
  }
}

/// True when an aligned 8-byte load at [base + objrel] reads a real header/length word of every region in base.
[[nodiscard]] bool xct_meta_load_p(XaiCfgMap c, auto base, auto objrel, int64_t w) {
  return ((w == int64_t{8}) &&
    al_is_int(objrel) &&
    (objrel >= int64_t{0}) &&
    ((objrel & int64_t{7}) == int64_t{0}) &&
    (!al_is_null(xct_rs(base))) &&
    al_truthy(xav_list_all_p(
      [=](std::string id) -> bool {
        const auto k = al_at_c<3>(xct_rg_get(c, id));
        return (xct_meta_kind_p(k) && (objrel < xct_meta_end(k)));
      },
      al_map_keys(xct_rs(base))
    )));
}

/// Tag an untainted aligned metadata word load as non-negative, and as a fixnum length/capacity word when objrel >= 8.
[[nodiscard]] AlVal xct_meta_av(auto v, auto objrel) {
  if (al_truthy(xct_s(v))) {
    return v;
  } else {
    return xct_with_nn(al_if((al_is_int(objrel) && (objrel >= int64_t{8})), [&]() { return al_put(al_put(v, int64_t{4}, true), int64_t{10}, true); }, [&]() { return v; }));
  }
}

/// Region ids of a base value; a non-pointer base is unattributed.
[[nodiscard]] XaiStrList xct_base_ids(auto base) {
  if (al_is_null(xct_rs(base))) {
    return al_list("unk");
  } else {
    return al_map_keys(xct_rs(base));
  }
}

/// Read through base: returns (values s fx). Unattributed regions read as secret. A region-wide read of an inline
/// bump object ("hp@...") also reads the shared "hp" region, which absorbs stores made through the heap pointer.
[[nodiscard]] std::tuple<AlVal, AlVal> xct_rg_read_loop(XaiCfgMap c, XaiStrList ids, auto objrel, auto s, auto fx) {
  if (al_is_null(ids)) {
    return std::make_tuple(s, fx);
  } else {
    const auto r = xct_rg_get(c, al_head(ids));
    const auto k = xct_cls(al_at_c<3>(r), objrel);
    const auto ids_2 = al_if(al_truthy(xav_str_starts_with_p(al_head(ids), "hp@")), [&]() { return al_cons(al_head(ids), al_cons("hp", al_tail(ids))); }, [&]() { return ids; });
    if (k == int64_t{0}) {
      return xct_rg_read_loop(
        c,
        al_tail(ids_2),
        objrel,
        al_or(s, [&]() -> AlVal { return al_at_c<0>(r); }),
        fx
      );
    } else if (k == int64_t{1}) {
      return xct_rg_read_loop(
        c,
        al_tail(ids_2),
        objrel,
        al_or(s, [&]() -> AlVal { return al_at_c<1>(r); }),
        al_and(fx, [&]() -> AlVal { return al_at_c<2>(r); })
      );
    } else {
      return xct_rg_read_loop(
        c,
        al_tail(ids_2),
        objrel,
        al_or(
          s,
          [&]() -> AlVal {
            return al_or(al_at_c<0>(r), [&]() -> AlVal { return al_at_c<1>(r); });
          }
        ),
        al_and(fx, [&]() -> AlVal { return al_at_c<2>(r); })
      );
    }
  }
}

/// Read the length word (object offset 8) through regions ids: (values s fx), exact from the field slots when every
/// region tracks it (an inline-allocated string or vector keeps its public length there), else the region-wide bits.
[[nodiscard]] AlVal xct_rg_read_meta(XaiCfgMap c, XaiStrList ids) {
  return xct_rg_read_word(c, ids, int64_t{8}, int64_t{8});
}

/// Read the header word (object offset 0) through regions ids: (values s fx).
[[nodiscard]] AlVal xct_rg_read_hdr(XaiCfgMap c, XaiStrList ids) {
  return xct_rg_read_word(c, ids, int64_t{0}, int64_t{8});
}

/// True when any metadata word (header at 0, length at 8, and for sbufs capacity at 16) of regions ids is secret.
[[nodiscard]] bool xct_rg_meta_sec_p(XaiCfgMap c, XaiStrList ids, bool sbuf_p) {
  const auto [hs, _hf] = xct_rg_read_hdr(c, ids);
  const auto [ms, _mf] = xct_rg_read_meta(c, ids);
  if (al_truthy(hs) || al_truthy(ms)) {
    return true;
  } else if (sbuf_p) {
    const auto [cs, _cf] = xct_rg_read_word(c, ids, int64_t{16}, int64_t{8});
    return al_truthy(cs);
  } else {
    return false;
  }
}

/// Taint and range flag of a w-byte read at objrel through regions ids: (values s fx), per region from its exact field
/// slot when it tracks one there, else from its region-wide bits.
[[nodiscard]] std::tuple<AlVal, AlVal> xct_rg_read_word(XaiCfgMap c, XaiStrList ids, auto objrel, int64_t w) {
  const auto r = xav_list_fold(
    [=](auto acc, std::string id) -> AlVal {
      const auto fv = xct_fld_load(c, al_list(id), objrel, w);
      const auto [s, fx] = [&]() -> std::tuple<AlVal, AlVal> {
        if (al_is_null(fv)) {
          return xct_rg_read_loop(c, al_list(id), objrel, nullptr, true);
        } else {
          return std::make_tuple(xct_s(fv), xct_fx(fv));
        }
      }();
      return al_cons(al_or(al_head(acc), [&]() -> AlVal { return s; }), al_and(al_tail(acc), [&]() -> AlVal { return fx; }));
    },
    al_cons(nullptr, true),
    ids
  );
  return std::make_tuple(al_head(r), al_tail(r));
}

/// Join a stored value's taint into every region of ids (weak update), splitting metadata from content, and drop the
/// field-sensitive slots of each written region (the store is not an exact aligned word write).
[[nodiscard]] XaiCfgMap xct_rg_write_loop(XaiCfgMap c, XaiStrList ids, auto objrel, auto s, auto fx) {
  return xct_rg_join_loop(
    xav_list_fold(
      [=](XaiCfgMap acc, std::string id) -> XaiCfgMap {
        return xct_fld_kill(acc, id);
      },
      c,
      ids
    ),
    ids,
    objrel,
    s,
    fx
  );
}

/// True when a heap store at object-relative offset objrel is not provably at offset >= 8 (so it may overwrite [obj-8] or [obj+0]).
[[nodiscard]] bool xct_hdr_touch_p(auto objrel) {
  return (!((al_is_int(objrel) && (objrel >= int64_t{8})) ||
    (al_is_pair(objrel) && (al_head(objrel) >= int64_t{8}))));
}

/// Mark region id as having had a store that may touch bytes < 8 (refcount or header word), flagging a store change.
[[nodiscard]] XaiCfgMap xct_mark_dhdr(XaiCfgMap c, std::string id) {
  const auto dm = al_get(c, "dhdr");
  if ((!al_is_null(dm)) && al_has(dm, id)) {
    return c;
  } else {
    return al_put(al_put(c, "dhdr", al_put(al_if(al_is_null(dm), [&]() { return AlMap{}; }, [&]() { return dm; }), id, true)), "sver", al_fx_add(al_map_get_or(c, "sver", int64_t{0}), int64_t{1}));
  }
}

/// Region-wide weak join of a store into every region of ids (field slots untouched). A store into an inline-bump
/// object ("hp@...") also joins into the shared "hp" region, so reads through the heap pointer itself stay sound;
/// a store through the heap pointer itself ("hp") may reach any bump object, so it kills and joins into every one.
[[nodiscard]] XaiCfgMap xct_rg_join_loop(XaiCfgMap c, XaiStrList ids, auto objrel, auto s, auto fx) {
  if (al_is_null(ids)) {
    return c;
  } else {
    const auto id = al_head(ids);
    const auto r = xct_rg_get(c, id);
    const auto k = xct_cls(al_at_c<3>(r), objrel);
    const auto c1 = [&]() -> AlVal {
      if (al_truthy(xav_str_starts_with_p(id, "hp@"))) {
        return xct_rg_put(c, "hp", s, s, fx, "obj");
      } else if (al_equal(id, "hp")) {
        return xct_hp_join_all(c, s, fx);
      } else {
        return c;
      }
    }();
    const auto c2 = [&]() -> AlVal {
      if (al_equal(id, "unk")) {
        const auto cu0 = xct_rg_write_all(c1, al_map_keys(al_get(c1, "store")), s, fx);
        const auto cu = al_if(al_truthy(al_get(cu0, "unkdhdr")), [&]() { return cu0; }, [&]() { return al_put(al_put(cu0, "unkdhdr", true), "sver", al_fx_add(al_map_get_or(cu0, "sver", int64_t{0}), int64_t{1})); });
        if (al_truthy(s) && (!(al_truthy(al_get(cu, "unkst"))))) {
          return al_put(al_put(cu, "unkst", true), "sver", al_fx_add(al_map_get_or(cu, "sver", int64_t{0}), int64_t{1}));
        } else {
          return cu;
        }
      } else if (k == int64_t{0}) {
        return xct_rg_put(c1, id, s, nullptr, true, al_at_c<3>(r));
      } else if (k == int64_t{1}) {
        return xct_rg_put(c1, id, nullptr, s, fx, al_at_c<3>(r));
      } else {
        return xct_rg_put(c1, id, s, s, fx, al_at_c<3>(r));
      }
    }();
    const auto c3 = al_if(((!(al_equal(id, "unk"))) && xct_hdr_touch_p(objrel)), [&]() { return xct_mark_dhdr(c2, id); }, [&]() { return c2; });
    return xct_rg_join_loop(c3, al_tail(ids), objrel, s, fx);
  }
}

/// Join a store through the heap pointer into every inline bump object region, dropping their field slots.
[[nodiscard]] XaiCfgMap xct_hp_join_all(XaiCfgMap c, auto s, auto fx) {
  return xav_list_fold(
    [=](XaiCfgMap acc, std::string id) -> XaiCfgMap {
      if (al_truthy(xav_str_starts_with_p(id, "hp@"))) {
        return xct_rg_put(xct_fld_kill(acc, id), id, s, s, fx, "obj");
      } else {
        return acc;
      }
    },
    c,
    al_map_keys(al_get(c, "store"))
  );
}

/// A store through an unattributed pointer may alias every region: join into all of them and drop all field slots.
[[nodiscard]] XaiCfgMap xct_rg_write_all(XaiCfgMap c, XaiStrList ids, auto s, auto fx) {
  if (al_is_null(ids)) {
    return c;
  } else {
    const auto r = xct_rg_get(c, al_head(ids));
    return xct_rg_write_all(
      xct_rg_put(xct_fld_kill(c, al_head(ids)), al_head(ids), s, s, fx, al_at_c<3>(r)),
      al_tail(ids),
      s,
      fx
    );
  }
}

/// True for an exact, non-negative, 8-byte aligned word access (the only shape a field slot tracks).
[[nodiscard]] bool xct_fld_word_p(auto objrel, int64_t w) {
  return (al_is_int(objrel) &&
    (w == int64_t{8}) &&
    (objrel >= int64_t{0}) &&
    ((objrel & int64_t{7}) == int64_t{0}));
}

/// Start tracking the field slots of region id with initial slots m (no-op when already tracked or killed).
[[nodiscard]] XaiCfgMap xct_fld_init(XaiCfgMap c, std::string id, XctAmap m) {
  if (al_has(al_get(c, "fld"), id)) {
    return c;
  } else {
    return al_put(c, "fld", al_put(al_get(c, "fld"), id, m));
  }
}

/// True when region id has live field slots.
[[nodiscard]] bool xct_fld_live_p(XaiCfgMap c, std::string id) {
  const auto m = al_get(al_get(c, "fld"), id);
  return ((!al_is_null(m)) && (!al_is_str(m)));
}

/// Stop tracking region id's slots (its loads fall back to the region-wide bits), flagging a store change.
[[nodiscard]] XaiCfgMap xct_fld_kill(XaiCfgMap c, std::string id) {
  if (xct_fld_live_p(c, id)) {
    return al_put(al_put(c, "fld", al_put(al_get(c, "fld"), id, "x")), "sver", al_fx_add(al_map_get_or(c, "sver", int64_t{0}), int64_t{1}));
  } else {
    return c;
  }
}

/// Weakly join v into slot off of region id, flagging a store change. A stack pointer (whose frame offset is only
/// meaningful in the storing function) is not tracked: the region falls back to its region-wide bits.
[[nodiscard]] XaiCfgMap xct_fld_put(XaiCfgMap c, std::string id, int64_t off, auto v) {
  if (!(xct_fld_live_p(c, id))) {
    return c;
  } else if (!al_is_null(xct_so(v))) {
    return xct_fld_kill(c, id);
  } else {
    const auto m = al_get(al_get(c, "fld"), id);
    const auto old = al_get(m, off);
    const auto nv = xct_join(old, v);
    if ((!al_is_null(old)) && xct_same_p(old, nv)) {
      return c;
    } else {
      return al_put(al_put(c, "fld", al_put(al_get(c, "fld"), id, al_put(m, off, nv))), "sver", al_fx_add(al_map_get_or(c, "sver", int64_t{0}), int64_t{1}));
    }
  }
}

/// Heap store of v (taint s, range flag fx) through regions ids: an exact aligned word store updates the field slots
/// of every tracked region and joins the region-wide bits; any other store (or one through an unattributed pointer)
/// drops the slots of every region it may reach.
[[nodiscard]] XaiCfgMap xct_heap_store(XaiCfgMap c, XaiStrList ids, auto objrel, int64_t w, auto v, auto s, auto fx) {
  if (xct_fld_word_p(objrel, w) &&
    (!(al_truthy(xav_list_any_p(
      [=](std::string id) -> bool {
        return al_equal(id, "unk");
      },
      ids
    ))))) {
    return xav_list_fold(
      [=](XaiCfgMap acc, std::string id) -> XaiCfgMap {
        return xct_fld_put(acc, id, al_narrow<int64_t>(objrel), v);
      },
      xct_rg_join_loop(c, ids, objrel, s, fx),
      ids
    );
  } else {
    return xct_rg_write_loop(c, ids, objrel, s, fx);
  }
}

/// Exact value of an aligned word load at objrel through regions ids: the join of their slots when every region is
/// tracked and holds that slot, else nil (the caller uses the region-wide bits).
[[nodiscard]] AlVal xct_fld_load(XaiCfgMap c, XaiStrList ids, auto objrel, int64_t w) {
  if (xct_fld_word_p(objrel, w) &&
    al_truthy(xav_list_all_p(
      [=](std::string id) -> bool {
        return (xct_fld_live_p(c, id) && al_has(al_get(al_get(c, "fld"), id), objrel));
      },
      ids
    ))) {
    return xav_list_fold(
      [=](auto acc, std::string id) -> AlVal {
        return xct_join(acc, al_get(al_get(al_get(c, "fld"), id), objrel));
      },
      nullptr,
      ids
    );
  } else {
    return nullptr;
  }
}

/// True when a store of v to the exact thread-context byte offset off is a GC-scanned value slot write that carries
/// no secret type information: off is one of the four x86-64 multi-value roots gs:[232..264) or an aligned word of the
/// extra-argument area [512..8704), and v is statically a tagged fixnum word (low 3 bits known zero; the region set of
/// a raw address it may carry travels with it through the "gs" map).
/// The root scanner's type dispatch on such a word is public, as for a secret fixnum in a GC frame slot or an
/// xct-need-fixnum heap store; every other secret TC store stays a sink, and the slot keeps v's taint for reloads.
[[nodiscard]] bool xct_tc_fix_slot_p(int64_t off, auto v) {
  return (xct_tc_val_slot_p(off) && xct_fixnum_p(v));
}

/// True for the exact GC-scanned value-slot words of xct-tc-fix-slot-p (multi-value roots and extra arguments).
[[nodiscard]] bool xct_tc_val_slot_p(int64_t off) {
  return (((off & int64_t{7}) == int64_t{0}) &&
    (((off >= int64_t{232}) && (off < int64_t{264})) ||
      ((off >= int64_t{512}) && (off < int64_t{8704}))));
}

/// True when the w bytes at thread-context offset off lie inside the 128 KiB block (docs/ACR.md): the memory around it
/// belongs to other mappings (another thread's block in the ACR pool), which no compiled code reaches through it.
[[nodiscard]] bool xct_tc_in_block_p(int64_t off, int64_t w) {
  return ((off >= int64_t{0}) && (al_fx_add(off, w) <= int64_t{131072}));
}

/// Initial content of thread-context word off, which the runtime owns: public (it predates the analyzed code, whose
/// secret TCB stores are sinks or set "unkst", which xca-tc-region-join adds), but possibly a pointer: a GC heap
/// address or a stale value in the plain-data words (xav-tc-clean-p, mv-roots and the extra-argument area included),
/// and in every other word also a frame or TCB address (the catch chain, the stack limits, the arena and FFI frames).
/// A pointer derived from it is unattributed, so it reads and writes nothing as another region's data, and outside
/// the plain-data words it may also reach the TCB (xca-tc-p).
[[nodiscard]] AlVal xct_tc_init_av(int64_t off) {
  return xct_mk(
    nullptr,
    int64_t{0},
    int64_t{0},
    nullptr,
    nullptr,
    al_if(al_truthy(xav_tc_clean_p(off, int64_t{8})), [&]() { return xct_unk_rs(); }, [&]() { return al_put(xct_unk_rs(), "tcb", true); }),
    nullptr
  );
}

/// Abstract load of thread-context word off from the "gs" map: (values c av). The map joins every analyzed store,
/// wherever it ran, and the word may still hold its initial content (xct-tc-init-av) where none reached it first, so
/// the result joins that content too. A value slot no analyzed code has written (and the entry function did not
/// receive) reads as a public tagged fixnum so a caller's later store does not join stale unknown bits into it while
/// the rounds converge, and records a violation: in the final round the map holds every store of the converged
/// analysis, so such a read is a genuinely unwritten slot (fail closed).
[[nodiscard]] std::tuple<AlVal, AlVal> xct_tc_load(XaiCfgMap c, int64_t off, std::string where) {
  const auto v = al_get(al_get(c, "gs"), off);
  if (!al_is_null(v)) {
    return std::make_tuple(c, xct_join(v, xct_tc_init_av(off)));
  } else if (xct_tc_val_slot_p(off)) {
    return std::make_tuple(xct_viol(
      c,
      al_cat(where, ": read of thread-context value slot ", al_str(off), " that no analyzed code writes (fail closed)")
    ), xct_mk(nullptr, int64_t{7}, int64_t{0}, nullptr, true, nullptr, nullptr));
  } else {
    return std::make_tuple(c, xct_tc_init_av(off));
  }
}

/// Taint and region-set union of the "gs" slots in slots: (values c s rs). Each slot reads through xct-tc-load (an
/// unwritten value slot fails closed) and contributes its region set as its bytes carry it (xct-mem-rs).
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xct_tc_load_span_loop(XaiCfgMap c, std::vector<AlVal> slots, std::string where, auto s, auto rs) {
  if (al_list_empty(slots)) {
    return std::make_tuple(c, s, rs);
  } else {
    const auto [c1, v] = xct_tc_load(c, al_head(slots), where);
    return xct_tc_load_span_loop(
      c1,
      al_tail(slots),
      where,
      al_or(s, [&]() -> AlVal { return (!al_is_null(xct_s(v))); }),
      xct_rs_union(rs, xct_mem_rs(v))
    );
  }
}

/// Width- and alignment-aware TCB load over every 8-byte aligned slot overlapping [off, off + w): (values c av). It
/// joins the taint of every overlapped slot and strips exact bit-level facts (overlapping writes to adjacent aligned
/// slots cannot be laundered, and no flow-insensitive "gs" word is ever read verbatim), but keeps their region sets
/// (xct-span-rs): a 16-byte or unaligned reload of a public pointer to secret data still reaches it.
[[nodiscard]] std::tuple<AlVal, AlVal> xct_tc_load_span(XaiCfgMap c, int64_t off, int64_t w, std::string where) {
  const auto [c1, s, rs] = xct_tc_load_span_loop(c, xcb_span(off, w), where, nullptr, nullptr);
  return std::make_tuple(c1, xct_mk(
    s,
    int64_t{0},
    int64_t{0},
    nullptr,
    (w <= int64_t{4}),
    xct_span_rs(rs, off),
    nullptr
  ));
}

/// True for a rip-relative / literal-pool value cell of an immutable constant: a quoted literal (xq_*), an
/// interned symbol (xsym_*), a BigInt literal (xbig_*) or the runtime's frozen empty-string root (rt_val_empty_str).
/// The value it holds points into constant data, which no code writes (the Level B counterpart of a Level A h.const).
[[nodiscard]] bool xct_const_cell_p(auto lbl) {
  return (al_is_str(lbl) &&
    (al_truthy(xav_str_starts_with_p(lbl, "xq_")) ||
      al_truthy(xav_str_starts_with_p(lbl, "xsym_")) ||
      al_truthy(xav_str_starts_with_p(lbl, "xbig_")) ||
      al_equal(lbl, "rt_val_empty_str")));
}

/// Abstract value loaded from the value cell lbl: the cell's own taint, and for an immutable constant cell a
/// pointer into the public "const" region, a tagged string of length 0 for the empty-string root (any other cell
/// may hold a pointer anywhere: unattributed).
[[nodiscard]] AlVal xct_cell_load_av(XaiCfgMap c, auto lbl) {
  const auto [s, fx] = xct_rg_read_loop(c, al_list(al_cat("g:", al_str(lbl))), nullptr, nullptr, true);
  if (al_is_null(s) && xct_const_cell_p(lbl)) {
    if (al_equal(lbl, "rt_val_empty_str")) {
      return xct_with_ln(xct_ptr_av("cstr", "str"), al_put(AlMap{}, int64_t{0}, true));
    } else {
      return xct_ptr_av("const", "obj");
    }
  } else {
    return xct_mk(s, int64_t{0}, int64_t{0}, nullptr, fx, xct_unk_rs(), nullptr);
  }
}

/// True when the value or anything it may point to is secret (fail closed for unattributed pointers).
[[nodiscard]] bool xct_reach_secret_p(XaiCfgMap c, auto v) {
  if (al_is_null(v)) {
    return false;
  } else if (al_truthy(xct_s(v))) {
    return true;
  } else if (al_is_null(xct_rs(v))) {
    return false;
  } else {
    return al_truthy(xav_list_any_p(
      [=](std::string id) -> bool {
        const auto r = xct_rg_get(c, id);
        return ((!al_is_null(al_at_c<0>(r))) || (!al_is_null(al_at_c<1>(r))));
      },
      al_map_keys(xct_rs(v))
    ));
  }
}

/// Abstract tag value for a pointer to a region kind (string tag 2, i64-vec tag 5), unknown otherwise.
[[nodiscard]] int64_t xct_kind_tag(std::string kind) {
  if (al_equal(kind, "str")) {
    return int64_t{2};
  } else if (al_equal(kind, "i64vec") || al_equal(kind, "sbuf")) {
    return int64_t{5};
  } else {
    return int64_t{-1};
  }
}

/// Public pointer to region id with the tag implied by kind.
[[nodiscard]] AlVal xct_ptr_av(std::string id, std::string kind) {
  const auto tg = xct_kind_tag(kind);
  if (tg < int64_t{0}) {
    return xct_with_po(
      xct_mk(
        nullptr,
        int64_t{0},
        int64_t{0},
        nullptr,
        nullptr,
        al_put(AlMap{}, id, true),
        nullptr
      ),
      al_if(al_equal(kind, "obj"), [&]() { return nullptr; }, [&]() { return int64_t{0}; })
    );
  } else {
    return xct_with_po(
      xct_mk(
        nullptr,
        (tg ^ int64_t{7}),
        tg,
        nullptr,
        nullptr,
        al_put(AlMap{}, id, true),
        nullptr
      ),
      tg
    );
  }
}

/// The pinned heap pointer (x86-64 r12, AArch64 x27): a public pointer into the "hp" region, which holds every object
/// allocated inline by bumping it (its content taint is the join of all their stores; object positions are unknown).
/// Object position 0 marks it fresh: no live copy of its current value exists (see xct-hp-fresh-p).
[[nodiscard]] AlVal xct_hp_av() {
  return xct_ptr_av("hp", "obj");
}

/// The pinned heap pointer at a function entry: fresh (no copy of its value is live yet).
[[nodiscard]] AlVal xct_hp_entry_av() {
  return xct_with_po(xct_hp_av(), int64_t{0});
}

/// Register the "hp" region as initially public (an unknown region would read as fully secret).
[[nodiscard]] XaiCfgMap xct_hp_init(XaiCfgMap c) {
  return xct_rg_put(c, "hp", nullptr, nullptr, true, "obj");
}

/// True when v is exactly the public pinned heap pointer (region set {"hp"}).
[[nodiscard]] bool xct_hp_reg_p(auto v) {
  return ((!al_truthy(xct_s(v))) &&
    (!al_is_null(xct_rs(v))) &&
    al_has(xct_rs(v), "hp") &&
    (al_len(al_map_keys(xct_rs(v))) == int64_t{1}));
}

/// True when v is the fresh pinned heap pointer: a copy of it starts a new object that no other pointer reaches.
[[nodiscard]] bool xct_hp_fresh_p(auto v) {
  return (xct_hp_reg_p(v) && al_equal(xct_po(v), int64_t{0}));
}

/// Copy of the pinned heap pointer at instruction idx (the start of an inline bump allocation): (values c av), a public
/// pointer at object position 0 into the fresh field-tracked region "hp@<fn>@<idx>", whose stores also join into
/// "hp". The object is reached only through this copy until it is tagged, as compiled bump sequences guarantee; callers
/// take it only from a fresh heap pointer (xcb-hp-copy), so two copies of one value never become two objects.
[[nodiscard]] std::tuple<AlVal, AlVal> xct_hp_copy(XaiCfgMap c, int64_t idx) {
  const auto site = al_cat("hp@", al_get(c, "fn"), "@", al_str(idx));
  return std::make_tuple(xct_fld_init(xct_rg_put(c, site, nullptr, nullptr, true, "obj"), site, {}), xct_with_po(
    xct_mk(
      nullptr,
      int64_t{0},
      int64_t{0},
      nullptr,
      nullptr,
      al_put(AlMap{}, site, true),
      nullptr
    ),
    int64_t{0}
  ));
}

/// Public tagged fixnum result with taint s (low 3 bits known zero).
[[nodiscard]] AlVal xct_fixnum_av(auto s) {
  return xct_mk(s, int64_t{7}, int64_t{0}, nullptr, nullptr, nullptr, nullptr);
}

/// Explicit M4b x86-64 JIT compatibility trap aliases (`rt_err_i64_r0..15` -> `rt_err_not_num`,
/// `src/xa_comp_mod_m4b.aln:671-678`), audited by exact name with zero prefix wildcards.
// local
[[nodiscard]] bool xct_rt_err_r_alias_p(std::string name) {
  return ((al_len(name) >= int64_t{13}) &&
    (al_len(name) <= int64_t{14}) &&
    al_string_eq_at(name, int64_t{0}, "rt_err_i64_r") &&
    (al_equal(name, "rt_err_i64_r0") ||
      al_equal(name, "rt_err_i64_r1") ||
      al_equal(name, "rt_err_i64_r2") ||
      al_equal(name, "rt_err_i64_r3") ||
      al_equal(name, "rt_err_i64_r4") ||
      al_equal(name, "rt_err_i64_r5") ||
      al_equal(name, "rt_err_i64_r6") ||
      al_equal(name, "rt_err_i64_r7") ||
      al_equal(name, "rt_err_i64_r8") ||
      al_equal(name, "rt_err_i64_r9") ||
      al_equal(name, "rt_err_i64_r10") ||
      al_equal(name, "rt_err_i64_r11") ||
      al_equal(name, "rt_err_i64_r12") ||
      al_equal(name, "rt_err_i64_r13") ||
      al_equal(name, "rt_err_i64_r14") ||
      al_equal(name, "rt_err_i64_r15")));
}

/// Explicit audited `rt_err_*` noreturn trap definitions across core/Wave-1 runtimes (`src/xa_air_rt_{core,w1_data,w1_num_big,w1_sys_gc}.aln`)
/// and M4b `rt_err_i64_r0..15` aliases; explicitly excludes returning helper `rt_err_i64_msg` and rejects unknown names.
// local
[[nodiscard]] bool xct_rt_err_abort_p(std::string name) {
  return ((al_len(name) >= int64_t{9}) &&
    al_string_eq_at(name, int64_t{0}, "rt_err_") &&
    (al_equal(name, "rt_err_pair") ||
      al_equal(name, "rt_err_pair_val") ||
      al_equal(name, "rt_err_not_num") ||
      al_equal(name, "rt_err_not_num_val") ||
      al_equal(name, "rt_err_not_str") ||
      al_equal(name, "rt_err_not_str_val") ||
      al_equal(name, "rt_err_not_vec") ||
      al_equal(name, "rt_err_str_big") ||
      al_equal(name, "rt_err_str_big_val") ||
      al_equal(name, "rt_err_arity") ||
      al_equal(name, "rt_err_arity_clo") ||
      al_equal(name, "rt_err_notfn") ||
      al_equal(name, "rt_err_user") ||
      al_equal(name, "rt_err_type") ||
      al_equal(name, "rt_err_type_val") ||
      al_equal(name, "rt_err_i64raw_ovf") ||
      al_equal(name, "rt_err_i64_val") ||
      al_equal(name, "rt_err_catch_depth") ||
      al_equal(name, "rt_err_expects") ||
      al_equal(name, "rt_err_len_type") ||
      al_equal(name, "rt_err_not_map") ||
      al_equal(name, "rt_err_not_slice") ||
      al_equal(name, "rt_err_depth") ||
      al_equal(name, "rt_err_i32_rng") ||
      al_equal(name, "rt_err_u8_rng") ||
      al_equal(name, "rt_err_vsz") ||
      al_equal(name, "rt_err_not_f64") ||
      al_equal(name, "rt_err_not_i64v") ||
      al_equal(name, "rt_err_not_f64v") ||
      al_equal(name, "rt_err_not_f32v") ||
      al_equal(name, "rt_err_not_i32v") ||
      al_equal(name, "rt_err_not_u8v") ||
      al_equal(name, "rt_err_f32add_len") ||
      al_equal(name, "rt_err_i32add_len") ||
      al_equal(name, "rt_err_nul") ||
      al_equal(name, "rt_err_io") ||
      al_equal(name, "rt_err_f64_int") ||
      al_equal(name, "rt_err_arena_depth") ||
      xct_rt_err_r_alias_p(name)));
}

/// Explicit audited noreturn runtime abort traps and aliases across supported runtimes (zero prefix wildcards;
/// excludes returning helpers such as `rt_err_i64_msg` and fails closed on unknown or non-trap names).
[[nodiscard]] bool xct_rt_abort_p(std::string name) {
  return ((al_len(name) >= int64_t{9}) &&
    al_string_eq_at(name, int64_t{0}, "rt_") &&
    (al_equal(name, "rt_prim_oob") ||
      al_equal(name, "rt_prim_oob_val") ||
      al_equal(name, "rt_div_zero") ||
      al_equal(name, "rt_b_error") ||
      al_equal(name, "rt_sb_stack_err") ||
      al_equal(name, "rt_sb_cap_err") ||
      al_equal(name, "rt_sandbox_fuel_err") ||
      al_equal(name, "rt_sandbox_stack_err") ||
      al_equal(name, "rt_sandbox_mem_err") ||
      al_equal(name, "rt_gc_oom") ||
      al_equal(name, "rt_fatal_str") ||
      al_equal(name, "rt_fatal_str_plain") ||
      al_equal(name, "rt_bad_ret") ||
      al_equal(name, "rt_bytes_notstr") ||
      xct_rt_err_abort_p(name)));
}

/// Summary class of a runtime helper, or nil when it has no audited constant-time summary.
[[nodiscard]] AlVal xct_rt_kind(std::string name) {
  if (al_equal(name, "rt_b_len") ||
    al_equal(name, "rt_b_length") ||
    al_equal(name, "rt_b_string_length") ||
    al_equal(name, "rt_b_vec_len") ||
    al_equal(name, "rt_b_i64_vec_len")) {
    return "len";
  } else if (al_equal(name, "rt_b_at") || al_equal(name, "rt_b_i64_vec_ref")) {
    return "at";
  } else if (al_equal(name, "rt_b_bytes_u32_at") ||
    al_equal(name, "rt_b_bytes_u16_at") ||
    al_equal(name, "rt_b_bytes_u56_at") ||
    al_equal(name, "rt_b_bytes_u16be_at") ||
    al_equal(name, "rt_b_bytes_u32be_at") ||
    al_equal(name, "rt_b_char_code_at")) {
    return "bytes";
  } else if (al_equal(name, "rt_b_put") ||
    al_equal(name, "rt_fbip_i64_vec_set") ||
    al_equal(name, "rt_b_i64_vec_set")) {
    return "vset";
  } else if (al_equal(name, "rt_b_i64_vec_make")) {
    return "vmake";
  } else if (al_equal(name, "rt_b_i64_vec_from_list")) {
    return "vlist";
  } else if (al_equal(name, "rt_b_i64_vec_ntt") || al_equal(name, "rt_fbip_i64_vec_ntt")) {
    return "vntt";
  } else if (al_equal(name, "rt_b_i64_vec_pqmul") || al_equal(name, "rt_fbip_i64_vec_pqmul")) {
    return "vpqmul";
  } else if (al_equal(name, "rt_b_i64_vec_ecc") || al_equal(name, "rt_fbip_i64_vec_ecc")) {
    return "vecc";
  } else if (al_equal(name, "rt_b_bytes_keccak_f1600") ||
    al_equal(name, "rt_b_bytes_keccak_absorb") ||
    al_equal(name, "rt_b_bytes_keccak_sponge") ||
    al_equal(name, "rt_b_bytes_sha512") ||
    al_equal(name, "rt_b_bytes_sha384") ||
    al_equal(name, "rt_b_bytes_sha1") ||
    al_equal(name, "rt_b_bytes_hmac_sha256_init") ||
    al_equal(name, "rt_b_sha256") ||
    al_equal(name, "rt_b_bytes_sha256_midstate") ||
    al_equal(name, "rt_b_bytes_keccak_f1600_4x") ||
    al_equal(name, "rt_b_bytes_keccak_xof4x")) {
    return "keccak";
  } else if (al_equal(name, "rt_b_hmac_sha256") ||
    al_equal(name, "rt_b_bytes_hmac_sha1") ||
    al_equal(name, "rt_b_bytes_hmac_sha256_mac")) {
    return "hmac";
  } else if (al_equal(name, "rt_b_bytes_sha256_from_midstate")) {
    return "sha256-mid";
  } else if (al_equal(name, "rt_b_bytes_blake2b") || al_equal(name, "rt_b_bytes_blake2b_param")) {
    return "blake2b";
  } else if (al_equal(name, "rt_b_bytes_aes128_ecb_block") ||
    al_equal(name, "rt_b_bytes_aes256_ecb_block") ||
    al_equal(name, "rt_b_bytes_aes128_ecb_decrypt_block") ||
    al_equal(name, "rt_b_bytes_aes256_ecb_decrypt_block")) {
    return "aead-ecb";
  } else if (al_equal(name, "rt_b_bytes_aes128_cbc_mac")) {
    return "aead-cbcmac";
  } else if (al_equal(name, "rt_b_bytes_aes128_ctr32be")) {
    return "aead-ctr";
  } else if (al_equal(name, "rt_b_bytes_aes128_gcm_seal") ||
    al_equal(name, "rt_b_bytes_aes256_gcm_seal") ||
    al_equal(name, "rt_b_bytes_aes128_gcm_seal_iv") ||
    al_equal(name, "rt_b_bytes_aes256_gcm_seal_iv") ||
    al_equal(name, "rt_b_bytes_chacha20_poly1305_seal") ||
    al_equal(name, "rt_b_bytes_aes256_gcm_siv_seal")) {
    return "aead-seal";
  } else if (al_equal(name, "rt_b_bytes_aes128_gcm_open") ||
    al_equal(name, "rt_b_bytes_aes256_gcm_open") ||
    al_equal(name, "rt_b_bytes_aes128_gcm_open_iv") ||
    al_equal(name, "rt_b_bytes_aes256_gcm_open_iv") ||
    al_equal(name, "rt_b_bytes_chacha20_poly1305_open") ||
    al_equal(name, "rt_b_bytes_aes256_gcm_siv_open")) {
    return "aead-open";
  } else if (al_equal(name, "rt_b_secret_slot_aead_seal_into") ||
    al_equal(name, "rt_fbip_secret_slot_aead_seal_into")) {
    return "sslot-seal-into";
  } else if (al_equal(name, "rt_b_secret_slot_aead_open_into") ||
    al_equal(name, "rt_fbip_secret_slot_aead_open_into")) {
    return "sslot-open-into";
  } else if (al_equal(name, "rt_b_secret_slot_quic_1rtt_seal_into") ||
    al_equal(name, "rt_fbip_secret_slot_quic_1rtt_seal_into")) {
    return "sslot-quic-seal";
  } else if (al_equal(name, "rt_b_secret_slot_quic_1rtt_open_into") ||
    al_equal(name, "rt_fbip_secret_slot_quic_1rtt_open_into")) {
    return "sslot-quic-open";
  } else if (al_equal(name, "rt_b_secret_slot_tls13_seal")) {
    return "sslot-tls13-seal";
  } else if (al_equal(name, "rt_b_secret_slot_tls13_open")) {
    return "sslot-tls13-open";
  } else if (al_equal(name, "rt_b_i32_vec_argon2_fill_block") ||
    al_equal(name, "rt_fbip_i32_vec_argon2_fill_block")) {
    return "argon2-fill";
  } else if (al_equal(name, "rt_b_bytes_modexp_ct")) {
    return "modexp";
  } else if (al_equal(name, "rt_b_strbuf_new")) {
    return "sbnew";
  } else if (al_equal(name, "rt_alloc")) {
    return "alloc";
  } else if (al_equal(name, "rt_fbip_strbuf_push_u56") ||
    al_equal(name, "rt_fbip_strbuf_push_u32") ||
    al_equal(name, "rt_fbip_strbuf_push_u16") ||
    al_equal(name, "rt_fbip_strbuf_push_byte")) {
    return "sbpush";
  } else if (al_equal(name, "rt_b_strbuf_push_str") || al_equal(name, "rt_fbip_strbuf_push_str")) {
    return "sbpush-str";
  } else if (al_equal(name, "rt_b_strbuf_push_slice") || al_equal(name, "rt_fbip_strbuf_push_slice")) {
    return "sbpush-slice";
  } else if (al_equal(name, "rt_b_strbuf_to_str") || al_equal(name, "rt_fbip_strbuf_to_str")) {
    return "sbstr";
  } else if (al_equal(name, "rt_str_append2") || al_equal(name, "rt_b_substring")) {
    return "strcopy";
  } else if (al_equal(name, "rt_b_bytes_patch_u32")) {
    return "patch32";
  } else if (al_equal(name, "rt_w1d_vec_writable") ||
    al_equal(name, "rt_w1d_strbuf_writable") ||
    al_equal(name, "rt_w1d_in_nursery") ||
    al_equal(name, "rt_w1d_hash_seed")) {
    return "meta0";
  } else if (al_equal(name, "rt_b_fxmulhi")) {
    return "mulhi";
  } else if (al_equal(name, "rt_val_to_raw_i64")) {
    return "unbox";
  } else if (al_equal(name, "rt_i64_to_val")) {
    return "box";
  } else if (al_equal(name, "rt_aead_hw_probe")) {
    return "hw-probe";
  } else if (al_equal(name, "rt_aead_aes128_gcm_hw") || al_equal(name, "rt_aead_aes256_gcm_hw")) {
    return "zc-gcm-hw";
  } else if (al_equal(name, "rt_aead_chacha20_avx2") || al_equal(name, "rt_aead_chacha20_avx512")) {
    return "zc-cc-hw";
  } else if (al_equal(name, "rt_sha256_blocks_shani")) {
    return "zc-shani";
  } else if (al_equal(name, "rt_ffi_zc_sha256") || al_equal(name, "rt_ffi_zc_hmac_sha256")) {
    return "zc-ffi-hash";
  } else if (al_equal(name, "rt_ffi_zc_aes128_gcm_seal") ||
    al_equal(name, "rt_ffi_zc_aes128_gcm_open") ||
    al_equal(name, "rt_ffi_zc_aes256_gcm_seal") ||
    al_equal(name, "rt_ffi_zc_aes256_gcm_open") ||
    al_equal(name, "rt_ffi_zc_chacha20_poly1305_seal") ||
    al_equal(name, "rt_ffi_zc_chacha20_poly1305_open")) {
    return "zc-ffi-aead";
  } else if (xct_rt_abort_p(name)) {
    return "abort";
  } else {
    return nullptr;
  }
}

/// Argument n of a helper call (public when absent).
[[nodiscard]] AlVal xct_arg(std::vector<AlVal> args, int64_t n) {
  const auto v = al_nth(n, args);
  if (al_is_null(v)) {
    return xct_pub();
  } else {
    return v;
  }
}

/// Require a public argument for a helper, recording a violation otherwise.
[[nodiscard]] XaiCfgMap xct_need_pub(XaiCfgMap c, auto v, std::string what, std::string where) {
  if (al_truthy(xct_s(v))) {
    return xct_viol(c, al_cat(where, ": secret ", what));
  } else {
    return c;
  }
}

/// Require that a value stored by a helper has a public type tag (a secret non-fixnum would be boxed or dispatched).
[[nodiscard]] XaiCfgMap xct_need_fixnum(XaiCfgMap c, auto v, std::string name, std::string where) {
  if (al_truthy(xct_s(v)) && (!xct_fixnum_p(v))) {
    return xct_viol(
      c,
      al_cat(where, ": secret value of unproven type passed to ", name, " (secret-dependent dispatch or boxing)")
    );
  } else {
    return c;
  }
}

/// True when every region v may point into has a proven O(1) raw-buffer layout (str, i64vec or sbuf).
[[nodiscard]] bool xct_base_meta_p(XaiCfgMap c, auto v) {
  return ((!al_is_null(xct_rs(v))) &&
    al_truthy(xav_list_all_p(
      [=](std::string id) -> bool {
        return xct_meta_kind_p(al_at_c<3>(xct_rg_get(c, id)));
      },
      al_map_keys(xct_rs(v))
    )));
}

/// True when every region v may point into is proven to be an i64-vec.
[[nodiscard]] bool xct_base_i64vec_p(XaiCfgMap c, auto v) {
  return ((!al_is_null(xct_rs(v))) &&
    al_truthy(xav_list_all_p(
      [=](std::string id) -> bool {
        return al_equal(al_at_c<3>(xct_rg_get(c, id)), "i64vec");
      },
      al_map_keys(xct_rs(v))
    )));
}

/// Apply the CT summary of a reading helper class (len, at, bytes) to args. The O(1) len/at summaries apply only
/// when every base region is proven str, i64vec or sbuf; otherwise polymorphic helpers may walk a list or dispatch
/// on object headers, so any reachable secret fails closed. Runtime readers branch on header/length words (and
/// compute negative-index addresses from length), so bytes/at require public header and length metadata, and len
/// helpers that dispatch on the header word require a public header word.
[[nodiscard]] std::tuple<AlVal, AlVal> xct_rt_read(XaiCfgMap c, std::string kind, std::string name, std::vector<AlVal> args, std::string where) {
  const auto v = xct_arg(args, int64_t{0});
  const auto i = xct_arg(args, int64_t{1});
  const auto c1 = xct_need_pub(c, v, al_cat("object pointer passed to ", name), where);
  const auto c2 = al_if(al_equal(kind, "len"), [&]() { return c1; }, [&]() { return xct_need_pub(c1, i, al_cat("index passed to ", name), where); });
  const auto ids = xct_base_ids(v);
  if ((al_equal(kind, "len") || al_equal(kind, "at")) && (!(xct_base_meta_p(c2, v)))) {
    if (xct_reach_secret_p(c2, v)) {
      return std::make_tuple(xct_viol(
        c2,
        al_cat(where, ": ", name, " on unproven container kind reaching secret data (may walk a list or dispatch on secret header, fail closed)")
      ), xct_top());
    } else {
      return std::make_tuple(c2, al_if(al_equal(kind, "len"), [&]() { return xct_with_nn(xct_mk(nullptr, int64_t{7}, int64_t{0}, nullptr, nullptr, nullptr, nullptr)); }, [&]() { return xct_mk(nullptr, int64_t{0}, int64_t{0}, nullptr, nullptr, xct_unk_rs(), nullptr); }));
    }
  } else {
    const auto [s, fx] = [&]() -> std::tuple<AlVal, AlVal> {
      if (al_equal(kind, "len")) {
        return xct_rg_read_meta(c2, ids);
      } else {
        return xct_rg_read_loop(c2, ids, nullptr, nullptr, true);
      }
    }();
    if (al_equal(kind, "len")) {
      const auto hdr_disp = ((!(al_equal(name, "rt_b_string_length"))) &&
        (!((al_equal(name, "rt_b_len") || al_equal(name, "rt_b_length")) &&
          (xct_low3(v) == int64_t{2}))));
      const auto [hs, _hf] = [&]() -> std::tuple<AlVal, AlVal> {
        if (al_truthy(hdr_disp)) {
          return xct_rg_read_hdr(c2, ids);
        } else {
          return std::make_tuple(nullptr, true);
        }
      }();
      const auto c3 = [&]() -> AlVal {
        if (al_truthy(hs)) {
          return xct_viol(
            c2,
            al_cat(where, ": secret container header passed to ", name, " (header-dependent dispatch)")
          );
        } else {
          return c2;
        }
      }();
      return std::make_tuple(c3, xct_with_nn(xct_mk(s, int64_t{7}, int64_t{0}, nullptr, nullptr, nullptr, nullptr)));
    } else if (al_equal(kind, "bytes")) {
      const auto c3 = [&]() -> AlVal {
        if (xct_rg_meta_sec_p(c2, ids, false)) {
          return xct_viol(
            c2,
            al_cat(where, ": secret container length or metadata passed to ", name, " (length-dependent bounds check or negative-index address)")
          );
        } else {
          return c2;
        }
      }();
      return std::make_tuple(c3, xct_fixnum_av(s));
    } else {
      const auto c3 = [&]() -> AlVal {
        if (xct_rg_meta_sec_p(c2, ids, false)) {
          return xct_viol(
            c2,
            al_cat(where, ": secret container length or metadata passed to ", name, " (header dispatch, length-dependent bounds check or negative-index address)")
          );
        } else {
          return c2;
        }
      }();
      if (al_truthy(s) && (!al_truthy(fx))) {
        return std::make_tuple(xct_viol(
          c3,
          al_cat(where, ": ", name, " on secret content of unproven fixnum range (secret-dependent boxing)")
        ), xct_top());
      } else {
        return std::make_tuple(c3, al_if(al_truthy(fx), [&]() { return xct_fixnum_av(s); }, [&]() { return xct_mk(s, int64_t{0}, int64_t{0}, nullptr, nullptr, xct_unk_rs(), nullptr); }));
      }
    }
  }
}

/// Only the fixnum fast path of `rt_val_to_raw_i64` is modeled (an arithmetic shift by 3 keeping taint and provenance);
/// an unproven tag may take the BigInt path, which reads through the pointer and is not modeled: fail closed.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xct_rt_unbox(XaiCfgMap c, auto v, std::string name, std::string where) {
  return std::make_tuple([&]() -> AlVal {
    if (xct_fixnum_p(v)) {
      return c;
    } else {
      return xct_viol(
        c,
        al_cat(where, ": value of unproven type passed to ", name, " (BigInt path not modeled, fail closed)")
      );
    }
  }(), xct_shr_k(v, int64_t{3}, true), true);
}

/// Only the non-allocating path of `rt_i64_to_val` is modeled (a shift by 3 keeping taint and provenance); a raw value
/// outside proven signed 61-bit range may allocate a BigInt and run the GC, which is not modeled: fail closed.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xct_rt_box(XaiCfgMap c, auto r, std::string name, std::string where) {
  return std::make_tuple([&]() -> AlVal {
    if (al_truthy(xct_fx(r))) {
      return c;
    } else {
      return xct_viol(
        c,
        al_cat(where, ": raw value of unproven fixnum range passed to ", name, " (allocating path not modeled, fail closed)")
      );
    }
  }(), xct_shl_k(r, int64_t{3}), true);
}

/// Apply the CT summary of a writing or allocating helper class to args; site names a fresh region.
[[nodiscard]] std::tuple<AlVal, AlVal> xct_rt_write(XaiCfgMap c, std::string kind, std::string name, std::vector<AlVal> args, std::string site, std::string where) {
  const auto a0 = xct_arg(args, int64_t{0});
  const auto a1 = xct_arg(args, int64_t{1});
  const auto a2 = xct_arg(args, int64_t{2});
  if (al_equal(kind, "vset")) {
    const auto c1 = xct_need_pub(
      xct_need_pub(c, a0, al_cat("object pointer passed to ", name), where),
      a1,
      al_cat("index passed to ", name),
      where
    );
    const auto ids = xct_base_ids(a0);
    if (al_equal(name, "rt_b_put") && (!(xct_base_i64vec_p(c1, a0)))) {
      const auto c2 = [&]() -> AlVal {
        if (xct_store_taint(c1, a2)) {
          return xct_viol(
            c1,
            al_cat(where, ": secret value passed to polymorphic rt_b_put on unproven container kind (may range-trap or dispatch on secret, fail closed)")
          );
        } else if (xct_reach_secret_p(c1, a0)) {
          return xct_viol(
            c1,
            al_cat(where, ": polymorphic rt_b_put on unproven container reaching secret data (fail closed)")
          );
        } else {
          return c1;
        }
      }();
      return std::make_tuple(xct_rg_write_loop(c2, ids, nullptr, xct_store_taint(c2, a2), nullptr), a0);
    } else {
      const auto c2 = xct_need_fixnum(c1, a2, name, where);
      const auto c3 = al_if(xct_rg_meta_sec_p(c2, ids, false), [&]() { return xct_viol(c2, al_cat(where, ": secret vector length or metadata passed to ", name)); }, [&]() { return c2; });
      return std::make_tuple(xct_rg_write_loop(c3, ids, int64_t{16}, xct_store_taint(c3, a2), xct_fixnum_p(a2)), a0);
    }
  } else if (al_equal(kind, "vntt")) {
    return xct_rt_ntt(c, name, args, site, where);
  } else if (al_equal(kind, "vpqmul")) {
    return xct_rt_pqmul(c, name, args, site, where);
  } else if (al_equal(kind, "vecc")) {
    return xct_rt_ecc(c, name, args, site, where);
  } else if (al_equal(kind, "keccak")) {
    return xct_rt_keccak(c, name, args, site, where);
  } else if (al_equal(kind, "hmac")) {
    return xct_rt_hmac(c, name, args, site, where);
  } else if (al_equal(kind, "sha256-mid")) {
    return xct_rt_sha256_mid(c, name, args, site, where);
  } else if (al_equal(kind, "blake2b")) {
    return xct_rt_blake2b(c, name, args, site, where);
  } else if (al_equal(kind, "aead-ecb") ||
    al_equal(kind, "aead-cbcmac") ||
    al_equal(kind, "aead-ctr") ||
    al_equal(kind, "aead-seal") ||
    al_equal(kind, "aead-open")) {
    return xct_rt_aead(c, kind, name, args, site, where);
  } else if (al_equal(kind, "sslot-seal-into") || al_equal(kind, "sslot-open-into")) {
    return xct_rt_sslot_aead_into(c, al_equal(kind, "sslot-open-into"), name, args, site, where);
  } else if (al_equal(kind, "sslot-quic-seal") || al_equal(kind, "sslot-quic-open")) {
    return xct_rt_sslot_quic(c, al_equal(kind, "sslot-quic-open"), name, args, site, where);
  } else if (al_equal(kind, "sslot-tls13-seal") || al_equal(kind, "sslot-tls13-open")) {
    return xct_rt_sslot_tls13(c, al_equal(kind, "sslot-tls13-open"), name, args, site, where);
  } else if (al_equal(kind, "argon2-fill")) {
    return xct_rt_argon2_fill(c, name, args, site, where);
  } else if (al_equal(kind, "modexp")) {
    return xct_rt_modexp(c, name, args, site, where);
  } else if (al_equal(kind, "strcopy")) {
    return xct_rt_strcopy(c, name, args, site, where);
  } else if (al_equal(kind, "patch32")) {
    const auto c1 = xct_need_pub(
      xct_need_pub(c, a0, al_cat("string pointer passed to ", name), where),
      a1,
      al_cat("offset passed to ", name),
      where
    );
    const auto c2 = xct_need_fixnum(c1, a2, name, where);
    const auto ids = xct_base_ids(a0);
    const auto [ms, mfx] = xct_rg_read_meta(c2, ids);
    const auto [cs, cfx] = xct_rg_read_loop(c2, ids, int64_t{16}, nullptr, true);
    return std::make_tuple(xct_rg_put(
      al_if(al_truthy(ms), [&]() { return xct_viol(c2, al_cat(where, ": secret string length passed to ", name)); }, [&]() { return c2; }),
      site,
      nullptr,
      al_or(cs, [&]() -> AlVal { return xct_s(a2); }),
      nullptr,
      "str"
    ), xct_with_ln(xct_ptr_av(site, "str"), xct_ln(a0)));
  } else if (al_equal(kind, "vmake")) {
    const auto c1 = xct_need_fixnum(
      xct_need_pub(c, a0, al_cat("allocation length passed to ", name), where),
      a1,
      name,
      where
    );
    return std::make_tuple(xct_rg_put(c1, site, nullptr, xct_s(a1), xct_fixnum_p(a1), "i64vec"), xct_ptr_av(site, "i64vec"));
  } else if (al_equal(kind, "sbnew")) {
    return std::make_tuple(xct_rg_put(
      xct_need_pub(c, a0, al_cat("capacity passed to ", name), where),
      site,
      nullptr,
      nullptr,
      nullptr,
      "sbuf"
    ), xct_ptr_av(site, "sbuf"));
  } else if (al_equal(kind, "vlist")) {
    const auto c0 = xct_need_pub(c, a0, al_cat("list pointer passed to ", name), where);
    const auto c1 = [&]() -> AlVal {
      if (xct_reach_secret_p(c0, a0)) {
        return xct_viol(
          c0,
          al_cat(where, ": secret list content passed to ", name, " (secret-dependent spine walk, allocation length and element tag dispatch)")
        );
      } else {
        return c0;
      }
    }();
    return std::make_tuple(xct_rg_put(c1, site, nullptr, nullptr, nullptr, "i64vec"), xct_ptr_av(site, "i64vec"));
  } else if (al_equal(kind, "alloc")) {
    return std::make_tuple(xct_fld_init(
      xct_rg_put(
        xct_need_pub(c, a0, al_cat("allocation length passed to ", name), where),
        site,
        nullptr,
        nullptr,
        nullptr,
        "obj"
      ),
      site,
      {}
    ), xct_with_po(xct_ptr_av(site, "obj"), int64_t{0}));
  } else if (al_equal(kind, "sbpush")) {
    const auto c1 = xct_need_fixnum(
      xct_need_pub(c, a0, al_cat("buffer pointer passed to ", name), where),
      a1,
      name,
      where
    );
    const auto ids = xct_base_ids(a0);
    const auto c2 = al_if(xct_rg_meta_sec_p(c1, ids, true), [&]() { return xct_viol(c1, al_cat(where, ": secret buffer metadata or length passed to ", name)); }, [&]() { return c1; });
    return std::make_tuple(xct_rg_write_loop(c2, ids, int64_t{24}, xct_s(a1), nullptr), a0);
  } else if (al_equal(kind, "sbpush-str") || al_equal(kind, "sbpush-slice")) {
    return xct_rt_sbpush_span(c, al_equal(kind, "sbpush-slice"), name, args, site, where);
  } else {
    return xct_rt_sbstr(c, name, a0, site, where);
  }
}

/// CT summary of `strbuf-push-str!` / `strbuf-push-slice!` (`rt_b_` copy, `rt_fbip_` in place): builder pointer,
/// source string pointer, builder metadata (header/len/cap), source string metadata (header/len), and slice bounds
/// must all be public (they govern capacity checks, range checks and copy widths); byte content copies are
/// data-independent (zero rt_d_byte_strs lookup), so source content taint joins into the builder / fresh result.
[[nodiscard]] std::tuple<AlVal, AlVal> xct_rt_sbpush_span(XaiCfgMap c, bool slice_p, std::string name, std::vector<AlVal> args, std::string site, std::string where) {
  const auto a0 = xct_arg(args, int64_t{0});
  const auto a1 = xct_arg(args, int64_t{1});
  const auto c1 = xct_need_pub(
    xct_need_pub(c, a0, al_cat("buffer pointer passed to ", name), where),
    a1,
    al_cat("string pointer passed to ", name),
    where
  );
  const auto c2 = [&]() -> AlVal {
    if (slice_p) {
      return xct_need_pub(
        xct_need_pub(c1, xct_arg(args, int64_t{2}), al_cat("start passed to ", name), where),
        xct_arg(args, int64_t{3}),
        al_cat("end passed to ", name),
        where
      );
    } else {
      return c1;
    }
  }();
  const auto ids = xct_base_ids(a0);
  const auto sids = xct_base_ids(a1);
  const auto fb = xav_str_starts_with_p(name, "rt_fbip_");
  const auto [bc, _bfx] = xct_rg_read_loop(c2, ids, int64_t{24}, nullptr, true);
  const auto [sc, _sfx] = xct_rg_read_loop(c2, sids, int64_t{16}, nullptr, true);
  const auto c3 = al_if(xct_rg_meta_sec_p(c2, ids, true), [&]() { return xct_viol(c2, al_cat(where, ": secret buffer metadata or length passed to ", name)); }, [&]() { return c2; });
  const auto c4 = al_if(xct_rg_meta_sec_p(c3, sids, false), [&]() { return xct_viol(c3, al_cat(where, ": secret string length or metadata passed to ", name)); }, [&]() { return c3; });
  const auto taint = al_or(bc, [&]() -> AlVal { return sc; });
  const auto c5 = al_if(al_truthy(fb), [&]() { return xct_rg_write_loop(c4, ids, int64_t{24}, sc, nullptr); }, [&]() { return c4; });
  const auto c6 = xct_rg_put(c5, site, nullptr, taint, nullptr, "sbuf");
  const auto sv = xct_ptr_av(site, "sbuf");
  return std::make_tuple(c6, al_if(al_truthy(fb), [&]() { return xct_with_rs(sv, xct_rs_union(xct_rs(sv), xct_mem_rs(a0)), nullptr); }, [&]() { return sv; }));
}

/// CT summary of `strbuf-to-str`: the builder pointer and its length must be public (the length fixes the copy), and
/// the result string takes the builder's taints. The copying `rt_b_strbuf_to_str` returns a fresh string; the
/// consuming `rt_fbip_strbuf_to_str` retags the builder's block in place (its header, length and capacity words and the
/// last content word, src/xa_air_rt_w1_data_str.aln) and returns a pointer into it, so it writes the builder's regions
/// (dropping their field slots) and its result also points into them. Level B then retires every pointer to the
/// consumed block (xcb-rt-consume), whose tail the allocator may hand out again.
[[nodiscard]] std::tuple<AlVal, AlVal> xct_rt_sbstr(XaiCfgMap c, std::string name, auto a0, std::string site, std::string where) {
  const auto c1 = xct_need_pub(c, a0, al_cat("buffer pointer passed to ", name), where);
  const auto ids = xct_base_ids(a0);
  const auto fb = al_equal(name, "rt_fbip_strbuf_to_str");
  const auto [cs, cfx] = xct_rg_read_loop(c1, ids, int64_t{24}, nullptr, true);
  const auto ms = xct_rg_meta_sec_p(c1, ids, true);
  const auto c2 = [&]() -> AlVal {
    if (al_truthy(ms)) {
      return xct_viol(
        c1,
        al_cat(where, ": secret buffer length passed to ", name, " (length-dependent copy)")
      );
    } else {
      return c1;
    }
  }();
  const auto c3 = [&]() -> AlVal {
    if (al_truthy(fb)) {
      return xct_rg_write_loop(
        xct_rg_write_loop(c2, ids, int64_t{8}, ms, true),
        ids,
        int64_t{24},
        cs,
        nullptr
      );
    } else {
      return c2;
    }
  }();
  const auto sv = xct_ptr_av(site, "str");
  return std::make_tuple(xct_rg_put(c3, site, ms, cs, nullptr, "str"), al_if(al_truthy(fb), [&]() { return xct_with_rs(sv, xct_rs_union(xct_rs(sv), xct_mem_rs(a0)), nullptr); }, [&]() { return sv; }));
}

/// CT summary of two-string `cat` (rt_str_append2) and `sub` (rt_b_substring): the string pointers, their lengths and
/// the substring bounds must be public (they fix every branch, copy length and allocation); the bytes are copied with
/// data-independent control flow into a fresh string, or the result shares an operand (an empty side, a full range)
/// or the constant empty string, so it may point into any of those regions. A 1-byte substring is interned through a
/// lookup in rt_d_byte_strs indexed by its byte, so a secret source fails unless every possible length rules it out.
[[nodiscard]] std::tuple<AlVal, AlVal> xct_rt_strcopy(XaiCfgMap c, std::string name, std::vector<AlVal> args, std::string site, std::string where) {
  const auto cat_p = al_equal(name, "rt_str_append2");
  const auto srcs = al_if(al_truthy(cat_p), [&]() { return al_list(xct_arg(args, int64_t{0}), xct_arg(args, int64_t{1})); }, [&]() { return al_list(xct_arg(args, int64_t{0})); });
  const auto c1 = xav_list_fold(
    [=](XaiCfgMap acc, auto v) -> XaiCfgMap {
      return xct_need_pub(acc, v, al_cat("string pointer passed to ", name), where);
    },
    c,
    srcs
  );
  const auto c2 = [&]() -> AlVal {
    if (al_truthy(cat_p)) {
      return c1;
    } else {
      return xct_need_pub(
        xct_need_pub(c1, xct_arg(args, int64_t{1}), al_cat("start passed to ", name), where),
        xct_arg(args, int64_t{2}),
        al_cat("end passed to ", name),
        where
      );
    }
  }();
  const auto ids = xav_list_fold(
    [=](std::vector<AlVal> acc, auto v) -> std::vector<AlVal> {
      return al_append(xct_base_ids(v), acc);
    },
    nullptr,
    srcs
  );
  const auto ln = [&]() -> AlVal {
    if (al_truthy(cat_p)) {
      return xct_ln_sums(xct_ln(xct_arg(args, int64_t{0})), xct_ln(xct_arg(args, int64_t{1})));
    } else {
      return xct_sub_lens(
        xct_ln(xct_arg(args, int64_t{0})),
        xct_arg(args, int64_t{1}),
        xct_arg(args, int64_t{2})
      );
    }
  }();
  const auto [cs, cfx] = xct_rg_read_loop(c2, ids, int64_t{16}, nullptr, true);
  const auto ms = xct_rg_meta_sec_p(c2, ids, false);
  const auto rs = xav_list_fold(
    [=](auto acc, auto v) -> AlVal {
      return xct_rs_union(acc, xct_mem_rs(v));
    },
    al_put(al_put(AlMap{}, site, true), "cstr", true),
    srcs
  );
  const auto c3 = al_if(al_truthy(ms), [&]() { return xct_viol(c2, al_cat(where, ": secret string length passed to ", name)); }, [&]() { return c2; });
  const auto c4 = [&]() -> AlVal {
    if (al_truthy(cs) &&
      (!al_truthy(cat_p)) &&
      (al_is_null(ln) || (al_len(ln) == int64_t{0}) || al_has(ln, int64_t{1}))) {
      return xct_viol(
        c3,
        al_cat(where, ": secret string passed to ", name, " with a possible 1-byte result", " (interned by a secret-indexed rt_d_byte_strs lookup)")
      );
    } else {
      return c3;
    }
  }();
  return std::make_tuple(xct_rg_put(c4, site, nullptr, cs, nullptr, "str"), xct_with_ln(xct_with_rs(xct_ptr_av(site, "str"), rs, nullptr), ln));
}

/// Length set of a two-string concatenation: every pairwise sum, or nil when either side is unknown.
[[nodiscard]] AlVal xct_ln_sums(auto a, auto b) {
  if (al_is_null(a) || al_is_null(b)) {
    return nullptr;
  } else {
    return xav_list_fold(
      [=](auto acc, auto x) -> AlVal {
        return xct_ln_join(
          acc,
          xav_list_fold(
            [=](auto m, auto y) -> AlVal {
              return al_put(m, al_fx_add(x, y), true);
            },
            AlMap{},
            al_map_keys(b)
          )
        );
      },
      AlMap{},
      al_map_keys(a)
    );
  }
}

/// Length set of (sub s start end) for the length set ln of s and known non-negative fixnum bounds: the runtime clamps
/// both bounds to the length, so each result is max(0, min(end, n) - min(start, n)); nil when anything is unknown.
[[nodiscard]] AlVal xct_sub_lens(auto ln, auto a1, auto a2) {
  if (al_is_null(ln) ||
    (!xct_known_p(a1)) ||
    (!xct_known_p(a2)) ||
    (!((xct_ko(a1) & int64_t{7}) == int64_t{0})) ||
    (!((xct_ko(a2) & int64_t{7}) == int64_t{0}))) {
    return nullptr;
  } else {
    const auto s = al_shr(xct_ko(a1), int64_t{3});
    const auto e = al_shr(xct_ko(a2), int64_t{3});
    return xav_list_fold(
      [=](auto m, int64_t n) -> AlVal {
        const auto d = al_fx_sub(al_if((e < n), [&]() { return e; }, [&]() { return n; }), al_if((s < n), [&]() { return s; }, [&]() { return n; }));
        return al_put(m, al_if((d > int64_t{0}), [&]() { return d; }, [&]() { return int64_t{0}; }), true);
      },
      AlMap{},
      al_map_keys(ln)
    );
  }
}

/// CT summary of `i64-vec-ntt` (`rt_b_` copy, `rt_fbip_` in place): the vector pointer, mode, offset and count must be
/// public (the runtime's loop bounds, indices and twiddles depend on nothing else); every output lane depends on every
/// input lane, so the content taint joins into the whole result. Lanes outside the transformed window keep their
/// raw input bits, so the result is in fixnum range only when the input was; a secret vector length also fails.
[[nodiscard]] std::tuple<AlVal, AlVal> xct_rt_ntt(XaiCfgMap c, std::string name, std::vector<AlVal> args, std::string site, std::string where) {
  const auto a0 = xct_arg(args, int64_t{0});
  const auto c1 = xct_need_pub(
    xct_need_pub(c, a0, al_cat("object pointer passed to ", name), where),
    xct_arg(args, int64_t{1}),
    al_cat("mode passed to ", name),
    where
  );
  const auto c2 = xct_need_pub(
    xct_need_pub(c1, xct_arg(args, int64_t{2}), al_cat("offset passed to ", name), where),
    xct_arg(args, int64_t{3}),
    al_cat("polynomial count passed to ", name),
    where
  );
  const auto [s, fx] = xct_rg_read_loop(c2, xct_base_ids(a0), int64_t{16}, nullptr, true);
  const auto ms = xct_rg_meta_sec_p(c2, xct_base_ids(a0), false);
  const auto c3 = al_if(al_truthy(ms), [&]() { return xct_viol(c2, al_cat(where, ": secret vector length or metadata passed to ", name)); }, [&]() { return c2; });
  if (al_equal(name, "rt_fbip_i64_vec_ntt")) {
    return std::make_tuple(xct_rg_write_loop(c3, xct_base_ids(a0), int64_t{16}, s, fx), a0);
  } else {
    return std::make_tuple(xct_rg_put(c3, site, nullptr, s, fx, "i64vec"), xct_ptr_av(site, "i64vec"));
  }
}

/// CT summary of `i64-vec-pqmul` (`rt_b_` copy, `rt_fbip_` in place): the three vector pointers and the spec (mode,
/// term count and polynomial indices) must be public, as must the three vector lengths; the product reads every lane of
/// the addressed operand polynomials with data-independent control flow, so the content taint of the destination and
/// both operands joins into the result, whose untouched lanes keep the destination's fixnum-range status.
[[nodiscard]] std::tuple<AlVal, AlVal> xct_rt_pqmul(XaiCfgMap c, std::string name, std::vector<AlVal> args, std::string site, std::string where) {
  const auto a0 = xct_arg(args, int64_t{0});
  const auto a1 = xct_arg(args, int64_t{1});
  const auto a2 = xct_arg(args, int64_t{2});
  const auto c1 = xct_need_pub(
    xct_need_pub(c, a0, al_cat("object pointer passed to ", name), where),
    a1,
    al_cat("operand pointer passed to ", name),
    where
  );
  const auto c2 = xct_need_pub(
    xct_need_pub(c1, a2, al_cat("operand pointer passed to ", name), where),
    xct_arg(args, int64_t{3}),
    al_cat("spec passed to ", name),
    where
  );
  const auto [s, fx] = xct_rg_read_loop(c2, xct_base_ids(a0), int64_t{16}, nullptr, true);
  const auto [so, ofx] = xct_rg_read_loop(
    c2,
    al_append(xct_base_ids(a1), xct_base_ids(a2)),
    int64_t{16},
    nullptr,
    true
  );
  const auto ms = xct_rg_meta_sec_p(
    c2,
    al_append(xct_base_ids(a0), al_append(xct_base_ids(a1), xct_base_ids(a2))),
    false
  );
  const auto c3 = al_if(al_truthy(ms), [&]() { return xct_viol(c2, al_cat(where, ": secret vector length or metadata passed to ", name)); }, [&]() { return c2; });
  const auto taint = al_or(s, [&]() -> AlVal { return so; });
  if (al_equal(name, "rt_fbip_i64_vec_pqmul")) {
    return std::make_tuple(xct_rg_write_loop(c3, xct_base_ids(a0), int64_t{16}, taint, fx), a0);
  } else {
    return std::make_tuple(xct_rg_put(c3, site, nullptr, taint, fx, "i64vec"), xct_ptr_av(site, "i64vec"));
  }
}

/// CT summary of `i64-vec-ecc` (`rt_b_` copy, `rt_fbip_` in place): the state pointer and length, the program
/// string (pointer, length and content: it fixes every lane and code address) and lo / hi must be public; the field
/// VM touches lanes at program-fixed addresses only, so the state content taint carries over. Lanes are provably in
/// fixnum range afterwards only when hi carries the statically known sanitize bit (4096 -> tagged bit 32768), which
/// makes the runtime mask every lane to 52 bits ([0, 2^52)) before returning.
[[nodiscard]] std::tuple<AlVal, AlVal> xct_rt_ecc(XaiCfgMap c, std::string name, std::vector<AlVal> args, std::string site, std::string where) {
  const auto a0 = xct_arg(args, int64_t{0});
  const auto a1 = xct_arg(args, int64_t{1});
  const auto a3 = xct_arg(args, int64_t{3});
  const auto san = (xct_known_p(a3) && (!((xct_ko(a3) & int64_t{32768}) == int64_t{0})));
  const auto c1 = xct_need_pub(
    xct_need_pub(c, a0, al_cat("object pointer passed to ", name), where),
    a1,
    al_cat("program pointer passed to ", name),
    where
  );
  const auto c2 = xct_need_pub(
    xct_need_pub(c1, xct_arg(args, int64_t{2}), al_cat("range passed to ", name), where),
    a3,
    al_cat("range passed to ", name),
    where
  );
  const auto [ms, mfx] = xct_rg_read_loop(
    c2,
    al_append(xct_base_ids(a0), xct_base_ids(a1)),
    int64_t{8},
    nullptr,
    true
  );
  const auto [ps, pfx] = xct_rg_read_loop(c2, xct_base_ids(a1), int64_t{16}, nullptr, true);
  const auto [s, fx] = xct_rg_read_loop(c2, xct_base_ids(a0), int64_t{16}, nullptr, true);
  const auto c3 = al_if(al_truthy(ms), [&]() { return xct_viol(c2, al_cat(where, ": secret vector or program length passed to ", name)); }, [&]() { return c2; });
  const auto c4 = al_if(al_truthy(ps), [&]() { return xct_viol(c3, al_cat(where, ": secret program passed to ", name)); }, [&]() { return c3; });
  if (al_is_null(san) && al_equal(name, "rt_fbip_i64_vec_ecc")) {
    return std::make_tuple(xct_rg_write_loop(c4, xct_base_ids(a0), int64_t{16}, s, nullptr), a0);
  } else {
    return std::make_tuple(xct_rg_put(c4, site, nullptr, s, san, "i64vec"), xct_ptr_av(site, "i64vec"));
  }
}

/// CT summary of the Keccak builtins (`bytes-keccak-f1600`, `-absorb`, `-sponge`, the 4-way `bytes-keccak-f1600-4x`
/// and `bytes-keccak-xof4x`) and the SHA-2 builtins
/// (`bytes-sha512`, `bytes-sha384`, `sha256`): the string pointer, its length, rate, domain byte and output length must be public
/// (they fix every loop bound, block count and allocation); the compression reads every message byte with data-
/// independent control flow, so the message content taint joins into the content of the fresh result.
[[nodiscard]] std::tuple<AlVal, AlVal> xct_rt_keccak(XaiCfgMap c, std::string name, std::vector<AlVal> args, std::string site, std::string where) {
  const auto a0 = xct_arg(args, int64_t{0});
  const auto na = [&]() -> AlVal {
    if (al_equal(name, "rt_b_bytes_keccak_f1600") ||
      al_equal(name, "rt_b_bytes_sha512") ||
      al_equal(name, "rt_b_sha256") ||
      al_equal(name, "rt_b_bytes_sha384") ||
      al_equal(name, "rt_b_bytes_sha1") ||
      al_equal(name, "rt_b_bytes_hmac_sha256_init") ||
      al_equal(name, "rt_b_bytes_sha256_midstate") ||
      al_equal(name, "rt_b_bytes_keccak_f1600_4x")) {
      return int64_t{1};
    } else if (al_equal(name, "rt_b_bytes_keccak_absorb")) {
      return int64_t{3};
    } else {
      return int64_t{4};
    }
  }();
  const auto c1 = xct_need_pub(c, a0, al_cat("string pointer passed to ", name), where);
  const auto c2 = [&]() -> AlVal {
    if (na < int64_t{3}) {
      return c1;
    } else {
      return xct_need_pub(
        xct_need_pub(c1, xct_arg(args, int64_t{1}), al_cat("rate passed to ", name), where),
        xct_arg(args, int64_t{2}),
        al_cat("domain byte passed to ", name),
        where
      );
    }
  }();
  const auto c3 = [&]() -> AlVal {
    if (na < int64_t{4}) {
      return c2;
    } else {
      return xct_need_pub(
        c2,
        xct_arg(args, int64_t{3}),
        al_cat("output length passed to ", name),
        where
      );
    }
  }();
  const auto [ms, mfx] = xct_rg_read_meta(c3, xct_base_ids(a0));
  const auto [cs, cfx] = xct_rg_read_loop(c3, xct_base_ids(a0), int64_t{16}, nullptr, true);
  return std::make_tuple(xct_rg_put(
    al_if(al_truthy(ms), [&]() { return xct_viol(c3, al_cat(where, ": secret message length passed to ", name)); }, [&]() { return c3; }),
    site,
    nullptr,
    cs,
    nullptr,
    "str"
  ), xct_with_ln(xct_ptr_av(site, "str"), xct_hash_ln(name, xct_arg(args, int64_t{3}))));
}

/// CT summary of `hmac-sha256`, `bytes-hmac-sha1` and `bytes-hmac-sha256-mac`: both string pointers and lengths must
/// be public (they select the key/state path and fix the block count and padding); the hash compression is
/// data-independent, so key/midstate and message content join into the fixed-size digest (32 or 20 bytes).
[[nodiscard]] std::tuple<AlVal, AlVal> xct_rt_hmac(XaiCfgMap c, std::string name, std::vector<AlVal> args, std::string site, std::string where) {
  const auto k = xct_base_ids(xct_arg(args, int64_t{0}));
  const auto m = xct_base_ids(xct_arg(args, int64_t{1}));
  const auto c1 = xct_need_pub(
    xct_need_pub(
      c,
      xct_arg(args, int64_t{0}),
      al_cat("key pointer passed to ", name),
      where
    ),
    xct_arg(args, int64_t{1}),
    al_cat("message pointer passed to ", name),
    where
  );
  const auto [ks, kfx] = xct_rg_read_meta(c1, k);
  const auto [ms, mfx] = xct_rg_read_meta(c1, m);
  const auto [kc, kcfx] = xct_rg_read_loop(c1, k, int64_t{16}, nullptr, true);
  const auto [mc, mcfx] = xct_rg_read_loop(c1, m, int64_t{16}, nullptr, true);
  const auto c2 = al_if(al_truthy(ks), [&]() { return xct_viol(c1, al_cat(where, ": secret key length passed to ", name)); }, [&]() { return c1; });
  const auto c3 = al_if(al_truthy(ms), [&]() { return xct_viol(c2, al_cat(where, ": secret message length passed to ", name)); }, [&]() { return c2; });
  const auto dlen = (al_equal(name, "rt_b_bytes_hmac_sha1") ? int64_t{20} : int64_t{32});
  return std::make_tuple(xct_rg_put(c3, site, nullptr, al_or(kc, [&]() -> AlVal { return mc; }), nullptr, "str"), xct_with_ln(xct_ptr_av(site, "str"), al_put(AlMap{}, dlen, true)));
}

/// CT summary of `bytes-sha256-from-midstate`: all three string pointers/lengths, prefix-bytes, and out-len must be
/// public (they fix block counts, padding, and allocation); compression is data-independent, so content taints of
/// st32, hdr, and msg join into the fresh out-len-byte digest string. Each string's region list is read independently
/// so an unknown (nil) region on one operand never collapses into another operand's known public region.
[[nodiscard]] std::tuple<AlVal, AlVal> xct_rt_sha256_mid(XaiCfgMap c, std::string name, std::vector<AlVal> args, std::string site, std::string where) {
  const auto a0 = xct_arg(args, int64_t{0});
  const auto a1 = xct_arg(args, int64_t{1});
  const auto a2 = xct_arg(args, int64_t{2});
  const auto a3 = xct_arg(args, int64_t{3});
  const auto a4 = xct_arg(args, int64_t{4});
  const auto c1 = xct_need_pub(
    xct_need_pub(
      xct_need_pub(c, a0, al_cat("midstate pointer passed to ", name), where),
      a1,
      al_cat("header pointer passed to ", name),
      where
    ),
    a2,
    al_cat("message pointer passed to ", name),
    where
  );
  const auto c2 = xct_need_pub(
    xct_need_pub(c1, a3, al_cat("prefix length passed to ", name), where),
    a4,
    al_cat("output length passed to ", name),
    where
  );
  const auto i0 = xct_base_ids(a0);
  const auto i1 = xct_base_ids(a1);
  const auto i2 = xct_base_ids(a2);
  const auto ln = [&]() -> AlVal {
    if (xct_known_p(a4) &&
      ((xct_ko(a4) & int64_t{7}) == int64_t{0}) &&
      (al_shr(xct_ko(a4), int64_t{3}) >= int64_t{1}) &&
      (al_shr(xct_ko(a4), int64_t{3}) <= int64_t{32})) {
      return al_put(AlMap{}, al_shr(xct_ko(a4), int64_t{3}), true);
    } else {
      return nullptr;
    }
  }();
  const auto [ms0, mfx0] = xct_rg_read_meta(c2, i0);
  const auto [ms1, mfx1] = xct_rg_read_meta(c2, i1);
  const auto [ms2, mfx2] = xct_rg_read_meta(c2, i2);
  const auto [cs0, cfx0] = xct_rg_read_loop(c2, i0, int64_t{16}, nullptr, true);
  const auto [cs1, cfx1] = xct_rg_read_loop(c2, i1, int64_t{16}, nullptr, true);
  const auto [cs2, cfx2] = xct_rg_read_loop(c2, i2, int64_t{16}, nullptr, true);
  const auto ms = al_or(ms0, [&]() -> AlVal { return al_or(ms1, [&]() -> AlVal { return ms2; }); });
  const auto cs = al_or(cs0, [&]() -> AlVal { return al_or(cs1, [&]() -> AlVal { return cs2; }); });
  return std::make_tuple(xct_rg_put(
    al_if(al_truthy(ms), [&]() { return xct_viol(c2, al_cat(where, ": secret string length passed to ", name)); }, [&]() { return c2; }),
    site,
    nullptr,
    cs,
    nullptr,
    "str"
  ), xct_with_ln(xct_ptr_av(site, "str"), ln));
}

/// CT summary of `bytes-blake2b` and `bytes-blake2b-param`: all string pointers/lengths and `out-len` must be public
/// (they fix the block count, padding and allocation); the 12-round compression is data-independent, so content taints
/// of data, key (and salt/personal for `-param`) join into the fresh digest string.
[[nodiscard]] std::tuple<AlVal, AlVal> xct_rt_blake2b(XaiCfgMap c, std::string name, std::vector<AlVal> args, std::string site, std::string where) {
  const auto a0 = xct_arg(args, int64_t{0});
  const auto a1 = xct_arg(args, int64_t{1});
  const auto a2 = xct_arg(args, int64_t{2});
  const auto p5 = al_equal(name, "rt_b_bytes_blake2b_param");
  const auto a3 = al_if(al_truthy(p5), [&]() { return xct_arg(args, int64_t{3}); }, [&]() { return nullptr; });
  const auto a4 = al_if(al_truthy(p5), [&]() { return xct_arg(args, int64_t{4}); }, [&]() { return nullptr; });
  const auto c1 = xct_need_pub(
    xct_need_pub(
      xct_need_pub(c, a0, al_cat("data pointer passed to ", name), where),
      a1,
      al_cat("output length passed to ", name),
      where
    ),
    a2,
    al_cat("key pointer passed to ", name),
    where
  );
  const auto c2 = [&]() -> AlVal {
    if (!al_truthy(p5)) {
      return c1;
    } else {
      return xct_need_pub(
        xct_need_pub(c1, a3, al_cat("salt pointer passed to ", name), where),
        a4,
        al_cat("personal pointer passed to ", name),
        where
      );
    }
  }();
  const auto ids0 = xct_base_ids(a0);
  const auto ids2 = xct_base_ids(a2);
  const auto ids = al_if(al_truthy(p5), [&]() { return al_append(ids0, al_append(ids2, al_append(xct_base_ids(a3), xct_base_ids(a4)))); }, [&]() { return al_append(ids0, ids2); });
  const auto ln = [&]() -> AlVal {
    if (xct_known_p(a1) &&
      ((xct_ko(a1) & int64_t{7}) == int64_t{0}) &&
      (al_shr(xct_ko(a1), int64_t{3}) >= int64_t{1}) &&
      (al_shr(xct_ko(a1), int64_t{3}) <= int64_t{64})) {
      return al_put(AlMap{}, al_shr(xct_ko(a1), int64_t{3}), true);
    } else {
      return nullptr;
    }
  }();
  const auto [ms, mfx] = xct_rg_read_meta(c2, ids);
  const auto [cs, cfx] = xct_rg_read_loop(c2, ids, int64_t{16}, nullptr, true);
  return std::make_tuple(xct_rg_put(
    al_if(al_truthy(ms), [&]() { return xct_viol(c2, al_cat(where, ": secret string length passed to ", name)); }, [&]() { return c2; }),
    site,
    nullptr,
    cs,
    nullptr,
    "str"
  ), xct_with_ln(xct_ptr_av(site, "str"), ln));
}

/// CT summary of the AEAD and AES-ECB builtins (`bytes-aes128-ecb-block`, `bytes-aes{128,256}-gcm-{seal,open}{,-iv}`,
/// `bytes-chacha20-poly1305-{seal,open}`): all input string pointers and lengths must be public (they determine key/IV
/// length checks, GHASH/CTR/Poly1305 block counts and allocation sizes); all byte processing is constant-time, so input
/// content taints join into the fresh result string. `open` returns `str | nil` (declassified auth verdict, unknown tag
/// bits so callers may branch on `(null pt)` while the plaintext bytes remain secret-tainted).
[[nodiscard]] std::tuple<AlVal, AlVal> xct_rt_aead(XaiCfgMap c, std::string kind, std::string name, std::vector<AlVal> args, std::string site, std::string where) {
  const auto ecb = al_equal(kind, "aead-ecb");
  const auto cbc = al_equal(kind, "aead-cbcmac");
  const auto ctr = al_equal(kind, "aead-ctr");
  const auto opn = al_equal(kind, "aead-open");
  const auto a0 = xct_arg(args, int64_t{0});
  const auto a1 = xct_arg(args, int64_t{1});
  const auto a2 = al_if(al_truthy(ecb), [&]() { return nullptr; }, [&]() { return xct_arg(args, int64_t{2}); });
  const auto a3 = al_if((al_truthy(ecb) || al_truthy(cbc) || al_truthy(ctr)), [&]() { return nullptr; }, [&]() { return xct_arg(args, int64_t{3}); });
  const auto c1 = xct_need_pub(
    xct_need_pub(c, a0, al_cat("key pointer passed to ", name), where),
    a1,
    al_cat((al_truthy(ecb) ? "block" : "nonce/iv"), " pointer passed to ", name),
    where
  );
  const auto c2 = [&]() -> AlVal {
    if (al_truthy(ecb)) {
      return c1;
    } else if (al_truthy(cbc) || al_truthy(ctr)) {
      return xct_need_pub(c1, a2, al_cat("data pointer passed to ", name), where);
    } else {
      return xct_need_pub(
        xct_need_pub(c1, a2, al_cat("aad pointer passed to ", name), where),
        a3,
        al_cat((al_truthy(opn) ? "ciphertext" : "plaintext"), " pointer passed to ", name),
        where
      );
    }
  }();
  const auto ids0 = al_append(xct_base_ids(a0), xct_base_ids(a1));
  const auto ids = [&]() -> AlVal {
    if (al_truthy(ecb)) {
      return ids0;
    } else if (al_truthy(cbc) || al_truthy(ctr)) {
      return al_append(ids0, xct_base_ids(a2));
    } else {
      return al_append(ids0, al_append(xct_base_ids(a2), xct_base_ids(a3)));
    }
  }();
  const auto ln = [&]() -> AlVal {
    if (al_truthy(ecb) || al_truthy(cbc)) {
      return al_put(AlMap{}, int64_t{16}, true);
    } else if (al_truthy(ctr)) {
      return xct_ln(a2);
    } else if ((!al_truthy(opn)) && (!al_is_null(xct_ln(a3)))) {
      return xav_list_fold(
        [=](auto m, int64_t n) -> AlVal {
          return al_put(m, al_fx_add(n, int64_t{16}), true);
        },
        AlMap{},
        al_map_keys(xct_ln(a3))
      );
    } else {
      return nullptr;
    }
  }();
  const auto [ms, mfx] = xct_rg_read_meta(c2, ids);
  const auto [cs, cfx] = xct_rg_read_loop(c2, ids, int64_t{16}, nullptr, true);
  const auto c3 = xct_rg_put(
    al_if(al_truthy(ms), [&]() { return xct_viol(c2, al_cat(where, ": secret string length passed to ", name)); }, [&]() { return c2; }),
    site,
    nullptr,
    cs,
    nullptr,
    "str"
  );
  const auto ret = [&]() -> AlVal {
    if (al_truthy(opn)) {
      return xct_with_po(
        xct_mk(
          nullptr,
          int64_t{0},
          int64_t{0},
          nullptr,
          nullptr,
          al_put(AlMap{}, site, true),
          nullptr
        ),
        int64_t{2}
      );
    } else {
      return xct_with_ln(xct_ptr_av(site, "str"), ln);
    }
  }();
  return std::make_tuple(c3, ret);
}

/// True when v is statically known to be the exact tagged `nil` sentinel (word 7, non-pointer).
[[nodiscard]] bool xct_exact_nil_p(auto v) {
  return (xct_known_p(v) && (xct_ko(v) == int64_t{7}) && al_is_null(xct_rs(v)));
}

/// CT summary of `i32-vec-argon2-fill-block`: vector pointers, offsets, and xor flag must be public; joins input
/// content taints (skipping exact `nil` zero-block sentinels) and returns an `i64vec`-kinded result with public length.
[[nodiscard]] std::tuple<AlVal, AlVal> xct_rt_argon2_fill(XaiCfgMap c, std::string name, std::vector<AlVal> args, std::string site, std::string where) {
  const auto a0 = xct_arg(args, int64_t{0});
  const auto a1 = xct_arg(args, int64_t{1});
  const auto a2 = xct_arg(args, int64_t{2});
  const auto a3 = xct_arg(args, int64_t{3});
  const auto a4 = xct_arg(args, int64_t{4});
  const auto a5 = xct_arg(args, int64_t{5});
  const auto a6 = al_if((al_len(args) < int64_t{7}), [&]() { return xct_top(); }, [&]() { return xct_arg(args, int64_t{6}); });
  const auto c1 = xct_need_pub(
    xct_need_pub(
      xct_need_pub(c, a0, al_cat("dst pointer passed to ", name), where),
      a1,
      al_cat("dst offset passed to ", name),
      where
    ),
    a2,
    al_cat("prev pointer passed to ", name),
    where
  );
  const auto c2 = xct_need_pub(
    xct_need_pub(
      xct_need_pub(
        xct_need_pub(c1, a3, al_cat("prev offset passed to ", name), where),
        a4,
        al_cat("ref pointer passed to ", name),
        where
      ),
      a5,
      al_cat("ref offset passed to ", name),
      where
    ),
    a6,
    al_cat("xor flag passed to ", name),
    where
  );
  const auto dids = xct_base_ids(a0);
  const auto pids = al_if(xct_exact_nil_p(a2), [&]() { return nullptr; }, [&]() { return xct_base_ids(a2); });
  const auto rids = al_if(xct_exact_nil_p(a4), [&]() { return nullptr; }, [&]() { return xct_base_ids(a4); });
  const auto ids = al_append(dids, al_append(pids, rids));
  const auto fb = xav_str_starts_with_p(name, "rt_fbip_");
  const auto [s, fx] = xct_rg_read_loop(c2, ids, int64_t{16}, nullptr, true);
  const auto ms = xct_rg_meta_sec_p(c2, ids, false);
  const auto c3 = al_if(al_truthy(ms), [&]() { return xct_viol(c2, al_cat(where, ": secret length or metadata passed to ", name)); }, [&]() { return c2; });
  const auto c4 = al_if(al_truthy(fb), [&]() { return xct_rg_write_loop(c3, dids, int64_t{16}, s, nullptr); }, [&]() { return c3; });
  const auto c5 = xct_rg_put(c4, site, nullptr, s, nullptr, "i64vec");
  const auto rs = al_if(al_truthy(fb), [&]() { return xct_rs_union(al_put(AlMap{}, site, true), xct_mem_rs(a0)); }, [&]() { return al_put(AlMap{}, site, true); });
  return std::make_tuple(c5, xct_with_rs(xct_ptr_av(site, "i64vec"), rs, nullptr));
}

/// CT summary of `secret-slot-aead-{seal,open}-into` (`rt_b_` copy, `rt_fbip_` in place): dst/src/nonce/aad pointers,
/// alg, handle, lengths and src-len must all be public; secret SecretSlot key + src/aad/nonce content taint dst bytes
/// (with `open-into` returning a declassified `u8-vec | nil` verdict while keeping plaintext bytes secret-tainted).
[[nodiscard]] std::tuple<AlVal, AlVal> xct_rt_sslot_aead_into(XaiCfgMap c, bool opn, std::string name, std::vector<AlVal> args, std::string site, std::string where) {
  const auto a0 = xct_arg(args, int64_t{0});
  const auto a1 = xct_arg(args, int64_t{1});
  const auto a2 = xct_arg(args, int64_t{2});
  const auto a3 = xct_arg(args, int64_t{3});
  const auto a4 = xct_arg(args, int64_t{4});
  const auto a5 = xct_arg(args, int64_t{5});
  const auto a6 = al_if((al_len(args) < int64_t{7}), [&]() { return xct_top(); }, [&]() { return xct_arg(args, int64_t{6}); });
  const auto c1 = xct_need_pub(
    xct_need_pub(
      xct_need_pub(c, a0, al_cat("dst pointer passed to ", name), where),
      a1,
      al_cat("alg passed to ", name),
      where
    ),
    a2,
    al_cat("secret-slot handle passed to ", name),
    where
  );
  const auto c2 = xct_need_pub(
    xct_need_pub(
      xct_need_pub(
        xct_need_pub(c1, a3, al_cat("nonce pointer passed to ", name), where),
        a4,
        al_cat("aad pointer passed to ", name),
        where
      ),
      a5,
      al_cat("src pointer passed to ", name),
      where
    ),
    a6,
    al_cat("src-len passed to ", name),
    where
  );
  const auto dids = xct_base_ids(a0);
  const auto ids = al_append(dids, al_append(xct_base_ids(a3), al_append(xct_base_ids(a4), xct_base_ids(a5))));
  const auto fb = xav_str_starts_with_p(name, "rt_fbip_");
  const auto ms = xct_rg_meta_sec_p(c2, ids, false);
  const auto c3 = al_if(al_truthy(ms), [&]() { return xct_viol(c2, al_cat(where, ": secret length or metadata passed to ", name)); }, [&]() { return c2; });
  const auto c4 = al_if(al_truthy(fb), [&]() { return xct_rg_write_loop(c3, dids, int64_t{16}, true, nullptr); }, [&]() { return c3; });
  const auto c5 = xct_rg_put(c4, site, nullptr, true, nullptr, "obj");
  const auto rs = al_if(al_truthy(fb), [&]() { return xct_rs_union(al_put(AlMap{}, site, true), xct_mem_rs(a0)); }, [&]() { return al_put(AlMap{}, site, true); });
  const auto ret = [&]() -> AlVal {
    if (opn) {
      return xct_with_po(
        xct_mk(nullptr, int64_t{0}, int64_t{0}, nullptr, nullptr, rs, nullptr),
        int64_t{5}
      );
    } else {
      return xct_with_rs(xct_ptr_av(site, "obj"), rs, nullptr);
    }
  }();
  return std::make_tuple(c5, ret);
}

/// CT summary of `secret-slot-quic-1rtt-{seal,open}-into` (`rt_b_` copy, `rt_fbip_` in place): all buffer pointers,
/// suite, handle, packet numbers, offsets, lengths, and container metadata must be public; SecretSlot key + input bytes
/// taint output bytes (`open-into` returns a declassified `u8-vec | nil` verdict while keeping plaintext secret-tainted).
[[nodiscard]] std::tuple<AlVal, AlVal> xct_rt_sslot_quic(XaiCfgMap c, bool opn, std::string name, std::vector<AlVal> args, std::string site, std::string where) {
  const auto a0 = xct_arg(args, int64_t{0});
  const auto a1 = xct_arg(args, int64_t{1});
  const auto a2 = xct_arg(args, int64_t{2});
  const auto a3 = xct_arg(args, int64_t{3});
  const auto a4 = xct_arg(args, int64_t{4});
  const auto a5 = xct_arg(args, int64_t{5});
  const auto a6 = al_if((al_len(args) < int64_t{7}), [&]() { return xct_top(); }, [&]() { return xct_arg(args, int64_t{6}); });
  const auto a7 = [&]() -> AlVal {
    if (opn) {
      return xct_pub();
    } else if (al_len(args) < int64_t{8}) {
      return xct_top();
    } else {
      return xct_arg(args, int64_t{7});
    }
  }();
  const auto c1 = xct_need_pub(
    xct_need_pub(
      xct_need_pub(c, a0, al_cat("dst pointer passed to ", name), where),
      a1,
      al_cat("suite passed to ", name),
      where
    ),
    a2,
    al_cat("secret-slot handle passed to ", name),
    where
  );
  const auto c2 = [&]() -> AlVal {
    if (opn) {
      return xct_need_pub(
        xct_need_pub(
          xct_need_pub(
            xct_need_pub(c1, a3, al_cat("largest-pn passed to ", name), where),
            a4,
            al_cat("pn-off passed to ", name),
            where
          ),
          a5,
          al_cat("pkt pointer passed to ", name),
          where
        ),
        a6,
        al_cat("pkt-len passed to ", name),
        where
      );
    } else {
      return xct_need_pub(
        xct_need_pub(
          xct_need_pub(
            xct_need_pub(
              xct_need_pub(c1, a3, al_cat("pn passed to ", name), where),
              a4,
              al_cat("pn-off passed to ", name),
              where
            ),
            a5,
            al_cat("pn-len passed to ", name),
            where
          ),
          a6,
          al_cat("pt pointer passed to ", name),
          where
        ),
        a7,
        al_cat("pt-len passed to ", name),
        where
      );
    }
  }();
  const auto dids = xct_base_ids(a0);
  const auto sids = xct_base_ids(al_if(opn, [&]() { return a5; }, [&]() { return a6; }));
  const auto ids = al_append(dids, sids);
  const auto fb = xav_str_starts_with_p(name, "rt_fbip_");
  const auto ms = xct_rg_meta_sec_p(c2, ids, false);
  const auto c3 = al_if(al_truthy(ms), [&]() { return xct_viol(c2, al_cat(where, ": secret length or metadata passed to ", name)); }, [&]() { return c2; });
  const auto c4 = al_if(al_truthy(fb), [&]() { return xct_rg_write_loop(c3, dids, int64_t{16}, true, nullptr); }, [&]() { return c3; });
  const auto c5 = xct_rg_put(c4, site, nullptr, true, nullptr, "i64vec");
  const auto rs = al_if(al_truthy(fb), [&]() { return xct_rs_union(al_put(AlMap{}, site, true), xct_mem_rs(a0)); }, [&]() { return al_put(AlMap{}, site, true); });
  const auto ret = [&]() -> AlVal {
    if (opn) {
      return xct_with_po(
        xct_mk(nullptr, int64_t{0}, int64_t{0}, nullptr, nullptr, rs, nullptr),
        int64_t{5}
      );
    } else {
      return xct_with_rs(xct_ptr_av(site, "i64vec"), rs, nullptr);
    }
  }();
  return std::make_tuple(c5, ret);
}

/// CT summary of `secret-slot-tls13-{seal,open}`: suite, handle, seq, ict (for seal), and body/rec pointer & length
/// must be public; SecretSlot traffic key taints output bytes (`open` returns a declassified `str | nil` verdict).
[[nodiscard]] std::tuple<AlVal, AlVal> xct_rt_sslot_tls13(XaiCfgMap c, bool opn, std::string name, std::vector<AlVal> args, std::string site, std::string where) {
  const auto a0 = xct_arg(args, int64_t{0});
  const auto a1 = xct_arg(args, int64_t{1});
  const auto a2 = xct_arg(args, int64_t{2});
  const auto a3 = xct_arg(args, int64_t{3});
  const auto str_a = al_if(opn, [&]() { return a3; }, [&]() { return xct_arg(args, int64_t{4}); });
  const auto c1 = xct_need_pub(
    xct_need_pub(
      xct_need_pub(c, a0, al_cat("suite passed to ", name), where),
      a1,
      al_cat("secret-slot handle passed to ", name),
      where
    ),
    a2,
    al_cat("seq passed to ", name),
    where
  );
  const auto c2 = [&]() -> AlVal {
    if (opn) {
      return xct_need_pub(c1, a3, al_cat("record pointer passed to ", name), where);
    } else {
      return xct_need_pub(
        xct_need_pub(c1, a3, al_cat("content-type passed to ", name), where),
        str_a,
        al_cat("body pointer passed to ", name),
        where
      );
    }
  }();
  const auto sids = xct_base_ids(str_a);
  const auto [ms, _mfx] = xct_rg_read_meta(c2, sids);
  const auto c3 = al_if(al_truthy(ms), [&]() { return xct_viol(c2, al_cat(where, ": secret length passed to ", name)); }, [&]() { return c2; });
  const auto bsite = al_cat(site, "_b");
  const auto c4 = [&]() -> AlVal {
    if (opn) {
      const auto cb = xct_rg_put(c3, bsite, true, true, nullptr, "str");
      const auto cp = xct_rg_put(cb, site, nullptr, true, nullptr, "obj");
      const auto fm = al_put(al_put(AlMap{}, int64_t{8}, xct_mk(true, int64_t{0}, int64_t{0}, nullptr, true, nullptr, nullptr)), int64_t{16}, xct_with_rs(xct_ptr_av(bsite, "str"), al_put(AlMap{}, bsite, true), nullptr));
      return xct_fld_init(cp, site, fm);
    } else {
      return xct_rg_put(c3, site, nullptr, true, nullptr, "str");
    }
  }();
  const auto rs = al_put(AlMap{}, site, true);
  const auto ret = [&]() -> AlVal {
    if (opn) {
      return xct_with_po(
        xct_mk(nullptr, int64_t{0}, int64_t{0}, nullptr, nullptr, rs, nullptr),
        int64_t{1}
      );
    } else {
      return xct_with_rs(xct_ptr_av(site, "str"), rs, nullptr);
    }
  }();
  return std::make_tuple(c4, ret);
}

/// CT summary of `bytes-modexp-ct`: all three string pointers (`base`, `exp`, `mod`) and their lengths must be public
/// (lengths fix the limb count, fixed-window iterations, and allocation); Montgomery exponentiation with constant-time
/// linear table gather is data-independent, so content taints of base, exp, and mod join into the fresh len(mod)-byte result.
[[nodiscard]] std::tuple<AlVal, AlVal> xct_rt_modexp(XaiCfgMap c, std::string name, std::vector<AlVal> args, std::string site, std::string where) {
  const auto a0 = xct_arg(args, int64_t{0});
  const auto a1 = xct_arg(args, int64_t{1});
  const auto a2 = xct_arg(args, int64_t{2});
  const auto c1 = xct_need_pub(
    xct_need_pub(
      xct_need_pub(c, a0, al_cat("base pointer passed to ", name), where),
      a1,
      al_cat("exponent pointer passed to ", name),
      where
    ),
    a2,
    al_cat("modulus pointer passed to ", name),
    where
  );
  const auto ids = al_append(xct_base_ids(a0), al_append(xct_base_ids(a1), xct_base_ids(a2)));
  const auto [ms, mfx] = xct_rg_read_meta(c1, ids);
  const auto [cs, cfx] = xct_rg_read_loop(c1, ids, int64_t{16}, nullptr, true);
  return std::make_tuple(xct_rg_put(
    al_if(al_truthy(ms), [&]() { return xct_viol(c1, al_cat(where, ": secret string length passed to ", name)); }, [&]() { return c1; }),
    site,
    nullptr,
    cs,
    nullptr,
    "str"
  ), xct_with_ln(xct_ptr_av(site, "str"), xct_ln(a2)));
}

/// Length set of a SHA-1, SHA-2 or sponge digest: 64, 48, 32 or 20 bytes, or the sponge's known positive output length (else nil).
[[nodiscard]] AlVal xct_hash_ln(std::string name, auto a3) {
  if (al_equal(name, "rt_b_bytes_sha1")) {
    return al_put(AlMap{}, int64_t{20}, true);
  } else if (al_equal(name, "rt_b_bytes_hmac_sha256_init")) {
    return al_put(AlMap{}, int64_t{64}, true);
  } else if (al_equal(name, "rt_b_sha256") || al_equal(name, "rt_b_bytes_sha256_midstate")) {
    return al_put(AlMap{}, int64_t{32}, true);
  } else if (al_equal(name, "rt_b_bytes_sha512")) {
    return al_put(AlMap{}, int64_t{64}, true);
  } else if (al_equal(name, "rt_b_bytes_sha384")) {
    return al_put(AlMap{}, int64_t{48}, true);
  } else if (al_equal(name, "rt_b_bytes_keccak_sponge") &&
    xct_known_p(a3) &&
    ((xct_ko(a3) & int64_t{7}) == int64_t{0}) &&
    (xct_ko(a3) > int64_t{0})) {
    return al_put(AlMap{}, al_shr(xct_ko(a3), int64_t{3}), true);
  } else {
    return nullptr;
  }
}

/// Apply a runtime helper call: (values c result handled-p); result nil means the helper never returns.
/// Helpers without a summary fail closed when any input (or anything it points to) is secret.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xct_rt_apply(XaiCfgMap c, std::string name, std::vector<AlVal> args, std::string site, std::string where) {
  const auto kind = xct_rt_kind(name);
  if (al_is_null(kind)) {
    return std::make_tuple(c, xct_top(), nullptr);
  } else if (al_equal(kind, "abort")) {
    return std::make_tuple(c, nullptr, true);
  } else if (al_equal(kind, "len") || al_equal(kind, "at") || al_equal(kind, "bytes")) {
    const auto [c2, r] = xct_rt_read(c, kind, name, args, where);
    return std::make_tuple(c2, r, true);
  } else if (al_equal(kind, "meta0")) {
    return std::make_tuple(xct_need_pub(c, xct_arg(args, int64_t{0}), al_cat("pointer passed to ", name), where), xct_mk(nullptr, int64_t{65534}, int64_t{0}, true, true, nullptr, nullptr), true);
  } else if (al_equal(kind, "mulhi")) {
    return std::make_tuple(xct_need_fixnum(
      xct_need_fixnum(c, xct_arg(args, int64_t{0}), name, where),
      xct_arg(args, int64_t{1}),
      name,
      where
    ), xct_fixnum_av(
      al_or(
        xct_s(xct_arg(args, int64_t{0})),
        [&]() -> AlVal {
          return xct_s(xct_arg(args, int64_t{1}));
        }
      )
    ), true);
  } else if (al_equal(kind, "unbox")) {
    return xct_rt_unbox(c, xct_arg(args, int64_t{0}), name, where);
  } else if (al_equal(kind, "box")) {
    return xct_rt_box(c, xct_arg(args, int64_t{0}), name, where);
  } else if (al_equal(kind, "hw-probe")) {
    if (!(al_truthy(al_get(c, "rt-mode")))) {
      return std::make_tuple(xct_viol(
        c,
        al_cat(where, ": privileged HW probe ", name, " forbidden outside --ct-rt (fail closed)")
      ), xct_top(), nullptr);
    } else {
      return std::make_tuple(xct_need_pub(c, xct_arg(args, int64_t{0}), al_cat("argument passed to ", name), where), xct_pub(), true);
    }
  } else if (al_equal(kind, "zc-gcm-hw") || al_equal(kind, "zc-cc-hw")) {
    if (!(al_truthy(al_get(c, "rt-mode")))) {
      return std::make_tuple(xct_viol(
        c,
        al_cat(where, ": privileged HW crypto leaf ", name, " forbidden outside --ct-rt (fail closed)")
      ), xct_sec(), nullptr);
    } else {
      const auto [c2, r] = xct_rt_zc_aead_hw(c, al_equal(kind, "zc-gcm-hw"), name, args, where);
      return std::make_tuple(c2, r, true);
    }
  } else if (al_equal(kind, "zc-shani")) {
    if (!(al_truthy(al_get(c, "rt-mode")))) {
      return std::make_tuple(xct_viol(
        c,
        al_cat(where, ": privileged HW crypto leaf ", name, " forbidden outside --ct-rt (fail closed)")
      ), xct_sec(), nullptr);
    } else {
      const auto [c2, r] = xct_rt_zc_shani(c, name, args, where);
      return std::make_tuple(c2, r, true);
    }
  } else if (al_equal(kind, "zc-ffi-hash") || al_equal(kind, "zc-ffi-aead")) {
    const auto [c2, r] = xct_rt_zc_ffi(c, name, args, where);
    return std::make_tuple(c2, r, true);
  } else {
    const auto [c2, r] = xct_rt_write(c, kind, name, args, site, where);
    return std::make_tuple(c2, r, true);
  }
}

/// Parse "fn:i,j,..." into (values ok-p fn-name index-list kind-overrides err). Each index may carry a kind
/// suffix declaring the parameter's type precondition: s = string with secret bytes, v = i64-vec with secret
/// elements, n = i64-vec with secret fixnum-range elements, x = secret fixnum, or a struct field list ("[...]" boxed,
/// "r[...]" raw i64, see xct-parse-struct); without a suffix the kind comes from the AIR-L parameter facts (unknown =
/// secret value and content, fail closed).
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal> xct_parse_spec(std::string spec) {
  const auto k = xct_last_colon(spec, al_fx_sub(al_len(spec), int64_t{1}));
  if (k < int64_t{1}) {
    return std::make_tuple(nullptr, nullptr, nullptr, nullptr, al_cat("invalid --ct-check spec (expected <fn>:<i,j,...>): ", spec));
  } else {
    const auto r = xct_parse_idx_list(
      al_sub(spec, al_fx_add(k, int64_t{1}), al_len(spec)),
      int64_t{0},
      int64_t{0},
      false,
      {},
      {}
    );
    if (al_eq(r, al_sym("bad"))) {
      return std::make_tuple(nullptr, nullptr, nullptr, nullptr, al_cat("invalid secret parameter index list in --ct-check spec: ", spec));
    } else {
      return std::make_tuple(true, al_sub(spec, int64_t{0}, k), al_head(r), al_tail(r), nullptr);
    }
  }
}

/// Index of the last ':' in s at or before i, or -1.
[[nodiscard]] int64_t xct_last_colon(std::string s, int64_t i) {
  if (i < int64_t{0}) {
    return int64_t{-1};
  } else if (al_at(s, i) == int64_t{58}) {
    return i;
  } else {
    return xct_last_colon(s, al_fx_sub(i, int64_t{1}));
  }
}

/// Kind named by a spec suffix byte, or nil (`p` = borrowed secret raw buffer, `P` = borrowed public raw buffer).
[[nodiscard]] AlVal xct_suffix_kind(int64_t b) {
  if (b == int64_t{115}) {
    return "str";
  } else if (b == int64_t{118}) {
    return "i64vec";
  } else if (b == int64_t{110}) {
    return "i64fix";
  } else if (b == int64_t{120}) {
    return "fix";
  } else if (b == int64_t{112}) {
    return "rawbuf-s";
  } else if (b == int64_t{80}) {
    return "rawbuf-p";
  } else {
    return nullptr;
  }
}

/// Parse a comma-separated list of decimal indices with optional kind suffixes (empty allowed); returns
/// (indices . overrides) or 'bad.
[[nodiscard]] AlVal xct_parse_idx_list(std::string s, int64_t i, int64_t acc, bool have, std::vector<AlVal> out, XctAmap ovr) {
  if (i >= al_len(s)) {
    if (have) {
      return al_cons(al_reverse(al_cons(acc, out)), ovr);
    } else if (al_list_empty(out)) {
      return al_cons(nullptr, ovr);
    } else {
      return al_sym("bad");
    }
  } else if (al_at(s, i) == int64_t{44}) {
    if (have) {
      return xct_parse_idx_list(
        s,
        al_fx_add(i, int64_t{1}),
        int64_t{0},
        false,
        al_cons(acc, out),
        ovr
      );
    } else {
      return al_sym("bad");
    }
  } else if ((al_at(s, i) >= int64_t{48}) && (al_at(s, i) <= int64_t{57}) && (acc < int64_t{100000})) {
    return xct_parse_idx_list(
      s,
      al_fx_add(i, int64_t{1}),
      al_fx_add(al_fx_mul(acc, int64_t{10}), al_fx_sub(al_at(s, i), int64_t{48})),
      true,
      out,
      ovr
    );
  } else if (have &&
    (!(al_is_null(xct_suffix_kind(al_at(s, i))))) &&
    ((al_fx_add(i, int64_t{1}) == al_len(s)) ||
      (al_at(s, al_fx_add(i, int64_t{1})) == int64_t{44}))) {
    return xct_parse_idx_list(
      s,
      al_fx_add(i, int64_t{1}),
      acc,
      have,
      out,
      al_put(ovr, acc, xct_suffix_kind(al_at(s, i)))
    );
  } else if (have && xct_struct_open_p(s, i)) {
    const auto r = xct_parse_struct(s, i);
    if (al_is_pair(r) && ((al_tail(r) == al_len(s)) || (al_at(s, al_tail(r)) == int64_t{44}))) {
      return xct_parse_idx_list(s, al_tail(r), acc, have, out, al_put(ovr, acc, al_head(r)));
    } else {
      return al_sym("bad");
    }
  } else {
    return al_sym("bad");
  }
}

/// True when a struct field list opens at i: "[" (boxed struct), "r[" (raw Alien struct), or "c[" (raw C-ABI struct).
[[nodiscard]] bool xct_struct_open_p(std::string s, int64_t i) {
  return ((i < al_len(s)) &&
    ((al_at(s, i) == int64_t{91}) ||
      (((al_at(s, i) == int64_t{114}) || (al_at(s, i) == int64_t{99})) &&
        (al_fx_add(i, int64_t{1}) < al_len(s)) &&
        (al_at(s, al_fx_add(i, int64_t{1})) == int64_t{91}))));
}

/// Parse a struct parameter spec at i into ((list mode fields) . next-index) or 'bad, with mode nil (boxed Alien),
/// t (raw Alien `r[...]`), or `'c` (raw C-ABI `c[...]`).
[[nodiscard]] AlVal xct_parse_struct(std::string s, int64_t i) {
  const auto mode = [&]() -> AlVal {
    if (al_at(s, i) == int64_t{99}) {
      return al_sym("c");
    } else if (al_at(s, i) == int64_t{114}) {
      return true;
    } else {
      return nullptr;
    }
  }();
  return xct_parse_fields(
    s,
    al_if(al_is_null(mode), [&]() { return al_fx_add(i, int64_t{1}); }, [&]() { return al_fx_add(i, int64_t{2}); }),
    mode,
    {}
  );
}

/// Index just past the decimal digit run of s starting at i.
[[nodiscard]] int64_t xct_digits_end(std::string s, int64_t i) {
  if ((i < al_len(s)) && (al_at(s, i) >= int64_t{48}) && (al_at(s, i) <= int64_t{57})) {
    return xct_digits_end(s, al_fx_add(i, int64_t{1}));
  } else {
    return i;
  }
}

/// Decimal value of the digits s[i..e).
[[nodiscard]] int64_t xct_digits_val(std::string s, int64_t i, int64_t e, int64_t acc) {
  if (i >= e) {
    return acc;
  } else {
    return xct_digits_val(
      s,
      al_fx_add(i, int64_t{1}),
      e,
      al_fx_add(al_fx_mul(acc, int64_t{10}), al_fx_sub(al_at(s, i), int64_t{48}))
    );
  }
}

/// Field-list loop of xct-parse-struct (fields accumulated in reverse).
[[nodiscard]] AlVal xct_parse_fields(std::string s, int64_t i, auto mode, std::vector<AlVal> acc) {
  const auto c_p = al_eq(mode, al_sym("c"));
  const auto raw_p = al_eq(mode, true);
  if (i >= al_len(s)) {
    return al_sym("bad");
  } else if (al_at(s, i) == int64_t{93}) {
    return al_cons(al_list(mode, al_reverse(acc)), al_fx_add(i, int64_t{1}));
  } else if (al_at(s, i) == int64_t{46}) {
    return xct_parse_fields(s, al_fx_add(i, int64_t{1}), mode, acc);
  } else if ((al_at(s, i) >= int64_t{48}) && (al_at(s, i) <= int64_t{57})) {
    const auto e = xct_digits_end(s, i);
    if (al_fx_sub(e, i) > int64_t{6}) {
      return al_sym("bad");
    } else {
      return xct_parse_fields(s, e, mode, al_cons(xct_digits_val(s, i, e, int64_t{0}), acc));
    }
  } else if ((!al_truthy(raw_p)) &&
    xct_struct_open_p(s, i) &&
    ((!al_truthy(c_p)) || (al_at(s, i) == int64_t{99}))) {
    const auto r = xct_parse_struct(s, i);
    if (al_is_pair(r)) {
      return xct_parse_fields(s, al_tail(r), mode, al_cons(al_head(r), acc));
    } else {
      return al_sym("bad");
    }
  } else if (al_truthy(xav_list_any_p(
    [=](int64_t b) -> bool {
      return (b == al_at(s, i));
    },
    [&]() -> AlVal {
      if (al_truthy(c_p)) {
        return al_list(int64_t{112}, int64_t{120}, int64_t{98}, int64_t{66});
      } else if (al_truthy(raw_p)) {
        return al_list(int64_t{112}, int64_t{120});
      } else {
        return al_list(
          int64_t{112},
          int64_t{120},
          int64_t{80},
          int64_t{115},
          int64_t{83},
          int64_t{118},
          int64_t{86},
          int64_t{110}
        );
      }
    }()
  ))) {
    return xct_parse_fields(
      s,
      al_fx_add(i, int64_t{1}),
      mode,
      al_cons(al_sub(s, i, al_fx_add(i, int64_t{1})), acc)
    );
  } else {
    return al_sym("bad");
  }
}

/// True when the function name matches the requested name exactly or after a module "/" prefix.
[[nodiscard]] bool xct_name_match_p(std::string fname, std::string want) {
  return (al_equal(fname, want) || al_truthy(xav_str_ends_with_p(fname, al_cat("/", want))));
}

/// Kind of an AIR parameter form: "raw" for unboxed scalars, "fix", "str", "i64vec", or "val" when unknown.
[[nodiscard]] std::string xct_param_kind(auto p) {
  const auto ty = al_if((al_is_pair(p) && al_is_pair(al_tail(p))), [&]() { return xav_air_type_str(al_nth(int64_t{1}, p)); }, [&]() { return "val"; });
  const auto fs = al_if((al_is_pair(p) && al_is_pair(al_tail(p)) && al_is_pair(al_tail(al_tail(p)))), [&]() { return al_nth(int64_t{2}, p); }, [&]() { return nullptr; });
  if (!(al_equal(ty, "val"))) {
    return "raw";
  } else if (xct_facts_has_p(fs, "fix")) {
    return "fix";
  } else if (xct_facts_kind_p(fs, "string")) {
    return "str";
  } else if (xct_facts_kind_p(fs, "i64-vec") ||
    xct_facts_kind_p(fs, "i32-vec") ||
    xct_facts_kind_p(fs, "u8-vec")) {
    return "i64vec";
  } else {
    return "val";
  }
}

/// True when an AIR facts list contains the bare fact key.
[[nodiscard]] bool xct_facts_has_p(auto fs, std::string key) {
  return (al_is_pair(fs) &&
    al_truthy(xav_list_any_p(
      [=](auto f) -> bool {
        return al_equal(xav_air_id(f), key);
      },
      fs
    )));
}

/// True when an AIR facts list contains (kind k).
[[nodiscard]] bool xct_facts_kind_p(auto fs, std::string k) {
  return (al_is_pair(fs) &&
    al_truthy(xav_list_any_p(
      [=](auto f) -> bool {
        return (al_is_pair(f) &&
          al_equal(xav_air_id(al_head(f)), "kind") &&
          al_is_pair(al_tail(f)) &&
          al_equal(xav_air_id(al_nth(int64_t{1}, f)), k));
      },
      fs
    )));
}

/// Initial abstract argument i of the entry function: (values c av). Secret pointers keep a public address and
/// length but secret content; secret scalars and unknown-kind values are fully secret.
[[nodiscard]] AlVal xct_entry_arg(XaiCfgMap c, auto kind, int64_t i, bool secret) {
  return xct_entry_av(c, kind, al_cat("arg", al_str(i)), secret);
}

/// Initial abstract value of an entry value of the given kind rooted at region id: (values c av). A struct spec
/// (list raw-p fields) builds a field-tracked region whose header, length and type-symbol words are public.
[[nodiscard]] std::tuple<AlVal, AlVal> xct_entry_av(XaiCfgMap c, auto kind, std::string id, bool secret) {
  if (al_is_pair(kind)) {
    return xct_entry_struct(c, kind, id);
  } else if (al_equal(kind, "raw")) {
    return std::make_tuple(c, al_if(secret, [&]() { return xct_sec(); }, [&]() { return xct_pub(); }));
  } else if (al_equal(kind, "fix")) {
    return std::make_tuple(c, xct_mk(secret, int64_t{7}, int64_t{0}, nullptr, nullptr, nullptr, nullptr));
  } else if (al_equal(kind, "str")) {
    return std::make_tuple(xct_rg_put(c, id, nullptr, secret, nullptr, "str"), xct_ptr_av(id, "str"));
  } else if (al_equal(kind, "i64vec")) {
    return std::make_tuple(xct_rg_put(c, id, nullptr, secret, nullptr, "i64vec"), xct_ptr_av(id, "i64vec"));
  } else if (al_equal(kind, "i64fix")) {
    return std::make_tuple(xct_rg_put(c, id, nullptr, secret, true, "i64vec"), xct_ptr_av(id, "i64vec"));
  } else if (al_equal(kind, "rawbuf-s")) {
    return std::make_tuple(xct_rg_put(c, id, true, true, nullptr, "obj"), xct_with_po(
      xct_mk(
        nullptr,
        int64_t{0},
        int64_t{0},
        nullptr,
        nullptr,
        al_put(AlMap{}, id, true),
        nullptr
      ),
      int64_t{0}
    ));
  } else if (al_equal(kind, "rawbuf-p")) {
    return std::make_tuple(xct_rg_put(c, id, nullptr, nullptr, nullptr, "obj"), xct_with_po(
      xct_mk(
        nullptr,
        int64_t{0},
        int64_t{0},
        nullptr,
        nullptr,
        al_put(AlMap{}, id, true),
        nullptr
      ),
      int64_t{0}
    ));
  } else {
    return std::make_tuple(xct_rg_put(c, id, secret, secret, nullptr, "obj"), xct_mk(
      secret,
      int64_t{0},
      int64_t{0},
      nullptr,
      nullptr,
      al_put(AlMap{}, id, true),
      nullptr
    ));
  }
}

/// Entry struct region id for spec (list mode fields): mode `'c` builds a raw C-ABI struct (`xct-entry-c-struct`),
/// mode `t` builds a raw Alien struct, and mode `nil` builds a boxed Alien struct.
[[nodiscard]] std::tuple<AlVal, AlVal> xct_entry_struct(XaiCfgMap c, auto spec, std::string id) {
  if (al_eq(al_nth(int64_t{0}, spec), al_sym("c"))) {
    return xct_entry_c_struct(c, al_nth(int64_t{1}, spec), id);
  } else {
    const auto raw_p = al_nth(int64_t{0}, spec);
    const auto n = xav_list_len(al_nth(int64_t{1}, spec));
    const auto hdr = al_if(al_truthy(raw_p), [&]() { return (al_shl(al_fx_add(int64_t{16}, al_fx_mul(int64_t{8}, n)), int64_t{8}) | int64_t{152}); }, [&]() { return (al_shl(al_fx_add(int64_t{24}, al_fx_mul(int64_t{8}, n)), int64_t{8}) | int64_t{104}); });
    const auto m0 = al_put(al_put(AlMap{}, int64_t{0}, xct_const(hdr)), int64_t{8}, al_if(al_truthy(raw_p), [&]() { return xct_ptr_av("const", "obj"); }, [&]() { return xct_const(al_fx_add(n, int64_t{1})); }));
    const auto m1 = al_if(al_truthy(raw_p), [&]() { return m0; }, [&]() { return al_put(m0, int64_t{16}, xct_ptr_av("const", "obj")); });
    const auto [c2, m] = xct_entry_fields(
      c,
      al_nth(int64_t{1}, spec),
      id,
      al_truthy(raw_p),
      (al_truthy(raw_p) ? int64_t{16} : int64_t{24}),
      int64_t{0},
      m1
    );
    return std::make_tuple(xct_fld_init(
      al_put(xct_rg_put(c2, id, nullptr, true, nullptr, "obj"), "sspec", true),
      id,
      m
    ), xct_with_po(
      xct_mk(
        nullptr,
        int64_t{2},
        int64_t{5},
        nullptr,
        nullptr,
        al_put(AlMap{}, id, true),
        nullptr
      ),
      int64_t{5}
    ));
  }
}

/// Build the slots of the struct fields from byte offset off: (values c slots).
[[nodiscard]] std::tuple<AlVal, AlVal> xct_entry_fields(XaiCfgMap c, std::vector<AlVal> fs, std::string id, bool raw_p, int64_t off, int64_t k, XctAmap m) {
  if (al_list_empty(fs)) {
    return std::make_tuple(c, m);
  } else {
    const auto [c2, v] = xct_entry_field(c, al_head(fs), al_cat(id, ".", al_str(k)), raw_p);
    return xct_entry_fields(
      c2,
      al_tail(fs),
      id,
      raw_p,
      al_fx_add(off, int64_t{8}),
      al_fx_add(k, int64_t{1}),
      al_put(m, off, v)
    );
  }
}

/// Abstract value of one struct field spec (raw fields are untagged i64 words in fixnum range, boxed scalars tagged
/// fixnums): (values c av).
[[nodiscard]] std::tuple<AlVal, AlVal> xct_entry_field(XaiCfgMap c, auto f, std::string id, bool raw_p) {
  if (al_is_pair(f)) {
    return xct_entry_struct(c, f, id);
  } else if (al_is_int(f)) {
    return std::make_tuple(c, al_if(raw_p, [&]() { return xct_const(f); }, [&]() { return xct_hconst_int(f); }));
  } else if (al_equal(f, "p")) {
    return std::make_tuple(c, al_if(raw_p, [&]() { return xct_mk(nullptr, int64_t{0}, int64_t{0}, nullptr, true, nullptr, nullptr); }, [&]() { return xct_fixnum_av(nullptr); }));
  } else if (al_equal(f, "x")) {
    return std::make_tuple(c, al_if(raw_p, [&]() { return xct_mk(true, int64_t{0}, int64_t{0}, nullptr, true, nullptr, nullptr); }, [&]() { return xct_fixnum_av(true); }));
  } else if (al_equal(f, "P")) {
    return xct_entry_av(c, "val", id, false);
  } else if (al_equal(f, "n")) {
    return xct_entry_av(c, "i64fix", id, true);
  } else {
    return xct_entry_av(
      c,
      ((al_equal(f, "s") || al_equal(f, "S")) ? "str" : "i64vec"),
      id,
      (al_equal(f, "s") || al_equal(f, "v"))
    );
  }
}

/// Build the entry argument list for parameter kinds against the secret index list: (values c avs).
[[nodiscard]] std::tuple<AlVal, AlVal> xct_entry_args_loop(XaiCfgMap c, XaiStrList kinds, int64_t i, std::vector<AlVal> idxs, XctAmap ovr, std::vector<AlVal> acc) {
  if (al_is_null(kinds)) {
    return std::make_tuple(c, al_reverse(acc));
  } else {
    const auto [c2, av] = xct_entry_arg(
      c,
      al_map_get_or(ovr, i, al_head(kinds)),
      i,
      al_truthy(xav_list_any_p(
        [=](auto j) -> bool {
          return (j == i);
        },
        idxs
      ))
    );
    return xct_entry_args_loop(
      c2,
      al_tail(kinds),
      al_fx_add(i, int64_t{1}),
      idxs,
      ovr,
      al_cons(av, acc)
    );
  }
}

/// Fresh analysis context map shared by both levels.
[[nodiscard]] XaiCfgMap xct_new_ctx(std::vector<AlVal> declass) {
  const auto c = AlMap{};
  const auto c_2 = al_put(c, "store", AlMap{});
  const auto c_3 = al_put(c_2, "sver", int64_t{0});
  const auto c_4 = al_put(c_3, "viol", nullptr);
  const auto c_5 = al_put(c_4, "vseen", AlMap{});
  const auto c_6 = al_put(c_5, "check", nullptr);
  const auto c_7 = al_put(c_6, "memo", AlMap{});
  const auto c_8 = al_put(c_7, "rdone", AlMap{});
  const auto c_9 = al_put(c_8, "inprog", AlMap{});
  const auto c_10 = al_put(c_9, "nctx", AlMap{});
  const auto c_11 = al_put(c_10, "mchg", nullptr);
  const auto c_12 = al_put(c_11, "dhdr", AlMap{});
  const auto c_13 = al_put(c_12, "fld", AlMap{});
  return al_put(c_13, "declass", xav_build_set_loop(declass, AlMap{}));
}

/// True when fname is named by a --ct-declassify entry (exact or module-suffix match).
[[nodiscard]] bool xct_declass_p(XaiCfgMap c, std::string fname) {
  return al_truthy(xav_list_any_p(
    [=](std::string d) -> bool {
      return xct_name_match_p(fname, d);
    },
    al_map_keys(al_get(c, "declass"))
  ));
}

/// Parse the instruction forms of a block body into (values ok insts term err), the last form being the terminator.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xct_parse_body(AlVal forms, std::vector<AlVal> acc) {
  if (al_is_null(forms)) {
    return std::make_tuple(nullptr, nullptr, nullptr, "block has no terminator");
  } else if (!al_is_pair(forms)) {
    return std::make_tuple(nullptr, nullptr, nullptr, "malformed block body");
  } else if (al_is_pair(al_head(forms)) && al_equal(xav_air_id(al_head(al_head(forms))), "attrs")) {
    return xct_parse_body(al_tail(forms), acc);
  } else {
    const auto [ok, p, err] = xav_air_parse_inst(al_head(forms));
    if (al_is_null(ok)) {
      return std::make_tuple(nullptr, nullptr, nullptr, err);
    } else if (al_is_null(al_tail(forms))) {
      if (al_truthy(xav_air_term_op_p(al_nth(int64_t{1}, p)))) {
        return std::make_tuple(true, al_reverse(acc), p, nullptr);
      } else {
        return std::make_tuple(nullptr, nullptr, nullptr, "block does not end in a terminator");
      }
    } else {
      return xct_parse_body(al_tail(forms), al_cons(p, acc));
    }
  }
}

/// Parse one (block name (params) body...) form into (vec name param-names insts term) or an error string.
[[nodiscard]] AlVal xct_parse_block(auto b) {
  if (!(al_is_pair(b) &&
    al_equal(xav_air_id(al_head(b)), "block") &&
    (xav_list_len(b) >= int64_t{4}))) {
    return "malformed AIR block";
  } else {
    const auto [okp, ps, errp] = xav_air_parse_params_loop(al_nth(int64_t{2}, b), nullptr);
    if (al_is_null(okp)) {
      return errp;
    } else {
      const auto [ok, insts, term, err] = xct_parse_body(al_tail(al_tail(al_tail(b))), {});
      if (al_is_null(ok)) {
        return al_cat("block ", al_str(al_nth(int64_t{1}, b)), ": ", err);
      } else {
        return std::vector<AlVal>{xav_air_id(al_nth(int64_t{1}, b)), xct_cars(ps, {}), insts, term};
      }
    }
  }
}

/// Parse a (func name (params) -> (rets) [attrs] blocks...) form into (vec name params blocks blkmap) or an error.
[[nodiscard]] AlVal xct_parse_func(auto f) {
  const auto bforms = xav_list_fold(
    [=](std::vector<AlVal> acc, auto x) -> std::vector<AlVal> {
      if (al_is_pair(x) && al_equal(xav_air_id(al_head(x)), "block")) {
        return al_cons(x, acc);
      } else {
        return acc;
      }
    },
    nullptr,
    al_tail(al_tail(al_tail(f)))
  );
  return xct_parse_blocks_loop(
    al_reverse(bforms),
    {},
    AlMap{},
    xav_air_id(al_nth(int64_t{1}, f)),
    al_nth(int64_t{2}, f)
  );
}

/// Parse block forms in order into a function record.
[[nodiscard]] AlVal xct_parse_blocks_loop(std::vector<AlVal> bs, std::vector<AlVal> acc, XaiCfgMap bm, std::string name, auto params) {
  if (al_list_empty(bs)) {
    if (al_list_empty(acc)) {
      return al_cat(name, ": function has no blocks");
    } else if (al_truthy(xct_ssa_err(al_reverse(acc)))) {
      return al_cat(name, ": ", xct_ssa_err(al_reverse(acc)));
    } else {
      return std::vector<AlVal>{name, params, al_reverse(acc), bm};
    }
  } else {
    const auto b = xct_parse_block(al_head(bs));
    if (al_is_str(b)) {
      return al_cat(name, ": ", b);
    } else {
      return xct_parse_blocks_loop(
        al_tail(bs),
        al_cons(b, acc),
        al_put(bm, al_at_c<0>(b), b),
        name,
        params
      );
    }
  }
}

/// SSA precondition of the persistent identity map: every block parameter and instruction destination is defined
/// once, and no name contains "@" or ":" (reserved for synthesized "root@+k" identities and map key prefixes).
/// Returns the first error string, or nil.
[[nodiscard]] AlVal xct_ssa_err(std::vector<AlVal> blocks) {
  return xct_ssa_names_err(
    xav_list_fold(
      [=](std::vector<AlVal> acc, auto b) -> std::vector<AlVal> {
        return xav_list_fold(
          [=](std::vector<AlVal> l, auto ins) -> std::vector<AlVal> {
            return al_append(xct_cars(al_nth(int64_t{0}, ins), {}), l);
          },
          al_append(al_at_c<1>(b), acc),
          al_at_c<2>(b)
        );
      },
      nullptr,
      blocks
    ),
    {}
  );
}

/// First duplicate or reserved-character name of names (seen holds the names already defined), or nil.
[[nodiscard]] AlVal xct_ssa_names_err(std::vector<AlVal> names, XctAmap seen) {
  if (al_list_empty(names)) {
    return nullptr;
  } else {
    const auto nm = al_str(al_head(names));
    if (al_has(seen, nm)) {
      return al_cat("duplicate SSA definition of '", nm, "' (CT check needs SSA)");
    } else if ((al_string_find(nm, "@", int64_t{0}) >= int64_t{0}) ||
      (al_string_find(nm, ":", int64_t{0}) >= int64_t{0})) {
      return al_cat("value name '", nm, "' contains a reserved character (@ or :)");
    } else {
      return xct_ssa_names_err(al_tail(names), al_put(seen, nm, true));
    }
  }
}

/// Index the funcs of an (air-module ...) form by name: (values ok fns-map ordered-names err).
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xct_index_funcs(AlVal forms, XaiCfgMap m, std::vector<AlVal> names) {
  if (al_is_null(forms)) {
    return std::make_tuple(true, m, al_reverse(names), nullptr);
  } else if (!al_is_pair(forms)) {
    return std::make_tuple(nullptr, nullptr, nullptr, "malformed AIR module");
  } else if (al_is_pair(al_head(forms)) &&
    al_equal(xav_air_id(al_head(al_head(forms))), "func") &&
    (xav_list_len(al_head(forms)) >= int64_t{3})) {
    const auto nm = xav_air_id(al_nth(int64_t{1}, al_head(forms)));
    return xct_index_funcs(al_tail(forms), al_put(m, nm, al_head(forms)), al_cons(nm, names));
  } else {
    return xct_index_funcs(al_tail(forms), m, names);
  }
}

/// Resolve a requested function name against the ordered names: (values name-or-nil err).
[[nodiscard]] std::tuple<AlVal, AlVal> xct_resolve_name(std::vector<AlVal> names, std::string want) {
  const auto hits = xav_list_fold(
    [=](std::vector<AlVal> acc, auto n) -> std::vector<AlVal> {
      if (xct_name_match_p(al_narrow<std::string>(n), want)) {
        return al_cons(n, acc);
      } else {
        return acc;
      }
    },
    nullptr,
    names
  );
  if (al_is_null(hits)) {
    return std::make_tuple(nullptr, al_cat("function not found: ", want));
  } else if (al_truthy(xav_list_any_p(
    [=](auto n) -> bool {
      return al_equal(n, want);
    },
    hits
  ))) {
    return std::make_tuple(want, nullptr);
  } else if (al_is_null(al_tail(hits))) {
    return std::make_tuple(al_head(hits), nullptr);
  } else {
    return std::make_tuple(nullptr, al_cat("ambiguous function name ", want, ": ", al_str(hits)));
  }
}

/// Abstract value of an operand in the current block: SSA names read the value map (nil = not yet computed).
[[nodiscard]] AlVal xct_opnd(XaiCfgMap c, auto x) {
  if (al_is_sym(x)) {
    if (al_is_null(x) || al_eq(x, true)) {
      return xct_ptr_av("const", "obj");
    } else {
      return xct_tag0_refine(c, al_str(x), al_get(al_get(c, "vals"), al_str(x)));
    }
  } else if (al_is_pair(x) && al_equal(xav_air_id(al_head(x)), "i") && al_is_pair(al_tail(x))) {
    return xct_const(al_nth(int64_t{1}, x));
  } else if (al_is_pair(x) && al_equal(xav_air_id(al_head(x)), "f")) {
    return xct_pub();
  } else if (al_is_int(x)) {
    return xct_const(x);
  } else {
    return xct_pub();
  }
}

/// Value of SSA name n refined by dominating "t0:n" (tag-0 fixnum word), "fx:n" (0 <= n < 2^60), and "ub:n"
/// (0 <= n < 2^16) branch facts for public pure scalars. Secret values and pointers are never narrowed by range facts.
[[nodiscard]] AlVal xct_tag0_refine(XaiCfgMap c, std::string n, auto v) {
  if (al_is_null(v)) {
    return v;
  } else {
    const auto f = al_get(c, "facts");
    const auto vn = al_map_get_or(al_get(c, "loc"), n, n);
    const auto v1 = [&]() -> AlVal {
      if (al_has(f, al_cat("t0:", n))) {
        const auto r = xct_mk(
          xct_s(v),
          (xct_kz(v) | int64_t{7}),
          (xct_ko(v) & int64_t{65528}),
          xct_hz(v),
          xct_fx(v),
          xct_rs(v),
          xct_so(v)
        );
        return xct_with_po(
          al_if(al_truthy(xct_nn(v)), [&]() { return xct_with_nn(r); }, [&]() { return r; }),
          xct_po(v)
        );
      } else {
        return v;
      }
    }();
    const auto v2 = [&]() -> AlVal {
      if ((!al_truthy(xct_s(v1))) &&
        xct_scalar_p(v1) &&
        (al_has(f, al_cat("fx:", n)) || al_has(f, al_cat("fx:", vn)))) {
        return xct_with_nn(al_put(v1, int64_t{4}, true));
      } else {
        return v1;
      }
    }();
    if ((!al_truthy(xct_s(v2))) &&
      al_truthy(xct_nn(v2)) &&
      xct_scalar_p(v2) &&
      (al_has(f, al_cat("ub:", n)) || al_has(f, al_cat("ub:", vn)))) {
      return xct_with_nn(xct_mk(nullptr, xct_kz(v2), xct_ko(v2), true, true, nullptr, nullptr));
    } else {
      return v2;
    }
  }
}

/// Identity of an operand: its block-local alias (an "al:" cdefs entry valid only under this block's abstract state),
/// else its SSA-wide alias recorded by xct-loc-alias, else its own name.
[[nodiscard]] AlVal xct_vn(XaiCfgMap c, auto x) {
  if (al_is_sym(x) && (!al_is_null(x)) && (!(al_eq(x, true)))) {
    return al_map_get_or(al_get(c, "cdefs"), al_cat("al:", al_str(x)), al_map_get_or(al_get(c, "loc"), al_str(x), al_str(x)));
  } else {
    return nullptr;
  }
}

/// True when operand x's identity is block-local (derived from the current abstract state, not from SSA structure).
[[nodiscard]] bool xct_vn_local_p(XaiCfgMap c, auto x) {
  return (al_is_sym(x) && (!al_is_null(x)) && al_has(al_get(c, "cdefs"), al_cat("al:", al_str(x))));
}

/// Join av into SSA value name, flagging a change.
[[nodiscard]] XaiCfgMap xct_def(XaiCfgMap c, std::string name, auto av) {
  const auto old = al_get(al_get(c, "vals"), name);
  const auto nv = xct_join(old, av);
  if ((!al_is_null(old)) && xct_same_p(old, nv)) {
    return c;
  } else {
    return al_put(al_put(c, "vals", al_put(al_get(c, "vals"), name, nv)), "chg", true);
  }
}

/// Define every destination of an instruction with the same abstract value.
[[nodiscard]] XaiCfgMap xct_def_dsts(XaiCfgMap c, std::vector<AlVal> dsts, auto av) {
  if (al_list_empty(dsts) || al_is_null(av)) {
    return c;
  } else {
    return xct_def_dsts(xct_def(c, al_head(al_head(dsts)), av), al_tail(dsts), av);
  }
}

/// Record an identity fact name == vn: SSA-wide in "loc" (it persists across blocks and fixpoint passes, so it may
/// only follow from SSA structure), or block-local in "cdefs" when local-p (it depends on the current abstract state).
[[nodiscard]] XaiCfgMap xct_loc_alias(XaiCfgMap c, std::string name, auto vn, bool local_p) {
  if (al_is_null(vn)) {
    return c;
  } else if (local_p) {
    return al_put(c, "cdefs", al_put(al_get(c, "cdefs"), al_cat("al:", name), vn));
  } else {
    return al_put(c, "loc", al_put(al_get(c, "loc"), name, vn));
  }
}

/// Location string for violation messages.
[[nodiscard]] std::string xct_where(XaiCfgMap c) {
  return al_cat("[A] ", al_get(c, "fn"), ": block ", al_get(c, "blk"));
}

/// True when all operand values are computed.
[[nodiscard]] bool xct_all_p(std::vector<AlVal> avs) {
  return al_truthy(xav_list_all_p(
    [=](auto v) -> bool {
      return (!al_is_null(v));
    },
    avs
  ));
}

/// Operand values of a list of operand forms.
[[nodiscard]] std::vector<AlVal> xct_opnds(XaiCfgMap c, std::vector<AlVal> xs) {
  return al_reverse(xav_list_fold(
    [=](std::vector<AlVal> acc, auto x) -> std::vector<AlVal> {
      return al_cons(xct_opnd(c, x), acc);
    },
    nullptr,
    xs
  ));
}

/// The cars of a list of pairs, in order.
[[nodiscard]] std::vector<AlVal> xct_cars(std::vector<AlVal> xs, std::vector<AlVal> acc) {
  if (al_list_empty(xs)) {
    return al_reverse(acc);
  } else {
    return xct_cars(al_tail(xs), al_cons(al_head(al_head(xs)), acc));
  }
}

/// Last element of a list (nil when empty).
[[nodiscard]] AlVal xct_last(auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_is_null(al_tail(xs))) {
    return al_head(xs);
  } else {
    return xct_last(al_tail(xs));
  }
}

/// The integer of an (i N) operand, or nil.
[[nodiscard]] AlVal xct_imm(auto x) {
  if (al_is_pair(x) &&
    al_equal(xav_air_id(al_head(x)), "i") &&
    al_is_pair(al_tail(x)) &&
    xct_fix_p(al_nth(int64_t{1}, x))) {
    return al_nth(int64_t{1}, x);
  } else {
    return nullptr;
  }
}

/// The type name of a (type T) operand, or "i64".
[[nodiscard]] std::string xct_type_of(auto x) {
  if (al_is_pair(x) && al_equal(xav_air_id(al_head(x)), "type") && al_is_pair(al_tail(x))) {
    return xav_air_type_str(al_nth(int64_t{1}, x));
  } else {
    return "i64";
  }
}

/// Loaded value for type ty with region taint s and content range flag fx. Signed sub-64-bit loads (i8/i16/i32)
/// sign-extend into 64-bit registers (fx = t, no hz/nn); f32/f64 loads carry arbitrary float bits (no zext/fx).
[[nodiscard]] AlVal xct_loaded(std::string ty, auto s, auto fx) {
  const auto w = xct_ty_width(ty);
  if (al_equal(ty, "val") || al_equal(ty, "ptr")) {
    return xct_mk(s, int64_t{0}, int64_t{0}, nullptr, nullptr, xct_unk_rs(), nullptr);
  } else if (al_equal(ty, "f32") || al_equal(ty, "f64")) {
    return xct_mk(s, int64_t{0}, int64_t{0}, nullptr, nullptr, nullptr, nullptr);
  } else if (al_equal(ty, "i8") || al_equal(ty, "i16") || al_equal(ty, "i32")) {
    return xct_mk(s, int64_t{0}, int64_t{0}, nullptr, true, nullptr, nullptr);
  } else if (w < int64_t{64}) {
    return xct_zext(xct_mk(s, int64_t{0}, int64_t{0}, nullptr, nullptr, nullptr, nullptr), w);
  } else if (al_equal(ty, "i64") || al_equal(ty, "u64")) {
    return xct_mk(s, int64_t{0}, int64_t{0}, nullptr, fx, nullptr, nullptr);
  } else {
    return xct_mk(s, int64_t{0}, int64_t{0}, nullptr, nullptr, nullptr, nullptr);
  }
}

/// Operand forms of a memory op as (base idx scale disp val) following xa_irv_air.aln: l.load* / l.store* are
/// ((type T) base off [val]) with off an immediate or a dynamic SSA offset, l.loadx is ((type T) base idx scale
/// [disp]), l.storex is ((type T) base idx scale [disp] val) and l.store.wb is ([(type val)] base off val).
[[nodiscard]] std::vector<AlVal> xct_mem_shape(std::string op, std::vector<AlVal> args) {
  const auto typed = (al_is_pair(al_head(args)) && al_equal(xav_air_id(al_head(al_head(args))), "type"));
  const auto rem = al_if((al_equal(op, "l.store.wb") && (!al_truthy(typed))), [&]() { return args; }, [&]() { return al_tail(args); });
  const auto n = xav_list_len(rem);
  if (al_equal(op, "l.loadx")) {
    return std::vector<AlVal>{
      al_nth(int64_t{0}, rem),
      al_nth(int64_t{1}, rem),
      al_nth(int64_t{2}, rem),
      al_nth(int64_t{3}, rem),
      nullptr,
    };
  } else if (al_equal(op, "l.storex")) {
    return std::vector<AlVal>{
      al_nth(int64_t{0}, rem),
      al_nth(int64_t{1}, rem),
      al_nth(int64_t{2}, rem),
      al_if((n > int64_t{4}), [&]() { return al_nth(int64_t{3}, rem); }, [&]() { return nullptr; }),
      al_nth(al_fx_sub(n, int64_t{1}), rem),
    };
  } else {
    return std::vector<AlVal>{
      al_nth(int64_t{0}, rem),
      nullptr,
      nullptr,
      al_nth(int64_t{1}, rem),
      al_nth(int64_t{2}, rem),
    };
  }
}

/// Displacement of a memory operand: 0 when absent, the immediate, or nil for a dynamic offset (unknown position).
[[nodiscard]] AlVal xct_disp_of(auto x) {
  if (al_is_null(x)) {
    return int64_t{0};
  } else if (al_truthy(xct_imm(x))) {
    return xct_imm(x);
  } else {
    return nullptr;
  }
}

/// Abstract value of a memory op's dynamic offset/displacement operand (public constant when absent or immediate).
[[nodiscard]] AlVal xct_disp_av(XaiCfgMap c, auto x) {
  if (al_is_null(x) || al_truthy(xct_imm(x))) {
    return xct_const(int64_t{0});
  } else {
    return xct_opnd(c, x);
  }
}

/// Address sink checks shared by loads and stores: secret base, index or dynamic offset leak the address.
[[nodiscard]] XaiCfgMap xct_addr_check(XaiCfgMap c, std::string op, auto base, auto idx, auto dav) {
  const auto c1 = al_if(al_truthy(xct_s(base)), [&]() { return xct_viol(c, al_cat(xct_where(c), ": secret base address in ", op)); }, [&]() { return c; });
  const auto c2 = al_if(al_truthy(xct_s(idx)), [&]() { return xct_viol(c1, al_cat(xct_where(c), ": secret index in ", op, " (secret table lookup)")); }, [&]() { return c1; });
  if (al_truthy(xct_s(dav))) {
    return xct_viol(
      c2,
      al_cat(xct_where(c), ": secret address offset in ", op, " (secret table lookup)")
    );
  } else {
    return c2;
  }
}

/// Known fixnum byte scale of l.loadx/l.storex (immediate or fully-known constant SSA value), or nil when dynamic.
[[nodiscard]] AlVal xct_idx_scale(auto sc_op, auto scav) {
  const auto ki = xct_imm(sc_op);
  if (!al_is_null(ki)) {
    return ki;
  } else if ((!al_is_null(scav)) && xct_known_p(scav)) {
    return xct_ko(scav);
  } else {
    return nullptr;
  }
}

/// True when non-negative index idx (proven by nn0) scaled by byte multiplier sc cannot wrap signed 64-bit arithmetic:
/// scale 0 or 1 never wraps; larger positive scales require a pure scalar with a proven upper bound below 2^63 / sc.
[[nodiscard]] bool xct_scaled_idx_nn_p(auto idx, bool nn0, auto sc) {
  if ((!nn0) || (!al_truthy(fixnump(sc))) || (sc < int64_t{0})) {
    return false;
  } else if (sc <= int64_t{1}) {
    return true;
  } else if (!xct_scalar_p(idx)) {
    return false;
  } else if (al_truthy(xct_hz(idx)) && (sc <= int64_t{65536})) {
    return true;
  } else if (al_truthy(xct_sm(idx)) && (sc <= int64_t{32})) {
    return true;
  } else if (al_truthy(xct_fx(idx)) && (sc <= int64_t{8})) {
    return true;
  } else {
    return false;
  }
}

/// Transfer and sink checks for l.load / l.loadx and their ordered variants.
[[nodiscard]] AlVal xct_eval_load(XaiCfgMap c, std::string op, std::vector<AlVal> dsts, std::vector<AlVal> args) {
  const auto sh = xct_mem_shape(op, args);
  const auto indexed = al_equal(op, "l.loadx");
  const auto ty = xct_type_of(al_nth(int64_t{0}, args));
  const auto base = xct_opnd(c, al_nth(int64_t{0}, sh));
  const auto idx = al_if(al_truthy(indexed), [&]() { return xct_opnd(c, al_nth(int64_t{1}, sh)); }, [&]() { return xct_const(int64_t{0}); });
  const auto scav = al_if(al_truthy(indexed), [&]() { return xct_opnd(c, al_nth(int64_t{2}, sh)); }, [&]() { return xct_const(int64_t{1}); });
  const auto dav = xct_disp_av(c, al_nth(int64_t{3}, sh));
  if (!(xct_all_p(std::vector<AlVal>{base, idx, scav, dav}))) {
    return c;
  } else {
    const auto c2a = xct_addr_check(c, op, base, idx, dav);
    const auto c2 = [&]() -> AlVal {
      if (al_truthy(indexed) && al_truthy(xct_s(scav))) {
        return xct_viol(
          c2a,
          al_cat(xct_where(c2a), ": secret scale in ", op, " (secret table lookup)")
        );
      } else {
        return c2a;
      }
    }();
    const auto idx_nn = al_and(
      indexed,
      [&]() -> AlVal {
        return xct_scaled_idx_nn_p(
          idx,
          xct_idx_nn_p(c, al_nth(int64_t{1}, sh), idx),
          xct_idx_scale(al_nth(int64_t{2}, sh), scav)
        );
      }
    );
    const auto orel = xct_orel_w(
      xct_objrel(
        base,
        xct_disp_of(al_nth(int64_t{3}, sh)),
        al_truthy(indexed),
        al_truthy(idx_nn)
      ),
      al_shr(al_fx_add(xct_ty_width(ty), int64_t{7}), int64_t{3})
    );
    const auto [s, fx] = xct_rg_read_word(
      c2,
      xct_base_ids(base),
      orel,
      al_if(al_truthy(indexed), [&]() { return int64_t{0}; }, [&]() { return al_shr(al_fx_add(xct_ty_width(ty), int64_t{7}), int64_t{3}); })
    );
    const auto v = xct_loaded(ty, s, fx);
    const auto fv = al_if((al_truthy(indexed) || (!xct_word_ty_p(ty))), [&]() { return nullptr; }, [&]() { return xct_fld_load(c2, xct_base_ids(base), orel, int64_t{8}); });
    return xct_def_dsts(
      c2,
      dsts,
      [&]() -> AlVal {
        if (!al_is_null(fv)) {
          return fv;
        } else if ((!al_truthy(indexed)) &&
          (al_equal(ty, "i64") || al_equal(ty, "u64")) &&
          xct_meta_load_p(c2, base, orel, int64_t{8})) {
          return xct_meta_av(v, orel);
        } else {
          return v;
        }
      }()
    );
  }
}

/// True for the integer and pointer word types whose loads may read an exact field slot back.
[[nodiscard]] bool xct_word_ty_p(std::string ty) {
  return (al_equal(ty, "i64") || al_equal(ty, "u64") || al_equal(ty, "val") || al_equal(ty, "ptr"));
}

/// True when an index operand (or its block-local alias) is proven non-negative by its value or a dominating bounds check.
[[nodiscard]] bool xct_idx_nn_p(XaiCfgMap c, auto x, auto idx) {
  const auto vn = xct_vn(c, x);
  return (al_truthy(xct_nn(idx)) ||
    (al_is_sym(x) && (!al_is_null(x)) && al_has(al_get(c, "facts"), al_str(x))) ||
    ((!al_is_null(vn)) && (al_has(al_get(c, "facts"), vn) || xct_off_nn_p(c, vn))));
}

/// Transfer and sink checks for l.store / l.storex / l.store.wb and ordered variants.
[[nodiscard]] AlVal xct_eval_store(XaiCfgMap c, std::string op, std::vector<AlVal> args) {
  const auto sh = xct_mem_shape(op, args);
  const auto indexed = al_equal(op, "l.storex");
  const auto ty = al_if(al_equal(op, "l.store.wb"), [&]() { return "val"; }, [&]() { return xct_type_of(al_nth(int64_t{0}, args)); });
  const auto base = xct_opnd(c, al_nth(int64_t{0}, sh));
  const auto idx = al_if(al_truthy(indexed), [&]() { return xct_opnd(c, al_nth(int64_t{1}, sh)); }, [&]() { return xct_const(int64_t{0}); });
  const auto scav = al_if(al_truthy(indexed), [&]() { return xct_opnd(c, al_nth(int64_t{2}, sh)); }, [&]() { return xct_const(int64_t{1}); });
  const auto dav = xct_disp_av(c, al_nth(int64_t{3}, sh));
  const auto val = al_if(al_is_null(al_nth(int64_t{4}, sh)), [&]() { return nullptr; }, [&]() { return xct_opnd(c, al_nth(int64_t{4}, sh)); });
  if (al_is_null(al_nth(int64_t{4}, sh))) {
    return xct_viol(c, al_cat(xct_where(c), ": malformed ", op, " (no stored value)"));
  } else if (!(xct_all_p(std::vector<AlVal>{base, idx, scav, dav, val}))) {
    return c;
  } else {
    const auto c2a = xct_addr_check(c, op, base, idx, dav);
    const auto c2 = [&]() -> AlVal {
      if (al_truthy(indexed) && al_truthy(xct_s(scav))) {
        return xct_viol(
          c2a,
          al_cat(xct_where(c2a), ": secret scale in ", op, " (secret table lookup)")
        );
      } else {
        return c2a;
      }
    }();
    const auto fx = al_and(al_equal(ty, "i64"), [&]() -> AlVal { return xct_fx(val); });
    const auto w = al_shr(al_fx_add(xct_ty_width(ty), int64_t{7}), int64_t{3});
    const auto idx_nn = al_and(
      indexed,
      [&]() -> AlVal {
        return xct_scaled_idx_nn_p(
          idx,
          xct_idx_nn_p(c, al_nth(int64_t{1}, sh), idx),
          xct_idx_scale(al_nth(int64_t{2}, sh), scav)
        );
      }
    );
    const auto orel = xct_orel_w(
      xct_objrel(
        base,
        xct_disp_of(al_nth(int64_t{3}, sh)),
        al_truthy(indexed),
        al_truthy(idx_nn)
      ),
      w
    );
    return xct_heap_store(
      c2,
      xct_base_ids(base),
      orel,
      al_if((al_truthy(indexed) || (!xct_word_ty_p(ty))), [&]() { return int64_t{0}; }, [&]() { return w; }),
      val,
      xct_store_taint(c2, val),
      fx
    );
  }
}

/// True when v is secret or a pointer to anything secret: the taint of the data a store exposes, which the thread
/// control block sinks check (a frame address is public there only as the multi-value marker, xcb-tc-store-check).
[[nodiscard]] bool xct_reach_taint(XaiCfgMap c, auto v) {
  return ((!al_is_null(xct_s(v))) || ((!al_is_null(xct_rs(v))) && xct_reach_secret_p(c, v)));
}

/// Taint a store joins into the target regions: xct-reach-taint, or secret for a stack address or a pointer that may
/// reach the thread control block (pointees of stored pointers are not tracked, and a partial, indexed or raw reload
/// drops a frame offset or the "tcb" attribution, after which xor with another pointer re-attributes it, so loads and
/// stores through the reloaded pointer must stay secret; compiled code stores neither into the heap or a global).
[[nodiscard]] bool xct_store_taint(XaiCfgMap c, auto v) {
  return (xct_reach_taint(c, v) ||
    (!al_is_null(xct_so(v))) ||
    ((!al_is_null(xct_rs(v))) && al_has(xct_rs(v), "tcb")));
}

/// Shift transfer: 64-bit constants (count reduced mod 64 per AIR/ISA semantics) keep known bits and the
/// block-local shl/sar identity, plus non-wrapping public pure-scalar shl-3 metadata for UB back-propagation.
/// Narrow results can sign-extend, so keep only their taint. Secret variable counts remain sinks.
[[nodiscard]] AlVal xct_eval_shift(XaiCfgMap c, std::string op, std::string dst, std::vector<AlVal> args) {
  const auto a = xct_opnd(c, al_nth(int64_t{0}, args));
  const auto ki = xct_imm(al_nth(int64_t{1}, args));
  const auto k = al_if(al_is_null(ki), [&]() { return nullptr; }, [&]() { return (ki & int64_t{63}); });
  const auto cnt = xct_opnd(c, al_nth(int64_t{1}, args));
  const auto narrow = (xct_ty_width(al_map_get_or(al_get(c, "tys"), dst, "i64")) < int64_t{64});
  if (!(xct_all_p(std::vector<AlVal>{a, cnt}))) {
    return c;
  } else if (al_is_null(k)) {
    const auto r0 = xct_data(std::vector<AlVal>{a, cnt});
    const auto r = al_if(((!al_truthy(narrow)) && al_equal(op, "l.sar") && al_truthy(xct_fx(a))), [&]() { return al_put(r0, int64_t{4}, true); }, [&]() { return r0; });
    return xct_def(
      al_if(al_truthy(xct_s(cnt)), [&]() { return xct_viol(c, al_cat(xct_where(c), ": secret variable shift count in ", op)); }, [&]() { return c; }),
      dst,
      r
    );
  } else if (al_truthy(narrow)) {
    return xct_def(c, dst, xct_data(std::vector<AlVal>{a, cnt}));
  } else if (al_equal(op, "l.shl")) {
    const auto x0 = al_nth(int64_t{0}, args);
    const auto c1 = al_if(((k == int64_t{3}) && al_truthy(xct_fx(a))), [&]() { return al_put(c, "cdefs", al_put(al_get(c, "cdefs"), al_cat("sh3:", dst), xct_vn(c, x0))); }, [&]() { return c; });
    const auto c2 = [&]() -> AlVal {
      if ((k == int64_t{3}) &&
        al_is_sym(x0) &&
        (!al_is_null(x0)) &&
        (!(al_eq(x0, true))) &&
        (!al_truthy(xct_s(a))) &&
        xct_scalar_p(a) &&
        al_truthy(xct_nn(a)) &&
        al_truthy(xct_fx(a))) {
        return al_put(c1, "cdefs", al_put(al_get(c1, "cdefs"), al_cat("sh3u:", dst), al_list(al_str(x0), xct_vn(c, x0))));
      } else {
        return c1;
      }
    }();
    return xct_def(c2, dst, xct_shl_k(a, k));
  } else {
    const auto src = xct_vn(c, al_nth(int64_t{0}, args));
    const auto orig = al_if((al_equal(op, "l.sar") && (k == int64_t{3}) && (!al_is_null(src))), [&]() { return al_get(al_get(c, "cdefs"), al_cat("sh3:", src)); }, [&]() { return nullptr; });
    const auto c1 = al_if(al_is_null(orig), [&]() { return c; }, [&]() { return xct_loc_alias(c, dst, orig, true); });
    return xct_def(c1, dst, xct_shr_k(a, k, al_equal(op, "l.sar")));
  }
}

/// Abstract sum a + b for 64-bit pure scalars, non-negative when one operand (or its block-local alias) is non-negative
/// and below a constant (a "ub:" branch fact) and the other is a known constant below 2^16: their sum cannot wrap.
[[nodiscard]] AlVal xct_add_nn(XaiCfgMap c, auto xa, auto a, auto xb, auto b) {
  const auto r = xct_addsub(a, b, false);
  const auto ub_p = [=](auto x, auto v) -> bool {
    const auto vn = xct_vn(c, x);
    return (al_truthy(xct_nn(v)) &&
      (!al_truthy(xct_s(v))) &&
      ((al_is_sym(x) && (!al_is_null(x)) && al_has(al_get(c, "facts"), al_cat("ub:", al_str(x)))) ||
        ((!al_is_null(vn)) && al_has(al_get(c, "facts"), al_cat("ub:", vn)))));
  };
  if (xct_scalar_p(a) &&
    xct_scalar_p(b) &&
    ((al_truthy(ub_p(xa, a)) && xct_known_p(b) && al_truthy(xct_nn(b))) ||
      (al_truthy(ub_p(xb, b)) && xct_known_p(a) && al_truthy(xct_nn(a))))) {
    return xct_with_nn(r);
  } else {
    return r;
  }
}

/// Record dst = x + k (k negated for sub, offsets of offsets folded) for a constant k as the identity "root@+k", with
/// "o:root@+k" -> (root . k), so recomputed offsets of one SSA value share facts (both sides wrap identically).
[[nodiscard]] XaiCfgMap xct_off_alias(XaiCfgMap c, std::string dst, auto x, auto y, bool sub_p) {
  const auto k = xct_imm(y);
  const auto vn = xct_vn(c, x);
  const auto o = al_if(al_is_null(vn), [&]() { return nullptr; }, [&]() { return al_get(al_get(c, "loc"), al_cat("o:", vn)); });
  const auto k2 = al_if(al_is_null(k), [&]() { return int64_t{0}; }, [&]() { return al_fx_add(al_if(al_is_null(o), [&]() { return int64_t{0}; }, [&]() { return al_tail(o); }), al_if(sub_p, [&]() { return al_fx_sub(int64_t{0}, k); }, [&]() { return k; })); });
  if (al_is_null(k) ||
    al_is_null(vn) ||
    (k2 > int64_t{4294967296LL}) ||
    (k2 < int64_t{-4294967296LL})) {
    return c;
  } else if (k2 == int64_t{0}) {
    return xct_loc_alias(
      c,
      dst,
      al_if(al_is_null(o), [&]() { return vn; }, [&]() { return al_head(o); }),
      xct_vn_local_p(c, x)
    );
  } else {
    const auto root = al_if(al_is_null(o), [&]() { return vn; }, [&]() { return al_head(o); });
    const auto nv = al_cat(root, "@+", al_str(k2));
    const auto c1 = xct_loc_alias(c, dst, nv, xct_vn_local_p(c, x));
    return al_put(c1, "loc", al_put(al_get(c1, "loc"), al_cat("o:", nv), al_cons(root, k2)));
  }
}

/// True when identity vn = root + k lies between two offsets of root proven non-negative, root + lo and root + hi with
/// lo <= k <= hi: a = root + lo and a + (hi - lo) are both in [0, 2^63) with hi - lo < 2^33, so a + (k - lo) is too.
[[nodiscard]] bool xct_off_nn_p(XaiCfgMap c, std::string vn) {
  const auto loc = al_get(c, "loc");
  const auto o = al_get(loc, al_cat("o:", vn));
  const auto root = al_if(al_is_null(o), [&]() { return vn; }, [&]() { return al_head(o); });
  const auto k = al_if(al_is_null(o), [&]() { return int64_t{0}; }, [&]() { return al_tail(o); });
  const auto lh = xav_list_fold(
    [=](std::vector<AlVal> acc, std::string fk) -> std::vector<AlVal> {
      const auto fv = al_map_get_or(loc, fk, fk);
      const auto fo = al_get(loc, al_cat("o:", fv));
      const auto kk = [&]() -> AlVal {
        if (!al_is_null(fo)) {
          if (al_equal(al_head(fo), root)) {
            return al_tail(fo);
          } else {
            return nullptr;
          }
        } else if (al_equal(fv, root)) {
          return int64_t{0};
        } else {
          return nullptr;
        }
      }();
      if (al_is_null(kk)) {
        return acc;
      } else {
        return std::vector<AlVal>{
          al_or(al_head(acc), [&]() -> AlVal { return (kk <= k); }),
          al_or(al_nth(int64_t{1}, acc), [&]() -> AlVal { return (kk >= k); }),
        };
      }
    },
    al_list(nullptr, nullptr),
    al_map_keys(al_get(c, "facts"))
  );
  return (al_truthy(al_head(lh)) && al_truthy(al_nth(int64_t{1}, lh)));
}

/// Binary arithmetic/logic transfer (add, sub, mul, and, or, xor; divisions and dynamic rotr32 counts are sinks on secrets).
/// Sub-64-bit integer results wrap and sign-extend to destination width, so fail closed on narrow widths.
[[nodiscard]] AlVal xct_eval_binop(XaiCfgMap c, std::string op, std::string dst, std::vector<AlVal> args) {
  const auto a = xct_opnd(c, al_nth(int64_t{0}, args));
  const auto b = xct_opnd(c, al_nth(int64_t{1}, args));
  const auto narrow = (xct_ty_width(al_map_get_or(al_get(c, "tys"), dst, "i64")) < int64_t{64});
  if (!(xct_all_p(std::vector<AlVal>{a, b}))) {
    return c;
  } else if (al_equal(op, "l.add") || al_equal(op, "l.ptr.add")) {
    if (al_truthy(narrow)) {
      return xct_def(c, dst, xct_data(std::vector<AlVal>{a, b}));
    } else {
      return xct_def(
        xct_off_alias(c, dst, al_nth(int64_t{0}, args), al_nth(int64_t{1}, args), false),
        dst,
        xct_add_nn(c, al_nth(int64_t{0}, args), a, al_nth(int64_t{1}, args), b)
      );
    }
  } else if (al_equal(op, "l.sub")) {
    if (al_truthy(narrow)) {
      return xct_def(c, dst, xct_data(std::vector<AlVal>{a, b}));
    } else {
      return xct_def(
        xct_off_alias(c, dst, al_nth(int64_t{0}, args), al_nth(int64_t{1}, args), true),
        dst,
        xct_addsub(a, b, true)
      );
    }
  } else if (al_equal(op, "l.mul")) {
    return xct_def(
      c,
      dst,
      al_if(al_truthy(narrow), [&]() { return xct_data(std::vector<AlVal>{a, b}); }, [&]() { return xct_mul(a, b); })
    );
  } else if (al_equal(op, "l.and")) {
    if (al_truthy(narrow)) {
      return xct_def(c, dst, xct_data(std::vector<AlVal>{a, b}));
    } else {
      return xct_def(
        [&]() -> AlVal {
          if (al_is_sym(al_nth(int64_t{0}, args)) &&
            (!(al_is_null(al_nth(int64_t{0}, args)))) &&
            xct_known_p(b) &&
            (xct_ko(b) == int64_t{7})) {
            return al_put(c, "cdefs", al_put(al_get(c, "cdefs"), al_cat("t7:", dst), al_str(al_nth(int64_t{0}, args))));
          } else {
            return c;
          }
        }(),
        dst,
        xct_and(a, b)
      );
    }
  } else if (al_equal(op, "l.or")) {
    return xct_def(
      c,
      dst,
      al_if(al_truthy(narrow), [&]() { return xct_data(std::vector<AlVal>{a, b}); }, [&]() { return xct_or(a, b); })
    );
  } else if (al_equal(op, "l.xor")) {
    return xct_def(
      c,
      dst,
      al_if(al_truthy(narrow), [&]() { return xct_data(std::vector<AlVal>{a, b}); }, [&]() { return xct_xor(a, b); })
    );
  } else if (al_equal(op, "l.rotr32") &&
    al_is_null(xct_imm(al_nth(int64_t{1}, args))) &&
    al_truthy(xct_s(b))) {
    return xct_def(
      xct_viol(c, al_cat(xct_where(c), ": secret variable shift count in ", op)),
      dst,
      xct_data(std::vector<AlVal>{a, b})
    );
  } else if (al_equal(op, "l.sdiv") ||
    al_equal(op, "l.udiv") ||
    al_equal(op, "l.srem") ||
    al_equal(op, "l.urem")) {
    return xct_def(
      al_if((al_truthy(xct_s(a)) || al_truthy(xct_s(b))), [&]() { return xct_viol(c, al_cat(xct_where(c), ": secret operand to variable-latency ", op)); }, [&]() { return c; }),
      dst,
      xct_data(std::vector<AlVal>{a, b})
    );
  } else {
    return xct_def(c, dst, xct_data(std::vector<AlVal>{a, b}));
  }
}

/// Comparison transfer with block-local identity (the fixnum range check (sar (shl x 3) 3) == x is decided).
[[nodiscard]] AlVal xct_eval_cmp(XaiCfgMap c, std::string op, std::string dst, std::vector<AlVal> args) {
  const auto a = xct_opnd(c, al_nth(int64_t{0}, args));
  const auto b = xct_opnd(c, al_nth(int64_t{1}, args));
  const auto va = xct_vn(c, al_nth(int64_t{0}, args));
  const auto vb = xct_vn(c, al_nth(int64_t{1}, args));
  if (!(xct_all_p(std::vector<AlVal>{a, b}))) {
    return c;
  } else {
    const auto same = ((!al_is_null(va)) && al_equal(va, vb));
    const auto c1 = al_if((al_is_sym(al_nth(int64_t{0}, args)) && (!(al_is_null(al_nth(int64_t{0}, args))))), [&]() { return al_put(c, "cdefs", al_put(al_get(c, "cdefs"), dst, al_list(al_sub(op, int64_t{2}, al_len(op)), al_str(al_nth(int64_t{0}, args)), b, va, a))); }, [&]() { return c; });
    return xct_def(
      c1,
      dst,
      xct_bool_av(
        xct_cmp_decide(al_sub(op, int64_t{2}, al_len(op)), a, b, al_truthy(same)),
        a,
        b
      )
    );
  }
}

/// Copy-like and conversion transfers (val.bits, fix.word, refine, addr, bitcast, tag, zext/sext/trunc, unary ops).
/// Sub-64-bit l.trunc, narrow l.not, narrow l.bitcast, and non-widening narrow l.zext sign-extend, so fail closed.
/// l.fix.word without tag0 lowers to and -8 (clearing low 3 bits without aliasing), and l.tag lowers as p + tg.
[[nodiscard]] AlVal xct_eval_unop(XaiCfgMap c, std::string op, std::string dst, std::vector<AlVal> args, auto cls) {
  if (al_list_empty(args)) {
    return xct_viol(c, al_cat(xct_where(c), ": malformed ", op, " (no operand)"));
  } else {
    const auto last_p = (al_equal(op, "l.zext") ||
      al_equal(op, "l.sext") ||
      al_equal(op, "l.trunc") ||
      al_equal(op, "l.bitcast"));
    const auto src_op = al_if(al_truthy(last_p), [&]() { return xct_last(args); }, [&]() { return al_head(args); });
    const auto a = xct_opnd(c, src_op);
    const auto dty = al_map_get_or(al_get(c, "tys"), dst, "i64");
    const auto dw = xct_ty_width(dty);
    const auto narrow = (dw < int64_t{64});
    if (al_is_null(a)) {
      return c;
    } else if (al_equal(op, "l.val.bits") ||
      al_equal(op, "h.refine") ||
      al_equal(op, "l.i64.to.ptr") ||
      al_equal(op, "l.ptr.to.i64")) {
      return xct_def(xct_loc_alias(c, dst, xct_vn(c, src_op), xct_vn_local_p(c, src_op)), dst, a);
    } else if (al_equal(op, "l.fix.word")) {
      if (xct_fixnum_p(a) || al_truthy(xav_air_clauses_has_attr_p(cls, "tag0"))) {
        return xct_def(xct_loc_alias(c, dst, xct_vn(c, src_op), xct_vn_local_p(c, src_op)), dst, a);
      } else {
        const auto pa = xct_po(a);
        const auto npo = al_if((al_is_int(pa) && (pa >= int64_t{0})), [&]() { return al_fx_sub(pa, (pa & int64_t{7})); }, [&]() { return nullptr; });
        const auto r = xct_mk(
          xct_s(a),
          (xct_kz(a) | int64_t{7}),
          (xct_ko(a) & int64_t{65528}),
          xct_hz(a),
          xct_fx(a),
          xct_mem_rs(a),
          nullptr
        );
        return xct_def(
          c,
          dst,
          xct_with_po(
            al_if(al_truthy(xct_nn(a)), [&]() { return xct_with_nn(r); }, [&]() { return r; }),
            npo
          )
        );
      }
    } else if (al_equal(op, "l.addr")) {
      const auto pa = xct_po(a);
      const auto npo = al_if((al_is_int(pa) && (pa >= int64_t{0})), [&]() { return al_fx_sub(pa, (pa & int64_t{7})); }, [&]() { return nullptr; });
      const auto r = xct_mk(
        xct_s(a),
        (xct_kz(a) | int64_t{7}),
        (xct_ko(a) & int64_t{65528}),
        xct_hz(a),
        xct_fx(a),
        xct_mem_rs(a),
        nullptr
      );
      return xct_def(
        c,
        dst,
        xct_with_po(
          al_if(al_truthy(xct_nn(a)), [&]() { return xct_with_nn(r); }, [&]() { return r; }),
          npo
        )
      );
    } else if (al_equal(op, "l.bitcast")) {
      const auto tw = al_if((al_is_pair(al_tail(args)) && al_is_pair(al_head(args))), [&]() { return xct_ty_width(xct_type_of(al_head(args))); }, [&]() { return int64_t{64}; });
      if (al_truthy(narrow) || (tw < int64_t{64}) || al_equal(dty, "f64") || al_equal(dty, "f32")) {
        return xct_def(c, dst, xct_data(std::vector<AlVal>{a}));
      } else {
        return xct_def(xct_loc_alias(c, dst, xct_vn(c, src_op), xct_vn_local_p(c, src_op)), dst, a);
      }
    } else if (al_equal(op, "l.tag")) {
      const auto tg = al_if((xav_list_len(args) == int64_t{2}), [&]() { return xct_imm(al_nth(int64_t{1}, args)); }, [&]() { return nullptr; });
      if (al_is_null(tg) || (tg < int64_t{1}) || (tg > int64_t{6})) {
        return xct_def(
          xct_viol(
            c,
            al_cat(xct_where(c), ": invalid l.tag immediate (expected tag in 1..6, fail closed)")
          ),
          dst,
          xct_top()
        );
      } else if ((xct_kz(a) & int64_t{7}) == int64_t{7}) {
        return xct_def(
          c,
          dst,
          xct_with_po(
            xct_mk(
              xct_s(a),
              ((xct_kz(a) & int64_t{65528}) | (tg ^ int64_t{7})),
              ((xct_ko(a) & int64_t{65528}) | tg),
              xct_hz(a),
              nullptr,
              xct_mem_rs(a),
              nullptr
            ),
            xct_po_add(xct_po(a), tg)
          )
        );
      } else {
        const auto r = xct_addsub(a, xct_const(tg), false);
        return xct_def(c, dst, xct_with_rs(r, xct_mem_rs(r), nullptr));
      }
    } else if (al_equal(op, "l.zext")) {
      const auto sw = xct_ty_width(al_map_get_or(al_get(c, "tys"), al_str(src_op), "i64"));
      return xct_def(
        c,
        dst,
        al_if((al_truthy(narrow) && (sw >= dw)), [&]() { return xct_data(std::vector<AlVal>{a}); }, [&]() { return xct_zext(a, sw); })
      );
    } else if (al_equal(op, "l.trunc")) {
      return xct_def(c, dst, xct_data(std::vector<AlVal>{a}));
    } else if (al_equal(op, "l.not")) {
      return xct_def(
        c,
        dst,
        al_if(al_truthy(narrow), [&]() { return xct_data(std::vector<AlVal>{a}); }, [&]() { return xct_not(a); })
      );
    } else {
      return xct_def(c, dst, xct_data(std::vector<AlVal>{a}));
    }
  }
}

/// l.select is the constant-time conditional move: the result joins both arms and the condition taint.
[[nodiscard]] AlVal xct_eval_select(XaiCfgMap c, std::string dst, std::vector<AlVal> args) {
  const auto cc = xct_opnd(c, al_nth(int64_t{0}, args));
  const auto a = xct_opnd(c, al_nth(int64_t{1}, args));
  const auto b = xct_opnd(c, al_nth(int64_t{2}, args));
  if (!(xct_all_p(std::vector<AlVal>{cc, a, b}))) {
    return c;
  } else if (xct_b1_decide(cc) == int64_t{1}) {
    return xct_def(c, dst, a);
  } else if (xct_b1_decide(cc) == int64_t{0}) {
    return xct_def(c, dst, b);
  } else {
    const auto j = xct_join(a, b);
    return xct_def(c, dst, xct_with_s(j, al_or(xct_s(j), [&]() -> AlVal { return xct_s(cc); })));
  }
}

/// Allocation transfer: a public size gives a fresh region per site (header taint joined region-wide and into slot 0);
/// a secret size is a sink.
[[nodiscard]] AlVal xct_eval_alloc(XaiCfgMap c, std::string op, std::string dst, std::vector<AlVal> args) {
  const auto sz = xct_opnd(c, al_nth(int64_t{0}, args));
  const auto site = al_cat(al_get(c, "fn"), "@", dst);
  if (al_is_null(sz)) {
    return c;
  } else {
    const auto c1 = al_if(al_truthy(xct_s(sz)), [&]() { return xct_viol(c, al_cat(xct_where(c), ": secret allocation size in ", op)); }, [&]() { return c; });
    if (al_equal(op, "l.alloc.fill")) {
      return xct_eval_alloc_fill(c1, dst, site, args);
    } else {
      const auto hdr = xct_opnd(c1, al_nth(int64_t{1}, args));
      if (al_is_null(hdr)) {
        return c1;
      } else {
        return xct_def(
          xct_fld_put(
            xct_fld_init(
              xct_rg_put(c1, site, xct_store_taint(c1, hdr), nullptr, nullptr, "obj"),
              site,
              {}
            ),
            site,
            int64_t{0},
            hdr
          ),
          dst,
          xct_with_po(
            xct_mk(
              nullptr,
              int64_t{7},
              int64_t{0},
              nullptr,
              nullptr,
              al_put(AlMap{}, site, true),
              nullptr
            ),
            int64_t{0}
          )
        );
      }
    }
  }
}

/// l.alloc.fill N HDR v: the header word carries HDR's taint and every content word holds v.
[[nodiscard]] XaiCfgMap xct_eval_alloc_fill(XaiCfgMap c, std::string dst, std::string site, std::vector<AlVal> args) {
  const auto hdr = xct_opnd(c, al_nth(int64_t{1}, args));
  const auto v = xct_opnd(c, al_nth(int64_t{2}, args));
  if (!(xct_all_p(std::vector<AlVal>{hdr, v}))) {
    return c;
  } else {
    return xct_def(
      xct_rg_put(c, site, xct_s(hdr), xct_store_taint(c, v), nullptr, "obj"),
      dst,
      xct_with_po(
        xct_mk(
          nullptr,
          int64_t{7},
          int64_t{0},
          nullptr,
          nullptr,
          al_put(AlMap{}, site, true),
          nullptr
        ),
        int64_t{0}
      )
    );
  }
}

/// Floating-point and conversion ops: data flow on public operands, a sink on secret ones (variable latency).
[[nodiscard]] AlVal xct_eval_float(XaiCfgMap c, std::string op, std::vector<AlVal> dsts, std::vector<AlVal> args) {
  const auto avs = xct_opnds(
    c,
    xav_list_fold(
      [=](std::vector<AlVal> acc, auto x) -> std::vector<AlVal> {
        if (al_is_pair(x) && al_equal(xav_air_id(al_head(x)), "type")) {
          return acc;
        } else {
          return al_cons(x, acc);
        }
      },
      nullptr,
      args
    )
  );
  if (!xct_all_p(avs)) {
    return c;
  } else {
    const auto r = xct_data(avs);
    return xct_def_dsts(
      al_if(al_truthy(xct_s(r)), [&]() { return xct_viol(c, al_cat(xct_where(c), ": secret operand to floating-point ", op)); }, [&]() { return c; }),
      dsts,
      r
    );
  }
}

/// Op-name predicates used by the instruction dispatcher.
[[nodiscard]] bool xct_load_op_p(std::string op) {
  return (al_equal(op, "l.load") ||
    al_equal(op, "l.loadx") ||
    al_equal(op, "l.load.imm") ||
    al_equal(op, "l.load.vol") ||
    al_equal(op, "l.load.acq") ||
    al_equal(op, "l.load.sc"));
}

/// Store ops handled by xct-eval-store.
[[nodiscard]] bool xct_store_op_p(std::string op) {
  return (al_equal(op, "l.store") ||
    al_equal(op, "l.storex") ||
    al_equal(op, "l.store.wb") ||
    al_equal(op, "l.store.rel") ||
    al_equal(op, "l.store.sc"));
}

/// Comparison ops handled by xct-eval-cmp.
[[nodiscard]] bool xct_cmp_op_p(std::string op) {
  return (al_equal(op, "l.eq") ||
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

/// Floating-point ops handled by xct-eval-float.
[[nodiscard]] bool xct_float_op_p(std::string op) {
  return (al_equal(op, "l.fadd") ||
    al_equal(op, "l.fsub") ||
    al_equal(op, "l.fmul") ||
    al_equal(op, "l.fdiv") ||
    al_equal(op, "l.fsqrt") ||
    al_equal(op, "l.ffloor") ||
    al_equal(op, "l.fceil") ||
    al_equal(op, "l.ftrunc") ||
    al_equal(op, "l.fma") ||
    al_equal(op, "l.fmsub") ||
    al_equal(op, "l.fmin") ||
    al_equal(op, "l.fmax") ||
    al_equal(op, "l.fcmp") ||
    al_equal(op, "l.cvt.i64.f64") ||
    al_equal(op, "l.cvt.f64.i64") ||
    al_equal(op, "l.cvt.f32.f64") ||
    al_equal(op, "l.cvt.f64.f32"));
}

/// Data-flow-only unary ops handled by xct-eval-unop.
[[nodiscard]] bool xct_unop_p(std::string op) {
  return (al_equal(op, "l.val.bits") ||
    al_equal(op, "l.fix.word") ||
    al_equal(op, "h.refine") ||
    al_equal(op, "l.addr") ||
    al_equal(op, "l.bitcast") ||
    al_equal(op, "l.i64.to.ptr") ||
    al_equal(op, "l.ptr.to.i64") ||
    al_equal(op, "l.tag") ||
    al_equal(op, "l.zext") ||
    al_equal(op, "l.sext") ||
    al_equal(op, "l.trunc") ||
    al_equal(op, "l.not") ||
    al_equal(op, "l.neg") ||
    al_equal(op, "l.popcnt") ||
    al_equal(op, "l.clz") ||
    al_equal(op, "l.ctz") ||
    al_equal(op, "l.bswap"));
}

/// Binary ops handled by xct-eval-binop.
[[nodiscard]] bool xct_binop_p(std::string op) {
  return (al_equal(op, "l.add") ||
    al_equal(op, "l.sub") ||
    al_equal(op, "l.mul") ||
    al_equal(op, "l.and") ||
    al_equal(op, "l.or") ||
    al_equal(op, "l.xor") ||
    al_equal(op, "l.sdiv") ||
    al_equal(op, "l.udiv") ||
    al_equal(op, "l.srem") ||
    al_equal(op, "l.urem") ||
    al_equal(op, "l.mulh") ||
    al_equal(op, "l.umulh") ||
    al_equal(op, "l.rotr32") ||
    al_equal(op, "l.ptr.add") ||
    al_equal(op, "l.add.ovf") ||
    al_equal(op, "l.sub.ovf") ||
    al_equal(op, "l.mul.ovf") ||
    al_equal(op, "l.add.c") ||
    al_equal(op, "l.sub.c"));
}

/// h.const transfer: a fixnum literal n is the public tagged word 8n (a public tagged fixnum with unknown high bits
/// when 8n leaves the 61-bit range), a BigInt literal is a public pointer of unknown tag, and data/symbols/t/nil are
/// public pointers into constant data.
[[nodiscard]] AlVal xct_eval_hconst(XaiCfgMap c, std::string dst, std::vector<AlVal> args) {
  const auto x = al_head(args);
  return xct_def(
    c,
    dst,
    [&]() -> AlVal {
      if (al_is_pair(x) && al_equal(xav_air_id(al_head(x)), "i")) {
        return xct_hconst_int(al_nth(int64_t{1}, x));
      } else if (al_is_pair(x) && al_equal(xav_air_id(al_head(x)), "str")) {
        return xct_ptr_av("cstr", "str");
      } else {
        return xct_ptr_av("const", "obj");
      }
    }()
  );
}

/// Abstract value of the h.const integer literal n (the tagged word 8n of a fixnum, else a BigInt pointer).
[[nodiscard]] AlVal xct_hconst_int(auto n) {
  if (!xct_fix_p(n)) {
    return xct_ptr_av("const", "obj");
  } else if (xct_fix_p((n * int64_t{8}))) {
    return xct_const((n * int64_t{8}));
  } else {
    return xct_mk(nullptr, int64_t{7}, int64_t{0}, nullptr, nullptr, nullptr, nullptr);
  }
}

/// Evaluate one parsed AIR-L instruction (list dsts op args clauses); unmodeled ops fail closed.
[[nodiscard]] XaiCfgMap xct_eval_inst(XaiCfgMap c, auto ins) {
  const auto dsts = al_nth(int64_t{0}, ins);
  const auto op = al_nth(int64_t{1}, ins);
  const auto args = al_nth(int64_t{2}, ins);
  const auto dst = al_if(al_is_null(dsts), [&]() { return ""; }, [&]() { return al_head(al_head(dsts)); });
  const auto c_2 = al_if(al_is_null(dsts), [&]() { return c; }, [&]() { return al_put(c, "tys", al_put(al_get(c, "tys"), dst, al_tail(al_head(dsts)))); });
  if (al_equal(op, "h.const")) {
    return xct_eval_hconst(c_2, dst, args);
  } else if (xct_load_op_p(op)) {
    return xct_eval_load(c_2, op, dsts, args);
  } else if (xct_store_op_p(op)) {
    return xct_eval_store(c_2, op, args);
  } else if (al_equal(op, "l.shl") || al_equal(op, "l.shr") || al_equal(op, "l.sar")) {
    return xct_eval_shift(c_2, op, dst, args);
  } else if (xct_binop_p(op)) {
    if (xav_list_len(dsts) > int64_t{1}) {
      return xct_eval_multi(c_2, op, dsts, args);
    } else {
      return xct_eval_binop(c_2, op, dst, args);
    }
  } else if (xct_cmp_op_p(op)) {
    return xct_eval_cmp(c_2, op, dst, args);
  } else if (xct_unop_p(op)) {
    return xct_eval_unop(c_2, op, dst, args, al_nth(int64_t{3}, ins));
  } else if (al_equal(op, "l.select")) {
    return xct_eval_select(c_2, dst, args);
  } else if (al_equal(op, "l.alloc") || al_equal(op, "l.alloc.fill")) {
    return xct_eval_alloc(c_2, op, dst, args);
  } else if (al_equal(op, "l.alloca")) {
    return xct_eval_alloca(c_2, dst, args);
  } else if (al_equal(op, "v.load")) {
    return xct_eval_vload(c_2, dsts, args);
  } else if (al_equal(op, "v.store")) {
    return xct_eval_vstore(c_2, args);
  } else if (al_equal(op, "call.ext.raw")) {
    return xct_eval_ext_raw(c_2, dsts, args);
  } else if (xct_float_op_p(op)) {
    return xct_eval_float(c_2, op, dsts, args);
  } else if (al_equal(op, "l.tc.load")) {
    return xct_def_dsts(
      c_2,
      dsts,
      al_if(al_truthy(al_get(c_2, "unkst")), [&]() { return xct_top(); }, [&]() { return xct_pub(); })
    );
  } else if (al_equal(op, "l.cycles") || al_equal(op, "l.cpu.has")) {
    return xct_def_dsts(c_2, dsts, xct_pub());
  } else if (al_equal(op, "l.fence") || al_equal(op, "l.spin-hint")) {
    return c_2;
  } else if (al_equal(op, "l.tc.store")) {
    return xct_eval_tcstore(c_2, args);
  } else if (al_equal(op, "l.memcpy") || al_equal(op, "l.memset")) {
    return xct_eval_mem(c_2, op, args);
  } else if (al_equal(op, "l.sym.addr")) {
    return xct_def(c_2, dst, xct_ptr_av(al_cat("g:", al_str(xct_sym_name(al_head(args)))), "obj"));
  } else if (al_equal(op, "call") || al_equal(op, "call.rt")) {
    return xct_eval_call(c_2, op, dsts, args);
  } else {
    return xct_viol(c_2, al_cat(xct_where(c_2), ": unmodeled AIR-L opcode ", op, " (fail closed)"));
  }
}

/// True when multiplying signed 61-bit fixnum a by small non-negative constant b (0..8) cannot overflow signed i64.
[[nodiscard]] bool xct_fix_mul_no_ovf_p(auto a, auto b) {
  return (al_truthy(xct_fx(a)) &&
    xct_known_p(b) &&
    (xct_ko(b) >= int64_t{0}) &&
    (xct_ko(b) <= int64_t{8}));
}

/// Multi-destination arithmetic (overflow/carry pairs): l.mul.ovf of a proven fixnum by 0..8 cannot overflow signed i64
/// (the RT-4 i64-vec lane tag check `l.mul.ovf lane 8`), so its overflow flag is public 0; other pairs join taint.
[[nodiscard]] AlVal xct_eval_multi(XaiCfgMap c, std::string op, std::vector<AlVal> dsts, std::vector<AlVal> args) {
  const auto avs = xct_opnds(c, args);
  if (!xct_all_p(avs)) {
    return c;
  } else if (al_equal(op, "l.mul.ovf") &&
    (xav_list_len(dsts) == int64_t{2}) &&
    (xav_list_len(avs) == int64_t{2}) &&
    (xct_fix_mul_no_ovf_p(al_nth(int64_t{0}, avs), al_nth(int64_t{1}, avs)) ||
      xct_fix_mul_no_ovf_p(al_nth(int64_t{1}, avs), al_nth(int64_t{0}, avs)))) {
    const auto a = al_nth(int64_t{0}, avs);
    const auto b = al_nth(int64_t{1}, avs);
    const auto prod = [&]() -> AlVal {
      if (xct_known_p(b) && (xct_ko(b) == int64_t{8})) {
        return xct_shl_k(a, int64_t{3});
      } else if (xct_known_p(a) && (xct_ko(a) == int64_t{8})) {
        return xct_shl_k(b, int64_t{3});
      } else {
        return xct_mul(a, b);
      }
    }();
    const auto c1 = xct_def(c, al_head(al_nth(int64_t{0}, dsts)), prod);
    return xct_def(c1, al_head(al_nth(int64_t{1}, dsts)), xct_const(int64_t{0}));
  } else {
    return xct_def_dsts(c, dsts, xct_data(avs));
  }
}

/// A secret store (or pointer to secret data) into the thread control block would make later runtime decisions secret: fail closed.
[[nodiscard]] AlVal xct_eval_tcstore(XaiCfgMap c, std::vector<AlVal> args) {
  const auto v = xct_opnd(c, xct_last(args));
  if ((!al_is_null(v)) && xct_store_taint(c, v)) {
    return xct_viol(c, al_cat(xct_where(c), ": secret store into the thread control block"));
  } else {
    return c;
  }
}

/// memcpy/memset: a secret length or pointer is a sink; contents flow into the destination regions.
[[nodiscard]] AlVal xct_eval_mem(XaiCfgMap c, std::string op, std::vector<AlVal> args) {
  const auto d = xct_opnd(c, al_nth(int64_t{0}, args));
  const auto sv = xct_opnd(c, al_nth(int64_t{1}, args));
  const auto n = xct_opnd(c, al_nth(int64_t{2}, args));
  if (!(xct_all_p(std::vector<AlVal>{d, sv, n}))) {
    return c;
  } else {
    const auto c1 = [&]() -> AlVal {
      if (al_truthy(xct_s(d)) ||
        al_truthy(xct_s(n)) ||
        (al_equal(op, "l.memcpy") && al_truthy(xct_s(sv)))) {
        return xct_viol(c, al_cat(xct_where(c), ": secret pointer or length in ", op));
      } else {
        return c;
      }
    }();
    const auto s = [&]() -> AlVal {
      if (al_equal(op, "l.memcpy")) {
        const auto [rs, rfx] = xct_rg_read_loop(c1, xct_base_ids(sv), nullptr, nullptr, true);
        return rs;
      } else {
        return xct_s(sv);
      }
    }();
    return xct_rg_write_loop(c1, xct_base_ids(d), nullptr, s, nullptr);
  }
}

/// Name string of a (sym NAME) operand, or nil.
[[nodiscard]] AlVal xct_sym_name(auto x) {
  if (al_is_pair(x) && al_equal(xav_air_id(al_head(x)), "sym") && al_is_pair(al_tail(x))) {
    return xav_air_id(al_nth(int64_t{1}, x));
  } else {
    return nullptr;
  }
}

/// Call transfer: module functions are analyzed in context, runtime helpers use audited summaries; returns c.
[[nodiscard]] AlVal xct_eval_call(XaiCfgMap c, std::string op, std::vector<AlVal> dsts, std::vector<AlVal> args) {
  const auto [c2, r] = xct_do_call(
    c,
    op,
    args,
    (al_list_empty(dsts) ? al_str("") : al_str(al_head(al_head(dsts))))
  );
  return xct_def_dsts(c2, dsts, r);
}

/// Shared call logic for call/call.rt/tailcall/tailcall.rt: (values c result) with result nil when it never returns.
/// A helper without a CT summary may still write public values through any pointer it reaches (an argument, or one
/// stored in memory, such as `rt_b_vec_set`), so it drops every field slot: no exact slot value outlives the call.
[[nodiscard]] std::tuple<AlVal, AlVal> xct_do_call(XaiCfgMap c, std::string op, std::vector<AlVal> args, std::string dst) {
  const auto name = xct_sym_name(al_head(args));
  const auto avs = xct_opnds(c, al_tail(args));
  const auto where = xct_where(c);
  if (!xct_all_p(avs)) {
    return std::make_tuple(c, nullptr);
  } else if (al_is_null(name)) {
    return std::make_tuple(xct_viol(c, al_cat(where, ": indirect call (unaudited control transfer)")), xct_top());
  } else if ((al_equal(op, "call") ||
      al_equal(op, "tailcall") ||
      (al_truthy(al_get(c, "rt-mode")) &&
        (al_equal(op, "call.rt") || al_equal(op, "tailcall.rt")))) &&
    al_has(al_get(c, "fns"), name)) {
    return xct_call_fn(c, name, avs);
  } else if (al_equal(name, "rt_x64_wr_slow")) {
    return std::make_tuple(xct_viol(
      c,
      al_cat(where, ": direct AIR call to MIR-only private leaf rt_x64_wr_slow (fail closed)")
    ), xct_top());
  } else {
    const auto [c2, r, handled] = xct_rt_apply(c, name, avs, al_cat(al_get(c, "fn"), "@", dst), where);
    if (al_truthy(handled)) {
      return std::make_tuple(c2, r);
    } else if (al_truthy(xav_list_any_p(
      [=](auto v) -> bool {
        return xct_reach_secret_p(c2, v);
      },
      avs
    ))) {
      return std::make_tuple(xct_viol(
        c2,
        al_cat(where, ": call to non-CT-summarized function ", name, " with secret input")
      ), r);
    } else {
      return std::make_tuple(xav_list_fold(
        [=](XaiCfgMap acc, std::string id) -> XaiCfgMap {
          return xct_fld_kill(acc, id);
        },
        c2,
        al_map_keys(al_get(c2, "fld"))
      ), r);
    }
  }
}

/// Bind block parameters of bname to the edge arguments and mark the block reached (skipped while an argument is
/// not yet computed). A branch fact about a target parameter (a loop header testing its own parameter) describes the
/// value being replaced, so it is dropped: only xct-param-nn, judged on the outgoing argument, reaches the parameter.
[[nodiscard]] XaiCfgMap xct_edge(XaiCfgMap c, std::string bname, std::vector<AlVal> argforms, std::vector<AlVal> extra) {
  const auto b = al_get(al_at_c<3>(al_get(c, "pf")), bname);
  const auto avs = xct_opnds(c, argforms);
  if (al_is_null(b)) {
    return xct_viol(c, al_cat(xct_where(c), ": edge to unknown block ", bname));
  } else if (!xct_all_p(avs)) {
    return c;
  } else if (!(xav_list_len(avs) == xav_list_len(al_at_c<1>(b)))) {
    return xct_viol(c, al_cat(xct_where(c), ": block argument count mismatch for ", bname));
  } else {
    const auto ps = xav_list_fold(
      [=](XctAmap acc, auto p) -> XctAmap {
        return al_put(acc, p, true);
      },
      AlMap{},
      al_at_c<1>(b)
    );
    const auto cx = al_put(c, "facts", xav_list_fold(
      [=](XctAmap acc, auto n) -> XctAmap {
        return al_put(acc, n, true);
      },
      al_get(c, "facts"),
      extra
    ));
    const auto nn = xct_param_nn(cx, al_at_c<1>(b), argforms, avs, {});
    const auto ex = xav_list_fold(
      [=](std::vector<AlVal> acc, std::string k) -> std::vector<AlVal> {
        if (xct_fact_redef_p(ps, k)) {
          return acc;
        } else {
          return al_cons(k, acc);
        }
      },
      nullptr,
      extra
    );
    const auto c1 = xct_bind_params(xct_edge_facts(c, bname, al_append(ex, nn), ps), al_at_c<1>(b), avs);
    const auto reach = al_get(c1, "reach");
    if (al_has(reach, bname)) {
      return c1;
    } else {
      return al_put(al_put(c1, "reach", al_put(reach, bname, true)), "chg", true);
    }
  }
}

/// Target parameters whose edge argument is proven non-negative (by value, fact or bracketing offsets).
[[nodiscard]] std::vector<AlVal> xct_param_nn(XaiCfgMap c, std::vector<AlVal> ps, std::vector<AlVal> args, std::vector<AlVal> avs, std::vector<AlVal> acc) {
  if (al_list_empty(ps) || al_list_empty(args)) {
    return acc;
  } else {
    return xct_param_nn(
      c,
      al_tail(ps),
      al_tail(args),
      al_tail(avs),
      al_if(xct_idx_nn_p(c, al_head(args), al_head(avs)), [&]() { return al_cons(al_head(ps), acc); }, [&]() { return acc; })
    );
  }
}

/// Flow the current block's non-negativity facts, minus facts about the target's parameters ps (they are rebound), plus
/// the edge's extra facts into target bname: the target's entry facts are the intersection over all incoming edges
/// (absent = not yet reached).
[[nodiscard]] XaiCfgMap xct_edge_facts(XaiCfgMap c, std::string bname, std::vector<AlVal> extra, XctAmap ps) {
  const auto kept = xav_list_fold(
    [=](XctAmap acc, std::string k) -> XctAmap {
      if (xct_fact_redef_p(ps, k)) {
        return acc;
      } else {
        return al_put(acc, k, true);
      }
    },
    AlMap{},
    al_map_keys(al_get(c, "facts"))
  );
  const auto out = xav_list_fold(
    [=](XctAmap acc, auto n) -> XctAmap {
      return al_put(acc, n, true);
    },
    kept,
    extra
  );
  const auto old = al_get(al_get(c, "bfacts"), bname);
  const auto nf = [&]() -> AlVal {
    if (al_is_null(old)) {
      return out;
    } else {
      return xav_list_fold(
        [=](XctAmap acc, auto k) -> XctAmap {
          if (al_has(out, k)) {
            return al_put(acc, k, true);
          } else {
            return acc;
          }
        },
        AlMap{},
        al_map_keys(old)
      );
    }
  }();
  if ((!al_is_null(old)) && (xav_list_len(al_map_keys(old)) == xav_list_len(al_map_keys(nf)))) {
    return c;
  } else {
    return al_put(al_put(c, "bfacts", al_put(al_get(c, "bfacts"), bname, nf)), "chg", true);
  }
}

/// Join each argument into its block parameter.
[[nodiscard]] XaiCfgMap xct_bind_params(XaiCfgMap c, std::vector<AlVal> ps, std::vector<AlVal> avs) {
  if (al_list_empty(ps)) {
    return c;
  } else {
    return xct_bind_params(xct_def(c, al_head(ps), al_head(avs)), al_tail(ps), al_tail(avs));
  }
}

/// True when block bname only materializes constants and returns them (directly or via jumps, depth-bounded):
/// a secret branch into such tails only selects the declassified return value.
[[nodiscard]] bool xct_result_tail_p(XaiCfgMap c, std::string bname, int64_t depth) {
  const auto b = al_get(al_at_c<3>(al_get(c, "pf")), bname);
  return ((!al_is_null(b)) &&
    (depth < int64_t{4}) &&
    al_truthy(xav_list_all_p(
      [=](auto ins) -> bool {
        return al_equal(al_nth(int64_t{1}, ins), "h.const");
      },
      al_at_c<2>(b)
    )) &&
    al_truthy([&]() -> AlVal {
      const auto tm = al_at_c<3>(b);
      if (al_equal(al_nth(int64_t{1}, tm), "ret")) {
        return true;
      } else if (al_equal(al_nth(int64_t{1}, tm), "jump")) {
        return xct_result_tail_p(
          c,
          xav_air_id(al_head(al_nth(int64_t{2}, tm))),
          al_fx_add(depth, int64_t{1})
        );
      } else {
        return nullptr;
      }
    }()));
}

/// br terminator: a known condition prunes the dead edge; an unknown secret condition is a sink unless the function's
/// result is declassified and both targets are pure result-selection tails.
[[nodiscard]] XaiCfgMap xct_eval_br(XaiCfgMap c, std::vector<AlVal> args) {
  const auto cv = xct_opnd(c, al_nth(int64_t{0}, args));
  const auto [ok1, r1, e1] = xav_air_parse_blk_ref(al_nth(int64_t{1}, args));
  const auto [ok2, r2, e2] = xav_air_parse_blk_ref(al_nth(int64_t{2}, args));
  if (al_is_null(ok1) || al_is_null(ok2)) {
    return xct_viol(c, al_cat(xct_where(c), ": malformed br"));
  } else if (al_is_null(cv)) {
    return c;
  } else {
    const auto d = xct_b1_decide(cv);
    const auto sel = (xct_declass_p(c, al_narrow<std::string>(al_get(c, "fn"))) &&
      xct_result_tail_p(c, al_head(r1), int64_t{0}) &&
      xct_result_tail_p(c, al_head(r2), int64_t{0}));
    const auto c1 = [&]() -> AlVal {
      if ((d < int64_t{0}) && al_truthy(xct_s(cv)) && (!al_truthy(sel))) {
        return xct_viol(
          c,
          al_cat(xct_where(c), ": secret branch condition (br ", al_str(al_nth(int64_t{0}, args)), ")")
        );
      } else {
        return c;
      }
    }();
    const auto fs = xct_br_facts(c, al_nth(int64_t{0}, args));
    const auto c2 = al_if((d == int64_t{0}), [&]() { return c1; }, [&]() { return xct_edge(c1, al_head(r1), al_tail(r1), al_head(fs)); });
    if (d == int64_t{1}) {
      return c2;
    } else {
      return xct_edge(c2, al_head(r2), al_tail(r2), al_tail(fs));
    }
  }
}

/// Extra "ub:" facts back-propagated from a block-local non-wrapping 64-bit shift y = x << 3 when y <= K < 2^16:
/// 0 <= x < 2^60 implies 0 <= 8*x = y < 2^16, so 0 <= x < 2^13 < 2^16.
[[nodiscard]] std::vector<AlVal> xct_sh3_ub_facts(XaiCfgMap c, std::string nm, auto va) {
  const auto cdefs = al_get(c, "cdefs");
  const auto sh = al_or(
    al_get(cdefs, al_cat("sh3u:", nm)),
    [&]() -> AlVal {
      return al_if(al_is_null(va), [&]() { return nullptr; }, [&]() { return al_get(cdefs, al_cat("sh3u:", va)); });
    }
  );
  if (al_is_null(sh)) {
    return {};
  } else {
    const auto xnm = al_nth(int64_t{0}, sh);
    const auto xvn = al_nth(int64_t{1}, sh);
    const auto ov = xct_tag0_refine(c, xnm, al_get(al_get(c, "vals"), xnm));
    if ((!al_is_null(ov)) &&
      (!al_truthy(xct_s(ov))) &&
      xct_scalar_p(ov) &&
      al_truthy(xct_nn(ov)) &&
      al_truthy(xct_fx(ov))) {
      if ((!al_is_null(xvn)) && (!(al_equal(xvn, xnm)))) {
        const auto vv = xct_tag0_refine(c, xvn, al_get(al_get(c, "vals"), xvn));
        if (al_is_null(vv) ||
          ((!al_truthy(xct_s(vv))) &&
            xct_scalar_p(vv) &&
            al_truthy(xct_nn(vv)) &&
            al_truthy(xct_fx(vv)))) {
          return std::vector<AlVal>{al_cat("ub:", xnm), al_cat("ub:", xvn)};
        } else {
          return std::vector<AlVal>{al_cat("ub:", xnm)};
        }
      } else {
        return std::vector<AlVal>{al_cat("ub:", xnm)};
      }
    } else {
      return {};
    }
  }
}

/// Facts a br on a compare establishes: (then-names . else-names). x <u n or x <=u n with n non-negative proves x
/// non-negative on the edge where the comparison holds; a signed public pure-scalar compare x < K or x <= K (or the
/// failing edge of x >= K or x > K) against a public scalar K in [0, 2^16) records "ub:x" (plus "ub:orig" when x is a
/// block-local non-wrapping 64-bit orig << 3) and the other edge proves x non-negative; the true edge of a tag test
/// t == 0 with t = (l.and x (i 7)) in the same block records "t0:x" (x is a tagged fixnum word there).
[[nodiscard]] std::pair<std::vector<AlVal>, std::vector<AlVal>> xct_br_facts(XaiCfgMap c, auto cond_x) {
  const auto d = al_if((al_is_sym(cond_x) && (!al_is_null(cond_x)) && al_has(al_get(c, "bdefs"), al_str(cond_x))), [&]() { return al_get(al_get(c, "cdefs"), al_str(cond_x)); }, [&]() { return nullptr; });
  if (al_is_null(d)) {
    return std::pair<std::vector<AlVal>, std::vector<AlVal>>{nullptr, nullptr};
  } else {
    const auto nm = al_nth(int64_t{1}, d);
    const auto b = al_nth(int64_t{2}, d);
    const auto va = al_nth(int64_t{3}, d);
    const auto a = al_nth(int64_t{4}, d);
    const auto both = [=](std::string pfx) -> std::vector<AlVal> {
      if ((!al_is_null(va)) && (!(al_equal(va, nm)))) {
        return std::vector<AlVal>{al_cat(pfx, nm), al_cat(pfx, va)};
      } else {
        return std::vector<AlVal>{al_cat(pfx, nm)};
      }
    };
    const auto ubs = [=]() -> std::vector<AlVal> {
      return al_append(both("ub:"), xct_sh3_ub_facts(c, nm, va));
    };
    const auto ufx = [=]() -> std::vector<AlVal> {
      if ((!al_truthy(xct_s(b))) &&
        xct_scalar_p(b) &&
        al_truthy(xct_fx(b)) &&
        (!al_truthy(xct_s(a))) &&
        xct_scalar_p(a)) {
        return al_append(both(""), both("fx:"));
      } else {
        return both("");
      }
    };
    if (al_equal(al_head(d), "eq") &&
      xct_known_p(b) &&
      (xct_ko(b) == int64_t{0}) &&
      al_has(al_get(c, "cdefs"), al_cat("t7:", nm))) {
      return std::pair<std::vector<AlVal>, std::vector<AlVal>>{al_list(al_cat("t0:", al_get(al_get(c, "cdefs"), al_cat("t7:", nm)))), nullptr};
    } else if (!al_truthy(xct_nn(b))) {
      return std::pair<std::vector<AlVal>, std::vector<AlVal>>{nullptr, nullptr};
    } else if (al_equal(al_head(d), "ult") || al_equal(al_head(d), "ule")) {
      return std::pair<std::vector<AlVal>, std::vector<AlVal>>{ufx(), nullptr};
    } else if (al_equal(al_head(d), "uge") || al_equal(al_head(d), "ugt")) {
      return std::pair<std::vector<AlVal>, std::vector<AlVal>>{nullptr, ufx()};
    } else if (!((xct_known_p(b) || al_truthy(xct_hz(b))) &&
      (!al_truthy(xct_s(b))) &&
      xct_scalar_p(b) &&
      (!al_truthy(xct_s(a))) &&
      xct_scalar_p(a))) {
      return std::pair<std::vector<AlVal>, std::vector<AlVal>>{nullptr, nullptr};
    } else if (al_equal(al_head(d), "lt") || al_equal(al_head(d), "le")) {
      return std::pair<std::vector<AlVal>, std::vector<AlVal>>{ubs(), both("")};
    } else if (al_equal(al_head(d), "ge") || al_equal(al_head(d), "gt")) {
      return std::pair<std::vector<AlVal>, std::vector<AlVal>>{both(""), ubs()};
    } else {
      return std::pair<std::vector<AlVal>, std::vector<AlVal>>{nullptr, nullptr};
    }
  }
}

/// switch terminator: a secret scrutinee is a sink (jump table index); every arm is reachable.
[[nodiscard]] XaiCfgMap xct_eval_switch(XaiCfgMap c, auto term) {
  const auto v = xct_opnd(c, al_nth(int64_t{0}, al_nth(int64_t{2}, term)));
  const auto [ok, tgts, vs, err] = xav_air_term_info(term);
  if (al_is_null(ok)) {
    return xct_viol(c, al_cat(xct_where(c), ": malformed switch: ", err));
  } else if (al_is_null(v)) {
    return c;
  } else {
    return xav_list_fold(
      [=](XaiCfgMap acc, auto tg) -> XaiCfgMap {
        return xct_edge(acc, al_head(tg), al_tail(tg), {});
      },
      al_if(al_truthy(xct_s(v)), [&]() { return xct_viol(c, al_cat(xct_where(c), ": secret switch scrutinee (jump table index)")); }, [&]() { return c; }),
      tgts
    );
  }
}

/// Join a returned value into the function result.
[[nodiscard]] XaiCfgMap xct_add_ret(XaiCfgMap c, auto r) {
  if (al_is_null(r)) {
    return c;
  } else {
    const auto old = al_get(c, "ret");
    const auto nv = xct_join(old, r);
    if ((!al_is_null(old)) && xct_same_p(old, nv)) {
      return c;
    } else {
      return al_put(al_put(c, "ret", nv), "chg", true);
    }
  }
}

/// Evaluate a block terminator.
[[nodiscard]] XaiCfgMap xct_eval_term(XaiCfgMap c, auto term) {
  const auto op = al_nth(int64_t{1}, term);
  const auto args = al_nth(int64_t{2}, term);
  if (al_equal(op, "jump")) {
    return xct_edge(c, xav_air_id(al_head(args)), al_tail(args), {});
  } else if (al_equal(op, "br")) {
    return xct_eval_br(c, args);
  } else if (al_equal(op, "switch")) {
    return xct_eval_switch(c, term);
  } else if (al_equal(op, "ret")) {
    const auto avs = xct_opnds(c, args);
    if (xct_all_p(avs)) {
      return xct_add_ret(
        c,
        [&]() -> AlVal {
          if (al_list_empty(avs)) {
            return xct_const(int64_t{0});
          } else {
            return xav_list_fold(
              [=](auto acc, auto v) -> AlVal {
                return xct_join(acc, v);
              },
              nullptr,
              avs
            );
          }
        }()
      );
    } else {
      return c;
    }
  } else if (al_equal(op, "tailcall") || al_equal(op, "tailcall.rt")) {
    const auto [c2, r] = xct_do_call(
      c,
      (al_equal(op, "tailcall") ? al_str("call") : al_str("call.rt")),
      args,
      "tail"
    );
    return xct_add_ret(c2, r);
  } else if (al_equal(op, "trap")) {
    if (al_truthy(xav_list_any_p(
      [=](auto v) -> bool {
        return ((!al_is_null(v)) && al_truthy(xct_s(v)));
      },
      xct_opnds(c, al_tail(args))
    ))) {
      return xct_viol(c, al_cat(xct_where(c), ": secret payload passed to trap"));
    } else {
      return c;
    }
  } else if (al_equal(op, "unreachable")) {
    return c;
  } else {
    return xct_viol(c, al_cat(xct_where(c), ": unmodeled terminator ", op, " (fail closed)"));
  }
}

/// True when fact key k ("x", "ub:x", "t0:x", "fx:x", optionally with an "@+k" offset) is about a value defs redefines.
[[nodiscard]] bool xct_fact_redef_p(XctAmap defs, std::string k) {
  const auto k1 = [&]() -> AlVal {
    if (al_truthy(xav_str_starts_with_p(k, "ub:")) ||
      al_truthy(xav_str_starts_with_p(k, "t0:")) ||
      al_truthy(xav_str_starts_with_p(k, "fx:"))) {
      return al_sub(k, int64_t{3}, al_len(k));
    } else {
      return k;
    }
  }();
  const auto at_i = al_string_find(k1, "@+", int64_t{0});
  return (al_has(defs, k) ||
    al_has(defs, k1) ||
    ((at_i >= int64_t{0}) && al_has(defs, al_sub(k1, int64_t{0}, at_i))));
}

/// Evaluate one block: instructions in order with the entry facts minus facts about values the block redefines
/// (including "x@+k" offsets of them), then the terminator. Identities are SSA facts, so they persist across blocks.
[[nodiscard]] XaiCfgMap xct_run_block(XaiCfgMap c, auto b) {
  const auto defs = xav_list_fold(
    [=](XctAmap acc, auto ins) -> XctAmap {
      return xav_list_fold(
        [=](XctAmap a2, auto d) -> XctAmap {
          return al_put(a2, al_head(d), true);
        },
        acc,
        al_nth(int64_t{0}, ins)
      );
    },
    AlMap{},
    al_at_c<2>(b)
  );
  const auto inf = al_map_get_or(al_get(c, "bfacts"), al_at_c<0>(b), AlMap{});
  const auto facts = xav_list_fold(
    [=](XctAmap acc, std::string k) -> XctAmap {
      if (xct_fact_redef_p(defs, k)) {
        return acc;
      } else {
        return al_put(acc, k, true);
      }
    },
    AlMap{},
    al_map_keys(inf)
  );
  const auto c1 = al_put(al_put(al_put(al_put(c, "blk", al_at_c<0>(b)), "bdefs", defs), "facts", facts), "cdefs", AlMap{});
  return xct_eval_term(
    xav_list_fold(
      [=](XaiCfgMap acc, auto ins) -> XaiCfgMap {
        return xct_eval_inst(acc, ins);
      },
      c1,
      al_at_c<2>(b)
    ),
    al_at_c<3>(b)
  );
}

/// One round-robin pass over the reached blocks; a store change also counts as a change.
[[nodiscard]] XaiCfgMap xct_pass(XaiCfgMap c) {
  const auto sv = al_map_get_or(c, "sver", int64_t{0});
  const auto c1 = xav_list_fold(
    [=](XaiCfgMap acc, auto b) -> XaiCfgMap {
      if (al_has(al_get(acc, "reach"), al_at_c<0>(b))) {
        return xct_run_block(acc, b);
      } else {
        return acc;
      }
    },
    al_put(c, "chg", nullptr),
    al_at_c<2>(al_get(c, "pf"))
  );
  if (sv == al_map_get_or(c1, "sver", int64_t{0})) {
    return c1;
  } else {
    return al_put(c1, "chg", true);
  }
}

/// Iterate passes to the monotone fixpoint (bounded; failing to converge is a violation).
[[nodiscard]] XaiCfgMap xct_fix_loop(XaiCfgMap c, int64_t n) {
  const auto c1 = xct_pass(c);
  if (!(al_truthy(al_get(c1, "chg")))) {
    return c1;
  } else if (n > int64_t{400}) {
    return xct_viol(
      al_put(c1, "check", true),
      al_cat("[A] ", al_get(c, "fn"), ": taint fixpoint did not converge (fail closed)")
    );
  } else {
    return xct_fix_loop(c1, al_fx_add(n, int64_t{1}));
  }
}

/// Keys of the per-function analysis frame saved around nested calls.
[[nodiscard]] XaiStrList xct_frame_keys() {
  return al_list(
    "fn",
    "blk",
    "vals",
    "reach",
    "ret",
    "chg",
    "loc",
    "tys",
    "pf",
    "check",
    "bfacts",
    "facts",
    "bdefs",
    "cdefs"
  );
}

/// Copy the frame keys from src into dst.
[[nodiscard]] XaiCfgMap xct_copy_keys(XaiCfgMap dst, XaiCfgMap src, XaiStrList ks) {
  if (al_is_null(ks)) {
    return dst;
  } else {
    return xct_copy_keys(al_put(dst, al_head(ks), al_get(src, al_head(ks))), src, al_tail(ks));
  }
}

/// Analyze parsed function pf for argument values avs to its fixpoint plus one checking pass: (values c ret).
[[nodiscard]] std::tuple<AlVal, AlVal> xct_run_fn(XaiCfgMap c, auto pf, std::vector<AlVal> avs) {
  const auto entry = al_head(al_at_c<2>(pf));
  const auto c0 = xct_copy_keys(AlMap{}, c, xct_frame_keys());
  const auto c1 = al_put(al_put(al_put(al_put(al_put(c, "fn", al_at_c<0>(pf)), "pf", pf), "ret", nullptr), "loc", AlMap{}), "tys", AlMap{});
  const auto c2 = al_put(al_put(al_put(al_put(c1, "vals", AlMap{}), "reach", al_put(AlMap{}, al_at_c<0>(entry), true)), "check", nullptr), "bfacts", al_put(AlMap{}, al_at_c<0>(entry), AlMap{}));
  if (!(xav_list_len(avs) == xav_list_len(al_at_c<1>(entry)))) {
    return std::make_tuple(xct_copy_keys(
      xct_viol(
        al_put(c2, "check", true),
        al_cat("[A] ", al_at_c<0>(pf), ": argument count mismatch")
      ),
      c0,
      xct_frame_keys()
    ), xct_top());
  } else {
    const auto c3 = xct_fix_loop(xct_bind_params(c2, al_at_c<1>(entry), avs), int64_t{0});
    const auto c4 = xct_pass(al_put(c3, "check", true));
    const auto r = al_get(c4, "ret");
    return std::make_tuple(xct_copy_keys(c4, c0, xct_frame_keys()), r);
  }
}

/// Parsed record of module function name (cached); an unparsable body yields its error string.
[[nodiscard]] std::tuple<AlVal, AlVal> xct_get_parsed(XaiCfgMap c, std::string name) {
  const auto hit = al_get(al_get(c, "pfs"), name);
  if (!al_is_null(hit)) {
    return std::make_tuple(c, hit);
  } else {
    const auto pf = xct_parse_func(al_get(al_get(c, "fns"), name));
    return std::make_tuple(al_put(c, "pfs", al_put(al_get(c, "pfs"), name, pf)), pf);
  }
}

/// Widen call-context arguments (keep only tag bits, and an object position only when it is an exact tag offset 0..7)
/// once a function has many contexts, bounding recursion: the widened values range over a finite set.
[[nodiscard]] AlVal xct_widen(auto v) {
  const auto p = xct_po(v);
  const auto r = xct_mk(
    xct_s(v),
    (xct_kz(v) & int64_t{7}),
    (xct_ko(v) & int64_t{7}),
    xct_hz(v),
    xct_fx(v),
    xct_rs(v),
    xct_so(v)
  );
  return xct_with_po(
    al_if(al_truthy(xct_nn(v)), [&]() { return xct_with_nn(r); }, [&]() { return r; }),
    al_if((al_is_int(p) && (p >= int64_t{0}) && (p < int64_t{8})), [&]() { return p; }, [&]() { return nullptr; })
  );
}

/// Serialize an argument list into a context key suffix.
[[nodiscard]] std::string xct_ser_list(std::vector<AlVal> avs) {
  return xav_list_fold(
    [=](std::string acc, auto v) -> std::string {
      return al_cat(acc, ",", xct_ser(v));
    },
    "",
    avs
  );
}

/// Interprocedural call of module function name: per-round memoized by context; a context already on the call
/// stack (recursion) uses the previous round's summary, and the round loop iterates until summaries are stable.
[[nodiscard]] std::tuple<AlVal, AlVal> xct_call_fn(XaiCfgMap c, std::string name, std::vector<AlVal> avs0) {
  const auto n = al_map_get_or(al_get(c, "nctx"), name, int64_t{0});
  const auto avs = [&]() -> AlVal {
    if (n >= int64_t{16}) {
      return al_reverse(xav_list_fold(
        [=](std::vector<AlVal> acc, auto v) -> std::vector<AlVal> {
          return al_cons(xct_widen(v), acc);
        },
        nullptr,
        avs0
      ));
    } else {
      return avs0;
    }
  }();
  const auto key = al_cat(name, "|", xct_ser_list(avs));
  if (al_has(al_get(c, "rdone"), key) || al_has(al_get(c, "inprog"), key)) {
    return std::make_tuple(c, al_get(al_get(c, "memo"), key));
  } else {
    const auto [c1, pf] = xct_get_parsed(
      al_put(al_put(c, "nctx", al_put(al_get(c, "nctx"), name, al_fx_add(n, int64_t{1}))), "inprog", al_put(al_get(c, "inprog"), key, true)),
      name
    );
    if (al_is_str(pf)) {
      return std::make_tuple(al_put(xct_viol(al_put(c1, "check", true), al_cat("[A] unparsable AIR-L function ", pf)), "check", al_get(c1, "check")), xct_top());
    } else {
      const auto [c2, r] = xct_run_fn(c1, pf, avs);
      const auto old = al_get(al_get(c2, "memo"), key);
      const auto c3 = al_if((al_has(al_get(c2, "memo"), key) && al_equal(xct_ser(old), xct_ser(r))), [&]() { return c2; }, [&]() { return al_put(c2, "mchg", true); });
      return std::make_tuple(al_put(al_put(al_put(c3, "memo", al_put(al_get(c3, "memo"), key, r)), "rdone", al_put(al_get(c3, "rdone"), key, true)), "inprog", al_del(al_get(c3, "inprog"), key)), r);
    }
  }
}

/// Run analysis rounds from the entry until the region store and all call summaries are stable (bounded).
[[nodiscard]] XaiCfgMap xct_rounds(XaiCfgMap c, std::string name, std::vector<AlVal> avs, int64_t n) {
  const auto sv = al_map_get_or(c, "sver", int64_t{0});
  const auto c1 = al_put(al_put(al_put(al_put(al_put(al_put(c, "viol", nullptr), "vseen", AlMap{}), "rdone", AlMap{}), "mchg", nullptr), "inprog", AlMap{}), "nctx", AlMap{});
  const auto [c2, r] = xct_call_fn(c1, name, avs);
  if ((!(al_truthy(al_get(c2, "mchg")))) && (sv == al_map_get_or(c2, "sver", int64_t{0}))) {
    return xct_noret_check(c2, al_cat("[A] ", name), r);
  } else if (n > int64_t{40}) {
    return al_put(c2, "viol", al_cons(al_cat("[A] ", name, ": interprocedural taint rounds did not converge (fail closed)"), al_get(c2, "viol")));
  } else {
    return xct_rounds(c2, name, avs, al_fx_add(n, int64_t{1}));
  }
}

/// A struct parameter spec whose field list does not match the struct layout makes the struct's own shape checks
/// trap on every path, so an entry that never returns under such a spec fails closed instead of passing vacuously.
[[nodiscard]] XaiCfgMap xct_noret_check(XaiCfgMap c, std::string who, auto r) {
  if (al_truthy(al_get(c, "sspec")) && al_is_null(r)) {
    return al_put(c, "viol", al_cons(al_cat(who, ": never returns under the struct parameter spec (field list does not match the struct layout?) (fail closed)"), al_get(c, "viol")));
  } else {
    return c;
  }
}

/// Level A entry point with explicit `rt-mode` (opt-in privileged runtime checking):
/// returns `(values ok-p message violations resolved-name)`.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xct_check_air_opts(auto lmod, std::string want, std::vector<AlVal> idxs, XctAmap ovr, std::vector<AlVal> declass, bool rt_mode) {
  const auto [ok, fns, names, err] = xct_index_funcs(
    al_if(al_is_pair(lmod), [&]() { return al_tail(lmod); }, [&]() { return nullptr; }),
    AlMap{},
    {}
  );
  if (al_is_null(ok)) {
    return std::make_tuple(nullptr, err, nullptr, nullptr);
  } else {
    const auto [name, rerr] = xct_resolve_name(names, want);
    if (al_is_null(name)) {
      return std::make_tuple(nullptr, rerr, nullptr, nullptr);
    } else {
      const auto f = al_get(fns, name);
      const auto kinds = al_reverse(xav_list_fold(
        [=](std::vector<AlVal> acc, auto p) -> std::vector<AlVal> {
          return al_cons(xct_param_kind(p), acc);
        },
        nullptr,
        al_nth(int64_t{2}, f)
      ));
      const auto bad = xav_list_any_p(
        [=](auto i) -> bool {
          return (i >= xav_list_len(kinds));
        },
        idxs
      );
      if (al_truthy(bad)) {
        return std::make_tuple(nullptr, al_cat(name, ": secret parameter index out of range (arity ", al_str(xav_list_len(kinds)), ")"), nullptr, name);
      } else {
        const auto [c0, avs] = xct_entry_args_loop(
          al_put(al_put(al_put(xct_new_ctx(declass), "rt-mode", rt_mode), "fns", fns), "pfs", AlMap{}),
          kinds,
          int64_t{0},
          idxs,
          ovr,
          {}
        );
        const auto viols = al_reverse(al_get(xct_rounds(c0, name, avs, int64_t{0}), "viol"));
        return std::make_tuple(al_is_null(viols), al_if(al_is_null(viols), [&]() { return "OK"; }, [&]() { return al_head(viols); }), viols, name);
      }
    }
  }
}

/// Level A entry point: check function want of AIR-L module lmod with secret parameter indices idxs.
/// Returns (values ok-p message violations resolved-name).
[[nodiscard]] AlVal xct_check_air(auto lmod, std::string want, std::vector<AlVal> idxs, XctAmap ovr, std::vector<AlVal> declass) {
  return xct_check_air_opts(lmod, want, idxs, ovr, declass, false);
}

