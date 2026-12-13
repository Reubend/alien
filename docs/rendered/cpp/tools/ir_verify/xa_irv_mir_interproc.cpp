// [Alien pure view (cpp) | 226 fns, 0 structs | 0 effectful]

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
template <typename C> inline auto al_vec_from_list(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<D, std::string>) return xs;
  else { (void)xs; return std::vector<AlVal>{}; }
}
inline std::vector<int64_t> al_i64_vec_make(int64_t n, int64_t v) { return std::vector<int64_t>(static_cast<std::size_t>(n > 0 ? n : 0), v); }
inline std::vector<AlVal> al_vec_make(int64_t n, AlVal v) { return std::vector<AlVal>(static_cast<std::size_t>(n > 0 ? n : 0), std::move(v)); }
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

[[nodiscard]] int64_t xav_amir_clo_tgt_scan(XaiInstVec imap, int64_t i, int64_t rem, int64_t treg);
[[nodiscard]] int64_t xav_amir_clo_chk_scan(XaiInstVec imap, int64_t i, int64_t rem, int64_t nx, int64_t clo, int64_t px, int64_t pk);
[[nodiscard]] int64_t xav_amir_clo_slot_scan(XaiInstVec imap, int64_t i, int64_t rem, int64_t off, int64_t px, int64_t pk);
[[nodiscard]] AlVal xav_amir_tsv_mop(int64_t op, int64_t k, std::vector<AlVal> ins);
[[nodiscard]] bool xav_amir_tsv_exit_p(std::vector<AlVal> ins, XaiStrIntMap lmap);
[[nodiscard]] std::tuple<bool, XaiIntSet, int64_t> xav_amir_tsv_dead_xfer(XaiInstVec imap, int64_t n, XaiStrIntMap lmap, int64_t rb, int64_t rret, int64_t i, std::vector<AlVal> ins, int64_t op, XaiIntSet seen, int64_t fuel);
[[nodiscard]] AlVal xav_amir_blk_arg_xfer(XaiInstVec imap, std::vector<AlVal> ins, int64_t idx, int64_t end, XaiStrIntMap l2b, bool is_jtbl, bool trap_succ, bool entry_p, int64_t ngc, int64_t used, int64_t defd, std::vector<AlVal> callees, int64_t avail);
[[nodiscard]] AlVal xav_amir_blk_arg_plain(XaiInstVec imap, std::vector<AlVal> ins, int64_t op, int64_t idx, int64_t end, XaiStrIntMap l2b, bool is_jtbl, bool trap_succ, bool entry_p, int64_t ngc, int64_t used, int64_t defd, std::vector<AlVal> callees, int64_t avail);
[[nodiscard]] bool xav_amir_has_blk_p(XaiIntList succs, int64_t k);
[[nodiscard]] bool xav_amir_succs_after_p(XaiIntList succs, int64_t b);
[[nodiscard]] std::vector<int64_t> xav_amir_fn_liveness_pass(int64_t b, int64_t nb, std::vector<AlVal> bsum, XaiStrIntMap masks, std::vector<int64_t> lin);
[[nodiscard]] int64_t xav_amir_fn_liveness_fix(int64_t nb, std::vector<AlVal> bsum, XaiStrIntMap masks, std::vector<int64_t> lin, int64_t steps);
[[nodiscard]] std::vector<AlVal> xav_amir_cs_tgts(std::vector<AlVal> cs, auto acc);
[[nodiscard]] AlMap xav_env_rev_tgts(std::vector<AlVal> ts, auto fn, XaiStrSet nset, AlMap rev);
[[nodiscard]] std::tuple<XaiStrSet, std::vector<AlVal>> xav_env_ground_tgts(std::vector<AlVal> ts, XaiStrSet g, std::vector<AlVal> wl);
[[nodiscard]] std::vector<AlVal> xav_amir_sclo_refs(std::vector<AlVal> xrefs, std::vector<AlVal> acc);
[[nodiscard]] XaiStrIntMap xav_amir_env_extents(std::vector<AlVal> fents, XaiStrSet readers, AlMap icache, XaiStrIntMap masks, XaiStrIntMap acc);
[[nodiscard]] int64_t xav_a64_hi_bit(int64_t m, int64_t b);
[[nodiscard]] bool xav_amir_fn_same_unit_p(std::string lbl);
[[nodiscard]] bool xav_a64_env_fn_p(auto lbl, XaiStrSet env);
[[nodiscard]] bool xav_a64_names_9_10_p(auto xs);
[[nodiscard]] bool xav_a64_reg_slot_ok_p(std::vector<AlVal> imap, int64_t i, int64_t n, int64_t save_idx, int64_t slot, int64_t reg, bool seen_reload, int64_t depth, std::vector<AlVal> bmap, XaiStrIntMap l2b);
[[nodiscard]] int64_t xav_a64_any_mem_idx_reg(std::vector<AlVal> ins);
[[nodiscard]] std::vector<AlVal> xav_a64_x9_succs(std::vector<AlVal> imap, std::vector<AlVal> bmap, int64_t b, int64_t nb, XaiStrIntMap l2b, std::vector<AlVal> addr, std::vector<AlVal> jt);
[[nodiscard]] std::vector<AlVal> xav_a64_br_arms(std::vector<AlVal> imap, int64_t s, int64_t i0, std::vector<AlVal> jt);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_a64_addr_tgts(std::vector<AlVal> imap, int64_t i, int64_t n, XaiStrIntMap l2b, std::string fn, std::vector<AlVal> addr, std::vector<AlVal> tgts, std::vector<AlVal> scl);
[[nodiscard]] std::tuple<std::vector<AlVal>, XaiStrSet, XaiStrSet> xav_a64_env_cfgs_loop(std::vector<AlVal> fents, std::vector<AlVal> cfgs, XaiStrSet env, XaiStrSet added, bool strict_p);

/// SysV GPR argument mask for a fixed arity `n` (rdi, rsi, rdx, rcx, r8, r9 in order; 6 or more means all six).
// local
[[nodiscard]] int64_t xav_amir_arity_mask(int64_t n) {
  const auto xar_case_k = n;
  switch (al_int(xar_case_k)) {
    case int64_t{0}:
    {
      return int64_t{0};
    }
    case int64_t{1}:
    {
      return int64_t{128};
    }
    case int64_t{2}:
    {
      return int64_t{192};
    }
    case int64_t{3}:
    {
      return int64_t{196};
    }
    case int64_t{4}:
    {
      return int64_t{198};
    }
    case int64_t{5}:
    {
      return int64_t{454};
    }
    default: {
      return int64_t{966};
    }
  }
}

/// GPRs a direct `rt_*` call or jump reads as arguments (the registers xav-amir-call-prov-err checks), or 0 for a trap.
/// rt_tail_guard reads all nine it forwards (xav-amir-check-tg-regs): rdi..r9, the closure environment r10, the guard
/// code rax and the target address r11.
// local
[[nodiscard]] int64_t xav_amir_rt_use_mask(std::string tgt) {
  if (al_equal(tgt, "rt_call_clo")) {
    return int64_t{196};
  } else if (al_truthy(xav_rt_variadic_name_p(tgt))) {
    return int64_t{192};
  } else if (al_equal(tgt, "rt_unwind_return")) {
    return int64_t{128};
  } else if (al_truthy(xav_trap_label_p(tgt))) {
    return int64_t{0};
  } else if (al_equal(tgt, "rt_tail_guard")) {
    return int64_t{4039};
  } else if (al_equal(tgt, "rt_tail_guard_chk")) {
    return int64_t{2049};
  } else if (al_equal(tgt, "rt_x64_wr_slow")) {
    return int64_t{1024};
  } else if (al_equal(tgt, "rt_alloc_clo")) {
    return int64_t{198};
  } else {
    return xav_amir_arity_mask(xav_amir_rt_arity(tgt));
  }
}

/// Locate the `lea-rip r11, lbl` target of a `rt_tail_guard` transfer within the preceding `rem` instructions of
/// the same straight-line code, or nil.
// local
[[nodiscard]] AlVal xav_amir_tg_target(XaiInstVec imap, int64_t i, int64_t rem) {
  if ((i < int64_t{0}) || (rem < int64_t{0})) {
    return nullptr;
  } else {
    const auto ins = al_at(imap, i);
    const auto op = al_head(ins);
    if ((op == int64_t{15}) && al_equal(xav_i1(ins), int64_t{11}) && al_is_str(xav_i2(ins))) {
      return xav_i2(ins);
    } else if ((op == int64_t{0}) || (op == int64_t{9}) || (op == int64_t{59})) {
      return nullptr;
    } else if (!((xav_gpr_write_superset(ins) & int64_t{2048}) == int64_t{0})) {
      return nullptr;
    } else {
      return xav_amir_tg_target(imap, al_fx_sub(i, int64_t{1}), al_fx_sub(rem, int64_t{1}));
    }
  }
}

/// Proven SysV argument mask of the dynamic closure dispatch through `treg` at `i + 1`: scanning backward within
/// straight-line code, `treg` must be last written by the code-pointer load `(2 treg clo 4)`, and `clo` (followed back
/// through plain `mov` copies, never otherwise rewritten) must have passed the exact arity guard
/// `(2 r clo 12) (10 r K) (5|6 "ne" ...)` whose fallthrough reaches the dispatch, proving `K` (0..6) arguments. The
/// guard may also test a register copied to or from `clo` before it (xav-amir-clo-chk-scan), across a label the scanned
/// path alone enters (xav-amir-lbl-pred-idx), or via the frame slot `clo` was reloaded from (xav-amir-clo-slot-scan).
/// Anything else (no guard, no branch, another register, a call, or a label another path may enter on the way) fails
/// closed to all six (966).
// local
[[nodiscard]] int64_t xav_amir_clo_arity_mask(XaiInstVec imap, int64_t i, int64_t treg) {
  return xav_amir_clo_tgt_scan(imap, i, int64_t{24}, treg);
}

/// Find the code-pointer load `(2 treg clo 4)` that last wrote `treg`, then look for `clo`'s arity guard.
// local
[[nodiscard]] int64_t xav_amir_clo_tgt_scan(XaiInstVec imap, int64_t i, int64_t rem, int64_t treg) {
  if ((i < int64_t{0}) || (rem < int64_t{0})) {
    return int64_t{966};
  } else {
    const auto ins = al_at(imap, i);
    const auto op = al_head(ins);
    if ((op == int64_t{0}) || (op == int64_t{9}) || (op == int64_t{59})) {
      return int64_t{966};
    } else if ((xav_gpr_write_superset(ins) & xav_bitm(treg)) == int64_t{0}) {
      return xav_amir_clo_tgt_scan(imap, al_fx_sub(i, int64_t{1}), al_fx_sub(rem, int64_t{1}), treg);
    } else if ((op == int64_t{2}) &&
      al_equal(xav_i1(ins), treg) &&
      al_equal(xav_i3(ins), int64_t{4}) &&
      al_truthy(fixnump(xav_i2(ins))) &&
      (!(xav_i2(ins) == treg))) {
      return xav_amir_clo_chk_scan(
        imap,
        al_fx_sub(i, int64_t{1}),
        al_fx_sub(rem, int64_t{1}),
        int64_t{2},
        xav_i2(ins),
        int64_t{-1},
        int64_t{0}
      );
    } else {
      return int64_t{966};
    }
  }
}

/// The exact arity guard `(2 r x 12) (10 r K) (5|6 "ne" ...)` ending at `i`: `(x . K)`, `x` the closure register whose
/// arity field is tested and `K` its proven argument count (0..6), or nil. Callers check the loaded `r` themselves.
// local
[[nodiscard]] AlVal xav_amir_clo_guard_at(XaiInstVec imap, int64_t i) {
  const auto ins = al_at(imap, i);
  if ((i >= int64_t{2}) &&
    ((al_head(ins) == int64_t{5}) || (al_head(ins) == int64_t{6})) &&
    al_equal(xav_i1(ins), "ne")) {
    const auto cmp = al_at(imap, al_fx_sub(i, int64_t{1}));
    const auto ld = al_at(imap, al_fx_sub(i, int64_t{2}));
    if ((al_head(cmp) == int64_t{10}) &&
      (al_head(ld) == int64_t{2}) &&
      al_equal(xav_i1(cmp), xav_i1(ld)) &&
      al_equal(xav_i3(ld), int64_t{12}) &&
      al_truthy(fixnump(xav_i2(ld))) &&
      al_truthy(fixnump(xav_i2(cmp))) &&
      (xav_i2(cmp) >= int64_t{0}) &&
      (xav_i2(cmp) <= int64_t{6})) {
      return al_cons(xav_i2(ld), xav_i2(cmp));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// True when `ins` never continues at the next instruction: a jmp, ret, jmp-r or call of a non-returning trap (the
/// transfers xav-block-succs gives no fallthrough edge).
// local
[[nodiscard]] bool xav_amir_no_fall_p(std::vector<AlVal> ins) {
  const auto op = al_head(ins);
  return ((op == int64_t{7}) ||
    (op == int64_t{8}) ||
    (op == int64_t{21}) ||
    (op == int64_t{60}) ||
    ((op == int64_t{9}) && al_truthy(xav_trap_label_p(xav_i1(ins)))));
}

/// Number of operands in `xs` that may name the numeric label `lbl`: a number equal to it, its key string `key` (which
/// xav-lbl-key resolves to the same label), or a nested list.
// local
[[nodiscard]] int64_t xav_amir_lbl_opnd_refs(std::vector<AlVal> xs, int64_t lbl, std::string key, int64_t acc) {
  if (!al_is_pair(xs)) {
    return acc;
  } else if (al_is_pair(al_head(xs)) ||
    (al_is_int(al_head(xs)) && (al_head(xs) == lbl)) ||
    al_equal(al_head(xs), key)) {
    return xav_amir_lbl_opnd_refs(al_tail(xs), lbl, key, al_fx_add(acc, int64_t{1}));
  } else {
    return xav_amir_lbl_opnd_refs(al_tail(xs), lbl, key, acc);
  }
}

/// References to the numeric label `lbl` (key `key`, defined at `def-i`) in `imap[j..n)`: `(values count branch-idx
/// jmp-r-p)`, with every operand outside the definition that may name it counted (xav-amir-lbl-opnd-refs), `branch-idx`
/// a direct jcc or jmp targeting the number itself (-1 when none), and `jmp-r-p` true once the function has an
/// indirect jump (whose jump-table metadata may name `lbl`). It stops early at a second reference or an indirect jump.
// local
[[nodiscard]] std::tuple<int64_t, int64_t, bool> xav_amir_lbl_refs(XaiInstVec imap, int64_t j, int64_t n, int64_t def_i, int64_t lbl, std::string key, int64_t cnt, int64_t bi, bool jr) {
  if ((j >= n) || jr || (cnt > int64_t{1})) {
    return std::make_tuple(cnt, bi, jr);
  } else {
    const auto ins = al_at(imap, j);
    const auto op = al_head(ins);
    const auto k = al_if((j == def_i), [&]() { return int64_t{0}; }, [&]() { return xav_amir_lbl_opnd_refs(al_tail(ins), lbl, key, int64_t{0}); });
    const auto tgt = [&]() -> AlVal {
      if ((op == int64_t{5}) || (op == int64_t{6})) {
        return xav_i2(ins);
      } else if ((op == int64_t{7}) || (op == int64_t{8})) {
        return xav_i1(ins);
      } else {
        return nullptr;
      }
    }();
    return xav_amir_lbl_refs(
      imap,
      al_fx_add(j, int64_t{1}),
      n,
      def_i,
      lbl,
      key,
      al_fx_add(cnt, k),
      (((k == int64_t{1}) && al_equal(tgt, lbl)) ? j : bi),
      (op == int64_t{60})
    );
  }
}

/// Largest function, in MIR instructions, whose labels a closure scan may cross: each crossing rescans the whole
/// function (xav-amir-lbl-refs), so larger functions keep the fail-closed mask instead of a quadratic cost.
// local
[[nodiscard]] int64_t xav_amir_lbl_cross_max() {
  return int64_t{4096};
}

/// Index a backward closure scan continues at from the numeric label `(0 L)` at `i`, when the scanned path is the only
/// one into it: `i - 1` when nothing names L and the previous instruction falls into it, or `p - 1` when the only
/// reference is the direct jcc or jmp at `p` (its taken edge reaches L, so a guard ending at `p` proves nothing) and the
/// previous instruction never falls through (xav-amir-no-fall-p). Any other reference (a second branch, a catch
/// handler's lea-rip, a data word), an indirect jump anywhere in the function, a string label or a function longer
/// than xav-amir-lbl-cross-max gives -1.
// local
[[nodiscard]] int64_t xav_amir_lbl_pred_idx(XaiInstVec imap, int64_t i) {
  const auto lbl = xav_i1(al_at(imap, i));
  if ((i < int64_t{1}) ||
    (!al_truthy(fixnump(lbl))) ||
    (al_len(imap) > xav_amir_lbl_cross_max())) {
    return int64_t{-1};
  } else {
    const auto [cnt, bi, jr] = xav_amir_lbl_refs(
      imap,
      int64_t{0},
      al_len(imap),
      i,
      lbl,
      xav_lbl_key(lbl),
      int64_t{0},
      int64_t{-1},
      false
    );
    const auto nofall = xav_amir_no_fall_p(al_at(imap, al_fx_sub(i, int64_t{1})));
    if (al_truthy(jr)) {
      return int64_t{-1};
    } else if ((cnt == int64_t{0}) && (!al_truthy(nofall))) {
      return al_fx_sub(i, int64_t{1});
    } else if ((cnt == int64_t{1}) && (bi >= int64_t{1}) && al_truthy(nofall)) {
      return al_fx_sub(bi, int64_t{1});
    } else {
      return int64_t{-1};
    }
  }
}

/// Look backward for the arity guard of closure register `clo`, following plain `mov clo, src` copies to `src`; any
/// other write to `clo` or a call fails closed (966), and so does a label unless the scanned path is the only one into
/// it (xav-amir-lbl-pred-idx; at most `nx` more labels). A guard on another register `x` stays pending (`px` with
/// arity `pk`; `px` -1 when none) and proves `pk` when the nearest earlier write to `clo` or `x` is the copy
/// `mov clo, x` or `mov x, clo`, so `x` held the closure at the guard (any other write to `x` drops it). A reload
/// `(2 clo 5 off)` from a frame slot continues with that slot's guards (xav-amir-clo-slot-scan).
// local
[[nodiscard]] int64_t xav_amir_clo_chk_scan(XaiInstVec imap, int64_t i, int64_t rem, int64_t nx, int64_t clo, int64_t px, int64_t pk) {
  if ((i < int64_t{2}) || (rem < int64_t{0})) {
    return int64_t{966};
  } else {
    const auto ins = al_at(imap, i);
    const auto op = al_head(ins);
    const auto w = xav_gpr_write_superset(ins);
    const auto g = xav_amir_clo_guard_at(imap, i);
    if (op == int64_t{0}) {
      const auto p = al_if((nx > int64_t{0}), [&]() { return xav_amir_lbl_pred_idx(imap, i); }, [&]() { return int64_t{-1}; });
      if (p < int64_t{0}) {
        return int64_t{966};
      } else {
        return xav_amir_clo_chk_scan(
          imap,
          p,
          al_fx_sub(rem, int64_t{1}),
          al_fx_sub(nx, int64_t{1}),
          clo,
          px,
          pk
        );
      }
    } else if ((op == int64_t{9}) || (op == int64_t{59})) {
      return int64_t{966};
    } else if ((px >= int64_t{0}) &&
      (op == int64_t{1}) &&
      ((al_equal(xav_i1(ins), clo) && al_equal(xav_i2(ins), px)) ||
        (al_equal(xav_i1(ins), px) && al_equal(xav_i2(ins), clo)))) {
      return xav_amir_arity_mask(pk);
    } else if (al_is_pair(g) &&
      al_equal(al_head(g), clo) &&
      (!(al_equal(xav_i1(al_at(imap, al_fx_sub(i, int64_t{2}))), clo)))) {
      return xav_amir_arity_mask(al_tail(g));
    } else if (al_is_pair(g) &&
      (!(al_equal(al_head(g), clo))) &&
      (!(al_equal(xav_i1(al_at(imap, al_fx_sub(i, int64_t{2}))), clo)))) {
      return xav_amir_clo_chk_scan(
        imap,
        al_fx_sub(i, int64_t{3}),
        al_fx_sub(rem, int64_t{3}),
        nx,
        clo,
        al_head(g),
        al_tail(g)
      );
    } else if ((w & xav_bitm(clo)) == int64_t{0}) {
      return xav_amir_clo_chk_scan(
        imap,
        al_fx_sub(i, int64_t{1}),
        al_fx_sub(rem, int64_t{1}),
        nx,
        clo,
        (((px >= int64_t{0}) && (!((w & xav_bitm(px)) == int64_t{0}))) ? int64_t{-1} : px),
        pk
      );
    } else if ((op == int64_t{1}) && al_equal(xav_i1(ins), clo) && al_truthy(fixnump(xav_i2(ins)))) {
      return xav_amir_clo_chk_scan(
        imap,
        al_fx_sub(i, int64_t{1}),
        al_fx_sub(rem, int64_t{1}),
        nx,
        xav_i2(ins),
        (al_equal(xav_i2(ins), px) ? int64_t{-1} : px),
        pk
      );
    } else if ((op == int64_t{2}) &&
      al_equal(xav_i1(ins), clo) &&
      al_equal(xav_i2(ins), int64_t{5}) &&
      al_truthy(fixnump(xav_i3(ins)))) {
      return xav_amir_clo_slot_scan(
        imap,
        al_fx_sub(i, int64_t{1}),
        al_fx_sub(rem, int64_t{1}),
        xav_i3(ins),
        int64_t{-1},
        int64_t{0}
      );
    } else {
      return int64_t{966};
    }
  }
}

/// True when `ins` may write the 8-byte frame slot `[rbp + off]`: a store to an overlapping rbp offset, any store
/// through another base or a SIB address (a frame address can escape into a register), a `push r` or `push imm`
/// (xav-amir-mem-info classes neither as a store, and after a `pop` or an rsp adjustment `[rsp - 8]` may be the slot),
/// a string move or syscall, or any write to rbp, which moves the slot (MIR rejects such writes on its own). A call
/// writes its return address below rsp: it writes every GPR in xav-gpr-write-superset, rbp included.
// local
[[nodiscard]] bool xav_amir_may_write_slot_p(std::vector<AlVal> ins, int64_t off) {
  const auto op = al_head(ins);
  return ((op == int64_t{18}) ||
    (op == int64_t{20}) ||
    (op == int64_t{53}) ||
    (op == int64_t{54}) ||
    (op == int64_t{55}) ||
    (op == int64_t{243}) ||
    (op == int64_t{244}) ||
    (op == int64_t{72}) ||
    (op == int64_t{73}) ||
    (op == int64_t{74}) ||
    (!((xav_gpr_write_superset(ins) & int64_t{32}) == int64_t{0})) ||
    al_truthy([&]() -> AlVal {
      const auto [mk, b, d, w] = xav_amir_mem_info(ins);
      return ((mk == int64_t{7}) ||
        (((mk == int64_t{3}) || (mk == int64_t{4}) || (mk == int64_t{5})) &&
          ((!(al_equal(b, int64_t{5}))) ||
            (!al_truthy(fixnump(d))) ||
            (!al_truthy(fixnump(w))) ||
            ((d < al_fx_add(off, int64_t{8})) && (off < al_fx_add(d, w))))));
    }()));
}

/// Look backward for the arity guard of the closure held in frame slot `[rbp + off]` while nothing between the guard
/// or save and the dispatch's reload may write the slot (xav-amir-may-write-slot-p); a call, label or non-fallthrough
/// transfer fails closed (966). Accepts a guard on a reload `(2 y 5 off)` of the same slot (directly or with
/// intervening non-clobbering instructions), a save-then-check pattern where `(3 5 off x)` saved `x` before an arity
/// guard on `x` (tracked as pending `px`/`pk`, killed on any write to `px`, and followed back through plain `mov`
/// copies), or a guard-then-save where `(3 5 off y)` is reached with no pending guard (handing off straight-line to
/// xav-amir-clo-chk-scan on `y`).
// local
[[nodiscard]] int64_t xav_amir_clo_slot_scan(XaiInstVec imap, int64_t i, int64_t rem, int64_t off, int64_t px, int64_t pk) {
  if ((i < int64_t{0}) || (rem < int64_t{0}) || ((px < int64_t{0}) && (i < int64_t{2}))) {
    return int64_t{966};
  } else {
    const auto ins = al_at(imap, i);
    const auto op = al_head(ins);
    const auto w = xav_gpr_write_superset(ins);
    const auto g = xav_amir_clo_guard_at(imap, i);
    if ((op == int64_t{0}) || (op == int64_t{9}) || (op == int64_t{59}) || xav_amir_no_fall_p(ins)) {
      return int64_t{966};
    } else if ((px >= int64_t{0}) &&
      (((op == int64_t{3}) &&
          al_equal(xav_i1(ins), int64_t{5}) &&
          al_equal(xav_i2(ins), off) &&
          al_equal(xav_i3(ins), px)) ||
        ((op == int64_t{2}) &&
          al_equal(xav_i1(ins), px) &&
          al_equal(xav_i2(ins), int64_t{5}) &&
          al_equal(xav_i3(ins), off)))) {
      return xav_amir_arity_mask(pk);
    } else if (al_is_pair(g) &&
      (!(al_equal(al_head(g), int64_t{5}))) &&
      (!(xav_amir_may_write_slot_p(al_at(imap, al_fx_sub(i, int64_t{2})), off)))) {
      if ((i >= int64_t{3}) &&
        (al_head(al_at(imap, al_fx_sub(i, int64_t{3}))) == int64_t{2}) &&
        al_equal(xav_i1(al_at(imap, al_fx_sub(i, int64_t{3}))), al_head(g)) &&
        al_equal(xav_i2(al_at(imap, al_fx_sub(i, int64_t{3}))), int64_t{5}) &&
        al_equal(xav_i3(al_at(imap, al_fx_sub(i, int64_t{3}))), off)) {
        return xav_amir_arity_mask(al_tail(g));
      } else {
        return xav_amir_clo_slot_scan(
          imap,
          al_fx_sub(i, int64_t{3}),
          al_fx_sub(rem, int64_t{3}),
          off,
          al_head(g),
          al_tail(g)
        );
      }
    } else if ((px < int64_t{0}) &&
      (op == int64_t{3}) &&
      al_equal(xav_i1(ins), int64_t{5}) &&
      al_equal(xav_i2(ins), off) &&
      al_truthy(fixnump(xav_i3(ins))) &&
      (!(al_equal(xav_i3(ins), int64_t{5})))) {
      return xav_amir_clo_chk_scan(
        imap,
        al_fx_sub(i, int64_t{1}),
        al_fx_sub(rem, int64_t{1}),
        int64_t{0},
        xav_i3(ins),
        int64_t{-1},
        int64_t{0}
      );
    } else if (xav_amir_may_write_slot_p(ins, off)) {
      return int64_t{966};
    } else if ((px >= int64_t{0}) &&
      (op == int64_t{1}) &&
      al_equal(xav_i1(ins), px) &&
      al_truthy(fixnump(xav_i2(ins))) &&
      (!(al_equal(xav_i2(ins), int64_t{5})))) {
      return xav_amir_clo_slot_scan(
        imap,
        al_fx_sub(i, int64_t{1}),
        al_fx_sub(rem, int64_t{1}),
        off,
        xav_i2(ins),
        pk
      );
    } else {
      return xav_amir_clo_slot_scan(
        imap,
        al_fx_sub(i, int64_t{1}),
        al_fx_sub(rem, int64_t{1}),
        off,
        (((px >= int64_t{0}) && (!((w & xav_bitm(px)) == int64_t{0}))) ? int64_t{-1} : px),
        pk
      );
    }
  }
}

/// True when block `[idx, end)` is a trap-only leaf: it touches no memory and no stack (no load, store, lea, push,
/// pop or string move) and ends in a non-returning trap transfer, so frame spills feeding only it are dead.
// local
[[nodiscard]] bool xav_amir_trap_leaf_blk_p(XaiInstVec imap, int64_t idx, int64_t end, bool saw_trap) {
  if (idx >= end) {
    return saw_trap;
  } else {
    const auto ins = al_at(imap, idx);
    const auto op = al_head(ins);
    if (((op == int64_t{9}) || (op == int64_t{7}) || (op == int64_t{8})) &&
      al_truthy(xav_trap_label_p(xav_i1(ins)))) {
      return xav_amir_trap_leaf_blk_p(imap, al_fx_add(idx, int64_t{1}), end, true);
    } else if ((op == int64_t{9}) ||
      (op == int64_t{59}) ||
      (op == int64_t{60}) ||
      (op == int64_t{21}) ||
      (op == int64_t{5}) ||
      (op == int64_t{6}) ||
      (op == int64_t{7}) ||
      (op == int64_t{8}) ||
      (op == int64_t{14}) ||
      (op == int64_t{18}) ||
      (op == int64_t{19}) ||
      (op == int64_t{20}) ||
      (op == int64_t{53}) ||
      (op == int64_t{54}) ||
      (op == int64_t{55}) ||
      (op == int64_t{243}) ||
      (op == int64_t{244}) ||
      (op == int64_t{148})) {
      return false;
    } else if ((op == int64_t{1}) &&
      (al_equal(xav_i2(ins), int64_t{4}) || al_equal(xav_i2(ins), int64_t{5}))) {
      return false;
    } else if (al_truthy([&]() -> AlVal {
      const auto [mk, _b, _d, _w] = xav_amir_mem_info(ins);
      return (!(mk == int64_t{0}));
    }())) {
      return false;
    } else {
      return xav_amir_trap_leaf_blk_p(imap, al_fx_add(idx, int64_t{1}), end, saw_trap);
    }
  }
}

/// Scan backward before a `ret` at `i + 1` within straight-line code for the explicit publication `(4 11 K)
/// (71 216 11)` or `(150 216 K)` plus a `(71 224 r)` marker with no intervening call, label, branch, syscall or
/// `(150 224 0)`: the proven count 2..4, or 1 when unproven. The count must come from the gs:[216] write closest to
/// the `ret`, so any other gs:[216] or gs:[224] immediate write, a second gs:[216] write, or an r11 rewrite between
/// `(4 11 K)` and `(71 216 11)` fails closed to 1.
// local
[[nodiscard]] int64_t xav_amir_ret_mv_k_loop(XaiInstVec imap, int64_t i, int64_t rem, bool has224, bool saw216, int64_t k) {
  if ((i < int64_t{0}) || (rem < int64_t{0}) || (has224 && (k >= int64_t{2}))) {
    if (has224 && (k >= int64_t{2})) {
      if (k > int64_t{4}) {
        return int64_t{4};
      } else {
        return k;
      }
    } else {
      return int64_t{1};
    }
  } else {
    const auto ins = al_at(imap, i);
    const auto op = al_head(ins);
    const auto gs_off = al_if(((op == int64_t{71}) || (op == int64_t{150})), [&]() { return xav_i1(ins); }, [&]() { return int64_t{-1}; });
    if ((op == int64_t{0}) ||
      (op == int64_t{9}) ||
      (op == int64_t{59}) ||
      (op == int64_t{53}) ||
      (op == int64_t{5}) ||
      (op == int64_t{6}) ||
      (op == int64_t{7}) ||
      (op == int64_t{8}) ||
      (op == int64_t{21}) ||
      (op == int64_t{60})) {
      return int64_t{1};
    } else if ((op == int64_t{71}) && al_equal(gs_off, int64_t{224})) {
      return xav_amir_ret_mv_k_loop(
        imap,
        al_fx_sub(i, int64_t{1}),
        al_fx_sub(rem, int64_t{1}),
        true,
        saw216,
        k
      );
    } else if (((op == int64_t{150}) && al_equal(gs_off, int64_t{224})) ||
      (al_equal(gs_off, int64_t{216}) && (saw216 || (k >= int64_t{2})))) {
      return int64_t{1};
    } else if ((op == int64_t{71}) && al_equal(gs_off, int64_t{216})) {
      if (al_equal(xav_i2(ins), int64_t{11})) {
        return xav_amir_ret_mv_k_loop(
          imap,
          al_fx_sub(i, int64_t{1}),
          al_fx_sub(rem, int64_t{1}),
          has224,
          true,
          k
        );
      } else {
        return int64_t{1};
      }
    } else if ((op == int64_t{150}) && al_equal(gs_off, int64_t{216})) {
      const auto iv = xav_i2(ins);
      if (al_truthy(fixnump(iv)) && (iv >= int64_t{2}) && (iv <= int64_t{8})) {
        return xav_amir_ret_mv_k_loop(
          imap,
          al_fx_sub(i, int64_t{1}),
          al_fx_sub(rem, int64_t{1}),
          has224,
          false,
          iv
        );
      } else {
        return int64_t{1};
      }
    } else if (saw216 && (op == int64_t{4}) && al_equal(xav_i1(ins), int64_t{11})) {
      const auto iv = xav_i2(ins);
      if (al_truthy(fixnump(iv)) && (iv >= int64_t{2}) && (iv <= int64_t{8})) {
        return xav_amir_ret_mv_k_loop(
          imap,
          al_fx_sub(i, int64_t{1}),
          al_fx_sub(rem, int64_t{1}),
          has224,
          false,
          iv
        );
      } else {
        return int64_t{1};
      }
    } else if (saw216 && (!((xav_gpr_write_superset(ins) & int64_t{2048}) == int64_t{0}))) {
      return int64_t{1};
    } else {
      return xav_amir_ret_mv_k_loop(
        imap,
        al_fx_sub(i, int64_t{1}),
        al_fx_sub(rem, int64_t{1}),
        has224,
        saw216,
        k
      );
    }
  }
}

/// Uses of a direct, conditional or indirect transfer `ins` at `idx` for xav-amir-blk-arg-sum:
/// `(values use-mask def-mask callee)`, `callee` a user target string whose live-on-entry mask also flows in, or nil.
// local
[[nodiscard]] std::tuple<int64_t, int64_t, AlVal> xav_amir_xfer_arg_use(XaiInstVec imap, std::vector<AlVal> ins, int64_t idx, bool is_jtbl) {
  const auto op = al_head(ins);
  const auto tgt = al_if(((op == int64_t{5}) || (op == int64_t{6})), [&]() { return xav_i2(ins); }, [&]() { return xav_i1(ins); });
  const auto call_p = ((op == int64_t{9}) || (op == int64_t{59}));
  if ((op == int64_t{59}) || (op == int64_t{60})) {
    return std::make_tuple((xav_bitm(tgt) | al_if(((op == int64_t{60}) && is_jtbl), [&]() { return int64_t{0}; }, [&]() { return (int64_t{1024} | xav_amir_clo_arity_mask(imap, al_fx_sub(idx, int64_t{1}), tgt)); })), (al_truthy(call_p) ? int64_t{263} : int64_t{0}), nullptr);
  } else if (al_equal(tgt, "rt_tail_guard")) {
    const auto rtgt = xav_amir_tg_target(imap, al_fx_sub(idx, int64_t{1}), int64_t{12});
    if (al_equal(rtgt, "rt_b_apply") || al_equal(rtgt, "rt_b_funcall")) {
      return std::make_tuple(int64_t{2241}, int64_t{0}, nullptr);
    } else if (al_is_str(rtgt) && (!(al_string_eq_at(rtgt, int64_t{0}, "rt_")))) {
      return std::make_tuple(int64_t{2049}, int64_t{0}, rtgt);
    } else {
      return std::make_tuple((int64_t{3073} | xav_amir_clo_arity_mask(imap, al_fx_sub(idx, int64_t{1}), int64_t{11})), int64_t{0}, nullptr);
    }
  } else if (al_is_str(tgt) && al_string_eq_at(tgt, int64_t{0}, "rt_")) {
    return std::make_tuple(al_if(((!al_truthy(call_p)) && al_equal(tgt, "rt_x64_wr_slow")), [&]() { return (int64_t{1024} | int64_t{263}); }, [&]() { return xav_amir_rt_use_mask(tgt); }), [&]() -> AlVal {
      if (!al_truthy(call_p)) {
        return int64_t{0};
      } else if (al_equal(tgt, "rt_x64_wr_slow")) {
        return int64_t{1024};
      } else if (al_equal(tgt, "rt_b_funcall") ||
        al_equal(tgt, "rt_b_apply") ||
        al_equal(tgt, "rt_call_clo")) {
        return int64_t{263};
      } else {
        return int64_t{1};
      }
    }(), nullptr);
  } else if (al_is_str(tgt)) {
    return std::make_tuple(int64_t{0}, (al_truthy(call_p) ? int64_t{263} : int64_t{0}), tgt);
  } else {
    return std::make_tuple(int64_t{966}, (al_truthy(call_p) ? int64_t{263} : int64_t{0}), nullptr);
  }
}

/// True when `imap[i..n)` is a pure x86-64 epilogue restore tail ending in `mov rsp, rbp; pop rbp; ret`.
// local
[[nodiscard]] bool xav_amir_isr_epi_tail_p(XaiInstVec imap, int64_t i, int64_t n) {
  if (i >= n) {
    return false;
  } else {
    const auto ins = al_at(imap, i);
    const auto op = al_head(ins);
    if (al_equal(ins, sexp(int64_t{1}, int64_t{4}, int64_t{5})) &&
      (al_fx_add(i, int64_t{2}) < n) &&
      al_equal(al_at(imap, al_fx_add(i, int64_t{1})), sexp(int64_t{19}, int64_t{5})) &&
      al_equal(al_at(imap, al_fx_add(i, int64_t{2})), sexp(int64_t{21}))) {
      return true;
    } else if ((op == int64_t{2}) && al_equal(xav_i2(ins), int64_t{5})) {
      return xav_amir_isr_epi_tail_p(imap, al_fx_add(i, int64_t{1}), n);
    } else {
      return false;
    }
  }
}

/// True when `imap[i..save-idx)` consists solely of contiguous prologue saves `(3 5 off r)` to negative slots distinct
/// from `slot`.
// local
[[nodiscard]] bool xav_amir_isr_pro_saves_p(XaiInstVec imap, int64_t i, int64_t save_idx, int64_t slot) {
  if (i >= save_idx) {
    return true;
  } else {
    const auto ins = al_at(imap, i);
    return ((al_head(ins) == int64_t{3}) &&
      al_equal(xav_i1(ins), int64_t{5}) &&
      al_truthy(fixnump(xav_i2(ins))) &&
      (xav_i2(ins) <= int64_t{-16}) &&
      (!(xav_i2(ins) == slot)) &&
      xav_amir_isr_pro_saves_p(imap, al_fx_add(i, int64_t{1}), save_idx, slot));
  }
}

/// True when `imap[0..save-idx)` matches the exact uncounted ISR prologue: entry label(s) `(0 lbl)`, `push rbp`,
/// `mov rbp, rsp`, `push tag`, `sub rsp, frame` covering `[rbp + slot]`, and contiguous prologue saves.
// local
[[nodiscard]] bool xav_amir_isr_pro_ok_p(XaiInstVec imap, int64_t i, int64_t save_idx, int64_t slot) {
  if ((slot > int64_t{-16}) || (!((slot & int64_t{7}) == int64_t{0}))) {
    return false;
  } else if ((i < save_idx) && (al_head(al_at(imap, i)) == int64_t{0})) {
    return xav_amir_isr_pro_ok_p(imap, al_fx_add(i, int64_t{1}), save_idx, slot);
  } else if ((i == int64_t{0}) || (al_fx_sub(save_idx, i) < int64_t{4})) {
    return false;
  } else {
    const auto i0 = al_at(imap, i);
    const auto i1 = al_at(imap, al_fx_add(i, int64_t{1}));
    const auto i2 = al_at(imap, al_fx_add(i, int64_t{2}));
    const auto i3 = al_at(imap, al_fx_add(i, int64_t{3}));
    return (al_equal(i0, sexp(int64_t{18}, int64_t{5})) &&
      al_equal(i1, sexp(int64_t{1}, int64_t{5}, int64_t{4})) &&
      (al_head(i2) == int64_t{20}) &&
      al_truthy(fixnump(xav_i1(i2))) &&
      (al_head(i3) == int64_t{12}) &&
      al_equal(xav_i1(i3), int64_t{4}) &&
      al_truthy(fixnump(xav_i2(i3))) &&
      (xav_i2(i3) >= al_fx_sub(al_fx_sub(int64_t{0}, slot), int64_t{8})) &&
      xav_amir_isr_pro_saves_p(imap, al_fx_add(i, int64_t{4}), save_idx, slot));
  }
}

/// True when `op` is a modelled zero-GPR-mask x86-64 MIR op that touches neither `rsp`/`rbp` nor stack memory.
// local
[[nodiscard]] bool xav_amir_isr_zero_rw_ok_p(int64_t op) {
  const auto xar_case_k = op;
  switch (al_int(xar_case_k)) {
    case int64_t{0}:
    case int64_t{5}:
    case int64_t{6}:
    case int64_t{7}:
    case int64_t{8}:
    case int64_t{9}:
    case int64_t{21}:
    case int64_t{46}:
    case int64_t{47}:
    case int64_t{48}:
    case int64_t{49}:
    case int64_t{50}:
    case int64_t{51}:
    case int64_t{75}:
    case int64_t{105}:
    case int64_t{186}:
    case int64_t{191}:
    {
      return true;
    }
    default: {
      return false;
    }
  }
}

/// True when `imap[i..n)` after an exact ISR prologue save at `save-idx` never escapes `rbp` or aliases `[rbp + slot]`
/// via `rsp`, never runs stack/TLS/string/syscall/indirect/unmodelled ops, only accesses `[rbp + slot]` via epilogue
/// reloads into `reg`, and sees at least one such epilogue reload (`seen-reload`). Only sound for the 8 caller-saved
/// GPRs (mask 4038), never `rax`.
// local
[[nodiscard]] bool xav_amir_isr_slot_ok_p(XaiInstVec imap, int64_t i, int64_t n, int64_t save_idx, int64_t slot, int64_t reg, bool seen_reload) {
  if (i >= n) {
    return seen_reload;
  } else {
    const auto ins = al_at(imap, i);
    const auto op = al_head(ins);
    if ((op == int64_t{70}) ||
      (op == int64_t{71}) ||
      (op == int64_t{150}) ||
      (op == int64_t{18}) ||
      (op == int64_t{20}) ||
      (op == int64_t{53}) ||
      (op == int64_t{54}) ||
      (op == int64_t{55}) ||
      (op == int64_t{243}) ||
      (op == int64_t{244}) ||
      (op == int64_t{59}) ||
      (op == int64_t{60}) ||
      (op == int64_t{103}) ||
      (op == int64_t{104})) {
      return false;
    } else if (op == int64_t{19}) {
      return (al_equal(ins, sexp(int64_t{19}, int64_t{5})) &&
        (i > int64_t{0}) &&
        al_equal(al_at(imap, al_fx_sub(i, int64_t{1})), sexp(int64_t{1}, int64_t{4}, int64_t{5})) &&
        (al_fx_add(i, int64_t{1}) < n) &&
        al_equal(al_at(imap, al_fx_add(i, int64_t{1})), sexp(int64_t{21})) &&
        xav_amir_isr_slot_ok_p(
          imap,
          al_fx_add(i, int64_t{1}),
          n,
          save_idx,
          slot,
          reg,
          seen_reload
        ));
    } else if (al_equal(ins, sexp(int64_t{1}, int64_t{4}, int64_t{5}))) {
      return ((al_fx_add(i, int64_t{2}) < n) &&
        al_equal(al_at(imap, al_fx_add(i, int64_t{1})), sexp(int64_t{19}, int64_t{5})) &&
        al_equal(al_at(imap, al_fx_add(i, int64_t{2})), sexp(int64_t{21})) &&
        xav_amir_isr_slot_ok_p(
          imap,
          al_fx_add(i, int64_t{1}),
          n,
          save_idx,
          slot,
          reg,
          seen_reload
        ));
    } else if ((op == int64_t{2}) && al_equal(xav_i2(ins), int64_t{5}) && al_truthy(fixnump(xav_i3(ins)))) {
      const auto o = xav_i3(ins);
      if ((o < al_fx_add(slot, int64_t{8})) && (al_fx_add(o, int64_t{8}) > slot)) {
        return ((o == slot) &&
          al_equal(xav_i1(ins), reg) &&
          xav_amir_isr_epi_tail_p(imap, al_fx_add(i, int64_t{1}), n) &&
          xav_amir_isr_slot_ok_p(imap, al_fx_add(i, int64_t{1}), n, save_idx, slot, reg, true));
      } else {
        return xav_amir_isr_slot_ok_p(
          imap,
          al_fx_add(i, int64_t{1}),
          n,
          save_idx,
          slot,
          reg,
          seen_reload
        );
      }
    } else if ((op == int64_t{3}) && al_equal(xav_i1(ins), int64_t{5}) && al_truthy(fixnump(xav_i2(ins)))) {
      const auto o = xav_i2(ins);
      if ((o < al_fx_add(slot, int64_t{8})) && (al_fx_add(o, int64_t{8}) > slot)) {
        return false;
      } else {
        return xav_amir_isr_slot_ok_p(
          imap,
          al_fx_add(i, int64_t{1}),
          n,
          save_idx,
          slot,
          reg,
          seen_reload
        );
      }
    } else if (xav_amir_isr_zero_rw_ok_p(op)) {
      return xav_amir_isr_slot_ok_p(
        imap,
        al_fx_add(i, int64_t{1}),
        n,
        save_idx,
        slot,
        reg,
        seen_reload
      );
    } else {
      const auto [rm, wm, xr, xw] = xav_amir_rw_masks(ins);
      if ((!(((rm | wm) & int64_t{48}) == int64_t{0})) ||
        ((rm == int64_t{0}) && (wm == int64_t{0}) && (xr == int64_t{0}) && (xw == int64_t{0}))) {
        return false;
      } else {
        return xav_amir_isr_slot_ok_p(
          imap,
          al_fx_add(i, int64_t{1}),
          n,
          save_idx,
          slot,
          reg,
          seen_reload
        );
      }
    }
  }
}

/// True when `imap[i]` (not the save at `si`) cannot observe the frame slot `[rbp + off]` that the save parks register
/// `r` in: it reads no rsp/rbp, or is an exact reload `(2 r 5 off)`, an 8-byte rbp load or store missing the slot whose
/// stored value is no frame register, a frame setup before the save, the epilogue pair `mov rsp, rbp; pop rbp` directly
/// followed by an exit (xav-amir-tsv-exit-p, so no instruction of the function runs on the caller's rbp), a push of
/// another register or an immediate, `sub rsp, imm` with `imm >= 0`, or the stack-guard compare. A lea or copy of
/// rsp/rbp, an rsp-based or other rbp access, any other pop or `mov rsp, rbp` (which may read the frame or let a push
/// land on the frame header), `add rsp` and string or system ops fail closed. So no frame address escapes, rsp never
/// climbs back into the frame, and an access through any other register (SIB forms included) misses the frame.
// local
[[nodiscard]] bool xav_amir_tsv_ins_ok_p(XaiInstVec imap, int64_t i, int64_t si, int64_t off, int64_t r, XaiStrIntMap lmap) {
  const auto ins = al_at(imap, i);
  const auto op = al_head(ins);
  const auto n = al_len(imap);
  if ((op == int64_t{53}) ||
    (op == int64_t{54}) ||
    (op == int64_t{55}) ||
    (op == int64_t{243}) ||
    (op == int64_t{244}) ||
    (op == int64_t{72}) ||
    (op == int64_t{73}) ||
    (op == int64_t{74})) {
    return false;
  } else if (al_equal(ins, sexp(int64_t{1}, int64_t{4}, int64_t{5}))) {
    return ((al_fx_add(i, int64_t{2}) < n) &&
      al_equal(al_at(imap, al_fx_add(i, int64_t{1})), sexp(int64_t{19}, int64_t{5})) &&
      xav_amir_tsv_exit_p(al_at(imap, al_fx_add(i, int64_t{2})), lmap));
  } else if (al_equal(ins, sexp(int64_t{19}, int64_t{5}))) {
    return ((i > int64_t{0}) &&
      (al_fx_add(i, int64_t{1}) < n) &&
      al_equal(al_at(imap, al_fx_sub(i, int64_t{1})), sexp(int64_t{1}, int64_t{4}, int64_t{5})) &&
      xav_amir_tsv_exit_p(al_at(imap, al_fx_add(i, int64_t{1})), lmap));
  } else if (op == int64_t{19}) {
    return false;
  } else if (al_equal(ins, sexp(int64_t{18}, int64_t{5})) ||
    al_equal(ins, sexp(int64_t{1}, int64_t{5}, int64_t{4}))) {
    return (i < si);
  } else if (op == int64_t{18}) {
    return (al_truthy(fixnump(xav_i1(ins))) &&
      (!(xav_i1(ins) == int64_t{4})) &&
      (!(xav_i1(ins) == int64_t{5})));
  } else if (op == int64_t{20}) {
    return true;
  } else if ((op == int64_t{12}) &&
    al_equal(xav_i1(ins), int64_t{4}) &&
    al_truthy(fixnump(xav_i2(ins)))) {
    return (xav_i2(ins) >= int64_t{0});
  } else if ((op == int64_t{22}) &&
    al_equal(xav_i1(ins), int64_t{4}) &&
    al_truthy(fixnump(xav_i2(ins))) &&
    (!(xav_i2(ins) == int64_t{4})) &&
    (!(xav_i2(ins) == int64_t{5}))) {
    return true;
  } else if (((op == int64_t{2}) || (op == int64_t{3}) || (op == int64_t{142})) &&
    al_equal(xav_amir_tsv_mop(op, int64_t{2}, ins), int64_t{5}) &&
    al_truthy(fixnump(xav_amir_tsv_mop(op, int64_t{3}, ins)))) {
    const auto o = xav_amir_tsv_mop(op, int64_t{3}, ins);
    if ((op == int64_t{2}) && al_equal(xav_i1(ins), r) && (o == off)) {
      return true;
    } else if ((o < al_fx_add(off, int64_t{8})) && (off < al_fx_add(o, int64_t{8}))) {
      return false;
    } else if (op == int64_t{2}) {
      return (al_truthy(fixnump(xav_i1(ins))) &&
        (!(xav_i1(ins) == int64_t{4})) &&
        (!(xav_i1(ins) == int64_t{5})));
    } else if (op == int64_t{3}) {
      return (al_truthy(fixnump(xav_i3(ins))) &&
        (!(xav_i3(ins) == int64_t{4})) &&
        (!(xav_i3(ins) == int64_t{5})));
    } else {
      return true;
    }
  } else {
    const auto [rm, wm, _xr, _xw] = xav_amir_rw_masks(ins);
    return (((rm | wm) & int64_t{48}) == int64_t{0});
  }
}

/// The base (`k = 2`) or offset (`k = 3`) operand of a load `(2 dst base off)` or a store `(3 base off src)` or
/// `(142 base off imm)`.
// local
[[nodiscard]] AlVal xav_amir_tsv_mop(int64_t op, int64_t k, std::vector<AlVal> ins) {
  if (op == int64_t{2}) {
    if (k == int64_t{2}) {
      return xav_i2(ins);
    } else {
      return xav_i3(ins);
    }
  } else if (k == int64_t{2}) {
    return xav_i1(ins);
  } else {
    return xav_i2(ins);
  }
}

/// True when every instruction of `imap[i..n)` but the save at `si` passes xav-amir-tsv-ins-ok-p.
// local
[[nodiscard]] bool xav_amir_tsv_slot_ok_p(XaiInstVec imap, int64_t i, int64_t n, int64_t si, int64_t off, int64_t r, XaiStrIntMap lmap) {
  if (i >= n) {
    return true;
  } else if ((i == si) || xav_amir_tsv_ins_ok_p(imap, i, si, off, r, lmap)) {
    return xav_amir_tsv_slot_ok_p(imap, al_fx_add(i, int64_t{1}), n, si, off, r, lmap);
  } else {
    return false;
  }
}

/// True when `ins` leaves the function at once: `ret`, or a direct jump to a label this function does not define
/// (`lmap`, xav-amir-tsv-lbl-idx): a tail call, a runtime tail transfer or a trap.
// local
[[nodiscard]] bool xav_amir_tsv_exit_p(std::vector<AlVal> ins, XaiStrIntMap lmap) {
  return (al_equal(ins, sexp(int64_t{21})) ||
    ((al_head(ins) == int64_t{7}) &&
      al_is_str(xav_i1(ins)) &&
      (!(al_has(lmap, xav_lbl_key(xav_i1(ins)))))));
}

/// True when transfer `ins` may continue inside this function: a direct jump, conditional jump or call to one of its
/// own labels (`lmap`; a target that is no label name fails closed too), an indirect call or jump, or a jump table.
// local
[[nodiscard]] bool xav_amir_tsv_local_xfer_p(std::vector<AlVal> ins, XaiStrIntMap lmap) {
  const auto op = al_head(ins);
  const auto tgt = [&]() -> AlVal {
    if ((op == int64_t{5}) || (op == int64_t{6})) {
      return xav_i2(ins);
    } else if ((op == int64_t{7}) || (op == int64_t{8}) || (op == int64_t{9})) {
      return xav_i1(ins);
    } else {
      return nullptr;
    }
  }();
  if ((op == int64_t{59}) || (op == int64_t{60})) {
    return true;
  } else if (!((op == int64_t{5}) ||
    (op == int64_t{6}) ||
    (op == int64_t{7}) ||
    (op == int64_t{8}) ||
    (op == int64_t{9}))) {
    return false;
  } else if (!(al_is_str(tgt) || al_truthy(fixnump(tgt)))) {
    return true;
  } else {
    return al_has(lmap, xav_lbl_key(tgt));
  }
}

/// Index of the frame setup `mov rbp, rsp` that a temporary save at `si` relies on, or -1: the only `(1 5 4)` before
/// `si`, directly after `push rbp`, with no label between the entry and it and no transfer before it that may continue
/// inside the function (xav-amir-tsv-local-xfer-p). Every path then runs that setup before any later instruction, and
/// xav-amir-tsv-ins-ok-p keeps rbp fixed until an epilogue that leaves at once, so every instruction after it reads the
/// function's own frame; an exact reload counts only there (an unframed path would read the caller's frame instead).
// local
[[nodiscard]] int64_t xav_amir_tsv_frame_idx(XaiInstVec imap, int64_t i, int64_t si, XaiStrIntMap lmap, int64_t fs) {
  if (i >= si) {
    return fs;
  } else {
    const auto ins = al_at(imap, i);
    if (al_equal(ins, sexp(int64_t{1}, int64_t{5}, int64_t{4}))) {
      if ((fs < int64_t{0}) &&
        (i >= int64_t{2}) &&
        al_equal(al_at(imap, al_fx_sub(i, int64_t{1})), sexp(int64_t{18}, int64_t{5}))) {
        return xav_amir_tsv_frame_idx(imap, al_fx_add(i, int64_t{1}), si, lmap, i);
      } else {
        return int64_t{-1};
      }
    } else if (fs >= int64_t{0}) {
      return xav_amir_tsv_frame_idx(imap, al_fx_add(i, int64_t{1}), si, lmap, fs);
    } else if ((al_head(ins) == int64_t{0}) || xav_amir_tsv_local_xfer_p(ins, lmap)) {
      return int64_t{-1};
    } else {
      return xav_amir_tsv_frame_idx(imap, al_fx_add(i, int64_t{1}), si, lmap, fs);
    }
  }
}

/// The GC slot count a frame header value `v` (a push-i or `(142 5 -8 v)` immediate) makes a collection scan, folded into
/// `hi`: `v` itself in 1..65535 (rt_gc_run scans `[rbp - 8*(v+1), rbp - 8)`), 6 for a no-heap-regs header (its save
/// slots `[rbp - 8q]`, q 2..6, are what rt_restore_heap_regs reloads r12/r13 from), `hi` for any other value (no scan),
/// and -1 for an operand that is no fixnum.
// local
[[nodiscard]] int64_t xav_amir_tsv_hdr_hi(auto v, int64_t hi) {
  if (!al_truthy(fixnump(v))) {
    return int64_t{-1};
  } else if (al_shr(v, int64_t{8}) == int64_t{5921370}) {
    if (hi > int64_t{6}) {
      return hi;
    } else {
      return int64_t{6};
    }
  } else if ((v > int64_t{0}) && (v < int64_t{65536}) && (v > hi)) {
    return al_narrow<int64_t>(v);
  } else {
    return hi;
  }
}

/// True when the push-i at `i` may be a frame header push: no push lies between it and the nearest earlier label or
/// `mov rbp, rsp`. A framed path has rsp <= rbp, so after any push this push-i writes at or below `[rbp-16]`: the
/// per-function check takes only a push-i made with rsp = rbp as the header, refuses a register push there, and refuses
/// any later push onto `[rbp-8, rbp)`.
// local
[[nodiscard]] bool xav_amir_tsv_hdr_pos_p(XaiInstVec imap, int64_t i) {
  if (i < int64_t{1}) {
    return true;
  } else {
    const auto ins = al_at(imap, al_fx_sub(i, int64_t{1}));
    const auto op = al_head(ins);
    if ((op == int64_t{0}) || al_equal(ins, sexp(int64_t{1}, int64_t{5}, int64_t{4}))) {
      return true;
    } else if ((op == int64_t{18}) || (op == int64_t{20})) {
      return false;
    } else {
      return xav_amir_tsv_hdr_pos_p(imap, al_fx_sub(i, int64_t{1}));
    }
  }
}

/// Largest GC slot count the frame header `[rbp-8]` of `imap[i..n)` may hold while a collection scans the frame, from
/// `hi` (the declared meta-ngc) up: every push-i that may be a header push (xav-amir-tsv-hdr-pos-p) and every
/// running-count store `(142 5 -8 c)` (xav-amir-tsv-hdr-hi). Any other store that may write the header bytes
/// `[rbp-8, rbp)` (a register store, a misaligned or partial count store) gives -1, so the scanned window is unbounded.
// local
[[nodiscard]] int64_t xav_amir_tsv_gc_hi(XaiInstVec imap, int64_t i, int64_t n, int64_t hi) {
  if ((i >= n) || (hi < int64_t{0})) {
    return hi;
  } else {
    const auto ins = al_at(imap, i);
    const auto op = al_head(ins);
    return xav_amir_tsv_gc_hi(
      imap,
      al_fx_add(i, int64_t{1}),
      n,
      [&]() -> AlVal {
        if (op == int64_t{20}) {
          if (xav_amir_tsv_hdr_pos_p(imap, i)) {
            return xav_amir_tsv_hdr_hi(xav_i1(ins), hi);
          } else {
            return hi;
          }
        } else if (!(((op == int64_t{3}) || (op == int64_t{142})) && al_equal(xav_i1(ins), int64_t{5}))) {
          return hi;
        } else if (!al_truthy(fixnump(xav_i2(ins)))) {
          return int64_t{-1};
        } else if ((xav_i2(ins) <= int64_t{-16}) || (xav_i2(ins) >= int64_t{0})) {
          return hi;
        } else if ((op == int64_t{142}) && (xav_i2(ins) == int64_t{-8})) {
          return xav_amir_tsv_hdr_hi(xav_i3(ins), hi);
        } else {
          return int64_t{-1};
        }
      }()
    );
  }
}

/// True when direct `gs:` store `ins` (op 71 or 150) may write the multi-value count gs:[216] or marker gs:[224]: its
/// 8 bytes overlap gs:[216..232) or its offset is no fixnum, but the marker clear `(150 224 0)`.
// local
[[nodiscard]] bool xav_amir_tsv_gs_mv_p(std::vector<AlVal> ins) {
  return (((al_head(ins) == int64_t{71}) || (al_head(ins) == int64_t{150})) &&
    (!(al_equal(ins, sexp(int64_t{150}, int64_t{224}, int64_t{0})))) &&
    al_truthy([&]() -> AlVal {
      const auto o = xav_i1(ins);
      return ((!al_truthy(fixnump(o))) ||
        ((o < int64_t{232}) && (al_fx_add(o, int64_t{8}) > int64_t{216})));
    }()));
}

/// True when `ins` loads the thread-context base gs:[0] (op 70 at offset 0, or at an offset that is no fixnum): the only
/// source of the exact TC pointer through which unprivileged code may store into gs:[216..264) (xav-tc-writable-p).
// local
[[nodiscard]] bool xav_amir_tsv_tcb_p(std::vector<AlVal> ins) {
  return ((al_head(ins) == int64_t{70}) &&
    al_truthy([&]() -> AlVal {
      const auto o = xav_i2(ins);
      return ((!al_truthy(fixnump(o))) || (o == int64_t{0}));
    }()));
}

/// Multi-value exposure of `imap[i..n)` for xav-amir-tsv-dead-p, folded into `acc`: bits 0..15 the registers besides
/// rax a `ret` may return, rdx/rcx/r8 (mask 262) when the function may write the multi-value count gs:[216] or marker
/// gs:[224] (a direct `gs:` store there, xav-amir-tsv-gs-mv-p, or a load of the TC base, xav-amir-tsv-tcb-p, through
/// which any store may reach `[tcb+216]`), since the per-function check of a published return (xav-amir-ret-prov-err)
/// trusts those registers as the values its caller reads; bit 16 (65536) when the function loads the TC base.
// local
[[nodiscard]] int64_t xav_amir_tsv_ret_mask(XaiInstVec imap, int64_t i, int64_t n, int64_t acc) {
  if ((i >= n) || (acc == int64_t{65798})) {
    return acc;
  } else {
    const auto ins = al_at(imap, i);
    return xav_amir_tsv_ret_mask(
      imap,
      al_fx_add(i, int64_t{1}),
      n,
      [&]() -> AlVal {
        if (xav_amir_tsv_tcb_p(ins)) {
          return int64_t{65798};
        } else if (xav_amir_tsv_gs_mv_p(ins)) {
          return (acc | int64_t{262});
        } else {
          return acc;
        }
      }()
    );
  }
}

/// True when `ins` may store into the multi-value words gs:[216..232) of a function of multi-value exposure `rret`
/// (xav-amir-tsv-ret-mask): a direct `gs:` store there, or, when the function loads the TC base (bit 16), any memory
/// store whose base is not rsp or rbp (a TC pointer reaches `[tcb+216]` through a copy, an `add` or any register).
// local
[[nodiscard]] bool xav_amir_tsv_mv_store_p(std::vector<AlVal> ins, int64_t rret) {
  return (xav_amir_tsv_gs_mv_p(ins) ||
    ((!((rret & int64_t{65536}) == int64_t{0})) &&
      al_truthy([&]() -> AlVal {
        const auto [mk, base, _disp, _w] = xav_amir_mem_info(ins);
        return (((mk == int64_t{3}) || (mk == int64_t{4}) || (mk == int64_t{5}) || (mk == int64_t{7})) &&
          (!(al_equal(base, int64_t{4}))) &&
          (!(al_equal(base, int64_t{5}))));
      }())));
}

/// Map of every local label key of `imap[i..n)` to its instruction index.
// local
[[nodiscard]] XaiStrIntMap xav_amir_tsv_lbl_idx(XaiInstVec imap, int64_t i, int64_t n, XaiStrIntMap m) {
  if (i >= n) {
    return m;
  } else {
    const auto ins = al_at(imap, i);
    return xav_amir_tsv_lbl_idx(
      imap,
      al_fx_add(i, int64_t{1}),
      n,
      al_if((al_head(ins) == int64_t{0}), [&]() { return al_put(m, xav_lbl_key(xav_i1(ins)), i); }, [&]() { return m; })
    );
  }
}

/// True when GPR bit `rb` is dead on every path from `i`: each path fully rewrites it (never cmov, setcc or another
/// partial write) or ends in `ud2`, a `ret` that returns no register of `rret` (xav-amir-tsv-ret-mask), or a runtime
/// tail transfer whose xav-amir-rt-use-mask omits it, before any read. A store that may write the multi-value count or
/// marker (xav-amir-tsv-mv-store-p) reads rdx/rcx/r8, a runtime call its argument mask and leaves `rb` as it was; a user
/// call or transfer, an indirect one, a jump table, any transfer to rt_unwind_return (which hands the unwind target the
/// multi-value registers too), an unknown label or running out of `fuel` fails closed. Labels already walked (`seen`)
/// count as covered, which closes loops. Returns `(values dead seen fuel)`.
// local
[[nodiscard]] std::tuple<bool, XaiIntSet, int64_t> xav_amir_tsv_dead_p(XaiInstVec imap, int64_t n, XaiStrIntMap lmap, int64_t rb, int64_t rret, int64_t i, XaiIntSet seen, int64_t fuel) {
  if ((i >= n) || (fuel <= int64_t{0})) {
    return std::make_tuple(false, seen, int64_t{0});
  } else {
    const auto ins = al_at(imap, i);
    const auto op = al_head(ins);
    if (op == int64_t{0}) {
      if (al_has(seen, i)) {
        return std::make_tuple(true, seen, fuel);
      } else {
        return xav_amir_tsv_dead_p(
          imap,
          n,
          lmap,
          rb,
          rret,
          al_fx_add(i, int64_t{1}),
          al_put(seen, i, true),
          al_fx_sub(fuel, int64_t{1})
        );
      }
    } else if (op == int64_t{21}) {
      return std::make_tuple((((rret & int64_t{65535}) & rb) == int64_t{0}), seen, fuel);
    } else if (op == int64_t{75}) {
      return std::make_tuple(true, seen, fuel);
    } else if ((op == int64_t{5}) || (op == int64_t{7}) || (op == int64_t{9})) {
      return xav_amir_tsv_dead_xfer(imap, n, lmap, rb, rret, i, ins, op, seen, fuel);
    } else if ((op == int64_t{6}) || (op == int64_t{8}) || (op == int64_t{59}) || (op == int64_t{60})) {
      return std::make_tuple(false, seen, fuel);
    } else {
      const auto [rm, wm, _xr, _xw] = xav_amir_rw_masks(ins);
      const auto rm1 = al_if(xav_amir_tsv_mv_store_p(ins, rret), [&]() { return (rm | int64_t{262}); }, [&]() { return rm; });
      if (!((rm1 & rb) == int64_t{0})) {
        return std::make_tuple(false, seen, fuel);
      } else if ((!((wm & rb) == int64_t{0})) &&
        (!((op == int64_t{76}) ||
          (op == int64_t{140}) ||
          (op == int64_t{78}) ||
          (op == int64_t{139}) ||
          (op == int64_t{53})))) {
        return std::make_tuple(true, seen, fuel);
      } else {
        return xav_amir_tsv_dead_p(
          imap,
          n,
          lmap,
          rb,
          rret,
          al_fx_add(i, int64_t{1}),
          seen,
          al_fx_sub(fuel, int64_t{1})
        );
      }
    }
  }
}

/// xav-amir-tsv-dead-p step for a direct call `(9 tgt)`, jump `(7 tgt)` or conditional jump `(5 cc tgt)` at `i`.
// local
[[nodiscard]] std::tuple<bool, XaiIntSet, int64_t> xav_amir_tsv_dead_xfer(XaiInstVec imap, int64_t n, XaiStrIntMap lmap, int64_t rb, int64_t rret, int64_t i, std::vector<AlVal> ins, int64_t op, XaiIntSet seen, int64_t fuel) {
  const auto tgt = al_if((op == int64_t{5}), [&]() { return xav_i2(ins); }, [&]() { return xav_i1(ins); });
  const auto li = al_if(((!(op == int64_t{9})) && (al_is_str(tgt) || al_truthy(fixnump(tgt)))), [&]() { return al_map_get_or(lmap, xav_lbl_key(tgt), int64_t{-1}); }, [&]() { return int64_t{-1}; });
  if ((li >= int64_t{0}) && (op == int64_t{7})) {
    return xav_amir_tsv_dead_p(imap, n, lmap, rb, rret, li, seen, al_fx_sub(fuel, int64_t{1}));
  } else if (li >= int64_t{0}) {
    const auto [ok, s2, f2] = xav_amir_tsv_dead_p(imap, n, lmap, rb, rret, li, seen, al_fx_sub(fuel, int64_t{1}));
    if (al_truthy(ok)) {
      return xav_amir_tsv_dead_p(imap, n, lmap, rb, rret, al_fx_add(i, int64_t{1}), s2, f2);
    } else {
      return std::make_tuple(false, s2, f2);
    }
  } else if (!(al_is_str(tgt) && al_string_eq_at(tgt, int64_t{0}, "rt_"))) {
    return std::make_tuple(false, seen, fuel);
  } else if (al_equal(tgt, "rt_unwind_return")) {
    return std::make_tuple(false, seen, fuel);
  } else if (!((xav_amir_rt_use_mask(tgt) & rb) == int64_t{0})) {
    return std::make_tuple(false, seen, fuel);
  } else if ((op == int64_t{7}) && al_equal(tgt, "rt_x64_wr_slow")) {
    return std::make_tuple(false, seen, fuel);
  } else if (op == int64_t{7}) {
    return std::make_tuple(true, seen, fuel);
  } else {
    return xav_amir_tsv_dead_p(
      imap,
      n,
      lmap,
      rb,
      rret,
      al_fx_add(i, int64_t{1}),
      seen,
      al_fx_sub(fuel, int64_t{1})
    );
  }
}

/// True when `imap[i..n)` has an exact reload `(2 r 5 off)` (or `seen` one already) and every one leaves `r` dead
/// (xav-amir-tsv-dead-p, `ret` returning the registers of `rret`).
// local
[[nodiscard]] bool xav_amir_tsv_reloads_dead_p(XaiInstVec imap, int64_t i, int64_t n, int64_t off, int64_t r, XaiStrIntMap lmap, int64_t rret, bool seen) {
  if (i >= n) {
    return seen;
  } else if (al_truthy([&]() -> AlVal {
    const auto ins = al_at(imap, i);
    return ((al_head(ins) == int64_t{2}) &&
      al_equal(xav_i1(ins), r) &&
      al_equal(xav_i2(ins), int64_t{5}) &&
      al_equal(xav_i3(ins), off));
  }())) {
    const auto [ok, _s, _f] = xav_amir_tsv_dead_p(
      imap,
      n,
      lmap,
      xav_bitm(r),
      rret,
      al_fx_add(i, int64_t{1}),
      AlMap{},
      int64_t{16384}
    );
    return (al_truthy(ok) &&
      xav_amir_tsv_reloads_dead_p(imap, al_fx_add(i, int64_t{1}), n, off, r, lmap, rret, true));
  } else {
    return xav_amir_tsv_reloads_dead_p(imap, al_fx_add(i, int64_t{1}), n, off, r, lmap, rret, seen);
  }
}

/// True when the spill `(3 5 off r)` at `si` of caller-saved `r` only parks r for reloads that leave r dead: the slot is
/// an aligned frame word below every GC slot a collection may scan (xav-amir-tsv-gc-hi from the declared `ngc`, so the
/// parked word, which may be any caller's dead, frame or thread-context value, is never a root), nothing else can
/// observe `[rbp + off]` (xav-amir-tsv-slot-ok-p), at least one exact reload exists after the frame setup
/// (xav-amir-tsv-frame-idx, so it reads the function's own slot), and r is dead after every such reload, so the parked
/// value reaches no use and the spill reads nothing that matters, in whichever block it sits. The x86-64 RA emits such a
/// temporary save around a hoisted computation (the `lib/sat_gen.aln` `shuffle` loop preheader parks rcx in `[rbp-80]`
/// below its 5 GC slots, just after the stack-guard block), and counting it as a read made a tail caller's dead,
/// clobbered rcx an argument.
// local
[[nodiscard]] bool xav_amir_tsv_save_p(XaiInstVec imap, int64_t si, int64_t off, int64_t r, int64_t ngc) {
  const auto n = al_len(imap);
  const auto hi = xav_amir_tsv_gc_hi(imap, int64_t{0}, n, ngc);
  return ((hi >= int64_t{0}) &&
    ((off & int64_t{7}) == int64_t{0}) &&
    (off <= al_fx_mul(int64_t{-8}, al_fx_add(hi, int64_t{2}))) &&
    al_truthy([&]() -> AlVal {
      const auto lmap = xav_amir_tsv_lbl_idx(imap, int64_t{0}, n, AlMap{});
      const auto fs = xav_amir_tsv_frame_idx(imap, int64_t{1}, si, lmap, int64_t{-1});
      return ((fs >= int64_t{0}) &&
        xav_amir_tsv_slot_ok_p(imap, int64_t{0}, n, si, off, r, lmap) &&
        xav_amir_tsv_reloads_dead_p(
          imap,
          al_fx_add(fs, int64_t{1}),
          n,
          off,
          r,
          lmap,
          xav_amir_tsv_ret_mask(imap, int64_t{0}, n, int64_t{0}),
          false
        ));
    }()));
}

/// Summarize block `[idx, end)` for conservative live-on-entry GPR reads (mask 53199: every GPR but rsp/rbp/r12/r13):
/// `(values use-mask def-mask user-callees)` where each user callee is `(tgt . avail)`, `avail` the registers the
/// block has not yet defined at the transfer. Only full writes define a register (cmov, setcc, bsf/bsr, partial and
/// implicit writes never do), and so do the two pairs that never read their destination: setcc + movzx and bsf/bsr +
/// cmove (xav-amir-bsx-cmove-p); a frame spill feeding a trap-only leaf successor (`trap-succ`), a pure ISR prologue
/// callee-save restored only in epilogue tails, or a spill whose reloads all leave the register dead
/// (xav-amir-tsv-save-p) is no use. A multi-value count store `(71 216 r)` or `(150 216 K)` uses the
/// rdx/rcx/r8 registers its count returns (all three when the count is not an adjacent constant), since a caller reads
/// them as values after the call.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_amir_blk_arg_sum(XaiInstVec imap, int64_t idx, int64_t end, XaiStrIntMap l2b, bool is_jtbl, bool trap_succ, bool entry_p, int64_t ngc, int64_t used, int64_t defd, std::vector<AlVal> callees) {
  if (idx >= end) {
    return std::make_tuple(used, defd, callees);
  } else {
    const auto ins = al_at(imap, idx);
    const auto op = al_head(ins);
    const auto avail = (int64_t{53199} & (defd ^ int64_t{65535}));
    const auto xar_case_k = op;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{5}:
        case int64_t{6}:
        case int64_t{7}:
        case int64_t{8}:
        {
          if (al_has(l2b, xav_lbl_key(al_if(((op == int64_t{5}) || (op == int64_t{6})), [&]() { return xav_i2(ins); }, [&]() { return xav_i1(ins); })))) {
            return xav_amir_blk_arg_sum(
              imap,
              al_fx_add(idx, int64_t{1}),
              end,
              l2b,
              is_jtbl,
              trap_succ,
              entry_p,
              ngc,
              used,
              defd,
              callees
            );
          } else {
            return xav_amir_blk_arg_xfer(
              imap,
              ins,
              idx,
              end,
              l2b,
              is_jtbl,
              trap_succ,
              entry_p,
              ngc,
              used,
              defd,
              callees,
              avail
            );
          }
        }
        case int64_t{9}:
        case int64_t{59}:
        case int64_t{60}:
        {
          return xav_amir_blk_arg_xfer(
            imap,
            ins,
            idx,
            end,
            l2b,
            is_jtbl,
            trap_succ,
            entry_p,
            ngc,
            used,
            defd,
            callees,
            avail
          );
        }
        case int64_t{21}:
        {
          return xav_amir_blk_arg_sum(
            imap,
            al_fx_add(idx, int64_t{1}),
            end,
            l2b,
            is_jtbl,
            trap_succ,
            entry_p,
            ngc,
            (used | (int64_t{1} & avail)),
            defd,
            callees
          );
        }
        case int64_t{18}:
        {
          if ((al_fx_add(idx, int64_t{20}) == end) &&
            al_truthy(xav_amir_catch_arena_unwind_p(imap, idx, end))) {
            return std::make_tuple((used | (int64_t{512} & avail)), defd, callees);
          } else {
            return xav_amir_blk_arg_plain(
              imap,
              ins,
              op,
              idx,
              end,
              l2b,
              is_jtbl,
              trap_succ,
              entry_p,
              ngc,
              used,
              defd,
              callees,
              avail
            );
          }
        }
        case int64_t{4}:
        {
          if ((al_fx_add(idx, int64_t{11}) == end) &&
            al_truthy(xav_amir_catch_ret_tail_p(imap, idx, end))) {
            const auto k = xav_i2(ins);
            const auto rm = [&]() -> AlVal {
              if (k >= int64_t{4}) {
                return int64_t{902};
              } else if (k == int64_t{3}) {
                return int64_t{646};
              } else {
                return int64_t{644};
              }
            }();
            return std::make_tuple((used | (rm & avail)), defd, callees);
          } else {
            return xav_amir_blk_arg_plain(
              imap,
              ins,
              op,
              idx,
              end,
              l2b,
              is_jtbl,
              trap_succ,
              entry_p,
              ngc,
              used,
              defd,
              callees,
              avail
            );
          }
        }
        case int64_t{71}:
        {
          if (al_equal(xav_i1(ins), int64_t{216})) {
            const auto r = xav_i2(ins);
            const auto prv = al_if((idx > int64_t{0}), [&]() { return al_at(imap, al_fx_sub(idx, int64_t{1})); }, [&]() { return nullptr; });
            const auto k = [&]() -> AlVal {
              if (al_is_pair(prv) &&
                (al_head(prv) == int64_t{4}) &&
                al_equal(xav_i1(prv), r) &&
                al_truthy(fixnump(xav_i2(prv)))) {
                return xav_i2(prv);
              } else {
                return int64_t{4};
              }
            }();
            const auto rm = (xav_bitm(r) | xav_amir_mv_need_mask(k));
            return xav_amir_blk_arg_sum(
              imap,
              al_fx_add(idx, int64_t{1}),
              end,
              l2b,
              is_jtbl,
              trap_succ,
              entry_p,
              ngc,
              (used | (rm & avail)),
              defd,
              callees
            );
          } else {
            return xav_amir_blk_arg_plain(
              imap,
              ins,
              op,
              idx,
              end,
              l2b,
              is_jtbl,
              trap_succ,
              entry_p,
              ngc,
              used,
              defd,
              callees,
              avail
            );
          }
        }
        case int64_t{150}:
        {
          if (al_equal(xav_i1(ins), int64_t{216})) {
            const auto iv = xav_i2(ins);
            const auto rm = xav_amir_mv_need_mask(al_if(al_truthy(fixnump(iv)), [&]() { return iv; }, [&]() { return int64_t{4}; }));
            return xav_amir_blk_arg_sum(
              imap,
              al_fx_add(idx, int64_t{1}),
              end,
              l2b,
              is_jtbl,
              trap_succ,
              entry_p,
              ngc,
              (used | (rm & avail)),
              defd,
              callees
            );
          } else {
            return xav_amir_blk_arg_plain(
              imap,
              ins,
              op,
              idx,
              end,
              l2b,
              is_jtbl,
              trap_succ,
              entry_p,
              ngc,
              used,
              defd,
              callees,
              avail
            );
          }
        }
        case int64_t{140}:
        {
          if ((al_fx_add(idx, int64_t{1}) < end) &&
            al_truthy(xav_amir_setcc_zext_p(al_at(imap, al_fx_add(idx, int64_t{1})), ins))) {
            return xav_amir_blk_arg_sum(
              imap,
              al_fx_add(idx, int64_t{2}),
              end,
              l2b,
              is_jtbl,
              trap_succ,
              entry_p,
              ngc,
              used,
              (defd | (xav_bitm(xav_i2(ins)) & int64_t{53199})),
              callees
            );
          } else {
            return xav_amir_blk_arg_plain(
              imap,
              ins,
              op,
              idx,
              end,
              l2b,
              is_jtbl,
              trap_succ,
              entry_p,
              ngc,
              used,
              defd,
              callees,
              avail
            );
          }
        }
        case int64_t{78}:
        case int64_t{139}:
        {
          if ((al_fx_add(idx, int64_t{1}) < end) &&
            al_truthy(xav_amir_bsx_cmove_p(al_at(imap, al_fx_add(idx, int64_t{1})), ins))) {
            const auto rm = (xav_bitm(xav_i2(ins)) | xav_bitm(al_nth(int64_t{3}, al_at(imap, al_fx_add(idx, int64_t{1})))));
            return xav_amir_blk_arg_sum(
              imap,
              al_fx_add(idx, int64_t{2}),
              end,
              l2b,
              is_jtbl,
              trap_succ,
              entry_p,
              ngc,
              (used | (rm & avail)),
              (defd | (xav_bitm(xav_i1(ins)) & int64_t{53199})),
              callees
            );
          } else {
            return xav_amir_blk_arg_plain(
              imap,
              ins,
              op,
              idx,
              end,
              l2b,
              is_jtbl,
              trap_succ,
              entry_p,
              ngc,
              used,
              defd,
              callees,
              avail
            );
          }
        }
        case int64_t{3}:
        {
          if (al_equal(xav_i1(ins), int64_t{5}) &&
            (trap_succ ||
              (al_truthy(fixnump(xav_i2(ins))) &&
                al_truthy(fixnump(xav_i3(ins))) &&
                (!((xav_bitm(xav_i3(ins)) & int64_t{4038}) == int64_t{0})) &&
                ((entry_p &&
                    xav_amir_isr_pro_ok_p(imap, int64_t{0}, idx, xav_i2(ins)) &&
                    xav_amir_isr_slot_ok_p(
                      imap,
                      al_fx_add(idx, int64_t{1}),
                      al_len(imap),
                      idx,
                      xav_i2(ins),
                      xav_i3(ins),
                      false
                    )) ||
                  ((!((xav_bitm(xav_i3(ins)) & avail) == int64_t{0})) &&
                    xav_amir_tsv_save_p(imap, idx, xav_i2(ins), xav_i3(ins), ngc)))))) {
            return xav_amir_blk_arg_sum(
              imap,
              al_fx_add(idx, int64_t{1}),
              end,
              l2b,
              is_jtbl,
              trap_succ,
              entry_p,
              ngc,
              used,
              defd,
              callees
            );
          } else {
            return xav_amir_blk_arg_plain(
              imap,
              ins,
              op,
              idx,
              end,
              l2b,
              is_jtbl,
              trap_succ,
              entry_p,
              ngc,
              used,
              defd,
              callees,
              avail
            );
          }
        }
        default: break;
      }
    }
    return xav_amir_blk_arg_plain(
      imap,
      ins,
      op,
      idx,
      end,
      l2b,
      is_jtbl,
      trap_succ,
      entry_p,
      ngc,
      used,
      defd,
      callees,
      avail
    );
  }
}

/// xav-amir-blk-arg-sum step for a non-local transfer (xav-amir-xfer-arg-use): its argument uses, return-register
/// definitions and user callee edge.
// local
[[nodiscard]] AlVal xav_amir_blk_arg_xfer(XaiInstVec imap, std::vector<AlVal> ins, int64_t idx, int64_t end, XaiStrIntMap l2b, bool is_jtbl, bool trap_succ, bool entry_p, int64_t ngc, int64_t used, int64_t defd, std::vector<AlVal> callees, int64_t avail) {
  const auto [rm, dm, callee] = xav_amir_xfer_arg_use(imap, ins, idx, is_jtbl);
  return xav_amir_blk_arg_sum(
    imap,
    al_fx_add(idx, int64_t{1}),
    end,
    l2b,
    is_jtbl,
    trap_succ,
    entry_p,
    ngc,
    (used | (rm & avail)),
    (defd | (dm & int64_t{53199})),
    al_if(al_is_null(callee), [&]() { return callees; }, [&]() { return al_cons(al_cons(callee, avail), callees); })
  );
}

/// xav-amir-blk-arg-sum step for any other instruction: its GPR reads are uses, and only a full write (never cmov,
/// setcc, bsf/bsr or syscall) defines its destination.
// local
[[nodiscard]] AlVal xav_amir_blk_arg_plain(XaiInstVec imap, std::vector<AlVal> ins, int64_t op, int64_t idx, int64_t end, XaiStrIntMap l2b, bool is_jtbl, bool trap_succ, bool entry_p, int64_t ngc, int64_t used, int64_t defd, std::vector<AlVal> callees, int64_t avail) {
  const auto [rm, wm, _xr, _xw] = xav_amir_rw_masks(ins);
  const auto full_w = (!((op == int64_t{76}) ||
    (op == int64_t{140}) ||
    (op == int64_t{78}) ||
    (op == int64_t{139}) ||
    (op == int64_t{53})));
  return xav_amir_blk_arg_sum(
    imap,
    al_fx_add(idx, int64_t{1}),
    end,
    l2b,
    is_jtbl,
    trap_succ,
    entry_p,
    ngc,
    (used | (rm & avail)),
    al_if(al_truthy(full_w), [&]() { return (defd | (wm & int64_t{53199})); }, [&]() { return defd; }),
    callees
  );
}

/// Summarize every block `b` in `[b, nb)` of one MIR function into `!vec` slot `b` = `(vec use-mask def-mask succs callees)`.
// local
// !unique: acc: (!vec any)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xav_amir_fn_arg_blks(int64_t b, int64_t nb, XaiBlkVec bmap, XaiInstVec imap, std::vector<AlVal> llist, XaiStrIntMap l2b, std::string fn_name, int64_t ngc, bool has_jtbl, XaiJtblMap jtbl_map, std::vector<AlVal> acc, bool acyc, std::vector<AlVal> cl) {
  if (b >= nb) {
    return std::make_tuple(true, acc, acyc, cl);
  } else {
    const auto [succs, is_jtbl, err, _dt] = xav_amir_block_succs(b, nb, bmap, imap, llist, l2b, fn_name, has_jtbl, jtbl_map);
    if (!al_is_null(err)) {
      return xav_amir_fn_arg_blks(
        al_fx_add(b, int64_t{1}),
        nb,
        bmap,
        imap,
        llist,
        l2b,
        fn_name,
        ngc,
        has_jtbl,
        jtbl_map,
        al_put(acc, b, std::vector<AlVal>{int64_t{53199}, int64_t{0}, nullptr, nullptr}),
        acyc,
        cl
      );
    } else {
      const auto br = al_at(bmap, b);
      const auto trap_succ = al_and(
        al_is_pair(succs),
        [&]() -> AlVal {
          return al_and(
            al_is_null(al_tail(succs)),
            [&]() -> AlVal {
              return [&]() -> AlVal {
                const auto sbr = al_at(bmap, al_head(succs));
                return xav_amir_trap_leaf_blk_p(imap, al_head(sbr), al_tail(sbr), false);
              }();
            }
          );
        }
      );
      const auto [u, d, cs] = xav_amir_blk_arg_sum(
        imap,
        al_head(br),
        al_tail(br),
        l2b,
        al_truthy(is_jtbl),
        al_truthy(trap_succ),
        (b == int64_t{0}),
        ngc,
        int64_t{0},
        int64_t{0},
        {}
      );
      return xav_amir_fn_arg_blks(
        al_fx_add(b, int64_t{1}),
        nb,
        bmap,
        imap,
        llist,
        l2b,
        fn_name,
        ngc,
        has_jtbl,
        jtbl_map,
        al_put(acc, b, std::vector<AlVal>{u, d, succs, cs}),
        (acyc && xav_amir_succs_after_p(succs, b)),
        [&]() -> AlVal {
          const auto cl1 = al_if(al_is_null(cs), [&]() { return cl; }, [&]() { return xav_amir_cs_tgts(cs, cl); });
          if (xav_amir_has_blk_p(succs, int64_t{0})) {
            return al_cons(fn_name, cl1);
          } else {
            return cl1;
          }
        }()
      );
    }
  }
}

/// True when block id `k` is in `succs`.
// local
[[nodiscard]] bool xav_amir_has_blk_p(XaiIntList succs, int64_t k) {
  if (al_is_null(succs)) {
    return false;
  } else if (al_head(succs) == k) {
    return true;
  } else {
    return xav_amir_has_blk_p(al_tail(succs), k);
  }
}

/// True when every successor block id in `succs` is greater than `b` (no back edge or self loop).
// local
[[nodiscard]] bool xav_amir_succs_after_p(XaiIntList succs, int64_t b) {
  if (al_is_null(succs)) {
    return true;
  } else if (al_head(succs) <= b) {
    return false;
  } else {
    return xav_amir_succs_after_p(al_tail(succs), b);
  }
}

/// Live-on-entry mask of block 0 under the current callee masks using a flat `!i64-vec` (slot `nb` = changed flag).
// local
[[nodiscard]] int64_t xav_amir_fn_live_in(int64_t nb, std::vector<AlVal> bsum, XaiStrIntMap masks, bool acyc) {
  if (nb <= int64_t{0}) {
    return int64_t{0};
  } else if (acyc) {
    return al_at_c<0>(xav_amir_fn_liveness_pass(
      al_fx_sub(nb, int64_t{1}),
      nb,
      bsum,
      masks,
      al_i64_vec_make(al_fx_add(nb, int64_t{1}), int64_t{0})
    ));
  } else {
    return xav_amir_fn_liveness_fix(
      nb,
      bsum,
      masks,
      al_i64_vec_make(al_fx_add(nb, int64_t{1}), int64_t{0}),
      al_fx_add(int64_t{24}, nb)
    );
  }
}

/// Union the live-in masks `lin` (borrowed `&i64-vec`) of successor blocks `succs`.
// local
[[nodiscard]] int64_t xav_amir_succ_live_or(XaiIntList succs, const std::vector<int64_t>& lin, int64_t acc) {
  if (al_is_null(succs)) {
    return acc;
  } else {
    return xav_amir_succ_live_or(al_tail(succs), lin, (acc | al_vec_ref(lin, al_head(succs))));
  }
}

/// Fold the current callee masks `masks` over one block's `(tgt . avail)` callee list.
// local
[[nodiscard]] int64_t xav_amir_arg_edges_or(std::vector<AlVal> cs, XaiStrIntMap masks, int64_t acc) {
  if (al_list_empty(cs)) {
    return acc;
  } else {
    const auto c = al_head(cs);
    return xav_amir_arg_edges_or(
      al_tail(cs),
      masks,
      (acc | (al_map_get_or(masks, al_head(c), int64_t{53199}) & al_tail(c)))
    );
  }
}

/// One in-place backward liveness pass over blocks `b` down to 0 on `!i64-vec` `lin` (sets `lin[nb] = 1` on change).
// local
// !unique: lin: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> xav_amir_fn_liveness_pass(int64_t b, int64_t nb, std::vector<AlVal> bsum, XaiStrIntMap masks, std::vector<int64_t> lin) {
  if (b < int64_t{0}) {
    return lin;
  } else {
    const auto v = al_at(bsum, b);
    const auto cs = al_at_c<3>(v);
    const auto u = al_if(al_is_null(cs), [&]() { return al_at_c<0>(v); }, [&]() { return xav_amir_arg_edges_or(cs, masks, al_at_c<0>(v)); });
    const auto nv = (u | (xav_amir_succ_live_or(al_at_c<2>(v), lin, int64_t{0}) & (int64_t{53199} & (al_at_c<1>(v) ^ int64_t{65535}))));
    const auto ov = al_vec_ref(lin, b);
    if (nv == ov) {
      return xav_amir_fn_liveness_pass(al_fx_sub(b, int64_t{1}), nb, bsum, masks, lin);
    } else {
      return xav_amir_fn_liveness_pass(
        al_fx_sub(b, int64_t{1}),
        nb,
        bsum,
        masks,
        al_vec_set(al_vec_set(lin, b, nv), nb, int64_t{1})
      );
    }
  }
}

/// Iterate intra-procedural liveness to its fixed point in place on `!i64-vec` and return block 0's live-in mask.
// local
// !unique: lin: !i64-vec
[[nodiscard]] int64_t xav_amir_fn_liveness_fix(int64_t nb, std::vector<AlVal> bsum, XaiStrIntMap masks, std::vector<int64_t> lin, int64_t steps) {
  if (steps <= int64_t{0}) {
    return int64_t{53199};
  } else {
    const std::vector<int64_t> lin2 = xav_amir_fn_liveness_pass(
      al_fx_sub(nb, int64_t{1}),
      nb,
      bsum,
      masks,
      al_vec_set(lin, nb, int64_t{0})
    ); // !unique
    if (al_vec_ref(lin2, nb) == int64_t{1}) {
      return xav_amir_fn_liveness_fix(nb, bsum, masks, lin2, al_fx_sub(steps, int64_t{1}));
    } else {
      return al_at_c<0>(lin2);
    }
  }
}

/// True when some block in `[b, nb)` has a user callee.
// local
[[nodiscard]] bool xav_amir_fn_has_callees_p(int64_t b, int64_t nb, std::vector<AlVal> bsum) {
  if (b >= nb) {
    return false;
  } else if (!(al_is_null(al_at_c<3>(al_at(bsum, b))))) {
    return true;
  } else {
    return xav_amir_fn_has_callees_p(al_fx_add(b, int64_t{1}), nb, bsum);
  }
}

/// Minimum straight-line MV count over every `ret` of a function and its non-local tail callees: (values k callees);
/// an indirect tail jump that is no verified jump-table dispatch, or a tail transfer into the runtime, proves only 1.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xav_amir_fn_mv_scan(XaiInstVec imap, int64_t i, int64_t n, XaiStrIntMap l2b, int64_t mink, std::vector<AlVal> tcallees) {
  if ((i >= n) || (mink <= int64_t{1})) {
    return std::make_tuple(mink, tcallees);
  } else {
    const auto ins = al_at(imap, i);
    const auto op = al_head(ins);
    if (op == int64_t{21}) {
      const auto k = xav_amir_ret_mv_k_loop(
        imap,
        al_fx_sub(i, int64_t{1}),
        int64_t{16},
        false,
        false,
        int64_t{0}
      );
      return xav_amir_fn_mv_scan(
        imap,
        al_fx_add(i, int64_t{1}),
        n,
        l2b,
        al_if((k < mink), [&]() { return k; }, [&]() { return mink; }),
        tcallees
      );
    } else if ((op == int64_t{7}) || (op == int64_t{8}) || (op == int64_t{5}) || (op == int64_t{6})) {
      const auto tgt = al_if(((op == int64_t{5}) || (op == int64_t{6})), [&]() { return xav_i2(ins); }, [&]() { return xav_i1(ins); });
      if (al_has(l2b, xav_lbl_key(tgt)) || al_truthy(xav_trap_label_p(tgt))) {
        return xav_amir_fn_mv_scan(imap, al_fx_add(i, int64_t{1}), n, l2b, mink, tcallees);
      } else if (al_is_str(tgt) && (!(al_string_eq_at(tgt, int64_t{0}, "rt_")))) {
        return xav_amir_fn_mv_scan(
          imap,
          al_fx_add(i, int64_t{1}),
          n,
          l2b,
          mink,
          al_cons(tgt, tcallees)
        );
      } else {
        return std::make_tuple(int64_t{1}, nullptr);
      }
    } else if (op == int64_t{60}) {
      const auto [_jl, tlbl] = xav_amir_jtbl_load_site(
        imap,
        int64_t{0},
        al_fx_sub(i, int64_t{1}),
        xav_i1(ins),
        int64_t{3}
      );
      if (al_is_null(tlbl)) {
        return std::make_tuple(int64_t{1}, nullptr);
      } else {
        return xav_amir_fn_mv_scan(imap, al_fx_add(i, int64_t{1}), n, l2b, mink, tcallees);
      }
    } else {
      return xav_amir_fn_mv_scan(imap, al_fx_add(i, int64_t{1}), n, l2b, mink, tcallees);
    }
  }
}

/// Targets of one block's `(tgt . avail)` callee list consed onto `acc`, a self transfer included (a function that
/// reads r10 and calls or jumps to itself is a closure-environment sink, xav-amir-env-callers).
// local
[[nodiscard]] std::vector<AlVal> xav_amir_cs_tgts(std::vector<AlVal> cs, auto acc) {
  if (al_list_empty(cs)) {
    return al_narrow<std::vector<AlVal>>(acc);
  } else {
    return xav_amir_cs_tgts(al_tail(cs), al_cons(al_head(al_head(cs)), acc));
  }
}

/// Per-function pre-pass: index one well-formed MIR function entry (kept in `icache` for xav-amir-verify-fn) and fold
/// its argument-liveness block summaries, local live-in mask and MV-count scan into `(masks cfgs mvmap edges)`, and
/// its references to other user functions (direct transfers, lea-rip entry addresses) and static closure records into
/// `xrefs` as `(fn callees erefs crefs)` (xav-amir-env-callers, xav-env-ungrounded, xav-sclo-roots).
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal, AlVal> xav_amir_interproc_fn(auto fe, XaiStrIntMap masks, std::vector<AlVal> cfgs, XaiStrIntMap mvmap, std::vector<AlVal> edges, AlMap icache, std::vector<AlVal> xrefs) {
  const auto fn_name = al_str(al_nth(int64_t{0}, fe));
  const auto idx_res = xav_index_fn(al_nth(int64_t{4}, fe));
  const auto n = al_nth(int64_t{0}, idx_res);
  const auto imap = al_nth(int64_t{1}, idx_res);
  const auto bmap = al_nth(int64_t{2}, idx_res);
  const auto nb = al_nth(int64_t{3}, idx_res);
  const auto l2b = al_nth(int64_t{4}, idx_res);
  const auto llist = al_nth(int64_t{5}, idx_res);
  const auto has_jtbl = (xav_list_len(fe) == int64_t{6});
  const auto jmap = [&]() -> AlVal {
    if (al_truthy(has_jtbl)) {
      const auto [jok, _je, jm, _cl] = xav_amir_build_jtbl_map(al_nth(int64_t{5}, fe), l2b, fn_name, AlMap{}, AlMap{});
      if (al_truthy(jok)) {
        return jm;
      } else {
        return AlMap{};
      }
    } else {
      return AlMap{};
    }
  }();
  const auto [ok_s, bsum, acyc, cl] = xav_amir_fn_arg_blks(
    int64_t{0},
    nb,
    bmap,
    imap,
    llist,
    l2b,
    fn_name,
    al_nth(int64_t{1}, fe),
    al_truthy(has_jtbl),
    jmap,
    al_vec_make(nb, nullptr),
    true,
    {}
  );
  const auto [mk, tcs] = xav_amir_fn_mv_scan(imap, int64_t{0}, n, l2b, int64_t{5}, {});
  const auto m0 = al_if(al_truthy(ok_s), [&]() { return xav_amir_fn_live_in(nb, bsum, masks, al_truthy(acyc)); }, [&]() { return int64_t{53199}; });
  const auto init_k = [&]() -> AlVal {
    if (mk <= int64_t{1}) {
      return int64_t{1};
    } else if (mk > int64_t{4}) {
      if (al_is_null(tcs)) {
        return int64_t{1};
      } else {
        return int64_t{4};
      }
    } else {
      return mk;
    }
  }();
  const auto er = al_nth(int64_t{9}, idx_res);
  const auto cr = al_nth(int64_t{10}, idx_res);
  return std::make_tuple(al_put(masks, fn_name, m0), al_if((al_truthy(ok_s) && xav_amir_fn_has_callees_p(int64_t{0}, nb, bsum)), [&]() { return al_cons(al_list(fn_name, nb, bsum, acyc), cfgs); }, [&]() { return cfgs; }), al_if((init_k > int64_t{1}), [&]() { return al_put(mvmap, fn_name, init_k); }, [&]() { return mvmap; }), al_if(((init_k > int64_t{1}) && (!al_is_null(tcs))), [&]() { return al_cons(al_cons(fn_name, tcs), edges); }, [&]() { return edges; }), al_put(icache, fn_name, idx_res), al_if((al_is_null(cl) && al_is_null(er) && al_is_null(cr)), [&]() { return xrefs; }, [&]() { return al_cons(al_list(fn_name, cl, er, cr), xrefs); }));
}

/// Run the Analysis 1 bounds check (xav-amir-fn-bounds-err with the local labels of `llmaps`, rt context `bx` =
/// `(fn-entries code-lbls strict-p)`) and then xav-amir-interproc-fn over every function entry in order, so each
/// function's code is walked while it is cache-hot and the summaries only ever read operands that passed the check:
/// (values berr masks cfgs mvmap edges icache xrefs), berr the first bounds error (the walk stops there).
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal, AlVal, AlVal> xav_amir_interproc_init(std::vector<AlVal> fents, std::vector<AlVal> llmaps, std::vector<AlVal> bx, XaiStrIntMap masks, std::vector<AlVal> cfgs, XaiStrIntMap mvmap, std::vector<AlVal> edges, AlMap icache, std::vector<AlVal> xrefs) {
  if (al_list_empty(fents)) {
    return std::make_tuple(nullptr, masks, cfgs, mvmap, edges, icache, xrefs);
  } else {
    const auto berr = xav_amir_fn_bounds_err(
      al_head(fents),
      al_if(al_is_pair(llmaps), [&]() { return al_head(llmaps); }, [&]() { return nullptr; }),
      al_nth(int64_t{0}, bx),
      al_nth(int64_t{1}, bx),
      al_nth(int64_t{2}, bx),
      al_if((xav_list_len(bx) >= int64_t{4}), [&]() { return al_nth(int64_t{3}, bx); }, [&]() { return nullptr; })
    );
    if (!al_is_null(berr)) {
      return std::make_tuple(berr, masks, cfgs, mvmap, edges, icache, xrefs);
    } else {
      const auto [m1, c1, v1, e1, i1, x1] = xav_amir_interproc_fn(al_head(fents), masks, cfgs, mvmap, edges, icache, xrefs);
      return xav_amir_interproc_init(
        al_tail(fents),
        al_if(al_is_pair(llmaps), [&]() { return al_tail(llmaps); }, [&]() { return nullptr; }),
        bx,
        m1,
        c1,
        v1,
        e1,
        i1,
        x1
      );
    }
  }
}

/// One inter-procedural least-fixed-point pass of the argument masks over the summaries `cfgs`: (values masks chg).
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xav_amir_arg_masks_pass(std::vector<AlVal> cfgs, XaiStrIntMap masks, bool chg) {
  if (al_list_empty(cfgs)) {
    return std::make_tuple(masks, chg);
  } else {
    const auto e = al_head(cfgs);
    const auto fn = al_nth(int64_t{0}, e);
    const auto ov = al_map_get_or(masks, fn, int64_t{0});
    const auto nv = (ov | xav_amir_fn_live_in(
      al_nth(int64_t{1}, e),
      al_nth(int64_t{2}, e),
      masks,
      al_truthy(al_nth(int64_t{3}, e))
    ));
    if (nv == ov) {
      return xav_amir_arg_masks_pass(al_tail(cfgs), masks, chg);
    } else {
      return xav_amir_arg_masks_pass(al_tail(cfgs), al_put(masks, fn, nv), true);
    }
  }
}

/// Set every function of `cfgs` to the all-GPR mask 53199 (fail closed when the fixed point is not reached).
// local
[[nodiscard]] XaiStrIntMap xav_amir_arg_masks_top(std::vector<AlVal> cfgs, XaiStrIntMap masks) {
  if (al_list_empty(cfgs)) {
    return masks;
  } else {
    return xav_amir_arg_masks_top(
      al_tail(cfgs),
      al_put(masks, al_nth(int64_t{0}, al_head(cfgs)), int64_t{53199})
    );
  }
}

/// Iterate the argument masks to their least fixed point; each pass grows some mask by a bit, so 16 bits per function
/// plus one bound it, and an unconverged result fails closed to 53199 for every function with callees.
// local
[[nodiscard]] XaiStrIntMap xav_amir_arg_masks_fix(std::vector<AlVal> cfgs, XaiStrIntMap masks, int64_t steps) {
  if (steps <= int64_t{0}) {
    return xav_amir_arg_masks_top(cfgs, masks);
  } else {
    const auto [m2, chg] = xav_amir_arg_masks_pass(cfgs, masks, false);
    if (al_truthy(chg)) {
      return xav_amir_arg_masks_fix(cfgs, m2, al_fx_sub(steps, int64_t{1}));
    } else {
      return m2;
    }
  }
}

/// Minimum MV count over the tail callees `tcs` (an unknown callee counts as 1).
// local
[[nodiscard]] int64_t xav_amir_mv_min_tcs(std::vector<AlVal> tcs, XaiStrIntMap mvmap, int64_t acc) {
  if (al_list_empty(tcs) || (acc <= int64_t{1})) {
    return acc;
  } else {
    const auto ck = al_map_get_or(mvmap, al_head(tcs), int64_t{1});
    return xav_amir_mv_min_tcs(
      al_tail(tcs),
      mvmap,
      al_if((ck < acc), [&]() { return ck; }, [&]() { return acc; })
    );
  }
}

/// One greatest-fixed-point pruning pass of `fn-mv-min` over the tail-call edges: (values mvmap chg).
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xav_amir_mv_min_pass(std::vector<AlVal> edges, XaiStrIntMap mvmap, bool chg) {
  if (al_list_empty(edges)) {
    return std::make_tuple(mvmap, chg);
  } else {
    const auto e = al_head(edges);
    const auto fn = al_head(e);
    const auto ov = al_map_get_or(mvmap, fn, int64_t{1});
    const auto nv = xav_amir_mv_min_tcs(al_tail(e), mvmap, ov);
    if (nv == ov) {
      return xav_amir_mv_min_pass(al_tail(edges), mvmap, chg);
    } else {
      return xav_amir_mv_min_pass(
        al_tail(edges),
        al_if((nv <= int64_t{1}), [&]() { return al_del(mvmap, fn); }, [&]() { return al_put(mvmap, fn, nv); }),
        true
      );
    }
  }
}

/// Iterate `fn-mv-min` pruning to convergence; an unconverged result fails closed to the empty map (every count 1).
// local
[[nodiscard]] XaiStrIntMap xav_amir_mv_min_fix(std::vector<AlVal> edges, XaiStrIntMap mvmap, int64_t steps) {
  if (steps <= int64_t{0}) {
    return AlMap{};
  } else {
    const auto [m2, chg] = xav_amir_mv_min_pass(edges, mvmap, false);
    if (al_truthy(chg)) {
      return xav_amir_mv_min_fix(edges, m2, al_fx_sub(steps, int64_t{1}));
    } else {
      return m2;
    }
  }
}

/// Seed every function of the dump with mask 0 (the least-fixed-point bottom); callees outside the dump default to 53199.
/// It runs before the bounds check of xav-amir-interproc-init, so a malformed (non-list) entry is skipped here.
// local
[[nodiscard]] XaiStrIntMap xav_amir_arg_masks_seed(std::vector<AlVal> fents, XaiStrIntMap masks) {
  if (!al_is_pair(fents)) {
    return masks;
  } else if (!al_is_pair(al_head(fents))) {
    return xav_amir_arg_masks_seed(al_tail(fents), masks);
  } else {
    return xav_amir_arg_masks_seed(
      al_tail(fents),
      al_put(masks, al_str(al_nth(int64_t{0}, al_head(fents))), int64_t{0})
    );
  }
}

/// True when `masks` marks user function `lbl` of this dump as reading r10 on entry (live-on-entry bit 1024).
// local
[[nodiscard]] bool xav_amir_reads_r10_p(auto lbl, XaiStrIntMap masks) {
  return (al_is_str(lbl) &&
    al_has(masks, lbl) &&
    (!((al_get(masks, lbl) & int64_t{1024}) == int64_t{0})));
}

/// True when some target in `ts` reads r10 on entry (xav-amir-reads-r10-p).
// local
[[nodiscard]] bool xav_amir_any_r10_reader_p(std::vector<AlVal> ts, XaiStrIntMap masks) {
  if (al_list_empty(ts)) {
    return false;
  } else if (xav_amir_reads_r10_p(al_head(ts), masks)) {
    return true;
  } else {
    return xav_amir_any_r10_reader_p(al_tail(ts), masks);
  }
}

/// Functions of the `(fn callees erefs)` references `xrefs` with a direct transfer (a self transfer included) into
/// an r10-reading closure body under the final masks: CFI sinks, so their CFI words are tracked (xav-amir-verify-fn).
// local
[[nodiscard]] XaiStrSet xav_amir_env_callers(std::vector<AlVal> xrefs, XaiStrIntMap masks, XaiStrSet callers) {
  if (al_list_empty(xrefs)) {
    return callers;
  } else {
    const auto x = al_head(xrefs);
    return xav_amir_env_callers(
      al_tail(xrefs),
      masks,
      al_if(xav_amir_any_r10_reader_p(al_nth(int64_t{1}, x), masks), [&]() { return al_put(callers, al_nth(int64_t{0}, x), true); }, [&]() { return callers; })
    );
  }
}

/// Reference graph `(fn . targets)` of every function entry of `fents`, the targets its direct transfers name and the
/// entries whose exact address it takes (the `xrefs` of xav-amir-interproc-fn), for xav-env-ungrounded.
// local
[[nodiscard]] std::vector<AlVal> xav_amir_env_adjl(std::vector<AlVal> fents, AlMap xm, std::vector<AlVal> acc) {
  if (!al_is_pair(fents)) {
    return acc;
  } else {
    const auto fn = al_if(al_is_pair(al_head(fents)), [&]() { return al_str(al_nth(int64_t{0}, al_head(fents))); }, [&]() { return ""; });
    return xav_amir_env_adjl(
      al_tail(fents),
      xm,
      al_cons(al_cons(fn, al_map_get_or(xm, fn, nullptr)), acc)
    );
  }
}

/// Map from each function of `xrefs` to its callee and entry-address targets.
// local
[[nodiscard]] AlMap xav_amir_xrefs_map(std::vector<AlVal> xrefs, AlMap m) {
  if (al_list_empty(xrefs)) {
    return m;
  } else {
    const auto x = al_head(xrefs);
    return xav_amir_xrefs_map(
      al_tail(xrefs),
      al_put(m, al_nth(int64_t{0}, x), xav_append_fast(al_nth(int64_t{1}, x), al_nth(int64_t{2}, x)))
    );
  }
}

/// Functions of `fents` that read r10 on entry (xav-amir-reads-r10-p), as a set.
// local
[[nodiscard]] XaiStrSet xav_amir_r10_readers(std::vector<AlVal> fents, XaiStrIntMap masks, XaiStrSet acc) {
  if (!al_is_pair(fents)) {
    return acc;
  } else {
    const auto fn = al_if(al_is_pair(al_head(fents)), [&]() { return al_str(al_nth(int64_t{0}, al_head(fents))); }, [&]() { return ""; });
    return xav_amir_r10_readers(
      al_tail(fents),
      masks,
      al_if(xav_amir_reads_r10_p(fn, masks), [&]() { return al_put(acc, fn, true); }, [&]() { return acc; })
    );
  }
}

/// True when `lbl` names the program's synthetic top-level entry, which the runtime start code calls by name
/// (`xfn___air_top_init*`, or the XAO `xa_top_*` / `xfn_xa_top_*` init of an object module).
[[nodiscard]] bool xav_amir_top_entry_lbl_p(auto lbl) {
  return (al_is_str(lbl) &&
    ((al_string_find(lbl, "__air_top_init", int64_t{0}) >= int64_t{0}) ||
      al_string_eq_at(lbl, int64_t{0}, "xa_top_") ||
      al_string_eq_at(lbl, int64_t{0}, "xfn_xa_top_")));
}

/// True when `lbl` names an externally callable entry (`xfn:*` bare or object-prefixed, non-lambda `<objpfx>xfn_*`,
/// or C-ABI `alien_*`) whose entry or 0-capture static closure record another unit or C caller may invoke without a
/// verified closure environment (matching the cross-unit complement of xav-sclo-same-unit-p).
[[nodiscard]] bool xav_env_ext_entry_p(auto lbl) {
  return (al_is_str(lbl) &&
    (al_truthy(xav_amir_user_ns_p(lbl, "xfn:")) ||
      al_truthy(xav_str_starts_with_p(lbl, "alien_")) ||
      ((xav_amir_objpfx_len(lbl) > int64_t{0}) &&
        al_truthy(xav_amir_user_ns_p(lbl, "xfn_")) &&
        (!(al_truthy(xav_amir_user_ns_p(lbl, "xfn_lam_")))))));
}

/// True when another Tier A unit may branch to, call, or take the entry address of undefined code label `lbl`:
/// an externally callable Alien entry (xav-env-ext-entry-p), never a C-ABI `alien_*` wrapper, `rt_*`, or a
/// runtime-reserved namespace. Exact caller-side dual of xav-env-ext-entry-p.
[[nodiscard]] bool xav_env_ext_call_p(auto lbl) {
  return (al_is_str(lbl) &&
    (!(al_truthy(xav_str_starts_with_p(lbl, "rt_")))) &&
    (!(al_truthy(xav_str_starts_with_p(lbl, "alien_")))) &&
    (!al_truthy(xav_amir_rt_reserved_lbl_p(lbl))) &&
    xav_env_ext_entry_p(lbl));
}

/// True when `lbl` may be defined as a function entry in an AArch64 MIR dump: user code namespaces (`xfn_*` / `xfn:*`,
/// bare or behind an XAO object prefix), or (only for Tier B `a64-alien-s` Layer-0 leaf modules, `s-mode-p`) non-data,
/// non-local identifiers; never `rt_*`, runtime-reserved namespaces, or C/M4b trampolines (`main`, `alien_*`).
[[nodiscard]] bool xav_a64_fn_lbl_ok_p(auto lbl, bool s_mode_p) {
  return (al_is_str(lbl) &&
    (al_len(lbl) > int64_t{0}) &&
    (!(al_truthy(xav_str_starts_with_p(lbl, "rt_")))) &&
    (!al_truthy(xav_amir_rt_reserved_lbl_p(lbl))) &&
    (!al_truthy(xav_amir_rt_tramp_code_lbl_p(lbl))) &&
    al_truthy([&]() -> AlVal {
      if (s_mode_p) {
        return ((!al_truthy(xav_a64_data_lbl_p(lbl))) && (!al_truthy(xav_a64_local_lbl_p(lbl))));
      } else {
        return al_or(
          xav_amir_user_ns_p(lbl, "xfn_"),
          [&]() -> AlVal {
            return xav_amir_user_ns_p(lbl, "xfn:");
          }
        );
      }
    }()));
}

/// Reverse edges of the reference graph `adjl` (`(fn . targets)` pairs) restricted to the functions of `nset`: a map
/// from each such target to its referrers other than itself.
// local
[[nodiscard]] AlMap xav_env_rev(std::vector<AlVal> adjl, XaiStrSet nset, AlMap rev) {
  if (al_list_empty(adjl)) {
    return rev;
  } else {
    return xav_env_rev(
      al_tail(adjl),
      nset,
      xav_env_rev_tgts(al_tail(al_head(adjl)), al_head(al_head(adjl)), nset, rev)
    );
  }
}

/// xav-env-rev over the targets `ts` of function `fn`.
// local
[[nodiscard]] AlMap xav_env_rev_tgts(std::vector<AlVal> ts, auto fn, XaiStrSet nset, AlMap rev) {
  if (!al_is_pair(ts)) {
    return rev;
  } else if (al_equal(al_head(ts), fn) || (!(al_has(nset, al_head(ts))))) {
    return xav_env_rev_tgts(al_tail(ts), fn, nset, rev);
  } else {
    return xav_env_rev_tgts(
      al_tail(ts),
      fn,
      nset,
      al_put(rev, al_head(ts), al_cons(fn, al_map_get_or(rev, al_head(ts), nullptr)))
    );
  }
}

/// True when every label of `ls` is in `m`.
// local
[[nodiscard]] bool xav_env_all_in_p(std::vector<AlVal> ls, auto m) {
  if (al_list_empty(ls)) {
    return true;
  } else if (!(al_has(m, al_head(ls)))) {
    return false;
  } else {
    return xav_env_all_in_p(al_tail(ls), m);
  }
}

/// One pass of the dead-lambda greatest fixed point over the lambda names `ls`: drop from `dead` every lambda with a
/// referrer outside `dead`; (values dead changed).
// local
[[nodiscard]] std::tuple<XaiStrSet, bool> xav_env_dead_pass(std::vector<AlVal> ls, AlMap rev, XaiStrSet dead, bool chg) {
  if (al_list_empty(ls)) {
    return std::make_tuple(dead, chg);
  } else if (al_has(dead, al_head(ls)) &&
    (!(xav_env_all_in_p(
      al_narrow<std::vector<AlVal>>(al_map_get_or(rev, al_head(ls), nullptr)),
      dead
    )))) {
    return xav_env_dead_pass(al_tail(ls), rev, al_del(dead, al_head(ls)), true);
  } else {
    return xav_env_dead_pass(al_tail(ls), rev, dead, chg);
  }
}

/// Iterate xav-env-dead-pass until no lambda leaves `dead` (at most one pass per lambda plus one).
// local
[[nodiscard]] XaiStrSet xav_env_dead_fix(std::vector<AlVal> ls, AlMap rev, XaiStrSet dead, int64_t k) {
  const auto [d2, chg] = xav_env_dead_pass(ls, rev, dead, false);
  if (al_truthy(chg) && (k > int64_t{0})) {
    return xav_env_dead_fix(ls, rev, d2, al_fx_sub(k, int64_t{1}));
  } else {
    return d2;
  }
}

/// Forward closure of the grounded set `g` from the worklist `wl` over the reference map `adj`.
// local
[[nodiscard]] XaiStrSet xav_env_ground(std::vector<AlVal> wl, AlMap adj, XaiStrSet g) {
  if (al_list_empty(wl)) {
    return g;
  } else {
    const auto [g2, wl2] = xav_env_ground_tgts(
      al_narrow<std::vector<AlVal>>(al_map_get_or(adj, al_head(wl), nullptr)),
      g,
      al_tail(wl)
    );
    return xav_env_ground(wl2, adj, g2);
  }
}

/// Add the targets `ts` not yet in `g` to `g` and to the worklist `wl`: (values g wl).
// local
[[nodiscard]] std::tuple<XaiStrSet, std::vector<AlVal>> xav_env_ground_tgts(std::vector<AlVal> ts, XaiStrSet g, std::vector<AlVal> wl) {
  if (!al_is_pair(ts)) {
    return std::make_tuple(g, wl);
  } else if (al_has(g, al_head(ts))) {
    return xav_env_ground_tgts(al_tail(ts), g, wl);
  } else {
    return xav_env_ground_tgts(al_tail(ts), al_put(g, al_head(ts), true), al_cons(al_head(ts), wl));
  }
}

/// Environment readers of the reference graph `adjl` (`(fn . targets)` for every function of the dump) with no verified
/// producer: maps each refused reader name (`readers`) to `t` when it is the named program entry
/// (xav-amir-top-entry-lbl-p), an externally callable entry (xav-env-ext-entry-p), or ungrounded (no non-reader outside
/// the dead lambdas reaches it, unless dead itself), and to `'wp-top` when it is a locally grounded bare whole-program
/// top-level function (`xfn_*` outside `xfn_lam_*`, which the host can enter via its static closure record or C/lib
/// trampoline). O(V + E) apart from the dead-lambda fixpoint.
[[nodiscard]] AlMap xav_env_ungrounded(std::vector<AlVal> adjl, XaiStrSet readers) {
  const auto nset = xav_list_fold(
    [=](XaiStrSet acc, auto c) -> XaiStrSet {
      return al_put(acc, al_head(c), true);
    },
    AlMap{},
    adjl
  );
  const auto adj = xav_list_fold(
    [=](AlMap acc, auto c) -> AlMap {
      return al_put(acc, al_head(c), al_tail(c));
    },
    AlMap{},
    adjl
  );
  const auto rev = xav_env_rev(adjl, nset, {});
  const auto lams = xav_list_fold(
    [=](std::vector<AlVal> acc, auto c) -> std::vector<AlVal> {
      if (al_truthy(xav_amir_user_ns_p(al_head(c), "xfn_lam_"))) {
        return al_cons(al_head(c), acc);
      } else {
        return acc;
      }
    },
    nullptr,
    adjl
  );
  const auto dead = xav_env_dead_fix(
    lams,
    rev,
    xav_list_fold(
      [=](XaiStrSet acc, auto l) -> XaiStrSet {
        return al_put(acc, l, true);
      },
      AlMap{},
      lams
    ),
    al_fx_add(xav_list_len(lams), int64_t{1})
  );
  const auto seeds = xav_list_fold(
    [=](std::vector<AlVal> acc, auto c) -> std::vector<AlVal> {
      if (al_has(readers, al_head(c)) || al_has(dead, al_head(c))) {
        return acc;
      } else {
        return al_cons(al_head(c), acc);
      }
    },
    nullptr,
    adjl
  );
  const auto g = xav_env_ground(
    seeds,
    adj,
    xav_list_fold(
      [=](XaiStrSet acc, auto l) -> XaiStrSet {
        return al_put(acc, l, true);
      },
      AlMap{},
      seeds
    )
  );
  return xav_list_fold(
    [=](AlMap acc, auto c) -> AlMap {
      const auto fn = al_head(c);
      if (!(al_has(readers, fn))) {
        return acc;
      } else if (xav_amir_top_entry_lbl_p(fn) ||
        xav_env_ext_entry_p(fn) ||
        ((!(al_has(g, fn))) && (!(al_has(dead, fn))))) {
        return al_put(acc, fn, true);
      } else if (al_truthy(xav_amir_user_ns_p(fn, "xfn_")) &&
        (!(al_truthy(xav_amir_user_ns_p(fn, "xfn_lam_"))))) {
        return al_put(acc, fn, al_sym("wp-top"));
      } else {
        return acc;
      }
    },
    AlMap{},
    adjl
  );
}

/// True when `lbl` names a static closure record of the user namespace (`xclo_*` / `xclo:*`, bare or behind an object
/// prefix, xav-amir-user-ns-p).
[[nodiscard]] bool xav_sclo_lbl_p(auto lbl) {
  return (al_is_str(lbl) &&
    (al_truthy(xav_amir_user_ns_p(lbl, "xclo_")) || al_truthy(xav_amir_user_ns_p(lbl, "xclo:"))));
}

/// Index `k` of the `<digits>` that end `lbl` at `n` when its rest from `i` is `lam_t_<digits>` or
/// `lam_f<digits>_<digits>` (a lifted-lambda record), else -1.
// local
[[nodiscard]] int64_t xav_sclo_lam_idx(std::string lbl, int64_t i, int64_t n) {
  if (!((al_fx_add(i, int64_t{5}) < n) && al_string_eq_at(lbl, i, "lam_"))) {
    return int64_t{-1};
  } else if (al_string_eq_at(lbl, al_fx_add(i, int64_t{4}), "t_")) {
    const auto k = al_fx_add(i, int64_t{6});
    if ((k < n) && (xav_amir_digit_end(lbl, k, n) == n)) {
      return k;
    } else {
      return int64_t{-1};
    }
  } else if (al_string_eq_at(lbl, al_fx_add(i, int64_t{4}), "f")) {
    const auto e = xav_amir_digit_end(lbl, al_fx_add(i, int64_t{5}), n);
    if ((e > al_fx_add(i, int64_t{5})) &&
      (al_fx_add(e, int64_t{1}) < n) &&
      (al_at(lbl, e) == int64_t{95}) &&
      (xav_amir_digit_end(lbl, al_fx_add(e, int64_t{1}), n) == n)) {
      return al_fx_add(e, int64_t{1});
    } else {
      return int64_t{-1};
    }
  } else {
    return int64_t{-1};
  }
}

/// Function labels static closure record `lbl` may hold under the compiler's naming (the lambda body and, for an
/// `xclo_lam_*` record, also the plain `xfn_lam_*` reading, so either spelling is checked), or nil when `lbl` is no
/// static closure record (xav-sclo-lbl-p).
[[nodiscard]] std::vector<AlVal> xav_sclo_code_lbls(auto lbl) {
  if (!xav_sclo_lbl_p(lbl)) {
    return {};
  } else {
    const auto p = xav_amir_objpfx_len(lbl);
    const auto n = al_len(lbl);
    const auto pf = al_sub(lbl, int64_t{0}, p);
    const auto rest = al_sub(lbl, al_fx_add(p, int64_t{5}), n);
    if (al_string_eq_at(lbl, p, "xclo:")) {
      return std::vector<AlVal>{al_cat(pf, "xfn:", rest)};
    } else {
      const auto k = xav_sclo_lam_idx(al_narrow<std::string>(lbl), al_fx_add(p, int64_t{5}), n);
      const auto direct = al_cat(pf, "xfn_", rest);
      if (k < int64_t{0}) {
        return std::vector<AlVal>{direct};
      } else {
        return std::vector<AlVal>{al_cat(pf, "xfn_lam_", al_sub(lbl, k, n)), direct};
      }
    }
  }
}

/// First label of `ls` in `m`, or nil.
// local
[[nodiscard]] AlVal xav_sclo_first_in(auto ls, auto m) {
  if (al_is_null(ls)) {
    return nullptr;
  } else if (al_has(m, al_head(ls))) {
    return al_head(ls);
  } else {
    return xav_sclo_first_in(al_tail(ls), m);
  }
}

/// True when static closure record `lbl` must hold a function of the dump itself: any lambda record (`<pfx>xclo_lam_*`,
/// since the entire lambda namespace is private to its unit and never externally callable) or an unprefixed `xclo_*`
/// record. Exact complement of xav-env-ext-entry-p on user static closure records: only non-lambda `<pfx>xclo_*` or
/// exported `xclo:` records may name code outside the dump in Tier A.
// local
[[nodiscard]] bool xav_sclo_same_unit_p(std::string lbl) {
  const auto p = xav_amir_objpfx_len(lbl);
  return (al_string_eq_at(lbl, p, "xclo_") &&
    ((p == int64_t{0}) || al_string_eq_at(lbl, p, "xclo_lam_")));
}

/// Why the dump may not materialize static closure record `lbl`, or nil: its function (xav-sclo-code-lbls) reads the
/// closure environment register `env` on entry (`readers`), or it is none of the dump's functions `fns` while the record
/// is a same-unit one (xav-sclo-same-unit-p) or Tier B (`strict-p`) is on. In Tier A a top-level record of another unit
/// names an externally callable entry (xav-env-ext-entry-p), which that unit forbids from reading the environment.
[[nodiscard]] std::optional<std::string> xav_sclo_err(auto lbl, auto fns, XaiStrSet readers, std::string env, bool strict_p) {
  const auto cs = xav_sclo_code_lbls(lbl);
  const auto rd = xav_sclo_first_in(cs, readers);
  if (al_list_empty(cs)) {
    return std::nullopt;
  } else if (!al_is_null(rd)) {
    return al_cat("static closure record ", lbl, " materialized for ", rd, ", which reads ", env, " as its closure environment (its captured slots lie past the 0-capture static record)");
  } else if (al_is_null(xav_sclo_first_in(cs, fns)) &&
    (strict_p || xav_sclo_same_unit_p(al_narrow<std::string>(lbl)))) {
    return al_cat("static closure record ", lbl, " of a function this dump does not define");
  } else {
    return std::nullopt;
  }
}

/// First refusal (xav-sclo-err) among the static closure labels `ls` (a function's lea-rip `(idx . lbl)` records when
/// `pairs`, else its AArch64 transfer and `adr-lbl` targets, of which only static closure records count), or nil.
// local
[[nodiscard]] std::optional<std::string> xav_sclo_first_err(std::vector<AlVal> ls, bool pairs, auto fns, XaiStrSet readers, std::string env, bool strict_p) {
  if (al_list_empty(ls)) {
    return std::nullopt;
  } else {
    const auto l = al_if(pairs, [&]() { return al_tail(al_head(ls)); }, [&]() { return al_head(ls); });
    const auto e = al_if((al_is_str(l) && (al_string_find(l, "xclo", int64_t{0}) >= int64_t{0})), [&]() { return xav_sclo_err(l, fns, readers, env, strict_p); }, [&]() { return nullptr; });
    if (al_is_null(e)) {
      return xav_sclo_first_err(al_tail(ls), pairs, fns, readers, env, strict_p);
    } else if (pairs) {
      return al_cat("@", al_str(al_head(al_head(ls))), ": ", e);
    } else {
      return al_cat(": ", e);
    }
  }
}

/// Environment roots `roots` (xav-env-ungrounded) plus every function of `refs` (`(fn . labels)` pairs, see
/// xav-sclo-first-err) that materializes a refused static closure record, mapped to its diagnostic suffix; a function
/// already rejected as a root keeps that diagnostic (xav-amir-verify-fn, xav-a64-verify-fns-loop report both after
/// the function's own body verifies).
[[nodiscard]] AlMap xav_sclo_roots(std::vector<AlVal> refs, bool pairs, auto fns, XaiStrSet readers, std::string env, bool strict_p, auto roots) {
  if (al_list_empty(refs)) {
    return al_narrow<AlMap>(roots);
  } else {
    const auto fn = al_head(al_head(refs));
    const auto e = al_if(al_has(roots, fn), [&]() { return nullptr; }, [&]() { return xav_sclo_first_err(al_tail(al_head(refs)), pairs, fns, readers, env, strict_p); });
    return xav_sclo_roots(
      al_tail(refs),
      pairs,
      fns,
      readers,
      env,
      strict_p,
      al_if(al_is_null(e), [&]() { return roots; }, [&]() { return al_put(roots, fn, e); })
    );
  }
}

/// Module-wide Analysis 1 bounds check fused with the inter-procedural summaries of a dump whose shape and labels
/// passed (xav-amir-dump-pre; `llmaps` its local label maps, `bx` = `(fn-entries code-lbls strict-p)`): (values berr
/// fn-amasks fn-mv-min icache env-callers env-roots env-ext), berr nil or the first bounds error (then no summary is
/// used), `icache` each function's xav-index-fn result, reused by xav-amir-verify-fn instead of indexing the function
/// twice, `env-callers` (xav-amir-env-callers), `env-roots` the r10 readers with no verified producer
/// (xav-env-ungrounded, value t) plus the functions materializing a refused static closure record (xav-sclo-roots,
/// value its diagnostic), and `env-ext` each r10 reader's capture extent (xav-amir-env-extents).
[[nodiscard]] std::tuple<std::optional<std::string>, XaiStrIntMap, XaiStrIntMap, AlMap, XaiStrSet, AlMap, XaiStrIntMap> xav_amir_compute_interproc(std::vector<AlVal> fents, std::vector<AlVal> llmaps, std::vector<AlVal> bx) {
  const auto [berr, masks0, cfgs, mvmap, edges, icache, xrefs] = xav_amir_interproc_init(
    fents,
    llmaps,
    bx,
    xav_amir_arg_masks_seed(fents, AlMap{}),
    {},
    AlMap{},
    {},
    {},
    {}
  );
  if (!al_is_null(berr)) {
    return std::make_tuple(berr, AlMap{}, AlMap{}, {}, AlMap{}, {}, AlMap{});
  } else {
    const auto nf = xav_list_len(fents);
    const auto masks = al_if(al_is_null(cfgs), [&]() { return masks0; }, [&]() { return xav_amir_arg_masks_fix(cfgs, masks0, al_fx_add(int64_t{2}, al_fx_mul(int64_t{16}, nf))); });
    const auto readers = xav_amir_r10_readers(fents, masks, AlMap{});
    return std::make_tuple(std::nullopt, masks, al_if(al_is_null(edges), [&]() { return mvmap; }, [&]() { return xav_amir_mv_min_fix(edges, mvmap, al_fx_add(int64_t{2}, al_fx_mul(int64_t{3}, nf))); }), icache, xav_amir_env_callers(xrefs, masks, AlMap{}), xav_sclo_roots(
      xav_amir_sclo_refs(xrefs, {}),
      true,
      masks,
      readers,
      "r10",
      al_truthy(al_nth(int64_t{2}, bx)),
      xav_env_ungrounded(xav_amir_env_adjl(fents, xav_amir_xrefs_map(xrefs, {}), {}), readers)
    ), al_if((al_len(readers) == int64_t{0}), [&]() { return AlMap{}; }, [&]() { return xav_amir_env_extents(fents, readers, icache, masks, AlMap{}); }));
  }
}

/// `(fn . crefs)` pairs of the functions of `xrefs` (`(fn callees erefs crefs)`) that materialize static closure records.
// local
[[nodiscard]] std::vector<AlVal> xav_amir_sclo_refs(std::vector<AlVal> xrefs, std::vector<AlVal> acc) {
  if (al_list_empty(xrefs)) {
    return acc;
  } else {
    const auto x = al_head(xrefs);
    return xav_amir_sclo_refs(
      al_tail(xrefs),
      al_if(al_is_null(al_nth(int64_t{3}, x)), [&]() { return acc; }, [&]() { return al_cons(al_cons(al_nth(int64_t{0}, x), al_reverse(al_nth(int64_t{3}, x))), acc); })
    );
  }
}

/// Capture extent no allocation satisfies (an environment read at an unknown offset, or escaping): fail closed.
[[nodiscard]] int64_t xav_env_unbounded() {
  return int64_t{1073741824};
}

/// Byte offset of an environment-derived pointer whose offset is unknown (xav-env-acc-ext makes any access unbounded).
// local
[[nodiscard]] int64_t xav_env_unk() {
  return int64_t{1099511627776LL};
}

/// Extent `ext` widened by an access of `w` bytes at byte offset `a` from the tagged environment pointer: the head
/// `[env - 4, env + 36)` holds no captured slot and slot k covers `[env + 36 + 8k, env + 44 + 8k)`; an access below the
/// head or at an unknown or huge offset is unbounded.
// local
[[nodiscard]] int64_t xav_env_acc_ext(int64_t ext, int64_t a, int64_t w) {
  if ((a < int64_t{-4}) || (a >= int64_t{1000000000})) {
    return xav_env_unbounded();
  } else if (al_fx_add(a, w) <= int64_t{36}) {
    return ext;
  } else {
    const auto k = al_shr(al_fx_add(al_fx_add(a, w), int64_t{-29}), int64_t{3});
    if (k > ext) {
      return k;
    } else {
      return ext;
    }
  }
}

/// Environment byte offset of GPR `r` in extent state `s` (`(vec mask offsets)` over x0..x30 / rax..r15), or nil.
// local
[[nodiscard]] AlVal xav_env_off(std::vector<AlVal> s, auto r) {
  if (al_truthy(fixnump(r)) &&
    (r >= int64_t{0}) &&
    (r < int64_t{31}) &&
    (!((al_at_c<0>(s) & xav_bit(r)) == int64_t{0}))) {
    return al_get(al_at_c<1>(s), r);
  } else {
    return nullptr;
  }
}

/// Extent state `s` with GPR `r` holding an environment pointer at offset `o` (none when `o` is nil); `s` itself when
/// nothing changes, so a join that adds nothing is recognized by identity (xav-env-prop).
// local
[[nodiscard]] std::vector<AlVal> xav_env_put(std::vector<AlVal> s, int64_t r, auto o) {
  const auto b = xav_bit(r);
  if (!al_is_null(o)) {
    if (al_equal(xav_env_off(s, r), o)) {
      return s;
    } else {
      return std::vector<AlVal>{(al_at_c<0>(s) | b), al_put(al_at_c<1>(s), r, o)};
    }
  } else if ((al_at_c<0>(s) & b) == int64_t{0}) {
    return s;
  } else {
    return std::vector<AlVal>{(al_at_c<0>(s) & (b ^ int64_t{-1})), al_del(al_at_c<1>(s), r)};
  }
}

/// Extent state `s` with no environment pointer left in the GPRs of mask `k`.
// local
[[nodiscard]] std::vector<AlVal> xav_env_kill(std::vector<AlVal> s, int64_t k) {
  const auto hit = (al_at_c<0>(s) & k);
  if (hit == int64_t{0}) {
    return s;
  } else {
    return std::vector<AlVal>{
      (al_at_c<0>(s) & (hit ^ int64_t{-1})),
      xav_a64_del_mask_loop(al_at_c<1>(s), hit, int64_t{0}),
    };
  }
}

/// Extent state `s` with every GPR of mask `m` (from bit `r` up) holding an environment pointer of unknown offset.
// local
[[nodiscard]] std::vector<AlVal> xav_env_unk_mask(std::vector<AlVal> s, int64_t m, int64_t r) {
  if ((m == int64_t{0}) || (r >= int64_t{31})) {
    return s;
  } else if ((m & int64_t{1}) == int64_t{0}) {
    return xav_env_unk_mask(s, al_shr(m, int64_t{1}), al_fx_add(r, int64_t{1}));
  } else {
    return xav_env_unk_mask(
      xav_env_put(s, r, xav_env_unk()),
      al_shr(m, int64_t{1}),
      al_fx_add(r, int64_t{1})
    );
  }
}

/// Environment offset `o` (nil: none) shifted by the immediate `k`: unknown once it leaves [-10^9, 10^9] (an access there
/// is unbounded anyway, xav-env-acc-ext) or `k` is no fixnum, so no chain of shifts walks an unknown offset back.
// local
[[nodiscard]] AlVal xav_env_shift(auto o, auto k) {
  if (al_is_null(o)) {
    return nullptr;
  } else if (!(al_truthy(fixnump(k)) && (k < int64_t{1000000000}) && (k > int64_t{-1000000000}))) {
    return xav_env_unk();
  } else {
    const auto r = al_fx_add(o, k);
    if ((r > int64_t{1000000000}) || (r < int64_t{-1000000000})) {
      return xav_env_unk();
    } else {
      return r;
    }
  }
}

/// Join of two environment offsets (a CFG merge or a conditional move): one side's when the other holds none, else
/// the common offset or unknown.
// local
[[nodiscard]] AlVal xav_env_join_off(auto a, auto b) {
  if (al_is_null(a)) {
    return b;
  } else if (al_is_null(b)) {
    return a;
  } else if (a == b) {
    return a;
  } else {
    return xav_env_unk();
  }
}

/// Extent state `a` joined with `b` from GPR `r` up (xav-env-join-off per register of `b`); `a` itself when it already
/// covers `b`.
// local
[[nodiscard]] std::vector<AlVal> xav_env_join(std::vector<AlVal> a, std::vector<AlVal> b, int64_t r) {
  if ((r >= int64_t{31}) || (al_shr(al_at_c<0>(b), r) == int64_t{0})) {
    return a;
  } else if ((al_at_c<0>(b) & xav_bit(r)) == int64_t{0}) {
    return xav_env_join(a, b, al_fx_add(r, int64_t{1}));
  } else {
    return xav_env_join(
      xav_env_put(a, r, xav_env_join_off(xav_env_off(a, r), xav_env_off(b, r))),
      b,
      al_fx_add(r, int64_t{1})
    );
  }
}

/// Merge the post-block state `s` into the in-states `ins-m` of successors `succs`, pushing each that grew onto `wl`.
// local
[[nodiscard]] std::tuple<AlMap, std::vector<AlVal>> xav_env_prop(std::vector<AlVal> succs, std::vector<AlVal> s, AlMap ins_m, std::vector<AlVal> wl) {
  if (al_list_empty(succs)) {
    return std::make_tuple(ins_m, wl);
  } else {
    const auto sb = al_head(succs);
    const auto old = al_map_get_or(ins_m, sb, nullptr);
    const auto j = al_if(al_is_null(old), [&]() { return s; }, [&]() { return xav_env_join(old, s, int64_t{0}); });
    if (al_eq(j, old)) {
      return xav_env_prop(al_tail(succs), s, ins_m, wl);
    } else {
      return xav_env_prop(al_tail(succs), s, al_put(ins_m, sb, j), al_cons(sb, wl));
    }
  }
}

/// Extent step of a call (9 call / 59 call-r at `imap[i]`) from `s` (`masks` the live-on-entry masks of the dump's
/// functions): the caller-saved GPRs lose their environment pointers, and one passed in a register the callee reads (a
/// runtime routine's arguments, xav-amir-rt-use-mask; a user function's live-on-entry mask; a closure call's arguments,
/// xav-amir-clo-arity-mask, all six unless an arity guard proves fewer; never r10, whose closure environment only the
/// reader itself reads) may come back in the result registers rax, rcx, rdx and r8 at an unknown offset. A call
/// through an environment pointer is unbounded.
// local
[[nodiscard]] std::tuple<std::vector<AlVal>, int64_t> xav_env_x_call(std::vector<AlVal> ins, std::vector<AlVal> s, int64_t ext, XaiStrIntMap masks, XaiInstVec imap, int64_t i) {
  const auto tgt = al_if((al_head(ins) == int64_t{9}), [&]() { return xav_i1(ins); }, [&]() { return nullptr; });
  const auto use = [&]() -> AlVal {
    if (!al_is_str(tgt)) {
      if (al_truthy(fixnump(xav_i1(ins)))) {
        return xav_amir_clo_arity_mask(imap, al_fx_sub(i, int64_t{1}), xav_i1(ins));
      } else {
        return int64_t{966};
      }
    } else if (al_string_eq_at(tgt, int64_t{0}, "rt_")) {
      return xav_amir_rt_use_mask(tgt);
    } else {
      return (al_map_get_or(masks, tgt, int64_t{3015}) & int64_t{3015});
    }
  }();
  if (al_equal(tgt, "rt_x64_wr_slow")) {
    if (!(al_is_null(xav_env_off(s, int64_t{10})))) {
      return std::make_tuple(s, xav_env_unbounded());
    } else {
      return std::make_tuple(xav_env_kill(s, int64_t{3072}), ext);
    }
  } else if ((al_head(ins) == int64_t{59}) && (!(al_is_null(xav_env_off(s, xav_i1(ins)))))) {
    return std::make_tuple(s, xav_env_unbounded());
  } else if ((al_at_c<0>(s) & use) == int64_t{0}) {
    return std::make_tuple(xav_env_kill(s, int64_t{4039}), ext);
  } else {
    return std::make_tuple(xav_env_unk_mask(xav_env_kill(s, int64_t{4039}), int64_t{263}, int64_t{0}), ext);
  }
}

/// Environment registers written by non-memory instruction `ins` that reads one: `mov` copies the source's offset,
/// `lea d, [b + k]` and `add` / `sub d, imm` shift it, `cmov` joins both sides, and any other write (ALU, setcc,
/// partial or implicit, over the fail-closed write superset) may hold an environment-derived word of unknown offset.
// local
[[nodiscard]] std::vector<AlVal> xav_env_x_def(std::vector<AlVal> ins, int64_t op, std::vector<AlVal> s) {
  const auto xar_case_k = op;
  switch (al_int(xar_case_k)) {
    case int64_t{1}:
    {
      return xav_env_put(s, xav_i1(ins), xav_env_off(s, xav_i2(ins)));
    }
    case int64_t{14}:
    {
      return xav_env_put(s, xav_i1(ins), xav_env_shift(xav_env_off(s, xav_i2(ins)), xav_i3(ins)));
    }
    case int64_t{11}:
    {
      return xav_env_put(s, xav_i1(ins), xav_env_shift(xav_env_off(s, xav_i1(ins)), xav_i2(ins)));
    }
    case int64_t{12}:
    {
      return xav_env_put(
        s,
        xav_i1(ins),
        xav_env_shift(
          xav_env_off(s, xav_i1(ins)),
          al_if(al_truthy(fixnump(xav_i2(ins))), [&]() { return al_fx_sub(int64_t{0}, xav_i2(ins)); }, [&]() { return nullptr; })
        )
      );
    }
    case int64_t{76}:
    {
      return xav_env_put(
        s,
        xav_i2(ins),
        xav_env_join_off(xav_env_off(s, xav_i2(ins)), xav_env_off(s, xav_i3(ins)))
      );
    }
    default: {
      return xav_env_unk_mask(s, xav_gpr_write_superset(ins), int64_t{0});
    }
  }
}

/// GPR mask of the value operand x86-64 store `ins` (opcode `op`, xav-amir-mem-info kinds 3 and 4) writes to memory:
/// the source of a qword, partial, exchange or add store, rax too for cmpxchg, so a store of the base register itself
/// (`mov [r10 + 36], r10`) still stores that value.
// local
[[nodiscard]] int64_t xav_env_x_store_src(std::vector<AlVal> ins, int64_t op) {
  const auto src = al_if(al_truthy(fixnump(xav_i3(ins))), [&]() { return xav_bit(xav_i3(ins)); }, [&]() { return int64_t{0}; });
  const auto xar_case_k = op;
  switch (al_int(xar_case_k)) {
    case int64_t{3}:
    case int64_t{39}:
    case int64_t{136}:
    case int64_t{144}:
    case int64_t{72}:
    case int64_t{73}:
    {
      return src;
    }
    case int64_t{74}:
    {
      return (int64_t{1} | src);
    }
    default: {
      return int64_t{0};
    }
  }
}

/// xav-env-x-step for an instruction reading an environment register (GPR read mask `rm`, write mask `wm`, XMM write
/// mask `xw`): an access through one widens the extent (indexed: unbounded), an environment value stored (its own
/// base register included, xav-env-x-store-src), pushed, copied block-wise or moved into a vector register is
/// unbounded, a memory access defines its destinations with loaded words, and any other instruction derives its writes
/// (xav-env-x-def).
// local
[[nodiscard]] std::tuple<std::vector<AlVal>, int64_t> xav_env_x_read(std::vector<AlVal> ins, int64_t op, std::vector<AlVal> s, int64_t ext, int64_t rm, int64_t wm, int64_t xw) {
  const auto [mk, base, disp, w] = xav_amir_mem_info(ins);
  const auto bd = al_and(
    (mk >= int64_t{1}),
    [&]() -> AlVal {
      return al_and((mk <= int64_t{5}), [&]() -> AlVal { return fixnump(base); });
    }
  );
  const auto bo = al_if(al_truthy(bd), [&]() { return xav_env_off(s, base); }, [&]() { return nullptr; });
  const auto vt = (al_at_c<0>(s) & ((rm & (al_if(al_truthy(bd), [&]() { return xav_bit(base); }, [&]() { return int64_t{0}; }) ^ int64_t{-1})) | al_if(((mk == int64_t{3}) || (mk == int64_t{4})), [&]() { return xav_env_x_store_src(ins, op); }, [&]() { return int64_t{0}; })));
  const auto ext1 = [&]() -> AlVal {
    if ((mk == int64_t{6}) || (mk == int64_t{7})) {
      return xav_env_unbounded();
    } else if (al_is_null(bo)) {
      return ext;
    } else {
      return xav_env_acc_ext(ext, xav_env_shift(bo, disp), w);
    }
  }();
  if ((!(vt == int64_t{0})) &&
    ((mk == int64_t{3}) ||
      (mk == int64_t{4}) ||
      (mk == int64_t{5}) ||
      (op == int64_t{17}) ||
      (op == int64_t{18}) ||
      (op == int64_t{71}) ||
      (op == int64_t{54}) ||
      (op == int64_t{55}) ||
      (op == int64_t{243}) ||
      (op == int64_t{244}) ||
      (!(xw == int64_t{0})))) {
    return std::make_tuple(s, xav_env_unbounded());
  } else if (mk >= int64_t{1}) {
    return std::make_tuple(xav_env_kill(s, wm), ext1);
  } else {
    return std::make_tuple(xav_env_x_def(ins, op, s), ext1);
  }
}

/// Extent step of x86-64 instruction `ins` = `imap[i]` from state `s` with extent `ext`: (values state extent).
// local
[[nodiscard]] std::tuple<std::vector<AlVal>, int64_t> xav_env_x_step(std::vector<AlVal> ins, std::vector<AlVal> s, int64_t ext, XaiStrIntMap masks, XaiInstVec imap, int64_t i) {
  const auto op = al_head(ins);
  if ((op == int64_t{9}) || (op == int64_t{59})) {
    return xav_env_x_call(ins, s, ext, masks, imap, i);
  } else if (((op == int64_t{7}) || (op == int64_t{8})) && al_equal(xav_i1(ins), "rt_x64_wr_slow")) {
    return std::make_tuple(s, xav_env_unbounded());
  } else if (op == int64_t{53}) {
    if ((al_at_c<0>(s) & int64_t{1989}) == int64_t{0}) {
      return std::make_tuple(xav_env_kill(s, int64_t{2051}), ext);
    } else {
      return std::make_tuple(s, xav_env_unbounded());
    }
  } else {
    const auto [rm, wm, _xr, xw] = xav_amir_rw_masks(ins);
    if ((al_at_c<0>(s) & rm) == int64_t{0}) {
      return std::make_tuple(xav_env_kill(s, wm), ext);
    } else {
      return xav_env_x_read(ins, op, s, ext, rm, wm, xw);
    }
  }
}

/// xav-env-x-step over the instructions `imap[i..e)` of one block; a state without environment pointers stays so.
// local
[[nodiscard]] std::tuple<std::vector<AlVal>, int64_t> xav_env_x_blk(XaiInstVec imap, int64_t i, int64_t e, std::vector<AlVal> s, int64_t ext, XaiStrIntMap masks) {
  if ((i >= e) || (al_at_c<0>(s) == int64_t{0}) || (ext >= xav_env_unbounded())) {
    return std::make_tuple(s, ext);
  } else {
    const auto [s2, e2] = xav_env_x_step(al_at(imap, i), s, ext, masks, imap, i);
    return xav_env_x_blk(imap, al_fx_add(i, int64_t{1}), e, s2, e2, masks);
  }
}

/// Worklist of the x86-64 capture extent over the blocks of `cx` = `(vec imap bmap nb l2b llist fn-name has-jtbl
/// jtbl-map masks)` (in-states `ins-m`): the extent, unbounded when a reached block's successors are unresolved or `steps`
/// runs out.
// local
[[nodiscard]] int64_t xav_env_x_wl(std::vector<AlVal> wl, AlMap ins_m, int64_t ext, std::vector<AlVal> cx, int64_t steps) {
  if (al_list_empty(wl)) {
    return ext;
  } else if ((steps <= int64_t{0}) || (ext >= xav_env_unbounded())) {
    return xav_env_unbounded();
  } else {
    const auto b = al_head(wl);
    const auto br = al_at(al_at_c<1>(cx), b);
    const auto [s2, e2] = xav_env_x_blk(
      al_at_c<0>(cx),
      al_head(br),
      al_tail(br),
      al_narrow<std::vector<AlVal>>(al_get(ins_m, b)),
      ext,
      al_at_c<8>(cx)
    );
    if (al_at_c<0>(s2) == int64_t{0}) {
      return xav_env_x_wl(al_tail(wl), ins_m, e2, cx, al_fx_sub(steps, int64_t{1}));
    } else {
      const auto [succs, _ij, err, _dt] = xav_amir_block_succs(
        b,
        al_at_c<2>(cx),
        al_at_c<1>(cx),
        al_at_c<0>(cx),
        al_at_c<4>(cx),
        al_at_c<3>(cx),
        al_at_c<5>(cx),
        al_at_c<6>(cx),
        al_at_c<7>(cx)
      );
      if (!al_is_null(err)) {
        return xav_env_unbounded();
      } else {
        const auto [m2, wl2] = xav_env_prop(succs, s2, ins_m, al_tail(wl));
        return xav_env_x_wl(wl2, m2, e2, cx, al_fx_sub(steps, int64_t{1}));
      }
    }
  }
}

/// Capture extent of the x86-64 r10 reader `fe` (its xav-index-fn result `idx-res`, `masks` the dump's live-on-entry
/// masks): r10 holds the environment at offset 0 on entry.
// local
[[nodiscard]] int64_t xav_amir_env_extent(auto fe, auto idx_res, XaiStrIntMap masks) {
  const auto fn_name = al_str(al_nth(int64_t{0}, fe));
  const auto nb = al_nth(int64_t{3}, idx_res);
  const auto l2b = al_nth(int64_t{4}, idx_res);
  const auto has_jtbl = (xav_list_len(fe) == int64_t{6});
  const auto jmap = [&]() -> AlVal {
    if (al_truthy(has_jtbl)) {
      const auto [jok, _je, jm, _cl] = xav_amir_build_jtbl_map(al_nth(int64_t{5}, fe), l2b, fn_name, AlMap{}, AlMap{});
      if (al_truthy(jok)) {
        return jm;
      } else {
        return AlMap{};
      }
    } else {
      return AlMap{};
    }
  }();
  if (nb <= int64_t{0}) {
    return xav_env_unbounded();
  } else {
    return xav_env_x_wl(
      std::vector<AlVal>{int64_t{0}},
      al_put(AlMap{}, int64_t{0}, std::vector<AlVal>{xav_bit(int64_t{10}), al_put(AlMap{}, int64_t{10}, int64_t{0})}),
      int64_t{0},
      std::vector<AlVal>{
        al_nth(int64_t{1}, idx_res),
        al_nth(int64_t{2}, idx_res),
        nb,
        l2b,
        al_nth(int64_t{5}, idx_res),
        fn_name,
        has_jtbl,
        jmap,
        masks,
      },
      al_fx_add(int64_t{64}, al_fx_mul(int64_t{40}, nb))
    );
  }
}

/// Capture extents of the r10 readers `readers` among the function entries `fents` (their xav-index-fn results in
/// `icache`, `masks` the live-on-entry masks), folded into `acc`: rt-tbls slot 12, read by xav-amir-alloc-clo-err.
// local
[[nodiscard]] XaiStrIntMap xav_amir_env_extents(std::vector<AlVal> fents, XaiStrSet readers, AlMap icache, XaiStrIntMap masks, XaiStrIntMap acc) {
  if (!al_is_pair(fents)) {
    return acc;
  } else {
    const auto fn = al_if(al_is_pair(al_head(fents)), [&]() { return al_str(al_nth(int64_t{0}, al_head(fents))); }, [&]() { return ""; });
    return xav_amir_env_extents(
      al_tail(fents),
      readers,
      icache,
      masks,
      al_if((al_has(readers, fn) && al_has(icache, fn)), [&]() { return al_put(acc, fn, xav_amir_env_extent(al_head(fents), al_get(icache, fn), masks)); }, [&]() { return acc; })
    );
  }
}

/// AArch64 memory operand of `ins` for the capture extent: (values base off width wb), `base` -1 when no GPR addresses
/// memory, `width` -1 for a register-offset, acquire / release, exclusive or atomic access (unbounded through an
/// environment pointer) and `wb` the base writeback of `ldp-post` / `stp-pre` (else 0).
// local
[[nodiscard]] std::tuple<int64_t, int64_t, int64_t, int64_t> xav_env_a_mem(std::vector<AlVal> ins) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("ldr-x")) || al_equal(xar_case_k, al_sym("ldr-w")) || al_equal(xar_case_k, al_sym("ldrsw-x")) || al_equal(xar_case_k, al_sym("ldr-h")) || al_equal(xar_case_k, al_sym("ldrsh-x")) || al_equal(xar_case_k, al_sym("ldr-b")) || al_equal(xar_case_k, al_sym("ldrsb-x")) || al_equal(xar_case_k, al_sym("ldr-d")) || al_equal(xar_case_k, al_sym("ldr-s")) || al_equal(xar_case_k, al_sym("ldr-q")) || al_equal(xar_case_k, al_sym("ldur-x")) || al_equal(xar_case_k, al_sym("ldur-w")) || al_equal(xar_case_k, al_sym("ldursw-x")) || al_equal(xar_case_k, al_sym("ldur-h")) || al_equal(xar_case_k, al_sym("ldursh-x")) || al_equal(xar_case_k, al_sym("ldur-b")) || al_equal(xar_case_k, al_sym("ldursb-x")) || al_equal(xar_case_k, al_sym("ldur-d")) || al_equal(xar_case_k, al_sym("ldur-s")) || al_equal(xar_case_k, al_sym("ldur-q"))) {
    return std::make_tuple(xav_i2(ins), xav_i3(ins), xav_a64_load_width(op), int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("ldp-off")) || al_equal(xar_case_k, al_sym("ldp-d-off")) || al_equal(xar_case_k, al_sym("ldp-q-off"))) {
    return std::make_tuple(xav_i3(ins), xav_a64_load_off(ins), xav_a64_load_width(op), int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("ldp-post"))) {
    return std::make_tuple(xav_i3(ins), int64_t{0}, int64_t{16}, al_fx_mul(int64_t{8}, xav_i4(ins)));
  } else if (al_equal(xar_case_k, al_sym("ldr-rx")) || al_equal(xar_case_k, al_sym("ldr-rw")) || al_equal(xar_case_k, al_sym("ldrsw-rx")) || al_equal(xar_case_k, al_sym("ldr-rh")) || al_equal(xar_case_k, al_sym("ldrsh-rx")) || al_equal(xar_case_k, al_sym("ldr-rb")) || al_equal(xar_case_k, al_sym("ldrsb-rx")) || al_equal(xar_case_k, al_sym("ldr-rd")) || al_equal(xar_case_k, al_sym("ldr-rs")) || al_equal(xar_case_k, al_sym("ldr-rq")) || al_equal(xar_case_k, al_sym("str-rx")) || al_equal(xar_case_k, al_sym("str-rw")) || al_equal(xar_case_k, al_sym("str-rh")) || al_equal(xar_case_k, al_sym("str-rb")) || al_equal(xar_case_k, al_sym("str-rd")) || al_equal(xar_case_k, al_sym("str-rs")) || al_equal(xar_case_k, al_sym("str-rq")) || al_equal(xar_case_k, al_sym("ldar-x")) || al_equal(xar_case_k, al_sym("ldar-w")) || al_equal(xar_case_k, al_sym("ldar-h")) || al_equal(xar_case_k, al_sym("ldar-b")) || al_equal(xar_case_k, al_sym("ldaxr-x")) || al_equal(xar_case_k, al_sym("ldaxr-w")) || al_equal(xar_case_k, al_sym("ldaxr-h")) || al_equal(xar_case_k, al_sym("ldaxr-b")) || al_equal(xar_case_k, al_sym("stlr-x")) || al_equal(xar_case_k, al_sym("stlr-w")) || al_equal(xar_case_k, al_sym("stlr-h")) || al_equal(xar_case_k, al_sym("stlr-b"))) {
    return std::make_tuple(xav_i2(ins), int64_t{0}, int64_t{-1}, int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("stlxr-x")) || al_equal(xar_case_k, al_sym("stlxr-w")) || al_equal(xar_case_k, al_sym("stlxr-h")) || al_equal(xar_case_k, al_sym("stlxr-b")) || al_equal(xar_case_k, al_sym("casal-x")) || al_equal(xar_case_k, al_sym("casal-w")) || al_equal(xar_case_k, al_sym("casal-h")) || al_equal(xar_case_k, al_sym("casal-b")) || al_equal(xar_case_k, al_sym("ldaddal-x")) || al_equal(xar_case_k, al_sym("ldaddal-w")) || al_equal(xar_case_k, al_sym("ldaddal-h")) || al_equal(xar_case_k, al_sym("ldaddal-b")) || al_equal(xar_case_k, al_sym("swpal-x")) || al_equal(xar_case_k, al_sym("swpal-w")) || al_equal(xar_case_k, al_sym("swpal-h")) || al_equal(xar_case_k, al_sym("swpal-b")) || al_equal(xar_case_k, al_sym("ldsetal-x")) || al_equal(xar_case_k, al_sym("ldsetal-w")) || al_equal(xar_case_k, al_sym("ldclral-x")) || al_equal(xar_case_k, al_sym("ldclral-w"))) {
    return std::make_tuple(xav_i3(ins), int64_t{0}, int64_t{-1}, int64_t{0});
  } else {
    const auto [is_st, base, lo, hi] = xav_a64_store_span(ins);
    if (al_truthy(is_st)) {
      return std::make_tuple(base, lo, al_fx_sub(hi, lo), al_if(al_eq(op, al_sym("stp-pre")), [&]() { return lo; }, [&]() { return int64_t{0}; }));
    } else {
      return std::make_tuple(int64_t{-1}, int64_t{0}, int64_t{0}, int64_t{0});
    }
  }
}

/// AArch64 argument registers x0..x7 a direct call to `tgt` may read: the arguments of a runtime routine (its SysV
/// mask, xav-amir-rt-use-mask, mapped to x0..x5; a rax or r11 operand stands for all eight), else all eight.
// local
[[nodiscard]] int64_t xav_env_a_use_mask(auto tgt) {
  if (!(al_is_str(tgt) && al_string_eq_at(tgt, int64_t{0}, "rt_"))) {
    return int64_t{255};
  } else if (al_equal(tgt, "rt_tail_guard_chk")) {
    return int64_t{1};
  } else {
    const auto m = xav_amir_rt_use_mask(al_narrow<std::string>(tgt));
    if (!((m & int64_t{2049}) == int64_t{0})) {
      return int64_t{255};
    } else {
      return (((((m & int64_t{128}) == int64_t{0}) ? int64_t{0} : int64_t{1}) | (((m & int64_t{64}) == int64_t{0}) ? int64_t{0} : int64_t{2})) | (((((m & int64_t{4}) == int64_t{0}) ? int64_t{0} : int64_t{4}) | (((m & int64_t{2}) == int64_t{0}) ? int64_t{0} : int64_t{8})) | ((((m & int64_t{256}) == int64_t{0}) ? int64_t{0} : int64_t{16}) | (((m & int64_t{512}) == int64_t{0}) ? int64_t{0} : int64_t{32}))));
    }
  }
}

/// Argument registers x0..x(K-1) of the closure call through `r` (code word phase `code`) before `imap[i + 1]`, the
/// analog of xav-amir-clo-arity-mask: `r` last written by the code-word load `ldur-x r c 4`, then `c` (followed through
/// `mov-rr` copies) past the arity guard `ldur-x t c 12; cmp-i t K; bcond ne` (K 0..8) or the zero-arity guard
/// `ldur-x t c 12; cbnz t` proves K arguments; a label, call, other write or the scan limit `rem` first leaves all
/// eight (255).
[[nodiscard]] int64_t xav_env_a_clo_use(std::vector<AlVal> imap, int64_t i, int64_t rem, int64_t r, bool code) {
  if ((i < int64_t{0}) || (rem < int64_t{0})) {
    return int64_t{255};
  } else {
    const auto ins = al_at(imap, i);
    const auto op = al_head(ins);
    if (al_eq(op, al_sym("lbl")) || al_eq(op, al_sym("bl")) || al_eq(op, al_sym("blr"))) {
      return int64_t{255};
    } else if ((!code) && al_eq(op, al_sym("bcond")) && al_equal(xav_i1(ins), "ne") && (i >= int64_t{2})) {
      const auto cmp = al_at(imap, al_fx_sub(i, int64_t{1}));
      const auto ld = al_at(imap, al_fx_sub(i, int64_t{2}));
      if (al_eq(al_head(cmp), al_sym("cmp-i")) &&
        al_eq(al_head(ld), al_sym("ldur-x")) &&
        al_equal(xav_i1(cmp), xav_i1(ld)) &&
        al_equal(xav_i2(ld), r) &&
        al_equal(xav_i3(ld), int64_t{12}) &&
        (!(al_equal(xav_i1(ld), r))) &&
        al_truthy(fixnump(xav_i2(cmp))) &&
        (xav_i2(cmp) >= int64_t{0}) &&
        (xav_i2(cmp) <= int64_t{8})) {
        return al_fx_sub(xav_bit(xav_i2(cmp)), int64_t{1});
      } else {
        return xav_env_a_clo_use(imap, al_fx_sub(i, int64_t{1}), al_fx_sub(rem, int64_t{1}), r, code);
      }
    } else if ((!code) &&
      al_eq(op, al_sym("cbnz")) &&
      (i >= int64_t{1}) &&
      al_truthy([&]() -> AlVal {
        const auto ld = al_at(imap, al_fx_sub(i, int64_t{1}));
        return (al_eq(al_head(ld), al_sym("ldur-x")) &&
          al_equal(xav_i1(ld), xav_i1(ins)) &&
          al_equal(xav_i2(ld), r) &&
          al_equal(xav_i3(ld), int64_t{12}) &&
          (!(al_equal(xav_i1(ld), r))));
      }())) {
      return int64_t{0};
    } else if ((xav_a64_gpr_write_mask(ins) & xav_bit(r)) == int64_t{0}) {
      return xav_env_a_clo_use(imap, al_fx_sub(i, int64_t{1}), al_fx_sub(rem, int64_t{1}), r, code);
    } else if (code &&
      al_eq(op, al_sym("ldur-x")) &&
      al_equal(xav_i1(ins), r) &&
      al_equal(xav_i3(ins), int64_t{4}) &&
      al_truthy(fixnump(xav_i2(ins))) &&
      (xav_i2(ins) < int64_t{31}) &&
      (!(al_equal(xav_i2(ins), r)))) {
      return xav_env_a_clo_use(
        imap,
        al_fx_sub(i, int64_t{1}),
        al_fx_sub(rem, int64_t{1}),
        xav_i2(ins),
        false
      );
    } else if ((!code) &&
      al_eq(op, al_sym("mov-rr")) &&
      al_equal(xav_i1(ins), r) &&
      al_truthy(fixnump(xav_i2(ins))) &&
      (xav_i2(ins) < int64_t{31})) {
      return xav_env_a_clo_use(
        imap,
        al_fx_sub(i, int64_t{1}),
        al_fx_sub(rem, int64_t{1}),
        xav_i2(ins),
        false
      );
    } else {
      return int64_t{255};
    }
  }
}

/// AArch64 analog of xav-env-x-call for `bl` / `blr` at `imap[i]`: the call clobbers its write mask, an environment
/// pointer in an argument register the callee may read (a runtime routine's arguments, a closure call's guarded arity,
/// else all eight; never x9) comes back in x0..x7 at an unknown offset, and a `blr` through one is unbounded.
// local
[[nodiscard]] std::tuple<std::vector<AlVal>, int64_t> xav_env_a_call(std::vector<AlVal> ins, std::vector<AlVal> s, int64_t ext, std::vector<AlVal> imap, int64_t i) {
  const auto use = [&]() -> AlVal {
    if (al_eq(al_head(ins), al_sym("bl"))) {
      return xav_env_a_use_mask(xav_i1(ins));
    } else if (al_truthy(fixnump(xav_i1(ins)))) {
      return xav_env_a_clo_use(imap, al_fx_sub(i, int64_t{1}), int64_t{32}, xav_i1(ins), true);
    } else {
      return int64_t{255};
    }
  }();
  const auto k = xav_env_kill(s, xav_a64_gpr_write_mask(ins));
  if (al_eq(al_head(ins), al_sym("blr")) && (!(al_is_null(xav_env_off(s, xav_i1(ins)))))) {
    return std::make_tuple(s, xav_env_unbounded());
  } else if ((al_at_c<0>(s) & use) == int64_t{0}) {
    return std::make_tuple(k, ext);
  } else {
    return std::make_tuple(xav_env_unk_mask(k, int64_t{255}, int64_t{0}), ext);
  }
}

/// Environment registers written by AArch64 instruction `ins` that reads one as a value and accesses no memory:
/// `mov-rr` copies, `add` / `sub` immediates shift (x31 is sp, never an environment pointer), `csel` joins both
/// sources, and any other write may hold an environment-derived word of unknown offset.
// local
[[nodiscard]] std::vector<AlVal> xav_env_a_def(std::vector<AlVal> ins, std::vector<AlVal> s) {
  const auto op = al_head(ins);
  const auto d = xav_i1(ins);
  if (!(al_truthy(fixnump(d)) && (d >= int64_t{0}) && (d < int64_t{31}))) {
    return xav_env_unk_mask(s, xav_a64_gpr_write_mask(ins), int64_t{0});
  } else if (al_eq(op, al_sym("mov-rr"))) {
    return xav_env_put(s, d, xav_env_off(s, xav_i2(ins)));
  } else if (al_eq(op, al_sym("add-i")) ||
    al_eq(op, al_sym("sub-i")) ||
    al_eq(op, al_sym("add-i12")) ||
    al_eq(op, al_sym("sub-i12"))) {
    const auto k = xav_i3(ins);
    const auto mag = al_if((al_truthy(fixnump(k)) && (al_eq(op, al_sym("add-i12")) || al_eq(op, al_sym("sub-i12")))), [&]() { return al_fx_mul(k, int64_t{4096}); }, [&]() { return k; });
    return xav_env_put(
      s,
      d,
      xav_env_shift(
        xav_env_off(s, xav_i2(ins)),
        [&]() -> AlVal {
          if (!al_truthy(fixnump(mag))) {
            return nullptr;
          } else if (al_eq(op, al_sym("add-i")) || al_eq(op, al_sym("add-i12"))) {
            return mag;
          } else {
            return al_fx_sub(int64_t{0}, mag);
          }
        }()
      )
    );
  } else if (al_eq(op, al_sym("csel"))) {
    return xav_env_put(
      s,
      d,
      xav_env_join_off(xav_env_off(s, xav_i2(ins)), xav_env_off(s, xav_i3(ins)))
    );
  } else {
    return xav_env_unk_mask(s, xav_a64_gpr_write_mask(ins), int64_t{0});
  }
}

/// Extent step of AArch64 instruction `ins` = `imap[i]` from state `s` (xav-env-x-step's analog): an access through an
/// environment pointer widens the extent (register-offset, ordered or atomic ones: unbounded), one stored, moved to a
/// global or into an FP/SIMD register is unbounded, a memory access defines its destinations with loaded words (a
/// writeback base keeps its pointer, shifted), and a value read defines through xav-env-a-def.
// local
[[nodiscard]] std::tuple<std::vector<AlVal>, int64_t> xav_env_a_step(std::vector<AlVal> ins, std::vector<AlVal> s, int64_t ext, std::vector<AlVal> imap, int64_t i) {
  const auto op = al_head(ins);
  if (al_eq(op, al_sym("bl")) || al_eq(op, al_sym("blr"))) {
    return xav_env_a_call(ins, s, ext, imap, i);
  } else {
    const auto [base, off, w, wb] = xav_env_a_mem(ins);
    const auto tv = (al_at_c<0>(s) & xav_a64_gpr_val_read_mask(ins));
    const auto bo = xav_env_off(s, base);
    const auto ti = xav_env_off(s, xav_a64_dyn_index(ins));
    if ((tv == int64_t{0}) && al_is_null(bo) && al_is_null(ti)) {
      return std::make_tuple(xav_env_kill(s, xav_a64_gpr_write_mask(ins)), ext);
    } else if ((w < int64_t{0}) || (!al_is_null(ti))) {
      return std::make_tuple(s, xav_env_unbounded());
    } else if ((!(tv == int64_t{0})) &&
      ((base >= int64_t{0}) ||
        al_eq(op, al_sym("adr-str-x")) ||
        al_eq(op, al_sym("fmov-dx")) ||
        al_eq(op, al_sym("fmov-sx")) ||
        al_eq(op, al_sym("scvtf-dx")) ||
        al_eq(op, al_sym("v-dup-gpr")))) {
      return std::make_tuple(s, xav_env_unbounded());
    } else if (base >= int64_t{0}) {
      const auto k = xav_env_kill(s, xav_a64_gpr_write_mask(ins));
      return std::make_tuple(al_if(((wb == int64_t{0}) || al_is_null(bo) || (base == int64_t{31})), [&]() { return k; }, [&]() { return xav_env_put(k, base, xav_env_shift(bo, wb)); }), al_if(al_is_null(bo), [&]() { return ext; }, [&]() { return xav_env_acc_ext(ext, xav_env_shift(bo, off), w); }));
    } else {
      return std::make_tuple(xav_env_a_def(ins, s), ext);
    }
  }
}

/// xav-env-a-step over `imap[i..e)` of one AArch64 block (a state without environment pointers stays so).
// local
[[nodiscard]] std::tuple<std::vector<AlVal>, int64_t> xav_env_a_blk(std::vector<AlVal> imap, int64_t i, int64_t e, std::vector<AlVal> s, int64_t ext) {
  if ((i >= e) || (al_at_c<0>(s) == int64_t{0}) || (ext >= xav_env_unbounded())) {
    return std::make_tuple(s, ext);
  } else {
    const auto [s2, e2] = xav_env_a_step(al_at(imap, i), s, ext, imap, i);
    return xav_env_a_blk(imap, al_fx_add(i, int64_t{1}), e, s2, e2);
  }
}

/// Worklist of the AArch64 capture extent over liveness CFG `cfg` (xav-a64-x9-cfg; its successors xav-a64-x9-succs,
/// every address-taken handler block included, so a handler sees what any block may hold).
// local
[[nodiscard]] int64_t xav_env_a_wl(std::vector<AlVal> wl, AlMap ins_m, int64_t ext, std::vector<AlVal> cfg, int64_t steps) {
  if (al_list_empty(wl)) {
    return ext;
  } else if ((steps <= int64_t{0}) || (ext >= xav_env_unbounded())) {
    return xav_env_unbounded();
  } else {
    const auto b = al_head(wl);
    const auto imap = al_nth(int64_t{0}, cfg);
    const auto bmap = al_nth(int64_t{1}, cfg);
    const auto br = al_at(bmap, b);
    const auto [s2, e2] = xav_env_a_blk(
      imap,
      al_head(br),
      al_tail(br),
      al_narrow<std::vector<AlVal>>(al_get(ins_m, b)),
      ext
    );
    if (al_at_c<0>(s2) == int64_t{0}) {
      return xav_env_a_wl(al_tail(wl), ins_m, e2, cfg, al_fx_sub(steps, int64_t{1}));
    } else {
      const auto [m2, wl2] = xav_env_prop(
        xav_a64_x9_succs(
          imap,
          bmap,
          b,
          al_nth(int64_t{2}, cfg),
          al_nth(int64_t{3}, cfg),
          al_nth(int64_t{4}, cfg),
          al_nth(int64_t{5}, cfg)
        ),
        s2,
        ins_m,
        al_tail(wl)
      );
      return xav_env_a_wl(wl2, m2, e2, cfg, al_fx_sub(steps, int64_t{1}));
    }
  }
}

/// Capture extents of the x9 readers of `cfgs` (`(name . cfg)` pairs; `env` marks the readers, xav-a64-env-fn-p),
/// folded into `acc`: x9 holds the environment at offset 0 on entry.
[[nodiscard]] XaiStrIntMap xav_a64_env_extents(std::vector<AlVal> cfgs, XaiStrSet env, XaiStrIntMap acc) {
  if (al_list_empty(cfgs)) {
    return acc;
  } else {
    const auto nm = al_head(al_head(cfgs));
    const auto cfg = al_tail(al_head(cfgs));
    return xav_a64_env_extents(
      al_tail(cfgs),
      env,
      [&]() -> AlVal {
        if (al_is_pair(cfg) && xav_a64_env_fn_p(nm, env) && (al_nth(int64_t{2}, cfg) > int64_t{0})) {
          return al_put(acc, nm, xav_env_a_wl(
            std::vector<AlVal>{int64_t{0}},
            al_put(AlMap{}, int64_t{0}, std::vector<AlVal>{xav_bit(int64_t{9}), al_put(AlMap{}, int64_t{9}, int64_t{0})}),
            int64_t{0},
            cfg,
            al_fx_add(int64_t{64}, al_fx_mul(int64_t{40}, al_nth(int64_t{2}, cfg)))
          ));
        } else {
          return acc;
        }
      }()
    );
  }
}

/// The value the last same-block write of GPR `r` before `imap[i]` gave it (scanning back at most `rem` instructions,
/// following `mov-rr` copies): the label of an `adr-lbl` (`want-lbl`) or the constant of a `movz`, else nil (a label,
/// branch, call, any other write or the limit first).
[[nodiscard]] AlVal xav_a64_blk_reg_src(std::vector<AlVal> imap, int64_t i, int64_t r, int64_t rem, bool want_lbl) {
  if ((i < int64_t{0}) || (rem < int64_t{0})) {
    return nullptr;
  } else {
    const auto ins = al_at(imap, i);
    const auto op = al_head(ins);
    if (al_eq(op, al_sym("lbl")) ||
      al_eq(op, al_sym("bl")) ||
      al_eq(op, al_sym("blr")) ||
      al_truthy(xav_a64_term_op_p(op))) {
      return nullptr;
    } else if ((xav_a64_gpr_write_mask(ins) & xav_bit(r)) == int64_t{0}) {
      return xav_a64_blk_reg_src(
        imap,
        al_fx_sub(i, int64_t{1}),
        r,
        al_fx_sub(rem, int64_t{1}),
        want_lbl
      );
    } else if (al_eq(op, al_sym("mov-rr")) &&
      al_truthy(fixnump(xav_i2(ins))) &&
      (xav_i2(ins) < int64_t{31})) {
      return xav_a64_blk_reg_src(
        imap,
        al_fx_sub(i, int64_t{1}),
        xav_i2(ins),
        al_fx_sub(rem, int64_t{1}),
        want_lbl
      );
    } else if (want_lbl && al_eq(op, al_sym("adr-lbl")) && al_is_str(xav_i2(ins))) {
      return xav_i2(ins);
    } else if ((!want_lbl) &&
      al_eq(op, al_sym("movz")) &&
      al_truthy(fixnump(xav_i2(ins))) &&
      al_truthy(fixnump(xav_i3(ins)))) {
      return al_shl(xav_i2(ins), al_fx_mul(int64_t{16}, xav_i3(ins)));
    } else {
      return nullptr;
    }
  }
}

/// GPR mask (x0..x30) of the registers AArch64 `ins` reads: its value operands plus its memory base and index.
// local
[[nodiscard]] int64_t xav_a64_arg_read_mask(std::vector<AlVal> ins) {
  const auto [base, _o, _w, _wb] = xav_env_a_mem(ins);
  const auto di = xav_a64_dyn_index(ins);
  return (xav_a64_gpr_val_read_mask(ins) | (al_if(((base >= int64_t{0}) && (base < int64_t{31})), [&]() { return xav_bit(base); }, [&]() { return int64_t{0}; }) | al_if(((di >= int64_t{0}) && (di < int64_t{31})), [&]() { return xav_bit(di); }, [&]() { return int64_t{0}; })));
}

/// True when `imap[i..i+13)` (inside `[i, e)`) is the exact AArch64 `h.catch-ret` save/restore bracket around
/// `rt_arena_unwind_to` (`stp-pre` x0..x7 + x9/x30, `ldr-x 0 9 8; mov-rr 1 9; bl rt_arena_unwind_to`, `ldp-post` back),
/// which preserves `x0..x7` identically without consuming dead argument lanes.
[[nodiscard]] bool xav_a64_arena_uw_bracket_p(std::vector<AlVal> imap, int64_t i, int64_t e) {
  return ((al_fx_add(i, int64_t{13}) <= e) &&
    al_equal(al_at(imap, i), sexp(al_sym("stp-pre"), int64_t{0}, int64_t{1}, int64_t{31}, int64_t{-2})) &&
    al_equal(al_at(imap, al_fx_add(i, int64_t{1})), sexp(al_sym("stp-pre"), int64_t{2}, int64_t{3}, int64_t{31}, int64_t{-2})) &&
    al_equal(al_at(imap, al_fx_add(i, int64_t{2})), sexp(al_sym("stp-pre"), int64_t{4}, int64_t{5}, int64_t{31}, int64_t{-2})) &&
    al_equal(al_at(imap, al_fx_add(i, int64_t{3})), sexp(al_sym("stp-pre"), int64_t{6}, int64_t{7}, int64_t{31}, int64_t{-2})) &&
    al_equal(al_at(imap, al_fx_add(i, int64_t{4})), sexp(al_sym("stp-pre"), int64_t{9}, int64_t{30}, int64_t{31}, int64_t{-2})) &&
    al_equal(al_at(imap, al_fx_add(i, int64_t{5})), sexp(al_sym("ldr-x"), int64_t{0}, int64_t{9}, int64_t{8})) &&
    al_equal(al_at(imap, al_fx_add(i, int64_t{6})), sexp(al_sym("mov-rr"), int64_t{1}, int64_t{9})) &&
    al_equal(al_at(imap, al_fx_add(i, int64_t{7})), sexp(al_sym("bl"), "rt_arena_unwind_to")) &&
    al_equal(al_at(imap, al_fx_add(i, int64_t{8})), sexp(al_sym("ldp-post"), int64_t{9}, int64_t{30}, int64_t{31}, int64_t{2})) &&
    al_equal(al_at(imap, al_fx_add(i, int64_t{9})), sexp(al_sym("ldp-post"), int64_t{6}, int64_t{7}, int64_t{31}, int64_t{2})) &&
    al_equal(al_at(imap, al_fx_add(i, int64_t{10})), sexp(al_sym("ldp-post"), int64_t{4}, int64_t{5}, int64_t{31}, int64_t{2})) &&
    al_equal(al_at(imap, al_fx_add(i, int64_t{11})), sexp(al_sym("ldp-post"), int64_t{2}, int64_t{3}, int64_t{31}, int64_t{2})) &&
    al_equal(al_at(imap, al_fx_add(i, int64_t{12})), sexp(al_sym("ldp-post"), int64_t{0}, int64_t{1}, int64_t{31}, int64_t{2})));
}

/// True when `imap[s..i)` contains a multi-value count store `[x28 + 216]` (whose delivered lanes `x1..x(K-1)` were
/// already recorded by `xav-a64-arg-xfer-use`).
// local
[[nodiscard]] bool xav_a64_blk_has_mv_cnt_store_p(std::vector<AlVal> imap, int64_t s, int64_t i) {
  if (s >= i) {
    return false;
  } else {
    const auto ins = al_at(imap, s);
    if (al_is_pair(ins) &&
      (al_eq(al_head(ins), al_sym("str-x")) || al_eq(al_head(ins), al_sym("stur-x"))) &&
      al_equal(xav_i2(ins), int64_t{28}) &&
      al_equal(xav_i3(ins), int64_t{216})) {
      return true;
    } else {
      return xav_a64_blk_has_mv_cnt_store_p(imap, al_fx_add(s, int64_t{1}), i);
    }
  }
}

/// Argument registers (x0..x7 mask) the transfer `ins` = `imap[i]` of the block starting at `s` passes beyond its value
/// operands to a non-user target: a runtime routine's arguments (rt_tail_guard: the arity guard of the code word in
/// x10), a closure call or tail its guarded arity (a verified jump-table `br` none; an inline catch unwind tail `x0`
/// once `[x28 + 216]` was stored in the block, else all eight), `ret` x0, a multi-value count store [x28 + 216] of an
/// adjacent `movz` count K x1..x(K-1) (else x1..x7); 0 for anything else.
// local
[[nodiscard]] int64_t xav_a64_arg_xfer_use(std::vector<AlVal> imap, int64_t s, int64_t i, std::vector<AlVal> ins, AlVal op, AlVal tgt, bool rt) {
  if (rt && al_equal(tgt, "rt_tail_guard")) {
    return xav_env_a_clo_use(imap, al_fx_sub(i, int64_t{1}), int64_t{32}, int64_t{10}, true);
  } else if (rt) {
    return xav_env_a_use_mask(tgt);
  } else if (al_eq(op, al_sym("blr"))) {
    if (al_truthy(fixnump(xav_i1(ins)))) {
      return xav_env_a_clo_use(imap, al_fx_sub(i, int64_t{1}), int64_t{32}, xav_i1(ins), true);
    } else {
      return int64_t{255};
    }
  } else if (al_eq(op, al_sym("br"))) {
    const auto [jt, _l, _r] = xav_a64_match_jtbl_br(imap, s, i, xav_i1(ins));
    if (al_truthy(jt)) {
      return int64_t{0};
    } else if (xav_a64_catch_unwind_len(imap, s, al_fx_add(i, int64_t{1})) > int64_t{0}) {
      if (xav_a64_blk_has_mv_cnt_store_p(imap, s, i)) {
        return int64_t{1};
      } else {
        return int64_t{255};
      }
    } else if (al_truthy(fixnump(xav_i1(ins)))) {
      return xav_env_a_clo_use(imap, al_fx_sub(i, int64_t{1}), int64_t{32}, xav_i1(ins), true);
    } else {
      return int64_t{255};
    }
  } else if (al_eq(op, al_sym("ret"))) {
    return int64_t{1};
  } else if ((al_eq(op, al_sym("str-x")) || al_eq(op, al_sym("stur-x"))) &&
    al_equal(xav_i2(ins), int64_t{28}) &&
    al_equal(xav_i3(ins), int64_t{216})) {
    const auto k = al_if((i > int64_t{0}), [&]() { return xav_a64_blk_reg_src(imap, al_fx_sub(i, int64_t{1}), xav_i1(ins), int64_t{64}, false); }, [&]() { return nullptr; });
    if (al_truthy(fixnump(k)) && (k >= int64_t{1}) && (k <= int64_t{8})) {
      return al_fx_sub(xav_bit(k), int64_t{2});
    } else {
      return int64_t{254};
    }
  } else {
    return int64_t{0};
  }
}

/// Return the bitmask of `x1..x7` saved by an ISR prologue store `ins = imap[i]` whose private frame slot is only
/// restored verbatim in pure epilogue tails (never read/aliased in the body, no `[x28 + 216]` MV count store).
// local
[[nodiscard]] int64_t xav_a64_arg_pro_skip(std::vector<AlVal> imap, int64_t i, std::vector<AlVal> ins, std::vector<AlVal> bmap, XaiStrIntMap l2b) {
  const auto op = al_head(ins);
  const auto n = al_len(imap);
  if ((al_eq(op, al_sym("stur-x")) || al_eq(op, al_sym("str-x"))) &&
    al_equal(xav_i2(ins), int64_t{29}) &&
    al_truthy(fixnump(xav_i1(ins))) &&
    al_truthy(fixnump(xav_i3(ins)))) {
    const auto r = xav_i1(ins);
    const auto sl = xav_i3(ins);
    if ((r >= int64_t{1}) &&
      (r <= int64_t{7}) &&
      (sl >= int64_t{-4096}) &&
      (sl <= int64_t{-8}) &&
      xav_a64_reg_slot_ok_p(imap, int64_t{0}, n, i, sl, r, false, int64_t{0}, bmap, l2b)) {
      return xav_bit(r);
    } else {
      return int64_t{0};
    }
  } else if (al_eq(op, al_sym("stp-off")) &&
    al_equal(xav_i3(ins), int64_t{29}) &&
    al_truthy(fixnump(xav_i1(ins))) &&
    al_truthy(fixnump(xav_i2(ins))) &&
    al_truthy(fixnump(xav_i4(ins))) &&
    (!(al_equal(xav_i1(ins), xav_i2(ins))))) {
    const auto r1 = xav_i1(ins);
    const auto r2 = xav_i2(ins);
    const auto sl = al_fx_mul(int64_t{8}, xav_i4(ins));
    const auto m1 = [&]() -> AlVal {
      if ((r1 >= int64_t{1}) &&
        (r1 <= int64_t{7}) &&
        (sl >= int64_t{-4096}) &&
        (sl <= int64_t{-8}) &&
        xav_a64_reg_slot_ok_p(imap, int64_t{0}, n, i, sl, r1, false, int64_t{0}, bmap, l2b)) {
        return xav_bit(r1);
      } else {
        return int64_t{0};
      }
    }();
    const auto m2 = [&]() -> AlVal {
      if ((r2 >= int64_t{1}) &&
        (r2 <= int64_t{7}) &&
        (al_fx_add(sl, int64_t{8}) >= int64_t{-4096}) &&
        (al_fx_add(sl, int64_t{8}) <= int64_t{-8}) &&
        xav_a64_reg_slot_ok_p(
          imap,
          int64_t{0},
          n,
          i,
          al_fx_add(sl, int64_t{8}),
          r2,
          false,
          int64_t{0},
          bmap,
          l2b
        )) {
        return xav_bit(r2);
      } else {
        return int64_t{0};
      }
    }();
    return (m1 | m2);
  } else {
    return int64_t{0};
  }
}

/// Argument summary of AArch64 block `imap[i..e)` (start `s`): (values use def callees), `use` the x0..x7 it reads before
/// writing them, `def` those it writes (a call all eight) and `callees` its `(user-target . available-mask)` calls and
/// tail transfers (an `rt_tail_guard` to a same-block `adr-lbl x10` of a user function counts as one; a verified
/// `rt_arena_unwind_to` save/restore bracket is a transparent identity on `x0..x7`; pure ISR prologue saves of `x1..x7`
/// in block 0 restored only in epilogue tails do not count as argument reads).
// local
[[nodiscard]] std::tuple<int64_t, int64_t, std::vector<AlVal>> xav_a64_arg_blk(std::vector<AlVal> imap, int64_t s, int64_t i, int64_t e, std::vector<AlVal> bmap, XaiStrIntMap l2b, bool entry_p, int64_t use, int64_t def, std::vector<AlVal> cs) {
  if (i >= e) {
    return std::make_tuple(use, def, cs);
  } else {
    const auto ins = al_at(imap, i);
    const auto op = al_head(ins);
    if (al_eq(op, al_sym("stp-pre")) && xav_a64_arena_uw_bracket_p(imap, i, e)) {
      return xav_a64_arg_blk(imap, s, al_fx_add(i, int64_t{13}), e, bmap, l2b, entry_p, use, def, cs);
    } else {
      const auto avail = (int64_t{255} & (def ^ int64_t{-1}));
      const auto tgt = [&]() -> AlVal {
        const auto xar_case_k = op;
        if (al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("bl"))) {
          return xav_i1(ins);
        } else if (al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbnz"))) {
          return xav_i2(ins);
        } else if (al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbnz"))) {
          return xav_i3(ins);
        } else {
          return nullptr;
        }
      }();
      const auto far = (al_is_str(tgt) && (!(al_has(l2b, xav_lbl_key(tgt)))));
      const auto rt = al_and(far, [&]() -> AlVal { return al_string_eq_at(tgt, int64_t{0}, "rt_"); });
      const auto tg = al_if((al_truthy(rt) && al_equal(tgt, "rt_tail_guard")), [&]() { return xav_a64_blk_reg_src(imap, al_fx_sub(i, int64_t{1}), int64_t{10}, int64_t{256}, true); }, [&]() { return nullptr; });
      const auto tgu = (al_is_str(tg) && (!(al_string_eq_at(tg, int64_t{0}, "rt_"))));
      const auto xu = al_if(al_truthy(tgu), [&]() { return int64_t{0}; }, [&]() { return xav_a64_arg_xfer_use(imap, s, i, ins, op, tgt, al_truthy(rt)); });
      const auto pskip = al_if(entry_p, [&]() { return xav_a64_arg_pro_skip(imap, i, ins, bmap, l2b); }, [&]() { return int64_t{0}; });
      const auto rm = ((xav_a64_arg_read_mask(ins) & int64_t{255}) & (pskip ^ int64_t{-1}));
      const auto u1 = (use | ((rm | xu) & avail));
      return xav_a64_arg_blk(
        imap,
        s,
        al_fx_add(i, int64_t{1}),
        e,
        bmap,
        l2b,
        entry_p,
        u1,
        al_if((al_eq(op, al_sym("bl")) || al_eq(op, al_sym("blr"))), [&]() { return (def | int64_t{255}); }, [&]() { return (def | (xav_a64_gpr_write_mask(ins) & int64_t{255})); }),
        [&]() -> AlVal {
          if (al_truthy(tgu)) {
            return al_cons(al_cons(tg, avail), cs);
          } else if (al_truthy(far) && (!al_truthy(rt))) {
            return al_cons(al_cons(tgt, avail), cs);
          } else {
            return cs;
          }
        }()
      );
    }
  }
}

/// Block summaries `(vec use def succs callees)` of liveness CFG `cfg` (xav-a64-x9-cfg) from block `b` up, consed onto
/// `acc` in reverse block order.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_arg_sums(std::vector<AlVal> cfg, int64_t b, std::vector<AlVal> acc) {
  if (b >= al_nth(int64_t{2}, cfg)) {
    return acc;
  } else {
    const auto imap = al_nth(int64_t{0}, cfg);
    const auto bmap = al_nth(int64_t{1}, cfg);
    const auto br = al_at(bmap, b);
    const auto [u, d, cs] = xav_a64_arg_blk(
      imap,
      al_head(br),
      al_head(br),
      al_tail(br),
      bmap,
      al_nth(int64_t{3}, cfg),
      (b == int64_t{0}),
      int64_t{0},
      int64_t{0},
      {}
    );
    return xav_a64_arg_sums(
      cfg,
      al_fx_add(b, int64_t{1}),
      al_cons(std::vector<AlVal>{
        u,
        d,
        xav_a64_x9_succs(
          imap,
          bmap,
          b,
          al_nth(int64_t{2}, cfg),
          al_nth(int64_t{3}, cfg),
          al_nth(int64_t{4}, cfg),
          al_nth(int64_t{5}, cfg)
        ),
        cs,
      }, acc)
    );
  }
}

/// Union of the argument masks of successors `succs` in `lin` (catch handlers of `addr` excluded: the unwinder enters
/// them with its own x0..x7) and of the `(callee . available)` contributions `cs` under the callee masks `masks`.
// local
[[nodiscard]] int64_t xav_a64_arg_out(std::vector<AlVal> succs, std::vector<AlVal> addr, AlMap lin, std::vector<AlVal> cs, XaiStrIntMap masks) {
  return (xav_list_fold(
    [=](int64_t acc, int64_t sb) -> int64_t {
      if (xav_amir_has_blk_p(addr, sb)) {
        return acc;
      } else {
        return (acc | al_map_get_or(lin, sb, int64_t{0}));
      }
    },
    int64_t{0},
    succs
  ) | xav_list_fold(
    [=](int64_t acc, auto c) -> int64_t {
      return (acc | (al_map_get_or(masks, al_head(c), int64_t{255}) & al_tail(c)));
    },
    int64_t{0},
    cs
  ));
}

/// One backward pass over the summaries `bs` (block `b` down to 0): (values lin changed).
// local
[[nodiscard]] std::tuple<AlMap, bool> xav_a64_arg_pass(std::vector<AlVal> bs, int64_t b, std::vector<AlVal> addr, XaiStrIntMap masks, AlMap lin, bool chg) {
  if (b < int64_t{0}) {
    return std::make_tuple(lin, chg);
  } else {
    const auto v = al_at(bs, b);
    const auto out = xav_a64_arg_out(al_at_c<2>(v), addr, lin, {}, masks);
    const auto nv = (al_at_c<0>(v) | (xav_a64_arg_out({}, addr, lin, al_at_c<3>(v), masks) | (out & (al_at_c<1>(v) ^ int64_t{-1}))));
    if ((nv & int64_t{255}) == al_map_get_or(lin, b, int64_t{0})) {
      return xav_a64_arg_pass(bs, al_fx_sub(b, int64_t{1}), addr, masks, lin, chg);
    } else {
      return xav_a64_arg_pass(
        bs,
        al_fx_sub(b, int64_t{1}),
        addr,
        masks,
        al_put(lin, b, (nv & int64_t{255})),
        true
      );
    }
  }
}

/// Entry argument mask of one function's summaries `bs` (`addr` its handler blocks) under callee masks `masks`: the
/// iterated backward passes, all eight when `k` passes do not converge.
// local
[[nodiscard]] int64_t xav_a64_arg_fn(std::vector<AlVal> bs, std::vector<AlVal> addr, XaiStrIntMap masks, AlMap lin, int64_t k) {
  const auto [l2, chg] = xav_a64_arg_pass(bs, al_fx_sub(al_len(bs), int64_t{1}), addr, masks, lin, false);
  if (!al_truthy(chg)) {
    return al_narrow<int64_t>(al_map_get_or(l2, int64_t{0}, int64_t{0}));
  } else if (k > int64_t{0}) {
    return xav_a64_arg_fn(bs, addr, masks, l2, al_fx_sub(k, int64_t{1}));
  } else {
    return int64_t{255};
  }
}

/// Add unique valid in-module callees from `tgts` of caller `nm` into `callers` map and count them into `deg`.
// local
[[nodiscard]] std::tuple<AlMap, int64_t> xav_a64_cg_add_edges(std::string nm, std::vector<AlVal> tgts, AlMap cfgm, XaiStrSet seen, AlMap callers, int64_t deg) {
  if (al_list_empty(tgts)) {
    return std::make_tuple(callers, deg);
  } else {
    const auto t0 = al_head(tgts);
    if ((!al_is_str(t0)) || al_equal(t0, nm) || al_has(seen, t0) || (!(al_has(cfgm, t0)))) {
      return xav_a64_cg_add_edges(nm, al_tail(tgts), cfgm, seen, callers, deg);
    } else {
      return xav_a64_cg_add_edges(
        nm,
        al_tail(tgts),
        cfgm,
        al_put(seen, t0, true),
        al_put(callers, t0, al_cons(nm, al_map_get_or(callers, t0, nullptr))),
        al_fx_add(deg, int64_t{1})
      );
    }
  }
}

/// Build `(values callers outdeg)` across `cfgs` over in-module direct/address-taken edges (`nth 6 cfg`).
// local
[[nodiscard]] std::tuple<AlMap, XaiStrIntMap> xav_a64_cg_build(std::vector<AlVal> cfgs, AlMap cfgm, AlMap callers, XaiStrIntMap outdeg) {
  if (al_list_empty(cfgs)) {
    return std::make_tuple(callers, outdeg);
  } else {
    const auto c = al_head(cfgs);
    const auto nm = al_head(c);
    const auto cfg = al_tail(c);
    if (!al_is_pair(cfg)) {
      return xav_a64_cg_build(al_tail(cfgs), cfgm, callers, outdeg);
    } else {
      const auto [c1, d] = xav_a64_cg_add_edges(nm, al_nth(int64_t{6}, cfg), cfgm, AlMap{}, callers, int64_t{0});
      return xav_a64_cg_build(al_tail(cfgs), cfgm, c1, al_put(outdeg, nm, d));
    }
  }
}

/// Decrement Kahn out-degrees for `cs` (callers of a finished callee), pushing newly zero-degree callers onto `qb`.
// local
[[nodiscard]] std::tuple<XaiStrIntMap, std::vector<AlVal>> xav_a64_cg_kahn_dec(std::vector<AlVal> cs, XaiStrIntMap outdeg, std::vector<AlVal> qb) {
  if (al_list_empty(cs)) {
    return std::make_tuple(outdeg, qb);
  } else {
    const auto c = al_head(cs);
    const auto d = al_fx_sub(al_map_get_or(outdeg, c, int64_t{1}), int64_t{1});
    return xav_a64_cg_kahn_dec(
      al_tail(cs),
      al_put(outdeg, c, d),
      al_if((d == int64_t{0}), [&]() { return al_cons(c, qb); }, [&]() { return qb; })
    );
  }
}

/// Kahn callee-first topological sort loop over FIFO queue `(qf, qb)`, returning `(values ord-rev done)`.
// local
[[nodiscard]] std::tuple<std::vector<AlVal>, XaiStrSet> xav_a64_cg_kahn_loop(std::vector<AlVal> qf, std::vector<AlVal> qb, AlMap callers, XaiStrIntMap outdeg, std::vector<AlVal> ord_rev, XaiStrSet done) {
  if (al_list_empty(qf) && al_list_empty(qb)) {
    return std::make_tuple(ord_rev, done);
  } else if (al_list_empty(qf)) {
    return xav_a64_cg_kahn_loop(al_reverse(qb), {}, callers, outdeg, ord_rev, done);
  } else {
    const auto u = al_head(qf);
    if (al_has(done, u)) {
      return xav_a64_cg_kahn_loop(al_tail(qf), qb, callers, outdeg, ord_rev, done);
    } else {
      const auto [od1, qb1] = xav_a64_cg_kahn_dec(
        al_narrow<std::vector<AlVal>>(al_map_get_or(callers, u, nullptr)),
        outdeg,
        qb
      );
      return xav_a64_cg_kahn_loop(
        al_tail(qf),
        qb1,
        callers,
        od1,
        al_cons(u, ord_rev),
        al_put(done, u, true)
      );
    }
  }
}

/// Append any cyclic functions of `cfgs` not yet in `done` to `ord-rev` and return callee-first list.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_cg_append_rem(std::vector<AlVal> cfgs, XaiStrSet done, std::vector<AlVal> ord_rev) {
  if (al_list_empty(cfgs)) {
    return al_reverse(ord_rev);
  } else {
    const auto c = al_head(cfgs);
    const auto nm = al_head(c);
    return xav_a64_cg_append_rem(
      al_tail(cfgs),
      done,
      al_if((al_is_pair(al_tail(c)) && (!(al_has(done, nm)))), [&]() { return al_cons(nm, ord_rev); }, [&]() { return ord_rev; })
    );
  }
}

/// Compute `(values order callers)` in O(V + E): `order` lists functions callee-before-caller via Kahn's algorithm
/// (appending cycle members last), and `callers` maps each callee name to its unique in-module callers.
[[nodiscard]] std::tuple<std::vector<AlVal>, AlMap> xav_a64_cg_order_callers(std::vector<AlVal> cfgs, AlMap cfgm) {
  const auto [callers, outdeg] = xav_a64_cg_build(cfgs, cfgm, {}, AlMap{});
  const auto q0 = xav_list_fold(
    [=](std::vector<AlVal> acc, auto c) -> std::vector<AlVal> {
      if (al_is_pair(al_tail(c)) && (al_map_get_or(outdeg, al_head(c), int64_t{1}) == int64_t{0})) {
        return al_cons(al_head(c), acc);
      } else {
        return acc;
      }
    },
    nullptr,
    cfgs
  );
  const auto [ord_rev, done] = xav_a64_cg_kahn_loop(q0, {}, callers, outdeg, {}, AlMap{});
  return std::make_tuple(xav_a64_cg_append_rem(cfgs, done, ord_rev), callers);
}

/// Enqueue callers `cs` that exist in `smap` and are not yet in `inq` onto FIFO tail `qb`.
// local
[[nodiscard]] std::tuple<std::vector<AlVal>, XaiStrSet> xav_a64_wl_push_names(std::vector<AlVal> cs, AlMap smap, std::vector<AlVal> qb, XaiStrSet inq) {
  if (al_list_empty(cs)) {
    return std::make_tuple(qb, inq);
  } else {
    const auto c = al_head(cs);
    if (al_has(inq, c) || (!(al_has(smap, c)))) {
      return xav_a64_wl_push_names(al_tail(cs), smap, qb, inq);
    } else {
      return xav_a64_wl_push_names(al_tail(cs), smap, al_cons(c, qb), al_put(inq, c, true));
    }
  }
}

/// Amortized-O(1) FIFO worklist computing entry argument masks (x0..x7) in callee-first order; fails closed to 255 on
/// fuel exhaustion.
// local
[[nodiscard]] XaiStrIntMap xav_a64_arg_wl(std::vector<AlVal> qf, std::vector<AlVal> qb, XaiStrSet inq, AlMap smap, AlMap callers, XaiStrIntMap masks, std::vector<AlVal> order, int64_t fuel) {
  if (al_list_empty(qf) && al_list_empty(qb)) {
    return masks;
  } else if (fuel <= int64_t{0}) {
    return xav_list_fold(
      [=](XaiStrIntMap acc, auto nm) -> XaiStrIntMap {
        return al_put(acc, nm, int64_t{255});
      },
      masks,
      order
    );
  } else if (al_list_empty(qf)) {
    return xav_a64_arg_wl(al_reverse(qb), {}, inq, smap, callers, masks, order, fuel);
  } else {
    const auto nm = al_head(qf);
    const auto qf1 = al_tail(qf);
    const auto inq1 = al_del(inq, nm);
    const auto e = al_get(smap, nm);
    const auto ov = al_map_get_or(masks, nm, int64_t{0});
    const auto nv = (ov | xav_a64_arg_fn(
      al_head(e),
      al_tail(e),
      masks,
      {},
      al_fx_add(int64_t{2}, al_len(al_head(e)))
    ));
    if (nv == ov) {
      return xav_a64_arg_wl(qf1, qb, inq1, smap, callers, masks, order, al_fx_sub(fuel, int64_t{1}));
    } else {
      const auto [qb1, inq2] = xav_a64_wl_push_names(
        al_narrow<std::vector<AlVal>>(al_map_get_or(callers, nm, nullptr)),
        smap,
        qb,
        inq1
      );
      return xav_a64_arg_wl(
        qf1,
        qb1,
        inq2,
        smap,
        callers,
        al_put(masks, nm, nv),
        order,
        al_fx_sub(fuel, int64_t{1})
      );
    }
  }
}

/// Entry argument masks (x0..x7) of every function of the liveness CFGs `cfgs` (`(name . cfg)` pairs) in linear time.
[[nodiscard]] XaiStrIntMap xav_a64_arg_masks(std::vector<AlVal> cfgs) {
  const auto cfgm = xav_list_fold(
    [=](AlMap acc, auto c) -> AlMap {
      if (al_is_pair(al_tail(c))) {
        return al_put(acc, al_head(c), al_tail(c));
      } else {
        return acc;
      }
    },
    AlMap{},
    cfgs
  );
  const auto smap = xav_list_fold(
    [=](AlMap acc, auto c) -> AlMap {
      if (al_is_pair(al_tail(c))) {
        return al_put(acc, al_head(c), al_cons(al_vec_from_list(al_reverse(xav_a64_arg_sums(al_tail(c), int64_t{0}, {}))), al_nth(int64_t{4}, al_tail(c))));
      } else {
        return acc;
      }
    },
    AlMap{},
    cfgs
  );
  const auto [order, callers] = xav_a64_cg_order_callers(cfgs, cfgm);
  const auto inq0 = xav_list_fold(
    [=](XaiStrSet acc, auto nm) -> XaiStrSet {
      return al_put(acc, nm, true);
    },
    AlMap{},
    order
  );
  const auto m0 = xav_list_fold(
    [=](XaiStrIntMap acc, auto nm) -> XaiStrIntMap {
      return al_put(acc, nm, int64_t{0});
    },
    AlMap{},
    order
  );
  return xav_a64_arg_wl(
    order,
    {},
    inq0,
    smap,
    callers,
    m0,
    order,
    al_fx_add(int64_t{64}, al_fx_mul(int64_t{16}, xav_list_len(order)))
  );
}

/// Number of argument registers x0..x(K-1) up to the last one x0..x7 mask `m` holds.
// local
[[nodiscard]] int64_t xav_a64_arity_need(int64_t m) {
  if ((m & int64_t{255}) == int64_t{0}) {
    return int64_t{0};
  } else {
    return al_fx_add(int64_t{1}, xav_a64_hi_bit((m & int64_t{255}), int64_t{7}));
  }
}

/// Index of the highest set bit of `m` at or below `b` (`m` non-zero).
// local
[[nodiscard]] int64_t xav_a64_hi_bit(int64_t m, int64_t b) {
  if ((b <= int64_t{0}) || (!((m & xav_bit(b)) == int64_t{0}))) {
    return b;
  } else {
    return xav_a64_hi_bit(m, al_fx_sub(b, int64_t{1}));
  }
}

/// Why the transfer to rt_alloc_clo at `imap[i]` may not allocate its closure (xav-amir-alloc-clo-err's AArch64 analog
/// over the dump's x9 readers `env`, their extents `ext` and the entry argument masks `am`), or nil: x0 must be a
/// same-block `adr-lbl` of a function entry, x1 (arity) a same-block constant covering the argument registers its body
/// reads, and x2 (nenv) a same-block constant covering the captured slots it reads.
// local
[[nodiscard]] std::optional<std::string> xav_a64_alloc_clo_err(std::vector<AlVal> imap, int64_t i, XaiStrSet env, XaiStrIntMap ext, XaiStrIntMap am, bool strict_p) {
  const auto l = xav_a64_blk_reg_src(imap, al_fx_sub(i, int64_t{1}), int64_t{0}, int64_t{256}, true);
  const auto k = al_if(al_is_str(l), [&]() { return al_map_get_or(ext, l, int64_t{0}); }, [&]() { return int64_t{0}; });
  const auto need = al_if((al_is_str(l) && al_has(am, l)), [&]() { return xav_a64_arity_need(al_narrow<int64_t>(al_get(am, l))); }, [&]() { return int64_t{0}; });
  const auto arity = al_if((need > int64_t{0}), [&]() { return xav_a64_blk_reg_src(imap, al_fx_sub(i, int64_t{1}), int64_t{1}, int64_t{256}, false); }, [&]() { return int64_t{0}; });
  const auto nenv = al_if((k > int64_t{0}), [&]() { return xav_a64_blk_reg_src(imap, al_fx_sub(i, int64_t{1}), int64_t{2}, int64_t{256}, false); }, [&]() { return int64_t{0}; });
  if (!al_is_str(l)) {
    return al_cat("@", al_str(i), ": rt_alloc_clo code pointer x0 is not a same-block adr-lbl of a function entry");
  } else if ((!(al_has(env, l))) && (strict_p || xav_amir_fn_same_unit_p(l))) {
    return al_cat("@", al_str(i), ": rt_alloc_clo of ", l, ", a closure body this dump does not define (its captured slots are unknown)");
  } else if ((need > int64_t{0}) && ((!al_truthy(fixnump(arity))) || (arity < need))) {
    return al_cat("@", al_str(i), ": rt_alloc_clo of ", l, " declares arity ", al_if(al_truthy(fixnump(arity)), [&]() { return al_str(arity); }, [&]() { return "<no same-block constant>"; }), " in x1, but its body reads ", al_str(need), " argument registers");
  } else if (k == int64_t{0}) {
    return std::nullopt;
  } else if (k >= xav_env_unbounded()) {
    return al_cat("@", al_str(i), ": rt_alloc_clo of ", l, ", whose closure environment escapes or is read at an unknown offset");
  } else if (!al_truthy(fixnump(nenv))) {
    return al_cat("@", al_str(i), ": rt_alloc_clo of ", l, " (its body reads ", al_str(k), " captured slots) with no same-block constant nenv in x2");
  } else if (nenv < k) {
    return al_cat("@", al_str(i), ": rt_alloc_clo of ", l, " allocates ", al_str(nenv), " captured slots, but its body reads ", al_str(k));
  } else {
    return std::nullopt;
  }
}

/// First refusal (xav-a64-alloc-clo-err) among the rt_alloc_clo transfer sites of a function's `scl` list (the fixnum
/// instruction indexes xav-a64-addr-tgts records next to its static closure labels), or nil.
// local
[[nodiscard]] std::optional<std::string> xav_a64_alloc_first_err(std::vector<AlVal> scl, std::vector<AlVal> imap, XaiStrSet env, XaiStrIntMap ext, XaiStrIntMap am, bool strict_p) {
  if (al_list_empty(scl)) {
    return std::nullopt;
  } else if (!al_truthy(fixnump(al_head(scl)))) {
    return xav_a64_alloc_first_err(al_tail(scl), imap, env, ext, am, strict_p);
  } else {
    const auto e = xav_a64_alloc_clo_err(imap, al_head(scl), env, ext, am, strict_p);
    if (al_is_null(e)) {
      return xav_a64_alloc_first_err(al_tail(scl), imap, env, ext, am, strict_p);
    } else {
      return al_narrow<std::optional<std::string>>(e);
    }
  }
}

/// Loop of xav-a64-alloc-roots over the remaining `cfgs` with the entry argument masks `am`.
// local
[[nodiscard]] AlMap xav_a64_alloc_roots_loop(std::vector<AlVal> cfgs, XaiStrSet env, XaiStrIntMap ext, XaiStrIntMap am, bool strict_p, auto roots) {
  if (al_list_empty(cfgs)) {
    return al_narrow<AlMap>(roots);
  } else {
    const auto nm = al_head(al_head(cfgs));
    const auto cfg = al_tail(al_head(cfgs));
    const auto e = [&]() -> AlVal {
      if ((!al_is_pair(cfg)) || al_has(roots, nm)) {
        return nullptr;
      } else {
        return xav_a64_alloc_first_err(
          al_nth(int64_t{8}, cfg),
          al_nth(int64_t{0}, cfg),
          env,
          ext,
          am,
          strict_p
        );
      }
    }();
    return xav_a64_alloc_roots_loop(
      al_tail(cfgs),
      env,
      ext,
      am,
      strict_p,
      al_if(al_is_null(e), [&]() { return roots; }, [&]() { return al_put(roots, nm, e); })
    );
  }
}

/// Environment roots `roots` (xav-a64-env-roots) plus every function of `cfgs` whose rt_alloc_clo under-declares the
/// arity or the captured slots of its closure body (xav-a64-alloc-first-err), mapped to the diagnostic suffix; reported
/// like a root once the function's own body verifies (xav-a64-verify-fns-loop). Reuses precomputed argument masks `am`
/// when non-nil, else computes them only for a dump with an rt_alloc_clo site.
[[nodiscard]] AlMap xav_a64_alloc_roots_with_am(std::vector<AlVal> cfgs, XaiStrSet env, XaiStrIntMap ext, AlVal am, bool strict_p, auto roots) {
  if (!(al_truthy(xav_list_fold(
    [=](bool acc, auto c) -> bool {
      return (acc ||
        (al_is_pair(al_tail(c)) &&
          al_truthy(xav_list_fold(
            [=](bool a, auto x) -> bool {
              return (a || al_truthy(fixnump(x)));
            },
            nullptr,
            al_nth(int64_t{8}, al_tail(c))
          ))));
    },
    nullptr,
    cfgs
  )))) {
    return al_narrow<AlMap>(roots);
  } else {
    return xav_a64_alloc_roots_loop(
      cfgs,
      env,
      ext,
      al_if(al_is_null(am), [&]() { return xav_a64_arg_masks(cfgs); }, [&]() { return am; }),
      strict_p,
      roots
    );
  }
}

/// Compatibility wrapper for `xav-a64-alloc-roots-with-am` computing argument masks lazily only when `rt_alloc_clo` is present.
[[nodiscard]] AlMap xav_a64_alloc_roots(std::vector<AlVal> cfgs, XaiStrSet env, XaiStrIntMap ext, bool strict_p, auto roots) {
  return xav_a64_alloc_roots_with_am(cfgs, env, ext, nullptr, strict_p, roots);
}

/// Compute `(values roots am)` where `am` is the dump's entry argument-mask map when `rt_alloc_clo` is present, else nil.
[[nodiscard]] std::tuple<AlMap, AlVal> xav_a64_alloc_roots_am(std::vector<AlVal> cfgs, XaiStrSet env, XaiStrIntMap ext, bool strict_p, auto roots) {
  if (!(al_truthy(xav_list_fold(
    [=](bool acc, auto c) -> bool {
      return (acc ||
        (al_is_pair(al_tail(c)) &&
          al_truthy(xav_list_fold(
            [=](bool a, auto x) -> bool {
              return (a || al_truthy(fixnump(x)));
            },
            nullptr,
            al_nth(int64_t{8}, al_tail(c))
          ))));
    },
    nullptr,
    cfgs
  )))) {
    return std::make_tuple(al_narrow<AlMap>(roots), nullptr);
  } else {
    const auto am = xav_a64_arg_masks(cfgs);
    return std::make_tuple(xav_a64_alloc_roots_loop(cfgs, env, ext, am, strict_p, roots), am);
  }
}

/// Collect the `(name . cfg)` subgraph of `cfgm` reachable from worklist `wl` via each CFG's `tgts` (slot 6).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_reach_cfgs(std::vector<AlVal> wl, AlMap cfgm, XaiStrSet seen, std::vector<AlVal> acc) {
  if (al_list_empty(wl)) {
    return acc;
  } else {
    const auto nm = al_head(wl);
    if ((!al_is_str(nm)) || al_has(seen, nm) || (!(al_has(cfgm, nm)))) {
      return xav_a64_reach_cfgs(al_tail(wl), cfgm, seen, acc);
    } else {
      const auto cfg = al_get(cfgm, nm);
      if (!al_is_pair(cfg)) {
        return xav_a64_reach_cfgs(al_tail(wl), cfgm, al_put(seen, nm, true), acc);
      } else {
        return xav_a64_reach_cfgs(
          al_append(al_nth(int64_t{6}, cfg), al_tail(wl)),
          cfgm,
          al_put(seen, nm, true),
          al_cons(al_cons(nm, cfg), acc)
        );
      }
    }
  }
}

/// Exact entry `x0..x7` live-in bitmask of `tgt` on demand over the reachable subgraph of `cfgm` (255 if absent).
[[nodiscard]] int64_t xav_a64_arg_mask_for(std::string tgt, AlMap cfgm) {
  if (!(al_has(cfgm, tgt))) {
    return int64_t{255};
  } else {
    return al_narrow<int64_t>(al_map_get_or(xav_a64_arg_masks(xav_a64_reach_cfgs(std::vector<AlVal>{tgt}, cfgm, AlMap{}, {})), tgt, int64_t{255}));
  }
}

/// True when function label `lbl` must name a function of the dump itself: a lifted lambda (`xfn_lam_*`, private to
/// its unit behind any object prefix) or an unprefixed `xfn_*` function; only another unit's exports may be missing.
[[nodiscard]] bool xav_amir_fn_same_unit_p(std::string lbl) {
  const auto p = xav_amir_objpfx_len(lbl);
  return (al_string_eq_at(lbl, p, "xfn_") &&
    ((p == int64_t{0}) || al_string_eq_at(lbl, al_fx_add(p, int64_t{4}), "lam_")));
}

/// True when transfer target `lbl` is a function of the dump that reads x9 on entry: fn-entries holds the key
/// newline + `lbl` (xav-a64-env-cfgs; no function label starts with a newline, and a stray key could only add checks).
/// Only a function entry of the dump can carry the mark, so other labels skip building the key.
// local
[[nodiscard]] bool xav_a64_env_fn_p(auto lbl, XaiStrSet env) {
  return (al_is_str(lbl) && al_has(env, lbl) && al_has(env, al_cat("\n", lbl)));
}

/// True when x9 of `st` still holds the closure this x9 reader was entered with (env-w EN, slot 30).
// local
[[nodiscard]] bool xav_a64_env_en_p(std::vector<AlVal> st) {
  return (!((al_at_c<30>(st) & int64_t{288230376151711744LL}) == int64_t{0}));
}

/// Why state `st` may not enter an x9 reader (xav-a64-sink-err; `self-p` a self transfer): guard, static record, then
/// identity (another closure, even a guarded one, may hold fewer captured slots than the body reads).
// local
[[nodiscard]] std::string xav_a64_env_entry_why(std::vector<AlVal> st, bool self_p) {
  if ((al_at_c<11>(st) & int64_t{512}) == int64_t{0}) {
    return "with an x9 that is not a guarded closure";
  } else if (!((al_at_c<25>(st) & int64_t{549755814400LL}) == int64_t{0})) {
    return "with a static closure record in x9 (no captured slots)";
  } else if (self_p) {
    return "again with an x9 other than its unmodified entry closure";
  } else {
    return "directly, not through the code word of its own closure (another closure may hold fewer captured slots)";
  }
}

/// Marker value in `consts` of a register holding the address of the current x9 reader's own entry (xav-a64-step-consts):
/// a rt_tail_guard target only while x9 is still its unmodified entry closure (xav-a64-env-en-p).
// local
[[nodiscard]] int64_t xav_a64_self_entry_mark() {
  return int64_t{-1152921504606846967LL};
}

/// True when `ins` may read GPR x9: as a value operand (xav-a64-gpr-val-read-mask), a memory base or index register, or
/// by a direct transfer to a function of `env` that reads x9 on entry.
// local
[[nodiscard]] bool xav_a64_x9_read_p(std::vector<AlVal> ins, XaiStrSet env) {
  const auto op = al_head(ins);
  return ((!((xav_a64_gpr_val_read_mask(ins) & int64_t{512}) == int64_t{0})) ||
    al_truthy([&]() -> AlVal {
      const auto xar_case_k = op;
      if (al_equal(xar_case_k, al_sym("ldr-x")) || al_equal(xar_case_k, al_sym("ldr-w")) || al_equal(xar_case_k, al_sym("ldrsw-x")) || al_equal(xar_case_k, al_sym("ldr-h")) || al_equal(xar_case_k, al_sym("ldrsh-x")) || al_equal(xar_case_k, al_sym("ldr-b")) || al_equal(xar_case_k, al_sym("ldrsb-x")) || al_equal(xar_case_k, al_sym("ldr-d")) || al_equal(xar_case_k, al_sym("ldr-s")) || al_equal(xar_case_k, al_sym("ldr-q")) || al_equal(xar_case_k, al_sym("ldur-x")) || al_equal(xar_case_k, al_sym("ldur-w")) || al_equal(xar_case_k, al_sym("ldursw-x")) || al_equal(xar_case_k, al_sym("ldur-h")) || al_equal(xar_case_k, al_sym("ldursh-x")) || al_equal(xar_case_k, al_sym("ldur-b")) || al_equal(xar_case_k, al_sym("ldursb-x")) || al_equal(xar_case_k, al_sym("ldur-d")) || al_equal(xar_case_k, al_sym("ldur-s")) || al_equal(xar_case_k, al_sym("ldur-q")) || al_equal(xar_case_k, al_sym("ldar-x")) || al_equal(xar_case_k, al_sym("ldar-w")) || al_equal(xar_case_k, al_sym("ldar-h")) || al_equal(xar_case_k, al_sym("ldar-b")) || al_equal(xar_case_k, al_sym("ldaxr-x")) || al_equal(xar_case_k, al_sym("ldaxr-w")) || al_equal(xar_case_k, al_sym("ldaxr-h")) || al_equal(xar_case_k, al_sym("ldaxr-b")) || al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("str-w")) || al_equal(xar_case_k, al_sym("str-h")) || al_equal(xar_case_k, al_sym("str-b")) || al_equal(xar_case_k, al_sym("str-d")) || al_equal(xar_case_k, al_sym("str-s")) || al_equal(xar_case_k, al_sym("str-q")) || al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("stur-w")) || al_equal(xar_case_k, al_sym("stur-h")) || al_equal(xar_case_k, al_sym("stur-b")) || al_equal(xar_case_k, al_sym("stur-d")) || al_equal(xar_case_k, al_sym("stur-s")) || al_equal(xar_case_k, al_sym("stur-q")) || al_equal(xar_case_k, al_sym("stlr-x")) || al_equal(xar_case_k, al_sym("stlr-w")) || al_equal(xar_case_k, al_sym("stlr-h")) || al_equal(xar_case_k, al_sym("stlr-b"))) {
        return al_equal(xav_i2(ins), int64_t{9});
      } else if (al_equal(xar_case_k, al_sym("ldr-rx")) || al_equal(xar_case_k, al_sym("ldr-rw")) || al_equal(xar_case_k, al_sym("ldrsw-rx")) || al_equal(xar_case_k, al_sym("ldr-rh")) || al_equal(xar_case_k, al_sym("ldrsh-rx")) || al_equal(xar_case_k, al_sym("ldr-rb")) || al_equal(xar_case_k, al_sym("ldrsb-rx")) || al_equal(xar_case_k, al_sym("ldr-rd")) || al_equal(xar_case_k, al_sym("ldr-rs")) || al_equal(xar_case_k, al_sym("ldr-rq")) || al_equal(xar_case_k, al_sym("str-rx")) || al_equal(xar_case_k, al_sym("str-rw")) || al_equal(xar_case_k, al_sym("str-rh")) || al_equal(xar_case_k, al_sym("str-rb")) || al_equal(xar_case_k, al_sym("str-rd")) || al_equal(xar_case_k, al_sym("str-rs")) || al_equal(xar_case_k, al_sym("str-rq"))) {
        return (al_equal(xav_i2(ins), int64_t{9}) || al_equal(xav_i3(ins), int64_t{9}));
      } else if (al_equal(xar_case_k, al_sym("stp-pre")) || al_equal(xar_case_k, al_sym("stp-off")) || al_equal(xar_case_k, al_sym("stp-d-off")) || al_equal(xar_case_k, al_sym("stp-q-off")) || al_equal(xar_case_k, al_sym("ldp-post")) || al_equal(xar_case_k, al_sym("ldp-off")) || al_equal(xar_case_k, al_sym("ldp-d-off")) || al_equal(xar_case_k, al_sym("ldp-q-off")) || al_equal(xar_case_k, al_sym("stlxr-x")) || al_equal(xar_case_k, al_sym("stlxr-w")) || al_equal(xar_case_k, al_sym("stlxr-h")) || al_equal(xar_case_k, al_sym("stlxr-b")) || al_equal(xar_case_k, al_sym("casal-x")) || al_equal(xar_case_k, al_sym("casal-w")) || al_equal(xar_case_k, al_sym("casal-h")) || al_equal(xar_case_k, al_sym("casal-b")) || al_equal(xar_case_k, al_sym("ldaddal-x")) || al_equal(xar_case_k, al_sym("ldaddal-w")) || al_equal(xar_case_k, al_sym("ldaddal-h")) || al_equal(xar_case_k, al_sym("ldaddal-b")) || al_equal(xar_case_k, al_sym("swpal-x")) || al_equal(xar_case_k, al_sym("swpal-w")) || al_equal(xar_case_k, al_sym("swpal-h")) || al_equal(xar_case_k, al_sym("swpal-b")) || al_equal(xar_case_k, al_sym("ldsetal-x")) || al_equal(xar_case_k, al_sym("ldsetal-w")) || al_equal(xar_case_k, al_sym("ldclral-x")) || al_equal(xar_case_k, al_sym("ldclral-w"))) {
        return al_equal(xav_i3(ins), int64_t{9});
      } else if (al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("bl"))) {
        return xav_a64_env_fn_p(xav_i1(ins), env);
      } else if (al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbnz"))) {
        return xav_a64_env_fn_p(xav_i2(ins), env);
      } else if (al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbnz"))) {
        return xav_a64_env_fn_p(xav_i3(ins), env);
      } else {
        return nullptr;
      }
    }()));
}

/// Frame slot (x29-relative byte offset, at least -4096) a store `ins` spills x9 into (`stur-x 9 29 off`, or x9 in an
/// `stp-off` pair through x29), else -1000000: a spill the same block restores untouched (xav-a64-x9-restored-p) only
/// saves x9 around a call (the compiler's slow-path allocation spills) and reads no environment.
// local
[[nodiscard]] int64_t xav_a64_x9_spill_slot(std::vector<AlVal> ins) {
  const auto op = al_head(ins);
  if ((al_eq(op, al_sym("stur-x")) || al_eq(op, al_sym("str-x"))) &&
    al_equal(xav_i1(ins), int64_t{9}) &&
    al_equal(xav_i2(ins), int64_t{29}) &&
    al_truthy(fixnump(xav_i3(ins)))) {
    return xav_i3(ins);
  } else if (al_eq(op, al_sym("stp-off")) &&
    al_equal(xav_i3(ins), int64_t{29}) &&
    al_truthy(fixnump(xav_i4(ins))) &&
    (!(al_equal(xav_i1(ins), xav_i2(ins))))) {
    if (al_equal(xav_i1(ins), int64_t{9})) {
      return al_fx_mul(int64_t{8}, xav_i4(ins));
    } else if (al_equal(xav_i2(ins), int64_t{9})) {
      return al_fx_add(al_fx_mul(int64_t{8}, xav_i4(ins)), int64_t{8});
    } else {
      return int64_t{-1000000};
    }
  } else {
    return int64_t{-1000000};
  }
}

/// Frame byte range `(lo . hi)` accessed through x29 by a 64-bit or pair load/store `ins` (`nil` for any other op):
/// used by xav-a64-x9-restore-idx to verify that nothing between an x9 save and its reload aliases or reads `slot`.
// local
[[nodiscard]] AlVal xav_a64_x29_slot_range(std::vector<AlVal> ins) {
  const auto op = al_head(ins);
  if ((al_eq(op, al_sym("ldur-x")) ||
      al_eq(op, al_sym("ldr-x")) ||
      al_eq(op, al_sym("ldur-d")) ||
      al_eq(op, al_sym("ldr-d")) ||
      al_eq(op, al_sym("stur-x")) ||
      al_eq(op, al_sym("str-x")) ||
      al_eq(op, al_sym("stur-d")) ||
      al_eq(op, al_sym("str-d"))) &&
    al_equal(xav_i2(ins), int64_t{29}) &&
    al_truthy(fixnump(xav_i3(ins)))) {
    return al_cons(xav_i3(ins), al_fx_add(xav_i3(ins), int64_t{8}));
  } else if ((al_eq(op, al_sym("ldp-off")) ||
      al_eq(op, al_sym("ldp-d-off")) ||
      al_eq(op, al_sym("stp-off")) ||
      al_eq(op, al_sym("stp-d-off"))) &&
    al_equal(xav_i3(ins), int64_t{29}) &&
    al_truthy(fixnump(xav_i4(ins)))) {
    const auto lo = al_fx_mul(int64_t{8}, xav_i4(ins));
    return al_cons(lo, al_fx_add(lo, int64_t{16}));
  } else {
    return nullptr;
  }
}

/// True when `ins` is any AArch64 memory load or store instruction (other than the safe x29 64-bit/pair forms checked
/// separately): rejecting all other memory ops inside an x9 save/reload window blocks partial-width loads/stores and
/// pre-aliased-base reads of `slot`.
// local
[[nodiscard]] bool xav_a64_any_mem_p(std::vector<AlVal> ins) {
  const auto xar_case_k = al_head(ins);
  if (al_equal(xar_case_k, al_sym("ldr-x")) || al_equal(xar_case_k, al_sym("ldr-w")) || al_equal(xar_case_k, al_sym("ldrsw-x")) || al_equal(xar_case_k, al_sym("ldr-h")) || al_equal(xar_case_k, al_sym("ldrsh-x")) || al_equal(xar_case_k, al_sym("ldr-b")) || al_equal(xar_case_k, al_sym("ldrsb-x")) || al_equal(xar_case_k, al_sym("ldr-d")) || al_equal(xar_case_k, al_sym("ldr-s")) || al_equal(xar_case_k, al_sym("ldr-q")) || al_equal(xar_case_k, al_sym("ldur-x")) || al_equal(xar_case_k, al_sym("ldur-w")) || al_equal(xar_case_k, al_sym("ldursw-x")) || al_equal(xar_case_k, al_sym("ldur-h")) || al_equal(xar_case_k, al_sym("ldursh-x")) || al_equal(xar_case_k, al_sym("ldur-b")) || al_equal(xar_case_k, al_sym("ldursb-x")) || al_equal(xar_case_k, al_sym("ldur-d")) || al_equal(xar_case_k, al_sym("ldur-s")) || al_equal(xar_case_k, al_sym("ldur-q")) || al_equal(xar_case_k, al_sym("ldr-rx")) || al_equal(xar_case_k, al_sym("ldr-rw")) || al_equal(xar_case_k, al_sym("ldrsw-rx")) || al_equal(xar_case_k, al_sym("ldr-rh")) || al_equal(xar_case_k, al_sym("ldrsh-rx")) || al_equal(xar_case_k, al_sym("ldr-rb")) || al_equal(xar_case_k, al_sym("ldrsb-rx")) || al_equal(xar_case_k, al_sym("ldr-rd")) || al_equal(xar_case_k, al_sym("ldr-rs")) || al_equal(xar_case_k, al_sym("ldr-rq")) || al_equal(xar_case_k, al_sym("ldp-post")) || al_equal(xar_case_k, al_sym("ldp-off")) || al_equal(xar_case_k, al_sym("ldp-d-off")) || al_equal(xar_case_k, al_sym("ldp-q-off")) || al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("str-w")) || al_equal(xar_case_k, al_sym("str-h")) || al_equal(xar_case_k, al_sym("str-b")) || al_equal(xar_case_k, al_sym("str-d")) || al_equal(xar_case_k, al_sym("str-s")) || al_equal(xar_case_k, al_sym("str-q")) || al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("stur-w")) || al_equal(xar_case_k, al_sym("stur-h")) || al_equal(xar_case_k, al_sym("stur-b")) || al_equal(xar_case_k, al_sym("stur-d")) || al_equal(xar_case_k, al_sym("stur-s")) || al_equal(xar_case_k, al_sym("stur-q")) || al_equal(xar_case_k, al_sym("str-rx")) || al_equal(xar_case_k, al_sym("str-rw")) || al_equal(xar_case_k, al_sym("str-rh")) || al_equal(xar_case_k, al_sym("str-rb")) || al_equal(xar_case_k, al_sym("str-rd")) || al_equal(xar_case_k, al_sym("str-rs")) || al_equal(xar_case_k, al_sym("str-rq")) || al_equal(xar_case_k, al_sym("stp-pre")) || al_equal(xar_case_k, al_sym("stp-off")) || al_equal(xar_case_k, al_sym("stp-d-off")) || al_equal(xar_case_k, al_sym("stp-q-off")) || al_equal(xar_case_k, al_sym("ldar-x")) || al_equal(xar_case_k, al_sym("ldar-w")) || al_equal(xar_case_k, al_sym("ldar-h")) || al_equal(xar_case_k, al_sym("ldar-b")) || al_equal(xar_case_k, al_sym("ldaxr-x")) || al_equal(xar_case_k, al_sym("ldaxr-w")) || al_equal(xar_case_k, al_sym("ldaxr-h")) || al_equal(xar_case_k, al_sym("ldaxr-b")) || al_equal(xar_case_k, al_sym("stlr-x")) || al_equal(xar_case_k, al_sym("stlr-w")) || al_equal(xar_case_k, al_sym("stlr-h")) || al_equal(xar_case_k, al_sym("stlr-b")) || al_equal(xar_case_k, al_sym("stlxr-x")) || al_equal(xar_case_k, al_sym("stlxr-w")) || al_equal(xar_case_k, al_sym("stlxr-h")) || al_equal(xar_case_k, al_sym("stlxr-b")) || al_equal(xar_case_k, al_sym("casal-x")) || al_equal(xar_case_k, al_sym("casal-w")) || al_equal(xar_case_k, al_sym("casal-h")) || al_equal(xar_case_k, al_sym("casal-b")) || al_equal(xar_case_k, al_sym("ldaddal-x")) || al_equal(xar_case_k, al_sym("ldaddal-w")) || al_equal(xar_case_k, al_sym("ldaddal-h")) || al_equal(xar_case_k, al_sym("ldaddal-b")) || al_equal(xar_case_k, al_sym("swpal-x")) || al_equal(xar_case_k, al_sym("swpal-w")) || al_equal(xar_case_k, al_sym("swpal-h")) || al_equal(xar_case_k, al_sym("swpal-b")) || al_equal(xar_case_k, al_sym("ldsetal-x")) || al_equal(xar_case_k, al_sym("ldsetal-w")) || al_equal(xar_case_k, al_sym("ldclral-x")) || al_equal(xar_case_k, al_sym("ldclral-w"))) {
    return true;
  } else {
    return false;
  }
}

/// Instruction index in `imap[i..e)` of the matching reload of x9 from frame slot `slot` (x29-relative), or -1 when
/// not cleanly restored: rejects any overlapping x29 load/store, any other memory op (blocking partial-width and
/// aliased-x29 accesses to `slot`), any x9 read, any x29 write/alias, rt_tail_guard, or control-flow op in between.
// local
[[nodiscard]] int64_t xav_a64_x9_restore_idx(std::vector<AlVal> imap, int64_t i, int64_t e, int64_t slot, XaiStrSet env) {
  if (i >= e) {
    return int64_t{-1};
  } else {
    const auto ins = al_at(imap, i);
    const auto op = al_head(ins);
    const auto rng = xav_a64_x29_slot_range(ins);
    const auto lo = al_if(al_is_pair(rng), [&]() { return al_head(rng); }, [&]() { return int64_t{-1000000}; });
    const auto hi = al_if(al_is_pair(rng), [&]() { return al_tail(rng); }, [&]() { return int64_t{-1000000}; });
    if ((al_eq(op, al_sym("ldur-x")) || al_eq(op, al_sym("ldr-x"))) &&
      al_equal(xav_i1(ins), int64_t{9}) &&
      (lo == slot)) {
      return i;
    } else if (al_eq(op, al_sym("ldp-off")) &&
      al_equal(xav_i1(ins), int64_t{9}) &&
      (!(al_equal(xav_i2(ins), int64_t{9}))) &&
      (lo == slot)) {
      return i;
    } else if (al_eq(op, al_sym("ldp-off")) &&
      al_equal(xav_i2(ins), int64_t{9}) &&
      (!(al_equal(xav_i1(ins), int64_t{9}))) &&
      (al_fx_add(lo, int64_t{8}) == slot)) {
      return i;
    } else if (al_is_pair(rng) && (lo < al_fx_add(slot, int64_t{8})) && (hi > slot)) {
      return int64_t{-1};
    } else if ((!al_is_pair(rng)) && xav_a64_any_mem_p(ins)) {
      return int64_t{-1};
    } else if ((!al_is_pair(rng)) &&
      (!((xav_a64_gpr_val_read_mask(ins) & xav_bit(int64_t{29})) == int64_t{0}))) {
      return int64_t{-1};
    } else if (xav_a64_x9_read_p(ins, env)) {
      return int64_t{-1};
    } else if (al_eq(op, al_sym("adr-lbl")) && al_equal(xav_i1(ins), int64_t{10})) {
      return int64_t{-1};
    } else if ((al_eq(op, al_sym("b")) || al_eq(op, al_sym("bl"))) &&
      al_equal(xav_i1(ins), "rt_tail_guard")) {
      return int64_t{-1};
    } else if (!((xav_a64_gpr_write_mask(ins) & xav_bit(int64_t{29})) == int64_t{0})) {
      return int64_t{-1};
    } else if (al_eq(op, al_sym("lbl")) ||
      al_eq(op, al_sym("b")) ||
      al_eq(op, al_sym("br")) ||
      al_eq(op, al_sym("ret")) ||
      al_eq(op, al_sym("bcond")) ||
      al_eq(op, al_sym("cbz")) ||
      al_eq(op, al_sym("cbnz")) ||
      al_eq(op, al_sym("tbz")) ||
      al_eq(op, al_sym("tbnz"))) {
      return int64_t{-1};
    } else {
      return xav_a64_x9_restore_idx(imap, al_fx_add(i, int64_t{1}), e, slot, env);
    }
  }
}

/// True when instruction `ins` may matter to the x9 liveness of xav-a64-x9-blk-eff: it names register 9 or 10 in some
/// operand (every explicit GPR read, write, spill and `adr-lbl x10` does), or it is a call (bl / blr clobber x9 and
/// x10 implicitly) or a branch whose target may read x9. Any other instruction neither reads nor writes x9 or x10.
// local
[[nodiscard]] bool xav_a64_x9_cand_p(std::vector<AlVal> ins) {
  const auto xar_case_k = al_head(ins);
  if (al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("bl")) || al_equal(xar_case_k, al_sym("blr")) || al_equal(xar_case_k, al_sym("br")) || al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbnz"))) {
    return true;
  } else {
    return xav_a64_names_9_10_p(al_tail(ins));
  }
}

/// True when some element of operand list `xs` is the register number 9 or 10.
// local
[[nodiscard]] bool xav_a64_names_9_10_p(auto xs) {
  if (!al_is_pair(xs)) {
    return false;
  } else if (al_eq(al_head(xs), int64_t{9}) || al_eq(al_head(xs), int64_t{10})) {
    return true;
  } else {
    return xav_a64_names_9_10_p(al_tail(xs));
  }
}

/// True when `imap[i..n)` is a pure AArch64 epilogue restore tail ending in `mov sp, x29; ldp x29, x30, [sp], #16; ret`,
/// crossing shared epilogue labels `(lbl L)` and bounded local branches `(b L)` to tail-merged epilogues.
// local
[[nodiscard]] bool xav_a64_x9_epi_tail_p(std::vector<AlVal> imap, int64_t i, int64_t n, std::vector<AlVal> bmap, XaiStrIntMap l2b, int64_t hops) {
  if (i >= n) {
    return false;
  } else {
    const auto ins = al_at(imap, i);
    const auto op = al_head(ins);
    if (al_eq(op, al_sym("mov-rr")) &&
      al_equal(xav_i1(ins), int64_t{31}) &&
      al_equal(xav_i2(ins), int64_t{29}) &&
      (al_fx_add(i, int64_t{2}) < n) &&
      al_equal(al_at(imap, al_fx_add(i, int64_t{1})), sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2})) &&
      al_equal(al_at(imap, al_fx_add(i, int64_t{2})), sexp(al_sym("ret")))) {
      return true;
    } else if (al_eq(op, al_sym("lbl"))) {
      return xav_a64_x9_epi_tail_p(imap, al_fx_add(i, int64_t{1}), n, bmap, l2b, hops);
    } else if (al_eq(op, al_sym("b")) && (hops > int64_t{0}) && al_has(l2b, xav_lbl_key(xav_i1(ins)))) {
      const auto tb = al_get(l2b, xav_lbl_key(xav_i1(ins)));
      return xav_a64_x9_epi_tail_p(
        imap,
        al_head(al_at(bmap, tb)),
        n,
        bmap,
        l2b,
        al_fx_sub(hops, int64_t{1})
      );
    } else if ((al_eq(op, al_sym("ldp-off")) ||
        al_eq(op, al_sym("ldp-d-off")) ||
        al_eq(op, al_sym("ldur-x")) ||
        al_eq(op, al_sym("ldr-x")) ||
        al_eq(op, al_sym("ldur-d")) ||
        al_eq(op, al_sym("ldr-d"))) &&
      al_equal(al_if((al_eq(op, al_sym("ldp-off")) || al_eq(op, al_sym("ldp-d-off"))), [&]() { return xav_i3(ins); }, [&]() { return xav_i2(ins); }), int64_t{29})) {
      return xav_a64_x9_epi_tail_p(imap, al_fx_add(i, int64_t{1}), n, bmap, l2b, hops);
    } else {
      return false;
    }
  }
}

/// True when `ins` is a load from x29-relative `slot` exclusively into `reg` (and not aliasing `reg` with another reg).
// local
[[nodiscard]] bool xav_a64_reg_slot_reload_p(std::vector<AlVal> ins, int64_t slot, int64_t reg) {
  const auto op = al_head(ins);
  if ((al_eq(op, al_sym("ldur-x")) || al_eq(op, al_sym("ldr-x"))) &&
    al_equal(xav_i1(ins), reg) &&
    al_equal(xav_i2(ins), int64_t{29}) &&
    al_equal(xav_i3(ins), slot)) {
    return true;
  } else if (al_eq(op, al_sym("ldp-off")) &&
    al_equal(xav_i3(ins), int64_t{29}) &&
    al_truthy(fixnump(xav_i4(ins))) &&
    (!(al_equal(xav_i1(ins), xav_i2(ins))))) {
    return ((al_equal(xav_i1(ins), reg) && (al_fx_mul(int64_t{8}, xav_i4(ins)) == slot)) ||
      (al_equal(xav_i2(ins), reg) &&
        (al_fx_add(al_fx_mul(int64_t{8}, xav_i4(ins)), int64_t{8}) == slot)));
  } else {
    return false;
  }
}

/// Base GPR index for any instruction matched by `xav-a64-any-mem-p`, or -1 for non-memory ops.
// local
[[nodiscard]] int64_t xav_a64_any_mem_base(std::vector<AlVal> ins) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("ldp-post")) || al_equal(xar_case_k, al_sym("ldp-off")) || al_equal(xar_case_k, al_sym("ldp-d-off")) || al_equal(xar_case_k, al_sym("ldp-q-off")) || al_equal(xar_case_k, al_sym("stp-pre")) || al_equal(xar_case_k, al_sym("stp-off")) || al_equal(xar_case_k, al_sym("stp-d-off")) || al_equal(xar_case_k, al_sym("stp-q-off")) || al_equal(xar_case_k, al_sym("stlxr-x")) || al_equal(xar_case_k, al_sym("stlxr-w")) || al_equal(xar_case_k, al_sym("stlxr-h")) || al_equal(xar_case_k, al_sym("stlxr-b")) || al_equal(xar_case_k, al_sym("casal-x")) || al_equal(xar_case_k, al_sym("casal-w")) || al_equal(xar_case_k, al_sym("casal-h")) || al_equal(xar_case_k, al_sym("casal-b")) || al_equal(xar_case_k, al_sym("ldaddal-x")) || al_equal(xar_case_k, al_sym("ldaddal-w")) || al_equal(xar_case_k, al_sym("ldaddal-h")) || al_equal(xar_case_k, al_sym("ldaddal-b")) || al_equal(xar_case_k, al_sym("swpal-x")) || al_equal(xar_case_k, al_sym("swpal-w")) || al_equal(xar_case_k, al_sym("swpal-h")) || al_equal(xar_case_k, al_sym("swpal-b")) || al_equal(xar_case_k, al_sym("ldsetal-x")) || al_equal(xar_case_k, al_sym("ldsetal-w")) || al_equal(xar_case_k, al_sym("ldclral-x")) || al_equal(xar_case_k, al_sym("ldclral-w"))) {
    return xav_i3(ins);
  } else if (al_equal(xar_case_k, al_sym("ldr-x")) || al_equal(xar_case_k, al_sym("ldr-w")) || al_equal(xar_case_k, al_sym("ldrsw-x")) || al_equal(xar_case_k, al_sym("ldr-h")) || al_equal(xar_case_k, al_sym("ldrsh-x")) || al_equal(xar_case_k, al_sym("ldr-b")) || al_equal(xar_case_k, al_sym("ldrsb-x")) || al_equal(xar_case_k, al_sym("ldr-d")) || al_equal(xar_case_k, al_sym("ldr-s")) || al_equal(xar_case_k, al_sym("ldr-q")) || al_equal(xar_case_k, al_sym("ldur-x")) || al_equal(xar_case_k, al_sym("ldur-w")) || al_equal(xar_case_k, al_sym("ldursw-x")) || al_equal(xar_case_k, al_sym("ldur-h")) || al_equal(xar_case_k, al_sym("ldursh-x")) || al_equal(xar_case_k, al_sym("ldur-b")) || al_equal(xar_case_k, al_sym("ldursb-x")) || al_equal(xar_case_k, al_sym("ldur-d")) || al_equal(xar_case_k, al_sym("ldur-s")) || al_equal(xar_case_k, al_sym("ldur-q")) || al_equal(xar_case_k, al_sym("ldr-rx")) || al_equal(xar_case_k, al_sym("ldr-rw")) || al_equal(xar_case_k, al_sym("ldrsw-rx")) || al_equal(xar_case_k, al_sym("ldr-rh")) || al_equal(xar_case_k, al_sym("ldrsh-rx")) || al_equal(xar_case_k, al_sym("ldr-rb")) || al_equal(xar_case_k, al_sym("ldrsb-rx")) || al_equal(xar_case_k, al_sym("ldr-rd")) || al_equal(xar_case_k, al_sym("ldr-rs")) || al_equal(xar_case_k, al_sym("ldr-rq")) || al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("str-w")) || al_equal(xar_case_k, al_sym("str-h")) || al_equal(xar_case_k, al_sym("str-b")) || al_equal(xar_case_k, al_sym("str-d")) || al_equal(xar_case_k, al_sym("str-s")) || al_equal(xar_case_k, al_sym("str-q")) || al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("stur-w")) || al_equal(xar_case_k, al_sym("stur-h")) || al_equal(xar_case_k, al_sym("stur-b")) || al_equal(xar_case_k, al_sym("stur-d")) || al_equal(xar_case_k, al_sym("stur-s")) || al_equal(xar_case_k, al_sym("stur-q")) || al_equal(xar_case_k, al_sym("str-rx")) || al_equal(xar_case_k, al_sym("str-rw")) || al_equal(xar_case_k, al_sym("str-rh")) || al_equal(xar_case_k, al_sym("str-rb")) || al_equal(xar_case_k, al_sym("str-rd")) || al_equal(xar_case_k, al_sym("str-rs")) || al_equal(xar_case_k, al_sym("str-rq")) || al_equal(xar_case_k, al_sym("ldar-x")) || al_equal(xar_case_k, al_sym("ldar-w")) || al_equal(xar_case_k, al_sym("ldar-h")) || al_equal(xar_case_k, al_sym("ldar-b")) || al_equal(xar_case_k, al_sym("ldaxr-x")) || al_equal(xar_case_k, al_sym("ldaxr-w")) || al_equal(xar_case_k, al_sym("ldaxr-h")) || al_equal(xar_case_k, al_sym("ldaxr-b")) || al_equal(xar_case_k, al_sym("stlr-x")) || al_equal(xar_case_k, al_sym("stlr-w")) || al_equal(xar_case_k, al_sym("stlr-h")) || al_equal(xar_case_k, al_sym("stlr-b"))) {
    return xav_i2(ins);
  } else {
    return int64_t{-1};
  }
}

/// True when `imap[i..n)` never escapes `x29` or aliases `[x29 + slot]` via `sp`, only accesses `[x29 + slot]`
/// via epilogue reloads into `reg`, balances any scratch `(stp-pre r1 r2 31 -2)`/`(ldp-post r1 r2 31 2)` pairs below
/// `sp` (`depth` tracks push depth and must return to 0), sees at least one such epilogue reload (`seen-reload`), and
/// for `reg != 9` (ISR callee-saves of `x1..x7`) never stores a multi-value count `[x28 + 216]`.
// local
[[nodiscard]] bool xav_a64_reg_slot_ok_p(std::vector<AlVal> imap, int64_t i, int64_t n, int64_t save_idx, int64_t slot, int64_t reg, bool seen_reload, int64_t depth, std::vector<AlVal> bmap, XaiStrIntMap l2b) {
  if (i >= n) {
    return (seen_reload && (depth == int64_t{0}));
  } else if (i == save_idx) {
    return xav_a64_reg_slot_ok_p(
      imap,
      al_fx_add(i, int64_t{1}),
      n,
      save_idx,
      slot,
      reg,
      seen_reload,
      depth,
      bmap,
      l2b
    );
  } else {
    const auto ins = al_at(imap, i);
    const auto op = al_head(ins);
    const auto rng = xav_a64_x29_slot_range(ins);
    if ((!(reg == int64_t{9})) &&
      (al_eq(op, al_sym("str-x")) || al_eq(op, al_sym("stur-x"))) &&
      al_equal(xav_i2(ins), int64_t{28}) &&
      al_equal(xav_i3(ins), int64_t{216})) {
      return false;
    } else if (!al_is_null(rng)) {
      if ((al_head(rng) < al_fx_add(slot, int64_t{8})) && (al_tail(rng) > slot)) {
        return (xav_a64_reg_slot_reload_p(ins, slot, reg) &&
          xav_a64_x9_epi_tail_p(imap, al_fx_add(i, int64_t{1}), n, bmap, l2b, int64_t{4}) &&
          xav_a64_reg_slot_ok_p(
            imap,
            al_fx_add(i, int64_t{1}),
            n,
            save_idx,
            slot,
            reg,
            true,
            depth,
            bmap,
            l2b
          ));
      } else {
        return xav_a64_reg_slot_ok_p(
          imap,
          al_fx_add(i, int64_t{1}),
          n,
          save_idx,
          slot,
          reg,
          seen_reload,
          depth,
          bmap,
          l2b
        );
      }
    } else if (al_eq(op, al_sym("lbl"))) {
      return xav_a64_reg_slot_ok_p(
        imap,
        al_fx_add(i, int64_t{1}),
        n,
        save_idx,
        slot,
        reg,
        seen_reload,
        depth,
        bmap,
        l2b
      );
    } else if ((i < save_idx) &&
      (al_equal(ins, sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2})) ||
        al_equal(ins, sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31})) ||
        ((al_eq(op, al_sym("sub-i")) || al_eq(op, al_sym("sub-i12")) || al_eq(op, al_sym("sub-ext"))) &&
          al_equal(xav_i1(ins), int64_t{31}) &&
          al_equal(xav_i2(ins), int64_t{31})))) {
      return xav_a64_reg_slot_ok_p(
        imap,
        al_fx_add(i, int64_t{1}),
        n,
        save_idx,
        slot,
        reg,
        seen_reload,
        depth,
        bmap,
        l2b
      );
    } else if ((i > save_idx) &&
      al_equal(ins, sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29})) &&
      (al_fx_add(i, int64_t{2}) < n) &&
      al_equal(al_at(imap, al_fx_add(i, int64_t{1})), sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2})) &&
      al_equal(al_at(imap, al_fx_add(i, int64_t{2})), sexp(al_sym("ret")))) {
      return xav_a64_reg_slot_ok_p(
        imap,
        al_fx_add(i, int64_t{1}),
        n,
        save_idx,
        slot,
        reg,
        seen_reload,
        depth,
        bmap,
        l2b
      );
    } else if ((i > save_idx) &&
      al_equal(ins, sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2})) &&
      (i > int64_t{0}) &&
      al_equal(al_at(imap, al_fx_sub(i, int64_t{1})), sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29})) &&
      (al_fx_add(i, int64_t{1}) < n) &&
      al_equal(al_at(imap, al_fx_add(i, int64_t{1})), sexp(al_sym("ret")))) {
      return xav_a64_reg_slot_ok_p(
        imap,
        al_fx_add(i, int64_t{1}),
        n,
        save_idx,
        slot,
        reg,
        seen_reload,
        depth,
        bmap,
        l2b
      );
    } else if ((i > save_idx) &&
      al_eq(op, al_sym("stp-pre")) &&
      al_equal(xav_i3(ins), int64_t{31}) &&
      al_equal(xav_i4(ins), int64_t{-2}) &&
      (!(al_equal(xav_i1(ins), int64_t{29}))) &&
      (!(al_equal(xav_i2(ins), int64_t{29}))) &&
      (!(al_equal(xav_i1(ins), int64_t{31}))) &&
      (!(al_equal(xav_i2(ins), int64_t{31})))) {
      return xav_a64_reg_slot_ok_p(
        imap,
        al_fx_add(i, int64_t{1}),
        n,
        save_idx,
        slot,
        reg,
        seen_reload,
        al_fx_add(depth, int64_t{1}),
        bmap,
        l2b
      );
    } else if ((i > save_idx) &&
      (depth > int64_t{0}) &&
      al_eq(op, al_sym("ldp-post")) &&
      al_equal(xav_i3(ins), int64_t{31}) &&
      al_equal(xav_i4(ins), int64_t{2}) &&
      (!(al_equal(xav_i1(ins), int64_t{29}))) &&
      (!(al_equal(xav_i2(ins), int64_t{29}))) &&
      (!(al_equal(xav_i1(ins), int64_t{31}))) &&
      (!(al_equal(xav_i2(ins), int64_t{31})))) {
      return xav_a64_reg_slot_ok_p(
        imap,
        al_fx_add(i, int64_t{1}),
        n,
        save_idx,
        slot,
        reg,
        seen_reload,
        al_fx_sub(depth, int64_t{1}),
        bmap,
        l2b
      );
    } else if (al_eq(op, al_sym("stp-pre")) || al_eq(op, al_sym("ldp-post"))) {
      return false;
    } else if (xav_a64_any_mem_p(ins)) {
      const auto b = xav_a64_any_mem_base(ins);
      const auto ix = xav_a64_any_mem_idx_reg(ins);
      if ((b == int64_t{29}) ||
        (b == int64_t{31}) ||
        (ix == int64_t{29}) ||
        (!((xav_a64_gpr_val_read_mask(ins) & (xav_bit(int64_t{29}) | xav_bit(int64_t{31}))) == int64_t{0})) ||
        (!((xav_a64_gpr_write_mask(ins) & xav_bit(int64_t{29})) == int64_t{0}))) {
        return false;
      } else {
        return xav_a64_reg_slot_ok_p(
          imap,
          al_fx_add(i, int64_t{1}),
          n,
          save_idx,
          slot,
          reg,
          seen_reload,
          depth,
          bmap,
          l2b
        );
      }
    } else if ((!((xav_a64_gpr_val_read_mask(ins) & (xav_bit(int64_t{29}) | xav_bit(int64_t{31}))) == int64_t{0})) ||
      (!((xav_a64_gpr_write_mask(ins) & xav_bit(int64_t{29})) == int64_t{0})) ||
      (al_truthy([&]() -> AlVal {
          const auto xar_case_k = op;
          if (al_equal(xar_case_k, al_sym("mov-rr")) || al_equal(xar_case_k, al_sym("add-i")) || al_equal(xar_case_k, al_sym("add-i12")) || al_equal(xar_case_k, al_sym("sub-i")) || al_equal(xar_case_k, al_sym("sub-i12")) || al_equal(xar_case_k, al_sym("add-ext")) || al_equal(xar_case_k, al_sym("sub-ext"))) {
            return true;
          } else {
            return nullptr;
          }
        }()) &&
        al_equal(xav_i1(ins), int64_t{31}))) {
      return false;
    } else {
      return xav_a64_reg_slot_ok_p(
        imap,
        al_fx_add(i, int64_t{1}),
        n,
        save_idx,
        slot,
        reg,
        seen_reload,
        depth,
        bmap,
        l2b
      );
    }
  }
}

/// Index GPR for register-indexed AArch64 loads/stores (`ldr-r*`/`str-r*`), or -1 for all other instructions.
// local
[[nodiscard]] int64_t xav_a64_any_mem_idx_reg(std::vector<AlVal> ins) {
  const auto xar_case_k = al_head(ins);
  if (al_equal(xar_case_k, al_sym("ldr-rx")) || al_equal(xar_case_k, al_sym("ldr-rw")) || al_equal(xar_case_k, al_sym("ldrsw-rx")) || al_equal(xar_case_k, al_sym("ldr-rh")) || al_equal(xar_case_k, al_sym("ldrsh-rx")) || al_equal(xar_case_k, al_sym("ldr-rb")) || al_equal(xar_case_k, al_sym("ldrsb-rx")) || al_equal(xar_case_k, al_sym("ldr-rd")) || al_equal(xar_case_k, al_sym("ldr-rs")) || al_equal(xar_case_k, al_sym("ldr-rq")) || al_equal(xar_case_k, al_sym("str-rx")) || al_equal(xar_case_k, al_sym("str-rw")) || al_equal(xar_case_k, al_sym("str-rh")) || al_equal(xar_case_k, al_sym("str-rb")) || al_equal(xar_case_k, al_sym("str-rd")) || al_equal(xar_case_k, al_sym("str-rs")) || al_equal(xar_case_k, al_sym("str-rq"))) {
    return xav_i3(ins);
  } else {
    return int64_t{-1};
  }
}

/// x9 effect of the instructions `imap[i..e)` of a block: 1 when one may read the x9 the block was entered with
/// (xav-a64-x9-read-p, or a rt_tail_guard transfer while x10 holds a same-block `adr-lbl` of an x9 reader, `x10e`),
/// 2 when x9 is overwritten first, 0 when neither; a frame spill of x9 cleanly restored in the same block (or an ISR
/// prologue callee-save in block 0 restored only in epilogue tails) is treated as a pass-through.
// local
[[nodiscard]] int64_t xav_a64_x9_blk_eff(std::vector<AlVal> imap, int64_t i, int64_t e, XaiStrSet env, bool x10e, bool entry_p, std::vector<AlVal> bmap, XaiStrIntMap l2b) {
  if (i >= e) {
    return int64_t{0};
  } else if (!(xav_a64_x9_cand_p(al_at(imap, i)))) {
    return xav_a64_x9_blk_eff(imap, al_fx_add(i, int64_t{1}), e, env, x10e, entry_p, bmap, l2b);
  } else {
    const auto ins = al_at(imap, i);
    const auto op = al_head(ins);
    const auto wm = xav_a64_gpr_write_mask(ins);
    const auto sl = xav_a64_x9_spill_slot(ins);
    const auto ri = al_if((sl >= int64_t{-4096}), [&]() { return xav_a64_x9_restore_idx(imap, al_fx_add(i, int64_t{1}), e, sl, env); }, [&]() { return int64_t{-1}; });
    if (ri >= int64_t{0}) {
      return xav_a64_x9_blk_eff(imap, al_fx_add(ri, int64_t{1}), e, env, x10e, entry_p, bmap, l2b);
    } else if (entry_p &&
      (sl >= int64_t{-4096}) &&
      (sl <= int64_t{-8}) &&
      xav_a64_reg_slot_ok_p(
        imap,
        int64_t{0},
        al_len(imap),
        i,
        sl,
        int64_t{9},
        false,
        int64_t{0},
        bmap,
        l2b
      )) {
      return xav_a64_x9_blk_eff(imap, al_fx_add(i, int64_t{1}), e, env, x10e, false, bmap, l2b);
    } else if (xav_a64_x9_read_p(ins, env) ||
      (x10e &&
        (al_eq(op, al_sym("b")) || al_eq(op, al_sym("bl"))) &&
        al_equal(xav_i1(ins), "rt_tail_guard"))) {
      return int64_t{1};
    } else if (!((wm & int64_t{512}) == int64_t{0})) {
      return int64_t{2};
    } else {
      return xav_a64_x9_blk_eff(
        imap,
        al_fx_add(i, int64_t{1}),
        e,
        env,
        [&]() -> AlVal {
          if (al_eq(op, al_sym("adr-lbl")) && al_equal(xav_i1(ins), int64_t{10})) {
            return xav_a64_env_fn_p(xav_i2(ins), env);
          } else if (!((wm & int64_t{1024}) == int64_t{0})) {
            return nullptr;
          } else {
            return x10e;
          }
        }(),
        entry_p,
        bmap,
        l2b
      );
    }
  }
}

/// CFG successors of block `b` (of `nb`, `bmap` holding `(s . e)` ranges) for the x9 liveness pre-pass: its local branch
/// targets and fallthrough, the jump-table arms after a `br` (xav-a64-br-arms; a `br` outside a verified dispatch
/// leaves the function), and the address-taken blocks `addr` (catch handlers, entered by the unwinder from any throw point).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_x9_succs(std::vector<AlVal> imap, std::vector<AlVal> bmap, int64_t b, int64_t nb, XaiStrIntMap l2b, std::vector<AlVal> addr, std::vector<AlVal> jt) {
  const auto ins = al_at(imap, al_fx_sub(al_tail(al_at(bmap, b)), int64_t{1}));
  const auto op = al_head(ins);
  const auto tl = [&]() -> AlVal {
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("b"))) {
      return xav_i1(ins);
    } else if (al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbnz"))) {
      return xav_i2(ins);
    } else if (al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbnz"))) {
      return xav_i3(ins);
    } else {
      return nullptr;
    }
  }();
  const auto tb = al_if(((!al_is_null(tl)) && al_has(l2b, xav_lbl_key(tl))), [&]() { return al_list(al_get(l2b, xav_lbl_key(tl))); }, [&]() { return nullptr; });
  const auto fall = al_if((al_fx_add(b, int64_t{1}) < nb), [&]() { return al_list(al_fx_add(b, int64_t{1})); }, [&]() { return nullptr; });
  return al_append(addr, [&]() -> AlVal {
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("b"))) {
      return tb;
    } else if (al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbnz"))) {
      return al_append(tb, fall);
    } else if (al_equal(xar_case_k, al_sym("br"))) {
      return xav_a64_br_arms(
        imap,
        al_head(al_at(bmap, b)),
        al_fx_sub(al_tail(al_at(bmap, b)), int64_t{1}),
        jt
      );
    } else if (al_equal(xar_case_k, al_sym("ret")) || al_equal(xar_case_k, al_sym("brk"))) {
      return nullptr;
    } else {
      return fall;
    }
  }());
}

/// Successor blocks of the `br` at `imap[i0]` (its block starts at `s`) under the arms `jt` (xav-a64-jt-blks): a
/// dispatch through table T (xav-a64-match-jtbl-br; xav-a64-verify-fn proves its index inside T's span) reaches only
/// T's own arms, and any other `br` keeps every arm of every table.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_br_arms(std::vector<AlVal> imap, int64_t s, int64_t i0, std::vector<AlVal> jt) {
  const auto r = xav_i1(al_at(imap, i0));
  if (!al_truthy(fixnump(r))) {
    return al_at_c<0>(jt);
  } else {
    const auto [is_jt, tlbl, _ir] = xav_a64_match_jtbl_br(imap, s, i0, r);
    if (al_truthy(is_jt) && al_has(al_at_c<1>(jt), tlbl)) {
      return al_narrow<std::vector<AlVal>>(al_get(al_at_c<1>(jt), tlbl));
    } else {
      return al_at_c<0>(jt);
    }
  }
}

/// Arm blocks of the function's jump-table metadata `jtbls` (`(xjtbl_* lbl ...)` lists) as `#(all by)`: `all` those of
/// every table and `by` each table label's own (the union over repeated metadata entries of one label).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_jt_blks(auto jtbls, XaiStrIntMap l2b, std::vector<AlVal> all, auto by) {
  if (!al_is_pair(jtbls)) {
    return std::vector<AlVal>{all, by};
  } else {
    const auto tb = al_head(jtbls);
    const auto bs = [&]() -> AlVal {
      if (al_is_pair(tb)) {
        return xav_list_fold(
          [=](std::vector<AlVal> a, auto l) -> std::vector<AlVal> {
            if (al_has(l2b, xav_lbl_key(l))) {
              return al_cons(al_get(l2b, xav_lbl_key(l)), a);
            } else {
              return a;
            }
          },
          nullptr,
          al_tail(tb)
        );
      } else {
        return nullptr;
      }
    }();
    return xav_a64_jt_blks(
      al_tail(jtbls),
      l2b,
      al_append(bs, all),
      al_if((al_is_pair(tb) && al_is_str(al_head(tb))), [&]() { return al_put(by, al_head(tb), al_append(bs, al_map_get_or(by, al_head(tb), nullptr))); }, [&]() { return by; })
    );
  }
}

/// One backward pass of the x9 liveness of a function: the blocks from `b` down to 0 joining `live` (a set), returning
/// `(values live changed)`.
// local
[[nodiscard]] std::tuple<XaiIntSet, bool> xav_a64_x9_pass(std::vector<AlVal> cfg, int64_t b, XaiStrSet env, XaiIntSet live, bool changed) {
  if (b < int64_t{0}) {
    return std::make_tuple(live, changed);
  } else {
    const auto imap = al_nth(int64_t{0}, cfg);
    const auto bmap = al_nth(int64_t{1}, cfg);
    const auto nb = al_nth(int64_t{2}, cfg);
    const auto l2b = al_nth(int64_t{3}, cfg);
    const auto addr = al_nth(int64_t{4}, cfg);
    const auto jt = al_nth(int64_t{5}, cfg);
    const auto eff = [&]() -> AlVal {
      if (al_has(live, b)) {
        return int64_t{3};
      } else {
        return xav_a64_x9_blk_eff(
          imap,
          al_head(al_at(bmap, b)),
          al_tail(al_at(bmap, b)),
          env,
          false,
          (b == int64_t{0}),
          bmap,
          l2b
        );
      }
    }();
    const auto on = al_or(
      (eff == int64_t{1}),
      [&]() -> AlVal {
        return al_and(
          (eff == int64_t{0}),
          [&]() -> AlVal {
            return xav_list_fold(
              [=](bool acc, int64_t sb) -> bool {
                return (acc || al_has(live, sb));
              },
              nullptr,
              xav_a64_x9_succs(imap, bmap, b, nb, l2b, addr, jt)
            );
          }
        );
      }
    );
    if ((!(eff == int64_t{3})) && al_truthy(on)) {
      return xav_a64_x9_pass(cfg, al_fx_sub(b, int64_t{1}), env, al_put(live, b, true), true);
    } else {
      return xav_a64_x9_pass(cfg, al_fx_sub(b, int64_t{1}), env, live, changed);
    }
  }
}

/// True when the function of `cfg` (xav-a64-x9-cfg) may read the x9 it was entered with on some path (backward passes
/// until no block changes; a pass budget `k` that runs out answers t, fail closed).
// local
[[nodiscard]] bool xav_a64_x9_live_in_p(std::vector<AlVal> cfg, XaiStrSet env, XaiIntSet live, int64_t k) {
  const auto [nlive, ch] = xav_a64_x9_pass(cfg, al_fx_sub(al_nth(int64_t{2}, cfg), int64_t{1}), env, live, false);
  if (al_has(nlive, int64_t{0})) {
    return true;
  } else if (!al_truthy(ch)) {
    return false;
  } else if (k > int64_t{0}) {
    return xav_a64_x9_live_in_p(cfg, env, nlive, al_fx_sub(k, int64_t{1}));
  } else {
    return true;
  }
}

/// Liveness CFG `(imap bmap nb l2b addr jt tgts llbls scl)` of the function entry `fe`, or nil when it is malformed or
/// fails the operand pre-check (xav-a64-verify-fn rejects it then); `tgts` the labels its transfers and `adr-lbl`s name
/// and `scl` the static closure records its `adr-lbl`s name (xav-a64-addr-tgts), and the whole CFG is reused by
/// xav-a64-verify-fn instead of indexing the function twice.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_x9_cfg(auto fe, bool strict_p) {
  if (!(al_is_pair(fe) &&
    (xav_list_len(fe) >= int64_t{5}) &&
    al_is_str(al_nth(int64_t{0}, fe)) &&
    al_is_pair(al_nth(int64_t{4}, fe)))) {
    return {};
  } else {
    const auto insts = al_nth(int64_t{4}, fe);
    const auto imap = al_vec_from_list(insts);
    const auto n = al_len(imap);
    if (!(al_equal(xav_a64_precheck_loop(imap, int64_t{0}, n, nullptr, al_nth(int64_t{0}, fe), strict_p), ""))) {
      return {};
    } else {
      const auto ix = xav_a64_index_loop(
        insts,
        int64_t{0},
        int64_t{0},
        int64_t{0},
        nullptr,
        nullptr,
        AlMap{},
        AlMap{}
      );
      const auto bmap = al_vec_from_list(al_nth(int64_t{0}, ix));
      const auto l2b = al_nth(int64_t{1}, ix);
      const auto [addr, tgts, scl] = xav_a64_addr_tgts(imap, int64_t{0}, n, l2b, al_nth(int64_t{0}, fe), {}, {}, {});
      return std::vector<AlVal>{
        imap,
        bmap,
        al_len(bmap),
        l2b,
        addr,
        xav_a64_jt_blks(
          al_if((xav_list_len(fe) >= int64_t{6}), [&]() { return al_nth(int64_t{5}, fe); }, [&]() { return nullptr; }),
          l2b,
          {},
          AlMap{}
        ),
        tgts,
        al_nth(int64_t{2}, ix),
        al_reverse(scl),
      };
    }
  }
}

/// One walk over `imap[i..n)` (function `fn`): (values addr tgts scl), `addr` the blocks of the local labels that
/// `adr-lbl` / `adr-lbl-add` take the address of (catch handlers, xav-a64-x9-succs), `tgts` the labels other than `fn`
/// that the transfers (b, bl, b.cond, cbz/cbnz, tbz/tbnz) and `adr-lbl`s name: the functions whose x9 summary can change
/// this function's (its callees and rt_tail_guard targets), and the references that give a function a verified caller
/// (xav-a64-env-roots), and `scl` the static closure records (`xclo_*` / `xclo:*`) the `adr-lbl`s name (xav-sclo-roots)
/// and the indexes of the transfers to rt_alloc_clo (xav-a64-alloc-roots).
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_a64_addr_tgts(std::vector<AlVal> imap, int64_t i, int64_t n, XaiStrIntMap l2b, std::string fn, std::vector<AlVal> addr, std::vector<AlVal> tgts, std::vector<AlVal> scl) {
  if (i >= n) {
    return std::make_tuple(addr, tgts, scl);
  } else {
    const auto ins = al_at(imap, i);
    const auto op = al_head(ins);
    const auto l = [&]() -> AlVal {
      const auto xar_case_k = op;
      if (al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("bl"))) {
        return xav_i1(ins);
      } else if (al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("adr-lbl")) || al_equal(xar_case_k, al_sym("adr-lbl-add"))) {
        return xav_i2(ins);
      } else if (al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbnz"))) {
        return xav_i3(ins);
      } else {
        return nullptr;
      }
    }();
    const auto adr = (al_eq(op, al_sym("adr-lbl")) || al_eq(op, al_sym("adr-lbl-add")));
    return xav_a64_addr_tgts(
      imap,
      al_fx_add(i, int64_t{1}),
      n,
      l2b,
      fn,
      al_if((al_truthy(adr) && al_has(l2b, xav_lbl_key(l))), [&]() { return al_cons(al_get(l2b, xav_lbl_key(l)), addr); }, [&]() { return addr; }),
      al_if((al_is_str(l) && (!(al_equal(l, fn)))), [&]() { return al_cons(l, tgts); }, [&]() { return tgts; }),
      [&]() -> AlVal {
        if (al_truthy(adr) && al_is_str(l) && (al_string_find(l, "xclo", int64_t{0}) >= int64_t{0})) {
          return al_cons(l, scl);
        } else if ((!al_truthy(adr)) && al_equal(l, "rt_alloc_clo")) {
          return al_cons(i, scl);
        } else {
          return scl;
        }
      }()
    );
  }
}

/// True when some label of `ts` is in `fresh` (the functions the previous round marked).
// local
[[nodiscard]] bool xav_a64_any_fresh_p(std::vector<AlVal> ts, XaiStrSet fresh) {
  if (al_list_empty(ts)) {
    return false;
  } else if (al_has(fresh, al_head(ts))) {
    return true;
  } else {
    return xav_a64_any_fresh_p(al_tail(ts), fresh);
  }
}

/// One round of the inter-procedural x9 summary: mark in `env` (xav-a64-env-fn-p) every function of `cfgs` (`(name . cfg)` pairs)
/// that reads x9 on entry, transfers to such a function included; `(values env added)`. Only the first round (`fresh`
/// nil) evaluates every function: a later one re-evaluates only a function naming one that the previous round added
/// (`fresh`), since nothing else its liveness reads has changed.
// local
[[nodiscard]] std::tuple<XaiStrSet, XaiStrSet> xav_a64_env_round(std::vector<AlVal> cfgs, XaiStrSet env, AlVal fresh, XaiStrSet added) {
  if (al_list_empty(cfgs)) {
    return std::make_tuple(env, added);
  } else {
    const auto nm = al_head(al_head(cfgs));
    const auto cfg = al_tail(al_head(cfgs));
    if (al_is_null(cfg) ||
      xav_a64_env_fn_p(nm, env) ||
      ((!al_is_null(fresh)) && (!(xav_a64_any_fresh_p(al_nth(int64_t{6}, cfg), fresh)))) ||
      (!(xav_a64_x9_live_in_p(cfg, env, AlMap{}, al_fx_add(al_nth(int64_t{2}, cfg), int64_t{2}))))) {
      return xav_a64_env_round(al_tail(cfgs), env, fresh, added);
    } else {
      return xav_a64_env_round(
        al_tail(cfgs),
        al_put(env, al_cat("\n", nm), true),
        fresh,
        al_put(added, nm, true)
      );
    }
  }
}

/// First round of the inter-procedural x9 summary fused with building the liveness CFGs, so each function's code is
/// walked while it is still cache-hot: (values cfgs env added), `cfgs` the `(name . cfg)` pairs (xav-a64-x9-cfg) of the
/// dump functions `fents`, `env` the function entries with every function found to read x9 on entry marked
/// (xav-a64-env-fn-p, as in xav-a64-env-round), and `added` the functions this round marked.
[[nodiscard]] std::tuple<std::vector<AlVal>, XaiStrSet, XaiStrSet> xav_a64_env_cfgs(auto fents, XaiStrSet env, bool strict_p) {
  return xav_a64_env_cfgs_loop(
    al_if(al_is_pair(fents), [&]() { return fents; }, [&]() { return nullptr; }),
    {},
    env,
    AlMap{},
    strict_p
  );
}

/// Loop of xav-a64-env-cfgs over the remaining entries `fents`.
// local
[[nodiscard]] std::tuple<std::vector<AlVal>, XaiStrSet, XaiStrSet> xav_a64_env_cfgs_loop(std::vector<AlVal> fents, std::vector<AlVal> cfgs, XaiStrSet env, XaiStrSet added, bool strict_p) {
  if (!al_is_pair(fents)) {
    return std::make_tuple(cfgs, env, added);
  } else {
    const auto fe = al_head(fents);
    const auto nm = al_if(al_is_pair(fe), [&]() { return al_head(fe); }, [&]() { return nullptr; });
    const auto cfg = xav_a64_x9_cfg(fe, strict_p);
    if (al_is_pair(cfg) &&
      al_is_str(nm) &&
      (!(xav_a64_env_fn_p(nm, env))) &&
      xav_a64_x9_live_in_p(cfg, env, AlMap{}, al_fx_add(al_nth(int64_t{2}, cfg), int64_t{2}))) {
      return xav_a64_env_cfgs_loop(
        al_tail(fents),
        al_cons(al_cons(nm, cfg), cfgs),
        al_put(env, al_cat("\n", nm), true),
        al_put(added, nm, true),
        strict_p
      );
    } else {
      return xav_a64_env_cfgs_loop(
        al_tail(fents),
        al_cons(al_cons(nm, cfg), cfgs),
        env,
        added,
        strict_p
      );
    }
  }
}

/// Environment readers of an AArch64 dump with no verified producer (xav-env-ungrounded over the liveness CFGs `cfgs`,
/// whose targets are the labels each function transfers to or takes the address of; `env` the x9 readers of
/// xav-a64-env-fix-rounds), value t, plus the functions whose `adr-lbl` / `adr-lbl-add` name a refused static closure
/// record (xav-sclo-roots over each CFG's `scl`, value its diagnostic), as on x86-64.
[[nodiscard]] AlMap xav_a64_env_roots(std::vector<AlVal> cfgs, XaiStrSet env, bool strict_p) {
  const auto adjl = xav_list_fold(
    [=](std::vector<AlVal> acc, auto c) -> std::vector<AlVal> {
      return al_cons(al_cons(al_head(c), al_if(al_is_pair(al_tail(c)), [&]() { return al_nth(int64_t{6}, al_tail(c)); }, [&]() { return nullptr; })), acc);
    },
    nullptr,
    cfgs
  );
  const auto refs = xav_list_fold(
    [=](std::vector<AlVal> acc, auto c) -> std::vector<AlVal> {
      if (al_is_pair(al_tail(c)) && al_is_pair(al_nth(int64_t{8}, al_tail(c)))) {
        return al_cons(al_cons(al_head(c), al_nth(int64_t{8}, al_tail(c))), acc);
      } else {
        return acc;
      }
    },
    nullptr,
    cfgs
  );
  const auto readers = xav_list_fold(
    [=](XaiStrSet acc, auto c) -> XaiStrSet {
      if (xav_a64_env_fn_p(al_head(c), env)) {
        return al_put(acc, al_head(c), true);
      } else {
        return acc;
      }
    },
    AlMap{},
    cfgs
  );
  return xav_sclo_roots(
    refs,
    false,
    env,
    readers,
    "x9",
    strict_p,
    xav_env_ungrounded(adjl, readers)
  );
}

/// Function entries `env` marked (xav-a64-env-fn-p) for each function of `cfgs` that reads x9 (its closure
/// environment) on entry, a least fixed point over direct and tail transfers: after the first round (xav-a64-env-cfgs),
/// iterate xav-a64-env-round from the functions `fresh` the previous round added until a round adds none or `k` rounds
/// ran. A function that loads through or computes from its entry x9 is found in the first round; a summary that has not
/// converged can only miss functions that merely forward x9 to a reader, whose own forwarding transfer then fails
/// xav-a64-sink-err, so it never accepts more.
[[nodiscard]] XaiStrSet xav_a64_env_fix_rounds(std::vector<AlVal> cfgs, XaiStrSet env, auto fresh, int64_t k) {
  const auto [env2, added] = xav_a64_env_round(cfgs, env, fresh, AlMap{});
  if ((al_len(added) > int64_t{0}) && (k > int64_t{0})) {
    return xav_a64_env_fix_rounds(cfgs, env2, added, al_fx_sub(k, int64_t{1}));
  } else {
    return env2;
  }
}

/// Scan one `mir-nhr` function's instruction list for IPRA eligibility and local written caller-saved GPR mask:
/// returns `(values w0 deps)` with `w0 = -1` if disqualified.
// local
[[nodiscard]] std::tuple<int64_t, std::vector<AlVal>> xav_amir_ipra_scan_insts(std::vector<AlVal> insts, int64_t idx, int64_t blk_start, auto imap, XaiStrIntMap l2b, XaiStrIntMap mir_nhr, auto jtbls, int64_t w0, std::vector<AlVal> deps) {
  if (al_list_empty(insts)) {
    return std::make_tuple(w0, deps);
  } else if (!al_is_pair(al_head(insts))) {
    return std::make_tuple(int64_t{-1}, {});
  } else {
    const auto ins = al_head(insts);
    const auto op = al_head(ins);
    const auto next_bs = [&]() -> AlVal {
      if ((op == int64_t{0}) ||
        (op == int64_t{5}) ||
        (op == int64_t{6}) ||
        (op == int64_t{7}) ||
        (op == int64_t{8}) ||
        (op == int64_t{21}) ||
        (op == int64_t{60})) {
        return al_fx_add(idx, int64_t{1});
      } else {
        return blk_start;
      }
    }();
    const auto [_rm, _wm, xrm, xwm] = xav_amir_rw_masks(ins);
    if ((op == int64_t{53}) ||
      (op == int64_t{54}) ||
      (op == int64_t{55}) ||
      (op == int64_t{243}) ||
      (op == int64_t{244}) ||
      (op == int64_t{59}) ||
      (op == int64_t{70}) ||
      (op == int64_t{71}) ||
      (op == int64_t{103}) ||
      (op == int64_t{104}) ||
      (op == int64_t{105}) ||
      (op == int64_t{150}) ||
      (op == int64_t{177}) ||
      (op == int64_t{178}) ||
      (op == int64_t{180}) ||
      (!((xrm | xwm) == int64_t{0}))) {
      return std::make_tuple(int64_t{-1}, {});
    } else if (op == int64_t{60}) {
      const auto tlbl = [&]() -> AlVal {
        if (al_is_pair(jtbls) && (!al_is_null(imap))) {
          return xav_amir_jtbl_find_mov(
            imap,
            blk_start,
            al_fx_sub(idx, int64_t{1}),
            xav_i1(ins),
            int64_t{3}
          );
        } else {
          return nullptr;
        }
      }();
      if ((!al_is_null(tlbl)) && al_truthy(xav_amir_jtbl_meta_local_p(jtbls, tlbl, l2b))) {
        return xav_amir_ipra_scan_insts(
          al_tail(insts),
          al_fx_add(idx, int64_t{1}),
          next_bs,
          imap,
          l2b,
          mir_nhr,
          jtbls,
          w0,
          deps
        );
      } else {
        return std::make_tuple(int64_t{-1}, {});
      }
    } else if ((op == int64_t{5}) ||
      (op == int64_t{6}) ||
      (op == int64_t{7}) ||
      (op == int64_t{8}) ||
      (op == int64_t{9})) {
      const auto tgt = al_if(((op == int64_t{5}) || (op == int64_t{6})), [&]() { return xav_i2(ins); }, [&]() { return xav_i1(ins); });
      if ((!(op == int64_t{9})) && al_has(l2b, xav_lbl_key(tgt))) {
        return xav_amir_ipra_scan_insts(
          al_tail(insts),
          al_fx_add(idx, int64_t{1}),
          next_bs,
          imap,
          l2b,
          mir_nhr,
          jtbls,
          w0,
          deps
        );
      } else if (al_is_str(tgt) && al_truthy(xav_amir_ipra_noreturn_p(tgt))) {
        return xav_amir_ipra_scan_insts(
          al_tail(insts),
          al_fx_add(idx, int64_t{1}),
          next_bs,
          imap,
          l2b,
          mir_nhr,
          jtbls,
          w0,
          deps
        );
      } else if (al_is_str(tgt) && al_has(mir_nhr, tgt)) {
        return xav_amir_ipra_scan_insts(
          al_tail(insts),
          al_fx_add(idx, int64_t{1}),
          next_bs,
          imap,
          l2b,
          mir_nhr,
          jtbls,
          w0,
          al_cons(tgt, deps)
        );
      } else {
        return std::make_tuple(int64_t{-1}, {});
      }
    } else {
      const auto iw = (xav_gpr_write_superset(ins) & int64_t{4039});
      return xav_amir_ipra_scan_insts(
        al_tail(insts),
        al_fx_add(idx, int64_t{1}),
        next_bs,
        imap,
        l2b,
        mir_nhr,
        jtbls,
        (w0 | iw),
        deps
      );
    }
  }
}

/// Collect optimistic IPRA candidates (`wmap`: fn -> local caller-saved write mask) and callee edges across `fents`.
// local
[[nodiscard]] std::tuple<XaiStrIntMap, std::vector<AlVal>> xav_amir_ipra_init(std::vector<AlVal> fents, XaiStrIntMap mir_nhr, AlMap icache, XaiStrIntMap wmap, std::vector<AlVal> edges) {
  if (al_list_empty(fents)) {
    return std::make_tuple(wmap, edges);
  } else {
    const auto fe = al_head(fents);
    const auto flen = al_if(al_is_pair(fe), [&]() { return xav_list_len(fe); }, [&]() { return int64_t{-1}; });
    const auto nm = al_if((flen >= int64_t{5}), [&]() { return al_str(al_nth(int64_t{0}, fe)); }, [&]() { return nullptr; });
    if (al_is_null(nm) ||
      (!(al_has(mir_nhr, nm))) ||
      al_is_null(icache) ||
      (!(al_has(icache, nm)))) {
      return xav_amir_ipra_init(al_tail(fents), mir_nhr, icache, wmap, edges);
    } else {
      const auto ix = al_get(icache, nm);
      const auto imap = al_nth(int64_t{1}, ix);
      const auto l2b = al_nth(int64_t{4}, ix);
      const auto jtbls = al_if((flen == int64_t{6}), [&]() { return al_nth(int64_t{5}, fe); }, [&]() { return nullptr; });
      const auto [w0, deps] = xav_amir_ipra_scan_insts(
        al_nth(int64_t{4}, fe),
        int64_t{0},
        int64_t{0},
        imap,
        l2b,
        mir_nhr,
        jtbls,
        int64_t{0},
        {}
      );
      if (w0 < int64_t{0}) {
        return xav_amir_ipra_init(al_tail(fents), mir_nhr, icache, wmap, edges);
      } else {
        return xav_amir_ipra_init(
          al_tail(fents),
          mir_nhr,
          icache,
          al_put(wmap, nm, w0),
          al_if(al_is_null(deps), [&]() { return edges; }, [&]() { return al_cons(al_cons(nm, deps), edges); })
        );
      }
    }
  }
}

/// True when every callee target in `ds` remains in IPRA map `wmap`.
// local
[[nodiscard]] bool xav_amir_ipra_deps_ok_p(std::vector<AlVal> ds, XaiStrIntMap wmap) {
  if (al_list_empty(ds)) {
    return true;
  } else if (!(al_has(wmap, al_head(ds)))) {
    return false;
  } else {
    return xav_amir_ipra_deps_ok_p(al_tail(ds), wmap);
  }
}

/// One GFP eligibility pruning pass over IPRA callee edges: drops any function calling a disqualified callee.
// local
[[nodiscard]] std::tuple<XaiStrIntMap, std::vector<AlVal>, bool> xav_amir_ipra_prune_pass(std::vector<AlVal> edges, XaiStrIntMap wmap, std::vector<AlVal> keep, bool chg) {
  if (al_list_empty(edges)) {
    return std::make_tuple(wmap, keep, chg);
  } else {
    const auto e = al_head(edges);
    const auto nm = al_head(e);
    if (!(al_has(wmap, nm))) {
      return xav_amir_ipra_prune_pass(al_tail(edges), wmap, keep, chg);
    } else if (xav_amir_ipra_deps_ok_p(al_tail(e), wmap)) {
      return xav_amir_ipra_prune_pass(al_tail(edges), wmap, al_cons(e, keep), chg);
    } else {
      return xav_amir_ipra_prune_pass(al_tail(edges), al_del(wmap, nm), keep, true);
    }
  }
}

/// Iterate IPRA GFP pruning until all surviving functions call only surviving IPRA functions.
// local
[[nodiscard]] std::tuple<XaiStrIntMap, std::vector<AlVal>> xav_amir_ipra_prune_fix(std::vector<AlVal> edges, XaiStrIntMap wmap) {
  const auto [w2, k2, chg] = xav_amir_ipra_prune_pass(edges, wmap, {}, false);
  if (al_truthy(chg)) {
    return xav_amir_ipra_prune_fix(k2, w2);
  } else {
    return std::make_tuple(w2, k2);
  }
}

/// Bitwise OR of `wmap[t]` over all callee labels `ds`.
// local
[[nodiscard]] int64_t xav_amir_ipra_union_deps(std::vector<AlVal> ds, XaiStrIntMap wmap, int64_t acc) {
  if (al_list_empty(ds)) {
    return acc;
  } else {
    return xav_amir_ipra_union_deps(
      al_tail(ds),
      wmap,
      (acc | al_map_get_or(wmap, al_head(ds), int64_t{4039}))
    );
  }
}

/// One LFP pass propagating transitive caller-saved GPR write masks across surviving IPRA edges.
// local
[[nodiscard]] std::tuple<XaiStrIntMap, bool> xav_amir_ipra_lfp_pass(std::vector<AlVal> edges, XaiStrIntMap wmap, bool chg) {
  if (al_list_empty(edges)) {
    return std::make_tuple(wmap, chg);
  } else {
    const auto e = al_head(edges);
    const auto nm = al_head(e);
    const auto ov = al_map_get_or(wmap, nm, int64_t{4039});
    const auto nv = xav_amir_ipra_union_deps(al_tail(e), wmap, ov);
    if (nv == ov) {
      return xav_amir_ipra_lfp_pass(al_tail(edges), wmap, chg);
    } else {
      return xav_amir_ipra_lfp_pass(al_tail(edges), al_put(wmap, nm, nv), true);
    }
  }
}

/// Iterate IPRA LFP write-mask propagation to convergence, failing closed to empty map if the step cap expires.
// local
[[nodiscard]] XaiStrIntMap xav_amir_ipra_lfp_fix(std::vector<AlVal> edges, XaiStrIntMap wmap, int64_t steps) {
  if (steps <= int64_t{0}) {
    return AlMap{};
  } else {
    const auto [w2, chg] = xav_amir_ipra_lfp_pass(edges, wmap, false);
    if (al_truthy(chg)) {
      return xav_amir_ipra_lfp_fix(edges, w2, al_fx_sub(steps, int64_t{1}));
    } else {
      return w2;
    }
  }
}

/// Independently compute per-function conservative caller-saved GPR clobber masks (`0..4039`) for closed `no-tc`
/// integer-only `mir-nhr` functions in `fents` (rt-tbls slot 13).
[[nodiscard]] XaiStrIntMap xav_amir_compute_ipra(std::vector<AlVal> fents, XaiStrIntMap mir_nhr, AlMap icache) {
  if (al_list_empty(fents) || (al_len(mir_nhr) == int64_t{0})) {
    return AlMap{};
  } else {
    const auto [w0, edges0] = xav_amir_ipra_init(fents, mir_nhr, icache, AlMap{}, {});
    if (al_is_null(edges0)) {
      return w0;
    } else {
      const auto [w1, edges1] = xav_amir_ipra_prune_fix(edges0, w0);
      if (al_is_null(edges1)) {
        return w1;
      } else {
        return xav_amir_ipra_lfp_fix(
          edges1,
          w1,
          al_fx_add(int64_t{2}, al_fx_mul(int64_t{16}, al_len(w1)))
        );
      }
    }
  }
}

/// True when TC byte span `[lo, hi)` overlaps any user-writable data TC slot (`extra-argc` 200, `mv-count` 216,
/// `mv-roots` [232, 264), `extra-args` [512, 8704), or FFI scratch [70016, 70064)).
[[nodiscard]] bool xav_a64_tc_wr_overlap_p(int64_t lo, int64_t hi) {
  return (((lo < int64_t{208}) && (hi > int64_t{200})) ||
    ((lo < int64_t{224}) && (hi > int64_t{216})) ||
    ((lo < int64_t{264}) && (hi > int64_t{232})) ||
    ((lo < int64_t{8704}) && (hi > int64_t{512})) ||
    ((lo < int64_t{70064}) && (hi > int64_t{70016})));
}

/// True when TC word map `tcf` holds static-label taint in any writable TC slot (or callee sentinel `-16`).
[[nodiscard]] bool xav_a64_tcf_has_sa_p(XaiIntIntMap tcf) {
  return ((al_len(tcf) > int64_t{0}) &&
    (al_has(tcf, int64_t{-16}) ||
      al_truthy(al_map_fold([=](bool acc, int64_t k, int64_t v) -> bool {
        return (acc || ((k >= int64_t{0}) && (!((v & int64_t{2}) == int64_t{0}))));
      }, nullptr, tcf))));
}

/// Format diagnostic when static-label-tainted input mask `hit` (bits 0..7 GPR, bit 8 FP, bit 9 TC) enters `who`.
[[nodiscard]] std::string xav_a64_sa_sink_msg(int64_t hit, std::string who, std::string fn_name, int64_t idx) {
  return al_cat(fn_name, "@", al_str(idx), ": forbidden static code/data label address passed in ", [&]() -> AlVal {
    if (!((hit & int64_t{255}) == int64_t{0})) {
      return al_cat("x", al_str(xav_a64_first_bit((hit & int64_t{255}), int64_t{0})));
    } else if (!((hit & int64_t{256}) == int64_t{0})) {
      return "fp";
    } else {
      return "tc";
    }
  }(), " to ", who, " (stores through parameter)");
}

/// Clear clean-overwrite bit 16 on every key in `tcf` when a callee sets sentinel `-16` (`tc-out`).
[[nodiscard]] XaiIntIntMap xav_a64_tcf_clr_ovr(XaiIntIntMap tcf) {
  if (al_len(tcf) == int64_t{0}) {
    return tcf;
  } else {
    return al_map_fold([=](XaiIntIntMap m, int64_t k, int64_t v) -> XaiIntIntMap {
      if ((v & int64_t{16}) == int64_t{0}) {
        return m;
      } else {
        const auto nv = (v & int64_t{15});
        if (nv == int64_t{0}) {
          return al_del(m, k);
        } else {
          return al_put(m, k, nv);
        }
      }
    }, tcf, tcf);
  }
}

/// Join two packed TC-read masks `a` and `b`: bitwise OR on bits 0..50 and `max` on the 8-bit `hi-n` slot count (bits 51..58).
[[nodiscard]] int64_t xav_a64_sa_tr_or(int64_t a, int64_t b) {
  const auto ha = (al_shr(a, int64_t{51}) & int64_t{255});
  const auto hb = (al_shr(b, int64_t{51}) & int64_t{255});
  const auto hm = al_if((ha > hb), [&]() { return ha; }, [&]() { return hb; });
  return (((a & int64_t{2251799813685247LL}) | (b & int64_t{2251799813685247LL})) | al_shl(hm, int64_t{51}));
}

/// True when `tcf` has static-label taint on any high TC extra-arg slot `k` in `[k, end)` (`[512+8*k]`).
// local
[[nodiscard]] bool xav_a64_tcf_hits_hi_p(XaiIntIntMap tcf, int64_t k, int64_t end) {
  if (k >= end) {
    return false;
  } else {
    const auto lo = al_fx_add(int64_t{512}, al_fx_mul(k, int64_t{8}));
    const auto v = al_map_get_or(tcf, lo, int64_t{0});
    if ((!((v & int64_t{2}) == int64_t{0})) ||
      (al_has(tcf, int64_t{-16}) && ((v & int64_t{16}) == int64_t{0}))) {
      return true;
    } else {
      return xav_a64_tcf_hits_hi_p(tcf, al_fx_add(k, int64_t{1}), end);
    }
  }
}

/// True when `tcf` has static-label taint on any TC slot read by mask `tcrd` (bits 0..31 = `[512+8k]`, bit 32 = wildcard,
/// bits 51..58 = high slots `32..32+hi-n-1`); respects bit 16 clean overwrites performed after a callee set sentinel `-16`.
[[nodiscard]] bool xav_a64_tcf_hits_rd_p(XaiIntIntMap tcf, int64_t tcrd) {
  const auto hn = (al_shr(tcrd, int64_t{51}) & int64_t{255});
  if ((tcrd == int64_t{0}) || (al_len(tcf) == int64_t{0})) {
    return false;
  } else if (!((tcrd & int64_t{4294967296LL}) == int64_t{0})) {
    return xav_a64_tcf_has_sa_p(tcf);
  } else if ((hn > int64_t{0}) && xav_a64_tcf_hits_hi_p(tcf, int64_t{32}, al_fx_add(int64_t{32}, hn))) {
    return true;
  } else {
    const auto lo32 = (tcrd & int64_t{4294967295LL});
    if (lo32 == int64_t{0}) {
      return false;
    } else {
      const auto k = xav_a64_first_bit(lo32, int64_t{0});
      const auto lo = al_fx_add(int64_t{512}, al_fx_mul(k, int64_t{8}));
      const auto v = al_map_get_or(tcf, lo, int64_t{0});
      if ((!((v & int64_t{2}) == int64_t{0})) ||
        (al_has(tcf, int64_t{-16}) && ((v & int64_t{16}) == int64_t{0}))) {
        return true;
      } else {
        return xav_a64_tcf_hits_rd_p(tcf, (lo32 & al_fx_sub(lo32, int64_t{1})));
      }
    }
  }
}

/// Read the 12-bit provenance mask of GPR `r` (0..29) from packed 60-bit words `p0..p5` (5 regs per word).
/// Extract 12-bit provenance of GPR `r` (0..29) from packed 60-bit words `p0..p5` (5 lanes per word) via balanced split.
[[nodiscard]] int64_t xav_a64_p_get(int64_t r, int64_t p0, int64_t p1, int64_t p2, int64_t p3, int64_t p4, int64_t p5) {
  if (r < int64_t{15}) {
    if (r < int64_t{5}) {
      if ((r < int64_t{0}) || (p0 == int64_t{0})) {
        return int64_t{0};
      } else {
        return (al_shr(p0, al_fx_mul(r, int64_t{12})) & int64_t{4095});
      }
    } else if (r < int64_t{10}) {
      if (p1 == int64_t{0}) {
        return int64_t{0};
      } else {
        return (al_shr(p1, al_fx_mul(al_fx_sub(r, int64_t{5}), int64_t{12})) & int64_t{4095});
      }
    } else {
      if (p2 == int64_t{0}) {
        return int64_t{0};
      } else {
        return (al_shr(p2, al_fx_mul(al_fx_sub(r, int64_t{10}), int64_t{12})) & int64_t{4095});
      }
    }
  } else if (r < int64_t{20}) {
    if (p3 == int64_t{0}) {
      return int64_t{0};
    } else {
      return (al_shr(p3, al_fx_mul(al_fx_sub(r, int64_t{15}), int64_t{12})) & int64_t{4095});
    }
  } else if (r < int64_t{25}) {
    if (p4 == int64_t{0}) {
      return int64_t{0};
    } else {
      return (al_shr(p4, al_fx_mul(al_fx_sub(r, int64_t{20}), int64_t{12})) & int64_t{4095});
    }
  } else if (r < int64_t{30}) {
    if (p5 == int64_t{0}) {
      return int64_t{0};
    } else {
      return (al_shr(p5, al_fx_mul(al_fx_sub(r, int64_t{25}), int64_t{12})) & int64_t{4095});
    }
  } else {
    return int64_t{0};
  }
}

/// Replace 12-bit slot `idx` (0..4) in packed 60-bit word `w` with `v`.
[[nodiscard]] int64_t xav_a64_p_put_w(int64_t w, int64_t idx, int64_t v) {
  const auto sh = al_fx_mul(idx, int64_t{12});
  const auto clr = (al_shl(int64_t{4095}, sh) ^ int64_t{1152921504606846975LL});
  return ((w & clr) | al_shl((v & int64_t{4095}), sh));
}

/// Return updated `(p0..p5)` with GPR `r` (0..29) set to 12-bit provenance `v`.
[[nodiscard]] std::tuple<int64_t, int64_t, int64_t, int64_t, int64_t, int64_t> xav_a64_p_set(int64_t r, int64_t v, int64_t p0, int64_t p1, int64_t p2, int64_t p3, int64_t p4, int64_t p5) {
  if ((r < int64_t{0}) || (r >= int64_t{30})) {
    return std::make_tuple(p0, p1, p2, p3, p4, p5);
  } else if (r < int64_t{5}) {
    return std::make_tuple(xav_a64_p_put_w(p0, r, v), p1, p2, p3, p4, p5);
  } else if (r < int64_t{10}) {
    return std::make_tuple(p0, xav_a64_p_put_w(p1, al_fx_sub(r, int64_t{5}), v), p2, p3, p4, p5);
  } else if (r < int64_t{15}) {
    return std::make_tuple(p0, p1, xav_a64_p_put_w(p2, al_fx_sub(r, int64_t{10}), v), p3, p4, p5);
  } else if (r < int64_t{20}) {
    return std::make_tuple(p0, p1, p2, xav_a64_p_put_w(p3, al_fx_sub(r, int64_t{15}), v), p4, p5);
  } else if (r < int64_t{25}) {
    return std::make_tuple(p0, p1, p2, p3, xav_a64_p_put_w(p4, al_fx_sub(r, int64_t{20}), v), p5);
  } else {
    return std::make_tuple(p0, p1, p2, p3, p4, xav_a64_p_put_w(p5, al_fx_sub(r, int64_t{25}), v));
  }
}

/// Union of 12-bit provenances across all GPRs set in 30-bit mask `rm`.
[[nodiscard]] int64_t xav_a64_p_read_mask(int64_t rm, int64_t p0, int64_t p1, int64_t p2, int64_t p3, int64_t p4, int64_t p5, int64_t acc) {
  if (rm == int64_t{0}) {
    return acc;
  } else {
    const auto r = xav_a64_first_bit(rm, int64_t{0});
    return xav_a64_p_read_mask(
      (rm & al_fx_sub(rm, int64_t{1})),
      p0,
      p1,
      p2,
      p3,
      p4,
      p5,
      (acc | xav_a64_p_get(r, p0, p1, p2, p3, p4, p5))
    );
  }
}

/// Write 12-bit provenance `v` into every GPR set in 30-bit mask `wm`.
[[nodiscard]] std::tuple<int64_t, int64_t, int64_t, int64_t, int64_t, int64_t> xav_a64_p_set_mask(int64_t wm, int64_t v, int64_t p0, int64_t p1, int64_t p2, int64_t p3, int64_t p4, int64_t p5) {
  if (wm == int64_t{0}) {
    return std::make_tuple(p0, p1, p2, p3, p4, p5);
  } else {
    const auto r = xav_a64_first_bit(wm, int64_t{0});
    const auto [q0, q1, q2, q3, q4, q5] = xav_a64_p_set(r, v, p0, p1, p2, p3, p4, p5);
    return xav_a64_p_set_mask((wm & al_fx_sub(wm, int64_t{1})), v, q0, q1, q2, q3, q4, q5);
  }
}

/// Read 12-bit provenance of FP register `d` (0..31) from `(fp0, fp1, fph)`.
[[nodiscard]] int64_t xav_a64_fp_get(int64_t d, int64_t fp0, int64_t fp1, int64_t fph) {
  if ((d < int64_t{0}) || (d >= int64_t{32})) {
    return int64_t{0};
  } else if (d < int64_t{5}) {
    return (al_shr(fp0, al_fx_mul(d, int64_t{12})) & int64_t{4095});
  } else if (d < int64_t{8}) {
    return (al_shr(fp1, al_fx_mul(al_fx_sub(d, int64_t{5}), int64_t{12})) & int64_t{4095});
  } else if (d < int64_t{16}) {
    return (al_shr(fp1, int64_t{48}) & int64_t{4095});
  } else {
    return (al_if(((fph & xav_bit(al_fx_sub(d, int64_t{16}))) == int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return (al_shr(fp1, int64_t{36}) & int64_t{4095}); }) | (((fph & xav_bit(d)) == int64_t{0}) ? int64_t{0} : int64_t{256}));
  }
}

/// Union of 12-bit provenances across all FP registers set in 32-bit mask `fm`.
[[nodiscard]] int64_t xav_a64_fp_read_mask(int64_t fm, int64_t fp0, int64_t fp1, int64_t fph, int64_t acc) {
  if (fm == int64_t{0}) {
    return acc;
  } else {
    const auto d = xav_a64_first_bit(fm, int64_t{0});
    return xav_a64_fp_read_mask(
      (fm & al_fx_sub(fm, int64_t{1})),
      fp0,
      fp1,
      fph,
      (acc | xav_a64_fp_get(d, fp0, fp1, fph))
    );
  }
}

/// Write 12-bit provenance `v` into FP register `d` (0..31) in `(fp0, fp1, fph)`.
[[nodiscard]] std::tuple<int64_t, int64_t, int64_t> xav_a64_fp_set(int64_t d, int64_t v, int64_t fp0, int64_t fp1, int64_t fph) {
  if ((d < int64_t{0}) || (d >= int64_t{32})) {
    return std::make_tuple(fp0, fp1, fph);
  } else if (d < int64_t{5}) {
    return std::make_tuple(xav_a64_p_put_w(fp0, d, v), fp1, fph);
  } else if (d < int64_t{8}) {
    return std::make_tuple(fp0, xav_a64_p_put_w(fp1, al_fx_sub(d, int64_t{5}), v), fph);
  } else if (d < int64_t{16}) {
    return std::make_tuple(fp0, (fp1 | al_shl((v & int64_t{4095}), int64_t{48})), fph);
  } else {
    const auto gb = xav_bit(al_fx_sub(d, int64_t{16}));
    const auto ib = xav_bit(d);
    const auto h0 = (fph & (ib ^ int64_t{4294967295LL}));
    if (v == int64_t{0}) {
      return std::make_tuple(fp0, fp1, (h0 & (gb ^ int64_t{4294967295LL})));
    } else {
      return std::make_tuple(fp0, (fp1 | al_shl((v & int64_t{4095}), int64_t{36})), (h0 | gb));
    }
  }
}

/// Write 12-bit provenance `v` into every FP register set in 32-bit mask `dm`.
[[nodiscard]] std::tuple<int64_t, int64_t, int64_t> xav_a64_fp_set_mask(int64_t dm, int64_t v, int64_t fp0, int64_t fp1, int64_t fph) {
  if (dm == int64_t{0}) {
    return std::make_tuple(fp0, fp1, fph);
  } else {
    const auto d = xav_a64_first_bit(dm, int64_t{0});
    const auto [q0, q1, qh] = xav_a64_fp_set(d, v, fp0, fp1, fph);
    return xav_a64_fp_set_mask((dm & al_fx_sub(dm, int64_t{1})), v, q0, q1, qh);
  }
}

/// Union of all caller-saved FP provenances (`d0..d7` and active `d16..d31`) for passing `fp-in` into a callee.
[[nodiscard]] int64_t xav_a64_fp_caller_union(int64_t fp0, int64_t fp1, int64_t fph) {
  return ((fp0 & int64_t{4095}) | ((al_shr(fp0, int64_t{12}) & int64_t{4095}) | ((al_shr(fp0, int64_t{24}) & int64_t{4095}) | ((al_shr(fp0, int64_t{36}) & int64_t{4095}) | ((al_shr(fp0, int64_t{48}) & int64_t{4095}) | ((fp1 & int64_t{4095}) | ((al_shr(fp1, int64_t{12}) & int64_t{4095}) | ((al_shr(fp1, int64_t{24}) & int64_t{4095}) | (al_if(((fph & int64_t{65535}) == int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return (al_shr(fp1, int64_t{36}) & int64_t{4095}); }) | ((al_shr(fph, int64_t{16}) == int64_t{0}) ? int64_t{0} : int64_t{256}))))))))));
}

/// Apply a 10-bit callee input dependency mask `dep` to caller's current `(p0, p1, afp, atc)` -> 12-bit provenance.
[[nodiscard]] int64_t xav_a64_sa_apply_dep(int64_t dep, int64_t p0, int64_t p1, int64_t afp, int64_t atc) {
  if (dep == int64_t{0}) {
    return int64_t{0};
  } else {
    return ((al_if(((dep & int64_t{1}) == int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return (p0 & int64_t{4095}); }) | (al_if(((dep & int64_t{2}) == int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return (al_shr(p0, int64_t{12}) & int64_t{4095}); }) | (al_if(((dep & int64_t{4}) == int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return (al_shr(p0, int64_t{24}) & int64_t{4095}); }) | (al_if(((dep & int64_t{8}) == int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return (al_shr(p0, int64_t{36}) & int64_t{4095}); }) | al_if(((dep & int64_t{16}) == int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return (al_shr(p0, int64_t{48}) & int64_t{4095}); }))))) | (al_if(((dep & int64_t{32}) == int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return (p1 & int64_t{4095}); }) | (al_if(((dep & int64_t{64}) == int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return (al_shr(p1, int64_t{12}) & int64_t{4095}); }) | (al_if(((dep & int64_t{128}) == int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return (al_shr(p1, int64_t{24}) & int64_t{4095}); }) | ((((dep & int64_t{256}) == int64_t{0}) ? int64_t{0} : afp) | (((dep & int64_t{512}) == int64_t{0}) ? int64_t{0} : atc))))));
  }
}

/// Union of 12-bit provenances in `x29`-slot map `sp-sa` whose 8-byte word overlaps `[lo, lo + w)`, plus `sp-unk`.
[[nodiscard]] int64_t xav_a64_sa_stk_read(auto sp_sa, int64_t sp_unk, int64_t lo, int64_t w) {
  if (al_is_null(sp_sa)) {
    return sp_unk;
  } else {
    const auto hi = al_fx_add(lo, w);
    return al_map_fold([=](int64_t acc, int64_t k, int64_t v) -> int64_t {
      if ((k < hi) && (al_fx_add(k, int64_t{8}) > lo)) {
        return (acc | v);
      } else {
        return acc;
      }
    }, sp_unk, sp_sa);
  }
}

/// Union of all 12-bit provenances stored anywhere in `sp-sa` plus `sp-unk` (for unknown-offset `sp`/`spm` loads).
[[nodiscard]] int64_t xav_a64_sa_stk_all(auto sp_sa, int64_t sp_unk) {
  if (al_is_null(sp_sa)) {
    return sp_unk;
  } else {
    return al_map_fold([=](int64_t acc, [[maybe_unused]] auto _k, int64_t v) -> int64_t {
      return (acc | v);
    }, sp_unk, sp_sa);
  }
}

/// Update one exact 8-byte `x29` stack slot `lo` in `sp-sa` to 12-bit provenance `v` (dropping 0 entries).
[[nodiscard]] AlVal xav_a64_sa_stk_put(auto sp_sa, int64_t lo, int64_t v) {
  if (v == int64_t{0}) {
    if ((!al_is_null(sp_sa)) && al_has(sp_sa, lo)) {
      const auto m1 = al_del(sp_sa, lo);
      if (al_len(m1) == int64_t{0}) {
        return nullptr;
      } else {
        return m1;
      }
    } else {
      return sp_sa;
    }
  } else if (al_is_null(sp_sa)) {
    return al_put(AlMap{}, lo, v);
  } else {
    return al_put(sp_sa, lo, v);
  }
}

/// Join two `x29`-slot provenance maps by pointwise bitwise OR of 12-bit masks.
[[nodiscard]] AlVal xav_a64_sa_stk_join(auto a, auto b) {
  if (al_is_null(a)) {
    return b;
  } else if (al_is_null(b)) {
    return a;
  } else if (al_eq(a, b)) {
    return a;
  } else {
    return al_map_fold([=](AlMap acc, int64_t k, int64_t v) -> AlMap {
      const auto ov = al_map_get_or(acc, k, int64_t{0});
      if ((ov | v) == ov) {
        return acc;
      } else {
        return al_put(acc, k, (ov | v));
      }
    }, a, b);
  }
}

/// Exact equality of two `x29`-slot provenance maps.
[[nodiscard]] bool xav_a64_sa_stk_eq_p(auto a, auto b) {
  if (al_eq(a, b)) {
    return true;
  } else if (al_is_null(a) || al_is_null(b)) {
    return false;
  } else if (!(al_len(a) == al_len(b))) {
    return false;
  } else {
    return al_truthy(al_map_fold([=](bool acc, int64_t k, int64_t v) -> bool {
      return (acc && (al_map_get_or(b, k, int64_t{-1}) == v));
    }, true, a));
  }
}

/// Accumulate a single 12-bit provenance `v` for return GPR lane `r` (0..7) into `(gen, g0, g1)`.
[[nodiscard]] std::tuple<int64_t, int64_t, int64_t> xav_a64_sa_acc_gpr(int64_t r, int64_t v, int64_t gen, int64_t g0, int64_t g1) {
  if (v == int64_t{0}) {
    return std::make_tuple(gen, g0, g1);
  } else {
    const auto ng = al_if(((v & int64_t{1024}) == int64_t{0}), [&]() { return gen; }, [&]() { return (gen | xav_bit(r)); });
    const auto d = ((v & int64_t{1023}) | (((v & int64_t{2048}) == int64_t{0}) ? int64_t{0} : int64_t{512}));
    if (r < int64_t{4}) {
      return std::make_tuple(ng, (g0 | al_shl(d, al_fx_mul(r, int64_t{10}))), g1);
    } else {
      return std::make_tuple(ng, g0, (g1 | al_shl(d, al_fx_mul(al_fx_sub(r, int64_t{4}), int64_t{10}))));
    }
  }
}

/// Accumulate a single 12-bit provenance `v` for return FP lane `d` (0..7) into `(gen, f0, f1)`.
[[nodiscard]] std::tuple<int64_t, int64_t, int64_t> xav_a64_sa_acc_fp(int64_t d, int64_t v, int64_t gen, int64_t f0, int64_t f1) {
  if (v == int64_t{0}) {
    return std::make_tuple(gen, f0, f1);
  } else {
    const auto ng = al_if(((v & int64_t{1024}) == int64_t{0}), [&]() { return gen; }, [&]() { return (gen | xav_bit(al_fx_add(d, int64_t{8}))); });
    const auto dep = ((v & int64_t{1023}) | (((v & int64_t{2048}) == int64_t{0}) ? int64_t{0} : int64_t{512}));
    if (d < int64_t{4}) {
      return std::make_tuple(ng, (f0 | al_shl(dep, al_fx_mul(d, int64_t{10}))), f1);
    } else {
      return std::make_tuple(ng, f0, (f1 | al_shl(dep, al_fx_mul(al_fx_sub(d, int64_t{4}), int64_t{10}))));
    }
  }
}

/// Union of all 12-bit provenances written to TC slots in `tc` (`nil` or `(cons tc-map tc-unk)`).
[[nodiscard]] int64_t xav_a64_sa_tc_out(auto tc) {
  if (al_is_null(tc)) {
    return int64_t{0};
  } else {
    return al_map_fold([=](int64_t acc, [[maybe_unused]] auto _k, int64_t v) -> int64_t {
      return (acc | v);
    }, al_tail(tc), al_head(tc));
  }
}

/// Convert TC read `[lo, lo + w)` to a 33-bit read mask (bits 0..31 = exact 8B slots `[512..768)`, bit 32 = any other);
/// `[216, 224)` (`mv-count`) is tracked lazily via provenance bit 11 (`2048`) and promotes to bit 32 only if it reaches
/// a store, call argument, or return.
[[nodiscard]] int64_t xav_a64_sa_tc_rd_bit(int64_t lo, int64_t w) {
  if (!(xav_a64_tc_wr_overlap_p(lo, al_fx_add(lo, w)))) {
    return int64_t{0};
  } else if ((lo == int64_t{216}) && (w == int64_t{8})) {
    return int64_t{0};
  } else if ((w == int64_t{8}) &&
    (lo >= int64_t{512}) &&
    (lo < int64_t{768}) &&
    ((lo & int64_t{7}) == int64_t{0})) {
    return xav_bit(al_shr(al_fx_sub(lo, int64_t{512}), int64_t{3}));
  } else if ((w == int64_t{8}) &&
    (lo >= int64_t{768}) &&
    (lo < int64_t{2808}) &&
    ((lo & int64_t{7}) == int64_t{0})) {
    return al_shl(al_fx_sub(al_shr(al_fx_sub(lo, int64_t{512}), int64_t{3}), int64_t{31}), int64_t{51});
  } else {
    return int64_t{4294967296LL};
  }
}

/// Fold high TC extra-arg slots `k` in `[k, end)` (`lo = 512 + 8*k >= 768`) against caller TC state `tc`.
// local
[[nodiscard]] std::tuple<int64_t, int64_t> xav_a64_sa_tc_arg_hi(auto tc, int64_t k, int64_t end, int64_t acc_v, int64_t acc_r) {
  if (k >= end) {
    return std::make_tuple(acc_v, acc_r);
  } else {
    const auto lo = al_fx_add(int64_t{512}, al_fx_mul(k, int64_t{8}));
    if ((!al_is_null(tc)) && al_has(al_head(tc), lo)) {
      return xav_a64_sa_tc_arg_hi(
        tc,
        al_fx_add(k, int64_t{1}),
        end,
        (acc_v | (al_get(al_head(tc), lo) | al_tail(tc))),
        acc_r
      );
    } else {
      return xav_a64_sa_tc_arg_hi(
        tc,
        al_fx_add(k, int64_t{1}),
        end,
        (acc_v | (int64_t{512} | al_if(al_is_null(tc), [&]() { return int64_t{0}; }, [&]() { return al_tail(tc); }))),
        xav_a64_sa_tr_or(acc_r, al_shl(al_fx_sub(k, int64_t{31}), int64_t{51}))
      );
    }
  }
}

/// Compute `(values atc pass-tcrd)` for a callee reading TC slot mask `tcrd` under caller TC state `tc`: slots
/// overwritten in `tc` pass their stored provenance (not `tc-in`), while unwritten slots pass `512` (or exact slot bit
/// `1 << k` when `tc-probe` is set for `k < 8`) and propagate upward.
[[nodiscard]] std::tuple<int64_t, int64_t> xav_a64_sa_tc_arg_for(auto tc, int64_t tcrd, int64_t acc_v, int64_t acc_r, int64_t tc_probe) {
  const auto hn = (al_shr(tcrd, int64_t{51}) & int64_t{255});
  if (tcrd == int64_t{0}) {
    return std::make_tuple(acc_v, acc_r);
  } else if (!((tcrd & int64_t{4294967296LL}) == int64_t{0})) {
    return std::make_tuple((acc_v | (int64_t{512} | xav_a64_sa_tc_out(tc))), xav_a64_sa_tr_or(acc_r, int64_t{4294967296LL}));
  } else if (hn > int64_t{0}) {
    const auto [av1, ar1] = xav_a64_sa_tc_arg_hi(tc, int64_t{32}, al_fx_add(int64_t{32}, hn), acc_v, acc_r);
    return xav_a64_sa_tc_arg_for(tc, (tcrd & int64_t{4294967295LL}), av1, ar1, tc_probe);
  } else {
    const auto k = xav_a64_first_bit(tcrd, int64_t{0});
    const auto lo = al_fx_add(int64_t{512}, al_fx_mul(k, int64_t{8}));
    const auto rest = (tcrd & al_fx_sub(tcrd, int64_t{1}));
    const auto ib = [&]() -> AlVal {
      if ((tc_probe == int64_t{1}) && (k < int64_t{8})) {
        return xav_bit(k);
      } else if ((tc_probe == int64_t{2}) && (k >= int64_t{8}) && (k < int64_t{16})) {
        return xav_bit(al_fx_sub(k, int64_t{8}));
      } else {
        return int64_t{512};
      }
    }();
    if ((!al_is_null(tc)) && al_has(al_head(tc), lo)) {
      return xav_a64_sa_tc_arg_for(
        tc,
        rest,
        (acc_v | (al_get(al_head(tc), lo) | al_tail(tc))),
        acc_r,
        tc_probe
      );
    } else {
      return xav_a64_sa_tc_arg_for(
        tc,
        rest,
        (acc_v | (ib | al_if(al_is_null(tc), [&]() { return int64_t{0}; }, [&]() { return al_tail(tc); }))),
        xav_a64_sa_tr_or(acc_r, xav_bit(k)),
        tc_probe
      );
    }
  }
}

/// Read `(values prov rd-bit)` for TC bytes `[lo, lo + w)` under `tc`: overwritten exact slots yield their stored
/// provenance and `rd-bit = 0`, `[216, 224)` yields lazy bit 11 (`2048`), and other untouched writable slots yield `512`
/// (or exact slot bit `1 << (k - 8*(tc-probe - 1))` when `tc-probe` is `1` for `0..7` or `2` for `8..15`).
[[nodiscard]] std::tuple<int64_t, int64_t> xav_a64_sa_tc_read_info(auto tc, int64_t lo, int64_t w, int64_t tc_probe) {
  const auto is_mv = ((lo == int64_t{216}) && (w == int64_t{8}));
  const auto in_ea = xav_a64_tc_wr_overlap_p(lo, al_fx_add(lo, w));
  const auto in_bit = [&]() -> AlVal {
    if (al_truthy(is_mv)) {
      return int64_t{2048};
    } else if ((tc_probe == int64_t{1}) &&
      (w == int64_t{8}) &&
      (lo >= int64_t{512}) &&
      (lo < int64_t{576}) &&
      ((lo & int64_t{7}) == int64_t{0})) {
      return xav_bit(al_shr(al_fx_sub(lo, int64_t{512}), int64_t{3}));
    } else if ((tc_probe == int64_t{2}) &&
      (w == int64_t{8}) &&
      (lo >= int64_t{576}) &&
      (lo < int64_t{640}) &&
      ((lo & int64_t{7}) == int64_t{0})) {
      return xav_bit(al_fx_sub(al_shr(al_fx_sub(lo, int64_t{512}), int64_t{3}), int64_t{8}));
    } else if (al_truthy(in_ea)) {
      return int64_t{512};
    } else {
      return int64_t{0};
    }
  }();
  if (al_is_null(tc)) {
    if (in_bit == int64_t{0}) {
      return std::make_tuple(int64_t{0}, int64_t{0});
    } else {
      return std::make_tuple(in_bit, xav_a64_sa_tc_rd_bit(lo, w));
    }
  } else if ((w == int64_t{8}) && al_has(al_head(tc), lo)) {
    return std::make_tuple((al_get(al_head(tc), lo) | al_tail(tc)), int64_t{0});
  } else {
    return std::make_tuple((in_bit | al_tail(tc)), al_if((in_bit == int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return xav_a64_sa_tc_rd_bit(lo, w); }));
  }
}

/// Record an exact 8-byte TC extra-arg store at `lo` with provenance `v` (preserving 0 to clear `tc-in` at `lo`).
[[nodiscard]] AlVal xav_a64_sa_tc_put(auto tc, int64_t lo, int64_t v) {
  if (al_is_null(tc)) {
    return al_cons(al_put(AlMap{}, lo, v), int64_t{0});
  } else {
    return al_cons(al_put(al_head(tc), lo, v), al_tail(tc));
  }
}

/// Record an unknown-offset or callee-returned TC taint `v` into `tc`.
[[nodiscard]] AlVal xav_a64_sa_tc_or_unk(auto tc, int64_t v) {
  if (v == int64_t{0}) {
    return tc;
  } else if (al_is_null(tc)) {
    return al_cons(AlMap{}, v);
  } else {
    return al_cons(al_head(tc), (al_tail(tc) | v));
  }
}

/// Sound join of two TC state representations `a` and `b` (an extra-arg slot overwritten on only one edge keeps `512`).
[[nodiscard]] AlVal xav_a64_sa_tc_join(auto a, auto b) {
  if (al_eq(a, b)) {
    return a;
  } else if (al_is_null(a)) {
    return al_cons(al_map_fold([=](AlMap m, int64_t k, int64_t v) -> AlMap {
      return al_put(m, k, (v | int64_t{512}));
    }, AlMap{}, al_head(b)), al_tail(b));
  } else if (al_is_null(b)) {
    return al_cons(al_map_fold([=](AlMap m, int64_t k, int64_t v) -> AlMap {
      return al_put(m, k, (v | int64_t{512}));
    }, AlMap{}, al_head(a)), al_tail(a));
  } else {
    const auto ma = al_head(a);
    const auto mb = al_head(b);
    const auto m1 = al_map_fold([=](AlMap m, int64_t k, int64_t va) -> AlMap {
      return al_put(m, k, (va | al_if(al_has(mb, k), [&]() { return al_get(mb, k); }, [&]() { return int64_t{512}; })));
    }, AlMap{}, ma);
    const auto m2 = al_map_fold([=](AlMap m, int64_t k, int64_t vb) -> AlMap {
      if (al_has(m, k)) {
        return m;
      } else {
        return al_put(m, k, (vb | int64_t{512}));
      }
    }, m1, mb);
    return al_cons(m2, (al_tail(a) | al_tail(b)));
  }
}

/// Exact equality of two TC state representations `a` and `b`.
[[nodiscard]] bool xav_a64_sa_tc_eq_p(auto a, auto b) {
  if (al_eq(a, b)) {
    return true;
  } else if (al_is_null(a) || al_is_null(b)) {
    return false;
  } else if (!(al_tail(a) == al_tail(b))) {
    return false;
  } else {
    return xav_a64_sa_stk_eq_p(al_head(a), al_head(b));
  }
}

/// Flat-lattice join for `err-k` (slot 6 of 7-vec summary): `-281474976710658` = empty (no tainted-`x1` return yet),
/// any 48-bit constant (`xav-a64-k48-p`) = single proven `x0` discriminant, `-281474976710657` = multiple/unknown.
[[nodiscard]] int64_t xav_a64_sa_errk_join(int64_t a, int64_t b) {
  if (a == int64_t{-281474976710658LL}) {
    return b;
  } else if (b == int64_t{-281474976710658LL}) {
    return a;
  } else if (a == b) {
    return a;
  } else {
    return int64_t{-281474976710657LL};
  }
}

/// Update tracked exact 48-bit `x0` constant `x0k` (`-281474976710657` = unknown) across `movz`/`movk` on `x0`.
[[nodiscard]] int64_t xav_a64_sa_step_x0k(AlSym op, std::vector<AlVal> ins, int64_t x0k) {
  if (!(al_equal(xav_i1(ins), int64_t{0}))) {
    return x0k;
  } else if (al_eq(op, al_sym("movz")) && (xav_i3(ins) <= int64_t{2})) {
    return al_shl(xav_i2(ins), al_fx_mul(xav_i3(ins), int64_t{16}));
  } else if (al_eq(op, al_sym("movk")) && al_truthy(xav_a64_k48_p(x0k)) && (xav_i3(ins) <= int64_t{2})) {
    const auto hw = xav_i3(ins);
    const auto lo = (x0k & int64_t{281474976710655LL});
    const auto nlo = ((lo & (al_shl(int64_t{65535}, al_fx_mul(hw, int64_t{16})) ^ int64_t{281474976710655LL})) | al_shl(xav_i2(ins), al_fx_mul(hw, int64_t{16})));
    if (x0k < int64_t{0}) {
      return al_fx_sub(nlo, int64_t{281474976710656LL});
    } else {
      return nlo;
    }
  } else {
    return int64_t{-281474976710657LL};
  }
}

