// [Alien pure view (cpp) | 148 fns, 0 structs | 60 effectful]
// effects: sys-exec=13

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
template <typename M, typename K> inline auto al_del(const M& m, const K& k) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; typename DM::mapped_type; }) {
    DM r = m; r.erase(static_cast<typename DM::key_type>(k)); return r;
  } else if constexpr (std::is_same_v<DM, AlVal>) {
    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_del(*mp, k);
    return AlMap{};
  } else { (void)m; (void)k; return AlMap{}; }
}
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
inline AlVal al_print(const AlVal&) { return nullptr; }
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
inline std::vector<AlVal> al_sys_exec(const AlVal&, const std::string&) { return {}; }
inline int64_t al_sys_time_ns() { return 0; }
inline int64_t al_sys_unlink(const std::string&) { return 0; }

[[nodiscard]] AlVal xac_a64_lse_flag(XacOpts opts);
[[nodiscard]] AlVal xac_a64_dotprod_flag(XacOpts opts);
[[nodiscard]] AlVal xac_debug_bad_map(AlVal vals);
[[nodiscard]] XacStrlist xac_debug_pair_paths(std::string cwd, AlVal pairs, std::string entry, XacStrlist acc);
[[nodiscard]] bool xac_str_lt_p(std::string a, std::string b, int64_t i);
[[nodiscard]] XacStrlist xac_debug_map_strs(AlVal ps, XacStrlist acc);
[[nodiscard]] XacStrlist xac_debug_push_each(std::string flag, XacStrlist paths, XacStrlist acc);
[[nodiscard]] XacResult<std::string> xac_patch_elf_gc_size(std::string bin_path, std::string gcsz_s);
[[nodiscard]] XacResult<std::string> xac_patch_elf_max_heap(std::string bin_path, std::string gcmh_s);
[[nodiscard]] AlVal xac_current_dir();
[[nodiscard]] std::string xac_caller_path(AlVal cwd, std::string path);
[[nodiscard]] XacStrlist xac_stock_obj_compile_argv(XacOpts opts, std::string compiler, std::string obj_path);
[[nodiscard]] AlVal xac_find_apple_cc();
[[nodiscard]] XacStrlist xac_build_host_link_argv(XacOpts opts, std::string tool, std::string obj_path, std::string out_path);
[[nodiscard]] XacStrlist xac_soname_args(XacOpts opts);
[[nodiscard]] XacStrlist xac_android_shared_args(XacOpts opts);
[[nodiscard]] XacStrlist xac_darwin_link_arch_args(XacOpts opts);
[[nodiscard]] int64_t xac_do_compile_obj_at(XacOpts opts, std::string compiler, int64_t t0);
[[nodiscard]] int64_t xac_emit_check_ok(XacOpts opts, int64_t t0);

/// Build the compiler CLI input flags for either --aln-manifest or --aln-file-arg.
[[nodiscard]] XacStrlist xac_input_flags(XacOpts opts) {
  const auto man = al_get(opts, "manifest");
  if (!al_is_null(man)) {
    return al_list("--aln-manifest", man);
  } else {
    return al_list("--aln-file-arg", al_get(opts, "file"));
  }
}

/// Print the human-readable build summary line using a precomputed byte size when >= 0 to avoid re-statting output.
// local
// effects: (!io !fs-ro !try)
[[nodiscard]] AlVal xac_build_summary_sized(XacOpts opts, std::string bin_path, std::string backend, int64_t t0, int64_t known_sz) {
  const auto t1 = al_sys_time_ns();
  const auto sz = al_if((known_sz >= int64_t{0}), [&]() { return known_sz; }, [&]() { return xac_file_size(bin_path); });
  const auto ms = xac_format_ms((t1 - t0));
  const auto desc = al_if(al_truthy(xac_non_x64_target_p(opts)), [&]() { return al_cat("target=", al_get(opts, "target")); }, [&]() { return al_cat("backend=", backend); });
  return al_print(al_cat("Built ", bin_path, " (", al_str(sz), " B, ", desc, ") in ", ms, " ms"));
}

/// Print the human-readable build summary line with output size, backend/target, and elapsed ms.
// effects: (!io !fs-ro !try)
[[nodiscard]] AlVal xac_build_summary(XacOpts opts, std::string bin_path, std::string backend, int64_t t0) {
  return xac_build_summary_sized(opts, bin_path, backend, t0, int64_t{-1});
}

/// Emit compile-stage success output as single-line JSON or stderr diagnostics plus build summary, reusing known-sz when >= 0.
// local
// effects: (!io !fs !try)
[[nodiscard]] AlVal xac_emit_build_ok_sized(XacOpts opts, std::string bin_path, std::string backend, std::string err, int64_t t0, int64_t known_sz) {
  if (al_truthy(al_get(opts, "json"))) {
    const auto t1 = al_sys_time_ns();
    const auto sz = al_if((known_sz >= int64_t{0}), [&]() { return known_sz; }, [&]() { return xac_file_size(bin_path); });
    const auto ms = xac_format_ms((t1 - t0));
    const auto tgt_json = al_if(al_truthy(xac_non_x64_target_p(opts)), [&]() { return al_cat(",\"target\":", xac_json_str(al_get(opts, "target"))); }, [&]() { return ""; });
    const auto wjson = al_get(opts, "warn-json");
    const auto warn_fld = al_if(al_is_str(wjson), [&]() { return al_cat(",\"warnings\":", wjson); }, [&]() { return ""; });
    return al_print(al_bytes_concat(al_list(
      "{\"ok\":true,\"stage\":\"compile\",\"bin\":",
      xac_json_str(bin_path),
      ",\"bytes\":",
      al_str(sz),
      ",\"backend\":",
      xac_json_str(backend),
      tgt_json,
      warn_fld,
      ",\"ms\":",
      ms,
      "}"
    )));
  } else {
    (void)(xac_write_stderr(err));
    return xac_build_summary_sized(opts, bin_path, backend, t0, known_sz);
  }
}

/// Emit compile-stage success output as single-line JSON or stderr diagnostics plus a build summary.
// effects: (!io !fs !try)
[[nodiscard]] AlVal xac_emit_build_ok(XacOpts opts, std::string bin_path, std::string backend, std::string err, int64_t t0) {
  return xac_emit_build_ok_sized(opts, bin_path, backend, err, t0, int64_t{-1});
}

/// Build next to the destination so publication is a same-filesystem rename.
// effects: (!fs-ro !exec !try)
[[nodiscard]] XacResult<std::string> xac_build_staging_dir(AlVal destination) {
  if (al_is_null(destination)) {
    return xac_mktemp_dir("xa_cli_bin");
  } else {
    const auto template_ = xac_path_join(xac_dirname(destination), ".alien-build.XXXXXX");
    const auto ex = al_sys_exec(al_list("mktemp", "-d", "--", template_), "");
    const auto out = al_head(al_tail(ex));
    if ((al_head(ex) == int64_t{0}) && (al_len(out) > int64_t{1})) {
      return al_cons(true, al_sub(out, int64_t{0}, al_fx_sub(al_len(out), int64_t{1})));
    } else {
      return al_cons(nullptr, "failed to create private staging directory next to output");
    }
  }
}

/// Atomically rename a staged binary into the requested --bin destination and emit build success output with known byte size.
// local
// effects: (!io !fs !try)
[[nodiscard]] int64_t xac_finish_build_sized(XacOpts opts, std::string staged, std::string backend, std::string err, int64_t t0, bool emit_ok, int64_t known_sz) {
  const auto destination = al_get(opts, "bin");
  if (al_truthy(destination) && (!(al_truthy(sys_rename(staged, destination))))) {
    return xac_err_opts(
      opts,
      "compile",
      al_cat("could not publish output: ", destination),
      int64_t{1},
      t0
    );
  } else {
    if (emit_ok) {
      (void)(xac_emit_build_ok_sized(
        opts,
        al_or(destination, [&]() -> AlVal { return staged; }),
        backend,
        err,
        t0,
        known_sz
      ));
    }
    return int64_t{0};
  }
}

/// Atomically rename a staged binary into the requested --bin destination and emit build success output.
// effects: (!io !fs !try)
[[nodiscard]] int64_t xac_finish_build(XacOpts opts, std::string staged, std::string backend, std::string err, int64_t t0, bool emit_ok) {
  return xac_finish_build_sized(opts, staged, backend, err, t0, emit_ok, int64_t{-1});
}

/// True when rich diagnostic snippets/carets are disabled via `--diag-format=plain` or `ALIEN_DIAG_PLAIN=1`.
// local
// effects: (!fs-ro !exec !try)
[[nodiscard]] bool xac_diag_plain_p(XacOpts opts) {
  return (al_equal(al_get(opts, "diag-format"), "plain") ||
    al_equal(xac_getenv("ALIEN_DIAG_PLAIN"), "1"));
}

/// Tail-recursive helper repeating single-char string `ch` `n` times.
// local
[[nodiscard]] std::string xac_diag_rep_loop(std::string ch, int64_t n, XacStrlist acc) {
  if (n <= int64_t{0}) {
    return al_bytes_concat(acc);
  } else {
    return xac_diag_rep_loop(ch, al_fx_sub(n, int64_t{1}), al_cons(ch, acc));
  }
}

/// Repeat a single-char string `ch` `n` times (clamped to `0..256`).
// local
[[nodiscard]] std::string xac_diag_rep(std::string ch, int64_t n) {
  const auto c = [&]() -> AlVal {
    if (n < int64_t{0}) {
      return int64_t{0};
    } else if (n > int64_t{256}) {
      return int64_t{256};
    } else {
      return n;
    }
  }();
  return xac_diag_rep_loop(ch, c, nullptr);
}

/// True for ASCII bytes that belong to a Lisp symbol token.
// local
[[nodiscard]] bool xac_diag_sym_ch_p(int64_t c) {
  return ((c > int64_t{32}) &&
    (c < int64_t{127}) &&
    (!(c == int64_t{40})) &&
    (!(c == int64_t{41})) &&
    (!(c == int64_t{91})) &&
    (!(c == int64_t{93})) &&
    (!(c == int64_t{34})) &&
    (!(c == int64_t{39})) &&
    (!(c == int64_t{59})) &&
    (!(c == int64_t{44})) &&
    (!(c == int64_t{96})));
}

/// Extract 1-based line `target` from `text` (stripping trailing `\r`), or nil when out of range.
// local
[[nodiscard]] AlVal xac_diag_line_loop(std::string text, int64_t i, int64_t n, int64_t cur, int64_t target) {
  if (i > n) {
    return nullptr;
  } else {
    const auto nl = al_string_find(text, "\n", i);
    const auto end = al_if((nl < int64_t{0}), [&]() { return n; }, [&]() { return nl; });
    if (cur == target) {
      const auto e2 = al_if(((end > i) && (al_at(text, al_fx_sub(end, int64_t{1})) == int64_t{13})), [&]() { return al_fx_sub(end, int64_t{1}); }, [&]() { return end; });
      return al_sub(text, i, e2);
    } else if (nl < int64_t{0}) {
      return nullptr;
    } else {
      return xac_diag_line_loop(
        text,
        al_fx_add(nl, int64_t{1}),
        n,
        al_fx_add(cur, int64_t{1}),
        target
      );
    }
  }
}

/// First non-space/tab byte offset in `s` (or `len(s)` if blank).
// local
[[nodiscard]] int64_t xac_diag_first_nonws(std::string s, int64_t i, int64_t n) {
  if ((i >= n) || ((!(al_at(s, i) == int64_t{32})) && (!(al_at(s, i) == int64_t{9})))) {
    return i;
  } else {
    return xac_diag_first_nonws(s, al_fx_add(i, int64_t{1}), n);
  }
}

/// Format a source-line snippet and caret underline block for `<file>:<lineno>[:<col>]`.
// local
[[nodiscard]] std::string xac_diag_render_span(std::string file, int64_t lineno, int64_t col, int64_t tlen, std::string line_text) {
  const auto lnum = al_str(lineno);
  const auto pad = xac_diag_rep(" ", al_len(lnum));
  const auto ln = al_len(line_text);
  const auto c0 = al_if((col > int64_t{0}), [&]() { return al_fx_sub(col, int64_t{1}); }, [&]() { return xac_diag_first_nonws(line_text, int64_t{0}, ln); });
  const auto c1 = al_if((c0 > ln), [&]() { return ln; }, [&]() { return c0; });
  const auto w0 = al_if((tlen > int64_t{0}), [&]() { return tlen; }, [&]() { return al_fx_sub(ln, c1); });
  const auto w = [&]() -> AlVal {
    if (w0 < int64_t{1}) {
      return int64_t{1};
    } else if (w0 > int64_t{64}) {
      return int64_t{64};
    } else {
      return w0;
    }
  }();
  const auto loc = al_if((col > int64_t{0}), [&]() { return al_cat(file, ":", lnum, ":", al_str(col)); }, [&]() { return al_cat(file, ":", lnum); });
  return al_cat("  --> ", loc, "\n", "  ", lnum, " | ", line_text, "\n", "  ", pad, " | ", xac_diag_rep(" ", c1), xac_diag_rep("^", w), "\n");
}

/// Walk backwards from `i` to find the start of a file path token in an error message.
// local
[[nodiscard]] int64_t xac_diag_path_start(std::string s, int64_t i) {
  if (i <= int64_t{0}) {
    return int64_t{0};
  } else {
    const auto c = al_at(s, al_fx_sub(i, int64_t{1}));
    if ((c <= int64_t{32}) ||
      (c == int64_t{34}) ||
      (c == int64_t{39}) ||
      (c == int64_t{40}) ||
      (c == int64_t{41}) ||
      (c == int64_t{91})) {
      return i;
    } else {
      return xac_diag_path_start(s, al_fx_sub(i, int64_t{1}));
    }
  }
}

/// Scan decimal digits starting at `i` in `s`, returning `(cons value next-idx)` or `nil`.
// local
[[nodiscard]] AlVal xac_diag_scan_digits(std::string s, int64_t i, int64_t n, int64_t acc, int64_t cnt) {
  if ((i < n) &&
    (al_at(s, i) >= int64_t{48}) &&
    (al_at(s, i) <= int64_t{57}) &&
    (cnt < int64_t{9})) {
    return xac_diag_scan_digits(
      s,
      al_fx_add(i, int64_t{1}),
      n,
      al_fx_add(al_fx_mul(acc, int64_t{10}), al_fx_sub(al_at(s, i), int64_t{48})),
      al_fx_add(cnt, int64_t{1})
    );
  } else if (cnt > int64_t{0}) {
    return al_cons(acc, i);
  } else {
    return nullptr;
  }
}

/// Parse the first `<path>.aln:<line>[:<col>]` span from `err`, returning `(vec path line col)` or `nil`.
// local
[[nodiscard]] AlVal xac_diag_parse_span(std::string err, int64_t from) {
  const auto hit = al_string_find(err, ".aln:", from);
  if (hit < int64_t{0}) {
    return nullptr;
  } else {
    const auto n = al_len(err);
    const auto d1 = xac_diag_scan_digits(err, al_fx_add(hit, int64_t{5}), n, int64_t{0}, int64_t{0});
    if (al_is_null(d1)) {
      return xac_diag_parse_span(err, al_fx_add(hit, int64_t{5}));
    } else {
      const auto ps = xac_diag_path_start(err, hit);
      const auto path = al_sub(err, ps, al_fx_add(hit, int64_t{4}));
      const auto line = al_head(d1);
      const auto p2 = al_tail(d1);
      const auto d2 = al_if(((p2 < n) && (al_at(err, p2) == int64_t{58})), [&]() { return xac_diag_scan_digits(err, al_fx_add(p2, int64_t{1}), n, int64_t{0}, int64_t{0}); }, [&]() { return nullptr; });
      const auto col = al_if(al_is_null(d2), [&]() { return int64_t{0}; }, [&]() { return al_head(d2); });
      if (line > int64_t{0}) {
        return std::vector<AlVal>{path, line, col};
      } else {
        return xac_diag_parse_span(err, al_fx_add(hit, int64_t{5}));
      }
    }
  }
}

/// Skip a string literal starting at `i` (just after opening `"`) and return `(cons next-i next-line)`.
// local
[[nodiscard]] AlVal xac_diag_skip_str(std::string s, int64_t i, int64_t n, int64_t ln) {
  if (i >= n) {
    return al_cons(i, ln);
  } else if (al_at(s, i) == int64_t{92}) {
    const auto nl = al_if(((al_fx_add(i, int64_t{1}) < n) && (al_at(s, al_fx_add(i, int64_t{1})) == int64_t{10})), [&]() { return al_fx_add(ln, int64_t{1}); }, [&]() { return ln; });
    return xac_diag_skip_str(s, al_fx_add(i, int64_t{2}), n, nl);
  } else if (al_at(s, i) == int64_t{34}) {
    return al_cons(al_fx_add(i, int64_t{1}), ln);
  } else if (al_at(s, i) == int64_t{10}) {
    return xac_diag_skip_str(s, al_fx_add(i, int64_t{1}), n, al_fx_add(ln, int64_t{1}));
  } else {
    return xac_diag_skip_str(s, al_fx_add(i, int64_t{1}), n, ln);
  }
}

/// Find the end of a symbol token starting at `i` in `s`.
// local
[[nodiscard]] int64_t xac_diag_sym_end(std::string s, int64_t i, int64_t n) {
  if ((i < n) && xac_diag_sym_ch_p(al_at(s, i))) {
    return xac_diag_sym_end(s, al_fx_add(i, int64_t{1}), n);
  } else {
    return i;
  }
}

/// Find the first occurrence of standalone symbol `sym` in `text` (skipping comments/strings; optionally only after `(`).
// local
[[nodiscard]] AlVal xac_diag_find_tok(std::string text, int64_t i, int64_t n, int64_t ln, int64_t lstart, std::string sym, bool call_only, bool prev_lp) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto c = al_at(text, i);
    if (c == int64_t{10}) {
      return xac_diag_find_tok(
        text,
        al_fx_add(i, int64_t{1}),
        n,
        al_fx_add(ln, int64_t{1}),
        al_fx_add(i, int64_t{1}),
        sym,
        call_only,
        false
      );
    } else if (c == int64_t{59}) {
      const auto nl = al_string_find(text, "\n", i);
      if (nl < int64_t{0}) {
        return nullptr;
      } else {
        return xac_diag_find_tok(
          text,
          al_fx_add(nl, int64_t{1}),
          n,
          al_fx_add(ln, int64_t{1}),
          al_fx_add(nl, int64_t{1}),
          sym,
          call_only,
          false
        );
      }
    } else if (c == int64_t{34}) {
      const auto sr = xac_diag_skip_str(text, al_fx_add(i, int64_t{1}), n, ln);
      return xac_diag_find_tok(
        text,
        al_head(sr),
        n,
        al_tail(sr),
        al_if((al_tail(sr) == ln), [&]() { return lstart; }, [&]() { return al_head(sr); }),
        sym,
        call_only,
        false
      );
    } else if (c == int64_t{40}) {
      return xac_diag_find_tok(text, al_fx_add(i, int64_t{1}), n, ln, lstart, sym, call_only, true);
    } else if (xac_diag_sym_ch_p(c)) {
      const auto e = xac_diag_sym_end(text, i, n);
      const auto tok = al_sub(text, i, e);
      if (al_equal(tok, sym) && ((!call_only) || prev_lp)) {
        return std::vector<AlVal>{ln, al_fx_add(al_fx_sub(i, lstart), int64_t{1}), al_len(sym)};
      } else {
        return xac_diag_find_tok(text, e, n, ln, lstart, sym, call_only, false);
      }
    } else if ((c == int64_t{32}) || (c == int64_t{9}) || (c == int64_t{13})) {
      return xac_diag_find_tok(
        text,
        al_fx_add(i, int64_t{1}),
        n,
        ln,
        lstart,
        sym,
        call_only,
        prev_lp
      );
    } else {
      return xac_diag_find_tok(text, al_fx_add(i, int64_t{1}), n, ln, lstart, sym, call_only, false);
    }
  }
}

/// Advance `(i, j)` past matching bytes of `a` and `b` for CLI bounded edit distance.
// local
[[nodiscard]] AlVal xac_diag_skip_eq(std::string a, int64_t i, int64_t na, std::string b, int64_t j, int64_t nb) {
  if ((i < na) && (j < nb) && (al_at(a, i) == al_at(b, j))) {
    return xac_diag_skip_eq(a, al_fx_add(i, int64_t{1}), na, b, al_fx_add(j, int64_t{1}), nb);
  } else {
    return al_cons(i, j);
  }
}

/// Tail-recursive bounded Damerau-Levenshtein distance (`<= lim`, `lim <= 2`) for CLI typo hints.
// local
[[nodiscard]] int64_t xac_diag_ed2_loop(auto stk, std::string a, int64_t na, std::string b, int64_t nb, int64_t lim, int64_t best) {
  if (al_is_null(stk) || (best == int64_t{0})) {
    return best;
  } else {
    const auto it = al_head(stk);
    const auto rest = al_tail(stk);
    const auto used = al_at_c<2>(it);
    if (used >= best) {
      return xac_diag_ed2_loop(rest, a, na, b, nb, lim, best);
    } else {
      const auto ij = xac_diag_skip_eq(a, al_at_c<0>(it), na, b, al_at_c<1>(it), nb);
      const auto i = al_head(ij);
      const auto j = al_tail(ij);
      if ((i == na) && (j == nb)) {
        return xac_diag_ed2_loop(
          rest,
          a,
          na,
          b,
          nb,
          lim,
          al_if((used < best), [&]() { return used; }, [&]() { return best; })
        );
      } else if (al_fx_add(used, int64_t{1}) >= best) {
        return xac_diag_ed2_loop(rest, a, na, b, nb, lim, best);
      } else {
        const auto u1 = al_fx_add(used, int64_t{1});
        const auto s1 = al_if(((i < na) && (j < nb)), [&]() { return al_cons(std::vector<AlVal>{al_fx_add(i, int64_t{1}), al_fx_add(j, int64_t{1}), u1}, rest); }, [&]() { return rest; });
        const auto s2 = al_if((i < na), [&]() { return al_cons(std::vector<AlVal>{al_fx_add(i, int64_t{1}), j, u1}, s1); }, [&]() { return s1; });
        const auto s3 = al_if((j < nb), [&]() { return al_cons(std::vector<AlVal>{i, al_fx_add(j, int64_t{1}), u1}, s2); }, [&]() { return s2; });
        const auto s4 = [&]() -> AlVal {
          if ((al_fx_add(i, int64_t{1}) < na) &&
            (al_fx_add(j, int64_t{1}) < nb) &&
            (al_at(a, i) == al_at(b, al_fx_add(j, int64_t{1}))) &&
            (al_at(a, al_fx_add(i, int64_t{1})) == al_at(b, j))) {
            return al_cons(std::vector<AlVal>{al_fx_add(i, int64_t{2}), al_fx_add(j, int64_t{2}), u1}, s3);
          } else {
            return s3;
          }
        }();
        return xac_diag_ed2_loop(s4, a, na, b, nb, lim, best);
      }
    }
  }
}

/// Lexicographical byte comparison `a < b` for deterministic CLI suggestion tie-breaking.
// local
[[nodiscard]] bool xac_diag_str_lt(std::string a, std::string b, int64_t i, int64_t na, int64_t nb) {
  if ((i >= na) && (i >= nb)) {
    return false;
  } else if (i >= na) {
    return true;
  } else if (i >= nb) {
    return false;
  } else if (al_at(a, i) < al_at(b, i)) {
    return true;
  } else if (al_at(a, i) > al_at(b, i)) {
    return false;
  } else {
    return xac_diag_str_lt(a, b, al_fx_add(i, int64_t{1}), na, nb);
  }
}

/// True when `s` is an internal compiler-generated symbol that should never be suggested.
// local
[[nodiscard]] bool xac_diag_internal_sym_p(std::string s) {
  return ((al_len(s) == int64_t{0}) ||
    ((al_len(s) >= int64_t{5}) && al_string_eq_at(s, int64_t{0}, "__xa_")) ||
    ((al_len(s) >= int64_t{6}) && al_string_eq_at(s, int64_t{0}, "__xam_")) ||
    ((al_len(s) >= int64_t{5}) && al_string_eq_at(s, int64_t{0}, "__mg_")));
}

/// Scan `text` for the closest distinct symbol to `sym` within edit distance `<= lim`, returning `(cons best-d best-s)`.
// local
[[nodiscard]] AlVal xac_diag_suggest_in_src(std::string text, int64_t i, int64_t n, std::string sym, int64_t lim, int64_t best_d, AlVal best_s) {
  if (i >= n) {
    return al_cons(best_d, best_s);
  } else {
    const auto c = al_at(text, i);
    if (c == int64_t{59}) {
      const auto nl = al_string_find(text, "\n", i);
      if (nl < int64_t{0}) {
        return al_cons(best_d, best_s);
      } else {
        return xac_diag_suggest_in_src(text, al_fx_add(nl, int64_t{1}), n, sym, lim, best_d, best_s);
      }
    } else if (c == int64_t{34}) {
      const auto sr = xac_diag_skip_str(text, al_fx_add(i, int64_t{1}), n, int64_t{1});
      return xac_diag_suggest_in_src(text, al_head(sr), n, sym, lim, best_d, best_s);
    } else if (xac_diag_sym_ch_p(c)) {
      const auto e = xac_diag_sym_end(text, i, n);
      const auto tok = al_sub(text, i, e);
      const auto na = al_len(sym);
      const auto nb = al_len(tok);
      const auto df = al_if((na >= nb), [&]() { return al_fx_sub(na, nb); }, [&]() { return al_fx_sub(nb, na); });
      if (al_equal(tok, sym) ||
        (df > lim) ||
        xac_diag_internal_sym_p(tok) ||
        ((nb >= int64_t{1}) && (al_at_c<0>(tok) >= int64_t{48}) && (al_at_c<0>(tok) <= int64_t{57}))) {
        return xac_diag_suggest_in_src(text, e, n, sym, lim, best_d, best_s);
      } else {
        const auto d = xac_diag_ed2_loop(
          al_list(std::vector<AlVal>{int64_t{0}, int64_t{0}, int64_t{0}}),
          sym,
          na,
          tok,
          nb,
          lim,
          al_fx_add(lim, int64_t{1})
        );
        if ((d <= lim) &&
          ((d < best_d) ||
            ((d == best_d) &&
              (al_is_null(best_s) || xac_diag_str_lt(tok, best_s, int64_t{0}, nb, al_len(best_s)))))) {
          return xac_diag_suggest_in_src(text, e, n, sym, lim, d, tok);
        } else {
          return xac_diag_suggest_in_src(text, e, n, sym, lim, best_d, best_s);
        }
      }
    } else {
      return xac_diag_suggest_in_src(text, al_fx_add(i, int64_t{1}), n, sym, lim, best_d, best_s);
    }
  }
}

/// Scan a candidate list for the closest distinct symbol to `sym` within edit distance `<= lim`.
// local
[[nodiscard]] AlVal xac_diag_best_in_list(std::string sym, XacStrlist cands, int64_t lim, int64_t best_d, AlVal best_s) {
  if (al_is_null(cands)) {
    return al_cons(best_d, best_s);
  } else {
    const auto c = al_head(cands);
    const auto na = al_len(sym);
    const auto nb = al_len(c);
    const auto df = al_if((na >= nb), [&]() { return al_fx_sub(na, nb); }, [&]() { return al_fx_sub(nb, na); });
    if (al_equal(c, sym) || (df > lim) || xac_diag_internal_sym_p(c)) {
      return xac_diag_best_in_list(sym, al_tail(cands), lim, best_d, best_s);
    } else {
      const auto d = xac_diag_ed2_loop(
        al_list(std::vector<AlVal>{int64_t{0}, int64_t{0}, int64_t{0}}),
        sym,
        na,
        c,
        nb,
        lim,
        al_fx_add(lim, int64_t{1})
      );
      if ((d <= lim) &&
        ((d < best_d) ||
          ((d == best_d) &&
            (al_is_null(best_s) || xac_diag_str_lt(c, best_s, int64_t{0}, nb, al_len(best_s)))))) {
        return xac_diag_best_in_list(sym, al_tail(cands), lim, d, c);
      } else {
        return xac_diag_best_in_list(sym, al_tail(cands), lim, best_d, best_s);
      }
    }
  }
}

/// Collect `<sname>-<field>` accessor names from a `struct`/`defstruct` field list.
// local
[[nodiscard]] XacStrlist xac_diag_struct_fields(std::string sname, AlVal fields, XacStrlist acc) {
  if (!al_is_pair(fields)) {
    return acc;
  } else {
    const auto f = al_head(fields);
    const auto fn = [&]() -> AlVal {
      if (al_is_sym(f) && (!al_is_null(f))) {
        return al_string_downcase(al_str(f));
      } else if (al_is_pair(f) && al_is_sym(al_head(f)) && (!al_is_null(al_head(f)))) {
        return al_string_downcase(al_str(al_head(f)));
      } else {
        return nullptr;
      }
    }();
    return xac_diag_struct_fields(
      sname,
      al_tail(fields),
      al_if(al_truthy(fn), [&]() { return al_cons(al_cat(sname, "-", fn), acc); }, [&]() { return acc; })
    );
  }
}

/// Collect generated `make-<S>`, `<S>?`, and `<S>-<field>` names from top-level `struct`/`defstruct` forms.
// local
[[nodiscard]] XacStrlist xac_diag_struct_cands_loop(AlVal forms, XacStrlist acc) {
  if (!al_is_pair(forms)) {
    return acc;
  } else {
    const auto f = al_head(forms);
    const auto h = al_if((al_is_pair(f) && al_is_sym(al_head(f)) && (!al_is_null(al_head(f)))), [&]() { return al_string_downcase(al_str(al_head(f))); }, [&]() { return ""; });
    if ((al_equal(h, "struct") || al_equal(h, "defstruct")) &&
      al_is_pair(al_tail(f)) &&
      al_is_sym(al_head(al_tail(f))) &&
      (!al_is_null(al_head(al_tail(f))))) {
      const auto sn = al_string_downcase(al_str(al_head(al_tail(f))));
      [[maybe_unused]] const auto _x_th_1 = al_cons(al_cat("make-", sn), al_cons(al_cat(sn, "?"), acc));
      [[maybe_unused]] const auto _x_th_2 = xac_diag_struct_fields(sn, al_tail(al_tail(f)), _x_th_1);
      return xac_diag_struct_cands_loop(al_tail(forms), _x_th_2);
    } else {
      return xac_diag_struct_cands_loop(al_tail(forms), acc);
    }
  }
}

/// Best-effort parse of `src` to collect generated struct accessor candidates (returns nil on parse errors).
// local
// effects: !try
[[nodiscard]] XacStrlist xac_diag_struct_cands(std::string src) {
  const auto tr = al_try([=]() -> AlVal {
    return al_parse_lisp(src);
  });
  if (al_eq(al_at_c<0>(tr), al_sym("ok"))) {
    return xac_diag_struct_cands_loop(al_at_c<1>(tr), nullptr);
  } else {
    return {};
  }
}

/// Choose the closest "did you mean" candidate for `sym`: prefer user-defined / in-file symbols and struct
/// accessors over builtins, require edit distance `<= 1` for length `<= 3`, and skip short builtin false positives.
// local
// effects: !try
[[nodiscard]] AlVal xac_diag_suggest(std::string src, std::string sym) {
  const auto n = al_len(sym);
  const auto lim = ((n <= int64_t{3}) ? int64_t{1} : int64_t{2});
  const auto r1 = xac_diag_suggest_in_src(src, int64_t{0}, al_len(src), sym, lim, int64_t{3}, nullptr);
  const auto r2 = xac_diag_best_in_list(sym, xac_diag_struct_cands(src), lim, al_head(r1), al_tail(r1));
  if (!al_is_null(al_tail(r2))) {
    return al_tail(r2);
  } else if (n < int64_t{3}) {
    return nullptr;
  } else {
    return al_tail(xac_diag_best_in_list(
      sym,
      sexp(
        "let",
        "let*",
        "cond",
        "case",
        "progn",
        "lambda",
        "list",
        "vec",
        "map",
        "cat",
        "str",
        "len",
        "put",
        "get",
        "has",
        "del",
        "sub",
        "car",
        "cdr",
        "cons",
        "null",
        "not",
        "and",
        "equal",
        "print",
        "println",
        "error",
        "append",
        "reverse",
        "nth",
        "vec-len",
        "vec-ref",
        "map-get",
        "map-put",
        "string-append",
        "string-find"
      ),
      lim,
      int64_t{3},
      nullptr
    ));
  }
}

/// Extract the symbol token immediately following `needle` in `err`, or nil when absent.
// local
[[nodiscard]] AlVal xac_diag_ident_after(std::string err, std::string needle) {
  const auto p = al_string_find(err, needle, int64_t{0});
  if (p < int64_t{0}) {
    return nullptr;
  } else {
    const auto s0 = al_fx_add(p, al_len(needle));
    const auto e = xac_diag_sym_end(err, s0, al_len(err));
    if (e > s0) {
      return al_sub(err, s0, e);
    } else {
      return nullptr;
    }
  }
}

/// Stat first and safely read a small regular source file (<= 2 MiB) for diagnostic snippet rendering, or nil.
// local
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xac_diag_read_src(AlVal path) {
  if (al_is_null(path) || (!al_is_str(path))) {
    return nullptr;
  } else {
    const auto st = xac_try_stat(path);
    if (al_is_null(st) ||
      al_truthy(al_nth(int64_t{3}, st)) ||
      (!((al_nth(int64_t{2}, st) & int64_t{61440}) == int64_t{32768})) ||
      (al_head(st) < int64_t{0}) ||
      (al_head(st) > int64_t{2097152})) {
      return nullptr;
    } else {
      const auto tr = al_try([=]() -> AlVal {
        return al_read_file(path);
      });
      if (al_eq(al_at_c<0>(tr), al_sym("ok")) &&
        al_is_str(al_at_c<1>(tr)) &&
        (al_len(al_at_c<1>(tr)) <= int64_t{2097152})) {
        return al_at_c<1>(tr);
      } else {
        return nullptr;
      }
    }
  }
}

/// True when `p` looks like an internal CLI temp/staged/bundled/macro-expanded source file.
// local
[[nodiscard]] bool xac_diag_temp_path_p(std::string p) {
  return ((al_string_find(p, "/.alien-build.", int64_t{0}) >= int64_t{0}) ||
    (al_string_find(p, "/xa_mac_", int64_t{0}) >= int64_t{0}) ||
    (al_string_find(p, "/xa_bundle_", int64_t{0}) >= int64_t{0}) ||
    (al_string_find(p, "/xa_src_", int64_t{0}) >= int64_t{0}));
}

/// True when span path `sp-path` refers to the user's original source file (never a synthetic temp file).
// local
// effects: (!fs-ro !exec !try)
[[nodiscard]] bool xac_diag_span_user_p(std::string sp_path, AlVal user_fp) {
  if (xac_diag_temp_path_p(sp_path)) {
    return false;
  } else if (al_is_null(user_fp) || (!al_is_str(user_fp))) {
    return true;
  } else if (al_equal(sp_path, user_fp)) {
    return true;
  } else {
    const auto r1 = xac_realpath(sp_path);
    const auto r2 = xac_realpath(user_fp);
    return (al_is_str(r1) && al_is_str(r2) && al_equal(r1, r2));
  }
}

/// Render caret snippet and optional "did you mean" hint by searching the user's original source file `fp`.
// local
// effects: (!fs-ro !try)
[[nodiscard]] std::string xac_enrich_diag_from_user(AlVal fp, std::string base, std::string err) {
  const auto src = xac_diag_read_src(fp);
  if (al_is_null(src) || (!al_is_str(fp)) || xac_diag_temp_path_p(fp)) {
    return err;
  } else {
    const auto ub = xac_diag_ident_after(err, "Unbound variable: ");
    const auto ar = al_if(al_truthy(ub), [&]() { return nullptr; }, [&]() { return xac_diag_ident_after(err, "Arity mismatch: "); });
    const auto te = al_if((al_truthy(ub) || al_truthy(ar)), [&]() { return nullptr; }, [&]() { return xac_diag_ident_after(err, "Type error in "); });
    const auto te2 = [&]() -> AlVal {
      if (al_truthy(te) &&
        (al_len(te) > int64_t{0}) &&
        (al_at(te, al_fx_sub(al_len(te), int64_t{1})) == int64_t{58})) {
        return al_sub(te, int64_t{0}, al_fx_sub(al_len(te), int64_t{1}));
      } else {
        return te;
      }
    }();
    const auto tok = al_or(ub, [&]() -> AlVal { return al_or(ar, [&]() -> AlVal { return te2; }); });
    const auto loc = [&]() -> AlVal {
      if (al_truthy(tok)) {
        return xac_diag_find_tok(
          src,
          int64_t{0},
          al_len(src),
          int64_t{1},
          int64_t{0},
          tok,
          (!al_is_null(ar)),
          false
        );
      } else {
        return nullptr;
      }
    }();
    const auto ltxt = al_if(al_truthy(loc), [&]() { return xac_diag_line_loop(src, int64_t{0}, al_len(src), int64_t{1}, al_at_c<0>(loc)); }, [&]() { return nullptr; });
    const auto snip = al_if(al_truthy(ltxt), [&]() { return xac_diag_render_span(fp, al_at_c<0>(loc), al_at_c<1>(loc), al_at_c<2>(loc), ltxt); }, [&]() { return ""; });
    const auto cand = al_if((al_truthy(ub) && (al_string_find(err, "did you mean", int64_t{0}) < int64_t{0})), [&]() { return xac_diag_suggest(src, ub); }, [&]() { return nullptr; });
    const auto hint = al_if(al_truthy(cand), [&]() { return al_cat("  hint: did you mean '", cand, "'?\n"); }, [&]() { return ""; });
    if ((al_len(snip) == int64_t{0}) && (al_len(hint) == int64_t{0})) {
      return err;
    } else {
      return al_cat(base, snip, hint);
    }
  }
}

/// Append a source-line caret snippet and optional "did you mean" hint to `err` while preserving `err` intact.
/// Always uses the original user `--file` path (`orig-file`) and never renders internal temp/expanded files.
// local
// effects: (!fs-ro !exec !try)
[[nodiscard]] std::string xac_enrich_diag(XacOpts opts, std::string err) {
  if (xac_diag_plain_p(opts) || (al_len(err) == int64_t{0})) {
    return err;
  } else {
    const auto base = al_if((al_at(err, al_fx_sub(al_len(err), int64_t{1})) == int64_t{10}), [&]() { return err; }, [&]() { return al_cat(err, "\n"); });
    const auto user_fp = xac_orig_label(opts, "file");
    const auto sp = xac_diag_parse_span(err, int64_t{0});
    if ((!al_is_null(sp)) && xac_diag_span_user_p(al_at_c<0>(sp), user_fp)) {
      const auto disp = al_if((al_is_str(user_fp) && (!xac_diag_temp_path_p(user_fp))), [&]() { return user_fp; }, [&]() { return al_at_c<0>(sp); });
      const auto src = xac_diag_read_src(disp);
      const auto ltxt = al_if(al_truthy(src), [&]() { return xac_diag_line_loop(src, int64_t{0}, al_len(src), int64_t{1}, al_at_c<1>(sp)); }, [&]() { return nullptr; });
      if (al_truthy(ltxt)) {
        return al_cat(base, xac_diag_render_span(disp, al_at_c<1>(sp), al_at_c<2>(sp), int64_t{0}, ltxt));
      } else {
        return err;
      }
    } else {
      return xac_enrich_diag_from_user(user_fp, base, err);
    }
  }
}

/// Report a compile-stage failure via structured JSON or forwarded child stdout/stderr (with rich carets/hints).
// effects: (!io !fs !exec !try)
[[nodiscard]] int64_t xac_emit_build_fail(XacOpts opts, std::string out, std::string err, int64_t rc, std::string fallback, int64_t t0) {
  const auto nrc = xac_norm_rc(rc);
  if (al_truthy(al_get(opts, "json"))) {
    return xac_emit_json_err("compile", xac_pick_err_msg(out, err, fallback), nrc, t0);
  } else {
    (void)(xac_forward_io(out, xac_enrich_diag(opts, err)));
    return nrc;
  }
}

/// Push repeatable `--debug-prefix-map <val>` flags onto a reversed argv list.
// local
[[nodiscard]] XacStrlist xac_push_debug_prefix_maps(XacStrlist maps, XacStrlist rev) {
  if (al_is_null(maps)) {
    return rev;
  } else {
    return xac_push_debug_prefix_maps(
      al_tail(maps),
      al_cons(al_head(maps), al_cons("--debug-prefix-map", rev))
    );
  }
}

/// Compile and link via the incremental XAO linker (alien-link), generating a temp manifest for single/bundled files.
// effects: (!io !fs !exec !try)
[[nodiscard]] int64_t xac_build_xao(XacOpts opts, std::string compiler, std::string self_dir, std::string bin_path, int64_t t0, bool emit_ok) {
  const auto sec_err = xac_unsupported_xao_flags_err(opts, "--xao-cache");
  const auto xao_dir = al_get(opts, "xao-cache");
  const auto bad_xao = al_and(
    (!al_is_null(xao_dir)),
    [&]() -> AlVal {
      return al_or(
        (al_len(xao_dir) == int64_t{0}),
        [&]() -> AlVal {
          return xac_has_bad_path_ctrl_p(xao_dir);
        }
      );
    }
  );
  const auto xao_hit = al_if(((!al_is_null(sec_err)) || al_is_null(xao_dir) || al_truthy(bad_xao)), [&]() { return nullptr; }, [&]() { return xac_path_symlink_hit(xao_dir); });
  if (!al_is_null(sec_err)) {
    return xac_err_opts(opts, "compile", sec_err, int64_t{1}, t0);
  } else if (al_truthy(bad_xao)) {
    return xac_err_opts(opts, "compile", "invalid --xao-cache path", int64_t{1}, t0);
  } else if (!al_is_null(xao_hit)) {
    return xac_err_opts(
      opts,
      "compile",
      al_cat("Security error: refusing symlinked --xao-cache path: ", xao_hit),
      int64_t{1},
      t0
    );
  } else {
    return xac_let_ok_with(
      e(xac_err_opts(opts, "compile", e, int64_t{1}, t0)),
      (linker(xac_resolve_xao_linker(opts, self_dir)))(),
      [&]() -> AlVal {
        if (al_truthy(xac_output_alias_p(bin_path, linker))) {
          return xac_err_opts(opts, "compile", "output aliases the XAO linker", int64_t{1}, t0);
        } else {
          const auto man_opt = al_get(opts, "manifest");
          const auto mtxt = [&]() -> AlVal {
            if (al_is_null(man_opt)) {
              const auto xfiles = al_get(opts, "xao-files");
              if (al_is_null(xfiles)) {
                return al_cat(al_get(opts, "file"), "\n");
              } else {
                return al_cat(al_string_join(xfiles, "\n"), "\n");
              }
            } else {
              return nullptr;
            }
          }();
          return xac_let_ok_with(
            e(xac_err_opts(opts, "compile", e, int64_t{1}, t0)),
            (man_stage(al_if(al_is_null(man_opt), [&]() { return xac_stage_source(mtxt); }, [&]() { return al_cons(true, nullptr); })))(),
            [&]() -> AlVal {
              const auto man_path = al_if(al_is_null(man_opt), [&]() { return al_tail(man_stage); }, [&]() { return man_opt; });
              const auto workers_s = al_get(opts, "workers");
              const auto r0 = al_reverse(al_list(
                linker,
                "--manifest",
                man_path,
                "--out-elf",
                bin_path,
                "--compiler",
                compiler,
                "--cache-dir",
                xao_dir
              ));
              const auto r1 = al_if(al_truthy(xac_pos_uint_str(workers_s)), [&]() { return xac_push_opt_kv(r0, "--workers", workers_s); }, [&]() { return r0; });
              const auto xtgt = xac_xao_link_target(opts);
              const auto r2 = al_if((al_is_str(xtgt) && (!(al_equal(xtgt, "x86_64-linux")))), [&]() { return xac_push_opt_kv(r1, "--target", xtgt); }, [&]() { return r1; });
              const auto r3 = xac_push_opt_flag(r2, "--verify-ir", al_get(opts, "verify-ir"));
              const auto r4 = xac_push_opt_flag(r3, "--strict-types", al_get(opts, "strict-types"));
              const auto r5 = xac_push_opt_flag(r4, "--no-typecheck", al_get(opts, "no-typecheck"));
              const auto r6 = xac_push_opt_flag(r5, "-O2", al_get(opts, "o2"));
              const auto r7 = [&]() -> AlVal {
                if (al_truthy(al_get(opts, "acr-coop"))) {
                  return al_cons("--acr-coop", r6);
                } else if (al_truthy(al_get(opts, "acr"))) {
                  return al_cons("--acr", r6);
                } else {
                  return r6;
                }
              }();
              const auto fpc = al_get(opts, "fp-contract");
              const auto r8 = al_if(al_is_null(fpc), [&]() { return r7; }, [&]() { return al_cons(al_cat("--fp-contract=", fpc), r7); });
              const auto lse_f = al_if(al_truthy(xac_any_a64_target_p(opts)), [&]() { return xac_a64_lse_flag(opts); }, [&]() { return nullptr; });
              const auto dp_f = al_if(al_truthy(xac_any_a64_target_p(opts)), [&]() { return xac_a64_dotprod_flag(opts); }, [&]() { return nullptr; });
              const auto r9 = al_if(al_is_null(lse_f), [&]() { return r8; }, [&]() { return al_cons(lse_f, r8); });
              const auto r9b = al_if(al_is_null(dp_f), [&]() { return r9; }, [&]() { return al_cons(dp_f, r9); });
              const auto r10 = xac_push_opt_flag(r9b, "-g", al_get(opts, "debug-info"));
              const auto r11 = xac_push_debug_prefix_maps(al_reverse(al_get(opts, "debug-prefix-map-rev")), r10);
              const auto cmd = al_reverse(r11);
              const auto ex = al_sys_exec(cmd, "");
              const auto rc = al_nth(int64_t{0}, ex);
              const auto out = al_nth(int64_t{1}, ex);
              const auto err = al_nth(int64_t{2}, ex);
              (void)(xac_cleanup_source_stage(man_stage));
              if ((!(rc == int64_t{0})) &&
                al_truthy(xac_elf_exe_target_p(opts)) &&
                al_truthy(al_get(opts, "xao-nan-fallback")) &&
                al_is_null(man_opt) &&
                al_truthy([&]() -> AlVal {
                  const auto comb = al_cat(out, err);
                  return ((al_string_find(comb, "Cannot serialize f64 NaN as Alien source", int64_t{0}) >= int64_t{0}) ||
                    (al_string_find(comb, "defined in a separately compiled unit", int64_t{0}) >= int64_t{0}));
                }())) {
                return int64_t{-2};
              } else if (!(rc == int64_t{0})) {
                return xac_emit_build_fail(opts, out, err, rc, "xao linker failed", t0);
              } else if (!al_truthy(xac_regular_file_p(bin_path))) {
                if (al_truthy(al_get(opts, "json"))) {
                  return xac_emit_json_err(
                    "compile",
                    xac_pick_err_msg(out, err, al_cat("xao linker produced no output: ", bin_path)),
                    int64_t{1},
                    t0
                  );
                } else {
                  (void)(xac_forward_io(out, err));
                  return xac_err(al_cat("xao linker produced no output: ", bin_path));
                }
              } else {
                const auto gcsz_s = al_get(opts, "gc-size");
                const auto gcmh_s = al_get(opts, "gc-max-heap");
                const auto pr0 = al_if((al_truthy(xac_elf_exe_target_p(opts)) && al_truthy(xac_pos_uint_str(gcsz_s))), [&]() { return xac_patch_elf_gc_size(bin_path, gcsz_s); }, [&]() { return al_cons(true, ""); });
                const auto pr = [&]() -> AlVal {
                  if (al_truthy(al_head(pr0)) &&
                    al_truthy(xac_elf_exe_target_p(opts)) &&
                    al_truthy(xac_pos_uint_str(gcmh_s))) {
                    return xac_patch_elf_max_heap(bin_path, gcmh_s);
                  } else {
                    return pr0;
                  }
                }();
                if (al_is_null(al_head(pr))) {
                  return xac_err_opts(opts, "compile", al_tail(pr), int64_t{1}, t0);
                } else {
                  if (emit_ok) {
                    (void)(xac_emit_build_ok(opts, bin_path, "xao", err, t0));
                  }
                  return int64_t{0};
                }
              }
            }()
          );
        }
      }()
    );
  }
}

/// Return the effective optimization flag (`-O0`, `-O1`, `-O2`, or `-Os`) from CLI options `opts`.
// local
[[nodiscard]] std::string xac_opt_flag(XacOpts opts) {
  if (al_truthy(al_get(opts, "o0"))) {
    return "-O0";
  } else if (al_truthy(al_get(opts, "opt-size"))) {
    return "-Os";
  } else if (al_truthy(al_get(opts, "o2"))) {
    return "-O2";
  } else {
    return "-O1";
  }
}

/// Return the S-expression encoding of the optimization level (`size`, `t`, or `nil`) for compiler `--args`.
// local
[[nodiscard]] std::string xac_o2_sexp(XacOpts opts) {
  if (al_truthy(al_get(opts, "opt-size"))) {
    return "size";
  } else if (al_truthy(al_get(opts, "o2"))) {
    return "t";
  } else {
    return "nil";
  }
}

/// Build the argument S-expression for the x86-64 and AArch64 `*-full-prof` entrypoints: caps, shake unless
/// `--no-shake` (matching their packed defaults), profile, packed, O2, contract checks, trace target.
[[nodiscard]] std::string xac_air_full_prof_args(XacOpts opts) {
  const auto trace_raw = al_get(opts, "trace");
  const auto trace_enc = al_if(al_is_null(trace_raw), [&]() { return "nil"; }, [&]() { return xac_lisp_str(trace_raw); });
  return al_cat("(", xac_lisp_str(al_map_get_or(opts, "caps", "all")), " ", (al_truthy(al_get(opts, "no-shake")) ? "nil " : "t "), (al_truthy(al_get(opts, "profile")) ? "t " : "nil "), "t ", xac_o2_sexp(opts), " ", (al_truthy(al_get(opts, "check-contracts")) ? "t " : "nil "), trace_enc, ")");
}

/// Return `"--a64-lse"`, `"--no-a64-lse"`, or `nil` for the effective AArch64 LSE override in `opts`.
// local
[[nodiscard]] AlVal xac_a64_lse_flag(XacOpts opts) {
  const auto v = al_get(opts, "a64-lse");
  if (al_equal(v, "on")) {
    return "--a64-lse";
  } else if (al_equal(v, "off")) {
    return "--no-a64-lse";
  } else {
    return nullptr;
  }
}

/// Return `"--a64-dotprod"`, `"--no-a64-dotprod"`, or `nil` for the effective AArch64 dotprod override in `opts`.
// local
[[nodiscard]] AlVal xac_a64_dotprod_flag(XacOpts opts) {
  const auto v = al_get(opts, "a64-dotprod");
  if (al_equal(v, "on")) {
    return "--a64-dotprod";
  } else if (al_equal(v, "off")) {
    return "--no-a64-dotprod";
  } else {
    return nullptr;
  }
}

/// Argument S-expression of `xa-compile-air-m4b-elf-dbg` (`-g`): the `*-full-prof` arguments followed by the
/// `xac-debug-spec` source description.
[[nodiscard]] std::string xac_air_dbg_args(XacOpts opts, std::string spec) {
  const auto full = xac_air_full_prof_args(opts);
  return al_cat(al_sub(full, int64_t{0}, al_fx_sub(al_len(full), int64_t{1})), " ", spec, ")");
}

/// True when `-g` is linking a Mach-O executable or shared library on an Apple target (needs `dsymutil` before `.o` removal).
// local
[[nodiscard]] bool xac_apple_debug_link_p(XacOpts opts) {
  return ((!(al_is_null(al_get(opts, "debug-info")))) &&
    al_truthy(xac_apple_target_p(opts)) &&
    ((!(al_is_null(al_get(opts, "link-exe")))) ||
      (!(al_is_null(al_get(opts, "link-shared")))) ||
      (!(al_is_null(al_get(opts, "darwin-tmp-link"))))));
}

/// True when Apple Mach-O linking can run on this host (native macOS, or explicit `ALIEN_APPLE_DSYM_TEST=1`
/// test hook with both `$CC` and `$DSYMUTIL` set). Arbitrary `CC=gcc` on Linux is NOT treated as an Apple host.
// local
// effects: (!fs-ro !exec !try)
[[nodiscard]] bool xac_apple_link_host_ok_p() {
  return (al_truthy(xac_host_darwin_p()) ||
    (al_equal(xac_getenv("ALIEN_APPLE_DSYM_TEST"), "1") &&
      al_truthy([&]() -> AlVal {
        const auto cc = xac_getenv("CC");
        const auto ds = xac_getenv("DSYMUTIL");
        return (al_is_str(cc) && (al_len(cc) > int64_t{0}) && al_is_str(ds) && (al_len(ds) > int64_t{0}));
      }())));
}

/// Why `-g` cannot serve these build options (x86-64/AArch64 Linux static ELF/objects, Apple Silicon Mach-O
/// objects/archives/linked binaries on macOS, and Windows x64 COFF `--out-obj` / `--link-staticlib`), or nil when it
/// can or was not given. A `--debug-prefix-map` needs `-g` and the form OLD=NEW with a non-empty OLD.
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xac_debug_info_err(XacOpts opts) {
  const auto bad_map = xac_debug_bad_map(al_get(opts, "debug-prefix-map-rev"));
  if ((!(al_is_null(al_get(opts, "debug-prefix-map-rev")))) &&
    al_is_null(al_get(opts, "debug-info"))) {
    return "--debug-prefix-map requires -g";
  } else if (!al_is_null(bad_map)) {
    return al_cat("--debug-prefix-map expects OLD=NEW with a non-empty OLD, got: ", bad_map);
  } else if (al_is_null(al_get(opts, "debug-info"))) {
    return nullptr;
  } else if (al_truthy(xac_non_x64_target_p(opts)) &&
    (!al_truthy(xac_a64_target_p(opts))) &&
    (!al_truthy(xac_apple_target_p(opts))) &&
    (!al_truthy(xac_android_target_p(opts))) &&
    (!al_truthy(xac_windows_target_p(opts))) &&
    (!al_truthy(xac_wasm_target_p(opts)))) {
    return al_cat("-g is not supported for --target ", al_get(opts, "target"), " yet (x86-64/AArch64 Linux & Android, Apple Silicon Mach-O, Windows x64 COFF, and wasm32 only, see docs/DEBUG-INFO.md)");
  } else if (xac_apple_debug_link_p(opts) && (!xac_apple_link_host_ok_p())) {
    return al_cat("-g with ", [&]() -> AlVal {
      if (!(al_is_null(al_get(opts, "link-shared")))) {
        return "--link-shared";
      } else if (!(al_is_null(al_get(opts, "link-exe")))) {
        return "--link-exe";
      } else {
        return "temporary linking";
      }
    }(), " on Apple targets requires a macOS host with Apple clang and dsymutil (on Linux cross-compilation, use --out-obj <path.o> -g or --link-staticlib <path.a> -g)");
  } else if (al_truthy(xac_windows_target_p(opts)) &&
    ((!(al_is_null(al_get(opts, "link-exe")))) || (!(al_is_null(al_get(opts, "link-shared")))))) {
    return al_cat("-g is not supported with ", ((!(al_is_null(al_get(opts, "link-shared")))) ? "--link-shared" : "--link-exe"), " on Windows targets (use --out-obj <path.obj> -g and link with lld-link /debug:dwarf, or --link-staticlib <path.lib> -g)");
  } else if ((al_truthy(al_get(opts, "xao-cache")) || al_truthy(al_get(opts, "auto-xao"))) &&
    (!al_truthy(xac_xao_target_p(opts)))) {
    return "-g with --xao-cache or --auto-xao is supported on Linux ELF64, Apple Silicon (darwin/ios/ios-sim), and Windows x64 COFF targets";
  } else {
    return nullptr;
  }
}

/// The first `--debug-prefix-map` value without an `=` after a non-empty OLD, or nil.
[[nodiscard]] AlVal xac_debug_bad_map(AlVal vals) {
  if (al_is_null(vals)) {
    return nullptr;
  } else if (al_string_find(al_head(vals), "=", int64_t{0}) <= int64_t{0}) {
    return al_head(vals);
  } else {
    return xac_debug_bad_map(al_tail(vals));
  }
}

/// Reject `-O0` combinations that would otherwise silently fall back to `-O1` or `-O2`.
[[nodiscard]] AlVal xac_o0_conflict_err(XacOpts opts) {
  if (al_is_null(al_get(opts, "o0"))) {
    return nullptr;
  } else {
    const auto bad = [&]() -> AlVal {
      if (al_truthy(al_get(opts, "acr"))) {
        return "--acr";
      } else if (al_truthy(al_get(opts, "verify-ir"))) {
        return "--verify-ir";
      } else if (al_truthy(al_get(opts, "debug-info"))) {
        return "-g";
      } else if (!(al_is_null(al_get(opts, "debug-prefix-map-rev")))) {
        return "--debug-prefix-map";
      } else if (al_truthy(al_get(opts, "xao-cache"))) {
        return "--xao-cache";
      } else if (al_truthy(al_get(opts, "auto-xao"))) {
        return "--auto-xao";
      } else if (al_truthy(al_get(opts, "fast"))) {
        return "--fast";
      } else if (al_truthy(al_get(opts, "profile"))) {
        return "--profile";
      } else if (!(al_is_null(al_get(opts, "trace")))) {
        return "--trace";
      } else if (!(al_is_null(al_get(opts, "check-contracts")))) {
        return "--check-contracts";
      } else if (!(al_is_null(al_get(opts, "caps")))) {
        return "--caps";
      } else if (al_truthy(al_get(opts, "no-shake"))) {
        return "--no-shake";
      } else if (al_truthy(al_get(opts, "freestanding"))) {
        return "--freestanding";
      } else if (al_truthy(xac_freestanding_target_p(opts))) {
        return "--target freestanding";
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(bad)) {
      return nullptr;
    } else {
      return al_cat("-O0 cannot be combined with ", bad, " (use -O1 or -O2)");
    }
  }
}

/// Reject `-O0` when paired with a non-compile CLI mode (eval, JIT, verify, fmt, render, lean, daemons)
/// or any unsupported `-O0` build flag.
[[nodiscard]] AlVal xac_o0_mode_err(XacOpts opts) {
  if (al_is_null(al_get(opts, "o0"))) {
    return nullptr;
  } else {
    const auto nc = xac_active_non_compile_flag(opts);
    const auto ce = xac_o0_conflict_err(opts);
    if (!al_is_null(nc)) {
      return al_cons("cli", al_cat("-O0 cannot be combined with ", nc, " (-O0 applies only to AOT builds)"));
    } else if (!al_is_null(ce)) {
      return al_cons("cli", ce);
    } else {
      return nullptr;
    }
  }
}

/// `(mode . message)` when `-g` or `--debug-prefix-map` reaches a mode that builds no binary or object (render, lean,
/// verify, the JIT, the daemons, fmt, emit-air ...), which would otherwise drop it silently; nil when none applies.
[[nodiscard]] AlVal xac_debug_info_mode_err(XacOpts opts) {
  const auto nc = xac_active_non_compile_flag(opts);
  if ((!al_is_null(nc)) &&
    (al_truthy(al_get(opts, "debug-info")) ||
      (!(al_is_null(al_get(opts, "debug-prefix-map-rev")))))) {
    return al_cons("cli", al_cat((al_truthy(al_get(opts, "debug-info")) ? "-g" : "--debug-prefix-map"), " cannot be combined with ", nc, " (debug info is only produced by builds)"));
  } else {
    return nullptr;
  }
}

/// `(old . new)` pairs of the `--debug-prefix-map OLD=NEW` values in command-line order, OLD kept as given: the
/// compiler resolves it against the compilation directory, while an OLD made absolute here could gain an `=` from
/// that directory and match nothing once the object path re-splits `--debug-map OLD=NEW` at its first `=`.
[[nodiscard]] AlVal xac_debug_maps(AlVal rev, AlVal acc) {
  if (al_is_null(rev)) {
    return acc;
  } else {
    const auto v = al_head(rev);
    const auto e = al_string_find(v, "=", int64_t{0});
    return xac_debug_maps(
      al_tail(rev),
      al_cons(al_cons(al_sub(v, int64_t{0}, e), al_sub(v, al_fx_add(e, int64_t{1}), al_len(v))), acc)
    );
  }
}

/// Absolute forms of `paths` against `cwd`.
[[nodiscard]] XacStrlist xac_abs_paths(std::string cwd, XacStrlist paths, XacStrlist acc) {
  if (al_is_null(paths)) {
    return al_reverse(acc);
  } else {
    return xac_abs_paths(cwd, al_tail(paths), al_cons(xac_caller_path(cwd, al_head(paths)), acc));
  }
}

/// Paths of the modules an entry file imports (after the entry itself, without duplicates), or nil when it has none.
// effects: (!fs !exec !try)
[[nodiscard]] XacStrlist xac_debug_import_paths(XacOpts opts, std::string cwd, std::string entry) {
  const auto r = al_try([=]() -> AlVal {
    return xac_resolve_entry_deps_ex(opts, entry, true);
  });
  if (al_eq(al_at_c<0>(r), al_sym("ok")) &&
    al_is_pair(al_at_c<1>(r)) &&
    al_eq(al_head(al_at_c<1>(r)), al_sym("mods"))) {
    return xac_debug_pair_paths(cwd, al_tail(al_at_c<1>(r)), entry, nullptr);
  } else {
    return {};
  }
}

/// Absolute paths of `(path . source)` pairs, skipping `entry`.
[[nodiscard]] XacStrlist xac_debug_pair_paths(std::string cwd, AlVal pairs, std::string entry, XacStrlist acc) {
  if (al_is_null(pairs)) {
    return al_reverse(acc);
  } else {
    const auto p = xac_caller_path(cwd, al_head(al_head(pairs)));
    return xac_debug_pair_paths(
      cwd,
      al_tail(pairs),
      entry,
      al_if(al_equal(p, entry), [&]() { return acc; }, [&]() { return al_cons(p, acc); })
    );
  }
}

/// Insert string `s` into the ascending list `xs`.
[[nodiscard]] XacStrlist xac_str_insert(std::string s, XacStrlist xs) {
  if (al_is_null(xs)) {
    return al_list(s);
  } else if (xac_str_lt_p(s, al_head(xs), int64_t{0})) {
    return al_cons(s, xs);
  } else {
    return al_cons(al_head(xs), xac_str_insert(s, al_tail(xs)));
  }
}

/// Byte-wise lexicographic `a < b` from index `i`.
[[nodiscard]] bool xac_str_lt_p(std::string a, std::string b, int64_t i) {
  if (i >= al_len(b)) {
    return false;
  } else if (i >= al_len(a)) {
    return true;
  } else if (al_at(a, i) < al_at(b, i)) {
    return true;
  } else if (al_at(a, i) > al_at(b, i)) {
    return false;
  } else {
    return xac_str_lt_p(a, b, al_fx_add(i, int64_t{1}));
  }
}

/// Runtime source files among directory entries `names` (sorted): `xa_air_rt*.aln` except the generated template
/// shards, plus `xa_comp_mod.aln`, its `xa_comp_mod_*.aln` shards (trampolines, init program, runtime data labels),
/// and `xa_stdlib_embed.aln` (the embedded standard library functions); with `acr-p` (`--acr`) also the ACR runtime
/// sources `xa_acr_*.aln` except the routine-free `xa_acr_pass.aln`.
[[nodiscard]] XacStrlist xac_debug_rt_names(AlVal names, bool acr_p, XacStrlist acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    const auto n = al_head(names);
    return xac_debug_rt_names(
      al_tail(names),
      acr_p,
      [&]() -> AlVal {
        if (al_is_str(n) &&
          al_truthy(xac_str_ends_with_p(n, ".aln")) &&
          (al_equal(n, "xa_comp_mod.aln") ||
            al_truthy(xac_starts_with_p(n, "xa_comp_mod_")) ||
            al_equal(n, "xa_stdlib_embed.aln") ||
            (acr_p && al_truthy(xac_starts_with_p(n, "xa_acr_")) && (!(al_equal(n, "xa_acr_pass.aln")))) ||
            (al_truthy(xac_starts_with_p(n, "xa_air_rt")) &&
              (al_string_find(n, "_tmpl", int64_t{0}) < int64_t{0})))) {
          return xac_str_insert(n, acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Runtime sources for `-g` line info as `(checkout-root . paths)`: those of `<checkout>/src` when the compiler is
/// `<checkout>/build/...`, else `(nil)` (runtime routines are then lined to a pseudo file).
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xac_debug_rt_sources(std::string cwd, std::string compiler, bool acr_p) {
  const auto root = xac_dirname(xac_dirname(xac_caller_path(cwd, compiler)));
  const auto src = xac_path_join(root, "src");
  const auto r = al_try([=]() -> AlVal {
    return sys_readdir(src);
  });
  if (al_eq(al_at_c<0>(r), al_sym("ok")) && al_is_pair(al_at_c<1>(r))) {
    return al_cons(root, xac_abs_paths(src, xac_debug_rt_names(al_at_c<1>(r), acr_p, nullptr), nullptr));
  } else {
    return al_list(nullptr);
  }
}

/// Alien list literal of strings.
[[nodiscard]] std::string xac_lisp_str_list(XacStrlist xs, XacStrlist acc) {
  if (al_is_null(xs)) {
    return al_cat("(", al_bytes_concat(al_reverse(acc)), ")");
  } else {
    return xac_lisp_str_list(
      al_tail(xs),
      al_cons(al_cat((al_is_null(acc) ? "" : " "), xac_lisp_str(al_head(xs))), acc)
    );
  }
}

/// `-g` source description `(comp-dir program-sources runtime-sources prefix-maps runtime-root)`: the original entry
/// file (not its bundle or macro-expanded copy) and its imports, or the manifest's files, then the runtime sources,
/// the `--debug-prefix-map` pairs and the checkout root the runtime sources are named relative to.
// effects: (!fs !exec !try)
[[nodiscard]] std::vector<AlVal> xac_debug_parts(XacOpts opts, std::string compiler) {
  const auto cwd = al_or(xac_current_dir(), [&]() -> AlVal { return "/"; });
  const auto man = al_get(opts, "manifest");
  const auto entry = xac_caller_path(
    cwd,
    al_or(
      xac_orig_label(opts, "file"),
      [&]() -> AlVal {
        return al_or(man, [&]() -> AlVal { return ""; });
      }
    )
  );
  const auto prog = [&]() -> AlVal {
    if (al_truthy(man)) {
      const auto mr = xac_try_read_file(man);
      if (al_truthy(al_head(mr))) {
        return xac_abs_paths(
          cwd,
          xac_manifest_dup_paths(al_tail(mr), int64_t{0}, xac_dirname(man), nullptr),
          nullptr
        );
      } else {
        return nullptr;
      }
    } else {
      return al_cons(entry, xac_debug_import_paths(opts, cwd, entry));
    }
  }();
  const auto rt = xac_debug_rt_sources(cwd, compiler, (!(al_is_null(al_get(opts, "acr")))));
  return std::vector<AlVal>{
    cwd,
    prog,
    al_tail(rt),
    xac_debug_maps(al_get(opts, "debug-prefix-map-rev"), nullptr),
    al_head(rt),
  };
}

/// Alien list literal of `(old . new)` string pairs.
[[nodiscard]] std::string xac_lisp_pair_list(AlVal ps, XacStrlist acc) {
  if (al_is_null(ps)) {
    return al_cat("(", al_bytes_concat(al_reverse(acc)), ")");
  } else {
    return xac_lisp_pair_list(
      al_tail(ps),
      al_cons(al_cat((al_is_null(acc) ? "" : " "), "(", xac_lisp_str(al_head(al_head(ps))), " . ", xac_lisp_str(al_tail(al_head(ps))), ")"), acc)
    );
  }
}

/// The `-g` source description as the Alien source text `xa-compile-air-m4b-elf-dbg` takes.
// effects: (!fs !exec !try)
[[nodiscard]] std::string xac_debug_spec(XacOpts opts, std::string compiler) {
  const auto p = xac_debug_parts(opts, compiler);
  return al_cat("(", xac_lisp_str(al_nth(int64_t{0}, p)), " ", xac_lisp_str_list(al_nth(int64_t{1}, p), nullptr), " ", xac_lisp_str_list(al_nth(int64_t{2}, p), nullptr), " ", xac_lisp_pair_list(al_nth(int64_t{3}, p), nullptr), " ", al_if(al_is_null(al_nth(int64_t{4}, p)), [&]() { return "nil"; }, [&]() { return xac_lisp_str(al_nth(int64_t{4}, p)); }), ")");
}

/// Push the `-g` source description as `xa-compile-air-obj-cli` flags onto the reversed argv `acc` (unchanged for
/// nil): `--debug-comp-dir`, `--debug-src`, `--debug-rt` and `--debug-map` per entry, and `--debug-rt-root`.
[[nodiscard]] XacStrlist xac_debug_obj_flags(AlVal parts, XacStrlist acc) {
  if (al_is_null(parts)) {
    return acc;
  } else {
    const auto a1 = xac_debug_push_each(
      "--debug-rt",
      al_nth(int64_t{2}, parts),
      xac_debug_push_each(
        "--debug-src",
        al_nth(int64_t{1}, parts),
        al_cons(al_nth(int64_t{0}, parts), al_cons("--debug-comp-dir", acc))
      )
    );
    return xac_push_opt_kv(
      xac_debug_push_each(
        "--debug-map",
        xac_debug_map_strs(al_nth(int64_t{3}, parts), nullptr),
        a1
      ),
      "--debug-rt-root",
      al_nth(int64_t{4}, parts)
    );
  }
}

/// `OLD=NEW` strings of `(old . new)` pairs, in order.
[[nodiscard]] XacStrlist xac_debug_map_strs(AlVal ps, XacStrlist acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    return xac_debug_map_strs(
      al_tail(ps),
      al_cons(al_cat(al_head(al_head(ps)), "=", al_tail(al_head(ps))), acc)
    );
  }
}

/// Push `flag path` for every path onto the reversed argv `acc`.
[[nodiscard]] XacStrlist xac_debug_push_each(std::string flag, XacStrlist paths, XacStrlist acc) {
  if (al_is_null(paths)) {
    return acc;
  } else {
    return xac_debug_push_each(flag, al_tail(paths), al_cons(al_head(paths), al_cons(flag, acc)));
  }
}

/// True when an `--acr` ELF build needs the ACR options entry (`xa-acr-compile-elf-opts` / `-a64-elf-opts`): a `--caps`
/// other than `all`, `--check-contracts`, or `-g`; any other build keeps its byte-identical packed ACR entry.
[[nodiscard]] bool xac_acr_opts_entry_p(XacOpts opts) {
  const auto caps = al_get(opts, "caps");
  return (((!al_is_null(caps)) && (!(al_equal(caps, "all")))) ||
    (!(al_is_null(al_get(opts, "check-contracts")))) ||
    (!(al_is_null(al_get(opts, "debug-spec")))) ||
    (!(al_is_null(al_get(opts, "opt-size")))));
}

/// Argument S-expression of the ACR options entry: `(o2 preempt rt-qos caps contracts dbg)`, dbg being the
/// `xac-debug-spec` source description or nil.
[[nodiscard]] std::string xac_acr_opts_args(XacOpts opts) {
  const auto spec = al_get(opts, "debug-spec");
  return al_cat("(", xac_o2_sexp(opts), " ", (al_truthy(al_get(opts, "acr-coop")) ? "nil " : "t "), (al_truthy(al_get(opts, "acr-rt-qos")) ? "t " : "nil "), xac_lisp_str(al_map_get_or(opts, "caps", "all")), " ", (al_truthy(al_get(opts, "check-contracts")) ? "t " : "nil "), al_if(al_is_null(spec), [&]() { return "nil"; }, [&]() { return spec; }), ")");
}

/// Add the ISA and optional DWARF spec to the arguments of the verified-only ELF entry.
// local
[[nodiscard]] std::string xac_air_verified_args(XacOpts opts, bool is_a64) {
  const auto full = xac_air_full_prof_args(opts);
  return al_cat(al_sub(full, int64_t{0}, al_fx_sub(al_len(full), int64_t{1})), (is_a64 ? " t " : " nil "), al_or(al_get(opts, "debug-spec"), [&]() -> AlVal { return "nil"; }), ")");
}

/// Dispatch ELF compilation to the native backend, requiring a verified-only entry for --verify-ir.
// effects: !exec
[[nodiscard]] std::vector<AlVal> xac_run_elf_compile(XacOpts opts, std::string compiler, std::string bin_path) {
  if (al_truthy(xac_has_bad_ctrl_p(al_get(opts, "caps"))) ||
    al_truthy(xac_has_bad_ctrl_p(al_get(opts, "trace")))) {
    return std::vector<AlVal>{int64_t{1}, "", "unsafe control character in compiler option"};
  } else {
    const auto is_a64 = xac_a64_target_p(opts);
    const auto use_full = al_or(
      al_get(opts, "profile"),
      [&]() -> AlVal {
        return al_or(
          (!(al_is_null(al_get(opts, "caps")))),
          [&]() -> AlVal {
            return al_or(
              (!(al_is_null(al_get(opts, "check-contracts")))),
              [&]() -> AlVal {
                return al_or(
                  (!(al_is_null(al_get(opts, "trace")))),
                  [&]() -> AlVal {
                    return al_or(
                      (!(al_is_null(al_get(opts, "opt-size")))),
                      [&]() -> AlVal {
                        return al_get(opts, "no-shake");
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
    const auto in_flags = xac_input_flags(opts);
    const auto tail0 = al_list("--out-elf", bin_path);
    const auto tail1 = [&]() -> AlVal {
      if (al_truthy(al_get(opts, "no-typecheck"))) {
        return al_append(tail0, al_list("--no-typecheck"));
      } else if (al_truthy(al_get(opts, "strict-types"))) {
        return al_append(tail0, al_list("--strict-types"));
      } else {
        return tail0;
      }
    }();
    const auto lse_f = al_if(al_truthy(is_a64), [&]() { return xac_a64_lse_flag(opts); }, [&]() { return nullptr; });
    const auto dp_f = al_if(al_truthy(is_a64), [&]() { return xac_a64_dotprod_flag(opts); }, [&]() { return nullptr; });
    const auto verify_ir = al_get(opts, "verify-ir");
    const auto fpc = al_get(opts, "fp-contract");
    const auto extra = al_append(al_append(al_append(al_if(al_truthy(verify_ir), [&]() { return al_list("--verify-ir"); }, [&]() { return nullptr; }), al_if(al_truthy(lse_f), [&]() { return al_list(lse_f); }, [&]() { return nullptr; })), al_if(al_truthy(dp_f), [&]() { return al_list(dp_f); }, [&]() { return nullptr; })), al_if(al_is_null(fpc), [&]() { return nullptr; }, [&]() { return al_list(al_cat("--fp-contract=", fpc)); }));
    const auto tail = al_if((!al_list_empty(extra)), [&]() { return al_append(tail1, al_cons("--", extra)); }, [&]() { return tail1; });
    const auto cmd = [&]() -> AlVal {
      if (al_truthy(al_get(opts, "acr")) && al_is_null(al_get(opts, "acr-fastpath"))) {
        const auto coop = al_get(opts, "acr-coop");
        const auto o2 = al_get(opts, "o2");
        const auto base = [&]() -> AlVal {
          if (al_truthy(is_a64) && al_truthy(coop)) {
            return "xa-acr-compile-a64-elf-coop-packed";
          } else if (al_truthy(is_a64) && al_truthy(o2)) {
            return "xa-acr-compile-a64-elf-o2-packed";
          } else if (al_truthy(is_a64)) {
            return "xa-acr-compile-a64-elf-packed";
          } else if (al_truthy(coop)) {
            return "xa-acr-compile-elf-coop-packed";
          } else if (al_truthy(o2)) {
            return "xa-acr-compile-elf-o2-packed";
          } else {
            return "xa-acr-compile-elf-packed";
          }
        }();
        const auto entry = al_if(al_truthy(al_get(opts, "acr-rt-qos")), [&]() { return xac_acr_rt_qos_entry(base); }, [&]() { return base; });
        if (xac_acr_opts_entry_p(opts)) {
          return al_append(al_append(al_append(al_list(
            compiler,
            "--call",
            (al_truthy(is_a64) ? "xa-acr-compile-a64-elf-opts" : "xa-acr-compile-elf-opts")
          ), in_flags), al_list("--args", xac_acr_opts_args(opts))), tail);
        } else {
          return al_append(al_append(al_list(compiler, "--call", entry), in_flags), tail);
        }
      } else if (al_truthy(verify_ir)) {
        return al_append(al_append(al_append(al_list(compiler, "--call", "xa-compile-air-elf-verified"), in_flags), al_list("--args", xac_air_verified_args(opts, al_truthy(is_a64)))), tail);
      } else if (al_truthy(al_get(opts, "debug-spec"))) {
        return al_append(al_append(al_append(al_list(
          compiler,
          "--call",
          (al_truthy(is_a64) ? "xa-compile-air-a64-elf-dbg" : "xa-compile-air-m4b-elf-dbg")
        ), in_flags), al_list(
          "--args",
          xac_air_dbg_args(opts, al_narrow<std::string>(al_get(opts, "debug-spec")))
        )), tail);
      } else if (al_truthy(use_full)) {
        return al_append(al_append(al_append(al_list(
          compiler,
          "--call",
          (al_truthy(is_a64) ? "xa-compile-air-a64-to-elf-full-prof" : "xa-compile-air-m4b-elf-full-prof")
        ), in_flags), al_list("--args", xac_air_full_prof_args(opts))), tail);
      } else if (al_truthy(al_get(opts, "o0"))) {
        return al_append(al_append(al_list(
          compiler,
          "--call",
          (al_truthy(is_a64) ? "xa-compile-air-a64-to-elf-o0" : "xa-compile-air-m4b-elf-o0")
        ), in_flags), tail);
      } else if (al_truthy(al_get(opts, "o2"))) {
        return al_append(al_append(al_list(
          compiler,
          "--call",
          (al_truthy(is_a64) ? "xa-compile-air-a64-to-elf-o2" : "xa-compile-air-m4b-elf-o2")
        ), in_flags), tail);
      } else {
        return al_append(al_append(al_list(
          compiler,
          "--call",
          (al_truthy(is_a64) ? "xa-compile-air-a64-to-elf-packed" : "xa-compile-air-m4b-elf-packed")
        ), in_flags), tail);
      }
    }();
    return al_sys_exec(cmd, "");
  }
}

/// Read a little-endian unsigned 16-bit integer from byte string `s` at `off`.
// local
[[nodiscard]] int64_t xac_elf_u16(std::string s, int64_t off) {
  return (al_at(s, off) | al_shl(al_at(s, al_fx_add(off, int64_t{1})), int64_t{8}));
}

/// Read a little-endian unsigned 32-bit integer from byte string `s` at `off`.
// local
[[nodiscard]] int64_t xac_elf_u32(std::string s, int64_t off) {
  return ((al_at(s, off) | al_shl(al_at(s, al_fx_add(off, int64_t{1})), int64_t{8})) | (al_shl(al_at(s, al_fx_add(off, int64_t{2})), int64_t{16}) | al_shl(al_at(s, al_fx_add(off, int64_t{3})), int64_t{24})));
}

/// Read a little-endian 64-bit integer from byte string `s` at `off` (valid for file offsets, sizes, and user vaddrs).
// local
[[nodiscard]] int64_t xac_elf_u64_lo(std::string s, int64_t off) {
  return (xac_elf_u32(s, off) + (xac_elf_u32(s, al_fx_add(off, int64_t{4})) * int64_t{4294967296LL}));
}

/// Return true when `rem` consecutive bytes of `s` starting at `off` are all zero.
// local
[[nodiscard]] bool xac_elf_zeros_p(std::string s, int64_t off, int64_t rem) {
  if (rem <= int64_t{0}) {
    return true;
  } else if (!(al_at(s, off) == int64_t{0})) {
    return false;
  } else {
    return xac_elf_zeros_p(s, al_fx_add(off, int64_t{1}), al_fx_sub(rem, int64_t{1}));
  }
}

/// Match the 416-byte runtime global scalar layout around `rt_semi_size` (`33554432`) in RW PT_LOAD: 80 zero bytes, the
/// slot, zero `rt_multicore_active`/`rt_weak_swept`/`rt_node_id`, `rt_next_local_id` = 2, then 296 zero bytes (the
/// split-`.bss` scalars of a direct link, or the inline `rt_actor_buckets` zeros of an XAO link).
// local
[[nodiscard]] bool xac_elf_semi_match_p(std::string seg, int64_t pos) {
  return ((pos >= int64_t{80}) &&
    (al_fx_add(pos, int64_t{336}) <= al_len(seg)) &&
    (xac_elf_u32(seg, pos) == int64_t{33554432}) &&
    (xac_elf_u32(seg, al_fx_add(pos, int64_t{4})) == int64_t{0}) &&
    (xac_elf_u32(seg, al_fx_add(pos, int64_t{32})) == int64_t{2}) &&
    (xac_elf_u32(seg, al_fx_add(pos, int64_t{36})) == int64_t{0}) &&
    xac_elf_zeros_p(seg, al_fx_sub(pos, int64_t{80}), int64_t{80}) &&
    xac_elf_zeros_p(seg, al_fx_add(pos, int64_t{8}), int64_t{24}) &&
    xac_elf_zeros_p(seg, al_fx_add(pos, int64_t{40}), int64_t{296}));
}

/// Scan 8-byte aligned offsets in RW PT_LOAD for a unique `rt_semi_size` structural match; returns offset or -1.
// local
[[nodiscard]] int64_t xac_elf_find_semi_loop(std::string seg, int64_t pos, int64_t lim, int64_t found) {
  if (pos > lim) {
    return found;
  } else if (xac_elf_semi_match_p(seg, pos)) {
    if (found >= int64_t{0}) {
      return int64_t{-1};
    } else {
      return xac_elf_find_semi_loop(seg, al_fx_add(pos, int64_t{8}), lim, pos);
    }
  } else {
    return xac_elf_find_semi_loop(seg, al_fx_add(pos, int64_t{8}), lim, found);
  }
}

/// Locate `rt_semi_size` in RW PT_LOAD bytes `seg` (fast path at the canonical direct-link offset, else unique scan).
// local
[[nodiscard]] int64_t xac_elf_find_semi(std::string seg, bool is_a64) {
  const auto fast = (is_a64 ? int64_t{1040} : int64_t{456});
  if (xac_elf_semi_match_p(seg, fast)) {
    return fast;
  } else {
    return xac_elf_find_semi_loop(
      seg,
      int64_t{80},
      al_fx_sub(al_len(seg), int64_t{336}),
      int64_t{-1}
    );
  }
}

/// Read the RW PT_LOAD bytes to search: the first page when the canonical slot matches there, else the whole
/// file-backed segment (XAO links place about 68 KiB of unit data ahead of the x86-64 runtime globals), up to 256 MiB.
// local
// effects: !fs
[[nodiscard]] std::string xac_elf_semi_seg(int64_t fd, int64_t rw_off, int64_t rw_sz, bool is_a64) {
  const auto head = fd_pread(fd, ((rw_sz > int64_t{4096}) ? int64_t{4096} : rw_sz), rw_off);
  if ((rw_sz <= int64_t{4096}) ||
    xac_elf_semi_match_p(head, (is_a64 ? int64_t{1040} : int64_t{456}))) {
    return head;
  } else {
    return fd_pread(fd, ((rw_sz > int64_t{268435456}) ? int64_t{268435456} : rw_sz), rw_off);
  }
}

/// Locate AArch64 `_start`'s default `movz x21, #64, lsl #16` (0xd2a00815) followed by x23=0, x22=1, cmp x22, x19.
// local
[[nodiscard]] int64_t xac_elf_find_a64_movz(std::string chunk, int64_t pos) {
  if (al_fx_add(pos, int64_t{16}) > al_len(chunk)) {
    return int64_t{-1};
  } else if ((xac_elf_u32(chunk, pos) == int64_t{3533703189LL}) &&
    (xac_elf_u32(chunk, al_fx_add(pos, int64_t{4})) == int64_t{3531603991LL}) &&
    (xac_elf_u32(chunk, al_fx_add(pos, int64_t{8})) == int64_t{3531604022LL}) &&
    (xac_elf_u32(chunk, al_fx_add(pos, int64_t{12})) == int64_t{3943891679LL})) {
    return pos;
  } else {
    return xac_elf_find_a64_movz(chunk, al_fx_add(pos, int64_t{4}));
  }
}

/// Scan ELF64 program headers to find the RX PT_LOAD `(p_offset . p_vaddr)` and RW PT_LOAD `(p_offset . p_filesz)`.
// local
[[nodiscard]] std::pair<AlVal, AlVal> xac_elf_scan_phdrs(std::string ph, int64_t idx, int64_t phnum, int64_t phent, AlVal rx, AlVal rw) {
  if (idx >= phnum) {
    return std::pair<AlVal, AlVal>{rx, rw};
  } else {
    const auto off = al_fx_mul(idx, phent);
    const auto ptype = xac_elf_u32(ph, off);
    const auto pflags = xac_elf_u32(ph, al_fx_add(off, int64_t{4}));
    const auto poff = xac_elf_u64_lo(ph, al_fx_add(off, int64_t{8}));
    const auto pvaddr = xac_elf_u64_lo(ph, al_fx_add(off, int64_t{16}));
    const auto pfsz = xac_elf_u64_lo(ph, al_fx_add(off, int64_t{32}));
    const auto rx1 = al_if((al_is_null(rx) && (ptype == int64_t{1}) && (!((pflags & int64_t{1}) == int64_t{0}))), [&]() { return al_cons(poff, pvaddr); }, [&]() { return rx; });
    const auto rw1 = al_if((al_is_null(rw) && (ptype == int64_t{1}) && (!((pflags & int64_t{2}) == int64_t{0}))), [&]() { return al_cons(poff, pfsz); }, [&]() { return rw; });
    return xac_elf_scan_phdrs(ph, al_fx_add(idx, int64_t{1}), phnum, phent, rx1, rw1);
  }
}

/// Clamp and align compile-time `--gc-size` into `[65536, 1073741824]` (4 KiB on x86-64, 64 KiB on AArch64).
// local
[[nodiscard]] int64_t xac_clamp_elf_gc_size(std::string raw, bool is_a64) {
  const auto v0 = xac_parse_uint(raw);
  const auto v1 = [&]() -> AlVal {
    if (al_is_null(v0)) {
      return int64_t{65536};
    } else if (v0 < int64_t{65536}) {
      return int64_t{65536};
    } else if (v0 > int64_t{1073741824}) {
      return int64_t{1073741824};
    } else {
      return v0;
    }
  }();
  const auto v2 = al_if(is_a64, [&]() { return (al_fx_add(v1, int64_t{65535}) & int64_t{-65536}); }, [&]() { return (al_fx_add(v1, int64_t{4095}) & int64_t{-4096}); });
  if (v2 > int64_t{1073741824}) {
    return int64_t{1073741824};
  } else {
    return v2;
  }
}

/// Patch an open ELF64 executable fd in place with compile-time `--gc-size` (x86-64 `rt_semi_size`, AArch64 `rt_semi_size` + `_start` x21).
// local
// effects: !fs
[[nodiscard]] XacResult<std::string> xac_patch_elf_gc_size_fd(int64_t fd, std::string gcsz_s) {
  const auto hdr = fd_pread(fd, int64_t{64}, int64_t{0});
  if ((al_len(hdr) < int64_t{64}) ||
    (!(al_at_c<0>(hdr) == int64_t{127})) ||
    (!(al_at_c<1>(hdr) == int64_t{69})) ||
    (!(al_at_c<2>(hdr) == int64_t{76})) ||
    (!(al_at_c<3>(hdr) == int64_t{70})) ||
    (!(al_at_c<4>(hdr) == int64_t{2}))) {
    return al_cons(nullptr, "cannot apply --gc-size: output is not an ELF64 executable");
  } else {
    const auto mach = xac_elf_u16(hdr, int64_t{18});
    const auto is_a64 = (mach == int64_t{183});
    const auto e_entry = xac_elf_u64_lo(hdr, int64_t{24});
    const auto phoff = xac_elf_u64_lo(hdr, int64_t{32});
    const auto phent = xac_elf_u16(hdr, int64_t{54});
    const auto phnum = xac_elf_u16(hdr, int64_t{56});
    if (((!(mach == int64_t{62})) && (!al_truthy(is_a64))) ||
      (phent < int64_t{56}) ||
      (phnum <= int64_t{0}) ||
      (phnum > int64_t{64})) {
      return al_cons(nullptr, "cannot apply --gc-size: unsupported ELF64 header layout");
    } else {
      const auto ph = fd_pread(fd, al_fx_mul(phent, phnum), phoff);
      const auto segs = al_if((al_len(ph) < al_fx_mul(phent, phnum)), [&]() { return al_cons(nullptr, nullptr); }, [&]() { return xac_elf_scan_phdrs(ph, int64_t{0}, phnum, phent, nullptr, nullptr); });
      const auto rx = al_head(segs);
      const auto rw = al_tail(segs);
      if (al_is_null(rx) || al_is_null(rw)) {
        return al_cons(nullptr, "cannot apply --gc-size: missing ELF64 PT_LOAD segments");
      } else {
        const auto rw_off = al_head(rw);
        const auto rw_sz = al_tail(rw);
        const auto semi_rel = xac_elf_find_semi(
          xac_elf_semi_seg(fd, rw_off, rw_sz, al_truthy(is_a64)),
          al_truthy(is_a64)
        );
        if (semi_rel < int64_t{0}) {
          return al_cons(nullptr, "cannot apply --gc-size: rt_semi_size slot not found in ELF64 image");
        } else {
          const auto sz = xac_clamp_elf_gc_size(gcsz_s, al_truthy(is_a64));
          const auto sz_bytes = al_bytes_concat(al_list(al_bytes_u32((sz & int64_t{4294967295LL})), al_bytes_u32(int64_t{0})));
          const auto w1 = fd_pwrite(fd, sz_bytes, al_fx_add(rw_off, semi_rel));
          if (!(w1 == int64_t{8})) {
            return al_cons(nullptr, "cannot apply --gc-size: failed writing rt_semi_size");
          } else if (!al_truthy(is_a64)) {
            return al_cons(true, "");
          } else {
            const auto entry_off = al_fx_add(al_head(rx), al_fx_sub(e_entry, al_tail(rx)));
            const auto chunk = fd_pread(fd, int64_t{256}, entry_off);
            const auto mrel = al_if((xac_elf_find_a64_movz(chunk, int64_t{56}) == int64_t{56}), [&]() { return int64_t{56}; }, [&]() { return xac_elf_find_a64_movz(chunk, int64_t{0}); });
            if (mrel < int64_t{0}) {
              return al_cons(nullptr, "cannot apply --gc-size: AArch64 _start nursery immediate not found");
            } else {
              const auto k = al_shr(sz, int64_t{16});
              const auto insn = (int64_t{3533701141LL} | al_shl((k & int64_t{65535}), int64_t{5}));
              const auto w2 = fd_pwrite(fd, al_bytes_u32(insn), al_fx_add(entry_off, mrel));
              if (w2 == int64_t{4}) {
                return al_cons(true, "");
              } else {
                return al_cons(nullptr, "cannot apply --gc-size: failed writing AArch64 _start nursery immediate");
              }
            }
          }
        }
      }
    }
  }
}

/// Propagate compile-time `--gc-size` into a staged ELF64 executable without altering file permissions.
/// Uses portable `fd-open` flags 66 = O_RDWR (2) | O_NOFOLLOW (64) (`O_CREAT` is bit 4 in `rt_w1f_flags`).
// effects: (!fs !try)
[[nodiscard]] XacResult<std::string> xac_patch_elf_gc_size(std::string bin_path, std::string gcsz_s) {
  const auto fd = fd_open(bin_path, int64_t{66}, int64_t{0});
  if (fd < int64_t{0}) {
    return al_cons(nullptr, al_cat("cannot open staged ELF for --gc-size propagation: ", bin_path));
  } else {
    const auto tr = al_try([=]() -> XacResult<std::string> {
      return xac_patch_elf_gc_size_fd(fd, gcsz_s);
    });
    [[maybe_unused]] const auto _cl = fd_close(fd);
    if (al_eq(al_at_c<0>(tr), al_sym("ok"))) {
      return al_at_c<1>(tr);
    } else {
      return al_cons(nullptr, al_cat("failed applying --gc-size to ELF64 output: ", al_str(al_at_c<1>(tr))));
    }
  }
}

/// Clamp and align compile-time `--gc-max-heap` into `[65536, 4294967296]` and return 4 KiB units `16..1048576`.
// local
[[nodiscard]] int64_t xac_clamp_elf_max_heap_4k(std::string raw, bool is_a64) {
  const auto v0 = xac_parse_uint(raw);
  const auto v1 = [&]() -> AlVal {
    if (al_is_null(v0)) {
      return int64_t{65536};
    } else if (v0 < int64_t{65536}) {
      return int64_t{65536};
    } else if (v0 > int64_t{4294967296LL}) {
      return int64_t{4294967296LL};
    } else {
      return v0;
    }
  }();
  const auto v2 = al_if(is_a64, [&]() { return (al_fx_add(v1, int64_t{16383}) & int64_t{-16384}); }, [&]() { return (al_fx_add(v1, int64_t{4095}) & int64_t{-4096}); });
  const auto v3 = al_if((v2 > int64_t{4294967296LL}), [&]() { return int64_t{4294967296LL}; }, [&]() { return v2; });
  return al_shr(v3, int64_t{12});
}

/// Scan ELF64 program headers for the first executable PT_LOAD segment `(p_offset . p_filesz)`, or nil.
// local
[[nodiscard]] AlVal xac_elf_find_rx_span(std::string ph, int64_t idx, int64_t phnum, int64_t phent) {
  if (idx >= phnum) {
    return nullptr;
  } else {
    const auto off = al_fx_mul(idx, phent);
    const auto ptype = xac_elf_u32(ph, off);
    const auto pflags = xac_elf_u32(ph, al_fx_add(off, int64_t{4}));
    if ((ptype == int64_t{1}) && (!((pflags & int64_t{1}) == int64_t{0}))) {
      return al_cons(xac_elf_u64_lo(ph, al_fx_add(off, int64_t{8})), xac_elf_u64_lo(ph, al_fx_add(off, int64_t{32})));
    } else {
      return xac_elf_find_rx_span(ph, al_fx_add(idx, int64_t{1}), phnum, phent);
    }
  }
}

/// Find a unique paired `rt_w1s_baked_max_heap` constant pair (`n1` followed by `n2` within `[min-gap, max-gap]`) in `seg`.
/// Returns offset (>= 0), -1 if dead-stripped (zero matches), or -2 if ambiguous (multiple matches).
// local
[[nodiscard]] int64_t xac_elf_find_mh_loop(std::string seg, std::string n1, std::string n2, int64_t min_gap, int64_t max_gap, bool align4, int64_t pos, int64_t found) {
  const auto p = al_string_find(seg, n1, pos);
  if (p < int64_t{0}) {
    return found;
  } else {
    const auto hi = al_fx_add(p, max_gap);
    const auto hi_c = al_if((hi > al_len(seg)), [&]() { return al_len(seg); }, [&]() { return hi; });
    const auto lo = al_fx_add(p, min_gap);
    const auto ok = (((!align4) || ((p & int64_t{3}) == int64_t{0})) &&
      (lo < hi_c) &&
      (al_string_find(seg, n2, lo) >= lo) &&
      (al_string_find(seg, n2, lo) <= al_fx_sub(hi_c, al_len(n2))));
    if (al_truthy(ok) && (found >= int64_t{0})) {
      return int64_t{-2};
    } else if (al_truthy(ok)) {
      return xac_elf_find_mh_loop(seg, n1, n2, min_gap, max_gap, align4, al_fx_add(p, int64_t{1}), p);
    } else {
      return xac_elf_find_mh_loop(
        seg,
        n1,
        n2,
        min_gap,
        max_gap,
        align4,
        al_fx_add(p, int64_t{1}),
        found
      );
    }
  }
}

/// Patch an open ELF64 executable fd in place with compile-time `--gc-max-heap` in `rt_w1s_baked_max_heap`.
// local
// effects: !fs
[[nodiscard]] XacResult<std::string> xac_patch_elf_max_heap_fd(int64_t fd, std::string gcmh_s) {
  const auto hdr = fd_pread(fd, int64_t{64}, int64_t{0});
  if ((al_len(hdr) < int64_t{64}) ||
    (!(al_at_c<0>(hdr) == int64_t{127})) ||
    (!(al_at_c<1>(hdr) == int64_t{69})) ||
    (!(al_at_c<2>(hdr) == int64_t{76})) ||
    (!(al_at_c<3>(hdr) == int64_t{70})) ||
    (!(al_at_c<4>(hdr) == int64_t{2}))) {
    return al_cons(nullptr, "cannot apply --gc-max-heap: output is not an ELF64 executable");
  } else {
    const auto mach = xac_elf_u16(hdr, int64_t{18});
    const auto is_a64 = (mach == int64_t{183});
    const auto phoff = xac_elf_u64_lo(hdr, int64_t{32});
    const auto phent = xac_elf_u16(hdr, int64_t{54});
    const auto phnum = xac_elf_u16(hdr, int64_t{56});
    if (((!(mach == int64_t{62})) && (!al_truthy(is_a64))) ||
      (phent < int64_t{56}) ||
      (phnum <= int64_t{0}) ||
      (phnum > int64_t{64})) {
      return al_cons(nullptr, "cannot apply --gc-max-heap: unsupported ELF64 header layout");
    } else {
      const auto ph = fd_pread(fd, al_fx_mul(phent, phnum), phoff);
      const auto rx = al_if((al_len(ph) < al_fx_mul(phent, phnum)), [&]() { return nullptr; }, [&]() { return xac_elf_find_rx_span(ph, int64_t{0}, phnum, phent); });
      if (al_is_null(rx)) {
        return al_cons(nullptr, "cannot apply --gc-max-heap: missing executable PT_LOAD segment");
      } else {
        const auto rx_off = al_head(rx);
        const auto rx_sz = al_if((al_tail(rx) > int64_t{134217728}), [&]() { return int64_t{134217728}; }, [&]() { return al_tail(rx); });
        const auto seg = fd_pread(fd, rx_sz, rx_off);
        const auto raw4k = xac_clamp_elf_max_heap_4k(gcmh_s, al_truthy(is_a64));
        const auto n1 = [&]() -> AlVal {
          if (al_truthy(is_a64)) {
            return al_bytes_concat(al_list(
              al_bytes_u32(int64_t{3531604000LL}),
              al_bytes_u32(int64_t{4071271072LL}),
              al_bytes_u32(int64_t{4073302272LL}),
              al_bytes_u32(int64_t{4074850912LL})
            ));
          } else {
            return al_bytes_concat(al_list(
              al_bytes_byte(int64_t{72}),
              al_bytes_byte(int64_t{184}),
              al_bytes_u32(int64_t{1431633921}),
              al_bytes_u32(int64_t{173231432})
            ));
          }
        }();
        const auto n2 = [&]() -> AlVal {
          if (al_truthy(is_a64)) {
            return al_bytes_concat(al_list(
              al_bytes_u32(int64_t{3531604032LL}),
              al_bytes_u32(int64_t{4071271072LL}),
              al_bytes_u32(int64_t{4073302272LL}),
              al_bytes_u32(int64_t{4074850912LL})
            ));
          } else {
            return al_bytes_concat(al_list(
              al_bytes_byte(int64_t{72}),
              al_bytes_byte(int64_t{184}),
              al_bytes_u32(int64_t{1431633922}),
              al_bytes_u32(int64_t{173231432})
            ));
          }
        }();
        const auto pos = xac_elf_find_mh_loop(
          seg,
          n1,
          n2,
          (al_truthy(is_a64) ? int64_t{16} : int64_t{10}),
          (al_truthy(is_a64) ? int64_t{44} : int64_t{36}),
          al_truthy(is_a64),
          int64_t{0},
          int64_t{-1}
        );
        if (pos == int64_t{-1}) {
          return al_cons(true, "");
        } else if (pos < int64_t{0}) {
          return al_cons(nullptr, "cannot apply --gc-max-heap: ambiguous rt_w1s_baked_max_heap site");
        } else if (al_truthy(is_a64)) {
          const auto i0 = (int64_t{3531603968LL} | al_shl((raw4k & int64_t{65535}), int64_t{5}));
          const auto i1 = (int64_t{4070572032LL} | al_shl((al_shr(raw4k, int64_t{16}) & int64_t{65535}), int64_t{5}));
          const auto w = fd_pwrite(
            fd,
            al_bytes_concat(al_list(al_bytes_u32(i0), al_bytes_u32(i1))),
            al_fx_add(rx_off, pos)
          );
          if (w == int64_t{8}) {
            return al_cons(true, "");
          } else {
            return al_cons(nullptr, "cannot apply --gc-max-heap: failed patching AArch64 cap");
          }
        } else {
          const auto w = fd_pwrite(fd, al_bytes_u32(raw4k), al_fx_add(rx_off, al_fx_add(pos, int64_t{2})));
          if (w == int64_t{4}) {
            return al_cons(true, "");
          } else {
            return al_cons(nullptr, "cannot apply --gc-max-heap: failed patching x86-64 cap");
          }
        }
      }
    }
  }
}

/// Propagate compile-time `--gc-max-heap` into a staged ELF64 executable without altering file permissions.
// effects: (!fs !try)
[[nodiscard]] XacResult<std::string> xac_patch_elf_max_heap(std::string bin_path, std::string gcmh_s) {
  const auto fd = fd_open(bin_path, int64_t{66}, int64_t{0});
  if (fd < int64_t{0}) {
    return al_cons(nullptr, al_cat("cannot open staged ELF for --gc-max-heap propagation: ", bin_path));
  } else {
    const auto tr = al_try([=]() -> XacResult<std::string> {
      return xac_patch_elf_max_heap_fd(fd, gcmh_s);
    });
    [[maybe_unused]] const auto _cl = fd_close(fd);
    if (al_eq(al_at_c<0>(tr), al_sym("ok"))) {
      return al_at_c<1>(tr);
    } else {
      return al_cons(nullptr, al_cat("failed applying --gc-max-heap to ELF64 output: ", al_str(al_at_c<1>(tr))));
    }
  }
}

/// Invoke ELF compilation, verify the non-empty staged regular output file via lstat, and publish it with known byte size.
// effects: (!io !fs !exec !try)
[[nodiscard]] int64_t xac_build_elf_as(XacOpts opts, std::string compiler, std::string bin_path, std::string bname, int64_t t0, bool emit_ok) {
  const auto ex = xac_run_elf_compile(
    al_if(al_truthy(al_get(opts, "debug-info")), [&]() { return al_put(opts, "debug-spec", xac_debug_spec(opts, compiler)); }, [&]() { return opts; }),
    compiler,
    bin_path
  );
  const auto rc = al_nth(int64_t{0}, ex);
  const auto out = al_nth(int64_t{1}, ex);
  const auto err = al_nth(int64_t{2}, ex);
  if (!(rc == int64_t{0})) {
    return xac_emit_build_fail(opts, out, err, rc, "compiler failed", t0);
  } else {
    const auto st = xac_try_lstat(bin_path);
    if (al_is_null(st) ||
      al_truthy(al_nth(int64_t{3}, st)) ||
      (!((al_nth(int64_t{2}, st) & int64_t{61440}) == int64_t{32768})) ||
      (al_nth(int64_t{0}, st) <= int64_t{0})) {
      if (al_truthy(al_get(opts, "json"))) {
        return xac_emit_json_err(
          "compile",
          xac_pick_err_msg(out, err, "compiler produced no output"),
          int64_t{1},
          t0
        );
      } else {
        (void)(xac_forward_io(out, err));
        return xac_err("compiler produced no output");
      }
    } else {
      const auto gcsz_s = al_get(opts, "gc-size");
      const auto gcmh_s = al_get(opts, "gc-max-heap");
      const auto pr0 = al_if(al_truthy(xac_pos_uint_str(gcsz_s)), [&]() { return xac_patch_elf_gc_size(bin_path, gcsz_s); }, [&]() { return al_cons(true, ""); });
      const auto pr = al_if((al_truthy(al_head(pr0)) && al_truthy(xac_pos_uint_str(gcmh_s))), [&]() { return xac_patch_elf_max_heap(bin_path, gcmh_s); }, [&]() { return pr0; });
      if (al_is_null(al_head(pr))) {
        return xac_err_opts(opts, "compile", al_tail(pr), int64_t{1}, t0);
      } else {
        return xac_finish_build_sized(opts, bin_path, bname, err, t0, emit_ok, al_nth(int64_t{0}, st));
      }
    }
  }
}

/// Compile an Alien source or manifest to an x86-64 ELF64 binary under the `x86-64` backend label.
// effects: (!io !fs !exec !try)
[[nodiscard]] int64_t xac_build_elf(XacOpts opts, std::string compiler, std::string bin_path, int64_t t0, bool emit_ok) {
  return xac_build_elf_as(opts, compiler, bin_path, "x86-64", t0, emit_ok);
}

/// Check whether the requested build options are eligible for the warm AF_UNIX background compile daemon
/// (x86-64-linux ELF, without --out-obj/--link-*, XAO, `--gc-size`, `--gc-max-heap`, or profiling).
[[nodiscard]] bool xac_fast_eligible_p(XacOpts opts) {
  return ((!(al_is_null(al_get(opts, "fast")))) &&
    (!al_truthy(xac_non_x64_target_p(opts))) &&
    (!al_truthy(xac_obj_mode_p(opts))) &&
    al_is_null(al_get(opts, "emit-air")) &&
    al_is_null(al_get(opts, "emit-air-l")) &&
    al_is_null(al_get(opts, "xao-cache")) &&
    al_is_null(al_get(opts, "gc-size")) &&
    al_is_null(al_get(opts, "gc-max-heap")) &&
    al_is_null(al_get(opts, "verify-ir")) &&
    al_is_null(al_get(opts, "opt-size")) &&
    (!(al_equal(al_get(opts, "fp-contract"), "fast"))) &&
    al_is_null(al_get(opts, "profile")) &&
    al_is_null(al_get(opts, "debug-info")));
}

/// Resolve the caller's physical working directory via getcwd(2) under xa-try, returning nil on failure.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xac_current_dir() {
  const auto r = al_try([=]() -> AlVal {
    return sys_getcwd();
  });
  if (al_eq(al_at_c<0>(r), al_sym("ok")) && al_truthy(xac_abs_path_p(al_at_c<1>(r)))) {
    return al_at_c<1>(r);
  } else {
    return nullptr;
  }
}

/// Absolutize a relative path against the caller's working directory for daemon IPC requests.
[[nodiscard]] std::string xac_caller_path(AlVal cwd, std::string path) {
  if (al_truthy(xac_abs_path_p(path))) {
    return path;
  } else {
    return xac_path_join(cwd, path);
  }
}

/// Attempt a warm AF_UNIX compile-v2 RPC against a fingerprint-verified daemon, returning nil to fall back to cold compile.
/// Requests carry the explicit `--no-typecheck` slot (14 elements) and shake unless `--no-shake`, mirroring the cold
/// `xa-compile-air-m4b-*` entries.
// effects: (!fs !exec !try)
[[nodiscard]] bool xac_try_build_fast(XacOpts opts, std::string compiler, std::string bin_path) {
  const auto man = al_get(opts, "manifest");
  const auto src = al_or(man, [&]() -> AlVal { return al_get(opts, "file"); });
  const auto cwd = xac_current_dir();
  const auto caps = al_map_get_or(opts, "caps", "all");
  const auto trace = al_get(opts, "trace");
  if (al_is_null(cwd) ||
    al_truthy(xac_has_bad_ctrl_p(src)) ||
    al_truthy(xac_has_bad_ctrl_p(cwd)) ||
    al_truthy(xac_has_bad_ctrl_p(bin_path)) ||
    al_truthy(xac_has_bad_ctrl_p(caps)) ||
    al_truthy(xac_has_bad_ctrl_p(trace))) {
    return false;
  } else {
    const auto endpoint = xac_daemon_client_endpoint(opts, compiler);
    if (al_is_null(al_head(endpoint))) {
      return false;
    } else {
      const auto sock = al_head(al_tail(endpoint));
      const auto fingerprint = al_tail(al_tail(endpoint));
      if (!(al_truthy(xac_daemon_matches_p(sock, fingerprint)))) {
        return false;
      } else {
        const auto no_tc_part = [&]() -> AlVal {
          if (al_truthy(al_get(opts, "no-typecheck"))) {
            return " t";
          } else if (al_truthy(al_get(opts, "strict-types"))) {
            return " strict";
          } else {
            return " nil";
          }
        }();
        const auto shk = al_is_null(al_get(opts, "no-shake"));
        const auto req = al_bytes_concat(al_list(
          "(compile-v2 ",
          xac_lisp_str(xac_caller_path(cwd, src)),
          " ",
          xac_lisp_str(xac_caller_path(cwd, bin_path)),
          " ",
          xac_lisp_str(caps),
          " ",
          (al_truthy(shk) ? "t" : "nil"),
          " t ",
          (al_truthy(al_get(opts, "o2")) ? "t" : "nil"),
          " ",
          (al_truthy(al_get(opts, "check-contracts")) ? "t" : "nil"),
          " ",
          al_if(al_truthy(trace), [&]() { return xac_lisp_str(trace); }, [&]() { return "nil"; }),
          " ",
          (al_truthy(man) ? "t" : "nil"),
          " nil ",
          xac_lisp_str(fingerprint),
          " ",
          xac_lisp_str(cwd),
          no_tc_part,
          ")"
        ));
        const auto res = xac_ux_rpc(sock, req, "30s", "30000");
        return (al_truthy(al_head(res)) &&
          al_truthy(xac_starts_with_p(al_tail(res), "OK ")) &&
          al_truthy(xac_regular_file_p(bin_path)));
      }
    }
  }
}

/// Locate an external host tool (qemu) in standard system bin dirs or an owner-, mode- and ancestor-verified
/// ~/.local/bin (`xac-sh-trust-fns`); the bare name when neither has it.
// effects: !exec
[[nodiscard]] std::string xac_resolve_ext_bin(std::string name) {
  const auto sh_cmd = al_cat(xac_sh_trust_fns(), "; case \"$1\" in ''|.|*/*|*..*) exit 1;; esac; for d in /usr/bin /bin /usr/local/bin; do p=\"$d/$1\"; if [ -f \"$p\" ] && [ -x \"$p\" ]; then printf '%s' \"$p\"; exit 0; fi; done; nl='\n'; case \"$HOME\" in /*) case \"$HOME\" in */..|*/../*|*\"$nl\"*) ;; *) p=\"$HOME/.local/bin/$1\"; if [ -f \"$p\" ] && [ -x \"$p\" ] && chk \"$HOME/.local/bin\" && chk \"$p\" && chk_hit \"$p\"; then printf '%s' \"$p\"; exit 0; fi ;; esac ;; esac");
  const auto ex = al_sys_exec(al_list("/bin/sh", "-c", sh_cmd, "_", name), "");
  const auto p = al_if((al_head(ex) == int64_t{0}), [&]() { return al_head(al_tail(ex)); }, [&]() { return ""; });
  if (al_len(p) > int64_t{0}) {
    return p;
  } else {
    return name;
  }
}

/// Execute the built binary's --run/--call entrypoint (or direct standalone execution for --acr without --bin),
/// applying optional ALIEN_ACR_WORKERS and qemu-aarch64 emulation, and cleaning up temporary executables afterward.
// effects: (!io !fs !exec !try)
[[nodiscard]] int64_t xac_run_built(XacOpts opts, std::string bin_path, bool tmp_bin, std::string used_backend, int64_t t0) {
  const auto run_fn = al_get(opts, "run");
  const auto acr_auto_run = al_and(
    al_get(opts, "acr"),
    [&]() -> AlVal {
      return al_and(tmp_bin, [&]() -> AlVal { return al_is_null(run_fn); });
    }
  );
  if (al_is_null(run_fn) && (!al_truthy(acr_auto_run))) {
    if (tmp_bin) {
      (void)(xac_safe_unlink(bin_path));
    }
    return int64_t{0};
  } else {
    const auto need_qemu = al_and(
      al_get(opts, "acr"),
      [&]() -> AlVal {
        return al_and(
          xac_a64_target_p(opts),
          [&]() -> AlVal {
            return (!al_truthy(xac_jit_host_a64_p()));
          }
        );
      }
    );
    const auto qbin = al_if(al_truthy(need_qemu), [&]() { return xac_jit_find_qemu(); }, [&]() { return nullptr; });
    if (al_truthy(need_qemu) && al_is_null(qbin)) {
      if (tmp_bin) {
        (void)(xac_safe_unlink(bin_path));
      }
      return xac_err_opts(
        opts,
        "run",
        "--acr --target aarch64-linux execution requires qemu-aarch64 (not found)",
        int64_t{1},
        t0
      );
    } else {
      const auto exe_path = al_if(al_truthy(need_qemu), [&]() { return xac_jit_abs_comp(bin_path); }, [&]() { return xac_explicit_path(bin_path); });
      const auto base_cmd = al_if(al_is_null(run_fn), [&]() { return al_list(exe_path); }, [&]() { return al_list(exe_path, "--call", run_fn); });
      const auto cmd0 = xac_append_run_flags(base_cmd, opts);
      const auto cmd1 = al_if(al_truthy(need_qemu), [&]() { return al_cons(qbin, cmd0); }, [&]() { return cmd0; });
      const auto acr_w = al_get(opts, "acr-workers");
      const auto cmd = al_if((!al_is_null(acr_w)), [&]() { return al_cons("/bin/sh", al_cons("-c", al_cons("ALIEN_ACR_WORKERS=\"$1\"; shift; export ALIEN_ACR_WORKERS; exec \"$@\"", al_cons("alien-acr", al_cons(acr_w, cmd1))))); }, [&]() { return cmd1; });
      const auto ex = al_sys_exec(cmd, "");
      const auto rc = al_nth(int64_t{0}, ex);
      const auto out = al_nth(int64_t{1}, ex);
      const auto err = al_nth(int64_t{2}, ex);
      const auto nrc = xac_norm_rc(rc);
      if (al_truthy(al_get(opts, "json"))) {
        if (rc == int64_t{0}) {
          (void)(al_print(al_bytes_concat(al_list(
            "{\"ok\":true,\"stage\":\"run\",\"bin\":",
            xac_json_str(al_if(tmp_bin, [&]() { return ""; }, [&]() { return bin_path; })),
            ",\"backend\":",
            xac_json_str(used_backend),
            ",\"stdout\":",
            xac_json_str(out),
            ",\"stderr\":",
            xac_json_str(err),
            ",\"rc\":0,\"ms\":",
            xac_format_ms((al_sys_time_ns() - t0)),
            "}"
          ))));
        } else {
          (void)(xac_emit_json_err(
            "run",
            xac_pick_err_msg(out, err, "program exited with non-zero status"),
            nrc,
            t0
          ));
        }
      } else {
        (void)(xac_forward_io(out, err));
      }
      if (tmp_bin) {
        (void)(xac_safe_unlink(bin_path));
      }
      return nrc;
    }
  }
}

/// Check whether --acr builds an object: Apple Mach-O, Android ELF64, or an x86-64-linux / aarch64-linux ELF64 object.
[[nodiscard]] bool xac_acr_obj_target_p(XacOpts opts) {
  return (al_truthy(xac_apple_target_p(opts)) ||
    al_truthy(xac_android_target_p(opts)) ||
    ((al_truthy(xac_effective_lib_p(opts)) || al_truthy(xac_obj_mode_p(opts))) &&
      (al_equal(xac_target_name(opts), "x86-64-linux") || al_truthy(xac_a64_target_p(opts)))));
}

/// Object format named in --acr object diagnostics ("a Mach-O" on Apple, "an ELF64" on Android).
[[nodiscard]] std::string xac_acr_obj_kind(XacOpts opts) {
  if (al_truthy(xac_apple_target_p(opts))) {
    return "a Mach-O";
  } else {
    return "an ELF64";
  }
}

/// Compiler argv for an Apple or Android --acr object: the AArch64 ACR object compiler (Mach-O with the kqueue reactor on
/// Apple, ELF64 with the Linux epoll reactor and Bionic pthreads on aarch64-linux-android) or the tc-r15 x86-64 ACR
/// object compiler (x86-64-linux-android). iOS targets always build a library, like the stock object path.
[[nodiscard]] XacStrlist xac_apple_acr_obj_argv(XacOpts opts, std::string compiler, std::string obj_path) {
  const auto entry = [&]() -> AlVal {
    if (al_equal(xac_target_name(opts), "x86-64-linux-android") ||
      al_equal(xac_target_name(opts), "x86-64-linux")) {
      return "xa-acr-compile-x64-obj-cli";
    } else {
      return "xa-acr-compile-a64-obj-cli";
    }
  }();
  const auto r_base = al_reverse(al_list(compiler, "--call", entry));
  const auto r_tc = xac_push_opt_flag(r_base, "--strict-types", al_get(opts, "strict-types"));
  const auto r0 = al_append(al_list(obj_path, "--out-obj", xac_target_name(opts), "--target", "--"), r_tc);
  const auto r1 = xac_push_opt_flag(r0, "--lib", xac_effective_lib_p(opts));
  const auto r1f = xac_push_opt_flag(r1, "--freestanding", al_get(opts, "freestanding"));
  const auto r2 = xac_push_opt_kv(r1f, "--lib-prefix", al_get(opts, "lib-prefix"));
  const auto r2a = xac_push_opt_kv(r2, "--gc-size", al_get(opts, "gc-size"));
  const auto r2b = xac_push_opt_kv(r2a, "--emit-header", al_get(opts, "emit-header"));
  const auto r2c = xac_push_opt_kv(r2b, "--emit-modulemap", al_get(opts, "emit-modulemap"));
  const auto r2s = xac_push_opt_flag(r2c, "--strict-c-abi", al_get(opts, "strict-c-abi"));
  const auto lse_f = al_if(al_truthy(xac_any_a64_target_p(opts)), [&]() { return xac_a64_lse_flag(opts); }, [&]() { return nullptr; });
  const auto dp_f = al_if(al_truthy(xac_any_a64_target_p(opts)), [&]() { return xac_a64_dotprod_flag(opts); }, [&]() { return nullptr; });
  const auto r2d0 = al_if((!al_is_null(lse_f)), [&]() { return al_cons(lse_f, r2s); }, [&]() { return r2s; });
  const auto r2d = al_if((!al_is_null(dp_f)), [&]() { return al_cons(dp_f, r2d0); }, [&]() { return r2d0; });
  const auto fpc = al_get(opts, "fp-contract");
  const auto r2e = al_if(al_is_null(fpc), [&]() { return r2d; }, [&]() { return al_cons(al_cat("--fp-contract=", fpc), r2d); });
  const auto r3 = al_cons(xac_opt_flag(opts), r2e);
  const auto r4 = xac_push_opt_kv(r3, "--file", al_get(opts, "file"));
  return al_reverse(r4);
}

/// Build deterministic compiler argv for --out-obj compilation (and --link-* temp object emission).
[[nodiscard]] XacStrlist xac_obj_compile_argv(XacOpts opts, std::string compiler, std::string obj_path) {
  if (al_truthy(al_get(opts, "acr")) && xac_acr_obj_target_p(opts)) {
    return xac_apple_acr_obj_argv(opts, compiler, obj_path);
  } else {
    return xac_stock_obj_compile_argv(opts, compiler, obj_path);
  }
}

/// Build the stock-runtime compiler argv for --out-obj compilation.
[[nodiscard]] XacStrlist xac_stock_obj_compile_argv(XacOpts opts, std::string compiler, std::string obj_path) {
  const auto r0 = al_reverse(al_list(
    compiler,
    "--call",
    "xa-compile-air-obj-cli",
    "--",
    "--target",
    xac_target_name(opts),
    "--out-obj",
    obj_path
  ));
  const auto r1 = xac_push_opt_flag(r0, "--lib", xac_effective_lib_p(opts));
  const auto r1f = xac_push_opt_flag(r1, "--freestanding", al_get(opts, "freestanding"));
  const auto r1t = xac_push_opt_kv(r1f, "--lib-tc", al_get(opts, "lib-tc"));
  const auto r2 = xac_push_opt_kv(r1t, "--lib-prefix", al_get(opts, "lib-prefix"));
  const auto r3a = xac_push_opt_kv(r2, "--emit-header", al_get(opts, "emit-header"));
  const auto r3 = xac_push_opt_kv(r3a, "--emit-modulemap", al_get(opts, "emit-modulemap"));
  const auto r4 = xac_push_opt_kv(r3, "--minos", al_get(opts, "minos"));
  const auto r5 = xac_push_opt_kv(r4, "--sdk-version", al_get(opts, "sdk-version"));
  const auto r5a = xac_push_opt_kv(r5, "--gc-size", al_get(opts, "gc-size"));
  const auto r6 = al_cons(xac_opt_flag(opts), r5a);
  const auto r7 = xac_push_opt_kv(r6, "--caps", al_get(opts, "caps"));
  const auto r8 = [&]() -> AlVal {
    if (al_truthy(al_get(opts, "no-typecheck"))) {
      return al_cons("--no-typecheck", r7);
    } else if (al_truthy(al_get(opts, "strict-types"))) {
      return al_cons("--strict-types", r7);
    } else {
      return r7;
    }
  }();
  const auto r9 = al_cons((al_truthy(al_get(opts, "no-shake")) ? "--no-shake" : "--shake"), r8);
  const auto r10 = xac_push_opt_flag(
    xac_push_opt_flag(
      xac_push_opt_flag(
        xac_push_opt_flag(r9, "--strict-c-abi", al_get(opts, "strict-c-abi")),
        "--win64-leaf-tier2",
        al_get(opts, "win64-leaf-tier2")
      ),
      "--check-contracts",
      al_get(opts, "check-contracts")
    ),
    "--verify-ir",
    al_get(opts, "verify-ir")
  );
  const auto lse_f = xac_a64_lse_flag(opts);
  const auto dp_f = xac_a64_dotprod_flag(opts);
  const auto r10l = al_if((!al_is_null(lse_f)), [&]() { return al_cons(lse_f, r10); }, [&]() { return r10; });
  const auto r10a = xac_push_wasm_flags(
    opts,
    al_if((!al_is_null(dp_f)), [&]() { return al_cons(dp_f, r10l); }, [&]() { return r10l; })
  );
  const auto fpc = al_get(opts, "fp-contract");
  const auto r10b = al_if(al_is_null(fpc), [&]() { return r10a; }, [&]() { return al_cons(al_cat("--fp-contract=", fpc), r10a); });
  const auto man = al_get(opts, "manifest");
  const auto r10c = xac_push_opt_kv(
    xac_push_opt_kv(r10b, "--mod-cache", al_get(opts, "_mc-dir")),
    "--mod-cache-comp-fp",
    al_get(opts, "_mc-comp-fp")
  );
  const auto r11 = al_if((!al_is_null(man)), [&]() { return xac_push_opt_kv(r10c, "--aln-manifest", man); }, [&]() { return xac_push_opt_kv(r10c, "--file", al_get(opts, "file")); });
  return al_reverse(xac_debug_obj_flags(al_get(opts, "debug-parts"), r11));
}

/// Prefix each item in a reversed list with pfx in original CLI order (e.g. "-L" or "-l").
[[nodiscard]] XacStrlist xac_prefix_link_args_loop(XacStrlist items, std::string pfx, XacStrlist acc) {
  if (al_is_null(items)) {
    return acc;
  } else {
    return xac_prefix_link_args_loop(
      al_tail(items),
      pfx,
      al_cons(al_cat(pfx, al_head(items)), acc)
    );
  }
}

/// Locate a host linking tool (cc or ar) in vetted system/user directories, returning its path or nil.
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xac_find_host_bin(std::string name) {
  return xac_jit_find_qemu_one(name);
}

/// Return the Android NDK clang driver name for the selected target and --android-api (e.g. aarch64-linux-android26-clang).
[[nodiscard]] std::string xac_android_clang_name(XacOpts opts) {
  const auto arch = (al_equal(al_get(opts, "target"), "x86-64-linux-android") ? "x86_64" : "aarch64");
  return al_cat(arch, "-linux-android", xac_android_api(opts), "-clang");
}

/// Probe one NDK root env var for toolchains/llvm/prebuilt/linux-x86_64/bin/<name>, returning a vetted path or nil.
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xac_ndk_env_probe(std::string var, std::string name) {
  const auto root = xac_getenv(var);
  if (al_is_null(root) || (al_len(root) == int64_t{0}) || (!al_truthy(xac_abs_path_p(root)))) {
    return nullptr;
  } else {
    const auto p = xac_path_join(root, al_cat("toolchains/llvm/prebuilt/linux-x86_64/bin/", name));
    if (al_truthy(xac_regular_file_p(p)) && al_truthy(xac_executable_p(p))) {
      return p;
    } else {
      return nullptr;
    }
  }
}

/// Locate the Android NDK clang driver via ANDROID_NDK_HOME/ANDROID_NDK_ROOT/ANDROID_NDK or vetted PATH dirs.
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xac_find_android_clang(XacOpts opts) {
  const auto name = xac_android_clang_name(opts);
  const auto p1 = xac_ndk_env_probe("ANDROID_NDK_HOME", name);
  const auto p2 = al_if(al_is_null(p1), [&]() { return xac_ndk_env_probe("ANDROID_NDK_ROOT", name); }, [&]() { return p1; });
  const auto p3 = al_if(al_is_null(p2), [&]() { return xac_ndk_env_probe("ANDROID_NDK", name); }, [&]() { return p2; });
  if (al_is_null(p3)) {
    return xac_find_host_bin(name);
  } else {
    return p3;
  }
}

/// Locate a Windows COFF linker (lld-link preferred, then link.exe), returning its path or nil.
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xac_find_win_linker() {
  const auto l1 = xac_find_host_bin("lld-link");
  if (al_is_null(l1)) {
    return xac_find_host_bin("link.exe");
  } else {
    return l1;
  }
}

/// Return t when an archiver path names llvm-ar (so Apple archives get `--format=darwin` and a symbol table).
[[nodiscard]] bool xac_llvm_ar_path_p(std::string p) {
  return (al_string_find(p, "llvm-ar", int64_t{0}) >= int64_t{0});
}

/// Locate an archiver that writes a Darwin-format symbol table for Apple --link-staticlib: $LLVM_AR (absolute llvm-ar),
/// llvm-ar in vetted dirs, else the host BSD ar only on a macOS host; nil when none qualifies (GNU ar cannot index Mach-O).
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xac_find_apple_ar() {
  const auto ev = xac_getenv("LLVM_AR");
  const auto p1 = [&]() -> AlVal {
    if (al_is_str(ev) &&
      al_truthy(xac_abs_path_p(ev)) &&
      xac_llvm_ar_path_p(ev) &&
      al_truthy(xac_regular_file_p(ev)) &&
      al_truthy(xac_executable_p(ev))) {
      return ev;
    } else {
      return nullptr;
    }
  }();
  const auto p2 = al_if(al_is_null(p1), [&]() { return xac_find_host_bin("llvm-ar"); }, [&]() { return p1; });
  if (al_is_null(p2) && al_truthy(xac_host_darwin_p())) {
    return xac_find_host_bin("ar");
  } else {
    return p2;
  }
}

/// Return the active link mode label (link-staticlib, link-shared, link-exe) or nil.
[[nodiscard]] AlVal xac_link_mode(XacOpts opts) {
  if (!(al_is_null(al_get(opts, "link-staticlib")))) {
    return "link-staticlib";
  } else if (!(al_is_null(al_get(opts, "link-shared")))) {
    return "link-shared";
  } else if (!(al_is_null(al_get(opts, "link-exe")))) {
    return "link-exe";
  } else {
    return nullptr;
  }
}

/// Shell-quote each argv entry in order for a copy-pasteable diagnostic command line.
[[nodiscard]] XacStrlist xac_argv_quote_loop(XacStrlist argv, XacStrlist acc) {
  if (al_is_null(argv)) {
    return al_reverse(acc);
  } else {
    return xac_argv_quote_loop(al_tail(argv), al_cons(xac_sh_quote(al_head(argv)), acc));
  }
}

/// Render an argv list as a single shell-quoted command line for diagnostics.
[[nodiscard]] std::string xac_argv_to_cmdline(XacStrlist argv) {
  return al_string_join(xac_argv_quote_loop(argv, nullptr), " ");
}

/// Check that the host or cross linker/archiver required by --link-exe/--link-shared/--link-staticlib exists.
/// Android needs the NDK clang driver and Windows needs lld-link/link.exe; missing tools fail with the exact command.
// effects: (!fs-ro !exec !try)
[[nodiscard]] XacResult<AlVal> xac_preflight_link_tool(XacOpts opts) {
  const auto mode = xac_link_mode(opts);
  const auto tgt = xac_target_name(opts);
  const auto dest = al_or(
    al_get(opts, "link-exe"),
    [&]() -> AlVal {
      return al_or(
        al_get(opts, "link-shared"),
        [&]() -> AlVal {
          return al_get(opts, "link-staticlib");
        }
      );
    }
  );
  if (al_is_null(mode)) {
    return al_cons(true, nullptr);
  } else if (al_equal(mode, "link-staticlib") && al_truthy(xac_apple_target_p(opts))) {
    const auto ar = xac_find_apple_ar();
    if (al_is_null(ar)) {
      return al_cons(nullptr, al_cat("--link-staticlib for ", tgt, " requires llvm-ar (Darwin-format archive symbol table; GNU ar cannot index Mach-O):", " set LLVM_AR=/abs/path/llvm-ar or install llvm-ar on PATH; exact command: ", xac_argv_to_cmdline(xac_build_host_link_argv(opts, "llvm-ar", "<staged>/out.o", dest))));
    } else {
      return al_cons(true, ar);
    }
  } else if (al_equal(mode, "link-staticlib")) {
    const auto ar = xac_find_host_bin("ar");
    if (al_is_null(ar)) {
      return al_cons(nullptr, "--link-staticlib requires host archiver 'ar' (not found on PATH)");
    } else {
      return al_cons(true, ar);
    }
  } else if (al_truthy(xac_android_target_p(opts))) {
    const auto name = xac_android_clang_name(opts);
    const auto cl = xac_find_android_clang(opts);
    if (al_is_null(cl)) {
      return al_cons(nullptr, al_cat("--", mode, " for ", tgt, " requires Android NDK clang '", name, "' (not found on PATH or under $ANDROID_NDK_HOME/toolchains/llvm/prebuilt/linux-x86_64/bin);", " exact command: ", xac_argv_to_cmdline(xac_build_host_link_argv(opts, name, "<staged>/out.o", dest))));
    } else {
      return al_cons(true, cl);
    }
  } else if (al_truthy(xac_windows_target_p(opts))) {
    const auto ln = xac_find_win_linker();
    if (al_is_null(ln)) {
      return al_cons(nullptr, al_cat("--", mode, " for ", tgt, " requires lld-link or link.exe (not found on PATH);", " exact command: ", xac_argv_to_cmdline(xac_build_host_link_argv(opts, "lld-link", "<staged>/out.obj", dest))));
    } else {
      return al_cons(true, ln);
    }
  } else {
    const auto cc = al_if(al_truthy(xac_apple_target_p(opts)), [&]() { return xac_find_apple_cc(); }, [&]() { return xac_find_host_bin("cc"); });
    if (al_is_null(cc)) {
      return al_cons(nullptr, al_cat("--", mode, " requires host C compiler 'cc' (not found on PATH)"));
    } else {
      return al_cons(true, cc);
    }
  }
}

/// Host C driver for Apple links: $CC when it names a vetted absolute executable or a bare tool name found by
/// `xac-find-host-bin` (as `cc` is), else `cc` (Apple clang on macOS; SDKROOT reaches it through the environment).
// local
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xac_find_apple_cc() {
  const auto ev = xac_getenv("CC");
  const auto hit = [&]() -> AlVal {
    if (al_is_null(ev) || (al_len(ev) == int64_t{0}) || al_truthy(xac_has_bad_path_ctrl_p(ev))) {
      return nullptr;
    } else if (al_truthy(xac_abs_path_p(ev))) {
      if (al_truthy(xac_jit_safe_exec_p(ev))) {
        return ev;
      } else {
        return nullptr;
      }
    } else if (al_string_find(ev, "/", int64_t{0}) >= int64_t{0}) {
      return nullptr;
    } else {
      return xac_find_host_bin(ev);
    }
  }();
  if (al_is_null(hit)) {
    return xac_find_host_bin("cc");
  } else {
    return hit;
  }
}

/// Prefix each item in a reversed list with pfx and append sfx in original CLI order (Windows /libpath: and .lib).
[[nodiscard]] XacStrlist xac_wrap_link_args_loop(XacStrlist items, std::string pfx, std::string sfx, XacStrlist acc) {
  if (al_is_null(items)) {
    return acc;
  } else {
    return xac_wrap_link_args_loop(
      al_tail(items),
      pfx,
      sfx,
      al_cons(al_cat(pfx, al_head(items), sfx), acc)
    );
  }
}

/// Build Windows lld-link/link.exe argv for a DLL (/dll /noentry) or console EXE against the staged COFF object.
[[nodiscard]] XacStrlist xac_build_win_link_argv(XacOpts opts, std::string tool, std::string obj_path, std::string out_path) {
  const auto dir_args = xac_wrap_link_args_loop(
    al_narrow<XacStrlist>(al_map_get_or(opts, "link-dirs-rev", nullptr)),
    "/libpath:",
    "",
    nullptr
  );
  const auto lib_args = xac_wrap_link_args_loop(
    al_narrow<XacStrlist>(al_map_get_or(opts, "link-libs-rev", nullptr)),
    "",
    ".lib",
    nullptr
  );
  const auto sys_libs = al_list("kernel32.lib", "ws2_32.lib", "bcrypt.lib");
  const auto head = al_if((!(al_is_null(al_get(opts, "link-shared")))), [&]() { return al_list(tool, "/nologo", "/dll", "/noentry", al_cat("/out:", out_path), obj_path); }, [&]() { return al_list(tool, "/nologo", "/subsystem:console", al_cat("/out:", out_path), obj_path); });
  return al_append(al_append(al_append(al_append(head, dir_args), lib_args), sys_libs), al_if((!(al_is_null(al_get(opts, "link-shared")))), [&]() { return nullptr; }, [&]() { return al_list("libcmt.lib"); }));
}

/// Build linker argv for --link-exe, --link-shared, or --link-staticlib against a staged object file
/// (host cc on Linux/Apple, NDK clang on Android, lld-link/link.exe on Windows, ar for static archives).
[[nodiscard]] XacStrlist xac_build_host_link_argv(XacOpts opts, std::string tool, std::string obj_path, std::string out_path) {
  const auto dir_args = xac_prefix_link_args_loop(
    al_narrow<XacStrlist>(al_map_get_or(opts, "link-dirs-rev", nullptr)),
    "-L",
    nullptr
  );
  const auto lib_args = xac_prefix_link_args_loop(
    al_narrow<XacStrlist>(al_map_get_or(opts, "link-libs-rev", nullptr)),
    "-l",
    nullptr
  );
  const auto apple = xac_apple_target_p(opts);
  const auto android = xac_android_target_p(opts);
  if ((!(al_is_null(al_get(opts, "link-staticlib")))) &&
    al_truthy(apple) &&
    xac_llvm_ar_path_p(tool)) {
    return al_list(tool, "rcsD", "--format=darwin", out_path, obj_path);
  } else if (!(al_is_null(al_get(opts, "link-staticlib")))) {
    return al_list(tool, "rcs", out_path, obj_path);
  } else if (al_truthy(xac_windows_target_p(opts))) {
    return xac_build_win_link_argv(opts, tool, obj_path, out_path);
  } else if (!(al_is_null(al_get(opts, "link-shared")))) {
    const auto head = [&]() -> AlVal {
      if (al_truthy(apple)) {
        return al_append(al_append(al_list(tool, "-dynamiclib"), xac_darwin_link_arch_args(opts)), al_list(obj_path));
      } else if (al_truthy(android)) {
        return al_append(al_list(tool, "-shared", obj_path), xac_android_shared_args(opts));
      } else {
        return al_append(al_list(tool, "-shared", obj_path, "-pthread"), xac_soname_args(opts));
      }
    }();
    return al_append(al_append(al_append(head, dir_args), lib_args), al_if(al_truthy(android), [&]() { return al_list("-llog", "-o", out_path); }, [&]() { return al_list("-o", out_path); }));
  } else {
    const auto head = [&]() -> AlVal {
      if (al_truthy(apple)) {
        return al_append(al_append(al_list(tool), xac_darwin_link_arch_args(opts)), al_list(obj_path));
      } else if (al_truthy(android)) {
        return al_list(tool, obj_path);
      } else {
        return al_list(tool, obj_path, "-pthread");
      }
    }();
    return al_append(al_append(al_append(al_append(head, dir_args), lib_args), al_list("-o", out_path)), al_if(al_truthy(xac_darwin_target_p(opts)), [&]() { return al_list("-lpthread", "-lm"); }, [&]() { return nullptr; }));
  }
}

/// Return the final path component of a POSIX path (the whole path when it has no slash).
// local
[[nodiscard]] std::string xac_path_basename(std::string path) {
  return al_sub(path, al_fx_add(xac_last_slash(path, al_fx_sub(al_len(path), int64_t{1})), int64_t{1}), al_len(path));
}

/// Return t when every byte from i on is in the portable DT_SONAME set [A-Za-z0-9._+-] (no '/', ',', blanks or controls).
// local
[[nodiscard]] bool xac_soname_chars_ok_p(std::string s, int64_t i) {
  if (i >= al_len(s)) {
    return true;
  } else {
    const auto c = al_at(s, i);
    if (((c >= int64_t{48}) && (c <= int64_t{57})) ||
      ((c >= int64_t{65}) && (c <= int64_t{90})) ||
      ((c >= int64_t{97}) && (c <= int64_t{122})) ||
      (c == int64_t{46}) ||
      (c == int64_t{95}) ||
      (c == int64_t{43}) ||
      (c == int64_t{45})) {
      return xac_soname_chars_ok_p(s, al_fx_add(i, int64_t{1}));
    } else {
      return false;
    }
  }
}

/// DT_SONAME of an ELF --link-shared output: --soname when given, else the --link-shared basename on Android
/// (Bionic's loader and Gradle jniLibs resolve libraries by soname); nil when the link sets no soname.
[[nodiscard]] AlVal xac_link_soname(XacOpts opts) {
  const auto explicit_ = al_get(opts, "soname");
  const auto dest = al_get(opts, "link-shared");
  if (!al_is_null(explicit_)) {
    return explicit_;
  } else if ((!al_is_null(dest)) && al_truthy(xac_android_target_p(opts))) {
    return xac_path_basename(dest);
  } else {
    return nullptr;
  }
}

/// Diagnostic for an unusable --soname (or derived Android soname), or nil: it needs an ELF --link-shared output
/// and 1..255 portable bytes other than "." and "..".
[[nodiscard]] AlVal xac_soname_err(XacOpts opts) {
  const auto so = xac_link_soname(opts);
  const auto explicit_ = (!(al_is_null(al_get(opts, "soname"))));
  if (al_truthy(explicit_) && al_is_null(al_get(opts, "link-shared"))) {
    return "--soname requires --link-shared";
  } else if (al_truthy(explicit_) &&
    (al_truthy(xac_apple_target_p(opts)) ||
      al_truthy(xac_windows_target_p(opts)) ||
      al_truthy(xac_wasm_target_p(opts)))) {
    return "--soname applies only to ELF (Linux / Android) --link-shared outputs";
  } else if (al_is_null(so)) {
    return nullptr;
  } else if ((al_len(so) == int64_t{0}) ||
    (al_len(so) > int64_t{255}) ||
    al_equal(so, ".") ||
    al_equal(so, "..") ||
    (!(xac_soname_chars_ok_p(so, int64_t{0})))) {
    return al_cat("invalid ", (al_truthy(explicit_) ? "--soname" : "Android soname derived from the --link-shared file name"), " value: '", so, "' (expected 1..255 bytes of [A-Za-z0-9._+-]", (al_truthy(explicit_) ? ")" : "; pass --soname <name>)"));
  } else {
    return nullptr;
  }
}

/// `-Xlinker -soname -Xlinker <name>` (the -Wl, form would split a name on commas), or nil without a soname.
// local
[[nodiscard]] XacStrlist xac_soname_args(XacOpts opts) {
  const auto so = xac_link_soname(opts);
  if (al_is_null(so)) {
    return nullptr;
  } else {
    return al_list("-Xlinker", "-soname", "-Xlinker", so);
  }
}

/// Android .so hardening flags: DT_SONAME, a non-executable PT_GNU_STACK and a hard link error on any text
/// relocation (DF_TEXTREL), which Android 6.0+ refuses to load for 64-bit libraries.
// local
[[nodiscard]] XacStrlist xac_android_shared_args(XacOpts opts) {
  return al_append(xac_soname_args(opts), al_list("-Wl,-z,noexecstack", "-Wl,-z,text"));
}

/// clang driver flags pinning a macOS link to arm64 and to the object's LC_BUILD_VERSION minos (--minos, else 14.0), so
/// ld64 never warns that the object targets a newer macOS than the link; iOS links keep the toolchain defaults.
// local
[[nodiscard]] XacStrlist xac_darwin_link_arch_args(XacOpts opts) {
  if (al_truthy(xac_darwin_target_p(opts))) {
    return al_list(
      "-arch",
      "arm64",
      al_cat("-mmacosx-version-min=", al_map_get_or(opts, "minos", "14.0"))
    );
  } else {
    return {};
  }
}

/// Return the staged object filename matching the target's object format (out.o, out.obj, or out.wasm).
[[nodiscard]] std::string xac_staged_obj_name(XacOpts opts) {
  if (al_truthy(xac_windows_target_p(opts))) {
    return "out.obj";
  } else if (al_truthy(xac_wasm_target_p(opts))) {
    return "out.wasm";
  } else {
    return "out.o";
  }
}

/// Print the exact Android NDK / Windows cross-link command line to stderr before running it (skipped under --json).
// effects: (!io !fs)
[[nodiscard]] AlVal xac_echo_cross_link_cmd(XacOpts opts, XacStrlist argv) {
  if (al_is_null(al_get(opts, "json")) &&
    al_is_null(al_get(opts, "link-staticlib")) &&
    (al_truthy(xac_android_target_p(opts)) || al_truthy(xac_windows_target_p(opts)))) {
    return xac_write_stderr(al_cat("xa_cli: link: ", xac_argv_to_cmdline(argv), "\n"));
  } else {
    return nullptr;
  }
}

/// Compile to a staged .o file and either publish --out-obj or invoke host cc/ar for --link-exe/--link-shared/--link-staticlib.
/// A native macOS `darwin-tmp-link` build links into a private temporary directory that is removed afterwards.
// effects: (!io !fs !exec !try)
[[nodiscard]] int64_t xac_do_compile_obj(XacOpts opts, std::string compiler, int64_t t0) {
  if (al_truthy(al_get(opts, "darwin-tmp-link"))) {
    return xac_let_ok_with(
      e(xac_err_opts(opts, "compile", e, int64_t{1}, t0)),
      dir(xac_mktemp_dir("xa_cli_bin"))(),
      [&]() -> AlVal {
        const auto rc = xac_do_compile_obj_at(
          al_put(opts, "link-exe", xac_path_join(dir, "a.out")),
          compiler,
          t0
        );
        (void)(xac_rm_temp_dir(dir));
        return rc;
      }()
    );
  } else {
    return xac_do_compile_obj_at(opts, compiler, t0);
  }
}

/// Host dsymutil tool for Apple `-g` links: `$DSYMUTIL` when vetted, else `dsymutil` on PATH.
// local
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xac_find_apple_dsymutil() {
  const auto ev = xac_getenv("DSYMUTIL");
  const auto hit = [&]() -> AlVal {
    if (al_is_null(ev) || (al_len(ev) == int64_t{0}) || al_truthy(xac_has_bad_path_ctrl_p(ev))) {
      return nullptr;
    } else if (al_truthy(xac_abs_path_p(ev))) {
      if (al_truthy(xac_jit_safe_exec_p(ev))) {
        return ev;
      } else {
        return nullptr;
      }
    } else if (al_string_find(ev, "/", int64_t{0}) >= int64_t{0}) {
      return nullptr;
    } else {
      return xac_find_host_bin(ev);
    }
  }();
  if (al_is_null(hit)) {
    return xac_find_host_bin("dsymutil");
  } else {
    return hit;
  }
}

/// Preflight `dsymutil` when Apple `-g` linking needs `.dSYM` bundle generation before deleting the temp `.o`.
// local
// effects: (!fs-ro !exec !try)
[[nodiscard]] XacResult<AlVal> xac_preflight_apple_dsymutil(XacOpts opts) {
  if (!xac_apple_debug_link_p(opts)) {
    return al_cons(true, nullptr);
  } else {
    const auto ds = xac_find_apple_dsymutil();
    if (al_is_null(ds)) {
      return al_cons(nullptr, al_cat("-g with --", al_or(xac_link_mode(opts), [&]() -> AlVal { return "link-exe"; }), " on Apple targets requires 'dsymutil' to generate <out>.dSYM", " (not found on PATH; install Xcode Command Line Tools or set DSYMUTIL=/abs/path/dsymutil)"));
    } else {
      return al_cons(true, ds);
    }
  }
}

/// True when `path` exists as a symbolic link (via `lstat`, S_IFLNK = 0120000 = 40960).
// local
// effects: (!fs-ro !try)
[[nodiscard]] bool xac_apple_symlink_p(std::string path) {
  const auto lst = xac_try_lstat(path);
  return ((!al_is_null(lst)) && ((al_nth(int64_t{2}, lst) & int64_t{61440}) == int64_t{40960}));
}

/// Run `dsymutil` into private `tmp-dir` while `staged-obj` exists, guard leading-`-` paths and symlinks, and publish atomically.
// local
// effects: (!io !fs !exec !try)
[[nodiscard]] int64_t xac_finish_apple_dsym(XacOpts opts, std::string dsymutil, std::string dest, std::string staged_obj, std::string tmp_dir, bool emit_ok, bool will_run, bool tmp_link, std::string bname, std::string lerr, int64_t t0) {
  const auto dsym_out = al_cat(dest, ".dSYM");
  const auto staged_dsym = xac_path_join(tmp_dir, "out.dSYM");
  const auto dest_arg = al_if(((al_len(dest) > int64_t{0}) && (al_at_c<0>(dest) == int64_t{45})), [&]() { return al_cat("./", dest); }, [&]() { return dest; });
  if (xac_apple_symlink_p(dsym_out)) {
    (void)(xac_safe_unlink(staged_obj));
    (void)(xac_rm_temp_dir(tmp_dir));
    (void)(xac_safe_unlink(dest));
    return xac_err_opts(
      opts,
      "compile",
      al_cat("refusing symlinked dSYM output: ", dsym_out),
      int64_t{1},
      t0
    );
  } else {
    const auto dex = al_sys_exec(al_list(dsymutil, dest_arg, "-o", staged_dsym), "");
    const auto drc = al_nth(int64_t{0}, dex);
    const auto dout = al_nth(int64_t{1}, dex);
    const auto derr = al_nth(int64_t{2}, dex);
    (void)(xac_safe_unlink(staged_obj));
    if (!(drc == int64_t{0})) {
      (void)(xac_rm_temp_dir(tmp_dir));
      (void)(xac_safe_unlink(dest));
      return xac_emit_build_fail(opts, dout, derr, drc, "dsymutil failed", t0);
    } else if (al_is_null(xac_try_stat(staged_dsym))) {
      (void)(xac_rm_temp_dir(tmp_dir));
      (void)(xac_safe_unlink(dest));
      return xac_err_opts(
        opts,
        "compile",
        al_cat("dsymutil did not produce expected bundle: ", dsym_out),
        int64_t{1},
        t0
      );
    } else if (xac_apple_symlink_p(dsym_out)) {
      (void)(xac_rm_temp_dir(tmp_dir));
      (void)(xac_safe_unlink(dest));
      return xac_err_opts(
        opts,
        "compile",
        al_cat("refusing symlinked dSYM output: ", dsym_out),
        int64_t{1},
        t0
      );
    } else {
      if (!al_is_null(xac_try_lstat(dsym_out))) {
        (void)(xac_rm_temp_dir(dsym_out));
      }
      const auto pub_ok = sys_rename(staged_dsym, dsym_out);
      (void)(xac_rm_temp_dir(tmp_dir));
      if (!al_truthy(pub_ok)) {
        (void)(xac_safe_unlink(dest));
        return xac_err_opts(
          opts,
          "compile",
          al_cat("could not publish dSYM bundle: ", dsym_out),
          int64_t{1},
          t0
        );
      } else {
        if (emit_ok) {
          (void)(xac_emit_build_ok(opts, dest, bname, lerr, t0));
        }
        if (will_run) {
          return xac_run_built(opts, dest, tmp_link, bname, t0);
        } else {
          return int64_t{0};
        }
      }
    }
  }
}

/// `xac-do-compile-obj` for a resolved destination: a temporary macOS link runs only under --run or --acr (like the
/// Linux temporary ELF), prints no build line, and its executable is unlinked after the run.
// local
// effects: (!io !fs !exec !try)
[[nodiscard]] int64_t xac_do_compile_obj_at(XacOpts opts, std::string compiler, int64_t t0) {
  return xac_let_ok_with(
    e(xac_err_opts(opts, "compile", e, int64_t{1}, t0)),
    link_tool(xac_preflight_link_tool(opts))(dsymutil_tool(xac_preflight_apple_dsymutil(opts))),
    [&]() -> AlVal {
      const auto out_obj = al_get(opts, "out-obj");
      const auto link_exe = al_get(opts, "link-exe");
      const auto link_shared = al_get(opts, "link-shared");
      const auto link_static = al_get(opts, "link-staticlib");
      const auto dest = al_or(
        out_obj,
        [&]() -> AlVal {
          return al_or(
            link_exe,
            [&]() -> AlVal {
              return al_or(link_shared, [&]() -> AlVal { return link_static; });
            }
          );
        }
      );
      const auto tmp_link = (!(al_is_null(al_get(opts, "darwin-tmp-link"))));
      const auto will_run = al_and(
        (!al_is_null(link_exe)),
        [&]() -> AlVal {
          return al_or(
            (!(al_is_null(al_get(opts, "run")))),
            [&]() -> AlVal {
              return al_and(tmp_link, [&]() -> AlVal { return (!(al_is_null(al_get(opts, "acr")))); });
            }
          );
        }
      );
      const auto emit_ok = [&]() -> AlVal {
        if (al_truthy(al_get(opts, "json"))) {
          return (!al_truthy(will_run));
        } else if (al_truthy(tmp_link)) {
          return nullptr;
        } else {
          return true;
        }
      }();
      return xac_let_ok_with(
        e(xac_err_opts(opts, "compile", e, int64_t{1}, t0)),
        tmp_dir(xac_build_staging_dir(dest))(),
        [&]() -> AlVal {
          const auto staged_obj = xac_path_join(tmp_dir, xac_staged_obj_name(opts));
          const auto cmd = xac_obj_compile_argv(
            al_if(al_truthy(al_get(opts, "debug-info")), [&]() { return al_put(opts, "debug-parts", xac_debug_parts(opts, compiler)); }, [&]() { return opts; }),
            compiler,
            staged_obj
          );
          const auto ex = al_sys_exec(cmd, "");
          const auto rc = al_nth(int64_t{0}, ex);
          const auto out = al_nth(int64_t{1}, ex);
          const auto err = al_nth(int64_t{2}, ex);
          if (!(rc == int64_t{0})) {
            (void)(xac_rm_temp_dir(tmp_dir));
            return xac_emit_build_fail(opts, out, err, rc, "compiler failed", t0);
          } else if (!al_truthy(xac_regular_file_p(staged_obj))) {
            (void)(xac_rm_temp_dir(tmp_dir));
            if (al_truthy(al_get(opts, "json"))) {
              return xac_emit_json_err(
                "compile",
                xac_pick_err_msg(out, err, "compiler produced no object output"),
                int64_t{1},
                t0
              );
            } else {
              (void)(xac_forward_io(out, err));
              return xac_err("compiler produced no object output");
            }
          } else if (!al_is_null(out_obj)) {
            const auto pub_ok = sys_rename(staged_obj, out_obj);
            (void)(xac_rm_temp_dir(tmp_dir));
            if (!al_truthy(pub_ok)) {
              return xac_err_opts(
                opts,
                "compile",
                al_cat("could not publish output: ", out_obj),
                int64_t{1},
                t0
              );
            } else {
              if (al_truthy(emit_ok)) {
                (void)(xac_emit_build_ok(opts, out_obj, "obj", err, t0));
              }
              return int64_t{0};
            }
          } else {
            const auto staged_link = xac_path_join(tmp_dir, "out_linked");
            const auto lcmd = xac_build_host_link_argv(opts, link_tool, staged_obj, staged_link);
            [[maybe_unused]] const auto _echo = xac_echo_cross_link_cmd(opts, lcmd);
            const auto lex = al_sys_exec(lcmd, "");
            const auto lrc = al_nth(int64_t{0}, lex);
            const auto lout = al_nth(int64_t{1}, lex);
            const auto lerr = al_nth(int64_t{2}, lex);
            const auto bname = [&]() -> AlVal {
              if (!al_is_null(link_static)) {
                return "link-staticlib";
              } else if (!al_is_null(link_shared)) {
                return "link-shared";
              } else {
                return "link-exe";
              }
            }();
            const auto need_dsym = (!al_is_null(dsymutil_tool));
            if (!al_truthy(need_dsym)) {
              (void)(xac_safe_unlink(staged_obj));
            }
            if (!(lrc == int64_t{0})) {
              if (al_truthy(need_dsym)) {
                (void)(xac_safe_unlink(staged_obj));
              }
              (void)(xac_rm_temp_dir(tmp_dir));
              return xac_emit_build_fail(opts, lout, lerr, lrc, al_cat(bname, " failed"), t0);
            } else if (!al_truthy(xac_regular_file_p(staged_link))) {
              if (al_truthy(need_dsym)) {
                (void)(xac_safe_unlink(staged_obj));
              }
              (void)(xac_rm_temp_dir(tmp_dir));
              if (al_truthy(al_get(opts, "json"))) {
                return xac_emit_json_err(
                  "compile",
                  xac_pick_err_msg(lout, lerr, al_cat(bname, " produced no output")),
                  int64_t{1},
                  t0
                );
              } else {
                (void)(xac_forward_io(lout, lerr));
                return xac_err(al_cat(bname, " produced no output"));
              }
            } else if (!(al_truthy(sys_rename(staged_link, dest)))) {
              if (al_truthy(need_dsym)) {
                (void)(xac_safe_unlink(staged_obj));
              }
              (void)(xac_rm_temp_dir(tmp_dir));
              return xac_err_opts(
                opts,
                "compile",
                al_cat("could not publish output: ", dest),
                int64_t{1},
                t0
              );
            } else if (al_truthy(need_dsym)) {
              return xac_finish_apple_dsym(
                opts,
                dsymutil_tool,
                dest,
                staged_obj,
                tmp_dir,
                al_truthy(emit_ok),
                al_truthy(will_run),
                al_truthy(tmp_link),
                bname,
                lerr,
                t0
              );
            } else {
              (void)(xac_rm_temp_dir(tmp_dir));
              if (al_truthy(emit_ok)) {
                (void)(xac_emit_build_ok(opts, dest, bname, lerr, t0));
              }
              if (al_truthy(will_run)) {
                return xac_run_built(opts, dest, al_truthy(tmp_link), bname, t0);
              } else {
                return int64_t{0};
              }
            }
          }
        }()
      );
    }()
  );
}

/// Allocate staging for a build: returns (cons t (vec tmp-dir staged-file)) or (cons nil err).
// local
// effects: (!fs !exec !try)
[[nodiscard]] XacResult<AlVal> xac_alloc_build_stage(XacOpts opts, AlVal destination, AlVal xao_destination) {
  if (al_truthy(xao_destination)) {
    return al_cons(true, std::vector<AlVal>{nullptr, nullptr});
  } else if ((!al_is_null(destination)) &&
    al_is_null(al_get(opts, "xao-cache")) &&
    (!xac_fast_eligible_p(opts))) {
    const auto stage_dir = xac_dirname(destination);
    const auto sf = xac_alloc_staging_file(stage_dir, "");
    if (al_is_pair(sf) && al_eq(al_head(sf), al_sym("file"))) {
      return al_cons(true, std::vector<AlVal>{nullptr, al_tail(sf)});
    } else {
      const auto dr = xac_build_staging_dir(destination);
      if (al_truthy(al_head(dr))) {
        return al_cons(true, std::vector<AlVal>{al_tail(dr), nullptr});
      } else {
        return dr;
      }
    }
  } else {
    const auto dr = xac_build_staging_dir(destination);
    if (al_truthy(al_head(dr))) {
      return al_cons(true, std::vector<AlVal>{al_tail(dr), nullptr});
    } else {
      return dr;
    }
  }
}

/// Stage and execute the selected build (freestanding, object/link, ACR, XAO, AArch64, fast daemon, or cold x86-64) and optionally run it.
// effects: (!io !fs !net !exec !try)
[[nodiscard]] int64_t xac_do_compile_with(XacOpts opts, std::string compiler, std::string self_dir, int64_t t0) {
  if (al_truthy(xac_freestanding_target_p(opts))) {
    return xac_dispatch_freestanding(opts, self_dir, t0);
  } else if (al_truthy(xac_obj_mode_p(opts))) {
    return xac_do_compile_obj(opts, compiler, t0);
  } else {
    const auto destination = al_get(opts, "bin");
    const auto xao_destination = al_and(al_get(opts, "xao-cache"), [&]() -> AlVal { return destination; });
    return xac_let_ok_with(
      e(xac_err_opts(opts, "compile", e, int64_t{1}, t0)),
      (stage(xac_alloc_build_stage(opts, destination, xao_destination)))(),
      [&]() -> AlVal {
        const auto tmp_dir = al_at_c<0>(stage);
        const auto staged_file = al_at_c<1>(stage);
        const auto staged = al_or(
          xao_destination,
          [&]() -> AlVal {
            return al_or(staged_file, [&]() -> AlVal { return xac_path_join(tmp_dir, "out_bin"); });
          }
        );
        const auto fast_staged = al_if(al_truthy(tmp_dir), [&]() { return xac_path_join(tmp_dir, "out_fast"); }, [&]() { return nullptr; });
        const auto will_run = al_or(
          (!(al_is_null(al_get(opts, "run")))),
          [&]() -> AlVal {
            return al_and(al_get(opts, "acr"), [&]() -> AlVal { return al_is_null(destination); });
          }
        );
        const auto emit_ok = [&]() -> AlVal {
          if (al_truthy(al_get(opts, "check-only"))) {
            return nullptr;
          } else if (al_truthy(al_get(opts, "json"))) {
            return (!al_truthy(will_run));
          } else if (al_truthy(al_get(opts, "acr")) && al_is_null(destination)) {
            return nullptr;
          } else {
            return true;
          }
        }();
        const auto res = [&]() -> AlVal {
          if (al_truthy(al_get(opts, "xao-cache"))) {
            return al_cons(xac_build_xao(opts, compiler, self_dir, staged, t0, al_truthy(emit_ok)), "xao");
          } else if (al_truthy(al_get(opts, "acr")) && al_is_null(al_get(opts, "acr-fastpath"))) {
            const auto bname = (al_truthy(xac_a64_target_p(opts)) ? "acr-a64" : "acr");
            return al_cons(xac_build_elf_as(opts, compiler, staged, bname, t0, al_truthy(emit_ok)), bname);
          } else if (al_truthy(xac_a64_target_p(opts))) {
            return al_cons(xac_build_elf_as(opts, compiler, staged, "aarch64", t0, al_truthy(emit_ok)), "aarch64");
          } else if (xac_fast_eligible_p(opts) && xac_try_build_fast(opts, compiler, fast_staged)) {
            return al_cons(xac_finish_build(opts, fast_staged, "daemon", "", t0, al_truthy(emit_ok)), "daemon");
          } else {
            return al_cons(xac_build_elf(opts, compiler, staged, t0, al_truthy(emit_ok)), "x86-64");
          }
        }();
        const auto brc = al_head(res);
        const auto used_backend = al_tail(res);
        if (brc == int64_t{-2}) {
          const auto xfiles = al_get(opts, "xao-files");
          const auto multi_x = (al_is_pair(xfiles) && al_is_pair(al_tail(xfiles)));
          const auto fb_file = al_if((al_is_pair(xfiles) && (!al_truthy(multi_x))), [&]() { return al_head(xfiles); }, [&]() { return al_get(opts, "file"); });
          const auto fb_opts = al_put(al_del(al_del(al_del(al_del(opts, "xao-cache"), "auto-xao"), "xao-files"), "xao-nan-fallback"), "file", fb_file);
          if (!al_is_null(tmp_dir)) {
            (void)(xac_rm_temp_dir(tmp_dir));
          } else if (!al_is_null(staged_file)) {
            (void)(al_try([=]() -> AlVal {
              return al_sys_unlink(staged_file);
            }));
            (void)(nullptr);
          } else {
            (void)(nullptr);
          }
          if (al_truthy(multi_x)) {
            return xac_do_compile_file(fb_opts, fb_file, compiler, self_dir, t0);
          } else {
            return xac_do_compile_with(fb_opts, compiler, self_dir, t0);
          }
        } else {
          const auto run_path = al_or(
            destination,
            [&]() -> AlVal {
              return al_if(al_equal(used_backend, "daemon"), [&]() { return fast_staged; }, [&]() { return staged; });
            }
          );
          const auto rc = al_if((brc == int64_t{0}), [&]() { return xac_run_built(opts, run_path, al_is_null(destination), used_backend, t0); }, [&]() { return brc; });
          if (!al_is_null(tmp_dir)) {
            (void)(xac_rm_temp_dir(tmp_dir));
          } else if ((!al_is_null(staged_file)) && (!(brc == int64_t{0}))) {
            (void)(al_try([=]() -> AlVal {
              return al_sys_unlink(staged_file);
            }));
            (void)(nullptr);
          } else {
            (void)(nullptr);
          }
          if ((rc == int64_t{0}) && al_truthy(al_get(opts, "check-only"))) {
            return xac_emit_check_ok(opts, t0);
          } else {
            return rc;
          }
        }
      }()
    );
  }
}

/// Report a successful --check-only compile (every front-end and back-end check passed; no artifact kept).
// local
// effects: !io
[[nodiscard]] int64_t xac_emit_check_ok(XacOpts opts, int64_t t0) {
  const auto src = al_or(
    al_get(opts, "orig-file"),
    [&]() -> AlVal {
      return al_or(
        al_get(opts, "file"),
        [&]() -> AlVal {
          return al_or(al_get(opts, "manifest"), [&]() -> AlVal { return ""; });
        }
      );
    }
  );
  const auto ms = xac_format_ms((al_sys_time_ns() - t0));
  if (al_truthy(al_get(opts, "json"))) {
    (void)(al_print(al_cat("{\"ok\":true,\"stage\":\"check\",\"file\":", xac_json_str(src), ",\"ms\":", ms, "}")));
  } else {
    (void)(al_print(al_cat("Checked ", src, " (no errors, no artifact) in ", ms, " ms")));
  }
  return int64_t{0};
}

/// Remove the temporary optimized source file and temp directory produced by alien-opt.
// effects: (!fs !exec !try)
[[nodiscard]] AlVal xac_cleanup_opt_pair(AlVal opt_pair) {
  if (!al_is_null(opt_pair)) {
    (void)(xac_safe_unlink(al_tail(opt_pair)));
    return xac_rm_temp_dir(al_head(opt_pair));
  } else {
    return nullptr;
  }
}

/// Run the proof-carrying E-Graph optimizer (alien-opt) into a private temp file before compilation or extraction.
// effects: (!io !fs !exec !try)
[[nodiscard]] XacResult<AlVal> xac_run_egraph_opt(XacOpts opts, std::string self_dir, std::string src_path) {
  return xac_let_ok(
    (opt_bin(xac_resolve_opt_bin(opts, self_dir)))(tmp_dir(xac_mktemp_dir("xa_cli_opt"))),
    [&]() -> AlVal {
      const auto tmp_opt = xac_path_join(tmp_dir, "opt.aln");
      const auto laws_p = al_get(opts, "opt-laws");
      const auto want_stats = al_get(opts, "opt-stats");
      const auto r0 = al_reverse(al_list(opt_bin, "--file", src_path, "--out", tmp_opt));
      const auto r1 = al_if(al_is_null(want_stats), [&]() { return r0; }, [&]() { return xac_push_opt_flag(r0, "--stats", true); });
      const auto r2 = al_if(al_is_null(laws_p), [&]() { return r1; }, [&]() { return xac_push_opt_kv(r1, "--laws", laws_p); });
      const auto cmd = al_reverse(r2);
      const auto ex = al_sys_exec(cmd, "");
      const auto rc = al_nth(int64_t{0}, ex);
      const auto out = al_nth(int64_t{1}, ex);
      const auto err = al_nth(int64_t{2}, ex);
      if (!(rc == int64_t{0})) {
        (void)(xac_rm_temp_dir(tmp_dir));
        if (al_is_null(al_get(opts, "json"))) {
          (void)(xac_forward_io(out, err));
        }
        return al_cons(nullptr, al_if(al_truthy(al_get(opts, "json")), [&]() { return xac_pick_err_msg(out, err, "alien-opt failed"); }, [&]() { return "alien-opt failed"; }));
      } else {
        if (al_is_null(al_get(opts, "json"))) {
          if (al_truthy(want_stats)) {
            (void)(xac_write_stdout(out));
          }
          (void)(xac_write_stderr(err));
        }
        return al_cons(true, al_cons(tmp_dir, tmp_opt));
      }
    }()
  );
}

/// Invoke alien-lean on a prepared source file with optional --out, --module, and --stats flags.
// effects: (!io !fs !exec !try)
[[nodiscard]] int64_t xac_run_lean_on(XacOpts opts, std::string self_dir, std::string src_path, std::string orig_path, int64_t t0) {
  return xac_let_ok_with(
    e(xac_err_opts(opts, "lean", e, int64_t{1}, t0)),
    (lean_bin(xac_resolve_lean_bin(opts, self_dir)))(),
    [&]() -> AlVal {
      const auto out_p = al_get(opts, "lean-out");
      const auto mod_p = al_get(opts, "lean-module");
      const auto stats_p = al_get(opts, "stats");
      const auto r0 = al_reverse(al_list(lean_bin, "--file", src_path));
      const auto r1 = al_if(al_is_null(out_p), [&]() { return r0; }, [&]() { return xac_push_opt_kv(r0, "--out", out_p); });
      const auto r2 = al_if(al_is_null(mod_p), [&]() { return r1; }, [&]() { return xac_push_opt_kv(r1, "--module", mod_p); });
      const auto r3 = al_if(al_is_null(stats_p), [&]() { return r2; }, [&]() { return xac_push_opt_flag(r2, "--stats", true); });
      const auto cmd = al_reverse(r3);
      const auto ex = al_sys_exec(cmd, "");
      const auto rc = al_nth(int64_t{0}, ex);
      const auto out = al_nth(int64_t{1}, ex);
      const auto err = al_nth(int64_t{2}, ex);
      const auto nrc = xac_norm_rc(rc);
      if (al_truthy(al_get(opts, "json"))) {
        if (rc == int64_t{0}) {
          (void)(al_print(al_bytes_concat(al_list(
            "{\"ok\":true,\"stage\":\"lean\",\"file\":",
            xac_json_str(orig_path),
            ",\"stdout\":",
            xac_json_str(out),
            ",\"stderr\":",
            xac_json_str(err),
            ",\"rc\":0,\"ms\":",
            xac_format_ms((al_sys_time_ns() - t0)),
            "}"
          ))));
          return int64_t{0};
        } else {
          return xac_emit_json_err("lean", xac_pick_err_msg(out, err, "alien-lean failed"), nrc, t0);
        }
      } else {
        (void)(xac_forward_io(out, err));
        return nrc;
      }
    }()
  );
}

/// Handle --lean mode: bypass hosted bundling under --alien-s, or bundle imports, expand macros, opt, and extract to Lean 4.
// effects: (!io !fs !exec !try)
[[nodiscard]] int64_t xac_do_lean(XacOpts opts, std::string self_dir, int64_t t0) {
  const auto file_p = al_get(opts, "file");
  if (al_truthy(al_get(opts, "alien-s"))) {
    return xac_do_lean_alien_s(opts, self_dir, t0);
  } else if (al_truthy(al_get(opts, "no-typecheck"))) {
    return xac_err_opts(
      opts,
      "lean",
      "--lean cannot be combined with --no-typecheck (formal verification/extraction requires full static type checking)",
      int64_t{1},
      t0
    );
  } else if (al_truthy(xac_non_x64_target_p(opts))) {
    return xac_err_opts(
      opts,
      "lean",
      al_cat("--lean does not support --target ", al_get(opts, "target")),
      int64_t{1},
      t0
    );
  } else if (al_is_null(file_p)) {
    return xac_err_opts(opts, "lean", "--lean requires --file <path>", int64_t{1}, t0);
  } else if (!al_truthy(xac_regular_file_p(file_p))) {
    return xac_err_opts(opts, "lean", al_cat("input file not found: ", file_p), int64_t{1}, t0);
  } else if (!(al_is_null(xac_validate_expand_out(opts, al_get(opts, "lean-out"), "")))) {
    return xac_err_opts(
      opts,
      "lean",
      xac_validate_expand_out(opts, al_get(opts, "lean-out"), ""),
      int64_t{1},
      t0
    );
  } else {
    return xac_let_tagged(
      e(xac_err_opts(opts, "lean", e, int64_t{1}, t0)),
      al_sym("bundled"),
      work_path0,
      bpair,
      xac_prepare_bundled_file(opts, file_p, self_dir),
      xac_let_tagged(
        e(
          [&]() -> AlVal {
            (void)(xac_cleanup_bundle(bpair));
            return xac_err_opts(opts, "lean", e, int64_t{1}, t0);
          }()
        ),
        al_sym("expanded"),
        work_path,
        mpair,
        xac_maybe_expand_macros(opts, self_dir, work_path0, bpair),
        [&]() -> AlVal {
          if (al_truthy(al_get(opts, "opt"))) {
            return xac_let_ok_with(
              e(
                [&]() -> AlVal {
                  (void)(xac_cleanup_mac(mpair));
                  (void)(xac_cleanup_bundle(bpair));
                  return xac_err_opts(opts, "opt", e, int64_t{1}, t0);
                }()
              ),
              (opt_pair(xac_run_egraph_opt(opts, self_dir, work_path)))(),
              [&]() -> AlVal {
                const auto rc = xac_run_lean_on(opts, self_dir, al_tail(opt_pair), file_p, t0);
                (void)(xac_cleanup_opt_pair(opt_pair));
                (void)(xac_cleanup_mac(mpair));
                (void)(xac_cleanup_bundle(bpair));
                return rc;
              }()
            );
          } else {
            const auto rc = xac_run_lean_on(opts, self_dir, work_path, file_p, t0);
            (void)(xac_cleanup_mac(mpair));
            (void)(xac_cleanup_bundle(bpair));
            return rc;
          }
        }()
      )
    );
  }
}

/// Invoke alien-render on a prepared source file to translate Alien into py, js, ts, rust, go, erl, cpp, or compact syntax.
// effects: (!io !fs !exec !try)
[[nodiscard]] int64_t xac_run_render_on(XacOpts opts, std::string self_dir, std::string src_path, std::string orig_path, int64_t t0) {
  return xac_let_ok_with(
    e(xac_err_opts(opts, "render", e, int64_t{1}, t0)),
    (render_bin(xac_resolve_render_bin(opts, self_dir)))(),
    [&]() -> AlVal {
      const auto lang_p = al_get(opts, "render");
      const auto out_p = al_get(opts, "lean-out");
      const auto ann_p = al_get(opts, "annotate");
      const auto stats_p = al_get(opts, "stats");
      const auto r0 = al_reverse(al_list(render_bin, "--file", src_path, "--lang", lang_p));
      const auto r1 = al_if(al_is_null(out_p), [&]() { return r0; }, [&]() { return xac_push_opt_kv(r0, "--out", out_p); });
      const auto r2 = al_if(al_is_null(ann_p), [&]() { return r1; }, [&]() { return xac_push_opt_flag(r1, "--annotate", true); });
      const auto r3 = al_if(al_is_null(stats_p), [&]() { return r2; }, [&]() { return xac_push_opt_flag(r2, "--stats", true); });
      const auto cmd = al_reverse(r3);
      const auto ex = al_sys_exec(cmd, "");
      const auto rc = al_nth(int64_t{0}, ex);
      const auto out = al_nth(int64_t{1}, ex);
      const auto err = al_nth(int64_t{2}, ex);
      const auto nrc = xac_norm_rc(rc);
      if (al_truthy(al_get(opts, "json"))) {
        if (rc == int64_t{0}) {
          (void)(al_print(al_bytes_concat(al_list(
            "{\"ok\":true,\"stage\":\"render\",\"file\":",
            xac_json_str(orig_path),
            ",\"lang\":",
            xac_json_str(lang_p),
            ",\"stdout\":",
            xac_json_str(out),
            ",\"stderr\":",
            xac_json_str(err),
            ",\"rc\":0,\"ms\":",
            xac_format_ms((al_sys_time_ns() - t0)),
            "}"
          ))));
          return int64_t{0};
        } else {
          return xac_emit_json_err("render", xac_pick_err_msg(out, err, "alien-render failed"), nrc, t0);
        }
      } else {
        (void)(xac_forward_io(out, err));
        return nrc;
      }
    }()
  );
}

/// Handle --render mode: bundle imports, expand macros, optionally run alien-opt, and render to the target syntax.
// effects: (!io !fs !exec !try)
[[nodiscard]] int64_t xac_do_render(XacOpts opts, std::string self_dir, int64_t t0) {
  const auto file_p = al_get(opts, "file");
  if (al_truthy(xac_non_x64_target_p(opts))) {
    return xac_err_opts(
      opts,
      "render",
      al_cat("--render does not support --target ", al_get(opts, "target")),
      int64_t{1},
      t0
    );
  } else if (al_is_null(file_p)) {
    return xac_err_opts(opts, "render", "--render requires --file <path>", int64_t{1}, t0);
  } else if (!al_truthy(xac_regular_file_p(file_p))) {
    return xac_err_opts(opts, "render", al_cat("input file not found: ", file_p), int64_t{1}, t0);
  } else if (!(al_is_null(xac_validate_expand_out(opts, al_get(opts, "lean-out"), "")))) {
    return xac_err_opts(
      opts,
      "render",
      xac_validate_expand_out(opts, al_get(opts, "lean-out"), ""),
      int64_t{1},
      t0
    );
  } else {
    return xac_let_tagged(
      e(xac_err_opts(opts, "render", e, int64_t{1}, t0)),
      al_sym("bundled"),
      work_path0,
      bpair,
      xac_prepare_bundled_file(opts, file_p, self_dir),
      xac_let_tagged(
        e(
          [&]() -> AlVal {
            (void)(xac_cleanup_bundle(bpair));
            return xac_err_opts(opts, "render", e, int64_t{1}, t0);
          }()
        ),
        al_sym("expanded"),
        work_path,
        mpair,
        xac_maybe_expand_macros(opts, self_dir, work_path0, bpair),
        [&]() -> AlVal {
          if (al_truthy(al_get(opts, "opt"))) {
            return xac_let_ok_with(
              e(
                [&]() -> AlVal {
                  (void)(xac_cleanup_mac(mpair));
                  (void)(xac_cleanup_bundle(bpair));
                  return xac_err_opts(opts, "opt", e, int64_t{1}, t0);
                }()
              ),
              (opt_pair(xac_run_egraph_opt(opts, self_dir, work_path)))(),
              [&]() -> AlVal {
                const auto rc = xac_run_render_on(opts, self_dir, al_tail(opt_pair), file_p, t0);
                (void)(xac_cleanup_opt_pair(opt_pair));
                (void)(xac_cleanup_mac(mpair));
                (void)(xac_cleanup_bundle(bpair));
                return rc;
              }()
            );
          } else {
            const auto rc = xac_run_render_on(opts, self_dir, work_path, file_p, t0);
            (void)(xac_cleanup_mac(mpair));
            (void)(xac_cleanup_bundle(bpair));
            return rc;
          }
        }()
      )
    );
  }
}

/// Return true if a path is a symlink or not a regular file via sys-lstat (guards --fmt-in-place without forking).
// effects: (!fs-ro !try)
[[nodiscard]] bool xac_path_not_regular_p(AlVal path) {
  return (al_is_null(path) ||
    (al_len(path) == int64_t{0}) ||
    al_truthy(xac_has_bad_ctrl_p(path)) ||
    (!al_truthy(xac_lstat_regular_p(path))));
}

/// Tail-recursively replace every occurrence of needle in text with repl.
[[nodiscard]] std::string xac_replace_all_loop(std::string text, std::string needle, std::string repl, int64_t pos, XacStrlist acc) {
  const auto hit = al_string_find(text, needle, pos);
  if (hit < int64_t{0}) {
    return al_bytes_concat(al_reverse(al_cons(al_sub(text, pos, al_len(text)), acc)));
  } else {
    return xac_replace_all_loop(
      text,
      needle,
      repl,
      al_fx_add(hit, al_len(needle)),
      al_cons(repl, al_cons(al_sub(text, pos, hit), acc))
    );
  }
}

/// Rewrite temporary snapshot paths back to the user's original filename in formatter diagnostics.
[[nodiscard]] std::string xac_replace_all(std::string text, std::string needle, std::string repl) {
  if ((al_len(needle) == int64_t{0}) || al_equal(needle, repl)) {
    return text;
  } else {
    return xac_replace_all_loop(text, needle, repl, int64_t{0}, nullptr);
  }
}

/// Handle --fmt / --fmt-in-place / --fmt-check: validate safety constraints and invoke alien-fmt with requested pass toggles.
// effects: (!io !fs !exec !try)
[[nodiscard]] int64_t xac_do_fmt(XacOpts opts, std::string self_dir, int64_t t0) {
  const auto file_p = al_get(opts, "file");
  const auto orig_p = xac_orig_label(opts, "file");
  const auto in_place = al_get(opts, "fmt-in-place");
  const auto check_only = al_get(opts, "fmt-check");
  if (al_is_null(file_p)) {
    return xac_err_opts(opts, "fmt", "--fmt requires --file <path>", int64_t{1}, t0);
  } else if (al_truthy(in_place) && al_truthy(check_only)) {
    return xac_err_opts(
      opts,
      "fmt",
      "--fmt-in-place and --fmt-check are mutually exclusive",
      int64_t{1},
      t0
    );
  } else if (al_truthy(in_place) && (!(al_is_null(al_get(opts, "orig-file"))))) {
    return xac_err_opts(
      opts,
      "fmt",
      "--fmt-in-place requires a regular file path (not a pipe/fd stream)",
      int64_t{1},
      t0
    );
  } else if (al_truthy(in_place) && xac_path_not_regular_p(file_p)) {
    return xac_err_opts(
      opts,
      "fmt",
      al_cat("--fmt-in-place refuses to overwrite symlink or non-regular file: ", orig_p),
      int64_t{1},
      t0
    );
  } else if (!al_truthy(xac_regular_file_p(file_p))) {
    return xac_err_opts(opts, "fmt", al_cat("input file not found: ", orig_p), int64_t{1}, t0);
  } else {
    const auto fres = xac_resolve_fmt_bin(opts, self_dir);
    if (al_is_null(al_head(fres))) {
      return xac_err_opts(opts, "fmt", al_tail(fres), int64_t{1}, t0);
    } else {
      const auto fmt_bin = al_tail(fres);
      const auto r0 = al_list(fmt_bin);
      const auto r1 = al_if(al_truthy(in_place), [&]() { return al_cons("-i", r0); }, [&]() { return r0; });
      const auto r2 = al_if(al_truthy(check_only), [&]() { return al_cons("--check", r1); }, [&]() { return r1; });
      const auto r3 = al_if(al_truthy(al_get(opts, "no-letstar")), [&]() { return al_cons("--no-letstar", r2); }, [&]() { return r2; });
      const auto r4 = al_if(al_truthy(al_get(opts, "no-thread")), [&]() { return al_cons("--no-thread", r3); }, [&]() { return r3; });
      const auto r5 = al_if(al_truthy(al_get(opts, "no-cond")), [&]() { return al_cons("--no-cond", r4); }, [&]() { return r4; });
      const auto r6 = al_if(al_truthy(al_get(opts, "no-and")), [&]() { return al_cons("--no-and", r5); }, [&]() { return r5; });
      const auto cmd = al_reverse(al_cons(file_p, al_cons("--", r6)));
      const auto ex = al_sys_exec(cmd, "");
      const auto rc = al_nth(int64_t{0}, ex);
      const auto out = xac_replace_all(al_nth(int64_t{1}, ex), file_p, orig_p);
      const auto err = xac_replace_all(al_nth(int64_t{2}, ex), file_p, orig_p);
      const auto nrc = xac_norm_rc(rc);
      if (al_truthy(al_get(opts, "json"))) {
        if (rc == int64_t{0}) {
          (void)(al_print(al_bytes_concat(al_list(
            "{\"ok\":true,\"stage\":\"fmt\",\"file\":",
            xac_json_str(orig_p),
            ",\"in_place\":",
            (al_truthy(in_place) ? "true" : "false"),
            ",\"check\":",
            (al_truthy(check_only) ? "true" : "false"),
            ",\"stdout\":",
            xac_json_str(out),
            ",\"stderr\":",
            xac_json_str(err),
            ",\"rc\":0,\"ms\":",
            xac_format_ms((al_sys_time_ns() - t0)),
            "}"
          ))));
          return int64_t{0};
        } else {
          return xac_emit_json_err("fmt", xac_pick_err_msg(out, err, "alien-fmt failed"), nrc, t0);
        }
      } else {
        (void)(xac_forward_io(out, err));
        return nrc;
      }
    }
  }
}

/// Validate ownership/permissions along --xao-cache ancestors and atomically cache a SHA-256-keyed multi-file bundle; pgdecide/pgsafe stay byte-identical to the linker's self-contained xal-pgsafe-defs-script (Phase 22 runs them without the st prelude; no /usr/bin/getent, e.g. macOS, rejects).
// effects: (!fs-ro !exec !try)
[[nodiscard]] XacResult<std::string> xac_ensure_bundle_cached(AlVal xao_dir, std::string bundle_src) {
  if (al_is_null(xao_dir) ||
    (al_len(xao_dir) == int64_t{0}) ||
    al_truthy(xac_has_bad_path_ctrl_p(xao_dir))) {
    return al_cons(nullptr, "invalid --xao-cache path");
  } else {
    const auto shit = xac_path_symlink_hit(xao_dir);
    if (!al_is_null(shit)) {
      return al_cons(nullptr, al_cat("Security error: refusing symlinked --xao-cache path: ", shit));
    } else {
      const auto script = al_cat("set -eu; PATH=/usr/bin:/bin; umask 077; ", xac_sh_portable_fns(), "chk_pfx() { p=\"$1\"; while [ \"${#p}\" -gt 1 ]; do case \"$p\" in */) p=\"${p%/}\";; *) break;; esac; done; ", "case \"$p\" in /*) ;; *) lp=$(pwd -L 2>/dev/null) || return 1; case \"$lp\" in /) p=\"/$p\";; *) p=\"$lp/$p\";; esac ;; esac; ", "cur=\"/\"; p=\"${p#/}\"; while [ -n \"$p\" ]; do seg=\"${p%%/*}\"; if [ \"$seg\" = \"$p\" ]; then p=\"\"; else p=\"${p#*/}\"; fi; ", "case \"$seg\" in ''|.) continue ;; ..) if [ \"$cur\" != \"/\" ]; then cur=\"${cur%/*}\"; [ -n \"$cur\" ] || cur=\"/\"; fi; continue ;; esac; ", "if [ \"$cur\" = \"/\" ]; then cur=\"/$seg\"; else cur=\"$cur/$seg\"; fi; ", "if [ -L \"$cur\" ]; then os_lnk \"$cur\" || return 1; cur=\"/private$cur\"; fi; done; return 0; }; ", "chk_pfx \"$1\"; [ ! -L \"$1\" ]; directory=$2; case $directory in /*) ;; *) exit 1;; esac; chk_pfx \"$directory\"; me=$(id -u); ", "pgdecide() { dg=$1; dgn=$2; dn=$3; dme=$4; dgr=$5; dpw=$6; gc() { case $1 in 0) return 0;; [1-9]*) case $1 in *[!0-9]*) return 1;; esac; [ ${#1} -le 10 ] && [ \"$1\" -le 4294967295 ];; *) return 1;; esac; }; gc \"$dg\" || return 1; [ -n \"$dgr\" ] && [ -n \"$dpw\" ] || return 1; nl=$(printf '\\n_'); nl=${nl%_}; cnt=0; own=0; bad=0; set -f; IFS=$nl; for l in $dgr; do case $l in ''|'#'*) continue;; esac; r=${l#*:}; r=${r#*:}; case $r in *:*) ;; *) continue;; esac; gv=${r%%:*}; gc \"$gv\" || { bad=1; continue; }; if [ \"$gv\" -eq \"$dg\" ]; then cnt=$((cnt+1)); [ \"${l%%:*}\" = \"$dgn\" ] || bad=1; mem=${r#*:}; case $mem in ''|\"$dn\") ;; *) bad=1;; esac; fi; done; for l in $dpw; do case $l in ''|'#'*) continue;; esac; r=${l#*:}; r=${r#*:}; case $r in *:*:*) ;; *) continue;; esac; pu=${r%%:*}; r=${r#*:}; gv=${r%%:*}; gc \"$gv\" || { bad=1; continue; }; if [ \"$gv\" -eq \"$dg\" ]; then if [ \"$pu\" = \"$dme\" ]; then own=1; else bad=1; fi; fi; done; unset IFS; set +f; [ \"$cnt\" -eq 1 ] && [ \"$own\" -eq 1 ] && [ \"$bad\" -eq 0 ]; }; ", "pgsafe() { g=$(/usr/bin/id -g) && gn=$(/usr/bin/id -gn) && n=$(/usr/bin/id -un) || return 1; [ -n \"$g\" ] && [ -n \"$gn\" ] && [ -n \"$n\" ] || return 1; [ \"$(/usr/bin/stat -c %g -- \"$1\")\" = \"$g\" ] || return 1; [ $((0$2 & 002)) -eq 0 ] || return 1; [ -x /usr/bin/getent ] && [ -r /etc/group ] && [ -r /etc/passwd ] || return 1; gg=$(/usr/bin/getent group) || return 1; pp=$(/usr/bin/getent passwd) || return 1; pgdecide \"$g\" \"$gn\" \"$n\" \"$me\" \"$gg\" \"$pp\" || return 1; eg=$(/usr/bin/cat /etc/group) || return 1; ep=$(/usr/bin/cat /etc/passwd) || return 1; pgdecide \"$g\" \"$gn\" \"$n\" \"$me\" \"$eg\" \"$ep\"; }; ", "parent=$directory; while :; do ", "if [ -e \"$parent\" ]; then ", "owner=$(st %u -- \"$parent\"); [ \"$owner\" = \"$me\" ] || [ \"$owner\" = 0 ]; ", "mode=$(st %a -- \"$parent\"); ", "[ $((0$mode & 022)) -eq 0 ] || [ $((0$mode & 01000)) -ne 0 ] || pgsafe \"$parent\" \"$mode\"; fi; ", "[ \"$parent\" != / ] || break; parent=${parent%/*}; parent=${parent:-/}; done; ", "mkdir -p -- \"$directory\"; chk_pfx \"$directory\"; [ ! -L \"$directory\" ]; _ua=$(st %u:%a -- \"$directory\"); { [ \"$_ua\" = \"$me:700\" ] || [ \"$_ua\" = \"$me:2700\" ]; }; ", "t=$(mktemp -- \"$directory/.bundle.XXXXXXXX\"); trap 'rm -f -- \"$t\"' EXIT; cat > \"$t\"; ", "digest=$(sha256_ < \"$t\"); f=$directory/_bundle_${digest%% *}.aln; ", "if [ ! -L \"$f\" ] && [ -f \"$f\" ] && [ \"$(st %u:%a:%h -- \"$f\")\" = \"$me:600:1\" ] && cmp -s -- \"$t\" \"$f\"; then :; ", "else mv_t \"$t\" \"$f\"; fi; printf %s \"$f\"");
      const auto phys = xac_realpath_missing(xao_dir);
      const auto ex = al_if(al_is_str(phys), [&]() { return al_sys_exec(al_list("/bin/sh", "-c", script, "_", xao_dir, phys), bundle_src); }, [&]() { return al_list(int64_t{1}, "", ""); });
      if (al_head(ex) == int64_t{0}) {
        return al_cons(true, al_head(al_tail(ex)));
      } else {
        return al_cons(nullptr, al_cat("Cannot prepare source bundle in private XAO cache: ", xao_dir));
      }
    }
  }
}

