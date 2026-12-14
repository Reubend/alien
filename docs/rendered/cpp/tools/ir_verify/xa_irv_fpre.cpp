// [Alien pure view (cpp) | 133 fns, 0 structs | 4 effectful]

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
inline std::string al_sha256(const std::string&) { return std::string(32, '\0'); }
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}
inline std::string al_bytes_byte(int64_t b) { return std::string(1, static_cast<char>(b & 255)); }
inline std::string al_bytes_u32(int64_t) { return std::string(4, '\0'); }
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
inline AlVal al_parse_lisp(const std::string&) { return {}; }
inline std::string al_read_file(const std::string&) { return {}; }
inline AlVal al_write_file(const std::string&, const std::string&) { return nullptr; }

[[nodiscard]] std::string xav_fp_check_roots_loop(std::vector<AlVal> ks, AlMap iset);
[[nodiscard]] std::string xav_fpre_verify_image_body(std::string elf, auto form0, std::string comp, std::string td, std::vector<AlVal> iv, int64_t niv, int64_t vbase, int64_t text_end, int64_t data_off, int64_t dv, int64_t data_filesz, int64_t data_memsz, int64_t rw_end, std::vector<AlVal> det_it, int64_t g_fma, int64_t g_f16, int64_t g_sha, int64_t sse_st, auto dargs_cl, auto iargs_cl, auto dobjs_cl, auto drefs_cl, auto roots_cl);
[[nodiscard]] std::string xav_fpre_verify_image_tail(std::string elf, auto form0, std::vector<AlVal> iv, int64_t niv, int64_t vbase, int64_t text_end, int64_t data_off, int64_t dv, int64_t data_filesz, int64_t rw_end, std::vector<AlVal> det_it, int64_t g_fma, int64_t g_f16, int64_t g_s41, int64_t g_512, int64_t sse_st, std::vector<AlVal> dranges, auto drefs_cl, auto roots_cl, std::vector<AlVal> core_r, std::vector<AlVal> err_r, AlMap fpre_m);
[[nodiscard]] std::string xav_fp_u_run_cases(std::vector<AlVal> cs);

/// Read unsigned byte at offset `p` in `s`.
// local
[[nodiscard]] int64_t xav_fp_u8(std::string s, int64_t p) {
  return al_at(s, p);
}

/// Read signed 8-bit integer at offset `p` in `s`.
// local
[[nodiscard]] int64_t xav_fp_i8(std::string s, int64_t p) {
  const auto b = al_at(s, p);
  if (b >= int64_t{128}) {
    return al_fx_sub(b, int64_t{256});
  } else {
    return b;
  }
}

/// Read unsigned 32-bit little-endian integer at offset `p` in `s`.
// local
[[nodiscard]] int64_t xav_fp_u32(std::string s, int64_t p) {
  return (al_at(s, p) | (al_shl(al_at(s, al_fx_add(p, int64_t{1})), int64_t{8}) | (al_shl(al_at(s, al_fx_add(p, int64_t{2})), int64_t{16}) | al_shl(al_at(s, al_fx_add(p, int64_t{3})), int64_t{24}))));
}

/// Read signed 32-bit little-endian integer at offset `p` in `s`.
// local
[[nodiscard]] int64_t xav_fp_i32(std::string s, int64_t p) {
  const auto u = xav_fp_u32(s, p);
  if (u >= int64_t{2147483648LL}) {
    return al_fx_sub(u, int64_t{4294967296LL});
  } else {
    return u;
  }
}

/// Read unsigned 64-bit little-endian word at offset `p` in `s` (returns big int if >= 2^61).
// local
[[nodiscard]] AlVal xav_fp_u64(std::string s, int64_t p) {
  return (xav_fp_u32(s, p) + (xav_fp_u32(s, al_fx_add(p, int64_t{4})) * int64_t{4294967296LL}));
}

/// Convert a raw byte string to lowercase hexadecimal.
// local
[[nodiscard]] std::string xav_fp_hex_loop(std::string s, int64_t i, int64_t n, std::vector<AlVal> acc) {
  if (i >= n) {
    return al_string_join(al_reverse(acc), "");
  } else {
    const auto b = al_at(s, i);
    const auto dig = "0123456789abcdef";
    const auto hi = al_sub(dig, al_shr(b, int64_t{4}), al_fx_add(al_shr(b, int64_t{4}), int64_t{1}));
    const auto lo = al_sub(dig, (b & int64_t{15}), al_fx_add((b & int64_t{15}), int64_t{1}));
    return xav_fp_hex_loop(s, al_fx_add(i, int64_t{1}), n, al_cons(al_cat(hi, lo), acc));
  }
}

/// Genuine SHA-256 lowercase 64-char hex digest of raw bytes `s` for item MACH-SHA binding.
// local
[[nodiscard]] std::string xav_fp_sha256_hex(std::string s) {
  return xav_fp_hex_loop(al_sha256(s), int64_t{0}, int64_t{32}, {});
}

/// Decode one hex nibble character to 0..15.
// local
[[nodiscard]] int64_t xav_fp_hex_nib(int64_t c) {
  if ((c >= int64_t{48}) && (c <= int64_t{57})) {
    return al_fx_sub(c, int64_t{48});
  } else if ((c >= int64_t{97}) && (c <= int64_t{102})) {
    return al_fx_sub(c, int64_t{87});
  } else {
    return al_fx_sub(c, int64_t{55});
  }
}

/// Binary search sorted item vector `#(name kind start end extra sha edges)` for `va` in `[start, end)`.
// local
[[nodiscard]] AlVal xav_fp_find_item(std::vector<AlVal> iv, int64_t lo, int64_t hi, int64_t va) {
  if (lo >= hi) {
    return nullptr;
  } else {
    const auto mid = al_shr(al_fx_add(lo, hi), int64_t{1});
    const auto it = al_at(iv, mid);
    const auto st = al_at_c<2>(it);
    const auto en = al_at_c<3>(it);
    if (va < st) {
      return xav_fp_find_item(iv, lo, mid, va);
    } else if (va >= en) {
      return xav_fp_find_item(iv, al_fx_add(mid, int64_t{1}), hi, va);
    } else {
      return it;
    }
  }
}

/// True when `va` lies inside the 8-byte flag word `[g, g + 8)`.
// local
[[nodiscard]] bool xav_fp_in_flag_p(auto va, int64_t g) {
  return ((va >= g) && (va < (g + int64_t{8})));
}

/// True when `[va, va + w)` overlaps `[g, g + 8)`.
// local
[[nodiscard]] bool xav_fp_overlap_flag_p(auto va, int64_t w, int64_t g) {
  return ((va < (g + int64_t{8})) && ((va + w) > g));
}

/// True when bytes `[p, end)` of `s` are decoded x86-64 alignment padding (nop, 66 90, 0f 1f ..., int3).
// local
[[nodiscard]] bool xav_fp_pad_bytes_p(std::string s, int64_t p, int64_t end) {
  if (p >= end) {
    return true;
  } else {
    const auto b0 = al_at(s, p);
    if ((b0 == int64_t{144}) || (b0 == int64_t{204})) {
      return xav_fp_pad_bytes_p(s, al_fx_add(p, int64_t{1}), end);
    } else if ((b0 == int64_t{102}) &&
      (al_fx_add(p, int64_t{1}) < end) &&
      (al_at(s, al_fx_add(p, int64_t{1})) == int64_t{144})) {
      return xav_fp_pad_bytes_p(s, al_fx_add(p, int64_t{2}), end);
    } else if ((b0 == int64_t{15}) &&
      (al_fx_add(p, int64_t{2}) < end) &&
      (al_at(s, al_fx_add(p, int64_t{1})) == int64_t{31})) {
      const auto mrm = al_at(s, al_fx_add(p, int64_t{2}));
      const auto mod = al_shr(mrm, int64_t{6});
      const auto rm = (mrm & int64_t{7});
      const auto sib = (((mod < int64_t{3}) && (rm == int64_t{4})) ? int64_t{1} : int64_t{0});
      const auto disp = [&]() -> AlVal {
        if (mod == int64_t{1}) {
          return int64_t{1};
        } else if ((mod == int64_t{2}) || ((mod == int64_t{0}) && (rm == int64_t{5}))) {
          return int64_t{4};
        } else {
          return int64_t{0};
        }
      }();
      const auto nxt = al_fx_add(p, al_fx_add(int64_t{3}, al_fx_add(sib, disp)));
      if (nxt <= end) {
        return xav_fp_pad_bytes_p(s, nxt, end);
      } else {
        return false;
      }
    } else if ((b0 == int64_t{102}) &&
      (al_fx_add(p, int64_t{2}) < end) &&
      (al_at(s, al_fx_add(p, int64_t{1})) == int64_t{15}) &&
      (al_at(s, al_fx_add(p, int64_t{2})) == int64_t{31})) {
      return xav_fp_pad_bytes_p(s, al_fx_add(p, int64_t{1}), end);
    } else if ((b0 == int64_t{102}) &&
      (al_fx_add(p, int64_t{3}) < end) &&
      (al_at(s, al_fx_add(p, int64_t{1})) == int64_t{46}) &&
      (al_at(s, al_fx_add(p, int64_t{2})) == int64_t{15}) &&
      (al_at(s, al_fx_add(p, int64_t{3})) == int64_t{31})) {
      return xav_fp_pad_bytes_p(s, al_fx_add(p, int64_t{2}), end);
    } else {
      return false;
    }
  }
}

/// True when padding bytes `[p, end)` can fall through (no `int3` byte 0xCC in the padding span).
// local
[[nodiscard]] bool xav_fp_pad_falls_through_p(std::string s, int64_t p, int64_t end) {
  if (p >= end) {
    return true;
  } else if (al_at(s, p) == int64_t{204}) {
    return false;
  } else {
    return xav_fp_pad_falls_through_p(s, al_fx_add(p, int64_t{1}), end);
  }
}

/// Canonical 527-byte hex skeleton of `m4b_detect_cpu_features` with zeroed 4-byte open relocation fields.
// local
[[nodiscard]] std::string xav_fp_det_canon_hex() {
  return al_cat("e80000000053b8000000004889050000000048890500000000488905000000000fa24989c04983f8010f82de010000b8010000000fa24989c94d89ca", "4981e2000000384981fa00000038755a4831c90f01d04883e0064883f806754a4c8b1d000000004983fb007431498b0b4983c3084883f90074244c8d", "1500000000480fb601490fb6124839d075df4883f80074164883c1014983c201ebe3b801000000488905000000004983f8070f825d0100004d89ca49", "81e2001000184981fa001000180f85af0000004831c90f01d04883e0064883f8060f859b000000b8070000004831c90fa2f6c3200f84880000004c8b", "1d000000004983fb007431498b0b4983c3084883f90074244c8d1500000000480fb601490fb6124839d075df4883f80074544883c1014983c201ebe3", "4c8b1d000000004983fb007431498b0b4983c3084883f90074244c8d1500000000480fb601490fb6124839d075df4883f80074164883c1014983c201", "ebe3b801000000488905000000004d89ca4981e2000208004981fa000208000f8580000000b8070000004831c90fa248f7c3000000200f8469000000", "4c8b05000000004983f80074504d8b084983f90074474983c0084c8d150000000041bb100000004983fb00741b490fb601490fb6124839d075d34983", "c1014983c2014983eb01ebdf490fb6014883f831750b490fb641014883f800740cb801000000488905000000005bc3");
}

/// Open 4-byte relocation field offsets within the 527-byte `m4b_detect_cpu_features` body.
// local
[[nodiscard]] std::vector<AlVal> xav_fp_det_open_offs() {
  return sexp(
    int64_t{1},
    int64_t{14},
    int64_t{21},
    int64_t{28},
    int64_t{95},
    int64_t{121},
    int64_t{162},
    int64_t{241},
    int64_t{267},
    int64_t{303},
    int64_t{329},
    int64_t{370},
    int64_t{423},
    int64_t{449},
    int64_t{521}
  );
}

/// Canonical 408-byte hex skeleton of `m4b_detect_sse42` with zeroed 4-byte open fields at offsets 33, 180, 197, 374.
// local
[[nodiscard]] std::string xav_fp_sse42_canon_hex() {
  return al_cat("53b8010000004831c90fa25bb80200000048f7c1000010000f84550100004c8b05000000004983f800745c4d8b084983f90074534983c0084c8d153c", "01000041bb0f0000004983fb00741b490fb601490fb6124839d075d34983c1014983c2014983eb01ebdf490fb6014883f83175bb490fb641014883f8", "007402ebaeb802000000e9ec000000b801000000f6c1020f84de000000b8030000004989ca4981e2000000184981fa000000180f85c20000004c8b05", "0000000041f6c0080f85ac0000004c8b05000000004983f80074594d8b084983f90074504983c0084c8d15a700000041bb0e0000004983fb00741b49", "0fb601490fb6124839d075d34983c1014983c2014983eb01ebdf490fb6014883f83175bb490fb641014883f8007402ebaeb803000000eb4b53b80000", "00000fa24883f80772304831c90f01d04883e0064883f8067520b8070000004831c90fa2f6c320741148f7c10004000074085bb807000000eb0d5bb8", "03000000eb05b80b00000048890500000000c3414c49454e5f4e4f5f53534534323d414c49454e5f4e4f5f415658323d");
}

/// True when offset `i` lies inside one of the 4-byte open relocation fields `opens`.
// local
[[nodiscard]] bool xav_fp_in_open_p(int64_t i, std::vector<AlVal> opens) {
  if (al_list_empty(opens)) {
    return false;
  } else if ((i >= al_head(opens)) && (i < al_fx_add(al_head(opens), int64_t{4}))) {
    return true;
  } else {
    return xav_fp_in_open_p(i, al_tail(opens));
  }
}

/// Compare every pinned byte of a skeleton of length `n` against hex string `hex`, skipping `opens`.
// local
[[nodiscard]] bool xav_fp_match_skel(std::string elf, int64_t foff, std::string hex, std::vector<AlVal> opens, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else if (xav_fp_in_open_p(i, opens)) {
    return xav_fp_match_skel(elf, foff, hex, opens, al_fx_add(i, int64_t{1}), n);
  } else {
    const auto want = (al_shl(xav_fp_hex_nib(al_at(hex, al_fx_mul(int64_t{2}, i))), int64_t{4}) | xav_fp_hex_nib(al_at(hex, al_fx_add(al_fx_mul(int64_t{2}, i), int64_t{1}))));
    if (al_at(elf, al_fx_add(foff, i)) == want) {
      return xav_fp_match_skel(elf, foff, hex, opens, al_fx_add(i, int64_t{1}), n);
    } else {
      return false;
    }
  }
}

/// Resolve a 4-byte RIP-relative displacement at offset `off` inside an item starting at `va`/`foff`.
// local
[[nodiscard]] int64_t xav_fp_det_rip(std::string elf, int64_t va, int64_t foff, int64_t off) {
  return al_fx_add(al_fx_add(va, al_fx_add(off, int64_t{4})), xav_fp_i32(elf, al_fx_add(foff, off)));
}

/// Verify pinned 408-byte `m4b_detect_sse42` body and its four open fields (`rt_cli_envp` x2, `rt_has_sse42` x2).
// local
[[nodiscard]] std::string xav_fp_check_sse42(std::string elf, int64_t vbase, int64_t dv, int64_t fb_end, AlVal sse_it, int64_t envp_va, int64_t g_fma, int64_t g_f16, int64_t g_sha) {
  if (al_is_null(sse_it) || (!(al_eq(al_at_c<1>(sse_it), al_sym("stub"))))) {
    return "missing canonical m4b_detect_sse42 stub";
  } else {
    const auto va = al_at_c<2>(sse_it);
    const auto en = al_at_c<3>(sse_it);
    const auto foff = al_fx_sub(va, vbase);
    if (!(al_fx_sub(en, va) == int64_t{408})) {
      return "m4b_detect_sse42 length differs from canonical 408 bytes";
    } else if (!(xav_fp_match_skel(
      elf,
      foff,
      xav_fp_sse42_canon_hex(),
      sexp(int64_t{33}, int64_t{180}, int64_t{197}, int64_t{374}),
      int64_t{0},
      int64_t{408}
    ))) {
      return "m4b_detect_sse42 bytes or internal CFG differ from canonical";
    } else {
      const auto e1_va = xav_fp_det_rip(elf, va, foff, int64_t{33});
      const auto g_sse_r = xav_fp_det_rip(elf, va, foff, int64_t{180});
      const auto e2_va = xav_fp_det_rip(elf, va, foff, int64_t{197});
      const auto g_sse = xav_fp_det_rip(elf, va, foff, int64_t{374});
      if ((!(e1_va == envp_va)) || (!(e2_va == envp_va))) {
        return "m4b_detect_sse42 rt_cli_envp target disagrees with detector";
      } else if (!(g_sse_r == g_sse)) {
        return "m4b_detect_sse42 rt_has_sse42 load and store targets disagree";
      } else if (!((g_sse & int64_t{7}) == int64_t{0})) {
        return "m4b_detect_sse42 flag word is not 8-byte aligned";
      } else if ((g_sse < dv) || (al_fx_add(g_sse, int64_t{8}) > fb_end)) {
        return "m4b_detect_sse42 flag word is not file-backed in RW data";
      } else if ((g_sse == g_fma) || (g_sse == g_f16) || (g_sse == g_sha)) {
        return "m4b_detect_sse42 flag word overlaps FMA/F16C/SHA-NI guard flags";
      } else {
        return "";
      }
    }
  }
}

/// Verify canonical `m4b_detect_cpu_features` + its sole callee `m4b_detect_sse42`; return `#(err g-fma g-f16 g-sha sse-st)`.
// local
[[nodiscard]] std::vector<AlVal> xav_fp_check_detector(std::string elf, int64_t vbase, int64_t data_off, int64_t dv, int64_t data_filesz, int64_t data_memsz, std::vector<AlVal> iv, int64_t niv, std::vector<AlVal> det_it) {
  const auto va = al_at_c<2>(det_it);
  const auto en = al_at_c<3>(det_it);
  const auto foff = al_fx_sub(va, vbase);
  const auto rw_end = al_fx_add(dv, data_memsz);
  const auto fb_end = al_fx_add(dv, data_filesz);
  if (!(al_fx_sub(en, va) == int64_t{527})) {
    return std::vector<AlVal>{
      "m4b_detect_cpu_features length differs from canonical 527 bytes",
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
    };
  } else if (!(xav_fp_match_skel(
    elf,
    foff,
    xav_fp_det_canon_hex(),
    xav_fp_det_open_offs(),
    int64_t{0},
    int64_t{527}
  ))) {
    return std::vector<AlVal>{
      "m4b_detect_cpu_features bytes or internal CFG displacements differ from canonical",
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
    };
  } else {
    const auto sse_va = xav_fp_det_rip(elf, va, foff, int64_t{1});
    const auto sse_it = xav_fp_find_item(iv, int64_t{0}, niv, sse_va);
    const auto z_fma = xav_fp_det_rip(elf, va, foff, int64_t{14});
    const auto z_f16 = xav_fp_det_rip(elf, va, foff, int64_t{21});
    const auto z_sha = xav_fp_det_rip(elf, va, foff, int64_t{28});
    const auto g_f16 = xav_fp_det_rip(elf, va, foff, int64_t{162});
    const auto g_fma = xav_fp_det_rip(elf, va, foff, int64_t{370});
    const auto g_sha = xav_fp_det_rip(elf, va, foff, int64_t{521});
    const auto e1 = xav_fp_det_rip(elf, va, foff, int64_t{95});
    const auto e2 = xav_fp_det_rip(elf, va, foff, int64_t{241});
    const auto e3 = xav_fp_det_rip(elf, va, foff, int64_t{303});
    const auto e4 = xav_fp_det_rip(elf, va, foff, int64_t{423});
    const auto s1 = xav_fp_det_rip(elf, va, foff, int64_t{121});
    const auto s2 = xav_fp_det_rip(elf, va, foff, int64_t{267});
    const auto s3 = xav_fp_det_rip(elf, va, foff, int64_t{329});
    const auto s4 = xav_fp_det_rip(elf, va, foff, int64_t{449});
    if (al_is_null(sse_it) || (!(sse_va == al_at_c<2>(sse_it)))) {
      return std::vector<AlVal>{
        "m4b_detect_cpu_features leading call does not target a stub start",
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
      };
    } else if (!((z_fma == g_fma) && (z_f16 == g_f16) && (z_sha == g_sha))) {
      return std::vector<AlVal>{
        "m4b_detect_cpu_features zero-store and set-to-1 store targets disagree",
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
      };
    } else if (!((e1 == e2) && (e2 == e3) && (e3 == e4))) {
      return std::vector<AlVal>{
        "m4b_detect_cpu_features rt_cli_envp loads disagree",
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
      };
    } else if (!(((g_fma & int64_t{7}) == int64_t{0}) &&
      ((g_f16 & int64_t{7}) == int64_t{0}) &&
      ((g_sha & int64_t{7}) == int64_t{0}))) {
      return std::vector<AlVal>{
        "detector flag word is not 8-byte aligned",
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
      };
    } else if (!((g_fma >= dv) &&
      (al_fx_add(g_fma, int64_t{8}) <= fb_end) &&
      (g_f16 >= dv) &&
      (al_fx_add(g_f16, int64_t{8}) <= fb_end) &&
      (g_sha >= dv) &&
      (al_fx_add(g_sha, int64_t{8}) <= fb_end))) {
      return std::vector<AlVal>{
        "detector flag word is not file-backed in RW data",
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
      };
    } else if ((g_fma == g_f16) || (g_fma == g_sha) || (g_f16 == g_sha)) {
      return std::vector<AlVal>{
        "detector flag words overlap each other",
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
      };
    } else if (xav_fp_in_flag_p(e1, g_fma) ||
      xav_fp_in_flag_p(e1, g_f16) ||
      xav_fp_in_flag_p(s1, g_fma) ||
      xav_fp_in_flag_p(s1, g_f16) ||
      xav_fp_in_flag_p(s2, g_fma) ||
      xav_fp_in_flag_p(s2, g_f16) ||
      xav_fp_in_flag_p(s3, g_fma) ||
      xav_fp_in_flag_p(s3, g_f16) ||
      xav_fp_in_flag_p(s4, g_fma) ||
      xav_fp_in_flag_p(s4, g_f16) ||
      (e1 < dv) ||
      (e1 >= rw_end) ||
      (s1 < dv) ||
      (s1 >= rw_end) ||
      (s2 < dv) ||
      (s2 >= rw_end) ||
      (s3 < dv) ||
      (s3 >= rw_end) ||
      (s4 < dv) ||
      (s4 >= rw_end)) {
      return std::vector<AlVal>{
        "detector envp or override string reference overlaps a flag or leaves RW data",
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
      };
    } else if (!(al_equal(xav_fp_u64(elf, al_fx_add(data_off, al_fx_sub(g_fma, dv))), int64_t{0}) &&
      al_equal(xav_fp_u64(elf, al_fx_add(data_off, al_fx_sub(g_f16, dv))), int64_t{0}))) {
      return std::vector<AlVal>{
        "detector flag word is nonzero in initial ELF image bytes",
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
      };
    } else {
      const auto se = xav_fp_check_sse42(elf, vbase, dv, fb_end, sse_it, e1, g_fma, g_f16, g_sha);
      if (al_equal(se, "")) {
        return std::vector<AlVal>{"", g_fma, g_f16, g_sha, sse_va};
      } else {
        return std::vector<AlVal>{se, int64_t{0}, int64_t{0}, int64_t{0}, int64_t{0}};
      }
    }
  }
}

/// Locate the single canonical detector item reached by a direct `call` from `_start` (never by name string).
// local
[[nodiscard]] AlVal xav_fp_find_det_from_start(std::vector<AlVal> insts, int64_t i, int64_t n, std::vector<AlVal> iv, int64_t niv, std::string elf, int64_t vbase) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_at(insts, i);
    const auto kd = al_at_c<2>(ins);
    const auto tgt = al_at_c<3>(ins);
    if (al_eq(kd, al_sym("call"))) {
      const auto tit = xav_fp_find_item(iv, int64_t{0}, niv, tgt);
      if ((!al_is_null(tit)) &&
        al_eq(al_at_c<1>(tit), al_sym("stub")) &&
        (tgt == al_at_c<2>(tit)) &&
        (al_fx_sub(al_at_c<3>(tit), al_at_c<2>(tit)) == int64_t{527}) &&
        xav_fp_match_skel(
          elf,
          al_fx_sub(al_at_c<2>(tit), vbase),
          xav_fp_det_canon_hex(),
          xav_fp_det_open_offs(),
          int64_t{0},
          int64_t{527}
        )) {
        return tit;
      } else {
        return xav_fp_find_det_from_start(insts, al_fx_add(i, int64_t{1}), n, iv, niv, elf, vbase);
      }
    } else {
      return xav_fp_find_det_from_start(insts, al_fx_add(i, int64_t{1}), n, iv, niv, elf, vbase);
    }
  }
}

/// Validate `(data-objs ...)` bounds, disjointness, unique names (disjoint from `iset`), and map `sym -> (base . size)`.
// local
[[nodiscard]] std::vector<AlVal> xav_fp_parse_data_objs(std::vector<AlVal> objs, int64_t dv, int64_t rw_end, int64_t prev_end, AlMap iset, AlMap m, std::vector<AlVal> ranges) {
  if (al_list_empty(objs)) {
    return std::vector<AlVal>{"", m, al_reverse(ranges)};
  } else {
    const auto o = al_head(objs);
    if (!(al_is_pair(o) &&
      (xav_list_len(o) == int64_t{3}) &&
      al_is_str(al_nth(int64_t{0}, o)) &&
      al_truthy(fixnump(al_nth(int64_t{1}, o))) &&
      al_truthy(fixnump(al_nth(int64_t{2}, o))))) {
      return std::vector<AlVal>{"malformed data-objs entry", m, nullptr};
    } else {
      const auto nm = al_nth(int64_t{0}, o);
      const auto base = al_nth(int64_t{1}, o);
      const auto sz = al_nth(int64_t{2}, o);
      const auto en = al_fx_add(base, sz);
      if (al_has(m, nm)) {
        return std::vector<AlVal>{al_cat("duplicate data-objs entry name: ", nm), m, nullptr};
      } else if (al_has(iset, nm)) {
        return std::vector<AlVal>{
          al_cat("data-objs entry name collides with code item: ", nm),
          m,
          nullptr,
        };
      } else if ((sz < int64_t{0}) || (base < dv) || (en > rw_end)) {
        return std::vector<AlVal>{al_cat("data-objs entry out of RW segment bounds: ", nm), m, nullptr};
      } else if ((sz > int64_t{0}) && (base < prev_end)) {
        return std::vector<AlVal>{
          al_cat("data-objs entry overlaps a preceding object: ", nm),
          m,
          nullptr,
        };
      } else {
        return xav_fp_parse_data_objs(
          al_tail(objs),
          dv,
          rw_end,
          al_if((sz > int64_t{0}), [&]() { return en; }, [&]() { return prev_end; }),
          iset,
          al_put(m, nm, al_cons(base, sz)),
          al_if((sz > int64_t{0}), [&]() { return al_cons(al_cons(base, en), ranges); }, [&]() { return ranges; })
        );
      }
    }
  }
}

/// Rebuild relocated runtime BSS `(sym base size)` entries from `rt-bss-lbls` (`((sym off) ...)`) and `rt-bss-base`.
// local
[[nodiscard]] std::vector<AlVal> xav_fp_build_rt_bss_objs(std::vector<AlVal> lbls, int64_t rt_bss_base, int64_t rt_bss_size, std::vector<AlVal> acc) {
  if (al_list_empty(lbls)) {
    return al_reverse(acc);
  } else {
    const auto e = al_head(lbls);
    const auto nxt = al_tail(lbls);
    const auto off = al_nth(int64_t{1}, e);
    const auto end = al_if(al_list_empty(nxt), [&]() { return rt_bss_size; }, [&]() { return al_nth(int64_t{1}, al_head(nxt)); });
    return xav_fp_build_rt_bss_objs(
      nxt,
      rt_bss_base,
      rt_bss_size,
      al_cons(al_list(al_nth(int64_t{0}, e), al_fx_add(rt_bss_base, off), al_fx_sub(end, off)), acc)
    );
  }
}

/// Check that list `xs` starts with exact prefix `pfx`, returning `(ok . remainder)`.
// local
[[nodiscard]] std::pair<bool, std::vector<AlVal>> xav_fp_match_prefix(std::vector<AlVal> xs, std::vector<AlVal> pfx) {
  if (al_list_empty(pfx)) {
    return std::pair<bool, std::vector<AlVal>>{true, xs};
  } else if (al_list_empty(xs)) {
    return std::pair<bool, std::vector<AlVal>>{nullptr, nullptr};
  } else if (al_equal(al_head(xs), al_head(pfx))) {
    return xav_fp_match_prefix(al_tail(xs), al_tail(pfx));
  } else {
    return std::pair<bool, std::vector<AlVal>>{nullptr, nullptr};
  }
}

/// Check that middle user data-objs lie strictly in `[min-va, max-va]` and end with exact `suffix`.
// local
[[nodiscard]] std::string xav_fp_check_mid_and_suffix(std::vector<AlVal> xs, int64_t nrem, int64_t nsuf, int64_t min_va, int64_t max_va, std::vector<AlVal> suf) {
  if (nrem < nsuf) {
    return "data-objs missing relocated runtime BSS suffix";
  } else if (nrem == nsuf) {
    if (al_equal(xs, suf)) {
      return "";
    } else {
      return "data-objs relocated runtime BSS entries do not match rebuilt layout";
    }
  } else {
    const auto o = al_head(xs);
    const auto base = al_nth(int64_t{1}, o);
    const auto sz = al_nth(int64_t{2}, o);
    if ((base < min_va) || (al_fx_add(base, sz) > max_va)) {
      return al_cat("data-objs user entry overlaps runtime region: ", al_nth(int64_t{0}, o));
    } else {
      return xav_fp_check_mid_and_suffix(
        al_tail(xs),
        al_fx_sub(nrem, int64_t{1}),
        nsuf,
        min_va,
        max_va,
        suf
      );
    }
  }
}

/// Verify `data-objs` against independently rebuilt runtime file-backed + relocated BSS objects and detector flags.
// local
[[nodiscard]] std::string xav_fp_check_grounded_dobjs(std::vector<AlVal> dobjs, AlMap m, int64_t dv, int64_t fb_end, int64_t rw_end, std::vector<AlVal> rt_fb, int64_t rtdsz, int64_t rt_bss_sz, std::vector<AlVal> rt_bss_lbls, int64_t g_fma, int64_t g_f16, int64_t g_sha) {
  const auto pr = xav_fp_match_prefix(dobjs, rt_fb);
  const auto rt_bss_base = al_fx_sub(rw_end, rt_bss_sz);
  const auto want_suf = xav_fp_build_rt_bss_objs(rt_bss_lbls, rt_bss_base, rt_bss_sz, {});
  const auto fma = al_get(m, "rt_has_avx2_fma");
  const auto f16 = al_get(m, "rt_has_f16c");
  const auto sha = al_get(m, "rt_has_sha_ni");
  const auto s41 = al_get(m, "rt_has_sse41");
  const auto a512 = al_get(m, "rt_has_avx512vl_dq");
  const auto rs = al_get(m, "rt_static_roots_start");
  const auto re = al_get(m, "rt_static_roots_end");
  if (!al_truthy(al_head(pr))) {
    return "data-objs runtime file-backed prefix does not match rebuilt runtime data layout";
  } else if (rt_bss_base < fb_end) {
    return "data-objs relocated runtime BSS extends into file-backed data";
  } else if (al_is_null(fma) || (!(al_head(fma) == g_fma)) || (!(al_tail(fma) == int64_t{8}))) {
    return "data-objs missing dedicated 8-byte rt_has_avx2_fma at detector address";
  } else if (al_is_null(f16) || (!(al_head(f16) == g_f16)) || (!(al_tail(f16) == int64_t{8}))) {
    return "data-objs missing dedicated 8-byte rt_has_f16c at detector address";
  } else if (al_is_null(sha) || (!(al_head(sha) == g_sha)) || (!(al_tail(sha) == int64_t{8}))) {
    return "data-objs missing dedicated 8-byte rt_has_sha_ni at detector address";
  } else if ((!al_is_null(s41)) &&
    ((!(al_tail(s41) == int64_t{8})) ||
      (!((al_head(s41) & int64_t{7}) == int64_t{0})) ||
      (al_head(s41) < dv) ||
      (al_fx_add(al_head(s41), int64_t{8}) > fb_end) ||
      (al_head(s41) == g_fma) ||
      (al_head(s41) == g_f16) ||
      (al_head(s41) == g_sha))) {
    return "data-objs invalid rt_has_sse41 guard flag entry";
  } else if ((!al_is_null(a512)) &&
    ((!(al_tail(a512) == int64_t{8})) ||
      (!((al_head(a512) & int64_t{7}) == int64_t{0})) ||
      (al_head(a512) < dv) ||
      (al_fx_add(al_head(a512), int64_t{8}) > fb_end) ||
      (al_head(a512) == g_fma) ||
      (al_head(a512) == g_f16) ||
      (al_head(a512) == g_sha) ||
      ((!al_is_null(s41)) && (al_head(a512) == al_head(s41))))) {
    return "data-objs invalid rt_has_avx512vl_dq guard flag entry";
  } else if (al_is_pair(rs) &&
    al_is_pair(re) &&
    (((g_fma >= al_head(rs)) && (g_fma < al_head(re))) ||
      ((g_f16 >= al_head(rs)) && (g_f16 < al_head(re))) ||
      ((!al_is_null(s41)) && (al_head(s41) >= al_head(rs)) && (al_head(s41) < al_head(re))) ||
      ((!al_is_null(a512)) && (al_head(a512) >= al_head(rs)) && (al_head(a512) < al_head(re))))) {
    return "guard flag lies inside GC static root range";
  } else {
    return xav_fp_check_mid_and_suffix(
      al_tail(pr),
      xav_list_len(al_tail(pr)),
      xav_list_len(want_suf),
      al_fx_add(dv, rtdsz),
      rt_bss_base,
      want_suf
    );
  }
}

/// True when `va` lies inside `[base, end]` of some nonempty object in `ranges` (one-past-end permitted).
// local
[[nodiscard]] bool xav_fp_in_data_objs_p(std::vector<AlVal> ranges, int64_t va) {
  if (al_list_empty(ranges)) {
    return false;
  } else if ((va >= al_head(al_head(ranges))) && (va <= al_tail(al_head(ranges)))) {
    return true;
  } else {
    return xav_fp_in_data_objs_p(al_tail(ranges), va);
  }
}

/// Scan every 8-aligned word of `[data-off, data-off + (data-filesz & ~7))`, returning `#(err scan-list)`.
// local
[[nodiscard]] std::vector<AlVal> xav_fp_scan_s_loop(std::string elf, int64_t doff, int64_t dv, int64_t j, int64_t end, std::vector<AlVal> iv, int64_t niv, int64_t vbase, int64_t text_end, int64_t g_fma, int64_t g_f16, int64_t g_s41, int64_t g_512, std::vector<AlVal> acc) {
  if (j >= end) {
    return std::vector<AlVal>{"", al_reverse(acc)};
  } else {
    const auto w = xav_fp_u64(elf, al_fx_add(doff, j));
    if (xav_fp_in_flag_p(w, g_fma) ||
      xav_fp_in_flag_p(w, g_f16) ||
      ((g_s41 > int64_t{0}) && xav_fp_in_flag_p(w, g_s41)) ||
      ((g_512 > int64_t{0}) && xav_fp_in_flag_p(w, g_512))) {
      return std::vector<AlVal>{
        al_cat("data word at ", al_str(al_fx_add(dv, j)), " names a guard flag address"),
        nullptr,
      };
    } else if ((w >= vbase) && (w < al_fx_add(vbase, int64_t{192}))) {
      return std::vector<AlVal>{
        al_cat("data word at ", al_str(al_fx_add(dv, j)), " points into ELF header prefix"),
        nullptr,
      };
    } else if ((w >= al_fx_add(vbase, int64_t{192})) && (w < al_fx_add(vbase, text_end))) {
      const auto it = xav_fp_find_item(iv, int64_t{0}, niv, w);
      if (al_is_null(it)) {
        return std::vector<AlVal>{
          al_cat("data word at ", al_str(al_fx_add(dv, j)), " points into an alignment gap"),
          nullptr,
        };
      } else {
        return xav_fp_scan_s_loop(
          elf,
          doff,
          dv,
          al_fx_add(j, int64_t{8}),
          end,
          iv,
          niv,
          vbase,
          text_end,
          g_fma,
          g_f16,
          g_s41,
          g_512,
          al_cons(al_list(al_fx_add(dv, j), al_at_c<0>(it), w), acc)
        );
      }
    } else {
      return xav_fp_scan_s_loop(
        elf,
        doff,
        dv,
        al_fx_add(j, int64_t{8}),
        end,
        iv,
        niv,
        vbase,
        text_end,
        g_fma,
        g_f16,
        g_s41,
        g_512,
        acc
      );
    }
  }
}

/// Build `(name va)` label pairs from all items in `iv` and all `(sym base size)` entries in `dobjs`.
// local
[[nodiscard]] std::vector<AlVal> xav_fp_collect_lbl_pairs(std::vector<AlVal> iv, int64_t i, int64_t n, std::vector<AlVal> dobjs, std::vector<AlVal> acc) {
  if (i < n) {
    const auto it = al_at(iv, i);
    return xav_fp_collect_lbl_pairs(
      iv,
      al_fx_add(i, int64_t{1}),
      n,
      dobjs,
      al_cons(al_list(al_at_c<0>(it), al_at_c<2>(it)), acc)
    );
  } else if (al_is_pair(dobjs)) {
    const auto o = al_head(dobjs);
    return xav_fp_collect_lbl_pairs(
      iv,
      i,
      n,
      al_tail(dobjs),
      al_cons(al_list(al_nth(int64_t{0}, o), al_nth(int64_t{1}, o)), acc)
    );
  } else {
    return al_reverse(acc);
  }
}

/// Reject raw-byte/data emission ops (`46..50`) or malformed alignment/instruction forms in USER-MIR.
/// Allows pure canonical NOP alignment ops `51` (`(51)`) and `191` (`(191)` or `(191 n)` with `0 <= n <= 31`).
// local
[[nodiscard]] bool xav_fp_user_insts_safe_p(std::vector<AlVal> insts) {
  if (al_list_empty(insts)) {
    return true;
  } else if (!al_is_pair(insts)) {
    return false;
  } else {
    const auto ins = al_head(insts);
    if (!(al_is_pair(ins) && al_truthy(fixnump(al_head(ins))))) {
      return false;
    } else {
      const auto op = al_head(ins);
      if ((op >= int64_t{46}) && (op <= int64_t{50})) {
        return false;
      } else if (op == int64_t{51}) {
        if (al_is_null(al_tail(ins))) {
          return xav_fp_user_insts_safe_p(al_tail(insts));
        } else {
          return false;
        }
      } else if (op == int64_t{191}) {
        if (al_is_null(al_tail(ins)) ||
          (al_is_pair(al_tail(ins)) &&
            al_is_null(al_tail(al_tail(ins))) &&
            al_truthy(fixnump(al_nth(int64_t{1}, ins))) &&
            (al_nth(int64_t{1}, ins) >= int64_t{0}) &&
            (al_nth(int64_t{1}, ins) <= int64_t{31}))) {
          return xav_fp_user_insts_safe_p(al_tail(insts));
        } else {
          return false;
        }
      } else {
        return xav_fp_user_insts_safe_p(al_tail(insts));
      }
    }
  }
}

/// Extract `(flbl insts)` pairs from `USER-MIR`, validating list shape and rejecting raw-byte/malformed alignment ops.
// local
[[nodiscard]] std::pair<bool, std::vector<AlVal>> xav_fp_extract_ufns(AlVal umir, std::vector<AlVal> acc) {
  if (al_is_null(umir)) {
    return std::pair<bool, std::vector<AlVal>>{true, al_reverse(acc)};
  } else if (!al_is_pair(umir)) {
    return std::pair<bool, std::vector<AlVal>>{nullptr, nullptr};
  } else {
    const auto fe = al_head(umir);
    if (!(al_is_pair(fe) &&
      (xav_list_len(fe) >= int64_t{5}) &&
      al_is_str(al_nth(int64_t{0}, fe)) &&
      al_is_pair(al_nth(int64_t{4}, fe)) &&
      xav_fp_user_insts_safe_p(al_nth(int64_t{4}, fe)))) {
      return std::pair<bool, std::vector<AlVal>>{nullptr, nullptr};
    } else {
      return xav_fp_extract_ufns(
        al_tail(umir),
        al_cons(al_list(al_nth(int64_t{0}, fe), al_nth(int64_t{4}, fe)), acc)
      );
    }
  }
}

/// Collect `(rt-name start-va)` pairs for all `rt` items in `iv`.
// local
[[nodiscard]] std::vector<AlVal> xav_fp_collect_rt_items(std::vector<AlVal> iv, int64_t i, int64_t n, std::vector<AlVal> acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    const auto it = al_at(iv, i);
    return xav_fp_collect_rt_items(
      iv,
      al_fx_add(i, int64_t{1}),
      n,
      al_if(al_eq(al_at_c<1>(it), al_sym("rt")), [&]() { return al_cons(al_list(al_at_c<0>(it), al_at_c<2>(it)), acc); }, [&]() { return acc; })
    );
  }
}

/// True when `iv` contains a `'stub` item named `nm`.
// local
[[nodiscard]] bool xav_fp_has_stub_p(std::vector<AlVal> iv, int64_t i, int64_t n, std::string nm) {
  if (i >= n) {
    return false;
  } else if (al_eq(al_at_c<1>(al_at(iv, i)), al_sym("stub")) && al_equal(al_at_c<0>(al_at(iv, i)), nm)) {
    return true;
  } else {
    return xav_fp_has_stub_p(iv, al_fx_add(i, int64_t{1}), n, nm);
  }
}

/// Invoke trusted `xa-m4b-verify-grounding` via `comp` and return `(ok . result-or-err)`.
// local
// effects: (!fs !exec)
[[nodiscard]] std::pair<bool, AlVal> xav_fp_run_grounding(std::string comp, std::string td, AlVal bclo, AlVal jsyms, int64_t dv, int64_t vbase, std::vector<AlVal> lbls, std::vector<AlVal> ufns, std::vector<AlVal> rt_items, bool o2_p, bool cli_main_p, std::vector<AlVal> init_args) {
  const auto req_p = xav_path_join(td, "fpre-ground-req.aln");
  const auto out_p = xav_path_join(td, "fpre-ground-out.sexp");
  const auto body = al_cat(al_format_sexp(bclo), "\n", al_format_sexp(jsyms), "\n", al_str(dv), "\n", al_str(vbase), "\n", al_format_sexp(lbls), "\n", al_format_sexp(ufns), "\n", al_format_sexp(rt_items), "\n", al_format_sexp(al_list(o2_p, cli_main_p)), "\n", al_format_sexp(init_args), "\n");
  (void)(al_write_file(req_p, body));
  const auto [ok, why] = xav_run_cmd(
    al_list(
      comp,
      "--call",
      "xa-m4b-verify-grounding",
      "--aln-file-arg",
      req_p,
      "--out",
      out_p
    ),
    "verify grounding"
  );
  if (!al_truthy(ok)) {
    return std::pair<bool, AlVal>{nullptr, al_cat("trusted grounding failed: ", why)};
  } else {
    const auto forms = al_parse_lisp(al_read_file(out_p));
    if (al_is_pair(forms) &&
      al_is_null(al_tail(forms)) &&
      al_is_pair(al_head(forms)) &&
      (xav_list_len(al_head(forms)) == int64_t{12})) {
      return std::pair<bool, AlVal>{true, al_head(forms)};
    } else {
      return std::pair<bool, AlVal>{nullptr, "malformed grounding response from compiler"};
    }
  }
}

/// Build `flbl -> (reenc-st reenc-len reenc-sha256)` map from grounding `reenc` list.
// local
[[nodiscard]] AlMap xav_fp_reenc_map(std::vector<AlVal> xs, AlMap m) {
  if (al_list_empty(xs)) {
    return m;
  } else {
    const auto e = al_head(xs);
    return xav_fp_reenc_map(al_tail(xs), al_put(m, al_nth(int64_t{0}, e), al_tail(e)));
  }
}

/// Build `rt-name -> (tmpl-len tmpl-sha open-offs)` map from grounding `rt-reenc` list.
// local
[[nodiscard]] AlMap xav_fp_rt_reenc_map(std::vector<AlVal> xs, AlMap m) {
  if (al_list_empty(xs)) {
    return m;
  } else {
    const auto e = al_head(xs);
    return xav_fp_rt_reenc_map(al_tail(xs), al_put(m, al_nth(int64_t{0}, e), al_tail(e)));
  }
}

/// Build `stub-name -> stub-va` map from grounding `stub-vas` list.
// local
[[nodiscard]] AlMap xav_fp_stub_va_map(std::vector<AlVal> xs, AlMap m) {
  if (al_list_empty(xs)) {
    return m;
  } else {
    const auto e = al_head(xs);
    return xav_fp_stub_va_map(al_tail(xs), al_put(m, al_nth(int64_t{0}, e), al_nth(int64_t{1}, e)));
  }
}

/// Verify rebuilt runtime file-backed data bytes match the ELF RW data prefix byte-for-byte.
// local
[[nodiscard]] std::string xav_fp_check_rt_fb_bytes(std::string elf, int64_t data_off, int64_t data_filesz, int64_t rtdsz, std::string want_sha) {
  if ((rtdsz < int64_t{0}) || (rtdsz > data_filesz)) {
    return "rebuilt runtime file-backed data size exceeds ELF data filesz";
  } else if (!(al_equal(xav_fp_sha256_hex(al_sub(elf, data_off, al_fx_add(data_off, rtdsz))), want_sha))) {
    return "ELF runtime file-backed data bytes differ from rebuilt runtime data";
  } else {
    return "";
  }
}

/// Verify every stub item (including `xa_init_program`) matches trusted regenerated bytes byte-for-byte.
// local
[[nodiscard]] std::string xav_fp_check_stub_items(std::vector<AlVal> iv, int64_t i, int64_t n, std::string elf, int64_t vbase, int64_t tramp_end_va, AlMap sv_m, int64_t init_va, int64_t init_len, std::string init_sha, bool seen_init) {
  if (i >= n) {
    if (seen_init) {
      return "";
    } else {
      return "missing xa_init_program stub";
    }
  } else {
    const auto it = al_at(iv, i);
    if (!(al_eq(al_at_c<1>(it), al_sym("stub")))) {
      return xav_fp_check_stub_items(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        elf,
        vbase,
        tramp_end_va,
        sv_m,
        init_va,
        init_len,
        init_sha,
        seen_init
      );
    } else {
      const auto nm = al_at_c<0>(it);
      const auto st = al_at_c<2>(it);
      const auto en = al_at_c<3>(it);
      if (al_equal(nm, "xa_init_program")) {
        const auto r_end = al_fx_add(st, init_len);
        if (seen_init) {
          return "duplicate xa_init_program stub";
        } else if (!(init_va == st)) {
          return "regenerated xa_init_program start VA disagrees with item start";
        } else if ((init_len <= int64_t{0}) || (r_end > en)) {
          return "regenerated xa_init_program exceeds item bounds";
        } else if (!(xav_fp_pad_bytes_p(elf, al_fx_sub(r_end, vbase), al_fx_sub(en, vbase)))) {
          return "non-padding trailing bytes after regenerated xa_init_program";
        } else if (!(al_equal(xav_fp_sha256_hex(al_sub(elf, al_fx_sub(st, vbase), al_fx_sub(r_end, vbase))), init_sha))) {
          return "ELF xa_init_program bytes differ from trusted init generator";
        } else {
          return xav_fp_check_stub_items(
            iv,
            al_fx_add(i, int64_t{1}),
            n,
            elf,
            vbase,
            tramp_end_va,
            sv_m,
            init_va,
            init_len,
            init_sha,
            true
          );
        }
      } else if (!(al_has(sv_m, nm))) {
        return al_cat("stub not emitted by trusted trampoline generator: ", nm);
      } else if (!(st == al_get(sv_m, nm))) {
        return al_cat("stub VA disagrees with trusted trampoline generator: ", nm);
      } else if (st >= tramp_end_va) {
        return al_cat("stub starts past regenerated trampoline prefix: ", nm);
      } else if ((en > tramp_end_va) &&
        (!(xav_fp_pad_bytes_p(elf, al_fx_sub(tramp_end_va, vbase), al_fx_sub(en, vbase))))) {
        return al_cat("non-padding bytes after regenerated trampoline prefix in ", nm);
      } else {
        return xav_fp_check_stub_items(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          elf,
          vbase,
          tramp_end_va,
          sv_m,
          init_va,
          init_len,
          init_sha,
          seen_init
        );
      }
    }
  }
}

/// Verify the contiguous trampoline/stub prefix bytes, `xa_init_program`, and every stub item record.
// local
[[nodiscard]] std::string xav_fp_check_stub_pin(std::vector<AlVal> iv, int64_t niv, std::string elf, int64_t vbase, int64_t text_end, std::vector<AlVal> stub_pin, std::vector<AlVal> init_pin) {
  const auto tlen = al_nth(int64_t{0}, stub_pin);
  const auto tsha = al_nth(int64_t{1}, stub_pin);
  const auto sv_m = xav_fp_stub_va_map(al_nth(int64_t{2}, stub_pin), {});
  const auto tend_off = al_fx_add(int64_t{192}, tlen);
  const auto iva = al_nth(int64_t{0}, init_pin);
  const auto ilen = al_nth(int64_t{1}, init_pin);
  const auto isha = al_nth(int64_t{2}, init_pin);
  if ((tlen <= int64_t{0}) || (tend_off > text_end)) {
    return "regenerated trampoline prefix exceeds text segment";
  } else if (!(al_equal(xav_fp_sha256_hex(al_sub(elf, int64_t{192}, tend_off)), tsha))) {
    return "ELF trampoline/stub bytes differ from trusted trampoline generator";
  } else {
    return xav_fp_check_stub_items(
      iv,
      int64_t{0},
      niv,
      elf,
      vbase,
      al_fx_add(vbase, tend_off),
      sv_m,
      iva,
      ilen,
      isha,
      false
    );
  }
}

/// Verify that every open event-data rel32 in an `rt` template targets user data `[udata-lo, udata-hi)` in `dranges`.
// local
[[nodiscard]] std::string xav_fp_check_rt_opens(std::string raw, int64_t st, std::vector<AlVal> opens, int64_t udata_lo, int64_t udata_hi, std::vector<AlVal> dranges, std::string nm) {
  if (al_list_empty(opens)) {
    return "";
  } else {
    const auto off = al_head(opens);
    const auto tva = al_fx_add(al_fx_add(st, al_fx_add(off, int64_t{4})), xav_fp_i32(raw, off));
    if ((tva >= udata_lo) && (tva < udata_hi) && xav_fp_in_data_objs_p(dranges, tva)) {
      return xav_fp_check_rt_opens(raw, st, al_tail(opens), udata_lo, udata_hi, dranges, nm);
    } else {
      return al_cat("rt template open data relocation targets outside user data in ", nm, " at +", al_str(off));
    }
  }
}

/// Mask out 4-byte open event-data rel32 offsets in `raw` with zero bytes for SHA-256 comparison against template.
// local
[[nodiscard]] std::string xav_fp_mask_rt_opens(std::string raw, std::vector<AlVal> opens, int64_t pos, int64_t n, std::vector<AlVal> acc) {
  if (al_list_empty(opens)) {
    return al_bytes_concat(al_reverse(al_if((pos < n), [&]() { return al_cons(al_sub(raw, pos, n), acc); }, [&]() { return acc; })));
  } else {
    const auto off = al_head(opens);
    const auto acc1 = al_if((off > pos), [&]() { return al_cons(al_sub(raw, pos, off), acc); }, [&]() { return acc; });
    return xav_fp_mask_rt_opens(
      raw,
      al_tail(opens),
      al_fx_add(off, int64_t{4}),
      n,
      al_cons(al_bytes_u32(int64_t{0}), acc1)
    );
  }
}

/// Verify every `rt` item's ELF bytes match its trusted x86-64 template shard regeneration (plus optional padding).
// local
[[nodiscard]] std::string xav_fp_check_rt_reenc(std::vector<AlVal> iv, int64_t i, int64_t n, std::string elf, int64_t vbase, AlMap rt_m, int64_t udata_lo, int64_t udata_hi, std::vector<AlVal> dranges) {
  if (i >= n) {
    return "";
  } else {
    const auto it = al_at(iv, i);
    if (!(al_eq(al_at_c<1>(it), al_sym("rt")))) {
      return xav_fp_check_rt_reenc(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        elf,
        vbase,
        rt_m,
        udata_lo,
        udata_hi,
        dranges
      );
    } else {
      const auto nm = al_at_c<0>(it);
      const auto st = al_at_c<2>(it);
      const auto en = al_at_c<3>(it);
      const auto re = al_get(rt_m, nm);
      if (al_is_null(re)) {
        return al_cat("rt item missing from template regeneration: ", nm);
      } else {
        const auto tlen = al_nth(int64_t{0}, re);
        const auto tsha = al_nth(int64_t{1}, re);
        const auto opens = al_nth(int64_t{2}, re);
        const auto r_end = al_fx_add(st, tlen);
        if (r_end > en) {
          return al_cat("regenerated rt template exceeds item bounds for ", nm);
        } else if (!(xav_fp_pad_bytes_p(elf, al_fx_sub(r_end, vbase), al_fx_sub(en, vbase)))) {
          return al_cat("non-padding trailing bytes after regenerated rt template in ", nm);
        } else {
          const auto raw = al_sub(elf, al_fx_sub(st, vbase), al_fx_sub(r_end, vbase));
          const auto oerr = xav_fp_check_rt_opens(raw, st, opens, udata_lo, udata_hi, dranges, nm);
          const auto chk_s = al_if(al_is_null(opens), [&]() { return raw; }, [&]() { return xav_fp_mask_rt_opens(raw, opens, int64_t{0}, tlen, {}); });
          if (!(al_equal(oerr, ""))) {
            return oerr;
          } else if (!(al_equal(xav_fp_sha256_hex(chk_s), tsha))) {
            return al_cat("ELF bytes differ from trusted x86-64 template shard for ", nm);
          } else {
            return xav_fp_check_rt_reenc(
              iv,
              al_fx_add(i, int64_t{1}),
              n,
              elf,
              vbase,
              rt_m,
              udata_lo,
              udata_hi,
              dranges
            );
          }
        }
      }
    }
  }
}

/// Verify every `user` item's ELF bytes match trusted re-encoded `MACH-INSTS` (plus optional trailing alignment padding).
// local
[[nodiscard]] std::string xav_fp_check_user_reenc(std::vector<AlVal> iv, int64_t i, int64_t n, std::string elf, int64_t vbase, AlMap reenc_m) {
  if (i >= n) {
    return "";
  } else {
    const auto it = al_at(iv, i);
    if (!(al_eq(al_at_c<1>(it), al_sym("user")))) {
      return xav_fp_check_user_reenc(iv, al_fx_add(i, int64_t{1}), n, elf, vbase, reenc_m);
    } else {
      const auto nm = al_at_c<0>(it);
      const auto st = al_at_c<2>(it);
      const auto en = al_at_c<3>(it);
      const auto re = al_get(reenc_m, nm);
      if (al_is_null(re)) {
        return al_cat("user item missing from USER-MIR re-encoding: ", nm);
      } else {
        const auto rst = al_nth(int64_t{0}, re);
        const auto rlen = al_nth(int64_t{1}, re);
        const auto rsha = al_nth(int64_t{2}, re);
        if (!(rst == st)) {
          return al_cat("re-encoded USER-MIR start VA disagrees with item start for ", nm);
        } else if (al_fx_add(st, rlen) > en) {
          return al_cat("re-encoded USER-MIR exceeds item bounds for ", nm);
        } else if (!(xav_fp_pad_bytes_p(elf, al_fx_sub(al_fx_add(st, rlen), vbase), al_fx_sub(en, vbase)))) {
          return al_cat("non-padding trailing bytes after re-encoded USER-MIR in ", nm);
        } else if (!(al_equal(xav_fp_sha256_hex(al_sub(elf, al_fx_sub(st, vbase), al_fx_sub(al_fx_add(st, rlen), vbase))), rsha))) {
          return al_cat("ELF bytes differ from trusted re-encoding of USER-MIR for ", nm);
        } else {
          return xav_fp_check_user_reenc(iv, al_fx_add(i, int64_t{1}), n, elf, vbase, reenc_m);
        }
      }
    }
  }
}

/// Decode ModRM + optional SIB + displacement starting at `p` (after opcode byte).
/// Returns `#(next-p mod reg rm rip-p rip-disp rbp-p rbp-disp)`.
// local
[[nodiscard]] std::vector<AlVal> xav_fp_dec_modrm(std::string s, int64_t p, int64_t end, int64_t rex_r, int64_t rex_b) {
  if (p >= end) {
    return std::vector<AlVal>{
      int64_t{-1},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      nullptr,
      int64_t{0},
      nullptr,
      int64_t{0},
    };
  } else {
    const auto mrm = al_at(s, p);
    const auto mod = al_shr(mrm, int64_t{6});
    const auto reg = ((al_shr(mrm, int64_t{3}) & int64_t{7}) | al_shl(rex_r, int64_t{3}));
    const auto rm_lo = (mrm & int64_t{7});
    const auto rm = (rm_lo | al_shl(rex_b, int64_t{3}));
    const auto p1 = al_fx_add(p, int64_t{1});
    if (mod == int64_t{3}) {
      return std::vector<AlVal>{p1, int64_t{3}, reg, rm, nullptr, int64_t{0}, nullptr, int64_t{0}};
    } else if ((mod == int64_t{0}) && (rm_lo == int64_t{5})) {
      if (al_fx_add(p1, int64_t{4}) > end) {
        return std::vector<AlVal>{
          int64_t{-1},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          nullptr,
          int64_t{0},
          nullptr,
          int64_t{0},
        };
      } else {
        return std::vector<AlVal>{
          al_fx_add(p1, int64_t{4}),
          int64_t{0},
          reg,
          rm,
          true,
          xav_fp_i32(s, p1),
          nullptr,
          int64_t{0},
        };
      }
    } else {
      const auto has_sib = (rm_lo == int64_t{4});
      const auto sib = al_if((al_truthy(has_sib) && (p1 < end)), [&]() { return al_at(s, p1); }, [&]() { return int64_t{0}; });
      const auto p2 = al_if(al_truthy(has_sib), [&]() { return al_fx_add(p1, int64_t{1}); }, [&]() { return p1; });
      const auto base_lo = al_if(al_truthy(has_sib), [&]() { return (sib & int64_t{7}); }, [&]() { return rm_lo; });
      const auto disp_len = [&]() -> AlVal {
        if (mod == int64_t{1}) {
          return int64_t{1};
        } else if (mod == int64_t{2}) {
          return int64_t{4};
        } else if ((mod == int64_t{0}) && al_truthy(has_sib) && (base_lo == int64_t{5})) {
          return int64_t{4};
        } else {
          return int64_t{0};
        }
      }();
      const auto p3 = al_fx_add(p2, disp_len);
      const auto rbp_p = ((!al_truthy(has_sib)) &&
        (rm == int64_t{5}) &&
        ((mod == int64_t{1}) || (mod == int64_t{2})));
      const auto rbp_d = [&]() -> AlVal {
        if (al_truthy(rbp_p) && (p3 <= end)) {
          if (mod == int64_t{1}) {
            return xav_fp_i8(s, p2);
          } else {
            return xav_fp_i32(s, p2);
          }
        } else {
          return int64_t{0};
        }
      }();
      if ((al_truthy(has_sib) && (p1 >= end)) || (p3 > end)) {
        return std::vector<AlVal>{
          int64_t{-1},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          nullptr,
          int64_t{0},
          nullptr,
          int64_t{0},
        };
      } else {
        return std::vector<AlVal>{p3, mod, reg, rm, nullptr, int64_t{0}, rbp_p, rbp_d};
      }
    }
  }
}

/// True when VEX/EVEX map-2 opcode `op` is any FMA3 instruction (`96..9F`, `A6..AF`, `B6..BF`).
// local
[[nodiscard]] bool xav_fp_fma3_op_p(int64_t op) {
  return (((op >= int64_t{150}) && (op <= int64_t{159})) ||
    ((op >= int64_t{166}) && (op <= int64_t{175})) ||
    ((op >= int64_t{182}) && (op <= int64_t{191})));
}

/// True when VEX/EVEX map-1 opcode `op` takes an imm8 byte.
// local
[[nodiscard]] bool xav_fp_vex_m1_imm8_p(int64_t op) {
  return (((op >= int64_t{112}) && (op <= int64_t{115})) ||
    (op == int64_t{194}) ||
    (op == int64_t{196}) ||
    (op == int64_t{197}) ||
    (op == int64_t{198}));
}

/// True when VEX.256 (`L=1`) map/opcode is a 256-bit AVX/AVX2 integer instruction the x86-64 backend emits only behind
/// `rt_has_avx2_fma` (vpsubq/vpand/vpmuludq/vpunpcklqdq/shifts/vpshufd/vpbroadcastq/vinserti128/vextracti128 plus
/// vpaddq/vpxor/vpor/vpcmpeqb and vmovdqu loads/stores).
// local
[[nodiscard]] bool xav_fp_avx2_int_op_p(int64_t map_sel, int64_t op) {
  return (((map_sel == int64_t{2}) && (op == int64_t{89})) ||
    ((map_sel == int64_t{3}) && ((op == int64_t{56}) || (op == int64_t{57}))) ||
    ((map_sel == int64_t{1}) &&
      ((op == int64_t{251}) ||
        (op == int64_t{219}) ||
        (op == int64_t{244}) ||
        (op == int64_t{108}) ||
        (op == int64_t{115}) ||
        (op == int64_t{112}) ||
        (op == int64_t{212}) ||
        (op == int64_t{239}) ||
        (op == int64_t{235}) ||
        (op == int64_t{116}) ||
        (op == int64_t{111}) ||
        (op == int64_t{127}))));
}

/// Decode a 2-byte (`C5`) or 3-byte (`C4`) VEX instruction starting at `p`.
// local
[[nodiscard]] std::vector<AlVal> xav_fp_dec_vex(std::string s, int64_t p0, int64_t p, int64_t end, int64_t pc) {
  const auto v0 = al_at(s, p);
  const auto vex3 = (v0 == int64_t{196});
  const auto hdr = (al_truthy(vex3) ? int64_t{3} : int64_t{2});
  if (al_fx_add(p, al_fx_add(hdr, int64_t{1})) > end) {
    return std::vector<AlVal>{
      int64_t{-1},
      al_sym("other"),
      int64_t{0},
      int64_t{0},
      nullptr,
      int64_t{0},
      nullptr,
      nullptr,
      sexp(al_sym("kill-all")),
    };
  } else {
    const auto b1 = al_at(s, al_fx_add(p, int64_t{1}));
    const auto map_sel = al_if(al_truthy(vex3), [&]() { return (b1 & int64_t{31}); }, [&]() { return int64_t{1}; });
    const auto rex_r = (((b1 & int64_t{128}) == int64_t{0}) ? int64_t{1} : int64_t{0});
    const auto rex_b = ((al_truthy(vex3) && ((b1 & int64_t{32}) == int64_t{0})) ? int64_t{1} : int64_t{0});
    const auto vex_l = (!((al_at(s, al_fx_add(p, (al_truthy(vex3) ? int64_t{2} : int64_t{1}))) & int64_t{4}) == int64_t{0}));
    const auto op = al_at(s, al_fx_add(p, hdr));
    const auto p_mrm = al_fx_add(p, al_fx_add(hdr, int64_t{1}));
    if ((map_sel < int64_t{1}) || (map_sel > int64_t{3})) {
      return std::vector<AlVal>{
        int64_t{-1},
        al_sym("other"),
        int64_t{0},
        int64_t{0},
        nullptr,
        int64_t{0},
        nullptr,
        nullptr,
        sexp(al_sym("kill-all")),
      };
    } else if ((map_sel == int64_t{1}) && (op == int64_t{119})) {
      return std::vector<AlVal>{
        al_fx_sub(p_mrm, p0),
        al_sym("other"),
        int64_t{0},
        int64_t{0},
        nullptr,
        int64_t{0},
        nullptr,
        nullptr,
        sexp(al_sym("kill-all")),
      };
    } else {
      const auto mr = xav_fp_dec_modrm(s, p_mrm, end, rex_r, rex_b);
      const auto p_imm = al_at_c<0>(mr);
      const auto has_imm = al_or(
        (map_sel == int64_t{3}),
        [&]() -> AlVal {
          return ((map_sel == int64_t{1}) && xav_fp_vex_m1_imm8_p(op));
        }
      );
      const auto p_end = al_if(((p_imm >= int64_t{0}) && al_truthy(has_imm)), [&]() { return al_fx_add(p_imm, int64_t{1}); }, [&]() { return p_imm; });
      const auto fpx = [&]() -> AlVal {
        if ((map_sel == int64_t{2}) && xav_fp_fma3_op_p(op)) {
          return al_sym("fma");
        } else if (al_truthy(vex_l) && xav_fp_avx2_int_op_p(map_sel, op)) {
          return al_sym("avx2");
        } else if (al_truthy(vex3) &&
          (map_sel == int64_t{1}) &&
          ((op == int64_t{110}) || (op == int64_t{126}))) {
          return al_sym("avx2");
        } else if (((map_sel == int64_t{2}) && (op == int64_t{19})) ||
          ((map_sel == int64_t{3}) && (op == int64_t{29}))) {
          return al_sym("f16c");
        } else {
          return nullptr;
        }
      }();
      const auto wr_p = ((map_sel == int64_t{1}) &&
        ((op == int64_t{17}) || (op == int64_t{127}) || (op == int64_t{41}) || (op == int64_t{214})));
      const auto rip_p = al_at_c<4>(mr);
      const auto rip_a = al_if(al_truthy(rip_p), [&]() { return al_fx_add(al_fx_add(pc, al_fx_sub(p_end, p0)), al_at_c<5>(mr)); }, [&]() { return int64_t{0}; });
      const auto rk = [&]() -> AlVal {
        if (al_truthy(rip_p)) {
          if (al_truthy(wr_p)) {
            return al_sym("write");
          } else {
            return al_sym("read");
          }
        } else {
          return nullptr;
        }
      }();
      if ((p_imm < int64_t{0}) || (p_end > end)) {
        return std::vector<AlVal>{
          int64_t{-1},
          al_sym("other"),
          int64_t{0},
          int64_t{0},
          nullptr,
          int64_t{0},
          nullptr,
          nullptr,
          sexp(al_sym("kill-all")),
        };
      } else {
        return std::vector<AlVal>{
          al_fx_sub(p_end, p0),
          al_sym("other"),
          int64_t{0},
          int64_t{0},
          rk,
          rip_a,
          nullptr,
          fpx,
          sexp(al_sym("kill-all")),
        };
      }
    }
  }
}

/// Decode a 4-byte EVEX (`62 P0 P1 P2`) instruction starting at `p`.
// local
[[nodiscard]] std::vector<AlVal> xav_fp_dec_evex(std::string s, int64_t p0, int64_t p, int64_t end, int64_t pc) {
  if (al_fx_add(p, int64_t{5}) > end) {
    return std::vector<AlVal>{
      int64_t{-1},
      al_sym("other"),
      int64_t{0},
      int64_t{0},
      nullptr,
      int64_t{0},
      nullptr,
      nullptr,
      sexp(al_sym("kill-all")),
    };
  } else {
    const auto e0 = al_at(s, al_fx_add(p, int64_t{1}));
    const auto e1 = al_at(s, al_fx_add(p, int64_t{2}));
    const auto map_sel = (e0 & int64_t{7});
    const auto rex_r = (((e0 & int64_t{128}) == int64_t{0}) ? int64_t{1} : int64_t{0});
    const auto rex_b = (((e0 & int64_t{32}) == int64_t{0}) ? int64_t{1} : int64_t{0});
    const auto op = al_at(s, al_fx_add(p, int64_t{4}));
    const auto p_mrm = al_fx_add(p, int64_t{5});
    if ((!((e0 & int64_t{8}) == int64_t{0})) ||
      (!((e1 & int64_t{4}) == int64_t{4})) ||
      (map_sel < int64_t{1}) ||
      (map_sel > int64_t{3})) {
      return std::vector<AlVal>{
        int64_t{-1},
        al_sym("other"),
        int64_t{0},
        int64_t{0},
        nullptr,
        int64_t{0},
        nullptr,
        nullptr,
        sexp(al_sym("kill-all")),
      };
    } else {
      const auto mr = xav_fp_dec_modrm(s, p_mrm, end, rex_r, rex_b);
      const auto p_imm = al_at_c<0>(mr);
      const auto has_imm = al_or(
        (map_sel == int64_t{3}),
        [&]() -> AlVal {
          return ((map_sel == int64_t{1}) && xav_fp_vex_m1_imm8_p(op));
        }
      );
      const auto p_end = al_if(((p_imm >= int64_t{0}) && al_truthy(has_imm)), [&]() { return al_fx_add(p_imm, int64_t{1}); }, [&]() { return p_imm; });
      const auto fpx = al_sym("avx512");
      const auto wr_p = ((map_sel == int64_t{1}) &&
        ((op == int64_t{17}) || (op == int64_t{127}) || (op == int64_t{41}) || (op == int64_t{214})));
      const auto rip_p = al_at_c<4>(mr);
      const auto rip_a = al_if(al_truthy(rip_p), [&]() { return al_fx_add(al_fx_add(pc, al_fx_sub(p_end, p0)), al_at_c<5>(mr)); }, [&]() { return int64_t{0}; });
      const auto rk = [&]() -> AlVal {
        if (al_truthy(rip_p)) {
          if (al_truthy(wr_p)) {
            return al_sym("write");
          } else {
            return al_sym("read");
          }
        } else {
          return nullptr;
        }
      }();
      if ((p_imm < int64_t{0}) || (p_end > end)) {
        return std::vector<AlVal>{
          int64_t{-1},
          al_sym("other"),
          int64_t{0},
          int64_t{0},
          nullptr,
          int64_t{0},
          nullptr,
          nullptr,
          sexp(al_sym("kill-all")),
        };
      } else {
        return std::vector<AlVal>{
          al_fx_sub(p_end, p0),
          al_sym("other"),
          int64_t{0},
          int64_t{0},
          rk,
          rip_a,
          nullptr,
          fpx,
          sexp(al_sym("kill-all")),
        };
      }
    }
  }
}

/// True when `0F <op>` is an allowed ModRM instruction in our fail-closed x86-64 decoder.
// local
[[nodiscard]] bool xav_fp_0f_modrm_ok_p(int64_t op) {
  return (((op >= int64_t{16}) && (op <= int64_t{23})) ||
    (op == int64_t{31}) ||
    ((op >= int64_t{40}) && (op <= int64_t{47})) ||
    ((op >= int64_t{64}) && (op <= int64_t{118})) ||
    (op == int64_t{126}) ||
    (op == int64_t{127}) ||
    ((op >= int64_t{144}) && (op <= int64_t{159})) ||
    (op == int64_t{163}) ||
    (op == int64_t{164}) ||
    (op == int64_t{165}) ||
    (op == int64_t{171}) ||
    (op == int64_t{172}) ||
    (op == int64_t{173}) ||
    (op == int64_t{174}) ||
    (op == int64_t{175}) ||
    (op == int64_t{176}) ||
    (op == int64_t{177}) ||
    (op == int64_t{179}) ||
    (op == int64_t{182}) ||
    (op == int64_t{183}) ||
    (op == int64_t{184}) ||
    (op == int64_t{186}) ||
    (op == int64_t{187}) ||
    (op == int64_t{188}) ||
    (op == int64_t{189}) ||
    (op == int64_t{190}) ||
    (op == int64_t{191}) ||
    (op == int64_t{192}) ||
    (op == int64_t{193}) ||
    (op == int64_t{194}) ||
    (op == int64_t{196}) ||
    (op == int64_t{197}) ||
    (op == int64_t{198}) ||
    ((op >= int64_t{208}) && (op <= int64_t{255})));
}

/// Decode a 2-byte `0F <op2>` instruction starting at `p2` (byte after `0F`), fail-closed on unknown opcodes.
// local
[[nodiscard]] std::vector<AlVal> xav_fp_dec_0f(std::string s, int64_t p0, int64_t p2, int64_t end, int64_t pc, int64_t rex_r, int64_t rex_b) {
  if (p2 >= end) {
    return std::vector<AlVal>{
      int64_t{-1},
      al_sym("other"),
      int64_t{0},
      int64_t{0},
      nullptr,
      int64_t{0},
      nullptr,
      nullptr,
      sexp(al_sym("kill-all")),
    };
  } else {
    const auto op = al_at(s, p2);
    const auto p3 = al_fx_add(p2, int64_t{1});
    if ((op >= int64_t{128}) && (op <= int64_t{143})) {
      if (al_fx_add(p3, int64_t{4}) > end) {
        return std::vector<AlVal>{
          int64_t{-1},
          al_sym("other"),
          int64_t{0},
          int64_t{0},
          nullptr,
          int64_t{0},
          nullptr,
          nullptr,
          sexp(al_sym("kill-all")),
        };
      } else {
        const auto ln = al_fx_sub(al_fx_add(p3, int64_t{4}), p0);
        return std::vector<AlVal>{
          ln,
          al_sym("jcc"),
          al_fx_add(al_fx_add(pc, ln), xav_fp_i32(s, p3)),
          (op & int64_t{15}),
          nullptr,
          int64_t{0},
          nullptr,
          nullptr,
          sexp(al_sym("nop")),
        };
      }
    } else if ((op == int64_t{11}) || (op == int64_t{5}) || (op == int64_t{162}) || (op == int64_t{49})) {
      return std::vector<AlVal>{
        al_fx_sub(p3, p0),
        ((op == int64_t{11}) ? al_sym("trap") : al_sym("other")),
        int64_t{0},
        int64_t{0},
        nullptr,
        int64_t{0},
        nullptr,
        nullptr,
        al_if((op == int64_t{11}), [&]() { return sexp(al_sym("nop")); }, [&]() { return sexp(al_sym("kill-all")); }),
      };
    } else if ((op == int64_t{1}) && (p3 < end) && (al_at(s, p3) == int64_t{208})) {
      return std::vector<AlVal>{
        al_fx_sub(al_fx_add(p3, int64_t{1}), p0),
        al_sym("other"),
        int64_t{0},
        int64_t{0},
        nullptr,
        int64_t{0},
        nullptr,
        nullptr,
        sexp(al_sym("kill-all")),
      };
    } else if ((op >= int64_t{200}) && (op <= int64_t{207})) {
      return std::vector<AlVal>{
        al_fx_sub(p3, p0),
        al_sym("other"),
        int64_t{0},
        int64_t{0},
        nullptr,
        int64_t{0},
        nullptr,
        nullptr,
        al_list(
          al_sym("kill-r"),
          (al_fx_sub(op, int64_t{200}) | al_shl(rex_b, int64_t{3})),
          true
        ),
      };
    } else if ((op == int64_t{56}) || (op == int64_t{58})) {
      if (p3 >= end) {
        return std::vector<AlVal>{
          int64_t{-1},
          al_sym("other"),
          int64_t{0},
          int64_t{0},
          nullptr,
          int64_t{0},
          nullptr,
          nullptr,
          sexp(al_sym("kill-all")),
        };
      } else {
        const auto op3 = al_at(s, p3);
        const auto mr = xav_fp_dec_modrm(s, al_fx_add(p3, int64_t{1}), end, rex_r, rex_b);
        const auto pe = al_if((op == int64_t{58}), [&]() { return al_fx_add(al_at_c<0>(mr), int64_t{1}); }, [&]() { return al_at_c<0>(mr); });
        const auto fpx = al_if(((op == int64_t{58}) && (op3 == int64_t{11})), [&]() { return al_sym("sse41"); }, [&]() { return nullptr; });
        if ((al_at_c<0>(mr) < int64_t{0}) || (pe > end)) {
          return std::vector<AlVal>{
            int64_t{-1},
            al_sym("other"),
            int64_t{0},
            int64_t{0},
            nullptr,
            int64_t{0},
            nullptr,
            nullptr,
            sexp(al_sym("kill-all")),
          };
        } else {
          return std::vector<AlVal>{
            al_fx_sub(pe, p0),
            al_sym("other"),
            int64_t{0},
            int64_t{0},
            al_if(al_truthy(al_at_c<4>(mr)), [&]() { return al_sym("read"); }, [&]() { return nullptr; }),
            al_if(al_truthy(al_at_c<4>(mr)), [&]() { return al_fx_add(al_fx_add(pc, al_fx_sub(pe, p0)), al_at_c<5>(mr)); }, [&]() { return int64_t{0}; }),
            nullptr,
            fpx,
            sexp(al_sym("kill-all")),
          };
        }
      }
    } else if (!xav_fp_0f_modrm_ok_p(op)) {
      return std::vector<AlVal>{
        int64_t{-1},
        al_sym("other"),
        int64_t{0},
        int64_t{0},
        nullptr,
        int64_t{0},
        nullptr,
        nullptr,
        sexp(al_sym("kill-all")),
      };
    } else {
      const auto mr = xav_fp_dec_modrm(s, p3, end, rex_r, rex_b);
      const auto p_imm = al_at_c<0>(mr);
      const auto has_i8 = ((op == int64_t{112}) ||
        (op == int64_t{113}) ||
        (op == int64_t{114}) ||
        (op == int64_t{115}) ||
        (op == int64_t{164}) ||
        (op == int64_t{172}) ||
        (op == int64_t{186}) ||
        (op == int64_t{194}) ||
        (op == int64_t{196}) ||
        (op == int64_t{197}) ||
        (op == int64_t{198}));
      const auto pe = al_if(((p_imm >= int64_t{0}) && al_truthy(has_i8)), [&]() { return al_fx_add(p_imm, int64_t{1}); }, [&]() { return p_imm; });
      const auto wr_p = ((op == int64_t{17}) ||
        (op == int64_t{41}) ||
        (op == int64_t{127}) ||
        (op == int64_t{176}) ||
        (op == int64_t{177}) ||
        (op == int64_t{192}) ||
        (op == int64_t{193}) ||
        (op == int64_t{214}) ||
        ((op >= int64_t{144}) && (op <= int64_t{159})));
      const auto rip_p = al_at_c<4>(mr);
      const auto rip_a = al_if(al_truthy(rip_p), [&]() { return al_fx_add(al_fx_add(pc, al_fx_sub(pe, p0)), al_at_c<5>(mr)); }, [&]() { return int64_t{0}; });
      const auto rop = [&]() -> AlVal {
        if ((op == int64_t{31}) ||
          (op == int64_t{16}) ||
          (op == int64_t{40}) ||
          ((op >= int64_t{81}) && (op <= int64_t{95})) ||
          (op == int64_t{110}) ||
          (op == int64_t{111})) {
          return sexp(al_sym("nop"));
        } else if ((op == int64_t{182}) ||
          (op == int64_t{183}) ||
          (op == int64_t{190}) ||
          (op == int64_t{191}) ||
          ((op >= int64_t{64}) && (op <= int64_t{79}))) {
          return al_list(al_sym("kill-r"), al_at_c<2>(mr), true);
        } else if ((op == int64_t{175}) ||
          (op == int64_t{184}) ||
          (op == int64_t{188}) ||
          (op == int64_t{189})) {
          return al_list(al_sym("kill-r"), al_at_c<2>(mr), nullptr);
        } else if ((op == int64_t{46}) || (op == int64_t{47})) {
          return sexp(al_sym("kill-flags"));
        } else {
          return sexp(al_sym("kill-all"));
        }
      }();
      if ((p_imm < int64_t{0}) || (pe > end)) {
        return std::vector<AlVal>{
          int64_t{-1},
          al_sym("other"),
          int64_t{0},
          int64_t{0},
          nullptr,
          int64_t{0},
          nullptr,
          nullptr,
          sexp(al_sym("kill-all")),
        };
      } else {
        return std::vector<AlVal>{
          al_fx_sub(pe, p0),
          ((op == int64_t{31}) ? al_sym("nop") : al_sym("other")),
          int64_t{0},
          int64_t{0},
          [&]() -> AlVal {
            if (al_truthy(rip_p)) {
              if (al_truthy(wr_p)) {
                return al_sym("write");
              } else {
                return al_sym("read");
              }
            } else {
              return nullptr;
            }
          }(),
          rip_a,
          nullptr,
          nullptr,
          rop,
        };
      }
    }
  }
}

/// True when 1-byte `op` is an ALU `r/m, r` opcode (`00,01,08,09,10,11,18,19,20,21,28,29,30,31,38,39`).
// local
[[nodiscard]] bool xav_fp_alu_mr_p(int64_t op) {
  return ((op <= int64_t{57}) && ((op & int64_t{7}) <= int64_t{1}));
}

/// True when 1-byte `op` is an ALU `r, r/m` opcode (`02,03,0A,0B,12,13,1A,1B,22,23,2A,2B,32,33,3A,3B`).
// local
[[nodiscard]] bool xav_fp_alu_rm_p(int64_t op) {
  return ((op <= int64_t{59}) &&
    al_truthy([&]() -> AlVal {
      const auto lo = (op & int64_t{7});
      return ((lo == int64_t{2}) || (lo == int64_t{3}));
    }()));
}

/// True when 1-byte `op` (with ModRM `reg-lo`) is an allowed 1-byte ModRM opcode in our fail-closed decoder.
// local
[[nodiscard]] bool xav_fp_1b_modrm_ok_p(int64_t op, int64_t reg_lo) {
  return (xav_fp_alu_mr_p(op) ||
    xav_fp_alu_rm_p(op) ||
    (op == int64_t{99}) ||
    (op == int64_t{105}) ||
    (op == int64_t{107}) ||
    (op == int64_t{128}) ||
    (op == int64_t{129}) ||
    (op == int64_t{131}) ||
    (op == int64_t{132}) ||
    (op == int64_t{133}) ||
    (op == int64_t{134}) ||
    (op == int64_t{135}) ||
    (op == int64_t{136}) ||
    (op == int64_t{137}) ||
    (op == int64_t{138}) ||
    (op == int64_t{139}) ||
    (op == int64_t{141}) ||
    ((op == int64_t{143}) && (reg_lo == int64_t{0})) ||
    (op == int64_t{192}) ||
    (op == int64_t{193}) ||
    (((op == int64_t{198}) || (op == int64_t{199})) && (reg_lo == int64_t{0})) ||
    (op == int64_t{208}) ||
    (op == int64_t{209}) ||
    (op == int64_t{210}) ||
    (op == int64_t{211}) ||
    (op == int64_t{246}) ||
    (op == int64_t{247}) ||
    ((op == int64_t{254}) && (reg_lo <= int64_t{1})) ||
    ((op == int64_t{255}) &&
      ((reg_lo <= int64_t{2}) || (reg_lo == int64_t{4}) || (reg_lo == int64_t{6}))));
}

/// True when 1-byte `op` operates on 8-bit register/memory operands (legacy high-byte AH/CH/DH/BH risk).
// local
[[nodiscard]] bool xav_fp_8bit_op_p(int64_t op) {
  return ((op == int64_t{128}) ||
    (op == int64_t{134}) ||
    (op == int64_t{136}) ||
    (op == int64_t{138}) ||
    (op == int64_t{192}) ||
    (op == int64_t{198}) ||
    (op == int64_t{208}) ||
    (op == int64_t{210}) ||
    (op == int64_t{246}) ||
    (op == int64_t{254}) ||
    ((xav_fp_alu_mr_p(op) || xav_fp_alu_rm_p(op)) && ((op & int64_t{1}) == int64_t{0})));
}

/// Compute strict-allowlist `reg-op` for a validated 1-byte ModRM instruction (conservative on 8-bit reg writes & FS/GS).
// local
[[nodiscard]] std::vector<AlVal> xav_fp_1b_rop(int64_t op, int64_t mod, int64_t reg, int64_t rm, int64_t reg_lo, int64_t rex_w, bool p66, bool pseg, bool rip_p, AlVal rk, int64_t rip_a, bool rbp_p, int64_t rbp_d, bool wr_p, int64_t iv) {
  const auto is8 = xav_fp_8bit_op_p(op);
  const auto w_sz = [&]() -> AlVal {
    if (al_truthy(is8)) {
      return int64_t{1};
    } else if (rex_w == int64_t{1}) {
      return int64_t{8};
    } else if (p66) {
      return int64_t{2};
    } else {
      return int64_t{4};
    }
  }();
  const auto cmp_p = ((op == int64_t{56}) ||
    (op == int64_t{57}) ||
    (op == int64_t{58}) ||
    (op == int64_t{59}) ||
    (op == int64_t{132}) ||
    (op == int64_t{133}) ||
    (((op == int64_t{128}) || (op == int64_t{129}) || (op == int64_t{131})) &&
      (reg_lo == int64_t{7})) ||
    (((op == int64_t{246}) || (op == int64_t{247})) && (reg_lo <= int64_t{1})));
  if ((op == int64_t{255}) && (reg_lo == int64_t{2})) {
    return sexp(al_sym("kill-all"));
  } else if ((op == int64_t{255}) && (reg_lo == int64_t{4})) {
    return sexp(al_sym("nop"));
  } else if ((op == int64_t{134}) || (op == int64_t{135})) {
    return sexp(al_sym("xchg"));
  } else if (((op == int64_t{246}) || (op == int64_t{247})) && (reg_lo >= int64_t{4})) {
    return sexp(al_sym("kill-all"));
  } else if (pseg) {
    if (rip_p) {
      return sexp(al_sym("kill-all"));
    } else if (wr_p) {
      return sexp(al_sym("kill-all"));
    } else if ((!al_truthy(is8)) && ((op == int64_t{139}) || (op == int64_t{141}) || (op == int64_t{99}))) {
      return std::vector<AlVal>{al_sym("kill-r"), reg, true};
    } else {
      return sexp(al_sym("kill-all"));
    }
  } else if (rip_p && al_eq(rk, al_sym("load"))) {
    return std::vector<AlVal>{al_sym("load-flag"), reg, rip_a};
  } else if (rip_p && al_eq(rk, al_sym("cmp0"))) {
    return std::vector<AlVal>{al_sym("cmp-m0"), rip_a};
  } else if (rip_p && (op == int64_t{141})) {
    return std::vector<AlVal>{al_sym("lea-rip"), reg};
  } else if ((op == int64_t{141}) && (!(mod == int64_t{3}))) {
    return std::vector<AlVal>{al_sym("lea-reg"), reg, rm};
  } else if ((op == int64_t{137}) && (rex_w == int64_t{1}) && (mod == int64_t{3})) {
    return std::vector<AlVal>{al_sym("mov-rr"), rm, reg};
  } else if ((op == int64_t{139}) && (rex_w == int64_t{1}) && (mod == int64_t{3})) {
    return std::vector<AlVal>{al_sym("mov-rr"), reg, rm};
  } else if ((op == int64_t{137}) && (rex_w == int64_t{1}) && rbp_p) {
    return std::vector<AlVal>{al_sym("spill"), rbp_d, reg};
  } else if ((op == int64_t{139}) && (rex_w == int64_t{1}) && rbp_p) {
    return std::vector<AlVal>{al_sym("reload"), reg, rbp_d};
  } else if ((op == int64_t{137}) && (!(mod == int64_t{3})) && (rm == int64_t{4})) {
    return std::vector<AlVal>{al_sym("stk-store"), reg};
  } else if ((op == int64_t{133}) && (rex_w == int64_t{1}) && (mod == int64_t{3}) && (reg == rm)) {
    return std::vector<AlVal>{al_sym("test-r"), reg};
  } else if (((op == int64_t{131}) || (op == int64_t{129})) &&
    (rex_w == int64_t{1}) &&
    (mod == int64_t{3}) &&
    (reg_lo == int64_t{7}) &&
    (iv == int64_t{0})) {
    return std::vector<AlVal>{al_sym("cmp-r0"), rm};
  } else if (al_truthy(cmp_p)) {
    return sexp(al_sym("kill-flags"));
  } else if (al_truthy(is8) && ((mod == int64_t{3}) || xav_fp_alu_rm_p(op) || (op == int64_t{138}))) {
    return sexp(al_sym("kill-all"));
  } else if ((op == int64_t{139}) || (op == int64_t{141}) || (op == int64_t{99})) {
    return std::vector<AlVal>{al_sym("kill-r"), reg, true};
  } else if (xav_fp_alu_rm_p(op) || (op == int64_t{105}) || (op == int64_t{107})) {
    return std::vector<AlVal>{al_sym("kill-r"), reg, nullptr};
  } else if ((mod == int64_t{3}) &&
    ((op == int64_t{137}) || (op == int64_t{199}) || (op == int64_t{143}))) {
    return std::vector<AlVal>{al_sym("kill-r"), rm, true};
  } else if ((mod == int64_t{3}) && (!(op == int64_t{255}))) {
    return std::vector<AlVal>{al_sym("kill-r"), rm, nullptr};
  } else if ((mod == int64_t{3}) && (op == int64_t{255}) && (reg_lo <= int64_t{1})) {
    return std::vector<AlVal>{al_sym("kill-r"), rm, nullptr};
  } else if ((op == int64_t{255}) && (reg_lo == int64_t{6})) {
    return sexp(al_sym("kill-mem"), true);
  } else if (wr_p && rbp_p) {
    return std::vector<AlVal>{
      al_sym("kill-slot"),
      rbp_d,
      w_sz,
      ((op == int64_t{136}) ||
        (op == int64_t{137}) ||
        (op == int64_t{198}) ||
        (op == int64_t{199})),
    };
  } else if (wr_p) {
    return std::vector<AlVal>{
      al_sym("kill-mem"),
      ((op == int64_t{136}) ||
        (op == int64_t{137}) ||
        (op == int64_t{198}) ||
        (op == int64_t{199})),
    };
  } else {
    return sexp(al_sym("kill-all"));
  }
}

/// Decode a 1-byte x86-64 opcode with ModRM (strict allowlist; fails closed on unknown opcodes).
// local
[[nodiscard]] std::vector<AlVal> xav_fp_dec_1b_modrm(std::string s, int64_t p0, int64_t op, int64_t p, int64_t end, int64_t pc, int64_t rex_w, int64_t rex_r, int64_t rex_b, bool p66, bool plock, bool pseg) {
  const auto mr = xav_fp_dec_modrm(s, p, end, rex_r, rex_b);
  const auto p_imm = al_at_c<0>(mr);
  const auto mod = al_at_c<1>(mr);
  const auto reg = al_at_c<2>(mr);
  const auto rm = al_at_c<3>(mr);
  const auto rip_p = al_at_c<4>(mr);
  const auto rbp_p = al_at_c<6>(mr);
  const auto rbp_d = al_at_c<7>(mr);
  const auto reg_lo = (reg & int64_t{7});
  if ((p_imm < int64_t{0}) || (!(xav_fp_1b_modrm_ok_p(op, reg_lo)))) {
    return std::vector<AlVal>{
      int64_t{-1},
      al_sym("other"),
      int64_t{0},
      int64_t{0},
      nullptr,
      int64_t{0},
      nullptr,
      nullptr,
      sexp(al_sym("kill-all")),
    };
  } else {
    const auto imm_sz = [&]() -> AlVal {
      if ((op == int64_t{128}) ||
        (op == int64_t{131}) ||
        (op == int64_t{192}) ||
        (op == int64_t{193}) ||
        (op == int64_t{198}) ||
        (op == int64_t{107})) {
        return int64_t{1};
      } else if ((op == int64_t{246}) && (reg_lo <= int64_t{1})) {
        return int64_t{1};
      } else if ((op == int64_t{129}) ||
        (op == int64_t{199}) ||
        (op == int64_t{105}) ||
        ((op == int64_t{247}) && (reg_lo <= int64_t{1}))) {
        if (p66 && (rex_w == int64_t{0})) {
          return int64_t{2};
        } else {
          return int64_t{4};
        }
      } else {
        return int64_t{0};
      }
    }();
    const auto pe = al_fx_add(p_imm, imm_sz);
    if (pe > end) {
      return std::vector<AlVal>{
        int64_t{-1},
        al_sym("other"),
        int64_t{0},
        int64_t{0},
        nullptr,
        int64_t{0},
        nullptr,
        nullptr,
        sexp(al_sym("kill-all")),
      };
    } else {
      const auto ln = al_fx_sub(pe, p0);
      const auto iv = [&]() -> AlVal {
        if (imm_sz == int64_t{0}) {
          return int64_t{0};
        } else if (imm_sz == int64_t{1}) {
          if ((op == int64_t{192}) || (op == int64_t{193}) || (op == int64_t{246})) {
            return al_at(s, p_imm);
          } else {
            return xav_fp_i8(s, p_imm);
          }
        } else if (imm_sz == int64_t{2}) {
          return (al_at(s, p_imm) | al_shl(al_at(s, al_fx_add(p_imm, int64_t{1})), int64_t{8}));
        } else {
          return xav_fp_i32(s, p_imm);
        }
      }();
      const auto imms = al_if((imm_sz > int64_t{0}), [&]() { return al_list(iv); }, [&]() { return nullptr; });
      const auto rip_a = al_if(al_truthy(rip_p), [&]() { return al_fx_add(al_fx_add(pc, ln), al_at_c<5>(mr)); }, [&]() { return int64_t{0}; });
      const auto wr_p = al_or(
        plock,
        [&]() -> AlVal {
          return al_or(
            (op == int64_t{136}),
            [&]() -> AlVal {
              return al_or(
                (op == int64_t{137}),
                [&]() -> AlVal {
                  return al_or(
                    (op == int64_t{198}),
                    [&]() -> AlVal {
                      return al_or(
                        (op == int64_t{199}),
                        [&]() -> AlVal {
                          return al_or(
                            (op == int64_t{134}),
                            [&]() -> AlVal {
                              return al_or(
                                (op == int64_t{135}),
                                [&]() -> AlVal {
                                  return al_or(
                                    (xav_fp_alu_mr_p(op) && (!(op == int64_t{56})) && (!(op == int64_t{57}))),
                                    [&]() -> AlVal {
                                      return ((op == int64_t{192}) ||
                                        (op == int64_t{193}) ||
                                        (op == int64_t{208}) ||
                                        (op == int64_t{209}) ||
                                        (op == int64_t{210}) ||
                                        (op == int64_t{211}) ||
                                        (((op == int64_t{128}) || (op == int64_t{129}) || (op == int64_t{131})) &&
                                          (!(reg_lo == int64_t{7}))) ||
                                        (((op == int64_t{246}) || (op == int64_t{247})) &&
                                          (reg_lo >= int64_t{2}) &&
                                          (reg_lo <= int64_t{3})) ||
                                        (op == int64_t{254}) ||
                                        ((op == int64_t{255}) && (reg_lo <= int64_t{1})));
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
      const auto rk = [&]() -> AlVal {
        if (!al_truthy(rip_p)) {
          return nullptr;
        } else if (pseg) {
          if (al_truthy(wr_p)) {
            return al_sym("write");
          } else {
            return al_sym("read");
          }
        } else if (op == int64_t{141}) {
          return al_sym("lea");
        } else if (al_truthy(wr_p)) {
          return al_sym("write");
        } else if ((op == int64_t{139}) && (rex_w == int64_t{1})) {
          return al_sym("load");
        } else if (((op == int64_t{131}) || (op == int64_t{129})) &&
          (rex_w == int64_t{1}) &&
          (reg_lo == int64_t{7}) &&
          (iv == int64_t{0})) {
          return al_sym("cmp0");
        } else if ((op == int64_t{133}) || ((op == int64_t{247}) && (reg_lo <= int64_t{1}))) {
          return al_sym("test");
        } else {
          return al_sym("read");
        }
      }();
      const auto kind = [&]() -> AlVal {
        if ((op == int64_t{255}) && (reg_lo == int64_t{2})) {
          return al_sym("icall");
        } else if ((op == int64_t{255}) && (reg_lo == int64_t{4})) {
          return al_sym("ijmp");
        } else {
          return al_sym("other");
        }
      }();
      const auto rop = xav_fp_1b_rop(
        op,
        mod,
        reg,
        rm,
        reg_lo,
        rex_w,
        p66,
        pseg,
        al_truthy(rip_p),
        rk,
        rip_a,
        al_truthy(rbp_p),
        rbp_d,
        al_truthy(wr_p),
        iv
      );
      return std::vector<AlVal>{ln, kind, int64_t{0}, int64_t{0}, rk, rip_a, imms, nullptr, rop};
    }
  }
}

/// Consume legacy prefixes and optional REX byte, then dispatch to VEX / EVEX / 0F / 1-byte decoder (fail-closed).
// local
[[nodiscard]] std::vector<AlVal> xav_fp_dec_pfx(std::string s, int64_t p0, int64_t p, int64_t end, int64_t pc, bool p66, bool pf2, bool pf3, bool plock, bool pseg) {
  if ((p >= end) || (al_fx_sub(p, p0) > int64_t{4})) {
    return std::vector<AlVal>{
      int64_t{-1},
      al_sym("other"),
      int64_t{0},
      int64_t{0},
      nullptr,
      int64_t{0},
      nullptr,
      nullptr,
      sexp(al_sym("kill-all")),
    };
  } else {
    const auto b = al_at(s, p);
    if (b == int64_t{102}) {
      return xav_fp_dec_pfx(s, p0, al_fx_add(p, int64_t{1}), end, pc, true, pf2, pf3, plock, pseg);
    } else if (b == int64_t{242}) {
      return xav_fp_dec_pfx(s, p0, al_fx_add(p, int64_t{1}), end, pc, p66, true, pf3, plock, pseg);
    } else if (b == int64_t{243}) {
      return xav_fp_dec_pfx(s, p0, al_fx_add(p, int64_t{1}), end, pc, p66, pf2, true, plock, pseg);
    } else if (b == int64_t{240}) {
      return xav_fp_dec_pfx(s, p0, al_fx_add(p, int64_t{1}), end, pc, p66, pf2, pf3, true, pseg);
    } else if ((b == int64_t{101}) ||
      (b == int64_t{100}) ||
      (b == int64_t{46}) ||
      (b == int64_t{38}) ||
      (b == int64_t{54}) ||
      (b == int64_t{62})) {
      return xav_fp_dec_pfx(s, p0, al_fx_add(p, int64_t{1}), end, pc, p66, pf2, pf3, plock, true);
    } else if ((b == int64_t{196}) || (b == int64_t{197})) {
      return xav_fp_dec_vex(s, p0, p, end, pc);
    } else if (b == int64_t{98}) {
      return xav_fp_dec_evex(s, p0, p, end, pc);
    } else {
      const auto has_rex = ((b >= int64_t{64}) && (b <= int64_t{79}));
      const auto rex_w = al_if(al_truthy(has_rex), [&]() { return (al_shr(b, int64_t{3}) & int64_t{1}); }, [&]() { return int64_t{0}; });
      const auto rex_r = al_if(al_truthy(has_rex), [&]() { return (al_shr(b, int64_t{2}) & int64_t{1}); }, [&]() { return int64_t{0}; });
      const auto rex_b = al_if(al_truthy(has_rex), [&]() { return (b & int64_t{1}); }, [&]() { return int64_t{0}; });
      const auto p1 = al_if(al_truthy(has_rex), [&]() { return al_fx_add(p, int64_t{1}); }, [&]() { return p; });
      if (p1 >= end) {
        return std::vector<AlVal>{
          int64_t{-1},
          al_sym("other"),
          int64_t{0},
          int64_t{0},
          nullptr,
          int64_t{0},
          nullptr,
          nullptr,
          sexp(al_sym("kill-all")),
        };
      } else {
        const auto op = al_at(s, p1);
        const auto p2 = al_fx_add(p1, int64_t{1});
        if (op == int64_t{15}) {
          return xav_fp_dec_0f(s, p0, p2, end, pc, rex_r, rex_b);
        } else if (op == int64_t{232}) {
          if (al_fx_add(p2, int64_t{4}) > end) {
            return std::vector<AlVal>{
              int64_t{-1},
              al_sym("other"),
              int64_t{0},
              int64_t{0},
              nullptr,
              int64_t{0},
              nullptr,
              nullptr,
              sexp(al_sym("kill-all")),
            };
          } else {
            const auto ln = al_fx_sub(al_fx_add(p2, int64_t{4}), p0);
            const auto tgt = al_fx_add(al_fx_add(pc, ln), xav_fp_i32(s, p2));
            return std::vector<AlVal>{
              ln,
              al_sym("call"),
              tgt,
              int64_t{0},
              nullptr,
              int64_t{0},
              nullptr,
              nullptr,
              al_list(al_sym("direct-call"), tgt),
            };
          }
        } else if (op == int64_t{233}) {
          if (al_fx_add(p2, int64_t{4}) > end) {
            return std::vector<AlVal>{
              int64_t{-1},
              al_sym("other"),
              int64_t{0},
              int64_t{0},
              nullptr,
              int64_t{0},
              nullptr,
              nullptr,
              sexp(al_sym("kill-all")),
            };
          } else {
            const auto ln = al_fx_sub(al_fx_add(p2, int64_t{4}), p0);
            return std::vector<AlVal>{
              ln,
              al_sym("jmp"),
              al_fx_add(al_fx_add(pc, ln), xav_fp_i32(s, p2)),
              int64_t{0},
              nullptr,
              int64_t{0},
              nullptr,
              nullptr,
              sexp(al_sym("nop")),
            };
          }
        } else if (op == int64_t{235}) {
          if (p2 >= end) {
            return std::vector<AlVal>{
              int64_t{-1},
              al_sym("other"),
              int64_t{0},
              int64_t{0},
              nullptr,
              int64_t{0},
              nullptr,
              nullptr,
              sexp(al_sym("kill-all")),
            };
          } else {
            const auto ln = al_fx_sub(al_fx_add(p2, int64_t{1}), p0);
            return std::vector<AlVal>{
              ln,
              al_sym("jmp"),
              al_fx_add(al_fx_add(pc, ln), xav_fp_i8(s, p2)),
              int64_t{0},
              nullptr,
              int64_t{0},
              nullptr,
              nullptr,
              sexp(al_sym("nop")),
            };
          }
        } else if ((op >= int64_t{112}) && (op <= int64_t{127})) {
          if (p2 >= end) {
            return std::vector<AlVal>{
              int64_t{-1},
              al_sym("other"),
              int64_t{0},
              int64_t{0},
              nullptr,
              int64_t{0},
              nullptr,
              nullptr,
              sexp(al_sym("kill-all")),
            };
          } else {
            const auto ln = al_fx_sub(al_fx_add(p2, int64_t{1}), p0);
            return std::vector<AlVal>{
              ln,
              al_sym("jcc"),
              al_fx_add(al_fx_add(pc, ln), xav_fp_i8(s, p2)),
              (op & int64_t{15}),
              nullptr,
              int64_t{0},
              nullptr,
              nullptr,
              sexp(al_sym("nop")),
            };
          }
        } else if (op == int64_t{195}) {
          return std::vector<AlVal>{
            al_fx_sub(p2, p0),
            al_sym("ret"),
            int64_t{0},
            int64_t{0},
            nullptr,
            int64_t{0},
            nullptr,
            nullptr,
            sexp(al_sym("nop")),
          };
        } else if (op == int64_t{204}) {
          return std::vector<AlVal>{
            al_fx_sub(p2, p0),
            al_sym("trap"),
            int64_t{0},
            int64_t{0},
            nullptr,
            int64_t{0},
            nullptr,
            nullptr,
            sexp(al_sym("nop")),
          };
        } else if (op == int64_t{144}) {
          return std::vector<AlVal>{
            al_fx_sub(p2, p0),
            al_sym("nop"),
            int64_t{0},
            int64_t{0},
            nullptr,
            int64_t{0},
            nullptr,
            nullptr,
            sexp(al_sym("nop")),
          };
        } else if ((op == int64_t{153}) ||
          (op == int64_t{152}) ||
          (op == int64_t{156}) ||
          (op == int64_t{157}) ||
          (op == int64_t{201}) ||
          (op == int64_t{248}) ||
          (op == int64_t{249}) ||
          (op == int64_t{252}) ||
          (op == int64_t{253}) ||
          ((op >= int64_t{164}) && (op <= int64_t{167})) ||
          ((op >= int64_t{170}) && (op <= int64_t{175}))) {
          return std::vector<AlVal>{
            al_fx_sub(p2, p0),
            al_sym("other"),
            int64_t{0},
            int64_t{0},
            nullptr,
            int64_t{0},
            nullptr,
            nullptr,
            sexp(al_sym("kill-all")),
          };
        } else if ((op >= int64_t{80}) && (op <= int64_t{95})) {
          return std::vector<AlVal>{
            al_fx_sub(p2, p0),
            al_sym("other"),
            int64_t{0},
            int64_t{0},
            nullptr,
            int64_t{0},
            nullptr,
            nullptr,
            al_if((op >= int64_t{88}), [&]() { return al_list(al_sym("pop-r"), (al_fx_sub(op, int64_t{88}) | al_shl(rex_b, int64_t{3}))); }, [&]() { return al_list(al_sym("push-r"), (al_fx_sub(op, int64_t{80}) | al_shl(rex_b, int64_t{3}))); }),
          };
        } else if (op == int64_t{106}) {
          if (p2 >= end) {
            return std::vector<AlVal>{
              int64_t{-1},
              al_sym("other"),
              int64_t{0},
              int64_t{0},
              nullptr,
              int64_t{0},
              nullptr,
              nullptr,
              sexp(al_sym("kill-all")),
            };
          } else {
            return std::vector<AlVal>{
              al_fx_sub(al_fx_add(p2, int64_t{1}), p0),
              al_sym("other"),
              int64_t{0},
              int64_t{0},
              nullptr,
              int64_t{0},
              al_list(xav_fp_i8(s, p2)),
              nullptr,
              sexp(al_sym("push-imm")),
            };
          }
        } else if (op == int64_t{104}) {
          if (al_fx_add(p2, int64_t{4}) > end) {
            return std::vector<AlVal>{
              int64_t{-1},
              al_sym("other"),
              int64_t{0},
              int64_t{0},
              nullptr,
              int64_t{0},
              nullptr,
              nullptr,
              sexp(al_sym("kill-all")),
            };
          } else {
            return std::vector<AlVal>{
              al_fx_sub(al_fx_add(p2, int64_t{4}), p0),
              al_sym("other"),
              int64_t{0},
              int64_t{0},
              nullptr,
              int64_t{0},
              al_list(xav_fp_i32(s, p2)),
              nullptr,
              sexp(al_sym("push-imm")),
            };
          }
        } else if ((op >= int64_t{184}) && (op <= int64_t{191})) {
          const auto isz = ((rex_w == int64_t{1}) ? int64_t{8} : int64_t{4});
          const auto r = (al_fx_sub(op, int64_t{184}) | al_shl(rex_b, int64_t{3}));
          if (al_fx_add(p2, isz) > end) {
            return std::vector<AlVal>{
              int64_t{-1},
              al_sym("other"),
              int64_t{0},
              int64_t{0},
              nullptr,
              int64_t{0},
              nullptr,
              nullptr,
              sexp(al_sym("kill-all")),
            };
          } else {
            const auto iv = al_if((isz == int64_t{8}), [&]() { return xav_fp_u64(s, p2); }, [&]() { return xav_fp_u32(s, p2); });
            return std::vector<AlVal>{
              al_fx_sub(al_fx_add(p2, isz), p0),
              al_sym("other"),
              int64_t{0},
              int64_t{0},
              nullptr,
              int64_t{0},
              al_list(iv),
              nullptr,
              al_list(al_sym("kill-r"), r, true),
            };
          }
        } else if ((op >= int64_t{176}) && (op <= int64_t{183})) {
          if (p2 >= end) {
            return std::vector<AlVal>{
              int64_t{-1},
              al_sym("other"),
              int64_t{0},
              int64_t{0},
              nullptr,
              int64_t{0},
              nullptr,
              nullptr,
              sexp(al_sym("kill-all")),
            };
          } else {
            return std::vector<AlVal>{
              al_fx_sub(al_fx_add(p2, int64_t{1}), p0),
              al_sym("other"),
              int64_t{0},
              int64_t{0},
              nullptr,
              int64_t{0},
              al_list(al_at(s, p2)),
              nullptr,
              sexp(al_sym("kill-all")),
            };
          }
        } else if ((op == int64_t{5}) ||
          (op == int64_t{13}) ||
          (op == int64_t{21}) ||
          (op == int64_t{29}) ||
          (op == int64_t{37}) ||
          (op == int64_t{45}) ||
          (op == int64_t{53}) ||
          (op == int64_t{61}) ||
          (op == int64_t{169})) {
          if (al_fx_add(p2, int64_t{4}) > end) {
            return std::vector<AlVal>{
              int64_t{-1},
              al_sym("other"),
              int64_t{0},
              int64_t{0},
              nullptr,
              int64_t{0},
              nullptr,
              nullptr,
              sexp(al_sym("kill-all")),
            };
          } else {
            return std::vector<AlVal>{
              al_fx_sub(al_fx_add(p2, int64_t{4}), p0),
              al_sym("other"),
              int64_t{0},
              int64_t{0},
              nullptr,
              int64_t{0},
              al_list(xav_fp_i32(s, p2)),
              nullptr,
              al_if(((op == int64_t{61}) || (op == int64_t{169})), [&]() { return sexp(al_sym("kill-flags")); }, [&]() { return sexp(al_sym("kill-r"), int64_t{0}, nullptr); }),
            };
          }
        } else if ((op == int64_t{4}) ||
          (op == int64_t{12}) ||
          (op == int64_t{20}) ||
          (op == int64_t{28}) ||
          (op == int64_t{36}) ||
          (op == int64_t{44}) ||
          (op == int64_t{52}) ||
          (op == int64_t{60}) ||
          (op == int64_t{168})) {
          if (p2 >= end) {
            return std::vector<AlVal>{
              int64_t{-1},
              al_sym("other"),
              int64_t{0},
              int64_t{0},
              nullptr,
              int64_t{0},
              nullptr,
              nullptr,
              sexp(al_sym("kill-all")),
            };
          } else {
            return std::vector<AlVal>{
              al_fx_sub(al_fx_add(p2, int64_t{1}), p0),
              al_sym("other"),
              int64_t{0},
              int64_t{0},
              nullptr,
              int64_t{0},
              al_list(al_at(s, p2)),
              nullptr,
              al_if(((op == int64_t{60}) || (op == int64_t{168})), [&]() { return sexp(al_sym("kill-flags")); }, [&]() { return sexp(al_sym("kill-all")); }),
            };
          }
        } else if (op == int64_t{194}) {
          if (al_fx_add(p2, int64_t{2}) > end) {
            return std::vector<AlVal>{
              int64_t{-1},
              al_sym("other"),
              int64_t{0},
              int64_t{0},
              nullptr,
              int64_t{0},
              nullptr,
              nullptr,
              sexp(al_sym("kill-all")),
            };
          } else {
            return std::vector<AlVal>{
              al_fx_sub(al_fx_add(p2, int64_t{2}), p0),
              al_sym("ret"),
              int64_t{0},
              int64_t{0},
              nullptr,
              int64_t{0},
              nullptr,
              nullptr,
              sexp(al_sym("nop")),
            };
          }
        } else {
          return xav_fp_dec_1b_modrm(s, p0, op, p2, end, pc, rex_w, rex_r, rex_b, p66, plock, pseg);
        }
      }
    }
  }
}

/// Decode one x86-64 instruction at file offset `p` (virtual address `pc`), returning the 9-element tuple.
[[nodiscard]] std::vector<AlVal> xav_fp_decode_one(std::string s, int64_t p, int64_t end, int64_t pc) {
  return xav_fp_dec_pfx(s, p, p, end, pc, false, false, false, false, false);
}

/// Convert a list to a vector in O(N) via in-place `!vec` updates.
// local
// !unique: v: (!vec any)
[[nodiscard]] std::vector<AlVal> xav_fp_l2v_loop(std::vector<AlVal> xs, std::vector<AlVal> v, int64_t i) {
  if (al_list_empty(xs)) {
    return v;
  } else {
    return xav_fp_l2v_loop(al_tail(xs), al_put(v, i, al_head(xs)), al_fx_add(i, int64_t{1}));
  }
}

/// Allocate and fill a vector from list `xs` in O(N).
// local
[[nodiscard]] std::vector<AlVal> xav_fp_list_to_vec(std::vector<AlVal> xs) {
  return xav_fp_l2v_loop(xs, al_vec_make(xav_list_len(xs), nullptr), int64_t{0});
}

/// Decode all instructions of item `[start-va, end-va)` from `elf`, returning `#(err insts-vec off-to-idx)`.
// local
[[nodiscard]] std::vector<AlVal> xav_fp_decode_item_loop(std::string elf, int64_t p, int64_t end, int64_t vbase, int64_t idx, AlMap o2i, std::vector<AlVal> acc) {
  if (p >= end) {
    return std::vector<AlVal>{"", xav_fp_list_to_vec(al_reverse(acc)), o2i};
  } else {
    const auto pc = al_fx_add(vbase, p);
    const auto d = xav_fp_decode_one(elf, p, end, pc);
    const auto ln = al_at_c<0>(d);
    if ((ln <= int64_t{0}) || (al_fx_add(p, ln) > end)) {
      return std::vector<AlVal>{
        al_cat("failed to decode x86-64 instruction at VA ", al_str(pc)),
        std::vector<AlVal>{},
        o2i,
      };
    } else {
      return xav_fp_decode_item_loop(
        elf,
        al_fx_add(p, ln),
        end,
        vbase,
        al_fx_add(idx, int64_t{1}),
        al_put(o2i, pc, idx),
        al_cons(std::vector<AlVal>{
          pc,
          ln,
          al_at_c<1>(d),
          al_at_c<2>(d),
          al_at_c<3>(d),
          al_at_c<4>(d),
          al_at_c<5>(d),
          al_at_c<6>(d),
          al_at_c<7>(d),
          al_at_c<8>(d),
        }, acc)
      );
    }
  }
}

/// Trusted stub names allowed in `(stub NAME tramp ...)` records (all compiler trampolines + HW crypto/PQC/ECC/FFI leaves).
// local
[[nodiscard]] bool xav_fp_known_stub_p(std::string nm) {
  return (al_equal(nm, "_start") ||
    al_equal(nm, "m4b_detect_cpu_features") ||
    al_equal(nm, "m4b_detect_sse42") ||
    al_equal(nm, "m4b_detect_sse41") ||
    al_equal(nm, "m4b_detect_avx512vl_dq") ||
    al_equal(nm, "m4b_cstr_eq") ||
    al_equal(nm, "m4b_cstr_len") ||
    al_equal(nm, "m4b_write_u64") ||
    al_equal(nm, "m4b_print_gc_stats") ||
    al_equal(nm, "m4b_parse_cli_dashdash") ||
    al_equal(nm, "m4b_run_cli_call") ||
    al_equal(nm, "rt_gc_entry") ||
    al_equal(nm, "rt_call_clo") ||
    al_equal(nm, "rt_tail_guard") ||
    al_equal(nm, "rt_tail_guard_ret") ||
    al_equal(nm, "rt_tail_guard_chk") ||
    al_equal(nm, "rt_x64_wr_slow") ||
    al_equal(nm, "rt_call_clo_vec") ||
    al_equal(nm, "rt_catch_barrier") ||
    al_equal(nm, "rt_bad_ret") ||
    al_equal(nm, "rt_unwind_return") ||
    al_equal(nm, "rt_b_xa_try") ||
    al_equal(nm, "rt_try_catch") ||
    al_equal(nm, "rt_m4b_ur_arena_r15") ||
    al_equal(nm, "rt_clone_thread") ||
    al_equal(nm, "rt_sb_longjmp") ||
    al_equal(nm, "rt_jit_invoke_tramp") ||
    al_equal(nm, "rt_sb_catch") ||
    al_equal(nm, "rt_crc32c_hw") ||
    al_equal(nm, "rt_sandbox_worker_main") ||
    al_equal(nm, "rt_w2s_jit_cli_exec") ||
    al_equal(nm, "rt_w2s_jit_cli_cleanup") ||
    al_equal(nm, "rt_b_xa_jit_call") ||
    al_equal(nm, "xa_init_program") ||
    al_equal(nm, "rt_w2s_unwind_try_jit") ||
    al_equal(nm, "rt_thr_pthread_start") ||
    al_equal(nm, "rt_sha256_blocks_shani") ||
    al_equal(nm, "rt_sha1_blocks_shani") ||
    al_equal(nm, "rt_aead_hw_probe") ||
    al_equal(nm, "rt_aead_aes128_ecb_hw") ||
    al_equal(nm, "rt_aead_aes_ecb_hw") ||
    al_equal(nm, "rt_aead_aes128_cbcmac_hw") ||
    al_equal(nm, "rt_aead_aes128_ctr_hw") ||
    al_equal(nm, "rt_aead_aes128_gcm_hw") ||
    al_equal(nm, "rt_aead_aes256_gcm_hw") ||
    al_equal(nm, "rt_adler32_hw") ||
    al_equal(nm, "rt_aead_aes256_gcm_siv_hw") ||
    al_equal(nm, "rt_argon2_fill_block_avx512") ||
    al_equal(nm, "rt_argon2_fill_block_avx2") ||
    al_equal(nm, "rt_cg3_probe") ||
    al_equal(nm, "rt_crc32_ieee_hw") ||
    al_equal(nm, "rt_media_hw_probe") ||
    al_equal(nm, "rt_aead_chacha20_avx2") ||
    al_equal(nm, "rt_aead_chacha20_avx512") ||
    al_equal(nm, "rt_aead_poly1305_x64") ||
    al_equal(nm, "rt_sha512_hw_probe") ||
    al_equal(nm, "rt_sha512_blocks_hw") ||
    al_equal(nm, "rt_sha512_blocks_avx512") ||
    al_equal(nm, "rt_pqc_hw_probe") ||
    al_equal(nm, "rt_keccak1x_hw") ||
    al_equal(nm, "rt_keccak1x_avx512") ||
    al_equal(nm, "rt_keccak1x_absorb_avx512") ||
    al_equal(nm, "rt_keccak4x_hw") ||
    al_equal(nm, "rt_ntt_avx2") ||
    al_equal(nm, "rt_pqmul_avx2") ||
    al_equal(nm, "rt_ecc_hw_probe") ||
    al_equal(nm, "rt_fe25519_mul_hw") ||
    al_equal(nm, "rt_fe25519_sq_hw") ||
    al_equal(nm, "rt_p256_mont_mul_hw") ||
    al_equal(nm, "rt_p256_mont_sq_hw") ||
    al_equal(nm, "rt_fe25519_add_hw") ||
    al_equal(nm, "rt_fe25519_sub_hw") ||
    al_equal(nm, "rt_p256_add_hw") ||
    al_equal(nm, "rt_p256_sub_hw") ||
    al_equal(nm, "rt_p256_dbl_hw") ||
    al_equal(nm, "rt_p256_madd_hw") ||
    al_equal(nm, "rt_fe25519_ed_dbl_hw") ||
    al_equal(nm, "rt_fe25519_ed_add_hw") ||
    al_equal(nm, "rt_ecc_lookup_hw") ||
    al_equal(nm, "rt_p384_mont_mul_hw") ||
    al_equal(nm, "rt_p384_mont_sq_hw") ||
    al_equal(nm, "rt_p384_add_hw") ||
    al_equal(nm, "rt_p384_sub_hw") ||
    al_equal(nm, "rt_p384_lookup_hw") ||
    al_equal(nm, "rt_modexp_hw_probe") ||
    al_equal(nm, "rt_mont_mul_hw") ||
    al_equal(nm, "rt_mont_sqr_hw") ||
    al_equal(nm, "rt_mont_gather_hw") ||
    al_equal(nm, "rt_mont_rmodn_hw") ||
    al_equal(nm, "rt_ffi_bmi2_probe") ||
    al_equal(nm, "rt_ffi_leb128_dec_bmi2") ||
    al_equal(nm, "rt_ffi_leb128_enc_bmi2") ||
    al_equal(nm, "rt_bytes_notstr") ||
    al_equal(nm, "rt_f64_xmm0_to_int") ||
    ((al_len(nm) >= int64_t{12}) &&
      al_equal(al_sub(nm, int64_t{0}, int64_t{12}), "rt_err_i64_r")));
}

/// Known trusted HW stubs gated by their own CPUID/XGETBV probe (AES-NI/VAES/VPCLMULQDQ/AVX2/AVX-512),
/// allowed to execute non-FMA3/non-F16C AVX2 integer instructions (`'avx2`), never `'fma` or `'f16c`.
// local
[[nodiscard]] bool xav_fp_hw_avx2_stub_p(std::string nm) {
  return (al_equal(nm, "rt_aead_aes128_gcm_hw") ||
    al_equal(nm, "rt_aead_aes256_gcm_hw") ||
    al_equal(nm, "rt_aead_aes256_gcm_siv_hw") ||
    al_equal(nm, "rt_aead_chacha20_avx2") ||
    al_equal(nm, "rt_aead_chacha20_avx512") ||
    al_equal(nm, "rt_argon2_fill_block_avx2") ||
    al_equal(nm, "rt_argon2_fill_block_avx512") ||
    al_equal(nm, "rt_sha512_blocks_avx512") ||
    al_equal(nm, "rt_keccak1x_avx512") ||
    al_equal(nm, "rt_keccak1x_absorb_avx512") ||
    al_equal(nm, "rt_keccak4x_hw") ||
    al_equal(nm, "rt_ntt_avx2") ||
    al_equal(nm, "rt_pqmul_avx2") ||
    al_equal(nm, "rt_adler32_hw") ||
    al_equal(nm, "rt_crc32_ieee_hw"));
}

/// Verifier's copy of `xa-be-x64-peep-rt-sv-p` (`RtSv`): rule (d) requires `P'` to be disjoint from `RtSv`.
// local
[[nodiscard]] bool xav_fp_rtsv_p(std::string nm) {
  return (al_equal(nm, "rt_str_range_to_sym") ||
    al_equal(nm, "rt_b_string_append") ||
    al_equal(nm, "rt_b_string_length") ||
    al_equal(nm, "rt_b_cons") ||
    al_equal(nm, "rt_b_vec") ||
    al_equal(nm, "rt_b_number_to_string"));
}

/// Parse `(items ...)` into a sorted vector `#(name kind start end extra sha edges)`, enforcing unique names, tiling, and SHA-256.
// local
[[nodiscard]] std::vector<AlVal> xav_fp_parse_items(std::vector<AlVal> xs, std::string elf, int64_t vbase, int64_t text_end, int64_t prev_end, AlMap seen, std::vector<AlVal> acc) {
  if (al_list_empty(xs)) {
    const auto code_end_va = al_fx_add(vbase, text_end);
    if (al_list_empty(acc)) {
      return std::vector<AlVal>{"rt-air-v1 items list is empty", std::vector<AlVal>{}};
    } else if (al_fx_sub(code_end_va, prev_end) > int64_t{15}) {
      return std::vector<AlVal>{
        "uncovered trailing executable bytes past last item",
        std::vector<AlVal>{},
      };
    } else if (!(xav_fp_pad_bytes_p(elf, al_fx_sub(prev_end, vbase), text_end))) {
      return std::vector<AlVal>{
        "non-padding executable bytes after last tiled item",
        std::vector<AlVal>{},
      };
    } else {
      return std::vector<AlVal>{"", xav_fp_list_to_vec(al_reverse(acc))};
    }
  } else {
    const auto it = al_head(xs);
    const auto kd = al_if(al_is_pair(it), [&]() { return al_head(it); }, [&]() { return nullptr; });
    if (!(al_is_pair(it) &&
      (al_eq(kd, al_sym("stub")) || al_eq(kd, al_sym("rt")) || al_eq(kd, al_sym("user"))))) {
      return std::vector<AlVal>{"malformed rt-air-v1 item record", std::vector<AlVal>{}};
    } else {
      const auto nm = al_nth(int64_t{1}, it);
      const auto st = al_nth(int64_t{3}, it);
      const auto en = al_nth(int64_t{4}, it);
      const auto ex = [&]() -> AlVal {
        if (al_eq(kd, al_sym("stub"))) {
          return al_nth(int64_t{2}, it);
        } else if (al_eq(kd, al_sym("rt"))) {
          return al_nth(int64_t{5}, it);
        } else {
          return al_nth(int64_t{2}, it);
        }
      }();
      const auto sh = [&]() -> AlVal {
        if (al_eq(kd, al_sym("stub"))) {
          return al_nth(int64_t{5}, it);
        } else if (al_eq(kd, al_sym("rt"))) {
          return al_nth(int64_t{6}, it);
        } else {
          return al_nth(int64_t{5}, it);
        }
      }();
      const auto ed = [&]() -> AlVal {
        if (al_eq(kd, al_sym("rt")) && (xav_list_len(it) >= int64_t{8})) {
          return al_nth(int64_t{7}, it);
        } else if (al_eq(kd, al_sym("user")) && (xav_list_len(it) >= int64_t{7})) {
          return al_nth(int64_t{6}, it);
        } else {
          return nullptr;
        }
      }();
      if (!(al_is_str(nm) &&
        al_truthy(fixnump(st)) &&
        al_truthy(fixnump(en)) &&
        al_is_str(sh) &&
        (st < en))) {
        return std::vector<AlVal>{
          al_cat("invalid item bounds or hash for ", al_str(nm)),
          std::vector<AlVal>{},
        };
      } else if (al_has(seen, nm)) {
        return std::vector<AlVal>{al_cat("duplicate rt-air-v1 item name: ", nm), std::vector<AlVal>{}};
      } else if ((st < al_fx_add(vbase, int64_t{192})) || (en > al_fx_add(vbase, text_end))) {
        return std::vector<AlVal>{
          al_cat("item outside executable code interval [192, text_end): ", nm),
          std::vector<AlVal>{},
        };
      } else if (st < prev_end) {
        return std::vector<AlVal>{al_cat("overlapping tiled items at ", nm), std::vector<AlVal>{}};
      } else if (al_fx_sub(st, prev_end) > int64_t{15}) {
        return std::vector<AlVal>{
          al_cat("gap > 15 bytes before tiled item ", nm),
          std::vector<AlVal>{},
        };
      } else if (!(xav_fp_pad_bytes_p(elf, al_fx_sub(prev_end, vbase), al_fx_sub(st, vbase)))) {
        return std::vector<AlVal>{
          al_cat("non-padding executable bytes in gap before ", nm),
          std::vector<AlVal>{},
        };
      } else if (al_eq(kd, al_sym("stub")) &&
        ((!(al_eq(ex, al_sym("tramp")))) || (!xav_fp_known_stub_p(nm)))) {
        return std::vector<AlVal>{al_cat("unknown or unsupported stub: ", nm), std::vector<AlVal>{}};
      } else if (!(al_equal(xav_fp_sha256_hex(al_sub(elf, al_fx_sub(st, vbase), al_fx_sub(en, vbase))), sh))) {
        return std::vector<AlVal>{
          al_cat("image bytes do not match recorded MACH-SHA for ", nm),
          std::vector<AlVal>{},
        };
      } else {
        return xav_fp_parse_items(
          al_tail(xs),
          elf,
          vbase,
          text_end,
          en,
          al_put(seen, nm, true),
          al_cons(std::vector<AlVal>{nm, kd, st, en, ex, sh, ed}, acc)
        );
      }
    }
  }
}

/// Inspect immediate operands of one instruction: reject flag-word/detector-interior/gap immediates,
/// and emit `(imm-addr callee pc)` into `cedges` for any immediate falling in `[vbase+192, vbase+text_end)`.
// local
[[nodiscard]] std::pair<std::string, std::vector<AlVal>> xav_fp_check_imms(std::vector<AlVal> imms, std::string nm, int64_t pc, std::vector<AlVal> iv, int64_t niv, int64_t det_st, int64_t det_en, int64_t vbase, int64_t text_end, int64_t g_fma, int64_t g_f16, int64_t g_s41, int64_t g_512, std::vector<AlVal> cedges) {
  if (al_list_empty(imms)) {
    return std::pair<std::string, std::vector<AlVal>>{"", cedges};
  } else {
    const auto v = al_head(imms);
    if (xav_fp_in_flag_p(v, g_fma) ||
      xav_fp_in_flag_p(v, g_f16) ||
      ((g_s41 > int64_t{0}) && xav_fp_in_flag_p(v, g_s41)) ||
      ((g_512 > int64_t{0}) && xav_fp_in_flag_p(v, g_512))) {
      return std::pair<std::string, std::vector<AlVal>>{al_cat(nm, "@", al_str(pc), ": immediate operand lies in guard flag word [G, G+8)"), nullptr};
    } else if ((v >= al_fx_add(vbase, int64_t{192})) && (v < al_fx_add(vbase, text_end))) {
      const auto tit = xav_fp_find_item(iv, int64_t{0}, niv, v);
      if (al_is_null(tit)) {
        return std::pair<std::string, std::vector<AlVal>>{al_cat(nm, "@", al_str(pc), ": immediate code address points into alignment gap"), nullptr};
      } else if ((v > det_st) && (v < det_en)) {
        return std::pair<std::string, std::vector<AlVal>>{al_cat(nm, "@", al_str(pc), ": immediate code address targets interior of detector"), nullptr};
      } else {
        return xav_fp_check_imms(
          al_tail(imms),
          nm,
          pc,
          iv,
          niv,
          det_st,
          det_en,
          vbase,
          text_end,
          g_fma,
          g_f16,
          g_s41,
          g_512,
          al_cons(al_list(al_sym("imm-addr"), al_at_c<0>(tit), pc), cedges)
        );
      }
    } else {
      return xav_fp_check_imms(
        al_tail(imms),
        nm,
        pc,
        iv,
        niv,
        det_st,
        det_en,
        vbase,
        text_end,
        g_fma,
        g_f16,
        g_s41,
        g_512,
        cedges
      );
    }
  }
}

/// Inspect all decoded instructions of one item: check immediates, exclusive flag writes/lea, RW data-objs,
/// detector offset-0 rule (by canonical address `det-st`), mid-instruction targets, `M(f)` edges, and closure edges.
/// Returns `#(err m-edges closure-edges interior-entries)`.
// local
[[nodiscard]] std::vector<AlVal> xav_fp_check_item_insts(std::vector<AlVal> insts, AlMap o2i, int64_t i, int64_t n, std::vector<AlVal> it, std::vector<AlVal> iv, int64_t niv, int64_t det_st, int64_t det_en, int64_t sse_st, int64_t vbase, int64_t text_end, int64_t dv, int64_t rw_end, int64_t g_fma, int64_t g_f16, int64_t g_s41, int64_t g_512, std::vector<AlVal> dranges, std::vector<AlVal> edges, std::vector<AlVal> cedges, std::vector<AlVal> entries) {
  if (i >= n) {
    return std::vector<AlVal>{"", al_reverse(edges), al_reverse(cedges), entries};
  } else {
    const auto ins = al_at(insts, i);
    const auto pc = al_at_c<0>(ins);
    const auto kd = al_at_c<2>(ins);
    const auto tgt = al_at_c<3>(ins);
    const auto rk = al_at_c<5>(ins);
    const auto ra = al_at_c<6>(ins);
    const auto imms = al_at_c<7>(ins);
    const auto fpx = al_at_c<8>(ins);
    const auto nm = al_at_c<0>(it);
    const auto ist = al_at_c<2>(it);
    const auto ien = al_at_c<3>(it);
    const auto det_p = (ist == det_st);
    const auto s41_det_p = (al_eq(al_at_c<1>(it), al_sym("stub")) && al_equal(nm, "m4b_detect_sse41"));
    const auto a512_det_p = (al_eq(al_at_c<1>(it), al_sym("stub")) && al_equal(nm, "m4b_detect_avx512vl_dq"));
    const auto ir = xav_fp_check_imms(
      imms,
      nm,
      pc,
      iv,
      niv,
      det_st,
      det_en,
      vbase,
      text_end,
      g_fma,
      g_f16,
      g_s41,
      g_512,
      cedges
    );
    if (!(al_equal(al_head(ir), ""))) {
      return std::vector<AlVal>{al_head(ir), nullptr, nullptr, nullptr};
    } else if (al_eq(al_at_c<1>(it), al_sym("stub")) &&
      (!al_is_null(fpx)) &&
      (!((al_eq(fpx, al_sym("avx2")) || al_eq(fpx, al_sym("avx512"))) && xav_fp_hw_avx2_stub_p(nm)))) {
      return std::vector<AlVal>{
        al_cat("stub ", nm, " contains forbidden FMA/F16C instruction"),
        nullptr,
        nullptr,
        nullptr,
      };
    } else if ((!al_is_null(rk)) &&
      (xav_fp_overlap_flag_p(ra, int64_t{8}, g_fma) ||
        xav_fp_overlap_flag_p(ra, int64_t{8}, g_f16)) &&
      (al_eq(rk, al_sym("lea")) ||
        ((!al_truthy(det_p)) && al_eq(rk, al_sym("write"))) ||
        ((!al_truthy(det_p)) &&
          (!(al_eq(rk, al_sym("load")) || al_eq(rk, al_sym("cmp0")) || al_eq(rk, al_sym("test"))))))) {
      return std::vector<AlVal>{
        al_cat(nm, "@", al_str(pc), ": forbidden RIP-relative access to guard flag (", al_str(rk), ")"),
        nullptr,
        nullptr,
        nullptr,
      };
    } else if ((!al_is_null(rk)) &&
      (g_s41 > int64_t{0}) &&
      xav_fp_overlap_flag_p(ra, int64_t{8}, g_s41) &&
      (al_eq(rk, al_sym("lea")) ||
        ((!al_truthy(s41_det_p)) && al_eq(rk, al_sym("write"))) ||
        ((!al_truthy(s41_det_p)) &&
          (!(al_eq(rk, al_sym("load")) || al_eq(rk, al_sym("cmp0")) || al_eq(rk, al_sym("test"))))))) {
      return std::vector<AlVal>{
        al_cat(nm, "@", al_str(pc), ": forbidden RIP-relative access to guard flag (", al_str(rk), ")"),
        nullptr,
        nullptr,
        nullptr,
      };
    } else if ((!al_is_null(rk)) &&
      (g_512 > int64_t{0}) &&
      xav_fp_overlap_flag_p(ra, int64_t{8}, g_512) &&
      (al_eq(rk, al_sym("lea")) ||
        ((!al_truthy(a512_det_p)) && al_eq(rk, al_sym("write"))) ||
        ((!al_truthy(a512_det_p)) &&
          (!(al_eq(rk, al_sym("load")) || al_eq(rk, al_sym("cmp0")) || al_eq(rk, al_sym("test"))))))) {
      return std::vector<AlVal>{
        al_cat(nm, "@", al_str(pc), ": forbidden RIP-relative access to guard flag (", al_str(rk), ")"),
        nullptr,
        nullptr,
        nullptr,
      };
    } else if ((!al_is_null(rk)) &&
      (ra >= dv) &&
      (ra < rw_end) &&
      (!(xav_fp_in_data_objs_p(dranges, ra)))) {
      return std::vector<AlVal>{
        al_cat(nm, "@", al_str(pc), ": RIP-relative RW reference outside data-objs: ", al_str(ra)),
        nullptr,
        nullptr,
        nullptr,
      };
    } else if ((!al_is_null(rk)) && (ra >= vbase) && (ra < al_fx_add(vbase, int64_t{192}))) {
      return std::vector<AlVal>{
        al_cat(nm, "@", al_str(pc), ": RIP-relative reference into ELF header prefix"),
        nullptr,
        nullptr,
        nullptr,
      };
    } else if ((!al_is_null(rk)) && (ra > det_st) && (ra < det_en)) {
      return std::vector<AlVal>{
        al_cat(nm, "@", al_str(pc), ": RIP-relative reference targets interior of detector"),
        nullptr,
        nullptr,
        nullptr,
      };
    } else if (al_eq(kd, al_sym("call")) || al_eq(kd, al_sym("jmp")) || al_eq(kd, al_sym("jcc"))) {
      if ((tgt >= vbase) && (tgt < al_fx_add(vbase, int64_t{192}))) {
        return std::vector<AlVal>{
          al_cat(nm, "@", al_str(pc), ": branch/call targets ELF header prefix"),
          nullptr,
          nullptr,
          nullptr,
        };
      } else if ((tgt >= ist) && (tgt < ien)) {
        if (!(al_has(o2i, tgt))) {
          return std::vector<AlVal>{
            al_cat(nm, "@", al_str(pc), ": intra-item branch/call targets mid-instruction offset ", al_str(tgt)),
            nullptr,
            nullptr,
            nullptr,
          };
        } else if (al_eq(kd, al_sym("call")) && (!(tgt == ist)) && (!(al_eq(al_at_c<1>(it), al_sym("stub"))))) {
          return std::vector<AlVal>{
            al_cat(nm, "@", al_str(pc), ": call targets nonzero interior offset of self"),
            nullptr,
            nullptr,
            nullptr,
          };
        } else if (al_eq(kd, al_sym("call"))) {
          return xav_fp_check_item_insts(
            insts,
            o2i,
            al_fx_add(i, int64_t{1}),
            n,
            it,
            iv,
            niv,
            det_st,
            det_en,
            sse_st,
            vbase,
            text_end,
            dv,
            rw_end,
            g_fma,
            g_f16,
            g_s41,
            g_512,
            dranges,
            al_cons(al_list(al_sym("call"), nm, pc), edges),
            al_tail(ir),
            entries
          );
        } else {
          return xav_fp_check_item_insts(
            insts,
            o2i,
            al_fx_add(i, int64_t{1}),
            n,
            it,
            iv,
            niv,
            det_st,
            det_en,
            sse_st,
            vbase,
            text_end,
            dv,
            rw_end,
            g_fma,
            g_f16,
            g_s41,
            g_512,
            dranges,
            edges,
            al_tail(ir),
            entries
          );
        }
      } else {
        const auto tit = xav_fp_find_item(iv, int64_t{0}, niv, tgt);
        if (al_is_null(tit)) {
          return std::vector<AlVal>{
            al_cat(nm, "@", al_str(pc), ": inter-item branch/call targets gap or outside text"),
            nullptr,
            nullptr,
            nullptr,
          };
        } else if ((!(tgt == al_at_c<2>(tit))) &&
          ((al_at_c<2>(tit) == det_st) ||
            (!(al_eq(al_at_c<1>(it), al_sym("stub")) && al_eq(al_at_c<1>(tit), al_sym("stub")))))) {
          return std::vector<AlVal>{
            al_cat(nm, "@", al_str(pc), ": inter-item transfer targets interior offset of ", al_at_c<0>(tit)),
            nullptr,
            nullptr,
            nullptr,
          };
        } else {
          const auto ek = [&]() -> AlVal {
            if (al_eq(kd, al_sym("call"))) {
              return al_sym("call");
            } else if (al_eq(kd, al_sym("jmp"))) {
              return al_sym("tail");
            } else {
              return al_sym("cjmp");
            }
          }();
          const auto en1 = al_if((tgt == al_at_c<2>(tit)), [&]() { return entries; }, [&]() { return al_cons(al_cons(al_at_c<0>(tit), tgt), entries); });
          return xav_fp_check_item_insts(
            insts,
            o2i,
            al_fx_add(i, int64_t{1}),
            n,
            it,
            iv,
            niv,
            det_st,
            det_en,
            sse_st,
            vbase,
            text_end,
            dv,
            rw_end,
            g_fma,
            g_f16,
            g_s41,
            g_512,
            dranges,
            al_cons(al_list(ek, al_at_c<0>(tit), pc), edges),
            al_tail(ir),
            en1
          );
        }
      }
    } else if ((!al_is_null(rk)) &&
      (ra >= al_fx_add(vbase, int64_t{192})) &&
      (ra < al_fx_add(vbase, text_end))) {
      const auto tit = xav_fp_find_item(iv, int64_t{0}, niv, ra);
      if (al_is_null(tit)) {
        return std::vector<AlVal>{
          al_cat(nm, "@", al_str(pc), ": RIP-relative code address targets alignment gap"),
          nullptr,
          nullptr,
          nullptr,
        };
      } else {
        const auto e1 = al_cons(al_list(al_sym("addr"), al_at_c<0>(tit), pc), edges);
        const auto en1 = [&]() -> AlVal {
          if ((ra == al_at_c<2>(tit)) ||
            ((ist == sse_st) &&
              ((ra == al_fx_add(sse_st, int64_t{379})) || (ra == al_fx_add(sse_st, int64_t{394}))))) {
            return entries;
          } else {
            return al_cons(al_cons(al_at_c<0>(tit), ra), entries);
          }
        }();
        return xav_fp_check_item_insts(
          insts,
          o2i,
          al_fx_add(i, int64_t{1}),
          n,
          it,
          iv,
          niv,
          det_st,
          det_en,
          sse_st,
          vbase,
          text_end,
          dv,
          rw_end,
          g_fma,
          g_f16,
          g_s41,
          g_512,
          dranges,
          e1,
          al_tail(ir),
          en1
        );
      }
    } else {
      return xav_fp_check_item_insts(
        insts,
        o2i,
        al_fx_add(i, int64_t{1}),
        n,
        it,
        iv,
        niv,
        det_st,
        det_en,
        sse_st,
        vbase,
        text_end,
        dv,
        rw_end,
        g_fma,
        g_f16,
        g_s41,
        g_512,
        dranges,
        edges,
        al_tail(ir),
        entries
      );
    }
  }
}

/// Intersect two register/slot flag-holding maps (a key stays only if both maps bind it to the same flag id).
// local
[[nodiscard]] AlMap xav_fp_meet_map(AlMap a, AlMap b, std::vector<AlVal> ks, AlMap acc) {
  if (al_list_empty(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    const auto va = al_get(a, k);
    const auto vb = al_get(b, k);
    return xav_fp_meet_map(
      a,
      b,
      al_tail(ks),
      al_if(((!al_is_null(va)) && al_equal(va, vb)), [&]() { return al_put(acc, k, va); }, [&]() { return acc; })
    );
  }
}

/// Meet two abstract states `#(gmask regs slots cc-flag)` at a CFG merge point.
// local
[[nodiscard]] std::vector<AlVal> xav_fp_meet_state(std::vector<AlVal> a, std::vector<AlVal> b) {
  const auto gm = (al_at_c<0>(a) & al_at_c<0>(b));
  const auto rm = xav_fp_meet_map(al_at_c<1>(a), al_at_c<1>(b), al_map_keys(al_at_c<1>(a)), {});
  const auto sm = xav_fp_meet_map(al_at_c<2>(a), al_at_c<2>(b), al_map_keys(al_at_c<2>(a)), {});
  const auto cc = al_if(al_equal(al_at_c<3>(a), al_at_c<3>(b)), [&]() { return al_at_c<3>(a); }, [&]() { return int64_t{0}; });
  return std::vector<AlVal>{gm, rm, sm, cc};
}

/// Remove every 8-byte spill slot `[d, d+8)` in `sm` that overlaps byte range `[wdisp, wdisp + wsz)`.
// local
[[nodiscard]] AlMap xav_fp_kill_overlap_slots(AlMap sm, std::vector<AlVal> ks, int64_t wdisp, int64_t wsz, AlMap acc) {
  if (al_list_empty(ks)) {
    return acc;
  } else {
    const auto d = al_head(ks);
    return xav_fp_kill_overlap_slots(
      sm,
      al_tail(ks),
      wdisp,
      wsz,
      al_if(((d < al_fx_add(wdisp, wsz)) && (al_fx_add(d, int64_t{8}) > wdisp)), [&]() { return acc; }, [&]() { return al_put(acc, d, al_get(sm, d)); })
    );
  }
}

/// Retain only strictly caller-frame 8-byte `rbp`-negative spill slots (`disp <= -8`) from `sm`.
// local
[[nodiscard]] AlMap xav_fp_keep_neg_slots(AlMap sm, std::vector<AlVal> ks, AlMap acc) {
  if (al_list_empty(ks)) {
    return acc;
  } else {
    const auto d = al_head(ks);
    return xav_fp_keep_neg_slots(
      sm,
      al_tail(ks),
      al_if((d <= int64_t{-8}), [&]() { return al_put(acc, d, al_get(sm, d)); }, [&]() { return acc; })
    );
  }
}

/// Build `start-va -> t` map for every verified/pinned/re-encoded item in `iv`.
// local
[[nodiscard]] AlMap xav_fp_call_ok_map(std::vector<AlVal> iv, int64_t i, int64_t n, AlMap m) {
  if (i >= n) {
    return m;
  } else {
    return xav_fp_call_ok_map(
      iv,
      al_fx_add(i, int64_t{1}),
      n,
      al_put(m, al_at_c<2>(al_at(iv, i)), true)
    );
  }
}

/// Strict allowlist step of abstract state `st = #(gmask regs slots cc-flag)` across one decoded instruction `ins`.
/// Any unrecognized/untracked instruction, `rbp`/`rsp` write, `pop`, `push`, or indirect/unknown call kills ALL spill slots;
/// direct `call rel32` to a verified item in `call-ok-m` wipes registers/`cc` while preserving `rbp`-negative spill slots.
// local
[[nodiscard]] std::vector<AlVal> xav_fp_step_state(std::vector<AlVal> st, std::vector<AlVal> ins, int64_t g_fma, int64_t g_f16, int64_t g_s41, int64_t g_512, AlMap call_ok_m) {
  const auto gm = al_at_c<0>(st);
  const auto rm = al_at_c<1>(st);
  const auto sm = al_at_c<2>(st);
  const auto cc = al_at_c<3>(st);
  const auto rop = al_at_c<9>(ins);
  if (!al_is_pair(rop)) {
    return std::vector<AlVal>{gm, AlMap{}, AlMap{}, int64_t{0}};
  } else {
    const auto tag = al_head(rop);
    if (al_eq(tag, al_sym("nop"))) {
      return st;
    } else if (al_eq(tag, al_sym("load-flag"))) {
      const auto r = al_nth(int64_t{1}, rop);
      const auto addr = al_nth(int64_t{2}, rop);
      const auto fid = [&]() -> AlVal {
        if (addr == g_fma) {
          return int64_t{1};
        } else if (addr == g_f16) {
          return int64_t{2};
        } else if ((g_s41 > int64_t{0}) && (addr == g_s41)) {
          return int64_t{3};
        } else if ((g_512 > int64_t{0}) && (addr == g_512)) {
          return int64_t{4};
        } else {
          return int64_t{0};
        }
      }();
      const auto sm1 = al_if(((r == int64_t{5}) || (r == int64_t{4})), [&]() { return AlMap{}; }, [&]() { return sm; });
      return std::vector<AlVal>{
        gm,
        al_if((fid > int64_t{0}), [&]() { return al_put(rm, r, fid); }, [&]() { return al_del(rm, r); }),
        sm1,
        cc,
      };
    } else if (al_eq(tag, al_sym("mov-rr"))) {
      const auto dst = al_nth(int64_t{1}, rop);
      const auto src = al_nth(int64_t{2}, rop);
      const auto v = al_get(rm, src);
      const auto sm1 = al_if(((dst == int64_t{5}) || (dst == int64_t{4})), [&]() { return AlMap{}; }, [&]() { return sm; });
      return std::vector<AlVal>{
        gm,
        al_if(al_is_null(v), [&]() { return al_del(rm, dst); }, [&]() { return al_put(rm, dst, v); }),
        sm1,
        cc,
      };
    } else if (al_eq(tag, al_sym("spill"))) {
      const auto disp = al_nth(int64_t{1}, rop);
      const auto src = al_nth(int64_t{2}, rop);
      const auto v = al_get(rm, src);
      const auto sm1 = xav_fp_kill_overlap_slots(sm, al_map_keys(sm), disp, int64_t{8}, {});
      return std::vector<AlVal>{
        gm,
        rm,
        al_if(al_is_null(v), [&]() { return sm1; }, [&]() { return al_put(sm1, disp, v); }),
        cc,
      };
    } else if (al_eq(tag, al_sym("reload"))) {
      const auto dst = al_nth(int64_t{1}, rop);
      const auto disp = al_nth(int64_t{2}, rop);
      const auto v = al_get(sm, disp);
      const auto sm1 = al_if(((dst == int64_t{5}) || (dst == int64_t{4})), [&]() { return AlMap{}; }, [&]() { return sm; });
      return std::vector<AlVal>{
        gm,
        al_if(al_is_null(v), [&]() { return al_del(rm, dst); }, [&]() { return al_put(rm, dst, v); }),
        sm1,
        cc,
      };
    } else if (al_eq(tag, al_sym("test-r")) || al_eq(tag, al_sym("cmp-r0"))) {
      return std::vector<AlVal>{gm, rm, sm, al_map_get_or(rm, al_nth(int64_t{1}, rop), int64_t{0})};
    } else if (al_eq(tag, al_sym("cmp-m0"))) {
      return std::vector<AlVal>{
        gm,
        rm,
        sm,
        [&]() -> AlVal {
          if (al_nth(int64_t{1}, rop) == g_fma) {
            return int64_t{1};
          } else if (al_nth(int64_t{1}, rop) == g_f16) {
            return int64_t{2};
          } else if ((g_s41 > int64_t{0}) && (al_nth(int64_t{1}, rop) == g_s41)) {
            return int64_t{3};
          } else if ((g_512 > int64_t{0}) && (al_nth(int64_t{1}, rop) == g_512)) {
            return int64_t{4};
          } else {
            return int64_t{0};
          }
        }(),
      };
    } else if (al_eq(tag, al_sym("kill-r"))) {
      const auto r = al_nth(int64_t{1}, rop);
      const auto keep_f = al_nth(int64_t{2}, rop);
      const auto sm1 = al_if(((r == int64_t{5}) || (r == int64_t{4})), [&]() { return AlMap{}; }, [&]() { return sm; });
      return std::vector<AlVal>{
        gm,
        al_del(rm, r),
        sm1,
        al_if(al_truthy(keep_f), [&]() { return cc; }, [&]() { return int64_t{0}; }),
      };
    } else if (al_eq(tag, al_sym("lea-rip")) || al_eq(tag, al_sym("lea-reg"))) {
      const auto r = al_nth(int64_t{1}, rop);
      const auto sm1 = al_if(((r == int64_t{5}) || (r == int64_t{4})), [&]() { return AlMap{}; }, [&]() { return sm; });
      return std::vector<AlVal>{gm, al_del(rm, r), sm1, cc};
    } else if (al_eq(tag, al_sym("kill-slot"))) {
      const auto sm1 = xav_fp_kill_overlap_slots(
        sm,
        al_map_keys(sm),
        al_nth(int64_t{1}, rop),
        al_nth(int64_t{2}, rop),
        {}
      );
      return std::vector<AlVal>{
        gm,
        rm,
        sm1,
        al_if(al_truthy(al_nth(int64_t{3}, rop)), [&]() { return cc; }, [&]() { return int64_t{0}; }),
      };
    } else if (al_eq(tag, al_sym("pop-r"))) {
      return std::vector<AlVal>{gm, al_del(rm, al_nth(int64_t{1}, rop)), AlMap{}, cc};
    } else if (al_eq(tag, al_sym("push-r")) ||
      al_eq(tag, al_sym("push-imm")) ||
      al_eq(tag, al_sym("stk-store"))) {
      return std::vector<AlVal>{gm, rm, AlMap{}, cc};
    } else if (al_eq(tag, al_sym("kill-mem"))) {
      return std::vector<AlVal>{
        gm,
        rm,
        AlMap{},
        al_if(al_truthy(al_nth(int64_t{1}, rop)), [&]() { return cc; }, [&]() { return int64_t{0}; }),
      };
    } else if (al_eq(tag, al_sym("kill-flags"))) {
      return std::vector<AlVal>{gm, rm, sm, int64_t{0}};
    } else if (al_eq(tag, al_sym("direct-call"))) {
      if (al_has(call_ok_m, al_nth(int64_t{1}, rop))) {
        return std::vector<AlVal>{
          gm,
          AlMap{},
          xav_fp_keep_neg_slots(sm, al_map_keys(sm), {}),
          int64_t{0},
        };
      } else {
        return std::vector<AlVal>{gm, AlMap{}, AlMap{}, int64_t{0}};
      }
    } else {
      return std::vector<AlVal>{gm, AlMap{}, AlMap{}, int64_t{0}};
    }
  }
}

/// Propagate state `st` to successor instruction index `dst` in `states`; return `(states1 . wl1)`.
// local
[[nodiscard]] std::pair<std::vector<AlVal>, std::vector<AlVal>> xav_fp_prop_edge(int64_t dst, std::vector<AlVal> st, std::vector<AlVal> states, std::vector<AlVal> wl) {
  if ((dst < int64_t{0}) || (dst >= al_len(states))) {
    return std::pair<std::vector<AlVal>, std::vector<AlVal>>{states, wl};
  } else {
    const auto cur = al_at(states, dst);
    if (al_is_null(cur)) {
      return std::pair<std::vector<AlVal>, std::vector<AlVal>>{al_vec_set(states, dst, st), al_cons(dst, wl)};
    } else {
      const auto joined = xav_fp_meet_state(cur, st);
      if (al_equal(joined, cur)) {
        return std::pair<std::vector<AlVal>, std::vector<AlVal>>{states, wl};
      } else {
        return std::pair<std::vector<AlVal>, std::vector<AlVal>>{al_vec_set(states, dst, joined), al_cons(dst, wl)};
      }
    }
  }
}

/// Fixed-point forward must-analysis over one item's decoded instructions, computing guarded flag masks per PC.
// local
[[nodiscard]] std::vector<AlVal> xav_fp_guard_wl(std::vector<AlVal> wl, std::vector<AlVal> insts, int64_t n, AlMap o2i, std::vector<AlVal> states, int64_t g_fma, int64_t g_f16, int64_t g_s41, int64_t g_512, AlMap call_ok_m) {
  if (al_list_empty(wl)) {
    return states;
  } else {
    const auto i = al_head(wl);
    const auto rem = al_tail(wl);
    const auto st = al_at(states, i);
    const auto ins = al_at(insts, i);
    const auto kd = al_at_c<2>(ins);
    const auto tgt = al_at_c<3>(ins);
    const auto cc = al_at_c<4>(ins);
    const auto st1 = xav_fp_step_state(st, ins, g_fma, g_f16, g_s41, g_512, call_ok_m);
    const auto fall = [&]() -> AlVal {
      if (al_eq(kd, al_sym("jmp")) ||
        al_eq(kd, al_sym("ret")) ||
        al_eq(kd, al_sym("trap")) ||
        al_eq(kd, al_sym("ijmp"))) {
        return int64_t{-1};
      } else {
        return al_fx_add(i, int64_t{1});
      }
    }();
    const auto ti = al_if((al_eq(kd, al_sym("jmp")) || al_eq(kd, al_sym("jcc"))), [&]() { return al_map_get_or(o2i, tgt, int64_t{-1}); }, [&]() { return int64_t{-1}; });
    const auto cc_f = al_at_c<3>(st);
    const auto gbit = [&]() -> AlVal {
      if (cc_f == int64_t{4}) {
        return int64_t{9};
      } else if (cc_f > int64_t{0}) {
        return al_shl(int64_t{1}, al_fx_sub(cc_f, int64_t{1}));
      } else {
        return int64_t{0};
      }
    }();
    const auto st_t = [&]() -> AlVal {
      if (al_eq(kd, al_sym("jcc")) && (cc == int64_t{5}) && (gbit > int64_t{0})) {
        return std::vector<AlVal>{
          (al_at_c<0>(st1) | gbit),
          al_at_c<1>(st1),
          al_at_c<2>(st1),
          int64_t{0},
        };
      } else {
        return st1;
      }
    }();
    const auto st_f = [&]() -> AlVal {
      if (al_eq(kd, al_sym("jcc")) && (cc == int64_t{4}) && (gbit > int64_t{0})) {
        return std::vector<AlVal>{
          (al_at_c<0>(st1) | gbit),
          al_at_c<1>(st1),
          al_at_c<2>(st1),
          int64_t{0},
        };
      } else {
        return st1;
      }
    }();
    const auto r1 = al_if((fall >= int64_t{0}), [&]() { return xav_fp_prop_edge(fall, st_f, states, rem); }, [&]() { return al_cons(states, rem); });
    const auto r2 = al_if((ti >= int64_t{0}), [&]() { return xav_fp_prop_edge(ti, st_t, al_head(r1), al_tail(r1)); }, [&]() { return r1; });
    return xav_fp_guard_wl(
      al_tail(r2),
      insts,
      n,
      o2i,
      al_head(r2),
      g_fma,
      g_f16,
      g_s41,
      g_512,
      call_ok_m
    );
  }
}

/// Seed guard dataflow from every interior entry PC of this item, rejecting any mid-instruction entry PC.
// local
[[nodiscard]] std::vector<AlVal> xav_fp_seed_entries(std::string nm, std::vector<AlVal> pcs, AlMap o2i, std::vector<AlVal> states, std::vector<AlVal> wl) {
  if (al_list_empty(pcs)) {
    return std::vector<AlVal>{"", states, wl};
  } else {
    const auto idx = al_map_get_or(o2i, al_head(pcs), int64_t{-1});
    if (idx < int64_t{0}) {
      return std::vector<AlVal>{
        al_cat(nm, ": entry/reference PC ", al_str(al_head(pcs)), " is not a decoded instruction boundary"),
        states,
        wl,
      };
    } else {
      const auto r = xav_fp_prop_edge(
        idx,
        std::vector<AlVal>{int64_t{0}, AlMap{}, AlMap{}, int64_t{0}},
        states,
        wl
      );
      return xav_fp_seed_entries(nm, al_tail(pcs), o2i, al_head(r), al_tail(r));
    }
  }
}

/// Scan one item's decoded instructions with computed guard states: unreachable code is UNGUARDED (`gm = 0`).
// local
[[nodiscard]] std::vector<AlVal> xav_fp_check_item_fpx(std::vector<AlVal> insts, std::vector<AlVal> states, int64_t i, int64_t n, std::string nm, bool u_fma, bool hw_stub) {
  if (i >= n) {
    return std::vector<AlVal>{"", u_fma};
  } else {
    const auto ins = al_at(insts, i);
    const auto fpx = al_at_c<8>(ins);
    const auto st = al_at(states, i);
    const auto gm = al_if(al_is_null(st), [&]() { return int64_t{0}; }, [&]() { return al_at_c<0>(st); });
    if (al_eq(fpx, al_sym("f16c")) && ((gm & int64_t{2}) == int64_t{0})) {
      return std::vector<AlVal>{
        al_cat(nm, "@", al_str(al_at_c<0>(ins)), ": unguarded F16C instruction (never excused by fpre)"),
        nullptr,
      };
    } else if (al_eq(fpx, al_sym("sse41")) && ((gm & int64_t{4}) == int64_t{0})) {
      return std::vector<AlVal>{
        al_cat(nm, "@", al_str(al_at_c<0>(ins)), ": unguarded SSE4.1 roundsd instruction (never excused by fpre)"),
        nullptr,
      };
    } else if (al_eq(fpx, al_sym("avx512")) && (!hw_stub) && ((gm & int64_t{8}) == int64_t{0})) {
      return std::vector<AlVal>{
        al_cat(nm, "@", al_str(al_at_c<0>(ins)), ": unguarded AVX-512 EVEX instruction (never excused by fpre)"),
        nullptr,
      };
    } else if ((al_eq(fpx, al_sym("fma")) || al_eq(fpx, al_sym("avx2"))) &&
      ((gm & int64_t{1}) == int64_t{0})) {
      return xav_fp_check_item_fpx(insts, states, al_fx_add(i, int64_t{1}), n, nm, true, hw_stub);
    } else {
      return xav_fp_check_item_fpx(insts, states, al_fx_add(i, int64_t{1}), n, nm, u_fma, hw_stub);
    }
  }
}

/// Check whether an item has any unguarded edge into `pprime` (unreachable PCs are treated as UNGUARDED `gm = 0`).
// local
[[nodiscard]] bool xav_fp_has_unguarded_to_pp(std::vector<AlVal> edges, AlMap o2i, std::vector<AlVal> states, AlMap pp) {
  if (al_list_empty(edges)) {
    return false;
  } else {
    const auto e = al_head(edges);
    const auto callee = al_nth(int64_t{1}, e);
    const auto pc = al_nth(int64_t{2}, e);
    const auto idx = al_map_get_or(o2i, pc, int64_t{-1});
    const auto st = al_if((idx >= int64_t{0}), [&]() { return al_at(states, idx); }, [&]() { return nullptr; });
    const auto gm = al_if(al_is_null(st), [&]() { return int64_t{0}; }, [&]() { return al_at_c<0>(st); });
    if (al_has(pp, callee) && ((gm & int64_t{1}) == int64_t{0})) {
      return true;
    } else {
      return xav_fp_has_unguarded_to_pp(al_tail(edges), o2i, states, pp);
    }
  }
}

/// True when item `i` has a reachable non-terminator last instruction and a fall-through gap into `P'` member `i + 1` with `gm & 1 == 0`.
// local
[[nodiscard]] bool xav_fp_unguarded_fall_to_pp(int64_t i, int64_t n, std::vector<AlVal> iv, std::vector<AlVal> insts_v, std::vector<AlVal> states_v, std::string elf, int64_t vbase, AlMap pp) {
  if (al_fx_add(i, int64_t{1}) >= n) {
    return false;
  } else {
    const auto it = al_at(iv, i);
    const auto nxt = al_at(iv, al_fx_add(i, int64_t{1}));
    if ((!(al_has(pp, al_at_c<0>(nxt)))) ||
      (!(xav_fp_pad_falls_through_p(
        elf,
        al_fx_sub(al_at_c<3>(it), vbase),
        al_fx_sub(al_at_c<2>(nxt), vbase)
      )))) {
      return false;
    } else {
      const auto ins_v = al_at(insts_v, i);
      const auto ni = al_len(ins_v);
      if (ni == int64_t{0}) {
        return true;
      } else {
        const auto last_i = al_fx_sub(ni, int64_t{1});
        const auto lkd = al_at_c<2>(al_at(ins_v, last_i));
        const auto lst = al_at(al_at(states_v, i), last_i);
        return ((!al_is_null(lst)) &&
          (!(al_eq(lkd, al_sym("jmp")) ||
            al_eq(lkd, al_sym("ret")) ||
            al_eq(lkd, al_sym("trap")) ||
            al_eq(lkd, al_sym("ijmp")))) &&
          ((al_at_c<0>(lst) & int64_t{1}) == int64_t{0}));
      }
    }
  }
}

/// Iterate `P'` least fixpoint over all items (including `M(f)`, `imm-addr`, and reachable fall-through edges).
// local
[[nodiscard]] AlMap xav_fp_close_pprime(std::vector<AlVal> iv, std::vector<AlVal> insts_v, std::vector<AlVal> edges_v, std::vector<AlVal> cedges_v, std::vector<AlVal> o2i_v, std::vector<AlVal> states_v, std::string elf, int64_t vbase, AlMap pp, int64_t i, int64_t n, bool changed) {
  if (i >= n) {
    if (changed) {
      return xav_fp_close_pprime(
        iv,
        insts_v,
        edges_v,
        cedges_v,
        o2i_v,
        states_v,
        elf,
        vbase,
        pp,
        int64_t{0},
        n,
        false
      );
    } else {
      return pp;
    }
  } else {
    const auto nm = al_at_c<0>(al_at(iv, i));
    if ((!(al_has(pp, nm))) &&
      (xav_fp_has_unguarded_to_pp(al_at(edges_v, i), al_at(o2i_v, i), al_at(states_v, i), pp) ||
        xav_fp_has_unguarded_to_pp(al_at(cedges_v, i), al_at(o2i_v, i), al_at(states_v, i), pp) ||
        xav_fp_unguarded_fall_to_pp(i, n, iv, insts_v, states_v, elf, vbase, pp))) {
      return xav_fp_close_pprime(
        iv,
        insts_v,
        edges_v,
        cedges_v,
        o2i_v,
        states_v,
        elf,
        vbase,
        al_put(pp, nm, true),
        al_fx_add(i, int64_t{1}),
        n,
        true
      );
    } else {
      return xav_fp_close_pprime(
        iv,
        insts_v,
        edges_v,
        cedges_v,
        o2i_v,
        states_v,
        elf,
        vbase,
        pp,
        al_fx_add(i, int64_t{1}),
        n,
        changed
      );
    }
  }
}

/// Build set map `"kind:callee" -> t` from recorded `(kind callee)` edge list.
// local
[[nodiscard]] AlMap xav_fp_edge_set_from_rec(std::vector<AlVal> xs, AlMap m) {
  if (al_list_empty(xs)) {
    return m;
  } else {
    const auto e = al_head(xs);
    return xav_fp_edge_set_from_rec(
      al_tail(xs),
      al_if((al_is_pair(e) && (xav_list_len(e) >= int64_t{2})), [&]() { return al_put(m, al_cat(al_str(al_nth(int64_t{0}, e)), ":", al_str(al_nth(int64_t{1}, e))), true); }, [&]() { return m; })
    );
  }
}

/// Build set map `"kind:callee" -> t` from decoded `(kind callee pc)` edge list.
// local
[[nodiscard]] AlMap xav_fp_edge_set_from_m(std::vector<AlVal> xs, AlMap m) {
  if (al_list_empty(xs)) {
    return m;
  } else {
    const auto e = al_head(xs);
    return xav_fp_edge_set_from_m(
      al_tail(xs),
      al_put(m, al_cat(al_str(al_nth(int64_t{0}, e)), ":", al_str(al_nth(int64_t{1}, e))), true)
    );
  }
}

/// Check T3 (`recorded edges == M(f)` verbatim): REQUIRED on every `rt` and `user` item (never skipped).
// local
[[nodiscard]] std::string xav_fp_check_t3(std::string nm, AlVal kd, AlVal rec_edges, std::vector<AlVal> m_edges) {
  if (al_eq(kd, al_sym("stub"))) {
    return "";
  } else if (!(al_is_pair(rec_edges) && al_eq(al_head(rec_edges), al_sym("edges")))) {
    return al_cat(nm, ": T3 failure: missing required (edges ...) clause");
  } else {
    const auto rec_m = xav_fp_edge_set_from_rec(al_tail(rec_edges), {});
    const auto m_m = xav_fp_edge_set_from_m(m_edges, {});
    if (al_equal(rec_m, m_m)) {
      return "";
    } else {
      return al_cat(nm, ": T3 failure: recorded edges differ from decoded machine edges M(f)");
    }
  }
}

/// Insert all string keys in `xs` into `m`.
// local
[[nodiscard]] AlMap xav_fp_put_list(std::vector<AlVal> xs, AlMap m) {
  if (al_list_empty(xs)) {
    return m;
  } else {
    return xav_fp_put_list(al_tail(xs), al_put(m, al_head(xs), true));
  }
}

/// Add backend-synthesized callees for a specific AIR-L opcode symbol `op` into `m`.
// local
[[nodiscard]] AlMap xav_fp_op_syn_targets(std::string op, AlMap m) {
  if (al_equal(op, "l.sdiv") ||
    al_equal(op, "l.udiv") ||
    al_equal(op, "l.srem") ||
    al_equal(op, "l.urem")) {
    return al_put(m, "rt_div_zero", true);
  } else if (al_equal(op, "l.alloc") || al_equal(op, "l.alloc.fill")) {
    return al_put(m, "rt_alloc", true);
  } else if (al_equal(op, "h.clo.new")) {
    return al_put(m, "rt_alloc_clo", true);
  } else if (al_equal(op, "call.clo") || al_equal(op, "tailcall.clo") || al_equal(op, "h.mv.call")) {
    return al_put(m, "rt_call_clo", true);
  } else if (al_equal(op, "h.arena.enter")) {
    return al_put(m, "rt_arena_enter", true);
  } else if (al_equal(op, "h.arena.exit")) {
    return al_put(al_put(m, "rt_arena_exit", true), "rt_arena_exit_mv", true);
  } else if (al_equal(op, "h.catch.enter")) {
    return al_put(m, "rt_err_catch_depth", true);
  } else if (al_equal(op, "h.catch-ret")) {
    return al_put(al_put(m, "rt_unwind_return", true), "rt_arena_unwind_to", true);
  } else if (al_equal(op, "l.fma")) {
    return al_put(al_put(m, "rt_fma_soft_f64", true), "rt_fma_soft_f32", true);
  } else if (al_equal(op, "l.fmsub")) {
    return al_put(al_put(m, "rt_fmsub_soft_f64", true), "rt_fmsub_soft_f32", true);
  } else if (al_equal(op, "v.fma")) {
    return al_put(al_put(al_put(al_put(m, "rt_fma_soft_v2f64", true), "rt_fma_soft_v4f32", true), "rt_fma_soft_f64", true), "rt_fma_soft_f32", true);
  } else if (al_equal(op, "l.f16.widen")) {
    return al_put(m, "rt_f16_to_f32", true);
  } else if (al_equal(op, "l.f16.narrow")) {
    return al_put(m, "rt_f32_to_f16", true);
  } else if (al_equal(op, "v.f16.widen")) {
    return al_put(m, "rt_f16_widen_v", true);
  } else if (al_equal(op, "v.f16.narrow")) {
    return al_put(m, "rt_f16_narrow_v", true);
  } else if (al_equal(op, "l.ffloor")) {
    return al_put(m, "rt_soft_f64_floor", true);
  } else if (al_equal(op, "l.fceil")) {
    return al_put(m, "rt_soft_f64_ceil", true);
  } else if (al_equal(op, "l.ftrunc")) {
    return al_put(m, "rt_soft_f64_trunc", true);
  } else {
    return m;
  }
}

/// Walk an AIR-L S-expression collecting referenced runtime/user callee symbols and op-synthesized callees into `m`.
// local
[[nodiscard]] AlMap xav_fp_scan_sexp_syms(auto x, AlMap ulbl, AlMap m) {
  if (al_is_pair(x)) {
    const auto hd = al_head(x);
    if ((al_eq(hd, al_sym("sym")) || al_eq(hd, al_sym("fn")) || al_eq(hd, al_sym("label"))) &&
      al_is_pair(al_tail(x))) {
      const auto s = al_str(al_head(al_tail(x)));
      const auto ul = al_get(ulbl, s);
      const auto m1 = al_put(al_if(al_is_str(ul), [&]() { return al_put(m, ul, true); }, [&]() { return m; }), s, true);
      if (al_equal(s, "rt_w1d_vec_writable")) {
        return al_put(m1, "rt_x64_wr_slow", true);
      } else {
        return m1;
      }
    } else if (al_is_sym(hd)) {
      return xav_fp_scan_sexp_syms(al_tail(x), ulbl, xav_fp_op_syn_targets(al_str(hd), m));
    } else {
      return xav_fp_scan_sexp_syms(al_tail(x), ulbl, xav_fp_scan_sexp_syms(hd, ulbl, m));
    }
  } else if (al_is_sym(x)) {
    const auto s = al_str(x);
    const auto ul = al_get(ulbl, s);
    if (al_is_str(ul)) {
      return al_put(m, ul, true);
    } else {
      return m;
    }
  } else {
    return m;
  }
}

/// Collect exact allowed machine callees `Targets(A(f))` for a user AIR-L function.
// local
[[nodiscard]] AlMap xav_fp_air_fn_targets(AlVal air_fn, AlMap user_lbl_m) {
  const auto base = sexp(
    "rt_sb_stack_err",
    "rt_sandbox_fuel_err",
    "rt_err_type",
    "rt_err_pair",
    "rt_err_not_num",
    "rt_err_not_f64",
    "rt_err_arity",
    "rt_err_i64raw_ovf",
    "rt_gc_oom",
    "rt_err_i64_val",
    "rt_b_error",
    "rt_prim_oob",
    "rt_prim_oob_val",
    "rt_err_user",
    "rt_sb_cap_err",
    "rt_err_expects",
    "rt_tail_guard",
    "rt_tail_guard_chk",
    "rt_rem_slot"
  );
  const auto m0 = xav_fp_put_list(base, {});
  return xav_fp_scan_sexp_syms(air_fn, user_lbl_m, m0);
}

/// Collect explicit non-inlined AIR-L direct call targets of `air-fn` (excluding self-tail and inlined predicates) for T2.
// local
[[nodiscard]] AlMap xav_fp_air_explicit_targets(auto x, std::string self_lbl, AlMap ulbl, AlMap iset, AlMap m) {
  if (!al_is_pair(x)) {
    return m;
  } else {
    const auto hd = al_head(x);
    if ((al_eq(hd, al_sym("call")) ||
        al_eq(hd, al_sym("call.u")) ||
        al_eq(hd, al_sym("call.rt")) ||
        al_eq(hd, al_sym("tailcall")) ||
        al_eq(hd, al_sym("tailcall.rt"))) &&
      al_is_pair(al_tail(x)) &&
      al_is_pair(al_head(al_tail(x)))) {
      const auto ref = al_head(al_tail(x));
      const auto raw = al_if((al_is_pair(ref) && al_is_pair(al_tail(ref))), [&]() { return al_str(al_head(al_tail(ref))); }, [&]() { return ""; });
      const auto lbl = al_map_get_or(ulbl, raw, raw);
      const auto inl_p = (al_equal(lbl, "rt_w1d_in_nursery") ||
        al_equal(lbl, "rt_w1d_vec_writable") ||
        al_equal(lbl, "rt_w1d_hash_seed"));
      const auto self_tail_p = ((al_eq(hd, al_sym("tailcall")) || al_eq(hd, al_sym("tailcall.rt"))) &&
        al_equal(lbl, self_lbl));
      return xav_fp_air_explicit_targets(
        al_tail(x),
        self_lbl,
        ulbl,
        iset,
        al_if(((!al_truthy(inl_p)) && (!al_truthy(self_tail_p)) && al_has(iset, lbl)), [&]() { return al_put(m, lbl, true); }, [&]() { return m; })
      );
    } else {
      return xav_fp_air_explicit_targets(
        al_tail(x),
        self_lbl,
        ulbl,
        iset,
        xav_fp_air_explicit_targets(hd, self_lbl, ulbl, iset, m)
      );
    }
  }
}

/// Build set map `callee -> t` from decoded `(kind callee pc)` edge list.
// local
[[nodiscard]] AlMap xav_fp_callee_set(std::vector<AlVal> edges, AlMap m) {
  if (al_list_empty(edges)) {
    return m;
  } else {
    return xav_fp_callee_set(al_tail(edges), al_put(m, al_nth(int64_t{1}, al_head(edges)), true));
  }
}

/// Check T1 (`Targets(M(f)) subset of Targets(A(f))`) for one user item.
// local
[[nodiscard]] std::string xav_fp_check_t1_edges(std::string nm, std::vector<AlVal> edges, AlMap allowed) {
  if (al_list_empty(edges)) {
    return "";
  } else {
    const auto callee = al_nth(int64_t{1}, al_head(edges));
    if (al_has(allowed, callee)) {
      return xav_fp_check_t1_edges(nm, al_tail(edges), allowed);
    } else {
      return al_cat(nm, ": T1 failure: undocumented machine callee ", callee, " not in Targets(A(f))");
    }
  }
}

/// Check T2 (`ExplicitTargets(A(f)) subset of Targets(M(f))`) for one user item.
// local
[[nodiscard]] std::string xav_fp_check_t2_targets(std::string nm, std::vector<AlVal> ks, AlMap m_set) {
  if (al_list_empty(ks)) {
    return "";
  } else if (al_has(m_set, al_head(ks))) {
    return xav_fp_check_t2_targets(nm, al_tail(ks), m_set);
  } else {
    return al_cat(nm, ": T2 failure: AIR-L callee ", al_head(ks), " vanished from machine edges M(f)");
  }
}

/// True when any `(addr ...)` or `(imm-addr ...)` edge in `edges` targets a member of `P'`.
// local
[[nodiscard]] bool xav_fp_has_addr_to_pp(std::vector<AlVal> edges, AlMap pp) {
  if (al_list_empty(edges)) {
    return false;
  } else if ((al_eq(al_nth(int64_t{0}, al_head(edges)), al_sym("addr")) ||
      al_eq(al_nth(int64_t{0}, al_head(edges)), al_sym("imm-addr"))) &&
    al_has(pp, al_nth(int64_t{1}, al_head(edges)))) {
    return true;
  } else {
    return xav_fp_has_addr_to_pp(al_tail(edges), pp);
  }
}

/// Rule (b): reject any data word in `S` whose target item lies in `P'`.
// local
[[nodiscard]] std::string xav_fp_check_s_not_pp(std::vector<AlVal> scan_s, AlMap pp) {
  if (al_list_empty(scan_s)) {
    return "";
  } else {
    const auto tgt = al_nth(int64_t{1}, al_head(scan_s));
    if (al_has(pp, tgt)) {
      return al_cat("rule (b) violation: data word targets item in P': ", tgt);
    } else {
      return xav_fp_check_s_not_pp(al_tail(scan_s), pp);
    }
  }
}

/// Check rules (a), (b), (c), (d) over `P'` using authoritative `fpre-m` (never dump's `ex` boolean).
// local
[[nodiscard]] std::string xav_fp_check_rules(std::vector<AlVal> iv, std::vector<AlVal> edges_v, std::vector<AlVal> cedges_v, AlMap pp, std::vector<AlVal> scan_s, AlMap roots_m, AlMap fpre_m, int64_t i, int64_t n) {
  if (i >= n) {
    return xav_fp_check_s_not_pp(scan_s, pp);
  } else {
    const auto it = al_at(iv, i);
    const auto nm = al_at_c<0>(it);
    const auto kd = al_at_c<1>(it);
    const auto in_pp = al_has(pp, nm);
    if (al_truthy(in_pp) &&
      (al_eq(kd, al_sym("stub")) || al_eq(kd, al_sym("user")) || al_has(roots_m, nm))) {
      return al_cat("rule (a) violation: root/user/stub item in P': ", nm);
    } else if (al_truthy(in_pp) && (!(al_eq(kd, al_sym("rt")) && al_has(fpre_m, nm)))) {
      return al_cat("rule (c) violation: item in P' lacks authoritative (fpre avx2-fma): ", nm);
    } else if (al_truthy(in_pp) && xav_fp_rtsv_p(nm)) {
      return al_cat("rule (d) violation: P' contains RtSv helper: ", nm);
    } else if (xav_fp_has_addr_to_pp(al_at(edges_v, i), pp) ||
      xav_fp_has_addr_to_pp(al_at(cedges_v, i), pp)) {
      return al_cat("rule (b) violation: addr/imm-addr edge from ", nm, " targets item in P'");
    } else {
      return xav_fp_check_rules(
        iv,
        edges_v,
        cedges_v,
        pp,
        scan_s,
        roots_m,
        fpre_m,
        al_fx_add(i, int64_t{1}),
        n
      );
    }
  }
}

/// Find a named clause `(key ...)` inside an `(rt-air-v1 ...)` body, or nil.
// local
[[nodiscard]] AlVal xav_fp_clause(std::vector<AlVal> xs, AlVal key) {
  if (al_list_empty(xs)) {
    return nullptr;
  } else if (al_is_pair(al_head(xs)) && al_eq(al_head(al_head(xs)), key)) {
    return al_tail(al_head(xs));
  } else {
    return xav_fp_clause(al_tail(xs), key);
  }
}

/// Build `air-fn-name -> air-fn-sexp` map.
// local
[[nodiscard]] AlMap xav_fp_index_air_fns(std::vector<AlVal> forms, AlMap m) {
  if (al_list_empty(forms)) {
    return m;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && al_eq(al_head(f), al_sym("func")) && al_is_pair(al_tail(f))) {
      return xav_fp_index_air_fns(al_tail(forms), al_put(m, al_str(al_head(al_tail(f))), f));
    } else {
      return xav_fp_index_air_fns(al_tail(forms), m);
    }
  }
}

/// Build `air-name -> label` map from all `user` items in `iv`.
// local
[[nodiscard]] AlMap xav_fp_user_lbl_map(std::vector<AlVal> iv, int64_t i, int64_t n, AlMap m) {
  if (i >= n) {
    return m;
  } else {
    const auto it = al_at(iv, i);
    return xav_fp_user_lbl_map(
      iv,
      al_fx_add(i, int64_t{1}),
      n,
      al_if(al_eq(al_at_c<1>(it), al_sym("user")), [&]() { return al_put(m, al_at_c<4>(it), al_at_c<0>(it)); }, [&]() { return m; })
    );
  }
}

/// Build item name set map from `iv`.
// local
[[nodiscard]] AlMap xav_fp_item_name_set(std::vector<AlVal> iv, int64_t i, int64_t n, AlMap m) {
  if (i >= n) {
    return m;
  } else {
    return xav_fp_item_name_set(
      iv,
      al_fx_add(i, int64_t{1}),
      n,
      al_put(m, al_at_c<0>(al_at(iv, i)), true)
    );
  }
}

/// Record interior entry PCs `(item-name . pc)` into `ent-m`.
// local
[[nodiscard]] AlMap xav_fp_add_entries(std::vector<AlVal> xs, AlMap m) {
  if (al_list_empty(xs)) {
    return m;
  } else {
    const auto e = al_head(xs);
    const auto nm = al_head(e);
    const auto pc = al_tail(e);
    return xav_fp_add_entries(
      al_tail(xs),
      al_put(m, nm, al_cons(pc, al_map_get_or(m, nm, nullptr)))
    );
  }
}

/// True when any immediate in `imms` lies in executable code `[vbase + 192, vbase + text-end)`.
// local
[[nodiscard]] bool xav_fp_imms_have_code_p(std::vector<AlVal> imms, int64_t vbase, int64_t text_end) {
  if (al_list_empty(imms)) {
    return false;
  } else if ((al_head(imms) >= al_fx_add(vbase, int64_t{192})) &&
    (al_head(imms) < al_fx_add(vbase, text_end))) {
    return true;
  } else {
    return xav_fp_imms_have_code_p(al_tail(imms), vbase, text_end);
  }
}

/// Merge (union) code-pointer register set `m1` into `m0`, returning `(changed . union-map)`.
// local
[[nodiscard]] std::pair<bool, AlMap> xav_fp_cptr_union(std::vector<AlVal> ks, AlMap m0, bool changed) {
  if (al_list_empty(ks)) {
    return std::pair<bool, AlMap>{changed, m0};
  } else {
    const auto k = al_head(ks);
    if (al_has(m0, k)) {
      return xav_fp_cptr_union(al_tail(ks), m0, changed);
    } else {
      return xav_fp_cptr_union(al_tail(ks), al_put(m0, k, true), true);
    }
  }
}

/// Propagate code-pointer register set `cm` to successor instruction index `dst`.
// local
[[nodiscard]] std::pair<std::vector<AlVal>, std::vector<AlVal>> xav_fp_cptr_prop(int64_t dst, AlMap cm, std::vector<AlVal> csts, std::vector<AlVal> wl) {
  if ((dst < int64_t{0}) || (dst >= al_len(csts))) {
    return std::pair<std::vector<AlVal>, std::vector<AlVal>>{csts, wl};
  } else {
    const auto cur = al_at(csts, dst);
    if (al_is_null(cur)) {
      return std::pair<std::vector<AlVal>, std::vector<AlVal>>{al_vec_set(csts, dst, cm), al_cons(dst, wl)};
    } else {
      const auto u = xav_fp_cptr_union(al_map_keys(cm), cur, false);
      if (al_truthy(al_head(u))) {
        return std::pair<std::vector<AlVal>, std::vector<AlVal>>{al_vec_set(csts, dst, al_tail(u)), al_cons(dst, wl)};
      } else {
        return std::pair<std::vector<AlVal>, std::vector<AlVal>>{csts, wl};
      }
    }
  }
}

/// Trusted template-pinned `rt` items that legitimately invoke a vDSO or closure/worker function pointer via `call r/m`.
// local
[[nodiscard]] bool xav_fp_rt_icall_ok_p(std::string nm) {
  return (al_equal(nm, "rt_b_sys_time_ns") ||
    al_equal(nm, "rt_b_sys_wall_seconds") ||
    al_equal(nm, "rt_pal_vdso_gettime_raw") ||
    al_equal(nm, "rt_w2p_pmap_chunk_entry") ||
    al_equal(nm, "rt_w2p_apply1_entry") ||
    al_equal(nm, "rt_w2p_pfold_chunk_entry") ||
    al_equal(nm, "rt_w2p_par_let_entry") ||
    al_equal(nm, "rt_w2p_actor_entry") ||
    al_equal(nm, "rt_w2p_spawn_entry") ||
    al_equal(nm, "rt_w2p_task_entry") ||
    al_equal(nm, "rt_b_funcall") ||
    al_equal(nm, "rt_b_apply"));
}

/// Keep only negative memory/stack-slot taint keys (`< 0`) from `cm` across `kill-all`.
// local
[[nodiscard]] AlMap xav_fp_cptr_keep_mem(std::vector<AlVal> ks, AlMap cm, AlMap acc) {
  if (al_list_empty(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    return xav_fp_cptr_keep_mem(
      al_tail(ks),
      cm,
      al_if((k < int64_t{0}), [&]() { return al_put(acc, k, true); }, [&]() { return acc; })
    );
  }
}

/// Step code-pointer register map `cm` across instruction `ins`, returning `(err . next-cm)`.
/// Rejects indirect calls (`ff /2`), forbidden indirect jumps (`ff /4`), stack-laundered code pointers, and arithmetic on any code-pointer register.
// local
[[nodiscard]] std::pair<std::string, AlMap> xav_fp_cptr_step(std::string nm, AlVal kd_item, std::vector<AlVal> ins, AlMap cm, int64_t vbase, int64_t text_end) {
  const auto pc = al_at_c<0>(ins);
  const auto kd = al_at_c<2>(ins);
  const auto rk = al_at_c<5>(ins);
  const auto ra = al_at_c<6>(ins);
  const auto imms = al_at_c<7>(ins);
  const auto rop = al_at_c<9>(ins);
  const auto tag = al_if(al_is_pair(rop), [&]() { return al_head(rop); }, [&]() { return nullptr; });
  const auto code_lo = al_fx_add(vbase, int64_t{192});
  const auto code_hi = al_fx_add(vbase, text_end);
  if (al_eq(kd, al_sym("icall")) &&
    (!(al_eq(kd_item, al_sym("user")))) &&
    (!(al_eq(kd_item, al_sym("rt")) && xav_fp_rt_icall_ok_p(nm)))) {
    return std::pair<std::string, AlMap>{al_cat(nm, "@", al_str(pc), ": forbidden indirect call (ff /2) in non-trampoline item"), cm};
  } else if (al_eq(kd, al_sym("ijmp")) && (!(al_eq(kd_item, al_sym("user"))))) {
    return std::pair<std::string, AlMap>{al_cat(nm, "@", al_str(pc), ": forbidden indirect jump (ff /4) in non-user item"), cm};
  } else if (al_eq(kd, al_sym("ret")) && al_has(cm, int64_t{-2})) {
    return std::pair<std::string, AlMap>{al_cat(nm, "@", al_str(pc), ": code-pointer stack store before ret"), cm};
  } else if (al_eq(tag, al_sym("push-r")) && al_has(cm, al_nth(int64_t{1}, rop))) {
    return std::pair<std::string, AlMap>{al_cat(nm, "@", al_str(pc), ": code-pointer pushed to stack from r", al_str(al_nth(int64_t{1}, rop))), cm};
  } else if (al_eq(tag, al_sym("push-imm")) && xav_fp_imms_have_code_p(imms, vbase, text_end)) {
    return std::pair<std::string, AlMap>{al_cat(nm, "@", al_str(pc), ": code-pointer immediate pushed to stack"), cm};
  } else if (al_eq(tag, al_sym("lea-rip")) &&
    al_eq(rk, al_sym("lea")) &&
    (ra >= code_lo) &&
    (ra < code_hi)) {
    return std::pair<std::string, AlMap>{"", al_put(cm, al_nth(int64_t{1}, rop), true)};
  } else if (al_eq(tag, al_sym("lea-rip"))) {
    return std::pair<std::string, AlMap>{"", al_del(cm, al_nth(int64_t{1}, rop))};
  } else if (al_eq(tag, al_sym("lea-reg"))) {
    if (al_has(cm, al_nth(int64_t{2}, rop))) {
      return std::pair<std::string, AlMap>{al_cat(nm, "@", al_str(pc), ": code-pointer arithmetic via lea on r", al_str(al_nth(int64_t{2}, rop))), cm};
    } else {
      return std::pair<std::string, AlMap>{"", al_del(cm, al_nth(int64_t{1}, rop))};
    }
  } else if (al_eq(tag, al_sym("mov-rr"))) {
    const auto dst = al_nth(int64_t{1}, rop);
    const auto src = al_nth(int64_t{2}, rop);
    return std::pair<std::string, AlMap>{"", al_if(al_has(cm, src), [&]() { return al_put(cm, dst, true); }, [&]() { return al_del(cm, dst); })};
  } else if (al_eq(tag, al_sym("spill"))) {
    const auto d = al_nth(int64_t{1}, rop);
    const auto s = al_nth(int64_t{2}, rop);
    if (d >= int64_t{0}) {
      return std::pair<std::string, AlMap>{"", al_if(al_has(cm, s), [&]() { return al_put(cm, int64_t{-2}, true); }, [&]() { return cm; })};
    } else {
      const auto k = al_fx_sub(int64_t{-1000}, d);
      return std::pair<std::string, AlMap>{"", al_if(al_has(cm, s), [&]() { return al_put(cm, k, true); }, [&]() { return al_del(cm, k); })};
    }
  } else if (al_eq(tag, al_sym("stk-store"))) {
    return std::pair<std::string, AlMap>{"", al_if(al_has(cm, al_nth(int64_t{1}, rop)), [&]() { return al_put(cm, int64_t{-2}, true); }, [&]() { return cm; })};
  } else if (al_eq(tag, al_sym("reload"))) {
    const auto r = al_nth(int64_t{1}, rop);
    const auto k = al_fx_sub(int64_t{-1000}, al_nth(int64_t{2}, rop));
    return std::pair<std::string, AlMap>{"", al_if((al_has(cm, k) || al_has(cm, int64_t{-2})), [&]() { return al_put(cm, r, true); }, [&]() { return al_del(cm, r); })};
  } else if (al_eq(tag, al_sym("pop-r"))) {
    const auto r = al_nth(int64_t{1}, rop);
    return std::pair<std::string, AlMap>{"", al_if(al_has(cm, int64_t{-2}), [&]() { return al_put(cm, r, true); }, [&]() { return al_del(cm, r); })};
  } else if (al_eq(tag, al_sym("kill-r"))) {
    const auto r = al_nth(int64_t{1}, rop);
    const auto keep_f = al_nth(int64_t{2}, rop);
    if ((!al_truthy(keep_f)) && al_has(cm, r)) {
      return std::pair<std::string, AlMap>{al_cat(nm, "@", al_str(pc), ": code-pointer arithmetic on r", al_str(r)), cm};
    } else if (al_truthy(keep_f) &&
      (al_has(cm, int64_t{-2}) || xav_fp_imms_have_code_p(imms, vbase, text_end))) {
      return std::pair<std::string, AlMap>{"", al_put(cm, r, true)};
    } else {
      return std::pair<std::string, AlMap>{"", al_del(cm, r)};
    }
  } else if (al_eq(tag, al_sym("xchg")) && (al_len(cm) > int64_t{0})) {
    return std::pair<std::string, AlMap>{al_cat(nm, "@", al_str(pc), ": code-pointer laundered via xchg"), cm};
  } else if (al_eq(tag, al_sym("kill-all")) || al_eq(tag, al_sym("direct-call"))) {
    return std::pair<std::string, AlMap>{"", xav_fp_cptr_keep_mem(al_map_keys(cm), cm, {})};
  } else {
    return std::pair<std::string, AlMap>{"", cm};
  }
}

/// Worklist checking code-pointer arithmetic and indirect transfers over all decoded instructions of one item.
// local
[[nodiscard]] std::string xav_fp_cptr_wl(std::vector<AlVal> wl, std::vector<AlVal> insts, AlMap o2i, std::vector<AlVal> csts, std::string nm, AlVal kd_item, int64_t vbase, int64_t text_end) {
  if (al_list_empty(wl)) {
    return "";
  } else {
    const auto i = al_head(wl);
    const auto rem = al_tail(wl);
    const auto cm = al_at(csts, i);
    const auto ins = al_at(insts, i);
    const auto sr = xav_fp_cptr_step(nm, kd_item, ins, cm, vbase, text_end);
    if (!(al_equal(al_head(sr), ""))) {
      return al_head(sr);
    } else {
      const auto kd = al_at_c<2>(ins);
      const auto tgt = al_at_c<3>(ins);
      const auto cm1 = al_tail(sr);
      const auto fall = [&]() -> AlVal {
        if (al_eq(kd, al_sym("jmp")) ||
          al_eq(kd, al_sym("ret")) ||
          al_eq(kd, al_sym("trap")) ||
          al_eq(kd, al_sym("ijmp"))) {
          return int64_t{-1};
        } else {
          return al_fx_add(i, int64_t{1});
        }
      }();
      const auto ti = al_if((al_eq(kd, al_sym("jmp")) || al_eq(kd, al_sym("jcc"))), [&]() { return al_map_get_or(o2i, tgt, int64_t{-1}); }, [&]() { return int64_t{-1}; });
      const auto r1 = al_if((fall >= int64_t{0}), [&]() { return xav_fp_cptr_prop(fall, cm1, csts, rem); }, [&]() { return al_cons(csts, rem); });
      const auto r2 = al_if((ti >= int64_t{0}), [&]() { return xav_fp_cptr_prop(ti, cm1, al_head(r1), al_tail(r1)); }, [&]() { return r1; });
      return xav_fp_cptr_wl(al_tail(r2), insts, o2i, al_head(r2), nm, kd_item, vbase, text_end);
    }
  }
}

/// Verify no code-pointer arithmetic or forbidden indirect transfers occur in non-trampoline item `nm`.
// local
[[nodiscard]] std::string xav_fp_check_code_ptr_arith(std::string nm, AlVal kd_item, std::vector<AlVal> insts, AlMap o2i, int64_t vbase, int64_t text_end) {
  const auto n = al_len(insts);
  if ((n == int64_t{0}) ||
    (al_eq(kd_item, al_sym("stub")) && (!(al_equal(nm, "xa_init_program"))))) {
    return "";
  } else {
    const auto csts = al_vec_make(n, nullptr);
    const auto r0 = xav_fp_cptr_prop(int64_t{0}, {}, csts, {});
    return xav_fp_cptr_wl(al_tail(r0), insts, o2i, al_head(r0), nm, kd_item, vbase, text_end);
  }
}

/// Decode every tiled item, enforce exclusive writes/immediates/edges/code-ptr-arith/T1/T2/T3, and collect per-item decode tables.
// local
[[nodiscard]] std::vector<AlVal> xav_fp_decode_all(std::vector<AlVal> iv, int64_t i, int64_t n, std::string elf, int64_t vbase, int64_t text_end, int64_t dv, int64_t rw_end, int64_t det_st, int64_t det_en, int64_t sse_st, int64_t g_fma, int64_t g_f16, int64_t g_s41, int64_t g_512, std::vector<AlVal> dranges, AlMap air_m, AlMap ulbl, AlMap iset, std::vector<AlVal> insts_v, std::vector<AlVal> o2i_v, std::vector<AlVal> edges_v, std::vector<AlVal> cedges_v, AlMap ent_m) {
  if (i >= n) {
    return std::vector<AlVal>{"", insts_v, o2i_v, edges_v, cedges_v, ent_m};
  } else {
    const auto it = al_at(iv, i);
    const auto nm = al_at_c<0>(it);
    const auto kd = al_at_c<1>(it);
    const auto st = al_at_c<2>(it);
    const auto en = al_at_c<3>(it);
    const auto dec_en = al_if((st == sse_st), [&]() { return al_fx_add(st, int64_t{379}); }, [&]() { return en; });
    const auto dr = xav_fp_decode_item_loop(
      elf,
      al_fx_sub(st, vbase),
      al_fx_sub(dec_en, vbase),
      vbase,
      int64_t{0},
      {},
      {}
    );
    if (!(al_equal(al_at_c<0>(dr), ""))) {
      return std::vector<AlVal>{al_at_c<0>(dr), insts_v, o2i_v, edges_v, cedges_v, ent_m};
    } else {
      const auto ins_v = al_at_c<1>(dr);
      const auto o2i = al_at_c<2>(dr);
      const auto cr = xav_fp_check_item_insts(
        ins_v,
        o2i,
        int64_t{0},
        al_len(ins_v),
        it,
        iv,
        n,
        det_st,
        det_en,
        sse_st,
        vbase,
        text_end,
        dv,
        rw_end,
        g_fma,
        g_f16,
        g_s41,
        g_512,
        dranges,
        {},
        {},
        {}
      );
      if (!(al_equal(al_at_c<0>(cr), ""))) {
        return std::vector<AlVal>{al_at_c<0>(cr), insts_v, o2i_v, edges_v, cedges_v, ent_m};
      } else {
        const auto edges = al_at_c<1>(cr);
        const auto cedges = al_at_c<2>(cr);
        const auto cpe = xav_fp_check_code_ptr_arith(nm, kd, ins_v, o2i, vbase, text_end);
        const auto t3e = al_if(al_equal(cpe, ""), [&]() { return xav_fp_check_t3(nm, kd, al_at_c<6>(it), edges); }, [&]() { return cpe; });
        const auto miss_air = (al_eq(kd, al_sym("user")) && (!(al_has(air_m, al_at_c<4>(it)))));
        const auto t1e = [&]() -> AlVal {
          if (!(al_equal(t3e, ""))) {
            return t3e;
          } else if (al_truthy(miss_air)) {
            return al_cat(nm, ": user item missing verified AIR-L body: ", al_str(al_at_c<4>(it)));
          } else if (al_eq(kd, al_sym("user"))) {
            return xav_fp_check_t1_edges(
              nm,
              edges,
              xav_fp_air_fn_targets(al_get(air_m, al_at_c<4>(it)), ulbl)
            );
          } else {
            return "";
          }
        }();
        const auto t2e = [&]() -> AlVal {
          if (al_equal(t1e, "") && al_eq(kd, al_sym("user"))) {
            return xav_fp_check_t2_targets(
              nm,
              al_map_keys(xav_fp_air_explicit_targets(al_get(air_m, al_at_c<4>(it)), nm, ulbl, iset, {})),
              xav_fp_callee_set(edges, {})
            );
          } else {
            return "";
          }
        }();
        if (!(al_equal(t1e, ""))) {
          return std::vector<AlVal>{t1e, insts_v, o2i_v, edges_v, cedges_v, ent_m};
        } else if (!(al_equal(t2e, ""))) {
          return std::vector<AlVal>{t2e, insts_v, o2i_v, edges_v, cedges_v, ent_m};
        } else {
          return xav_fp_decode_all(
            iv,
            al_fx_add(i, int64_t{1}),
            n,
            elf,
            vbase,
            text_end,
            dv,
            rw_end,
            det_st,
            det_en,
            sse_st,
            g_fma,
            g_f16,
            g_s41,
            g_512,
            dranges,
            air_m,
            ulbl,
            iset,
            al_vec_set(insts_v, i, ins_v),
            al_vec_set(o2i_v, i, o2i),
            al_vec_set(edges_v, i, edges),
            al_vec_set(cedges_v, i, cedges),
            xav_fp_add_entries(al_at_c<3>(cr), ent_m)
          );
        }
      }
    }
  }
}

/// Add interior data-word targets from `S` as entry nodes (rejecting any interior target in the detector).
// local
[[nodiscard]] std::vector<AlVal> xav_fp_s_entries(std::vector<AlVal> scan_s, std::vector<AlVal> iv, int64_t niv, int64_t det_st, int64_t det_en, AlMap m) {
  if (al_list_empty(scan_s)) {
    return std::vector<AlVal>{"", m};
  } else {
    const auto d = al_head(scan_s);
    const auto nm = al_nth(int64_t{1}, d);
    const auto va = al_nth(int64_t{2}, d);
    const auto it = xav_fp_find_item(iv, int64_t{0}, niv, va);
    if ((va > det_st) && (va < det_en)) {
      return std::vector<AlVal>{"data word targets interior offset of detector", m};
    } else if ((!al_is_null(it)) && (!(va == al_at_c<2>(it)))) {
      return xav_fp_s_entries(
        al_tail(scan_s),
        iv,
        niv,
        det_st,
        det_en,
        al_put(m, nm, al_cons(va, al_map_get_or(m, nm, nullptr)))
      );
    } else {
      return xav_fp_s_entries(al_tail(scan_s), iv, niv, det_st, det_en, m);
    }
  }
}

/// Run per-item guard dataflow and seed `P0` with items holding unguarded FMA (failing immediately on unguarded F16C/SSE4.1 or mid-inst entry).
// local
[[nodiscard]] std::vector<AlVal> xav_fp_run_guards(std::vector<AlVal> iv, int64_t i, int64_t n, std::vector<AlVal> insts_v, std::vector<AlVal> o2i_v, AlMap ent_m, int64_t g_fma, int64_t g_f16, int64_t g_s41, int64_t g_512, AlMap call_ok_m, std::vector<AlVal> states_v, AlMap p0) {
  if (i >= n) {
    return std::vector<AlVal>{"", states_v, p0};
  } else {
    const auto it = al_at(iv, i);
    const auto nm = al_at_c<0>(it);
    const auto ins_v = al_at(insts_v, i);
    const auto o2i = al_at(o2i_v, i);
    const auto ni = al_len(ins_v);
    const auto sts = al_vec_make(ni, nullptr);
    const auto r0 = [&]() -> AlVal {
      if (ni > int64_t{0}) {
        return xav_fp_prop_edge(
          int64_t{0},
          std::vector<AlVal>{int64_t{0}, AlMap{}, AlMap{}, int64_t{0}},
          sts,
          {}
        );
      } else {
        return al_cons(sts, nullptr);
      }
    }();
    const auto r1 = xav_fp_seed_entries(
      nm,
      al_narrow<std::vector<AlVal>>(al_map_get_or(ent_m, nm, nullptr)),
      o2i,
      al_head(r0),
      al_tail(r0)
    );
    if (!(al_equal(al_at_c<0>(r1), ""))) {
      return std::vector<AlVal>{al_at_c<0>(r1), states_v, p0};
    } else {
      const auto sts1 = xav_fp_guard_wl(
        al_at_c<2>(r1),
        ins_v,
        ni,
        o2i,
        al_at_c<1>(r1),
        g_fma,
        g_f16,
        g_s41,
        g_512,
        call_ok_m
      );
      const auto hw_avx2 = (al_eq(al_at_c<1>(it), al_sym("stub")) && xav_fp_hw_avx2_stub_p(nm));
      const auto fr = xav_fp_check_item_fpx(ins_v, sts1, int64_t{0}, ni, nm, false, al_truthy(hw_avx2));
      if (!(al_equal(al_at_c<0>(fr), ""))) {
        return std::vector<AlVal>{al_at_c<0>(fr), states_v, p0};
      } else {
        return xav_fp_run_guards(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          insts_v,
          o2i_v,
          ent_m,
          g_fma,
          g_f16,
          g_s41,
          g_512,
          call_ok_m,
          al_vec_set(states_v, i, sts1),
          al_if((al_truthy(al_at_c<1>(fr)) && (!al_truthy(hw_avx2))), [&]() { return al_put(p0, nm, true); }, [&]() { return p0; })
        );
      }
    }
  }
}

/// Collect all root names from `(roots (core ...) (err ...) (static ...))` into a map.
// local
[[nodiscard]] AlMap xav_fp_roots_map(AlVal rcl, AlMap m) {
  if (!al_is_pair(rcl)) {
    return m;
  } else {
    const auto g = al_head(rcl);
    return xav_fp_roots_map(
      al_tail(rcl),
      al_if(al_is_pair(g), [&]() { return xav_fp_put_list(al_tail(g), m); }, [&]() { return m; })
    );
  }
}

/// Check that every authoritative root in `xs` is present in `roots-m` and in `iset`.
// local
[[nodiscard]] std::string xav_fp_check_auth_roots(std::vector<AlVal> xs, AlMap roots_m, AlMap iset, std::string kind) {
  if (al_list_empty(xs)) {
    return "";
  } else if (!(al_has(roots_m, al_head(xs)))) {
    return al_cat("rt-air-v1 missing authoritative ", kind, " root: ", al_head(xs));
  } else if (!(al_has(iset, al_head(xs)))) {
    return al_cat("closure mismatch: authoritative ", kind, " root missing from items: ", al_head(xs));
  } else {
    return xav_fp_check_auth_roots(al_tail(xs), roots_m, iset, kind);
  }
}

/// Verify all listed roots exist in `iset` and cover authoritative `core-roots` and `err-roots`.
// local
[[nodiscard]] std::string xav_fp_check_roots_all(AlMap roots_m, std::vector<AlVal> core_r, std::vector<AlVal> err_r, AlMap iset) {
  const auto e1 = xav_fp_check_auth_roots(core_r, roots_m, iset, "core");
  if (!(al_equal(e1, ""))) {
    return e1;
  } else {
    const auto e2 = xav_fp_check_auth_roots(err_r, roots_m, iset, "err");
    if (!(al_equal(e2, ""))) {
      return e2;
    } else {
      return xav_fp_check_roots_loop(al_map_keys(roots_m), iset);
    }
  }
}

/// Verify every listed root exists in the tiled image.
// local
[[nodiscard]] std::string xav_fp_check_roots_loop(std::vector<AlVal> ks, AlMap iset) {
  if (al_list_empty(ks)) {
    return "";
  } else if (al_has(iset, al_head(ks))) {
    return xav_fp_check_roots_loop(al_tail(ks), iset);
  } else {
    return al_cat("closure mismatch: root missing from rt-air-v1 items: ", al_head(ks));
  }
}

/// Verify a parsed `(xa-air-mir-dump ... (rt-air-v1 ...))` form against linked `elf` bytes using trusted grounding.
// effects: (!fs !exec)
[[nodiscard]] std::string xav_fpre_verify_image_form(std::string elf, auto form0, std::string comp, std::string td) {
  const auto lay = xav_elf_image_layout(elf);
  const auto text_end = al_at_c<0>(lay);
  const auto data_off = al_at_c<1>(lay);
  const auto data_filesz = al_at_c<2>(lay);
  const auto data_memsz = al_at_c<3>(lay);
  const auto entry = al_at_c<4>(lay);
  const auto vbase = int64_t{4194304};
  const auto dv = al_fx_add(vbase, data_off);
  const auto rw_end = al_fx_add(dv, data_memsz);
  if (text_end == int64_t{0}) {
    return "unsupported linked image layout";
  } else if (!(al_is_pair(form0) &&
    (xav_list_len(form0) == int64_t{6}) &&
    al_is_pair(al_nth(int64_t{5}, form0)) &&
    al_eq(al_head(al_nth(int64_t{5}, form0)), al_sym("rt-air-v1")))) {
    return "linked-image verification requires an x86-64 MIR dump with (rt-air-v1 ...)";
  } else {
    const auto rtv = al_tail(al_nth(int64_t{5}, form0));
    const auto items_cl = xav_fp_clause(rtv, al_sym("items"));
    const auto dargs_cl = xav_fp_clause(rtv, al_sym("data-args"));
    const auto iargs_cl = xav_fp_clause(rtv, al_sym("init-args"));
    const auto dobjs_cl = xav_fp_clause(rtv, al_sym("data-objs"));
    const auto drefs_cl = xav_fp_clause(rtv, al_sym("drefs"));
    const auto roots_cl = xav_fp_clause(rtv, al_sym("roots"));
    const auto pi = xav_fp_parse_items(
      items_cl,
      elf,
      vbase,
      text_end,
      al_fx_add(vbase, int64_t{192}),
      {},
      {}
    );
    if (!(al_equal(al_at_c<0>(pi), ""))) {
      return al_at_c<0>(pi);
    } else {
      const auto iv = al_at_c<1>(pi);
      const auto niv = al_len(iv);
      const auto start_it = xav_fp_find_item(iv, int64_t{0}, niv, entry);
      if (al_is_null(start_it) ||
        (!(al_eq(al_at_c<1>(start_it), al_sym("stub")))) ||
        (!(al_at_c<2>(start_it) == entry))) {
        return "ELF e_entry does not match _start stub start";
      } else {
        const auto sdr = xav_fp_decode_item_loop(
          elf,
          al_fx_sub(al_at_c<2>(start_it), vbase),
          al_fx_sub(al_at_c<3>(start_it), vbase),
          vbase,
          int64_t{0},
          {},
          {}
        );
        if (!(al_equal(al_at_c<0>(sdr), ""))) {
          return al_cat("_start decode failed: ", al_at_c<0>(sdr));
        } else {
          const auto det_it = xav_fp_find_det_from_start(
            al_at_c<1>(sdr),
            int64_t{0},
            al_len(al_at_c<1>(sdr)),
            iv,
            niv,
            elf,
            vbase
          );
          if (al_is_null(det_it)) {
            return "missing canonical m4b_detect_cpu_features stub reached from _start";
          } else {
            const auto dr = xav_fp_check_detector(
              elf,
              vbase,
              data_off,
              dv,
              data_filesz,
              data_memsz,
              iv,
              niv,
              det_it
            );
            if (!(al_equal(al_at_c<0>(dr), ""))) {
              return al_at_c<0>(dr);
            } else {
              return xav_fpre_verify_image_body(
                elf,
                form0,
                comp,
                td,
                iv,
                niv,
                vbase,
                text_end,
                data_off,
                dv,
                data_filesz,
                data_memsz,
                rw_end,
                det_it,
                al_at_c<1>(dr),
                al_at_c<2>(dr),
                al_at_c<3>(dr),
                al_at_c<4>(dr),
                dargs_cl,
                iargs_cl,
                dobjs_cl,
                drefs_cl,
                roots_cl
              );
            }
          }
        }
      }
    }
  }
}

/// Compute max GC slot count from `(142 5 -8 c)` running-count stores in `insts` (0 if none).
// local
[[nodiscard]] int64_t xav_fp_mir_max_ngc(std::vector<AlVal> insts, int64_t mx) {
  if (al_list_empty(insts)) {
    return mx;
  } else {
    const auto ins = al_head(insts);
    if (al_is_pair(ins) &&
      (al_head(ins) == int64_t{142}) &&
      (al_nth(int64_t{1}, ins) == int64_t{5}) &&
      (al_nth(int64_t{2}, ins) == int64_t{-8}) &&
      al_truthy(fixnump(al_nth(int64_t{3}, ins)))) {
      return xav_fp_mir_max_ngc(
        al_tail(insts),
        al_if((al_nth(int64_t{3}, ins) > mx), [&]() { return al_nth(int64_t{3}, ins); }, [&]() { return mx; })
      );
    } else {
      return xav_fp_mir_max_ngc(al_tail(insts), mx);
    }
  }
}

/// Normalize `-O2` `meta-ngc` on USER-MIR entries when omitted (`0`) in older dumps, preserving optional `(ev 1 ...)` evidence.
// local
[[nodiscard]] std::vector<AlVal> xav_fp_norm_mir_fns(std::vector<AlVal> fns, bool o2_p, std::vector<AlVal> acc) {
  if (al_list_empty(fns)) {
    return al_reverse(acc);
  } else {
    const auto fe = al_head(fns);
    const auto flen = xav_list_len(fe);
    const auto ngc0 = al_nth(int64_t{1}, fe);
    const auto ngc = al_if((o2_p && al_truthy(fixnump(ngc0)) && (ngc0 == int64_t{0})), [&]() { return xav_fp_mir_max_ngc(al_nth(int64_t{4}, fe), int64_t{0}); }, [&]() { return ngc0; });
    const auto jts = al_if((flen >= int64_t{6}), [&]() { return al_nth(int64_t{5}, fe); }, [&]() { return nullptr; });
    const auto nfe = [&]() -> AlVal {
      if (flen >= int64_t{7}) {
        return al_list(
          al_nth(int64_t{0}, fe),
          ngc,
          al_nth(int64_t{2}, fe),
          al_nth(int64_t{3}, fe),
          al_nth(int64_t{4}, fe),
          jts,
          al_nth(int64_t{6}, fe)
        );
      } else {
        return al_list(
          al_nth(int64_t{0}, fe),
          ngc,
          al_nth(int64_t{2}, fe),
          al_nth(int64_t{3}, fe),
          al_nth(int64_t{4}, fe),
          jts
        );
      }
    }();
    return xav_fp_norm_mir_fns(al_tail(fns), o2_p, al_cons(nfe, acc));
  }
}

/// Verify AIR-H, AIR-L (unprivileged), and post-RA USER-MIR before byte binding.
// local
[[nodiscard]] std::string xav_fp_verify_user_ir(auto form0) {
  const auto o2_p = al_equal(al_nth(int64_t{1}, form0), "air-m4b-o2");
  const auto mir_fns = xav_fp_norm_mir_fns(al_nth(int64_t{4}, form0), al_truthy(o2_p), {});
  const auto form5 = al_list(
    al_head(form0),
    al_nth(int64_t{1}, form0),
    al_nth(int64_t{2}, form0),
    al_nth(int64_t{3}, form0),
    mir_fns
  );
  const auto [ok, msg, _af, _mf, _mi] = xav_verify_air_form_rt(form5, xav_make_rt_tables_image());
  if (al_truthy(ok)) {
    return "";
  } else {
    return al_cat("USER AIR/MIR verification failed: ", msg);
  }
}

/// Check all trusted grounding invariants: data-objs, runtime file-backed data bytes, stub prefix pin,
/// template-backed `rt` item bytes, and re-encoded `user` item bytes.
// local
[[nodiscard]] std::string xav_fp_check_grounding_all(std::string elf, std::vector<AlVal> iv, int64_t niv, int64_t vbase, int64_t text_end, int64_t data_off, int64_t dv, int64_t data_filesz, int64_t rw_end, int64_t g_fma, int64_t g_f16, int64_t g_sha, auto dobjs_cl, AlMap dm, std::vector<AlVal> dranges, std::vector<AlVal> g) {
  const auto fb_end = al_fx_add(dv, data_filesz);
  const auto rtdsz = al_nth(int64_t{1}, g);
  const auto rt_bss_sz = al_nth(int64_t{2}, g);
  const auto e1 = xav_fp_check_grounded_dobjs(
    al_narrow<std::vector<AlVal>>(dobjs_cl),
    dm,
    dv,
    fb_end,
    rw_end,
    al_nth(int64_t{0}, g),
    rtdsz,
    rt_bss_sz,
    al_nth(int64_t{3}, g),
    g_fma,
    g_f16,
    g_sha
  );
  const auto e2 = al_if(al_equal(e1, ""), [&]() { return xav_fp_check_rt_fb_bytes(elf, data_off, data_filesz, rtdsz, al_nth(int64_t{8}, g)); }, [&]() { return e1; });
  const auto e3 = [&]() -> AlVal {
    if (al_equal(e2, "")) {
      return xav_fp_check_stub_pin(
        iv,
        niv,
        elf,
        vbase,
        text_end,
        al_nth(int64_t{9}, g),
        al_nth(int64_t{11}, g)
      );
    } else {
      return e2;
    }
  }();
  const auto e4 = [&]() -> AlVal {
    if (al_equal(e3, "")) {
      return xav_fp_check_rt_reenc(
        iv,
        int64_t{0},
        niv,
        elf,
        vbase,
        xav_fp_rt_reenc_map(al_nth(int64_t{10}, g), {}),
        al_fx_add(dv, rtdsz),
        al_fx_sub(rw_end, rt_bss_sz),
        dranges
      );
    } else {
      return e3;
    }
  }();
  if (al_equal(e4, "")) {
    return xav_fp_check_user_reenc(
      iv,
      int64_t{0},
      niv,
      elf,
      vbase,
      xav_fp_reenc_map(al_nth(int64_t{7}, g), {})
    );
  } else {
    return e4;
  }
}

/// Second half of `xav-fpre-verify-image-form`: full AIR/MIR verify, trusted grounding, data-objs, rt/stub/user byte pins.
// local
// effects: (!fs !exec)
[[nodiscard]] std::string xav_fpre_verify_image_body(std::string elf, auto form0, std::string comp, std::string td, std::vector<AlVal> iv, int64_t niv, int64_t vbase, int64_t text_end, int64_t data_off, int64_t dv, int64_t data_filesz, [[maybe_unused]] int64_t data_memsz, int64_t rw_end, std::vector<AlVal> det_it, int64_t g_fma, int64_t g_f16, int64_t g_sha, int64_t sse_st, auto dargs_cl, auto iargs_cl, auto dobjs_cl, auto drefs_cl, auto roots_cl) {
  const auto iset = xav_fp_item_name_set(iv, int64_t{0}, niv, {});
  const auto do_ = xav_fp_parse_data_objs(
    al_narrow<std::vector<AlVal>>(dobjs_cl),
    dv,
    rw_end,
    dv,
    iset,
    {},
    {}
  );
  const auto uf = xav_fp_extract_ufns(al_nth(int64_t{4}, form0), {});
  const auto ir_err = al_if((al_equal(al_at_c<0>(do_), "") && al_truthy(al_head(uf))), [&]() { return xav_fp_verify_user_ir(form0); }, [&]() { return ""; });
  if (!(al_equal(al_at_c<0>(do_), ""))) {
    return al_at_c<0>(do_);
  } else if (!(al_is_pair(dargs_cl) && (xav_list_len(dargs_cl) == int64_t{2}))) {
    return "missing or malformed data-args clause";
  } else if (!(al_is_pair(iargs_cl) && (xav_list_len(iargs_cl) == int64_t{7}))) {
    return "missing or malformed init-args clause";
  } else if (!al_truthy(al_head(uf))) {
    return "malformed or raw-byte USER-MIR function entry";
  } else if (!(al_equal(ir_err, ""))) {
    return ir_err;
  } else {
    const auto o2_p = al_equal(al_nth(int64_t{1}, form0), "air-m4b-o2");
    const auto cli_main_p = (!(xav_fp_has_stub_p(iv, int64_t{0}, niv, "m4b_run_cli_call")));
    const auto rt_items = xav_fp_collect_rt_items(iv, int64_t{0}, niv, {});
    const auto gr = xav_fp_run_grounding(
      comp,
      td,
      al_nth(int64_t{0}, dargs_cl),
      al_nth(int64_t{1}, dargs_cl),
      dv,
      vbase,
      xav_fp_collect_lbl_pairs(
        iv,
        int64_t{0},
        niv,
        al_narrow<std::vector<AlVal>>(dobjs_cl),
        {}
      ),
      al_tail(uf),
      rt_items,
      al_truthy(o2_p),
      al_truthy(cli_main_p),
      al_narrow<std::vector<AlVal>>(iargs_cl)
    );
    if (!al_truthy(al_head(gr))) {
      return al_tail(gr);
    } else {
      const auto g = al_tail(gr);
      const auto gerr = xav_fp_check_grounding_all(
        elf,
        iv,
        niv,
        vbase,
        text_end,
        data_off,
        dv,
        data_filesz,
        rw_end,
        g_fma,
        g_f16,
        g_sha,
        dobjs_cl,
        al_at_c<1>(do_),
        al_at_c<2>(do_),
        g
      );
      if (!(al_equal(gerr, ""))) {
        return gerr;
      } else {
        const auto s41_o = al_get(al_at_c<1>(do_), "rt_has_sse41");
        const auto a512_o = al_get(al_at_c<1>(do_), "rt_has_avx512vl_dq");
        return xav_fpre_verify_image_tail(
          elf,
          form0,
          iv,
          niv,
          vbase,
          text_end,
          data_off,
          dv,
          data_filesz,
          rw_end,
          det_it,
          g_fma,
          g_f16,
          al_if(al_is_pair(s41_o), [&]() { return al_head(s41_o); }, [&]() { return int64_t{0}; }),
          al_if(al_is_pair(a512_o), [&]() { return al_head(a512_o); }, [&]() { return int64_t{0}; }),
          sse_st,
          al_at_c<2>(do_),
          drefs_cl,
          roots_cl,
          al_nth(int64_t{4}, g),
          al_nth(int64_t{5}, g),
          xav_fp_put_list(al_nth(int64_t{6}, g), {})
        );
      }
    }
  }
}

/// Final stage of linked-image verification: `drefs = S`, full item decode/T1-T3, roots, guard dataflow, and rules (a)-(d).
// local
[[nodiscard]] std::string xav_fpre_verify_image_tail(std::string elf, auto form0, std::vector<AlVal> iv, int64_t niv, int64_t vbase, int64_t text_end, int64_t data_off, int64_t dv, int64_t data_filesz, int64_t rw_end, std::vector<AlVal> det_it, int64_t g_fma, int64_t g_f16, int64_t g_s41, int64_t g_512, int64_t sse_st, std::vector<AlVal> dranges, auto drefs_cl, auto roots_cl, std::vector<AlVal> core_r, std::vector<AlVal> err_r, AlMap fpre_m) {
  const auto sr = xav_fp_scan_s_loop(
    elf,
    data_off,
    dv,
    int64_t{0},
    (data_filesz & int64_t{-8}),
    iv,
    niv,
    vbase,
    text_end,
    g_fma,
    g_f16,
    g_s41,
    g_512,
    {}
  );
  if (!(al_equal(al_at_c<0>(sr), ""))) {
    return al_at_c<0>(sr);
  } else {
    const auto scan_s = al_at_c<1>(sr);
    if (!(al_equal(drefs_cl, scan_s))) {
      return "recorded drefs differ from authoritative image data-word scan S";
    } else {
      const auto det_st = al_at_c<2>(det_it);
      const auto det_en = al_at_c<3>(det_it);
      const auto se = xav_fp_s_entries(scan_s, iv, niv, det_st, det_en, {});
      if (!(al_equal(al_at_c<0>(se), ""))) {
        return al_at_c<0>(se);
      } else {
        const auto air_l = al_nth(int64_t{3}, form0);
        const auto air_m = al_if((al_is_pair(air_l) && al_is_pair(al_tail(air_l))), [&]() { return xav_fp_index_air_fns(al_tail(al_tail(air_l)), {}); }, [&]() { return AlMap{}; });
        const auto ulbl = xav_fp_user_lbl_map(iv, int64_t{0}, niv, {});
        const auto iset = xav_fp_item_name_set(iv, int64_t{0}, niv, {});
        const auto da = xav_fp_decode_all(
          iv,
          int64_t{0},
          niv,
          elf,
          vbase,
          text_end,
          dv,
          rw_end,
          det_st,
          det_en,
          sse_st,
          g_fma,
          g_f16,
          g_s41,
          g_512,
          dranges,
          air_m,
          ulbl,
          iset,
          al_vec_make(niv, std::vector<AlVal>{}),
          al_vec_make(niv, AlMap{}),
          al_vec_make(niv, nullptr),
          al_vec_make(niv, nullptr),
          al_at_c<1>(se)
        );
        if (!(al_equal(al_at_c<0>(da), ""))) {
          return al_at_c<0>(da);
        } else {
          const auto roots_m = xav_fp_roots_map(roots_cl, {});
          const auto re = al_if((al_len(roots_m) == int64_t{0}), [&]() { return "rt-air-v1 roots list is empty"; }, [&]() { return xav_fp_check_roots_all(roots_m, core_r, err_r, iset); });
          if (!(al_equal(re, ""))) {
            return re;
          } else {
            const auto call_ok_m = xav_fp_call_ok_map(iv, int64_t{0}, niv, {});
            const auto gr = xav_fp_run_guards(
              iv,
              int64_t{0},
              niv,
              al_at_c<1>(da),
              al_at_c<2>(da),
              al_at_c<5>(da),
              g_fma,
              g_f16,
              g_s41,
              g_512,
              call_ok_m,
              al_vec_make(niv, std::vector<AlVal>{}),
              {}
            );
            if (!(al_equal(al_at_c<0>(gr), ""))) {
              return al_at_c<0>(gr);
            } else {
              const auto pp = xav_fp_close_pprime(
                iv,
                al_at_c<1>(da),
                al_at_c<3>(da),
                al_at_c<4>(da),
                al_at_c<2>(da),
                al_at_c<1>(gr),
                elf,
                vbase,
                al_at_c<2>(gr),
                int64_t{0},
                niv,
                false
              );
              return xav_fp_check_rules(
                iv,
                al_at_c<3>(da),
                al_at_c<4>(da),
                pp,
                scan_s,
                roots_m,
                fpre_m,
                int64_t{0},
                niv
              );
            }
          }
        }
      }
    }
  }
}

/// Verify a linked x86-64 ELF at `elf-path` against its `(rt-air-v1 ...)` dump at `mir-path`; return "" on PASS.
// effects: (!fs !exec !try)
[[nodiscard]] std::string xav_fpre_verify_image_files(std::string elf_path, std::string mir_path, std::string comp, std::string td) {
  const auto r = al_try([=]() -> AlVal {
    const auto forms = al_parse_lisp(al_read_file(mir_path));
    if (al_is_pair(forms) && al_is_null(al_tail(forms))) {
      return xav_fpre_verify_image_form(al_read_file(elf_path), al_head(forms), comp, td);
    } else {
      return "expected exactly one MIR dump form";
    }
  });
  if (al_eq(al_at_c<0>(r), al_sym("ok"))) {
    return al_at_c<1>(r);
  } else {
    return al_cat("linked-image verification error: ", al_str(al_at_c<1>(r)));
  }
}

/// Encode a list of byte integers into a raw byte string for synthetic decoder unit tests.
// local
[[nodiscard]] std::string xav_fp_u_bytes(std::vector<AlVal> bs, std::vector<AlVal> acc) {
  if (al_list_empty(bs)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    return xav_fp_u_bytes(al_tail(bs), al_cons(al_bytes_byte(al_head(bs)), acc));
  }
}

/// Encode 32-bit little-endian relative displacement `tgt - frm-next`.
// local
[[nodiscard]] std::string xav_fp_u_rel32(int64_t frm_next, int64_t tgt) {
  return al_bytes_u32((al_fx_sub(tgt, frm_next) & int64_t{4294967295LL}));
}

/// Repeat byte `b` `n` times (used to build a synthetic 1024-byte ELF prefix).
// local
[[nodiscard]] std::string xav_fp_u_rep(int64_t b, int64_t n, std::vector<AlVal> acc) {
  if (n <= int64_t{0}) {
    return al_bytes_concat(acc);
  } else {
    return xav_fp_u_rep(b, al_fx_sub(n, int64_t{1}), al_cons(al_bytes_byte(b), acc));
  }
}

/// Run decoder, item-instruction check, code-pointer check, and guard dataflow directly on raw bytes `raw`
/// (unmasked by rt-template or stub byte pins). Returns `(err . unguarded-fma-p)`.
// local
[[nodiscard]] std::pair<std::string, bool> xav_fp_u_eval(std::string nm, AlVal kd, std::string raw) {
  const auto vbase = int64_t{4194304};
  const auto text_end = int64_t{4096};
  const auto dv = int64_t{4198400};
  const auto rw_end = int64_t{4202496};
  const auto g_fma = int64_t{4198464};
  const auto g_f16 = int64_t{4198472};
  const auto g_s41 = int64_t{4198480};
  const auto g_512 = int64_t{4198488};
  const auto det_st = int64_t{4194560};
  const auto det_en = int64_t{4195087};
  const auto sse_st = int64_t{4195100};
  const auto st = int64_t{4195328};
  const auto en = al_fx_add(st, al_len(raw));
  const auto elf = al_cat(xav_fp_u_rep(int64_t{0}, int64_t{1024}, {}), raw);
  const auto it = std::vector<AlVal>{nm, kd, st, en, nullptr, "", nullptr};
  const auto iv = std::vector<AlVal>{
    std::vector<AlVal>{
      "m4b_detect_cpu_features",
      al_sym("stub"),
      det_st,
      det_en,
      nullptr,
      "",
      nullptr,
    },
    it,
    std::vector<AlVal>{
      "xfn_target",
      al_sym("user"),
      int64_t{4196352},
      int64_t{4196416},
      "target",
      "",
      nullptr,
    },
  };
  const auto dranges = al_list(
    al_cons(g_fma, al_fx_add(g_fma, int64_t{8})),
    al_cons(g_f16, al_fx_add(g_f16, int64_t{8})),
    al_cons(g_s41, al_fx_add(g_s41, int64_t{8})),
    al_cons(g_512, al_fx_add(g_512, int64_t{8}))
  );
  const auto dr = xav_fp_decode_item_loop(
    elf,
    int64_t{1024},
    al_fx_add(int64_t{1024}, al_len(raw)),
    vbase,
    int64_t{0},
    {},
    {}
  );
  if (!(al_equal(al_at_c<0>(dr), ""))) {
    return std::pair<std::string, bool>{al_at_c<0>(dr), nullptr};
  } else {
    const auto ins_v = al_at_c<1>(dr);
    const auto o2i = al_at_c<2>(dr);
    const auto cr = xav_fp_check_item_insts(
      ins_v,
      o2i,
      int64_t{0},
      al_len(ins_v),
      it,
      iv,
      int64_t{3},
      det_st,
      det_en,
      sse_st,
      vbase,
      text_end,
      dv,
      rw_end,
      g_fma,
      g_f16,
      g_s41,
      g_512,
      dranges,
      {},
      {},
      {}
    );
    if (!(al_equal(al_at_c<0>(cr), ""))) {
      return std::pair<std::string, bool>{al_at_c<0>(cr), nullptr};
    } else {
      const auto cpe = xav_fp_check_code_ptr_arith(nm, kd, ins_v, o2i, vbase, text_end);
      if (!(al_equal(cpe, ""))) {
        return std::pair<std::string, bool>{cpe, nullptr};
      } else {
        const auto call_ok_m = xav_fp_call_ok_map(iv, int64_t{0}, int64_t{3}, {});
        const auto gr = xav_fp_run_guards(
          std::vector<AlVal>{it},
          int64_t{0},
          int64_t{1},
          std::vector<AlVal>{ins_v},
          std::vector<AlVal>{o2i},
          {},
          g_fma,
          g_f16,
          g_s41,
          g_512,
          call_ok_m,
          std::vector<AlVal>{std::vector<AlVal>{}},
          {}
        );
        if (!(al_equal(al_at_c<0>(gr), ""))) {
          return std::pair<std::string, bool>{al_at_c<0>(gr), nullptr};
        } else {
          return std::pair<std::string, bool>{"", al_has(al_at_c<2>(gr), nm)};
        }
      }
    }
  }
}

/// Assert a direct decoder unit case produces an error containing `want` (or `"GUARDED"`/`"UNGUARDED"` FMA status).
// local
[[nodiscard]] std::string xav_fp_u_expect(std::string tag, std::string nm, AlVal kd, std::string raw, std::string want) {
  const auto r = xav_fp_u_eval(nm, kd, raw);
  if (al_equal(want, "GUARDED")) {
    if (al_equal(al_head(r), "") && (!al_truthy(al_tail(r)))) {
      return "";
    } else {
      return al_cat("fpre unit ", tag, ": expected guarded FMA, got ", al_str(r));
    }
  } else if (al_equal(want, "UNGUARDED")) {
    if (al_equal(al_head(r), "") && al_truthy(al_tail(r))) {
      return "";
    } else {
      return al_cat("fpre unit ", tag, ": expected unguarded FMA, got ", al_head(r));
    }
  } else if ((!(al_equal(al_head(r), ""))) &&
    (al_string_find(al_head(r), want, int64_t{0}) >= int64_t{0})) {
    return "";
  } else {
    return al_cat("fpre unit ", tag, ": expected '", want, "', got '", al_head(r), "'");
  }
}

/// Build direct-call spill-slot preservation and kill unit cases (unmasked by byte pins).
// local
[[nodiscard]] std::vector<AlVal> xav_fp_u_call_cases(int64_t st, int64_t g_fma, int64_t tgt, std::string fma_ret) {
  const auto ld_r11 = al_cat(xav_fp_u_bytes(sexp(int64_t{76}, int64_t{139}, int64_t{29}), {}), xav_fp_u_rel32(al_fx_add(st, int64_t{7}), g_fma));
  const auto sp_neg = xav_fp_u_bytes(sexp(int64_t{76}, int64_t{137}, int64_t{93}, int64_t{240}), {});
  const auto rl_neg = xav_fp_u_bytes(
    sexp(
      int64_t{76},
      int64_t{139},
      int64_t{93},
      int64_t{240},
      int64_t{77},
      int64_t{133},
      int64_t{219},
      int64_t{117},
      int64_t{1},
      int64_t{195}
    ),
    {}
  );
  const auto sp_pos = xav_fp_u_bytes(sexp(int64_t{76}, int64_t{137}, int64_t{93}, int64_t{16}), {});
  const auto rl_pos = xav_fp_u_bytes(
    sexp(
      int64_t{76},
      int64_t{139},
      int64_t{93},
      int64_t{16},
      int64_t{77},
      int64_t{133},
      int64_t{219},
      int64_t{117},
      int64_t{1},
      int64_t{195}
    ),
    {}
  );
  const auto c_dcall = al_cat(ld_r11, sp_neg, al_bytes_byte(int64_t{232}), xav_fp_u_rel32(al_fx_add(st, int64_t{16}), tgt), rl_neg, fma_ret);
  const auto c_icall = al_cat(ld_r11, sp_neg, xav_fp_u_bytes(sexp(int64_t{255}, int64_t{208}), {}), rl_neg, fma_ret);
  const auto c_rspw = al_cat(ld_r11, sp_neg, xav_fp_u_bytes(
    sexp(int64_t{72}, int64_t{131}, int64_t{196}, int64_t{16}, int64_t{232}),
    {}
  ), xav_fp_u_rel32(al_fx_add(st, int64_t{20}), tgt), rl_neg, fma_ret);
  const auto c_pop = al_cat(ld_r11, sp_neg, xav_fp_u_bytes(sexp(int64_t{91}, int64_t{232}), {}), xav_fp_u_rel32(al_fx_add(st, int64_t{17}), tgt), rl_neg, fma_ret);
  const auto c_pos = al_cat(ld_r11, sp_pos, al_bytes_byte(int64_t{232}), xav_fp_u_rel32(al_fx_add(st, int64_t{16}), tgt), rl_pos, fma_ret);
  return std::vector<AlVal>{
    al_list("dcall-spill-ok", "xfn_u", al_sym("user"), c_dcall, "GUARDED"),
    al_list("icall-kills-spill", "xfn_u", al_sym("user"), c_icall, "UNGUARDED"),
    al_list("rspw-kills-spill", "xfn_u", al_sym("user"), c_rspw, "UNGUARDED"),
    al_list("pop-kills-spill", "xfn_u", al_sym("user"), c_pop, "UNGUARDED"),
    al_list("pos-slot-kills-spill", "xfn_u", al_sym("user"), c_pos, "UNGUARDED"),
  };
}

/// Run all direct decoder, code-pointer, and guard-dataflow unit tests; return "" on PASS.
[[nodiscard]] std::string xav_fpre_decoder_unit_tests() {
  const auto st = int64_t{4195328};
  const auto g_fma = int64_t{4198464};
  const auto g_f16 = int64_t{4198472};
  const auto g_s41 = int64_t{4198480};
  const auto g_512 = int64_t{4198488};
  const auto det_st = int64_t{4194560};
  const auto tgt = int64_t{4196352};
  const auto fma_ret = xav_fp_u_bytes(
    sexp(int64_t{196}, int64_t{226}, int64_t{241}, int64_t{184}, int64_t{194}, int64_t{195}),
    {}
  );
  const auto s41_ret = xav_fp_u_bytes(
    sexp(
      int64_t{102},
      int64_t{15},
      int64_t{58},
      int64_t{11},
      int64_t{192},
      int64_t{9},
      int64_t{195}
    ),
    {}
  );
  const auto vpmullq_ret = xav_fp_u_bytes(
    sexp(
      int64_t{98},
      int64_t{242},
      int64_t{245},
      int64_t{40},
      int64_t{64},
      int64_t{194},
      int64_t{195}
    ),
    {}
  );
  const auto vprolq_ret = xav_fp_u_bytes(
    sexp(
      int64_t{98},
      int64_t{241},
      int64_t{253},
      int64_t{40},
      int64_t{114},
      int64_t{201},
      int64_t{7},
      int64_t{195}
    ),
    {}
  );
  const auto tail_r11 = al_cat(xav_fp_u_bytes(
    sexp(int64_t{77}, int64_t{133}, int64_t{219}, int64_t{117}, int64_t{1}, int64_t{195}),
    {}
  ), fma_ret);
  const auto tail_rbx = al_cat(xav_fp_u_bytes(
    sexp(int64_t{72}, int64_t{133}, int64_t{219}, int64_t{117}, int64_t{1}, int64_t{195}),
    {}
  ), fma_ret);
  const auto c_ptra = al_cat(xav_fp_u_bytes(sexp(int64_t{72}, int64_t{141}, int64_t{5}), {}), xav_fp_u_rel32(al_fx_add(st, int64_t{7}), tgt), xav_fp_u_bytes(
    sexp(int64_t{72}, int64_t{131}, int64_t{192}, int64_t{40}, int64_t{255}, int64_t{224}),
    {}
  ));
  const auto c_deta = al_cat(xav_fp_u_bytes(sexp(int64_t{72}, int64_t{141}, int64_t{5}), {}), xav_fp_u_rel32(al_fx_add(st, int64_t{7}), det_st), xav_fp_u_bytes(
    sexp(
      int64_t{72},
      int64_t{131},
      int64_t{192},
      int64_t{64},
      int64_t{255},
      int64_t{208},
      int64_t{195}
    ),
    {}
  ));
  const auto c_stk = al_cat(xav_fp_u_bytes(sexp(int64_t{72}, int64_t{141}, int64_t{5}), {}), xav_fp_u_rel32(al_fx_add(st, int64_t{7}), tgt), xav_fp_u_bytes(
    sexp(
      int64_t{72},
      int64_t{137},
      int64_t{68},
      int64_t{36},
      int64_t{248},
      int64_t{72},
      int64_t{139},
      int64_t{76},
      int64_t{36},
      int64_t{248},
      int64_t{72},
      int64_t{131},
      int64_t{193},
      int64_t{40},
      int64_t{81},
      int64_t{195}
    ),
    {}
  ));
  const auto c_pret = al_cat(xav_fp_u_bytes(sexp(int64_t{72}, int64_t{141}, int64_t{5}), {}), xav_fp_u_rel32(al_fx_add(st, int64_t{7}), tgt), xav_fp_u_bytes(
    sexp(
      int64_t{80},
      int64_t{89},
      int64_t{72},
      int64_t{131},
      int64_t{193},
      int64_t{40},
      int64_t{81},
      int64_t{195}
    ),
    {}
  ));
  const auto c_dret = al_cat(xav_fp_u_bytes(sexp(int64_t{72}, int64_t{141}, int64_t{5}), {}), xav_fp_u_rel32(al_fx_add(st, int64_t{7}), det_st), xav_fp_u_bytes(
    sexp(
      int64_t{80},
      int64_t{89},
      int64_t{72},
      int64_t{131},
      int64_t{193},
      int64_t{64},
      int64_t{81},
      int64_t{195}
    ),
    {}
  ));
  const auto c_iret = al_cat(al_bytes_byte(int64_t{104}), al_bytes_u32(tgt), al_bytes_byte(int64_t{195}));
  const auto c_fsl = al_cat(xav_fp_u_bytes(sexp(int64_t{100}, int64_t{76}, int64_t{139}, int64_t{29}), {}), xav_fp_u_rel32(al_fx_add(st, int64_t{8}), g_fma), tail_r11);
  const auto c_gsl = al_cat(xav_fp_u_bytes(sexp(int64_t{101}, int64_t{76}, int64_t{139}, int64_t{29}), {}), xav_fp_u_rel32(al_fx_add(st, int64_t{8}), g_fma), tail_r11);
  const auto c_fsc = al_cat(xav_fp_u_bytes(sexp(int64_t{100}, int64_t{72}, int64_t{131}, int64_t{61}), {}), xav_fp_u_rel32(al_fx_add(st, int64_t{9}), g_fma), xav_fp_u_bytes(sexp(int64_t{0}, int64_t{117}, int64_t{1}, int64_t{195}), {}), fma_ret);
  const auto c_hb1 = al_cat(xav_fp_u_bytes(sexp(int64_t{72}, int64_t{139}, int64_t{29}), {}), xav_fp_u_rel32(al_fx_add(st, int64_t{7}), g_fma), xav_fp_u_bytes(sexp(int64_t{183}, int64_t{1}), {}), tail_rbx);
  const auto c_hb2 = al_cat(xav_fp_u_bytes(sexp(int64_t{72}, int64_t{139}, int64_t{29}), {}), xav_fp_u_rel32(al_fx_add(st, int64_t{7}), g_fma), xav_fp_u_bytes(sexp(int64_t{128}, int64_t{199}, int64_t{1}), {}), tail_rbx);
  const auto c_s41_ok = al_cat(xav_fp_u_bytes(sexp(int64_t{76}, int64_t{139}, int64_t{29}), {}), xav_fp_u_rel32(al_fx_add(st, int64_t{7}), g_s41), xav_fp_u_bytes(
    sexp(int64_t{77}, int64_t{133}, int64_t{219}, int64_t{117}, int64_t{1}, int64_t{195}),
    {}
  ), s41_ret);
  const auto c_s41_bad = al_cat(xav_fp_u_bytes(sexp(int64_t{76}, int64_t{139}, int64_t{29}), {}), xav_fp_u_rel32(al_fx_add(st, int64_t{7}), g_f16), xav_fp_u_bytes(
    sexp(int64_t{77}, int64_t{133}, int64_t{219}, int64_t{117}, int64_t{1}, int64_t{195}),
    {}
  ), s41_ret);
  const auto c_512_ok = al_cat(xav_fp_u_bytes(sexp(int64_t{76}, int64_t{139}, int64_t{29}), {}), xav_fp_u_rel32(al_fx_add(st, int64_t{7}), g_512), xav_fp_u_bytes(
    sexp(
      int64_t{77},
      int64_t{133},
      int64_t{219},
      int64_t{117},
      int64_t{1},
      int64_t{195},
      int64_t{98},
      int64_t{242},
      int64_t{245},
      int64_t{40},
      int64_t{64},
      int64_t{194}
    ),
    {}
  ), vprolq_ret);
  const auto c_512_bad = al_cat(xav_fp_u_bytes(sexp(int64_t{76}, int64_t{139}, int64_t{29}), {}), xav_fp_u_rel32(al_fx_add(st, int64_t{7}), g_fma), xav_fp_u_bytes(
    sexp(int64_t{77}, int64_t{133}, int64_t{219}, int64_t{117}, int64_t{1}, int64_t{195}),
    {}
  ), vpmullq_ret);
  const auto cases = al_list(
    al_list(
      "ptrarith",
      "xa_init_program",
      al_sym("stub"),
      c_ptra,
      "code-pointer arithmetic"
    ),
    al_list(
      "detarith",
      "xa_init_program",
      al_sym("stub"),
      c_deta,
      "code-pointer arithmetic"
    ),
    al_list("stk", "xa_init_program", al_sym("stub"), c_stk, "code-pointer"),
    al_list(
      "pushret",
      "xa_init_program",
      al_sym("stub"),
      c_pret,
      "code-pointer pushed to stack"
    ),
    al_list(
      "detret",
      "xa_init_program",
      al_sym("stub"),
      c_dret,
      "code-pointer pushed to stack"
    ),
    al_list(
      "immret",
      "xa_init_program",
      al_sym("stub"),
      c_iret,
      "code-pointer immediate pushed to stack"
    ),
    al_list(
      "fsload",
      "xa_init_program",
      al_sym("stub"),
      c_fsl,
      "forbidden RIP-relative access to guard flag"
    ),
    al_list(
      "gsload",
      "xa_init_program",
      al_sym("stub"),
      c_gsl,
      "forbidden RIP-relative access to guard flag"
    ),
    al_list(
      "fscmp",
      "xa_init_program",
      al_sym("stub"),
      c_fsc,
      "forbidden RIP-relative access to guard flag"
    ),
    al_list(
      "fma-stub",
      "xa_init_program",
      al_sym("stub"),
      fma_ret,
      "contains forbidden FMA/F16C instruction"
    ),
    al_list(
      "sse41-stub",
      "xa_init_program",
      al_sym("stub"),
      s41_ret,
      "contains forbidden FMA/F16C instruction"
    ),
    al_list(
      "sse41-roundsd-unguarded",
      "xfn_u",
      al_sym("user"),
      s41_ret,
      "unguarded SSE4.1 roundsd instruction"
    ),
    al_list(
      "sse41-roundsd-wrong-flag",
      "xfn_u",
      al_sym("user"),
      c_s41_bad,
      "unguarded SSE4.1 roundsd instruction"
    ),
    al_list("sse41-roundsd-guarded", "xfn_u", al_sym("user"), c_s41_ok, "GUARDED"),
    al_list(
      "avx512-stub",
      "xa_init_program",
      al_sym("stub"),
      vpmullq_ret,
      "contains forbidden FMA/F16C instruction"
    ),
    al_list(
      "avx512-vpmullq-unguarded",
      "xfn_u",
      al_sym("user"),
      vpmullq_ret,
      "unguarded AVX-512 EVEX instruction"
    ),
    al_list(
      "avx512-vprolq-unguarded",
      "xfn_u",
      al_sym("user"),
      vprolq_ret,
      "unguarded AVX-512 EVEX instruction"
    ),
    al_list(
      "avx512-vpmullq-wrong-flag",
      "xfn_u",
      al_sym("user"),
      c_512_bad,
      "unguarded AVX-512 EVEX instruction"
    ),
    al_list("avx512-vpmullq-vprolq-guarded", "xfn_u", al_sym("user"), c_512_ok, "GUARDED"),
    al_list(
      "avx2-vpaddq-unguarded",
      "xfn_u",
      al_sym("user"),
      xav_fp_u_bytes(
        sexp(int64_t{197}, int64_t{245}, int64_t{212}, int64_t{194}, int64_t{195}),
        {}
      ),
      "UNGUARDED"
    ),
    al_list(
      "avx2-vpxor-unguarded",
      "xfn_u",
      al_sym("user"),
      xav_fp_u_bytes(
        sexp(int64_t{196}, int64_t{225}, int64_t{117}, int64_t{239}, int64_t{194}, int64_t{195}),
        {}
      ),
      "UNGUARDED"
    ),
    al_list(
      "avx2-vmovdqu-unguarded",
      "xfn_u",
      al_sym("user"),
      xav_fp_u_bytes(
        sexp(int64_t{196}, int64_t{225}, int64_t{126}, int64_t{111}, int64_t{193}, int64_t{195}),
        {}
      ),
      "UNGUARDED"
    ),
    al_list(
      "avx2-vpsubq-unguarded",
      "xfn_u",
      al_sym("user"),
      xav_fp_u_bytes(
        sexp(int64_t{196}, int64_t{225}, int64_t{117}, int64_t{251}, int64_t{194}, int64_t{195}),
        {}
      ),
      "UNGUARDED"
    ),
    al_list(
      "avx-vmovq-unguarded",
      "xfn_u",
      al_sym("user"),
      xav_fp_u_bytes(
        sexp(int64_t{196}, int64_t{225}, int64_t{249}, int64_t{110}, int64_t{192}, int64_t{195}),
        {}
      ),
      "UNGUARDED"
    ),
    al_list(
      "avx2-vpaddq-guarded",
      "xfn_u",
      al_sym("user"),
      al_cat(xav_fp_u_bytes(sexp(int64_t{76}, int64_t{139}, int64_t{29}), {}), xav_fp_u_rel32(al_fx_add(st, int64_t{7}), g_fma), xav_fp_u_bytes(
        sexp(
          int64_t{77},
          int64_t{133},
          int64_t{219},
          int64_t{117},
          int64_t{1},
          int64_t{195},
          int64_t{197},
          int64_t{245},
          int64_t{212},
          int64_t{194},
          int64_t{195}
        ),
        {}
      )),
      "GUARDED"
    ),
    al_list("highbyte", "rt_unit", al_sym("rt"), c_hb1, "UNGUARDED"),
    al_list("highbyte2", "rt_unit", al_sym("rt"), c_hb2, "UNGUARDED")
  );
  const auto e1 = xav_fp_u_run_cases(cases);
  if (al_equal(e1, "")) {
    return xav_fp_u_run_cases(xav_fp_u_call_cases(st, g_fma, tgt, fma_ret));
  } else {
    return e1;
  }
}

/// Run a list of `(tag nm kd raw want)` direct decoder unit cases; return "" on all-pass or first failure message.
// local
[[nodiscard]] std::string xav_fp_u_run_cases(std::vector<AlVal> cs) {
  if (al_list_empty(cs)) {
    return "";
  } else {
    const auto c = al_head(cs);
    const auto e = xav_fp_u_expect(
      al_nth(int64_t{0}, c),
      al_nth(int64_t{1}, c),
      al_nth(int64_t{2}, c),
      al_nth(int64_t{3}, c),
      al_nth(int64_t{4}, c)
    );
    if (al_equal(e, "")) {
      return xav_fp_u_run_cases(al_tail(cs));
    } else {
      return e;
    }
  }
}

