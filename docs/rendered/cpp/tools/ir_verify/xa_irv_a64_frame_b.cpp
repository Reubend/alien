// [Alien pure view (cpp) | 151 fns, 0 structs | 0 effectful]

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

[[nodiscard]] std::vector<AlVal> xav_a64_hdlv_post(std::vector<AlVal> ins, std::vector<AlVal> st, std::vector<AlVal> nst);
[[nodiscard]] int64_t xav_a64_hdlv_dead(std::vector<AlVal> ins, std::vector<AlVal> st, int64_t h);
[[nodiscard]] bool xav_a64_hdlv_revive_p(std::vector<AlVal> ins, std::vector<AlVal> st, int64_t h);
[[nodiscard]] int64_t xav_a64_hdlv_next(std::vector<AlVal> ins, std::vector<AlVal> st, int64_t h);
[[nodiscard]] bool xav_a64_hdlv_mv_store_p(std::vector<AlVal> ins, std::vector<AlVal> st);
[[nodiscard]] std::tuple<int64_t, int64_t> xav_a64_hdlv_loads(std::vector<AlVal> ins, std::vector<AlVal> st, auto fresh, int64_t mr, int64_t cr);
[[nodiscard]] int64_t xav_a64_hdlv_flags(std::vector<AlVal> ins, std::vector<AlVal> st, int64_t h);
[[nodiscard]] std::tuple<int64_t, int64_t> xav_a64_sa_loadw(int64_t b, int64_t off, int64_t w, int64_t p0, int64_t p1, int64_t p2, int64_t p3, int64_t p4, int64_t p5, int64_t spm, int64_t tcm, auto tc, auto sp_sa, int64_t sp_unk, int64_t sp_rel, auto sp_off, int64_t tc_probe);
[[nodiscard]] int64_t xav_a64_spm_pack(int64_t spm31, int64_t z0, int64_t wr, int64_t z11, int64_t okw);
[[nodiscard]] int64_t xav_a64_disc_match_dr(int64_t dm, XaiIntIntMap cb, int64_t k);
[[nodiscard]] bool xav_a64_gc_inst_has_fix_fact_p(auto clauses);
[[nodiscard]] std::tuple<AlMap, XaiStrSet> xav_a64_gc_collect_bparam_cfg(auto blks, bool seen_entry, AlMap jmap, XaiStrSet bad);
[[nodiscard]] bool xav_a64_gc_blk_handler_p(auto b);
[[nodiscard]] bool xav_a64_gc_attrs_has_p(auto xs, std::string want);
[[nodiscard]] std::tuple<XaiStrSet, bool> xav_a64_gc_bparam_fix_sweep(auto blks, AlMap jmap, XaiStrSet bad, XaiStrSet fvars, bool chg);
[[nodiscard]] bool xav_a64_gc_any_nonentry_bparams_p(auto blks, bool seen_entry);
[[nodiscard]] XaiIntIntMap xav_a64_gc_orrm_kill_stk(std::vector<AlVal> ks, XaiIntIntMap om, int64_t lo, int64_t hi);
[[nodiscard]] XaiIntIntMap xav_a64_gc_del_mask(std::vector<AlVal> ks, XaiIntIntMap cs, int64_t wm);
[[nodiscard]] int64_t xav_a64_gc_expand_copies(std::vector<AlVal> ks, XaiIntIntMap om, int64_t rm, int64_t acc);
[[nodiscard]] std::tuple<std::vector<AlVal>, AlMap> xav_a64_gc_push_lbls(std::vector<AlVal> lbls, std::vector<AlVal> st, XaiStrIntMap l2b, std::vector<AlVal> wl, AlMap in_m);
[[nodiscard]] std::tuple<bool, std::string> xav_a64_gc_verify_mod_loop(std::vector<AlVal> fents, auto lmod, AlMap cfgm, XaiStrSet sn, XaiStrSet ln, XaiStrIntMap lf);

/// Post-step hook of the AArch64 step (xav-a64-step-inst) on its post-state `nst`: a dead scratch spill
/// (xav-a64-dead-spill-p) marks its stack word (eslots bit 4), a call-clobbered-dead own-stack spill marks
/// its stack word (eslots bit 8), and handler/call MV delivery facts advance (xav-a64-hdlv-post). A call leaves x16/x17
/// as dead scratch and, when `mv-en` holds and `[x28 + 224]` was clean before the call (`flags` bit 4), seeds `hdlv`
/// `DLV` + `FRESH` for any dead `x1..x7` lanes so a verified multi-value receive cascade can revive them.
[[nodiscard]] std::vector<AlVal> xav_a64_step_post(std::vector<AlVal> ins, std::vector<AlVal> st, std::vector<AlVal> nst, bool mv_en) {
  const auto op = al_head(ins);
  if ((al_at_c<31>(st) == int64_t{0}) &&
    (!(al_truthy([&]() -> AlVal {
      const auto xar_case_k = op;
      if (al_equal(xar_case_k, al_sym("bl")) || al_equal(xar_case_k, al_sym("blr")) || al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("stp-off")) || al_equal(xar_case_k, al_sym("stp-pre")) || al_equal(xar_case_k, al_sym("ldr-x")) || al_equal(xar_case_k, al_sym("ldur-x"))) {
        return true;
      } else {
        return nullptr;
      }
    }())))) {
    return nst;
  } else {
    const auto n0 = [&]() -> AlVal {
      if (al_at_c<33>(st) == int64_t{0}) {
        return nst;
      } else if (al_truthy(xav_a64_cd_stp_pre_p(ins))) {
        return xav_a64_mark_cd_stp(ins, st, nst);
      } else if (al_truthy(xav_a64_cd_own_spill_p(ins, st))) {
        return xav_a64_mark_cd_own(ins, st, nst);
      } else {
        return nst;
      }
    }();
    const auto n1 = [&]() -> AlVal {
      if (al_truthy(xav_a64_dead_spill_p(ins, st))) {
        const auto [_s, boff] = xav_a64_stk_base_off(xav_i2(ins), st);
        const auto w = al_fx_add(boff, xav_i3(ins));
        return al_put(n0, int64_t{23}, al_put(al_at_c<23>(n0), w, (al_map_get_or(al_at_c<23>(n0), w, int64_t{0}) | int64_t{4})));
      } else {
        return n0;
      }
    }();
    const auto n2 = xav_a64_hdlv_post(ins, st, n1);
    if (al_eq(op, al_sym("bl")) || al_eq(op, al_sym("blr"))) {
      const auto cd7 = al_if((mv_en && (!((al_at_c<20>(st) & int64_t{16}) == int64_t{0}))), [&]() { return (al_at_c<33>(n2) & int64_t{254}); }, [&]() { return int64_t{0}; });
      const auto h0 = (al_at_c<31>(n2) | xav_a64_dead_bits(int64_t{196608}));
      const auto h1 = al_if((cd7 == int64_t{0}), [&]() { return h0; }, [&]() { return ((cd7 | int64_t{256}) | (h0 & (int64_t{2251799813685247LL} ^ int64_t{-1}))); });
      return al_put(al_put(n2, int64_t{16}, (al_at_c<16>(n2) | int64_t{196608})), int64_t{31}, h1);
    } else {
      return n2;
    }
  }
}

/// Handler delivery facts (state slot 31, `hdlv`), set at a catch-handler entry (xav-a64-hdl-hdlv) or after a cleared
/// multi-value call (xav-a64-step-post) and only weakened afterwards: bits 1..7 (DLV) the dead lanes x1..x7 still as
/// left; 256 (FRESH) the multi-value count [x28 + 216] and marker [x28 + 224] unchanged; 512 (MKOK) the entry marker
/// proven equal to x29 on this path; 1024 (EQM) the flags hold `entry marker == x29`; 2048 (GTV) the flags satisfy
/// `gt` only when the entry marker equals x29 and the entry count exceeds J (bits 12..14); bits 15..32 x0..x17 holding
/// the entry marker; bits 33..50 x0..x17 holding the entry count; bits 51..58 the dead scratch registers
/// (xav-a64-dead-m, xav-a64-hdlv-dead).
[[nodiscard]] std::vector<AlVal> xav_a64_hdlv_post(std::vector<AlVal> ins, std::vector<AlVal> st, std::vector<AlVal> nst) {
  const auto h = al_at_c<31>(st);
  if ((h == int64_t{0}) &&
    (!(al_eq(al_head(ins), al_sym("ldr-x")))) &&
    (!(al_eq(al_head(ins), al_sym("ldur-x"))))) {
    return nst;
  } else {
    const auto hl = [&]() -> AlVal {
      if (al_truthy(al_at_c<1>(nst)) &&
        al_truthy(al_at_c<2>(nst)) &&
        (al_at_c<3>(st) == al_at_c<3>(nst))) {
        return (h & int64_t{2251799813685247LL});
      } else {
        return int64_t{0};
      }
    }();
    const auto n2 = al_put(nst, int64_t{31}, (al_if((hl == int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return xav_a64_hdlv_next(ins, st, hl); }) | xav_a64_hdlv_dead(ins, st, h)));
    if ((!(hl == int64_t{0})) && xav_a64_hdlv_revive_p(ins, st, hl)) {
      const auto d = xav_i1(ins);
      const auto clr = (xav_bit(xav_i1(ins)) ^ int64_t{2147483647});
      return al_put(al_put(al_put(n2, int64_t{16}, (al_at_c<16>(n2) & clr)), int64_t{33}, (al_at_c<33>(n2) & clr)), int64_t{22}, al_if(al_truthy(xav_a64_elig_reg_p(xav_i3(ins), al_at_c<22>(st))), [&]() { return (al_at_c<22>(n2) | xav_bit(d)); }, [&]() { return al_at_c<22>(n2); }));
    } else {
      return n2;
    }
  }
}

/// Dead scratch bits (hdlv 51..58) after `ins` from facts `h`: a write retires its registers, while a copy of a dead
/// register or a whole-word reload of a marked dead stack word (eslots bit 4) at or above sp into x8 or x11..x17 makes
/// the destination dead (a stale word below sp keeps its mark but grants no spill permission).
// local
[[nodiscard]] int64_t xav_a64_hdlv_dead(std::vector<AlVal> ins, std::vector<AlVal> st, int64_t h) {
  const auto op = al_head(ins);
  const auto dm = xav_a64_dead_m(h);
  const auto d = (dm & (xav_a64_gpr_write_mask(ins) ^ int64_t{-1}));
  const auto rd = [&]() -> AlVal {
    if ((al_eq(op, al_sym("ldr-x")) || al_eq(op, al_sym("ldur-x")) || al_eq(op, al_sym("mov-rr"))) &&
      al_truthy(fixnump(xav_i1(ins)))) {
      return xav_i1(ins);
    } else {
      return int64_t{-1};
    }
  }();
  return xav_a64_dead_bits(
    [&]() -> AlVal {
      if (!((rd >= int64_t{0}) && (rd < int64_t{18}) && al_truthy(fixnump(xav_i2(ins))))) {
        return d;
      } else if (al_eq(op, al_sym("mov-rr"))) {
        if ((xav_i2(ins) < int64_t{18}) && (!((dm & xav_bit(xav_i2(ins))) == int64_t{0}))) {
          return (d | xav_bit(rd));
        } else {
          return d;
        }
      } else if (!al_truthy(fixnump(xav_i3(ins)))) {
        return d;
      } else {
        const auto [is_stk, boff] = xav_a64_stk_base_off(xav_i2(ins), st);
        const auto w = al_fx_add(boff, xav_i3(ins));
        if (al_truthy(is_stk) &&
          (w >= al_at_c<0>(st)) &&
          ((al_map_get_or(al_at_c<23>(st), w, int64_t{0}) & int64_t{4}) == int64_t{4})) {
          return (d | xav_bit(rd));
        } else {
          return d;
        }
      }
    }()
  );
}

/// Handler delivery facts of a CFG join of states `a` and `b` (xav-a64-st-merge): the lane, count and flag facts hold
/// only when they hold on both edges (AND), and a register stays dead scratch when it is an unknown-offset pointer on an
/// edge and, on each edge, either dead scratch or no frame, stack, TC or catch pointer at all.
[[nodiscard]] int64_t xav_a64_hdlv_merge(std::vector<AlVal> a, std::vector<AlVal> b) {
  const auto ha = al_at_c<31>(a);
  const auto hb = al_at_c<31>(b);
  return (((ha & hb) & int64_t{2251799813685247LL}) | xav_a64_dead_bits(((al_at_c<16>(a) | al_at_c<16>(b)) & ((xav_a64_dead_m(ha) | (xav_a64_all_ptr_mask(a) ^ int64_t{-1})) & (xav_a64_dead_m(hb) | (xav_a64_all_ptr_mask(b) ^ int64_t{-1}))))));
}

/// True when `ins` is the receive's `csel d k s "gt"` reviving dead lane k (1..7, still in DLV of `h`) into d: the flags
/// satisfy `gt` only when the entry marker equals x29 and the entry count exceeds J >= k (GTV), so a selected x_k holds
/// a delivered value, and s (the tagged nil selected otherwise) holds no pointer, static address or dead lane.
// local
[[nodiscard]] bool xav_a64_hdlv_revive_p(std::vector<AlVal> ins, std::vector<AlVal> st, int64_t h) {
  return (al_eq(al_head(ins), al_sym("csel")) &&
    al_equal(xav_i4(ins), "gt") &&
    (!((h & int64_t{2048}) == int64_t{0})) &&
    al_truthy([&]() -> AlVal {
      const auto d = xav_i1(ins);
      const auto k = xav_i2(ins);
      const auto s = xav_i3(ins);
      return al_and(
        fixnump(d),
        [&]() -> AlVal {
          return al_and(
            (d >= int64_t{0}),
            [&]() -> AlVal {
              return al_and(
                (d < int64_t{31}),
                [&]() -> AlVal {
                  return al_and(
                    fixnump(k),
                    [&]() -> AlVal {
                      return al_and(
                        (k >= int64_t{1}),
                        [&]() -> AlVal {
                          return al_and(
                            (k <= (al_shr(h, int64_t{12}) & int64_t{7})),
                            [&]() -> AlVal {
                              return al_and(
                                (!((h & xav_bit(k)) == int64_t{0})),
                                [&]() -> AlVal {
                                  return al_and(
                                    fixnump(s),
                                    [&]() -> AlVal {
                                      return ((s >= int64_t{0}) &&
                                        (s < int64_t{31}) &&
                                        (((xav_a64_all_ptr_mask(st) | (al_at_c<25>(st) | al_at_c<33>(st))) & xav_bit(s)) == int64_t{0}));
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

/// Handler delivery facts after `ins` from state `st` with facts `h` (xav-a64-hdlv-post): a call ends them; a write
/// retires the lanes and the marker/count registers it overwrites; a store overlapping TC [216, 232) ends FRESH; a load of
/// the marker or count while FRESH records its register (xav-a64-hdlv-loads); the flag facts follow xav-a64-hdlv-flags.
// local
[[nodiscard]] int64_t xav_a64_hdlv_next(std::vector<AlVal> ins, std::vector<AlVal> st, int64_t h) {
  const auto wm = xav_a64_gpr_write_mask(ins);
  const auto dlv = (h & (int64_t{254} & (wm ^ int64_t{2147483647})));
  const auto keep = ((wm ^ int64_t{2147483647}) & int64_t{262143});
  const auto fresh = (!((h & int64_t{256}) == int64_t{0}));
  if ((dlv == int64_t{0}) ||
    al_eq(al_head(ins), al_sym("bl")) ||
    al_eq(al_head(ins), al_sym("blr"))) {
    return int64_t{0};
  } else {
    const auto [mr, cr] = xav_a64_hdlv_loads(
      ins,
      st,
      fresh,
      (al_shr(h, int64_t{15}) & keep),
      (al_shr(h, int64_t{33}) & keep)
    );
    return (dlv | (((al_truthy(fresh) && (!(xav_a64_hdlv_mv_store_p(ins, st)))) ? int64_t{256} : int64_t{0}) | ((h & int64_t{512}) | (xav_a64_hdlv_flags(ins, st, h) | (al_shl(mr, int64_t{15}) | al_shl(cr, int64_t{33}))))));
  }
}

/// True when store `ins` may write the multi-value count or marker (TC bytes [216, 232) through x28 or a TC pointer).
// local
[[nodiscard]] bool xav_a64_hdlv_mv_store_p(std::vector<AlVal> ins, std::vector<AlVal> st) {
  const auto [is_st, base, lo, hi] = xav_a64_store_span(ins);
  return (al_truthy(is_st) &&
    al_truthy([&]() -> AlVal {
      const auto [is_tc, toff] = xav_a64_tc_base_off(base, al_at_c<14>(st));
      return al_and(
        is_tc,
        [&]() -> AlVal {
          return ((al_fx_add(toff, lo) < int64_t{232}) && (al_fx_add(toff, hi) > int64_t{216}));
        }
      );
    }()));
}

/// Entry marker / count registers `(mr cr)` (x0..x17 masks, written registers already retired) after `ins`: while FRESH
/// a qword load of the marker [x28 + 224] or the count [x28 + 216] (ldr-x, ldur-x, or either half of an ldp-off with two
/// distinct destinations, through x28 or an exact TC pointer) records its destination.
// local
[[nodiscard]] std::tuple<int64_t, int64_t> xav_a64_hdlv_loads(std::vector<AlVal> ins, std::vector<AlVal> st, auto fresh, int64_t mr, int64_t cr) {
  const auto op = al_head(ins);
  if (!(al_truthy(fresh) &&
    (al_eq(op, al_sym("ldr-x")) ||
      al_eq(op, al_sym("ldur-x")) ||
      (al_eq(op, al_sym("ldp-off")) && (!(al_equal(xav_i1(ins), xav_i2(ins)))))))) {
    return std::make_tuple(mr, cr);
  } else {
    const auto [is_tc, toff] = xav_a64_tc_base_off(
      al_if(al_eq(op, al_sym("ldp-off")), [&]() { return xav_i3(ins); }, [&]() { return xav_i2(ins); }),
      al_at_c<14>(st)
    );
    if (!al_truthy(is_tc)) {
      return std::make_tuple(mr, cr);
    } else {
      const auto t0 = al_fx_add(toff, al_if(al_eq(op, al_sym("ldp-off")), [&]() { return al_fx_mul(int64_t{8}, xav_i4(ins)); }, [&]() { return xav_i3(ins); }));
      const auto b1 = al_if((xav_i1(ins) < int64_t{18}), [&]() { return xav_bit(xav_i1(ins)); }, [&]() { return int64_t{0}; });
      const auto b2 = al_if((al_eq(op, al_sym("ldp-off")) && (xav_i2(ins) < int64_t{18})), [&]() { return xav_bit(xav_i2(ins)); }, [&]() { return int64_t{0}; });
      return std::make_tuple((mr | (al_if((t0 == int64_t{224}), [&]() { return b1; }, [&]() { return int64_t{0}; }) | al_if((t0 == int64_t{216}), [&]() { return b2; }, [&]() { return int64_t{0}; }))), (cr | (al_if((t0 == int64_t{216}), [&]() { return b1; }, [&]() { return int64_t{0}; }) | al_if((t0 == int64_t{208}), [&]() { return b2; }, [&]() { return int64_t{0}; }))));
    }
  }
}

/// Flag facts (EQM, GTV and J of xav-a64-hdlv-post, at their bit positions) after `ins`: `cmp-r m 29` (either order)
/// with an entry-marker m in the active frame gives EQM; `ccmp-i c j 4 cc` with an entry-count c gives GTV with J =
/// min(j, 7) when `cc` is "eq" under EQM or "gt" under GTV (a failed condition sets NZCV 4, so `gt` fails); `cmp-i c j`
/// does under MKOK; movz, mov-rr and csel set no flags and keep them; every other instruction clears them.
// local
[[nodiscard]] int64_t xav_a64_hdlv_flags(std::vector<AlVal> ins, std::vector<AlVal> st, int64_t h) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("movz")) || al_equal(xar_case_k, al_sym("mov-rr")) || al_equal(xar_case_k, al_sym("csel"))) {
    return (h & int64_t{31744});
  } else if (al_equal(xar_case_k, al_sym("cmp-r"))) {
    const auto a = xav_i1(ins);
    const auto b = xav_i2(ins);
    const auto mr = al_shr(h, int64_t{15});
    if (al_truthy(al_at_c<1>(st)) &&
      al_truthy(al_at_c<2>(st)) &&
      (((b == int64_t{29}) && (a < int64_t{18}) && (!((mr & xav_bit(a)) == int64_t{0}))) ||
        ((a == int64_t{29}) && (b < int64_t{18}) && (!((mr & xav_bit(b)) == int64_t{0}))))) {
      return int64_t{1024};
    } else {
      return int64_t{0};
    }
  } else if (al_equal(xar_case_k, al_sym("ccmp-i")) || al_equal(xar_case_k, al_sym("cmp-i"))) {
    const auto c = xav_i1(ins);
    const auto j = xav_i2(ins);
    if (al_truthy(fixnump(c)) &&
      (c < int64_t{18}) &&
      (!((al_shr(h, int64_t{33}) & xav_bit(c)) == int64_t{0})) &&
      al_truthy(fixnump(j)) &&
      (j >= int64_t{0}) &&
      al_truthy([&]() -> AlVal {
        if (al_eq(op, al_sym("cmp-i"))) {
          return (!((h & int64_t{512}) == int64_t{0}));
        } else {
          return (al_equal(xav_i3(ins), int64_t{4}) &&
            ((al_equal(xav_i4(ins), "eq") && (!((h & int64_t{1024}) == int64_t{0}))) ||
              (al_equal(xav_i4(ins), "gt") && (!((h & int64_t{2048}) == int64_t{0})))));
        }
      }())) {
      return (int64_t{2048} | al_shl(al_if((j < int64_t{7}), [&]() { return j; }, [&]() { return int64_t{7}; }), int64_t{12}));
    } else {
      return int64_t{0};
    }
  } else {
    return int64_t{0};
  }
}

/// Return the unique `eslots` key `w < 0` with `sa` bit 2 set in `ea` and clear in `eb`, or `0` if none / multiple.
// local
[[nodiscard]] int64_t xav_a64_disc_uniq_slot(XaiIntIntMap ea, XaiIntIntMap eb) {
  return al_map_fold([=](int64_t acc, int64_t k, int64_t v) -> int64_t {
    if ((acc == int64_t{1}) ||
      (k >= int64_t{0}) ||
      ((v & int64_t{2}) == int64_t{0}) ||
      (!((al_map_get_or(eb, k, int64_t{0}) & int64_t{2}) == int64_t{0}))) {
      return acc;
    } else if (acc == int64_t{0}) {
      return k;
    } else {
      return int64_t{1};
    }
  }, int64_t{0}, ea);
}

/// xav-a64-refine-branch plus the receive's marker check (EQM/MKOK), sound multi-value `x0`-discriminant clearing, and
/// tag-5 high-half (`clo-gen`) clearing when every address-taken closure's static `x0` return is proven `(x0 & 7) != 5`.
[[nodiscard]] std::tuple<std::vector<AlVal>, std::vector<AlVal>> xav_a64_refine_branch_mv(std::vector<AlVal> imap, int64_t s, int64_t e, std::vector<AlVal> st, std::vector<AlVal> sa_info) {
  const auto [st_t0, st_f0] = xav_a64_refine_branch(imap, s, e, st);
  const auto i0 = al_fx_sub(e, int64_t{1});
  const auto ins0 = al_at(imap, i0);
  const auto is_bc = al_eq(al_head(ins0), al_sym("bcond"));
  const auto cc = al_if(al_truthy(is_bc), [&]() { return xav_i1(ins0); }, [&]() { return ""; });
  const auto [dm, sw] = [&]() -> std::tuple<AlVal, AlVal> {
    if (al_truthy(is_bc) && (al_equal(cc, "eq") || al_equal(cc, "ne"))) {
      return xav_a64_sa_disc_clear(imap, s, i0, st, al_at_c<0>(sa_info));
    } else {
      return std::make_tuple(int64_t{0}, int64_t{0});
    }
  }();
  const auto st_t1 = al_if((((!(dm == int64_t{0})) || (sw < int64_t{0})) && al_equal(cc, "eq")), [&]() { return xav_a64_st_drop_sa_mask(st_t0, dm, sw); }, [&]() { return st_t0; });
  const auto st_f1 = al_if((((!(dm == int64_t{0})) || (sw < int64_t{0})) && al_equal(cc, "ne")), [&]() { return xav_a64_st_drop_sa_mask(st_f0, dm, sw); }, [&]() { return st_f0; });
  const auto [tr, tk] = [&]() -> std::tuple<AlVal, AlVal> {
    if (al_truthy(is_bc) &&
      (al_equal(cc, "eq") || al_equal(cc, "ne")) &&
      ((!(al_shr(al_at_c<25>(st), int64_t{30}) == int64_t{0})) ||
        (al_len(al_at_c<23>(st)) > int64_t{0}))) {
      return xav_a64_tag_test_info(imap, s, i0);
    } else {
      return std::make_tuple(int64_t{-1}, int64_t{-1});
    }
  }();
  const auto pr = [&]() -> AlVal {
    if (al_truthy(is_bc) &&
      (al_equal(cc, "eq") || al_equal(cc, "ne")) &&
      (tk < int64_t{0}) &&
      (i0 >= al_fx_add(s, int64_t{2})) &&
      (!(al_shr(al_at_c<25>(st), int64_t{30}) == int64_t{0})) &&
      al_truthy([&]() -> AlVal {
        const auto p1 = al_at(imap, al_fx_sub(i0, int64_t{1}));
        const auto p2 = al_at(imap, al_fx_sub(i0, int64_t{2}));
        return (al_eq(al_head(p1), al_sym("cmp-i")) &&
          al_equal(xav_i1(p1), int64_t{0}) &&
          al_equal(xav_i2(p1), int64_t{7}) &&
          al_eq(al_head(p2), al_sym("bl")) &&
          al_is_str(xav_i1(p2)) &&
          al_has(al_at_c<6>(sa_info), xav_i1(p2)));
      }())) {
      return xav_a64_t5_pred_arg_reg(
        imap,
        al_fx_sub(i0, int64_t{3}),
        al_if((al_fx_sub(i0, int64_t{10}) > s), [&]() { return al_fx_sub(i0, int64_t{10}); }, [&]() { return s; }),
        int64_t{0}
      );
    } else {
      return int64_t{-1};
    }
  }();
  const auto st_t = [&]() -> AlVal {
    if (((tk == int64_t{5}) || (tk == int64_t{1})) && al_equal(cc, "eq")) {
      return xav_a64_st_drop_slot_from_ld(
        xav_a64_st_drop_hi(st_t1, tr),
        imap,
        al_fx_sub(i0, int64_t{3}),
        tr,
        nullptr
      );
    } else if ((pr >= int64_t{0}) && al_equal(cc, "ne")) {
      return xav_a64_st_drop_hi(st_t1, pr);
    } else {
      return st_t1;
    }
  }();
  const auto st_f = [&]() -> AlVal {
    if (((tk == int64_t{5}) || (tk == int64_t{1})) && al_equal(cc, "ne")) {
      return xav_a64_st_drop_slot_from_ld(
        xav_a64_st_drop_hi(st_f1, tr),
        imap,
        al_fx_sub(i0, int64_t{3}),
        tr,
        nullptr
      );
    } else if ((pr >= int64_t{0}) && al_equal(cc, "eq")) {
      return xav_a64_st_drop_hi(st_f1, pr);
    } else {
      return st_f1;
    }
  }();
  if ((!al_truthy(is_bc)) || ((al_at_c<31>(st) & int64_t{1024}) == int64_t{0})) {
    return std::make_tuple(st_t, st_f);
  } else if (al_equal(cc, "ne")) {
    return std::make_tuple(al_if(((al_at_c<31>(st) & int64_t{256}) == int64_t{0}), [&]() { return st_t; }, [&]() { return xav_a64_st_set_bit(st_t, int64_t{20}, int64_t{16}); }), xav_a64_st_set_bit(st_f, int64_t{31}, int64_t{512}));
  } else if (al_equal(cc, "eq")) {
    return std::make_tuple(xav_a64_st_set_bit(st_t, int64_t{31}, int64_t{512}), al_if(((al_at_c<31>(st) & int64_t{256}) == int64_t{0}), [&]() { return st_f; }, [&]() { return xav_a64_st_set_bit(st_f, int64_t{20}, int64_t{16}); }));
  } else {
    return std::make_tuple(st_t, st_f);
  }
}

/// Return the GPR return-lane mask (`x0..x7`) of function `nm` (`255` for MV publishers, `rmv-m[nm]` for raw-mv, else 1).
// local
[[nodiscard]] int64_t xav_a64_sa_fn_ret_m(std::string nm, std::vector<AlVal> mv_sets, XaiStrIntMap rmv_m) {
  if (al_has(al_at_c<0>(mv_sets), nm)) {
    return int64_t{255};
  } else {
    return al_narrow<int64_t>(al_map_get_or(rmv_m, nm, int64_t{1}));
  }
}

/// Return the input GPR bitmask (`x0..x7`) whose static-label taint passes to `x0` for runtime field/element readers.
// local
[[nodiscard]] int64_t xav_a64_rt_sa_pass_mask(auto lbl) {
  if (!(al_is_str(lbl) &&
    (al_len(lbl) >= int64_t{6}) &&
    (al_at_c<0>(lbl) == int64_t{114}) &&
    (al_at_c<1>(lbl) == int64_t{116}) &&
    (al_at_c<2>(lbl) == int64_t{95}))) {
    return int64_t{0};
  } else {
    const auto xar_case_k = al_at_c<3>(lbl);
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{98}:
        {
          if (al_equal(lbl, "rt_b_car") ||
            al_equal(lbl, "rt_b_cdr") ||
            al_equal(lbl, "rt_b_caar") ||
            al_equal(lbl, "rt_b_cadr") ||
            al_equal(lbl, "rt_b_cdar") ||
            al_equal(lbl, "rt_b_cddr") ||
            al_equal(lbl, "rt_b_vec_ref") ||
            al_equal(lbl, "rt_b_at") ||
            al_equal(lbl, "rt_b_elt") ||
            al_equal(lbl, "rt_b_reverse") ||
            al_equal(lbl, "rt_b_vecx_tail") ||
            al_equal(lbl, "rt_b_vecx_take") ||
            al_equal(lbl, "rt_b_vecx_drop") ||
            al_equal(lbl, "rt_b_vecx_sub") ||
            al_equal(lbl, "rt_b_map_get") ||
            al_equal(lbl, "rt_b_map_get_raw") ||
            al_equal(lbl, "rt_b_map_get_sym_raw") ||
            al_equal(lbl, "rt_b_map_get_id_sub") ||
            al_equal(lbl, "rt_b_map_get_str_sub") ||
            al_equal(lbl, "rt_b_get") ||
            al_equal(lbl, "rt_b_str") ||
            al_equal(lbl, "rt_b_force")) {
            return int64_t{1};
          } else if (al_equal(lbl, "rt_b_nth") || al_equal(lbl, "rt_b_assoc") || al_equal(lbl, "rt_b_member")) {
            return int64_t{2};
          } else if (al_equal(lbl, "rt_b_append") ||
            al_equal(lbl, "rt_b_vecx_append") ||
            al_equal(lbl, "rt_b_vecx_push")) {
            return int64_t{3};
          } else {
            return int64_t{0};
          }
        }
        case int64_t{102}:
        {
          if (al_equal(lbl, "rt_fbip_reverse")) {
            return int64_t{1};
          } else {
            return int64_t{0};
          }
        }
        case int64_t{109}:
        {
          if (al_equal(lbl, "rt_map_get_str_range")) {
            return int64_t{1};
          } else {
            return int64_t{0};
          }
        }
        default: break;
      }
    }
    return int64_t{0};
  }
}

/// Record address-taken closure targets (`xfn_*` with exact `rt_alloc_clo` arity or `-1`, or `xclo_*` with `-1`) from
/// `lbl` into `(ataken, ext-clo)`.
// local
[[nodiscard]] std::tuple<AlMap, bool> xav_a64_sa_add_ataken(auto lbl, int64_t ar, AlMap cfgm, AlMap ataken, bool ext_clo) {
  if (!al_is_str(lbl)) {
    return std::make_tuple(ataken, ext_clo);
  } else if (al_has(cfgm, lbl)) {
    return std::make_tuple(xav_a64_sa_ataken_put(ataken, lbl, ar), ext_clo);
  } else if (al_truthy(xav_sclo_lbl_p(lbl))) {
    const auto ls = xav_sclo_code_lbls(lbl);
    const auto res = xav_list_fold(
      [=](auto acc, std::string fn) -> AlVal {
        if (al_has(cfgm, fn)) {
          return al_cons(xav_a64_sa_ataken_put(al_head(acc), fn, int64_t{-1}), true);
        } else {
          return acc;
        }
      },
      al_cons(ataken, nullptr),
      ls
    );
    return std::make_tuple(al_head(res), (ext_clo || ((!al_truthy(al_tail(res))) && (!al_truthy(xav_sclo_same_unit_p(lbl))))));
  } else {
    return std::make_tuple(ataken, ext_clo);
  }
}

/// Single linear scan of `imap[i..n)` returning `(values flags ataken ext-clo)`: bit 0 (`1`) = has `adr-lbl`/`adr-lbl-add`,
/// bit 1 (`2`) = has indirect call, bit 2 (`4`) = touches FP/SIMD, bit 3 (`8`) = RO-literal load op, bit 4 (`16`) =
/// direct self-recursion to `nm`, bit 5 (`32`) = calls `rt_w1d_vec_writable`.
// local
[[nodiscard]] std::tuple<int64_t, AlMap, bool> xav_a64_sa_scan_fn(std::vector<AlVal> imap, int64_t i, int64_t n, int64_t m, std::string nm, AlMap cfgm, AlMap ataken, bool ext_clo) {
  if (i >= n) {
    return std::make_tuple(m, ataken, ext_clo);
  } else {
    const auto ins = al_at(imap, i);
    const auto op = al_head(ins);
    if (al_eq(op, al_sym("adr-lbl")) || al_eq(op, al_sym("adr-lbl-add"))) {
      const auto lbl = xav_i2(ins);
      const auto ar = [&]() -> AlVal {
        if (al_eq(op, al_sym("adr-lbl")) && al_equal(xav_i1(ins), int64_t{0})) {
          return xav_a64_sa_alloc_clo_arity(
            imap,
            al_fx_add(i, int64_t{1}),
            al_if((al_fx_add(i, int64_t{7}) < n), [&]() { return al_fx_add(i, int64_t{7}); }, [&]() { return n; }),
            int64_t{-1}
          );
        } else {
          return int64_t{-1};
        }
      }();
      const auto ro_adr = [&]() -> AlVal {
        if (al_is_str(lbl) &&
          ((al_eq(op, al_sym("adr-lbl")) && al_truthy(xav_amir_user_ns_p(lbl, "xba_dfk_"))) ||
            (al_eq(op, al_sym("adr-lbl-add")) &&
              al_equal(xav_i3(ins), int64_t{2}) &&
              al_truthy(xav_amir_user_ns_p(lbl, "xstr_"))))) {
          return int64_t{64};
        } else {
          return int64_t{0};
        }
      }();
      const auto [at1, ex1] = xav_a64_sa_add_ataken(lbl, ar, cfgm, ataken, ext_clo);
      return xav_a64_sa_scan_fn(
        imap,
        al_fx_add(i, int64_t{1}),
        n,
        (m | (int64_t{1} | ro_adr)),
        nm,
        cfgm,
        at1,
        al_truthy(ex1)
      );
    } else {
      const auto m1 = [&]() -> AlVal {
        const auto xar_case_k = op;
        if (al_equal(xar_case_k, al_sym("lbl")) || al_equal(xar_case_k, al_sym("mov-rr")) || al_equal(xar_case_k, al_sym("movz")) || al_equal(xar_case_k, al_sym("movn")) || al_equal(xar_case_k, al_sym("movk")) || al_equal(xar_case_k, al_sym("add-i")) || al_equal(xar_case_k, al_sym("sub-i")) || al_equal(xar_case_k, al_sym("add-i12")) || al_equal(xar_case_k, al_sym("sub-i12")) || al_equal(xar_case_k, al_sym("adds-i")) || al_equal(xar_case_k, al_sym("subs-i")) || al_equal(xar_case_k, al_sym("cmp-i")) || al_equal(xar_case_k, al_sym("cmp-r")) || al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbnz")) || al_equal(xar_case_k, al_sym("ldur-x")) || al_equal(xar_case_k, al_sym("ldr-x")) || al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("stp-off")) || al_equal(xar_case_k, al_sym("ldp-off")) || al_equal(xar_case_k, al_sym("stp-pre")) || al_equal(xar_case_k, al_sym("ldp-post")) || al_equal(xar_case_k, al_sym("ret")) || al_equal(xar_case_k, al_sym("and-bm")) || al_equal(xar_case_k, al_sym("orr-bm")) || al_equal(xar_case_k, al_sym("eor-bm")) || al_equal(xar_case_k, al_sym("ubfm")) || al_equal(xar_case_k, al_sym("sbfm")) || al_equal(xar_case_k, al_sym("add-r")) || al_equal(xar_case_k, al_sym("sub-r")) || al_equal(xar_case_k, al_sym("orr-r")) || al_equal(xar_case_k, al_sym("eor-r")) || al_equal(xar_case_k, al_sym("and-r")) || al_equal(xar_case_k, al_sym("bic-r")) || al_equal(xar_case_k, al_sym("mul")) || al_equal(xar_case_k, al_sym("sdiv")) || al_equal(xar_case_k, al_sym("udiv")) || al_equal(xar_case_k, al_sym("cset")) || al_equal(xar_case_k, al_sym("csel")) || al_equal(xar_case_k, al_sym("tst-bm")) || al_equal(xar_case_k, al_sym("brk")) || al_equal(xar_case_k, al_sym("nop"))) {
          return m;
        } else if (al_equal(xar_case_k, al_sym("blr")) || al_equal(xar_case_k, al_sym("br"))) {
          return (m | int64_t{2});
        } else if (al_equal(xar_case_k, al_sym("ldr-rb")) || al_equal(xar_case_k, al_sym("ldr-rx")) || al_equal(xar_case_k, al_sym("ldr-rw")) || al_equal(xar_case_k, al_sym("ldr-rh"))) {
          return (m | int64_t{8});
        } else if (al_equal(xar_case_k, al_sym("ldr-rd")) || al_equal(xar_case_k, al_sym("ldur-d")) || al_equal(xar_case_k, al_sym("ldr-d"))) {
          return (m | int64_t{12});
        } else if (al_equal(xar_case_k, al_sym("bl")) || al_equal(xar_case_k, al_sym("b"))) {
          const auto tgt = xav_i1(ins);
          const auto m0 = [&]() -> AlVal {
            if (al_equal(tgt, "rt_call_clo") ||
              al_equal(tgt, "rt_b_funcall") ||
              al_equal(tgt, "rt_b_apply") ||
              al_equal(tgt, "rt_tail_guard")) {
              return (m | int64_t{2});
            } else {
              return m;
            }
          }();
          const auto m2 = al_if(al_equal(tgt, nm), [&]() { return (m0 | int64_t{16}); }, [&]() { return m0; });
          if (al_eq(op, al_sym("bl")) && al_equal(tgt, "rt_w1d_vec_writable")) {
            return (m2 | int64_t{32});
          } else {
            return m2;
          }
        } else {
          if (((m & int64_t{4}) == int64_t{0}) &&
            (al_truthy(xav_a64_fp_to_gpr_op_p(op)) ||
              al_truthy(xav_a64_fp_store_op_p(op)) ||
              (!(xav_a64_fp_dest_mask(ins) == int64_t{0})))) {
            return (m | int64_t{4});
          } else {
            return m;
          }
        }
      }();
      return xav_a64_sa_scan_fn(imap, al_fx_add(i, int64_t{1}), n, m1, nm, cfgm, ataken, ext_clo);
    }
  }
}

/// Reject a direct call or tail transfer to user callee `tgt` when a static-label-tainted argument (GPR `x0..x7` in
/// either `sa-m` half, FP, or TC word read by `tgt`) enters a parameter lane that `tgt` (or a transitive callee) stores through.
// local
[[nodiscard]] std::string xav_a64_sa_param_store_err(std::string tgt, std::vector<AlVal> st, std::vector<AlVal> ctx, std::string fn_name, int64_t idx) {
  const auto sa_raw = al_at_c<25>(st);
  const auto sa8 = (((sa_raw & int64_t{1073741823}) | al_shr(sa_raw, int64_t{30})) & int64_t{255});
  const auto fsa = (al_at_c<28>(st) & int64_t{4294902015LL});
  const auto tcf = al_at_c<24>(st);
  if ((sa8 == int64_t{0}) && (fsa == int64_t{0}) && (al_len(tcf) == int64_t{0})) {
    return "";
  } else {
    const auto sv = al_map_get_or(al_at_c<0>(al_at_c<9>(ctx)), tgt, nullptr);
    const auto stin = al_if(al_is_null(sv), [&]() { return int64_t{0}; }, [&]() { return (al_at_c<5>(sv) & int64_t{1023}); });
    if (stin == int64_t{0}) {
      return "";
    } else {
      const auto tr = al_if((al_len(sv) >= int64_t{8}), [&]() { return al_at_c<7>(sv); }, [&]() { return int64_t{8589934591LL}; });
      const auto tsink = xav_a64_sa_tsink_mask(tr);
      const auto tcin = (((!((stin & int64_t{512}) == int64_t{0})) && al_truthy(xav_a64_tcf_hits_rd_p(tcf, tsink))) ? int64_t{512} : int64_t{0});
      const auto hit = ((sa8 | (((fsa == int64_t{0}) ? int64_t{0} : int64_t{256}) | tcin)) & stin);
      if (hit == int64_t{0}) {
        return "";
      } else {
        return xav_a64_sa_sink_msg(hit, tgt, fn_name, idx);
      }
    }
  }
}

/// Reject an indirect closure call (`blr`, closure tail `br`, or closure `rt_tail_guard`) when any active static-tainted
/// argument (`arg-mask` of `x0..x7`, FP, or TC) hits the closure store-through-parameter mask (exact target mask when `x9`
/// carries a local static closure `consts` marker `<= -281474976711000`, else arity-scoped `clo-astin` / `clo-stin`).
[[nodiscard]] std::string xav_a64_sa_ind_store_err(std::vector<AlVal> st, std::vector<AlVal> ctx, int64_t arg_mask, std::string fn_name, int64_t idx, std::string who) {
  const auto sa_info = al_at_c<9>(ctx);
  const auto cstin0 = al_at_c<4>(sa_info);
  if (cstin0 == int64_t{0}) {
    return "";
  } else {
    const auto imap = al_at_c<3>(ctx);
    const auto c9 = al_map_get_or(al_at_c<13>(st), int64_t{9}, int64_t{0});
    const auto sc_ok = xav_a64_sclo_mark_p(c9);
    const auto ar = [&]() -> AlVal {
      if ((!al_truthy(sc_ok)) && al_is_vec(imap)) {
        return xav_a64_sa_ind_call_arity(
          imap,
          al_fx_sub(idx, int64_t{1}),
          al_if((al_fx_sub(idx, int64_t{16}) > int64_t{0}), [&]() { return al_fx_sub(idx, int64_t{16}); }, [&]() { return int64_t{0}; })
        );
      } else {
        return int64_t{-1};
      }
    }();
    const auto cstin = al_if(al_truthy(sc_ok), [&]() { return al_fx_sub(int64_t{-281474976711000LL}, c9); }, [&]() { return xav_a64_sa_cstin_for(cstin0, al_at_c<5>(sa_info), ar); });
    if (cstin == int64_t{0}) {
      return "";
    } else {
      const auto sa_raw = al_at_c<25>(st);
      const auto sa8 = ((((sa_raw & int64_t{1073741823}) | al_shr(sa_raw, int64_t{30})) & int64_t{255}) & arg_mask);
      const auto fsa = (((al_at_c<28>(st) & int64_t{4294902015LL}) == int64_t{0}) ? int64_t{0} : int64_t{256});
      const auto tcin = (al_truthy(xav_a64_tcf_has_sa_p(al_at_c<24>(st))) ? int64_t{512} : int64_t{0});
      const auto hit = ((sa8 | (fsa | tcin)) & cstin);
      if (hit == int64_t{0}) {
        return "";
      } else {
        return xav_a64_sa_sink_msg(hit, who, fn_name, idx);
      }
    }
  }
}

/// Check whether any staged argument `j` in `0..narg-1` at `[boff + (skip + j)*8]` carries static-label taint (`eslots`
/// bit 2) into `cstin` (arg `j < 8` checked against bit `j`, extra arg `j >= 8` against TC bit 9).
// local
[[nodiscard]] bool xav_a64_sa_staged_hit_p(XaiIntIntMap es, int64_t boff, int64_t skip, int64_t j, int64_t narg, int64_t cstin) {
  if (j >= narg) {
    return false;
  } else if (al_truthy(((j < int64_t{8}) ? (!((cstin & xav_bit(j)) == int64_t{0})) : (!((cstin & int64_t{512}) == int64_t{0})))) &&
    al_truthy(xav_a64_word_bit_overlap_p(
      es,
      al_fx_add(boff, al_fx_mul(al_fx_add(skip, j), int64_t{8})),
      al_fx_add(boff, al_fx_mul(al_fx_add(al_fx_add(skip, j), int64_t{1}), int64_t{8})),
      int64_t{18}
    ))) {
    return true;
  } else {
    return xav_a64_sa_staged_hit_p(es, boff, skip, al_fx_add(j, int64_t{1}), narg, cstin);
  }
}

/// Reject a closure dispatcher call (`rt_call_clo`, `rt_b_funcall`, `rt_b_apply`) when arity-scoped `clo-stin != 0` and
/// any staged argument word matching `clo-stin` (or FP/TC) carries static-label taint.
// local
[[nodiscard]] std::string xav_a64_sa_ind_disp_err(std::string tgt, std::vector<AlVal> st, std::vector<AlVal> ctx, int64_t creg, int64_t areg, int64_t skip, std::string fn_name, int64_t idx) {
  const auto sa_info = al_at_c<9>(ctx);
  const auto cstin0 = al_at_c<4>(sa_info);
  if (cstin0 == int64_t{0}) {
    return "";
  } else {
    const auto has_k = (al_has(al_at_c<13>(st), creg) && (al_get(al_at_c<13>(st), creg) >= int64_t{0}));
    const auto k = al_if(al_truthy(has_k), [&]() { return al_get(al_at_c<13>(st), creg); }, [&]() { return int64_t{8}; });
    const auto narg = al_fx_sub(k, skip);
    const auto c0 = [&]() -> AlVal {
      if (al_equal(tgt, "rt_call_clo")) {
        return al_map_get_or(al_at_c<13>(st), int64_t{0}, int64_t{0});
      } else if (al_has(al_at_c<15>(st), areg) && al_truthy(al_at_c<1>(st))) {
        const auto xo = al_fx_sub(al_get(al_at_c<15>(st), areg), al_at_c<3>(st));
        if ((xo < int64_t{0}) && (xo >= int64_t{-1000})) {
          return al_map_get_or(al_at_c<13>(st), al_fx_add(int64_t{4000}, xo), int64_t{0});
        } else {
          return int64_t{0};
        }
      } else {
        return int64_t{0};
      }
    }();
    const auto sc_ok = xav_a64_sclo_mark_p(c0);
    const auto ar = [&]() -> AlVal {
      if ((!al_truthy(sc_ok)) &&
        (!(al_equal(tgt, "rt_b_apply"))) &&
        al_truthy(has_k) &&
        (narg >= int64_t{0})) {
        return narg;
      } else {
        return int64_t{-1};
      }
    }();
    const auto cstin = al_if(al_truthy(sc_ok), [&]() { return al_fx_sub(int64_t{-281474976711000LL}, c0); }, [&]() { return xav_a64_sa_cstin_for(cstin0, al_at_c<5>(sa_info), ar); });
    if (cstin == int64_t{0}) {
      return "";
    } else {
      const auto fsa = (((al_at_c<28>(st) & int64_t{4294902015LL}) == int64_t{0}) ? int64_t{0} : int64_t{256});
      const auto tcin = (al_truthy(xav_a64_tcf_has_sa_p(al_at_c<24>(st))) ? int64_t{512} : int64_t{0});
      const auto hit0 = ((fsa | tcin) & cstin);
      if (!(hit0 == int64_t{0})) {
        return xav_a64_sa_sink_msg(hit0, tgt, fn_name, idx);
      } else if (((cstin & int64_t{767}) == int64_t{0}) || (!(al_has(al_at_c<15>(st), areg)))) {
        return "";
      } else {
        const auto boff = al_get(al_at_c<15>(st), areg);
        const auto hit = [&]() -> AlVal {
          if ((!(al_equal(tgt, "rt_b_apply"))) &&
            al_truthy(has_k) &&
            (narg >= int64_t{0}) &&
            (narg <= int64_t{32})) {
            return xav_a64_sa_staged_hit_p(al_at_c<23>(st), boff, skip, int64_t{0}, narg, cstin);
          } else {
            return al_and(
              (narg > int64_t{0}),
              [&]() -> AlVal {
                return al_and(
                  (!((cstin & int64_t{255}) == int64_t{0})),
                  [&]() -> AlVal {
                    return xav_a64_word_bit_overlap_p(
                      al_at_c<23>(st),
                      al_fx_add(boff, al_fx_mul(skip, int64_t{8})),
                      al_fx_add(boff, al_fx_mul(al_if((k < int64_t{8}), [&]() { return k; }, [&]() { return int64_t{8}; }), int64_t{8})),
                      int64_t{18}
                    );
                  }
                );
              }
            );
          }
        }();
        if (!al_truthy(hit)) {
          return "";
        } else {
          return al_cat(fn_name, "@", al_str(idx), ": forbidden static code/data label address in staged arguments to ", tgt, " (stores through parameter)");
        }
      }
    }
  }
}

/// Scan `imap[s..i)` backward up to 8 instructions for a constant `(movz r imm 0)` setting register `r`, or -1.
[[nodiscard]] int64_t xav_a64_sa_find_movz(std::vector<AlVal> imap, int64_t j, int64_t lim, int64_t r) {
  if (j < lim) {
    return int64_t{-1};
  } else {
    const auto ins = al_at(imap, j);
    if (al_eq(al_head(ins), al_sym("movz")) &&
      al_equal(xav_i1(ins), r) &&
      al_equal(xav_i3(ins), int64_t{0})) {
      return xav_i2(ins);
    } else if (!((xav_a64_gpr_write_mask(ins) & xav_bit(r)) == int64_t{0})) {
      return int64_t{-1};
    } else {
      return xav_a64_sa_find_movz(imap, al_fx_sub(j, int64_t{1}), lim, r);
    }
  }
}

/// Union provenances of staged arguments `[boff + (skip + j)*8]` for `j < narg` matching sink mask `m10`.
// local
[[nodiscard]] int64_t xav_a64_sa_staged_loop(auto sp_sa, int64_t sp_unk, int64_t boff, int64_t skip, int64_t j, int64_t narg, int64_t m10, int64_t acc) {
  if (j >= narg) {
    return acc;
  } else {
    const auto hit = ((j < int64_t{8}) ? (!((m10 & xav_bit(j)) == int64_t{0})) : (!((m10 & int64_t{512}) == int64_t{0})));
    return xav_a64_sa_staged_loop(
      sp_sa,
      sp_unk,
      boff,
      skip,
      al_fx_add(j, int64_t{1}),
      narg,
      m10,
      [&]() -> AlVal {
        if (al_truthy(hit)) {
          return (acc | xav_a64_sa_stk_read(
            sp_sa,
            sp_unk,
            al_fx_add(boff, al_fx_mul(al_fx_add(skip, j), int64_t{8})),
            int64_t{8}
          ));
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Compute exact staged-argument provenance hitting `m10` at a `rt_call_clo` / `rt_b_funcall` / `rt_b_apply` call,
/// falling back to `sp-all` when the staged count or base offset is unknown (or for `rt_b_apply`).
// local
[[nodiscard]] int64_t xav_a64_sa_staged_prov(AlVal tgt, std::vector<AlVal> imap, int64_t s, int64_t i, int64_t m10, auto sp_sa, int64_t sp_unk, auto sp_off) {
  if ((m10 & int64_t{767}) == int64_t{0}) {
    return int64_t{0};
  } else {
    const auto is_cc = al_equal(tgt, "rt_call_clo");
    const auto is_fc = al_equal(tgt, "rt_b_funcall");
    const auto creg = (al_truthy(is_cc) ? int64_t{1} : int64_t{0});
    const auto areg = (al_truthy(is_cc) ? int64_t{2} : int64_t{1});
    const auto skip = (al_truthy(is_cc) ? int64_t{0} : int64_t{1});
    const auto lim = al_if((al_fx_sub(i, int64_t{8}) > s), [&]() { return al_fx_sub(i, int64_t{8}); }, [&]() { return s; });
    const auto k = al_if((al_truthy(is_cc) || al_truthy(is_fc)), [&]() { return xav_a64_sa_find_movz(imap, al_fx_sub(i, int64_t{1}), lim, creg); }, [&]() { return int64_t{-1}; });
    if ((al_truthy(is_cc) || al_truthy(is_fc)) &&
      (k >= skip) &&
      (k <= int64_t{32}) &&
      (!al_is_null(sp_off)) &&
      al_has(sp_off, areg)) {
      return xav_a64_sa_staged_loop(
        sp_sa,
        sp_unk,
        al_narrow<int64_t>(al_get(sp_off, areg)),
        skip,
        int64_t{0},
        al_fx_sub(k, skip),
        m10,
        int64_t{0}
      );
    } else if ((m10 & int64_t{255}) == int64_t{0}) {
      return int64_t{0};
    } else {
      return xav_a64_sa_stk_all(sp_sa, sp_unk);
    }
  }
}

/// Update `(sp-sa sp-unk tc stin)` across one store instruction `ins` with per-word pair precision (LOW-3) and downward
/// parameter-store sink tracking (`stin`). `sp-rel` is unboxed `sp - x29` (`<= 0` when known, `1` when unknown).
// local
[[nodiscard]] std::tuple<AlVal, int64_t, AlVal, int64_t> xav_a64_sa_step_store(std::vector<AlVal> ins, [[maybe_unused]] AlVal imap, [[maybe_unused]] int64_t idx, int64_t p0, int64_t p1, int64_t p2, int64_t p3, int64_t p4, int64_t p5, int64_t fp0, int64_t fp1, int64_t fph, int64_t spm, int64_t tcm, auto tc, auto sp_sa, int64_t sp_unk, int64_t sp_rel, auto sp_off) {
  const auto op = al_head(ins);
  const auto dbase = xav_a64_dyn_store_base(ins);
  if (dbase >= int64_t{0}) {
    const auto didx = xav_a64_dyn_index(ins);
    const auto st_b = [&]() -> AlVal {
      if ((dbase == int64_t{31}) ||
        (dbase == int64_t{29}) ||
        (dbase == int64_t{28}) ||
        (!(((spm | tcm) & xav_a64_reg_bit(dbase, nullptr)) == int64_t{0}))) {
        return int64_t{0};
      } else {
        return xav_a64_p_get(dbase, p0, p1, p2, p3, p4, p5);
      }
    }();
    const auto st_i = al_if(((didx >= int64_t{0}) && (didx < int64_t{30})), [&]() { return xav_a64_p_get(didx, p0, p1, p2, p3, p4, p5); }, [&]() { return int64_t{0}; });
    const auto st_m = (st_b | st_i);
    const auto dp = al_if(al_truthy(xav_a64_fp_store_op_p(op)), [&]() { return xav_a64_fp_get(xav_i1(ins), fp0, fp1, fph); }, [&]() { return xav_a64_p_get(xav_i1(ins), p0, p1, p2, p3, p4, p5); });
    const auto is_sp = ((dbase == int64_t{31}) ||
      (dbase == int64_t{29}) ||
      (!((spm & xav_a64_reg_bit(dbase, nullptr)) == int64_t{0})));
    const auto is_tc = ((dbase == int64_t{28}) || (!((tcm & xav_a64_reg_bit(dbase, nullptr)) == int64_t{0})));
    return std::make_tuple(sp_sa, al_if(al_truthy(is_sp), [&]() { return (sp_unk | dp); }, [&]() { return sp_unk; }), al_if(al_truthy(is_tc), [&]() { return xav_a64_sa_tc_or_unk(tc, dp); }, [&]() { return tc; }), (st_m & int64_t{3071}));
  } else {
    const auto [is_st, base, lo, _hi] = xav_a64_store_span(ins);
    if (!al_truthy(is_st)) {
      return std::make_tuple(sp_sa, sp_unk, tc, int64_t{0});
    } else {
      const auto is_fp = xav_a64_fp_store_op_p(op);
      const auto v1 = al_if(al_truthy(is_fp), [&]() { return xav_a64_fp_get(xav_i1(ins), fp0, fp1, fph); }, [&]() { return xav_a64_p_get(xav_i1(ins), p0, p1, p2, p3, p4, p5); });
      const auto is_pr = (al_eq(op, al_sym("stp-off")) ||
        al_eq(op, al_sym("stp-pre")) ||
        al_eq(op, al_sym("stp-d-off")) ||
        al_eq(op, al_sym("stp-q-off")));
      const auto v2 = [&]() -> AlVal {
        if (al_truthy(is_pr)) {
          if (al_truthy(is_fp)) {
            return xav_a64_fp_get(xav_i2(ins), fp0, fp1, fph);
          } else {
            return xav_a64_p_get(xav_i2(ins), p0, p1, p2, p3, p4, p5);
          }
        } else {
          return int64_t{0};
        }
      }();
      const auto vall = (v1 | v2);
      const auto is_sp_exact = ((base == int64_t{31}) && (sp_rel <= int64_t{0}));
      const auto is_x29 = al_or(
        (base == int64_t{29}),
        [&]() -> AlVal {
          return al_or(
            is_sp_exact,
            [&]() -> AlVal {
              return ((!al_is_null(sp_off)) && al_has(sp_off, base));
            }
          );
        }
      );
      const auto xlo = [&]() -> AlVal {
        if (base == int64_t{29}) {
          return lo;
        } else if (al_truthy(is_sp_exact)) {
          return al_fx_add(sp_rel, lo);
        } else if (al_truthy(is_x29)) {
          return al_fx_add(al_get(sp_off, base), lo);
        } else {
          return lo;
        }
      }();
      if (al_truthy(is_x29) &&
        (al_eq(op, al_sym("str-x")) ||
          al_eq(op, al_sym("stur-x")) ||
          al_eq(op, al_sym("str-d")) ||
          al_eq(op, al_sym("stur-d")))) {
        return std::make_tuple(xav_a64_sa_stk_put(sp_sa, xlo, v1), sp_unk, tc, int64_t{0});
      } else if (al_truthy(is_x29) &&
        (al_eq(op, al_sym("stp-off")) ||
          al_eq(op, al_sym("stp-pre")) ||
          al_eq(op, al_sym("stp-d-off")))) {
        return std::make_tuple(xav_a64_sa_stk_put(xav_a64_sa_stk_put(sp_sa, xlo, v1), al_fx_add(xlo, int64_t{8}), v2), sp_unk, tc, int64_t{0});
      } else if (al_truthy(is_x29) && (al_eq(op, al_sym("str-q")) || al_eq(op, al_sym("stur-q")))) {
        return std::make_tuple(xav_a64_sa_stk_put(xav_a64_sa_stk_put(sp_sa, xlo, v1), al_fx_add(xlo, int64_t{8}), v1), sp_unk, tc, int64_t{0});
      } else if (al_truthy(is_x29) && al_eq(op, al_sym("stp-q-off"))) {
        const auto s1 = xav_a64_sa_stk_put(xav_a64_sa_stk_put(sp_sa, xlo, v1), al_fx_add(xlo, int64_t{8}), v1);
        const auto s2 = xav_a64_sa_stk_put(
          xav_a64_sa_stk_put(s1, al_fx_add(xlo, int64_t{16}), v2),
          al_fx_add(xlo, int64_t{24}),
          v2
        );
        return std::make_tuple(s2, sp_unk, tc, int64_t{0});
      } else if ((base == int64_t{31}) ||
        al_truthy(is_x29) ||
        ((base >= int64_t{0}) && (base < int64_t{31}) && (!((spm & xav_bit(base)) == int64_t{0})))) {
        return std::make_tuple(sp_sa, (sp_unk | vall), tc, int64_t{0});
      } else if ((base == int64_t{28}) &&
        (lo >= int64_t{512}) &&
        (lo < int64_t{8704}) &&
        (al_eq(op, al_sym("str-x")) ||
          al_eq(op, al_sym("stur-x")) ||
          al_eq(op, al_sym("str-d")) ||
          al_eq(op, al_sym("stur-d")))) {
        return std::make_tuple(sp_sa, sp_unk, xav_a64_sa_tc_put(tc, lo, v1), int64_t{0});
      } else if ((base == int64_t{28}) &&
        (lo >= int64_t{512}) &&
        (lo < int64_t{8696}) &&
        (al_eq(op, al_sym("stp-off")) || al_eq(op, al_sym("stp-d-off")))) {
        return std::make_tuple(sp_sa, sp_unk, xav_a64_sa_tc_put(xav_a64_sa_tc_put(tc, lo, v1), al_fx_add(lo, int64_t{8}), v2), int64_t{0});
      } else if ((base == int64_t{28}) ||
        ((base >= int64_t{0}) && (base < int64_t{31}) && (!((tcm & xav_bit(base)) == int64_t{0})))) {
        return std::make_tuple(sp_sa, sp_unk, xav_a64_sa_tc_or_unk(tc, vall), int64_t{0});
      } else {
        return std::make_tuple(sp_sa, sp_unk, tc, (xav_a64_p_get(base, p0, p1, p2, p3, p4, p5) & int64_t{3071}));
      }
    }
  }
}

/// Advance state `(p0..p5, fp0, fp1, fph, spm, tcm, tc, sp-sa, sp-unk, sp-rel, sp-off)` across one generic non-control
/// instruction `ins`, returning `(values next-st-vec stin tcrd)`.
// local
[[nodiscard]] std::tuple<std::vector<AlVal>, int64_t, int64_t> xav_a64_sa_step_generic(std::vector<AlVal> ins, int64_t p0, int64_t p1, int64_t p2, int64_t p3, int64_t p4, int64_t p5, int64_t fp0, int64_t fp1, int64_t fph, int64_t spm, int64_t tcm, auto tc, auto sp_sa, int64_t sp_unk, int64_t sp_rel, auto sp_off, int64_t tc_probe, bool xstr_b) {
  const auto op = al_head(ins);
  const auto w30 = (xav_a64_gpr_write_mask(ins) & int64_t{1073741823});
  const auto dm = xav_a64_fp_dest_mask(ins);
  const auto vrm = xav_a64_gpr_val_read_mask(ins);
  const auto spm1 = [&]() -> AlVal {
    if (w30 == int64_t{0}) {
      return spm;
    } else {
      const auto s0 = ((spm & (w30 ^ int64_t{2147483647})) | int64_t{536870912});
      const auto s1 = al_if((!((vrm & (spm & int64_t{2147483647})) == int64_t{0})), [&]() { return (s0 | w30); }, [&]() { return s0; });
      const auto z0 = ((((w30 & int64_t{1}) == int64_t{0}) && (!((spm & int64_t{2147483648LL}) == int64_t{0}))) ? int64_t{1} : int64_t{0});
      const auto wr0 = (al_shr(spm, int64_t{32}) & int64_t{31});
      const auto wr = al_if(((wr0 >= int64_t{31}) || (!((w30 & (int64_t{1} | xav_bit(wr0))) == int64_t{0}))), [&]() { return int64_t{31}; }, [&]() { return wr0; });
      const auto z11 = [&]() -> AlVal {
        if (((w30 & int64_t{2048}) == int64_t{0}) &&
          (!((spm & int64_t{137438953472LL}) == int64_t{0}))) {
          return int64_t{1};
        } else {
          return int64_t{0};
        }
      }();
      const auto okw0 = (al_shr(spm, int64_t{38}) & int64_t{31});
      const auto okw = al_if(((okw0 >= int64_t{31}) || (!((w30 & xav_bit(okw0)) == int64_t{0}))), [&]() { return int64_t{31}; }, [&]() { return okw0; });
      return (xav_a64_spm_pack(s1, z0, wr, z11, okw) | (al_if(((w30 & int64_t{1}) == int64_t{0}), [&]() { return (spm & int64_t{8796093022208LL}); }, [&]() { return int64_t{0}; }) | al_if(((w30 & int64_t{2}) == int64_t{0}), [&]() { return (spm & int64_t{17592186044416LL}); }, [&]() { return int64_t{0}; })));
    }
  }();
  const auto tcm1 = [&]() -> AlVal {
    if (w30 == int64_t{0}) {
      return tcm;
    } else {
      const auto tlo0 = (((tcm & int64_t{1073741823}) & (w30 ^ int64_t{1073741823})) | int64_t{268435456});
      const auto tlo = al_if((!(((vrm & int64_t{1073741823}) & (tcm & int64_t{1073741823})) == int64_t{0})), [&]() { return (tlo0 | w30); }, [&]() { return tlo0; });
      const auto nhi = (al_shr(tcm, int64_t{30}) & ((w30 & int64_t{536870911}) ^ int64_t{536870911}));
      return (tlo | al_shl(nhi, int64_t{30}));
    }
  }();
  const auto sr1 = [&]() -> AlVal {
    if (al_eq(op, al_sym("stp-pre")) && al_equal(xav_i3(ins), int64_t{31})) {
      if (sp_rel <= int64_t{0}) {
        return al_fx_add(sp_rel, al_fx_mul(int64_t{8}, xav_i4(ins)));
      } else {
        return int64_t{1};
      }
    } else {
      return sp_rel;
    }
  }();
  const auto so1 = al_if(al_is_null(sp_off), [&]() { return nullptr; }, [&]() { return xav_a64_spoff_del_mask(sp_off, w30); });
  const auto w = xav_a64_load_width(op);
  const auto [gv, tr1] = [&]() -> std::tuple<AlVal, AlVal> {
    if (w30 == int64_t{0}) {
      return std::make_tuple(int64_t{0}, int64_t{0});
    } else if (al_truthy(xav_a64_fp_to_gpr_op_p(op))) {
      return std::make_tuple(xav_a64_fp_read_mask(xav_a64_fp_src_mask(ins), fp0, fp1, fph, int64_t{0}), int64_t{0});
    } else if (w > int64_t{0}) {
      const auto di = xav_a64_dyn_index(ins);
      const auto b = al_if((al_eq(op, al_sym("ldp-off")) || al_eq(op, al_sym("ldp-post"))), [&]() { return xav_i3(ins); }, [&]() { return xav_i2(ins); });
      if (di >= int64_t{0}) {
        const auto tc_p = ((b == int64_t{28}) ||
          (!((tcm & xav_a64_reg_bit(b, nullptr)) == int64_t{0})) ||
          (!((tcm & xav_a64_reg_bit(di, nullptr)) == int64_t{0})));
        return std::make_tuple(([&]() -> AlVal {
          if ((b == int64_t{31}) ||
            (!((spm & xav_a64_reg_bit(b, nullptr)) == int64_t{0})) ||
            (!((spm & xav_a64_reg_bit(di, nullptr)) == int64_t{0}))) {
            return xav_a64_sa_stk_all(sp_sa, sp_unk);
          } else {
            return int64_t{0};
          }
        }() | (al_if(al_truthy(tc_p), [&]() { return (int64_t{512} | xav_a64_sa_tc_out(tc)); }, [&]() { return int64_t{0}; }) | (al_if(xstr_b, [&]() { return int64_t{0}; }, [&]() { return xav_a64_p_get(b, p0, p1, p2, p3, p4, p5); }) | xav_a64_p_get(di, p0, p1, p2, p3, p4, p5)))), (al_truthy(tc_p) ? int64_t{4294967296LL} : int64_t{0}));
      } else {
        return xav_a64_sa_loadw(
          b,
          xav_a64_load_off(ins),
          w,
          p0,
          p1,
          p2,
          p3,
          p4,
          p5,
          spm,
          tcm,
          tc,
          sp_sa,
          sp_unk,
          sp_rel,
          sp_off,
          tc_probe
        );
      }
    } else {
      return std::make_tuple(xav_a64_p_read_mask((vrm & int64_t{1073741823}), p0, p1, p2, p3, p4, p5, int64_t{0}), int64_t{0});
    }
  }();
  const auto [sp1, su1, tc1, st1] = [&]() -> std::tuple<AlVal, AlVal, AlVal, AlVal> {
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("add-r")) || al_equal(xar_case_k, al_sym("sub-r")) || al_equal(xar_case_k, al_sym("orr-r")) || al_equal(xar_case_k, al_sym("eor-r")) || al_equal(xar_case_k, al_sym("and-r")) || al_equal(xar_case_k, al_sym("csel")) || al_equal(xar_case_k, al_sym("movk")) || al_equal(xar_case_k, al_sym("mul")) || al_equal(xar_case_k, al_sym("sdiv")) || al_equal(xar_case_k, al_sym("udiv")) || al_equal(xar_case_k, al_sym("madd")) || al_equal(xar_case_k, al_sym("msub")) || al_equal(xar_case_k, al_sym("add-r-lsl")) || al_equal(xar_case_k, al_sym("add-r-lsr")) || al_equal(xar_case_k, al_sym("add-r-asr")) || al_equal(xar_case_k, al_sym("orr-r-lsl")) || al_equal(xar_case_k, al_sym("add-ext")) || al_equal(xar_case_k, al_sym("sub-ext")) || al_equal(xar_case_k, al_sym("ldr-w")) || al_equal(xar_case_k, al_sym("ldur-w")) || al_equal(xar_case_k, al_sym("ldr-b")) || al_equal(xar_case_k, al_sym("ldur-b")) || al_equal(xar_case_k, al_sym("ldr-h")) || al_equal(xar_case_k, al_sym("ldur-h")) || al_equal(xar_case_k, al_sym("ldr-rx")) || al_equal(xar_case_k, al_sym("ldr-rb")) || al_equal(xar_case_k, al_sym("ldr-rd")) || al_equal(xar_case_k, al_sym("ldur-d")) || al_equal(xar_case_k, al_sym("ldr-d")) || al_equal(xar_case_k, al_sym("fcmp-d")) || al_equal(xar_case_k, al_sym("fadd-d")) || al_equal(xar_case_k, al_sym("fsub-d")) || al_equal(xar_case_k, al_sym("fmul-d")) || al_equal(xar_case_k, al_sym("fdiv-d")) || al_equal(xar_case_k, al_sym("fmov-dd")) || al_equal(xar_case_k, al_sym("fmov-di")) || al_equal(xar_case_k, al_sym("v-movi0")) || al_equal(xar_case_k, al_sym("fmov-dx")) || al_equal(xar_case_k, al_sym("fmov-xd")) || al_equal(xar_case_k, al_sym("scvtf-dx")) || al_equal(xar_case_k, al_sym("fcvtzs-xd")) || al_equal(xar_case_k, al_sym("v-dup-gpr"))) {
      return std::make_tuple(sp_sa, sp_unk, tc, int64_t{0});
    } else {
      return xav_a64_sa_step_store(
        ins,
        nullptr,
        int64_t{-1},
        p0,
        p1,
        p2,
        p3,
        p4,
        p5,
        fp0,
        fp1,
        fph,
        spm,
        tcm,
        tc,
        sp_sa,
        sp_unk,
        sp_rel,
        sp_off
      );
    }
  }();
  const auto [q0, q1, q2, q3, q4, q5] = xav_a64_p_set_mask(w30, gv, p0, p1, p2, p3, p4, p5);
  if (dm == int64_t{0}) {
    return std::make_tuple(std::vector<AlVal>{
      q0,
      q1,
      q2,
      q3,
      q4,
      q5,
      fp0,
      fp1,
      fph,
      spm1,
      tcm1,
      tc1,
      sp1,
      su1,
      sr1,
      so1,
    }, st1, tr1);
  } else if (al_eq(op, al_sym("ldp-d-off")) &&
    (al_equal(xav_i3(ins), int64_t{29}) ||
      (al_equal(xav_i3(ins), int64_t{31}) && (sp_rel <= int64_t{0})) ||
      ((!al_is_null(sp_off)) && al_has(sp_off, xav_i3(ins))))) {
    const auto b = xav_i3(ins);
    const auto bo = [&]() -> AlVal {
      if (al_equal(b, int64_t{29})) {
        return int64_t{0};
      } else if (al_equal(b, int64_t{31})) {
        return sp_rel;
      } else {
        return al_get(sp_off, b);
      }
    }();
    const auto lo = al_fx_add(bo, al_fx_mul(int64_t{8}, xav_i4(ins)));
    const auto v1 = xav_a64_sa_stk_read(sp_sa, sp_unk, lo, int64_t{8});
    const auto v2 = xav_a64_sa_stk_read(sp_sa, sp_unk, al_fx_add(lo, int64_t{8}), int64_t{8});
    const auto [a0, a1, ah] = xav_a64_fp_set(xav_i1(ins), v1, fp0, fp1, fph);
    const auto [n0, n1, nh] = xav_a64_fp_set(xav_i2(ins), v2, a0, a1, ah);
    return std::make_tuple(std::vector<AlVal>{
      q0,
      q1,
      q2,
      q3,
      q4,
      q5,
      n0,
      n1,
      nh,
      spm1,
      tcm1,
      tc1,
      sp1,
      su1,
      sr1,
      so1,
    }, st1, tr1);
  } else {
    const auto [fv, tr2] = [&]() -> std::tuple<AlVal, AlVal> {
      const auto xar_case_k = op;
      if (al_equal(xar_case_k, al_sym("fmov-dx")) || al_equal(xar_case_k, al_sym("fmov-sx")) || al_equal(xar_case_k, al_sym("scvtf-dx"))) {
        return std::make_tuple(xav_a64_p_get(xav_i2(ins), p0, p1, p2, p3, p4, p5), int64_t{0});
      } else if (al_equal(xar_case_k, al_sym("v-dup-gpr"))) {
        return std::make_tuple(xav_a64_p_get(xav_i3(ins), p0, p1, p2, p3, p4, p5), int64_t{0});
      } else if (al_equal(xar_case_k, al_sym("ldr-d")) || al_equal(xar_case_k, al_sym("ldur-d")) || al_equal(xar_case_k, al_sym("ldr-s")) || al_equal(xar_case_k, al_sym("ldur-s")) || al_equal(xar_case_k, al_sym("ldr-q")) || al_equal(xar_case_k, al_sym("ldur-q")) || al_equal(xar_case_k, al_sym("ldr-rd")) || al_equal(xar_case_k, al_sym("ldr-rs")) || al_equal(xar_case_k, al_sym("ldr-rq")) || al_equal(xar_case_k, al_sym("ldp-d-off")) || al_equal(xar_case_k, al_sym("ldp-q-off"))) {
        const auto b = al_nth(((al_eq(op, al_sym("ldp-d-off")) || al_eq(op, al_sym("ldp-q-off"))) ? int64_t{3} : int64_t{2}), ins);
        const auto di = xav_a64_dyn_index(ins);
        const auto ro_f64 = xav_a64_ro_sa_load_ok_p(ins, sp_off);
        if (al_truthy(ro_f64) && (di < int64_t{0})) {
          return std::make_tuple(int64_t{0}, int64_t{0});
        } else if (di >= int64_t{0}) {
          const auto tc_p = ((b == int64_t{28}) ||
            (!((tcm & xav_a64_reg_bit(b, nullptr)) == int64_t{0})) ||
            (!((tcm & xav_a64_reg_bit(di, nullptr)) == int64_t{0})));
          return std::make_tuple(([&]() -> AlVal {
            if ((b == int64_t{31}) ||
              (!((spm & xav_a64_reg_bit(b, nullptr)) == int64_t{0})) ||
              (!((spm & xav_a64_reg_bit(di, nullptr)) == int64_t{0}))) {
              return xav_a64_sa_stk_all(sp_sa, sp_unk);
            } else {
              return int64_t{0};
            }
          }() | (al_if(al_truthy(tc_p), [&]() { return (int64_t{512} | xav_a64_sa_tc_out(tc)); }, [&]() { return int64_t{0}; }) | (al_if(al_truthy(ro_f64), [&]() { return int64_t{0}; }, [&]() { return xav_a64_p_get(b, p0, p1, p2, p3, p4, p5); }) | xav_a64_p_get(di, p0, p1, p2, p3, p4, p5)))), (al_truthy(tc_p) ? int64_t{4294967296LL} : int64_t{0}));
        } else {
          return xav_a64_sa_loadw(
            b,
            xav_a64_load_off(ins),
            w,
            p0,
            p1,
            p2,
            p3,
            p4,
            p5,
            spm,
            tcm,
            tc,
            sp_sa,
            sp_unk,
            sp_rel,
            sp_off,
            tc_probe
          );
        }
      } else {
        return std::make_tuple(xav_a64_fp_read_mask(xav_a64_fp_src_mask(ins), fp0, fp1, fph, int64_t{0}), int64_t{0});
      }
    }();
    const auto [n0, n1, nh] = xav_a64_fp_set_mask(dm, fv, fp0, fp1, fph);
    return std::make_tuple(std::vector<AlVal>{
      q0,
      q1,
      q2,
      q3,
      q4,
      q5,
      n0,
      n1,
      nh,
      spm1,
      tcm1,
      tc1,
      sp1,
      su1,
      sr1,
      so1,
    }, st1, (tr1 | tr2));
  }
}

/// Read `(values prov tcrd)` of a `w`-byte load from `[b + off]`: preserves full 12-bit provenance and records any
/// unwritten TC slot read bit into `tcrd`.
// local
[[nodiscard]] std::tuple<int64_t, int64_t> xav_a64_sa_loadw(int64_t b, int64_t off, int64_t w, int64_t p0, int64_t p1, int64_t p2, int64_t p3, int64_t p4, int64_t p5, int64_t spm, int64_t tcm, auto tc, auto sp_sa, int64_t sp_unk, int64_t sp_rel, auto sp_off, int64_t tc_probe) {
  if (b == int64_t{29}) {
    return std::make_tuple(xav_a64_sa_stk_read(sp_sa, sp_unk, off, w), int64_t{0});
  } else if ((b == int64_t{31}) && (sp_rel <= int64_t{0})) {
    return std::make_tuple(xav_a64_sa_stk_read(sp_sa, sp_unk, al_fx_add(sp_rel, off), w), int64_t{0});
  } else if ((!al_is_null(sp_off)) && al_has(sp_off, b)) {
    return std::make_tuple(xav_a64_sa_stk_read(sp_sa, sp_unk, al_fx_add(al_get(sp_off, b), off), w), int64_t{0});
  } else if ((b == int64_t{31}) ||
    ((b >= int64_t{0}) && (b < int64_t{31}) && (!((spm & xav_bit(b)) == int64_t{0})))) {
    return std::make_tuple(xav_a64_sa_stk_all(sp_sa, sp_unk), int64_t{0});
  } else if (b == int64_t{28}) {
    return xav_a64_sa_tc_read_info(tc, off, w, tc_probe);
  } else if ((b >= int64_t{0}) && (b < int64_t{31}) && (!((tcm & xav_bit(b)) == int64_t{0}))) {
    return std::make_tuple((int64_t{512} | xav_a64_sa_tc_out(tc)), int64_t{4294967296LL});
  } else {
    return std::make_tuple(xav_a64_p_get(b, p0, p1, p2, p3, p4, p5), int64_t{0});
  }
}

/// Update unboxed `sp-rel` (`sp - x29`, `<= 0` known or `1` unknown) and `sp-off` across a 1-source GPR/SP arithmetic op.
// local
[[nodiscard]] std::tuple<int64_t, AlVal> xav_a64_sa_step_sp_alu(AlSym op, std::vector<AlVal> ins, int64_t d, int64_t sr, int64_t sp_rel, auto sp_off, int64_t fn_fl) {
  if ((d == int64_t{29}) && al_eq(op, al_sym("mov-rr")) && al_equal(sr, int64_t{31})) {
    return std::make_tuple(int64_t{0}, sp_off);
  } else if ((d == int64_t{31}) && al_eq(op, al_sym("mov-rr")) && al_equal(sr, int64_t{29})) {
    return std::make_tuple(int64_t{0}, sp_off);
  } else if ((d == int64_t{31}) &&
    (al_eq(op, al_sym("add-i")) ||
      al_eq(op, al_sym("sub-i")) ||
      al_eq(op, al_sym("add-i12")) ||
      al_eq(op, al_sym("sub-i12"))) &&
    al_equal(sr, int64_t{31}) &&
    (sp_rel <= int64_t{0})) {
    return std::make_tuple(al_fx_add(sp_rel, [&]() -> AlVal {
      if (al_eq(op, al_sym("add-i"))) {
        return xav_i3(ins);
      } else if (al_eq(op, al_sym("sub-i"))) {
        return al_fx_sub(int64_t{0}, xav_i3(ins));
      } else if (al_eq(op, al_sym("add-i12"))) {
        return al_fx_mul(int64_t{4096}, xav_i3(ins));
      } else {
        return al_fx_mul(int64_t{-4096}, xav_i3(ins));
      }
    }()), sp_off);
  } else if (d == int64_t{31}) {
    return std::make_tuple(int64_t{1}, sp_off);
  } else if ((al_eq(op, al_sym("mov-rr")) ||
      al_eq(op, al_sym("add-i")) ||
      al_eq(op, al_sym("sub-i")) ||
      al_eq(op, al_sym("add-i12")) ||
      al_eq(op, al_sym("sub-i12"))) &&
    (al_equal(sr, int64_t{29}) ||
      (al_equal(sr, int64_t{31}) && (sp_rel <= int64_t{0})) ||
      ((!al_is_null(sp_off)) && al_has(sp_off, sr)))) {
    const auto bo = [&]() -> AlVal {
      if (al_equal(sr, int64_t{29})) {
        return int64_t{0};
      } else if (al_equal(sr, int64_t{31})) {
        return sp_rel;
      } else {
        return al_get(sp_off, sr);
      }
    }();
    const auto dl = [&]() -> AlVal {
      if (al_eq(op, al_sym("mov-rr"))) {
        return int64_t{0};
      } else if (al_eq(op, al_sym("add-i"))) {
        return xav_i3(ins);
      } else if (al_eq(op, al_sym("sub-i"))) {
        return al_fx_sub(int64_t{0}, xav_i3(ins));
      } else if (al_eq(op, al_sym("add-i12"))) {
        return al_fx_mul(int64_t{4096}, xav_i3(ins));
      } else {
        return al_fx_mul(int64_t{-4096}, xav_i3(ins));
      }
    }();
    const auto s0 = al_if(al_is_null(sp_off), [&]() { return nullptr; }, [&]() { return xav_a64_spoff_del(sp_off, d); });
    return std::make_tuple(sp_rel, al_put(al_if(al_is_null(s0), [&]() { return AlMap{}; }, [&]() { return s0; }), d, al_fx_add(bo, dl)));
  } else if (al_eq(op, al_sym("sub-i")) &&
    (d == int64_t{0}) &&
    al_equal(xav_i3(ins), int64_t{5}) &&
    al_truthy(fixnump(sr)) &&
    (sr >= int64_t{0}) &&
    (sr < int64_t{19}) &&
    (!al_is_null(sp_off)) &&
    al_has(sp_off, al_fx_add(int64_t{100}, sr))) {
    const auto v = al_get(sp_off, al_fx_add(int64_t{100}, sr));
    const auto s0 = xav_a64_spoff_del(sp_off, int64_t{0});
    return std::make_tuple(sp_rel, al_put(al_if(al_is_null(s0), [&]() { return AlMap{}; }, [&]() { return s0; }), int64_t{201}, v));
  } else if ((al_eq(op, al_sym("add-i")) || al_eq(op, al_sym("add-i12"))) &&
    al_truthy(fixnump(d)) &&
    (d >= int64_t{0}) &&
    (d < int64_t{30}) &&
    al_truthy(fixnump(sr)) &&
    (!al_is_null(sp_off)) &&
    (!(xav_a64_xstr_step_add(
      op,
      ins,
      al_map_get_or(sp_off, al_fx_add(int64_t{300}, sr), int64_t{0})
    ) == int64_t{0}))) {
    const auto nm = xav_a64_xstr_step_add(
      op,
      ins,
      al_map_get_or(sp_off, al_fx_add(int64_t{300}, sr), int64_t{0})
    );
    const auto s0 = xav_a64_spoff_del(sp_off, d);
    return std::make_tuple(sp_rel, al_put(al_if(al_is_null(s0), [&]() { return AlMap{}; }, [&]() { return s0; }), al_fx_add(int64_t{300}, d), nm));
  } else if (al_eq(op, al_sym("mov-rr")) &&
    al_truthy(fixnump(d)) &&
    (d >= int64_t{0}) &&
    (d < int64_t{30}) &&
    al_truthy(fixnump(sr)) &&
    (!al_is_null(sp_off)) &&
    al_has(sp_off, al_fx_add(int64_t{300}, sr))) {
    const auto s0 = xav_a64_spoff_del(sp_off, d);
    return std::make_tuple(sp_rel, al_put(al_if(al_is_null(s0), [&]() { return AlMap{}; }, [&]() { return s0; }), al_fx_add(int64_t{300}, d), al_get(sp_off, al_fx_add(int64_t{300}, sr))));
  } else if ((!((fn_fl & int64_t{2}) == int64_t{0})) &&
    al_eq(op, al_sym("mov-rr")) &&
    (d >= int64_t{19}) &&
    (d <= int64_t{25}) &&
    al_truthy(fixnump(sr)) &&
    (sr >= int64_t{0}) &&
    (sr < int64_t{19})) {
    const auto s0 = xav_a64_spoff_del(sp_off, d);
    return std::make_tuple(sp_rel, al_put(al_if(al_is_null(s0), [&]() { return AlMap{}; }, [&]() { return s0; }), al_fx_add(int64_t{100}, sr), d));
  } else if (al_is_null(sp_off)) {
    return std::make_tuple(sp_rel, nullptr);
  } else {
    return std::make_tuple(sp_rel, xav_a64_spoff_del(sp_off, d));
  }
}

/// Pack `(z0, wr-reg, z11, ok-wr)` into high bits of `spm` (bit 31 = `x0 == 0`; bits 32..36 = callee-saved reg `19..25`
/// proven writable when `x0 != 0`; bit 37 = `x11 == 0`; bits 38..42 = callee-saved reg already proven writable on all
/// paths reaching here), keeping low 31 bits `spm[0..30]` unchanged.
// local
[[nodiscard]] int64_t xav_a64_spm_pack(int64_t spm31, int64_t z0, int64_t wr, int64_t z11, int64_t okw) {
  return ((spm31 & int64_t{2147483647}) | (((z0 == int64_t{0}) ? int64_t{0} : int64_t{2147483648LL}) | (al_shl((wr & int64_t{31}), int64_t{32}) | (((z11 == int64_t{0}) ? int64_t{0} : int64_t{137438953472LL}) | al_shl((okw & int64_t{31}), int64_t{38})))));
}

/// Update `spm`'s high `(z0, wr, z11, okw)` metadata across a GPR write to register `d`: `(movz 0 0 0)` or `(mov-rr 0 11)`
/// with `z11=1` sets `z0=1`; `(movz 0 1 0)` sets `wr=okw`; `(movz 11 0 0)` sets `z11=1`; `(cset 0 "ne")` after
/// `(cmp-i 0 0)` and `(and-r 0 0 _)` preserve `wr`.
// local
[[nodiscard]] int64_t xav_a64_spm_meta_step(AlSym op, std::vector<AlVal> ins, std::vector<AlVal> imap, int64_t s, int64_t i, int64_t spm, int64_t d) {
  const auto z0 = (((spm & int64_t{2147483648LL}) == int64_t{0}) ? int64_t{0} : int64_t{1});
  const auto wr = (al_shr(spm, int64_t{32}) & int64_t{31});
  const auto z11 = (((spm & int64_t{137438953472LL}) == int64_t{0}) ? int64_t{0} : int64_t{1});
  const auto okw = (al_shr(spm, int64_t{38}) & int64_t{31});
  const auto okw1 = al_if((d == okw), [&]() { return int64_t{31}; }, [&]() { return okw; });
  const auto nt5 = (spm & int64_t{8796093022208LL});
  const auto nt5_1 = (spm & int64_t{17592186044416LL});
  if (d == int64_t{0}) {
    const auto nt5b = [&]() -> AlVal {
      if (al_eq(op, al_sym("movz")) &&
        al_equal(xav_i3(ins), int64_t{0}) &&
        al_truthy(fixnump(xav_i2(ins))) &&
        (!((xav_i2(ins) & int64_t{7}) == int64_t{5})) &&
        (!((xav_i2(ins) & int64_t{7}) == int64_t{1}))) {
        return int64_t{8796093022208LL};
      } else {
        return int64_t{0};
      }
    }();
    return ((nt5b | nt5_1) | [&]() -> AlVal {
      if (al_eq(op, al_sym("movz")) &&
        al_equal(xav_i2(ins), int64_t{0}) &&
        al_equal(xav_i3(ins), int64_t{0})) {
        return xav_a64_spm_pack(spm, int64_t{1}, int64_t{31}, z11, okw1);
      } else if (al_eq(op, al_sym("movz")) &&
        al_equal(xav_i2(ins), int64_t{1}) &&
        al_equal(xav_i3(ins), int64_t{0})) {
        return xav_a64_spm_pack(spm, int64_t{0}, okw1, z11, okw1);
      } else if (al_eq(op, al_sym("mov-rr")) && al_equal(xav_i2(ins), int64_t{11}) && (z11 == int64_t{1})) {
        return xav_a64_spm_pack(spm, int64_t{1}, int64_t{31}, z11, okw1);
      } else if (al_eq(op, al_sym("mov-rr")) &&
        al_truthy(fixnump(xav_i2(ins))) &&
        (xav_i2(ins) >= int64_t{0}) &&
        (xav_i2(ins) < int64_t{30}) &&
        (xav_a64_sa_find_k48(
          imap,
          al_fx_sub(i, int64_t{1}),
          al_if((al_fx_sub(i, int64_t{20}) > int64_t{0}), [&]() { return al_fx_sub(i, int64_t{20}); }, [&]() { return int64_t{0}; }),
          xav_i2(ins)
        ) == int64_t{0})) {
        return xav_a64_spm_pack(spm, int64_t{1}, int64_t{31}, z11, okw1);
      } else if (al_eq(op, al_sym("cset")) &&
        al_equal(xav_i2(ins), "ne") &&
        (wr < int64_t{31}) &&
        (i > s) &&
        al_truthy([&]() -> AlVal {
          const auto pv = al_at(imap, al_fx_sub(i, int64_t{1}));
          return (al_eq(al_head(pv), al_sym("cmp-i")) &&
            al_equal(xav_i1(pv), int64_t{0}) &&
            al_equal(xav_i2(pv), int64_t{0}));
        }())) {
        return xav_a64_spm_pack(spm, int64_t{0}, wr, z11, okw1);
      } else if (al_eq(op, al_sym("and-r")) &&
        (wr < int64_t{31}) &&
        (al_equal(xav_i2(ins), int64_t{0}) || al_equal(xav_i3(ins), int64_t{0}))) {
        return xav_a64_spm_pack(spm, int64_t{0}, wr, z11, okw1);
      } else {
        return xav_a64_spm_pack(spm, int64_t{0}, int64_t{31}, z11, okw1);
      }
    }());
  } else if (d == int64_t{1}) {
    return (spm & int64_t{17592186044415LL});
  } else if (d == int64_t{11}) {
    return ((nt5 | nt5_1) | xav_a64_spm_pack(
      spm,
      z0,
      al_if((d == wr), [&]() { return int64_t{31}; }, [&]() { return wr; }),
      [&]() -> AlVal {
        if (al_eq(op, al_sym("movz")) &&
          al_equal(xav_i2(ins), int64_t{0}) &&
          al_equal(xav_i3(ins), int64_t{0})) {
          return int64_t{1};
        } else {
          return int64_t{0};
        }
      }(),
      okw1
    ));
  } else if ((d == wr) || (d == okw)) {
    return ((nt5 | nt5_1) | xav_a64_spm_pack(
      spm,
      z0,
      al_if((d == wr), [&]() { return int64_t{31}; }, [&]() { return wr; }),
      z11,
      okw1
    ));
  } else {
    return spm;
  }
}

/// Resolve `(values wr-reg wr-slot)` for `(bl "rt_w1d_vec_writable")` at `imap[i]` following `(sub-i 0 r 5)`:
/// returns `wr-reg` in `19..25` directly or via `sp-off[100+r]` alias, and `wr-slot < 0` when `sp-off[100+r]` names a
/// spilled `x29` frame slot.
// local
[[nodiscard]] std::tuple<int64_t, int64_t> xav_a64_sa_bl_wr_info(AlVal tgt, std::vector<AlVal> imap, int64_t s, int64_t i, auto sp_off) {
  if (al_equal(tgt, "rt_w1d_vec_writable") && (i > s)) {
    const auto pv = al_at(imap, al_fx_sub(i, int64_t{1}));
    if (al_eq(al_head(pv), al_sym("sub-i")) &&
      al_equal(xav_i1(pv), int64_t{0}) &&
      al_equal(xav_i3(pv), int64_t{5}) &&
      al_truthy(fixnump(xav_i2(pv)))) {
      const auto r = xav_i2(pv);
      if ((r >= int64_t{19}) && (r <= int64_t{25})) {
        return std::make_tuple(r, int64_t{0});
      } else if ((!al_is_null(sp_off)) && al_has(sp_off, int64_t{201})) {
        const auto v = al_get(sp_off, int64_t{201});
        if (v < int64_t{0}) {
          return std::make_tuple(int64_t{31}, v);
        } else {
          return std::make_tuple(v, int64_t{0});
        }
      } else if ((r >= int64_t{0}) &&
        (r < int64_t{19}) &&
        (!al_is_null(sp_off)) &&
        al_has(sp_off, al_fx_add(int64_t{100}, r))) {
        const auto v = al_get(sp_off, al_fx_add(int64_t{100}, r));
        if (v < int64_t{0}) {
          return std::make_tuple(int64_t{31}, v);
        } else {
          return std::make_tuple(v, int64_t{0});
        }
      } else {
        return std::make_tuple(int64_t{31}, int64_t{0});
      }
    } else {
      return std::make_tuple(int64_t{31}, int64_t{0});
    }
  } else {
    return std::make_tuple(int64_t{31}, int64_t{0});
  }
}

/// Return callee-saved register `v` (19..25) when `bl "rt_w1d_vec_writable"` at `imap[i]` directly follows `(sub-i 0 v 5)`;
/// else `31` (none).
[[nodiscard]] int64_t xav_a64_sa_bl_wr_reg(AlVal tgt, std::vector<AlVal> imap, int64_t s, int64_t i) {
  const auto [wr, _sl] = xav_a64_sa_bl_wr_info(tgt, imap, s, i, nullptr);
  return wr;
}

/// Step a non-tail `bl` or `blr` call in `xav-a64-sa-blk-step`, returning `(values call-vec acc1)`.
// local
[[nodiscard]] std::tuple<std::vector<AlVal>, std::vector<AlVal>> xav_a64_sa_step_call(std::vector<AlVal> fctx, AlSym op, std::vector<AlVal> ins, int64_t s, int64_t i, int64_t p0, int64_t p1, int64_t fp0, int64_t fp1, int64_t fph, int64_t spm, int64_t tcm, auto tc, auto sp_sa, int64_t sp_unk, auto sp_off, std::vector<AlVal> acc) {
  const auto imap = al_at_c<0>(fctx);
  const auto is_bl = al_eq(op, al_sym("bl"));
  const auto tgt = al_if(al_truthy(is_bl), [&]() { return xav_i1(ins); }, [&]() { return nullptr; });
  const auto [_u, sv, rt_pm] = [&]() -> std::tuple<AlVal, AlVal, AlVal> {
    if (al_truthy(is_bl)) {
      return xav_a64_sa_resolve_tgt(
        tgt,
        al_at_c<2>(fctx),
        al_at_c<3>(fctx),
        al_at_c<5>(fctx),
        al_at_c<7>(fctx),
        imap,
        i
      );
    } else {
      const auto ar = xav_a64_sa_ind_call_arity(
        imap,
        al_fx_sub(i, int64_t{1}),
        al_if((al_fx_sub(i, int64_t{16}) > s), [&]() { return al_fx_sub(i, int64_t{16}); }, [&]() { return s; })
      );
      const auto cs = xav_a64_sa_cstin_for(al_at_c<5>(fctx), al_at_c<7>(fctx), ar);
      return std::make_tuple(nullptr, std::vector<AlVal>{
        al_at_c<3>(fctx),
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        cs,
        int64_t{-281474976710657LL},
        (((cs & int64_t{512}) == int64_t{0}) ? int64_t{0} : int64_t{8589934591LL}),
      }, int64_t{0});
    }
  }();
  const auto st_p = al_and(
    is_bl,
    [&]() -> AlVal {
      return (al_equal(tgt, "rt_call_clo") ||
        al_equal(tgt, "rt_b_funcall") ||
        al_equal(tgt, "rt_b_apply"));
    }
  );
  const auto [np0a, np1, nfp0, nfp1, nfph, ntc, nstin, ptcr] = xav_a64_sa_call_effect(
    sv,
    rt_pm,
    p0,
    p1,
    fp0,
    fp1,
    fph,
    tc,
    st_p,
    [&]() -> AlVal {
      if (al_truthy(st_p)) {
        return xav_a64_sa_staged_prov(
          tgt,
          imap,
          s,
          i,
          al_if(al_is_null(sv), [&]() { return int64_t{0}; }, [&]() { return (al_at_c<5>(sv) & int64_t{1023}); }),
          sp_sa,
          sp_unk,
          sp_off
        );
      } else {
        return int64_t{0};
      }
    }(),
    al_at_c<6>(fctx)
  );
  const auto np0 = [&]() -> AlVal {
    if (al_truthy(is_bl) &&
      (al_equal(tgt, "rt_b_at") || al_equal(tgt, "rt_b_vec_ref")) &&
      ((p0 & int64_t{1023}) == int64_t{0}) &&
      ((!((spm & int64_t{8796093022208LL}) == int64_t{0})) ||
        al_truthy(xav_a64_tcm_nt5_p(tcm, int64_t{0})))) {
      return int64_t{0};
    } else {
      return np0a;
    }
  }();
  const auto [wr, wsl] = [&]() -> std::tuple<AlVal, AlVal> {
    if (al_truthy(is_bl)) {
      return xav_a64_sa_bl_wr_info(tgt, imap, s, i, sp_off);
    } else {
      return std::make_tuple(int64_t{31}, int64_t{0});
    }
  }();
  const auto acc0 = al_if((nstin == int64_t{0}), [&]() { return acc; }, [&]() { return al_put(acc, int64_t{5}, (al_at_c<5>(acc) | nstin)); });
  const auto acc1 = al_if((ptcr == int64_t{0}), [&]() { return acc0; }, [&]() { return al_put(acc0, int64_t{7}, xav_a64_sa_tr_or(al_at_c<7>(acc0), ptcr)); });
  const auto nt5 = [&]() -> AlVal {
    if (al_is_vec(sv) &&
      ((al_at_c<0>(sv) & int64_t{2199023255552LL}) == int64_t{0}) &&
      al_truthy(xav_a64_sa_in_nt5_p((al_at_c<1>(sv) & int64_t{1023}), p0, p1, fp0, fp1, fph, tc, tcm))) {
      return int64_t{8796093022208LL};
    } else {
      return int64_t{0};
    }
  }();
  const auto nt5_1 = [&]() -> AlVal {
    if (al_is_vec(sv) &&
      ((al_at_c<0>(sv) & int64_t{4398046511104LL}) == int64_t{0}) &&
      al_truthy(xav_a64_sa_in_nt5_p(
        (al_shr(al_at_c<1>(sv), int64_t{10}) & int64_t{1023}),
        p0,
        p1,
        fp0,
        fp1,
        fph,
        tc,
        tcm
      ))) {
      return int64_t{17592186044416LL};
    } else {
      return int64_t{0};
    }
  }();
  const auto spm1 = (xav_a64_spm_pack(
    ((spm & int64_t{1073217536}) | int64_t{536870912}),
    int64_t{0},
    wr,
    int64_t{0},
    (al_shr(spm, int64_t{38}) & int64_t{31})
  ) | (nt5 | nt5_1));
  const auto nhi = ((al_shr(tcm, int64_t{30}) & int64_t{536346624}) | ((((!(nt5 == int64_t{0})) || ((np0 & int64_t{2047}) == int64_t{0})) ? int64_t{1} : int64_t{0}) | (((!(nt5_1 == int64_t{0})) || ((al_shr(np0, int64_t{12}) & int64_t{2047}) == int64_t{0})) ? int64_t{2} : int64_t{0})));
  const auto tcm1 = ((((tcm & int64_t{1073741823}) & int64_t{1073217536}) | int64_t{268435456}) | al_shl(nhi, int64_t{30}));
  const auto so0 = al_if(al_is_null(sp_off), [&]() { return nullptr; }, [&]() { return xav_a64_spoff_del_mask(sp_off, int64_t{524287}); });
  const auto so1 = al_if((wsl < int64_t{0}), [&]() { return al_put(al_if(al_is_null(so0), [&]() { return AlMap{}; }, [&]() { return so0; }), int64_t{200}, wsl); }, [&]() { return so0; });
  return std::make_tuple(std::vector<AlVal>{np0, np1, nfp0, nfp1, nfph, spm1, tcm1, ntc, so1}, acc1);
}

/// Step a terminator branch (`b`, `bcond`, `cbz`, `cbnz`, `tbz`, `tbnz`, `br`) in `xav-a64-sa-blk-step`, folding
/// direct or indirect tail transfers into `acc` and returning `(values st-out acc1 dead-p)`.
// local
[[nodiscard]] std::tuple<std::vector<AlVal>, std::vector<AlVal>, bool> xav_a64_sa_step_branch(std::vector<AlVal> fctx, AlSym op, std::vector<AlVal> ins, int64_t s, int64_t i, int64_t p0, int64_t p1, int64_t p2, int64_t p3, int64_t p4, int64_t p5, int64_t fp0, int64_t fp1, int64_t fph, int64_t spm, int64_t tcm, auto tc, auto sp_sa, int64_t sp_unk, int64_t sp_rel, auto sp_off, int64_t x0k, std::vector<AlVal> acc) {
  const auto imap = al_at_c<0>(fctx);
  const auto st_out = std::vector<AlVal>{
    p0,
    p1,
    p2,
    p3,
    p4,
    p5,
    fp0,
    fp1,
    fph,
    spm,
    tcm,
    tc,
    sp_sa,
    sp_unk,
    sp_rel,
    sp_off,
    x0k,
  };
  if (al_eq(op, al_sym("br"))) {
    if (al_truthy(xav_a64_match_jtbl_br_p(imap, i, xav_i1(ins))) ||
      (xav_a64_catch_unwind_len(imap, s, al_fx_add(i, int64_t{1})) > int64_t{0})) {
      return std::make_tuple(st_out, acc, true);
    } else {
      const auto ar = xav_a64_sa_ind_call_arity(
        imap,
        al_fx_sub(i, int64_t{1}),
        al_if((al_fx_sub(i, int64_t{16}) > s), [&]() { return al_fx_sub(i, int64_t{16}); }, [&]() { return s; })
      );
      const auto cs = xav_a64_sa_cstin_for(al_at_c<5>(fctx), al_at_c<7>(fctx), ar);
      const auto [np0, np1, nfp0, nfp1, nfph, ntc, nstin, ptcr] = xav_a64_sa_call_effect(
        std::vector<AlVal>{
          al_at_c<3>(fctx),
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          cs,
          int64_t{-281474976710657LL},
          (((cs & int64_t{512}) == int64_t{0}) ? int64_t{0} : int64_t{8589934591LL}),
        },
        int64_t{0},
        p0,
        p1,
        fp0,
        fp1,
        fph,
        tc,
        nullptr,
        int64_t{0},
        al_at_c<6>(fctx)
      );
      const auto acc0 = al_if((nstin == int64_t{0}), [&]() { return acc; }, [&]() { return al_put(acc, int64_t{5}, (al_at_c<5>(acc) | nstin)); });
      const auto acc0b = al_if((ptcr == int64_t{0}), [&]() { return acc0; }, [&]() { return al_put(acc0, int64_t{7}, xav_a64_sa_tr_or(al_at_c<7>(acc0), ptcr)); });
      const auto nt5 = (((al_at_c<3>(fctx) & int64_t{2199023255552LL}) == int64_t{0}) &&
        ((np0 & int64_t{1023}) == int64_t{0}));
      const auto nt5_1 = (((al_at_c<3>(fctx) & int64_t{4398046511104LL}) == int64_t{0}) &&
        ((al_shr(np0, int64_t{12}) & int64_t{1023}) == int64_t{0}));
      const auto acc1 = xav_a64_sa_acc_ret(
        np0,
        np1,
        nfp0,
        nfp1,
        nfph,
        ntc,
        int64_t{-281474976710657LL},
        nt5,
        nt5_1,
        al_at_c<4>(fctx),
        acc0b
      );
      return std::make_tuple(st_out, acc1, true);
    }
  } else {
    const auto tgt = [&]() -> AlVal {
      const auto xar_case_k = op;
      if (al_equal(xar_case_k, al_sym("b"))) {
        return xav_i1(ins);
      } else if (al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbnz"))) {
        return xav_i3(ins);
      } else {
        return xav_i2(ins);
      }
    }();
    if (al_is_str(tgt) &&
      (!(al_has(al_at_c<1>(fctx), xav_lbl_key(tgt)))) &&
      (!al_truthy(xav_a64_trap_lbl_p(tgt)))) {
      const auto [_u, sv, rt_pm] = xav_a64_sa_resolve_tgt(
        tgt,
        al_at_c<2>(fctx),
        al_at_c<3>(fctx),
        al_at_c<5>(fctx),
        al_at_c<7>(fctx),
        imap,
        i
      );
      const auto st_p = (al_equal(tgt, "rt_call_clo") ||
        al_equal(tgt, "rt_b_funcall") ||
        al_equal(tgt, "rt_b_apply"));
      const auto [np0, np1, nfp0, nfp1, nfph, ntc, nstin, ptcr] = xav_a64_sa_call_effect(
        sv,
        rt_pm,
        p0,
        p1,
        fp0,
        fp1,
        fph,
        tc,
        st_p,
        [&]() -> AlVal {
          if (al_truthy(st_p)) {
            return xav_a64_sa_staged_prov(
              tgt,
              imap,
              s,
              i,
              al_if(al_is_null(sv), [&]() { return int64_t{0}; }, [&]() { return (al_at_c<5>(sv) & int64_t{1023}); }),
              sp_sa,
              sp_unk,
              sp_off
            );
          } else {
            return int64_t{0};
          }
        }(),
        al_at_c<6>(fctx)
      );
      const auto acc0 = al_if((nstin == int64_t{0}), [&]() { return acc; }, [&]() { return al_put(acc, int64_t{5}, (al_at_c<5>(acc) | nstin)); });
      const auto acc0b = al_if((ptcr == int64_t{0}), [&]() { return acc0; }, [&]() { return al_put(acc0, int64_t{7}, xav_a64_sa_tr_or(al_at_c<7>(acc0), ptcr)); });
      const auto tk = al_if((al_is_vec(sv) && (al_len(sv) >= int64_t{7})), [&]() { return al_at_c<6>(sv); }, [&]() { return int64_t{-281474976710657LL}; });
      const auto nt5 = al_and(
        al_is_vec(sv),
        [&]() -> AlVal {
          return al_and(
            ((al_at_c<0>(sv) & int64_t{2199023255552LL}) == int64_t{0}),
            [&]() -> AlVal {
              return xav_a64_sa_in_nt5_p((al_at_c<1>(sv) & int64_t{1023}), p0, p1, fp0, fp1, fph, tc, tcm);
            }
          );
        }
      );
      const auto nt5_1 = al_and(
        al_is_vec(sv),
        [&]() -> AlVal {
          return al_and(
            ((al_at_c<0>(sv) & int64_t{4398046511104LL}) == int64_t{0}),
            [&]() -> AlVal {
              return xav_a64_sa_in_nt5_p(
                (al_shr(al_at_c<1>(sv), int64_t{10}) & int64_t{1023}),
                p0,
                p1,
                fp0,
                fp1,
                fph,
                tc,
                tcm
              );
            }
          );
        }
      );
      const auto acc1 = xav_a64_sa_acc_ret(
        np0,
        np1,
        nfp0,
        nfp1,
        nfph,
        ntc,
        tk,
        nt5,
        nt5_1,
        al_at_c<4>(fctx),
        acc0b
      );
      return std::make_tuple(st_out, acc1, al_eq(op, al_sym("b")));
    } else {
      return std::make_tuple(st_out, acc, (al_eq(op, al_sym("b")) && al_is_str(tgt) && al_truthy(xav_a64_trap_lbl_p(tgt))));
    }
  }
}

/// Step `(spm, sp-off, tcm)` across `(adr-lbl d lbl)` or `(adr-lbl-add d lbl add)` in `xav-a64-sa-blk-step`.
// local
[[nodiscard]] std::tuple<int64_t, AlVal, int64_t> xav_a64_sa_step_adr(AlSym op, std::vector<AlVal> ins, std::vector<AlVal> imap, int64_t s, int64_t i, int64_t spm, auto sp_off, int64_t tcm, XaiStrIntMap xlens, int64_t fn_fl) {
  const auto d = xav_i1(ins);
  const auto spm0 = [&]() -> AlVal {
    if ((!((fn_fl & int64_t{2}) == int64_t{0})) ||
      al_equal(d, int64_t{0}) ||
      al_equal(d, int64_t{1}) ||
      al_equal(d, int64_t{11})) {
      return xav_a64_spm_meta_step(op, ins, imap, s, i, spm, d);
    } else {
      return spm;
    }
  }();
  const auto nt_ok = (al_eq(op, al_sym("adr-lbl")) ||
    ((!((xav_i3(ins) & int64_t{7}) == int64_t{5})) &&
      (!((xav_i3(ins) & int64_t{7}) == int64_t{1}))));
  const auto spm1 = [&]() -> AlVal {
    if (al_equal(d, int64_t{0})) {
      if (al_truthy(nt_ok)) {
        return (spm0 | int64_t{8796093022208LL});
      } else {
        return (spm0 & int64_t{26388279066623LL});
      }
    } else if (al_equal(d, int64_t{1})) {
      if (al_truthy(nt_ok)) {
        return (spm0 | int64_t{17592186044416LL});
      } else {
        return (spm0 & int64_t{17592186044415LL});
      }
    } else {
      return spm0;
    }
  }();
  const auto so0 = al_if(al_is_null(sp_off), [&]() { return nullptr; }, [&]() { return xav_a64_spoff_del(sp_off, d); });
  const auto so1 = [&]() -> AlVal {
    if (al_eq(op, al_sym("adr-lbl-add")) &&
      al_truthy(fixnump(d)) &&
      (d >= int64_t{0}) &&
      (d < int64_t{30}) &&
      al_equal(xav_i3(ins), int64_t{2}) &&
      al_is_str(xav_i2(ins)) &&
      al_truthy(xav_amir_user_ns_p(xav_i2(ins), "xstr_"))) {
      const auto bl = al_map_get_or(xlens, xav_i2(ins), int64_t{-1});
      if ((bl > int64_t{0}) && (bl <= int64_t{16777215})) {
        return al_put(al_if(al_is_null(so0), [&]() { return AlMap{}; }, [&]() { return so0; }), al_fx_add(int64_t{300}, d), al_fx_sub(int64_t{-281474976720000LL}, bl));
      } else {
        return so0;
      }
    } else if (al_eq(op, al_sym("adr-lbl")) &&
      al_truthy(fixnump(d)) &&
      (d >= int64_t{0}) &&
      (d < int64_t{30}) &&
      al_is_str(xav_i2(ins)) &&
      al_truthy(xav_amir_user_ns_p(xav_i2(ins), "xba_dfk_"))) {
      return al_put(al_if(al_is_null(so0), [&]() { return AlMap{}; }, [&]() { return so0; }), al_fx_add(int64_t{300}, d), int64_t{-281474976710667LL});
    } else {
      return so0;
    }
  }();
  const auto tcm1 = al_if(al_truthy(fixnump(d)), [&]() { return xav_a64_tcm_set_nt5(tcm, d, nt_ok); }, [&]() { return tcm; });
  return std::make_tuple(spm1, so1, tcm1);
}

/// Build merged `(100..104)` discriminant correlation preserving `ca`'s correlation against `cb`/`eb`/`sa-b`, or nil.
[[nodiscard]] AlVal xav_a64_merge_disc_keep(XaiIntIntMap c1, XaiIntIntMap ca, XaiIntIntMap cb, XaiIntIntMap eb, int64_t sa_b) {
  if (!(al_has(ca, int64_t{100}) && al_has(ca, int64_t{101}))) {
    return nullptr;
  } else {
    const auto k = al_get(ca, int64_t{100});
    const auto w = al_get(ca, int64_t{101});
    const auto dr0 = al_map_get_or(ca, int64_t{102}, int64_t{0});
    const auto dm = al_map_get_or(ca, int64_t{104}, xav_bit(dr0));
    const auto clean_b = ((w < int64_t{0}) ? ((al_map_get_or(eb, w, int64_t{0}) & int64_t{18}) == int64_t{0}) : ((sa_b & w) == int64_t{0}));
    const auto same_b = (al_has(cb, int64_t{100}) &&
      al_has(cb, int64_t{101}) &&
      (al_get(cb, int64_t{100}) == k) &&
      (al_get(cb, int64_t{101}) == w));
    const auto dmb = al_if(al_truthy(same_b), [&]() { return (dm & al_map_get_or(cb, int64_t{104}, xav_bit(al_map_get_or(cb, int64_t{102}, int64_t{0})))); }, [&]() { return int64_t{0}; });
    const auto mr = xav_a64_disc_match_dr(dm, cb, k);
    const auto ndm = [&]() -> AlVal {
      if (al_truthy(clean_b)) {
        return dm;
      } else if (dmb > int64_t{0}) {
        return dmb;
      } else if (mr >= int64_t{0}) {
        return xav_bit(mr);
      } else {
        return int64_t{0};
      }
    }();
    if (ndm == int64_t{0}) {
      return nullptr;
    } else {
      const auto dr = al_if((!((ndm & xav_bit(dr0)) == int64_t{0})), [&]() { return dr0; }, [&]() { return xav_a64_first_bit(ndm, int64_t{0}); });
      const auto m0 = al_put(al_put(al_put(c1, int64_t{100}, k), int64_t{101}, w), int64_t{102}, dr);
      const auto m = al_if((!(ndm == xav_bit(dr))), [&]() { return al_put(m0, int64_t{104}, ndm); }, [&]() { return m0; });
      if (al_has(ca, int64_t{103}) &&
        al_truthy([&]() -> AlVal {
          const auto sw = al_get(ca, int64_t{103});
          return al_or(
            ((al_map_get_or(eb, sw, int64_t{0}) & int64_t{18}) == int64_t{0}),
            [&]() -> AlVal {
              return al_or(
                al_and(
                  same_b,
                  [&]() -> AlVal {
                    return ((dmb > int64_t{0}) &&
                      ((ndm & (dmb ^ int64_t{1073741823})) == int64_t{0}) &&
                      al_has(cb, int64_t{103}) &&
                      (al_get(cb, int64_t{103}) == sw));
                  }
                ),
                [&]() -> AlVal {
                  return al_and(
                    (ndm == xav_bit(dr)),
                    [&]() -> AlVal {
                      return al_and(
                        al_has(cb, dr),
                        [&]() -> AlVal {
                          return al_and(xav_a64_k48_p(al_get(cb, dr)), [&]() -> AlVal { return (al_get(cb, dr) == k); });
                        }
                      );
                    }
                  );
                }
              );
            }
          );
        }())) {
        return al_put(m, int64_t{103}, al_get(ca, int64_t{103}));
      } else {
        return m;
      }
    }
  }
}

/// Find a register `r` in 30-bit mask `dm` whose exact 48-bit constant in `cb` equals `k`, or `-1`.
[[nodiscard]] int64_t xav_a64_disc_match_dr(int64_t dm, XaiIntIntMap cb, int64_t k) {
  if (dm == int64_t{0}) {
    return int64_t{-1};
  } else {
    const auto r = xav_a64_first_bit(dm, int64_t{0});
    if (al_has(cb, r) && al_truthy(xav_a64_k48_p(al_get(cb, r))) && (al_get(cb, r) == k)) {
      return r;
    } else {
      return xav_a64_disc_match_dr((dm & al_fx_sub(dm, int64_t{1})), cb, k);
    }
  }
}

/// Record `(100 -> k-err, 101 -> 1<<d, 102 -> d1)` in `nc` when `imap[idx-1..idx]` is a paired same-condition `csel`
/// (`csel d1 t1 f1 cc; csel d s1 s2 cc`) choosing between two distinct 48-bit constants `(kt, kf)` in `d1` and one
/// static-tainted vs one clean arm in `d`.
[[nodiscard]] XaiIntIntMap xav_a64_csel_disc_consts(std::vector<AlVal> ins, std::vector<AlVal> st, std::vector<AlVal> ctx, XaiIntIntMap nc, int64_t idx) {
  const auto imap = al_at_c<3>(ctx);
  const auto d = xav_i1(ins);
  const auto s1 = xav_i2(ins);
  const auto s2 = xav_i3(ins);
  const auto cc = xav_i4(ins);
  if (!((idx > int64_t{0}) &&
    al_is_vec(imap) &&
    al_is_str(cc) &&
    al_truthy(fixnump(d)) &&
    (d >= int64_t{0}) &&
    (d < int64_t{30}))) {
    return nc;
  } else {
    const auto pv = al_at(imap, al_fx_sub(idx, int64_t{1}));
    if (!(al_eq(al_head(pv), al_sym("csel")) && al_equal(xav_i4(pv), cc))) {
      return nc;
    } else {
      const auto d1 = xav_i1(pv);
      const auto t1 = xav_i2(pv);
      const auto f1 = xav_i3(pv);
      if (!(al_truthy(fixnump(d1)) &&
        (d1 >= int64_t{0}) &&
        (d1 < int64_t{30}) &&
        (!(d1 == d)) &&
        (!(al_equal(d1, s1))) &&
        (!(al_equal(d1, s2))) &&
        al_truthy(fixnump(t1)) &&
        (t1 >= int64_t{0}) &&
        (t1 < int64_t{30}) &&
        al_truthy(fixnump(f1)) &&
        (f1 >= int64_t{0}) &&
        (f1 < int64_t{30}))) {
        return nc;
      } else {
        const auto lim = al_if((al_fx_sub(idx, int64_t{16}) > int64_t{0}), [&]() { return al_fx_sub(idx, int64_t{16}); }, [&]() { return int64_t{0}; });
        const auto kt = xav_a64_sa_find_k48(imap, al_fx_sub(idx, int64_t{2}), lim, t1);
        const auto kf = xav_a64_sa_find_k48(imap, al_fx_sub(idx, int64_t{2}), lim, f1);
        const auto sa = ((al_at_c<25>(st) & int64_t{1073741823}) | al_shr(al_at_c<25>(st), int64_t{30}));
        const auto t_sa = al_and(
          fixnump(s1),
          [&]() -> AlVal {
            return ((s1 >= int64_t{0}) && (s1 < int64_t{30}) && (!((sa & xav_bit(s1)) == int64_t{0})));
          }
        );
        const auto f_sa = al_and(
          fixnump(s2),
          [&]() -> AlVal {
            return ((s2 >= int64_t{0}) && (s2 < int64_t{30}) && (!((sa & xav_bit(s2)) == int64_t{0})));
          }
        );
        if (!(al_truthy(xav_a64_k48_p(kt)) && al_truthy(xav_a64_k48_p(kf)) && (!(kt == kf)))) {
          return nc;
        } else if ((!al_truthy(t_sa)) && al_truthy(f_sa)) {
          return al_put(al_put(al_put(xav_a64_del_disc_consts(nc), int64_t{100}, kf), int64_t{101}, xav_bit(d)), int64_t{102}, d1);
        } else if (al_truthy(t_sa) && (!al_truthy(f_sa))) {
          return al_put(al_put(al_put(xav_a64_del_disc_consts(nc), int64_t{100}, kt), int64_t{101}, xav_bit(d)), int64_t{102}, d1);
        } else {
          return nc;
        }
      }
    }
  }
}

/// Record `(391 -> k-err, 392 -> 1<<d, 393 -> d1)` in `so0` when `imap[i-1..i]` is a paired same-condition `csel`
/// (`csel d1 t1 f1 cc; csel d s1 s2 cc`) choosing between two distinct 48-bit constants `(kt, kf)` in `d1` and one
/// static-generated (`gen` bit 10) vs one non-`gen` arm in `d`.
// local
[[nodiscard]] AlVal xav_a64_sa_csel_pair_so(std::vector<AlVal> imap, int64_t s, int64_t i, int64_t d, auto s1, auto s2, AlVal cc, int64_t p0, int64_t p1, int64_t p2, int64_t p3, int64_t p4, int64_t p5, auto so0) {
  if ((i <= s) || (!al_is_str(cc))) {
    return so0;
  } else {
    const auto pv = al_at(imap, al_fx_sub(i, int64_t{1}));
    if (!(al_eq(al_head(pv), al_sym("csel")) && al_equal(xav_i4(pv), cc))) {
      return so0;
    } else {
      const auto d1 = xav_i1(pv);
      const auto t1 = xav_i2(pv);
      const auto f1 = xav_i3(pv);
      if (!(al_truthy(fixnump(d1)) &&
        (d1 >= int64_t{0}) &&
        (d1 < int64_t{30}) &&
        (!(d1 == d)) &&
        (!(al_equal(d1, s1))) &&
        (!(al_equal(d1, s2))) &&
        al_truthy(fixnump(t1)) &&
        (t1 >= int64_t{0}) &&
        (t1 < int64_t{30}) &&
        al_truthy(fixnump(f1)) &&
        (f1 >= int64_t{0}) &&
        (f1 < int64_t{30}))) {
        return so0;
      } else {
        const auto lim = al_if((al_fx_sub(i, int64_t{16}) > s), [&]() { return al_fx_sub(i, int64_t{16}); }, [&]() { return s; });
        const auto kt = xav_a64_sa_find_k48(imap, al_fx_sub(i, int64_t{2}), lim, t1);
        const auto kf = xav_a64_sa_find_k48(imap, al_fx_sub(i, int64_t{2}), lim, f1);
        const auto g1 = (xav_a64_p_get(s1, p0, p1, p2, p3, p4, p5) & int64_t{1024});
        const auto g2 = (xav_a64_p_get(s2, p0, p1, p2, p3, p4, p5) & int64_t{1024});
        if (!(al_truthy(xav_a64_k48_p(kt)) && al_truthy(xav_a64_k48_p(kf)) && (!(kt == kf)))) {
          return so0;
        } else if ((g1 == int64_t{0}) && (!(g2 == int64_t{0}))) {
          return al_put(al_put(al_put(al_if(al_is_null(so0), [&]() { return AlMap{}; }, [&]() { return so0; }), int64_t{391}, kf), int64_t{392}, xav_bit(d)), int64_t{393}, d1);
        } else if ((!(g1 == int64_t{0})) && (g2 == int64_t{0})) {
          return al_put(al_put(al_put(al_if(al_is_null(so0), [&]() { return AlMap{}; }, [&]() { return so0; }), int64_t{391}, kt), int64_t{392}, xav_bit(d)), int64_t{393}, d1);
        } else {
          return so0;
        }
      }
    }
  }
}

/// Step one 2-source GPR ALU / `csel` instruction in `xav-a64-sa-blk-step`, returning `(values v spm1 tcm1 so1 xk1)`.
// local
[[nodiscard]] std::tuple<int64_t, int64_t, int64_t, AlVal, int64_t> xav_a64_sa_step_alu2(auto op, std::vector<AlVal> ins, std::vector<AlVal> imap, int64_t s, int64_t i, int64_t d, int64_t p0, int64_t p1, int64_t p2, int64_t p3, int64_t p4, int64_t p5, int64_t spm, int64_t tcm, auto sp_off, int64_t x0k, bool has_wr) {
  const auto s1 = xav_i2(ins);
  const auto s2 = xav_i3(ins);
  const auto db = xav_bit(d);
  const auto k = (db ^ int64_t{2147483647});
  const auto bm = (al_if((al_truthy(fixnump(s1)) && (s1 >= int64_t{0}) && (s1 < int64_t{31})), [&]() { return xav_bit(s1); }, [&]() { return int64_t{0}; }) | al_if((al_truthy(fixnump(s2)) && (s2 >= int64_t{0}) && (s2 < int64_t{31})), [&]() { return xav_bit(s2); }, [&]() { return int64_t{0}; }));
  const auto v = (xav_a64_p_get(s1, p0, p1, p2, p3, p4, p5) | xav_a64_p_get(s2, p0, p1, p2, p3, p4, p5));
  const auto ns0 = ((spm & (k | int64_t{35182224605184LL})) | int64_t{536870912});
  const auto ns1 = al_if(((!((spm & bm) == int64_t{0})) || al_equal(s1, int64_t{31}) || al_equal(s2, int64_t{31})), [&]() { return (ns0 | db); }, [&]() { return ns0; });
  const auto ns = al_if((has_wr || (d == int64_t{0}) || (d == int64_t{1}) || (d == int64_t{11})), [&]() { return xav_a64_spm_meta_step(al_narrow<AlSym>(op), ins, imap, s, i, ns1, d); }, [&]() { return ns1; });
  const auto nt0 = (((tcm & int64_t{1073741823}) & k) | (int64_t{268435456} | (tcm & int64_t{576460751229681664LL})));
  const auto tcm1 = xav_a64_sa_csel_tcm(
    op,
    d,
    s1,
    s2,
    p0,
    p1,
    p2,
    p3,
    p4,
    p5,
    al_if((!(((tcm & int64_t{1073741823}) & bm) == int64_t{0})), [&]() { return (nt0 | db); }, [&]() { return nt0; })
  );
  const auto so0 = al_if(al_is_null(sp_off), [&]() { return nullptr; }, [&]() { return xav_a64_spoff_del(sp_off, d); });
  const auto so1 = al_if(al_eq(op, al_sym("csel")), [&]() { return xav_a64_sa_csel_pair_so(imap, s, i, d, s1, s2, xav_i4(ins), p0, p1, p2, p3, p4, p5, so0); }, [&]() { return so0; });
  return std::make_tuple(v, ns, tcm1, so1, ((d == int64_t{0}) ? int64_t{-281474976710657LL} : x0k));
}

/// Compute `x0k` after a 1-source ALU op writing `d` from `sr` (propagating `sp-off[390]` on `mov-rr 0 1` across blocks).
// local
[[nodiscard]] int64_t xav_a64_sa_alu1_x0k(AlSym op, int64_t d, auto sr, std::vector<AlVal> imap, int64_t i, auto sp_off, int64_t x0k) {
  if (!(d == int64_t{0})) {
    return x0k;
  } else if (al_eq(op, al_sym("mov-rr")) &&
    al_equal(sr, int64_t{1}) &&
    (!al_is_null(sp_off)) &&
    al_has(sp_off, int64_t{390})) {
    return al_narrow<int64_t>(al_get(sp_off, int64_t{390}));
  } else if (al_eq(op, al_sym("mov-rr")) &&
    al_truthy(fixnump(sr)) &&
    (sr >= int64_t{0}) &&
    (sr < int64_t{30})) {
    return xav_a64_sa_find_k48(
      imap,
      al_fx_sub(i, int64_t{1}),
      al_if((al_fx_sub(i, int64_t{12}) > int64_t{0}), [&]() { return al_fx_sub(i, int64_t{12}); }, [&]() { return int64_t{0}; }),
      sr
    );
  } else {
    return int64_t{-281474976710657LL};
  }
}

/// Resolve `x1` error-discriminant `x0` constant at `ret`: direct `x0k`, else `sp-off[391]` when `(391, 392, 393=0)` covers `x1`.
// local
[[nodiscard]] int64_t xav_a64_sa_ret_errk(int64_t x0k, auto sp_off) {
  if (al_truthy(xav_a64_k48_p(x0k))) {
    return x0k;
  } else if ((!al_is_null(sp_off)) &&
    al_has(sp_off, int64_t{391}) &&
    al_has(sp_off, int64_t{392}) &&
    (al_map_get_or(sp_off, int64_t{393}, int64_t{1}) == int64_t{0}) &&
    (!((al_get(sp_off, int64_t{392}) & int64_t{2}) == int64_t{0}))) {
    return al_narrow<int64_t>(al_get(sp_off, int64_t{391}));
  } else {
    return x0k;
  }
}

/// Step provenance state across block `imap[i..e)` (where `fctx` is `(vec imap l2b sums clo-gen ret-m clo-stin tc-probe clo-astin)`),
/// accumulating return, downward-store, TC-read, and `x0`-discriminant summary into 8-vec `acc`.
// local
[[nodiscard]] std::tuple<std::vector<AlVal>, std::vector<AlVal>, bool> xav_a64_sa_blk_step(std::vector<AlVal> fctx, int64_t s, int64_t i, int64_t e, int64_t p0, int64_t p1, int64_t p2, int64_t p3, int64_t p4, int64_t p5, int64_t fp0, int64_t fp1, int64_t fph, int64_t spm, int64_t tcm, auto tc, auto sp_sa, int64_t sp_unk, int64_t sp_rel, auto sp_off, int64_t x0k, std::vector<AlVal> acc) {
  if (i >= e) {
    return std::make_tuple(std::vector<AlVal>{
      p0,
      p1,
      p2,
      p3,
      p4,
      p5,
      fp0,
      fp1,
      fph,
      spm,
      tcm,
      tc,
      sp_sa,
      sp_unk,
      sp_rel,
      sp_off,
      x0k,
    }, acc, false);
  } else {
    const auto imap = al_at_c<0>(fctx);
    const auto ins = al_at(imap, i);
    const auto op = al_head(ins);
    const auto fn_fl = al_at_c<9>(fctx);
    const auto is_ro = (!((fn_fl & int64_t{1}) == int64_t{0}));
    const auto has_wr = (!((fn_fl & int64_t{2}) == int64_t{0}));
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("lbl")) || al_equal(xar_case_k, al_sym("cmp-i")) || al_equal(xar_case_k, al_sym("cmp-r")) || al_equal(xar_case_k, al_sym("tst-bm")) || al_equal(xar_case_k, al_sym("cmp-sp")) || al_equal(xar_case_k, al_sym("ccmp-i")) || al_equal(xar_case_k, al_sym("nop")) || al_equal(xar_case_k, al_sym("align32")) || al_equal(xar_case_k, al_sym("fcmp-d")) || al_equal(xar_case_k, al_sym("fcmp-s")) || al_equal(xar_case_k, al_sym("cmn-i")) || al_equal(xar_case_k, al_sym("cmn-r")) || al_equal(xar_case_k, al_sym("tst-r")) || al_equal(xar_case_k, al_sym("cmp-r-lsl"))) {
      return xav_a64_sa_blk_step(
        fctx,
        s,
        al_fx_add(i, int64_t{1}),
        e,
        p0,
        p1,
        p2,
        p3,
        p4,
        p5,
        fp0,
        fp1,
        fph,
        spm,
        tcm,
        tc,
        sp_sa,
        sp_unk,
        sp_rel,
        sp_off,
        x0k,
        acc
      );
    } else if (al_equal(xar_case_k, al_sym("mov-rr")) || al_equal(xar_case_k, al_sym("add-i")) || al_equal(xar_case_k, al_sym("sub-i")) || al_equal(xar_case_k, al_sym("and-bm")) || al_equal(xar_case_k, al_sym("ubfm")) || al_equal(xar_case_k, al_sym("sbfm")) || al_equal(xar_case_k, al_sym("add-i12")) || al_equal(xar_case_k, al_sym("sub-i12")) || al_equal(xar_case_k, al_sym("adds-i")) || al_equal(xar_case_k, al_sym("subs-i")) || al_equal(xar_case_k, al_sym("orr-bm")) || al_equal(xar_case_k, al_sym("eor-bm")) || al_equal(xar_case_k, al_sym("neg-r")) || al_equal(xar_case_k, al_sym("mvn-r"))) {
      const auto d = xav_i1(ins);
      const auto sr = xav_i2(ins);
      const auto [sr1, so1a] = xav_a64_sa_step_sp_alu(op, ins, d, sr, sp_rel, sp_off, fn_fl);
      const auto so1r = [&]() -> AlVal {
        if (al_eq(op, al_sym("mov-rr")) &&
          (!al_is_null(so1a)) &&
          al_has(so1a, int64_t{391}) &&
          al_has(so1a, int64_t{392}) &&
          al_has(so1a, int64_t{393}) &&
          al_truthy(fixnump(d)) &&
          (d >= int64_t{0}) &&
          (d < int64_t{30}) &&
          al_equal(sr, al_get(so1a, int64_t{393})) &&
          (!(d == sr))) {
          return al_put(so1a, int64_t{393}, d);
        } else {
          return so1a;
        }
      }();
      const auto so1b = al_if((al_eq(op, al_sym("mov-rr")) && al_equal(d, int64_t{1})), [&]() { return xav_a64_sa_alu1_spoff(op, imap, i, d, sr, so1r); }, [&]() { return so1r; });
      const auto so1 = al_if(al_truthy(is_ro), [&]() { return xav_a64_sa_step_ro_ubnd(op, ins, imap, i, sp_off, so1b); }, [&]() { return so1b; });
      if (al_truthy(fixnump(d)) && (d >= int64_t{0}) && (d < int64_t{30})) {
        const auto db = xav_bit(d);
        const auto k = (db ^ int64_t{2147483647});
        const auto sb = al_if((al_truthy(fixnump(sr)) && (sr >= int64_t{0}) && (sr < int64_t{31})), [&]() { return xav_bit(sr); }, [&]() { return int64_t{0}; });
        const auto v = [&]() -> AlVal {
          if (al_eq(op, al_sym("and-bm")) &&
            (xav_i4(ins) <= int64_t{15}) &&
            ((al_fx_add(xav_i4(ins), (al_fx_sub(int64_t{64}, xav_i3(ins)) & int64_t{63})) < int64_t{16}) ||
              (xav_i3(ins) == int64_t{61}))) {
            return int64_t{0};
          } else {
            return xav_a64_p_get(sr, p0, p1, p2, p3, p4, p5);
          }
        }();
        const auto is_bm = (al_eq(op, al_sym("and-bm")) || al_eq(op, al_sym("ubfm")) || al_eq(op, al_sym("sbfm")));
        const auto ns0 = ((spm & (k | int64_t{35182224605184LL})) | int64_t{536870912});
        const auto ns1 = al_if(((!((spm & sb) == int64_t{0})) || (al_equal(sr, int64_t{31}) && (!al_truthy(is_bm)))), [&]() { return (ns0 | db); }, [&]() { return ns0; });
        const auto ns = al_if((al_truthy(has_wr) || (d == int64_t{0}) || (d == int64_t{1}) || (d == int64_t{11})), [&]() { return xav_a64_spm_meta_step(op, ins, imap, s, i, ns1, d); }, [&]() { return ns1; });
        const auto nt = [&]() -> AlVal {
          if ((v == int64_t{0}) &&
            (((tcm & int64_t{1073741823}) & (db | sb)) == int64_t{0}) &&
            ((d >= int64_t{29}) || (!((al_shr(tcm, int64_t{30}) & db) == int64_t{0})))) {
            return tcm;
          } else {
            return xav_a64_sa_alu1_tcm(op, ins, d, sr, v, is_bm, tcm);
          }
        }();
        const auto xk1 = xav_a64_sa_alu1_x0k(op, d, sr, imap, i, sp_off, x0k);
        if (v == xav_a64_p_get(d, p0, p1, p2, p3, p4, p5)) {
          return xav_a64_sa_blk_step(
            fctx,
            s,
            al_fx_add(i, int64_t{1}),
            e,
            p0,
            p1,
            p2,
            p3,
            p4,
            p5,
            fp0,
            fp1,
            fph,
            ns,
            nt,
            tc,
            sp_sa,
            sp_unk,
            sr1,
            so1,
            xk1,
            acc
          );
        } else {
          const auto [q0, q1, q2, q3, q4, q5] = xav_a64_p_set(d, v, p0, p1, p2, p3, p4, p5);
          return xav_a64_sa_blk_step(
            fctx,
            s,
            al_fx_add(i, int64_t{1}),
            e,
            q0,
            q1,
            q2,
            q3,
            q4,
            q5,
            fp0,
            fp1,
            fph,
            ns,
            nt,
            tc,
            sp_sa,
            sp_unk,
            sr1,
            so1,
            xk1,
            acc
          );
        }
      } else {
        return xav_a64_sa_blk_step(
          fctx,
          s,
          al_fx_add(i, int64_t{1}),
          e,
          p0,
          p1,
          p2,
          p3,
          p4,
          p5,
          fp0,
          fp1,
          fph,
          spm,
          tcm,
          tc,
          sp_sa,
          sp_unk,
          sr1,
          so1,
          x0k,
          acc
        );
      }
    } else if (al_equal(xar_case_k, al_sym("ldur-x")) || al_equal(xar_case_k, al_sym("ldr-x")) || al_equal(xar_case_k, al_sym("ldr-w")) || al_equal(xar_case_k, al_sym("ldur-w")) || al_equal(xar_case_k, al_sym("ldr-b")) || al_equal(xar_case_k, al_sym("ldur-b")) || al_equal(xar_case_k, al_sym("ldr-h")) || al_equal(xar_case_k, al_sym("ldur-h")) || al_equal(xar_case_k, al_sym("ldrsw-x")) || al_equal(xar_case_k, al_sym("ldursw-x"))) {
      const auto d = xav_i1(ins);
      if (al_truthy(fixnump(d)) && (d >= int64_t{0}) && (d < int64_t{30})) {
        const auto k = (xav_bit(d) ^ int64_t{2147483647});
        const auto w = al_if((al_eq(op, al_sym("ldur-x")) || al_eq(op, al_sym("ldr-x"))), [&]() { return int64_t{8}; }, [&]() { return xav_a64_load_width(op); });
        const auto off = al_if((al_eq(op, al_sym("ldur-x")) || al_eq(op, al_sym("ldr-x"))), [&]() { return xav_i3(ins); }, [&]() { return xav_a64_load_off(ins); });
        const auto ns0 = ((spm & (k | int64_t{35182224605184LL})) | int64_t{536870912});
        const auto spm1a = al_if((al_truthy(has_wr) || (d == int64_t{0}) || (d == int64_t{1}) || (d == int64_t{11})), [&]() { return xav_a64_spm_meta_step(op, ins, imap, s, i, ns0, d); }, [&]() { return ns0; });
        const auto tcm1a = (((tcm & int64_t{1073741823}) & k) | (int64_t{268435456} | (tcm & int64_t{576460751229681664LL})));
        const auto xk1 = ((d == int64_t{0}) ? int64_t{-281474976710657LL} : x0k);
        const auto [so1a, spm1, tcm1] = xav_a64_sa_ld_spoff(op, ins, d, off, sp_off, spm1a, tcm1a, has_wr);
        const auto so1 = al_if(al_truthy(is_ro), [&]() { return xav_a64_sa_step_ro_ubnd(op, ins, imap, i, sp_off, so1a); }, [&]() { return so1a; });
        const auto [v0, tr] = xav_a64_sa_loadw(
          xav_i2(ins),
          off,
          w,
          p0,
          p1,
          p2,
          p3,
          p4,
          p5,
          spm,
          tcm,
          tc,
          sp_sa,
          sp_unk,
          sp_rel,
          sp_off,
          al_at_c<6>(fctx)
        );
        const auto v = [&]() -> AlVal {
          if (al_truthy(xav_a64_sa_str_len_ld_p(
            op,
            off,
            xav_i2(ins),
            al_at_c<8>(fctx),
            spm,
            tcm,
            sp_off,
            imap,
            i
          ))) {
            return int64_t{0};
          } else {
            return v0;
          }
        }();
        const auto acc1 = al_if((tr == int64_t{0}), [&]() { return acc; }, [&]() { return al_put(acc, int64_t{7}, xav_a64_sa_tr_or(al_at_c<7>(acc), tr)); });
        if (v == xav_a64_p_get(d, p0, p1, p2, p3, p4, p5)) {
          return xav_a64_sa_blk_step(
            fctx,
            s,
            al_fx_add(i, int64_t{1}),
            e,
            p0,
            p1,
            p2,
            p3,
            p4,
            p5,
            fp0,
            fp1,
            fph,
            spm1,
            tcm1,
            tc,
            sp_sa,
            sp_unk,
            sp_rel,
            so1,
            xk1,
            acc1
          );
        } else {
          const auto [q0, q1, q2, q3, q4, q5] = xav_a64_p_set(d, v, p0, p1, p2, p3, p4, p5);
          return xav_a64_sa_blk_step(
            fctx,
            s,
            al_fx_add(i, int64_t{1}),
            e,
            q0,
            q1,
            q2,
            q3,
            q4,
            q5,
            fp0,
            fp1,
            fph,
            spm1,
            tcm1,
            tc,
            sp_sa,
            sp_unk,
            sp_rel,
            so1,
            xk1,
            acc1
          );
        }
      } else {
        return xav_a64_sa_blk_step(
          fctx,
          s,
          al_fx_add(i, int64_t{1}),
          e,
          p0,
          p1,
          p2,
          p3,
          p4,
          p5,
          fp0,
          fp1,
          fph,
          spm,
          tcm,
          tc,
          sp_sa,
          sp_unk,
          sp_rel,
          sp_off,
          x0k,
          acc
        );
      }
    } else if (al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("stp-off")) || al_equal(xar_case_k, al_sym("str-d")) || al_equal(xar_case_k, al_sym("stur-d")) || al_equal(xar_case_k, al_sym("stp-d-off")) || al_equal(xar_case_k, al_sym("str-w")) || al_equal(xar_case_k, al_sym("stur-w")) || al_equal(xar_case_k, al_sym("str-b")) || al_equal(xar_case_k, al_sym("stur-b")) || al_equal(xar_case_k, al_sym("str-h")) || al_equal(xar_case_k, al_sym("stur-h")) || al_equal(xar_case_k, al_sym("str-s")) || al_equal(xar_case_k, al_sym("stur-s")) || al_equal(xar_case_k, al_sym("str-q")) || al_equal(xar_case_k, al_sym("stur-q")) || al_equal(xar_case_k, al_sym("stp-q-off")) || al_equal(xar_case_k, al_sym("str-rx")) || al_equal(xar_case_k, al_sym("str-rb")) || al_equal(xar_case_k, al_sym("str-rw")) || al_equal(xar_case_k, al_sym("str-rd")) || al_equal(xar_case_k, al_sym("str-rh"))) {
      const auto [sp1, su1, tc1, st1] = xav_a64_sa_step_store(
        ins,
        imap,
        i,
        p0,
        p1,
        p2,
        p3,
        p4,
        p5,
        fp0,
        fp1,
        fph,
        spm,
        tcm,
        tc,
        sp_sa,
        sp_unk,
        sp_rel,
        sp_off
      );
      const auto st_m = ((st1 & int64_t{1023}) | (((st1 & int64_t{2048}) == int64_t{0}) ? int64_t{0} : int64_t{512}));
      const auto acc0 = al_if((st_m == int64_t{0}), [&]() { return acc; }, [&]() { return al_put(acc, int64_t{5}, (al_at_c<5>(acc) | st_m)); });
      const auto acc1 = al_if(((st1 & int64_t{2048}) == int64_t{0}), [&]() { return acc0; }, [&]() { return al_put(acc0, int64_t{7}, (al_at_c<7>(acc0) | int64_t{4294967296LL})); });
      const auto so1 = xav_a64_sa_spoff_store(op, ins, sp_rel, sp_off, spm, tcm, p0, p1, p2, p3, p4, p5);
      return xav_a64_sa_blk_step(
        fctx,
        s,
        al_fx_add(i, int64_t{1}),
        e,
        p0,
        p1,
        p2,
        p3,
        p4,
        p5,
        fp0,
        fp1,
        fph,
        spm,
        tcm,
        tc1,
        sp1,
        su1,
        sp_rel,
        so1,
        x0k,
        acc1
      );
    } else if (al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbnz")) || al_equal(xar_case_k, al_sym("br"))) {
      return xav_a64_sa_step_branch(
        fctx,
        op,
        ins,
        s,
        i,
        p0,
        p1,
        p2,
        p3,
        p4,
        p5,
        fp0,
        fp1,
        fph,
        spm,
        tcm,
        tc,
        sp_sa,
        sp_unk,
        sp_rel,
        sp_off,
        x0k,
        acc
      );
    } else if (al_equal(xar_case_k, al_sym("movz")) || al_equal(xar_case_k, al_sym("movn")) || al_equal(xar_case_k, al_sym("cset"))) {
      const auto d = xav_i1(ins);
      if (al_truthy(fixnump(d)) && (d >= int64_t{0}) && (d < int64_t{30})) {
        const auto k = (xav_bit(d) ^ int64_t{2147483647});
        const auto so0 = al_if(al_is_null(sp_off), [&]() { return nullptr; }, [&]() { return xav_a64_spoff_del(sp_off, d); });
        const auto so1a = [&]() -> AlVal {
          if ((d == int64_t{1}) &&
            al_eq(op, al_sym("movz")) &&
            (xav_i3(ins) <= int64_t{2}) &&
            (xav_i2(ins) >= int64_t{256})) {
            return al_put(al_if(al_is_null(so0), [&]() { return AlMap{}; }, [&]() { return so0; }), int64_t{390}, al_shl(xav_i2(ins), al_fx_mul(xav_i3(ins), int64_t{16})));
          } else {
            return so0;
          }
        }();
        const auto so1 = al_if(al_truthy(is_ro), [&]() { return xav_a64_sa_step_ro_ubnd(op, ins, imap, i, sp_off, so1a); }, [&]() { return so1a; });
        const auto ns0 = ((spm & (k | int64_t{35182224605184LL})) | int64_t{536870912});
        const auto spm1 = al_if((al_truthy(has_wr) || (d == int64_t{0}) || (d == int64_t{1}) || (d == int64_t{11})), [&]() { return xav_a64_spm_meta_step(op, ins, imap, s, i, ns0, d); }, [&]() { return ns0; });
        const auto tcm1 = [&]() -> AlVal {
          if ((((tcm & int64_t{1073741823}) & xav_bit(d)) == int64_t{0}) &&
            ((d >= int64_t{29}) || (!((al_shr(tcm, int64_t{30}) & xav_bit(d)) == int64_t{0})))) {
            return tcm;
          } else {
            return xav_a64_tcm_set_nt5(
              (((tcm & int64_t{1073741823}) & k) | (int64_t{268435456} | (tcm & int64_t{576460751229681664LL}))),
              d,
              true
            );
          }
        }();
        const auto xk1 = al_if((d == int64_t{0}), [&]() { return xav_a64_sa_step_x0k(op, ins, x0k); }, [&]() { return x0k; });
        if (xav_a64_p_get(d, p0, p1, p2, p3, p4, p5) == int64_t{0}) {
          return xav_a64_sa_blk_step(
            fctx,
            s,
            al_fx_add(i, int64_t{1}),
            e,
            p0,
            p1,
            p2,
            p3,
            p4,
            p5,
            fp0,
            fp1,
            fph,
            spm1,
            tcm1,
            tc,
            sp_sa,
            sp_unk,
            sp_rel,
            so1,
            xk1,
            acc
          );
        } else {
          const auto [q0, q1, q2, q3, q4, q5] = xav_a64_p_set(d, int64_t{0}, p0, p1, p2, p3, p4, p5);
          return xav_a64_sa_blk_step(
            fctx,
            s,
            al_fx_add(i, int64_t{1}),
            e,
            q0,
            q1,
            q2,
            q3,
            q4,
            q5,
            fp0,
            fp1,
            fph,
            spm1,
            tcm1,
            tc,
            sp_sa,
            sp_unk,
            sp_rel,
            so1,
            xk1,
            acc
          );
        }
      } else {
        return xav_a64_sa_blk_step(
          fctx,
          s,
          al_fx_add(i, int64_t{1}),
          e,
          p0,
          p1,
          p2,
          p3,
          p4,
          p5,
          fp0,
          fp1,
          fph,
          spm,
          tcm,
          tc,
          sp_sa,
          sp_unk,
          sp_rel,
          sp_off,
          x0k,
          acc
        );
      }
    } else if (al_equal(xar_case_k, al_sym("bl")) || al_equal(xar_case_k, al_sym("blr"))) {
      if (al_eq(op, al_sym("bl")) &&
        al_is_str(xav_i1(ins)) &&
        al_truthy(xav_a64_trap_lbl_p(xav_i1(ins)))) {
        return std::make_tuple(std::vector<AlVal>{
          p0,
          p1,
          p2,
          p3,
          p4,
          p5,
          fp0,
          fp1,
          fph,
          spm,
          tcm,
          tc,
          sp_sa,
          sp_unk,
          sp_rel,
          sp_off,
          x0k,
        }, acc, true);
      } else {
        const auto [cv, acc1] = xav_a64_sa_step_call(
          fctx,
          op,
          ins,
          s,
          i,
          p0,
          p1,
          fp0,
          fp1,
          fph,
          spm,
          tcm,
          tc,
          sp_sa,
          sp_unk,
          sp_off,
          acc
        );
        return xav_a64_sa_blk_step(
          fctx,
          s,
          al_fx_add(i, int64_t{1}),
          e,
          al_at_c<0>(cv),
          al_at_c<1>(cv),
          int64_t{0},
          (p3 & int64_t{1152640029630136320LL}),
          p4,
          p5,
          al_at_c<2>(cv),
          al_at_c<3>(cv),
          al_at_c<4>(cv),
          al_at_c<5>(cv),
          al_at_c<6>(cv),
          al_at_c<7>(cv),
          sp_sa,
          sp_unk,
          sp_rel,
          al_at_c<8>(cv),
          int64_t{-281474976710657LL},
          acc1
        );
      }
    } else if (al_equal(xar_case_k, al_sym("ldp-off")) || al_equal(xar_case_k, al_sym("ldp-post"))) {
      const auto r1 = xav_i1(ins);
      const auto r2 = xav_i2(ins);
      const auto b = xav_i3(ins);
      const auto off = al_if(al_eq(op, al_sym("ldp-off")), [&]() { return al_fx_mul(int64_t{8}, xav_i4(ins)); }, [&]() { return int64_t{0}; });
      const auto k = ((xav_a64_reg_bit(r1, nullptr) | xav_a64_reg_bit(r2, nullptr)) ^ int64_t{2147483647});
      const auto sr1 = al_if((al_eq(op, al_sym("ldp-post")) && al_equal(b, int64_t{31}) && (sp_rel <= int64_t{0})), [&]() { return al_fx_add(sp_rel, al_fx_mul(int64_t{8}, xav_i4(ins))); }, [&]() { return sp_rel; });
      const auto so1 = xav_a64_sa_ldp_spoff(
        op,
        ins,
        al_if(al_is_null(sp_off), [&]() { return nullptr; }, [&]() { return xav_a64_spoff_del(xav_a64_spoff_del(sp_off, r1), r2); }),
        sp_off
      );
      const auto tcm1 = xav_a64_sa_ldp_tcm(
        op,
        r1,
        r2,
        b,
        off,
        sp_off,
        (((tcm & int64_t{1073741823}) & k) | (int64_t{268435456} | (tcm & int64_t{576460751229681664LL})))
      );
      const auto ns0 = ((spm & (k | int64_t{35182224605184LL})) | int64_t{536870912});
      const auto spm1 = [&]() -> AlVal {
        if (al_truthy(has_wr) ||
          al_equal(r1, int64_t{0}) ||
          al_equal(r2, int64_t{0}) ||
          al_equal(r1, int64_t{1}) ||
          al_equal(r2, int64_t{1}) ||
          al_equal(r1, int64_t{11}) ||
          al_equal(r2, int64_t{11})) {
          return xav_a64_spm_meta_step(
            op,
            ins,
            imap,
            s,
            i,
            xav_a64_spm_meta_step(op, ins, imap, s, i, ns0, r1),
            r2
          );
        } else {
          return ns0;
        }
      }();
      const auto xk1 = ((al_equal(r1, int64_t{0}) || al_equal(r2, int64_t{0})) ? int64_t{-281474976710657LL} : x0k);
      const auto [v1, tr1] = xav_a64_sa_loadw(
        b,
        off,
        int64_t{8},
        p0,
        p1,
        p2,
        p3,
        p4,
        p5,
        spm,
        tcm,
        tc,
        sp_sa,
        sp_unk,
        sp_rel,
        sp_off,
        al_at_c<6>(fctx)
      );
      const auto [v2, tr2] = xav_a64_sa_loadw(
        b,
        al_fx_add(off, int64_t{8}),
        int64_t{8},
        p0,
        p1,
        p2,
        p3,
        p4,
        p5,
        spm,
        tcm,
        tc,
        sp_sa,
        sp_unk,
        sp_rel,
        sp_off,
        al_at_c<6>(fctx)
      );
      const auto acc1 = al_if(((tr1 | tr2) == int64_t{0}), [&]() { return acc; }, [&]() { return al_put(acc, int64_t{7}, xav_a64_sa_tr_or(al_at_c<7>(acc), xav_a64_sa_tr_or(tr1, tr2))); });
      const auto [a0, a1, a2, a3, a4, a5] = xav_a64_p_set(r1, v1, p0, p1, p2, p3, p4, p5);
      const auto [q0, q1, q2, q3, q4, q5] = xav_a64_p_set(r2, v2, a0, a1, a2, a3, a4, a5);
      return xav_a64_sa_blk_step(
        fctx,
        s,
        al_fx_add(i, int64_t{1}),
        e,
        q0,
        q1,
        q2,
        q3,
        q4,
        q5,
        fp0,
        fp1,
        fph,
        spm1,
        tcm1,
        tc,
        sp_sa,
        sp_unk,
        sr1,
        so1,
        xk1,
        acc1
      );
    } else if (al_equal(xar_case_k, al_sym("add-r")) || al_equal(xar_case_k, al_sym("sub-r")) || al_equal(xar_case_k, al_sym("adds-r")) || al_equal(xar_case_k, al_sym("subs-r")) || al_equal(xar_case_k, al_sym("orr-r")) || al_equal(xar_case_k, al_sym("eor-r")) || al_equal(xar_case_k, al_sym("and-r")) || al_equal(xar_case_k, al_sym("bic-r")) || al_equal(xar_case_k, al_sym("mul")) || al_equal(xar_case_k, al_sym("sdiv")) || al_equal(xar_case_k, al_sym("udiv")) || al_equal(xar_case_k, al_sym("lsl-r")) || al_equal(xar_case_k, al_sym("lsr-r")) || al_equal(xar_case_k, al_sym("asr-r")) || al_equal(xar_case_k, al_sym("add-r-lsl")) || al_equal(xar_case_k, al_sym("add-r-lsr")) || al_equal(xar_case_k, al_sym("add-r-asr")) || al_equal(xar_case_k, al_sym("sub-r-lsl")) || al_equal(xar_case_k, al_sym("orr-r-lsl")) || al_equal(xar_case_k, al_sym("add-ext")) || al_equal(xar_case_k, al_sym("sub-ext")) || al_equal(xar_case_k, al_sym("csel"))) {
      const auto d = xav_i1(ins);
      if (al_truthy(fixnump(d)) && (d >= int64_t{0}) && (d < int64_t{30})) {
        const auto [v, ns, tcm1, so1, xk1] = xav_a64_sa_step_alu2(
          op,
          ins,
          imap,
          s,
          i,
          d,
          p0,
          p1,
          p2,
          p3,
          p4,
          p5,
          spm,
          tcm,
          sp_off,
          x0k,
          al_truthy(has_wr)
        );
        if (v == xav_a64_p_get(d, p0, p1, p2, p3, p4, p5)) {
          return xav_a64_sa_blk_step(
            fctx,
            s,
            al_fx_add(i, int64_t{1}),
            e,
            p0,
            p1,
            p2,
            p3,
            p4,
            p5,
            fp0,
            fp1,
            fph,
            ns,
            tcm1,
            tc,
            sp_sa,
            sp_unk,
            sp_rel,
            so1,
            xk1,
            acc
          );
        } else {
          const auto [q0, q1, q2, q3, q4, q5] = xav_a64_p_set(d, v, p0, p1, p2, p3, p4, p5);
          return xav_a64_sa_blk_step(
            fctx,
            s,
            al_fx_add(i, int64_t{1}),
            e,
            q0,
            q1,
            q2,
            q3,
            q4,
            q5,
            fp0,
            fp1,
            fph,
            ns,
            tcm1,
            tc,
            sp_sa,
            sp_unk,
            sp_rel,
            so1,
            xk1,
            acc
          );
        }
      } else {
        return xav_a64_sa_blk_step(
          fctx,
          s,
          al_fx_add(i, int64_t{1}),
          e,
          p0,
          p1,
          p2,
          p3,
          p4,
          p5,
          fp0,
          fp1,
          fph,
          spm,
          tcm,
          tc,
          sp_sa,
          sp_unk,
          sp_rel,
          sp_off,
          x0k,
          acc
        );
      }
    } else if (al_equal(xar_case_k, al_sym("ret"))) {
      return std::make_tuple(std::vector<AlVal>{
        p0,
        p1,
        p2,
        p3,
        p4,
        p5,
        fp0,
        fp1,
        fph,
        spm,
        tcm,
        tc,
        sp_sa,
        sp_unk,
        sp_rel,
        sp_off,
        x0k,
      }, xav_a64_sa_acc_ret(
        p0,
        p1,
        fp0,
        fp1,
        fph,
        tc,
        xav_a64_sa_ret_errk(x0k, sp_off),
        al_or(
          (!((spm & int64_t{8796093022208LL}) == int64_t{0})),
          [&]() -> AlVal {
            return xav_a64_tcm_nt5_p(tcm, int64_t{0});
          }
        ),
        al_or(
          (!((spm & int64_t{17592186044416LL}) == int64_t{0})),
          [&]() -> AlVal {
            return xav_a64_tcm_nt5_p(tcm, int64_t{1});
          }
        ),
        al_at_c<4>(fctx),
        acc
      ), true);
    } else if (al_equal(xar_case_k, al_sym("brk"))) {
      return std::make_tuple(std::vector<AlVal>{
        p0,
        p1,
        p2,
        p3,
        p4,
        p5,
        fp0,
        fp1,
        fph,
        spm,
        tcm,
        tc,
        sp_sa,
        sp_unk,
        sp_rel,
        sp_off,
        x0k,
      }, acc, true);
    } else if (al_equal(xar_case_k, al_sym("adr-lbl")) || al_equal(xar_case_k, al_sym("adr-lbl-add"))) {
      const auto d = xav_i1(ins);
      const auto [spm1, so1, tcm1] = xav_a64_sa_step_adr(op, ins, imap, s, i, spm, sp_off, tcm, al_at_c<8>(fctx), fn_fl);
      const auto [q0, q1, q2, q3, q4, q5] = xav_a64_p_set(d, int64_t{1024}, p0, p1, p2, p3, p4, p5);
      return xav_a64_sa_blk_step(
        fctx,
        s,
        al_fx_add(i, int64_t{1}),
        e,
        q0,
        q1,
        q2,
        q3,
        q4,
        q5,
        fp0,
        fp1,
        fph,
        spm1,
        tcm1,
        tc,
        sp_sa,
        sp_unk,
        sp_rel,
        so1,
        (al_equal(d, int64_t{0}) ? int64_t{-281474976710657LL} : x0k),
        acc
      );
    } else if (al_equal(xar_case_k, al_sym("movk"))) {
      const auto d = xav_i1(ins);
      return xav_a64_sa_blk_step(
        fctx,
        s,
        al_fx_add(i, int64_t{1}),
        e,
        p0,
        p1,
        p2,
        p3,
        p4,
        p5,
        fp0,
        fp1,
        fph,
        [&]() -> AlVal {
          if (al_truthy(fixnump(d)) &&
            (al_truthy(has_wr) || (d == int64_t{0}) || (d == int64_t{1}) || (d == int64_t{11}))) {
            return xav_a64_spm_meta_step(op, ins, imap, s, i, spm, d);
          } else {
            return spm;
          }
        }(),
        al_if((al_truthy(fixnump(d)) && al_equal(xav_i3(ins), int64_t{0})), [&]() { return xav_a64_tcm_set_nt5(tcm, d, nullptr); }, [&]() { return tcm; }),
        tc,
        sp_sa,
        sp_unk,
        sp_rel,
        xav_a64_sa_movk_spoff(ins, d, sp_off),
        xav_a64_sa_step_x0k(op, ins, x0k),
        acc
      );
    } else {
      const auto [nv, st1, tr1] = xav_a64_sa_step_generic(
        ins,
        p0,
        p1,
        p2,
        p3,
        p4,
        p5,
        fp0,
        fp1,
        fph,
        spm,
        tcm,
        tc,
        sp_sa,
        sp_unk,
        sp_rel,
        sp_off,
        al_at_c<6>(fctx),
        al_truthy(xav_a64_sa_str_pay_ld_p(op, ins, imap, i, sp_off, al_at_c<8>(fctx)))
      );
      const auto st_m = ((st1 & int64_t{1023}) | (((st1 & int64_t{2048}) == int64_t{0}) ? int64_t{0} : int64_t{512}));
      const auto tr_m = al_if(((st1 & int64_t{2048}) == int64_t{0}), [&]() { return tr1; }, [&]() { return (tr1 | int64_t{4294967296LL}); });
      const auto acc0 = al_if((st_m == int64_t{0}), [&]() { return acc; }, [&]() { return al_put(acc, int64_t{5}, (al_at_c<5>(acc) | st_m)); });
      const auto acc1 = al_if((tr_m == int64_t{0}), [&]() { return acc0; }, [&]() { return al_put(acc0, int64_t{7}, xav_a64_sa_tr_or(al_at_c<7>(acc0), tr_m)); });
      const auto so1 = al_if(al_truthy(is_ro), [&]() { return xav_a64_sa_step_ro_ubnd(op, ins, imap, i, sp_off, al_at_c<15>(nv)); }, [&]() { return al_at_c<15>(nv); });
      const auto xk1 = (((xav_a64_gpr_write_mask(ins) & int64_t{1}) == int64_t{0}) ? x0k : int64_t{-281474976710657LL});
      return xav_a64_sa_blk_step(
        fctx,
        s,
        al_fx_add(i, int64_t{1}),
        e,
        al_at_c<0>(nv),
        al_at_c<1>(nv),
        al_at_c<2>(nv),
        al_at_c<3>(nv),
        al_at_c<4>(nv),
        al_at_c<5>(nv),
        al_at_c<6>(nv),
        al_at_c<7>(nv),
        al_at_c<8>(nv),
        al_at_c<9>(nv),
        al_at_c<10>(nv),
        al_at_c<11>(nv),
        al_at_c<12>(nv),
        al_at_c<13>(nv),
        al_at_c<14>(nv),
        so1,
        xk1,
        acc1
      );
    }
  }
}

/// Join successor states `sv` into `in-m`, inserting changed blocks into ascending ready list `inq`.
// local
[[nodiscard]] std::tuple<AlMap, std::vector<AlVal>> xav_a64_sa_push_q(std::vector<AlVal> succs, std::vector<AlVal> sv, AlMap in_m, std::vector<AlVal> inq) {
  if (al_list_empty(succs)) {
    return std::make_tuple(in_m, inq);
  } else {
    const auto sb = al_head(succs);
    if (!(al_has(in_m, sb))) {
      return xav_a64_sa_push_q(al_tail(succs), sv, al_put(in_m, sb, sv), xav_a64_sa_ins_blk(sb, inq));
    } else {
      const auto ov = al_get(in_m, sb);
      if (al_eq(ov, sv)) {
        return xav_a64_sa_push_q(al_tail(succs), sv, in_m, inq);
      } else {
        const auto n0 = (al_at_c<0>(ov) | al_at_c<0>(sv));
        const auto n1 = (al_at_c<1>(ov) | al_at_c<1>(sv));
        const auto n2 = (al_at_c<2>(ov) | al_at_c<2>(sv));
        const auto n3 = (al_at_c<3>(ov) | al_at_c<3>(sv));
        const auto n4 = (al_at_c<4>(ov) | al_at_c<4>(sv));
        const auto n5 = (al_at_c<5>(ov) | al_at_c<5>(sv));
        const auto nf0 = (al_at_c<6>(ov) | al_at_c<6>(sv));
        const auto nf1 = (al_at_c<7>(ov) | al_at_c<7>(sv));
        const auto nfh = (al_at_c<8>(ov) | al_at_c<8>(sv));
        const auto nsp0 = ((al_at_c<9>(ov) & int64_t{2147483647}) | (al_at_c<9>(sv) & int64_t{2147483647}));
        const auto z0_a = (!((al_at_c<9>(ov) & int64_t{2147483648LL}) == int64_t{0}));
        const auto z0_b = (!((al_at_c<9>(sv) & int64_t{2147483648LL}) == int64_t{0}));
        const auto nz0 = ((al_truthy(z0_a) && al_truthy(z0_b)) ? int64_t{1} : int64_t{0});
        const auto wr1 = (al_shr(al_at_c<9>(ov), int64_t{32}) & int64_t{31});
        const auto wr2 = (al_shr(al_at_c<9>(sv), int64_t{32}) & int64_t{31});
        const auto nwr = [&]() -> AlVal {
          if (wr1 == wr2) {
            return wr1;
          } else if (al_truthy(z0_a)) {
            return wr2;
          } else if (al_truthy(z0_b)) {
            return wr1;
          } else {
            return int64_t{31};
          }
        }();
        const auto nz11 = [&]() -> AlVal {
          if ((!((al_at_c<9>(ov) & int64_t{137438953472LL}) == int64_t{0})) &&
            (!((al_at_c<9>(sv) & int64_t{137438953472LL}) == int64_t{0}))) {
            return int64_t{1};
          } else {
            return int64_t{0};
          }
        }();
        const auto okw1 = (al_shr(al_at_c<9>(ov), int64_t{38}) & int64_t{31});
        const auto okw2 = (al_shr(al_at_c<9>(sv), int64_t{38}) & int64_t{31});
        const auto nsp = (xav_a64_spm_pack(
          nsp0,
          nz0,
          nwr,
          nz11,
          al_if((okw1 == okw2), [&]() { return okw1; }, [&]() { return int64_t{31}; })
        ) | ((al_at_c<9>(ov) & al_at_c<9>(sv)) & int64_t{26388279066624LL}));
        const auto ntc0 = xav_a64_tcm_join(ov, sv);
        const auto ntc = xav_a64_sa_tc_join(al_at_c<11>(ov), al_at_c<11>(sv));
        const auto nsps = xav_a64_sa_stk_join(al_at_c<12>(ov), al_at_c<12>(sv));
        const auto nsu = (al_at_c<13>(ov) | al_at_c<13>(sv));
        const auto nsr = al_if((al_at_c<14>(ov) == al_at_c<14>(sv)), [&]() { return al_at_c<14>(ov); }, [&]() { return int64_t{1}; });
        const auto nso = [&]() -> AlVal {
          if (al_is_null(al_at_c<15>(ov)) &&
            al_is_null(al_at_c<15>(sv)) &&
            (al_at_c<16>(ov) == int64_t{-281474976710657LL}) &&
            (al_at_c<16>(sv) == int64_t{-281474976710657LL})) {
            return nullptr;
          } else {
            return xav_a64_sa_merge_x1d(
              xav_a64_spoff_join(al_at_c<15>(ov), al_at_c<15>(sv)),
              al_at_c<15>(ov),
              al_at_c<15>(sv),
              ov,
              sv
            );
          }
        }();
        const auto nxk = al_if((al_at_c<16>(ov) == al_at_c<16>(sv)), [&]() { return al_at_c<16>(ov); }, [&]() { return int64_t{-281474976710657LL}; });
        if ((n0 == al_at_c<0>(ov)) &&
          (n1 == al_at_c<1>(ov)) &&
          (n2 == al_at_c<2>(ov)) &&
          (n3 == al_at_c<3>(ov)) &&
          (n4 == al_at_c<4>(ov)) &&
          (n5 == al_at_c<5>(ov)) &&
          (nf0 == al_at_c<6>(ov)) &&
          (nf1 == al_at_c<7>(ov)) &&
          (nfh == al_at_c<8>(ov)) &&
          (nsp == al_at_c<9>(ov)) &&
          (ntc0 == al_at_c<10>(ov)) &&
          (nsu == al_at_c<13>(ov)) &&
          (nsr == al_at_c<14>(ov)) &&
          (nxk == al_at_c<16>(ov)) &&
          al_truthy(xav_a64_sa_tc_eq_p(ntc, al_at_c<11>(ov))) &&
          al_truthy(xav_a64_sa_stk_eq_p(nsps, al_at_c<12>(ov))) &&
          al_truthy(xav_a64_sa_stk_eq_p(nso, al_at_c<15>(ov)))) {
          return xav_a64_sa_push_q(al_tail(succs), sv, in_m, inq);
        } else {
          return xav_a64_sa_push_q(
            al_tail(succs),
            sv,
            al_put(in_m, sb, std::vector<AlVal>{
              n0,
              n1,
              n2,
              n3,
              n4,
              n5,
              nf0,
              nf1,
              nfh,
              nsp,
              ntc0,
              ntc,
              nsps,
              nsu,
              nsr,
              nso,
              nxk,
            }),
            xav_a64_sa_ins_blk(sb, inq)
          );
        }
      }
    }
  }
}

/// Clear provenance of register `r` (and optional frame slot `off` when `< 0`; record `okw = r` in `sv[9]` when `rec-ok`).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_sa_st_clear_reg(std::vector<AlVal> sv, int64_t r, int64_t off, bool rec_ok) {
  const auto [q0, q1, q2, q3, q4, q5] = xav_a64_p_set(
    r,
    int64_t{0},
    al_at_c<0>(sv),
    al_at_c<1>(sv),
    al_at_c<2>(sv),
    al_at_c<3>(sv),
    al_at_c<4>(sv),
    al_at_c<5>(sv)
  );
  const auto s9 = al_at_c<9>(sv);
  const auto s9b = [&]() -> AlVal {
    if (rec_ok) {
      return (xav_a64_spm_pack(
        s9,
        (((s9 & int64_t{2147483648LL}) == int64_t{0}) ? int64_t{0} : int64_t{1}),
        (al_shr(s9, int64_t{32}) & int64_t{31}),
        (((s9 & int64_t{137438953472LL}) == int64_t{0}) ? int64_t{0} : int64_t{1}),
        r
      ) | (s9 & int64_t{8796093022208LL}));
    } else {
      return s9;
    }
  }();
  return std::vector<AlVal>{
    q0,
    q1,
    q2,
    q3,
    q4,
    q5,
    al_at_c<6>(sv),
    al_at_c<7>(sv),
    al_at_c<8>(sv),
    s9b,
    al_at_c<10>(sv),
    al_at_c<11>(sv),
    al_if((off < int64_t{0}), [&]() { return xav_a64_sa_stk_put(al_at_c<12>(sv), off, int64_t{0}); }, [&]() { return al_at_c<12>(sv); }),
    al_at_c<13>(sv),
    al_at_c<14>(sv),
    al_at_c<15>(sv),
    al_at_c<16>(sv),
  };
}

/// On the fallthrough edge of a block `[s, e)` ending in `cbz 0 _` when `wr-reg` in `sv[9]` or `sp-off[200]` proves
/// a register or spilled `x29` slot passed `rt_w1d_vec_writable`, clear its provenance.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_sa_ft_refine(std::vector<AlVal> imap, [[maybe_unused]] int64_t s, int64_t e, std::vector<AlVal> st_out) {
  const auto ins = al_at(imap, al_fx_sub(e, int64_t{1}));
  const auto wr = (al_shr(al_at_c<9>(st_out), int64_t{32}) & int64_t{31});
  const auto so = al_at_c<15>(st_out);
  const auto wsl = al_if(((!al_is_null(so)) && al_has(so, int64_t{200})), [&]() { return al_get(so, int64_t{200}); }, [&]() { return int64_t{0}; });
  if (al_eq(al_head(ins), al_sym("cbz")) &&
    al_equal(xav_i1(ins), int64_t{0}) &&
    (wr < int64_t{29})) {
    return xav_a64_sa_st_clear_reg(st_out, wr, int64_t{0}, true);
  } else if (al_eq(al_head(ins), al_sym("cbz")) &&
    al_equal(xav_i1(ins), int64_t{0}) &&
    (wsl < int64_t{0})) {
    return xav_a64_sa_st_clear_reg(st_out, int64_t{31}, wsl, false);
  } else {
    return st_out;
  }
}

/// Clear generated static-label bit 10 (`1024`) on every register in `rm` (preserving parameter/FP/TC dependency bits
/// 0..9) on summary state vector `sv`.
// local
[[nodiscard]] std::tuple<int64_t, int64_t, int64_t, int64_t, int64_t, int64_t> xav_a64_p_clr_gen_mask(int64_t rm, int64_t p0, int64_t p1, int64_t p2, int64_t p3, int64_t p4, int64_t p5) {
  if (rm == int64_t{0}) {
    return std::make_tuple(p0, p1, p2, p3, p4, p5);
  } else {
    const auto r = xav_a64_first_bit(rm, int64_t{0});
    const auto v = (xav_a64_p_get(r, p0, p1, p2, p3, p4, p5) & int64_t{1023});
    const auto [q0, q1, q2, q3, q4, q5] = xav_a64_p_set(r, v, p0, p1, p2, p3, p4, p5);
    return xav_a64_p_clr_gen_mask((rm & al_fx_sub(rm, int64_t{1})), q0, q1, q2, q3, q4, q5);
  }
}

/// Clear bit 10 (`gen`) for every register in 30-bit mask `rm` and optional spilled `x29` slot `soff < 0` on `sv`.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_sa_st_clear_mask(std::vector<AlVal> sv, int64_t rm, int64_t soff) {
  const auto m = (rm & int64_t{1073741823});
  const auto sp0 = al_at_c<12>(sv);
  const auto sp1 = al_if(((soff < int64_t{0}) && (!al_is_null(sp0)) && al_has(sp0, soff)), [&]() { return al_put(sp0, soff, (al_get(sp0, soff) & int64_t{1023})); }, [&]() { return sp0; });
  if ((m == int64_t{0}) && al_eq(sp1, sp0)) {
    return sv;
  } else {
    const auto [q0, q1, q2, q3, q4, q5] = xav_a64_p_clr_gen_mask(
      m,
      al_at_c<0>(sv),
      al_at_c<1>(sv),
      al_at_c<2>(sv),
      al_at_c<3>(sv),
      al_at_c<4>(sv),
      al_at_c<5>(sv)
    );
    return std::vector<AlVal>{
      q0,
      q1,
      q2,
      q3,
      q4,
      q5,
      al_at_c<6>(sv),
      al_at_c<7>(sv),
      al_at_c<8>(sv),
      al_at_c<9>(sv),
      al_at_c<10>(sv),
      al_at_c<11>(sv),
      sp1,
      al_at_c<13>(sv),
      al_at_c<14>(sv),
      al_at_c<15>(sv),
      al_at_c<16>(sv),
    };
  }
}

/// Summary-pass analog of `xav-a64-sa-disc-clear`: returns the register mask to clear on the `x0 == k-test` edge of
/// `(cmp-r 0 rc) (bcond "eq"/"ne" _)` when the preceding `(bl tgt)` returns tainted `x1` only at `x0 == k-err != k-test`.
// local
[[nodiscard]] int64_t xav_a64_sa_disc_clear_sum(std::vector<AlVal> imap, int64_t s, int64_t i0, AlMap sums) {
  if (i0 < al_fx_add(s, int64_t{2})) {
    return int64_t{0};
  } else {
    const auto ins1 = al_at(imap, al_fx_sub(i0, int64_t{1}));
    if (!(al_eq(al_head(ins1), al_sym("cmp-r")))) {
      return int64_t{0};
    } else {
      const auto a = xav_i1(ins1);
      const auto b = xav_i2(ins1);
      const auto rc = [&]() -> AlVal {
        if (al_equal(a, int64_t{0})) {
          return b;
        } else if (al_equal(b, int64_t{0})) {
          return a;
        } else {
          return int64_t{-1};
        }
      }();
      const auto k_test = al_if((rc >= int64_t{0}), [&]() { return xav_a64_sa_imm_before(imap, s, al_fx_sub(i0, int64_t{1}), rc); }, [&]() { return int64_t{-281474976710657LL}; });
      if (!al_truthy(xav_a64_k48_p(k_test))) {
        return int64_t{0};
      } else {
        const auto lim = al_if((al_fx_sub(i0, int64_t{18}) > s), [&]() { return al_fx_sub(i0, int64_t{18}); }, [&]() { return s; });
        const auto bi = xav_a64_sa_disc_find_bl(imap, al_fx_sub(i0, int64_t{2}), lim);
        if (bi < int64_t{0}) {
          return int64_t{0};
        } else {
          const auto tgt = xav_i1(al_at(imap, bi));
          const auto sv = al_if(al_is_str(tgt), [&]() { return al_map_get_or(sums, tgt, nullptr); }, [&]() { return nullptr; });
          if (al_is_vec(sv) &&
            (al_len(sv) >= int64_t{7}) &&
            al_truthy(xav_a64_k48_p(al_at_c<6>(sv))) &&
            (!(al_at_c<6>(sv) == k_test))) {
            const auto [rm, _so] = xav_a64_sa_disc_fwd(
              imap,
              al_fx_add(bi, int64_t{1}),
              al_fx_sub(i0, int64_t{1}),
              int64_t{2},
              int64_t{0},
              int64_t{0}
            );
            return rm;
          } else {
            return int64_t{0};
          }
        }
      }
    }
  }
}

/// Record `(tr & 7) != 1 && != 5` in `tcm[30..58]` on `sv` when `(and-bm t tr 0 2) (cmp-i t tk) (bcond "eq"/"ne" _)` proves
/// `(tr & 7) == tk != 1 && != 5` on this edge.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_sa_mark_nt5(std::vector<AlVal> sv, std::vector<AlVal> imap, int64_t s, int64_t i0, bool eq_edge) {
  if (!eq_edge) {
    return sv;
  } else {
    const auto [tr, tk] = xav_a64_tag_test_info(imap, s, i0);
    if ((tr >= int64_t{0}) &&
      (tr < int64_t{29}) &&
      (tk >= int64_t{0}) &&
      (!((tk & int64_t{7}) == int64_t{5})) &&
      (!((tk & int64_t{7}) == int64_t{1}))) {
      const auto nt = xav_a64_tcm_set_nt5(al_at_c<10>(sv), tr, true);
      if (nt == al_at_c<10>(sv)) {
        return sv;
      } else {
        return al_put(sv, int64_t{10}, nt);
      }
    } else {
      return sv;
    }
  }
}

/// Return 1 if the edge `eq-edge` of `(bcond "eq"/"ne" _)` at `imap[i0]` proves `(x0 & 7) != 1` and `!= 5` via `(cmp-i 0 k)`
/// or `(and-bm t 0 0 2) (cmp-i t k)`, else 0.
// local
[[nodiscard]] bool xav_a64_sa_edge_nt5_p(std::vector<AlVal> imap, int64_t s, int64_t i0, bool eq_edge) {
  return (eq_edge &&
    (i0 >= al_fx_add(s, int64_t{1})) &&
    al_truthy([&]() -> AlVal {
      const auto p1 = al_at(imap, al_fx_sub(i0, int64_t{1}));
      return al_or(
        al_and(
          al_eq(al_head(p1), al_sym("cmp-i")),
          [&]() -> AlVal {
            return al_and(
              al_equal(xav_i1(p1), int64_t{0}),
              [&]() -> AlVal {
                return al_and(
                  fixnump(xav_i2(p1)),
                  [&]() -> AlVal {
                    return ((!((xav_i2(p1) & int64_t{7}) == int64_t{5})) &&
                      (!((xav_i2(p1) & int64_t{7}) == int64_t{1})));
                  }
                );
              }
            );
          }
        ),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto [tr, tk] = xav_a64_tag_test_info(imap, s, i0);
            return ((tr == int64_t{0}) &&
              (tk >= int64_t{0}) &&
              (!((tk & int64_t{7}) == int64_t{5})) &&
              (!((tk & int64_t{7}) == int64_t{1})));
          }();
        }
      );
    }()));
}

/// Full fail-closed 8-element top summary for GPR return mask `rm` (taints every return lane, FP, TC, may-t5, sinks & TC reads).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_sa_top_sum(int64_t rm) {
  return std::vector<AlVal>{
    (rm | (al_shl(int64_t{4294902015LL}, int64_t{8}) | (int64_t{1099511627776LL} | int64_t{6597069766656LL}))),
    int64_t{1099511627775LL},
    int64_t{1099511627775LL},
    int64_t{1099511627775LL},
    int64_t{1099511627775LL},
    (int64_t{1048575} | (al_shl(int64_t{1023}, int64_t{20}) | al_shl(int64_t{65535}, int64_t{30}))),
    int64_t{-281474976710657LL},
    int64_t{8589934591LL},
  };
}

/// Min-block-id worklist solver for `xav-a64-sa-eval-fn`: visits sequential diamond CFGs in 1 pass (never O(D^2) waves)
/// and cold-path loops without sweep exhaustion, failing closed to full return + store-sink summary on fuel exhaustion.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_sa_solve(std::vector<AlVal> inq, AlMap in_m, std::vector<AlVal> cfg, std::vector<AlVal> fctx, std::vector<AlVal> acc, int64_t fuel) {
  if (al_list_empty(inq)) {
    return acc;
  } else if (fuel <= int64_t{0}) {
    return xav_a64_sa_top_sum(al_at_c<4>(fctx));
  } else {
    const auto b = al_head(inq);
    const auto inq1 = al_tail(inq);
    const auto imap = al_nth(int64_t{0}, cfg);
    const auto bmap = al_nth(int64_t{1}, cfg);
    const auto br = al_at(bmap, b);
    const auto sv = al_get(in_m, b);
    const auto [st_out, acc1, dead] = xav_a64_sa_blk_step(
      fctx,
      al_head(br),
      al_head(br),
      al_tail(br),
      al_at_c<0>(sv),
      al_at_c<1>(sv),
      al_at_c<2>(sv),
      al_at_c<3>(sv),
      al_at_c<4>(sv),
      al_at_c<5>(sv),
      al_at_c<6>(sv),
      al_at_c<7>(sv),
      al_at_c<8>(sv),
      al_at_c<9>(sv),
      al_at_c<10>(sv),
      al_at_c<11>(sv),
      al_at_c<12>(sv),
      al_at_c<13>(sv),
      al_at_c<14>(sv),
      al_at_c<15>(sv),
      al_at_c<16>(sv),
      acc
    );
    if (al_truthy(dead)) {
      return xav_a64_sa_solve(inq1, in_m, cfg, fctx, acc1, al_fx_sub(fuel, int64_t{1}));
    } else {
      const auto last_ins = al_at(imap, al_fx_sub(al_tail(br), int64_t{1}));
      const auto lop = al_head(last_ins);
      const auto is_bc = al_eq(lop, al_sym("bcond"));
      const auto ft = al_fx_add(b, int64_t{1});
      if (!(al_truthy(is_bc) || al_eq(lop, al_sym("cbz")) || al_eq(lop, al_sym("cbnz")))) {
        const auto [m1, inq2] = xav_a64_sa_push_q(
          xav_a64_x9_succs(
            imap,
            bmap,
            b,
            al_nth(int64_t{2}, cfg),
            al_nth(int64_t{3}, cfg),
            al_nth(int64_t{4}, cfg),
            al_nth(int64_t{5}, cfg)
          ),
          st_out,
          in_m,
          inq1
        );
        return xav_a64_sa_solve(inq2, m1, cfg, fctx, acc1, al_fx_sub(fuel, int64_t{1}));
      } else {
        const auto z0_dead = (al_eq(lop, al_sym("cbnz")) &&
          al_equal(xav_i1(last_ins), int64_t{0}) &&
          (!((al_at_c<9>(st_out) & int64_t{2147483648LL}) == int64_t{0})));
        const auto succs = [&]() -> AlVal {
          if (al_truthy(z0_dead) && (ft < al_nth(int64_t{2}, cfg))) {
            return al_list(ft);
          } else {
            return xav_a64_x9_succs(
              imap,
              bmap,
              b,
              al_nth(int64_t{2}, cfg),
              al_nth(int64_t{3}, cfg),
              al_nth(int64_t{4}, cfg),
              al_nth(int64_t{5}, cfg)
            );
          }
        }();
        const auto bcc = al_if(al_truthy(is_bc), [&]() { return xav_i1(last_ins); }, [&]() { return ""; });
        const auto is_eq_ne = al_and(is_bc, [&]() -> AlVal { return (al_equal(bcc, "eq") || al_equal(bcc, "ne")); });
        const auto has_gen = (!(((al_at_c<0>(st_out) | (al_at_c<1>(st_out) | (al_at_c<2>(st_out) | (al_at_c<3>(st_out) | (al_at_c<4>(st_out) | al_at_c<5>(st_out)))))) & int64_t{1126174883218432LL}) == int64_t{0}));
        const auto dm0a = [&]() -> AlVal {
          if (al_truthy(is_eq_ne) && (!((al_at_c<0>(st_out) & int64_t{4194304}) == int64_t{0}))) {
            return xav_a64_sa_disc_clear_sum(
              imap,
              al_head(br),
              al_fx_sub(al_tail(br), int64_t{1}),
              al_at_c<2>(fctx)
            );
          } else {
            return int64_t{0};
          }
        }();
        const auto so_out = al_at_c<15>(st_out);
        const auto dm0 = [&]() -> AlVal {
          if (al_truthy(is_eq_ne) &&
            al_truthy(has_gen) &&
            (!al_is_null(so_out)) &&
            al_has(so_out, int64_t{391}) &&
            al_has(so_out, int64_t{392}) &&
            (al_fx_sub(al_tail(br), int64_t{1}) >= al_fx_add(al_head(br), int64_t{2}))) {
            const auto p1 = al_at(imap, al_fx_sub(al_tail(br), int64_t{2}));
            const auto dr = al_map_get_or(so_out, int64_t{393}, int64_t{1});
            if (al_eq(al_head(p1), al_sym("cmp-r")) &&
              (al_equal(xav_i1(p1), dr) || al_equal(xav_i2(p1), dr))) {
              const auto rc = al_if(al_equal(xav_i1(p1), dr), [&]() { return xav_i2(p1); }, [&]() { return xav_i1(p1); });
              const auto kt = al_if(al_truthy(fixnump(rc)), [&]() { return xav_a64_sa_imm_before(imap, al_head(br), al_fx_sub(al_tail(br), int64_t{2}), rc); }, [&]() { return int64_t{-281474976710657LL}; });
              if (al_truthy(xav_a64_k48_p(kt)) && (!(kt == al_get(so_out, int64_t{391})))) {
                return (dm0a | al_get(so_out, int64_t{392}));
              } else {
                return dm0a;
              }
            } else {
              return dm0a;
            }
          } else {
            return dm0a;
          }
        }();
        const auto d_off = [&]() -> AlVal {
          if (al_truthy(is_eq_ne) && (!((dm0a & int64_t{2}) == int64_t{0}))) {
            return xav_a64_sa_find_x1_spill(imap, al_head(br), al_fx_sub(al_tail(br), int64_t{2}));
          } else if (al_truthy(is_eq_ne) &&
            al_truthy(has_gen) &&
            (!al_is_null(so_out)) &&
            al_has(so_out, int64_t{380})) {
            const auto [tr, tk] = xav_a64_tag_test_info(imap, al_head(br), al_fx_sub(al_tail(br), int64_t{1}));
            if (((tk == int64_t{5}) || (tk == int64_t{1})) &&
              (al_fx_sub(al_tail(br), int64_t{4}) >= al_head(br)) &&
              al_truthy([&]() -> AlVal {
                const auto p3 = al_at(imap, al_fx_sub(al_tail(br), int64_t{4}));
                return ((al_eq(al_head(p3), al_sym("stur-x")) || al_eq(al_head(p3), al_sym("str-x"))) &&
                  al_equal(xav_i1(p3), tr) &&
                  al_equal(xav_i2(p3), int64_t{29}) &&
                  al_equal(xav_i3(p3), al_get(so_out, int64_t{380})));
              }())) {
              return al_get(so_out, int64_t{380});
            } else {
              return int64_t{0};
            }
          } else {
            return int64_t{0};
          }
        }();
        const auto tcm_out = al_at_c<10>(st_out);
        const auto dm = [&]() -> AlVal {
          if (al_truthy(is_eq_ne) &&
            al_truthy(has_gen) &&
            (!(al_shr(tcm_out, int64_t{30}) == int64_t{0}))) {
            const auto [tr, tk] = xav_a64_tag_test_info(imap, al_head(br), al_fx_sub(al_tail(br), int64_t{1}));
            if (((tk == int64_t{5}) || (tk == int64_t{1})) && (tr >= int64_t{0}) && (tr < int64_t{29})) {
              const auto m1 = al_if(al_truthy(xav_a64_tcm_nt5_p(tcm_out, tr)), [&]() { return (dm0 | xav_bit(tr)); }, [&]() { return dm0; });
              const auto m2 = [&]() -> AlVal {
                if (al_fx_sub(al_tail(br), int64_t{4}) >= al_head(br)) {
                  const auto p3 = al_at(imap, al_fx_sub(al_tail(br), int64_t{4}));
                  if (al_eq(al_head(p3), al_sym("mov-rr")) &&
                    al_equal(xav_i2(p3), tr) &&
                    al_truthy(fixnump(xav_i1(p3))) &&
                    al_truthy(xav_a64_tcm_nt5_p(tcm_out, xav_i1(p3)))) {
                    return (m1 | xav_bit(xav_i1(p3)));
                  } else {
                    return m1;
                  }
                } else {
                  return m1;
                }
              }();
              return m2;
            } else {
              return dm0;
            }
          } else {
            return dm0;
          }
        }();
        const auto is_ro = (!((al_at_c<9>(fctx) & int64_t{1}) == int64_t{0}));
        const auto st_ft0 = [&]() -> AlVal {
          const auto f0 = al_if(al_eq(lop, al_sym("cbz")), [&]() { return xav_a64_sa_ft_refine(imap, al_head(br), al_tail(br), st_out); }, [&]() { return st_out; });
          const auto f1 = al_if((((!(dm == int64_t{0})) || (d_off < int64_t{0})) && al_equal(bcc, "ne")), [&]() { return xav_a64_sa_st_clear_mask(f0, dm, d_off); }, [&]() { return f0; });
          const auto f2a = [&]() -> AlVal {
            if (al_truthy(is_bc) &&
              al_equal(bcc, "ne") &&
              (!((al_at_c<0>(f1) & int64_t{1024}) == int64_t{0})) &&
              xav_a64_sa_edge_nt5_p(imap, al_head(br), al_fx_sub(al_tail(br), int64_t{1}), true)) {
              return al_put(f1, int64_t{9}, (al_at_c<9>(f1) | int64_t{8796093022208LL}));
            } else {
              return f1;
            }
          }();
          const auto f2b = [&]() -> AlVal {
            if (al_truthy(is_bc) && al_truthy(has_gen) && al_equal(bcc, "ne")) {
              return xav_a64_sa_eq_small_clear(
                f2a,
                imap,
                al_head(br),
                al_fx_sub(al_tail(br), int64_t{1}),
                true
              );
            } else {
              return f2a;
            }
          }();
          const auto f2 = al_if((al_truthy(is_bc) && al_truthy(has_gen) && al_equal(bcc, "ne")), [&]() { return xav_a64_sa_mark_nt5(f2b, imap, al_head(br), al_fx_sub(al_tail(br), int64_t{1}), true); }, [&]() { return f2b; });
          if (al_eq(lop, al_sym("cbnz")) &&
            al_equal(xav_i1(last_ins), int64_t{0}) &&
            ((al_at_c<9>(f2) & int64_t{2147483648LL}) == int64_t{0})) {
            return al_put(f2, int64_t{9}, (al_at_c<9>(f2) | int64_t{2147483648LL}));
          } else {
            return f2;
          }
        }();
        const auto st_ft = [&]() -> AlVal {
          if (al_truthy(is_ro)) {
            return xav_a64_sa_refine_ro_ubnd(
              st_ft0,
              imap,
              al_head(br),
              al_fx_sub(al_tail(br), int64_t{1}),
              nullptr
            );
          } else {
            return st_ft0;
          }
        }();
        const auto st_tk0 = [&]() -> AlVal {
          if (((!(dm == int64_t{0})) || (d_off < int64_t{0})) && al_equal(bcc, "eq")) {
            return xav_a64_sa_st_clear_mask(st_out, dm, d_off);
          } else if (al_eq(lop, al_sym("cbz")) &&
            al_equal(xav_i1(last_ins), int64_t{0}) &&
            ((al_at_c<9>(st_out) & int64_t{2147483648LL}) == int64_t{0})) {
            return al_put(st_out, int64_t{9}, (al_at_c<9>(st_out) | int64_t{2147483648LL}));
          } else if (al_eq(lop, al_sym("cbnz")) &&
            al_equal(xav_i1(last_ins), int64_t{0}) &&
            ((al_shr(al_at_c<9>(st_out), int64_t{32}) & int64_t{31}) < int64_t{29})) {
            return xav_a64_sa_st_clear_reg(
              st_out,
              (al_shr(al_at_c<9>(st_out), int64_t{32}) & int64_t{31}),
              int64_t{0},
              true
            );
          } else if (al_eq(lop, al_sym("cbnz")) &&
            al_equal(xav_i1(last_ins), int64_t{0}) &&
            (!al_is_null(so_out)) &&
            al_has(so_out, int64_t{200}) &&
            (al_get(so_out, int64_t{200}) < int64_t{0})) {
            return xav_a64_sa_st_clear_reg(
              st_out,
              int64_t{31},
              al_narrow<int64_t>(al_get(so_out, int64_t{200})),
              false
            );
          } else {
            return st_out;
          }
        }();
        const auto st_tk1 = [&]() -> AlVal {
          if (al_truthy(is_bc) &&
            al_equal(bcc, "eq") &&
            (!((al_at_c<0>(st_tk0) & int64_t{1024}) == int64_t{0})) &&
            xav_a64_sa_edge_nt5_p(imap, al_head(br), al_fx_sub(al_tail(br), int64_t{1}), true)) {
            return al_put(st_tk0, int64_t{9}, (al_at_c<9>(st_tk0) | int64_t{8796093022208LL}));
          } else {
            return st_tk0;
          }
        }();
        const auto st_tk2 = [&]() -> AlVal {
          if (al_truthy(is_bc) && al_truthy(has_gen) && al_equal(bcc, "eq")) {
            return xav_a64_sa_eq_small_clear(
              st_tk1,
              imap,
              al_head(br),
              al_fx_sub(al_tail(br), int64_t{1}),
              true
            );
          } else {
            return st_tk1;
          }
        }();
        const auto st_tk3 = al_if((al_truthy(is_bc) && al_truthy(has_gen) && al_equal(bcc, "eq")), [&]() { return xav_a64_sa_mark_nt5(st_tk2, imap, al_head(br), al_fx_sub(al_tail(br), int64_t{1}), true); }, [&]() { return st_tk2; });
        const auto st_tk = [&]() -> AlVal {
          if (al_truthy(is_ro)) {
            return xav_a64_sa_refine_ro_ubnd(
              st_tk3,
              imap,
              al_head(br),
              al_fx_sub(al_tail(br), int64_t{1}),
              true
            );
          } else {
            return st_tk3;
          }
        }();
        if (((!(al_eq(st_ft, st_out))) || (!(al_eq(st_tk, st_out)))) && (ft < al_nth(int64_t{2}, cfg))) {
          const auto [m0, inq0] = xav_a64_sa_push_q(std::vector<AlVal>{ft}, st_ft, in_m, inq1);
          const auto other = [&]() -> AlVal {
            if (al_is_pair(succs) && (al_head(succs) == ft)) {
              return al_tail(succs);
            } else if (al_is_pair(succs) && al_is_pair(al_tail(succs)) && (al_head(al_tail(succs)) == ft)) {
              return al_list(al_head(succs));
            } else {
              return succs;
            }
          }();
          const auto [m1, inq2] = xav_a64_sa_push_q(other, st_tk, m0, inq0);
          return xav_a64_sa_solve(inq2, m1, cfg, fctx, acc1, al_fx_sub(fuel, int64_t{1}));
        } else {
          const auto [m1, inq2] = xav_a64_sa_push_q(succs, st_tk, in_m, inq1);
          return xav_a64_sa_solve(inq2, m1, cfg, fctx, acc1, al_fx_sub(fuel, int64_t{1}));
        }
      }
    }
  }
}

/// Evaluate 8-element summary `(vec gen gout0 gout1 fout0 fout1 meta err-k tc-rd)` of `cfg` in linear time; when multiple
/// exact TC slots `512..568` are read without wildcard bit 32, prune slots proven never to reach any return/store/TC-out.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_sa_eval_fn(std::vector<AlVal> cfg, AlMap sums, int64_t clo_gen, int64_t clo_stin, XaiIntIntMap clo_astin, int64_t ret_m, bool has_fp, XaiStrIntMap xlens, int64_t fn_fl) {
  if ((!al_is_pair(cfg)) || (al_nth(int64_t{2}, cfg) <= int64_t{0})) {
    return std::vector<AlVal>{
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{-281474976710658LL},
      int64_t{0},
    };
  } else {
    const auto p0 = int64_t{4504149450301441LL};
    const auto p1 = int64_t{2147745824LL};
    const auto fp0 = (has_fp ? int64_t{72075190519988480LL} : int64_t{0});
    const auto fp1 = (has_fp ? int64_t{17596482060544LL} : int64_t{0});
    const auto fph = (has_fp ? int64_t{4294901760LL} : int64_t{0});
    const auto spm0 = xav_a64_spm_pack(int64_t{536870912}, int64_t{0}, int64_t{31}, int64_t{0}, int64_t{31});
    const auto fctx = std::vector<AlVal>{
      al_nth(int64_t{0}, cfg),
      al_nth(int64_t{3}, cfg),
      sums,
      clo_gen,
      ret_m,
      clo_stin,
      int64_t{0},
      clo_astin,
      xlens,
      fn_fl,
    };
    const auto acc0 = std::vector<AlVal>{
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{-281474976710658LL},
      int64_t{0},
    };
    const auto tcm0 = int64_t{576460751498117120LL};
    const auto res = [&]() -> AlVal {
      if (al_nth(int64_t{2}, cfg) == int64_t{1}) {
        const auto br = al_at_c<0>(al_nth(int64_t{1}, cfg));
        const auto [_st, acc1, _d] = xav_a64_sa_blk_step(
          fctx,
          al_head(br),
          al_head(br),
          al_tail(br),
          p0,
          p1,
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          fp0,
          fp1,
          fph,
          spm0,
          tcm0,
          nullptr,
          nullptr,
          int64_t{0},
          int64_t{1},
          nullptr,
          int64_t{-281474976710657LL},
          acc0
        );
        return acc1;
      } else {
        const auto st0 = std::vector<AlVal>{
          p0,
          p1,
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          fp0,
          fp1,
          fph,
          spm0,
          tcm0,
          nullptr,
          nullptr,
          int64_t{0},
          int64_t{1},
          nullptr,
          int64_t{-281474976710657LL},
        };
        return xav_a64_sa_solve(
          std::vector<AlVal>{int64_t{0}},
          al_put(AlMap{}, int64_t{0}, st0),
          cfg,
          fctx,
          acc0,
          al_fx_add(int64_t{256}, al_fx_mul(al_nth(int64_t{2}, cfg), int64_t{48}))
        );
      }
    }();
    const auto tr0 = al_at_c<7>(res);
    const auto tr8 = (tr0 & int64_t{255});
    const auto thi = al_shl((al_shr(tr0, int64_t{51}) & int64_t{255}), int64_t{51});
    const auto tr1 = [&]() -> AlVal {
      if (((tr0 & int64_t{4294967296LL}) == int64_t{0}) &&
        (!(tr8 == int64_t{0})) &&
        (!((tr8 & al_fx_sub(tr8, int64_t{1})) == int64_t{0}))) {
        if (((al_at_c<5>(res) & int64_t{537395712}) == int64_t{0}) &&
          (((al_at_c<1>(res) | (al_at_c<2>(res) | (al_at_c<3>(res) | al_at_c<4>(res)))) & int64_t{550293209600LL}) == int64_t{0})) {
          return (thi | ((tr0 & int64_t{8589934336LL}) | int64_t{2199023255552LL}));
        } else {
          const auto fctx2 = std::vector<AlVal>{
            al_nth(int64_t{0}, cfg),
            al_nth(int64_t{3}, cfg),
            sums,
            clo_gen,
            ret_m,
            clo_stin,
            int64_t{1},
            clo_astin,
            xlens,
            fn_fl,
          };
          const auto acc2 = std::vector<AlVal>{
            int64_t{0},
            int64_t{0},
            int64_t{0},
            int64_t{0},
            int64_t{0},
            int64_t{0},
            int64_t{-281474976710658LL},
            int64_t{0},
          };
          const auto pr = [&]() -> AlVal {
            if (al_nth(int64_t{2}, cfg) == int64_t{1}) {
              const auto br = al_at_c<0>(al_nth(int64_t{1}, cfg));
              const auto [_st, a1, _d] = xav_a64_sa_blk_step(
                fctx2,
                al_head(br),
                al_head(br),
                al_tail(br),
                int64_t{0},
                int64_t{0},
                int64_t{0},
                int64_t{0},
                int64_t{0},
                int64_t{0},
                int64_t{0},
                int64_t{0},
                int64_t{0},
                spm0,
                int64_t{268435456},
                nullptr,
                nullptr,
                int64_t{0},
                int64_t{1},
                nullptr,
                int64_t{-281474976710657LL},
                acc2
              );
              return a1;
            } else {
              const auto st2 = std::vector<AlVal>{
                int64_t{0},
                int64_t{0},
                int64_t{0},
                int64_t{0},
                int64_t{0},
                int64_t{0},
                int64_t{0},
                int64_t{0},
                int64_t{0},
                spm0,
                int64_t{268435456},
                nullptr,
                nullptr,
                int64_t{0},
                int64_t{1},
                nullptr,
                int64_t{-281474976710657LL},
              };
              return xav_a64_sa_solve(
                std::vector<AlVal>{int64_t{0}},
                al_put(AlMap{}, int64_t{0}, st2),
                cfg,
                fctx2,
                acc2,
                al_fx_add(int64_t{256}, al_fx_mul(al_nth(int64_t{2}, cfg), int64_t{48}))
              );
            }
          }();
          const auto u8 = xav_a64_sa_sum_used8(pr);
          const auto s8 = (al_at_c<5>(pr) & int64_t{255});
          return (thi | (((tr0 & int64_t{8589934336LL}) | (tr8 & u8)) | (int64_t{2199023255552LL} | al_shl((tr8 & s8), int64_t{33}))));
        }
      } else {
        return tr0;
      }
    }();
    const auto trh = (al_shr(tr0, int64_t{8}) & int64_t{255});
    const auto tr2 = [&]() -> AlVal {
      if (((tr0 & int64_t{4294967296LL}) == int64_t{0}) && (!(trh == int64_t{0}))) {
        if ((al_at_c<5>(res) & int64_t{512}) == int64_t{0}) {
          return (tr1 | int64_t{1125899906842624LL});
        } else {
          const auto fctx3 = std::vector<AlVal>{
            al_nth(int64_t{0}, cfg),
            al_nth(int64_t{3}, cfg),
            sums,
            clo_gen,
            ret_m,
            clo_stin,
            int64_t{2},
            clo_astin,
            xlens,
            fn_fl,
          };
          const auto acc3 = std::vector<AlVal>{
            int64_t{0},
            int64_t{0},
            int64_t{0},
            int64_t{0},
            int64_t{0},
            int64_t{0},
            int64_t{-281474976710658LL},
            int64_t{0},
          };
          const auto prh = [&]() -> AlVal {
            if (al_nth(int64_t{2}, cfg) == int64_t{1}) {
              const auto br = al_at_c<0>(al_nth(int64_t{1}, cfg));
              const auto [_st, a1, _d] = xav_a64_sa_blk_step(
                fctx3,
                al_head(br),
                al_head(br),
                al_tail(br),
                int64_t{0},
                int64_t{0},
                int64_t{0},
                int64_t{0},
                int64_t{0},
                int64_t{0},
                int64_t{0},
                int64_t{0},
                int64_t{0},
                spm0,
                int64_t{268435456},
                nullptr,
                nullptr,
                int64_t{0},
                int64_t{1},
                nullptr,
                int64_t{-281474976710657LL},
                acc3
              );
              return a1;
            } else {
              const auto st3 = std::vector<AlVal>{
                int64_t{0},
                int64_t{0},
                int64_t{0},
                int64_t{0},
                int64_t{0},
                int64_t{0},
                int64_t{0},
                int64_t{0},
                int64_t{0},
                spm0,
                int64_t{268435456},
                nullptr,
                nullptr,
                int64_t{0},
                int64_t{1},
                nullptr,
                int64_t{-281474976710657LL},
              };
              return xav_a64_sa_solve(
                std::vector<AlVal>{int64_t{0}},
                al_put(AlMap{}, int64_t{0}, st3),
                cfg,
                fctx3,
                acc3,
                al_fx_add(int64_t{256}, al_fx_mul(al_nth(int64_t{2}, cfg), int64_t{48}))
              );
            }
          }();
          const auto sh = (al_at_c<5>(prh) & int64_t{255});
          return (tr1 | (int64_t{1125899906842624LL} | al_shl((trh & sh), int64_t{42})));
        }
      } else {
        return tr1;
      }
    }();
    if (tr2 == tr0) {
      return res;
    } else {
      return al_put(res, int64_t{7}, tr2);
    }
  }
}

/// Pointwise union of two 8-element function summaries (preserves exact TC-sink bits 33..50 only when both sides agree).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_sa_sum_or(std::vector<AlVal> a, std::vector<AlVal> b) {
  const auto ta = al_at_c<7>(a);
  const auto tb = al_at_c<7>(b);
  const auto ha = (al_shr(ta, int64_t{51}) & int64_t{255});
  const auto hb = (al_shr(tb, int64_t{51}) & int64_t{255});
  const auto tlo = (((ta & int64_t{8589934591LL}) | (tb & int64_t{8589934591LL})) | al_shl(al_if((ha > hb), [&]() { return ha; }, [&]() { return hb; }), int64_t{51}));
  const auto pa = (!((ta & int64_t{2199023255552LL}) == int64_t{0}));
  const auto pb = (!((tb & int64_t{2199023255552LL}) == int64_t{0}));
  const auto qa = (!((ta & int64_t{1125899906842624LL}) == int64_t{0}));
  const auto qb = (!((tb & int64_t{1125899906842624LL}) == int64_t{0}));
  const auto t7a = al_if((al_truthy(pa) && al_truthy(pb) && ((tlo & int64_t{4294967296LL}) == int64_t{0})), [&]() { return (tlo | (int64_t{2199023255552LL} | al_shl(((al_shr(ta, int64_t{33}) & int64_t{255}) | (al_shr(tb, int64_t{33}) & int64_t{255})), int64_t{33}))); }, [&]() { return tlo; });
  const auto t7 = al_if((al_truthy(qa) && al_truthy(qb) && ((tlo & int64_t{4294967296LL}) == int64_t{0})), [&]() { return (t7a | (int64_t{1125899906842624LL} | al_shl(((al_shr(ta, int64_t{42}) & int64_t{255}) | (al_shr(tb, int64_t{42}) & int64_t{255})), int64_t{42}))); }, [&]() { return t7a; });
  return std::vector<AlVal>{
    (al_at_c<0>(a) | al_at_c<0>(b)),
    (al_at_c<1>(a) | al_at_c<1>(b)),
    (al_at_c<2>(a) | al_at_c<2>(b)),
    (al_at_c<3>(a) | al_at_c<3>(b)),
    (al_at_c<4>(a) | al_at_c<4>(b)),
    (al_at_c<5>(a) | al_at_c<5>(b)),
    xav_a64_sa_errk_join(al_at_c<6>(a), al_at_c<6>(b)),
    t7,
  };
}

/// Fail-closed top-summary fill for every function in `order` when the module fixpoint exhausts its step fuel.
// local
[[nodiscard]] std::tuple<AlMap, int64_t, int64_t, XaiIntIntMap> xav_a64_sa_fail_closed(std::vector<AlVal> order, AlMap sums) {
  const auto top = xav_a64_sa_top_sum(int64_t{255});
  return std::make_tuple(xav_list_fold(
    [=](AlMap acc, auto nm) -> AlMap {
      return al_put(acc, nm, top);
    },
    sums,
    order
  ), al_at_c<0>(top), int64_t{1023}, al_put(AlMap{}, int64_t{-1}, int64_t{1023}));
}

/// Amortized-O(1) callee-first FIFO worklist for module static-label summaries: runs in linear time on arbitrary DAG call
/// chains (e.g. 2,000+ deep), converges cyclic and self-recursive call graphs, and fails closed on fuel exhaustion.
// local
[[nodiscard]] std::tuple<AlMap, int64_t, int64_t, XaiIntIntMap> xav_a64_sa_wl(std::vector<AlVal> qf, std::vector<AlVal> qb, XaiStrSet inq, AlMap cfgm, AlMap callers, AlMap sums, int64_t clo_gen, int64_t clo_stin, XaiIntIntMap clo_astin, std::vector<AlVal> mv_sets, XaiStrIntMap rmv_m, std::vector<AlVal> icall_ls, XaiStrSet fpfns, AlMap ataken, std::vector<AlVal> order, std::vector<AlVal> wmeta, int64_t fuel) {
  if (al_list_empty(qf) && al_list_empty(qb)) {
    return std::make_tuple(sums, clo_gen, clo_stin, clo_astin);
  } else if (fuel <= int64_t{0}) {
    return xav_a64_sa_fail_closed(order, sums);
  } else if (al_list_empty(qf)) {
    return xav_a64_sa_wl(
      al_reverse(qb),
      {},
      inq,
      cfgm,
      callers,
      sums,
      clo_gen,
      clo_stin,
      clo_astin,
      mv_sets,
      rmv_m,
      icall_ls,
      fpfns,
      ataken,
      order,
      wmeta,
      fuel
    );
  } else {
    const auto nm = al_head(qf);
    const auto qf1 = al_tail(qf);
    const auto inq1 = al_del(inq, nm);
    const auto cfg = al_map_get_or(cfgm, nm, nullptr);
    if ((!al_is_pair(cfg)) || (al_nth(int64_t{2}, cfg) <= int64_t{0})) {
      return xav_a64_sa_wl(
        qf1,
        qb,
        inq1,
        cfgm,
        callers,
        sums,
        clo_gen,
        clo_stin,
        clo_astin,
        mv_sets,
        rmv_m,
        icall_ls,
        fpfns,
        ataken,
        order,
        wmeta,
        al_fx_sub(fuel, int64_t{1})
      );
    } else {
      const auto old = al_map_get_or(sums, nm, nullptr);
      const auto fn_fl = ((al_has(al_at_c<1>(wmeta), nm) ? int64_t{1} : int64_t{0}) | (al_has(al_at_c<2>(wmeta), nm) ? int64_t{2} : int64_t{0}));
      const auto raw = xav_a64_sa_eval_fn(
        cfg,
        sums,
        clo_gen,
        clo_stin,
        clo_astin,
        xav_a64_sa_fn_ret_m(nm, mv_sets, rmv_m),
        al_has(fpfns, nm),
        al_at_c<0>(wmeta),
        fn_fl
      );
      const auto nv = al_if(al_is_null(old), [&]() { return raw; }, [&]() { return xav_a64_sa_sum_or(old, raw); });
      if ((al_is_null(old) && al_truthy(xav_a64_sa_sum_zero_p(nv))) ||
        ((!al_is_null(old)) && al_truthy(xav_a64_sa_sum_eq_p(nv, old)))) {
        return xav_a64_sa_wl(
          qf1,
          qb,
          inq1,
          cfgm,
          callers,
          sums,
          clo_gen,
          clo_stin,
          clo_astin,
          mv_sets,
          rmv_m,
          icall_ls,
          fpfns,
          ataken,
          order,
          wmeta,
          al_fx_sub(fuel, int64_t{1})
        );
      } else {
        const auto has_at = (al_len(ataken) > int64_t{0});
        const auto cg1 = al_if(((!al_truthy(has_at)) || al_has(ataken, nm)), [&]() { return (clo_gen | al_at_c<0>(nv)); }, [&]() { return clo_gen; });
        const auto st_m = (al_at_c<5>(nv) & int64_t{1023});
        const auto cs1 = al_if(al_has(ataken, nm), [&]() { return (clo_stin | st_m); }, [&]() { return clo_stin; });
        const auto ca1 = [&]() -> AlVal {
          if (al_has(ataken, nm) && (!(st_m == int64_t{0}))) {
            const auto ar = al_get(ataken, nm);
            const auto ov = al_map_get_or(clo_astin, ar, int64_t{0});
            const auto nv2 = (ov | st_m);
            if (nv2 == ov) {
              return clo_astin;
            } else {
              return al_put(clo_astin, ar, nv2);
            }
          } else {
            return clo_astin;
          }
        }();
        const auto cs_wl = al_if(al_has(al_at_c<3>(wmeta), nm), [&]() { return al_cons(nm, al_map_get_or(callers, nm, nullptr)); }, [&]() { return al_map_get_or(callers, nm, nullptr); });
        const auto [qb1, inq2] = xav_a64_sa_wl_enq(cs_wl, al_at_c<4>(wmeta), qb, inq1);
        const auto [qb2, inq3] = [&]() -> std::tuple<AlVal, AlVal> {
          if (((!(cg1 == clo_gen)) || (!(cs1 == clo_stin)) || (!(al_eq(ca1, clo_astin)))) &&
            al_is_pair(icall_ls)) {
            return xav_a64_sa_wl_enq(icall_ls, al_at_c<4>(wmeta), qb1, inq2);
          } else {
            return std::make_tuple(qb1, inq2);
          }
        }();
        return xav_a64_sa_wl(
          qf1,
          qb2,
          inq3,
          cfgm,
          callers,
          al_put(sums, nm, nv),
          cg1,
          cs1,
          ca1,
          mv_sets,
          rmv_m,
          icall_ls,
          fpfns,
          ataken,
          order,
          wmeta,
          al_fx_sub(fuel, int64_t{1})
        );
      }
    }
  }
}

/// Collect `(values adr-fns icall-set fp-set ataken ext-clo t5-preds (vec ro-set selfrec wr-set))` across `cfgs`.
// local
[[nodiscard]] std::tuple<std::vector<AlVal>, XaiStrSet, XaiStrSet, AlMap, bool, XaiStrIntMap, std::vector<AlVal>> xav_a64_sa_collect(std::vector<AlVal> cfgs, AlMap cfgm, std::vector<AlVal> adr_fns, XaiStrSet icalls, XaiStrSet fpfns, AlMap ataken, bool ext_clo, XaiStrIntMap t5p, XaiStrSet ro_set, XaiStrSet selfrec, XaiStrSet wr_set) {
  if (al_list_empty(cfgs)) {
    return std::make_tuple(adr_fns, icalls, fpfns, ataken, ext_clo, t5p, std::vector<AlVal>{ro_set, selfrec, wr_set});
  } else {
    const auto c = al_head(cfgs);
    const auto cfg = al_tail(c);
    if (!al_is_pair(cfg)) {
      return xav_a64_sa_collect(
        al_tail(cfgs),
        cfgm,
        adr_fns,
        icalls,
        fpfns,
        ataken,
        ext_clo,
        t5p,
        ro_set,
        selfrec,
        wr_set
      );
    } else {
      const auto nm = al_head(c);
      const auto tk = xav_a64_sa_t5_pred_kind(cfg);
      const auto [fl, at1, ex1] = xav_a64_sa_scan_fn(
        al_nth(int64_t{0}, cfg),
        int64_t{0},
        al_len(al_nth(int64_t{0}, cfg)),
        int64_t{0},
        nm,
        cfgm,
        ataken,
        ext_clo
      );
      return xav_a64_sa_collect(
        al_tail(cfgs),
        cfgm,
        al_if(((fl & int64_t{1}) == int64_t{0}), [&]() { return adr_fns; }, [&]() { return al_cons(nm, adr_fns); }),
        al_if(((fl & int64_t{2}) == int64_t{0}), [&]() { return icalls; }, [&]() { return al_put(icalls, nm, true); }),
        al_if(((fl & int64_t{4}) == int64_t{0}), [&]() { return fpfns; }, [&]() { return al_put(fpfns, nm, true); }),
        at1,
        al_truthy(ex1),
        al_if((tk == int64_t{0}), [&]() { return t5p; }, [&]() { return al_put(t5p, nm, tk); }),
        al_if(((fl & int64_t{72}) == int64_t{72}), [&]() { return al_put(ro_set, nm, true); }, [&]() { return ro_set; }),
        al_if(((fl & int64_t{16}) == int64_t{0}), [&]() { return selfrec; }, [&]() { return al_put(selfrec, nm, true); }),
        al_if(((fl & int64_t{32}) == int64_t{0}), [&]() { return wr_set; }, [&]() { return al_put(wr_set, nm, true); })
      );
    }
  }
}

/// Precompute once per module `(vec sums clo-gen icalls fpfns clo-stin clo-astin t5-preds ro-set has-tcout xstr-lens)`:
/// per-function static-label generation, pass-through transfer, arity-scoped closure sinks, bounded literal lengths, and flags.
[[nodiscard]] std::vector<AlVal> xav_a64_build_sa_ret(std::vector<AlVal> cfgs, AlMap cfgm, std::vector<AlVal> mv_sets, XaiStrIntMap rmv_m, std::vector<AlVal> mir_fns, auto lmod) {
  const auto [adr_fns, icalls, fpfns0, ataken, ext_clo, t5p, sets3] = xav_a64_sa_collect(
    cfgs,
    cfgm,
    {},
    AlMap{},
    AlMap{},
    {},
    false,
    AlMap{},
    AlMap{},
    AlMap{},
    AlMap{}
  );
  const auto ro_set = al_at_c<0>(sets3);
  const auto selfrec = al_at_c<1>(sets3);
  const auto wr_set = al_at_c<2>(sets3);
  if (al_is_null(adr_fns) && (!al_truthy(ext_clo))) {
    return std::vector<AlVal>{
      AlMap{},
      int64_t{0},
      icalls,
      fpfns0,
      int64_t{0},
      AlMap{},
      t5p,
      ro_set,
      nullptr,
      AlMap{},
    };
  } else {
    const auto [order0, callers] = xav_a64_cg_order_callers(cfgs, cfgm);
    const auto xlens = xav_a64_build_xstr_lens(mir_fns, lmod, ro_set);
    const auto icall_ls = al_map_keys(icalls);
    const auto [order, need] = xav_a64_sa_prune_order(
      order0,
      adr_fns,
      callers,
      cfgm,
      icalls,
      icall_ls,
      ataken,
      ext_clo
    );
    const auto wmeta = std::vector<AlVal>{xlens, ro_set, wr_set, selfrec, need};
    const auto fp_seeds = al_if((al_len(fpfns0) == int64_t{0}), [&]() { return nullptr; }, [&]() { return al_append(al_map_keys(fpfns0), icall_ls); });
    const auto fpfns1 = xav_list_fold(
      [=](XaiStrSet acc, auto nm) -> XaiStrSet {
        return al_put(acc, nm, true);
      },
      fpfns0,
      fp_seeds
    );
    const auto fpfns = al_if(al_list_empty(fp_seeds), [&]() { return fpfns1; }, [&]() { return xav_a64_sa_fp_bfs(fp_seeds, nullptr, callers, fpfns1); });
    const auto inq0 = xav_list_fold(
      [=](XaiStrSet acc, auto nm) -> XaiStrSet {
        return al_put(acc, nm, true);
      },
      AlMap{},
      order
    );
    const auto cg0 = al_if(al_truthy(ext_clo), [&]() { return al_at_c<0>(xav_a64_sa_top_sum(int64_t{255})); }, [&]() { return int64_t{0}; });
    const auto cs0 = (al_truthy(ext_clo) ? int64_t{1023} : int64_t{0});
    const auto ca0 = al_if(al_truthy(ext_clo), [&]() { return al_put(AlMap{}, int64_t{-1}, int64_t{1023}); }, [&]() { return AlMap{}; });
    const auto [sums, clo_gen, clo_stin, clo_astin] = xav_a64_sa_wl(
      order,
      {},
      inq0,
      cfgm,
      callers,
      {},
      cg0,
      cs0,
      ca0,
      mv_sets,
      rmv_m,
      icall_ls,
      fpfns,
      ataken,
      order,
      wmeta,
      al_fx_add(int64_t{256}, al_fx_mul(int64_t{32}, xav_list_len(order)))
    );
    const auto has_tco = al_or(
      (!((clo_gen & int64_t{1099511627776LL}) == int64_t{0})),
      [&]() -> AlVal {
        return al_map_fold([=](bool b, [[maybe_unused]] auto _k, std::vector<AlVal> v) -> bool {
          return (b || (!((al_at_c<0>(v) & int64_t{1099511627776LL}) == int64_t{0})));
        }, nullptr, sums);
      }
    );
    return std::vector<AlVal>{
      sums,
      clo_gen,
      icalls,
      fpfns,
      clo_stin,
      clo_astin,
      t5p,
      ro_set,
      has_tco,
      xlens,
    };
  }
}

/// Packed 41-bit static-label taint returned by call `ins` (`bl` or `blr`) from state `st` and `ctx` in O(1): applies
/// the precomputed module summary (`sums`/`clo-gen`) and runtime field-reader pass-through (`xav-a64-rt-sa-pass-mask`)
/// to caller's tainted GPR, FP, and TC extra-argument inputs with zero per-call callee re-walks.
[[nodiscard]] int64_t xav_a64_call_sa_pack(std::vector<AlVal> ins, std::vector<AlVal> st, std::vector<AlVal> ctx) {
  const auto op = al_head(ins);
  const auto sa_info = al_at_c<9>(ctx);
  const auto sums = al_at_c<0>(sa_info);
  const auto clo_gen = al_at_c<1>(sa_info);
  if (al_eq(op, al_sym("blr"))) {
    return clo_gen;
  } else {
    const auto tgt = xav_i1(ins);
    if (!al_is_str(tgt)) {
      return clo_gen;
    } else if (al_equal(tgt, "rt_call_clo") ||
      al_equal(tgt, "rt_b_funcall") ||
      al_equal(tgt, "rt_b_apply")) {
      return clo_gen;
    } else if (al_truthy(xav_str_starts_with_p(tgt, "rt_"))) {
      const auto pm = xav_a64_rt_sa_pass_mask(tgt);
      const auto sa_all = ((al_at_c<25>(st) & int64_t{1073741823}) | al_shr(al_at_c<25>(st), int64_t{30}));
      if ((!(pm == int64_t{0})) && (!((sa_all & pm) == int64_t{0}))) {
        return int64_t{1};
      } else {
        return int64_t{0};
      }
    } else {
      const auto sv = al_map_get_or(sums, tgt, nullptr);
      const auto fsa_cs = (al_at_c<28>(st) & int64_t{4294902015LL});
      const auto fp_keep = al_if(((!(fsa_cs == int64_t{0})) && (!(al_has(al_at_c<3>(sa_info), tgt)))), [&]() { return al_shl(fsa_cs, int64_t{8}); }, [&]() { return int64_t{0}; });
      if (al_is_null(sv)) {
        return fp_keep;
      } else {
        const auto sa_raw = al_at_c<25>(st);
        const auto t5_trap = (al_map_get_or(al_at_c<6>(sa_info), tgt, int64_t{0}) == int64_t{2});
        const auto sa_hi = al_if(al_truthy(t5_trap), [&]() { return (al_shr(sa_raw, int64_t{30}) & int64_t{1073741822}); }, [&]() { return al_shr(sa_raw, int64_t{30}); });
        const auto sa8 = (((sa_raw & int64_t{1073741823}) | sa_hi) & int64_t{255});
        const auto fin = ((fsa_cs == int64_t{0}) ? int64_t{0} : int64_t{256});
        const auto tr_sv = [&]() -> AlVal {
          if (al_len(sv) >= int64_t{8}) {
            const auto tr7 = al_at_c<7>(sv);
            return ((tr7 & int64_t{8589934591LL}) | al_shl((al_shr(tr7, int64_t{51}) & int64_t{255}), int64_t{51}));
          } else {
            return int64_t{8589934591LL};
          }
        }();
        const auto tcin = (al_truthy(xav_a64_tcf_hits_rd_p(al_at_c<24>(st), tr_sv)) ? int64_t{512} : int64_t{0});
        const auto in10 = (sa8 | (fin | tcin));
        const auto x1_gen_only = [&]() -> AlVal {
          if ((!((al_at_c<0>(sv) & int64_t{2}) == int64_t{0})) &&
            (((al_shr(al_at_c<1>(sv), int64_t{10}) & int64_t{1023}) & in10) == int64_t{0})) {
            return int64_t{2199023255552LL};
          } else {
            return int64_t{0};
          }
        }();
        const auto x0_hi = [&]() -> AlVal {
          if ((!((al_at_c<0>(sv) & int64_t{1}) == int64_t{0})) &&
            (((al_at_c<1>(sv) & int64_t{1023}) & in10) == int64_t{0}) &&
            ((al_at_c<0>(sv) & int64_t{2199023255552LL}) == int64_t{0})) {
            return int64_t{8796093022208LL};
          } else {
            return int64_t{0};
          }
        }();
        const auto x1_hi = [&]() -> AlVal {
          if ((!(x1_gen_only == int64_t{0})) &&
            ((al_at_c<0>(sv) & int64_t{4398046511104LL}) == int64_t{0})) {
            return int64_t{4398046511104LL};
          } else {
            return int64_t{0};
          }
        }();
        return (x0_hi | (x1_hi | (x1_gen_only | (fp_keep | (xav_a64_sa_eval_sum(sv, in10) & int64_t{1152914907537080319LL})))));
      }
    }
  }
}

/// Build an AArch64 R1-R4 GC-root abstract state vector (16 slots):
///   5: nfx (non-fixnum tagged mask), 12: cmp-fx-m (bitmask of GPRs proven fixnum on eq/cbz),
///   14: pfix (proven-fixnum mask: (w & 7) == 0), 15: orr-m (map rd -> bitmask of orr-r inputs for combined tag checks).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_gc_mk(int64_t sp, bool fr, int64_t fp, int64_t hn, int64_t rr, int64_t nfx, int64_t am, int64_t vn, XaiIntIntMap sl, XaiIntIntMap cs, int64_t cd, XaiIntIntMap csl, int64_t cfxm, int64_t cinv, int64_t pfix, XaiIntIntMap orrm) {
  return std::vector<AlVal>{
    sp,
    fr,
    fp,
    hn,
    rr,
    nfx,
    am,
    vn,
    sl,
    cs,
    cd,
    csl,
    cfxm,
    cinv,
    pfix,
    orrm,
  };
}

/// True when AIR parameter fact list `fs` carries the verified `fix` fact.
// local
[[nodiscard]] bool xav_a64_gc_facts_fix_p(auto fs) {
  if (!al_is_pair(fs)) {
    return false;
  } else if (al_equal(xav_air_id(al_head(fs)), "fix")) {
    return true;
  } else {
    return xav_a64_gc_facts_fix_p(al_tail(fs));
  }
}

/// Compute `(values gpr-pfix extra-pfix)` bitmasks from verified AIR-L parameter list `ps` (`(name ty [facts])`):
/// `gpr-pfix` bits `0..7` cover `x0..x7`, `extra-pfix` bit `k` covers TC extra-arg `k` at `[x28 + 512 + 8*k]`.
// local
[[nodiscard]] std::tuple<int64_t, int64_t> xav_a64_gc_air_pfix_loop(auto ps, int64_t g, int64_t gm, int64_t em) {
  if (!al_is_pair(ps)) {
    return std::make_tuple(gm, em);
  } else {
    const auto p = al_head(ps);
    const auto ty = al_if((al_is_pair(p) && al_is_pair(al_tail(p))), [&]() { return al_nth(int64_t{1}, p); }, [&]() { return nullptr; });
    const auto is_fp = al_or(xav_t2_rep_fp_p(ty), [&]() -> AlVal { return xav_t2_rep_simd_p(ty); });
    const auto fs = al_if((al_is_pair(p) && (xav_list_len(p) >= int64_t{3})), [&]() { return al_nth(int64_t{2}, p); }, [&]() { return nullptr; });
    const auto is_val = al_equal(xav_air_id(ty), "val");
    const auto is_fx = al_and(is_val, [&]() -> AlVal { return xav_a64_gc_facts_fix_p(fs); });
    if (al_truthy(is_fp)) {
      return xav_a64_gc_air_pfix_loop(al_tail(ps), g, gm, em);
    } else {
      const auto ngm = al_if((al_truthy(is_fx) && (g < int64_t{8})), [&]() { return (gm | xav_bit(g)); }, [&]() { return gm; });
      const auto nem = al_if((al_truthy(is_fx) && (g >= int64_t{8}) && (g < int64_t{60})), [&]() { return (em | xav_bit(al_fx_sub(g, int64_t{8}))); }, [&]() { return em; });
      return xav_a64_gc_air_pfix_loop(al_tail(ps), al_fx_add(g, int64_t{1}), ngm, nem);
    }
  }
}

/// Collect MIR labels of sibling functions whose verified AIR-L calls carry `(facts fix)` (already checked by AIR verifier).
// local
[[nodiscard]] XaiStrSet xav_a64_gc_scan_fixcalls_insts(auto insts, XaiStrSet acc) {
  if (!al_is_pair(insts)) {
    return acc;
  } else {
    const auto it = al_head(insts);
    const auto acc1 = [&]() -> AlVal {
      if (al_is_pair(it) &&
        al_equal(xav_air_id(al_head(it)), "=") &&
        (xav_list_len(it) >= int64_t{4})) {
        const auto rhs = al_nth(int64_t{2}, it);
        const auto rop = al_if(al_is_pair(rhs), [&]() { return xav_air_id(al_head(rhs)); }, [&]() { return ""; });
        const auto callee = [&]() -> AlVal {
          if ((al_equal(rop, "call") || al_equal(rop, "call.u")) &&
            al_is_pair(al_tail(rhs)) &&
            al_is_pair(al_nth(int64_t{1}, rhs)) &&
            al_equal(xav_air_id(al_head(al_nth(int64_t{1}, rhs))), "sym")) {
            return xav_air_id(al_nth(int64_t{1}, al_nth(int64_t{1}, rhs)));
          } else {
            return nullptr;
          }
        }();
        if (al_is_str(callee) && xav_a64_gc_inst_has_fix_fact_p(al_tail(al_tail(al_tail(it))))) {
          return al_put(acc, callee, true);
        } else {
          return acc;
        }
      } else {
        return acc;
      }
    }();
    return xav_a64_gc_scan_fixcalls_insts(al_tail(insts), acc1);
  }
}

/// True when trailing clauses of an AIR `(= ...)` form include `(facts ... fix ...)`.
// local
[[nodiscard]] bool xav_a64_gc_inst_has_fix_fact_p(auto clauses) {
  if (!al_is_pair(clauses)) {
    return false;
  } else if (al_is_pair(al_head(clauses)) &&
    al_equal(xav_air_id(al_head(al_head(clauses))), "facts") &&
    xav_a64_gc_facts_fix_p(al_tail(al_head(clauses)))) {
    return true;
  } else {
    return xav_a64_gc_inst_has_fix_fact_p(al_tail(clauses));
  }
}

/// Scan all blocks of AIR-L functions `afns` for verified `(facts fix)` direct call targets.
// local
[[nodiscard]] XaiStrSet xav_a64_gc_scan_fixcalls_blks(auto blks, XaiStrSet acc) {
  if (!al_is_pair(blks)) {
    return acc;
  } else {
    const auto b = al_head(blks);
    return xav_a64_gc_scan_fixcalls_blks(
      al_tail(blks),
      [&]() -> AlVal {
        if (al_is_pair(b) &&
          al_equal(xav_air_id(al_head(b)), "block") &&
          (xav_list_len(b) >= int64_t{4})) {
          return xav_a64_gc_scan_fixcalls_insts(al_tail(al_tail(al_tail(b))), acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Collect local SSA names in `afn` proven to be tagged fixnums (`(fix)` params, `h.const (i ...)`, `l.fix.word`, `(facts ... fix)`).
// local
[[nodiscard]] XaiStrSet xav_a64_gc_fn_fix_vars_params(auto ps, XaiStrSet acc) {
  if (!al_is_pair(ps)) {
    return acc;
  } else {
    const auto p = al_head(ps);
    const auto nm = al_if(al_is_pair(p), [&]() { return xav_air_id(al_head(p)); }, [&]() { return nullptr; });
    const auto fs = al_if((al_is_pair(p) && (xav_list_len(p) >= int64_t{3})), [&]() { return al_nth(int64_t{2}, p); }, [&]() { return nullptr; });
    return xav_a64_gc_fn_fix_vars_params(
      al_tail(ps),
      al_if((al_is_str(nm) && xav_a64_gc_facts_fix_p(fs)), [&]() { return al_put(acc, nm, true); }, [&]() { return acc; })
    );
  }
}

/// Scan instructions of one block to add proven-fixnum SSA destinations into `acc` (consulting GFP `cand` for calls).
// local
[[nodiscard]] XaiStrSet xav_a64_gc_fn_fix_vars_insts(auto insts, XaiStrIntMap cand, XaiStrSet acc) {
  if (!al_is_pair(insts)) {
    return acc;
  } else {
    const auto it = al_head(insts);
    const auto acc1 = [&]() -> AlVal {
      if (al_is_pair(it) &&
        al_equal(xav_air_id(al_head(it)), "=") &&
        (xav_list_len(it) >= int64_t{3})) {
        const auto dst = al_nth(int64_t{1}, it);
        const auto rhs = al_nth(int64_t{2}, it);
        const auto rop = al_if(al_is_pair(rhs), [&]() { return xav_air_id(al_head(rhs)); }, [&]() { return ""; });
        const auto cm = [&]() -> AlVal {
          if ((al_equal(rop, "call") || al_equal(rop, "call.u")) &&
            al_is_pair(al_tail(rhs)) &&
            al_is_pair(al_nth(int64_t{1}, rhs)) &&
            al_equal(xav_air_id(al_head(al_nth(int64_t{1}, rhs))), "sym")) {
            return al_map_get_or(cand, xav_air_id(al_nth(int64_t{1}, al_nth(int64_t{1}, rhs))), int64_t{0});
          } else {
            return int64_t{0};
          }
        }();
        if (al_is_pair(dst) && al_is_pair(al_head(dst))) {
          if (cm > int64_t{0}) {
            return xav_a64_gc_mv_call_fix(dst, int64_t{0}, cm, acc);
          } else {
            return acc;
          }
        } else {
          const auto dnm = al_if(al_is_pair(dst), [&]() { return xav_air_id(al_head(dst)); }, [&]() { return nullptr; });
          const auto is_fx = al_or(
            (!((cm & int64_t{1}) == int64_t{0})),
            [&]() -> AlVal {
              return al_or(
                al_equal(rop, "l.fix.word"),
                [&]() -> AlVal {
                  return al_or(
                    (al_equal(rop, "h.const") &&
                      al_is_pair(al_tail(rhs)) &&
                      al_is_pair(al_nth(int64_t{1}, rhs)) &&
                      al_equal(xav_air_id(al_head(al_nth(int64_t{1}, rhs))), "i")),
                    [&]() -> AlVal {
                      return al_or(
                        al_and(
                          (al_equal(rop, "h.refine") || al_equal(rop, "l.copy") || al_equal(rop, "h.copy")),
                          [&]() -> AlVal {
                            return al_and(
                              al_is_pair(al_tail(rhs)),
                              [&]() -> AlVal {
                                return [&]() -> AlVal {
                                  const auto sn = xav_air_id(al_nth(int64_t{1}, rhs));
                                  return (al_is_str(sn) && al_has(acc, sn));
                                }();
                              }
                            );
                          }
                        ),
                        [&]() -> AlVal {
                          return xav_a64_gc_inst_has_fix_fact_p(al_tail(al_tail(al_tail(it))));
                        }
                      );
                    }
                  );
                }
              );
            }
          );
          if (al_is_str(dnm) && al_truthy(is_fx)) {
            return al_put(acc, dnm, true);
          } else {
            return acc;
          }
        }
      } else {
        return acc;
      }
    }();
    return xav_a64_gc_fn_fix_vars_insts(al_tail(insts), cand, acc1);
  }
}

/// Scan all blocks of `afn` for proven-fixnum SSA names (entry/block params and instructions, one pass).
// local
[[nodiscard]] XaiStrSet xav_a64_gc_fn_fix_vars_blks_raw(auto blks, XaiStrIntMap cand, XaiStrSet acc) {
  if (!al_is_pair(blks)) {
    return acc;
  } else {
    const auto b = al_head(blks);
    if (al_is_pair(b) &&
      al_equal(xav_air_id(al_head(b)), "block") &&
      (xav_list_len(b) >= int64_t{4})) {
      const auto a1 = xav_a64_gc_fn_fix_vars_params(al_nth(int64_t{2}, b), acc);
      return xav_a64_gc_fn_fix_vars_blks_raw(
        al_tail(blks),
        cand,
        xav_a64_gc_fn_fix_vars_insts(al_tail(al_tail(al_tail(b))), cand, a1)
      );
    } else {
      return xav_a64_gc_fn_fix_vars_blks_raw(al_tail(blks), cand, acc);
    }
  }
}

/// Iterate instruction + non-entry non-handler block-parameter fixnum closure to fixpoint (bounded by `rem` rounds).
// local
[[nodiscard]] XaiStrSet xav_a64_gc_fn_fix_vars_fp(auto blks, XaiStrIntMap cand, AlMap jmap, XaiStrSet bad, XaiStrSet acc, int64_t rem) {
  if (rem <= int64_t{0}) {
    return acc;
  } else {
    const auto a1 = xav_a64_gc_fn_fix_vars_blks_raw(blks, cand, acc);
    const auto [a2, _chg] = xav_a64_gc_bparam_fix_sweep(blks, jmap, bad, a1, false);
    if (al_len(a2) == al_len(acc)) {
      return a2;
    } else {
      return xav_a64_gc_fn_fix_vars_fp(blks, cand, jmap, bad, a2, al_fx_sub(rem, int64_t{1}));
    }
  }
}

/// Scan all blocks of `afn` for proven-fixnum SSA names, closing over copies, direct calls, and non-entry non-handler phis.
// local
[[nodiscard]] XaiStrSet xav_a64_gc_fn_fix_vars_blks(auto blks, XaiStrIntMap cand, XaiStrSet acc) {
  const auto a1 = xav_a64_gc_fn_fix_vars_blks_raw(blks, cand, acc);
  if (!(xav_a64_gc_any_nonentry_bparams_p(blks, false))) {
    const auto a2 = xav_a64_gc_fn_fix_vars_blks_raw(blks, cand, a1);
    if (al_len(a2) == al_len(a1)) {
      return a2;
    } else {
      return xav_a64_gc_fn_fix_vars_fp(blks, cand, {}, AlMap{}, a2, int64_t{6});
    }
  } else {
    const auto [jmap, bad] = xav_a64_gc_collect_bparam_cfg(blks, false, {}, AlMap{});
    return xav_a64_gc_fn_fix_vars_fp(blks, cand, jmap, bad, a1, int64_t{8});
  }
}

/// Return the last element of non-empty list `xs`, or nil.
// local
[[nodiscard]] AlVal xav_a64_gc_last_elem(auto xs) {
  if (!al_is_pair(xs)) {
    return nullptr;
  } else if (al_is_null(al_tail(xs))) {
    return al_head(xs);
  } else {
    return xav_a64_gc_last_elem(al_tail(xs));
  }
}

/// Return `t` when every parameter/return type in AIR-L return-type list `rtys` is `"val"` (so return index == GPR `x0..x7`).
// local
[[nodiscard]] bool xav_a64_gc_all_val_rtys_p(auto rtys) {
  if (!al_is_pair(rtys)) {
    return true;
  } else if (al_equal(xav_air_id(al_head(rtys)), "val")) {
    return xav_a64_gc_all_val_rtys_p(al_tail(rtys));
  } else {
    return false;
  }
}

/// Compute 8-bit proven-fixnum bitmask (`x0..x7`) of `ret`/`ret.u` operands `args` given proven-fixnum SSA set `fvars`.
// local
[[nodiscard]] int64_t xav_a64_gc_ret_args_fix_mask(auto args, int64_t i, XaiStrSet fvars, int64_t acc) {
  if ((!al_is_pair(args)) || (i >= int64_t{8})) {
    return acc;
  } else {
    const auto arg = al_head(args);
    const auto is_fx = al_or(
      (al_is_pair(arg) && al_equal(xav_air_id(al_head(arg)), "i")),
      [&]() -> AlVal {
        return [&]() -> AlVal {
          const auto vn = xav_air_id(arg);
          return (al_is_str(vn) && al_has(fvars, vn));
        }();
      }
    );
    return xav_a64_gc_ret_args_fix_mask(
      al_tail(args),
      al_fx_add(i, int64_t{1}),
      fvars,
      al_if(al_truthy(is_fx), [&]() { return (acc | xav_bit(i)); }, [&]() { return acc; })
    );
  }
}

/// Intersect 8-bit proven-fixnum return bitmask (`x0..x7`) across every `ret`/`tailcall` terminator in `blks`.
// local
[[nodiscard]] int64_t xav_a64_gc_fn_rets_fix_mask(auto blks, XaiStrSet fvars, XaiStrIntMap cand, int64_t acc) {
  if ((!al_is_pair(blks)) || (acc == int64_t{0})) {
    return acc;
  } else {
    const auto b = al_head(blks);
    if (!(al_is_pair(b) &&
      al_equal(xav_air_id(al_head(b)), "block") &&
      (xav_list_len(b) >= int64_t{4}))) {
      return xav_a64_gc_fn_rets_fix_mask(al_tail(blks), fvars, cand, acc);
    } else {
      const auto tm = xav_a64_gc_last_elem(al_tail(al_tail(al_tail(b))));
      const auto top = al_if(al_is_pair(tm), [&]() { return xav_air_id(al_head(tm)); }, [&]() { return ""; });
      if (al_equal(top, "ret") || al_equal(top, "ret.u")) {
        return xav_a64_gc_fn_rets_fix_mask(
          al_tail(blks),
          fvars,
          cand,
          (acc & xav_a64_gc_ret_args_fix_mask(al_tail(tm), int64_t{0}, fvars, int64_t{0}))
        );
      } else if (al_equal(top, "tailcall") || al_equal(top, "tailcall.u")) {
        const auto tc = [&]() -> AlVal {
          if (al_is_pair(al_tail(tm)) &&
            al_is_pair(al_nth(int64_t{1}, tm)) &&
            al_equal(xav_air_id(al_head(al_nth(int64_t{1}, tm))), "sym")) {
            return xav_air_id(al_nth(int64_t{1}, al_nth(int64_t{1}, tm)));
          } else {
            return "";
          }
        }();
        return xav_a64_gc_fn_rets_fix_mask(
          al_tail(blks),
          fvars,
          cand,
          (acc & al_map_get_or(cand, tc, int64_t{0}))
        );
      } else if (al_equal(top, "tailcall.rt") || al_equal(top, "tailcall.clo")) {
        return int64_t{0};
      } else {
        return xav_a64_gc_fn_rets_fix_mask(al_tail(blks), fvars, cand, acc);
      }
    }
  }
}

/// True when block list `blks` contains at least one `(block ...)` form (excluding body-less `extern` declarations).
// local
[[nodiscard]] bool xav_a64_gc_has_blk_p(auto blks) {
  if (!al_is_pair(blks)) {
    return false;
  } else if (al_is_pair(al_head(blks)) &&
    al_equal(xav_air_id(al_head(al_head(blks))), "block") &&
    (xav_list_len(al_head(blks)) >= int64_t{4})) {
    return true;
  } else {
    return xav_a64_gc_has_blk_p(al_tail(blks));
  }
}

/// Collect all defined AIR-L functions (with >= 1 block) having `val` or all-`val` MV return signature mapped to `255` for GFP.
// local
[[nodiscard]] XaiStrIntMap xav_a64_gc_air_fn_masks(auto afns, XaiStrIntMap acc) {
  if (!al_is_pair(afns)) {
    return acc;
  } else {
    const auto f = al_head(afns);
    const auto fnm = al_if((al_is_pair(f) && (xav_list_len(f) >= int64_t{6})), [&]() { return xav_air_id(al_nth(int64_t{1}, f)); }, [&]() { return nullptr; });
    const auto rtys = al_if((al_is_pair(f) && (xav_list_len(f) >= int64_t{6})), [&]() { return al_nth(int64_t{4}, f); }, [&]() { return nullptr; });
    const auto ok = al_and(
      al_or(
        al_equal(xav_air_id(rtys), "val"),
        [&]() -> AlVal {
          return (al_is_pair(rtys) && xav_a64_gc_all_val_rtys_p(rtys));
        }
      ),
      [&]() -> AlVal {
        return xav_a64_gc_has_blk_p(al_tail(al_tail(al_tail(al_tail(f)))));
      }
    );
    return xav_a64_gc_air_fn_masks(
      al_tail(afns),
      al_if((al_is_str(fnm) && al_truthy(ok)), [&]() { return al_put(acc, fnm, int64_t{255}); }, [&]() { return acc; })
    );
  }
}

/// Insert target block names from `(bname . args)` pairs `refs` into `hset`.
// local
[[nodiscard]] XaiStrSet xav_a64_gc_add_ref_names(std::vector<AlVal> refs, XaiStrSet hset) {
  if (al_list_empty(refs)) {
    return hset;
  } else {
    return xav_a64_gc_add_ref_names(al_tail(refs), al_put(hset, al_head(al_head(refs)), true));
  }
}

/// Record `(blk bname ...)` instruction operands in `insts` into `hset` so unwind/handler targets stay excluded.
// local
[[nodiscard]] XaiStrSet xav_a64_gc_blk_opnds_set(auto insts, XaiStrSet hset) {
  if (!al_is_pair(insts)) {
    return hset;
  } else {
    const auto it = al_head(insts);
    const auto rhs = [&]() -> AlVal {
      if (al_is_pair(it) &&
        al_equal(xav_air_id(al_head(it)), "=") &&
        (xav_list_len(it) >= int64_t{3})) {
        return al_nth(int64_t{2}, it);
      } else {
        return it;
      }
    }();
    const auto refs = al_if(al_is_pair(rhs), [&]() { return xav_air_collect_blk_opnds_loop(al_tail(rhs), nullptr); }, [&]() { return nullptr; });
    return xav_a64_gc_blk_opnds_set(al_tail(insts), xav_a64_gc_add_ref_names(refs, hset));
  }
}

/// Append `(bname . args)` terminator edges `refs` into `jmap` (`bname -> list of arg-lists`).
// local
[[nodiscard]] AlMap xav_a64_gc_add_edges(std::vector<AlVal> refs, AlMap jmap) {
  if (al_list_empty(refs)) {
    return jmap;
  } else {
    const auto r = al_head(refs);
    const auto bn = al_head(r);
    return xav_a64_gc_add_edges(
      al_tail(refs),
      al_put(jmap, bn, al_cons(al_tail(r), al_map_get_or(jmap, bn, nullptr)))
    );
  }
}

/// Extract outgoing `(bname . args)` edges from raw AIR-L terminator `tm` (`jump`, `br`, `switch`).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_gc_bparam_term_edges(auto tm) {
  if (!al_is_pair(tm)) {
    return {};
  } else {
    const auto op = xav_air_id(al_head(tm));
    const auto args = al_tail(tm);
    if (al_equal(op, "jump") && al_is_pair(args)) {
      if (al_is_pair(al_head(args))) {
        const auto [ok, r, _e] = xav_air_parse_blk_ref(al_head(args));
        if (al_truthy(ok)) {
          return std::vector<AlVal>{r};
        } else {
          return {};
        }
      } else {
        const auto bn = xav_air_id(al_head(args));
        if (al_is_str(bn)) {
          return std::vector<AlVal>{al_cons(bn, al_tail(args))};
        } else {
          return {};
        }
      }
    } else if (al_equal(op, "br") && (xav_list_len(args) == int64_t{3})) {
      const auto [ok1, r1, _e1] = xav_air_parse_blk_ref(al_nth(int64_t{1}, args));
      const auto [ok2, r2, _e2] = xav_air_parse_blk_ref(al_nth(int64_t{2}, args));
      return al_append(al_if(al_truthy(ok1), [&]() { return al_list(r1); }, [&]() { return nullptr; }), al_if(al_truthy(ok2), [&]() { return al_list(r2); }, [&]() { return nullptr; }));
    } else if (al_equal(op, "switch") &&
      (xav_list_len(args) >= int64_t{3}) &&
      al_is_pair(al_nth(int64_t{2}, args)) &&
      al_equal(xav_air_id(al_head(al_nth(int64_t{2}, args))), "default") &&
      al_is_pair(al_tail(al_nth(int64_t{2}, args)))) {
      const auto [ok_a, arefs, _ea] = [&]() -> std::tuple<AlVal, AlVal, AlVal> {
        if (al_is_null(al_nth(int64_t{1}, args))) {
          return std::make_tuple(true, nullptr, nullptr);
        } else {
          return xav_air_parse_sw_arms(al_nth(int64_t{1}, args), nullptr);
        }
      }();
      const auto [ok_d, dref, _ed] = xav_air_parse_blk_ref(al_nth(int64_t{1}, al_nth(int64_t{2}, args)));
      return al_append(al_if(al_truthy(ok_d), [&]() { return al_list(dref); }, [&]() { return nullptr; }), al_if(al_truthy(ok_a), [&]() { return arefs; }, [&]() { return nullptr; }));
    } else {
      return {};
    }
  }
}

/// Collect `(values jmap bad-blks)` across `blks`: incoming `jump`/`br`/`switch` edge-arg lists plus entry/handler set.
// local
[[nodiscard]] std::tuple<AlMap, XaiStrSet> xav_a64_gc_collect_bparam_cfg(auto blks, bool seen_entry, AlMap jmap, XaiStrSet bad) {
  if (!al_is_pair(blks)) {
    return std::make_tuple(jmap, bad);
  } else {
    const auto b = al_head(blks);
    if (!(al_is_pair(b) &&
      al_equal(xav_air_id(al_head(b)), "block") &&
      (xav_list_len(b) >= int64_t{4}))) {
      return xav_a64_gc_collect_bparam_cfg(al_tail(blks), seen_entry, jmap, bad);
    } else {
      const auto bn = xav_air_id(al_nth(int64_t{1}, b));
      const auto body = al_tail(al_tail(al_tail(b)));
      const auto tm = xav_a64_gc_last_elem(body);
      const auto j1 = xav_a64_gc_add_edges(xav_a64_gc_bparam_term_edges(tm), jmap);
      [[maybe_unused]] const auto _x_th_1 = al_if((al_is_str(bn) && ((!seen_entry) || xav_a64_gc_blk_handler_p(b))), [&]() { return al_put(bad, bn, true); }, [&]() { return bad; });
      [[maybe_unused]] const auto _x_th_2 = xav_a64_gc_blk_opnds_set(body, _x_th_1);
      return xav_a64_gc_collect_bparam_cfg(al_tail(blks), true, j1, _x_th_2);
    }
  }
}

/// True when every incoming edge in `edges` supplies a proven-fixnum operand (`(i ...)` or in `fvars`) at slot `idx`.
// local
[[nodiscard]] bool xav_a64_gc_edges_all_fix_p(auto edges, int64_t idx, XaiStrSet fvars) {
  if (!al_is_pair(edges)) {
    return true;
  } else {
    const auto args = al_head(edges);
    if (al_is_pair(args) && (xav_list_len(args) > idx)) {
      const auto arg = al_nth(idx, args);
      const auto ok = al_or(
        (al_is_pair(arg) && al_equal(xav_air_id(al_head(arg)), "i")),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto vn = xav_air_id(arg);
            return (al_is_str(vn) && al_has(fvars, vn));
          }();
        }
      );
      if (al_truthy(ok)) {
        return xav_a64_gc_edges_all_fix_p(al_tail(edges), idx, fvars);
      } else {
        return false;
      }
    } else {
      return false;
    }
  }
}

/// Add `val` block parameters of `ps` whose incoming edges in `edges` all pass proven-fixnum values into `fvars`.
// local
[[nodiscard]] std::tuple<XaiStrSet, bool> xav_a64_gc_bparam_fix_ps(auto ps, int64_t idx, auto edges, XaiStrSet fvars, bool chg) {
  if (!al_is_pair(ps)) {
    return std::make_tuple(fvars, chg);
  } else {
    const auto p = al_head(ps);
    const auto nm = al_if(al_is_pair(p), [&]() { return xav_air_id(al_head(p)); }, [&]() { return nullptr; });
    const auto ty = al_if((al_is_pair(p) && al_is_pair(al_tail(p))), [&]() { return xav_air_id(al_nth(int64_t{1}, p)); }, [&]() { return nullptr; });
    const auto add = (al_is_str(nm) &&
      al_equal(ty, "val") &&
      (!(al_has(fvars, nm))) &&
      xav_a64_gc_edges_all_fix_p(edges, idx, fvars));
    return xav_a64_gc_bparam_fix_ps(
      al_tail(ps),
      al_fx_add(idx, int64_t{1}),
      edges,
      al_if(al_truthy(add), [&]() { return al_put(fvars, nm, true); }, [&]() { return fvars; }),
      (chg || al_truthy(add))
    );
  }
}

/// True when AIR-L block `b` carries a `(attrs ... handler ...)` or `(attrs ... (handler ...) ...)` clause.
// local
[[nodiscard]] bool xav_a64_gc_blk_handler_p(auto b) {
  const auto body = al_if((al_is_pair(b) && (xav_list_len(b) >= int64_t{4})), [&]() { return al_tail(al_tail(al_tail(b))); }, [&]() { return nullptr; });
  return (al_is_pair(body) &&
    al_is_pair(al_head(body)) &&
    al_equal(xav_air_id(al_head(al_head(body))), "attrs") &&
    xav_a64_gc_attrs_has_p(al_tail(al_head(body)), "handler"));
}

/// True when attribute list `xs` contains `want` as an atom or headed clause `(want ...)`.
// local
[[nodiscard]] bool xav_a64_gc_attrs_has_p(auto xs, std::string want) {
  if (!al_is_pair(xs)) {
    return false;
  } else if (al_equal(xav_air_id(al_head(xs)), want) ||
    (al_is_pair(al_head(xs)) && al_equal(xav_air_id(al_head(al_head(xs))), want))) {
    return true;
  } else {
    return xav_a64_gc_attrs_has_p(al_tail(xs), want);
  }
}

/// One monotone sweep promoting parameterized non-entry non-handler block params in `blks` whose edges are all fixnum.
// local
[[nodiscard]] std::tuple<XaiStrSet, bool> xav_a64_gc_bparam_fix_sweep(auto blks, AlMap jmap, XaiStrSet bad, XaiStrSet fvars, bool chg) {
  if (!al_is_pair(blks)) {
    return std::make_tuple(fvars, chg);
  } else {
    const auto b = al_head(blks);
    if (al_is_pair(b) &&
      al_equal(xav_air_id(al_head(b)), "block") &&
      (xav_list_len(b) >= int64_t{4}) &&
      al_is_pair(al_nth(int64_t{2}, b))) {
      const auto bn = xav_air_id(al_nth(int64_t{1}, b));
      const auto edges = al_if((al_is_str(bn) && (!(al_has(bad, bn)))), [&]() { return al_map_get_or(jmap, bn, nullptr); }, [&]() { return nullptr; });
      if (al_is_pair(edges)) {
        const auto [fv1, c1] = xav_a64_gc_bparam_fix_ps(al_nth(int64_t{2}, b), int64_t{0}, edges, fvars, chg);
        return xav_a64_gc_bparam_fix_sweep(al_tail(blks), jmap, bad, fv1, al_truthy(c1));
      } else {
        return xav_a64_gc_bparam_fix_sweep(al_tail(blks), jmap, bad, fvars, chg);
      }
    } else {
      return xav_a64_gc_bparam_fix_sweep(al_tail(blks), jmap, bad, fvars, chg);
    }
  }
}

/// True when any non-entry block in `blks` declares at least one block parameter.
// local
[[nodiscard]] bool xav_a64_gc_any_nonentry_bparams_p(auto blks, bool seen_entry) {
  if (!al_is_pair(blks)) {
    return false;
  } else if (al_is_pair(al_head(blks)) &&
    al_equal(xav_air_id(al_head(al_head(blks))), "block") &&
    (xav_list_len(al_head(blks)) >= int64_t{4})) {
    if (seen_entry && al_is_pair(al_nth(int64_t{2}, al_head(blks)))) {
      return true;
    } else {
      return xav_a64_gc_any_nonentry_bparams_p(al_tail(blks), true);
    }
  } else {
    return xav_a64_gc_any_nonentry_bparams_p(al_tail(blks), seen_entry);
  }
}

/// One greatest-fixpoint pruning pass over `afns`, narrowing each function's 8-bit `x0..x7` fixnum return mask.
// local
[[nodiscard]] std::tuple<XaiStrIntMap, bool> xav_a64_gc_gfp_fixret_pass(auto afns, XaiStrIntMap cand, XaiStrIntMap acc, bool chg) {
  if (!al_is_pair(afns)) {
    return std::make_tuple(acc, chg);
  } else {
    const auto f = al_head(afns);
    if (al_is_pair(f) && (xav_list_len(f) >= int64_t{5})) {
      const auto fnm = xav_air_id(al_nth(int64_t{1}, f));
      const auto old = al_if(al_is_str(fnm), [&]() { return al_map_get_or(cand, fnm, int64_t{0}); }, [&]() { return int64_t{0}; });
      if (old > int64_t{0}) {
        const auto blks = al_tail(al_tail(al_tail(al_tail(f))));
        const auto fvars = xav_a64_gc_fn_fix_vars_blks(
          blks,
          cand,
          xav_a64_gc_fn_fix_vars_params(al_nth(int64_t{2}, f), AlMap{})
        );
        const auto nm = (old & xav_a64_gc_fn_rets_fix_mask(blks, fvars, cand, old));
        return xav_a64_gc_gfp_fixret_pass(
          al_tail(afns),
          cand,
          al_if((nm > int64_t{0}), [&]() { return al_put(acc, fnm, nm); }, [&]() { return acc; }),
          (chg || (!(nm == old)))
        );
      } else {
        return xav_a64_gc_gfp_fixret_pass(al_tail(afns), cand, acc, chg);
      }
    } else {
      return xav_a64_gc_gfp_fixret_pass(al_tail(afns), cand, acc, chg);
    }
  }
}

/// Iterate greatest-fixpoint pruning to convergence (closing mutual tailcall cycles across single & multi-value returns).
// local
[[nodiscard]] XaiStrIntMap xav_a64_gc_gfp_fixret_loop(auto afns, XaiStrIntMap cand, int64_t rem) {
  if ((rem <= int64_t{0}) || (al_len(cand) == int64_t{0})) {
    if (rem <= int64_t{0}) {
      return AlMap{};
    } else {
      return cand;
    }
  } else {
    const auto [nxt, chg] = xav_a64_gc_gfp_fixret_pass(afns, cand, AlMap{}, false);
    if (!al_truthy(chg)) {
      return nxt;
    } else {
      return xav_a64_gc_gfp_fixret_loop(afns, nxt, al_fx_sub(rem, int64_t{1}));
    }
  }
}

/// Merge verified `(facts fix)` direct call targets (bit 0 = `x0`) into 8-bit fixnum return mask map `acc`.
// local
[[nodiscard]] XaiStrIntMap xav_a64_gc_merge_fixcalls(std::vector<AlVal> ks, XaiStrIntMap acc) {
  if (al_list_empty(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    return xav_a64_gc_merge_fixcalls(
      al_tail(ks),
      al_put(acc, k, (al_map_get_or(acc, k, int64_t{0}) | int64_t{1}))
    );
  }
}

/// Collect verified `(facts fix)` direct call targets across `afns`.
// local
[[nodiscard]] XaiStrSet xav_a64_gc_scan_fixcalls_fns(auto afns, XaiStrSet acc) {
  if (!al_is_pair(afns)) {
    return acc;
  } else {
    const auto f = al_head(afns);
    return xav_a64_gc_scan_fixcalls_fns(
      al_tail(afns),
      al_if((al_is_pair(f) && (xav_list_len(f) >= int64_t{5})), [&]() { return xav_a64_gc_scan_fixcalls_blks(al_tail(al_tail(al_tail(al_tail(f)))), acc); }, [&]() { return acc; })
    );
  }
}

/// Map verified AIR-L 8-bit fixnum-return masks in `air-fix` onto MIR labels of `fents`.
// local
[[nodiscard]] XaiStrIntMap xav_a64_gc_map_fixret_mir(std::vector<AlVal> fents, XaiStrIntMap air_fix, XaiStrIntMap acc) {
  if (al_list_empty(fents)) {
    return acc;
  } else {
    const auto fe = al_head(fents);
    const auto mnm = al_if((al_is_pair(fe) && al_is_str(al_nth(int64_t{0}, fe))), [&]() { return al_nth(int64_t{0}, fe); }, [&]() { return nullptr; });
    const auto ev = al_if((al_is_pair(fe) && (xav_list_len(fe) >= int64_t{7})), [&]() { return al_nth(int64_t{6}, fe); }, [&]() { return nullptr; });
    const auto anm = al_if((al_is_pair(ev) && al_eq(al_head(ev), al_sym("ev"))), [&]() { return xav_t2_find_air_fn_tag(ev); }, [&]() { return nullptr; });
    const auto m = [&]() -> AlVal {
      if (al_is_str(anm) && al_has(air_fix, anm)) {
        return al_get(air_fix, anm);
      } else if (al_is_str(mnm) && al_has(air_fix, mnm)) {
        return al_get(air_fix, mnm);
      } else {
        return int64_t{0};
      }
    }();
    return xav_a64_gc_map_fixret_mir(
      al_tail(fents),
      air_fix,
      al_if(((m > int64_t{0}) && al_is_str(mnm)), [&]() { return al_put(acc, mnm, m); }, [&]() { return acc; })
    );
  }
}

/// Compute pure GFP `air-fn-name -> 8-bit x0..x7 fixnum return mask` over all return paths of verified AIR-L `lmod`.
[[nodiscard]] XaiStrIntMap xav_a64_gc_air_gfp_fixret(auto lmod) {
  if (!al_is_pair(lmod)) {
    return AlMap{};
  } else {
    const auto afns = xav_t2_lmod_funcs(lmod);
    const auto c0 = xav_a64_gc_air_fn_masks(afns, AlMap{});
    return xav_a64_gc_gfp_fixret_loop(
      afns,
      c0,
      al_fx_add(al_fx_mul(al_len(c0), int64_t{8}), int64_t{4})
    );
  }
}

/// Build map `mir-name -> 8-bit x0..x7 fixnum return mask` over `mir-fns` from verified AIR-L module `lmod`.
// local
[[nodiscard]] XaiStrIntMap xav_a64_gc_local_fixret(std::vector<AlVal> mir_fns, auto lmod) {
  if (!al_is_pair(lmod)) {
    return AlMap{};
  } else {
    const auto afns = xav_t2_lmod_funcs(lmod);
    const auto gfp = xav_a64_gc_air_gfp_fixret(lmod);
    const auto af = xav_a64_gc_merge_fixcalls(al_map_keys(xav_a64_gc_scan_fixcalls_fns(afns, AlMap{})), gfp);
    if (al_len(af) == int64_t{0}) {
      return AlMap{};
    } else {
      return xav_a64_gc_map_fixret_mir(mir_fns, af, AlMap{});
    }
  }
}

/// Compute `(values gpr-pfix extra-pfix)` for `fent` from verified AIR-L module `lmod` (`0, 0` without AIR-L).
// local
[[nodiscard]] std::tuple<int64_t, int64_t> xav_a64_gc_entry_pfix(std::vector<AlVal> fent, auto lmod) {
  if (!al_is_pair(lmod)) {
    return std::make_tuple(int64_t{0}, int64_t{0});
  } else {
    const auto ev = al_if((xav_list_len(fent) >= int64_t{7}), [&]() { return al_nth(int64_t{6}, fent); }, [&]() { return nullptr; });
    const auto anm = al_if((al_is_pair(ev) && al_eq(al_head(ev), al_sym("ev"))), [&]() { return xav_t2_find_air_fn_tag(ev); }, [&]() { return nullptr; });
    const auto afn = [&]() -> AlVal {
      if (al_is_str(anm)) {
        return xav_t2_find_air_fn(lmod, anm);
      } else if (al_is_str(al_nth(int64_t{0}, fent))) {
        return xav_t2_find_air_fn(lmod, al_nth(int64_t{0}, fent));
      } else {
        return nullptr;
      }
    }();
    if (al_is_pair(afn) && (xav_list_len(afn) >= int64_t{3})) {
      return xav_a64_gc_air_pfix_loop(al_nth(int64_t{2}, afn), int64_t{0}, int64_t{0}, int64_t{0});
    } else {
      return std::make_tuple(int64_t{0}, int64_t{0});
    }
  }
}

/// Initial entry state: x0..x7 (params), x9 (env, nfx), x19..x22 (caller GC roots) are tagged; all other GPRs raw.
/// `cinv` encodes tag-test provenance: `-2` none, `-1` NZCV flags (`tst-bm`/`cmp-i 0`), `0..30` GPR holding `(rn & 7)`.
/// `epfix` carries verified AIR-L `(fix)` parameter facts for `x0..x7`; `expfix` is stored in `orrm` key `128`.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_gc_entry_st(int64_t epfix, int64_t expfix) {
  return xav_a64_gc_mk(
    int64_t{0},
    false,
    int64_t{0},
    int64_t{-1},
    int64_t{2139618560},
    xav_bit(int64_t{9}),
    xav_bit(int64_t{27}),
    int64_t{0},
    AlMap{},
    AlMap{},
    int64_t{0},
    AlMap{},
    int64_t{0},
    int64_t{-2},
    epfix,
    al_if((expfix == int64_t{0}), [&]() { return AlMap{}; }, [&]() { return al_put(AlMap{}, int64_t{128}, expfix); })
  );
}

/// True when GPR `r` (0..31) is proven fixnum (`(w & 7) == 0`) in `pfix` (`xzr` 31 is 0 = fixnum).
// local
[[nodiscard]] bool xav_a64_gc_reg_pfix_p(int64_t r, int64_t pfix) {
  return ((r == int64_t{31}) ||
    ((r >= int64_t{0}) && (r < int64_t{31}) && (!((pfix & xav_bit(r)) == int64_t{0}))));
}

/// True when GPR `r` (0..31) is tagged (GC-safe) in `r-raw` (`xzr` 31 is 0 = fixnum).
// local
[[nodiscard]] bool xav_a64_gc_reg_tag_p(int64_t r, int64_t rr) {
  return ((r == int64_t{31}) ||
    ((r >= int64_t{0}) && (r < int64_t{31}) && ((rr & xav_bit(r)) == int64_t{0})));
}

/// True when GPR `r` (0..31) is marked non-fixnum (`nil`/pointer) in `nfx`.
// local
[[nodiscard]] bool xav_a64_gc_reg_nfx_p(int64_t r, int64_t nfx) {
  return ((r >= int64_t{0}) && (r < int64_t{31}) && (!((nfx & xav_bit(r)) == int64_t{0})));
}

/// Set or clear bit `r` (0..30) in bitmask `m`.
// local
[[nodiscard]] int64_t xav_a64_gc_bset(int64_t m, int64_t r, bool on) {
  if ((r < int64_t{0}) || (r >= int64_t{31})) {
    return m;
  } else if (on) {
    return (m | xav_bit(r));
  } else {
    return (m & (xav_bit(r) ^ int64_t{-1}));
  }
}

/// True when 64-bit constant `v` is GC-safe (fixnum `(v & 7) == 0`, `t` 3, or `nil` 7).
// local
[[nodiscard]] bool xav_a64_gc_const_tag_p(int64_t v) {
  const auto tg = (v & int64_t{7});
  return ((tg == int64_t{0}) || (v == int64_t{3}) || (v == int64_t{7}));
}

/// True when `(and-bm rd rn immr imms)` clears low 3 bits (`1 <= immr <= 61` and `imms < immr`, e.g. `-8` = 61/60).
// local
[[nodiscard]] bool xav_a64_gc_andbm_fix_p(int64_t immr, int64_t imms) {
  return ((immr >= int64_t{1}) && (immr <= int64_t{61}) && (imms >= int64_t{0}) && (imms < immr));
}

/// True when `(ubfm rd rn immr imms)` is a `ubfiz`/`lsl` left-inserting by `64 - immr >= 3` bits (`1 <= immr <= 61`, `0 <= imms < immr`).
// local
[[nodiscard]] bool xav_a64_gc_ubfm_fix_p(int64_t immr, int64_t imms) {
  return ((immr >= int64_t{1}) && (immr <= int64_t{61}) && (imms >= int64_t{0}) && (imms < immr));
}

/// True when `ins` is any AArch64 store instruction recognized by `xav-a64-store-span`.
// local
[[nodiscard]] bool xav_a64_gc_store_p(std::vector<AlVal> ins) {
  const auto [is_st, _b, _lo, _hi] = xav_a64_store_span(ins);
  return al_truthy(is_st);
}

/// True when `tgt` is a local user function proven non-allocating or a strict-noalloc/trap runtime label.
// local
[[nodiscard]] bool xav_a64_gc_nogc_call_p(auto tgt, XaiStrSet strict_noalloc, XaiStrSet local_nogc) {
  return (al_is_str(tgt) &&
    (al_truthy(xav_a64_trap_lbl_p(tgt)) ||
      al_has(strict_noalloc, tgt) ||
      al_has(local_nogc, tgt)));
}

/// Scan instructions `i..n-1` of one AArch64 function for GC-capable call targets: returns `(values gc-p callees)`.
// local
[[nodiscard]] std::tuple<bool, std::vector<AlVal>> xav_a64_gc_scan_nogc(std::vector<AlVal> imap, int64_t i, int64_t n, XaiStrSet known, XaiStrSet sn, bool gc, std::vector<AlVal> cs) {
  if (gc || (i >= n)) {
    return std::make_tuple(gc, cs);
  } else {
    const auto ins = al_at(imap, i);
    const auto op = al_head(ins);
    if (al_eq(op, al_sym("blr"))) {
      return std::make_tuple(true, cs);
    } else if (al_eq(op, al_sym("bl"))) {
      const auto tgt = xav_i1(ins);
      if (!al_is_str(tgt)) {
        return std::make_tuple(true, cs);
      } else if (al_truthy(xav_a64_trap_lbl_p(tgt)) || al_has(sn, tgt)) {
        return xav_a64_gc_scan_nogc(imap, al_fx_add(i, int64_t{1}), n, known, sn, gc, cs);
      } else if (al_has(known, tgt)) {
        return xav_a64_gc_scan_nogc(imap, al_fx_add(i, int64_t{1}), n, known, sn, gc, al_cons(tgt, cs));
      } else {
        return std::make_tuple(true, cs);
      }
    } else if (al_eq(op, al_sym("b")) && al_is_str(xav_i1(ins)) && al_has(known, xav_i1(ins))) {
      return xav_a64_gc_scan_nogc(
        imap,
        al_fx_add(i, int64_t{1}),
        n,
        known,
        sn,
        gc,
        al_cons(xav_i1(ins), cs)
      );
    } else {
      return xav_a64_gc_scan_nogc(imap, al_fx_add(i, int64_t{1}), n, known, sn, gc, cs);
    }
  }
}

/// Collect known function name set from AArch64 `mir-fns`.
// local
[[nodiscard]] XaiStrSet xav_a64_gc_known_set(std::vector<AlVal> fents, XaiStrSet acc) {
  if (al_list_empty(fents)) {
    return acc;
  } else {
    const auto fe = al_head(fents);
    return xav_a64_gc_known_set(
      al_tail(fents),
      al_if((al_is_pair(fe) && al_is_str(al_nth(int64_t{0}, fe))), [&]() { return al_put(acc, al_nth(int64_t{0}, fe), true); }, [&]() { return acc; })
    );
  }
}

/// Record reverse call edge `callee -> caller` for each callee in `cs`.
// local
[[nodiscard]] AlMap xav_a64_gc_rev_add(std::vector<AlVal> cs, std::string caller, AlMap rev) {
  if (al_list_empty(cs)) {
    return rev;
  } else {
    return xav_a64_gc_rev_add(
      al_tail(cs),
      caller,
      al_put(rev, al_head(cs), al_cons(caller, al_map_get_or(rev, al_head(cs), nullptr)))
    );
  }
}

/// Seed GC-capable function worklist and reverse call graph over `mir-fns`.
// local
[[nodiscard]] std::tuple<std::vector<AlVal>, AlMap> xav_a64_gc_seed_nogc(std::vector<AlVal> fents, AlMap cfgm, XaiStrSet known, XaiStrSet sn, std::vector<AlVal> wl, AlMap rev) {
  if (al_list_empty(fents)) {
    return std::make_tuple(wl, rev);
  } else {
    const auto fe = al_head(fents);
    const auto nm = al_if((al_is_pair(fe) && al_is_str(al_nth(int64_t{0}, fe))), [&]() { return al_nth(int64_t{0}, fe); }, [&]() { return ""; });
    if (al_equal(nm, "")) {
      return xav_a64_gc_seed_nogc(al_tail(fents), cfgm, known, sn, wl, rev);
    } else {
      const auto c = al_map_get_or(cfgm, nm, nullptr);
      const auto imap = al_if(al_is_pair(c), [&]() { return al_nth(int64_t{0}, c); }, [&]() { return al_vec_from_list(al_nth(int64_t{4}, fe)); });
      const auto [gc, cs] = xav_a64_gc_scan_nogc(imap, int64_t{0}, al_len(imap), known, sn, false, {});
      return xav_a64_gc_seed_nogc(
        al_tail(fents),
        cfgm,
        known,
        sn,
        al_if(al_truthy(gc), [&]() { return al_cons(nm, wl); }, [&]() { return wl; }),
        xav_a64_gc_rev_add(cs, nm, rev)
      );
    }
  }
}

/// Backward BFS closing GC-capable functions over `rev`.
// local
[[nodiscard]] XaiStrSet xav_a64_gc_close(std::vector<AlVal> wl, AlMap rev, XaiStrSet gcs) {
  if (al_list_empty(wl)) {
    return gcs;
  } else if (al_has(gcs, al_head(wl))) {
    return xav_a64_gc_close(al_tail(wl), rev, gcs);
  } else {
    return xav_a64_gc_close(
      al_append(al_map_get_or(rev, al_head(wl), nullptr), al_tail(wl)),
      rev,
      al_put(gcs, al_head(wl), true)
    );
  }
}

/// Compute complement of `gcs` over `known` (all proven local `nogc` sibling functions).
// local
[[nodiscard]] XaiStrSet xav_a64_gc_comp(std::vector<AlVal> ks, XaiStrSet gcs, XaiStrSet acc) {
  if (al_list_empty(ks)) {
    return acc;
  } else {
    return xav_a64_gc_comp(
      al_tail(ks),
      gcs,
      al_if(al_has(gcs, al_head(ks)), [&]() { return acc; }, [&]() { return al_put(acc, al_head(ks), true); })
    );
  }
}

/// Inter-procedural local `nogc` function set over `mir-fns`.
// local
[[nodiscard]] XaiStrSet xav_a64_gc_local_nogc(std::vector<AlVal> fents, AlMap cfgm, XaiStrSet sn) {
  const auto known = xav_a64_gc_known_set(fents, AlMap{});
  const auto [wl, rev] = xav_a64_gc_seed_nogc(fents, cfgm, known, sn, {}, {});
  return xav_a64_gc_comp(al_map_keys(known), xav_a64_gc_close(wl, rev, AlMap{}), AlMap{});
}

/// Initialize uninitialized counted GC slots `[-8*(hn+1), -16]` to `0` (`uninit`) where not yet present in `sl`.
// local
[[nodiscard]] XaiIntIntMap xav_a64_gc_init_slots(int64_t w, int64_t lo, XaiIntIntMap sl) {
  if (w < lo) {
    return sl;
  } else {
    return xav_a64_gc_init_slots(
      al_fx_sub(w, int64_t{8}),
      lo,
      al_if(al_has(sl, w), [&]() { return sl; }, [&]() { return al_put(sl, w, int64_t{0}); })
    );
  }
}

/// Set 8-byte slots covering `[lo, hi)` to kind `k` in `sl`.
// local
[[nodiscard]] XaiIntIntMap xav_a64_gc_set_span(int64_t w, int64_t hi, int64_t k, XaiIntIntMap sl) {
  if (w >= hi) {
    return sl;
  } else {
    return xav_a64_gc_set_span(al_fx_add(w, int64_t{8}), hi, k, al_put(sl, w, k));
  }
}

/// Check whether every counted GC slot in `[-8*(hn+1), -16]` holds `1` (`tagged`), `3` (`pfix`), or `4` (`fixvec`), returning bad offset or `0`.
// local
[[nodiscard]] int64_t xav_a64_gc_bad_slot(int64_t w, int64_t lo, XaiIntIntMap sl) {
  if (w < lo) {
    return int64_t{0};
  } else if (al_truthy([&]() -> AlVal {
    const auto k = al_map_get_or(sl, w, int64_t{0});
    return ((!(k == int64_t{1})) && (!(k == int64_t{3})) && (!(k == int64_t{4})));
  }())) {
    return w;
  } else {
    return xav_a64_gc_bad_slot(al_fx_sub(w, int64_t{8}), lo, sl);
  }
}

/// Check R4 callee-saved root save rule for `x19..x22`: returns bad reg `19..22` or `-1`.
// local
[[nodiscard]] int64_t xav_a64_gc_bad_csroot(int64_t r, int64_t cd, XaiIntIntMap csl, int64_t lo) {
  if (r > int64_t{22}) {
    return int64_t{-1};
  } else if ((cd & xav_bit(al_fx_sub(r, int64_t{19}))) == int64_t{0}) {
    return xav_a64_gc_bad_csroot(al_fx_add(r, int64_t{1}), cd, csl, lo);
  } else {
    const auto w = al_map_get_or(csl, r, int64_t{0});
    if ((w <= int64_t{-16}) && (w >= lo) && ((w & int64_t{7}) == int64_t{0})) {
      return xav_a64_gc_bad_csroot(al_fx_add(r, int64_t{1}), cd, csl, lo);
    } else {
      return r;
    }
  }
}

/// Check R1 callee-saved GC root regs `x19..x22` are tagged (not raw): returns bad reg `19..22` or `-1`.
// local
[[nodiscard]] int64_t xav_a64_gc_bad_rootreg(int64_t r, int64_t rr) {
  if (r > int64_t{22}) {
    return int64_t{-1};
  } else if (!((rr & xav_bit(r)) == int64_t{0})) {
    return r;
  } else {
    return xav_a64_gc_bad_rootreg(al_fx_add(r, int64_t{1}), rr);
  }
}

/// Merge two `slot-st` entries (`0`=uninit, `1`=tagged, `2`=raw, `3`=pfix, `4`=fixvec): raw > uninit > tagged > pfix/fixvec.
// local
[[nodiscard]] int64_t xav_a64_gc_slot_join(int64_t a, int64_t b) {
  if ((a == int64_t{2}) || (b == int64_t{2})) {
    return int64_t{2};
  } else if ((a == int64_t{0}) || (b == int64_t{0})) {
    return int64_t{0};
  } else if ((a == int64_t{3}) && (b == int64_t{3})) {
    return int64_t{3};
  } else if ((a == int64_t{4}) && (b == int64_t{4})) {
    return int64_t{4};
  } else {
    return int64_t{1};
  }
}

/// Merge two `slot-st` maps across all keys in `ks`.
// local
[[nodiscard]] XaiIntIntMap xav_a64_gc_smap_join(std::vector<AlVal> ks, XaiIntIntMap a, XaiIntIntMap b, XaiIntIntMap acc) {
  if (al_list_empty(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    return xav_a64_gc_smap_join(
      al_tail(ks),
      a,
      b,
      al_put(acc, k, xav_a64_gc_slot_join(
        al_narrow<int64_t>(al_map_get_or(a, k, int64_t{0})),
        al_narrow<int64_t>(al_map_get_or(b, k, int64_t{0}))
      ))
    );
  }
}

/// Intersect two exact-constant or `cs-slot` maps (keep only keys equal on both paths).
// local
[[nodiscard]] XaiIntIntMap xav_a64_gc_imap_inter(std::vector<AlVal> ks, XaiIntIntMap a, XaiIntIntMap b, XaiIntIntMap acc) {
  if (al_list_empty(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    return xav_a64_gc_imap_inter(
      al_tail(ks),
      a,
      b,
      al_if((al_has(b, k) && (al_get(a, k) == al_get(b, k))), [&]() { return al_put(acc, k, al_get(a, k)); }, [&]() { return acc; })
    );
  }
}

/// Merge two AArch64 GC-root states at a CFG join.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_gc_merge(std::vector<AlVal> a, std::vector<AlVal> b) {
  const auto ha = al_at_c<3>(a);
  const auto hb = al_at_c<3>(b);
  const auto hn = [&]() -> AlVal {
    if (ha == hb) {
      return ha;
    } else if ((ha >= int64_t{0}) && (hb >= int64_t{0})) {
      if (ha < hb) {
        return ha;
      } else {
        return hb;
      }
    } else {
      return int64_t{-1};
    }
  }();
  const auto sa = al_at_c<8>(a);
  const auto sb = al_at_c<8>(b);
  const auto s0 = xav_a64_gc_smap_join(al_map_keys(sa), sa, sb, AlMap{});
  const auto sl = xav_a64_gc_smap_join(al_map_keys(sb), sa, sb, s0);
  return xav_a64_gc_mk(
    al_at_c<0>(a),
    (al_truthy(al_at_c<1>(a)) && al_truthy(al_at_c<1>(b))),
    al_at_c<2>(a),
    hn,
    (al_at_c<4>(a) | al_at_c<4>(b)),
    (al_at_c<5>(a) | al_at_c<5>(b)),
    (al_at_c<6>(a) & al_at_c<6>(b)),
    (al_at_c<7>(a) & al_at_c<7>(b)),
    sl,
    xav_a64_gc_imap_inter(al_map_keys(al_at_c<9>(a)), al_at_c<9>(a), al_at_c<9>(b), AlMap{}),
    (al_at_c<10>(a) | al_at_c<10>(b)),
    xav_a64_gc_imap_inter(
      al_map_keys(al_at_c<11>(a)),
      al_at_c<11>(a),
      al_at_c<11>(b),
      AlMap{}
    ),
    al_if(((al_at_c<12>(a) == al_at_c<12>(b)) && (al_at_c<13>(a) == al_at_c<13>(b))), [&]() { return al_at_c<12>(a); }, [&]() { return int64_t{0}; }),
    al_if(((al_at_c<12>(a) == al_at_c<12>(b)) && (al_at_c<13>(a) == al_at_c<13>(b))), [&]() { return al_at_c<13>(a); }, [&]() { return int64_t{-2}; }),
    (al_at_c<14>(a) & al_at_c<14>(b)),
    xav_a64_gc_om_inter(
      al_map_keys(al_at_c<15>(a)),
      al_at_c<15>(a),
      al_at_c<15>(b),
      AlMap{}
    )
  );
}

/// Equality test for two `xai-int-int-map` maps on `ks`.
// local
[[nodiscard]] bool xav_a64_gc_imap_eq_p(std::vector<AlVal> ks, XaiIntIntMap a, XaiIntIntMap b) {
  if (al_list_empty(ks)) {
    return true;
  } else if (al_has(b, al_head(ks)) && (al_get(a, al_head(ks)) == al_get(b, al_head(ks)))) {
    return xav_a64_gc_imap_eq_p(al_tail(ks), a, b);
  } else {
    return false;
  }
}

/// Exact equality of two AArch64 GC-root abstract states.
// local
[[nodiscard]] bool xav_a64_gc_st_eq_p(std::vector<AlVal> a, std::vector<AlVal> b) {
  return ((al_at_c<0>(a) == al_at_c<0>(b)) &&
    al_eq(al_at_c<1>(a), al_at_c<1>(b)) &&
    (al_at_c<2>(a) == al_at_c<2>(b)) &&
    (al_at_c<3>(a) == al_at_c<3>(b)) &&
    (al_at_c<4>(a) == al_at_c<4>(b)) &&
    (al_at_c<5>(a) == al_at_c<5>(b)) &&
    (al_at_c<6>(a) == al_at_c<6>(b)) &&
    (al_at_c<7>(a) == al_at_c<7>(b)) &&
    (al_at_c<10>(a) == al_at_c<10>(b)) &&
    (al_at_c<12>(a) == al_at_c<12>(b)) &&
    (al_at_c<13>(a) == al_at_c<13>(b)) &&
    (al_at_c<14>(a) == al_at_c<14>(b)) &&
    (al_len(al_at_c<8>(a)) == al_len(al_at_c<8>(b))) &&
    xav_a64_gc_imap_eq_p(al_map_keys(al_at_c<8>(a)), al_at_c<8>(a), al_at_c<8>(b)) &&
    (al_len(al_at_c<9>(a)) == al_len(al_at_c<9>(b))) &&
    xav_a64_gc_imap_eq_p(al_map_keys(al_at_c<9>(a)), al_at_c<9>(a), al_at_c<9>(b)) &&
    (al_len(al_at_c<11>(a)) == al_len(al_at_c<11>(b))) &&
    xav_a64_gc_imap_eq_p(al_map_keys(al_at_c<11>(a)), al_at_c<11>(a), al_at_c<11>(b)) &&
    (al_len(al_at_c<15>(a)) == al_len(al_at_c<15>(b))) &&
    xav_a64_gc_imap_eq_p(al_map_keys(al_at_c<15>(a)), al_at_c<15>(a), al_at_c<15>(b)));
}

/// Resolve stack base GPR `base` to `(values is-fp-rel x29-rel-off)` when `framed`, tracking `x29`, `sp`, and
/// far-offset scratch `x17`/`x16` materialized by `sub-i`/`add-i` from `x29` (recorded in `orrm` key `base + 64`).
// local
[[nodiscard]] std::tuple<bool, int64_t> xav_a64_gc_fp_base(int64_t base, std::vector<AlVal> st) {
  if (!al_truthy(al_at_c<1>(st))) {
    return std::make_tuple(false, int64_t{0});
  } else if (base == int64_t{29}) {
    return std::make_tuple(true, int64_t{0});
  } else if (base == int64_t{31}) {
    return std::make_tuple(true, al_fx_sub(al_at_c<0>(st), al_at_c<2>(st)));
  } else if ((base >= int64_t{0}) &&
    (base < int64_t{31}) &&
    al_has(al_at_c<15>(st), al_fx_add(base, int64_t{64}))) {
    return std::make_tuple(true, al_narrow<int64_t>(al_get(al_at_c<15>(st), al_fx_add(base, int64_t{64}))));
  } else {
    return std::make_tuple(false, int64_t{0});
  }
}

/// Update `cs-slot` if an unmodified callee-saved root `rs` (`19..22`) is stored at `x29`-relative offset `w`.
// local
[[nodiscard]] XaiIntIntMap xav_a64_gc_rec_csroot(int64_t rs, int64_t w, int64_t cd, XaiIntIntMap csl) {
  if ((rs >= int64_t{19}) &&
    (rs <= int64_t{22}) &&
    ((cd & xav_bit(al_fx_sub(rs, int64_t{19}))) == int64_t{0}) &&
    (!(al_has(csl, rs)))) {
    return al_put(csl, rs, w);
  } else {
    return csl;
  }
}

/// Invalidate any `cs-slot` entry whose saved offset overlaps `[lo, hi)`.
// local
[[nodiscard]] XaiIntIntMap xav_a64_gc_inval_cs(std::vector<AlVal> ks, XaiIntIntMap csl, int64_t lo, int64_t hi) {
  if (al_list_empty(ks)) {
    return csl;
  } else {
    const auto r = al_head(ks);
    const auto w = al_get(csl, r);
    return xav_a64_gc_inval_cs(
      al_tail(ks),
      al_if(((w < hi) && (al_fx_add(w, int64_t{8}) > lo)), [&]() { return al_del(csl, r); }, [&]() { return csl; }),
      lo,
      hi
    );
  }
}

/// Compute post-call `xav-a64-gc-mk` state after checking R1/R4 at a `bl`/`blr` instruction `ins`.
// local
[[nodiscard]] std::tuple<bool, std::vector<AlVal>, std::string> xav_a64_gc_step_call(std::vector<AlVal> ins, std::vector<AlVal> st, int64_t meta_ngc, XaiStrSet sn, XaiStrSet ln, XaiStrIntMap lf, std::string fn_name, int64_t idx) {
  const auto op = al_head(ins);
  const auto tgt = al_if(al_eq(op, al_sym("bl")), [&]() { return xav_i1(ins); }, [&]() { return nullptr; });
  const auto is_gc = (!(al_eq(op, al_sym("bl")) && xav_a64_gc_nogc_call_p(tgt, sn, ln)));
  const auto fr = al_at_c<1>(st);
  const auto hn = al_at_c<3>(st);
  const auto rr = al_at_c<4>(st);
  const auto sl = al_at_c<8>(st);
  const auto cd = al_at_c<10>(st);
  const auto csl = al_at_c<11>(st);
  const auto need_hdr = ((meta_ngc > int64_t{0}) || (hn >= int64_t{0}));
  const auto gc_lo = al_if((hn > int64_t{0}), [&]() { return al_fx_mul(int64_t{-8}, al_fx_add(hn, int64_t{1})); }, [&]() { return int64_t{0}; });
  const auto sp_rel = al_fx_sub(al_at_c<0>(st), al_at_c<2>(st));
  const auto bad_sl = al_if((al_truthy(is_gc) && (hn > int64_t{0})), [&]() { return xav_a64_gc_bad_slot(int64_t{-16}, gc_lo, sl); }, [&]() { return int64_t{0}; });
  const auto bad_rr = al_if(al_truthy(is_gc), [&]() { return xav_a64_gc_bad_rootreg(int64_t{19}, rr); }, [&]() { return int64_t{-1}; });
  const auto bad_cs = al_if(al_truthy(is_gc), [&]() { return xav_a64_gc_bad_csroot(int64_t{19}, cd, csl, gc_lo); }, [&]() { return int64_t{-1}; });
  const auto tname = al_if(al_is_str(tgt), [&]() { return tgt; }, [&]() { return "<indirect>"; });
  if (al_truthy(is_gc) && al_truthy(need_hdr) && ((!al_truthy(fr)) || (hn < int64_t{0}))) {
    return std::make_tuple(false, st, al_cat(fn_name, "@", al_str(idx), ": R4 violation: GC-capable call ", tname, " without counted frame header [x29-8]"));
  } else if (al_truthy(is_gc) && (meta_ngc > int64_t{0}) && (hn < meta_ngc)) {
    return std::make_tuple(false, st, al_cat(fn_name, "@", al_str(idx), ": R4 violation: GC frame header count N=", al_str(hn), " < required ", al_str(meta_ngc)));
  } else if (al_truthy(is_gc) && (hn > int64_t{0}) && (sp_rel > gc_lo)) {
    return std::make_tuple(false, st, al_cat(fn_name, "@", al_str(idx), ": R4 violation: GC slot count N=", al_str(hn), " exceeds allocated stack sp-fp=", al_str(sp_rel)));
  } else if (!(bad_sl == int64_t{0})) {
    return std::make_tuple(false, st, al_cat(fn_name, "@", al_str(idx), ": R1 violation: raw/uninit value live in GC-root slot [x29", al_str(bad_sl), "] at call ", tname));
  } else if (bad_rr >= int64_t{0}) {
    return std::make_tuple(false, st, al_cat(fn_name, "@", al_str(idx), ": R1 violation: raw unboxed value in callee-saved GC root reg x", al_str(bad_rr), " at call ", tname));
  } else if (bad_cs >= int64_t{0}) {
    return std::make_tuple(false, st, al_cat(fn_name, "@", al_str(idx), ": R4 violation: modified callee-saved GC root reg x", al_str(bad_cs), " not saved in counted GC slot at call ", tname));
  } else {
    const auto is_alloc = (al_is_str(tgt) && (al_equal(tgt, "rt_alloc") || al_equal(tgt, "rt_alloc_slow")));
    const auto is_f64 = al_and(al_is_str(tgt), [&]() -> AlVal { return xav_str_ends_with_p(tgt, "$f64"); });
    const auto is_unbox = al_and(al_is_str(tgt), [&]() -> AlVal { return xav_rt_i64_unbox_p(tgt); });
    const auto is_mv = ((!al_truthy(is_f64)) &&
      (al_eq(op, al_sym("blr")) ||
        (!al_is_str(tgt)) ||
        (!(al_truthy(xav_str_starts_with_p(tgt, "rt_")))) ||
        al_equal(tgt, "rt_call_clo") ||
        al_equal(tgt, "rt_call_clo_vec") ||
        al_equal(tgt, "rt_b_funcall") ||
        al_equal(tgt, "rt_b_apply")));
    const auto rr0 = al_if(al_truthy(is_mv), [&]() { return ((rr & (int64_t{254} ^ int64_t{-1})) | int64_t{261888}); }, [&]() { return (rr | int64_t{262142}); });
    const auto rr1 = xav_a64_gc_bset(
      rr0,
      int64_t{0},
      (al_truthy(is_alloc) || al_truthy(is_f64) || al_truthy(is_unbox))
    );
    const auto nfx1 = (al_at_c<5>(st) & (int64_t{262143} ^ int64_t{-1}));
    const auto pfix0 = (al_at_c<14>(st) & (int64_t{262143} ^ int64_t{-1}));
    const auto fxv_ret = (al_equal(tgt, "rt_b_vec_ref") &&
      (al_map_get_or(al_at_c<15>(st), int64_t{600}, int64_t{0}) == int64_t{1}));
    const auto fmask = al_if(al_is_str(tgt), [&]() { return (((al_truthy(fxv_ret) || al_truthy(xav_a64_gc_rt_fix_ret_p(tgt))) ? int64_t{1} : int64_t{0}) | (al_map_get_or(lf, tgt, int64_t{0}) & int64_t{255})); }, [&]() { return int64_t{0}; });
    const auto pfix1 = (pfix0 | fmask);
    const auto am1 = [&]() -> AlVal {
      if (al_truthy(is_gc)) {
        if (al_truthy(is_alloc)) {
          return (xav_bit(int64_t{27}) | int64_t{1});
        } else {
          return xav_bit(int64_t{27});
        }
      } else {
        return (al_at_c<6>(st) & (int64_t{262143} ^ int64_t{-1}));
      }
    }();
    const auto mvp = (fmask & int64_t{254});
    const auto om0 = xav_a64_gc_om_call_keep(al_map_keys(al_at_c<15>(st)), al_at_c<15>(st), AlMap{});
    const auto om1 = al_if((mvp > int64_t{0}), [&]() { return al_put(om0, int64_t{129}, mvp); }, [&]() { return om0; });
    return std::make_tuple(true, xav_a64_gc_mk(
      al_at_c<0>(st),
      al_truthy(fr),
      al_at_c<2>(st),
      hn,
      rr1,
      nfx1,
      am1,
      int64_t{0},
      sl,
      AlMap{},
      cd,
      csl,
      int64_t{0},
      int64_t{-2},
      pfix1,
      om1
    ), "");
  }
}

/// Step a stack store instruction `ins` (via register `base`) on `x29`-relative span `[lo, hi)`, checking R2/R3/R4 and updating `hdr-n`/`slot-st`/`cs-slot`.
// local
[[nodiscard]] std::tuple<bool, std::vector<AlVal>, std::string> xav_a64_gc_step_stk_store(std::vector<AlVal> ins, std::vector<AlVal> st, int64_t base, int64_t lo, int64_t hi, std::string fn_name, int64_t idx) {
  const auto op = al_head(ins);
  const auto hn = al_at_c<3>(st);
  const auto rr = al_at_c<4>(st);
  const auto sl = al_at_c<8>(st);
  const auto cs = al_at_c<9>(st);
  const auto cd = al_at_c<10>(st);
  const auto csl = al_at_c<11>(st);
  const auto gc_lo = al_if((hn > int64_t{0}), [&]() { return al_fx_mul(int64_t{-8}, al_fx_add(hn, int64_t{1})); }, [&]() { return int64_t{0}; });
  const auto hits_gc = ((hn > int64_t{0}) && (lo < int64_t{-8}) && (hi > gc_lo));
  const auto hits_hdr = ((hn >= int64_t{0}) && (lo < int64_t{0}) && (hi > int64_t{-8}));
  const auto unaligned = (!((lo & int64_t{7}) == int64_t{0}));
  const auto is_fp = [&]() -> AlVal {
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("str-d")) || al_equal(xar_case_k, al_sym("stur-d")) || al_equal(xar_case_k, al_sym("str-s")) || al_equal(xar_case_k, al_sym("stur-s")) || al_equal(xar_case_k, al_sym("stp-d-off"))) {
      return true;
    } else {
      return nullptr;
    }
  }();
  const auto is_q = [&]() -> AlVal {
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("str-q")) || al_equal(xar_case_k, al_sym("stur-q")) || al_equal(xar_case_k, al_sym("stp-q-off"))) {
      return true;
    } else {
      return nullptr;
    }
  }();
  const auto is_narrow = [&]() -> AlVal {
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("str-b")) || al_equal(xar_case_k, al_sym("str-h")) || al_equal(xar_case_k, al_sym("str-w")) || al_equal(xar_case_k, al_sym("stur-b")) || al_equal(xar_case_k, al_sym("stur-h")) || al_equal(xar_case_k, al_sym("stur-w"))) {
      return true;
    } else {
      return nullptr;
    }
  }();
  const auto vn_ok = al_and(
    is_q,
    [&]() -> AlVal {
      return [&]() -> AlVal {
        if (al_eq(op, al_sym("stp-q-off"))) {
          return ((!((al_at_c<7>(st) & xav_a64_vbit(xav_i1(ins))) == int64_t{0})) &&
            (!((al_at_c<7>(st) & xav_a64_vbit(xav_i2(ins))) == int64_t{0})));
        } else {
          return (!((al_at_c<7>(st) & xav_a64_vbit(xav_i1(ins))) == int64_t{0}));
        }
      }();
    }
  );
  if (al_truthy(unaligned) && (al_truthy(hits_gc) || al_truthy(hits_hdr))) {
    return std::make_tuple(false, st, al_cat(fn_name, "@", al_str(idx), ": R2/R3 violation: unaligned store (", al_str(op), ") overlaps GC-root or header slots"));
  } else if (al_truthy(hits_gc) && (al_truthy(is_fp) || al_truthy(is_narrow))) {
    return std::make_tuple(false, st, al_cat(fn_name, "@", al_str(idx), ": R2 violation: unboxed float/narrow write (", al_str(op), ") overlaps GC-root slots"));
  } else if (al_truthy(hits_gc) && al_truthy(is_q) && (!al_truthy(vn_ok))) {
    return std::make_tuple(false, st, al_cat(fn_name, "@", al_str(idx), ": R2 violation: unboxed SIMD write (", al_str(op), ") overlaps GC-root slots"));
  } else if (al_truthy(hits_hdr) && (al_truthy(is_fp) || al_truthy(is_q) || al_truthy(is_narrow))) {
    return std::make_tuple(false, st, al_cat(fn_name, "@", al_str(idx), ": R3/R4 violation: non-64-bit/FP write corrupts GC frame header [x29-8]"));
  } else if (al_truthy(is_q) || al_truthy(is_fp) || al_truthy(is_narrow) || al_truthy(unaligned)) {
    const auto sl1 = xav_a64_gc_set_span(
      xav_align_down_8(lo),
      hi,
      (((!al_truthy(unaligned)) && al_truthy(vn_ok)) ? int64_t{1} : int64_t{2}),
      sl
    );
    const auto csl1 = xav_a64_gc_inval_cs(al_map_keys(csl), csl, lo, hi);
    const auto om1 = xav_a64_gc_orrm_kill_stk(al_map_keys(al_at_c<15>(st)), al_at_c<15>(st), lo, hi);
    return std::make_tuple(true, xav_a64_gc_mk(
      al_at_c<0>(st),
      al_truthy(al_at_c<1>(st)),
      al_at_c<2>(st),
      hn,
      rr,
      al_at_c<5>(st),
      al_at_c<6>(st),
      al_at_c<7>(st),
      sl1,
      cs,
      cd,
      csl1,
      al_at_c<12>(st),
      al_at_c<13>(st),
      al_at_c<14>(st),
      om1
    ), "");
  } else if (al_eq(op, al_sym("stp-off"))) {
    const auto r0 = xav_i1(ins);
    const auto r1 = xav_i2(ins);
    const auto pf = al_at_c<14>(st);
    const auto om_in = al_at_c<15>(st);
    const auto k0 = [&]() -> AlVal {
      if (xav_a64_gc_reg_pfix_p(r0, pf)) {
        return int64_t{3};
      } else if ((r0 >= int64_t{0}) &&
        (r0 < int64_t{31}) &&
        (al_map_get_or(om_in, al_fx_add(int64_t{600}, r0), int64_t{0}) == int64_t{1})) {
        return int64_t{4};
      } else if (xav_a64_gc_reg_tag_p(r0, rr)) {
        return int64_t{1};
      } else {
        return int64_t{2};
      }
    }();
    const auto k1 = [&]() -> AlVal {
      if (xav_a64_gc_reg_pfix_p(r1, pf)) {
        return int64_t{3};
      } else if ((r1 >= int64_t{0}) &&
        (r1 < int64_t{31}) &&
        (al_map_get_or(om_in, al_fx_add(int64_t{600}, r1), int64_t{0}) == int64_t{1})) {
        return int64_t{4};
      } else if (xav_a64_gc_reg_tag_p(r1, rr)) {
        return int64_t{1};
      } else {
        return int64_t{2};
      }
    }();
    const auto hdr_at1 = ((al_fx_add(lo, int64_t{8}) == int64_t{-8}) &&
      ((base == int64_t{29}) || (hn >= int64_t{0})));
    const auto hconst = [&]() -> AlVal {
      if (al_truthy(hdr_at1)) {
        if (r1 == int64_t{31}) {
          return int64_t{0};
        } else if (al_has(cs, r1)) {
          return al_get(cs, r1);
        } else {
          return int64_t{-2};
        }
      } else {
        return int64_t{-1};
      }
    }();
    const auto bad_hdr = al_and(
      hdr_at1,
      [&]() -> AlVal {
        return (((hn >= int64_t{0}) || ((hconst >= int64_t{0}) && (hconst > int64_t{65535}))) &&
          ((hconst < int64_t{0}) || (hconst > int64_t{65535})));
      }
    );
    const auto nhn = al_if((al_truthy(hdr_at1) && (hconst >= int64_t{0}) && (hconst <= int64_t{65535})), [&]() { return hconst; }, [&]() { return hn; });
    if (al_truthy(bad_hdr)) {
      return std::make_tuple(false, st, al_cat(fn_name, "@", al_str(idx), ": R3/R4 violation: non-constant or invalid GC frame header store to [x29-8]"));
    } else {
      const auto csl0 = xav_a64_gc_inval_cs(al_map_keys(csl), csl, lo, hi);
      const auto csl1 = xav_a64_gc_rec_csroot(r0, lo, cd, csl0);
      const auto csl2 = al_if((al_truthy(hdr_at1) && (nhn >= int64_t{0})), [&]() { return csl1; }, [&]() { return xav_a64_gc_rec_csroot(r1, al_fx_add(lo, int64_t{8}), cd, csl1); });
      const auto sl0 = [&]() -> AlVal {
        if (al_truthy(hdr_at1) && (nhn > int64_t{0})) {
          return xav_a64_gc_init_slots(
            int64_t{-16},
            al_fx_mul(int64_t{-8}, al_fx_add(nhn, int64_t{1})),
            sl
          );
        } else {
          return sl;
        }
      }();
      const auto sl1 = al_put(sl0, lo, k0);
      const auto sl2 = al_if((al_truthy(hdr_at1) && (nhn >= int64_t{0})), [&]() { return sl1; }, [&]() { return al_put(sl1, al_fx_add(lo, int64_t{8}), k1); });
      const auto om0 = xav_a64_gc_orrm_kill_stk(al_map_keys(al_at_c<15>(st)), al_at_c<15>(st), lo, hi);
      const auto om1 = al_if(((r0 >= int64_t{0}) && (r0 < int64_t{31}) && (lo <= int64_t{-16}) && (!(r0 == r1))), [&]() { return al_put(om0, al_fx_add(r0, int64_t{512}), lo); }, [&]() { return om0; });
      const auto om2 = [&]() -> AlVal {
        if ((!(al_truthy(hdr_at1) && (nhn >= int64_t{0}))) &&
          (r1 >= int64_t{0}) &&
          (r1 < int64_t{31}) &&
          (al_fx_add(lo, int64_t{8}) <= int64_t{-16})) {
          return al_put(om1, al_fx_add(r1, int64_t{512}), al_fx_add(lo, int64_t{8}));
        } else {
          return om1;
        }
      }();
      return std::make_tuple(true, xav_a64_gc_mk(
        al_at_c<0>(st),
        al_truthy(al_at_c<1>(st)),
        al_at_c<2>(st),
        nhn,
        rr,
        al_at_c<5>(st),
        al_at_c<6>(st),
        al_at_c<7>(st),
        sl2,
        cs,
        cd,
        csl2,
        al_at_c<12>(st),
        al_at_c<13>(st),
        al_at_c<14>(st),
        om2
      ), "");
    }
  } else {
    const auto rs = xav_i1(ins);
    const auto pf = al_at_c<14>(st);
    const auto om_in = al_at_c<15>(st);
    const auto ks = [&]() -> AlVal {
      if (xav_a64_gc_reg_pfix_p(rs, pf)) {
        return int64_t{3};
      } else if ((rs >= int64_t{0}) &&
        (rs < int64_t{31}) &&
        (al_map_get_or(om_in, al_fx_add(int64_t{600}, rs), int64_t{0}) == int64_t{1})) {
        return int64_t{4};
      } else if (xav_a64_gc_reg_tag_p(rs, rr)) {
        return int64_t{1};
      } else {
        return int64_t{2};
      }
    }();
    const auto is_hdr = ((lo == int64_t{-8}) && ((base == int64_t{29}) || (hn >= int64_t{0})));
    const auto hconst = [&]() -> AlVal {
      if (al_truthy(is_hdr)) {
        if (rs == int64_t{31}) {
          return int64_t{0};
        } else if (al_has(cs, rs)) {
          return al_get(cs, rs);
        } else {
          return int64_t{-2};
        }
      } else {
        return int64_t{-1};
      }
    }();
    const auto bad_hdr = al_and(
      is_hdr,
      [&]() -> AlVal {
        return (((hn >= int64_t{0}) || ((hconst >= int64_t{0}) && (hconst > int64_t{65535}))) &&
          ((hconst < int64_t{0}) || (hconst > int64_t{65535})));
      }
    );
    const auto nhn = al_if((al_truthy(is_hdr) && (hconst >= int64_t{0}) && (hconst <= int64_t{65535})), [&]() { return hconst; }, [&]() { return hn; });
    if (al_truthy(bad_hdr)) {
      return std::make_tuple(false, st, al_cat(fn_name, "@", al_str(idx), ": R3/R4 violation: non-constant or invalid GC frame header store to [x29-8]"));
    } else {
      const auto csl0 = xav_a64_gc_inval_cs(al_map_keys(csl), csl, lo, hi);
      const auto csl1 = al_if((al_truthy(is_hdr) && (nhn >= int64_t{0})), [&]() { return csl0; }, [&]() { return xav_a64_gc_rec_csroot(rs, lo, cd, csl0); });
      const auto sl0 = [&]() -> AlVal {
        if (al_truthy(is_hdr) && (nhn > int64_t{0})) {
          return xav_a64_gc_init_slots(
            int64_t{-16},
            al_fx_mul(int64_t{-8}, al_fx_add(nhn, int64_t{1})),
            sl
          );
        } else {
          return sl;
        }
      }();
      const auto sl1 = al_if((al_truthy(is_hdr) && (nhn >= int64_t{0})), [&]() { return sl0; }, [&]() { return al_put(sl0, lo, ks); });
      const auto om0 = xav_a64_gc_orrm_kill_stk(al_map_keys(al_at_c<15>(st)), al_at_c<15>(st), lo, hi);
      const auto om1 = [&]() -> AlVal {
        if ((!(al_truthy(is_hdr) && (nhn >= int64_t{0}))) &&
          (rs >= int64_t{0}) &&
          (rs < int64_t{31}) &&
          (lo <= int64_t{-16})) {
          return al_put(om0, al_fx_add(rs, int64_t{512}), lo);
        } else {
          return om0;
        }
      }();
      return std::make_tuple(true, xav_a64_gc_mk(
        al_at_c<0>(st),
        al_truthy(al_at_c<1>(st)),
        al_at_c<2>(st),
        nhn,
        rr,
        al_at_c<5>(st),
        al_at_c<6>(st),
        al_at_c<7>(st),
        sl1,
        cs,
        cd,
        csl1,
        al_at_c<12>(st),
        al_at_c<13>(st),
        al_at_c<14>(st),
        om1
      ), "");
    }
  }
}

/// Invalidate ALL stack-slot copy aliases (`om[512..542]`) on any non-FP-tracked memory store (defense-in-depth).
/// Invalidate all stack-slot copy aliases (`om[512+r]`) and slot tag-tests (`om[800+r]`, `om[850]`).
// local
[[nodiscard]] XaiIntIntMap xav_a64_gc_orrm_kill_all_stk(std::vector<AlVal> ks, XaiIntIntMap om) {
  if (al_list_empty(ks)) {
    return om;
  } else {
    const auto k = al_head(ks);
    return xav_a64_gc_orrm_kill_all_stk(
      al_tail(ks),
      [&]() -> AlVal {
        if (((k >= int64_t{512}) && (k < int64_t{543})) ||
          ((k >= int64_t{800}) && (k < int64_t{831})) ||
          (k == int64_t{850})) {
          return al_del(om, k);
        } else {
          return om;
        }
      }()
    );
  }
}

/// Invalidate any stack-slot copy alias (`om[512+r]`) or slot tag-test (`om[800+r]`, `om[850]`) overlapping `[lo, hi)`.
// local
[[nodiscard]] XaiIntIntMap xav_a64_gc_orrm_kill_stk(std::vector<AlVal> ks, XaiIntIntMap om, int64_t lo, int64_t hi) {
  if (al_list_empty(ks)) {
    return om;
  } else {
    const auto k = al_head(ks);
    const auto w = al_get(om, k);
    const auto hit = ((((k >= int64_t{512}) && (k < int64_t{543})) ||
        ((k >= int64_t{800}) && (k < int64_t{831})) ||
        (k == int64_t{850})) &&
      (w < hi) &&
      (al_fx_add(w, int64_t{8}) > lo));
    return xav_a64_gc_orrm_kill_stk(
      al_tail(ks),
      al_if(al_truthy(hit), [&]() { return al_del(om, k); }, [&]() { return om; }),
      lo,
      hi
    );
  }
}

/// Apply a GPR write of destination `rd` with `(is-tag is-nfx is-pfix is-alloc cval cfxm cinv)` to `st`.
/// When `cfxm == 0` and `cinv == -2` (no new tag-test produced), preserve an existing GPR-held tag-test (`st[13] >= 0`)
/// if `rd` overwrites neither the tested tag register `st[13]` nor any source register in `st[12]`; clears stale NZCV
/// flags (`st[13] < 0`) even when `rd == 31` (`xzr`, e.g. flag-setting `adds`/`subs` targeting `xzr`).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_gc_upd_gpr(std::vector<AlVal> st, int64_t rd, bool is_tag, bool is_nfx, bool is_pfix, bool is_alloc, AlVal cval, int64_t cfxm, int64_t cinv) {
  if ((rd < int64_t{0}) || (rd >= int64_t{31})) {
    if ((cinv == int64_t{-2}) &&
      (al_at_c<13>(st) < int64_t{0}) &&
      (!(al_at_c<12>(st) == int64_t{0}))) {
      return xav_a64_gc_mk(
        al_at_c<0>(st),
        al_truthy(al_at_c<1>(st)),
        al_at_c<2>(st),
        al_at_c<3>(st),
        al_at_c<4>(st),
        al_at_c<5>(st),
        al_at_c<6>(st),
        al_at_c<7>(st),
        al_at_c<8>(st),
        al_at_c<9>(st),
        al_at_c<10>(st),
        al_at_c<11>(st),
        int64_t{0},
        int64_t{-2},
        al_at_c<14>(st),
        al_at_c<15>(st)
      );
    } else {
      return st;
    }
  } else {
    const auto rr = xav_a64_gc_bset(al_at_c<4>(st), rd, (!is_tag));
    const auto nfx = xav_a64_gc_bset(al_at_c<5>(st), rd, (is_tag && is_nfx));
    const auto pfix = xav_a64_gc_bset(al_at_c<14>(st), rd, (is_tag && is_pfix));
    const auto am = xav_a64_gc_bset(al_at_c<6>(st), rd, is_alloc);
    const auto cs = al_if(al_truthy(fixnump(cval)), [&]() { return al_put(al_at_c<9>(st), rd, cval); }, [&]() { return al_del(al_at_c<9>(st), rd); });
    const auto cd = al_if(((rd >= int64_t{19}) && (rd <= int64_t{22})), [&]() { return (al_at_c<10>(st) | xav_bit(al_fx_sub(rd, int64_t{19}))); }, [&]() { return al_at_c<10>(st); });
    const auto om = xav_a64_gc_orrm_kill(al_map_keys(al_at_c<15>(st)), al_at_c<15>(st), xav_bit(rd));
    const auto keep_gpr_ci = ((cfxm == int64_t{0}) &&
      (cinv == int64_t{-2}) &&
      (al_at_c<13>(st) >= int64_t{0}) &&
      (!(rd == al_at_c<13>(st))) &&
      ((al_at_c<12>(st) & xav_bit(rd)) == int64_t{0}));
    const auto ncfxm = al_if(al_truthy(keep_gpr_ci), [&]() { return al_at_c<12>(st); }, [&]() { return cfxm; });
    const auto ncinv = al_if(al_truthy(keep_gpr_ci), [&]() { return al_at_c<13>(st); }, [&]() { return cinv; });
    return xav_a64_gc_mk(
      al_at_c<0>(st),
      al_truthy(al_at_c<1>(st)),
      al_at_c<2>(st),
      al_at_c<3>(st),
      rr,
      nfx,
      am,
      al_at_c<7>(st),
      al_at_c<8>(st),
      cs,
      cd,
      al_at_c<11>(st),
      ncfxm,
      ncinv,
      pfix,
      om
    );
  }
}

/// Step `ldr-x`/`ldur-x` GPR load updates for AArch64 R1-R4 verification (FP slot, TCB extra-arg, and quote-fixvec tracking).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_gc_step_ldx(std::vector<AlVal> ins, std::vector<AlVal> st0) {
  const auto rd = xav_i1(ins);
  const auto base = xav_i2(ins);
  const auto off = xav_a64_load_off(ins);
  const auto om = al_at_c<15>(st0);
  if (!(al_truthy(fixnump(rd)) && al_truthy(fixnump(base)))) {
    return st0;
  } else {
    const auto [is_fp, boff] = xav_a64_gc_fp_base(base, st0);
    const auto w = al_fx_add(boff, off);
    const auto sk = al_if((al_truthy(is_fp) && (w < int64_t{16})), [&]() { return al_map_get_or(al_at_c<8>(st0), w, int64_t{2}); }, [&]() { return int64_t{1}; });
    const auto tag_p = [&]() -> AlVal {
      if (al_truthy(is_fp)) {
        if (w >= int64_t{16}) {
          return true;
        } else {
          return ((sk == int64_t{1}) || (sk == int64_t{3}) || (sk == int64_t{4}));
        }
      } else if (base == int64_t{28}) {
        return (((off >= int64_t{232}) && (off < int64_t{264})) ||
          ((off >= int64_t{512}) && (off < int64_t{8704})));
      } else {
        return true;
      }
    }();
    const auto pf_p = al_or(
      al_and(is_fp, [&]() -> AlVal { return ((w < int64_t{16}) && (sk == int64_t{3})); }),
      [&]() -> AlVal {
        return al_or(
          ((!al_truthy(is_fp)) &&
            (!(base == int64_t{28})) &&
            (off == int64_t{11}) &&
            (base >= int64_t{0}) &&
            (base < int64_t{31}) &&
            (al_map_get_or(om, al_fx_add(int64_t{600}, base), int64_t{0}) == int64_t{3})),
          [&]() -> AlVal {
            return al_and(
              (base == int64_t{28}),
              [&]() -> AlVal {
                return al_and(
                  (off >= int64_t{512}),
                  [&]() -> AlVal {
                    return al_and(
                      (off < int64_t{928}),
                      [&]() -> AlVal {
                        return al_and(
                          ((off & int64_t{7}) == int64_t{0}),
                          [&]() -> AlVal {
                            return [&]() -> AlVal {
                              const auto ek = al_shr(al_fx_sub(off, int64_t{512}), int64_t{3});
                              const auto em = al_map_get_or(om, int64_t{128}, int64_t{0});
                              return ((ek < int64_t{52}) && (!((em & xav_bit(ek)) == int64_t{0})));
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
    const auto s1 = xav_a64_gc_upd_gpr(
      st0,
      rd,
      al_truthy(tag_p),
      false,
      al_truthy(pf_p),
      false,
      nullptr,
      int64_t{0},
      int64_t{-2}
    );
    const auto s2 = [&]() -> AlVal {
      if (al_truthy(is_fp) &&
        (w < int64_t{16}) &&
        (sk == int64_t{4}) &&
        (rd >= int64_t{0}) &&
        (rd < int64_t{31})) {
        return al_put(s1, int64_t{15}, al_put(al_at_c<15>(s1), al_fx_add(int64_t{600}, rd), int64_t{1}));
      } else if ((!al_truthy(is_fp)) &&
        (!(base == int64_t{28})) &&
        (off == int64_t{3}) &&
        (base >= int64_t{0}) &&
        (base < int64_t{31}) &&
        (al_map_get_or(om, al_fx_add(int64_t{600}, base), int64_t{0}) == int64_t{1}) &&
        (rd >= int64_t{0}) &&
        (rd < int64_t{31}) &&
        (!(rd == base))) {
        return al_put(s1, int64_t{15}, al_put(al_at_c<15>(s1), al_fx_add(int64_t{600}, rd), al_fx_add(int64_t{10}, base)));
      } else {
        return s1;
      }
    }();
    if (al_truthy(is_fp) &&
      (w <= int64_t{-16}) &&
      ((w & int64_t{7}) == int64_t{0}) &&
      (rd >= int64_t{0}) &&
      (rd < int64_t{31})) {
      return al_put(s2, int64_t{15}, al_put(al_at_c<15>(s2), al_fx_add(rd, int64_t{512}), w));
    } else {
      return s2;
    }
  }
}

/// Step arithmetic/bitwise/load GPR updates for AArch64 R1-R4 verification (companion of `xav-a64-gc-step-gpr`).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_gc_step_gpr_alu(std::vector<AlVal> ins, std::vector<AlVal> st0) {
  const auto op = al_head(ins);
  const auto rr = al_at_c<4>(st0);
  const auto nfx = al_at_c<5>(st0);
  const auto am = al_at_c<6>(st0);
  const auto cs = al_at_c<9>(st0);
  const auto pfix = al_at_c<14>(st0);
  const auto om = al_at_c<15>(st0);
  if (al_eq(op, al_sym("and-r-lsl")) ||
    al_eq(op, al_sym("and-r-lsr")) ||
    al_eq(op, al_sym("and-r-asr"))) {
    const auto rd = xav_i1(ins);
    const auto rn = xav_i2(ins);
    const auto rm = xav_i3(ins);
    const auto sh = xav_i4(ins);
    if (!(al_truthy(fixnump(rd)) &&
      al_truthy(fixnump(rn)) &&
      al_truthy(fixnump(rm)) &&
      al_truthy(fixnump(sh)))) {
      return st0;
    } else {
      const auto is_pf = al_or(
        xav_a64_gc_reg_pfix_p(rn, pfix),
        [&]() -> AlVal {
          return al_and(
            al_eq(op, al_sym("and-r-lsl")),
            [&]() -> AlVal {
              return ((sh >= int64_t{3}) || xav_a64_gc_reg_pfix_p(rm, pfix));
            }
          );
        }
      );
      return xav_a64_gc_upd_gpr(
        st0,
        rd,
        al_truthy(is_pf),
        false,
        al_truthy(is_pf),
        false,
        nullptr,
        int64_t{0},
        int64_t{-2}
      );
    }
  } else if (al_eq(op, al_sym("orr-r-lsl")) ||
    al_eq(op, al_sym("eor-r-lsl")) ||
    al_eq(op, al_sym("add-r-lsl")) ||
    al_eq(op, al_sym("sub-r-lsl"))) {
    const auto rd = xav_i1(ins);
    const auto rn = xav_i2(ins);
    const auto rm = xav_i3(ins);
    const auto sh = xav_i4(ins);
    if (!(al_truthy(fixnump(rd)) &&
      al_truthy(fixnump(rn)) &&
      al_truthy(fixnump(rm)) &&
      al_truthy(fixnump(sh)))) {
      return st0;
    } else {
      const auto is_pf = al_and(
        xav_a64_gc_reg_pfix_p(rn, pfix),
        [&]() -> AlVal {
          return ((sh >= int64_t{3}) || xav_a64_gc_reg_pfix_p(rm, pfix));
        }
      );
      return xav_a64_gc_upd_gpr(
        st0,
        rd,
        al_truthy(is_pf),
        false,
        al_truthy(is_pf),
        false,
        nullptr,
        int64_t{0},
        int64_t{-2}
      );
    }
  } else if (al_eq(op, al_sym("bic-r")) ||
    al_eq(op, al_sym("bic-r-lsl")) ||
    al_eq(op, al_sym("bic-r-lsr")) ||
    al_eq(op, al_sym("bic-r-asr"))) {
    const auto rd = xav_i1(ins);
    const auto rn = xav_i2(ins);
    if (!(al_truthy(fixnump(rd)) && al_truthy(fixnump(rn)))) {
      return st0;
    } else {
      const auto is_pf = xav_a64_gc_reg_pfix_p(rn, pfix);
      return xav_a64_gc_upd_gpr(
        st0,
        rd,
        al_truthy(is_pf),
        false,
        al_truthy(is_pf),
        false,
        nullptr,
        int64_t{0},
        int64_t{-2}
      );
    }
  } else if (al_eq(op, al_sym("madd")) || al_eq(op, al_sym("msub"))) {
    const auto rd = xav_i1(ins);
    const auto rn = xav_i2(ins);
    const auto rm = xav_i3(ins);
    const auto ra = xav_i4(ins);
    if (!(al_truthy(fixnump(rd)) &&
      al_truthy(fixnump(rn)) &&
      al_truthy(fixnump(rm)) &&
      al_truthy(fixnump(ra)))) {
      return st0;
    } else {
      const auto is_pf = al_and(
        xav_a64_gc_reg_pfix_p(ra, pfix),
        [&]() -> AlVal {
          return (xav_a64_gc_reg_pfix_p(rn, pfix) || xav_a64_gc_reg_pfix_p(rm, pfix));
        }
      );
      return xav_a64_gc_upd_gpr(
        st0,
        rd,
        al_truthy(is_pf),
        false,
        al_truthy(is_pf),
        false,
        nullptr,
        int64_t{0},
        int64_t{-2}
      );
    }
  } else if (al_eq(op, al_sym("lslv"))) {
    const auto rd = xav_i1(ins);
    const auto rn = xav_i2(ins);
    if (!(al_truthy(fixnump(rd)) && al_truthy(fixnump(rn)))) {
      return st0;
    } else {
      const auto is_pf = xav_a64_gc_reg_pfix_p(rn, pfix);
      return xav_a64_gc_upd_gpr(
        st0,
        rd,
        al_truthy(is_pf),
        false,
        al_truthy(is_pf),
        false,
        nullptr,
        int64_t{0},
        int64_t{-2}
      );
    }
  } else if (al_eq(op, al_sym("neg-r"))) {
    const auto rd = xav_i1(ins);
    const auto rn = xav_i2(ins);
    if (!(al_truthy(fixnump(rd)) && al_truthy(fixnump(rn)))) {
      return st0;
    } else {
      const auto is_pf = xav_a64_gc_reg_pfix_p(rn, pfix);
      return xav_a64_gc_upd_gpr(
        st0,
        rd,
        al_truthy(is_pf),
        false,
        al_truthy(is_pf),
        false,
        nullptr,
        int64_t{0},
        int64_t{-2}
      );
    }
  } else if (al_eq(op, al_sym("orr-r"))) {
    const auto rd = xav_i1(ins);
    const auto r1 = xav_i2(ins);
    const auto r2 = xav_i3(ins);
    if (!(al_truthy(fixnump(rd)) && al_truthy(fixnump(r1)) && al_truthy(fixnump(r2)))) {
      return st0;
    } else {
      const auto is_pf = (xav_a64_gc_reg_pfix_p(r1, pfix) && xav_a64_gc_reg_pfix_p(r2, pfix));
      const auto inm0 = (al_if(((r1 >= int64_t{0}) && (r1 < int64_t{31})), [&]() { return (xav_bit(r1) | al_map_get_or(om, r1, int64_t{0})); }, [&]() { return int64_t{0}; }) | al_if(((r2 >= int64_t{0}) && (r2 < int64_t{31})), [&]() { return (xav_bit(r2) | al_map_get_or(om, r2, int64_t{0})); }, [&]() { return int64_t{0}; }));
      const auto inm1 = al_if((inm0 == int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return xav_a64_gc_expand_copies(al_map_keys(om), om, inm0, inm0); });
      const auto inm = al_if(((rd >= int64_t{0}) && (rd < int64_t{31})), [&]() { return (inm1 & (xav_bit(rd) ^ int64_t{-1})); }, [&]() { return inm1; });
      const auto s1 = xav_a64_gc_upd_gpr(
        st0,
        rd,
        al_truthy(is_pf),
        false,
        al_truthy(is_pf),
        false,
        nullptr,
        int64_t{0},
        int64_t{-2}
      );
      if ((rd >= int64_t{0}) && (rd < int64_t{31}) && (!(inm == int64_t{0}))) {
        return al_put(s1, int64_t{15}, al_put(al_at_c<15>(s1), rd, inm));
      } else {
        return s1;
      }
    }
  } else if (al_eq(op, al_sym("orr-bm")) ||
    al_eq(op, al_sym("eor-bm")) ||
    al_eq(op, al_sym("orr-bm0")) ||
    al_eq(op, al_sym("eor-bm0"))) {
    const auto rd = xav_i1(ins);
    const auto rn = xav_i2(ins);
    const auto ir = xav_i3(ins);
    const auto is = xav_i4(ins);
    if (!(al_truthy(fixnump(rd)) &&
      al_truthy(fixnump(rn)) &&
      al_truthy(fixnump(ir)) &&
      al_truthy(fixnump(is)))) {
      return st0;
    } else {
      const auto m8 = al_if((al_eq(op, al_sym("orr-bm0")) || al_eq(op, al_sym("eor-bm0"))), [&]() { return xav_a64_gc_bm0_fix_p(ir, is); }, [&]() { return xav_a64_gc_andbm_fix_p(ir, is); });
      const auto is_pf = al_and(m8, [&]() -> AlVal { return xav_a64_gc_reg_pfix_p(rn, pfix); });
      return xav_a64_gc_upd_gpr(
        st0,
        rd,
        al_truthy(is_pf),
        false,
        al_truthy(is_pf),
        false,
        nullptr,
        int64_t{0},
        int64_t{-2}
      );
    }
  } else if (al_eq(op, al_sym("add-r")) ||
    al_eq(op, al_sym("sub-r")) ||
    al_eq(op, al_sym("adds-r")) ||
    al_eq(op, al_sym("subs-r")) ||
    al_eq(op, al_sym("eor-r")) ||
    al_eq(op, al_sym("and-r")) ||
    al_eq(op, al_sym("mul"))) {
    const auto rd = xav_i1(ins);
    const auto r1 = xav_i2(ins);
    const auto r2 = xav_i3(ins);
    if (!(al_truthy(fixnump(rd)) && al_truthy(fixnump(r1)) && al_truthy(fixnump(r2)))) {
      return st0;
    } else {
      const auto zero_id = ((al_eq(op, al_sym("sub-r")) || al_eq(op, al_sym("eor-r"))) && (r1 == r2));
      const auto one_pf = (xav_a64_gc_reg_pfix_p(r1, pfix) || xav_a64_gc_reg_pfix_p(r2, pfix));
      const auto both_pf = (xav_a64_gc_reg_pfix_p(r1, pfix) && xav_a64_gc_reg_pfix_p(r2, pfix));
      const auto is_pf = al_or(
        zero_id,
        [&]() -> AlVal {
          return al_or(
            both_pf,
            [&]() -> AlVal {
              return al_and(
                (al_eq(op, al_sym("and-r")) || al_eq(op, al_sym("mul"))),
                [&]() -> AlVal {
                  return one_pf;
                }
              );
            }
          );
        }
      );
      const auto fxv_addr = al_and(
        al_eq(op, al_sym("add-r")),
        [&]() -> AlVal {
          return xav_a64_gc_fxv_addr_p(om, r1, r2);
        }
      );
      const auto s1 = xav_a64_gc_upd_gpr(
        st0,
        rd,
        al_truthy(is_pf),
        false,
        al_truthy(is_pf),
        false,
        al_if(al_truthy(zero_id), [&]() { return int64_t{0}; }, [&]() { return nullptr; }),
        int64_t{0},
        int64_t{-2}
      );
      const auto s2 = al_if((al_truthy(fxv_addr) && (rd >= int64_t{0}) && (rd < int64_t{31})), [&]() { return al_put(s1, int64_t{15}, al_put(al_at_c<15>(s1), al_fx_add(int64_t{600}, rd), int64_t{3})); }, [&]() { return s1; });
      if (al_eq(op, al_sym("adds-r")) || al_eq(op, al_sym("subs-r"))) {
        return al_put(s2, int64_t{15}, al_del(al_del(al_del(al_at_c<15>(s2), int64_t{131}), int64_t{640}), int64_t{850}));
      } else {
        return s2;
      }
    }
  } else if (al_eq(op, al_sym("ldr-rx"))) {
    const auto rd = xav_i1(ins);
    const auto rb = xav_i2(ins);
    if (al_truthy(fixnump(rd))) {
      const auto fxv_p = al_and(
        fixnump(rb),
        [&]() -> AlVal {
          return ((rb >= int64_t{0}) &&
            (rb < int64_t{31}) &&
            (al_map_get_or(om, al_fx_add(int64_t{600}, rb), int64_t{0}) == int64_t{2}));
        }
      );
      return xav_a64_gc_upd_gpr(
        st0,
        rd,
        true,
        false,
        al_truthy(fxv_p),
        false,
        nullptr,
        int64_t{0},
        int64_t{-2}
      );
    } else {
      return st0;
    }
  } else if (al_eq(op, al_sym("ldr-x")) || al_eq(op, al_sym("ldur-x"))) {
    return xav_a64_gc_step_ldx(ins, st0);
  } else if (al_eq(op, al_sym("ldp-off"))) {
    const auto r0 = xav_i1(ins);
    const auto r1 = xav_i2(ins);
    const auto base = xav_i3(ins);
    const auto imm = xav_i4(ins);
    if (!(al_truthy(fixnump(r0)) &&
      al_truthy(fixnump(r1)) &&
      al_truthy(fixnump(base)) &&
      al_truthy(fixnump(imm)))) {
      return st0;
    } else {
      const auto [is_fp, boff] = xav_a64_gc_fp_base(base, st0);
      const auto w0 = al_fx_add(boff, al_fx_mul(int64_t{8}, imm));
      const auto w1 = al_fx_add(w0, int64_t{8});
      const auto sk0 = al_if((al_truthy(is_fp) && (w0 < int64_t{16})), [&]() { return al_map_get_or(al_at_c<8>(st0), w0, int64_t{2}); }, [&]() { return int64_t{1}; });
      const auto sk1 = al_if((al_truthy(is_fp) && (w1 < int64_t{16})), [&]() { return al_map_get_or(al_at_c<8>(st0), w1, int64_t{2}); }, [&]() { return int64_t{1}; });
      const auto t0 = [&]() -> AlVal {
        if (al_truthy(is_fp)) {
          if (w0 >= int64_t{16}) {
            return true;
          } else {
            return ((sk0 == int64_t{1}) || (sk0 == int64_t{3}) || (sk0 == int64_t{4}));
          }
        } else {
          return true;
        }
      }();
      const auto t1 = [&]() -> AlVal {
        if (al_truthy(is_fp)) {
          if (w1 >= int64_t{16}) {
            return true;
          } else {
            return ((sk1 == int64_t{1}) || (sk1 == int64_t{3}) || (sk1 == int64_t{4}));
          }
        } else {
          return true;
        }
      }();
      const auto p0 = al_and(is_fp, [&]() -> AlVal { return ((w0 < int64_t{16}) && (sk0 == int64_t{3})); });
      const auto p1 = al_and(is_fp, [&]() -> AlVal { return ((w1 < int64_t{16}) && (sk1 == int64_t{3})); });
      const auto s1 = xav_a64_gc_upd_gpr(
        xav_a64_gc_upd_gpr(
          st0,
          r0,
          al_truthy(t0),
          false,
          al_truthy(p0),
          false,
          nullptr,
          int64_t{0},
          int64_t{-2}
        ),
        r1,
        al_truthy(t1),
        false,
        al_truthy(p1),
        false,
        nullptr,
        int64_t{0},
        int64_t{-2}
      );
      const auto om0 = al_at_c<15>(s1);
      const auto om0a = [&]() -> AlVal {
        if (al_truthy(is_fp) &&
          (w0 < int64_t{16}) &&
          (sk0 == int64_t{4}) &&
          (r0 >= int64_t{0}) &&
          (r0 < int64_t{31}) &&
          (!(r0 == r1))) {
          return al_put(om0, al_fx_add(int64_t{600}, r0), int64_t{1});
        } else {
          return om0;
        }
      }();
      const auto om0b = [&]() -> AlVal {
        if (al_truthy(is_fp) &&
          (w1 < int64_t{16}) &&
          (sk1 == int64_t{4}) &&
          (r1 >= int64_t{0}) &&
          (r1 < int64_t{31})) {
          return al_put(om0a, al_fx_add(int64_t{600}, r1), int64_t{1});
        } else {
          return om0a;
        }
      }();
      const auto om1 = [&]() -> AlVal {
        if (al_truthy(is_fp) &&
          (w0 <= int64_t{-16}) &&
          ((w0 & int64_t{7}) == int64_t{0}) &&
          (r0 >= int64_t{0}) &&
          (r0 < int64_t{31}) &&
          (!(r0 == r1))) {
          return al_put(om0b, al_fx_add(r0, int64_t{512}), w0);
        } else {
          return om0b;
        }
      }();
      const auto om2 = [&]() -> AlVal {
        if (al_truthy(is_fp) &&
          (w1 <= int64_t{-16}) &&
          ((w1 & int64_t{7}) == int64_t{0}) &&
          (r1 >= int64_t{0}) &&
          (r1 < int64_t{31})) {
          return al_put(om1, al_fx_add(r1, int64_t{512}), w1);
        } else {
          return om1;
        }
      }();
      const auto om3 = [&]() -> AlVal {
        if ((base == int64_t{28}) &&
          (imm == int64_t{27}) &&
          (al_map_get_or(om2, int64_t{129}, int64_t{0}) > int64_t{0}) &&
          (r0 >= int64_t{0}) &&
          (r0 < int64_t{31}) &&
          (r1 >= int64_t{0}) &&
          (r1 < int64_t{31}) &&
          (!(r0 == r1))) {
          return al_put(al_put(om2, int64_t{130}, r0), int64_t{132}, r1);
        } else {
          return om2;
        }
      }();
      return al_put(s1, int64_t{15}, om3);
    }
  } else {
    const auto wm = (xav_a64_gpr_write_mask(ins) & int64_t{1073741823});
    if (wm == int64_t{0}) {
      if ((al_at_c<13>(st0) < int64_t{0}) && (!(al_at_c<12>(st0) == int64_t{0}))) {
        return xav_a64_gc_mk(
          al_at_c<0>(st0),
          al_truthy(al_at_c<1>(st0)),
          al_at_c<2>(st0),
          al_at_c<3>(st0),
          rr,
          nfx,
          am,
          al_at_c<7>(st0),
          al_at_c<8>(st0),
          cs,
          al_at_c<10>(st0),
          al_at_c<11>(st0),
          int64_t{0},
          int64_t{-2},
          pfix,
          om
        );
      } else {
        return st0;
      }
    } else {
      const auto cinv0 = al_at_c<13>(st0);
      const auto cfxm0 = al_at_c<12>(st0);
      const auto keep_gpr_ci = ((cinv0 >= int64_t{0}) && ((wm & (xav_bit(cinv0) | cfxm0)) == int64_t{0}));
      const auto ncfxm = al_if(al_truthy(keep_gpr_ci), [&]() { return cfxm0; }, [&]() { return int64_t{0}; });
      const auto ncinv = al_if(al_truthy(keep_gpr_ci), [&]() { return cinv0; }, [&]() { return int64_t{-2}; });
      return xav_a64_gc_mk(
        al_at_c<0>(st0),
        al_truthy(al_at_c<1>(st0)),
        al_at_c<2>(st0),
        al_at_c<3>(st0),
        (rr | wm),
        (nfx & (wm ^ int64_t{-1})),
        (am & (wm ^ int64_t{-1})),
        al_at_c<7>(st0),
        al_at_c<8>(st0),
        xav_a64_gc_del_mask(al_map_keys(cs), cs, wm),
        (al_at_c<10>(st0) | (al_shr(wm, int64_t{19}) & int64_t{15})),
        al_at_c<11>(st0),
        ncfxm,
        ncinv,
        (pfix & (wm ^ int64_t{-1})),
        al_del(xav_a64_gc_orrm_kill(al_map_keys(om), om, wm), int64_t{850})
      );
    }
  }
}

/// Step `csinc`/`csinv` for AArch64 R1-R4 GC-root verification: proves a GC-safe tagged result only when `r2` holds an
/// exact tracked 48-bit constant whose transformed value (`v2 + 1` or `~v2`) passes `xav-a64-gc-const-tag-p` alongside tagged `r1`.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_gc_step_csop(AlSym op, std::vector<AlVal> ins, std::vector<AlVal> st0) {
  const auto rd = xav_i1(ins);
  const auto r1 = xav_i2(ins);
  const auto r2 = xav_i3(ins);
  if (!(al_truthy(fixnump(rd)) && al_truthy(fixnump(r1)) && al_truthy(fixnump(r2)))) {
    return st0;
  } else {
    const auto cs = al_at_c<9>(st0);
    const auto v2 = [&]() -> AlVal {
      if (r2 == int64_t{31}) {
        return int64_t{0};
      } else if (al_has(cs, r2)) {
        return al_get(cs, r2);
      } else {
        return nullptr;
      }
    }();
    const auto v2p = [&]() -> AlVal {
      if (al_truthy(fixnump(v2)) &&
        (v2 >= int64_t{-140737488355328LL}) &&
        (v2 < int64_t{140737488355327LL})) {
        if (al_eq(op, al_sym("csinc"))) {
          return al_fx_add(v2, int64_t{1});
        } else {
          return (v2 ^ int64_t{-1});
        }
      } else {
        return nullptr;
      }
    }();
    const auto r2_tag = al_and(fixnump(v2p), [&]() -> AlVal { return xav_a64_gc_const_tag_p(v2p); });
    const auto r2_fx = al_and(fixnump(v2p), [&]() -> AlVal { return ((v2p & int64_t{7}) == int64_t{0}); });
    const auto is_tag = al_and(xav_a64_gc_reg_tag_p(r1, al_at_c<4>(st0)), [&]() -> AlVal { return r2_tag; });
    const auto is_pf = al_and(xav_a64_gc_reg_pfix_p(r1, al_at_c<14>(st0)), [&]() -> AlVal { return r2_fx; });
    const auto is_nfx = al_and(
      is_tag,
      [&]() -> AlVal {
        return (xav_a64_gc_reg_nfx_p(r1, al_at_c<5>(st0)) || (!al_truthy(r2_fx)));
      }
    );
    return xav_a64_gc_upd_gpr(
      st0,
      rd,
      al_truthy(is_tag),
      al_truthy(is_nfx),
      al_truthy(is_pf),
      false,
      nullptr,
      int64_t{0},
      int64_t{-2}
    );
  }
}

/// Step constant/move/select/immediate GPR updates for AArch64 R1-R4 value-kind verification.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_gc_step_gpr(std::vector<AlVal> ins, std::vector<AlVal> st0) {
  const auto op = al_head(ins);
  const auto rr = al_at_c<4>(st0);
  const auto nfx = al_at_c<5>(st0);
  const auto am = al_at_c<6>(st0);
  const auto cs = al_at_c<9>(st0);
  const auto pfix = al_at_c<14>(st0);
  const auto om = al_at_c<15>(st0);
  if (al_eq(op, al_sym("movz"))) {
    const auto rd = xav_i1(ins);
    const auto imm = xav_i2(ins);
    const auto sh = xav_i3(ins);
    if (!(al_truthy(fixnump(rd)) && al_truthy(fixnump(imm)) && al_truthy(fixnump(sh)))) {
      return st0;
    } else {
      const auto v = al_shl(imm, al_fx_mul(sh, int64_t{16}));
      const auto fx0 = ((v & int64_t{7}) == int64_t{0});
      const auto keep_ci = ((!(rd == al_at_c<13>(st0))) && ((al_at_c<12>(st0) & xav_bit(rd)) == int64_t{0}));
      return xav_a64_gc_upd_gpr(
        st0,
        rd,
        xav_a64_gc_const_tag_p(v),
        (!al_truthy(fx0)),
        al_truthy(fx0),
        false,
        v,
        al_if(al_truthy(keep_ci), [&]() { return al_at_c<12>(st0); }, [&]() { return int64_t{0}; }),
        al_if(al_truthy(keep_ci), [&]() { return al_at_c<13>(st0); }, [&]() { return int64_t{-2}; })
      );
    }
  } else if (al_eq(op, al_sym("movn"))) {
    const auto rd = xav_i1(ins);
    const auto imm = xav_i2(ins);
    const auto sh = xav_i3(ins);
    if (!(al_truthy(fixnump(rd)) && al_truthy(fixnump(imm)) && al_truthy(fixnump(sh)))) {
      return st0;
    } else {
      const auto v = (al_shl(imm, al_fx_mul(sh, int64_t{16})) ^ int64_t{-1});
      const auto fx0 = ((v & int64_t{7}) == int64_t{0});
      const auto keep_ci = ((!(rd == al_at_c<13>(st0))) && ((al_at_c<12>(st0) & xav_bit(rd)) == int64_t{0}));
      return xav_a64_gc_upd_gpr(
        st0,
        rd,
        xav_a64_gc_const_tag_p(v),
        (!al_truthy(fx0)),
        al_truthy(fx0),
        false,
        v,
        al_if(al_truthy(keep_ci), [&]() { return al_at_c<12>(st0); }, [&]() { return int64_t{0}; }),
        al_if(al_truthy(keep_ci), [&]() { return al_at_c<13>(st0); }, [&]() { return int64_t{-2}; })
      );
    }
  } else if (al_eq(op, al_sym("movk"))) {
    const auto rd = xav_i1(ins);
    const auto imm = xav_i2(ins);
    const auto sh0 = xav_i3(ins);
    if (!(al_truthy(fixnump(rd)) && al_truthy(fixnump(imm)) && al_truthy(fixnump(sh0)))) {
      return st0;
    } else {
      const auto sh = al_fx_mul(sh0, int64_t{16});
      const auto v = al_if(al_has(cs, rd), [&]() { return ((al_get(cs, rd) & (al_shl(int64_t{65535}, sh) ^ int64_t{-1})) | al_shl(imm, sh)); }, [&]() { return nullptr; });
      const auto fx0 = al_and(fixnump(v), [&]() -> AlVal { return ((v & int64_t{7}) == int64_t{0}); });
      const auto keep_ci = ((!(rd == al_at_c<13>(st0))) && ((al_at_c<12>(st0) & xav_bit(rd)) == int64_t{0}));
      return xav_a64_gc_upd_gpr(
        st0,
        rd,
        (al_truthy(fixnump(v)) && xav_a64_gc_const_tag_p(v)),
        (al_truthy(fixnump(v)) && (!al_truthy(fx0))),
        al_truthy(fx0),
        false,
        v,
        al_if(al_truthy(keep_ci), [&]() { return al_at_c<12>(st0); }, [&]() { return int64_t{0}; }),
        al_if(al_truthy(keep_ci), [&]() { return al_at_c<13>(st0); }, [&]() { return int64_t{-2}; })
      );
    }
  } else if (al_eq(op, al_sym("mov-rr"))) {
    const auto rd = xav_i1(ins);
    const auto rs = xav_i2(ins);
    if (!(al_truthy(fixnump(rd)) && al_truthy(fixnump(rs)))) {
      return st0;
    } else {
      const auto keep_ci = ((!(rd == al_at_c<13>(st0))) && ((al_at_c<12>(st0) & xav_bit(rd)) == int64_t{0}));
      const auto ncfxm = al_if(al_truthy(keep_ci), [&]() { return al_at_c<12>(st0); }, [&]() { return int64_t{0}; });
      const auto ncinv = al_if(al_truthy(keep_ci), [&]() { return al_at_c<13>(st0); }, [&]() { return int64_t{-2}; });
      const auto orig0 = al_if(((rs >= int64_t{0}) && (rs < int64_t{31}) && al_has(om, al_fx_add(rs, int64_t{256}))), [&]() { return al_get(om, al_fx_add(rs, int64_t{256})); }, [&]() { return rs; });
      const auto orig = al_if((orig0 == rd), [&]() { return rs; }, [&]() { return orig0; });
      const auto s1 = xav_a64_gc_upd_gpr(
        st0,
        rd,
        xav_a64_gc_reg_tag_p(rs, rr),
        xav_a64_gc_reg_nfx_p(rs, nfx),
        xav_a64_gc_reg_pfix_p(rs, pfix),
        ((rs >= int64_t{0}) && (rs < int64_t{31}) && (!((am & xav_bit(rs)) == int64_t{0}))),
        [&]() -> AlVal {
          if (rs == int64_t{31}) {
            return int64_t{0};
          } else if (al_has(cs, rs)) {
            return al_get(cs, rs);
          } else {
            return nullptr;
          }
        }(),
        ncfxm,
        ncinv
      );
      const auto s2 = [&]() -> AlVal {
        if ((rd >= int64_t{0}) &&
          (rd < int64_t{31}) &&
          (rs >= int64_t{0}) &&
          (rs < int64_t{31}) &&
          al_has(al_at_c<15>(s1), al_fx_add(int64_t{600}, rs))) {
          return al_put(s1, int64_t{15}, al_put(al_at_c<15>(s1), al_fx_add(int64_t{600}, rd), al_get(al_at_c<15>(s1), al_fx_add(int64_t{600}, rs))));
        } else {
          return s1;
        }
      }();
      const auto [is_fp, boff] = [&]() -> std::tuple<AlVal, AlVal> {
        if (al_truthy(al_at_c<1>(st0)) && (rd >= int64_t{0}) && (rd < int64_t{31})) {
          return xav_a64_gc_fp_base(rs, st0);
        } else {
          return std::make_tuple(nullptr, int64_t{0});
        }
      }();
      if (al_truthy(is_fp)) {
        return al_put(s2, int64_t{15}, al_put(al_at_c<15>(s2), al_fx_add(rd, int64_t{64}), boff));
      } else if ((rd >= int64_t{0}) &&
        (rd < int64_t{31}) &&
        (orig >= int64_t{0}) &&
        (orig < int64_t{31}) &&
        (!(rd == orig))) {
        return al_put(s2, int64_t{15}, al_put(al_at_c<15>(s2), al_fx_add(rd, int64_t{256}), orig));
      } else {
        return s2;
      }
    }
  } else if (al_eq(op, al_sym("csel"))) {
    const auto rd = xav_i1(ins);
    const auto r1 = xav_i2(ins);
    const auto r2 = xav_i3(ins);
    const auto cc = xav_i4(ins);
    if (!(al_truthy(fixnump(rd)) && al_truthy(fixnump(r1)) && al_truthy(fixnump(r2)))) {
      return st0;
    } else {
      const auto mv_keep = (al_equal(cc, "gt") &&
        (r1 >= int64_t{1}) &&
        (r1 <= int64_t{7}) &&
        (al_map_get_or(om, int64_t{131}, int64_t{-1}) == r1) &&
        (!((al_map_get_or(om, int64_t{129}, int64_t{0}) & xav_bit(r1)) == int64_t{0})) &&
        xav_a64_gc_reg_pfix_p(r1, pfix) &&
        xav_a64_gc_reg_tag_p(r2, rr));
      const auto fxm = al_if(((al_at_c<13>(st0) == int64_t{-1}) && (!(al_at_c<12>(st0) == int64_t{0}))), [&]() { return (xav_a64_gc_expand_copies(al_map_keys(om), om, al_at_c<12>(st0), al_at_c<12>(st0)) & ((am | int64_t{2080374784}) ^ int64_t{-1})); }, [&]() { return int64_t{0}; });
      const auto r1_fx = ((al_equal(cc, "eq") || al_equal(cc, "e")) &&
        (r1 >= int64_t{0}) &&
        (r1 < int64_t{26}) &&
        (!((fxm & xav_bit(r1)) == int64_t{0})));
      const auto r2_fx = (al_equal(cc, "ne") &&
        (r2 >= int64_t{0}) &&
        (r2 < int64_t{26}) &&
        (!((fxm & xav_bit(r2)) == int64_t{0})));
      const auto is_pf = al_or(
        mv_keep,
        [&]() -> AlVal {
          return al_and(
            al_or(r1_fx, [&]() -> AlVal { return xav_a64_gc_reg_pfix_p(r1, pfix); }),
            [&]() -> AlVal {
              return al_or(r2_fx, [&]() -> AlVal { return xav_a64_gc_reg_pfix_p(r2, pfix); });
            }
          );
        }
      );
      const auto is_tag = al_or(
        mv_keep,
        [&]() -> AlVal {
          return al_and(
            al_or(r1_fx, [&]() -> AlVal { return xav_a64_gc_reg_tag_p(r1, rr); }),
            [&]() -> AlVal {
              return al_or(r2_fx, [&]() -> AlVal { return xav_a64_gc_reg_tag_p(r2, rr); });
            }
          );
        }
      );
      const auto is_nfx = al_and(
        (!al_truthy(mv_keep)),
        [&]() -> AlVal {
          return al_and(
            (!al_truthy(is_pf)),
            [&]() -> AlVal {
              return (xav_a64_gc_reg_nfx_p(r1, nfx) || xav_a64_gc_reg_nfx_p(r2, nfx));
            }
          );
        }
      );
      return xav_a64_gc_upd_gpr(
        st0,
        rd,
        al_truthy(is_tag),
        al_truthy(is_nfx),
        al_truthy(is_pf),
        false,
        nullptr,
        int64_t{0},
        int64_t{-2}
      );
    }
  } else if (al_eq(op, al_sym("csneg"))) {
    const auto rd = xav_i1(ins);
    const auto r1 = xav_i2(ins);
    const auto r2 = xav_i3(ins);
    if (!(al_truthy(fixnump(rd)) && al_truthy(fixnump(r1)) && al_truthy(fixnump(r2)))) {
      return st0;
    } else {
      const auto is_pf = (xav_a64_gc_reg_pfix_p(r1, pfix) && xav_a64_gc_reg_pfix_p(r2, pfix));
      return xav_a64_gc_upd_gpr(
        st0,
        rd,
        al_truthy(is_pf),
        false,
        al_truthy(is_pf),
        false,
        nullptr,
        int64_t{0},
        int64_t{-2}
      );
    }
  } else if (al_eq(op, al_sym("cset"))) {
    const auto rd = xav_i1(ins);
    if (!al_truthy(fixnump(rd))) {
      return st0;
    } else {
      return xav_a64_gc_cset_om(
        st0,
        xav_a64_gc_upd_gpr(
          st0,
          rd,
          false,
          false,
          false,
          false,
          nullptr,
          int64_t{0},
          int64_t{-2}
        ),
        rd,
        xav_i2(ins)
      );
    }
  } else if (al_eq(op, al_sym("csinc")) || al_eq(op, al_sym("csinv"))) {
    return xav_a64_gc_step_csop(op, ins, st0);
  } else if (al_eq(op, al_sym("adr-ldr-x"))) {
    if (al_truthy(fixnump(xav_i1(ins)))) {
      return xav_a64_gc_upd_gpr(
        st0,
        xav_i1(ins),
        true,
        false,
        false,
        false,
        nullptr,
        int64_t{0},
        int64_t{-2}
      );
    } else {
      return st0;
    }
  } else if (al_eq(op, al_sym("adr-lbl-add"))) {
    const auto rd = xav_i1(ins);
    const auto off = xav_i3(ins);
    if (!al_truthy(fixnump(rd))) {
      return st0;
    } else {
      const auto ok = al_and(
        fixnump(off),
        [&]() -> AlVal {
          return ((off >= int64_t{1}) && (off <= int64_t{6}));
        }
      );
      return xav_a64_gc_upd_gpr(
        st0,
        rd,
        al_truthy(ok),
        al_truthy(ok),
        false,
        false,
        nullptr,
        int64_t{0},
        int64_t{-2}
      );
    }
  } else if (al_eq(op, al_sym("and-bm")) || al_eq(op, al_sym("and-bm0"))) {
    const auto rd = xav_i1(ins);
    const auto rn = xav_i2(ins);
    const auto ir = xav_i3(ins);
    const auto is = xav_i4(ins);
    if (!(al_truthy(fixnump(rd)) &&
      al_truthy(fixnump(rn)) &&
      al_truthy(fixnump(ir)) &&
      al_truthy(fixnump(is)))) {
      return st0;
    } else {
      const auto is_t7 = (al_eq(op, al_sym("and-bm")) && (ir == int64_t{0}) && (is == int64_t{2}));
      const auto is_fx = al_or(
        al_if(al_eq(op, al_sym("and-bm0")), [&]() { return xav_a64_gc_bm0_fix_p(ir, is); }, [&]() { return xav_a64_gc_andbm_fix_p(ir, is); }),
        [&]() -> AlVal {
          return (al_eq(op, al_sym("and-bm0")) && xav_a64_gc_reg_pfix_p(rn, pfix));
        }
      );
      const auto fm = [&]() -> AlVal {
        if (al_truthy(is_t7) && (rn >= int64_t{0}) && (rn < int64_t{31})) {
          return xav_a64_gc_andbm_t7_mask(
            rd,
            rn,
            om,
            al_if((rd == rn), [&]() { return xav_a64_gc_expand_copies(al_map_keys(om), om, xav_bit(rn), xav_bit(rn)); }, [&]() { return int64_t{0}; })
          );
        } else {
          return int64_t{0};
        }
      }();
      const auto s1 = xav_a64_gc_upd_gpr(
        st0,
        rd,
        al_truthy(is_fx),
        false,
        al_truthy(is_fx),
        false,
        nullptr,
        fm,
        al_if((!(fm == int64_t{0})), [&]() { return rd; }, [&]() { return int64_t{-2}; })
      );
      return xav_a64_gc_andbm_slot_om(s1, om, is_t7, rd, rn, fm);
    }
  } else if (al_eq(op, al_sym("ubfm"))) {
    const auto rd = xav_i1(ins);
    const auto rn = xav_i2(ins);
    const auto ir = xav_i3(ins);
    const auto is = xav_i4(ins);
    if (!(al_truthy(fixnump(rd)) &&
      al_truthy(fixnump(rn)) &&
      al_truthy(fixnump(ir)) &&
      al_truthy(fixnump(is)))) {
      return st0;
    } else {
      const auto fxp = al_or(
        xav_a64_gc_ubfm_fix_p(ir, is),
        [&]() -> AlVal {
          return ((ir >= int64_t{1}) &&
            (ir <= int64_t{63}) &&
            (is >= int64_t{0}) &&
            (is < ir) &&
            xav_a64_gc_reg_pfix_p(rn, pfix));
        }
      );
      return xav_a64_gc_upd_gpr(
        st0,
        rd,
        al_truthy(fxp),
        false,
        al_truthy(fxp),
        false,
        nullptr,
        int64_t{0},
        int64_t{-2}
      );
    }
  } else if (al_eq(op, al_sym("add-i")) ||
    al_eq(op, al_sym("sub-i")) ||
    al_eq(op, al_sym("adds-i")) ||
    al_eq(op, al_sym("subs-i")) ||
    al_eq(op, al_sym("add-i12")) ||
    al_eq(op, al_sym("sub-i12")) ||
    al_eq(op, al_sym("adds-i12")) ||
    al_eq(op, al_sym("subs-i12"))) {
    const auto rd = xav_i1(ins);
    const auto rn = xav_i2(ins);
    const auto imm0 = xav_i3(ins);
    if (!(al_truthy(fixnump(rd)) && al_truthy(fixnump(rn)) && al_truthy(fixnump(imm0)))) {
      return st0;
    } else {
      const auto sh12 = (al_eq(op, al_sym("add-i12")) ||
        al_eq(op, al_sym("sub-i12")) ||
        al_eq(op, al_sym("adds-i12")) ||
        al_eq(op, al_sym("subs-i12")));
      const auto imm = al_if(al_truthy(sh12), [&]() { return al_shl(imm0, int64_t{12}); }, [&]() { return imm0; });
      const auto rn_am = ((rn >= int64_t{0}) && (rn < int64_t{31}) && (!((am & xav_bit(rn)) == int64_t{0})));
      const auto is_tag_alloc = al_and(
        al_eq(op, al_sym("add-i")),
        [&]() -> AlVal {
          return al_and(rn_am, [&]() -> AlVal { return ((imm >= int64_t{1}) && (imm <= int64_t{6})); });
        }
      );
      const auto is_alloc_bump = al_and(rn_am, [&]() -> AlVal { return ((imm & int64_t{7}) == int64_t{0}); });
      const auto imm8 = ((imm & int64_t{7}) == int64_t{0});
      const auto is_pf = al_and(imm8, [&]() -> AlVal { return xav_a64_gc_reg_pfix_p(rn, pfix); });
      const auto is_fx = al_or(
        is_pf,
        [&]() -> AlVal {
          return ((imm == int64_t{0}) && xav_a64_gc_reg_tag_p(rn, rr));
        }
      );
      const auto s1 = [&]() -> AlVal {
        const auto s0 = xav_a64_gc_upd_gpr(
          st0,
          rd,
          (al_truthy(is_tag_alloc) || al_truthy(is_fx)),
          (al_truthy(is_tag_alloc) || ((imm == int64_t{0}) && xav_a64_gc_reg_nfx_p(rn, nfx))),
          al_truthy(is_pf),
          al_truthy(is_alloc_bump),
          nullptr,
          int64_t{0},
          int64_t{-2}
        );
        if (al_eq(op, al_sym("adds-i")) ||
          al_eq(op, al_sym("subs-i")) ||
          al_eq(op, al_sym("adds-i12")) ||
          al_eq(op, al_sym("subs-i12"))) {
          return al_put(s0, int64_t{15}, al_del(al_del(al_del(al_at_c<15>(s0), int64_t{131}), int64_t{640}), int64_t{850}));
        } else {
          return s0;
        }
      }();
      const auto is_fp_op = al_and(
        al_at_c<1>(st0),
        [&]() -> AlVal {
          return ((rd >= int64_t{0}) &&
            (rd < int64_t{31}) &&
            (al_eq(op, al_sym("add-i")) ||
              al_eq(op, al_sym("sub-i")) ||
              al_eq(op, al_sym("add-i12")) ||
              al_eq(op, al_sym("sub-i12"))));
        }
      );
      const auto [is_fp, boff] = [&]() -> std::tuple<AlVal, AlVal> {
        if (al_truthy(is_fp_op)) {
          return xav_a64_gc_fp_base(rn, st0);
        } else {
          return std::make_tuple(nullptr, int64_t{0});
        }
      }();
      if (al_truthy(is_fp)) {
        return al_put(s1, int64_t{15}, al_put(al_at_c<15>(s1), al_fx_add(rd, int64_t{64}), al_if((al_eq(op, al_sym("sub-i")) || al_eq(op, al_sym("sub-i12"))), [&]() { return al_fx_sub(boff, imm); }, [&]() { return al_fx_add(boff, imm); })));
      } else if (al_eq(op, al_sym("add-i")) &&
        (imm >= int64_t{11}) &&
        ((al_fx_sub(imm, int64_t{11}) & int64_t{7}) == int64_t{0}) &&
        (rd >= int64_t{0}) &&
        (rd < int64_t{31}) &&
        (rn >= int64_t{0}) &&
        (rn < int64_t{31}) &&
        (al_map_get_or(om, al_fx_add(int64_t{600}, rn), int64_t{0}) == int64_t{1})) {
        return al_put(s1, int64_t{15}, al_put(al_at_c<15>(s1), al_fx_add(int64_t{600}, rd), int64_t{2}));
      } else if (al_truthy(imm8) &&
        (!al_truthy(rn_am)) &&
        (rd >= int64_t{0}) &&
        (rd < int64_t{26}) &&
        (rn >= int64_t{0}) &&
        (rn < int64_t{26}) &&
        (!(al_has(om, al_fx_add(rn, int64_t{64}))))) {
        const auto orig = al_if(al_has(om, al_fx_add(rn, int64_t{256})), [&]() { return al_get(om, al_fx_add(rn, int64_t{256})); }, [&]() { return rn; });
        if ((orig >= int64_t{0}) && (orig < int64_t{26}) && (!(rd == orig))) {
          return al_put(s1, int64_t{15}, al_put(al_at_c<15>(s1), al_fx_add(rd, int64_t{256}), orig));
        } else {
          return s1;
        }
      } else {
        return s1;
      }
    }
  } else {
    return xav_a64_gc_step_gpr_alu(ins, st0);
  }
}

/// Update MV-receive cascade NZCV proof (`om[131]`: `0` after `cmp-r rmk 29`, `k` after `ccmp-i rcnt k 4 eq/gt`) on a flag-setting op.
// local
[[nodiscard]] XaiIntIntMap xav_a64_gc_mv_flag_om(std::vector<AlVal> ins, XaiIntIntMap om) {
  const auto op = al_head(ins);
  const auto mvp = al_map_get_or(om, int64_t{129}, int64_t{0});
  if (mvp == int64_t{0}) {
    if (al_has(om, int64_t{131})) {
      return al_del(om, int64_t{131});
    } else {
      return om;
    }
  } else if (al_eq(op, al_sym("cmp-r")) &&
    al_has(om, int64_t{132}) &&
    al_truthy([&]() -> AlVal {
      const auto rmk = al_get(om, int64_t{132});
      const auto a = xav_i1(ins);
      const auto b = xav_i2(ins);
      return ((al_equal(a, rmk) && al_equal(b, int64_t{29})) ||
        (al_equal(a, int64_t{29}) && al_equal(b, rmk)));
    }())) {
    return al_put(om, int64_t{131}, int64_t{0});
  } else if (al_eq(op, al_sym("ccmp-i")) &&
    al_has(om, int64_t{130}) &&
    al_has(om, int64_t{131}) &&
    al_equal(xav_i1(ins), al_get(om, int64_t{130})) &&
    al_equal(xav_i3(ins), int64_t{4}) &&
    al_truthy(fixnump(xav_i2(ins))) &&
    (xav_i2(ins) >= int64_t{1}) &&
    (xav_i2(ins) <= int64_t{7}) &&
    (al_shr(mvp, xav_i2(ins)) > int64_t{0}) &&
    al_truthy([&]() -> AlVal {
      const auto prev = al_get(om, int64_t{131});
      const auto cc = xav_i4(ins);
      return (((prev == int64_t{0}) && al_equal(cc, "eq")) ||
        ((prev >= int64_t{1}) && (xav_i2(ins) > prev) && al_equal(cc, "gt")));
    }())) {
    return al_put(om, int64_t{131}, xav_i2(ins));
  } else if (al_has(om, int64_t{131})) {
    return al_del(om, int64_t{131});
  } else {
    return om;
  }
}

/// Step one non-branch AArch64 instruction for R1-R4 GC-root value-kind tracking.
// local
[[nodiscard]] std::tuple<bool, std::vector<AlVal>, std::string> xav_a64_gc_step_inst(std::vector<AlVal> ins, std::vector<AlVal> st, int64_t meta_ngc, XaiStrSet sn, XaiStrSet ln, XaiStrIntMap lf, std::string fn_name, int64_t idx) {
  const auto op = al_head(ins);
  const auto rr = al_at_c<4>(st);
  const auto nfx = al_at_c<5>(st);
  const auto am = al_at_c<6>(st);
  const auto cs = al_at_c<9>(st);
  const auto pf = al_at_c<14>(st);
  const auto om = al_at_c<15>(st);
  const auto vn = (al_at_c<7>(st) & (xav_a64_fp_dest_mask(ins) ^ int64_t{-1}));
  const auto st0 = [&]() -> AlVal {
    if (vn == al_at_c<7>(st)) {
      return st;
    } else {
      return xav_a64_gc_mk(
        al_at_c<0>(st),
        al_truthy(al_at_c<1>(st)),
        al_at_c<2>(st),
        al_at_c<3>(st),
        rr,
        nfx,
        am,
        vn,
        al_at_c<8>(st),
        cs,
        al_at_c<10>(st),
        al_at_c<11>(st),
        al_at_c<12>(st),
        al_at_c<13>(st),
        pf,
        om
      );
    }
  }();
  if (al_eq(op, al_sym("lbl")) ||
    al_eq(op, al_sym("nop")) ||
    al_eq(op, al_sym("align32")) ||
    al_eq(op, al_sym("dmb-ish")) ||
    al_eq(op, al_sym("dmb-ishst")) ||
    al_eq(op, al_sym("yield"))) {
    return std::make_tuple(true, st0, "");
  } else if (al_eq(op, al_sym("bl")) || al_eq(op, al_sym("blr"))) {
    return xav_a64_gc_step_call(ins, st0, meta_ngc, sn, ln, lf, fn_name, idx);
  } else if (al_eq(op, al_sym("stp-pre")) &&
    al_equal(xav_i1(ins), int64_t{29}) &&
    al_equal(xav_i2(ins), int64_t{30}) &&
    al_equal(xav_i3(ins), int64_t{31})) {
    return std::make_tuple(true, xav_a64_gc_mk(
      al_fx_add(al_at_c<0>(st0), al_fx_mul(int64_t{8}, xav_i4(ins))),
      false,
      al_at_c<2>(st0),
      int64_t{-1},
      rr,
      nfx,
      am,
      vn,
      AlMap{},
      cs,
      int64_t{0},
      AlMap{},
      int64_t{0},
      int64_t{-2},
      pf,
      om
    ), "");
  } else if (al_eq(op, al_sym("ldp-post")) &&
    al_equal(xav_i1(ins), int64_t{29}) &&
    al_equal(xav_i2(ins), int64_t{30}) &&
    al_equal(xav_i3(ins), int64_t{31})) {
    return std::make_tuple(true, xav_a64_gc_mk(
      al_fx_add(al_at_c<0>(st0), al_fx_mul(int64_t{8}, xav_i4(ins))),
      false,
      int64_t{0},
      int64_t{-1},
      rr,
      nfx,
      am,
      vn,
      AlMap{},
      cs,
      int64_t{0},
      AlMap{},
      int64_t{0},
      int64_t{-2},
      pf,
      om
    ), "");
  } else if (al_eq(op, al_sym("mov-rr")) &&
    al_equal(xav_i1(ins), int64_t{29}) &&
    al_equal(xav_i2(ins), int64_t{31})) {
    return std::make_tuple(true, xav_a64_gc_mk(
      al_at_c<0>(st0),
      true,
      al_at_c<0>(st0),
      int64_t{-1},
      rr,
      nfx,
      am,
      vn,
      al_at_c<8>(st0),
      cs,
      al_at_c<10>(st0),
      al_at_c<11>(st0),
      int64_t{0},
      int64_t{-2},
      pf,
      om
    ), "");
  } else if (al_eq(op, al_sym("mov-rr")) &&
    al_equal(xav_i1(ins), int64_t{31}) &&
    al_equal(xav_i2(ins), int64_t{29})) {
    return std::make_tuple(true, xav_a64_gc_mk(
      al_at_c<2>(st0),
      al_truthy(al_at_c<1>(st0)),
      al_at_c<2>(st0),
      al_at_c<3>(st0),
      rr,
      nfx,
      am,
      vn,
      al_at_c<8>(st0),
      cs,
      al_at_c<10>(st0),
      al_at_c<11>(st0),
      int64_t{0},
      int64_t{-2},
      pf,
      om
    ), "");
  } else if (al_eq(op, al_sym("sub-i")) &&
    al_equal(xav_i1(ins), int64_t{31}) &&
    al_equal(xav_i2(ins), int64_t{31})) {
    return std::make_tuple(true, xav_a64_gc_mk(
      al_fx_sub(al_at_c<0>(st0), xav_i3(ins)),
      al_truthy(al_at_c<1>(st0)),
      al_at_c<2>(st0),
      al_at_c<3>(st0),
      rr,
      nfx,
      am,
      vn,
      al_at_c<8>(st0),
      cs,
      al_at_c<10>(st0),
      al_at_c<11>(st0),
      al_at_c<12>(st0),
      al_at_c<13>(st0),
      pf,
      om
    ), "");
  } else if (al_eq(op, al_sym("add-i")) &&
    al_equal(xav_i1(ins), int64_t{31}) &&
    al_equal(xav_i2(ins), int64_t{31})) {
    return std::make_tuple(true, xav_a64_gc_mk(
      al_fx_add(al_at_c<0>(st0), xav_i3(ins)),
      al_truthy(al_at_c<1>(st0)),
      al_at_c<2>(st0),
      al_at_c<3>(st0),
      rr,
      nfx,
      am,
      vn,
      al_at_c<8>(st0),
      cs,
      al_at_c<10>(st0),
      al_at_c<11>(st0),
      al_at_c<12>(st0),
      al_at_c<13>(st0),
      pf,
      om
    ), "");
  } else if (al_eq(op, al_sym("sub-i12")) &&
    al_equal(xav_i1(ins), int64_t{31}) &&
    al_equal(xav_i2(ins), int64_t{31})) {
    return std::make_tuple(true, xav_a64_gc_mk(
      al_fx_sub(al_at_c<0>(st0), al_shl(xav_i3(ins), int64_t{12})),
      al_truthy(al_at_c<1>(st0)),
      al_at_c<2>(st0),
      al_at_c<3>(st0),
      rr,
      nfx,
      am,
      vn,
      al_at_c<8>(st0),
      cs,
      al_at_c<10>(st0),
      al_at_c<11>(st0),
      al_at_c<12>(st0),
      al_at_c<13>(st0),
      pf,
      om
    ), "");
  } else if (al_eq(op, al_sym("add-i12")) &&
    al_equal(xav_i1(ins), int64_t{31}) &&
    al_equal(xav_i2(ins), int64_t{31})) {
    return std::make_tuple(true, xav_a64_gc_mk(
      al_fx_add(al_at_c<0>(st0), al_shl(xav_i3(ins), int64_t{12})),
      al_truthy(al_at_c<1>(st0)),
      al_at_c<2>(st0),
      al_at_c<3>(st0),
      rr,
      nfx,
      am,
      vn,
      al_at_c<8>(st0),
      cs,
      al_at_c<10>(st0),
      al_at_c<11>(st0),
      al_at_c<12>(st0),
      al_at_c<13>(st0),
      pf,
      om
    ), "");
  } else if (al_eq(op, al_sym("v-dup-gpr")) &&
    al_eq(xav_i1(ins), al_sym("d2")) &&
    al_truthy(fixnump(xav_i2(ins))) &&
    al_truthy(fixnump(xav_i3(ins))) &&
    (al_map_get_or(cs, xav_i3(ins), int64_t{-1}) == int64_t{7})) {
    return std::make_tuple(true, xav_a64_gc_mk(
      al_at_c<0>(st0),
      al_truthy(al_at_c<1>(st0)),
      al_at_c<2>(st0),
      al_at_c<3>(st0),
      rr,
      nfx,
      am,
      (vn | xav_a64_vbit(xav_i2(ins))),
      al_at_c<8>(st0),
      cs,
      al_at_c<10>(st0),
      al_at_c<11>(st0),
      al_at_c<12>(st0),
      al_at_c<13>(st0),
      pf,
      om
    ), "");
  } else if (al_eq(op, al_sym("tst-bm")) &&
    al_truthy(fixnump(xav_i1(ins))) &&
    al_equal(xav_i2(ins), int64_t{0}) &&
    al_equal(xav_i3(ins), int64_t{2})) {
    const auto rn = xav_i1(ins);
    const auto fm = al_if(((rn >= int64_t{0}) && (rn < int64_t{31})), [&]() { return (xav_bit(rn) | al_map_get_or(om, rn, int64_t{0})); }, [&]() { return int64_t{0}; });
    const auto om1 = al_del(al_del(al_del(om, int64_t{131}), int64_t{640}), int64_t{850});
    return std::make_tuple(true, xav_a64_gc_mk(
      al_at_c<0>(st0),
      al_truthy(al_at_c<1>(st0)),
      al_at_c<2>(st0),
      al_at_c<3>(st0),
      rr,
      nfx,
      am,
      vn,
      al_at_c<8>(st0),
      cs,
      al_at_c<10>(st0),
      al_at_c<11>(st0),
      fm,
      int64_t{-1},
      pf,
      om1
    ), "");
  } else if (al_eq(op, al_sym("cmp-i")) &&
    al_truthy(fixnump(xav_i1(ins))) &&
    al_equal(xav_i2(ins), int64_t{0}) &&
    al_truthy([&]() -> AlVal {
      const auto r = xav_i1(ins);
      return (((!(al_at_c<12>(st0) == int64_t{0})) && (r == al_at_c<13>(st0))) ||
        ((r >= int64_t{0}) && (r < int64_t{31}) && al_has(om, al_fx_add(int64_t{700}, r))));
    }())) {
    const auto r = xav_i1(ins);
    const auto fm = al_if(((!(al_at_c<12>(st0) == int64_t{0})) && (r == al_at_c<13>(st0))), [&]() { return al_at_c<12>(st0); }, [&]() { return al_get(om, al_fx_add(int64_t{700}, r)); });
    const auto om1 = xav_a64_gc_cmp_slot_om(
      al_del(al_del(om, int64_t{131}), int64_t{640}),
      op,
      r,
      int64_t{0}
    );
    return std::make_tuple(true, xav_a64_gc_mk(
      al_at_c<0>(st0),
      al_truthy(al_at_c<1>(st0)),
      al_at_c<2>(st0),
      al_at_c<3>(st0),
      rr,
      nfx,
      am,
      vn,
      al_at_c<8>(st0),
      cs,
      al_at_c<10>(st0),
      al_at_c<11>(st0),
      fm,
      int64_t{-1},
      pf,
      om1
    ), "");
  } else if ((al_eq(op, al_sym("cmp-i")) || al_eq(op, al_sym("cmn-i"))) &&
    al_truthy(fixnump(xav_i1(ins))) &&
    al_truthy(fixnump(xav_i2(ins))) &&
    (xav_i1(ins) >= int64_t{0}) &&
    (xav_i1(ins) < int64_t{26}) &&
    ((xav_i2(ins) & int64_t{7}) == int64_t{0})) {
    const auto om1 = xav_a64_gc_cmp_slot_om(
      xav_a64_gc_fxv_flag_om(ins, xav_a64_gc_mv_flag_om(ins, om), pf),
      op,
      xav_i1(ins),
      xav_i2(ins)
    );
    return std::make_tuple(true, xav_a64_gc_mk(
      al_at_c<0>(st0),
      al_truthy(al_at_c<1>(st0)),
      al_at_c<2>(st0),
      al_at_c<3>(st0),
      rr,
      nfx,
      am,
      vn,
      al_at_c<8>(st0),
      cs,
      al_at_c<10>(st0),
      al_at_c<11>(st0),
      xav_bit(xav_i1(ins)),
      int64_t{-1},
      pf,
      om1
    ), "");
  } else if (al_eq(op, al_sym("ccmp-i")) &&
    (!(al_at_c<12>(st0) == int64_t{0})) &&
    al_truthy(fixnump(xav_i3(ins))) &&
    (xav_i3(ins) >= int64_t{0}) &&
    (xav_i3(ins) <= int64_t{15}) &&
    al_is_str(xav_i4(ins)) &&
    al_truthy([&]() -> AlVal {
      const auto ci = al_at_c<13>(st0);
      const auto cc = xav_i4(ins);
      return (((ci == int64_t{-1}) && (al_equal(cc, "eq") || al_equal(cc, "e"))) ||
        ((ci <= int64_t{-4}) &&
          (ci >= int64_t{-19}) &&
          (xav_a64_nzcv_cc_eval(cc, al_fx_sub(int64_t{-4}, ci)) == int64_t{0})));
    }())) {
    const auto om1 = al_del(al_del(xav_a64_gc_mv_flag_om(ins, om), int64_t{640}), int64_t{850});
    return std::make_tuple(true, xav_a64_gc_mk(
      al_at_c<0>(st0),
      al_truthy(al_at_c<1>(st0)),
      al_at_c<2>(st0),
      al_at_c<3>(st0),
      rr,
      nfx,
      am,
      vn,
      al_at_c<8>(st0),
      cs,
      al_at_c<10>(st0),
      al_at_c<11>(st0),
      al_at_c<12>(st0),
      al_fx_sub(int64_t{-4}, xav_i3(ins)),
      pf,
      om1
    ), "");
  } else if (al_eq(op, al_sym("ccmp-i")) &&
    al_truthy(fixnump(xav_i1(ins))) &&
    al_equal(xav_i2(ins), int64_t{0}) &&
    al_truthy(fixnump(xav_i3(ins))) &&
    ((xav_i3(ins) & int64_t{4}) == int64_t{0}) &&
    (xav_i1(ins) >= int64_t{0}) &&
    (xav_i1(ins) < int64_t{31}) &&
    al_has(om, al_fx_add(int64_t{700}, xav_i1(ins)))) {
    const auto om1 = al_del(al_del(xav_a64_gc_mv_flag_om(ins, om), int64_t{640}), int64_t{850});
    return std::make_tuple(true, xav_a64_gc_mk(
      al_at_c<0>(st0),
      al_truthy(al_at_c<1>(st0)),
      al_at_c<2>(st0),
      al_at_c<3>(st0),
      rr,
      nfx,
      am,
      vn,
      al_at_c<8>(st0),
      cs,
      al_at_c<10>(st0),
      al_at_c<11>(st0),
      al_narrow<int64_t>(al_get(om, al_fx_add(int64_t{700}, xav_i1(ins)))),
      int64_t{-1},
      pf,
      om1
    ), "");
  } else if (al_truthy([&]() -> AlVal {
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("cmp-i")) || al_equal(xar_case_k, al_sym("cmp-i12")) || al_equal(xar_case_k, al_sym("cmp-r")) || al_equal(xar_case_k, al_sym("cmp-sp")) || al_equal(xar_case_k, al_sym("cmp-r-asr63")) || al_equal(xar_case_k, al_sym("cmp-r-lsl")) || al_equal(xar_case_k, al_sym("cmp-r-lsr")) || al_equal(xar_case_k, al_sym("cmp-r-asr")) || al_equal(xar_case_k, al_sym("cmn-i")) || al_equal(xar_case_k, al_sym("cmn-i12")) || al_equal(xar_case_k, al_sym("ccmp-i")) || al_equal(xar_case_k, al_sym("tst-bm")) || al_equal(xar_case_k, al_sym("tst-bm0")) || al_equal(xar_case_k, al_sym("tst-r")) || al_equal(xar_case_k, al_sym("tst-r-lsl")) || al_equal(xar_case_k, al_sym("tst-r-lsr")) || al_equal(xar_case_k, al_sym("tst-r-asr")) || al_equal(xar_case_k, al_sym("fcmp-d")) || al_equal(xar_case_k, al_sym("fcmp-s")) || al_equal(xar_case_k, al_sym("fcmp-dd"))) {
      return true;
    } else {
      return nullptr;
    }
  }())) {
    const auto om1 = xav_a64_gc_cmp_slot_om(
      xav_a64_gc_fxv_flag_om(ins, xav_a64_gc_mv_flag_om(ins, om), pf),
      op,
      xav_i1(ins),
      xav_i2(ins)
    );
    return std::make_tuple(true, xav_a64_gc_mk(
      al_at_c<0>(st0),
      al_truthy(al_at_c<1>(st0)),
      al_at_c<2>(st0),
      al_at_c<3>(st0),
      rr,
      nfx,
      am,
      vn,
      al_at_c<8>(st0),
      cs,
      al_at_c<10>(st0),
      al_at_c<11>(st0),
      al_if((al_at_c<13>(st0) >= int64_t{0}), [&]() { return al_at_c<12>(st0); }, [&]() { return int64_t{0}; }),
      al_if((al_at_c<13>(st0) >= int64_t{0}), [&]() { return al_at_c<13>(st0); }, [&]() { return int64_t{-2}; }),
      pf,
      om1
    ), "");
  } else if (xav_a64_gc_store_p(ins)) {
    const auto [_is_st, base, lo, hi] = xav_a64_store_span(ins);
    const auto [is_fp, boff] = xav_a64_gc_fp_base(base, st0);
    if (al_truthy(is_fp)) {
      return xav_a64_gc_step_stk_store(
        ins,
        st0,
        base,
        al_fx_add(boff, lo),
        al_fx_add(boff, hi),
        fn_name,
        idx
      );
    } else {
      const auto om1 = al_if((base == int64_t{28}), [&]() { return om; }, [&]() { return xav_a64_gc_orrm_kill_all_stk(al_map_keys(om), om); });
      const auto om2 = [&]() -> AlVal {
        if ((base == int64_t{28}) &&
          (lo < int64_t{928}) &&
          (hi > int64_t{512}) &&
          al_has(om1, int64_t{128})) {
          return al_del(om1, int64_t{128});
        } else {
          return om1;
        }
      }();
      const auto om3 = [&]() -> AlVal {
        if ((base == int64_t{28}) &&
          (lo < int64_t{232}) &&
          (hi > int64_t{216}) &&
          al_has(om2, int64_t{129})) {
          return al_del(om2, int64_t{129});
        } else {
          return om2;
        }
      }();
      return std::make_tuple(true, al_put(st0, int64_t{15}, om3), "");
    }
  } else if (al_eq(op, al_sym("adr-ldr-x")) &&
    al_truthy(fixnump(xav_i1(ins))) &&
    al_is_str(xav_i2(ins)) &&
    (!((al_map_get_or(lf, xav_i2(ins), int64_t{0}) & int64_t{256}) == int64_t{0}))) {
    const auto rd = xav_i1(ins);
    const auto s1 = xav_a64_gc_upd_gpr(st0, rd, true, false, false, false, nullptr, int64_t{0}, int64_t{-2});
    return std::make_tuple(true, al_if(((rd >= int64_t{0}) && (rd < int64_t{31})), [&]() { return al_put(s1, int64_t{15}, al_put(al_at_c<15>(s1), al_fx_add(int64_t{600}, rd), int64_t{1})); }, [&]() { return s1; }), "");
  } else {
    return std::make_tuple(true, xav_a64_gc_step_gpr(ins, st0), "");
  }
}

/// Delete all keys in `ks` whose bit is set in `wm` from constant map `cs`.
// local
[[nodiscard]] XaiIntIntMap xav_a64_gc_del_mask(std::vector<AlVal> ks, XaiIntIntMap cs, int64_t wm) {
  if (al_list_empty(ks)) {
    return cs;
  } else {
    const auto k = al_head(ks);
    return xav_a64_gc_del_mask(
      al_tail(ks),
      al_if(((k >= int64_t{0}) && (k < int64_t{31}) && (!((wm & xav_bit(k)) == int64_t{0}))), [&]() { return al_del(cs, k); }, [&]() { return cs; }),
      wm
    );
  }
}

/// Step instructions `[i, lim)` of one basic block for R1-R4 GC-root verification.
// local
[[nodiscard]] std::tuple<bool, std::vector<AlVal>, std::string, bool> xav_a64_gc_step_blk(std::vector<AlVal> imap, int64_t i, int64_t lim, std::vector<AlVal> st, int64_t meta_ngc, XaiStrSet sn, XaiStrSet ln, XaiStrIntMap lf, std::string fn_name) {
  if (i >= lim) {
    return std::make_tuple(true, st, "", false);
  } else {
    const auto ins = al_at(imap, i);
    const auto op = al_head(ins);
    const auto next_brk = ((al_fx_add(i, int64_t{1}) < lim) &&
      al_eq(al_head(al_at(imap, al_fx_add(i, int64_t{1}))), al_sym("brk")));
    if (al_eq(op, al_sym("brk"))) {
      return std::make_tuple(true, st, "", true);
    } else if (al_eq(op, al_sym("bl")) &&
      al_is_str(xav_i1(ins)) &&
      al_truthy(xav_a64_trap_lbl_p(xav_i1(ins))) &&
      al_truthy(next_brk)) {
      return std::make_tuple(true, st, "", true);
    } else {
      const auto [ok, nst, msg] = xav_a64_gc_step_inst(ins, st, meta_ngc, sn, ln, lf, fn_name, i);
      if (!al_truthy(ok)) {
        return std::make_tuple(false, nst, msg, false);
      } else {
        return xav_a64_gc_step_blk(
          imap,
          al_fx_add(i, int64_t{1}),
          lim,
          nst,
          meta_ngc,
          sn,
          ln,
          lf,
          fn_name
        );
      }
    }
  }
}

/// Refine `st` on a `cbz`-taken / `cbnz`-fallthrough edge: GPR `r` is proven equal to `0` (fixnum 0 = tagged + pfix).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_gc_refine_zero(std::vector<AlVal> st, int64_t r) {
  if ((r < int64_t{0}) || (r >= int64_t{31})) {
    return st;
  } else {
    return xav_a64_gc_mk(
      al_at_c<0>(st),
      al_truthy(al_at_c<1>(st)),
      al_at_c<2>(st),
      al_at_c<3>(st),
      xav_a64_gc_bset(al_at_c<4>(st), r, false),
      xav_a64_gc_bset(al_at_c<5>(st), r, false),
      xav_a64_gc_bset(al_at_c<6>(st), r, false),
      al_at_c<7>(st),
      al_at_c<8>(st),
      al_put(al_at_c<9>(st), r, int64_t{0}),
      al_at_c<10>(st),
      al_at_c<11>(st),
      al_at_c<12>(st),
      al_at_c<13>(st),
      xav_a64_gc_bset(al_at_c<14>(st), r, true),
      al_at_c<15>(st)
    );
  }
}

/// Expand fixnum-proven bitmask `rm` across live exact register copies (`om[256+rd] == rs` implies `reg[rd] == reg[rs]`).
// local
[[nodiscard]] int64_t xav_a64_gc_expand_copies(std::vector<AlVal> ks, XaiIntIntMap om, int64_t rm, int64_t acc) {
  if (al_list_empty(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    if ((k >= int64_t{256}) && (k < int64_t{287})) {
      const auto rd = al_fx_sub(k, int64_t{256});
      const auto rs = al_get(om, k);
      const auto bd = xav_bit(rd);
      const auto bs = xav_bit(rs);
      const auto hit = ((!((rm & bd) == int64_t{0})) || (!((rm & bs) == int64_t{0})));
      return xav_a64_gc_expand_copies(
        al_tail(ks),
        om,
        rm,
        al_if(al_truthy(hit), [&]() { return (acc | (bd | bs)); }, [&]() { return acc; })
      );
    } else {
      return xav_a64_gc_expand_copies(al_tail(ks), om, rm, acc);
    }
  }
}

/// Upgrade tagged stack slots aliased to a newly proven-fixnum register (`om[512+r] == off`) to slot kind `3` (`pfix`).
// local
[[nodiscard]] XaiIntIntMap xav_a64_gc_refine_fx_slots(std::vector<AlVal> ks, XaiIntIntMap om, int64_t okm, XaiIntIntMap sl) {
  if (al_list_empty(ks)) {
    return sl;
  } else {
    const auto k = al_head(ks);
    if ((k >= int64_t{512}) &&
      (k < int64_t{543}) &&
      (!((okm & xav_bit(al_fx_sub(k, int64_t{512}))) == int64_t{0}))) {
      const auto w = al_get(om, k);
      const auto sk = al_map_get_or(sl, w, int64_t{2});
      return xav_a64_gc_refine_fx_slots(
        al_tail(ks),
        om,
        okm,
        al_if((sk == int64_t{1}), [&]() { return al_put(sl, w, int64_t{3}); }, [&]() { return sl; })
      );
    } else {
      return xav_a64_gc_refine_fx_slots(al_tail(ks), om, okm, sl);
    }
  }
}

/// Refine `st` on a fixnum-guard edge (every GPR in bitmask `rm`, its live reg copies, and aliased tagged stack slots).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_gc_refine_fx(std::vector<AlVal> st, int64_t rm) {
  const auto om = al_at_c<15>(st);
  const auto ks = al_map_keys(om);
  const auto rm1 = xav_a64_gc_expand_copies(ks, om, rm, rm);
  const auto rm2 = xav_a64_gc_expand_copies(ks, om, rm1, rm1);
  const auto okm = (rm2 & ((al_at_c<6>(st) | int64_t{2080374784}) ^ int64_t{-1}));
  if (okm == int64_t{0}) {
    return st;
  } else {
    return xav_a64_gc_mk(
      al_at_c<0>(st),
      al_truthy(al_at_c<1>(st)),
      al_at_c<2>(st),
      al_at_c<3>(st),
      (al_at_c<4>(st) & (okm ^ int64_t{-1})),
      (al_at_c<5>(st) & (okm ^ int64_t{-1})),
      al_at_c<6>(st),
      al_at_c<7>(st),
      xav_a64_gc_refine_fx_slots(ks, om, okm, al_at_c<8>(st)),
      al_at_c<9>(st),
      al_at_c<10>(st),
      al_at_c<11>(st),
      al_if((al_at_c<13>(st) >= int64_t{0}), [&]() { return al_at_c<12>(st); }, [&]() { return int64_t{0}; }),
      al_if((al_at_c<13>(st) >= int64_t{0}), [&]() { return al_at_c<13>(st); }, [&]() { return int64_t{-2}; }),
      (al_at_c<14>(st) | okm),
      om
    );
  }
}

/// Enqueue successor edge `(tgt-blk . edge-st)` into worklist `(wl . in-map)`.
// local
[[nodiscard]] std::tuple<std::vector<AlVal>, AlMap> xav_a64_gc_push(int64_t bi, std::vector<AlVal> st, std::vector<AlVal> wl, AlMap in_m) {
  if (!(al_has(in_m, bi))) {
    return std::make_tuple(al_cons(bi, wl), al_put(in_m, bi, st));
  } else {
    const auto old = al_get(in_m, bi);
    const auto mrg = xav_a64_gc_merge(old, st);
    if (xav_a64_gc_st_eq_p(old, mrg)) {
      return std::make_tuple(wl, in_m);
    } else {
      return std::make_tuple(al_cons(bi, wl), al_put(in_m, bi, mrg));
    }
  }
}

/// Look up jump table `tlbl` in `jtbls` (`((jtbl-lbl . targets) ...)`), returning its target list or nil.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_gc_find_jtbl(std::vector<AlVal> jtbls, std::string tlbl) {
  if (al_list_empty(jtbls)) {
    return {};
  } else if (al_is_pair(al_head(jtbls)) && al_equal(al_head(al_head(jtbls)), tlbl)) {
    return al_tail(al_head(jtbls));
  } else {
    return xav_a64_gc_find_jtbl(al_tail(jtbls), tlbl);
  }
}

/// Enqueue all local jump-table target blocks of `jtbls` (`((jtbl-lbl . targets) ...)`) from `st`.
// local
[[nodiscard]] std::tuple<std::vector<AlVal>, AlMap> xav_a64_gc_push_jtbls(std::vector<AlVal> jtbls, std::vector<AlVal> st, XaiStrIntMap l2b, std::vector<AlVal> wl, AlMap in_m) {
  if (al_list_empty(jtbls)) {
    return std::make_tuple(wl, in_m);
  } else {
    const auto ent = al_head(jtbls);
    if (al_is_pair(ent) && al_is_pair(al_tail(ent))) {
      const auto [w1, m1] = xav_a64_gc_push_lbls(al_tail(ent), st, l2b, wl, in_m);
      return xav_a64_gc_push_jtbls(al_tail(jtbls), st, l2b, w1, m1);
    } else {
      return xav_a64_gc_push_jtbls(al_tail(jtbls), st, l2b, wl, in_m);
    }
  }
}

/// Enqueue each label in `lbls` present in `l2b`.
// local
[[nodiscard]] std::tuple<std::vector<AlVal>, AlMap> xav_a64_gc_push_lbls(std::vector<AlVal> lbls, std::vector<AlVal> st, XaiStrIntMap l2b, std::vector<AlVal> wl, AlMap in_m) {
  if (al_list_empty(lbls)) {
    return std::make_tuple(wl, in_m);
  } else {
    const auto bi = al_map_get_or(l2b, xav_lbl_key(al_head(lbls)), int64_t{-1});
    if (bi >= int64_t{0}) {
      const auto [w1, m1] = xav_a64_gc_push(bi, st, wl, in_m);
      return xav_a64_gc_push_lbls(al_tail(lbls), st, l2b, w1, m1);
    } else {
      return xav_a64_gc_push_lbls(al_tail(lbls), st, l2b, wl, in_m);
    }
  }
}

/// Refine `st1` on a `cbz`-taken / `cbnz`-fallthrough edge for register `br` (zero + GPR/stack-slot tag-test).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_gc_refine_cbz(std::vector<AlVal> st1, auto br, int64_t cfxm, int64_t cinv) {
  if (!al_truthy(fixnump(br))) {
    return st1;
  } else {
    const auto s0 = xav_a64_gc_refine_zero(st1, al_narrow<int64_t>(br));
    const auto tfm = [&]() -> AlVal {
      if ((cinv >= int64_t{0}) && (br == cinv) && (!(cfxm == int64_t{0}))) {
        return cfxm;
      } else if ((br >= int64_t{0}) && (br < int64_t{31})) {
        return al_map_get_or(al_at_c<15>(st1), al_fx_add(int64_t{700}, br), int64_t{0});
      } else {
        return int64_t{0};
      }
    }();
    const auto s1 = al_if((!(tfm == int64_t{0})), [&]() { return xav_a64_gc_refine_fx(s0, tfm); }, [&]() { return s0; });
    if ((br >= int64_t{0}) &&
      (br < int64_t{31}) &&
      al_has(al_at_c<15>(s1), al_fx_add(int64_t{800}, br))) {
      return xav_a64_gc_refine_slot_pfix(s1, al_get(al_at_c<15>(s1), al_fx_add(int64_t{800}, br)));
    } else {
      return s1;
    }
  }
}

/// Worklist CFG fixpoint for AArch64 GC-root value-kind R1-R4 verification on one function.
// local
[[nodiscard]] std::tuple<bool, std::string> xav_a64_gc_wl(std::vector<AlVal> wl, AlMap in_m, std::vector<AlVal> bmap, std::vector<AlVal> imap, XaiStrIntMap l2b, std::vector<AlVal> jtbls, int64_t meta_ngc, XaiStrSet sn, XaiStrSet ln, XaiStrIntMap lf, std::string fn_name, int64_t steps, int64_t lim) {
  if (al_list_empty(wl)) {
    return std::make_tuple(true, "OK");
  } else if (steps >= lim) {
    return std::make_tuple(false, al_cat(fn_name, ": AArch64 R1-R4 GC-root verifier worklist limit exceeded"));
  } else {
    const auto bi = al_head(wl);
    const auto rest = al_tail(wl);
    const auto st = al_get(in_m, bi);
    const auto br = al_at(bmap, bi);
    const auto s = al_head(br);
    const auto e = al_tail(br);
    const auto last_i = al_fx_sub(e, int64_t{1});
    const auto last_ins = al_if((last_i >= s), [&]() { return al_at(imap, last_i); }, [&]() { return nullptr; });
    const auto top = al_if(al_is_pair(last_ins), [&]() { return al_head(last_ins); }, [&]() { return nullptr; });
    const auto is_term = [&]() -> AlVal {
      const auto xar_case_k = top;
      if (al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbnz")) || al_equal(xar_case_k, al_sym("ret")) || al_equal(xar_case_k, al_sym("br")) || al_equal(xar_case_k, al_sym("brk"))) {
        return true;
      } else {
        return nullptr;
      }
    }();
    const auto body_end = al_if(al_truthy(is_term), [&]() { return last_i; }, [&]() { return e; });
    const auto [ok, st1, msg, dead] = xav_a64_gc_step_blk(imap, s, body_end, st, meta_ngc, sn, ln, lf, fn_name);
    if (!al_truthy(ok)) {
      return std::make_tuple(false, msg);
    } else if (al_truthy(dead)) {
      return xav_a64_gc_wl(
        rest,
        in_m,
        bmap,
        imap,
        l2b,
        jtbls,
        meta_ngc,
        sn,
        ln,
        lf,
        fn_name,
        al_fx_add(steps, int64_t{1}),
        lim
      );
    } else if (!al_truthy(is_term)) {
      if (al_fx_add(bi, int64_t{1}) < al_len(bmap)) {
        const auto [w1, m1] = xav_a64_gc_push(al_fx_add(bi, int64_t{1}), st1, rest, in_m);
        return xav_a64_gc_wl(
          w1,
          m1,
          bmap,
          imap,
          l2b,
          jtbls,
          meta_ngc,
          sn,
          ln,
          lf,
          fn_name,
          al_fx_add(steps, int64_t{1}),
          lim
        );
      } else {
        return xav_a64_gc_wl(
          rest,
          in_m,
          bmap,
          imap,
          l2b,
          jtbls,
          meta_ngc,
          sn,
          ln,
          lf,
          fn_name,
          al_fx_add(steps, int64_t{1}),
          lim
        );
      }
    } else if (al_eq(top, al_sym("ret")) || al_eq(top, al_sym("brk"))) {
      return xav_a64_gc_wl(
        rest,
        in_m,
        bmap,
        imap,
        l2b,
        jtbls,
        meta_ngc,
        sn,
        ln,
        lf,
        fn_name,
        al_fx_add(steps, int64_t{1}),
        lim
      );
    } else if (al_eq(top, al_sym("br"))) {
      const auto [is_jt, tlbl, _jr] = xav_a64_match_jtbl_br(imap, s, last_i, xav_i1(last_ins));
      const auto tgts = al_if((al_truthy(is_jt) && al_is_str(tlbl)), [&]() { return xav_a64_gc_find_jtbl(jtbls, tlbl); }, [&]() { return nullptr; });
      const auto [w1, m1] = [&]() -> std::tuple<AlVal, AlVal> {
        if (al_is_pair(tgts)) {
          return xav_a64_gc_push_lbls(tgts, st1, l2b, rest, in_m);
        } else {
          return xav_a64_gc_push_jtbls(jtbls, st1, l2b, rest, in_m);
        }
      }();
      return xav_a64_gc_wl(
        w1,
        m1,
        bmap,
        imap,
        l2b,
        jtbls,
        meta_ngc,
        sn,
        ln,
        lf,
        fn_name,
        al_fx_add(steps, int64_t{1}),
        lim
      );
    } else if (al_eq(top, al_sym("b"))) {
      const auto ti = al_map_get_or(l2b, xav_lbl_key(xav_i1(last_ins)), int64_t{-1});
      if (ti >= int64_t{0}) {
        const auto [w1, m1] = xav_a64_gc_push(ti, st1, rest, in_m);
        return xav_a64_gc_wl(
          w1,
          m1,
          bmap,
          imap,
          l2b,
          jtbls,
          meta_ngc,
          sn,
          ln,
          lf,
          fn_name,
          al_fx_add(steps, int64_t{1}),
          lim
        );
      } else {
        return xav_a64_gc_wl(
          rest,
          in_m,
          bmap,
          imap,
          l2b,
          jtbls,
          meta_ngc,
          sn,
          ln,
          lf,
          fn_name,
          al_fx_add(steps, int64_t{1}),
          lim
        );
      }
    } else {
      const auto tgt = al_if((al_eq(top, al_sym("tbz")) || al_eq(top, al_sym("tbnz"))), [&]() { return xav_i3(last_ins); }, [&]() { return xav_i2(last_ins); });
      const auto ti = al_map_get_or(l2b, xav_lbl_key(tgt), int64_t{-1});
      const auto cfxm = al_at_c<12>(st1);
      const auto cinv = al_at_c<13>(st1);
      const auto cc = al_if(al_eq(top, al_sym("bcond")), [&]() { return xav_i1(last_ins); }, [&]() { return ""; });
      const auto eq_p = (al_equal(cc, "eq") || al_equal(cc, "e"));
      const auto ne_p = al_equal(cc, "ne");
      const auto cc_ev = [&]() -> AlVal {
        if (al_eq(top, al_sym("bcond")) &&
          (cinv <= int64_t{-4}) &&
          (cinv >= int64_t{-19}) &&
          (!(cfxm == int64_t{0}))) {
          return xav_a64_nzcv_cc_eval(cc, al_fx_sub(int64_t{-4}, cinv));
        } else {
          return int64_t{-1};
        }
      }();
      const auto st_t = xav_a64_gc_bcond_slot_pfix(
        xav_a64_gc_fxv_bcond(
          [&]() -> AlVal {
            if (al_eq(top, al_sym("bcond")) &&
              al_truthy(eq_p) &&
              (cinv == int64_t{-1}) &&
              (!(cfxm == int64_t{0}))) {
              return xav_a64_gc_refine_fx(st1, cfxm);
            } else if (cc_ev == int64_t{0}) {
              return xav_a64_gc_refine_fx(st1, cfxm);
            } else if (al_eq(top, al_sym("cbz"))) {
              return xav_a64_gc_refine_cbz(st1, xav_i1(last_ins), cfxm, cinv);
            } else if (al_eq(top, al_sym("cbnz")) &&
              al_truthy(fixnump(xav_i1(last_ins))) &&
              (xav_i1(last_ins) >= int64_t{0}) &&
              (xav_i1(last_ins) < int64_t{31}) &&
              al_has(al_at_c<15>(st1), al_fx_add(int64_t{750}, xav_i1(last_ins)))) {
              return xav_a64_gc_refine_fx(
                st1,
                al_narrow<int64_t>(al_get(al_at_c<15>(st1), al_fx_add(int64_t{750}, xav_i1(last_ins))))
              );
            } else {
              return st1;
            }
          }(),
          cc,
          true
        ),
        top,
        eq_p
      );
      const auto st_f = xav_a64_gc_bcond_slot_pfix(
        xav_a64_gc_fxv_bcond(
          [&]() -> AlVal {
            if (al_eq(top, al_sym("bcond")) &&
              al_truthy(ne_p) &&
              (cinv == int64_t{-1}) &&
              (!(cfxm == int64_t{0}))) {
              return xav_a64_gc_refine_fx(st1, cfxm);
            } else if (cc_ev == int64_t{1}) {
              return xav_a64_gc_refine_fx(st1, cfxm);
            } else if (al_eq(top, al_sym("cbnz"))) {
              return xav_a64_gc_refine_cbz(st1, xav_i1(last_ins), cfxm, cinv);
            } else if (al_eq(top, al_sym("cbz")) &&
              al_truthy(fixnump(xav_i1(last_ins))) &&
              (xav_i1(last_ins) >= int64_t{0}) &&
              (xav_i1(last_ins) < int64_t{31}) &&
              al_has(al_at_c<15>(st1), al_fx_add(int64_t{750}, xav_i1(last_ins)))) {
              return xav_a64_gc_refine_fx(
                st1,
                al_narrow<int64_t>(al_get(al_at_c<15>(st1), al_fx_add(int64_t{750}, xav_i1(last_ins))))
              );
            } else {
              return st1;
            }
          }(),
          cc,
          nullptr
        ),
        top,
        ne_p
      );
      const auto [w1, m1] = [&]() -> std::tuple<AlVal, AlVal> {
        if (ti >= int64_t{0}) {
          return xav_a64_gc_push(ti, st_t, rest, in_m);
        } else {
          return std::make_tuple(rest, in_m);
        }
      }();
      const auto [w2, m2] = [&]() -> std::tuple<AlVal, AlVal> {
        if (al_fx_add(bi, int64_t{1}) < al_len(bmap)) {
          return xav_a64_gc_push(al_fx_add(bi, int64_t{1}), st_f, w1, m1);
        } else {
          return std::make_tuple(w1, m1);
        }
      }();
      return xav_a64_gc_wl(
        w2,
        m2,
        bmap,
        imap,
        l2b,
        jtbls,
        meta_ngc,
        sn,
        ln,
        lf,
        fn_name,
        al_fx_add(steps, int64_t{1}),
        lim
      );
    }
  }
}

/// Verify R1-R4 GC-root value-kind invariants on one AArch64 MIR function entry `fent`.
// local
[[nodiscard]] std::tuple<bool, std::string> xav_a64_gc_verify_fn(std::vector<AlVal> fent, auto lmod, auto cfg, XaiStrSet sn, XaiStrSet ln, XaiStrIntMap lf) {
  const auto fn_name = al_nth(int64_t{0}, fent);
  const auto meta_ngc = al_nth(int64_t{1}, fent);
  const auto insts = al_nth(int64_t{4}, fent);
  const auto jtbls = al_if((xav_list_len(fent) >= int64_t{6}), [&]() { return al_nth(int64_t{5}, fent); }, [&]() { return nullptr; });
  const auto imap = al_if(al_is_pair(cfg), [&]() { return al_nth(int64_t{0}, cfg); }, [&]() { return al_vec_from_list(insts); });
  const auto ix = [&]() -> AlVal {
    if (al_is_pair(cfg)) {
      return nullptr;
    } else {
      return xav_a64_index_loop(
        insts,
        int64_t{0},
        int64_t{0},
        int64_t{0},
        nullptr,
        nullptr,
        AlMap{},
        AlMap{}
      );
    }
  }();
  const auto bmap = al_if(al_is_pair(cfg), [&]() { return al_nth(int64_t{1}, cfg); }, [&]() { return al_vec_from_list(al_nth(int64_t{0}, ix)); });
  const auto l2b = al_if(al_is_pair(cfg), [&]() { return al_nth(int64_t{3}, cfg); }, [&]() { return al_nth(int64_t{1}, ix); });
  const auto nb = al_len(bmap);
  const auto [epfix, expfix] = xav_a64_gc_entry_pfix(fent, lmod);
  return xav_a64_gc_wl(
    std::vector<AlVal>{int64_t{0}},
    al_put(AlMap{}, int64_t{0}, xav_a64_gc_entry_st(epfix, expfix)),
    bmap,
    imap,
    l2b,
    jtbls,
    meta_ngc,
    sn,
    ln,
    lf,
    fn_name,
    int64_t{0},
    al_fx_add(int64_t{256}, al_fx_mul(nb, int64_t{32}))
  );
}

/// Verify R1-R4 GC-root value-kind invariants across all AArch64 MIR functions in `mir-fns`.
[[nodiscard]] std::tuple<bool, std::string> xav_a64_gc_r14_verify_mod(std::vector<AlVal> mir_fns, auto lmod, AlMap cfgm, XaiStrSet strict_noalloc) {
  const auto ln = xav_a64_gc_local_nogc(mir_fns, cfgm, strict_noalloc);
  const auto lf = xav_a64_gc_add_fixvecs(mir_fns, lmod, xav_a64_gc_local_fixret(mir_fns, lmod));
  return xav_a64_gc_verify_mod_loop(mir_fns, lmod, cfgm, strict_noalloc, ln, lf);
}

/// Loop verifying every function in `fents` under `xav-a64-gc-verify-fn`.
// local
[[nodiscard]] std::tuple<bool, std::string> xav_a64_gc_verify_mod_loop(std::vector<AlVal> fents, auto lmod, AlMap cfgm, XaiStrSet sn, XaiStrSet ln, XaiStrIntMap lf) {
  if (al_list_empty(fents)) {
    return std::make_tuple(true, "OK");
  } else {
    const auto fe = al_head(fents);
    const auto nm = al_if((al_is_pair(fe) && al_is_str(al_nth(int64_t{0}, fe))), [&]() { return al_nth(int64_t{0}, fe); }, [&]() { return ""; });
    const auto [ok, msg] = xav_a64_gc_verify_fn(fe, lmod, al_map_get_or(cfgm, nm, nullptr), sn, ln, lf);
    if (!al_truthy(ok)) {
      return std::make_tuple(false, msg);
    } else {
      return xav_a64_gc_verify_mod_loop(al_tail(fents), lmod, cfgm, sn, ln, lf);
    }
  }
}

