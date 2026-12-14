// [Alien pure view (cpp) | 84 fns, 0 structs | 0 effectful]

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
template <typename C, typename I, typename D> inline auto al_vec_get_or(const C& c, const I& idx, const D& d) {
  using DC = std::decay_t<C>;
  if constexpr (requires { c.size(); c[std::size_t{0}]; } && !std::is_same_v<DC, std::string>) {
    using E = typename DC::value_type;
    const int64_t n = static_cast<int64_t>(c.size()), raw = al_int(idx), k = raw < 0 ? raw + n : raw;
    return (k >= 0 && k < n) ? c[static_cast<std::size_t>(k)] : static_cast<E>(d);
  } else { (void)c; (void)idx; return AlVal(d); }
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
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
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
inline int64_t al_bytes_skip_ws(const std::string& s, int64_t i) {
  while (i >= 0 && static_cast<std::size_t>(i) < s.size()) {
    const unsigned char c = static_cast<unsigned char>(s[static_cast<std::size_t>(i)]);
    if (c == 32 || c == 9 || c == 10 || c == 13) ++i; else break;
  }
  return i;
}
inline int64_t al_bytes_scan_atom(const std::string& s, int64_t i) {
  while (i >= 0 && static_cast<std::size_t>(i) < s.size()) {
    const unsigned char c = static_cast<unsigned char>(s[static_cast<std::size_t>(i)]);
    if (c <= 32 || c == '(' || c == ')' || c == '"' || c == ';') break;
    ++i;
  }
  return i;
}
inline std::vector<AlVal> al_try_parse_lisp(const std::string&) { return {}; }

[[nodiscard]] AlVal xaf_try_emit_single(auto src, auto nd, int64_t col, int64_t max_end);
[[nodiscard]] AlVal xaf_base_sym_name(auto hn);
[[nodiscard]] AlVal xaf_emit_node_acc(auto src, auto nd, auto col, auto acc);
[[nodiscard]] AlVal xaf_emit_node(auto src, auto nd, auto col);
[[nodiscard]] AlVal xaf_guard_lead_shebang(std::string sb_pfx, auto items);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xaf_stream_prescan(std::string src, int64_t i, int64_t n, std::vector<std::vector<AlVal>> decls, AlMap ldefs, bool has_uq);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xaf_checked_out(std::string sb_pfx, std::string out);
[[nodiscard]] std::vector<std::vector<AlVal>> xaf_ind_gap_edits(std::string src, int64_t i, int64_t end, int64_t target, int64_t pd, std::vector<std::vector<AlVal>> acc);
[[nodiscard]] std::vector<std::vector<AlVal>> xaf_ind_body_edits(std::string src, std::vector<AlVal> nd, int64_t ncol, int64_t pd, bool top_p);
[[nodiscard]] std::vector<std::vector<AlVal>> xaf_ind_top_edits(std::string src, std::vector<AlVal> nd);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xaf_format_flatten(std::string src, std::vector<AlVal> flags);

/// Scan string literal state across [i, end)
/// Tail-recursive counter for leading ASCII spaces on a line.
// local
[[nodiscard]] int64_t xaf_count_lead_spaces_loop(std::string s, int64_t i, int64_t n, int64_t acc) {
  if (i >= n) {
    return acc;
  } else if (al_at(s, i) == int64_t{32}) {
    return xaf_count_lead_spaces_loop(s, al_fx_add(i, int64_t{1}), n, al_fx_add(acc, int64_t{1}));
  } else {
    return acc;
  }
}

/// Count leading ASCII space characters on a line to compute relative indentation shifts.
[[nodiscard]] AlVal xaf_count_lead_spaces(auto s, auto i, auto n) {
  return xaf_count_lead_spaces_loop(
    al_narrow<std::string>(s),
    al_narrow<int64_t>(i),
    al_narrow<int64_t>(n),
    int64_t{0}
  );
}

/// Shift indentation of subsequent lines in a verbatim span while leaving multi-line string/|symbol| bodies
/// and blank/whitespace-only (including CRLF) lines untouched.
[[nodiscard]] AlVal xaf_reindent_lines(auto s, auto i, auto n, auto delta, auto instr, auto acc) {
  if (i >= n) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto nl = al_bytes_find_byte(s, i, int64_t{10});
    const auto lend = al_if((nl < int64_t{0}), [&]() { return n; }, [&]() { return nl; });
    const auto nxt = al_if((nl < int64_t{0}), [&]() { return n; }, [&]() { return al_fx_add(nl, int64_t{1}); });
    const auto line = al_sub(s, i, lend);
    const auto nl_s = ((nl < int64_t{0}) ? "" : "\n");
    const auto instr2 = xaf_scan_mode(s, i, lend, instr, nullptr);
    const auto hws_end = xaf_skip_horiz_ws(s, i, lend);
    if (al_truthy(xaf_lit_p(instr)) || (hws_end >= lend)) {
      return xaf_reindent_lines(s, nxt, n, delta, instr2, al_cons(al_cat(line, nl_s), acc));
    } else {
      const auto lsp = xaf_count_lead_spaces(s, i, lend);
      const auto nind = al_fx_add(lsp, delta);
      const auto cind = al_if((nind < int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return nind; });
      const auto rest = al_sub(s, al_fx_add(i, lsp), lend);
      return xaf_reindent_lines(
        s,
        nxt,
        n,
        delta,
        instr2,
        al_cons(al_cat(xaf_spaces(cind), rest, nl_s), acc)
      );
    }
  }
}

/// Emit an untouched source span verbatim, reindenting continuation lines only when its starting column changed.
[[nodiscard]] AlVal xaf_reindent_span(auto src, auto st, auto en, auto old_col, auto new_col) {
  const auto raw = al_sub(src, st, en);
  if ((old_col == new_col) || (!al_truthy(xaf_has_nl(raw)))) {
    return raw;
  } else {
    const auto nl = al_bytes_find_byte(raw, int64_t{0}, int64_t{10});
    const auto first = al_sub(raw, int64_t{0}, al_fx_add(nl, int64_t{1}));
    const auto instr1 = xaf_scan_mode(raw, int64_t{0}, nl, nullptr, nullptr);
    const auto delta = al_fx_sub(new_col, old_col);
    return al_cat(first, xaf_reindent_lines(raw, al_fx_add(nl, int64_t{1}), al_len(raw), delta, instr1, nullptr));
  }
}

/// Push a non-empty fragment onto reversed output list `acc`.
// local
[[nodiscard]] XafStrlist xaf_push(std::string s, XafStrlist acc) {
  if (al_len(s) > int64_t{0}) {
    return al_cons(s, acc);
  } else {
    return acc;
  }
}

/// True when the last non-empty fragment in `acc` ends with a live `;` line comment (O(1) leaf check).
// local
[[nodiscard]] bool xaf_acc_ends_with_cmt_p(auto acc) {
  return ((!al_is_null(acc)) && al_truthy(xaf_has_trailing_line_cmt(al_head(acc))));
}

/// Stream leading blank lines and `;` comments aligned to `col` directly onto reversed fragment list `acc`.
// local
[[nodiscard]] AlVal xaf_emit_triv_acc(auto triv, auto col, auto acc) {
  if (al_is_null(triv)) {
    return acc;
  } else {
    const auto t0 = al_head(triv);
    if (al_eq(al_head(t0), al_sym("blank"))) {
      return xaf_emit_triv_acc(al_tail(triv), col, al_cons("\n", acc));
    } else {
      return xaf_emit_triv_acc(
        al_tail(triv),
        col,
        al_cons("\n", al_cons(al_tail(t0), xaf_push(xaf_spaces(col), al_narrow<XafStrlist>(acc))))
      );
    }
  }
}

/// Render leading blank lines and `;` comments aligned to the target column.
[[nodiscard]] AlVal xaf_emit_triv(auto triv, auto col, auto acc) {
  return al_bytes_concat(al_reverse(xaf_emit_triv_acc(triv, col, acc)));
}

/// Close a streamed S-expression in `acc`, breaking onto a new indented line if trailing comments are present.
// local
[[nodiscard]] AlVal xaf_emit_close_acc(auto acc, auto trail, auto col) {
  const auto tr = xaf_strip_blank_triv(trail, nullptr);
  const auto need_nl = ((!al_is_null(tr)) || xaf_acc_ends_with_cmt_p(acc));
  if (al_truthy(need_nl)) {
    return al_cons(")", xaf_push(xaf_spaces(col), xaf_emit_triv_acc(tr, col, al_cons("\n", acc))));
  } else {
    return al_cons(")", acc);
  }
}

/// Close a formatted S-expression, breaking onto a new indented line if trailing comments are present.
[[nodiscard]] AlVal xaf_emit_close(auto body_s, auto trail, auto col) {
  return al_bytes_concat(al_reverse(xaf_emit_close_acc(xaf_push(al_narrow<std::string>(body_s), nullptr), trail, col)));
}

/// Stream a CST item's node followed by any attached same-line EOL comment onto `acc`.
// local
[[nodiscard]] AlVal xaf_emit_item_body_acc(auto src, auto it, auto col, auto acc) {
  const auto acc1 = xaf_emit_node_acc(src, xaf_item_node(it), col, acc);
  const auto eol = xaf_item_eol(it);
  if (al_len(eol) > int64_t{0}) {
    return al_cons(eol, al_cons(" ", acc1));
  } else {
    return acc1;
  }
}

/// Emit a CST item's node followed by any attached same-line EOL comment.
[[nodiscard]] AlVal xaf_emit_item_body(auto src, auto it, auto col) {
  return al_bytes_concat(al_reverse(xaf_emit_item_body_acc(src, it, col, nullptr)));
}

/// Stream a sequence of CST items one per line aligned to `col` onto `acc` without quadratic string copying.
// local
[[nodiscard]] AlVal xaf_emit_lines_acc(auto src, auto items, auto col, auto acc) {
  if (al_is_null(items)) {
    return acc;
  } else {
    const auto it = al_head(items);
    const auto acc1 = xaf_push(xaf_spaces(col), xaf_emit_triv_acc(xaf_item_triv(it), col, acc));
    const auto acc2 = xaf_emit_item_body_acc(src, it, col, acc1);
    const auto acc3 = al_if(al_is_null(al_tail(items)), [&]() { return acc2; }, [&]() { return al_cons("\n", acc2); });
    return xaf_emit_lines_acc(src, al_tail(items), col, acc3);
  }
}

/// Render a sequence of CST items one per line aligned to a common column.
[[nodiscard]] AlVal xaf_emit_lines_loop(auto src, auto items, auto col, auto acc) {
  return al_bytes_concat(al_reverse(xaf_emit_lines_acc(src, items, col, acc)));
}

/// Stream `let`/`let*` binding pairs aligned under the opening binding paren onto `acc`, keeping comments intact.
// local
[[nodiscard]] AlVal xaf_emit_let_bnds_acc(auto src, auto bitems, auto bcol, auto acc, auto firstp) {
  if (al_is_null(bitems)) {
    return acc;
  } else {
    const auto it = al_head(bitems);
    const auto tr = xaf_item_triv(it);
    const auto acc1 = [&]() -> AlVal {
      if (al_truthy(firstp) && al_is_null(tr)) {
        return acc;
      } else {
        return xaf_push(
          xaf_spaces(bcol),
          xaf_emit_triv_acc(
            tr,
            bcol,
            al_if(al_truthy(firstp), [&]() { return al_cons("\n", acc); }, [&]() { return acc; })
          )
        );
      }
    }();
    const auto acc2 = xaf_emit_item_body_acc(src, it, bcol, acc1);
    const auto acc3 = al_if(al_is_null(al_tail(bitems)), [&]() { return acc2; }, [&]() { return al_cons("\n", acc2); });
    return xaf_emit_let_bnds_acc(src, al_tail(bitems), bcol, acc3, nullptr);
  }
}

/// Return the tighter of two column caps, where a negative cap means unbounded.
// local
[[nodiscard]] int64_t xaf_min_end(int64_t a, int64_t b) {
  if (a < int64_t{0}) {
    return b;
  } else if (b < int64_t{0}) {
    return a;
  } else if (a < b) {
    return a;
  } else {
    return b;
  }
}

/// Return true when `end-col` fits within optional column cap `max-end` (negative means unbounded).
// local
[[nodiscard]] bool xaf_fits_end_p(int64_t end_col, int64_t max_end) {
  return ((max_end < int64_t{0}) || (end_col <= max_end));
}

/// Render a single CST item onto one line within `max-end`, or nil if multiline, over budget, or disallowed EOL comment.
[[nodiscard]] AlVal xaf_try_emit_item_single(auto src, auto it, int64_t col, int64_t max_end, bool allow_eol) {
  const auto eol = xaf_item_eol(it);
  const auto el = al_len(eol);
  if ((!allow_eol) && (el > int64_t{0})) {
    return nullptr;
  } else {
    const auto nd_max = al_if(((max_end < int64_t{0}) || (el == int64_t{0})), [&]() { return max_end; }, [&]() { return al_fx_sub(max_end, al_fx_add(el, int64_t{1})); });
    const auto s = xaf_try_emit_single(src, xaf_item_node(it), col, nd_max);
    if (al_is_null(s)) {
      return nullptr;
    } else if (el > int64_t{0}) {
      return al_cat(s, " ", eol);
    } else {
      return s;
    }
  }
}

/// Render call arguments onto one line with bounded column budget `max-end`, returning nil in O(1) once exceeded.
[[nodiscard]] AlVal xaf_try_emit_inline_args(auto src, auto items, int64_t col, int64_t max_end, auto acc) {
  if (al_is_null(items)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto it = al_head(items);
    const auto tr = xaf_item_triv(it);
    const auto eol = xaf_item_eol(it);
    if ((!al_is_null(tr)) ||
      (al_len(eol) > int64_t{0}) ||
      ((max_end >= int64_t{0}) && (col >= max_end))) {
      return nullptr;
    } else {
      const auto item_max = al_if((max_end < int64_t{0}), [&]() { return int64_t{-1}; }, [&]() { return al_fx_sub(max_end, int64_t{1}); });
      const auto s = xaf_try_emit_single(src, xaf_item_node(it), col, item_max);
      if (al_is_null(s)) {
        return nullptr;
      } else {
        return xaf_try_emit_inline_args(
          src,
          al_tail(items),
          (col + int64_t{1} + al_len(s)),
          max_end,
          al_cons(al_cat(" ", s), acc)
        );
      }
    }
  }
}

/// True when a synthetic list node's special-form layout always emits at least one newline.
// local
[[nodiscard]] bool xaf_list_always_ml_p(auto hn, auto args) {
  if (al_is_null(hn)) {
    return false;
  } else if ((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) &&
    al_is_pair(args) &&
    al_is_pair(al_tail(args)) &&
    al_eq(al_at_c<0>(xaf_item_node(al_head(args))), al_sym("list"))) {
    return true;
  } else if (al_equal(hn, "->>") && al_is_pair(args) && al_is_pair(al_tail(args))) {
    return true;
  } else if (al_equal(hn, "cond") && al_is_pair(args)) {
    return true;
  } else if (al_equal(hn, "if") && (xaf_list_len(args) >= int64_t{2})) {
    return true;
  } else if (al_truthy(xaf_defun_head_p(hn)) &&
    (xaf_list_len(args) >= int64_t{3}) &&
    (!al_truthy(xaf_item_has_cmts_p(al_head(args)))) &&
    (!al_truthy(xaf_item_has_cmts_p(al_head(al_tail(args)))))) {
    return true;
  } else if ((al_equal(hn, "mv-let") || al_equal(hn, "bind")) &&
    (xaf_list_len(args) >= int64_t{3}) &&
    (!al_truthy(xaf_item_has_cmts_p(al_head(args))))) {
    return true;
  } else if (al_equal(hn, "lambda") &&
    al_is_pair(args) &&
    (!al_truthy(xaf_item_has_cmts_p(al_head(args))))) {
    const auto [_lhdr, lbody] = xaf_skip_lambda_header(al_tail(args));
    return (!al_is_null(lbody));
  } else if (al_is_pair(args) &&
    al_is_pair(al_tail(args)) &&
    (al_equal(hn, "case") || al_equal(hn, "match") || al_equal(hn, "module")) &&
    (!al_truthy(xaf_item_has_cmts_p(al_head(args))))) {
    return true;
  } else if (al_is_pair(args) &&
    al_truthy(xaf_trait_impl_head_p(hn)) &&
    al_eq(al_at_c<0>(xaf_item_node(al_head(args))), al_sym("list"))) {
    const auto [_hdr, members] = xaf_split_trait_impl_hdr(hn, args);
    return (!al_is_null(members));
  } else if (al_is_pair(args) &&
    (al_equal(hn, "progn") || al_equal(hn, "with-arena") || al_equal(hn, "recv-match"))) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto bn = xaf_base_sym_name(hn);
    return (al_is_pair(args) &&
      (xaf_list_len(args) >= int64_t{3}) &&
      (al_equal(bn, "if-let") ||
        al_equal(bn, "when") ||
        al_equal(bn, "unless") ||
        al_equal(bn, "when-let")));
  }())) {
    return true;
  } else {
    return false;
  }
}

/// Emit a synthetic `(hd arg ...)` list onto one line within `lim`, or nil if it wraps or exceeds budget.
// local
[[nodiscard]] AlVal xaf_try_emit_list_inline(auto src, auto hd_nd, auto args, auto trail, int64_t col, int64_t lim) {
  if ((lim >= int64_t{0}) && (al_fx_add(col, int64_t{2}) >= lim)) {
    return nullptr;
  } else {
    const auto hd_max = al_if((lim < int64_t{0}), [&]() { return int64_t{-1}; }, [&]() { return al_fx_sub(lim, (al_is_null(args) ? int64_t{1} : int64_t{2})); });
    const auto hd_s = xaf_try_emit_single(src, hd_nd, al_fx_add(col, int64_t{1}), hd_max);
    if (al_is_null(hd_s)) {
      return nullptr;
    } else if (al_is_null(args)) {
      if ((!(al_is_null(xaf_strip_blank_triv(trail, nullptr)))) ||
        al_truthy(xaf_has_trailing_line_cmt(hd_s)) ||
        (!(xaf_fits_end_p((col + int64_t{2} + al_len(hd_s)), lim)))) {
        return nullptr;
      } else {
        return al_cat("(", hd_s, ")");
      }
    } else if (!al_is_null(trail)) {
      return nullptr;
    } else {
      const auto inl = xaf_try_emit_inline_args(
        src,
        args,
        (col + int64_t{1} + al_len(hd_s)),
        al_if((lim < int64_t{0}), [&]() { return int64_t{-1}; }, [&]() { return al_fx_sub(lim, int64_t{1}); }),
        nullptr
      );
      if ((!al_is_null(inl)) && xaf_fits_end_p((col + int64_t{2} + al_len(hd_s) + al_len(inl)), lim)) {
        return al_cat("(", hd_s, inl, ")");
      } else {
        return nullptr;
      }
    }
  }
}

/// Emit a synthetic list CST node onto one line within `max-end`, returning nil in O(1) when multiline.
// local
[[nodiscard]] AlVal xaf_try_emit_list_single(auto src, auto nd, int64_t col, int64_t max_end) {
  const auto items = al_at_c<1>(nd);
  const auto trail = al_at_c<2>(nd);
  if (al_is_null(items)) {
    if (al_is_null(xaf_strip_blank_triv(trail, nullptr)) &&
      xaf_fits_end_p(al_fx_add(col, int64_t{2}), max_end)) {
      return "()";
    } else {
      return nullptr;
    }
  } else {
    const auto hd_it = al_head(items);
    const auto hd_nd = xaf_item_node(hd_it);
    const auto hn = xaf_sym_low(hd_nd);
    const auto args = al_tail(items);
    const auto tag = al_vec_get_or(nd, int64_t{6}, nullptr);
    if (al_truthy(xaf_item_has_cmts_p(hd_it)) || xaf_list_always_ml_p(hn, args)) {
      return nullptr;
    } else if (al_equal(hn, "->>") && al_is_pair(args)) {
      const auto init_it = al_head(args);
      if ((!(al_is_null(xaf_strip_blank_triv(xaf_item_triv(init_it), nullptr)))) ||
        (!(al_is_null(xaf_strip_blank_triv(trail, nullptr))))) {
        return nullptr;
      } else {
        const auto is = xaf_try_emit_item_single(
          src,
          init_it,
          al_fx_add(col, int64_t{5}),
          al_if((max_end < int64_t{0}), [&]() { return int64_t{-1}; }, [&]() { return al_fx_sub(max_end, int64_t{1}); }),
          false
        );
        if ((!al_is_null(is)) &&
          (!al_truthy(xaf_has_trailing_line_cmt(is))) &&
          xaf_fits_end_p((col + int64_t{6} + al_len(is)), max_end)) {
          return al_cat("(->> ", is, ")");
        } else {
          return nullptr;
        }
      }
    } else if (al_equal(hn, "cond") && al_is_null(args)) {
      if (al_is_null(xaf_strip_blank_triv(trail, nullptr)) &&
        xaf_fits_end_p(al_fx_add(col, int64_t{6}), max_end)) {
        return "(cond)";
      } else {
        return nullptr;
      }
    } else if ((al_equal(hn, "progn") || al_equal(hn, "with-arena") || al_equal(hn, "recv-match")) &&
      al_is_null(args)) {
      return xaf_try_emit_list_inline(src, hd_nd, nullptr, trail, col, max_end);
    } else if (al_is_pair(args) &&
      al_is_null(al_tail(args)) &&
      (al_equal(hn, "case") ||
        al_equal(hn, "match") ||
        al_equal(hn, "module") ||
        al_equal(hn, "lambda")) &&
      (!al_truthy(xaf_item_has_cmts_p(al_head(args))))) {
      if (!(al_is_null(xaf_strip_blank_triv(trail, nullptr)))) {
        return nullptr;
      } else {
        const auto hd_s = xaf_try_emit_single(
          src,
          hd_nd,
          al_fx_add(col, int64_t{1}),
          al_if((max_end < int64_t{0}), [&]() { return int64_t{-1}; }, [&]() { return al_fx_sub(max_end, int64_t{2}); })
        );
        const auto a0_s = [&]() -> AlVal {
          if (al_is_null(hd_s)) {
            return nullptr;
          } else {
            return xaf_try_emit_item_single(
              src,
              al_head(args),
              (col + al_len(hn) + int64_t{2}),
              al_if((max_end < int64_t{0}), [&]() { return int64_t{-1}; }, [&]() { return al_fx_sub(max_end, int64_t{1}); }),
              false
            );
          }
        }();
        if ((!al_is_null(a0_s)) &&
          (!al_truthy(xaf_has_trailing_line_cmt(a0_s))) &&
          xaf_fits_end_p((col + int64_t{3} + al_len(hd_s) + al_len(a0_s)), max_end)) {
          return al_cat("(", hd_s, " ", a0_s, ")");
        } else {
          return nullptr;
        }
      }
    } else if (al_is_pair(args) &&
      al_truthy(xaf_trait_impl_head_p(hn)) &&
      al_eq(al_at_c<0>(xaf_item_node(al_head(args))), al_sym("list"))) {
      return nullptr;
    } else if (al_eq(tag, al_sym("type-rec"))) {
      return xaf_try_emit_list_inline(
        src,
        hd_nd,
        args,
        trail,
        col,
        xaf_min_end(max_end, int64_t{88})
      );
    } else if (al_eq(tag, al_sym("t15-where-hdr"))) {
      const auto lim = xaf_min_end(max_end, int64_t{80});
      const auto flat = xaf_t18b_flat_effect_header(src, nd, col);
      if ((!al_is_null(flat)) &&
        (!al_truthy(xaf_has_nl(flat))) &&
        xaf_fits_end_p(al_fx_add(col, al_len(flat)), lim)) {
        return flat;
      } else if (!al_is_null(trail)) {
        return nullptr;
      } else {
        const auto inl = xaf_try_emit_inline_args(src, items, al_fx_add(col, int64_t{1}), lim, nullptr);
        if ((!al_is_null(inl)) && xaf_fits_end_p((col + int64_t{1} + al_len(inl)), lim)) {
          return al_cat("(", al_sub(inl, int64_t{1}, al_len(inl)), ")");
        } else {
          return nullptr;
        }
      }
    } else if (al_eq(tag, al_sym("t18-ty-pat"))) {
      return xaf_try_emit_list_inline(src, hd_nd, args, trail, col, max_end);
    } else if (al_eq(tag, al_sym("t18-bind-form"))) {
      return xaf_try_emit_list_inline(
        src,
        hd_nd,
        args,
        trail,
        col,
        xaf_min_end(max_end, int64_t{80})
      );
    } else if (al_eq(tag, al_sym("t21-len"))) {
      const auto flat = xaf_t21_flat_len_node(src, nd, col);
      if (!al_is_null(flat)) {
        if ((!al_truthy(xaf_has_nl(flat))) && xaf_fits_end_p(al_fx_add(col, al_len(flat)), max_end)) {
          return flat;
        } else {
          return nullptr;
        }
      } else {
        return xaf_try_emit_list_inline(
          src,
          hd_nd,
          args,
          trail,
          col,
          xaf_min_end(max_end, int64_t{80})
        );
      }
    } else if (al_eq(tag, al_sym("t21a-newtype"))) {
      const auto lim = xaf_min_end(max_end, int64_t{88});
      const auto n = xaf_list_len(args);
      if (al_is_null(trail) && ((n == int64_t{2}) || (n == int64_t{3}))) {
        return xaf_try_emit_list_inline(src, hd_nd, args, nullptr, col, lim);
      } else {
        return nullptr;
      }
    } else {
      const auto budget = (al_eq(tag, al_sym("type-or")) ? int64_t{88} : int64_t{80});
      return xaf_try_emit_list_inline(src, hd_nd, args, trail, col, xaf_min_end(max_end, budget));
    }
  }
}

/// Emit a synthetic dotted-pair CST node onto one line within `max-end`, or nil if multiline or over budget.
// local
[[nodiscard]] AlVal xaf_try_emit_dot_single(auto src, auto nd, int64_t col, int64_t max_end) {
  const auto items = al_at_c<1>(nd);
  const auto tail_it = al_at_c<2>(nd);
  const auto trail = al_at_c<3>(nd);
  if ((!al_is_null(trail)) ||
    (!al_is_null(xaf_item_triv(tail_it))) ||
    (al_len(xaf_item_eol(tail_it)) > int64_t{0})) {
    return nullptr;
  } else {
    const auto dot_lim = xaf_min_end(
      al_if((max_end < int64_t{0}), [&]() { return int64_t{80}; }, [&]() { return al_fx_add(max_end, int64_t{1}); }),
      int64_t{80}
    );
    const auto inl_hd = xaf_try_emit_inline_args(
      src,
      items,
      al_fx_add(col, int64_t{1}),
      al_fx_sub(dot_lim, int64_t{4}),
      nullptr
    );
    if (al_is_null(inl_hd)) {
      return nullptr;
    } else {
      const auto t_col = (col + int64_t{4} + al_len(inl_hd));
      const auto t_s = xaf_try_emit_single(src, xaf_item_node(tail_it), t_col, al_fx_sub(dot_lim, int64_t{1}));
      if ((!al_is_null(t_s)) &&
        ((col + int64_t{5} + al_len(inl_hd) + al_len(t_s)) <= int64_t{80}) &&
        xaf_fits_end_p((col + int64_t{4} + al_len(inl_hd) + al_len(t_s)), max_end)) {
        return al_cat("(", al_sub(inl_hd, int64_t{1}, al_len(inl_hd)), " . ", t_s, ")");
      } else {
        return nullptr;
      }
    }
  }
}

/// Emit a CST node onto a single line within optional column cap `max-end`, or return nil in O(<=88) steps.
[[nodiscard]] AlVal xaf_try_emit_single(auto src, auto nd, int64_t col, int64_t max_end) {
  const auto st = xaf_node_start(nd);
  if (st >= int64_t{0}) {
    const auto en = xaf_node_end(nd);
    const auto n = al_fx_sub(en, st);
    if ((!(xaf_fits_end_p(al_fx_add(col, n), max_end))) ||
      (bytes_find_byte_in(src, st, en, int64_t{10}) >= int64_t{0})) {
      return nullptr;
    } else {
      return al_sub(src, st, en);
    }
  } else {
    const auto k = al_at_c<0>(nd);
    if (al_eq(k, al_sym("atom"))) {
      const auto raw = al_at_c<1>(nd);
      if ((!(xaf_fits_end_p(al_fx_add(col, al_len(raw)), max_end))) || al_truthy(xaf_has_nl(raw))) {
        return nullptr;
      } else {
        return raw;
      }
    } else if (al_eq(k, al_sym("quote"))) {
      const auto qi = al_at_c<2>(nd);
      const auto qstr = al_at_c<1>(nd);
      const auto qtr = xaf_strip_blank_triv(xaf_item_triv(qi), nullptr);
      if (!al_is_null(qtr)) {
        return nullptr;
      } else {
        const auto s = xaf_try_emit_item_single(src, qi, al_fx_add(col, al_len(qstr)), max_end, true);
        if (al_is_null(s)) {
          return nullptr;
        } else {
          return al_cat(qstr, s);
        }
      }
    } else if (al_eq(k, al_sym("dot"))) {
      return xaf_try_emit_dot_single(src, nd, col, max_end);
    } else if (al_eq(k, al_sym("vec"))) {
      const auto items = al_at_c<1>(nd);
      const auto trail = al_at_c<2>(nd);
      if (al_is_null(items)) {
        if (al_is_null(xaf_strip_blank_triv(trail, nullptr)) &&
          xaf_fits_end_p(al_fx_add(col, int64_t{3}), max_end)) {
          return "#()";
        } else {
          return nullptr;
        }
      } else if (!al_is_null(trail)) {
        return nullptr;
      } else {
        const auto lim = xaf_min_end(max_end, int64_t{78});
        const auto inl = xaf_try_emit_inline_args(src, items, al_fx_add(col, int64_t{2}), lim, nullptr);
        if ((!al_is_null(inl)) && xaf_fits_end_p((col + int64_t{2} + al_len(inl)), lim)) {
          return al_cat("#(", al_sub(inl, int64_t{1}, al_len(inl)), ")");
        } else {
          return nullptr;
        }
      }
    } else if (al_eq(k, al_sym("list"))) {
      return xaf_try_emit_list_single(src, nd, col, max_end);
    } else {
      return nullptr;
    }
  }
}

/// Stream one `cond` clause inline if short and comment-free, otherwise as a multi-line indented block onto `acc`.
// local
[[nodiscard]] AlVal xaf_emit_cond_clause_acc(auto src, auto ci, auto col, auto acc) {
  const auto cnd = xaf_item_node(ci);
  const auto acc0 = xaf_push(xaf_spaces(col), xaf_emit_triv_acc(xaf_item_triv(ci), col, acc));
  const auto eol = xaf_item_eol(ci);
  const auto add_eol = [=](auto a) -> AlVal {
    if (al_len(eol) > int64_t{0}) {
      return al_cons(eol, al_cons(" ", a));
    } else {
      return a;
    }
  };
  if (!(al_eq(al_at_c<0>(cnd), al_sym("list")))) {
    return add_eol(xaf_emit_node_acc(src, cnd, col, acc0));
  } else {
    const auto citems = al_at_c<1>(cnd);
    if (al_is_null(citems) || (xaf_node_start(cnd) >= int64_t{0})) {
      return add_eol(xaf_emit_node_acc(src, cnd, col, acc0));
    } else if (xaf_list_len(citems) == int64_t{2}) {
      const auto t_it = al_head(citems);
      const auto b_it = al_head(al_tail(citems));
      const auto t_tr = xaf_strip_blank_triv(xaf_item_triv(t_it), nullptr);
      const auto b_tr = xaf_item_triv(b_it);
      const auto ts_inl = al_if((al_is_null(t_tr) && al_is_null(b_tr) && al_is_null(al_at_c<2>(cnd))), [&]() { return xaf_try_emit_item_single(src, t_it, al_fx_add(col, int64_t{1}), int64_t{77}, false); }, [&]() { return nullptr; });
      const auto bs_inline = [&]() -> AlVal {
        if ((!al_is_null(ts_inl)) && (!al_truthy(xaf_has_trailing_line_cmt(ts_inl)))) {
          return xaf_try_emit_item_single(
            src,
            b_it,
            (col + int64_t{2} + al_len(ts_inl)),
            int64_t{77},
            false
          );
        } else {
          return nullptr;
        }
      }();
      if ((!al_is_null(bs_inline)) &&
        (!al_truthy(xaf_has_trailing_line_cmt(bs_inline))) &&
        ((col + int64_t{3} + al_len(ts_inl) + al_len(bs_inline)) <= int64_t{78})) {
        return add_eol(al_cons(")", al_cons(bs_inline, al_cons(" ", al_cons(ts_inl, al_cons("(", acc0))))));
      } else {
        const auto bcol = al_fx_add(col, int64_t{1});
        const auto acc1 = [&]() -> AlVal {
          if (al_is_null(t_tr)) {
            return xaf_emit_item_body_acc(src, t_it, bcol, al_cons("(", acc0));
          } else {
            return xaf_emit_item_body_acc(
              src,
              t_it,
              bcol,
              xaf_push(xaf_spaces(bcol), xaf_emit_triv_acc(t_tr, bcol, al_cons("(\n", acc0)))
            );
          }
        }();
        const auto acc2 = xaf_push(xaf_spaces(bcol), xaf_emit_triv_acc(b_tr, bcol, al_cons("\n", acc1)));
        const auto acc3 = xaf_emit_item_body_acc(src, b_it, bcol, acc2);
        return add_eol(xaf_emit_close_acc(acc3, al_at_c<2>(cnd), bcol));
      }
    } else {
      const auto t_it = al_head(citems);
      const auto t_tr = xaf_strip_blank_triv(xaf_item_triv(t_it), nullptr);
      const auto bcol = al_fx_add(col, int64_t{1});
      const auto acc1 = [&]() -> AlVal {
        if (al_is_null(t_tr)) {
          return xaf_emit_item_body_acc(src, t_it, bcol, al_cons("(", acc0));
        } else {
          return xaf_emit_item_body_acc(
            src,
            t_it,
            bcol,
            xaf_push(xaf_spaces(bcol), xaf_emit_triv_acc(t_tr, bcol, al_cons("(\n", acc0)))
          );
        }
      }();
      const auto acc2 = xaf_emit_lines_acc(src, al_tail(citems), bcol, al_cons("\n", acc1));
      return add_eol(xaf_emit_close_acc(acc2, al_at_c<2>(cnd), bcol));
    }
  }
}

/// Stream all clauses of a `cond` form separated by newlines onto `acc`.
// local
[[nodiscard]] AlVal xaf_emit_cond_clauses_acc(auto src, auto cls, auto col, auto acc) {
  if (al_is_null(cls)) {
    return acc;
  } else {
    const auto acc1 = xaf_emit_cond_clause_acc(src, al_head(cls), col, acc);
    const auto acc2 = al_if(al_is_null(al_tail(cls)), [&]() { return acc1; }, [&]() { return al_cons("\n", acc1); });
    return xaf_emit_cond_clauses_acc(src, al_tail(cls), col, acc2);
  }
}

/// Scan backward for `/` to separate module prefixes from base symbol names.
[[nodiscard]] AlVal xaf_find_last_slash(auto s, auto i) {
  if (i < int64_t{0}) {
    return int64_t{-1};
  } else if (al_at(s, i) == int64_t{47}) {
    return i;
  } else {
    return xaf_find_last_slash(s, al_fx_sub(i, int64_t{1}));
  }
}

/// Strip any `mod/` qualifier from a symbol to recognize aliased Tier 1 layout forms.
[[nodiscard]] AlVal xaf_base_sym_name(auto hn) {
  if (al_is_null(hn)) {
    return nullptr;
  } else {
    const auto sl = xaf_find_last_slash(hn, al_fx_sub(al_len(hn), int64_t{1}));
    if (sl < int64_t{0}) {
      return hn;
    } else {
      return al_sub(hn, al_fx_add(sl, int64_t{1}), al_len(hn));
    }
  }
}

/// Compute the ending column of the final line of a rendered string that starts at `start-col`.
// local
[[nodiscard]] int64_t xaf_last_line_col(std::string s, int64_t start_col) {
  const auto nl = xaf_find_last_nl(s, al_fx_sub(al_len(s), int64_t{1}));
  if (nl < int64_t{0}) {
    return al_fx_add(start_col, al_len(s));
  } else {
    return al_fx_sub(al_fx_sub(al_len(s), nl), int64_t{1});
  }
}

/// Stream a function definition's optional `-> RetType` and `!cap` annotations onto `acc`.
// local
[[nodiscard]] AlVal xaf_emit_defun_hdr_acc(auto src, auto hdr, auto col, auto hdr_col, auto acc) {
  if (al_is_null(hdr)) {
    return acc;
  } else {
    const auto lim = (al_eq(al_vec_get_or(xaf_item_node(al_head(hdr)), int64_t{7}, nullptr), al_sym("t12-ret")) ? int64_t{88} : int64_t{-1});
    const auto hs = xaf_try_emit_inline_args(src, hdr, al_narrow<int64_t>(hdr_col), lim, nullptr);
    if ((!al_is_null(hs)) &&
      ((lim < int64_t{0}) || (al_fx_add(hdr_col, al_len(hs)) <= int64_t{88}))) {
      return xaf_push(hs, al_narrow<XafStrlist>(acc));
    } else {
      const auto hcol = al_fx_add(col, int64_t{2});
      const auto a_it = al_head(hdr);
      if (al_is_pair(al_tail(hdr)) &&
        al_equal(xaf_sym_low(xaf_item_node(a_it)), "->") &&
        (al_len(xaf_item_eol(a_it)) == int64_t{0}) &&
        al_is_null(xaf_item_triv(al_head(al_tail(hdr))))) {
        const auto acc1 = al_cons("-> ", xaf_push(
          xaf_spaces(hcol),
          xaf_emit_triv_acc(xaf_item_triv(a_it), hcol, al_cons("\n", acc))
        ));
        const auto acc2 = xaf_emit_item_body_acc(src, al_head(al_tail(hdr)), al_fx_add(hcol, int64_t{3}), acc1);
        const auto rest = al_tail(al_tail(hdr));
        if (al_is_null(rest)) {
          return acc2;
        } else {
          return xaf_emit_lines_acc(src, rest, hcol, al_cons("\n", acc2));
        }
      } else {
        return xaf_emit_lines_acc(src, hdr, hcol, al_cons("\n", acc));
      }
    }
  }
}

/// Render additional `trait` (`:super <arg>`) or parameterized `impl` (`<trait-app>`) header items
/// on the opening line when comment-free, breaking to `col + 2` only for leading trivia or prior EOL comments.
// local
[[nodiscard]] std::string xaf_emit_trait_hdr_rest(std::string src, std::vector<std::vector<AlVal>> items, int64_t col, int64_t cur_col, XafStrlist acc) {
  if (al_list_empty(items)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto it = al_head(items);
    const auto tr = xaf_item_triv(it);
    const auto eol = xaf_item_eol(it);
    const auto need_nl = ((cur_col < int64_t{0}) || (!al_is_null(tr)));
    const auto icol = al_if(al_truthy(need_nl), [&]() { return al_fx_add(col, int64_t{2}); }, [&]() { return al_fx_add(cur_col, int64_t{1}); });
    const auto pfx = al_if(al_truthy(need_nl), [&]() { return al_cat("\n", xaf_emit_triv(tr, icol, nullptr), xaf_spaces(icol)); }, [&]() { return " "; });
    const auto bs = xaf_t18b_emit_trait_hdr_item(src, it, icol);
    const auto next_col = al_if(((al_len(eol) > int64_t{0}) || al_truthy(xaf_has_nl(bs))), [&]() { return int64_t{-1}; }, [&]() { return al_fx_add(icol, al_len(bs)); });
    return xaf_emit_trait_hdr_rest(
      src,
      al_tail(items),
      col,
      next_col,
      al_cons(al_cat(pfx, bs), acc)
    );
  }
}

/// Wave-T11 trait and impl arm of `xaf-emit-node-acc`: streams a `trait`/`impl` form's header and members onto `acc`.
// local
[[nodiscard]] AlVal xaf_emit_trait_impl_acc(auto src, auto hn, auto args, auto hd_s, auto trail, auto col, auto acc) {
  const auto [hdr, members] = xaf_split_trait_impl_hdr(hn, args);
  const auto a0 = al_head(hdr);
  const auto hdr_s = [&]() -> AlVal {
    if (al_is_null(xaf_item_triv(a0))) {
      const auto a0_col = (col + al_len(hn) + int64_t{2});
      const auto a0_s = xaf_t18b_emit_trait_hdr_item(src, a0, a0_col);
      const auto end_col = al_if(((al_len(xaf_item_eol(a0)) > int64_t{0}) || al_truthy(xaf_has_nl(a0_s))), [&]() { return int64_t{-1}; }, [&]() { return al_fx_add(a0_col, al_len(a0_s)); });
      return al_cat(" ", a0_s, xaf_emit_trait_hdr_rest(
        al_narrow<std::string>(src),
        al_tail(hdr),
        al_narrow<int64_t>(col),
        end_col,
        nullptr
      ));
    } else {
      return xaf_emit_trait_hdr_rest(
        al_narrow<std::string>(src),
        hdr,
        al_narrow<int64_t>(col),
        int64_t{-1},
        nullptr
      );
    }
  }();
  const auto acc1 = xaf_push(hdr_s, xaf_push(al_narrow<std::string>(hd_s), al_cons("(", acc)));
  const auto acc2 = al_if(al_is_null(members), [&]() { return acc1; }, [&]() { return xaf_emit_lines_acc(src, members, al_fx_add(col, int64_t{2}), al_cons("\n", acc1)); });
  return xaf_emit_close_acc(acc2, trail, al_fx_add(col, int64_t{2}));
}

/// Stream a dotted-pair CST node inline when short and comment-free, else multi-line onto `acc`.
// local
[[nodiscard]] AlVal xaf_emit_dot_node_acc(auto src, auto nd, auto col, auto acc) {
  const auto inl = xaf_try_emit_dot_single(src, nd, al_narrow<int64_t>(col), int64_t{80});
  if (!al_is_null(inl)) {
    return al_cons(inl, acc);
  } else {
    const auto items = al_at_c<1>(nd);
    const auto tail_it = al_at_c<2>(nd);
    const auto trail = al_at_c<3>(nd);
    const auto bcol = al_fx_add(col, int64_t{2});
    const auto acc1 = xaf_emit_lines_acc(src, items, bcol, al_cons("(\n", acc));
    const auto acc2 = al_cons(". ", xaf_push(
      xaf_spaces(bcol),
      xaf_emit_triv_acc(xaf_item_triv(tail_it), bcol, al_cons("\n", acc1))
    ));
    const auto acc3 = xaf_emit_item_body_acc(src, tail_it, al_fx_add(bcol, int64_t{2}), acc2);
    return xaf_emit_close_acc(acc3, trail, bcol);
  }
}

/// Stream a `let`/`let*`/`par-let` list node with aligned bindings and body lines onto `acc`.
// local
[[nodiscard]] AlVal xaf_emit_list_let_acc(auto src, auto hd_s, auto hn, auto args, auto trail, auto col, auto acc) {
  const auto bnds_it = al_head(args);
  const auto bnds_nd = xaf_item_node(bnds_it);
  const auto bitems = al_at_c<1>(bnds_nd);
  const auto bnds_tr = xaf_strip_blank_triv(xaf_item_triv(bnds_it), nullptr);
  const auto bnds_eol = xaf_item_eol(bnds_it);
  const auto bcol = al_if(al_is_null(bnds_tr), [&]() { return (col + al_len(hn) + int64_t{3}); }, [&]() { return al_fx_add(col, int64_t{3}); });
  const auto acc1 = [&]() -> AlVal {
    if (al_is_null(bnds_tr)) {
      return al_cons(" ", xaf_push(al_narrow<std::string>(hd_s), al_cons("(", acc)));
    } else {
      return xaf_push(
        xaf_spaces(al_fx_add(col, int64_t{2})),
        xaf_emit_triv_acc(
          bnds_tr,
          al_fx_add(col, int64_t{2}),
          al_cons("\n", xaf_push(al_narrow<std::string>(hd_s), al_cons("(", acc)))
        )
      );
    }
  }();
  const auto acc2 = [&]() -> AlVal {
    if (al_is_null(bitems)) {
      return xaf_emit_close_acc(al_cons("(", acc1), al_at_c<2>(bnds_nd), bcol);
    } else {
      return xaf_emit_close_acc(
        xaf_emit_let_bnds_acc(src, bitems, bcol, al_cons("(", acc1), true),
        al_at_c<2>(bnds_nd),
        bcol
      );
    }
  }();
  const auto acc3 = al_if((al_len(bnds_eol) > int64_t{0}), [&]() { return al_cons("\n", al_cons(bnds_eol, al_cons(" ", acc2))); }, [&]() { return al_cons("\n", acc2); });
  const auto acc4 = xaf_emit_lines_acc(src, al_tail(args), al_fx_add(col, int64_t{2}), acc3);
  return xaf_emit_close_acc(acc4, trail, al_fx_add(col, int64_t{2}));
}

/// Stream a `(->> init step ...)` thread form with one step per indented line onto `acc`.
// local
[[nodiscard]] AlVal xaf_emit_list_thread_acc(auto src, auto args, auto trail, auto col, auto acc) {
  const auto init_it = al_head(args);
  const auto steps = al_tail(args);
  const auto init_tr = xaf_strip_blank_triv(xaf_item_triv(init_it), nullptr);
  if (al_is_null(steps)) {
    const auto acc1 = [&]() -> AlVal {
      if (al_is_null(init_tr)) {
        return xaf_emit_item_body_acc(src, init_it, al_fx_add(col, int64_t{5}), al_cons("(->> ", acc));
      } else {
        return xaf_emit_item_body_acc(
          src,
          init_it,
          al_fx_add(col, int64_t{2}),
          xaf_push(
            xaf_spaces(al_fx_add(col, int64_t{2})),
            xaf_emit_triv_acc(init_tr, al_fx_add(col, int64_t{2}), al_cons("(->>\n", acc))
          )
        );
      }
    }();
    return xaf_emit_close_acc(acc1, trail, al_fx_add(col, int64_t{2}));
  } else {
    const auto init_inl = al_if(al_is_null(init_tr), [&]() { return xaf_try_emit_item_single(src, init_it, al_fx_add(col, int64_t{5}), int64_t{-1}, true); }, [&]() { return nullptr; });
    const auto acc1 = [&]() -> AlVal {
      if (!al_is_null(init_inl)) {
        return al_cons("\n", al_cons(init_inl, al_cons("(->> ", acc)));
      } else {
        return al_cons("\n", xaf_emit_item_body_acc(
          src,
          init_it,
          al_fx_add(col, int64_t{2}),
          xaf_push(
            xaf_spaces(al_fx_add(col, int64_t{2})),
            xaf_emit_triv_acc(init_tr, al_fx_add(col, int64_t{2}), al_cons("(->>\n", acc))
          )
        ));
      }
    }();
    const auto acc2 = xaf_emit_lines_acc(src, steps, al_fx_add(col, int64_t{2}), acc1);
    return xaf_emit_close_acc(acc2, trail, al_fx_add(col, int64_t{2}));
  }
}

/// Stream a `def`/`def-`/`defun`/`defun-local` form with its header, return type, and body onto `acc`.
// local
[[nodiscard]] AlVal xaf_emit_list_defun_acc(auto src, auto hd_s, auto hn, auto args, auto trail, auto col, auto acc) {
  const auto [hdr, body] = xaf_skip_defun_header(al_tail(al_tail(args)));
  const auto nm_col = (col + al_len(hn) + int64_t{2});
  const auto nm_s = xaf_emit_item_body(src, al_head(args), nm_col);
  const auto nm_ml = xaf_has_nl(nm_s);
  const auto ps_col = al_if(al_truthy(nm_ml), [&]() { return al_fx_add(col, int64_t{2}); }, [&]() { return al_fx_add(al_fx_add(nm_col, al_len(nm_s)), int64_t{1}); });
  const auto ps_sep = al_if(al_truthy(nm_ml), [&]() { return al_cat("\n", xaf_spaces(ps_col)); }, [&]() { return " "; });
  const auto ps_s = xaf_emit_item_body(src, al_head(al_tail(args)), ps_col);
  const auto hdr_col = al_fx_add(xaf_last_line_col(ps_s, ps_col), int64_t{1});
  const auto acc1 = xaf_push(
    ps_s,
    xaf_push(
      ps_sep,
      xaf_push(nm_s, al_cons(" ", xaf_push(al_narrow<std::string>(hd_s), al_cons("(", acc))))
    )
  );
  const auto acc2 = xaf_emit_defun_hdr_acc(src, hdr, col, hdr_col, acc1);
  const auto acc3 = xaf_emit_lines_acc(src, body, al_fx_add(col, int64_t{2}), al_cons("\n", acc2));
  return xaf_emit_close_acc(acc3, trail, al_fx_add(col, int64_t{2}));
}

/// Stream a `mv-let` or `bind` form onto `acc`, breaking the producer onto its own line when wide.
// local
[[nodiscard]] AlVal xaf_emit_list_mvlet_acc(auto src, auto hd_s, auto hn, auto args, auto trail, auto col, auto acc) {
  const auto vs_s = xaf_emit_item_body(src, al_head(args), (col + al_len(hn) + int64_t{2}));
  const auto pr_it = al_head(al_tail(args));
  const auto pr_col = (col + al_len(hn) + int64_t{3} + al_len(vs_s));
  const auto pr_inl = al_if(al_is_null(xaf_item_triv(pr_it)), [&]() { return xaf_try_emit_item_single(src, pr_it, pr_col, int64_t{83}, true); }, [&]() { return nullptr; });
  const auto acc0 = xaf_push(vs_s, al_cons(" ", xaf_push(al_narrow<std::string>(hd_s), al_cons("(", acc))));
  const auto acc1 = [&]() -> AlVal {
    if ((!al_is_null(pr_inl)) && ((pr_col + int64_t{1} + al_len(pr_inl)) <= int64_t{84})) {
      return al_cons("\n", al_cons(pr_inl, al_cons(" ", acc0)));
    } else {
      return al_cons("\n", xaf_emit_item_body_acc(
        src,
        pr_it,
        al_fx_add(col, int64_t{2}),
        xaf_push(
          xaf_spaces(al_fx_add(col, int64_t{2})),
          xaf_emit_triv_acc(xaf_item_triv(pr_it), al_fx_add(col, int64_t{2}), al_cons("\n", acc0))
        )
      ));
    }
  }();
  const auto acc2 = xaf_emit_lines_acc(src, al_tail(al_tail(args)), al_fx_add(col, int64_t{2}), acc1);
  return xaf_emit_close_acc(acc2, trail, al_fx_add(col, int64_t{2}));
}

/// Stream a general call list inline when within budget (88 cols for tagged type-position singleton unions, 80 otherwise),
/// else one arg per line onto `acc`, streaming deep non-atom heads directly without materializing quadratic copies.
// local
[[nodiscard]] AlVal xaf_emit_list_default_acc(auto src, auto nd, auto hd_nd, auto args, auto trail, auto col, auto acc) {
  const auto budget = (al_eq(al_vec_get_or(nd, int64_t{6}, nullptr), al_sym("type-or")) ? int64_t{88} : int64_t{80});
  const auto hd_inl = xaf_try_emit_single(
    src,
    hd_nd,
    al_fx_add(col, int64_t{1}),
    al_fx_sub(budget, int64_t{1})
  );
  const auto hd_s = [&]() -> AlVal {
    if (!al_is_null(hd_inl)) {
      return hd_inl;
    } else if (al_is_null(args) || (col >= int64_t{73})) {
      return nullptr;
    } else {
      return xaf_emit_node(src, hd_nd, al_fx_add(col, int64_t{1}));
    }
  }();
  if (al_is_null(hd_s)) {
    const auto acc1 = xaf_emit_node_acc(src, hd_nd, al_fx_add(col, int64_t{1}), al_cons("(", acc));
    const auto acc2 = al_if(al_is_null(args), [&]() { return acc1; }, [&]() { return xaf_emit_lines_acc(src, args, al_fx_add(col, int64_t{2}), al_cons("\n", acc1)); });
    return xaf_emit_close_acc(acc2, trail, al_fx_add(col, int64_t{2}));
  } else {
    const auto inl = [&]() -> AlVal {
      if (al_is_null(trail) && (!al_truthy(xaf_has_nl(hd_s)))) {
        return xaf_try_emit_inline_args(
          src,
          args,
          (col + int64_t{1} + al_len(hd_s)),
          al_fx_sub(budget, int64_t{1}),
          nullptr
        );
      } else {
        return nullptr;
      }
    }();
    if ((!al_is_null(inl)) && ((col + int64_t{2} + al_len(hd_s) + al_len(inl)) <= budget)) {
      return al_cons(")", xaf_push(inl, xaf_push(hd_s, al_cons("(", acc))));
    } else if (al_is_null(args)) {
      return xaf_emit_close_acc(xaf_push(hd_s, al_cons("(", acc)), trail, al_fx_add(col, int64_t{2}));
    } else {
      const auto a0_it = al_head(args);
      const auto a0_col = (col + int64_t{2} + al_len(hd_s));
      const auto a0_s = al_if(al_is_null(xaf_item_triv(a0_it)), [&]() { return xaf_try_emit_item_single(src, a0_it, a0_col, int64_t{75}, true); }, [&]() { return nullptr; });
      if ((!al_is_null(a0_s)) && ((col + int64_t{3} + al_len(hd_s) + al_len(a0_s)) <= int64_t{76})) {
        const auto acc1 = al_cons(a0_s, al_cons(" ", xaf_push(hd_s, al_cons("(", acc))));
        const auto acc2 = al_if(al_is_null(al_tail(args)), [&]() { return acc1; }, [&]() { return xaf_emit_lines_acc(src, al_tail(args), al_fx_add(col, int64_t{2}), al_cons("\n", acc1)); });
        return xaf_emit_close_acc(acc2, trail, al_fx_add(col, int64_t{2}));
      } else {
        return xaf_emit_close_acc(
          xaf_emit_lines_acc(
            src,
            args,
            al_fx_add(col, int64_t{2}),
            al_cons("\n", xaf_push(hd_s, al_cons("(", acc)))
          ),
          trail,
          al_fx_add(col, int64_t{2})
        );
      }
    }
  }
}

/// Render a general call list using the streaming accumulator emitter (compatibility wrapper for shard callers).
[[nodiscard]] AlVal xaf_emit_list_default(auto src, auto nd, auto hd_s, auto args, auto trail, auto col) {
  const auto hd_nd = std::vector<AlVal>{
    al_sym("atom"),
    hd_s,
    al_string_downcase(hd_s),
    int64_t{-1},
    int64_t{-1},
    int64_t{-1},
    nullptr,
  };
  return al_bytes_concat(al_reverse(xaf_emit_list_default_acc(src, nd, hd_nd, args, trail, col, nullptr)));
}

/// Stream a tagged special-layout list node (`type-rec`, `t15-where-hdr`, `t18-*`, `t21*`) onto `acc`.
// local
[[nodiscard]] AlVal xaf_emit_list_tagged_acc(auto src, auto nd, auto hd_nd, auto hn, auto args, auto trail, auto col, auto acc) {
  const auto tag = al_vec_get_or(nd, int64_t{6}, nullptr);
  if (al_eq(tag, al_sym("t15-where-hdr"))) {
    return xaf_push(xaf_t15_emit_where_hdr(src, nd, col), al_narrow<XafStrlist>(acc));
  } else if (al_eq(tag, al_sym("t21-len"))) {
    const auto flat = xaf_t21_flat_len_node(src, nd, col);
    if (!al_is_null(flat)) {
      return xaf_push(flat, al_narrow<XafStrlist>(acc));
    } else {
      return xaf_emit_list_default_acc(src, nd, hd_nd, args, trail, col, acc);
    }
  } else if (al_eq(tag, al_sym("type-rec")) ||
    al_eq(tag, al_sym("t18-ty-pat")) ||
    al_eq(tag, al_sym("t18-bind-form")) ||
    al_eq(tag, al_sym("t21a-newtype"))) {
    const auto hd_s = xaf_emit_node(src, hd_nd, al_fx_add(col, int64_t{1}));
    return xaf_push(
      [&]() -> AlVal {
        if (al_eq(tag, al_sym("type-rec"))) {
          return xaf_t15_emit_record(src, nd, hd_s, args, trail, col);
        } else if (al_eq(tag, al_sym("t18-ty-pat"))) {
          return xaf_t18_emit_ty_pat(src, nd, hd_s, args, trail, col);
        } else if (al_eq(tag, al_sym("t18-bind-form"))) {
          return xaf_t18_emit_bind_form(src, nd, hd_s, hn, args, trail, col);
        } else {
          return xaf_t21a_emit_newtype(src, nd, hd_s, args, trail, col);
        }
      }(),
      al_narrow<XafStrlist>(acc)
    );
  } else {
    return xaf_emit_list_default_acc(src, nd, hd_nd, args, trail, col, acc);
  }
}

/// Stream a list CST node onto `acc` by dispatching special forms and macro layouts to focused streaming emitters.
// local
[[nodiscard]] AlVal xaf_emit_list_node_acc(auto src, auto nd, auto col, auto acc) {
  const auto items = al_at_c<1>(nd);
  const auto trail = al_at_c<2>(nd);
  if (al_is_null(items)) {
    return xaf_emit_close_acc(al_cons("(", acc), trail, al_fx_add(col, int64_t{2}));
  } else {
    const auto hd_it = al_head(items);
    const auto hd_nd = xaf_item_node(hd_it);
    const auto hn = xaf_sym_low(hd_nd);
    const auto args = al_tail(items);
    if (al_truthy(xaf_item_has_cmts_p(hd_it))) {
      const auto hd_tr = xaf_strip_blank_triv(xaf_item_triv(hd_it), nullptr);
      const auto acc1 = [&]() -> AlVal {
        if (al_is_null(hd_tr)) {
          return xaf_emit_item_body_acc(src, hd_it, al_fx_add(col, int64_t{1}), al_cons("(", acc));
        } else {
          return xaf_emit_item_body_acc(
            src,
            hd_it,
            al_fx_add(col, int64_t{2}),
            xaf_push(
              xaf_spaces(al_fx_add(col, int64_t{2})),
              xaf_emit_triv_acc(hd_tr, al_fx_add(col, int64_t{2}), al_cons("(\n", acc))
            )
          );
        }
      }();
      const auto acc2 = al_if(al_is_null(args), [&]() { return acc1; }, [&]() { return xaf_emit_lines_acc(src, args, al_fx_add(col, int64_t{2}), al_cons("\n", acc1)); });
      return xaf_emit_close_acc(acc2, trail, al_fx_add(col, int64_t{2}));
    } else if (al_is_null(hn)) {
      return xaf_emit_list_tagged_acc(src, nd, hd_nd, hn, args, trail, col, acc);
    } else if ((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) &&
      al_is_pair(args) &&
      al_is_pair(al_tail(args)) &&
      al_eq(al_at_c<0>(xaf_item_node(al_head(args))), al_sym("list"))) {
      return xaf_emit_list_let_acc(src, al_at_c<1>(hd_nd), hn, args, trail, col, acc);
    } else if (al_equal(hn, "->>") && al_is_pair(args)) {
      return xaf_emit_list_thread_acc(src, args, trail, col, acc);
    } else if (al_equal(hn, "cond")) {
      if (al_is_null(args)) {
        return xaf_emit_close_acc(al_cons("(cond", acc), trail, al_fx_add(col, int64_t{2}));
      } else {
        return xaf_emit_close_acc(
          xaf_emit_cond_clauses_acc(
            src,
            args,
            al_fx_add(col, int64_t{2}),
            al_cons("(cond\n", acc)
          ),
          trail,
          al_fx_add(col, int64_t{2})
        );
      }
    } else if (al_equal(hn, "if") && (xaf_list_len(args) >= int64_t{2})) {
      const auto t_it = al_head(args);
      const auto t_tr = xaf_strip_blank_triv(xaf_item_triv(t_it), nullptr);
      const auto acc1 = [&]() -> AlVal {
        if (al_is_null(t_tr)) {
          return al_cons("\n", xaf_emit_item_body_acc(src, t_it, al_fx_add(col, int64_t{4}), al_cons("(if ", acc)));
        } else {
          return al_cons("\n", xaf_emit_item_body_acc(
            src,
            t_it,
            al_fx_add(col, int64_t{2}),
            xaf_push(
              xaf_spaces(al_fx_add(col, int64_t{2})),
              xaf_emit_triv_acc(t_tr, al_fx_add(col, int64_t{2}), al_cons("(if\n", acc))
            )
          ));
        }
      }();
      const auto acc2 = xaf_emit_lines_acc(src, al_tail(args), al_fx_add(col, int64_t{2}), acc1);
      return xaf_emit_close_acc(acc2, trail, al_fx_add(col, int64_t{2}));
    } else if (al_truthy(xaf_defun_head_p(hn)) &&
      (xaf_list_len(args) >= int64_t{3}) &&
      (!al_truthy(xaf_item_has_cmts_p(al_head(args)))) &&
      (!al_truthy(xaf_item_has_cmts_p(al_head(al_tail(args)))))) {
      return xaf_emit_list_defun_acc(src, al_at_c<1>(hd_nd), hn, args, trail, col, acc);
    } else if ((al_equal(hn, "mv-let") || al_equal(hn, "bind")) &&
      (xaf_list_len(args) >= int64_t{3}) &&
      (!al_truthy(xaf_item_has_cmts_p(al_head(args))))) {
      return xaf_emit_list_mvlet_acc(src, al_at_c<1>(hd_nd), hn, args, trail, col, acc);
    } else if (al_equal(hn, "lambda") &&
      al_is_pair(args) &&
      (!al_truthy(xaf_item_has_cmts_p(al_head(args))))) {
      const auto [lhdr, lbody] = xaf_skip_lambda_header(al_tail(args));
      const auto ps_col = (col + al_len(hn) + int64_t{2});
      const auto ps_s = xaf_emit_item_body(src, al_head(args), ps_col);
      const auto hdr_col = al_fx_add(xaf_last_line_col(ps_s, ps_col), int64_t{1});
      const auto acc1 = xaf_push(ps_s, al_cons(" ", xaf_push(al_at_c<1>(hd_nd), al_cons("(", acc))));
      const auto acc2 = xaf_emit_defun_hdr_acc(src, lhdr, col, hdr_col, acc1);
      const auto acc3 = al_if(al_is_null(lbody), [&]() { return acc2; }, [&]() { return xaf_emit_lines_acc(src, lbody, al_fx_add(col, int64_t{2}), al_cons("\n", acc2)); });
      return xaf_emit_close_acc(acc3, trail, al_fx_add(col, int64_t{2}));
    } else if (al_is_pair(args) &&
      (al_equal(hn, "case") || al_equal(hn, "match") || al_equal(hn, "module")) &&
      (!al_truthy(xaf_item_has_cmts_p(al_head(args))))) {
      const auto acc1 = xaf_emit_item_body_acc(
        src,
        al_head(args),
        (col + al_len(hn) + int64_t{2}),
        al_cons(" ", xaf_push(al_at_c<1>(hd_nd), al_cons("(", acc)))
      );
      const auto acc2 = al_if(al_is_null(al_tail(args)), [&]() { return acc1; }, [&]() { return xaf_emit_lines_acc(src, al_tail(args), al_fx_add(col, int64_t{2}), al_cons("\n", acc1)); });
      return xaf_emit_close_acc(acc2, trail, al_fx_add(col, int64_t{2}));
    } else if (al_is_pair(args) &&
      al_truthy(xaf_trait_impl_head_p(hn)) &&
      al_eq(al_at_c<0>(xaf_item_node(al_head(args))), al_sym("list"))) {
      return xaf_emit_trait_impl_acc(src, hn, args, al_at_c<1>(hd_nd), trail, col, acc);
    } else if (al_equal(hn, "progn") || al_equal(hn, "with-arena") || al_equal(hn, "recv-match")) {
      if (al_is_null(args)) {
        return xaf_emit_close_acc(
          xaf_push(al_at_c<1>(hd_nd), al_cons("(", acc)),
          trail,
          al_fx_add(col, int64_t{2})
        );
      } else {
        return xaf_emit_close_acc(
          xaf_emit_lines_acc(
            src,
            args,
            al_fx_add(col, int64_t{2}),
            al_cons("\n", xaf_push(al_at_c<1>(hd_nd), al_cons("(", acc)))
          ),
          trail,
          al_fx_add(col, int64_t{2})
        );
      }
    } else if (al_truthy([&]() -> AlVal {
      const auto bn = xaf_base_sym_name(hn);
      return (al_is_pair(args) &&
        (xaf_list_len(args) >= int64_t{3}) &&
        (al_equal(bn, "if-let") ||
          al_equal(bn, "when") ||
          al_equal(bn, "unless") ||
          al_equal(bn, "when-let")));
    }())) {
      const auto hd_s = al_at_c<1>(hd_nd);
      const auto a0_it = al_head(args);
      const auto a0_s = [&]() -> AlVal {
        if (al_is_null(xaf_item_triv(a0_it))) {
          return xaf_try_emit_item_single(
            src,
            a0_it,
            (col + int64_t{2} + al_len(hd_s)),
            int64_t{75},
            true
          );
        } else {
          return nullptr;
        }
      }();
      if ((!al_is_null(a0_s)) && ((col + int64_t{3} + al_len(hd_s) + al_len(a0_s)) <= int64_t{76})) {
        return xaf_emit_close_acc(
          xaf_emit_lines_acc(
            src,
            al_tail(args),
            al_fx_add(col, int64_t{2}),
            al_cons("\n", al_cons(a0_s, al_cons(" ", xaf_push(hd_s, al_cons("(", acc)))))
          ),
          trail,
          al_fx_add(col, int64_t{2})
        );
      } else {
        return xaf_emit_close_acc(
          xaf_emit_lines_acc(
            src,
            args,
            al_fx_add(col, int64_t{2}),
            al_cons("\n", xaf_push(hd_s, al_cons("(", acc)))
          ),
          trail,
          al_fx_add(col, int64_t{2})
        );
      }
    } else {
      return xaf_emit_list_tagged_acc(src, nd, hd_nd, hn, args, trail, col, acc);
    }
  }
}

/// Stream a CST node onto `acc`: verbatim-reindent unmodified spans and lay out rewritten forms in O(output_size).
// local
[[nodiscard]] AlVal xaf_emit_node_acc(auto src, auto nd, auto col, auto acc) {
  const auto st = xaf_node_start(nd);
  if (st >= int64_t{0}) {
    return xaf_push(
      xaf_reindent_span(src, st, xaf_node_end(nd), xaf_node_col(nd), col),
      al_narrow<XafStrlist>(acc)
    );
  } else {
    const auto k = al_at_c<0>(nd);
    if (al_eq(k, al_sym("atom"))) {
      return xaf_push(al_at_c<1>(nd), al_narrow<XafStrlist>(acc));
    } else if (al_eq(k, al_sym("quote"))) {
      const auto qi = al_at_c<2>(nd);
      const auto qtr = xaf_strip_blank_triv(xaf_item_triv(qi), nullptr);
      if (al_is_null(qtr)) {
        return xaf_emit_item_body_acc(
          src,
          qi,
          al_fx_add(col, al_len(al_at_c<1>(nd))),
          xaf_push(al_at_c<1>(nd), al_narrow<XafStrlist>(acc))
        );
      } else {
        return xaf_emit_item_body_acc(
          src,
          qi,
          col,
          xaf_push(
            xaf_spaces(col),
            xaf_emit_triv_acc(
              qtr,
              col,
              al_cons("\n", xaf_push(al_at_c<1>(nd), al_narrow<XafStrlist>(acc)))
            )
          )
        );
      }
    } else if (al_eq(k, al_sym("dot"))) {
      return xaf_emit_dot_node_acc(src, nd, col, acc);
    } else if (al_eq(k, al_sym("vec"))) {
      const auto items = al_at_c<1>(nd);
      const auto trail = al_at_c<2>(nd);
      if (al_is_null(items)) {
        return xaf_emit_close_acc(al_cons("#(", acc), trail, al_fx_add(col, int64_t{2}));
      } else {
        const auto inl = al_if(al_is_null(trail), [&]() { return xaf_try_emit_inline_args(src, items, al_fx_add(col, int64_t{2}), int64_t{78}, nullptr); }, [&]() { return nullptr; });
        if ((!al_is_null(inl)) && ((col + int64_t{2} + al_len(inl)) <= int64_t{78})) {
          return al_cons(")", xaf_push(al_sub(inl, int64_t{1}, al_len(inl)), al_cons("#(", acc)));
        } else {
          return xaf_emit_close_acc(
            xaf_emit_lines_acc(src, items, al_fx_add(col, int64_t{2}), al_cons("#(\n", acc)),
            trail,
            al_fx_add(col, int64_t{2})
          );
        }
      }
    } else if (al_eq(k, al_sym("list"))) {
      return xaf_emit_list_node_acc(src, nd, col, acc);
    } else {
      return acc;
    }
  }
}

/// Pretty-print a CST node: verbatim-reindent unmodified spans and lay out rewritten forms cleanly.
[[nodiscard]] AlVal xaf_emit_node(auto src, auto nd, auto col) {
  return al_bytes_concat(al_reverse(xaf_emit_node_acc(src, nd, col, nullptr)));
}

/// Render top-level CST items directly onto reversed fragment list `acc` for a single final `bytes-concat`.
[[nodiscard]] AlVal xaf_emit_top_loop(auto src, auto items, auto acc) {
  if (al_is_null(items)) {
    return acc;
  } else {
    const auto it = al_head(items);
    const auto acc1 = xaf_emit_triv_acc(xaf_item_triv(it), int64_t{0}, acc);
    const auto acc2 = xaf_emit_item_body_acc(src, it, int64_t{0}, acc1);
    return xaf_emit_top_loop(src, al_tail(items), al_cons("\n", acc2));
  }
}

/// Join formatted fragments once before checking the output against the compiler reader.
[[nodiscard]] AlVal xaf_emit_checked(std::string src, std::string sb_pfx, auto items, auto trail) {
  const auto gitems = xaf_guard_lead_shebang(sb_pfx, items);
  const auto body = xaf_emit_top_loop(src, gitems, al_list(sb_pfx));
  const auto tail_s = xaf_emit_triv(trail, int64_t{0}, nullptr);
  return xaf_checked_out(sb_pfx, al_bytes_concat(al_reverse(al_cons(tail_s, body))));
}

/// The compiler's own reader (pure builtin try-parse-lisp) is the oracle for what is valid source. Run it inside
/// an arena and drop the parsed AST immediately on ok so large files never pin tens of MB on the GC heap.
[[nodiscard]] XafParseres xaf_ref_parse(std::string src) {
  // with-arena
  const auto r = al_try_parse_lisp(src);
  if (al_eq(al_at_c<0>(r), al_sym("ok"))) {
    return al_cons(true, nullptr);
  } else {
    return al_cons(nullptr, al_at_c<1>(r));
  }
}

/// Bar-quote a bare atom (escaping '|' and '\') so a leading `#!` symbol cannot become a byte-0 shebang.
[[nodiscard]] std::string xaf_bar_escape_atom(std::string s, int64_t i, int64_t n, XafStrlist acc) {
  if (i >= n) {
    return al_bytes_concat(al_reverse(al_cons("|", acc)));
  } else {
    const auto c = al_at(s, i);
    if (c == int64_t{124}) {
      return xaf_bar_escape_atom(s, al_fx_add(i, int64_t{1}), n, al_cons("\\|", acc));
    } else if (c == int64_t{92}) {
      return xaf_bar_escape_atom(s, al_fx_add(i, int64_t{1}), n, al_cons("\\\\", acc));
    } else {
      return xaf_bar_escape_atom(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        al_cons(al_sub(s, i, al_fx_add(i, int64_t{1})), acc)
      );
    }
  }
}

/// Guard the first top-level item against starting at byte offset 0 with `#!` when the input had no shebang.
[[nodiscard]] AlVal xaf_guard_lead_shebang(std::string sb_pfx, auto items) {
  if ((al_len(sb_pfx) > int64_t{0}) || al_is_null(items)) {
    return items;
  } else {
    const auto it = al_head(items);
    const auto nd = xaf_item_node(it);
    if (al_is_null(xaf_item_triv(it)) &&
      al_eq(al_at_c<0>(nd), al_sym("atom")) &&
      al_truthy([&]() -> AlVal {
        const auto raw = al_at_c<1>(nd);
        return ((al_len(raw) >= int64_t{2}) &&
          (al_at_c<0>(raw) == int64_t{35}) &&
          (al_at_c<1>(raw) == int64_t{33}));
      }())) {
      const auto raw = al_at_c<1>(nd);
      const auto qraw = xaf_bar_escape_atom(raw, int64_t{0}, al_len(raw), al_list("|"));
      const auto nnd = std::vector<AlVal>{
        al_sym("atom"),
        qraw,
        al_at_c<2>(nd),
        int64_t{-1},
        int64_t{-1},
        int64_t{0},
        true,
      };
      return al_cons(xaf_mk_item(nullptr, nnd, xaf_item_eol(it)), al_tail(items));
    } else {
      return items;
    }
  }
}

/// Advance past ASCII whitespace and `;`-to-newline comments during zero-CST raw prescanning.
// local
[[nodiscard]] int64_t xaf_raw_skip_ws(std::string src, int64_t i, int64_t n) {
  const auto p = al_bytes_skip_ws(src, i);
  if (p >= n) {
    return n;
  } else if (al_at(src, p) == int64_t{59}) {
    const auto nl = al_bytes_find_byte(src, al_fx_add(p, int64_t{1}), int64_t{10});
    if (nl < int64_t{0}) {
      return n;
    } else {
      return xaf_raw_skip_ws(src, al_fx_add(nl, int64_t{1}), n);
    }
  } else {
    return p;
  }
}

/// Skip a balanced S-expression starting with `depth >= 1`, returning `(values 'fb p)` early if it passes `limit`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_raw_skip_balanced_lim(std::string src, int64_t i, int64_t n, int64_t limit, int64_t depth) {
  if (i >= n) {
    return std::make_tuple(nullptr, n);
  } else {
    const auto c0 = al_at(src, i);
    const auto p = [&]() -> AlVal {
      if ((c0 == int64_t{41}) || (c0 == int64_t{40})) {
        return i;
      } else if (c0 == int64_t{32}) {
        const auto j = al_fx_add(i, int64_t{1});
        if ((j < n) &&
          al_truthy([&]() -> AlVal {
            const auto c1 = al_at(src, j);
            return ((c1 > int64_t{32}) && (!(c1 == int64_t{59})));
          }())) {
          return j;
        } else {
          return xaf_raw_skip_ws(src, j, n);
        }
      } else if ((c0 > int64_t{32}) && (!(c0 == int64_t{59}))) {
        return i;
      } else {
        return xaf_raw_skip_ws(src, i, n);
      }
    }();
    if (p >= n) {
      return std::make_tuple(nullptr, n);
    } else if (p > limit) {
      return std::make_tuple(al_sym("fb"), p);
    } else {
      const auto c = al_at(src, p);
      if (c == int64_t{41}) {
        if (depth <= int64_t{1}) {
          return std::make_tuple(true, al_fx_add(p, int64_t{1}));
        } else {
          return xaf_raw_skip_balanced_lim(
            src,
            al_fx_add(p, int64_t{1}),
            n,
            limit,
            al_fx_sub(depth, int64_t{1})
          );
        }
      } else if (c == int64_t{40}) {
        return xaf_raw_skip_balanced_lim(
          src,
          al_fx_add(p, int64_t{1}),
          n,
          limit,
          al_fx_add(depth, int64_t{1})
        );
      } else if ((c == int64_t{35}) &&
        (al_fx_add(p, int64_t{1}) < n) &&
        (al_at(src, al_fx_add(p, int64_t{1})) == int64_t{40})) {
        return xaf_raw_skip_balanced_lim(
          src,
          al_fx_add(p, int64_t{2}),
          n,
          limit,
          al_fx_add(depth, int64_t{1})
        );
      } else if ((c == int64_t{34}) || (c == int64_t{124})) {
        const auto [ok, end_pos, _ls] = xaf_skip_lit_loop(src, al_fx_add(p, int64_t{1}), n, c, int64_t{-1});
        if (al_is_null(ok)) {
          return std::make_tuple(nullptr, n);
        } else {
          return xaf_raw_skip_balanced_lim(src, end_pos, n, limit, depth);
        }
      } else if ((c == int64_t{39}) || (c == int64_t{96})) {
        return xaf_raw_skip_balanced_lim(src, al_fx_add(p, int64_t{1}), n, limit, depth);
      } else if (c == int64_t{44}) {
        const auto step = (((al_fx_add(p, int64_t{1}) < n) && (al_at(src, al_fx_add(p, int64_t{1})) == int64_t{64})) ? int64_t{2} : int64_t{1});
        return xaf_raw_skip_balanced_lim(src, al_fx_add(p, step), n, limit, depth);
      } else {
        const auto end = al_bytes_scan_atom(src, p);
        return xaf_raw_skip_balanced_lim(
          src,
          al_if((end <= p), [&]() { return al_fx_add(p, int64_t{1}); }, [&]() { return end; }),
          n,
          limit,
          depth
        );
      }
    }
  }
}

/// Skip a balanced S-expression starting with `depth >= 1` after `(` or `#(`, returning `(values ok next-pos)` without CST allocation.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_raw_skip_balanced(std::string src, int64_t i, int64_t n, int64_t depth) {
  if (i >= n) {
    return std::make_tuple(nullptr, n);
  } else {
    const auto c0 = al_at(src, i);
    const auto p = [&]() -> AlVal {
      if ((c0 == int64_t{41}) || (c0 == int64_t{40})) {
        return i;
      } else if (c0 == int64_t{32}) {
        const auto j = al_fx_add(i, int64_t{1});
        if ((j < n) &&
          al_truthy([&]() -> AlVal {
            const auto c1 = al_at(src, j);
            return ((c1 > int64_t{32}) && (!(c1 == int64_t{59})));
          }())) {
          return j;
        } else {
          return xaf_raw_skip_ws(src, j, n);
        }
      } else if ((c0 > int64_t{32}) && (!(c0 == int64_t{59}))) {
        return i;
      } else {
        return xaf_raw_skip_ws(src, i, n);
      }
    }();
    if (p >= n) {
      return std::make_tuple(nullptr, n);
    } else {
      const auto c = al_at(src, p);
      if (c == int64_t{41}) {
        if (depth <= int64_t{1}) {
          return std::make_tuple(true, al_fx_add(p, int64_t{1}));
        } else {
          return xaf_raw_skip_balanced(src, al_fx_add(p, int64_t{1}), n, al_fx_sub(depth, int64_t{1}));
        }
      } else if (c == int64_t{40}) {
        return xaf_raw_skip_balanced(src, al_fx_add(p, int64_t{1}), n, al_fx_add(depth, int64_t{1}));
      } else if ((c == int64_t{35}) &&
        (al_fx_add(p, int64_t{1}) < n) &&
        (al_at(src, al_fx_add(p, int64_t{1})) == int64_t{40})) {
        return xaf_raw_skip_balanced(src, al_fx_add(p, int64_t{2}), n, al_fx_add(depth, int64_t{1}));
      } else if ((c == int64_t{34}) || (c == int64_t{124})) {
        const auto [ok, end_pos, _ls] = xaf_skip_lit_loop(src, al_fx_add(p, int64_t{1}), n, c, int64_t{-1});
        if (al_is_null(ok)) {
          return std::make_tuple(nullptr, n);
        } else {
          return xaf_raw_skip_balanced(src, end_pos, n, depth);
        }
      } else if ((c == int64_t{39}) || (c == int64_t{96})) {
        return xaf_raw_skip_balanced(src, al_fx_add(p, int64_t{1}), n, depth);
      } else if (c == int64_t{44}) {
        const auto step = (((al_fx_add(p, int64_t{1}) < n) && (al_at(src, al_fx_add(p, int64_t{1})) == int64_t{64})) ? int64_t{2} : int64_t{1});
        return xaf_raw_skip_balanced(src, al_fx_add(p, step), n, depth);
      } else {
        const auto end = al_bytes_scan_atom(src, p);
        return xaf_raw_skip_balanced(
          src,
          al_if((end <= p), [&]() { return al_fx_add(p, int64_t{1}); }, [&]() { return end; }),
          n,
          depth
        );
      }
    }
  }
}

/// Skip one single raw datum (used for quoted forms that `xaf-items-have-uq-or-imp-loop` does not descend into).
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_raw_skip_datum(std::string src, int64_t i, int64_t n) {
  const auto p = xaf_raw_skip_ws(src, i, n);
  if (p >= n) {
    return std::make_tuple(nullptr, n);
  } else {
    const auto c = al_at(src, p);
    if (c == int64_t{41}) {
      return std::make_tuple(nullptr, p);
    } else if (c == int64_t{40}) {
      return xaf_raw_skip_balanced(src, al_fx_add(p, int64_t{1}), n, int64_t{1});
    } else if ((c == int64_t{35}) &&
      (al_fx_add(p, int64_t{1}) < n) &&
      (al_at(src, al_fx_add(p, int64_t{1})) == int64_t{40})) {
      return xaf_raw_skip_balanced(src, al_fx_add(p, int64_t{2}), n, int64_t{1});
    } else if ((c == int64_t{34}) || (c == int64_t{124})) {
      const auto [ok, end_pos, _ls] = xaf_skip_lit_loop(src, al_fx_add(p, int64_t{1}), n, c, int64_t{-1});
      if (al_is_null(ok)) {
        return std::make_tuple(nullptr, n);
      } else {
        return std::make_tuple(true, end_pos);
      }
    } else if ((c == int64_t{39}) || (c == int64_t{96})) {
      return xaf_raw_skip_datum(src, al_fx_add(p, int64_t{1}), n);
    } else if (c == int64_t{44}) {
      const auto step = (((al_fx_add(p, int64_t{1}) < n) && (al_at(src, al_fx_add(p, int64_t{1})) == int64_t{64})) ? int64_t{2} : int64_t{1});
      return xaf_raw_skip_datum(src, al_fx_add(p, step), n);
    } else {
      const auto end = al_bytes_scan_atom(src, p);
      return std::make_tuple(true, al_if((end <= p), [&]() { return al_fx_add(p, int64_t{1}); }, [&]() { return end; }));
    }
  }
}

/// Scan a balanced list body (`depth >= 1`) without building CST nodes, tracking whether any unquoted `(import ...)` or non-cap `!Type` appears.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xaf_scan_uq_and_skip(std::string src, int64_t i, int64_t n, int64_t depth, bool at_head, bool has_uq) {
  const auto p = xaf_raw_skip_ws(src, i, n);
  if (p >= n) {
    return std::make_tuple(nullptr, n, has_uq);
  } else {
    const auto c = al_at(src, p);
    if (c == int64_t{41}) {
      if (depth <= int64_t{1}) {
        return std::make_tuple(true, al_fx_add(p, int64_t{1}), has_uq);
      } else {
        return xaf_scan_uq_and_skip(
          src,
          al_fx_add(p, int64_t{1}),
          n,
          al_fx_sub(depth, int64_t{1}),
          false,
          has_uq
        );
      }
    } else if (c == int64_t{40}) {
      if (has_uq) {
        const auto [ok, end] = xaf_raw_skip_balanced(src, al_fx_add(p, int64_t{1}), n, al_fx_add(depth, int64_t{1}));
        return std::make_tuple(ok, end, true);
      } else {
        return xaf_scan_uq_and_skip(
          src,
          al_fx_add(p, int64_t{1}),
          n,
          al_fx_add(depth, int64_t{1}),
          true,
          false
        );
      }
    } else if ((c == int64_t{35}) &&
      (al_fx_add(p, int64_t{1}) < n) &&
      (al_at(src, al_fx_add(p, int64_t{1})) == int64_t{40})) {
      const auto [ok, end] = xaf_raw_skip_balanced(src, al_fx_add(p, int64_t{2}), n, int64_t{1});
      if (al_is_null(ok)) {
        return std::make_tuple(nullptr, n, has_uq);
      } else {
        return xaf_scan_uq_and_skip(src, end, n, depth, false, has_uq);
      }
    } else if ((c == int64_t{39}) || (c == int64_t{96}) || (c == int64_t{44})) {
      const auto step = [&]() -> AlVal {
        if ((c == int64_t{44}) &&
          (al_fx_add(p, int64_t{1}) < n) &&
          (al_at(src, al_fx_add(p, int64_t{1})) == int64_t{64})) {
          return int64_t{2};
        } else {
          return int64_t{1};
        }
      }();
      const auto [ok, end] = xaf_raw_skip_datum(src, al_fx_add(p, step), n);
      if (al_is_null(ok)) {
        return std::make_tuple(nullptr, n, has_uq);
      } else {
        return xaf_scan_uq_and_skip(src, end, n, depth, false, has_uq);
      }
    } else if (c == int64_t{34}) {
      const auto [ok, end, _ls] = xaf_skip_lit_loop(src, al_fx_add(p, int64_t{1}), n, int64_t{34}, int64_t{-1});
      if (al_is_null(ok)) {
        return std::make_tuple(nullptr, n, has_uq);
      } else {
        return xaf_scan_uq_and_skip(src, end, n, depth, false, has_uq);
      }
    } else if (c == int64_t{124}) {
      const auto [ok, end, _ls] = xaf_skip_lit_loop(src, al_fx_add(p, int64_t{1}), n, int64_t{124}, int64_t{-1});
      if (al_is_null(ok)) {
        return std::make_tuple(nullptr, n, has_uq);
      } else {
        const auto nuq = [&]() -> AlVal {
          if (has_uq) {
            return true;
          } else {
            const auto low = xaf_bar_low(al_sub(src, p, end));
            return al_or(
              al_and(at_head, [&]() -> AlVal { return al_equal(low, "import"); }),
              [&]() -> AlVal {
                return ((al_len(low) > int64_t{1}) &&
                  (al_at_c<0>(low) == int64_t{33}) &&
                  (!al_truthy(xaf_cap_sym_p(low))));
              }
            );
          }
        }();
        if (al_truthy(nuq)) {
          const auto [ok2, end2] = xaf_raw_skip_balanced(src, end, n, depth);
          return std::make_tuple(ok2, end2, true);
        } else {
          return xaf_scan_uq_and_skip(src, end, n, depth, false, false);
        }
      }
    } else {
      const auto end = al_bytes_scan_atom(src, p);
      const auto nuq = [&]() -> AlVal {
        if (has_uq) {
          return true;
        } else if ((c == int64_t{33}) && (al_fx_sub(end, p) > int64_t{1})) {
          return (!(al_truthy(xaf_cap_sym_p(al_string_downcase(al_sub(src, p, end))))));
        } else if (at_head &&
          (al_fx_sub(end, p) == int64_t{6}) &&
          ((c == int64_t{105}) || (c == int64_t{73}))) {
          return al_equal(al_string_downcase(al_sub(src, p, end)), "import");
        } else {
          return nullptr;
        }
      }();
      if (al_truthy(nuq)) {
        const auto [ok2, end2] = xaf_raw_skip_balanced(src, end, n, depth);
        return std::make_tuple(ok2, end2, true);
      } else {
        return xaf_scan_uq_and_skip(src, end, n, depth, false, false);
      }
    }
  }
}

/// Extract the lowercased function name (second token or `(name ...)` head) from a raw `(def* ...)` header.
// local
[[nodiscard]] AlVal xaf_raw_peek_defun_name(std::string src, int64_t i, int64_t n) {
  const auto p0 = xaf_raw_skip_ws(src, i, n);
  if (p0 >= n) {
    return nullptr;
  } else {
    const auto c0 = al_at(src, p0);
    const auto p = al_if((c0 == int64_t{40}), [&]() { return xaf_raw_skip_ws(src, al_fx_add(p0, int64_t{1}), n); }, [&]() { return p0; });
    if (p >= n) {
      return nullptr;
    } else {
      const auto c = al_at(src, p);
      if ((c == int64_t{40}) ||
        (c == int64_t{41}) ||
        (c == int64_t{34}) ||
        (c == int64_t{39}) ||
        (c == int64_t{96}) ||
        (c == int64_t{44})) {
        return nullptr;
      } else if (c == int64_t{124}) {
        const auto [ok, end, _ls] = xaf_skip_lit_loop(src, al_fx_add(p, int64_t{1}), n, int64_t{124}, int64_t{-1});
        if (al_truthy(ok)) {
          return xaf_bar_low(al_sub(src, p, end));
        } else {
          return nullptr;
        }
      } else {
        const auto end = al_bytes_scan_atom(src, p);
        const auto raw = al_sub(src, p, end);
        if ((c <= int64_t{57}) &&
          ((c >= int64_t{48}) || (c == int64_t{45}) || (c == int64_t{43})) &&
          al_truthy(xaf_atom_is_num_p(raw))) {
          return nullptr;
        } else {
          return al_string_downcase(raw);
        }
      }
    }
  }
}

/// Confirm a raw `has-uq` hit on one top-level form at offset `p` via exact CST `xaf-items-have-uq-or-imp-loop` inside an arena.
// local
[[nodiscard]] AlSym xaf_stream_confirm_uq(std::string src, int64_t p, int64_t n) {
  // with-arena
  const auto [st, it, _end, _ls] = xaf_parse_one_loop(src, p, n, int64_t{0}, nullptr, nullptr, nullptr);
  if (!(al_eq(st, al_sym("ok")))) {
    return al_sym("err");
  } else if (al_truthy(xaf_items_have_uq_or_imp_loop(al_list(it), nullptr))) {
    return al_sym("yes");
  } else {
    return al_sym("no");
  }
}

/// Preserve declarations for scope analysis instead of skipping them as raw data.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xaf_prescan_decl(std::string src, int64_t pos, int64_t n, std::vector<std::vector<AlVal>> decls, AlMap ldefs, bool has_uq) {
  const auto [st, item, end, _ls] = xaf_parse_one_loop(src, pos, n, int64_t{0}, nullptr, nullptr, nullptr);
  if (al_eq(st, al_sym("ok"))) {
    return xaf_stream_prescan(src, end, n, al_cons(item, decls), ldefs, has_uq);
  } else {
    return std::make_tuple(al_sym("err"), nullptr, ldefs, has_uq);
  }
}

/// Skip a non-declaration list, confirming the first suspected unique type or import against exact CST syntax.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xaf_prescan_list_body(std::string src, int64_t start, int64_t body, int64_t n, std::vector<std::vector<AlVal>> decls, AlMap ldefs, bool has_uq, bool scan_uq) {
  if (scan_uq) {
    const auto [ok, end] = xaf_raw_skip_balanced(src, body, n, int64_t{1});
    if (al_is_null(ok)) {
      return std::make_tuple(al_sym("err"), nullptr, ldefs, has_uq);
    } else if (!has_uq) {
      const auto cf = xaf_stream_confirm_uq(src, start, n);
      if (al_eq(cf, al_sym("err"))) {
        return std::make_tuple(al_sym("err"), nullptr, ldefs, has_uq);
      } else {
        return xaf_stream_prescan(src, end, n, decls, ldefs, al_eq(cf, al_sym("yes")));
      }
    } else {
      return xaf_stream_prescan(src, end, n, decls, ldefs, true);
    }
  } else {
    const auto [ok, end, found_uq] = xaf_scan_uq_and_skip(src, body, n, int64_t{1}, false, false);
    if (al_is_null(ok)) {
      return std::make_tuple(al_sym("err"), nullptr, ldefs, has_uq);
    } else if ((!has_uq) && al_truthy(found_uq)) {
      const auto cf = xaf_stream_confirm_uq(src, start, n);
      if (al_eq(cf, al_sym("err"))) {
        return std::make_tuple(al_sym("err"), nullptr, ldefs, has_uq);
      } else {
        return xaf_stream_prescan(src, end, n, decls, ldefs, al_eq(cf, al_sym("yes")));
      }
    } else {
      return xaf_stream_prescan(src, end, n, decls, ldefs, has_uq);
    }
  }
}

/// Pass 1 of streaming formatter: scan top-level forms collecting declaration CST items, local def names, and `!Type`/`import` presence.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xaf_stream_prescan(std::string src, int64_t i, int64_t n, std::vector<std::vector<AlVal>> decls, AlMap ldefs, bool has_uq) {
  const auto p = xaf_raw_skip_ws(src, i, n);
  if (p >= n) {
    return std::make_tuple(al_sym("ok"), al_reverse(decls), ldefs, has_uq);
  } else {
    const auto c = al_at(src, p);
    if (c == int64_t{41}) {
      return std::make_tuple(al_sym("err"), nullptr, ldefs, has_uq);
    } else if ((c == int64_t{39}) || (c == int64_t{96}) || (c == int64_t{44})) {
      const auto step = [&]() -> AlVal {
        if ((c == int64_t{44}) &&
          (al_fx_add(p, int64_t{1}) < n) &&
          (al_at(src, al_fx_add(p, int64_t{1})) == int64_t{64})) {
          return int64_t{2};
        } else {
          return int64_t{1};
        }
      }();
      const auto [ok, end] = xaf_raw_skip_datum(src, al_fx_add(p, step), n);
      if (al_is_null(ok)) {
        return std::make_tuple(al_sym("err"), nullptr, ldefs, has_uq);
      } else {
        return xaf_stream_prescan(src, end, n, decls, ldefs, has_uq);
      }
    } else if ((c == int64_t{35}) &&
      (al_fx_add(p, int64_t{1}) < n) &&
      (al_at(src, al_fx_add(p, int64_t{1})) == int64_t{40})) {
      const auto [ok, end] = xaf_raw_skip_balanced(src, al_fx_add(p, int64_t{2}), n, int64_t{1});
      if (al_is_null(ok)) {
        return std::make_tuple(al_sym("err"), nullptr, ldefs, has_uq);
      } else {
        return xaf_stream_prescan(src, end, n, decls, ldefs, has_uq);
      }
    } else if (c == int64_t{34}) {
      const auto [ok, end, _ls] = xaf_skip_lit_loop(src, al_fx_add(p, int64_t{1}), n, int64_t{34}, int64_t{-1});
      if (al_is_null(ok)) {
        return std::make_tuple(al_sym("err"), nullptr, ldefs, has_uq);
      } else {
        return xaf_stream_prescan(src, end, n, decls, ldefs, has_uq);
      }
    } else if (c == int64_t{124}) {
      const auto [ok, end, _ls] = xaf_skip_lit_loop(src, al_fx_add(p, int64_t{1}), n, int64_t{124}, int64_t{-1});
      if (al_is_null(ok)) {
        return std::make_tuple(al_sym("err"), nullptr, ldefs, has_uq);
      } else {
        const auto nuq = al_or(
          has_uq,
          [&]() -> AlVal {
            return [&]() -> AlVal {
              const auto low = xaf_bar_low(al_sub(src, p, end));
              return ((al_len(low) > int64_t{1}) &&
                (al_at_c<0>(low) == int64_t{33}) &&
                (!al_truthy(xaf_cap_sym_p(low))));
            }();
          }
        );
        return xaf_stream_prescan(src, end, n, decls, ldefs, al_truthy(nuq));
      }
    } else if (c == int64_t{40}) {
      const auto hp = xaf_raw_skip_ws(src, al_fx_add(p, int64_t{1}), n);
      if (hp >= n) {
        return std::make_tuple(al_sym("err"), nullptr, ldefs, has_uq);
      } else {
        const auto hc = al_at(src, hp);
        if (hc == int64_t{41}) {
          return xaf_stream_prescan(src, al_fx_add(hp, int64_t{1}), n, decls, ldefs, has_uq);
        } else if (hc == int64_t{124}) {
          return xaf_prescan_decl(src, p, n, decls, ldefs, has_uq);
        } else if ((hc == int64_t{40}) ||
          (hc == int64_t{34}) ||
          (hc == int64_t{39}) ||
          (hc == int64_t{96}) ||
          (hc == int64_t{44}) ||
          ((hc == int64_t{35}) &&
            (al_fx_add(hp, int64_t{1}) < n) &&
            (al_at(src, al_fx_add(hp, int64_t{1})) == int64_t{40}))) {
          return xaf_prescan_list_body(src, p, hp, n, decls, ldefs, has_uq, has_uq);
        } else {
          const auto hend = al_bytes_scan_atom(src, hp);
          const auto hlen = al_fx_sub(hend, hp);
          const auto hn = al_string_downcase(al_sub(src, hp, hend));
          if (al_equal(hn, "module")) {
            const auto [ok, end] = xaf_raw_skip_balanced_lim(src, hend, n, al_fx_add(p, al_shr(n, int64_t{2})), int64_t{1});
            if (al_is_null(ok)) {
              return std::make_tuple(al_sym("err"), nullptr, ldefs, has_uq);
            } else if (al_eq(ok, al_sym("fb")) || (al_fx_mul(al_fx_sub(end, p), int64_t{4}) > n)) {
              return std::make_tuple(al_sym("fallback"), nullptr, ldefs, has_uq);
            } else {
              return xaf_prescan_decl(src, p, n, decls, ldefs, has_uq);
            }
          } else if (al_equal(hn, "defmacro") ||
            al_equal(hn, "import") ||
            al_equal(hn, "type") ||
            al_equal(hn, "struct") ||
            al_equal(hn, "defstruct") ||
            al_equal(hn, "data") ||
            al_equal(hn, "newtype") ||
            al_equal(hn, "trait") ||
            al_equal(hn, "impl")) {
            return xaf_prescan_decl(src, p, n, decls, ldefs, has_uq);
          } else if (al_truthy(xaf_defun_head_p(hn))) {
            const auto hp2 = xaf_raw_skip_ws(src, hend, n);
            const auto poly_hdr = ((hp2 < n) && (al_at(src, hp2) == int64_t{40}));
            const auto fn = xaf_raw_peek_defun_name(src, hend, n);
            const auto ldefs2 = al_if(al_is_null(fn), [&]() { return ldefs; }, [&]() { return al_put(ldefs, fn, true); });
            if (al_truthy(poly_hdr)) {
              return xaf_prescan_decl(src, p, n, decls, ldefs2, has_uq);
            } else {
              return xaf_prescan_list_body(src, p, hend, n, decls, ldefs2, has_uq, has_uq);
            }
          } else {
            const auto nuq0 = al_or(
              has_uq,
              [&]() -> AlVal {
                return ((hc == int64_t{33}) && (hlen > int64_t{1}) && (!al_truthy(xaf_cap_sym_p(hn))));
              }
            );
            return xaf_prescan_list_body(src, p, hend, n, decls, ldefs, has_uq, al_truthy(nuq0));
          }
        }
      }
    } else {
      const auto end = al_bytes_scan_atom(src, p);
      const auto nuq = al_or(
        has_uq,
        [&]() -> AlVal {
          return ((c == int64_t{33}) &&
            (al_fx_sub(end, p) > int64_t{1}) &&
            (!(al_truthy(xaf_cap_sym_p(al_string_downcase(al_sub(src, p, end)))))));
        }
      );
      return xaf_stream_prescan(src, end, n, decls, ldefs, al_truthy(nuq));
    }
  }
}

/// Pass 2 of streaming formatter: parse, check structural indentation (when `chk-ind`), and check flattening one top-level form at a time inside its own arena.
// local
[[nodiscard]] AlSym xaf_stream_check_loop(std::string src, int64_t pos, int64_t n, int64_t ls, AlMap b0, std::vector<AlVal> flags, bool chk_ind) {
  const auto step = [&]() -> AlVal {
    // with-arena
    const auto [st, it, next_pos, next_ls] = xaf_parse_one_loop(src, pos, n, ls, nullptr, nullptr, nullptr);
    if (al_eq(st, al_sym("eof"))) {
      if (chk_ind && (!(al_list_empty(xaf_ind_gap_edits(src, pos, n, int64_t{0}, int64_t{0}, {}))))) {
        return std::vector<AlVal>{al_sym("changed"), next_pos, next_ls};
      } else {
        return std::vector<AlVal>{al_sym("eof"), next_pos, next_ls};
      }
    } else if (al_eq(st, al_sym("err"))) {
      return std::vector<AlVal>{al_sym("err"), int64_t{0}, int64_t{0}};
    } else {
      const auto nd = xaf_item_node(it);
      if (chk_ind &&
        ((!(al_list_empty(xaf_ind_gap_edits(src, pos, xaf_node_start(nd), int64_t{0}, int64_t{0}, {})))) ||
          (!(al_list_empty(xaf_ind_top_edits(src, nd)))))) {
        return std::vector<AlVal>{al_sym("changed"), next_pos, next_ls};
      } else if (al_truthy(xaf_node_depth_gt_p(nd, int64_t{2048}))) {
        return std::vector<AlVal>{al_sym("ok"), next_pos, next_ls};
      } else if (al_equal(xaf_list_head_low(nd), "type")) {
        const auto [chg, _nd2] = xaf_xform_type_decl_node(nd, b0, flags);
        return std::vector<AlVal>{
          (al_truthy(chg) ? al_sym("changed") : al_sym("ok")),
          next_pos,
          next_ls,
        };
      } else {
        const auto [chg, _nd2] = xaf_xform_node(nd, b0, flags);
        return std::vector<AlVal>{
          (al_truthy(chg) ? al_sym("changed") : al_sym("ok")),
          next_pos,
          next_ls,
        };
      }
    }
  }();
  const auto st = al_at_c<0>(step);
  if (al_eq(st, al_sym("ok"))) {
    return xaf_stream_check_loop(src, al_at_c<1>(step), n, al_at_c<2>(step), b0, flags, chk_ind);
  } else if (al_eq(st, al_sym("eof"))) {
    return al_sym("clean");
  } else if (al_eq(st, al_sym("changed"))) {
    return al_sym("changed");
  } else {
    return al_sym("err");
  }
}

/// Format already-parsed CST items (building scope tables, transforming, emitting, and checking rewritten output).
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xaf_format_parsed(std::string src, std::vector<AlVal> flags, auto items, auto trail) {
  const auto sb_pfx = al_sub(src, int64_t{0}, xaf_shebang_end(src));
  const auto has_uq = xaf_items_have_uq_or_imp_loop(items, nullptr);
  const auto init_b0 = al_put(AlMap{}, "__xaf_src__", src);
  const auto init_b = al_if(al_truthy(has_uq), [&]() { return al_put(init_b0, "__xaf_uq_file__", true); }, [&]() { return init_b0; });
  const auto [b0, mmods, mexports] = xaf_collect_macros_with_mods(items, init_b);
  if (al_truthy(al_vec_get_or(flags, int64_t{4}, nullptr))) {
    const auto fctx0 = xaf_build_fold_ctx_init(items, nullptr, nullptr);
    const auto aconf = xaf_collect_alias_conflicts(items, mmods, AlMap{});
    const auto tim = xaf_collect_trait_impl_defs(items, AlMap{});
    const auto b0t = al_if((al_len(tim) == int64_t{0}), [&]() { return b0; }, [&]() { return al_put(b0, "__xaf_tim_defs__", tim); });
    const auto b1 = al_put(al_put(al_put(al_put(b0t, "__xaf_mmods__", mmods), "__xaf_mexports__", mexports), "__xaf_file_topdefs__", al_at_c<2>(fctx0)), "__xaf_fold_ctx__", fctx0);
    const auto [chg, items2] = xaf_xform_scope_items(items, b1, flags, mmods, mexports, aconf, nullptr, nullptr);
    if (!al_truthy(chg)) {
      return std::make_tuple(true, nullptr, src);
    } else {
      return xaf_emit_checked(src, sb_pfx, items2, trail);
    }
  } else {
    const auto [chg, items2] = xaf_xform_decl_items(items, b0, flags, nullptr, nullptr);
    if (!al_truthy(chg)) {
      return std::make_tuple(true, nullptr, src);
    } else {
      return xaf_emit_checked(src, sb_pfx, items2, trail);
    }
  }
}

/// Re-run formatting up to `rem` times on rewritten output so any Wave-T12 type shifted past 88 cols
/// by an outer rewrite (such as `let` -> `let*`) wraps in the same call and guarantees fixed-point idempotence.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xaf_stabilize_out(std::string orig, std::string cur, std::vector<AlVal> flags, int64_t rem) {
  if ((rem <= int64_t{0}) || al_truthy(al_vec_get_or(flags, int64_t{5}, nullptr))) {
    return std::make_tuple(true, (!(al_equal(orig, cur))), cur);
  } else {
    const auto res = [&]() -> AlVal {
      // with-arena
      const auto [ok, items, trail] = xaf_parse_cst(cur);
      if (al_is_null(ok)) {
        return std::vector<AlVal>{al_sym("err"), items, nullptr};
      } else {
        const auto [fok, chg, out] = xaf_format_parsed(cur, flags, items, trail);
        return std::vector<AlVal>{fok, chg, out};
      }
    }();
    if (al_eq(al_at_c<0>(res), al_sym("err")) || al_is_null(al_at_c<0>(res))) {
      return std::make_tuple(nullptr, al_at_c<1>(res), nullptr);
    } else if (al_is_null(al_at_c<1>(res))) {
      return std::make_tuple(true, (!(al_equal(orig, cur))), cur);
    } else {
      return xaf_stabilize_out(orig, al_at_c<2>(res), flags, al_fx_sub(rem, int64_t{1}));
    }
  }
}

/// Run full-file CST formatting inside an arena, deferring `xaf-ref-parse` to syntax-error fallback and rewritten-output validation.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xaf_format_full(std::string src, std::vector<AlVal> flags) {
  const auto res = [&]() -> AlVal {
    // with-arena
    const auto [ok, items, trail] = xaf_parse_cst(src);
    if (al_is_null(ok)) {
      return std::vector<AlVal>{al_sym("parse-err"), items, nullptr};
    } else {
      const auto [fok, chg, out] = xaf_format_parsed(src, flags, items, trail);
      return std::vector<AlVal>{fok, chg, out};
    }
  }();
  if (al_eq(al_at_c<0>(res), al_sym("parse-err"))) {
    const auto ref = xaf_ref_parse(src);
    if (al_truthy(al_head(ref))) {
      return std::make_tuple(nullptr, al_cat("internal reader disagreement (parse-lisp accepts this source): ", al_at_c<1>(res)), nullptr);
    } else {
      return std::make_tuple(nullptr, al_tail(ref), nullptr);
    }
  } else if (al_truthy(al_at_c<0>(res)) && al_truthy(al_at_c<1>(res))) {
    return xaf_stabilize_out(src, al_at_c<2>(res), flags, int64_t{3});
  } else {
    return std::make_tuple(al_at_c<0>(res), al_at_c<1>(res), al_at_c<2>(res));
  }
}

/// Verify rewritten output still parses and preserves the exact byte-0 shebang prefix (fail closed).
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xaf_checked_out(std::string sb_pfx, std::string out) {
  const auto chk = xaf_ref_parse(out);
  const auto out_sb = al_sub(out, int64_t{0}, xaf_shebang_end(out));
  if (al_is_null(al_head(chk))) {
    return std::make_tuple(nullptr, al_cat("internal error: rewritten output does not parse: ", al_tail(chk)), nullptr);
  } else if (!(al_equal(out_sb, sb_pfx))) {
    return std::make_tuple(nullptr, "internal error: rewritten output altered byte-0 shebang prefix", nullptr);
  } else {
    return std::make_tuple(true, true, out);
  }
}

/// Leading horizontal whitespace bytes (space, tab, CR) that indentation replaces.
// local
[[nodiscard]] bool xaf_ind_hws_p(int64_t c) {
  return ((c == int64_t{32}) || (c == int64_t{9}) || (c == int64_t{13}));
}

/// True when only horizontal whitespace separates offset `pos` from the start of its line.
// local
[[nodiscard]] bool xaf_ind_lead_p(std::string src, int64_t pos) {
  if (pos <= int64_t{0}) {
    return true;
  } else if (al_at(src, al_fx_sub(pos, int64_t{1})) == int64_t{10}) {
    return true;
  } else if (xaf_ind_hws_p(al_at(src, al_fx_sub(pos, int64_t{1})))) {
    return xaf_ind_lead_p(src, al_fx_sub(pos, int64_t{1}));
  } else {
    return false;
  }
}

/// First offset in [i, end) that is not horizontal whitespace, or `end`.
// local
[[nodiscard]] int64_t xaf_ind_skip_hws(std::string src, int64_t i, int64_t end) {
  if ((i < end) && xaf_ind_hws_p(al_at(src, i))) {
    return xaf_ind_skip_hws(src, al_fx_add(i, int64_t{1}), end);
  } else {
    return i;
  }
}

/// Return column of `pos` when only horizontal whitespace precedes it on its line, or -1 otherwise.
// local
[[nodiscard]] int64_t xaf_ind_lead_col_loop(std::string src, int64_t i, int64_t pos) {
  if (i <= int64_t{0}) {
    return pos;
  } else if (al_at(src, al_fx_sub(i, int64_t{1})) == int64_t{10}) {
    return al_fx_sub(pos, i);
  } else if (xaf_ind_hws_p(al_at(src, al_fx_sub(i, int64_t{1})))) {
    return xaf_ind_lead_col_loop(src, al_fx_sub(i, int64_t{1}), pos);
  } else {
    return int64_t{-1};
  }
}

/// Shift spans for the line-leading `;` comments in the gap [i, end) between items: each moves to `target` unless the
/// shift `pd` of the enclosing span already puts it there. Uses bounded SIMD scan to skip comment-free gaps immediately.
// local
[[nodiscard]] std::vector<std::vector<AlVal>> xaf_ind_gap_edits(std::string src, int64_t i, int64_t end, int64_t target, int64_t pd, std::vector<std::vector<AlVal>> acc) {
  const auto p = bytes_find_byte_in(src, i, end, int64_t{59});
  if (p < int64_t{0}) {
    if (al_list_empty(acc)) {
      return {};
    } else {
      return al_reverse(acc);
    }
  } else {
    const auto nl = bytes_find_byte_in(src, p, end, int64_t{10});
    const auto eol = al_if((nl < int64_t{0}), [&]() { return end; }, [&]() { return nl; });
    const auto col = xaf_ind_lead_col_loop(src, p, p);
    const auto delta = al_fx_sub(target, col);
    const auto rec = ((col >= int64_t{0}) && (!(delta == pd)));
    return xaf_ind_gap_edits(
      src,
      eol,
      end,
      target,
      pd,
      al_if(al_truthy(rec), [&]() { return al_cons(std::vector<AlVal>{p, eol, delta}, acc); }, [&]() { return acc; })
    );
  }
}

/// Shift spans for the body items of a module (`mod-p`) or definition and the comments around them, in source order:
/// each line-leading item goes to `target` unless the enclosing shift `pd` already puts it there, and a module's
/// definitions recurse with their own shift. `prev` ends the preceding item; `close` is the closing paren.
// local
[[nodiscard]] std::vector<std::vector<AlVal>> xaf_ind_items_loop(std::string src, auto items, int64_t prev, int64_t close, int64_t target, int64_t pd, bool mod_p, std::vector<std::vector<AlVal>> acc) {
  if (al_is_null(items)) {
    return xaf_rev_append(acc, xaf_ind_gap_edits(src, prev, close, target, pd, {}));
  } else {
    const auto nd = xaf_item_node(al_head(items));
    const auto st = xaf_node_start(nd);
    const auto cm = xaf_ind_gap_edits(src, prev, st, target, pd, {});
    const auto lead = xaf_ind_lead_p(src, st);
    const auto delta = al_fx_sub(target, xaf_node_col(nd));
    const auto own = al_if((al_truthy(lead) && (!(delta == pd))), [&]() { return al_list(std::vector<AlVal>{st, xaf_node_end(nd), delta}); }, [&]() { return nullptr; });
    const auto inner = al_if((al_truthy(lead) && mod_p), [&]() { return xaf_ind_body_edits(src, nd, target, delta, false); }, [&]() { return nullptr; });
    return xaf_ind_items_loop(
      src,
      al_tail(items),
      xaf_node_end(nd),
      close,
      target,
      pd,
      mod_p,
      xaf_rev_append(xaf_append(own, inner), xaf_rev_append(cm, acc))
    );
  }
}

/// Shift spans for the body of a definition, or of a `(module ...)` when `top-p`, whose head now starts at column
/// `ncol` after its own lines moved by `pd`; any other form yields none.
// local
[[nodiscard]] std::vector<std::vector<AlVal>> xaf_ind_body_edits(std::string src, std::vector<AlVal> nd, int64_t ncol, int64_t pd, bool top_p) {
  const auto hn = xaf_list_head_low(nd);
  const auto items = al_if(al_is_null(hn), [&]() { return nullptr; }, [&]() { return al_at_c<1>(nd); });
  const auto close = al_fx_sub(xaf_node_end(nd), int64_t{1});
  if (al_is_null(items) || al_is_null(al_tail(items)) || al_is_null(al_tail(al_tail(items)))) {
    return {};
  } else if (al_equal(hn, "module")) {
    if (top_p) {
      return xaf_ind_items_loop(
        src,
        al_tail(al_tail(items)),
        xaf_node_end(xaf_item_node(al_head(al_tail(items)))),
        close,
        al_fx_add(ncol, int64_t{2}),
        pd,
        true,
        {}
      );
    } else {
      return {};
    }
  } else if (al_truthy(xaf_defun_head_p(hn)) || al_equal(hn, "defmacro")) {
    const auto params = al_head(al_tail(al_tail(items)));
    const auto rest = al_tail(al_tail(al_tail(items)));
    const auto [hdr, body] = [&]() -> std::tuple<AlVal, AlVal> {
      if (al_equal(hn, "defmacro")) {
        return std::make_tuple(nullptr, rest);
      } else {
        return xaf_skip_defun_header(rest);
      }
    }();
    const auto last_hdr = al_if(al_is_null(hdr), [&]() { return params; }, [&]() { return al_head(al_reverse(hdr)); });
    return xaf_ind_items_loop(
      src,
      body,
      xaf_node_end(xaf_item_node(last_hdr)),
      close,
      al_fx_add(ncol, int64_t{2}),
      pd,
      false,
      {}
    );
  } else {
    return {};
  }
}

/// Shift spans for one top-level item that starts its line: the item moves to column 0, then its body is checked. An
/// atom on the first line that starts with `#!` stays put, since at byte 0 it would become a shebang.
// local
[[nodiscard]] std::vector<std::vector<AlVal>> xaf_ind_top_edits(std::string src, std::vector<AlVal> nd) {
  const auto st = xaf_node_start(nd);
  const auto col = xaf_node_col(nd);
  if ((!(xaf_ind_lead_p(src, st))) ||
    ((st == col) &&
      (al_fx_add(st, int64_t{1}) < al_len(src)) &&
      (al_at(src, st) == int64_t{35}) &&
      (al_at(src, al_fx_add(st, int64_t{1})) == int64_t{33}))) {
    return {};
  } else {
    return xaf_append(
      al_if((col == int64_t{0}), [&]() { return nullptr; }, [&]() { return al_list(std::vector<AlVal>{st, xaf_node_end(nd), al_fx_sub(int64_t{0}, col)}); }),
      xaf_ind_body_edits(src, nd, int64_t{0}, al_fx_sub(int64_t{0}, col), true)
    );
  }
}

/// Record `delta` for every line that starts in [ls, end).
// local
[[nodiscard]] std::unordered_map<int64_t, int64_t> xaf_ind_mark_lines(std::string src, int64_t ls, int64_t end, int64_t delta, std::unordered_map<int64_t, int64_t> m) {
  if (ls >= end) {
    return m;
  } else {
    const auto nl = al_bytes_find_byte(src, ls, int64_t{10});
    if (nl < int64_t{0}) {
      return al_put(m, ls, delta);
    } else {
      return xaf_ind_mark_lines(src, al_fx_add(nl, int64_t{1}), end, delta, al_put(m, ls, delta));
    }
  }
}

/// Fold shift spans (outer before inner, so a nested span wins) into a map from line start offset to delta.
// local
[[nodiscard]] std::unordered_map<int64_t, int64_t> xaf_ind_line_map(std::string src, std::vector<std::vector<AlVal>> spans, std::unordered_map<int64_t, int64_t> m) {
  if (al_list_empty(spans)) {
    return m;
  } else {
    const auto sp = al_head(spans);
    return xaf_ind_line_map(
      src,
      al_tail(spans),
      xaf_ind_mark_lines(
        src,
        al_fx_add(xaf_find_last_nl(src, al_fx_sub(al_at_c<0>(sp), int64_t{1})), int64_t{1}),
        al_at_c<1>(sp),
        al_at_c<2>(sp),
        m
      )
    );
  }
}

/// Collect the line deltas of every top-level form and comment, parsing one form at a time inside its own arena so
/// large files never hold a whole CST; the symbol err on a reader error.
// local
[[nodiscard]] AlVal xaf_ind_scan_loop(std::string src, int64_t pos, int64_t n, int64_t ls, std::unordered_map<int64_t, int64_t> m) {
  const auto step = [&]() -> AlVal {
    // with-arena
    const auto [st, it, next_pos, next_ls] = xaf_parse_one_loop(src, pos, n, ls, nullptr, nullptr, nullptr);
    if (al_eq(st, al_sym("eof"))) {
      return std::vector<AlVal>{
        al_sym("eof"),
        xaf_ind_gap_edits(src, pos, n, int64_t{0}, int64_t{0}, {}),
        int64_t{0},
        int64_t{0},
      };
    } else if (al_eq(st, al_sym("err"))) {
      return std::vector<AlVal>{al_sym("err"), nullptr, int64_t{0}, int64_t{0}};
    } else {
      const auto nd = xaf_item_node(it);
      return std::vector<AlVal>{
        al_sym("ok"),
        xaf_append(
          xaf_ind_gap_edits(src, pos, xaf_node_start(nd), int64_t{0}, int64_t{0}, {}),
          xaf_ind_top_edits(src, nd)
        ),
        next_pos,
        next_ls,
      };
    }
  }();
  if (al_eq(al_at_c<0>(step), al_sym("err"))) {
    return al_sym("err");
  } else if (al_eq(al_at_c<0>(step), al_sym("eof"))) {
    return xaf_ind_line_map(src, al_at_c<1>(step), m);
  } else {
    return xaf_ind_scan_loop(
      src,
      al_at_c<2>(step),
      n,
      al_at_c<3>(step),
      xaf_ind_line_map(src, al_at_c<1>(step), m)
    );
  }
}

/// Rewrite the leading whitespace of each line in `m` by its delta (clamped at column 0). Lines that start inside a
/// multi-line string or |symbol| literal and whitespace-only lines stay byte-identical.
// local
[[nodiscard]] std::string xaf_ind_apply_loop(std::string src, int64_t i, int64_t n, std::unordered_map<int64_t, int64_t> m, auto instr, XafStrlist acc) {
  if (i >= n) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto nl = al_bytes_find_byte(src, i, int64_t{10});
    const auto lend = al_if((nl < int64_t{0}), [&]() { return n; }, [&]() { return nl; });
    const auto nxt = al_if((nl < int64_t{0}), [&]() { return n; }, [&]() { return al_fx_add(nl, int64_t{1}); });
    const auto instr2 = xaf_scan_mode(src, i, lend, instr, nullptr);
    const auto d = al_if(al_truthy(xaf_lit_p(instr)), [&]() { return int64_t{0}; }, [&]() { return al_map_get_or(m, i, int64_t{0}); });
    const auto p = al_if((d == int64_t{0}), [&]() { return lend; }, [&]() { return xaf_ind_skip_hws(src, i, lend); });
    if (p >= lend) {
      return xaf_ind_apply_loop(src, nxt, n, m, instr2, al_cons(al_sub(src, i, nxt), acc));
    } else {
      const auto w = al_fx_add(al_fx_sub(p, i), d);
      return xaf_ind_apply_loop(
        src,
        nxt,
        n,
        m,
        instr2,
        al_cons(al_cat(xaf_spaces(al_if((w < int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return w; })), al_sub(src, p, nxt)), acc)
      );
    }
  }
}

/// Push element pairs of equal-length vectors `a` and `b` onto explicit structural-equality worklist `stk`.
// local
[[nodiscard]] AlVal xaf_ast_eq_push_vec(auto a, auto b, int64_t i, int64_t n, auto stk) {
  if (i >= n) {
    return stk;
  } else {
    return xaf_ast_eq_push_vec(
      a,
      b,
      al_fx_add(i, int64_t{1}),
      n,
      al_cons(al_cons(al_at(a, i), al_at(b, i)), stk)
    );
  }
}

/// Explicit-stack O(1)-call-stack structural equality over reader ASTs (pairs, vectors, atoms) so deep nesting never traps.
// local
[[nodiscard]] bool xaf_ast_eq_loop(auto stk) {
  if (al_is_null(stk)) {
    return true;
  } else {
    const auto pr = al_head(stk);
    const auto a = al_head(pr);
    const auto b = al_tail(pr);
    const auto rem = al_tail(stk);
    if (al_eq(a, b)) {
      return xaf_ast_eq_loop(rem);
    } else if (al_is_pair(a) && al_is_pair(b)) {
      return xaf_ast_eq_loop(al_cons(al_cons(al_head(a), al_head(b)), al_cons(al_cons(al_tail(a), al_tail(b)), rem)));
    } else if (al_is_vec(a) && al_is_vec(b)) {
      const auto na = al_len(a);
      if (!(na == al_len(b))) {
        return false;
      } else {
        return xaf_ast_eq_loop(xaf_ast_eq_push_vec(a, b, int64_t{0}, na, rem));
      }
    } else if (al_is_pair(a) || al_is_pair(b) || al_is_vec(a) || al_is_vec(b)) {
      return false;
    } else {
      if (al_equal(a, b)) {
        return xaf_ast_eq_loop(rem);
      } else {
        return false;
      }
    }
  }
}

/// One-Reader backstop for Section 5c: true when the re-indented text reads to exactly the forms of the source under the
/// builtin reader (both parse, same AST), so a scanner/reader disagreement can never silently change a literal.
[[nodiscard]] bool xaf_ind_same_forms_p(std::string a, std::string b) {
  // with-arena
  const auto ra = al_try_parse_lisp(a);
  const auto rb = al_try_parse_lisp(b);
  return (al_eq(al_at_c<0>(ra), al_sym("ok")) &&
    al_eq(al_at_c<0>(rb), al_sym("ok")) &&
    xaf_ast_eq_loop(al_list(al_cons(al_at_c<1>(ra), al_at_c<1>(rb)))));
}

/// Canonicalize structural indentation: nil when `src` already conforms (no byte would change), the symbol err when it
/// does not parse, the symbol drift when re-indenting would change what the reader sees (fail closed), else the
/// re-indented text (identical tokens, comments and literals; only line-leading whitespace changes).
[[nodiscard]] AlVal xaf_indent_normalize(std::string src) {
  const auto n = al_len(src);
  const auto sb_end = xaf_shebang_end(src);
  const auto start = al_if(((sb_end > int64_t{0}) && (al_at(src, al_fx_sub(sb_end, int64_t{1})) == int64_t{10})), [&]() { return al_fx_sub(sb_end, int64_t{1}); }, [&]() { return sb_end; });
  const auto m = xaf_ind_scan_loop(src, start, n, sb_end, {});
  if (al_eq(m, al_sym("err"))) {
    return al_sym("err");
  } else if (al_len(m) == int64_t{0}) {
    return nullptr;
  } else {
    const auto out = xaf_ind_apply_loop(src, sb_end, n, m, nullptr, al_list(al_sub(src, int64_t{0}, sb_end)));
    if (al_equal(out, src)) {
      return nullptr;
    } else if (xaf_ind_same_forms_p(src, out)) {
      return out;
    } else {
      return al_sym("drift");
    }
  }
}

/// Check whether every top-level item and comment gap in already-parsed `items` already conforms to structural indentation.
// local
[[nodiscard]] bool xaf_ind_items_clean_p(std::string src, int64_t pos, int64_t n, std::vector<std::vector<AlVal>> items) {
  if (al_list_empty(items)) {
    return al_list_empty(xaf_ind_gap_edits(src, pos, n, int64_t{0}, int64_t{0}, {}));
  } else {
    const auto nd = xaf_item_node(al_head(items));
    if ((!(al_list_empty(xaf_ind_gap_edits(src, pos, xaf_node_start(nd), int64_t{0}, int64_t{0}, {})))) ||
      (!(al_list_empty(xaf_ind_top_edits(src, nd))))) {
      return false;
    } else {
      return xaf_ind_items_clean_p(src, xaf_node_end(nd), n, al_tail(items));
    }
  }
}

/// Full two-phase fallback: canonicalize structural indentation, then flatten the normalized text.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xaf_format_source_slow(std::string src, std::vector<AlVal> flags) {
  const auto norm = xaf_indent_normalize(src);
  if (al_eq(norm, al_sym("drift"))) {
    return std::make_tuple(nullptr, "internal error: indentation normalization would change the program (scanner/reader disagreement)", nullptr);
  } else if (al_is_null(norm) || al_eq(norm, al_sym("err"))) {
    return xaf_format_flatten(src, flags);
  } else {
    const auto [ok, chg, out] = xaf_format_flatten(norm, flags);
    if (al_is_null(ok)) {
      return std::make_tuple(ok, chg, out);
    } else {
      return std::make_tuple(true, (!(al_equal(src, out))), out);
    }
  }
}

/// Single-parse fast path for small or `--fold-macros` inputs: check indentation on the parsed CST before formatting.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xaf_format_source_small(std::string src, std::vector<AlVal> flags) {
  const auto n = al_len(src);
  const auto sb_end = xaf_shebang_end(src);
  const auto start = al_if(((sb_end > int64_t{0}) && (al_at(src, al_fx_sub(sb_end, int64_t{1})) == int64_t{10})), [&]() { return al_fx_sub(sb_end, int64_t{1}); }, [&]() { return sb_end; });
  const auto res = [&]() -> AlVal {
    // with-arena
    const auto [ok, items, trail] = xaf_parse_cst(src);
    if (al_is_null(ok)) {
      return std::vector<AlVal>{al_sym("parse-err"), items, nullptr};
    } else if (!(xaf_ind_items_clean_p(src, start, n, items))) {
      return std::vector<AlVal>{al_sym("ind-dirty"), nullptr, nullptr};
    } else {
      const auto [fok, chg, out] = xaf_format_parsed(src, flags, items, trail);
      return std::vector<AlVal>{fok, chg, out};
    }
  }();
  if (al_eq(al_at_c<0>(res), al_sym("ind-dirty"))) {
    return xaf_format_source_slow(src, flags);
  } else if (al_eq(al_at_c<0>(res), al_sym("parse-err"))) {
    const auto ref = xaf_ref_parse(src);
    if (al_truthy(al_head(ref))) {
      return std::make_tuple(nullptr, al_cat("internal reader disagreement (parse-lisp accepts this source): ", al_at_c<1>(res)), nullptr);
    } else {
      return std::make_tuple(nullptr, al_tail(ref), nullptr);
    }
  } else if (al_truthy(al_at_c<0>(res)) && al_truthy(al_at_c<1>(res))) {
    return xaf_stabilize_out(src, al_at_c<2>(res), flags, int64_t{3});
  } else {
    return std::make_tuple(al_at_c<0>(res), al_at_c<1>(res), al_at_c<2>(res));
  }
}

/// Public formatting pipeline: fuse structural indentation checks with the single streaming/full CST pass on clean inputs,
/// falling back to full two-phase indent normalization + flattening whenever any indentation or flattening edit triggers.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xaf_format_source(std::string src, std::vector<AlVal> flags) {
  const auto n = al_len(src);
  if (al_truthy(al_vec_get_or(flags, int64_t{4}, nullptr)) || (n <= int64_t{4096})) {
    return xaf_format_source_small(src, flags);
  } else {
    const auto sb_end = xaf_shebang_end(src);
    const auto start = al_if(((sb_end > int64_t{0}) && (al_at(src, al_fx_sub(sb_end, int64_t{1})) == int64_t{10})), [&]() { return al_fx_sub(sb_end, int64_t{1}); }, [&]() { return sb_end; });
    const auto [pst, decls, ldefs, has_uq0] = xaf_stream_prescan(src, sb_end, n, {}, {}, false);
    if (al_eq(pst, al_sym("fallback"))) {
      return xaf_format_source_small(src, flags);
    } else if (al_eq(pst, al_sym("err"))) {
      return xaf_format_source_slow(src, flags);
    } else {
      const auto has_uq = al_or(has_uq0, [&]() -> AlVal { return xaf_items_have_uq_or_imp_loop(decls, nullptr); });
      const auto init_b00 = al_put(AlMap{}, "__xaf_src__", src);
      const auto init_b0 = al_if(al_truthy(has_uq), [&]() { return al_put(init_b00, "__xaf_uq_file__", true); }, [&]() { return init_b00; });
      const auto init_b = al_if((al_len(ldefs) > int64_t{0}), [&]() { return al_put(init_b0, "__xaf_ldef_set__", ldefs); }, [&]() { return init_b0; });
      const auto [b0, _mm, _me] = xaf_collect_macros_with_mods(decls, init_b);
      const auto res = xaf_stream_check_loop(src, start, n, sb_end, b0, flags, true);
      if (al_eq(res, al_sym("clean"))) {
        return std::make_tuple(true, nullptr, src);
      } else {
        return xaf_format_source_slow(src, flags);
      }
    }
  }
}

/// Flattening pipeline: use per-form arena streaming on large standard-mode inputs, falling back to full-file CST emit on edits or `try-parse-lisp` on parse errors.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xaf_format_flatten(std::string src, std::vector<AlVal> flags) {
  const auto n = al_len(src);
  if (al_truthy(al_vec_get_or(flags, int64_t{4}, nullptr)) || (n <= int64_t{4096})) {
    return xaf_format_full(src, flags);
  } else {
    const auto sb_end = xaf_shebang_end(src);
    const auto start = al_if(((sb_end > int64_t{0}) && (al_at(src, al_fx_sub(sb_end, int64_t{1})) == int64_t{10})), [&]() { return al_fx_sub(sb_end, int64_t{1}); }, [&]() { return sb_end; });
    const auto [pst, decls, ldefs, has_uq0] = xaf_stream_prescan(src, sb_end, n, {}, {}, false);
    if (al_eq(pst, al_sym("err"))) {
      return xaf_format_full(src, flags);
    } else if (al_eq(pst, al_sym("fallback"))) {
      return xaf_format_full(src, flags);
    } else {
      const auto has_uq = al_or(has_uq0, [&]() -> AlVal { return xaf_items_have_uq_or_imp_loop(decls, nullptr); });
      const auto init_b00 = al_put(AlMap{}, "__xaf_src__", src);
      const auto init_b0 = al_if(al_truthy(has_uq), [&]() { return al_put(init_b00, "__xaf_uq_file__", true); }, [&]() { return init_b00; });
      const auto init_b = al_if((al_len(ldefs) > int64_t{0}), [&]() { return al_put(init_b0, "__xaf_ldef_set__", ldefs); }, [&]() { return init_b0; });
      const auto [b0, _mm, _me] = xaf_collect_macros_with_mods(decls, init_b);
      const auto res = xaf_stream_check_loop(src, start, n, sb_end, b0, flags, false);
      if (al_eq(res, al_sym("clean"))) {
        return std::make_tuple(true, nullptr, src);
      } else {
        return xaf_format_full(src, flags);
      }
    }
  }
}

