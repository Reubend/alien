// [Alien pure view (cpp) | 230 fns, 0 structs | 4 effectful]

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
template <typename C> inline auto al_vec_from_list(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<D, std::string>) return xs;
  else { (void)xs; return std::vector<AlVal>{}; }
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
[[noreturn]] inline AlVal al_big_int(const char* s) { throw std::overflow_error(std::string("Alien integer literal ") + s + " exceeds the C++20 view's 64-bit range"); }
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
template <typename C> inline std::string al_string_join(const C& xs, const std::string& sep) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; bool first = true;
    for (const auto& s : xs) { if (!first) out += sep; first = false; out += al_str(s); }
    return out;
  } else { (void)xs; (void)sep; return {}; }
}
inline AlVal al_print(const AlVal&) { return nullptr; }
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
inline AlVal al_parse_lisp(const std::string&) { return {}; }
inline std::string al_read_file(const std::string&) { return {}; }

[[nodiscard]] AlVal xcb_jtb_of(auto st, int64_t r);
[[nodiscard]] AlVal xcb_set(auto st, int64_t r, auto av);
[[nodiscard]] AlVal xcb_vn(auto st, int64_t r);
[[nodiscard]] XctAmap xcb_keyset(XctAmap m);
[[nodiscard]] int64_t xcb_decide_vals(std::string cc, int64_t x, int64_t y);
[[nodiscard]] std::tuple<AlVal, AlVal> xcb_tc_self_av(XaiCfgMap c, auto st, std::string where);
[[nodiscard]] std::tuple<AlVal, AlVal> xcb_load_sc(XaiCfgMap c, auto st, auto b, auto ix, int64_t sc, auto disp, int64_t w, bool signed_p, int64_t idx);
[[nodiscard]] AlVal xcb_access_base(auto base, auto ixv);
[[nodiscard]] std::vector<AlVal> xcb_span_loop(int64_t a, int64_t end, std::vector<AlVal> acc);
[[nodiscard]] AlVal xcb_stack_load(auto st, auto sp, auto off, int64_t w, bool signed_p);
[[nodiscard]] bool xcb_raw_regions_p(XaiCfgMap c, auto base);
[[nodiscard]] bool xcb_scaled_idx_nn_p(auto st, int64_t ix, int64_t sc);
[[nodiscard]] std::tuple<AlVal, AlVal> xcb_store_vn_sc(XaiCfgMap c, auto st, auto b, auto ix, int64_t sc, auto disp, int64_t w, auto v, auto vn, int64_t idx);
[[nodiscard]] std::tuple<AlVal, AlVal> xcb_unk_store(XaiCfgMap c, auto st, auto v);
[[nodiscard]] XaiCfgMap xcb_sticky(XaiCfgMap c, std::string k, auto p);
[[nodiscard]] AlVal xcb_taint_slots(auto st, auto sp, auto d);
[[nodiscard]] AlVal xcb_stack_store_vn(auto st, auto sp, auto off, int64_t w, auto v, auto vn);
[[nodiscard]] AlVal xcb_imm_add(auto a, auto k);
[[nodiscard]] AlVal xcb_off_vn(auto st, auto src, auto k, int64_t idx);
[[nodiscard]] AlVal xcb_vn_map(auto st, auto sp, auto vn, auto f);
[[nodiscard]] std::tuple<AlVal, AlVal> xcb_hp_copy(XaiCfgMap c, auto st, int64_t d, int64_t hp, int64_t idx);
[[nodiscard]] AlVal xcb_movzx8(auto st, int64_t d);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xcb_step_rot(XaiCfgMap c, auto st, auto ins, int64_t idx);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xcb_step_rmw(XaiCfgMap c, auto st, auto ins, int64_t idx);
[[nodiscard]] AlVal xcb_xmm_load_w(int64_t op);
[[nodiscard]] AlVal xcb_xmm_store_w(int64_t op);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xcb_ld_x(XaiCfgMap c, auto st, auto ins, int64_t idx);
[[nodiscard]] AlVal xcb_ld_gpr(XaiCfgMap c, auto st, int64_t idx, auto dst, auto b, auto ix, auto disp, int64_t w, bool signed_p);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xcb_ld_gpr_sc(XaiCfgMap c, auto st, int64_t idx, auto dst, auto b, auto ix, int64_t sc, auto disp, int64_t w, bool signed_p);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xcb_ld_xmm_sc(XaiCfgMap c, auto st, int64_t idx, auto xdst, auto b, auto ix, int64_t sc, auto disp, int64_t w, bool signed_p, bool vex256_p);
[[nodiscard]] AlVal xcb_st(XaiCfgMap c, auto st, int64_t idx, auto b, auto ix, auto disp, int64_t w, auto v);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xcb_st_sc(XaiCfgMap c, auto st, int64_t idx, auto b, auto ix, int64_t sc, auto disp, int64_t w, auto v);
[[nodiscard]] AlVal xcb_st_gpr(XaiCfgMap c, auto st, int64_t idx, auto b, auto ix, auto disp, int64_t w, auto src);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xcb_st_gpr_sc(XaiCfgMap c, auto st, int64_t idx, auto b, auto ix, int64_t sc, auto disp, int64_t w, auto src);
[[nodiscard]] AlVal xcb_st_xmm(XaiCfgMap c, auto st, int64_t idx, auto b, auto ix, auto disp, int64_t w, auto xsrc);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xcb_st_xmm_sc(XaiCfgMap c, auto st, int64_t idx, auto b, auto ix, int64_t sc, auto disp, int64_t w, auto xsrc);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xcb_st_reg(XaiCfgMap c, auto st, int64_t idx, auto b, auto disp, auto src);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xcb_step_stack(XaiCfgMap c, auto st, auto ins, int64_t idx);
[[nodiscard]] XaiCfgMap xcb_tc_gs_store(XaiCfgMap c, int64_t off, int64_t w, auto v);
[[nodiscard]] bool xct_tc_self_overlap_p(int64_t off, int64_t w);
[[nodiscard]] XaiCfgMap xcb_tc_store_check(XaiCfgMap c, auto tco, int64_t w, auto v, std::string where);
[[nodiscard]] AlVal xcb_tc_store_path(auto st, auto tco, int64_t w, auto v);
[[nodiscard]] std::tuple<AlVal, AlVal> xcb_tc_path_load(XaiCfgMap c, auto st, int64_t off, std::string where);
[[nodiscard]] AlVal xct_tc_widen(auto v);
[[nodiscard]] bool xct_top_like_p(auto v);
[[nodiscard]] AlVal xcb_drop_tc(auto st);
[[nodiscard]] AlVal xcb_drop_tc_words(auto st);
[[nodiscard]] bool xcb_simd_float_p(int64_t op);
[[nodiscard]] bool xcb_fma_p(int64_t op);
[[nodiscard]] bool xcb_simd_three_p(int64_t op);
[[nodiscard]] XaiCfgMap xcb_rt_self_check(XaiCfgMap c, auto st, std::string name, int64_t idx);
[[nodiscard]] std::tuple<AlVal, AlVal> xcb_rt_unk_write(XaiCfgMap c, auto st, std::string name, std::vector<AlVal> args, std::string where);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xcb_rt_consume(XaiCfgMap c, auto st, std::string name, std::vector<AlVal> args, auto r, std::string site, std::string where);
[[nodiscard]] AlVal xcb_dangle(auto st, XaiStrList ids);
[[nodiscard]] XaiCfgMap xcb_dangle_fld(XaiCfgMap c, XaiStrList ids);
[[nodiscard]] XctAmap xcb_dangle_map(XctAmap m, XaiStrList ids);
[[nodiscard]] AlVal xcb_sbfree_add(auto st, XaiStrList ids);
[[nodiscard]] std::optional<int64_t> xcb_fx_add(auto a, auto b);
[[nodiscard]] std::optional<int64_t> xcb_fx_sub(auto a, auto b);
[[nodiscard]] AlVal xcb_after_call(XaiCfgMap c, auto st);
[[nodiscard]] AlVal xcb_edge_states(auto st, auto sp, std::string cc, auto fl);
[[nodiscard]] AlVal xcb_bnd(auto b);
[[nodiscard]] AlVal xcb_fall_facts(auto st, auto sp, bool holds_p, auto fl);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xcb_jcc_out(XaiCfgMap c0, XaiCfgMap c1, auto sts, auto ins, int64_t idx, int64_t dec, auto tgt, auto local);
[[nodiscard]] XctAmap xcb_loc_eq_loop(XctAmap loc, int64_t r, int64_t n, int64_t sp, int64_t hp, XctAmap seen, XctAmap out);
[[nodiscard]] XctAmap xcb_eq_inter_loop(XctAmap a, XctAmap b, int64_t r, int64_t n, XctAmap seen, XctAmap out);
[[nodiscard]] XaiCfgMap xcb_propagate(XaiCfgMap c, int64_t j, auto st);
[[nodiscard]] XctAmap xcb_entry_vns(int64_t start, int64_t r, int64_t n, XctAmap eq, XctAmap m);
[[nodiscard]] bool xcb_lbl_p(auto ins);
[[nodiscard]] std::tuple<AlVal, AlVal> xcb_call_fn(XaiCfgMap c, std::string lbl, auto st0, auto spmod0);
[[nodiscard]] bool xcb_unop_selftest_ok_p();
[[nodiscard]] bool xcb_coord_step_selftest_ok_p(XaiCfgMap c0, auto st_min, auto st_max7, int64_t fmin);
[[nodiscard]] AlVal xcb_entry_state(std::vector<AlVal> avs, auto ps);
[[nodiscard]] XctAmap xcb_entry_yh_loop(int64_t k, XctAmap m);
[[nodiscard]] int64_t xcb_nreg(std::string arch);
[[nodiscard]] bool xcb_gpr_params_p(auto ps);
[[nodiscard]] XaiCfgMap xcb_seed_extra_args(XaiCfgMap c, std::vector<AlVal> avs, int64_t i, int64_t nreg);
[[nodiscard]] XaiCfgMap xcb_arch_ctx(XaiCfgMap c, std::string arch);
[[nodiscard]] std::optional<int64_t> xcb_digits(std::string s, int64_t i, int64_t acc);
[[nodiscard]] XaiStrList xcb_raw_kinds(std::vector<AlVal> idxs);
[[nodiscard]] XaiStrList xcb_raw_kinds_loop(int64_t n, XaiStrList acc);
[[nodiscard]] std::tuple<AlVal, AlVal> xcb_check_form_pre(auto form, std::string spec, std::string tag, std::string level, std::vector<AlVal> declass, std::vector<AlVal> rt_tbls, bool air_verified_p, auto air_err, bool rt_mode);
[[nodiscard]] std::string xcb_opt_of(std::string tag);
[[nodiscard]] std::string xcb_secret_desc(std::vector<AlVal> idxs, XctAmap ovr);
[[nodiscard]] XaiStrList xcb_kind_note(std::vector<AlVal> idxs, XctAmap ovr);
[[nodiscard]] AlVal xcb_level_missing(std::string level, auto lmod, auto mir);
[[nodiscard]] XaiStrList xcb_viol_lines(std::vector<AlVal> vs);
[[nodiscard]] std::tuple<AlVal, AlVal> xcb_viol_class(std::string m);

/// Register accessor (an absent register is fail-closed top).
[[nodiscard]] AlVal xcb_reg(auto st, int64_t r) {
  const auto v = al_get(al_at_c<0>(st), r);
  if (al_is_null(v)) {
    return xct_top();
  } else {
    return v;
  }
}

/// Pseudo-register key for the upper 128 bits ymm[255:128] of x86-64 vector register x (0..15).
[[nodiscard]] std::string xcb_yh_key(int64_t x) {
  return al_cat("yh", al_str(x));
}

/// Upper 128-bit lane abstract value of x86-64 ymm register x (0..15), fail-closed top when absent.
[[nodiscard]] AlVal xcb_yh(auto st, int64_t x) {
  const auto v = al_get(al_at_c<0>(st), xcb_yh_key(x));
  if (al_is_null(v)) {
    return xct_top();
  } else {
    return v;
  }
}

/// Full 256-bit x86-64 ymm register x (0..15): join of low 128 bits regs[16+x] and upper 128 bits yh[x].
[[nodiscard]] AlVal xcb_ymm(auto st, int64_t x) {
  return xct_join(xcb_reg(st, al_fx_add(int64_t{16}, x)), xcb_yh(st, x));
}

/// Write the upper 128-bit lane of x86-64 ymm register x (0..15).
[[nodiscard]] AlVal xcb_set_yh(auto st, int64_t x, auto av) {
  return std::vector<AlVal>{
    al_put(al_at_c<0>(st), xcb_yh_key(x), av),
    al_at_c<1>(st),
    al_at_c<2>(st),
    al_at_c<3>(st),
  };
}

/// Write both the low 128-bit lane regs[16+x] and the upper 128-bit lane yh[x] of ymm register x (0..15).
[[nodiscard]] AlVal xcb_set_ymm(auto st, int64_t x, auto lo, auto hi) {
  return xcb_set_yh(xcb_set(st, al_fx_add(int64_t{16}, x), lo), x, hi);
}

/// Clear the upper 128-bit lanes of ymm0..ymm15 (x86-64 vzeroupper).
[[nodiscard]] AlVal xcb_vzeroupper(auto st, int64_t r) {
  if (r >= int64_t{16}) {
    return st;
  } else {
    return xcb_vzeroupper(xcb_set_yh(st, r, xct_const(int64_t{0})), al_fx_add(r, int64_t{1}));
  }
}

/// True when lbl is the table label of an audited jump-table entry belonging to the current function.
[[nodiscard]] bool xcb_fn_has_jtbl_p(XaiCfgMap c, auto lbl) {
  return (al_is_str(lbl) &&
    al_truthy(xav_list_any_p(
      [=](auto jt) -> bool {
        return (al_is_pair(jt) && al_equal(al_head(jt), lbl));
      },
      al_get(c, "jtbls")
    )));
}

/// Number of target slots in the function's jump table tlbl (0 when absent or empty).
[[nodiscard]] int64_t xcb_jtbl_span(XaiCfgMap c, std::string tlbl) {
  return xav_list_fold(
    [=](int64_t acc, auto jt) -> int64_t {
      if (al_is_pair(jt) && al_equal(al_head(jt), tlbl)) {
        return al_fx_add(acc, xav_list_len(al_tail(jt)));
      } else {
        return acc;
      }
    },
    int64_t{0},
    al_get(c, "jtbls")
  );
}

/// Jump-table label when [b + ix*8] loads an audited in-range (0 <=u ix < span) entry from a public jtb base, else nil.
[[nodiscard]] AlVal xcb_jtbl_load_lbl(XaiCfgMap c, auto st, int64_t b, int64_t ix) {
  const auto tl = xcb_jtb_of(st, b);
  const auto span = al_if(al_is_null(tl), [&]() { return int64_t{0}; }, [&]() { return xcb_jtbl_span(c, tl); });
  const auto bv = xcb_reg(st, b);
  const auto ixv = xcb_reg(st, ix);
  const auto uub = xct_uub_of(ixv);
  if ((!al_is_null(tl)) &&
    (span > int64_t{0}) &&
    (!al_truthy(xct_s(bv))) &&
    (!al_truthy(xct_s(ixv))) &&
    al_truthy(xct_scalar_p(ixv)) &&
    (!al_is_null(uub)) &&
    (uub <= span)) {
    return tl;
  } else {
    return nullptr;
  }
}

/// Record in block-local loc that register r's current VN holds the base address of jump table lbl.
[[nodiscard]] AlVal xcb_mark_jtb(auto st, int64_t r, std::string lbl) {
  const auto vn = xcb_vn(st, r);
  if (al_is_null(vn)) {
    return st;
  } else {
    return std::vector<AlVal>{
      al_at_c<0>(st),
      al_at_c<1>(st),
      al_at_c<2>(st),
      al_put(al_at_c<3>(st), al_cat("jtb:", vn), lbl),
    };
  }
}

/// Record in block-local loc that register r's current VN holds a target loaded from jump table lbl.
[[nodiscard]] AlVal xcb_mark_jtt(auto st, int64_t r, std::string lbl) {
  const auto vn = xcb_vn(st, r);
  if (al_is_null(vn)) {
    return st;
  } else {
    return std::vector<AlVal>{
      al_at_c<0>(st),
      al_at_c<1>(st),
      al_at_c<2>(st),
      al_put(al_at_c<3>(st), al_cat("jtt:", vn), lbl),
    };
  }
}

/// Jump-table label whose base address register r's current VN holds, or nil.
[[nodiscard]] AlVal xcb_jtb_of(auto st, int64_t r) {
  const auto vn = xcb_vn(st, r);
  if (al_is_null(vn)) {
    return nullptr;
  } else {
    return al_get(al_at_c<3>(st), al_cat("jtb:", vn));
  }
}

/// Jump-table label whose loaded target register r's current VN holds, or nil.
[[nodiscard]] AlVal xcb_jtt_of(auto st, int64_t r) {
  const auto vn = xcb_vn(st, r);
  if (al_is_null(vn)) {
    return nullptr;
  } else {
    return al_get(al_at_c<3>(st), al_cat("jtt:", vn));
  }
}

/// Write register r, dropping its block-local identity.
[[nodiscard]] AlVal xcb_set(auto st, int64_t r, auto av) {
  return std::vector<AlVal>{
    al_put(al_at_c<0>(st), r, av),
    al_at_c<1>(st),
    al_at_c<2>(st),
    al_del(al_at_c<3>(st), r),
  };
}

/// Write register r with a known dynamic value number vn (nil = unknown).
[[nodiscard]] AlVal xcb_set_vn(auto st, int64_t r, auto av, auto vn) {
  const auto st2 = xcb_set(st, r, av);
  if (al_is_null(vn)) {
    return st2;
  } else {
    return std::vector<AlVal>{
      al_at_c<0>(st2),
      al_at_c<1>(st2),
      al_at_c<2>(st2),
      al_put(al_at_c<3>(st2), r, vn),
    };
  }
}

/// Dynamic value number of register r in the current block, or nil.
[[nodiscard]] AlVal xcb_vn(auto st, int64_t r) {
  return al_get(al_at_c<3>(st), r);
}

/// Record that value number vn is (shl orig 3) in the current block.
[[nodiscard]] AlVal xcb_set_sh3(auto st, auto vn, auto orig) {
  if (al_is_null(vn) || al_is_null(orig)) {
    return st;
  } else {
    return std::vector<AlVal>{
      al_at_c<0>(st),
      al_at_c<1>(st),
      al_at_c<2>(st),
      al_put(al_at_c<3>(st), al_cat("h", al_str(vn)), orig),
    };
  }
}

/// Flags accessor: (vec s src).
[[nodiscard]] AlVal xcb_flags(auto st) {
  return al_at_c<1>(st);
}

/// Replace the flags (the optional third flags element records (vn-of-left . right-non-negative) for compares).
[[nodiscard]] AlVal xcb_set_flags(auto st, auto s, auto src) {
  return std::vector<AlVal>{
    al_at_c<0>(st),
    std::vector<AlVal>{s, src, nullptr},
    al_at_c<2>(st),
    al_at_c<3>(st),
  };
}

/// Replace the flags, recording compare operand facts x.
[[nodiscard]] AlVal xcb_set_flags_x(auto st, auto s, auto src, auto x) {
  return std::vector<AlVal>{
    al_at_c<0>(st),
    std::vector<AlVal>{s, src, x},
    al_at_c<2>(st),
    al_at_c<3>(st),
  };
}

/// Replace the flags, recording compare operand facts x and the right operand's known value k (see `xcb-small-k`).
[[nodiscard]] AlVal xcb_set_flags_xk(auto st, auto s, auto src, auto x, auto k) {
  return std::vector<AlVal>{
    al_at_c<0>(st),
    std::vector<AlVal>{s, src, x, k},
    al_at_c<2>(st),
    al_at_c<3>(st),
  };
}

/// Known right operand value recorded by the last compare, or nil.
[[nodiscard]] AlVal xcb_flags_k(auto fl) {
  if (al_len(fl) > int64_t{3}) {
    return al_at_c<3>(fl);
  } else {
    return nullptr;
  }
}

/// Upper bound of b when it is a public scalar known to lie in [0, 2^16), else nil.
[[nodiscard]] AlVal xcb_small_k(auto b) {
  if ((!al_truthy(xct_s(b))) && al_is_null(xct_rs(b)) && al_is_null(xct_so(b))) {
    if (al_truthy(xct_known_p(b))) {
      return xct_ko(b);
    } else if (al_truthy(xct_nn(b)) && al_is_int(xct_max_of(b)) && (xct_max_of(b) <= int64_t{65535})) {
      return xct_max_of(b);
    } else if (al_truthy(xct_hz(b))) {
      return int64_t{65535};
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Signed upper-bound refinement for an edge on which the last public compare x < K or x <= K holds (K below 2^16):
/// every non-negative public pure scalar register or active aligned stack slot holding x's VN lies in [0, 2^16), and
/// when x = orig << 3 for a non-negative fixnum pure scalar orig (0 <= orig < 2^60, so orig << 3 cannot wrap), every
/// public pure scalar register or active slot holding orig lies in [0, 2^16) too.
[[nodiscard]] AlVal xcb_ub_refine(auto st, auto sp, auto fl, bool holds) {
  const auto x = al_at_c<2>(fl);
  if ((!holds) || al_truthy(al_at_c<0>(fl)) || (!al_is_pair(x)) || al_is_null(xcb_flags_k(fl))) {
    return st;
  } else {
    const auto st1 = xcb_vn_map(
      st,
      sp,
      al_head(x),
      [=](auto v) -> AlVal {
        if (al_truthy(xct_nn(v)) && (!al_truthy(xct_s(v)))) {
          return al_put(al_put(xct_with_nn(v), int64_t{3}, true), int64_t{4}, true);
        } else {
          return v;
        }
      }
    );
    const auto orig = al_get(al_at_c<3>(st1), al_cat("h", al_str(al_head(x))));
    if (al_is_null(orig)) {
      return st1;
    } else {
      return xcb_vn_map(
        st1,
        sp,
        orig,
        [=](auto v) -> AlVal {
          if (al_truthy(xct_nn(v)) && al_truthy(xct_fx(v)) && (!al_truthy(xct_s(v)))) {
            return al_put(al_put(xct_with_nn(v), int64_t{3}, true), int64_t{4}, true);
          } else {
            return v;
          }
        }
      );
    }
  }
}

/// Current rsp offset relative to the entry rsp, or nil when untracked.
[[nodiscard]] AlVal xcb_sp(auto st) {
  return xct_so(xcb_reg(st, int64_t{4}));
}

/// Current stack pointer offset relative to function entry (rsp = 4 on x86-64, sp = 31 on AArch64), or nil.
[[nodiscard]] AlVal xcb_cur_sp(XaiCfgMap c, auto st) {
  return xct_so(xcb_reg(st, al_narrow<int64_t>(al_map_get_or(c, "spreg", int64_t{4}))));
}

/// True when aligned 8-byte slot off lies fully within the currently allocated private frame [sp, 0).
[[nodiscard]] bool xcb_active_slot_p(auto sp, auto off) {
  return (al_truthy(fixnump(sp)) &&
    al_truthy(fixnump(off)) &&
    (off >= sp) &&
    (off < int64_t{0}) &&
    ((off & int64_t{7}) == int64_t{0}));
}

/// Stack slot read (missing, caller-frame, untracked-sp, or below-sp slots are fail-closed top).
[[nodiscard]] AlVal xcb_slot(auto st, auto sp, int64_t off) {
  const auto v = al_get(al_at_c<2>(st), off);
  if (al_is_null(v) || (!(xcb_active_slot_p(sp, off)))) {
    return xct_top();
  } else {
    return v;
  }
}

/// Stack slot write, always invalidating any block-local value number attached to slot off; writes outside the
/// active private frame [sp, 0) drop the slot instead of recording stale memory.
[[nodiscard]] AlVal xcb_set_slot(auto st, auto sp, int64_t off, auto av) {
  const auto s = al_if(xcb_active_slot_p(sp, off), [&]() { return al_put(al_at_c<2>(st), off, av); }, [&]() { return al_del(al_at_c<2>(st), off); });
  return std::vector<AlVal>{
    al_at_c<0>(st),
    al_at_c<1>(st),
    s,
    al_del(al_at_c<3>(st), al_cat("sv", al_str(off))),
  };
}

/// Stack slot write recording a block-local value number only for an active aligned private slot holding a pure public scalar.
[[nodiscard]] AlVal xcb_set_slot_vn(auto st, auto sp, int64_t off, auto av, auto vn) {
  const auto st2 = xcb_set_slot(st, sp, off, av);
  if (xcb_active_slot_p(sp, off) &&
    (!al_is_null(vn)) &&
    (!al_truthy(xct_s(av))) &&
    al_is_null(xct_rs(av)) &&
    al_is_null(xct_so(av))) {
    return std::vector<AlVal>{
      al_at_c<0>(st2),
      al_at_c<1>(st2),
      al_at_c<2>(st2),
      al_put(al_at_c<3>(st2), al_cat("sv", al_str(off)), al_cons(off, vn)),
    };
  } else {
    return st2;
  }
}

/// Drop every stack slot and block-local slot VN outside the active private frame [sp, 0) (all of them when sp is nil).
[[nodiscard]] AlVal xcb_kill_below_sp(auto st, auto sp) {
  const auto slots = [&]() -> AlVal {
    if (al_is_null(sp)) {
      return AlMap{};
    } else {
      return xav_list_fold(
        [=](XctAmap acc, auto k) -> XctAmap {
          if (al_is_int(k) && xcb_active_slot_p(sp, k)) {
            return acc;
          } else {
            return al_del(acc, k);
          }
        },
        al_at_c<2>(st),
        al_map_keys(al_at_c<2>(st))
      );
    }
  }();
  const auto loc = xav_list_fold(
    [=](XctAmap acc, auto k) -> XctAmap {
      if (al_is_str(k) && al_truthy(xav_str_starts_with_p(k, "sv"))) {
        const auto e = al_get(acc, k);
        if (al_is_pair(e) && al_is_int(al_head(e)) && xcb_active_slot_p(sp, al_head(e))) {
          return acc;
        } else {
          return al_del(acc, k);
        }
      } else {
        return acc;
      }
    },
    al_at_c<3>(st),
    al_map_keys(al_at_c<3>(st))
  );
  return std::vector<AlVal>{al_at_c<0>(st), al_at_c<1>(st), slots, loc};
}

/// Reconcile stack-slot lifetimes after one instruction stepped st0 -> st1: an untracked or discontinuous stack
/// pointer drops all tracked slots and slot VNs, and any stack shrink drops released slots below the new sp.
[[nodiscard]] AlVal xcb_sp_norm(XaiCfgMap c, auto st0, auto st1) {
  if (al_is_null(st1)) {
    return nullptr;
  } else {
    const auto sp0 = xcb_cur_sp(c, st0);
    const auto sp1 = xcb_cur_sp(c, st1);
    if (al_is_null(sp0) || al_is_null(sp1)) {
      return xcb_kill_below_sp(st1, nullptr);
    } else if (sp1 > sp0) {
      return xcb_kill_below_sp(st1, sp1);
    } else {
      return st1;
    }
  }
}

/// Drop every block-local stack-slot value number (used across runtime calls, unattributed writes, and fail-closed stores).
[[nodiscard]] AlVal xcb_drop_sv(auto st) {
  return std::vector<AlVal>{
    al_at_c<0>(st),
    al_at_c<1>(st),
    al_at_c<2>(st),
    xav_list_fold(
      [=](XctAmap acc, auto k) -> XctAmap {
        if (al_is_str(k) && al_truthy(xav_str_starts_with_p(k, "sv"))) {
          return al_del(acc, k);
        } else {
          return acc;
        }
      },
      al_at_c<3>(st),
      al_map_keys(al_at_c<3>(st))
    ),
  };
}

/// Set rsp to offset off.
[[nodiscard]] AlVal xcb_set_sp(auto st, auto off) {
  return xcb_set(
    st,
    int64_t{4},
    xct_mk(nullptr, int64_t{0}, int64_t{0}, nullptr, nullptr, nullptr, off)
  );
}

/// Join two register/slot maps pointwise; keys missing on one side become top (uninitialized on that path).
[[nodiscard]] XctAmap xcb_join_map(XctAmap a, XctAmap b) {
  const auto ks = al_map_keys(xav_map_union(xcb_keyset(a), xcb_keyset(b)));
  return xav_list_fold(
    [=](XctAmap acc, auto k) -> XctAmap {
      const auto x = al_get(a, k);
      const auto y = al_get(b, k);
      return al_put(acc, k, al_if((al_is_null(x) || al_is_null(y)), [&]() { return xct_top(); }, [&]() { return xct_join(x, y); }));
    },
    AlMap{},
    ks
  );
}

/// The key set of a map as a set map.
[[nodiscard]] XctAmap xcb_keyset(XctAmap m) {
  return xav_build_set_loop(al_map_keys(m), AlMap{});
}

/// Join two machine states (nil = unreached), dropping tracked stack slots whenever the joined stack pointer is untracked.
[[nodiscard]] AlVal xcb_join(auto a, auto b, int64_t spk) {
  if (al_is_null(a)) {
    if (al_is_null(b)) {
      return nullptr;
    } else {
      return xcb_kill_below_sp(b, xct_so(xcb_reg(b, spk)));
    }
  } else if (al_is_null(b)) {
    return xcb_kill_below_sp(a, xct_so(xcb_reg(a, spk)));
  } else {
    const auto fa = al_at_c<1>(a);
    const auto fb = al_at_c<1>(b);
    const auto regs = xcb_join_map(al_at_c<0>(a), al_at_c<0>(b));
    const auto sp = [&]() -> AlVal {
      const auto v = al_get(regs, spk);
      if (al_is_null(v)) {
        return nullptr;
      } else {
        return xct_so(v);
      }
    }();
    return std::vector<AlVal>{
      regs,
      std::vector<AlVal>{
        al_or(al_at_c<0>(fa), [&]() -> AlVal { return al_at_c<0>(fb); }),
        al_if(al_equal(al_at_c<1>(fa), al_at_c<1>(fb)), [&]() { return al_at_c<1>(fa); }, [&]() { return nullptr; }),
        nullptr,
      },
      al_if(al_is_null(sp), [&]() { return AlMap{}; }, [&]() { return xcb_join_map(al_at_c<2>(a), al_at_c<2>(b)); }),
      AlMap{},
    };
  }
}

/// Canonical string of a register map (for change detection and call keys).
[[nodiscard]] std::string xcb_ser_map(XctAmap m) {
  return xav_list_fold(
    [=](std::string acc, auto k) -> std::string {
      return al_cat(acc, " ", al_str(k), "=", xct_ser(al_get(m, k)));
    },
    "",
    al_map_keys(m)
  );
}

/// Canonical string of a state.
[[nodiscard]] std::string xcb_ser(auto st) {
  if (al_is_null(st)) {
    return "_";
  } else {
    return al_cat(xcb_ser_map(al_at_c<0>(st)), "|", al_str(al_at_c<0>(al_at_c<1>(st))), al_str(al_at_c<1>(al_at_c<1>(st))), "|", xcb_ser_map(al_at_c<2>(st)));
  }
}

/// Location string for violation messages.
[[nodiscard]] std::string xcb_where(XaiCfgMap c, int64_t idx) {
  const auto iv = al_get(c, "iv");
  return al_cat("[B] ", al_get(c, "fnname"), " (", al_get(c, "fn"), "): inst ", al_str(idx), al_if((al_is_vec(iv) && (idx >= int64_t{0}) && (idx < al_len(iv))), [&]() { return al_cat(" ", al_str(al_at(iv, idx))); }, [&]() { return ""; }));
}

/// True when cc is one of the 14 canonical x86-64 condition-code mnemonics accepted by xa-cc-code.
[[nodiscard]] bool xcb_cc_ok_p(auto cc) {
  return (al_is_str(cc) &&
    (al_equal(cc, "o") ||
      al_equal(cc, "no") ||
      al_equal(cc, "b") ||
      al_equal(cc, "ae") ||
      al_equal(cc, "e") ||
      al_equal(cc, "ne") ||
      al_equal(cc, "be") ||
      al_equal(cc, "a") ||
      al_equal(cc, "s") ||
      al_equal(cc, "ns") ||
      al_equal(cc, "l") ||
      al_equal(cc, "ge") ||
      al_equal(cc, "le") ||
      al_equal(cc, "g")));
}

/// Canonical x86-64 condition-code name (only the 14 names encoded by xa-cc-code are accepted; aliases fail closed).
[[nodiscard]] std::string xcb_cc(std::string cc) {
  if (xcb_cc_ok_p(cc)) {
    return cc;
  } else {
    return "";
  }
}

/// Decide condition cc from a flags source: 1 always, 0 never, -1 data dependent. Sources: ("eq") ZF=1 CF=SF=OF=0,
/// ("zf" z) only ZF known, ("vals" x y) a compare of two known small non-negative integers.
[[nodiscard]] int64_t xcb_decide(std::string cc0, auto src) {
  const auto cc = xcb_cc(cc0);
  const auto k = al_if(al_is_pair(src), [&]() { return al_head(src); }, [&]() { return nullptr; });
  if (al_is_null(k)) {
    return int64_t{-1};
  } else if (al_equal(k, "eq")) {
    if (al_equal(cc, "e") ||
      al_equal(cc, "ae") ||
      al_equal(cc, "be") ||
      al_equal(cc, "ns") ||
      al_equal(cc, "no") ||
      al_equal(cc, "ge") ||
      al_equal(cc, "le")) {
      return int64_t{1};
    } else if (al_equal(cc, "ne") ||
      al_equal(cc, "b") ||
      al_equal(cc, "a") ||
      al_equal(cc, "s") ||
      al_equal(cc, "o") ||
      al_equal(cc, "l") ||
      al_equal(cc, "g")) {
      return int64_t{0};
    } else {
      return int64_t{-1};
    }
  } else if (al_equal(k, "zf")) {
    if (al_equal(cc, "e")) {
      return al_nth(int64_t{1}, src);
    } else if (al_equal(cc, "ne")) {
      return al_fx_sub(int64_t{1}, al_nth(int64_t{1}, src));
    } else {
      return int64_t{-1};
    }
  } else if (al_equal(k, "no-ovf")) {
    if (al_equal(cc, "o")) {
      return int64_t{0};
    } else if (al_equal(cc, "no")) {
      return int64_t{1};
    } else {
      return int64_t{-1};
    }
  } else if (al_equal(k, "vals")) {
    return xcb_decide_vals(cc, al_nth(int64_t{1}, src), al_nth(int64_t{2}, src));
  } else {
    return int64_t{-1};
  }
}

/// Decide cc for cmp x, y over small non-negative integers (signed and unsigned orders agree, no overflow).
[[nodiscard]] int64_t xcb_decide_vals(std::string cc, int64_t x, int64_t y) {
  const auto r = [&]() -> AlVal {
    if (al_equal(cc, "e")) {
      return (x == y);
    } else if (al_equal(cc, "ne")) {
      return (!(x == y));
    } else if (al_equal(cc, "b") || al_equal(cc, "l") || al_equal(cc, "s")) {
      return (x < y);
    } else if (al_equal(cc, "ae") || al_equal(cc, "ge") || al_equal(cc, "ns")) {
      return (x >= y);
    } else if (al_equal(cc, "be") || al_equal(cc, "le")) {
      return (x <= y);
    } else if (al_equal(cc, "a") || al_equal(cc, "g")) {
      return (x > y);
    } else if (al_equal(cc, "o")) {
      return nullptr;
    } else if (al_equal(cc, "no")) {
      return true;
    } else {
      return al_sym("unk");
    }
  }();
  if (al_eq(r, al_sym("unk"))) {
    return int64_t{-1};
  } else if (al_truthy(r)) {
    return int64_t{1};
  } else {
    return int64_t{0};
  }
}

/// Flags source for a compare of a and b (same-p = same dynamic value).
[[nodiscard]] AlVal xcb_cmp_src(auto a, auto b, bool same_p) {
  if (same_p) {
    return al_list("eq");
  } else if ((!al_is_null(xct_so(a))) && (!al_is_null(xct_so(b))) && (xct_so(a) == xct_so(b))) {
    return al_list("eq");
  } else if (al_truthy(xct_known_p(a)) && al_truthy(xct_known_p(b))) {
    return al_list("vals", xct_ko(a), xct_ko(b));
  } else if (!(((xct_kz(a) & xct_ko(b)) | (xct_ko(a) & xct_kz(b))) == int64_t{0})) {
    return al_list("zf", int64_t{0});
  } else {
    return nullptr;
  }
}

/// Flags source for a logic result r (and/or/xor/test: CF=OF=0).
[[nodiscard]] AlVal xcb_logic_src(auto r) {
  if (al_truthy(xct_known_p(r)) && (xct_ko(r) == int64_t{0})) {
    return al_list("eq");
  } else if (!(xct_ko(r) == int64_t{0})) {
    return al_list("zf", int64_t{0});
  } else {
    return nullptr;
  }
}

/// Flags source for an arithmetic result r (only ZF can be known).
[[nodiscard]] AlVal xcb_arith_src(auto r) {
  if (al_truthy(xct_known_p(r)) && (xct_ko(r) == int64_t{0})) {
    return al_list("zf", int64_t{1});
  } else if (!(xct_ko(r) == int64_t{0})) {
    return al_list("zf", int64_t{0});
  } else {
    return nullptr;
  }
}

/// Sink checks for a memory operand [base + idx*scale + disp]: secret base or index registers leak the address.
[[nodiscard]] XaiCfgMap xcb_addr_check(XaiCfgMap c, auto st, int64_t b, int64_t ix, int64_t idx) {
  const auto c1 = [&]() -> AlVal {
    if (al_truthy(xct_s(xcb_reg(st, b)))) {
      return xct_viol(
        c,
        al_cat(xcb_where(c, idx), ": secret base address register in memory operand")
      );
    } else {
      return c;
    }
  }();
  if ((ix >= int64_t{0}) && al_truthy(xct_s(xcb_reg(st, ix)))) {
    return xct_viol(
      c1,
      al_cat(xcb_where(c, idx), ": secret index register in memory operand (secret table lookup)")
    );
  } else {
    return c1;
  }
}

/// Abstract value loaded with width w bytes from taint s and range flag fx (signed-p: sign-extending load); raw-p
/// means the bytes come from raw data or header words, never from a stored pointer. Any other load may carry a
/// pointer's bytes back (a 16- or 32-byte load in a vector lane, or a sub-word load whose halves reassemble a pointer
/// to public data that xor with another pointer would re-attribute), so it is unattributed.
[[nodiscard]] AlVal xcb_loaded_av(auto s, auto fx, int64_t w, bool signed_p, bool raw_p) {
  const auto rs = al_if(raw_p, [&]() { return nullptr; }, [&]() { return xct_unk_rs(); });
  if (w == int64_t{8}) {
    return xct_mk(s, int64_t{0}, int64_t{0}, nullptr, fx, rs, nullptr);
  } else if (w > int64_t{8}) {
    return xct_mk(s, int64_t{0}, int64_t{0}, nullptr, nullptr, rs, nullptr);
  } else if (signed_p) {
    return xct_mk(s, int64_t{0}, int64_t{0}, nullptr, true, rs, nullptr);
  } else {
    return xct_zext(
      xct_mk(s, int64_t{0}, int64_t{0}, nullptr, nullptr, rs, nullptr),
      al_fx_mul(w, int64_t{8})
    );
  }
}

/// Narrow a stack or thread-context slot value to a w-byte load (signed-p: sign-extending). The low bytes of a
/// pointer keep its region set (xct-mem-rs), so a pointer reassembled from partial loads still reaches its regions.
[[nodiscard]] AlVal xcb_narrow(auto v, int64_t w, bool signed_p) {
  if (w >= int64_t{8}) {
    return v;
  } else if (signed_p) {
    return xct_mk(xct_s(v), int64_t{0}, int64_t{0}, nullptr, true, xct_mem_rs(v), nullptr);
  } else {
    return xct_zext(xct_with_rs(v, xct_mem_rs(v), nullptr), al_fx_mul(w, int64_t{8}));
  }
}

/// Width- and alignment-aware TCB load: (values c av). A load outside the 128 KiB block fails closed, and so does any
/// load that overlaps the self-pointer word [0, 8) but the exact word, which reads the TCB address (xcb-tc-self-av).
/// Otherwise an aligned access within one word narrows the path-tracked slot (or its "gs" fallback, xcb-tc-path-load)
/// and any other access joins every overlapped aligned slot (xct-tc-load-span) and narrows a sub-word result; both
/// join the "tcb" region taint.
[[nodiscard]] std::tuple<AlVal, AlVal> xcb_tc_load_w(XaiCfgMap c, auto st, int64_t off, int64_t w, bool signed_p, std::string where) {
  if (!(al_truthy(xct_tc_in_block_p(off, w)))) {
    return std::make_tuple(xct_viol(
      c,
      al_cat(where, ": thread-context load outside the 128 KiB block (fail closed)")
    ), xcb_narrow(xct_top(), w, signed_p));
  } else if ((off == int64_t{0}) && (w == int64_t{8})) {
    return xcb_tc_self_av(c, st, where);
  } else if (xct_tc_self_overlap_p(off, w)) {
    return std::make_tuple(xct_viol(
      c,
      al_cat(where, ": partial or unaligned load of the TCB self-pointer word [0, 8) (fail closed)")
    ), xcb_narrow(xct_top(), w, signed_p));
  } else if (((off & int64_t{7}) == int64_t{0}) && (w <= int64_t{8})) {
    const auto [c1, v0] = xcb_tc_path_load(c, st, off, where);
    return std::make_tuple(c1, xcb_narrow(xca_tc_region_join(c1, v0), w, signed_p));
  } else {
    const auto [c1, v0] = xct_tc_load_span(c, off, w, where);
    const auto v1 = xca_tc_region_join(c1, v0);
    return std::make_tuple(c1, al_if((w < int64_t{8}), [&]() { return xcb_narrow(v1, w, signed_p); }, [&]() { return v1; }));
  }
}

/// The TCB address read from the self-pointer word [0, 8) (`mov r, gs:[0]`, or any exact load of the word through a
/// TCB pointer on either ISA): (values c av), the TCB pointer while this path still holds "tcself" (the entry state
/// seeds it; a store that may overwrite the word drops it, also in a callee whose exit state comes back), else a
/// violation and top. A sticky secret unattributed store ("unkst") joins the "tcb" region taint, as for every TCB read.
[[nodiscard]] std::tuple<AlVal, AlVal> xcb_tc_self_av(XaiCfgMap c, auto st, std::string where) {
  const auto sv = al_get(al_at_c<0>(st), "tcself");
  if (al_is_null(sv) || xct_top_like_p(sv)) {
    return std::make_tuple(xct_viol(
      c,
      al_cat(where, ": TCB self-pointer word [0, 8) read after a store that may have overwritten it (fail closed)")
    ), xct_top());
  } else {
    return std::make_tuple(c, al_if(al_truthy(al_get(c, "unkst")), [&]() { return xca_tc_region_join(c, xca_tc_av()); }, [&]() { return xca_tc_av(); }));
  }
}

/// Validate memory operand registers and displacement for the target architecture (x86-64 requires GPRs 0..15,
/// SIB index != rsp, and signed i32 displacement; AArch64 requires base 0..31, index -1 or 0..30, and offset in
/// [-1024, 65520]); returns nil when valid or a fail-closed diagnostic suffix.
[[nodiscard]] std::optional<std::string> xcb_mem_op_err(XaiCfgMap c, auto b, auto ix, auto disp) {
  if (al_equal(al_get(c, "arch"), "a64")) {
    if (!(al_truthy(fixnump(b)) && (b >= int64_t{0}) && (b <= int64_t{31}))) {
      return "invalid AArch64 base register in memory operand (fail closed)";
    } else if (!(al_equal(ix, int64_t{-1}) ||
      (al_truthy(fixnump(ix)) && (ix >= int64_t{0}) && (ix <= int64_t{30})))) {
      return "invalid AArch64 index register in memory operand (fail closed)";
    } else if (!(al_truthy(fixnump(disp)) && (disp >= int64_t{-1024}) && (disp <= int64_t{65520}))) {
      return "memory displacement out of AArch64 range (fail closed)";
    } else {
      return std::nullopt;
    }
  } else if (!al_truthy(xav_reg_ok_p(b))) {
    return "invalid base register in memory operand (fail closed)";
  } else if (!(al_equal(ix, int64_t{-1}) || (al_truthy(xav_reg_ok_p(ix)) && (!(ix == int64_t{4}))))) {
    return "invalid or rsp SIB index register in memory operand (fail closed)";
  } else if (!al_truthy(xav_i32_ok_p(disp))) {
    return "memory displacement out of x86-64 i32 range (fail closed)";
  } else {
    return std::nullopt;
  }
}

/// Load w bytes from [b + ix + disp] with unscaled index (scale 1, ix = -1 for none): (values c av).
[[nodiscard]] AlVal xcb_load(XaiCfgMap c, auto st, auto b, auto ix, auto disp, int64_t w, bool signed_p, int64_t idx) {
  return xcb_load_sc(c, st, b, ix, int64_t{1}, disp, w, signed_p, idx);
}

/// Load w bytes from [b + ix*sc + disp] (ix = -1 for none): (values c av). A frame address in either register is a
/// stack access (an indexed one is top), and the regions an index register may point into join the base's
/// (xcb-access-base), so a pointer difference in ix cannot read another region's data as the base's. A load through a
/// TCB pointer at an unknown offset (indexed, or a computed base) may read any word, inside the block or not (a
/// secret stack slot, the self-pointer word, a partial word), so it is fail-closed top and never reads "tcb".
[[nodiscard]] std::tuple<AlVal, AlVal> xcb_load_sc(XaiCfgMap c, auto st, auto b, auto ix, int64_t sc, auto disp, int64_t w, bool signed_p, int64_t idx) {
  const auto merr = xcb_mem_op_err(c, b, ix, disp);
  if (!al_is_null(merr)) {
    return std::make_tuple(xct_viol(c, al_cat(xcb_where(c, idx), ": ", merr)), xcb_narrow(xct_top(), w, signed_p));
  } else {
    const auto c1 = xcb_addr_check(c, st, al_narrow<int64_t>(b), al_narrow<int64_t>(ix), idx);
    const auto base = xcb_reg(st, al_narrow<int64_t>(b));
    const auto ixv = al_if((ix >= int64_t{0}), [&]() { return xcb_reg(st, al_narrow<int64_t>(ix)); }, [&]() { return nullptr; });
    const auto so = xct_so(base);
    const auto tc_p = al_or(
      xca_tc_p(base),
      [&]() -> AlVal {
        return al_and((ix >= int64_t{0}), [&]() -> AlVal { return xca_tc_p(ixv); });
      }
    );
    const auto tco = al_if((al_truthy(tc_p) && (ix < int64_t{0})), [&]() { return xca_tc_off(base, disp); }, [&]() { return nullptr; });
    if ((!al_is_null(so)) && (ix < int64_t{0})) {
      const auto off = xcb_fx_add(so, disp);
      const auto end = al_if(al_is_null(off), [&]() { return nullptr; }, [&]() { return xcb_fx_add(off, w); });
      const auto serr = al_if((al_is_null(off) || al_is_null(end)), [&]() { return nullptr; }, [&]() { return xcb_alloca_spill_err(c1, off, w); });
      if (al_is_null(off) || al_is_null(end)) {
        return std::make_tuple(xct_viol(c1, al_cat(xcb_where(c, idx), ": stack load offset overflow (fail closed)")), xcb_narrow(xct_top(), w, signed_p));
      } else if (!al_is_null(serr)) {
        return std::make_tuple(xct_viol(c1, al_cat(xcb_where(c, idx), ": ", serr)), xcb_narrow(xct_top(), w, signed_p));
      } else {
        return std::make_tuple(c1, xcb_stack_load(st, xcb_cur_sp(c, st), off, w, signed_p));
      }
    } else if ((!al_is_null(so)) || ((ix >= int64_t{0}) && (!al_is_null(xct_so(ixv))))) {
      return std::make_tuple(c1, xct_top());
    } else if (!al_is_null(tco)) {
      return xcb_tc_load_w(c1, st, tco, w, signed_p, xcb_where(c, idx));
    } else if (al_truthy(tc_p)) {
      return std::make_tuple(c1, al_if((w < int64_t{8}), [&]() { return xcb_narrow(xct_top(), w, signed_p); }, [&]() { return xct_top(); }));
    } else {
      const auto ab = xcb_access_base(base, ixv);
      const auto ids0 = xct_base_ids(ab);
      const auto raw_orel = xct_objrel(
        ab,
        disp,
        (ix >= int64_t{0}),
        xcb_scaled_idx_nn_p(st, al_narrow<int64_t>(ix), sc)
      );
      const auto orel = xct_orel_w(raw_orel, w);
      const auto [oerr, alw] = xcb_alloca_access_check(c1, ids0, ab, ix, ixv, sc, disp, raw_orel, w);
      const auto c1b = al_if(al_is_null(oerr), [&]() { return c1; }, [&]() { return xct_viol(c1, al_cat(xcb_where(c, idx), ": ", oerr)); });
      const auto rids = al_if(al_truthy(alw), [&]() { return xcb_alloca_all_ids(c1, ids0); }, [&]() { return ids0; });
      const auto rorel = al_if(al_truthy(alw), [&]() { return nullptr; }, [&]() { return orel; });
      const auto [s0, fx] = xct_rg_read_word(
        c1b,
        rids,
        rorel,
        (((ix < int64_t{0}) && (!al_truthy(alw))) ? w : int64_t{0})
      );
      const auto s = al_or(
        s0,
        [&]() -> AlVal {
          return al_and(alw, [&]() -> AlVal { return xcb_any_stack_sec_p(st); });
        }
      );
      const auto v = xcb_loaded_av(s, fx, w, signed_p, xcb_raw_regions_p(c1b, ab));
      const auto fv = al_if(((ix < int64_t{0}) && (!al_truthy(alw))), [&]() { return xct_fld_load(c1b, ids0, orel, w); }, [&]() { return nullptr; });
      return std::make_tuple(c1b, [&]() -> AlVal {
        if (!al_is_null(fv)) {
          return fv;
        } else if ((ix < int64_t{0}) &&
          (!al_truthy(alw)) &&
          (!signed_p) &&
          al_truthy(xct_meta_load_p(c1b, ab, orel, w))) {
          return xct_meta_av(v, orel);
        } else {
          return v;
        }
      }());
    }
  }
}

/// Region-lookup base of an access [b + ix*scale + disp]: the base value itself, or, when the index register may hold a
/// pointer (a pointer difference in ix moves the address into its regions; a rewritten frame address adds "unk"), a
/// copy whose region set also holds the index's and whose object position is unknown.
[[nodiscard]] AlVal xcb_access_base(auto base, auto ixv) {
  if (al_is_null(ixv) || al_is_null(xct_mem_rs(ixv))) {
    return base;
  } else {
    return xct_with_po(
      xct_with_rs(
        base,
        xct_rs_union(
          al_if(al_is_null(xct_rs(base)), [&]() { return xct_unk_rs(); }, [&]() { return xct_rs(base); }),
          xct_mem_rs(ixv)
        ),
        nullptr
      ),
      nullptr
    );
  }
}

/// The 8-byte aligned stack slot offsets overlapping [off, off + w), in increasing order, or nil on invalid/overflow.
[[nodiscard]] std::vector<AlVal> xcb_span(auto off, auto w) {
  const auto end = xcb_fx_add(off, w);
  if (al_is_null(end) || (!al_truthy(fixnump(w))) || (w <= int64_t{0})) {
    return {};
  } else {
    return xcb_span_loop(al_fx_sub(off, (off & int64_t{7})), (*end), {});
  }
}

/// Aligned slot offsets from a below end (accumulated in reverse, returned in order), stopping before 61-bit wrap.
[[nodiscard]] std::vector<AlVal> xcb_span_loop(int64_t a, int64_t end, std::vector<AlVal> acc) {
  if (a >= end) {
    return al_reverse(acc);
  } else {
    const auto na = xcb_fx_add(a, int64_t{8});
    if (al_is_null(na)) {
      return al_reverse(al_cons(a, acc));
    } else {
      return xcb_span_loop((*na), end, al_cons(a, acc));
    }
  }
}

/// Value of a w-byte stack load at frame offset off: an aligned load within one active slot narrows that slot; any
/// other access joins the taint of every overlapped slot (inactive or caller-frame slots read as top). An unaligned
/// 8-byte load is unattributed; any other keeps the overlapped slots' region sets (xct-span-rs), so a 16- or 32-byte
/// reload of a spilled pointer to secret data still reaches it once a lane moves back to a general register.
[[nodiscard]] AlVal xcb_stack_load(auto st, auto sp, auto off, int64_t w, bool signed_p) {
  const auto span = xcb_span(off, w);
  if (al_list_empty(span)) {
    return xcb_narrow(xct_top(), w, signed_p);
  } else if (((off & int64_t{7}) == int64_t{0}) && (w <= int64_t{8})) {
    return xcb_narrow(xcb_slot(st, sp, al_narrow<int64_t>(off)), w, signed_p);
  } else {
    const auto s = xav_list_any_p(
      [=](int64_t a) -> bool {
        return (!(al_is_null(xct_s(xcb_slot(st, sp, a)))));
      },
      span
    );
    const auto rs = xav_list_fold(
      [=](auto acc, int64_t a) -> AlVal {
        return xct_rs_union(acc, xct_mem_rs(xcb_slot(st, sp, a)));
      },
      nullptr,
      span
    );
    if (w == int64_t{8}) {
      return xct_mk(s, int64_t{0}, int64_t{0}, nullptr, nullptr, xct_unk_rs(), nullptr);
    } else {
      return xcb_narrow(
        xct_mk(s, int64_t{0}, int64_t{0}, nullptr, nullptr, xct_span_rs(rs, off), nullptr),
        w,
        signed_p
      );
    }
  }
}

/// True when every region base may point into holds raw bytes/integers (strings, i64 vectors, string buffers).
[[nodiscard]] bool xcb_raw_regions_p(XaiCfgMap c, auto base) {
  return ((!al_is_null(xct_rs(base))) &&
    al_truthy(xav_list_all_p(
      [=](std::string id) -> bool {
        return al_truthy(xct_meta_kind_p(al_at_c<3>(xct_rg_get(c, id))));
      },
      al_map_keys(xct_rs(base))
    )));
}

/// True when index register ix holds a value proven non-negative (by value or a dominating unsigned bounds check).
[[nodiscard]] bool xcb_idx_nn_p(auto st, int64_t ix) {
  return ((ix >= int64_t{0}) &&
    (al_truthy(xct_nn(xcb_reg(st, ix))) ||
      al_truthy([&]() -> AlVal {
        const auto vn = xcb_vn(st, ix);
        return ((!al_is_null(vn)) && al_has(al_at_c<3>(st), al_cat("nn", vn)));
      }())));
}

/// True when index register ix multiplied by byte scale sc provably stays non-negative without 64-bit signed wrap.
[[nodiscard]] bool xcb_scaled_idx_nn_p(auto st, int64_t ix, int64_t sc) {
  return ((ix >= int64_t{0}) &&
    al_truthy(xct_scaled_idx_nn_p(xcb_reg(st, ix), xcb_idx_nn_p(st, ix), sc)));
}

/// Store value v with width w bytes to [b + ix + disp] with unscaled index (scale 1): (values c st).
[[nodiscard]] AlVal xcb_store(XaiCfgMap c, auto st, auto b, auto ix, auto disp, int64_t w, auto v, int64_t idx) {
  return xcb_store_vn_sc(c, st, b, ix, int64_t{1}, disp, w, v, nullptr, idx);
}

/// Store value v with width w bytes to [b + ix*sc + disp] without a block-local VN: (values c st).
[[nodiscard]] AlVal xcb_store_sc(XaiCfgMap c, auto st, auto b, auto ix, int64_t sc, auto disp, int64_t w, auto v, int64_t idx) {
  return xcb_store_vn_sc(c, st, b, ix, sc, disp, w, v, nullptr, idx);
}

/// Store value v with width w bytes to [b + ix + disp] with unscaled index (scale 1) and optional VN: (values c st).
[[nodiscard]] AlVal xcb_store_vn(XaiCfgMap c, auto st, auto b, auto ix, auto disp, int64_t w, auto v, auto vn, int64_t idx) {
  return xcb_store_vn_sc(c, st, b, ix, int64_t{1}, disp, w, v, vn, idx);
}

/// Store value v with width w bytes to [b + ix*sc + disp], optionally recording block-local value number vn on an
/// aligned 8-byte private stack store of a pure public scalar: (values c st). Stack slots are tracked exactly; heap
/// stores join into every possibly aliased region, and unknown-offset TCB or unattributed stores widen every slot.
[[nodiscard]] std::tuple<AlVal, AlVal> xcb_store_vn_sc(XaiCfgMap c, auto st, auto b, auto ix, int64_t sc, auto disp, int64_t w, auto v, auto vn, int64_t idx) {
  const auto merr = xcb_mem_op_err(c, b, ix, disp);
  if (!al_is_null(merr)) {
    return std::make_tuple(xct_viol(c, al_cat(xcb_where(c, idx), ": ", merr)), xcb_drop_sv(st));
  } else {
    const auto c1 = xcb_addr_check(c, st, al_narrow<int64_t>(b), al_narrow<int64_t>(ix), idx);
    const auto base = xcb_reg(st, al_narrow<int64_t>(b));
    const auto ixv = al_if((ix >= int64_t{0}), [&]() { return xcb_reg(st, al_narrow<int64_t>(ix)); }, [&]() { return nullptr; });
    const auto so = xct_so(base);
    if ((!al_is_null(so)) && (ix < int64_t{0})) {
      const auto off = xcb_fx_add(so, disp);
      const auto end = al_if(al_is_null(off), [&]() { return nullptr; }, [&]() { return xcb_fx_add(off, w); });
      const auto serr = al_if((al_is_null(off) || al_is_null(end)), [&]() { return nullptr; }, [&]() { return xcb_alloca_spill_err(c1, off, w); });
      if (al_is_null(off) || al_is_null(end)) {
        return std::make_tuple(xct_viol(c1, al_cat(xcb_where(c, idx), ": stack store offset overflow (fail closed)")), xcb_drop_sv(st));
      } else if (end > int64_t{0}) {
        return std::make_tuple(xct_viol(
          c1,
          al_cat(xcb_where(c, idx), ": store into the caller frame (unmodeled, fail closed)")
        ), xcb_drop_sv(st));
      } else if (!al_is_null(serr)) {
        return std::make_tuple(xct_viol(c1, al_cat(xcb_where(c, idx), ": ", serr)), xcb_drop_sv(st));
      } else {
        return std::make_tuple(c1, xcb_stack_store_vn(st, xcb_cur_sp(c, st), off, w, v, vn));
      }
    } else if ((!al_is_null(so)) || ((ix >= int64_t{0}) && (!al_is_null(xct_so(ixv))))) {
      return std::make_tuple(xct_viol(
        c1,
        al_cat(xcb_where(c, idx), ": indexed stack store (unmodeled, fail closed)")
      ), xcb_drop_sv(st));
    } else {
      const auto tc_p = al_or(
        xca_tc_p(base),
        [&]() -> AlVal {
          return al_and((ix >= int64_t{0}), [&]() -> AlVal { return xca_tc_p(ixv); });
        }
      );
      const auto tco = al_if((al_truthy(tc_p) && (ix < int64_t{0})), [&]() { return xca_tc_off(base, disp); }, [&]() { return nullptr; });
      const auto c1b = al_if(al_truthy(tc_p), [&]() { return xcb_tc_store_check(c1, tco, w, v, xcb_where(c, idx)); }, [&]() { return c1; });
      const auto ab = xcb_access_base(base, ixv);
      const auto ids0 = xct_base_ids(ab);
      const auto raw_orel = xct_objrel(
        ab,
        disp,
        (ix >= int64_t{0}),
        xcb_scaled_idx_nn_p(st, al_narrow<int64_t>(ix), sc)
      );
      const auto orel = xct_orel_w(raw_orel, w);
      const auto [oerr, alw] = xcb_alloca_access_check(c1b, ids0, ab, ix, ixv, sc, disp, raw_orel, w);
      const auto c1c = al_if(al_is_null(oerr), [&]() { return c1b; }, [&]() { return xct_viol(c1b, al_cat(xcb_where(c, idx), ": ", oerr)); });
      const auto unk0 = al_or(
        alw,
        [&]() -> AlVal {
          return xav_list_any_p(
            [=](std::string id) -> bool {
              return al_equal(id, "unk");
            },
            ids0
          );
        }
      );
      const auto tcu = al_and(tc_p, [&]() -> AlVal { return (al_is_null(tco) && (!al_truthy(unk0))); });
      const auto ids1 = al_if(al_truthy(alw), [&]() { return xcb_alloca_all_ids(c1c, ids0); }, [&]() { return ids0; });
      const auto ids = al_if((al_truthy(tcu) || al_truthy(alw)), [&]() { return al_cons("unk", ids1); }, [&]() { return ids1; });
      const auto sorel = al_if(al_truthy(alw), [&]() { return nullptr; }, [&]() { return orel; });
      const auto c2 = xct_heap_store(
        c1c,
        ids,
        sorel,
        (((ix < int64_t{0}) && (!al_truthy(alw))) ? w : int64_t{0}),
        v,
        xct_store_taint(c1c, v),
        al_and((w == int64_t{8}), [&]() -> AlVal { return xct_fx(v); })
      );
      const auto c3 = al_if((!al_is_null(tco)), [&]() { return xcb_tc_gs_store(c2, tco, w, v); }, [&]() { return c2; });
      const auto st1 = al_if(al_truthy(tc_p), [&]() { return xcb_tc_store_path(st, tco, w, v); }, [&]() { return st; });
      if (al_truthy(unk0) || al_truthy(tcu)) {
        return xcb_unk_store(c3, st1, v);
      } else {
        return std::make_tuple(c3, st1);
      }
    }
  }
}

/// A store through an unattributed pointer (which may be a stack pointer whose exact offset was lost) may alias
/// any stack slot or thread-context word: join its taint into every tracked slot of this frame, forget the
/// path-tracked thread-context words (xcb-drop-tc, "tcself" included), drop all block-local slot VNs, and record
/// sticky flags that every caller mirrors after each module call (xcb-after-call): "unkwr", "unkptr", and "unkst".
[[nodiscard]] std::tuple<AlVal, AlVal> xcb_unk_store(XaiCfgMap c, auto st, auto v) {
  const auto s = xct_store_taint(c, v);
  const auto ptr = ((!al_is_null(xct_rs(v))) || (!al_is_null(xct_so(v))));
  const auto d = xct_mk(
    s,
    int64_t{0},
    int64_t{0},
    nullptr,
    nullptr,
    al_if(al_truthy(ptr), [&]() { return xct_unk_rs(); }, [&]() { return nullptr; }),
    nullptr
  );
  const auto st2 = xcb_drop_sv(xcb_drop_tc(xcb_taint_slots(st, xcb_cur_sp(c, st), d)));
  return std::make_tuple(xcb_sticky(xcb_sticky(xcb_sticky(c, "unkwr", true), "unkptr", ptr), "unkst", s), st2);
}

/// Set sticky context flag k when p holds, bumping "sver" the first time so the rounds rerun with it set.
[[nodiscard]] XaiCfgMap xcb_sticky(XaiCfgMap c, std::string k, auto p) {
  if (al_truthy(p) && (!(al_truthy(al_get(c, k))))) {
    return al_put(al_put(c, k, true), "sver", al_fx_add(al_map_get_or(c, "sver", int64_t{0}), int64_t{1}));
  } else {
    return c;
  }
}

/// Join d into every tracked active stack slot of st.
[[nodiscard]] AlVal xcb_taint_slots(auto st, auto sp, auto d) {
  return xav_list_fold(
    [=](auto acc, int64_t a) -> AlVal {
      return xcb_set_slot(acc, sp, a, xct_join(xcb_slot(acc, sp, a), d));
    },
    st,
    al_map_keys(al_at_c<2>(st))
  );
}

/// Store w bytes of v at frame offset off into every overlapped active slot without a block-local value number.
[[nodiscard]] AlVal xcb_stack_store(auto st, auto sp, auto off, int64_t w, auto v) {
  return xcb_stack_store_vn(st, sp, off, w, v, nullptr);
}

/// Store w bytes of v at frame offset off into every overlapped active slot: an aligned 8-byte store replaces its slot
/// and records vn when pure/public, a wider full-slot store replaces with taint/regions, and a partial overwrite joins.
[[nodiscard]] AlVal xcb_stack_store_vn(auto st, auto sp, auto off, int64_t w, auto v, auto vn) {
  const auto end = xcb_fx_add(off, w);
  const auto span = al_if(al_is_null(end), [&]() { return nullptr; }, [&]() { return xcb_span(off, w); });
  if (al_is_null(end) || al_list_empty(span)) {
    return xcb_drop_sv(xcb_kill_below_sp(st, nullptr));
  } else if ((w == int64_t{8}) && ((off & int64_t{7}) == int64_t{0})) {
    return xcb_set_slot_vn(st, sp, al_narrow<int64_t>(off), v, vn);
  } else {
    const auto d = xct_mk(
      xct_s(v),
      int64_t{0},
      int64_t{0},
      nullptr,
      nullptr,
      xct_span_rs(xct_mem_rs(v), off),
      nullptr
    );
    return xav_list_fold(
      [=](auto acc, int64_t a) -> AlVal {
        const auto a8 = xcb_fx_add(a, int64_t{8});
        if ((!al_is_null(a8)) && (a >= off) && (a8 <= end)) {
          return xcb_set_slot(acc, sp, a, d);
        } else {
          return xcb_set_slot(acc, sp, a, xct_join(xcb_slot(acc, sp, a), d));
        }
      },
      st,
      span
    );
  }
}

/// Displacement operand of an indexed MIR form (optional trailing element).
[[nodiscard]] AlVal xcb_idx_disp(std::vector<AlVal> ins) {
  if (xav_list_len(ins) > int64_t{4}) {
    return al_nth(int64_t{4}, ins);
  } else {
    return int64_t{0};
  }
}

/// Fresh dynamic value number for the value defined at instruction idx.
[[nodiscard]] std::string xcb_fresh(int64_t idx) {
  return al_cat("v", al_str(idx));
}

/// Exact stack offset of a stack pointer a plus immediate k (any sign or magnitude), which the 16-bit known-bits
/// domain alone cannot track; drops to unattributed on non-fixnum or 61-bit overflow, leaving non-stack values unchanged.
[[nodiscard]] AlVal xcb_so_imm(auto r, auto a, auto k) {
  const auto so = xct_so(a);
  if (al_is_null(so)) {
    return r;
  } else {
    const auto nso = xcb_fx_add(so, k);
    if (al_is_null(nso)) {
      return xct_with_rs(r, xct_rs_add_unk(xct_rs(a)), nullptr);
    } else {
      return xct_with_rs(r, xct_rs(a), nso);
    }
  }
}

/// Register-register / register-immediate ALU op result and flags source: (values av src).
[[nodiscard]] std::tuple<AlVal, AlVal> xcb_alu(int64_t op, auto a, auto b) {
  if (op == int64_t{266}) {
    return std::make_tuple(xct_and(xct_addsub(a, b, nullptr), xct_const(int64_t{4294967295LL})), nullptr);
  } else if ((op == int64_t{23}) || (op == int64_t{11})) {
    const auto r = xct_addsub(a, b, nullptr);
    return std::make_tuple(r, xcb_arith_src(r));
  } else if ((op == int64_t{24}) || (op == int64_t{12})) {
    const auto r = xct_addsub(a, b, true);
    return std::make_tuple(r, xcb_arith_src(r));
  } else if ((op == int64_t{26}) || (op == int64_t{31})) {
    const auto r = xct_and(a, b);
    return std::make_tuple(r, xcb_logic_src(r));
  } else if ((op == int64_t{25}) || (op == int64_t{32})) {
    const auto r = xct_or(a, b);
    return std::make_tuple(r, xcb_logic_src(r));
  } else if ((op == int64_t{27}) || (op == int64_t{33})) {
    const auto r = xct_xor(a, b);
    return std::make_tuple(r, xcb_logic_src(r));
  } else {
    return std::make_tuple(xct_mul(a, b), nullptr);
  }
}

/// ALU rr/ri forms (add/sub/and/or/xor/imul): dst op= src; zeroing idioms are public constants.
/// Enforces exact arity and x86-64 register/imm32 encodability and fails closed if add/sub rsp, reg overflows 61-bit stack coordinates.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xcb_step_alu(XaiCfgMap c, auto st, auto ins, int64_t idx) {
  const auto op = al_nth(int64_t{0}, ins);
  const auto al = xav_list_len(ins);
  const auto d = al_nth(int64_t{1}, ins);
  const auto ri = ((op == int64_t{11}) ||
    (op == int64_t{12}) ||
    (op == int64_t{31}) ||
    (op == int64_t{32}) ||
    (op == int64_t{33}) ||
    (op == int64_t{266}));
  const auto s2 = al_nth(int64_t{2}, ins);
  if (!(al == int64_t{3})) {
    return std::make_tuple(xct_viol(c, al_cat(xcb_where(c, idx), ": malformed ALU operand arity (fail closed)")), st, int64_t{3}, nullptr);
  } else if (!al_truthy(xav_reg_ok_p(d))) {
    return std::make_tuple(xct_viol(
      c,
      al_cat(xcb_where(c, idx), ": invalid destination register in ALU (fail closed)")
    ), st, int64_t{3}, nullptr);
  } else if (al_truthy(ri) && (!al_truthy(xav_i32_ok_p(s2)))) {
    return std::make_tuple(xct_viol(
      c,
      al_cat(xcb_where(c, idx), ": ALU immediate out of x86-64 i32 range (fail closed)")
    ), st, int64_t{3}, nullptr);
  } else if ((!al_truthy(ri)) && (!al_truthy(xav_reg_ok_p(s2)))) {
    return std::make_tuple(xct_viol(c, al_cat(xcb_where(c, idx), ": invalid source register in ALU (fail closed)")), st, int64_t{3}, nullptr);
  } else {
    const auto same = ((!al_truthy(ri)) && (d == s2));
    const auto a = xcb_reg(st, d);
    const auto b = al_if(al_truthy(ri), [&]() { return xct_const(s2); }, [&]() { return xcb_reg(st, s2); });
    if (al_truthy(same) && ((op == int64_t{27}) || (op == int64_t{24}))) {
      return std::make_tuple(c, xcb_set_flags(
        xcb_set_vn(st, d, xct_const(int64_t{0}), xcb_fresh(idx)),
        nullptr,
        al_list("eq")
      ), int64_t{0}, nullptr);
    } else {
      const auto [r0, src] = xcb_alu(op, a, b);
      const auto k = [&]() -> AlVal {
        if (op == int64_t{11}) {
          return s2;
        } else if (op == int64_t{12}) {
          return xcb_fx_sub(int64_t{0}, s2);
        } else {
          return nullptr;
        }
      }();
      const auto r = al_if(al_is_null(k), [&]() { return r0; }, [&]() { return xcb_so_imm(xcb_imm_add(a, k), a, k); });
      const auto rsp_ovf = al_and(
        (d == int64_t{4}),
        [&]() -> AlVal {
          return al_and(
            al_is_null(xct_so(r)),
            [&]() -> AlVal {
              return al_or(
                al_and(
                  ((op == int64_t{23}) || (op == int64_t{24})),
                  [&]() -> AlVal {
                    return al_and((!al_is_null(xct_so(a))), [&]() -> AlVal { return xct_known_p(b); });
                  }
                ),
                [&]() -> AlVal {
                  return al_and(
                    (op == int64_t{23}),
                    [&]() -> AlVal {
                      return al_and((!al_is_null(xct_so(b))), [&]() -> AlVal { return xct_known_p(a); });
                    }
                  );
                }
              );
            }
          );
        }
      );
      const auto fs = [&]() -> AlVal {
        if (op == int64_t{37}) {
          return al_or(
            al_at_c<0>(xcb_flags(st)),
            [&]() -> AlVal {
              return al_or(xct_s(a), [&]() -> AlVal { return xct_s(b); });
            }
          );
        } else {
          return al_or(xct_s(a), [&]() -> AlVal { return xct_s(b); });
        }
      }();
      const auto st2 = xcb_set_flags(
        xcb_off_vn(xcb_set_vn(st, d, r, xcb_fresh(idx)), xcb_vn(st, d), k, idx),
        fs,
        src
      );
      if (al_truthy(rsp_ovf)) {
        return std::make_tuple(xct_viol(c, al_cat(xcb_where(c, idx), ": rsp arithmetic offset overflow (fail closed)")), st, int64_t{3}, nullptr);
      } else {
        return std::make_tuple(c, st2, int64_t{0}, nullptr);
      }
    }
  }
}

/// a + k for a constant k (subtracting -k when k is negative, so `xct-lb-sub` applies); guards non-fixnum and FX_MIN.
[[nodiscard]] AlVal xcb_imm_add(auto a, auto k) {
  if (!al_truthy(fixnump(k))) {
    return xct_addsub(a, xct_const(k), nullptr);
  } else if (k < int64_t{0}) {
    const auto nk = xcb_fx_sub(int64_t{0}, k);
    if (al_is_null(nk)) {
      return xct_addsub(a, xct_const(k), nullptr);
    } else {
      return xct_addsub(a, xct_const(nk), true);
    }
  } else {
    return xct_addsub(a, xct_const(k), nullptr);
  }
}

/// Record that the value number defined at instruction idx is src + k (block-local, for `xcb-sgn-refine`).
[[nodiscard]] AlVal xcb_off_vn(auto st, auto src, auto k, int64_t idx) {
  if (al_is_null(src) || al_is_null(k)) {
    return st;
  } else {
    return std::vector<AlVal>{
      al_at_c<0>(st),
      al_at_c<1>(st),
      al_at_c<2>(st),
      al_put(al_at_c<3>(st), al_cat("o", xcb_fresh(idx)), al_cons(src, k)),
    };
  }
}

/// Refinement of an edge on which the value with number vn is non-negative (sign bit clear): every scalar register
/// or active pure-public slot holding it becomes non-negative, and when vn = x - k (k > 0) every non-negative fixnum
/// holding x gets lower bound k (x < 2^60, so x - k cannot wrap and x - k >= 0 means x >= k).
[[nodiscard]] AlVal xcb_sgn_refine(auto st, auto sp, auto vn) {
  const auto o = al_get(al_at_c<3>(st), al_cat("o", al_str(vn)));
  const auto st1 = xcb_vn_map(
    st,
    sp,
    vn,
    [=](auto v) -> AlVal {
      return xct_with_nn(v);
    }
  );
  if (al_is_pair(o) && (al_tail(o) < int64_t{0})) {
    return xcb_vn_map(
      st1,
      sp,
      al_head(o),
      [=](auto v) -> AlVal {
        if (al_truthy(xct_nn(v)) &&
          al_truthy(xct_fx(v)) &&
          (al_is_null(xct_lb(v)) || (xct_lb(v) < al_fx_sub(int64_t{0}, al_tail(o))))) {
          return al_put(v, int64_t{11}, al_fx_sub(int64_t{0}, al_tail(o)));
        } else {
          return v;
        }
      }
    );
  } else {
    return st1;
  }
}

/// Apply f to every scalar register and active block-local aligned pure-public-scalar stack slot holding value number vn.
[[nodiscard]] AlVal xcb_vn_map(auto st, auto sp, auto vn, auto f) {
  if (al_is_null(vn)) {
    return st;
  } else {
    return xav_list_fold(
      [=](auto acc, auto k) -> AlVal {
        if (al_is_int(k) && al_equal(al_get(al_at_c<3>(acc), k), vn)) {
          const auto v = xcb_reg(acc, al_narrow<int64_t>(k));
          if ((!al_is_null(xct_rs(v))) || (!al_is_null(xct_so(v)))) {
            return acc;
          } else {
            return xcb_set_vn(acc, al_narrow<int64_t>(k), f(v), vn);
          }
        } else if (al_is_str(k) && al_truthy(xav_str_starts_with_p(k, "sv"))) {
          const auto e = al_get(al_at_c<3>(acc), k);
          if (al_is_pair(e) &&
            al_equal(al_tail(e), vn) &&
            al_is_int(al_head(e)) &&
            xcb_active_slot_p(sp, al_head(e))) {
            const auto v = xcb_slot(acc, sp, al_head(e));
            if (al_truthy(xct_s(v)) || (!al_is_null(xct_rs(v))) || (!al_is_null(xct_so(v)))) {
              return acc;
            } else {
              return xcb_set_slot_vn(acc, sp, al_head(e), f(v), vn);
            }
          } else {
            return acc;
          }
        } else {
          return acc;
        }
      },
      st,
      al_map_keys(al_at_c<3>(st))
    );
  }
}

/// Constant shifts (shl/shr/sar ri) with the block-local (sar (shl x 3) 3) == x identity.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xcb_step_shift_k(XaiCfgMap c, auto st, auto ins, int64_t idx) {
  const auto op = al_nth(int64_t{0}, ins);
  const auto d = al_nth(int64_t{1}, ins);
  const auto k0 = al_nth(int64_t{2}, ins);
  if ((!(xav_list_len(ins) == int64_t{3})) ||
    (!al_truthy(xav_reg_ok_p(d))) ||
    (!al_truthy(fixnump(k0))) ||
    (k0 < int64_t{0}) ||
    (k0 > int64_t{63})) {
    return std::make_tuple(xct_viol(
      c,
      al_cat(xcb_where(c, idx), ": invalid register or shift immediate out of 0..63 (fail closed)")
    ), st, int64_t{3}, nullptr);
  } else {
    const auto k = (k0 & int64_t{63});
    const auto a = xcb_reg(st, d);
    const auto vn = xcb_vn(st, d);
    const auto r = [&]() -> AlVal {
      if (op == int64_t{34}) {
        return xct_shl_k(a, k);
      } else if (op == int64_t{35}) {
        return xct_shr_k(a, k, nullptr);
      } else {
        return xct_shr_k(a, k, true);
      }
    }();
    const auto orig = al_if(((op == int64_t{36}) && (k == int64_t{3}) && (!al_is_null(vn))), [&]() { return al_get(al_at_c<3>(st), al_cat("h", al_str(vn))); }, [&]() { return nullptr; });
    const auto nvn = al_if(al_is_null(orig), [&]() { return xcb_fresh(idx); }, [&]() { return orig; });
    const auto st1 = xcb_set_vn(st, d, r, nvn);
    const auto st2 = al_if(((op == int64_t{34}) && (k == int64_t{3}) && al_truthy(xct_fx(a)) && (!al_is_null(vn))), [&]() { return xcb_set_sh3(st1, nvn, vn); }, [&]() { return st1; });
    return std::make_tuple(c, [&]() -> AlVal {
      if (k == int64_t{0}) {
        return st2;
      } else if (k > int64_t{1}) {
        return xcb_set_flags(
          st2,
          al_or(al_at_c<0>(xcb_flags(st)), [&]() -> AlVal { return xct_s(a); }),
          nullptr
        );
      } else {
        return xcb_set_flags(st2, xct_s(a), xcb_arith_src(r));
      }
    }(), int64_t{0}, nullptr);
  }
}

/// Variable shifts by cl: a secret count is a sink; enforces exact arity and GPR 0..15.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xcb_step_shift_cl(XaiCfgMap c, auto st, auto ins, int64_t idx) {
  if (!((xav_list_len(ins) == int64_t{2}) && al_truthy(xav_reg_ok_p(al_nth(int64_t{1}, ins))))) {
    return std::make_tuple(xct_viol(
      c,
      al_cat(xcb_where(c, idx), ": invalid register in variable shift (fail closed)")
    ), st, int64_t{3}, nullptr);
  } else {
    const auto d = al_nth(int64_t{1}, ins);
    const auto a = xcb_reg(st, d);
    const auto cnt = xcb_reg(st, int64_t{1});
    const auto c1 = al_if(al_truthy(xct_s(cnt)), [&]() { return xct_viol(c, al_cat(xcb_where(c, idx), ": secret variable shift count in cl")); }, [&]() { return c; });
    const auto r0 = xct_data(al_list(a, cnt));
    const auto r = al_if(((al_nth(int64_t{0}, ins) == int64_t{67}) && al_truthy(xct_fx(a))), [&]() { return al_put(r0, int64_t{4}, true); }, [&]() { return r0; });
    return std::make_tuple(c1, xcb_set_flags(
      xcb_set(st, d, r),
      al_or(al_at_c<0>(xcb_flags(st)), [&]() -> AlVal { return xct_s(r); }),
      nullptr
    ), int64_t{0}, nullptr);
  }
}

/// cmp/test (rr and ri): flags only; enforces exact arity and x86-64 register/imm32 encodability.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xcb_step_cmp(XaiCfgMap c, auto st, auto ins, int64_t idx) {
  const auto op = al_nth(int64_t{0}, ins);
  const auto ri = ((op == int64_t{10}) || (op == int64_t{13}));
  const auto cmp_p = ((op == int64_t{10}) || (op == int64_t{22}));
  const auto r1 = al_nth(int64_t{1}, ins);
  const auto s2 = al_nth(int64_t{2}, ins);
  if (!(xav_list_len(ins) == int64_t{3})) {
    return std::make_tuple(xct_viol(
      c,
      al_cat(xcb_where(c, idx), ": malformed cmp/test operand arity (fail closed)")
    ), st, int64_t{3}, nullptr);
  } else if (!al_truthy(xav_reg_ok_p(r1))) {
    return std::make_tuple(xct_viol(c, al_cat(xcb_where(c, idx), ": invalid register in cmp/test (fail closed)")), st, int64_t{3}, nullptr);
  } else if (al_truthy(ri) && (!al_truthy(xav_i32_ok_p(s2)))) {
    return std::make_tuple(xct_viol(
      c,
      al_cat(xcb_where(c, idx), ": cmp/test immediate out of x86-64 i32 range (fail closed)")
    ), st, int64_t{3}, nullptr);
  } else if ((!al_truthy(ri)) && (!al_truthy(xav_reg_ok_p(s2)))) {
    return std::make_tuple(xct_viol(
      c,
      al_cat(xcb_where(c, idx), ": invalid second register in cmp/test (fail closed)")
    ), st, int64_t{3}, nullptr);
  } else {
    const auto a = xcb_reg(st, r1);
    const auto b = al_if(al_truthy(ri), [&]() { return xct_const(s2); }, [&]() { return xcb_reg(st, s2); });
    const auto va0 = xcb_vn(st, r1);
    const auto vb = al_if(al_truthy(ri), [&]() { return nullptr; }, [&]() { return xcb_vn(st, s2); });
    const auto same = (((!al_truthy(ri)) && (r1 == s2)) || ((!al_is_null(va0)) && al_equal(va0, vb)));
    const auto s = al_or(xct_s(a), [&]() -> AlVal { return xct_s(b); });
    const auto va = al_if((al_truthy(cmp_p) && al_is_null(va0)), [&]() { return xcb_fresh(idx); }, [&]() { return va0; });
    const auto st1 = al_if((al_truthy(cmp_p) && al_is_null(va0)), [&]() { return xcb_set_vn(st, r1, a, va); }, [&]() { return st; });
    if (al_truthy(cmp_p)) {
      return std::make_tuple(c, xcb_set_flags_xk(
        st1,
        s,
        xcb_cmp_src(a, b, al_truthy(same)),
        al_cons(va, xcb_bnd(b)),
        xcb_small_k(b)
      ), int64_t{0}, nullptr);
    } else if ((op == int64_t{28}) && (r1 == s2) && (!al_is_null(va0))) {
      return std::make_tuple(c, xcb_set_flags_x(st, s, xcb_logic_src(a), al_cons(va0, "sgn")), int64_t{0}, nullptr);
    } else {
      return std::make_tuple(c, xcb_set_flags(
        st,
        s,
        xcb_logic_src(al_if(al_truthy(same), [&]() { return a; }, [&]() { return xct_and(a, b); }))
      ), int64_t{0}, nullptr);
    }
  }
}

/// Flag consumers that are constant time: adc/sbb (carry into dst), cmovcc (select), setcc (byte from flags). adc/sbb
/// and setcc keep their operands' region sets (xct-mem-rs); enforces exact arity, GPR 0..15 and canonical cc strings.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xcb_step_flag_use(XaiCfgMap c, auto st, auto ins, int64_t idx) {
  const auto op = al_nth(int64_t{0}, ins);
  const auto al = xav_list_len(ins);
  const auto fl = xcb_flags(st);
  const auto fs = al_at_c<0>(fl);
  if ((op == int64_t{29}) || (op == int64_t{30})) {
    if (!((al == int64_t{3}) &&
      al_truthy(xav_reg_ok_p(al_nth(int64_t{1}, ins))) &&
      al_truthy(xav_reg_ok_p(al_nth(int64_t{2}, ins))))) {
      return std::make_tuple(xct_viol(c, al_cat(xcb_where(c, idx), ": invalid register in adc/sbb (fail closed)")), st, int64_t{3}, nullptr);
    } else {
      const auto d = al_nth(int64_t{1}, ins);
      const auto same = (d == al_nth(int64_t{2}, ins));
      const auto s = al_or(
        fs,
        [&]() -> AlVal {
          return al_and(
            (!(al_truthy(same) && (op == int64_t{30}))),
            [&]() -> AlVal {
              return al_or(
                xct_s(xcb_reg(st, d)),
                [&]() -> AlVal {
                  return xct_s(xcb_reg(st, al_nth(int64_t{2}, ins)));
                }
              );
            }
          );
        }
      );
      const auto rs = [&]() -> AlVal {
        if (al_truthy(same) && (op == int64_t{30})) {
          return nullptr;
        } else {
          return xct_rs_union(
            xct_mem_rs(xcb_reg(st, d)),
            xct_mem_rs(xcb_reg(st, al_nth(int64_t{2}, ins)))
          );
        }
      }();
      return std::make_tuple(c, xcb_set_flags(
        xcb_set(st, d, xct_mk(s, int64_t{0}, int64_t{0}, nullptr, nullptr, rs, nullptr)),
        s,
        nullptr
      ), int64_t{0}, nullptr);
    }
  } else if (op == int64_t{76}) {
    if (!((al == int64_t{4}) &&
      xcb_cc_ok_p(al_nth(int64_t{1}, ins)) &&
      al_truthy(xav_reg_ok_p(al_nth(int64_t{2}, ins))) &&
      al_truthy(xav_reg_ok_p(al_nth(int64_t{3}, ins))))) {
      return std::make_tuple(xct_viol(
        c,
        al_cat(xcb_where(c, idx), ": invalid condition code or register in cmovcc (fail closed)")
      ), st, int64_t{3}, nullptr);
    } else {
      const auto d = al_nth(int64_t{2}, ins);
      const auto dec = xcb_decide(al_nth(int64_t{1}, ins), al_at_c<1>(fl));
      const auto a = xcb_reg(st, d);
      const auto b = xcb_reg(st, al_nth(int64_t{3}, ins));
      return std::make_tuple(c, [&]() -> AlVal {
        if (dec == int64_t{1}) {
          return xcb_set(st, d, b);
        } else if (dec == int64_t{0}) {
          return st;
        } else {
          const auto j = xct_join(a, b);
          return xcb_set(st, d, xct_with_s(j, al_or(xct_s(j), [&]() -> AlVal { return fs; })));
        }
      }(), int64_t{0}, nullptr);
    }
  } else if (!((al == int64_t{3}) &&
    xcb_cc_ok_p(al_nth(int64_t{1}, ins)) &&
    al_truthy(xav_reg_ok_p(al_nth(int64_t{2}, ins))))) {
    return std::make_tuple(xct_viol(
      c,
      al_cat(xcb_where(c, idx), ": invalid condition code or register in setcc (fail closed)")
    ), st, int64_t{3}, nullptr);
  } else {
    const auto d = al_nth(int64_t{2}, ins);
    const auto dec = xcb_decide(al_nth(int64_t{1}, ins), al_at_c<1>(fl));
    const auto old = xcb_reg(st, d);
    const auto bit = al_if((dec < int64_t{0}), [&]() { return xct_mk(fs, int64_t{0}, int64_t{0}, nullptr, nullptr, nullptr, nullptr); }, [&]() { return xct_const(dec); });
    const auto vn = xcb_fresh(idx);
    const auto st1 = xcb_set_vn(
      st,
      d,
      xct_mk(
        al_or(xct_s(old), [&]() -> AlVal { return xct_s(bit); }),
        (xct_kz(old) & int64_t{65280}),
        (xct_ko(old) & int64_t{65280}),
        nullptr,
        nullptr,
        xct_mem_rs(old),
        nullptr
      ),
      vn
    );
    return std::make_tuple(c, std::vector<AlVal>{
      al_at_c<0>(st1),
      al_at_c<1>(st1),
      al_at_c<2>(st1),
      al_put(al_at_c<3>(st1), al_cat("lb", al_str(d)), al_cons(vn, bit)),
    }, int64_t{0}, nullptr);
  }
}

/// mov/lea/movzx/movsx register forms. Enforces exact arity, GPR 0..15, immediate bounds and op 145 width 8/16/32.
/// A sign extension keeps its source's region set (xct-mem-rs), so a pointer reassembled from halves reaches its regions.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xcb_step_mov(XaiCfgMap c, auto st, auto ins, int64_t idx) {
  const auto op = al_nth(int64_t{0}, ins);
  const auto al = xav_list_len(ins);
  if (op == int64_t{1}) {
    if (!((al == int64_t{3}) &&
      al_truthy(xav_reg_ok_p(al_nth(int64_t{1}, ins))) &&
      al_truthy(xav_reg_ok_p(al_nth(int64_t{2}, ins))))) {
      return std::make_tuple(xct_viol(c, al_cat(xcb_where(c, idx), ": invalid register in mov (fail closed)")), st, int64_t{3}, nullptr);
    } else if ((al_nth(int64_t{2}, ins) == int64_t{12}) &&
      al_truthy(xct_hp_reg_p(xcb_reg(st, int64_t{12})))) {
      const auto [c2, st2] = xcb_hp_copy(c, st, al_nth(int64_t{1}, ins), int64_t{12}, idx);
      return std::make_tuple(c2, st2, int64_t{0}, nullptr);
    } else {
      const auto d = al_nth(int64_t{1}, ins);
      const auto s = al_nth(int64_t{2}, ins);
      const auto v = xcb_reg(st, s);
      const auto vn0 = xcb_vn(st, s);
      const auto mint = al_and(
        al_is_null(vn0),
        [&]() -> AlVal {
          return al_and(
            (!(d == s)),
            [&]() -> AlVal {
              return al_and(
                (!(d == int64_t{4})),
                [&]() -> AlVal {
                  return al_and(
                    (!(s == int64_t{4})),
                    [&]() -> AlVal {
                      return al_and(
                        (!al_truthy(xct_hp_reg_p(v))),
                        [&]() -> AlVal {
                          return al_and((!al_truthy(xct_s(v))), [&]() -> AlVal { return xct_scalar_p(v); });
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
      const auto vn = al_if(al_truthy(mint), [&]() { return xcb_fresh(idx); }, [&]() { return vn0; });
      const auto st0 = al_if(al_truthy(mint), [&]() { return xcb_set_vn(st, s, v, vn); }, [&]() { return st; });
      return std::make_tuple(c, xcb_set_vn(st0, d, v, vn), int64_t{0}, nullptr);
    }
  } else if (op == int64_t{4}) {
    if (!((al == int64_t{3}) &&
      al_truthy(xav_reg_ok_p(al_nth(int64_t{1}, ins))) &&
      al_is_int(al_nth(int64_t{2}, ins)) &&
      (!(al_is_f64(al_nth(int64_t{2}, ins)))))) {
      return std::make_tuple(xct_viol(
        c,
        al_cat(xcb_where(c, idx), ": invalid register or immediate in mov-imm (fail closed)")
      ), st, int64_t{3}, nullptr);
    } else {
      return std::make_tuple(c, xcb_set_vn(
        st,
        al_nth(int64_t{1}, ins),
        xct_const(al_nth(int64_t{2}, ins)),
        xcb_fresh(idx)
      ), int64_t{0}, nullptr);
    }
  } else if (op == int64_t{56}) {
    if (!((al == int64_t{3}) &&
      al_truthy(xav_reg_ok_p(al_nth(int64_t{1}, ins))) &&
      al_truthy(xav_reg_ok_p(al_nth(int64_t{2}, ins))))) {
      return std::make_tuple(xct_viol(c, al_cat(xcb_where(c, idx), ": invalid register in mov32 (fail closed)")), st, int64_t{3}, nullptr);
    } else {
      return std::make_tuple(c, xcb_set(
        st,
        al_nth(int64_t{1}, ins),
        xct_zext(xcb_reg(st, al_nth(int64_t{2}, ins)), int64_t{32})
      ), int64_t{0}, nullptr);
    }
  } else if (op == int64_t{163}) {
    if (!((al == int64_t{3}) &&
      al_truthy(xav_reg_ok_p(al_nth(int64_t{1}, ins))) &&
      al_truthy(xav_reg_ok_p(al_nth(int64_t{2}, ins))))) {
      return std::make_tuple(xct_viol(c, al_cat(xcb_where(c, idx), ": invalid register in xor32 (fail closed)")), st, int64_t{3}, nullptr);
    } else {
      return std::make_tuple(c, xcb_set_flags(
        xcb_set(
          st,
          al_nth(int64_t{1}, ins),
          [&]() -> AlVal {
            if (al_nth(int64_t{1}, ins) == al_nth(int64_t{2}, ins)) {
              return xct_const(int64_t{0});
            } else {
              return xct_zext(
                xct_xor(xcb_reg(st, al_nth(int64_t{1}, ins)), xcb_reg(st, al_nth(int64_t{2}, ins))),
                int64_t{32}
              );
            }
          }()
        ),
        al_and(
          (!(al_nth(int64_t{1}, ins) == al_nth(int64_t{2}, ins))),
          [&]() -> AlVal {
            return al_or(
              xct_s(xcb_reg(st, al_nth(int64_t{1}, ins))),
              [&]() -> AlVal {
                return xct_s(xcb_reg(st, al_nth(int64_t{2}, ins)));
              }
            );
          }
        ),
        nullptr
      ), int64_t{0}, nullptr);
    }
  } else if (op == int64_t{14}) {
    const auto d = al_nth(int64_t{1}, ins);
    const auto b = al_nth(int64_t{2}, ins);
    const auto disp = al_nth(int64_t{3}, ins);
    if ((!(al == int64_t{4})) || (!al_truthy(xav_reg_ok_p(d))) || (!al_truthy(xav_reg_ok_p(b)))) {
      return std::make_tuple(xct_viol(c, al_cat(xcb_where(c, idx), ": invalid register in lea (fail closed)")), st, int64_t{3}, nullptr);
    } else if (!al_truthy(xav_i32_ok_p(disp))) {
      return std::make_tuple(xct_viol(
        c,
        al_cat(xcb_where(c, idx), ": lea displacement out of x86-64 i32 range (fail closed)")
      ), st, int64_t{3}, nullptr);
    } else {
      const auto a = xcb_reg(st, b);
      const auto [c2, alv] = [&]() -> std::tuple<AlVal, AlVal> {
        if (d == int64_t{4}) {
          return std::make_tuple(c, nullptr);
        } else {
          return xcb_try_alloca_mat(c, a, disp);
        }
      }();
      if (!al_is_null(alv)) {
        return std::make_tuple(c2, xcb_set_vn(st, d, alv, xcb_fresh(idx)), int64_t{0}, nullptr);
      } else {
        const auto r = xcb_so_imm(xcb_imm_add(a, disp), a, disp);
        if ((d == int64_t{4}) && (!al_is_null(xct_so(a))) && al_is_null(xct_so(r))) {
          return std::make_tuple(xct_viol(c, al_cat(xcb_where(c, idx), ": rsp lea offset overflow (fail closed)")), st, int64_t{3}, nullptr);
        } else {
          return std::make_tuple(c, xcb_off_vn(xcb_set_vn(st, d, r, xcb_fresh(idx)), xcb_vn(st, b), disp, idx), int64_t{0}, nullptr);
        }
      }
    }
  } else if (op == int64_t{148}) {
    const auto d = al_nth(int64_t{1}, ins);
    const auto b = al_nth(int64_t{2}, ins);
    const auto ix = al_nth(int64_t{3}, ins);
    const auto sc = al_nth(int64_t{4}, ins);
    const auto disp = al_nth(int64_t{5}, ins);
    if ((!(al == int64_t{6})) ||
      (!al_truthy(xav_reg_ok_p(d))) ||
      (!al_truthy(xav_reg_ok_p(b))) ||
      (!al_truthy(xav_reg_ok_p(ix)))) {
      return std::make_tuple(xct_viol(
        c,
        al_cat(xcb_where(c, idx), ": invalid register in indexed lea (fail closed)")
      ), st, int64_t{3}, nullptr);
    } else if (ix == int64_t{4}) {
      return std::make_tuple(xct_viol(
        c,
        al_cat(xcb_where(c, idx), ": rsp cannot be an x86-64 SIB index in lea (fail closed)")
      ), st, int64_t{3}, nullptr);
    } else if (!(al_truthy(fixnump(sc)) && (sc >= int64_t{0}) && (sc <= int64_t{3}))) {
      return std::make_tuple(xct_viol(
        c,
        al_cat(xcb_where(c, idx), ": invalid SIB scale in indexed lea (fail closed)")
      ), st, int64_t{3}, nullptr);
    } else if (!al_truthy(xav_i32_ok_p(disp))) {
      return std::make_tuple(xct_viol(
        c,
        al_cat(xcb_where(c, idx), ": indexed lea displacement out of x86-64 i32 range (fail closed)")
      ), st, int64_t{3}, nullptr);
    } else {
      const auto bv = xcb_reg(st, b);
      const auto ixr0 = xcb_reg(st, ix);
      const auto ixr = al_if((xcb_idx_nn_p(st, ix) && al_truthy(xct_scalar_p(ixr0))), [&]() { return xct_with_nn(ixr0); }, [&]() { return ixr0; });
      const auto ixv = xct_shl_k(ixr, sc);
      const auto dv = xct_const(disp);
      const auto s1 = xct_addsub(bv, ixv, nullptr);
      const auto sum = xct_addsub(s1, dv, nullptr);
      const auto rsp_ovf = al_and(
        (d == int64_t{4}),
        [&]() -> AlVal {
          return al_and(
            al_is_null(xct_so(sum)),
            [&]() -> AlVal {
              return al_and(
                xct_known_p(dv),
                [&]() -> AlVal {
                  return al_or(
                    al_and((!al_is_null(xct_so(bv))), [&]() -> AlVal { return xct_known_p(ixv); }),
                    [&]() -> AlVal {
                      return al_and((!al_is_null(xct_so(ixv))), [&]() -> AlVal { return xct_known_p(bv); });
                    }
                  );
                }
              );
            }
          );
        }
      );
      if (al_truthy(rsp_ovf)) {
        return std::make_tuple(xct_viol(c, al_cat(xcb_where(c, idx), ": rsp lea offset overflow (fail closed)")), st, int64_t{3}, nullptr);
      } else {
        return std::make_tuple(c, xcb_set(st, d, xct_with_rs(sum, xct_rs_union(xct_rs(bv), xct_rs(sum)), xct_so(sum))), int64_t{0}, nullptr);
      }
    }
  } else if (op == int64_t{141}) {
    if (!((al == int64_t{2}) && al_truthy(xav_reg_ok_p(al_nth(int64_t{1}, ins))))) {
      return std::make_tuple(xct_viol(c, al_cat(xcb_where(c, idx), ": invalid register in movzx8 (fail closed)")), st, int64_t{3}, nullptr);
    } else {
      return std::make_tuple(c, xcb_set(st, al_nth(int64_t{1}, ins), xcb_movzx8(st, al_nth(int64_t{1}, ins))), int64_t{0}, nullptr);
    }
  } else if (op == int64_t{145}) {
    const auto w = al_nth(int64_t{1}, ins);
    if (!((al == int64_t{4}) &&
      al_truthy(fixnump(w)) &&
      ((w == int64_t{8}) || (w == int64_t{16}) || (w == int64_t{32})) &&
      al_truthy(xav_reg_ok_p(al_nth(int64_t{2}, ins))) &&
      al_truthy(xav_reg_ok_p(al_nth(int64_t{3}, ins))))) {
      return std::make_tuple(xct_viol(
        c,
        al_cat(xcb_where(c, idx), ": invalid width or register in movsx (fail closed)")
      ), st, int64_t{3}, nullptr);
    } else {
      const auto a = xcb_reg(st, al_nth(int64_t{3}, ins));
      return std::make_tuple(c, xcb_set(
        st,
        al_nth(int64_t{2}, ins),
        xct_mk(
          xct_s(a),
          int64_t{0},
          int64_t{0},
          nullptr,
          (w <= int64_t{32}),
          xct_mem_rs(a),
          nullptr
        )
      ), int64_t{0}, nullptr);
    }
  } else {
    return std::make_tuple(xct_viol(
      c,
      al_cat(xcb_where(c, idx), ": unmodeled mov MIR opcode ", al_str(op), " (fail closed)")
    ), st, int64_t{3}, nullptr);
  }
}

/// Copy of the pinned heap pointer hp into register d (x86-64 r12, AArch64 x27): (values c st). A copy of a fresh hp
/// starts a field-tracked bump object (xct-hp-copy) and leaves hp stale, recording hp's value number under "hpc" for
/// the bump that moves hp past the object (xcb-hp-fresh-norm); a copy of a stale hp is a plain untracked pointer into
/// "hp", since a second copy of one value would otherwise become a second object over the same words. The copy's own
/// value number is never recorded: anything derived from it lies in its own region, so it is never an hp value.
[[nodiscard]] std::tuple<AlVal, AlVal> xcb_hp_copy(XaiCfgMap c, auto st, int64_t d, int64_t hp, int64_t idx) {
  const auto v = xcb_reg(st, hp);
  const auto vn = xcb_vn(st, hp);
  if (!al_truthy(xct_hp_fresh_p(v))) {
    return std::make_tuple(c, xcb_set_vn(st, d, xct_with_po(v, nullptr), vn));
  } else {
    const auto [c2, av] = xct_hp_copy(c, idx);
    const auto st1 = xcb_set_vn(xcb_set_vn(st, d, av, xcb_fresh(idx)), hp, xct_with_po(v, nullptr), vn);
    return std::make_tuple(c2, std::vector<AlVal>{
      al_at_c<0>(st1),
      al_at_c<1>(st1),
      al_at_c<2>(st1),
      al_put(al_at_c<3>(st1), "hpc", vn),
    });
  }
}

/// Freshness of the pinned heap pointer after step `ins` at idx from st0 to st (nil when control left): a new hp value
/// h + k (k > 0, an "o" value-number record) of the copied value "hpc" or of the previous fresh value is fresh again
/// and retires "hpc", as every earlier object lies below it; any other new hp value is stale, so no later copy of it is
/// field-tracked. A direct call keeps the callee's exit value, whose own steps were judged the same way; an hp value
/// left without a value number (a call clears the block-local map) gets "c<idx>", so a later bump is still recognized.
[[nodiscard]] AlVal xcb_hp_fresh_norm(XaiCfgMap c, auto st0, auto st, auto ins, int64_t idx) {
  const auto a64_p = al_equal(al_get(c, "arch"), "a64");
  const auto hp = (al_truthy(a64_p) ? int64_t{27} : int64_t{12});
  const auto v0 = al_get(al_at_c<0>(st0), hp);
  const auto v = al_if(al_is_null(st), [&]() { return nullptr; }, [&]() { return al_get(al_at_c<0>(st), hp); });
  if (al_is_null(v) || (!al_truthy(xct_hp_reg_p(v)))) {
    return st;
  } else if (al_truthy((al_truthy(a64_p) ? al_eq(al_head(ins), al_sym("bl")) : al_equal(al_head(ins), int64_t{9})))) {
    const auto st2 = xcb_set_vn(st, hp, v, al_cat("c", al_str(idx)));
    return std::vector<AlVal>{
      al_at_c<0>(st2),
      al_at_c<1>(st2),
      al_at_c<2>(st2),
      al_del(al_at_c<3>(st2), "hpc"),
    };
  } else if (al_eq(v, v0)) {
    if (al_is_null(xcb_vn(st, hp))) {
      return xcb_set_vn(st, hp, v, al_cat("c", al_str(idx)));
    } else {
      return st;
    }
  } else {
    const auto vn = xcb_vn(st, hp);
    const auto o = al_if(al_is_null(vn), [&]() { return nullptr; }, [&]() { return al_get(al_at_c<3>(st), al_cat("o", al_str(vn))); });
    const auto src = al_if((al_is_pair(o) && (al_tail(o) > int64_t{0})), [&]() { return al_head(o); }, [&]() { return nullptr; });
    const auto fresh = al_and(
      (!al_is_null(src)),
      [&]() -> AlVal {
        return al_or(
          al_equal(src, al_get(al_at_c<3>(st), "hpc")),
          [&]() -> AlVal {
            return al_and(
              (!al_is_null(v0)),
              [&]() -> AlVal {
                return al_and(xct_hp_fresh_p(v0), [&]() -> AlVal { return al_equal(src, xcb_vn(st0, hp)); });
              }
            );
          }
        );
      }
    );
    const auto st2 = xcb_set_vn(
      st,
      hp,
      xct_with_po(
        v,
        al_if(al_truthy(fresh), [&]() { return int64_t{0}; }, [&]() { return nullptr; })
      ),
      al_if(al_is_null(vn), [&]() { return al_cat("c", al_str(idx)); }, [&]() { return vn; })
    );
    if (al_truthy(fresh)) {
      return std::vector<AlVal>{
        al_at_c<0>(st2),
        al_at_c<1>(st2),
        al_at_c<2>(st2),
        al_del(al_at_c<3>(st2), "hpc"),
      };
    } else {
      return st2;
    }
  }
}

/// movzx r32, r8 of register d: when the low byte is still the setcc result recorded for d's current value number,
/// the result is exactly that 0/1 bit (the stale upper bits and their taint are discarded), else a zero extension.
[[nodiscard]] AlVal xcb_movzx8(auto st, int64_t d) {
  const auto e = al_get(al_at_c<3>(st), al_cat("lb", al_str(d)));
  if (al_is_pair(e) && (!(al_is_null(xcb_vn(st, d)))) && al_equal(al_head(e), xcb_vn(st, d))) {
    return xct_zext(al_tail(e), int64_t{1});
  } else {
    return xct_zext(xcb_reg(st, d), int64_t{8});
  }
}

/// Unary and multiply/divide forms: neg, not, mul, imul, div, idiv, div-r32, cqo, popcnt/bsf/bsr, ror32, bswap32, imul-rri.
/// neg and not keep their operand's region set; enforces exact arity and GPR 0..15 fail closed.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xcb_step_unary(XaiCfgMap c, auto st, auto ins, int64_t idx) {
  const auto op = al_nth(int64_t{0}, ins);
  const auto al = xav_list_len(ins);
  if (op == int64_t{52}) {
    if (!(al == int64_t{1})) {
      return std::make_tuple(xct_viol(c, al_cat(xcb_where(c, idx), ": malformed cqo arity (fail closed)")), st, int64_t{3}, nullptr);
    } else {
      return std::make_tuple(c, xcb_set(
        st,
        int64_t{2},
        xct_mk(
          xct_s(xcb_reg(st, int64_t{0})),
          int64_t{0},
          int64_t{0},
          nullptr,
          true,
          nullptr,
          nullptr
        )
      ), int64_t{0}, nullptr);
    }
  } else if ((op == int64_t{61}) ||
    (op == int64_t{62}) ||
    (op == int64_t{63}) ||
    (op == int64_t{64}) ||
    (op == int64_t{65}) ||
    (op == int64_t{66}) ||
    (op == int64_t{238})) {
    if (!((al == int64_t{2}) && al_truthy(xav_reg_ok_p(al_nth(int64_t{1}, ins))))) {
      return std::make_tuple(xct_viol(
        c,
        al_cat(xcb_where(c, idx), ": invalid register in unary/mul/div op ", al_str(op), " (fail closed)")
      ), st, int64_t{3}, nullptr);
    } else if (op == int64_t{62}) {
      return std::make_tuple(c, xcb_set(st, al_nth(int64_t{1}, ins), xct_not(xcb_reg(st, al_nth(int64_t{1}, ins)))), int64_t{0}, nullptr);
    } else if (op == int64_t{61}) {
      const auto a = xcb_reg(st, al_nth(int64_t{1}, ins));
      return std::make_tuple(c, xcb_set_flags(
        xcb_set(
          st,
          al_nth(int64_t{1}, ins),
          xct_mk(
            xct_s(a),
            xct_lomask(xct_tz(a, int64_t{0})),
            int64_t{0},
            nullptr,
            nullptr,
            xct_mem_rs(a),
            nullptr
          )
        ),
        xct_s(a),
        nullptr
      ), int64_t{0}, nullptr);
    } else if ((op == int64_t{63}) || (op == int64_t{64})) {
      const auto a = xcb_reg(st, int64_t{0});
      const auto b = xcb_reg(st, al_nth(int64_t{1}, ins));
      const auto lo = xct_mul(a, b);
      const auto hi = xct_data(al_list(a, b));
      return std::make_tuple(c, xcb_set_flags(
        xcb_set(xcb_set(st, int64_t{0}, lo), int64_t{2}, hi),
        al_or(al_at_c<0>(xcb_flags(st)), [&]() -> AlVal { return xct_s(hi); }),
        nullptr
      ), int64_t{0}, nullptr);
    } else {
      const auto avs = al_list(
        xcb_reg(st, int64_t{0}),
        xcb_reg(st, int64_t{2}),
        xcb_reg(st, al_nth(int64_t{1}, ins))
      );
      const auto r0 = xct_data(avs);
      const auto r = al_if((op == int64_t{238}), [&]() { return xct_zext(r0, int64_t{32}); }, [&]() { return r0; });
      const auto nm = [&]() -> AlVal {
        if (op == int64_t{65}) {
          return "div";
        } else if (op == int64_t{66}) {
          return "idiv";
        } else {
          return "div-r32";
        }
      }();
      const auto c1 = al_if(al_truthy(xct_s(r)), [&]() { return xct_viol(c, al_cat(xcb_where(c, idx), ": secret operand to variable-latency ", nm)); }, [&]() { return c; });
      return std::make_tuple(c1, xcb_set_flags(
        xcb_set(xcb_set(st, int64_t{0}, r), int64_t{2}, r),
        al_or(al_at_c<0>(xcb_flags(st)), [&]() -> AlVal { return xct_s(r); }),
        nullptr
      ), int64_t{0}, nullptr);
    }
  } else if (op == int64_t{77}) {
    const auto d = al_nth(int64_t{1}, ins);
    const auto s = al_nth(int64_t{2}, ins);
    const auto imm = al_nth(int64_t{3}, ins);
    if ((!(al == int64_t{4})) ||
      (!al_truthy(xav_reg_ok_p(d))) ||
      (!al_truthy(xav_reg_ok_p(s))) ||
      (!al_truthy(xav_i32_ok_p(imm)))) {
      return std::make_tuple(xct_viol(
        c,
        al_cat(xcb_where(c, idx), ": imul-rri operand out of x86-64 i32 range (fail closed)")
      ), st, int64_t{3}, nullptr);
    } else {
      const auto a = xcb_reg(st, s);
      const auto no_ovf = al_and(xct_fx(a), [&]() -> AlVal { return ((imm >= int64_t{0}) && (imm <= int64_t{8})); });
      const auto res = al_if((imm == int64_t{8}), [&]() { return xct_shl_k(a, int64_t{3}); }, [&]() { return xct_mul(a, xct_const(imm)); });
      return std::make_tuple(c, xcb_set_flags(
        xcb_set(st, d, res),
        al_or(al_at_c<0>(xcb_flags(st)), [&]() -> AlVal { return xct_s(a); }),
        [&]() -> AlVal {
          if (al_truthy(no_ovf)) {
            return al_list("no-ovf");
          } else if (!al_truthy(xct_s(a))) {
            return al_list("pub-o");
          } else {
            return nullptr;
          }
        }()
      ), int64_t{0}, nullptr);
    }
  } else if ((op == int64_t{69}) || (op == int64_t{78}) || (op == int64_t{189}) || (op == int64_t{139})) {
    if (!((al == int64_t{3}) &&
      al_truthy(xav_reg_ok_p(al_nth(int64_t{1}, ins))) &&
      al_truthy(xav_reg_ok_p(al_nth(int64_t{2}, ins))))) {
      return std::make_tuple(xct_viol(
        c,
        al_cat(xcb_where(c, idx), ": invalid register in bit-scan/popcnt op ", al_str(op), " (fail closed)")
      ), st, int64_t{3}, nullptr);
    } else {
      const auto a = xcb_reg(st, al_nth(int64_t{2}, ins));
      if (op == int64_t{69}) {
        return std::make_tuple(c, xcb_set_flags(
          xcb_set(
            st,
            al_nth(int64_t{1}, ins),
            xct_mk(xct_s(a), int64_t{65408}, int64_t{0}, true, true, nullptr, nullptr)
          ),
          xct_s(a),
          nullptr
        ), int64_t{0}, nullptr);
      } else {
        const auto old = xcb_reg(st, al_nth(int64_t{1}, ins));
        const auto r = [&]() -> AlVal {
          if (xct_ko(a) == int64_t{0}) {
            return xct_join(
              old,
              xct_mk(xct_s(a), int64_t{65408}, int64_t{0}, true, true, nullptr, nullptr)
            );
          } else {
            return xct_mk(xct_s(a), int64_t{65408}, int64_t{0}, true, true, nullptr, nullptr);
          }
        }();
        return std::make_tuple(c, xcb_set_flags(
          xcb_set(
            st,
            al_nth(int64_t{1}, ins),
            xct_with_s(r, al_or(xct_s(r), [&]() -> AlVal { return xct_s(a); }))
          ),
          al_or(al_at_c<0>(xcb_flags(st)), [&]() -> AlVal { return xct_s(a); }),
          nullptr
        ), int64_t{0}, nullptr);
      }
    }
  } else {
    return xcb_step_rot(c, st, ins, idx);
  }
}

/// ror r32, imm (137) changes only CF/OF (nothing when the count is 0), bswap32 (138) and bswap64 (207) change no flags;
/// only 32-bit zero-extending forms (137/138) are guaranteed to stay in signed 61-bit fixnum range (fx = t). The result
/// keeps the operand's region set (xct-mem-rs): two bswap64 are the pointer again.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xcb_step_rot(XaiCfgMap c, auto st, auto ins, int64_t idx) {
  const auto op = al_nth(int64_t{0}, ins);
  const auto al = xav_list_len(ins);
  const auto d = al_nth(int64_t{1}, ins);
  const auto bsw = ((op == int64_t{138}) || (op == int64_t{207}));
  const auto cnt = al_if(al_truthy(bsw), [&]() { return int64_t{0}; }, [&]() { return al_nth(int64_t{2}, ins); });
  if ((!(al == (al_truthy(bsw) ? int64_t{2} : int64_t{3}))) ||
    (!al_truthy(xav_reg_ok_p(d))) ||
    (!al_truthy(fixnump(cnt))) ||
    (cnt < int64_t{0}) ||
    (cnt > int64_t{31})) {
    return std::make_tuple(xct_viol(
      c,
      al_cat(xcb_where(c, idx), ": invalid register or rotate immediate out of 0..31 (fail closed)")
    ), st, int64_t{3}, nullptr);
  } else {
    const auto a = xcb_reg(st, d);
    const auto st1 = xcb_set(
      st,
      d,
      xct_mk(
        xct_s(a),
        int64_t{0},
        int64_t{0},
        nullptr,
        (!(op == int64_t{207})),
        xct_mem_rs(a),
        nullptr
      )
    );
    if (al_truthy(bsw) || ((cnt & int64_t{31}) == int64_t{0})) {
      return std::make_tuple(c, st1, int64_t{0}, nullptr);
    } else {
      return std::make_tuple(c, xcb_set_flags(
        st1,
        al_or(al_at_c<0>(xcb_flags(st)), [&]() -> AlVal { return xct_s(a); }),
        nullptr
      ), int64_t{0}, nullptr);
    }
  }
}

/// Memory load/store forms (64/32/16/8-bit, indexed, XMM/YMM) and push/pop; enforces exact arity and GPR/XMM separation.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xcb_step_mem(XaiCfgMap c, auto st, auto ins, int64_t idx) {
  const auto op = al_nth(int64_t{0}, ins);
  const auto al = xav_list_len(ins);
  if ((op == int64_t{2}) ||
    (op == int64_t{38}) ||
    (op == int64_t{135}) ||
    (op == int64_t{143}) ||
    (op == int64_t{245}) ||
    (op == int64_t{261})) {
    if (!(al == int64_t{4})) {
      return std::make_tuple(xct_viol(c, al_cat(xcb_where(c, idx), ": malformed GPR load arity (fail closed)")), st, int64_t{3}, nullptr);
    } else {
      const auto w = [&]() -> AlVal {
        if (op == int64_t{2}) {
          return int64_t{8};
        } else if (op == int64_t{38}) {
          return int64_t{1};
        } else if ((op == int64_t{135}) || (op == int64_t{261})) {
          return int64_t{4};
        } else {
          return int64_t{2};
        }
      }();
      return xcb_ld_gpr(
        c,
        st,
        idx,
        al_nth(int64_t{1}, ins),
        al_nth(int64_t{2}, ins),
        int64_t{-1},
        al_nth(int64_t{3}, ins),
        w,
        ((op == int64_t{143}) || (op == int64_t{261}))
      );
    }
  } else if ((op == int64_t{40}) ||
    (op == int64_t{246}) ||
    (op == int64_t{42}) ||
    (op == int64_t{247}) ||
    (op == int64_t{44}) ||
    (op == int64_t{187}) ||
    (op == int64_t{120})) {
    if (!((al == int64_t{4}) || (al == int64_t{5}))) {
      return std::make_tuple(xct_viol(
        c,
        al_cat(xcb_where(c, idx), ": malformed indexed GPR load arity (fail closed)")
      ), st, int64_t{3}, nullptr);
    } else {
      const auto sc = [&]() -> AlVal {
        if ((op == int64_t{42}) || (op == int64_t{120})) {
          return int64_t{4};
        } else if (op == int64_t{44}) {
          return int64_t{8};
        } else {
          return int64_t{1};
        }
      }();
      const auto w = [&]() -> AlVal {
        if (op == int64_t{40}) {
          return int64_t{1};
        } else if (op == int64_t{246}) {
          return int64_t{2};
        } else if ((op == int64_t{44}) || (op == int64_t{187})) {
          return int64_t{8};
        } else {
          return int64_t{4};
        }
      }();
      return xcb_ld_gpr_sc(
        c,
        st,
        idx,
        al_nth(int64_t{1}, ins),
        al_nth(int64_t{2}, ins),
        al_nth(int64_t{3}, ins),
        sc,
        xcb_idx_disp(al_narrow<std::vector<AlVal>>(ins)),
        w,
        (op == int64_t{120})
      );
    }
  } else if ((op == int64_t{196}) || (op == int64_t{197})) {
    const auto sc = al_nth(int64_t{5}, ins);
    if (!(al == int64_t{6})) {
      return std::make_tuple(xct_viol(c, al_cat(xcb_where(c, idx), ": malformed SSE SIB load arity (fail closed)")), st, int64_t{3}, nullptr);
    } else if (!(al_truthy(fixnump(sc)) && (sc >= int64_t{0}) && (sc <= int64_t{3}))) {
      return std::make_tuple(xct_viol(c, al_cat(xcb_where(c, idx), ": invalid SIB scale in SSE load (fail closed)")), st, int64_t{3}, nullptr);
    } else {
      return xcb_ld_xmm_sc(
        c,
        st,
        idx,
        al_nth(int64_t{1}, ins),
        al_nth(int64_t{2}, ins),
        al_nth(int64_t{3}, ins),
        al_shl(int64_t{1}, sc),
        al_nth(int64_t{4}, ins),
        ((op == int64_t{196}) ? int64_t{8} : int64_t{4}),
        false,
        false
      );
    }
  } else if (op == int64_t{210}) {
    const auto sc = al_nth(int64_t{5}, ins);
    const auto kd = al_nth(int64_t{6}, ins);
    if (!(al == int64_t{7})) {
      return std::make_tuple(xct_viol(
        c,
        al_cat(xcb_where(c, idx), ": malformed vector SIB load arity (fail closed)")
      ), st, int64_t{3}, nullptr);
    } else if (!(al_truthy(fixnump(sc)) &&
      (sc >= int64_t{0}) &&
      (sc <= int64_t{3}) &&
      al_truthy(fixnump(kd)) &&
      (kd >= int64_t{0}) &&
      (kd <= int64_t{3}))) {
      return std::make_tuple(xct_viol(
        c,
        al_cat(xcb_where(c, idx), ": invalid SIB scale or kind in vector load (fail closed)")
      ), st, int64_t{3}, nullptr);
    } else {
      return xcb_ld_xmm_sc(
        c,
        st,
        idx,
        al_nth(int64_t{1}, ins),
        al_nth(int64_t{2}, ins),
        al_nth(int64_t{3}, ins),
        al_shl(int64_t{1}, sc),
        al_nth(int64_t{4}, ins),
        xav_vsib_width(ins),
        false,
        (kd >= int64_t{2})
      );
    }
  } else if (op == int64_t{211}) {
    const auto sc = al_nth(int64_t{5}, ins);
    const auto kd = al_nth(int64_t{6}, ins);
    if (!((al == int64_t{7}) &&
      al_truthy(fixnump(sc)) &&
      (sc >= int64_t{0}) &&
      (sc <= int64_t{3}) &&
      al_truthy(fixnump(kd)) &&
      (kd >= int64_t{0}) &&
      (kd <= int64_t{3}))) {
      return std::make_tuple(xct_viol(
        c,
        al_cat(xcb_where(c, idx), ": invalid SIB scale or kind in vector store (fail closed)")
      ), xcb_drop_sv(st), int64_t{3}, nullptr);
    } else {
      return xcb_st_xmm_sc(
        c,
        st,
        idx,
        al_nth(int64_t{1}, ins),
        al_nth(int64_t{2}, ins),
        al_shl(int64_t{1}, sc),
        al_nth(int64_t{4}, ins),
        xav_vsib_width(ins),
        al_nth(int64_t{3}, ins)
      );
    }
  } else if (al_truthy(xcb_xmm_load_w(op))) {
    return xcb_ld_x(c, st, ins, idx);
  } else if (op == int64_t{3}) {
    if (!(al == int64_t{4})) {
      return std::make_tuple(xct_viol(c, al_cat(xcb_where(c, idx), ": malformed GPR store arity (fail closed)")), xcb_drop_sv(st), int64_t{3}, nullptr);
    } else {
      return xcb_st_reg(
        c,
        st,
        idx,
        al_nth(int64_t{1}, ins),
        al_nth(int64_t{2}, ins),
        al_nth(int64_t{3}, ins)
      );
    }
  } else if ((op == int64_t{39}) || (op == int64_t{136}) || (op == int64_t{144})) {
    if (!(al == int64_t{4})) {
      return std::make_tuple(xct_viol(c, al_cat(xcb_where(c, idx), ": malformed GPR store arity (fail closed)")), xcb_drop_sv(st), int64_t{3}, nullptr);
    } else {
      return xcb_st_gpr(
        c,
        st,
        idx,
        al_nth(int64_t{1}, ins),
        int64_t{-1},
        al_nth(int64_t{2}, ins),
        [&]() -> AlVal {
          if (op == int64_t{39}) {
            return int64_t{1};
          } else if (op == int64_t{136}) {
            return int64_t{4};
          } else {
            return int64_t{2};
          }
        }(),
        al_nth(int64_t{3}, ins)
      );
    }
  } else if (op == int64_t{142}) {
    if ((!(al == int64_t{4})) || (!(al_truthy(xav_i32_ok_p(al_nth(int64_t{3}, ins)))))) {
      return std::make_tuple(xct_viol(
        c,
        al_cat(xcb_where(c, idx), ": mov-mi64 immediate out of x86-64 i32 range (fail closed)")
      ), st, int64_t{3}, nullptr);
    } else {
      return xcb_st(
        c,
        st,
        idx,
        al_nth(int64_t{1}, ins),
        int64_t{-1},
        al_nth(int64_t{2}, ins),
        int64_t{8},
        xct_const(al_nth(int64_t{3}, ins))
      );
    }
  } else if ((op == int64_t{41}) ||
    (op == int64_t{43}) ||
    (op == int64_t{248}) ||
    (op == int64_t{45}) ||
    (op == int64_t{188})) {
    if (!((al == int64_t{4}) || (al == int64_t{5}))) {
      return std::make_tuple(xct_viol(
        c,
        al_cat(xcb_where(c, idx), ": malformed indexed GPR store arity (fail closed)")
      ), xcb_drop_sv(st), int64_t{3}, nullptr);
    } else {
      const auto sc = [&]() -> AlVal {
        if (op == int64_t{43}) {
          return int64_t{4};
        } else if (op == int64_t{45}) {
          return int64_t{8};
        } else {
          return int64_t{1};
        }
      }();
      const auto w = [&]() -> AlVal {
        if (op == int64_t{41}) {
          return int64_t{1};
        } else if ((op == int64_t{43}) || (op == int64_t{248})) {
          return int64_t{4};
        } else {
          return int64_t{8};
        }
      }();
      return xcb_st_gpr_sc(
        c,
        st,
        idx,
        al_nth(int64_t{1}, ins),
        al_nth(int64_t{2}, ins),
        sc,
        xcb_idx_disp(al_narrow<std::vector<AlVal>>(ins)),
        w,
        al_nth(int64_t{3}, ins)
      );
    }
  } else if (al_truthy(xcb_xmm_store_w(op))) {
    if (!(al == int64_t{4})) {
      return std::make_tuple(xct_viol(c, al_cat(xcb_where(c, idx), ": malformed XMM/YMM store arity (fail closed)")), xcb_drop_sv(st), int64_t{3}, nullptr);
    } else {
      return xcb_st_xmm(
        c,
        st,
        idx,
        al_nth(int64_t{1}, ins),
        int64_t{-1},
        al_nth(int64_t{2}, ins),
        xcb_xmm_store_w(op),
        al_nth(int64_t{3}, ins)
      );
    }
  } else if (op == int64_t{190}) {
    return xcb_step_rmw(c, st, ins, idx);
  } else {
    return xcb_step_stack(c, st, ins, idx);
  }
}

/// `alu qword [base+idx+disp], src` (190): the loaded word combined with src by the ALU op (nth 5, only the
/// add/sub/or/and/xor arms 23..27 of xcb-alu, else fail closed) is stored back; the flags take both operands' taint.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xcb_step_rmw(XaiCfgMap c, auto st, auto ins, int64_t idx) {
  if (!(xav_list_len(ins) == int64_t{6})) {
    return std::make_tuple(xct_viol(
      c,
      al_cat(xcb_where(c, idx), ": malformed read-modify-write arity (fail closed)")
    ), st, int64_t{3}, nullptr);
  } else if (!(al_truthy(fixnump(al_nth(int64_t{5}, ins))) &&
    (al_nth(int64_t{5}, ins) >= int64_t{23}) &&
    (al_nth(int64_t{5}, ins) <= int64_t{27}))) {
    return std::make_tuple(xct_viol(
      c,
      al_cat(xcb_where(c, idx), ": read-modify-write ALU field outside add/sub/or/and/xor (fail closed)")
    ), st, int64_t{3}, nullptr);
  } else if (!(al_truthy(xav_reg_ok_p(al_nth(int64_t{3}, ins))))) {
    return std::make_tuple(xct_viol(
      c,
      al_cat(xcb_where(c, idx), ": invalid source register in read-modify-write (fail closed)")
    ), st, int64_t{3}, nullptr);
  } else {
    const auto [c2, av] = xcb_load(
      c,
      st,
      al_nth(int64_t{1}, ins),
      al_nth(int64_t{2}, ins),
      al_nth(int64_t{4}, ins),
      int64_t{8},
      false,
      idx
    );
    const auto b = xcb_reg(st, al_nth(int64_t{3}, ins));
    const auto [r, src] = xcb_alu(al_nth(int64_t{5}, ins), av, b);
    const auto [c3, st3] = xcb_store(
      c2,
      st,
      al_nth(int64_t{1}, ins),
      al_nth(int64_t{2}, ins),
      al_nth(int64_t{4}, ins),
      int64_t{8},
      r,
      idx
    );
    return std::make_tuple(c3, xcb_set_flags(st3, al_or(xct_s(av), [&]() -> AlVal { return xct_s(b); }), src), int64_t{0}, nullptr);
  }
}

/// Byte width of an XMM/YMM load opcode, or nil when op is not one.
[[nodiscard]] AlVal xcb_xmm_load_w(int64_t op) {
  if ((op == int64_t{81}) || (op == int64_t{97}) || (op == int64_t{134}) || (op == int64_t{171})) {
    return int64_t{16};
  } else if ((op == int64_t{106}) || (op == int64_t{121}) || (op == int64_t{127})) {
    return int64_t{32};
  } else if ((op == int64_t{114}) || (op == int64_t{126})) {
    return int64_t{4};
  } else if ((op == int64_t{95}) || (op == int64_t{111})) {
    return int64_t{8};
  } else {
    return nullptr;
  }
}

/// True when XMM/YMM load opcode op is a VEX 256-bit load (writes full ymm; legacy non-VEX SSE loads preserve ymm[255:128]).
[[nodiscard]] bool xcb_xmm_load_vex256_p(int64_t op) {
  return ((op == int64_t{106}) ||
    (op == int64_t{111}) ||
    (op == int64_t{121}) ||
    (op == int64_t{126}) ||
    (op == int64_t{127}) ||
    (op == int64_t{134}) ||
    (op == int64_t{171}));
}

/// Byte width of an XMM/YMM store opcode, or nil when op is not one.
[[nodiscard]] AlVal xcb_xmm_store_w(int64_t op) {
  if (op == int64_t{96}) {
    return int64_t{8};
  } else if (op == int64_t{115}) {
    return int64_t{4};
  } else if ((op == int64_t{98}) || (op == int64_t{151})) {
    return int64_t{16};
  } else if ((op == int64_t{107}) || (op == int64_t{122}) || (op == int64_t{128})) {
    return int64_t{32};
  } else {
    return nullptr;
  }
}

/// XMM/YMM load (dst xmm, base, disp) with its true width; vcvtps2pd from memory is a floating-point sink.
/// Legacy non-VEX SSE loads (81, 95, 97, 114) preserve ymm[255:128]; VEX 256-bit loads overwrite both lanes.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xcb_ld_x(XaiCfgMap c, auto st, auto ins, int64_t idx) {
  const auto op = al_nth(int64_t{0}, ins);
  if (!(xav_list_len(ins) == int64_t{4})) {
    return std::make_tuple(xct_viol(c, al_cat(xcb_where(c, idx), ": malformed XMM/YMM load arity (fail closed)")), st, int64_t{3}, nullptr);
  } else {
    const auto [c2, st2, ctl, tgt] = xcb_ld_xmm_sc(
      c,
      st,
      idx,
      al_nth(int64_t{1}, ins),
      al_nth(int64_t{2}, ins),
      int64_t{-1},
      int64_t{1},
      al_nth(int64_t{3}, ins),
      xcb_xmm_load_w(op),
      false,
      xcb_xmm_load_vex256_p(op)
    );
    if ((op == int64_t{134}) &&
      (!(ctl == int64_t{3})) &&
      al_truthy(xct_s(xcb_reg(st2, al_fx_add(int64_t{16}, al_nth(int64_t{1}, ins)))))) {
      return std::make_tuple(xct_viol(
        c2,
        al_cat(xcb_where(c, idx), ": secret operand to floating-point MIR opcode 134")
      ), st2, ctl, tgt);
    } else {
      return std::make_tuple(c2, st2, ctl, tgt);
    }
  }
}

/// GPR load helper (scale 1): writes the loaded value into GPR dst (0..15).
[[nodiscard]] AlVal xcb_ld_gpr(XaiCfgMap c, auto st, int64_t idx, auto dst, auto b, auto ix, auto disp, int64_t w, bool signed_p) {
  return xcb_ld_gpr_sc(c, st, idx, dst, b, ix, int64_t{1}, disp, w, signed_p);
}

/// Bind `vn` (or an existing block-local VN) for an aligned 8-byte active stack-slot load into GPR `dst`, so
/// subsequent `cmp dst, bound; jcc` refines BOTH `dst` and the spilled slot while keeping pair-load VNs distinct.
[[nodiscard]] AlVal xcb_bind_stack_ld_vn(XaiCfgMap c, auto st, auto dst, auto b, auto ix, auto disp, int64_t w, auto av, std::string vn) {
  const auto so = al_if(((w == int64_t{8}) && (ix < int64_t{0})), [&]() { return xct_so(xcb_reg(st, al_narrow<int64_t>(b))); }, [&]() { return nullptr; });
  const auto off = al_if(al_is_null(so), [&]() { return nullptr; }, [&]() { return xcb_fx_add(so, disp); });
  const auto sp = al_if(al_is_null(off), [&]() { return nullptr; }, [&]() { return xcb_cur_sp(c, st); });
  if ((!al_is_null(off)) &&
    ((off & int64_t{7}) == int64_t{0}) &&
    xcb_active_slot_p(sp, off) &&
    (!al_truthy(xct_s(av))) &&
    al_is_null(xct_rs(av)) &&
    al_is_null(xct_so(av))) {
    const auto ex = al_get(al_at_c<3>(st), al_cat("sv", al_str(off)));
    if (al_is_pair(ex) && (!al_is_null(al_tail(ex)))) {
      return xcb_set_vn(st, al_narrow<int64_t>(dst), av, al_tail(ex));
    } else {
      return xcb_set_vn(xcb_set_slot_vn(st, sp, off, av, vn), al_narrow<int64_t>(dst), av, vn);
    }
  } else {
    return xcb_set_vn(st, al_narrow<int64_t>(dst), av, vn);
  }
}

/// Scaled GPR load helper: writes the loaded value from [b + ix*sc + disp] into GPR dst (0..15).
/// Marks jump-table target provenance when loading an 8-byte in-range entry with disp 0 from an audited xjtbl base.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xcb_ld_gpr_sc(XaiCfgMap c, auto st, int64_t idx, auto dst, auto b, auto ix, int64_t sc, auto disp, int64_t w, bool signed_p) {
  if (!al_truthy(xav_reg_ok_p(dst))) {
    return std::make_tuple(xct_viol(
      c,
      al_cat(xcb_where(c, idx), ": invalid destination GPR register in load (fail closed)")
    ), st, int64_t{3}, nullptr);
  } else {
    const auto jtlbl = [&]() -> AlVal {
      if ((sc == int64_t{8}) &&
        (w == int64_t{8}) &&
        (!signed_p) &&
        (ix >= int64_t{0}) &&
        al_equal(disp, int64_t{0}) &&
        al_truthy(xav_reg_ok_p(b)) &&
        al_truthy(xav_reg_ok_p(ix))) {
        return xcb_jtbl_load_lbl(c, st, al_narrow<int64_t>(b), al_narrow<int64_t>(ix));
      } else {
        return nullptr;
      }
    }();
    const auto [c2, av] = xcb_load_sc(c, st, b, ix, sc, disp, w, signed_p, idx);
    const auto st1 = xcb_bind_stack_ld_vn(c2, st, dst, b, ix, disp, w, av, xcb_fresh(idx));
    return std::make_tuple(c2, al_if(al_is_null(jtlbl), [&]() { return st1; }, [&]() { return xcb_mark_jtt(st1, al_narrow<int64_t>(dst), jtlbl); }), int64_t{0}, nullptr);
  }
}

/// Scaled XMM/YMM load helper: writes into regs[16+xdst] (xdst in 0..15); updates yh[xdst] on VEX.256 or preserves it on legacy SSE.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xcb_ld_xmm_sc(XaiCfgMap c, auto st, int64_t idx, auto xdst, auto b, auto ix, int64_t sc, auto disp, int64_t w, bool signed_p, bool vex256_p) {
  if (!al_truthy(xav_reg_ok_p(xdst))) {
    return std::make_tuple(xct_viol(
      c,
      al_cat(xcb_where(c, idx), ": invalid destination XMM register in load (fail closed)")
    ), st, int64_t{3}, nullptr);
  } else {
    const auto [c2, av] = xcb_load_sc(c, st, b, ix, sc, disp, w, signed_p, idx);
    const auto st1 = xcb_set_vn(st, al_fx_add(int64_t{16}, xdst), av, xcb_fresh(idx));
    return std::make_tuple(c2, al_if(vex256_p, [&]() { return xcb_set_yh(st1, al_narrow<int64_t>(xdst), av); }, [&]() { return st1; }), int64_t{0}, nullptr);
  }
}

/// Store helper (scale 1).
[[nodiscard]] AlVal xcb_st(XaiCfgMap c, auto st, int64_t idx, auto b, auto ix, auto disp, int64_t w, auto v) {
  return xcb_st_sc(c, st, idx, b, ix, int64_t{1}, disp, w, v);
}

/// Scaled store helper writing v to [b + ix*sc + disp].
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xcb_st_sc(XaiCfgMap c, auto st, int64_t idx, auto b, auto ix, int64_t sc, auto disp, int64_t w, auto v) {
  const auto [c2, st2] = xcb_store_sc(c, st, b, ix, sc, disp, w, v, idx);
  return std::make_tuple(c2, st2, int64_t{0}, nullptr);
}

/// GPR store helper (scale 1) validating the source register index before reading it.
[[nodiscard]] AlVal xcb_st_gpr(XaiCfgMap c, auto st, int64_t idx, auto b, auto ix, auto disp, int64_t w, auto src) {
  return xcb_st_gpr_sc(c, st, idx, b, ix, int64_t{1}, disp, w, src);
}

/// Scaled GPR store helper validating the source register index before reading it.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xcb_st_gpr_sc(XaiCfgMap c, auto st, int64_t idx, auto b, auto ix, int64_t sc, auto disp, int64_t w, auto src) {
  if (!al_truthy(xav_reg_ok_p(src))) {
    return std::make_tuple(xct_viol(
      c,
      al_cat(xcb_where(c, idx), ": invalid source register in store (fail closed)")
    ), xcb_drop_sv(st), int64_t{3}, nullptr);
  } else {
    return xcb_st_sc(c, st, idx, b, ix, sc, disp, w, xcb_reg(st, al_narrow<int64_t>(src)));
  }
}

/// XMM/YMM store helper (scale 1) validating the source vector register index before reading it.
[[nodiscard]] AlVal xcb_st_xmm(XaiCfgMap c, auto st, int64_t idx, auto b, auto ix, auto disp, int64_t w, auto xsrc) {
  return xcb_st_xmm_sc(c, st, idx, b, ix, int64_t{1}, disp, w, xsrc);
}

/// Scaled XMM/YMM store helper validating the source vector register index; 32-byte stores read full ymm (low + upper 128).
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xcb_st_xmm_sc(XaiCfgMap c, auto st, int64_t idx, auto b, auto ix, int64_t sc, auto disp, int64_t w, auto xsrc) {
  if (!al_truthy(xav_reg_ok_p(xsrc))) {
    return std::make_tuple(xct_viol(
      c,
      al_cat(xcb_where(c, idx), ": invalid source XMM register in store (fail closed)")
    ), xcb_drop_sv(st), int64_t{3}, nullptr);
  } else {
    return xcb_st_sc(
      c,
      st,
      idx,
      b,
      ix,
      sc,
      disp,
      w,
      al_if((w > int64_t{16}), [&]() { return xcb_ymm(st, al_narrow<int64_t>(xsrc)); }, [&]() { return xcb_reg(st, al_fx_add(int64_t{16}, xsrc)); })
    );
  }
}

/// Aligned 64-bit GPR store helper (`op 3`): forwards src's block-local value number (minting one if absent) only
/// when storing a pure public scalar to an active aligned private stack slot via a public base register.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xcb_st_reg(XaiCfgMap c, auto st, int64_t idx, auto b, auto disp, auto src) {
  if ((!al_truthy(xav_reg_ok_p(src))) ||
    (!al_truthy(xav_reg_ok_p(b))) ||
    (!al_truthy(xav_i32_ok_p(disp)))) {
    return std::make_tuple(xct_viol(
      c,
      al_cat(xcb_where(c, idx), ": invalid register or memory displacement out of x86-64 i32 range (fail closed)")
    ), xcb_drop_sv(st), int64_t{3}, nullptr);
  } else {
    const auto v = xcb_reg(st, al_narrow<int64_t>(src));
    const auto bv = xcb_reg(st, al_narrow<int64_t>(b));
    const auto so = xct_so(bv);
    const auto sp = xcb_sp(st);
    const auto off = al_if(al_is_null(so), [&]() { return nullptr; }, [&]() { return xcb_fx_add(so, disp); });
    const auto can_vn = ((!al_is_null(off)) &&
      (!al_truthy(xct_s(bv))) &&
      xcb_active_slot_p(sp, off) &&
      (!al_truthy(xct_s(v))) &&
      al_is_null(xct_rs(v)) &&
      al_is_null(xct_so(v)) &&
      (src >= int64_t{0}) &&
      (src < int64_t{16}));
    const auto vn0 = al_if(al_truthy(can_vn), [&]() { return xcb_vn(st, al_narrow<int64_t>(src)); }, [&]() { return nullptr; });
    const auto vn = al_if((al_truthy(can_vn) && al_is_null(vn0)), [&]() { return xcb_fresh(idx); }, [&]() { return vn0; });
    const auto st0 = al_if((al_truthy(can_vn) && al_is_null(vn0)), [&]() { return xcb_set_vn(st, al_narrow<int64_t>(src), v, vn); }, [&]() { return st; });
    const auto [c2, st2] = xcb_store_vn(c, st0, b, int64_t{-1}, disp, int64_t{8}, v, vn, idx);
    return std::make_tuple(c2, st2, int64_t{0}, nullptr);
  }
}

/// push/pop/push-imm (pushes validate caller-frame and 61-bit offset bounds; pops validate offset bounds and drop released slots).
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xcb_step_stack(XaiCfgMap c, auto st, auto ins, int64_t idx) {
  const auto op = al_nth(int64_t{0}, ins);
  const auto al = xav_list_len(ins);
  const auto sp = xcb_sp(st);
  if (al_is_null(sp)) {
    return std::make_tuple(xct_viol(c, al_cat(xcb_where(c, idx), ": untracked stack pointer (fail closed)")), st, int64_t{3}, nullptr);
  } else if ((op == int64_t{18}) || (op == int64_t{20})) {
    if (!(al == int64_t{2})) {
      return std::make_tuple(xct_viol(c, al_cat(xcb_where(c, idx), ": malformed push arity (fail closed)")), st, int64_t{3}, nullptr);
    } else if ((op == int64_t{18}) && (!(al_truthy(xav_reg_ok_p(al_nth(int64_t{1}, ins)))))) {
      return std::make_tuple(xct_viol(c, al_cat(xcb_where(c, idx), ": invalid register in push (fail closed)")), st, int64_t{3}, nullptr);
    } else if ((op == int64_t{20}) && (!(al_truthy(xav_i32_ok_p(al_nth(int64_t{1}, ins)))))) {
      return std::make_tuple(xct_viol(
        c,
        al_cat(xcb_where(c, idx), ": push immediate out of x86-64 i32 range (fail closed)")
      ), st, int64_t{3}, nullptr);
    } else {
      const auto nsp = xcb_fx_sub(sp, int64_t{8});
      if (al_is_null(nsp)) {
        return std::make_tuple(xct_viol(c, al_cat(xcb_where(c, idx), ": push stack offset underflow (fail closed)")), st, int64_t{3}, nullptr);
      } else {
        const auto v = al_if((op == int64_t{18}), [&]() { return xcb_reg(st, al_nth(int64_t{1}, ins)); }, [&]() { return xct_const(al_nth(int64_t{1}, ins)); });
        const auto st1 = xcb_set_sp(st, nsp);
        const auto serr = xcb_alloca_spill_err(c, nsp, int64_t{8});
        if (sp > int64_t{0}) {
          return std::make_tuple(xct_viol(
            c,
            al_cat(xcb_where(c, idx), ": store into the caller frame (unmodeled, fail closed)")
          ), xcb_drop_sv(st1), int64_t{0}, nullptr);
        } else if (!al_is_null(serr)) {
          return std::make_tuple(xct_viol(c, al_cat(xcb_where(c, idx), ": ", serr)), xcb_drop_sv(st1), int64_t{0}, nullptr);
        } else {
          return std::make_tuple(c, xcb_stack_store(st1, nsp, nsp, int64_t{8}, v), int64_t{0}, nullptr);
        }
      }
    }
  } else if (op == int64_t{19}) {
    const auto r = al_nth(int64_t{1}, ins);
    if ((!(al == int64_t{2})) || (!al_truthy(xav_reg_ok_p(r)))) {
      return std::make_tuple(xct_viol(c, al_cat(xcb_where(c, idx), ": invalid register in pop (fail closed)")), st, int64_t{3}, nullptr);
    } else if (r == int64_t{4}) {
      return std::make_tuple(xct_viol(c, al_cat(xcb_where(c, idx), ": pop rsp (unmodeled, fail closed)")), st, int64_t{3}, nullptr);
    } else {
      const auto nsp = xcb_fx_add(sp, int64_t{8});
      if (al_is_null(nsp)) {
        return std::make_tuple(xct_viol(c, al_cat(xcb_where(c, idx), ": pop stack offset overflow (fail closed)")), st, int64_t{3}, nullptr);
      } else {
        const auto v = xcb_slot(st, sp, sp);
        const auto serr = xcb_alloca_spill_err(c, sp, int64_t{8});
        if (!al_is_null(serr)) {
          return std::make_tuple(xct_viol(c, al_cat(xcb_where(c, idx), ": ", serr)), xcb_kill_below_sp(xcb_set(xcb_set_sp(st, nsp), r, xct_top()), nsp), int64_t{0}, nullptr);
        } else {
          return std::make_tuple(c, xcb_kill_below_sp(xcb_set(xcb_set_sp(st, nsp), r, v), nsp), int64_t{0}, nullptr);
        }
      }
    }
  } else {
    return std::make_tuple(xct_viol(
      c,
      al_cat(xcb_where(c, idx), ": unmodeled MIR opcode ", al_str(op), " (fail closed)")
    ), st, int64_t{3}, nullptr);
  }
}

/// Pseudo-register key under which a path tracks the last value it stored into thread-context word off: the
/// multi-value count and marker (216, 224) and the GC-scanned value slots (multi-value roots, extra arguments), or nil.
/// The key travels with the register map into callees (which read their extra arguments through it) and back with
/// their exit state (multi-value results), is rebased like any frame address, joins to top when paths disagree on
/// whether they wrote it, and is dropped at every runtime helper call.
[[nodiscard]] AlVal xcb_tc_key(int64_t off) {
  if ((off == int64_t{216}) || (off == int64_t{224}) || al_truthy(xct_tc_val_slot_p(off))) {
    return al_cat("tc", al_str(off));
  } else {
    return nullptr;
  }
}

/// Record a w=8 store of v to thread-context word off in the path-tracked pseudo registers.
[[nodiscard]] AlVal xcb_tc_path_store(auto st, int64_t off, auto v) {
  const auto k = xcb_tc_key(off);
  if (al_is_null(k)) {
    return st;
  } else {
    return std::vector<AlVal>{
      al_put(al_at_c<0>(st), k, v),
      al_at_c<1>(st),
      al_at_c<2>(st),
      al_at_c<3>(st),
    };
  }
}

/// Join a w-byte store of v at exact thread-context byte offset off into the flow-insensitive "gs" map. An aligned
/// 8-byte store joins v into its slot; any other store rewrites a slot only in part or with another lane's bytes, so
/// it joins just v's taint and region set (xct-span-rs) into every overlapped slot, never bits a reload would misread.
[[nodiscard]] XaiCfgMap xcb_tc_gs_store(XaiCfgMap c, int64_t off, int64_t w, auto v) {
  const auto d = [&]() -> AlVal {
    if (((off & int64_t{7}) == int64_t{0}) && (w == int64_t{8})) {
      return v;
    } else {
      return xct_mk(
        xct_s(v),
        int64_t{0},
        int64_t{0},
        nullptr,
        nullptr,
        xct_span_rs(xct_mem_rs(v), off),
        nullptr
      );
    }
  }();
  return xav_list_fold(
    [=](XaiCfgMap acc, int64_t s) -> XaiCfgMap {
      return al_put(acc, "gs", al_put(al_get(acc, "gs"), s, xct_join(al_get(al_get(acc, "gs"), s), d)));
    },
    c,
    xcb_span(off, w)
  );
}

/// True when a w-byte thread-context store at byte offset off overlaps the self-pointer word [0, 8), from which x86-64
/// code (`mov r, gs:[0]`) and the runtime read the TCB address back; no compiled code writes it.
[[nodiscard]] bool xct_tc_self_overlap_p(int64_t off, int64_t w) {
  return ((off < int64_t{8}) && (al_fx_add(off, w) > int64_t{0}));
}

/// TCB sink check of a w-byte store of v at exact thread-context offset tco (nil when unknown, which xcb-store also
/// treats as an unattributed store): no store may leave the 128 KiB block or overlap the self-pointer word; a stack
/// address may only be the 8-byte multi-value marker at word 224 (the one frame address compiled code stores in the
/// TCB: anywhere else a reload, or the runtime, would dereference it unseen); and a value that is secret or reaches
/// secret data (xct-reach-taint) is a sink unless it is an exact 8-byte value-slot write of a tagged fixnum or of a
/// public value, whose taint the slot keeps for every reader.
[[nodiscard]] XaiCfgMap xcb_tc_store_check(XaiCfgMap c, auto tco, int64_t w, auto v, std::string where) {
  const auto c0 = [&]() -> AlVal {
    if ((!al_is_null(tco)) && (!(al_truthy(xct_tc_in_block_p(tco, w))))) {
      return xct_viol(
        c,
        al_cat(where, ": store outside the 128 KiB thread-context block (fail closed)")
      );
    } else {
      return c;
    }
  }();
  const auto c1 = [&]() -> AlVal {
    if ((!al_is_null(tco)) && xct_tc_self_overlap_p(al_narrow<int64_t>(tco), w)) {
      return xct_viol(
        c0,
        al_cat(where, ": store overlapping the TCB self-pointer word [0, 8) (fail closed)")
      );
    } else {
      return c0;
    }
  }();
  const auto c2 = [&]() -> AlVal {
    if ((!al_is_null(xct_so(v))) && (!(al_equal(tco, int64_t{224}) && (w == int64_t{8})))) {
      return xct_viol(
        c1,
        al_cat(where, ": stack address stored into the thread control block outside the multi-value marker word 224")
      );
    } else {
      return c1;
    }
  }();
  const auto fix_ok = al_and(
    (!al_is_null(tco)),
    [&]() -> AlVal {
      return al_and(
        (w == int64_t{8}),
        [&]() -> AlVal {
          return al_or(
            xct_tc_fix_slot_p(tco, v),
            [&]() -> AlVal {
              return al_and(xct_tc_val_slot_p(tco), [&]() -> AlVal { return (!al_truthy(xct_s(v))); });
            }
          );
        }
      );
    }
  );
  if (al_truthy(xct_reach_taint(c2, v)) && (!al_truthy(fix_ok))) {
    return xct_viol(c2, al_cat(where, ": secret store into the thread control block"));
  } else {
    return c2;
  }
}

/// Path-tracked thread-context words after a w-byte store of v through a TCB pointer at exact offset tco (nil when
/// unknown): an aligned 8-byte store records v, any other store forgets every tracked word (a partial store joins only
/// into the flow-insensitive map), and a store that may overlap the self-pointer word (an unknown offset may) also
/// forgets "tcself", so a later `mov r, gs:[0]` fails closed.
[[nodiscard]] AlVal xcb_tc_store_path(auto st, auto tco, int64_t w, auto v) {
  if (al_is_null(tco) || xct_tc_self_overlap_p(al_narrow<int64_t>(tco), w)) {
    return xcb_drop_tc(st);
  } else if (((tco & int64_t{7}) == int64_t{0}) && (w == int64_t{8})) {
    return xcb_tc_path_store(st, al_narrow<int64_t>(tco), v);
  } else {
    return xcb_drop_tc_words(st);
  }
}

/// Load thread-context word off: the path-tracked value when this path (or a caller or callee on it) stored it and
/// the paths agree that it did, else the flow-insensitive "gs" map (xct-tc-load), which joins every store anywhere
/// (including stores later in execution order, on sibling paths, before a runtime helper call or in another frame),
/// so every word read from it, tracked or not, is widened (xct-tc-widen).
[[nodiscard]] std::tuple<AlVal, AlVal> xcb_tc_path_load(XaiCfgMap c, auto st, int64_t off, std::string where) {
  const auto k = xcb_tc_key(off);
  const auto v = al_if(al_is_null(k), [&]() { return nullptr; }, [&]() { return al_get(al_at_c<0>(st), k); });
  if ((!al_is_null(v)) && (!xct_top_like_p(v))) {
    return std::make_tuple(c, v);
  } else {
    const auto [c1, gv] = xct_tc_load(c, off, where);
    return std::make_tuple(c1, xct_tc_widen(gv));
  }
}

/// Flow-insensitive fallback value of a thread-context word: only v's taint and its region set as its bytes carry it
/// (xct-mem-rs: a frame address stored in another frame is never rebased, so it becomes unattributed). The word may
/// still hold whatever it held before any store the map joins, so every known bit (a value slot's fixnum tag too), the
/// range flag, non-negativity and object position is dropped, and no reload of it can prune a reachable branch.
[[nodiscard]] AlVal xct_tc_widen(auto v) {
  return xct_mk(xct_s(v), int64_t{0}, int64_t{0}, nullptr, nullptr, xct_mem_rs(v), nullptr);
}

/// Seed the entry function's extra-argument words into the entry state's path-tracked pseudo registers as well, so
/// its prologue reloads them exactly (the "gs" fallback is widened).
[[nodiscard]] AlVal xcb_seed_tc_args(auto st, std::vector<AlVal> avs, int64_t i, int64_t nreg) {
  if (al_list_empty(avs)) {
    return st;
  } else if (i < nreg) {
    return xcb_seed_tc_args(st, al_tail(avs), al_fx_add(i, int64_t{1}), nreg);
  } else {
    return xcb_seed_tc_args(
      xcb_tc_path_store(
        st,
        al_fx_add(int64_t{512}, al_fx_mul(int64_t{8}, al_fx_sub(i, nreg))),
        al_head(avs)
      ),
      al_tail(avs),
      al_fx_add(i, int64_t{1}),
      nreg
    );
  }
}

/// True when v carries no more information than fail-closed top (what a join with a path lacking the key yields).
[[nodiscard]] bool xct_top_like_p(auto v) {
  return (al_truthy(xct_s(v)) &&
    (xct_kz(v) == int64_t{0}) &&
    (xct_ko(v) == int64_t{0}) &&
    (!al_is_null(xct_rs(v))) &&
    al_has(xct_rs(v), "unk"));
}

/// Forget every path-tracked thread-context word, and the self-pointer flag "tcself" with them: the store that calls it
/// (through an unattributed pointer or a TCB pointer of unknown offset) may rewrite any of them, gs:[0] included.
[[nodiscard]] AlVal xcb_drop_tc(auto st) {
  return std::vector<AlVal>{
    xav_list_fold(
      [=](XctAmap acc, auto k) -> XctAmap {
        if (al_is_str(k) && al_truthy(xav_str_starts_with_p(k, "tc"))) {
          return al_del(acc, k);
        } else {
          return acc;
        }
      },
      al_at_c<0>(st),
      al_map_keys(al_at_c<0>(st))
    ),
    al_at_c<1>(st),
    al_at_c<2>(st),
    al_at_c<3>(st),
  };
}

/// Forget every path-tracked thread-context word but "tcself": a runtime helper (or a TCB store at a known offset
/// outside [0, 8)) may rewrite any word except the self-pointer word gs:[0].
[[nodiscard]] AlVal xcb_drop_tc_words(auto st) {
  const auto sv = al_get(al_at_c<0>(st), "tcself");
  const auto st2 = xcb_drop_tc(st);
  if (al_is_null(sv)) {
    return st2;
  } else {
    return std::vector<AlVal>{
      al_put(al_at_c<0>(st2), "tcself", sv),
      al_at_c<1>(st2),
      al_at_c<2>(st2),
      al_at_c<3>(st2),
    };
  }
}

/// GS (thread control block) and RIP-relative global accesses. Every `mov r, gs:[off]` (the self-pointer word
/// gs:[0] included) is a TCB load at exact offset off (xcb-tc-load-w); enforces x86-64 reg/i32/label encodability.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xcb_step_global(XaiCfgMap c, auto st, auto ins, int64_t idx) {
  const auto op = al_nth(int64_t{0}, ins);
  const auto al = xav_list_len(ins);
  if (op == int64_t{70}) {
    if ((!(al == int64_t{3})) ||
      (!(al_truthy(xav_reg_ok_p(al_nth(int64_t{1}, ins))))) ||
      (!(al_truthy(xav_i32_ok_p(al_nth(int64_t{2}, ins)))))) {
      return std::make_tuple(xct_viol(
        c,
        al_cat(xcb_where(c, idx), ": gs load operand out of x86-64 i32 range (fail closed)")
      ), st, int64_t{3}, nullptr);
    } else {
      const auto [c1, v] = xcb_tc_load_w(c, st, al_nth(int64_t{2}, ins), int64_t{8}, false, xcb_where(c, idx));
      return std::make_tuple(c1, xcb_set_vn(st, al_nth(int64_t{1}, ins), v, xcb_fresh(idx)), int64_t{0}, nullptr);
    }
  } else if ((op == int64_t{71}) || (op == int64_t{150})) {
    const auto off = al_nth(int64_t{1}, ins);
    const auto s2 = al_nth(int64_t{2}, ins);
    if ((!(al == int64_t{3})) ||
      (!al_truthy(xav_i32_ok_p(off))) ||
      al_truthy(((op == int64_t{71}) ? (!al_truthy(xav_reg_ok_p(s2))) : (!al_truthy(xav_i32_ok_p(s2)))))) {
      return std::make_tuple(xct_viol(
        c,
        al_cat(xcb_where(c, idx), ": gs store operand out of x86-64 i32 range (fail closed)")
      ), st, int64_t{3}, nullptr);
    } else {
      const auto v = al_if((op == int64_t{71}), [&]() { return xcb_reg(st, s2); }, [&]() { return xct_const(s2); });
      return std::make_tuple(xcb_tc_gs_store(
        xcb_tc_store_check(c, off, int64_t{8}, v, xcb_where(c, idx)),
        off,
        int64_t{8},
        v
      ), xcb_tc_store_path(st, off, int64_t{8}, v), int64_t{0}, nullptr);
    }
  } else if ((op == int64_t{15}) || (op == int64_t{16}) || (op == int64_t{180})) {
    if (!((al == int64_t{3}) &&
      al_truthy(xav_reg_ok_p(al_nth(int64_t{1}, ins))) &&
      al_truthy(xav_lbl_operand_ok_p(al_nth(int64_t{2}, ins))))) {
      return std::make_tuple(xct_viol(
        c,
        al_cat(xcb_where(c, idx), ": invalid x86-64 global operand in op ", al_str(op), " (fail closed)")
      ), st, int64_t{3}, nullptr);
    } else if (op == int64_t{15}) {
      const auto r = al_nth(int64_t{1}, ins);
      const auto lbl = al_nth(int64_t{2}, ins);
      const auto st1 = xcb_set_vn(st, r, xct_ptr_av(al_cat("g:", al_str(lbl)), "obj"), xcb_fresh(idx));
      return std::make_tuple(c, al_if(xcb_fn_has_jtbl_p(c, lbl), [&]() { return xcb_mark_jtb(st1, r, lbl); }, [&]() { return st1; }), int64_t{0}, nullptr);
    } else if (op == int64_t{16}) {
      return std::make_tuple(c, xcb_set_vn(
        st,
        al_nth(int64_t{1}, ins),
        xct_cell_load_av(c, al_nth(int64_t{2}, ins)),
        xcb_fresh(idx)
      ), int64_t{0}, nullptr);
    } else {
      const auto [s, fx] = xct_rg_read_loop(
        c,
        al_list(al_cat("g:", al_str(al_nth(int64_t{2}, ins)))),
        nullptr,
        nullptr,
        true
      );
      return std::make_tuple(c, xcb_set_vn(
        st,
        al_fx_add(al_nth(int64_t{1}, ins), int64_t{16}),
        xct_mk(s, int64_t{0}, int64_t{0}, nullptr, fx, xct_unk_rs(), nullptr),
        xcb_fresh(idx)
      ), int64_t{0}, nullptr);
    }
  } else if (!((al == int64_t{3}) &&
    al_truthy(xav_lbl_operand_ok_p(al_nth(int64_t{1}, ins))) &&
    al_truthy(xav_reg_ok_p(al_nth(int64_t{2}, ins))))) {
    return std::make_tuple(xct_viol(
      c,
      al_cat(xcb_where(c, idx), ": invalid x86-64 global operand in op ", al_str(op), " (fail closed)")
    ), st, int64_t{3}, nullptr);
  } else {
    return std::make_tuple(xct_rg_write_loop(
      c,
      al_list(al_cat("g:", al_str(al_nth(int64_t{1}, ins)))),
      nullptr,
      xct_store_taint(c, xcb_reg(st, al_nth(int64_t{2}, ins))),
      nullptr
    ), st, int64_t{0}, nullptr);
  }
}

/// Validate exact arity, 0..15 register bounds, and immediate ranges for every x86-64 SIMD register opcode.
[[nodiscard]] std::optional<std::string> xcb_simd_op_err(int64_t op, std::vector<AlVal> ins) {
  const auto al = xav_list_len(ins);
  const auto r1 = al_nth(int64_t{1}, ins);
  const auto r2 = al_nth(int64_t{2}, ins);
  const auto r3 = al_nth(int64_t{3}, ins);
  const auto ok = al_and(
    xav_reg_ok_p(r1),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        if (op == int64_t{220}) {
          return al_and(
            (al == int64_t{3}),
            [&]() -> AlVal {
              return al_and(fixnump(r2), [&]() -> AlVal { return ((r2 >= int64_t{0}) && (r2 <= int64_t{255})); });
            }
          );
        } else if (op == int64_t{226}) {
          return al_and(
            (al == int64_t{4}),
            [&]() -> AlVal {
              return al_and(
                xav_reg_ok_p(r2),
                [&]() -> AlVal {
                  return al_and(fixnump(r3), [&]() -> AlVal { return (r3 == int64_t{0}); });
                }
              );
            }
          );
        } else if (op == int64_t{258}) {
          return al_and(
            (al == int64_t{4}),
            [&]() -> AlVal {
              return al_and(
                xav_reg_ok_p(r2),
                [&]() -> AlVal {
                  return al_and(fixnump(r3), [&]() -> AlVal { return ((r3 == int64_t{0}) || (r3 == int64_t{1})); });
                }
              );
            }
          );
        } else if (op == int64_t{257}) {
          return al_and(
            (al == int64_t{5}),
            [&]() -> AlVal {
              return al_and(
                xav_reg_ok_p(r2),
                [&]() -> AlVal {
                  return al_and(
                    xav_reg_ok_p(r3),
                    [&]() -> AlVal {
                      return al_and(
                        fixnump(al_nth(int64_t{4}, ins)),
                        [&]() -> AlVal {
                          return ((al_nth(int64_t{4}, ins) == int64_t{0}) || (al_nth(int64_t{4}, ins) == int64_t{1}));
                        }
                      );
                    }
                  );
                }
              );
            }
          );
        } else if ((op == int64_t{112}) ||
          (op == int64_t{155}) ||
          (op == int64_t{157}) ||
          (op == int64_t{221}) ||
          (op == int64_t{223}) ||
          (op == int64_t{239}) ||
          (op == int64_t{253}) ||
          (op == int64_t{254}) ||
          (op == int64_t{255}) ||
          (op == int64_t{262}) ||
          (op == int64_t{265})) {
          return al_and(
            (al == int64_t{4}),
            [&]() -> AlVal {
              return al_and(
                xav_reg_ok_p(r2),
                [&]() -> AlVal {
                  return al_and(fixnump(r3), [&]() -> AlVal { return ((r3 >= int64_t{0}) && (r3 <= int64_t{255})); });
                }
              );
            }
          );
        } else if ((op == int64_t{110}) || (op == int64_t{125})) {
          return al_and(
            ((al == int64_t{4}) ||
              ((al == int64_t{5}) && al_equal(al_nth(int64_t{4}, ins), int64_t{0}))),
            [&]() -> AlVal {
              return al_and(xav_reg_ok_p(r2), [&]() -> AlVal { return xav_reg_ok_p(r3); });
            }
          );
        } else if (xcb_fma_p(op) || xcb_simd_three_p(op)) {
          return al_and(
            (al == int64_t{4}),
            [&]() -> AlVal {
              return al_and(xav_reg_ok_p(r2), [&]() -> AlVal { return xav_reg_ok_p(r3); });
            }
          );
        } else {
          return al_and((al == int64_t{3}), [&]() -> AlVal { return xav_reg_ok_p(r2); });
        }
      }();
    }
  );
  if (al_truthy(ok)) {
    return std::nullopt;
  } else {
    return al_cat("invalid x86-64 SIMD operand in op ", al_str(op), " (fail closed)");
  }
}

/// True when SIMD register opcode ins is a 128-bit VEX write (clears ymm[255:128] to zero).
[[nodiscard]] bool xcb_simd_vex128_p(int64_t op, std::vector<AlVal> ins) {
  return ((op == int64_t{112}) ||
    (op == int64_t{161}) ||
    (op == int64_t{162}) ||
    (op == int64_t{215}) ||
    (op == int64_t{216}) ||
    (op == int64_t{225}) ||
    (op == int64_t{226}) ||
    (op == int64_t{258}) ||
    (op == int64_t{259}) ||
    (((op == int64_t{110}) || (op == int64_t{125})) &&
      (xav_list_len(ins) == int64_t{5}) &&
      al_equal(al_nth(int64_t{4}, ins), int64_t{0})));
}

/// True when SIMD register opcode ins is a 256-bit VEX write (reads/writes full ymm).
[[nodiscard]] bool xcb_simd_vex256_p(int64_t op, std::vector<AlVal> ins) {
  return ((!(xcb_simd_vex128_p(op, ins))) &&
    (xcb_simd_three_p(op) ||
      al_truthy(xav_list_any_p(
        [=](int64_t x) -> bool {
          return (x == op);
        },
        al_list(
          int64_t{133},
          int64_t{164},
          int64_t{165},
          int64_t{166},
          int64_t{167},
          int64_t{173},
          int64_t{214},
          int64_t{253},
          int64_t{254},
          int64_t{255},
          int64_t{256},
          int64_t{265}
        )
      ))));
}

/// Read source abstract values of one validated x86-64 SIMD register op (reading full ymm for 256-bit VEX sources).
[[nodiscard]] std::vector<AlVal> xcb_simd_read(auto st, int64_t op, std::vector<AlVal> ins) {
  const auto x1 = al_nth(int64_t{1}, ins);
  const auto d = al_fx_add(int64_t{16}, al_nth(int64_t{1}, ins));
  const auto x2 = al_nth(int64_t{2}, ins);
  const auto v256 = xcb_simd_vex256_p(op, ins);
  if ((op == int64_t{79}) || (op == int64_t{259})) {
    return std::vector<AlVal>{xcb_reg(st, x2)};
  } else if (op == int64_t{132}) {
    return std::vector<AlVal>{xcb_ymm(st, x2)};
  } else if ((op == int64_t{80}) || (op == int64_t{84}) || (op == int64_t{93}) || (op == int64_t{260})) {
    return std::vector<AlVal>{xcb_reg(st, al_fx_add(int64_t{16}, x2))};
  } else if ((op == int64_t{112}) || (op == int64_t{258})) {
    return std::vector<AlVal>{al_if(((al_nth(int64_t{3}, ins) & int64_t{1}) == int64_t{0}), [&]() { return xcb_reg(st, al_fx_add(int64_t{16}, x2)); }, [&]() { return xcb_yh(st, x2); })};
  } else if (op == int64_t{92}) {
    return std::vector<AlVal>{xcb_reg(st, d), xcb_reg(st, x2)};
  } else if (op == int64_t{94}) {
    return std::vector<AlVal>{xcb_reg(st, al_fx_add(int64_t{16}, x2)), xcb_reg(st, d)};
  } else if ((op == int64_t{152}) ||
    (op == int64_t{133}) ||
    (op == int64_t{165}) ||
    (op == int64_t{166}) ||
    (op == int64_t{167}) ||
    (op == int64_t{173}) ||
    (op == int64_t{225}) ||
    (op == int64_t{226}) ||
    (op == int64_t{256})) {
    return std::vector<AlVal>{xcb_reg(st, al_fx_add(int64_t{16}, x2))};
  } else if ((op == int64_t{164}) ||
    (op == int64_t{214}) ||
    (op == int64_t{253}) ||
    (op == int64_t{254}) ||
    (op == int64_t{255}) ||
    (op == int64_t{265})) {
    return std::vector<AlVal>{xcb_ymm(st, x2)};
  } else if (op == int64_t{220}) {
    return std::vector<AlVal>{xcb_reg(st, d)};
  } else if (op == int64_t{257}) {
    return std::vector<AlVal>{
      xcb_ymm(st, x2),
      xcb_reg(st, al_fx_add(int64_t{16}, al_nth(int64_t{3}, ins))),
    };
  } else if (xcb_fma_p(op)) {
    if (al_truthy(v256)) {
      return std::vector<AlVal>{
        xcb_ymm(st, x1),
        xcb_ymm(st, x2),
        xcb_ymm(st, al_nth(int64_t{3}, ins)),
      };
    } else {
      return std::vector<AlVal>{
        xcb_reg(st, d),
        xcb_reg(st, al_fx_add(int64_t{16}, x2)),
        xcb_reg(st, al_fx_add(int64_t{16}, al_nth(int64_t{3}, ins))),
      };
    }
  } else if (xcb_simd_three_p(op)) {
    if (al_truthy(v256)) {
      return std::vector<AlVal>{xcb_ymm(st, x2), xcb_ymm(st, al_nth(int64_t{3}, ins))};
    } else {
      return std::vector<AlVal>{
        xcb_reg(st, al_fx_add(int64_t{16}, x2)),
        xcb_reg(st, al_fx_add(int64_t{16}, al_nth(int64_t{3}, ins))),
      };
    }
  } else if (op == int64_t{158}) {
    return std::vector<AlVal>{
      xcb_reg(st, d),
      xcb_reg(st, al_fx_add(int64_t{16}, x2)),
      xcb_reg(st, int64_t{16}),
    };
  } else {
    return std::vector<AlVal>{xcb_reg(st, d), xcb_reg(st, al_fx_add(int64_t{16}, x2))};
  }
}

/// Write destination state for one validated x86-64 SIMD register op, tracking ymm[255:128] upper-lane preservation:
/// legacy non-VEX SSE writes preserve yh[d], VEX.128 writes clear yh[d] to 0, and VEX.256 writes update both lanes.
[[nodiscard]] AlVal xcb_simd_write(auto st, int64_t op, std::vector<AlVal> ins, std::vector<AlVal> avs, auto r) {
  const auto x1 = al_nth(int64_t{1}, ins);
  const auto d = al_fx_add(int64_t{16}, al_nth(int64_t{1}, ins));
  if (op == int64_t{91}) {
    return xcb_set_flags(st, xct_s(r), nullptr);
  } else if ((op == int64_t{80}) || (op == int64_t{260})) {
    return xcb_set(st, x1, al_head(avs));
  } else if ((op == int64_t{84}) || (op == int64_t{93}) || (op == int64_t{132})) {
    return xcb_set(st, x1, r);
  } else if (op == int64_t{94}) {
    return xcb_set(st, d, xct_join(al_head(avs), al_nth(int64_t{1}, avs)));
  } else if ((op == int64_t{79}) || (op == int64_t{152})) {
    return xcb_set(st, d, al_head(avs));
  } else if (op == int64_t{259}) {
    return xcb_set_ymm(st, x1, al_head(avs), xct_const(int64_t{0}));
  } else if (op == int64_t{164}) {
    return xcb_set_ymm(
      st,
      x1,
      xcb_reg(st, al_fx_add(int64_t{16}, al_nth(int64_t{2}, ins))),
      xcb_yh(st, al_nth(int64_t{2}, ins))
    );
  } else if (op == int64_t{257}) {
    if (al_nth(int64_t{4}, ins) == int64_t{0}) {
      return xcb_set_ymm(
        st,
        x1,
        xcb_reg(st, al_fx_add(int64_t{16}, al_nth(int64_t{3}, ins))),
        xcb_yh(st, al_nth(int64_t{2}, ins))
      );
    } else {
      return xcb_set_ymm(
        st,
        x1,
        xcb_reg(st, al_fx_add(int64_t{16}, al_nth(int64_t{2}, ins))),
        xcb_reg(st, al_fx_add(int64_t{16}, al_nth(int64_t{3}, ins)))
      );
    }
  } else if ((op == int64_t{113}) && (al_nth(int64_t{2}, ins) == al_nth(int64_t{3}, ins))) {
    return xcb_set_ymm(st, x1, xct_const(int64_t{0}), xct_const(int64_t{0}));
  } else if (xcb_simd_vex128_p(op, ins)) {
    return xcb_set_ymm(st, x1, r, xct_const(int64_t{0}));
  } else if (xcb_simd_vex256_p(op, ins)) {
    return xcb_set_ymm(st, x1, r, r);
  } else {
    return xcb_set(st, d, r);
  }
}

/// SSE/AVX register forms: integer SIMD is data flow; floating-point arithmetic on secrets is a sink.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xcb_step_simd(XaiCfgMap c, auto st, auto ins, int64_t idx) {
  const auto op = al_nth(int64_t{0}, ins);
  const auto serr = xcb_simd_op_err(op, al_narrow<std::vector<AlVal>>(ins));
  if (!al_is_null(serr)) {
    return std::make_tuple(xct_viol(c, al_cat(xcb_where(c, idx), ": ", serr)), st, int64_t{3}, nullptr);
  } else {
    const auto fl = xcb_simd_float_p(op);
    const auto avs = xcb_simd_read(st, op, al_narrow<std::vector<AlVal>>(ins));
    const auto r = xct_data(avs);
    const auto c1 = [&]() -> AlVal {
      if (al_truthy(fl) && al_truthy(xct_s(r))) {
        return xct_viol(
          c,
          al_cat(xcb_where(c, idx), ": secret operand to floating-point MIR opcode ", al_str(op))
        );
      } else {
        return c;
      }
    }();
    return std::make_tuple(c1, xcb_simd_write(st, op, al_narrow<std::vector<AlVal>>(ins), avs, r), int64_t{0}, nullptr);
  }
}

/// Floating-point SIMD opcodes (variable latency on subnormals/division).
[[nodiscard]] bool xcb_simd_float_p(int64_t op) {
  return al_truthy(xav_list_any_p(
    [=](int64_t x) -> bool {
      return (x == op);
    },
    al_list(
      int64_t{86},
      int64_t{87},
      int64_t{88},
      int64_t{89},
      int64_t{90},
      int64_t{91},
      int64_t{92},
      int64_t{93},
      int64_t{99},
      int64_t{100},
      int64_t{108},
      int64_t{109},
      int64_t{110},
      int64_t{116},
      int64_t{117},
      int64_t{118},
      int64_t{119},
      int64_t{123},
      int64_t{124},
      int64_t{125},
      int64_t{161},
      int64_t{162},
      int64_t{167},
      int64_t{169},
      int64_t{170},
      int64_t{175},
      int64_t{176},
      int64_t{194},
      int64_t{198},
      int64_t{200},
      int64_t{201},
      int64_t{202},
      int64_t{203},
      int64_t{208},
      int64_t{209},
      int64_t{212},
      int64_t{213},
      int64_t{214},
      int64_t{215},
      int64_t{216},
      int64_t{223},
      int64_t{225},
      int64_t{226},
      int64_t{184},
      int64_t{185},
      int64_t{262}
    )
  ));
}

/// Fused multiply-add forms, which also read their destination.
[[nodiscard]] bool xcb_fma_p(int64_t op) {
  return al_truthy(xav_list_any_p(
    [=](int64_t x) -> bool {
      return (x == op);
    },
    al_list(
      int64_t{110},
      int64_t{125},
      int64_t{161},
      int64_t{162},
      int64_t{175},
      int64_t{176},
      int64_t{215},
      int64_t{216}
    )
  ));
}

/// Three-operand AVX forms (dst, src1, src2).
[[nodiscard]] bool xcb_simd_three_p(int64_t op) {
  return al_truthy(xav_list_any_p(
    [=](int64_t x) -> bool {
      return (x == op);
    },
    al_list(
      int64_t{108},
      int64_t{109},
      int64_t{110},
      int64_t{113},
      int64_t{123},
      int64_t{124},
      int64_t{125},
      int64_t{129},
      int64_t{130},
      int64_t{131},
      int64_t{161},
      int64_t{162},
      int64_t{172},
      int64_t{174},
      int64_t{175},
      int64_t{176},
      int64_t{212},
      int64_t{213},
      int64_t{249},
      int64_t{250},
      int64_t{251},
      int64_t{252},
      int64_t{257},
      int64_t{264}
    )
  ));
}

/// Modeled SIMD register opcodes.
[[nodiscard]] bool xcb_simd_op_p(int64_t op) {
  return (xcb_simd_float_p(op) ||
    xcb_simd_three_p(op) ||
    al_truthy(xav_list_any_p(
      [=](int64_t x) -> bool {
        return (x == op);
      },
      al_list(
        int64_t{79},
        int64_t{80},
        int64_t{82},
        int64_t{83},
        int64_t{84},
        int64_t{85},
        int64_t{94},
        int64_t{101},
        int64_t{102},
        int64_t{112},
        int64_t{132},
        int64_t{133},
        int64_t{152},
        int64_t{153},
        int64_t{154},
        int64_t{155},
        int64_t{156},
        int64_t{157},
        int64_t{158},
        int64_t{159},
        int64_t{160},
        int64_t{164},
        int64_t{165},
        int64_t{166},
        int64_t{168},
        int64_t{173},
        int64_t{179},
        int64_t{181},
        int64_t{192},
        int64_t{193},
        int64_t{195},
        int64_t{199},
        int64_t{204},
        int64_t{205},
        int64_t{206},
        int64_t{217},
        int64_t{218},
        int64_t{219},
        int64_t{220},
        int64_t{221},
        int64_t{222},
        int64_t{224},
        int64_t{239},
        int64_t{240},
        int64_t{241},
        int64_t{242},
        int64_t{253},
        int64_t{254},
        int64_t{255},
        int64_t{256},
        int64_t{258},
        int64_t{259},
        int64_t{260},
        int64_t{265}
      )
    )));
}

/// Argument registers of the runtime helper ABI (rdi, rsi, rdx, rcx, r8, r9).
[[nodiscard]] std::vector<AlVal> xcb_arg_avs(auto st) {
  return std::vector<AlVal>{
    xcb_reg(st, int64_t{7}),
    xcb_reg(st, int64_t{6}),
    xcb_reg(st, int64_t{2}),
    xcb_reg(st, int64_t{1}),
    xcb_reg(st, int64_t{8}),
    xcb_reg(st, int64_t{9}),
  };
}

/// Set every register whose bit is in mask (offset by base: 0 GPR, 16 XMM/YMM) to fail-closed top.
[[nodiscard]] AlVal xcb_clobber(auto st, int64_t mask, int64_t base, int64_t r) {
  if (r >= int64_t{16}) {
    return st;
  } else if ((al_shr(mask, r) & int64_t{1}) == int64_t{1}) {
    const auto st1 = xcb_set(st, al_fx_add(base, r), xct_top());
    return xcb_clobber(
      al_if((base == int64_t{16}), [&]() { return xcb_set_yh(st1, r, xct_top()); }, [&]() { return st1; }),
      mask,
      base,
      al_fx_add(r, int64_t{1})
    );
  } else {
    return xcb_clobber(st, mask, base, al_fx_add(r, int64_t{1}));
  }
}

/// Check that every `gs:` TLS word read by `rt_x64_wr_slow` (gs:[65488/65496/320/40/56]) is public.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xcb_wr_slow_tc_check(XaiCfgMap c, auto st, std::vector<AlVal> offs, std::string where, bool sec) {
  if (al_list_empty(offs)) {
    return std::make_tuple(c, sec);
  } else {
    const auto [c1, v] = xcb_tc_load_w(c, st, al_head(offs), int64_t{8}, false, where);
    const auto s = (!al_is_null(xct_s(v)));
    const auto c2 = [&]() -> AlVal {
      if (al_truthy(s)) {
        return xct_viol(
          c1,
          al_cat(where, ": secret thread-context word gs:[", al_str(al_head(offs)), "] read by rt_x64_wr_slow")
        );
      } else {
        return c1;
      }
    }();
    return xcb_wr_slow_tc_check(c2, st, al_tail(offs), where, (sec || al_truthy(s)));
  }
}

/// True when dereferencing `[r10+0]` (and when bit 2 of the header is set, `[r10-8]` refcount and `[r10+([r10]>>8)]`
/// freeze-memo word) on region `id` at object offset 0 may observe secret data or a forged header. Only three cases
/// pass: (1) a field-tracked region whose `fld[0]` is public with bit 2 provably 0 (so `-8` and `+(hdr>>8)` are
/// never reached), (2) an unmodified runtime metadata container (`str`/`i64vec`/`sbuf` with clean `dhdr` and public
/// metadata: nursery objects keep header bit 2 clear and exit before `[r10-8]`, while LOS/xf-leaf slabs store public
/// runtime-owned metadata at `-8` and `+(hdr>>8)`), or (3) immutable `.rodata` `"const"`. All other regions (including
/// `"unk"`, `"tcb"`, dirty-header containers, and unverified `"obj"`/`"hp@..."`) fail closed.
// local
[[nodiscard]] bool xcb_wr_slow_id_sec(XaiCfgMap c, std::string id) {
  const auto fv = xct_fld_load(c, al_list(id), int64_t{0}, int64_t{8});
  if (!al_is_null(fv)) {
    return (!((!al_truthy(xct_s(fv))) && (!((xct_kz(fv) & int64_t{4}) == int64_t{0}))));
  } else if (al_equal(id, "const")) {
    return false;
  } else {
    const auto r = xct_rg_get(c, id);
    const auto dm = al_get(c, "dhdr");
    if (al_truthy(xct_meta_kind_p(al_at_c<3>(r))) &&
      (!(al_truthy(al_get(c, "unkwr")))) &&
      (!(al_truthy(al_get(c, "unkdhdr")))) &&
      (!((!al_is_null(dm)) && al_has(dm, id)))) {
      return (!al_is_null(al_at_c<0>(r)));
    } else {
      return true;
    }
  }
}

/// Model the shared x86-64 out-of-line slow half `rt_x64_wr_slow(r10=obj) -> r10=0|1` of `rt_w1d_vec_writable`:
/// requires public attributed `r10` at object offset 0, public TLS words gs:[65488/65496/320/40/56], and a verified
/// public header (failing closed on unattributed `r10`, payload offsets, dirty headers, or unproven bit-2 slab reads at
/// `[r10-8]` and `[r10+([r10]>>8)]`), writing `r10` to public `{0, 1}` and clobbering only `r11` and `RFLAGS`.
/// Relies on the runtime header bit-2 gate (unmodified nursery headers keep bit 2 clear and never reach `[r10-8]`) and
/// on the Level B heap-metadata-integrity boundary: object headers, slab refcounts, and freeze-memo words are written
/// only by the runtime, and bounds-checked stores cannot reach them (the same assumption as Level A / AArch64 `meta0`).
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xcb_rt_wr_slow(XaiCfgMap c, auto st, int64_t idx) {
  const auto where = xcb_where(c, idx);
  const auto obj = xcb_reg(st, int64_t{10});
  const auto c1 = xct_need_pub(c, obj, "object pointer in r10 passed to rt_x64_wr_slow", where);
  const auto c2 = [&]() -> AlVal {
    if (al_is_null(xct_so(obj))) {
      return c1;
    } else {
      return xct_viol(
        c1,
        al_cat(where, ": stack address in r10 passed to rt_x64_wr_slow (fail closed)")
      );
    }
  }();
  const auto [c3, tc_sec] = xcb_wr_slow_tc_check(
    c2,
    st,
    std::vector<AlVal>{
      int64_t{65488},
      int64_t{65496},
      int64_t{320},
      int64_t{40},
      int64_t{56},
    },
    where,
    false
  );
  const auto hdr_sec = al_or(
    (!(al_equal(xct_po(obj), int64_t{0}))),
    [&]() -> AlVal {
      return xav_list_any_p(
        [=](std::string id) -> bool {
          return xcb_wr_slow_id_sec(c3, id);
        },
        xct_base_ids(obj)
      );
    }
  );
  const auto c4 = [&]() -> AlVal {
    if (al_truthy(hdr_sec)) {
      return xct_viol(
        c3,
        al_cat(where, ": secret or unverified object header/slab read in r10 passed to rt_x64_wr_slow")
      );
    } else {
      return c3;
    }
  }();
  const auto sec = al_or(
    (!al_is_null(xct_s(obj))),
    [&]() -> AlVal {
      return al_or(tc_sec, [&]() -> AlVal { return hdr_sec; });
    }
  );
  const auto r10_out = xct_mk(sec, int64_t{65534}, int64_t{0}, true, true, nullptr, nullptr);
  const auto r11_out = xct_mk(sec, int64_t{0}, int64_t{0}, nullptr, nullptr, xct_mem_rs(obj), nullptr);
  const auto st1 = xcb_set(xcb_set(st, int64_t{10}, r10_out), int64_t{11}, r11_out);
  return std::make_tuple(c4, xcb_set_flags(st1, sec, nullptr));
}

/// Apply an audited runtime helper call: (values c st-after-or-nil). Unaudited helpers always fail closed at
/// Level B (no blind whitelist), whatever the apparent register taint.
[[nodiscard]] std::tuple<AlVal, AlVal> xcb_rt_call(XaiCfgMap c, auto st, std::string name, int64_t idx) {
  if (al_equal(name, "rt_x64_wr_slow")) {
    return xcb_rt_wr_slow(c, st, idx);
  } else {
    const auto where = xcb_where(c, idx);
    const auto c0 = xcb_rt_self_check(c, st, name, idx);
    const auto base_args = xcb_arg_avs(st);
    const auto site = al_cat(al_get(c, "fn"), "@", al_str(idx));
    const auto [c1, args] = [&]() -> std::tuple<AlVal, AlVal> {
      const auto nex = xcb_rt_extra_arg_n(name, "x64");
      if (nex > int64_t{0}) {
        return xcb_rt_load_extra(c0, st, int64_t{0}, nex, where, base_args);
      } else {
        return std::make_tuple(c0, base_args);
      }
    }();
    const auto [c2, r, handled] = xct_rt_apply(c1, name, args, site, where);
    if (!al_truthy(handled)) {
      return std::make_tuple(xct_viol(
        c2,
        al_cat(where, ": call to unaudited runtime helper ", name, " (fail closed)")
      ), nullptr);
    } else if (al_is_null(r)) {
      return std::make_tuple(c2, nullptr);
    } else {
      const auto [gset0, gclr, xset, xclr] = xav_call_clobber_masks(name, al_get(c, "rt"), AlMap{});
      const auto kind = xct_rt_kind(name);
      const auto gset = al_if((al_equal(kind, "unbox") || al_equal(kind, "box")), [&]() { return (gset0 | int64_t{4038}); }, [&]() { return gset0; });
      const auto st2 = xcb_clobber(
        xcb_clobber(xcb_drop_tc_words(st), gset, int64_t{0}, int64_t{0}),
        xset,
        int64_t{16},
        int64_t{0}
      );
      const auto [c3, st3] = xcb_rt_unk_write(c2, st2, name, args, where);
      const auto [c4, st4, r4] = xcb_rt_consume(c3, st3, name, args, r, site, where);
      return std::make_tuple(c4, xcb_drop_sv(
        xcb_kill_below_sp(
          xcb_set_flags(xcb_set(st4, int64_t{0}, r4), true, nullptr),
          xcb_sp(st4)
        )
      ));
    }
  }
}

/// x86-64 runtime helpers read the TCB address back from the self-pointer word gs:[0] for every indexed thread-context
/// access (GC root scans included), so a helper called after a store that may have overwritten that word ("tcself"
/// gone, xcb-tc-self-av) fails closed: it would read and write thread state at an address the model never sees.
[[nodiscard]] XaiCfgMap xcb_rt_self_check(XaiCfgMap c, auto st, std::string name, int64_t idx) {
  const auto sv = al_get(al_at_c<0>(st), "tcself");
  if ((!al_is_null(sv)) && (!xct_top_like_p(sv))) {
    return c;
  } else {
    return xct_viol(
      c,
      al_cat(xcb_where(c, idx), ": runtime helper ", name, " called after a store that may have overwritten the TCB self-pointer gs:[0] (fail closed)")
    );
  }
}

/// Value a runtime helper writes through its first argument (an element set, a strbuf push, an in-place vector
/// transform or the in-place `strbuf-to-str` retag), or nil when it writes nothing through it.
[[nodiscard]] AlVal xcb_rt_write_av(std::string name, std::vector<AlVal> args) {
  const auto kind = xct_rt_kind(name);
  if (al_equal(kind, "vset")) {
    return xct_arg(args, int64_t{2});
  } else if (al_equal(kind, "sbpush")) {
    return xct_arg(args, int64_t{1});
  } else if (al_truthy(xav_str_starts_with_p(name, "rt_fbip_")) &&
    (al_equal(kind, "vntt") ||
      al_equal(kind, "vpqmul") ||
      al_equal(kind, "vecc") ||
      al_equal(kind, "sbstr") ||
      al_equal(kind, "sbpush-str") ||
      al_equal(kind, "sbpush-slice") ||
      al_equal(kind, "argon2-fill") ||
      al_equal(kind, "sslot-seal-into") ||
      al_equal(kind, "sslot-open-into") ||
      al_equal(kind, "sslot-quic-seal") ||
      al_equal(kind, "sslot-quic-open"))) {
    return xct_sec();
  } else {
    return nullptr;
  }
}

/// A runtime helper that writes through its first argument (xcb-rt-write-av) writes through a TCB pointer or an
/// unattributed pointer when that argument may be one: (values c st). A TCB pointer makes it a TCB store at an unknown
/// offset (the sink check), and since the helper picks that offset (an index past the block reaches a stack slot or
/// any object) also an unattributed store: every region's field slots are dropped and its bits joined (the "unk"
/// region write) and every stack slot and TCB word ("tcself" included) widened (xcb-unk-store). An unattributed
/// pointer may alias any stack slot or TCB word as a store through it would (xcb-unk-store).
[[nodiscard]] std::tuple<AlVal, AlVal> xcb_rt_unk_write(XaiCfgMap c, auto st, std::string name, std::vector<AlVal> args, std::string where) {
  const auto v = xcb_rt_write_av(name, args);
  const auto a0 = xct_arg(args, int64_t{0});
  if (al_is_null(v)) {
    return std::make_tuple(c, st);
  } else if (al_truthy(xca_tc_p(a0))) {
    const auto c1 = xcb_tc_store_check(c, nullptr, int64_t{8}, v, where);
    return xcb_unk_store(
      xct_rg_write_loop(c1, al_list("unk"), nullptr, xct_store_taint(c1, v), nullptr),
      st,
      v
    );
  } else if (al_truthy(xav_list_any_p(
    [=](std::string id) -> bool {
      return al_equal(id, "unk");
    },
    xct_base_ids(a0)
  ))) {
    return xcb_unk_store(c, st, v);
  } else {
    return std::make_tuple(c, st);
  }
}

/// After `rt_fbip_strbuf_to_str` consumed its builder's block in place (xct-rt-sbstr): (values c st r). The block is
/// now the result string plus a tail the allocator may hand out again (and a collection may move or reuse it), so every
/// pointer into the builder's regions this frame still holds is retired (xcb-dangle), and so is every one a field slot
/// holds (xcb-dangle-fld: an object any frame reaches), the regions join "sbfree" so each caller retires its own frame's
/// pointers too (xcb-user-call), and the result is the fresh string region alone. A builder that may be unattributed
/// fails closed. Every other helper returns st and r unchanged.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xcb_rt_consume(XaiCfgMap c, auto st, std::string name, std::vector<AlVal> args, auto r, std::string site, std::string where) {
  if (!(al_equal(name, "rt_fbip_strbuf_to_str"))) {
    return std::make_tuple(c, st, r);
  } else {
    const auto all = xct_base_ids(xct_arg(args, int64_t{0}));
    const auto ids = xav_list_fold(
      [=](std::vector<AlVal> acc, std::string id) -> std::vector<AlVal> {
        if (al_equal(id, "unk") || al_equal(id, "tcb")) {
          return acc;
        } else {
          return al_cons(id, acc);
        }
      },
      nullptr,
      all
    );
    const auto rs = xav_list_fold(
      [=](auto acc, std::string id) -> AlVal {
        if (al_truthy(xav_list_any_p(
          [=](std::string d) -> bool {
            return al_equal(d, id);
          },
          ids
        ))) {
          return acc;
        } else {
          return al_put(acc, id, true);
        }
      },
      al_put(AlMap{}, site, true),
      al_map_keys(xct_rs(r))
    );
    return std::make_tuple(xcb_dangle_fld(
      [&]() -> AlVal {
        if (al_truthy(xav_list_any_p(
          [=](std::string id) -> bool {
            return al_equal(id, "unk");
          },
          all
        ))) {
          return xct_viol(
            c,
            al_cat(where, ": ", name, " consumes a builder of unattributed region (fail closed)")
          );
        } else {
          return c;
        }
      }(),
      ids
    ), xcb_sbfree_add(xcb_dangle(st, ids), ids), xct_with_rs(r, rs, nullptr));
  }
}

/// Retire every pointer into regions ids that st holds (registers, path-tracked TCB words and frame slots): it gains
/// the unattributed region, so a load through it reads secret and a store through it may reach anything.
[[nodiscard]] AlVal xcb_dangle(auto st, XaiStrList ids) {
  if (al_is_null(ids)) {
    return st;
  } else {
    return std::vector<AlVal>{
      xcb_dangle_map(al_at_c<0>(st), ids),
      al_at_c<1>(st),
      xcb_dangle_map(al_at_c<2>(st), ids),
      al_at_c<3>(st),
    };
  }
}

/// Retire every pointer into regions ids that a live field slot holds (xcb-dangle-map over each tracked object of
/// c["fld"]: rt_alloc, inline bump and entry struct objects), bumping "sver" when a slot changes so the rounds rerun
/// every load that read it. The slots are flow-insensitive, so loads before the consumption see the retired value too.
[[nodiscard]] XaiCfgMap xcb_dangle_fld(XaiCfgMap c, XaiStrList ids) {
  if (al_is_null(ids)) {
    return c;
  } else {
    return xav_list_fold(
      [=](XaiCfgMap acc, std::string id) -> XaiCfgMap {
        if (!(al_truthy(xct_fld_live_p(acc, id)))) {
          return acc;
        } else {
          const auto m = al_get(al_get(acc, "fld"), id);
          const auto m2 = xcb_dangle_map(m, ids);
          if (al_equal(xcb_ser_map(m), xcb_ser_map(m2))) {
            return acc;
          } else {
            return al_put(al_put(acc, "fld", al_put(al_get(acc, "fld"), id, m2)), "sver", al_fx_add(al_map_get_or(acc, "sver", int64_t{0}), int64_t{1}));
          }
        }
      },
      c,
      al_map_keys(al_get(c, "fld"))
    );
  }
}

/// xcb-dangle over one register or slot map ("sbfree" itself is kept); "unk" among ids matches every pointer.
[[nodiscard]] XctAmap xcb_dangle_map(XctAmap m, XaiStrList ids) {
  return xav_list_fold(
    [=](XctAmap acc, auto k) -> XctAmap {
      const auto v = al_get(m, k);
      if ((!(al_equal(k, "sbfree"))) &&
        (!al_is_null(xct_rs(v))) &&
        al_truthy(xav_list_any_p(
          [=](std::string id) -> bool {
            return (al_equal(id, "unk") || al_has(xct_rs(v), id));
          },
          ids
        ))) {
        return al_put(acc, k, xct_with_rs(v, xct_rs_add_unk(xct_rs(v)), xct_so(v)));
      } else {
        return acc;
      }
    },
    m,
    al_map_keys(m)
  );
}

/// Empty "sbfree" set (regions whose blocks this activation consumed): the dummy region "-" keeps it a pointer-like
/// region set, so a join is the union.
[[nodiscard]] AlVal xcb_sbfree0() {
  return xct_mk(
    nullptr,
    int64_t{0},
    int64_t{0},
    nullptr,
    nullptr,
    al_put(AlMap{}, "-", true),
    nullptr
  );
}

/// The regions of st's "sbfree" set, "-" excluded.
[[nodiscard]] XaiStrList xcb_sbfree_ids(auto st) {
  const auto v = al_get(al_at_c<0>(st), "sbfree");
  if (al_is_null(v)) {
    return nullptr;
  } else {
    return xav_list_fold(
      [=](std::vector<AlVal> acc, std::string id) -> std::vector<AlVal> {
        if (al_equal(id, "-")) {
          return acc;
        } else {
          return al_cons(id, acc);
        }
      },
      nullptr,
      al_map_keys(xct_rs(v))
    );
  }
}

/// Add regions ids to st's "sbfree" set.
[[nodiscard]] AlVal xcb_sbfree_add(auto st, XaiStrList ids) {
  if (al_is_null(ids)) {
    return st;
  } else {
    const auto v = al_map_get_or(al_at_c<0>(st), "sbfree", xcb_sbfree0());
    return std::vector<AlVal>{
      al_put(al_at_c<0>(st), "sbfree", xct_with_rs(
        v,
        xav_list_fold(
          [=](auto acc, std::string id) -> AlVal {
            return al_put(acc, id, true);
          },
          xct_rs(v),
          ids
        ),
        nullptr
      )),
      al_at_c<1>(st),
      al_at_c<2>(st),
      al_at_c<3>(st),
    };
  }
}

/// Safe 61-bit fixnum sum a + b, returning nil if either operand is not a fixnum or the sum overflows/underflows.
[[nodiscard]] std::optional<int64_t> xcb_fx_add(auto a, auto b) {
  if ((!al_truthy(fixnump(a))) || (!al_truthy(fixnump(b)))) {
    return std::nullopt;
  } else if (b >= int64_t{0}) {
    if (a <= al_fx_sub(int64_t{1152921504606846975LL}, b)) {
      return al_fx_add(a, b);
    } else {
      return std::nullopt;
    }
  } else {
    if (a >= al_fx_sub(int64_t{-1152921504606846976LL}, b)) {
      return al_fx_add(a, b);
    } else {
      return std::nullopt;
    }
  }
}

/// Safe 61-bit fixnum difference a - b, returning nil if either operand is not a fixnum or the result overflows/underflows.
[[nodiscard]] std::optional<int64_t> xcb_fx_sub(auto a, auto b) {
  if ((!al_truthy(fixnump(a))) || (!al_truthy(fixnump(b)))) {
    return std::nullopt;
  } else if (b >= int64_t{0}) {
    if (a >= al_fx_add(int64_t{-1152921504606846976LL}, b)) {
      return al_fx_sub(a, b);
    } else {
      return std::nullopt;
    }
  } else {
    if (a <= al_fx_add(int64_t{1152921504606846975LL}, b)) {
      return al_fx_sub(a, b);
    } else {
      return std::nullopt;
    }
  }
}

/// Rebase stack-offset pointers in a register map by delta (-entry-off into a callee frame, or +entry-off back to the
/// caller); pointers whose rebased offset overflows 61-bit fixnums or falls below floor become unattributed.
[[nodiscard]] XctAmap xcb_rebase(XctAmap m, auto delta, auto floor) {
  return xav_list_fold(
    [=](XctAmap acc, auto k) -> XctAmap {
      const auto v = al_get(m, k);
      const auto so = xct_so(v);
      if (al_is_null(so)) {
        return al_put(acc, k, v);
      } else {
        const auto nso = xcb_fx_add(so, delta);
        if (al_is_null(nso) || ((!al_is_null(floor)) && (nso < floor))) {
          return al_put(acc, k, xct_with_rs(v, xct_rs_add_unk(xct_rs(v)), nullptr));
        } else {
          return al_put(acc, k, xct_with_rs(v, xct_rs(v), nso));
        }
      }
    },
    AlMap{},
    al_map_keys(m)
  );
}

/// Call a module MIR function (direct call or tail jump) from state st with the callee entry stack pointer at caller
/// offset entry-off: (values c caller-state-after-or-nil). The stack pointer register key is the context's "spreg"
/// (rsp = 4 on x86-64, sp = 31 on AArch64); x86-64 also propagates relative entry rsp mod 16 into the callee key.
/// The callee starts with an empty "sbfree" set; the builders it consumed (xcb-rt-consume) retire the pointers to
/// them in this frame's slots (its registers come back retired) and join this activation's set.
[[nodiscard]] std::tuple<AlVal, AlVal> xcb_user_call(XaiCfgMap c, auto st, std::string lbl, int64_t entry_off, bool tail_p, int64_t idx) {
  const auto neg_off = xcb_fx_sub(int64_t{0}, entry_off);
  if (al_is_null(neg_off)) {
    return std::make_tuple(xct_viol(c, al_cat(xcb_where(c, idx), ": call stack offset overflow (fail closed)")), nullptr);
  } else {
    const auto spk = al_map_get_or(c, "spreg", int64_t{4});
    const auto sp = xct_so(xcb_reg(st, spk));
    const auto st_live = xcb_kill_below_sp(st, sp);
    const auto cregs = xcb_rebase(al_at_c<0>(st), neg_off, nullptr);
    const auto cst = std::vector<AlVal>{
      al_put(al_put(cregs, spk, xct_mk(nullptr, int64_t{0}, int64_t{0}, nullptr, nullptr, nullptr, int64_t{0})), "sbfree", xcb_sbfree0()),
      std::vector<AlVal>{true, nullptr, nullptr},
      AlMap{},
      AlMap{},
    };
    const auto cmod = [&]() -> AlVal {
      if (al_equal(al_get(c, "arch"), "a64")) {
        return nullptr;
      } else {
        const auto m = al_get(c, "spmod");
        if (al_is_null(m)) {
          return nullptr;
        } else {
          return (al_fx_add(m, (entry_off & int64_t{15})) & int64_t{15});
        }
      }
    }();
    const auto [c2, ex] = xcb_call_fn(c, lbl, cst, cmod);
    if (al_is_null(ex)) {
      return std::make_tuple(c2, nullptr);
    } else {
      const auto back = xcb_rebase(
        al_at_c<0>(ex),
        entry_off,
        al_if(tail_p, [&]() { return nullptr; }, [&]() { return sp; })
      );
      const auto regs = al_put(al_if(tail_p, [&]() { return back; }, [&]() { return al_put(back, spk, xcb_reg(st, spk)); }), "sbfree", al_map_get_or(al_at_c<0>(st), "sbfree", xcb_sbfree0()));
      const auto fr = xcb_sbfree_ids(ex);
      return std::make_tuple(c2, xcb_after_call(
        c2,
        xcb_sbfree_add(
          std::vector<AlVal>{
            regs,
            std::vector<AlVal>{true, nullptr, nullptr},
            xcb_dangle_map(al_at_c<2>(st_live), fr),
            AlMap{},
          },
          fr
        )
      ));
    }
  }
}

/// Caller slots after a module call: once any store went through an unattributed pointer ("unkwr"), a callee may have
/// overwritten any caller slot, so each is joined with what xcb-unk-store joins into the storing frame: no known bits,
/// secret taint once such a store was secret ("unkst"), the unattributed region once one stored a pointer ("unkptr").
[[nodiscard]] AlVal xcb_after_call(XaiCfgMap c, auto st) {
  if (al_truthy(al_get(c, "unkwr")) || al_truthy(al_get(c, "unkst"))) {
    return xcb_taint_slots(
      st,
      xcb_cur_sp(c, st),
      xct_mk(
        al_get(c, "unkst"),
        int64_t{0},
        int64_t{0},
        nullptr,
        nullptr,
        al_if(al_truthy(al_get(c, "unkptr")), [&]() { return xct_unk_rs(); }, [&]() { return nullptr; }),
        nullptr
      )
    );
  } else {
    return st;
  }
}

/// Record a function exit state (ret or tail transfer).
[[nodiscard]] XaiCfgMap xcb_add_exit(XaiCfgMap c, auto st) {
  if (al_is_null(st)) {
    return c;
  } else {
    const auto old = al_get(c, "exit");
    const auto nv = xcb_join(old, st, al_narrow<int64_t>(al_map_get_or(c, "spreg", int64_t{4})));
    if ((!al_is_null(old)) && al_equal(xcb_ser(old), xcb_ser(nv))) {
      return c;
    } else {
      return al_put(al_put(c, "exit", nv), "chg", true);
    }
  }
}

/// True when a branch stays inside the current function, not when it targets a module function entry.
[[nodiscard]] bool xcb_local_tgt_p(XaiCfgMap c, auto tgt) {
  return (al_has(al_get(c, "lmap"), tgt) && (!(al_is_str(tgt) && al_has(al_get(c, "mfns"), tgt))));
}

/// A runtime target must be external, not shadowed by a function entry or textual label in the dump.
[[nodiscard]] bool xcb_rt_target_p(XaiCfgMap c, std::string tgt) {
  return (al_truthy(xav_str_starts_with_p(tgt, "rt_")) &&
    (!(al_has(al_get(c, "mfns"), tgt))) &&
    (!(al_has(al_get(c, "lmap"), tgt))) &&
    (!(al_has(al_get(c, "mlbls"), tgt))));
}

/// The relaxed frame rule is exclusive to external traps audited as non-returning.
[[nodiscard]] bool xcb_rt_abort_tgt_p(XaiCfgMap c, std::string tgt) {
  return (xcb_rt_target_p(c, tgt) && al_equal(xct_rt_kind(tgt), "abort"));
}

/// Direct call (9): module function, audited runtime helper, or fail closed.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xcb_step_call(XaiCfgMap c, auto st, auto ins, int64_t idx) {
  const auto al = xav_list_len(ins);
  const auto tgt = al_nth(int64_t{1}, ins);
  const auto sp = xcb_sp(st);
  const auto eoff = al_if(al_is_null(sp), [&]() { return nullptr; }, [&]() { return xcb_fx_sub(sp, int64_t{8}); });
  if (!((al == int64_t{2}) && al_is_str(tgt))) {
    return std::make_tuple(xct_viol(c, al_cat(xcb_where(c, idx), ": invalid call target operand (fail closed)")), st, int64_t{3}, nullptr);
  } else if (al_is_null(sp)) {
    return std::make_tuple(xct_viol(c, al_cat(xcb_where(c, idx), ": call with untracked stack pointer")), st, int64_t{3}, nullptr);
  } else if (sp > int64_t{0}) {
    return std::make_tuple(xct_viol(
      c,
      al_cat(xcb_where(c, idx), ": call with stack pointer above entry frame (fail closed)")
    ), st, int64_t{3}, nullptr);
  } else if (al_is_null(eoff)) {
    return std::make_tuple(xct_viol(c, al_cat(xcb_where(c, idx), ": call stack offset underflow (fail closed)")), st, int64_t{3}, nullptr);
  } else if (al_is_str(tgt) && al_has(al_get(c, "mfns"), tgt)) {
    const auto [c2, st2] = xcb_user_call(c, st, tgt, eoff, false, idx);
    if (al_is_null(st2)) {
      return std::make_tuple(c2, st, int64_t{3}, nullptr);
    } else {
      return std::make_tuple(c2, st2, int64_t{0}, nullptr);
    }
  } else if (al_is_str(tgt) && xcb_rt_target_p(c, tgt)) {
    const auto [c2, st2] = xcb_rt_call(c, st, tgt, idx);
    if (al_is_null(st2)) {
      return std::make_tuple(c2, st, int64_t{3}, nullptr);
    } else {
      return std::make_tuple(c2, st2, int64_t{0}, nullptr);
    }
  } else if (al_is_str(tgt) &&
    al_truthy(al_get(c, "rt-mode")) &&
    (al_equal(tgt, "getenv") || al_equal(tgt, "getauxval"))) {
    const auto [c2, st2] = xcb_rt_ext_call(c, st, tgt, idx, nullptr);
    if (al_is_null(st2)) {
      return std::make_tuple(c2, st, int64_t{3}, nullptr);
    } else {
      return std::make_tuple(c2, st2, int64_t{0}, nullptr);
    }
  } else {
    return std::make_tuple(xct_viol(
      c,
      al_cat(xcb_where(c, idx), ": call to unknown target ", al_str(tgt), " (fail closed)")
    ), st, int64_t{3}, nullptr);
  }
}

/// Tail transfer to an external label (jmp/jcc to "xfn_N" or "rt_x"): the callee's exit is this function's exit.
/// Returning transfers require a public balanced stack pointer (sp == 0, matching ret); noreturn abort traps permit
/// an active private frame (sp <= 0) while still rejecting an untracked, secret, or above-entry stack pointer.
[[nodiscard]] AlVal xcb_tail(XaiCfgMap c, auto st, std::string tgt, int64_t idx) {
  const auto spv = xcb_reg(st, int64_t{4});
  const auto sp = xct_so(spv);
  const auto mfn_p = al_has(al_get(c, "mfns"), tgt);
  const auto abort_p = xcb_rt_abort_tgt_p(c, tgt);
  if (al_equal(tgt, "rt_x64_wr_slow")) {
    return xct_viol(
      c,
      al_cat(xcb_where(c, idx), ": forbidden tail jump to call-only runtime leaf rt_x64_wr_slow (fail closed)")
    );
  } else if (al_is_null(sp) || al_truthy(xct_s(spv))) {
    return xct_viol(
      c,
      al_cat(xcb_where(c, idx), ": tail transfer with untracked or secret stack pointer (fail closed)")
    );
  } else if (sp > int64_t{0}) {
    return xct_viol(
      c,
      al_cat(xcb_where(c, idx), ": tail transfer with stack pointer above entry frame (fail closed)")
    );
  } else if ((!al_truthy(abort_p)) && (!(sp == int64_t{0}))) {
    return xct_viol(
      c,
      al_cat(xcb_where(c, idx), ": tail transfer with unbalanced stack pointer (fail closed)")
    );
  } else if (al_truthy(mfn_p)) {
    const auto [c2, ex] = xcb_user_call(c, st, tgt, sp, true, idx);
    return xcb_add_exit(c2, ex);
  } else if (xcb_rt_target_p(c, tgt)) {
    const auto [c2, st2] = xcb_rt_call(c, st, tgt, idx);
    return xcb_add_exit(c2, st2);
  } else {
    return xct_viol(
      c,
      al_cat(xcb_where(c, idx), ": jump to unknown target ", al_str(tgt), " (fail closed)")
    );
  }
}

/// True when the instructions from i form a declassified result-selection tail: constant/stack moves, frame
/// teardown and a ret (following local jumps), with no data-dependent memory access or call (depth-bounded).
[[nodiscard]] bool xcb_pure_tail_p(XaiCfgMap c, int64_t i, int64_t n) {
  const auto iv = al_get(c, "iv");
  const auto ins = al_if((i < al_len(iv)), [&]() { return al_at(iv, i); }, [&]() { return nullptr; });
  const auto op = al_if(al_is_null(ins), [&]() { return int64_t{-1}; }, [&]() { return al_nth(int64_t{0}, ins); });
  if (al_is_null(ins) || (n > int64_t{32}) || (xav_list_len(ins) < int64_t{1})) {
    return false;
  } else if (op == int64_t{21}) {
    return true;
  } else if ((op == int64_t{0}) ||
    (op == int64_t{4}) ||
    (op == int64_t{1}) ||
    (op == int64_t{16}) ||
    (op == int64_t{150}) ||
    (op == int64_t{19})) {
    return xcb_pure_tail_p(c, al_fx_add(i, int64_t{1}), al_fx_add(n, int64_t{1}));
  } else if ((op == int64_t{2}) &&
    (xav_list_len(ins) == int64_t{4}) &&
    (al_equal(al_nth(int64_t{2}, ins), int64_t{5}) ||
      al_equal(al_nth(int64_t{2}, ins), int64_t{4}))) {
    return xcb_pure_tail_p(c, al_fx_add(i, int64_t{1}), al_fx_add(n, int64_t{1}));
  } else if (((op == int64_t{7}) || (op == int64_t{8})) &&
    (xav_list_len(ins) == int64_t{2}) &&
    xcb_local_tgt_p(c, al_nth(int64_t{1}, ins))) {
    return xcb_pure_tail_p(
      c,
      al_narrow<int64_t>(al_get(al_get(c, "lmap"), al_nth(int64_t{1}, ins))),
      al_fx_add(n, int64_t{1})
    );
  } else {
    return false;
  }
}

/// Conditional jump: decided conditions prune an edge; an undecided secret condition is a sink unless the function
/// result is declassified and both successors are pure result-selection tails. Enforces canonical condition codes.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xcb_step_jcc(XaiCfgMap c, auto st, auto ins, int64_t idx) {
  if (!((xav_list_len(ins) == int64_t{3}) &&
    xcb_cc_ok_p(al_nth(int64_t{1}, ins)) &&
    al_truthy(xav_lbl_operand_ok_p(al_nth(int64_t{2}, ins))))) {
    return std::make_tuple(xct_viol(
      c,
      al_cat(xcb_where(c, idx), ": invalid x86-64 jcc condition code or operand (fail closed)")
    ), st, int64_t{3}, nullptr);
  } else {
    const auto fl = xcb_flags(st);
    const auto dec = xcb_decide(al_nth(int64_t{1}, ins), al_at_c<1>(fl));
    const auto tgt = al_nth(int64_t{2}, ins);
    const auto local = xcb_local_tgt_p(c, tgt);
    const auto sel = al_and(
      local,
      [&]() -> AlVal {
        return al_and(
          xct_declass_p(c, al_get(c, "fnname")),
          [&]() -> AlVal {
            return (xcb_pure_tail_p(c, al_narrow<int64_t>(al_get(al_get(c, "lmap"), tgt)), int64_t{0}) &&
              xcb_pure_tail_p(c, al_fx_add(idx, int64_t{1}), int64_t{0}));
          }
        );
      }
    );
    const auto cc = xcb_cc(al_nth(int64_t{1}, ins));
    const auto pub_o = (al_is_pair(al_at_c<1>(fl)) &&
      al_equal(al_head(al_at_c<1>(fl)), "pub-o") &&
      (al_equal(cc, "o") || al_equal(cc, "no")));
    const auto c1 = [&]() -> AlVal {
      if ((dec < int64_t{0}) &&
        al_truthy(al_at_c<0>(fl)) &&
        (!al_truthy(pub_o)) &&
        (!al_truthy(sel))) {
        return xct_viol(
          c,
          al_cat(xcb_where(c, idx), ": jcc ", al_str(al_nth(int64_t{1}, ins)), " on secret RFLAGS (secret branch)")
        );
      } else {
        return c;
      }
    }();
    return xcb_jcc_out(c, c1, xcb_edge_states(st, xcb_sp(st), cc, fl), ins, idx, dec, tgt, local);
  }
}

/// Tighten exclusive unsigned upper bound (slot 12) on registers/slots holding the compared VN when an unsigned
/// compare edge proves `0 <=u x < u`, or a signed compare edge proves `x <s u` on an already non-negative `x`.
[[nodiscard]] AlVal xcb_uub_refine(auto st, auto sp, auto fl, std::string cc, bool taken_p) {
  const auto x = al_at_c<2>(fl);
  const auto k = xcb_flags_k(fl);
  const auto uns_u = [&]() -> AlVal {
    if (al_truthy(al_at_c<0>(fl)) || (!al_is_pair(x)) || al_is_null(k)) {
      return nullptr;
    } else if ((!taken_p) && al_equal(cc, "ae")) {
      return k;
    } else if ((!taken_p) && al_equal(cc, "a")) {
      return al_fx_add(k, int64_t{1});
    } else if (taken_p && al_equal(cc, "b")) {
      return k;
    } else if (taken_p && al_equal(cc, "be")) {
      return al_fx_add(k, int64_t{1});
    } else {
      return nullptr;
    }
  }();
  const auto sgn_u = [&]() -> AlVal {
    if ((!al_is_null(uns_u)) || al_truthy(al_at_c<0>(fl)) || (!al_is_pair(x)) || al_is_null(k)) {
      return nullptr;
    } else if ((!taken_p) && al_equal(cc, "ge")) {
      return k;
    } else if ((!taken_p) && al_equal(cc, "g")) {
      return al_fx_add(k, int64_t{1});
    } else if (taken_p && al_equal(cc, "l")) {
      return k;
    } else if (taken_p && al_equal(cc, "le")) {
      return al_fx_add(k, int64_t{1});
    } else {
      return nullptr;
    }
  }();
  const auto u = al_if((!al_is_null(uns_u)), [&]() { return uns_u; }, [&]() { return sgn_u; });
  const auto need_nn = al_is_null(uns_u);
  if (al_is_null(u) || (u <= int64_t{0})) {
    return st;
  } else {
    return xcb_vn_map(
      st,
      sp,
      al_head(x),
      [=](auto v) -> AlVal {
        if ((!al_truthy(xct_s(v))) &&
          al_truthy(xct_scalar_p(v)) &&
          ((!al_truthy(need_nn)) || al_truthy(xct_nn(v)))) {
          const auto old = xct_uub(v);
          return al_put(xct_with_nn(v), int64_t{12}, al_if((al_is_int(old) && (old < u)), [&]() { return old; }, [&]() { return u; }));
        } else {
          return v;
        }
      }
    );
  }
}

/// (fallthrough-state . taken-state) of a conditional branch on canonical cc: unsigned non-negativity and upper-bound
/// facts on the edge where x <u n or x <=u n holds plus signed upper bounds (`xcb-ub-refine`) where x < K or x <= K holds.
[[nodiscard]] AlVal xcb_edge_states(auto st, auto sp, std::string cc, auto fl) {
  const auto sg = ((!al_truthy(al_at_c<0>(fl))) &&
    al_is_pair(al_at_c<2>(fl)) &&
    al_equal(al_tail(al_at_c<2>(fl)), "sgn"));
  return al_cons(xcb_uub_refine(
    xcb_ub_refine(
      xcb_fall_facts(
        al_if((al_truthy(sg) && al_equal(cc, "s")), [&]() { return xcb_sgn_refine(st, sp, al_head(al_at_c<2>(fl))); }, [&]() { return st; }),
        sp,
        (al_equal(cc, "ae") || al_equal(cc, "a")),
        fl
      ),
      sp,
      fl,
      (al_equal(cc, "ge") || al_equal(cc, "g"))
    ),
    sp,
    fl,
    cc,
    false
  ), xcb_uub_refine(
    xcb_ub_refine(
      xcb_fall_facts(
        al_if((al_truthy(sg) && al_equal(cc, "ns")), [&]() { return xcb_sgn_refine(st, sp, al_head(al_at_c<2>(fl))); }, [&]() { return st; }),
        sp,
        (al_equal(cc, "b") || al_equal(cc, "be")),
        fl
      ),
      sp,
      fl,
      (al_equal(cc, "l") || al_equal(cc, "le"))
    ),
    sp,
    fl,
    cc,
    true
  ));
}

/// Compare right-operand bound recorded in the flags: 2 for a public non-negative fixnum scalar, t for a public
/// non-negative scalar, else nil.
[[nodiscard]] AlVal xcb_bnd(auto b) {
  if (al_truthy(xct_s(b)) || (!al_is_null(xct_rs(b))) || (!al_is_null(xct_so(b)))) {
    return nullptr;
  } else if (al_truthy(xct_nn(b)) && al_truthy(xct_fx(b))) {
    return int64_t{2};
  } else if (al_truthy(xct_nn(b))) {
    return true;
  } else {
    return nullptr;
  }
}

/// Refinement of an edge on which the last public compare x <u n or x <=u n holds (holds-p): x is non-negative when
/// n is, and when n is a non-negative fixnum every scalar register or active pure-public slot holding x's VN is too.
[[nodiscard]] AlVal xcb_fall_facts(auto st, auto sp, bool holds_p, auto fl) {
  const auto x = al_at_c<2>(fl);
  if ((!al_truthy(al_at_c<0>(fl))) &&
    al_is_pair(x) &&
    (al_eq(al_tail(x), true) || al_equal(al_tail(x), int64_t{2})) &&
    holds_p) {
    const auto st1 = std::vector<AlVal>{
      al_at_c<0>(st),
      al_at_c<1>(st),
      al_at_c<2>(st),
      al_put(al_at_c<3>(st), al_cat("nn", al_head(x)), true),
    };
    if (al_equal(al_tail(x), int64_t{2})) {
      return xcb_vn_map(
        st1,
        sp,
        al_head(x),
        [=](auto v) -> AlVal {
          return xct_with_nn(al_put(v, int64_t{4}, true));
        }
      );
    } else {
      return st1;
    }
  } else {
    return st;
  }
}

/// Control result of a conditional jump given its decision and its (fallthrough . taken) edge states.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xcb_jcc_out(XaiCfgMap c0, XaiCfgMap c1, auto sts, [[maybe_unused]] auto ins, int64_t idx, int64_t dec, auto tgt, auto local) {
  const auto c = c0;
  const auto st = al_head(sts);
  if (dec == int64_t{0}) {
    return std::make_tuple(c1, st, int64_t{0}, nullptr);
  } else if (al_truthy(local) && (dec == int64_t{1})) {
    return std::make_tuple(c1, al_tail(sts), int64_t{2}, al_get(al_get(c, "lmap"), tgt));
  } else if (al_truthy(local)) {
    return std::make_tuple(xcb_propagate(c1, al_narrow<int64_t>(al_get(al_get(c, "lmap"), tgt)), al_tail(sts)), st, int64_t{0}, nullptr);
  } else if (al_is_str(tgt)) {
    const auto c2 = xcb_tail(c1, al_tail(sts), al_narrow<std::string>(tgt), idx);
    return std::make_tuple(c2, st, ((dec == int64_t{1}) ? int64_t{3} : int64_t{0}), nullptr);
  } else {
    return std::make_tuple(xct_viol(c1, al_cat(xcb_where(c, idx), ": jcc to unknown label ", al_str(tgt))), st, int64_t{3}, nullptr);
  }
}

/// Resolve a list of jump-table target labels to local instruction indices ('bad when any target is unresolved).
[[nodiscard]] AlVal xcb_jtbl_resolve(XaiCfgMap c, std::vector<AlVal> tgts) {
  return xav_list_fold(
    [=](auto acc, auto tg) -> AlVal {
      const auto k = [&]() -> AlVal {
        if (al_is_int(tg)) {
          return tg;
        } else if (al_is_str(tg) && al_has(al_get(c, "lmap"), tg)) {
          return tg;
        } else if (al_is_str(tg) &&
          (al_len(tg) > int64_t{0}) &&
          al_truthy(xav_all_digits_p(tg, int64_t{0}, al_len(tg)))) {
          return xcb_digits(al_narrow<std::string>(tg), int64_t{0}, int64_t{0});
        } else {
          return nullptr;
        }
      }();
      if (al_eq(acc, al_sym("bad")) || al_is_null(k) || (!(al_has(al_get(c, "lmap"), k)))) {
        return al_sym("bad");
      } else {
        return al_cons(al_get(al_get(c, "lmap"), k), acc);
      }
    },
    nullptr,
    tgts
  );
}

/// Jump-table targets (local label names, numeric labels or digit strings) of the current function as instruction
/// indices ('bad when any is unresolved).
[[nodiscard]] AlVal xcb_jtbl_idxs(XaiCfgMap c) {
  const auto tgts = xav_list_fold(
    [=](std::vector<AlVal> acc, auto jt) -> std::vector<AlVal> {
      return xav_append_fast(
        al_if(al_is_pair(jt), [&]() { return al_tail(jt); }, [&]() { return nullptr; }),
        acc
      );
    },
    nullptr,
    al_get(c, "jtbls")
  );
  return xcb_jtbl_resolve(c, tgts);
}

/// Instruction indices of the specific jump table tlbl of the current function, or nil/'bad when absent or unresolved.
[[nodiscard]] AlVal xcb_jtbl_idxs_for(XaiCfgMap c, std::string tlbl) {
  const auto tgts = xav_list_fold(
    [=](std::vector<AlVal> acc, auto jt) -> std::vector<AlVal> {
      if (al_is_pair(jt) && al_equal(al_head(jt), tlbl)) {
        return xav_append_fast(al_tail(jt), acc);
      } else {
        return acc;
      }
    },
    nullptr,
    al_get(c, "jtbls")
  );
  if (al_is_null(tgts)) {
    return nullptr;
  } else {
    return xcb_jtbl_resolve(c, tgts);
  }
}

/// Unconditional and indirect control transfers (jmp, jmp-r, call-r, ret). Indirect jmp (op 60) requires the target
/// GPR (0..15) to hold a value loaded from an audited jump table of this function.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xcb_step_jmp(XaiCfgMap c, auto st, auto ins, int64_t idx) {
  const auto op = al_nth(int64_t{0}, ins);
  const auto al = xav_list_len(ins);
  if (op == int64_t{21}) {
    if (!(al == int64_t{1})) {
      return std::make_tuple(xct_viol(c, al_cat(xcb_where(c, idx), ": malformed ret arity (fail closed)")), st, int64_t{3}, nullptr);
    } else if ((!al_is_null(xcb_sp(st))) && (xcb_sp(st) == int64_t{0})) {
      return std::make_tuple(xcb_add_exit(c, st), st, int64_t{3}, nullptr);
    } else {
      return std::make_tuple(xct_viol(
        c,
        al_cat(xcb_where(c, idx), ": ret with unbalanced or untracked stack (fail closed)")
      ), st, int64_t{3}, nullptr);
    }
  } else if ((op == int64_t{7}) || (op == int64_t{8})) {
    if (!((al == int64_t{2}) && al_truthy(xav_lbl_operand_ok_p(al_nth(int64_t{1}, ins))))) {
      return std::make_tuple(xct_viol(c, al_cat(xcb_where(c, idx), ": invalid jump target operand (fail closed)")), st, int64_t{3}, nullptr);
    } else if (xcb_local_tgt_p(c, al_nth(int64_t{1}, ins))) {
      return std::make_tuple(c, st, int64_t{2}, al_get(al_get(c, "lmap"), al_nth(int64_t{1}, ins)));
    } else if ((op == int64_t{7}) && al_is_str(al_nth(int64_t{1}, ins))) {
      return std::make_tuple(xcb_tail(c, st, al_nth(int64_t{1}, ins), idx), st, int64_t{3}, nullptr);
    } else {
      return std::make_tuple(xct_viol(
        c,
        al_cat(xcb_where(c, idx), ": jump to unknown target ", al_str(al_nth(int64_t{1}, ins)), " (fail closed)")
      ), st, int64_t{3}, nullptr);
    }
  } else if (op == int64_t{59}) {
    if (!((al == int64_t{2}) && al_truthy(xav_reg_ok_p(al_nth(int64_t{1}, ins))))) {
      return std::make_tuple(xct_viol(
        c,
        al_cat(xcb_where(c, idx), ": invalid target register in indirect call (fail closed)")
      ), st, int64_t{3}, nullptr);
    } else {
      return std::make_tuple(xct_viol(
        c,
        al_cat(xcb_where(c, idx), (al_truthy(xct_s(xcb_reg(st, al_nth(int64_t{1}, ins)))) ? ": indirect call on secret target register" : ": indirect call (unaudited control transfer, fail closed)"))
      ), st, int64_t{3}, nullptr);
    }
  } else if (op == int64_t{60}) {
    if (!((al == int64_t{2}) && al_truthy(xav_reg_ok_p(al_nth(int64_t{1}, ins))))) {
      return std::make_tuple(xct_viol(
        c,
        al_cat(xcb_where(c, idx), ": invalid target register in indirect jmp (fail closed)")
      ), st, int64_t{3}, nullptr);
    } else if (al_truthy(xct_s(xcb_reg(st, al_nth(int64_t{1}, ins))))) {
      return std::make_tuple(xct_viol(c, al_cat(xcb_where(c, idx), ": indirect jmp on secret target register")), st, int64_t{3}, nullptr);
    } else {
      const auto tlbl = xcb_jtt_of(st, al_nth(int64_t{1}, ins));
      const auto js = [&]() -> AlVal {
        if (al_is_null(tlbl) ||
          al_truthy(al_get(c, "unkwr")) ||
          al_has(al_get(c, "store"), al_cat("g:", tlbl))) {
          return nullptr;
        } else {
          return xcb_jtbl_idxs_for(c, tlbl);
        }
      }();
      if (al_eq(js, al_sym("bad")) || al_is_null(js)) {
        return std::make_tuple(xct_viol(
          c,
          al_cat(xcb_where(c, idx), ": indirect jmp without audited jump table (fail closed)")
        ), st, int64_t{3}, nullptr);
      } else {
        return std::make_tuple(xav_list_fold(
          [=](XaiCfgMap acc, int64_t j) -> XaiCfgMap {
            return xcb_propagate(acc, j, st);
          },
          c,
          js
        ), st, int64_t{3}, nullptr);
      }
    }
  } else {
    return std::make_tuple(xct_viol(c, al_cat(xcb_where(c, idx), ": malformed jump")), st, int64_t{3}, nullptr);
  }
}

/// rsp-relative ALU forms (sub/add rsp, imm32; and rsp, -8/-16 using tracked entry rsp mod 16, fail closed on unknown/overflow).
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xcb_step_rsp(XaiCfgMap c, auto st, auto ins, int64_t idx) {
  const auto op = al_nth(int64_t{0}, ins);
  const auto sp = xcb_sp(st);
  const auto k = al_nth(int64_t{2}, ins);
  if (!(xav_list_len(ins) == int64_t{3})) {
    return std::make_tuple(xct_viol(c, al_cat(xcb_where(c, idx), ": malformed rsp arithmetic arity (fail closed)")), st, int64_t{3}, nullptr);
  } else if (al_is_null(sp)) {
    return std::make_tuple(xct_viol(c, al_cat(xcb_where(c, idx), ": untracked stack pointer (fail closed)")), st, int64_t{3}, nullptr);
  } else if (!al_truthy(xav_i32_ok_p(k))) {
    return std::make_tuple(xct_viol(
      c,
      al_cat(xcb_where(c, idx), ": unmodeled rsp arithmetic: immediate out of x86-64 i32 range (fail closed)")
    ), st, int64_t{3}, nullptr);
  } else if ((op == int64_t{12}) || (op == int64_t{11})) {
    const auto nsp = al_if((op == int64_t{12}), [&]() { return xcb_fx_sub(sp, k); }, [&]() { return xcb_fx_add(sp, k); });
    if (al_is_null(nsp)) {
      return std::make_tuple(xct_viol(c, al_cat(xcb_where(c, idx), ": rsp arithmetic offset overflow (fail closed)")), st, int64_t{3}, nullptr);
    } else {
      return std::make_tuple(c, xcb_set_flags(xcb_set_sp(st, nsp), nullptr, nullptr), int64_t{0}, nullptr);
    }
  } else if ((op == int64_t{31}) && ((k == int64_t{-16}) || (k == int64_t{-8}))) {
    const auto m = al_get(c, "spmod");
    if (al_is_null(m)) {
      return std::make_tuple(xct_viol(
        c,
        al_cat(xcb_where(c, idx), ": rsp alignment mask with unknown entry rsp mod 16 (fail closed)")
      ), st, int64_t{3}, nullptr);
    } else {
      const auto adj = (al_fx_add(m, (sp & int64_t{15})) & al_fx_sub(int64_t{0}, al_fx_add(k, int64_t{1})));
      const auto nsp = xcb_fx_sub(sp, adj);
      if (al_is_null(nsp)) {
        return std::make_tuple(xct_viol(c, al_cat(xcb_where(c, idx), ": rsp alignment offset underflow (fail closed)")), st, int64_t{3}, nullptr);
      } else {
        return std::make_tuple(c, xcb_set_flags(xcb_set_sp(st, nsp), nullptr, nullptr), int64_t{0}, nullptr);
      }
    }
  } else {
    return std::make_tuple(xct_viol(c, al_cat(xcb_where(c, idx), ": unmodeled rsp arithmetic (fail closed)")), st, int64_t{3}, nullptr);
  }
}

/// Dispatch one MIR instruction: (values c st ctl tgt) with ctl 0 fallthrough, 1 conditional edge to tgt plus
/// fallthrough, 2 jump to tgt, 3 stop. Unmodeled opcodes fail closed.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xcb_step(XaiCfgMap c, auto st, auto ins, int64_t idx) {
  const auto op = al_if((xav_list_len(ins) >= int64_t{1}), [&]() { return al_head(ins); }, [&]() { return nullptr; });
  if (!al_truthy(fixnump(op))) {
    return std::make_tuple(xct_viol(c, al_cat(xcb_where(c, idx), ": malformed or non-numeric MIR opcode")), st, int64_t{3}, nullptr);
  } else if (op == int64_t{0}) {
    return std::make_tuple(c, st, int64_t{0}, nullptr);
  } else if (((op == int64_t{11}) || (op == int64_t{12}) || (op == int64_t{31})) &&
    al_equal(al_nth(int64_t{1}, ins), int64_t{4})) {
    return xcb_step_rsp(c, st, ins, idx);
  } else if (al_truthy(xav_list_any_p(
    [=](int64_t x) -> bool {
      return (x == op);
    },
    al_list(
      int64_t{11},
      int64_t{12},
      int64_t{23},
      int64_t{24},
      int64_t{25},
      int64_t{26},
      int64_t{27},
      int64_t{31},
      int64_t{32},
      int64_t{33},
      int64_t{37},
      int64_t{266}
    )
  ))) {
    return xcb_step_alu(c, st, ins, idx);
  } else if ((op == int64_t{34}) || (op == int64_t{35}) || (op == int64_t{36})) {
    return xcb_step_shift_k(c, st, ins, idx);
  } else if ((op == int64_t{57}) || (op == int64_t{58}) || (op == int64_t{67})) {
    return xcb_step_shift_cl(c, st, ins, idx);
  } else if ((op == int64_t{10}) ||
    (op == int64_t{22}) ||
    (op == int64_t{13}) ||
    (op == int64_t{28}) ||
    (op == int64_t{263})) {
    return xcb_step_cmp(c, st, ins, idx);
  } else if ((op == int64_t{29}) || (op == int64_t{30}) || (op == int64_t{76}) || (op == int64_t{140})) {
    return xcb_step_flag_use(c, st, ins, idx);
  } else if (al_truthy(xav_list_any_p(
    [=](int64_t x) -> bool {
      return (x == op);
    },
    al_list(
      int64_t{1},
      int64_t{4},
      int64_t{14},
      int64_t{56},
      int64_t{141},
      int64_t{145},
      int64_t{148},
      int64_t{163}
    )
  ))) {
    return xcb_step_mov(c, st, ins, idx);
  } else if (al_truthy(xav_list_any_p(
    [=](int64_t x) -> bool {
      return (x == op);
    },
    al_list(
      int64_t{52},
      int64_t{61},
      int64_t{62},
      int64_t{63},
      int64_t{64},
      int64_t{65},
      int64_t{66},
      int64_t{238},
      int64_t{69},
      int64_t{77},
      int64_t{78},
      int64_t{189},
      int64_t{137},
      int64_t{138},
      int64_t{207},
      int64_t{139}
    )
  ))) {
    return xcb_step_unary(c, st, ins, idx);
  } else if (al_truthy(xav_list_any_p(
    [=](int64_t x) -> bool {
      return (x == op);
    },
    al_list(
      int64_t{2},
      int64_t{3},
      int64_t{18},
      int64_t{19},
      int64_t{20},
      int64_t{38},
      int64_t{39},
      int64_t{40},
      int64_t{41},
      int64_t{42},
      int64_t{43},
      int64_t{44},
      int64_t{187},
      int64_t{45},
      int64_t{188},
      int64_t{190},
      int64_t{196},
      int64_t{197},
      int64_t{210},
      int64_t{211},
      int64_t{245},
      int64_t{246},
      int64_t{247},
      int64_t{248},
      int64_t{81},
      int64_t{95},
      int64_t{96},
      int64_t{97},
      int64_t{98},
      int64_t{106},
      int64_t{107},
      int64_t{111},
      int64_t{114},
      int64_t{115},
      int64_t{120},
      int64_t{121},
      int64_t{122},
      int64_t{126},
      int64_t{127},
      int64_t{128},
      int64_t{134},
      int64_t{135},
      int64_t{136},
      int64_t{142},
      int64_t{143},
      int64_t{144},
      int64_t{151},
      int64_t{171},
      int64_t{261}
    )
  ))) {
    return xcb_step_mem(c, st, ins, idx);
  } else if (al_truthy(xav_list_any_p(
    [=](int64_t x) -> bool {
      return (x == op);
    },
    al_list(
      int64_t{15},
      int64_t{16},
      int64_t{17},
      int64_t{70},
      int64_t{71},
      int64_t{150},
      int64_t{180}
    )
  ))) {
    return xcb_step_global(c, st, ins, idx);
  } else if ((op == int64_t{5}) || (op == int64_t{6})) {
    return xcb_step_jcc(c, st, ins, idx);
  } else if (op == int64_t{9}) {
    return xcb_step_call(c, st, ins, idx);
  } else if (al_truthy(xav_list_any_p(
    [=](int64_t x) -> bool {
      return (x == op);
    },
    al_list(int64_t{7}, int64_t{8}, int64_t{21}, int64_t{59}, int64_t{60})
  ))) {
    return xcb_step_jmp(c, st, ins, idx);
  } else if (op == int64_t{105}) {
    if (xav_list_len(ins) == int64_t{1}) {
      return std::make_tuple(c, xcb_vzeroupper(st, int64_t{0}), int64_t{0}, nullptr);
    } else {
      return std::make_tuple(xct_viol(c, al_cat(xcb_where(c, idx), ": malformed vzeroupper arity (fail closed)")), st, int64_t{3}, nullptr);
    }
  } else if ((op == int64_t{75}) || (op == int64_t{51})) {
    if (xav_list_len(ins) == int64_t{1}) {
      return std::make_tuple(c, st, int64_t{0}, nullptr);
    } else {
      return std::make_tuple(xct_viol(c, al_cat(xcb_where(c, idx), ": malformed nop/align arity (fail closed)")), st, int64_t{3}, nullptr);
    }
  } else if ((op == int64_t{191}) || (op == int64_t{267})) {
    const auto al = xav_list_len(ins);
    if ((al == int64_t{1}) || ((al == int64_t{2}) && al_truthy(fixnump(al_nth(int64_t{1}, ins))))) {
      return std::make_tuple(c, st, int64_t{0}, nullptr);
    } else {
      return std::make_tuple(xct_viol(c, al_cat(xcb_where(c, idx), ": malformed align operand (fail closed)")), st, int64_t{3}, nullptr);
    }
  } else if ((op == int64_t{54}) || (op == int64_t{55}) || (op == int64_t{73})) {
    return xcb_step_zc_ops(c, st, ins, idx);
  } else if (xcb_simd_op_p(op)) {
    return xcb_step_simd(c, st, ins, idx);
  } else {
    return std::make_tuple(xct_viol(
      c,
      al_cat(xcb_where(c, idx), ": unmodeled MIR opcode ", al_str(op), " (fail closed)")
    ), st, int64_t{3}, nullptr);
  }
}

/// Extract canonical cross-label GPR equality map from loc (mapping r -> smallest equal GPR rep < r), skipping sp and hp.
[[nodiscard]] XctAmap xcb_loc_eq(XctAmap loc, int64_t n, int64_t sp, int64_t hp) {
  return xcb_loc_eq_loop(loc, int64_t{0}, n, sp, hp, AlMap{}, AlMap{});
}

/// Tail loop for xcb-loc-eq: seen maps vn -> smallest GPR holding vn; out maps r -> rep for rep < r.
[[nodiscard]] XctAmap xcb_loc_eq_loop(XctAmap loc, int64_t r, int64_t n, int64_t sp, int64_t hp, XctAmap seen, XctAmap out) {
  if (r >= n) {
    return out;
  } else if ((r == sp) || (r == hp)) {
    return xcb_loc_eq_loop(loc, al_fx_add(r, int64_t{1}), n, sp, hp, seen, out);
  } else {
    const auto vn = al_get(loc, r);
    if (al_is_null(vn)) {
      return xcb_loc_eq_loop(loc, al_fx_add(r, int64_t{1}), n, sp, hp, seen, out);
    } else if (al_has(seen, vn)) {
      return xcb_loc_eq_loop(
        loc,
        al_fx_add(r, int64_t{1}),
        n,
        sp,
        hp,
        seen,
        al_put(out, r, al_get(seen, vn))
      );
    } else {
      return xcb_loc_eq_loop(loc, al_fx_add(r, int64_t{1}), n, sp, hp, al_put(seen, vn, r), out);
    }
  }
}

/// Canonical representative of GPR r in equality map eq (r itself when absent).
[[nodiscard]] int64_t xcb_eq_rep(XctAmap eq, int64_t r) {
  return al_narrow<int64_t>(al_map_get_or(eq, r, r));
}

/// Intersection of two canonical GPR equality maps: r1 == r2 holds iff it holds in both a and b.
[[nodiscard]] XctAmap xcb_eq_inter(XctAmap a, XctAmap b, int64_t n) {
  return xcb_eq_inter_loop(a, b, int64_t{0}, n, AlMap{}, AlMap{});
}

/// Tail loop for xcb-eq-inter: groups registers by (rep-in-a, rep-in-b) pair.
[[nodiscard]] XctAmap xcb_eq_inter_loop(XctAmap a, XctAmap b, int64_t r, int64_t n, XctAmap seen, XctAmap out) {
  if (r >= n) {
    return out;
  } else {
    const auto k = al_cat(al_str(xcb_eq_rep(a, r)), ":", al_str(xcb_eq_rep(b, r)));
    if (al_has(seen, k)) {
      return xcb_eq_inter_loop(
        a,
        b,
        al_fx_add(r, int64_t{1}),
        n,
        seen,
        al_put(out, r, al_get(seen, k))
      );
    } else {
      return xcb_eq_inter_loop(a, b, al_fx_add(r, int64_t{1}), n, al_put(seen, k, r), out);
    }
  }
}

/// Canonical string of a GPR equality map (for fixpoint change detection).
[[nodiscard]] std::string xcb_ser_eq(XctAmap eq) {
  return xav_list_fold(
    [=](std::string acc, auto k) -> std::string {
      return al_cat(acc, " ", al_str(k), "=", al_str(al_get(eq, k)));
    },
    "",
    al_map_keys(eq)
  );
}

/// Join state st into the entry state of the label at instruction index j, queueing it when it changed.
[[nodiscard]] XaiCfgMap xcb_propagate(XaiCfgMap c, int64_t j, auto st) {
  const auto old = al_get(al_get(c, "states"), j);
  const auto a64_p = al_equal(al_get(c, "arch"), "a64");
  const auto ngpr = (al_truthy(a64_p) ? int64_t{31} : int64_t{16});
  const auto eq_in = xcb_loc_eq(
    al_at_c<3>(st),
    ngpr,
    (al_truthy(a64_p) ? int64_t{31} : int64_t{4}),
    (al_truthy(a64_p) ? int64_t{27} : int64_t{12})
  );
  const auto old_eq = al_map_get_or(al_get(c, "leq"), j, AlMap{});
  const auto neq = al_if(al_is_null(old), [&]() { return eq_in; }, [&]() { return xcb_eq_inter(old_eq, eq_in, ngpr); });
  const auto nst = xcb_join(
    old,
    std::vector<AlVal>{al_at_c<0>(st), al_at_c<1>(st), al_at_c<2>(st), AlMap{}},
    al_narrow<int64_t>(al_map_get_or(c, "spreg", int64_t{4}))
  );
  if ((!al_is_null(old)) &&
    al_equal(xcb_ser(old), xcb_ser(nst)) &&
    al_equal(xcb_ser_eq(old_eq), xcb_ser_eq(neq))) {
    return c;
  } else {
    return al_put(al_put(al_put(al_put(c, "states", al_put(al_get(c, "states"), j, nst)), "leq", al_put(al_get(c, "leq"), j, neq)), "work", al_cons(j, al_get(c, "work"))), "chg", true);
  }
}

/// Walk straight-line code from index i with state st until a stop, a jump, or fallthrough into a label.
[[nodiscard]] XaiCfgMap xcb_walk(XaiCfgMap c, auto st, int64_t i, int64_t start) {
  const auto iv = al_get(c, "iv");
  if (i >= al_len(iv)) {
    return xct_viol(
      c,
      al_cat("[B] ", al_get(c, "fnname"), ": control falls off the end of the function")
    );
  } else if ((i > start) && xcb_lbl_p(al_at(iv, i))) {
    return xcb_propagate(c, i, st);
  } else if ((i == start) && (xav_list_len(al_map_keys(al_at_c<3>(st))) == int64_t{0})) {
    return xcb_walk(
      c,
      std::vector<AlVal>{
        al_at_c<0>(st),
        al_at_c<1>(st),
        al_at_c<2>(st),
        xcb_entry_vns(
          start,
          int64_t{0},
          al_narrow<int64_t>(al_map_get_or(c, "nregs", int64_t{32})),
          al_narrow<XctAmap>(al_map_get_or(al_get(c, "leq"), start, AlMap{})),
          AlMap{}
        ),
      },
      i,
      start
    );
  } else {
    const auto [c2, st1, ctl, tgt] = [&]() -> std::tuple<AlVal, AlVal, AlVal, AlVal> {
      if (al_equal(al_get(c, "arch"), "a64")) {
        return xca_step(c, st, al_at(iv, i), i);
      } else {
        return xcb_step(c, st, al_at(iv, i), i);
      }
    }();
    const auto st2 = xcb_hp_fresh_norm(c, st, xcb_sp_norm(c, st, st1), al_at(iv, i), i);
    if (ctl == int64_t{0}) {
      return xcb_walk(c2, st2, al_fx_add(i, int64_t{1}), start);
    } else if (ctl == int64_t{1}) {
      return xcb_walk(xcb_propagate(c2, tgt, st2), st2, al_fx_add(i, int64_t{1}), start);
    } else if (ctl == int64_t{2}) {
      return xcb_propagate(c2, tgt, st2);
    } else {
      return c2;
    }
  }
}

/// Block-entry value numbers: every register key below n gets a value number unique to this block execution,
/// sharing the canonical representative's number for registers proven equal on all paths into start.
[[nodiscard]] XctAmap xcb_entry_vns(int64_t start, int64_t r, int64_t n, XctAmap eq, XctAmap m) {
  if (r >= n) {
    return m;
  } else {
    return xcb_entry_vns(
      start,
      al_fx_add(r, int64_t{1}),
      n,
      eq,
      al_put(m, r, al_cat("e", al_str(start), "r", al_str(xcb_eq_rep(eq, r))))
    );
  }
}

/// True for a local label instruction: (0 lbl) in x86-64 MIR, (lbl x) in AArch64 MIR.
[[nodiscard]] bool xcb_lbl_p(auto ins) {
  return (al_is_pair(ins) &&
    ((al_is_int(al_head(ins)) && (al_head(ins) == int64_t{0})) ||
      al_eq(al_head(ins), al_sym("lbl"))));
}

/// Drain the worklist (bounded; failing to converge is a violation).
[[nodiscard]] XaiCfgMap xcb_work_loop(XaiCfgMap c, int64_t n) {
  const auto w = al_get(c, "work");
  if (al_is_null(w)) {
    return c;
  } else if (n > int64_t{20000}) {
    return xct_viol(
      al_put(c, "check", true),
      al_cat("[B] ", al_get(c, "fnname"), ": taint fixpoint did not converge (fail closed)")
    );
  } else {
    const auto j = al_head(w);
    const auto c1 = al_put(c, "work", al_tail(w));
    return xcb_work_loop(
      xcb_walk(c1, al_get(al_get(c1, "states"), j), j, j),
      al_fx_add(n, int64_t{1})
    );
  }
}

/// Final checking pass: walk every reached label once with violations enabled.
[[nodiscard]] XaiCfgMap xcb_check_pass(XaiCfgMap c) {
  const auto c1 = al_put(c, "check", true);
  return xav_list_fold(
    [=](XaiCfgMap acc, auto j) -> XaiCfgMap {
      return xcb_walk(
        acc,
        al_get(al_get(acc, "states"), j),
        al_narrow<int64_t>(j),
        al_narrow<int64_t>(j)
      );
    },
    c1,
    al_map_keys(al_get(c1, "states"))
  );
}

/// Index local labels of an instruction vector: label -> instruction index.
[[nodiscard]] XctAmap xcb_index_labels(AlVal iv, int64_t i, XctAmap m) {
  if (i >= al_len(iv)) {
    return m;
  } else if (xcb_lbl_p(al_at(iv, i))) {
    return xcb_index_labels(
      iv,
      al_fx_add(i, int64_t{1}),
      al_put(m, al_nth(int64_t{1}, al_at(iv, i)), i)
    );
  } else {
    return xcb_index_labels(iv, al_fx_add(i, int64_t{1}), m);
  }
}

/// Keys of the per-function Level B frame saved around nested calls.
[[nodiscard]] XaiStrList xcb_frame_keys() {
  return al_list(
    "fn",
    "fnname",
    "iv",
    "lmap",
    "jtbls",
    "states",
    "leq",
    "work",
    "exit",
    "chg",
    "check",
    "spmod",
    "almap",
    "altop"
  );
}

/// Analyze MIR function lbl from entry state st and entry rsp mod 16 spmod (nil on AArch64 or unknown): (values c exit-state).
[[nodiscard]] std::tuple<AlVal, AlVal> xcb_run_fn(XaiCfgMap c, std::string lbl, auto st, auto spmod) {
  const auto ent = al_get(al_get(c, "mfns"), lbl);
  const auto iv = al_vec_from_list(al_nth(int64_t{4}, ent));
  const auto c0 = xct_copy_keys(AlMap{}, c, xcb_frame_keys());
  const auto [almap, altop] = xcb_build_alloca_map(
    c,
    lbl,
    al_if(al_is_int(al_nth(int64_t{2}, ent)), [&]() { return al_nth(int64_t{2}, ent); }, [&]() { return int64_t{0}; }),
    iv
  );
  const auto c1 = al_put(al_put(al_put(al_put(al_put(al_put(al_put(c, "fn", lbl), "fnname", al_map_get_or(al_get(c, "mnames"), lbl, lbl)), "iv", iv), "lmap", xcb_index_labels(iv, int64_t{0}, AlMap{})), "spmod", spmod), "almap", almap), "altop", altop);
  const auto c2 = al_put(al_put(al_put(al_put(al_put(al_put(c1, "jtbls", al_if((xav_list_len(ent) > int64_t{5}), [&]() { return al_nth(int64_t{5}, ent); }, [&]() { return nullptr; })), "states", al_put(AlMap{}, int64_t{0}, st)), "leq", AlMap{}), "work", al_list(int64_t{0})), "exit", nullptr), "check", nullptr);
  const auto c3 = xcb_work_loop(c2, int64_t{0});
  const auto c4 = xcb_check_pass(c3);
  const auto ex = al_get(c4, "exit");
  return std::make_tuple(xct_copy_keys(c4, c0, xcb_frame_keys()), ex);
}

/// Widen a register map for call contexts once a function has many contexts.
[[nodiscard]] XctAmap xcb_widen_map(XctAmap m) {
  return xav_list_fold(
    [=](XctAmap acc, auto k) -> XctAmap {
      return al_put(acc, k, xct_widen(al_get(m, k)));
    },
    AlMap{},
    al_map_keys(m)
  );
}

/// Per-round memo/replay key for MIR function lbl, entry alignment spmod, and entry register map regs.
[[nodiscard]] std::string xcb_call_key(std::string lbl, auto spmod, XctAmap regs) {
  return al_cat(lbl, "|", al_if(al_is_null(spmod), [&]() { return "u"; }, [&]() { return al_str(spmod); }), "|", xcb_ser_map(regs));
}

/// Interprocedural call of MIR function lbl, memoized per round by entry rsp mod 16 and register context (see xct-call-fn).
/// Checks exact replay keys in rdone/inprog before widening; once a function reaches 16 contexts, unseen non-ABI
/// entry alignments widen to nil while ABI alignment 8 is preserved.
[[nodiscard]] std::tuple<AlVal, AlVal> xcb_call_fn(XaiCfgMap c, std::string lbl, auto st0, auto spmod0) {
  const auto key0 = xcb_call_key(lbl, spmod0, al_at_c<0>(st0));
  if (al_has(al_get(c, "rdone"), key0) || al_has(al_get(c, "inprog"), key0)) {
    return std::make_tuple(c, al_get(al_get(c, "memo"), key0));
  } else {
    const auto n = al_map_get_or(al_get(c, "nctx"), lbl, int64_t{0});
    const auto widen_p = (n >= (al_truthy(al_get(c, "rt-mode")) ? int64_t{128} : int64_t{16}));
    const auto st = [&]() -> AlVal {
      if (al_truthy(widen_p)) {
        return std::vector<AlVal>{
          xcb_widen_map(al_at_c<0>(st0)),
          al_at_c<1>(st0),
          al_at_c<2>(st0),
          AlMap{},
        };
      } else {
        return st0;
      }
    }();
    const auto spmod = al_if((al_truthy(widen_p) && (!(al_equal(spmod0, int64_t{8})))), [&]() { return nullptr; }, [&]() { return spmod0; });
    const auto key = al_if(al_truthy(widen_p), [&]() { return xcb_call_key(lbl, spmod, al_at_c<0>(st)); }, [&]() { return key0; });
    if (al_truthy(widen_p) &&
      (al_has(al_get(c, "rdone"), key) || al_has(al_get(c, "inprog"), key))) {
      return std::make_tuple(c, al_get(al_get(c, "memo"), key));
    } else {
      const auto [c2, ex] = xcb_run_fn(
        al_put(al_put(c, "nctx", al_put(al_get(c, "nctx"), lbl, al_fx_add(n, int64_t{1}))), "inprog", al_put(al_get(c, "inprog"), key, true)),
        lbl,
        st,
        spmod
      );
      const auto old = al_get(al_get(c2, "memo"), key);
      const auto c3 = al_if((al_has(al_get(c2, "memo"), key) && al_equal(xcb_ser(old), xcb_ser(ex))), [&]() { return c2; }, [&]() { return al_put(c2, "mchg", true); });
      return std::make_tuple(al_put(al_put(al_put(c3, "memo", al_put(al_get(c3, "memo"), key, ex)), "rdone", al_put(al_get(c3, "rdone"), key, true)), "inprog", al_del(al_get(c3, "inprog"), key)), ex);
    }
  }
}

/// Direct 61-bit stack-coordinate boundary self-test (overflow/underflow/span/rebase/BigInt) wired into --self-test.
[[nodiscard]] bool xcb_coord_selftest_ok_p() {
  const auto fmin = int64_t{-1152921504606846976LL};
  const auto fmax = int64_t{1152921504606846975LL};
  const auto fmax7 = int64_t{1152921504606846968LL};
  const auto big = al_big_int("18446744073709551600");
  const auto c0 = al_put(al_put(al_put(al_put(xcb_arch_ctx(xct_new_ctx(nullptr), "x64"), "check", true), "fn", "xfn_u"), "fnname", "xfn_u"), "iv", std::vector<AlVal>{});
  const auto st_min = xcb_set_sp(xcb_entry_state({}, nullptr), fmin);
  const auto st_max7 = xcb_set_sp(xcb_entry_state({}, nullptr), fmax7);
  const auto sp_min = xct_mk(nullptr, int64_t{0}, int64_t{0}, nullptr, nullptr, nullptr, fmin);
  const auto sp_max = xct_mk(nullptr, int64_t{0}, int64_t{0}, nullptr, nullptr, nullptr, fmax);
  const auto sp_0 = xct_mk(nullptr, int64_t{0}, int64_t{0}, nullptr, nullptr, nullptr, int64_t{0});
  const auto v_imm_min = xcb_so_imm(xcb_imm_add(sp_min, int64_t{-16}), sp_min, int64_t{-16});
  const auto v_imm_big = xcb_so_imm(xcb_imm_add(sp_0, big), sp_0, big);
  const auto v_as_min = xct_addsub(sp_min, xct_const(int64_t{16}), true);
  const auto v_as_max = xct_addsub(sp_max, xct_const(int64_t{1}), nullptr);
  const auto v_as_rev = xct_addsub(xct_const(int64_t{1}), sp_max, nullptr);
  const auto rb_ovf = al_get(xcb_rebase(
    al_put(AlMap{}, int64_t{3}, xct_mk(nullptr, int64_t{0}, int64_t{0}, nullptr, nullptr, nullptr, fmax7)),
    int64_t{16},
    nullptr
  ), int64_t{3});
  const auto rb_unf = al_get(xcb_rebase(al_put(AlMap{}, int64_t{3}, sp_min), int64_t{-16}, nullptr), int64_t{3});
  const auto rb_flr = al_get(xcb_rebase(
    al_put(AlMap{}, int64_t{3}, xct_mk(nullptr, int64_t{0}, int64_t{0}, nullptr, nullptr, nullptr, int64_t{-8})),
    int64_t{-32},
    int64_t{-32}
  ), int64_t{3});
  const auto rb_ok = al_get(xcb_rebase(al_put(AlMap{}, int64_t{3}, sp_0), int64_t{-32}, int64_t{-32}), int64_t{3});
  const auto ld_top = xcb_stack_load(st_max7, fmax7, fmax7, int64_t{8}, false);
  return (al_equal(xcb_fx_add(fmin, int64_t{1}), int64_t{-1152921504606846975LL}) &&
    al_is_null(xcb_fx_add(fmax, int64_t{1})) &&
    al_is_null(xcb_fx_sub(fmin, int64_t{1})) &&
    al_is_null(xcb_fx_add(big, int64_t{1})) &&
    al_list_empty(xcb_span(fmax7, int64_t{8})) &&
    al_equal(xcb_span(fmax7, int64_t{4}), al_list(fmax7)) &&
    al_equal(xcb_span(fmin, int64_t{8}), al_list(fmin)) &&
    al_list_empty(xcb_span(big, int64_t{8})) &&
    al_truthy(xct_s(ld_top)) &&
    al_has(xct_rs(ld_top), "unk") &&
    al_is_null(xct_so(v_imm_min)) &&
    al_has(xct_rs(v_imm_min), "unk") &&
    al_is_null(xct_so(v_imm_big)) &&
    al_has(xct_rs(v_imm_big), "unk") &&
    al_is_null(xct_so(v_as_min)) &&
    al_has(xct_rs(v_as_min), "unk") &&
    al_is_null(xct_so(v_as_max)) &&
    al_has(xct_rs(v_as_max), "unk") &&
    al_is_null(xct_so(v_as_rev)) &&
    al_has(xct_rs(v_as_rev), "unk") &&
    al_is_null(xct_so(rb_ovf)) &&
    al_has(xct_rs(rb_ovf), "unk") &&
    al_is_null(xct_so(rb_unf)) &&
    al_has(xct_rs(rb_unf), "unk") &&
    al_is_null(xct_so(rb_flr)) &&
    al_has(xct_rs(rb_flr), "unk") &&
    al_equal(xct_so(rb_ok), int64_t{-32}) &&
    xcb_coord_step_selftest_ok_p(c0, st_min, st_max7, fmin) &&
    xcb_unop_selftest_ok_p());
}

/// Direct unit checks for l.tag (unaligned secret pointer + invalid immediate 0/7/arity) and l.fix.word without tag0.
// local
[[nodiscard]] bool xcb_unop_selftest_ok_p() {
  const auto rs = al_put(AlMap{}, "r0", true);
  const auto c0 = al_put(al_put(al_put(al_put(al_put(al_put(al_put(al_put(xct_new_ctx(nullptr), "check", true), "fn", "u"), "blk", "e"), "vals", al_put(al_put(al_put(AlMap{}, "pu", xct_mk(true, int64_t{0}, int64_t{0}, nullptr, nullptr, rs, nullptr)), "pa", xct_with_po(
    xct_mk(nullptr, int64_t{7}, int64_t{0}, nullptr, nullptr, rs, nullptr),
    int64_t{0}
  )), "ks", xct_sec())), "loc", AlMap{}), "cdefs", AlMap{}), "facts", AlMap{}), "tys", AlMap{});
  const auto c1 = xct_eval_unop(
    c0,
    "l.tag",
    "vu",
    al_list(al_sym("pu"), sexp(al_sym("i"), int64_t{1})),
    nullptr
  );
  const auto vu = al_get(al_get(c1, "vals"), "vu");
  const auto c2 = xct_eval_unop(
    c0,
    "l.tag",
    "va",
    al_list(al_sym("pa"), sexp(al_sym("i"), int64_t{5})),
    nullptr
  );
  const auto va = al_get(al_get(c2, "vals"), "va");
  const auto c3 = xct_eval_unop(
    c0,
    "l.tag",
    "vb0",
    al_list(al_sym("pa"), sexp(al_sym("i"), int64_t{0})),
    nullptr
  );
  const auto c4 = xct_eval_unop(
    c0,
    "l.tag",
    "vb7",
    al_list(al_sym("pa"), sexp(al_sym("i"), int64_t{7})),
    nullptr
  );
  const auto c5 = xct_eval_unop(c0, "l.tag", "vba", al_list(al_sym("pa")), nullptr);
  const auto c6 = xct_eval_unop(c0, "l.fix.word", "fw0", al_list(al_sym("ks")), nullptr);
  const auto fw0 = al_get(al_get(c6, "vals"), "fw0");
  const auto c7 = xct_eval_unop(
    c0,
    "l.fix.word",
    "fw1",
    al_list(al_sym("ks")),
    sexp(sexp(al_sym("attr"), al_sym("tag0"), true))
  );
  return ((!al_is_null(vu)) &&
    al_truthy(xct_s(vu)) &&
    (xct_low3(vu) == int64_t{-1}) &&
    al_has(xct_rs(vu), "r0") &&
    (!al_is_null(va)) &&
    (!al_truthy(xct_s(va))) &&
    (xct_low3(va) == int64_t{5}) &&
    al_equal(xct_po(va), int64_t{5}) &&
    al_is_pair(al_get(c3, "viol")) &&
    al_is_pair(al_get(c4, "viol")) &&
    al_is_pair(al_get(c5, "viol")) &&
    (!al_is_null(fw0)) &&
    al_truthy(xct_s(fw0)) &&
    (xct_low3(fw0) == int64_t{0}) &&
    al_is_null(al_get(al_get(c6, "loc"), "fw0")) &&
    al_equal(al_get(al_get(c7, "loc"), "fw1"), "ks"));
}

/// Step-level 61-bit coordinate fail-closed unit checks for store, load, push/pop, rsp ALU/lea/align, and call/user-call.
// local
[[nodiscard]] bool xcb_coord_step_selftest_ok_p(XaiCfgMap c0, auto st_min, auto st_max7, int64_t fmin) {
  const auto st_min_r6 = xcb_set(st_min, int64_t{6}, xct_const(int64_t{16}));
  const auto st_max7_r6 = xcb_set(st_max7, int64_t{6}, xct_const(int64_t{0}));
  const auto [cs, _s] = xcb_store_vn(
    c0,
    st_max7,
    int64_t{4},
    int64_t{-1},
    int64_t{0},
    int64_t{8},
    xct_sec(),
    nullptr,
    int64_t{0}
  );
  const auto [cl, vl] = xcb_load(
    c0,
    st_max7,
    int64_t{4},
    int64_t{-1},
    int64_t{8},
    int64_t{8},
    false,
    int64_t{0}
  );
  const auto [cp, _s1, _c1, _t1] = xcb_step_stack(c0, st_min, al_list(int64_t{18}, int64_t{0}), int64_t{0});
  const auto [co, _s2, _c2, _t2] = xcb_step_stack(c0, st_max7, al_list(int64_t{19}, int64_t{0}), int64_t{0});
  const auto [cr, _s3, _c3, _t3] = xcb_step_rsp(c0, st_min, al_list(int64_t{12}, int64_t{4}, int64_t{16}), int64_t{0});
  const auto [ca, _s4, _c4, _t4] = xcb_step_rsp(c0, st_min, al_list(int64_t{31}, int64_t{4}, int64_t{-16}), int64_t{0});
  const auto [cm, _s5, _c5, _t5] = xcb_step_mov(
    c0,
    st_min,
    al_list(int64_t{14}, int64_t{4}, int64_t{4}, int64_t{-16}),
    int64_t{0}
  );
  const auto [cx, _s6, _c6, _t6] = xcb_step_mov(
    c0,
    st_max7_r6,
    al_list(int64_t{148}, int64_t{4}, int64_t{4}, int64_t{6}, int64_t{0}, int64_t{16}),
    int64_t{0}
  );
  const auto [cd, _s7, _c7, _t7] = xcb_step_alu(c0, st_min_r6, al_list(int64_t{24}, int64_t{4}, int64_t{6}), int64_t{0});
  const auto [cc, _s8, _c8, _t8] = xcb_step_call(c0, st_min, al_list(int64_t{9}, "xfn_u"), int64_t{0});
  const auto [cu, _s9] = xcb_user_call(c0, st_min, "xfn_u", fmin, false, int64_t{0});
  return (al_is_pair(al_get(cs, "viol")) &&
    al_is_pair(al_get(cl, "viol")) &&
    al_truthy(xct_s(vl)) &&
    al_is_pair(al_get(cp, "viol")) &&
    al_is_pair(al_get(co, "viol")) &&
    al_is_pair(al_get(cr, "viol")) &&
    al_is_pair(al_get(ca, "viol")) &&
    al_is_pair(al_get(cm, "viol")) &&
    al_is_pair(al_get(cx, "viol")) &&
    al_is_pair(al_get(cd, "viol")) &&
    al_is_pair(al_get(cc, "viol")) &&
    al_is_pair(al_get(cu, "viol")));
}

/// Run Level B rounds until the region store, TCB map and call summaries are stable (bounded).
[[nodiscard]] XaiCfgMap xcb_rounds(XaiCfgMap c, std::string lbl, auto st, int64_t n) {
  const auto sv = al_map_get_or(c, "sver", int64_t{0});
  const auto gs0 = xcb_ser_map(al_narrow<XctAmap>(al_get(c, "gs")));
  const auto c1 = al_put(al_put(al_put(al_put(al_put(al_put(c, "viol", nullptr), "vseen", AlMap{}), "rdone", AlMap{}), "mchg", nullptr), "inprog", AlMap{}), "nctx", AlMap{});
  const auto [c2, ex] = xcb_call_fn(c1, lbl, st, al_get(c1, "spmod"));
  if ((!(al_truthy(al_get(c2, "mchg")))) &&
    (sv == al_map_get_or(c2, "sver", int64_t{0})) &&
    al_equal(gs0, xcb_ser_map(al_narrow<XctAmap>(al_get(c2, "gs"))))) {
    return xct_noret_check(c2, al_cat("[B] ", lbl), ex);
  } else if (n > int64_t{40}) {
    return al_put(c2, "viol", al_cons(al_cat("[B] ", lbl, ": interprocedural taint rounds did not converge (fail closed)"), al_get(c2, "viol")));
  } else {
    return xcb_rounds(c2, lbl, st, al_fx_add(n, int64_t{1}));
  }
}

/// True when AIR-L parameter descriptor p has floating-point type f64 or f32 (passed in xmm/v registers).
[[nodiscard]] bool xcb_fp_param_p(auto p) {
  const auto ty = al_if((al_is_pair(p) && al_is_pair(al_tail(p))), [&]() { return xav_air_type_str(al_nth(int64_t{1}, p)); }, [&]() { return "unknown"; });
  return (al_equal(ty, "f64") || al_equal(ty, "f32"));
}

/// Bind argument values into GPRs (grs) and FP registers (frs) according to AIR-L parameter types ps
/// (or positionally into grs when ps is nil, for raw MIR tests without AIR-L).
[[nodiscard]] XctAmap xcb_bind_typed_args(XctAmap regs, std::vector<AlVal> grs, std::vector<AlVal> frs, auto ps, std::vector<AlVal> avs) {
  if (al_list_empty(avs)) {
    return regs;
  } else if (al_is_pair(ps) && xcb_fp_param_p(al_head(ps))) {
    if (al_list_empty(frs)) {
      return regs;
    } else {
      return xcb_bind_typed_args(
        al_put(regs, al_head(frs), al_head(avs)),
        grs,
        al_tail(frs),
        al_tail(ps),
        al_tail(avs)
      );
    }
  } else if (al_list_empty(grs)) {
    return regs;
  } else {
    return xcb_bind_typed_args(
      al_put(regs, al_head(grs), al_head(avs)),
      al_tail(grs),
      frs,
      al_if(al_is_pair(ps), [&]() { return al_tail(ps); }, [&]() { return nullptr; }),
      al_tail(avs)
    );
  }
}

/// True when any parameter in ps has type f64/f32 and exceeds the register-passed FP or GPR argument count.
[[nodiscard]] bool xcb_mixed_overflow_p(auto ps, int64_t nreg, int64_t ng, int64_t nf) {
  if (al_is_null(ps)) {
    return ((nf > int64_t{8}) || ((nf > int64_t{0}) && (ng > nreg)));
  } else if (xcb_fp_param_p(al_head(ps))) {
    return xcb_mixed_overflow_p(al_tail(ps), nreg, ng, al_fx_add(nf, int64_t{1}));
  } else {
    return xcb_mixed_overflow_p(al_tail(ps), nreg, al_fx_add(ng, int64_t{1}), nf);
  }
}

/// Entry register file: integer arguments in rdi..r9 and FP arguments in xmm0..xmm7 (keys 16..23) according to AIR-L
/// parameter types (positional GPRs when ps is nil), r12 pinned heap, every other register and ymm upper lane public,
/// rsp at offset 0, caller-owned RFLAGS start secret/undefined, "tcself" (gs:[0] holds the TCB address) and empty "sbfree".
[[nodiscard]] AlVal xcb_entry_state(std::vector<AlVal> avs, auto ps) {
  const auto regs0 = xav_list_fold(
    [=](XctAmap acc, int64_t r) -> XctAmap {
      return al_put(acc, r, xct_pub());
    },
    AlMap{},
    al_list(
      int64_t{0},
      int64_t{1},
      int64_t{2},
      int64_t{3},
      int64_t{5},
      int64_t{6},
      int64_t{7},
      int64_t{8},
      int64_t{9},
      int64_t{10},
      int64_t{11},
      int64_t{12},
      int64_t{13},
      int64_t{14},
      int64_t{15},
      int64_t{16},
      int64_t{17},
      int64_t{18},
      int64_t{19},
      int64_t{20},
      int64_t{21},
      int64_t{22},
      int64_t{23},
      int64_t{24},
      int64_t{25},
      int64_t{26},
      int64_t{27},
      int64_t{28},
      int64_t{29},
      int64_t{30},
      int64_t{31}
    )
  );
  const auto regs = xcb_entry_yh_loop(int64_t{0}, regs0);
  const auto argr = al_list(int64_t{7}, int64_t{6}, int64_t{2}, int64_t{1}, int64_t{8}, int64_t{9});
  const auto fpr = al_list(
    int64_t{16},
    int64_t{17},
    int64_t{18},
    int64_t{19},
    int64_t{20},
    int64_t{21},
    int64_t{22},
    int64_t{23}
  );
  const auto regs2 = xcb_bind_typed_args(regs, argr, fpr, ps, avs);
  return std::vector<AlVal>{
    al_put(al_put(al_put(al_put(regs2, int64_t{12}, xct_hp_entry_av()), int64_t{4}, xct_mk(nullptr, int64_t{0}, int64_t{0}, nullptr, nullptr, nullptr, int64_t{0})), "tcself", xca_tc_av()), "sbfree", xcb_sbfree0()),
    std::vector<AlVal>{true, nullptr, nullptr},
    AlMap{},
    AlMap{},
  };
}

/// Seed public upper 128-bit lanes "yh0".."yh15" for ymm0..ymm15 in the x86-64 entry register map.
[[nodiscard]] XctAmap xcb_entry_yh_loop(int64_t k, XctAmap m) {
  if (k >= int64_t{16}) {
    return m;
  } else {
    return xcb_entry_yh_loop(al_fx_add(k, int64_t{1}), al_put(m, xcb_yh_key(k), xct_pub()));
  }
}

/// Place argument values into argument registers.
[[nodiscard]] XctAmap xcb_bind_arg_regs(XctAmap regs, std::vector<AlVal> rs, std::vector<AlVal> avs) {
  if (al_list_empty(rs) || al_list_empty(avs)) {
    return regs;
  } else {
    return xcb_bind_arg_regs(al_put(regs, al_head(rs), al_head(avs)), al_tail(rs), al_tail(avs));
  }
}

/// Index MIR entries by label and map labels to AIR-L function names by position: (values mfns mnames labels).
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xcb_index_mir(std::vector<AlVal> mir, std::vector<AlVal> lnames, XaiCfgMap m, XaiCfgMap nm, std::vector<AlVal> labels) {
  if (al_list_empty(mir)) {
    return std::make_tuple(m, nm, al_reverse(labels));
  } else {
    const auto e = al_head(mir);
    const auto lbl = al_if(al_is_pair(e), [&]() { return al_nth(int64_t{0}, e); }, [&]() { return nullptr; });
    if (!al_is_str(lbl)) {
      return xcb_index_mir(
        al_tail(mir),
        al_if(al_is_pair(lnames), [&]() { return al_tail(lnames); }, [&]() { return nullptr; }),
        m,
        nm,
        labels
      );
    } else {
      return xcb_index_mir(
        al_tail(mir),
        al_if(al_is_pair(lnames), [&]() { return al_tail(lnames); }, [&]() { return nullptr; }),
        al_put(m, lbl, e),
        al_if(al_is_pair(lnames), [&]() { return al_put(nm, lbl, al_head(lnames)); }, [&]() { return nm; }),
        al_cons(lbl, labels)
      );
    }
  }
}

/// Validate one secondary (non-entry) instruction label against the structural verifier's local-label admission rules.
// local
[[nodiscard]] std::optional<std::string> xcb_admit_sec_lbl_err(std::string fn, int64_t idx, auto l, std::string arch) {
  if (al_truthy(fixnump(l))) {
    return std::nullopt;
  } else if (!(al_is_str(l) && (al_len(l) > int64_t{0}))) {
    return al_cat(fn, "@", al_str(idx), ": malformed MIR label definition");
  } else if (al_truthy(xav_str_starts_with_p(l, "rt_"))) {
    return al_cat(fn, "@", al_str(idx), ": forbidden rt_* label definition in MIR: ", l);
  } else if (al_truthy(xav_amir_rt_reserved_lbl_p(l))) {
    return al_cat(fn, "@", al_str(idx), ": forbidden label definition in a runtime-reserved namespace: ", l);
  } else if (al_truthy(xav_str_contains_p(l, "#"))) {
    return al_cat(fn, "@", al_str(idx), ": forbidden label definition outside local code namespaces: ", l);
  } else if (al_equal(arch, "a64")) {
    if (al_truthy(xav_a64_local_lbl_p(l))) {
      return std::nullopt;
    } else {
      return al_cat(fn, "@", al_str(idx), ": forbidden label definition outside local code namespaces: ", l);
    }
  } else {
    if (al_truthy(xav_amir_text_lbl_ok_p(l, nullptr))) {
      return std::nullopt;
    } else {
      return al_cat(fn, "@", al_str(idx), ": forbidden label definition outside local code namespaces: ", l);
    }
  }
}

/// Validate all label definitions in one MIR function's instruction stream and record string labels into mlbls.
/// Returns (values ok-p err owners mlbls).
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xcb_admit_inst_lbls(auto insts, int64_t idx, int64_t entry_idx, std::string fn, std::string arch, XaiStrSet fn_seen, XaiStrStrMap owners, XaiStrSet mlbls) {
  if (al_is_null(insts)) {
    return std::make_tuple(true, nullptr, owners, mlbls);
  } else {
    const auto ins = al_head(insts);
    const auto x64_lbl = (al_is_pair(ins) && al_is_int(al_head(ins)) && (al_head(ins) == int64_t{0}));
    const auto a64_lbl = (al_is_pair(ins) && al_eq(al_head(ins), al_sym("lbl")));
    if (!(al_truthy(x64_lbl) || al_truthy(a64_lbl))) {
      return xcb_admit_inst_lbls(
        al_tail(insts),
        al_fx_add(idx, int64_t{1}),
        entry_idx,
        fn,
        arch,
        fn_seen,
        owners,
        mlbls
      );
    } else if (al_truthy(al_if(al_equal(arch, "a64"), [&]() { return x64_lbl; }, [&]() { return a64_lbl; }))) {
      return std::make_tuple(nullptr, al_cat(fn, "@", al_str(idx), ": mismatched MIR label opcode for ", arch), owners, mlbls);
    } else if (!((xav_list_len(ins) == int64_t{2}) &&
      al_truthy(xav_lbl_operand_ok_p(al_nth(int64_t{1}, ins))))) {
      return std::make_tuple(nullptr, al_cat(fn, "@", al_str(idx), ": malformed MIR label definition"), owners, mlbls);
    } else {
      const auto l = al_nth(int64_t{1}, ins);
      const auto k = xav_lbl_key(l);
      if (idx == entry_idx) {
        return xcb_admit_inst_lbls(
          al_tail(insts),
          al_fx_add(idx, int64_t{1}),
          entry_idx,
          fn,
          arch,
          al_put(fn_seen, k, true),
          owners,
          mlbls
        );
      } else {
        const auto se = xcb_admit_sec_lbl_err(fn, idx, l, arch);
        if (!al_is_null(se)) {
          return std::make_tuple(nullptr, se, owners, mlbls);
        } else if (al_has(fn_seen, k)) {
          return std::make_tuple(nullptr, al_cat(fn, "@", al_str(idx), ": duplicate label definition ", al_str(l)), owners, mlbls);
        } else if (al_has(owners, k)) {
          return std::make_tuple(nullptr, al_cat(fn, "@", al_str(idx), ": duplicate MIR label definition ", al_str(l), " (already defined by ", al_get(owners, k), ")"), owners, mlbls);
        } else {
          return xcb_admit_inst_lbls(
            al_tail(insts),
            al_fx_add(idx, int64_t{1}),
            entry_idx,
            fn,
            arch,
            al_put(fn_seen, k, true),
            al_put(owners, k, fn),
            al_if(al_is_str(l), [&]() { return al_put(mlbls, l, true); }, [&]() { return mlbls; })
          );
        }
      }
    }
  }
}

/// Validate optional jump-table metadata labels in a MIR function entry (must be unique xjtbl_* names, never rt_*).
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xcb_admit_jtbls(auto jtbls, std::string fn, XaiStrStrMap owners, XaiStrSet mlbls) {
  if (al_is_null(jtbls)) {
    return std::make_tuple(true, nullptr, owners, mlbls);
  } else if (!al_is_pair(jtbls)) {
    return std::make_tuple(nullptr, al_cat(fn, ": malformed MIR jump-table metadata"), owners, mlbls);
  } else {
    const auto jt = al_head(jtbls);
    if (!(al_is_pair(jt) &&
      (xav_list_len(jt) >= int64_t{2}) &&
      al_is_str(al_head(jt)) &&
      (al_len(al_head(jt)) > int64_t{0}))) {
      return std::make_tuple(nullptr, al_cat(fn, ": malformed MIR jump-table entry"), owners, mlbls);
    } else if (al_truthy(xav_str_starts_with_p(al_head(jt), "rt_"))) {
      return std::make_tuple(nullptr, al_cat(fn, ": forbidden rt_* jump-table label in MIR: ", al_head(jt)), owners, mlbls);
    } else if (!(al_truthy(xav_str_starts_with_p(al_head(jt), "xjtbl_")))) {
      return std::make_tuple(nullptr, al_cat(fn, ": forbidden MIR jump-table label outside xjtbl_ namespace: ", al_head(jt)), owners, mlbls);
    } else if (al_has(owners, al_head(jt))) {
      return std::make_tuple(nullptr, al_cat(fn, ": duplicate MIR label definition ", al_head(jt), " (already defined by ", al_get(owners, al_head(jt)), ")"), owners, mlbls);
    } else {
      return xcb_admit_jtbls(
        al_tail(jtbls),
        fn,
        al_put(owners, al_head(jt), fn),
        al_put(mlbls, al_head(jt), true)
      );
    }
  }
}

/// Validate entry and secondary label definitions across every MIR function in mir: (values ok-p err mlbls).
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xcb_admit_mir_loop(auto mir, std::string arch, bool rt_mode, XaiStrStrMap owners, XaiStrSet mlbls) {
  if (al_is_null(mir)) {
    return std::make_tuple(true, nullptr, mlbls);
  } else {
    const auto e = al_head(mir);
    if (!(al_is_pair(e) &&
      (xav_list_len(e) >= int64_t{5}) &&
      al_is_str(al_nth(int64_t{0}, e)) &&
      (al_len(al_nth(int64_t{0}, e)) > int64_t{0}) &&
      al_is_pair(al_nth(int64_t{4}, e)) &&
      (xav_list_len(al_nth(int64_t{4}, e)) > int64_t{0}))) {
      return std::make_tuple(nullptr, "malformed MIR function entry", mlbls);
    } else {
      const auto fn = al_nth(int64_t{0}, e);
      const auto insts = al_nth(int64_t{4}, e);
      const auto jtbls = al_if((xav_list_len(e) > int64_t{5}), [&]() { return al_nth(int64_t{5}, e); }, [&]() { return nullptr; });
      const auto i0 = al_head(insts);
      const auto has_align = al_and(
        al_is_pair(i0),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(al_tail(insts)),
            [&]() -> AlVal {
              return (al_equal(arch, "a64") ? al_eq(al_head(i0), al_sym("align32")) : (al_is_int(al_head(i0)) && ((al_head(i0) == int64_t{191}) || (al_head(i0) == int64_t{267}))));
            }
          );
        }
      );
      const auto entry_idx = (al_truthy(has_align) ? int64_t{1} : int64_t{0});
      const auto entry_ins = al_if(al_truthy(has_align), [&]() { return al_head(al_tail(insts)); }, [&]() { return i0; });
      const auto entry_ok = al_and(
        al_is_pair(entry_ins),
        [&]() -> AlVal {
          return al_and(
            (xav_list_len(entry_ins) == int64_t{2}),
            [&]() -> AlVal {
              return al_and(
                (al_equal(arch, "a64") ? al_eq(al_head(entry_ins), al_sym("lbl")) : (al_is_int(al_head(entry_ins)) && (al_head(entry_ins) == int64_t{0}))),
                [&]() -> AlVal {
                  return al_equal(al_nth(int64_t{1}, entry_ins), fn);
                }
              );
            }
          );
        }
      );
      if ((!rt_mode) && al_truthy(xav_str_starts_with_p(fn, "rt_"))) {
        return std::make_tuple(nullptr, al_cat("forbidden rt_* function label in MIR: ", fn), mlbls);
      } else if (al_truthy(xav_amir_rt_reserved_lbl_p(fn)) || al_truthy(xav_amir_rt_tramp_code_lbl_p(fn))) {
        return std::make_tuple(nullptr, al_cat("forbidden reserved function label in MIR: ", fn), mlbls);
      } else if ((!rt_mode) && (!(al_truthy(xav_a64_fn_lbl_ok_p(fn, nullptr))))) {
        return std::make_tuple(nullptr, al_cat("forbidden MIR function label outside user code namespaces: ", fn), mlbls);
      } else if (rt_mode &&
        (!(al_truthy(xav_str_starts_with_p(fn, "rt_")))) &&
        (!(al_truthy(xav_a64_fn_lbl_ok_p(fn, nullptr))))) {
        return std::make_tuple(nullptr, al_cat("forbidden MIR function label outside user/rt_ namespaces: ", fn), mlbls);
      } else if (al_has(owners, fn)) {
        return std::make_tuple(nullptr, al_cat("duplicate MIR function label: ", fn), mlbls);
      } else if (!al_truthy(entry_ok)) {
        return std::make_tuple(nullptr, al_cat(fn, ": MIR function must start with its entry label"), mlbls);
      } else {
        const auto [ok1, err1, owners1, mlbls1] = xcb_admit_inst_lbls(
          insts,
          int64_t{0},
          entry_idx,
          fn,
          arch,
          AlMap{},
          al_put(owners, fn, fn),
          al_put(mlbls, fn, true)
        );
        if (al_is_null(ok1)) {
          return std::make_tuple(nullptr, err1, mlbls1);
        } else {
          const auto [ok2, err2, owners2, mlbls2] = xcb_admit_jtbls(jtbls, fn, owners1, mlbls1);
          if (al_is_null(ok2)) {
            return std::make_tuple(nullptr, err2, mlbls2);
          } else {
            return xcb_admit_mir_loop(al_tail(mir), arch, rt_mode, owners2, mlbls2);
          }
        }
      }
    }
  }
}

/// Structural-verifier-aligned MIR label admission pre-pass over all functions in mir (`rt-mode` allows `rt_*` entries).
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xcb_admit_mir_labels_opts(auto mir, std::string arch, bool rt_mode) {
  if ((!al_is_null(mir)) && (xav_list_len(mir) < int64_t{0})) {
    return std::make_tuple(nullptr, "malformed MIR function list", AlMap{});
  } else {
    return xcb_admit_mir_loop(mir, arch, rt_mode, AlMap{}, AlMap{});
  }
}

/// Structural-verifier-aligned MIR label admission pre-pass over all functions in mir: rejects rt_*, reserved,
/// non-local secondary, and duplicate label definitions anywhere in the module, returning (values ok-p err mlbls).
[[nodiscard]] AlVal xcb_admit_mir_labels(auto mir, std::string arch) {
  return xcb_admit_mir_labels_opts(mir, arch, false);
}

/// Level B entry point over a dump's MIR list with explicit `rt-mode`: (values ok-p message violations).
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xcb_check_mir_opts(auto lmod, std::vector<AlVal> mir, std::string want, std::vector<AlVal> idxs, XctAmap ovr, std::vector<AlVal> declass, std::vector<AlVal> rt_tbls, std::string arch, bool rt_mode) {
  const auto [okl, lerr, mlbls] = xcb_admit_mir_labels_opts(mir, arch, rt_mode);
  if (al_is_null(okl)) {
    return std::make_tuple(nullptr, lerr, nullptr);
  } else {
    const auto [okf, fns, lnames, errf] = xct_index_funcs(
      al_if(al_is_pair(lmod), [&]() { return al_tail(lmod); }, [&]() { return nullptr; }),
      AlMap{},
      nullptr
    );
    const auto [mfns, mnames, labels] = xcb_index_mir(
      mir,
      al_if(al_truthy(okf), [&]() { return lnames; }, [&]() { return nullptr; }),
      AlMap{},
      AlMap{},
      {}
    );
    const auto [by_air, rerr] = [&]() -> std::tuple<AlVal, AlVal> {
      if (al_truthy(okf) && (!al_is_null(lnames))) {
        return xct_resolve_name(lnames, want);
      } else {
        return std::make_tuple(nullptr, nullptr);
      }
    }();
    const auto lbl = [&]() -> AlVal {
      if (al_has(mfns, want)) {
        return want;
      } else if (al_is_null(by_air)) {
        return nullptr;
      } else {
        return xav_list_fold(
          [=](auto acc, auto l) -> AlVal {
            if (al_equal(al_get(mnames, l), by_air)) {
              return l;
            } else {
              return acc;
            }
          },
          nullptr,
          labels
        );
      }
    }();
    const auto f = al_if(al_is_null(by_air), [&]() { return nullptr; }, [&]() { return al_get(fns, by_air); });
    const auto kinds = [&]() -> AlVal {
      if (al_is_null(f)) {
        return xcb_raw_kinds(idxs);
      } else {
        return al_reverse(xav_list_fold(
          [=](std::vector<AlVal> acc, auto p) -> std::vector<AlVal> {
            return al_cons(xct_param_kind(p), acc);
          },
          nullptr,
          al_nth(int64_t{2}, f)
        ));
      }
    }();
    if (al_is_null(lbl)) {
      return std::make_tuple(nullptr, al_if(al_is_null(rerr), [&]() { return al_cat("MIR function not found: ", want); }, [&]() { return rerr; }), nullptr);
    } else if ((!al_is_null(by_air)) && (!(xav_list_len(labels) == xav_list_len(lnames)))) {
      return std::make_tuple(nullptr, al_cat("AIR-L/MIR function count mismatch (", al_str(xav_list_len(lnames)), " vs ", al_str(xav_list_len(labels)), "): cannot map ", want, " to its MIR label"), nullptr);
    } else if ((!al_is_null(f)) &&
      xcb_mixed_overflow_p(al_nth(int64_t{2}, f), xcb_nreg(arch), int64_t{0}, int64_t{0})) {
      return std::make_tuple(nullptr, al_cat(want, ": mixed FP/GPR signature overflows register arguments (not modeled at Level B)"), nullptr);
    } else if (al_truthy(xav_list_any_p(
        [=](auto i) -> bool {
          return (i >= xcb_nreg(arch));
        },
        idxs
      )) &&
      (al_is_null(f) || (!(xcb_gpr_params_p(al_nth(int64_t{2}, f)))))) {
      return std::make_tuple(nullptr, al_cat(want, ": secret parameter index >= ", al_str(xcb_nreg(arch)), " without integer-only AIR-L parameters (stack-passed arguments are not modeled at Level B)"), nullptr);
    } else if (al_truthy(xav_list_any_p(
      [=](auto i) -> bool {
        return (i >= xav_list_len(kinds));
      },
      idxs
    ))) {
      return std::make_tuple(nullptr, al_cat(want, ": secret parameter index out of range"), nullptr);
    } else {
      const auto c0 = xct_hp_init(
        xcb_arch_ctx(
          al_put(al_put(al_put(al_put(al_put(al_put(al_put(xct_new_ctx(declass), "rt-mode", rt_mode), "afns", al_if(al_truthy(okf), [&]() { return fns; }, [&]() { return AlMap{}; })), "mfns", mfns), "mnames", mnames), "mlbls", mlbls), "rt", rt_tbls), "gs", AlMap{}),
          arch
        )
      );
      const auto ps = al_if(al_is_null(f), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{2}, f); });
      const auto [c1a, avs] = xct_entry_args_loop(c0, kinds, int64_t{0}, idxs, ovr, nullptr);
      const auto c1 = xcb_seed_extra_args(c1a, avs, int64_t{0}, xcb_nreg(arch));
      const auto est = al_if(al_equal(arch, "a64"), [&]() { return xca_entry_state(avs, ps); }, [&]() { return xcb_entry_state(avs, ps); });
      const auto viols = al_reverse(al_get(xcb_rounds(c1, lbl, xcb_seed_tc_args(est, avs, int64_t{0}, xcb_nreg(arch)), int64_t{0}), "viol"));
      return std::make_tuple(al_is_null(viols), al_if(al_is_null(viols), [&]() { return "OK"; }, [&]() { return al_head(viols); }), viols);
    }
  }
}

/// Level B entry point over a dump's MIR list: (values ok-p message violations).
[[nodiscard]] AlVal xcb_check_mir(auto lmod, std::vector<AlVal> mir, std::string want, std::vector<AlVal> idxs, XctAmap ovr, std::vector<AlVal> declass, std::vector<AlVal> rt_tbls, std::string arch) {
  return xcb_check_mir_opts(lmod, mir, want, idxs, ovr, declass, rt_tbls, arch, false);
}

/// Number of register-passed integer arguments: six on x86-64 (rdi..r9), eight on AArch64 (x0..x7).
[[nodiscard]] int64_t xcb_nreg(std::string arch) {
  if (al_equal(arch, "a64")) {
    return int64_t{8};
  } else {
    return int64_t{6};
  }
}

/// True when every AIR-L parameter travels in a general-purpose register or extra-argument word (val, i64 or ptr),
/// so argument i >= nreg sits at extra-argument index i - nreg (FP/SIMD parameters use their own registers).
[[nodiscard]] bool xcb_gpr_params_p(auto ps) {
  return al_truthy(xav_list_all_p(
    [=](auto p) -> bool {
      const auto ty = al_if((al_is_pair(p) && al_is_pair(al_tail(p))), [&]() { return xav_air_type_str(al_nth(int64_t{1}, p)); }, [&]() { return "unknown"; });
      return (al_equal(ty, "val") || al_equal(ty, "i64") || al_equal(ty, "ptr"));
    },
    ps
  ));
}

/// Seed the entry function's arguments past the register limit into the thread-context extra-argument words
/// gs:[512 + 8 (i - nreg)], where the caller stores them (boxed) and the callee prologue reloads them.
[[nodiscard]] XaiCfgMap xcb_seed_extra_args(XaiCfgMap c, std::vector<AlVal> avs, int64_t i, int64_t nreg) {
  if (al_list_empty(avs)) {
    return c;
  } else if (i < nreg) {
    return xcb_seed_extra_args(c, al_tail(avs), al_fx_add(i, int64_t{1}), nreg);
  } else {
    return xcb_seed_extra_args(
      al_put(c, "gs", al_put(al_get(c, "gs"), al_fx_add(int64_t{512}, al_fx_mul(int64_t{8}, al_fx_sub(i, nreg))), al_head(avs))),
      al_tail(avs),
      al_fx_add(i, int64_t{1}),
      nreg
    );
  }
}

/// Record the target architecture in a Level B context: AArch64 keys sp as register 31 and V0..V31 as 32..63;
/// x86-64 seeds top-level SysV entry alignment rsp == 8 mod 16 in "spmod".
[[nodiscard]] XaiCfgMap xcb_arch_ctx(XaiCfgMap c, std::string arch) {
  if (al_equal(arch, "a64")) {
    return al_put(al_put(al_put(c, "arch", "a64"), "spreg", int64_t{31}), "nregs", int64_t{64});
  } else {
    return al_put(al_put(c, "arch", "x64"), "spmod", int64_t{8});
  }
}

/// Decimal value of the digit string s from i, returning nil on 61-bit fixnum overflow so callers fail closed.
[[nodiscard]] std::optional<int64_t> xcb_digits(std::string s, int64_t i, int64_t acc) {
  if (i >= al_len(s)) {
    return acc;
  } else {
    const auto d = al_fx_sub(al_at(s, i), int64_t{48});
    if ((acc > int64_t{115292150460684697LL}) ||
      ((acc == int64_t{115292150460684697LL}) && (d > int64_t{5}))) {
      return std::nullopt;
    } else {
      return xcb_digits(s, al_fx_add(i, int64_t{1}), al_fx_add(al_fx_mul(acc, int64_t{10}), d));
    }
  }
}

/// Parameter kinds for a MIR-only check: raw scalars up to the largest secret index.
[[nodiscard]] XaiStrList xcb_raw_kinds(std::vector<AlVal> idxs) {
  const auto mx = xav_list_fold(
    [=](int64_t acc, int64_t i) -> int64_t {
      if (i > acc) {
        return i;
      } else {
        return acc;
      }
    },
    int64_t{-1},
    idxs
  );
  return xcb_raw_kinds_loop(al_fx_add(mx, int64_t{1}), nullptr);
}

/// n copies of "raw".
[[nodiscard]] XaiStrList xcb_raw_kinds_loop(int64_t n, XaiStrList acc) {
  if (n <= int64_t{0}) {
    return acc;
  } else {
    return xcb_raw_kinds_loop(al_fx_sub(n, int64_t{1}), al_cons("raw", acc));
  }
}

/// Read and parse a dump file into its single top-level form: (values ok form err).
// effects: (!fs-ro !try)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xcb_read_dump(std::string path) {
  if (!al_truthy(xav_file_exists_p(path))) {
    return std::make_tuple(nullptr, nullptr, al_cat("dump file not found: ", path));
  } else {
    const auto rf = al_try([=]() -> std::string {
      return al_read_file(path);
    });
    if (!(al_is_vec(rf) && al_eq(al_at_c<0>(rf), al_sym("ok")))) {
      return std::make_tuple(nullptr, nullptr, al_cat("cannot read ", path));
    } else {
      const auto pr = al_try([=]() -> AlVal {
        return al_parse_lisp(al_at_c<1>(rf));
      });
      if (!(al_is_vec(pr) && al_eq(al_at_c<0>(pr), al_sym("ok")))) {
        return std::make_tuple(nullptr, nullptr, al_cat("parse error in ", path, ": ", al_str(al_at_c<1>(pr))));
      } else if (al_is_null(al_at_c<1>(pr)) || (!al_is_null(al_tail(al_at_c<1>(pr))))) {
        return std::make_tuple(nullptr, nullptr, al_cat("expected exactly one form in ", path));
      } else {
        return std::make_tuple(true, al_head(al_at_c<1>(pr)), nullptr);
      }
    }
  }
}

/// Split a dump form into (values ok lmod mir err arch): an x86-64 (xa-air-mir-dump ...), an AArch64
/// (xa-air-a64-mir-dump ...) or a bare (air-module ...); arch is "x64" or "a64" and selects the Level B MIR model. A
/// `-v2` root (xav-mir-dump-root-info) must carry the evidence element on every entry, which is then stripped.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal> xcb_split_dump(auto form) {
  const auto ri = al_if(al_is_pair(form), [&]() { return xav_mir_dump_root_info(al_head(form)); }, [&]() { return nullptr; });
  if (!al_is_pair(form)) {
    return std::make_tuple(nullptr, nullptr, nullptr, "dump root must be a list", "x64");
  } else if (al_equal(xav_air_id(al_head(form)), "air-module")) {
    return std::make_tuple(true, form, nullptr, nullptr, "x64");
  } else if (al_is_pair(ri) && al_equal(al_head(ri), "x64") && (xav_list_len(form) == int64_t{6})) {
    return std::make_tuple(nullptr, nullptr, nullptr, "rt-air-v1 requires linked-image verification with --image", "x64");
  } else if (al_is_pair(ri) && al_truthy(xav_mir_dump_len_ok_p(ri, form))) {
    const auto ee = xav_mir_dump_ev_err(al_nth(int64_t{1}, ri), al_nth(int64_t{4}, form));
    if (al_is_null(ee)) {
      return std::make_tuple(true, al_nth(int64_t{3}, form), xav_mir_dump_strip_ev_fns(al_nth(int64_t{4}, form)), nullptr, al_nth(int64_t{0}, ri));
    } else {
      return std::make_tuple(nullptr, nullptr, nullptr, ee, al_nth(int64_t{0}, ri));
    }
  } else {
    return std::make_tuple(nullptr, nullptr, nullptr, "unknown dump head (expected xa-air-mir-dump, xa-air-a64-mir-dump or air-module)", "x64");
  }
}

/// Check one spec against one parsed dump at the requested levels: (values ok-p report-lines). Runs structural AIR
/// type/dominance verification first whenever an AIR-L module is present (unless already verified by xcb-run-dump).
[[nodiscard]] AlVal xcb_check_form(auto form, std::string spec, std::string tag, std::string level, std::vector<AlVal> declass, std::vector<AlVal> rt_tbls) {
  return xcb_check_form_pre(form, spec, tag, level, declass, rt_tbls, false, nullptr, false);
}

/// Core implementation of xcb-check-form; air-verified-p/air-err reuse one xav-air-verify-mod-ex run across specs of one dump.
[[nodiscard]] std::tuple<AlVal, AlVal> xcb_check_form_pre(auto form, std::string spec, std::string tag, std::string level, std::vector<AlVal> declass, std::vector<AlVal> rt_tbls, bool air_verified_p, auto air_err, bool rt_mode) {
  const auto [oks, fname, idxs, ovr, serr] = xct_parse_spec(spec);
  const auto [okd, lmod, mir, derr, arch] = xcb_split_dump(form);
  const auto [okv, verr, _nfv] = [&]() -> std::tuple<AlVal, AlVal, AlVal> {
    if (air_verified_p) {
      return std::make_tuple(al_is_null(air_err), al_if(al_is_null(air_err), [&]() { return "OK"; }, [&]() { return air_err; }), int64_t{0});
    } else if (al_truthy(okd) && (!al_is_null(lmod))) {
      return xav_air_verify_mod_ex(lmod, nullptr, rt_mode);
    } else {
      return std::make_tuple(true, "OK", int64_t{0});
    }
  }();
  if (al_is_null(oks)) {
    return std::make_tuple(nullptr, al_list(al_cat("CT-CHECK FAIL [", tag, "] ", spec, " error: ", serr)));
  } else if (al_is_null(okd)) {
    return std::make_tuple(nullptr, al_list(al_cat("CT-CHECK FAIL [", tag, "] ", spec, " error: ", derr)));
  } else if (al_is_null(okv)) {
    return std::make_tuple(nullptr, al_list(al_cat("CT-CHECK FAIL [", tag, "] ", spec, " error: IR-VERIFY failed: ", verr)));
  } else if (al_truthy(xcb_level_missing(level, lmod, mir))) {
    return std::make_tuple(nullptr, al_list(al_cat("CT-CHECK FAIL [", tag, "] ", spec, " ", xcb_level_missing(level, lmod, mir))));
  } else {
    const auto [oka, msga, va, namea] = [&]() -> std::tuple<AlVal, AlVal, AlVal, AlVal> {
      if ((!(al_equal(level, "b"))) && (!al_is_null(lmod))) {
        return xct_check_air_opts(lmod, fname, idxs, ovr, declass, rt_mode);
      } else {
        return std::make_tuple(true, "skipped", nullptr, fname);
      }
    }();
    const auto [okb, msgb, vb] = [&]() -> std::tuple<AlVal, AlVal, AlVal> {
      if ((!(al_equal(level, "a"))) && (!al_is_null(mir))) {
        return xcb_check_mir_opts(lmod, mir, fname, idxs, ovr, declass, rt_tbls, arch, rt_mode);
      } else {
        return std::make_tuple(true, "skipped", nullptr);
      }
    }();
    const auto ok = al_and(oka, [&]() -> AlVal { return okb; });
    const auto head = al_cat("CT-CHECK ", (al_truthy(ok) ? "PASS" : "FAIL"), " [", tag, "] ", spec, " levelA=", [&]() -> AlVal {
      if (!(al_equal(msga, "skipped"))) {
        if (al_truthy(oka)) {
          return "pass";
        } else {
          return "fail";
        }
      } else {
        return "skipped";
      }
    }(), " levelB=", [&]() -> AlVal {
      if (!(al_equal(msgb, "skipped"))) {
        if (al_truthy(okb)) {
          return "pass";
        } else {
          return "fail";
        }
      } else {
        return "skipped";
      }
    }(), " isa=", [&]() -> AlVal {
      if (al_is_null(mir)) {
        return "none";
      } else if (al_equal(arch, "a64")) {
        return "aarch64";
      } else {
        return "x86-64";
      }
    }(), " opt=", xcb_opt_of(tag), " fn=", al_if(al_is_str(namea), [&]() { return namea; }, [&]() { return fname; }), " secret=", xcb_secret_desc(idxs, ovr));
    return std::make_tuple(ok, al_cons(head, xav_append_fast(
      xav_append_fast(
        al_if((al_is_null(oka) && al_is_null(va)), [&]() { return al_list(al_cat("  error: ", msga)); }, [&]() { return xcb_viol_lines(va); }),
        al_if((al_is_null(okb) && al_is_null(vb)), [&]() { return al_list(al_cat("  error: ", msgb)); }, [&]() { return xcb_viol_lines(vb); })
      ),
      al_if(al_truthy(ok), [&]() { return nullptr; }, [&]() { return xcb_kind_note(idxs, ovr); })
    )));
  }
}

/// Optimization level named by a report tag: "O1" / "a64-O2" -> "-O1" / "-O2", anything else verbatim.
[[nodiscard]] std::string xcb_opt_of(std::string tag) {
  if (al_truthy(xav_str_contains_p(tag, "O1"))) {
    return "-O1";
  } else if (al_truthy(xav_str_contains_p(tag, "O2"))) {
    return "-O2";
  } else {
    return tag;
  }
}

/// Secret parameter positions with their declared kinds, e.g. "#0:str,#2:fix" ("auto" = inferred, "struct" = field list).
[[nodiscard]] std::string xcb_secret_desc(std::vector<AlVal> idxs, XctAmap ovr) {
  if (al_list_empty(idxs)) {
    return "none";
  } else {
    return al_string_join(al_reverse(xav_list_fold(
      [=](XaiStrList acc, int64_t i) -> XaiStrList {
        const auto k = al_get(ovr, i);
        return al_cons(al_cat("#", al_str(i), ":", [&]() -> AlVal {
          if (al_is_null(k)) {
            return "auto";
          } else if (al_is_str(k)) {
            return k;
          } else {
            return "struct";
          }
        }()), acc);
      },
      nullptr,
      idxs
    )), ",");
  }
}

/// Note for a failing report whose secret parameters carry no kind suffix: a dynamic type guard on such a parameter is
/// itself checked as a secret branch.
[[nodiscard]] XaiStrList xcb_kind_note(std::vector<AlVal> idxs, XctAmap ovr) {
  if (al_truthy(xav_list_any_p(
    [=](int64_t i) -> bool {
      return al_is_null(al_get(ovr, i));
    },
    idxs
  ))) {
    return al_list("  note: a secret index without a kind suffix keeps its dynamic type guard; declare x (fixnum), s (string), v/n (i64-vec) or [..] (struct) when the type is fixed");
  } else {
    return {};
  }
}

/// Fail-closed level guard: the error text when a requested level has no input in the dump (zero levels would run), else nil.
[[nodiscard]] AlVal xcb_level_missing(std::string level, auto lmod, auto mir) {
  if (al_equal(level, "a") && al_is_null(lmod)) {
    return "error: --ct-level a requested but the dump has no AIR-L module";
  } else if (al_equal(level, "b") && al_is_null(mir)) {
    return "error: --ct-level b requested but the dump has no MIR";
  } else if (al_is_null(lmod) && al_is_null(mir)) {
    return "error: the dump has neither AIR-L nor MIR, so no CT level can run";
  } else {
    return nullptr;
  }
}

/// Report lines of violations: each "  violation: <msg>" line is followed by its class and remediation hint.
[[nodiscard]] XaiStrList xcb_viol_lines(std::vector<AlVal> vs) {
  return al_reverse(xav_list_fold(
    [=](std::vector<AlVal> acc, auto v) -> std::vector<AlVal> {
      const auto [cls, hint] = xcb_viol_class(al_narrow<std::string>(v));
      return al_cons(al_cat("    class: ", cls, "; hint: ", hint), al_cons(al_cat("  violation: ", v), acc));
    },
    nullptr,
    vs
  ));
}

/// True when msg contains any of the needles.
[[nodiscard]] bool xcb_has_any(std::string msg, XaiStrList needles) {
  return al_truthy(xav_list_any_p(
    [=](std::string n) -> bool {
      return al_truthy(xav_str_contains_p(msg, n));
    },
    needles
  ));
}

/// Violation class and one-line remediation hint of a violation message: (values class hint). Order matters: the
/// more specific sinks are tested before the generic branch and memory patterns.
[[nodiscard]] std::tuple<AlVal, AlVal> xcb_viol_class(std::string m) {
  if (xcb_has_any(m, al_list("floating-point"))) {
    return std::make_tuple("secret floating-point operand", "keep secrets in integer limbs; floating-point latency can depend on the data");
  } else if (xcb_has_any(m, al_list("variable shift"))) {
    return std::make_tuple("secret variable shift", "shift by public amounts only, or compute every candidate shift and mask-select the result");
  } else if (xcb_has_any(m, al_list("variable-latency"))) {
    return std::make_tuple("secret division", "avoid div/rem on secrets: use Barrett/Montgomery reduction or multiply by a public precomputed inverse");
  } else if (xcb_has_any(
    m,
    al_list("allocation size", "capacity", "length passed to", "allocation length")
  )) {
    return std::make_tuple("secret alloc length", "allocate a public (maximum) length and mask the payload; lengths must not depend on secrets");
  } else if (xcb_has_any(m, al_list("secret branch", "secret switch", "secret target register"))) {
    return std::make_tuple("secret branch", al_cat("replace the secret branch with a masked select (fxand/fxxor with a 0/-1 mask) or compare with bytes-ct-eq / ct-eq;", " if it only builds the returned verdict, pass --ct-declassify <fn>"));
  } else if (xcb_has_any(
    m,
    al_list(
      "secret index",
      "secret base address",
      "secret address offset",
      "table lookup",
      "secret pointer",
      "pointer passed to"
    )
  )) {
    return std::make_tuple("secret memory index", "scan the whole table and mask-select the entry instead of indexing memory with a secret");
  } else if (xcb_has_any(m, al_list("passed to trap"))) {
    return std::make_tuple("secret type-guard trap", "declare the secret parameter's kind in the spec (x, s, v, n or [..]) so its type guard is proven");
  } else if (xcb_has_any(m, al_list("unaudited runtime helper", "non-CT-summarized"))) {
    return std::make_tuple("unaudited call", "pass only public values to this builtin or helper, or use a constant-time alternative");
  } else if (xcb_has_any(m, al_list("thread control block"))) {
    return std::make_tuple("secret runtime-state store", "keep secrets out of runtime thread state; return them as ordinary values");
  } else if (xcb_has_any(
    m,
    al_list(
      "fail closed",
      "unmodeled",
      "malformed",
      "unknown",
      "mismatch",
      "not found",
      "converge"
    )
  )) {
    return std::make_tuple("unmodeled (fail closed)", "the verifier cannot model this code; simplify it or check a smaller function");
  } else {
    return std::make_tuple("constant-time violation", "remove the dependency of timing on secret data");
  }
}

/// Run every spec against one dump file (`rt-mode` permits privileged runtime AIR/MIR); returns `(pair passed failed)`.
// effects: (!io !fs-ro !try)
[[nodiscard]] AlVal xcb_run_dump_opts(std::string path, std::vector<AlVal> specs, std::string tag, std::string level, std::vector<AlVal> declass, std::vector<AlVal> rt_tbls, bool rt_mode) {
  const auto [ok, form, err] = xcb_read_dump(path);
  if (al_is_null(ok)) {
    (void)(al_print(al_cat("CT-CHECK FAIL [", tag, "] ", err)));
    return al_cons(int64_t{0}, int64_t{1});
  } else {
    const auto [okd, lmod, _mir, _derr, _arch] = xcb_split_dump(form);
    const auto [okv, verr, _nfv] = [&]() -> std::tuple<AlVal, AlVal, AlVal> {
      if (al_truthy(okd) && (!al_is_null(lmod))) {
        return xav_air_verify_mod_ex(lmod, nullptr, rt_mode);
      } else {
        return std::make_tuple(true, "OK", int64_t{0});
      }
    }();
    const auto aerr = al_if(al_truthy(okv), [&]() { return nullptr; }, [&]() { return verr; });
    return xav_list_fold(
      [=](auto acc, auto spec) -> AlVal {
        const auto [okc, lines] = xcb_check_form_pre(
          form,
          al_narrow<std::string>(spec),
          tag,
          level,
          declass,
          rt_tbls,
          true,
          aerr,
          rt_mode
        );
        (void)(xav_list_fold(
          [=](auto a, auto l) -> AlVal {
            (void)(al_print(l));
            return a;
          },
          nullptr,
          lines
        ));
        if (al_truthy(okc)) {
          return al_cons(al_fx_add(al_head(acc), int64_t{1}), al_tail(acc));
        } else {
          return al_cons(al_head(acc), al_fx_add(al_tail(acc), int64_t{1}));
        }
      },
      al_cons(int64_t{0}, int64_t{0}),
      specs
    );
  }
}

/// Run every spec against one unprivileged dump file; returns (pair passed failed) report counts.
// effects: (!io !fs-ro !try)
[[nodiscard]] AlVal xcb_run_dump(std::string path, std::vector<AlVal> specs, std::string tag, std::string level, std::vector<AlVal> declass, std::vector<AlVal> rt_tbls) {
  return xcb_run_dump_opts(path, specs, tag, level, declass, rt_tbls, false);
}

/// CT mode over a source file: dump -O1 and -O2 AIR-L/MIR with the compiler, then check both: (pair passed failed).
/// With a64-p the dumps carry post-RA AArch64 MIR and the report tags are a64-O1 / a64-O2.
// effects: (!io !fs-ro !exec !try)
[[nodiscard]] AlVal xcb_run_file(std::string comp, std::string src, std::string td, std::vector<AlVal> specs, std::string level, std::vector<AlVal> declass, bool a64_p) {
  const auto rt_tbls = xav_make_rt_tables();
  const auto pre = (a64_p ? "a64-" : "");
  const auto t1 = al_cat(pre, "O1");
  const auto t2 = al_cat(pre, "O2");
  const auto p1 = xav_path_join(td, al_cat(pre, "ct_o1.airdump"));
  const auto p2 = xav_path_join(td, al_cat(pre, "ct_o2.airdump"));
  const auto [ok1, m1] = xav_run_cmd(
    al_list(
      comp,
      "--call",
      (a64_p ? "xa-dump-air-a64-mir-to" : "xa-dump-air-mir-to"),
      "--aln-file-arg",
      src,
      "--arg",
      p1
    ),
    al_cat("dump-air ", t1)
  );
  if (al_is_null(ok1)) {
    (void)(al_print(al_cat("CT-CHECK FAIL [", t1, "] ", m1)));
    return al_cons(int64_t{0}, int64_t{1});
  } else {
    const auto [ok2, m2] = xav_run_cmd(
      al_list(
        comp,
        "--call",
        (a64_p ? "xa-dump-air-a64-mir-o2-to" : "xa-dump-air-mir-o2-to"),
        "--aln-file-arg",
        src,
        "--arg",
        p2
      ),
      al_cat("dump-air ", t2)
    );
    if (al_is_null(ok2)) {
      (void)(al_print(al_cat("CT-CHECK FAIL [", t2, "] ", m2)));
      return al_cons(int64_t{0}, int64_t{1});
    } else {
      const auto r1 = xcb_run_dump(p1, specs, t1, level, declass, rt_tbls);
      const auto r2 = xcb_run_dump(p2, specs, t2, level, declass, rt_tbls);
      return al_cons(al_fx_add(al_head(r1), al_head(r2)), al_fx_add(al_tail(r1), al_tail(r2)));
    }
  }
}

