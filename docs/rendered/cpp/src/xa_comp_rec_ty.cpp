// [Alien pure view (cpp) | 250 fns, 0 structs | 0 effectful]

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
template <typename C, typename I> inline auto al_vec_ref(const C& c, const I& i) { return al_at(c, i); }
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

[[nodiscard]] AlVal xa_gtrec_req_tag(auto rq);
[[nodiscard]] AlVal xa_gtrec_zip_types(auto fields, auto ts, auto acc);
[[nodiscard]] AlVal xa_gtrec_neg_claim_p(auto fields, auto subst);
[[nodiscard]] AlVal xa_gtrec_req_eq_p(auto as, auto bs);
[[nodiscard]] AlVal xa_gtrec_row_var_p(auto row);
[[nodiscard]] AlVal xa_gtrec_top_any_p(auto stk, auto subst, auto what, auto n);
[[nodiscard]] AlVal xa_gtrec_lit_names(auto ms, auto acc);
[[nodiscard]] AlVal xa_gtrec_merge_widen(auto d1, auto d2, auto state, auto dyn);
[[nodiscard]] AlVal xa_gtrec_why_neg_extra(auto extra, auto subst);
[[nodiscard]] AlVal xa_gtrec_why(auto ta, auto te, auto subst);
[[nodiscard]] AlVal xa_air_brs_insts_to_list(auto insts, int64_t i, int64_t n, auto acc);
[[nodiscard]] AlVal xa_air_usv_find_hdr_cmp(std::vector<AlVal> fi, int64_t i, int64_t n, auto ivx, auto valtbl, auto eps);
[[nodiscard]] AlVal xa_air_usv_find_vbits(std::vector<AlVal> fi, int64_t i, int64_t lim, auto ln, auto valtbl, auto eps);
[[nodiscard]] AlVal xa_air_usv_collect_roles(auto cblks, auto ivp, int64_t c, auto bm, auto am, auto fm);
[[nodiscard]] AlVal xa_air_usv_col_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto ivp, int64_t c, auto bm, auto am, auto fm);
[[nodiscard]] AlVal xa_air_usv_all_uses_ok_p(auto cblks, auto fh, int64_t pidx, auto ivp, auto ivx, auto sar0, auto cid, auto bm, auto am, auto fm);
[[nodiscard]] AlVal xa_air_usv_insts_ok_p(std::vector<AlVal> insts, int64_t i, int64_t n, auto ivp, auto sar0, auto cid, auto bm, auto am, auto fm);
[[nodiscard]] AlVal xa_air_usv_ops_free_p(auto as, auto ivp, auto bm, auto am, auto fm);
[[nodiscard]] AlVal xa_air_usv_term_ok_p(auto tm, auto fh, int64_t pidx, auto ivp, auto bm, auto am, auto fm);
[[nodiscard]] AlVal xa_air_usv_rw_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto sar0, int64_t cu, auto cid, auto lm_op, auto sw, auto cmp_op, auto bm, auto am, auto fm, auto acc);
[[nodiscard]] AlVal xa_air_usv_brefs_to(auto tas, auto hnm, int64_t idx, auto acc);
[[nodiscard]] int64_t xa_air_usv_back_step(std::vector<AlVal> insts, auto fv, auto ivp);
[[nodiscard]] AlVal xa_air_usv_eb_has_ovf_chk_p(std::vector<AlVal> blocks, std::vector<AlVal> einsts, int64_t i, int64_t n, int64_t c, auto lspec, auto req);
[[nodiscard]] AlVal xa_air_usv_eb_has_gt_p(std::vector<AlVal> einsts, int64_t i, int64_t n, auto lc, auto lv, auto req);
[[nodiscard]] AlVal xa_air_usv_try_params(std::vector<AlVal> blocks, int64_t h, int64_t nb, auto hnm, auto ps, int64_t pidx, std::vector<AlVal> hi, auto blkidx, auto valtbl);
[[nodiscard]] AlVal xa_air_usv_vec_to_list(std::vector<AlVal> blocks, int64_t i, int64_t nb, int64_t skip, auto acc);
[[nodiscard]] AlVal xa_air_usv_repack_blks(auto rblks, int64_t eb, auto neblk, int64_t i, int64_t nb, auto acc);
[[nodiscard]] AlVal xa_air_blk_insts_args_all(auto blk);
[[nodiscard]] AlVal xa_air_usv_insts_args_loop(std::vector<AlVal> insts, int64_t i, int64_t n, auto acc);
[[nodiscard]] AlVal xa_air_usv_scan_hdrs(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto blkidx, auto vt);
[[nodiscard]] AlVal xa_air_sbb_ops_uses_any_p(auto as, auto dset);
[[nodiscard]] AlVal xa_air_sbb_insts_uses_any_p(std::vector<AlVal> insts, int64_t i, int64_t n, auto dset);
[[nodiscard]] AlVal xa_air_bp_objlen_insts(std::vector<AlVal> insts, int64_t i, int64_t n, int64_t b, auto valtbl, auto m);
[[nodiscard]] AlVal xa_air_r1_shl3_var(auto opnd, auto def_m, auto sw_m);
[[nodiscard]] AlVal xa_air_r2_s3f_cinsts(std::vector<AlVal> insts, int64_t i, int64_t n, auto def_m, auto sw_m, auto m8_m, auto s3e_m, auto defb_m, auto post_p, auto cnt_m);

/// True for a reserved record term name (`" rec:<shape>"`).
[[nodiscard]] AlVal xa_gtrec_name_p(auto nm) {
  return (al_is_str(nm) && (al_len(nm) >= int64_t{6}) && al_string_eq_at(nm, int64_t{0}, " rec:"));
}

/// True for a record term `("g" " rec:<shape>" args)`.
[[nodiscard]] AlVal xa_gtrec_term_p(auto t0) {
  return al_and(
    al_is_pair(t0),
    [&]() -> AlVal {
      return al_and(
        al_equal(al_head(t0), "g"),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(al_tail(t0)),
            [&]() -> AlVal {
              return xa_gtrec_name_p(al_nth(int64_t{1}, t0));
            }
          );
        }
      );
    }
  );
}

/// Mode leaf of a record built from an annotation (rigid: unknown keys are errors).
[[nodiscard]] AlVal xa_gtrec_rigid() {
  return " rec-rigid";
}

/// Mode leaf of a record inferred from a literal (growable by `put`).
[[nodiscard]] AlVal xa_gtrec_lit() {
  return " rec-lit";
}

/// Appends the `:<len>:<key>:<r|o>` segment of every sorted field to the shape string `acc`.
[[nodiscard]] AlVal xa_gtrec_shape_loop(auto fields, auto acc) {
  if (al_is_null(fields)) {
    return acc;
  } else {
    const auto k = al_head(al_head(fields));
    return xa_gtrec_shape_loop(
      al_tail(fields),
      al_cat(acc, al_cat(":", al_cat(al_str(al_len(k)), al_cat(":", al_cat(k, xa_gtrec_req_tag(al_nth(int64_t{1}, al_head(fields))))))))
    );
  }
}

/// Shape tag of a field's requiredness: `:r` required, `:h` required only by `has` narrowing (still deletable),
/// `:o` optional.
[[nodiscard]] AlVal xa_gtrec_req_tag(auto rq) {
  if (al_eq(rq, al_sym("has"))) {
    return ":h";
  } else if (al_truthy(rq)) {
    return ":r";
  } else {
    return ":o";
  }
}

/// Injective shape name of a record: open flag, then each sorted key length-prefixed with its requiredness.
[[nodiscard]] AlVal xa_gtrec_shape(auto fields, auto open_p) {
  return xa_gtrec_shape_loop(fields, al_cat(" rec:", (al_truthy(open_p) ? "o" : "c")));
}

/// Field types of a field list, in order.
[[nodiscard]] AlVal xa_gtrec_field_types(auto fields, auto acc) {
  if (al_is_null(fields)) {
    return al_reverse(acc);
  } else {
    return xa_gtrec_field_types(al_tail(fields), al_cons(al_nth(int64_t{2}, al_head(fields)), acc));
  }
}

/// Builds a record term from sorted fields `((key req type) ...)`, the open flag, the row (nil when none) and
/// the mode leaf. A row variable makes the record open.
[[nodiscard]] AlVal xa_gtrec_mk(auto fields, auto open_p, auto row, auto mode) {
  return al_list(
    "g",
    xa_gtrec_shape(fields, al_or(open_p, [&]() -> AlVal { return (!al_is_null(row)); })),
    xa_append_fast(
      xa_gtrec_field_types(fields, nullptr),
      al_list(
        al_if(al_is_null(row), [&]() { return " rec-nil"; }, [&]() { return row; }),
        mode
      )
    )
  );
}

/// Parses the `:<len>:<key>:<r|o>` segments of a shape name from index `i` into `((key req) ...)`.
[[nodiscard]] AlVal xa_gtrec_shape_fields(auto nm, auto i, auto acc) {
  if (i >= al_len(nm)) {
    return al_reverse(acc);
  } else {
    const auto j = al_string_find(nm, ":", (i + int64_t{1}));
    const auto kl = xa_parse_uint_str(al_sub(nm, (i + int64_t{1}), j), int64_t{0}, int64_t{0});
    const auto k = al_sub(nm, (j + int64_t{1}), (j + (int64_t{1} + kl)));
    const auto rq = al_at(nm, (j + (int64_t{2} + kl)));
    return xa_gtrec_shape_fields(
      nm,
      (j + (int64_t{3} + kl)),
      al_cons(al_list(
        k,
        [&]() -> AlVal {
          if (al_equal(rq, int64_t{114})) {
            return true;
          } else if (al_equal(rq, int64_t{104})) {
            return al_sym("has");
          } else {
            return nullptr;
          }
        }()
      ), acc)
    );
  }
}

/// Zips parsed `(key req)` pairs with their argument types into fields; returns `(fields . rest-args)`.
[[nodiscard]] AlVal xa_gtrec_zip(auto krs, auto args, auto acc) {
  if (al_is_null(krs)) {
    return al_cons(al_reverse(acc), args);
  } else {
    return xa_gtrec_zip(
      al_tail(krs),
      al_tail(args),
      al_cons(al_list(al_head(al_head(krs)), al_nth(int64_t{1}, al_head(krs)), al_head(args)), acc)
    );
  }
}

/// Unflattened view `(fields open-p row mode)` of a record term (`row` nil when the slot holds `" rec-nil"`).
[[nodiscard]] AlVal xa_gtrec_view(auto t0) {
  const auto nm = al_nth(int64_t{1}, t0);
  const auto z = xa_gtrec_zip(
    xa_gtrec_shape_fields(nm, int64_t{6}, nullptr),
    al_nth(int64_t{2}, t0),
    nullptr
  );
  const auto rest = al_tail(z);
  const auto row = al_if(al_is_pair(rest), [&]() { return al_head(rest); }, [&]() { return nullptr; });
  const auto mode = al_if((al_is_pair(rest) && al_is_pair(al_tail(rest))), [&]() { return al_nth(int64_t{1}, rest); }, [&]() { return xa_gtrec_rigid(); });
  return al_list(
    al_head(z),
    al_equal(al_at_c<5>(nm), int64_t{111}),
    al_if(al_equal(row, " rec-nil"), [&]() { return nullptr; }, [&]() { return row; }),
    mode
  );
}

/// Display name of a row variable term for diagnostics.
[[nodiscard]] AlVal xa_gtrec_row_name(auto row) {
  if (al_is_pair(row) && al_equal(al_head(row), "tp")) {
    return al_str(al_nth(int64_t{1}, row));
  } else {
    return "r";
  }
}

/// Inserts field `f` into sorted fields `xs`, raising the row-label clash when the key is already present.
[[nodiscard]] AlVal xa_gtrec_merge_one(auto f, auto xs, auto pre, auto row) {
  if (al_is_null(xs)) {
    return xa_rev_prepend(pre, al_list(f));
  } else if (al_equal(al_head(f), al_head(al_head(xs)))) {
    throw std::runtime_error(al_str(al_cat("Type error: row ", al_cat(xa_gtrec_row_name(row), al_cat(" already lacks key ", al_head(f))))));
  } else if (al_truthy(xa_rec_str_lt(al_head(f), al_head(al_head(xs))))) {
    return xa_rev_prepend(pre, al_cons(f, xs));
  } else {
    return xa_gtrec_merge_one(f, al_tail(xs), al_cons(al_head(xs), pre), row);
  }
}

/// Merges the fields a bound row contributes into the outer fields (duplicate labels rejected).
[[nodiscard]] AlVal xa_gtrec_merge_fields(auto fields, auto extra, auto row) {
  if (al_is_null(extra)) {
    return fields;
  } else {
    return xa_gtrec_merge_fields(
      xa_gtrec_merge_one(al_head(extra), fields, nullptr, row),
      al_tail(extra),
      row
    );
  }
}

/// Flattening worker: follows bound rows, merging their fields, until an unbound row variable, a rigid row, an
/// anonymous open tail (`any`), or the end of a closed record.
[[nodiscard]] AlVal xa_gtrec_flat_loop(auto fields, auto open_p, auto row, auto mode, auto subst, auto n) {
  if (al_is_null(row)) {
    return al_list(fields, open_p, nullptr, mode);
  } else {
    const auto d = xa_gtyp_deref(row, subst);
    if (n > int64_t{64}) {
      throw std::runtime_error(al_str("Type error: record row chain exceeds the type size budget"));
    } else if (al_truthy(xa_gtrec_term_p(d))) {
      const auto v = xa_gtrec_view(d);
      return xa_gtrec_flat_loop(
        xa_gtrec_merge_fields(fields, al_nth(int64_t{0}, v), row),
        al_nth(int64_t{1}, v),
        al_nth(int64_t{2}, v),
        mode,
        subst,
        (n + int64_t{1})
      );
    } else if (al_is_null(d) || al_is_str(d)) {
      return al_list(fields, true, nullptr, mode);
    } else {
      return al_list(fields, true, d, mode);
    }
  }
}

/// Flattened view `(fields open-p row mode)` of a record term under `subst`: bound rows are merged in, so `row` is
/// nil (closed or anonymous open) or an unbound / rigid row variable.
[[nodiscard]] AlVal xa_gtrec_flat(auto t0, auto subst) {
  const auto v = xa_gtrec_view(t0);
  return xa_gtrec_flat_loop(
    al_nth(int64_t{0}, v),
    al_nth(int64_t{1}, v),
    al_nth(int64_t{2}, v),
    al_nth(int64_t{3}, v),
    subst,
    int64_t{0}
  );
}

/// Fields of a flattened view.
[[nodiscard]] AlVal xa_gtrec_f_fields(auto fv) {
  return al_nth(int64_t{0}, fv);
}

/// True when a flattened view is open (an anonymous tail or a row variable).
[[nodiscard]] AlVal xa_gtrec_f_open(auto fv) {
  return al_or(
    al_nth(int64_t{1}, fv),
    [&]() -> AlVal {
      return (!(al_is_null(al_nth(int64_t{2}, fv))));
    }
  );
}

/// Row variable of a flattened view, or nil.
[[nodiscard]] AlVal xa_gtrec_f_row(auto fv) {
  return al_nth(int64_t{2}, fv);
}

/// True when a flattened view comes from an annotation (rigid mode).
[[nodiscard]] AlVal xa_gtrec_f_rigid_p(auto fv) {
  return (!(al_equal(al_nth(int64_t{3}, fv), " rec-lit")));
}

/// Rebuilds a term from a flattened view.
[[nodiscard]] AlVal xa_gtrec_of_flat(auto fv) {
  return xa_gtrec_mk(
    al_nth(int64_t{0}, fv),
    al_nth(int64_t{1}, fv),
    al_nth(int64_t{2}, fv),
    al_nth(int64_t{3}, fv)
  );
}

/// Normalizes a resolved record term (every row already substituted) into one flat term, so `xa-gtyp-resolve-eval`
/// never leaves a record nested in another's row slot; any other term is returned unchanged.
[[nodiscard]] AlVal xa_gtrec_resolved_fix(auto t0) {
  if (al_truthy(xa_gtrec_term_p(t0)) &&
    al_truthy(xa_gtrec_term_p(al_nth(int64_t{2}, xa_gtrec_view(t0))))) {
    return xa_gtrec_of_flat(xa_gtrec_flat(t0, nullptr));
  } else {
    return t0;
  }
}

/// Fields with the entry of key `k` replaced (or inserted) by `(k req tp)`.
[[nodiscard]] AlVal xa_gtrec_field_put(auto fields, auto k, auto req, auto tp, auto pre) {
  if (al_is_null(fields)) {
    return xa_rev_prepend(pre, al_list(al_list(k, req, tp)));
  } else if (al_equal(al_head(al_head(fields)), k)) {
    return xa_rev_prepend(pre, al_cons(al_list(k, req, tp), al_tail(fields)));
  } else if (al_truthy(xa_rec_str_lt(k, al_head(al_head(fields))))) {
    return xa_rev_prepend(pre, al_cons(al_list(k, req, tp), fields));
  } else {
    return xa_gtrec_field_put(al_tail(fields), k, req, tp, al_cons(al_head(fields), pre));
  }
}

/// Fields without key `k`.
[[nodiscard]] AlVal xa_gtrec_field_del(auto fields, auto k, auto acc) {
  if (al_is_null(fields)) {
    return al_reverse(acc);
  } else if (al_equal(al_head(al_head(fields)), k)) {
    return xa_rev_prepend(acc, al_tail(fields));
  } else {
    return xa_gtrec_field_del(al_tail(fields), k, al_cons(al_head(fields), acc));
  }
}

/// Row term of a raw row variable name: its binding in `tmap` (an instantiated variable at a call site, a skolem in
/// its own body, `xa-gtyp-lr-get`), else a rigid `("tp" r)` when it is a declared type parameter, else nil (anonymous).
[[nodiscard]] AlVal xa_gtrec_raw_row(auto rv, auto tmap, auto st0) {
  if (al_is_null(rv)) {
    return nullptr;
  } else {
    const auto hit = xa_gtyp_lr_get(rv, tmap);
    if (!al_is_null(hit)) {
      return al_tail(hit);
    } else if (al_truthy(xa_sb_has_p(rv, xa_sb_get_val(" ?all_tparams", st0)))) {
      return al_list("tp", rv);
    } else {
      return nullptr;
    }
  }
}

/// Starts evaluating a raw record annotation: parses it, then evaluates each field type through the raw
/// evaluator's frame kind 11 (`xa-gtrec-raw-cont`), building `("g" " rec:<shape>" ...)` in rigid mode.
[[nodiscard]] AlVal xa_gtrec_raw_start(auto rawt, auto tmap, auto st0, auto kstk) {
  const auto pr = xa_rec_parse(rawt);
  const auto fields = xa_rec_p_fields(pr);
  const auto row = xa_gtrec_raw_row(xa_rec_p_row(pr), tmap, st0);
  const auto open_p = xa_rec_p_open(pr);
  if (al_is_null(fields)) {
    return xa_gtyp_raw_cont(xa_gtrec_mk(nullptr, open_p, row, xa_gtrec_rigid()), tmap, st0, kstk);
  } else {
    return xa_gtyp_raw_eval(
      al_nth(int64_t{2}, al_head(fields)),
      tmap,
      st0,
      al_cons(al_list(int64_t{11}, fields, nullptr, al_tail(fields), open_p, row), kstk)
    );
  }
}

/// Frame kind 11 of `xa-gtyp-raw-cont`: records the evaluated type of the current field and either evaluates the
/// next field type or assembles the record term.
[[nodiscard]] AlVal xa_gtrec_raw_cont(auto val, auto tmap, auto st0, auto fr, auto rem) {
  const auto done = al_cons(val, al_nth(int64_t{2}, fr));
  const auto todo = al_nth(int64_t{3}, fr);
  if (al_is_null(todo)) {
    return xa_gtyp_raw_cont(
      xa_gtrec_mk(
        xa_gtrec_zip_types(al_nth(int64_t{1}, fr), al_reverse(done), nullptr),
        al_nth(int64_t{4}, fr),
        al_nth(int64_t{5}, fr),
        xa_gtrec_rigid()
      ),
      tmap,
      st0,
      rem
    );
  } else {
    return xa_gtyp_raw_eval(
      al_nth(int64_t{2}, al_head(todo)),
      tmap,
      st0,
      al_cons(al_list(
        int64_t{11},
        al_nth(int64_t{1}, fr),
        done,
        al_tail(todo),
        al_nth(int64_t{4}, fr),
        al_nth(int64_t{5}, fr)
      ), rem)
    );
  }
}

/// Pairs parsed raw fields `(key req rawT)` with their evaluated types.
[[nodiscard]] AlVal xa_gtrec_zip_types(auto fields, auto ts, auto acc) {
  if (al_is_null(fields)) {
    return al_reverse(acc);
  } else {
    return xa_gtrec_zip_types(
      al_tail(fields),
      al_tail(ts),
      al_cons(al_list(al_head(al_head(fields)), al_nth(int64_t{1}, al_head(fields)), al_head(ts)), acc)
    );
  }
}

/// Generic term of a record mono code (`"rec:<canon>"`), for signatures the checker reads from the mono table.
[[nodiscard]] AlVal xa_gtrec_from_code(auto c) {
  return xa_gtyp_raw_eval(xa_rec_code_tree(c), nullptr, nullptr, nullptr);
}

/// Walks two sorted field lists (actual `as`, expected `es`) into `(ok pairs extra-actual missing-expected)`;
/// `ok` turns nil when an expected required key is only optional in the actual.
[[nodiscard]] AlVal xa_gtrec_cmp(auto as, auto es, auto ok, auto pairs, auto extra, auto missing) {
  if (al_is_null(as) && al_is_null(es)) {
    return al_list(ok, pairs, al_reverse(extra), al_reverse(missing));
  } else if (al_is_null(es) ||
    ((!al_is_null(as)) && al_truthy(xa_rec_str_lt(al_head(al_head(as)), al_head(al_head(es)))))) {
    return xa_gtrec_cmp(al_tail(as), es, ok, pairs, al_cons(al_head(as), extra), missing);
  } else if (al_is_null(as) || al_truthy(xa_rec_str_lt(al_head(al_head(es)), al_head(al_head(as))))) {
    return xa_gtrec_cmp(as, al_tail(es), ok, pairs, extra, al_cons(al_head(es), missing));
  } else {
    const auto a = al_head(as);
    const auto e = al_head(es);
    return xa_gtrec_cmp(
      al_tail(as),
      al_tail(es),
      al_and(
        ok,
        [&]() -> AlVal {
          return al_or(al_is_null(al_nth(int64_t{1}, e)), [&]() -> AlVal { return al_nth(int64_t{1}, a); });
        }
      ),
      al_cons(al_cons(al_nth(int64_t{2}, a), al_nth(int64_t{2}, e)), pairs),
      extra,
      missing
    );
  }
}

/// True when every field of `fs` is optional.
[[nodiscard]] AlVal xa_gtrec_all_opt_p(auto fs) {
  if (al_is_null(fs)) {
    return true;
  } else if (al_truthy(al_nth(int64_t{1}, al_head(fs)))) {
    return nullptr;
  } else {
    return xa_gtrec_all_opt_p(al_tail(fs));
  }
}

/// True when unbound row variable `rv` occurs in the actual's field types or row.
[[nodiscard]] AlVal xa_gtrec_row_occurs_p(auto rv, auto fa, auto subst) {
  return al_and(
    al_is_pair(rv),
    [&]() -> AlVal {
      return al_and(
        al_equal(al_head(rv), "uv"),
        [&]() -> AlVal {
          return xa_gtyp_occurs_p(
            al_nth(int64_t{1}, rv),
            al_cons(al_if(al_is_null(xa_gtrec_f_row(fa)), [&]() { return " rec-nil"; }, [&]() { return xa_gtrec_f_row(fa); }), xa_gtrec_field_types(xa_gtrec_f_fields(fa), nullptr)),
            subst
          );
        }
      );
    }
  );
}

/// Record-against-record subtyping (Section 4.3): width rules for closed / open / row-polymorphic expected
/// records, optional-key rules, row binding (a rigid row absorbs no label), then covariant field pairs. An extra
/// actual field owing a negative effect claim is never forgotten: neither an anonymous `&open` tail nor a row
/// variable (whose generic body may widen it to a map) may absorb it, so the tail of every open record owes none.
[[nodiscard]] AlVal xa_gtrec_unify_rr(auto fa, auto fe, auto rem, auto subst, auto n) {
  const auto c = xa_gtrec_cmp(
    xa_gtrec_f_fields(fa),
    xa_gtrec_f_fields(fe),
    true,
    nullptr,
    nullptr,
    nullptr
  );
  const auto extra = al_nth(int64_t{2}, c);
  const auto missing = al_nth(int64_t{3}, c);
  const auto a_open = xa_gtrec_f_open(fa);
  const auto erow = xa_gtrec_f_row(fe);
  const auto arow = xa_gtrec_f_row(fa);
  if (al_is_null(al_nth(int64_t{0}, c))) {
    return al_cons(nullptr, subst);
  } else if (al_is_null(xa_gtrec_all_opt_p(missing))) {
    return al_cons(nullptr, subst);
  } else if ((!al_is_null(missing)) && al_truthy(a_open)) {
    return al_cons(nullptr, subst);
  } else if (al_is_null(xa_gtrec_f_open(fe)) && (al_truthy(a_open) || (!al_is_null(extra)))) {
    return al_cons(nullptr, subst);
  } else if (al_truthy(xa_gtrec_neg_claim_p(extra, subst))) {
    return al_cons(nullptr, subst);
  } else if (al_is_null(erow)) {
    return xa_gtyp_unify_loop_n(xa_obj_wasm_bs(al_nth(int64_t{1}, c), rem), subst, n);
  } else if (al_equal(al_head(erow), "uv")) {
    if (al_truthy(xa_gtrec_row_occurs_p(erow, fa, subst))) {
      return al_cons(nullptr, subst);
    } else {
      return xa_gtyp_unify_loop_n(
        xa_obj_wasm_bs(al_nth(int64_t{1}, c), rem),
        xa_avl_put(
          xa_gtyp_uv_key(al_nth(int64_t{1}, erow)),
          xa_gtrec_mk(extra, al_nth(int64_t{1}, fa), arow, al_nth(int64_t{3}, fa)),
          subst
        ),
        n
      );
    }
  } else if (al_is_null(extra) && (!al_is_null(arow)) && al_equal(xa_gtyp_deref(arow, subst), erow)) {
    return xa_gtyp_unify_loop_n(xa_obj_wasm_bs(al_nth(int64_t{1}, c), rem), subst, n);
  } else {
    return al_cons(nullptr, subst);
  }
}

/// True when some field type of a record makes a NEGATIVE effect claim, which widening to a map would erase.
[[nodiscard]] AlVal xa_gtrec_neg_claim_p(auto fields, auto subst) {
  if (al_is_null(fields)) {
    return nullptr;
  } else if (al_truthy(xa_gtyp_eff_claim_neg_p(al_nth(int64_t{2}, al_head(fields)), subst))) {
    return true;
  } else {
    return xa_gtrec_neg_claim_p(al_tail(fields), subst);
  }
}

/// Common type of all field types when they are equal, closing heterogeneous closed records carrying typed `(pid M)`
/// protocols to `(or ...)` so widening to `(map sym V)` cannot erase them, else nil (gradual `any`).
[[nodiscard]] AlVal xa_gtrec_common_type(auto fields, auto subst, auto acc) {
  if (al_is_null(fields)) {
    return acc;
  } else if (al_eq(acc, al_sym("none"))) {
    return xa_gtrec_common_type_close(fields, subst);
  } else {
    return xa_gtrec_common_type_loop(fields, subst, acc);
  }
}

/// Pushes `(field-type . v)` for every field.
[[nodiscard]] AlVal xa_gtrec_push_to_one(auto fields, auto v, auto rem) {
  if (al_is_null(fields)) {
    return rem;
  } else {
    return xa_gtrec_push_to_one(
      al_tail(fields),
      v,
      al_cons(al_cons(al_nth(int64_t{2}, al_head(fields)), v), rem)
    );
  }
}

/// True when a type is unknown or an unbound unification variable.
[[nodiscard]] AlVal xa_gtrec_open_or_any_p(auto d) {
  return (al_is_null(d) || (al_is_pair(d) && al_equal(al_head(d), "uv")));
}

/// Record actual against a non-record expected type: widening to bare `map` (and `any`), to `(map K V)` for closed
/// records (`sym <: K`, fields `<: V`), to `(map any any)` only for open ones, never when a field makes a negative
/// effect claim.
[[nodiscard]] AlVal xa_gtrec_unify_rm(auto t1, auto t2, auto rem, auto subst, auto n) {
  const auto fa = xa_gtrec_flat(t1, subst);
  const auto fs = xa_gtrec_f_fields(fa);
  if (al_truthy(xa_gtrec_neg_claim_p(fs, subst))) {
    return al_cons(nullptr, subst);
  } else if (al_equal(t2, "map")) {
    return xa_gtyp_unify_loop_n(rem, subst, n);
  } else if (al_is_pair(t2) &&
    (al_equal(al_head(t2), "g") || al_equal(al_head(t2), "m")) &&
    al_equal(al_nth(int64_t{1}, t2), "map") &&
    al_equal(xa_list_len(al_nth(int64_t{2}, t2)), int64_t{2})) {
    const auto dk = xa_gtyp_deref(al_nth(int64_t{0}, al_nth(int64_t{2}, t2)), subst);
    const auto dv = xa_gtyp_deref(al_nth(int64_t{1}, al_nth(int64_t{2}, t2)), subst);
    if (al_truthy(xa_gtrec_f_open(fa))) {
      if (al_truthy(xa_gtrec_open_or_any_p(dk)) && al_truthy(xa_gtrec_open_or_any_p(dv))) {
        return xa_gtyp_unify_loop_n(
          al_cons(al_cons(nullptr, dk), al_cons(al_cons(nullptr, dv), rem)),
          subst,
          n
        );
      } else {
        return al_cons(nullptr, subst);
      }
    } else if (al_is_pair(dv) && al_equal(al_head(dv), "uv")) {
      const auto ct = xa_gtrec_common_type(fs, subst, al_sym("none"));
      return xa_gtyp_unify_loop_n(
        al_cons(al_cons("sym", dk), rem),
        xa_avl_put(
          xa_gtyp_uv_key(al_nth(int64_t{1}, dv)),
          al_if(al_eq(ct, al_sym("none")), [&]() { return nullptr; }, [&]() { return ct; }),
          subst
        ),
        n
      );
    } else {
      return xa_gtyp_unify_loop_n(
        al_cons(al_cons("sym", dk), xa_gtrec_push_to_one(fs, dv, rem)),
        subst,
        n
      );
    }
  } else {
    return al_cons(nullptr, subst);
  }
}

/// True for an empty inferred map builder `("m" "map" (uv uv))` (a fresh `(make-map)`), which is exactly the
/// closed empty record.
[[nodiscard]] AlVal xa_gtrec_empty_builder_p(auto t1, auto subst) {
  return al_and(
    al_is_pair(t1),
    [&]() -> AlVal {
      return al_and(
        al_equal(al_head(t1), "m"),
        [&]() -> AlVal {
          return al_and(
            al_equal(al_nth(int64_t{1}, t1), "map"),
            [&]() -> AlVal {
              return al_and(
                al_equal(xa_list_len(al_nth(int64_t{2}, t1)), int64_t{2}),
                [&]() -> AlVal {
                  return al_and(
                    xa_gtrec_open_or_any_p(xa_gtyp_deref(al_nth(int64_t{0}, al_nth(int64_t{2}, t1)), subst)),
                    [&]() -> AlVal {
                      return xa_gtrec_open_or_any_p(xa_gtyp_deref(al_nth(int64_t{1}, al_nth(int64_t{2}, t1)), subst));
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

/// Non-record actual against an expected record nested inside a type: an empty builder is the closed empty record;
/// anything else (a bare or typed map) proves no key and is rejected. A bare `map` is accepted only at a top-level
/// guarded boundary (`xa-gtrec-map-boundary-p`, from `xa-gtyp-unify-one`).
[[nodiscard]] AlVal xa_gtrec_unify_mr(auto t1, auto t2, auto rem, auto subst, auto n) {
  if (al_truthy(xa_gtrec_empty_builder_p(t1, subst))) {
    return xa_gtrec_unify_rr(
      al_list(nullptr, nullptr, nullptr, " rec-lit"),
      xa_gtrec_flat(t2, subst),
      rem,
      subst,
      n
    );
  } else {
    return al_cons(nullptr, subst);
  }
}

/// Entry of `xa-gtyp-unify-loop-n` when either side is a record (`t1` actual, `t2` expected, both dereferenced).
[[nodiscard]] AlVal xa_gtrec_unify(auto t1, auto t2, auto rem, auto subst, auto n) {
  if (al_truthy(xa_gtrec_term_p(t1)) && al_truthy(xa_gtrec_term_p(t2))) {
    return xa_gtrec_unify_rr(xa_gtrec_flat(t1, subst), xa_gtrec_flat(t2, subst), rem, subst, n);
  } else if (al_truthy(xa_gtrec_term_p(t1))) {
    return xa_gtrec_unify_rm(t1, t2, rem, subst, n);
  } else {
    return xa_gtrec_unify_mr(t1, t2, rem, subst, n);
  }
}

/// Key-paired children of two record terms for the any-against-claim walk (`xa-gtyp-any-claim-push`): records of
/// different shapes pair field types by key, never by position, and share their row slots.
[[nodiscard]] AlVal xa_gtrec_claim_pairs(auto a, auto b, auto rem) {
  const auto va = xa_gtrec_view(a);
  const auto vb = xa_gtrec_view(b);
  const auto c = xa_gtrec_cmp(
    al_nth(int64_t{0}, va),
    al_nth(int64_t{0}, vb),
    true,
    nullptr,
    nullptr,
    nullptr
  );
  const auto rows = al_if(((!(al_is_null(al_nth(int64_t{2}, va)))) && (!(al_is_null(al_nth(int64_t{2}, vb))))), [&]() { return al_cons(al_cons(al_nth(int64_t{2}, va), al_nth(int64_t{2}, vb)), rem); }, [&]() { return rem; });
  return xa_obj_wasm_bs(al_nth(int64_t{1}, c), rows);
}

/// Invariant (`(pid ...)`) equality of two records: same keys, requiredness and openness, identical row, field
/// types compared pairwise; returns the extended worklist or `'fail`. The mode leaf is ignored, so a literal record
/// meets the same declared record.
[[nodiscard]] AlVal xa_gtrec_inv_eq_push(auto a, auto b, auto subst, auto rem) {
  const auto fa = xa_gtrec_flat(a, subst);
  const auto fb = xa_gtrec_flat(b, subst);
  const auto c = xa_gtrec_cmp(
    xa_gtrec_f_fields(fa),
    xa_gtrec_f_fields(fb),
    true,
    nullptr,
    nullptr,
    nullptr
  );
  const auto ra = xa_gtrec_f_row(fa);
  const auto rb = xa_gtrec_f_row(fb);
  if (al_truthy(al_nth(int64_t{0}, c)) &&
    al_is_null(al_nth(int64_t{2}, c)) &&
    al_is_null(al_nth(int64_t{3}, c)) &&
    al_equal(xa_gtrec_f_open(fa), xa_gtrec_f_open(fb)) &&
    al_truthy(xa_gtrec_req_eq_p(xa_gtrec_f_fields(fa), xa_gtrec_f_fields(fb))) &&
    (al_equal(ra, rb) ||
      (al_is_pair(ra) && al_equal(al_head(ra), "uv")) ||
      (al_is_pair(rb) && al_equal(al_head(rb), "uv")))) {
    return xa_obj_wasm_bs(al_nth(int64_t{1}, c), rem);
  } else {
    return al_sym("fail");
  }
}

/// True when two key-equal sorted field lists agree on requiredness.
[[nodiscard]] AlVal xa_gtrec_req_eq_p(auto as, auto bs) {
  if (al_is_null(as) || al_is_null(bs)) {
    return true;
  } else if (!(al_equal(al_is_null(al_nth(int64_t{1}, al_head(as))), al_is_null(al_nth(int64_t{1}, al_head(bs)))))) {
    return nullptr;
  } else {
    return xa_gtrec_req_eq_p(al_tail(as), al_tail(bs));
  }
}

/// Explicit-stack test that a type holds a record somewhere an unchecked value would forge it: a record with a
/// named row (at any depth, even directly at a guarded boundary), or any record nested inside a container (whose
/// shallow guard never checks elements, length-indexed vectors included) or returned by a function type (a `functionp`
/// guard never checks results). `(? record)` at the top keeps the boundary guard and is allowed, and a `(pid M)` holds
/// no message value (its senders are checked), so it is not a container here.
[[nodiscard]] AlVal xa_gtrec_cast_bad_loop(auto stk, auto subst, auto n) {
  if (al_is_null(stk) || (n > int64_t{4096})) {
    return nullptr;
  } else {
    const auto t0 = xa_gtyp_deref(al_head(al_head(stk)), subst);
    const auto inside = al_tail(al_head(stk));
    const auto rem = al_tail(stk);
    if (al_truthy(xa_gtrec_term_p(t0))) {
      const auto fv = xa_gtrec_flat(t0, subst);
      if (al_truthy(inside) ||
        al_truthy(xa_gtrec_row_var_p(al_nth(int64_t{2}, xa_gtrec_view(t0)))) ||
        (!al_is_null(xa_gtrec_f_row(fv)))) {
        return true;
      } else {
        return xa_gtrec_cast_bad_loop(
          xa_nt_gref_push_pol(xa_gtrec_field_types(xa_gtrec_f_fields(fv), nullptr), nullptr, rem),
          subst,
          (n + int64_t{1})
        );
      }
    } else if (al_is_pair(t0) && al_equal(al_head(t0), "?")) {
      return xa_gtrec_cast_bad_loop(
        al_cons(al_cons(al_nth(int64_t{1}, t0), inside), rem),
        subst,
        (n + int64_t{1})
      );
    } else if (al_is_pair(t0) && al_equal(al_head(t0), "g") && al_equal(al_nth(int64_t{1}, t0), "pid")) {
      return xa_gtrec_cast_bad_loop(rem, subst, (n + int64_t{1}));
    } else if (al_is_pair(t0) && al_equal(al_head(t0), "vn")) {
      return xa_gtrec_cast_bad_loop(
        al_cons(al_cons(al_nth(int64_t{2}, t0), true), rem),
        subst,
        (n + int64_t{1})
      );
    } else if (al_is_pair(t0) && al_equal(al_head(t0), "fn")) {
      return xa_gtrec_cast_bad_loop(
        al_cons(al_cons(al_nth(int64_t{2}, t0), true), rem),
        subst,
        (n + int64_t{1})
      );
    } else if (al_is_pair(t0) &&
      (al_equal(al_head(t0), "g") || al_equal(al_head(t0), "m") || al_equal(al_head(t0), "h"))) {
      return xa_gtrec_cast_bad_loop(
        xa_nt_gref_push_pol(
          al_if(al_equal(al_head(t0), "h"), [&]() { return xa_gtyp_het_elems(t0); }, [&]() { return al_nth(int64_t{2}, t0); }),
          true,
          rem
        ),
        subst,
        (n + int64_t{1})
      );
    } else if (al_is_pair(t0) && (al_equal(al_head(t0), "or") || al_equal(al_head(t0), "values"))) {
      return xa_gtrec_cast_bad_loop(
        xa_nt_gref_push_pol(al_nth(int64_t{1}, t0), inside, rem),
        subst,
        (n + int64_t{1})
      );
    } else {
      return xa_gtrec_cast_bad_loop(rem, subst, (n + int64_t{1}));
    }
  }
}

/// True when a record's row slot holds a row variable term (instantiated or rigid), whatever it is bound to: the
/// cast checks run after an unknown actual already bound open variables to `any`.
[[nodiscard]] AlVal xa_gtrec_row_var_p(auto row) {
  return (al_is_pair(row) && (al_equal(al_head(row), "uv") || al_equal(al_head(row), "tp")));
}

/// True when no unknown value may be cast to `t2` even at a guarded boundary (a named row, or a record nested in
/// a container); joined into `xa-gtyp-eff-cast-bad-p`.
[[nodiscard]] AlVal xa_gtrec_cast_bad_p(auto t2, auto subst) {
  return xa_gtrec_cast_bad_loop(al_list(al_cons(t2, nullptr)), subst, int64_t{0});
}

/// True when a declared type holds a record at the top (directly, nullable, or as a union member), the binder
/// positions that reject an implicit cast.
[[nodiscard]] AlVal xa_gtrec_top_rec_p(auto declt, auto subst) {
  return xa_gtrec_top_any_p(al_list(declt), subst, al_sym("rec"), int64_t{0});
}

/// Explicit-stack test that some member of the types in `stk`, looking through `?` and `or`, is a record (`what`
/// `'rec`) or an unchecked map-like actual (`'unchecked`: unknown, bare `map`, or a typed/inferred map).
[[nodiscard]] AlVal xa_gtrec_top_any_p(auto stk, auto subst, auto what, auto n) {
  if (al_is_null(stk) || (n > int64_t{256})) {
    return nullptr;
  } else {
    const auto d = xa_gtyp_deref(al_head(stk), subst);
    if (al_eq(what, al_sym("rec")) && al_truthy(xa_gtrec_term_p(d))) {
      return true;
    } else if (al_eq(what, al_sym("unchecked")) &&
      (al_is_null(d) ||
        al_equal(d, "map") ||
        (al_is_pair(d) &&
          (al_equal(al_head(d), "g") || al_equal(al_head(d), "m")) &&
          al_equal(al_nth(int64_t{1}, d), "map")))) {
      return true;
    } else if (al_is_pair(d) && al_equal(al_head(d), "?")) {
      return xa_gtrec_top_any_p(
        al_cons(al_nth(int64_t{1}, d), al_tail(stk)),
        subst,
        what,
        (n + int64_t{1})
      );
    } else if (al_truthy(xa_gtyp_or_p(d))) {
      return xa_gtrec_top_any_p(
        xa_append_fast(al_nth(int64_t{1}, d), al_tail(stk)),
        subst,
        what,
        (n + int64_t{1})
      );
    } else {
      return xa_gtrec_top_any_p(al_tail(stk), subst, what, (n + int64_t{1}));
    }
  }
}

/// True when a bare `map` (or `(? map)`) actual meets a record (or `(? record)`) at a top-level guarded boundary
/// (parameter, return or struct field): the runtime predicate checks it, so the gradual cast is allowed there.
[[nodiscard]] AlVal xa_gtrec_map_boundary_p(auto t1, auto t2, auto subst) {
  const auto d1 = xa_gtyp_deref(t1, subst);
  const auto d2 = xa_gtyp_deref(t2, subst);
  return al_and(
    (al_equal(d1, "map") ||
      (al_is_pair(d1) &&
        al_equal(al_head(d1), "?") &&
        al_equal(xa_gtyp_deref(al_nth(int64_t{1}, d1), subst), "map"))),
    [&]() -> AlVal {
      return al_and(
        al_or(
          xa_gtrec_term_p(d2),
          [&]() -> AlVal {
            return al_and(
              al_is_pair(d2),
              [&]() -> AlVal {
                return al_and(
                  al_equal(al_head(d2), "?"),
                  [&]() -> AlVal {
                    return xa_gtrec_term_p(xa_gtyp_deref(al_nth(int64_t{1}, d2), subst));
                  }
                );
              }
            );
          }
        ),
        [&]() -> AlVal {
          return al_is_null(xa_gtyp_eff_cast_bad_p(d2, subst));
        }
      );
    }
  );
}

/// True for an actual a record binder cannot accept without a runtime guard: unknown, a bare `map`, or a typed or
/// inferred non-record map, also as a nullable or union member.
[[nodiscard]] AlVal xa_gtrec_uncheck_actual_p(auto cval, auto subst) {
  return al_or(
    al_is_null(xa_gtyp_deref(cval, subst)),
    [&]() -> AlVal {
      return xa_gtrec_top_any_p(al_list(cval), subst, al_sym("unchecked"), int64_t{0});
    }
  );
}

/// Rejects an implicit cast of an unchecked value into a record at an unguarded binder (`let`, `bind`, `setq`):
/// only parameters, returns and struct fields carry the runtime guard a cast needs.
[[nodiscard]] AlVal xa_gtrec_chk_binder_cast(auto cval, auto declt, auto subst, auto what) {
  if (al_truthy(xa_gtrec_top_rec_p(declt, subst)) &&
    al_truthy(xa_gtrec_uncheck_actual_p(cval, subst))) {
    throw std::runtime_error(al_str(al_cat("Type error: cannot cast an untyped value into (record ...) at a ", al_cat(what, "; pass it through a typed function parameter"))));
  } else {
    return true;
  }
}

/// Joins the fields of two closed records: union of keys, a key on one side only (or optional on either) optional,
/// field types joined. Returns `(fields . dyn)`.
[[nodiscard]] AlVal xa_gtrec_join_closed(auto as, auto bs, auto dyn, auto strict_p, auto acc) {
  if (al_is_null(as) && al_is_null(bs)) {
    return al_cons(al_reverse(acc), dyn);
  } else if (al_is_null(bs) ||
    ((!al_is_null(as)) && al_truthy(xa_rec_str_lt(al_head(al_head(as)), al_head(al_head(bs)))))) {
    return xa_gtrec_join_closed(
      al_tail(as),
      bs,
      dyn,
      strict_p,
      al_cons(al_list(al_head(al_head(as)), nullptr, al_nth(int64_t{2}, al_head(as))), acc)
    );
  } else if (al_is_null(as) || al_truthy(xa_rec_str_lt(al_head(al_head(bs)), al_head(al_head(as))))) {
    return xa_gtrec_join_closed(
      as,
      al_tail(bs),
      dyn,
      strict_p,
      al_cons(al_list(al_head(al_head(bs)), nullptr, al_nth(int64_t{2}, al_head(bs))), acc)
    );
  } else {
    const auto jr = xa_gtyp_join2_strict(
      al_nth(int64_t{2}, al_head(as)),
      al_nth(int64_t{2}, al_head(bs)),
      dyn,
      strict_p
    );
    return xa_gtrec_join_closed(
      al_tail(as),
      al_tail(bs),
      al_tail(jr),
      strict_p,
      al_cons(al_list(
        al_head(al_head(as)),
        al_if((al_truthy(al_nth(int64_t{1}, al_head(as))) && al_truthy(al_nth(int64_t{1}, al_head(bs)))), [&]() { return true; }, [&]() { return nullptr; }),
        al_head(jr)
      ), acc)
    );
  }
}

/// Joins the common explicit keys of two records with an open side (keys on one side only drop into the open tail).
[[nodiscard]] AlVal xa_gtrec_join_common(auto as, auto bs, auto dyn, auto strict_p, auto acc) {
  if (al_is_null(as) || al_is_null(bs)) {
    return al_cons(al_reverse(acc), dyn);
  } else if (al_truthy(xa_rec_str_lt(al_head(al_head(as)), al_head(al_head(bs))))) {
    return xa_gtrec_join_common(al_tail(as), bs, dyn, strict_p, acc);
  } else if (al_truthy(xa_rec_str_lt(al_head(al_head(bs)), al_head(al_head(as))))) {
    return xa_gtrec_join_common(as, al_tail(bs), dyn, strict_p, acc);
  } else {
    const auto jr = xa_gtyp_join2_strict(
      al_nth(int64_t{2}, al_head(as)),
      al_nth(int64_t{2}, al_head(bs)),
      dyn,
      strict_p
    );
    return xa_gtrec_join_common(
      al_tail(as),
      al_tail(bs),
      al_tail(jr),
      strict_p,
      al_cons(al_list(
        al_head(al_head(as)),
        al_if((al_truthy(al_nth(int64_t{1}, al_head(as))) && al_truthy(al_nth(int64_t{1}, al_head(bs)))), [&]() { return true; }, [&]() { return nullptr; }),
        al_head(jr)
      ), acc)
    );
  }
}

/// Join of two records (Section 4.3): closed with closed over the union of keys; with an open side over the common
/// keys, keeping a row only when both rows are the same variable and no key was dropped (a dropped key would let the
/// shared row later claim it at another type). Mode is rigid iff both are rigid. Never fails.
[[nodiscard]] AlVal xa_gtrec_join_rr(auto d1, auto d2, auto dyn, auto strict_p) {
  const auto f1 = xa_gtrec_flat(d1, al_head(dyn));
  const auto f2 = xa_gtrec_flat(d2, al_head(dyn));
  const auto mode = al_if((al_truthy(xa_gtrec_f_rigid_p(f1)) && al_truthy(xa_gtrec_f_rigid_p(f2))), [&]() { return xa_gtrec_rigid(); }, [&]() { return xa_gtrec_lit(); });
  if (al_is_null(xa_gtrec_f_open(f1)) && al_is_null(xa_gtrec_f_open(f2))) {
    const auto jr = xa_gtrec_join_closed(
      xa_gtrec_f_fields(f1),
      xa_gtrec_f_fields(f2),
      dyn,
      strict_p,
      nullptr
    );
    return al_cons(xa_gtrec_mk(al_head(jr), nullptr, nullptr, mode), al_tail(jr));
  } else {
    const auto jr = xa_gtrec_join_common(
      xa_gtrec_f_fields(f1),
      xa_gtrec_f_fields(f2),
      dyn,
      strict_p,
      nullptr
    );
    const auto r1 = xa_gtrec_f_row(f1);
    const auto nj = xa_list_len(al_head(jr));
    const auto row = [&]() -> AlVal {
      if ((!al_is_null(r1)) &&
        al_equal(r1, xa_gtrec_f_row(f2)) &&
        al_equal(nj, xa_list_len(xa_gtrec_f_fields(f1))) &&
        al_equal(nj, xa_list_len(xa_gtrec_f_fields(f2)))) {
        return r1;
      } else {
        return nullptr;
      }
    }();
    return al_cons(xa_gtrec_mk(al_head(jr), true, row, mode), al_tail(jr));
  }
}

/// Join of a record with any other type: two records join structurally; a record with a map widens to bare `map`;
/// with a closed union it joins into the union (as does a record whose fields make a negative effect claim, which
/// widening would erase); anything else is gradual `any`, exactly as the map literal a record
/// literal replaces joined before Wave-T15 (so `(if c 'streamed (map ':streamed t))` keeps compiling).
[[nodiscard]] AlVal xa_gtrec_join(auto d1, auto d2, auto dyn, auto strict_p) {
  if (al_truthy(xa_gtrec_term_p(d1)) && al_truthy(xa_gtrec_term_p(d2))) {
    return xa_gtrec_join_rr(d1, d2, dyn, strict_p);
  } else if (al_truthy(xa_gtrec_neg_claim_p(
    xa_gtrec_f_fields(
      xa_gtrec_flat(
        al_if(al_truthy(xa_gtrec_term_p(d1)), [&]() { return d1; }, [&]() { return d2; }),
        al_head(dyn)
      )
    ),
    al_head(dyn)
  ))) {
    return al_cons(xa_gtyp_mk_or_in(al_list(d1, d2), al_head(dyn)), dyn);
  } else if (al_equal(d1, "map") || al_equal(d2, "map")) {
    return al_cons("map", dyn);
  } else if ((al_is_pair(d1) &&
      (al_equal(al_head(d1), "g") || al_equal(al_head(d1), "m")) &&
      al_equal(al_nth(int64_t{1}, d1), "map")) ||
    (al_is_pair(d2) &&
      (al_equal(al_head(d2), "g") || al_equal(al_head(d2), "m")) &&
      al_equal(al_nth(int64_t{1}, d2), "map"))) {
    return al_cons("map", dyn);
  } else if (al_truthy(xa_gtyp_or_p(d1)) || al_truthy(xa_gtyp_or_p(d2))) {
    return al_cons(xa_gtyp_mk_or_in(al_list(d1, d2), al_head(dyn)), dyn);
  } else {
    return al_cons(nullptr, dyn);
  }
}

/// Record operation a (builtin-resolved) call name denotes, or nil.
[[nodiscard]] AlVal xa_gtrec_op_name(auto hn) {
  if (al_truthy(xa_str_in(hn, "get", "map-get"))) {
    return "get";
  } else if (al_truthy(xa_str_in(hn, "get-or", "map-get-or"))) {
    return "get-or";
  } else if (al_truthy(xa_str_in(hn, "has", "map-has"))) {
    return "has";
  } else if (al_truthy(xa_str_in(hn, "put", "map-put"))) {
    return "put";
  } else if (al_truthy(xa_str_in(hn, "del", "map-del"))) {
    return "del";
  } else if (al_truthy(xa_str_in(hn, "len", "map-len"))) {
    return "len";
  } else if (al_equal(hn, "map-keys")) {
    return "keys";
  } else if (al_equal(hn, "map-merge")) {
    return "merge";
  } else {
    return nullptr;
  }
}

/// Arity each record operation takes.
[[nodiscard]] AlVal xa_gtrec_op_arity(auto op) {
  if (al_truthy(xa_str_in(op, "get", "has", "del", "merge"))) {
    return int64_t{2};
  } else if (al_truthy(xa_str_in(op, "get-or", "put"))) {
    return int64_t{3};
  } else {
    return int64_t{1};
  }
}

/// Keyword name a key's type pins (`"sym::host"` -> `":host"`), else nil.
[[nodiscard]] AlVal xa_gtrec_key_lit(auto kt, auto subst) {
  const auto d = xa_gtyp_deref(kt, subst);
  if (al_truthy(xa_sym_lit_p(d)) &&
    (al_len(xa_sym_lit_name(d)) > int64_t{1}) &&
    al_equal(al_at_c<0>(xa_sym_lit_name(d)), int64_t{58})) {
    return xa_sym_lit_name(d);
  } else {
    return nullptr;
  }
}

/// True for an empty map literal `(make-map)` / `(map)` (unshadowed spelling), the start of a literal chain.
[[nodiscard]] AlVal xa_gtrec_empty_map_expr_p(auto e) {
  return al_and(
    al_is_pair(e),
    [&]() -> AlVal {
      return al_and(
        al_is_null(al_tail(e)),
        [&]() -> AlVal {
          return al_and(
            al_is_sym(al_head(e)),
            [&]() -> AlVal {
              return xa_str_in(xa_bi_name(al_str(al_head(e))), "make-map", "map");
            }
          );
        }
      );
    }
  );
}

/// True when a call is a record operation site: a record operation of the right arity whose map argument is a
/// record, or the first `put` of a keyword-key literal chain. `user-p` marks a user definition of the name.
[[nodiscard]] AlVal xa_gtrec_op_site_p(auto hn, auto argc, auto args_orig, auto arg_vals, auto user_p, auto subst) {
  const auto op = xa_gtrec_op_name(xa_bi_name(hn));
  return al_and(
    (!al_is_null(op)),
    [&]() -> AlVal {
      return al_and(
        al_is_null(user_p),
        [&]() -> AlVal {
          return al_and(
            al_equal(argc, xa_gtrec_op_arity(op)),
            [&]() -> AlVal {
              return al_or(
                xa_gtrec_term_p(xa_gtyp_deref(al_head(arg_vals), subst)),
                [&]() -> AlVal {
                  return al_or(
                    al_and(
                      al_equal(op, "merge"),
                      [&]() -> AlVal {
                        return xa_gtrec_term_p(xa_gtyp_deref(al_nth(int64_t{1}, arg_vals), subst));
                      }
                    ),
                    [&]() -> AlVal {
                      return al_and(
                        al_equal(op, "put"),
                        [&]() -> AlVal {
                          return al_and(
                            al_is_pair(args_orig),
                            [&]() -> AlVal {
                              return al_and(
                                xa_gtrec_empty_map_expr_p(al_head(args_orig)),
                                [&]() -> AlVal {
                                  return (!(al_is_null(xa_gtrec_key_lit(al_nth(int64_t{1}, arg_vals), subst))));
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
}

/// Raises a record diagnostic inside function `fn`.
[[nodiscard]] AlVal xa_gtrec_err(auto state, auto msg) {
  throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": ", msg)))));
}

/// `record has no key :k (declared keys: ...)`.
[[nodiscard]] AlVal xa_gtrec_no_key(auto state, auto k, auto fields) {
  return xa_gtrec_err(
    state,
    al_cat("record has no key ", al_cat(k, al_cat(" (declared keys: ", al_cat(xa_rec_join_keys(xa_air_wproof_term_idxs(fields, nullptr), ""), ")"))))
  );
}

/// Value type of a field read: the field type, nullable when the key is optional.
[[nodiscard]] AlVal xa_gtrec_read_type(auto f) {
  if (al_truthy(al_nth(int64_t{1}, f))) {
    return al_nth(int64_t{2}, f);
  } else {
    return xa_gtyp_mk_opt(al_nth(int64_t{2}, f));
  }
}

/// Join of every field's read type plus `acc` (`'none` when nothing joined yet); returns `(type . dyn)`.
[[nodiscard]] AlVal xa_gtrec_join_all(auto fields, auto acc, auto dyn, auto strict_p) {
  if (al_is_null(fields)) {
    return al_cons(al_if(al_eq(acc, al_sym("none")), [&]() { return "nil"; }, [&]() { return acc; }), dyn);
  } else if (al_eq(acc, al_sym("none"))) {
    return xa_gtrec_join_all(al_tail(fields), al_nth(int64_t{2}, al_head(fields)), dyn, strict_p);
  } else {
    const auto jr = xa_gtyp_join2_strict(acc, al_nth(int64_t{2}, al_head(fields)), dyn, strict_p);
    return xa_gtrec_join_all(al_tail(fields), al_head(jr), al_tail(jr), strict_p);
  }
}

/// Keyword names of a closed union of keyword singletons (`(or ':a ':b)`), else nil.
[[nodiscard]] AlVal xa_gtrec_key_union(auto kt, auto subst) {
  const auto d = xa_gtyp_deref(kt, subst);
  const auto ms = xa_sym_members_gen(d);
  if (al_truthy(xa_gtyp_or_p(d)) && al_is_pair(ms)) {
    return xa_gtrec_lit_names(ms, nullptr);
  } else {
    return nullptr;
  }
}

/// Names of singleton members.
[[nodiscard]] AlVal xa_gtrec_lit_names(auto ms, auto acc) {
  if (al_is_null(ms)) {
    return al_reverse(acc);
  } else {
    return xa_gtrec_lit_names(al_tail(ms), al_cons(xa_sym_lit_name(al_head(ms)), acc));
  }
}

/// `get` over a union of keys: the join of the named fields' read types; an undeclared member is an error on a
/// rigid record and contributes `nil` on a literal one.
[[nodiscard]] AlVal xa_gtrec_get_union(auto ks, auto fv, auto acc, auto state, auto dyn) {
  if (al_is_null(ks)) {
    return al_cons(al_if(al_eq(acc, al_sym("none")), [&]() { return "nil"; }, [&]() { return acc; }), dyn);
  } else {
    const auto f = xa_air_opt_bw_head_group(xa_gtrec_f_fields(fv), al_head(ks));
    const auto tp = [&]() -> AlVal {
      if (!al_is_null(f)) {
        return xa_gtrec_read_type(f);
      } else if (al_truthy(xa_gtrec_f_rigid_p(fv))) {
        return xa_gtrec_no_key(state, al_head(ks), xa_gtrec_f_fields(fv));
      } else {
        return "nil";
      }
    }();
    const auto jr = al_if(al_eq(acc, al_sym("none")), [&]() { return al_cons(tp, dyn); }, [&]() { return xa_gtyp_join2_strict(acc, tp, dyn, true); });
    return xa_gtrec_get_union(al_tail(ks), fv, al_head(jr), state, al_tail(jr));
  }
}

/// Types `(get r k)` (Section 4.4).
[[nodiscard]] AlVal xa_gtrec_op_get(auto fv, auto kt, auto state, auto dyn) {
  const auto k = xa_gtrec_key_lit(kt, al_head(dyn));
  const auto ks = al_if(al_is_null(k), [&]() { return xa_gtrec_key_union(kt, al_head(dyn)); }, [&]() { return nullptr; });
  const auto fs = xa_gtrec_f_fields(fv);
  if (!al_is_null(k)) {
    const auto f = xa_air_opt_bw_head_group(fs, k);
    if (!al_is_null(f)) {
      return al_cons(xa_gtrec_read_type(f), dyn);
    } else if (al_truthy(xa_gtrec_f_rigid_p(fv))) {
      return xa_gtrec_no_key(state, k, fs);
    } else {
      return al_cons("nil", dyn);
    }
  } else if (!al_is_null(ks)) {
    return xa_gtrec_get_union(ks, fv, al_sym("none"), state, dyn);
  } else if (al_truthy(xa_gtrec_f_open(fv)) && al_truthy(al_at_c<10>(state))) {
    return xa_gtrec_err(
      state,
      "dynamic-key read of an open record is any, rejected under --strict-types"
    );
  } else if (al_truthy(xa_gtrec_f_open(fv))) {
    return al_cons(nullptr, dyn);
  } else {
    const auto jr = xa_gtrec_join_all(fs, al_sym("none"), dyn, al_at_c<10>(state));
    return al_cons(xa_gtyp_mk_opt(al_head(jr)), al_tail(jr));
  }
}

/// Checks that a value of type `vt` fits field type `ft`, returning the updated dyn or nil. `put` and `get-or` carry
/// no runtime guard, so an unchecked value never fits a record-typed field, and an unknown one never fits a type
/// making an effect claim, a named row or a record inside a container (`xa-gtyp-eff-cast-bad-p`).
[[nodiscard]] AlVal xa_gtrec_fits(auto vt, auto ft, auto dyn) {
  const auto d = xa_gtyp_deref(vt, al_head(dyn));
  if (al_equal(d, "__err__")) {
    return dyn;
  } else if (al_truthy(xa_gtrec_top_rec_p(ft, al_head(dyn))) &&
    al_truthy(xa_gtrec_uncheck_actual_p(vt, al_head(dyn)))) {
    return nullptr;
  } else if (al_is_null(d)) {
    if (al_truthy(xa_gtyp_eff_cast_bad_p(ft, al_head(dyn)))) {
      return nullptr;
    } else {
      return dyn;
    }
  } else {
    const auto ur = xa_gtyp_compat_one(vt, ft, dyn);
    if (al_truthy(al_head(ur))) {
      return al_tail(ur);
    } else {
      return nullptr;
    }
  }
}

/// Types `(get-or r k d)` (Section 4.4): presence-based, the default must fit the field's type on a declared record;
/// on an inferred literal record (pre-Wave-T15 map code such as a `'not-found` sentinel) the two types join.
[[nodiscard]] AlVal xa_gtrec_op_get_or(auto fv, auto kt, auto dt, auto state, auto dyn) {
  const auto k = xa_gtrec_key_lit(kt, al_head(dyn));
  const auto fs = xa_gtrec_f_fields(fv);
  const auto dd = xa_gtyp_deref(dt, al_head(dyn));
  const auto sp = al_at_c<10>(state);
  if (al_is_null(k) && al_truthy(xa_gtrec_f_open(fv)) && al_truthy(sp)) {
    return xa_gtrec_err(
      state,
      "dynamic-key read of an open record is any, rejected under --strict-types"
    );
  } else if (al_is_null(k)) {
    if (al_truthy(xa_gtrec_f_open(fv))) {
      return al_cons(nullptr, dyn);
    } else {
      return xa_gtrec_join_all(fs, dt, dyn, sp);
    }
  } else if (al_is_null(xa_air_opt_bw_head_group(fs, k))) {
    if (al_truthy(xa_gtrec_f_rigid_p(fv))) {
      return xa_gtrec_no_key(state, k, fs);
    } else {
      return al_cons(dt, dyn);
    }
  } else {
    const auto f = xa_air_opt_bw_head_group(fs, k);
    const auto ft = al_nth(int64_t{2}, f);
    const auto fit = al_if(al_equal(dd, "nil"), [&]() { return dyn; }, [&]() { return xa_gtrec_fits(dt, ft, dyn); });
    if (al_is_null(al_nth(int64_t{1}, f)) && al_truthy(xa_gtyp_ja_wash_p(dt, ft, al_head(dyn)))) {
      return xa_gtyp_join2_strict(xa_gtrec_read_type(f), dt, dyn, sp);
    } else if (al_is_null(fit) &&
      al_is_null(xa_gtrec_f_rigid_p(fv)) &&
      al_is_null(xa_gtyp_eff_cast_bad_p(ft, al_head(dyn)))) {
      return xa_gtyp_join2_strict(xa_gtrec_read_type(f), dt, dyn, sp);
    } else if (al_is_null(fit)) {
      return xa_gtrec_err(
        state,
        al_cat("default for record key ", al_cat(k, al_cat(" expects ", al_cat(xa_gtyp_fmt_eval(ft, al_head(dyn), nullptr), al_cat(", got ", xa_gtyp_fmt_eval(dt, al_head(dyn), nullptr))))))
      );
    } else if (al_equal(dd, "nil") && al_is_null(al_nth(int64_t{1}, f))) {
      return al_cons(xa_gtyp_mk_opt(ft), fit);
    } else {
      return al_cons(ft, fit);
    }
  }
}

/// `record key :k expects T, got V`.
[[nodiscard]] AlVal xa_gtrec_bad_val(auto state, auto k, auto ft, auto vt, auto subst) {
  return xa_gtrec_err(
    state,
    al_cat("record key ", al_cat(k, al_cat(" expects ", al_cat(xa_gtyp_fmt_eval(ft, subst, nullptr), al_cat(", got ", xa_gtyp_fmt_eval(vt, subst, nullptr))))))
  );
}

/// Checks `put` of value type `vt` into every named key of a rigid record (a literal or a union key).
[[nodiscard]] AlVal xa_gtrec_put_rigid_keys(auto ks, auto fv, auto vt, auto state, auto dyn) {
  if (al_is_null(ks)) {
    return dyn;
  } else {
    const auto f = xa_air_opt_bw_head_group(xa_gtrec_f_fields(fv), al_head(ks));
    if (al_is_null(f)) {
      return xa_gtrec_no_key(state, al_head(ks), xa_gtrec_f_fields(fv));
    } else {
      const auto d1 = xa_gtrec_fits(vt, al_nth(int64_t{2}, f), dyn);
      if (al_is_null(d1)) {
        return xa_gtrec_bad_val(state, al_head(ks), al_nth(int64_t{2}, f), vt, al_head(dyn));
      } else {
        return xa_gtrec_put_rigid_keys(al_tail(ks), fv, vt, state, d1);
      }
    }
  }
}

/// Map type a literal record widens to once a non-literal key is written: `(map (K join sym) (V join fields))`.
[[nodiscard]] AlVal xa_gtrec_widen_map(auto fs, auto kt, auto vt, auto dyn, auto strict_p) {
  if (al_truthy(xa_gtrec_neg_claim_p(fs, al_head(dyn)))) {
    throw std::runtime_error(al_str("Type error: a record whose fields make a negative effect claim cannot widen to a map"));
  } else {
    const auto jk = xa_gtyp_join2_strict(kt, "sym", dyn, strict_p);
    const auto jv = al_if(al_eq(vt, al_sym("none")), [&]() { return xa_gtrec_join_all(fs, al_sym("none"), al_tail(jk), strict_p); }, [&]() { return xa_gtrec_join_all(fs, vt, al_tail(jk), strict_p); });
    return al_cons(al_list("g", "map", al_list(al_head(jk), al_head(jv))), al_tail(jv));
  }
}

/// Types `(put r k v)` (Section 4.4): rigid records keep their type and check the value; literal records grow or
/// replace the field; a non-literal key widens a literal record to a map.
[[nodiscard]] AlVal xa_gtrec_op_put(auto t0, auto fv, auto kt, auto vt, auto state, auto dyn) {
  const auto k = xa_gtrec_key_lit(kt, al_head(dyn));
  const auto ks = al_if(al_is_null(k), [&]() { return xa_gtrec_key_union(kt, al_head(dyn)); }, [&]() { return al_list(k); });
  const auto pv = xa_gtyp_primary_type(vt, al_head(dyn));
  if (al_truthy(xa_gtrec_f_rigid_p(fv))) {
    if (al_is_null(ks)) {
      return xa_gtrec_err(
        state,
        al_cat("put on a record needs a declared key, got ", xa_gtyp_fmt_eval(kt, al_head(dyn), nullptr))
      );
    } else {
      return al_cons(xa_gtyp_resolve_eval(t0, al_head(dyn), nullptr), xa_gtrec_put_rigid_keys(ks, fv, pv, state, dyn));
    }
  } else if (!al_is_null(k)) {
    return al_cons(xa_gtrec_mk(
      xa_gtrec_field_put(xa_gtrec_f_fields(fv), k, true, pv, nullptr),
      al_nth(int64_t{1}, fv),
      al_nth(int64_t{2}, fv),
      al_nth(int64_t{3}, fv)
    ), dyn);
  } else {
    return xa_gtrec_widen_map(xa_gtrec_f_fields(fv), kt, pv, dyn, al_at_c<10>(state));
  }
}

/// Types `(del r k)` (Section 4.4): a rigid record may drop only an optional declared key; a literal record removes
/// the field functionally.
[[nodiscard]] AlVal xa_gtrec_op_del(auto t0, auto fv, auto kt, auto state, auto dyn) {
  const auto k = xa_gtrec_key_lit(kt, al_head(dyn));
  const auto fs = xa_gtrec_f_fields(fv);
  const auto f = al_if(al_is_null(k), [&]() { return nullptr; }, [&]() { return xa_air_opt_bw_head_group(fs, k); });
  if (al_is_null(k) && al_truthy(xa_gtrec_f_rigid_p(fv))) {
    return xa_gtrec_err(
      state,
      al_cat("del on a record needs a declared key, got ", xa_gtyp_fmt_eval(kt, al_head(dyn), nullptr))
    );
  } else if (al_is_null(k)) {
    return xa_gtrec_widen_map(fs, kt, al_sym("none"), dyn, al_at_c<10>(state));
  } else if (al_is_null(f) && al_truthy(xa_gtrec_f_rigid_p(fv))) {
    return xa_gtrec_no_key(state, k, fs);
  } else if (al_is_null(f)) {
    return al_cons(t0, dyn);
  } else if (al_truthy(xa_gtrec_f_rigid_p(fv)) && al_eq(al_nth(int64_t{1}, f), al_sym("has"))) {
    return al_cons(xa_gtrec_mk(
      xa_gtrec_field_put(fs, k, nullptr, al_nth(int64_t{2}, f), nullptr),
      al_nth(int64_t{1}, fv),
      al_nth(int64_t{2}, fv),
      al_nth(int64_t{3}, fv)
    ), dyn);
  } else if (al_truthy(xa_gtrec_f_rigid_p(fv))) {
    if (al_truthy(al_nth(int64_t{1}, f))) {
      return xa_gtrec_err(state, al_cat("cannot delete required record key ", k));
    } else {
      return al_cons(xa_gtyp_resolve_eval(t0, al_head(dyn), nullptr), dyn);
    }
  } else {
    return al_cons(xa_gtrec_mk(
      xa_gtrec_field_del(fs, k, nullptr),
      al_nth(int64_t{1}, fv),
      al_nth(int64_t{2}, fv),
      al_nth(int64_t{3}, fv)
    ), dyn);
  }
}

/// Singleton key types of a field list.
[[nodiscard]] AlVal xa_gtrec_key_types(auto fields, auto acc) {
  if (al_is_null(fields)) {
    return al_reverse(acc);
  } else {
    return xa_gtrec_key_types(al_tail(fields), al_cons(xa_sym_mk(al_head(al_head(fields))), acc));
  }
}

/// Types `(map-keys r)`: a closed record lists the closed union of its keys (marked inferred for a literal record,
/// so the Wave-T12 open-dispatch rule applies under a catch-all); an open record lists `any`.
[[nodiscard]] AlVal xa_gtrec_op_keys(auto fv, auto dyn) {
  if (al_truthy(xa_gtrec_f_open(fv))) {
    return al_cons(al_list("g", "list", al_list(nullptr)), dyn);
  } else if (al_is_null(xa_gtrec_f_fields(fv))) {
    return al_cons("nil", dyn);
  } else {
    return al_cons(al_list(
      "g",
      "list",
      al_list(
        xa_gtyp_mk_or_k(
          xa_gtrec_key_types(xa_gtrec_f_fields(fv), nullptr),
          al_if(al_truthy(xa_gtrec_f_rigid_p(fv)), [&]() { return nullptr; }, [&]() { return al_sym("inf"); })
        )
      )
    ), dyn);
  }
}

/// Merges two closed records' fields (Section 4.4): a key in one side keeps that side's field; in both with a
/// required right field takes the right field; with an optional right field joins both value types and is
/// required iff it is required in either input.
[[nodiscard]] AlVal xa_gtrec_merge_closed(auto as, auto bs, auto dyn, auto acc) {
  if (al_is_null(as) && al_is_null(bs)) {
    return al_cons(al_reverse(acc), dyn);
  } else if (al_is_null(bs) ||
    ((!al_is_null(as)) && al_truthy(xa_rec_str_lt(al_head(al_head(as)), al_head(al_head(bs)))))) {
    return xa_gtrec_merge_closed(al_tail(as), bs, dyn, al_cons(al_head(as), acc));
  } else if (al_is_null(as) || al_truthy(xa_rec_str_lt(al_head(al_head(bs)), al_head(al_head(as))))) {
    return xa_gtrec_merge_closed(as, al_tail(bs), dyn, al_cons(al_head(bs), acc));
  } else if (al_truthy(al_nth(int64_t{1}, al_head(bs)))) {
    return xa_gtrec_merge_closed(al_tail(as), al_tail(bs), dyn, al_cons(al_head(bs), acc));
  } else {
    const auto jr = xa_gtyp_join2_strict(
      al_nth(int64_t{2}, al_head(as)),
      al_nth(int64_t{2}, al_head(bs)),
      dyn,
      true
    );
    return xa_gtrec_merge_closed(
      al_tail(as),
      al_tail(bs),
      al_tail(jr),
      al_cons(al_list(al_head(al_head(as)), al_nth(int64_t{1}, al_head(as)), al_head(jr)), acc)
    );
  }
}

/// True when every optional key of `bs` is already declared in `as` (so merging closed `bs` onto open `as`
/// cannot expose an untyped extra key from `as` under an optional field of `bs`).
[[nodiscard]] AlVal xa_gtrec_opt_in_fields_p(auto bs, auto as) {
  if (al_is_null(bs)) {
    return true;
  } else if (al_truthy(al_nth(int64_t{1}, al_head(bs))) ||
    (!(al_is_null(xa_air_opt_bw_head_group(as, al_head(al_head(bs))))))) {
    return xa_gtrec_opt_in_fields_p(al_tail(bs), as);
  } else {
    return nullptr;
  }
}

/// Types `(map-merge r1 r2)`: two closed records merge per key; an open left record merged with a closed right
/// record (whose optional keys are all declared on the left) stays an open record; otherwise delegates to
/// `xa-gtrec-merge-widen`.
[[nodiscard]] AlVal xa_gtrec_op_merge(auto t1, auto t2, auto state, auto dyn) {
  const auto d1 = xa_gtyp_deref(t1, al_head(dyn));
  const auto d2 = xa_gtyp_deref(t2, al_head(dyn));
  if (al_truthy(xa_gtrec_term_p(d1)) && al_truthy(xa_gtrec_term_p(d2))) {
    const auto f1 = xa_gtrec_flat(d1, al_head(dyn));
    const auto f2 = xa_gtrec_flat(d2, al_head(dyn));
    const auto o1 = xa_gtrec_f_open(f1);
    const auto o2 = xa_gtrec_f_open(f2);
    if (al_is_null(o1) && al_is_null(o2)) {
      const auto mr = xa_gtrec_merge_closed(xa_gtrec_f_fields(f1), xa_gtrec_f_fields(f2), dyn, nullptr);
      return al_cons(xa_gtrec_mk(
        al_head(mr),
        nullptr,
        nullptr,
        al_if((al_truthy(xa_gtrec_f_rigid_p(f1)) && al_truthy(xa_gtrec_f_rigid_p(f2))), [&]() { return xa_gtrec_rigid(); }, [&]() { return xa_gtrec_lit(); })
      ), al_tail(mr));
    } else if (al_is_null(o2) &&
      al_truthy(xa_gtrec_opt_in_fields_p(xa_gtrec_f_fields(f2), xa_gtrec_f_fields(f1)))) {
      const auto mr = xa_gtrec_merge_closed(xa_gtrec_f_fields(f1), xa_gtrec_f_fields(f2), dyn, nullptr);
      return al_cons(xa_gtrec_mk(al_head(mr), true, nullptr, xa_gtrec_rigid()), al_tail(mr));
    } else {
      return xa_gtrec_merge_widen(d1, d2, state, dyn);
    }
  } else {
    return xa_gtrec_merge_widen(d1, d2, state, dyn);
  }
}

/// `map-merge` fallback when operands are not a closed-record merge: merges a closed record with a typed/inferred
/// map cleanly, preserves negative-claim checks, and forbids widening records to untyped `map` under `--strict-types`.
[[nodiscard]] AlVal xa_gtrec_merge_widen(auto d1, auto d2, auto state, auto dyn) {
  const auto strict_p = al_at_c<10>(state);
  if ((al_truthy(xa_gtrec_term_p(d1)) &&
      al_truthy(xa_gtrec_neg_claim_p(xa_gtrec_f_fields(xa_gtrec_flat(d1, al_head(dyn))), al_head(dyn)))) ||
    (al_truthy(xa_gtrec_term_p(d2)) &&
      al_truthy(xa_gtrec_neg_claim_p(xa_gtrec_f_fields(xa_gtrec_flat(d2, al_head(dyn))), al_head(dyn))))) {
    throw std::runtime_error(al_str("Type error: a record whose fields make a negative effect claim cannot widen to a map"));
  } else if (al_truthy(xa_gtrec_term_p(d1)) &&
    al_is_pair(d2) &&
    al_truthy(xa_str_in(al_head(d2), "g", "m")) &&
    al_equal(al_nth(int64_t{1}, d2), "map") &&
    al_equal(xa_list_len(al_nth(int64_t{2}, d2)), int64_t{2})) {
    const auto rm = xa_gtyp_rec_merge_map(d1, d2, dyn, strict_p);
    if (!al_is_null(rm)) {
      return rm;
    } else if (al_truthy(strict_p)) {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), ": map-merge cannot widen open record to untyped map under --strict-types"))));
    } else {
      return al_cons("map", dyn);
    }
  } else if (al_truthy(xa_gtrec_term_p(d2)) &&
    al_is_pair(d1) &&
    al_truthy(xa_str_in(al_head(d1), "g", "m")) &&
    al_equal(al_nth(int64_t{1}, d1), "map") &&
    al_equal(xa_list_len(al_nth(int64_t{2}, d1)), int64_t{2})) {
    const auto rm = xa_gtyp_rec_merge_map(d2, d1, dyn, strict_p);
    if (!al_is_null(rm)) {
      return rm;
    } else if (al_truthy(strict_p)) {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), ": map-merge cannot widen open record to untyped map under --strict-types"))));
    } else {
      return al_cons("map", dyn);
    }
  } else if (al_truthy(strict_p)) {
    throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), ": map-merge cannot widen open record to untyped map under --strict-types"))));
  } else {
    return al_cons("map", dyn);
  }
}

/// Type a unification variable binds to for actual `t1`: a closed literal record (inferred from `(map ':k v ...)`)
/// widens to `(map sym V)` like the map literal it replaces, so generic code over keyword maps (`(pick (map ':a 1)
/// (map ':b 2))`, a fold accumulator) keeps typing as before Wave-T15; declared records and negative claims stay.
[[nodiscard]] AlVal xa_gtrec_bind_widen(auto t1, auto subst) {
  if (al_is_null(xa_gtrec_term_p(t1))) {
    return t1;
  } else {
    const auto fv = xa_gtrec_flat(t1, subst);
    if (al_truthy(xa_gtrec_f_rigid_p(fv)) ||
      al_truthy(xa_gtrec_f_open(fv)) ||
      al_truthy(xa_gtrec_neg_claim_p(xa_gtrec_f_fields(fv), subst))) {
      return t1;
    } else {
      const auto ct = xa_gtrec_common_type(xa_gtrec_f_fields(fv), subst, al_sym("none"));
      return al_list(
        "g",
        "map",
        al_list(
          "sym",
          al_if(al_eq(ct, al_sym("none")), [&]() { return nullptr; }, [&]() { return ct; })
        )
      );
    }
  }
}

/// Types a record operation site (`xa-gtrec-op-site-p`); returns `(type . dyn)`. The first `put` of a literal
/// chain `(map ':k v ...)` starts a closed literal record.
[[nodiscard]] AlVal xa_gtrec_op(auto hn, [[maybe_unused]] auto args_orig, auto arg_vals, auto state, auto dyn) {
  const auto op = xa_gtrec_op_name(xa_bi_name(hn));
  const auto t0 = xa_gtyp_deref(al_head(arg_vals), al_head(dyn));
  if (al_equal(op, "merge")) {
    return xa_gtrec_op_merge(
      al_nth(int64_t{0}, arg_vals),
      al_nth(int64_t{1}, arg_vals),
      state,
      dyn
    );
  } else if (al_equal(op, "put") && al_is_null(xa_gtrec_term_p(t0))) {
    return al_cons(xa_gtrec_mk(
      al_list(
        al_list(
          xa_gtrec_key_lit(al_nth(int64_t{1}, arg_vals), al_head(dyn)),
          true,
          xa_gtyp_primary_type(al_nth(int64_t{2}, arg_vals), al_head(dyn))
        )
      ),
      nullptr,
      nullptr,
      xa_gtrec_lit()
    ), dyn);
  } else {
    const auto fv = xa_gtrec_flat(t0, al_head(dyn));
    if (al_equal(op, "get")) {
      return xa_gtrec_op_get(fv, al_nth(int64_t{1}, arg_vals), state, dyn);
    } else if (al_equal(op, "get-or")) {
      return xa_gtrec_op_get_or(
        fv,
        al_nth(int64_t{1}, arg_vals),
        al_nth(int64_t{2}, arg_vals),
        state,
        dyn
      );
    } else if (al_equal(op, "has")) {
      return al_cons("bool", dyn);
    } else if (al_equal(op, "put")) {
      return xa_gtrec_op_put(
        t0,
        fv,
        al_nth(int64_t{1}, arg_vals),
        al_nth(int64_t{2}, arg_vals),
        state,
        dyn
      );
    } else if (al_equal(op, "del")) {
      return xa_gtrec_op_del(t0, fv, al_nth(int64_t{1}, arg_vals), state, dyn);
    } else if (al_equal(op, "len")) {
      return al_cons("i64", dyn);
    } else {
      return xa_gtrec_op_keys(fv, dyn);
    }
  }
}

/// `has` narrowing (Section 4.4.1): in the true branch of `(has r ':k)` on a local record `r`, an optional `:k`
/// becomes required (tagged `'has`, so `del` may still drop it). Returns the narrowed type, or nil when nothing narrows.
[[nodiscard]] AlVal xa_gtrec_narrow_has(auto cur, auto k, auto subst) {
  const auto d = xa_gtyp_deref(cur, subst);
  if (al_is_null(xa_gtrec_term_p(d))) {
    return nullptr;
  } else {
    const auto fv = xa_gtrec_flat(d, subst);
    const auto f = xa_air_opt_bw_head_group(xa_gtrec_f_fields(fv), k);
    if (al_is_null(f) || al_truthy(al_nth(int64_t{1}, f))) {
      return nullptr;
    } else {
      return xa_gtrec_mk(
        xa_gtrec_field_put(
          xa_gtrec_f_fields(fv),
          k,
          al_sym("has"),
          al_nth(int64_t{2}, f),
          nullptr
        ),
        al_nth(int64_t{1}, fv),
        al_nth(int64_t{2}, fv),
        al_nth(int64_t{3}, fv)
      );
    }
  }
}

/// Formats the fields of a record for diagnostics (`(:host str) (:timeout :opt i64)`).
[[nodiscard]] AlVal xa_gtrec_fmt_fields(auto fields, auto subst, auto acc) {
  if (al_is_null(fields)) {
    return acc;
  } else {
    const auto f = al_head(fields);
    const auto s = al_cat("(", al_cat(al_head(f), al_cat((al_truthy(al_nth(int64_t{1}, f)) ? " " : " :opt "), al_cat(xa_gtyp_fmt_eval(al_nth(int64_t{2}, f), subst, nullptr), ")"))));
    return xa_gtrec_fmt_fields(
      al_tail(fields),
      subst,
      al_if(al_equal(acc, ""), [&]() { return s; }, [&]() { return al_cat(acc, al_cat(" ", s)); })
    );
  }
}

/// Surface spelling of a record term (`(record (:host str) (:port i64) &open)`).
[[nodiscard]] AlVal xa_gtrec_fmt(auto t0, auto subst) {
  const auto fv = xa_gtrec_flat(t0, subst);
  const auto body = xa_gtrec_fmt_fields(xa_gtrec_f_fields(fv), subst, "");
  const auto tail = [&]() -> AlVal {
    if (!al_is_null(xa_gtrec_f_row(fv))) {
      return al_cat("&open ", xa_gtrec_row_name(xa_gtrec_f_row(fv)));
    } else if (al_truthy(xa_gtrec_f_open(fv))) {
      return "&open";
    } else {
      return "";
    }
  }();
  return al_cat("(record", al_cat(al_if(al_equal(body, ""), [&]() { return ""; }, [&]() { return al_cat(" ", body); }), al_cat(al_if(al_equal(tail, ""), [&]() { return ""; }, [&]() { return al_cat(" ", tail); }), ")")));
}

/// First field type mismatch between paired actual/expected field types, as a `record key :k expects ...` message.
[[nodiscard]] AlVal xa_gtrec_why_pairs(auto as, auto es, auto subst) {
  if (al_is_null(as) || al_is_null(es)) {
    return nullptr;
  } else if (al_truthy(xa_rec_str_lt(al_head(al_head(as)), al_head(al_head(es))))) {
    return xa_gtrec_why_pairs(al_tail(as), es, subst);
  } else if (al_truthy(xa_rec_str_lt(al_head(al_head(es)), al_head(al_head(as))))) {
    return xa_gtrec_why_pairs(as, al_tail(es), subst);
  } else if (al_is_null(al_head(xa_gtyp_unify_loop(
    al_list(al_cons(al_nth(int64_t{2}, al_head(as)), al_nth(int64_t{2}, al_head(es)))),
    subst
  )))) {
    return al_or(
      xa_gtrec_why(al_nth(int64_t{2}, al_head(as)), al_nth(int64_t{2}, al_head(es)), subst),
      [&]() -> AlVal {
        return al_cat("record key ", al_cat(al_head(al_head(es)), al_cat(" expects ", al_cat(xa_gtyp_fmt_eval(al_nth(int64_t{2}, al_head(es)), subst, nullptr), al_cat(", got ", xa_gtyp_fmt_eval(al_nth(int64_t{2}, al_head(as)), subst, nullptr))))));
      }
    );
  } else {
    return xa_gtrec_why_pairs(al_tail(as), al_tail(es), subst);
  }
}

/// First required expected field missing from the actual, or an optional one an open actual cannot rule out.
[[nodiscard]] AlVal xa_gtrec_why_missing(auto missing, auto a_open) {
  if (al_is_null(missing)) {
    return nullptr;
  } else if (al_truthy(al_nth(int64_t{1}, al_head(missing)))) {
    return al_cat("record is missing required key ", al_head(al_head(missing)));
  } else if (al_truthy(a_open)) {
    return al_cat("open record may hold key ", al_cat(al_head(al_head(missing)), " at another type"));
  } else {
    return xa_gtrec_why_missing(al_tail(missing), a_open);
  }
}

/// First expected required key that is only optional in the actual.
[[nodiscard]] AlVal xa_gtrec_why_optreq(auto as, auto es) {
  if (al_is_null(as) || al_is_null(es)) {
    return nullptr;
  } else if (al_truthy(xa_rec_str_lt(al_head(al_head(as)), al_head(al_head(es))))) {
    return xa_gtrec_why_optreq(al_tail(as), es);
  } else if (al_truthy(xa_rec_str_lt(al_head(al_head(es)), al_head(al_head(as))))) {
    return xa_gtrec_why_optreq(as, al_tail(es));
  } else if (al_truthy(al_nth(int64_t{1}, al_head(es))) && al_is_null(al_nth(int64_t{1}, al_head(as)))) {
    return al_cat("optional record key ", al_cat(al_head(al_head(as)), al_cat(" cannot satisfy required key ", al_head(al_head(es)))));
  } else {
    return xa_gtrec_why_optreq(al_tail(as), al_tail(es));
  }
}

/// Explanation of why actual record `fa` does not fit expected record `fe`, or nil.
[[nodiscard]] AlVal xa_gtrec_why_rr(auto fa, auto fe, auto subst) {
  const auto c = xa_gtrec_cmp(
    xa_gtrec_f_fields(fa),
    xa_gtrec_f_fields(fe),
    true,
    nullptr,
    nullptr,
    nullptr
  );
  const auto a_open = xa_gtrec_f_open(fa);
  return al_or(
    xa_gtrec_why_optreq(xa_gtrec_f_fields(fa), xa_gtrec_f_fields(fe)),
    [&]() -> AlVal {
      return al_or(
        xa_gtrec_why_missing(al_nth(int64_t{3}, c), a_open),
        [&]() -> AlVal {
          return al_or(
            al_if((al_is_null(xa_gtrec_f_open(fe)) && al_is_pair(al_nth(int64_t{2}, c))), [&]() { return al_cat("closed record does not accept key ", al_head(al_head(al_nth(int64_t{2}, c)))); }, [&]() { return nullptr; }),
            [&]() -> AlVal {
              return al_or(
                al_if((al_is_null(xa_gtrec_f_open(fe)) && al_truthy(a_open)), [&]() { return al_cat("open record ", al_cat(xa_gtrec_fmt(xa_gtrec_of_flat(fa), subst), " does not fit a closed record")); }, [&]() { return nullptr; }),
                [&]() -> AlVal {
                  return al_or(
                    [&]() -> AlVal {
                      if (al_is_pair(xa_gtrec_f_row(fe)) &&
                        al_equal(al_head(xa_gtrec_f_row(fe)), "tp") &&
                        al_is_pair(al_nth(int64_t{2}, c))) {
                        return al_cat("row ", al_cat(xa_gtrec_row_name(xa_gtrec_f_row(fe)), al_cat(" is rigid and absorbs no key; got ", al_head(al_head(al_nth(int64_t{2}, c))))));
                      } else {
                        return nullptr;
                      }
                    }(),
                    [&]() -> AlVal {
                      return al_or(
                        xa_gtrec_why_neg_extra(al_nth(int64_t{2}, c), subst),
                        [&]() -> AlVal {
                          return xa_gtrec_why_pairs(xa_gtrec_f_fields(fa), xa_gtrec_f_fields(fe), subst);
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

/// First extra actual field owing a negative effect claim, which an open expected record or row would forget.
[[nodiscard]] AlVal xa_gtrec_why_neg_extra(auto extra, auto subst) {
  if (al_is_null(extra)) {
    return nullptr;
  } else if (al_truthy(xa_gtyp_eff_claim_neg_p(al_nth(int64_t{2}, al_head(extra)), subst))) {
    return al_cat("record key ", al_cat(al_head(al_head(extra)), " carries a negative effect claim and cannot be forgotten by an open record or row"));
  } else {
    return xa_gtrec_why_neg_extra(al_tail(extra), subst);
  }
}

/// Explanation of a record-related mismatch between an actual and an expected type (or nil when neither side is a
/// record): missing / extra / optional keys, wrong field types, and maps that prove no record key.
[[nodiscard]] AlVal xa_gtrec_why(auto ta, auto te, auto subst) {
  const auto a = xa_gtyp_deref(ta, subst);
  const auto e = xa_gtyp_deref(te, subst);
  if (al_is_pair(e) &&
    al_equal(al_head(e), "?") &&
    al_truthy(xa_gtrec_term_p(xa_gtyp_deref(al_nth(int64_t{1}, e), subst)))) {
    return xa_gtrec_why(a, al_nth(int64_t{1}, e), subst);
  } else if (al_truthy(xa_gtrec_term_p(a)) && al_truthy(xa_gtrec_term_p(e))) {
    return xa_gtrec_why_rr(xa_gtrec_flat(a, subst), xa_gtrec_flat(e, subst), subst);
  } else if (al_truthy(xa_gtrec_term_p(e)) &&
    al_is_pair(a) &&
    (al_equal(al_head(a), "g") || al_equal(al_head(a), "m")) &&
    al_equal(al_nth(int64_t{1}, a), "map")) {
    return al_cat(xa_gtyp_fmt_eval(a, subst, nullptr), al_cat(" does not prove the keys of ", xa_gtrec_fmt(e, subst)));
  } else if (al_truthy(xa_gtrec_term_p(a)) &&
    al_truthy(xa_gtrec_neg_claim_p(xa_gtrec_f_fields(xa_gtrec_flat(a, subst)), subst))) {
    return al_cat("record ", al_cat(xa_gtrec_fmt(a, subst), " carries a negative effect claim and cannot widen to a map"));
  } else {
    return nullptr;
  }
}

/// Raises the precise record mismatch message for an actual/expected pair when one applies (prefixed by the
/// checker's usual `Type error in <fn>:`), else returns nil so the caller raises its generic mismatch.
[[nodiscard]] AlVal xa_gtrec_raise_why(auto state, auto ta, auto te, auto subst) {
  const auto w = xa_gtrec_why(ta, te, subst);
  if (al_is_null(w)) {
    return nullptr;
  } else {
    return xa_gtrec_err(state, w);
  }
}

/// Rebinds local `vnm` to its `has`-narrowed record type in `env` (unchanged when nothing narrows).
[[nodiscard]] AlVal xa_gtrec_narrow_has_env(auto vnm, auto k, auto env, auto dyn) {
  const auto hit = xa_avl_get(vnm, al_head(env));
  if (al_is_null(hit)) {
    return env;
  } else {
    const auto nt = xa_gtrec_narrow_has(al_tail(hit), k, al_head(dyn));
    if (al_is_null(nt)) {
      return env;
    } else {
      return xa_gtyp_env_put(vnm, nt, env);
    }
  }
}

/// True when `fs` does not statically rule out a tag-5 PTW packed-vector / strbuf container.
// local
[[nodiscard]] AlVal xa_air_ptw_param_facts_ok_p(auto fs) {
  if (al_is_null(fs)) {
    return true;
  } else {
    const auto f = al_head(fs);
    if (al_equal(al_str(f), "fix") || al_equal(al_str(f), "non-ptr")) {
      return nullptr;
    } else if (al_is_pair(f) &&
      al_equal(al_str(al_head(f)), "tag") &&
      al_is_pair(al_tail(f)) &&
      (!(al_nth(int64_t{1}, f) == int64_t{5}))) {
      return nullptr;
    } else if (al_is_pair(f) && al_equal(al_str(al_head(f)), "kind") && al_is_pair(al_tail(f))) {
      const auto k = al_str(al_nth(int64_t{1}, f));
      if (al_equal(k, "f64-vec") ||
        al_equal(k, "f32-vec") ||
        al_equal(k, "i64-vec") ||
        al_equal(k, "i32-vec") ||
        al_equal(k, "u8-vec") ||
        al_equal(k, "strbuf")) {
        return xa_air_ptw_param_facts_ok_p(al_tail(fs));
      } else {
        return nullptr;
      }
    } else {
      return xa_air_ptw_param_facts_ok_p(al_tail(fs));
    }
  }
}

/// True when fact list `fs` carries an explicit packed-vector `(kind ...)` fact.
// local
[[nodiscard]] AlVal xa_air_ptw_param_has_pvec_kind_p(auto fs) {
  if (al_is_null(fs)) {
    return nullptr;
  } else if (al_is_pair(al_head(fs)) &&
    al_equal(al_str(al_head(al_head(fs))), "kind") &&
    al_is_pair(al_tail(al_head(fs)))) {
    const auto k = al_str(al_nth(int64_t{1}, al_head(fs)));
    return (al_equal(k, "f64-vec") ||
      al_equal(k, "f32-vec") ||
      al_equal(k, "i64-vec") ||
      al_equal(k, "i32-vec") ||
      al_equal(k, "u8-vec") ||
      al_equal(k, "strbuf"));
  } else {
    return xa_air_ptw_param_has_pvec_kind_p(al_tail(fs));
  }
}

/// Partition eligible `val` params into `(kind-annotated-rev . unannotated-rev)` in parameter order.
// local
[[nodiscard]] AlVal xa_air_ptw_pick_part(auto params, int64_t idx, auto kacc, auto uacc) {
  if (al_is_null(params)) {
    return al_cons(al_reverse(kacc), al_reverse(uacc));
  } else {
    const auto p = al_head(params);
    const auto fs = xa_air_v_param_facts(p);
    const auto ok = al_and(
      al_equal(al_str(xa_air_v_param_type(p)), "val"),
      [&]() -> AlVal {
        return xa_air_ptw_param_facts_ok_p(fs);
      }
    );
    if (!al_truthy(ok)) {
      return xa_air_ptw_pick_part(al_tail(params), al_fx_add(idx, int64_t{1}), kacc, uacc);
    } else {
      const auto ent = al_cons(idx, xa_air_v_param_name(p));
      if (al_truthy(xa_air_ptw_param_has_pvec_kind_p(fs))) {
        return xa_air_ptw_pick_part(
          al_tail(params),
          al_fx_add(idx, int64_t{1}),
          al_cons(ent, kacc),
          uacc
        );
      } else {
        return xa_air_ptw_pick_part(
          al_tail(params),
          al_fx_add(idx, int64_t{1}),
          kacc,
          al_cons(ent, uacc)
        );
      }
    }
  }
}

/// Merge two ascending-by-index param lists `a` and `b` in ascending parameter-index order.
// local
[[nodiscard]] AlVal xa_air_ptw_pick_merge(auto a, auto b, auto acc) {
  if (al_is_null(a)) {
    return xa_rev_prepend(acc, b);
  } else if (al_is_null(b)) {
    return xa_rev_prepend(acc, a);
  } else if (al_head(al_head(a)) < al_head(al_head(b))) {
    return xa_air_ptw_pick_merge(al_tail(a), b, al_cons(al_head(a), acc));
  } else {
    return xa_air_ptw_pick_merge(a, al_tail(b), al_cons(al_head(b), acc));
  }
}

/// Multi-param PTW param picker: prioritizes explicit packed-vector `(kind ...)` params over unannotated `val` params
/// (such as `bool`) before applying `limit`, keeping the selected list in ascending parameter-index order.
[[nodiscard]] AlVal xa_air_ptw_pick_params(auto params, auto idx, auto limit, auto acc) {
  (void)(acc);
  const auto pr = xa_air_ptw_pick_part(params, al_narrow<int64_t>(idx), nullptr, nullptr);
  const auto ks = xa_air_ptw_take_n(al_head(pr), limit, nullptr);
  const auto rem = al_fx_sub(limit, xa_list_len(ks));
  const auto us = al_if((rem > int64_t{0}), [&]() { return xa_air_ptw_take_n(al_tail(pr), rem, nullptr); }, [&]() { return nullptr; });
  return xa_air_ptw_pick_merge(ks, us, nullptr);
}

/// Extract kind symbol and object-provenance root from a PTW state entry `(kind . root)` (or nil).
[[nodiscard]] AlVal xa_air_ptw_vk(auto v) {
  if (al_is_pair(v)) {
    return al_head(v);
  } else {
    return v;
  }
}

[[nodiscard]] AlVal xa_air_ptw_vroot(auto v) {
  if (al_is_pair(v)) {
    return al_tail(v);
  } else {
    return nullptr;
  }
}

/// Lattice meet of two PTW entries `(kind . root)`: keeps kind when equal, and keeps root only when equal & non-nil.
[[nodiscard]] AlVal xa_air_ptw_meet_val(auto v1, auto v2) {
  const auto k1 = xa_air_ptw_vk(v1);
  const auto k2 = xa_air_ptw_vk(v2);
  if (al_is_null(k1) || (!(al_eq(k1, k2)))) {
    return nullptr;
  } else {
    const auto r1 = xa_air_ptw_vroot(v1);
    const auto r2 = xa_air_ptw_vroot(v2);
    return al_cons(k1, al_if(((!al_is_null(r1)) && al_equal(r1, r2)), [&]() { return r1; }, [&]() { return nullptr; }));
  }
}

/// Resolve the required PTW kind symbol for param index `pidx` from either a single kind symbol or a `pidx -> kind` map.
[[nodiscard]] AlVal xa_air_ptw_param_kind(auto sk, auto pidx) {
  if (al_is_null(sk)) {
    return nullptr;
  } else if (al_is_sym(sk) && al_truthy(xa_air_ptw_kind_ok_p(sk))) {
    return sk;
  } else if (al_is_map(sk)) {
    return al_get(sk, pidx);
  } else {
    return nullptr;
  }
}

/// Seed entry PTW state `pnm -> (kind . pnm)` for each `(pidx . pnm)` in `plist` using per-param kind `sk`.
[[nodiscard]] AlVal xa_air_ptw_seed_est(auto plist, auto sk, auto acc) {
  if (al_is_null(plist)) {
    return acc;
  } else {
    const auto p = al_head(plist);
    const auto pk = xa_air_ptw_param_kind(sk, al_head(p));
    return xa_air_ptw_seed_est(
      al_tail(plist),
      sk,
      al_if(al_is_null(pk), [&]() { return acc; }, [&]() { return al_put(acc, al_tail(p), al_cons(pk, al_tail(p))); })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_ptw_local_xfer(auto insts, auto i, auto n, auto st) {
  if (i >= n) {
    return st;
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op = xa_air_pwf_op(ins);
    const auto args = xa_air_inst_args(ins);
    const auto dst = xa_air_pwf_dst(ins);
    if (al_equal(op, "l.copy") || al_equal(op, "h.refine")) {
      const auto v = al_if(al_is_pair(args), [&]() { return xa_air_pwf_var(al_head(args)); }, [&]() { return nullptr; });
      const auto vk = al_if(al_is_null(v), [&]() { return nullptr; }, [&]() { return al_get(st, v); });
      const auto st1 = [&]() -> AlVal {
        if (al_is_null(dst)) {
          return st;
        } else if (al_is_null(vk)) {
          return xa_air_pwf_kill(st, dst);
        } else {
          return al_put(st, dst, vk);
        }
      }();
      return xa_air_ptw_local_xfer(insts, al_fx_add(i, int64_t{1}), n, st1);
    } else if (al_equal(op, "l.select") && (xa_list_len(args) == int64_t{3}) && (!al_is_null(dst))) {
      const auto va = xa_air_pwf_var(al_nth(int64_t{1}, args));
      const auto vb = xa_air_pwf_var(al_nth(int64_t{2}, args));
      const auto mv = al_if((al_is_null(va) || al_is_null(vb)), [&]() { return nullptr; }, [&]() { return xa_air_ptw_meet_val(al_get(st, va), al_get(st, vb)); });
      const auto st1 = al_if(al_is_null(mv), [&]() { return xa_air_pwf_kill(st, dst); }, [&]() { return al_put(st, dst, mv); });
      return xa_air_ptw_local_xfer(insts, al_fx_add(i, int64_t{1}), n, st1);
    } else if (al_equal(op, "call.rt") && al_truthy(xa_air_ptw_fbip_rt_p(xa_air_v_callee_name(args)))) {
      const auto fk = xa_air_pwf_rt_kind(xa_air_v_callee_name(args));
      const auto v = al_if((al_is_pair(args) && al_is_pair(al_tail(args))), [&]() { return xa_air_pwf_var(al_nth(int64_t{1}, args)); }, [&]() { return nullptr; });
      const auto ve = al_if(al_is_null(v), [&]() { return nullptr; }, [&]() { return al_get(st, v); });
      const auto st1 = al_if(((!al_is_null(v)) && al_eq(xa_air_ptw_vk(ve), fk) && (!al_is_null(dst))), [&]() { return al_put(st, dst, ve); }, [&]() { return xa_air_ptw_kill_dsts(xa_air_inst_dsts(ins), st); });
      return xa_air_ptw_local_xfer(insts, al_fx_add(i, int64_t{1}), n, st1);
    } else {
      return xa_air_ptw_local_xfer(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        xa_air_ptw_kill_dsts(xa_air_inst_dsts(ins), st)
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_ptw_local_pass(auto rpo, auto blocks, auto preds, auto deadf, auto exits, auto entry_st, auto strict_p) {
  if (al_is_null(rpo)) {
    return exits;
  } else {
    const auto b = al_head(rpo);
    if (al_has(deadf, b)) {
      return xa_air_ptw_local_pass(al_tail(rpo), blocks, preds, deadf, exits, entry_st, strict_p);
    } else {
      const auto blk = al_vec_ref(blocks, b);
      const auto es = al_get(preds, b);
      const auto bps = xa_air_blk_params(blk);
      const auto st0 = [&]() -> AlVal {
        if ((b == int64_t{0}) && al_is_null(es)) {
          return entry_st;
        } else if (b == int64_t{0}) {
          return al_tail(xa_air_ptw_join_edges(es, exits, bps, entry_st, AlMap{}, nullptr, strict_p, deadf));
        } else {
          const auto jr = xa_air_ptw_join_edges(es, exits, bps, AlMap{}, AlMap{}, true, strict_p, deadf);
          return xa_air_r2m_merge_map(
            al_map_keys(al_tail(jr)),
            al_tail(jr),
            xa_air_ptw_kill_params(bps, al_head(jr))
          );
        }
      }();
      const auto insts = xa_air_blk_insts(blk);
      const auto st1 = xa_air_ptw_local_xfer(insts, int64_t{0}, xa_air_v_ninsts(insts), st0);
      return xa_air_ptw_local_pass(
        al_tail(rpo),
        blocks,
        preds,
        deadf,
        al_put(exits, b, st1),
        entry_st,
        strict_p
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_ptw_local_fp(auto rpo, auto blocks, auto preds, auto deadf, auto est, auto exits, auto prev, auto rounds) {
  if (rounds <= int64_t{0}) {
    return nullptr;
  } else {
    const auto nex = xa_air_ptw_local_pass(rpo, blocks, preds, deadf, exits, est, (!al_is_null(prev)));
    if ((!al_is_null(prev)) && al_equal(nex, prev)) {
      return nex;
    } else {
      return xa_air_ptw_local_fp(
        rpo,
        blocks,
        preds,
        deadf,
        est,
        nex,
        nex,
        al_fx_sub(rounds, int64_t{1})
      );
    }
  }
}

[[nodiscard]] AlVal xa_air_ptw_local_sites_ok_p(auto rpo, auto blocks, auto preds, auto deadf, auto sites, auto plist, auto sk) {
  const auto est = xa_air_ptw_seed_est(plist, sk, AlMap{});
  const auto ex = xa_air_ptw_local_fp(rpo, blocks, preds, deadf, est, AlMap{}, nullptr, int64_t{8});
  return al_and((!al_is_null(ex)), [&]() -> AlVal { return xa_air_ptw_sites_ok_p(sites, ex); });
}

/// Append pairwise pointer-disjointness checks `v-vb != ptw_vb[_j]` for all `0 <= j < k`; returns `(final-cond . rev-insts)`.
// local
[[nodiscard]] AlVal xa_air_ptw_wrap_disj_ins(auto v_vb, auto cur_c, auto ks, int64_t k, int64_t j, auto acc) {
  if (j >= k) {
    return al_cons(cur_c, al_reverse(acc));
  } else {
    const auto js = al_if((j == int64_t{0}), [&]() { return ""; }, [&]() { return al_cat("_", al_str(j)); });
    const auto vj = al_cat("ptw_vb", js);
    const auto v_dx = al_cat("ptw_dx", al_cat(ks, js));
    const auto v_ds = al_cat("ptw_ds", al_cat(ks, js));
    const auto v_td = al_cat("ptw_td", al_cat(ks, js));
    const auto i0 = xa_air_mk_inst(
      al_list(al_list(v_dx, "i64")),
      "l.xor",
      al_list(al_list(al_sym("var"), v_vb), al_list(al_sym("var"), vj)),
      nullptr,
      nullptr,
      nullptr
    );
    const auto i1 = xa_air_mk_inst(
      al_list(al_list(v_ds, "i64")),
      "l.select",
      al_list(
        al_list(al_sym("var"), cur_c),
        al_list(al_sym("var"), v_dx),
        al_list(al_sym("imm-i"), int64_t{0})
      ),
      nullptr,
      nullptr,
      nullptr
    );
    const auto i2 = xa_air_mk_inst(
      al_list(al_list(v_td, "b1")),
      "l.ne",
      al_list(al_list(al_sym("var"), v_ds), al_list(al_sym("imm-i"), int64_t{0})),
      nullptr,
      nullptr,
      nullptr
    );
    return xa_air_ptw_wrap_disj_ins(
      v_vb,
      v_td,
      ks,
      k,
      al_fx_add(j, int64_t{1}),
      al_cons(i2, al_cons(i1, al_cons(i0, acc)))
    );
  }
}

/// Emit chained `(tag==5, pairwise disjoint, subtag==sub_k, rt_w1d_vec_writable)` guard blocks for each `(pidx . _)` in `plist`.
[[nodiscard]] AlVal xa_air_ptw_wrap_checks(auto plist, auto k, auto bid, auto wvs, auto sk, auto fbref, auto acc) {
  if (al_is_null(plist)) {
    return al_reverse(acc);
  } else {
    const auto pidx = al_head(al_head(plist));
    const auto sub = xa_air_pwf_subtag(xa_air_ptw_param_kind(sk, pidx));
    const auto vp = al_nth(pidx, wvs);
    const auto ks = al_if((k == int64_t{0}), [&]() { return ""; }, [&]() { return al_cat("_", al_str(k)); });
    const auto nxt = al_if(al_is_null(al_tail(plist)), [&]() { return "ptw_go"; }, [&]() { return al_cat("ptw_tg_", al_str(al_fx_add(k, int64_t{1}))); });
    const auto v_vb = al_cat("ptw_vb", ks);
    const auto v_t = al_cat("ptw_t", ks);
    const auto v_tc = al_cat("ptw_tc", ks);
    const auto v_h = al_cat("ptw_h", ks);
    const auto v_st = al_cat("ptw_st", ks);
    const auto v_hc = al_cat("ptw_hc", ks);
    const auto v_ob = al_cat("ptw_ob", ks);
    const auto v_ow = al_cat("ptw_ow", ks);
    const auto v_oc = al_cat("ptw_oc", ks);
    const auto tg_base = al_list(
      xa_air_mk_inst(
        al_list(al_list(v_vb, "i64")),
        "l.val.bits",
        al_list(vp),
        nullptr,
        nullptr,
        nullptr
      ),
      xa_air_mk_inst(
        al_list(al_list(v_t, "i64")),
        "l.and",
        al_list(al_list(al_sym("var"), v_vb), al_list(al_sym("imm-i"), int64_t{7})),
        nullptr,
        nullptr,
        nullptr
      ),
      xa_air_mk_inst(
        al_list(al_list(v_tc, "b1")),
        "l.eq",
        al_list(al_list(al_sym("var"), v_t), al_list(al_sym("imm-i"), int64_t{5})),
        nullptr,
        nullptr,
        nullptr
      )
    );
    const auto dj = al_if((k == int64_t{0}), [&]() { return al_cons(v_tc, nullptr); }, [&]() { return xa_air_ptw_wrap_disj_ins(v_vb, v_tc, ks, al_narrow<int64_t>(k), int64_t{0}, nullptr); });
    const auto tg_ins = al_if((k == int64_t{0}), [&]() { return tg_base; }, [&]() { return xa_append_fast(tg_base, al_tail(dj)); });
    const auto tg_c = al_head(dj);
    const auto b_tg = xa_air_mk_blk(
      bid,
      al_cat("ptw_tg", ks),
      nullptr,
      xa_air_list_to_vec(tg_ins),
      xa_air_mk_term(
        "br",
        al_list(
          al_list(al_sym("var"), tg_c),
          al_list(al_sym("blk-ref"), al_cat("ptw_hd", ks), nullptr),
          fbref
        ),
        nullptr,
        nullptr
      ),
      nullptr
    );
    const auto b_hd = xa_air_mk_blk(
      al_fx_add(bid, int64_t{1}),
      al_cat("ptw_hd", ks),
      nullptr,
      xa_air_list_to_vec(
        al_list(
          xa_air_mk_inst(
            al_list(al_list(v_h, "i64")),
            "l.load",
            al_list(al_list(al_sym("imm-type"), "i64"), vp, al_list(al_sym("imm-i"), int64_t{-5})),
            nullptr,
            nullptr,
            nullptr
          ),
          xa_air_mk_inst(
            al_list(al_list(v_st, "i64")),
            "l.and",
            al_list(al_list(al_sym("var"), v_h), al_list(al_sym("imm-i"), int64_t{248})),
            nullptr,
            nullptr,
            nullptr
          ),
          xa_air_mk_inst(
            al_list(al_list(v_hc, "b1")),
            "l.eq",
            al_list(al_list(al_sym("var"), v_st), al_list(al_sym("imm-i"), sub)),
            nullptr,
            nullptr,
            nullptr
          )
        )
      ),
      xa_air_mk_term(
        "br",
        al_list(
          al_list(al_sym("var"), v_hc),
          al_list(al_sym("blk-ref"), al_cat("ptw_ow", ks), nullptr),
          fbref
        ),
        nullptr,
        nullptr
      ),
      nullptr
    );
    const auto b_ow = xa_air_mk_blk(
      al_fx_add(bid, int64_t{2}),
      al_cat("ptw_ow", ks),
      nullptr,
      xa_air_list_to_vec(
        al_list(
          xa_air_mk_inst(
            al_list(al_list(v_ob, "i64")),
            "l.sub",
            al_list(al_list(al_sym("var"), v_vb), al_list(al_sym("imm-i"), int64_t{5})),
            nullptr,
            nullptr,
            nullptr
          ),
          xa_air_mk_inst(
            al_list(al_list(v_ow, "i64")),
            "call.rt",
            al_list(al_list(al_sym("imm-sym"), "rt_w1d_vec_writable"), al_list(al_sym("var"), v_ob)),
            nullptr,
            nullptr,
            nullptr
          ),
          xa_air_mk_inst(
            al_list(al_list(v_oc, "b1")),
            "l.ne",
            al_list(al_list(al_sym("var"), v_ow), al_list(al_sym("imm-i"), int64_t{0})),
            nullptr,
            nullptr,
            nullptr
          )
        )
      ),
      xa_air_mk_term(
        "br",
        al_list(al_list(al_sym("var"), v_oc), al_list(al_sym("blk-ref"), nxt, nullptr), fbref),
        nullptr,
        nullptr
      ),
      nullptr
    );
    return xa_air_ptw_wrap_checks(
      al_tail(plist),
      al_fx_add(k, int64_t{1}),
      al_fx_add(bid, int64_t{3}),
      wvs,
      sk,
      fbref,
      al_cons(b_ow, al_cons(b_hd, al_cons(b_tg, acc)))
    );
  }
}

/// True when any callee in `cs` is an external tailcall or reaches a candidate already in `ext-tc`.
// local
[[nodiscard]] AlVal xa_air_ptw_has_ext_tc_p(auto cs, auto cands, auto ro_fns, auto ext_tc) {
  if (al_is_null(cs)) {
    return nullptr;
  } else {
    const auto c = al_head(cs);
    const auto tag = al_head(c);
    const auto cn = al_head(al_tail(c));
    if (al_has(ext_tc, cn) ||
      (al_eq(tag, al_sym("tc")) && (!(al_has(cands, cn))) && (!(al_has(ro_fns, cn))))) {
      return true;
    } else {
      return xa_air_ptw_has_ext_tc_p(al_tail(cs), cands, ro_fns, ext_tc);
    }
  }
}

/// One fixpoint pass marking candidates in `ks` that can exit via an external `tailcall`.
// local
[[nodiscard]] AlVal xa_air_ptw_ext_tc_step(auto ks, auto cands, auto ro_fns, auto ext_tc, auto chg) {
  if (al_is_null(ks)) {
    return al_cons(ext_tc, chg);
  } else {
    const auto nm = al_head(ks);
    if (al_has(ext_tc, nm)) {
      return xa_air_ptw_ext_tc_step(al_tail(ks), cands, ro_fns, ext_tc, chg);
    } else {
      const auto r = al_get(cands, nm);
      if (al_truthy(xa_air_ptw_has_ext_tc_p(al_at_c<5>(r), cands, ro_fns, ext_tc))) {
        return xa_air_ptw_ext_tc_step(al_tail(ks), cands, ro_fns, al_put(ext_tc, nm, true), true);
      } else {
        return xa_air_ptw_ext_tc_step(al_tail(ks), cands, ro_fns, ext_tc, chg);
      }
    }
  }
}

/// Compute the closed set of candidates in `cands` that may transitively exit via an external `tailcall` (fails closed).
[[nodiscard]] AlVal xa_air_ptw_ext_tc_set(auto cands, auto ro_fns, auto ext_tc, auto rounds) {
  if (rounds <= int64_t{0}) {
    return cands;
  } else {
    const auto pr = xa_air_ptw_ext_tc_step(al_map_keys(cands), cands, ro_fns, ext_tc, nullptr);
    if (al_truthy(al_tail(pr))) {
      return xa_air_ptw_ext_tc_set(cands, ro_fns, al_head(pr), al_fx_sub(rounds, int64_t{1}));
    } else {
      return al_head(pr);
    }
  }
}

/// Collect all parameter and instruction destination names in `blocks` into map `taken` for fresh SSA naming.
// local
[[nodiscard]] AlVal xa_air_brs_taken_insts(auto insts, int64_t i, int64_t n, auto taken) {
  if (i >= n) {
    return taken;
  } else {
    const auto ds = xa_air_inst_dsts(xa_air_v_inst_at(insts, i));
    return xa_air_brs_taken_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      al_if(al_is_pair(ds), [&]() { return xa_air_pwf_gc_def_dsts(ds, taken); }, [&]() { return taken; })
    );
  }
}

/// Collect all block parameter and instruction destination names across `blocks[i..nb-1]`.
// local
[[nodiscard]] AlVal xa_air_brs_taken_blks(auto blocks, int64_t i, int64_t nb, auto taken) {
  if (i >= nb) {
    return taken;
  } else {
    const auto blk = al_vec_ref(blocks, i);
    const auto t1 = xa_air_pwf_gc_def_dsts(xa_air_blk_params(blk), taken);
    const auto insts = xa_air_blk_insts(blk);
    return xa_air_brs_taken_blks(
      blocks,
      al_fx_add(i, int64_t{1}),
      nb,
      xa_air_brs_taken_insts(insts, int64_t{0}, xa_air_v_ninsts(insts), t1)
    );
  }
}

/// Build a map from block name to block vector for `blocks[i..nb-1]`.
// local
[[nodiscard]] AlVal xa_air_brs_blk_map(auto blocks, int64_t i, int64_t nb, auto m) {
  if (i >= nb) {
    return m;
  } else {
    const auto blk = al_vec_ref(blocks, i);
    return xa_air_brs_blk_map(
      blocks,
      al_fx_add(i, int64_t{1}),
      nb,
      al_put(m, xa_air_blk_name(blk), blk)
    );
  }
}

/// Pick a fresh SSA name `brc_<k>` not in `taken`: returns `(name k1 taken1)`.
// local
[[nodiscard]] AlVal xa_air_brs_fresh(int64_t k, auto taken) {
  const auto nm = al_cat("brc_", al_str(k));
  if (al_has(taken, nm)) {
    return xa_air_brs_fresh(al_fx_add(k, int64_t{1}), taken);
  } else {
    return al_list(nm, al_fx_add(k, int64_t{1}), al_put(taken, nm, true));
  }
}

/// True when `op` is a valid typed operand for an `l.select` arm of type `ty` (`val` or `i64`).
// local
[[nodiscard]] AlVal xa_air_brs_arm_ok_p(auto op, auto ty) {
  const auto tag = xa_air_v_op_tag(op);
  if (al_eq(tag, al_sym("var"))) {
    return true;
  } else if (al_equal(ty, "i64")) {
    return al_eq(tag, al_sym("imm-i"));
  } else if (al_equal(ty, "val")) {
    return (al_eq(tag, al_sym("imm-nil")) || al_eq(tag, al_sym("imm-t")));
  } else {
    return nullptr;
  }
}

/// True when `ins` is a pure zero-effect scalar `h.const` (`(i N)`, `nil`, or `t`) safe to hoist into a dominating `br`.
// local
[[nodiscard]] AlVal xa_air_brs_simple_const_p(auto ins) {
  const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
  const auto dsts = xa_air_inst_dsts(ins);
  const auto args = xa_air_inst_args(ins);
  return al_and(
    al_equal(op, "h.const"),
    [&]() -> AlVal {
      return al_and(
        al_is_null(xa_air_inst_attrs(ins)),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(dsts),
            [&]() -> AlVal {
              return al_and(
                al_is_null(al_tail(dsts)),
                [&]() -> AlVal {
                  return al_and(
                    al_is_pair(args),
                    [&]() -> AlVal {
                      return al_and(
                        al_is_null(al_tail(args)),
                        [&]() -> AlVal {
                          return [&]() -> AlVal {
                            const auto tag = xa_air_v_op_tag(al_head(args));
                            return (al_eq(tag, al_sym("imm-i")) ||
                              al_eq(tag, al_sym("imm-nil")) ||
                              al_eq(tag, al_sym("imm-t")));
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
}

/// Replace occurrences of `(var old-nm)` with `(var new-nm)` across jump argument list `args`.
// local
[[nodiscard]] AlVal xa_air_brs_subst_args(auto args, auto old_nm, auto new_nm, auto acc) {
  if (al_is_null(args)) {
    return al_reverse(acc);
  } else {
    const auto a = al_head(args);
    return xa_air_brs_subst_args(
      al_tail(args),
      old_nm,
      new_nm,
      al_cons(al_if((al_truthy(xa_air_opt_licm_var_p(a)) && al_equal(xa_air_v_op_arg1(a), old_nm)), [&]() { return al_list(al_sym("var"), new_nm); }, [&]() { return a; }), acc)
    );
  }
}

/// Count occurrences of `(var nm)` inside operand list `ops` (Stage-0 tail-only worklist).
// local
[[nodiscard]] int64_t xa_air_brs_count_in_ops(auto ops, auto nm, int64_t acc) {
  if (al_is_null(ops)) {
    return acc;
  } else {
    const auto a = al_head(ops);
    const auto t0 = xa_air_v_op_tag(a);
    if (al_eq(t0, al_sym("var")) && al_equal(xa_air_v_op_arg1(a), nm)) {
      return xa_air_brs_count_in_ops(al_tail(ops), nm, al_fx_add(acc, int64_t{1}));
    } else if (al_eq(t0, al_sym("blk-ref"))) {
      return xa_air_brs_count_in_ops(xa_append_fast(al_nth(int64_t{2}, a), al_tail(ops)), nm, acc);
    } else if (al_eq(t0, al_sym("sw-arm"))) {
      return xa_air_brs_count_in_ops(al_cons(al_nth(int64_t{2}, a), al_tail(ops)), nm, acc);
    } else {
      return xa_air_brs_count_in_ops(al_tail(ops), nm, acc);
    }
  }
}

/// Accumulate SSA variable uses across instructions `insts[i..n-1]`.
// local
[[nodiscard]] AlVal xa_air_brs_add_uses_insts(auto insts, int64_t i, int64_t n, auto uses_m) {
  if (i >= n) {
    return uses_m;
  } else {
    return xa_air_brs_add_uses_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      xa_air_r2u64_ucnt_ops(xa_air_inst_args(xa_air_v_inst_at(insts, i)), uses_m)
    );
  }
}

/// Build a function-wide map from SSA variable name to total use count across `blocks[i..nb-1]`.
// local
[[nodiscard]] AlVal xa_air_brs_count_uses_blks(auto blocks, int64_t i, int64_t nb, auto uses_m) {
  if (i >= nb) {
    return uses_m;
  } else {
    const auto blk = al_vec_ref(blocks, i);
    const auto insts = xa_air_blk_insts(blk);
    const auto u1 = xa_air_brs_add_uses_insts(insts, int64_t{0}, xa_air_v_ninsts(insts), uses_m);
    const auto tm = xa_air_blk_term(blk);
    return xa_air_brs_count_uses_blks(
      blocks,
      al_fx_add(i, int64_t{1}),
      nb,
      al_if(al_is_null(tm), [&]() { return u1; }, [&]() { return xa_air_r2u64_ucnt_ops(xa_air_term_args(tm), u1); })
    );
  }
}

/// Resolve branch target `bref` through at most one 0-param non-handler empty or 1-const `(jump J ...)` block,
/// refusing to bypass any 1-const block whose defined SSA value is referenced outside its own jump args.
/// Returns `(target-name hoisted-insts jump-args k1 taken1)`.
// local
[[nodiscard]] AlVal xa_air_brs_resolve_arm(auto bref, auto blk_name, auto bmap, auto uses_m, int64_t k, auto taken) {
  const auto tgt = al_nth(int64_t{1}, bref);
  const auto args = al_nth(int64_t{2}, bref);
  const auto b = al_if((al_is_null(args) && (!(al_equal(tgt, blk_name)))), [&]() { return al_get(bmap, tgt); }, [&]() { return nullptr; });
  const auto tm = al_if(al_is_null(b), [&]() { return nullptr; }, [&]() { return xa_air_blk_term(b); });
  const auto tas = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
  if ((!al_is_null(b)) &&
    al_is_null(xa_air_blk_params(b)) &&
    (!(al_truthy(xa_air_opt_tags_has_p(xa_air_blk_attrs(b), "handler")))) &&
    (!al_is_null(tm)) &&
    al_equal(xa_air_opt_licm_opstr(xa_air_term_op(tm)), "jump") &&
    al_is_pair(tas) &&
    al_is_null(al_tail(tas)) &&
    al_is_pair(al_head(tas)) &&
    al_eq(al_head(al_head(tas)), al_sym("blk-ref")) &&
    (!(al_equal(al_nth(int64_t{1}, al_head(tas)), tgt))) &&
    (!(al_equal(al_nth(int64_t{1}, al_head(tas)), blk_name)))) {
    const auto jref = al_head(tas);
    const auto jnm = al_nth(int64_t{1}, jref);
    const auto jargs = al_nth(int64_t{2}, jref);
    const auto insts = xa_air_blk_insts(b);
    const auto ni = xa_air_v_ninsts(insts);
    if (ni == int64_t{0}) {
      return al_list(jnm, nullptr, jargs, k, taken);
    } else if ((ni == int64_t{1}) &&
      al_truthy(xa_air_brs_simple_const_p(xa_air_v_inst_at(insts, int64_t{0})))) {
      const auto ins0 = xa_air_v_inst_at(insts, int64_t{0});
      const auto d0 = al_head(xa_air_inst_dsts(ins0));
      const auto old_nm = xa_air_v_dst_name(d0);
      const auto tot_u = [&]() -> AlVal {
        const auto u = al_get(uses_m, old_nm);
        if (al_is_null(u)) {
          return int64_t{0};
        } else {
          return u;
        }
      }();
      const auto j_u = xa_air_brs_count_in_ops(jargs, old_nm, int64_t{0});
      if (!(tot_u == j_u)) {
        return al_list(tgt, nullptr, args, k, taken);
      } else {
        const auto fr = xa_air_brs_fresh(k, taken);
        const auto nm = al_nth(int64_t{0}, fr);
        const auto cins = xa_air_mk_inst(
          al_list(al_cons(nm, al_tail(d0))),
          "h.const",
          xa_air_inst_args(ins0),
          xa_air_inst_facts(ins0),
          xa_air_inst_src(ins0),
          nullptr
        );
        const auto nargs = xa_air_brs_subst_args(jargs, old_nm, nm, nullptr);
        return al_list(jnm, al_list(cins), nargs, al_nth(int64_t{1}, fr), al_nth(int64_t{2}, fr));
      }
    } else {
      return al_list(tgt, nullptr, args, k, taken);
    }
  } else {
    return al_list(tgt, nullptr, args, k, taken);
  }
}

/// True when `fs` is a single `fix` fact list (`'(fix)` or `'("fix")`).
// local
[[nodiscard]] AlVal xa_air_brs_fix_only_p(auto fs) {
  return (al_is_pair(fs) && al_is_null(al_tail(fs)) && al_equal(al_str(al_head(fs)), "fix"));
}

/// True when `op` is a `var` in `fix-m` (freshly hoisted `h.const (i N)` with `fix` fact).
// local
[[nodiscard]] AlVal xa_air_brs_is_fix_op_p(auto op, auto fix_m) {
  return al_and(
    xa_air_opt_licm_var_p(op),
    [&]() -> AlVal {
      return al_has(fix_m, xa_air_v_op_arg1(op));
    }
  );
}

/// Record hoisted `(h.const (i N))` var names into `fix-m` so `l.select` safely preserves `(facts fix)`.
// local
[[nodiscard]] AlVal xa_air_brs_mark_fix(auto cinsts, auto fix_m) {
  if (al_is_null(cinsts)) {
    return fix_m;
  } else {
    const auto ins = al_head(cinsts);
    const auto a0 = al_head(xa_air_inst_args(ins));
    const auto nm = xa_air_v_dst_name(al_head(xa_air_inst_dsts(ins)));
    return xa_air_brs_mark_fix(
      al_tail(cinsts),
      [&]() -> AlVal {
        if (al_eq(xa_air_v_op_tag(a0), al_sym("imm-i")) &&
          al_truthy(xa_air_v_has_fact_p(xa_air_inst_facts(ins), "fix"))) {
          return al_put(fix_m, nm, true);
        } else {
          return fix_m;
        }
      }()
    );
  }
}

/// Match `(tps, targs, fargs)` of a same-target `br cond (T targs) (T fargs)` into `(sels rargs k taken)` or nil.
// local
[[nodiscard]] AlVal xa_air_brs_match(auto cond_op, auto tps, auto targs, auto fargs, int64_t ndiff, int64_t k, auto taken, auto fix_m, auto sels, auto rargs) {
  if (al_is_null(tps) && al_is_null(targs) && al_is_null(fargs)) {
    return al_list(al_reverse(sels), al_reverse(rargs), k, taken);
  } else if (al_is_null(tps) || al_is_null(targs) || al_is_null(fargs)) {
    return nullptr;
  } else if (al_equal(al_head(targs), al_head(fargs))) {
    return xa_air_brs_match(
      cond_op,
      al_tail(tps),
      al_tail(targs),
      al_tail(fargs),
      ndiff,
      k,
      taken,
      fix_m,
      sels,
      al_cons(al_head(targs), rargs)
    );
  } else if (ndiff >= int64_t{2}) {
    return nullptr;
  } else {
    const auto p = al_head(tps);
    const auto ty = xa_air_opt_licm_opstr(al_nth(int64_t{1}, p));
    const auto pfs = al_if((xa_list_len(p) >= int64_t{3}), [&]() { return al_nth(int64_t{2}, p); }, [&]() { return nullptr; });
    const auto ta = al_head(targs);
    const auto fa = al_head(fargs);
    const auto both_fix = al_and(
      al_equal(ty, "val"),
      [&]() -> AlVal {
        return al_and(
          xa_air_brs_is_fix_op_p(ta, fix_m),
          [&]() -> AlVal {
            return xa_air_brs_is_fix_op_p(fa, fix_m);
          }
        );
      }
    );
    const auto facts_ok = al_or(
      al_is_null(pfs),
      [&]() -> AlVal {
        return al_and(both_fix, [&]() -> AlVal { return xa_air_brs_fix_only_p(pfs); });
      }
    );
    if (al_truthy(facts_ok) &&
      (al_equal(ty, "val") || al_equal(ty, "i64")) &&
      al_truthy(xa_air_brs_arm_ok_p(ta, ty)) &&
      al_truthy(xa_air_brs_arm_ok_p(fa, ty))) {
      const auto fr = xa_air_brs_fresh(k, taken);
      const auto nm = al_nth(int64_t{0}, fr);
      const auto sfs = al_if(al_truthy(both_fix), [&]() { return al_list("fix"); }, [&]() { return nullptr; });
      const auto ins = xa_air_mk_inst(
        al_list(al_list(nm, ty)),
        "l.select",
        al_list(cond_op, ta, fa),
        sfs,
        nullptr,
        nullptr
      );
      return xa_air_brs_match(
        cond_op,
        al_tail(tps),
        al_tail(targs),
        al_tail(fargs),
        al_fx_add(ndiff, int64_t{1}),
        al_nth(int64_t{1}, fr),
        al_nth(int64_t{2}, fr),
        fix_m,
        al_cons(ins, sels),
        al_cons(al_list(al_sym("var"), nm), rargs)
      );
    } else {
      return nullptr;
    }
  }
}

/// Append a small list of `h.const`/`l.select` instructions onto `insts` (vector).
// local
[[nodiscard]] AlVal xa_air_brs_append_insts(auto insts, auto extra) {
  if (al_is_null(extra)) {
    return insts;
  } else {
    const auto n = xa_air_v_ninsts(insts);
    const auto lst = xa_air_brs_insts_to_list(insts, int64_t{0}, n, nullptr);
    return xa_air_list_to_vec(xa_append_fast(lst, extra));
  }
}

/// Convert instruction vector `insts[i..n-1]` into a list.
// local
[[nodiscard]] AlVal xa_air_brs_insts_to_list(auto insts, int64_t i, int64_t n, auto acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    return xa_air_brs_insts_to_list(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      al_cons(xa_air_v_inst_at(insts, i), acc)
    );
  }
}

/// Rewrite same-target and 1-const-diamond `(br c T E)` blocks in `blocks[i..nb-1]` to `l.select` + `(jump (J r...))`.
/// Same-target `(br c T T)` folds directly to `T` without bypassing `T` (preserving SSA defs inside `T`).
// local
[[nodiscard]] AlVal xa_air_brs_rewrite_blks(auto blocks, int64_t i, int64_t nb, auto bmap, auto uses_m, int64_t k, auto taken, auto acc, auto changed) {
  if (i >= nb) {
    return al_cons(changed, xa_air_list_to_vec(al_reverse(acc)));
  } else {
    const auto blk = al_vec_ref(blocks, i);
    const auto bnm = xa_air_blk_name(blk);
    const auto term = xa_air_blk_term(blk);
    const auto targs = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); });
    const auto is_br = al_and(
      (!al_is_null(term)),
      [&]() -> AlVal {
        return al_and(
          al_equal(xa_air_opt_licm_opstr(xa_air_term_op(term)), "br"),
          [&]() -> AlVal {
            return al_and(
              (xa_list_len(targs) == int64_t{3}),
              [&]() -> AlVal {
                return al_and(
                  xa_air_opt_licm_var_p(al_nth(int64_t{0}, targs)),
                  [&]() -> AlVal {
                    return (al_is_pair(al_nth(int64_t{1}, targs)) &&
                      al_eq(al_head(al_nth(int64_t{1}, targs)), al_sym("blk-ref")) &&
                      al_is_pair(al_nth(int64_t{2}, targs)) &&
                      al_eq(al_head(al_nth(int64_t{2}, targs)), al_sym("blk-ref")));
                  }
                );
              }
            );
          }
        );
      }
    );
    const auto raw_same = al_and(
      is_br,
      [&]() -> AlVal {
        return al_equal(al_nth(int64_t{1}, al_nth(int64_t{1}, targs)), al_nth(int64_t{1}, al_nth(int64_t{2}, targs)));
      }
    );
    const auto r1 = [&]() -> AlVal {
      if (!al_truthy(is_br)) {
        return nullptr;
      } else if (al_truthy(raw_same)) {
        return al_list(
          al_nth(int64_t{1}, al_nth(int64_t{1}, targs)),
          nullptr,
          al_nth(int64_t{2}, al_nth(int64_t{1}, targs)),
          k,
          taken
        );
      } else {
        return xa_air_brs_resolve_arm(al_nth(int64_t{1}, targs), bnm, bmap, uses_m, k, taken);
      }
    }();
    const auto r2 = [&]() -> AlVal {
      if (!al_truthy(is_br)) {
        return nullptr;
      } else if (al_truthy(raw_same)) {
        return al_list(
          al_nth(int64_t{1}, al_nth(int64_t{2}, targs)),
          nullptr,
          al_nth(int64_t{2}, al_nth(int64_t{2}, targs)),
          k,
          taken
        );
      } else {
        return xa_air_brs_resolve_arm(
          al_nth(int64_t{2}, targs),
          bnm,
          bmap,
          uses_m,
          al_nth(int64_t{3}, r1),
          al_nth(int64_t{4}, r1)
        );
      }
    }();
    const auto same_j = al_and(
      is_br,
      [&]() -> AlVal {
        return (al_equal(al_nth(int64_t{0}, r1), al_nth(int64_t{0}, r2)) &&
          (!(al_equal(al_nth(int64_t{0}, r1), bnm))));
      }
    );
    const auto tblk = al_if(al_truthy(same_j), [&]() { return al_get(bmap, al_nth(int64_t{0}, r1)); }, [&]() { return nullptr; });
    const auto tblk_ok = ((!al_is_null(tblk)) &&
      (!(al_truthy(xa_air_opt_tags_has_p(xa_air_blk_attrs(tblk), "handler")))));
    const auto fix_m = [&]() -> AlVal {
      if (!al_truthy(tblk_ok)) {
        return AlMap{};
      } else {
        return xa_air_brs_mark_fix(
          al_nth(int64_t{1}, r2),
          xa_air_brs_mark_fix(al_nth(int64_t{1}, r1), AlMap{})
        );
      }
    }();
    const auto m = [&]() -> AlVal {
      if (!al_truthy(tblk_ok)) {
        return nullptr;
      } else {
        return xa_air_brs_match(
          al_nth(int64_t{0}, targs),
          xa_air_blk_params(tblk),
          al_nth(int64_t{2}, r1),
          al_nth(int64_t{2}, r2),
          int64_t{0},
          al_nth(int64_t{3}, r2),
          al_nth(int64_t{4}, r2),
          fix_m,
          nullptr,
          nullptr
        );
      }
    }();
    if (al_is_null(m)) {
      return xa_air_brs_rewrite_blks(
        blocks,
        al_fx_add(i, int64_t{1}),
        nb,
        bmap,
        uses_m,
        k,
        taken,
        al_cons(blk, acc),
        changed
      );
    } else {
      const auto extra = xa_append_fast(
        al_nth(int64_t{1}, r1),
        xa_append_fast(al_nth(int64_t{1}, r2), al_nth(int64_t{0}, m))
      );
      const auto ninsts = xa_air_brs_append_insts(xa_air_blk_insts(blk), extra);
      const auto nterm = xa_air_mk_term(
        "jump",
        al_list(al_list(al_sym("blk-ref"), al_nth(int64_t{0}, r1), al_nth(int64_t{1}, m))),
        xa_air_term_src(term),
        nullptr
      );
      const auto nblk = xa_air_mk_blk(
        xa_air_blk_id(blk),
        bnm,
        xa_air_blk_params(blk),
        ninsts,
        nterm,
        xa_air_blk_attrs(blk)
      );
      return xa_air_brs_rewrite_blks(
        blocks,
        al_fx_add(i, int64_t{1}),
        nb,
        bmap,
        uses_m,
        al_nth(int64_t{2}, m),
        al_nth(int64_t{3}, m),
        al_cons(nblk, acc),
        true
      );
    }
  }
}

/// Fast O(nb) zero-allocation pre-check: true iff `blocks[i..nb-1]` contains at least one `br` terminator.
// local
[[nodiscard]] bool xa_air_brs_has_br_p(auto blocks, int64_t i, int64_t nb) {
  if (i >= nb) {
    return false;
  } else {
    const auto tm = xa_air_blk_term(al_vec_ref(blocks, i));
    if ((!al_is_null(tm)) && al_equal(xa_air_opt_licm_opstr(xa_air_term_op(tm)), "br")) {
      return true;
    } else {
      return xa_air_brs_has_br_p(blocks, al_fx_add(i, int64_t{1}), nb);
    }
  }
}

/// Bounded fixpoint driver collapsing cascading same-target and 1-const-diamond branches to `l.select` + `jump`.
// local
[[nodiscard]] AlVal xa_air_opt_br_select_loop(auto fn, int64_t rem, auto any_chg) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  if ((rem <= int64_t{0}) ||
    (nb < int64_t{2}) ||
    (!(xa_air_brs_has_br_p(blocks, int64_t{0}, nb)))) {
    return al_cons(any_chg, fn);
  } else {
    const auto bmap = xa_air_brs_blk_map(blocks, int64_t{0}, nb, AlMap{});
    const auto uses_m = xa_air_brs_count_uses_blks(blocks, int64_t{0}, nb, AlMap{});
    const auto taken = xa_air_brs_taken_blks(
      blocks,
      int64_t{0},
      nb,
      xa_air_pwf_gc_def_dsts(xa_air_fn_params(fn), AlMap{})
    );
    const auto res = xa_air_brs_rewrite_blks(
      blocks,
      int64_t{0},
      nb,
      bmap,
      uses_m,
      int64_t{0},
      taken,
      nullptr,
      nullptr
    );
    if (al_truthy(al_head(res))) {
      return xa_air_opt_br_select_loop(
        xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn, al_tail(res))),
        al_fx_sub(rem, int64_t{1}),
        true
      );
    } else {
      return al_cons(any_chg, fn);
    }
  }
}

/// Same-target and 1-const-diamond `br` -> `l.select` + `jump` if-conversion so `cmp + l.select` fuses to `cmovcc`/`csel`/`select`.
[[nodiscard]] AlVal xa_air_opt_br_select_fn(auto fn) {
  const auto r1 = xa_air_opt_br_select_loop(fn, int64_t{6}, nullptr);
  if (!al_truthy(al_head(r1))) {
    return al_tail(r1);
  } else {
    return al_tail(xa_air_opt_br_select_loop(xa_air_opt_l_fn_core(al_tail(r1)), int64_t{2}, nullptr));
  }
}

/// Stage-0 predicate: true when `x` is a 61-bit signed fixnum safe for `fx*` operations.
[[nodiscard]] AlVal xa_air_s3_fixnum_p(auto x) {
  return (al_is_int(x) &&
    (!al_is_f64(x)) &&
    (x >= int64_t{-1152921504606846976LL}) &&
    (x <= int64_t{1152921504606846975LL}));
}

/// True when `nm` is a parameter of the function entry block (guaranteed to dominate every block including `eb`).
// local
[[nodiscard]] AlVal xa_air_usv_in_params_p(auto ps, auto nm) {
  if (al_is_null(ps)) {
    return nullptr;
  } else if (al_equal(xa_air_v_dst_name(al_head(ps)), nm)) {
    return true;
  } else {
    return xa_air_usv_in_params_p(al_tail(ps), nm);
  }
}

/// Scan all cloned blocks `cblks` to verify raw-IV unboxing of `(ivp val (fix))` -> `(sar0 i64)` is 100% closed.
// local
[[nodiscard]] AlVal xa_air_usv_check(auto cblks, auto fh, int64_t pidx, auto ivp, auto ivx, auto sar0, int64_t c, auto valtbl, auto eps) {
  const auto fblk = xa_air_opt_loop_find_named(cblks, fh);
  const auto fi = al_if(al_is_null(fblk), [&]() { return nullptr; }, [&]() { return xa_air_blk_insts(fblk); });
  const auto cmp_r = al_if(al_is_null(fi), [&]() { return nullptr; }, [&]() { return xa_air_usv_find_hdr_cmp(fi, int64_t{0}, al_len(fi), ivx, valtbl, eps); });
  const auto m0 = al_if(al_is_null(cmp_r), [&]() { return nullptr; }, [&]() { return xa_air_usv_collect_roles(cblks, ivp, c, al_put(AlMap{}, ivx, true), AlMap{}, AlMap{}); });
  if (al_is_null(cmp_r) || al_is_null(m0)) {
    return nullptr;
  } else {
    const auto bm = al_nth(int64_t{0}, m0);
    const auto am = al_nth(int64_t{1}, m0);
    const auto fm = al_nth(int64_t{2}, m0);
    const auto cid = al_nth(int64_t{0}, cmp_r);
    if (al_truthy(xa_air_usv_all_uses_ok_p(cblks, fh, pidx, ivp, ivx, sar0, cid, bm, am, fm))) {
      return al_list(
        bm,
        am,
        fm,
        cid,
        al_nth(int64_t{1}, cmp_r),
        al_nth(int64_t{2}, cmp_r),
        al_nth(int64_t{3}, cmp_r)
      );
    } else {
      return nullptr;
    }
  }
}

/// Find `(l.ge|gt|lt|le ivx lim)` in header `fi` where `lim` is `(i 8*K)` or `(l.val.bits lim_src)` with `lim_src` entry fix param.
// local
[[nodiscard]] AlVal xa_air_usv_find_hdr_cmp(std::vector<AlVal> fi, int64_t i, int64_t n, auto ivx, auto valtbl, auto eps) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(fi, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto ds = xa_air_inst_dsts(ins);
    if ((al_equal(op, "l.ge") ||
        al_equal(op, "l.gt") ||
        al_equal(op, "l.lt") ||
        al_equal(op, "l.le")) &&
      al_is_pair(ds) &&
      al_is_null(al_tail(ds)) &&
      (xa_list_len(as) == int64_t{2})) {
      const auto a0 = al_nth(int64_t{0}, as);
      const auto a1 = al_nth(int64_t{1}, as);
      const auto sw = [&]() -> AlVal {
        if (al_eq(xa_air_v_op_tag(a0), al_sym("var")) && al_equal(xa_air_v_op_arg1(a0), ivx)) {
          return nullptr;
        } else if (al_eq(xa_air_v_op_tag(a1), al_sym("var")) && al_equal(xa_air_v_op_arg1(a1), ivx)) {
          return true;
        } else {
          return al_sym("no");
        }
      }();
      const auto lo = [&]() -> AlVal {
        if (al_eq(sw, al_sym("no"))) {
          return nullptr;
        } else if (al_truthy(sw)) {
          return a0;
        } else {
          return a1;
        }
      }();
      if (al_eq(sw, al_sym("no"))) {
        return xa_air_usv_find_hdr_cmp(fi, al_fx_add(i, int64_t{1}), n, ivx, valtbl, eps);
      } else if (al_eq(xa_air_v_op_tag(lo), al_sym("imm-i")) &&
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(lo))) &&
        ((xa_air_v_op_arg1(lo) & int64_t{7}) == int64_t{0})) {
        return al_list(
          xa_air_v_dst_name(al_head(ds)),
          al_list(al_sym("imm"), al_shr(xa_air_v_op_arg1(lo), int64_t{3})),
          sw,
          op
        );
      } else if (al_eq(xa_air_v_op_tag(lo), al_sym("var"))) {
        const auto ls = xa_air_usv_find_vbits(fi, int64_t{0}, i, xa_air_v_op_arg1(lo), valtbl, eps);
        if (al_is_null(ls)) {
          return xa_air_usv_find_hdr_cmp(fi, al_fx_add(i, int64_t{1}), n, ivx, valtbl, eps);
        } else {
          return al_list(xa_air_v_dst_name(al_head(ds)), al_list(al_sym("val"), ls), sw, op);
        }
      } else {
        return xa_air_usv_find_hdr_cmp(fi, al_fx_add(i, int64_t{1}), n, ivx, valtbl, eps);
      }
    } else {
      return xa_air_usv_find_hdr_cmp(fi, al_fx_add(i, int64_t{1}), n, ivx, valtbl, eps);
    }
  }
}

/// Find `(= (ln i64) (l.val.bits src))` in `fi[0..lim)` where `src` is a function-entry `fix` param.
// local
[[nodiscard]] AlVal xa_air_usv_find_vbits(std::vector<AlVal> fi, int64_t i, int64_t lim, auto ln, auto valtbl, auto eps) {
  if (i >= lim) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(fi, i);
    const auto ds = xa_air_inst_dsts(ins);
    const auto as = xa_air_inst_args(ins);
    if (al_equal(al_str(xa_air_inst_op(ins)), "l.val.bits") &&
      al_is_pair(ds) &&
      al_equal(xa_air_v_dst_name(al_head(ds)), ln) &&
      al_is_pair(as) &&
      al_is_null(al_tail(as)) &&
      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var")) &&
      al_truthy(xa_air_usv_in_params_p(eps, xa_air_v_op_arg1(al_head(as)))) &&
      al_truthy(xa_air_opt_licm_tag_p(xa_air_v_val_facts(xa_air_v_op_arg1(al_head(as)), valtbl), "fix"))) {
      return xa_air_v_op_arg1(al_head(as));
    } else {
      return xa_air_usv_find_vbits(fi, al_fx_add(i, int64_t{1}), lim, ln, valtbl, eps);
    }
  }
}

/// Collect `bits-m` (`l.val.bits ivp`), `add-m` (`l.add b (i c)`), `fix-m` (`l.fix.word n` -> `n`) across `cblks`.
// local
[[nodiscard]] AlVal xa_air_usv_collect_roles(auto cblks, auto ivp, int64_t c, auto bm, auto am, auto fm) {
  if (al_is_null(cblks)) {
    return al_list(bm, am, fm);
  } else {
    const auto insts = xa_air_blk_insts(al_head(cblks));
    const auto r = xa_air_usv_col_insts(insts, int64_t{0}, al_len(insts), ivp, c, bm, am, fm);
    return xa_air_usv_collect_roles(
      al_tail(cblks),
      ivp,
      c,
      al_nth(int64_t{0}, r),
      al_nth(int64_t{1}, r),
      al_nth(int64_t{2}, r)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_usv_col_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto ivp, int64_t c, auto bm, auto am, auto fm) {
  if (i >= n) {
    return al_list(bm, am, fm);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto ds = xa_air_inst_dsts(ins);
    const auto as = xa_air_inst_args(ins);
    const auto d0 = al_if((al_is_pair(ds) && al_is_null(al_tail(ds))), [&]() { return xa_air_v_dst_name(al_head(ds)); }, [&]() { return nullptr; });
    if ((!al_is_null(d0)) &&
      al_equal(op, "l.val.bits") &&
      al_is_pair(as) &&
      al_is_null(al_tail(as)) &&
      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_head(as)), ivp)) {
      return xa_air_usv_col_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        ivp,
        c,
        al_put(bm, d0, true),
        am,
        fm
      );
    } else if ((!al_is_null(d0)) &&
      al_equal(op, "l.add") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_has(bm, xa_air_v_op_arg1(al_nth(int64_t{0}, as))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), c)) {
      return xa_air_usv_col_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        ivp,
        c,
        bm,
        al_put(am, d0, true),
        fm
      );
    } else if ((!al_is_null(d0)) &&
      al_equal(op, "l.fix.word") &&
      al_is_pair(as) &&
      al_is_null(al_tail(as)) &&
      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var")) &&
      al_has(am, xa_air_v_op_arg1(al_head(as)))) {
      return xa_air_usv_col_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        ivp,
        c,
        bm,
        am,
        al_put(fm, d0, xa_air_v_op_arg1(al_head(as)))
      );
    } else {
      return xa_air_usv_col_insts(insts, al_fx_add(i, int64_t{1}), n, ivp, c, bm, am, fm);
    }
  }
}

/// Verify every use of `ivp`, `bm`, `am`, `fm` in `cblks` is strictly inside allowed IV-unboxing roles.
// local
[[nodiscard]] AlVal xa_air_usv_all_uses_ok_p(auto cblks, auto fh, int64_t pidx, auto ivp, auto ivx, auto sar0, auto cid, auto bm, auto am, auto fm) {
  if (al_is_null(cblks)) {
    return true;
  } else {
    const auto blk = al_head(cblks);
    const auto insts = xa_air_blk_insts(blk);
    const auto tm = xa_air_blk_term(blk);
    if (al_truthy(xa_air_usv_insts_ok_p(insts, int64_t{0}, al_len(insts), ivp, sar0, cid, bm, am, fm)) &&
      al_truthy(xa_air_usv_term_ok_p(tm, fh, pidx, ivp, bm, am, fm))) {
      return xa_air_usv_all_uses_ok_p(al_tail(cblks), fh, pidx, ivp, ivx, sar0, cid, bm, am, fm);
    } else {
      return nullptr;
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_usv_insts_ok_p(std::vector<AlVal> insts, int64_t i, int64_t n, auto ivp, auto sar0, auto cid, auto bm, auto am, auto fm) {
  if (i >= n) {
    return true;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto ds = xa_air_inst_dsts(ins);
    const auto d0 = al_if((al_is_pair(ds) && al_is_null(al_tail(ds))), [&]() { return xa_air_v_dst_name(al_head(ds)); }, [&]() { return nullptr; });
    const auto ok = [&]() -> AlVal {
      if ((!al_is_null(d0)) &&
        (al_has(bm, d0) ||
          al_has(am, d0) ||
          al_has(fm, d0) ||
          al_equal(d0, sar0) ||
          al_equal(d0, cid))) {
        return true;
      } else {
        return xa_air_usv_ops_free_p(xa_air_inst_args(ins), ivp, bm, am, fm);
      }
    }();
    if (al_truthy(ok)) {
      return xa_air_usv_insts_ok_p(insts, al_fx_add(i, int64_t{1}), n, ivp, sar0, cid, bm, am, fm);
    } else {
      return nullptr;
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_usv_bref_free_p(auto as, auto ivp, auto bm, auto am, auto fm) {
  if (al_is_null(as)) {
    return true;
  } else if (al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var")) &&
    al_truthy([&]() -> AlVal {
      const auto v = xa_air_v_op_arg1(al_head(as));
      return (al_equal(v, ivp) || al_has(bm, v) || al_has(am, v) || al_has(fm, v));
    }())) {
    return nullptr;
  } else {
    return xa_air_usv_bref_free_p(al_tail(as), ivp, bm, am, fm);
  }
}

// local
[[nodiscard]] AlVal xa_air_usv_ops_free_p(auto as, auto ivp, auto bm, auto am, auto fm) {
  if (al_is_null(as)) {
    return true;
  } else if (al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var")) &&
    al_truthy([&]() -> AlVal {
      const auto v = xa_air_v_op_arg1(al_head(as));
      return (al_equal(v, ivp) || al_has(bm, v) || al_has(am, v) || al_has(fm, v));
    }())) {
    return nullptr;
  } else if (al_eq(xa_air_v_op_tag(al_head(as)), al_sym("blk-ref")) &&
    (!(al_truthy(xa_air_usv_bref_free_p(xa_air_v_op_arg2(al_head(as)), ivp, bm, am, fm))))) {
    return nullptr;
  } else if (al_eq(xa_air_v_op_tag(al_head(as)), al_sym("sw-arm")) &&
    al_truthy([&]() -> AlVal {
      const auto bref = xa_air_v_op_arg2(al_head(as));
      return (!(al_eq(xa_air_v_op_tag(bref), al_sym("blk-ref")) &&
        al_truthy(xa_air_usv_bref_free_p(xa_air_v_op_arg2(bref), ivp, bm, am, fm))));
    }())) {
    return nullptr;
  } else {
    return xa_air_usv_ops_free_p(al_tail(as), ivp, bm, am, fm);
  }
}

// local
[[nodiscard]] AlVal xa_air_usv_term_ok_p(auto tm, auto fh, int64_t pidx, auto ivp, auto bm, auto am, auto fm) {
  if (al_is_null(tm)) {
    return true;
  } else {
    const auto top = al_str(xa_air_term_op(tm));
    const auto tas = xa_air_term_args(tm);
    if (al_equal(top, "jump") &&
      al_is_pair(tas) &&
      al_is_null(al_tail(tas)) &&
      al_eq(xa_air_v_op_tag(al_head(tas)), al_sym("blk-ref")) &&
      al_equal(xa_air_v_op_arg1(al_head(tas)), fh)) {
      const auto jargs = xa_air_v_op_arg2(al_head(tas));
      return al_and(
        (pidx < xa_list_len(jargs)),
        [&]() -> AlVal {
          return al_and(
            al_eq(xa_air_v_op_tag(al_nth(pidx, jargs)), al_sym("var")),
            [&]() -> AlVal {
              return al_and(
                al_has(fm, xa_air_v_op_arg1(al_nth(pidx, jargs))),
                [&]() -> AlVal {
                  return xa_air_usv_ops_free_p(
                    xa_word_ziv_list_set(jargs, pidx, al_list(al_sym("imm-i"), int64_t{0}), nullptr),
                    ivp,
                    bm,
                    am,
                    fm
                  );
                }
              );
            }
          );
        }
      );
    } else {
      return xa_air_usv_ops_free_p(tas, ivp, bm, am, fm);
    }
  }
}

/// Rewrite cloned loop blocks `cblks` to carry raw `(sar0 i64)` instead of tagged `(ivp val (fix))`.
// local
[[nodiscard]] AlVal xa_air_usv_rw_blks(auto cblks, auto fh, int64_t pidx, auto sar0, int64_t cu, auto cid, auto lm_op, auto sw, auto cmp_op, auto bm, auto am, auto fm, auto acc) {
  if (al_is_null(cblks)) {
    return al_reverse(acc);
  } else {
    const auto blk = al_head(cblks);
    const auto bn = xa_air_blk_name(blk);
    const auto is_h = al_equal(bn, fh);
    const auto ps = al_if(al_truthy(is_h), [&]() { return xa_word_ziv_list_set(xa_air_blk_params(blk), pidx, al_list(sar0, "i64"), nullptr); }, [&]() { return xa_air_blk_params(blk); });
    const auto insts = xa_air_blk_insts(blk);
    const auto ni = xa_air_usv_rw_insts(
      insts,
      int64_t{0},
      al_len(insts),
      sar0,
      cu,
      cid,
      lm_op,
      sw,
      cmp_op,
      bm,
      am,
      fm,
      nullptr
    );
    const auto tm = xa_air_blk_term(blk);
    const auto ntm = [&]() -> AlVal {
      if ((!al_is_null(tm)) &&
        al_equal(al_str(xa_air_term_op(tm)), "jump") &&
        al_truthy([&]() -> AlVal {
          const auto tas = xa_air_term_args(tm);
          return (al_is_pair(tas) &&
            al_is_null(al_tail(tas)) &&
            al_eq(xa_air_v_op_tag(al_head(tas)), al_sym("blk-ref")) &&
            al_equal(xa_air_v_op_arg1(al_head(tas)), fh));
        }())) {
        const auto jref = al_head(xa_air_term_args(tm));
        const auto jargs = xa_air_v_op_arg2(jref);
        const auto fv = xa_air_v_op_arg1(al_nth(pidx, jargs));
        return xa_air_mk_term(
          "jump",
          al_list(
            al_list(
              al_sym("blk-ref"),
              fh,
              xa_word_ziv_list_set(jargs, pidx, al_list(al_sym("var"), al_get(fm, fv)), nullptr)
            )
          ),
          xa_air_term_src(tm),
          xa_air_term_attrs(tm)
        );
      } else {
        return tm;
      }
    }();
    return xa_air_usv_rw_blks(
      al_tail(cblks),
      fh,
      pidx,
      sar0,
      cu,
      cid,
      lm_op,
      sw,
      cmp_op,
      bm,
      am,
      fm,
      al_cons(xa_air_mk_blk(xa_air_blk_id(blk), bn, ps, ni, ntm, xa_air_blk_attrs(blk)), acc)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_usv_rw_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto sar0, int64_t cu, auto cid, auto lm_op, auto sw, auto cmp_op, auto bm, auto am, auto fm, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto ds = xa_air_inst_dsts(ins);
    const auto d0 = al_if((al_is_pair(ds) && al_is_null(al_tail(ds))), [&]() { return xa_air_v_dst_name(al_head(ds)); }, [&]() { return nullptr; });
    if ((!al_is_null(d0)) && (al_has(bm, d0) || al_has(fm, d0) || al_equal(d0, sar0))) {
      return xa_air_usv_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        sar0,
        cu,
        cid,
        lm_op,
        sw,
        cmp_op,
        bm,
        am,
        fm,
        acc
      );
    } else if ((!al_is_null(d0)) && al_has(am, d0)) {
      return xa_air_usv_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        sar0,
        cu,
        cid,
        lm_op,
        sw,
        cmp_op,
        bm,
        am,
        fm,
        al_cons(xa_air_mk_inst(
          ds,
          "l.add",
          al_list(al_list(al_sym("var"), sar0), al_list(al_sym("imm-i"), cu)),
          nullptr,
          xa_air_inst_src(ins),
          nullptr
        ), acc)
      );
    } else if ((!al_is_null(d0)) && al_equal(d0, cid)) {
      const auto na = al_if(al_truthy(sw), [&]() { return al_list(lm_op, al_list(al_sym("var"), sar0)); }, [&]() { return al_list(al_list(al_sym("var"), sar0), lm_op); });
      return xa_air_usv_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        sar0,
        cu,
        cid,
        lm_op,
        sw,
        cmp_op,
        bm,
        am,
        fm,
        al_cons(xa_air_mk_inst(ds, cmp_op, na, xa_air_inst_facts(ins), xa_air_inst_src(ins), nullptr), acc)
      );
    } else {
      return xa_air_usv_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        sar0,
        cu,
        cid,
        lm_op,
        sw,
        cmp_op,
        bm,
        am,
        fm,
        al_cons(ins, acc)
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_usv_find_sar0(std::vector<AlVal> fi, int64_t i, int64_t n, auto ivx) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(fi, i);
    const auto ds = xa_air_inst_dsts(ins);
    const auto as = xa_air_inst_args(ins);
    if (al_equal(al_str(xa_air_inst_op(ins)), "l.sar") &&
      al_is_pair(ds) &&
      al_is_null(al_tail(ds)) &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), ivx) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{3})) {
      return xa_air_v_dst_name(al_head(ds));
    } else {
      return xa_air_usv_find_sar0(fi, al_fx_add(i, int64_t{1}), n, ivx);
    }
  }
}

/// Replace `xa-air-opt-loop-unbox-iv-sar` with post-DCE whole-function `xa-air-opt-unbox-sar-fn` that scans every
/// `loop-header` block carrying `(ivp val (fix))` with a hoisted `sar0 = (l.sar (l.val.bits ivp) 3)` and single
/// dominating entry edge (e.g. BCE fast clone `entry_lf0`), unboxing `(ivp val)` -> `(sar0 i64)` with zero dead-block interference.
// local
[[nodiscard]] AlVal xa_air_usv_collect_preds(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto hnm, auto ent_acc, auto back_acc) {
  if (b >= nb) {
    return al_cons(ent_acc, back_acc);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto tm = xa_air_blk_term(blk);
    const auto tas = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
    const auto hits = xa_air_usv_brefs_to(tas, hnm, int64_t{0}, nullptr);
    if (al_is_null(hits)) {
      return xa_air_usv_collect_preds(blocks, al_fx_add(b, int64_t{1}), nb, hnm, ent_acc, back_acc);
    } else if (al_equal(al_str(xa_air_term_op(tm)), "jump") && (xa_list_len(hits) == int64_t{1})) {
      return xa_air_usv_collect_preds(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        hnm,
        ent_acc,
        al_cons(al_cons(b, al_head(hits)), back_acc)
      );
    } else {
      return xa_air_usv_collect_preds(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        hnm,
        al_cons(al_cons(b, hits), ent_acc),
        back_acc
      );
    }
  }
}

/// Collect all incoming edges targeting `hnm`, including nested `sw-arm` targets (which mark `'sw` so the pass rejects).
// local
[[nodiscard]] AlVal xa_air_usv_brefs_to(auto tas, auto hnm, int64_t idx, auto acc) {
  if (al_is_null(tas)) {
    return al_reverse(acc);
  } else {
    const auto a = al_head(tas);
    const auto tg = xa_air_v_op_tag(a);
    if (al_eq(tg, al_sym("blk-ref")) && al_equal(xa_air_v_op_arg1(a), hnm)) {
      return xa_air_usv_brefs_to(
        al_tail(tas),
        hnm,
        al_fx_add(idx, int64_t{1}),
        al_cons(al_cons(idx, xa_air_v_op_arg2(a)), acc)
      );
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      const auto bref = xa_air_v_op_arg2(a);
      return xa_air_usv_brefs_to(
        al_tail(tas),
        hnm,
        al_fx_add(idx, int64_t{1}),
        [&]() -> AlVal {
          if ((!(al_eq(xa_air_v_op_tag(bref), al_sym("blk-ref")))) ||
            al_equal(xa_air_v_op_arg1(bref), hnm)) {
            return al_cons(al_cons(int64_t{-1}, nullptr), acc);
          } else {
            return acc;
          }
        }()
      );
    } else {
      return xa_air_usv_brefs_to(al_tail(tas), hnm, al_fx_add(idx, int64_t{1}), acc);
    }
  }
}

/// Infer constant positive multiple-of-8 stride `c` across all back-edge jump args at `pidx`, else -1.
// local
[[nodiscard]] int64_t xa_air_usv_infer_stride(auto backs, std::vector<AlVal> blocks, int64_t pidx, auto ivp, int64_t c) {
  if (al_is_null(backs)) {
    return c;
  } else {
    const auto b = al_head(al_head(backs));
    const auto jargs = al_tail(al_tail(al_head(backs)));
    const auto arg = al_if((pidx < xa_list_len(jargs)), [&]() { return al_nth(pidx, jargs); }, [&]() { return nullptr; });
    if (al_is_null(arg) || (!(al_eq(xa_air_v_op_tag(arg), al_sym("var"))))) {
      return int64_t{-1};
    } else {
      const auto st = xa_air_usv_back_step(
        xa_air_blk_insts(al_vec_ref(blocks, b)),
        xa_air_v_op_arg1(arg),
        ivp
      );
      if ((st <= int64_t{8}) || (!((st & int64_t{7}) == int64_t{0}))) {
        return int64_t{-1};
      } else if ((c > int64_t{0}) && (!(st == c))) {
        return int64_t{-1};
      } else {
        return xa_air_usv_infer_stride(al_tail(backs), blocks, pidx, ivp, st);
      }
    }
  }
}

// local
[[nodiscard]] int64_t xa_air_usv_back_step(std::vector<AlVal> insts, auto fv, auto ivp) {
  const auto n = al_len(insts);
  const auto fi = xa_word_l_find_def(insts, int64_t{0}, n, fv);
  const auto fop = al_if(al_is_null(fi), [&]() { return ""; }, [&]() { return al_str(xa_air_inst_op(fi)); });
  const auto fas = al_if(al_is_null(fi), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(fi); });
  if (!(al_equal(fop, "l.fix.word") &&
    al_is_pair(fas) &&
    al_is_null(al_tail(fas)) &&
    al_eq(xa_air_v_op_tag(al_head(fas)), al_sym("var")))) {
    return int64_t{-1};
  } else {
    const auto ai = xa_word_l_find_def(insts, int64_t{0}, n, xa_air_v_op_arg1(al_head(fas)));
    const auto aop = al_if(al_is_null(ai), [&]() { return ""; }, [&]() { return al_str(xa_air_inst_op(ai)); });
    const auto aas = al_if(al_is_null(ai), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(ai); });
    if (!(al_equal(aop, "l.add") &&
      (xa_list_len(aas) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, aas)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, aas)), al_sym("imm-i")) &&
      al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, aas)))))) {
      return int64_t{-1};
    } else {
      const auto bi = xa_word_l_find_def(insts, int64_t{0}, n, xa_air_v_op_arg1(al_nth(int64_t{0}, aas)));
      const auto bop = al_if(al_is_null(bi), [&]() { return ""; }, [&]() { return al_str(xa_air_inst_op(bi)); });
      const auto bas = al_if(al_is_null(bi), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(bi); });
      if (al_equal(bop, "l.val.bits") &&
        al_is_pair(bas) &&
        al_is_null(al_tail(bas)) &&
        al_eq(xa_air_v_op_tag(al_head(bas)), al_sym("var")) &&
        al_equal(xa_air_v_op_arg1(al_head(bas)), ivp)) {
        return xa_air_v_op_arg1(al_nth(int64_t{1}, aas));
      } else {
        return int64_t{-1};
      }
    }
  }
}

/// Scan all `loop-header` blocks post-DCE and unbox `(ivp val (fix))` -> `(sar0 i64)` when safe.
// local
[[nodiscard]] AlVal xa_air_usv_try_hdr(std::vector<AlVal> blocks, int64_t h, int64_t nb, auto blkidx, auto valtbl) {
  const auto hblk = al_vec_ref(blocks, h);
  const auto hnm = xa_air_blk_name(hblk);
  const auto hps = xa_air_blk_params(hblk);
  const auto hi = xa_air_blk_insts(hblk);
  return xa_air_usv_try_params(blocks, h, nb, hnm, hps, int64_t{0}, hi, blkidx, valtbl);
}

/// True when block `enm` terminates immediately (`ret` / `tailcall*`) and cannot reach `hnm`.
// local
[[nodiscard]] AlVal xa_air_usv_exit_blk_p(std::vector<AlVal> blocks, auto blkidx, auto enm) {
  const auto bid = al_get(blkidx, enm);
  const auto tm = al_if(al_is_null(bid), [&]() { return nullptr; }, [&]() { return xa_air_blk_term(al_vec_ref(blocks, bid)); });
  const auto op = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
  return (al_equal(op, "ret") ||
    al_equal(op, "tailcall") ||
    al_equal(op, "tailcall.u") ||
    al_equal(op, "tailcall.rt"));
}

/// True when `lv` is defined in `blocks` as `(l.val.bits ls)` (matching `lspec = ('val ls)`).
// local
[[nodiscard]] AlVal xa_air_usv_lv_matches_p(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto lv, auto lspec) {
  if (al_eq(al_head(lspec), al_sym("imm"))) {
    return nullptr;
  } else if (b >= nb) {
    return nullptr;
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, b));
    const auto di = xa_word_l_find_def(insts, int64_t{0}, al_len(insts), lv);
    if (al_is_null(di)) {
      return xa_air_usv_lv_matches_p(blocks, al_fx_add(b, int64_t{1}), nb, lv, lspec);
    } else {
      const auto as = xa_air_inst_args(di);
      return (al_equal(al_str(xa_air_inst_op(di)), "l.val.bits") &&
        al_is_pair(as) &&
        al_is_null(al_tail(as)) &&
        al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var")) &&
        al_equal(xa_air_v_op_arg1(al_head(as)), al_nth(int64_t{1}, lspec)));
    }
  }
}

/// Compute the set of `i64`/`b1` vars in `einsts` whose non-zero/true value is required by `ok` being true
/// (unwraps `ok = (l.ne a 0)`, `a = (l.and x y)`, `z = (l.zext i64 b)` in a bounded tail-recursive worklist).
// local
[[nodiscard]] AlVal xa_air_usv_req_set(std::vector<AlVal> einsts, int64_t n, auto wl, auto seen, int64_t fuel) {
  if (al_is_null(wl) || (fuel <= int64_t{0})) {
    return seen;
  } else {
    const auto v = al_head(wl);
    if (al_has(seen, v)) {
      return xa_air_usv_req_set(einsts, n, al_tail(wl), seen, fuel);
    } else {
      const auto seen1 = al_put(seen, v, true);
      const auto ins = xa_word_l_find_def(einsts, int64_t{0}, n, v);
      const auto op = al_if(al_is_null(ins), [&]() { return ""; }, [&]() { return al_str(xa_air_inst_op(ins)); });
      const auto as = al_if(al_is_null(ins), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(ins); });
      const auto wl1 = [&]() -> AlVal {
        if (al_equal(op, "l.ne") &&
          (xa_list_len(as) == int64_t{2}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{0})) {
          return al_cons(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), al_tail(wl));
        } else if (al_equal(op, "l.zext") &&
          (xa_list_len(as) == int64_t{2}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var"))) {
          return al_cons(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), al_tail(wl));
        } else if (al_equal(op, "l.and") && (xa_list_len(as) == int64_t{2})) {
          const auto w0 = al_if(al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")), [&]() { return al_cons(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), al_tail(wl)); }, [&]() { return al_tail(wl); });
          const auto w1 = al_if(al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")), [&]() { return al_cons(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), w0); }, [&]() { return w0; });
          return w1;
        } else {
          return al_tail(wl);
        }
      }();
      return xa_air_usv_req_set(einsts, n, wl1, seen1, al_fx_sub(fuel, int64_t{1}));
    }
  }
}

/// Verify `hblk` carries `"lv-bce-fh"`, its header branch exits immediately on `iv >= lim` (`ret`/`tailcall*`),
/// and `eblk`'s true-arm `br` condition strictly requires `lc = (l.add lv (i c)); cg = (l.gt lc lv)` on the exact
/// same `lspec` limit — proving `iv < lim <= INT64_MAX - c`, so tagged `iv + c` can NEVER wrap signed `i64`.
// local
[[nodiscard]] AlVal xa_air_usv_no_ovf_p(std::vector<AlVal> blocks, auto blkidx, auto hblk, auto eblk, int64_t earg_idx, auto cid, auto lspec, auto cmp_op, auto sw, int64_t c) {
  const auto htm = xa_air_blk_term(hblk);
  const auto etm = xa_air_blk_term(eblk);
  const auto htas = al_if(al_is_null(htm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(htm); });
  const auto etas = al_if(al_is_null(etm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(etm); });
  const auto ex_arm = [&]() -> AlVal {
    if ((!al_truthy(sw)) && al_equal(cmp_op, "l.ge")) {
      return int64_t{1};
    } else if ((!al_truthy(sw)) && al_equal(cmp_op, "l.lt")) {
      return int64_t{2};
    } else if (al_truthy(sw) && al_equal(cmp_op, "l.le")) {
      return int64_t{1};
    } else if (al_truthy(sw) && al_equal(cmp_op, "l.gt")) {
      return int64_t{2};
    } else {
      return int64_t{-1};
    }
  }();
  const auto cmp_ok = al_and(
    (ex_arm > int64_t{0}),
    [&]() -> AlVal {
      return al_and(
        (!al_is_null(htm)),
        [&]() -> AlVal {
          return al_and(
            al_equal(al_str(xa_air_term_op(htm)), "br"),
            [&]() -> AlVal {
              return al_and(
                (xa_list_len(htas) == int64_t{3}),
                [&]() -> AlVal {
                  return al_and(
                    al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, htas)), al_sym("var")),
                    [&]() -> AlVal {
                      return al_and(
                        al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, htas)), cid),
                        [&]() -> AlVal {
                          return al_and(
                            al_eq(xa_air_v_op_tag(al_nth(ex_arm, htas)), al_sym("blk-ref")),
                            [&]() -> AlVal {
                              return xa_air_usv_exit_blk_p(blocks, blkidx, xa_air_v_op_arg1(al_nth(ex_arm, htas)));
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
  const auto einsts = xa_air_blk_insts(eblk);
  const auto en = al_len(einsts);
  const auto ok_v = [&]() -> AlVal {
    if ((!al_is_null(etm)) &&
      al_equal(al_str(xa_air_term_op(etm)), "br") &&
      (earg_idx == int64_t{1}) &&
      (xa_list_len(etas) == int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, etas)), al_sym("var"))) {
      return xa_air_v_op_arg1(al_nth(int64_t{0}, etas));
    } else {
      return nullptr;
    }
  }();
  const auto req = al_if(al_is_null(ok_v), [&]() { return nullptr; }, [&]() { return xa_air_usv_req_set(einsts, en, al_list(ok_v), AlMap{}, int64_t{64}); });
  const auto eb_ok = al_and(
    (!al_is_null(req)),
    [&]() -> AlVal {
      return xa_air_usv_eb_has_ovf_chk_p(blocks, einsts, int64_t{0}, en, c, lspec, req);
    }
  );
  return al_and(
    xa_air_opt_licm_tag_p(xa_air_blk_attrs(hblk), "lv-bce-fh"),
    [&]() -> AlVal {
      return al_and(cmp_ok, [&]() -> AlVal { return eb_ok; });
    }
  );
}

/// True when `einsts` contains `lc = (l.add lv (i c))` followed by `cg = (l.gt lc lv)` with `cg` in `req` and `lv` == `lspec`.
// local
[[nodiscard]] AlVal xa_air_usv_eb_has_ovf_chk_p(std::vector<AlVal> blocks, std::vector<AlVal> einsts, int64_t i, int64_t n, int64_t c, auto lspec, auto req) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(einsts, i);
    const auto ds = xa_air_inst_dsts(ins);
    const auto as = xa_air_inst_args(ins);
    if (al_equal(al_str(xa_air_inst_op(ins)), "l.add") &&
      al_is_pair(ds) &&
      al_is_null(al_tail(ds)) &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), c) &&
      al_truthy(xa_air_usv_lv_matches_p(
        blocks,
        int64_t{0},
        al_len(blocks),
        xa_air_v_op_arg1(al_nth(int64_t{0}, as)),
        lspec
      )) &&
      al_truthy(xa_air_usv_eb_has_gt_p(
        einsts,
        al_fx_add(i, int64_t{1}),
        n,
        xa_air_v_dst_name(al_head(ds)),
        xa_air_v_op_arg1(al_nth(int64_t{0}, as)),
        req
      ))) {
      return true;
    } else {
      return xa_air_usv_eb_has_ovf_chk_p(blocks, einsts, al_fx_add(i, int64_t{1}), n, c, lspec, req);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_usv_eb_has_gt_p(std::vector<AlVal> einsts, int64_t i, int64_t n, auto lc, auto lv, auto req) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(einsts, i);
    const auto ds = xa_air_inst_dsts(ins);
    const auto as = xa_air_inst_args(ins);
    if (al_equal(al_str(xa_air_inst_op(ins)), "l.gt") &&
      al_is_pair(ds) &&
      al_is_null(al_tail(ds)) &&
      al_has(req, xa_air_v_dst_name(al_head(ds))) &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), lc) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), lv)) {
      return true;
    } else {
      return xa_air_usv_eb_has_gt_p(einsts, al_fx_add(i, int64_t{1}), n, lc, lv, req);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_usv_try_params(std::vector<AlVal> blocks, int64_t h, int64_t nb, auto hnm, auto ps, int64_t pidx, std::vector<AlVal> hi, auto blkidx, auto valtbl) {
  if (al_is_null(ps)) {
    return nullptr;
  } else {
    const auto p = al_head(ps);
    const auto ivp = xa_air_v_dst_name(p);
    const auto is_fix = al_and(
      al_equal(al_str(xa_air_v_param_type(p)), "val"),
      [&]() -> AlVal {
        return xa_air_opt_licm_tag_p(xa_air_v_param_facts(p), "fix");
      }
    );
    const auto ivx = al_if(al_truthy(is_fix), [&]() { return xa_air_opt_loop_find_ivx(hi, int64_t{0}, al_len(hi), ivp); }, [&]() { return nullptr; });
    const auto sar0 = al_if(al_is_null(ivx), [&]() { return nullptr; }, [&]() { return xa_air_usv_find_sar0(hi, int64_t{0}, al_len(hi), ivx); });
    if (al_is_null(sar0) ||
      (!(al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_vec_ref(blocks, h)), "lv-bce-fh"))))) {
      return xa_air_usv_try_params(
        blocks,
        h,
        nb,
        hnm,
        al_tail(ps),
        al_fx_add(pidx, int64_t{1}),
        hi,
        blkidx,
        valtbl
      );
    } else {
      const auto pr = xa_air_usv_collect_preds(blocks, int64_t{0}, nb, hnm, nullptr, nullptr);
      const auto ents = al_head(pr);
      const auto backs = al_tail(pr);
      const auto c = [&]() -> AlVal {
        if ((xa_list_len(ents) == int64_t{1}) &&
          (xa_list_len(al_tail(al_head(ents))) == int64_t{1}) &&
          (al_head(al_head(al_tail(al_head(ents)))) >= int64_t{0}) &&
          al_is_pair(backs)) {
          return xa_air_usv_infer_stride(backs, blocks, pidx, ivp, int64_t{0});
        } else {
          return int64_t{-1};
        }
      }();
      if (c <= int64_t{8}) {
        return xa_air_usv_try_params(
          blocks,
          h,
          nb,
          hnm,
          al_tail(ps),
          al_fx_add(pidx, int64_t{1}),
          hi,
          blkidx,
          valtbl
        );
      } else {
        const auto eb = al_head(al_head(ents));
        const auto ehit = al_head(al_tail(al_head(ents)));
        const auto earg_idx = al_head(ehit);
        const auto edps = al_tail(ehit);
        const auto eblk = al_vec_ref(blocks, eb);
        const auto blist = xa_air_usv_vec_to_list(blocks, int64_t{0}, nb, eb, nullptr);
        const auto ck = xa_air_usv_check(
          blist,
          hnm,
          pidx,
          ivp,
          ivx,
          sar0,
          c,
          valtbl,
          xa_air_blk_params(al_at_c<0>(blocks))
        );
        if (al_is_null(ck) ||
          (!(al_truthy(xa_air_usv_no_ovf_p(
            blocks,
            blkidx,
            al_vec_ref(blocks, h),
            eblk,
            earg_idx,
            al_nth(int64_t{3}, ck),
            al_nth(int64_t{4}, ck),
            al_nth(int64_t{6}, ck),
            al_nth(int64_t{5}, ck),
            c
          )))) ||
          (!(al_truthy(xa_air_usv_ops_free_p(
            xa_air_blk_insts_args_all(eblk),
            ivp,
            al_nth(int64_t{0}, ck),
            al_nth(int64_t{1}, ck),
            al_nth(int64_t{2}, ck)
          ))))) {
          return xa_air_usv_try_params(
            blocks,
            h,
            nb,
            hnm,
            al_tail(ps),
            al_fx_add(pidx, int64_t{1}),
            hi,
            blkidx,
            valtbl
          );
        } else {
          const auto b0_b = xa_air_opt_loop_fresh_blk("lv_ub", "", int64_t{0}, valtbl, AlMap{});
          const auto b0_u = xa_air_opt_loop_fresh_blk("lv_u0", "", int64_t{0}, valtbl, al_put(AlMap{}, b0_b, true));
          const auto tk1 = al_put(al_put(AlMap{}, b0_b, true), b0_u, true);
          const auto init_op = al_nth(pidx, edps);
          const auto i0 = xa_air_mk_inst(
            al_list(al_list(b0_b, "i64")),
            "l.val.bits",
            al_list(init_op),
            nullptr,
            nullptr,
            nullptr
          );
          const auto i1 = xa_air_mk_inst(
            al_list(al_list(b0_u, "i64")),
            "l.sar",
            al_list(al_list(al_sym("var"), b0_b), al_list(al_sym("imm-i"), int64_t{3})),
            nullptr,
            nullptr,
            nullptr
          );
          const auto lspec = al_nth(int64_t{4}, ck);
          const auto lm_r = [&]() -> AlVal {
            if (al_eq(al_head(lspec), al_sym("imm"))) {
              return al_list(al_list(al_sym("imm-i"), al_nth(int64_t{1}, lspec)), al_list(i0, i1));
            } else {
              const auto lb = xa_air_opt_loop_fresh_blk("lv_lb", "", int64_t{0}, valtbl, tk1);
              const auto lu = xa_air_opt_loop_fresh_blk("lv_lu", "", int64_t{0}, valtbl, al_put(tk1, lb, true));
              return al_list(
                al_list(al_sym("var"), lu),
                al_list(
                  i0,
                  i1,
                  xa_air_mk_inst(
                    al_list(al_list(lb, "i64")),
                    "l.val.bits",
                    al_list(al_list(al_sym("var"), al_nth(int64_t{1}, lspec))),
                    nullptr,
                    nullptr,
                    nullptr
                  ),
                  xa_air_mk_inst(
                    al_list(al_list(lu, "i64")),
                    "l.sar",
                    al_list(al_list(al_sym("var"), lb), al_list(al_sym("imm-i"), int64_t{3})),
                    nullptr,
                    nullptr,
                    nullptr
                  )
                )
              );
            }
          }();
          const auto etm = xa_air_blk_term(eblk);
          const auto etas = xa_word_ziv_list_set(
            xa_air_term_args(etm),
            earg_idx,
            al_list(
              al_sym("blk-ref"),
              hnm,
              xa_word_ziv_list_set(edps, pidx, al_list(al_sym("var"), b0_u), nullptr)
            ),
            nullptr
          );
          const auto neblk = xa_air_mk_blk(
            eb,
            xa_air_blk_name(eblk),
            xa_air_blk_params(eblk),
            xa_air_list_to_vec(
              al_append(al_reverse(xa_air_opt_gvn_prefix(
                xa_air_blk_insts(eblk),
                int64_t{0},
                al_len(xa_air_blk_insts(eblk)),
                nullptr
              )), al_nth(int64_t{1}, lm_r))
            ),
            xa_air_mk_term(xa_air_term_op(etm), etas, xa_air_term_src(etm), xa_air_term_attrs(etm)),
            xa_air_blk_attrs(eblk)
          );
          const auto rblks = xa_air_usv_rw_blks(
            blist,
            hnm,
            pidx,
            sar0,
            al_shr(c, int64_t{3}),
            al_nth(int64_t{3}, ck),
            al_nth(int64_t{0}, lm_r),
            al_nth(int64_t{5}, ck),
            al_nth(int64_t{6}, ck),
            al_nth(int64_t{0}, ck),
            al_nth(int64_t{1}, ck),
            al_nth(int64_t{2}, ck),
            nullptr
          );
          return xa_air_usv_repack_blks(rblks, eb, neblk, int64_t{0}, nb, nullptr);
        }
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_usv_vec_to_list(std::vector<AlVal> blocks, int64_t i, int64_t nb, int64_t skip, auto acc) {
  if (i >= nb) {
    return al_reverse(acc);
  } else {
    return xa_air_usv_vec_to_list(
      blocks,
      al_fx_add(i, int64_t{1}),
      nb,
      skip,
      al_if((i == skip), [&]() { return acc; }, [&]() { return al_cons(al_vec_ref(blocks, i), acc); })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_usv_repack_blks(auto rblks, int64_t eb, auto neblk, int64_t i, int64_t nb, auto acc) {
  if (i >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else if (i == eb) {
    return xa_air_usv_repack_blks(
      rblks,
      eb,
      neblk,
      al_fx_add(i, int64_t{1}),
      nb,
      al_cons(neblk, acc)
    );
  } else {
    return xa_air_usv_repack_blks(
      al_tail(rblks),
      eb,
      neblk,
      al_fx_add(i, int64_t{1}),
      nb,
      al_cons(al_head(rblks), acc)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_blk_insts_args_all(auto blk) {
  return xa_air_usv_insts_args_loop(
    xa_air_blk_insts(blk),
    int64_t{0},
    al_len(xa_air_blk_insts(blk)),
    nullptr
  );
}

// local
[[nodiscard]] AlVal xa_air_usv_insts_args_loop(std::vector<AlVal> insts, int64_t i, int64_t n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    return xa_air_usv_insts_args_loop(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      xa_rev_prepend(xa_air_inst_args(al_vec_ref(insts, i)), acc)
    );
  }
}

/// Public entry: Post-DCE raw-IV unboxing for BCE fast-clone loop headers with hoisted `lv_s* = (l.sar iv 3)`.
[[nodiscard]] AlVal xa_air_opt_unbox_sar_fn(auto fn) {
  if (!al_truthy(xa_air_opt_loop_enabled_p(fn))) {
    return fn;
  } else {
    const auto blocks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blocks);
    const auto blkidx = xa_air_fn_blkidx(fn);
    const auto vt = xa_air_fn_valtbl(fn);
    const auto nb2 = xa_air_usv_scan_hdrs(blocks, int64_t{0}, nb, blkidx, vt);
    if (al_is_null(nb2)) {
      return fn;
    } else {
      return xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn, nb2));
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_usv_scan_hdrs(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto blkidx, auto vt) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto hit = al_if(al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "loop-header")), [&]() { return xa_air_usv_try_hdr(blocks, b, nb, blkidx, vt); }, [&]() { return nullptr; });
    if (!al_is_null(hit)) {
      return hit;
    } else {
      return xa_air_usv_scan_hdrs(blocks, al_fx_add(b, int64_t{1}), nb, blkidx, vt);
    }
  }
}

/// True when no block outside `bset` uses any variable in `dset` (traverses `var`, `blk-ref`, and `sw-arm`).
[[nodiscard]] AlVal xa_air_sbb_no_escape_p(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto bset, auto dset) {
  if (b >= nb) {
    return true;
  } else if (al_has(bset, b)) {
    return xa_air_sbb_no_escape_p(blocks, al_fx_add(b, int64_t{1}), nb, bset, dset);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto tm = xa_air_blk_term(blk);
    if (al_truthy(xa_air_sbb_insts_uses_any_p(insts, int64_t{0}, al_len(insts), dset)) ||
      ((!al_is_null(tm)) && al_truthy(xa_air_sbb_ops_uses_any_p(xa_air_term_args(tm), dset)))) {
      return nullptr;
    } else {
      return xa_air_sbb_no_escape_p(blocks, al_fx_add(b, int64_t{1}), nb, bset, dset);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_sbb_ops_uses_any_p(auto as, auto dset) {
  if (al_is_null(as)) {
    return nullptr;
  } else if (al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var")) &&
    al_has(dset, xa_air_v_op_arg1(al_head(as)))) {
    return true;
  } else if (al_eq(xa_air_v_op_tag(al_head(as)), al_sym("blk-ref")) &&
    al_truthy(xa_air_opt_shl3_any_watched_flat_p(xa_air_v_op_arg2(al_head(as)), dset))) {
    return true;
  } else if (al_eq(xa_air_v_op_tag(al_head(as)), al_sym("sw-arm")) &&
    al_truthy([&]() -> AlVal {
      const auto bref = xa_air_v_op_arg2(al_head(as));
      return al_or(
        (!(al_eq(xa_air_v_op_tag(bref), al_sym("blk-ref")))),
        [&]() -> AlVal {
          return xa_air_opt_shl3_any_watched_flat_p(xa_air_v_op_arg2(bref), dset);
        }
      );
    }())) {
    return true;
  } else {
    return xa_air_sbb_ops_uses_any_p(al_tail(as), dset);
  }
}

[[nodiscard]] AlVal xa_air_sbb_insts_uses_any_p(std::vector<AlVal> insts, int64_t i, int64_t n, auto dset) {
  if (i >= n) {
    return nullptr;
  } else if (al_truthy(xa_air_sbb_ops_uses_any_p(xa_air_inst_args(al_vec_ref(insts, i)), dset))) {
    return true;
  } else {
    return xa_air_sbb_insts_uses_any_p(insts, al_fx_add(i, int64_t{1}), n, dset);
  }
}

/// Count distinct `(data sym)` LUTs among optional `dconst` moves in `us`.
[[nodiscard]] int64_t xa_air_opt_licm_cnt_opt_dconst(auto us, auto opt, auto seen) {
  if (al_is_null(us)) {
    return al_len(seen);
  } else {
    const auto ins = al_head(us);
    const auto ds = xa_air_inst_dsts(ins);
    const auto dn = al_if(al_is_pair(ds), [&]() { return al_nth(int64_t{0}, al_head(ds)); }, [&]() { return nullptr; });
    return xa_air_opt_licm_cnt_opt_dconst(
      al_tail(us),
      opt,
      al_if(((!al_is_null(dn)) && al_has(opt, dn) && al_truthy(xa_air_opt_licm_dconst_p(ins))), [&]() { return al_put(seen, xa_air_v_op_arg1(al_head(xa_air_inst_args(ins))), true); }, [&]() { return seen; })
    );
  }
}

/// Drop optional `dconst` instructions when a safepoint-bearing loop has > 2 distinct LUTs.
[[nodiscard]] AlVal xa_air_opt_licm_drop_opt_dconst(auto us, auto opt, auto dropped, auto acc) {
  if (al_is_null(us)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(us);
    const auto dn = al_nth(int64_t{0}, al_head(xa_air_inst_dsts(ins)));
    const auto drop = al_or(
      al_and(al_has(opt, dn), [&]() -> AlVal { return xa_air_opt_licm_dconst_p(ins); }),
      [&]() -> AlVal {
        return xa_air_opt_licm_uses_dropped_p(ins, dropped);
      }
    );
    return xa_air_opt_licm_drop_opt_dconst(
      al_tail(us),
      opt,
      al_if(al_truthy(drop), [&]() { return al_put(dropped, dn, true); }, [&]() { return dropped; }),
      al_if(al_truthy(drop), [&]() { return acc; }, [&]() { return al_cons(ins, acc); })
    );
  }
}

/// Depth-0 leaf `(l.sar opnd (i 3))` rewrite: `(i K)`, `(l.shl x 3)` when `fits60(x)`, `(l.shl x K)` when `uw+K <= 63`,
/// or safe constant `l.add`/`l.sub` of `(l.shl x 3)` (`uw <= 55`, `|K| <= 2^20`, `(K & 7) == 0`).
// local
[[nodiscard]] AlVal xa_air_s3_try_op0(auto opnd, auto def_m, auto uw_m, auto valtbl) {
  if (al_eq(xa_air_v_op_tag(opnd), al_sym("imm-i"))) {
    const auto k = xa_air_v_op_arg1(opnd);
    if (al_truthy(xa_air_s3_fixnum_p(k))) {
      return al_list(al_sym("imm"), al_shr(k, int64_t{3}));
    } else {
      return nullptr;
    }
  } else if (al_eq(xa_air_v_op_tag(opnd), al_sym("var"))) {
    const auto v = xa_air_v_op_arg1(opnd);
    const auto r0 = xa_air_s3_try_rw(v, def_m, uw_m, valtbl);
    if (!al_is_null(r0)) {
      return r0;
    } else {
      const auto ins = al_get(def_m, v);
      if (al_is_null(ins)) {
        return nullptr;
      } else {
        const auto op = al_str(xa_air_inst_op(ins));
        const auto as = xa_air_inst_args(ins);
        if ((al_equal(op, "l.add") || al_equal(op, "l.sub")) &&
          al_is_pair(as) &&
          al_is_pair(al_tail(as)) &&
          al_is_null(al_tail(al_tail(as))) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
          al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, as)))) &&
          ((xa_air_v_op_arg1(al_nth(int64_t{1}, as)) & int64_t{7}) == int64_t{0}) &&
          (xa_air_v_op_arg1(al_nth(int64_t{1}, as)) >= int64_t{-1048576}) &&
          (xa_air_v_op_arg1(al_nth(int64_t{1}, as)) <= int64_t{1048576})) {
          const auto x = xa_air_s3_shl3_fit(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), def_m, uw_m, valtbl);
          const auto ux = al_if(al_is_null(x), [&]() { return nullptr; }, [&]() { return al_get(uw_m, x); });
          if ((!al_is_null(ux)) && (ux <= int64_t{55})) {
            return al_list(
              al_sym("bw"),
              op,
              al_list(al_sym("copy"), x),
              al_list(al_sym("imm"), al_shr(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{3}))
            );
          } else {
            return nullptr;
          }
        } else {
          return nullptr;
        }
      }
    }
  } else {
    return nullptr;
  }
}

// local
[[nodiscard]] AlVal xa_air_s3_try_op1(auto opnd, auto def_m, auto uw_m, auto valtbl) {
  const auto r0 = xa_air_s3_try_op0(opnd, def_m, uw_m, valtbl);
  if (!al_is_null(r0)) {
    return r0;
  } else if (!(al_eq(xa_air_v_op_tag(opnd), al_sym("var")))) {
    return nullptr;
  } else {
    const auto ins = al_get(def_m, xa_air_v_op_arg1(opnd));
    if (al_is_null(ins)) {
      return nullptr;
    } else {
      const auto op = al_str(xa_air_inst_op(ins));
      const auto as = xa_air_inst_args(ins);
      if ((al_equal(op, "l.or") || al_equal(op, "l.and") || al_equal(op, "l.xor")) &&
        al_is_pair(as) &&
        al_is_pair(al_tail(as)) &&
        al_is_null(al_tail(al_tail(as)))) {
        const auto ra = xa_air_s3_try_op0(al_nth(int64_t{0}, as), def_m, uw_m, valtbl);
        if (al_is_null(ra)) {
          return nullptr;
        } else {
          const auto rb = xa_air_s3_try_op0(al_nth(int64_t{1}, as), def_m, uw_m, valtbl);
          if (al_is_null(rb)) {
            return nullptr;
          } else {
            return al_list(al_sym("bw"), op, ra, rb);
          }
        }
      } else {
        return nullptr;
      }
    }
  }
}

/// Depth-2 non-recursive `(l.sar opnd (i 3))` rewriter.
[[nodiscard]] AlVal xa_air_s3_try_op(auto opnd, auto def_m, auto uw_m, auto valtbl, int64_t depth) {
  const auto r0 = al_if((depth <= int64_t{1}), [&]() { return xa_air_s3_try_op1(opnd, def_m, uw_m, valtbl); }, [&]() { return xa_air_s3_try_op0(opnd, def_m, uw_m, valtbl); });
  if ((!al_is_null(r0)) ||
    (depth <= int64_t{1}) ||
    (!(al_eq(xa_air_v_op_tag(opnd), al_sym("var"))))) {
    return r0;
  } else {
    const auto ins = al_get(def_m, xa_air_v_op_arg1(opnd));
    if (al_is_null(ins)) {
      return nullptr;
    } else {
      const auto op = al_str(xa_air_inst_op(ins));
      const auto as = xa_air_inst_args(ins);
      if ((al_equal(op, "l.or") || al_equal(op, "l.and") || al_equal(op, "l.xor")) &&
        al_is_pair(as) &&
        al_is_pair(al_tail(as)) &&
        al_is_null(al_tail(al_tail(as)))) {
        const auto ra = xa_air_s3_try_op1(al_nth(int64_t{0}, as), def_m, uw_m, valtbl);
        if (al_is_null(ra)) {
          return nullptr;
        } else {
          const auto rb = xa_air_s3_try_op1(al_nth(int64_t{1}, as), def_m, uw_m, valtbl);
          if (al_is_null(rb)) {
            return nullptr;
          } else {
            return al_list(al_sym("bw"), op, ra, rb);
          }
        }
      } else {
        return nullptr;
      }
    }
  }
}

/// Non-recursive depth-2 emitter for rewritten `(l.sar _ 3)` operand `r`.
// local
[[nodiscard]] AlVal xa_air_s3_emit_r0(auto r, auto pfx, auto valtbl, auto taken, auto acc) {
  if (al_eq(al_head(r), al_sym("copy"))) {
    return al_list(al_list(al_sym("var"), al_nth(int64_t{1}, r)), acc, taken);
  } else if (al_eq(al_head(r), al_sym("imm"))) {
    return al_list(al_list(al_sym("imm-i"), al_nth(int64_t{1}, r)), acc, taken);
  } else if (al_eq(al_head(r), al_sym("shl"))) {
    const auto t0 = xa_air_opt_loop_fresh_blk(pfx, "_s", int64_t{0}, valtbl, taken);
    const auto i0 = xa_air_mk_inst(
      al_list(al_list(t0, "i64")),
      "l.shl",
      al_list(
        al_list(al_sym("var"), al_nth(int64_t{1}, r)),
        al_list(al_sym("imm-i"), al_nth(int64_t{2}, r))
      ),
      nullptr,
      nullptr,
      nullptr
    );
    return al_list(al_list(al_sym("var"), t0), al_cons(i0, acc), al_put(taken, t0, true));
  } else {
    return nullptr;
  }
}

// local
[[nodiscard]] AlVal xa_air_s3_emit_r1(auto r, auto pfx, auto valtbl, auto taken, auto acc) {
  if (!(al_eq(al_head(r), al_sym("bw")))) {
    return xa_air_s3_emit_r0(r, pfx, valtbl, taken, acc);
  } else {
    const auto ea = xa_air_s3_emit_r0(al_nth(int64_t{2}, r), al_cat(pfx, "l"), valtbl, taken, acc);
    const auto eb = xa_air_s3_emit_r0(
      al_nth(int64_t{3}, r),
      al_cat(pfx, "r"),
      valtbl,
      al_nth(int64_t{2}, ea),
      al_nth(int64_t{1}, ea)
    );
    const auto t0 = xa_air_opt_loop_fresh_blk(pfx, "_b", int64_t{0}, valtbl, al_nth(int64_t{2}, eb));
    const auto i0 = xa_air_mk_inst(
      al_list(al_list(t0, "i64")),
      al_nth(int64_t{1}, r),
      al_list(al_nth(int64_t{0}, ea), al_nth(int64_t{0}, eb)),
      nullptr,
      nullptr,
      nullptr
    );
    return al_list(
      al_list(al_sym("var"), t0),
      al_cons(i0, al_nth(int64_t{1}, eb)),
      al_put(al_nth(int64_t{2}, eb), t0, true)
    );
  }
}

[[nodiscard]] AlVal xa_air_s3_emit_r(auto r, auto pfx, auto valtbl, auto taken, auto acc) {
  if (!(al_eq(al_head(r), al_sym("bw")))) {
    return xa_air_s3_emit_r0(r, pfx, valtbl, taken, acc);
  } else {
    const auto ea = xa_air_s3_emit_r1(al_nth(int64_t{2}, r), al_cat(pfx, "l"), valtbl, taken, acc);
    const auto eb = xa_air_s3_emit_r1(
      al_nth(int64_t{3}, r),
      al_cat(pfx, "r"),
      valtbl,
      al_nth(int64_t{2}, ea),
      al_nth(int64_t{1}, ea)
    );
    const auto t0 = xa_air_opt_loop_fresh_blk(pfx, "_b", int64_t{0}, valtbl, al_nth(int64_t{2}, eb));
    const auto i0 = xa_air_mk_inst(
      al_list(al_list(t0, "i64")),
      al_nth(int64_t{1}, r),
      al_list(al_nth(int64_t{0}, ea), al_nth(int64_t{0}, eb)),
      nullptr,
      nullptr,
      nullptr
    );
    return al_list(
      al_list(al_sym("var"), t0),
      al_cons(i0, al_nth(int64_t{1}, eb)),
      al_put(al_nth(int64_t{2}, eb), t0, true)
    );
  }
}

/// Non-recursive depth-2 `shl 3`-cancelled operand tree builder & emitter for `xa-air-s3-try-cmp`.
// local
[[nodiscard]] AlVal xa_air_s3_cmp_tree0(auto v, auto def_m, auto uw_m, auto valtbl) {
  const auto s0 = xa_air_s3_shl3_fit(v, def_m, uw_m, valtbl);
  if (!al_is_null(s0)) {
    return al_list(al_sym("var"), s0);
  } else {
    return nullptr;
  }
}

// local
[[nodiscard]] AlVal xa_air_s3_cmp_tree1(auto v, auto def_m, auto uw_m, auto valtbl) {
  const auto s0 = xa_air_s3_cmp_tree0(v, def_m, uw_m, valtbl);
  if (!al_is_null(s0)) {
    return s0;
  } else {
    const auto ins = al_get(def_m, v);
    if (al_is_null(ins)) {
      return nullptr;
    } else {
      const auto op = al_str(xa_air_inst_op(ins));
      const auto as = xa_air_inst_args(ins);
      if ((al_equal(op, "l.or") || al_equal(op, "l.and") || al_equal(op, "l.xor")) &&
        al_is_pair(as) &&
        al_is_pair(al_tail(as)) &&
        al_is_null(al_tail(al_tail(as))) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var"))) {
        const auto ra = xa_air_s3_cmp_tree0(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), def_m, uw_m, valtbl);
        if (al_is_null(ra)) {
          return nullptr;
        } else {
          const auto rb = xa_air_s3_cmp_tree0(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), def_m, uw_m, valtbl);
          if (al_is_null(rb)) {
            return nullptr;
          } else {
            return al_list(al_sym("bw"), op, ra, rb);
          }
        }
      } else {
        return nullptr;
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_s3_cmp_tree(auto v, auto def_m, auto uw_m, auto valtbl, int64_t depth) {
  const auto s0 = al_if((depth <= int64_t{1}), [&]() { return xa_air_s3_cmp_tree1(v, def_m, uw_m, valtbl); }, [&]() { return xa_air_s3_cmp_tree0(v, def_m, uw_m, valtbl); });
  if ((!al_is_null(s0)) || (depth <= int64_t{1})) {
    return s0;
  } else {
    const auto ins = al_get(def_m, v);
    if (al_is_null(ins)) {
      return nullptr;
    } else {
      const auto op = al_str(xa_air_inst_op(ins));
      const auto as = xa_air_inst_args(ins);
      if ((al_equal(op, "l.or") || al_equal(op, "l.and") || al_equal(op, "l.xor")) &&
        al_is_pair(as) &&
        al_is_pair(al_tail(as)) &&
        al_is_null(al_tail(al_tail(as))) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var"))) {
        const auto ra = xa_air_s3_cmp_tree1(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), def_m, uw_m, valtbl);
        if (al_is_null(ra)) {
          return nullptr;
        } else {
          const auto rb = xa_air_s3_cmp_tree1(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), def_m, uw_m, valtbl);
          if (al_is_null(rb)) {
            return nullptr;
          } else {
            return al_list(al_sym("bw"), op, ra, rb);
          }
        }
      } else {
        return nullptr;
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_s3_emit_ct1(auto ct, auto pfx, auto valtbl, auto taken, auto acc) {
  if (al_eq(al_head(ct), al_sym("var"))) {
    return al_list(ct, acc, taken);
  } else {
    const auto t0 = xa_air_opt_loop_fresh_blk(pfx, "_c", int64_t{0}, valtbl, taken);
    const auto i0 = xa_air_mk_inst(
      al_list(al_list(t0, "i64")),
      al_nth(int64_t{1}, ct),
      al_list(al_nth(int64_t{2}, ct), al_nth(int64_t{3}, ct)),
      nullptr,
      nullptr,
      nullptr
    );
    return al_list(al_list(al_sym("var"), t0), al_cons(i0, acc), al_put(taken, t0, true));
  }
}

// local
[[nodiscard]] AlVal xa_air_s3_emit_ct(auto ct, auto pfx, auto valtbl, auto taken, auto acc) {
  if (al_eq(al_head(ct), al_sym("var"))) {
    return al_list(ct, acc, taken);
  } else {
    const auto ea = xa_air_s3_emit_ct1(al_nth(int64_t{2}, ct), al_cat(pfx, "l"), valtbl, taken, acc);
    const auto eb = xa_air_s3_emit_ct1(
      al_nth(int64_t{3}, ct),
      al_cat(pfx, "r"),
      valtbl,
      al_nth(int64_t{2}, ea),
      al_nth(int64_t{1}, ea)
    );
    const auto t0 = xa_air_opt_loop_fresh_blk(pfx, "_c", int64_t{0}, valtbl, al_nth(int64_t{2}, eb));
    const auto i0 = xa_air_mk_inst(
      al_list(al_list(t0, "i64")),
      al_nth(int64_t{1}, ct),
      al_list(al_nth(int64_t{0}, ea), al_nth(int64_t{0}, eb)),
      nullptr,
      nullptr,
      nullptr
    );
    return al_list(
      al_list(al_sym("var"), t0),
      al_cons(i0, al_nth(int64_t{1}, eb)),
      al_put(al_nth(int64_t{2}, eb), t0, true)
    );
  }
}

/// Try bit-exact `shl 3` cancellation on a `b1` comparison `(l.eq/ne/lt/le/gt/ge a b)`.
[[nodiscard]] AlVal xa_air_s3_try_cmp(auto ins, auto op, auto ds, auto as, auto def_m, auto uw_m, auto valtbl, auto pfx, auto taken, auto acc) {
  if (!(al_truthy(xa_air_s3_cmp_op_p(op)) &&
    al_is_pair(ds) &&
    al_is_null(al_tail(ds)) &&
    al_equal(al_str(xa_air_v_param_type(al_head(ds))), "b1") &&
    al_is_pair(as) &&
    al_is_pair(al_tail(as)) &&
    al_is_null(al_tail(al_tail(as))))) {
    return nullptr;
  } else {
    const auto a0 = al_nth(int64_t{0}, as);
    const auto a1 = al_nth(int64_t{1}, as);
    const auto t0 = xa_air_v_op_tag(a0);
    const auto t1 = xa_air_v_op_tag(a1);
    const auto s0 = al_if(al_eq(t0, al_sym("var")), [&]() { return xa_air_s3_shl3_fit(xa_air_v_op_arg1(a0), def_m, uw_m, valtbl); }, [&]() { return nullptr; });
    const auto s1 = al_if(al_eq(t1, al_sym("var")), [&]() { return xa_air_s3_shl3_fit(xa_air_v_op_arg1(a1), def_m, uw_m, valtbl); }, [&]() { return nullptr; });
    if ((!al_is_null(s0)) && (!al_is_null(s1))) {
      return al_list(
        al_cons(xa_air_mk_inst(
          ds,
          op,
          al_list(al_list(al_sym("var"), s0), al_list(al_sym("var"), s1)),
          xa_air_inst_facts(ins),
          xa_air_inst_src(ins),
          nullptr
        ), acc),
        taken
      );
    } else if ((!al_is_null(s0)) &&
      al_eq(t1, al_sym("imm-i")) &&
      al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a1))) &&
      ((xa_air_v_op_arg1(a1) & int64_t{7}) == int64_t{0})) {
      return al_list(
        al_cons(xa_air_mk_inst(
          ds,
          op,
          al_list(
            al_list(al_sym("var"), s0),
            al_list(al_sym("imm-i"), al_shr(xa_air_v_op_arg1(a1), int64_t{3}))
          ),
          xa_air_inst_facts(ins),
          xa_air_inst_src(ins),
          nullptr
        ), acc),
        taken
      );
    } else if ((!al_is_null(s1)) &&
      al_eq(t0, al_sym("imm-i")) &&
      al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a0))) &&
      ((xa_air_v_op_arg1(a0) & int64_t{7}) == int64_t{0})) {
      return al_list(
        al_cons(xa_air_mk_inst(
          ds,
          op,
          al_list(
            al_list(al_sym("imm-i"), al_shr(xa_air_v_op_arg1(a0), int64_t{3})),
            al_list(al_sym("var"), s1)
          ),
          xa_air_inst_facts(ins),
          xa_air_inst_src(ins),
          nullptr
        ), acc),
        taken
      );
    } else if (al_eq(t0, al_sym("var")) &&
      al_eq(t1, al_sym("imm-i")) &&
      al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a1))) &&
      (xa_air_v_op_arg1(a1) >= int64_t{0}) &&
      ((xa_air_v_op_arg1(a1) & int64_t{7}) == int64_t{0})) {
      const auto ap = xa_air_s3_and_shl3(xa_air_v_op_arg1(a0), def_m);
      if (!al_is_null(ap)) {
        const auto ta = xa_air_opt_loop_fresh_blk(pfx, "_m", int64_t{0}, valtbl, taken);
        const auto ia = xa_air_mk_inst(
          al_list(al_list(ta, "i64")),
          "l.and",
          al_list(al_list(al_sym("var"), al_head(ap)), al_list(al_sym("imm-i"), al_tail(ap))),
          nullptr,
          nullptr,
          nullptr
        );
        const auto ic = xa_air_mk_inst(
          ds,
          op,
          al_list(
            al_list(al_sym("var"), ta),
            al_list(al_sym("imm-i"), al_shr(xa_air_v_op_arg1(a1), int64_t{3}))
          ),
          xa_air_inst_facts(ins),
          xa_air_inst_src(ins),
          nullptr
        );
        return al_list(al_cons(ic, al_cons(ia, acc)), al_put(taken, ta, true));
      } else {
        const auto ct = xa_air_s3_cmp_tree(xa_air_v_op_arg1(a0), def_m, uw_m, valtbl, int64_t{2});
        if (al_is_null(ct)) {
          return nullptr;
        } else {
          const auto ec = xa_air_s3_emit_ct(ct, pfx, valtbl, taken, acc);
          const auto ic = xa_air_mk_inst(
            ds,
            op,
            al_list(
              al_nth(int64_t{0}, ec),
              al_list(al_sym("imm-i"), al_shr(xa_air_v_op_arg1(a1), int64_t{3}))
            ),
            xa_air_inst_facts(ins),
            xa_air_inst_src(ins),
            nullptr
          );
          return al_list(al_cons(ic, al_nth(int64_t{1}, ec)), al_nth(int64_t{2}, ec));
        }
      }
    } else {
      return nullptr;
    }
  }
}

/// Map every proven immutable object-length load `(l.load i64 base 3/6)` (guaranteed `0 <= len < 2^56`) to its defining block index `b`.
[[nodiscard]] AlVal xa_air_bp_objlen_def_blk(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto valtbl, auto m) {
  if (b >= nb) {
    return m;
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, b));
    return xa_air_bp_objlen_def_blk(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      valtbl,
      xa_air_bp_objlen_insts(insts, int64_t{0}, al_len(insts), b, valtbl, m)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_bp_objlen_insts(std::vector<AlVal> insts, int64_t i, int64_t n, int64_t b, auto valtbl, auto m) {
  if (i >= n) {
    return m;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto ds = xa_air_inst_dsts(ins);
    const auto as = xa_air_inst_args(ins);
    const auto ok = al_and(
      al_equal(al_str(xa_air_inst_op(ins)), "l.load"),
      [&]() -> AlVal {
        return al_and(
          al_is_pair(ds),
          [&]() -> AlVal {
            return al_and(
              al_is_null(al_tail(ds)),
              [&]() -> AlVal {
                return al_and(
                  al_equal(al_str(xa_air_v_param_type(al_head(ds))), "i64"),
                  [&]() -> AlVal {
                    return xa_air_opt_licm_vec_len_args_p(as, valtbl);
                  }
                );
              }
            );
          }
        );
      }
    );
    return xa_air_bp_objlen_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      b,
      valtbl,
      al_if(al_truthy(ok), [&]() { return al_put(m, xa_air_v_dst_name(al_head(ds)), b); }, [&]() { return m; })
    );
  }
}

/// Match single-pred `B2` with no params and exactly `(x2 = l.add x K; c2 = l.ult x2 ln; br c2 B3 Trap)` (`1 <= K <= 16`).
// local
[[nodiscard]] AlVal xa_air_bp_match_b2(auto blk, auto x, auto ln, auto trap) {
  const auto ps = xa_air_blk_params(blk);
  const auto insts = xa_air_blk_insts(blk);
  const auto tm = xa_air_blk_term(blk);
  if (al_is_pair(ps) ||
    (!(al_len(insts) == int64_t{2})) ||
    al_is_null(tm) ||
    (!(al_equal(al_str(xa_air_term_op(tm)), "br")))) {
    return nullptr;
  } else {
    const auto i0 = al_at_c<0>(insts);
    const auto i1 = al_at_c<1>(insts);
    const auto d0 = xa_air_inst_dsts(i0);
    const auto d1 = xa_air_inst_dsts(i1);
    const auto a0 = xa_air_inst_args(i0);
    const auto a1 = xa_air_inst_args(i1);
    const auto tas = xa_air_term_args(tm);
    if (al_equal(al_str(xa_air_inst_op(i0)), "l.add") &&
      al_is_pair(d0) &&
      al_is_null(al_tail(d0)) &&
      (xa_list_len(a0) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, a0)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, a0)), x) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a0)), al_sym("imm-i")) &&
      al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, a0)))) &&
      (xa_air_v_op_arg1(al_nth(int64_t{1}, a0)) >= int64_t{1}) &&
      (xa_air_v_op_arg1(al_nth(int64_t{1}, a0)) <= int64_t{16}) &&
      al_equal(al_str(xa_air_inst_op(i1)), "l.ult") &&
      al_is_pair(d1) &&
      al_is_null(al_tail(d1)) &&
      (xa_list_len(a1) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, a1)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, a1)), xa_air_v_dst_name(al_head(d0))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a1)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, a1)), ln) &&
      (xa_list_len(tas) == int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, tas)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, tas)), xa_air_v_dst_name(al_head(d1))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, tas)), al_sym("blk-ref")) &&
      al_is_null(xa_air_v_op_arg2(al_nth(int64_t{1}, tas))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, tas)), al_sym("blk-ref")) &&
      al_is_null(xa_air_v_op_arg2(al_nth(int64_t{2}, tas))) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, tas)), trap)) {
      return al_list(
        xa_air_v_op_arg1(al_nth(int64_t{1}, a0)),
        xa_air_v_dst_name(al_head(d0)),
        xa_air_v_dst_name(al_head(d1)),
        xa_air_v_op_arg1(al_nth(int64_t{1}, tas))
      );
    } else {
      return nullptr;
    }
  }
}

/// Insert forward-ordered `extras` (`(list ge dm lm)`) right after `ln`'s definition inside `insts`.
// local
[[nodiscard]] AlVal xa_air_bp_ins_after(std::vector<AlVal> insts, int64_t i, int64_t n, auto ln, auto extras, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto ds = xa_air_inst_dsts(ins);
    const auto hit = (al_is_pair(ds) && al_is_null(al_tail(ds)) && al_equal(xa_air_v_dst_name(al_head(ds)), ln));
    return xa_air_bp_ins_after(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      ln,
      extras,
      al_if(al_truthy(hit), [&]() { return xa_rev_prepend(extras, al_cons(ins, acc)); }, [&]() { return al_cons(ins, acc); })
    );
  }
}

/// Merge `(x <u len) && (x+K <u len)` same-trap checks (`len` from proven object-length load) into `(x <u max(len-K,0))`.
// local
[[nodiscard]] AlVal xa_air_bp_scan(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto blkidx, auto pred_cnt, auto len_m, auto valtbl, auto taken, auto lim_m, auto ins_m, auto edits, auto chg) {
  if (b >= nb) {
    return al_list(edits, ins_m, chg);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto n = al_len(insts);
    const auto tm = xa_air_blk_term(blk);
    if ((n < int64_t{1}) || al_is_null(tm) || (!(al_equal(al_str(xa_air_term_op(tm)), "br")))) {
      return xa_air_bp_scan(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        blkidx,
        pred_cnt,
        len_m,
        valtbl,
        taken,
        lim_m,
        ins_m,
        edits,
        chg
      );
    } else {
      const auto last = al_vec_ref(insts, al_fx_sub(n, int64_t{1}));
      const auto ld = xa_air_inst_dsts(last);
      const auto la = xa_air_inst_args(last);
      const auto tas = xa_air_term_args(tm);
      const auto ok1 = (al_equal(al_str(xa_air_inst_op(last)), "l.ult") &&
        al_is_pair(ld) &&
        al_is_null(al_tail(ld)) &&
        (xa_list_len(la) == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, la)), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, la)), al_sym("var")) &&
        al_has(len_m, xa_air_v_op_arg1(al_nth(int64_t{1}, la))) &&
        (xa_list_len(tas) == int64_t{3}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, tas)), al_sym("var")) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, tas)), xa_air_v_dst_name(al_head(ld))) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, tas)), al_sym("blk-ref")) &&
        al_is_null(xa_air_v_op_arg2(al_nth(int64_t{1}, tas))) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, tas)), al_sym("blk-ref")) &&
        al_is_null(xa_air_v_op_arg2(al_nth(int64_t{2}, tas))));
      const auto b2id = al_if(al_truthy(ok1), [&]() { return al_get(blkidx, xa_air_v_op_arg1(al_nth(int64_t{1}, tas))); }, [&]() { return nullptr; });
      const auto x = al_if(al_truthy(ok1), [&]() { return xa_air_v_op_arg1(al_nth(int64_t{0}, la)); }, [&]() { return nullptr; });
      const auto ln = al_if(al_truthy(ok1), [&]() { return xa_air_v_op_arg1(al_nth(int64_t{1}, la)); }, [&]() { return nullptr; });
      const auto trap = al_if(al_truthy(ok1), [&]() { return xa_air_v_op_arg1(al_nth(int64_t{2}, tas)); }, [&]() { return nullptr; });
      const auto m2 = al_if(((!al_is_null(b2id)) && (!(b2id == b)) && al_equal(al_get(pred_cnt, b2id), int64_t{1})), [&]() { return xa_air_bp_match_b2(al_vec_ref(blocks, b2id), x, ln, trap); }, [&]() { return nullptr; });
      if (al_is_null(m2) ||
        (!(al_truthy(xa_air_sbb_no_escape_p(
          blocks,
          int64_t{0},
          nb,
          al_put(AlMap{}, b2id, true),
          al_put(al_put(AlMap{}, al_nth(int64_t{1}, m2), true), al_nth(int64_t{2}, m2), true)
        ))))) {
        return xa_air_bp_scan(
          blocks,
          al_fx_add(b, int64_t{1}),
          nb,
          blkidx,
          pred_cnt,
          len_m,
          valtbl,
          taken,
          lim_m,
          ins_m,
          edits,
          chg
        );
      } else {
        const auto k = al_nth(int64_t{0}, m2);
        const auto b3nm = al_nth(int64_t{3}, m2);
        const auto lkey = al_cat(ln, ":", al_str(k));
        const auto hit = al_get(lim_m, lkey);
        const auto lm_nm = al_if((!al_is_null(hit)), [&]() { return hit; }, [&]() { return xa_air_opt_loop_fresh_blk(al_cat("_bpl_", ln, "_"), "", k, valtbl, taken); });
        const auto ge_nm = [&]() -> AlVal {
          if (!al_is_null(hit)) {
            return nullptr;
          } else {
            return xa_air_opt_loop_fresh_blk(
              al_cat("_bpg_", ln, "_"),
              "",
              k,
              valtbl,
              al_put(taken, lm_nm, true)
            );
          }
        }();
        const auto dm_nm = [&]() -> AlVal {
          if (!al_is_null(hit)) {
            return nullptr;
          } else {
            return xa_air_opt_loop_fresh_blk(
              al_cat("_bpd_", ln, "_"),
              "",
              k,
              valtbl,
              al_put(al_put(taken, lm_nm, true), ge_nm, true)
            );
          }
        }();
        const auto tk0 = al_if((!al_is_null(hit)), [&]() { return taken; }, [&]() { return al_put(al_put(al_put(taken, lm_nm, true), ge_nm, true), dm_nm, true); });
        const auto nc_nm = xa_air_opt_loop_fresh_blk(al_cat("_bpc_", al_str(b), "_"), "", k, valtbl, tk0);
        const auto tk1 = al_put(tk0, nc_nm, true);
        const auto ex = [&]() -> AlVal {
          if (!al_is_null(hit)) {
            return nullptr;
          } else {
            return al_list(
              xa_air_mk_inst(
                al_list(al_list(ge_nm, "b1")),
                "l.uge",
                al_list(al_list(al_sym("var"), ln), al_list(al_sym("imm-i"), k)),
                nullptr,
                nullptr,
                nullptr
              ),
              xa_air_mk_inst(
                al_list(al_list(dm_nm, "i64")),
                "l.sub",
                al_list(al_list(al_sym("var"), ln), al_list(al_sym("imm-i"), k)),
                nullptr,
                nullptr,
                nullptr
              ),
              xa_air_mk_inst(
                al_list(al_list(lm_nm, "i64")),
                "l.select",
                al_list(
                  al_list(al_sym("var"), ge_nm),
                  al_list(al_sym("var"), dm_nm),
                  al_list(al_sym("imm-i"), int64_t{0})
                ),
                nullptr,
                nullptr,
                nullptr
              )
            );
          }
        }();
        const auto db = al_get(len_m, ln);
        const auto ins_m1 = al_if(al_list_empty(ex), [&]() { return ins_m; }, [&]() { return al_put(ins_m, db, al_cons(al_cons(ln, ex), al_get(ins_m, db))); });
        const auto nlast = xa_air_mk_inst(
          al_list(al_list(nc_nm, "b1")),
          "l.ult",
          al_list(al_list(al_sym("var"), x), al_list(al_sym("var"), lm_nm)),
          xa_air_inst_facts(last),
          xa_air_inst_src(last),
          xa_air_inst_attrs(last)
        );
        const auto ninsts = xa_air_list_to_vec(al_reverse(al_cons(nlast, xa_air_opt_gvn_prefix(insts, int64_t{0}, al_fx_sub(n, int64_t{1}), nullptr))));
        const auto ntm = xa_air_mk_term(
          "br",
          al_list(
            al_list(al_sym("var"), nc_nm),
            al_list(al_sym("blk-ref"), b3nm, nullptr),
            al_nth(int64_t{2}, tas)
          ),
          xa_air_term_src(tm),
          xa_air_term_attrs(tm)
        );
        const auto nblk = xa_air_mk_blk(
          b,
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          ninsts,
          ntm,
          xa_air_blk_attrs(blk)
        );
        return xa_air_bp_scan(
          blocks,
          al_fx_add(b, int64_t{1}),
          nb,
          blkidx,
          pred_cnt,
          len_m,
          valtbl,
          tk1,
          al_if(al_is_null(hit), [&]() { return al_put(lim_m, lkey, lm_nm); }, [&]() { return lim_m; }),
          ins_m1,
          al_put(edits, b, nblk),
          true
        );
      }
    }
  }
}

[[nodiscard]] AlVal xa_air_bp_apply_ins(auto insts, auto pairs) {
  if (al_is_null(pairs)) {
    return insts;
  } else {
    return xa_air_bp_apply_ins(
      xa_air_bp_ins_after(
        al_narrow<std::vector<AlVal>>(insts),
        int64_t{0},
        al_len(insts),
        al_head(al_head(pairs)),
        al_tail(al_head(pairs)),
        nullptr
      ),
      al_tail(pairs)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_bp_merge(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto edits, auto ins_m, auto acc) {
  if (b >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto b0 = al_if(al_has(edits, b), [&]() { return al_get(edits, b); }, [&]() { return al_vec_ref(blocks, b); });
    const auto ps = al_get(ins_m, b);
    const auto b1 = [&]() -> AlVal {
      if (al_is_null(ps)) {
        return b0;
      } else {
        return xa_air_mk_blk(
          xa_air_blk_id(b0),
          xa_air_blk_name(b0),
          xa_air_blk_params(b0),
          xa_air_bp_apply_ins(xa_air_blk_insts(b0), ps),
          xa_air_blk_term(b0),
          xa_air_blk_attrs(b0)
        );
      }
    }();
    return xa_air_bp_merge(blocks, al_fx_add(b, int64_t{1}), nb, edits, ins_m, al_cons(b1, acc));
  }
}

/// Public entry: Merge consecutive `(x <u len) && (x+K <u len)` same-trap bounds checks on `-O2` functions.
[[nodiscard]] AlVal xa_air_opt_bce_pair_fn(auto fn) {
  if (!al_truthy(xa_air_opt_loop_enabled_p(fn))) {
    return fn;
  } else {
    const auto blocks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blocks);
    if (nb < int64_t{3}) {
      return fn;
    } else {
      const auto blkidx = xa_air_fn_blkidx(fn);
      const auto vt = xa_air_fn_valtbl(fn);
      const auto len_m = xa_air_bp_objlen_def_blk(blocks, int64_t{0}, nb, vt, AlMap{});
      if (al_len(len_m) == int64_t{0}) {
        return fn;
      } else {
        const auto pred_cnt = xa_air_opt_l_dp_pred_counts(blocks, int64_t{0}, nb, blkidx, AlMap{});
        const auto r = xa_air_bp_scan(
          blocks,
          int64_t{0},
          nb,
          blkidx,
          pred_cnt,
          len_m,
          vt,
          AlMap{},
          AlMap{},
          AlMap{},
          AlMap{},
          nullptr
        );
        if (!(al_truthy(al_nth(int64_t{2}, r)))) {
          return fn;
        } else {
          return xa_air_opt_l_cfg_dce(
            xa_air_opt_rebuild_fn(
              fn,
              xa_air_bp_merge(
                blocks,
                int64_t{0},
                nb,
                al_nth(int64_t{0}, r),
                al_nth(int64_t{1}, r),
                nullptr
              )
            )
          );
        }
      }
    }
  }
}

/// Also expose `xa-air-r1-dom-p`, `xa-air-r1-pure-sink-op-p`, `xa-air-r1-no-val-args-p` for `xa_comp_mod_m4b_b.aln`.
[[nodiscard]] AlVal xa_air_r1_dom_p(int64_t a, int64_t b, auto idom, int64_t fuel) {
  if (a == b) {
    return true;
  } else if ((fuel <= int64_t{0}) || (b <= int64_t{0})) {
    return nullptr;
  } else {
    const auto p = al_get(idom, b);
    if (al_is_null(p) || (p == b)) {
      return nullptr;
    } else {
      return xa_air_r1_dom_p(a, p, idom, al_fx_sub(fuel, int64_t{1}));
    }
  }
}

/// Minimum signed bit-width `w` (`1..61`) such that `k` lies in `[-2^(w-1), 2^(w-1)-1]` (requires fixnum `k`).
// local
[[nodiscard]] int64_t xa_air_r1_ubits(int64_t u, int64_t w) {
  if ((u <= int64_t{0}) || (w >= int64_t{62})) {
    return w;
  } else {
    return xa_air_r1_ubits(al_shr(u, int64_t{1}), al_fx_add(w, int64_t{1}));
  }
}

// local
[[nodiscard]] int64_t xa_air_r1_imm_sw(int64_t k) {
  if (k == int64_t{0}) {
    return int64_t{1};
  } else if (k > int64_t{0}) {
    return al_fx_add(xa_air_r1_ubits(k, int64_t{0}), int64_t{1});
  } else if (k == int64_t{-1}) {
    return int64_t{1};
  } else {
    return al_fx_add(xa_air_r1_ubits(al_fx_sub(int64_t{-1}, k), int64_t{0}), int64_t{1});
  }
}

/// Operand signed bit-width (`1..63`, or `64` if unknown/unbounded).
// local
[[nodiscard]] int64_t xa_air_r1_op_sw(auto opnd, auto sw_m) {
  if (al_eq(xa_air_v_op_tag(opnd), al_sym("imm-i"))) {
    const auto k = xa_air_v_op_arg1(opnd);
    if (al_truthy(xa_air_s3_fixnum_p(k))) {
      return xa_air_r1_imm_sw(k);
    } else {
      return int64_t{64};
    }
  } else if (al_eq(xa_air_v_op_tag(opnd), al_sym("var"))) {
    const auto w = al_get(sw_m, xa_air_v_op_arg1(opnd));
    if (al_is_null(w)) {
      return int64_t{64};
    } else {
      return w;
    }
  } else {
    return int64_t{64};
  }
}

/// True when operand is a proven multiple of 8 (`(val & 7) == 0`).
// local
[[nodiscard]] AlVal xa_air_r1_op_m8_p(auto opnd, auto m8_m) {
  if (al_eq(xa_air_v_op_tag(opnd), al_sym("imm-i"))) {
    const auto k = xa_air_v_op_arg1(opnd);
    return al_and(xa_air_s3_fixnum_p(k), [&]() -> AlVal { return ((k & int64_t{7}) == int64_t{0}); });
  } else if (al_eq(xa_air_v_op_tag(opnd), al_sym("var"))) {
    return al_has(m8_m, xa_air_v_op_arg1(opnd));
  } else {
    return nullptr;
  }
}

/// Collect single-dst defs (`def-m`), `(blk . idx)` (`dpos-m`), existing `(l.sar v 3)` lists (`s3e-m`), and shifted
/// `(l.sar (l.add b 8*K) 3)` lists (`s3a-m`: `b -> (list (dn K blk idx) ...)`).
// local
[[nodiscard]] AlVal xa_air_r1_scan_blk(std::vector<AlVal> insts, int64_t i, int64_t n, int64_t b, auto def_m, auto dpos_m, auto s3e_m, auto s3a_m) {
  if (i >= n) {
    return al_list(def_m, dpos_m, s3e_m, s3a_m);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto ds = xa_air_inst_dsts(ins);
    const auto as = xa_air_inst_args(ins);
    if (!(al_is_pair(ds) && al_is_null(al_tail(ds)))) {
      return xa_air_r1_scan_blk(insts, al_fx_add(i, int64_t{1}), n, b, def_m, dpos_m, s3e_m, s3a_m);
    } else {
      const auto dn = xa_air_v_dst_name(al_head(ds));
      const auto op = al_str(xa_air_inst_op(ins));
      const auto is_s3 = (al_equal(op, "l.sar") &&
        (xa_list_len(as) == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{3}));
      const auto v0 = al_if(al_truthy(is_s3), [&]() { return xa_air_v_op_arg1(al_nth(int64_t{0}, as)); }, [&]() { return nullptr; });
      const auto s3e1 = al_if(al_truthy(is_s3), [&]() { return al_put(s3e_m, v0, al_cons(al_list(dn, b, i), al_get(s3e_m, v0))); }, [&]() { return s3e_m; });
      const auto ai = al_if(al_truthy(is_s3), [&]() { return al_get(def_m, v0); }, [&]() { return nullptr; });
      const auto aas = al_if(((!al_is_null(ai)) && al_equal(al_str(xa_air_inst_op(ai)), "l.add")), [&]() { return xa_air_inst_args(ai); }, [&]() { return nullptr; });
      const auto s3a1 = [&]() -> AlVal {
        if ((xa_list_len(aas) == int64_t{2}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, aas)), al_sym("var")) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, aas)), al_sym("imm-i")) &&
          al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, aas)))) &&
          ((xa_air_v_op_arg1(al_nth(int64_t{1}, aas)) & int64_t{7}) == int64_t{0}) &&
          (xa_air_v_op_arg1(al_nth(int64_t{1}, aas)) >= int64_t{-1024}) &&
          (xa_air_v_op_arg1(al_nth(int64_t{1}, aas)) <= int64_t{1024})) {
          const auto bv = xa_air_v_op_arg1(al_nth(int64_t{0}, aas));
          return al_put(s3a_m, bv, al_cons(al_list(dn, al_shr(xa_air_v_op_arg1(al_nth(int64_t{1}, aas)), int64_t{3}), b, i), al_get(s3a_m, bv)));
        } else {
          return s3a_m;
        }
      }();
      return xa_air_r1_scan_blk(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        b,
        al_put(def_m, dn, ins),
        al_put(dpos_m, dn, al_cons(b, i)),
        s3e1,
        s3a1
      );
    }
  }
}

[[nodiscard]] AlVal xa_air_r1_scan_blks(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto def_m, auto dpos_m, auto s3e_m, auto s3a_m) {
  if (b >= nb) {
    return al_list(def_m, dpos_m, s3e_m, s3a_m);
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, b));
    const auto r = xa_air_r1_scan_blk(insts, int64_t{0}, al_len(insts), b, def_m, dpos_m, s3e_m, s3a_m);
    return xa_air_r1_scan_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      al_nth(int64_t{0}, r),
      al_nth(int64_t{1}, r),
      al_nth(int64_t{2}, r),
      al_nth(int64_t{3}, r)
    );
  }
}

/// Compute signed bit-width `sw` (`1..63`, else `64`) and `m8` flag for one `i64` instruction.
// local
[[nodiscard]] AlVal xa_air_r1_inst_sw_m8(auto op, auto as, auto sw_m, auto m8_m, auto vt) {
  const auto na = xa_list_len(as);
  if (al_equal(op, "l.sext") &&
    (na == int64_t{2}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var"))) {
    const auto ty = al_str(xa_air_v_val_type(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), vt));
    return al_cons([&]() -> AlVal {
      if (al_equal(ty, "i32")) {
        return int64_t{32};
      } else if (al_equal(ty, "i16")) {
        return int64_t{16};
      } else if (al_equal(ty, "i8")) {
        return int64_t{8};
      } else {
        return int64_t{64};
      }
    }(), nullptr);
  } else if (al_equal(op, "l.zext") &&
    (na == int64_t{2}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var"))) {
    const auto ty = al_str(xa_air_v_val_type(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), vt));
    return al_cons([&]() -> AlVal {
      if (al_equal(ty, "i32")) {
        return int64_t{33};
      } else if (al_equal(ty, "i16")) {
        return int64_t{17};
      } else if (al_equal(ty, "i8")) {
        return int64_t{9};
      } else if (al_equal(ty, "b1")) {
        return int64_t{2};
      } else {
        return int64_t{64};
      }
    }(), nullptr);
  } else if (al_equal(op, "l.sar") &&
    (na == int64_t{2}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, as))))) {
    const auto k = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
    const auto w0 = xa_air_r1_op_sw(al_nth(int64_t{0}, as), sw_m);
    return al_cons([&]() -> AlVal {
      if ((k >= int64_t{1}) && (k <= int64_t{63})) {
        const auto w1 = al_fx_sub(w0, k);
        if (w1 < int64_t{1}) {
          return int64_t{1};
        } else {
          return w1;
        }
      } else {
        return int64_t{64};
      }
    }(), nullptr);
  } else if (al_equal(op, "l.shr") &&
    (na == int64_t{2}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, as))))) {
    const auto k = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
    return al_cons(al_if(((k >= int64_t{2}) && (k <= int64_t{63})), [&]() { return al_fx_sub(int64_t{65}, k); }, [&]() { return int64_t{64}; }), nullptr);
  } else if (al_equal(op, "l.val.bits") &&
    (na == int64_t{1}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var"))) {
    const auto fs = xa_air_v_val_facts(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), vt);
    const auto is_fix = xa_air_opt_tags_has_p(fs, "fix");
    const auto rg = al_if(al_truthy(is_fix), [&]() { return xa_air_opt_bw_range_fact(fs); }, [&]() { return nullptr; });
    const auto sw = [&]() -> AlVal {
      if ((!al_is_null(rg)) &&
        al_truthy(xa_air_s3_fixnum_p(al_head(rg))) &&
        al_truthy(xa_air_s3_fixnum_p(al_tail(rg))) &&
        (al_head(rg) >= int64_t{-1000000000000LL}) &&
        (al_tail(rg) <= int64_t{1000000000000LL})) {
        const auto wa = xa_air_r1_imm_sw(al_fx_mul(al_head(rg), int64_t{8}));
        const auto wb = xa_air_r1_imm_sw(al_fx_mul(al_tail(rg), int64_t{8}));
        if (wa >= wb) {
          return wa;
        } else {
          return wb;
        }
      } else {
        return int64_t{64};
      }
    }();
    return al_cons(sw, is_fix);
  } else if (al_equal(op, "l.mul") &&
    (na == int64_t{2}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, as))))) {
    const auto k = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
    const auto wk = xa_air_r1_imm_sw(k);
    const auto wa = xa_air_r1_op_sw(al_nth(int64_t{0}, as), sw_m);
    return al_cons(al_if(((wa <= int64_t{62}) && (al_fx_add(wa, wk) <= int64_t{63})), [&]() { return al_fx_add(wa, wk); }, [&]() { return int64_t{64}; }), al_or(
      ((k & int64_t{7}) == int64_t{0}),
      [&]() -> AlVal {
        return xa_air_r1_op_m8_p(al_nth(int64_t{0}, as), m8_m);
      }
    ));
  } else if ((al_equal(op, "l.rem") || al_equal(op, "l.urem")) &&
    (na == int64_t{2}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, as))))) {
    const auto d = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
    return al_cons(al_if(((d >= int64_t{1}) && (d <= int64_t{1073741823})), [&]() { return xa_air_r1_imm_sw(d); }, [&]() { return int64_t{64}; }), nullptr);
  } else if (al_equal(op, "l.select") && (na == int64_t{3})) {
    const auto wa = xa_air_r1_op_sw(al_nth(int64_t{1}, as), sw_m);
    const auto wb = xa_air_r1_op_sw(al_nth(int64_t{2}, as), sw_m);
    const auto m8 = al_and(
      xa_air_r1_op_m8_p(al_nth(int64_t{1}, as), m8_m),
      [&]() -> AlVal {
        return xa_air_r1_op_m8_p(al_nth(int64_t{2}, as), m8_m);
      }
    );
    return al_cons([&]() -> AlVal {
      if ((wa <= int64_t{63}) && (wb <= int64_t{63})) {
        if (wa >= wb) {
          return wa;
        } else {
          return wb;
        }
      } else {
        return int64_t{64};
      }
    }(), m8);
  } else if (al_equal(op, "l.shl") &&
    (na == int64_t{2}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, as))))) {
    const auto k = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
    const auto w0 = xa_air_r1_op_sw(al_nth(int64_t{0}, as), sw_m);
    return al_cons(al_if(((k >= int64_t{1}) && (k <= int64_t{30}) && (al_fx_add(w0, k) <= int64_t{63})), [&]() { return al_fx_add(w0, k); }, [&]() { return int64_t{64}; }), ((k >= int64_t{3}) && (k <= int64_t{63})));
  } else if (al_equal(op, "l.and") && (na == int64_t{2})) {
    const auto m8 = al_or(
      xa_air_r1_op_m8_p(al_nth(int64_t{0}, as), m8_m),
      [&]() -> AlVal {
        return xa_air_r1_op_m8_p(al_nth(int64_t{1}, as), m8_m);
      }
    );
    const auto k1 = [&]() -> AlVal {
      if (al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, as))))) {
        return xa_air_v_op_arg1(al_nth(int64_t{1}, as));
      } else {
        return int64_t{-1};
      }
    }();
    const auto w = [&]() -> AlVal {
      if (k1 >= int64_t{0}) {
        return xa_air_r1_imm_sw(k1);
      } else {
        const auto wa = xa_air_r1_op_sw(al_nth(int64_t{0}, as), sw_m);
        const auto wb = xa_air_r1_op_sw(al_nth(int64_t{1}, as), sw_m);
        if ((wa <= int64_t{63}) && (wb <= int64_t{63})) {
          if (wa >= wb) {
            return wa;
          } else {
            return wb;
          }
        } else {
          return int64_t{64};
        }
      }
    }();
    return al_cons(w, m8);
  } else if ((al_equal(op, "l.or") || al_equal(op, "l.xor")) && (na == int64_t{2})) {
    const auto wa = xa_air_r1_op_sw(al_nth(int64_t{0}, as), sw_m);
    const auto wb = xa_air_r1_op_sw(al_nth(int64_t{1}, as), sw_m);
    const auto m8 = al_and(
      xa_air_r1_op_m8_p(al_nth(int64_t{0}, as), m8_m),
      [&]() -> AlVal {
        return xa_air_r1_op_m8_p(al_nth(int64_t{1}, as), m8_m);
      }
    );
    return al_cons([&]() -> AlVal {
      if ((wa <= int64_t{63}) && (wb <= int64_t{63})) {
        if (wa >= wb) {
          return wa;
        } else {
          return wb;
        }
      } else {
        return int64_t{64};
      }
    }(), m8);
  } else if ((al_equal(op, "l.add") || al_equal(op, "l.sub")) && (na == int64_t{2})) {
    const auto wa = xa_air_r1_op_sw(al_nth(int64_t{0}, as), sw_m);
    const auto wb = xa_air_r1_op_sw(al_nth(int64_t{1}, as), sw_m);
    const auto m8 = al_and(
      xa_air_r1_op_m8_p(al_nth(int64_t{0}, as), m8_m),
      [&]() -> AlVal {
        return xa_air_r1_op_m8_p(al_nth(int64_t{1}, as), m8_m);
      }
    );
    return al_cons(al_if(((wa <= int64_t{61}) && (wb <= int64_t{61})), [&]() { return al_fx_add(al_if((wa >= wb), [&]() { return wa; }, [&]() { return wb; }), int64_t{1}); }, [&]() { return int64_t{64}; }), m8);
  } else {
    return al_cons(int64_t{64}, nullptr);
  }
}

// local
[[nodiscard]] AlVal xa_air_r1_prop_blk(std::vector<AlVal> insts, int64_t i, int64_t n, auto sw_m, auto m8_m, auto vt) {
  if (i >= n) {
    return al_cons(sw_m, m8_m);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto ds = xa_air_inst_dsts(ins);
    if (!(al_is_pair(ds) &&
      al_is_null(al_tail(ds)) &&
      al_equal(al_str(xa_air_v_param_type(al_head(ds))), "i64"))) {
      return xa_air_r1_prop_blk(insts, al_fx_add(i, int64_t{1}), n, sw_m, m8_m, vt);
    } else {
      const auto dn = xa_air_v_dst_name(al_head(ds));
      const auto r = xa_air_r1_inst_sw_m8(al_str(xa_air_inst_op(ins)), xa_air_inst_args(ins), sw_m, m8_m, vt);
      const auto w = al_head(r);
      const auto m8 = al_tail(r);
      const auto old = al_get(sw_m, dn);
      const auto sw1 = al_if(((w < int64_t{64}) && (al_is_null(old) || (w < old))), [&]() { return al_put(sw_m, dn, w); }, [&]() { return sw_m; });
      const auto m81 = al_if(al_truthy(m8), [&]() { return al_put(m8_m, dn, true); }, [&]() { return m8_m; });
      return xa_air_r1_prop_blk(insts, al_fx_add(i, int64_t{1}), n, sw1, m81, vt);
    }
  }
}

[[nodiscard]] AlVal xa_air_r1_prop_blks(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto sw_m, auto m8_m, auto vt) {
  if (b >= nb) {
    return al_cons(sw_m, m8_m);
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, b));
    const auto r = xa_air_r1_prop_blk(insts, int64_t{0}, al_len(insts), sw_m, m8_m, vt);
    return xa_air_r1_prop_blks(blocks, al_fx_add(b, int64_t{1}), nb, al_head(r), al_tail(r), vt);
  }
}

/// Collect per-block incoming `blk-ref` edge arg lists (`in-m`: `bid -> (list args ...)`), marking `'sw` if `sw-arm`.
// local
[[nodiscard]] AlVal xa_air_r1_in_ops(auto tas, auto blkidx, auto in_m) {
  if (al_is_null(tas)) {
    return in_m;
  } else {
    const auto a = al_head(tas);
    const auto tg = xa_air_v_op_tag(a);
    if (al_eq(tg, al_sym("blk-ref"))) {
      const auto tid = al_get(blkidx, xa_air_v_op_arg1(a));
      return xa_air_r1_in_ops(
        al_tail(tas),
        blkidx,
        al_if((al_is_null(tid) || al_eq(al_get(in_m, tid), al_sym("sw"))), [&]() { return in_m; }, [&]() { return al_put(in_m, tid, al_cons(xa_air_v_op_arg2(a), al_get(in_m, tid))); })
      );
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      const auto br = xa_air_v_op_arg2(a);
      const auto tid = al_if(al_eq(xa_air_v_op_tag(br), al_sym("blk-ref")), [&]() { return al_get(blkidx, xa_air_v_op_arg1(br)); }, [&]() { return nullptr; });
      return xa_air_r1_in_ops(
        al_tail(tas),
        blkidx,
        al_if(al_is_null(tid), [&]() { return in_m; }, [&]() { return al_put(in_m, tid, al_sym("sw")); })
      );
    } else {
      return xa_air_r1_in_ops(al_tail(tas), blkidx, in_m);
    }
  }
}

[[nodiscard]] AlVal xa_air_r1_collect_in(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto blkidx, auto in_m) {
  if (b >= nb) {
    return in_m;
  } else {
    const auto tm = xa_air_blk_term(al_vec_ref(blocks, b));
    return xa_air_r1_collect_in(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      blkidx,
      al_if(al_is_null(tm), [&]() { return in_m; }, [&]() { return xa_air_r1_in_ops(xa_air_term_args(tm), blkidx, in_m); })
    );
  }
}

/// Compute max signed width across all incoming edge args at param index `pi` (ignoring self-loops `arg == pnm`).
// local
[[nodiscard]] int64_t xa_air_r1_bparam_sw(auto edges, int64_t pi, auto pnm, auto sw_m, int64_t mx) {
  if (al_is_null(edges)) {
    return mx;
  } else {
    const auto as = al_head(edges);
    const auto a = al_if((pi < xa_list_len(as)), [&]() { return al_nth(pi, as); }, [&]() { return nullptr; });
    if (al_is_null(a)) {
      return int64_t{64};
    } else if (al_eq(xa_air_v_op_tag(a), al_sym("var")) && al_equal(xa_air_v_op_arg1(a), pnm)) {
      return xa_air_r1_bparam_sw(al_tail(edges), pi, pnm, sw_m, mx);
    } else {
      const auto w = xa_air_r1_op_sw(a, sw_m);
      if (w >= int64_t{64}) {
        return int64_t{64};
      } else {
        return xa_air_r1_bparam_sw(
          al_tail(edges),
          pi,
          pnm,
          sw_m,
          al_if((w > mx), [&]() { return w; }, [&]() { return mx; })
        );
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r1_prop_bps_one(auto ps, int64_t pi, auto edges, auto sw_m) {
  if (al_is_null(ps)) {
    return sw_m;
  } else {
    const auto p = al_head(ps);
    const auto pnm = xa_air_v_dst_name(p);
    const auto pty = al_str(xa_air_v_param_type(p));
    if (!(al_equal(pty, "i64"))) {
      return xa_air_r1_prop_bps_one(al_tail(ps), al_fx_add(pi, int64_t{1}), edges, sw_m);
    } else {
      const auto w = xa_air_r1_bparam_sw(edges, pi, pnm, sw_m, int64_t{0});
      return xa_air_r1_prop_bps_one(
        al_tail(ps),
        al_fx_add(pi, int64_t{1}),
        edges,
        al_if(((w >= int64_t{1}) && (w <= int64_t{63})), [&]() { return al_put(sw_m, pnm, w); }, [&]() { return sw_m; })
      );
    }
  }
}

[[nodiscard]] AlVal xa_air_r1_prop_bparams(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto in_m, auto sw_m) {
  if (b >= nb) {
    return sw_m;
  } else {
    const auto ps = xa_air_blk_params(al_vec_ref(blocks, b));
    const auto es = al_get(in_m, b);
    if ((b == int64_t{0}) || al_is_null(ps) || al_is_null(es) || al_eq(es, al_sym("sw"))) {
      return xa_air_r1_prop_bparams(blocks, al_fx_add(b, int64_t{1}), nb, in_m, sw_m);
    } else {
      return xa_air_r1_prop_bparams(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        in_m,
        xa_air_r1_prop_bps_one(ps, int64_t{0}, es, sw_m)
      );
    }
  }
}

/// Count total var uses (`1` vs `2` = multi-use) and per-block var use sets (`buse-m`: `bid -> map(var -> t)`).
// local
[[nodiscard]] AlVal xa_air_r1_ucnt_bargs(auto as, auto ucnt, auto bm) {
  if (al_is_null(as)) {
    return al_cons(ucnt, bm);
  } else {
    const auto a = al_head(as);
    if (al_eq(xa_air_v_op_tag(a), al_sym("var"))) {
      const auto v = xa_air_v_op_arg1(a);
      const auto c = al_get(ucnt, v);
      return xa_air_r1_ucnt_bargs(
        al_tail(as),
        al_put(ucnt, v, (al_is_null(c) ? int64_t{1} : int64_t{2})),
        al_put(bm, v, true)
      );
    } else {
      return xa_air_r1_ucnt_bargs(al_tail(as), ucnt, bm);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r1_ucnt_ops(auto as, auto ucnt, auto bm) {
  if (al_is_null(as)) {
    return al_cons(ucnt, bm);
  } else {
    const auto a = al_head(as);
    const auto tg = xa_air_v_op_tag(a);
    if (al_eq(tg, al_sym("var"))) {
      const auto v = xa_air_v_op_arg1(a);
      const auto c = al_get(ucnt, v);
      return xa_air_r1_ucnt_ops(
        al_tail(as),
        al_put(ucnt, v, (al_is_null(c) ? int64_t{1} : int64_t{2})),
        al_put(bm, v, true)
      );
    } else if (al_eq(tg, al_sym("blk-ref"))) {
      const auto r = xa_air_r1_ucnt_bargs(xa_air_v_op_arg2(a), ucnt, bm);
      return xa_air_r1_ucnt_ops(al_tail(as), al_head(r), al_tail(r));
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      const auto br = xa_air_v_op_arg2(a);
      const auto r = al_if(al_eq(xa_air_v_op_tag(br), al_sym("blk-ref")), [&]() { return xa_air_r1_ucnt_bargs(xa_air_v_op_arg2(br), ucnt, bm); }, [&]() { return al_cons(ucnt, bm); });
      return xa_air_r1_ucnt_ops(al_tail(as), al_head(r), al_tail(r));
    } else {
      return xa_air_r1_ucnt_ops(al_tail(as), ucnt, bm);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r1_ucnt_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto ucnt, auto bm) {
  if (i >= n) {
    return al_cons(ucnt, bm);
  } else {
    const auto r = xa_air_r1_ucnt_ops(xa_air_inst_args(al_vec_ref(insts, i)), ucnt, bm);
    return xa_air_r1_ucnt_insts(insts, al_fx_add(i, int64_t{1}), n, al_head(r), al_tail(r));
  }
}

[[nodiscard]] AlVal xa_air_r1_ucnt_blks(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto ucnt, auto buse_m) {
  if (b >= nb) {
    return al_cons(ucnt, buse_m);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto tm = xa_air_blk_term(blk);
    const auto r0 = xa_air_r1_ucnt_insts(insts, int64_t{0}, al_len(insts), ucnt, AlMap{});
    const auto r1 = al_if(al_is_null(tm), [&]() { return r0; }, [&]() { return xa_air_r1_ucnt_ops(xa_air_term_args(tm), al_head(r0), al_tail(r0)); });
    return xa_air_r1_ucnt_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      al_head(r1),
      al_put(buse_m, b, al_tail(r1))
    );
  }
}

/// Map `var -> single-pred true-branch block id` for `(br (l.ult var L) T F)` where `0 < L < 2^56` (`len-m` or imm).
/// NOTE: `ult-m` is used strictly to prove `0 <= var < 2^56` (no 64-bit signed overflow on small `+k`), NEVER as an object bound!
// local
[[nodiscard]] AlVal xa_air_r1_collect_ult(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto blkidx, auto pred_cnt, auto len_m, auto ult_m) {
  if (b >= nb) {
    return ult_m;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto n = al_len(insts);
    const auto tm = xa_air_blk_term(blk);
    if ((n < int64_t{1}) || al_is_null(tm) || (!(al_equal(al_str(xa_air_term_op(tm)), "br")))) {
      return xa_air_r1_collect_ult(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        blkidx,
        pred_cnt,
        len_m,
        ult_m
      );
    } else {
      const auto last = al_vec_ref(insts, al_fx_sub(n, int64_t{1}));
      const auto ld = xa_air_inst_dsts(last);
      const auto la = xa_air_inst_args(last);
      const auto tas = xa_air_term_args(tm);
      const auto lim_ok = al_and(
        (xa_list_len(la) == int64_t{2}),
        [&]() -> AlVal {
          return al_or(
            (al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, la)), al_sym("var")) &&
              al_has(len_m, xa_air_v_op_arg1(al_nth(int64_t{1}, la)))),
            [&]() -> AlVal {
              return al_and(
                al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, la)), al_sym("imm-i")),
                [&]() -> AlVal {
                  return al_and(
                    xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, la))),
                    [&]() -> AlVal {
                      return ((xa_air_v_op_arg1(al_nth(int64_t{1}, la)) > int64_t{0}) &&
                        (xa_air_v_op_arg1(al_nth(int64_t{1}, la)) < int64_t{72057594037927936LL}));
                    }
                  );
                }
              );
            }
          );
        }
      );
      const auto ok = al_and(
        al_equal(al_str(xa_air_inst_op(last)), "l.ult"),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(ld),
            [&]() -> AlVal {
              return al_and(
                al_is_null(al_tail(ld)),
                [&]() -> AlVal {
                  return al_and(
                    (xa_list_len(la) == int64_t{2}),
                    [&]() -> AlVal {
                      return al_and(
                        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, la)), al_sym("var")),
                        [&]() -> AlVal {
                          return al_and(
                            lim_ok,
                            [&]() -> AlVal {
                              return ((xa_list_len(tas) == int64_t{3}) &&
                                al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, tas)), al_sym("var")) &&
                                al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, tas)), xa_air_v_dst_name(al_head(ld))) &&
                                al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, tas)), al_sym("blk-ref")));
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
      const auto tid = al_if(al_truthy(ok), [&]() { return al_get(blkidx, xa_air_v_op_arg1(al_nth(int64_t{1}, tas))); }, [&]() { return nullptr; });
      const auto vx = al_if(al_truthy(ok), [&]() { return xa_air_v_op_arg1(al_nth(int64_t{0}, la)); }, [&]() { return nullptr; });
      const auto ult1 = [&]() -> AlVal {
        if ((!al_is_null(tid)) &&
          al_equal(al_get(pred_cnt, tid), int64_t{1}) &&
          (!(al_has(ult_m, vx)))) {
          return al_put(ult_m, vx, tid);
        } else {
          return ult_m;
        }
      }();
      return xa_air_r1_collect_ult(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        blkidx,
        pred_cnt,
        len_m,
        ult1
      );
    }
  }
}

/// True when `v` is proven `0 <= v < obj_len < 2^56` at block `b` via a dominating single-pred `l.ult` true branch.
// local
[[nodiscard]] AlVal xa_air_r1_ult_dom_p(auto v, int64_t b, auto ult_m, auto idom, int64_t nb) {
  const auto tb = al_get(ult_m, v);
  return al_and((!al_is_null(tb)), [&]() -> AlVal { return xa_air_r1_dom_p(tb, b, idom, nb); });
}

/// Look up an existing dominating `(l.sar v 3)` result before `(b, idx)` without extending live ranges across unrelated blocks.
// local
[[nodiscard]] AlVal xa_air_r1_dom_s3_list(auto es, int64_t b, int64_t idx, auto self_dn, auto ctx) {
  if (al_is_null(es)) {
    return nullptr;
  } else {
    const auto e = al_head(es);
    const auto dn = al_nth(int64_t{0}, e);
    const auto db = al_nth(int64_t{1}, e);
    const auto di = al_nth(int64_t{2}, e);
    const auto idom = al_at_c<4>(ctx);
    const auto nb = al_at_c<6>(ctx);
    const auto buse_m = al_at_c<8>(ctx);
    const auto pred_cnt = al_at_c<9>(ctx);
    const auto dom_ok = al_and(
      (!(al_equal(dn, self_dn))),
      [&]() -> AlVal {
        return al_if((db == b), [&]() { return (di < idx); }, [&]() { return xa_air_r1_dom_p(db, b, idom, nb); });
      }
    );
    const auto near_ok = ((db == b) ||
      (db == int64_t{0}) ||
      al_has(al_get(buse_m, b), dn) ||
      (al_equal(al_get(idom, b), db) && al_equal(al_get(pred_cnt, b), int64_t{1})));
    if (al_truthy(dom_ok) && al_truthy(near_ok)) {
      return dn;
    } else {
      return xa_air_r1_dom_s3_list(al_tail(es), b, idx, self_dn, ctx);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r1_dom_s3(auto v, int64_t b, int64_t idx, auto self_dn, auto ctx) {
  return xa_air_r1_dom_s3_list(al_get(al_at_c<3>(ctx), v), b, idx, self_dn, ctx);
}

// local
[[nodiscard]] AlVal xa_air_r1_dom_s3a_list(auto es, int64_t k, int64_t b, int64_t idx, auto self_dn, auto ctx) {
  if (al_is_null(es)) {
    return nullptr;
  } else {
    const auto e = al_head(es);
    const auto s1 = al_nth(int64_t{0}, e);
    const auto k1 = al_nth(int64_t{1}, e);
    const auto db = al_nth(int64_t{2}, e);
    const auto di = al_nth(int64_t{3}, e);
    const auto dk = al_fx_sub(k, k1);
    const auto dom_ok = al_and(
      (!(al_equal(s1, self_dn))),
      [&]() -> AlVal {
        return al_if((db == b), [&]() { return (di < idx); }, [&]() { return xa_air_r1_dom_p(db, b, al_at_c<4>(ctx), al_at_c<6>(ctx)); });
      }
    );
    if (al_truthy(dom_ok) &&
      (dk >= int64_t{1}) &&
      (dk <= int64_t{16}) &&
      al_truthy(xa_air_r1_ult_dom_p(s1, b, al_at_c<5>(ctx), al_at_c<4>(ctx), al_at_c<6>(ctx)))) {
      return al_list(al_sym("bin"), "l.add", al_list(al_sym("var"), s1), al_list(al_sym("imm"), dk));
    } else {
      return xa_air_r1_dom_s3a_list(al_tail(es), k, b, idx, self_dn, ctx);
    }
  }
}

/// Non-recursive depth-3 `(l.sar opnd 3)` planner (`ctx = [def-m sw-m m8-m s3e-m idom ult-m nb ucnt buse-m pred-cnt]`).
// local
[[nodiscard]] AlVal xa_air_r1_plan0(auto opnd, int64_t b, int64_t idx, auto self_dn, auto ctx, int64_t allow_dom) {
  if (al_eq(xa_air_v_op_tag(opnd), al_sym("imm-i"))) {
    const auto k = xa_air_v_op_arg1(opnd);
    if (al_truthy(xa_air_s3_fixnum_p(k))) {
      return al_list(al_sym("imm"), al_shr(k, int64_t{3}));
    } else {
      return nullptr;
    }
  } else if (al_eq(xa_air_v_op_tag(opnd), al_sym("var"))) {
    const auto v = xa_air_v_op_arg1(opnd);
    const auto def_m = al_at_c<0>(ctx);
    const auto sw_m = al_at_c<1>(ctx);
    const auto ins = al_get(def_m, v);
    const auto op = al_if(al_is_null(ins), [&]() { return ""; }, [&]() { return al_str(xa_air_inst_op(ins)); });
    const auto as = al_if(al_is_null(ins), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(ins); });
    if (al_equal(op, "l.shl") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, as))))) {
      const auto x = xa_air_v_op_arg1(al_nth(int64_t{0}, as));
      const auto k = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
      const auto wx = xa_air_r1_op_sw(al_nth(int64_t{0}, as), sw_m);
      if ((k == int64_t{3}) && (wx <= int64_t{61})) {
        return al_list(al_sym("var"), x);
      } else if ((k > int64_t{3}) && (k <= int64_t{60}) && (al_fx_add(wx, k) <= int64_t{64})) {
        return al_list(al_sym("shl"), x, al_fx_sub(k, int64_t{3}));
      } else {
        return nullptr;
      }
    } else if ((al_equal(op, "l.add") || al_equal(op, "l.sub")) &&
      (xa_list_len(as) == int64_t{2}) &&
      al_equal(al_get(al_at_c<7>(ctx), v), int64_t{1}) &&
      ((al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i"))) ||
        (al_equal(op, "l.add") &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-i")) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var"))))) {
      const auto swp = al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-i"));
      const auto vop = al_if(al_truthy(swp), [&]() { return al_nth(int64_t{1}, as); }, [&]() { return al_nth(int64_t{0}, as); });
      const auto iop = al_if(al_truthy(swp), [&]() { return al_nth(int64_t{0}, as); }, [&]() { return al_nth(int64_t{1}, as); });
      const auto ik = xa_air_v_op_arg1(iop);
      if (!(al_truthy(xa_air_s3_fixnum_p(ik)) &&
        ((ik & int64_t{7}) == int64_t{0}) &&
        (ik >= int64_t{-8388608}) &&
        (ik <= int64_t{8388608}))) {
        return nullptr;
      } else {
        const auto bv = xa_air_v_op_arg1(vop);
        const auto k = al_shr(ik, int64_t{3});
        const auto s = xa_air_r1_dom_s3(bv, b, idx, self_dn, ctx);
        const auto narrow_ok = (al_has(al_at_c<2>(ctx), bv) && (xa_air_r1_op_sw(vop, al_at_c<1>(ctx)) <= int64_t{61}));
        if ((!al_is_null(s)) &&
          (al_truthy(narrow_ok) ||
            al_truthy(xa_air_r1_ult_dom_p(s, b, al_at_c<5>(ctx), al_at_c<4>(ctx), al_at_c<6>(ctx))))) {
          return al_list(al_sym("bin"), op, al_list(al_sym("var"), s), al_list(al_sym("imm"), k));
        } else if (al_equal(op, "l.add")) {
          return xa_air_r1_dom_s3a_list(al_get(al_at_c<10>(ctx), bv), k, b, idx, self_dn, ctx);
        } else {
          return nullptr;
        }
      }
    } else if (allow_dom == int64_t{1}) {
      const auto s = xa_air_r1_dom_s3(v, b, idx, self_dn, ctx);
      if (al_is_null(s)) {
        return nullptr;
      } else {
        return al_list(al_sym("var"), s);
      }
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Allow 1-op bitwise `l.and`/`l.or`/`l.xor` of `(l.shl x 3)` + `(i 8*M)` unconditionally (even multi-use: same cost
/// as `l.sar` and kills `l.shl`/`l.and` once all `l.sar`s fold!); multi-op / arithmetic trees require single-use `ucnt == 1`.
// local
[[nodiscard]] AlVal xa_air_r1_cheap_bw_p(auto op, auto as, auto ctx) {
  return al_and(
    (al_equal(op, "l.and") || al_equal(op, "l.or") || al_equal(op, "l.xor")),
    [&]() -> AlVal {
      return al_and(
        (xa_list_len(as) == int64_t{2}),
        [&]() -> AlVal {
          return al_and(
            al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")),
            [&]() -> AlVal {
              return al_and(
                xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, as))),
                [&]() -> AlVal {
                  return (!(al_is_null(xa_air_r1_shl3_var(al_nth(int64_t{0}, as), al_at_c<0>(ctx), al_at_c<1>(ctx)))));
                }
              );
            }
          );
        }
      );
    }
  );
}

// local
[[nodiscard]] AlVal xa_air_r1_bin_ok_p(auto v, auto op, auto as, auto ctx) {
  const auto u = al_get(al_at_c<7>(ctx), v);
  return al_and(
    (xa_list_len(as) == int64_t{2}),
    [&]() -> AlVal {
      return al_or(
        xa_air_r1_cheap_bw_p(op, as, ctx),
        [&]() -> AlVal {
          return al_or(
            al_and(
              (!al_is_null(u)),
              [&]() -> AlVal {
                return al_and((u <= int64_t{4}), [&]() -> AlVal { return xa_air_r1_shl_imm_add_p(op, as, ctx); });
              }
            ),
            [&]() -> AlVal {
              return al_or(
                ((!al_is_null(u)) &&
                  (u <= int64_t{4}) &&
                  (al_equal(op, "l.add") || al_equal(op, "l.sub")) &&
                  (!(al_is_null(xa_air_r1_shl3_var(al_nth(int64_t{0}, as), al_at_c<0>(ctx), al_at_c<1>(ctx))))) &&
                  (!(al_is_null(xa_air_r1_shl3_var(al_nth(int64_t{1}, as), al_at_c<0>(ctx), al_at_c<1>(ctx))))) &&
                  (xa_air_r1_op_sw(al_nth(int64_t{0}, as), al_at_c<1>(ctx)) <= int64_t{62}) &&
                  (xa_air_r1_op_sw(al_nth(int64_t{1}, as), al_at_c<1>(ctx)) <= int64_t{62})),
                [&]() -> AlVal {
                  return al_and(
                    al_equal(u, int64_t{1}),
                    [&]() -> AlVal {
                      return al_or(
                        al_equal(op, "l.and"),
                        [&]() -> AlVal {
                          return al_or(
                            al_equal(op, "l.or"),
                            [&]() -> AlVal {
                              return al_or(
                                al_equal(op, "l.xor"),
                                [&]() -> AlVal {
                                  return al_and(
                                    (al_equal(op, "l.add") || al_equal(op, "l.sub")),
                                    [&]() -> AlVal {
                                      return al_and(
                                        xa_air_r1_op_m8_p(al_nth(int64_t{0}, as), al_at_c<2>(ctx)),
                                        [&]() -> AlVal {
                                          return al_and(
                                            xa_air_r1_op_m8_p(al_nth(int64_t{1}, as), al_at_c<2>(ctx)),
                                            [&]() -> AlVal {
                                              return ((xa_air_r1_op_sw(al_nth(int64_t{0}, as), al_at_c<1>(ctx)) <= int64_t{62}) &&
                                                (xa_air_r1_op_sw(al_nth(int64_t{1}, as), al_at_c<1>(ctx)) <= int64_t{62}));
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
            }
          );
        }
      );
    }
  );
}

// local
[[nodiscard]] AlVal xa_air_r1_plan1(auto opnd, int64_t b, int64_t idx, auto self_dn, auto ctx, int64_t allow_dom) {
  const auto p0 = xa_air_r1_plan0(opnd, b, idx, self_dn, ctx, allow_dom);
  if ((!al_is_null(p0)) || (!(al_eq(xa_air_v_op_tag(opnd), al_sym("var"))))) {
    return p0;
  } else {
    const auto v = xa_air_v_op_arg1(opnd);
    const auto ins = al_get(al_at_c<0>(ctx), v);
    if (al_is_null(ins)) {
      return nullptr;
    } else {
      const auto op = al_str(xa_air_inst_op(ins));
      const auto as = xa_air_inst_args(ins);
      if (!(al_truthy(xa_air_r1_bin_ok_p(v, op, as, ctx)))) {
        return nullptr;
      } else {
        const auto pa = xa_air_r1_plan0(al_nth(int64_t{0}, as), b, idx, self_dn, ctx, int64_t{1});
        if (al_is_null(pa)) {
          return nullptr;
        } else {
          const auto pb = xa_air_r1_plan0(al_nth(int64_t{1}, as), b, idx, self_dn, ctx, int64_t{1});
          if (al_is_null(pb)) {
            return nullptr;
          } else {
            return al_list(al_sym("bin"), op, pa, pb);
          }
        }
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r1_plan2(auto opnd, int64_t b, int64_t idx, auto self_dn, auto ctx, int64_t allow_dom) {
  const auto p0 = xa_air_r1_plan1(opnd, b, idx, self_dn, ctx, allow_dom);
  if ((!al_is_null(p0)) || (!(al_eq(xa_air_v_op_tag(opnd), al_sym("var"))))) {
    return p0;
  } else {
    const auto v = xa_air_v_op_arg1(opnd);
    const auto ins = al_get(al_at_c<0>(ctx), v);
    if (al_is_null(ins)) {
      return nullptr;
    } else {
      const auto op = al_str(xa_air_inst_op(ins));
      const auto as = xa_air_inst_args(ins);
      if (!(al_truthy(xa_air_r1_bin_ok_p(v, op, as, ctx)))) {
        return nullptr;
      } else {
        const auto pa = xa_air_r1_plan1(al_nth(int64_t{0}, as), b, idx, self_dn, ctx, int64_t{1});
        if (al_is_null(pa)) {
          return nullptr;
        } else {
          const auto pb = xa_air_r1_plan1(al_nth(int64_t{1}, as), b, idx, self_dn, ctx, int64_t{1});
          if (al_is_null(pb)) {
            return nullptr;
          } else {
            return al_list(al_sym("bin"), op, pa, pb);
          }
        }
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r1_plan3(auto opnd, int64_t b, int64_t idx, auto self_dn, auto ctx) {
  const auto p0 = xa_air_r1_plan2(opnd, b, idx, self_dn, ctx, int64_t{0});
  if ((!al_is_null(p0)) || (!(al_eq(xa_air_v_op_tag(opnd), al_sym("var"))))) {
    return p0;
  } else {
    const auto v = xa_air_v_op_arg1(opnd);
    const auto ins = al_get(al_at_c<0>(ctx), v);
    if (al_is_null(ins)) {
      return nullptr;
    } else {
      const auto op = al_str(xa_air_inst_op(ins));
      const auto as = xa_air_inst_args(ins);
      if (!(al_truthy(xa_air_r1_bin_ok_p(v, op, as, ctx)))) {
        return nullptr;
      } else {
        const auto pa = xa_air_r1_plan2(al_nth(int64_t{0}, as), b, idx, self_dn, ctx, int64_t{1});
        if (al_is_null(pa)) {
          return nullptr;
        } else {
          const auto pb = xa_air_r1_plan2(al_nth(int64_t{1}, as), b, idx, self_dn, ctx, int64_t{1});
          if (al_is_null(pb)) {
            return nullptr;
          } else {
            return al_list(al_sym("bin"), op, pa, pb);
          }
        }
      }
    }
  }
}

/// Non-recursive depth-3 plan emitter.
// local
[[nodiscard]] AlVal xa_air_r1_emit0(auto p, auto pfx, auto vt, auto taken, auto acc) {
  if (al_eq(al_head(p), al_sym("var"))) {
    return al_list(al_list(al_sym("var"), al_nth(int64_t{1}, p)), acc, taken);
  } else if (al_eq(al_head(p), al_sym("imm"))) {
    return al_list(al_list(al_sym("imm-i"), al_nth(int64_t{1}, p)), acc, taken);
  } else if (al_eq(al_head(p), al_sym("shl"))) {
    const auto t0 = xa_air_opt_loop_fresh_blk(pfx, "_s", int64_t{0}, vt, taken);
    const auto i0 = xa_air_mk_inst(
      al_list(al_list(t0, "i64")),
      "l.shl",
      al_list(
        al_list(al_sym("var"), al_nth(int64_t{1}, p)),
        al_list(al_sym("imm-i"), al_nth(int64_t{2}, p))
      ),
      nullptr,
      nullptr,
      nullptr
    );
    return al_list(al_list(al_sym("var"), t0), al_cons(i0, acc), al_put(taken, t0, true));
  } else {
    return nullptr;
  }
}

// local
[[nodiscard]] AlVal xa_air_r1_emit1(auto p, auto pfx, auto vt, auto taken, auto acc) {
  if (!(al_eq(al_head(p), al_sym("bin")))) {
    return xa_air_r1_emit0(p, pfx, vt, taken, acc);
  } else {
    const auto ea = xa_air_r1_emit0(al_nth(int64_t{2}, p), al_cat(pfx, "a"), vt, taken, acc);
    const auto eb = xa_air_r1_emit0(
      al_nth(int64_t{3}, p),
      al_cat(pfx, "b"),
      vt,
      al_nth(int64_t{2}, ea),
      al_nth(int64_t{1}, ea)
    );
    const auto t0 = xa_air_opt_loop_fresh_blk(pfx, "_r", int64_t{0}, vt, al_nth(int64_t{2}, eb));
    const auto i0 = xa_air_mk_inst(
      al_list(al_list(t0, "i64")),
      al_nth(int64_t{1}, p),
      al_list(al_nth(int64_t{0}, ea), al_nth(int64_t{0}, eb)),
      nullptr,
      nullptr,
      nullptr
    );
    return al_list(
      al_list(al_sym("var"), t0),
      al_cons(i0, al_nth(int64_t{1}, eb)),
      al_put(al_nth(int64_t{2}, eb), t0, true)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r1_emit2(auto p, auto pfx, auto vt, auto taken, auto acc) {
  if (!(al_eq(al_head(p), al_sym("bin")))) {
    return xa_air_r1_emit0(p, pfx, vt, taken, acc);
  } else {
    const auto ea = xa_air_r1_emit1(al_nth(int64_t{2}, p), al_cat(pfx, "a"), vt, taken, acc);
    const auto eb = xa_air_r1_emit1(
      al_nth(int64_t{3}, p),
      al_cat(pfx, "b"),
      vt,
      al_nth(int64_t{2}, ea),
      al_nth(int64_t{1}, ea)
    );
    const auto t0 = xa_air_opt_loop_fresh_blk(pfx, "_r", int64_t{0}, vt, al_nth(int64_t{2}, eb));
    const auto i0 = xa_air_mk_inst(
      al_list(al_list(t0, "i64")),
      al_nth(int64_t{1}, p),
      al_list(al_nth(int64_t{0}, ea), al_nth(int64_t{0}, eb)),
      nullptr,
      nullptr,
      nullptr
    );
    return al_list(
      al_list(al_sym("var"), t0),
      al_cons(i0, al_nth(int64_t{1}, eb)),
      al_put(al_nth(int64_t{2}, eb), t0, true)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r1_emit3(auto p, auto pfx, auto vt, auto taken, auto acc) {
  if (!(al_eq(al_head(p), al_sym("bin")))) {
    return xa_air_r1_emit0(p, pfx, vt, taken, acc);
  } else {
    const auto ea = xa_air_r1_emit2(al_nth(int64_t{2}, p), al_cat(pfx, "a"), vt, taken, acc);
    const auto eb = xa_air_r1_emit2(
      al_nth(int64_t{3}, p),
      al_cat(pfx, "b"),
      vt,
      al_nth(int64_t{2}, ea),
      al_nth(int64_t{1}, ea)
    );
    const auto t0 = xa_air_opt_loop_fresh_blk(pfx, "_r", int64_t{0}, vt, al_nth(int64_t{2}, eb));
    const auto i0 = xa_air_mk_inst(
      al_list(al_list(t0, "i64")),
      al_nth(int64_t{1}, p),
      al_list(al_nth(int64_t{0}, ea), al_nth(int64_t{0}, eb)),
      nullptr,
      nullptr,
      nullptr
    );
    return al_list(
      al_list(al_sym("var"), t0),
      al_cons(i0, al_nth(int64_t{1}, eb)),
      al_put(al_nth(int64_t{2}, eb), t0, true)
    );
  }
}

/// Emit top-level plan (up to 4 binary levels matching `plan3` wrapping `plan0`'s 1-level `bin`) into `ds`.
// local
[[nodiscard]] AlVal xa_air_r1_emit_top(auto p, auto ds, auto ins, auto pfx, auto vt, auto taken, auto acc) {
  if (al_eq(al_head(p), al_sym("var"))) {
    return al_list(
      al_cons(xa_air_mk_inst(
        ds,
        "l.add",
        al_list(
          al_list(al_sym("var"), al_nth(int64_t{1}, p)),
          al_list(al_sym("imm-i"), int64_t{0})
        ),
        xa_air_inst_facts(ins),
        xa_air_inst_src(ins),
        xa_air_inst_attrs(ins)
      ), acc),
      taken
    );
  } else if (al_eq(al_head(p), al_sym("imm"))) {
    return al_list(
      al_cons(xa_air_mk_inst(
        ds,
        "l.add",
        al_list(
          al_list(al_sym("imm-i"), al_nth(int64_t{1}, p)),
          al_list(al_sym("imm-i"), int64_t{0})
        ),
        xa_air_inst_facts(ins),
        xa_air_inst_src(ins),
        xa_air_inst_attrs(ins)
      ), acc),
      taken
    );
  } else if (al_eq(al_head(p), al_sym("shl"))) {
    return al_list(
      al_cons(xa_air_mk_inst(
        ds,
        "l.shl",
        al_list(
          al_list(al_sym("var"), al_nth(int64_t{1}, p)),
          al_list(al_sym("imm-i"), al_nth(int64_t{2}, p))
        ),
        xa_air_inst_facts(ins),
        xa_air_inst_src(ins),
        xa_air_inst_attrs(ins)
      ), acc),
      taken
    );
  } else if (al_eq(al_head(p), al_sym("bin"))) {
    const auto ea = xa_air_r1_emit3(al_nth(int64_t{2}, p), al_cat(pfx, "a"), vt, taken, acc);
    const auto eb = xa_air_r1_emit3(
      al_nth(int64_t{3}, p),
      al_cat(pfx, "b"),
      vt,
      al_nth(int64_t{2}, ea),
      al_nth(int64_t{1}, ea)
    );
    const auto i0 = xa_air_mk_inst(
      ds,
      al_nth(int64_t{1}, p),
      al_list(al_nth(int64_t{0}, ea), al_nth(int64_t{0}, eb)),
      xa_air_inst_facts(ins),
      xa_air_inst_src(ins),
      xa_air_inst_attrs(ins)
    );
    return al_list(al_cons(i0, al_nth(int64_t{1}, eb)), al_nth(int64_t{2}, eb));
  } else {
    return nullptr;
  }
}

/// Match `v = (l.shl x (i 3))` where `sw(x) <= 61`, returning `x` else nil.
[[nodiscard]] AlVal xa_air_r1_shl3_var(auto opnd, auto def_m, auto sw_m) {
  if (!(al_eq(xa_air_v_op_tag(opnd), al_sym("var")))) {
    return nullptr;
  } else {
    const auto ins = al_get(def_m, xa_air_v_op_arg1(opnd));
    if (al_is_null(ins)) {
      return nullptr;
    } else {
      const auto as = xa_air_inst_args(ins);
      if (al_equal(al_str(xa_air_inst_op(ins)), "l.shl") &&
        (xa_list_len(as) == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{3}) &&
        (xa_air_r1_op_sw(al_nth(int64_t{0}, as), sw_m) <= int64_t{61})) {
        return xa_air_v_op_arg1(al_nth(int64_t{0}, as));
      } else {
        return nullptr;
      }
    }
  }
}

/// Try folding constant positive index offset `(l.add x (i K))` into `l.loadx`/`l.storex` `disp` (`0 <= disp+S*K <= 255`).
// local
[[nodiscard]] AlVal xa_air_r1_try_memdisp(auto ins, auto op, auto as, int64_t b, auto ctx) {
  const auto is_ld = al_equal(op, "l.loadx");
  const auto is_st = al_equal(op, "l.storex");
  const auto na = xa_list_len(as);
  if (!((al_truthy(is_ld) && (na == int64_t{5})) || (al_truthy(is_st) && (na == int64_t{6})))) {
    return nullptr;
  } else {
    const auto idx = al_nth(int64_t{2}, as);
    const auto sc = al_nth(int64_t{3}, as);
    const auto dp = al_nth(int64_t{4}, as);
    if (!(al_eq(xa_air_v_op_tag(idx), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(sc), al_sym("imm-i")) &&
      al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(sc))) &&
      al_eq(xa_air_v_op_tag(dp), al_sym("imm-i")) &&
      al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(dp))))) {
      return nullptr;
    } else {
      const auto s = xa_air_v_op_arg1(sc);
      const auto d0 = xa_air_v_op_arg1(dp);
      const auto dins = al_get(al_at_c<0>(ctx), xa_air_v_op_arg1(idx));
      const auto dop = al_if(al_is_null(dins), [&]() { return ""; }, [&]() { return al_str(xa_air_inst_op(dins)); });
      if (al_is_null(dins) ||
        (!(al_equal(dop, "l.add") || al_equal(dop, "l.sub"))) ||
        (!((s == int64_t{1}) || (s == int64_t{2}) || (s == int64_t{4}) || (s == int64_t{8}))) ||
        (d0 < int64_t{0})) {
        return nullptr;
      } else {
        const auto das = xa_air_inst_args(dins);
        if (!((xa_list_len(das) == int64_t{2}) &&
          ((al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, das)), al_sym("var")) &&
              al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, das)), al_sym("imm-i")) &&
              al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, das))))) ||
            (al_equal(dop, "l.add") &&
              al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, das)), al_sym("imm-i")) &&
              al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, das)), al_sym("var")) &&
              al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{0}, das)))))))) {
          return nullptr;
        } else {
          const auto swp = al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, das)), al_sym("imm-i"));
          const auto x = xa_air_v_op_arg1(al_if(al_truthy(swp), [&]() { return al_nth(int64_t{1}, das); }, [&]() { return al_nth(int64_t{0}, das); }));
          const auto kraw = xa_air_v_op_arg1(al_if(al_truthy(swp), [&]() { return al_nth(int64_t{0}, das); }, [&]() { return al_nth(int64_t{1}, das); }));
          const auto k = al_if(al_equal(dop, "l.sub"), [&]() { return al_fx_sub(int64_t{0}, kraw); }, [&]() { return kraw; });
          const auto d1 = al_fx_add(d0, al_fx_mul(s, k));
          if ((k >= int64_t{-64}) &&
            (k <= int64_t{128}) &&
            (!(k == int64_t{0})) &&
            (d1 >= int64_t{0}) &&
            (d1 <= int64_t{255}) &&
            ((xa_air_r1_op_sw(al_list(al_sym("var"), x), al_at_c<1>(ctx)) <= int64_t{61}) ||
              al_truthy(xa_air_r1_ult_dom_p(x, b, al_at_c<5>(ctx), al_at_c<4>(ctx), al_at_c<6>(ctx))))) {
            return xa_air_mk_inst(
              xa_air_inst_dsts(ins),
              op,
              [&]() -> AlVal {
                if (al_truthy(is_ld)) {
                  return al_list(
                    al_nth(int64_t{0}, as),
                    al_nth(int64_t{1}, as),
                    al_list(al_sym("var"), x),
                    sc,
                    al_list(al_sym("imm-i"), d1)
                  );
                } else {
                  return al_list(
                    al_nth(int64_t{0}, as),
                    al_nth(int64_t{1}, as),
                    al_list(al_sym("var"), x),
                    sc,
                    al_list(al_sym("imm-i"), d1),
                    al_nth(int64_t{5}, as)
                  );
                }
              }(),
              xa_air_inst_facts(ins),
              xa_air_inst_src(ins),
              xa_air_inst_attrs(ins)
            );
          } else {
            return nullptr;
          }
        }
      }
    }
  }
}

/// Match `(l.shl x (i 3))` for ANY `i64` var `x` (mod-2^64 factor-of-8 extraction; no width guard needed when
/// the outer `(l.shl ... 3)` + `(l.sar ... 3)` preserves exact 61-bit signed wrap).
// local
[[nodiscard]] AlVal xa_air_r1_raw_shl3(auto opnd, auto def_m) {
  if (!(al_eq(xa_air_v_op_tag(opnd), al_sym("var")))) {
    return nullptr;
  } else {
    const auto ins = al_get(def_m, xa_air_v_op_arg1(opnd));
    if (al_is_null(ins) || (!(al_equal(al_str(xa_air_inst_op(ins)), "l.shl")))) {
      return nullptr;
    } else {
      const auto as = xa_air_inst_args(ins);
      if ((xa_list_len(as) == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{3})) {
        return al_nth(int64_t{0}, as);
      } else {
        return nullptr;
      }
    }
  }
}

/// Match single-use `(l.mul p (l.shl b 3))` or `(l.mul (l.shl b 3) p)` -> `(cons p b)`, else nil.
// local
[[nodiscard]] AlVal xa_air_r1_mul_shl3(auto opnd, auto def_m, auto ucnt) {
  if (!(al_eq(xa_air_v_op_tag(opnd), al_sym("var")))) {
    return nullptr;
  } else {
    const auto v = xa_air_v_op_arg1(opnd);
    const auto ins = al_if(al_equal(al_get(ucnt, v), int64_t{1}), [&]() { return al_get(def_m, v); }, [&]() { return nullptr; });
    if (al_is_null(ins) || (!(al_equal(al_str(xa_air_inst_op(ins)), "l.mul")))) {
      return nullptr;
    } else {
      const auto as = xa_air_inst_args(ins);
      if (!(xa_list_len(as) == int64_t{2})) {
        return nullptr;
      } else {
        const auto s1 = xa_air_r1_raw_shl3(al_nth(int64_t{1}, as), def_m);
        const auto s0 = xa_air_r1_raw_shl3(al_nth(int64_t{0}, as), def_m);
        if (!al_is_null(s1)) {
          return al_cons(al_nth(int64_t{0}, as), s1);
        } else if (!al_is_null(s0)) {
          return al_cons(al_nth(int64_t{1}, as), s0);
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// True when every reference to `v` in `blocks` is `(l.sar (var v) (i 3))` (so rewriting every `(l.sar v 3)` kills `v`).
// local
[[nodiscard]] bool xa_air_r1_op_uses_v_p(auto ops, auto v) {
  if (al_is_null(ops)) {
    return false;
  } else {
    const auto o = al_head(ops);
    const auto tg = xa_air_v_op_tag(o);
    if (al_eq(tg, al_sym("var")) && al_equal(xa_air_v_op_arg1(o), v)) {
      return true;
    } else if (al_eq(tg, al_sym("blk-ref"))) {
      return xa_air_r1_op_uses_v_p(xa_append_fast(xa_air_v_op_arg2(o), al_tail(ops)), v);
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      return xa_air_r1_op_uses_v_p(al_cons(xa_air_v_op_arg2(o), al_tail(ops)), v);
    } else {
      return xa_air_r1_op_uses_v_p(al_tail(ops), v);
    }
  }
}

// local
[[nodiscard]] bool xa_air_r1_all_sar3_iv(std::vector<AlVal> iv, int64_t i, int64_t n, auto v) {
  if (i >= n) {
    return true;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto as = xa_air_inst_args(ins);
    if (!(xa_air_r1_op_uses_v_p(as, v))) {
      return xa_air_r1_all_sar3_iv(iv, al_fx_add(i, int64_t{1}), n, v);
    } else if (al_equal(al_str(xa_air_inst_op(ins)), "l.sar") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), v) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{3})) {
      return xa_air_r1_all_sar3_iv(iv, al_fx_add(i, int64_t{1}), n, v);
    } else {
      return false;
    }
  }
}

// local
[[nodiscard]] bool xa_air_r1_all_sar3_blks(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto v, auto buse_m) {
  if (b >= nb) {
    return true;
  } else {
    const auto bm = al_get(buse_m, b);
    if (al_is_null(bm) || (!(al_has(bm, v)))) {
      return xa_air_r1_all_sar3_blks(blocks, al_fx_add(b, int64_t{1}), nb, v, buse_m);
    } else {
      const auto blk = al_vec_ref(blocks, b);
      const auto iv = xa_air_blk_insts(blk);
      const auto tm = xa_air_blk_term(blk);
      if (xa_air_r1_all_sar3_iv(iv, int64_t{0}, al_len(iv), v) &&
        (al_is_null(tm) || (!(xa_air_r1_op_uses_v_p(xa_air_term_args(tm), v))))) {
        return xa_air_r1_all_sar3_blks(blocks, al_fx_add(b, int64_t{1}), nb, v, buse_m);
      } else {
        return false;
      }
    }
  }
}

/// Factor `(l.add/l.sub (l.mul p (l.shl b 3)) (l.shl c 3))` IN PLACE into `(l.shl (l.add/l.sub (l.mul p b) c) 3)`
/// whenever every use of the destination is `(l.sar v 3)`. Unconditionally bit-exact mod 2^64, keeps `b`/`c` live
/// ranges local (zero added register pressure across blocks!), and eliminates both inner `l.shl 3`s.
// local
[[nodiscard]] AlVal xa_air_r1_try_fma_shl3(auto op, auto as, auto ds, auto ins, auto pfx, std::vector<AlVal> blocks, auto ctx, auto vt, auto taken, auto acc) {
  if (!((al_equal(op, "l.add") || al_equal(op, "l.sub")) &&
    (xa_list_len(as) == int64_t{2}) &&
    al_is_pair(ds) &&
    al_is_null(al_tail(ds)) &&
    al_is_null(xa_air_inst_facts(ins)))) {
    return nullptr;
  } else {
    const auto def_m = al_at_c<0>(ctx);
    const auto ucnt = al_at_c<7>(ctx);
    const auto v = xa_air_v_dst_name(al_head(ds));
    const auto m0 = xa_air_r1_mul_shl3(al_nth(int64_t{0}, as), def_m, ucnt);
    const auto c1 = al_if((!al_is_null(m0)), [&]() { return xa_air_r1_raw_shl3(al_nth(int64_t{1}, as), def_m); }, [&]() { return nullptr; });
    const auto m1 = al_if((al_is_null(c1) && al_equal(op, "l.add")), [&]() { return xa_air_r1_mul_shl3(al_nth(int64_t{1}, as), def_m, ucnt); }, [&]() { return nullptr; });
    const auto c0 = al_if((!al_is_null(m1)), [&]() { return xa_air_r1_raw_shl3(al_nth(int64_t{0}, as), def_m); }, [&]() { return nullptr; });
    const auto m = al_if((!al_is_null(c1)), [&]() { return m0; }, [&]() { return m1; });
    const auto c = al_if((!al_is_null(c1)), [&]() { return c1; }, [&]() { return c0; });
    if (al_is_null(c) ||
      (!(xa_air_r1_all_sar3_blks(blocks, int64_t{0}, al_at_c<6>(ctx), v, al_at_c<8>(ctx))))) {
      return nullptr;
    } else {
      const auto tm = xa_air_opt_loop_fresh_blk(pfx, "_fm", int64_t{0}, vt, taken);
      const auto t1 = al_put(taken, tm, true);
      const auto ta = xa_air_opt_loop_fresh_blk(pfx, "_fa", int64_t{0}, vt, t1);
      const auto t2 = al_put(t1, ta, true);
      const auto im = xa_air_mk_inst(
        al_list(al_list(tm, "i64")),
        "l.mul",
        al_list(al_head(m), al_tail(m)),
        nullptr,
        nullptr,
        nullptr
      );
      const auto ia = xa_air_mk_inst(
        al_list(al_list(ta, "i64")),
        op,
        al_list(al_list(al_sym("var"), tm), c),
        nullptr,
        nullptr,
        nullptr
      );
      const auto is = xa_air_mk_inst(
        ds,
        "l.shl",
        al_list(al_list(al_sym("var"), ta), al_list(al_sym("imm-i"), int64_t{3})),
        xa_air_inst_facts(ins),
        xa_air_inst_src(ins),
        xa_air_inst_attrs(ins)
      );
      return al_list(al_cons(is, al_cons(ia, al_cons(im, acc))), t2);
    }
  }
}

/// Rewrite instructions of one block for R1-A (`sar3`, `fma-shl3`, `cmp-shl3`, `loadx/storex` disp fold).
// local
[[nodiscard]] AlVal xa_air_r1_rw_insts(std::vector<AlVal> insts, int64_t i, int64_t n, int64_t b, std::vector<AlVal> blocks, auto ctx, auto vt, auto taken, auto sub_m, auto acc, auto chg) {
  if (i >= n) {
    return al_list(xa_air_list_to_vec(al_reverse(acc)), taken, sub_m, chg);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto ds = xa_air_inst_dsts(ins);
    const auto as = xa_air_inst_args(ins);
    const auto md = xa_air_r1_try_memdisp(ins, op, as, b, ctx);
    if (!al_is_null(md)) {
      return xa_air_r1_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        b,
        blocks,
        ctx,
        vt,
        taken,
        sub_m,
        al_cons(md, acc),
        true
      );
    } else if ((al_equal(op, "l.add") || al_equal(op, "l.sub")) &&
      al_is_pair(ds) &&
      al_is_null(al_tail(ds)) &&
      (xa_list_len(as) == int64_t{2})) {
      const auto fma = xa_air_r1_try_fma_shl3(
        op,
        as,
        ds,
        ins,
        al_cat("_r1f_", al_str(b), "_", al_str(i)),
        blocks,
        ctx,
        vt,
        taken,
        acc
      );
      if (al_is_null(fma)) {
        return xa_air_r1_rw_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          b,
          blocks,
          ctx,
          vt,
          taken,
          sub_m,
          al_cons(ins, acc),
          chg
        );
      } else {
        return xa_air_r1_rw_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          b,
          blocks,
          ctx,
          vt,
          al_nth(int64_t{1}, fma),
          sub_m,
          al_nth(int64_t{0}, fma),
          true
        );
      }
    } else if (al_equal(op, "l.sar") &&
      al_is_pair(ds) &&
      al_is_null(al_tail(ds)) &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{3})) {
      const auto plan = xa_air_r1_plan3(al_nth(int64_t{0}, as), b, i, xa_air_v_dst_name(al_head(ds)), ctx);
      if (al_is_null(plan)) {
        return xa_air_r1_rw_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          b,
          blocks,
          ctx,
          vt,
          taken,
          sub_m,
          al_cons(ins, acc),
          chg
        );
      } else {
        const auto em = xa_air_r1_emit_top(
          plan,
          ds,
          ins,
          al_cat("_r1s_", al_str(b), "_", al_str(i)),
          vt,
          taken,
          acc
        );
        const auto sm1 = al_if(al_eq(al_head(plan), al_sym("var")), [&]() { return al_put(sub_m, xa_air_v_dst_name(al_head(ds)), al_list(al_sym("var"), al_nth(int64_t{1}, plan))); }, [&]() { return sub_m; });
        return xa_air_r1_rw_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          b,
          blocks,
          ctx,
          vt,
          al_nth(int64_t{1}, em),
          sm1,
          al_nth(int64_t{0}, em),
          true
        );
      }
    } else if (al_truthy(xa_air_s3_cmp_op_p(op)) &&
      al_is_pair(ds) &&
      al_is_null(al_tail(ds)) &&
      (xa_list_len(as) == int64_t{2})) {
      const auto a0 = al_nth(int64_t{0}, as);
      const auto a1 = al_nth(int64_t{1}, as);
      const auto def_m = al_at_c<0>(ctx);
      const auto sw_m = al_at_c<1>(ctx);
      const auto m8_m = al_at_c<2>(ctx);
      const auto s0 = xa_air_r1_shl3_var(a0, def_m, sw_m);
      const auto s1 = xa_air_r1_shl3_var(a1, def_m, sw_m);
      const auto d1 = [&]() -> AlVal {
        if ((!al_is_null(s0)) &&
          al_is_null(s1) &&
          al_eq(xa_air_v_op_tag(a1), al_sym("var")) &&
          al_has(m8_m, xa_air_v_op_arg1(a1))) {
          return xa_air_r1_dom_s3(xa_air_v_op_arg1(a1), b, i, "", ctx);
        } else {
          return nullptr;
        }
      }();
      const auto d0 = [&]() -> AlVal {
        if ((!al_is_null(s1)) &&
          al_is_null(s0) &&
          al_eq(xa_air_v_op_tag(a0), al_sym("var")) &&
          al_has(m8_m, xa_air_v_op_arg1(a0))) {
          return xa_air_r1_dom_s3(xa_air_v_op_arg1(a0), b, i, "", ctx);
        } else {
          return nullptr;
        }
      }();
      const auto nins = [&]() -> AlVal {
        if ((!al_is_null(s0)) && (!al_is_null(s1))) {
          return xa_air_mk_inst(
            ds,
            op,
            al_list(al_list(al_sym("var"), s0), al_list(al_sym("var"), s1)),
            xa_air_inst_facts(ins),
            xa_air_inst_src(ins),
            nullptr
          );
        } else if (!al_is_null(d1)) {
          return xa_air_mk_inst(
            ds,
            op,
            al_list(al_list(al_sym("var"), s0), al_list(al_sym("var"), d1)),
            xa_air_inst_facts(ins),
            xa_air_inst_src(ins),
            nullptr
          );
        } else if (!al_is_null(d0)) {
          return xa_air_mk_inst(
            ds,
            op,
            al_list(al_list(al_sym("var"), d0), al_list(al_sym("var"), s1)),
            xa_air_inst_facts(ins),
            xa_air_inst_src(ins),
            nullptr
          );
        } else if ((!al_is_null(s0)) &&
          al_eq(xa_air_v_op_tag(a1), al_sym("imm-i")) &&
          al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a1))) &&
          ((xa_air_v_op_arg1(a1) & int64_t{7}) == int64_t{0})) {
          return xa_air_mk_inst(
            ds,
            op,
            al_list(
              al_list(al_sym("var"), s0),
              al_list(al_sym("imm-i"), al_shr(xa_air_v_op_arg1(a1), int64_t{3}))
            ),
            xa_air_inst_facts(ins),
            xa_air_inst_src(ins),
            nullptr
          );
        } else if ((!al_is_null(s1)) &&
          al_eq(xa_air_v_op_tag(a0), al_sym("imm-i")) &&
          al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a0))) &&
          ((xa_air_v_op_arg1(a0) & int64_t{7}) == int64_t{0})) {
          return xa_air_mk_inst(
            ds,
            op,
            al_list(
              al_list(al_sym("imm-i"), al_shr(xa_air_v_op_arg1(a0), int64_t{3})),
              al_list(al_sym("var"), s1)
            ),
            xa_air_inst_facts(ins),
            xa_air_inst_src(ins),
            nullptr
          );
        } else {
          return nullptr;
        }
      }();
      if (al_is_null(nins)) {
        return xa_air_r1_rw_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          b,
          blocks,
          ctx,
          vt,
          taken,
          sub_m,
          al_cons(ins, acc),
          chg
        );
      } else {
        return xa_air_r1_rw_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          b,
          blocks,
          ctx,
          vt,
          taken,
          sub_m,
          al_cons(nins, acc),
          true
        );
      }
    } else {
      return xa_air_r1_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        b,
        blocks,
        ctx,
        vt,
        taken,
        sub_m,
        al_cons(ins, acc),
        chg
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r1_rw_blks(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto ctx, auto vt, auto taken, auto sub_m, auto acc, auto chg) {
  if (b >= nb) {
    return al_list(xa_air_list_to_vec(al_reverse(acc)), sub_m, chg);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto r = xa_air_r1_rw_insts(
      insts,
      int64_t{0},
      al_len(insts),
      b,
      blocks,
      ctx,
      vt,
      taken,
      sub_m,
      nullptr,
      nullptr
    );
    const auto nblk = [&]() -> AlVal {
      if (al_truthy(al_nth(int64_t{3}, r))) {
        return xa_air_mk_blk(
          b,
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          al_nth(int64_t{0}, r),
          xa_air_blk_term(blk),
          xa_air_blk_attrs(blk)
        );
      } else {
        return blk;
      }
    }();
    return xa_air_r1_rw_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      ctx,
      vt,
      al_nth(int64_t{1}, r),
      al_nth(int64_t{2}, r),
      al_cons(nblk, acc),
      al_or(chg, [&]() -> AlVal { return al_nth(int64_t{3}, r); })
    );
  }
}

/// Public entry R1-A: Signed-width-aware depth-3 sar3/shl3/cmp/loadx-disp optimizer (2 rounds to expose disp folds).
// local
[[nodiscard]] AlVal xa_air_opt_r1_sar3_once(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  const auto blkidx = xa_air_fn_blkidx(fn);
  const auto vt = xa_air_fn_valtbl(fn);
  const auto pri = al_if((nb <= int64_t{1}), [&]() { return al_list(AlMap{}, al_list(int64_t{0}), al_put(AlMap{}, int64_t{0}, int64_t{0})); }, [&]() { return xa_air_opt_blks_pri(blocks, blkidx); });
  const auto idom = al_nth(int64_t{2}, pri);
  const auto sc = xa_air_r1_scan_blks(blocks, int64_t{0}, nb, AlMap{}, AlMap{}, AlMap{}, AlMap{});
  const auto in_m = xa_air_r1_collect_in(blocks, int64_t{0}, nb, blkidx, AlMap{});
  const auto p1 = xa_air_r1_prop_blks(blocks, int64_t{0}, nb, AlMap{}, AlMap{}, vt);
  const auto sw1b = xa_air_r1_prop_bparams(blocks, int64_t{0}, nb, in_m, al_head(p1));
  const auto p2 = xa_air_r1_prop_blks(blocks, int64_t{0}, nb, sw1b, al_tail(p1), vt);
  const auto sw2b = xa_air_r1_prop_bparams(blocks, int64_t{0}, nb, in_m, al_head(p2));
  const auto len_m = xa_air_bp_objlen_def_blk(blocks, int64_t{0}, nb, vt, AlMap{});
  const auto pred_cnt = xa_air_opt_l_dp_pred_counts(blocks, int64_t{0}, nb, blkidx, AlMap{});
  const auto ult_m = xa_air_r1_collect_ult(blocks, int64_t{0}, nb, blkidx, pred_cnt, len_m, AlMap{});
  const auto ur = xa_air_r1_ucnt_blks(blocks, int64_t{0}, nb, AlMap{}, AlMap{});
  const auto ctx = std::vector<AlVal>{
    al_nth(int64_t{0}, sc),
    sw2b,
    al_tail(p2),
    al_nth(int64_t{2}, sc),
    idom,
    ult_m,
    nb,
    al_head(ur),
    al_tail(ur),
    pred_cnt,
    al_nth(int64_t{3}, sc),
  };
  const auto res = xa_air_r1_rw_blks(blocks, int64_t{0}, nb, ctx, vt, AlMap{}, AlMap{}, nullptr, nullptr);
  if (!(al_truthy(al_nth(int64_t{2}, res)))) {
    return fn;
  } else {
    const auto blks1 = al_nth(int64_t{0}, res);
    const auto sm = al_nth(int64_t{1}, res);
    const auto blks2 = al_if((al_len(sm) == int64_t{0}), [&]() { return blks1; }, [&]() { return xa_air_opt_apply_subst_blks(blks1, int64_t{0}, nb, sm, nullptr); });
    return xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn, blks2));
  }
}

/// Factor `(l.sar (l.add/l.sub v (i 8*K)) 3)` when `sw(v) <= 61` and `m8(v)` and `v` has `>= 2` such shifted uses
/// and no dominating `(l.sar v 3)` yet: insert ONE `(= _r2s_v (l.sar v 3))` right after `v`'s definition so R1-A
/// immediately collapses every `lea + sar` into constant `l.loadx`/`l.storex` displacements!
// local
[[nodiscard]] AlVal xa_air_r2_s3f_in_blk_p(auto es, auto db) {
  if (al_is_null(es) || al_is_null(db)) {
    return nullptr;
  } else if (al_nth(int64_t{1}, al_head(es)) == db) {
    return true;
  } else {
    return xa_air_r2_s3f_in_blk_p(al_tail(es), db);
  }
}

// local
[[nodiscard]] AlVal xa_air_r2_s3f_count(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto def_m, auto sw_m, auto m8_m, auto s3e_m, auto defb_m, auto post_p, auto cnt_m) {
  if (b >= nb) {
    return cnt_m;
  } else {
    return xa_air_r2_s3f_count(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      def_m,
      sw_m,
      m8_m,
      s3e_m,
      defb_m,
      post_p,
      xa_air_r2_s3f_cinsts(
        xa_air_blk_insts(al_vec_ref(blocks, b)),
        int64_t{0},
        al_len(xa_air_blk_insts(al_vec_ref(blocks, b))),
        def_m,
        sw_m,
        m8_m,
        s3e_m,
        defb_m,
        post_p,
        cnt_m
      )
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r2_s3f_cmp_var(auto op, auto as, auto def_m, auto sw_m, auto m8_m) {
  if (!(al_truthy(xa_air_s3_cmp_op_p(op)) && (xa_list_len(as) == int64_t{2}))) {
    return nullptr;
  } else {
    const auto a0 = al_nth(int64_t{0}, as);
    const auto a1 = al_nth(int64_t{1}, as);
    if ((!(al_is_null(xa_air_r1_shl3_var(a0, def_m, sw_m)))) &&
      al_eq(xa_air_v_op_tag(a1), al_sym("var")) &&
      al_has(m8_m, xa_air_v_op_arg1(a1)) &&
      al_truthy([&]() -> AlVal {
        const auto di = al_get(def_m, xa_air_v_op_arg1(a1));
        return ((!al_is_null(di)) && al_equal(al_str(xa_air_inst_op(di)), "l.val.bits"));
      }())) {
      return xa_air_v_op_arg1(a1);
    } else if ((!(al_is_null(xa_air_r1_shl3_var(a1, def_m, sw_m)))) &&
      al_eq(xa_air_v_op_tag(a0), al_sym("var")) &&
      al_has(m8_m, xa_air_v_op_arg1(a0)) &&
      al_truthy([&]() -> AlVal {
        const auto di = al_get(def_m, xa_air_v_op_arg1(a0));
        return ((!al_is_null(di)) && al_equal(al_str(xa_air_inst_op(di)), "l.val.bits"));
      }())) {
      return xa_air_v_op_arg1(a0);
    } else {
      return nullptr;
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r2_s3f_cinsts(std::vector<AlVal> insts, int64_t i, int64_t n, auto def_m, auto sw_m, auto m8_m, auto s3e_m, auto defb_m, auto post_p, auto cnt_m) {
  if (i >= n) {
    return cnt_m;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto ok = (al_equal(op, "l.sar") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{3}));
    const auto di = al_if(al_truthy(ok), [&]() { return al_get(def_m, xa_air_v_op_arg1(al_nth(int64_t{0}, as))); }, [&]() { return nullptr; });
    const auto dop = al_if(al_is_null(di), [&]() { return ""; }, [&]() { return al_str(xa_air_inst_op(di)); });
    const auto das = al_if(al_is_null(di), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(di); });
    const auto bv = [&]() -> AlVal {
      if ((al_equal(dop, "l.add") || al_equal(dop, "l.sub")) &&
        (xa_list_len(das) == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, das)), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, das)), al_sym("imm-i")) &&
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, das)))) &&
        ((xa_air_v_op_arg1(al_nth(int64_t{1}, das)) & int64_t{7}) == int64_t{0})) {
        return xa_air_v_op_arg1(al_nth(int64_t{0}, das));
      } else if (al_equal(dop, "l.add") &&
        (xa_list_len(das) == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, das)), al_sym("imm-i")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, das)), al_sym("var")) &&
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{0}, das)))) &&
        ((xa_air_v_op_arg1(al_nth(int64_t{0}, das)) & int64_t{7}) == int64_t{0})) {
        return xa_air_v_op_arg1(al_nth(int64_t{1}, das));
      } else {
        return nullptr;
      }
    }();
    const auto bv2 = [&]() -> AlVal {
      if (al_is_null(bv) &&
        (al_equal(dop, "l.add") || al_equal(dop, "l.sub")) &&
        (xa_list_len(das) == int64_t{2})) {
        if (al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, das)), al_sym("var")) &&
          (!(al_is_null(xa_air_r1_shl3_var(al_nth(int64_t{1}, das), def_m, sw_m)))) &&
          al_truthy([&]() -> AlVal {
            const auto bi = al_get(def_m, xa_air_v_op_arg1(al_nth(int64_t{0}, das)));
            return ((!al_is_null(bi)) && al_equal(al_str(xa_air_inst_op(bi)), "l.val.bits"));
          }())) {
          return xa_air_v_op_arg1(al_nth(int64_t{0}, das));
        } else if (al_equal(dop, "l.add") &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, das)), al_sym("var")) &&
          (!(al_is_null(xa_air_r1_shl3_var(al_nth(int64_t{0}, das), def_m, sw_m)))) &&
          al_truthy([&]() -> AlVal {
            const auto bi = al_get(def_m, xa_air_v_op_arg1(al_nth(int64_t{1}, das)));
            return ((!al_is_null(bi)) && al_equal(al_str(xa_air_inst_op(bi)), "l.val.bits"));
          }())) {
          return xa_air_v_op_arg1(al_nth(int64_t{1}, das));
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    }();
    const auto cv = al_if((al_is_null(bv) && al_is_null(bv2)), [&]() { return xa_air_r2_s3f_cmp_var(op, as, def_m, sw_m, m8_m); }, [&]() { return nullptr; });
    const auto tv = [&]() -> AlVal {
      if (!al_is_null(bv)) {
        return bv;
      } else if (!al_is_null(bv2)) {
        return bv2;
      } else {
        return cv;
      }
    }();
    const auto dp = al_if(al_is_null(tv), [&]() { return nullptr; }, [&]() { return al_get(defb_m, tv); });
    const auto no_s3 = (al_truthy(post_p) ? (al_is_pair(dp) && (!(al_truthy(xa_air_r2_s3f_in_blk_p(al_get(s3e_m, tv), al_head(dp)))))) : al_is_null(al_get(s3e_m, tv)));
    const auto good = al_and(
      (!al_is_null(tv)),
      [&]() -> AlVal {
        return al_and(
          no_s3,
          [&]() -> AlVal {
            return (al_has(m8_m, tv) &&
              ((!al_is_null(cv)) || (xa_air_r1_op_sw(al_list(al_sym("var"), tv), sw_m) <= int64_t{61})));
          }
        );
      }
    );
    const auto w = (al_is_null(bv) ? int64_t{2} : int64_t{1});
    const auto c1 = [&]() -> AlVal {
      if (al_truthy(good)) {
        const auto old = al_get(cnt_m, tv);
        return al_put(cnt_m, tv, al_if(al_is_null(old), [&]() { return w; }, [&]() { return al_fx_add(old, w); }));
      } else {
        return cnt_m;
      }
    }();
    return xa_air_r2_s3f_cinsts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      def_m,
      sw_m,
      m8_m,
      s3e_m,
      defb_m,
      post_p,
      c1
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r2_s3f_ins_blk(std::vector<AlVal> insts, int64_t i, int64_t n, auto want_m, auto vt, auto acc, auto chg) {
  if (i >= n) {
    return al_cons(al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return insts; }), chg);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto ds = xa_air_inst_dsts(ins);
    const auto dn = al_if((al_is_pair(ds) && al_is_null(al_tail(ds))), [&]() { return xa_air_v_dst_name(al_head(ds)); }, [&]() { return nullptr; });
    const auto hit = ((!al_is_null(dn)) && al_has(want_m, dn));
    if (!al_truthy(hit)) {
      return xa_air_r2_s3f_ins_blk(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        want_m,
        vt,
        al_cons(ins, acc),
        chg
      );
    } else {
      const auto snm = al_get(want_m, dn);
      const auto sins = xa_air_mk_inst(
        al_list(al_list(snm, "i64")),
        "l.sar",
        al_list(al_list(al_sym("var"), dn), al_list(al_sym("imm-i"), int64_t{3})),
        nullptr,
        nullptr,
        nullptr
      );
      return xa_air_r2_s3f_ins_blk(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        want_m,
        vt,
        al_cons(sins, al_cons(ins, acc)),
        true
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r2_s3f_blks(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto want_m, auto vt, auto acc, auto chg) {
  if (b >= nb) {
    return al_cons(xa_air_list_to_vec(al_reverse(acc)), chg);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto r = xa_air_r2_s3f_ins_blk(
      xa_air_blk_insts(blk),
      int64_t{0},
      al_len(xa_air_blk_insts(blk)),
      want_m,
      vt,
      nullptr,
      nullptr
    );
    const auto nbk = [&]() -> AlVal {
      if (al_truthy(al_tail(r))) {
        return xa_air_mk_blk(
          b,
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          al_head(r),
          xa_air_blk_term(blk),
          xa_air_blk_attrs(blk)
        );
      } else {
        return blk;
      }
    }();
    return xa_air_r2_s3f_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      want_m,
      vt,
      al_cons(nbk, acc),
      al_or(chg, [&]() -> AlVal { return al_tail(r); })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r2_s3f_want(auto ks, auto cnt_m, auto vt, auto taken, auto m) {
  if (al_is_null(ks)) {
    return m;
  } else {
    const auto k = al_head(ks);
    if (al_get(cnt_m, k) >= int64_t{2}) {
      const auto snm = xa_air_opt_loop_fresh_blk(al_cat("_r2s_", k), "", int64_t{0}, vt, taken);
      return xa_air_r2_s3f_want(al_tail(ks), cnt_m, vt, al_put(taken, snm, true), al_put(m, k, snm));
    } else {
      return xa_air_r2_s3f_want(al_tail(ks), cnt_m, vt, taken, m);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r2_s3_factor_fn(auto fn, auto post_p) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  const auto vt = xa_air_fn_valtbl(fn);
  const auto sc = xa_air_r1_scan_blks(blocks, int64_t{0}, nb, AlMap{}, AlMap{}, AlMap{}, AlMap{});
  const auto p1 = xa_air_r1_prop_blks(blocks, int64_t{0}, nb, AlMap{}, AlMap{}, vt);
  const auto cnt_m = xa_air_r2_s3f_count(
    blocks,
    int64_t{0},
    nb,
    al_nth(int64_t{0}, sc),
    al_head(p1),
    al_tail(p1),
    al_nth(int64_t{2}, sc),
    al_nth(int64_t{1}, sc),
    post_p,
    AlMap{}
  );
  const auto want_m = xa_air_r2_s3f_want(al_map_keys(cnt_m), cnt_m, vt, AlMap{}, AlMap{});
  if (al_len(want_m) == int64_t{0}) {
    return fn;
  } else {
    const auto r = xa_air_r2_s3f_blks(blocks, int64_t{0}, nb, want_m, vt, nullptr, nullptr);
    if (al_truthy(al_tail(r))) {
      return xa_air_opt_rebuild_fn(fn, al_head(r));
    } else {
      return fn;
    }
  }
}

[[nodiscard]] AlVal xa_air_opt_r1_sar3_fn_ex(auto fn, auto post_p) {
  if (!al_truthy(xa_air_opt_loop_enabled_p(fn))) {
    return fn;
  } else {
    const auto f0 = xa_air_r2_s3_factor_fn(fn, post_p);
    const auto f1 = xa_air_opt_r1_sar3_once(f0);
    if (al_eq(f1, f0) && al_eq(f0, fn)) {
      return fn;
    } else {
      return xa_air_opt_r1_sar3_once(f1);
    }
  }
}

[[nodiscard]] AlVal xa_air_opt_r1_sar3_fn(auto fn) {
  return xa_air_opt_r1_sar3_fn_ex(fn, nullptr);
}

