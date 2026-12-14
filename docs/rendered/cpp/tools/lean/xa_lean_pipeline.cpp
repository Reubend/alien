// [Alien pure view (cpp) | 220 fns, 0 structs | 0 effectful]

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
inline AlVal al_values() { return {}; }
template <typename First, typename... Rest> inline std::decay_t<First> al_values(First&& first, Rest&&...) { return std::forward<First>(first); }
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

[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xal_thread_expand_expr(auto expr, auto n, auto used);
[[nodiscard]] AlVal xal_pats_have_or_p(auto pats);
[[nodiscard]] AlVal xal_pat_disj_count_sum(auto alts, auto acc);
[[nodiscard]] AlVal xal_pat_disj_count_prod(auto args, auto acc);
[[nodiscard]] AlVal xal_pat_disjuncts_alts(auto alts, auto racc);
[[nodiscard]] AlVal xal_pat_combos(auto args);
[[nodiscard]] AlVal xal_pat_combos_each(auto ds, auto rest, auto racc);
[[nodiscard]] AlVal xal_cons_each(auto x, auto xss);
[[nodiscard]] AlVal xal_mnorm_cont(auto res, auto kstk);
[[nodiscard]] AlVal xal_roots_mark(auto names, auto acc);
[[nodiscard]] AlVal xal_translate_program_roots(auto forms0, auto mod_name, auto use_pre, auto roots);
[[nodiscard]] AlVal xal_t9c_subst_list(AlVal xs, std::unordered_map<std::string, AlVal> sub, std::vector<AlVal> acc);
[[nodiscard]] bool xal_t9c_reserved_base_p(std::string low);
[[nodiscard]] XalRespair xal_t9c_var_field_ops(std::string vlow, AlVal fs, std::unordered_map<std::string, bool> acc);
[[nodiscard]] bool xal_t9c_qual_name_p(std::string low);
[[nodiscard]] int64_t xal_t9c_first_slash(std::string s, int64_t i);
[[nodiscard]] std::string xal_t9c_base_name(std::string low);
[[nodiscard]] XalRespair xal_t9c_precheck_list(AlVal forms);
[[nodiscard]] XalRespair xal_t9c_precheck_raw(AlVal forms);
[[nodiscard]] bool xal_t9c_dflt_method_p(AlVal m);
[[nodiscard]] XalRespair xal_t9c_super_args_ok_p(AlVal ss, AlSym tname, std::string tvlow);
[[nodiscard]] XalRespair xal_t9c_super_args_list_ok_p(AlVal ss, AlSym tname, std::string tvlow);
[[nodiscard]] XalRespair xal_t9c_super_names(AlVal ss, AlSym tname, std::vector<std::string> acc);
[[nodiscard]] XalRespair xal_t9c_super_names_loop(AlVal ss, AlSym tname, std::vector<std::string> acc);
[[nodiscard]] std::vector<AlVal> xal_t9c_sc_pat_list(AlVal ps, std::unordered_map<std::string, AlVal> psub, std::unordered_map<std::string, bool> targets, int64_t seq, std::vector<AlVal> acc);
[[nodiscard]] std::pair<AlVal, int64_t> xal_t9c_subst_contract(AlVal e, std::unordered_map<std::string, AlVal> psub, std::unordered_map<std::string, AlVal> tsub, std::unordered_map<std::string, bool> targets, int64_t seq);
[[nodiscard]] bool xal_t9c_ty_proper_list_p(AlVal xs);
[[nodiscard]] AlVal xal_t9c_subst_binders(AlVal ps, std::unordered_map<std::string, AlVal> sub, std::vector<AlVal> acc);
[[nodiscard]] XalRespair xal_t9c_inst_list(AlVal xs, std::unordered_map<std::string, AlVal> sub, std::unordered_map<std::string, AlVal> tvset, std::vector<AlVal> acc);
[[nodiscard]] XalRespair xal_t9c_inst_let(AlVal e, std::unordered_map<std::string, AlVal> sub, std::unordered_map<std::string, AlVal> tvset);
[[nodiscard]] XalRespair xal_t9c_inst_binds(AlVal bs, std::unordered_map<std::string, AlVal> sub, std::unordered_map<std::string, AlVal> tvset, std::vector<AlVal> acc);
[[nodiscard]] XalRespair xal_t9c_inst_lambda(AlVal e, std::unordered_map<std::string, AlVal> sub, std::unordered_map<std::string, AlVal> tvset);
[[nodiscard]] XalRespair xal_t9c_inst_bind(AlVal e, std::unordered_map<std::string, AlVal> sub, std::unordered_map<std::string, AlVal> tvset);
[[nodiscard]] int64_t xal_t9c_prod_count(std::vector<AlVal> lists, int64_t acc, int64_t cap);
[[nodiscard]] bool xal_t9c_str_mem_p(std::string s, AlVal xs);
[[nodiscard]] AlVal xal_t9c_ty_of(AlVal ty, std::unordered_map<std::string, AlVal> tvmap, std::unordered_map<std::string, bool> mts);
[[nodiscard]] bool xal_t9c_concrete_ty_p(AlVal s, std::unordered_map<std::string, bool> mts);
[[nodiscard]] std::unordered_map<std::string, AlVal> xal_t9c_sop_vfields(std::string vstr, AlVal fs, std::unordered_map<std::string, AlVal> tvmap, std::unordered_map<std::string, bool> mts, std::unordered_map<std::string, AlVal> acc);
[[nodiscard]] std::unordered_map<std::string, AlVal> xal_t9c_sop_vars(std::string nstr, AlVal vars, std::unordered_map<std::string, bool> mts, std::unordered_map<std::string, AlVal> acc);
[[nodiscard]] std::vector<AlVal> xal_t9c_psig_params(AlVal ps, std::unordered_map<std::string, bool> mts, std::vector<AlVal> acc);
[[nodiscard]] std::unordered_map<std::string, AlVal> xal_t9c_psig_sfields(std::string nstr, AlVal self, AlVal fs, std::unordered_map<std::string, bool> mts, std::unordered_map<std::string, AlVal> acc);
[[nodiscard]] std::unordered_map<std::string, AlVal> xal_t9c_psig_vars(AlVal self, AlVal vars, std::unordered_map<std::string, bool> mts, std::unordered_map<std::string, AlVal> acc);
[[nodiscard]] std::unordered_map<std::string, AlVal> xal_t9c_psig_vfields(std::string vstr, AlVal self, AlVal fs, std::unordered_map<std::string, AlVal> acc);
[[nodiscard]] bool xal_t9c_all_known_p(std::vector<AlVal> tys);
[[nodiscard]] AlVal xal_t9c_join_ty(AlVal t1, AlVal t2);
[[nodiscard]] AlVal xal_t9c_as_lit_ty(std::string kind, AlVal ty);
[[nodiscard]] AlVal xal_t9c_meet_lit_ty(AlVal a, AlVal b);
[[nodiscard]] AlVal xal_t9c_append_lit_ty(std::vector<AlVal> tys, AlVal acc);
[[nodiscard]] AlVal xal_t9c_lit_ty(std::string head, std::vector<AlVal> atys);
[[nodiscard]] bool xal_t9c_all_ty_p(std::vector<AlVal> tys, std::string ty);
[[nodiscard]] AlVal xal_t9c_cons_lit_ty(AlVal ety, AlVal lty);

/// Rejects special forms and declarations from being used as thread-last (`->>`) pipeline steps.
[[nodiscard]] AlVal xal_thread_bad_head_p(auto hn) {
  return (al_equal(hn, "quote") ||
    al_equal(hn, "__xa_vec_lit") ||
    al_equal(hn, "if") ||
    al_equal(hn, "cond") ||
    al_equal(hn, "case") ||
    al_equal(hn, "match") ||
    al_equal(hn, "recv-match") ||
    al_equal(hn, "if-some") ||
    al_equal(hn, "when-some") ||
    al_equal(hn, "if-match") ||
    al_equal(hn, "when-match") ||
    al_equal(hn, "pack-dyn") ||
    al_equal(hn, "let") ||
    al_equal(hn, "let*") ||
    al_equal(hn, "par-let") ||
    al_equal(hn, "mv-let") ||
    al_equal(hn, "bind") ||
    al_equal(hn, "lambda") ||
    al_equal(hn, "progn") ||
    al_equal(hn, "and") ||
    al_equal(hn, "or") ||
    al_equal(hn, "def") ||
    al_equal(hn, "defun") ||
    al_equal(hn, "def-") ||
    al_equal(hn, "defun-local") ||
    al_equal(hn, "struct") ||
    al_equal(hn, "defstruct") ||
    al_equal(hn, "newtype") ||
    al_equal(hn, "data") ||
    al_equal(hn, "module") ||
    al_equal(hn, "import") ||
    al_equal(hn, "export") ||
    al_equal(hn, "setq") ||
    al_equal(hn, "defvar") ||
    al_equal(hn, "while") ||
    al_equal(hn, "with-arena") ||
    al_equal(hn, "catch-return") ||
    al_equal(hn, "return-val") ||
    al_equal(hn, "values") ||
    al_equal(hn, "future") ||
    al_equal(hn, "map") ||
    al_equal(hn, "->>") ||
    al_equal(hn, "quasiquote") ||
    al_equal(hn, "unquote") ||
    al_equal(hn, "unquote-splicing") ||
    al_equal(hn, "defmacro") ||
    al_equal(hn, "nil") ||
    al_equal(hn, "t"));
}

/// Fast scan checking whether any form in the program mentions the `->>` threading macro.
[[nodiscard]] AlVal xal_has_thread_loop(auto stk) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto e = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_eq(e, al_sym("->>"))) {
      return true;
    } else if (al_is_pair(e)) {
      return xal_has_thread_loop(al_cons(al_head(e), al_cons(al_tail(e), rem)));
    } else {
      return xal_has_thread_loop(rem);
    }
  }
}

/// Collects every symbol appearing in the program so fresh `->>` temp bindings (`__th_N`) cannot capture user vars.
[[nodiscard]] AlVal xal_thread_used_loop(auto stk, auto used) {
  if (al_is_null(stk)) {
    return used;
  } else {
    const auto e = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_sym(e)) {
      return xal_thread_used_loop(rem, al_put(used, al_string_downcase(al_str(e)), true));
    } else if (al_is_pair(e)) {
      return xal_thread_used_loop(al_cons(al_head(e), al_cons(al_tail(e), rem)), used);
    } else {
      return xal_thread_used_loop(rem, used);
    }
  }
}

/// Allocates the next hygienic `__th_N` temporary symbol not present in the program's used-symbol set.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xal_thread_fresh(auto n, auto used) {
  const auto nm = al_cat("__th_", al_str(n));
  if (al_has(used, nm)) {
    return xal_thread_fresh(al_fx_add(n, int64_t{1}), used);
  } else {
    return std::make_tuple(al_sym(nm), al_fx_add(n, int64_t{1}), al_put(used, nm, true));
  }
}

/// Appends the threaded temporary symbol as the last argument of one `->>` step (bare fn or call list).
[[nodiscard]] AlVal xal_thread_apply_step(auto st, auto tsym) {
  if (al_is_sym(st)) {
    if (al_is_null(st) ||
      al_eq(st, true) ||
      al_truthy(xal_thread_bad_head_p(al_string_downcase(al_str(st))))) {
      return al_cons(nullptr, al_cat("Invalid ->> step: ", al_format_sexp(st)));
    } else {
      return al_cons(true, al_list(st, tsym));
    }
  } else if (al_is_pair(st) && al_truthy(xal_proper_list_p(st))) {
    const auto shd = al_head(st);
    if (al_is_pair(shd) ||
      (al_is_sym(shd) &&
        (!al_is_null(shd)) &&
        (!(al_eq(shd, true))) &&
        (!al_truthy(xal_thread_bad_head_p(al_string_downcase(al_str(shd))))))) {
      return al_cons(true, al_append(st, al_list(tsym)));
    } else {
      return al_cons(nullptr, al_cat("Invalid ->> step: ", al_format_sexp(st)));
    }
  } else {
    return al_cons(nullptr, al_cat("Invalid ->> step: ", al_format_sexp(st)));
  }
}

/// Lowers a multi-step `->>` pipeline into a hygienic `let*` chain matching the compiler's `->>` expansion.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xal_thread_build_letstar(auto steps, auto prev_sym, auto n, auto used, auto acc) {
  const auto ar = xal_thread_apply_step(al_head(steps), prev_sym);
  if (al_is_null(al_head(ar))) {
    return std::make_tuple(nullptr, al_tail(ar), n, used);
  } else if (al_is_null(al_tail(steps))) {
    return std::make_tuple(true, al_list(al_sym("let*"), al_reverse(acc), al_tail(ar)), n, used);
  } else {
    const auto [nsym, n1, u1] = xal_thread_fresh(n, used);
    return xal_thread_build_letstar(
      al_tail(steps),
      nsym,
      n1,
      u1,
      al_cons(al_list(nsym, al_tail(ar)), acc)
    );
  }
}

/// Expands `->>` forms across a list of argument or body expressions while threading the hygiene counter.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xal_thread_expand_list(auto xs, auto n, auto used, auto acc) {
  if (al_is_null(xs)) {
    return std::make_tuple(true, al_reverse(acc), n, used);
  } else {
    const auto [ok, v, n1, u1] = xal_thread_expand_expr(al_head(xs), n, used);
    if (al_is_null(ok)) {
      return std::make_tuple(nullptr, v, n1, u1);
    } else {
      return xal_thread_expand_list(al_tail(xs), n1, u1, al_cons(v, acc));
    }
  }
}

/// Expands `->>` forms inside `let`/`let*`/`par-let` initializer expressions.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xal_thread_expand_bnds(auto bnds, auto n, auto used, auto acc) {
  if (al_is_null(bnds)) {
    return std::make_tuple(true, al_reverse(acc), n, used);
  } else {
    const auto b = al_head(bnds);
    if (al_is_pair(b) && al_truthy(xal_proper_list_p(b)) && (xal_proper_list_len(b) == int64_t{2})) {
      const auto [ok, rv, n1, u1] = xal_thread_expand_expr(al_head(al_tail(b)), n, used);
      if (al_is_null(ok)) {
        return std::make_tuple(nullptr, rv, n1, u1);
      } else {
        return xal_thread_expand_bnds(al_tail(bnds), n1, u1, al_cons(al_list(al_head(b), rv), acc));
      }
    } else {
      return xal_thread_expand_bnds(al_tail(bnds), n, used, al_cons(b, acc));
    }
  }
}

/// Expands `->>` forms across all test and body expressions of `cond` clauses.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xal_thread_expand_cond(auto cls, auto n, auto used, auto acc) {
  if (al_is_null(cls)) {
    return std::make_tuple(true, al_reverse(acc), n, used);
  } else {
    const auto cl = al_head(cls);
    if (al_is_pair(cl) && al_truthy(xal_proper_list_p(cl))) {
      const auto [ok, cl2, n1, u1] = xal_thread_expand_list(cl, n, used, nullptr);
      if (al_is_null(ok)) {
        return std::make_tuple(nullptr, cl2, n1, u1);
      } else {
        return xal_thread_expand_cond(al_tail(cls), n1, u1, al_cons(cl2, acc));
      }
    } else {
      return xal_thread_expand_cond(al_tail(cls), n, used, al_cons(cl, acc));
    }
  }
}

/// Expands `->>` forms inside `case` clause bodies without altering datum key lists.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xal_thread_expand_case(auto cls, auto n, auto used, auto acc) {
  if (al_is_null(cls)) {
    return std::make_tuple(true, al_reverse(acc), n, used);
  } else {
    const auto cl = al_head(cls);
    if (al_is_pair(cl) && al_truthy(xal_proper_list_p(cl))) {
      const auto [ok, b2, n1, u1] = xal_thread_expand_list(al_tail(cl), n, used, nullptr);
      if (al_is_null(ok)) {
        return std::make_tuple(nullptr, b2, n1, u1);
      } else {
        return xal_thread_expand_case(al_tail(cls), n1, u1, al_cons(al_cons(al_head(cl), b2), acc));
      }
    } else {
      return xal_thread_expand_case(al_tail(cls), n, used, al_cons(cl, acc));
    }
  }
}

/// Expands `->>` forms inside `match` `:when` guards and arm bodies while leaving patterns intact.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xal_thread_expand_match(auto cls, auto n, auto used, auto acc) {
  if (al_is_null(cls)) {
    return std::make_tuple(true, al_reverse(acc), n, used);
  } else {
    const auto cl = al_head(cls);
    if (al_is_pair(cl) && al_truthy(xal_proper_list_p(cl)) && al_is_pair(al_tail(cl))) {
      const auto pat = al_head(cl);
      const auto rest = al_tail(cl);
      if (al_is_sym(al_head(rest)) &&
        al_equal(al_string_downcase(al_str(al_head(rest))), ":when") &&
        al_is_pair(al_tail(rest)) &&
        al_is_pair(al_tail(al_tail(rest)))) {
        const auto [ok, g2, n1, u1] = xal_thread_expand_expr(al_head(al_tail(rest)), n, used);
        if (al_is_null(ok)) {
          return std::make_tuple(nullptr, g2, n1, u1);
        } else {
          const auto [ok2, b2, n2, u2] = xal_thread_expand_list(al_tail(al_tail(rest)), n1, u1, nullptr);
          if (al_is_null(ok2)) {
            return std::make_tuple(nullptr, b2, n2, u2);
          } else {
            return xal_thread_expand_match(
              al_tail(cls),
              n2,
              u2,
              al_cons(al_cons(pat, al_cons(al_head(rest), al_cons(g2, b2))), acc)
            );
          }
        }
      } else {
        const auto [ok, b2, n1, u1] = xal_thread_expand_list(rest, n, used, nullptr);
        if (al_is_null(ok)) {
          return std::make_tuple(nullptr, b2, n1, u1);
        } else {
          return xal_thread_expand_match(al_tail(cls), n1, u1, al_cons(al_cons(pat, b2), acc));
        }
      }
    } else {
      return xal_thread_expand_match(al_tail(cls), n, used, al_cons(cl, acc));
    }
  }
}

/// Recursively expands every `->>` expression into hygienic `let*` chains while skipping quoted datums.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xal_thread_expand_expr(auto expr, auto n, auto used) {
  if (!al_is_pair(expr)) {
    return std::make_tuple(true, expr, n, used);
  } else if (!al_truthy(xal_proper_list_p(expr))) {
    if (al_is_sym(al_head(expr)) && al_equal(al_string_downcase(al_str(al_head(expr))), "->>")) {
      return std::make_tuple(nullptr, "Malformed ->>: improper argument list", n, used);
    } else {
      return std::make_tuple(true, expr, n, used);
    }
  } else {
    const auto hd = al_head(expr);
    const auto args = al_tail(expr);
    if (!al_is_sym(hd)) {
      return xal_thread_expand_list(expr, n, used, nullptr);
    } else {
      const auto hn = al_string_downcase(al_str(hd));
      if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
        return std::make_tuple(true, expr, n, used);
      } else if (al_equal(hn, "->>")) {
        if (al_is_null(args)) {
          return std::make_tuple(nullptr, "Syntax error: ->> requires at least 1 argument", n, used);
        } else if (al_is_null(al_tail(args))) {
          return xal_thread_expand_expr(al_head(args), n, used);
        } else {
          const auto [tsym, n1, u1] = xal_thread_fresh(n, used);
          const auto [ok, built, n2, u2] = xal_thread_build_letstar(
            al_tail(args),
            tsym,
            n1,
            u1,
            al_list(al_list(tsym, al_head(args)))
          );
          if (al_is_null(ok)) {
            return std::make_tuple(nullptr, built, n2, u2);
          } else {
            return xal_thread_expand_expr(built, n2, u2);
          }
        }
      } else if ((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) &&
        al_is_pair(args) &&
        al_truthy(xal_proper_list_p(al_head(args)))) {
        const auto [ok, b2, n1, u1] = xal_thread_expand_bnds(al_head(args), n, used, nullptr);
        if (al_is_null(ok)) {
          return std::make_tuple(nullptr, b2, n1, u1);
        } else {
          const auto [ok2, bd2, n2, u2] = xal_thread_expand_list(al_tail(args), n1, u1, nullptr);
          if (al_is_null(ok2)) {
            return std::make_tuple(nullptr, bd2, n2, u2);
          } else {
            return std::make_tuple(true, al_cons(hd, al_cons(b2, bd2)), n2, u2);
          }
        }
      } else if ((al_equal(hn, "mv-let") || al_equal(hn, "bind")) &&
        al_is_pair(args) &&
        al_is_pair(al_tail(args))) {
        const auto [ok, p2, n1, u1] = xal_thread_expand_expr(al_head(al_tail(args)), n, used);
        if (al_is_null(ok)) {
          return std::make_tuple(nullptr, p2, n1, u1);
        } else {
          const auto [ok2, bd2, n2, u2] = xal_thread_expand_list(al_tail(al_tail(args)), n1, u1, nullptr);
          if (al_is_null(ok2)) {
            return std::make_tuple(nullptr, bd2, n2, u2);
          } else {
            return std::make_tuple(true, al_cons(hd, al_cons(al_head(args), al_cons(p2, bd2))), n2, u2);
          }
        }
      } else if (al_equal(hn, "lambda") && al_is_pair(args)) {
        const auto rest = al_tail(args);
        if (al_is_pair(rest) &&
          al_truthy(xal_arrow_sym_p(al_head(rest))) &&
          al_is_pair(al_tail(rest)) &&
          al_is_pair(al_tail(al_tail(rest)))) {
          const auto [ok, bd2, n1, u1] = xal_thread_expand_list(al_tail(al_tail(rest)), n, used, nullptr);
          if (al_is_null(ok)) {
            return std::make_tuple(nullptr, bd2, n1, u1);
          } else {
            return std::make_tuple(true, al_cons(hd, al_cons(al_head(args), al_cons(al_head(rest), al_cons(al_head(al_tail(rest)), bd2)))), n1, u1);
          }
        } else {
          const auto [ok, bd2, n1, u1] = xal_thread_expand_list(rest, n, used, nullptr);
          if (al_is_null(ok)) {
            return std::make_tuple(nullptr, bd2, n1, u1);
          } else {
            return std::make_tuple(true, al_cons(hd, al_cons(al_head(args), bd2)), n1, u1);
          }
        }
      } else if (al_equal(hn, "cond")) {
        const auto [ok, c2, n1, u1] = xal_thread_expand_cond(args, n, used, nullptr);
        if (al_is_null(ok)) {
          return std::make_tuple(nullptr, c2, n1, u1);
        } else {
          return std::make_tuple(true, al_cons(hd, c2), n1, u1);
        }
      } else if (al_equal(hn, "case") && al_is_pair(args)) {
        const auto [ok, k2, n1, u1] = xal_thread_expand_expr(al_head(args), n, used);
        if (al_is_null(ok)) {
          return std::make_tuple(nullptr, k2, n1, u1);
        } else {
          const auto [ok2, c2, n2, u2] = xal_thread_expand_case(al_tail(args), n1, u1, nullptr);
          if (al_is_null(ok2)) {
            return std::make_tuple(nullptr, c2, n2, u2);
          } else {
            return std::make_tuple(true, al_cons(hd, al_cons(k2, c2)), n2, u2);
          }
        }
      } else if (al_equal(hn, "match") && al_is_pair(args)) {
        const auto [ok, s2, n1, u1] = xal_thread_expand_expr(al_head(args), n, used);
        if (al_is_null(ok)) {
          return std::make_tuple(nullptr, s2, n1, u1);
        } else {
          const auto [ok2, c2, n2, u2] = xal_thread_expand_match(al_tail(args), n1, u1, nullptr);
          if (al_is_null(ok2)) {
            return std::make_tuple(nullptr, c2, n2, u2);
          } else {
            return std::make_tuple(true, al_cons(hd, al_cons(s2, c2)), n2, u2);
          }
        }
      } else {
        const auto [ok, a2, n1, u1] = xal_thread_expand_list(args, n, used, nullptr);
        if (al_is_null(ok)) {
          return std::make_tuple(nullptr, a2, n1, u1);
        } else {
          return std::make_tuple(true, al_cons(hd, a2), n1, u1);
        }
      }
    }
  }
}

/// Expands `->>` forms appearing inside parameter refinement predicates `(x ty pred)`.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xal_thread_expand_params(auto ps, auto n, auto used, auto acc) {
  if (al_is_null(ps)) {
    return std::make_tuple(true, al_reverse(acc), n, used);
  } else {
    const auto p = al_head(ps);
    if (al_is_pair(p) && al_truthy(xal_proper_list_p(p)) && (xal_proper_list_len(p) == int64_t{3})) {
      const auto [ok, pr2, n1, u1] = xal_thread_expand_expr(al_nth(int64_t{2}, p), n, used);
      if (al_is_null(ok)) {
        return std::make_tuple(nullptr, pr2, n1, u1);
      } else {
        return xal_thread_expand_params(
          al_tail(ps),
          n1,
          u1,
          al_cons(al_list(al_head(p), al_head(al_tail(p)), pr2), acc)
        );
      }
    } else {
      return xal_thread_expand_params(al_tail(ps), n, used, al_cons(p, acc));
    }
  }
}

/// Expands `->>` forms across a function's return refinement, contracts, and body after its parameter list.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xal_thread_expand_rest(auto rest, auto n, auto used) {
  if (al_is_pair(rest) &&
    al_is_sym(al_head(rest)) &&
    al_equal(al_string_downcase(al_str(al_head(rest))), "->") &&
    al_is_pair(al_tail(rest)) &&
    al_is_pair(al_tail(al_tail(rest)))) {
    const auto rt = al_head(al_tail(rest));
    const auto after = al_tail(al_tail(rest));
    const auto [ok, rt2, n1, u1] = [&]() -> std::tuple<AlVal, AlVal, AlVal, AlVal> {
      if (al_is_pair(rt) &&
        al_truthy(xal_proper_list_p(rt)) &&
        (xal_proper_list_len(rt) == int64_t{2}) &&
        al_is_pair(al_head(al_tail(rt)))) {
        const auto [okp, pr2, np, up] = xal_thread_expand_expr(al_head(al_tail(rt)), n, used);
        if (al_is_null(okp)) {
          return std::make_tuple(nullptr, pr2, np, up);
        } else {
          return std::make_tuple(true, al_list(al_head(rt), pr2), np, up);
        }
      } else {
        return std::make_tuple(true, rt, n, used);
      }
    }();
    if (al_is_null(ok)) {
      return std::make_tuple(nullptr, rt2, n1, u1);
    } else if (al_is_pair(after) &&
      al_truthy(xal_cap_form_p(al_head(after))) &&
      al_is_pair(al_tail(after))) {
      const auto [ok2, b2, n2, u2] = xal_thread_expand_list(al_tail(after), n1, u1, nullptr);
      if (al_is_null(ok2)) {
        return std::make_tuple(nullptr, b2, n2, u2);
      } else {
        return std::make_tuple(true, al_cons(al_head(rest), al_cons(rt2, al_cons(al_head(after), b2))), n2, u2);
      }
    } else {
      const auto [ok2, b2, n2, u2] = xal_thread_expand_list(after, n1, u1, nullptr);
      if (al_is_null(ok2)) {
        return std::make_tuple(nullptr, b2, n2, u2);
      } else {
        return std::make_tuple(true, al_cons(al_head(rest), al_cons(rt2, b2)), n2, u2);
      }
    }
  } else if (al_is_pair(rest) && al_truthy(xal_cap_form_p(al_head(rest))) && al_is_pair(al_tail(rest))) {
    const auto [ok, b2, n1, u1] = xal_thread_expand_list(al_tail(rest), n, used, nullptr);
    if (al_is_null(ok)) {
      return std::make_tuple(nullptr, b2, n1, u1);
    } else {
      return std::make_tuple(true, al_cons(al_head(rest), b2), n1, u1);
    }
  } else {
    return xal_thread_expand_list(rest, n, used, nullptr);
  }
}

/// Expands `->>` across all top-level functions, laws, and expressions while leaving type declarations untouched.
[[nodiscard]] AlVal xal_thread_expand_top_loop(auto forms, auto n, auto used, auto acc) {
  if (al_is_null(forms)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && al_truthy(xal_proper_list_p(f)) && al_is_sym(al_head(f))) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if (al_equal(hn, "struct") ||
        al_equal(hn, "defstruct") ||
        al_equal(hn, "data") ||
        al_equal(hn, "type") ||
        al_equal(hn, "export") ||
        al_equal(hn, "extern-c") ||
        al_equal(hn, "export-c")) {
        return xal_thread_expand_top_loop(al_tail(forms), n, used, al_cons(f, acc));
      } else if ((al_equal(hn, "def") ||
          al_equal(hn, "defun") ||
          al_equal(hn, "def-") ||
          al_equal(hn, "defun-local")) &&
        al_is_pair(al_tail(f)) &&
        al_is_pair(al_tail(al_tail(f))) &&
        al_truthy(xal_proper_list_p(al_nth(int64_t{2}, f)))) {
        const auto [ok, ps2, n1, u1] = xal_thread_expand_params(al_nth(int64_t{2}, f), n, used, nullptr);
        if (al_is_null(ok)) {
          return al_cons(nullptr, ps2);
        } else {
          const auto [ok2, r2, n2, u2] = xal_thread_expand_rest(al_tail(al_tail(al_tail(f))), n1, u1);
          if (al_is_null(ok2)) {
            return al_cons(nullptr, r2);
          } else {
            return xal_thread_expand_top_loop(
              al_tail(forms),
              n2,
              u2,
              al_cons(al_cons(al_head(f), al_cons(al_head(al_tail(f)), al_cons(ps2, r2))), acc)
            );
          }
        }
      } else if ((al_equal(hn, "law") || al_equal(hn, "bidi-law") || al_equal(hn, "verify-theorem")) &&
        (xal_proper_list_len(f) >= int64_t{5}) &&
        al_is_sym(al_head(al_tail(f))) &&
        al_truthy(xal_proper_list_p(al_nth(int64_t{2}, f)))) {
        const auto [ok1, l2, n1, u1] = xal_thread_expand_expr(al_nth(int64_t{3}, f), n, used);
        if (al_is_null(ok1)) {
          return al_cons(nullptr, l2);
        } else {
          const auto [ok2, r2, n2, u2] = xal_thread_expand_expr(al_nth(int64_t{4}, f), n1, u1);
          if (al_is_null(ok2)) {
            return al_cons(nullptr, r2);
          } else {
            return xal_thread_expand_top_loop(
              al_tail(forms),
              n2,
              u2,
              al_cons(al_cons(al_head(f), al_cons(al_head(al_tail(f)), al_cons(al_nth(int64_t{2}, f), al_cons(l2, al_cons(r2, al_tail(al_tail(al_tail(al_tail(al_tail(f)))))))))), acc)
            );
          }
        }
      } else {
        const auto [ok, f2, n1, u1] = xal_thread_expand_expr(f, n, used);
        if (al_is_null(ok)) {
          return al_cons(nullptr, f2);
        } else {
          return xal_thread_expand_top_loop(al_tail(forms), n1, u1, al_cons(f2, acc));
        }
      }
    } else if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_equal(al_string_downcase(al_str(al_head(f))), "->>")) {
      return al_cons(nullptr, "Malformed ->>: improper argument list");
    } else {
      return xal_thread_expand_top_loop(al_tail(forms), n, used, al_cons(f, acc));
    }
  }
}

/// Top-level `->>` expansion pass running after module flattening so extractor and compiler desugar identically.
[[nodiscard]] AlVal xal_expand_thread_forms(auto forms) {
  if (!al_truthy(xal_has_thread_loop(al_list(forms)))) {
    return al_cons(true, forms);
  } else {
    const auto used = xal_thread_used_loop(al_list(forms), AlMap{});
    return xal_thread_expand_top_loop(forms, int64_t{1}, used, nullptr);
  }
}

/// Returns a 4-value failure tuple `(nil msg 0 0)` for `xal-translate-program`.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xal_fail_mv4(auto msg) {
  return std::make_tuple(nullptr, msg, int64_t{0}, int64_t{0});
}

/// Tests whether a pattern contains an `or` sub-pattern outside quoted data.
[[nodiscard]] AlVal xal_pat_has_or_p(auto pat) {
  if (!al_is_pair(pat)) {
    return nullptr;
  } else if (!al_truthy(xal_proper_list_p(pat))) {
    return nullptr;
  } else if (al_eq(al_head(pat), al_sym("quote")) || al_eq(al_head(pat), al_sym("__xa_vec_lit"))) {
    return nullptr;
  } else if (al_eq(al_head(pat), al_sym("or"))) {
    return true;
  } else {
    return xal_pats_have_or_p(al_tail(pat));
  }
}

/// Tests whether any pattern in a list contains an `or` sub-pattern.
[[nodiscard]] AlVal xal_pats_have_or_p(auto pats) {
  if (!al_is_pair(pats)) {
    return nullptr;
  } else if (al_truthy(xal_pat_has_or_p(al_head(pats)))) {
    return true;
  } else {
    return xal_pats_have_or_p(al_tail(pats));
  }
}

/// Counts the or-free disjuncts of a pattern, saturating at 129 so huge products are never built.
[[nodiscard]] AlVal xal_pat_disj_count(auto pat) {
  if ((!al_is_pair(pat)) ||
    (!al_truthy(xal_proper_list_p(pat))) ||
    al_eq(al_head(pat), al_sym("quote")) ||
    al_eq(al_head(pat), al_sym("__xa_vec_lit"))) {
    return int64_t{1};
  } else if (al_eq(al_head(pat), al_sym("or"))) {
    return xal_pat_disj_count_sum(al_tail(pat), int64_t{0});
  } else {
    return xal_pat_disj_count_prod(al_tail(pat), int64_t{1});
  }
}

/// Saturating sum of the disjunct counts of `or` alternatives.
[[nodiscard]] AlVal xal_pat_disj_count_sum(auto alts, auto acc) {
  if (acc > int64_t{128}) {
    return int64_t{129};
  } else if (al_is_null(alts)) {
    return acc;
  } else {
    return xal_pat_disj_count_sum(al_tail(alts), al_fx_add(acc, xal_pat_disj_count(al_head(alts))));
  }
}

/// Saturating product of the disjunct counts of compound-pattern arguments (0 when an argument is an empty `or`).
[[nodiscard]] AlVal xal_pat_disj_count_prod(auto args, auto acc) {
  if (acc == int64_t{0}) {
    return int64_t{0};
  } else if (acc > int64_t{128}) {
    return int64_t{129};
  } else if (al_is_null(args)) {
    return acc;
  } else {
    return xal_pat_disj_count_prod(
      al_tail(args),
      al_fx_mul(acc, xal_pat_disj_count(al_head(args)))
    );
  }
}

/// Lists a pattern's or-free disjuncts, leftmost `or` varying slowest (the compiler's distribution order).
[[nodiscard]] AlVal xal_pat_disjuncts(auto pat) {
  if ((!al_is_pair(pat)) ||
    (!al_truthy(xal_proper_list_p(pat))) ||
    al_eq(al_head(pat), al_sym("quote")) ||
    al_eq(al_head(pat), al_sym("__xa_vec_lit"))) {
    return al_list(pat);
  } else if (al_eq(al_head(pat), al_sym("or"))) {
    return xal_pat_disjuncts_alts(al_tail(pat), nullptr);
  } else {
    return xal_cons_each(al_head(pat), xal_pat_combos(al_tail(pat)));
  }
}

/// Concatenates the disjuncts of each `or` alternative in order.
[[nodiscard]] AlVal xal_pat_disjuncts_alts(auto alts, auto racc) {
  if (al_is_null(alts)) {
    return al_reverse(racc);
  } else {
    return xal_pat_disjuncts_alts(
      al_tail(alts),
      xal_rev_append(xal_pat_disjuncts(al_head(alts)), racc)
    );
  }
}

/// Cartesian product of the arguments' disjunct lists, leftmost argument varying slowest.
[[nodiscard]] AlVal xal_pat_combos(auto args) {
  if (al_is_null(args)) {
    return al_list(nullptr);
  } else {
    const auto rest = xal_pat_combos(al_tail(args));
    return xal_pat_combos_each(xal_pat_disjuncts(al_head(args)), rest, nullptr);
  }
}

/// Prefixes every combination in `rest` with each disjunct of the current argument, in order.
[[nodiscard]] AlVal xal_pat_combos_each(auto ds, auto rest, auto racc) {
  if (al_is_null(ds)) {
    return al_reverse(racc);
  } else {
    return xal_pat_combos_each(
      al_tail(ds),
      rest,
      xal_rev_append(xal_cons_each(al_head(ds), rest), racc)
    );
  }
}

/// Conses `x` onto every list in `xss`.
[[nodiscard]] AlVal xal_cons_each(auto x, auto xss) {
  if (al_is_null(xss)) {
    return nullptr;
  } else {
    return al_cons(al_cons(x, al_head(xss)), xal_cons_each(x, al_tail(xss)));
  }
}

/// Normalizes one match clause pattern: bare `else` -> `_`; nested `or`s distributed (empty `or`s are left for the
/// validator to reject; more than 128 disjuncts fails closed like the compiler).
[[nodiscard]] AlVal xal_mnorm_pat(auto pat) {
  if (al_is_sym(pat) && (!al_is_null(pat)) && al_equal(al_string_downcase(al_str(pat)), "else")) {
    return al_cons(true, al_sym("_"));
  } else if (!al_truthy(xal_pat_has_or_p(pat))) {
    return al_cons(true, pat);
  } else {
    const auto n = xal_pat_disj_count(pat);
    if (n == int64_t{0}) {
      return al_cons(true, pat);
    } else if (n > int64_t{128}) {
      return al_cons(nullptr, "Match error: or-pattern expansion exceeds 128 branches");
    } else {
      const auto ds = xal_pat_disjuncts(pat);
      return al_cons(true, al_if(al_is_null(al_tail(ds)), [&]() { return al_head(ds); }, [&]() { return al_cons(al_sym("or"), ds); }));
    }
  }
}

/// Normalizes the pattern of every clause in a `match`/`recv-match` clause list (non-pattern entries kept).
[[nodiscard]] AlVal xal_mnorm_clauses(auto cls, auto racc) {
  if (al_is_null(cls)) {
    return al_cons(true, al_reverse(racc));
  } else if (!al_is_pair(cls)) {
    return al_cons(true, xal_rev_append(racc, cls));
  } else if (!al_is_pair(al_head(cls))) {
    return xal_mnorm_clauses(al_tail(cls), al_cons(al_head(cls), racc));
  } else if (al_is_pair(al_head(al_head(cls))) &&
    al_is_sym(al_head(al_head(al_head(cls)))) &&
    al_equal(al_string_downcase(al_str(al_head(al_head(al_head(cls))))), ":after")) {
    return xal_mnorm_clauses(al_tail(cls), al_cons(al_head(cls), racc));
  } else {
    return xal_let_ok(
      np(xal_mnorm_pat(al_head(al_head(cls))))(),
      xal_mnorm_clauses(al_tail(cls), al_cons(al_cons(np, al_tail(al_head(cls))), racc))
    );
  }
}

/// Normalizes the clause patterns of one `match`/`recv-match` form.
[[nodiscard]] AlVal xal_mnorm_match_form(auto e) {
  if (al_eq(al_head(e), al_sym("recv-match"))) {
    return xal_let_ok(
      (ncls(xal_mnorm_clauses(al_tail(e), nullptr)))(),
      al_cons(true, al_cons(al_head(e), ncls))
    );
  } else if (al_is_pair(al_tail(e))) {
    return xal_let_ok(
      (ncls(xal_mnorm_clauses(al_tail(al_tail(e)), nullptr)))(),
      al_cons(true, al_cons(al_head(e), al_cons(al_head(al_tail(e)), ncls)))
    );
  } else {
    return al_cons(true, e);
  }
}

/// Explicit-stack rewriter applying `xal-mnorm-match-form` to every `match`/`recv-match` in an expression tree;
/// quoted data and `case` clause key datum lists are left untouched. Returns `(t . expr)` or `(nil . err)`.
[[nodiscard]] AlVal xal_mnorm_eval(auto e, auto kstk) {
  if ((!al_is_pair(e)) ||
    (!al_truthy(xal_proper_list_p(e))) ||
    al_eq(al_head(e), al_sym("quote")) ||
    al_eq(al_head(e), al_sym("__xa_vec_lit")) ||
    al_eq(al_head(e), al_sym("quasiquote"))) {
    return xal_mnorm_cont(al_cons(true, e), kstk);
  } else if (al_eq(al_head(e), al_sym("case")) && al_is_pair(al_tail(e))) {
    return xal_mnorm_eval(
      al_head(al_tail(e)),
      al_cons(std::vector<AlVal>{al_list(al_head(e)), al_tail(al_tail(e)), true}, kstk)
    );
  } else {
    const auto r = al_if((al_eq(al_head(e), al_sym("match")) || al_eq(al_head(e), al_sym("recv-match"))), [&]() { return xal_mnorm_match_form(e); }, [&]() { return al_cons(true, e); });
    if (al_is_null(al_head(r))) {
      return r;
    } else {
      return xal_mnorm_eval(
        al_head(al_tail(r)),
        al_cons(std::vector<AlVal>{nullptr, al_tail(al_tail(r)), nullptr}, kstk)
      );
    }
  }
}

/// Continuation step of `xal-mnorm-eval` rebuilding normalized lists bottom-up while keeping `case` key datums verbatim.
[[nodiscard]] AlVal xal_mnorm_cont(auto res, auto kstk) {
  if (al_is_null(al_head(res))) {
    return res;
  } else if (al_is_null(kstk)) {
    return res;
  } else {
    const auto fr = al_head(kstk);
    const auto done = al_cons(al_tail(res), al_at_c<0>(fr));
    const auto todo = al_at_c<1>(fr);
    const auto is_case = al_at_c<2>(fr);
    if (al_is_null(todo)) {
      return xal_mnorm_cont(al_cons(true, al_reverse(done)), al_tail(kstk));
    } else if (al_truthy(is_case)) {
      const auto cl = al_head(todo);
      const auto rem = al_tail(todo);
      if (al_is_pair(cl) && al_truthy(xal_proper_list_p(cl)) && al_is_pair(al_tail(cl))) {
        return xal_mnorm_eval(
          al_head(al_tail(cl)),
          al_cons(std::vector<AlVal>{al_list(al_head(cl)), al_tail(al_tail(cl)), nullptr}, al_cons(std::vector<AlVal>{done, rem, true}, al_tail(kstk)))
        );
      } else {
        return xal_mnorm_cont(
          al_cons(true, cl),
          al_cons(std::vector<AlVal>{done, rem, true}, al_tail(kstk))
        );
      }
    } else {
      return xal_mnorm_eval(
        al_head(todo),
        al_cons(std::vector<AlVal>{done, al_tail(todo), nullptr}, al_tail(kstk))
      );
    }
  }
}

/// Packs a 4-slot failure vector `(vec nil msg 0 0)` for arena-wrapped translation steps.
[[nodiscard]] AlVal xal_fail_vec4(auto msg) {
  return std::vector<AlVal>{nullptr, msg, int64_t{0}, int64_t{0}};
}

/// Push all defun bodies and `requires`/`ensures`/`decreases` clauses onto one flat worklist for shared static soundness gates.
[[nodiscard]] AlVal xal_collect_stk_from_defuns(auto defuns, auto acc) {
  if (al_is_null(defuns)) {
    return acc;
  } else {
    const auto drec = al_head(defuns);
    return xal_collect_stk_from_defuns(
      al_tail(defuns),
      xal_rev_append(
        al_at_c<6>(drec),
        xal_rev_append(
          al_at_c<7>(drec),
          xal_rev_append(al_at_c<8>(drec), xal_rev_append(al_at_c<2>(drec), acc))
        )
      )
    );
  }
}

/// Push both sides of every parsed law onto the shared static-validation expression worklist.
[[nodiscard]] AlVal xal_collect_stk_from_laws(auto laws, auto acc) {
  if (al_is_null(laws)) {
    return acc;
  } else {
    const auto f = al_head(laws);
    return xal_collect_stk_from_laws(
      al_tail(laws),
      al_cons(al_nth(int64_t{3}, f), al_cons(al_nth(int64_t{4}, f), acc))
    );
  }
}

/// Runs all static soundness and hygiene gates (duplicates, collisions, matches, div0, typed-vecs, type topo-sort).
[[nodiscard]] AlVal xal_translate_validate(auto tdecls, auto defuns, auto laws, auto top_other, auto tenv) {
  const auto stk0 = xal_rev_append(top_other, nullptr);
  const auto stk1 = xal_collect_stk_from_laws(laws, stk0);
  const auto stk2 = xal_collect_stk_from_defuns(defuns, stk1);
  return xal_let_ok(
    (_dup(xal_check_dup_tdecls_loop(tdecls, AlMap{}, AlMap{})))(_col(xal_check_lean_collisions(tdecls, defuns, laws, tenv)), _mat(xal_check_match_dups_loop(stk2, tenv)), _dz(xal_check_div0_loop(stk2)), _iv(xal_check_i64vec_parsed(defuns, laws, top_other, tenv)), _in(xal_check_intnum_parsed(defuns, laws, top_other, tenv))),
    xal_topo_sort_tdecls(tdecls)
  );
}

/// PROOF-2: a function with `requires` carries a proof obligation at every call site, which only the
/// typed extraction generates (_h_req).  An untyped function (extracted to the AVal model) that calls
/// or references such a function would silently skip the obligation, so fail closed (same rule as
/// alien-verify: "cannot call typed/contracted function ... from untyped function").
/// Lists functions whose preconditions or proof-carrying signatures require a checked caller.
[[nodiscard]] AlVal xal_collect_req_names(auto defuns, auto tenv, auto acc) {
  if (al_is_null(defuns)) {
    return acc;
  } else if ((!al_is_null(al_at_c<6>(al_head(defuns)))) ||
    al_truthy(xal_t14_signature_proof_p(al_head(defuns), tenv))) {
    return xal_collect_req_names(
      al_tail(defuns),
      tenv,
      al_put(acc, al_at_c<0>(al_head(defuns)), true)
    );
  } else {
    return xal_collect_req_names(al_tail(defuns), tenv, acc);
  }
}

/// Scans an untyped function body for any call or reference to a precondition-bearing function.
[[nodiscard]] AlVal xal_find_req_mention(auto stk, auto reqs) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto e = al_head(stk);
    if (al_is_null(e)) {
      return xal_find_req_mention(al_tail(stk), reqs);
    } else if (al_is_sym(e)) {
      if (al_has(reqs, e)) {
        return e;
      } else {
        return xal_find_req_mention(al_tail(stk), reqs);
      }
    } else if (al_is_pair(e)) {
      return xal_find_req_mention(al_cons(al_head(e), al_cons(al_tail(e), al_tail(stk))), reqs);
    } else if (al_is_vec(e)) {
      return xal_find_req_mention(al_tail(stk), reqs);
    } else {
      return xal_find_req_mention(al_tail(stk), reqs);
    }
  }
}

/// Enforces PROOF-2 by rejecting untyped functions that call or mention functions with unchecked `requires` contracts.
[[nodiscard]] AlVal xal_check_untyped_req_calls(auto defuns, auto tsigs, auto reqs) {
  if (al_is_null(defuns)) {
    return al_cons(true, nullptr);
  } else if (al_has(tsigs, al_at_c<0>(al_head(defuns)))) {
    return xal_check_untyped_req_calls(al_tail(defuns), tsigs, reqs);
  } else {
    const auto hit = xal_find_req_mention(al_at_c<2>(al_head(defuns)), reqs);
    if (al_is_null(hit)) {
      return xal_check_untyped_req_calls(al_tail(defuns), tsigs, reqs);
    } else {
      return al_cons(nullptr, al_cat("Lean verify error: untyped function '", al_str(al_at_c<0>(al_head(defuns))), "' calls or references '", al_str(hit), "' which has requires or a proof-carrying signature; add type annotations to the caller so the precondition is checked"));
    }
  }
}

/// Reject precondition-bearing references in laws: their AVal backend has no call-site proof arguments.
// local
[[nodiscard]] std::pair<bool, AlVal> xal_check_law_req_calls(std::vector<AlVal> laws, std::unordered_map<AlSym, bool> reqs) {
  if (al_list_empty(laws)) {
    return std::pair<bool, AlVal>{true, nullptr};
  } else {
    const auto law = al_head(laws);
    const auto hit = xal_find_req_mention(al_list(al_nth(int64_t{3}, law), al_nth(int64_t{4}, law)), reqs);
    if (al_is_null(hit)) {
      return xal_check_law_req_calls(al_tail(laws), reqs);
    } else {
      return std::pair<bool, AlVal>{nullptr, al_cat("Lean verify error: law '", al_str(al_nth(int64_t{1}, law)), "' calls or references '", al_str(hit), "' which has requires; use a typed ensures instead")};
    }
  }
}

/// Returns the theorem name declared on the line starting at i (`theorem n` or `@[attr] theorem n`), or nil.
// local
[[nodiscard]] AlVal xal_line_theorem_name(std::string s, int64_t i, int64_t eol) {
  const auto at_p = al_string_eq_at(s, i, "@[");
  const auto k = [&]() -> AlVal {
    if (al_string_eq_at(s, i, "theorem ")) {
      return al_fx_add(i, int64_t{8});
    } else if (al_truthy(at_p)) {
      const auto j = al_string_find(s, "] theorem ", i);
      if ((j >= int64_t{0}) && (j < eol)) {
        return al_fx_add(j, int64_t{10});
      } else {
        return int64_t{-1};
      }
    } else {
      return int64_t{-1};
    }
  }();
  if (k < int64_t{0}) {
    return nullptr;
  } else {
    const auto e = al_string_find(s, " ", k);
    if ((e < int64_t{0}) || (e > eol) || (e == k)) {
      return nullptr;
    } else {
      return al_sub(s, k, e);
    }
  }
}

/// Renders one `#print axioms` line per name, in reverse list order onto acc.
// local
[[nodiscard]] std::vector<std::string> xal_axiom_audit_lines(std::vector<std::string> names, std::vector<std::string> acc) {
  if (al_list_empty(names)) {
    return acc;
  } else {
    return xal_axiom_audit_lines(
      al_tail(names),
      al_cons(al_cat("#print axioms ", al_head(names), "\n"), acc)
    );
  }
}

/// Collects, in reverse order, the public theorem names declared at line starts of s from byte i on.
// local
[[nodiscard]] std::vector<std::string> xal_collect_theorem_names(std::string s, int64_t i, std::vector<std::string> acc) {
  if (i >= al_len(s)) {
    return acc;
  } else {
    const auto nl = al_bytes_find_byte(s, i, int64_t{10});
    const auto eol = al_if((nl < int64_t{0}), [&]() { return al_len(s); }, [&]() { return nl; });
    const auto nm = xal_line_theorem_name(s, i, eol);
    const auto acc2 = al_if(al_is_null(nm), [&]() { return acc; }, [&]() { return al_cons(nm, acc); });
    if (nl < int64_t{0}) {
      return acc2;
    } else {
      return xal_collect_theorem_names(s, al_fx_add(nl, int64_t{1}), acc2);
    }
  }
}

/// Renders a `#print axioms` line for each inlined prelude theorem when the body already audits its own theorems,
/// so a file that carries any audit command audits every public theorem it declares (full-coverage proof gate).
// local
[[nodiscard]] std::string xal_prelude_axiom_audits(std::string s_pre, std::string body, auto use_pre) {
  if (al_truthy(use_pre) || (!(al_truthy(xal_str_contains_p(body, "\n#print axioms "))))) {
    return "";
  } else {
    const auto rnames = xal_collect_theorem_names(s_pre, int64_t{0}, {});
    if (al_list_empty(rnames)) {
      return "";
    } else {
      return al_cat("-- Axiom audits of the inlined prelude theorems\n", al_string_join(xal_axiom_audit_lines(rnames, {}), ""), "\n");
    }
  }
}

/// Runs call-graph/SCC/fuel analysis and emits the Lean 4 namespace with either inline prelude or AlienPrelude .olean import;
/// `rec-preds` is the Lean text of the Wave-T15 record shape predicates, emitted after the type declarations.
[[nodiscard]] AlVal xal_translate_emit_opts(auto mod_name, auto defuns, auto tdecls_ord, auto laws, auto def_map, auto tenv, auto use_pre, auto rec_preds) {
  const auto cg = xal_build_callgraph_loop(defuns, def_map, AlMap{});
  const auto cyc = xal_find_cycles(defuns, cg);
  const auto [nf, mut] = xal_fuel_closures(cg, cyc);
  const auto [nonf, mutf, wrapf] = xal_split_defuns_loop(defuns, nf, mut, nullptr, nullptr, nullptr);
  const auto nonf_ord = xal_topo_sort(nonf, cg);
  const auto wrapf_ord = xal_topo_sort(wrapf, cg);
  const auto cg_noself = xal_build_noself_cg_loop(mutf, cg, AlMap{});
  const auto mutf_ord = xal_topo_sort(mutf, cg_noself);
  const auto s_pre = [&]() -> AlVal {
    if (al_eq(use_pre, al_sym("open"))) {
      return xal_emit_prelude_open(mod_name);
    } else if (al_truthy(use_pre)) {
      return xal_emit_prelude_import(mod_name);
    } else {
      return xal_emit_prelude(mod_name);
    }
  }();
  const auto s_types = xal_emit_type_decls_loop(tdecls_ord, xal_tenv_smap(tenv), xal_tenv_dmap(tenv), nullptr);
  const auto nonf_res = xal_emit_nonfuel_defuns_loop(nonf_ord, nf, AlMap{}, tenv, cg, nullptr);
  if (al_is_null(al_at_c<0>(nonf_res))) {
    return std::vector<AlVal>{nullptr, al_at_c<1>(nonf_res), int64_t{0}, int64_t{0}};
  } else {
    const auto s_nonf = al_at_c<1>(nonf_res);
    const auto tsigs1 = al_at_c<2>(nonf_res);
    const auto s_mut = [&]() -> AlVal {
      if (al_is_null(mutf)) {
        return "";
      } else if (al_is_null(al_tail(mutf))) {
        return xal_emit_mutual_defun(al_head(mutf), nf, tenv);
      } else {
        return al_cat("mutual\n", xal_emit_defuns_loop(mutf, int64_t{2}, nf, tenv, nullptr), "end\n\n");
      }
    }();
    const auto s_wrap = xal_emit_defuns_loop(wrapf_ord, int64_t{3}, nf, tenv, nullptr);
    const auto mut_t_res = xal_emit_rec_typed_loop(mutf_ord, cyc, cg, nf, tsigs1, tenv, nullptr);
    if (al_is_null(al_at_c<0>(mut_t_res))) {
      return std::vector<AlVal>{nullptr, al_at_c<1>(mut_t_res), int64_t{0}, int64_t{0}};
    } else {
      const auto wrap_t_res = xal_emit_rec_typed_loop(wrapf_ord, cyc, cg, nf, al_at_c<2>(mut_t_res), tenv, nullptr);
      if (al_is_null(al_at_c<0>(wrap_t_res))) {
        return std::vector<AlVal>{nullptr, al_at_c<1>(wrap_t_res), int64_t{0}, int64_t{0}};
      } else {
        const auto reqs = xal_collect_req_names(defuns, tenv, AlMap{});
        const auto rq = xal_let_ok(
          (_c(xal_t14_check_untyped_ctors(defuns, al_at_c<2>(wrap_t_res), tenv)))(),
          [&]() -> AlVal {
            if (al_len(reqs) == int64_t{0}) {
              return al_cons(true, nullptr);
            } else {
              return xal_let_ok(
                (_r(xal_check_law_req_calls(al_narrow<std::vector<AlVal>>(laws), reqs)))(),
                xal_check_untyped_req_calls(defuns, al_at_c<2>(wrap_t_res), reqs)
              );
            }
          }()
        );
        if (al_is_null(al_head(rq))) {
          return std::vector<AlVal>{nullptr, al_tail(rq), int64_t{0}, int64_t{0}};
        } else {
          const auto s_rec_t = al_cat(al_at_c<1>(mut_t_res), al_at_c<1>(wrap_t_res));
          const auto s_laws = xal_emit_laws_loop(laws, nf, def_map, cg, tenv, nullptr);
          const auto body = al_bytes_concat(al_list(s_types, rec_preds, s_nonf, s_mut, s_wrap, s_rec_t, s_laws));
          const auto out = al_bytes_concat(al_list(
            s_pre,
            body,
            xal_prelude_axiom_audits(s_pre, body, use_pre),
            "end ",
            mod_name,
            "\n"
          ));
          const auto dcnt = xal_proper_list_len(defuns);
          const auto lcnt = xal_count_lines(out);
          return std::vector<AlVal>{true, out, dcnt, lcnt};
        }
      }
    }
  }
}

/// Runs call-graph/SCC/fuel analysis and emits the standalone Lean 4 namespace with inline prelude.
[[nodiscard]] AlVal xal_translate_emit(auto mod_name, auto defuns, auto tdecls_ord, auto laws, auto def_map, auto tenv) {
  return xal_translate_emit_opts(mod_name, defuns, tdecls_ord, laws, def_map, tenv, nullptr, "");
}

/// Test for a possible normalizer target before rebuilding ordinary programs. Dotted and quoted data can
/// trigger the slow path, but no match/recv-match head that the rewriter could visit is missed.
// local
[[nodiscard]] bool xal_mnorm_needed_p(AlVal e, std::vector<AlVal> pending) {
  if (al_is_pair(e)) {
    const auto hd = al_head(e);
    return (al_eq(hd, al_sym("match")) ||
      al_eq(hd, al_sym("recv-match")) ||
      al_truthy((al_is_pair(hd) ? xal_mnorm_needed_p(hd, al_cons(al_tail(e), pending)) : xal_mnorm_needed_p(al_tail(e), pending))));
  } else if (al_list_empty(pending)) {
    return false;
  } else {
    return xal_mnorm_needed_p(al_head(pending), al_tail(pending));
  }
}

/// Name of a top-level definition form (generic `(name a !e)` headers included), or nil for any other form.
// local
[[nodiscard]] AlVal xal_roots_def_name(auto f) {
  if (al_is_pair(f) &&
    al_is_pair(al_tail(f)) &&
    (al_eq(al_head(f), al_sym("def")) ||
      al_eq(al_head(f), al_sym("def-")) ||
      al_eq(al_head(f), al_sym("defun")) ||
      al_eq(al_head(f), al_sym("defun-local")))) {
    const auto h = al_head(al_tail(f));
    if (al_is_sym(h)) {
      return h;
    } else if (al_is_pair(h) && al_is_sym(al_head(h))) {
      return al_head(h);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Indexes the definitions of a flattened program by name.
// local
[[nodiscard]] AlVal xal_roots_def_map(auto forms, auto acc) {
  if (al_is_null(forms)) {
    return acc;
  } else {
    const auto nm = xal_roots_def_name(al_head(forms));
    return xal_roots_def_map(
      al_tail(forms),
      al_if(al_is_null(nm), [&]() { return acc; }, [&]() { return al_put(acc, nm, al_head(forms)); })
    );
  }
}

/// Definition names matching one requested root: the exact name, or a module-qualified `m/name` for `name`.
// local
[[nodiscard]] AlVal xal_roots_matches(auto root, auto keys, auto acc) {
  if (al_is_null(keys)) {
    return acc;
  } else {
    const auto k = al_str(al_head(keys));
    const auto hit = (al_equal(k, root) ||
      ((al_len(k) > al_len(root)) &&
        al_equal(al_sub(k, al_fx_sub(al_len(k), al_fx_add(al_len(root), int64_t{1})), al_len(k)), al_cat("/", root))));
    return xal_roots_matches(
      root,
      al_tail(keys),
      al_if(al_truthy(hit), [&]() { return al_cons(al_head(keys), acc); }, [&]() { return acc; })
    );
  }
}

/// Resolves every root to exactly one definition, failing closed on a missing or ambiguous name.
// local
[[nodiscard]] AlVal xal_roots_resolve_all(auto roots, auto keys, auto acc) {
  if (al_is_null(roots)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto ms = xal_roots_matches(al_head(roots), keys, nullptr);
    if (al_is_null(ms)) {
      return al_cons(nullptr, al_cat("--roots: no definition named ", al_head(roots)));
    } else if (!al_is_null(al_tail(ms))) {
      return al_cons(nullptr, al_cat("--roots: ambiguous definition name ", al_head(roots)));
    } else {
      return xal_roots_resolve_all(al_tail(roots), keys, al_cons(al_head(ms), acc));
    }
  }
}

/// Marks every definition reachable from the worklist: any symbol occurring in a kept body that names a definition
/// is kept (a conservative over-approximation of the call graph, so no callee is ever dropped).
// local
[[nodiscard]] AlVal xal_roots_close(auto stk, auto defs, auto keep) {
  if (al_is_null(stk)) {
    return keep;
  } else {
    const auto x = al_head(stk);
    const auto rest = al_tail(stk);
    if (al_is_pair(x)) {
      return xal_roots_close(al_cons(al_head(x), al_cons(al_tail(x), rest)), defs, keep);
    } else if (al_is_vec(x)) {
      return xal_roots_close(xal_rev_append(al_reverse(xal_vec_to_list(x)), rest), defs, keep);
    } else if (al_is_sym(x) && (!al_is_null(x)) && al_has(defs, x) && (!(al_has(keep, x)))) {
      return xal_roots_close(al_cons(al_get(defs, x), rest), defs, al_put(keep, x, true));
    } else {
      return xal_roots_close(rest, defs, keep);
    }
  }
}

/// Keeps every non-definition form and exactly the definitions reachable from the roots, in source order.
// local
[[nodiscard]] AlVal xal_roots_filter(auto forms, auto keep, auto acc) {
  if (al_is_null(forms)) {
    return al_reverse(acc);
  } else {
    const auto nm = xal_roots_def_name(al_head(forms));
    return xal_roots_filter(
      al_tail(forms),
      keep,
      al_if((al_is_null(nm) || al_has(keep, nm)), [&]() { return al_cons(al_head(forms), acc); }, [&]() { return acc; })
    );
  }
}

/// `--roots` slicing: prunes a flattened program to the call-graph closure of the named roots, failing closed on an
/// unknown root and re-running the non-UTF-8 literal check over what is kept (only pruned code may hold such bytes).
[[nodiscard]] AlVal xal_roots_prune(auto forms, auto roots) {
  const auto defs = xal_roots_def_map(forms, AlMap{});
  return xal_let_ok(
    (resolved(xal_roots_resolve_all(roots, al_map_keys(defs), nullptr)))(),
    [&]() -> AlVal {
      const auto keep = xal_roots_close(
        xal_list_map(
          [=](auto k) -> AlVal {
            return al_get(defs, k);
          },
          resolved
        ),
        defs,
        xal_roots_mark(resolved, AlMap{})
      );
      const auto kept = xal_roots_filter(forms, keep, nullptr);
      if (al_truthy(xal_has_non_utf8_p(al_list(kept)))) {
        return al_cons(nullptr, xal_non_utf8_msg());
      } else {
        return al_cons(true, kept);
      }
    }()
  );
}

/// Seeds the reachability set with the resolved roots themselves.
// local
[[nodiscard]] AlVal xal_roots_mark(auto names, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    return xal_roots_mark(al_tail(names), al_put(acc, al_head(names), true));
  }
}

/// End-to-end AST-to-Lean 4 pipeline with optional precompiled AlienPrelude import (for --self-test).
[[nodiscard]] AlVal xal_translate_program_opts(auto forms0, auto mod_name, auto use_pre) {
  return xal_translate_program_roots(forms0, mod_name, use_pre, nullptr);
}

/// Pipeline core: `roots` (a list of definition names, or nil for the whole program) slices the flattened program
/// before the purity audit, so only the named definitions and their callees must have a Lean model.
[[nodiscard]] AlVal xal_translate_program_roots(auto forms0, auto mod_name, auto use_pre, auto roots) {
  return xal_let_ok_or(
    xal_fail_mv4,
    (_internal(
      [&]() -> AlVal {
        if (al_truthy(xal_has_sym_loop(al_list(forms0), al_sym("__xat_match_field")))) {
          return al_cons(nullptr, "Type error: reserved ADT field marker");
        } else if (!(al_is_null(xal_t15_find_sym(al_list(forms0), "__xal_t18_")))) {
          return al_cons(nullptr, "Reserved extractor name is not allowed in source: __xal_t18_");
        } else {
          return al_cons(true, nullptr);
        }
      }()
    ))(t21af(xal_t21a_desugar(forms0)), rf0(xal_t21_refine_desugar(t21af)), t18f(xal_t18a_desugar(xal_mv_box_forms(rf0))), nforms(al_if(xal_mnorm_needed_p(t18f, {}), [&]() { return xal_mnorm_eval(t18f, nullptr); }, [&]() { return al_cons(true, t18f); })), _pc(xal_t9c_precheck_raw(nforms)), mforms(xal_expand_modules(nforms)), t21f(xal_t21_dyn_desugar(mforms, nforms, roots)), t18bf(xal_t18b_desugar(t21f, roots)), t15(xal_t15_desugar(t18bf)), tforms(xal_t9c_desugar(al_at_c<0>(t15))), forms1(xal_expand_thread_forms(tforms)), forms(al_if(al_is_null(roots), [&]() { return al_cons(true, forms1); }, [&]() { return xal_roots_prune(forms1, roots); })), pinfo(xal_verify_purity_and_parse(forms))),
    [&]() -> AlVal {
      const auto parsed = al_tail(pinfo);
      const auto [defuns, tdecls0, laws, def_map, tenv00, top_other] = xal_collect_parsed_loop(
        parsed,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        AlMap{},
        AlMap{},
        AlMap{},
        AlMap{},
        AlMap{}
      );
      const auto [tdecls, tenv0] = xal_t21a_resolve_tenv(tdecls0, tenv00);
      const auto tenv = xal_tenv_with_rmap(tenv0, al_at_c<2>(t15));
      const auto vres = [&]() -> AlVal {
        // with-arena
        return xal_translate_validate(tdecls, defuns, laws, top_other, tenv);
      }();
      if (al_is_null(al_head(vres))) {
        return al_values(nullptr, al_tail(vres), int64_t{0}, int64_t{0});
      } else {
        const auto t14 = xal_t14_check_unextracted(
          parsed,
          top_other,
          defuns,
          tenv,
          xal_t12_ctor_ref_names(forms)
        );
        if (al_is_null(al_head(t14))) {
          return al_values(nullptr, al_tail(t14), int64_t{0}, int64_t{0});
        } else {
          const auto r = xal_translate_emit_opts(
            mod_name,
            defuns,
            al_tail(vres),
            laws,
            def_map,
            tenv,
            use_pre,
            al_at_c<1>(t15)
          );
          return al_values(al_at_c<0>(r), al_at_c<1>(r), al_at_c<2>(r), al_at_c<3>(r));
        }
      }
    }()
  );
}

/// End-to-end AST-to-Lean 4 pipeline: module expansion, `->>` desugaring, purity/soundness audits, and standalone emission.
[[nodiscard]] AlVal xal_translate_program(auto forms0, auto mod_name) {
  return xal_translate_program_opts(forms0, mod_name, nullptr);
}

/// Lowercased head symbol of a list form; the empty string marks anything that is not a symbol-headed list.
// local
[[nodiscard]] std::string xal_t9c_head(AlVal f) {
  if (al_is_pair(f) && al_is_sym(al_head(f)) && (!al_is_null(al_head(f)))) {
    return al_string_downcase(al_str(al_head(f)));
  } else {
    return "";
  }
}

/// Push vector elements onto a worklist so the reserved-namespace scan inspects vector literals too.
// local
[[nodiscard]] std::vector<AlVal> xal_t9c_push_vec(AlVal v, int64_t i, std::vector<AlVal> stk) {
  if (i < int64_t{0}) {
    return stk;
  } else {
    return xal_t9c_push_vec(v, al_fx_sub(i, int64_t{1}), al_cons(al_at(v, i), stk));
  }
}

/// First symbol anywhere in the worklist that invades the generated `__xat_` namespace, or nil when user code
/// leaves the reserved namespace alone.
// local
[[nodiscard]] std::optional<std::string> xal_t9c_reserved_hit(std::vector<AlVal> stk) {
  if (al_list_empty(stk)) {
    return std::nullopt;
  } else if (al_is_sym(al_head(stk)) &&
    (!al_is_null(al_head(stk))) &&
    al_truthy(xal_str_contains_p(al_string_downcase(al_str(al_head(stk))), "__xat_"))) {
    return al_str(al_head(stk));
  } else if (al_is_pair(al_head(stk))) {
    return xal_t9c_reserved_hit(al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))));
  } else if (al_is_vec(al_head(stk))) {
    return xal_t9c_reserved_hit(
      xal_t9c_push_vec(
        al_head(stk),
        al_fx_sub(al_len(al_head(stk)), int64_t{1}),
        al_tail(stk)
      )
    );
  } else {
    return xal_t9c_reserved_hit(al_tail(stk));
  }
}

/// Reports whether any `!`-sigil symbol occurs in a form, the gate that keeps trait methods and impl members pure.
// local
[[nodiscard]] bool xal_t9c_has_bang(std::vector<AlVal> stk) {
  if (al_list_empty(stk)) {
    return false;
  } else if (al_truthy(xal_sym_bang_p(al_head(stk)))) {
    return true;
  } else if (al_is_pair(al_head(stk))) {
    return xal_t9c_has_bang(al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))));
  } else {
    return xal_t9c_has_bang(al_tail(stk));
  }
}

/// A 2+-element list anywhere in a def header tail is the `(tyvar Trait ...)` marker of a constrained generic.
// local
[[nodiscard]] bool xal_t9c_has_constraint_p(AlVal xs) {
  if (!al_is_pair(xs)) {
    return false;
  } else if (al_is_pair(al_head(xs)) &&
    al_truthy(xal_proper_list_p(al_head(xs))) &&
    (xal_proper_list_len(al_head(xs)) >= int64_t{2})) {
    return true;
  } else {
    return xal_t9c_has_constraint_p(al_tail(xs));
  }
}

/// Classifies a form as one of the three T9C constructs, returning nil for every ordinary top-level form.
// local
[[nodiscard]] AlVal xal_t9c_kind(AlVal f) {
  const auto hn = xal_t9c_head(f);
  if (al_equal(hn, "trait")) {
    return al_sym("trait");
  } else if (al_equal(hn, "impl")) {
    return al_sym("impl");
  } else if ((al_equal(hn, "def") ||
      al_equal(hn, "def-") ||
      al_equal(hn, "defun") ||
      al_equal(hn, "defun-local")) &&
    al_is_pair(al_tail(f)) &&
    al_is_pair(al_head(al_tail(f))) &&
    al_truthy(xal_proper_list_p(al_head(al_tail(f)))) &&
    xal_t9c_has_constraint_p(al_tail(al_head(al_tail(f))))) {
    return al_sym("generic");
  } else {
    return nullptr;
  }
}

/// Lets programs without any trait construct skip the whole pass unchanged.
// local
[[nodiscard]] bool xal_t9c_any_p(AlVal forms) {
  if (!al_is_pair(forms)) {
    return false;
  } else if (!al_is_null(xal_t9c_kind(al_head(forms)))) {
    return true;
  } else {
    return xal_t9c_any_p(al_tail(forms));
  }
}

/// Residual guard against an UNFLATTENED module form reaching the trait pass. Module-scoped `(trait ...)` and
/// `(impl ...)` are fully modelled: the module flattener runs first and hands this pass the qualified `m/Name`
/// declarations, so this check can only fire on a module body the flattener did not rewrite.
// local
[[nodiscard]] XalRespair xal_t9c_check_modules(AlVal forms, bool inmod) {
  if (!al_is_pair(forms)) {
    return al_cons(true, nullptr);
  } else {
    const auto f = al_head(forms);
    const auto k = xal_t9c_kind(f);
    if (inmod && (!al_is_null(k))) {
      return al_cons(nullptr, al_cat("Trait error: ", al_str(k), " declarations inside a module are not yet modelled by Lean 4 extraction"));
    } else if (al_equal(xal_t9c_head(f), "module") &&
      al_truthy(xal_proper_list_p(f)) &&
      al_is_pair(al_tail(f))) {
      return xal_let_ok(
        (_r(xal_t9c_check_modules(al_tail(al_tail(f)), true)))(),
        xal_t9c_check_modules(al_tail(forms), inmod)
      );
    } else {
      return xal_t9c_check_modules(al_tail(forms), inmod);
    }
  }
}

/// Splits a list after `n` elements so a def's signature prefix can be kept verbatim.
// local
[[nodiscard]] std::pair<AlVal, AlVal> xal_t9c_split_at(AlVal xs, int64_t n, std::vector<AlVal> acc) {
  if ((n <= int64_t{0}) || (!al_is_pair(xs))) {
    return std::pair<AlVal, AlVal>{al_reverse(acc), xs};
  } else {
    return xal_t9c_split_at(al_tail(xs), al_fx_sub(n, int64_t{1}), al_cons(al_head(xs), acc));
  }
}

/// Recognizes a def's effect annotation, either one `!tag` symbol or a parenthesized list of them.
// local
[[nodiscard]] bool xal_t9c_eff_spec_p(AlVal x) {
  return (al_truthy(xal_sym_bang_p(x)) ||
    (al_is_pair(x) &&
      al_truthy(xal_proper_list_p(x)) &&
      al_truthy(xal_list_all_p(
        [=](auto y) -> AlVal {
          return xal_sym_bang_p(y);
        },
        x
      ))));
}

/// Structural type comparison with ASCII case folding: an impl signature must equal the trait signature with
/// the trait type variable substituted.
// local
[[nodiscard]] bool xal_t9c_type_eq_p(AlVal a, AlVal b) {
  if (al_is_sym(a) && al_is_sym(b)) {
    return al_equal(al_string_downcase(al_str(a)), al_string_downcase(al_str(b)));
  } else if (al_is_pair(a) && al_is_pair(b)) {
    return (xal_t9c_type_eq_p(al_head(a), al_head(b)) && xal_t9c_type_eq_p(al_tail(a), al_tail(b)));
  } else {
    return al_equal(a, b);
  }
}

/// Compares two typed parameter lists position by position, ignoring the parameter names.
// local
[[nodiscard]] bool xal_t9c_param_types_eq_p(AlVal a, AlVal b) {
  if ((!al_is_pair(a)) && (!al_is_pair(b))) {
    return true;
  } else if ((!al_is_pair(a)) || (!al_is_pair(b))) {
    return false;
  } else if (!(xal_t9c_type_eq_p(al_nth(int64_t{1}, al_head(a)), al_nth(int64_t{1}, al_head(b))))) {
    return false;
  } else {
    return xal_t9c_param_types_eq_p(al_tail(a), al_tail(b));
  }
}

/// Parallel symbol substitution over a form tree, used for type instantiation and positional contract renaming;
/// quoted data is never rewritten.
// local
[[nodiscard]] AlVal xal_t9c_subst(AlVal e, std::unordered_map<std::string, AlVal> sub) {
  if (al_is_sym(e) && (!al_is_null(e))) {
    const auto low = al_string_downcase(al_str(e));
    if (al_has(sub, low)) {
      return al_get(sub, low);
    } else {
      return e;
    }
  } else if (!al_is_pair(e)) {
    return e;
  } else if (al_eq(al_head(e), al_sym("quote")) || al_eq(al_head(e), al_sym("quasiquote"))) {
    return e;
  } else {
    return xal_t9c_subst_list(e, sub, {});
  }
}

/// Spine-iterative helper of the substituting tree walk, preserving any dotted tail.
// local
[[nodiscard]] AlVal xal_t9c_subst_list(AlVal xs, std::unordered_map<std::string, AlVal> sub, std::vector<AlVal> acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (!al_is_pair(xs)) {
    return xal_rev_append(acc, xs);
  } else {
    return xal_t9c_subst_list(al_tail(xs), sub, al_cons(xal_t9c_subst(al_head(xs), sub), acc));
  }
}

/// Parses a typed parameter list into `(name type)` pairs, rejecting bare or malformed trait parameters.
// local
[[nodiscard]] XalRespair xal_t9c_parse_params(AlVal ps, std::string what, std::unordered_map<std::string, bool> seen, std::vector<AlVal> acc) {
  if (al_is_null(ps)) {
    return al_cons(true, al_reverse(acc));
  } else if (!al_is_pair(ps)) {
    return al_cons(nullptr, al_cat("Trait error: malformed parameter list in ", what));
  } else {
    const auto p = al_head(ps);
    if (!(al_is_pair(p) &&
      al_truthy(xal_proper_list_p(p)) &&
      (xal_proper_list_len(p) == int64_t{2}) &&
      al_is_sym(al_head(p)) &&
      (!al_is_null(al_head(p))))) {
      return al_cons(nullptr, al_cat("Trait error: every parameter of ", what, " must be a typed (name type) pair"));
    } else {
      const auto low = al_string_downcase(al_str(al_head(p)));
      if (al_has(seen, low)) {
        return al_cons(nullptr, al_cat("Trait error: duplicate parameter ", low, " in ", what));
      } else if (al_equal(low, "result")) {
        return al_cons(nullptr, al_cat("Trait error: ", what, " may not name a parameter result (result names the return value in contracts)"));
      } else {
        return xal_t9c_parse_params(al_tail(ps), what, al_put(seen, low, true), al_cons(p, acc));
      }
    }
  }
}

/// A trait method spec is bodyless: everything after the return type must be a `requires` or `ensures` contract.
// local
[[nodiscard]] XalRespair xal_t9c_only_contracts(AlVal xs, std::string what) {
  if (al_is_null(xs)) {
    return al_cons(true, true);
  } else if (!al_is_pair(xs)) {
    return al_cons(nullptr, al_cat("Trait error: malformed contract list in ", what));
  } else if (al_truthy([&]() -> AlVal {
    const auto hn = xal_t9c_head(al_head(xs));
    return (al_equal(hn, "requires") || al_equal(hn, "ensures"));
  }())) {
    return xal_t9c_only_contracts(al_tail(xs), what);
  } else {
    return al_cons(nullptr, al_cat("Trait error: ", what, " must be bodyless with only requires/ensures contracts"));
  }
}

/// Splits a def tail into its leading contracts and the remaining body forms.
// local
[[nodiscard]] std::pair<AlVal, AlVal> xal_t9c_split_contracts(AlVal xs, std::vector<AlVal> acc) {
  if (al_is_pair(xs) &&
    al_truthy([&]() -> AlVal {
      const auto hn = xal_t9c_head(al_head(xs));
      return (al_equal(hn, "requires") || al_equal(hn, "ensures"));
    }())) {
    return xal_t9c_split_contracts(al_tail(xs), al_cons(al_head(xs), acc));
  } else {
    return std::pair<AlVal, AlVal>{al_reverse(acc), xs};
  }
}

/// A punctuation-only head is an operator spelling, never a legal trait method or constrained generic name,
/// so the reserved-name test requires at least one ASCII letter.
// local
[[nodiscard]] bool xal_t9c_has_letter_p(std::string s, int64_t i) {
  if (i >= al_len(s)) {
    return false;
  } else if ((al_at(s, i) >= int64_t{97}) && (al_at(s, i) <= int64_t{122})) {
    return true;
  } else if ((al_at(s, i) >= int64_t{65}) && (al_at(s, i) <= int64_t{90})) {
    return true;
  } else {
    return xal_t9c_has_letter_p(s, al_fx_add(i, int64_t{1}));
  }
}

/// A trait method or constrained generic name becomes a call head during resolution, so a name that shadows a
/// builtin, special form, declaration keyword, contract clause or type name would redirect unrelated calls
/// into an impl and model a program the compiler never produces; such names are refused.
/// Rejects a name that would capture an unrelated call: a builtin, special form, declaration keyword, type
/// name, punctuation-only or `__` name.  A module-qualified `m/cmp` produced by the flattener is exempt from
/// the builtin and type-name checks (qualification already prevents capture) but keeps the `__` and
/// has-a-letter rules.
// local
[[nodiscard]] bool xal_t9c_reserved_name_p(AlVal nm) {
  if (!(al_is_sym(nm) && (!al_is_null(nm)) && (!(al_eq(nm, true))))) {
    return true;
  } else {
    const auto low = al_string_downcase(al_str(nm));
    if (xal_t9c_qual_name_p(low)) {
      return xal_t9c_reserved_base_p(xal_t9c_base_name(low));
    } else {
      return (xal_t9c_reserved_base_p(low) ||
        (xal_last_slash_loop(low, int64_t{0}, int64_t{-1}) >= int64_t{0}));
    }
  }
}

/// The reserved-name test on one unqualified name, applied to the BASE component of a flattened `m/cmp`
/// exactly as the compiler's own trait-method check does, so a module trait may not name a method `len`.
// local
[[nodiscard]] bool xal_t9c_reserved_base_p(std::string low) {
  const auto nm = al_sym(low);
  return (al_truthy(xal_impure_op_p(nm)) ||
    al_truthy(xal_pure_builtin_p(nm)) ||
    al_truthy(xal_thread_bad_head_p(low)) ||
    al_truthy(xal_known_type_sym_p(nm)) ||
    al_truthy(xal_reserved_type_name_p(nm)) ||
    al_truthy(xal_rest_sym_p(nm)) ||
    al_equal(low, "type") ||
    al_equal(low, "trait") ||
    al_equal(low, "impl") ||
    al_equal(low, "result") ||
    al_equal(low, "->") ||
    al_equal(low, "_") ||
    al_equal(low, "law") ||
    al_equal(low, "bidi-law") ||
    al_equal(low, "verify-theorem") ||
    al_equal(low, "requires") ||
    al_equal(low, "ensures") ||
    al_equal(low, "decreases") ||
    al_equal(low, "extern-c") ||
    al_equal(low, "export-c") ||
    al_equal(low, "recv-match") ||
    al_equal(low, "when") ||
    al_equal(low, "unless") ||
    al_equal(low, "assert") ||
    al_equal(low, "unquote") ||
    al_equal(low, "unquote-splicing") ||
    al_equal(low, "quasiquote") ||
    al_truthy(xal_str_starts_with_p(low, "__")) ||
    (!(xal_t9c_has_letter_p(low, int64_t{0}))));
}

/// Registers one struct field's generated accessor and `-with-` updater names.
// local
[[nodiscard]] std::unordered_map<std::string, bool> xal_t9c_put_field(AlVal sn, AlVal fn, std::unordered_map<std::string, bool> acc) {
  return al_put(al_put(acc, al_string_downcase(al_str(xal_struct_op_sym_get(sn, fn))), true), al_string_downcase(al_str(xal_struct_op_sym_set(sn, fn))), true);
}

/// Registers every symbol of an `export` list so a module export cannot be captured after an unqualified import.
// local
[[nodiscard]] std::unordered_map<std::string, bool> xal_t9c_put_syms(AlVal xs, std::unordered_map<std::string, bool> acc) {
  if (!al_is_pair(xs)) {
    return acc;
  } else if (al_is_sym(al_head(xs)) && (!al_is_null(al_head(xs))) && (!(al_eq(al_head(xs), true)))) {
    return xal_t9c_put_syms(
      al_tail(xs),
      al_put(acc, al_string_downcase(al_str(al_head(xs))), true)
    );
  } else {
    return xal_t9c_put_syms(al_tail(xs), acc);
  }
}

/// Collects a struct's field operator names in both the flat and parenthesized field-list spellings; a field
/// entry this pass cannot read fails the program closed rather than leaving a capturable free name.
// local
[[nodiscard]] XalRespair xal_t9c_struct_ops(AlVal sn, AlVal flds, std::unordered_map<std::string, bool> acc) {
  if (al_is_null(flds)) {
    return al_cons(true, acc);
  } else if (!al_is_pair(flds)) {
    return al_cons(nullptr, "Trait error: unreadable struct field list; a trait method could capture its operators");
  } else {
    const auto fd = al_head(flds);
    if (al_is_sym(fd) && (!al_is_null(fd)) && (!(al_eq(fd, true)))) {
      return xal_t9c_struct_ops(sn, al_tail(flds), xal_t9c_put_field(sn, fd, acc));
    } else if (al_is_pair(fd) && al_is_sym(al_head(fd)) && (!al_is_null(al_head(fd)))) {
      return xal_t9c_struct_ops(sn, al_tail(flds), xal_t9c_put_field(sn, al_head(fd), acc));
    } else if (al_is_pair(fd) && al_is_pair(al_head(fd))) {
      return xal_let_ok(
        (inner(xal_t9c_struct_ops(sn, fd, acc)))(),
        xal_t9c_struct_ops(sn, al_tail(flds), inner)
      );
    } else {
      return al_cons(nullptr, "Trait error: unreadable struct field; a trait method could capture its operators");
    }
  }
}

/// Collects a `data` declaration's variant constructor names, bare nullary variants included, with each variant's
/// generated `<variant>-p` predicate (as the native verifier's `xan-t9c-sop-var` does); an unreadable variant fails the
/// program closed.
// local
[[nodiscard]] XalRespair xal_t9c_data_ops(AlVal vs, std::unordered_map<std::string, bool> acc) {
  if (al_is_null(vs)) {
    return al_cons(true, acc);
  } else if (!al_is_pair(vs)) {
    return al_cons(nullptr, "Trait error: unreadable data variant list; a trait method could capture its constructors");
  } else {
    const auto v = al_head(vs);
    if (al_is_sym(v) && (!al_is_null(v)) && (!(al_eq(v, true)))) {
      const auto vlow = al_string_downcase(al_str(v));
      return xal_t9c_data_ops(al_tail(vs), al_put(al_put(acc, vlow, true), al_cat(vlow, "-p"), true));
    } else if (al_is_pair(v) && al_is_sym(al_head(v)) && (!al_is_null(al_head(v)))) {
      const auto vlow = al_string_downcase(al_str(al_head(v)));
      return xal_let_ok(
        (a(
          xal_t9c_var_field_ops(
            vlow,
            al_tail(v),
            al_put(al_put(acc, vlow, true), al_cat(vlow, "-p"), true)
          )
        ))(),
        xal_t9c_data_ops(al_tail(vs), a)
      );
    } else {
      return al_cons(nullptr, "Trait error: unreadable data variant; a trait method could capture its constructors");
    }
  }
}

/// Registers the accessor names one data variant's fields generate, so no trait method can capture one.
// local
[[nodiscard]] XalRespair xal_t9c_var_field_ops(std::string vlow, AlVal fs, std::unordered_map<std::string, bool> acc) {
  if (al_is_null(fs)) {
    return al_cons(true, acc);
  } else if (!al_is_pair(fs)) {
    return al_cons(nullptr, "Trait error: unreadable data variant field list; a trait method could capture its accessors");
  } else if (al_is_pair(al_head(fs)) && al_is_pair(al_head(al_head(fs)))) {
    return xal_let_ok(
      (inner(xal_t9c_var_field_ops(vlow, al_head(fs), acc)))(),
      xal_t9c_var_field_ops(vlow, al_tail(fs), inner)
    );
  } else if (al_is_pair(al_head(fs)) &&
    al_is_sym(al_head(al_head(fs))) &&
    (!al_is_null(al_head(al_head(fs))))) {
    return xal_t9c_var_field_ops(
      vlow,
      al_tail(fs),
      al_put(acc, al_cat(vlow, "-", al_string_downcase(al_str(al_head(al_head(fs))))), true)
    );
  } else if (al_is_sym(al_head(fs)) && (!al_is_null(al_head(fs))) && (!(al_eq(al_head(fs), true)))) {
    return xal_t9c_var_field_ops(
      vlow,
      al_tail(fs),
      al_put(acc, al_cat(vlow, "-", al_string_downcase(al_str(al_head(fs)))), true)
    );
  } else {
    return al_cons(nullptr, "Trait error: unreadable data variant field; a trait method could capture its accessors");
  }
}

/// Collects every call head a program's declarations introduce, generated struct and data operators, FFI
/// bindings, export lists and module bodies included (an unqualified import lands those at top level), so no
/// trait method or constrained generic can capture one of them.
// local
[[nodiscard]] XalRespair xal_t9c_decl_names(AlVal forms, std::unordered_map<std::string, bool> acc) {
  if (!al_is_pair(forms)) {
    return al_cons(true, acc);
  } else {
    const auto f = al_head(forms);
    const auto hn = xal_t9c_head(f);
    const auto hdr = al_if((al_is_pair(f) && al_is_pair(al_tail(f))), [&]() { return al_head(al_tail(f)); }, [&]() { return nullptr; });
    const auto nm = [&]() -> AlVal {
      if (al_is_sym(hdr) && (!al_is_null(hdr)) && (!(al_eq(hdr, true)))) {
        return hdr;
      } else if (al_is_pair(hdr) && al_is_sym(al_head(hdr)) && (!al_is_null(al_head(hdr)))) {
        return al_head(hdr);
      } else {
        return nullptr;
      }
    }();
    const auto acc1 = al_if(al_is_null(nm), [&]() { return acc; }, [&]() { return al_put(acc, al_string_downcase(al_str(nm)), true); });
    if (al_equal(hn, "struct") || al_equal(hn, "defstruct")) {
      if (al_is_null(nm)) {
        return al_cons(nullptr, "Trait error: unreadable struct declaration; a trait method could capture its operators");
      } else {
        return xal_let_ok(
          (a(
            xal_t9c_struct_ops(
              nm,
              al_tail(al_tail(f)),
              al_put(al_put(acc1, al_string_downcase(al_str(xal_struct_op_sym_make(nm))), true), al_string_downcase(al_str(xal_struct_op_sym_pred(nm))), true)
            )
          ))(),
          xal_t9c_decl_names(al_tail(forms), a)
        );
      }
    } else if (al_equal(hn, "data")) {
      if (al_is_null(nm)) {
        return al_cons(nullptr, "Trait error: unreadable data declaration; a trait method could capture its constructors");
      } else {
        return xal_let_ok(
          (a(
            xal_t9c_data_ops(
              al_tail(al_tail(f)),
              al_put(acc1, al_string_downcase(al_str(xal_struct_op_sym_pred(nm))), true)
            )
          ))(),
          xal_t9c_decl_names(al_tail(forms), a)
        );
      }
    } else if (al_equal(hn, "module")) {
      return xal_let_ok(
        (a(xal_t9c_decl_names(al_tail(al_tail(f)), acc1)))(),
        xal_t9c_decl_names(al_tail(forms), a)
      );
    } else if (al_equal(hn, "export")) {
      return xal_t9c_decl_names(al_tail(forms), xal_t9c_put_syms(al_tail(f), acc));
    } else if (al_equal(hn, "type") ||
      al_equal(hn, "extern-c") ||
      al_equal(hn, "export-c") ||
      al_equal(hn, "defvar")) {
      return xal_t9c_decl_names(al_tail(forms), acc1);
    } else if ((al_equal(hn, "def") ||
        al_equal(hn, "def-") ||
        al_equal(hn, "defun") ||
        al_equal(hn, "defun-local")) &&
      al_is_null(xal_t9c_kind(f))) {
      return xal_t9c_decl_names(al_tail(forms), acc1);
    } else {
      return xal_t9c_decl_names(al_tail(forms), acc);
    }
  }
}

/// True when at least one typed parameter of a trait method carries the trait's type variable.
// local
[[nodiscard]] bool xal_t9c_params_have_tv_p(AlVal ps, std::string tvlow) {
  if (!al_is_pair(ps)) {
    return false;
  } else if (al_truthy([&]() -> AlVal {
    const auto ty = al_nth(int64_t{1}, al_head(ps));
    return (al_is_sym(ty) && (!al_is_null(ty)) && al_equal(al_string_downcase(al_str(ty)), tvlow));
  }())) {
    return true;
  } else {
    return xal_t9c_params_have_tv_p(al_tail(ps), tvlow);
  }
}

/// True when a lowercased name is a module-qualified `mod/base` produced by the flattener: exactly one `/`,
/// with a non-empty module prefix and a non-empty base component.
// local
[[nodiscard]] bool xal_t9c_qual_name_p(std::string low) {
  const auto sl = xal_last_slash_loop(low, int64_t{0}, int64_t{-1});
  return ((sl > int64_t{0}) &&
    (al_fx_add(sl, int64_t{1}) < al_len(low)) &&
    (sl == xal_t9c_first_slash(low, int64_t{0})));
}

/// Index of the first `/` byte of a name, or -1 when it has none.
// local
[[nodiscard]] int64_t xal_t9c_first_slash(std::string s, int64_t i) {
  if (i >= al_len(s)) {
    return int64_t{-1};
  } else if (al_at(s, i) == int64_t{47}) {
    return i;
  } else {
    return xal_t9c_first_slash(s, al_fx_add(i, int64_t{1}));
  }
}

/// The unqualified base component of a flattened `mod/name`, the spelling the compiler's naming contract
/// uses for the METHOD component of an `__xat_impl_...` helper.
// local
[[nodiscard]] std::string xal_t9c_base_name(std::string low) {
  const auto sl = xal_last_slash_loop(low, int64_t{0}, int64_t{-1});
  if (sl < int64_t{0}) {
    return low;
  } else {
    return al_sub(low, al_fx_add(sl, int64_t{1}), al_len(low));
  }
}

/// Tests whether a symbol carries a `/`, the marker of a module-qualified name.
// local
[[nodiscard]] bool xal_t9c_slash_sym_p(AlVal s) {
  return (al_is_sym(s) &&
    (!al_is_null(s)) &&
    (!(al_eq(s, true))) &&
    (xal_last_slash_loop(al_string_downcase(al_str(s)), int64_t{0}, int64_t{-1}) >= int64_t{0}));
}

/// Rejects a hand-written `/` in a trait or trait-method declaration name before module flattening: only the
/// flattener may introduce the qualified `m/ord` spelling, so `(trait (Ord/x a) ...)` stays rejected.
// local
[[nodiscard]] XalRespair xal_t9c_precheck_trait_body(AlVal xs) {
  if (!al_is_pair(xs)) {
    return al_cons(true, nullptr);
  } else if (al_truthy(xal_mod_super_kw_p(al_head(xs)))) {
    if (al_is_pair(al_tail(xs))) {
      return xal_t9c_precheck_trait_body(al_tail(al_tail(xs)));
    } else {
      return al_cons(true, nullptr);
    }
  } else if (al_is_pair(al_head(xs)) &&
    al_truthy(xal_proper_list_p(al_head(xs))) &&
    al_is_pair(al_tail(al_head(xs))) &&
    al_is_sym(al_head(al_head(xs))) &&
    (!al_is_null(al_head(al_head(xs))))) {
    const auto m = al_head(xs);
    const auto h = al_string_downcase(al_str(al_head(m)));
    const auto nm = [&]() -> AlVal {
      if (al_equal(h, "def") || al_equal(h, "defun")) {
        if (al_is_pair(al_head(al_tail(m)))) {
          return al_head(al_head(al_tail(m)));
        } else {
          return al_head(al_tail(m));
        }
      } else if (al_equal(h, ":type")) {
        return al_head(al_tail(m));
      } else {
        return al_head(m);
      }
    }();
    if (xal_t9c_slash_sym_p(nm)) {
      return al_cons(nullptr, al_cat("Trait error: invalid trait method name ", al_str(nm)));
    } else {
      return xal_t9c_precheck_trait_body(al_tail(xs));
    }
  } else {
    return xal_t9c_precheck_trait_body(al_tail(xs));
  }
}

/// Pre-flattening scan of one form (recursing into module bodies) for hand-written qualified trait names.
// local
[[nodiscard]] XalRespair xal_t9c_precheck_form(AlVal f) {
  const auto hn = xal_t9c_head(f);
  if (al_equal(hn, "module")) {
    if (al_truthy(xal_proper_list_p(f))) {
      return xal_t9c_precheck_list(al_tail(al_tail(f)));
    } else {
      return al_cons(true, nullptr);
    }
  } else if (al_equal(hn, "trait")) {
    const auto hdr = al_if((al_truthy(xal_proper_list_p(f)) && al_is_pair(al_tail(f))), [&]() { return al_head(al_tail(f)); }, [&]() { return nullptr; });
    if (xal_t9c_slash_sym_p(al_if(al_is_pair(hdr), [&]() { return al_head(hdr); }, [&]() { return hdr; }))) {
      return al_cons(nullptr, al_cat("Trait error: invalid trait name ", al_str(al_if(al_is_pair(hdr), [&]() { return al_head(hdr); }, [&]() { return hdr; }))));
    } else if (al_truthy(xal_proper_list_p(f))) {
      return xal_t9c_precheck_trait_body(al_tail(al_tail(f)));
    } else {
      return al_cons(true, nullptr);
    }
  } else {
    return al_cons(true, nullptr);
  }
}

/// Threads the pre-flattening trait-name scan across a list of forms.
// local
[[nodiscard]] XalRespair xal_t9c_precheck_list(AlVal forms) {
  if (!al_is_pair(forms)) {
    return al_cons(true, nullptr);
  } else {
    return xal_let_ok(
      r(xal_t9c_precheck_form(al_head(forms)))(),
      xal_t9c_precheck_list(al_tail(forms))
    );
  }
}

/// Wave-T11 entry point: refuses hand-written module-qualified trait and trait-method declaration names
/// before `xal-expand-modules` introduces the flattener's own `m/ord` and `m/cmp` spellings.
[[nodiscard]] XalRespair xal_t9c_precheck_raw(AlVal forms) {
  return xal_t9c_precheck_list(forms);
}

/// Validates one bodyless trait method spec and records its name, parameters, return type, contracts and an
/// empty default body.
// local
[[nodiscard]] XalRespair xal_t9c_parse_method(AlVal m, AlSym tname, std::string tvlow, std::unordered_map<std::string, bool> decls) {
  if (!(al_is_pair(m) && al_truthy(xal_proper_list_p(m)) && (xal_proper_list_len(m) >= int64_t{4}))) {
    return al_cons(nullptr, al_cat("Trait error: malformed method spec in trait ", al_str(tname)));
  } else if (!(al_is_sym(al_head(m)) && (!al_is_null(al_head(m))) && (!(al_eq(al_head(m), true))))) {
    return al_cons(nullptr, al_cat("Trait error: a method name in trait ", al_str(tname), " must be a symbol"));
  } else if (xal_t9c_reserved_name_p(al_head(m))) {
    return al_cons(nullptr, al_cat("Trait error: reserved name: method ", al_str(al_head(m)), " of trait ", al_str(tname), " shadows a builtin, special form, declaration keyword or type name"));
  } else if (al_has(decls, al_string_downcase(al_str(al_head(m))))) {
    return al_cons(nullptr, al_cat("Trait error: reserved name: method ", al_str(al_head(m)), " of trait ", al_str(tname), " collides with a declaration or generated operator of this program"));
  } else if (!(al_eq(al_nth(int64_t{2}, m), al_sym("->")))) {
    return al_cons(nullptr, al_cat("Trait error: method ", al_str(al_head(m)), " of trait ", al_str(tname), " needs an explicit -> return type"));
  } else if (xal_t9c_has_bang(m)) {
    return al_cons(nullptr, al_cat("Trait error: method ", al_str(al_head(m)), " of trait ", al_str(tname), " may not carry an effect tag"));
  } else {
    const auto what = al_cat("method ", al_str(al_head(m)), " of trait ", al_str(tname));
    const auto cs = al_tail(al_tail(al_tail(al_tail(m))));
    return xal_let_ok(
      (ps(xal_t9c_parse_params(al_head(al_tail(m)), what, {}, {})))(_c(xal_t9c_only_contracts(cs, what))),
      al_if((!(xal_t9c_params_have_tv_p(ps, tvlow))), [&]() { return al_cons(nullptr, al_cat("Trait error: ", what, " has no receiver parameter of type ", tvlow)); }, [&]() { return al_cons(true, std::vector<AlVal>{al_head(m), ps, al_nth(int64_t{3}, m), cs, nullptr}); })
    );
  }
}

/// Validates a trait DEFAULT method `(def m ((x a) ...) -> R contracts... body...)`: an impl that omits the
/// method inherits this body, instantiated and verified at the impl's concrete type.
// local
[[nodiscard]] XalRespair xal_t9c_parse_default_method(AlVal d, AlSym tname, std::string tvlow, std::unordered_map<std::string, bool> decls) {
  if (!(al_is_pair(d) && al_truthy(xal_proper_list_p(d)) && (xal_proper_list_len(d) >= int64_t{5}))) {
    return al_cons(nullptr, al_cat("Trait error: malformed default method in trait ", al_str(tname)));
  } else if (!(al_is_sym(al_head(al_tail(d))) &&
    (!al_is_null(al_head(al_tail(d)))) &&
    (!(al_eq(al_head(al_tail(d)), true))))) {
    return al_cons(nullptr, al_cat("Trait error: a default method of trait ", al_str(tname), " needs a plain symbol name (no type parameters)"));
  } else if (xal_t9c_has_bang(d)) {
    return al_cons(nullptr, al_cat("Trait error: default method ", al_str(al_head(al_tail(d))), " of trait ", al_str(tname), " may not carry an effect tag"));
  } else {
    const auto nm = al_head(al_tail(d));
    const auto rest = al_tail(al_tail(al_tail(al_tail(al_tail(d)))));
    const auto sp = xal_t9c_split_contracts(rest, {});
    const auto cs = al_head(sp);
    const auto body = al_tail(sp);
    const auto hdr = al_cons(nm, al_cons(al_nth(int64_t{2}, d), al_cons(al_sym("->"), al_cons(al_nth(int64_t{4}, d), cs))));
    if (!(al_eq(al_nth(int64_t{3}, d), al_sym("->")))) {
      return al_cons(nullptr, al_cat("Trait error: default method ", al_str(nm), " of trait ", al_str(tname), " needs an explicit -> return type"));
    } else if (al_is_null(body)) {
      return al_cons(nullptr, al_cat("Trait error: default method ", al_str(nm), " of trait ", al_str(tname), " has no body"));
    } else {
      return xal_let_ok(
        (mr(xal_t9c_parse_method(hdr, tname, tvlow, decls)))(),
        al_cons(true, std::vector<AlVal>{al_at_c<0>(mr), al_at_c<1>(mr), al_at_c<2>(mr), al_at_c<3>(mr), body})
      );
    }
  }
}

/// Collects a trait's method specs and default methods, enforcing name uniqueness inside the trait and across
/// every declared trait.
// local
[[nodiscard]] XalRespair xal_t9c_parse_methods(AlVal ms, AlSym tname, std::string tvlow, std::unordered_map<std::string, std::string> owners, std::unordered_map<std::string, bool> decls, std::vector<AlVal> acc) {
  if (al_is_null(ms)) {
    return al_cons(true, al_cons(al_reverse(acc), owners));
  } else if (!al_is_pair(ms)) {
    return al_cons(nullptr, al_cat("Trait error: malformed method list in trait ", al_str(tname)));
  } else {
    return xal_let_ok(
      (mr(al_if(xal_t9c_dflt_method_p(al_head(ms)), [&]() { return xal_t9c_parse_default_method(al_head(ms), tname, tvlow, decls); }, [&]() { return xal_t9c_parse_method(al_head(ms), tname, tvlow, decls); })))(),
      [&]() -> AlVal {
        const auto low = al_string_downcase(al_str(al_at_c<0>(mr)));
        if (al_has(owners, low)) {
          return al_cons(nullptr, al_cat("Trait error: duplicate trait method name ", low));
        } else {
          return xal_t9c_parse_methods(
            al_tail(ms),
            tname,
            tvlow,
            al_put(owners, low, al_string_downcase(al_str(tname))),
            decls,
            al_cons(mr, acc)
          );
        }
      }()
    );
  }
}

/// Recognizes a trait body element written as a full `(def ...)`, which declares a DEFAULT method.
// local
[[nodiscard]] bool xal_t9c_dflt_method_p(AlVal m) {
  const auto h = xal_t9c_head(m);
  return (al_equal(h, "def") || al_equal(h, "defun"));
}

/// Splits an optional leading `:super <supertraits>` option off a trait body, returning the lowercased
/// supertrait names and the remaining method list.
// local
[[nodiscard]] XalRespair xal_t9c_split_super(AlVal xs, AlSym tname, std::string tvlow) {
  if (!(al_is_pair(xs) && al_truthy(xal_mod_super_kw_p(al_head(xs))))) {
    return al_cons(true, al_cons(nullptr, xs));
  } else if (!al_is_pair(al_tail(xs))) {
    return al_cons(nullptr, al_cat("Trait error: :super of trait ", al_str(tname), " needs a supertrait list"));
  } else {
    return xal_let_ok(
      (_a(xal_t9c_super_args_ok_p(al_head(al_tail(xs)), tname, tvlow)))(ss(xal_t9c_super_names(al_head(al_tail(xs)), tname, {}))),
      al_cons(true, al_cons(ss, al_tail(al_tail(xs))))
    );
  }
}

/// A supertrait must be applied to the trait's OWN type variable: `:super (Eq a)` on `(trait (Ord a) ...)`,
/// never `(Eq i64)` or `(Eq b)`, which would name an unrelated instance.
// local
[[nodiscard]] XalRespair xal_t9c_super_args_ok_p(AlVal ss, AlSym tname, std::string tvlow) {
  if (!al_is_pair(ss)) {
    return al_cons(true, nullptr);
  } else if (al_is_sym(al_head(ss)) && (!al_is_null(al_head(ss))) && (!(al_eq(al_head(ss), true)))) {
    if ((xal_proper_list_len(ss) == int64_t{2}) &&
      al_is_sym(al_nth(int64_t{1}, ss)) &&
      al_equal(al_string_downcase(al_str(al_nth(int64_t{1}, ss))), tvlow)) {
      return al_cons(true, nullptr);
    } else {
      return al_cons(nullptr, al_cat("Trait error: supertrait ", al_format_sexp(ss), " of trait ", al_str(tname), " must be applied to the trait type parameter ", tvlow));
    }
  } else {
    return xal_t9c_super_args_list_ok_p(ss, tname, tvlow);
  }
}

/// Checks every element of a `:super ((Eq a) (Show a))` list.
// local
[[nodiscard]] XalRespair xal_t9c_super_args_list_ok_p(AlVal ss, AlSym tname, std::string tvlow) {
  if (!al_is_pair(ss)) {
    return al_cons(true, nullptr);
  } else {
    return xal_let_ok(
      (_r(xal_t9c_super_args_ok_p(al_head(ss), tname, tvlow)))(),
      xal_t9c_super_args_list_ok_p(al_tail(ss), tname, tvlow)
    );
  }
}

/// Reads one `:super` argument, accepting a single `(Eq a)` application or a list of them, and returning the
/// lowercased supertrait names.
// local
[[nodiscard]] XalRespair xal_t9c_super_names(AlVal ss, AlSym tname, [[maybe_unused]] std::vector<std::string> acc) {
  if (al_is_pair(ss) &&
    al_truthy(xal_proper_list_p(ss)) &&
    al_is_sym(al_head(ss)) &&
    (!al_is_null(al_head(ss))) &&
    (!(al_eq(al_head(ss), true)))) {
    return al_cons(true, al_list(al_string_downcase(al_str(al_head(ss)))));
  } else if (al_is_null(ss)) {
    return al_cons(nullptr, al_cat("Trait error: empty :super list on trait ", al_str(tname)));
  } else if (al_is_pair(ss)) {
    return xal_t9c_super_names_loop(ss, tname, {});
  } else if (al_is_sym(ss) && (!al_is_null(ss))) {
    return al_cons(true, al_list(al_string_downcase(al_str(ss))));
  } else {
    return al_cons(nullptr, al_cat("Trait error: malformed :super list on trait ", al_str(tname)));
  }
}

/// Reads every element of a `:super ((Eq a) (Show a))` list.
// local
[[nodiscard]] XalRespair xal_t9c_super_names_loop(AlVal ss, AlSym tname, std::vector<std::string> acc) {
  if (al_is_null(ss)) {
    return al_cons(true, al_reverse(acc));
  } else if (!al_is_pair(ss)) {
    return al_cons(nullptr, al_cat("Trait error: malformed :super list on trait ", al_str(tname)));
  } else {
    const auto s = al_head(ss);
    if (al_is_pair(s) &&
      al_truthy(xal_proper_list_p(s)) &&
      al_is_sym(al_head(s)) &&
      (!al_is_null(al_head(s)))) {
      return xal_t9c_super_names_loop(
        al_tail(ss),
        tname,
        al_cons(al_string_downcase(al_str(al_head(s))), acc)
      );
    } else if (al_is_sym(s) && (!al_is_null(s)) && (!(al_eq(s, true)))) {
      return xal_t9c_super_names_loop(
        al_tail(ss),
        tname,
        al_cons(al_string_downcase(al_str(s)), acc)
      );
    } else {
      return al_cons(nullptr, al_cat("Trait error: malformed supertrait in :super of trait ", al_str(tname)));
    }
  }
}

/// Validates a `(trait (Name tyvar) [:super ...] spec ...)` declaration and returns its record with the updated owner map.
// local
[[nodiscard]] XalRespair xal_t9c_parse_trait(AlVal f, std::unordered_map<std::string, std::string> owners, std::unordered_map<std::string, bool> decls) {
  const auto hdr = al_if((al_truthy(xal_proper_list_p(f)) && al_is_pair(al_tail(f))), [&]() { return al_head(al_tail(f)); }, [&]() { return nullptr; });
  if (!(al_truthy(xal_proper_list_p(f)) && (xal_proper_list_len(f) >= int64_t{3}))) {
    return al_cons(nullptr, "Trait error: a trait needs a (TraitName tyvar) header and at least one method spec");
  } else if (!(al_is_pair(hdr) &&
    al_truthy(xal_proper_list_p(hdr)) &&
    (xal_proper_list_len(hdr) == int64_t{2}) &&
    al_is_sym(al_head(hdr)) &&
    (!al_is_null(al_head(hdr))) &&
    (!(al_eq(al_head(hdr), true))))) {
    return al_cons(nullptr, "Trait error: malformed trait header, expected (TraitName tyvar)");
  } else if (al_truthy(xal_decl_reserved_type_name_p(al_head(hdr))) ||
    (al_truthy(xal_known_type_sym_p(al_head(hdr))) &&
      (!al_truthy(xal_num_type_p(al_head(hdr))))) ||
    al_truthy([&]() -> AlVal {
      const auto low = al_string_downcase(al_str(al_head(hdr)));
      return ((xal_last_slash_loop(low, int64_t{0}, int64_t{-1}) >= int64_t{0}) &&
        (!xal_t9c_qual_name_p(low)));
    }())) {
    return al_cons(nullptr, al_cat("Trait error: invalid trait name ", al_str(al_head(hdr))));
  } else if (!al_truthy(xal_tparam_sym_valid_p(al_head(al_tail(hdr))))) {
    return al_cons(nullptr, al_cat("Trait error: invalid trait type parameter ", al_str(al_head(al_tail(hdr)))));
  } else {
    return xal_let_ok(
      (sr(
        xal_t9c_split_super(
          al_tail(al_tail(f)),
          al_head(hdr),
          al_string_downcase(al_str(al_head(al_tail(hdr))))
        )
      ))(),
      [&]() -> AlVal {
        if (al_is_null(al_tail(sr))) {
          return al_cons(nullptr, al_cat("Trait error: trait ", al_str(al_head(hdr)), " declares no method"));
        } else {
          return xal_let_ok(
            (mr(
              xal_t9c_parse_methods(
                al_tail(sr),
                al_head(hdr),
                al_string_downcase(al_str(al_head(al_tail(hdr)))),
                owners,
                decls,
                {}
              )
            ))(),
            al_cons(true, al_cons(std::vector<AlVal>{al_head(hdr), al_head(al_tail(hdr)), al_head(mr), al_head(sr)}, al_tail(mr)))
          );
        }
      }()
    );
  }
}

/// First T9C pass: builds the trait table and the global method-to-trait owner map.
// local
[[nodiscard]] XalRespair xal_t9c_collect_traits(AlVal forms, std::unordered_map<std::string, AlVal> traits, std::unordered_map<std::string, std::string> owners, std::unordered_map<std::string, bool> decls) {
  if (!al_is_pair(forms)) {
    return al_cons(true, al_cons(traits, owners));
  } else if (al_eq(xal_t9c_kind(al_head(forms)), al_sym("trait"))) {
    return xal_let_ok(
      (tr(xal_t9c_parse_trait(al_head(forms), owners, decls)))(),
      [&]() -> AlVal {
        const auto low = al_string_downcase(al_str(al_at_c<0>(al_head(tr))));
        if (al_has(traits, low)) {
          return al_cons(nullptr, al_cat("Trait error: duplicate trait declaration ", low));
        } else {
          return xal_t9c_collect_traits(
            al_tail(forms),
            al_put(traits, low, al_head(tr)),
            al_tail(tr),
            decls
          );
        }
      }()
    );
  } else {
    return xal_t9c_collect_traits(al_tail(forms), traits, owners, decls);
  }
}

/// Finds a trait method record by its lowercased name.
// local
[[nodiscard]] AlVal xal_t9c_find_method(std::vector<AlVal> ms, std::string low) {
  if (al_list_empty(ms)) {
    return nullptr;
  } else if (al_equal(al_string_downcase(al_str(al_at_c<0>(al_head(ms)))), low)) {
    return al_head(ms);
  } else {
    return xal_t9c_find_method(al_tail(ms), low);
  }
}

/// Reports the first trait method an impl failed to define, so a partial impl can never reach the kernel.
// local
[[nodiscard]] std::optional<std::string> xal_t9c_missing_method(std::vector<AlVal> ms, std::unordered_map<std::string, bool> got) {
  if (al_list_empty(ms)) {
    return std::nullopt;
  } else if (al_has(got, al_string_downcase(al_str(al_at_c<0>(al_head(ms)))))) {
    return xal_t9c_missing_method(al_tail(ms), got);
  } else {
    return al_string_downcase(al_str(al_at_c<0>(al_head(ms))));
  }
}

/// Splits an impl member def into its name, parameters, return type, own contracts and body forms.
// local
[[nodiscard]] XalRespair xal_t9c_parse_member(AlVal d, std::string what) {
  if (!(al_equal(xal_t9c_head(d), "def"))) {
    return al_cons(nullptr, al_cat("Trait error: every member of ", what, " must be a `def` form"));
  } else if (!(al_truthy(xal_proper_list_p(d)) && (xal_proper_list_len(d) >= int64_t{5}))) {
    return al_cons(nullptr, al_cat("Trait error: malformed member def in ", what));
  } else if (!(al_is_sym(al_head(al_tail(d))) &&
    (!al_is_null(al_head(al_tail(d)))) &&
    (!(al_eq(al_head(al_tail(d)), true))))) {
    return al_cons(nullptr, al_cat("Trait error: a member of ", what, " must have a plain method name"));
  } else if (!(al_eq(al_nth(int64_t{3}, d), al_sym("->")))) {
    return al_cons(nullptr, al_cat("Trait error: member ", al_str(al_head(al_tail(d))), " of ", what, " needs an explicit -> return type"));
  } else if (xal_t9c_has_bang(d)) {
    return al_cons(nullptr, al_cat("Trait error: member ", al_str(al_head(al_tail(d))), " of ", what, " may not carry an effect tag"));
  } else {
    const auto rest = al_tail(al_tail(al_tail(al_tail(al_tail(d)))));
    const auto sp = xal_t9c_split_contracts(rest, {});
    if (!al_is_pair(al_tail(sp))) {
      return al_cons(nullptr, al_cat("Trait error: member ", al_str(al_head(al_tail(d))), " of ", what, " has no body"));
    } else {
      return xal_let_ok(
        (ps(
          xal_t9c_parse_params(
            al_nth(int64_t{2}, d),
            al_cat("member ", al_str(al_head(al_tail(d))), " of ", what),
            {},
            {}
          )
        ))(),
        al_cons(true, std::vector<AlVal>{
          al_head(al_tail(d)),
          ps,
          al_nth(int64_t{4}, d),
          al_head(sp),
          al_tail(sp),
        })
      );
    }
  }
}

/// Builds the positional rename carrying a trait method's parameter names onto one impl's parameter names,
/// keeping parameter renaming separate from type-variable substitution so value binders never become type names.
// local
[[nodiscard]] std::unordered_map<std::string, AlVal> xal_t9c_contract_sub(AlVal tps, AlVal ips, std::unordered_map<std::string, AlVal> sub) {
  if ((!al_is_pair(tps)) || (!al_is_pair(ips))) {
    return sub;
  } else {
    return xal_t9c_contract_sub(
      al_tail(tps),
      al_tail(ips),
      al_put(sub, al_string_downcase(al_str(al_head(al_head(tps)))), al_head(al_head(ips)))
    );
  }
}

/// Collects the lowercase target names of a parameter rename map so inner binders colliding with them can be
/// alpha-renamed away instead of capturing free occurrences of the renamed trait parameters.
// local
[[nodiscard]] std::unordered_map<std::string, bool> xal_t9c_contract_targets(AlVal ips, std::unordered_map<std::string, bool> acc) {
  if (!al_is_pair(ips)) {
    return acc;
  } else {
    return xal_t9c_contract_targets(
      al_tail(ips),
      al_put(acc, al_string_downcase(al_str(al_head(al_head(ips)))), true)
    );
  }
}

/// Alpha-renames one local binder `(name [ty])` or `name` if it collides with `targets`, otherwise drops it from
/// `psub` when it shadows a renamed trait parameter, and substitutes any type annotation with `tsub` only.
// local
[[nodiscard]] std::vector<AlVal> xal_t9c_sc_binder(AlVal bv, std::unordered_map<std::string, AlVal> psub, std::unordered_map<std::string, AlVal> tsub, std::unordered_map<std::string, bool> targets, int64_t seq) {
  const auto typed = al_and(
    al_is_pair(bv),
    [&]() -> AlVal {
      return al_and(
        xal_proper_list_p(bv),
        [&]() -> AlVal {
          return ((xal_proper_list_len(bv) == int64_t{2}) &&
            al_is_sym(al_head(bv)) &&
            (!al_is_null(al_head(bv))));
        }
      );
    }
  );
  const auto nm = [&]() -> AlVal {
    if (al_truthy(typed)) {
      return al_head(bv);
    } else if (al_is_sym(bv) && (!al_is_null(bv))) {
      return bv;
    } else {
      return nullptr;
    }
  }();
  if (al_is_null(nm)) {
    return std::vector<AlVal>{bv, psub, targets, seq};
  } else {
    const auto low = al_string_downcase(al_str(nm));
    const auto nt = al_if(al_truthy(typed), [&]() { return xal_t9c_subst(al_nth(int64_t{1}, bv), tsub); }, [&]() { return nullptr; });
    if (al_has(targets, low)) {
      const auto fresh = al_sym(al_cat("__xat_cv_", al_str(seq)));
      const auto nbv = al_if(al_truthy(typed), [&]() { return al_list(fresh, nt); }, [&]() { return fresh; });
      return std::vector<AlVal>{
        nbv,
        al_put(psub, low, fresh),
        al_put(targets, al_string_downcase(al_str(fresh)), true),
        al_fx_add(seq, int64_t{1}),
      };
    } else {
      const auto nbv = al_if(al_truthy(typed), [&]() { return al_list(nm, nt); }, [&]() { return nm; });
      return std::vector<AlVal>{
        nbv,
        al_if(al_has(psub, low), [&]() { return al_del(psub, low); }, [&]() { return psub; }),
        targets,
        seq,
      };
    }
  }
}

/// Alpha-renames a list of parameter/bind binders for capture-avoiding contract substitution.
// local
[[nodiscard]] std::vector<AlVal> xal_t9c_sc_binders(AlVal ps, std::unordered_map<std::string, AlVal> psub, std::unordered_map<std::string, AlVal> tsub, std::unordered_map<std::string, bool> targets, int64_t seq, std::vector<AlVal> acc) {
  if (!al_is_pair(ps)) {
    return std::vector<AlVal>{xal_rev_append(acc, ps), psub, targets, seq};
  } else {
    const auto r = xal_t9c_sc_binder(al_head(ps), psub, tsub, targets, seq);
    return xal_t9c_sc_binders(
      al_tail(ps),
      al_at_c<1>(r),
      tsub,
      al_at_c<2>(r),
      al_at_c<3>(r),
      al_cons(al_at_c<0>(r), acc)
    );
  }
}

/// Alpha-renames variables bound inside a `match` pattern while leaving constructor heads and literals untouched.
// local
[[nodiscard]] std::vector<AlVal> xal_t9c_sc_pat(AlVal pat, std::unordered_map<std::string, AlVal> psub, std::unordered_map<std::string, bool> targets, int64_t seq) {
  if (al_is_sym(pat) &&
    (!al_is_null(pat)) &&
    (!(al_eq(pat, true))) &&
    (!(al_equal(al_str(pat), "_")))) {
    const auto low = al_string_downcase(al_str(pat));
    if (al_has(targets, low)) {
      const auto fresh = al_sym(al_cat("__xat_cv_", al_str(seq)));
      return std::vector<AlVal>{
        fresh,
        al_put(psub, low, fresh),
        al_put(targets, al_string_downcase(al_str(fresh)), true),
        al_fx_add(seq, int64_t{1}),
      };
    } else {
      return std::vector<AlVal>{
        pat,
        al_if(al_has(psub, low), [&]() { return al_del(psub, low); }, [&]() { return psub; }),
        targets,
        seq,
      };
    }
  } else if (al_is_pair(pat) && al_truthy(xal_proper_list_p(pat))) {
    if (al_is_sym(al_head(pat)) &&
      (!al_is_null(al_head(pat))) &&
      (al_eq(al_head(pat), al_sym("quote")) || al_eq(al_head(pat), al_sym("quasiquote")))) {
      return std::vector<AlVal>{pat, psub, targets, seq};
    } else {
      const auto r = xal_t9c_sc_pat_list(al_tail(pat), psub, targets, seq, {});
      return std::vector<AlVal>{
        al_cons(al_head(pat), al_at_c<0>(r)),
        al_at_c<1>(r),
        al_at_c<2>(r),
        al_at_c<3>(r),
      };
    }
  } else {
    return std::vector<AlVal>{pat, psub, targets, seq};
  }
}

/// Alpha-renames each subpattern of a constructor pattern in order.
// local
[[nodiscard]] std::vector<AlVal> xal_t9c_sc_pat_list(AlVal ps, std::unordered_map<std::string, AlVal> psub, std::unordered_map<std::string, bool> targets, int64_t seq, std::vector<AlVal> acc) {
  if (!al_is_pair(ps)) {
    return std::vector<AlVal>{xal_rev_append(acc, ps), psub, targets, seq};
  } else {
    const auto r = xal_t9c_sc_pat(al_head(ps), psub, targets, seq);
    return xal_t9c_sc_pat_list(
      al_tail(ps),
      al_at_c<1>(r),
      al_at_c<2>(r),
      al_at_c<3>(r),
      al_cons(al_at_c<0>(r), acc)
    );
  }
}

/// Capture-avoidingly substitutes a list of contract expressions, threading the fresh-binder counter.
// local
[[nodiscard]] std::pair<AlVal, int64_t> xal_t9c_sc_list(AlVal xs, std::unordered_map<std::string, AlVal> psub, std::unordered_map<std::string, AlVal> tsub, std::unordered_map<std::string, bool> targets, int64_t seq, std::vector<AlVal> acc) {
  if (al_is_null(xs)) {
    return std::pair<AlVal, int64_t>{al_reverse(acc), seq};
  } else if (!al_is_pair(xs)) {
    return std::pair<AlVal, int64_t>{xal_rev_append(acc, xs), seq};
  } else {
    const auto r = xal_t9c_subst_contract(al_head(xs), psub, tsub, targets, seq);
    return xal_t9c_sc_list(al_tail(xs), psub, tsub, targets, al_tail(r), al_cons(al_head(r), acc));
  }
}

/// Capture-avoidingly substitutes `let`/`let*`/`par-let` bindings in a trait contract.
// local
[[nodiscard]] std::vector<AlVal> xal_t9c_sc_binds(AlVal bs, std::unordered_map<std::string, AlVal> ipsub, std::unordered_map<std::string, AlVal> cpsub, std::unordered_map<std::string, AlVal> tsub, std::unordered_map<std::string, bool> targets, bool seq, int64_t cnt, std::vector<AlVal> acc) {
  if (!al_is_pair(bs)) {
    return std::vector<AlVal>{xal_rev_append(acc, bs), cpsub, targets, cnt};
  } else if (!(al_is_pair(al_head(bs)) &&
    al_truthy(xal_proper_list_p(al_head(bs))) &&
    (xal_proper_list_len(al_head(bs)) == int64_t{2}))) {
    return xal_t9c_sc_binds(
      al_tail(bs),
      ipsub,
      cpsub,
      tsub,
      targets,
      seq,
      cnt,
      al_cons(al_head(bs), acc)
    );
  } else {
    const auto b = al_head(bs);
    const auto ir = xal_t9c_subst_contract(al_nth(int64_t{1}, b), ipsub, tsub, targets, cnt);
    const auto br = xal_t9c_sc_binder(al_head(b), cpsub, tsub, targets, al_tail(ir));
    return xal_t9c_sc_binds(
      al_tail(bs),
      al_if(seq, [&]() { return al_at_c<1>(br); }, [&]() { return ipsub; }),
      al_at_c<1>(br),
      tsub,
      al_at_c<2>(br),
      seq,
      al_at_c<3>(br),
      al_cons(al_list(al_at_c<0>(br), al_head(ir)), acc)
    );
  }
}

/// Capture-avoidingly substitutes `match` clauses in a trait contract.
// local
[[nodiscard]] std::pair<AlVal, int64_t> xal_t9c_sc_match_cls(AlVal cls, std::unordered_map<std::string, AlVal> psub, std::unordered_map<std::string, AlVal> tsub, std::unordered_map<std::string, bool> targets, int64_t seq, std::vector<AlVal> acc) {
  if (al_is_null(cls)) {
    return std::pair<AlVal, int64_t>{al_reverse(acc), seq};
  } else if (!al_is_pair(cls)) {
    return std::pair<AlVal, int64_t>{xal_rev_append(acc, cls), seq};
  } else {
    const auto sp = xal_split_match_clause(al_head(cls));
    if (al_is_null(al_at_c<0>(sp))) {
      return xal_t9c_sc_match_cls(al_tail(cls), psub, tsub, targets, seq, al_cons(al_head(cls), acc));
    } else {
      const auto pr = xal_t9c_sc_pat(al_at_c<1>(sp), psub, targets, seq);
      const auto gr = [&]() -> AlVal {
        if (al_truthy(al_at_c<2>(sp))) {
          return xal_t9c_subst_contract(
            al_at_c<3>(sp),
            al_at_c<1>(pr),
            tsub,
            al_at_c<2>(pr),
            al_at_c<3>(pr)
          );
        } else {
          return al_cons(nullptr, al_at_c<3>(pr));
        }
      }();
      const auto br = xal_t9c_sc_list(al_at_c<4>(sp), al_at_c<1>(pr), tsub, al_at_c<2>(pr), al_tail(gr), {});
      const auto cl2 = al_if(al_truthy(al_at_c<2>(sp)), [&]() { return al_cons(al_at_c<0>(pr), al_cons(al_head(al_tail(al_head(cls))), al_cons(al_head(gr), al_head(br)))); }, [&]() { return al_cons(al_at_c<0>(pr), al_head(br)); });
      return xal_t9c_sc_match_cls(al_tail(cls), psub, tsub, targets, al_tail(br), al_cons(cl2, acc));
    }
  }
}

/// Capture-avoidingly substitutes `case` clause bodies in a trait contract without touching literal datum keys.
// local
[[nodiscard]] std::pair<AlVal, int64_t> xal_t9c_sc_case_cls(AlVal cls, std::unordered_map<std::string, AlVal> psub, std::unordered_map<std::string, AlVal> tsub, std::unordered_map<std::string, bool> targets, int64_t seq, std::vector<AlVal> acc) {
  if (al_is_null(cls)) {
    return std::pair<AlVal, int64_t>{al_reverse(acc), seq};
  } else if (!al_is_pair(cls)) {
    return std::pair<AlVal, int64_t>{xal_rev_append(acc, cls), seq};
  } else if (!(al_is_pair(al_head(cls)) && al_truthy(xal_proper_list_p(al_head(cls))))) {
    return xal_t9c_sc_case_cls(al_tail(cls), psub, tsub, targets, seq, al_cons(al_head(cls), acc));
  } else {
    const auto br = xal_t9c_sc_list(al_tail(al_head(cls)), psub, tsub, targets, seq, {});
    return xal_t9c_sc_case_cls(
      al_tail(cls),
      psub,
      tsub,
      targets,
      al_tail(br),
      al_cons(al_cons(al_head(al_head(cls)), al_head(br)), acc)
    );
  }
}

/// Capture-avoidingly substitutes `cond` clauses in a trait contract.
// local
[[nodiscard]] std::pair<AlVal, int64_t> xal_t9c_sc_cond_cls(AlVal cls, std::unordered_map<std::string, AlVal> psub, std::unordered_map<std::string, AlVal> tsub, std::unordered_map<std::string, bool> targets, int64_t seq, std::vector<AlVal> acc) {
  if (al_is_null(cls)) {
    return std::pair<AlVal, int64_t>{al_reverse(acc), seq};
  } else if (!al_is_pair(cls)) {
    return std::pair<AlVal, int64_t>{xal_rev_append(acc, cls), seq};
  } else if (!(al_is_pair(al_head(cls)) && al_truthy(xal_proper_list_p(al_head(cls))))) {
    return xal_t9c_sc_cond_cls(al_tail(cls), psub, tsub, targets, seq, al_cons(al_head(cls), acc));
  } else {
    const auto br = xal_t9c_sc_list(al_head(cls), psub, tsub, targets, seq, {});
    return xal_t9c_sc_cond_cls(
      al_tail(cls),
      psub,
      tsub,
      targets,
      al_tail(br),
      al_cons(al_head(br), acc)
    );
  }
}

/// Capture-avoiding, scope-aware substitution for trait contracts: renames free trait parameters via `psub`
/// (alpha-renaming any colliding local binder), substitutes type annotations via `tsub` only, and preserves quotes.
// local
[[nodiscard]] std::pair<AlVal, int64_t> xal_t9c_subst_contract(AlVal e, std::unordered_map<std::string, AlVal> psub, std::unordered_map<std::string, AlVal> tsub, std::unordered_map<std::string, bool> targets, int64_t seq) {
  if (al_is_sym(e) && (!al_is_null(e))) {
    const auto low = al_string_downcase(al_str(e));
    return std::pair<AlVal, int64_t>{al_if(al_has(psub, low), [&]() { return al_get(psub, low); }, [&]() { return e; }), seq};
  } else if (!al_is_pair(e)) {
    return std::pair<AlVal, int64_t>{e, seq};
  } else if (!al_truthy(xal_proper_list_p(e))) {
    return std::pair<AlVal, int64_t>{e, seq};
  } else if (al_eq(al_head(e), al_sym("quote")) ||
    al_eq(al_head(e), al_sym("quasiquote")) ||
    al_eq(al_head(e), al_sym("__xa_vec_lit"))) {
    return std::pair<AlVal, int64_t>{e, seq};
  } else {
    const auto hn = xal_t9c_head(e);
    if ((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) &&
      al_is_pair(al_tail(e))) {
      const auto br = xal_t9c_sc_binds(
        al_head(al_tail(e)),
        psub,
        psub,
        tsub,
        targets,
        al_equal(hn, "let*"),
        seq,
        {}
      );
      const auto bod = xal_t9c_sc_list(
        al_tail(al_tail(e)),
        al_at_c<1>(br),
        tsub,
        al_at_c<2>(br),
        al_at_c<3>(br),
        {}
      );
      return std::pair<AlVal, int64_t>{al_cons(al_head(e), al_cons(al_at_c<0>(br), al_head(bod))), al_tail(bod)};
    } else if (al_equal(hn, "lambda") && al_is_pair(al_tail(e))) {
      const auto pr = xal_t9c_sc_binders(al_head(al_tail(e)), psub, tsub, targets, seq, {});
      const auto rest = al_tail(al_tail(e));
      const auto hasr = (al_is_pair(rest) && al_eq(al_head(rest), al_sym("->")) && al_is_pair(al_tail(rest)));
      const auto pre = al_if(al_truthy(hasr), [&]() { return al_list(al_sym("->"), xal_t9c_subst(al_nth(int64_t{1}, rest), tsub)); }, [&]() { return nullptr; });
      const auto bod = xal_t9c_sc_list(
        al_if(al_truthy(hasr), [&]() { return al_tail(al_tail(rest)); }, [&]() { return rest; }),
        al_at_c<1>(pr),
        tsub,
        al_at_c<2>(pr),
        al_at_c<3>(pr),
        {}
      );
      return std::pair<AlVal, int64_t>{al_cons(al_head(e), al_cons(al_at_c<0>(pr), xal_append_fast(pre, al_head(bod)))), al_tail(bod)};
    } else if ((al_equal(hn, "bind") || al_equal(hn, "mv-let")) &&
      al_is_pair(al_tail(e)) &&
      al_is_pair(al_tail(al_tail(e)))) {
      const auto prod = xal_t9c_subst_contract(al_nth(int64_t{2}, e), psub, tsub, targets, seq);
      const auto pr = xal_t9c_sc_binders(al_head(al_tail(e)), psub, tsub, targets, al_tail(prod), {});
      const auto bod = xal_t9c_sc_list(
        al_tail(al_tail(al_tail(e))),
        al_at_c<1>(pr),
        tsub,
        al_at_c<2>(pr),
        al_at_c<3>(pr),
        {}
      );
      return std::pair<AlVal, int64_t>{al_cons(al_head(e), al_cons(al_at_c<0>(pr), al_cons(al_head(prod), al_head(bod)))), al_tail(bod)};
    } else if (al_equal(hn, "match") && al_is_pair(al_tail(e))) {
      const auto sr = xal_t9c_subst_contract(al_head(al_tail(e)), psub, tsub, targets, seq);
      const auto cr = xal_t9c_sc_match_cls(al_tail(al_tail(e)), psub, tsub, targets, al_tail(sr), {});
      return std::pair<AlVal, int64_t>{al_cons(al_head(e), al_cons(al_head(sr), al_head(cr))), al_tail(cr)};
    } else if (al_equal(hn, "case") && al_is_pair(al_tail(e))) {
      const auto sr = xal_t9c_subst_contract(al_head(al_tail(e)), psub, tsub, targets, seq);
      const auto cr = xal_t9c_sc_case_cls(al_tail(al_tail(e)), psub, tsub, targets, al_tail(sr), {});
      return std::pair<AlVal, int64_t>{al_cons(al_head(e), al_cons(al_head(sr), al_head(cr))), al_tail(cr)};
    } else if (al_equal(hn, "cond")) {
      const auto cr = xal_t9c_sc_cond_cls(al_tail(e), psub, tsub, targets, seq, {});
      return std::pair<AlVal, int64_t>{al_cons(al_head(e), al_head(cr)), al_tail(cr)};
    } else if (al_is_sym(al_head(e))) {
      const auto ar = xal_t9c_sc_list(al_tail(e), psub, tsub, targets, seq, {});
      return std::pair<AlVal, int64_t>{al_cons(al_head(e), al_head(ar)), al_tail(ar)};
    } else {
      return xal_t9c_sc_list(e, psub, tsub, targets, seq, {});
    }
  }
}

/// Lowercase hex digit of one nibble, the alphabet of the `z<hh>` escape of the shared naming contract.
// local
[[nodiscard]] std::string xal_t9c_hex(int64_t v) {
  return al_sub("0123456789abcdef", v, al_fx_add(v, int64_t{1}));
}

/// Z-encodes one lowercased name component in O(N) time using chunk accumulation and `bytes-concat`.
// local
[[nodiscard]] std::string xal_t9c_zenc_loop(std::string s, int64_t i, int64_t n, int64_t seg, auto acc) {
  if (i >= n) {
    if (al_is_null(acc) && (seg == int64_t{0})) {
      return s;
    } else {
      return al_bytes_concat(al_reverse(al_if((seg < n), [&]() { return al_cons(al_sub(s, seg, n), acc); }, [&]() { return acc; })));
    }
  } else {
    const auto c = al_at(s, i);
    if ((!(c == int64_t{122})) &&
      (((c >= int64_t{97}) && (c <= int64_t{122})) || ((c >= int64_t{48}) && (c <= int64_t{57})))) {
      return xal_t9c_zenc_loop(s, al_fx_add(i, int64_t{1}), n, seg, acc);
    } else {
      const auto acc1 = al_if((i > seg), [&]() { return al_cons(al_sub(s, seg, i), acc); }, [&]() { return acc; });
      const auto esc = al_if((c == int64_t{122}), [&]() { return "zz"; }, [&]() { return al_cat("z", xal_t9c_hex(al_shr(c, int64_t{4})), xal_t9c_hex((c & int64_t{15}))); });
      return xal_t9c_zenc_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        al_fx_add(i, int64_t{1}),
        al_cons(esc, acc1)
      );
    }
  }
}

/// Z-encoded component of a generated name.
// local
[[nodiscard]] std::string xal_t9c_zenc(std::string s) {
  return xal_t9c_zenc_loop(s, int64_t{0}, al_len(s), int64_t{0}, nullptr);
}

/// The compiler's impl helper name `__xat_impl_<trait>_<type>_<method>`, so an extracted theorem names the very
/// function the compiled binary calls.  The trait component carries the qualified `m/ord`, while the method
/// component uses the unqualified BASE name `cmp`, matching `xa-tr-base-name`.
// local
[[nodiscard]] AlSym xal_t9c_impl_name(std::string tlow, std::string ty, std::string mlow) {
  return al_sym(al_cat("__xat_impl_", xal_t9c_zenc(tlow), "_", xal_t9c_zenc(ty), "_", xal_t9c_zenc(xal_t9c_base_name(mlow))));
}

/// Checks one impl member against its trait method and lowers it to a concrete `__xat_impl_...` defun whose
/// trait contracts, renamed positionally without variable capture, precede the impl's own contracts and body.
// local
[[nodiscard]] XalRespair xal_t9c_lower_member(AlVal mem, std::vector<AlVal> trec, std::string tlow, std::string ctys, AlVal hty, std::string what) {
  return xal_let_ok(
    (mr(xal_t9c_parse_member(mem, what)))(),
    [&]() -> AlVal {
      const auto mlow = al_string_downcase(al_str(al_at_c<0>(mr)));
      const auto tm = xal_t9c_find_method(al_at_c<2>(trec), mlow);
      if (al_is_null(tm)) {
        return al_cons(nullptr, al_cat("Trait error: ", what, " defines unknown method ", mlow));
      } else if (!(xal_proper_list_len(al_at_c<1>(mr)) == xal_proper_list_len(al_at_c<1>(tm)))) {
        return al_cons(nullptr, al_cat("Trait error: ", what, " method ", mlow, " has the wrong parameter count"));
      } else {
        const auto tsub = al_put(AlMap{}, al_string_downcase(al_str(al_at_c<1>(trec))), hty);
        const auto wantp = xal_t9c_subst(al_at_c<1>(tm), tsub);
        const auto wantr = xal_t9c_subst(al_at_c<2>(tm), tsub);
        if (!(xal_t9c_param_types_eq_p(wantp, al_at_c<1>(mr)))) {
          return al_cons(nullptr, al_cat("Trait error: ", what, " method ", mlow, " has a parameter type that differs from the trait signature"));
        } else if (!(xal_t9c_type_eq_p(wantr, al_at_c<2>(mr)))) {
          return al_cons(nullptr, al_cat("Trait error: ", what, " method ", mlow, " has a return type that differs from the trait signature"));
        } else {
          const auto psub = xal_t9c_contract_sub(al_at_c<1>(tm), al_at_c<1>(mr), {});
          const auto targets = xal_t9c_contract_targets(al_at_c<1>(mr), {});
          const auto tcs = al_head(xal_t9c_sc_list(al_at_c<3>(tm), psub, tsub, targets, int64_t{0}, {}));
          const auto nm = xal_t9c_impl_name(tlow, ctys, mlow);
          return al_cons(true, al_cons(mlow, al_cons(al_sym("def"), al_cons(nm, al_cons(al_at_c<1>(mr), al_cons(al_sym("->"), al_cons(al_at_c<2>(mr), xal_append_fast(tcs, xal_append_fast(al_at_c<3>(mr), al_at_c<4>(mr))))))))));
        }
      }
    }()
  );
}

/// Lowers every member of one impl block in source order, rejecting duplicate members.
// local
[[nodiscard]] XalRespair xal_t9c_lower_members(AlVal ms, std::vector<AlVal> trec, std::string tlow, std::string ctys, AlVal hty, std::string what, std::unordered_map<std::string, bool> got, std::vector<AlVal> acc) {
  if (al_is_null(ms)) {
    return al_cons(true, al_cons(al_reverse(acc), got));
  } else if (!al_is_pair(ms)) {
    return al_cons(nullptr, al_cat("Trait error: malformed member list in ", what));
  } else {
    return xal_let_ok(
      (lr(xal_t9c_lower_member(al_head(ms), trec, tlow, ctys, hty, what)))(),
      [&]() -> AlVal {
        if (al_has(got, al_head(lr))) {
          return al_cons(nullptr, al_cat("Trait error: duplicate member ", al_head(lr), " in ", what));
        } else {
          return xal_t9c_lower_members(
            al_tail(ms),
            trec,
            tlow,
            ctys,
            hty,
            what,
            al_put(got, al_head(lr), true),
            al_cons(al_tail(lr), acc)
          );
        }
      }()
    );
  }
}

/// The lowercased supertrait names of a parsed trait record (empty for a trait with no `:super`).
// local
[[nodiscard]] std::vector<std::string> xal_t9c_trait_supers(std::vector<AlVal> trec) {
  if (al_len(trec) >= int64_t{4}) {
    return al_at_c<3>(trec);
  } else {
    return {};
  }
}

/// The default body of a trait method record, or nil for a bodyless spec.
// local
[[nodiscard]] AlVal xal_t9c_method_body(std::vector<AlVal> m) {
  if (al_len(m) >= int64_t{5}) {
    return al_at_c<4>(m);
  } else {
    return nullptr;
  }
}

/// Worklist closure over the supertrait relation: every name must be a declared trait, and the bounded fuel
/// makes the walk total even on a malformed table.
// local
[[nodiscard]] XalRespair xal_t9c_closure_loop(std::vector<std::string> work, std::unordered_map<std::string, AlVal> traits, int64_t fuel, std::unordered_map<std::string, bool> seen, std::vector<std::string> acc) {
  if (al_list_empty(work)) {
    return al_cons(true, al_reverse(acc));
  } else if (fuel <= int64_t{0}) {
    return al_cons(nullptr, "Trait error: supertrait chain is too deep");
  } else if (!(al_has(traits, al_head(work)))) {
    return al_cons(nullptr, al_cat("Trait error: undeclared supertrait ", al_head(work)));
  } else if (al_has(seen, al_head(work))) {
    return xal_t9c_closure_loop(al_tail(work), traits, al_fx_sub(fuel, int64_t{1}), seen, acc);
  } else {
    return xal_t9c_closure_loop(
      xal_append_fast(
        xal_t9c_trait_supers(al_narrow<std::vector<AlVal>>(al_get(traits, al_head(work)))),
        al_tail(work)
      ),
      traits,
      al_fx_sub(fuel, int64_t{1}),
      al_put(seen, al_head(work), true),
      al_cons(al_head(work), acc)
    );
  }
}

/// Transitive supertrait closure of one trait's direct supertraits.
// local
[[nodiscard]] XalRespair xal_t9c_supers_of(std::string tlow, std::unordered_map<std::string, AlVal> traits) {
  return xal_t9c_closure_loop(
    xal_t9c_trait_supers(al_narrow<std::vector<AlVal>>(al_get(traits, tlow))),
    traits,
    int64_t{512},
    {},
    {}
  );
}

/// Rejects an undeclared supertrait and any supertrait cycle (a trait that is its own supertrait).
// local
[[nodiscard]] XalRespair xal_t9c_check_supers(std::vector<std::string> keys, std::unordered_map<std::string, AlVal> traits) {
  if (al_list_empty(keys)) {
    return al_cons(true, nullptr);
  } else {
    return xal_let_ok(
      (cl(xal_t9c_supers_of(al_head(keys), traits)))(),
      al_if(xal_t9c_str_mem_p(al_head(keys), cl), [&]() { return al_cons(nullptr, al_cat("Trait error: supertrait cycle involving trait ", al_head(keys))); }, [&]() { return xal_t9c_check_supers(al_tail(keys), traits); })
    );
  }
}

/// Collects every `(impl (Trait Ty) ...)` pair of the program, so an impl's supertrait obligations can be
/// checked against impls declared later in the file.
// local
[[nodiscard]] std::vector<AlVal> xal_t9c_impl_pairs(AlVal forms, std::unordered_map<std::string, bool> mts, std::vector<AlVal> acc) {
  if (!al_is_pair(forms)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(forms);
    if ((!(al_eq(xal_t9c_kind(f), al_sym("impl")))) || al_truthy(xal_t9c_param_impl_p(f))) {
      return xal_t9c_impl_pairs(al_tail(forms), mts, acc);
    } else {
      const auto hdr = al_if((al_truthy(xal_proper_list_p(f)) && al_is_pair(al_tail(f))), [&]() { return al_head(al_tail(f)); }, [&]() { return nullptr; });
      return xal_t9c_impl_pairs(
        al_tail(forms),
        mts,
        [&]() -> AlVal {
          if (!(al_is_pair(hdr) &&
            al_truthy(xal_proper_list_p(hdr)) &&
            (xal_proper_list_len(hdr) == int64_t{2}) &&
            al_is_sym(al_head(hdr)) &&
            (!al_is_null(al_head(hdr))))) {
            return acc;
          } else if (al_is_sym(al_nth(int64_t{1}, hdr)) && (!(al_is_null(al_nth(int64_t{1}, hdr))))) {
            return al_cons(al_cons(al_string_downcase(al_str(al_head(hdr))), al_string_downcase(al_str(al_nth(int64_t{1}, hdr)))), acc);
          } else if (al_is_pair(al_nth(int64_t{1}, hdr))) {
            return al_cons(al_cons(al_string_downcase(al_str(al_head(hdr))), xal_t9c_ty_key(xal_t9c_ty_of(al_nth(int64_t{1}, hdr), {}, mts))), acc);
          } else {
            return acc;
          }
        }()
      );
    }
  }
}

/// Tests membership of a `(trait . type)` impl pair in the program's collected impl list.
// local
[[nodiscard]] bool xal_t9c_pair_mem_p(std::string tlow, std::string ty, std::vector<AlVal> ps) {
  if (al_list_empty(ps)) {
    return false;
  } else if (al_equal(al_head(al_head(ps)), tlow) && al_equal(al_tail(al_head(ps)), ty)) {
    return true;
  } else {
    return xal_t9c_pair_mem_p(tlow, ty, al_tail(ps));
  }
}

/// Every supertrait of an implemented trait must itself be implemented for the same concrete type.
// local
[[nodiscard]] XalRespair xal_t9c_check_super_impls_1(std::vector<std::string> sups, std::string ty, std::string tlow, std::vector<AlVal> ps) {
  if (al_list_empty(sups)) {
    return al_cons(true, nullptr);
  } else if (xal_t9c_pair_mem_p(al_head(sups), ty, ps)) {
    return xal_t9c_check_super_impls_1(al_tail(sups), ty, tlow, ps);
  } else {
    return al_cons(nullptr, al_cat("Trait error: impl of trait ", tlow, " for ", ty, " needs an impl of its supertrait ", al_head(sups), " for ", ty));
  }
}

/// Checks the supertrait obligation of every impl in the program.
// local
[[nodiscard]] XalRespair xal_t9c_check_super_impls(std::vector<AlVal> ps, std::vector<AlVal> all, std::unordered_map<std::string, AlVal> traits) {
  if (al_list_empty(ps)) {
    return al_cons(true, nullptr);
  } else {
    const auto tlow = al_head(al_head(ps));
    if (!(al_has(traits, tlow))) {
      return xal_t9c_check_super_impls(al_tail(ps), all, traits);
    } else {
      return xal_let_ok(
        (sups(xal_t9c_supers_of(tlow, traits)))(_r(xal_t9c_check_super_impls_1(sups, al_tail(al_head(ps)), tlow, all))),
        xal_t9c_check_super_impls(al_tail(ps), all, traits)
      );
    }
  }
}

/// Instantiates every trait default method an impl omitted, at the impl's concrete type, and lowers it like an
/// ordinary member so the trait's contracts are verified at that type; a bodyless method stays mandatory.
// local
[[nodiscard]] XalRespair xal_t9c_add_defaults(std::vector<AlVal> ms, std::vector<AlVal> trec, std::string tlow, std::string ctys, AlVal hty, std::string what, std::unordered_map<std::string, bool> got, std::vector<AlVal> acc) {
  if (al_list_empty(ms)) {
    return al_cons(true, al_reverse(acc));
  } else if (al_has(got, al_string_downcase(al_str(al_at_c<0>(al_head(ms)))))) {
    return xal_t9c_add_defaults(al_tail(ms), trec, tlow, ctys, hty, what, got, acc);
  } else if (al_is_null(xal_t9c_method_body(al_head(ms)))) {
    return al_cons(nullptr, al_cat("Trait error: ", what, " is missing method ", al_string_downcase(al_str(al_at_c<0>(al_head(ms))))));
  } else {
    const auto m = al_head(ms);
    const auto tvlow = al_string_downcase(al_str(al_at_c<1>(trec)));
    const auto tsub = al_put(AlMap{}, tvlow, hty);
    const auto tvset = al_put(AlMap{}, tvlow, true);
    const auto nps = xal_t9c_subst_binders(al_at_c<1>(m), tsub, {});
    const auto nret = xal_t9c_subst(al_at_c<2>(m), tsub);
    return xal_let_ok(
      (nbody(xal_t9c_inst_list(xal_t9c_method_body(m), tsub, tvset, {})))(),
      [&]() -> AlVal {
        const auto synth = al_cons(al_sym("def"), al_cons(al_at_c<0>(m), al_cons(nps, al_cons(al_sym("->"), al_cons(nret, nbody)))));
        return xal_let_ok(
          (lr(xal_t9c_lower_member(synth, trec, tlow, ctys, hty, what)))(),
          xal_t9c_add_defaults(
            al_tail(ms),
            trec,
            tlow,
            ctys,
            hty,
            what,
            got,
            al_cons(al_tail(lr), acc)
          )
        );
      }()
    );
  }
}

/// Validates an `(impl (Trait Ty) def ...)` block and returns its key together with the generated defuns.
/// `Ty` is a type NAME or, for a monomorphized parameterized impl, a concrete container type expression
/// whose canonical key (`(list i64)`) becomes the type component of the lowered helper names.
// local
[[nodiscard]] XalRespair xal_t9c_lower_impl(AlVal f, std::unordered_map<std::string, AlVal> traits, std::unordered_map<std::string, bool> impls, std::unordered_map<std::string, bool> mts, bool gen) {
  const auto hdr = al_if((al_truthy(xal_proper_list_p(f)) && al_is_pair(al_tail(f))), [&]() { return al_head(al_tail(f)); }, [&]() { return nullptr; });
  if (!(al_truthy(xal_proper_list_p(f)) && (xal_proper_list_len(f) >= int64_t{2}))) {
    return al_cons(nullptr, "Trait error: malformed impl block");
  } else if (!(al_is_pair(hdr) &&
    al_truthy(xal_proper_list_p(hdr)) &&
    (xal_proper_list_len(hdr) == int64_t{2}) &&
    al_is_sym(al_head(hdr)) &&
    (!al_is_null(al_head(hdr))) &&
    ((al_is_sym(al_nth(int64_t{1}, hdr)) && (!(al_is_null(al_nth(int64_t{1}, hdr))))) ||
      (al_is_pair(al_nth(int64_t{1}, hdr)) &&
        al_truthy(xal_proper_list_p(al_nth(int64_t{1}, hdr))))))) {
    return al_cons(nullptr, "Trait error: malformed impl header, expected (TraitName ConcreteType)");
  } else {
    const auto tlow = al_string_downcase(al_str(al_head(hdr)));
    const auto hty = al_nth(int64_t{1}, hdr);
    const auto cty = xal_t9c_ty_of(hty, {}, mts);
    const auto ctys = [&]() -> AlVal {
      if (al_is_sym(hty)) {
        return al_string_downcase(al_str(hty));
      } else if (al_is_null(cty)) {
        return al_format_sexp(hty);
      } else {
        return xal_t9c_ty_key(cty);
      }
    }();
    const auto what = al_cat("impl (", tlow, " ", ctys, ")");
    const auto key = al_cat(tlow, "/", ctys);
    if (!(al_has(traits, tlow))) {
      return al_cons(nullptr, al_cat("Trait error: impl of undeclared trait ", tlow));
    } else if (!(xal_t9c_concrete_ty_p(cty, mts) || (gen && al_truthy(xal_t9c_container_ty_p(cty, mts))))) {
      return al_cons(nullptr, al_cat("Trait error: unmodeled trait type ", ctys, "; only i64, bool, str and declared pure struct or data types whose fields are", " themselves modelled may carry an impl, and a container type only through a", " parameterized impl"));
    } else if (al_has(impls, key)) {
      return al_cons(nullptr, al_cat("Trait error: duplicate impl of trait ", tlow, " for ", ctys));
    } else {
      const auto trec = al_get(traits, tlow);
      return xal_let_ok(
        (lr(xal_t9c_lower_members(al_tail(al_tail(f)), trec, tlow, ctys, hty, what, {}, {})))(),
        xal_let_ok(
          (dr(xal_t9c_add_defaults(al_at_c<2>(trec), trec, tlow, ctys, hty, what, al_tail(lr), {})))(),
          al_cons(true, al_cons(key, xal_append_fast(al_head(lr), dr)))
        )
      );
    }
  }
}

/// Validates one type variable's list of trait bounds `(Trait1 Trait2 ...)`, rejecting undeclared or duplicate bounds.
// local
[[nodiscard]] XalRespair xal_t9c_parse_bounds(AlVal ts, AlSym fname, AlVal tv, std::unordered_map<std::string, AlVal> traits, std::unordered_map<std::string, bool> seen, std::vector<std::string> acc) {
  if (!al_is_pair(ts)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto tn = al_head(ts);
    const auto tlow = al_if((al_is_sym(tn) && (!al_is_null(tn))), [&]() { return al_string_downcase(al_str(tn)); }, [&]() { return ""; });
    if (!(al_has(traits, tlow))) {
      return al_cons(nullptr, al_cat("Trait error: generic ", al_str(fname), " constrains ", al_str(tv), " by undeclared trait ", al_str(tn)));
    } else if (al_has(seen, tlow)) {
      return al_cons(nullptr, al_cat("Trait error: duplicate trait constraint ", tlow, " on ", al_str(tv), " in generic ", al_str(fname)));
    } else {
      return xal_t9c_parse_bounds(
        al_tail(ts),
        fname,
        tv,
        traits,
        al_put(seen, tlow, true),
        al_cons(tlow, acc)
      );
    }
  }
}

/// Closes a type variable's declared trait bounds under the supertrait relation: a bound `Ord` whose
/// `:super` names `Eq` grants `Eq` on that variable inside the constrained generic.
// local
[[nodiscard]] XalRespair xal_t9c_close_bounds(std::vector<std::string> bs, std::unordered_map<std::string, AlVal> traits) {
  if (al_list_empty(bs)) {
    return al_cons(true, bs);
  } else {
    return xal_t9c_closure_loop(bs, traits, int64_t{512}, {}, {});
  }
}

/// Parses a constrained generic header, partitioning `(tyvar Trait ...)` constraints from preserved `!e` binders
/// and rejecting a bare value type parameter or a constraint naming an undeclared or duplicate trait.
// local
[[nodiscard]] XalRespair xal_t9c_parse_hdr(AlVal xs, AlSym fname, std::unordered_map<std::string, AlVal> traits, std::unordered_map<std::string, bool> seen, std::vector<AlVal> cacc, std::vector<AlVal> eacc) {
  if (al_is_null(xs)) {
    return al_cons(true, al_cons(al_reverse(cacc), al_reverse(eacc)));
  } else if (!al_is_pair(xs)) {
    return al_cons(nullptr, al_cat("Trait error: malformed header of generic ", al_str(fname)));
  } else if (al_truthy(xal_sym_bang_p(al_head(xs)))) {
    if (!al_truthy(xal_eff_var_sym_p(al_head(xs)))) {
      return al_cons(nullptr, al_cat("Trait error: invalid effect binder ", al_str(al_head(xs)), " in generic ", al_str(fname)));
    } else {
      return xal_t9c_parse_hdr(al_tail(xs), fname, traits, seen, cacc, al_cons(al_head(xs), eacc));
    }
  } else if (!(al_is_pair(al_head(xs)) &&
    al_truthy(xal_proper_list_p(al_head(xs))) &&
    (xal_proper_list_len(al_head(xs)) >= int64_t{2}))) {
    return al_cons(nullptr, al_cat("Trait error: every type parameter of constrained generic ", al_str(fname), " must be a (tyvar Trait ...) constraint"));
  } else {
    const auto tv = al_head(al_head(xs));
    if (!al_truthy(xal_tparam_sym_valid_p(tv))) {
      return al_cons(nullptr, al_cat("Trait error: invalid constrained type parameter ", al_str(tv), " in generic ", al_str(fname)));
    } else if (al_has(seen, al_string_downcase(al_str(tv)))) {
      return al_cons(nullptr, al_cat("Trait error: duplicate type parameter ", al_str(tv), " in generic ", al_str(fname)));
    } else {
      return xal_let_ok(
        (bnds0(xal_t9c_parse_bounds(al_tail(al_head(xs)), fname, tv, traits, {}, {})))(bnds(xal_t9c_close_bounds(bnds0, traits))),
        xal_t9c_parse_hdr(
          al_tail(xs),
          fname,
          traits,
          al_put(seen, al_string_downcase(al_str(tv)), true),
          al_cons(al_cons(tv, bnds), cacc),
          eacc
        )
      );
    }
  }
}

/// True for a type expression built only from proper lists: a dotted one is refused rather than carried into
/// substitution, where it would crash the pass instead of failing closed.
// local
[[nodiscard]] bool xal_t9c_ty_proper_p(AlVal ty) {
  if (!al_is_pair(ty)) {
    return true;
  } else if (!al_truthy(xal_proper_list_p(ty))) {
    return false;
  } else {
    return xal_t9c_ty_proper_list_p(ty);
  }
}

/// Component check of `xal-t9c-ty-proper-p`.
// local
[[nodiscard]] bool xal_t9c_ty_proper_list_p(AlVal xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (!al_is_pair(xs)) {
    return false;
  } else if (!xal_t9c_ty_proper_p(al_head(xs))) {
    return false;
  } else {
    return xal_t9c_ty_proper_list_p(al_tail(xs));
  }
}

/// Refuses a constrained generic whose parameter list carries a type expression this pass cannot substitute.
// local
[[nodiscard]] XalRespair xal_t9c_params_proper_p(AlVal ps, AlSym fname) {
  if (!al_is_pair(ps)) {
    return al_cons(true, true);
  } else if (al_is_pair(al_head(ps)) &&
    al_truthy(xal_proper_list_p(al_head(ps))) &&
    (xal_proper_list_len(al_head(ps)) >= int64_t{2}) &&
    (!(xal_t9c_ty_proper_p(al_nth(int64_t{1}, al_head(ps)))))) {
    return al_cons(nullptr, al_cat("Trait error: malformed parameter type in constrained generic ", al_str(fname)));
  } else {
    return xal_t9c_params_proper_p(al_tail(ps), fname);
  }
}

/// Parses a constrained generic def into `(vec keyword name constraints effects params signature tail)`.
// local
[[nodiscard]] XalRespair xal_t9c_parse_generic(AlVal f, std::unordered_map<std::string, AlVal> traits, std::unordered_map<std::string, bool> decls) {
  const auto hdr = al_if((al_truthy(xal_proper_list_p(f)) && al_is_pair(al_tail(f))), [&]() { return al_head(al_tail(f)); }, [&]() { return nullptr; });
  if (!(al_truthy(xal_proper_list_p(f)) &&
    (xal_proper_list_len(f) >= int64_t{4}) &&
    al_is_pair(hdr) &&
    al_truthy(xal_proper_list_p(hdr)) &&
    al_is_sym(al_head(hdr)) &&
    (!al_is_null(al_head(hdr))) &&
    (!(al_eq(al_head(hdr), true))))) {
    return al_cons(nullptr, "Trait error: malformed constrained generic def");
  } else {
    const auto fname = al_head(hdr);
    if (xal_t9c_reserved_name_p(fname) || al_has(decls, al_string_downcase(al_str(fname)))) {
      return al_cons(nullptr, al_cat("Trait error: reserved name: constrained generic ", al_str(fname), " shadows a builtin, special form, declaration keyword, type name", " or another declaration of this program"));
    } else {
      return xal_let_ok(
        (_pp(xal_t9c_params_proper_p(al_nth(int64_t{2}, f), fname)))(hr(xal_t9c_parse_hdr(al_tail(hdr), fname, traits, {}, {}, {}))),
        [&]() -> AlVal {
          const auto rest = al_tail(al_tail(al_tail(f)));
          const auto n1 = ((al_is_pair(rest) && al_eq(al_head(rest), al_sym("->")) && al_is_pair(al_tail(rest))) ? int64_t{2} : int64_t{0});
          const auto sp1 = xal_t9c_split_at(rest, n1, {});
          const auto n2 = ((al_is_pair(al_tail(sp1)) && xal_t9c_eff_spec_p(al_head(al_tail(sp1)))) ? int64_t{1} : int64_t{0});
          const auto sp2 = xal_t9c_split_at(al_tail(sp1), n2, {});
          return al_cons(true, std::vector<AlVal>{
            al_head(f),
            fname,
            al_head(hr),
            al_tail(hr),
            al_nth(int64_t{2}, f),
            xal_append_fast(al_head(sp1), al_head(sp2)),
            al_tail(sp2),
          });
        }()
      );
    }
  }
}

/// Maps each constrained type variable to its concrete instantiation for one product combination.
// local
[[nodiscard]] std::unordered_map<std::string, AlVal> xal_t9c_build_sub(std::vector<AlVal> cs, std::vector<std::string> tys, std::unordered_map<std::string, AlVal> sub) {
  if (al_list_empty(cs) || al_list_empty(tys)) {
    return sub;
  } else {
    return xal_t9c_build_sub(
      al_tail(cs),
      al_tail(tys),
      al_put(sub, al_string_downcase(al_str(al_head(al_head(cs)))), al_sym(al_head(tys)))
    );
  }
}

/// Set of a generic's constrained type variables mapped to their lists of required trait names.
// local
[[nodiscard]] std::unordered_map<std::string, AlVal> xal_t9c_tvset(std::vector<AlVal> cs, std::unordered_map<std::string, AlVal> acc) {
  if (al_list_empty(cs)) {
    return acc;
  } else {
    return xal_t9c_tvset(
      al_tail(cs),
      al_put(acc, al_string_downcase(al_str(al_head(al_head(cs)))), al_tail(al_head(cs)))
    );
  }
}

/// Collects z-encoded instance type suffixes in O(N) time.
// local
[[nodiscard]] std::vector<std::string> xal_t9c_inst_parts(std::vector<std::string> tys, auto acc) {
  if (al_list_empty(tys)) {
    return al_reverse(acc);
  } else {
    return xal_t9c_inst_parts(al_tail(tys), al_cons(xal_t9c_zenc(al_head(tys)), al_cons("_", acc)));
  }
}

/// Builds the locked instance name `<fname>__xat_<ty1>[_<ty2>...]`.
// local
[[nodiscard]] std::string xal_t9c_inst_name(AlSym fname, std::vector<std::string> tys, std::string acc) {
  return al_bytes_concat(al_cons(al_str(fname), al_cons("__xat", al_cons(acc, xal_t9c_inst_parts(tys, nullptr)))));
}

/// Rewrites a binder's declared type while leaving the bound name alone (supporting inline-refined params too).
// local
[[nodiscard]] AlVal xal_t9c_subst_binder(AlVal bv, std::unordered_map<std::string, AlVal> sub) {
  if (al_is_pair(bv) &&
    al_truthy(xal_proper_list_p(bv)) &&
    (xal_proper_list_len(bv) == int64_t{2})) {
    return al_list(al_head(bv), xal_t9c_subst(al_nth(int64_t{1}, bv), sub));
  } else if (al_is_pair(bv) &&
    al_truthy(xal_proper_list_p(bv)) &&
    (xal_proper_list_len(bv) == int64_t{3})) {
    return al_list(al_head(bv), xal_t9c_subst(al_nth(int64_t{1}, bv), sub), al_nth(int64_t{2}, bv));
  } else {
    return bv;
  }
}

/// Substitutes the declared type of every typed entry in a parameter or binder list.
// local
[[nodiscard]] AlVal xal_t9c_subst_binders(AlVal ps, std::unordered_map<std::string, AlVal> sub, std::vector<AlVal> acc) {
  if (!al_is_pair(ps)) {
    return xal_rev_append(acc, ps);
  } else {
    return xal_t9c_subst_binders(
      al_tail(ps),
      sub,
      al_cons(xal_t9c_subst_binder(al_head(ps), sub), acc)
    );
  }
}

/// Instantiates a generic body: type variables are replaced inside type annotations only, and one found in a
/// value position fails closed instead of silently becoming a concrete type name.
// local
[[nodiscard]] XalRespair xal_t9c_inst_expr(AlVal e, std::unordered_map<std::string, AlVal> sub, std::unordered_map<std::string, AlVal> tvset) {
  if (al_is_sym(e) && (!al_is_null(e)) && al_has(tvset, al_string_downcase(al_str(e)))) {
    return al_cons(nullptr, al_cat("Trait error: type variable ", al_string_downcase(al_str(e)), " used in a value position of a constrained generic"));
  } else if (!al_is_pair(e)) {
    return al_cons(true, e);
  } else if (al_eq(al_head(e), al_sym("quote")) || al_eq(al_head(e), al_sym("quasiquote"))) {
    return al_cons(true, e);
  } else {
    const auto hn = xal_t9c_head(e);
    if (al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) {
      return xal_t9c_inst_let(e, sub, tvset);
    } else if (al_equal(hn, "lambda")) {
      return xal_t9c_inst_lambda(e, sub, tvset);
    } else if (al_equal(hn, "bind") || al_equal(hn, "mv-let")) {
      return xal_t9c_inst_bind(e, sub, tvset);
    } else {
      return xal_t9c_inst_list(e, sub, tvset, {});
    }
  }
}

/// Instantiates each element of a form list, preserving any dotted tail.
// local
[[nodiscard]] XalRespair xal_t9c_inst_list(AlVal xs, std::unordered_map<std::string, AlVal> sub, std::unordered_map<std::string, AlVal> tvset, std::vector<AlVal> acc) {
  if (al_is_null(xs)) {
    return al_cons(true, al_reverse(acc));
  } else if (!al_is_pair(xs)) {
    return al_cons(true, xal_rev_append(acc, xs));
  } else {
    return xal_let_ok(
      (r(xal_t9c_inst_expr(al_head(xs), sub, tvset)))(),
      xal_t9c_inst_list(al_tail(xs), sub, tvset, al_cons(r, acc))
    );
  }
}

/// Instantiates a `let`-family form: binder annotations are substituted, initializers and body are walked.
// local
[[nodiscard]] XalRespair xal_t9c_inst_let(AlVal e, std::unordered_map<std::string, AlVal> sub, std::unordered_map<std::string, AlVal> tvset) {
  if (!al_is_pair(al_tail(e))) {
    return xal_t9c_inst_list(e, sub, tvset, {});
  } else {
    return xal_let_ok(
      (bs(xal_t9c_inst_binds(al_head(al_tail(e)), sub, tvset, {})))(body(xal_t9c_inst_list(al_tail(al_tail(e)), sub, tvset, {}))),
      al_cons(true, al_cons(al_head(e), al_cons(bs, body)))
    );
  }
}

/// Substitutes each typed binder's annotation and instantiates its initializer.
// local
[[nodiscard]] XalRespair xal_t9c_inst_binds(AlVal bs, std::unordered_map<std::string, AlVal> sub, std::unordered_map<std::string, AlVal> tvset, std::vector<AlVal> acc) {
  if (!al_is_pair(bs)) {
    return al_cons(true, xal_rev_append(acc, bs));
  } else if (!(al_is_pair(al_head(bs)) &&
    al_truthy(xal_proper_list_p(al_head(bs))) &&
    (xal_proper_list_len(al_head(bs)) == int64_t{2}))) {
    return xal_let_ok(
      (r(xal_t9c_inst_expr(al_head(bs), sub, tvset)))(),
      xal_t9c_inst_binds(al_tail(bs), sub, tvset, al_cons(r, acc))
    );
  } else {
    return xal_let_ok(
      (ir(xal_t9c_inst_expr(al_nth(int64_t{1}, al_head(bs)), sub, tvset)))(),
      xal_t9c_inst_binds(
        al_tail(bs),
        sub,
        tvset,
        al_cons(al_list(xal_t9c_subst_binder(al_head(al_head(bs)), sub), ir), acc)
      )
    );
  }
}

/// Instantiates a lambda: parameter and return annotations are substituted, the body is walked.
// local
[[nodiscard]] XalRespair xal_t9c_inst_lambda(AlVal e, std::unordered_map<std::string, AlVal> sub, std::unordered_map<std::string, AlVal> tvset) {
  if (!al_is_pair(al_tail(e))) {
    return al_cons(true, e);
  } else {
    const auto ps = xal_t9c_subst_binders(al_head(al_tail(e)), sub, {});
    const auto rest = al_tail(al_tail(e));
    const auto hasr = (al_is_pair(rest) && al_eq(al_head(rest), al_sym("->")) && al_is_pair(al_tail(rest)));
    const auto pre = al_if(al_truthy(hasr), [&]() { return al_list(al_sym("->"), xal_t9c_subst(al_nth(int64_t{1}, rest), sub)); }, [&]() { return nullptr; });
    const auto body = al_if(al_truthy(hasr), [&]() { return al_tail(al_tail(rest)); }, [&]() { return rest; });
    return xal_let_ok(
      (br(xal_t9c_inst_list(body, sub, tvset, {})))(),
      al_cons(true, al_cons(al_head(e), al_cons(ps, xal_append_fast(pre, br))))
    );
  }
}

/// Instantiates `bind` / `mv-let`: binder annotations are substituted, producer and body are walked.
// local
[[nodiscard]] XalRespair xal_t9c_inst_bind(AlVal e, std::unordered_map<std::string, AlVal> sub, std::unordered_map<std::string, AlVal> tvset) {
  if (!(al_is_pair(al_tail(e)) && al_is_pair(al_tail(al_tail(e))))) {
    return xal_t9c_inst_list(e, sub, tvset, {});
  } else {
    return xal_let_ok(
      (pr(xal_t9c_inst_expr(al_nth(int64_t{2}, e), sub, tvset)))(br(xal_t9c_inst_list(al_tail(al_tail(al_tail(e))), sub, tvset, {}))),
      al_cons(true, al_cons(al_head(e), al_cons(xal_t9c_subst_binders(al_head(al_tail(e)), sub, {}), al_cons(pr, br))))
    );
  }
}

/// Builds one monomorphic instance of a constrained generic for a concrete type assignment.
// local
[[nodiscard]] XalRespair xal_t9c_make_instance(std::vector<AlVal> g, std::vector<std::string> tys) {
  const auto sub = xal_t9c_build_sub(al_at_c<2>(g), tys, {});
  const auto tvset = xal_t9c_tvset(al_at_c<2>(g), {});
  const auto nm = al_sym(xal_t9c_inst_name(al_at_c<1>(g), tys, ""));
  const auto hdr = al_if(al_is_null(al_at_c<3>(g)), [&]() { return nm; }, [&]() { return al_cons(nm, al_at_c<3>(g)); });
  const auto ps = xal_t9c_subst_binders(al_at_c<4>(g), sub, {});
  const auto pre = xal_t9c_subst(al_at_c<5>(g), sub);
  return xal_let_ok(
    (tail(xal_t9c_inst_list(al_at_c<6>(g), sub, tvset, {})))(),
    al_cons(true, al_cons(al_at_c<0>(g), al_cons(hdr, al_cons(ps, xal_append_fast(pre, tail)))))
  );
}

/// True when `ty` implements every trait in `tr-list`.
// local
[[nodiscard]] bool xal_t9c_has_all_impls_p(std::vector<std::string> tr_list, std::string ty, std::unordered_map<std::string, bool> impls) {
  if (al_list_empty(tr_list)) {
    return true;
  } else if (!(al_has(impls, al_cat(al_head(tr_list), "/", ty)))) {
    return false;
  } else {
    return xal_t9c_has_all_impls_p(al_tail(tr_list), ty, impls);
  }
}

/// Concrete types implementing every trait in `tr-list`, in the locked i64, bool, str order.
// local
[[nodiscard]] std::vector<std::string> xal_t9c_impl_types(std::vector<std::string> tr_list, std::unordered_map<std::string, bool> impls, std::vector<std::string> cands, std::vector<std::string> acc) {
  if (al_list_empty(cands)) {
    return al_reverse(acc);
  } else if (xal_t9c_has_all_impls_p(tr_list, al_head(cands), impls)) {
    return xal_t9c_impl_types(tr_list, impls, al_tail(cands), al_cons(al_head(cands), acc));
  } else {
    return xal_t9c_impl_types(tr_list, impls, al_tail(cands), acc);
  }
}

/// Per-constraint candidate type lists in header order; a constraint set with no common impl fails closed.
// local
[[nodiscard]] XalRespair xal_t9c_cand_lists(std::vector<AlVal> cs, std::unordered_map<std::string, bool> impls, std::vector<std::string> cands, std::vector<AlVal> acc) {
  if (al_list_empty(cs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto tr_list = al_tail(al_head(cs));
    const auto tys = xal_t9c_impl_types(tr_list, impls, cands, {});
    if (al_list_empty(tys)) {
      return al_cons(nullptr, al_cat("Trait error: missing impl: trait ", al_head(tr_list), " has no matching impl"));
    } else {
      return xal_t9c_cand_lists(al_tail(cs), impls, cands, al_cons(tys, acc));
    }
  }
}

/// Prefixes one concrete type onto every tail combination of the cartesian product.
// local
[[nodiscard]] std::vector<AlVal> xal_t9c_prod_cons(std::string h, std::vector<AlVal> tails, std::vector<AlVal> acc) {
  if (al_list_empty(tails)) {
    return al_reverse(acc);
  } else {
    return xal_t9c_prod_cons(h, al_tail(tails), al_cons(al_cons(h, al_head(tails)), acc));
  }
}

/// Joins each head type's expansions so the first type variable varies slowest.
// local
[[nodiscard]] std::vector<AlVal> xal_t9c_prod_join(std::vector<std::string> heads, std::vector<AlVal> tails, std::vector<AlVal> acc) {
  if (al_list_empty(heads)) {
    return acc;
  } else {
    return xal_t9c_prod_join(
      al_tail(heads),
      tails,
      xal_append_fast(acc, xal_t9c_prod_cons(al_head(heads), tails, {}))
    );
  }
}

/// Cartesian product of the per-constraint type lists, in header order.
// local
[[nodiscard]] std::vector<AlVal> xal_t9c_prod(std::vector<AlVal> lists) {
  if (al_list_empty(lists)) {
    return std::vector<AlVal>{nullptr};
  } else {
    return xal_t9c_prod_join(al_head(lists), xal_t9c_prod(al_tail(lists)), {});
  }
}

/// Builds every instance of one combination list, keeping product order.
// local
[[nodiscard]] XalRespair xal_t9c_make_instances(std::vector<AlVal> g, std::vector<AlVal> combos, std::vector<AlVal> acc) {
  if (al_list_empty(combos)) {
    return al_cons(true, al_reverse(acc));
  } else {
    return xal_let_ok(
      (inst(xal_t9c_make_instance(g, al_head(combos))))(),
      xal_t9c_make_instances(g, al_tail(combos), al_cons(inst, acc))
    );
  }
}

/// Expands one constrained generic into its instances while enforcing the 64-instance per-program cap.
// local
[[nodiscard]] XalRespair xal_t9c_expand_generic(std::vector<AlVal> g, std::unordered_map<std::string, bool> impls, std::vector<std::string> cands, int64_t budget) {
  return xal_let_ok(
    (lists(xal_t9c_cand_lists(al_at_c<2>(g), impls, cands, {})))(),
    [&]() -> AlVal {
      if (xal_t9c_prod_count(lists, int64_t{1}, budget) > budget) {
        return al_cons(nullptr, "Trait error: constrained generic expansion exceeds the 64-instance per-program cap");
      } else {
        const auto combos = xal_t9c_prod(lists);
        const auto n = xal_proper_list_len(combos);
        if (n > budget) {
          return al_cons(nullptr, "Trait error: constrained generic expansion exceeds the 64-instance per-program cap");
        } else {
          return xal_let_ok(
            (insts(xal_t9c_make_instances(g, combos, {})))(),
            al_cons(true, al_cons(insts, al_fx_sub(budget, n)))
          );
        }
      }
    }()
  );
}

/// Size of the cartesian product, saturating at `cap` so a huge count is reported without being built.
// local
[[nodiscard]] int64_t xal_t9c_prod_count(std::vector<AlVal> lists, int64_t acc, int64_t cap) {
  if (al_list_empty(lists)) {
    return acc;
  } else if (acc > cap) {
    return acc;
  } else {
    return xal_t9c_prod_count(
      al_tail(lists),
      al_fx_mul(acc, xal_proper_list_len(al_head(lists))),
      cap
    );
  }
}

/// Membership check for a trait name inside one type variable's list of required trait bounds.
// local
[[nodiscard]] bool xal_t9c_str_mem_p(std::string s, AlVal xs) {
  if (!al_is_pair(xs)) {
    return false;
  } else if (al_equal(s, al_head(xs))) {
    return true;
  } else {
    return xal_t9c_str_mem_p(s, al_tail(xs));
  }
}

/// True when every trait in `req` appears in `have`.
// local
[[nodiscard]] bool xal_t9c_bounds_subset_p(std::vector<std::string> req, AlVal have) {
  if (al_list_empty(req)) {
    return true;
  } else if (!(xal_t9c_str_mem_p(al_head(req), have))) {
    return false;
  } else {
    return xal_t9c_bounds_subset_p(al_tail(req), have);
  }
}

/// The scalars this extractor models exactly, the base case of every modelled type.
// local
[[nodiscard]] bool xal_t9c_scalar_ty_p(AlVal s) {
  return (al_is_str(s) &&
    (al_equal(s, "i64") || al_equal(s, "int") || al_equal(s, "bool") || al_equal(s, "str")));
}

/// Canonical name of a declared type, type variable or scalar, or nil when the extractor does not model it.
// local
[[nodiscard]] std::optional<std::string> xal_t9c_named_ty(AlVal ty, std::unordered_map<std::string, AlVal> tvmap, std::unordered_map<std::string, bool> mts) {
  if (!(al_is_sym(ty) && (!al_is_null(ty)) && (!(al_eq(ty, true))))) {
    return std::nullopt;
  } else {
    const auto s = al_string_downcase(al_str(ty));
    if (xal_t9c_scalar_ty_p(s)) {
      return s;
    } else if (al_has(tvmap, s)) {
      return s;
    } else if (al_has(mts, s)) {
      return s;
    } else {
      return std::nullopt;
    }
  }
}

/// Static type of a declared annotation for T9C dispatch: a scalar, a declared pure struct or data type, a
/// header type variable while checking a generic pre-substitution, one of the container shapes an element is
/// read back out of (`("list" T)`, `("vec" T)`, `("pair" A B)`), an optional `("?" T)` or map `("map" K V)` that
/// constrained-generic solving matches structurally, or nil (unknown), which fails closed.
// local
[[nodiscard]] AlVal xal_t9c_ty_of(AlVal ty, std::unordered_map<std::string, AlVal> tvmap, std::unordered_map<std::string, bool> mts) {
  if (al_is_sym(ty)) {
    return xal_t9c_named_ty(ty, tvmap, mts);
  } else if (!(al_is_pair(ty) &&
    al_truthy(xal_proper_list_p(ty)) &&
    al_is_sym(al_head(ty)) &&
    (!al_is_null(al_head(ty))))) {
    return nullptr;
  } else {
    const auto h = al_string_downcase(al_str(al_head(ty)));
    const auto n = xal_proper_list_len(ty);
    if ((n == int64_t{2}) && al_equal(h, "list")) {
      const auto e = xal_t9c_ty_of(al_nth(int64_t{1}, ty), tvmap, mts);
      if (al_is_null(e)) {
        return nullptr;
      } else {
        return al_list("list", e);
      }
    } else if ((n == int64_t{2}) && al_equal(h, "pvec")) {
      const auto e = xal_t9c_ty_of(al_nth(int64_t{1}, ty), tvmap, mts);
      if (al_is_null(e)) {
        return nullptr;
      } else {
        return al_list("pvec", e);
      }
    } else if ((n == int64_t{2}) && al_equal(h, "vec")) {
      const auto e = xal_t9c_ty_of(al_nth(int64_t{1}, ty), tvmap, mts);
      if (al_is_null(e)) {
        return nullptr;
      } else {
        return al_list("vec", e);
      }
    } else if ((n == int64_t{3}) && al_equal(h, "vec") && al_is_int(al_nth(int64_t{2}, ty))) {
      const auto e = xal_t9c_ty_of(al_nth(int64_t{1}, ty), tvmap, mts);
      if (al_is_null(e)) {
        return nullptr;
      } else {
        return al_list("vec", e);
      }
    } else if ((n == int64_t{3}) && al_equal(h, "pair")) {
      const auto a = xal_t9c_ty_of(al_nth(int64_t{1}, ty), tvmap, mts);
      const auto b = xal_t9c_ty_of(al_nth(int64_t{2}, ty), tvmap, mts);
      if (al_is_null(a) || al_is_null(b)) {
        return nullptr;
      } else {
        return al_list("pair", a, b);
      }
    } else if ((n == int64_t{2}) && al_equal(h, "?")) {
      const auto e = xal_t9c_ty_of(al_nth(int64_t{1}, ty), tvmap, mts);
      if (al_is_null(e)) {
        return nullptr;
      } else {
        return al_list("?", e);
      }
    } else if ((n == int64_t{3}) && al_equal(h, "map")) {
      const auto k = xal_t9c_ty_of(al_nth(int64_t{1}, ty), tvmap, mts);
      const auto v = xal_t9c_ty_of(al_nth(int64_t{2}, ty), tvmap, mts);
      if (al_is_null(k) || al_is_null(v)) {
        return nullptr;
      } else {
        return al_list("map", k, v);
      }
    } else if ((n == int64_t{2}) && al_is_pair(al_head(al_tail(ty)))) {
      return xal_t9c_named_ty(al_head(ty), tvmap, mts);
    } else {
      return nullptr;
    }
  }
}

/// Head of a container type value produced by `xal-t9c-ty-of`, or the empty string for a named type.
// local
[[nodiscard]] std::string xal_t9c_cty_head(AlVal ty) {
  if (al_is_pair(ty) && al_truthy(xal_proper_list_p(ty)) && al_is_str(al_head(ty))) {
    return al_head(ty);
  } else {
    return "";
  }
}

/// Type `car` reads: the element of a list, or the left component of a pair.
// local
[[nodiscard]] AlVal xal_t9c_car_ty(AlVal ty) {
  const auto h = xal_t9c_cty_head(ty);
  if (al_equal(h, "list") || al_equal(h, "pvec")) {
    return al_nth(int64_t{1}, ty);
  } else if (al_equal(h, "pair")) {
    return al_nth(int64_t{1}, ty);
  } else {
    return nullptr;
  }
}

/// Type `cdr` returns: a list spine keeps its own type, a pair yields its right component.
// local
[[nodiscard]] AlVal xal_t9c_cdr_ty(AlVal ty) {
  const auto h = xal_t9c_cty_head(ty);
  if (al_equal(h, "list")) {
    return ty;
  } else if (al_equal(h, "pair")) {
    return al_nth(int64_t{2}, ty);
  } else {
    return nullptr;
  }
}

/// Element type `at` and `vec-ref` read out of a vector.
// local
[[nodiscard]] AlVal xal_t9c_vec_elem_ty(AlVal ty) {
  const auto h = xal_t9c_cty_head(ty);
  if (al_equal(h, "vec") || al_equal(h, "pvec")) {
    return al_nth(int64_t{1}, ty);
  } else {
    return nullptr;
  }
}

/// True for a concrete type a trait may be implemented at: a modelled scalar or a declared pure struct or
/// data type, never a container and never a type variable.
// local
[[nodiscard]] bool xal_t9c_concrete_ty_p(AlVal s, std::unordered_map<std::string, bool> mts) {
  return (al_is_str(s) && (xal_t9c_scalar_ty_p(s) || al_has(mts, s)));
}

/// Field types one struct declaration declares, with a readability flag: an unreadable field spec leaves the
/// whole declaration unmodelled rather than modelled with a guessed field.
// local
[[nodiscard]] std::pair<bool, AlVal> xal_t9c_mts_sfields(AlVal fs, std::vector<AlVal> acc) {
  if (al_is_null(fs)) {
    return std::pair<bool, AlVal>{true, al_reverse(acc)};
  } else if (al_is_pair(fs) && al_is_pair(al_head(fs)) && al_is_pair(al_head(al_head(fs)))) {
    const auto inner = xal_t9c_mts_sfields(al_head(fs), {});
    if (al_is_null(al_head(inner))) {
      return std::pair<bool, AlVal>{nullptr, nullptr};
    } else {
      const auto rest = xal_t9c_mts_sfields(al_tail(fs), {});
      if (al_is_null(al_head(rest))) {
        return std::pair<bool, AlVal>{nullptr, nullptr};
      } else {
        return std::pair<bool, AlVal>{true, xal_append_fast(al_reverse(acc), xal_append_fast(al_tail(inner), al_tail(rest)))};
      }
    }
  } else if (!(al_is_pair(fs) &&
    al_is_pair(al_head(fs)) &&
    al_truthy(xal_proper_list_p(al_head(fs))) &&
    (xal_proper_list_len(al_head(fs)) >= int64_t{2}) &&
    al_is_sym(al_head(al_head(fs))) &&
    (!al_is_null(al_head(al_head(fs)))))) {
    return std::pair<bool, AlVal>{nullptr, nullptr};
  } else {
    return xal_t9c_mts_sfields(
      al_tail(fs),
      al_cons(xal_t21a_strip_ntbase(al_nth(int64_t{1}, al_head(fs))), acc)
    );
  }
}

/// Flattens a grouped field list into the flat `(name type ...)` specs the operation tables index.
// local
[[nodiscard]] std::vector<AlVal> xal_t9c_flat_fields(AlVal fs, std::vector<AlVal> acc) {
  if (!al_is_pair(fs)) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(fs)) && al_is_pair(al_head(al_head(fs)))) {
    return xal_t9c_flat_fields(
      al_tail(fs),
      xal_rev_append(xal_t9c_flat_fields(al_head(fs), {}), acc)
    );
  } else {
    return xal_t9c_flat_fields(al_tail(fs), al_cons(xal_t21a_flat_field(al_head(fs)), acc));
  }
}

/// Field types of every variant of one data declaration, with the same readability flag.
// local
[[nodiscard]] std::pair<bool, AlVal> xal_t9c_mts_dfields(AlVal vars, std::vector<AlVal> acc) {
  if (al_is_null(vars)) {
    return std::pair<bool, AlVal>{true, acc};
  } else if (al_is_sym(al_head(vars)) &&
    (!al_is_null(al_head(vars))) &&
    (!(al_eq(al_head(vars), true)))) {
    return xal_t9c_mts_dfields(al_tail(vars), acc);
  } else if (al_is_pair(al_head(vars)) &&
    al_truthy(xal_proper_list_p(al_head(vars))) &&
    al_is_sym(al_head(al_head(vars))) &&
    (!al_is_null(al_head(al_head(vars))))) {
    const auto r = xal_t9c_mts_sfields(al_tail(al_head(vars)), {});
    if (al_is_null(al_head(r))) {
      return std::pair<bool, AlVal>{nullptr, nullptr};
    } else {
      return xal_t9c_mts_dfields(al_tail(vars), xal_append_fast(acc, al_tail(r)));
    }
  } else {
    return std::pair<bool, AlVal>{nullptr, nullptr};
  }
}

/// Candidate declared types with their field types, in declaration order. A parameterized header or an
/// unreadable field shape is left out, so such a type is never modelled and every impl on it fails closed.
// local
[[nodiscard]] std::pair<AlVal, AlVal> xal_t9c_mts_cands(AlVal forms, std::unordered_map<std::string, AlVal> acc, std::vector<std::string> order) {
  if (!al_is_pair(forms)) {
    return std::pair<AlVal, AlVal>{acc, al_reverse(order)};
  } else {
    const auto f = al_head(forms);
    const auto hn = xal_t9c_head(f);
    const auto nm = [&]() -> AlVal {
      if (al_is_pair(f) &&
        al_is_pair(al_tail(f)) &&
        al_is_sym(al_head(al_tail(f))) &&
        (!al_is_null(al_head(al_tail(f)))) &&
        (!(al_eq(al_head(al_tail(f)), true)))) {
        return al_head(al_tail(f));
      } else {
        return nullptr;
      }
    }();
    const auto r = [&]() -> AlVal {
      if (al_is_null(nm)) {
        return al_cons(nullptr, nullptr);
      } else if (al_equal(hn, "struct") || al_equal(hn, "defstruct")) {
        return xal_t9c_mts_sfields(al_tail(al_tail(f)), {});
      } else if (al_equal(hn, "data")) {
        return xal_t9c_mts_dfields(al_tail(al_tail(f)), {});
      } else {
        return al_cons(nullptr, nullptr);
      }
    }();
    if (al_is_null(al_head(r))) {
      return xal_t9c_mts_cands(al_tail(forms), acc, order);
    } else {
      return xal_t9c_mts_cands(
        al_tail(forms),
        al_put(acc, al_string_downcase(al_str(nm)), al_tail(r)),
        al_cons(al_string_downcase(al_str(nm)), order)
      );
    }
  }
}

/// True when every field type of one candidate is a modelled scalar or a type still in the candidate set.
// local
[[nodiscard]] bool xal_t9c_mts_fields_ok_p(AlVal tys, std::unordered_map<std::string, bool> cur) {
  if (al_is_null(tys)) {
    return true;
  } else if (!(al_is_sym(al_head(tys)) &&
    (!al_is_null(al_head(tys))) &&
    (!(al_eq(al_head(tys), true))) &&
    al_truthy([&]() -> AlVal {
      const auto s = al_string_downcase(al_str(al_head(tys)));
      return (xal_t9c_scalar_ty_p(s) || al_has(cur, s));
    }()))) {
    return false;
  } else {
    return xal_t9c_mts_fields_ok_p(al_tail(tys), cur);
  }
}

/// One removal round over the surviving set, dropping every type that declares an unmodelled field type.
// local
[[nodiscard]] std::unordered_map<std::string, bool> xal_t9c_mts_round(std::vector<std::string> keys, std::unordered_map<std::string, AlVal> cands, std::unordered_map<std::string, bool> cur, std::unordered_map<std::string, bool> acc) {
  if (al_list_empty(keys)) {
    return acc;
  } else {
    return xal_t9c_mts_round(
      al_tail(keys),
      cands,
      cur,
      al_if(xal_t9c_mts_fields_ok_p(al_map_get_or(cands, al_head(keys), nullptr), cur), [&]() { return al_put(acc, al_head(keys), true); }, [&]() { return acc; })
    );
  }
}

/// Greatest fixpoint of the removal round: one unmodelled field (a float, a container, an unknown name)
/// removes its owner and every type that reaches it, while recursive declarations of modelled fields survive.
// local
[[nodiscard]] std::unordered_map<std::string, bool> xal_t9c_mts_fix(std::unordered_map<std::string, AlVal> cands, std::unordered_map<std::string, bool> cur, int64_t fuel) {
  const auto nxt = xal_t9c_mts_round(al_map_keys(cur), cands, cur, {});
  if ((al_len(nxt) == al_len(cur)) || (fuel <= int64_t{0})) {
    return nxt;
  } else {
    return xal_t9c_mts_fix(cands, nxt, al_fx_sub(fuel, int64_t{1}));
  }
}

/// Seeds the fixpoint with every candidate name.
// local
[[nodiscard]] std::unordered_map<std::string, bool> xal_t9c_mts_seed(std::vector<std::string> keys, std::unordered_map<std::string, bool> acc) {
  if (al_list_empty(keys)) {
    return acc;
  } else {
    return xal_t9c_mts_seed(al_tail(keys), al_put(acc, al_head(keys), true));
  }
}

/// Keeps the declaration order of the modelled types, so monomorphization order stays deterministic.
// local
[[nodiscard]] std::vector<std::string> xal_t9c_mts_keep(std::vector<std::string> order, std::unordered_map<std::string, bool> mts, std::vector<std::string> acc) {
  if (al_list_empty(order)) {
    return al_reverse(acc);
  } else if (al_has(mts, al_head(order))) {
    return xal_t9c_mts_keep(al_tail(order), mts, al_cons(al_head(order), acc));
  } else {
    return xal_t9c_mts_keep(al_tail(order), mts, acc);
  }
}

/// Declared struct and data types this extractor models exactly, as a set and in declaration order.
// local
[[nodiscard]] std::pair<AlVal, AlVal> xal_t9c_mts(AlVal forms) {
  const auto cr = xal_t9c_mts_cands(forms, {}, {});
  const auto mts = xal_t9c_mts_fix(
    al_head(cr),
    xal_t9c_mts_seed(al_tail(cr), {}),
    xal_proper_list_len(al_tail(cr))
  );
  return std::pair<AlVal, AlVal>{mts, xal_t9c_mts_keep(al_tail(cr), mts, {})};
}

/// Result types of the accessors and functional updaters one struct declaration generates.
// local
[[nodiscard]] std::unordered_map<std::string, AlVal> xal_t9c_sop_fields(std::string nstr, AlVal nm, AlVal fs, std::unordered_map<std::string, AlVal> tvmap, std::unordered_map<std::string, bool> mts, std::unordered_map<std::string, AlVal> acc) {
  if (al_is_null(fs)) {
    return acc;
  } else {
    const auto fnm = al_string_downcase(al_str(al_head(al_head(fs))));
    const auto fty = xal_t9c_ty_of(al_nth(int64_t{1}, al_head(fs)), tvmap, mts);
    return xal_t9c_sop_fields(
      nstr,
      nm,
      al_tail(fs),
      tvmap,
      mts,
      al_put(al_if(al_is_null(fty), [&]() { return acc; }, [&]() { return al_put(acc, al_cat(nstr, "-", fnm), fty); }), al_cat(nstr, "-with-", fnm), nstr)
    );
  }
}

/// Result types of the operations one data variant generates: its constructor, predicate and accessors.
// local
[[nodiscard]] std::unordered_map<std::string, AlVal> xal_t9c_sop_var(std::string nstr, AlVal v, std::unordered_map<std::string, AlVal> tvmap, std::unordered_map<std::string, bool> mts, std::unordered_map<std::string, AlVal> acc) {
  if (al_is_sym(v) && (!al_is_null(v)) && (!(al_eq(v, true)))) {
    return al_put(al_put(acc, al_string_downcase(al_str(v)), nstr), al_cat(al_string_downcase(al_str(v)), "-p"), "bool");
  } else {
    const auto vstr = al_string_downcase(al_str(al_head(v)));
    return xal_t9c_sop_vfields(
      vstr,
      xal_t9c_flat_fields(al_tail(v), {}),
      tvmap,
      mts,
      al_put(al_put(acc, vstr, nstr), al_cat(vstr, "-p"), "bool")
    );
  }
}

/// Accessor result types of one data variant's fields.
// local
[[nodiscard]] std::unordered_map<std::string, AlVal> xal_t9c_sop_vfields(std::string vstr, AlVal fs, std::unordered_map<std::string, AlVal> tvmap, std::unordered_map<std::string, bool> mts, std::unordered_map<std::string, AlVal> acc) {
  if (al_is_null(fs)) {
    return acc;
  } else {
    const auto fnm = al_string_downcase(al_str(al_head(al_head(fs))));
    const auto fty = xal_t9c_ty_of(al_nth(int64_t{1}, al_head(fs)), tvmap, mts);
    return xal_t9c_sop_vfields(
      vstr,
      al_tail(fs),
      tvmap,
      mts,
      al_if(al_is_null(fty), [&]() { return acc; }, [&]() { return al_put(acc, al_cat(vstr, "-", fnm), fty); })
    );
  }
}

/// Result types of every operation the readable struct and data declarations generate, so a trait call on a
/// field read or on a freshly constructed record resolves at the type the compiler gives it.
// local
[[nodiscard]] std::unordered_map<std::string, AlVal> xal_t9c_sops(AlVal forms, std::unordered_map<std::string, bool> mts, std::unordered_map<std::string, AlVal> acc) {
  if (!al_is_pair(forms)) {
    return acc;
  } else {
    const auto f = al_head(forms);
    const auto hn = xal_t9c_head(f);
    const auto nm = [&]() -> AlVal {
      if (al_is_pair(f) &&
        al_is_pair(al_tail(f)) &&
        al_is_sym(al_head(al_tail(f))) &&
        (!al_is_null(al_head(al_tail(f)))) &&
        (!(al_eq(al_head(al_tail(f)), true)))) {
        return al_head(al_tail(f));
      } else {
        return nullptr;
      }
    }();
    const auto nstr = al_if(al_is_null(nm), [&]() { return ""; }, [&]() { return al_string_downcase(al_str(nm)); });
    if (al_is_null(nm)) {
      return xal_t9c_sops(al_tail(forms), mts, acc);
    } else if (al_equal(hn, "struct") || al_equal(hn, "defstruct")) {
      const auto r = xal_t9c_mts_sfields(al_tail(al_tail(f)), {});
      if (al_is_null(al_head(r))) {
        return xal_t9c_sops(al_tail(forms), mts, acc);
      } else {
        return xal_t9c_sops(
          al_tail(forms),
          mts,
          xal_t9c_sop_fields(
            nstr,
            nm,
            xal_t9c_flat_fields(al_tail(al_tail(f)), {}),
            {},
            mts,
            al_put(al_put(acc, al_string_downcase(al_str(xal_struct_op_sym_make(nm))), nstr), al_cat(nstr, "-p"), "bool")
          )
        );
      }
    } else if (al_equal(hn, "data")) {
      const auto r = xal_t9c_mts_dfields(al_tail(al_tail(f)), {});
      if (al_is_null(al_head(r))) {
        return xal_t9c_sops(al_tail(forms), mts, acc);
      } else {
        return xal_t9c_sops(
          al_tail(forms),
          mts,
          xal_t9c_sop_vars(
            nstr,
            al_tail(al_tail(f)),
            mts,
            al_put(acc, al_cat(nstr, "-p"), "bool")
          )
        );
      }
    } else {
      return xal_t9c_sops(al_tail(forms), mts, acc);
    }
  }
}

/// Walks every variant of one data declaration.
// local
[[nodiscard]] std::unordered_map<std::string, AlVal> xal_t9c_sop_vars(std::string nstr, AlVal vars, std::unordered_map<std::string, bool> mts, std::unordered_map<std::string, AlVal> acc) {
  if (al_is_null(vars)) {
    return acc;
  } else {
    return xal_t9c_sop_vars(
      nstr,
      al_tail(vars),
      mts,
      xal_t9c_sop_var(nstr, al_head(vars), {}, mts, acc)
    );
  }
}

/// Declared parameters of every plain (non-parameterized) def and of the constructors, accessors and updaters the
/// readable struct and data declarations generate, one `(type . annotation)` pair per parameter (an untyped one is
/// `(nil . nil)`), so a generic body cannot pass a value of a caller type variable where one declares a concrete type.
// local
[[nodiscard]] std::unordered_map<std::string, AlVal> xal_t9c_psigs(AlVal forms, std::unordered_map<std::string, bool> mts, std::unordered_map<std::string, AlVal> acc) {
  if (!al_is_pair(forms)) {
    return acc;
  } else {
    const auto f = al_head(forms);
    const auto hn = xal_t9c_head(f);
    const auto nm = [&]() -> AlVal {
      if (al_is_pair(f) &&
        al_is_pair(al_tail(f)) &&
        al_is_sym(al_head(al_tail(f))) &&
        (!al_is_null(al_head(al_tail(f)))) &&
        (!(al_eq(al_head(al_tail(f)), true)))) {
        return al_head(al_tail(f));
      } else {
        return nullptr;
      }
    }();
    const auto nstr = al_if(al_is_null(nm), [&]() { return ""; }, [&]() { return al_string_downcase(al_str(nm)); });
    if (al_is_null(nm)) {
      return xal_t9c_psigs(al_tail(forms), mts, acc);
    } else if ((al_equal(hn, "def") ||
        al_equal(hn, "def-") ||
        al_equal(hn, "defun") ||
        al_equal(hn, "defun-local")) &&
      al_is_pair(al_tail(al_tail(f)))) {
      return xal_t9c_psigs(
        al_tail(forms),
        mts,
        al_put(acc, nstr, xal_t9c_psig_params(al_nth(int64_t{2}, f), mts, {}))
      );
    } else if (al_equal(hn, "struct") || al_equal(hn, "defstruct")) {
      const auto fs = xal_t9c_flat_fields(al_tail(al_tail(f)), {});
      const auto self = al_cons(nstr, nm);
      return xal_t9c_psigs(
        al_tail(forms),
        mts,
        xal_t9c_psig_sfields(
          nstr,
          self,
          fs,
          mts,
          al_put(al_put(acc, al_cat("make-", nstr), xal_t9c_psig_params(fs, mts, {})), al_string_downcase(al_str(xal_struct_op_sym_make(nm))), xal_t9c_psig_params(fs, mts, {}))
        )
      );
    } else if (al_equal(hn, "data")) {
      return xal_t9c_psigs(
        al_tail(forms),
        mts,
        xal_t9c_psig_vars(al_cons(nstr, nm), al_tail(al_tail(f)), mts, acc)
      );
    } else {
      return xal_t9c_psigs(al_tail(forms), mts, acc);
    }
  }
}

/// `(type . annotation)` pairs of one parameter or field list, in order.
// local
[[nodiscard]] std::vector<AlVal> xal_t9c_psig_params(AlVal ps, std::unordered_map<std::string, bool> mts, std::vector<AlVal> acc) {
  if (!al_is_pair(ps)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(ps);
    return xal_t9c_psig_params(
      al_tail(ps),
      mts,
      al_cons(al_if((al_is_pair(p) && al_is_pair(al_tail(p)) && al_is_sym(al_head(p))), [&]() { return al_cons(xal_t9c_ty_of(al_nth(int64_t{1}, p), {}, mts), al_nth(int64_t{1}, p)); }, [&]() { return al_cons(nullptr, nullptr); }), acc)
    );
  }
}

/// Accessor and updater parameters of one struct's fields: `<s>-<f>` takes the struct, `<s>-with-<f>` the struct and
/// the field's type.
// local
[[nodiscard]] std::unordered_map<std::string, AlVal> xal_t9c_psig_sfields(std::string nstr, AlVal self, AlVal fs, std::unordered_map<std::string, bool> mts, std::unordered_map<std::string, AlVal> acc) {
  if (!al_is_pair(fs)) {
    return acc;
  } else {
    const auto fd = al_head(fs);
    const auto ok = (al_is_pair(fd) &&
      al_is_pair(al_tail(fd)) &&
      al_is_sym(al_head(fd)) &&
      (!al_is_null(al_head(fd))));
    const auto fnm = al_if(al_truthy(ok), [&]() { return al_string_downcase(al_str(al_head(fd))); }, [&]() { return ""; });
    return xal_t9c_psig_sfields(
      nstr,
      self,
      al_tail(fs),
      mts,
      [&]() -> AlVal {
        if (!al_truthy(ok)) {
          return acc;
        } else {
          return al_put(al_put(acc, al_cat(nstr, "-", fnm), al_list(self)), al_cat(nstr, "-with-", fnm), al_list(
            self,
            al_cons(xal_t9c_ty_of(al_nth(int64_t{1}, fd), {}, mts), al_nth(int64_t{1}, fd))
          ));
        }
      }()
    );
  }
}

/// Constructor and accessor parameters of every variant of one data declaration: a variant constructor takes its
/// fields and a field accessor `<v>-<f>` the data type.
// local
[[nodiscard]] std::unordered_map<std::string, AlVal> xal_t9c_psig_vars(AlVal self, AlVal vars, std::unordered_map<std::string, bool> mts, std::unordered_map<std::string, AlVal> acc) {
  if (!al_is_pair(vars)) {
    return acc;
  } else {
    const auto v = al_head(vars);
    return xal_t9c_psig_vars(
      self,
      al_tail(vars),
      mts,
      [&]() -> AlVal {
        if (al_is_pair(v) && al_is_sym(al_head(v)) && (!al_is_null(al_head(v)))) {
          const auto vstr = al_string_downcase(al_str(al_head(v)));
          const auto fs = xal_t9c_flat_fields(al_tail(v), {});
          return xal_t9c_psig_vfields(
            vstr,
            self,
            fs,
            al_put(acc, vstr, xal_t9c_psig_params(fs, mts, {}))
          );
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Field accessor parameters `<v>-<f>` of one data variant.
// local
[[nodiscard]] std::unordered_map<std::string, AlVal> xal_t9c_psig_vfields(std::string vstr, AlVal self, AlVal fs, std::unordered_map<std::string, AlVal> acc) {
  if (!al_is_pair(fs)) {
    return acc;
  } else {
    return xal_t9c_psig_vfields(
      vstr,
      self,
      al_tail(fs),
      [&]() -> AlVal {
        if (al_is_pair(al_head(fs)) &&
          al_is_sym(al_head(al_head(fs))) &&
          (!al_is_null(al_head(al_head(fs))))) {
          return al_put(acc, al_cat(vstr, "-", al_string_downcase(al_str(al_head(al_head(fs))))), al_list(self));
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Carries the declaration-generated operation types into the return-type table, never over a type a
/// definition of the same name already supplied.
// local
[[nodiscard]] std::unordered_map<std::string, AlVal> xal_t9c_defret_sops(std::vector<std::string> keys, std::unordered_map<std::string, AlVal> sops, std::unordered_map<std::string, AlVal> acc) {
  if (al_list_empty(keys)) {
    return acc;
  } else {
    return xal_t9c_defret_sops(
      al_tail(keys),
      sops,
      al_if(al_is_null(al_map_get_or(acc, al_head(keys), nullptr)), [&]() { return al_put(acc, al_head(keys), al_get(sops, al_head(keys))); }, [&]() { return acc; })
    );
  }
}

/// Collects all binder names from a parameter or `bind` list so shadowing checks can reject colliding locals.
// local
[[nodiscard]] std::vector<AlVal> xal_t9c_binder_names(AlVal ps, std::vector<AlVal> acc) {
  if (!al_is_pair(ps)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(ps);
    return xal_t9c_binder_names(
      al_tail(ps),
      [&]() -> AlVal {
        if (al_is_pair(p) && al_is_sym(al_head(p)) && (!al_is_null(al_head(p)))) {
          return al_cons(al_head(p), acc);
        } else if (al_is_sym(p) && (!al_is_null(p))) {
          return al_cons(p, acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Collects every symbol in a pattern tree so `match` arms cannot shadow trait methods or constrained generics.
// local
[[nodiscard]] std::vector<AlVal> xal_t9c_pat_names(std::vector<AlVal> stk, std::vector<AlVal> acc) {
  if (al_list_empty(stk)) {
    return acc;
  } else if (al_is_sym(al_head(stk)) && (!al_is_null(al_head(stk)))) {
    return xal_t9c_pat_names(al_tail(stk), al_cons(al_head(stk), acc));
  } else if (al_is_pair(al_head(stk))) {
    return xal_t9c_pat_names(
      al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))),
      acc
    );
  } else {
    return xal_t9c_pat_names(al_tail(stk), acc);
  }
}

/// Refuses any local binder that shadows a trait method or constrained generic name, preventing silent mis-dispatch
/// into an impl when runtime calls would resolve to the local binding instead.
// local
[[nodiscard]] XalRespair xal_t9c_check_shadow(std::vector<AlVal> names, std::vector<AlVal> ctx) {
  if (al_list_empty(names)) {
    return al_cons(true, true);
  } else {
    const auto nm = al_head(names);
    if (!(al_is_sym(nm) && (!al_is_null(nm)))) {
      return xal_t9c_check_shadow(al_tail(names), ctx);
    } else {
      const auto low = al_string_downcase(al_str(nm));
      if (al_has(al_at_c<0>(ctx), low)) {
        return al_cons(nullptr, al_cat("Trait error: binder ", low, " may not shadow trait method ", low));
      } else if (al_has(al_at_c<3>(ctx), low)) {
        return al_cons(nullptr, al_cat("Trait error: binder ", low, " may not shadow constrained generic ", low));
      } else {
        return xal_t9c_check_shadow(al_tail(names), ctx);
      }
    }
  }
}

/// Clears every symbol a pattern or binder list can bind: this pass types only a def's own parameters and
/// `let` binders, so a shadowed name must lose its declared type rather than keep a stale one.
// local
[[nodiscard]] std::unordered_map<std::string, AlVal> xal_t9c_clear_pat(std::vector<AlVal> stk, std::unordered_map<std::string, AlVal> env) {
  if (al_list_empty(stk)) {
    return env;
  } else if (al_is_sym(al_head(stk)) && (!al_is_null(al_head(stk)))) {
    return xal_t9c_clear_pat(
      al_tail(stk),
      al_put(env, al_string_downcase(al_str(al_head(stk))), nullptr)
    );
  } else if (al_is_pair(al_head(stk))) {
    return xal_t9c_clear_pat(
      al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))),
      env
    );
  } else {
    return xal_t9c_clear_pat(al_tail(stk), env);
  }
}

/// Seeds a def body's static type environment from its typed or refined parameters; untyped ones stay unknown.
// local
[[nodiscard]] std::unordered_map<std::string, AlVal> xal_t9c_param_env(AlVal ps, std::unordered_map<std::string, AlVal> tvmap, std::unordered_map<std::string, bool> mts, std::unordered_map<std::string, AlVal> env) {
  if (!al_is_pair(ps)) {
    return env;
  } else {
    const auto p = al_head(ps);
    if (al_is_pair(p) &&
      al_truthy(xal_proper_list_p(p)) &&
      al_truthy([&]() -> AlVal {
        const auto n = xal_proper_list_len(p);
        return ((n == int64_t{2}) || (n == int64_t{3}));
      }()) &&
      al_is_sym(al_head(p)) &&
      (!al_is_null(al_head(p)))) {
      return xal_t9c_param_env(
        al_tail(ps),
        tvmap,
        mts,
        al_put(env, al_string_downcase(al_str(al_head(p))), xal_t9c_ty_of(al_nth(int64_t{1}, p), tvmap, mts))
      );
    } else if (al_is_sym(p) && (!al_is_null(p))) {
      return xal_t9c_param_env(
        al_tail(ps),
        tvmap,
        mts,
        al_put(env, al_string_downcase(al_str(p)), nullptr)
      );
    } else {
      return xal_t9c_param_env(al_tail(ps), tvmap, mts, env);
    }
  }
}

/// Rewrites a call's arguments, returning the rewritten list together with their inferred static types.
// local
[[nodiscard]] XalRespair xal_t9c_rw_args(AlVal xs, std::unordered_map<std::string, AlVal> env, std::vector<AlVal> ctx, std::vector<AlVal> aacc, std::vector<AlVal> tacc) {
  if (!al_is_pair(xs)) {
    return al_cons(true, std::vector<AlVal>{al_reverse(aacc), al_reverse(tacc)});
  } else {
    return xal_let_ok(
      (r(xal_t9c_rw(al_head(xs), env, ctx)))(),
      xal_t9c_rw_args(
        al_tail(xs),
        env,
        ctx,
        al_cons(al_at_c<0>(r), aacc),
        al_cons(al_at_c<1>(r), tacc)
      )
    );
  }
}

/// Rewrites every expression of a form list under one environment, preserving order and any dotted tail.
// local
[[nodiscard]] XalRespair xal_t9c_rw_list(AlVal xs, std::unordered_map<std::string, AlVal> env, std::vector<AlVal> ctx, std::vector<AlVal> acc) {
  if (al_is_null(xs)) {
    return al_cons(true, al_reverse(acc));
  } else if (!al_is_pair(xs)) {
    return al_cons(true, xal_rev_append(acc, xs));
  } else {
    return xal_let_ok(
      (r(xal_t9c_rw(al_head(xs), env, ctx)))(),
      xal_t9c_rw_list(al_tail(xs), env, ctx, al_cons(al_at_c<0>(r), acc))
    );
  }
}

/// True when every inferred argument type in `tys` is `"i64"`.
// local
[[nodiscard]] bool xal_t9c_all_i64_tys_p(std::vector<AlVal> tys) {
  if (al_list_empty(tys)) {
    return true;
  } else if (!(al_equal(al_head(tys), "i64"))) {
    return false;
  } else {
    return xal_t9c_all_i64_tys_p(al_tail(tys));
  }
}

/// Infers the static result type of a plain call to a total builtin or declared def, returning nil when unknown.
/// `string-length` and `char-code` stay unknown: the compiler's resolver does not type them as receivers either. Inside
/// a generic body (`'check` mode), operand-typed builtins (`fx*`, `<`/`>`/`<=`/`>=`, `cat`/`string-append`) and plain
/// defs or struct/data ops with non-`any` parameters stay unknown if any required operand has unknown type, since that
/// operand may hide a caller type variable (for example `(car (list x))`) that the compiler rejects there.
// local
[[nodiscard]] AlVal xal_t9c_plain_ret_ty(std::string hn, std::vector<AlVal> atys, std::vector<AlVal> ctx) {
  const auto dr = al_map_get_or(al_at_c<4>(ctx), hn, nullptr);
  const auto chk = al_eq(al_at_c<6>(ctx), al_sym("check"));
  if (!al_is_null(dr)) {
    if (al_truthy(chk) &&
      al_has(al_at_c<8>(ctx), hn) &&
      (!(al_truthy(xal_t9c_psig_all_known_p(al_get(al_at_c<8>(ctx), hn), atys))))) {
      return nullptr;
    } else {
      return dr;
    }
  } else if (al_equal(hn, "car") && (xal_proper_list_len(atys) == int64_t{1})) {
    return xal_t9c_car_ty(al_head(atys));
  } else if (al_equal(hn, "cdr") && (xal_proper_list_len(atys) == int64_t{1})) {
    return xal_t9c_cdr_ty(al_head(atys));
  } else if ((al_equal(hn, "at") || al_equal(hn, "vec-ref")) &&
    (xal_proper_list_len(atys) == int64_t{2})) {
    return xal_t9c_vec_elem_ty(al_head(atys));
  } else if (al_equal(hn, "fx+") ||
    al_equal(hn, "fx-") ||
    al_equal(hn, "fx*") ||
    al_equal(hn, "fxand") ||
    al_equal(hn, "fxor") ||
    al_equal(hn, "fxxor") ||
    al_equal(hn, "fxshl") ||
    al_equal(hn, "fxshr") ||
    al_equal(hn, "fxmulhi")) {
    if (al_truthy(chk) && (!xal_t9c_all_known_p(atys))) {
      return nullptr;
    } else {
      return "i64";
    }
  } else if (al_equal(hn, "len")) {
    return "i64";
  } else if ((al_equal(hn, "+") || al_equal(hn, "-") || al_equal(hn, "*")) &&
    al_is_pair(atys) &&
    xal_t9c_all_i64_tys_p(atys)) {
    return "i64";
  } else if (al_equal(hn, "not") ||
    al_equal(hn, "null") ||
    al_equal(hn, "=") ||
    al_equal(hn, "equal") ||
    al_equal(hn, "eq")) {
    return "bool";
  } else if (al_equal(hn, "<") ||
    al_equal(hn, ">") ||
    al_equal(hn, "<=") ||
    al_equal(hn, ">=") ||
    al_equal(hn, "fx=") ||
    al_equal(hn, "fx<") ||
    al_equal(hn, "fx>") ||
    al_equal(hn, "fx<=") ||
    al_equal(hn, "fx>=")) {
    if (al_truthy(chk) && (!xal_t9c_all_known_p(atys))) {
      return nullptr;
    } else {
      return "bool";
    }
  } else if (al_equal(hn, "str")) {
    return "str";
  } else if (al_equal(hn, "cat") || al_equal(hn, "string-append")) {
    if (al_truthy(chk) && (!xal_t9c_all_known_p(atys))) {
      return nullptr;
    } else {
      return "str";
    }
  } else if (al_equal(hn, "if") && (xal_proper_list_len(atys) == int64_t{3})) {
    return xal_t9c_join_ty(al_nth(int64_t{1}, atys), al_nth(int64_t{2}, atys));
  } else if (al_equal(hn, "progn") && al_is_pair(atys)) {
    return al_nth(al_fx_sub(xal_proper_list_len(atys), int64_t{1}), atys);
  } else if (al_equal(hn, "list")) {
    return xal_t9c_lit_ty("list-lit", atys);
  } else if (al_equal(hn, "vec")) {
    return xal_t9c_lit_ty("vec-lit", atys);
  } else if (al_equal(hn, "cons") && (xal_proper_list_len(atys) == int64_t{2})) {
    return xal_t9c_cons_lit_ty(al_head(atys), al_nth(int64_t{1}, atys));
  } else if (al_equal(hn, "reverse") && (xal_proper_list_len(atys) == int64_t{1})) {
    return xal_t9c_as_lit_ty("list", al_head(atys));
  } else if (al_equal(hn, "append") && al_is_pair(atys)) {
    return xal_t9c_append_lit_ty(atys, al_list("list-lit"));
  } else {
    return nullptr;
  }
}

/// True when no inferred type in `tys` is unknown.
// local
[[nodiscard]] bool xal_t9c_all_known_p(std::vector<AlVal> tys) {
  if (al_list_empty(tys)) {
    return true;
  } else if (al_is_null(al_head(tys))) {
    return false;
  } else {
    return xal_t9c_all_known_p(al_tail(tys));
  }
}

/// Type of an `if` whose branches have types `t1` and `t2`: their common type, or the literal form of a list or
/// vector both branches are (a declared `(list T)` joins a `(list ...)` literal of T, or nil, as `("list-lit" T)`).
// local
[[nodiscard]] AlVal xal_t9c_join_ty(AlVal t1, AlVal t2) {
  if ((!al_is_null(t1)) && al_equal(t1, t2)) {
    return t1;
  } else if (al_is_null(t1) || al_is_null(t2)) {
    return nullptr;
  } else {
    const auto l1 = xal_t9c_as_lit_ty("list", t1);
    const auto l2 = xal_t9c_as_lit_ty("list", t2);
    const auto v1 = xal_t9c_as_lit_ty("vec", t1);
    const auto v2 = xal_t9c_as_lit_ty("vec", t2);
    if ((!al_is_null(l1)) && (!al_is_null(l2))) {
      return xal_t9c_meet_lit_ty(l1, l2);
    } else if ((!al_is_null(v1)) && (!al_is_null(v2))) {
      return xal_t9c_meet_lit_ty(v1, v2);
    } else {
      return nullptr;
    }
  }
}

/// Literal form `("list-lit" ...)` (or `("vec-lit" ...)` for `kind` "vec") of a declared or literal container type of
/// that kind, else nil.
// local
[[nodiscard]] AlVal xal_t9c_as_lit_ty(std::string kind, AlVal ty) {
  const auto h = xal_t9c_cty_head(ty);
  const auto lit = al_cat(kind, "-lit");
  if (al_equal(h, lit)) {
    return ty;
  } else if (al_equal(h, kind) && (xal_proper_list_len(ty) == int64_t{2})) {
    return al_list(lit, al_nth(int64_t{1}, ty));
  } else {
    return nullptr;
  }
}

/// Common literal type of two literal container types of one kind: an empty literal takes the other's element type,
/// equal element types are kept, and different ones are unknown.
// local
[[nodiscard]] AlVal xal_t9c_meet_lit_ty(AlVal a, AlVal b) {
  if (al_is_null(al_tail(a))) {
    return b;
  } else if (al_is_null(al_tail(b))) {
    return a;
  } else if (al_equal(al_nth(int64_t{1}, a), al_nth(int64_t{1}, b))) {
    return a;
  } else {
    return nullptr;
  }
}

/// Type of `(append l ...)`: the literal list type every argument shares, or nil when one is not a list of the
/// common element type.
// local
[[nodiscard]] AlVal xal_t9c_append_lit_ty(std::vector<AlVal> tys, AlVal acc) {
  if (al_list_empty(tys)) {
    return acc;
  } else {
    const auto l = xal_t9c_as_lit_ty("list", al_head(tys));
    if (al_is_null(l)) {
      return nullptr;
    } else {
      const auto m = xal_t9c_meet_lit_ty(acc, l);
      if (al_is_null(m)) {
        return nullptr;
      } else {
        return xal_t9c_append_lit_ty(al_tail(tys), m);
      }
    }
  }
}

/// Literal container type `(head T)` when every element type is the one named type T, `(head)` when there are no
/// elements, else nil (unknown).
// local
[[nodiscard]] AlVal xal_t9c_lit_ty(std::string head, std::vector<AlVal> atys) {
  if (al_list_empty(atys)) {
    return al_list(head);
  } else if (al_is_str(al_head(atys)) && xal_t9c_all_ty_p(al_tail(atys), al_head(atys))) {
    return al_list(head, al_head(atys));
  } else {
    return nullptr;
  }
}

/// True when every type in `tys` is the named type `ty`.
// local
[[nodiscard]] bool xal_t9c_all_ty_p(std::vector<AlVal> tys, std::string ty) {
  if (al_list_empty(tys)) {
    return true;
  } else if (!(al_equal(al_head(tys), ty))) {
    return false;
  } else {
    return xal_t9c_all_ty_p(al_tail(tys), ty);
  }
}

/// Type of `(cons e l)`: a literal list of e's named type when l is a list (literal or declared) of that type or the
/// empty literal, a literal pair `("pair-lit" E L)` when l has a known non-list type, else nil (unknown).
// local
[[nodiscard]] AlVal xal_t9c_cons_lit_ty(AlVal ety, AlVal lty) {
  const auto h = xal_t9c_cty_head(lty);
  if (al_is_null(ety) || al_is_null(lty)) {
    return nullptr;
  } else if (al_equal(h, "list") || al_equal(h, "list-lit")) {
    if (!al_is_str(ety)) {
      return nullptr;
    } else if (al_equal(h, "list-lit") && al_is_null(al_tail(lty))) {
      return al_list("list-lit", ety);
    } else if (al_equal(al_nth(int64_t{1}, lty), ety)) {
      return al_list("list-lit", ety);
    } else {
      return nullptr;
    }
  } else {
    return al_list("pair-lit", ety, lty);
  }
}

/// Collects def parameters whose static type is a runtime-guarded non-callable scalar (`i64` or `str`; never `bool`,
/// container elements, or local bindings), used solely to restrict `xal-t9c-fold-functionp-p` to sound cases.
// local
[[nodiscard]] std::unordered_map<std::string, bool> xal_t9c_guarded_params(AlVal ps, std::unordered_map<std::string, AlVal> tvmap, std::unordered_map<std::string, bool> mts, std::unordered_map<std::string, bool> acc) {
  if (!al_is_pair(ps)) {
    return acc;
  } else {
    const auto p = al_head(ps);
    if (al_is_pair(p) &&
      al_truthy(xal_proper_list_p(p)) &&
      al_truthy([&]() -> AlVal {
        const auto n = xal_proper_list_len(p);
        return ((n == int64_t{2}) || (n == int64_t{3}));
      }()) &&
      al_is_sym(al_head(p)) &&
      (!al_is_null(al_head(p)))) {
      const auto ty = xal_t9c_ty_of(al_nth(int64_t{1}, p), tvmap, mts);
      return xal_t9c_guarded_params(
        al_tail(ps),
        tvmap,
        mts,
        al_if((al_equal(ty, "i64") || al_equal(ty, "str")), [&]() { return al_put(acc, al_string_downcase(al_str(al_head(p))), true); }, [&]() { return acc; })
      );
    } else {
      return xal_t9c_guarded_params(al_tail(ps), tvmap, mts, acc);
    }
  }
}

/// True when any top-level, module, or progn declaration introduces a macro or name matching `target`.
// local
[[nodiscard]] bool xal_t9c_macro_or_progn_defines_p(AlVal forms, std::string target) {
  if (!al_is_pair(forms)) {
    return false;
  } else {
    const auto f = al_head(forms);
    const auto hn = xal_t9c_head(f);
    const auto hdr = al_if((al_is_pair(f) && al_is_pair(al_tail(f))), [&]() { return al_head(al_tail(f)); }, [&]() { return nullptr; });
    const auto nm = [&]() -> AlVal {
      if (al_is_sym(hdr) && (!al_is_null(hdr)) && (!(al_eq(hdr, true)))) {
        return hdr;
      } else if (al_is_pair(hdr) && al_is_sym(al_head(hdr)) && (!al_is_null(al_head(hdr)))) {
        return al_head(hdr);
      } else {
        return nullptr;
      }
    }();
    if (al_equal(hn, "defmacro") &&
      (!al_is_null(nm)) &&
      al_equal(al_string_downcase(al_str(nm)), target)) {
      return true;
    } else if (al_equal(hn, "module")) {
      return (xal_t9c_macro_or_progn_defines_p(al_tail(al_tail(f)), target) ||
        xal_t9c_macro_or_progn_defines_p(al_tail(forms), target));
    } else if (al_equal(hn, "progn")) {
      const auto pr = xal_t9c_decl_names(al_tail(f), {});
      return (al_is_null(al_head(pr)) ||
        al_has(al_tail(pr), target) ||
        xal_t9c_macro_or_progn_defines_p(al_tail(f), target) ||
        xal_t9c_macro_or_progn_defines_p(al_tail(forms), target));
    } else {
      return xal_t9c_macro_or_progn_defines_p(al_tail(forms), target);
    }
  }
}

/// Replaces slot 10 (the runtime-guarded scalar parameter set) in T9C rewrite context `ctx`.
// local
[[nodiscard]] std::vector<AlVal> xal_t9c_with_guarded(std::vector<AlVal> ctx, std::unordered_map<std::string, bool> gp) {
  return std::vector<AlVal>{
    al_at_c<0>(ctx),
    al_at_c<1>(ctx),
    al_at_c<2>(ctx),
    al_at_c<3>(ctx),
    al_at_c<4>(ctx),
    al_at_c<5>(ctx),
    al_at_c<6>(ctx),
    al_at_c<7>(ctx),
    al_at_c<8>(ctx),
    al_at_c<9>(ctx),
    gp,
    al_at_c<11>(ctx),
  };
}

/// Deletes every symbol name in `names` from guarded-parameter map `gp`.
// local
[[nodiscard]] std::unordered_map<std::string, bool> xal_t9c_del_guarded(std::vector<AlVal> names, std::unordered_map<std::string, bool> gp) {
  if (al_list_empty(names) || (al_len(gp) == int64_t{0})) {
    return gp;
  } else {
    const auto nm = al_head(names);
    return xal_t9c_del_guarded(
      al_tail(names),
      al_if((al_is_sym(nm) && (!al_is_null(nm))), [&]() { return al_del(gp, al_string_downcase(al_str(nm))); }, [&]() { return gp; })
    );
  }
}

/// Drops shadowed binder names from slot 10 of `ctx`, returning `ctx` unchanged in O(1) when no guarded params remain.
// local
[[nodiscard]] std::vector<AlVal> xal_t9c_drop_guarded(std::vector<AlVal> names, std::vector<AlVal> ctx) {
  const auto gp = al_at_c<10>(ctx);
  if (al_list_empty(names) || (al_len(gp) == int64_t{0})) {
    return ctx;
  } else {
    return xal_t9c_with_guarded(ctx, xal_t9c_del_guarded(names, gp));
  }
}

/// Folds functionp only when unshadowed globally and locally on a runtime-guarded scalar def parameter (`i64` or `str`).
// local
[[nodiscard]] bool xal_t9c_fold_functionp_p(std::string hn, AlVal args, [[maybe_unused]] std::vector<AlVal> arg_types, std::unordered_map<std::string, AlVal> env, std::vector<AlVal> ctx) {
  return (al_eq(al_at_c<6>(ctx), al_sym("rw")) &&
    al_truthy(al_at_c<11>(ctx)) &&
    al_equal(hn, "functionp") &&
    (!(al_has(env, hn))) &&
    (!(al_has(al_at_c<8>(ctx), hn))) &&
    al_is_pair(args) &&
    al_is_null(al_tail(args)) &&
    al_is_sym(al_head(args)) &&
    (!al_is_null(al_head(args))) &&
    al_has(al_at_c<10>(ctx), al_string_downcase(al_str(al_head(args)))));
}

/// Rewrites an ordinary call or special form, inferring concrete scalar types from known defs, `if`, and total builtins.
/// Inside a generic body (`'check` mode) a named call's arguments are first checked by `xal-t9c-check-plain-args`.
// local
[[nodiscard]] XalRespair xal_t9c_rw_plain(AlVal e, std::string hn, std::unordered_map<std::string, AlVal> env, std::vector<AlVal> ctx) {
  return xal_let_ok(
    (hr(al_if(al_is_sym(al_head(e)), [&]() { return al_cons(true, std::vector<AlVal>{al_head(e), nullptr}); }, [&]() { return xal_t9c_rw(al_head(e), env, ctx); })))(ar(xal_t9c_rw_args(al_tail(e), env, ctx, {}, {})), _ck(al_if((al_eq(al_at_c<6>(ctx), al_sym("check")) && al_is_sym(al_head(e)) && (!(al_has(env, hn)))), [&]() { return xal_t9c_check_plain_args(hn, al_at_c<1>(ar), ctx); }, [&]() { return al_cons(true, true); }))),
    [&]() -> AlVal {
      if (xal_t9c_fold_functionp_p(hn, al_at_c<0>(ar), al_at_c<1>(ar), env, ctx)) {
        return al_cons(true, std::vector<AlVal>{nullptr, "bool"});
      } else {
        return al_cons(true, std::vector<AlVal>{
          al_cons(al_at_c<0>(hr), al_at_c<0>(ar)),
          xal_t9c_plain_ret_ty(hn, al_at_c<1>(ar), ctx),
        });
      }
    }()
  );
}

