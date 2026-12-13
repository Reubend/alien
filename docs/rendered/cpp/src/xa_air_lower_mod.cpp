// [Alien pure view (cpp) | 235 fns, 0 structs | 0 effectful]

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
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
}

[[nodiscard]] AlVal xa_air_l_cmod_fbip_slot(auto fname, auto pnames, auto cmod);
[[nodiscard]] AlVal xa_air_l_cmod_uniq_params(auto fname, auto params, auto cmod);
[[nodiscard]] AlVal xa_air_l_cmod_uniq_params_loop(auto params, auto puniqs, auto acc);
[[nodiscard]] AlVal xa_air_l_cmod_param_descs(auto params, auto ptypes, auto cmod, auto acc);
[[nodiscard]] AlVal xa_air_l_cmod_raw_struct_params(auto params, auto ptypes, auto cmod, auto acc);
[[nodiscard]] AlVal xa_air_l_cw_join(auto a, auto b);
[[nodiscard]] AlVal xa_air_l_cw_all_symlit_p(auto ms);
[[nodiscard]] AlVal xa_air_l_cw_ret_kind_rk(auto sig, auto rk);
[[nodiscard]] AlVal xa_air_l_cw_note_call_rk(auto nm, auto in_rk, auto ctx);
[[nodiscard]] AlVal xa_air_l_cw_push_seq_rev(auto rbody, auto env, auto ks, auto last_p);
[[nodiscard]] AlVal xa_air_l_cw_ev_form(auto e, auto argc, auto env, auto ks, auto vs, auto ctx);
[[nodiscard]] AlVal xa_air_l_cw_ev(auto e, auto env, auto ks, auto vs, auto ctx);
[[nodiscard]] AlVal xa_air_l_cw_run(auto ks, auto vs, auto ctx);
[[nodiscard]] AlVal xa_air_l_cw_tself_binds(auto bs, auto stk);
[[nodiscard]] AlVal xa_air_l_cw_tself_seq_all(auto xs, auto tl, auto stk);
[[nodiscard]] AlVal xa_air_l_cw_guards(auto d);
[[nodiscard]] AlVal xa_air_l_cw_guards_loop(auto pg, auto sd, auto acc);
[[nodiscard]] AlVal xa_air_l_cw_trues(auto xs, auto acc);
[[nodiscard]] AlVal xa_air_l_cw_first_n(auto xs, auto n, auto acc);
[[nodiscard]] AlVal xa_air_l_rcc_lam_tails(auto lams, auto fn_sigs, auto acc);
[[nodiscard]] AlVal xa_air_l_rcc_add_callers(auto callees, auto caller, auto acc);
[[nodiscard]] AlVal xa_air_l_rcc_cond_tails(auto cls, auto stk);
[[nodiscard]] AlVal xa_air_l_rcc_fset_p(auto hn, auto args, auto fn_sigs);
[[nodiscard]] AlVal xa_air_l_rcc_push_set_args(auto args, auto stk);
[[nodiscard]] AlVal xa_air_l_rcc_push_none_ctx(auto xs, auto ctx, auto stk);
[[nodiscard]] AlVal xa_air_l_rcc_let_fpar(auto body, auto fpar, auto fn_sigs, int64_t iters);
[[nodiscard]] AlVal xa_air_l_rcc_let_merge(auto ks, auto bad, auto fpar);
[[nodiscard]] AlVal xa_air_l_rcc_let_scan(auto stk, auto fpar, auto fn_sigs, auto good, auto bad);
[[nodiscard]] AlVal xa_air_l_rcc_let_binds(auto bs, auto fpar, auto fn_sigs, auto good, auto bad, auto body, auto stk);
[[nodiscard]] AlVal xa_air_l_rcc_push_all(auto xs, auto stk);
[[nodiscard]] AlVal xa_air_l_rcc_union(auto xs, auto m);
[[nodiscard]] AlVal xa_air_l_rcc_name_set(auto xs, auto acc);
[[nodiscard]] AlVal xa_air_l_rcc_union_loop(auto ks, auto seen, auto acc);
[[nodiscard]] AlVal xa_air_l_sacc_gk_ok_p(auto gk);
[[nodiscard]] AlVal xa_air_l_sacc_gks_ok_p(auto ms);
[[nodiscard]] AlVal xa_air_l_bce_defs(auto defs, auto bt, auto acc);
[[nodiscard]] AlVal xa_air_l_bce_def(auto d, auto ent);
[[nodiscard]] AlVal xa_air_l_bce_classes(auto prs, auto groups);
[[nodiscard]] AlVal xa_air_l_bce_link(auto a, auto b, auto groups);
[[nodiscard]] AlVal xa_air_l_bce_group_of(auto nm, auto groups);
[[nodiscard]] AlVal xa_air_l_bce_drop_groups(auto groups, auto ga, auto gb, auto acc);
[[nodiscard]] AlVal xa_air_l_bce_params(auto ps, auto ge0s, auto lenks, auto groups, auto acc);
[[nodiscard]] AlVal xa_air_l_loop_opt_apply(auto sd, auto cmod);
[[nodiscard]] AlVal xa_air_l_loop_opt_defs(auto defs, auto tag, auto acc);

/// Test whether a string appears in a list of strings (used for reserved-name and capability-list checks).
[[nodiscard]] bool xa_air_l_cmod_in_str_list_p(std::string s, XaAirLStrList xs) {
  if (al_is_null(xs)) {
    return false;
  } else if (al_equal(s, al_head(xs))) {
    return true;
  } else {
    return xa_air_l_cmod_in_str_list_p(s, al_tail(xs));
  }
}

/// Convert a compiler-module `struct:<name>` type string into its runtime tag symbol name `__struct_<name>`.
[[nodiscard]] std::string xa_air_l_cmod_tag_sym_name(std::string pt) {
  const auto low = al_string_downcase(pt);
  if ((al_len(low) >= int64_t{7}) && al_equal(al_sub(low, int64_t{0}, int64_t{7}), "struct:")) {
    return al_cat("__struct_", al_sub(low, int64_t{7}, al_len(low)));
  } else {
    return al_cat("__struct_", low);
  }
}

/// Collapse a function body expression list into a single expression (wrapping multi-form bodies in `progn`).
[[nodiscard]] AlVal xa_air_l_cmod_body_expr(std::vector<AlVal> body) {
  if (al_list_empty(body)) {
    return nullptr;
  } else if (al_list_empty(al_tail(body))) {
    return al_head(body);
  } else {
    return al_cons(al_sym("progn"), body);
  }
}

/// Tail-recursively parse a non-empty unsigned decimal integer string, returning `nil` on invalid characters.
[[nodiscard]] AlVal xa_air_l_parse_uint_loop(auto s, auto i, auto n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto c = al_at(s, i);
    if ((c >= int64_t{48}) && (c <= int64_t{57})) {
      return xa_air_l_parse_uint_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        al_fx_add(al_fx_mul(acc, int64_t{10}), al_fx_sub(c, int64_t{48}))
      );
    } else {
      return nullptr;
    }
  }
}

/// Parse a non-empty unsigned decimal string into an integer, or `nil` if empty or non-decimal.
[[nodiscard]] AlVal xa_air_l_parse_uint(auto s) {
  if (al_is_str(s) && (al_len(s) > int64_t{0})) {
    return xa_air_l_parse_uint_loop(s, int64_t{0}, al_len(s), int64_t{0});
  } else {
    return nullptr;
  }
}

/// Strip one or more leading `"opt:"` prefixes from a normalized optional runtime type string.
[[nodiscard]] AlVal xa_air_l_strip_opt_pfx(auto s) {
  if (al_is_str(s) &&
    (al_len(s) >= int64_t{5}) &&
    al_equal(al_sub(s, int64_t{0}, int64_t{4}), "opt:")) {
    return xa_air_l_strip_opt_pfx(al_sub(s, int64_t{4}, al_len(s)));
  } else {
    return s;
  }
}

/// True when string `s` starts with prefix `p` and carries at least one byte after it.
[[nodiscard]] AlVal xa_air_l_vn_pfx_p(auto s, auto p) {
  return ((al_len(s) > al_len(p)) && al_equal(al_sub(s, int64_t{0}, al_len(p)), p));
}

/// Pair a length-indexed descriptor's AIR kind with the fixed length parsed from its `<N>` suffix, or nil
/// when the suffix is not a decimal count.
[[nodiscard]] AlVal xa_air_l_vn_mk(auto kind, auto ns) {
  if (al_truthy(xa_vecn_sym_suffix_p(ns))) {
    return al_cons(kind, nullptr);
  } else {
    const auto n = xa_air_l_parse_uint(ns);
    if (al_is_null(n)) {
      return nullptr;
    } else {
      return al_cons(kind, n);
    }
  }
}

/// Split a Wave-T9B length-indexed vector descriptor (`"vecn:4"`, `"f64vn:16"`, `"i64vn:15"`, `"f32vn:8"`,
/// `"i32vn:4"`, `"u8vn:16"`) into `(air-kind . N)`; nil for every other normalized type code. `"vecn:<N>"` is a
/// plain boxed vector (subtag 104) of exactly `N` elements, exactly the shape `"tup:<N>"` already describes.
[[nodiscard]] AlVal xa_air_l_vn_spec(auto pt) {
  if (!al_is_str(pt)) {
    return nullptr;
  } else if (al_truthy(xa_air_l_vn_pfx_p(pt, "vecn:"))) {
    return xa_air_l_vn_mk("vec", al_sub(pt, int64_t{5}, al_len(pt)));
  } else if (al_truthy(xa_air_l_vn_pfx_p(pt, "f64vn:"))) {
    return xa_air_l_vn_mk("f64-vec", al_sub(pt, int64_t{6}, al_len(pt)));
  } else if (al_truthy(xa_air_l_vn_pfx_p(pt, "i64vn:"))) {
    return xa_air_l_vn_mk("i64-vec", al_sub(pt, int64_t{6}, al_len(pt)));
  } else if (al_truthy(xa_air_l_vn_pfx_p(pt, "f32vn:"))) {
    return xa_air_l_vn_mk("f32-vec", al_sub(pt, int64_t{6}, al_len(pt)));
  } else if (al_truthy(xa_air_l_vn_pfx_p(pt, "i32vn:"))) {
    return xa_air_l_vn_mk("i32-vec", al_sub(pt, int64_t{6}, al_len(pt)));
  } else if (al_truthy(xa_air_l_vn_pfx_p(pt, "u8vn:"))) {
    return xa_air_l_vn_mk("u8-vec", al_sub(pt, int64_t{5}, al_len(pt)));
  } else {
    return nullptr;
  }
}

/// True for a typed (non plain-vector) length-indexed guard descriptor `(tvec <air-kind> N)`.
[[nodiscard]] AlVal xa_air_l_gk_tvec_p(auto gk) {
  return (al_is_pair(gk) && al_eq(al_head(gk), al_sym("tvec")));
}

/// Synthesize an inline primitive predicate expression for the inner type of an `"opt:<inner>"` guard.
[[nodiscard]] AlVal xa_air_l_cmod_prim_guard_expr(auto var_sym, auto pt) {
  if (al_equal(pt, "i64")) {
    return al_list(al_sym("__xa_fixp"), var_sym);
  } else if (al_equal(pt, "int") || al_equal(pt, "integer")) {
    return al_list(
      al_sym("and"),
      al_list(al_sym("__xa_b_numberp"), var_sym),
      al_list(al_sym("__xa_b_not"), al_list(al_sym("__xa_b_f64p"), var_sym))
    );
  } else if (al_equal(pt, "num") || al_equal(pt, "number")) {
    return al_list(
      al_sym("or"),
      al_list(al_sym("__xa_b_numberp"), var_sym),
      al_list(al_sym("__xa_b_f64p"), var_sym)
    );
  } else if (al_equal(pt, "f64")) {
    return al_list(al_sym("__xa_b_f64p"), var_sym);
  } else if (al_equal(pt, "str")) {
    return al_list(al_sym("__xa_b_stringp"), var_sym);
  } else if (al_equal(pt, "sym")) {
    return al_list(al_sym("__xa_b_symbolp"), var_sym);
  } else if (al_truthy(xa_sym_lit_p(pt))) {
    return xa_sym_guard_ast(var_sym, xa_sym_lit_name(pt));
  } else if (al_equal(pt, "pair")) {
    return al_list(al_sym("__xa_b_pairp"), var_sym);
  } else if (al_equal(pt, "list")) {
    return al_list(
      al_sym("or"),
      al_list(al_sym("__xa_b_null"), var_sym),
      al_list(al_sym("__xa_b_pairp"), var_sym)
    );
  } else if (al_equal(pt, "fn")) {
    return al_list(al_sym("__xa_b_functionp"), var_sym);
  } else if (al_equal(pt, "vec")) {
    return al_list(al_sym("__xa_b_vecp"), var_sym);
  } else if (al_equal(pt, "map")) {
    return al_list(al_sym("__xa_b_mapp"), var_sym);
  } else if (al_equal(pt, "slice")) {
    return al_list(al_sym("__xa_b_slicep"), var_sym);
  } else if (al_equal(pt, "strbuf")) {
    return al_list(al_sym("__xa_b_strbufp"), var_sym);
  } else if (al_equal(pt, "ext-bytes")) {
    return al_list(al_sym("__xa_b_ext-bytes-p"), var_sym);
  } else if (al_equal(pt, "mut-bytes")) {
    return al_list(al_sym("__xa_b_mut-bytes-p"), var_sym);
  } else if (al_equal(pt, "pid")) {
    return al_list(al_sym("__xa_b_pidp"), var_sym);
  } else if (al_equal(pt, "future")) {
    return al_list(al_sym("__xa_b_futurep"), var_sym);
  } else if (al_equal(pt, "i64-vec")) {
    return al_list(al_sym("__xa_b_i64-vecp"), var_sym);
  } else if (al_equal(pt, "f64-vec")) {
    return al_list(al_sym("__xa_b_f64-vecp"), var_sym);
  } else if (al_equal(pt, "f32-vec")) {
    return al_list(al_sym("__xa_b_f32-vecp"), var_sym);
  } else if (al_equal(pt, "i32-vec")) {
    return al_list(al_sym("__xa_b_i32-vecp"), var_sym);
  } else if (al_equal(pt, "u8-vec")) {
    return al_list(al_sym("__xa_b_u8-vecp"), var_sym);
  } else {
    return nullptr;
  }
}

/// Synthesize a source-level runtime guard expression for non-optional complex types (`pvec`, `tup:<N>`,
/// the Wave-T9B length-indexed vector descriptors, boxed/raw structs, and ADTs). `future` and `strbuf` use
/// scalar `h.check`, preserving the entry binding's ownership facts.
[[nodiscard]] AlVal xa_air_l_cmod_struct_guard_nonopt(auto var_sym, auto pt, auto cmod) {
  if (!al_is_str(pt)) {
    return nullptr;
  } else if (al_truthy(xa_typ_rec_code_p(pt))) {
    return xa_rec_pred_call(var_sym, pt, cmod);
  } else if (al_truthy(xa_sym_lit_p(pt))) {
    return xa_sym_guard_ast(var_sym, xa_sym_lit_name(pt));
  } else if (!al_is_null(xa_air_l_vn_spec(pt))) {
    const auto sp = xa_air_l_vn_spec(pt);
    if (al_equal(al_head(sp), "vec")) {
      return xa_vecn_guard_and_len(
        al_list(al_sym("__xa_plain_vec_p"), var_sym),
        al_list(al_sym("__xa_b_vec-len"), var_sym),
        al_tail(sp)
      );
    } else {
      return xa_vecn_guard_and_len(
        xa_air_l_cmod_prim_guard_expr(var_sym, al_head(sp)),
        al_list(al_sym("__xa_b_len"), var_sym),
        al_tail(sp)
      );
    }
  } else if ((al_len(pt) >= int64_t{5}) && al_equal(al_sub(pt, int64_t{0}, int64_t{4}), "tup:")) {
    const auto n = xa_air_l_parse_uint(al_sub(pt, int64_t{4}, al_len(pt)));
    if (al_is_null(n)) {
      return nullptr;
    } else {
      return al_list(
        al_sym("and"),
        al_list(al_sym("__xa_plain_vec_p"), var_sym),
        al_list(al_sym("__xa_b_fx="), al_list(al_sym("__xa_b_vec-len"), var_sym), n)
      );
    }
  } else if (al_equal(pt, "pvec")) {
    return al_list(
      al_sym("and"),
      al_list(al_sym("__xa_plain_vec_p"), var_sym),
      al_list(al_sym("__xa_b_fx="), al_list(al_sym("__xa_b_vec-len"), var_sym), int64_t{5}),
      al_list(
        al_sym("__xa_b_eq"),
        al_list(al_sym("__xa_b_vec-ref"), var_sym, int64_t{0}),
        al_list(al_sym("quote"), al_sym("__pvec"))
      ),
      al_list(
        al_sym("let"),
        al_list(
          al_list(al_sym("__air_pcnt"), al_list(al_sym("__xa_b_vec-ref"), var_sym, int64_t{1})),
          al_list(al_sym("__air_pshf"), al_list(al_sym("__xa_b_vec-ref"), var_sym, int64_t{2})),
          al_list(al_sym("__air_proot"), al_list(al_sym("__xa_b_vec-ref"), var_sym, int64_t{3})),
          al_list(al_sym("__air_ptail"), al_list(al_sym("__xa_b_vec-ref"), var_sym, int64_t{4}))
        ),
        al_list(
          al_sym("and"),
          al_list(al_sym("__xa_fixp"), al_sym("__air_pcnt")),
          al_list(al_sym("__xa_b_fx>="), al_sym("__air_pcnt"), int64_t{0}),
          al_list(al_sym("__xa_b_fx<="), al_sym("__air_pcnt"), int64_t{1152921504606846975LL}),
          al_list(al_sym("__xa_fixp"), al_sym("__air_pshf")),
          al_list(al_sym("__xa_b_fx>="), al_sym("__air_pshf"), int64_t{5}),
          al_list(al_sym("__xa_b_fx<="), al_sym("__air_pshf"), int64_t{60}),
          al_list(
            al_sym("if"),
            al_list(al_sym("__xa_b_fx="), al_sym("__air_pshf"), int64_t{60}),
            true,
            al_list(
              al_sym("__xa_b_fx="),
              al_list(
                al_sym("__xa_b_fxand"),
                al_list(al_sym("__xa_b_fxshr"), int64_t{37191016277640224LL}, al_sym("__air_pshf")),
                int64_t{1}
              ),
              int64_t{1}
            )
          ),
          al_list(al_sym("__xa_b_vecp"), al_sym("__air_ptail")),
          al_list(
            al_sym("__xa_b_fx="),
            al_list(al_sym("__xa_b_vec-len"), al_sym("__air_ptail")),
            int64_t{32}
          ),
          al_list(
            al_sym("or"),
            al_list(al_sym("__xa_b_null"), al_sym("__air_proot")),
            al_list(
              al_sym("and"),
              al_list(al_sym("__xa_b_vecp"), al_sym("__air_proot")),
              al_list(
                al_sym("__xa_b_fx="),
                al_list(al_sym("__xa_b_vec-len"), al_sym("__air_proot")),
                int64_t{32}
              )
            )
          )
        )
      )
    );
  } else {
    const auto nf = xa_typ_struct_nf(pt, cmod);
    if (al_is_int(nf)) {
      const auto tsym = al_sym(xa_air_l_cmod_tag_sym_name(al_narrow<std::string>(pt)));
      if (al_truthy(xa_typ_struct_all_f64_p(pt, cmod)) && (nf >= int64_t{1})) {
        return al_list(al_sym("__xa_raw_f64_struct_p"), var_sym, nf, al_list(al_sym("quote"), tsym));
      } else if (al_truthy(xa_typ_struct_all_i64_p(pt, cmod)) && (nf >= int64_t{1})) {
        return al_list(al_sym("__xa_raw_i64_struct_p"), var_sym, nf, al_list(al_sym("quote"), tsym));
      } else {
        return al_list(
          al_sym("and"),
          al_list(al_sym("__xa_plain_vec_p"), var_sym),
          al_list(
            al_sym("__xa_b_fx="),
            al_list(al_sym("__xa_b_vec-len"), var_sym),
            (nf + int64_t{1})
          ),
          al_list(
            al_sym("__xa_b_eq"),
            al_list(al_sym("__xa_b_vec-ref"), var_sym, int64_t{0}),
            al_list(al_sym("quote"), tsym)
          )
        );
      }
    } else if ((!(al_is_null(xa_typ_data_rec(pt, cmod)))) ||
      ((al_len(pt) >= int64_t{4}) && al_equal(al_sub(pt, int64_t{0}, int64_t{4}), "adt:"))) {
      const auto dpt = al_if(((al_len(pt) >= int64_t{4}) && al_equal(al_sub(pt, int64_t{0}, int64_t{4}), "adt:")), [&]() { return al_cat("data:", al_sub(pt, int64_t{4}, al_len(pt))); }, [&]() { return pt; });
      const auto drec = xa_typ_data_rec(dpt, cmod);
      if (al_is_null(drec)) {
        return nullptr;
      } else {
        const auto base = al_head(drec);
        const auto nvars = xa_list_len(al_nth(int64_t{1}, drec));
        return al_list(
          al_sym("and"),
          al_list(al_sym("__xa_plain_vec_p"), var_sym),
          al_list(al_sym("__xa_b_fx>="), al_list(al_sym("__xa_b_vec-len"), var_sym), int64_t{1}),
          al_list(
            al_sym("let"),
            al_list(al_list(al_sym("__air_tag"), al_list(al_sym("__xa_b_vec-ref"), var_sym, int64_t{0}))),
            al_list(
              al_sym("or"),
              al_list(
                al_sym("and"),
                al_list(al_sym("__xa_fixp"), al_sym("__air_tag")),
                al_list(al_sym("__xa_b_fx>="), al_sym("__air_tag"), base),
                al_list(al_sym("__xa_b_fx<"), al_sym("__air_tag"), (base + nvars))
              ),
              al_list(
                al_sym("and"),
                al_list(al_sym("__xa_b_numberp"), al_sym("__air_tag")),
                al_list(al_sym("__xa_b_>="), al_sym("__air_tag"), base),
                al_list(al_sym("__xa_b_<"), al_sym("__air_tag"), (base + nvars))
              )
            )
          )
        );
      }
    } else {
      return nullptr;
    }
  }
}

/// True for a normalized union type `(cons 'or members)`: a value satisfying any member satisfies the union.
[[nodiscard]] AlVal xa_air_l_ty_or_p(auto pt) {
  return (al_is_pair(pt) && al_eq(al_head(pt), al_sym("or")));
}

/// True for a normalized nullable type `(cons 'opt inner)`.
[[nodiscard]] AlVal xa_air_l_ty_opt_p(auto pt) {
  return (al_is_pair(pt) && al_eq(al_head(pt), al_sym("opt")));
}

/// Inner type of a normalized nullable type, accepting both the dotted `(cons 'opt inner)` spelling and the
/// `(list 'opt inner)` one.
[[nodiscard]] AlVal xa_air_l_ty_opt_inner(auto pt) {
  const auto d = al_tail(pt);
  if (!al_is_pair(d)) {
    return d;
  } else if (al_eq(al_head(d), al_sym("or")) || al_eq(al_head(d), al_sym("opt"))) {
    return d;
  } else if (al_is_null(al_tail(d))) {
    return al_head(d);
  } else {
    return d;
  }
}

/// Worklist flattening of a normalized union or nullable type into `(nullable . member-types)`: nested
/// `(or ...)` members collapse into one list and every `(opt ...)` or `"opt:<inner>"` member contributes a
/// single `nil` short-circuit, so one guard chain covers the whole type.
[[nodiscard]] AlVal xa_air_l_ty_flatten_loop(auto stk, auto nullable, auto acc) {
  if (al_is_null(stk)) {
    return al_cons(nullable, al_reverse(acc));
  } else if (al_truthy(xa_air_l_ty_or_p(al_head(stk)))) {
    const auto ms = al_tail(al_head(stk));
    if (al_truthy(xa_air_proper_list_p(ms))) {
      return xa_air_l_ty_flatten_loop(xa_append_fast(ms, al_tail(stk)), nullable, acc);
    } else {
      return xa_air_l_ty_flatten_loop(al_tail(stk), nullable, al_cons(int64_t{0}, acc));
    }
  } else if (al_truthy(xa_air_l_ty_opt_p(al_head(stk)))) {
    return xa_air_l_ty_flatten_loop(
      al_cons(xa_air_l_ty_opt_inner(al_head(stk)), al_tail(stk)),
      true,
      acc
    );
  } else if (al_is_str(al_head(stk)) &&
    (al_len(al_head(stk)) >= int64_t{5}) &&
    al_equal(al_sub(al_head(stk), int64_t{0}, int64_t{4}), "opt:")) {
    return xa_air_l_ty_flatten_loop(
      al_cons(xa_air_l_strip_opt_pfx(al_head(stk)), al_tail(stk)),
      true,
      acc
    );
  } else {
    return xa_air_l_ty_flatten_loop(al_tail(stk), nullable, al_cons(al_head(stk), acc));
  }
}

/// Flatten a normalized union or nullable type into `(nullable . member-types)`.
[[nodiscard]] AlVal xa_air_l_ty_flatten(auto pt) {
  return xa_air_l_ty_flatten_loop(al_list(pt), nullptr, nullptr);
}

/// Source-level guard expression for one flattened union member: `1` is a fixnum, a primitive type its own
/// predicate (a `!T` unique annotation guards as its base type), and anything else its struct, ADT, `pvec` or
/// tuple shape check (nil when it has no guard).
[[nodiscard]] AlVal xa_air_l_cmod_member_guard_expr(auto var_sym, auto m, auto cmod) {
  if (al_equal(m, int64_t{1})) {
    return al_list(al_sym("__xa_fixp"), var_sym);
  } else if (!al_is_str(m)) {
    return nullptr;
  } else {
    const auto b = al_if(((al_len(m) > int64_t{1}) && (al_at_c<0>(m) == int64_t{33})), [&]() { return al_sub(m, int64_t{1}, al_len(m)); }, [&]() { return m; });
    return al_or(
      xa_air_l_cmod_prim_guard_expr(var_sym, b),
      [&]() -> AlVal {
        return xa_air_l_cmod_struct_guard_nonopt(var_sym, b, cmod);
      }
    );
  }
}

/// Guard expressions of all union members in order, or nil as soon as one member has no synthesizable guard:
/// an unguardable member makes the union unconstrained, so no guard may be emitted for it at all.
[[nodiscard]] AlVal xa_air_l_cmod_or_guard_loop(auto var_sym, auto ms, auto cmod, auto acc) {
  if (al_is_null(ms)) {
    return al_reverse(acc);
  } else {
    const auto g = xa_air_l_cmod_member_guard_expr(var_sym, al_head(ms), cmod);
    if (al_is_null(g)) {
      return nullptr;
    } else {
      return xa_air_l_cmod_or_guard_loop(var_sym, al_tail(ms), cmod, al_cons(g, acc));
    }
  }
}

/// Synthesize a source-level runtime guard expression for a normalized string type code (`opt:<inner>`,
/// `tup:<N>`, `pvec`, struct or ADT).
[[nodiscard]] AlVal xa_air_l_cmod_str_guard_expr(auto var_sym, auto pt, auto cmod) {
  if ((al_len(pt) >= int64_t{5}) && al_equal(al_sub(pt, int64_t{0}, int64_t{4}), "opt:")) {
    const auto inner = xa_air_l_strip_opt_pfx(pt);
    const auto ig = al_or(
      xa_air_l_cmod_prim_guard_expr(var_sym, inner),
      [&]() -> AlVal {
        return xa_air_l_cmod_struct_guard_nonopt(var_sym, inner, cmod);
      }
    );
    if (al_is_null(ig)) {
      return nullptr;
    } else {
      return al_list(al_sym("or"), al_list(al_sym("__xa_b_null"), var_sym), ig);
    }
  } else {
    return xa_air_l_cmod_struct_guard_nonopt(var_sym, pt, cmod);
  }
}

/// Synthesize a source-level runtime guard expression validating a struct, ADT, `pvec`, `future`,
/// `tup:<N>`, `opt:<inner>`, `(or ...)` union, or `(opt ...)` nullable value.
[[nodiscard]] AlVal xa_air_l_cmod_struct_guard_expr(auto var_sym, auto pt, auto cmod) {
  if (al_is_str(pt)) {
    return xa_air_l_cmod_str_guard_expr(var_sym, pt, cmod);
  } else if (al_truthy(xa_air_l_ty_or_p(pt)) || al_truthy(xa_air_l_ty_opt_p(pt))) {
    const auto fl = xa_air_l_ty_flatten(pt);
    const auto gs = xa_air_l_cmod_or_guard_loop(var_sym, al_tail(fl), cmod, nullptr);
    if (al_is_null(gs)) {
      return nullptr;
    } else if (al_is_null(al_head(fl))) {
      if (al_is_null(al_tail(gs))) {
        return al_head(gs);
      } else {
        return al_cons(al_sym("or"), gs);
      }
    } else {
      return al_cons(al_sym("or"), al_cons(al_list(al_sym("__xa_b_null"), var_sym), gs));
    }
  } else {
    return nullptr;
  }
}

/// Wrap a compiler-module function body in a `let` checking its struct/ADT return guard before returning.
[[nodiscard]] AlVal xa_air_l_cmod_wrap_ret_guard(auto body, auto rtype, auto cmod) {
  const auto g = xa_air_l_cmod_struct_guard_expr(al_sym("__air_ret"), rtype, cmod);
  if (al_is_null(g)) {
    return body;
  } else {
    return al_list(
      al_list(
        al_sym("let"),
        al_list(
          al_list(
            al_sym("__air_ret"),
            xa_air_l_cmod_body_expr(al_narrow<std::vector<AlVal>>(body))
          )
        ),
        al_list(
          al_sym("if"),
          g,
          al_sym("__air_ret"),
          sexp(al_sym("__xa_b_error"), "Runtime type error\n")
        )
      )
    );
  }
}

/// Check whether any parameter in a compiler-module function signature requires a synthesized struct/ADT/union
/// runtime guard.
[[nodiscard]] AlVal xa_air_l_cmod_has_struct_param_p(auto ptypes, auto cmod) {
  if (al_is_null(ptypes)) {
    return nullptr;
  } else {
    const auto pt = al_head(ptypes);
    if (!(al_is_null(xa_air_l_cmod_struct_guard_expr(al_sym("p"), pt, cmod)))) {
      return true;
    } else {
      return xa_air_l_cmod_has_struct_param_p(al_tail(ptypes), cmod);
    }
  }
}

/// Zip parameter symbols with their declared types in reverse order for inside-out guard wrapping.
[[nodiscard]] std::pair<std::vector<AlVal>, std::vector<AlVal>> xa_air_l_cmod_rev_param_types(std::vector<AlVal> params, std::vector<AlVal> ptypes, std::vector<AlVal> pacc, std::vector<AlVal> tacc) {
  if (al_list_empty(params)) {
    return std::pair<std::vector<AlVal>, std::vector<AlVal>>{pacc, tacc};
  } else {
    const auto pt = al_if(al_is_pair(ptypes), [&]() { return al_head(ptypes); }, [&]() { return int64_t{0}; });
    const auto npt = al_if(al_is_pair(ptypes), [&]() { return al_tail(ptypes); }, [&]() { return nullptr; });
    return xa_air_l_cmod_rev_param_types(
      al_tail(params),
      npt,
      al_cons(al_head(params), pacc),
      al_cons(pt, tacc)
    );
  }
}

/// Wrap a function body in nested `if` runtime struct/ADT parameter guards preserving left-to-right check order.
[[nodiscard]] std::vector<AlVal> xa_air_l_cmod_wrap_param_guards_rev(std::vector<AlVal> rparams, std::vector<AlVal> rptypes, std::vector<AlVal> body, auto cmod) {
  if (al_list_empty(rparams) || al_list_empty(rptypes)) {
    return body;
  } else {
    const auto p = al_head(rparams);
    const auto pt = al_head(rptypes);
    const auto g0 = xa_rec_param_guard_refine(p, pt, xa_air_l_cmod_struct_guard_expr(p, pt, cmod));
    const auto g = xa_vecn_join_guard(
      g0,
      xa_vecn_param_len_guard(p, pt, al_tail(rparams), al_tail(rptypes))
    );
    const auto nbody = [&]() -> AlVal {
      if (al_is_null(g)) {
        return body;
      } else {
        return al_list(
          al_list(
            al_sym("if"),
            g,
            xa_air_l_cmod_body_expr(body),
            sexp(al_sym("__xa_b_error"), "Runtime type error\n")
          )
        );
      }
    }();
    return xa_air_l_cmod_wrap_param_guards_rev(al_tail(rparams), al_tail(rptypes), nbody, cmod);
  }
}

/// The struct/ADT and linear-length guards are emitted as source calls to pure `__xa_b_*` aliases and special forms
/// (and bind `__air_ret`/`__air_tag`). A user parameter with one of these names would capture them, so such params
/// are alpha-renamed first; the self-tail guard bypass (`xa-air-l-s1-pure-p`) also reads this list as the pure set.
[[nodiscard]] XaAirLStrList xa_air_l_cmod_guard_reserved_names() {
  return al_list(
    "__xa_b_vecp",
    "__xa_b_vec-len",
    "__xa_b_vec-ref",
    "__xa_b_eq",
    "__xa_b_fx=",
    "__xa_b_fx>=",
    "__xa_b_fx<=",
    "__xa_b_fx<",
    "__xa_fixp",
    "__xa_b_numberp",
    "__xa_b_>=",
    "__xa_b_<",
    "__xa_b_<=",
    "__xa_b_fxand",
    "__xa_b_fxshr",
    "__xa_b_null",
    "__xa_b_f64p",
    "__xa_b_stringp",
    "__xa_b_symbolp",
    "__xa_b_pairp",
    "__xa_b_not",
    "__xa_b_=",
    "__xa_b_+",
    "__xa_b_*",
    "__xa_b_fx-",
    "__xa_b_fxmod",
    "__xa_b_fx/",
    "__xa_b_functionp",
    "__xa_b_mapp",
    "__xa_b_slicep",
    "__xa_b_strbufp",
    "__xa_b_ext-bytes-p",
    "__xa_b_mut-bytes-p",
    "__xa_b_pidp",
    "__xa_b_futurep",
    "__xa_b_i64-vecp",
    "__xa_b_f64-vecp",
    "__xa_b_f32-vecp",
    "__xa_b_i32-vecp",
    "__xa_b_u8-vecp",
    "__xa_b_len",
    "__xa_b_map-has",
    "__xa_b_map-get",
    "__xa_b_map-len",
    "__xa_b_fx+",
    "__xa_b_error",
    "and",
    "or",
    "if",
    "let",
    "quote",
    "__air_ret",
    "__air_tag",
    "__air_rv",
    "__air_pcnt",
    "__air_pshf",
    "__air_proot",
    "__air_ptail",
    "__xa_plain_vec_p",
    "__xa_raw_f64_struct_p",
    "__xa_raw_i64_struct_p"
  );
}

/// Check whether any parameter name collides with the builtins/temporaries referenced by synthesized
/// struct/ADT guards.
[[nodiscard]] bool xa_air_l_cmod_any_reserved_param_p(std::vector<AlVal> params) {
  if (al_list_empty(params)) {
    return false;
  } else if (al_is_sym(al_head(params)) &&
    xa_air_l_cmod_in_str_list_p(
      al_str(al_head(params)),
      xa_air_l_cmod_guard_reserved_names()
    )) {
    return true;
  } else {
    return xa_air_l_cmod_any_reserved_param_p(al_tail(params));
  }
}

/// Generate fresh `__xa_gp<idx>` alpha-renamed parameter symbols so guard expressions cannot be shadowed
/// by user parameters.
[[nodiscard]] XaAirLSymList xa_air_l_cmod_guard_fresh_params(std::vector<AlVal> params, int64_t idx, XaAirLSymList acc) {
  if (al_list_empty(params)) {
    return al_reverse(acc);
  } else {
    return xa_air_l_cmod_guard_fresh_params(
      al_tail(params),
      (idx + int64_t{1}),
      al_cons(al_sym(al_cat("__xa_gp", al_str(idx))), acc)
    );
  }
}

/// Recognize a genuine pre-`-O2` generated `__xa_raw_i64_ref` field accessor (whose i64 result can be a bignum,
/// skipping a fixnum-only return guard).
[[nodiscard]] bool xa_air_l_cmod_raw_i64_ref_p(std::string fname, std::vector<AlVal> body, auto cmod) {
  const auto tt = xa_cmod_typtbl(cmod);
  const auto st = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(al_tail(tt)); });
  return al_truthy(xa_typ_stypes_has_ri64_ref_p(fname, body, st));
}

/// Recognize a genuine pre-`-O2` generated raw-i64-struct constructor or single-field `vec-set` updater whose `i64`
/// parameters accept bignums within 64-bit range.
[[nodiscard]] AlVal xa_air_l_cmod_raw_i64_ctor_p(std::string fname, auto rtype, auto body, auto cmod) {
  if (al_is_null(xa_typ_struct_all_i64_p(rtype, cmod))) {
    return nullptr;
  } else {
    const auto tt = xa_cmod_typtbl(cmod);
    const auto st = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(al_tail(tt)); });
    return xa_typ_stypes_has_ri64_ctor_p(fname, body, st);
  }
}

/// Map a compiler-module type code (`1` -> `i64`, primitive type string) to a scalar AIR guard name,
/// excluding `any`/`bool`/struct/ADT/`pvec`/`tup:`/`opt:`/length-indexed types (`future` uses scalar `h.check`).
[[nodiscard]] AlVal xa_air_l_cmod_type_sym_name(auto tc, auto allowbig) {
  if (al_truthy(allowbig) && al_equal(tc, int64_t{1})) {
    return nullptr;
  } else if (al_is_null(tc) || al_equal(tc, int64_t{0}) || al_equal(tc, "bool") || al_equal(tc, "pvec")) {
    return nullptr;
  } else if (al_equal(tc, int64_t{1})) {
    return "i64";
  } else if (!al_is_null(xa_air_l_vn_spec(tc))) {
    return nullptr;
  } else if (al_truthy(xa_sym_lit_p(tc))) {
    return nullptr;
  } else if (al_is_str(tc)) {
    if (((al_len(tc) >= int64_t{7}) && al_equal(al_sub(tc, int64_t{0}, int64_t{7}), "struct:")) ||
      al_truthy(xa_typ_rec_code_p(tc)) ||
      ((al_len(tc) >= int64_t{4}) && al_equal(al_sub(tc, int64_t{0}, int64_t{4}), "adt:")) ||
      ((al_len(tc) >= int64_t{5}) && al_equal(al_sub(tc, int64_t{0}, int64_t{4}), "tup:")) ||
      ((al_len(tc) >= int64_t{5}) && al_equal(al_sub(tc, int64_t{0}, int64_t{4}), "opt:"))) {
      return nullptr;
    } else {
      return tc;
    }
  } else {
    return nullptr;
  }
}

/// Map a type string (stripping any leading `!`) to its canonical AIR guard kind.
[[nodiscard]] AlVal xa_air_l_cmod_guard_kind_str(auto s) {
  if ((al_len(s) > int64_t{1}) && (al_at_c<0>(s) == int64_t{33})) {
    return xa_air_l_guard_kind_sym(al_sub(s, int64_t{1}, al_len(s)));
  } else {
    return xa_air_l_guard_kind_sym(s);
  }
}

/// Validate compiler-module function parameters and pair each name with its scalar AIR guard kind.
[[nodiscard]] AlVal xa_air_l_cmod_collect_params(auto ps, auto ptypes, auto allowbig, auto seen, auto raws_rev) {
  if (al_is_null(ps)) {
    return xa_air_ok(al_cons(al_reverse(raws_rev), seen));
  } else {
    const auto p = al_head(ps);
    if (!al_is_sym(p)) {
      return xa_air_err("air-lower: malformed parameter");
    } else {
      const auto nm = xa_air_l_var_sym_str(p);
      if (al_is_null(nm)) {
        return xa_air_err("air-lower: invalid parameter name");
      } else if (al_truthy(xa_sb_has_p(nm, seen))) {
        return xa_air_err(al_cat("air-lower: duplicate parameter ", nm));
      } else {
        const auto pt = al_if(al_is_pair(ptypes), [&]() { return al_head(ptypes); }, [&]() { return int64_t{0}; });
        const auto npt = al_if(al_is_pair(ptypes), [&]() { return al_tail(ptypes); }, [&]() { return nullptr; });
        const auto ts = xa_air_l_cmod_type_sym_name(pt, allowbig);
        const auto gk = al_if(al_is_null(ts), [&]() { return nullptr; }, [&]() { return xa_air_l_cmod_guard_kind_str(ts); });
        return xa_air_l_cmod_collect_params(
          al_tail(ps),
          npt,
          allowbig,
          xa_sb_put(nm, true, seen),
          al_cons(al_cons(nm, gk), raws_rev)
        );
      }
    }
  }
}

/// Convert a compiler-module function's list of declared capability strings into an AIR capability bitmask.
[[nodiscard]] AlVal xa_air_l_cmod_caps_mask(auto dcaps, auto mask) {
  if (al_is_null(dcaps)) {
    return xa_air_ok(mask);
  } else {
    const auto raw = al_head(dcaps);
    const auto low = al_string_downcase(raw);
    const auto bit = xa_air_cap_bit(low);
    if (al_equal(low, "pure")) {
      return xa_air_err("air-lower: !pure is removed; functions are pure by default");
    } else if (bit == int64_t{0}) {
      return xa_air_err(al_cat("air-lower: unknown capability !", raw));
    } else {
      return xa_air_l_cmod_caps_mask(al_tail(dcaps), (mask | bit));
    }
  }
}

/// Build a non-optional structured return-guard descriptor for structs, `pvec`, `future`, `tup:<N>`, the
/// Wave-T9B length-indexed vector descriptors, or ADTs.
[[nodiscard]] AlVal xa_air_l_cmod_struct_ret_guard_nonopt(auto pt, auto cmod) {
  if (!al_is_str(pt)) {
    return nullptr;
  } else if (al_truthy(xa_sym_lit_p(pt))) {
    return al_list(al_sym("symlit"), xa_sym_lit_name(pt));
  } else if (al_truthy(xa_typ_rec_code_p(pt))) {
    return al_list(al_sym("rec"), xa_rec_code_canon(pt), xa_rec_pred_name(pt, cmod));
  } else if (al_equal(pt, "pvec")) {
    return al_list(al_sym("pvec"));
  } else if (al_equal(pt, "future")) {
    return "future";
  } else if (!al_is_null(xa_air_l_vn_spec(pt))) {
    const auto sp = xa_air_l_vn_spec(pt);
    if (al_equal(al_head(sp), "vec")) {
      return al_list(al_sym("tup"), al_tail(sp));
    } else if (al_is_null(al_tail(sp))) {
      return xa_air_l_cmod_guard_kind_str(al_head(sp));
    } else {
      return al_list(al_sym("tvec"), al_head(sp), al_tail(sp));
    }
  } else if ((al_len(pt) >= int64_t{5}) && al_equal(al_sub(pt, int64_t{0}, int64_t{4}), "tup:")) {
    const auto n = xa_air_l_parse_uint(al_sub(pt, int64_t{4}, al_len(pt)));
    if (al_is_null(n)) {
      return nullptr;
    } else {
      return al_list(al_sym("tup"), n);
    }
  } else {
    const auto nf = xa_typ_struct_nf(pt, cmod);
    if (al_is_int(nf)) {
      const auto tsym = xa_air_l_cmod_tag_sym_name(al_narrow<std::string>(pt));
      if (al_truthy(xa_typ_struct_all_f64_p(pt, cmod)) && (nf >= int64_t{1})) {
        return al_list(al_sym("raw-f64-struct"), nf, tsym);
      } else if (al_truthy(xa_typ_struct_all_i64_p(pt, cmod)) && (nf >= int64_t{1})) {
        return al_list(al_sym("raw-i64-struct"), nf, tsym);
      } else {
        return al_list(al_sym("struct"), nf, tsym);
      }
    } else if ((!(al_is_null(xa_typ_data_rec(pt, cmod)))) ||
      ((al_len(pt) >= int64_t{4}) && al_equal(al_sub(pt, int64_t{0}, int64_t{4}), "adt:"))) {
      const auto dpt = al_if(((al_len(pt) >= int64_t{4}) && al_equal(al_sub(pt, int64_t{0}, int64_t{4}), "adt:")), [&]() { return al_cat("data:", al_sub(pt, int64_t{4}, al_len(pt))); }, [&]() { return pt; });
      const auto drec = xa_typ_data_rec(dpt, cmod);
      if (al_is_null(drec)) {
        return nullptr;
      } else {
        return al_list(al_sym("adt"), al_head(drec), xa_list_len(al_nth(int64_t{1}, drec)));
      }
    } else {
      return nullptr;
    }
  }
}

/// Structured guard descriptor for one flattened union member: a scalar AIR kind name, or the composite
/// descriptor of a struct, ADT, `pvec` or tuple member (nil when the member has no runtime guard).
[[nodiscard]] AlVal xa_air_l_cmod_member_ret_guard(auto m, auto cmod) {
  if (al_equal(m, int64_t{1})) {
    return "fix";
  } else if (!al_is_str(m)) {
    return nullptr;
  } else {
    return al_or(
      xa_air_l_cmod_struct_ret_guard_nonopt(m, cmod),
      [&]() -> AlVal {
        return xa_air_l_cmod_guard_kind_str(m);
      }
    );
  }
}

/// Member descriptors of a union in order, or nil as soon as one member has no guard (which leaves the union
/// unconstrained, so no guard may be emitted for it).
[[nodiscard]] AlVal xa_air_l_cmod_or_ret_guard_loop(auto ms, auto cmod, auto acc) {
  if (al_is_null(ms)) {
    return al_reverse(acc);
  } else {
    const auto d = xa_air_l_cmod_member_ret_guard(al_head(ms), cmod);
    if (al_is_null(d)) {
      return nullptr;
    } else {
      return xa_air_l_cmod_or_ret_guard_loop(al_tail(ms), cmod, al_cons(d, acc));
    }
  }
}

/// Build a structured return-guard descriptor for a struct, `pvec`, `future`, `tup:<N>`, `opt:<inner>`, ADT,
/// `(or ...)` union, or `(opt ...)` nullable return type.
[[nodiscard]] AlVal xa_air_l_cmod_struct_ret_guard(auto pt, auto cmod) {
  if (al_truthy(xa_air_l_ty_or_p(pt)) || al_truthy(xa_air_l_ty_opt_p(pt))) {
    const auto fl = xa_air_l_ty_flatten(pt);
    const auto ds = xa_air_l_cmod_or_ret_guard_loop(al_tail(fl), cmod, nullptr);
    if (al_is_null(ds)) {
      return nullptr;
    } else if (al_is_null(al_head(fl))) {
      if (al_is_null(al_tail(ds))) {
        return al_head(ds);
      } else {
        return al_cons(al_sym("or"), ds);
      }
    } else {
      return al_list(
        al_sym("opt"),
        al_if(al_is_null(al_tail(ds)), [&]() { return al_head(ds); }, [&]() { return al_cons(al_sym("or"), ds); })
      );
    }
  } else if (!al_is_str(pt)) {
    return nullptr;
  } else if ((al_len(pt) >= int64_t{5}) && al_equal(al_sub(pt, int64_t{0}, int64_t{4}), "opt:")) {
    const auto inner = xa_air_l_strip_opt_pfx(pt);
    const auto ig = al_or(
      xa_air_l_cmod_struct_ret_guard_nonopt(inner, cmod),
      [&]() -> AlVal {
        return xa_air_l_guard_kind_sym(inner);
      }
    );
    if (al_is_null(ig)) {
      return nullptr;
    } else {
      return al_list(al_sym("opt"), ig);
    }
  } else {
    return xa_air_l_cmod_struct_ret_guard_nonopt(pt, cmod);
  }
}

/// Return type a definition's runtime return guard checks. An unannotated definition's type is only inferred, and
/// the checker infers a singleton symbol type (or a closed union of them) for a body returning symbol literals; its
/// guard widens to plain `sym` (`(? sym)` when nullable), the guard such a body got before Wave-T12, so a tail call
/// to a differently typed callee keeps its constant-space `rt_tail_guard` form. A declared return keeps its exact type.
[[nodiscard]] AlVal xa_air_l_cmod_guard_ret_type(auto fname, auto rtype, auto cmod) {
  if (!(al_is_null(xa_cmod_declared_retcnt(fname, cmod)))) {
    return rtype;
  } else if (al_truthy(xa_sym_lit_p(rtype))) {
    return "sym";
  } else if (al_truthy(xa_typ_rec_code_p(rtype))) {
    return "map";
  } else if (al_is_str(rtype) &&
    (al_len(rtype) >= int64_t{8}) &&
    al_equal(al_sub(rtype, int64_t{0}, int64_t{8}), "opt:rec:")) {
    return "opt:map";
  } else if (al_truthy(xa_air_l_ty_or_p(rtype)) ||
    al_truthy(xa_air_l_ty_opt_p(rtype)) ||
    (al_is_str(rtype) &&
      (al_len(rtype) >= int64_t{5}) &&
      al_equal(al_sub(rtype, int64_t{0}, int64_t{4}), "opt:"))) {
    const auto fl = xa_air_l_ty_flatten(rtype);
    if (!al_truthy(xa_sym_all_lit_p(al_tail(fl)))) {
      return rtype;
    } else if (al_truthy(al_head(fl))) {
      return "opt:sym";
    } else {
      return "sym";
    }
  } else {
    return rtype;
  }
}

/// Convert one compiled-module (`cmod`) function record into an AIR-lowerable def record with struct/ADT
/// guards, tracing, and caps.
[[nodiscard]] AlVal xa_air_l_cmod_build_def(auto fname, auto frec, auto cmod, auto ftypes, auto fncaps, auto tfn) {
  if (al_equal(fname, "xa-std-lparen")) {
    return xa_air_ok(
      al_list(
        "xa-std-lparen",
        nullptr,
        int64_t{1},
        int64_t{0},
        al_list(xa_std_lparen()),
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr
      )
    );
  } else if (al_equal(fname, "xa-std-rparen")) {
    return xa_air_ok(
      al_list(
        "xa-std-rparen",
        nullptr,
        int64_t{1},
        int64_t{0},
        al_list(xa_std_rparen()),
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr
      )
    );
  } else {
    const auto oparams0 = al_nth(int64_t{2}, frec);
    const auto body0 = al_nth(int64_t{3}, frec);
    const auto obody1 = al_if(al_is_null(body0), [&]() { return al_list(nullptr); }, [&]() { return body0; });
    const auto fthit = al_if(al_is_null(ftypes), [&]() { return nullptr; }, [&]() { return xa_sb_get(fname, ftypes); });
    const auto ptypes = al_if(al_is_null(fthit), [&]() { return nullptr; }, [&]() { return al_head(al_tail(fthit)); });
    const auto rtype = al_if(al_is_null(fthit), [&]() { return int64_t{0}; }, [&]() { return xa_air_l_cmod_guard_ret_type(fname, al_tail(al_tail(fthit)), cmod); });
    const auto sguard = xa_air_l_cmod_struct_ret_guard(rtype, cmod);
    const auto symret = al_if(al_is_null(sguard), [&]() { return xa_air_l_cmod_struct_guard_expr(al_sym("__air_ret"), rtype, cmod); }, [&]() { return nullptr; });
    const auto guard_p = al_or(
      (!al_is_null(symret)),
      [&]() -> AlVal {
        return xa_air_l_cmod_has_struct_param_p(ptypes, cmod);
      }
    );
    const auto rename_p = al_and(guard_p, [&]() -> AlVal { return xa_air_l_cmod_any_reserved_param_p(oparams0); });
    const auto params0 = al_if(al_truthy(rename_p), [&]() { return xa_air_l_cmod_guard_fresh_params(oparams0, int64_t{0}, nullptr); }, [&]() { return oparams0; });
    const auto body1 = al_if(al_truthy(rename_p), [&]() { return al_list(al_cons(al_sym("let"), al_cons(xa_trace_param_bnds(oparams0, params0, nullptr), obody1))); }, [&]() { return obody1; });
    const auto traced_p = al_and((!al_is_null(tfn)), [&]() -> AlVal { return xa_trace_matches_p(tfn, fname); });
    const auto tr = al_if(al_truthy(traced_p), [&]() { return xa_maybe_trace_fn(fname, params0, body1, cmod); }, [&]() { return al_cons(params0, body1); });
    const auto use_params = al_head(tr);
    const auto body3 = al_tail(tr);
    const auto body3r = xa_vecn_wrap_ret_guards(body3, rtype, symret, use_params, ptypes, cmod);
    const auto body4 = [&]() -> AlVal {
      if (!al_truthy(guard_p)) {
        return body3r;
      } else {
        const auto rp = xa_air_l_cmod_rev_param_types(use_params, ptypes, {}, {});
        return xa_vlin_wrap_param_guards(al_head(rp), al_tail(rp), body3r, cmod, rtype);
      }
    }();
    const auto body = xa_air_l_strip_contracts(body4);
    const auto allowbig = xa_air_l_cmod_raw_i64_ctor_p(al_narrow<std::string>(fname), rtype, obody1, cmod);
    const auto pr = xa_air_l_cmod_collect_params(use_params, ptypes, allowbig, AlMap{}, nullptr);
    if (al_truthy(xa_air_err_p(pr))) {
      return pr;
    } else if (xa_list_len(use_params) > int64_t{1030}) {
      return xa_air_err(al_cat("air-lower: Too many function parameters (max 1030) in ", fname));
    } else if (al_is_null(body)) {
      return xa_air_err(al_cat("air-lower: empty body in ", fname));
    } else {
      const auto chit = al_if(al_is_null(fncaps), [&]() { return nullptr; }, [&]() { return xa_sb_get(fname, fncaps); });
      const auto cspec = al_if((al_is_null(chit) || al_is_null(al_tail(chit))), [&]() { return nullptr; }, [&]() { return al_tail(chit); });
      const auto dcaps0 = al_if(al_is_null(cspec), [&]() { return nullptr; }, [&]() { return al_head(cspec); });
      const auto need_io = al_and(
        (!al_is_null(tfn)),
        [&]() -> AlVal {
          return al_or(traced_p, [&]() -> AlVal { return (!al_truthy(xa_trace_std_helper_p(fname))); });
        }
      );
      const auto dcaps = al_if((al_truthy(need_io) && al_is_null(xa_air_l_cmod_in_str_list_p("io", dcaps0))), [&]() { return al_cons("io", dcaps0); }, [&]() { return dcaps0; });
      const auto cr = al_if(al_is_null(dcaps), [&]() { return xa_air_ok(int64_t{0}); }, [&]() { return xa_air_l_cmod_caps_mask(dcaps, int64_t{0}); });
      if (al_truthy(xa_air_err_p(cr))) {
        return cr;
      } else {
        const auto pinfo = xa_air_l_finalize_params_loop(
          al_head(al_tail(pr)),
          al_tail(al_tail(pr)),
          int64_t{0},
          nullptr,
          nullptr,
          nullptr
        );
        const auto rsym_str = [&]() -> AlVal {
          if (!al_is_null(sguard)) {
            return nullptr;
          } else if (al_equal(rtype, int64_t{1}) &&
            xa_air_l_cmod_raw_i64_ref_p(al_narrow<std::string>(fname), obody1, cmod)) {
            return nullptr;
          } else if ((al_equal(rtype, int64_t{0}) ||
              al_equal(rtype, "bool") ||
              al_truthy(xa_air_l_ty_or_p(rtype)) ||
              al_truthy(xa_air_l_ty_opt_p(rtype))) &&
            al_equal(xa_cmod_declared_retcnt(fname, cmod), int64_t{1})) {
            return "any";
          } else {
            return xa_air_l_cmod_type_sym_name(rtype, nullptr);
          }
        }();
        const auto has_ret = ((!al_is_null(sguard)) || (!al_is_null(rsym_str)));
        const auto rgk = [&]() -> AlVal {
          if (!al_is_null(sguard)) {
            return sguard;
          } else if (al_truthy(has_ret)) {
            return xa_air_l_cmod_guard_kind_str(rsym_str);
          } else {
            return nullptr;
          }
        }();
        const auto rguards = al_if(al_is_null(rgk), [&]() { return nullptr; }, [&]() { return al_list(rgk); });
        const auto fbip_pn = xa_air_l_cmod_fbip_slot(fname, al_nth(int64_t{2}, pinfo), cmod);
        const auto kst = xa_append_fast(
          al_if(al_truthy(guard_p), [&]() { return xa_air_l_cmod_raw_struct_params(use_params, ptypes, cmod, nullptr); }, [&]() { return nullptr; }),
          xa_air_l_cmod_uniq_params(fname, use_params, cmod)
        );
        const auto sgi = [&]() -> AlVal {
          if (al_truthy(guard_p) && (!al_truthy(traced_p))) {
            return al_list(
              body3r,
              use_params,
              ptypes,
              xa_air_l_cmod_param_descs(use_params, ptypes, cmod, nullptr),
              rtype
            );
          } else {
            return nullptr;
          }
        }();
        return xa_air_ok(
          xa_dws_def_with_info(
            al_list(
              fname,
              al_nth(int64_t{0}, pinfo),
              int64_t{1},
              al_tail(cr),
              body,
              nullptr,
              al_nth(int64_t{1}, pinfo),
              rguards,
              has_ret,
              al_nth(int64_t{2}, pinfo),
              fbip_pn,
              kst,
              sgi
            ),
            fname,
            cmod
          )
        );
      }
    }
  }
}

/// FBIP def slot `(rlin-names mlin-names [uret-tbl])`: the `-O2` linear-ownership parameter names, plus the module's
/// uniqueness table when any definition declares a `!T` signature, so a `!T`-returning call result updates in place.
[[nodiscard]] AlVal xa_air_l_cmod_fbip_slot(auto fname, auto pnames, auto cmod) {
  const auto pn = al_if(al_truthy(xa_cmod_o2_p(cmod)), [&]() { return xa_air_l_cmod_fbip_pnames_loop(fname, pnames, cmod, nullptr, nullptr); }, [&]() { return nullptr; });
  const auto ut = xa_cmod_utbl(cmod);
  const auto uret = al_if(((!al_is_null(ut)) && al_truthy(xa_sb_has_p(" ?has_uniq", ut))), [&]() { return ut; }, [&]() { return nullptr; });
  if (al_is_null(uret)) {
    return pn;
  } else if (al_is_null(pn)) {
    return al_list(nullptr, nullptr, uret);
  } else {
    return al_list(al_nth(int64_t{0}, pn), al_nth(int64_t{1}, pn), uret);
  }
}

/// Unique (`!T`) parameters `(pname uniq base)` of a definition from the uniqueness table (whose checker guarantees
/// affine use), for in-place updates (`xa-air-l-fbip-upd-lbl`).
[[nodiscard]] AlVal xa_air_l_cmod_uniq_params(auto fname, auto params, auto cmod) {
  const auto uhit = xa_uq_utbl_get(fname, xa_cmod_utbl(cmod));
  if (al_is_null(uhit) || (!al_is_pair(al_tail(uhit)))) {
    return nullptr;
  } else {
    return xa_air_l_cmod_uniq_params_loop(params, al_head(al_tail(uhit)), nullptr);
  }
}

/// Zip parameter names with their unique container kinds.
[[nodiscard]] AlVal xa_air_l_cmod_uniq_params_loop(auto params, auto puniqs, auto acc) {
  if (al_is_null(params) || (!al_is_pair(puniqs))) {
    return al_reverse(acc);
  } else {
    const auto pn = al_if(al_is_sym(al_head(params)), [&]() { return al_str(al_head(params)); }, [&]() { return al_head(params); });
    return xa_air_l_cmod_uniq_params_loop(
      al_tail(params),
      al_tail(puniqs),
      al_if((al_is_str(pn) && al_is_str(al_head(puniqs))), [&]() { return al_cons(al_list(pn, al_sym("uniq"), al_head(puniqs)), acc); }, [&]() { return acc; })
    );
  }
}

/// Struct guard descriptor (`xa-air-l-cmod-struct-ret-guard`) of each parameter's type, nil for the unguarded ones.
[[nodiscard]] AlVal xa_air_l_cmod_param_descs(auto params, auto ptypes, auto cmod, auto acc) {
  if (al_is_null(params)) {
    return al_reverse(acc);
  } else {
    return xa_air_l_cmod_param_descs(
      al_tail(params),
      al_if(al_is_pair(ptypes), [&]() { return al_tail(ptypes); }, [&]() { return nullptr; }),
      cmod,
      al_cons(al_if(al_is_pair(ptypes), [&]() { return xa_air_l_cmod_struct_ret_guard(al_head(ptypes), cmod); }, [&]() { return nullptr; }), acc)
    );
  }
}

/// Struct parameters of a definition whose struct guard wraps the whole body: raw f64/i64 ones `(pname sub nf)`, whose
/// fields can be read unchecked inside it (see `xa-air-l-known-raw-struct-nf`), and boxed ones `(pname 'st (nf . tag))`,
/// whose -O2 inlined accessor calls skip the shape test (see `xa-air-l-sacc-proven-p`).
[[nodiscard]] AlVal xa_air_l_cmod_raw_struct_params(auto params, auto ptypes, auto cmod, auto acc) {
  if (al_is_null(params) || (!al_is_pair(ptypes))) {
    return al_reverse(acc);
  } else {
    const auto d = xa_air_l_cmod_struct_ret_guard(al_head(ptypes), cmod);
    const auto pn = al_if(al_is_sym(al_head(params)), [&]() { return al_str(al_head(params)); }, [&]() { return al_head(params); });
    return xa_air_l_cmod_raw_struct_params(
      al_tail(params),
      al_tail(ptypes),
      cmod,
      [&]() -> AlVal {
        if (!(al_is_pair(d) && al_is_str(pn))) {
          return acc;
        } else if (al_eq(al_head(d), al_sym("raw-f64-struct"))) {
          return al_cons(al_list(pn, int64_t{120}, al_nth(int64_t{1}, d)), acc);
        } else if (al_eq(al_head(d), al_sym("raw-i64-struct"))) {
          return al_cons(al_list(pn, int64_t{152}, al_nth(int64_t{1}, d)), acc);
        } else if (al_eq(al_head(d), al_sym("struct"))) {
          return al_cons(al_list(pn, al_sym("st"), al_cons(al_nth(int64_t{1}, d), al_nth(int64_t{2}, d))), acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Iterate over a compiler module's ordered function names to build normalized AIR def records and
/// signature entries.
[[nodiscard]] AlVal xa_air_l_cmod_scan_defs_loop(auto names, auto funs, auto cmod, auto ftypes, auto fncaps, auto tfn, auto fn_sigs, auto defs_rev) {
  if (al_is_null(names)) {
    return xa_air_ok(al_cons(fn_sigs, defs_rev));
  } else {
    const auto fname = al_head(names);
    const auto fhit = xa_sb_get(fname, funs);
    if (al_is_null(fhit)) {
      return xa_air_l_cmod_scan_defs_loop(
        al_tail(names),
        funs,
        cmod,
        ftypes,
        fncaps,
        tfn,
        fn_sigs,
        defs_rev
      );
    } else if (al_truthy(xa_sb_has_p(fname, fn_sigs))) {
      return xa_air_err(al_cat("air-lower: duplicate function ", fname));
    } else {
      const auto dr = xa_air_l_cmod_build_def(fname, al_tail(fhit), cmod, ftypes, fncaps, tfn);
      if (al_truthy(xa_air_err_p(dr))) {
        return dr;
      } else {
        const auto d = al_tail(dr);
        const auto nsigs = xa_sb_put(
          fname,
          al_list(
            xa_list_len(al_nth(int64_t{1}, d)),
            al_nth(int64_t{2}, d),
            al_nth(int64_t{3}, d),
            al_nth(int64_t{7}, d),
            nullptr
          ),
          fn_sigs
        );
        return xa_air_l_cmod_scan_defs_loop(
          al_tail(names),
          funs,
          cmod,
          ftypes,
          fncaps,
          tfn,
          nsigs,
          al_cons(d, defs_rev)
        );
      }
    }
  }
}

/// Parse keyword-style `cmod` lowering options (`mod-name`, `pure-clo`, `ext-sigs`) from a property list.
[[nodiscard]] AlVal xa_air_l_cmod_parse_plist(auto xs, auto mn, auto pc, auto es) {
  if (al_is_null(xs) || al_is_null(al_tail(xs))) {
    return al_list(mn, pc, es);
  } else {
    const auto k = al_string_downcase(al_str(al_head(xs)));
    const auto v = al_head(al_tail(xs));
    if (al_equal(k, "mod-name") || al_equal(k, ":mod-name")) {
      return xa_air_l_cmod_parse_plist(
        al_tail(al_tail(xs)),
        al_if(al_is_str(v), [&]() { return v; }, [&]() { return mn; }),
        pc,
        es
      );
    } else if (al_equal(k, "pure-clo") ||
      al_equal(k, ":pure-clo") ||
      al_equal(k, "pure-clo-verified") ||
      al_equal(k, ":pure-clo-verified")) {
      return xa_air_l_cmod_parse_plist(al_tail(al_tail(xs)), mn, v, es);
    } else if (al_equal(k, "ext-sigs") || al_equal(k, ":ext-sigs")) {
      return xa_air_l_cmod_parse_plist(al_tail(al_tail(xs)), mn, pc, v);
    } else {
      return xa_air_l_cmod_parse_plist(al_tail(al_tail(xs)), mn, pc, es);
    }
  }
}

/// Normalize flexible `cmod` lowering options (nil, bool, map, plist, or positional list) into `(mod-name
/// pure-clo ext-sigs)`.
[[nodiscard]] AlVal xa_air_l_cmod_parse_opts(auto opts) {
  if (al_is_null(opts)) {
    return al_list("module", nullptr, nullptr);
  } else if (al_eq(opts, true)) {
    return al_list("module", true, nullptr);
  } else if (al_is_map(opts)) {
    const auto mn = al_get(opts, "mod-name");
    return al_list(
      al_if(al_is_str(mn), [&]() { return mn; }, [&]() { return "module"; }),
      al_get(opts, "pure-clo"),
      al_get(opts, "ext-sigs")
    );
  } else if (al_is_pair(opts)) {
    if (al_is_sym(al_head(opts))) {
      return xa_air_l_cmod_parse_plist(opts, "module", nullptr, nullptr);
    } else {
      const auto mn = al_nth(int64_t{0}, opts);
      return al_list(
        al_if(al_is_str(mn), [&]() { return mn; }, [&]() { return "module"; }),
        al_if(al_is_pair(al_tail(opts)), [&]() { return al_nth(int64_t{1}, opts); }, [&]() { return nullptr; }),
        al_if((al_is_pair(al_tail(opts)) && al_is_pair(al_tail(al_tail(opts)))), [&]() { return al_nth(int64_t{2}, opts); }, [&]() { return nullptr; })
      );
    }
  } else {
    return al_list("module", (!al_is_null(opts)), nullptr);
  }
}

/// True for the kinds a `list` guard accepts (`pair`, `nil`, or the `list` union itself).
[[nodiscard]] AlVal xa_air_l_cw_list_k_p(auto k) {
  return (al_equal(k, "pair") ||
    al_equal(k, "nil") ||
    al_equal(k, "list") ||
    al_equal(k, "plist") ||
    al_equal(k, "ppair"));
}

[[nodiscard]] AlVal xa_air_l_cw_plist_k_p(auto k) {
  return (al_equal(k, "nil") || al_equal(k, "plist") || al_equal(k, "ppair"));
}

/// True for the kinds a `number` guard accepts (fixnum, bigint, int union, boxed `f64`, or the `number` union itself).
[[nodiscard]] AlVal xa_air_l_cw_num_k_p(auto k) {
  return (al_equal(k, "fix") ||
    al_equal(k, "bigint") ||
    al_equal(k, "int") ||
    al_equal(k, "f64") ||
    al_equal(k, "number"));
}

/// True for a struct/tuple kind: `(S . desc)` for a value passing guard descriptor `desc` (`(raw-f64-struct nf tag)`,
/// `(raw-i64-struct nf tag)`, `(struct nf tag)`, `(adt base nvars)`, `(pvec)`, or `(tup n)`), or `(R lo hi [len])`
/// for a plain vector whose slot 0 is a fixnum ADT tag in `[lo, hi]` with optional exact length `len`.
[[nodiscard]] AlVal xa_air_l_cw_st_p(auto k) {
  return (al_is_pair(k) && (al_eq(al_head(k), al_sym("s")) || al_eq(al_head(k), al_sym("r"))));
}

/// True for an optional nullable kind `(O . inner)`.
[[nodiscard]] AlVal xa_air_l_cw_opt_p(auto k) {
  return (al_is_pair(k) && al_eq(al_head(k), al_sym("o")));
}

/// Exact plain boxed vector (subtag 104) length of a struct/tuple kind, or nil when unknown or raw-struct.
[[nodiscard]] AlVal xa_air_l_cw_st_plain_len(auto k) {
  if (!al_truthy(xa_air_l_cw_st_p(k))) {
    return nullptr;
  } else if (al_eq(al_head(k), al_sym("s"))) {
    const auto t1 = al_nth(int64_t{1}, k);
    if (al_eq(t1, al_sym("tup"))) {
      return al_nth(int64_t{2}, k);
    } else if (al_eq(t1, al_sym("struct"))) {
      return al_fx_add(al_nth(int64_t{2}, k), int64_t{1});
    } else if (al_eq(t1, al_sym("pvec"))) {
      return int64_t{5};
    } else {
      return nullptr;
    }
  } else if (xa_list_len(k) > int64_t{3}) {
    return al_nth(int64_t{3}, k);
  } else {
    return nullptr;
  }
}

/// AIR kind every value of struct/tuple kind `k` has: raw structs and length-indexed typed vectors keep their
/// own subtag kind, the others are plain vectors.
[[nodiscard]] AlVal xa_air_l_cw_st_base(auto k) {
  if (al_eq(al_head(k), al_sym("m")) || al_eq(al_head(k), al_sym("l"))) {
    return "map";
  } else if (al_eq(al_head(k), al_sym("s")) && al_eq(al_nth(int64_t{1}, k), al_sym("raw-f64-struct"))) {
    return "raw-f64-struct";
  } else if (al_eq(al_head(k), al_sym("s")) && al_eq(al_nth(int64_t{1}, k), al_sym("raw-i64-struct"))) {
    return "raw-i64-struct";
  } else if (al_eq(al_head(k), al_sym("s")) && al_eq(al_nth(int64_t{1}, k), al_sym("tvec"))) {
    return al_nth(int64_t{2}, k);
  } else {
    return "vec";
  }
}

/// Closed-world kind of a non-optional structured guard descriptor (`struct`, `raw-*`, `adt`, `pvec`, `tup`,
/// `tvec`), else `'none`. A `(or ...)` union admits values of several kinds at once, so it is deliberately
/// unknown here: no caller may read one concrete kind out of it, and no guard of it is ever proven redundant.
[[nodiscard]] AlVal xa_air_l_cw_desc_kind_nonopt(auto d) {
  if (al_is_str(d)) {
    return d;
  } else if (al_truthy(xa_air_l_gk_or_p(d))) {
    return al_sym("none");
  } else if (al_truthy(xa_air_l_gk_rec_p(d))) {
    return al_list(al_sym("m"), al_nth(int64_t{1}, d));
  } else if (al_is_pair(d) &&
    (al_eq(al_head(d), al_sym("raw-f64-struct")) ||
      al_eq(al_head(d), al_sym("raw-i64-struct")) ||
      al_eq(al_head(d), al_sym("struct")) ||
      al_eq(al_head(d), al_sym("adt")) ||
      al_eq(al_head(d), al_sym("pvec")) ||
      al_eq(al_head(d), al_sym("tup")) ||
      al_eq(al_head(d), al_sym("tvec")))) {
    return al_cons(al_sym("s"), d);
  } else {
    return al_sym("none");
  }
}

/// Closed-world kind of a structured guard descriptor (`struct`, `raw-*`, `adt`, `pvec`, `tup`, `tvec`, `opt`),
/// else `'none`.
[[nodiscard]] AlVal xa_air_l_cw_desc_kind(auto d) {
  if (al_is_pair(d) && al_eq(al_head(d), al_sym("opt"))) {
    const auto ik = xa_air_l_cw_desc_kind_nonopt(xa_air_l_gk_opt_inner(d));
    if (al_eq(ik, al_sym("none")) || al_equal(ik, "nil")) {
      return al_sym("none");
    } else {
      return al_cons(al_sym("o"), ik);
    }
  } else {
    return xa_air_l_cw_desc_kind_nonopt(d);
  }
}

/// True when every value of struct/tuple kind `k` passes the guard of struct/tuple kind `g`: equal kinds, an ADT tag
/// range inside `[base, base + nvars)`, or a plain-vec kind with exact length matching `(S tup n)`.
[[nodiscard]] AlVal xa_air_l_cw_st_sat_p(auto k, auto g) {
  if (al_equal(k, g)) {
    return true;
  } else if (al_is_pair(k) &&
    al_eq(al_head(k), al_sym("r")) &&
    al_eq(al_head(g), al_sym("s")) &&
    al_eq(al_nth(int64_t{1}, g), al_sym("adt"))) {
    return ((al_nth(int64_t{1}, k) >= al_nth(int64_t{2}, g)) &&
      (al_nth(int64_t{2}, k) < (al_nth(int64_t{2}, g) + al_nth(int64_t{3}, g))));
  } else if (al_eq(al_head(g), al_sym("s")) && al_eq(al_nth(int64_t{1}, g), al_sym("tup"))) {
    const auto kl = xa_air_l_cw_st_plain_len(k);
    return (al_is_int(kl) && al_equal(kl, al_nth(int64_t{2}, g)));
  } else {
    return nullptr;
  }
}

/// Join of two struct/tuple kinds: equal kind, hull of two ADT tag ranges (preserving equal length), ADT guard covering
/// a range, common exact plain-vec length `(S tup n)`, else join of their AIR kinds.
[[nodiscard]] AlVal xa_air_l_cw_st_join(auto a, auto b) {
  if (al_equal(a, b)) {
    return a;
  } else if (al_eq(al_head(a), al_sym("r")) && al_eq(al_head(b), al_sym("r"))) {
    const auto la = xa_air_l_cw_st_plain_len(a);
    const auto lb = xa_air_l_cw_st_plain_len(b);
    const auto lo = al_if((al_nth(int64_t{1}, a) < al_nth(int64_t{1}, b)), [&]() { return al_nth(int64_t{1}, a); }, [&]() { return al_nth(int64_t{1}, b); });
    const auto hi = al_if((al_nth(int64_t{2}, a) > al_nth(int64_t{2}, b)), [&]() { return al_nth(int64_t{2}, a); }, [&]() { return al_nth(int64_t{2}, b); });
    if (al_is_int(la) && al_equal(la, lb)) {
      return al_list(al_sym("r"), lo, hi, la);
    } else {
      return al_list(al_sym("r"), lo, hi);
    }
  } else if (al_eq(al_head(a), al_sym("r")) &&
    al_eq(al_head(b), al_sym("s")) &&
    al_truthy(xa_air_l_cw_st_sat_p(a, b))) {
    return b;
  } else if (al_eq(al_head(b), al_sym("r")) &&
    al_eq(al_head(a), al_sym("s")) &&
    al_truthy(xa_air_l_cw_st_sat_p(b, a))) {
    return a;
  } else {
    const auto la = xa_air_l_cw_st_plain_len(a);
    const auto lb = xa_air_l_cw_st_plain_len(b);
    if (al_is_int(la) && al_equal(la, lb)) {
      return al_list(al_sym("s"), al_sym("tup"), la);
    } else {
      return xa_air_l_cw_join(xa_air_l_cw_st_base(a), xa_air_l_cw_st_base(b));
    }
  }
}

/// True for the members of the AIR `vec` family a `vec` guard accepts (plain vectors, raw f64/i64 structs and the
/// struct kinds). A length-indexed typed vector (`(S tvec "f64-vec" N)`) is NOT one: `f64-vec` .. `u8-vec` carry
/// their own header subtags and fail a plain `vec` check.
[[nodiscard]] AlVal xa_air_l_cw_vec_k_p(auto k) {
  return al_or(
    al_equal(k, "vec"),
    [&]() -> AlVal {
      return al_or(
        al_equal(k, "raw-f64-struct"),
        [&]() -> AlVal {
          return al_or(
            al_equal(k, "raw-i64-struct"),
            [&]() -> AlVal {
              return al_and(
                xa_air_l_cw_st_p(k),
                [&]() -> AlVal {
                  return (!(al_eq(al_head(k), al_sym("s")) && al_eq(al_nth(int64_t{1}, k), al_sym("tvec"))));
                }
              );
            }
          );
        }
      );
    }
  );
}

/// True for a multiple-value kind `(mv k0 k1 ...)`.
[[nodiscard]] AlVal xa_air_l_cw_mv_p(auto k) {
  return (al_is_pair(k) && al_eq(al_head(k), al_sym("mv")));
}

/// Single-value view of a kind: slot 0 of a multiple-value kind (`nil` for zero values), else the kind itself.
[[nodiscard]] AlVal xa_air_l_cw_k1(auto k) {
  if (!al_truthy(xa_air_l_cw_mv_p(k))) {
    return k;
  } else if (al_is_pair(al_tail(k))) {
    return al_nth(int64_t{1}, k);
  } else {
    return "nil";
  }
}

/// Non-nil projection of a single-value kind (used for short-circuiting non-final `or` operands).
[[nodiscard]] AlVal xa_air_l_cw_nonnil(auto k) {
  const auto k1 = xa_air_l_cw_k1(k);
  if (al_equal(k1, "nil")) {
    return al_sym("bot");
  } else if (al_truthy(xa_air_l_cw_opt_p(k1))) {
    return al_tail(k1);
  } else if (al_equal(k1, "list")) {
    return "pair";
  } else if (al_equal(k1, "plist")) {
    return "ppair";
  } else {
    return k1;
  }
}

/// Slotwise join of two multiple-value slot lists; a slot only one side has becomes `'none` (it may be padded).
[[nodiscard]] AlVal xa_air_l_cw_join_slots(auto as, auto bs, auto acc) {
  if (al_is_null(as) && al_is_null(bs)) {
    return al_cons(al_sym("mv"), al_reverse(acc));
  } else if (al_is_null(as) || al_is_null(bs)) {
    return xa_air_l_cw_join_slots(
      al_if(al_is_pair(as), [&]() { return al_tail(as); }, [&]() { return nullptr; }),
      al_if(al_is_pair(bs), [&]() { return al_tail(bs); }, [&]() { return nullptr; }),
      al_cons(al_sym("none"), acc)
    );
  } else {
    return xa_air_l_cw_join_slots(
      al_tail(as),
      al_tail(bs),
      al_cons(xa_air_l_cw_join(al_head(as), al_head(bs)), acc)
    );
  }
}

/// Wrap a non-nil joined kind into `(O . j)` unless it is already unknown, multi-value, `nil`, or `list`.
[[nodiscard]] AlVal xa_air_l_cw_wrap_opt(auto j) {
  if (al_eq(j, al_sym("none")) || al_truthy(xa_air_l_cw_mv_p(j))) {
    return al_sym("none");
  } else if (al_eq(j, al_sym("bot"))) {
    return "nil";
  } else if (al_equal(j, "nil") ||
    al_equal(j, "list") ||
    al_equal(j, "plist") ||
    al_truthy(xa_air_l_cw_opt_p(j))) {
    return j;
  } else if (al_equal(j, "ppair")) {
    return "plist";
  } else if (al_equal(j, "pair")) {
    return "list";
  } else {
    return al_cons(al_sym("o"), j);
  }
}

/// Least upper bound of two non-optional, non-nil, single-value closed-world kinds.
[[nodiscard]] AlVal xa_air_l_cw_join_nonopt(auto a, auto b) {
  if (al_eq(a, al_sym("bot"))) {
    return b;
  } else if (al_eq(b, al_sym("bot"))) {
    return a;
  } else if (al_eq(a, al_sym("none")) || al_eq(b, al_sym("none"))) {
    return al_sym("none");
  } else if (al_equal(a, b)) {
    return a;
  } else if (al_truthy(xa_rec_cw_k_p(a)) || al_truthy(xa_rec_cw_k_p(b))) {
    return xa_rec_cw_join_any(a, b);
  } else if (al_truthy(xa_air_l_cw_st_p(a)) && al_truthy(xa_air_l_cw_st_p(b))) {
    return xa_air_l_cw_st_join(a, b);
  } else if (al_truthy(xa_air_l_cw_st_p(a))) {
    if (al_is_str(b)) {
      return xa_air_l_cw_join_nonopt(xa_air_l_cw_st_base(a), b);
    } else {
      return al_sym("none");
    }
  } else if (al_truthy(xa_air_l_cw_st_p(b))) {
    if (al_is_str(a)) {
      return xa_air_l_cw_join_nonopt(a, xa_air_l_cw_st_base(b));
    } else {
      return al_sym("none");
    }
  } else if ((!al_is_str(a)) || (!al_is_str(b))) {
    return al_sym("none");
  } else if (al_truthy(xa_air_l_cw_plist_k_p(a)) && al_truthy(xa_air_l_cw_plist_k_p(b))) {
    return "plist";
  } else if (al_truthy(xa_air_l_cw_list_k_p(a)) && al_truthy(xa_air_l_cw_list_k_p(b))) {
    return "list";
  } else if (al_truthy(xa_air_l_int_kind_p(a)) && al_truthy(xa_air_l_int_kind_p(b))) {
    return "int";
  } else if (al_truthy(xa_air_l_cw_num_k_p(a)) && al_truthy(xa_air_l_cw_num_k_p(b))) {
    return "number";
  } else if (al_truthy(xa_air_l_cw_vec_k_p(a)) && al_truthy(xa_air_l_cw_vec_k_p(b))) {
    return "vec";
  } else {
    return al_sym("none");
  }
}

/// Least upper bound of two closed-world kinds: `'bot` is the identity, `'none` absorbs, multiple-value kinds join
/// slotwise (a single value counting as one slot), `nil` joins with concrete kinds to `(O . k)` (or `list` for `pair`),
/// and mixed list, number or vec family kinds widen to their AIR union.
[[nodiscard]] AlVal xa_air_l_cw_join(auto a, auto b) {
  if (al_eq(a, al_sym("bot"))) {
    return b;
  } else if (al_eq(b, al_sym("bot"))) {
    return a;
  } else if (al_eq(a, al_sym("none")) || al_eq(b, al_sym("none"))) {
    return al_sym("none");
  } else if (al_truthy(xa_air_l_cw_mv_p(a)) || al_truthy(xa_air_l_cw_mv_p(b))) {
    return xa_air_l_cw_join_slots(
      al_if(al_truthy(xa_air_l_cw_mv_p(a)), [&]() { return al_tail(a); }, [&]() { return al_list(a); }),
      al_if(al_truthy(xa_air_l_cw_mv_p(b)), [&]() { return al_tail(b); }, [&]() { return al_list(b); }),
      nullptr
    );
  } else if (al_equal(a, b)) {
    return a;
  } else if (al_equal(a, "nil")) {
    return xa_air_l_cw_wrap_opt(b);
  } else if (al_equal(b, "nil")) {
    return xa_air_l_cw_wrap_opt(a);
  } else if (al_truthy(xa_air_l_cw_opt_p(a)) && al_truthy(xa_air_l_cw_opt_p(b))) {
    return xa_air_l_cw_wrap_opt(xa_air_l_cw_join_nonopt(al_tail(a), al_tail(b)));
  } else if (al_truthy(xa_air_l_cw_opt_p(a))) {
    return xa_air_l_cw_wrap_opt(xa_air_l_cw_join_nonopt(al_tail(a), b));
  } else if (al_truthy(xa_air_l_cw_opt_p(b))) {
    return xa_air_l_cw_wrap_opt(xa_air_l_cw_join_nonopt(a, al_tail(b)));
  } else {
    return xa_air_l_cw_join_nonopt(a, b);
  }
}

/// True when every value of kind `k` passes the runtime check of guard kind `g`: an `h.check` kind, a struct/tuple
/// guard kind, or an optional `(O . inner)` guard kind (`'bot` passes vacuously).
[[nodiscard]] AlVal xa_air_l_cw_sat_p(auto k, auto g) {
  if (al_eq(k, al_sym("bot"))) {
    return true;
  } else if (al_truthy(xa_air_l_cw_opt_p(g))) {
    if (al_equal(k, "nil")) {
      return true;
    } else if (al_truthy(xa_air_l_cw_opt_p(k))) {
      return xa_air_l_cw_sat_p(al_tail(k), al_tail(g));
    } else {
      return xa_air_l_cw_sat_p(k, al_tail(g));
    }
  } else if (al_truthy(xa_air_l_cw_opt_p(k))) {
    return al_and(
      al_equal(g, "list"),
      [&]() -> AlVal {
        return xa_air_l_cw_sat_p(al_tail(k), "list");
      }
    );
  } else if (al_truthy(xa_rec_cw_k_p(g))) {
    return xa_rec_cw_sat_p(k, g);
  } else if (al_truthy(xa_rec_cw_k_p(k))) {
    return xa_air_l_cw_sat_p("map", g);
  } else if (al_truthy(xa_air_l_cw_st_p(g))) {
    return xa_air_l_cw_st_sat_p(k, g);
  } else if (al_truthy(xa_air_l_cw_st_p(k)) && al_is_str(g)) {
    return xa_air_l_cw_sat_p(xa_air_l_cw_st_base(k), g);
  } else if ((!al_is_str(k)) || (!al_is_str(g))) {
    return nullptr;
  } else if (al_equal(k, g)) {
    return true;
  } else if (al_equal(g, "plist")) {
    return xa_air_l_cw_plist_k_p(k);
  } else if (al_equal(g, "pair")) {
    return (al_equal(k, "pair") || al_equal(k, "ppair"));
  } else if (al_equal(g, "list")) {
    return xa_air_l_cw_list_k_p(k);
  } else if (al_equal(g, "int")) {
    return xa_air_l_int_kind_p(k);
  } else if (al_equal(g, "number")) {
    return xa_air_l_cw_num_k_p(k);
  } else if (al_equal(g, "vec")) {
    return xa_air_l_cw_vec_k_p(k);
  } else {
    return nullptr;
  }
}

/// Runtime kind of a quoted or self-evaluating datum (quoted vectors are plain subtag-104 tuples of known length).
/// A quoted vector literal reaches the walk as the reader's `(__xa_vec_lit e ...)` marker list, never as a `vecp`,
/// so it must be classified as a tuple before the `pairp` arm (matching `xa-air-l-emit-quoted`); misreading it as
/// `"pair"` would elide a `pair` guard on a value that is really a boxed vector.
[[nodiscard]] AlVal xa_air_l_cw_datum_kind(auto d) {
  if (al_is_null(d)) {
    return "nil";
  } else if (al_is_f64(d)) {
    return "f64";
  } else if (al_is_int(d)) {
    if (al_truthy(xa_air_l_fixnum_fits(d))) {
      return "fix";
    } else {
      return "bigint";
    }
  } else if (al_is_str(d)) {
    return "string";
  } else if (al_is_sym(d)) {
    return "symbol";
  } else if (al_truthy(xa_air_l_vec_lit_head_p(d)) && al_truthy(xa_air_proper_list_p(d))) {
    return al_list(al_sym("s"), al_sym("tup"), xa_list_len(al_tail(d)));
  } else if (al_is_pair(d)) {
    return "pair";
  } else if (al_is_vec(d)) {
    return al_list(al_sym("s"), al_sym("tup"), al_len(d));
  } else {
    return al_sym("none");
  }
}

/// Kind proven by an AIR result fact (`fix`, `(kind K)` or `(tag 7)`), else `'none`.
[[nodiscard]] AlVal xa_air_l_cw_fact_kind(auto f) {
  if (al_equal(f, "fix")) {
    return "fix";
  } else if (al_is_pair(f) &&
    al_equal(al_head(f), "kind") &&
    al_is_pair(al_tail(f)) &&
    al_is_str(al_nth(int64_t{1}, f))) {
    return al_nth(int64_t{1}, f);
  } else if (al_is_pair(f) &&
    al_equal(al_head(f), "tag") &&
    al_is_pair(al_tail(f)) &&
    al_equal(al_nth(int64_t{1}, f), int64_t{7})) {
    return "nil";
  } else {
    return al_sym("none");
  }
}

/// Result kind of builtin `bn` applied to argument kinds `kinds` (`argc` of them): the AIR-H proven result fact of the
/// op or runtime routine `xa-air-l-plan-builtin-opts` lowers it to, refined for kind-preserving `put` and string `at`
/// (`'bot` for `error`, `'none` when unknown).
[[nodiscard]] AlVal xa_air_l_cw_bi_kind(auto bn, auto argc, auto kinds) {
  const auto hop = [&]() -> AlVal {
    if (!al_is_null(xa_air_l_unary_h_op(bn))) {
      return xa_air_l_unary_h_op(bn);
    } else if (!al_is_null(xa_air_l_binary_h_op(bn))) {
      return xa_air_l_binary_h_op(bn);
    } else if (!al_is_null(xa_air_l_ternary_h_op(bn))) {
      return xa_air_l_ternary_h_op(bn);
    } else {
      return nullptr;
    }
  }();
  if (al_equal(bn, "error") || al_equal(bn, "__xa_contract_fail")) {
    return al_sym("bot");
  } else if (al_equal(bn, "not") ||
    al_equal(bn, "null") ||
    (!al_is_null(xa_air_l_pred_kind(bn))) ||
    (!al_is_null(xa_air_l_cmp_op(bn)))) {
    return al_sym("none");
  } else if (al_equal(bn, "fx-")) {
    return "fix";
  } else if (al_equal(bn, "__xa_future")) {
    return "future";
  } else if (al_equal(bn, "vec-set")) {
    const auto k0 = al_if(al_is_pair(kinds), [&]() { return al_head(kinds); }, [&]() { return al_sym("none"); });
    const auto pl = xa_air_l_cw_st_plain_len(k0);
    if (al_eq(k0, al_sym("bot"))) {
      return al_sym("bot");
    } else if (al_is_int(pl)) {
      return al_list(al_sym("s"), al_sym("tup"), pl);
    } else {
      return "vec";
    }
  } else if (al_equal(bn, "cons")) {
    const auto k1 = al_if((al_is_pair(kinds) && al_is_pair(al_tail(kinds))), [&]() { return al_nth(int64_t{1}, kinds); }, [&]() { return al_sym("none"); });
    if (al_eq(k1, al_sym("bot"))) {
      return al_sym("bot");
    } else if (al_truthy(xa_air_l_cw_plist_k_p(k1))) {
      return "ppair";
    } else {
      return "pair";
    }
  } else if (al_equal(bn, "cdr")) {
    const auto k0 = al_if(al_is_pair(kinds), [&]() { return al_head(kinds); }, [&]() { return al_sym("none"); });
    if (al_eq(k0, al_sym("bot"))) {
      return al_sym("bot");
    } else if (al_truthy(xa_air_l_cw_plist_k_p(k0))) {
      return "plist";
    } else {
      return al_sym("none");
    }
  } else if (!al_is_null(hop)) {
    return xa_air_l_cw_fact_kind(xa_air_opt_h_def_proven_fact(hop, nullptr));
  } else if (al_equal(bn, "list")) {
    if (argc == int64_t{0}) {
      return "nil";
    } else {
      return "ppair";
    }
  } else if (al_equal(bn, "vec")) {
    return al_list(al_sym("s"), al_sym("tup"), argc);
  } else if (al_equal(bn, "cat") || al_equal(bn, "string-append")) {
    return "string";
  } else if (al_equal(bn, "map")) {
    return "map";
  } else if (al_equal(bn, "put")) {
    const auto k0 = al_if(al_is_pair(kinds), [&]() { return al_head(kinds); }, [&]() { return al_sym("none"); });
    if (al_eq(k0, al_sym("bot"))) {
      return al_sym("bot");
    } else if (al_truthy(xa_rec_cw_k_p(k0))) {
      return "map";
    } else if (al_is_int(xa_air_l_cw_st_plain_len(k0))) {
      return al_list(al_sym("s"), al_sym("tup"), xa_air_l_cw_st_plain_len(k0));
    } else if (al_truthy(xa_air_l_cw_st_p(k0)) &&
      al_eq(al_head(k0), al_sym("s")) &&
      al_eq(al_nth(int64_t{1}, k0), al_sym("tvec"))) {
      return k0;
    } else if (al_truthy(xa_air_l_cw_vec_k_p(k0))) {
      return "vec";
    } else if (al_equal(k0, "map") ||
      al_equal(k0, "i64-vec") ||
      al_equal(k0, "f64-vec") ||
      al_equal(k0, "f32-vec") ||
      al_equal(k0, "i32-vec") ||
      al_equal(k0, "u8-vec")) {
      return k0;
    } else {
      return al_sym("none");
    }
  } else if (al_equal(bn, "at")) {
    if (!al_is_pair(kinds)) {
      return al_sym("none");
    } else if (al_eq(al_head(kinds), al_sym("bot"))) {
      return al_sym("bot");
    } else if (al_equal(al_head(kinds), "string")) {
      return "fix";
    } else {
      return al_sym("none");
    }
  } else {
    const auto bi = xa_air_l_rt_builtin(bn);
    if (al_is_null(bi)) {
      return al_sym("none");
    } else {
      return xa_word_u64_cw_rt_kind(al_nth(int64_t{2}, bi));
    }
  }
}

/// Result kind of a direct call to `nm`: the kind of a single-value scalar return guard (which the callee checks on
/// every value it returns), else the kind inferred for an unguarded body (`ret-kinds`), else unknown.
[[nodiscard]] AlVal xa_air_l_cw_ret_kind(auto nm, auto ctx) {
  return xa_air_l_cw_ret_kind_rk(
    xa_sb_get_val(nm, al_at_c<1>(ctx)),
    xa_sb_get_val(nm, al_at_c<4>(ctx))
  );
}

/// Kind of a call's result when its callee checks return guard descriptor `d`: a singleton symbol guard, or a union
/// of them, proves `symbol`. `xa-air-l-cw-desc-kind` keeps both unknown, so no such guard is ever proven redundant
/// from a plain `symbol` body kind.
[[nodiscard]] AlVal xa_air_l_cw_ret_desc_kind(auto d) {
  if (al_truthy(xa_air_l_gk_symlit_p(d))) {
    return "symbol";
  } else if (al_truthy(xa_air_l_gk_or_p(d)) && al_truthy(xa_air_l_cw_all_symlit_p(al_tail(d)))) {
    return "symbol";
  } else {
    return xa_air_l_cw_desc_kind(d);
  }
}

/// True when every member of a non-empty union guard member list is a singleton symbol descriptor.
[[nodiscard]] AlVal xa_air_l_cw_all_symlit_p(auto ms) {
  if (!al_is_pair(ms)) {
    return nullptr;
  } else if (!al_truthy(xa_air_l_gk_symlit_p(al_head(ms)))) {
    return nullptr;
  } else if (al_is_null(al_tail(ms))) {
    return true;
  } else {
    return xa_air_l_cw_all_symlit_p(al_tail(ms));
  }
}

/// xa-air-l-cw-ret-kind for a callee whose signature `sig` and `ret-kinds` entry `rk` (nil when absent) the call site
/// already read. Signatures are lists and inferred kinds are never nil, so each read decides membership too.
[[nodiscard]] AlVal xa_air_l_cw_ret_kind_rk(auto sig, auto rk) {
  const auto rg = [&]() -> AlVal {
    if (al_is_pair(sig) &&
      al_is_pair(al_tail(sig)) &&
      al_is_pair(al_tail(al_tail(sig))) &&
      al_is_pair(al_tail(al_tail(al_tail(sig))))) {
      return al_head(al_tail(al_tail(al_tail(sig))));
    } else {
      return nullptr;
    }
  }();
  if (al_is_pair(rg)) {
    if (!(al_is_null(al_tail(rg)) && al_equal(al_nth(int64_t{1}, sig), int64_t{1}))) {
      return al_sym("none");
    } else if (al_is_str(al_head(rg))) {
      if (al_equal(al_head(rg), "list") &&
        (al_eq(rk, al_sym("bot")) || al_truthy(xa_air_l_cw_plist_k_p(rk)))) {
        return rk;
      } else {
        return al_head(rg);
      }
    } else {
      return xa_air_l_cw_ret_desc_kind(al_head(rg));
    }
  } else if (al_is_null(rk)) {
    return al_sym("none");
  } else {
    return rk;
  }
}

/// Replace slot `i` of the closed-world context `#(cands fn-sigs proofs escaped ret-kinds callers cur-fn log bi-kinds
/// rec-fields hyps hyp-track called)` (`rec-fields` memoizes `xa-rec-cw-fields` per canonical record text, `hyps` and
/// `hyp-track` are the parameter kind hypotheses of xa-cwh-solve, `called` holds the candidates with a recorded direct
/// call), where `log` is nil or, while a fixpoint walk records its escape and call events, `('log . events-newest-first)`,
/// and `bi-kinds` memoizes the builtin result kinds that depend on the builtin's name alone (xa-air-l-cw-bi-memo).
[[nodiscard]] AlVal xa_air_l_cw_ctx_set(auto ctx, auto i, auto v) {
  return std::vector<AlVal>{
    al_if((i == int64_t{0}), [&]() { return v; }, [&]() { return al_at_c<0>(ctx); }),
    al_if((i == int64_t{1}), [&]() { return v; }, [&]() { return al_at_c<1>(ctx); }),
    al_if((i == int64_t{2}), [&]() { return v; }, [&]() { return al_at_c<2>(ctx); }),
    al_if((i == int64_t{3}), [&]() { return v; }, [&]() { return al_at_c<3>(ctx); }),
    al_if((i == int64_t{4}), [&]() { return v; }, [&]() { return al_at_c<4>(ctx); }),
    al_if((i == int64_t{5}), [&]() { return v; }, [&]() { return al_at_c<5>(ctx); }),
    al_if((i == int64_t{6}), [&]() { return v; }, [&]() { return al_at_c<6>(ctx); }),
    al_if((i == int64_t{7}), [&]() { return v; }, [&]() { return al_at_c<7>(ctx); }),
    al_if((i == int64_t{8}), [&]() { return v; }, [&]() { return al_at_c<8>(ctx); }),
    al_if((i == int64_t{9}), [&]() { return v; }, [&]() { return al_at_c<9>(ctx); }),
    al_if((i == int64_t{10}), [&]() { return v; }, [&]() { return al_at_c<10>(ctx); }),
    al_if((i == int64_t{11}), [&]() { return v; }, [&]() { return al_at_c<11>(ctx); }),
    al_if((i == int64_t{12}), [&]() { return v; }, [&]() { return al_at_c<12>(ctx); }),
  };
}

/// Replace slot `i` (2 or 3) of the closed-world context with `v`, appending event `ev` to its event log when one is
/// being recorded.
[[nodiscard]] AlVal xa_air_l_cw_ctx_set_logged(auto ctx, auto i, auto v, auto ev) {
  const auto lg = al_at_c<7>(ctx);
  return std::vector<AlVal>{
    al_at_c<0>(ctx),
    al_at_c<1>(ctx),
    al_if((i == int64_t{2}), [&]() { return v; }, [&]() { return al_at_c<2>(ctx); }),
    al_if((i == int64_t{3}), [&]() { return v; }, [&]() { return al_at_c<3>(ctx); }),
    al_at_c<4>(ctx),
    al_at_c<5>(ctx),
    al_at_c<6>(ctx),
    al_if(al_is_null(lg), [&]() { return nullptr; }, [&]() { return al_cons(al_sym("log"), al_cons(ev, al_tail(lg))); }),
    al_at_c<8>(ctx),
    al_at_c<9>(ctx),
    al_at_c<10>(ctx),
    al_at_c<11>(ctx),
    al_at_c<12>(ctx),
  };
}

/// Mark candidate (or hypothesis-eligible helper) `nm` as escaped (used as a value, shadowed, or called with a
/// mismatched arity). While logging inside `xa-air-l-cw-fix`, only records the event since `ctx[3]` is discarded.
[[nodiscard]] AlVal xa_air_l_cw_escape(auto nm, auto ctx) {
  if (al_truthy(xa_sb_has_p(nm, al_at_c<0>(ctx))) || al_truthy(xa_cwh_elig_p(nm, ctx))) {
    const auto lg = al_at_c<7>(ctx);
    if (!al_is_null(lg)) {
      return xa_air_l_cw_ctx_set(
        ctx,
        int64_t{7},
        al_cons(al_sym("log"), al_cons(al_cons(al_sym("esc"), nm), al_tail(lg)))
      );
    } else if (al_truthy(xa_sb_has_p(nm, al_at_c<3>(ctx)))) {
      return ctx;
    } else {
      return xa_air_l_cw_ctx_set(ctx, int64_t{3}, xa_sb_put(nm, true, al_at_c<3>(ctx)));
    }
  } else {
    return ctx;
  }
}

/// While inferring return kinds (`cur-fn` set), remember that the current function calls `nm` so a change of `nm`'s
/// inferred kind re-queues it.
[[nodiscard]] AlVal xa_air_l_cw_note_call(auto nm, auto ctx) {
  return xa_air_l_cw_note_call_rk(nm, xa_sb_has_p(nm, al_at_c<4>(ctx)), ctx);
}

/// xa-air-l-cw-note-call given whether `nm` has an inferred kind (`in-rk`).
[[nodiscard]] AlVal xa_air_l_cw_note_call_rk(auto nm, auto in_rk, auto ctx) {
  const auto cur = al_at_c<6>(ctx);
  if ((!al_is_str(cur)) || (!al_truthy(in_rk))) {
    return ctx;
  } else {
    const auto cs = xa_sb_get_val(nm, al_at_c<5>(ctx));
    if ((!al_is_null(cs)) && al_truthy(xa_sb_has_p(cur, cs))) {
      return ctx;
    } else {
      return xa_air_l_cw_ctx_set(
        ctx,
        int64_t{5},
        xa_sb_put(
          nm,
          xa_sb_put(
            cur,
            true,
            al_if(al_is_null(cs), [&]() { return AlMap{}; }, [&]() { return cs; })
          ),
          al_at_c<5>(ctx)
        )
      );
    }
  }
}

/// Bind `nm` to kind `k` in a symbol-keyed closed-world scope `(vars . setq-set)` (unknown when the scope reassigns it);
/// binding a candidate's name shadows the function, so the candidate is conservatively escaped. Returns `(env . ctx)`.
[[nodiscard]] AlVal xa_air_l_cw_bind(auto nm, auto k, auto env, auto ctx) {
  const auto sq = al_tail(env);
  const auto vm = al_head(env);
  return al_cons(al_cons(al_if(al_truthy(xa_bi_alias_p(nm)), [&]() { return vm; }, [&]() { return al_put(vm, al_sym(nm), al_if(((!al_is_null(sq)) && al_truthy(xa_sb_has_p(nm, sq))), [&]() { return al_sym("none"); }, [&]() { return xa_air_l_cw_k1(k); })); }), sq), xa_air_l_cw_escape(nm, ctx));
}

/// Bind a name list to a kind list in order (parallel `let`), returning `(env . ctx)`.
[[nodiscard]] AlVal xa_air_l_cw_bind_all(auto names, auto kinds, auto env, auto ctx) {
  if (al_is_null(names)) {
    return al_cons(env, ctx);
  } else {
    const auto br = xa_air_l_cw_bind(
      al_head(names),
      al_if(al_is_pair(kinds), [&]() { return al_head(kinds); }, [&]() { return al_sym("none"); }),
      env,
      ctx
    );
    return xa_air_l_cw_bind_all(
      al_tail(names),
      al_if(al_is_pair(kinds), [&]() { return al_tail(kinds); }, [&]() { return nullptr; }),
      al_head(br),
      al_tail(br)
    );
  }
}

/// Bind `lambda` or `mv-let` names (bare symbols or typed `(x T)` forms) as unknown kinds, returning `(env . ctx)`.
[[nodiscard]] AlVal xa_air_l_cw_bind_unknown(auto ps, auto env, auto ctx) {
  if (!al_is_pair(ps)) {
    return al_cons(env, ctx);
  } else {
    const auto p = al_head(ps);
    const auto nm = [&]() -> AlVal {
      if (al_is_sym(p)) {
        return al_str(p);
      } else if (al_is_pair(p) && al_is_sym(al_head(p))) {
        return al_str(al_head(p));
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(nm)) {
      return xa_air_l_cw_bind_unknown(al_tail(ps), env, ctx);
    } else {
      const auto br = xa_air_l_cw_bind(nm, al_sym("none"), env, ctx);
      return xa_air_l_cw_bind_unknown(al_tail(ps), al_head(br), al_tail(br));
    }
  }
}

/// Bind `mv-let`/`bind` names to the slots of producer kind `p`: per-slot kinds of a multiple-value kind, a single
/// value's kind for the first name, `'bot` for all when `p` yields nothing, and unknown otherwise. Returns `(env . ctx)`.
[[nodiscard]] AlVal xa_air_l_cw_bind_mv(auto vars, auto p, auto env, auto ctx) {
  if (!al_is_pair(vars)) {
    return al_cons(env, ctx);
  } else {
    const auto v = al_head(vars);
    const auto nm = al_if(al_is_sym(v), [&]() { return al_str(v); }, [&]() { return nullptr; });
    const auto k = [&]() -> AlVal {
      if (al_eq(p, al_sym("bot"))) {
        return al_sym("bot");
      } else if (al_truthy(xa_air_l_cw_mv_p(p))) {
        if (al_is_pair(al_tail(p))) {
          return al_nth(int64_t{1}, p);
        } else {
          return al_sym("none");
        }
      } else {
        return p;
      }
    }();
    const auto np = [&]() -> AlVal {
      if (al_eq(p, al_sym("bot"))) {
        return al_sym("bot");
      } else if (al_truthy(xa_air_l_cw_mv_p(p))) {
        if (al_is_pair(al_tail(p))) {
          return al_cons(al_sym("mv"), al_tail(al_tail(p)));
        } else {
          return al_sym("none");
        }
      } else {
        return al_sym("none");
      }
    }();
    const auto br = al_if(al_is_null(nm), [&]() { return al_cons(env, ctx); }, [&]() { return xa_air_l_cw_bind(nm, k, env, ctx); });
    return xa_air_l_cw_bind_mv(al_tail(vars), np, al_head(br), al_tail(br));
  }
}

/// Make the bound names among `names` unknown (variables a `lambda` body reassigns; captures are by value, so every
/// other captured variable keeps its kind).
[[nodiscard]] AlVal xa_air_l_cw_forget(auto names, auto vm) {
  if (al_is_null(names)) {
    return vm;
  } else {
    const auto sy = al_sym(al_head(names));
    return xa_air_l_cw_forget(
      al_tail(names),
      al_if(al_has(vm, sy), [&]() { return al_put(vm, sy, al_sym("none")); }, [&]() { return vm; })
    );
  }
}

/// Kind of a symbol reference resolved like `xa-air-l-eval`; a candidate used as a value escapes. Returns `(k . ctx)`.
/// Scope kinds are never nil, so one lookup both finds a bound name and reads its kind.
[[nodiscard]] AlVal xa_air_l_cw_sym_kind(auto e, auto env, auto ctx) {
  const auto vk = al_get(al_head(env), e);
  if (!al_is_null(vk)) {
    return al_cons(vk, ctx);
  } else {
    const auto nm = al_str(e);
    const auto alias = xa_bi_alias_p(nm);
    if (al_truthy(alias)) {
      return al_cons("closure", ctx);
    } else if (al_eq(e, true)) {
      return al_cons("symbol", ctx);
    } else if (al_truthy(xa_sb_has_p(nm, al_at_c<0>(ctx))) || al_truthy(xa_cwh_elig_p(nm, ctx))) {
      return al_cons("closure", xa_air_l_cw_escape(nm, ctx));
    } else if (al_truthy(xa_sb_has_p(nm, al_at_c<1>(ctx)))) {
      return al_cons("closure", ctx);
    } else if (al_equal(nm, "nil")) {
      return al_cons("nil", ctx);
    } else if (al_equal(nm, "t")) {
      return al_cons("symbol", ctx);
    } else {
      return al_cons(al_sym("none"), ctx);
    }
  }
}

/// Prepend a lazy `(evs exprs . env)` frame evaluating `exprs` left to right (xa-air-l-cw-run evaluates the first and
/// re-queues the rest), leaving one kind per expression on the kind stack.
[[nodiscard]] AlVal xa_air_l_cw_push_args(auto exprs, auto env, auto ks) {
  if (al_is_pair(exprs)) {
    return al_cons(al_cons(al_sym("evs"), al_cons(exprs, env)), ks);
  } else {
    return ks;
  }
}

/// Prepend frames evaluating a body sequence (each non-final value popped) so only its last kind remains; an empty
/// body yields `nil`.
[[nodiscard]] AlVal xa_air_l_cw_push_seq(auto body, auto env, auto ks) {
  if (al_is_null(body)) {
    return al_cons(al_list(al_sym("push"), "nil"), ks);
  } else {
    return xa_air_l_cw_push_seq_rev(al_reverse(body), env, ks, true);
  }
}

/// Prepend the frames of a reversed body sequence; `last-p` marks the final expression, whose kind is kept.
[[nodiscard]] AlVal xa_air_l_cw_push_seq_rev(auto rbody, auto env, auto ks, auto last_p) {
  if (al_is_null(rbody)) {
    return ks;
  } else {
    return xa_air_l_cw_push_seq_rev(
      al_tail(rbody),
      env,
      al_if(al_truthy(last_p), [&]() { return al_cons(al_list(al_sym("ev"), al_head(rbody), env), ks); }, [&]() { return al_cons(al_list(al_sym("ev"), al_head(rbody), env), al_cons(al_list(al_sym("pop")), ks)); }),
      nullptr
    );
  }
}

/// Pop `n` kinds, returning `(kinds-in-push-order . rest)`.
[[nodiscard]] AlVal xa_air_l_cw_take(auto vs, auto n, auto acc) {
  if ((n <= int64_t{0}) || al_is_null(vs)) {
    return al_cons(acc, vs);
  } else {
    return xa_air_l_cw_take(al_tail(vs), al_fx_sub(n, int64_t{1}), al_cons(al_head(vs), acc));
  }
}

/// Drop `n` kinds from the kind stack.
[[nodiscard]] AlVal xa_air_l_cw_drop(auto vs, auto n) {
  if ((n <= int64_t{0}) || al_is_null(vs)) {
    return vs;
  } else {
    return xa_air_l_cw_drop(al_tail(vs), al_fx_sub(n, int64_t{1}));
  }
}

/// Pop `n` kinds and push their join.
[[nodiscard]] AlVal xa_air_l_cw_pop_join(auto vs, auto n, auto acc) {
  if ((n <= int64_t{0}) || al_is_null(vs)) {
    return al_cons(acc, vs);
  } else {
    return xa_air_l_cw_pop_join(
      al_tail(vs),
      al_fx_sub(n, int64_t{1}),
      xa_air_l_cw_join(acc, al_head(vs))
    );
  }
}

/// Builtin a call head resolves to (an `__xa_b_` alias, else a name no local or user function shadows), or nil.
[[nodiscard]] AlVal xa_air_l_cw_bi_head(auto hd, auto env, auto ctx) {
  if (al_is_null(hd) || (!al_is_sym(hd))) {
    return nullptr;
  } else if (al_has(al_head(env), hd)) {
    return nullptr;
  } else {
    const auto hn = al_str(hd);
    if (al_truthy(xa_bi_alias_p(hn))) {
      return xa_bi_name(hn);
    } else if (al_truthy(xa_sb_has_p(hn, al_at_c<1>(ctx)))) {
      return nullptr;
    } else {
      return hn;
    }
  }
}

/// Narrow variable `x` to kind `k` in a symbol-keyed branch scope, keeping an already more precise kind and leaving
/// reassigned (`__xa_setq`) or unbound names alone.
[[nodiscard]] AlVal xa_air_l_cw_narrow(auto x, auto k, auto env) {
  const auto vm = al_head(env);
  const auto cur = al_get(vm, x);
  const auto sq = al_tail(env);
  if (al_is_null(cur) ||
    ((!al_is_null(sq)) && al_truthy(xa_sb_has_p(al_str(x), sq))) ||
    al_truthy(xa_air_l_cw_sat_p(cur, k))) {
    return env;
  } else {
    return al_cons(al_put(vm, x, k), sq);
  }
}

/// Branch scopes `(then-env . else-env)` of an atomic test: a builtin type predicate applied to a variable, or a bare
/// `list`-kinded variable (non-nil means `pair`); any other test refines nothing.
[[nodiscard]] AlVal xa_air_l_cw_refine_atom(auto tst, auto env, auto ctx) {
  if (al_is_pair(tst) &&
    (al_eq(al_head(tst), al_sym("__xa_raw_f64_struct_p")) ||
      al_eq(al_head(tst), al_sym("__xa_raw_i64_struct_p"))) &&
    al_truthy(xa_air_proper_list_p(tst)) &&
    (xa_list_len(tst) == int64_t{4}) &&
    al_is_sym(al_nth(int64_t{1}, tst)) &&
    (!(al_is_null(al_nth(int64_t{1}, tst)))) &&
    (!(al_eq(al_nth(int64_t{1}, tst), true))) &&
    al_is_int(al_nth(int64_t{2}, tst)) &&
    (!(al_is_f64(al_nth(int64_t{2}, tst)))) &&
    al_truthy(xa_air_l_fixnum_fits(al_nth(int64_t{2}, tst))) &&
    (al_nth(int64_t{2}, tst) >= int64_t{1}) &&
    al_is_sym(xa_air_l_unwrap_tag_sym(al_nth(int64_t{3}, tst))) &&
    (!(al_is_null(xa_air_l_unwrap_tag_sym(al_nth(int64_t{3}, tst)))))) {
    return al_cons(xa_air_l_cw_narrow(
      al_nth(int64_t{1}, tst),
      al_list(
        al_sym("s"),
        (al_eq(al_head(tst), al_sym("__xa_raw_f64_struct_p")) ? al_sym("raw-f64-struct") : al_sym("raw-i64-struct")),
        al_nth(int64_t{2}, tst),
        al_str(xa_air_l_unwrap_tag_sym(al_nth(int64_t{3}, tst)))
      ),
      env
    ), env);
  } else if (al_is_pair(tst) &&
    al_eq(al_head(tst), al_sym("__xa_plain_vec_p")) &&
    al_truthy(xa_air_proper_list_p(tst)) &&
    (xa_list_len(tst) == int64_t{2}) &&
    al_is_sym(al_nth(int64_t{1}, tst)) &&
    (!(al_is_null(al_nth(int64_t{1}, tst)))) &&
    (!(al_eq(al_nth(int64_t{1}, tst), true)))) {
    return al_cons(xa_air_l_cw_narrow(al_nth(int64_t{1}, tst), "vec", env), env);
  } else if (al_is_sym(tst) && (!al_is_null(tst)) && (!(al_eq(tst, true)))) {
    const auto vk = al_get(al_head(env), tst);
    if (al_equal(vk, "plist")) {
      return al_cons(xa_air_l_cw_narrow(tst, "ppair", env), xa_air_l_cw_narrow(tst, "nil", env));
    } else if (al_equal(vk, "list")) {
      return al_cons(xa_air_l_cw_narrow(tst, "pair", env), xa_air_l_cw_narrow(tst, "nil", env));
    } else if (al_truthy(xa_air_l_cw_opt_p(vk))) {
      return al_cons(xa_air_l_cw_narrow(tst, al_tail(vk), env), xa_air_l_cw_narrow(tst, "nil", env));
    } else {
      return al_cons(env, env);
    }
  } else if (al_is_pair(tst) &&
    al_is_pair(al_tail(tst)) &&
    al_is_null(al_tail(al_tail(tst))) &&
    al_is_sym(al_nth(int64_t{1}, tst)) &&
    (!(al_is_null(al_nth(int64_t{1}, tst)))) &&
    (!(al_eq(al_nth(int64_t{1}, tst), true)))) {
    const auto bn = xa_air_l_cw_bi_head(al_head(tst), env, ctx);
    const auto k = al_if(al_is_null(bn), [&]() { return nullptr; }, [&]() { return xa_air_l_pred_kind(bn); });
    if (al_is_null(k)) {
      return al_cons(env, env);
    } else {
      return al_cons(xa_air_l_cw_narrow(al_nth(int64_t{1}, tst), k, env), env);
    }
  } else {
    return al_cons(env, env);
  }
}

/// Then-scope of an `and` of tests: each atomic conjunct narrows the scope seen by the rest.
[[nodiscard]] AlVal xa_air_l_cw_refine_and(auto conj, auto env, auto ctx) {
  if (!al_is_pair(conj)) {
    return env;
  } else {
    return xa_air_l_cw_refine_and(
      al_tail(conj),
      al_head(xa_air_l_cw_refine_atom(al_head(conj), env, ctx)),
      ctx
    );
  }
}

/// Branch scopes of a test: an atomic test, its builtin `null`/`not` negation (scopes swapped), or an `and` form.
[[nodiscard]] AlVal xa_air_l_cw_refine(auto tst, auto env, auto ctx) {
  const auto bn = al_if((al_is_pair(tst) && al_truthy(xa_air_proper_list_p(tst))), [&]() { return xa_air_l_cw_bi_head(al_head(tst), env, ctx); }, [&]() { return nullptr; });
  if ((al_equal(bn, "null") || al_equal(bn, "not")) &&
    al_is_pair(al_tail(tst)) &&
    al_is_null(al_tail(al_tail(tst)))) {
    const auto r = xa_air_l_cw_refine_atom(al_nth(int64_t{1}, tst), env, ctx);
    return al_cons(al_tail(r), al_head(r));
  } else if (al_equal(bn, "and")) {
    return al_cons(xa_air_l_cw_refine_and(al_tail(tst), env, ctx), env);
  } else {
    return xa_air_l_cw_refine_atom(tst, env, ctx);
  }
}

/// Pair each `and` operand with its scope (narrowed by the atomic tests before it), in reverse order.
[[nodiscard]] AlVal xa_air_l_cw_and_scopes(auto args, auto env, auto ctx, auto acc) {
  if (!al_is_pair(args)) {
    return acc;
  } else {
    return xa_air_l_cw_and_scopes(
      al_tail(args),
      al_head(xa_air_l_cw_refine_atom(al_head(args), env, ctx)),
      ctx,
      al_cons(al_cons(al_head(args), env), acc)
    );
  }
}

/// Prepend frames for reversed `(expr . scope)` pairs, popping every value but the last.
[[nodiscard]] AlVal xa_air_l_cw_push_scoped_rev(auto rpairs, auto ks, auto last_p) {
  if (al_is_null(rpairs)) {
    return ks;
  } else {
    return xa_air_l_cw_push_scoped_rev(
      al_tail(rpairs),
      al_if(al_truthy(last_p), [&]() { return al_cons(al_list(al_sym("ev"), al_head(al_head(rpairs)), al_tail(al_head(rpairs))), ks); }, [&]() { return al_cons(al_list(al_sym("ev"), al_head(al_head(rpairs)), al_tail(al_head(rpairs))), al_cons(al_list(al_sym("pop")), ks)); }),
      nullptr
    );
  }
}

/// Prepend frames for reversed `or` operands, projecting each non-final result to its non-nil slot-0 kind.
[[nodiscard]] AlVal xa_air_l_cw_push_or_rev(auto rargs, auto env, auto ks, auto last_p) {
  if (al_is_null(rargs)) {
    return ks;
  } else {
    return xa_air_l_cw_push_or_rev(
      al_tail(rargs),
      env,
      al_cons(al_list(al_sym("ev"), al_head(rargs), env), al_if(al_truthy(last_p), [&]() { return ks; }, [&]() { return al_cons(al_list(al_sym("one-nonnil")), ks); })),
      nullptr
    );
  }
}

/// True when some `cond` clause always matches (an unshadowed `t`/`else`/`otherwise` test, or a literal test with a body).
[[nodiscard]] AlVal xa_air_l_cw_cond_has_def(auto cls, auto env, auto fn_sigs) {
  if (al_is_null(cls)) {
    return nullptr;
  } else if (al_is_pair(al_head(cls)) &&
    al_truthy([&]() -> AlVal {
      const auto tst = al_head(al_head(cls));
      return al_or(
        xa_air_l_cw_cond_default_p(tst, al_head(env), fn_sigs),
        [&]() -> AlVal {
          return (al_is_pair(al_tail(al_head(cls))) && (al_is_int(tst) || al_is_str(tst)));
        }
      );
    }())) {
    return true;
  } else {
    return xa_air_l_cw_cond_has_def(al_tail(cls), env, fn_sigs);
  }
}

/// Prepend the frames of reversed `cond` clauses: a default yields its body (or `t`), a 1-element clause its test value,
/// any other clause its body (in the test's then-scope) after the popped test. Malformed clauses yield `'none`.
[[nodiscard]] AlVal xa_air_l_cw_push_cond_rev(auto rcls, auto env, auto ctx, auto ks) {
  if (al_is_null(rcls)) {
    return ks;
  } else {
    const auto cl = al_head(rcls);
    const auto fn_sigs = al_at_c<1>(ctx);
    return xa_air_l_cw_push_cond_rev(
      al_tail(rcls),
      env,
      ctx,
      [&]() -> AlVal {
        if (!(al_is_pair(cl) && al_truthy(xa_air_proper_list_p(cl)))) {
          return al_cons(al_list(al_sym("push"), al_sym("none")), ks);
        } else {
          const auto tst = al_head(cl);
          const auto body = al_tail(cl);
          const auto dflt = al_or(
            xa_air_l_cw_cond_default_p(tst, al_head(env), fn_sigs),
            [&]() -> AlVal {
              return ((!al_is_null(body)) && (al_is_int(tst) || al_is_str(tst)));
            }
          );
          if (al_truthy(dflt) && al_is_null(body)) {
            return al_cons(al_list(al_sym("push"), "symbol"), ks);
          } else if (al_truthy(dflt)) {
            return xa_air_l_cw_push_seq(body, env, ks);
          } else if (al_is_null(body)) {
            return al_cons(al_list(al_sym("ev"), tst, env), al_cons(al_list(al_sym("one")), ks));
          } else {
            return al_cons(al_list(al_sym("ev"), tst, env), al_cons(al_list(al_sym("pop")), xa_air_l_cw_push_seq(body, al_head(xa_air_l_cw_refine(tst, env, ctx)), ks)));
          }
        }
      }()
    );
  }
}

/// Prepend the frames of reversed `case` clauses (keys are literal data; empty bodies yield `nil`).
[[nodiscard]] AlVal xa_air_l_cw_push_case_rev(auto rcls, auto env, auto ks) {
  if (al_is_null(rcls)) {
    return ks;
  } else {
    const auto cl = al_head(rcls);
    return xa_air_l_cw_push_case_rev(
      al_tail(rcls),
      env,
      al_if((!(al_is_pair(cl) && al_truthy(xa_air_proper_list_p(cl)))), [&]() { return al_cons(al_list(al_sym("push"), al_sym("none")), ks); }, [&]() { return xa_air_l_cw_push_seq(al_tail(cl), env, ks); })
    );
  }
}

/// True when some `case` clause is a `t`/`else` default.
[[nodiscard]] AlVal xa_air_l_cw_case_has_def(auto cls) {
  if (al_is_null(cls)) {
    return nullptr;
  } else if (al_is_pair(al_head(cls)) && al_truthy(xa_air_l_is_case_default_p(al_head(al_head(cls))))) {
    return true;
  } else {
    return xa_air_l_cw_case_has_def(al_tail(cls));
  }
}

/// Collect `(name rhs)` pairs of a `let` binding list via `xa-air-l-let-bind-name`, or `'bad` for a malformed binding.
[[nodiscard]] AlVal xa_air_l_cw_let_pairs(auto bs, auto acc) {
  if (al_is_null(bs)) {
    return al_reverse(acc);
  } else if (!al_is_pair(bs)) {
    return al_sym("bad");
  } else {
    const auto b0 = xa_air_l_let_bind_name(al_head(bs));
    if (al_is_null(b0)) {
      return al_sym("bad");
    } else {
      return xa_air_l_cw_let_pairs(al_tail(bs), al_cons(b0, acc));
    }
  }
}

/// Project the names (`which` = 0) or right-hand sides (`which` = 1) of `(name rhs)` binding pairs.
[[nodiscard]] AlVal xa_air_l_cw_pair_col(auto ps, auto which, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    return xa_air_l_cw_pair_col(al_tail(ps), which, al_cons(al_nth(which, al_head(ps)), acc));
  }
}

/// Evaluate the next `let*` binding's right-hand side (bound by a `lets` frame), or queue the body once all are bound.
[[nodiscard]] AlVal xa_air_l_cw_lets_step(auto bs, auto body, auto env, auto ks, auto vs, auto ctx) {
  if (al_is_null(bs)) {
    return xa_air_l_cw_run(xa_air_l_cw_push_seq(body, env, ks), vs, ctx);
  } else {
    const auto b0 = al_if(al_is_pair(bs), [&]() { return xa_air_l_let_bind_name(al_head(bs)); }, [&]() { return nullptr; });
    if (al_is_null(b0)) {
      return xa_air_l_cw_run(ks, al_cons(al_sym("none"), vs), ctx);
    } else {
      return xa_air_l_cw_ev(
        al_nth(int64_t{1}, b0),
        env,
        al_cons(al_list(al_sym("lets"), al_head(b0), al_tail(bs), body, env), ks),
        vs,
        ctx
      );
    }
  }
}

/// Queue the next `->>` step as a call whose last argument is the threaded value already on the kind stack, resolving
/// the step head like `xa-air-l-eval-thread-step`.
[[nodiscard]] AlVal xa_air_l_cw_thread(auto steps, auto env, auto ks, auto vs, auto ctx) {
  if (al_is_null(steps)) {
    return xa_air_l_cw_run(ks, vs, ctx);
  } else {
    const auto step = al_head(steps);
    if (al_is_pair(step) && (!al_truthy(xa_air_proper_list_p(step)))) {
      return xa_air_l_cw_run(ks, al_cons(al_sym("none"), xa_air_l_cw_drop(vs, int64_t{1})), ctx);
    } else {
      const auto hd = al_if(al_is_pair(step), [&]() { return al_head(step); }, [&]() { return step; });
      const auto eargs = al_if(al_is_pair(step), [&]() { return al_tail(step); }, [&]() { return nullptr; });
      const auto argc = al_fx_add(xa_list_len(eargs), int64_t{1});
      const auto k1 = al_cons(al_list(al_sym("thread"), al_tail(steps), env), ks);
      if (al_is_null(hd) || (!al_is_sym(hd))) {
        return xa_air_l_cw_run(
          xa_air_l_cw_push_args(
            al_cons(hd, eargs),
            env,
            al_cons(al_list(al_sym("popn"), al_fx_add(argc, int64_t{1}), al_sym("none")), k1)
          ),
          vs,
          ctx
        );
      } else {
        const auto hn = al_str(hd);
        if (al_has(al_head(env), hd)) {
          return xa_air_l_cw_run(
            xa_air_l_cw_push_args(
              eargs,
              env,
              al_cons(al_list(al_sym("popn"), argc, al_sym("none")), k1)
            ),
            vs,
            ctx
          );
        } else if (al_truthy(xa_bi_alias_p(hn))) {
          return xa_air_l_cw_run(
            xa_air_l_cw_push_args(
              eargs,
              env,
              al_cons(al_list(al_sym("bit"), xa_bi_name(hn), argc), k1)
            ),
            vs,
            ctx
          );
        } else if (al_truthy(xa_sb_has_p(hn, al_at_c<1>(ctx)))) {
          if (argc == al_nth(int64_t{0}, xa_sb_get_val(hn, al_at_c<1>(ctx)))) {
            return xa_air_l_cw_run(
              xa_air_l_cw_push_args(eargs, env, al_cons(al_list(al_sym("callt"), hn, argc), k1)),
              vs,
              ctx
            );
          } else {
            return xa_air_l_cw_run(
              xa_air_l_cw_push_args(
                eargs,
                env,
                al_cons(al_list(al_sym("popn"), argc, al_sym("none")), k1)
              ),
              vs,
              xa_air_l_cw_escape(hn, ctx)
            );
          }
        } else {
          return xa_air_l_cw_run(
            xa_air_l_cw_push_args(eargs, env, al_cons(al_list(al_sym("bit"), hn, argc), k1)),
            vs,
            ctx
          );
        }
      }
    }
  }
}

/// Queue a call whose head symbol resolves like `xa-air-l-plan-call-opts`: `__xa_b_` alias, lexical closure, user
/// function (a direct call site, or an escape on an arity mismatch), then builtin.
[[nodiscard]] AlVal xa_air_l_cw_ev_call(auto hd, auto args, auto argc, auto env, auto ks, auto vs, auto ctx) {
  if (al_has(al_head(env), hd)) {
    return xa_air_l_cw_run(
      xa_air_l_cw_push_args(
        args,
        env,
        al_cons(al_list(al_sym("popn"), argc, al_sym("none")), ks)
      ),
      vs,
      ctx
    );
  } else {
    const auto hn = al_str(hd);
    const auto c0 = al_if((al_len(hn) > int64_t{0}), [&]() { return al_at_c<0>(hn); }, [&]() { return int64_t{0}; });
    const auto is_al = al_and((c0 == int64_t{95}), [&]() -> AlVal { return xa_bi_alias_p(hn); });
    if ((al_eq(hd, al_sym("vec")) || (al_truthy(is_al) && al_eq(hd, al_sym("__xa_b_vec")))) &&
      (al_truthy(is_al) || (!(al_truthy(xa_sb_has_p(hn, al_at_c<1>(ctx)))))) &&
      (!(al_is_null(xa_air_l_cw_vec_lit_kind(args, argc))))) {
      return xa_air_l_cw_run(
        xa_air_l_cw_push_args(
          args,
          env,
          al_cons(al_list(al_sym("popn"), argc, xa_air_l_cw_vec_lit_kind(args, argc)), ks)
        ),
        vs,
        ctx
      );
    } else if (al_truthy(is_al)) {
      return xa_air_l_cw_run(
        xa_air_l_cw_push_args(
          args,
          env,
          al_cons(xa_rec_cw_bi_frame(xa_bi_name(hn), args, argc), ks)
        ),
        vs,
        ctx
      );
    } else {
      const auto sig = xa_sb_get_val(hn, al_at_c<1>(ctx));
      if (al_is_null(sig)) {
        return xa_air_l_cw_run(
          xa_air_l_cw_push_args(args, env, al_cons(xa_rec_cw_bi_frame(hn, args, argc), ks)),
          vs,
          ctx
        );
      } else if (argc == al_nth(int64_t{0}, sig)) {
        return xa_air_l_cw_run(
          xa_air_l_cw_push_args(args, env, al_cons(al_list(al_sym("call"), hn, argc, sig), ks)),
          vs,
          ctx
        );
      } else {
        return xa_air_l_cw_run(
          xa_air_l_cw_push_args(
            args,
            env,
            al_cons(al_list(al_sym("popn"), argc, al_sym("none")), ks)
          ),
          vs,
          xa_air_l_cw_escape(hn, ctx)
        );
      }
    }
  }
}

/// True when leading byte `c0` can begin a special form dispatched by `xa-air-l-cw-ev-list`.
[[nodiscard]] AlVal xa_air_l_cw_special_c0_p(auto c0) {
  return ((c0 == int64_t{45}) ||
    ((c0 >= int64_t{95}) &&
      (c0 <= int64_t{119}) &&
      ((al_shr(int64_t{26174589}, al_fx_sub(c0, int64_t{95})) & int64_t{1}) == int64_t{1})));
}

/// Element count of a proper list, or -1 for an improper one (xa-air-proper-list-p and xa-list-len in one pass).
[[nodiscard]] int64_t xa_air_l_cw_plen(auto xs, int64_t n) {
  if (al_is_null(xs)) {
    return n;
  } else if (al_is_pair(xs)) {
    return xa_air_l_cw_plen(al_tail(xs), al_fx_add(n, int64_t{1}));
  } else {
    return int64_t{-1};
  }
}

/// Dispatch a list form, mirroring the special forms of `xa-air-l-eval-call` (anything malformed yields `'none`, since
/// lowering rejects it anyway). `e` is a pair, so it is a proper list exactly when its argument list is.
[[nodiscard]] AlVal xa_air_l_cw_ev_list(auto e, auto env, auto ks, auto vs, auto ctx) {
  return xa_air_l_cw_ev_form(e, xa_air_l_cw_plen(al_tail(e), int64_t{0}), env, ks, vs, ctx);
}

/// xa-air-l-cw-ev-list for a form with argument count `argc` (-1 for an improper list).
[[nodiscard]] AlVal xa_air_l_cw_ev_form(auto e, auto argc, auto env, auto ks, auto vs, auto ctx) {
  if (argc < int64_t{0}) {
    return xa_air_l_cw_run(ks, al_cons(al_sym("none"), vs), ctx);
  } else {
    const auto hd = al_head(e);
    const auto args = al_tail(e);
    if (!al_is_sym(hd)) {
      return xa_air_l_cw_run(
        xa_air_l_cw_push_args(
          e,
          env,
          al_cons(al_list(al_sym("popn"), al_fx_add(argc, int64_t{1}), al_sym("none")), ks)
        ),
        vs,
        ctx
      );
    } else if (al_eq(hd, al_sym("if"))) {
      if ((argc < int64_t{2}) || (argc > int64_t{3})) {
        return xa_air_l_cw_run(ks, al_cons(al_sym("none"), vs), ctx);
      } else {
        const auto rf = xa_air_l_cw_refine(al_nth(int64_t{0}, args), env, ctx);
        return xa_air_l_cw_ev(
          al_nth(int64_t{0}, args),
          env,
          al_cons(sexp(al_sym("pop")), al_cons(al_list(al_sym("ev"), al_nth(int64_t{1}, args), al_head(rf)), al_cons(al_if((argc == int64_t{3}), [&]() { return al_list(al_sym("ev"), al_nth(int64_t{2}, args), al_tail(rf)); }, [&]() { return sexp(al_sym("push"), "nil"); }), al_cons(sexp(al_sym("join"), int64_t{2}), ks)))),
          vs,
          ctx
        );
      }
    } else if (al_eq(hd, al_sym("let"))) {
      const auto sp = al_if(al_is_pair(args), [&]() { return xa_air_l_cw_let_split(al_head(args), nullptr, nullptr); }, [&]() { return al_sym("bad"); });
      if (al_eq(sp, al_sym("bad"))) {
        return xa_air_l_cw_run(ks, al_cons(al_sym("none"), vs), ctx);
      } else {
        return xa_air_l_cw_run(
          xa_air_l_cw_push_args(
            al_tail(sp),
            env,
            al_cons(al_list(al_sym("letb"), al_head(sp), al_tail(args), env), ks)
          ),
          vs,
          ctx
        );
      }
    } else if (al_eq(hd, al_sym("let*"))) {
      if (al_is_pair(args) && al_truthy(xa_air_proper_list_p(al_head(args)))) {
        return xa_air_l_cw_lets_step(al_head(args), al_tail(args), env, ks, vs, ctx);
      } else {
        return xa_air_l_cw_run(ks, al_cons(al_sym("none"), vs), ctx);
      }
    } else if (al_eq(hd, al_sym("cond"))) {
      const auto hasdef = xa_air_l_cw_cond_has_def(args, env, al_at_c<1>(ctx));
      const auto tail = al_if(al_truthy(hasdef), [&]() { return al_cons(al_list(al_sym("join"), argc), ks); }, [&]() { return al_cons(sexp(al_sym("push"), "nil"), al_cons(al_list(al_sym("join"), al_fx_add(argc, int64_t{1})), ks)); });
      return xa_air_l_cw_run(xa_air_l_cw_push_cond_rev(al_reverse(args), env, ctx, tail), vs, ctx);
    } else if (al_eq(hd, al_sym("quote"))) {
      return xa_air_l_cw_run(
        ks,
        al_cons(al_if((argc == int64_t{1}), [&]() { return xa_air_l_cw_datum_kind(al_head(args)); }, [&]() { return al_sym("none"); }), vs),
        ctx
      );
    } else if (al_eq(hd, al_sym("and"))) {
      if (al_is_null(args)) {
        return xa_air_l_cw_run(ks, al_cons("symbol", vs), ctx);
      } else if (al_is_null(al_tail(args))) {
        return xa_air_l_cw_ev(al_head(args), env, ks, vs, ctx);
      } else {
        return xa_air_l_cw_run(
          xa_air_l_cw_push_scoped_rev(
            xa_air_l_cw_and_scopes(args, env, ctx, nullptr),
            al_cons(sexp(al_sym("push"), "nil"), al_cons(sexp(al_sym("join"), int64_t{2}), ks)),
            true
          ),
          vs,
          ctx
        );
      }
    } else if (al_eq(hd, al_sym("or"))) {
      if (al_is_null(args)) {
        return xa_air_l_cw_run(ks, al_cons("nil", vs), ctx);
      } else {
        return xa_air_l_cw_run(
          xa_air_l_cw_push_or_rev(
            al_reverse(args),
            env,
            al_cons(al_list(al_sym("join"), argc), ks),
            true
          ),
          vs,
          ctx
        );
      }
    } else if (al_eq(hd, al_sym("progn")) || al_eq(hd, al_sym("with-arena"))) {
      return xa_air_l_cw_run(xa_air_l_cw_push_seq(args, env, ks), vs, ctx);
    } else if (al_eq(hd, al_sym("case"))) {
      if (argc < int64_t{1}) {
        return xa_air_l_cw_run(ks, al_cons(al_sym("none"), vs), ctx);
      } else {
        const auto cls = al_tail(args);
        const auto ncl = xa_list_len(cls);
        const auto tail = al_if(al_truthy(xa_air_l_cw_case_has_def(cls)), [&]() { return al_cons(al_list(al_sym("join"), ncl), ks); }, [&]() { return al_cons(sexp(al_sym("push"), "nil"), al_cons(al_list(al_sym("join"), al_fx_add(ncl, int64_t{1})), ks)); });
        return xa_air_l_cw_ev(
          al_head(args),
          env,
          al_cons(sexp(al_sym("pop")), xa_air_l_cw_push_case_rev(al_reverse(cls), env, tail)),
          vs,
          ctx
        );
      }
    } else if (al_eq(hd, al_sym("__xa_vec_lit"))) {
      const auto k = [&]() -> AlVal {
        if ((argc >= int64_t{1}) &&
          al_is_int(al_head(args)) &&
          (!al_is_f64(al_head(args))) &&
          al_truthy(xa_air_l_fixnum_fits(al_head(args)))) {
          return al_list(al_sym("r"), al_head(args), al_head(args), argc);
        } else {
          return al_list(al_sym("s"), al_sym("tup"), argc);
        }
      }();
      return xa_air_l_cw_run(ks, al_cons(k, vs), ctx);
    } else if (al_eq(hd, al_sym("__xa_uniq"))) {
      if (argc >= int64_t{2}) {
        return xa_air_l_cw_ev(al_nth(int64_t{1}, args), env, ks, vs, ctx);
      } else {
        return xa_air_l_cw_run(ks, al_cons(al_sym("none"), vs), ctx);
      }
    } else if (al_eq(hd, al_sym("lambda"))) {
      if ((argc < int64_t{2}) || (!al_truthy(xa_air_proper_list_p(al_head(args))))) {
        return xa_air_l_cw_run(ks, al_cons(al_sym("none"), vs), ctx);
      } else {
        const auto lsq = xa_air_l_scan_setq_names(al_tail(args));
        const auto lvm = al_if(al_is_null(lsq), [&]() { return al_head(env); }, [&]() { return xa_air_l_cw_forget(al_map_keys(lsq), al_head(env)); });
        const auto br = xa_air_l_cw_bind_unknown(al_head(args), al_cons(lvm, lsq), ctx);
        return xa_air_l_cw_run(
          xa_air_l_cw_push_seq(
            al_tail(args),
            al_head(br),
            al_cons(al_list(al_sym("popn"), int64_t{1}, "closure"), ks)
          ),
          vs,
          al_tail(br)
        );
      }
    } else if (al_eq(hd, al_sym("values"))) {
      return xa_air_l_cw_run(
        xa_air_l_cw_push_args(args, env, al_cons(al_list(al_sym("values"), argc), ks)),
        vs,
        ctx
      );
    } else if (al_eq(hd, al_sym("mv-let")) || al_eq(hd, al_sym("bind"))) {
      if ((argc < int64_t{2}) || (!al_truthy(xa_air_proper_list_p(al_head(args))))) {
        return xa_air_l_cw_run(ks, al_cons(al_sym("none"), vs), ctx);
      } else {
        return xa_air_l_cw_ev(
          al_nth(int64_t{1}, args),
          env,
          al_cons(al_list(al_sym("mvbind"), al_head(args), al_tail(al_tail(args)), env), ks),
          vs,
          ctx
        );
      }
    } else if (al_eq(hd, al_sym("->>"))) {
      if (argc < int64_t{1}) {
        return xa_air_l_cw_run(ks, al_cons(al_sym("none"), vs), ctx);
      } else {
        return xa_air_l_cw_ev(
          al_head(args),
          env,
          al_cons(al_list(al_sym("thread"), al_tail(args), env), ks),
          vs,
          ctx
        );
      }
    } else if (al_eq(hd, al_sym("__xa_setq"))) {
      if (argc == int64_t{2}) {
        return xa_air_l_cw_ev(
          al_nth(int64_t{1}, args),
          env,
          al_cons(al_list(al_sym("popn"), int64_t{1}, al_sym("none")), ks),
          vs,
          ctx
        );
      } else {
        return xa_air_l_cw_run(ks, al_cons(al_sym("none"), vs), ctx);
      }
    } else if (al_eq(hd, al_sym("__xa_raw_f64_struct")) || al_eq(hd, al_sym("__xa_raw_i64_struct"))) {
      if (argc < int64_t{1}) {
        return xa_air_l_cw_run(ks, al_cons(al_sym("none"), vs), ctx);
      } else {
        return xa_air_l_cw_run(
          xa_air_l_cw_push_args(
            al_tail(args),
            env,
            al_cons(al_list(
              al_sym("popn"),
              al_fx_sub(argc, int64_t{1}),
              xa_air_l_cw_raw_ctor_kind(al_eq(hd, al_sym("__xa_raw_f64_struct")), args, argc)
            ), ks)
          ),
          vs,
          ctx
        );
      }
    } else if (al_eq(hd, al_sym("__xa_raw_f64_ref"))) {
      if (argc == int64_t{2}) {
        return xa_air_l_cw_run(
          xa_air_l_cw_push_args(
            args,
            env,
            al_cons(al_list(al_sym("rawref"), al_nth(int64_t{1}, args)), ks)
          ),
          vs,
          ctx
        );
      } else {
        return xa_air_l_cw_run(ks, al_cons(al_sym("none"), vs), ctx);
      }
    } else if (al_eq(hd, al_sym("__xa_while")) ||
      al_eq(hd, al_sym("__xa_raw_i64_ref")) ||
      al_eq(hd, al_sym("__xa_plain_vec_p")) ||
      al_eq(hd, al_sym("__xa_raw_f64_struct_p")) ||
      al_eq(hd, al_sym("__xa_raw_i64_struct_p")) ||
      al_eq(hd, al_sym("__xa_lam_ret"))) {
      return xa_air_l_cw_run(
        xa_air_l_cw_push_args(
          args,
          env,
          al_cons(al_list(al_sym("popn"), argc, al_sym("none")), ks)
        ),
        vs,
        ctx
      );
    } else if (al_eq(hd, al_sym("catch-return"))) {
      return xa_air_l_cw_run(
        xa_air_l_cw_push_seq(
          args,
          env,
          al_cons(al_list(al_sym("popn"), int64_t{1}, al_sym("none")), ks)
        ),
        vs,
        ctx
      );
    } else if (al_eq(hd, al_sym("return-val"))) {
      return xa_air_l_cw_run(
        xa_air_l_cw_push_args(
          args,
          env,
          al_cons(al_list(al_sym("popn"), argc, al_sym("bot")), ks)
        ),
        vs,
        ctx
      );
    } else if (al_eq(hd, al_sym("def")) ||
      al_eq(hd, al_sym("def-")) ||
      al_eq(hd, al_sym("defun")) ||
      al_eq(hd, al_sym("defun-local")) ||
      al_eq(hd, al_sym("export"))) {
      return xa_air_l_cw_run(ks, al_cons(al_sym("none"), vs), ctx);
    } else {
      return xa_air_l_cw_ev_call(hd, args, argc, env, ks, vs, ctx);
    }
  }
}

/// Evaluate one AST expression of the closed-world walk: push its kind, or the frames computing it, and resume.
[[nodiscard]] AlVal xa_air_l_cw_ev(auto e, auto env, auto ks, auto vs, auto ctx) {
  if (al_is_null(e)) {
    return xa_air_l_cw_run(ks, al_cons("nil", vs), ctx);
  } else if (al_is_sym(e)) {
    const auto vk = al_get(al_head(env), e);
    if (!al_is_null(vk)) {
      return xa_air_l_cw_run(ks, al_cons(vk, vs), ctx);
    } else {
      const auto r = xa_air_l_cw_sym_kind(e, env, ctx);
      return xa_air_l_cw_run(ks, al_cons(al_head(r), vs), al_tail(r));
    }
  } else if (al_is_pair(e)) {
    return xa_air_l_cw_ev_list(e, env, ks, vs, ctx);
  } else {
    return xa_air_l_cw_run(ks, al_cons(xa_air_l_cw_datum_kind(e), vs), ctx);
  }
}

/// Elementwise AND of a candidate's guard proofs with whether each argument kind satisfies its parameter's guard.
[[nodiscard]] AlVal xa_air_l_cw_and_proofs(auto pg, auto kinds, auto old, auto acc) {
  if (al_is_null(pg)) {
    return al_reverse(acc);
  } else {
    const auto ok = al_and(
      al_is_pair(old),
      [&]() -> AlVal {
        return al_and(
          al_head(old),
          [&]() -> AlVal {
            return al_or(
              al_is_null(al_head(pg)),
              [&]() -> AlVal {
                return xa_air_l_cw_sat_p(
                  al_if(al_is_pair(kinds), [&]() { return xa_air_l_cw_k1(al_head(kinds)); }, [&]() { return al_sym("none"); }),
                  al_head(pg)
                );
              }
            );
          }
        );
      }
    );
    return xa_air_l_cw_and_proofs(
      al_tail(pg),
      al_if(al_is_pair(kinds), [&]() { return al_tail(kinds); }, [&]() { return nullptr; }),
      al_if(al_is_pair(old), [&]() { return al_tail(old); }, [&]() { return nullptr; }),
      al_cons(al_if(al_truthy(ok), [&]() { return true; }, [&]() { return nullptr; }), acc)
    );
  }
}

/// Record one direct call of `nm` (argument kinds `kinds`, in order) against its hypotheses and, escaped or not, its
/// guard proofs, marking a candidate called (slot 12). While logging in `xa-air-l-cw-fix`, only appends the log event.
[[nodiscard]] AlVal xa_air_l_cw_record(auto nm, auto kinds, auto ctx0) {
  const auto lg = al_at_c<7>(ctx0);
  if (!al_is_null(lg)) {
    if (al_truthy(xa_sb_has_p(nm, al_at_c<0>(ctx0))) || al_truthy(xa_cwh_elig_p(nm, ctx0))) {
      return xa_air_l_cw_ctx_set(
        ctx0,
        int64_t{7},
        al_cons(al_sym("log"), al_cons(al_cons(al_sym("rec"), al_cons(nm, kinds)), al_tail(lg)))
      );
    } else {
      return ctx0;
    }
  } else {
    const auto ctx1 = xa_cwh_note(nm, kinds, ctx0);
    const auto cs = al_at_c<12>(ctx1);
    const auto cand_p = xa_sb_has_p(nm, al_at_c<0>(ctx1));
    const auto ctx = al_if(((!al_truthy(cand_p)) || al_truthy(xa_sb_has_p(nm, cs))), [&]() { return ctx1; }, [&]() { return xa_air_l_cw_ctx_set(ctx1, int64_t{12}, xa_sb_put(nm, true, cs)); });
    const auto pg = xa_sb_get_val(nm, al_at_c<0>(ctx));
    if (!al_is_null(pg)) {
      const auto old = xa_sb_get_val(nm, al_at_c<2>(ctx));
      const auto np = xa_air_l_cw_and_proofs(pg, kinds, old, nullptr);
      if (al_equal(np, old)) {
        return ctx;
      } else {
        return xa_air_l_cw_ctx_set(ctx, int64_t{2}, xa_sb_put(nm, np, al_at_c<2>(ctx)));
      }
    } else {
      return ctx;
    }
  }
}

/// Single-value views of a kind list (builtin arguments).
[[nodiscard]] AlVal xa_air_l_cw_k1_all(auto ks, auto acc) {
  if (al_is_null(ks)) {
    return al_reverse(acc);
  } else {
    return xa_air_l_cw_k1_all(al_tail(ks), al_cons(xa_air_l_cw_k1(al_head(ks)), acc));
  }
}

/// True for the builtins whose xa-air-l-cw-bi-kind result reads their argument kinds (`vec-set`, `put`, `at`) or count
/// (`list`, `vec`); every other builtin's result kind depends on its name alone.
[[nodiscard]] AlVal xa_air_l_cw_bi_dep_p(auto bn) {
  return (al_equal(bn, "put") ||
    al_equal(bn, "at") ||
    al_equal(bn, "list") ||
    al_equal(bn, "vec") ||
    al_equal(bn, "vec-set") ||
    al_equal(bn, "cons") ||
    al_equal(bn, "cdr"));
}

/// Result kind of a builtin outside xa-air-l-cw-bi-dep-p through the context's per-module memo (result kinds are never
/// nil, so a nil read is a miss). Returns `(kind . ctx)`.
[[nodiscard]] AlVal xa_air_l_cw_bi_memo(auto bn, auto ctx) {
  const auto hit = xa_sb_get_val(bn, al_at_c<8>(ctx));
  if (!al_is_null(hit)) {
    return al_cons(hit, ctx);
  } else {
    const auto k = xa_air_l_cw_bi_kind(bn, int64_t{0}, nullptr);
    return al_cons(k, xa_air_l_cw_ctx_set(ctx, int64_t{8}, xa_sb_put(bn, k, al_at_c<8>(ctx))));
  }
}

/// Frame interpreter of the closed-world walk over the continuation stack `ks` and kind stack `vs`, returning the final
/// `(vs . ctx)`; `ctx` is the closed-world context of xa-air-l-cw-ctx-set.
[[nodiscard]] AlVal xa_air_l_cw_run(auto ks, auto vs, auto ctx) {
  if (al_is_null(ks)) {
    return al_cons(vs, ctx);
  } else {
    const auto fr = al_head(ks);
    const auto rem = al_tail(ks);
    const auto tag = al_head(fr);
    if (al_eq(tag, al_sym("ev"))) {
      const auto d = al_tail(fr);
      return xa_air_l_cw_ev(al_head(d), al_head(al_tail(d)), rem, vs, ctx);
    } else if (al_eq(tag, al_sym("evs"))) {
      const auto d = al_tail(fr);
      const auto xs = al_head(d);
      const auto env = al_tail(d);
      return xa_air_l_cw_ev(
        al_head(xs),
        env,
        al_if(al_is_pair(al_tail(xs)), [&]() { return al_cons(al_cons(al_sym("evs"), al_cons(al_tail(xs), env)), rem); }, [&]() { return rem; }),
        vs,
        ctx
      );
    } else if (al_eq(tag, al_sym("pop"))) {
      return xa_air_l_cw_run(rem, al_tail(vs), ctx);
    } else if (al_eq(tag, al_sym("push"))) {
      return xa_air_l_cw_run(rem, al_cons(al_head(al_tail(fr)), vs), ctx);
    } else if (al_eq(tag, al_sym("one"))) {
      return xa_air_l_cw_run(rem, al_cons(xa_air_l_cw_k1(al_head(vs)), al_tail(vs)), ctx);
    } else if (al_eq(tag, al_sym("one-nonnil"))) {
      return xa_air_l_cw_run(rem, al_cons(xa_air_l_cw_nonnil(al_head(vs)), al_tail(vs)), ctx);
    } else if (al_eq(tag, al_sym("popn"))) {
      const auto d = al_tail(fr);
      return xa_air_l_cw_run(
        rem,
        al_cons(al_head(al_tail(d)), xa_air_l_cw_drop(vs, al_head(d))),
        ctx
      );
    } else if (al_eq(tag, al_sym("join"))) {
      const auto pr = xa_air_l_cw_pop_join(vs, al_head(al_tail(fr)), al_sym("bot"));
      return xa_air_l_cw_run(rem, al_cons(al_head(pr), al_tail(pr)), ctx);
    } else if (al_eq(tag, al_sym("bi"))) {
      const auto d = al_tail(fr);
      const auto bn = al_head(d);
      const auto n = al_head(al_tail(d));
      if (al_truthy(xa_air_l_cw_bi_dep_p(bn))) {
        const auto pr = xa_air_l_cw_take(vs, n, nullptr);
        return xa_air_l_cw_run(
          rem,
          al_cons(xa_air_l_cw_bi_kind(bn, n, xa_air_l_cw_k1_all(al_head(pr), nullptr)), al_tail(pr)),
          ctx
        );
      } else {
        const auto mk = xa_air_l_cw_bi_memo(bn, ctx);
        return xa_air_l_cw_run(rem, al_cons(al_head(mk), xa_air_l_cw_drop(vs, n)), al_tail(mk));
      }
    } else if (al_eq(tag, al_sym("bit"))) {
      if (al_truthy(xa_air_l_cw_bi_dep_p(al_nth(int64_t{1}, fr)))) {
        const auto pr = xa_air_l_cw_take(vs, al_fx_sub(al_nth(int64_t{2}, fr), int64_t{1}), nullptr);
        const auto prev = al_if(al_is_pair(al_tail(pr)), [&]() { return al_head(al_tail(pr)); }, [&]() { return al_sym("none"); });
        return xa_air_l_cw_run(
          rem,
          al_cons(xa_air_l_cw_bi_kind(
            al_nth(int64_t{1}, fr),
            al_nth(int64_t{2}, fr),
            xa_air_l_cw_k1_all(xa_append_fast(al_head(pr), al_list(prev)), nullptr)
          ), xa_air_l_cw_drop(al_tail(pr), int64_t{1})),
          ctx
        );
      } else {
        const auto mk = xa_air_l_cw_bi_memo(al_nth(int64_t{1}, fr), ctx);
        return xa_air_l_cw_run(
          rem,
          al_cons(al_head(mk), xa_air_l_cw_drop(vs, al_nth(int64_t{2}, fr))),
          al_tail(mk)
        );
      }
    } else if (al_eq(tag, al_sym("call"))) {
      const auto d = al_tail(fr);
      const auto nm = al_head(d);
      const auto pr = xa_air_l_cw_take(vs, al_head(al_tail(d)), nullptr);
      const auto rk = xa_sb_get_val(nm, al_at_c<4>(ctx));
      return xa_air_l_cw_run(
        rem,
        al_cons(xa_air_l_cw_ret_kind_rk(al_head(al_tail(al_tail(d))), rk), al_tail(pr)),
        xa_air_l_cw_note_call_rk(
          nm,
          (!al_is_null(rk)),
          xa_air_l_cw_record(nm, al_head(pr), ctx)
        )
      );
    } else if (al_eq(tag, al_sym("callt"))) {
      const auto pr = xa_air_l_cw_take(vs, al_fx_sub(al_nth(int64_t{2}, fr), int64_t{1}), nullptr);
      const auto prev = al_if(al_is_pair(al_tail(pr)), [&]() { return al_head(al_tail(pr)); }, [&]() { return al_sym("none"); });
      return xa_air_l_cw_run(
        rem,
        al_cons(xa_air_l_cw_ret_kind(al_nth(int64_t{1}, fr), ctx), xa_air_l_cw_drop(al_tail(pr), int64_t{1})),
        xa_air_l_cw_note_call(
          al_nth(int64_t{1}, fr),
          xa_air_l_cw_record(
            al_nth(int64_t{1}, fr),
            xa_append_fast(al_head(pr), al_list(prev)),
            ctx
          )
        )
      );
    } else if (al_eq(tag, al_sym("values"))) {
      const auto pr = xa_air_l_cw_take(vs, al_nth(int64_t{1}, fr), nullptr);
      return xa_air_l_cw_run(
        rem,
        al_cons(al_cons(al_sym("mv"), xa_air_l_cw_k1_all(al_head(pr), nullptr)), al_tail(pr)),
        ctx
      );
    } else if (al_eq(tag, al_sym("rawref"))) {
      const auto obj = xa_air_l_cw_k1(al_nth(int64_t{1}, vs));
      const auto idx = al_nth(int64_t{1}, fr);
      return xa_air_l_cw_run(
        rem,
        al_cons([&]() -> AlVal {
          if (al_eq(obj, al_sym("bot"))) {
            return al_sym("bot");
          } else if (!(al_is_int(idx) &&
            (!al_is_f64(idx)) &&
            al_truthy(xa_air_l_fixnum_fits(idx)) &&
            (idx >= int64_t{1}))) {
            return al_sym("none");
          } else if (al_equal(obj, "raw-f64-struct") ||
            (al_truthy(xa_air_l_cw_st_p(obj)) && al_equal(xa_air_l_cw_st_base(obj), "raw-f64-struct"))) {
            return "f64";
          } else {
            return al_sym("none");
          }
        }(), xa_air_l_cw_drop(vs, int64_t{2})),
        ctx
      );
    } else if (al_eq(tag, al_sym("letb"))) {
      const auto names = al_nth(int64_t{1}, fr);
      const auto pr = xa_air_l_cw_take(vs, xa_list_len(names), nullptr);
      const auto br = xa_air_l_cw_bind_all(names, al_head(pr), al_nth(int64_t{3}, fr), ctx);
      return xa_air_l_cw_run(
        xa_air_l_cw_push_seq(al_nth(int64_t{2}, fr), al_head(br), rem),
        al_tail(pr),
        al_tail(br)
      );
    } else if (al_eq(tag, al_sym("lets"))) {
      const auto br = xa_air_l_cw_bind(al_nth(int64_t{1}, fr), al_head(vs), al_nth(int64_t{4}, fr), ctx);
      return xa_air_l_cw_lets_step(
        al_nth(int64_t{2}, fr),
        al_nth(int64_t{3}, fr),
        al_head(br),
        rem,
        al_tail(vs),
        al_tail(br)
      );
    } else if (al_eq(tag, al_sym("mvbind"))) {
      const auto br = xa_air_l_cw_bind_mv(al_nth(int64_t{1}, fr), al_head(vs), al_nth(int64_t{3}, fr), ctx);
      return xa_air_l_cw_run(
        xa_air_l_cw_push_seq(al_nth(int64_t{2}, fr), al_head(br), rem),
        al_tail(vs),
        al_tail(br)
      );
    } else if (al_eq(tag, al_sym("thread"))) {
      return xa_air_l_cw_thread(al_nth(int64_t{1}, fr), al_nth(int64_t{2}, fr), rem, vs, ctx);
    } else if (al_eq(tag, al_sym("rput")) ||
      al_eq(tag, al_sym("rget")) ||
      al_eq(tag, al_sym("rlit")) ||
      al_eq(tag, al_sym("vop"))) {
      const auto r = xa_rec_cw_step(fr, vs, ctx);
      return xa_air_l_cw_run(rem, al_head(r), al_tail(r));
    } else {
      return xa_air_l_cw_run(rem, vs, ctx);
    }
  }
}

/// Map each parameter's interned symbol to its runtime guard kind (unknown when unguarded or reassigned by `__xa_setq`).
// !unique: vm: !map, -> !map
[[nodiscard]] AlMap xa_air_l_cw_param_env(auto rnames, auto pguards, auto sq, AlMap vm) {
  if (!al_is_pair(rnames)) {
    return vm;
  } else {
    const auto nm = al_head(rnames);
    const auto g = al_if(al_is_pair(pguards), [&]() { return al_head(pguards); }, [&]() { return nullptr; });
    const auto k = al_if((al_is_null(g) || ((!al_is_null(sq)) && al_truthy(xa_sb_has_p(nm, sq)))), [&]() { return al_sym("none"); }, [&]() { return g; });
    return xa_air_l_cw_param_env(
      al_tail(rnames),
      al_if(al_is_pair(pguards), [&]() { return al_tail(pguards); }, [&]() { return nullptr; }),
      sq,
      al_if(al_truthy(xa_bi_alias_p(nm)), [&]() { return vm; }, [&]() { return al_put(vm, al_sym(nm), k); })
    );
  }
}

/// Mark candidates shadowed by a definition's parameter names as escaped.
[[nodiscard]] AlVal xa_air_l_cw_mark_names(auto rnames, auto ctx) {
  if (!al_is_pair(rnames)) {
    return ctx;
  } else {
    return xa_air_l_cw_mark_names(
      al_tail(rnames),
      al_if(al_is_str(al_head(rnames)), [&]() { return xa_air_l_cw_escape(al_head(rnames), ctx); }, [&]() { return ctx; })
    );
  }
}

/// Walk one definition body with its parameters' guard kinds in scope, returning `(body-kind . ctx)`. `sq` is the
/// body's `__xa_setq` name set (xa-air-l-scan-setq-names), computed once so repeated fixpoint walks reuse it.
[[nodiscard]] AlVal xa_air_l_cw_walk_def_sq(auto d, auto sq, auto ctx) {
  const auto body = al_nth(int64_t{4}, d);
  const auto rnames = al_nth(int64_t{9}, d);
  const auto env = al_cons(xa_air_l_cw_param_env(
    rnames,
    xa_cwh_guards(al_nth(int64_t{0}, d), xa_air_l_cw_guards(d), ctx),
    sq,
    {}
  ), sq);
  const auto r = xa_air_l_cw_run(
    xa_air_l_cw_push_seq(body, env, nullptr),
    nullptr,
    xa_air_l_cw_mark_names(rnames, ctx)
  );
  return al_cons(al_if(al_is_pair(al_head(r)), [&]() { return al_head(al_head(r)); }, [&]() { return al_sym("none"); }), al_tail(r));
}

/// Record every definition's direct calls and escapes (the final pass, with converged return kinds); returns
/// `(ctx . body-kinds)` (a name defined twice gets the unknown kind). `sqs` lists each definition's setq name set.
[[nodiscard]] AlVal xa_air_l_cw_scan_defs(auto defs, auto sqs, auto ctx, auto bks) {
  if (al_is_null(defs)) {
    return al_cons(ctx, bks);
  } else {
    const auto r = xa_air_l_cw_walk_def_sq(al_head(defs), al_head(sqs), ctx);
    const auto nm = al_nth(int64_t{0}, al_head(defs));
    return xa_air_l_cw_scan_defs(
      al_tail(defs),
      al_tail(sqs),
      al_tail(r),
      [&]() -> AlVal {
        if (!al_is_str(nm)) {
          return bks;
        } else if (al_truthy(xa_sb_has_p(nm, bks))) {
          return xa_sb_put(nm, al_sym("none"), bks);
        } else {
          return xa_sb_put(nm, al_head(r), bks);
        }
      }()
    );
  }
}

/// The setq name set (xa-air-l-scan-setq-names) of every definition body, in definition order.
[[nodiscard]] AlVal xa_air_l_cw_setq_sets(auto defs, auto acc) {
  if (al_is_null(defs)) {
    return al_reverse(acc);
  } else {
    return xa_air_l_cw_setq_sets(
      al_tail(defs),
      al_cons(xa_air_l_scan_setq_names(al_nth(int64_t{4}, al_head(defs))), acc)
    );
  }
}

/// Def records with optional field 12 (struct guard info, used only by this analysis) dropped.
[[nodiscard]] AlVal xa_air_l_cw_strip_defs(auto defs, auto acc) {
  if (al_is_null(defs)) {
    return al_reverse(acc);
  } else {
    return xa_air_l_cw_strip_defs(
      al_tail(defs),
      al_cons(xa_dws_def_keep(al_head(defs), xa_air_l_cw_first_n(al_head(defs), int64_t{12}, nullptr)), acc)
    );
  }
}

/// Definitions whose call results are inferred from their bodies: neither the entry function nor return-guarded.
/// Maps each such name to `(def . setq-set)` (`sqs` lists the setq sets of `defs`).
/// Inferred definitions: every unguarded single-value def (plus `"list"`-guarded defs for proper-list refinement).
[[nodiscard]] AlVal xa_air_l_cw_infer_defs(auto defs, auto sqs, auto dm, auto acc) {
  if (al_is_null(defs)) {
    return al_cons(dm, al_reverse(acc));
  } else {
    const auto d = al_head(defs);
    const auto rg = al_nth(int64_t{7}, d);
    const auto list_rg = (al_is_pair(rg) && al_is_null(al_tail(rg)) && al_equal(al_head(rg), "list"));
    if ((!(al_is_null(al_nth(int64_t{5}, d)))) ||
      (al_is_pair(rg) && (!al_truthy(list_rg))) ||
      (!(al_is_str(al_nth(int64_t{0}, d)))) ||
      al_truthy(xa_sb_has_p(al_nth(int64_t{0}, d), dm))) {
      return xa_air_l_cw_infer_defs(al_tail(defs), al_tail(sqs), dm, acc);
    } else {
      return xa_air_l_cw_infer_defs(
        al_tail(defs),
        al_tail(sqs),
        xa_sb_put(al_nth(int64_t{0}, d), al_cons(d, al_head(sqs)), dm),
        al_cons(al_nth(int64_t{0}, d), acc)
      );
    }
  }
}

/// Seed every inferred definition's return kind to `'bot` (least fixpoint start).
[[nodiscard]] AlVal xa_air_l_cw_bot_kinds(auto names, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    return xa_air_l_cw_bot_kinds(al_tail(names), xa_sb_put(al_head(names), al_sym("bot"), acc));
  }
}

/// Push the forms of a body sequence onto the tail-self worklist as `(form . tail-p)` items: the last proper element
/// with flag `tl`, every other element (an improper tail atom included) non-tail.
[[nodiscard]] AlVal xa_air_l_cw_tself_seq(auto forms, auto tl, auto stk) {
  if (al_is_null(forms)) {
    return stk;
  } else if (!al_is_pair(forms)) {
    return al_cons(al_cons(forms, nullptr), stk);
  } else if (al_is_null(al_tail(forms))) {
    return al_cons(al_cons(al_head(forms), tl), stk);
  } else {
    return xa_air_l_cw_tself_seq(
      al_tail(forms),
      tl,
      al_cons(al_cons(al_head(forms), nullptr), stk)
    );
  }
}

/// Push every element of a (possibly improper) list onto the tail-self worklist as non-tail.
[[nodiscard]] AlVal xa_air_l_cw_tself_all(auto xs, auto stk) {
  if (al_is_null(xs)) {
    return stk;
  } else if (!al_is_pair(xs)) {
    return al_cons(al_cons(xs, nullptr), stk);
  } else {
    return xa_air_l_cw_tself_all(al_tail(xs), al_cons(al_cons(al_head(xs), nullptr), stk));
  }
}

/// Push the clauses of a `cond` (test non-tail, body tail `tl`; a test-only or malformed clause wholly non-tail).
[[nodiscard]] AlVal xa_air_l_cw_tself_cond(auto cls, auto tl, auto stk) {
  if (!al_is_pair(cls)) {
    return xa_air_l_cw_tself_all(cls, stk);
  } else {
    const auto cl = al_head(cls);
    return xa_air_l_cw_tself_cond(
      al_tail(cls),
      tl,
      al_if((al_is_pair(cl) && al_truthy(xa_air_proper_list_p(cl)) && al_is_pair(al_tail(cl))), [&]() { return al_cons(al_cons(al_head(cl), nullptr), xa_air_l_cw_tself_seq(al_tail(cl), tl, stk)); }, [&]() { return al_cons(al_cons(cl, nullptr), stk); })
    );
  }
}

/// Push the clauses of a `case` (literal keys skipped, body tail `tl`; a malformed clause wholly non-tail).
[[nodiscard]] AlVal xa_air_l_cw_tself_case(auto cls, auto tl, auto stk) {
  if (!al_is_pair(cls)) {
    return xa_air_l_cw_tself_all(cls, stk);
  } else {
    const auto cl = al_head(cls);
    return xa_air_l_cw_tself_case(
      al_tail(cls),
      tl,
      al_if((al_is_pair(cl) && al_truthy(xa_air_proper_list_p(cl))), [&]() { return xa_air_l_cw_tself_seq(al_tail(cl), tl, stk); }, [&]() { return al_cons(al_cons(cl, nullptr), stk); })
    );
  }
}

/// Worklist of xa-air-l-cw-tail-self-p over `(form . tail-p)` items; nil at the first use of `self` that is not the head
/// of a tail-position call.
[[nodiscard]] AlVal xa_air_l_cw_tself_loop(auto stk, auto self) {
  if (al_is_null(stk)) {
    return true;
  } else {
    const auto it = al_head(stk);
    const auto e = al_head(it);
    const auto tl = al_tail(it);
    const auto rem = al_tail(stk);
    if (al_eq(e, self)) {
      return nullptr;
    } else if (!al_is_pair(e)) {
      return xa_air_l_cw_tself_loop(rem, self);
    } else {
      const auto hd = al_head(e);
      const auto args = al_tail(e);
      const auto argc = xa_air_l_cw_plen(args, int64_t{0});
      if (argc < int64_t{0}) {
        return xa_air_l_cw_tself_loop(xa_air_l_cw_tself_all(e, rem), self);
      } else if (al_eq(hd, self)) {
        if (al_truthy(tl)) {
          return xa_air_l_cw_tself_loop(xa_air_l_cw_tself_all(args, rem), self);
        } else {
          return nullptr;
        }
      } else if (al_eq(hd, al_sym("quote"))) {
        return xa_air_l_cw_tself_loop(rem, self);
      } else if (al_eq(hd, al_sym("if")) && ((argc == int64_t{2}) || (argc == int64_t{3}))) {
        return xa_air_l_cw_tself_loop(
          al_cons(al_cons(al_head(args), nullptr), xa_air_l_cw_tself_seq_all(al_tail(args), tl, rem)),
          self
        );
      } else if (al_eq(hd, al_sym("cond"))) {
        return xa_air_l_cw_tself_loop(xa_air_l_cw_tself_cond(args, tl, rem), self);
      } else if (al_eq(hd, al_sym("case")) && (argc >= int64_t{1})) {
        return xa_air_l_cw_tself_loop(
          al_cons(al_cons(al_head(args), nullptr), xa_air_l_cw_tself_case(al_tail(args), tl, rem)),
          self
        );
      } else if ((al_eq(hd, al_sym("let")) || al_eq(hd, al_sym("let*"))) && (argc >= int64_t{1})) {
        return xa_air_l_cw_tself_loop(
          xa_air_l_cw_tself_binds(al_head(args), xa_air_l_cw_tself_seq(al_tail(args), tl, rem)),
          self
        );
      } else if ((al_eq(hd, al_sym("mv-let")) || al_eq(hd, al_sym("bind"))) && (argc >= int64_t{2})) {
        return xa_air_l_cw_tself_loop(
          xa_air_l_cw_tself_all(
            al_head(args),
            al_cons(al_cons(al_nth(int64_t{1}, args), nullptr), xa_air_l_cw_tself_seq(al_tail(al_tail(args)), tl, rem))
          ),
          self
        );
      } else if (al_eq(hd, al_sym("progn")) ||
        al_eq(hd, al_sym("with-arena")) ||
        al_eq(hd, al_sym("and")) ||
        al_eq(hd, al_sym("or"))) {
        return xa_air_l_cw_tself_loop(xa_air_l_cw_tself_seq(args, tl, rem), self);
      } else {
        return xa_air_l_cw_tself_loop(xa_air_l_cw_tself_all(e, rem), self);
      }
    }
  }
}

/// Push every element of each `let` binding (name, type and right-hand side alike) onto the tail-self worklist as
/// non-tail, so a binding is never mistaken for a form headed by its name.
[[nodiscard]] AlVal xa_air_l_cw_tself_binds(auto bs, auto stk) {
  if (!al_is_pair(bs)) {
    if (al_is_null(bs)) {
      return stk;
    } else {
      return al_cons(al_cons(bs, nullptr), stk);
    }
  } else if (al_is_pair(al_head(bs))) {
    return xa_air_l_cw_tself_binds(al_tail(bs), xa_air_l_cw_tself_all(al_head(bs), stk));
  } else {
    return xa_air_l_cw_tself_binds(al_tail(bs), al_cons(al_cons(al_head(bs), nullptr), stk));
  }
}

/// Push every element of a list onto the tail-self worklist with flag `tl` (both `if` branches).
[[nodiscard]] AlVal xa_air_l_cw_tself_seq_all(auto xs, auto tl, auto stk) {
  if (al_is_pair(xs)) {
    return xa_air_l_cw_tself_seq_all(al_tail(xs), tl, al_cons(al_cons(al_head(xs), tl), stk));
  } else {
    return stk;
  }
}

/// True when every occurrence of definition `nm`'s name in its body heads a call in tail position. The walk then joins
/// the definition's own kind into the body kind and nowhere else (no argument, binding or test sees it), so when the
/// new kind `nk` is single-valued (every joined kind then is: an `mv` operand keeps a join `mv` unless `'none` absorbs
/// it) the semilattice laws give `F(nk) = F(old) = nk`: a re-walk caused only by that change logs the same body kind
/// and events and changes nothing, so xa-air-l-cw-fix skips it.
[[nodiscard]] AlVal xa_air_l_cw_tail_self_p(auto nm, auto body) {
  return xa_air_l_cw_tself_loop(xa_air_l_cw_tself_seq(body, true, nullptr), al_sym(nm));
}

/// Copy of a name list without `nm`.
[[nodiscard]] AlVal xa_air_l_cw_drop_name(auto names, auto nm, auto acc) {
  if (al_is_null(names)) {
    return al_reverse(acc);
  } else if (al_equal(al_head(names), nm)) {
    return xa_air_l_cw_drop_name(al_tail(names), nm, acc);
  } else {
    return xa_air_l_cw_drop_name(al_tail(names), nm, al_cons(al_head(names), acc));
  }
}

/// Queue each caller in a caller set that is not already queued; returns `(queue . queued-set)`.
[[nodiscard]] AlVal xa_air_l_cw_enqueue(auto names, auto q, auto qs) {
  if (al_is_null(names)) {
    return al_cons(q, qs);
  } else if (al_truthy(xa_sb_has_p(al_head(names), qs))) {
    return xa_air_l_cw_enqueue(al_tail(names), q, qs);
  } else {
    return xa_air_l_cw_enqueue(
      al_tail(names),
      al_cons(al_head(names), q),
      xa_sb_put(al_head(names), true, qs)
    );
  }
}

/// Worklist least fixpoint of the inferred return kinds: reverses backward-BFS incremental queues (non-empty `logs`) so
/// seeded callees converge before their callers, preserving the unique monotone least fixpoint.
[[nodiscard]] AlVal xa_air_l_cw_fix(auto q, auto qs, auto dm, auto ctx, auto fuel, auto logs) {
  return xa_air_l_cw_fix_loop(
    al_if((al_len(logs) > int64_t{0}), [&]() { return al_reverse(q); }, [&]() { return q; }),
    qs,
    dm,
    ctx,
    fuel,
    logs
  );
}

/// Replays one walk's escape and call events (xa-air-l-cw-escape / xa-air-l-cw-record, in walk order) into `ctx`.
[[nodiscard]] AlVal xa_air_l_cw_replay(auto evs, auto ctx) {
  if (al_is_null(evs)) {
    return ctx;
  } else if (al_eq(al_head(al_head(evs)), al_sym("esc"))) {
    return xa_air_l_cw_replay(al_tail(evs), xa_air_l_cw_escape(al_tail(al_head(evs)), ctx));
  } else {
    return xa_air_l_cw_replay(
      al_tail(evs),
      xa_air_l_cw_record(al_head(al_tail(al_head(evs))), al_tail(al_tail(al_head(evs))), ctx)
    );
  }
}

/// xa-air-l-cw-scan-defs reusing the fixpoint: when the worklist drains, the last walk of every inferred definition
/// already saw the final return kinds (any later change would have re-queued it), so its body kind and its escape and
/// call events equal those of a fresh walk, and replaying the events in definition order reproduces the scan. Other
/// definitions (entry, return-guarded, a repeated name) are walked as before.
[[nodiscard]] AlVal xa_air_l_cw_scan_logged(auto defs, auto sqs, auto dm, auto logs, auto ctx, auto bks) {
  if (al_is_null(defs)) {
    return al_cons(ctx, bks);
  } else {
    const auto d = al_head(defs);
    const auto nm = al_nth(int64_t{0}, d);
    const auto lg = al_if(al_is_str(nm), [&]() { return xa_sb_get_val(nm, logs); }, [&]() { return nullptr; });
    const auto de = al_if(al_is_null(lg), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(nm, dm); });
    const auto r = al_if((al_is_pair(de) && al_eq(al_head(de), d)), [&]() { return al_cons(al_head(lg), xa_air_l_cw_replay(al_tail(lg), ctx)); }, [&]() { return xa_air_l_cw_walk_def_sq(d, al_head(sqs), ctx); });
    return xa_air_l_cw_scan_logged(
      al_tail(defs),
      al_tail(sqs),
      dm,
      logs,
      al_tail(r),
      [&]() -> AlVal {
        if (!al_is_str(nm)) {
          return bks;
        } else if (al_truthy(xa_sb_has_p(nm, bks))) {
          return xa_sb_put(nm, al_sym("none"), bks);
        } else {
          return xa_sb_put(nm, al_head(r), bks);
        }
      }()
    );
  }
}

/// Map every inferred return kind to unknown.
[[nodiscard]] AlVal xa_air_l_cw_none_kinds(auto names, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    return xa_air_l_cw_none_kinds(al_tail(names), xa_sb_put(al_head(names), al_sym("none"), acc));
  }
}

/// Names the runtime or toolchain may invoke directly (stdlib hooks, `pvec` helpers, the CLI entry, `__xa_b_` aliases).
[[nodiscard]] bool xa_air_l_cw_hook_name_p(std::string nm) {
  return (al_truthy(xa_bi_alias_p(nm)) ||
    ((al_len(nm) >= int64_t{7}) && al_equal(al_sub(nm, int64_t{0}, int64_t{7}), "xa-std-")) ||
    ((al_len(nm) >= int64_t{4}) && al_equal(al_sub(nm, int64_t{0}, int64_t{4}), "pvec")) ||
    al_equal(nm, "xa-cli-main"));
}

/// A definition's parameter guard kinds: scalar `h.check` kinds, plus struct kinds for parameters whose struct guard
/// wraps the body (def field 12, `(body3r use-params ptypes sdescs)`, present only for struct-guarded definitions).
[[nodiscard]] AlVal xa_air_l_cw_guards(auto d) {
  const auto sg = al_if((xa_list_len(d) > int64_t{12}), [&]() { return al_nth(int64_t{12}, d); }, [&]() { return nullptr; });
  if (al_is_null(sg)) {
    return al_nth(int64_t{6}, d);
  } else {
    return xa_air_l_cw_guards_loop(al_nth(int64_t{6}, d), al_nth(int64_t{3}, sg), nullptr);
  }
}

/// Zip scalar parameter guards with struct guard descriptors (a scalar guard wins; there is never both).
[[nodiscard]] AlVal xa_air_l_cw_guards_loop(auto pg, auto sd, auto acc) {
  if (al_is_null(pg) && al_is_null(sd)) {
    return al_reverse(acc);
  } else {
    const auto g = al_if(al_is_pair(pg), [&]() { return al_head(pg); }, [&]() { return nullptr; });
    const auto d = al_if(al_is_pair(sd), [&]() { return al_head(sd); }, [&]() { return nullptr; });
    const auto k = [&]() -> AlVal {
      if (!al_is_null(g)) {
        return g;
      } else if (al_is_null(d)) {
        return nullptr;
      } else {
        const auto dk = xa_air_l_cw_desc_kind(d);
        if (al_eq(dk, al_sym("none"))) {
          return nullptr;
        } else {
          return dk;
        }
      }
    }();
    return xa_air_l_cw_guards_loop(
      al_if(al_is_pair(pg), [&]() { return al_tail(pg); }, [&]() { return nullptr; }),
      al_if(al_is_pair(sd), [&]() { return al_tail(sd); }, [&]() { return nullptr; }),
      al_cons(k, acc)
    );
  }
}

/// Candidates: non-entry `def-` functions (never hook names, never named by an explicit `(export ...)`, which makes
/// them resolvable by `--call`) with at least one scalar or struct parameter guard, mapped to their guard kind lists.
[[nodiscard]] AlVal xa_air_l_cw_cands(auto defs, auto locals, auto exports, auto tfn, auto acc) {
  if (al_is_null(defs)) {
    return acc;
  } else {
    const auto d = al_head(defs);
    const auto nm = al_nth(int64_t{0}, d);
    const auto local_p = al_and(al_is_str(nm), [&]() -> AlVal { return xa_sb_get_val(nm, locals); });
    const auto keep = al_and(
      local_p,
      [&]() -> AlVal {
        return (al_is_null(al_nth(int64_t{5}, d)) &&
          (!(al_equal(nm, tfn))) &&
          (!xa_air_l_cw_hook_name_p(nm)) &&
          (!(al_truthy(xa_sb_has_p(nm, exports)))) &&
          (!(al_truthy(xa_sb_has_p(nm, acc)))));
      }
    );
    const auto guards = al_if(al_truthy(keep), [&]() { return xa_air_l_cw_guards(d); }, [&]() { return nullptr; });
    return xa_air_l_cw_cands(
      al_tail(defs),
      locals,
      exports,
      tfn,
      [&]() -> AlVal {
        if (al_truthy(keep) &&
          (al_truthy(xa_air_l_has_nonnil_p(guards)) || al_is_pair(al_nth(int64_t{7}, d)))) {
          return xa_sb_put(nm, guards, acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Set of the explicitly exported function names (`(export ...)` entries, as strings).
[[nodiscard]] AlVal xa_air_l_cw_export_set(auto names, auto acc) {
  if (!al_is_pair(names)) {
    return acc;
  } else if (al_is_str(al_head(names))) {
    return xa_air_l_cw_export_set(al_tail(names), xa_sb_put(al_head(names), true, acc));
  } else if (al_is_sym(al_head(names)) && (!al_is_null(al_head(names)))) {
    return xa_air_l_cw_export_set(al_tail(names), xa_sb_put(al_str(al_head(names)), true, acc));
  } else {
    return xa_air_l_cw_export_set(al_tail(names), acc);
  }
}

/// Seed every candidate's guard proofs to all-true (one slot per parameter).
[[nodiscard]] AlVal xa_air_l_cw_init_proofs(auto names, auto cands, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    return xa_air_l_cw_init_proofs(
      al_tail(names),
      cands,
      xa_sb_put(
        al_head(names),
        xa_air_l_cw_trues(xa_sb_get_val(al_head(names), cands), nullptr),
        acc
      )
    );
  }
}

/// One `t` per element of `xs`.
[[nodiscard]] AlVal xa_air_l_cw_trues(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xa_air_l_cw_trues(al_tail(xs), al_cons(true, acc));
  }
}

/// Imported fact for guard kind `g`: `fix`, `(kind K)` for a concrete AIR kind, or nil for the `int`/`list`/`number`
/// unions, whose values span several kinds (a fixnum-only `fix` fact on an `int` would let a BigInt be read as one).
[[nodiscard]] AlVal xa_air_l_cw_kind_fact(auto g) {
  if (al_equal(g, "fix")) {
    return "fix";
  } else if (al_truthy(xa_air_l_gk_int_p(g))) {
    return nullptr;
  } else if (!al_is_null(xa_air_kind_info(g))) {
    return al_list("kind", g);
  } else {
    return nullptr;
  }
}

/// Drop each proven guard of the guard kinds `cg` (a nil slot in the scalar guards `pg`; a struct/tuple/opt guard is
/// dropped by `xa-air-l-cw-rewrap-body`) and move its AIR kind onto the parameter spec as a fact (none for nullable `O`);
/// returns `(params . pguards)`.
[[nodiscard]] AlVal xa_air_l_cw_rewrite_params(auto ps, auto cg, auto pg, auto proofs, auto pacc, auto gacc) {
  if (al_is_null(ps)) {
    return al_cons(al_reverse(pacc), al_reverse(gacc));
  } else {
    const auto p = al_head(ps);
    const auto g = al_if(al_is_pair(cg), [&]() { return al_head(cg); }, [&]() { return nullptr; });
    const auto ok = al_and(
      (!al_is_null(g)),
      [&]() -> AlVal {
        return al_and(al_is_pair(proofs), [&]() -> AlVal { return al_head(proofs); });
      }
    );
    const auto f = [&]() -> AlVal {
      if (!al_truthy(ok)) {
        return nullptr;
      } else if (al_is_str(g)) {
        return xa_air_l_cw_kind_fact(g);
      } else if (al_truthy(xa_air_l_cw_opt_p(g))) {
        return nullptr;
      } else {
        return xa_air_l_cw_kind_fact(xa_air_l_cw_st_base(g));
      }
    }();
    return xa_air_l_cw_rewrite_params(
      al_tail(ps),
      al_if(al_is_pair(cg), [&]() { return al_tail(cg); }, [&]() { return nullptr; }),
      al_if(al_is_pair(pg), [&]() { return al_tail(pg); }, [&]() { return nullptr; }),
      al_if(al_is_pair(proofs), [&]() { return al_tail(proofs); }, [&]() { return nullptr; }),
      al_cons(al_if(al_is_null(f), [&]() { return p; }, [&]() { return al_list(al_nth(int64_t{0}, p), al_nth(int64_t{1}, p), al_list(f)); }), pacc),
      al_cons(al_if((al_truthy(ok) || (!al_is_pair(pg))), [&]() { return nullptr; }, [&]() { return al_head(pg); }), gacc)
    );
  }
}

/// Per-parameter flags: a struct/tuple/opt guard kind proven at every call site (its body-wrapping guard is dropped).
[[nodiscard]] AlVal xa_air_l_cw_st_drops(auto cg, auto proofs, auto acc) {
  if (al_is_null(cg)) {
    return al_reverse(acc);
  } else {
    return xa_air_l_cw_st_drops(
      al_tail(cg),
      al_if(al_is_pair(proofs), [&]() { return al_tail(proofs); }, [&]() { return nullptr; }),
      al_cons(al_and(
        al_or(
          xa_air_l_cw_st_p(al_head(cg)),
          [&]() -> AlVal {
            return al_or(xa_air_l_cw_opt_p(al_head(cg)), [&]() -> AlVal { return xa_rec_cw_k_p(al_head(cg)); });
          }
        ),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(proofs),
            [&]() -> AlVal {
              return al_and(al_head(proofs), [&]() -> AlVal { return true; });
            }
          );
        }
      ), acc)
    );
  }
}

/// AIR refinement kind string for the inner type of a dropped `(O . inner)` parameter, or nil for unions
/// (the `int` union included: no single kind covers both a fixnum and a BigInt).
[[nodiscard]] AlVal xa_air_l_cw_opt_refine_kind(auto inner) {
  if (al_equal(inner, "fix")) {
    return "fix";
  } else if (al_truthy(xa_air_l_gk_int_p(inner))) {
    return nullptr;
  } else if (al_is_str(inner)) {
    if (!al_is_null(xa_air_kind_info(inner))) {
      return inner;
    } else {
      return nullptr;
    }
  } else if (al_truthy(xa_air_l_cw_st_p(inner)) || al_truthy(xa_rec_cw_k_p(inner))) {
    return xa_air_l_cw_st_base(inner);
  } else {
    return nullptr;
  }
}

/// Build extra `kst` entries for CW-dropped plain-vec (`(pn 104 len)`, plus `(pn 'st (nf . tag))` for an exact boxed
/// struct) and optional (`(pn 'opt kind)`) parameters.
[[nodiscard]] AlVal xa_air_l_cw_dropped_kst(auto rnames, auto cg, auto proofs, auto acc) {
  if (al_is_null(rnames) || al_is_null(cg)) {
    return acc;
  } else {
    const auto pn = al_head(rnames);
    const auto g = al_head(cg);
    const auto ok = al_and(
      al_is_str(pn),
      [&]() -> AlVal {
        return al_and(al_is_pair(proofs), [&]() -> AlVal { return al_head(proofs); });
      }
    );
    const auto pl = al_if(al_truthy(ok), [&]() { return xa_air_l_cw_st_plain_len(g); }, [&]() { return nullptr; });
    const auto oknd = al_if((al_truthy(ok) && al_truthy(xa_air_l_cw_opt_p(g))), [&]() { return xa_air_l_cw_opt_refine_kind(al_tail(g)); }, [&]() { return nullptr; });
    const auto sacc = [&]() -> AlVal {
      if (al_is_int(pl) &&
        al_eq(al_head(g), al_sym("s")) &&
        al_eq(al_nth(int64_t{1}, g), al_sym("struct"))) {
        return al_list(al_list(pn, al_sym("st"), al_cons(al_nth(int64_t{2}, g), al_nth(int64_t{3}, g))));
      } else {
        return nullptr;
      }
    }();
    const auto nacc = [&]() -> AlVal {
      if (al_is_int(pl)) {
        return al_cons(al_list(pn, al_sym("vs"), al_cons(int64_t{104}, pl)), al_cons(al_list(pn, int64_t{104}, pl), xa_append_fast(sacc, acc)));
      } else if (!al_is_null(oknd)) {
        return al_cons(al_list(pn, al_sym("opt"), oknd), acc);
      } else {
        return xa_vlin_sv_cw_dropped_vs(pn, g, ok, acc);
      }
    }();
    return xa_air_l_cw_dropped_kst(
      al_tail(rnames),
      al_tail(cg),
      al_if(al_is_pair(proofs), [&]() { return al_tail(proofs); }, [&]() { return nullptr; }),
      nacc
    );
  }
}

/// Rebuild a body from struct guard info `(body3r use-params ptypes sdescs)` exactly as `xa-air-l-cmod-build-def` does,
/// leaving out the struct guards of the dropped parameters.
[[nodiscard]] AlVal xa_air_l_cw_rewrap_body(auto sgi, auto drops, auto cmod) {
  const auto rp = xa_air_l_cmod_rev_param_types(
    al_nth(int64_t{1}, sgi),
    xa_vecn_cw_drop_types(al_nth(int64_t{2}, sgi), drops, nullptr),
    {},
    {}
  );
  return xa_air_l_strip_contracts(
    xa_vlin_wrap_param_guards(
      al_head(rp),
      al_tail(rp),
      al_nth(int64_t{0}, sgi),
      cmod,
      al_nth(int64_t{4}, sgi)
    )
  );
}

/// True when single return guard list `rg` of a one-value definition is satisfied by its body kind `bk`.
[[nodiscard]] AlVal xa_air_l_cw_ret_proven_p(auto rg, auto rc, auto bk) {
  return al_and(
    al_is_pair(rg),
    [&]() -> AlVal {
      return al_and(
        al_is_null(al_tail(rg)),
        [&]() -> AlVal {
          return al_and(
            al_equal(rc, int64_t{1}),
            [&]() -> AlVal {
              return al_and(
                (!al_is_null(bk)),
                [&]() -> AlVal {
                  return xa_air_l_cw_sat_p(
                    bk,
                    al_if(al_is_str(al_head(rg)), [&]() { return al_head(rg); }, [&]() { return xa_air_l_cw_desc_kind(al_head(rg)); })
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

/// First `n` elements of a list.
[[nodiscard]] AlVal xa_air_l_cw_first_n(auto xs, auto n, auto acc) {
  if (al_is_null(xs) || (n <= int64_t{0})) {
    return al_reverse(acc);
  } else {
    return xa_air_l_cw_first_n(al_tail(xs), al_fx_sub(n, int64_t{1}), al_cons(al_head(xs), acc));
  }
}

/// Append extra `kst` entries onto a 10..12-element def tail `(fbip-pn [kst])`.
[[nodiscard]] AlVal xa_air_l_cw_append_kst(auto tail, auto extra) {
  if (al_is_null(extra)) {
    return tail;
  } else if (al_is_null(tail)) {
    return al_list(nullptr, extra);
  } else if (al_is_null(al_tail(tail))) {
    return al_list(al_head(tail), extra);
  } else {
    return al_list(al_head(tail), xa_append_fast(al_nth(int64_t{1}, tail), extra));
  }
}

/// Rewrite non-escaped `def-` candidates (eliding proven scalar/struct/tuple/opt parameter guards and adding dropped
/// plain-vec/opt `kst` hints) and elide proven single return guards on all non-entry definitions; drops field 12.
[[nodiscard]] AlVal xa_air_l_cw_rewrite_defs(auto defs, auto ctx, auto bks, auto cmod, auto tfn, auto acc) {
  if (al_is_null(defs)) {
    return al_reverse(acc);
  } else {
    const auto d = al_head(defs);
    const auto nm = al_nth(int64_t{0}, d);
    const auto live = al_and(
      xa_sb_has_p(nm, al_at_c<0>(ctx)),
      [&]() -> AlVal {
        return (!(al_truthy(xa_sb_has_p(nm, al_at_c<3>(ctx)))));
      }
    );
    const auto pf = al_if(al_truthy(live), [&]() { return xa_sb_get_val(nm, al_at_c<2>(ctx)); }, [&]() { return nullptr; });
    const auto d12 = xa_air_l_cw_first_n(d, int64_t{12}, nullptr);
    const auto rg_elide = al_and(
      al_is_null(al_nth(int64_t{5}, d)),
      [&]() -> AlVal {
        return al_and(
          (!(al_equal(nm, tfn))),
          [&]() -> AlVal {
            return xa_air_l_cw_ret_proven_p(
              al_nth(int64_t{7}, d),
              al_nth(int64_t{2}, d),
              xa_sb_get_val(nm, bks)
            );
          }
        );
      }
    );
    const auto rg = al_if(al_truthy(rg_elide), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{7}, d); });
    const auto nd = [&]() -> AlVal {
      if (al_truthy(live)) {
        const auto cg = xa_air_l_cw_guards(d);
        const auto pr = xa_air_l_cw_rewrite_params(
          al_nth(int64_t{1}, d),
          cg,
          al_nth(int64_t{6}, d),
          pf,
          nullptr,
          nullptr
        );
        const auto sgi = al_if((xa_list_len(d) > int64_t{12}), [&]() { return al_nth(int64_t{12}, d); }, [&]() { return nullptr; });
        const auto drops = xa_air_l_cw_st_drops(cg, pf, nullptr);
        const auto body = al_if(((!al_is_null(sgi)) && al_truthy(xa_air_l_has_nonnil_p(drops))), [&]() { return xa_air_l_cw_rewrap_body(sgi, drops, cmod); }, [&]() { return al_nth(int64_t{4}, d); });
        const auto ekst = xa_air_l_cw_dropped_kst(al_nth(int64_t{9}, d), cg, pf, nullptr);
        return xa_append_fast(
          al_list(
            al_nth(int64_t{0}, d),
            al_head(pr),
            al_nth(int64_t{2}, d),
            al_nth(int64_t{3}, d),
            body,
            al_nth(int64_t{5}, d),
            al_tail(pr),
            rg,
            al_nth(int64_t{8}, d),
            al_nth(int64_t{9}, d)
          ),
          xa_air_l_cw_append_kst(xa_air_l_def_tail(d12, int64_t{10}), ekst)
        );
      } else if (al_truthy(rg_elide)) {
        return xa_append_fast(
          al_list(
            al_nth(int64_t{0}, d),
            al_nth(int64_t{1}, d),
            al_nth(int64_t{2}, d),
            al_nth(int64_t{3}, d),
            al_nth(int64_t{4}, d),
            al_nth(int64_t{5}, d),
            al_nth(int64_t{6}, d),
            nullptr,
            al_nth(int64_t{8}, d),
            al_nth(int64_t{9}, d)
          ),
          xa_air_l_def_tail(d12, int64_t{10})
        );
      } else {
        return d12;
      }
    }();
    return xa_air_l_cw_rewrite_defs(
      al_tail(defs),
      ctx,
      bks,
      cmod,
      tfn,
      al_cons(xa_dws_def_keep(d, nd), acc)
    );
  }
}

/// True when an AST body contains a form the raw-return lowering does not handle (`catch-return`, `return-val`,
/// `with-arena`, `__xa_setq`, `__xa_while`) anywhere (worklist walk).
[[nodiscard]] AlVal xa_air_l_rcc_body_bad_p(auto stk) {
  if (al_is_null(stk)) {
    return nullptr;
  } else if (!al_is_pair(al_head(stk))) {
    return xa_air_l_rcc_body_bad_p(al_tail(stk));
  } else {
    const auto e = al_head(stk);
    const auto hd = al_head(e);
    if (al_is_sym(hd) &&
      al_truthy([&]() -> AlVal {
        const auto hn = al_str(hd);
        return (al_equal(hn, "catch-return") ||
          al_equal(hn, "return-val") ||
          al_equal(hn, "with-arena") ||
          al_equal(hn, "__xa_setq") ||
          al_equal(hn, "__xa_while"));
      }())) {
      return true;
    } else {
      return xa_air_l_rcc_body_bad_p(xa_air_l_rcc_push_items(e, al_tail(stk)));
    }
  }
}

/// Push the last body form of each `cond`/`case` clause (clauses with a body only).
[[nodiscard]] AlVal xa_air_l_rcc_push_clauses(auto cls, auto stk) {
  if (!al_is_pair(cls)) {
    return stk;
  } else if (al_is_pair(al_head(cls)) && al_is_pair(al_tail(al_head(cls)))) {
    return xa_air_l_rcc_push_clauses(
      al_tail(cls),
      xa_air_l_rcc_push_last(al_tail(al_head(cls)), stk)
    );
  } else {
    return xa_air_l_rcc_push_clauses(al_tail(cls), stk);
  }
}

/// Over-approximate the user functions an expression calls in tail position (`fn-sigs` names, shadowing ignored):
/// walks `if` branches, `cond`/`case` clause bodies, the last form of `let`/`let*`/`progn`/`bind`/`mv-let`/`and`/`or`/
/// `__xa_uniq`/`with-arena`/`catch-return` and the last `->>` step. Returns the name set.
[[nodiscard]] AlVal xa_air_l_rcc_tails(auto stk, auto fn_sigs, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else {
    const auto e = al_head(stk);
    const auto rem = al_tail(stk);
    if (!al_is_pair(e)) {
      return xa_air_l_rcc_tails(rem, fn_sigs, acc);
    } else if (!al_is_sym(al_head(e))) {
      return xa_air_l_rcc_tails(rem, fn_sigs, acc);
    } else {
      const auto hd = al_head(e);
      const auto args = al_tail(e);
      if (al_eq(hd, al_sym("if"))) {
        return xa_air_l_rcc_tails(
          al_if(al_is_pair(args), [&]() { return xa_air_l_rcc_push_items(al_tail(args), rem); }, [&]() { return rem; }),
          fn_sigs,
          acc
        );
      } else if (al_eq(hd, al_sym("cond")) || al_eq(hd, al_sym("case"))) {
        return xa_air_l_rcc_tails(
          xa_air_l_rcc_push_clauses(
            [&]() -> AlVal {
              if (al_eq(hd, al_sym("case"))) {
                if (al_is_pair(args)) {
                  return al_tail(args);
                } else {
                  return nullptr;
                }
              } else {
                return args;
              }
            }(),
            rem
          ),
          fn_sigs,
          acc
        );
      } else if (al_eq(hd, al_sym("let")) ||
        al_eq(hd, al_sym("let*")) ||
        al_eq(hd, al_sym("bind")) ||
        al_eq(hd, al_sym("mv-let"))) {
        return xa_air_l_rcc_tails(
          al_if(al_is_pair(args), [&]() { return xa_air_l_rcc_push_last(al_tail(args), rem); }, [&]() { return rem; }),
          fn_sigs,
          acc
        );
      } else if (al_eq(hd, al_sym("progn")) ||
        al_eq(hd, al_sym("and")) ||
        al_eq(hd, al_sym("or")) ||
        al_eq(hd, al_sym("with-arena")) ||
        al_eq(hd, al_sym("catch-return")) ||
        al_eq(hd, al_sym("__xa_uniq"))) {
        return xa_air_l_rcc_tails(xa_air_l_rcc_push_last(args, rem), fn_sigs, acc);
      } else if (al_eq(hd, al_sym("->>"))) {
        const auto ls = al_if((al_is_pair(args) && al_is_pair(al_tail(args))), [&]() { return al_head(al_reverse(args)); }, [&]() { return nullptr; });
        const auto lh = [&]() -> AlVal {
          if (al_is_sym(ls)) {
            return ls;
          } else if (al_is_pair(ls) && al_is_sym(al_head(ls))) {
            return al_head(ls);
          } else {
            return nullptr;
          }
        }();
        return xa_air_l_rcc_tails(
          rem,
          fn_sigs,
          al_if(((!al_is_null(lh)) && al_truthy(xa_sb_has_p(al_str(lh), fn_sigs))), [&]() { return xa_sb_put(al_str(lh), true, acc); }, [&]() { return acc; })
        );
      } else {
        const auto hn = al_str(hd);
        return xa_air_l_rcc_tails(
          rem,
          fn_sigs,
          al_if(al_truthy(xa_sb_has_p(hn, fn_sigs)), [&]() { return xa_sb_put(hn, true, acc); }, [&]() { return acc; })
        );
      }
    }
  }
}

/// Every `lambda` form inside an AST (worklist walk), as a list.
[[nodiscard]] AlVal xa_air_l_rcc_lambdas(auto stk, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else if (!al_is_pair(al_head(stk))) {
    return xa_air_l_rcc_lambdas(al_tail(stk), acc);
  } else {
    const auto e = al_head(stk);
    return xa_air_l_rcc_lambdas(
      xa_air_l_rcc_push_items(e, al_tail(stk)),
      al_if(al_eq(al_head(e), al_sym("lambda")), [&]() { return al_cons(e, acc); }, [&]() { return acc; })
    );
  }
}

/// Tail-call map `callee -> (caller-set)` over all definitions; lambda bodies count as the caller "" (never raw).
/// A definition in set `skip` is only entered from outside (no tail-call cycle), so its own tail calls are left out.
[[nodiscard]] AlVal xa_air_l_rcc_tail_map(auto defs, auto fn_sigs, auto skip, auto acc) {
  if (al_is_null(defs)) {
    return acc;
  } else {
    const auto d = al_head(defs);
    const auto nm = al_nth(int64_t{0}, d);
    const auto body = al_nth(int64_t{4}, d);
    const auto t1 = al_if(al_truthy(xa_sb_has_p(nm, skip)), [&]() { return nullptr; }, [&]() { return xa_air_l_rcc_tails(xa_air_l_rcc_push_last(body, nullptr), fn_sigs, AlMap{}); });
    const auto acc1 = xa_air_l_rcc_add_callers(
      al_if(al_is_null(t1), [&]() { return nullptr; }, [&]() { return al_map_keys(t1); }),
      al_if(al_is_str(nm), [&]() { return nm; }, [&]() { return ""; }),
      acc
    );
    const auto lams = xa_air_l_rcc_lambdas(al_list(body), nullptr);
    return xa_air_l_rcc_tail_map(
      al_tail(defs),
      fn_sigs,
      skip,
      xa_air_l_rcc_lam_tails(lams, fn_sigs, acc1)
    );
  }
}

/// Record each lambda body's tail callees with caller "".
[[nodiscard]] AlVal xa_air_l_rcc_lam_tails(auto lams, auto fn_sigs, auto acc) {
  if (al_is_null(lams)) {
    return acc;
  } else {
    const auto lm = al_head(lams);
    const auto body = al_if((al_is_pair(al_tail(lm)) && al_is_pair(al_tail(al_tail(lm)))), [&]() { return al_tail(al_tail(lm)); }, [&]() { return nullptr; });
    const auto t1 = xa_air_l_rcc_tails(xa_air_l_rcc_push_last(body, nullptr), fn_sigs, AlMap{});
    return xa_air_l_rcc_lam_tails(
      al_tail(lams),
      fn_sigs,
      xa_air_l_rcc_add_callers(
        al_if(al_is_null(t1), [&]() { return nullptr; }, [&]() { return al_map_keys(t1); }),
        "",
        acc
      )
    );
  }
}

/// Add `caller` to the caller set of every callee in `callees`.
[[nodiscard]] AlVal xa_air_l_rcc_add_callers(auto callees, auto caller, auto acc) {
  if (al_is_null(callees)) {
    return acc;
  } else {
    const auto cs = xa_sb_get_val(al_head(callees), acc);
    return xa_air_l_rcc_add_callers(
      al_tail(callees),
      caller,
      xa_sb_put(
        al_head(callees),
        xa_sb_put(
          caller,
          true,
          al_if(al_is_null(cs), [&]() { return AlMap{}; }, [&]() { return cs; })
        ),
        acc
      )
    );
  }
}

/// True when some caller in `callers` other than `self` is outside the raw-return set `rset`.
[[nodiscard]] AlVal xa_air_l_rcc_bad_caller_p(auto callers, auto self, auto rset) {
  if (al_is_null(callers)) {
    return nullptr;
  } else if ((!(al_equal(al_head(callers), self))) &&
    (!(al_truthy(xa_sb_has_p(al_head(callers), rset))))) {
    return true;
  } else {
    return xa_air_l_rcc_bad_caller_p(al_tail(callers), self, rset);
  }
}

/// One pass removing raw-return functions tail-called from outside the set; returns `(rset . changed)`.
[[nodiscard]] AlVal xa_air_l_rcc_ret_pass(auto names, auto tmap, auto rset, auto changed) {
  if (al_is_null(names)) {
    return al_cons(rset, changed);
  } else {
    const auto nm = al_head(names);
    const auto cs = xa_sb_get_val(nm, tmap);
    if ((!al_is_null(cs)) && al_truthy(xa_air_l_rcc_bad_caller_p(al_map_keys(cs), nm, rset))) {
      return xa_air_l_rcc_ret_pass(al_tail(names), tmap, al_del(rset, nm), true);
    } else {
      return xa_air_l_rcc_ret_pass(al_tail(names), tmap, rset, changed);
    }
  }
}

/// Greatest fixpoint of the raw-return set (bounded; on exhaustion no function returns raw).
[[nodiscard]] AlVal xa_air_l_rcc_ret_fix(auto tmap, auto rset, auto iters) {
  if (al_len(rset) == int64_t{0}) {
    return rset;
  } else if (iters <= int64_t{0}) {
    return AlMap{};
  } else {
    const auto r = xa_air_l_rcc_ret_pass(al_map_keys(rset), tmap, rset, nullptr);
    if (al_truthy(al_tail(r))) {
      return xa_air_l_rcc_ret_fix(tmap, al_head(r), al_fx_sub(iters, int64_t{1}));
    } else {
      return al_head(r);
    }
  }
}

/// Parameter representation list of a live candidate: "f64" where its `f64` guard is proven at every call site and
/// the body never reassigns the parameter, else "val".
[[nodiscard]] AlVal xa_air_l_rcc_ptys(auto cg, auto proofs, auto rnames, auto sq, auto acc) {
  if (al_is_null(cg)) {
    return al_reverse(acc);
  } else {
    const auto ok = al_and(
      al_equal(al_head(cg), "f64"),
      [&]() -> AlVal {
        return al_and(
          al_is_pair(proofs),
          [&]() -> AlVal {
            return al_and(
              al_head(proofs),
              [&]() -> AlVal {
                return (al_is_pair(rnames) &&
                  al_is_str(al_head(rnames)) &&
                  (!((!al_is_null(sq)) && al_truthy(xa_sb_has_p(al_head(rnames), sq)))));
              }
            );
          }
        );
      }
    );
    return xa_air_l_rcc_ptys(
      al_tail(cg),
      al_if(al_is_pair(proofs), [&]() { return al_tail(proofs); }, [&]() { return nullptr; }),
      al_if(al_is_pair(rnames), [&]() { return al_tail(rnames); }, [&]() { return nullptr; }),
      sq,
      al_cons((al_truthy(ok) ? "f64" : "val"), acc)
    );
  }
}

/// True when a representation list holds an "f64".
[[nodiscard]] AlVal xa_air_l_rcc_any_f64_p(auto ptys) {
  if (al_is_null(ptys)) {
    return nullptr;
  } else if (al_equal(al_head(ptys), "f64")) {
    return true;
  } else {
    return xa_air_l_rcc_any_f64_p(al_tail(ptys));
  }
}

/// Raw `f64` parameter budget of the target: the FP argument registers every raw position must fit in, since raw
/// values never travel in the GC-scanned TC extra-argument area (xmm0..xmm5 on Windows x64, xmm0..xmm7 on x86-64
/// SysV, d0..d7 on AArch64; wasm32 passes every parameter natively). GPR (`val`) positions past the register limit
/// still use that area, so the total parameter count is not limited.
[[nodiscard]] AlVal xa_air_l_rcc_fp_cap(auto cmod) {
  if (al_truthy(xa_tgt_win64_abi_p(xa_cmod_target_desc(cmod)))) {
    return int64_t{6};
  } else {
    return int64_t{8};
  }
}

/// Keeps the first `k` raw "f64" positions of a representation list and demotes the later ones to "val".
[[nodiscard]] AlVal xa_air_l_rcc_cap_ptys(auto ptys, auto k, auto acc) {
  if (al_is_null(ptys)) {
    return al_reverse(acc);
  } else if (al_equal(al_head(ptys), "f64")) {
    return xa_air_l_rcc_cap_ptys(
      al_tail(ptys),
      al_fx_sub(k, int64_t{1}),
      al_cons(((k > int64_t{0}) ? "f64" : "val"), acc)
    );
  } else {
    return xa_air_l_rcc_cap_ptys(al_tail(ptys), k, al_cons(al_head(ptys), acc));
  }
}

/// Applies xa-air-l-rcc-cap-ptys to every entry of a ptys map, dropping entries left with no raw position.
[[nodiscard]] AlVal xa_air_l_rcc_cap_map(auto ks, auto pm, auto k, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto np = xa_air_l_rcc_cap_ptys(xa_sb_get_val(al_head(ks), pm), k, nullptr);
    return xa_air_l_rcc_cap_map(
      al_tail(ks),
      pm,
      k,
      al_if(al_truthy(xa_air_l_rcc_any_f64_p(np)), [&]() { return xa_sb_put(al_head(ks), np, acc); }, [&]() { return acc; })
    );
  }
}

/// First pass over the original definitions: parameter representations of live candidates (any parameter count; the
/// FP register budget is applied afterwards by xa-air-l-rcc-cap-map), and the raw-return seed set (single `f64`
/// return guard, one result, a body the lowering supports). Returns `(ptys-map . rset)`.
[[nodiscard]] AlVal xa_air_l_rcc_seed(auto defs, auto ctx, auto pm, auto rset) {
  if (al_is_null(defs)) {
    return al_cons(pm, rset);
  } else {
    const auto d = al_head(defs);
    const auto nm = al_nth(int64_t{0}, d);
    const auto live = al_and(
      al_is_str(nm),
      [&]() -> AlVal {
        return al_and(
          xa_sb_has_p(nm, al_at_c<0>(ctx)),
          [&]() -> AlVal {
            return (!(al_truthy(xa_sb_has_p(nm, al_at_c<3>(ctx)))));
          }
        );
      }
    );
    const auto gs = al_if(al_truthy(live), [&]() { return xa_air_l_cw_guards(d); }, [&]() { return nullptr; });
    const auto ptys = [&]() -> AlVal {
      if (al_truthy(live) && al_truthy(xa_air_l_rcc_any_f64_p(gs))) {
        return xa_air_l_rcc_ptys(
          gs,
          xa_sb_get_val(nm, al_at_c<2>(ctx)),
          al_nth(int64_t{9}, d),
          xa_air_l_scan_setq_names(al_nth(int64_t{4}, d)),
          nullptr
        );
      } else {
        return nullptr;
      }
    }();
    const auto rg = al_nth(int64_t{7}, d);
    const auto rraw = al_and(
      live,
      [&]() -> AlVal {
        return (al_equal(al_nth(int64_t{2}, d), int64_t{1}) &&
          al_is_pair(rg) &&
          al_is_null(al_tail(rg)) &&
          al_equal(al_head(rg), "f64") &&
          (!(al_truthy(xa_air_l_dual_noraw_p(nm, ctx)))) &&
          (!(al_truthy(xa_air_l_rcc_body_bad_p(al_nth(int64_t{4}, d))))));
      }
    );
    return xa_air_l_rcc_seed(
      al_tail(defs),
      ctx,
      al_if(((!al_is_null(ptys)) && al_truthy(xa_air_l_rcc_any_f64_p(ptys))), [&]() { return xa_sb_put(nm, ptys, pm); }, [&]() { return pm; }),
      al_if(al_truthy(rraw), [&]() { return xa_sb_put(nm, true, rset); }, [&]() { return rset; })
    );
  }
}

/// Canonical builtin name of a call head (`__xa_b_` alias prefix stripped), or nil when the head is not a symbol.
[[nodiscard]] AlVal xa_air_l_rcc_head(auto e) {
  if (al_is_pair(e) && al_is_sym(al_head(e))) {
    return xa_bi_name(al_str(al_head(e)));
  } else {
    return nullptr;
  }
}

/// Arity of an f64 builtin H->L lowering consumes unboxed: ternary fused ops, binary arithmetic/comparison, or unary
/// (`f64sqrt`, `f64->str`, and the conversions `f64->int`, `int` and `f64->bits`), else 0 (user functions shadow
/// builtins).
[[nodiscard]] AlVal xa_air_l_rcc_f64_op_class(auto hn, auto fn_sigs) {
  if (al_truthy(xa_sb_has_p(hn, fn_sigs))) {
    return int64_t{0};
  } else if (al_equal(hn, "f64-fma") || al_equal(hn, "f32-fma")) {
    return int64_t{3};
  } else if (al_equal(hn, "f64+") ||
    al_equal(hn, "f64-") ||
    al_equal(hn, "f64*") ||
    al_equal(hn, "f64/") ||
    al_equal(hn, "f64<") ||
    al_equal(hn, "f64>") ||
    al_equal(hn, "f64=")) {
    return int64_t{2};
  } else if (al_equal(hn, "f64sqrt") ||
    al_equal(hn, "f64-floor") ||
    al_equal(hn, "f64-ceil") ||
    al_equal(hn, "f64-trunc") ||
    al_equal(hn, "f64->str") ||
    al_equal(hn, "f64->int") ||
    al_equal(hn, "int") ||
    al_equal(hn, "f64->bits")) {
    return int64_t{1};
  } else {
    return int64_t{0};
  }
}

/// True when an expression is statically an f64: a literal, a proven-f64 parameter (`fpar`), an f64 builtin result, or
/// a call to a function with a single `f64` return guard.
[[nodiscard]] AlVal xa_air_l_rcc_known_f64_p(auto e, auto fpar, auto fn_sigs) {
  if (al_is_f64(e)) {
    return true;
  } else if (al_is_sym(e)) {
    return xa_sb_has_p(al_str(e), fpar);
  } else {
    const auto hn = xa_air_l_rcc_head(e);
    if (al_is_null(hn)) {
      return nullptr;
    } else if (al_equal(hn, "quote")) {
      return (al_is_pair(al_tail(e)) && al_is_f64(al_head(al_tail(e))));
    } else if (al_truthy(xa_sb_has_p(hn, fn_sigs))) {
      const auto rg = al_nth(int64_t{3}, xa_sb_get_val(hn, fn_sigs));
      return (al_is_pair(rg) && al_is_null(al_tail(rg)) && al_equal(al_head(rg), "f64"));
    } else {
      return (al_equal(hn, "f64-fma") ||
        al_equal(hn, "f32-fma") ||
        al_equal(hn, "f64+") ||
        al_equal(hn, "f64-") ||
        al_equal(hn, "f64*") ||
        al_equal(hn, "f64/") ||
        al_equal(hn, "f64sqrt") ||
        al_equal(hn, "f64-floor") ||
        al_equal(hn, "f64-ceil") ||
        al_equal(hn, "f64-trunc") ||
        al_equal(hn, "f64") ||
        al_equal(hn, "f64-vec-ref") ||
        al_equal(hn, "f32-vec-ref") ||
        al_equal(hn, "f64-vec-dot") ||
        al_equal(hn, "ffi-read-f64") ||
        al_equal(hn, "ffi-read-f32") ||
        al_equal(hn, "ffi-f64-dot-ptr") ||
        al_equal(hn, "f32-vec-dot") ||
        al_equal(hn, "f32-vec-dot-at") ||
        al_equal(hn, "ext-bytes-f32-dot-at") ||
        al_equal(hn, "ext-bytes-f32-l2-at"));
    }
  }
}

/// Push each form of a body: the last with context `ctx`, the others with 'none.
[[nodiscard]] AlVal xa_air_l_rcc_push_body(auto forms, auto ctx, auto stk) {
  if (!al_is_pair(forms)) {
    return stk;
  } else if (!al_is_pair(al_tail(forms))) {
    return al_cons(al_cons(al_head(forms), ctx), stk);
  } else {
    return xa_air_l_rcc_push_body(
      al_tail(forms),
      ctx,
      al_cons(al_cons(al_head(forms), al_sym("none")), stk)
    );
  }
}

/// Push every element of a (possibly improper) list with context 'none.
[[nodiscard]] AlVal xa_air_l_rcc_push_none(auto xs, auto stk) {
  if (al_is_pair(xs)) {
    return xa_air_l_rcc_push_none(al_tail(xs), al_cons(al_cons(al_head(xs), al_sym("none")), stk));
  } else {
    return stk;
  }
}

/// Push the bodies of `cond` clauses (tests 'none, bodies per `xa-air-l-rcc-push-body`), or of `case` clauses when
/// `case-p` (keys are data).
[[nodiscard]] AlVal xa_air_l_rcc_push_clauses_ctx(auto cls, auto ctx, auto case_p, auto stk) {
  if (!al_is_pair(cls)) {
    return stk;
  } else if (!al_is_pair(al_head(cls))) {
    return xa_air_l_rcc_push_clauses_ctx(al_tail(cls), ctx, case_p, stk);
  } else {
    const auto c = al_head(cls);
    const auto s1 = al_if(al_truthy(case_p), [&]() { return stk; }, [&]() { return al_cons(al_cons(al_head(c), al_sym("none")), stk); });
    return xa_air_l_rcc_push_clauses_ctx(
      al_tail(cls),
      ctx,
      case_p,
      xa_air_l_rcc_push_body(al_tail(c), ctx, s1)
    );
  }
}

/// True when every value `stk` can produce is statically an f64: the arms of `if`/`cond` and the last form of a
/// `let`/`let*`/`progn` are followed (worklist walk), each leaf passing `xa-air-l-rcc-known-f64-p`.
[[nodiscard]] AlVal xa_air_l_rcc_known_f64_tails_p(auto stk, auto fpar, auto fn_sigs) {
  if (al_is_null(stk)) {
    return true;
  } else {
    const auto e = al_head(stk);
    const auto hn0 = al_if((al_is_pair(e) && al_is_sym(al_head(e))), [&]() { return al_str(al_head(e)); }, [&]() { return ""; });
    if (al_equal(hn0, "if") &&
      al_is_pair(al_tail(e)) &&
      al_is_pair(al_tail(al_tail(e))) &&
      al_is_pair(al_tail(al_tail(al_tail(e))))) {
      return xa_air_l_rcc_known_f64_tails_p(
        al_cons(al_nth(int64_t{2}, e), al_cons(al_nth(int64_t{3}, e), al_tail(stk))),
        fpar,
        fn_sigs
      );
    } else if (al_equal(hn0, "cond")) {
      return xa_air_l_rcc_known_f64_tails_p(
        xa_air_l_rcc_cond_tails(al_tail(e), al_tail(stk)),
        fpar,
        fn_sigs
      );
    } else if ((al_equal(hn0, "let") || al_equal(hn0, "let*")) &&
      al_is_pair(al_tail(e)) &&
      al_is_pair(al_tail(al_tail(e)))) {
      return xa_air_l_rcc_known_f64_tails_p(
        xa_air_l_rcc_push_last(al_tail(al_tail(e)), al_tail(stk)),
        fpar,
        fn_sigs
      );
    } else if (al_truthy(xa_air_l_rcc_known_f64_p(e, fpar, fn_sigs))) {
      return xa_air_l_rcc_known_f64_tails_p(al_tail(stk), fpar, fn_sigs);
    } else {
      return nullptr;
    }
  }
}

/// The last body form of every `cond` clause pushed onto `stk`; a clause without a body or a final clause other than
/// `t`/`else` makes the `cond` able to yield nil, so it pushes nil (never an f64).
[[nodiscard]] AlVal xa_air_l_rcc_cond_tails(auto cls, auto stk) {
  if (!al_is_pair(cls)) {
    return al_cons(nullptr, stk);
  } else if (!(al_is_pair(al_head(cls)) && al_is_pair(al_tail(al_head(cls))))) {
    return al_cons(nullptr, stk);
  } else if (al_is_null(al_tail(cls)) &&
    al_is_sym(al_head(al_head(cls))) &&
    (al_equal(al_str(al_head(al_head(cls))), "t") ||
      al_equal(al_str(al_head(al_head(cls))), "else"))) {
    return xa_air_l_rcc_push_last(al_tail(al_head(cls)), stk);
  } else {
    return xa_air_l_rcc_cond_tails(
      al_tail(cls),
      xa_air_l_rcc_push_last(al_tail(al_head(cls)), stk)
    );
  }
}

/// Push the operands of a binary/unary f64 builtin: an operand H->L lowering consumes unboxed gets context 'f64 (a
/// binary operand needs every value of the other operand statically f64, else the cold runtime fallback reads the box),
/// the others 'none.
[[nodiscard]] AlVal xa_air_l_rcc_push_f64_args(auto args, auto cls, auto fpar, auto fn_sigs, auto stk) {
  if ((cls == int64_t{2}) &&
    al_is_pair(args) &&
    al_is_pair(al_tail(args)) &&
    al_is_null(al_tail(al_tail(args)))) {
    const auto a = al_head(args);
    const auto b = al_head(al_tail(args));
    return al_cons(al_cons(b, (al_truthy(xa_air_l_rcc_known_f64_tails_p(al_list(a), fpar, fn_sigs)) ? al_sym("f64") : al_sym("none"))), al_cons(al_cons(a, (al_truthy(xa_air_l_rcc_known_f64_tails_p(al_list(b), fpar, fn_sigs)) ? al_sym("f64") : al_sym("none"))), stk));
  } else if ((cls == int64_t{3}) && (xa_list_len(args) == int64_t{3})) {
    return xa_air_l_rcc_push_none_ctx(args, al_sym("f64"), stk);
  } else if ((cls == int64_t{1}) && al_is_pair(args) && al_is_null(al_tail(args))) {
    return al_cons(al_cons(al_head(args), al_sym("f64")), stk);
  } else {
    return xa_air_l_rcc_push_none(args, stk);
  }
}

/// Push the arguments of a raw-convention call: one at a raw-`f64` position gets context 'f64 (the caller unboxes it),
/// the others 'none.
[[nodiscard]] AlVal xa_air_l_rcc_push_call_args(auto args, auto ptys, auto stk) {
  if (!al_is_pair(args)) {
    return stk;
  } else {
    return xa_air_l_rcc_push_call_args(
      al_tail(args),
      al_if(al_is_pair(ptys), [&]() { return al_tail(ptys); }, [&]() { return nullptr; }),
      al_cons(al_cons(al_head(args), ((al_is_pair(ptys) && al_equal(al_head(ptys), "f64")) ? al_sym("f64") : al_sym("none"))), stk)
    );
  }
}

/// Profitability check for a raw `f64` parameter `p`: true when every occurrence in the body is consumed unboxed (an f64
/// builtin operand, a raw-position argument of a raw-convention call in `pm`, a packed setter lane, or a tail result of
/// a raw-return function when `rraw`, also through the arms of an `if`/`cond` and the tail of a `let` in such a
/// position: H->L lowering keeps that join unboxed), so the callee never needs to box it. Worklist items are
/// `(expr . ctx)`, ctx 'tail, 'f64 (consumed unboxed) or 'none. Correctness does not depend on this (H->L lowering
/// boxes whenever a use needs the box).
[[nodiscard]] AlVal xa_air_l_rcc_uses_ok_p(auto stk, auto p, auto rraw, auto fpar, auto pm, auto fn_sigs) {
  if (al_is_null(stk)) {
    return true;
  } else {
    const auto it = al_head(stk);
    const auto e = al_head(it);
    const auto tl = al_tail(it);
    const auto rem = al_tail(stk);
    if (al_is_sym(e)) {
      if (al_equal(al_str(e), p) &&
        (!(al_eq(tl, al_sym("f64")))) &&
        (!(al_truthy(rraw) && al_eq(tl, al_sym("tail"))))) {
        return nullptr;
      } else {
        return xa_air_l_rcc_uses_ok_p(rem, p, rraw, fpar, pm, fn_sigs);
      }
    } else if (!al_is_pair(e)) {
      return xa_air_l_rcc_uses_ok_p(rem, p, rraw, fpar, pm, fn_sigs);
    } else if (!al_is_sym(al_head(e))) {
      return xa_air_l_rcc_uses_ok_p(xa_air_l_rcc_push_none(e, rem), p, rraw, fpar, pm, fn_sigs);
    } else {
      const auto hn0 = al_str(al_head(e));
      const auto hn = xa_bi_name(hn0);
      const auto args = al_tail(e);
      const auto cls = xa_air_l_rcc_f64_op_class(hn, fn_sigs);
      return xa_air_l_rcc_uses_ok_p(
        [&]() -> AlVal {
          if (al_equal(hn0, "quote") || al_equal(hn0, "__xa_vec_lit")) {
            return rem;
          } else if (al_equal(hn0, "if")) {
            if (al_is_pair(args)) {
              return al_cons(al_cons(al_head(args), al_sym("none")), xa_air_l_rcc_push_none_ctx(al_tail(args), tl, rem));
            } else {
              return rem;
            }
          } else if (al_equal(hn0, "cond")) {
            return xa_air_l_rcc_push_clauses_ctx(args, tl, nullptr, rem);
          } else if (al_equal(hn0, "case")) {
            if (al_is_pair(args)) {
              return al_cons(al_cons(al_head(args), al_sym("none")), xa_air_l_rcc_push_clauses_ctx(al_tail(args), tl, true, rem));
            } else {
              return rem;
            }
          } else if (al_equal(hn0, "let") ||
            al_equal(hn0, "let*") ||
            al_equal(hn0, "bind") ||
            al_equal(hn0, "mv-let")) {
            if (al_is_pair(args)) {
              return al_cons(al_cons(al_head(args), al_sym("none")), xa_air_l_rcc_push_body(al_tail(args), tl, rem));
            } else {
              return rem;
            }
          } else if (al_equal(hn0, "progn")) {
            return xa_air_l_rcc_push_body(args, tl, rem);
          } else if (al_equal(hn0, "and") || al_equal(hn0, "or")) {
            return xa_air_l_rcc_push_body(
              args,
              al_if(al_eq(tl, al_sym("f64")), [&]() { return al_sym("none"); }, [&]() { return tl; }),
              rem
            );
          } else if (al_equal(hn0, "lambda")) {
            return xa_air_l_rcc_push_none(args, rem);
          } else if (cls > int64_t{0}) {
            return xa_air_l_rcc_push_f64_args(args, cls, fpar, fn_sigs, rem);
          } else if (al_truthy(xa_air_l_rcc_fset_p(hn, args, fn_sigs))) {
            return xa_air_l_rcc_push_set_args(args, rem);
          } else if (al_truthy(xa_sb_has_p(hn0, pm))) {
            return xa_air_l_rcc_push_call_args(args, xa_sb_get_val(hn0, pm), rem);
          } else {
            return xa_air_l_rcc_push_none(args, rem);
          }
        }(),
        p,
        rraw,
        fpar,
        pm,
        fn_sigs
      );
    }
  }
}

/// True for a 3-argument `f64-vec-set` / `f32-vec-set` builtin call, whose lane value H->L lowering stores unboxed
/// (the packed setter's cold path re-boxes it), so a raw `f64` parameter in that position needs no box.
[[nodiscard]] AlVal xa_air_l_rcc_fset_p(auto hn, auto args, auto fn_sigs) {
  return ((al_equal(hn, "f64-vec-set") ||
      al_equal(hn, "f32-vec-set") ||
      al_equal(hn, "ffi-write-f64") ||
      al_equal(hn, "ffi-write-f32")) &&
    (!(al_truthy(xa_sb_has_p(hn, fn_sigs)))) &&
    al_is_pair(args) &&
    al_is_pair(al_tail(args)) &&
    al_is_pair(al_tail(al_tail(args))) &&
    al_is_null(al_tail(al_tail(al_tail(args)))));
}

/// Push the operands of a packed f64/f32 setter: the vector and index with context 'none, the lane value 'f64.
[[nodiscard]] AlVal xa_air_l_rcc_push_set_args(auto args, auto stk) {
  return al_cons(al_cons(al_nth(int64_t{2}, args), al_sym("f64")), al_cons(al_cons(al_head(args), al_sym("none")), al_cons(al_cons(al_nth(int64_t{1}, args), al_sym("none")), stk)));
}

/// Push every element of a list with context `ctx` (the branches of an `if`).
[[nodiscard]] AlVal xa_air_l_rcc_push_none_ctx(auto xs, auto ctx, auto stk) {
  if (al_is_pair(xs)) {
    return xa_air_l_rcc_push_none_ctx(al_tail(xs), ctx, al_cons(al_cons(al_head(xs), ctx), stk));
  } else {
    return stk;
  }
}

/// Proven-f64 parameter names of a function: the source names at the `f64` positions of `ptys`.
[[nodiscard]] AlVal xa_air_l_rcc_fpar(auto names, auto ptys, auto acc) {
  if (al_is_null(names) || al_is_null(ptys)) {
    return acc;
  } else {
    return xa_air_l_rcc_fpar(
      al_tail(names),
      al_tail(ptys),
      al_if((al_equal(al_head(ptys), "f64") && al_is_str(al_head(names))), [&]() { return xa_sb_put(al_head(names), true, acc); }, [&]() { return acc; })
    );
  }
}

/// Re-check each raw position of one function's representation list; returns the new list.
[[nodiscard]] AlVal xa_air_l_rcc_recheck(auto names, auto ptys, auto body, auto rraw, auto fpar, auto pm, auto fn_sigs, auto acc) {
  if (al_is_null(ptys)) {
    return al_reverse(acc);
  } else {
    const auto ok = al_or(
      (!(al_equal(al_head(ptys), "f64"))),
      [&]() -> AlVal {
        return xa_air_l_rcc_uses_ok_p(
          xa_air_l_rcc_push_body(body, al_sym("tail"), nullptr),
          al_head(names),
          rraw,
          fpar,
          pm,
          fn_sigs
        );
      }
    );
    return xa_air_l_rcc_recheck(
      al_tail(names),
      al_tail(ptys),
      body,
      rraw,
      fpar,
      pm,
      fn_sigs,
      al_cons(al_if(al_truthy(ok), [&]() { return al_head(ptys); }, [&]() { return "val"; }), acc)
    );
  }
}

/// One pass of the raw-parameter profitability fixpoint over `defs`; returns `(pm . changed)`.
[[nodiscard]] AlVal xa_air_l_rcc_param_pass(auto defs, auto pm0, auto pm, auto rset, auto fpars, auto fn_sigs, auto changed) {
  if (al_is_null(defs)) {
    return al_cons(pm, changed);
  } else {
    const auto d = al_head(defs);
    const auto nm = al_nth(int64_t{0}, d);
    const auto ptys = al_if(al_is_str(nm), [&]() { return xa_sb_get_val(nm, pm); }, [&]() { return nullptr; });
    if (al_is_null(ptys)) {
      return xa_air_l_rcc_param_pass(al_tail(defs), pm0, pm, rset, fpars, fn_sigs, changed);
    } else {
      const auto np = xa_air_l_rcc_recheck(
        al_nth(int64_t{9}, d),
        ptys,
        al_nth(int64_t{4}, d),
        xa_sb_has_p(nm, rset),
        xa_sb_get_val(nm, fpars),
        pm,
        fn_sigs,
        nullptr
      );
      const auto same = al_equal(np, ptys);
      return xa_air_l_rcc_param_pass(
        al_tail(defs),
        pm0,
        [&]() -> AlVal {
          if (al_truthy(same)) {
            return pm;
          } else if (al_truthy(xa_air_l_rcc_any_f64_p(np))) {
            return xa_sb_put(nm, np, pm);
          } else {
            return al_del(pm, nm);
          }
        }(),
        rset,
        fpars,
        fn_sigs,
        al_or(changed, [&]() -> AlVal { return (!al_truthy(same)); })
      );
    }
  }
}

/// Greatest fixpoint of raw parameter positions (bounded; on exhaustion no parameter is raw).
[[nodiscard]] AlVal xa_air_l_rcc_param_fix(auto defs, auto pm, auto rset, auto fpars, auto fn_sigs, auto iters) {
  if (al_len(pm) == int64_t{0}) {
    return pm;
  } else if (iters <= int64_t{0}) {
    return AlMap{};
  } else {
    const auto r = xa_air_l_rcc_param_pass(defs, pm, pm, rset, fpars, fn_sigs, nullptr);
    if (al_truthy(al_tail(r))) {
      return xa_air_l_rcc_param_fix(
        defs,
        al_head(r),
        rset,
        fpars,
        fn_sigs,
        al_fx_sub(iters, int64_t{1})
      );
    } else {
      return al_head(r);
    }
  }
}

/// Statically-f64 name sets of every function in `pm`: its proven-f64 parameters plus the let-bound names
/// xa-air-l-rcc-let-fpar finds through select chains up to 32 locals deep (a 4-way heap sift-down tournament is 6 deep).
[[nodiscard]] AlVal xa_air_l_rcc_fpars(auto defs, auto pm, auto fn_sigs, auto acc) {
  if (al_is_null(defs)) {
    return acc;
  } else {
    const auto d = al_head(defs);
    const auto nm = al_nth(int64_t{0}, d);
    const auto ptys = al_if(al_is_str(nm), [&]() { return xa_sb_get_val(nm, pm); }, [&]() { return nullptr; });
    return xa_air_l_rcc_fpars(
      al_tail(defs),
      pm,
      fn_sigs,
      [&]() -> AlVal {
        if (al_is_null(ptys)) {
          return acc;
        } else {
          return xa_sb_put(
            nm,
            xa_air_l_rcc_let_fpar(
              al_nth(int64_t{4}, d),
              xa_air_l_rcc_fpar(al_nth(int64_t{9}, d), ptys, AlMap{}),
              fn_sigs,
              int64_t{32}
            ),
            acc
          );
        }
      }()
    );
  }
}

/// `fpar` plus the `let` / `let*` names of `body` every binding of which is statically an f64 (an f64 builtin result, a
/// name already in the set, or an `if` / `cond` / `let` all of whose tails are), so a binary f64 operand paired with
/// such a local counts as an unboxed use. A bounded fixpoint follows chains of such locals one link per pass, stopping at
/// a pass that adds nothing; a name bound anywhere to something else stays out. Only profitability depends on it.
[[nodiscard]] AlVal xa_air_l_rcc_let_fpar(auto body, auto fpar, auto fn_sigs, int64_t iters) {
  const auto r = xa_air_l_rcc_let_scan(al_list(body), fpar, fn_sigs, AlMap{}, AlMap{});
  const auto nf = xa_air_l_rcc_let_merge(al_map_keys(al_head(r)), al_tail(r), fpar);
  if ((iters <= int64_t{0}) || (al_len(nf) == al_len(fpar))) {
    return nf;
  } else {
    return xa_air_l_rcc_let_fpar(body, nf, fn_sigs, al_fx_sub(iters, int64_t{1}));
  }
}

/// Adds the names of `ks` absent from `bad` to `fpar`.
[[nodiscard]] AlVal xa_air_l_rcc_let_merge(auto ks, auto bad, auto fpar) {
  if (al_is_null(ks)) {
    return fpar;
  } else if (al_truthy(xa_sb_has_p(al_head(ks), bad))) {
    return xa_air_l_rcc_let_merge(al_tail(ks), bad, fpar);
  } else {
    return xa_air_l_rcc_let_merge(al_tail(ks), bad, xa_sb_put(al_head(ks), true, fpar));
  }
}

/// Worklist walk over expressions `stk` classifying every `let` / `let*` binding name as statically f64 (`good`) or
/// not (`bad`); returns `(good . bad)`.
[[nodiscard]] AlVal xa_air_l_rcc_let_scan(auto stk, auto fpar, auto fn_sigs, auto good, auto bad) {
  if (al_is_null(stk)) {
    return al_cons(good, bad);
  } else {
    const auto e = al_head(stk);
    const auto hn = al_if((al_is_pair(e) && al_is_sym(al_head(e))), [&]() { return al_str(al_head(e)); }, [&]() { return ""; });
    if (!al_is_pair(e)) {
      return xa_air_l_rcc_let_scan(al_tail(stk), fpar, fn_sigs, good, bad);
    } else if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
      return xa_air_l_rcc_let_scan(al_tail(stk), fpar, fn_sigs, good, bad);
    } else if ((al_equal(hn, "let") || al_equal(hn, "let*")) &&
      al_is_pair(al_tail(e)) &&
      al_truthy(xa_air_proper_list_p(al_head(al_tail(e))))) {
      const auto r = xa_air_l_rcc_let_binds(
        al_head(al_tail(e)),
        fpar,
        fn_sigs,
        good,
        bad,
        al_tail(al_tail(e)),
        al_tail(stk)
      );
      return xa_air_l_rcc_let_scan(
        al_nth(int64_t{2}, r),
        fpar,
        fn_sigs,
        al_nth(int64_t{0}, r),
        al_nth(int64_t{1}, r)
      );
    } else {
      return xa_air_l_rcc_let_scan(xa_air_l_rcc_push_all(e, al_tail(stk)), fpar, fn_sigs, good, bad);
    }
  }
}

/// Classifies the bindings `bs` of one `let` (see xa-air-l-rcc-let-scan), pushing their inits and the body forms `body`
/// onto `stk`; returns `(good bad stk)`.
[[nodiscard]] AlVal xa_air_l_rcc_let_binds(auto bs, auto fpar, auto fn_sigs, auto good, auto bad, auto body, auto stk) {
  if (!al_is_pair(bs)) {
    return al_list(good, bad, xa_air_l_rcc_push_all(body, stk));
  } else {
    const auto b = al_head(bs);
    const auto v = [&]() -> AlVal {
      if (al_is_sym(b)) {
        return b;
      } else if (al_is_pair(b) && al_is_pair(al_head(b))) {
        return al_head(al_head(b));
      } else if (al_is_pair(b)) {
        return al_head(b);
      } else {
        return nullptr;
      }
    }();
    const auto nm = al_if(al_is_sym(v), [&]() { return al_str(v); }, [&]() { return nullptr; });
    const auto init = al_if((al_is_pair(b) && al_is_pair(al_tail(b))), [&]() { return al_head(al_tail(b)); }, [&]() { return nullptr; });
    const auto ok = al_and(
      (!al_is_null(nm)),
      [&]() -> AlVal {
        return al_and(
          al_is_pair(b),
          [&]() -> AlVal {
            return al_and(
              al_is_pair(al_tail(b)),
              [&]() -> AlVal {
                return xa_air_l_rcc_known_f64_tails_p(al_list(init), fpar, fn_sigs);
              }
            );
          }
        );
      }
    );
    return xa_air_l_rcc_let_binds(
      al_tail(bs),
      fpar,
      fn_sigs,
      al_if((al_truthy(ok) && (!al_is_null(nm))), [&]() { return xa_sb_put(nm, true, good); }, [&]() { return good; }),
      al_if(((!al_truthy(ok)) && (!al_is_null(nm))), [&]() { return xa_sb_put(nm, true, bad); }, [&]() { return bad; }),
      body,
      al_if(al_is_pair(b), [&]() { return xa_air_l_rcc_push_all(al_tail(b), stk); }, [&]() { return stk; })
    );
  }
}

/// Pushes every element of a (possibly improper) list onto `stk`.
[[nodiscard]] AlVal xa_air_l_rcc_push_all(auto xs, auto stk) {
  if (al_is_pair(xs)) {
    return xa_air_l_rcc_push_all(al_tail(xs), al_cons(al_head(xs), stk));
  } else {
    return stk;
  }
}

/// Attach `(ptys . rty)` to the signature of every function with a raw parameter or a raw return.
[[nodiscard]] AlVal xa_air_l_rcc_attach(auto names, auto pm, auto rset, auto arities, auto fn_sigs) {
  if (al_is_null(names)) {
    return fn_sigs;
  } else {
    const auto nm = al_head(names);
    const auto sig = xa_sb_get_val(nm, fn_sigs);
    const auto ptys0 = xa_sb_get_val(nm, pm);
    const auto ptys = al_if(al_is_null(ptys0), [&]() { return xa_air_l_n_vals(xa_sb_get_val(nm, arities), nullptr); }, [&]() { return ptys0; });
    const auto rty = (al_truthy(xa_sb_has_p(nm, rset)) ? "f64" : "val");
    return xa_air_l_rcc_attach(
      al_tail(names),
      pm,
      rset,
      arities,
      [&]() -> AlVal {
        if ((!al_is_pair(sig)) || (xa_list_len(sig) < int64_t{5})) {
          return fn_sigs;
        } else {
          return xa_sb_put(
            nm,
            al_list(
              al_nth(int64_t{0}, sig),
              al_nth(int64_t{1}, sig),
              al_nth(int64_t{2}, sig),
              al_nth(int64_t{3}, sig),
              al_nth(int64_t{4}, sig),
              al_cons(ptys, rty)
            ),
            fn_sigs
          );
        }
      }()
    );
  }
}

/// Arity map of definitions.
[[nodiscard]] AlVal xa_air_l_rcc_arities(auto defs, auto acc) {
  if (al_is_null(defs)) {
    return acc;
  } else {
    return xa_air_l_rcc_arities(
      al_tail(defs),
      [&]() -> AlVal {
        if (al_is_str(al_nth(int64_t{0}, al_head(defs)))) {
          return xa_sb_put(
            al_nth(int64_t{0}, al_head(defs)),
            xa_list_len(al_nth(int64_t{1}, al_head(defs))),
            acc
          );
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Choose the unboxed-f64 representations (original definitions `defs`, final closed-world context `ctx`, at most
/// `fcap` raw parameters per function) and return the updated signature table.
[[nodiscard]] AlVal xa_air_l_rcc_apply(auto defs, auto ctx, auto fcap, auto fn_sigs) {
  const auto sr = xa_air_l_rcc_seed(defs, ctx, AlMap{}, AlMap{});
  const auto pmu = al_head(sr);
  const auto pm0 = xa_air_l_rcc_cap_map(al_map_keys(pmu), pmu, fcap, AlMap{});
  const auto rset0 = al_tail(sr);
  const auto rset = [&]() -> AlVal {
    if (al_len(rset0) == int64_t{0}) {
      return rset0;
    } else {
      return xa_air_l_rcc_ret_fix(
        xa_air_l_rcc_tail_map(defs, rset0, xa_air_l_dual_skip(ctx), AlMap{}),
        rset0,
        al_fx_add(al_len(rset0), int64_t{2})
      );
    }
  }();
  const auto pm = [&]() -> AlVal {
    if (al_len(pm0) == int64_t{0}) {
      return pm0;
    } else {
      const auto pdefs = xa_air_l_rcc_filter_defs(defs, pmu, nullptr);
      return xa_air_l_rcc_param_fix(
        pdefs,
        pm0,
        rset,
        xa_air_l_rcc_fpars(pdefs, pmu, fn_sigs, AlMap{}),
        fn_sigs,
        al_fx_add(al_len(pm0), int64_t{8})
      );
    }
  }();
  const auto names = xa_air_l_rcc_union(al_map_keys(pm), rset);
  if (al_is_null(names)) {
    return fn_sigs;
  } else {
    return xa_air_l_rcc_attach_direct(names, pm, rset, fn_sigs);
  }
}

/// Names of `xs` plus the keys of `m` not already in `xs`.
[[nodiscard]] AlVal xa_air_l_rcc_union(auto xs, auto m) {
  return xa_air_l_rcc_union_loop(al_map_keys(m), xa_air_l_rcc_name_set(xs, AlMap{}), xs);
}

/// Set of names.
[[nodiscard]] AlVal xa_air_l_rcc_name_set(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xa_air_l_rcc_name_set(al_tail(xs), xa_sb_put(al_head(xs), true, acc));
  }
}

/// Append the names not in `seen`.
[[nodiscard]] AlVal xa_air_l_rcc_union_loop(auto ks, auto seen, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else if (al_truthy(xa_sb_has_p(al_head(ks), seen))) {
    return xa_air_l_rcc_union_loop(al_tail(ks), seen, acc);
  } else {
    return xa_air_l_rcc_union_loop(
      al_tail(ks),
      xa_sb_put(al_head(ks), true, seen),
      al_cons(al_head(ks), acc)
    );
  }
}

/// The `(ptys . rty)` representation of function `nm` in `fn-sigs`, or nil for the boxed convention.
[[nodiscard]] AlVal xa_air_l_rcc_of(auto nm, auto fn_sigs) {
  const auto sig = al_if(al_is_str(nm), [&]() { return xa_sb_get_val(nm, fn_sigs); }, [&]() { return nullptr; });
  if (al_is_pair(sig) && (xa_list_len(sig) > int64_t{5})) {
    return al_nth(int64_t{5}, sig);
  } else {
    return nullptr;
  }
}

/// True when at least one non-entry definition carries a single-value return guard eligible for return-guard elision.
[[nodiscard]] AlVal xa_air_l_cw_any_retguard_p(auto defs, auto tfn) {
  if (al_is_null(defs)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto d = al_head(defs);
    return (al_is_null(al_nth(int64_t{5}, d)) &&
      (!(al_equal(al_nth(int64_t{0}, d), tfn))) &&
      al_equal(al_nth(int64_t{2}, d), int64_t{1}) &&
      al_is_pair(al_nth(int64_t{7}, d)) &&
      al_is_null(al_tail(al_nth(int64_t{7}, d))));
  }())) {
    return true;
  } else {
    return xa_air_l_cw_any_retguard_p(al_tail(defs), tfn);
  }
}

/// Closed-world guard elision and dual entries over resolved `(fn-sigs defs)`: off under `--trace` and `--no-typecheck`.
[[nodiscard]] AlVal xa_air_l_cw_apply(auto sd, auto cmod, auto tfn) {
  const auto fn_sigs = al_if(al_truthy(xa_tgt_wasm_p(xa_cmod_target_desc(cmod))), [&]() { return xa_sb_put(" ?wasm", true, al_nth(int64_t{0}, sd)); }, [&]() { return al_nth(int64_t{0}, sd); });
  const auto defs = al_nth(int64_t{1}, sd);
  if ((!al_is_null(xa_cmod_trace_fn(cmod))) || al_truthy(xa_cmod_no_typecheck_p(cmod))) {
    return al_list(fn_sigs, xa_vlin_sv_strip_defs(defs, cmod));
  } else {
    const auto locals = xa_cmod_xcmlocals(cmod);
    const auto exports = xa_air_l_cw_export_set(xa_cmod_xcmexports(cmod), AlMap{});
    const auto cands0 = xa_air_l_cw_cands(defs, locals, exports, tfn, AlMap{});
    const auto dset = al_if(al_truthy(xa_air_l_dual_on_p(cmod)), [&]() { return xa_air_l_dual_cands(defs, locals, exports, fn_sigs, cmod, tfn, cands0, AlMap{}); }, [&]() { return AlMap{}; });
    const auto cands = xa_air_l_dual_merge(al_map_keys(dset), dset, cands0);
    if ((al_len(cands) == int64_t{0}) && (!(al_truthy(xa_air_l_cw_any_retguard_p(defs, tfn))))) {
      return al_list(fn_sigs, xa_vlin_sv_strip_defs(defs, cmod));
    } else {
      const auto sqs = xa_air_l_cw_setq_sets(defs, nullptr);
      const auto sr = xa_air_l_cwh_solve_fast(
        defs,
        sqs,
        cands,
        fn_sigs,
        xa_cwh_elig(defs, locals, exports, tfn, AlMap{})
      );
      const auto res = [&]() -> AlVal {
        if (al_len(dset) > int64_t{0}) {
          return xa_air_l_dual_finish(defs, sqs, sr, dset, fn_sigs, cmod, tfn);
        } else {
          return al_list(
            xa_air_l_rcc_apply(defs, al_head(sr), xa_air_l_rcc_fp_cap(cmod), fn_sigs),
            xa_cwh_apply_defs(
              xa_air_l_cw_rewrite_defs(defs, al_head(sr), al_tail(sr), cmod, tfn, nullptr),
              sqs,
              al_at_c<10>(al_head(sr)),
              nullptr
            )
          );
        }
      }();
      return al_cons(al_put(al_head(res), int64_t{0}, xa_air_l_cw_setq_map(defs, sqs, AlMap{})), al_tail(res));
    }
  }
}

/// True for a single return guard descriptor the inline accessor can test without trapping: none, or one descriptor
/// `xa-air-l-sacc-gk-ok-p` accepts.
[[nodiscard]] AlVal xa_air_l_sacc_rg_ok_p(auto rgs) {
  if (al_is_null(rgs)) {
    return true;
  } else if (!al_is_pair(rgs)) {
    return nullptr;
  } else if (!al_is_null(al_tail(rgs))) {
    return nullptr;
  } else {
    return xa_air_l_sacc_gk_ok_p(al_head(rgs));
  }
}

/// True for a field guard descriptor that the non-trapping test (`xa-air-l-emit-guard-test-br`) and the trapping guard
/// (`xa-air-l-emit-one-retguard-nonopt`) both lower to the accessor's own return check: an `h.is`-testable kind, `int`
/// or `num`, a boxed or raw struct, an ADT, a `pvec`, a tuple, a typed length-indexed vector, a singleton symbol, or a
/// nullable or union of such descriptors. An untestable kind name stays excluded (the two forms would disagree).
[[nodiscard]] AlVal xa_air_l_sacc_gk_ok_p(auto gk) {
  if (al_is_str(gk)) {
    return al_or(
      xa_air_l_gk_int_p(gk),
      [&]() -> AlVal {
        return xa_air_l_kind_testable_p(xa_air_l_gk_expand(gk));
      }
    );
  } else if (!al_is_pair(gk)) {
    return nullptr;
  } else if (al_truthy(xa_air_l_gk_or_p(gk))) {
    return xa_air_l_sacc_gks_ok_p(al_tail(gk));
  } else if (al_eq(al_head(gk), al_sym("opt"))) {
    return xa_air_l_sacc_gk_ok_p(xa_air_l_gk_opt_inner(gk));
  } else {
    return al_or(
      al_eq(al_head(gk), al_sym("struct")),
      [&]() -> AlVal {
        return al_or(
          al_eq(al_head(gk), al_sym("raw-f64-struct")),
          [&]() -> AlVal {
            return al_or(
              al_eq(al_head(gk), al_sym("raw-i64-struct")),
              [&]() -> AlVal {
                return al_or(
                  al_eq(al_head(gk), al_sym("adt")),
                  [&]() -> AlVal {
                    return al_or(
                      al_eq(al_head(gk), al_sym("pvec")),
                      [&]() -> AlVal {
                        return al_or(
                          al_eq(al_head(gk), al_sym("tup")),
                          [&]() -> AlVal {
                            return al_or(xa_air_l_gk_tvec_p(gk), [&]() -> AlVal { return xa_air_l_gk_symlit_p(gk); });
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
}

/// True when every member of a union guard's (proper) member list passes `xa-air-l-sacc-gk-ok-p`.
[[nodiscard]] AlVal xa_air_l_sacc_gks_ok_p(auto ms) {
  if (al_is_null(ms)) {
    return true;
  } else if (!al_is_pair(ms)) {
    return nullptr;
  } else if (al_truthy(xa_air_l_sacc_gk_ok_p(al_head(ms)))) {
    return xa_air_l_sacc_gks_ok_p(al_tail(ms));
  } else {
    return nullptr;
  }
}

/// Field slot `k` when the single-form body `body` of a one-parameter definition is `(vec-ref p k)` on its parameter
/// `p` (the builtin, unshadowed by a definition or the parameter of that name) with a fixnum literal `k`, else nil.
[[nodiscard]] AlVal xa_air_l_sacc_body_slot(auto params, auto body, auto fn_sigs) {
  if ((!al_is_pair(params)) ||
    (!al_is_null(al_tail(params))) ||
    (!al_is_pair(body)) ||
    (!al_is_null(al_tail(body)))) {
    return nullptr;
  } else {
    const auto e = al_head(body);
    if (al_truthy(xa_air_proper_list_p(e)) &&
      (xa_list_len(e) == int64_t{3}) &&
      al_is_sym(al_head(e)) &&
      al_is_sym(al_nth(int64_t{1}, e)) &&
      al_eq(al_nth(int64_t{1}, e), al_head(params)) &&
      (!(al_eq(al_head(e), al_head(params)))) &&
      al_is_int(al_nth(int64_t{2}, e)) &&
      (!(al_is_f64(al_nth(int64_t{2}, e)))) &&
      al_truthy(xa_air_l_fixnum_fits(al_nth(int64_t{2}, e)))) {
      const auto hn = al_str(al_head(e));
      if ((al_equal(hn, "vec-ref") && (!(al_truthy(xa_sb_has_p(hn, fn_sigs))))) ||
        (al_truthy(xa_bi_alias_p(hn)) && al_equal(xa_bi_name(hn), "vec-ref"))) {
        return al_nth(int64_t{2}, e);
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Accessor descriptor `(k nf tag rguards)` of scanned definition `d`, or nil when it is not an inlinable boxed struct
/// field accessor (one struct parameter, `(vec-ref p k)` body with `1 <= k <= nf`, one pure return, no raw convention).
[[nodiscard]] AlVal xa_air_l_sacc_entry(auto d, auto fn_sigs, auto cmod) {
  const auto fname = al_nth(int64_t{0}, d);
  const auto fhit = xa_sb_get(fname, xa_cmod_xcmfuns(cmod));
  const auto ftypes = al_head(xa_cmod_typtbl(cmod));
  const auto thit = al_if(al_is_null(ftypes), [&]() { return nullptr; }, [&]() { return xa_sb_get(fname, ftypes); });
  const auto sig = xa_sb_get_val(fname, fn_sigs);
  const auto k = [&]() -> AlVal {
    if (al_is_null(fhit)) {
      return nullptr;
    } else {
      return xa_air_l_sacc_body_slot(
        al_nth(int64_t{2}, al_tail(fhit)),
        al_nth(int64_t{3}, al_tail(fhit)),
        fn_sigs
      );
    }
  }();
  const auto pts = al_if(al_is_null(thit), [&]() { return nullptr; }, [&]() { return al_head(al_tail(thit)); });
  const auto desc = al_if((al_is_pair(pts) && al_is_null(al_tail(pts))), [&]() { return xa_air_l_cmod_struct_ret_guard(al_head(pts), cmod); }, [&]() { return nullptr; });
  if (al_is_int(k) &&
    al_is_pair(desc) &&
    al_eq(al_head(desc), al_sym("struct")) &&
    (k >= int64_t{1}) &&
    (k <= al_nth(int64_t{1}, desc)) &&
    al_is_null(al_nth(int64_t{5}, d)) &&
    (xa_list_len(al_nth(int64_t{1}, d)) == int64_t{1}) &&
    al_equal(al_nth(int64_t{2}, d), int64_t{1}) &&
    al_is_pair(sig) &&
    (xa_list_len(sig) <= int64_t{6}) &&
    al_equal(al_nth(int64_t{1}, sig), int64_t{1}) &&
    al_equal(al_nth(int64_t{2}, sig), int64_t{0}) &&
    al_is_null(xa_air_l_nth_or_nil(sig, int64_t{5})) &&
    al_truthy(xa_air_l_sacc_rg_ok_p(al_nth(int64_t{7}, d)))) {
    return al_list(k, al_nth(int64_t{1}, desc), al_nth(int64_t{2}, desc), al_nth(int64_t{7}, d));
  } else {
    return nullptr;
  }
}

/// Mark the signature of every inlinable boxed struct field accessor among `defs` with its descriptor.
[[nodiscard]] AlVal xa_air_l_sacc_sigs(auto defs, auto fn_sigs, auto cmod) {
  if (al_is_null(defs)) {
    return fn_sigs;
  } else {
    const auto e = xa_air_l_sacc_entry(al_head(defs), fn_sigs, cmod);
    const auto nm = al_nth(int64_t{0}, al_head(defs));
    const auto sig = al_if(al_is_null(e), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(nm, fn_sigs); });
    return xa_air_l_sacc_sigs(
      al_tail(defs),
      [&]() -> AlVal {
        if (al_is_null(e)) {
          return fn_sigs;
        } else {
          return xa_sb_put(
            nm,
            al_list(
              al_nth(int64_t{0}, sig),
              al_nth(int64_t{1}, sig),
              al_nth(int64_t{2}, sig),
              al_nth(int64_t{3}, sig),
              xa_air_l_nth_or_nil(sig, int64_t{4}),
              nullptr,
              al_sym("sacc"),
              e
            ),
            fn_sigs
          );
        }
      }(),
      cmod
    );
  }
}

/// Add -O2 accessor descriptors to the `(fn-sigs defs)` scan result; unchanged without -O2 or types, and in
/// instrumented builds (`--trace`, `--profile`, `--check-contracts`), which keep every call as written.
[[nodiscard]] AlVal xa_air_l_sacc_apply(auto sd, auto cmod) {
  if ((!al_truthy(xa_cmod_o2_p(cmod))) ||
    al_is_null(xa_cmod_typtbl(cmod)) ||
    (!al_is_null(xa_cmod_trace_fn(cmod))) ||
    al_truthy(xa_cmod_no_typecheck_p(cmod)) ||
    (!al_is_null(xa_cmod_xcmprof(cmod))) ||
    al_truthy(xa_cmod_contracts_p(cmod))) {
    return sd;
  } else {
    return al_list(
      xa_air_l_sacc_sigs(al_nth(int64_t{1}, sd), al_nth(int64_t{0}, sd), cmod),
      al_nth(int64_t{1}, sd)
    );
  }
}

/// Attach the `-O2` inter-procedural length facts (`bcetbl`, see `xa-o2-bce-rel-merge`) to the parameters of each
/// `def-` definition they hold for: `(range 0 MAX-FIXNUM)` on a parameter every call passes a non-negative fixnum,
/// `(len-is K)` on one every call passes exactly `K` elements, and one `(len-class "cI")` per group of parameters
/// every call passes equally long values. The facts reach the entry parameters and their `body_0` copies, and every
/// self call (the back edge into either) is one of the calls the analysis checked, so they hold on every entry.
[[nodiscard]] AlVal xa_air_l_bce_apply(auto sd, auto cmod) {
  const auto bt = al_if(al_truthy(xa_cmod_o2_p(cmod)), [&]() { return xa_lintbl_bce(xa_cmod_lintbl(cmod)); }, [&]() { return nullptr; });
  if (al_is_null(bt)) {
    return sd;
  } else {
    return al_list(al_nth(int64_t{0}, sd), xa_air_l_bce_defs(al_nth(int64_t{1}, sd), bt, nullptr));
  }
}

/// Rebuild every definition record that has a `bcetbl` entry.
[[nodiscard]] AlVal xa_air_l_bce_defs(auto defs, auto bt, auto acc) {
  if (al_is_null(defs)) {
    return al_reverse(acc);
  } else {
    const auto d = al_head(defs);
    const auto ent = al_if((al_is_pair(d) && al_is_str(al_nth(int64_t{0}, d))), [&]() { return xa_sb_get_val(al_nth(int64_t{0}, d), bt); }, [&]() { return nullptr; });
    return xa_air_l_bce_defs(
      al_tail(defs),
      bt,
      al_cons(al_if(al_is_pair(ent), [&]() { return xa_air_l_bce_def(d, ent); }, [&]() { return d; }), acc)
    );
  }
}

/// One definition record with its parameter specs (slot 1) extended by entry `(ge0s lelens eqls lenks)`.
[[nodiscard]] AlVal xa_air_l_bce_def(auto d, auto ent) {
  const auto groups = xa_air_l_bce_classes(al_nth(int64_t{2}, ent), nullptr);
  return al_cons(al_nth(int64_t{0}, d), al_cons(xa_air_l_bce_params(
    al_nth(int64_t{1}, d),
    al_nth(int64_t{0}, ent),
    al_nth(int64_t{3}, ent),
    groups,
    nullptr
  ), al_tail(al_tail(d))));
}

/// Group the parameter names linked by equal-length pairs `prs` into disjoint, transitively closed classes.
[[nodiscard]] AlVal xa_air_l_bce_classes(auto prs, auto groups) {
  if (al_is_null(prs)) {
    return groups;
  } else {
    return xa_air_l_bce_classes(
      al_tail(prs),
      xa_air_l_bce_link(al_head(al_head(prs)), al_tail(al_head(prs)), groups)
    );
  }
}

/// Merge the classes of names `a` and `b`.
[[nodiscard]] AlVal xa_air_l_bce_link(auto a, auto b, auto groups) {
  const auto ga = xa_air_l_bce_group_of(a, groups);
  const auto gb = xa_air_l_bce_group_of(b, groups);
  if ((!al_is_null(ga)) && al_equal(ga, gb)) {
    return groups;
  } else {
    return al_cons(xa_air_h2l_bce_union(
      al_if(al_is_null(ga), [&]() { return al_list(a); }, [&]() { return ga; }),
      al_if(al_is_null(gb), [&]() { return al_list(b); }, [&]() { return gb; })
    ), xa_air_l_bce_drop_groups(groups, ga, gb, nullptr));
  }
}

/// The class containing `nm`, else nil.
[[nodiscard]] AlVal xa_air_l_bce_group_of(auto nm, auto groups) {
  if (al_is_null(groups)) {
    return nullptr;
  } else if (al_truthy(xa_air_h2l_bce_mem_p(nm, al_head(groups)))) {
    return al_head(groups);
  } else {
    return xa_air_l_bce_group_of(nm, al_tail(groups));
  }
}

/// `groups` without classes `ga` and `gb`.
[[nodiscard]] AlVal xa_air_l_bce_drop_groups(auto groups, auto ga, auto gb, auto acc) {
  if (al_is_null(groups)) {
    return al_reverse(acc);
  } else if (al_equal(al_head(groups), ga) || al_equal(al_head(groups), gb)) {
    return xa_air_l_bce_drop_groups(al_tail(groups), ga, gb, acc);
  } else {
    return xa_air_l_bce_drop_groups(al_tail(groups), ga, gb, al_cons(al_head(groups), acc));
  }
}

/// Index of the class containing `nm` in `groups`, else nil.
[[nodiscard]] AlVal xa_air_l_bce_group_idx(auto nm, auto groups, auto i) {
  if (al_is_null(groups)) {
    return nullptr;
  } else if (al_truthy(xa_air_h2l_bce_mem_p(nm, al_head(groups)))) {
    return i;
  } else {
    return xa_air_l_bce_group_idx(nm, al_tail(groups), al_fx_add(i, int64_t{1}));
  }
}

/// Value paired with name `nm` in an association list of `(name . value)` cells, else nil.
[[nodiscard]] AlVal xa_air_l_bce_assoc(auto nm, auto al) {
  if (al_is_null(al)) {
    return nullptr;
  } else if (al_equal(al_head(al_head(al)), nm)) {
    return al_tail(al_head(al));
  } else {
    return xa_air_l_bce_assoc(nm, al_tail(al));
  }
}

/// Parameter specs `(name type facts)` with the facts of each name added.
[[nodiscard]] AlVal xa_air_l_bce_params(auto ps, auto ge0s, auto lenks, auto groups, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(ps);
    const auto pn = al_if(al_is_pair(p), [&]() { return xa_air_ident_str(al_nth(int64_t{0}, p)); }, [&]() { return nullptr; });
    const auto f0 = al_if((al_is_pair(p) && al_is_pair(al_tail(p)) && al_is_pair(al_tail(al_tail(p)))), [&]() { return al_nth(int64_t{2}, p); }, [&]() { return nullptr; });
    const auto lk = al_if(al_is_str(pn), [&]() { return xa_air_l_bce_assoc(pn, lenks); }, [&]() { return nullptr; });
    const auto gi = al_if(al_is_str(pn), [&]() { return xa_air_l_bce_group_idx(pn, groups, int64_t{0}); }, [&]() { return nullptr; });
    const auto f1 = al_if((al_is_str(pn) && al_truthy(xa_air_h2l_bce_mem_p(pn, ge0s))), [&]() { return al_cons(al_list("range", int64_t{0}, int64_t{1152921504606846975LL}), f0); }, [&]() { return f0; });
    const auto f2 = al_if(al_is_int(lk), [&]() { return al_cons(al_list("len-is", lk), f1); }, [&]() { return f1; });
    const auto f3 = al_if(al_is_int(gi), [&]() { return al_cons(al_list("len-class", al_cat("c", al_str(gi))), f2); }, [&]() { return f2; });
    return xa_air_l_bce_params(
      al_tail(ps),
      ge0s,
      lenks,
      groups,
      al_cons(al_if((al_eq(f3, f0) || (!al_is_pair(al_tail(p)))), [&]() { return p; }, [&]() { return al_list(al_nth(int64_t{0}, p), al_nth(int64_t{1}, p), f3); }), acc)
    );
  }
}

/// Extract function definitions and top-level forms from a compiler module (`cmod`), append `xa_main`,
/// and resolve return arities.
[[nodiscard]] AlVal xa_air_l_scan_cmod(auto cmod0, auto top_fn, auto ext_sigs) {
  const auto cmod = xa_bor_cmod_with_ext(xa_rec_cmod_add_preds(xa_rstl_lower_cmod(cmod0)));
  const auto tfn = [&]() -> AlVal {
    if (al_is_null(top_fn)) {
      return "xa_main";
    } else if (al_is_str(top_fn) && (al_len(top_fn) > int64_t{0})) {
      return top_fn;
    } else {
      const auto ts = xa_air_ident_str(top_fn);
      if (al_is_str(ts)) {
        return ts;
      } else {
        return "xa_main";
      }
    }
  }();
  const auto tt = xa_cmod_typtbl(cmod);
  const auto ftypes = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(tt); });
  const auto ffi = xa_cmod_ffi(cmod);
  const auto exts = al_if(al_is_pair(ffi), [&]() { return al_head(ffi); }, [&]() { return nullptr; });
  const auto sigs_seed = xa_air_l_cmod_add_externs(
    exts,
    al_if(al_is_null(ext_sigs), [&]() { return AlMap{}; }, [&]() { return ext_sigs; })
  );
  const auto dr = xa_air_l_cmod_scan_defs_loop(
    xa_cmod_xcmfunord(cmod),
    xa_cmod_xcmfuns(cmod),
    cmod,
    ftypes,
    xa_cmod_fncaps(cmod),
    xa_cmod_trace_fn(cmod),
    sigs_seed,
    nullptr
  );
  if (al_truthy(xa_air_err_p(dr))) {
    return dr;
  } else {
    const auto fn_sigs0 = al_head(al_tail(dr));
    const auto defs_rev = al_tail(al_tail(dr));
    const auto tops = xa_cmod_xcmtops(cmod);
    const auto sr = al_if(al_is_null(tops), [&]() { return xa_air_ok(xa_air_l_resolve_retcnts(al_reverse(defs_rev), fn_sigs0)); }, [&]() { return xa_air_l_scan_top_loop(tops, fn_sigs0, defs_rev, nullptr, tfn); });
    if (al_truthy(xa_air_err_p(sr))) {
      return sr;
    } else {
      return xa_air_ok(
        xa_air_l_loop_opt_apply(
          xa_air_l_std_getor_apply(
            xa_air_l_sacc_apply(
              xa_air_l_bce_apply(xa_air_l_cw_apply(al_tail(sr), cmod, tfn), cmod),
              cmod
            ),
            cmod
          ),
          cmod
        )
      );
    }
  }
}

/// Marks every definition of an `-O2` module for the AIR-L loop pass (field 14: `'acr-preempt` under preemptive ACR,
/// else `t`, wasm32 included via SIMD128); lowering turns it into function attributes.
[[nodiscard]] AlVal xa_air_l_loop_opt_apply(auto sd, auto cmod) {
  const auto lo0 = al_and(
    xa_cmod_o2_p(cmod),
    [&]() -> AlVal {
      return al_if(al_truthy(xa_cmod_acr_preempt_p(cmod)), [&]() { return al_sym("acr-preempt"); }, [&]() { return true; });
    }
  );
  const auto lo = al_if((al_truthy(lo0) && al_truthy(xa_cmod_opt_size_p(cmod))), [&]() { return al_cons(al_sym("size"), lo0); }, [&]() { return lo0; });
  const auto fast = al_equal(xa_cmod_fp_contract_key(cmod), "fp-contract=fast");
  if (al_truthy(lo) || al_truthy(fast)) {
    return al_cons(al_nth(int64_t{0}, sd), al_cons(xa_air_l_loop_opt_defs(
      al_nth(int64_t{1}, sd),
      al_if(al_truthy(fast), [&]() { return al_cons(al_sym("fp-contract-fast"), lo); }, [&]() { return lo; }),
      nullptr
    ), al_tail(al_tail(sd))));
  } else {
    return sd;
  }
}

/// Tail-recursive definition loop of xa-air-l-loop-opt-apply.
[[nodiscard]] AlVal xa_air_l_loop_opt_defs(auto defs, auto tag, auto acc) {
  if (al_is_null(defs)) {
    return al_reverse(acc);
  } else {
    const auto d = al_head(defs);
    return xa_air_l_loop_opt_defs(
      al_tail(defs),
      tag,
      al_cons(al_append(xa_dws_pad13(
        d,
        int64_t{0},
        al_if((xa_list_len(d) > int64_t{13}), [&]() { return al_nth(int64_t{13}, d); }, [&]() { return nullptr; }),
        nullptr
      ), al_list(tag)), acc)
    );
  }
}

/// Determine module-wide `pureclop` for `cmod` lowering: true when requested because the capability
/// checker (`xa-check-fn-caps-mod`) already validated per-function `!dyn` requirements, so the
/// per-function declared-caps test in `xa-air-l-pure-clo-ok-p` is authoritative even when the
/// module has escaping effectful closures (`" ?xe " = 1`).
[[nodiscard]] AlVal xa_air_l_cmod_pure_clo_p([[maybe_unused]] auto cmod, auto pure_clo_verified) {
  return (!al_is_null(pure_clo_verified));
}

/// Lower an entire compiler module (`cmod`) into a target-independent AIR-H module with converged
/// interprocedural effects.
[[nodiscard]] AlVal xa_air_l_lower_mod_cmod_opts(auto cmod, auto top_fn, auto opts) {
  const auto op = xa_air_l_cmod_parse_opts(opts);
  const auto mod_name = al_nth(int64_t{0}, op);
  const auto pure_clo_verified = xa_air_l_cmod_pure_clo_p(cmod, al_nth(int64_t{1}, op));
  const auto ext_sigs = al_nth(int64_t{2}, op);
  const auto mn = [&]() -> AlVal {
    const auto s = xa_air_ident_str(mod_name);
    if (al_is_str(s)) {
      return s;
    } else {
      return "module";
    }
  }();
  const auto tfn = [&]() -> AlVal {
    if (al_is_null(top_fn)) {
      return "xa_main";
    } else if (al_is_str(top_fn) && (al_len(top_fn) > int64_t{0})) {
      return top_fn;
    } else {
      const auto ts = xa_air_ident_str(top_fn);
      if (al_is_str(ts)) {
        return ts;
      } else {
        return "xa_main";
      }
    }
  }();
  const auto sr = xa_air_l_scan_cmod(cmod, tfn, ext_sigs);
  if (al_truthy(xa_air_err_p(sr))) {
    return sr;
  } else {
    const auto fn_sigs = al_nth(int64_t{0}, al_tail(sr));
    const auto defs = al_nth(int64_t{1}, al_tail(sr));
    const auto cb_map = xa_ffi_collect_callback_map(cmod);
    const auto has_cb = ((!al_is_null(cb_map)) && (al_len(cb_map) > int64_t{0}));
    const auto has_ext = al_or(xa_air_l_has_extern_c_sigs_p(fn_sigs), [&]() -> AlVal { return has_cb; });
    const auto st0 = xa_air_l_mk_st(fn_sigs, xa_air_l_cb_data_tbl(cb_map), nullptr, int64_t{0});
    const auto st0a = xa_air_l_st_set_opts(st0, pure_clo_verified, nullptr, nullptr, tfn);
    const auto lr = xa_air_l_lower_defs_loop(defs, st0a, nullptr);
    if (al_truthy(xa_air_err_p(lr))) {
      return lr;
    } else {
      const auto fns0 = al_head(al_tail(lr));
      const auto data = al_tail(al_tail(lr));
      const auto fns = xa_air_l_tag_mod_locals(xa_air_l_fix_effects_opts(fns0, nullptr), cmod, tfn, cb_map);
      const auto mattrs = al_list("target-independent");
      return xa_air_ok(xa_air_mk_mod(mn, data, fns, mattrs));
    }
  }
}

/// Public API: lower module forms to AIR-H with a custom entry function name and pure-closure verification flag.
[[nodiscard]] AlVal xa_air_lower_mod_forms_opts(auto mod_name, auto forms, auto top_fn_name, auto pure_clo_verified) {
  return xa_air_lower_mod_forms_ext(mod_name, forms, top_fn_name, pure_clo_verified, nullptr);
}

/// Public API: lower module forms to AIR-H with a custom entry function name.
[[nodiscard]] AlVal xa_air_lower_mod_forms(auto mod_name, auto forms, auto top_fn_name) {
  return xa_air_lower_mod_forms_opts(mod_name, forms, top_fn_name, nullptr);
}

/// Public API: lower module forms to AIR-H using the default `xa_main` entry function name.
[[nodiscard]] AlVal xa_air_lower_forms(auto mod_name, auto forms) {
  return xa_air_lower_mod_forms(mod_name, forms, "xa_main");
}

/// Public API: parse an ALIEN source string and lower it into an AIR-H module.
[[nodiscard]] AlVal xa_air_lower_str(auto mod_name, auto src) {
  if (!al_is_str(src)) {
    return xa_air_err("air-lower: expected string source");
  } else {
    const auto forms = xa_std_parse_lisp(src);
    return xa_air_lower_forms(mod_name, forms);
  }
}

/// Public API: parse, lower to AIR-H, verify, and pretty-print the module as AIR text.
[[nodiscard]] AlVal xa_air_lower_to_text(auto mod_name, auto src) {
  const auto lr = xa_air_lower_str(mod_name, src);
  if (al_truthy(xa_air_err_p(lr))) {
    return lr;
  } else {
    const auto mod = al_tail(lr);
    const auto priv_p = xa_air_v_has_attr_p(xa_air_mod_attrs(mod), "privileged");
    const auto vr = xa_air_verify_mod_opts(mod, priv_p);
    if (al_is_null(al_head(vr))) {
      return xa_air_err(xa_air_l_join_errs(al_nth(int64_t{1}, vr), ""));
    } else {
      return xa_air_ok(xa_air_print_mod(mod));
    }
  }
}

