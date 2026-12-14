// [Alien pure view (cpp) | 173 fns, 0 structs | 0 effectful]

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
template <typename T> inline bool al_is_map(const T& x) {
  if constexpr (requires { typename std::decay_t<T>::mapped_type; }) { (void)x; return true; }
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_map(*x);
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

[[nodiscard]] bool xav_a64_csp_dup_anchor_p(AlVal a);
[[nodiscard]] bool xav_a64_csp_plan_shape_p(AlVal ents);
[[nodiscard]] AlVal xav_a64_csp_fb(AlVal r, AlVal xb);
[[nodiscard]] bool xav_a64_csp_any_fb_p(int64_t m, AlVal xb);
[[nodiscard]] AlVal xav_a64_csp_xb_drop_mask(AlVal xb, int64_t wm);
[[nodiscard]] bool xav_a64_csp_pro_word_ok_p(std::vector<AlVal> v, int64_t p, int64_t i, int64_t nn, AlVal r, int64_t w);
[[nodiscard]] AlMap xav_a64_csp_labels(AlVal fents, AlMap m);
[[nodiscard]] bool xav_a64_csp_legacy_p(std::vector<AlVal> rt_tbls);
[[nodiscard]] AlVal xav_a64_csp_air_fn(auto form);
[[nodiscard]] AlMap xav_a64_csp_fix_names(auto x, AlMap m);
[[nodiscard]] std::vector<AlVal> xav_a64_csp_air_fn_mk(std::string name, std::vector<AlVal> blks, std::vector<AlVal> bforms, AlMap b2i, std::vector<AlVal> fparams, AlVal fattrs, AlMap fixm);
[[nodiscard]] std::vector<AlVal> xav_a64_csp_blk_models(std::vector<AlVal> blks, std::vector<AlVal> bfs, std::vector<AlVal> acc);
[[nodiscard]] AlMap xav_a64_csp_blk_types(std::vector<AlVal> b, AlMap m);
[[nodiscard]] std::vector<AlVal> xav_a64_csp_succs(std::vector<AlVal> bl, AlMap b2i);
[[nodiscard]] std::vector<AlVal> xav_a64_csp_rev_fold(AlVal f, std::vector<AlVal> acc, std::vector<AlVal> xs);
[[nodiscard]] std::vector<AlVal> xav_a64_csp_map_list(AlMap m, int64_t i, auto dflt, std::vector<AlVal> acc);
[[nodiscard]] AlMap xav_a64_csp_live_iter(std::vector<AlVal> af, AlMap li, int64_t it);
[[nodiscard]] bool xav_a64_csp_live_same_p(AlMap a, AlMap b, int64_t i);
[[nodiscard]] AlMap xav_a64_csp_live_sweep(std::vector<AlVal> af, AlMap li, int64_t i);
[[nodiscard]] AlMap xav_a64_csp_live_entry(std::vector<AlVal> af, auto li, int64_t bid);
[[nodiscard]] AlMap xav_a64_csp_live_term(std::vector<AlVal> af, auto li, int64_t bid);
[[nodiscard]] std::vector<AlVal> xav_a64_csp_term_uses(std::vector<AlVal> af, auto li, std::vector<AlVal> term);
[[nodiscard]] std::vector<AlVal> xav_a64_csp_edge_uses(auto as, std::vector<AlVal> ps, AlMap lv, bool all_p, std::vector<AlVal> acc);
[[nodiscard]] std::vector<AlVal> xav_a64_csp_msub(std::vector<AlVal> xs, std::vector<AlVal> ys);
[[nodiscard]] std::vector<AlVal> xav_a64_csp_del1(std::vector<AlVal> xs, auto y);
[[nodiscard]] AlMap xav_a64_csp_li_at(auto li, int64_t i);
[[nodiscard]] AlMap xav_a64_csp_live_out(std::vector<AlVal> af, auto li, int64_t bid);
[[nodiscard]] AlMap xav_a64_csp_live_back(std::vector<AlVal> iv, int64_t k, int64_t stop, AlMap live);
[[nodiscard]] std::vector<AlVal> xav_a64_csp_live_across_ins(std::vector<AlVal> af, std::vector<AlVal> li, int64_t bid, int64_t idx);
[[nodiscard]] bool xav_a64_csp_pure_nogc_p(AlVal cls);
[[nodiscard]] int64_t xav_a64_csp_eff_mask(AlVal xs, int64_t acc);
[[nodiscard]] bool xav_a64_csp_fxk_p(auto x, AlMap gcs);
[[nodiscard]] bool xav_a64_csp_gc_safe_p(auto x, AlMap gcs);
[[nodiscard]] std::vector<AlVal> xav_a64_csp_tnames(auto x);
[[nodiscard]] AlVal xav_a64_csp_tmk(auto kind, std::vector<AlVal> ns);
[[nodiscard]] std::vector<AlVal> xav_a64_csp_sins(std::vector<AlVal> xs, auto nm);
[[nodiscard]] bool xav_a64_csp_str_lt(std::string a, std::string b, int64_t i);
[[nodiscard]] std::vector<AlVal> xav_a64_csp_tinter(std::vector<AlVal> a, std::vector<AlVal> b);
[[nodiscard]] std::vector<AlVal> xav_a64_csp_st_fill(int64_t r, std::vector<AlVal> tail, std::function<AlVal(int64_t)> f);
[[nodiscard]] std::vector<AlVal> xav_a64_csp_st_regs(int64_t r, std::function<AlVal(int64_t)> f, std::vector<AlVal> acc);
[[nodiscard]] std::vector<AlVal> xav_a64_csp_reg_join(std::vector<AlVal> a, std::vector<AlVal> b, int64_t r, std::vector<AlVal> acc, AlMap gcs);
[[nodiscard]] bool xav_a64_csp_reg_eq_p(std::vector<AlVal> a, std::vector<AlVal> b, int64_t r);
[[nodiscard]] AlVal xav_a64_csp_ren_tok(auto x, AlMap gm, AlMap tm, AlMap tos, AlMap gcs);
[[nodiscard]] AlVal xav_a64_csp_tok_add(auto x, auto nm);
[[nodiscard]] std::vector<AlVal> xav_a64_csp_st_map_regs(std::vector<AlVal> st, int64_t r, std::function<AlVal(AlVal)> f);
[[nodiscard]] bool xav_a64_csp_mask_frame_p(std::vector<AlVal> st, int64_t m, int64_t r);
[[nodiscard]] std::vector<AlVal> xav_a64_csp_fresh_loop(std::vector<AlVal> st, int64_t m, int64_t r, int64_t lim, int64_t base, auto x);
[[nodiscard]] AlMap xav_a64_csp_fm_del(AlMap m, int64_t k, int64_t hi);
[[nodiscard]] std::vector<AlVal> xav_a64_csp_fresh_words(int64_t lo, int64_t hi, auto fr);
[[nodiscard]] std::vector<AlVal> xav_a64_csp_clob_range(std::vector<AlVal> st, int64_t r, int64_t e, int64_t keep, int64_t j);
[[nodiscard]] std::vector<AlVal> xav_a64_csp_stale(std::vector<AlVal> st, AlMap vt, int64_t nn, AlMap raw);
[[nodiscard]] std::vector<AlVal> xav_a64_csp_stale_regs(std::vector<AlVal> st, AlMap vt, int64_t r, int64_t e, AlMap raw);
[[nodiscard]] std::vector<AlVal> xav_a64_csp_kill(std::vector<AlVal> st, auto nm, AlMap gcs);
[[nodiscard]] std::vector<AlVal> xav_a64_csp_kill_if(std::vector<AlVal> st, auto nm, auto kill_p, AlMap gcs);
[[nodiscard]] std::vector<AlVal> xav_a64_csp_subst_tok(std::vector<AlVal> st, auto from, auto to);
[[nodiscard]] AlVal xav_a64_csp_copy_src(std::vector<AlVal> st, std::vector<AlVal> ins, int64_t sl);
[[nodiscard]] bool xav_a64_gc_rt_fix_ret_p(std::string tgt);
[[nodiscard]] XaiIntIntMap xav_a64_bcs_del_caller(XaiIntIntMap m, int64_t r);
[[nodiscard]] XaiIntIntMap xav_a64_bcs_del_mask(XaiIntIntMap m, int64_t wm, int64_t r);
[[nodiscard]] bool xav_a64_sa_bc_str_read_p(std::vector<AlVal> imap, int64_t idx, int64_t base, int64_t didx, int64_t w);
[[nodiscard]] bool xav_a64_gc_bm0_fix_p(int64_t immr, int64_t imms);

/// Symbol or string name of evidence head `x` ("" for anything else).
// local
[[nodiscard]] std::string xav_a64_csp_head(AlVal x) {
  if (al_is_pair(x)) {
    const auto h = al_head(x);
    if (al_is_sym(h) || al_is_str(h)) {
      return al_str(h);
    } else {
      return "";
    }
  } else {
    return "";
  }
}

/// Name of an atom (symbol or string), else "".
// local
[[nodiscard]] std::string xav_a64_csp_atom(AlVal x) {
  if (al_is_sym(x) || al_is_str(x)) {
    return al_str(x);
  } else {
    return "";
  }
}

/// The unique `(csp-v1 ...)` section of evidence sections `secs`, or a diagnostic string (unknown or duplicate section).
// local
[[nodiscard]] AlVal xav_a64_csp_find_sec(AlVal secs, AlVal found) {
  if (al_is_null(secs)) {
    if (al_is_null(found)) {
      return "evidence lacks its (csp-v1 ...) section";
    } else {
      return found;
    }
  } else if (!al_is_pair(secs)) {
    return "malformed evidence section list";
  } else if (al_equal(xav_a64_csp_head(al_head(secs)), "csp-v1")) {
    if (al_is_null(found)) {
      return xav_a64_csp_find_sec(al_tail(secs), al_head(secs));
    } else {
      return "duplicate (csp-v1 ...) evidence section";
    }
  } else if (al_truthy([&]() -> AlVal {
    const auto h = xav_a64_csp_head(al_head(secs));
    return (al_equal(h, "tier2-v1") || al_equal(h, "air-fn") || al_equal(h, "rodata"));
  }())) {
    return xav_a64_csp_find_sec(al_tail(secs), found);
  } else {
    return al_cat("unknown evidence section: ", xav_a64_csp_head(al_head(secs)));
  }
}

/// Canonical path name of an imap / def / origin path form: "main", "fast", "slow", "rt-cold", "dup" (`(dup K)`, the
/// K-th duplicate of an instruction's hot code a pass copied, K >= 1) or "pro" (`(pro)`, a shrink-wrapped frame push
/// between a prefix and the body), else "".
// local
[[nodiscard]] std::string xav_a64_csp_path(AlVal p) {
  const auto s = al_if(al_is_pair(p), [&]() { return xav_a64_csp_head(p); }, [&]() { return xav_a64_csp_atom(p); });
  if (al_is_pair(p) &&
    al_equal(s, "rt-cold") &&
    (xav_list_len(p) == int64_t{2}) &&
    al_truthy(fixnump(al_nth(int64_t{1}, p)))) {
    return "rt-cold";
  } else if (al_is_pair(p) &&
    al_equal(s, "dup") &&
    (xav_list_len(p) == int64_t{2}) &&
    al_truthy(fixnump(al_nth(int64_t{1}, p))) &&
    (al_nth(int64_t{1}, p) >= int64_t{1})) {
    return "dup";
  } else if (al_is_pair(p) && al_equal(s, "pro") && al_is_null(al_tail(p))) {
    return "pro";
  } else if (al_is_pair(p)) {
    return "";
  } else if (al_equal(s, "main") || al_equal(s, "fast") || al_equal(s, "slow")) {
    return s;
  } else {
    return "";
  }
}

/// Diagnostic for a malformed `(BLK IDX PATH START END)` imap entry list, or nil.
// local
[[nodiscard]] std::optional<std::string> xav_a64_csp_imap_shape_err(AlVal es) {
  if (al_is_null(es)) {
    return std::nullopt;
  } else if (!al_is_pair(es)) {
    return "malformed (imap ...) section";
  } else if (al_truthy([&]() -> AlVal {
    const auto e = al_head(es);
    return (!(al_is_pair(e) &&
      (xav_list_len(e) == int64_t{5}) &&
      al_truthy(fixnump(al_nth(int64_t{0}, e))) &&
      al_truthy(fixnump(al_nth(int64_t{1}, e))) &&
      (!(al_equal(xav_a64_csp_path(al_nth(int64_t{2}, e)), ""))) &&
      al_truthy(fixnump(al_nth(int64_t{3}, e))) &&
      al_truthy(fixnump(al_nth(int64_t{4}, e)))));
  }())) {
    return al_cat("malformed imap range: ", al_str(al_head(es)));
  } else {
    return xav_a64_csp_imap_shape_err(al_tail(es));
  }
}

/// True when `as` is a non-empty list of `(PATH MACH-IDX RES-POS)` anchors.
// local
[[nodiscard]] bool xav_a64_csp_anchors_p(AlVal as) {
  return (al_is_pair(as) &&
    al_truthy(xav_list_fold(
      [=](bool ok, auto a) -> bool {
        return (ok &&
          al_is_pair(a) &&
          (((xav_list_len(a) == int64_t{3}) &&
              (!(al_equal(xav_a64_csp_path(al_nth(int64_t{0}, a)), "")))) ||
            ((xav_list_len(a) == int64_t{4}) &&
              xav_a64_csp_dup_anchor_p(a) &&
              al_is_str(al_nth(int64_t{3}, a)))) &&
          al_truthy(fixnump(al_nth(int64_t{1}, a))) &&
          al_truthy(fixnump(al_nth(int64_t{2}, a))));
      },
      true,
      as
    )));
}

/// True for a duplicate-range anchor `(dup J POS LOC)` (the value computed again by a copy of its position's code, in
/// register LOC of its own).
// local
[[nodiscard]] bool xav_a64_csp_dup_anchor_p(AlVal a) {
  return (al_is_pair(a) &&
    (xav_list_len(a) == int64_t{4}) &&
    al_equal(xav_a64_csp_atom(al_nth(int64_t{0}, a)), "dup"));
}

/// Location of anchor `a` of a def record of location `loc`: its own for a duplicate-range anchor.
// local
[[nodiscard]] std::string xav_a64_csp_anchor_loc(std::vector<AlVal> a, std::string loc) {
  if (xav_a64_csp_dup_anchor_p(a)) {
    return al_nth(int64_t{3}, a);
  } else {
    return loc;
  }
}

/// Diagnostic for a malformed `(VID ((PATH J RES) | (dup J RES LOC) ...) LOC)` def list, or nil.
// local
[[nodiscard]] std::optional<std::string> xav_a64_csp_def_shape_err(AlVal ds) {
  if (al_is_null(ds)) {
    return std::nullopt;
  } else if (!al_is_pair(ds)) {
    return "malformed (def ...) section";
  } else if (al_truthy([&]() -> AlVal {
    const auto d = al_head(ds);
    return (!(al_is_pair(d) &&
      (xav_list_len(d) == int64_t{3}) &&
      al_is_str(al_nth(int64_t{0}, d)) &&
      xav_a64_csp_anchors_p(al_nth(int64_t{1}, d)) &&
      al_is_str(al_nth(int64_t{2}, d))));
  }())) {
    return al_cat("malformed def record: ", al_str(al_head(ds)));
  } else {
    return xav_a64_csp_def_shape_err(al_tail(ds));
  }
}

/// Diagnostic for a malformed `(IDX ORIGIN SP)` call record list, or nil.
// local
[[nodiscard]] std::optional<std::string> xav_a64_csp_calls_shape_err(AlVal recs) {
  if (al_is_null(recs)) {
    return std::nullopt;
  } else if (!al_is_pair(recs)) {
    return "malformed (calls ...) section";
  } else if (al_truthy([&]() -> AlVal {
    const auto r = al_head(recs);
    return (!(al_is_pair(r) &&
      (xav_list_len(r) == int64_t{3}) &&
      al_truthy(fixnump(al_nth(int64_t{0}, r))) &&
      al_is_pair(al_nth(int64_t{1}, r)) &&
      al_truthy(fixnump(al_nth(int64_t{2}, r)))));
  }())) {
    return al_cat("malformed call record: ", al_str(al_head(recs)));
  } else {
    return xav_a64_csp_calls_shape_err(al_tail(recs));
  }
}

/// Diagnostic for a malformed `(site IDX (plan (REG CLASS OFF) ...))` record list, or nil (an empty plan is legal: a
/// converted call with nothing live in caller-saved registers).
// local
[[nodiscard]] std::optional<std::string> xav_a64_csp_sites_shape_err(AlVal sites) {
  if (al_is_null(sites)) {
    return std::nullopt;
  } else if (!al_is_pair(sites)) {
    return "malformed site list";
  } else if (al_truthy([&]() -> AlVal {
    const auto s = al_head(sites);
    return (!(al_equal(xav_a64_csp_head(s), "site") &&
      (xav_list_len(s) == int64_t{3}) &&
      al_truthy(fixnump(al_nth(int64_t{1}, s))) &&
      al_equal(xav_a64_csp_head(al_nth(int64_t{2}, s)), "plan") &&
      xav_a64_csp_plan_shape_p(al_tail(al_nth(int64_t{2}, s)))));
  }())) {
    return al_cat("malformed site record: ", al_str(al_head(sites)));
  } else {
    return xav_a64_csp_sites_shape_err(al_tail(sites));
  }
}

/// True when every plan entry is `("xN"|"dN" val|raw|fp OFF)`.
// local
[[nodiscard]] bool xav_a64_csp_plan_shape_p(AlVal ents) {
  if (al_is_null(ents)) {
    return true;
  } else if (!al_is_pair(ents)) {
    return false;
  } else if (al_truthy([&]() -> AlVal {
    const auto e = al_head(ents);
    return al_and(
      al_is_pair(e),
      [&]() -> AlVal {
        return al_and(
          (xav_list_len(e) == int64_t{3}),
          [&]() -> AlVal {
            return al_and(
              al_is_str(al_nth(int64_t{0}, e)),
              [&]() -> AlVal {
                return al_and(
                  fixnump(al_nth(int64_t{2}, e)),
                  [&]() -> AlVal {
                    return [&]() -> AlVal {
                      const auto c = xav_a64_csp_atom(al_nth(int64_t{1}, e));
                      return (al_equal(c, "val") || al_equal(c, "raw") || al_equal(c, "fp"));
                    }();
                  }
                );
              }
            );
          }
        );
      }
    );
  }())) {
    return xav_a64_csp_plan_shape_p(al_tail(ents));
  } else {
    return false;
  }
}

/// `xs` without its first `k` elements.
// local
[[nodiscard]] AlVal xav_a64_csp_drop(AlVal xs, int64_t k) {
  if ((k <= int64_t{0}) || (!al_is_pair(xs))) {
    return xs;
  } else {
    return xav_a64_csp_drop(al_tail(xs), al_fx_sub(k, int64_t{1}));
  }
}

/// True for an instruction that ends a straight-line run: a label, branch, call, return or trap.
// local
[[nodiscard]] bool xav_a64_csp_cut_p(std::vector<AlVal> ins) {
  const auto xar_case_k = al_head(ins);
  if (al_equal(xar_case_k, al_sym("lbl")) || al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("b-far")) || al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("bcond-far")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbz-far")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("cbnz-far")) || al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbz-far")) || al_equal(xar_case_k, al_sym("tbnz")) || al_equal(xar_case_k, al_sym("tbnz-far")) || al_equal(xar_case_k, al_sym("ret")) || al_equal(xar_case_k, al_sym("br")) || al_equal(xar_case_k, al_sym("bl")) || al_equal(xar_case_k, al_sym("blr")) || al_equal(xar_case_k, al_sym("brk"))) {
    return true;
  } else {
    return false;
  }
}

/// True for a branch or return that ends a machine basic block (calls do not).
// local
[[nodiscard]] bool xav_a64_csp_br_p(std::vector<AlVal> ins) {
  const auto xar_case_k = al_head(ins);
  if (al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("b-far")) || al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("bcond-far")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbz-far")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("cbnz-far")) || al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbz-far")) || al_equal(xar_case_k, al_sym("tbnz")) || al_equal(xar_case_k, al_sym("tbnz-far")) || al_equal(xar_case_k, al_sym("ret")) || al_equal(xar_case_k, al_sym("br")) || al_equal(xar_case_k, al_sym("brk"))) {
    return true;
  } else {
    return false;
  }
}

/// True for an unconditional transfer (no fallthrough successor).
// local
[[nodiscard]] bool xav_a64_csp_uncond_p(std::vector<AlVal> ins) {
  const auto xar_case_k = al_head(ins);
  if (al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("b-far")) || al_equal(xar_case_k, al_sym("ret")) || al_equal(xar_case_k, al_sym("br")) || al_equal(xar_case_k, al_sym("brk"))) {
    return true;
  } else {
    return false;
  }
}

/// Branch target label of `ins` (the last label-like operand of a branch), or nil.
// local
[[nodiscard]] AlVal xav_a64_csp_br_tgt(std::vector<AlVal> ins) {
  const auto xar_case_k = al_head(ins);
  if (al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("b-far"))) {
    return xav_i1(ins);
  } else if (al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("bcond-far")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbz-far")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("cbnz-far"))) {
    return xav_i2(ins);
  } else if (al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbz-far")) || al_equal(xar_case_k, al_sym("tbnz")) || al_equal(xar_case_k, al_sym("tbnz-far"))) {
    return xav_i3(ins);
  } else {
    return nullptr;
  }
}

/// Verifier noreturn routine set (`bl` of one is followed by `brk #0`): every `rt_err_*` except returning `rt_err_i64_msg`,
/// plus the bounds, divide, stack, fuel, capability and out-of-memory traps.
[[nodiscard]] bool xav_a64_csp_noreturn_p(AlVal lbl) {
  return (al_is_str(lbl) &&
    (!(al_equal(lbl, "rt_err_i64_msg"))) &&
    (al_truthy(xav_str_starts_with_p(lbl, "rt_err_")) ||
      al_equal(lbl, "rt_prim_oob") ||
      al_equal(lbl, "rt_prim_oob_val") ||
      al_equal(lbl, "rt_div_zero") ||
      al_equal(lbl, "rt_sb_stack_err") ||
      al_equal(lbl, "rt_sandbox_fuel_err") ||
      al_equal(lbl, "rt_sb_cap_err") ||
      al_equal(lbl, "rt_gc_oom") ||
      al_equal(lbl, "rt_fatal_str")));
}

/// GPR read mask of `ins`: value sources plus the base (and index) register of every memory access.
// local
[[nodiscard]] int64_t xav_a64_csp_gpr_reads(std::vector<AlVal> ins) {
  const auto base = [&]() -> AlVal {
    const auto xar_case_k = al_head(ins);
    if (al_equal(xar_case_k, al_sym("ldur-x")) || al_equal(xar_case_k, al_sym("ldr-x")) || al_equal(xar_case_k, al_sym("ldur-w")) || al_equal(xar_case_k, al_sym("ldr-w")) || al_equal(xar_case_k, al_sym("ldur-h")) || al_equal(xar_case_k, al_sym("ldr-h")) || al_equal(xar_case_k, al_sym("ldur-b")) || al_equal(xar_case_k, al_sym("ldr-b")) || al_equal(xar_case_k, al_sym("ldursw-x")) || al_equal(xar_case_k, al_sym("ldrsw-x")) || al_equal(xar_case_k, al_sym("ldursh-x")) || al_equal(xar_case_k, al_sym("ldrsh-x")) || al_equal(xar_case_k, al_sym("ldursb-x")) || al_equal(xar_case_k, al_sym("ldrsb-x")) || al_equal(xar_case_k, al_sym("ldur-d")) || al_equal(xar_case_k, al_sym("ldr-d")) || al_equal(xar_case_k, al_sym("ldur-s")) || al_equal(xar_case_k, al_sym("ldr-s")) || al_equal(xar_case_k, al_sym("ldur-q")) || al_equal(xar_case_k, al_sym("ldr-q")) || al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("stur-w")) || al_equal(xar_case_k, al_sym("str-w")) || al_equal(xar_case_k, al_sym("stur-h")) || al_equal(xar_case_k, al_sym("str-h")) || al_equal(xar_case_k, al_sym("stur-b")) || al_equal(xar_case_k, al_sym("str-b")) || al_equal(xar_case_k, al_sym("stur-d")) || al_equal(xar_case_k, al_sym("str-d")) || al_equal(xar_case_k, al_sym("stur-s")) || al_equal(xar_case_k, al_sym("str-s")) || al_equal(xar_case_k, al_sym("stur-q")) || al_equal(xar_case_k, al_sym("str-q")) || al_equal(xar_case_k, al_sym("ldr-rx")) || al_equal(xar_case_k, al_sym("ldr-rd")) || al_equal(xar_case_k, al_sym("str-rx")) || al_equal(xar_case_k, al_sym("str-rd")) || al_equal(xar_case_k, al_sym("ldar-x")) || al_equal(xar_case_k, al_sym("ldar-w")) || al_equal(xar_case_k, al_sym("ldaxr-x")) || al_equal(xar_case_k, al_sym("ldaxr-w"))) {
      return xav_i2(ins);
    } else if (al_equal(xar_case_k, al_sym("ldp-off")) || al_equal(xar_case_k, al_sym("ldp-d-off")) || al_equal(xar_case_k, al_sym("ldp-q-off")) || al_equal(xar_case_k, al_sym("stp-off")) || al_equal(xar_case_k, al_sym("stp-d-off")) || al_equal(xar_case_k, al_sym("stp-q-off")) || al_equal(xar_case_k, al_sym("ldp-post")) || al_equal(xar_case_k, al_sym("stp-pre"))) {
      return xav_i3(ins);
    } else {
      return int64_t{-1};
    }
  }();
  const auto dyn = xav_a64_dyn_index(ins);
  return ((xav_a64_gpr_val_read_mask(ins) | al_if((al_truthy(fixnump(base)) && (base >= int64_t{0}) && (base < int64_t{31})), [&]() { return xav_bit(base); }, [&]() { return int64_t{0}; })) | [&]() -> AlVal {
    if (al_truthy(fixnump(dyn)) &&
      (dyn >= int64_t{0}) &&
      (dyn < int64_t{31}) &&
      (!(al_equal(dyn, base)))) {
      return xav_bit(dyn);
    } else {
      return int64_t{0};
    }
  }());
}

/// FP/SIMD read mask of `ins`: compute sources plus the stored registers of FP and Q stores.
// local
[[nodiscard]] int64_t xav_a64_csp_fp_reads(std::vector<AlVal> ins) {
  const auto xar_case_k = al_head(ins);
  if (al_equal(xar_case_k, al_sym("stur-d")) || al_equal(xar_case_k, al_sym("str-d")) || al_equal(xar_case_k, al_sym("stur-s")) || al_equal(xar_case_k, al_sym("str-s")) || al_equal(xar_case_k, al_sym("stur-q")) || al_equal(xar_case_k, al_sym("str-q")) || al_equal(xar_case_k, al_sym("str-rd"))) {
    return xav_a64_vbit(xav_i1(ins));
  } else if (al_equal(xar_case_k, al_sym("stp-d-off")) || al_equal(xar_case_k, al_sym("stp-q-off"))) {
    return (xav_a64_vbit(xav_i1(ins)) | xav_a64_vbit(xav_i2(ins)));
  } else {
    return xav_a64_fp_src_mask(ins);
  }
}

/// `(base . (lo . hi))` of a store to `[base + off]` (single, pair, partial or FP), or nil.
// local
[[nodiscard]] AlVal xav_a64_csp_store_span(std::vector<AlVal> ins) {
  const auto [is_st, base, lo, hi] = xav_a64_store_span(ins);
  if (al_truthy(is_st) && (!(al_eq(al_head(ins), al_sym("stp-pre"))))) {
    return al_cons(base, al_cons(lo, hi));
  } else {
    return nullptr;
  }
}

/// `(base . (lo . width))` of an immediate-offset load (single or pair), or nil.
// local
[[nodiscard]] AlVal xav_a64_csp_load_span(std::vector<AlVal> ins) {
  const auto op = al_head(ins);
  const auto w = xav_a64_load_width(op);
  const auto pair_p = al_member(op, sexp(al_sym("ldp-off"), al_sym("ldp-d-off"), al_sym("ldp-q-off")));
  if ((w == int64_t{0}) ||
    al_eq(op, al_sym("ldp-post")) ||
    (xav_a64_dyn_index(ins) >= int64_t{0})) {
    return nullptr;
  } else {
    return al_cons(al_if(al_truthy(pair_p), [&]() { return xav_i3(ins); }, [&]() { return xav_i2(ins); }), al_cons(xav_a64_load_off(ins), w));
  }
}

/// True when op stores a full 8-byte X register word (single or pair).
// local
[[nodiscard]] bool xav_a64_csp_xstore_p(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("stp-off"))) {
    return true;
  } else {
    return false;
  }
}

/// Constant held by GPR `r` at index `k` from a `movz`/`movk` chain in v[i, k), or -1 when unknown (xzr counts as 0).
// local
[[nodiscard]] int64_t xav_a64_csp_const(std::vector<AlVal> v, int64_t i, int64_t k, int64_t r, int64_t acc) {
  if (r == int64_t{31}) {
    return int64_t{0};
  } else if (i >= k) {
    return acc;
  } else {
    const auto ins = al_at(v, i);
    return xav_a64_csp_const(
      v,
      al_fx_add(i, int64_t{1}),
      k,
      r,
      [&]() -> AlVal {
        if (al_eq(al_head(ins), al_sym("movz")) && al_equal(xav_i1(ins), r)) {
          return al_shl(xav_i2(ins), al_fx_mul(int64_t{16}, xav_i3(ins)));
        } else if (al_eq(al_head(ins), al_sym("movk")) && al_equal(xav_i1(ins), r) && (acc >= int64_t{0})) {
          return (al_fx_sub(acc, (acc & al_shl(int64_t{65535}, al_fx_mul(int64_t{16}, xav_i3(ins))))) | al_shl(xav_i2(ins), al_fx_mul(int64_t{16}, xav_i3(ins))));
        } else if (!((xav_a64_gpr_write_mask(ins) & xav_bit(r)) == int64_t{0})) {
          return int64_t{-1};
        } else {
          return acc;
        }
      }()
    );
  }
}

/// First index of the frame push `(stp-pre 29 30 31 -2)` in v[i, n), or -1.
// local
[[nodiscard]] int64_t xav_a64_csp_push(std::vector<AlVal> v, int64_t i, int64_t n) {
  if (i >= n) {
    return int64_t{-1};
  } else if (al_equal(al_at(v, i), sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}))) {
    return i;
  } else {
    return xav_a64_csp_push(v, al_fx_add(i, int64_t{1}), n);
  }
}

/// Association lookup of `k` in alist `xs`, or nil.
// local
[[nodiscard]] AlVal xav_a64_csp_alist(AlVal k, AlVal xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_equal(al_head(al_head(xs)), k)) {
    return al_head(xs);
  } else {
    return xav_a64_csp_alist(k, al_tail(xs));
  }
}

/// `xb` without register `r` when the write mask `wm` (-1: unconditionally) covers it.
// local
[[nodiscard]] AlVal xav_a64_csp_xb_drop(int64_t r, AlVal xb, int64_t wm) {
  if ((wm & xav_bit(r)) == int64_t{0}) {
    return xb;
  } else {
    return xav_list_fold(
      [=](AlVal acc, auto e) -> AlVal {
        if (al_equal(al_head(e), r)) {
          return acc;
        } else {
          return al_append(acc, al_list(e));
        }
      },
      nullptr,
      xb
    );
  }
}

/// Straight-line x29-relative address registers `xb` (`(reg . off)`, `off` nil when x29-derived with an unknown
/// offset) after `ins`, over every GPR: moves, `add`/`sub` immediates (`i12` forms shifted by 12) and register adds of
/// a known `movz` constant (`kb`: constant registers) keep exact offsets; any other write of an x29-derived source makes
/// the destination unknown; other writes drop the register.
// local
[[nodiscard]] AlVal xav_a64_csp_xb_step(std::vector<AlVal> ins, AlVal xb, AlVal kb) {
  const auto op = al_head(ins);
  const auto wm = xav_a64_gpr_write_mask(ins);
  const auto d = xav_i1(ins);
  const auto src = xav_a64_gpr_val_read_mask(ins);
  const auto b2 = xav_a64_csp_fb(xav_i2(ins), xb);
  const auto b3 = xav_a64_csp_fb(xav_i3(ins), xb);
  const auto sub_p = al_member(op, sexp(al_sym("sub-i"), al_sym("sub-i12"), al_sym("sub-r")));
  const auto off = [&]() -> AlVal {
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("mov-rr"))) {
      return b2;
    } else if (al_equal(xar_case_k, al_sym("add-i")) || al_equal(xar_case_k, al_sym("sub-i")) || al_equal(xar_case_k, al_sym("add-i12")) || al_equal(xar_case_k, al_sym("sub-i12"))) {
      if (al_truthy(fixnump(b2))) {
        const auto k = al_if(al_truthy(al_member(op, sexp(al_sym("add-i12"), al_sym("sub-i12")))), [&]() { return al_fx_mul(xav_i3(ins), int64_t{4096}); }, [&]() { return xav_i3(ins); });
        if (al_truthy(sub_p)) {
          return al_fx_sub(b2, k);
        } else {
          return al_fx_add(b2, k);
        }
      } else {
        return b2;
      }
    } else if (al_equal(xar_case_k, al_sym("add-r")) || al_equal(xar_case_k, al_sym("sub-r"))) {
      const auto c3 = xav_a64_csp_alist(xav_i3(ins), kb);
      if (al_truthy(fixnump(b2)) && al_is_pair(c3)) {
        if (al_truthy(sub_p)) {
          return al_fx_sub(b2, al_tail(c3));
        } else {
          return al_fx_add(b2, al_tail(c3));
        }
      } else if ((!al_is_null(b2)) || (!al_is_null(b3))) {
        return al_sym("unk");
      } else {
        return nullptr;
      }
    } else {
      if (xav_a64_csp_any_fb_p(src, xb)) {
        return al_sym("unk");
      } else {
        return nullptr;
      }
    }
  }();
  if (al_eq(op, al_sym("bl")) || al_eq(op, al_sym("blr"))) {
    return xav_a64_csp_xb_drop_mask(xb, wm);
  } else if ((wm == int64_t{0}) || (!al_truthy(fixnump(d))) || (d >= int64_t{31})) {
    return xb;
  } else if (al_is_null(off)) {
    return xav_a64_csp_xb_drop(d, xb, int64_t{-1});
  } else {
    return al_cons(al_cons(d, al_if(al_eq(off, al_sym("unk")), [&]() { return nullptr; }, [&]() { return off; })), xav_a64_csp_xb_drop(d, xb, int64_t{-1}));
  }
}

/// x29 offset of address register `r` under `xb`: 0 for x29 itself, the recorded offset, `unk` for an x29-derived
/// register of unknown offset, else nil.
// local
[[nodiscard]] AlVal xav_a64_csp_fb(AlVal r, AlVal xb) {
  if (al_equal(r, int64_t{29})) {
    return int64_t{0};
  } else if (!al_truthy(fixnump(r))) {
    return nullptr;
  } else if (al_is_pair(xav_a64_csp_alist(r, xb))) {
    const auto o = al_tail(xav_a64_csp_alist(r, xb));
    if (al_is_null(o)) {
      return al_sym("unk");
    } else {
      return o;
    }
  } else {
    return nullptr;
  }
}

/// True when a register of read mask `m` is x29 or x29-derived under `xb`.
// local
[[nodiscard]] bool xav_a64_csp_any_fb_p(int64_t m, AlVal xb) {
  return ((!((m & xav_bit(int64_t{29})) == int64_t{0})) ||
    al_truthy(xav_list_fold(
      [=](bool acc, auto e) -> bool {
        return (acc || (!((m & xav_bit(al_head(e))) == int64_t{0})));
      },
      nullptr,
      xb
    )));
}

/// `xb` without the registers of write mask `wm`.
// local
[[nodiscard]] AlVal xav_a64_csp_xb_drop_mask(AlVal xb, int64_t wm) {
  return xav_list_fold(
    [=](AlVal acc, auto e) -> AlVal {
      if ((wm & xav_bit(al_head(e))) == int64_t{0}) {
        return al_append(acc, al_list(e));
      } else {
        return acc;
      }
    },
    nullptr,
    xb
  );
}

/// Constant registers `kb` (`(reg . value)`) after `ins`: `movz` defines, `movk` updates, any other write drops.
// local
[[nodiscard]] AlVal xav_a64_csp_kb_step(std::vector<AlVal> ins, AlVal kb) {
  const auto op = al_head(ins);
  const auto d = xav_i1(ins);
  const auto wm = xav_a64_gpr_write_mask(ins);
  const auto old = al_if(al_truthy(fixnump(d)), [&]() { return xav_a64_csp_alist(d, kb); }, [&]() { return nullptr; });
  const auto kb1 = xav_a64_csp_xb_drop_mask(kb, wm);
  if (al_eq(op, al_sym("movz"))) {
    return al_cons(al_cons(d, al_shl(xav_i2(ins), al_fx_mul(int64_t{16}, xav_i3(ins)))), kb1);
  } else if (al_eq(op, al_sym("movk")) && al_is_pair(old)) {
    const auto acc = al_tail(old);
    return al_cons(al_cons(d, (al_fx_sub(acc, (acc & al_shl(int64_t{65535}, al_fx_mul(int64_t{16}, xav_i3(ins))))) | al_shl(xav_i2(ins), al_fx_mul(int64_t{16}, xav_i3(ins))))), kb1);
  } else {
    return kb1;
  }
}

/// `(lo . hi)` x29-relative byte span of store `ins` under the address registers `xb`, `unk` for a store through an
/// x29-derived register of unknown offset, or nil for a non-frame store.
// local
[[nodiscard]] AlVal xav_a64_csp_fspan(std::vector<AlVal> ins, AlVal xb) {
  const auto sp = xav_a64_csp_store_span(ins);
  const auto adj = al_if(al_is_pair(sp), [&]() { return xav_a64_csp_fb(al_head(sp), xb); }, [&]() { return nullptr; });
  if (al_is_null(adj)) {
    return nullptr;
  } else if (al_eq(adj, al_sym("unk"))) {
    return al_sym("unk");
  } else {
    return al_cons(al_fx_add(adj, al_head(al_tail(sp))), al_fx_add(adj, al_tail(al_tail(sp))));
  }
}

/// True when vector register `r` holds a nil vector at `j`: its last write in v(p, j] is `v-dup-gpr` of a GPR holding 7.
// local
[[nodiscard]] bool xav_a64_csp_vnil_p(std::vector<AlVal> v, int64_t p, int64_t j, AlVal r) {
  if (j <= p) {
    return false;
  } else if (!((xav_a64_fp_dest_mask(al_at(v, j)) & xav_a64_vbit(r)) == int64_t{0})) {
    const auto ins = al_at(v, j);
    return (al_eq(al_head(ins), al_sym("v-dup-gpr")) &&
      (xav_a64_csp_const(v, al_fx_add(p, int64_t{1}), j, xav_i3(ins), int64_t{-1}) == int64_t{7}));
  } else {
    return xav_a64_csp_vnil_p(v, p, al_fx_sub(j, int64_t{1}), r);
  }
}

/// True when GPR `r` may source the prologue word at x29 offset `woff` (nil when unknown) at index `i` (push at `p`):
/// `xzr`, a callee-saved GPR `x19..x25`, or `x16`/`x17` holding nil (7), or any known constant for the header word.
/// The GC footprint words are restricted further by xav-a64-csp-pro-store-err.
// local
[[nodiscard]] bool xav_a64_csp_pro_src_ok(std::vector<AlVal> v, int64_t p, int64_t i, AlVal r, AlVal woff) {
  if (!al_truthy(fixnump(r))) {
    return false;
  } else if ((r == int64_t{31}) || ((r >= int64_t{19}) && (r <= int64_t{25}))) {
    return true;
  } else if ((r == int64_t{16}) || (r == int64_t{17})) {
    const auto c = xav_a64_csp_const(v, al_fx_add(p, int64_t{1}), i, r, int64_t{-1});
    if (al_equal(woff, int64_t{-8})) {
      return (c >= int64_t{0});
    } else {
      return (c == int64_t{7});
    }
  } else {
    return false;
  }
}

/// True for the instruction at `i` of the frame-setup sequence after the push at `p` (`xb`: x29-derived address
/// registers): frame pointer and stack adjustments, `x16`/`x17` constants and frame addresses, the nil vector, stores of
/// prologue sources (xav-a64-csp-pro-src-ok, `d8..d15`, nil vectors) and the uncounted `stp Rt, xzr, [x29, #-16]` raw
/// save with its zero count. The first other instruction ends it.
[[nodiscard]] bool xav_a64_csp_pro_p(std::vector<AlVal> v, int64_t p, int64_t i, AlVal xb) {
  const auto ins = al_at(v, i);
  const auto op = al_head(ins);
  const auto fs = xav_a64_csp_fspan(ins, xb);
  const auto w0 = al_if(al_is_pair(fs), [&]() { return al_head(fs); }, [&]() { return nullptr; });
  const auto w1 = al_if(al_is_pair(fs), [&]() { return al_fx_add(al_head(fs), int64_t{8}); }, [&]() { return nullptr; });
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("mov-rr"))) {
    return al_equal(ins, sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}));
  } else if (al_equal(xar_case_k, al_sym("sub-i")) || al_equal(xar_case_k, al_sym("sub-i12"))) {
    return ((al_equal(xav_i1(ins), int64_t{31}) && al_equal(xav_i2(ins), int64_t{31})) ||
      ((al_equal(xav_i1(ins), int64_t{16}) || al_equal(xav_i1(ins), int64_t{17})) &&
        al_equal(xav_i2(ins), int64_t{29})));
  } else if (al_equal(xar_case_k, al_sym("add-i"))) {
    return ((al_equal(xav_i1(ins), int64_t{16}) || al_equal(xav_i1(ins), int64_t{17})) &&
      al_equal(xav_i2(ins), int64_t{29}));
  } else if (al_equal(xar_case_k, al_sym("sub-ext"))) {
    return (al_equal(xav_i1(ins), int64_t{31}) && al_equal(xav_i2(ins), int64_t{31}));
  } else if (al_equal(xar_case_k, al_sym("movz")) || al_equal(xar_case_k, al_sym("movk"))) {
    return (al_equal(xav_i1(ins), int64_t{16}) || al_equal(xav_i1(ins), int64_t{17}));
  } else if (al_equal(xar_case_k, al_sym("v-dup-gpr"))) {
    return (al_equal(xav_i3(ins), int64_t{16}) || al_equal(xav_i3(ins), int64_t{17}));
  } else if (al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("str-x"))) {
    return (al_is_pair(fs) && xav_a64_csp_pro_src_ok(v, p, i, xav_i1(ins), w0));
  } else if (al_equal(xar_case_k, al_sym("stp-off"))) {
    return (al_is_pair(fs) &&
      ((al_equal(xav_i2(ins), int64_t{31}) &&
          al_equal(xav_i3(ins), int64_t{29}) &&
          al_equal(xav_i4(ins), int64_t{-2})) ||
        (xav_a64_csp_pro_src_ok(v, p, i, xav_i1(ins), w0) &&
          xav_a64_csp_pro_src_ok(v, p, i, xav_i2(ins), w1))));
  } else if (al_equal(xar_case_k, al_sym("stur-d")) || al_equal(xar_case_k, al_sym("str-d"))) {
    return (al_is_pair(fs) &&
      al_truthy(fixnump(xav_i1(ins))) &&
      (xav_i1(ins) >= int64_t{8}) &&
      (xav_i1(ins) <= int64_t{15}));
  } else if (al_equal(xar_case_k, al_sym("stp-d-off"))) {
    return (al_is_pair(fs) &&
      al_truthy(fixnump(xav_i1(ins))) &&
      (xav_i1(ins) >= int64_t{8}) &&
      (xav_i1(ins) <= int64_t{15}) &&
      al_truthy(fixnump(xav_i2(ins))) &&
      (xav_i2(ins) >= int64_t{8}) &&
      (xav_i2(ins) <= int64_t{15}));
  } else if (al_equal(xar_case_k, al_sym("stur-q")) || al_equal(xar_case_k, al_sym("str-q"))) {
    return (al_is_pair(fs) && xav_a64_csp_vnil_p(v, p, al_fx_sub(i, int64_t{1}), xav_i1(ins)));
  } else if (al_equal(xar_case_k, al_sym("stp-q-off"))) {
    return (al_is_pair(fs) &&
      xav_a64_csp_vnil_p(v, p, al_fx_sub(i, int64_t{1}), xav_i1(ins)) &&
      xav_a64_csp_vnil_p(v, p, al_fx_sub(i, int64_t{1}), xav_i2(ins)));
  } else {
    return false;
  }
}

/// First index at or after `i` outside the prologue region of the push at `p`, or n.
[[nodiscard]] int64_t xav_a64_csp_pro_end(std::vector<AlVal> v, int64_t p, int64_t i, int64_t n, AlVal xb) {
  if (i >= n) {
    return n;
  } else if (xav_a64_csp_pro_p(v, p, i, xb)) {
    return xav_a64_csp_pro_end(
      v,
      p,
      al_fx_add(i, int64_t{1}),
      n,
      xav_a64_csp_xb_step(al_at(v, i), xb, nullptr)
    );
  } else {
    return i;
  }
}

/// Index of the count-header store (span covering `[x29 - 8, x29)`) in the region v[i, e), or -1.
// local
[[nodiscard]] int64_t xav_a64_csp_hdr(std::vector<AlVal> v, int64_t i, int64_t e, AlVal xb) {
  if (i >= e) {
    return int64_t{-1};
  } else {
    const auto fs = xav_a64_csp_fspan(al_at(v, i), xb);
    if (al_is_pair(fs) && (al_head(fs) < int64_t{0}) && (al_tail(fs) > int64_t{-8})) {
      return i;
    } else {
      return xav_a64_csp_hdr(
        v,
        al_fx_add(i, int64_t{1}),
        e,
        xav_a64_csp_xb_step(al_at(v, i), xb, nullptr)
      );
    }
  }
}

/// Last index in the region v[i, e) of a store overlapping `[x29 - 8*(N+1), x29)`, at least `last`.
// local
[[nodiscard]] int64_t xav_a64_csp_last_fp_store(std::vector<AlVal> v, int64_t i, int64_t e, int64_t nn, int64_t last, AlVal xb) {
  if (i >= e) {
    return last;
  } else {
    const auto fs = xav_a64_csp_fspan(al_at(v, i), xb);
    return xav_a64_csp_last_fp_store(
      v,
      al_fx_add(i, int64_t{1}),
      e,
      nn,
      [&]() -> AlVal {
        if (al_is_pair(fs) &&
          (al_head(fs) < int64_t{0}) &&
          (al_tail(fs) > al_fx_mul(int64_t{-8}, al_fx_add(nn, int64_t{1})))) {
          return i;
        } else {
          return last;
        }
      }(),
      xav_a64_csp_xb_step(al_at(v, i), xb, nullptr)
    );
  }
}

/// Slot count written by the header store `h` of the region of the push at `p`: the constant of `Rt2` of
/// `stp Rt1, Rt2, [x29, #-16]` or of `Rt` of `stur Rt, [x29, #-8]`; 0 for any other shape.
// local
[[nodiscard]] int64_t xav_a64_csp_hdr_count(std::vector<AlVal> v, int64_t p, int64_t h) {
  const auto ins = al_at(v, h);
  if (al_eq(al_head(ins), al_sym("stp-off")) &&
    al_equal(xav_i3(ins), int64_t{29}) &&
    al_equal(xav_i4(ins), int64_t{-2})) {
    return xav_a64_csp_const(v, al_fx_add(p, int64_t{1}), h, xav_i2(ins), int64_t{-1});
  } else if (al_eq(al_head(ins), al_sym("stur-x")) &&
    al_equal(xav_i2(ins), int64_t{29}) &&
    al_equal(xav_i3(ins), int64_t{-8})) {
    return xav_a64_csp_const(v, al_fx_add(p, int64_t{1}), h, xav_i1(ins), int64_t{-1});
  } else {
    return int64_t{0};
  }
}

/// `(N . PEND)` of the first counted prologue region of v[i, n): the count its header writes and the index of its last
/// footprint store, or `(0 . -1)` when no frame-push region writes a count (frameless, uncounted, bare trap pads).
// local
[[nodiscard]] AlVal xav_a64_csp_frame_from(std::vector<AlVal> v, int64_t i, int64_t n) {
  const auto p = xav_a64_csp_push(v, i, n);
  const auto e = al_if((p < int64_t{0}), [&]() { return int64_t{-1}; }, [&]() { return xav_a64_csp_pro_end(v, p, al_fx_add(p, int64_t{1}), n, nullptr); });
  const auto h = al_if((p < int64_t{0}), [&]() { return int64_t{-1}; }, [&]() { return xav_a64_csp_hdr(v, al_fx_add(p, int64_t{1}), e, nullptr); });
  const auto nn = al_if((h < int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return xav_a64_csp_hdr_count(v, p, h); });
  if (p < int64_t{0}) {
    return al_cons(int64_t{0}, int64_t{-1});
  } else if (nn > int64_t{0}) {
    return al_cons(nn, xav_a64_csp_last_fp_store(v, al_fx_add(p, int64_t{1}), e, nn, h, nullptr));
  } else {
    return xav_a64_csp_frame_from(v, al_fx_add(p, int64_t{1}), n);
  }
}

/// `(N . PEND)` re-derived from the prologue regions of `v` (xav-a64-csp-frame-from).
[[nodiscard]] AlVal xav_a64_csp_frame(std::vector<AlVal> v) {
  return xav_a64_csp_frame_from(v, int64_t{0}, al_len(v));
}

/// Prologue-region map of `v`: a vector holding, at every index inside a frame-push region, the index of its push
/// (-1 elsewhere).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_pro_map(std::vector<AlVal> v, int64_t i, int64_t n, std::vector<AlVal> acc, int64_t p, int64_t pe) {
  if (i >= n) {
    return al_vec_from_list(al_reverse(acc));
  } else {
    const auto push_p = al_equal(al_at(v, i), sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}));
    const auto p1 = (al_truthy(push_p) ? i : p);
    const auto pe1 = [&]() -> AlVal {
      if (al_truthy(push_p)) {
        return xav_a64_csp_pro_end(v, i, al_fx_add(i, int64_t{1}), n, nullptr);
      } else if (i >= pe) {
        return int64_t{-1};
      } else {
        return pe;
      }
    }();
    return xav_a64_csp_pro_map(
      v,
      al_fx_add(i, int64_t{1}),
      n,
      al_cons(al_if(((!al_truthy(push_p)) && (pe1 >= int64_t{0}) && (i < pe1)), [&]() { return p1; }, [&]() { return int64_t{-1}; }), acc),
      p1,
      pe1
    );
  }
}

/// True when GPR `r` holds `7` at index `i` (region from `p`) or is a root register `x19..x22`.
// local
[[nodiscard]] bool xav_a64_csp_root_or_nil_p(std::vector<AlVal> v, int64_t p, int64_t i, AlVal r) {
  return (al_truthy(fixnump(r)) &&
    (((r >= int64_t{19}) && (r <= int64_t{22})) ||
      (xav_a64_csp_const(v, al_fx_add(p, int64_t{1}), i, r, int64_t{-1}) == int64_t{7})));
}

/// Diagnostic for a prologue-region store `ins` at `i` writing the count header (count `nn`, push at `p`), or nil:
/// `stp Rt1, Rt2, [x29, #-16]` with `Rt2` the count and `Rt1` nil or a root register, `stur Rt, [x29, #-8]` with the
/// count, or a zero count in an uncounted frame.
// local
[[nodiscard]] std::optional<std::string> xav_a64_csp_pro_hdr_err(std::vector<AlVal> v, int64_t p, int64_t i, int64_t nn, std::vector<AlVal> ins) {
  const auto stp_p = (al_eq(al_head(ins), al_sym("stp-off")) &&
    al_equal(xav_i3(ins), int64_t{29}) &&
    al_equal(xav_i4(ins), int64_t{-2}));
  const auto stur_p = (al_eq(al_head(ins), al_sym("stur-x")) &&
    al_equal(xav_i2(ins), int64_t{29}) &&
    al_equal(xav_i3(ins), int64_t{-8}));
  if (!(al_truthy(stp_p) || al_truthy(stur_p))) {
    return al_cat("@", al_str(i), ": count header written by a store that is no counted header shape");
  } else if (!(xav_a64_csp_hdr_count(v, p, i) == nn)) {
    return al_cat("@", al_str(i), ": prologue count header does not store the slot count ", al_str(nn));
  } else if (al_truthy(stp_p) &&
    (nn > int64_t{0}) &&
    (!(xav_a64_csp_root_or_nil_p(v, p, i, xav_i1(ins))))) {
    return al_cat("@", al_str(i), ": counted prologue stp slot 0 holds neither nil nor a root register");
  } else {
    return std::nullopt;
  }
}

/// True when the word at x29 offset `w` lies in the GC slot footprint `[x29 - 8*(N+1), x29 - 8)`.
// local
[[nodiscard]] bool xav_a64_csp_in_fp_p(int64_t w, int64_t nn) {
  return ((nn > int64_t{0}) &&
    (w < int64_t{-8}) &&
    (w >= al_fx_mul(int64_t{-8}, al_fx_add(nn, int64_t{1}))));
}

/// Diagnostic for one prologue-region store at `i` (fs its x29 span, count `nn`, push at `p`), or nil: a header store
/// must have a counted header shape (xav-a64-csp-pro-hdr-err); every GC slot word is written by an aligned 8-byte X
/// store of nil or a root register `x19..x22` (never a D register, a raw callee-saved `x23..x25` or `xzr`) or by a
/// nil Q vector.
// local
[[nodiscard]] std::optional<std::string> xav_a64_csp_pro_store_err(std::vector<AlVal> v, int64_t p, int64_t i, int64_t nn, AlVal fs) {
  const auto ins = al_at(v, i);
  const auto op = al_head(ins);
  const auto w0 = al_if(al_is_pair(fs), [&]() { return al_head(fs); }, [&]() { return int64_t{0}; });
  if (!(al_is_pair(fs) &&
    (al_head(fs) < int64_t{0}) &&
    (al_tail(fs) > al_fx_mul(int64_t{-8}, al_fx_add(nn, int64_t{1}))))) {
    return std::nullopt;
  } else if (al_tail(fs) > int64_t{-8}) {
    return xav_a64_csp_pro_hdr_err(v, p, i, nn, ins);
  } else if (!((al_fx_sub(int64_t{0}, w0) & int64_t{7}) == int64_t{0})) {
    return al_cat("@", al_str(i), ": prologue stores a misaligned word into a GC slot");
  } else if (al_truthy([&]() -> AlVal {
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("str-x"))) {
      return xav_a64_csp_pro_word_ok_p(v, p, i, nn, xav_i1(ins), w0);
    } else if (al_equal(xar_case_k, al_sym("stp-off"))) {
      return (xav_a64_csp_pro_word_ok_p(v, p, i, nn, xav_i1(ins), w0) &&
        xav_a64_csp_pro_word_ok_p(v, p, i, nn, xav_i2(ins), al_fx_add(w0, int64_t{8})));
    } else if (al_equal(xar_case_k, al_sym("stur-q")) || al_equal(xar_case_k, al_sym("str-q"))) {
      return true;
    } else if (al_equal(xar_case_k, al_sym("stp-q-off"))) {
      return true;
    } else {
      return nullptr;
    }
  }())) {
    return std::nullopt;
  } else {
    return al_cat("@", al_str(i), ": prologue ", al_str(op), " writes a raw, FP or non-root word into the GC slot footprint");
  }
}

/// True when GPR `r` may source the prologue word at x29 offset `w`: any prologue source outside the GC footprint, nil or
/// a root register `x19..x22` inside it.
// local
[[nodiscard]] bool xav_a64_csp_pro_word_ok_p(std::vector<AlVal> v, int64_t p, int64_t i, int64_t nn, AlVal r, int64_t w) {
  return ((!(xav_a64_csp_in_fp_p(w, nn))) || xav_a64_csp_root_or_nil_p(v, p, i, r));
}

/// Runtime routines the compiler lowers as non-safepoint `call.rt` (the verifier's copy of xa-be-a64-rt-nogc-p, its word
/// builtins and the portable FFI helpers).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_rt_nogc_names() {
  return std::vector<AlVal>{
    "rt_cmp",
    "rt_b_eq",
    "rt_b_lt",
    "rt_b_gt",
    "rt_b_le",
    "rt_b_ge",
    "rt_b_not",
    "rt_cmp_i",
    "rt_b_len",
    "rt_b_nth",
    "rt_b_fxor",
    "rt_b_null",
    "rt_b_vecp",
    "rt_b_mapp",
    "rt_b_pidp",
    "rt_b_f64p",
    "rt_b_fx_lt",
    "rt_b_fx_gt",
    "rt_b_fx_le",
    "rt_b_fx_ge",
    "rt_b_fx_eq",
    "rt_b_fxand",
    "rt_b_fxxor",
    "rt_b_fxshl",
    "rt_b_fxshr",
    "rt_b_pairp",
    "rt_b_equal",
    "rt_el_core",
    "rt_b_fx_add",
    "rt_b_fx_sub",
    "rt_b_fx_mul",
    "rt_b_fx_div",
    "rt_b_fx_mod",
    "rt_b_slicep",
    "rt_b_length",
    "rt_b_f64_lt",
    "rt_b_f64_gt",
    "rt_b_f64_eq",
    "rt_rem_slot",
    "rt_b_num_eq",
    "rt_f64_both",
    "rt_b_symbolp",
    "rt_b_stringp",
    "rt_b_numberp",
    "rt_b_futurep",
    "rt_b_u8_vecp",
    "rt_b_vec_len",
    "rt_b_map_len",
    "rt_slice_chk",
    "rt_b_map_has",
    "rt_b_map_get",
    "rt_f64_unbox",
    "rt_f64_from_i64_u",
    "rt_crc32c_hw",
    "rt_b_fx_sub_v",
    "rt_b_f64_vecp",
    "rt_b_i64_vecp",
    "rt_b_f32_vecp",
    "rt_b_i32_vecp",
    "rt_equal_bool",
    "rt_b_slice_eq",
    "rt_val_to_i64",
    "rt_ryu_ent_mv",
    "rt_ryu_format",
    "rt_err_u8_rng",
    "rt_err_i32_rng",
    "rt_b_functionp",
    "rt_b_slice_len",
    "rt_b_char_code",
    "rt_b_slice_ref",
    "rt_arena_enter",
    "rt_big_cmp_abs",
    "rt_b_u8_vec_len",
    "rt_b_u8_vec_ref",
    "rt_b_u8_vec_sum",
    "rt_str_range_eq",
    "rt_b_bytes_byte",
    "rt_b_unix_close",
    "rt_b_f64_vec_len",
    "rt_b_i64_vec_len",
    "rt_b_f32_vec_len",
    "rt_b_i32_vec_len",
    "rt_b_string_find",
    "rt_b_i32_vec_ref",
    "rt_b_u8_vec_find",
    "rt_b_map_get_raw",
    "rt_b_map_has_raw",
    "rt_arena_exit_mv",
    "rt_b_char_code_at",
    "rt_b_string_eq_at",
    "rt_b_bytes_u32_at",
    "rt_val_to_raw_i64",
    "rt_w1d_in_nursery",
    "rt_b_string_length",
    "rt_b_bytes_skip_ws",
    "rt_arena_unwind_to",
    "rt_b_recv_deadline",
    "rt_b_f64_vec_sum_u",
    "rt_b_f64_vec_dot_u",
    "rt_b_recv_stash_put",
    "rt_b_shm_ring_close",
    "rt_w1d_vec_writable",
    "rt_w1d_hash_seed",
    "rt_map_get_str_range",
    "rt_b_map_get_sym_raw",
    "rt_b_map_has_sym_raw",
    "rt_b_map_get_id_sub",
    "rt_b_map_get_str_sub",
    "rt_b_bytes_find_byte",
    "rt_b_recv_stash_take",
    "rt_b_shm_ring_attach",
    "rt_sha1_blocks_shani",
    "rt_sha256_blocks_shani",
    "rt_arena_unwind_to_depth",
    "rt_b_bytes_find_non_ascii",
    "rt_b_bytes_find_html_special",
    "rt_b_i64_popcnt",
    "rt_b_i64_ctz",
    "rt_b_i64_clz",
    "rt_b_bytes_u16_at",
    "rt_b_bytes_u56_at",
    "rt_b_bytes_u16be_at",
    "rt_b_bytes_u32be_at",
    "rt_b_u8_vec_u16_at",
    "rt_b_u8_vec_u32_at",
    "rt_b_u8_vec_u56_at",
    "rt_b_fxmulhi",
    "rt_b_i64_bit_raw",
    "rt_w1d_strbuf_writable",
    "rt_aead_hw_probe",
    "rt_w1d_val_to_low_u64",
    "rt_b_u64_add_carry",
    "rt_b_u64_sub_borrow",
    "rt_b_u64_eq",
    "rt_b_u64_lt",
    "rt_b_u64_le",
    "rt_b_u64_gt",
    "rt_b_u64_ge",
    "rt_aead_aes128_ecb_hw",
    "rt_aead_aes_ecb_hw",
    "rt_aead_aes128_cbcmac_hw",
    "rt_aead_aes128_ctr_hw",
    "rt_aead_aes128_gcm_hw",
    "rt_aead_aes256_gcm_hw",
    "rt_aead_chacha20_avx2",
    "rt_aead_chacha20_avx512",
    "rt_aead_aes256_gcm_siv_hw",
    "rt_argon2_fill_block_avx512",
    "rt_argon2_fill_block_avx2",
    "rt_media_hw_probe",
    "rt_crc32_ieee_hw",
    "rt_adler32_hw",
    "rt_r4_byte_op_hw",
    "rt_r4_swizzle4_hw",
    "rt_r4_deinterleave_hw",
    "rt_r4_interleave_hw",
    "rt_r4_macc_u8_hw",
    "rt_r4_resample_h_hw",
    "rt_r4_resample_v16_hw",
    "rt_b_crc32_ieee_str",
    "rt_b_crc32_ieee_u8_vec",
    "rt_b_adler32_update",
    "rt_b_adler32_combine",
    "rt_ext_bytes_len",
    "rt_ext_bytes_u8_at",
    "rt_ext_bytes_u16_at",
    "rt_ext_bytes_u32_at",
    "rt_ext_bytes_eq",
    "rt_ext_bytes_eq_str_at",
    "rt_ext_bytes_cmp_str_range",
    "rt_ext_bytes_crc32c",
    "rt_mut_bytes_len",
    "rt_mut_bytes_u8_at",
    "rt_mut_bytes_u16_at",
    "rt_mut_bytes_u32_at",
    "rt_mut_bytes_set_u8",
    "rt_mut_bytes_set_u16",
    "rt_mut_bytes_set_u32",
    "rt_mut_bytes_set_i64",
    "rt_mut_bytes_fill",
    "rt_mut_bytes_copy_from",
    "rt_mut_bytes_swizzle4",
    "rt_mut_bytes_color_conv",
    "rt_mut_bytes_png_unfilter",
    "rt_mut_bytes_yuv420_to_rgba",
    "rt_ffi_find_json_special",
    "rt_ffi_skip_json_ws",
    "rt_ffi_span_eq",
    "rt_ffi_memeq",
    "rt_ffi_copy_at",
    "rt_ffi_memcpy",
    "rt_ffi_memset",
    "rt_ffi_read_u8",
    "rt_ffi_write_u8",
    "rt_ffi_read_i64_fx",
    "rt_ffi_read_i32",
    "rt_ffi_read_u32",
    "rt_ffi_write_i32",
    "rt_ffi_write_i64",
    "rt_ffi_write_f64",
    "rt_ffi_write_f32",
    "rt_ffi_read_u32_be",
    "rt_ffi_write_u32_be",
    "rt_ffi_write_u64_be",
    "rt_ffi_f64_dot_ptr_u",
    "rt_ffi_scan_copy_json_str",
    "rt_ffi_parse_i64_to",
    "rt_ffi_parse_f64_to",
    "rt_ffi_read_leb128_to",
    "rt_ffi_read_zigzag_to",
    "rt_ffi_read_zigzag_array",
    "rt_ffi_write_leb128",
    "rt_ffi_write_zigzag",
    "rt_ffi_write_zigzag_from",
    "rt_ffi_write_zigzag_array",
    "rt_ffi_write_bytes",
    "rt_ffi_write_i64_dec",
    "rt_ffi_zc_aes128_gcm_seal",
    "rt_ffi_zc_aes128_gcm_open",
    "rt_ffi_zc_aes256_gcm_seal",
    "rt_ffi_zc_aes256_gcm_open",
    "rt_ffi_zc_chacha20_poly1305_seal",
    "rt_ffi_zc_chacha20_poly1305_open",
    "rt_ffi_zc_sha256",
    "rt_ffi_zc_hmac_sha256",
    "rt_ext_bytes_f32_dot_at_u",
    "rt_ext_bytes_f32_l2_at_u",
    "rt_r5_fdct8x8_hw",
    "rt_r5_idct8x8_hw",
    "rt_r5_png_unfilter_hw",
    "rt_r5_media_ext_hw",
    "rt_r5_inflate_hw",
    "rt_r5_color_hw",
    "rt_r5_jdec_hw",
    "rt_r5_jenc_hw",
    "rt_r5_vp8_lpf_hw",
    "rt_r5_vp8l_xform_hw",
    "rt_ffi_memcpy_raw",
  };
}

/// nogc runtime routines that are still no no-heap-regs callees (arena, variadic argv, GC metadata and the fixnum
/// helpers that may promote), the verifier's copy of xa-be-a64-rt-nhr-p's exclusions.
// local
[[nodiscard]] bool xav_a64_csp_rt_nhr_excl_p(std::string c) {
  return (al_truthy(xav_str_starts_with_p(c, "rt_arena_")) ||
    al_truthy(al_member(c, sexp(
      "rt_b_vec",
      "rt_b_add",
      "rt_b_sub",
      "rt_b_mul",
      "rt_b_list",
      "rt_b_print",
      "rt_b_apply",
      "rt_b_error",
      "rt_b_append",
      "rt_b_funcall",
      "rt_b_map_new",
      "rt_b_fx_sub_v",
      "rt_b_print_err",
      "rt_b_string_append",
      "rt_b_xa_jit_sandbox",
      "rt_b_xa_jit_sandbox_stats",
      "rt_b_xa_jit_sandbox_isolated",
      "rt_rem_slot",
      "rt_b_recv_stash_put",
      "rt_ffi_memset",
      "rt_fatal_str",
      "rt_w1d_in_nursery",
      "rt_w1d_vec_writable",
      "rt_w1d_hash_seed",
      "rt_w1d_strbuf_writable",
      "rt_b_fx_add",
      "rt_b_fx_sub",
      "rt_b_fx_mul",
      "rt_b_fx_div",
      "rt_b_fx_mod"
    ))));
}

/// AIR-L `l.*` opcodes no no-heap-regs function may contain (allocation, polls, syscalls, barriers, heap and
/// thread-context registers, arenas).
// local
[[nodiscard]] bool xav_a64_csp_nhr_l_bad_p(std::string op) {
  return (al_truthy(al_member(op, sexp(
      "l.alloc",
      "l.alloc.fill",
      "l.gc.poll",
      "l.sys",
      "l.store.wb",
      "l.fp.get",
      "l.hp.get",
      "l.hp.set",
      "l.hl.get",
      "l.hl.set",
      "l.tc.load",
      "l.tc.store"
    ))) ||
    al_truthy(xav_str_starts_with_p(op, "l.arena")));
}

/// Callee name of a call's operands (`(sym NAME)`, a string or a symbol first operand), or "".
// local
[[nodiscard]] std::string xav_a64_csp_callee(AlVal args) {
  if (!al_is_pair(args)) {
    return "";
  } else {
    const auto a0 = al_head(args);
    if (al_is_pair(a0) &&
      al_truthy(al_member(xav_a64_csp_head(a0), sexp("sym", "str"))) &&
      al_is_pair(al_tail(a0))) {
      return xav_a64_csp_atom(al_nth(int64_t{1}, a0));
    } else {
      return xav_a64_csp_atom(a0);
    }
  }
}

/// No-heap-regs dependency state after one call (the verifier's copy of xa-be-a64-nhr-call-deps): `deps` (t: none yet,
/// a list: module callees) or nil when the call is not provably heap-register free.
// local
[[nodiscard]] AlVal xav_a64_csp_nhr_call(std::string op, AlVal args, AlVal cls, AlVal deps, AlMap nogc) {
  const auto c = xav_a64_csp_callee(args);
  if (al_equal(c, "") || al_truthy(xav_air_clauses_has_attr_p(cls, "safepoint"))) {
    return nullptr;
  } else if (al_truthy(al_member(op, sexp("call", "call.u", "tailcall", "tailcall.u")))) {
    return al_cons(c, al_if(al_eq(deps, true), [&]() { return nullptr; }, [&]() { return deps; }));
  } else if (al_has(nogc, c) && (!xav_a64_csp_rt_nhr_excl_p(c))) {
    return deps;
  } else {
    return nullptr;
  }
}

/// Dependency state of one parsed instruction `pi` = `(dsts op args clauses)`.
// local
[[nodiscard]] AlVal xav_a64_csp_nhr_inst(std::vector<AlVal> pi, AlVal deps, AlMap nogc) {
  const auto op = al_nth(int64_t{1}, pi);
  if (al_is_null(deps)) {
    return nullptr;
  } else if (al_truthy(al_member(op, sexp("call", "call.u", "tailcall", "tailcall.u"))) ||
    al_equal(op, "call.rt") ||
    al_equal(op, "tailcall.rt")) {
    return xav_a64_csp_nhr_call(op, al_nth(int64_t{2}, pi), al_nth(int64_t{3}, pi), deps, nogc);
  } else if (al_equal(op, "h.const") ||
    al_equal(op, "h.refine") ||
    al_truthy(xav_str_starts_with_p(op, "v."))) {
    return deps;
  } else if (al_truthy(xav_str_starts_with_p(op, "l.")) && (!xav_a64_csp_nhr_l_bad_p(op))) {
    return deps;
  } else if (al_truthy(al_member(op, sexp("ret", "jump", "br", "switch", "unreachable")))) {
    return deps;
  } else if (al_equal(op, "trap") && (!(al_equal(xav_a64_csp_callee(al_nth(int64_t{2}, pi)), "user")))) {
    return deps;
  } else {
    return nullptr;
  }
}

/// No-heap-regs dependency state of the parsed AIR function model `af` (xav-a64-csp-air-fn).
// local
[[nodiscard]] AlVal xav_a64_csp_nhr_fn_deps(std::vector<AlVal> af, AlMap nogc) {
  if (al_truthy(al_at_c<9>(af))) {
    return nullptr;
  } else {
    return xav_list_fold(
      [=](AlVal deps, auto b) -> AlVal {
        return xav_a64_csp_nhr_inst(
          al_at_c<4>(b),
          xav_list_fold(
            [=](AlVal d, auto pi) -> AlVal {
              return xav_a64_csp_nhr_inst(al_narrow<std::vector<AlVal>>(pi), d, nogc);
            },
            deps,
            al_at_c<3>(b)
          ),
          nogc
        );
      },
      true,
      al_at_c<1>(af)
    );
  }
}

/// Greatest no-heap-regs fixpoint over `cands` (name -> deps): drop every candidate with a callee outside the set.
// local
[[nodiscard]] AlMap xav_a64_csp_nhr_fix(AlMap cands) {
  const auto next = al_map_fold([=](AlMap acc, std::string k, auto deps) -> AlMap {
    if (al_is_pair(deps) &&
      (!(al_truthy(xav_list_fold(
        [=](bool ok, auto c) -> bool {
          return (ok && al_has(cands, c));
        },
        true,
        deps
      ))))) {
      return acc;
    } else {
      return al_put(acc, k, deps);
    }
  }, AlMap{}, cands);
  if (al_len(next) == al_len(cands)) {
    return cands;
  } else {
    return xav_a64_csp_nhr_fix(next);
  }
}

/// Prepared module of a dump for the csp shard: `(vec 'csp-prep lmod fns nhr legacy-p labels nogc)` with `fns` the parsed
/// AIR function models by name, `nhr` the no-heap-regs function set, `labels` AIR name -> entry label from the entries'
/// `(imap (fn NAME))` claims. A nil `lmod` prepares an AIR-free dump.
[[nodiscard]] std::vector<AlVal> xav_a64_csp_prep(auto lmod, auto mir_fns, std::vector<AlVal> rt_tbls) {
  const auto nogc = xav_list_fold(
    [=](AlMap m, auto s) -> AlMap {
      return al_put(m, s, true);
    },
    AlMap{},
    xav_a64_csp_rt_nogc_names()
  );
  const auto items = al_if((al_is_pair(lmod) && al_is_pair(al_tail(lmod))), [&]() { return al_tail(al_tail(lmod)); }, [&]() { return nullptr; });
  const auto fns = xav_list_fold(
    [=](AlMap m, auto it) -> AlMap {
      if (al_is_pair(it) &&
        al_equal(xav_a64_csp_head(it), "func") &&
        (xav_list_len(it) >= int64_t{6})) {
        const auto af = xav_a64_csp_air_fn(it);
        if (al_is_vec(af)) {
          return al_put(m, al_at_c<0>(af), af);
        } else {
          return m;
        }
      } else {
        return m;
      }
    },
    AlMap{},
    al_if((xav_list_len(items) >= int64_t{0}), [&]() { return items; }, [&]() { return nullptr; })
  );
  const auto cands = al_map_fold([=](AlMap m, std::string k, auto af) -> AlMap {
    const auto d = xav_a64_csp_nhr_fn_deps(al_narrow<std::vector<AlVal>>(af), nogc);
    if (al_is_null(d)) {
      return m;
    } else {
      return al_put(m, k, d);
    }
  }, AlMap{}, fns);
  return std::vector<AlVal>{
    al_sym("csp-prep"),
    lmod,
    fns,
    xav_a64_csp_nhr_fix(cands),
    xav_a64_csp_legacy_p(rt_tbls),
    xav_a64_csp_labels(mir_fns, {}),
    nogc,
    xav_a64_gc_air_gfp_fixret(lmod),
  };
}

/// Like xav-a64-csp-prep, recording whether `form` uses a historical `-v1` root under `--legacy-dump`.
[[nodiscard]] std::vector<AlVal> xav_a64_csp_prep_form(auto form, auto lmod, auto mir_fns, std::vector<AlVal> rt_tbls) {
  const auto p = xav_a64_csp_prep(lmod, mir_fns, rt_tbls);
  return al_put(p, int64_t{4}, al_and(
    al_at_c<4>(p),
    [&]() -> AlVal {
      return al_equal(al_nth(int64_t{1}, xav_mir_dump_root_of(form, "a64")), int64_t{1});
    }
  ));
}

/// `rt-tbls` for `--strict-binding`, kept for command-line compatibility: every binding inconsistency is fatal by default.
[[nodiscard]] std::vector<AlVal> xav_a64_csp_strict_tbls(std::vector<AlVal> rt_tbls) {
  return rt_tbls;
}

/// AIR name -> entry label map of the entries `fents` (their `(imap (fn NAME) ...)` claims).
// local
[[nodiscard]] AlMap xav_a64_csp_labels(AlVal fents, AlMap m) {
  if (!al_is_pair(fents)) {
    return m;
  } else {
    const auto fe = al_head(fents);
    const auto sec = al_if((al_is_pair(fe) && (xav_list_len(fe) == int64_t{7}) && al_is_pair(al_nth(int64_t{6}, fe))), [&]() { return xav_a64_csp_find_sec(al_tail(al_tail(al_nth(int64_t{6}, fe))), nullptr); }, [&]() { return nullptr; });
    const auto im = al_if((al_is_pair(sec) && (xav_list_len(sec) >= int64_t{4})), [&]() { return al_nth(int64_t{3}, sec); }, [&]() { return nullptr; });
    const auto fnf = al_if((al_is_pair(im) && al_is_pair(al_tail(im))), [&]() { return al_nth(int64_t{1}, im); }, [&]() { return nullptr; });
    return xav_a64_csp_labels(
      al_tail(fents),
      [&]() -> AlVal {
        if (al_is_pair(fnf) &&
          al_equal(xav_a64_csp_head(fnf), "fn") &&
          al_is_pair(al_tail(fnf)) &&
          al_is_str(al_nth(int64_t{0}, fe))) {
          return al_put(m, xav_a64_csp_atom(al_nth(int64_t{1}, fnf)), al_nth(int64_t{0}, fe));
        } else {
          return m;
        }
      }()
    );
  }
}

/// The raw AIR-L module behind a prepared module (or `x` itself), for shards that read the dump's own AIR-L.
[[nodiscard]] AlVal xav_a64_csp_raw_lmod(auto x) {
  if (al_is_vec(x) && (al_len(x) > int64_t{1}) && al_eq(al_at_c<0>(x), al_sym("csp-prep"))) {
    return al_at_c<1>(x);
  } else {
    return x;
  }
}

/// `rt-tbls` marked to accept historical `-v1` dump roots (`--legacy-dump`).
[[nodiscard]] std::vector<AlVal> xav_a64_csp_legacy_tbls(std::vector<AlVal> rt_tbls) {
  return al_append(rt_tbls, al_list(al_sym("legacy-dump")));
}

/// True when `rt-tbls` carries the `--legacy-dump` mark.
[[nodiscard]] bool xav_a64_csp_legacy_p(std::vector<AlVal> rt_tbls) {
  return al_truthy(xav_list_fold(
    [=](bool acc, auto x) -> bool {
      return (acc || al_eq(x, al_sym("legacy-dump")));
    },
    nullptr,
    rt_tbls
  ));
}

/// Raw `(attrs ...)` clause list of a raw block form (its 4th element when it is an attrs form), else nil.
// local
[[nodiscard]] AlVal xav_a64_csp_battrs(AlVal bf) {
  const auto b0 = xav_a64_csp_drop(bf, int64_t{3});
  if (al_is_pair(b0) &&
    al_is_pair(al_head(b0)) &&
    al_equal(xav_a64_csp_head(al_head(b0)), "attrs")) {
    return al_tail(al_head(b0));
  } else {
    return nullptr;
  }
}

/// Parsed model of a `(func NAME PARAMS -> RETS [attrs] blocks...)` form, or a diagnostic string:
/// `(vec name blocks b2i val-ty fparams fattrs nblk succs fn-ok handler-p bvec fix-names)` with each block
/// `(vec bid bname bparams insts term battrs insts-vec cold-p)` (instructions parsed `(dsts op args clauses)`).
[[nodiscard]] AlVal xav_a64_csp_air_fn(auto form) {
  const auto name = xav_a64_csp_atom(al_nth(int64_t{1}, form));
  const auto body0 = xav_a64_csp_drop(form, int64_t{5});
  const auto has_a = (al_is_pair(body0) &&
    al_is_pair(al_head(body0)) &&
    al_equal(xav_a64_csp_head(al_head(body0)), "attrs"));
  const auto bforms = al_if(al_truthy(has_a), [&]() { return al_tail(body0); }, [&]() { return body0; });
  const auto [ok_p, fparams, err_p] = [&]() -> std::tuple<AlVal, AlVal, AlVal> {
    if (al_is_null(al_nth(int64_t{2}, form))) {
      return std::make_tuple(true, nullptr, nullptr);
    } else {
      return xav_air_parse_params_loop(al_nth(int64_t{2}, form), nullptr);
    }
  }();
  const auto [ok_b, blks, b2i, b2a, b2h, err_b] = [&]() -> std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal, AlVal> {
    if (al_truthy(ok_p)) {
      return xav_air_parse_blocks_loop(bforms, int64_t{0}, nullptr, AlMap{}, AlMap{}, AlMap{}, name);
    } else {
      return std::make_tuple(nullptr, nullptr, nullptr, nullptr, nullptr, err_p);
    }
  }();
  if (!al_truthy(ok_b)) {
    return al_cat("unparsable AIR-L function ", name, ": ", al_str(err_b));
  } else {
    return xav_a64_csp_air_fn_mk(
      name,
      blks,
      bforms,
      b2i,
      fparams,
      al_if(al_truthy(has_a), [&]() { return al_tail(al_head(body0)); }, [&]() { return nullptr; }),
      xav_a64_csp_fix_names(form, {})
    );
  }
}

/// Set of the value names form `x` (a raw AIR-L function) declares fixnums: a parameter `(NAME val (... fix ...))` and the
/// single destination of an instruction carrying `(facts ... fix ...)` (the facts the register allocator keeps a value
/// out of the roots by: a fixnum is no heap pointer).
// local
[[nodiscard]] AlMap xav_a64_csp_fix_names(auto x, AlMap m) {
  if (!al_is_pair(x)) {
    return m;
  } else if ((xav_list_len(x) == int64_t{3}) &&
    (al_is_sym(al_nth(int64_t{0}, x)) || al_is_str(al_nth(int64_t{0}, x))) &&
    al_equal(xav_a64_csp_atom(al_nth(int64_t{1}, x)), "val") &&
    al_is_pair(al_nth(int64_t{2}, x)) &&
    al_truthy(xav_list_fold(
      [=](bool a, auto f) -> bool {
        return (a || al_equal(xav_a64_csp_atom(f), "fix"));
      },
      nullptr,
      al_nth(int64_t{2}, x)
    ))) {
    return al_put(m, xav_a64_csp_atom(al_nth(int64_t{0}, x)), true);
  } else if (al_equal(xav_a64_csp_head(x), "=") &&
    al_is_pair(al_tail(x)) &&
    al_is_pair(al_nth(int64_t{1}, x)) &&
    (xav_list_len(al_nth(int64_t{1}, x)) == int64_t{2}) &&
    al_truthy(xav_list_fold(
      [=](bool acc, auto c) -> bool {
        return (acc ||
          (al_is_pair(c) &&
            al_equal(xav_a64_csp_head(c), "facts") &&
            al_truthy(xav_list_fold(
              [=](bool a, auto f) -> bool {
                return (a || al_equal(xav_a64_csp_atom(f), "fix"));
              },
              nullptr,
              al_tail(c)
            ))));
      },
      nullptr,
      xav_a64_csp_drop(x, int64_t{3})
    ))) {
    return al_put(m, xav_a64_csp_atom(al_nth(int64_t{0}, al_nth(int64_t{1}, x))), true);
  } else {
    return xav_list_fold(
      [=](AlMap acc, auto y) -> AlMap {
        return xav_a64_csp_fix_names(y, acc);
      },
      m,
      x
    );
  }
}

/// Assemble the model of xav-a64-csp-air-fn from its parsed blocks.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_air_fn_mk(std::string name, std::vector<AlVal> blks, std::vector<AlVal> bforms, AlMap b2i, std::vector<AlVal> fparams, AlVal fattrs, AlMap fixm) {
  const auto bl = xav_a64_csp_blk_models(blks, bforms, {});
  const auto vt = xav_list_fold(
    [=](AlMap m, auto b) -> AlMap {
      return xav_a64_csp_blk_types(al_narrow<std::vector<AlVal>>(b), m);
    },
    xav_list_fold(
      [=](AlMap m, auto p) -> AlMap {
        return al_put(m, al_head(p), al_tail(p));
      },
      AlMap{},
      fparams
    ),
    bl
  );
  const auto hp = xav_list_fold(
    [=](bool acc, auto b) -> bool {
      return (acc || al_truthy(xav_air_list_has_id_p(al_at_c<5>(b), "handler")));
    },
    nullptr,
    bl
  );
  const auto bad = xav_list_fold(
    [=](bool acc, auto b) -> bool {
      return (acc ||
        al_truthy(xav_list_fold(
          [=](bool a, auto pi) -> bool {
            return (a ||
              al_truthy(al_member(al_nth(int64_t{1}, pi), sexp("h.catch.enter", "h.arena.enter", "h.arena.exit"))));
          },
          nullptr,
          al_at_c<3>(b)
        )));
    },
    nullptr,
    bl
  );
  const auto ok = ((!al_truthy(hp)) &&
    (!al_truthy(bad)) &&
    (!(al_truthy(xav_air_list_has_id_p(fattrs, "isr")))) &&
    (!(al_truthy(xav_air_list_has_id_p(fattrs, "acr-preempt")))));
  return std::vector<AlVal>{
    name,
    bl,
    b2i,
    vt,
    fparams,
    fattrs,
    xav_list_len(bl),
    xav_a64_csp_succs(bl, b2i),
    ok,
    hp,
    al_vec_from_list(bl),
    fixm,
  };
}

/// Block models of the parsed blocks `blks` with their raw forms `bfs`, on `acc`.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_blk_models(std::vector<AlVal> blks, std::vector<AlVal> bfs, std::vector<AlVal> acc) {
  if (al_list_empty(blks) || (!al_is_pair(bfs))) {
    return al_reverse(acc);
  } else {
    const auto b = al_head(blks);
    const auto ba = xav_a64_csp_battrs(al_head(bfs));
    return xav_a64_csp_blk_models(
      al_tail(blks),
      al_tail(bfs),
      al_cons(std::vector<AlVal>{
        al_nth(int64_t{0}, b),
        al_nth(int64_t{1}, b),
        al_nth(int64_t{2}, b),
        al_nth(int64_t{3}, b),
        al_nth(int64_t{4}, b),
        ba,
        al_vec_from_list(al_nth(int64_t{3}, b)),
        xav_air_list_has_id_p(ba, "cold"),
      }, acc)
    );
  }
}

/// `val-ty` extended with the types of block model `b`'s parameters and destinations.
// local
[[nodiscard]] AlMap xav_a64_csp_blk_types(std::vector<AlVal> b, AlMap m) {
  return xav_list_fold(
    [=](AlMap acc, auto pi) -> AlMap {
      return xav_list_fold(
        [=](AlMap a, auto d) -> AlMap {
          return al_put(a, al_head(d), al_tail(d));
        },
        acc,
        al_nth(int64_t{0}, pi)
      );
    },
    xav_list_fold(
      [=](AlMap acc, auto p) -> AlMap {
        return al_put(acc, al_head(p), al_tail(p));
      },
      m,
      al_at_c<2>(b)
    ),
    al_at_c<3>(b)
  );
}

/// Successor vector of the block models `bl`: per block the `(target-bid . args)` edges of its terminator and of the
/// `(blk ...)` operands of its instructions.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_succs(std::vector<AlVal> bl, AlMap b2i) {
  return al_vec_from_list(xav_a64_csp_rev_fold(
    [=](std::vector<AlVal> acc, auto b) -> std::vector<AlVal> {
      const auto [ok, tg, vs, er] = xav_air_term_info(al_at_c<4>(b));
      const auto edges = al_append(al_if(al_truthy(ok), [&]() { return tg; }, [&]() { return nullptr; }), xav_list_fold(
        [=](std::vector<AlVal> a, auto pi) -> std::vector<AlVal> {
          return al_append(a, xav_air_collect_blk_opnds_loop(al_nth(int64_t{2}, pi), nullptr));
        },
        nullptr,
        al_at_c<3>(b)
      ));
      return al_cons(al_reverse(xav_list_fold(
        [=](std::vector<AlVal> a, auto e) -> std::vector<AlVal> {
          if (al_has(b2i, al_head(e))) {
            return al_cons(al_cons(al_get(b2i, al_head(e)), al_tail(e)), a);
          } else {
            return a;
          }
        },
        nullptr,
        edges
      )), acc);
    },
    {},
    bl
  ));
}

/// Value names an instruction or terminator `pi` reads (its operands, edge arguments included).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_uses(std::vector<AlVal> pi, bool term_p) {
  if (term_p) {
    const auto [ok, tg, vs, er] = xav_air_term_info(pi);
    if (al_truthy(ok)) {
      return vs;
    } else {
      return xav_air_opnds_vars_loop(al_nth(int64_t{2}, pi), nullptr);
    }
  } else {
    return xav_air_opnds_vars_loop(al_nth(int64_t{2}, pi), nullptr);
  }
}

/// `fold` of `f` over `xs` consing onto a list, reversed at the end (linear in the length of `xs`).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_rev_fold(AlVal f, std::vector<AlVal> acc, std::vector<AlVal> xs) {
  return al_reverse(xav_list_fold(f, acc, xs));
}

/// Live-in sets (vector of maps) of the AIR blocks of `af`, each block's live parameters included: backward SSA
/// liveness to a fixpoint (an edge argument is a use of the predecessor's terminator when its target parameter is live,
/// block parameters are definitions of the successor). The sweeps keep the sets in a `bid -> set` map, so one sweep is
/// linear in the function size.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_live_in(std::vector<AlVal> af) {
  const auto m = xav_a64_csp_live_iter(af, {}, int64_t{0});
  return al_vec_from_list(xav_a64_csp_map_list(m, al_fx_sub(al_at_c<6>(af), int64_t{1}), AlMap{}, {}));
}

/// Values of map `m` at keys 0 .. `i` in order (`dflt` for an absent key), onto `acc`.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_map_list(AlMap m, int64_t i, auto dflt, std::vector<AlVal> acc) {
  if (i < int64_t{0}) {
    return acc;
  } else {
    return xav_a64_csp_map_list(
      m,
      al_fx_sub(i, int64_t{1}),
      dflt,
      al_cons(al_map_get_or(m, i, dflt), acc)
    );
  }
}

/// One backward sweep of xav-a64-csp-live-in, repeated until no set grows (bounded by the block count plus 2).
// local
[[nodiscard]] AlMap xav_a64_csp_live_iter(std::vector<AlVal> af, AlMap li, int64_t it) {
  const auto nl = xav_a64_csp_live_sweep(af, li, al_fx_sub(al_at_c<6>(af), int64_t{1}));
  if ((it > al_fx_add(al_at_c<6>(af), int64_t{2})) ||
    xav_a64_csp_live_same_p(nl, li, al_fx_sub(al_at_c<6>(af), int64_t{1}))) {
    return nl;
  } else {
    return xav_a64_csp_live_iter(af, nl, al_fx_add(it, int64_t{1}));
  }
}

/// True when the live-in maps `a` and `b` hold sets of equal sizes for blocks `i` down to 0 (sets only grow).
// local
[[nodiscard]] bool xav_a64_csp_live_same_p(AlMap a, AlMap b, int64_t i) {
  if (i < int64_t{0}) {
    return true;
  } else if (!(al_len(al_map_get_or(a, i, AlMap{})) == al_len(al_map_get_or(b, i, AlMap{})))) {
    return false;
  } else {
    return xav_a64_csp_live_same_p(a, b, al_fx_sub(i, int64_t{1}));
  }
}

/// Backward sweep over blocks `i` down to 0 updating their live-in sets.
// local
[[nodiscard]] AlMap xav_a64_csp_live_sweep(std::vector<AlVal> af, AlMap li, int64_t i) {
  if (i < int64_t{0}) {
    return li;
  } else {
    return xav_a64_csp_live_sweep(
      af,
      al_put(li, i, xav_a64_csp_live_entry(af, li, i)),
      al_fx_sub(i, int64_t{1})
    );
  }
}

/// Values live at the entry of block `bid`, its live parameters included.
// local
[[nodiscard]] AlMap xav_a64_csp_live_entry(std::vector<AlVal> af, auto li, int64_t bid) {
  const auto iv = al_at_c<6>(al_at(al_at_c<10>(af), bid));
  return xav_a64_csp_live_back(
    iv,
    al_fx_sub(al_len(iv), int64_t{1}),
    int64_t{-1},
    xav_a64_csp_live_term(af, li, bid)
  );
}

/// Values live just before the terminator of block `bid`: its live-out set and the terminator's reads.
// local
[[nodiscard]] AlMap xav_a64_csp_live_term(std::vector<AlVal> af, auto li, int64_t bid) {
  return xav_list_fold(
    [=](AlMap m, auto u) -> AlMap {
      return al_put(m, u, true);
    },
    xav_a64_csp_live_out(af, li, bid),
    xav_a64_csp_term_uses(af, li, al_at_c<4>(al_at(al_at_c<10>(af), bid)))
  );
}

/// Value names terminator `term` reads under the live-in sets `li`: its operands outside its edges and every edge
/// argument whose target parameter is live (an argument of a dead parameter is no use, the register allocator drops it).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_term_uses(std::vector<AlVal> af, auto li, std::vector<AlVal> term) {
  const auto [ok, tg, vs, er] = xav_air_term_info(term);
  if (!al_truthy(ok)) {
    return xav_air_opnds_vars_loop(al_nth(int64_t{2}, term), nullptr);
  } else {
    return xav_list_fold(
      [=](std::vector<AlVal> acc, auto e) -> std::vector<AlVal> {
        const auto sb = al_map_get_or(al_at_c<2>(af), al_head(e), int64_t{-1});
        const auto ps = al_if((sb >= int64_t{0}), [&]() { return al_at_c<2>(al_at(al_at_c<10>(af), sb)); }, [&]() { return nullptr; });
        const auto lv = al_if((sb >= int64_t{0}), [&]() { return xav_a64_csp_li_at(li, sb); }, [&]() { return AlMap{}; });
        return xav_a64_csp_edge_uses(al_tail(e), ps, lv, (sb < int64_t{0}), acc);
      },
      xav_list_fold(
        [=](std::vector<AlVal> acc, auto e) -> std::vector<AlVal> {
          return xav_a64_csp_msub(acc, xav_air_opnds_vars_loop(al_tail(e), nullptr));
        },
        vs,
        tg
      ),
      tg
    );
  }
}

/// `acc` with the variables of the edge arguments `as` whose parameter of `ps` is live in `lv` (all when `all-p`).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_edge_uses(auto as, std::vector<AlVal> ps, AlMap lv, bool all_p, std::vector<AlVal> acc) {
  if (!al_is_pair(as)) {
    return acc;
  } else {
    return xav_a64_csp_edge_uses(
      al_tail(as),
      al_if(al_is_pair(ps), [&]() { return al_tail(ps); }, [&]() { return nullptr; }),
      lv,
      all_p,
      al_if((all_p || (!al_is_pair(ps)) || al_has(lv, al_head(al_head(ps)))), [&]() { return al_append(xav_air_opnd_vars(al_head(as), nullptr), acc); }, [&]() { return acc; })
    );
  }
}

/// `xs` without one occurrence of each element of `ys`.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_msub(std::vector<AlVal> xs, std::vector<AlVal> ys) {
  if (al_list_empty(ys)) {
    return xs;
  } else {
    return xav_a64_csp_msub(xav_a64_csp_del1(xs, al_head(ys)), al_tail(ys));
  }
}

/// `xs` without its first occurrence of `y`.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_del1(std::vector<AlVal> xs, auto y) {
  if (al_list_empty(xs)) {
    return {};
  } else if (al_equal(al_head(xs), y)) {
    return al_tail(xs);
  } else {
    return al_cons(al_head(xs), xav_a64_csp_del1(al_tail(xs), y));
  }
}

/// Live-in set of block `i` from the live-in sets `li` (the final vector, or the sweep's map).
// local
[[nodiscard]] AlMap xav_a64_csp_li_at(auto li, int64_t i) {
  if (al_is_vec(li)) {
    return al_at(li, i);
  } else {
    return al_narrow<AlMap>(al_map_get_or(li, i, AlMap{}));
  }
}

/// Live-out set of block `bid`: the union of its successors' live-in sets without their parameters.
// local
[[nodiscard]] AlMap xav_a64_csp_live_out(std::vector<AlVal> af, auto li, int64_t bid) {
  return xav_list_fold(
    [=](AlMap m, auto e) -> AlMap {
      const auto ps = al_at_c<2>(al_at(al_at_c<10>(af), al_head(e)));
      return al_map_fold([=](AlMap a, std::string k, [[maybe_unused]] auto v) -> AlMap {
        if (al_truthy(xav_a64_csp_alist(k, ps))) {
          return a;
        } else {
          return al_put(a, k, true);
        }
      }, m, xav_a64_csp_li_at(li, al_head(e)));
    },
    AlMap{},
    al_at(al_at_c<7>(af), bid)
  );
}

/// Values live just after instruction `idx` of block `bid` (-1: the block entry, block parameters removed).
// local
[[nodiscard]] AlMap xav_a64_csp_live_before(std::vector<AlVal> af, auto li, int64_t bid, int64_t idx) {
  const auto b = al_at(al_at_c<10>(af), bid);
  const auto iv = al_at_c<6>(b);
  const auto l0 = xav_a64_csp_live_term(af, li, bid);
  const auto l1 = xav_a64_csp_live_back(iv, al_fx_sub(al_len(iv), int64_t{1}), idx, l0);
  if (idx < int64_t{0}) {
    return xav_list_fold(
      [=](AlMap m, auto p) -> AlMap {
        return al_del(m, al_head(p));
      },
      l1,
      al_at_c<2>(b)
    );
  } else {
    return l1;
  }
}

/// Backward liveness over instructions iv[k] down to (excluding) `stop`.
// local
[[nodiscard]] AlMap xav_a64_csp_live_back(std::vector<AlVal> iv, int64_t k, int64_t stop, AlMap live) {
  if (k <= stop) {
    return live;
  } else {
    const auto pi = al_at(iv, k);
    const auto l1 = xav_list_fold(
      [=](AlMap m, auto d) -> AlMap {
        return al_del(m, al_head(d));
      },
      live,
      al_nth(int64_t{0}, pi)
    );
    return xav_a64_csp_live_back(
      iv,
      al_fx_sub(k, int64_t{1}),
      stop,
      xav_list_fold(
        [=](AlMap m, auto u) -> AlMap {
          return al_put(m, u, true);
        },
        l1,
        xav_a64_csp_uses(pi, false)
      )
    );
  }
}

/// `L(c)`: names of the values live across instruction `idx` of block `bid` (live after it, its own results removed).
[[nodiscard]] std::vector<AlVal> xav_a64_csp_live_across(std::vector<AlVal> af, std::vector<AlVal> li, int64_t bid, int64_t idx) {
  if ((bid < int64_t{0}) ||
    (idx < int64_t{0}) ||
    (idx >= al_len(al_at_c<6>(al_at(al_at_c<10>(af), bid))))) {
    return {};
  } else {
    return xav_a64_csp_live_across_ins(af, li, bid, idx);
  }
}

/// xav-a64-csp-live-across of an instruction (not a terminator) position.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_live_across_ins(std::vector<AlVal> af, std::vector<AlVal> li, int64_t bid, int64_t idx) {
  const auto b = al_at(al_at_c<10>(af), bid);
  const auto pi = al_at(al_at_c<6>(b), idx);
  const auto l = xav_list_fold(
    [=](AlMap m, auto d) -> AlMap {
      return al_del(m, al_head(d));
    },
    xav_a64_csp_live_before(af, li, bid, idx),
    al_nth(int64_t{0}, pi)
  );
  return al_map_keys(l);
}

/// Parsed AIR instruction `idx` of block `bid` (the terminator when `idx` is the instruction count), or nil.
// local
[[nodiscard]] AlVal xav_a64_csp_air_ins(std::vector<AlVal> af, int64_t bid, int64_t idx) {
  if ((bid < int64_t{0}) || (bid >= al_at_c<6>(af))) {
    return nullptr;
  } else {
    const auto b = al_at(al_at_c<10>(af), bid);
    if (idx < int64_t{0}) {
      return nullptr;
    } else if (idx < al_len(al_at_c<6>(b))) {
      return al_at(al_at_c<6>(b), idx);
    } else if (idx == al_len(al_at_c<6>(b))) {
      return al_at_c<4>(b);
    } else {
      return nullptr;
    }
  }
}

/// True for the AIR call opcodes with a machine call per lowering path.
// local
[[nodiscard]] bool xav_a64_csp_call_op_p(AlVal op) {
  return al_truthy(al_member(op, sexp("call", "call.u", "call.rt", "call.clo", "h.mv.call", "call.ext", "call.ext.raw")));
}

/// Recomputed safepoint bit of AIR call `pi` (the verifier's copy of the MIR rules): `call.ext*` none; `call.rt` none
/// for a nogc routine or a pure `(nogc ...)` attribute without `safepoint`; `call` / `call.u` none for a no-heap-regs
/// callee without `safepoint`; every other call one.
[[nodiscard]] int64_t xav_a64_csp_air_sp(std::vector<AlVal> prep, std::vector<AlVal> pi) {
  const auto op = al_nth(int64_t{1}, pi);
  const auto c = xav_a64_csp_callee(al_nth(int64_t{2}, pi));
  const auto sp_attr = xav_air_clauses_has_attr_p(al_nth(int64_t{3}, pi), "safepoint");
  if (al_truthy(al_member(op, sexp("call.ext", "call.ext.raw")))) {
    return int64_t{0};
  } else if (al_equal(op, "call.rt")) {
    if ((!al_truthy(sp_attr)) &&
      (al_has(al_at_c<6>(prep), c) || xav_a64_csp_pure_nogc_p(al_nth(int64_t{3}, pi)))) {
      return int64_t{0};
    } else {
      return int64_t{1};
    }
  } else if (al_truthy(al_member(op, sexp("call", "call.u")))) {
    if ((!al_truthy(sp_attr)) && al_has(al_at_c<3>(prep), c)) {
      return int64_t{0};
    } else {
      return int64_t{1};
    }
  } else {
    return int64_t{1};
  }
}

/// True when the instruction clauses `cls` carry a non-empty `(attr nogc ...)` whose effect masks clear alloc, move
/// and hp (bits 4, 8 and 16, as xa-air-v-attr-eff-mask reads them).
// local
[[nodiscard]] bool xav_a64_csp_pure_nogc_p(AlVal cls) {
  const auto ng = xav_list_fold(
    [=](AlVal acc, auto c) -> AlVal {
      if (al_is_null(acc) &&
        al_is_pair(c) &&
        al_equal(xav_a64_csp_head(c), "attr") &&
        al_is_pair(al_tail(c)) &&
        al_equal(xav_a64_csp_atom(al_nth(int64_t{1}, c)), "nogc") &&
        al_is_pair(al_tail(al_tail(c)))) {
        return al_tail(al_tail(c));
      } else {
        return acc;
      }
    },
    nullptr,
    al_if(al_is_pair(cls), [&]() { return cls; }, [&]() { return nullptr; })
  );
  return (al_is_pair(ng) &&
    (!al_is_null(al_head(ng))) &&
    ((xav_a64_csp_eff_mask(cls, int64_t{0}) & int64_t{28}) == int64_t{0}));
}

/// Union of the numeric effect masks of an attribute list: `(eff N)` / `(effects N)` and `(attr eff N)` clauses.
// local
[[nodiscard]] int64_t xav_a64_csp_eff_mask(AlVal xs, int64_t acc) {
  if (!al_is_pair(xs)) {
    return acc;
  } else if (al_truthy([&]() -> AlVal {
    const auto c = al_head(xs);
    return al_and(
      al_is_pair(c),
      [&]() -> AlVal {
        return al_and(
          al_member(xav_a64_csp_head(c), sexp("eff", "effects")),
          [&]() -> AlVal {
            return al_and(al_is_pair(al_tail(c)), [&]() -> AlVal { return fixnump(al_nth(int64_t{1}, c)); });
          }
        );
      }
    );
  }())) {
    return xav_a64_csp_eff_mask(al_tail(xs), (acc | al_nth(int64_t{1}, al_head(xs))));
  } else if (al_truthy([&]() -> AlVal {
    const auto c = al_head(xs);
    return al_and(
      al_is_pair(c),
      [&]() -> AlVal {
        return al_and(
          al_equal(xav_a64_csp_head(c), "attr"),
          [&]() -> AlVal {
            return al_and(
              (xav_list_len(c) == int64_t{3}),
              [&]() -> AlVal {
                return al_and(
                  al_member(xav_a64_csp_atom(al_nth(int64_t{1}, c)), sexp("eff", "effects")),
                  [&]() -> AlVal {
                    return fixnump(al_nth(int64_t{2}, c));
                  }
                );
              }
            );
          }
        );
      }
    );
  }())) {
    return xav_a64_csp_eff_mask(al_tail(xs), (acc | al_nth(int64_t{2}, al_head(xs))));
  } else {
    return xav_a64_csp_eff_mask(al_tail(xs), acc);
  }
}

/// True when AIR instruction `(bid, idx)` of `af` is an eligible A1 cold safepoint call: `call`, `call.u` or `call.rt`
/// with a recomputed safepoint, in a cold block of a function without handler, catch or arena region (or `isr` /
/// `acr-preempt` attribute).
[[nodiscard]] bool xav_a64_csp_eligible_p(std::vector<AlVal> prep, std::vector<AlVal> af, int64_t bid, int64_t idx) {
  const auto pi = xav_a64_csp_air_ins(af, bid, idx);
  return (al_truthy(al_at_c<8>(af)) &&
    al_is_pair(pi) &&
    (idx < al_len(al_at_c<6>(al_at(al_at_c<10>(af), bid)))) &&
    al_truthy(al_member(al_nth(int64_t{1}, pi), sexp("call", "call.u", "call.rt"))) &&
    al_truthy(al_at_c<7>(al_at(al_at_c<10>(af), bid))) &&
    (xav_a64_csp_air_sp(prep, pi) == int64_t{1}));
}

/// True for a frame address token `(f . OFF)` or `fpu`.
// local
[[nodiscard]] bool xav_a64_csp_frame_tok_p(auto x) {
  return (al_eq(x, al_sym("fpu")) || (al_is_pair(x) && al_eq(al_head(x), al_sym("f"))));
}

/// Join of two tokens: equal tokens stay, two value tokens keep the names they share (weak unless both are strong), `clob` and
/// `undef` dominate, mixing a frame address with anything else gives `fpu` (a store through it fails closed), two
/// different words no path makes a heap pointer (xav-a64-csp-fxk-p) join to `fxk`, two other GC-safe words
/// (xav-a64-csp-gc-safe-p over the GC-safe value names `gcs`) join to `gcok` (a word the
/// collector may scan, of no known value), any other mix `unk`.
// local
[[nodiscard]] AlVal xav_a64_csp_tjoin(auto a, auto b, AlMap gcs) {
  if (al_equal(a, b)) {
    return a;
  } else if (al_is_pair(xav_a64_csp_tnames(a)) &&
    al_is_pair(xav_a64_csp_tnames(b)) &&
    al_is_pair(xav_a64_csp_tinter(xav_a64_csp_tnames(a), xav_a64_csp_tnames(b)))) {
    const auto inter = xav_a64_csp_tinter(xav_a64_csp_tnames(a), xav_a64_csp_tnames(b));
    const auto res = xav_a64_csp_tmk(
      [&]() -> AlVal {
        if (al_truthy(xav_a64_csp_tag0_p(a, gcs)) &&
          al_truthy(xav_a64_csp_tag0_p(b, gcs)) &&
          (al_eq(al_head(a), al_sym("f0")) ||
            al_eq(al_head(b), al_sym("f0")) ||
            (!(al_truthy(xav_a64_csp_tag0_p(xav_a64_csp_tmk(al_sym("w"), inter), gcs)))))) {
          return al_sym("f0");
        } else if (al_eq(al_head(a), al_sym("v")) && al_eq(al_head(b), al_sym("v"))) {
          return al_sym("v");
        } else {
          return al_sym("w");
        }
      }(),
      inter
    );
    if ((al_truthy(xav_a64_csp_dp_join_p(a, gcs)) || al_truthy(xav_a64_csp_dp_join_p(b, gcs))) &&
      (!(al_truthy(xav_a64_csp_dp_join_p(res, gcs))))) {
      if (xav_a64_csp_gc_safe_p(a, gcs) && xav_a64_csp_gc_safe_p(b, gcs)) {
        return al_sym("gcok");
      } else {
        return al_sym("dp");
      }
    } else {
      return res;
    }
  } else if (al_eq(a, al_sym("clob")) || al_eq(b, al_sym("clob"))) {
    return al_sym("clob");
  } else if (al_eq(a, al_sym("stale")) || al_eq(b, al_sym("stale"))) {
    return al_sym("stale");
  } else if (al_eq(a, al_sym("undef")) || al_eq(b, al_sym("undef"))) {
    return al_sym("undef");
  } else if (xav_a64_csp_frame_tok_p(a) || xav_a64_csp_frame_tok_p(b)) {
    return al_sym("fpu");
  } else if (al_truthy(xav_a64_csp_tc_tok_p(a)) || al_truthy(xav_a64_csp_tc_tok_p(b))) {
    return al_sym("tcu");
  } else if (al_truthy(xav_a64_csp_tag0_p(a, gcs)) && al_truthy(xav_a64_csp_tag0_p(b, gcs))) {
    return al_sym("tag0");
  } else if (xav_a64_csp_fxk_p(a, gcs) && xav_a64_csp_fxk_p(b, gcs)) {
    return al_sym("fxk");
  } else if (xav_a64_csp_gc_safe_p(a, gcs) && xav_a64_csp_gc_safe_p(b, gcs)) {
    return al_sym("gcok");
  } else if ((xav_a64_csp_gc_safe_p(a, gcs) ||
      al_eq(a, al_sym("eroot")) ||
      (al_is_pair(a) &&
        al_eq(al_head(a), al_sym("e")) &&
        (al_tail(a) >= int64_t{19}) &&
        (al_tail(a) <= int64_t{22}))) &&
    (xav_a64_csp_gc_safe_p(b, gcs) ||
      al_eq(b, al_sym("eroot")) ||
      (al_is_pair(b) &&
        al_eq(al_head(b), al_sym("e")) &&
        (al_tail(b) >= int64_t{19}) &&
        (al_tail(b) <= int64_t{22})))) {
    return al_sym("eroot");
  } else if (al_truthy(xav_a64_csp_dp_join_p(a, gcs)) || al_truthy(xav_a64_csp_dp_join_p(b, gcs))) {
    return al_sym("dp");
  } else {
    return al_sym("unk");
  }
}

/// True for a word no path makes a heap pointer: nil, t, a fixnum constant, a `b1` value or tag-0 fixnum (`gcs` maps
/// their names to `b1`/`tag0`, xav-a64-csp-gc-names), `tag0`, or `fxk` (a join of such words).
// local
[[nodiscard]] bool xav_a64_csp_fxk_p(auto x, AlMap gcs) {
  if (al_eq(x, al_sym("fxk")) || al_eq(x, al_sym("tag0"))) {
    return true;
  } else if (!al_is_pair(x)) {
    return false;
  } else if (al_eq(al_head(x), al_sym("f0"))) {
    return true;
  } else if (al_eq(al_head(x), al_sym("csel"))) {
    return (xav_a64_csp_fxk_p(al_nth(int64_t{1}, x), gcs) &&
      xav_a64_csp_fxk_p(al_nth(int64_t{2}, x), gcs));
  } else if (al_eq(al_head(x), al_sym("k"))) {
    return ((al_tail(x) == int64_t{7}) ||
      (al_tail(x) == int64_t{15}) ||
      ((al_tail(x) & int64_t{7}) == int64_t{0}));
  } else if (al_truthy(al_member(al_head(x), sexp(al_sym("v"), al_sym("w"))))) {
    const auto ns = xav_a64_csp_tnames(x);
    return (al_is_pair(ns) &&
      al_truthy(xav_list_fold(
        [=](bool acc, auto nm) -> bool {
          return (acc ||
            (!(al_is_null(al_member(al_map_get_or(gcs, nm, nullptr), sexp(al_sym("b1"), al_sym("tag0")))))));
        },
        nullptr,
        ns
      )) &&
      al_truthy(xav_list_fold(
        [=](bool acc, auto nm) -> bool {
          return (acc && (!(al_eq(al_map_get_or(gcs, nm, nullptr), true))));
        },
        true,
        ns
      )));
  } else {
    return false;
  }
}

/// True for a token a GC slot may hold: nil or a fixnum constant, `gcok`, `fxk`, `tag0`, or a value whose name is in `gcs`
/// (`val`, `b1`, and `tag0` values by identity class, xav-a64-csp-gc-names).
// local
[[nodiscard]] bool xav_a64_csp_gc_safe_p(auto x, AlMap gcs) {
  if (al_eq(x, al_sym("gcok")) || al_eq(x, al_sym("fxk")) || al_eq(x, al_sym("tag0"))) {
    return true;
  } else if (!al_is_pair(x)) {
    return false;
  } else if (al_eq(al_head(x), al_sym("f0"))) {
    return true;
  } else if (al_eq(al_head(x), al_sym("csel"))) {
    return (xav_a64_csp_gc_safe_p(al_nth(int64_t{1}, x), gcs) &&
      xav_a64_csp_gc_safe_p(al_nth(int64_t{2}, x), gcs));
  } else if (al_eq(al_head(x), al_sym("k"))) {
    return ((al_tail(x) == int64_t{7}) ||
      (al_tail(x) == int64_t{15}) ||
      ((al_tail(x) & int64_t{7}) == int64_t{0}));
  } else if (al_truthy(al_member(al_head(x), sexp(al_sym("v"), al_sym("w"))))) {
    return al_truthy(xav_list_fold(
      [=](bool acc, auto nm) -> bool {
        return (acc || al_has(gcs, nm));
      },
      nullptr,
      xav_a64_csp_tnames(x)
    ));
  } else {
    return false;
  }
}

/// Value names of a value token: `(v . NAME)` / `(w . NAME)` / `(f0 . NAME)` (strong / weak / tag-000), or
/// `(kind . (NAME ...))` for the several SSA values whose bits one word holds; nil for any other token.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_tnames(auto x) {
  if (!(al_is_pair(x) &&
    (al_eq(al_head(x), al_sym("v")) ||
      al_eq(al_head(x), al_sym("w")) ||
      al_eq(al_head(x), al_sym("f0"))))) {
    return {};
  } else if (al_is_str(al_tail(x))) {
    return std::vector<AlVal>{al_tail(x)};
  } else {
    return al_tail(x);
  }
}

/// Value token of kind `kind` over the names `ns` (deduplicated and sorted, so equal sets are equal tokens), `unk` when
/// empty.
// local
[[nodiscard]] AlVal xav_a64_csp_tmk(auto kind, std::vector<AlVal> ns) {
  const auto ss = xav_list_fold(
    [=](std::vector<AlVal> acc, auto nm) -> std::vector<AlVal> {
      return xav_a64_csp_sins(acc, nm);
    },
    nullptr,
    ns
  );
  if (al_is_null(ss)) {
    return al_sym("unk");
  } else if (al_is_null(al_tail(ss))) {
    return al_cons(kind, al_head(ss));
  } else {
    return al_cons(kind, ss);
  }
}

/// Sorted string list `xs` with `nm` inserted once.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_sins(std::vector<AlVal> xs, auto nm) {
  if (al_list_empty(xs)) {
    return std::vector<AlVal>{nm};
  } else if (al_equal(al_head(xs), nm)) {
    return xs;
  } else if (xav_a64_csp_str_lt(al_narrow<std::string>(nm), al_head(xs), int64_t{0})) {
    return al_cons(nm, xs);
  } else {
    return al_cons(al_head(xs), xav_a64_csp_sins(al_tail(xs), nm));
  }
}

/// True when string `a` sorts before `b` (bytewise from `i`, a prefix first).
// local
[[nodiscard]] bool xav_a64_csp_str_lt(std::string a, std::string b, int64_t i) {
  if (i >= al_len(b)) {
    return false;
  } else if (i >= al_len(a)) {
    return true;
  } else if (al_at(a, i) < al_at(b, i)) {
    return true;
  } else if (al_at(a, i) > al_at(b, i)) {
    return false;
  } else {
    return xav_a64_csp_str_lt(a, b, al_fx_add(i, int64_t{1}));
  }
}

/// Names of `a` also in `b`.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_tinter(std::vector<AlVal> a, std::vector<AlVal> b) {
  return xav_list_fold(
    [=](std::vector<AlVal> acc, auto nm) -> std::vector<AlVal> {
      if (al_truthy(al_member(nm, b))) {
        return al_cons(nm, acc);
      } else {
        return acc;
      }
    },
    nullptr,
    a
  );
}

/// True when value token `x` names `nm`.
// local
[[nodiscard]] bool xav_a64_csp_tok_has_p(auto x, auto nm) {
  return (!(al_is_null(al_member(nm, xav_a64_csp_tnames(x)))));
}

/// Entry state of a function: registers hold their entry values, x28 the TC base, x29 the frame base, frame unwritten.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_st_entry() {
  return xav_a64_csp_st_fill(
    int64_t{0},
    std::vector<AlVal>{AlMap{}, al_sym("undef"), AlMap{}},
    [=](int64_t r) -> AlVal {
      if (r == int64_t{29}) {
        return al_cons(al_sym("f"), int64_t{0});
      } else if (r == int64_t{28}) {
        return al_cons(al_sym("tc"), int64_t{0});
      } else if (r == int64_t{31}) {
        return al_sym("unk");
      } else {
        return al_cons(al_sym("e"), r);
      }
    }
  );
}

/// State of a block reached only by the unwinder or an address (no CFG predecessor): every token unknown.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_st_unknown() {
  return xav_a64_csp_st_fill(
    int64_t{0},
    std::vector<AlVal>{AlMap{}, al_sym("unk"), AlMap{}},
    [=](int64_t r) -> AlVal {
      if (r == int64_t{29}) {
        return al_cons(al_sym("f"), int64_t{0});
      } else if (r == int64_t{28}) {
        return al_cons(al_sym("tc"), int64_t{0});
      } else {
        return al_sym("unk");
      }
    }
  );
}

/// 67-slot state with register `r < 64` set by `f` and the three trailing slots `tail`, built from index `r`.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_st_fill([[maybe_unused]] int64_t r, std::vector<AlVal> tail, std::function<AlVal(int64_t)> f) {
  return al_vec_from_list(al_append(xav_a64_csp_st_regs(int64_t{63}, f, {}), tail));
}

/// Register tokens `f(0) .. f(r)` as a list.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_st_regs(int64_t r, std::function<AlVal(int64_t)> f, std::vector<AlVal> acc) {
  if (r < int64_t{0}) {
    return acc;
  } else {
    return xav_a64_csp_st_regs(al_fx_sub(r, int64_t{1}), f, al_cons(f(r), acc));
  }
}

/// Join of two states (slot by slot; frame words absent on one side read as its absent-word token; `kmap` intersected).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_st_join(std::vector<AlVal> a, std::vector<AlVal> b, AlMap gcs) {
  const auto da = al_at(a, int64_t{65});
  const auto db = al_at(b, int64_t{65});
  const auto fa = al_at_c<64>(a);
  const auto fb = al_at_c<64>(b);
  const auto ka = al_at(a, int64_t{66});
  const auto kb = al_at(b, int64_t{66});
  const auto tda = al_map_get_or(fa, int64_t{1000000}, al_sym("unk"));
  const auto tdb = al_map_get_or(fb, int64_t{1000000}, al_sym("unk"));
  const auto fm = [&]() -> AlVal {
    if (al_eq(fa, fb) && al_equal(da, db)) {
      return fa;
    } else {
      return al_map_fold([=](AlMap m, int64_t k, auto t1) -> AlMap {
        if (al_has(fb, k)) {
          return m;
        } else {
          const auto j1 = xav_a64_csp_tjoin(
            t1,
            al_if((k >= int64_t{1000000}), [&]() { return tdb; }, [&]() { return db; }),
            gcs
          );
          if (al_equal(j1, t1)) {
            return m;
          } else {
            return al_put(m, k, j1);
          }
        }
      }, al_map_fold([=](AlMap m, int64_t k, auto t2) -> AlMap {
        const auto t1 = al_map_get_or(fa, k, al_if((k >= int64_t{1000000}), [&]() { return tda; }, [&]() { return da; }));
        const auto j1 = xav_a64_csp_tjoin(t1, t2, gcs);
        if (al_has(fa, k) && al_equal(j1, t1)) {
          return m;
        } else {
          return al_put(m, k, j1);
        }
      }, fa, fb), fa);
    }
  }();
  const auto km = [&]() -> AlVal {
    if (al_eq(ka, kb)) {
      return ka;
    } else if ((al_len(ka) == int64_t{0}) || (al_len(kb) == int64_t{0})) {
      return AlMap{};
    } else {
      return al_map_fold([=](AlMap m, int64_t r, auto c1) -> AlMap {
        if (al_has(kb, r) && (c1 == al_get(kb, r))) {
          return al_put(m, r, c1);
        } else {
          return m;
        }
      }, AlMap{}, ka);
    }
  }();
  return al_put(al_put(al_put(xav_a64_csp_reg_join(a, b, int64_t{0}, a, gcs), int64_t{64}, fm), int64_t{65}, xav_a64_csp_tjoin(da, db, gcs)), int64_t{66}, km);
}

/// `acc` with registers [r, 64) joined from `a` and `b`.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_reg_join(std::vector<AlVal> a, std::vector<AlVal> b, int64_t r, std::vector<AlVal> acc, AlMap gcs) {
  if (r >= int64_t{64}) {
    return acc;
  } else if (al_equal(al_at(a, r), al_at(b, r))) {
    return xav_a64_csp_reg_join(a, b, al_fx_add(r, int64_t{1}), acc, gcs);
  } else {
    return xav_a64_csp_reg_join(
      a,
      b,
      al_fx_add(r, int64_t{1}),
      al_put(acc, r, xav_a64_csp_tjoin(al_at(a, r), al_at(b, r), gcs)),
      gcs
    );
  }
}

/// True when states `a` and `b` are equal.
// local
[[nodiscard]] bool xav_a64_csp_st_eq_p(std::vector<AlVal> a, std::vector<AlVal> b) {
  return (xav_a64_csp_reg_eq_p(a, b, int64_t{0}) &&
    al_equal(al_at(a, int64_t{65}), al_at(b, int64_t{65})) &&
    (al_len(al_at_c<64>(a)) == al_len(al_at_c<64>(b))) &&
    (al_len(al_at(a, int64_t{66})) == al_len(al_at(b, int64_t{66}))) &&
    al_truthy(al_map_fold([=](bool ok, int64_t k, auto t1) -> bool {
      return (ok && al_equal(t1, al_map_get_or(al_at_c<64>(b), k, al_sym("none"))));
    }, true, al_at_c<64>(a))) &&
    al_truthy(al_map_fold([=](bool ok, int64_t r, auto c1) -> bool {
      return (ok && al_has(al_at(b, int64_t{66}), r) && (c1 == al_get(al_at(b, int64_t{66}), r)));
    }, true, al_at(a, int64_t{66}))));
}

/// True when the register slots [r, 64) of `a` and `b` are equal.
// local
[[nodiscard]] bool xav_a64_csp_reg_eq_p(std::vector<AlVal> a, std::vector<AlVal> b, int64_t r) {
  if (r >= int64_t{64}) {
    return true;
  } else if (!(al_equal(al_at(a, r), al_at(b, r)))) {
    return false;
  } else {
    return xav_a64_csp_reg_eq_p(a, b, al_fx_add(r, int64_t{1}));
  }
}

/// State `st` renamed by the alist `pairs`, all at once. A `(from . to)` entry of value tokens adds the name of `to` to
/// every word holding `from`'s name (the edge argument keeps its own: it may still be live); a token entry (`(e . r)`,
/// the entry registers) replaces the token. A `(slot from . to)` entry names only register `slot`, when it holds
/// `from`'s name or, for `from` = `(c . gc-names)` (a constant `val` argument, which the allocator may take from any
/// register known to hold it), any GC-safe word, or, for `(sel . 0)`, a fresh word (the branchless select of two edges);
/// else, the parameter not in its register, it acts like a plain entry. Every parameter name is first dropped from
/// every word (it is redefined on this edge).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_rename(std::vector<AlVal> st, std::vector<AlVal> pairs, AlMap gcs) {
  if (al_list_empty(pairs)) {
    return st;
  } else {
    const auto tn = [=](auto pr) -> AlVal {
      if (al_truthy(fixnump(al_head(pr)))) {
        return al_tail(al_tail(al_tail(pr)));
      } else {
        return al_tail(al_tail(pr));
      }
    };
    const auto hits = xav_list_fold(
      [=](AlMap m, auto pr) -> AlMap {
        const auto x = [&]() -> AlVal {
          if (!al_truthy(fixnump(al_head(pr)))) {
            return nullptr;
          } else if (al_head(pr) >= int64_t{0}) {
            return al_at(st, al_head(pr));
          } else {
            return al_map_get_or(al_at_c<64>(st), al_head(pr), al_at(st, int64_t{65}));
          }
        }();
        const auto fr = al_if(al_truthy(fixnump(al_head(pr))), [&]() { return al_head(al_tail(pr)); }, [&]() { return nullptr; });
        if (!al_truthy(fixnump(al_head(pr)))) {
          return m;
        } else if (al_is_pair(xav_a64_csp_tnames(fr)) &&
          xav_a64_csp_tok_has_p(x, al_head(xav_a64_csp_tnames(fr)))) {
          return al_put(m, al_head(pr), tn(pr));
        } else if (al_is_pair(fr) && al_eq(al_head(fr), al_sym("k")) && al_equal(x, fr)) {
          return al_put(m, al_head(pr), tn(pr));
        } else if (al_is_pair(fr) && al_eq(al_head(fr), al_sym("c")) && xav_a64_csp_gc_safe_p(x, al_tail(fr))) {
          return al_put(m, al_head(pr), tn(pr));
        } else if (al_is_pair(fr) &&
          al_eq(al_head(fr), al_sym("c0")) &&
          al_truthy(xav_a64_csp_tag0_p(x, al_tail(fr)))) {
          return al_put(m, al_head(pr), tn(pr));
        } else if (al_is_pair(fr) && al_eq(al_head(fr), al_sym("cf")) && xav_a64_csp_fxk_p(x, al_tail(fr))) {
          return al_put(m, al_head(pr), tn(pr));
        } else if (al_is_pair(fr) &&
          al_eq(al_head(fr), al_sym("sel")) &&
          al_truthy(xav_a64_csp_sel_match_p(x, al_tail(fr), gcs))) {
          return al_put(m, al_head(pr), tn(pr));
        } else {
          return m;
        }
      },
      AlMap{},
      pairs
    );
    const auto ph = al_map_fold([=](AlMap m, [[maybe_unused]] int64_t k, auto x) -> AlMap {
      return al_put(m, x, true);
    }, AlMap{}, hits);
    const auto ent = xav_list_fold(
      [=](AlVal acc, auto pr) -> AlVal {
        const auto fr = al_if(al_truthy(fixnump(al_head(pr))), [&]() { return al_head(al_tail(pr)); }, [&]() { return al_head(pr); });
        const auto to = al_if(al_truthy(fixnump(al_head(pr))), [&]() { return al_tail(al_tail(pr)); }, [&]() { return al_tail(pr); });
        const auto fn = xav_a64_csp_tnames(fr);
        if ((!al_truthy(fixnump(al_head(pr)))) &&
          al_is_pair(fr) &&
          al_truthy(al_member(al_head(fr), sexp(al_sym("e"), al_sym("k"))))) {
          const auto tm = al_at_c<1>(acc);
          const auto t1 = al_if((al_has(tm, fr) && al_is_pair(to) && al_is_str(al_tail(to))), [&]() { return xav_a64_csp_tok_add(al_get(tm, fr), al_tail(to)); }, [&]() { return to; });
          return std::vector<AlVal>{al_at_c<0>(acc), al_put(tm, fr, t1), al_at_c<2>(acc)};
        } else if (al_list_empty(fn)) {
          return std::vector<AlVal>{
            al_at_c<0>(acc),
            al_at_c<1>(acc),
            al_if(al_is_pair(to), [&]() { return al_put(al_at_c<2>(acc), al_tail(to), true); }, [&]() { return al_at_c<2>(acc); }),
          };
        } else if (al_truthy(fixnump(al_head(pr))) && al_has(ph, al_tail(to))) {
          return std::vector<AlVal>{
            al_at_c<0>(acc),
            al_at_c<1>(acc),
            al_put(al_at_c<2>(acc), al_tail(to), true),
          };
        } else {
          return std::vector<AlVal>{
            al_put(al_at_c<0>(acc), al_head(fn), xav_a64_csp_sins(
              al_narrow<std::vector<AlVal>>(al_map_get_or(al_at_c<0>(acc), al_head(fn), nullptr)),
              al_tail(to)
            )),
            al_at_c<1>(acc),
            al_put(al_at_c<2>(acc), al_tail(to), true),
          };
        }
      },
      std::vector<AlVal>{AlMap{}, AlMap{}, AlMap{}},
      pairs
    );
    const auto rn = [=](auto x) -> AlVal {
      return xav_a64_csp_ren_tok(x, al_at_c<0>(ent), al_at_c<1>(ent), al_at_c<2>(ent), gcs);
    };
    const auto s1 = al_put(xav_a64_csp_st_map_regs(st, int64_t{0}, rn), int64_t{64}, al_map_fold([=](AlMap m, int64_t k, auto t1) -> AlMap {
      return al_put(m, k, rn(t1));
    }, AlMap{}, al_at_c<64>(st)));
    return al_map_fold([=](std::vector<AlVal> s2, int64_t k, auto nm) -> std::vector<AlVal> {
      if (k >= int64_t{0}) {
        return al_put(s2, k, xav_a64_csp_tok_add(al_at(s2, k), nm));
      } else {
        return al_put(s2, int64_t{64}, al_put(al_at_c<64>(s2), k, xav_a64_csp_tok_add(al_map_get_or(al_at_c<64>(s2), k, al_sym("unk")), nm)));
      }
    }, s1, hits);
  }
}

/// Token `x` renamed (xav-a64-csp-rename): a replaced entry token, or a value token without the redefined names `tos`
/// and with every name `gm` maps one of its names to (preserving `fxk`/`gcok` if the last name of a GC-safe word is
/// dropped); any other token unchanged.
// local
[[nodiscard]] AlVal xav_a64_csp_ren_tok(auto x, AlMap gm, AlMap tm, AlMap tos, AlMap gcs) {
  const auto ns = xav_a64_csp_tnames(x);
  if (al_is_pair(x) && al_has(tm, x)) {
    return al_get(tm, x);
  } else if (al_list_empty(ns)) {
    return x;
  } else {
    const auto r = xav_a64_csp_tmk(
      al_head(x),
      xav_list_fold(
        [=](std::vector<AlVal> acc, auto nm) -> std::vector<AlVal> {
          return al_append(al_map_get_or(gm, nm, nullptr), al_if(al_has(tos, nm), [&]() { return acc; }, [&]() { return al_cons(nm, acc); }));
        },
        nullptr,
        ns
      )
    );
    if ((!(al_eq(r, al_sym("unk")))) &&
      ((!(al_truthy(xav_a64_csp_dp_join_p(x, gcs)))) || al_truthy(xav_a64_csp_dp_join_p(r, gcs)))) {
      return r;
    } else if (al_truthy(xav_a64_csp_tag0_p(x, gcs))) {
      return al_sym("tag0");
    } else if (xav_a64_csp_fxk_p(x, gcs)) {
      return al_sym("fxk");
    } else if (xav_a64_csp_gc_safe_p(x, gcs)) {
      return al_sym("gcok");
    } else {
      return al_sym("unk");
    }
  }
}

/// Token `x` with the name `nm` added (a weak token of `nm` when `x` names no value).
// local
[[nodiscard]] AlVal xav_a64_csp_tok_add(auto x, auto nm) {
  if (al_is_pair(xav_a64_csp_tnames(x))) {
    return xav_a64_csp_tmk(al_head(x), al_cons(nm, xav_a64_csp_tnames(x)));
  } else {
    return al_cons(al_sym("w"), nm);
  }
}

/// `st` with every register token [r, 64) mapped through `f`, skipping vector copy when unchanged.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_st_map_regs(std::vector<AlVal> st, int64_t r, std::function<AlVal(AlVal)> f) {
  if (r >= int64_t{64}) {
    return st;
  } else {
    const auto v = al_at(st, r);
    const auto nv = f(v);
    return xav_a64_csp_st_map_regs(
      al_if(al_eq(nv, v), [&]() { return st; }, [&]() { return al_put(st, r, nv); }),
      al_fx_add(r, int64_t{1}),
      f
    );
  }
}

/// Token of GPR operand `r` (`sp-p`: register 31 is sp, else the zero register).
// local
[[nodiscard]] AlVal xav_a64_csp_gtok(std::vector<AlVal> st, AlVal r, bool sp_p) {
  if (!al_truthy(fixnump(r))) {
    return al_sym("unk");
  } else if (r == int64_t{31}) {
    if (sp_p) {
      return al_at_c<31>(st);
    } else {
      return al_cons(al_sym("k"), int64_t{0});
    }
  } else if (r < int64_t{0}) {
    return al_sym("unk");
  } else {
    return al_at(st, r);
  }
}

/// `st` with GPR `r` set to `x` (writes to register 31 as the zero register are dropped).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_gset(std::vector<AlVal> st, AlVal r, AlVal x) {
  if (al_truthy(fixnump(r)) && (r >= int64_t{0}) && (r < int64_t{31})) {
    return al_put(st, r, x);
  } else {
    return st;
  }
}

/// Token of `a + k` for a token `a`: frame addresses and constants offset exactly, `fpu` stays, tag-000 words plus a
/// multiple of 8 stay `tag0`, others become fresh.
// local
[[nodiscard]] AlVal xav_a64_csp_tadd(auto a, int64_t k, AlVal fresh) {
  if (al_is_pair(a) && al_eq(al_head(a), al_sym("f"))) {
    return al_cons(al_sym("f"), al_fx_add(al_tail(a), k));
  } else if (al_eq(a, al_sym("fpu"))) {
    return al_sym("fpu");
  } else if (al_is_pair(a) && al_eq(al_head(a), al_sym("tc"))) {
    return al_cons(al_sym("tc"), al_fx_add(al_tail(a), k));
  } else if (al_eq(a, al_sym("tcu"))) {
    return al_sym("tcu");
  } else if (al_is_pair(a) && al_eq(al_head(a), al_sym("k"))) {
    return al_cons(al_sym("k"), al_fx_add(al_tail(a), k));
  } else if (al_eq(a, al_sym("tag0")) && ((k & int64_t{7}) == int64_t{0})) {
    return al_sym("tag0");
  } else {
    return fresh;
  }
}

/// Token of a register add / subtract of tokens `a` and `b`: frame/TC address plus constant exact, any other mix with a
/// frame/TC address `fpu`/`tcu`, two constants folded, two tag-000 words stay `tag0`, anything else fresh.
// local
[[nodiscard]] AlVal xav_a64_csp_tadd_r(auto a, auto b, bool sub_p, AlVal fresh, AlMap gcs) {
  const auto kc = [=](auto x) -> bool {
    return (al_is_pair(x) && al_eq(al_head(x), al_sym("k")));
  };
  if (al_truthy(kc(b)) && (!al_truthy(kc(a)))) {
    return xav_a64_csp_tadd(
      a,
      al_if(sub_p, [&]() { return al_fx_sub(int64_t{0}, al_tail(b)); }, [&]() { return al_tail(b); }),
      [&]() -> AlVal {
        if (xav_a64_csp_frame_tok_p(a)) {
          return al_sym("fpu");
        } else if (al_truthy(xav_a64_csp_tc_tok_p(a))) {
          return al_sym("tcu");
        } else {
          return fresh;
        }
      }()
    );
  } else if (al_truthy(kc(a)) &&
    (!sub_p) &&
    (xav_a64_csp_frame_tok_p(b) || al_truthy(xav_a64_csp_tc_tok_p(b)))) {
    return xav_a64_csp_tadd(
      b,
      al_tail(a),
      (xav_a64_csp_frame_tok_p(b) ? al_sym("fpu") : al_sym("tcu"))
    );
  } else if (al_truthy(kc(a)) && al_truthy(kc(b))) {
    return al_cons(al_sym("k"), al_if(sub_p, [&]() { return al_fx_sub(al_tail(a), al_tail(b)); }, [&]() { return al_fx_add(al_tail(a), al_tail(b)); }));
  } else if (xav_a64_csp_frame_tok_p(a) || xav_a64_csp_frame_tok_p(b)) {
    return al_sym("fpu");
  } else if (al_truthy(xav_a64_csp_tc_tok_p(a)) || al_truthy(xav_a64_csp_tc_tok_p(b))) {
    return al_sym("tcu");
  } else if (al_truthy(xav_a64_csp_tag0_p(a, gcs)) && al_truthy(xav_a64_csp_tag0_p(b, gcs))) {
    return al_sym("tag0");
  } else {
    return fresh;
  }
}

/// State after a fresh write of every GPR of mask `wm` and FP register of mask `fm` by instruction `j`, fresh tokens
/// becoming `fpu`/`tcu` when a source operand (`src` GPR mask) is a frame/TC address or `(dp . j)` when `dp-p` holds.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_write_fresh(std::vector<AlVal> st, int64_t wm, int64_t fm, int64_t j, int64_t src, bool dp_p) {
  const auto x = [&]() -> AlVal {
    if (xav_a64_csp_mask_frame_p(st, src, int64_t{0})) {
      return al_sym("fpu");
    } else if (al_truthy(xav_a64_csp_mask_tc_p(st, src, int64_t{0}))) {
      return al_sym("tcu");
    } else if (dp_p) {
      return al_cons(al_sym("dp"), j);
    } else {
      return al_cons(al_sym("i"), j);
    }
  }();
  return xav_a64_csp_fresh_loop(
    xav_a64_csp_fresh_loop(st, wm, int64_t{0}, int64_t{31}, int64_t{0}, x),
    fm,
    int64_t{0},
    int64_t{32},
    int64_t{32},
    al_if(dp_p, [&]() { return al_cons(al_sym("dp"), j); }, [&]() { return al_cons(al_sym("i"), j); })
  );
}

/// True when a GPR of mask `m` (from `r`) holds a frame address token.
// local
[[nodiscard]] bool xav_a64_csp_mask_frame_p(std::vector<AlVal> st, int64_t m, int64_t r) {
  if (r >= int64_t{31}) {
    return false;
  } else if ((!((m & xav_bit(r)) == int64_t{0})) && xav_a64_csp_frame_tok_p(al_at(st, r))) {
    return true;
  } else {
    return xav_a64_csp_mask_frame_p(st, m, al_fx_add(r, int64_t{1}));
  }
}

/// `st` with slot `base + r` set to `x` for every bit `r < lim` of mask `m` (a fresh `(i . J)` / `(dp . J)` made
/// distinct per slot, `(tag . 64 J + slot)`, since the written registers hold different words).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_fresh_loop(std::vector<AlVal> st, int64_t m, int64_t r, int64_t lim, int64_t base, auto x) {
  if ((r >= lim) || (m == int64_t{0})) {
    return st;
  } else if ((m & xav_bit(r)) == int64_t{0}) {
    return xav_a64_csp_fresh_loop(st, m, al_fx_add(r, int64_t{1}), lim, base, x);
  } else {
    return xav_a64_csp_fresh_loop(
      al_put(st, al_fx_add(base, r), al_if((al_is_pair(x) && (al_eq(al_head(x), al_sym("i")) || al_eq(al_head(x), al_sym("dp")))), [&]() { return al_cons(al_head(x), al_fx_add(al_fx_mul(al_tail(x), int64_t{64}), al_fx_add(base, r))); }, [&]() { return x; })),
      al_fx_sub(m, xav_bit(r)),
      al_fx_add(r, int64_t{1}),
      lim,
      base,
      x
    );
  }
}

/// Frame word map `fm` after a store of bytes [lo, hi): every overlapped word dropped, then the aligned 8-byte words
/// of `ws` (`(off . token)`) written.
// local
[[nodiscard]] AlMap xav_a64_csp_fm_store(AlMap fm, int64_t lo, int64_t hi, std::vector<AlVal> ws) {
  const auto m1 = [&]() -> AlVal {
    if (al_len(fm) < al_fx_sub(hi, lo)) {
      return al_map_fold([=](AlMap m, int64_t k, auto t1) -> AlMap {
        if ((k < hi) && (al_fx_add(k, int64_t{8}) > lo)) {
          return m;
        } else {
          return al_put(m, k, t1);
        }
      }, AlMap{}, fm);
    } else {
      return xav_a64_csp_fm_del(fm, al_fx_sub(lo, int64_t{7}), hi);
    }
  }();
  return xav_list_fold(
    [=](AlMap m, auto w) -> AlMap {
      return al_put(m, al_head(w), al_tail(w));
    },
    m1,
    ws
  );
}

/// `m` without the word keys [k, hi) (the words a store of [k + 7, hi) overlaps).
// local
[[nodiscard]] AlMap xav_a64_csp_fm_del(AlMap m, int64_t k, int64_t hi) {
  if (k >= hi) {
    return m;
  } else {
    return xav_a64_csp_fm_del(
      al_if(al_has(m, k), [&]() { return al_del(m, k); }, [&]() { return m; }),
      al_fx_add(k, int64_t{1}),
      hi
    );
  }
}

/// State after store `ins` at `j` through a frame base of offset `o` (its span from xav-a64-csp-store-span): 8-byte X
/// and D words take their source tokens, nil-vector Q words the vector's constant, partial and other words fresh.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_step_store(std::vector<AlVal> st, std::vector<AlVal> ins, int64_t j, int64_t o, std::vector<AlVal> cx) {
  const auto sp = xav_a64_csp_store_span(ins);
  const auto lo = al_fx_add(o, al_head(al_tail(sp)));
  const auto hi = al_fx_add(o, al_tail(al_tail(sp)));
  const auto op = al_head(ins);
  const auto fr = al_cons(al_sym("i"), al_fx_add(al_fx_mul(j, int64_t{64}), int64_t{62}));
  const auto ws = [&]() -> AlVal {
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("str-x"))) {
      return al_list(al_cons(lo, xav_a64_csp_gtok(st, xav_i1(ins), false)));
    } else if (al_equal(xar_case_k, al_sym("stur-d")) || al_equal(xar_case_k, al_sym("str-d"))) {
      return al_list(al_cons(lo, al_at(st, al_fx_add(int64_t{32}, xav_i1(ins)))));
    } else if (al_equal(xar_case_k, al_sym("stp-off"))) {
      return al_list(
        al_cons(lo, xav_a64_csp_gtok(st, xav_i1(ins), false)),
        al_cons(al_fx_add(lo, int64_t{8}), xav_a64_csp_gtok(st, xav_i2(ins), false))
      );
    } else if (al_equal(xar_case_k, al_sym("stp-d-off"))) {
      return al_list(
        al_cons(lo, al_at(st, al_fx_add(int64_t{32}, xav_i1(ins)))),
        al_cons(al_fx_add(lo, int64_t{8}), al_at(st, al_fx_add(int64_t{32}, xav_i2(ins))))
      );
    } else if (al_equal(xar_case_k, al_sym("stur-q")) || al_equal(xar_case_k, al_sym("str-q"))) {
      const auto q = xav_a64_csp_qtok(
        al_at(st, al_fx_add(int64_t{32}, xav_i1(ins))),
        fr,
        al_at_c<2>(cx),
        al_at_c<6>(cx)
      );
      return al_list(al_cons(lo, q), al_cons(al_fx_add(lo, int64_t{8}), q));
    } else if (al_equal(xar_case_k, al_sym("stp-q-off"))) {
      const auto q1 = xav_a64_csp_qtok(
        al_at(st, al_fx_add(int64_t{32}, xav_i1(ins))),
        fr,
        al_at_c<2>(cx),
        al_at_c<6>(cx)
      );
      const auto q2 = xav_a64_csp_qtok(
        al_at(st, al_fx_add(int64_t{32}, xav_i2(ins))),
        fr,
        al_at_c<2>(cx),
        al_at_c<6>(cx)
      );
      return al_list(
        al_cons(lo, q1),
        al_cons(al_fx_add(lo, int64_t{8}), q1),
        al_cons(al_fx_add(lo, int64_t{16}), q2),
        al_cons(al_fx_add(lo, int64_t{24}), q2)
      );
    } else {
      return xav_a64_csp_fresh_words(lo, hi, fr);
    }
  }();
  return al_put(st, int64_t{64}, xav_a64_csp_fm_store(al_at_c<64>(st), lo, hi, ws));
}

/// Fresh tokens for the aligned words of a partial store of [lo, hi) that lie fully inside it (none for a sub-word).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_fresh_words(int64_t lo, int64_t hi, auto fr) {
  if (((al_fx_sub(int64_t{0}, lo) & int64_t{7}) == int64_t{0}) &&
    (al_fx_sub(hi, lo) >= int64_t{8})) {
    return std::vector<AlVal>{al_cons(lo, fr)};
  } else {
    return {};
  }
}

/// State after a call at `j`: the result registers `x0 .. x(g-1)` and `d0 .. d(f-1)` fresh, every other caller-saved
/// register (`x0..x18`, `x30`, `d0..d7`, `d16..d31`) clobbered; at a safepoint (`sp-p`) every `val` token outside the
/// root registers and the GC footprint (`nn` slots) turns stale.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_step_call(std::vector<AlVal> st, int64_t j, int64_t g, int64_t f, bool sp_p, AlVal vt, int64_t nn, AlMap raw) {
  const auto s1 = xav_a64_csp_clob_range(st, int64_t{0}, int64_t{19}, g, j);
  const auto s2a = al_put(xav_a64_csp_clob_range(
    xav_a64_csp_clob_range(s1, int64_t{32}, int64_t{40}, al_fx_add(int64_t{32}, f), j),
    int64_t{48},
    int64_t{64},
    int64_t{0},
    j
  ), int64_t{30}, al_sym("clob"));
  const auto td = ((sp_p && al_is_map(vt)) ? al_sym("stale") : al_sym("clob"));
  const auto s2 = al_put(s2a, int64_t{64}, al_put(al_map_fold([=](AlMap m, int64_t k, auto t1) -> AlMap {
    return al_put(m, k, al_if((k >= int64_t{1000000}), [&]() { return td; }, [&]() { return t1; }));
  }, AlMap{}, al_at_c<64>(s2a)), int64_t{1000000}, td));
  if (sp_p && al_is_map(vt)) {
    return xav_a64_csp_stale(s2, vt, nn, raw);
  } else {
    return s2;
  }
}

/// `st` with slots [r, e) clobbered, except the slots below `keep`, which become fresh results of `j` (one distinct
/// token per result register).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_clob_range(std::vector<AlVal> st, int64_t r, int64_t e, int64_t keep, int64_t j) {
  if (r >= e) {
    return st;
  } else {
    return xav_a64_csp_clob_range(
      al_put(st, r, al_if((r < keep), [&]() { return al_cons(al_sym("i"), al_fx_add(al_fx_mul(j, int64_t{64}), r)); }, [&]() { return al_sym("clob"); })),
      al_fx_add(r, int64_t{1}),
      e,
      keep,
      j
    );
  }
}

/// True for a value token naming a value whose AIR type (`vt`) is `val`, unless a name of it is in `raw` (an identity
/// class only raw members of which, `l.val.bits` copies, live across the call, or a pointer-free one: the token's bits,
/// which all its names share, stay a raw word).
// local
[[nodiscard]] bool xav_a64_csp_val_tok_p(auto x, AlMap vt, AlMap raw) {
  return ((!(al_is_pair(x) && al_eq(al_head(x), al_sym("f0")))) &&
    al_truthy(xav_list_fold(
      [=](bool acc, auto nm) -> bool {
        return (acc || (al_equal(al_map_get_or(vt, nm, "val"), "val") && (!(al_has(raw, nm)))));
      },
      nullptr,
      xav_a64_csp_tnames(x)
    )));
}

/// Safepoint invalidation: `val` tokens and GC-safe words of unknown value (`gcok`, a `val` a join lost the name of) in
/// `x23..x25`, FP registers and frame words outside the GC footprint become `stale` (the collector moves the object and
/// updates only roots and GC slots); reading a stale word is rejected like a clobbered one (xav-a64-csp-clob-read-err).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_stale(std::vector<AlVal> st, AlMap vt, int64_t nn, AlMap raw) {
  const auto s1 = xav_a64_csp_stale_regs(st, vt, int64_t{23}, int64_t{26}, raw);
  const auto s2 = xav_a64_csp_stale_dp_regs(
    xav_a64_csp_stale_regs(s1, vt, int64_t{32}, int64_t{64}, raw),
    int64_t{19},
    int64_t{23}
  );
  return al_put(s2, int64_t{64}, al_map_fold([=](AlMap m, int64_t k, auto t1) -> AlMap {
    return al_put(m, k, [&]() -> AlVal {
      if (al_truthy(xav_a64_csp_stale_tok_p(t1, vt, raw)) &&
        (!(xav_a64_csp_in_fp_p(k, nn))) &&
        (k < int64_t{1000000})) {
        return al_sym("stale");
      } else {
        return t1;
      }
    }());
  }, AlMap{}, al_at_c<64>(s2)));
}

/// `st` with the `val`, `gcok`, and entry-root tokens of slots [r, e) stale.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_stale_regs(std::vector<AlVal> st, AlMap vt, int64_t r, int64_t e, AlMap raw) {
  if (r >= e) {
    return st;
  } else if (al_truthy(xav_a64_csp_stale_tok_p(al_at(st, r), vt, raw))) {
    return xav_a64_csp_stale_regs(
      al_put(st, r, al_sym("stale")),
      vt,
      al_fx_add(r, int64_t{1}),
      e,
      raw
    );
  } else {
    return xav_a64_csp_stale_regs(st, vt, al_fx_add(r, int64_t{1}), e, raw);
  }
}

/// Step `csinc`/`csinv` in A-CSP using either an explicit `(k . C)` token or exact machine-computed `kmap` entry (slot 66).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_step_csop(AlSym op, std::vector<AlVal> st, std::vector<AlVal> ins, AlVal d, int64_t j, std::vector<AlVal> cx) {
  const auto a = xav_a64_csp_gtok(st, xav_i2(ins), false);
  const auto r2 = xav_i3(ins);
  const auto b = xav_a64_csp_gtok(st, r2, false);
  const auto kb = [&]() -> AlVal {
    if (al_is_pair(b) && al_eq(al_head(b), al_sym("k")) && al_truthy(fixnump(al_tail(b)))) {
      return al_tail(b);
    } else if (al_truthy(fixnump(r2)) &&
      (r2 >= int64_t{0}) &&
      (r2 < int64_t{31}) &&
      al_has(al_at(st, int64_t{66}), r2)) {
      return al_get(al_at(st, int64_t{66}), r2);
    } else {
      return nullptr;
    }
  }();
  if (al_truthy(fixnump(kb)) &&
    (kb >= int64_t{-140737488355328LL}) &&
    (kb < int64_t{140737488355327LL})) {
    return xav_a64_csp_gset(
      st,
      d,
      xav_a64_csp_csel_tok(
        a,
        al_cons(al_sym("k"), al_if(al_eq(op, al_sym("csinc")), [&]() { return al_fx_add(kb, int64_t{1}); }, [&]() { return (kb ^ int64_t{-1}); })),
        al_at_c<6>(cx)
      )
    );
  } else {
    return xav_a64_csp_step_mem(st, ins, j, cx);
  }
}

/// State after instruction `ins` at `j` (`cx` = `(vec defs calls vt nn names raw)`: def anchors `j -> ((name . slot)
/// ...)`, call facts `j -> (g f sp-p)`, fresh-word names of xav-a64-csp-move-names, the raw roots of each safepoint call,
/// xav-a64-csp-raw-roots), before its def anchors are applied (xav-a64-csp-step).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_step_raw(std::vector<AlVal> st, std::vector<AlVal> ins, int64_t j, std::vector<AlVal> cx) {
  const auto op = al_head(ins);
  const auto d = xav_i1(ins);
  const auto fr = al_cons(al_sym("i"), al_fx_add(al_fx_mul(j, int64_t{64}), int64_t{63}));
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("lbl"))) {
    if (al_is_null(al_at_c<2>(cx))) {
      return st;
    } else {
      return al_put(al_put(st, int64_t{16}, al_sym("clob")), int64_t{17}, al_sym("clob"));
    }
  } else if (al_equal(xar_case_k, al_sym("mov-rr"))) {
    if (al_equal(d, int64_t{29}) && al_equal(xav_i2(ins), int64_t{31})) {
      return al_put(al_put(st, int64_t{29}, al_cons(al_sym("f"), int64_t{0})), int64_t{31}, al_cons(al_sym("f"), int64_t{0}));
    } else if (al_equal(d, int64_t{31})) {
      return al_put(st, int64_t{31}, xav_a64_csp_gtok(st, xav_i2(ins), true));
    } else {
      return xav_a64_csp_gset(st, d, xav_a64_csp_gtok(st, xav_i2(ins), true));
    }
  } else if (al_equal(xar_case_k, al_sym("add-i")) || al_equal(xar_case_k, al_sym("sub-i")) || al_equal(xar_case_k, al_sym("add-i12")) || al_equal(xar_case_k, al_sym("sub-i12")) || al_equal(xar_case_k, al_sym("adds-i")) || al_equal(xar_case_k, al_sym("subs-i"))) {
    const auto k = al_if(al_truthy(al_member(op, sexp(al_sym("add-i12"), al_sym("sub-i12")))), [&]() { return al_fx_mul(xav_i3(ins), int64_t{4096}); }, [&]() { return xav_i3(ins); });
    const auto src = xav_a64_csp_gtok(st, xav_i2(ins), true);
    const auto x0 = xav_a64_csp_tadd(
      src,
      al_if(al_truthy(al_member(op, sexp(al_sym("sub-i"), al_sym("sub-i12"), al_sym("subs-i")))), [&]() { return al_fx_sub(int64_t{0}, k); }, [&]() { return k; }),
      fr
    );
    const auto x = [&]() -> AlVal {
      if (al_equal(x0, fr) &&
        ((k & int64_t{7}) == int64_t{0}) &&
        al_truthy(xav_a64_csp_tag0_p(src, al_at_c<6>(cx)))) {
        return al_sym("tag0");
      } else if (al_equal(x0, fr) && al_truthy(xav_a64_csp_ptr_src_p(src, al_at_c<2>(cx), al_at_c<6>(cx)))) {
        return al_cons(al_sym("dp"), al_tail(fr));
      } else {
        return x0;
      }
    }();
    if (al_equal(d, int64_t{31})) {
      return al_put(st, int64_t{31}, x);
    } else {
      return xav_a64_csp_gset(st, d, x);
    }
  } else if (al_equal(xar_case_k, al_sym("add-r")) || al_equal(xar_case_k, al_sym("sub-r")) || al_equal(xar_case_k, al_sym("adds-r")) || al_equal(xar_case_k, al_sym("subs-r"))) {
    const auto a = xav_a64_csp_gtok(st, xav_i2(ins), false);
    const auto b = xav_a64_csp_gtok(st, xav_i3(ins), false);
    const auto x0 = xav_a64_csp_tadd_r(
      a,
      b,
      al_truthy(al_member(op, sexp(al_sym("sub-r"), al_sym("subs-r")))),
      fr,
      al_at_c<6>(cx)
    );
    const auto x = [&]() -> AlVal {
      if (al_equal(x0, fr) &&
        (al_truthy(xav_a64_csp_ptr_src_p(a, al_at_c<2>(cx), al_at_c<6>(cx))) ||
          al_truthy(xav_a64_csp_ptr_src_p(b, al_at_c<2>(cx), al_at_c<6>(cx))))) {
        return al_cons(al_sym("dp"), al_tail(fr));
      } else {
        return x0;
      }
    }();
    return xav_a64_csp_gset(st, d, x);
  } else if (al_equal(xar_case_k, al_sym("mul"))) {
    const auto a = xav_a64_csp_gtok(st, xav_i2(ins), false);
    const auto b = xav_a64_csp_gtok(st, xav_i3(ins), false);
    if ((!xav_a64_csp_frame_tok_p(a)) &&
      (!xav_a64_csp_frame_tok_p(b)) &&
      (!al_truthy(xav_a64_csp_tc_tok_p(a))) &&
      (!al_truthy(xav_a64_csp_tc_tok_p(b))) &&
      (!(al_truthy(xav_a64_csp_ptr_src_p(a, al_at_c<2>(cx), al_at_c<6>(cx))))) &&
      (!(al_truthy(xav_a64_csp_ptr_src_p(b, al_at_c<2>(cx), al_at_c<6>(cx))))) &&
      (al_truthy(xav_a64_csp_tag0_p(a, al_at_c<6>(cx))) ||
        al_truthy(xav_a64_csp_tag0_p(b, al_at_c<6>(cx))))) {
      return xav_a64_csp_gset(st, d, al_sym("tag0"));
    } else {
      return xav_a64_csp_step_mem(st, ins, j, cx);
    }
  } else if (al_equal(xar_case_k, al_sym("adr-ldr-x"))) {
    const auto sym = xav_i2(ins);
    if (al_equal(sym, "rt_val_t")) {
      return xav_a64_csp_gset(st, d, al_cons(al_sym("k"), int64_t{15}));
    } else if (al_is_str(sym) &&
      (al_equal(sym, "rt_val_empty_str") ||
        al_truthy(xav_str_starts_with_p(sym, "xsym_")) ||
        al_truthy(xav_str_starts_with_p(sym, "xq_")) ||
        al_truthy(xav_str_starts_with_p(sym, "xbig_")))) {
      return xav_a64_csp_gset(st, d, al_sym("gcok"));
    } else {
      return xav_a64_csp_step_mem(st, ins, j, cx);
    }
  } else if (al_equal(xar_case_k, al_sym("adr-lbl-add"))) {
    const auto sym = xav_i2(ins);
    if (al_is_str(sym) &&
      al_truthy(xav_str_starts_with_p(sym, "xstr_")) &&
      al_equal(xav_i3(ins), int64_t{2})) {
      return xav_a64_csp_gset(st, d, al_sym("gcok"));
    } else {
      return xav_a64_csp_step_mem(st, ins, j, cx);
    }
  } else if (al_equal(xar_case_k, al_sym("movz"))) {
    return xav_a64_csp_gset(
      st,
      d,
      al_cons(al_sym("k"), al_shl(xav_i2(ins), al_fx_mul(int64_t{16}, xav_i3(ins))))
    );
  } else if (al_equal(xar_case_k, al_sym("movn"))) {
    return xav_a64_csp_gset(
      st,
      d,
      al_cons(al_sym("k"), al_fx_sub(int64_t{-1}, al_shl(xav_i2(ins), al_fx_mul(int64_t{16}, xav_i3(ins)))))
    );
  } else if (al_equal(xar_case_k, al_sym("ubfm"))) {
    const auto c = xav_a64_csp_gtok(st, xav_i2(ins), false);
    if ((!xav_a64_csp_frame_tok_p(c)) &&
      (!al_truthy(xav_a64_csp_tc_tok_p(c))) &&
      (!(al_truthy(xav_a64_csp_ptr_src_p(c, al_at_c<2>(cx), al_at_c<6>(cx))))) &&
      al_truthy(fixnump(xav_i3(ins))) &&
      al_truthy(fixnump(xav_i4(ins))) &&
      (xav_i3(ins) >= int64_t{1}) &&
      (xav_i3(ins) <= int64_t{61}) &&
      (xav_i4(ins) >= int64_t{0}) &&
      (xav_i4(ins) < xav_i3(ins))) {
      return xav_a64_csp_gset(st, d, al_sym("tag0"));
    } else {
      return xav_a64_csp_step_mem(st, ins, j, cx);
    }
  } else if (al_equal(xar_case_k, al_sym("csel"))) {
    return xav_a64_csp_gset(
      st,
      d,
      xav_a64_csp_csel_tok(
        xav_a64_csp_gtok(st, xav_i2(ins), false),
        xav_a64_csp_gtok(st, xav_i3(ins), false),
        al_at_c<6>(cx)
      )
    );
  } else if (al_equal(xar_case_k, al_sym("csneg"))) {
    const auto a = xav_a64_csp_gtok(st, xav_i2(ins), false);
    const auto b = xav_a64_csp_gtok(st, xav_i3(ins), false);
    if ((!xav_a64_csp_frame_tok_p(b)) &&
      (!al_truthy(xav_a64_csp_tc_tok_p(b))) &&
      (!(al_truthy(xav_a64_csp_ptr_src_p(b, al_at_c<2>(cx), al_at_c<6>(cx))))) &&
      al_truthy(xav_a64_csp_tag0_p(b, al_at_c<6>(cx)))) {
      return xav_a64_csp_gset(st, d, xav_a64_csp_csel_tok(a, al_sym("tag0"), al_at_c<6>(cx)));
    } else {
      return xav_a64_csp_step_mem(st, ins, j, cx);
    }
  } else if (al_equal(xar_case_k, al_sym("csinc")) || al_equal(xar_case_k, al_sym("csinv"))) {
    return xav_a64_csp_step_csop(op, st, ins, d, j, cx);
  } else if (al_equal(xar_case_k, al_sym("orr-r-lsl")) || al_equal(xar_case_k, al_sym("add-r-lsl")) || al_equal(xar_case_k, al_sym("sub-r-lsl")) || al_equal(xar_case_k, al_sym("eor-r-lsl")) || al_equal(xar_case_k, al_sym("and-r-lsl"))) {
    const auto a = xav_a64_csp_gtok(st, xav_i2(ins), false);
    const auto b = xav_a64_csp_gtok(st, xav_i3(ins), false);
    const auto sh = xav_i4(ins);
    if ((!xav_a64_csp_frame_tok_p(a)) &&
      (!xav_a64_csp_frame_tok_p(b)) &&
      (!al_truthy(xav_a64_csp_tc_tok_p(a))) &&
      (!al_truthy(xav_a64_csp_tc_tok_p(b))) &&
      (!(al_truthy(xav_a64_csp_ptr_src_p(a, al_at_c<2>(cx), al_at_c<6>(cx))))) &&
      (!(al_truthy(xav_a64_csp_ptr_src_p(b, al_at_c<2>(cx), al_at_c<6>(cx))))) &&
      al_truthy(fixnump(sh)) &&
      (sh >= int64_t{0}) &&
      (sh < int64_t{64})) {
      if ((al_eq(op, al_sym("add-r-lsl")) || al_eq(op, al_sym("sub-r-lsl"))) &&
        al_is_pair(a) &&
        al_eq(al_head(a), al_sym("k")) &&
        al_is_pair(b) &&
        al_eq(al_head(b), al_sym("k")) &&
        (sh < int64_t{60})) {
        return xav_a64_csp_gset(
          st,
          d,
          al_cons(al_sym("k"), al_if(al_eq(op, al_sym("add-r-lsl")), [&]() { return al_fx_add(al_tail(a), al_shl(al_tail(b), sh)); }, [&]() { return al_fx_sub(al_tail(a), al_shl(al_tail(b), sh)); }))
        );
      } else if (((sh >= int64_t{3}) || al_truthy(xav_a64_csp_tag0_p(b, al_at_c<6>(cx)))) &&
        (al_eq(op, al_sym("and-r-lsl")) || al_truthy(xav_a64_csp_tag0_p(a, al_at_c<6>(cx))))) {
        return xav_a64_csp_gset(st, d, al_sym("tag0"));
      } else {
        return xav_a64_csp_step_mem(st, ins, j, cx);
      }
    } else {
      return xav_a64_csp_step_mem(st, ins, j, cx);
    }
  } else if (al_equal(xar_case_k, al_sym("and-bm")) || al_equal(xar_case_k, al_sym("orr-bm")) || al_equal(xar_case_k, al_sym("eor-bm"))) {
    const auto c = xav_a64_csp_gtok(st, xav_i2(ins), false);
    const auto m8 = al_and(
      fixnump(xav_i3(ins)),
      [&]() -> AlVal {
        return al_and(
          fixnump(xav_i4(ins)),
          [&]() -> AlVal {
            return ((xav_i3(ins) > int64_t{0}) &&
              (xav_i3(ins) <= int64_t{61}) &&
              (xav_i4(ins) >= int64_t{0}) &&
              (xav_i4(ins) < xav_i3(ins)));
          }
        );
      }
    );
    if (al_truthy(m8) &&
      (!xav_a64_csp_frame_tok_p(c)) &&
      (!al_truthy(xav_a64_csp_tc_tok_p(c))) &&
      (!(al_truthy(xav_a64_csp_ptr_src_p(c, al_at_c<2>(cx), al_at_c<6>(cx))))) &&
      (al_eq(op, al_sym("and-bm")) || al_truthy(xav_a64_csp_tag0_p(c, al_at_c<6>(cx))))) {
      return xav_a64_csp_gset(st, d, al_sym("tag0"));
    } else if (al_is_pair(c) &&
      al_eq(al_head(c), al_sym("k")) &&
      al_equal(xav_i3(ins), int64_t{0}) &&
      al_truthy(fixnump(xav_i4(ins))) &&
      (xav_i4(ins) >= int64_t{0}) &&
      (xav_i4(ins) < int64_t{60})) {
      const auto m = al_fx_sub(al_shl(int64_t{1}, al_fx_add(xav_i4(ins), int64_t{1})), int64_t{1});
      return xav_a64_csp_gset(
        st,
        d,
        al_cons(al_sym("k"), [&]() -> AlVal {
          const auto xar_case_k_2 = op;
          if (al_equal(xar_case_k_2, al_sym("and-bm"))) {
            return (al_tail(c) & m);
          } else if (al_equal(xar_case_k_2, al_sym("orr-bm"))) {
            return ((al_tail(c) & al_fx_sub(int64_t{-1}, m)) | m);
          } else {
            return (al_tail(c) ^ m);
          }
        }())
      );
    } else {
      return xav_a64_csp_step_mem(st, ins, j, cx);
    }
  } else if (al_equal(xar_case_k, al_sym("and-bm0")) || al_equal(xar_case_k, al_sym("orr-bm0")) || al_equal(xar_case_k, al_sym("eor-bm0"))) {
    const auto c = xav_a64_csp_gtok(st, xav_i2(ins), false);
    if (al_truthy(fixnump(xav_i3(ins))) &&
      al_truthy(fixnump(xav_i4(ins))) &&
      xav_a64_gc_bm0_fix_p(xav_i3(ins), xav_i4(ins)) &&
      (!xav_a64_csp_frame_tok_p(c)) &&
      (!al_truthy(xav_a64_csp_tc_tok_p(c))) &&
      (!(al_truthy(xav_a64_csp_ptr_src_p(c, al_at_c<2>(cx), al_at_c<6>(cx))))) &&
      (al_eq(op, al_sym("and-bm0")) || al_truthy(xav_a64_csp_tag0_p(c, al_at_c<6>(cx))))) {
      return xav_a64_csp_gset(st, d, al_sym("tag0"));
    } else {
      return xav_a64_csp_step_mem(st, ins, j, cx);
    }
  } else if (al_equal(xar_case_k, al_sym("orr-r")) || al_equal(xar_case_k, al_sym("eor-r")) || al_equal(xar_case_k, al_sym("and-r")) || al_equal(xar_case_k, al_sym("madd")) || al_equal(xar_case_k, al_sym("msub")) || al_equal(xar_case_k, al_sym("neg-r")) || al_equal(xar_case_k, al_sym("lslv"))) {
    const auto s1 = xav_a64_csp_step_tag0(st, ins, d, al_at_c<2>(cx), al_at_c<6>(cx));
    if (al_is_null(s1)) {
      return xav_a64_csp_step_mem(st, ins, j, cx);
    } else {
      return s1;
    }
  } else if (al_equal(xar_case_k, al_sym("movk"))) {
    const auto c = xav_a64_csp_gtok(st, d, false);
    return xav_a64_csp_gset(
      st,
      d,
      [&]() -> AlVal {
        if (al_is_pair(c) && al_eq(al_head(c), al_sym("k"))) {
          return al_cons(al_sym("k"), (al_fx_sub(al_tail(c), (al_tail(c) & al_shl(int64_t{65535}, al_fx_mul(int64_t{16}, xav_i3(ins))))) | al_shl(xav_i2(ins), al_fx_mul(int64_t{16}, xav_i3(ins)))));
        } else if (xav_a64_csp_frame_tok_p(c)) {
          return al_sym("fpu");
        } else if (al_truthy(xav_a64_csp_tc_tok_p(c))) {
          return al_sym("tcu");
        } else if (al_truthy(xav_a64_csp_ptr_src_p(c, al_at_c<2>(cx), al_at_c<6>(cx)))) {
          return al_cons(al_sym("dp"), al_tail(fr));
        } else {
          return fr;
        }
      }()
    );
  } else if (al_equal(xar_case_k, al_sym("fmov-dd")) || al_equal(xar_case_k, al_sym("v-mov"))) {
    return al_put(st, al_fx_add(int64_t{32}, d), al_at(st, al_fx_add(int64_t{32}, xav_i2(ins))));
  } else if (al_equal(xar_case_k, al_sym("fmov-xd"))) {
    return xav_a64_csp_gset(st, d, al_at(st, al_fx_add(int64_t{32}, xav_i2(ins))));
  } else if (al_equal(xar_case_k, al_sym("fmov-dx"))) {
    return al_put(st, al_fx_add(int64_t{32}, d), xav_a64_csp_gtok(st, xav_i2(ins), false));
  } else if (al_equal(xar_case_k, al_sym("v-dup-gpr"))) {
    return al_put(st, al_fx_add(int64_t{32}, xav_i2(ins)), [&]() -> AlVal {
      const auto c = xav_a64_csp_gtok(st, xav_i3(ins), false);
      if (al_is_pair(c) && al_eq(al_head(c), al_sym("k"))) {
        return c;
      } else if (xav_a64_csp_frame_tok_p(c)) {
        return al_sym("fpu");
      } else if (al_truthy(xav_a64_csp_tc_tok_p(c))) {
        return al_sym("tcu");
      } else if (al_truthy(xav_a64_csp_ptr_src_p(c, al_at_c<2>(cx), al_at_c<6>(cx)))) {
        return al_cons(al_sym("dp"), al_tail(fr));
      } else {
        return fr;
      }
    }());
  } else if (al_equal(xar_case_k, al_sym("bl")) || al_equal(xar_case_k, al_sym("blr"))) {
    const auto ci = al_map_get_or(al_at_c<1>(cx), j, al_list(int64_t{8}, int64_t{8}, true));
    const auto s3 = xav_a64_csp_step_call(
      st,
      j,
      al_nth(int64_t{0}, ci),
      al_nth(int64_t{1}, ci),
      al_truthy(al_nth(int64_t{2}, ci)),
      al_at_c<2>(cx),
      al_at_c<3>(cx),
      al_narrow<AlMap>(al_map_get_or(al_at_c<5>(cx), j, AlMap{}))
    );
    if (al_eq(op, al_sym("bl")) && al_is_str(xav_i1(ins)) && xav_a64_gc_rt_fix_ret_p(xav_i1(ins))) {
      return al_put(s3, int64_t{0}, al_sym("tag0"));
    } else if (al_eq(op, al_sym("bl")) && al_truthy(xav_a64_csp_rt_val_ret_p(xav_i1(ins)))) {
      return al_put(s3, int64_t{0}, al_sym("gcok"));
    } else {
      return s3;
    }
  } else if (al_equal(xar_case_k, al_sym("stp-pre"))) {
    return xav_a64_csp_step_stp_pre(st, ins);
  } else if (al_equal(xar_case_k, al_sym("ldp-post"))) {
    return xav_a64_csp_step_ldp_post(st, ins, j, cx);
  } else if (al_equal(xar_case_k, al_sym("add-ext")) || al_equal(xar_case_k, al_sym("sub-ext"))) {
    if (al_equal(d, int64_t{31})) {
      return al_put(st, int64_t{31}, xav_a64_csp_tadd_r(
        xav_a64_csp_gtok(st, xav_i2(ins), true),
        xav_a64_csp_gtok(st, xav_i3(ins), false),
        al_eq(op, al_sym("sub-ext")),
        al_sym("unk"),
        al_at_c<6>(cx)
      ));
    } else {
      const auto src = xav_a64_gpr_val_read_mask(ins);
      return xav_a64_csp_write_fresh(
        st,
        xav_a64_gpr_write_mask(ins),
        int64_t{0},
        j,
        src,
        al_truthy(xav_a64_csp_mask_ptr_p(st, src, int64_t{0}, al_at_c<2>(cx), al_at_c<6>(cx)))
      );
    }
  } else {
    return xav_a64_csp_step_mem(st, ins, j, cx);
  }
}

/// Apply one checked `l.select` def anchor `(sl tk)` onto `s` using `s0[sl]` and arm `specs`: accepts a matching `csel`
/// or valid arm copy, clobbers a pure-variable heap-`val` `csel` with a definite wrong operand, and drops non-selects.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_apply_lsel(std::vector<AlVal> s, std::vector<AlVal> s0, int64_t sl, auto tk, auto src, std::vector<AlVal> specs, AlMap gcs, auto nm, auto kill_p) {
  const auto cur = al_at(s0, sl);
  const auto s1 = xav_a64_csp_kill_if(s, nm, kill_p, gcs);
  if (al_is_pair(cur) && al_eq(al_head(cur), al_sym("csel"))) {
    if (al_truthy(xav_a64_csp_sel_match_p(cur, specs, gcs))) {
      return al_put(s1, sl, tk);
    } else if ((!al_truthy(xav_a64_csp_specs_has_k_p(specs))) &&
      (al_truthy(xav_a64_csp_def_wrong_sel_op_p(al_nth(int64_t{1}, cur), specs, gcs)) ||
        al_truthy(xav_a64_csp_def_wrong_sel_op_p(al_nth(int64_t{2}, cur), specs, gcs)))) {
      return al_put(s1, sl, al_sym("clob"));
    } else {
      return s1;
    }
  } else if ((!al_is_null(src)) && al_truthy(xav_a64_csp_sel_op_ok_p(cur, specs, gcs))) {
    return al_put(s1, sl, tk);
  } else if ((!al_truthy(xav_a64_csp_specs_has_k_p(specs))) &&
    ((al_is_pair(cur) && al_eq(al_head(cur), al_sym("i"))) ||
      al_truthy(xav_a64_csp_dp_tok_p(cur)))) {
    return al_put(s1, sl, al_sym("clob"));
  } else {
    return s1;
  }
}

/// State after instruction `ins` at `j` with its checked def anchors applied: each `(token slot . root-p)` writes the token
/// into the slot (the anchor of an identity-class root first drops the name from every older copy).
/// An anchor on a register move or frame reload (xav-a64-csp-copy-src) also names the copied bits: when the source held a fresh word `(i . J)`, every copy of
/// that word takes the value's token (a pass may compute a value into a scratch register and move it to the RA's
/// register later, keeping a copy); when the source holds another AIR value, the move copies that value and the anchor
/// claim is dropped (conservative: the claimed value is then just not held there).
/// Exact machine-computed constant map `kmap` (GPR 0..30 -> 64-bit constant) after `ins` stepped `st` -> `s0`.
/// Clears every GPR written by `ins` (plus x0..x18/x30 on calls and x16/x17 on labels), then records exact `(k . c)`
/// constants computed by `xav-a64-csp-step-raw` or copied via `mov-rr`.
// local
[[nodiscard]] AlMap xav_a64_csp_step_kmap(std::vector<AlVal> st, std::vector<AlVal> s0, std::vector<AlVal> ins) {
  const auto km0 = al_at(st, int64_t{66});
  const auto op = al_head(ins);
  const auto wm = [&]() -> AlVal {
    if (al_truthy(al_member(op, sexp(al_sym("bl"), al_sym("blr"))))) {
      return int64_t{1074266111};
    } else if (al_eq(op, al_sym("lbl"))) {
      return int64_t{196608};
    } else {
      return xav_a64_gpr_write_mask(ins);
    }
  }();
  const auto km1 = [&]() -> AlVal {
    if ((al_len(km0) == int64_t{0}) || (wm == int64_t{0})) {
      return km0;
    } else {
      return al_map_fold([=](AlMap m, int64_t r, auto c) -> AlMap {
        if (!((wm & xav_bit(r)) == int64_t{0})) {
          return m;
        } else {
          return al_put(m, r, c);
        }
      }, AlMap{}, km0);
    }
  }();
  const auto d = xav_i1(ins);
  if (al_truthy(fixnump(d)) &&
    (d >= int64_t{0}) &&
    (d < int64_t{31}) &&
    (!(al_truthy(al_member(op, sexp(al_sym("bl"), al_sym("blr"), al_sym("lbl")))))) &&
    (!((wm & xav_bit(d)) == int64_t{0}))) {
    const auto t0 = al_at(s0, d);
    if (al_is_pair(t0) && al_eq(al_head(t0), al_sym("k")) && al_truthy(fixnump(al_tail(t0)))) {
      return al_put(km1, d, al_tail(t0));
    } else if (al_eq(op, al_sym("mov-rr")) && al_truthy(fixnump(xav_i2(ins))) && al_has(km0, xav_i2(ins))) {
      return al_put(km1, d, al_get(km0, xav_i2(ins)));
    } else {
      return km1;
    }
  } else {
    return km1;
  }
}

// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_step(std::vector<AlVal> st, std::vector<AlVal> ins, int64_t j, std::vector<AlVal> cx) {
  const auto s0 = xav_a64_csp_step_raw(st, ins, j, cx);
  const auto nm = al_map_get_or(al_at_c<4>(cx), j, nullptr);
  const auto s1 = [&]() -> AlVal {
    if (al_is_null(nm)) {
      return s0;
    } else {
      return xav_list_fold(
        [=](std::vector<AlVal> s, auto pr) -> std::vector<AlVal> {
          return xav_a64_csp_subst_tok(
            xav_a64_csp_kill(s, al_tail(al_tail(pr)), al_at_c<6>(cx)),
            al_head(pr),
            al_tail(pr)
          );
        },
        s0,
        nm
      );
    }
  }();
  const auto s2 = xav_list_fold(
    [=](std::vector<AlVal> s, auto d) -> std::vector<AlVal> {
      const auto sl = al_head(al_tail(d));
      const auto src = xav_a64_csp_copy_src(st, ins, sl);
      const auto tk = [&]() -> AlVal {
        if (al_truthy(xav_a64_csp_tag0_p(al_at(s0, sl), al_at_c<6>(cx))) &&
          al_is_pair(al_head(d)) &&
          al_truthy(al_member(al_head(al_head(d)), sexp(al_sym("v"), al_sym("w"))))) {
          return al_cons(al_sym("f0"), al_tail(al_head(d)));
        } else {
          return al_head(d);
        }
      }();
      const auto specs = al_if(((al_len(cx) > int64_t{7}) && al_is_pair(al_head(d))), [&]() { return al_map_get_or(al_at_c<7>(cx), al_tail(al_head(d)), nullptr); }, [&]() { return nullptr; });
      if (xav_a64_csp_frame_tok_p(al_at(s0, sl)) || al_truthy(xav_a64_csp_tc_tok_p(al_at(s0, sl)))) {
        return s;
      } else if (al_is_pair(specs)) {
        return xav_a64_csp_apply_lsel(
          s,
          s0,
          sl,
          tk,
          src,
          specs,
          al_at_c<6>(cx),
          al_tail(al_head(d)),
          al_tail(al_tail(d))
        );
      } else if (al_is_pair(xav_a64_csp_tnames(src))) {
        return s;
      } else if (al_is_pair(src) && al_eq(al_head(src), al_sym("i"))) {
        return xav_a64_csp_subst_tok(
          al_put(xav_a64_csp_kill_if(s, al_tail(al_head(d)), al_tail(al_tail(d)), al_at_c<6>(cx)), sl, tk),
          src,
          tk
        );
      } else {
        return al_put(xav_a64_csp_kill_if(s, al_tail(al_head(d)), al_tail(al_tail(d)), al_at_c<6>(cx)), sl, tk);
      }
    },
    s1,
    al_map_get_or(al_at_c<0>(cx), j, nullptr)
  );
  const auto km = xav_a64_csp_step_kmap(st, s0, ins);
  if (al_eq(km, al_at(s2, int64_t{66}))) {
    return s2;
  } else {
    return al_put(s2, int64_t{66}, km);
  }
}

/// `st` with the value name `nm` dropped from every word (a def anchor of `nm` redefines it: older copies hold an older
/// instance's bits, preserving `fxk`/`gcok` GC-safety when the last name of a GC-safe token is dropped).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_kill(std::vector<AlVal> st, auto nm, AlMap gcs) {
  const auto rn = [=](auto x) -> AlVal {
    if (xav_a64_csp_tok_has_p(x, nm)) {
      const auto r = xav_a64_csp_tmk(
        al_head(x),
        xav_list_fold(
          [=](std::vector<AlVal> a, auto n) -> std::vector<AlVal> {
            if (al_equal(n, nm)) {
              return a;
            } else {
              return al_cons(n, a);
            }
          },
          nullptr,
          xav_a64_csp_tnames(x)
        )
      );
      if ((!(al_eq(r, al_sym("unk")))) &&
        ((!(al_truthy(xav_a64_csp_dp_join_p(x, gcs)))) || al_truthy(xav_a64_csp_dp_join_p(r, gcs)))) {
        return r;
      } else if (al_truthy(xav_a64_csp_tag0_p(x, gcs))) {
        return al_sym("tag0");
      } else if (xav_a64_csp_fxk_p(x, gcs)) {
        return al_sym("fxk");
      } else if (xav_a64_csp_gc_safe_p(x, gcs)) {
        return al_sym("gcok");
      } else {
        return al_sym("unk");
      }
    } else {
      return x;
    }
  };
  const auto s1 = xav_a64_csp_st_map_regs(st, int64_t{0}, rn);
  const auto m0 = al_at_c<64>(s1);
  const auto m1 = al_map_fold([=](AlMap m, int64_t k, auto t1) -> AlMap {
    const auto t2 = rn(t1);
    if (al_eq(t2, t1)) {
      return m;
    } else {
      return al_put(m, k, t2);
    }
  }, m0, m0);
  if (al_eq(m1, m0)) {
    return s1;
  } else {
    return al_put(s1, int64_t{64}, m1);
  }
}

/// `st` with `nm` dropped (xav-a64-csp-kill) when `kill-p` (an anchor of the identity class's root itself; a copy's
/// anchor names the same bits).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_kill_if(std::vector<AlVal> st, auto nm, auto kill_p, AlMap gcs) {
  if (al_truthy(kill_p)) {
    return xav_a64_csp_kill(st, nm, gcs);
  } else {
    return st;
  }
}

/// `st` with every word holding token `from` set to `to`.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_subst_tok(std::vector<AlVal> st, auto from, auto to) {
  const auto rn = [=](auto x) -> AlVal {
    if (al_equal(x, from)) {
      return to;
    } else {
      return x;
    }
  };
  const auto s1 = xav_a64_csp_st_map_regs(st, int64_t{0}, rn);
  const auto m0 = al_at_c<64>(s1);
  const auto m1 = al_map_fold([=](AlMap m, int64_t k, auto t1) -> AlMap {
    const auto t2 = rn(t1);
    if (al_eq(t2, t1)) {
      return m;
    } else {
      return al_put(m, k, t2);
    }
  }, m0, m0);
  if (al_eq(m1, m0)) {
    return s1;
  } else {
    return al_put(s1, int64_t{64}, m1);
  }
}

/// Token a copying instruction `ins` copies in state `st`: the source of a register move, or the frame word of an 8-byte
/// load through a frame address (a reload); nil for any other instruction.
// local
[[nodiscard]] AlVal xav_a64_csp_copy_src(std::vector<AlVal> st, std::vector<AlVal> ins, int64_t sl) {
  const auto xar_case_k = al_head(ins);
  if (al_equal(xar_case_k, al_sym("mov-rr"))) {
    return xav_a64_csp_gtok(st, xav_i2(ins), true);
  } else if (al_equal(xar_case_k, al_sym("fmov-xd")) || al_equal(xar_case_k, al_sym("fmov-dd")) || al_equal(xar_case_k, al_sym("v-mov"))) {
    return al_at(st, al_fx_add(int64_t{32}, xav_i2(ins)));
  } else if (al_equal(xar_case_k, al_sym("fmov-dx"))) {
    return xav_a64_csp_gtok(st, xav_i2(ins), false);
  } else if (al_equal(xar_case_k, al_sym("ldur-x")) || al_equal(xar_case_k, al_sym("ldr-x")) || al_equal(xar_case_k, al_sym("ldur-d")) || al_equal(xar_case_k, al_sym("ldr-d"))) {
    const auto b = xav_a64_csp_gtok(st, xav_i2(ins), true);
    if (al_is_pair(b) && al_eq(al_head(b), al_sym("f")) && al_truthy(fixnump(xav_i3(ins)))) {
      return al_map_get_or(al_at_c<64>(st), al_fx_add(al_tail(b), al_head(al_tail(xav_a64_csp_load_span(ins)))), al_at(st, int64_t{65}));
    } else {
      return nullptr;
    }
  } else if (al_equal(xar_case_k, al_sym("ldp-off"))) {
    const auto b = xav_a64_csp_gtok(st, xav_i3(ins), true);
    if (al_is_pair(b) && al_eq(al_head(b), al_sym("f")) && al_truthy(fixnump(xav_i4(ins)))) {
      const auto lo = al_fx_add(al_tail(b), al_head(al_tail(xav_a64_csp_load_span(ins))));
      if (al_equal(sl, xav_i1(ins))) {
        return al_map_get_or(al_at_c<64>(st), lo, al_at(st, int64_t{65}));
      } else if (al_equal(sl, xav_i2(ins))) {
        return al_map_get_or(al_at_c<64>(st), al_fx_add(lo, int64_t{8}), al_at(st, int64_t{65}));
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// True when runtime helper `tgt` always returns a tagged fixnum (`(w & 7) == 0`) in `x0`.
[[nodiscard]] bool xav_a64_gc_rt_fix_ret_p(std::string tgt) {
  return (al_equal(tgt, "rt_b_len") ||
    al_equal(tgt, "rt_b_length") ||
    al_equal(tgt, "rt_b_string_length") ||
    al_equal(tgt, "rt_b_vec_len") ||
    al_equal(tgt, "rt_b_u8_vec_len") ||
    al_equal(tgt, "rt_b_i64_vec_len") ||
    al_equal(tgt, "rt_b_f64_vec_len") ||
    al_equal(tgt, "rt_b_i32_vec_len") ||
    al_equal(tgt, "rt_b_f32_vec_len") ||
    al_equal(tgt, "rt_b_map_len") ||
    al_equal(tgt, "rt_b_slice_len") ||
    al_equal(tgt, "rt_b_strbuf_len") ||
    al_equal(tgt, "rt_b_u8_vec_ref") ||
    al_equal(tgt, "rt_b_i32_vec_ref") ||
    al_equal(tgt, "rt_b_char_code") ||
    al_equal(tgt, "rt_b_char_code_at") ||
    al_equal(tgt, "rt_b_bytes_byte") ||
    al_equal(tgt, "rt_b_bytes_u16_at") ||
    al_equal(tgt, "rt_b_bytes_u32_at") ||
    al_equal(tgt, "rt_b_bytes_find_byte") ||
    al_equal(tgt, "rt_b_bytes_find_byte_in") ||
    al_equal(tgt, "rt_b_bytes_find_json_special") ||
    al_equal(tgt, "rt_b_bytes_find_html_special") ||
    al_equal(tgt, "rt_b_bytes_skip_ws") ||
    al_equal(tgt, "rt_b_bytes_skip_json_ws") ||
    al_equal(tgt, "rt_b_bytes_scan_atom") ||
    al_equal(tgt, "rt_b_bytes_crc32c") ||
    al_equal(tgt, "rt_b_string_find") ||
    al_equal(tgt, "rt_b_string_index_of") ||
    al_equal(tgt, "rt_ext_bytes_len") ||
    al_equal(tgt, "rt_ext_bytes_u8_at") ||
    al_equal(tgt, "rt_ext_bytes_u16_at") ||
    al_equal(tgt, "rt_ext_bytes_u32_at") ||
    al_equal(tgt, "rt_ext_bytes_crc32c") ||
    al_equal(tgt, "rt_ext_bytes_cmp_str_range") ||
    al_equal(tgt, "rt_mut_bytes_len") ||
    al_equal(tgt, "rt_mut_bytes_u8_at") ||
    al_equal(tgt, "rt_mut_bytes_u16_at") ||
    al_equal(tgt, "rt_mut_bytes_u32_at") ||
    al_equal(tgt, "rt_b_i64_popcnt") ||
    al_equal(tgt, "rt_b_i64_ctz") ||
    al_equal(tgt, "rt_b_i64_clz") ||
    al_truthy(xav_str_starts_with_p(tgt, "rt_b_fx_")));
}

/// Mark multi-value `call`/`call.u` destinations `dsts[i]` whose lane `i < 8` is set in callee fixnum mask `cm`.
[[nodiscard]] XaiStrSet xav_a64_gc_mv_call_fix(auto dsts, int64_t i, int64_t cm, XaiStrSet acc) {
  if ((!al_is_pair(dsts)) || (i >= int64_t{8}) || (cm == int64_t{0})) {
    return acc;
  } else {
    const auto d = al_head(dsts);
    const auto dnm = al_if(al_is_pair(d), [&]() { return xav_air_id(al_head(d)); }, [&]() { return nullptr; });
    const auto dty = al_if((al_is_pair(d) && al_is_pair(al_tail(d))), [&]() { return xav_air_id(al_nth(int64_t{1}, d)); }, [&]() { return ""; });
    const auto hit = (al_is_str(dnm) && al_equal(dty, "val") && (!((cm & xav_bit(i)) == int64_t{0})));
    return xav_a64_gc_mv_call_fix(
      al_tail(dsts),
      al_fx_add(i, int64_t{1}),
      cm,
      al_if(al_truthy(hit), [&]() { return al_put(acc, dnm, true); }, [&]() { return acc; })
    );
  }
}

/// Scan prologue/preheader `imap[k..lim)` tracking regs/slots holding `rstr` (`sp` set: reg `0..29` or `1000-off` for
/// `[x29+off]`) and regs/slots holding `sat_sub([rstr + 6], slack)` (`lm` map: key -> slack `>= 0`).
// local
[[nodiscard]] XaiIntIntMap xav_a64_bcs_scan_len(std::vector<AlVal> imap, int64_t k, int64_t lim, XaiIntIntMap sp, XaiIntIntMap lm) {
  if (k >= lim) {
    return lm;
  } else {
    const auto ins = al_at(imap, k);
    const auto op = al_head(ins);
    if (al_eq(op, al_sym("ldur-x")) &&
      al_equal(xav_i3(ins), int64_t{6}) &&
      al_truthy(fixnump(xav_i1(ins))) &&
      al_truthy(fixnump(xav_i2(ins))) &&
      al_has(sp, xav_i2(ins))) {
      return xav_a64_bcs_scan_len(
        imap,
        al_fx_add(k, int64_t{1}),
        lim,
        al_del(sp, xav_i1(ins)),
        al_put(lm, xav_i1(ins), int64_t{0})
      );
    } else if (al_eq(op, al_sym("ldur-x")) &&
      al_equal(xav_i2(ins), int64_t{29}) &&
      al_truthy(fixnump(xav_i1(ins))) &&
      al_truthy(fixnump(xav_i3(ins))) &&
      (xav_i3(ins) < int64_t{0})) {
      const auto d = xav_i1(ins);
      const auto sk = al_fx_sub(int64_t{1000}, xav_i3(ins));
      const auto sp1 = al_if(al_has(sp, sk), [&]() { return al_put(sp, d, int64_t{1}); }, [&]() { return al_del(sp, d); });
      const auto lm1 = al_if(al_has(lm, sk), [&]() { return al_put(lm, d, al_get(lm, sk)); }, [&]() { return al_del(lm, d); });
      return xav_a64_bcs_scan_len(imap, al_fx_add(k, int64_t{1}), lim, sp1, lm1);
    } else if (al_eq(op, al_sym("stur-x")) &&
      al_equal(xav_i2(ins), int64_t{29}) &&
      al_truthy(fixnump(xav_i1(ins))) &&
      al_truthy(fixnump(xav_i3(ins))) &&
      (xav_i3(ins) < int64_t{0})) {
      const auto s = xav_i1(ins);
      const auto sk = al_fx_sub(int64_t{1000}, xav_i3(ins));
      const auto sp1 = al_if(al_has(sp, s), [&]() { return al_put(sp, sk, int64_t{1}); }, [&]() { return al_del(sp, sk); });
      const auto lm1 = al_if(al_has(lm, s), [&]() { return al_put(lm, sk, al_get(lm, s)); }, [&]() { return al_del(lm, sk); });
      return xav_a64_bcs_scan_len(imap, al_fx_add(k, int64_t{1}), lim, sp1, lm1);
    } else if (al_eq(op, al_sym("ldp-off")) &&
      al_equal(xav_i3(ins), int64_t{29}) &&
      al_truthy(fixnump(xav_i4(ins))) &&
      (xav_i4(ins) < int64_t{0})) {
      const auto r0 = xav_i1(ins);
      const auto r1 = xav_i2(ins);
      const auto o0 = al_fx_mul(int64_t{8}, xav_i4(ins));
      const auto k0 = al_fx_sub(int64_t{1000}, o0);
      const auto k1 = al_fx_sub(int64_t{1000}, al_fx_add(o0, int64_t{8}));
      const auto sp0 = al_if(al_has(sp, k0), [&]() { return al_put(sp, r0, int64_t{1}); }, [&]() { return al_del(sp, r0); });
      const auto sp1 = al_if(al_has(sp, k1), [&]() { return al_put(sp0, r1, int64_t{1}); }, [&]() { return al_del(sp0, r1); });
      const auto lm0 = al_if(al_has(lm, k0), [&]() { return al_put(lm, r0, al_get(lm, k0)); }, [&]() { return al_del(lm, r0); });
      const auto lm1 = al_if(al_has(lm, k1), [&]() { return al_put(lm0, r1, al_get(lm, k1)); }, [&]() { return al_del(lm0, r1); });
      return xav_a64_bcs_scan_len(imap, al_fx_add(k, int64_t{1}), lim, sp1, lm1);
    } else if (al_eq(op, al_sym("stp-off")) &&
      al_equal(xav_i3(ins), int64_t{29}) &&
      al_truthy(fixnump(xav_i4(ins))) &&
      (xav_i4(ins) < int64_t{0})) {
      const auto r0 = xav_i1(ins);
      const auto r1 = xav_i2(ins);
      const auto o0 = al_fx_mul(int64_t{8}, xav_i4(ins));
      const auto k0 = al_fx_sub(int64_t{1000}, o0);
      const auto k1 = al_fx_sub(int64_t{1000}, al_fx_add(o0, int64_t{8}));
      const auto sp0 = al_if(al_has(sp, r0), [&]() { return al_put(sp, k0, int64_t{1}); }, [&]() { return al_del(sp, k0); });
      const auto sp1 = al_if(al_has(sp, r1), [&]() { return al_put(sp0, k1, int64_t{1}); }, [&]() { return al_del(sp0, k1); });
      const auto lm0 = al_if(al_has(lm, r0), [&]() { return al_put(lm, k0, al_get(lm, r0)); }, [&]() { return al_del(lm, k0); });
      const auto lm1 = al_if(al_has(lm, r1), [&]() { return al_put(lm0, k1, al_get(lm, r1)); }, [&]() { return al_del(lm0, k1); });
      return xav_a64_bcs_scan_len(imap, al_fx_add(k, int64_t{1}), lim, sp1, lm1);
    } else if (al_eq(op, al_sym("mov-rr")) &&
      al_truthy(fixnump(xav_i1(ins))) &&
      al_truthy(fixnump(xav_i2(ins)))) {
      const auto d = xav_i1(ins);
      const auto s = xav_i2(ins);
      const auto sp1 = al_if(al_has(sp, s), [&]() { return al_put(sp, d, int64_t{1}); }, [&]() { return al_del(sp, d); });
      const auto lm1 = al_if(al_has(lm, s), [&]() { return al_put(lm, d, al_get(lm, s)); }, [&]() { return al_del(lm, d); });
      return xav_a64_bcs_scan_len(imap, al_fx_add(k, int64_t{1}), lim, sp1, lm1);
    } else if (al_eq(op, al_sym("csel")) &&
      al_equal(xav_i3(ins), int64_t{31}) &&
      ((al_equal(xav_i4(ins), "cs") &&
          (k >= int64_t{2}) &&
          al_truthy([&]() -> AlVal {
            const auto i1 = al_at(imap, al_fx_sub(k, int64_t{1}));
            const auto i2 = al_at(imap, al_fx_sub(k, int64_t{2}));
            return al_and(
              al_eq(al_head(i1), al_sym("sub-i")),
              [&]() -> AlVal {
                return al_and(
                  al_equal(xav_i1(i1), xav_i2(ins)),
                  [&]() -> AlVal {
                    return al_and(
                      fixnump(xav_i3(i1)),
                      [&]() -> AlVal {
                        return ((xav_i3(i1) > int64_t{0}) &&
                          al_eq(al_head(i2), al_sym("cmp-i")) &&
                          al_equal(xav_i1(i2), xav_i2(i1)) &&
                          al_equal(xav_i2(i2), xav_i3(i1)) &&
                          al_has(lm, xav_i2(i1)));
                      }
                    );
                  }
                );
              }
            );
          }())) ||
        (al_equal(xav_i4(ins), "ne") &&
          (k >= int64_t{4}) &&
          al_truthy([&]() -> AlVal {
            const auto i1 = al_at(imap, al_fx_sub(k, int64_t{1}));
            const auto i2 = al_at(imap, al_fx_sub(k, int64_t{2}));
            const auto i3 = al_at(imap, al_fx_sub(k, int64_t{3}));
            const auto i4 = al_at(imap, al_fx_sub(k, int64_t{4}));
            return al_and(
              al_eq(al_head(i1), al_sym("cmp-i")),
              [&]() -> AlVal {
                return al_and(
                  al_equal(xav_i2(i1), int64_t{0}),
                  [&]() -> AlVal {
                    return al_and(
                      al_eq(al_head(i3), al_sym("cset")),
                      [&]() -> AlVal {
                        return al_and(
                          al_equal(xav_i1(i3), xav_i1(i1)),
                          [&]() -> AlVal {
                            return al_and(
                              al_equal(xav_i2(i3), "cs"),
                              [&]() -> AlVal {
                                return al_and(
                                  al_eq(al_head(i2), al_sym("sub-i")),
                                  [&]() -> AlVal {
                                    return al_and(
                                      al_equal(xav_i1(i2), xav_i2(ins)),
                                      [&]() -> AlVal {
                                        return al_and(
                                          fixnump(xav_i3(i2)),
                                          [&]() -> AlVal {
                                            return ((xav_i3(i2) > int64_t{0}) &&
                                              al_eq(al_head(i4), al_sym("cmp-i")) &&
                                              al_equal(xav_i1(i4), xav_i2(i2)) &&
                                              al_equal(xav_i2(i4), xav_i3(i2)) &&
                                              al_has(lm, xav_i2(i2)));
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
          }())))) {
      const auto d = xav_i1(ins);
      const auto subi = al_at(imap, al_if(al_equal(xav_i4(ins), "cs"), [&]() { return al_fx_sub(k, int64_t{1}); }, [&]() { return al_fx_sub(k, int64_t{2}); }));
      const auto sl = al_fx_add(al_get(lm, xav_i2(subi)), xav_i3(subi));
      return xav_a64_bcs_scan_len(
        imap,
        al_fx_add(k, int64_t{1}),
        lim,
        al_del(sp, d),
        al_put(lm, d, sl)
      );
    } else if (al_truthy([&]() -> AlVal {
      const auto xar_case_k = op;
      if (al_equal(xar_case_k, al_sym("bl")) || al_equal(xar_case_k, al_sym("blr"))) {
        return true;
      } else {
        return nullptr;
      }
    }())) {
      return xav_a64_bcs_scan_len(
        imap,
        al_fx_add(k, int64_t{1}),
        lim,
        xav_a64_bcs_del_caller(sp, int64_t{0}),
        xav_a64_bcs_del_caller(lm, int64_t{0})
      );
    } else {
      const auto wm = xav_a64_gpr_write_mask(ins);
      return xav_a64_bcs_scan_len(
        imap,
        al_fx_add(k, int64_t{1}),
        lim,
        xav_a64_bcs_del_mask(sp, wm, int64_t{0}),
        xav_a64_bcs_del_mask(lm, wm, int64_t{0})
      );
    }
  }
}

/// Delete caller-saved GPR keys `0..18` from `m`.
// local
[[nodiscard]] XaiIntIntMap xav_a64_bcs_del_caller(XaiIntIntMap m, int64_t r) {
  if (r >= int64_t{19}) {
    return m;
  } else {
    return xav_a64_bcs_del_caller(
      al_if(al_has(m, r), [&]() { return al_del(m, r); }, [&]() { return m; }),
      al_fx_add(r, int64_t{1})
    );
  }
}

/// Delete GPR keys `0..29` set in bitmask `wm` from `m`.
// local
[[nodiscard]] XaiIntIntMap xav_a64_bcs_del_mask(XaiIntIntMap m, int64_t wm, int64_t r) {
  if ((wm == int64_t{0}) || (r >= int64_t{30})) {
    return m;
  } else if (!((wm & xav_bit(r)) == int64_t{0})) {
    return xav_a64_bcs_del_mask(
      al_if(al_has(m, r), [&]() { return al_del(m, r); }, [&]() { return m; }),
      wm,
      al_fx_add(r, int64_t{1})
    );
  } else {
    return xav_a64_bcs_del_mask(m, wm, al_fx_add(r, int64_t{1}));
  }
}

/// Scan backward `imap[j..lim)` (stopping on any write to `rlen`, label, or call) for `(ldur-x rlen 29 off)` in `lm`.
// local
[[nodiscard]] int64_t xav_a64_bcs_find_rlen_ld(std::vector<AlVal> imap, int64_t j, int64_t lim, int64_t rlen, XaiIntIntMap lm) {
  if (j < lim) {
    return int64_t{-1};
  } else {
    const auto p = al_at(imap, j);
    const auto op = al_head(p);
    if (al_eq(op, al_sym("ldur-x")) &&
      al_equal(xav_i1(p), rlen) &&
      al_equal(xav_i2(p), int64_t{29}) &&
      al_truthy(fixnump(xav_i3(p))) &&
      (xav_i3(p) < int64_t{0}) &&
      al_has(lm, al_fx_sub(int64_t{1000}, xav_i3(p)))) {
      return al_narrow<int64_t>(al_get(lm, al_fx_sub(int64_t{1000}, xav_i3(p))));
    } else if (al_truthy([&]() -> AlVal {
      const auto xar_case_k = op;
      if (al_equal(xar_case_k, al_sym("lbl")) || al_equal(xar_case_k, al_sym("bl")) || al_equal(xar_case_k, al_sym("blr")) || al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("b-far")) || al_equal(xar_case_k, al_sym("ret")) || al_equal(xar_case_k, al_sym("br")) || al_equal(xar_case_k, al_sym("brk"))) {
        return true;
      } else {
        return nullptr;
      }
    }())) {
      return int64_t{-1};
    } else if (!((xav_a64_gpr_write_mask(p) & xav_bit(rlen)) == int64_t{0})) {
      return int64_t{-1};
    } else {
      return xav_a64_bcs_find_rlen_ld(imap, al_fx_sub(j, int64_t{1}), lim, rlen, lm);
    }
  }
}

/// Resolve string-length slack (`>= 0`) of register `rlen` at `imap[k]` using `lm` (directly or via `(ldur-x rlen 29 off)`).
// local
[[nodiscard]] int64_t xav_a64_bcs_rlen_slack(std::vector<AlVal> imap, int64_t k, int64_t rlen, XaiIntIntMap lm) {
  if (al_has(lm, rlen)) {
    return al_narrow<int64_t>(al_get(lm, rlen));
  } else {
    return xav_a64_bcs_find_rlen_ld(
      imap,
      al_fx_sub(k, int64_t{1}),
      al_if((al_fx_sub(k, int64_t{10}) > int64_t{0}), [&]() { return al_fx_sub(k, int64_t{10}); }, [&]() { return int64_t{0}; }),
      rlen,
      lm
    );
  }
}

/// Find the tagged fixnum source register `rfix` of `(sbfm didx rfix 3 63)` in `imap[j..lim)` without overwriting `didx`.
// local
[[nodiscard]] int64_t xav_a64_bcs_fix_src(std::vector<AlVal> imap, int64_t j, int64_t lim, int64_t didx) {
  if (j < lim) {
    return int64_t{-1};
  } else {
    const auto ins = al_at(imap, j);
    const auto op = al_head(ins);
    if (al_eq(op, al_sym("sbfm")) &&
      al_equal(xav_i1(ins), didx) &&
      al_equal(xav_i3(ins), int64_t{3}) &&
      al_equal(xav_i4(ins), int64_t{63}) &&
      al_truthy(fixnump(xav_i2(ins))) &&
      (xav_i2(ins) >= int64_t{0}) &&
      (xav_i2(ins) < int64_t{28})) {
      return xav_i2(ins);
    } else if (al_truthy([&]() -> AlVal {
      const auto xar_case_k = op;
      if (al_equal(xar_case_k, al_sym("lbl")) || al_equal(xar_case_k, al_sym("bl")) || al_equal(xar_case_k, al_sym("blr")) || al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("b-far")) || al_equal(xar_case_k, al_sym("ret")) || al_equal(xar_case_k, al_sym("br")) || al_equal(xar_case_k, al_sym("brk"))) {
        return true;
      } else {
        return nullptr;
      }
    }())) {
      return int64_t{-1};
    } else if (!((xav_a64_gpr_write_mask(ins) & xav_bit(didx)) == int64_t{0})) {
      return int64_t{-1};
    } else {
      return xav_a64_bcs_fix_src(imap, al_fx_sub(j, int64_t{1}), lim, didx);
    }
  }
}

/// Find sole branch targeting `lbl` in `imap[k..n)` (`-1` if none, `-2` if multiple).
// local
[[nodiscard]] int64_t xav_a64_bcs_sole_br(std::vector<AlVal> imap, int64_t k, int64_t n, AlVal lbl, int64_t found) {
  if (k >= n) {
    return found;
  } else {
    const auto ins = al_at(imap, k);
    const auto op = al_head(ins);
    const auto tg = [&]() -> AlVal {
      const auto xar_case_k = op;
      if (al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("b-far"))) {
        return xav_i1(ins);
      } else if (al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("bcond-far")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbnz"))) {
        return xav_i2(ins);
      } else if (al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbnz"))) {
        return xav_i3(ins);
      } else {
        return nullptr;
      }
    }();
    if ((!al_is_null(tg)) && al_equal(tg, lbl)) {
      if (found >= int64_t{0}) {
        return int64_t{-2};
      } else {
        return xav_a64_bcs_sole_br(imap, al_fx_add(k, int64_t{1}), n, lbl, k);
      }
    } else {
      return xav_a64_bcs_sole_br(imap, al_fx_add(k, int64_t{1}), n, lbl, found);
    }
  }
}

/// Scan backward `j..lim` for `(cmp-r didx rlen); (bcond "cs" _)` (and optional `+M` high-byte check) proving
/// `0 <= didx` and `didx + req < len(rstr)`. `has-lo` tracks `didx < len`, `max-m` tracks proved margin `>= req`.
// local
[[nodiscard]] bool xav_a64_bcs_find_chk(std::vector<AlVal> imap, int64_t j, int64_t lim, int64_t didx, int64_t rfix, int64_t req, XaiIntIntMap lm, bool has_lo, int64_t max_m, bool allow_lbl) {
  if (has_lo && (max_m >= req)) {
    return true;
  } else if (j < lim) {
    return false;
  } else {
    const auto ins = al_at(imap, j);
    const auto op = al_head(ins);
    if (al_eq(op, al_sym("bcond")) &&
      al_equal(xav_i1(ins), "cs") &&
      (j > int64_t{0}) &&
      al_eq(al_head(al_at(imap, al_fx_sub(j, int64_t{1}))), al_sym("cmp-r")) &&
      al_truthy(fixnump(xav_i2(al_at(imap, al_fx_sub(j, int64_t{1})))))) {
      const auto ci = al_at(imap, al_fx_sub(j, int64_t{1}));
      const auto r1 = xav_i1(ci);
      const auto sl = xav_a64_bcs_rlen_slack(imap, al_fx_sub(j, int64_t{1}), xav_i2(ci), lm);
      const auto ak = [&]() -> AlVal {
        if ((j >= int64_t{3}) &&
          al_eq(al_head(al_at(imap, al_fx_sub(j, int64_t{2}))), al_sym("ldur-x")) &&
          al_equal(xav_i1(al_at(imap, al_fx_sub(j, int64_t{2}))), xav_i2(ci))) {
          return al_fx_sub(j, int64_t{3});
        } else {
          return al_fx_sub(j, int64_t{2});
        }
      }();
      if ((sl >= int64_t{0}) && al_equal(r1, didx)) {
        return xav_a64_bcs_find_chk(
          imap,
          al_fx_sub(j, int64_t{2}),
          lim,
          didx,
          rfix,
          req,
          lm,
          true,
          al_if((sl > max_m), [&]() { return sl; }, [&]() { return max_m; }),
          allow_lbl
        );
      } else if ((sl >= int64_t{0}) &&
        (ak >= int64_t{0}) &&
        al_eq(al_head(al_at(imap, ak)), al_sym("add-i")) &&
        al_equal(xav_i1(al_at(imap, ak)), r1) &&
        al_equal(xav_i2(al_at(imap, ak)), didx) &&
        al_truthy(fixnump(xav_i3(al_at(imap, ak)))) &&
        (xav_i3(al_at(imap, ak)) > int64_t{0})) {
        const auto m1 = al_fx_add(sl, xav_i3(al_at(imap, ak)));
        return xav_a64_bcs_find_chk(
          imap,
          al_fx_sub(ak, int64_t{1}),
          lim,
          didx,
          rfix,
          req,
          lm,
          has_lo,
          al_if((m1 > max_m), [&]() { return m1; }, [&]() { return max_m; }),
          allow_lbl
        );
      } else if ((sl >= int64_t{0}) &&
        (rfix >= int64_t{0}) &&
        (j >= int64_t{3}) &&
        al_eq(al_head(al_at(imap, al_fx_sub(j, int64_t{2}))), al_sym("sbfm")) &&
        al_equal(xav_i1(al_at(imap, al_fx_sub(j, int64_t{2}))), r1) &&
        al_equal(xav_i3(al_at(imap, al_fx_sub(j, int64_t{2}))), int64_t{3}) &&
        al_equal(xav_i4(al_at(imap, al_fx_sub(j, int64_t{2}))), int64_t{63}) &&
        al_eq(al_head(al_at(imap, al_fx_sub(j, int64_t{3}))), al_sym("add-i")) &&
        al_equal(xav_i1(al_at(imap, al_fx_sub(j, int64_t{3}))), xav_i2(al_at(imap, al_fx_sub(j, int64_t{2})))) &&
        al_equal(xav_i2(al_at(imap, al_fx_sub(j, int64_t{3}))), rfix) &&
        al_truthy(fixnump(xav_i3(al_at(imap, al_fx_sub(j, int64_t{3}))))) &&
        (xav_i3(al_at(imap, al_fx_sub(j, int64_t{3}))) > int64_t{0}) &&
        ((xav_i3(al_at(imap, al_fx_sub(j, int64_t{3}))) & int64_t{7}) == int64_t{0})) {
        const auto m1 = al_fx_add(sl, al_shr(xav_i3(al_at(imap, al_fx_sub(j, int64_t{3}))), int64_t{3}));
        return xav_a64_bcs_find_chk(
          imap,
          al_fx_sub(j, int64_t{4}),
          lim,
          didx,
          rfix,
          req,
          lm,
          has_lo,
          al_if((m1 > max_m), [&]() { return m1; }, [&]() { return max_m; }),
          allow_lbl
        );
      } else {
        return xav_a64_bcs_find_chk(
          imap,
          al_fx_sub(j, int64_t{1}),
          lim,
          didx,
          rfix,
          req,
          lm,
          has_lo,
          max_m,
          allow_lbl
        );
      }
    } else if (al_eq(op, al_sym("lbl")) && allow_lbl && (req == int64_t{0})) {
      return xav_a64_bcs_find_chk(
        imap,
        al_fx_sub(j, int64_t{1}),
        lim,
        didx,
        rfix,
        req,
        lm,
        has_lo,
        max_m,
        false
      );
    } else if (al_eq(op, al_sym("lbl")) &&
      allow_lbl &&
      (!has_lo) &&
      (max_m >= req) &&
      (j > int64_t{0}) &&
      al_truthy([&]() -> AlVal {
        const auto xar_case_k = al_head(al_at(imap, al_fx_sub(j, int64_t{1})));
        if (al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("b-far")) || al_equal(xar_case_k, al_sym("ret")) || al_equal(xar_case_k, al_sym("br")) || al_equal(xar_case_k, al_sym("brk"))) {
          return true;
        } else {
          return nullptr;
        }
      }())) {
      const auto pj = xav_a64_bcs_sole_br(imap, int64_t{0}, al_len(imap), xav_i1(ins), int64_t{-1});
      return ((pj > int64_t{0}) &&
        xav_a64_bcs_find_chk(
          imap,
          al_fx_sub(pj, int64_t{1}),
          al_if((al_fx_sub(pj, int64_t{12}) > int64_t{0}), [&]() { return al_fx_sub(pj, int64_t{12}); }, [&]() { return int64_t{0}; }),
          didx,
          int64_t{-1},
          int64_t{0},
          lm,
          false,
          int64_t{-1},
          false
        ));
    } else if (al_truthy([&]() -> AlVal {
      const auto xar_case_k = op;
      if (al_equal(xar_case_k, al_sym("lbl")) || al_equal(xar_case_k, al_sym("bl")) || al_equal(xar_case_k, al_sym("blr")) || al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("b-far")) || al_equal(xar_case_k, al_sym("ret")) || al_equal(xar_case_k, al_sym("br")) || al_equal(xar_case_k, al_sym("brk"))) {
        return true;
      } else {
        return nullptr;
      }
    }())) {
      return false;
    } else if (!((xav_a64_gpr_write_mask(ins) & xav_bit(didx)) == int64_t{0})) {
      if ((req == int64_t{0}) &&
        al_eq(op, al_sym("add-i")) &&
        al_equal(xav_i1(ins), didx) &&
        al_truthy(fixnump(xav_i2(ins))) &&
        al_truthy(fixnump(xav_i3(ins))) &&
        (xav_i3(ins) >= int64_t{1}) &&
        (xav_i3(ins) <= int64_t{8})) {
        return xav_a64_bcs_find_chk(
          imap,
          al_fx_sub(j, int64_t{1}),
          lim,
          xav_i2(ins),
          int64_t{-1},
          xav_i3(ins),
          lm,
          false,
          int64_t{-1},
          false
        );
      } else {
        return false;
      }
    } else {
      return xav_a64_bcs_find_chk(
        imap,
        al_fx_sub(j, int64_t{1}),
        lim,
        didx,
        rfix,
        req,
        lm,
        has_lo,
        max_m,
        allow_lbl
      );
    }
  }
}

/// Find `(add-i base rstr 13/14)` in `imap[j..lim)` without intervening write to `base` or call, returning `(values pos rstr off)`.
// local
[[nodiscard]] std::tuple<int64_t, int64_t, int64_t> xav_a64_bcs_find_base(std::vector<AlVal> imap, int64_t j, int64_t lim, int64_t base, int64_t w) {
  if (j < lim) {
    return std::make_tuple(int64_t{-1}, int64_t{-1}, int64_t{0});
  } else {
    const auto ins = al_at(imap, j);
    const auto op = al_head(ins);
    if (al_eq(op, al_sym("add-i")) &&
      al_equal(xav_i1(ins), base) &&
      al_truthy(fixnump(xav_i2(ins))) &&
      (xav_i2(ins) >= int64_t{0}) &&
      (xav_i2(ins) < int64_t{28}) &&
      (al_equal(xav_i3(ins), int64_t{14}) ||
        (al_equal(xav_i3(ins), int64_t{13}) && (w == int64_t{8})))) {
      return std::make_tuple(j, xav_i2(ins), xav_i3(ins));
    } else if (al_truthy([&]() -> AlVal {
      const auto xar_case_k = op;
      if (al_equal(xar_case_k, al_sym("bl")) || al_equal(xar_case_k, al_sym("blr")) || al_equal(xar_case_k, al_sym("ret")) || al_equal(xar_case_k, al_sym("br")) || al_equal(xar_case_k, al_sym("brk"))) {
        return true;
      } else {
        return nullptr;
      }
    }())) {
      return std::make_tuple(int64_t{-1}, int64_t{-1}, int64_t{0});
    } else if (!((xav_a64_gpr_write_mask(ins) & xav_bit(base)) == int64_t{0})) {
      return std::make_tuple(int64_t{-1}, int64_t{-1}, int64_t{0});
    } else {
      return xav_a64_bcs_find_base(imap, al_fx_sub(j, int64_t{1}), lim, base, w);
    }
  }
}

/// Find the entry register `s` copied into `rstr` via `(mov-rr rstr s)` or `(stur-x s 29 ssl)` in `imap[k..lim)`.
// local
[[nodiscard]] int64_t xav_a64_bcs_orig_reg(std::vector<AlVal> imap, int64_t k, int64_t lim, int64_t rstr, int64_t ssl) {
  if (k >= lim) {
    return int64_t{-1};
  } else {
    const auto ins = al_at(imap, k);
    const auto op = al_head(ins);
    if ((ssl == int64_t{0}) &&
      al_eq(op, al_sym("mov-rr")) &&
      al_equal(xav_i1(ins), rstr) &&
      al_truthy(fixnump(xav_i2(ins))) &&
      (xav_i2(ins) < int64_t{8})) {
      return xav_i2(ins);
    } else if ((ssl < int64_t{0}) &&
      al_eq(op, al_sym("stur-x")) &&
      al_equal(xav_i2(ins), int64_t{29}) &&
      al_equal(xav_i3(ins), ssl) &&
      al_truthy(fixnump(xav_i1(ins))) &&
      (xav_i1(ins) < int64_t{8})) {
      return xav_i1(ins);
    } else if ((ssl < int64_t{0}) &&
      al_eq(op, al_sym("stp-off")) &&
      al_equal(xav_i3(ins), int64_t{29}) &&
      al_truthy(fixnump(xav_i4(ins)))) {
      const auto o0 = al_fx_mul(int64_t{8}, xav_i4(ins));
      const auto sr = [&]() -> AlVal {
        if (o0 == ssl) {
          return xav_i1(ins);
        } else if (al_fx_add(o0, int64_t{8}) == ssl) {
          return xav_i2(ins);
        } else {
          return int64_t{-1};
        }
      }();
      if (al_truthy(fixnump(sr)) && (sr >= int64_t{0}) && (sr < int64_t{8})) {
        return sr;
      } else if (al_truthy(fixnump(sr)) &&
        (sr >= int64_t{8}) &&
        (k > int64_t{0}) &&
        al_eq(al_head(al_at(imap, al_fx_sub(k, int64_t{1}))), al_sym("ldur-x")) &&
        al_equal(xav_i1(al_at(imap, al_fx_sub(k, int64_t{1}))), sr) &&
        al_equal(xav_i2(al_at(imap, al_fx_sub(k, int64_t{1}))), int64_t{29}) &&
        al_truthy(fixnump(xav_i3(al_at(imap, al_fx_sub(k, int64_t{1}))))) &&
        (xav_i3(al_at(imap, al_fx_sub(k, int64_t{1}))) < int64_t{0})) {
        return xav_a64_bcs_orig_reg(
          imap,
          int64_t{0},
          k,
          rstr,
          xav_i3(al_at(imap, al_fx_sub(k, int64_t{1})))
        );
      } else {
        return xav_a64_bcs_orig_reg(imap, al_fx_add(k, int64_t{1}), lim, rstr, ssl);
      }
    } else {
      return xav_a64_bcs_orig_reg(imap, al_fx_add(k, int64_t{1}), lim, rstr, ssl);
    }
  }
}

/// True when `sub` is a tag-5 vector subtype whose `[rb + 3]` word is an immutable 64-bit integer element count.
// local
[[nodiscard]] bool xav_a64_sa_vec_sub_p(AlVal sub) {
  return (al_truthy(fixnump(sub)) &&
    ((sub == int64_t{56}) ||
      (sub == int64_t{88}) ||
      (sub == int64_t{104}) ||
      (sub == int64_t{136}) ||
      (sub == int64_t{184}) ||
      (sub == int64_t{248})));
}

/// Backward scan in `[lo, k]` confirming straight-line dominating `(and-bm t2 rb 0 2; cmp-i t2 5; bcond ne)` and
/// `(ldur-x t rb -5; and-bm t t 61 4; cmp-i t vec-sub; bcond ne)` guards on `rb` with no intervening label, call,
/// store, or write to `rb`.
// local
[[nodiscard]] bool xav_a64_sa_vec_len_guard_p(std::vector<AlVal> imap, int64_t k, int64_t lo, int64_t rb, bool sub_ok) {
  if (k < lo) {
    return false;
  } else {
    const auto ins = al_at(imap, k);
    const auto op = al_head(ins);
    if (al_truthy([&]() -> AlVal {
      const auto xar_case_k = op;
      if (al_equal(xar_case_k, al_sym("lbl")) || al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("b-far")) || al_equal(xar_case_k, al_sym("bl")) || al_equal(xar_case_k, al_sym("blr")) || al_equal(xar_case_k, al_sym("br")) || al_equal(xar_case_k, al_sym("ret")) || al_equal(xar_case_k, al_sym("brk")) || al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("stp-off")) || al_equal(xar_case_k, al_sym("str-d")) || al_equal(xar_case_k, al_sym("stur-d")) || al_equal(xar_case_k, al_sym("stp-d-off")) || al_equal(xar_case_k, al_sym("str-w")) || al_equal(xar_case_k, al_sym("stur-w")) || al_equal(xar_case_k, al_sym("str-b")) || al_equal(xar_case_k, al_sym("stur-b")) || al_equal(xar_case_k, al_sym("str-h")) || al_equal(xar_case_k, al_sym("stur-h")) || al_equal(xar_case_k, al_sym("str-s")) || al_equal(xar_case_k, al_sym("stur-s")) || al_equal(xar_case_k, al_sym("str-q")) || al_equal(xar_case_k, al_sym("stur-q")) || al_equal(xar_case_k, al_sym("stp-q-off")) || al_equal(xar_case_k, al_sym("str-rx")) || al_equal(xar_case_k, al_sym("str-rb")) || al_equal(xar_case_k, al_sym("str-rw")) || al_equal(xar_case_k, al_sym("str-rd")) || al_equal(xar_case_k, al_sym("str-rh"))) {
        return true;
      } else {
        return nullptr;
      }
    }())) {
      return false;
    } else if (!((xav_a64_gpr_write_mask(ins) & xav_bit(rb)) == int64_t{0})) {
      return false;
    } else if ((!sub_ok) &&
      (k >= int64_t{3}) &&
      al_eq(op, al_sym("bcond")) &&
      al_equal(xav_i1(ins), "ne") &&
      al_truthy([&]() -> AlVal {
        const auto i1 = al_at(imap, al_fx_sub(k, int64_t{1}));
        const auto i2 = al_at(imap, al_fx_sub(k, int64_t{2}));
        const auto i3 = al_at(imap, al_fx_sub(k, int64_t{3}));
        return al_and(
          al_eq(al_head(i1), al_sym("cmp-i")),
          [&]() -> AlVal {
            return al_and(
              xav_a64_sa_vec_sub_p(xav_i2(i1)),
              [&]() -> AlVal {
                return [&]() -> AlVal {
                  const auto t1 = xav_i1(i1);
                  return al_and(
                    fixnump(t1),
                    [&]() -> AlVal {
                      return ((t1 >= int64_t{0}) &&
                        (t1 < int64_t{30}) &&
                        (!(t1 == rb)) &&
                        al_eq(al_head(i2), al_sym("and-bm")) &&
                        al_equal(xav_i1(i2), t1) &&
                        al_equal(xav_i2(i2), t1) &&
                        al_equal(xav_i3(i2), int64_t{61}) &&
                        al_equal(xav_i4(i2), int64_t{4}) &&
                        al_eq(al_head(i3), al_sym("ldur-x")) &&
                        al_equal(xav_i1(i3), t1) &&
                        al_equal(xav_i2(i3), rb) &&
                        al_equal(xav_i3(i3), int64_t{-5}));
                    }
                  );
                }();
              }
            );
          }
        );
      }())) {
      return xav_a64_sa_vec_len_guard_p(imap, al_fx_sub(k, int64_t{4}), lo, rb, true);
    } else if (sub_ok &&
      (k >= int64_t{2}) &&
      al_eq(op, al_sym("bcond")) &&
      al_equal(xav_i1(ins), "ne") &&
      al_truthy([&]() -> AlVal {
        const auto i1 = al_at(imap, al_fx_sub(k, int64_t{1}));
        const auto i2 = al_at(imap, al_fx_sub(k, int64_t{2}));
        return al_and(
          al_eq(al_head(i1), al_sym("cmp-i")),
          [&]() -> AlVal {
            return al_and(
              al_equal(xav_i2(i1), int64_t{5}),
              [&]() -> AlVal {
                return [&]() -> AlVal {
                  const auto t2 = xav_i1(i1);
                  return al_and(
                    fixnump(t2),
                    [&]() -> AlVal {
                      return ((t2 >= int64_t{0}) &&
                        (t2 < int64_t{30}) &&
                        (!(t2 == rb)) &&
                        al_eq(al_head(i2), al_sym("and-bm")) &&
                        al_equal(xav_i1(i2), t2) &&
                        al_equal(xav_i2(i2), rb) &&
                        al_equal(xav_i3(i2), int64_t{0}) &&
                        al_equal(xav_i4(i2), int64_t{2}));
                    }
                  );
                }();
              }
            );
          }
        );
      }())) {
      return true;
    } else {
      return xav_a64_sa_vec_len_guard_p(imap, al_fx_sub(k, int64_t{1}), lo, rb, sub_ok);
    }
  }
}

/// True when `(ldur-x d rb 6)` reads a verified-AIR-L string length word, or `(ldur-x d rb 3)` reads a length word
/// of a straight-line tag-5 vector-subtype-guarded register (never frame/TCB/sp-off).
[[nodiscard]] bool xav_a64_sa_str_len_ld_p(AlSym op, int64_t off, auto rb, XaiStrIntMap xlens, int64_t spm, int64_t tcm, auto sp_off, std::vector<AlVal> imap, int64_t idx) {
  return (al_eq(op, al_sym("ldur-x")) &&
    al_truthy(fixnump(rb)) &&
    (rb >= int64_t{0}) &&
    (rb < int64_t{28}) &&
    (((spm | tcm) & xav_bit(rb)) == int64_t{0}) &&
    (al_is_null(sp_off) || (!(al_has(sp_off, rb)))) &&
    (((off == int64_t{6}) && (al_len(xlens) > int64_t{0})) ||
      ((off == int64_t{3}) &&
        (idx > int64_t{5}) &&
        xav_a64_sa_vec_len_guard_p(
          imap,
          al_fx_sub(idx, int64_t{1}),
          al_if((al_fx_sub(idx, int64_t{24}) > int64_t{0}), [&]() { return al_fx_sub(idx, int64_t{24}); }, [&]() { return int64_t{0}; }),
          al_narrow<int64_t>(rb),
          false
        ))));
}

/// Compute tag-7 fixnum-proven mask for `(and-bm rd rn 0 2)`: for in-place `rd == rn`, expand live copies of `rn`
/// before `rd` is overwritten and clear `rd`'s own bit.
[[nodiscard]] int64_t xav_a64_gc_andbm_t7_mask(int64_t rd, int64_t rn, XaiIntIntMap om, int64_t exp_m) {
  const auto b = (al_if((rd == rn), [&]() { return exp_m; }, [&]() { return xav_bit(rn); }) | al_map_get_or(om, rn, int64_t{0}));
  if ((rd >= int64_t{0}) && (rd < int64_t{31})) {
    return (b & (xav_bit(rd) ^ int64_t{-1}));
  } else {
    return b;
  }
}

/// Drop or narrow `orr-m` entries affected by GPR write mask `wm` (narrowing `700..780` tag-test bitmasks when only
/// a subset of tested registers is overwritten, and deleting when the tag/boolean register itself is written).
[[nodiscard]] XaiIntIntMap xav_a64_gc_orrm_kill(std::vector<AlVal> ks, XaiIntIntMap om, int64_t wm) {
  if (al_list_empty(ks)) {
    return om;
  } else {
    const auto k = al_head(ks);
    const auto v = al_get(om, k);
    if (((k >= int64_t{700}) && (k < int64_t{731})) || ((k >= int64_t{750}) && (k < int64_t{781}))) {
      const auto r = al_if((k >= int64_t{750}), [&]() { return al_fx_sub(k, int64_t{750}); }, [&]() { return al_fx_sub(k, int64_t{700}); });
      if (!((wm & xav_bit(r)) == int64_t{0})) {
        return xav_a64_gc_orrm_kill(al_tail(ks), al_del(om, k), wm);
      } else if (!((wm & v) == int64_t{0})) {
        const auto nv = (v & (wm ^ int64_t{-1}));
        return xav_a64_gc_orrm_kill(
          al_tail(ks),
          al_if((nv == int64_t{0}), [&]() { return al_del(om, k); }, [&]() { return al_put(om, k, nv); }),
          wm
        );
      } else {
        return xav_a64_gc_orrm_kill(al_tail(ks), om, wm);
      }
    } else {
      const auto hit = [&]() -> AlVal {
        if ((k >= int64_t{600}) && (k < int64_t{631})) {
          return ((!((wm & xav_bit(al_fx_sub(k, int64_t{600}))) == int64_t{0})) ||
            ((v >= int64_t{10}) &&
              (v <= int64_t{40}) &&
              (!((wm & xav_bit(al_fx_sub(v, int64_t{10}))) == int64_t{0}))) ||
            ((v >= int64_t{50}) &&
              (v <= int64_t{80}) &&
              (!((wm & xav_bit(al_fx_sub(v, int64_t{50}))) == int64_t{0}))));
        } else if (k == int64_t{640}) {
          return ((!((wm & xav_bit(al_shr(v, int64_t{5}))) == int64_t{0})) ||
            (!((wm & xav_bit((v & int64_t{31}))) == int64_t{0})));
        } else if ((k >= int64_t{512}) && (k < int64_t{543})) {
          return (!((wm & xav_bit(al_fx_sub(k, int64_t{512}))) == int64_t{0}));
        } else if ((k >= int64_t{800}) && (k < int64_t{831})) {
          return (!((wm & xav_bit(al_fx_sub(k, int64_t{800}))) == int64_t{0}));
        } else if ((k >= int64_t{256}) && (k < int64_t{287})) {
          return ((!((wm & xav_bit(al_fx_sub(k, int64_t{256}))) == int64_t{0})) ||
            (!((wm & xav_bit(v)) == int64_t{0})));
        } else if ((k >= int64_t{64}) && (k < int64_t{95})) {
          return (!((wm & xav_bit(al_fx_sub(k, int64_t{64}))) == int64_t{0}));
        } else if ((k == int64_t{130}) || (k == int64_t{132})) {
          return (!((wm & xav_bit(v)) == int64_t{0}));
        } else if ((k >= int64_t{0}) && (k < int64_t{31})) {
          return ((!((wm & xav_bit(k)) == int64_t{0})) || (!((wm & v) == int64_t{0})));
        } else {
          return nullptr;
        }
      }();
      return xav_a64_gc_orrm_kill(
        al_tail(ks),
        al_if(al_truthy(hit), [&]() { return al_del(om, k); }, [&]() { return om; }),
        wm
      );
    }
  }
}

/// Intersect two `orr-m` maps at a CFG join: bitmask-intersect `700..780` tag-proof sets, exact-match all other keys.
[[nodiscard]] XaiIntIntMap xav_a64_gc_om_inter(std::vector<AlVal> ks, XaiIntIntMap a, XaiIntIntMap b, XaiIntIntMap acc) {
  if (al_list_empty(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    if (!(al_has(b, k))) {
      return xav_a64_gc_om_inter(al_tail(ks), a, b, acc);
    } else {
      const auto va = al_get(a, k);
      const auto vb = al_get(b, k);
      if (((k >= int64_t{700}) && (k < int64_t{731})) || ((k >= int64_t{750}) && (k < int64_t{781}))) {
        const auto nv = (va & vb);
        return xav_a64_gc_om_inter(
          al_tail(ks),
          a,
          b,
          al_if((nv == int64_t{0}), [&]() { return acc; }, [&]() { return al_put(acc, k, nv); })
        );
      } else if (va == vb) {
        return xav_a64_gc_om_inter(al_tail(ks), a, b, al_put(acc, k, va));
      } else {
        return xav_a64_gc_om_inter(al_tail(ks), a, b, acc);
      }
    }
  }
}

/// Preserve callee-saved (`x19..x25`, mask `66584576`) `700..780` tag-proof entries across a call (ABI preserves
/// `x19..x25`, and GC relocation preserves low 3 tag bits of `x19..x22`).
[[nodiscard]] XaiIntIntMap xav_a64_gc_om_call_keep(std::vector<AlVal> ks, XaiIntIntMap om, XaiIntIntMap acc) {
  if (al_list_empty(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    if (((k >= int64_t{719}) && (k <= int64_t{725})) ||
      ((k >= int64_t{769}) && (k <= int64_t{775}))) {
      const auto nv = (al_get(om, k) & int64_t{66584576});
      return xav_a64_gc_om_call_keep(
        al_tail(ks),
        om,
        al_if((nv == int64_t{0}), [&]() { return acc; }, [&]() { return al_put(acc, k, nv); })
      );
    } else {
      return xav_a64_gc_om_call_keep(al_tail(ks), om, acc);
    }
  }
}

/// Record `cset rd eq/ne` tag-test boolean provenance in `om[750+rd]` (`eq`) or `om[700+rd]` (`ne`) when `st0` holds
/// an active NZCV fixnum test (`cinv == -1`, `cfxm != 0`), clearing `rd`'s own bit from the proven register mask.
[[nodiscard]] std::vector<AlVal> xav_a64_gc_cset_om(std::vector<AlVal> st0, std::vector<AlVal> s1, int64_t rd, AlVal cc) {
  const auto cfxm = al_at_c<12>(st0);
  const auto cinv = al_at_c<13>(st0);
  if ((cinv == int64_t{-1}) &&
    (!(cfxm == int64_t{0})) &&
    (rd >= int64_t{0}) &&
    (rd < int64_t{31}) &&
    al_is_str(cc)) {
    const auto fm = (cfxm & (xav_bit(rd) ^ int64_t{-1}));
    if (fm == int64_t{0}) {
      return s1;
    } else if (al_equal(cc, "eq") || al_equal(cc, "e")) {
      return al_put(s1, int64_t{15}, al_put(al_at_c<15>(s1), al_fx_add(int64_t{750}, rd), fm));
    } else if (al_equal(cc, "ne")) {
      return al_put(s1, int64_t{15}, al_put(al_at_c<15>(s1), al_fx_add(int64_t{700}, rd), fm));
    } else {
      return s1;
    }
  } else {
    return s1;
  }
}

/// Upgrade a proven-tagged stack slot `[x29 + w]` (`sl[w] == 1`) to `3` (`pfix`) on a proven `(slot & 7) == 0` edge.
[[nodiscard]] std::vector<AlVal> xav_a64_gc_refine_slot_pfix(std::vector<AlVal> st, int64_t w) {
  if ((w <= int64_t{-16}) &&
    ((w & int64_t{7}) == int64_t{0}) &&
    (al_map_get_or(al_at_c<8>(st), w, int64_t{2}) == int64_t{1})) {
    return al_put(st, int64_t{8}, al_put(al_at_c<8>(st), w, int64_t{3}));
  } else {
    return st;
  }
}

/// Refine an NZCV stack-slot tag-test (`om[850] == w`) to `pfix` on a matching `bcond` edge (`eq` taken / `ne` fallthrough).
[[nodiscard]] std::vector<AlVal> xav_a64_gc_bcond_slot_pfix(std::vector<AlVal> st, AlSym top, bool ok_p) {
  if (al_eq(top, al_sym("bcond")) && ok_p && al_has(al_at_c<15>(st), int64_t{850})) {
    return xav_a64_gc_refine_slot_pfix(
      st,
      al_narrow<int64_t>(al_get(al_at_c<15>(st), int64_t{850}))
    );
  } else {
    return st;
  }
}

/// Record GPR tag-test (`om[700+rd] = fm`) and stack-slot tag-test (`om[800+rd] = w` from `om[512+rn]`) after `and-bm rd rn 0 2`.
[[nodiscard]] std::vector<AlVal> xav_a64_gc_andbm_slot_om(std::vector<AlVal> s1, XaiIntIntMap om, bool is_t7, int64_t rd, int64_t rn, int64_t fm) {
  if (!((rd >= int64_t{0}) && (rd < int64_t{31}))) {
    return s1;
  } else {
    const auto m0 = al_at_c<15>(s1);
    const auto m1 = al_if((!(fm == int64_t{0})), [&]() { return al_put(m0, al_fx_add(int64_t{700}, rd), fm); }, [&]() { return m0; });
    const auto sw = [&]() -> AlVal {
      if (is_t7 &&
        (rn >= int64_t{0}) &&
        (rn < int64_t{31}) &&
        al_has(om, al_fx_add(int64_t{512}, rn))) {
        return al_get(om, al_fx_add(int64_t{512}, rn));
      } else {
        return int64_t{0};
      }
    }();
    const auto m2 = al_if(((sw <= int64_t{-16}) && ((sw & int64_t{7}) == int64_t{0})), [&]() { return al_put(m1, al_fx_add(int64_t{800}, rd), sw); }, [&]() { return m1; });
    if (al_eq(m2, m0)) {
      return s1;
    } else {
      return al_put(s1, int64_t{15}, m2);
    }
  }
}

/// Update NZCV stack-slot tag-test `om[850]` on a flag-setting instruction: bind `om[800+r]` on `cmp-i r 0`, else clear.
[[nodiscard]] XaiIntIntMap xav_a64_gc_cmp_slot_om(XaiIntIntMap om, AlSym op, AlVal r, AlVal imm) {
  if (al_eq(op, al_sym("cmp-i")) &&
    al_equal(imm, int64_t{0}) &&
    al_truthy(fixnump(r)) &&
    (r >= int64_t{0}) &&
    (r < int64_t{31}) &&
    al_has(om, al_fx_add(int64_t{800}, r))) {
    return al_put(om, int64_t{850}, al_get(om, al_fx_add(int64_t{800}, r)));
  } else if (al_has(om, int64_t{850})) {
    return al_del(om, int64_t{850});
  } else {
    return om;
  }
}

/// True when `ins` at `imap[i]` is either an `ro` string load or a verified-AIR-L in-bounds tag-2 string payload read.
[[nodiscard]] bool xav_a64_sa_str_pay_ld_p(AlSym op, std::vector<AlVal> ins, std::vector<AlVal> imap, int64_t i, auto sp_off, XaiStrIntMap xlens) {
  return ((al_eq(op, al_sym("ldr-rb")) ||
      al_eq(op, al_sym("ldr-rx")) ||
      al_eq(op, al_sym("ldr-rw")) ||
      al_eq(op, al_sym("ldr-rh"))) &&
    (al_truthy(xav_a64_ro_sa_load_ok_p(ins, sp_off)) ||
      ((al_len(xlens) > int64_t{0}) &&
        al_equal(xav_i4(ins), int64_t{0}) &&
        xav_a64_sa_bc_str_read_p(imap, i, xav_i2(ins), xav_i3(ins), xav_a64_load_width(op)))));
}

/// True when `(ldr-r{b,h,w,x} d base didx 0)` at `imap[idx]` is a proven in-bounds read of a tag-2 string's UTF-8 payload
/// (`base = rstr + 14` with `didx + w - 1 < [rstr + 6]`, or `base = rstr + 13` with `w == 8` and `didx + 6 < [rstr + 6]`).
[[nodiscard]] bool xav_a64_sa_bc_str_read_p(std::vector<AlVal> imap, int64_t idx, int64_t base, int64_t didx, int64_t w) {
  if ((idx < int64_t{3}) ||
    (base < int64_t{0}) ||
    (base >= int64_t{28}) ||
    (didx < int64_t{0}) ||
    (didx >= int64_t{30}) ||
    (base == didx)) {
    return false;
  } else {
    const auto [jb, rstr, off] = xav_a64_bcs_find_base(
      imap,
      al_fx_sub(idx, int64_t{1}),
      al_if((al_fx_sub(idx, int64_t{80}) > int64_t{0}), [&]() { return al_fx_sub(idx, int64_t{80}); }, [&]() { return int64_t{0}; }),
      base,
      w
    );
    if (jb < int64_t{1}) {
      return false;
    } else {
      const auto req = al_if((off == int64_t{13}), [&]() { return int64_t{6}; }, [&]() { return al_fx_sub(w, int64_t{1}); });
      const auto pv = al_at(imap, al_fx_sub(jb, int64_t{1}));
      const auto ssl = [&]() -> AlVal {
        if (al_eq(al_head(pv), al_sym("ldur-x")) &&
          al_equal(xav_i1(pv), rstr) &&
          al_equal(xav_i2(pv), int64_t{29}) &&
          al_truthy(fixnump(xav_i3(pv))) &&
          (xav_i3(pv) < int64_t{0})) {
          return xav_i3(pv);
        } else {
          return int64_t{0};
        }
      }();
      const auto oreg = xav_a64_bcs_orig_reg(
        imap,
        int64_t{0},
        ((int64_t{40} < idx) ? int64_t{40} : idx),
        rstr,
        ssl
      );
      const auto sp0a = al_if((ssl < int64_t{0}), [&]() { return al_put(AlMap{}, al_fx_sub(int64_t{1000}, ssl), int64_t{1}); }, [&]() { return al_put(AlMap{}, rstr, int64_t{1}); });
      const auto sp0 = al_if((oreg >= int64_t{0}), [&]() { return al_put(sp0a, oreg, int64_t{1}); }, [&]() { return sp0a; });
      const auto lm = xav_a64_bcs_scan_len(
        imap,
        int64_t{0},
        ((int64_t{100} < idx) ? int64_t{100} : idx),
        sp0,
        AlMap{}
      );
      if (al_len(lm) == int64_t{0}) {
        return false;
      } else {
        const auto lim = al_if((al_fx_sub(idx, int64_t{16}) > int64_t{0}), [&]() { return al_fx_sub(idx, int64_t{16}); }, [&]() { return int64_t{0}; });
        const auto rfix = xav_a64_bcs_fix_src(
          imap,
          al_fx_sub(idx, int64_t{1}),
          al_if((al_fx_sub(idx, int64_t{16}) > int64_t{0}), [&]() { return al_fx_sub(idx, int64_t{16}); }, [&]() { return int64_t{0}; }),
          didx
        );
        return xav_a64_bcs_find_chk(
          imap,
          al_fx_sub(idx, int64_t{1}),
          lim,
          didx,
          rfix,
          req,
          lm,
          false,
          int64_t{-1},
          true
        );
      }
    }
  }
}

/// True when an `N=0` AArch64 logical bitmask immediate `(immr, imms)` clears all low 3 bits `(w & 7) == 0`.
[[nodiscard]] bool xav_a64_gc_bm0_fix_p(int64_t immr, int64_t imms) {
  if ((immr < int64_t{0}) || (immr > int64_t{63}) || (imms < int64_t{0}) || (imms > int64_t{59})) {
    return false;
  } else {
    const auto es = [&]() -> AlVal {
      if (imms < int64_t{32}) {
        return int64_t{32};
      } else if (imms < int64_t{48}) {
        return int64_t{16};
      } else if (imms < int64_t{56}) {
        return int64_t{8};
      } else {
        return int64_t{4};
      }
    }();
    const auto m = al_fx_sub(es, int64_t{1});
    const auto r = (immr & m);
    const auto s = (imms & m);
    return ((r >= int64_t{1}) && (r <= al_fx_sub(es, int64_t{3})) && (s < r));
  }
}

/// True when `(add-r rd r1 r2)` computes `v + 8*k` for verified all-fixnum quote vector `v` and bounds-checked byte offset `8*k`.
[[nodiscard]] bool xav_a64_gc_fxv_addr_p(XaiIntIntMap om, int64_t r1, int64_t r2) {
  return ((r1 >= int64_t{0}) &&
    (r1 < int64_t{31}) &&
    (r2 >= int64_t{0}) &&
    (r2 < int64_t{31}) &&
    (((al_map_get_or(om, al_fx_add(int64_t{600}, r1), int64_t{0}) == int64_t{1}) &&
        (al_map_get_or(om, al_fx_add(int64_t{600}, r2), int64_t{0}) == al_fx_add(int64_t{50}, r1))) ||
      ((al_map_get_or(om, al_fx_add(int64_t{600}, r2), int64_t{0}) == int64_t{1}) &&
        (al_map_get_or(om, al_fx_add(int64_t{600}, r1), int64_t{0}) == al_fx_add(int64_t{50}, r2)))));
}

/// Update pending verified-fixvec bounds check `om[640]` on a flag-setting instruction (`cmp-r-lsl ridx rlen 3` sets `ridx*32+rv`; others clear).
[[nodiscard]] XaiIntIntMap xav_a64_gc_fxv_flag_om(std::vector<AlVal> ins, XaiIntIntMap om, int64_t pfix) {
  const auto om0 = al_if(al_has(om, int64_t{640}), [&]() { return al_del(om, int64_t{640}); }, [&]() { return om; });
  const auto op = al_head(ins);
  if (al_eq(op, al_sym("cmp-r-lsl")) &&
    al_equal(xav_i3(ins), int64_t{3}) &&
    al_truthy(fixnump(xav_i1(ins))) &&
    al_truthy(fixnump(xav_i2(ins)))) {
    const auto ri = xav_i1(ins);
    const auto rl = xav_i2(ins);
    const auto lv = al_if(((rl >= int64_t{0}) && (rl < int64_t{31})), [&]() { return al_map_get_or(om0, al_fx_add(int64_t{600}, rl), int64_t{0}); }, [&]() { return int64_t{0}; });
    if ((lv >= int64_t{10}) &&
      (lv <= int64_t{40}) &&
      (ri >= int64_t{0}) &&
      (ri < int64_t{31}) &&
      (!(ri == al_fx_sub(lv, int64_t{10}))) &&
      (!((pfix & xav_bit(ri)) == int64_t{0}))) {
      return al_put(om0, int64_t{640}, (al_shl(ri, int64_t{5}) | al_fx_sub(lv, int64_t{10})));
    } else {
      return om0;
    }
  } else {
    return om0;
  }
}

/// Refine `st` on `bcond cc` (`taken-p`: branch taken vs fallthrough) using pending `om[640]` (`ridx < len(rv)*8` unsigned).
[[nodiscard]] std::vector<AlVal> xav_a64_gc_fxv_bcond(std::vector<AlVal> st, std::string cc, bool taken_p) {
  const auto om = al_at_c<15>(st);
  if (!(al_has(om, int64_t{640}))) {
    return st;
  } else {
    const auto p = al_get(om, int64_t{640});
    const auto ri = al_shr(p, int64_t{5});
    const auto rv = (p & int64_t{31});
    const auto om0 = al_del(om, int64_t{640});
    const auto ok = (taken_p ? (al_equal(cc, "cc") || al_equal(cc, "lo") || al_equal(cc, "b")) : (al_equal(cc, "cs") || al_equal(cc, "hs") || al_equal(cc, "ae")));
    return al_put(st, int64_t{15}, [&]() -> AlVal {
      if (al_truthy(ok) &&
        (al_map_get_or(om0, al_fx_add(int64_t{600}, rv), int64_t{0}) == int64_t{1})) {
        return al_put(om0, al_fx_add(int64_t{600}, ri), al_fx_add(int64_t{50}, rv));
      } else {
        return om0;
      }
    }());
  }
}

/// Evaluate AArch64 condition code `cc` against 4-bit NZCV flags (`N=8, Z=4, C=2, V=1`): 1=true, 0=false, -1=unknown.
[[nodiscard]] int64_t xav_a64_nzcv_cc_eval(std::string cc, int64_t nzcv) {
  const auto n = (!((nzcv & int64_t{8}) == int64_t{0}));
  const auto z = (!((nzcv & int64_t{4}) == int64_t{0}));
  const auto c = (!((nzcv & int64_t{2}) == int64_t{0}));
  const auto v = (!((nzcv & int64_t{1}) == int64_t{0}));
  const auto nv = al_eq(n, v);
  if (al_equal(cc, "eq") || al_equal(cc, "e")) {
    if (al_truthy(z)) {
      return int64_t{1};
    } else {
      return int64_t{0};
    }
  } else if (al_equal(cc, "ne")) {
    if (al_truthy(z)) {
      return int64_t{0};
    } else {
      return int64_t{1};
    }
  } else if (al_equal(cc, "cs") || al_equal(cc, "hs") || al_equal(cc, "ae")) {
    if (al_truthy(c)) {
      return int64_t{1};
    } else {
      return int64_t{0};
    }
  } else if (al_equal(cc, "cc") || al_equal(cc, "lo") || al_equal(cc, "b")) {
    if (al_truthy(c)) {
      return int64_t{0};
    } else {
      return int64_t{1};
    }
  } else if (al_equal(cc, "mi")) {
    if (al_truthy(n)) {
      return int64_t{1};
    } else {
      return int64_t{0};
    }
  } else if (al_equal(cc, "pl")) {
    if (al_truthy(n)) {
      return int64_t{0};
    } else {
      return int64_t{1};
    }
  } else if (al_equal(cc, "vs")) {
    if (al_truthy(v)) {
      return int64_t{1};
    } else {
      return int64_t{0};
    }
  } else if (al_equal(cc, "vc")) {
    if (al_truthy(v)) {
      return int64_t{0};
    } else {
      return int64_t{1};
    }
  } else if (al_equal(cc, "hi") || al_equal(cc, "a")) {
    if (al_truthy(c) && (!al_truthy(z))) {
      return int64_t{1};
    } else {
      return int64_t{0};
    }
  } else if (al_equal(cc, "ls") || al_equal(cc, "be")) {
    if ((!al_truthy(c)) || al_truthy(z)) {
      return int64_t{1};
    } else {
      return int64_t{0};
    }
  } else if (al_equal(cc, "ge")) {
    if (al_truthy(nv)) {
      return int64_t{1};
    } else {
      return int64_t{0};
    }
  } else if (al_equal(cc, "lt") || al_equal(cc, "l")) {
    if (al_truthy(nv)) {
      return int64_t{0};
    } else {
      return int64_t{1};
    }
  } else if (al_equal(cc, "gt") || al_equal(cc, "g")) {
    if ((!al_truthy(z)) && al_truthy(nv)) {
      return int64_t{1};
    } else {
      return int64_t{0};
    }
  } else if (al_equal(cc, "le")) {
    if (al_truthy(z) || (!al_truthy(nv))) {
      return int64_t{1};
    } else {
      return int64_t{0};
    }
  } else {
    return int64_t{-1};
  }
}

