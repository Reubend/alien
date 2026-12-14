// [Alien pure view (cpp) | 173 fns, 0 structs | 21 effectful]
// effects: spawn=2, pmap=2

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

template <typename M = void>
struct AlPid {
  int64_t id{};
  AlPid() = default;
  AlPid(int64_t v) : id(v) {}
  template <typename U, std::enable_if_t<!std::is_same_v<U, M> && (std::is_void_v<U> || std::is_void_v<M>), int> = 0>
  AlPid(const AlPid<U>& o) : id(o.id) {}
  operator int64_t() const { return id; }
  bool operator==(const AlPid&) const = default;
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
template <typename C, typename I, typename D> inline auto al_vec_get_or(const C& c, const I& idx, const D& d) {
  using DC = std::decay_t<C>;
  if constexpr (requires { c.size(); c[std::size_t{0}]; } && !std::is_same_v<DC, std::string>) {
    using E = typename DC::value_type;
    const int64_t n = static_cast<int64_t>(c.size()), raw = al_int(idx), k = raw < 0 ? raw + n : raw;
    return (k >= 0 && k < n) ? c[static_cast<std::size_t>(k)] : static_cast<E>(d);
  } else { (void)c; (void)idx; return AlVal(d); }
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
template <typename M> inline auto al_map_keys(const M& m) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; }) {
    std::vector<typename DM::key_type> out; out.reserve(m.size());
    for (const auto& kv : m) out.push_back(kv.first);
    return out;
  } else { (void)m; return std::vector<AlVal>{}; }
}
inline AlVal al_recv() { return nullptr; }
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
inline std::string al_bytes_byte(int64_t b) { return std::string(1, static_cast<char>(b & 255)); }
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
inline int64_t al_bytes_u32_at(const std::string& s, int64_t i) {
  if (i < 0 || static_cast<std::size_t>(i) + 4 > s.size()) return 0;
  const auto k = static_cast<std::size_t>(i);
  return static_cast<int64_t>(static_cast<uint32_t>(static_cast<unsigned char>(s[k])) |
    (static_cast<uint32_t>(static_cast<unsigned char>(s[k + 1])) << 8) |
    (static_cast<uint32_t>(static_cast<unsigned char>(s[k + 2])) << 16) |
    (static_cast<uint32_t>(static_cast<unsigned char>(s[k + 3])) << 24));
}
inline std::string al_bytes_u32(int64_t) { return std::string(4, '\0'); }
inline std::string al_bytes_u64(int64_t) { return std::string(8, '\0'); }
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
inline std::vector<AlVal> al_try_parse_lisp(const std::string&) { return {}; }
inline AlPid<> al_self() { return 0; }
template <typename... Args> inline AlPid<> al_spawn(Args&&...) { return 0; }
inline AlVal al_send(const AlVal&, const AlVal&) { return nullptr; }

[[nodiscard]] std::vector<AlVal> xal_scan_loop(std::string s, int64_t i, int64_t n, int64_t depth, bool tq, int64_t hst, int64_t hkind, std::string hname, int64_t pc, XalIntmap defuns, XalIntmap ldefuns, std::vector<XalStrintpair> top_ord, XalUniqstrset refs, std::vector<AlVal> mst);
[[nodiscard]] std::pair<bool, std::vector<AlVal>> xal_dup_parse(std::string src);
[[nodiscard]] AlVal xal_dup_extract_defs(auto forms, auto acc);
[[nodiscard]] AlVal xal_dup_merge_one(auto defs, auto path, auto seen, auto strict);
[[nodiscard]] AlVal xal_manifest_dup_err_par(auto paths, auto workers);
[[nodiscard]] std::tuple<AlVal, AlVal> xal_emit_a64_veneers(XalIntlist tvas, int64_t cur_off, XalStrlist chunks);
[[nodiscard]] AlVal xal_link_emit_elf64(std::vector<AlVal> st);

/// Check whether a byte is Lisp whitespace recognized by the signature scanner (matches parse-lisp).
[[nodiscard]] bool xal_is_lisp_ws(int64_t c) {
  return ((c == int64_t{32}) || (c == int64_t{10}) || (c == int64_t{9}) || (c == int64_t{13}));
}

/// Check whether a byte delimits a Lisp atom token in the signature scanner.
[[nodiscard]] bool xal_is_lisp_delim(int64_t c) {
  return (xal_is_lisp_ws(c) ||
    (c == int64_t{40}) ||
    (c == int64_t{41}) ||
    (c == int64_t{34}) ||
    (c == int64_t{39}) ||
    (c == int64_t{59}) ||
    (c == int64_t{44}) ||
    (c == int64_t{96}));
}

/// Skip a double-quoted Lisp string literal while respecting backslash escapes.
[[nodiscard]] int64_t xal_skip_lisp_str(std::string s, int64_t i, int64_t n) {
  if (i >= n) {
    return n;
  } else {
    const auto c = al_at(s, i);
    if (c == int64_t{34}) {
      return al_fx_add(i, int64_t{1});
    } else if (c == int64_t{92}) {
      return xal_skip_lisp_str(s, al_fx_add(i, int64_t{2}), n);
    } else {
      return xal_skip_lisp_str(s, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// |...| symbol token (only at a token start, like the compiler's reader): runs to the matching unescaped `|`
/// (backslash escapes the next byte); an unterminated one runs to the end of the text.
[[nodiscard]] int64_t xal_skip_bar_sym(std::string s, int64_t i, int64_t n) {
  if (i >= n) {
    return n;
  } else {
    const auto c = al_at(s, i);
    if (c == int64_t{124}) {
      return al_fx_add(i, int64_t{1});
    } else if (c == int64_t{92}) {
      return xal_skip_bar_sym(s, al_fx_add(i, int64_t{2}), n);
    } else {
      return xal_skip_bar_sym(s, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// Symbol name of a |...| token, decoded by the compiler's own reader (case folding and escapes included).
/// An unreadable token (unterminated) keeps its raw text.
[[nodiscard]] std::string xal_bar_name(std::string raw) {
  const auto r = al_try_parse_lisp(raw);
  if (al_eq(al_at_c<0>(r), al_sym("ok")) &&
    al_is_pair(al_at_c<1>(r)) &&
    al_is_sym(al_head(al_at_c<1>(r)))) {
    return al_str(al_head(al_at_c<1>(r)));
  } else {
    return raw;
  }
}

/// Scan to the end of a Lisp atom and track whether any uppercase ASCII letter requires downcasing.
[[nodiscard]] std::tuple<AlVal, AlVal> xal_scan_lisp_atom(std::string s, int64_t i, int64_t n, bool has_up) {
  if (i >= n) {
    return std::make_tuple(i, has_up);
  } else {
    const auto c = al_at(s, i);
    if (xal_is_lisp_delim(c)) {
      return std::make_tuple(i, has_up);
    } else {
      return xal_scan_lisp_atom(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        (has_up || ((c >= int64_t{65}) && (c <= int64_t{90})))
      );
    }
  }
}

/// Map a capability name string (io, fs-ro, fs-rw, fs, net, exec, actors, jit, try, dyn, ffi) to its bitmask.
[[nodiscard]] int64_t xal_cap_name_mask(std::string c) {
  if (al_equal(c, "io")) {
    return int64_t{1};
  } else if (al_equal(c, "fs-ro")) {
    return int64_t{2};
  } else if (al_equal(c, "fs-rw")) {
    return int64_t{4};
  } else if (al_equal(c, "fs")) {
    return int64_t{6};
  } else if (al_equal(c, "net")) {
    return int64_t{8};
  } else if (al_equal(c, "exec")) {
    return int64_t{16};
  } else if (al_equal(c, "actors")) {
    return int64_t{32};
  } else if (al_equal(c, "jit")) {
    return int64_t{64};
  } else if (al_equal(c, "try")) {
    return int64_t{128};
  } else if (al_equal(c, "dyn")) {
    return int64_t{256};
  } else if (al_equal(c, "ffi")) {
    return int64_t{512};
  } else {
    return int64_t{0};
  }
}

/// Convert a '!cap' token into its capability bitmask, or 0 if not a capability annotation.
[[nodiscard]] int64_t xal_cap_tok_mask(std::string tok) {
  const auto n = al_len(tok);
  if ((n >= int64_t{2}) && (al_at_c<0>(tok) == int64_t{33})) {
    return xal_cap_name_mask(al_sub(tok, int64_t{1}, n));
  } else {
    return int64_t{0};
  }
}

/// Store a positive uniqueness/capability bitmask for name, deleting any stale zero entry.
[[nodiscard]] XalIntmap xal_put_nonzero_mask(XalIntmap mp, std::string nm, int64_t mask) {
  if (mask > int64_t{0}) {
    return al_put(mp, nm, mask);
  } else if (al_has(mp, nm)) {
    return al_del(mp, nm);
  } else {
    return mp;
  }
}

/// Record a top-level public or private defun signature and its uniqueness/capability masks.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xal_rec_defun(std::vector<AlVal> meta, int64_t umask, int64_t cmask, XalIntmap defuns, XalIntmap ldefuns, std::vector<XalStrintpair> top_ord, std::vector<AlVal> mst) {
  const auto kind = al_at_c<0>(meta);
  const auto name = al_at_c<1>(meta);
  const auto pc = al_at_c<2>(meta);
  if (kind == int64_t{1}) {
    const auto uq1 = xal_put_nonzero_mask(al_at_c<9>(mst), name, umask);
    const auto cp1 = xal_put_nonzero_mask(al_at_c<11>(mst), name, cmask);
    return std::make_tuple(al_put(defuns, name, pc), ldefuns, al_cons(al_cons(name, pc), top_ord), al_put(al_put(mst, int64_t{9}, uq1), int64_t{11}, cp1));
  } else {
    return std::make_tuple(defuns, al_put(ldefuns, name, pc), top_ord, mst);
  }
}

/// Qualify module-local definitions as '<mod>/<name>' and promote exported defs to public signatures.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal> xal_finalize_mod_defs_loop(std::string cur_mod, XalStrset mexp, XalVeclist mdefs, XalIntmap defuns, XalIntmap ldefuns, std::vector<XalStrintpair> top_ord, XalIntmap uniqs, XalIntmap caps) {
  if (al_is_null(mdefs)) {
    return std::make_tuple(defuns, ldefuns, top_ord, uniqs, caps);
  } else {
    const auto ent = al_head(mdefs);
    const auto kind = al_at_c<0>(ent);
    const auto raw = al_at_c<1>(ent);
    const auto ar = al_at_c<2>(ent);
    const auto umask = al_at_c<3>(ent);
    const auto cmask = al_at_c<4>(ent);
    const auto mangled = al_cat(cur_mod, "/", raw);
    const auto is_exp = (al_has(mexp, raw) || al_has(mexp, "*") || al_has(mexp, ":all"));
    if ((kind == int64_t{1}) && al_truthy(is_exp)) {
      return xal_finalize_mod_defs_loop(
        cur_mod,
        mexp,
        al_tail(mdefs),
        al_put(defuns, mangled, ar),
        ldefuns,
        al_cons(al_cons(mangled, ar), top_ord),
        xal_put_nonzero_mask(uniqs, mangled, umask),
        xal_put_nonzero_mask(caps, mangled, cmask)
      );
    } else {
      return xal_finalize_mod_defs_loop(
        cur_mod,
        mexp,
        al_tail(mdefs),
        defuns,
        al_put(ldefuns, mangled, ar),
        top_ord,
        uniqs,
        caps
      );
    }
  }
}

/// Build a set of raw unqualified function names defined inside the current (module ...) block.
[[nodiscard]] XalUniqstrset xal_mdefs_raw_map(XalVeclist mdefs, XalUniqstrset acc) {
  if (al_is_null(mdefs)) {
    return acc;
  } else {
    return xal_mdefs_raw_map(al_tail(mdefs), al_put(acc, al_at_c<1>(al_head(mdefs)), true));
  }
}

/// Propagate unresolved module-body symbol references to top-level refs after excluding module-local defs.
[[nodiscard]] XalStrset xal_flush_mod_refs_loop(XalStrlist ks, XalStrset mraw, XalStrset tr) {
  if (al_is_null(ks)) {
    return tr;
  } else {
    const auto k = al_head(ks);
    return xal_flush_mod_refs_loop(
      al_tail(ks),
      mraw,
      al_if(al_has(mraw, k), [&]() { return tr; }, [&]() { return al_put(tr, k, true); })
    );
  }
}

/// Flush deferred symbol references recorded inside a closed (module ...) block into unit-level references.
[[nodiscard]] XalStrset xal_flush_mod_refs(std::vector<AlVal> mst) {
  const auto mrefs = al_at_c<13>(mst);
  if (al_len(mrefs) == int64_t{0}) {
    return al_at_c<12>(mst);
  } else {
    return xal_flush_mod_refs_loop(
      al_map_keys(mrefs),
      xal_mdefs_raw_map(al_at_c<2>(mst), AlMap{}),
      al_at_c<12>(mst)
    );
  }
}

/// Record a parsed defun signature either at file scope or inside the active (module ...) accumulator.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xal_rec_form_def(int64_t kind, std::string name, int64_t pc, int64_t umask, int64_t cmask, std::vector<AlVal> mst, XalIntmap defuns, XalIntmap ldefuns, std::vector<XalStrintpair> top_ord) {
  const auto cur_mod = al_at_c<0>(mst);
  const auto bmask = al_at_c<14>(mst);
  const auto mst0 = al_put(al_put(al_put(al_put(mst, int64_t{7}, int64_t{0}), int64_t{8}, int64_t{0}), int64_t{10}, int64_t{0}), int64_t{14}, int64_t{0});
  if (al_len(cur_mod) == int64_t{0}) {
    return xal_rec_defun(
      std::vector<AlVal>{kind, name, pc},
      umask,
      cmask,
      defuns,
      ldefuns,
      top_ord,
      al_if((kind == int64_t{1}), [&]() { return al_put(mst0, int64_t{15}, xal_put_nonzero_mask(al_at_c<15>(mst0), name, bmask)); }, [&]() { return mst0; })
    );
  } else {
    const auto nm2 = al_put(al_put(mst0, int64_t{2}, al_cons(std::vector<AlVal>{kind, name, pc, umask, cmask, bmask}, al_at_c<2>(mst0))), int64_t{3}, al_put(al_at_c<3>(mst0), name, true));
    return std::make_tuple(defuns, ldefuns, top_ord, nm2);
  }
}

/// Append a length-prefixed token to the structural declaration fingerprint stream for cache invalidation.
[[nodiscard]] std::vector<AlVal> xal_push_decl_tok(std::vector<AlVal> mst, std::string tok) {
  const auto acc = al_at_c<6>(mst);
  return al_put(mst, int64_t{6}, al_cons(tok, al_cons(al_bytes_u32(al_len(tok)), acc)));
}

/// Append sorted '<pfx><name>:<mask>' tokens into the declaration hash stream so mask changes invalidate caches.
[[nodiscard]] XalStrlist xal_push_mask_decls_loop(std::string pfx, XalStrlist keys, XalIntmap mp, XalStrlist acc) {
  if (al_is_null(keys)) {
    return acc;
  } else {
    const auto k = al_head(keys);
    const auto tok = al_cat(pfx, k, ":", al_str(al_map_get_or(mp, k, int64_t{0})));
    return xal_push_mask_decls_loop(
      pfx,
      al_tail(keys),
      mp,
      al_cons(tok, al_cons(al_bytes_u32(al_len(tok)), acc))
    );
  }
}

/// Mark the start of a structural top-level declaration (macro/struct/data/import/export) in the fingerprint stream.
[[nodiscard]] std::vector<AlVal> xal_decl_start(std::vector<AlVal> mst, std::string kind) {
  const auto cur_mod = al_at_c<0>(mst);
  return xal_push_decl_tok(xal_push_decl_tok(mst, al_cat("@", cur_mod)), al_cat("(", kind));
}

/// Append sorted uniqueness and capability mask tokens to the declaration stream and return its SHA-256 hash.
[[nodiscard]] std::string xal_finish_scan_decls(XalIntmap u2, XalIntmap c2, std::vector<AlVal> mst) {
  const auto ukeys = al_map_keys(u2);
  const auto drev1 = al_if(al_list_empty(ukeys), [&]() { return al_at_c<6>(mst); }, [&]() { return xal_push_mask_decls_loop("!u:", xal_sort_str_list(ukeys), u2, al_at_c<6>(mst)); });
  const auto ckeys = al_map_keys(c2);
  const auto drev2 = al_if(al_list_empty(ckeys), [&]() { return drev1; }, [&]() { return xal_push_mask_decls_loop("!c:", xal_sort_str_list(ckeys), c2, drev1); });
  const auto b2 = al_at_c<15>(mst);
  const auto bkeys = al_map_keys(b2);
  const auto drev3 = al_if(al_list_empty(bkeys), [&]() { return drev2; }, [&]() { return xal_push_mask_decls_loop("!b:", xal_sort_str_list(bkeys), b2, drev2); });
  if (al_is_null(drev3)) {
    return "";
  } else {
    return xal_hash16(al_bytes_concat(al_reverse(drev3)));
  }
}

/// Check whether the signature scanner state is currently inspecting a defun's return-type or capability header.
[[nodiscard]] bool xal_scan_in_hdr_p(int64_t hst) {
  return ((hst == int64_t{9}) ||
    (hst == int64_t{10}) ||
    (hst == int64_t{12}) ||
    (hst == int64_t{13}) ||
    (hst == int64_t{14}) ||
    (hst == int64_t{17}));
}

/// Skip a string while preserving declaration tokens and closing any pending signature.
// local
[[nodiscard]] std::vector<AlVal> xal_scan_string(std::string s, int64_t i, int64_t n, int64_t depth, int64_t hst, int64_t hkind, std::string hname, int64_t pc, XalIntmap defuns, XalIntmap ldefuns, std::vector<XalStrintpair> top_ord, XalUniqstrset refs, std::vector<AlVal> mst, int64_t bdepth) {
  const auto ni = xal_skip_lisp_str(s, al_fx_add(i, int64_t{1}), n);
  if (depth == bdepth) {
    return xal_scan_loop(
      s,
      ni,
      n,
      depth,
      false,
      int64_t{0},
      int64_t{0},
      "",
      int64_t{0},
      defuns,
      ldefuns,
      top_ord,
      refs,
      mst
    );
  } else if (hst == int64_t{10}) {
    return xal_scan_loop(
      s,
      ni,
      n,
      depth,
      false,
      int64_t{12},
      hkind,
      hname,
      pc,
      defuns,
      ldefuns,
      top_ord,
      refs,
      mst
    );
  } else if (xal_scan_in_hdr_p(hst)) {
    const auto [d2, ld2, to2, nmst] = xal_rec_form_def(
      hkind,
      hname,
      pc,
      al_at_c<7>(mst),
      al_if(((hst == int64_t{14}) || (hst == int64_t{17})), [&]() { return al_at_c<10>(mst); }, [&]() { return int64_t{0}; }),
      mst,
      defuns,
      ldefuns,
      top_ord
    );
    return xal_scan_loop(
      s,
      ni,
      n,
      depth,
      false,
      int64_t{0},
      int64_t{0},
      "",
      int64_t{0},
      d2,
      ld2,
      to2,
      refs,
      nmst
    );
  } else {
    const auto nmst0 = al_if(((hst == int64_t{8}) || (hst == int64_t{7})), [&]() { return xal_push_decl_tok(mst, al_sub(s, i, ni)); }, [&]() { return mst; });
    const auto nmst = [&]() -> AlVal {
      if ((hst == int64_t{4}) && (depth == al_fx_add(bdepth, int64_t{3}))) {
        const auto ptok = al_at_c<8>(nmst0);
        const auto k = al_fx_sub(pc, int64_t{1});
        const auto is_bang = ((ptok == int64_t{1}) &&
          (al_fx_sub(ni, i) >= int64_t{4}) &&
          (al_at(s, al_fx_add(i, int64_t{1})) == int64_t{33}) &&
          (k >= int64_t{0}) &&
          (k < int64_t{60}));
        const auto um0 = al_at_c<7>(nmst0);
        const auto um1 = al_if((al_truthy(is_bang) && ((um0 & al_shl(int64_t{1}, k)) == int64_t{0})), [&]() { return (um0 | al_shl(int64_t{1}, k)); }, [&]() { return um0; });
        return al_put(al_put(nmst0, int64_t{7}, um1), int64_t{8}, al_fx_add(ptok, int64_t{1}));
      } else {
        return nmst0;
      }
    }();
    const auto nhst = (((hst == int64_t{4}) || (hst == int64_t{7}) || (hst == int64_t{8}) || (hst == int64_t{11})) ? hst : int64_t{0});
    return xal_scan_loop(
      s,
      ni,
      n,
      depth,
      false,
      nhst,
      hkind,
      hname,
      pc,
      defuns,
      ldefuns,
      top_ord,
      refs,
      nmst
    );
  }
}

/// Advance over quote prefixes and record the implicit proper-list reference for splicing.
// local
[[nodiscard]] std::vector<AlVal> xal_scan_quote(std::string s, int64_t i, int64_t n, int64_t depth, int64_t hst, int64_t hkind, std::string hname, int64_t pc, XalIntmap defuns, XalIntmap ldefuns, std::vector<XalStrintpair> top_ord, XalUniqstrset refs, std::vector<AlVal> mst, int64_t bdepth, int64_t c, bool in_mod) {
  const auto is_spl = ((c == int64_t{44}) &&
    (al_fx_add(i, int64_t{1}) < n) &&
    (al_at(s, al_fx_add(i, int64_t{1})) == int64_t{64}));
  const auto ni = al_if(al_truthy(is_spl), [&]() { return al_fx_add(i, int64_t{2}); }, [&]() { return al_fx_add(i, int64_t{1}); });
  const XalUniqstrset nrefs = al_if(al_truthy(is_spl), [&]() { return al_put(refs, "xa-std-proper-list-p", true); }, [&]() { return refs; });
  const auto mst_s = [&]() -> AlVal {
    if (al_truthy(is_spl)) {
      if (in_mod) {
        return al_put(mst, int64_t{13}, al_put(al_at_c<13>(mst), "xa-std-proper-list-p", true));
      } else {
        return al_put(mst, int64_t{12}, al_put(al_at_c<12>(mst), "xa-std-proper-list-p", true));
      }
    } else {
      return mst;
    }
  }();
  if (depth == bdepth) {
    return xal_scan_loop(
      s,
      ni,
      n,
      depth,
      ((c == int64_t{39}) || (c == int64_t{96})),
      int64_t{0},
      int64_t{0},
      "",
      int64_t{0},
      defuns,
      ldefuns,
      top_ord,
      nrefs,
      mst_s
    );
  } else if (xal_scan_in_hdr_p(hst)) {
    const auto [d2, ld2, to2, nmst] = xal_rec_form_def(
      hkind,
      hname,
      pc,
      al_at_c<7>(mst_s),
      al_if(((hst == int64_t{14}) || (hst == int64_t{17})), [&]() { return al_at_c<10>(mst_s); }, [&]() { return int64_t{0}; }),
      mst_s,
      defuns,
      ldefuns,
      top_ord
    );
    return xal_scan_loop(
      s,
      ni,
      n,
      depth,
      false,
      int64_t{0},
      int64_t{0},
      "",
      int64_t{0},
      d2,
      ld2,
      to2,
      nrefs,
      nmst
    );
  } else {
    const auto nmst0 = al_if(((hst == int64_t{8}) || (hst == int64_t{7})), [&]() { return xal_push_decl_tok(mst_s, al_sub(s, i, ni)); }, [&]() { return mst_s; });
    const auto nmst = al_if(((hst == int64_t{4}) && (depth == al_fx_add(bdepth, int64_t{3}))), [&]() { return al_put(nmst0, int64_t{8}, al_fx_add(al_at_c<8>(nmst0), int64_t{1})); }, [&]() { return nmst0; });
    const auto nhst = (((hst == int64_t{4}) || (hst == int64_t{7}) || (hst == int64_t{8}) || (hst == int64_t{11})) ? hst : int64_t{0});
    return xal_scan_loop(
      s,
      ni,
      n,
      depth,
      false,
      nhst,
      hkind,
      hname,
      pc,
      defuns,
      ldefuns,
      top_ord,
      nrefs,
      nmst
    );
  }
}

/// Advance past a vector opener without treating it as an executable form head.
// local
[[nodiscard]] std::vector<AlVal> xal_scan_vector(std::string s, int64_t i, int64_t n, int64_t depth, int64_t hst, int64_t hkind, std::string hname, int64_t pc, XalIntmap defuns, XalIntmap ldefuns, std::vector<XalStrintpair> top_ord, XalUniqstrset refs, std::vector<AlVal> mst, int64_t bdepth) {
  if (depth == bdepth) {
    return xal_scan_loop(
      s,
      al_fx_add(i, int64_t{2}),
      n,
      al_fx_add(depth, int64_t{1}),
      false,
      int64_t{0},
      int64_t{0},
      "",
      int64_t{0},
      defuns,
      ldefuns,
      top_ord,
      refs,
      mst
    );
  } else if (xal_scan_in_hdr_p(hst)) {
    const auto [d2, ld2, to2, nmst] = xal_rec_form_def(
      hkind,
      hname,
      pc,
      al_at_c<7>(mst),
      al_if((hst == int64_t{17}), [&]() { return al_at_c<10>(mst); }, [&]() { return int64_t{0}; }),
      mst,
      defuns,
      ldefuns,
      top_ord
    );
    return xal_scan_loop(
      s,
      al_fx_add(i, int64_t{2}),
      n,
      al_fx_add(depth, int64_t{1}),
      false,
      int64_t{0},
      int64_t{0},
      "",
      int64_t{0},
      d2,
      ld2,
      to2,
      refs,
      nmst
    );
  } else {
    const auto nmst0 = al_if(((hst == int64_t{7}) || (hst == int64_t{8})), [&]() { return xal_push_decl_tok(mst, "#("); }, [&]() { return mst; });
    const auto nmst = al_if(((hst == int64_t{4}) && (depth == al_fx_add(bdepth, int64_t{3}))), [&]() { return al_put(nmst0, int64_t{8}, al_fx_add(al_at_c<8>(nmst0), int64_t{1})); }, [&]() { return nmst0; });
    const auto nhst = (((hst == int64_t{4}) || (hst == int64_t{7}) || (hst == int64_t{8}) || (hst == int64_t{11})) ? hst : int64_t{0});
    return xal_scan_loop(
      s,
      al_fx_add(i, int64_t{2}),
      n,
      al_fx_add(depth, int64_t{1}),
      false,
      nhst,
      hkind,
      hname,
      pc,
      defuns,
      ldefuns,
      top_ord,
      refs,
      nmst
    );
  }
}

/// Enter a list and advance the form-head, parameter or capability scan state.
// local
[[nodiscard]] std::vector<AlVal> xal_scan_open(std::string s, int64_t i, int64_t n, int64_t depth, bool tq, int64_t hst, int64_t hkind, std::string hname, int64_t pc, XalIntmap defuns, XalIntmap ldefuns, std::vector<XalStrintpair> top_ord, XalUniqstrset refs, std::vector<AlVal> mst, int64_t bdepth) {
  if (depth == bdepth) {
    if (tq) {
      return xal_scan_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        al_fx_add(depth, int64_t{1}),
        false,
        int64_t{0},
        int64_t{0},
        "",
        int64_t{0},
        defuns,
        ldefuns,
        top_ord,
        refs,
        mst
      );
    } else {
      return xal_scan_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        al_fx_add(depth, int64_t{1}),
        false,
        int64_t{1},
        int64_t{0},
        "",
        int64_t{0},
        defuns,
        ldefuns,
        top_ord,
        refs,
        mst
      );
    }
  } else if ((depth == al_fx_add(bdepth, int64_t{1})) && (hst == int64_t{2})) {
    return xal_scan_loop(
      s,
      al_fx_add(i, int64_t{1}),
      n,
      al_fx_add(depth, int64_t{1}),
      false,
      int64_t{15},
      hkind,
      "",
      int64_t{0},
      defuns,
      ldefuns,
      top_ord,
      refs,
      al_put(al_put(al_put(mst, int64_t{7}, int64_t{0}), int64_t{8}, int64_t{0}), int64_t{10}, int64_t{0})
    );
  } else if ((depth == al_fx_add(bdepth, int64_t{2})) && (hst == int64_t{16})) {
    return xal_scan_loop(
      s,
      al_fx_add(i, int64_t{1}),
      n,
      al_fx_add(depth, int64_t{1}),
      false,
      int64_t{18},
      hkind,
      hname,
      int64_t{0},
      defuns,
      ldefuns,
      top_ord,
      refs,
      mst
    );
  } else if ((depth == al_fx_add(bdepth, int64_t{1})) && (hst == int64_t{3})) {
    return xal_scan_loop(
      s,
      al_fx_add(i, int64_t{1}),
      n,
      al_fx_add(depth, int64_t{1}),
      false,
      int64_t{4},
      hkind,
      hname,
      int64_t{0},
      defuns,
      ldefuns,
      top_ord,
      refs,
      al_put(al_put(al_put(mst, int64_t{7}, int64_t{0}), int64_t{8}, int64_t{0}), int64_t{10}, int64_t{0})
    );
  } else if ((depth == al_fx_add(bdepth, int64_t{2})) && (hst == int64_t{4})) {
    return xal_scan_loop(
      s,
      al_fx_add(i, int64_t{1}),
      n,
      al_fx_add(depth, int64_t{1}),
      false,
      int64_t{4},
      hkind,
      hname,
      al_fx_add(pc, int64_t{1}),
      defuns,
      ldefuns,
      top_ord,
      refs,
      al_put(mst, int64_t{8}, int64_t{0})
    );
  } else if ((depth == al_fx_add(bdepth, int64_t{1})) && ((hst == int64_t{9}) || (hst == int64_t{12}))) {
    return xal_scan_loop(
      s,
      al_fx_add(i, int64_t{1}),
      n,
      al_fx_add(depth, int64_t{1}),
      false,
      int64_t{13},
      hkind,
      hname,
      pc,
      defuns,
      ldefuns,
      top_ord,
      refs,
      al_put(mst, int64_t{10}, int64_t{0})
    );
  } else if ((depth == al_fx_add(bdepth, int64_t{1})) && (hst == int64_t{10})) {
    return xal_scan_loop(
      s,
      al_fx_add(i, int64_t{1}),
      n,
      al_fx_add(depth, int64_t{1}),
      false,
      int64_t{11},
      hkind,
      hname,
      pc,
      defuns,
      ldefuns,
      top_ord,
      refs,
      mst
    );
  } else if ((hst == int64_t{13}) || (hst == int64_t{14}) || (hst == int64_t{17})) {
    const auto [d2, ld2, to2, nmst] = xal_rec_form_def(
      hkind,
      hname,
      pc,
      al_at_c<7>(mst),
      al_if((hst == int64_t{17}), [&]() { return al_at_c<10>(mst); }, [&]() { return int64_t{0}; }),
      mst,
      defuns,
      ldefuns,
      top_ord
    );
    return xal_scan_loop(
      s,
      al_fx_add(i, int64_t{1}),
      n,
      al_fx_add(depth, int64_t{1}),
      false,
      int64_t{0},
      int64_t{0},
      "",
      int64_t{0},
      d2,
      ld2,
      to2,
      refs,
      nmst
    );
  } else {
    const auto nmst0 = al_if(((hst == int64_t{7}) || (hst == int64_t{8})), [&]() { return xal_push_decl_tok(mst, "("); }, [&]() { return mst; });
    const auto nmst = al_if(((hst == int64_t{4}) && (depth == al_fx_add(bdepth, int64_t{3}))), [&]() { return al_put(nmst0, int64_t{8}, al_fx_add(al_at_c<8>(nmst0), int64_t{1})); }, [&]() { return nmst0; });
    const auto nhst = (((hst == int64_t{4}) || (hst == int64_t{7}) || (hst == int64_t{8}) || (hst == int64_t{11})) ? hst : int64_t{0});
    return xal_scan_loop(
      s,
      al_fx_add(i, int64_t{1}),
      n,
      al_fx_add(depth, int64_t{1}),
      false,
      nhst,
      hkind,
      hname,
      pc,
      defuns,
      ldefuns,
      top_ord,
      refs,
      nmst
    );
  }
}

/// Close a list, recording the completed header or flushing a completed module.
// local
[[nodiscard]] std::vector<AlVal> xal_scan_close(std::string s, int64_t i, int64_t n, int64_t depth, int64_t hst, int64_t hkind, std::string hname, int64_t pc, XalIntmap defuns, XalIntmap ldefuns, std::vector<XalStrintpair> top_ord, XalUniqstrset refs, std::vector<AlVal> mst, int64_t bdepth, bool in_mod, std::string cur_mod) {
  if (depth == int64_t{0}) {
    return xal_scan_loop(
      s,
      al_fx_add(i, int64_t{1}),
      n,
      int64_t{0},
      false,
      int64_t{0},
      int64_t{0},
      "",
      int64_t{0},
      defuns,
      ldefuns,
      top_ord,
      refs,
      mst
    );
  } else if ((depth == int64_t{1}) && in_mod) {
    const auto [d2, ld2, to2, u2, c2] = xal_finalize_mod_defs_loop(
      cur_mod,
      al_at_c<1>(mst),
      al_reverse(al_at_c<2>(mst)),
      defuns,
      ldefuns,
      top_ord,
      al_at_c<9>(mst),
      al_at_c<11>(mst)
    );
    const auto tr2 = xal_flush_mod_refs(mst);
    [[maybe_unused]] const auto _x_th_1 = xal_t18c_mod_bor(cur_mod, al_at_c<1>(mst), al_at_c<2>(mst), al_at_c<15>(mst));
    [[maybe_unused]] const auto _x_th_2 = al_put(al_put(al_put(al_put(al_put(al_put(al_put(al_put(al_put(al_put(al_put(mst, int64_t{0}, ""), int64_t{1}, AlMap{}), int64_t{2}, nullptr), int64_t{7}, int64_t{0}), int64_t{8}, int64_t{0}), int64_t{9}, u2), int64_t{10}, int64_t{0}), int64_t{11}, c2), int64_t{12}, tr2), int64_t{13}, AlMap{}), int64_t{15}, _x_th_1);
    return xal_scan_loop(
      s,
      al_fx_add(i, int64_t{1}),
      n,
      int64_t{0},
      false,
      int64_t{0},
      int64_t{0},
      "",
      int64_t{0},
      d2,
      ld2,
      to2,
      refs,
      _x_th_2
    );
  } else if ((depth == al_fx_add(bdepth, int64_t{2})) && (hst == int64_t{16})) {
    return xal_scan_loop(
      s,
      al_fx_add(i, int64_t{1}),
      n,
      al_fx_sub(depth, int64_t{1}),
      false,
      int64_t{3},
      hkind,
      hname,
      int64_t{0},
      defuns,
      ldefuns,
      top_ord,
      refs,
      al_put(al_put(al_put(mst, int64_t{7}, int64_t{0}), int64_t{8}, int64_t{0}), int64_t{10}, int64_t{0})
    );
  } else if ((depth == al_fx_add(bdepth, int64_t{3})) && (hst == int64_t{18})) {
    return xal_scan_loop(
      s,
      al_fx_add(i, int64_t{1}),
      n,
      al_fx_sub(depth, int64_t{1}),
      false,
      int64_t{16},
      hkind,
      hname,
      int64_t{0},
      defuns,
      ldefuns,
      top_ord,
      refs,
      mst
    );
  } else if ((depth == al_fx_add(bdepth, int64_t{2})) && (hst == int64_t{4})) {
    return xal_scan_loop(
      s,
      al_fx_add(i, int64_t{1}),
      n,
      al_fx_sub(depth, int64_t{1}),
      false,
      int64_t{9},
      hkind,
      hname,
      pc,
      defuns,
      ldefuns,
      top_ord,
      refs,
      al_put(mst, int64_t{10}, int64_t{0})
    );
  } else if ((depth == al_fx_add(bdepth, int64_t{1})) &&
    ((hst == int64_t{9}) ||
      (hst == int64_t{10}) ||
      (hst == int64_t{12}) ||
      (hst == int64_t{17}))) {
    const auto [d2, ld2, to2, nmst] = xal_rec_form_def(
      hkind,
      hname,
      pc,
      al_at_c<7>(mst),
      int64_t{0},
      mst,
      defuns,
      ldefuns,
      top_ord
    );
    return xal_scan_loop(
      s,
      al_fx_add(i, int64_t{1}),
      n,
      al_fx_sub(depth, int64_t{1}),
      false,
      int64_t{0},
      int64_t{0},
      "",
      int64_t{0},
      d2,
      ld2,
      to2,
      refs,
      nmst
    );
  } else if ((depth == al_fx_add(bdepth, int64_t{2})) && ((hst == int64_t{13}) || (hst == int64_t{14}))) {
    const auto cm = al_if((hst == int64_t{14}), [&]() { return al_at_c<10>(mst); }, [&]() { return int64_t{0}; });
    if (cm > int64_t{0}) {
      return xal_scan_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        al_fx_sub(depth, int64_t{1}),
        false,
        int64_t{17},
        hkind,
        hname,
        pc,
        defuns,
        ldefuns,
        top_ord,
        refs,
        al_put(mst, int64_t{10}, cm)
      );
    } else {
      const auto [d2, ld2, to2, nmst] = xal_rec_form_def(
        hkind,
        hname,
        pc,
        al_at_c<7>(mst),
        int64_t{0},
        mst,
        defuns,
        ldefuns,
        top_ord
      );
      return xal_scan_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        al_fx_sub(depth, int64_t{1}),
        false,
        int64_t{0},
        int64_t{0},
        "",
        int64_t{0},
        d2,
        ld2,
        to2,
        refs,
        nmst
      );
    }
  } else {
    const auto nd = al_fx_sub(depth, int64_t{1});
    const auto in_decl = ((hst == int64_t{6}) || (hst == int64_t{7}) || (hst == int64_t{8}));
    const auto nmst = al_if(al_truthy(in_decl), [&]() { return xal_push_decl_tok(mst, ")"); }, [&]() { return mst; });
    const auto nhst = [&]() -> AlVal {
      if ((hst == int64_t{4}) && (nd >= al_fx_add(bdepth, int64_t{2}))) {
        return int64_t{4};
      } else if (hst == int64_t{11}) {
        if (nd >= al_fx_add(bdepth, int64_t{2})) {
          return int64_t{11};
        } else {
          return int64_t{12};
        }
      } else if ((hst == int64_t{7}) && (nd >= al_fx_add(bdepth, int64_t{1}))) {
        return int64_t{7};
      } else if ((hst == int64_t{8}) && (nd >= al_fx_add(bdepth, int64_t{1}))) {
        return int64_t{8};
      } else {
        return int64_t{0};
      }
    }();
    return xal_scan_loop(
      s,
      al_fx_add(i, int64_t{1}),
      n,
      nd,
      false,
      nhst,
      hkind,
      hname,
      pc,
      defuns,
      ldefuns,
      top_ord,
      refs,
      nmst
    );
  }
}

/// Consume an atom in a return, capability or generic header, or resume scanning the body.
// local
[[nodiscard]] std::vector<AlVal> xal_scan_atom_tail(std::string s, int64_t e, int64_t n, int64_t depth, int64_t hst, int64_t hkind, std::string hname, int64_t pc, XalIntmap defuns, XalIntmap ldefuns, std::vector<XalStrintpair> top_ord, XalUniqstrset nrefs, std::vector<AlVal> mst_tr, bool is_sym, std::string tok) {
  if (hst == int64_t{9}) {
    if (is_sym && al_equal(tok, "->")) {
      return xal_scan_loop(
        s,
        e,
        n,
        depth,
        false,
        int64_t{10},
        hkind,
        hname,
        pc,
        defuns,
        ldefuns,
        top_ord,
        nrefs,
        mst_tr
      );
    } else {
      const auto cm = al_if(is_sym, [&]() { return xal_cap_tok_mask(tok); }, [&]() { return int64_t{0}; });
      if (cm > int64_t{0}) {
        return xal_scan_loop(
          s,
          e,
          n,
          depth,
          false,
          int64_t{17},
          hkind,
          hname,
          pc,
          defuns,
          ldefuns,
          top_ord,
          nrefs,
          al_put(mst_tr, int64_t{10}, cm)
        );
      } else {
        const auto [d2, ld2, to2, nmst] = xal_rec_form_def(
          hkind,
          hname,
          pc,
          al_at_c<7>(mst_tr),
          int64_t{0},
          mst_tr,
          defuns,
          ldefuns,
          top_ord
        );
        return xal_scan_loop(
          s,
          e,
          n,
          depth,
          false,
          int64_t{0},
          int64_t{0},
          "",
          int64_t{0},
          d2,
          ld2,
          to2,
          nrefs,
          nmst
        );
      }
    }
  } else if (hst == int64_t{10}) {
    return xal_scan_loop(
      s,
      e,
      n,
      depth,
      false,
      int64_t{12},
      hkind,
      hname,
      pc,
      defuns,
      ldefuns,
      top_ord,
      nrefs,
      mst_tr
    );
  } else if (hst == int64_t{11}) {
    return xal_scan_loop(
      s,
      e,
      n,
      depth,
      false,
      int64_t{11},
      hkind,
      hname,
      pc,
      defuns,
      ldefuns,
      top_ord,
      nrefs,
      mst_tr
    );
  } else if (hst == int64_t{12}) {
    const auto cm = al_if(is_sym, [&]() { return xal_cap_tok_mask(tok); }, [&]() { return int64_t{0}; });
    if (cm > int64_t{0}) {
      return xal_scan_loop(
        s,
        e,
        n,
        depth,
        false,
        int64_t{17},
        hkind,
        hname,
        pc,
        defuns,
        ldefuns,
        top_ord,
        nrefs,
        al_put(mst_tr, int64_t{10}, cm)
      );
    } else {
      const auto [d2, ld2, to2, nmst] = xal_rec_form_def(
        hkind,
        hname,
        pc,
        al_at_c<7>(mst_tr),
        int64_t{0},
        mst_tr,
        defuns,
        ldefuns,
        top_ord
      );
      return xal_scan_loop(
        s,
        e,
        n,
        depth,
        false,
        int64_t{0},
        int64_t{0},
        "",
        int64_t{0},
        d2,
        ld2,
        to2,
        nrefs,
        nmst
      );
    }
  } else if (hst == int64_t{13}) {
    const auto cm = al_if((is_sym && (al_len(tok) >= int64_t{2}) && (al_at_c<0>(tok) == int64_t{33})), [&]() { return xal_cap_tok_mask(tok); }, [&]() { return int64_t{-1}; });
    if (cm >= int64_t{0}) {
      return xal_scan_loop(
        s,
        e,
        n,
        depth,
        false,
        int64_t{14},
        hkind,
        hname,
        pc,
        defuns,
        ldefuns,
        top_ord,
        nrefs,
        al_put(mst_tr, int64_t{10}, cm)
      );
    } else {
      const auto [d2, ld2, to2, nmst] = xal_rec_form_def(
        hkind,
        hname,
        pc,
        al_at_c<7>(mst_tr),
        int64_t{0},
        mst_tr,
        defuns,
        ldefuns,
        top_ord
      );
      return xal_scan_loop(
        s,
        e,
        n,
        depth,
        false,
        int64_t{0},
        int64_t{0},
        "",
        int64_t{0},
        d2,
        ld2,
        to2,
        nrefs,
        nmst
      );
    }
  } else if (hst == int64_t{14}) {
    const auto cm = al_if(is_sym, [&]() { return (al_at_c<10>(mst_tr) | xal_cap_tok_mask(tok)); }, [&]() { return al_at_c<10>(mst_tr); });
    return xal_scan_loop(
      s,
      e,
      n,
      depth,
      false,
      int64_t{14},
      hkind,
      hname,
      pc,
      defuns,
      ldefuns,
      top_ord,
      nrefs,
      al_put(mst_tr, int64_t{10}, cm)
    );
  } else if (hst == int64_t{15}) {
    if (!is_sym) {
      return xal_scan_loop(
        s,
        e,
        n,
        depth,
        false,
        int64_t{0},
        int64_t{0},
        "",
        int64_t{0},
        defuns,
        ldefuns,
        top_ord,
        nrefs,
        mst_tr
      );
    } else {
      return xal_scan_loop(
        s,
        e,
        n,
        depth,
        false,
        int64_t{16},
        hkind,
        tok,
        int64_t{0},
        defuns,
        ldefuns,
        top_ord,
        nrefs,
        al_put(al_put(al_put(mst_tr, int64_t{7}, int64_t{0}), int64_t{8}, int64_t{0}), int64_t{10}, int64_t{0})
      );
    }
  } else if (hst == int64_t{16}) {
    if (is_sym) {
      return xal_scan_loop(
        s,
        e,
        n,
        depth,
        false,
        int64_t{16},
        hkind,
        hname,
        int64_t{0},
        defuns,
        ldefuns,
        top_ord,
        nrefs,
        mst_tr
      );
    } else {
      return xal_scan_loop(
        s,
        e,
        n,
        depth,
        false,
        int64_t{0},
        int64_t{0},
        "",
        int64_t{0},
        defuns,
        ldefuns,
        top_ord,
        nrefs,
        mst_tr
      );
    }
  } else if (hst == int64_t{18}) {
    if (is_sym) {
      return xal_scan_loop(
        s,
        e,
        n,
        depth,
        false,
        int64_t{18},
        hkind,
        hname,
        int64_t{0},
        defuns,
        ldefuns,
        top_ord,
        nrefs,
        mst_tr
      );
    } else {
      return xal_scan_loop(
        s,
        e,
        n,
        depth,
        false,
        int64_t{0},
        int64_t{0},
        "",
        int64_t{0},
        defuns,
        ldefuns,
        top_ord,
        nrefs,
        mst_tr
      );
    }
  } else if (hst == int64_t{17}) {
    const auto [d2, ld2, to2, nmst] = xal_rec_form_def(
      hkind,
      hname,
      pc,
      al_at_c<7>(mst_tr),
      al_at_c<10>(mst_tr),
      mst_tr,
      defuns,
      ldefuns,
      top_ord
    );
    return xal_scan_loop(
      s,
      e,
      n,
      depth,
      false,
      int64_t{0},
      int64_t{0},
      "",
      int64_t{0},
      d2,
      ld2,
      to2,
      nrefs,
      nmst
    );
  } else {
    return xal_scan_loop(
      s,
      e,
      n,
      depth,
      false,
      int64_t{0},
      int64_t{0},
      "",
      int64_t{0},
      defuns,
      ldefuns,
      top_ord,
      nrefs,
      mst_tr
    );
  }
}

/// Process form heads, parameters and module declarations after collecting atom references.
// local
[[nodiscard]] std::vector<AlVal> xal_scan_atom_head(std::string s, int64_t e, int64_t n, int64_t depth, int64_t hst, int64_t hkind, std::string hname, int64_t pc, XalIntmap defuns, XalIntmap ldefuns, std::vector<XalStrintpair> top_ord, XalUniqstrset nrefs, std::vector<AlVal> mst_tr, bool is_sym, std::string tok, int64_t bdepth, bool in_mod, bool is_int, int64_t c) {
  if (depth == bdepth) {
    return xal_scan_loop(
      s,
      e,
      n,
      depth,
      false,
      int64_t{0},
      int64_t{0},
      "",
      int64_t{0},
      defuns,
      ldefuns,
      top_ord,
      nrefs,
      mst_tr
    );
  } else if (hst == int64_t{1}) {
    if (al_equal(tok, "defun") || al_equal(tok, "def")) {
      return xal_scan_loop(
        s,
        e,
        n,
        depth,
        false,
        int64_t{2},
        int64_t{1},
        "",
        int64_t{0},
        defuns,
        ldefuns,
        top_ord,
        nrefs,
        mst_tr
      );
    } else if (al_equal(tok, "defun-local") || al_equal(tok, "def-")) {
      return xal_scan_loop(
        s,
        e,
        n,
        depth,
        false,
        int64_t{2},
        int64_t{2},
        "",
        int64_t{0},
        defuns,
        ldefuns,
        top_ord,
        nrefs,
        mst_tr
      );
    } else if ((!in_mod) && al_equal(tok, "module")) {
      return xal_scan_loop(
        s,
        e,
        n,
        depth,
        false,
        int64_t{5},
        int64_t{0},
        "",
        int64_t{0},
        defuns,
        ldefuns,
        top_ord,
        nrefs,
        mst_tr
      );
    } else if (al_equal(tok, "import")) {
      return xal_scan_loop(
        s,
        e,
        n,
        depth,
        false,
        int64_t{6},
        int64_t{0},
        "",
        int64_t{0},
        defuns,
        ldefuns,
        top_ord,
        nrefs,
        xal_decl_start(mst_tr, "import")
      );
    } else if (in_mod && al_equal(tok, "export")) {
      return xal_scan_loop(
        s,
        e,
        n,
        depth,
        false,
        int64_t{7},
        int64_t{0},
        "",
        int64_t{0},
        defuns,
        ldefuns,
        top_ord,
        nrefs,
        xal_decl_start(mst_tr, "export")
      );
    } else if (al_equal(tok, "struct") ||
      al_equal(tok, "defstruct") ||
      al_equal(tok, "newtype") ||
      al_equal(tok, "data") ||
      al_equal(tok, "type") ||
      al_equal(tok, "trait") ||
      al_equal(tok, "impl") ||
      al_equal(tok, "defmacro") ||
      al_equal(tok, "extern-c") ||
      al_equal(tok, "export-c")) {
      return xal_scan_loop(
        s,
        e,
        n,
        depth,
        false,
        int64_t{8},
        int64_t{0},
        "",
        int64_t{0},
        defuns,
        ldefuns,
        top_ord,
        nrefs,
        xal_decl_start(mst_tr, tok)
      );
    } else {
      return xal_scan_loop(
        s,
        e,
        n,
        depth,
        false,
        int64_t{0},
        int64_t{0},
        "",
        int64_t{0},
        defuns,
        ldefuns,
        top_ord,
        nrefs,
        mst_tr
      );
    }
  } else if (hst == int64_t{2}) {
    if (is_int) {
      return xal_scan_loop(
        s,
        e,
        n,
        depth,
        false,
        int64_t{0},
        int64_t{0},
        "",
        int64_t{0},
        defuns,
        ldefuns,
        top_ord,
        nrefs,
        mst_tr
      );
    } else {
      return xal_scan_loop(
        s,
        e,
        n,
        depth,
        false,
        int64_t{3},
        hkind,
        tok,
        int64_t{0},
        defuns,
        ldefuns,
        top_ord,
        nrefs,
        al_put(al_put(al_put(al_put(mst_tr, int64_t{7}, int64_t{0}), int64_t{8}, int64_t{0}), int64_t{10}, int64_t{0}), int64_t{14}, int64_t{0})
      );
    }
  } else if (hst == int64_t{3}) {
    if ((!(c == int64_t{124})) && al_equal(tok, "nil")) {
      return xal_scan_loop(
        s,
        e,
        n,
        depth,
        false,
        int64_t{9},
        hkind,
        hname,
        int64_t{0},
        defuns,
        ldefuns,
        top_ord,
        nrefs,
        al_put(al_put(al_put(mst_tr, int64_t{7}, int64_t{0}), int64_t{8}, int64_t{0}), int64_t{10}, int64_t{0})
      );
    } else {
      return xal_scan_loop(
        s,
        e,
        n,
        depth,
        false,
        int64_t{0},
        int64_t{0},
        "",
        int64_t{0},
        defuns,
        ldefuns,
        top_ord,
        nrefs,
        mst_tr
      );
    }
  } else if (hst == int64_t{4}) {
    if (depth == al_fx_add(bdepth, int64_t{2})) {
      const auto npc = al_if((is_sym && (!(al_equal(tok, "&rest")))), [&]() { return al_fx_add(pc, int64_t{1}); }, [&]() { return pc; });
      return xal_scan_loop(
        s,
        e,
        n,
        depth,
        false,
        int64_t{4},
        hkind,
        hname,
        npc,
        defuns,
        ldefuns,
        top_ord,
        nrefs,
        mst_tr
      );
    } else {
      const auto nmst = [&]() -> AlVal {
        if (depth == al_fx_add(bdepth, int64_t{3})) {
          const auto ptok = al_at_c<8>(mst_tr);
          const auto k = al_fx_sub(pc, int64_t{1});
          const auto is_bang = al_and(
            (ptok == int64_t{1}),
            [&]() -> AlVal {
              return al_and(
                is_sym,
                [&]() -> AlVal {
                  return ((al_len(tok) >= int64_t{2}) &&
                    (al_at_c<0>(tok) == int64_t{33}) &&
                    (k >= int64_t{0}) &&
                    (k < int64_t{60}));
                }
              );
            }
          );
          const auto um0 = al_at_c<7>(mst_tr);
          const auto um1 = al_if((al_truthy(is_bang) && ((um0 & al_shl(int64_t{1}, k)) == int64_t{0})), [&]() { return (um0 | al_shl(int64_t{1}, k)); }, [&]() { return um0; });
          return al_put(al_put(mst_tr, int64_t{7}, um1), int64_t{8}, al_fx_add(ptok, int64_t{1}));
        } else if ((depth == al_fx_add(bdepth, int64_t{4})) &&
          is_sym &&
          (al_equal(tok, "!unique") ||
            al_equal(tok, "!vec") ||
            al_equal(tok, "!map") ||
            al_equal(tok, "!record") ||
            al_equal(tok, "!i64-vec") ||
            al_equal(tok, "!f64-vec") ||
            al_equal(tok, "!f32-vec") ||
            al_equal(tok, "!i32-vec") ||
            al_equal(tok, "!u8-vec")) &&
          (al_at_c<8>(mst_tr) == int64_t{2})) {
          const auto k = al_fx_sub(pc, int64_t{1});
          const auto um0 = al_at_c<7>(mst_tr);
          const auto um1 = al_if(((k >= int64_t{0}) && (k < int64_t{60}) && ((um0 & al_shl(int64_t{1}, k)) == int64_t{0})), [&]() { return (um0 | al_shl(int64_t{1}, k)); }, [&]() { return um0; });
          return al_put(mst_tr, int64_t{7}, um1);
        } else {
          return mst_tr;
        }
      }();
      return xal_scan_loop(
        s,
        e,
        n,
        depth,
        false,
        int64_t{4},
        hkind,
        hname,
        pc,
        defuns,
        ldefuns,
        top_ord,
        nrefs,
        al_put(nmst, int64_t{14}, xal_t18c_scan_bor_bit(mst_tr, al_fx_sub(depth, bdepth), pc, is_sym, tok))
      );
    }
  } else if (hst == int64_t{5}) {
    if (is_sym && (!(al_equal(tok, "nil"))) && (!(al_equal(tok, "t")))) {
      const auto nmst = al_put(al_put(al_put(al_put(al_put(mst_tr, int64_t{0}, tok), int64_t{1}, AlMap{}), int64_t{2}, nullptr), int64_t{5}, al_put(al_at_c<5>(mst_tr), tok, true)), int64_t{13}, AlMap{});
      return xal_scan_loop(
        s,
        e,
        n,
        depth,
        false,
        int64_t{0},
        int64_t{0},
        "",
        int64_t{0},
        defuns,
        ldefuns,
        top_ord,
        nrefs,
        nmst
      );
    } else {
      return xal_scan_loop(
        s,
        e,
        n,
        depth,
        false,
        int64_t{0},
        int64_t{0},
        "",
        int64_t{0},
        defuns,
        ldefuns,
        top_ord,
        nrefs,
        mst_tr
      );
    }
  } else if (hst == int64_t{6}) {
    const auto nmst0 = xal_push_decl_tok(mst_tr, tok);
    const auto nmst = al_if((is_sym && (!(al_equal(tok, "nil"))) && (!(al_equal(tok, "t")))), [&]() { return al_put(nmst0, int64_t{4}, al_put(al_at_c<4>(nmst0), tok, true)); }, [&]() { return nmst0; });
    return xal_scan_loop(
      s,
      e,
      n,
      depth,
      false,
      int64_t{8},
      int64_t{0},
      "",
      int64_t{0},
      defuns,
      ldefuns,
      top_ord,
      nrefs,
      nmst
    );
  } else if (hst == int64_t{7}) {
    const auto nmst0 = xal_push_decl_tok(mst_tr, tok);
    const auto nmst = [&]() -> AlVal {
      if (is_sym &&
        (depth == al_fx_add(bdepth, int64_t{1})) &&
        (!(al_equal(tok, "nil"))) &&
        (!(al_equal(tok, "t")))) {
        return al_put(nmst0, int64_t{1}, al_put(al_at_c<1>(nmst0), tok, true));
      } else {
        return nmst0;
      }
    }();
    return xal_scan_loop(
      s,
      e,
      n,
      depth,
      false,
      int64_t{7},
      int64_t{0},
      "",
      int64_t{0},
      defuns,
      ldefuns,
      top_ord,
      nrefs,
      nmst
    );
  } else if (hst == int64_t{8}) {
    return xal_scan_loop(
      s,
      e,
      n,
      depth,
      false,
      int64_t{8},
      int64_t{0},
      "",
      int64_t{0},
      defuns,
      ldefuns,
      top_ord,
      nrefs,
      xal_push_decl_tok(mst_tr, tok)
    );
  } else {
    return xal_scan_atom_tail(
      s,
      e,
      n,
      depth,
      hst,
      hkind,
      hname,
      pc,
      defuns,
      ldefuns,
      top_ord,
      nrefs,
      mst_tr,
      is_sym,
      tok
    );
  }
}

/// Classify an atom and collect its global and module-scoped references before dispatching its header state.
// local
[[nodiscard]] std::vector<AlVal> xal_scan_atom(std::string s, int64_t i, int64_t n, int64_t depth, int64_t hst, int64_t hkind, std::string hname, int64_t pc, XalIntmap defuns, XalIntmap ldefuns, std::vector<XalStrintpair> top_ord, XalUniqstrset refs, std::vector<AlVal> mst, int64_t bdepth, bool in_mod, int64_t c) {
  const auto [e, has_up] = [&]() -> std::tuple<AlVal, AlVal> {
    if (c == int64_t{124}) {
      return std::make_tuple(xal_skip_bar_sym(s, al_fx_add(i, int64_t{1}), n), nullptr);
    } else {
      return xal_scan_lisp_atom(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        ((c >= int64_t{65}) && (c <= int64_t{90}))
      );
    }
  }();
  const auto is_dot = ((al_fx_sub(e, i) == int64_t{1}) && (c == int64_t{46}));
  const auto is_int = al_and(
    (!al_truthy(is_dot)),
    [&]() -> AlVal {
      return al_and(
        ((c == int64_t{45}) || ((c >= int64_t{48}) && (c <= int64_t{57}))),
        [&]() -> AlVal {
          return xal_is_int_slice(s, i, e);
        }
      );
    }
  );
  const auto is_sym = ((!al_truthy(is_dot)) && (!al_truthy(is_int)));
  const auto raw_tok = [&]() -> AlVal {
    if (al_truthy(is_sym) || (!(hst == int64_t{0}))) {
      if (c == int64_t{124}) {
        return xal_bar_name(al_sub(s, i, e));
      } else {
        return al_sub(s, i, e);
      }
    } else {
      return "";
    }
  }();
  const auto tok = al_if(al_truthy(has_up), [&]() { return al_string_downcase(raw_tok); }, [&]() { return raw_tok; });
  const auto is_uspl = al_and(is_sym, [&]() -> AlVal { return al_equal(tok, "unquote-splicing"); });
  const XalUniqstrset nrefs0 = al_if(al_truthy(is_sym), [&]() { return al_put(refs, tok, true); }, [&]() { return refs; });
  const XalUniqstrset nrefs = al_if(al_truthy(is_uspl), [&]() { return al_put(nrefs0, "xa-std-proper-list-p", true); }, [&]() { return nrefs0; });
  const auto mst_tr0 = [&]() -> AlVal {
    if (al_truthy(is_sym)) {
      if (in_mod) {
        return al_put(mst, int64_t{13}, al_put(al_at_c<13>(mst), tok, true));
      } else {
        return al_put(mst, int64_t{12}, al_put(al_at_c<12>(mst), tok, true));
      }
    } else {
      return mst;
    }
  }();
  const auto mst_tr = [&]() -> AlVal {
    if (al_truthy(is_uspl)) {
      if (in_mod) {
        return al_put(mst_tr0, int64_t{13}, al_put(al_at_c<13>(mst_tr0), "xa-std-proper-list-p", true));
      } else {
        return al_put(mst_tr0, int64_t{12}, al_put(al_at_c<12>(mst_tr0), "xa-std-proper-list-p", true));
      }
    } else {
      return mst_tr0;
    }
  }();
  if (hst == int64_t{0}) {
    return xal_scan_loop(
      s,
      e,
      n,
      depth,
      false,
      int64_t{0},
      int64_t{0},
      "",
      int64_t{0},
      defuns,
      ldefuns,
      top_ord,
      nrefs,
      mst_tr
    );
  } else {
    return xal_scan_atom_head(
      s,
      e,
      n,
      depth,
      hst,
      hkind,
      hname,
      pc,
      defuns,
      ldefuns,
      top_ord,
      nrefs,
      mst_tr,
      al_truthy(is_sym),
      tok,
      bdepth,
      in_mod,
      al_truthy(is_int),
      c
    );
  }
}

/// Single-pass tail-recursive Lisp scanner collecting defun arities, module exports, imports, refs, decl hashes, and !unique/cap masks.
[[nodiscard]] std::vector<AlVal> xal_scan_loop(std::string s, int64_t i, int64_t n, int64_t depth, bool tq, int64_t hst, int64_t hkind, std::string hname, int64_t pc, XalIntmap defuns, XalIntmap ldefuns, std::vector<XalStrintpair> top_ord, XalUniqstrset refs, std::vector<AlVal> mst) {
  const auto cur_mod = al_at_c<0>(mst);
  const auto in_mod = (!(al_len(cur_mod) == int64_t{0}));
  const auto bdepth = (al_truthy(in_mod) ? int64_t{1} : int64_t{0});
  if (i >= n) {
    if (al_truthy(in_mod)) {
      const auto [d2, ld2, to2, u2, c2] = xal_finalize_mod_defs_loop(
        cur_mod,
        al_at_c<1>(mst),
        al_reverse(al_at_c<2>(mst)),
        defuns,
        ldefuns,
        top_ord,
        al_at_c<9>(mst),
        al_at_c<11>(mst)
      );
      const auto mstb = al_put(mst, int64_t{15}, xal_t18c_mod_bor(cur_mod, al_at_c<1>(mst), al_at_c<2>(mst), al_at_c<15>(mst)));
      const auto dh16 = xal_finish_scan_decls(u2, c2, mstb);
      const auto tr2 = xal_flush_mod_refs(mst);
      return std::vector<AlVal>{
        d2,
        ld2,
        al_reverse(to2),
        refs,
        al_at_c<4>(mst),
        al_at_c<5>(mst),
        al_at_c<3>(mst),
        dh16,
        u2,
        c2,
        tr2,
        al_at_c<15>(mstb),
      };
    } else {
      const auto u2 = al_at_c<9>(mst);
      const auto c2 = al_at_c<11>(mst);
      const auto dh16 = xal_finish_scan_decls(u2, c2, mst);
      return std::vector<AlVal>{
        defuns,
        ldefuns,
        al_reverse(top_ord),
        refs,
        al_at_c<4>(mst),
        al_at_c<5>(mst),
        al_at_c<3>(mst),
        dh16,
        u2,
        c2,
        al_at_c<12>(mst),
        al_at_c<15>(mst),
      };
    }
  } else {
    const auto c = al_at(s, i);
    if ((c == int64_t{32}) || (c == int64_t{10}) || (c == int64_t{9}) || (c == int64_t{13})) {
      return xal_scan_loop(
        s,
        al_bytes_skip_ws(s, al_fx_add(i, int64_t{1})),
        n,
        depth,
        tq,
        hst,
        hkind,
        hname,
        pc,
        defuns,
        ldefuns,
        top_ord,
        refs,
        mst
      );
    } else if (c == int64_t{59}) {
      const auto nl = al_bytes_find_byte(s, al_fx_add(i, int64_t{1}), int64_t{10});
      const auto ni = al_if((nl < int64_t{0}), [&]() { return n; }, [&]() { return al_fx_add(nl, int64_t{1}); });
      return xal_scan_loop(
        s,
        ni,
        n,
        depth,
        tq,
        hst,
        hkind,
        hname,
        pc,
        defuns,
        ldefuns,
        top_ord,
        refs,
        mst
      );
    } else if (c == int64_t{34}) {
      return xal_scan_string(
        s,
        i,
        n,
        depth,
        hst,
        hkind,
        hname,
        pc,
        defuns,
        ldefuns,
        top_ord,
        refs,
        mst,
        bdepth
      );
    } else if ((c == int64_t{39}) || (c == int64_t{96}) || (c == int64_t{44})) {
      return xal_scan_quote(
        s,
        i,
        n,
        depth,
        hst,
        hkind,
        hname,
        pc,
        defuns,
        ldefuns,
        top_ord,
        refs,
        mst,
        bdepth,
        c,
        al_truthy(in_mod)
      );
    } else if ((c == int64_t{35}) &&
      (al_fx_add(i, int64_t{1}) < n) &&
      (al_at(s, al_fx_add(i, int64_t{1})) == int64_t{40})) {
      return xal_scan_vector(
        s,
        i,
        n,
        depth,
        hst,
        hkind,
        hname,
        pc,
        defuns,
        ldefuns,
        top_ord,
        refs,
        mst,
        bdepth
      );
    } else if (c == int64_t{40}) {
      return xal_scan_open(
        s,
        i,
        n,
        depth,
        tq,
        hst,
        hkind,
        hname,
        pc,
        defuns,
        ldefuns,
        top_ord,
        refs,
        mst,
        bdepth
      );
    } else if (c == int64_t{41}) {
      return xal_scan_close(
        s,
        i,
        n,
        depth,
        hst,
        hkind,
        hname,
        pc,
        defuns,
        ldefuns,
        top_ord,
        refs,
        mst,
        bdepth,
        al_truthy(in_mod),
        cur_mod
      );
    } else {
      return xal_scan_atom(
        s,
        i,
        n,
        depth,
        hst,
        hkind,
        hname,
        pc,
        defuns,
        ldefuns,
        top_ord,
        refs,
        mst,
        bdepth,
        al_truthy(in_mod),
        c
      );
    }
  }
}

/// Return the byte offset immediately after an optional Unix `#!` shebang line at offset 0 (0 if absent).
[[nodiscard]] int64_t xal_skip_shebang(std::string s, int64_t n) {
  if ((n >= int64_t{2}) && (al_at_c<0>(s) == int64_t{35}) && (al_at_c<1>(s) == int64_t{33})) {
    const auto nl = al_bytes_find_byte(s, int64_t{2}, int64_t{10});
    if (nl < int64_t{0}) {
      return n;
    } else {
      return al_fx_add(nl, int64_t{1});
    }
  } else {
    return int64_t{0};
  }
}

/// Run the single-pass signature scanner over a source string to produce module/signature metadata.
[[nodiscard]] std::vector<AlVal> xal_scan_sigs(std::string src) {
  const auto n = al_len(src);
  return xal_scan_loop(
    src,
    xal_skip_shebang(src, n),
    n,
    int64_t{0},
    false,
    int64_t{0},
    int64_t{0},
    "",
    int64_t{0},
    AlMap{},
    AlMap{},
    {},
    AlMap{},
    std::vector<AlVal>{
      "",
      AlMap{},
      nullptr,
      AlMap{},
      AlMap{},
      AlMap{},
      nullptr,
      int64_t{0},
      int64_t{0},
      AlMap{},
      int64_t{0},
      AlMap{},
      AlMap{},
      AlMap{},
      int64_t{0},
      AlMap{},
    }
  );
}

/// Pack ordered (name . arity) public definitions into binary [u32 slen, name, u32 arity] records.
[[nodiscard]] std::string xal_pack_top_ord_loop(std::vector<XalStrintpair> xs, XalStrlist acc) {
  if (al_list_empty(xs)) {
    if (al_is_null(acc)) {
      return "";
    } else {
      return al_bytes_concat(al_reverse(acc));
    }
  } else {
    const auto p = al_head(xs);
    const auto nm = al_head(p);
    const auto ar = al_tail(p);
    return xal_pack_top_ord_loop(
      al_tail(xs),
      al_cons(al_bytes_u32(ar), al_cons(nm, al_cons(al_bytes_u32(al_len(nm)), acc)))
    );
  }
}

/// Pack candidate external symbol references (excluding locally defined functions) for dependency resolution.
[[nodiscard]] std::string xal_pack_ext_cands_loop(XalStrlist keys, XalIntmap defuns, XalIntmap ldefuns, XalStrset mod_raw, XalStrset top_refs, XalStrlist acc) {
  if (al_is_null(keys)) {
    if (al_is_null(acc)) {
      return "";
    } else {
      return al_bytes_concat(al_reverse(acc));
    }
  } else {
    const auto k = al_head(keys);
    if (al_has(defuns, k) ||
      al_has(ldefuns, k) ||
      (al_has(mod_raw, k) && (!(al_has(top_refs, k))))) {
      return xal_pack_ext_cands_loop(al_tail(keys), defuns, ldefuns, mod_raw, top_refs, acc);
    } else {
      return xal_pack_ext_cands_loop(
        al_tail(keys),
        defuns,
        ldefuns,
        mod_raw,
        top_refs,
        al_cons(k, al_cons(al_bytes_u32(al_len(k)), acc))
      );
    }
  }
}

/// Pack referenced symbols pruned by local defuns/module-locals so XIF meta lookup still sees sibling type names.
[[nodiscard]] std::string xal_pack_pruned_refs_loop(XalStrlist keys, XalIntmap defuns, XalIntmap ldefuns, XalStrset mod_raw, XalStrset top_refs, XalStrlist acc) {
  if (al_is_null(keys)) {
    if (al_is_null(acc)) {
      return "";
    } else {
      return al_bytes_concat(al_reverse(acc));
    }
  } else {
    const auto k = al_head(keys);
    if (al_has(defuns, k) ||
      al_has(ldefuns, k) ||
      (al_has(mod_raw, k) && (!(al_has(top_refs, k))))) {
      return xal_pack_pruned_refs_loop(
        al_tail(keys),
        defuns,
        ldefuns,
        mod_raw,
        top_refs,
        al_cons(k, al_cons(al_bytes_u32(al_len(k)), acc))
      );
    } else {
      return xal_pack_pruned_refs_loop(al_tail(keys), defuns, ldefuns, mod_raw, top_refs, acc);
    }
  }
}

/// Pack external module import names (excluding inline-defined modules) into binary records.
[[nodiscard]] std::string xal_pack_imports_loop(XalStrlist keys, XalStrset self_mods, XalStrlist acc) {
  if (al_is_null(keys)) {
    if (al_is_null(acc)) {
      return "";
    } else {
      return al_bytes_concat(al_reverse(acc));
    }
  } else {
    const auto k = al_head(keys);
    if (al_has(self_mods, k)) {
      return xal_pack_imports_loop(al_tail(keys), self_mods, acc);
    } else {
      return xal_pack_imports_loop(
        al_tail(keys),
        self_mods,
        al_cons(k, al_cons(al_bytes_u32(al_len(k)), acc))
      );
    }
  }
}

/// Compact cached signature summary vec (12 slots: top-ord, ext-cands, imports, decls-h16, uniq-bin, cap-bin, pruned-refs, bor-bin):
/// 0:size 1:mtime 2:sig-entry-hash 3:has-std-parse 4:top-ord-bin 5:ext-cands-bin 6:imports-bin 7:decls-h16 8:uniq-bin 9:cap-bin 10:pruned-refs-bin
/// 11:bor-bin (Wave-T18 exported `&` borrow masks)
/// Scanner-semantics version mixed into XSG8 entry hashes and XPL2 plan keys; bump whenever xal-scan-sigs changes.
[[nodiscard]] std::string xal_sig_scanner_ver() {
  return "xsg8-scan-v10";
}

/// Mix the active signature scanner version with a source file's SHA-256 so scanner upgrades invalidate stale _sigs_v8.bin entries.
[[nodiscard]] std::string xal_sig_entry_hash(std::string src_hash16) {
  return xal_hash16_multi(al_list(xal_sig_scanner_ver(), src_hash16));
}

/// Scan a source file inside a temporary arena and pack its 12-slot XSG8 cached signature summary vector.
[[nodiscard]] std::vector<AlVal> xal_scan_summary(std::string src, AlVal sz, AlVal mt, std::string hash16) {
  // with-arena
  const auto sig = xal_scan_sigs(src);
  const auto defuns = al_at_c<0>(sig);
  const auto ldefuns = al_at_c<1>(sig);
  const auto top_ord = al_at_c<2>(sig);
  const auto refs = al_at_c<3>(sig);
  const auto imports = al_at_c<4>(sig);
  const auto self_mods = al_at_c<5>(sig);
  const auto mod_raw = al_at_c<6>(sig);
  const auto dbin = al_at_c<7>(sig);
  const auto ubin = xal_pack_u64_map(al_at_c<8>(sig));
  const auto cbin_caps = xal_pack_u64_map(al_at_c<9>(sig));
  const auto has_std = (al_has(defuns, "xa-std-parse-lisp") || al_has(ldefuns, "xa-std-parse-lisp"));
  const auto tbin = xal_pack_top_ord_loop(top_ord, nullptr);
  const auto ref_keys = xal_sort_str_list(al_map_keys(refs));
  const auto cbin = xal_pack_ext_cands_loop(ref_keys, defuns, ldefuns, mod_raw, al_at_c<10>(sig), nullptr);
  const auto pbin = xal_pack_pruned_refs_loop(ref_keys, defuns, ldefuns, mod_raw, al_at_c<10>(sig), nullptr);
  const auto ibin = xal_pack_imports_loop(xal_sort_str_list(al_map_keys(imports)), self_mods, nullptr);
  return std::vector<AlVal>{
    sz,
    mt,
    xal_sig_entry_hash(hash16),
    has_std,
    tbin,
    cbin,
    ibin,
    dbin,
    ubin,
    cbin_caps,
    pbin,
    xal_pack_u64_map(al_at_c<11>(sig)),
  };
}

/// Binary Sig Cache (_sigs_v8.bin, magic "XSG8": zero-decode-loop O(1) entry slicing!)
/// Serialize sorted signature cache map entries into the XSG8 binary blob.
[[nodiscard]] std::string xal_enc_sig_entries(XalStrlist keys, XalVecmap cmap, XalStrlist acc) {
  if (al_is_null(keys)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto p = al_head(keys);
    const auto ent = al_get(cmap, p);
    const auto sz = al_at_c<0>(ent);
    const auto mt = al_at_c<1>(ent);
    const auto h16 = al_at_c<2>(ent);
    const auto hstd = (al_truthy(al_at_c<3>(ent)) ? int64_t{1} : int64_t{0});
    const auto tbin = al_at_c<4>(ent);
    const auto cbin = al_at_c<5>(ent);
    const auto ibin = al_at_c<6>(ent);
    const auto dbin = al_at_c<7>(ent);
    const auto ubin = al_at_c<8>(ent);
    const auto cpbin = al_at_c<9>(ent);
    const auto pbin = al_at_c<10>(ent);
    const auto bbin = xal_t18c_sum_bor(ent);
    const auto a1 = al_cons(p, al_cons(al_bytes_u32(al_len(p)), acc));
    [[maybe_unused]] const auto _x_th_1 = al_cons(al_bytes_u32(hstd), al_cons(h16, al_cons(al_bytes_u64(mt), al_cons(al_bytes_u64(sz), a1))));
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_bytes_u32(al_len(tbin)), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(tbin, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_bytes_u32(al_len(cbin)), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(cbin, _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_bytes_u32(al_len(ibin)), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(ibin, _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_bytes_u32(al_len(dbin)), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(dbin, _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(al_bytes_u32(al_len(ubin)), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(ubin, _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(al_bytes_u32(al_len(cpbin)), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(cpbin, _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(al_bytes_u32(al_len(pbin)), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(pbin, _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = al_cons(al_bytes_u32(al_len(bbin)), _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = al_cons(bbin, _x_th_16);
    return xal_enc_sig_entries(al_tail(keys), cmap, _x_th_17);
  }
}

/// Atomically write and HMAC-sign the _sigs_v8.bin (XSG8) signature cache file.
// effects: (!io !fs)
[[nodiscard]] bool xal_save_sig_cache(std::string key, std::string cache_path, XalVecmap cmap) {
  const auto keys = xal_sort_str_list(al_map_keys(cmap));
  const auto hdr = al_list(al_bytes_u32(xal_list_len(keys)), "XSG8");
  const auto blob = xal_enc_sig_entries(keys, cmap, hdr);
  return al_truthy(xal_atomic_write_auth(key, blob, cache_path, int64_t{420}, "sigs"));
}

/// Decode XSG8 binary signature cache entries into a path->summary-vector map with strict bounds checking.
[[nodiscard]] XalUniqvecmap xal_dec_sig_entries(std::string buf, int64_t pos, int64_t n, int64_t rem, XalUniqvecmap cmap) {
  if (rem <= int64_t{0}) {
    if (pos == n) {
      return cmap;
    } else {
      throw std::runtime_error(al_str("Trailing bytes in XSG8 sig cache"));
    }
  } else if (pos >= n) {
    throw std::runtime_error(al_str("Truncated XSG8 sig cache"));
  } else {
    const auto [p, p1] = xal_read_str_at(buf, pos);
    const auto sz = xal_read_u64_at(buf, p1);
    const auto mt = xal_read_u64_at(buf, al_fx_add(p1, int64_t{8}));
    const auto h16 = xal_read_slice_at(buf, al_fx_add(p1, int64_t{16}), int64_t{64}, "XSG8 hash16");
    const auto hstd = (!(xal_read_u32_at(buf, al_fx_add(p1, int64_t{80})) == int64_t{0}));
    const auto tl = xal_read_u32_at(buf, al_fx_add(p1, int64_t{84}));
    const auto t0 = al_fx_add(p1, int64_t{88});
    const auto tbin = xal_read_slice_at(buf, t0, tl, "XSG8 top-ord");
    const auto t1 = al_fx_add(t0, tl);
    const auto cl = xal_read_u32_at(buf, t1);
    const auto c0 = al_fx_add(t1, int64_t{4});
    const auto cbin = xal_read_slice_at(buf, c0, cl, "XSG8 ext-cands");
    const auto c1 = al_fx_add(c0, cl);
    const auto il = xal_read_u32_at(buf, c1);
    const auto i0 = al_fx_add(c1, int64_t{4});
    const auto ibin = xal_read_slice_at(buf, i0, il, "XSG8 imports");
    const auto i1 = al_fx_add(i0, il);
    const auto dl = xal_read_u32_at(buf, i1);
    const auto d0 = al_fx_add(i1, int64_t{4});
    const auto dbin = xal_read_slice_at(buf, d0, dl, "XSG8 decls");
    const auto d1 = al_fx_add(d0, dl);
    const auto ul = xal_read_u32_at(buf, d1);
    const auto u0 = al_fx_add(d1, int64_t{4});
    const auto ubin = xal_read_slice_at(buf, u0, ul, "XSG8 uniqs");
    const auto u1 = al_fx_add(u0, ul);
    const auto cpl = xal_read_u32_at(buf, u1);
    const auto cp0 = al_fx_add(u1, int64_t{4});
    const auto cpbin = xal_read_slice_at(buf, cp0, cpl, "XSG8 caps");
    const auto cp1 = al_fx_add(cp0, cpl);
    const auto pl = xal_read_u32_at(buf, cp1);
    const auto p0 = al_fx_add(cp1, int64_t{4});
    const auto pbin = xal_read_slice_at(buf, p0, pl, "XSG8 pruned-refs");
    const auto p2 = al_fx_add(p0, pl);
    const auto bl = xal_read_u32_at(buf, p2);
    const auto b0 = al_fx_add(p2, int64_t{4});
    const auto bbin = xal_read_slice_at(buf, b0, bl, "XSG8 borrows");
    const auto b1 = al_fx_add(b0, bl);
    return xal_dec_sig_entries(
      buf,
      b1,
      n,
      al_fx_sub(rem, int64_t{1}),
      al_put(cmap, p, std::vector<AlVal>{sz, mt, h16, hstd, tbin, cbin, ibin, dbin, ubin, cpbin, pbin, bbin})
    );
  }
}

/// Authenticate via HMAC-SHA256 and decode the XSG8 signature cache, returning an empty map on miss.
// effects: (!fs-ro !try)
[[nodiscard]] XalVecmap xal_load_sig_cache(std::string key, std::string cache_path) {
  const auto buf = xal_read_authentic(key, cache_path);
  if (al_is_null(buf)) {
    return AlMap{};
  } else if (al_len(buf) < int64_t{8}) {
    throw std::runtime_error(al_str("Truncated XSG8 sig cache header"));
  } else if (!(al_string_eq_at(buf, int64_t{0}, "XSG8"))) {
    throw std::runtime_error(al_str("Invalid XSG8 sig cache header"));
  } else {
    const auto cnt = xal_read_u32_at(buf, int64_t{4});
    if ((cnt < int64_t{0}) || (cnt > int64_t{1000000})) {
      throw std::runtime_error(al_str("Invalid XSG8 sig cache entry count"));
    } else {
      const auto r = al_try([=]() -> AlVal {
        return xal_dec_sig_entries(buf, int64_t{8}, al_len(buf), cnt, AlMap{});
      });
      if (al_eq(al_at_c<0>(r), al_sym("ok"))) {
        return al_at_c<1>(r);
      } else {
        return AlMap{};
      }
    }
  }
}

/// Format externs alist
/// Format extern signature alist entries (arity plus optional uniqueness and capability masks) as safely quoted S-expression strings.
[[nodiscard]] XalStrlist xal_fmt_extern_items(std::vector<XalStranypair> xs, XalStrlist acc) {
  if (al_list_empty(xs)) {
    return al_reverse(acc);
  } else {
    const auto e = al_head(xs);
    const auto nm = al_format_sexp(al_head(e));
    const auto v = al_tail(e);
    const auto item = [&]() -> AlVal {
      if (al_is_pair(v)) {
        const auto ar = al_head(v);
        const auto rest = al_tail(v);
        if (al_is_pair(rest) && al_is_pair(al_tail(rest))) {
          return al_bytes_concat(al_list(
            "(",
            nm,
            " ",
            al_str(ar),
            " ",
            al_str(al_head(rest)),
            " ",
            al_str(al_head(al_tail(rest))),
            " . ",
            al_str(al_tail(al_tail(rest))),
            ")"
          ));
        } else if (al_is_pair(rest)) {
          return al_bytes_concat(al_list(
            "(",
            nm,
            " ",
            al_str(ar),
            " ",
            al_str(al_head(rest)),
            " . ",
            al_str(al_tail(rest)),
            ")"
          ));
        } else {
          return al_bytes_concat(al_list("(", nm, " ", al_str(ar), " . ", al_str(rest), ")"));
        }
      } else {
        return al_bytes_concat(al_list("(", nm, " . ", al_str(v), ")"));
      }
    }();
    return xal_fmt_extern_items(al_tail(xs), al_cons(item, acc));
  }
}

/// Render the externs signature list written to temporary compiler externs files.
[[nodiscard]] std::string xal_format_externs(std::vector<XalStranypair> externs) {
  if (al_list_empty(externs)) {
    return "()\n";
  } else {
    return al_bytes_concat(al_list("(", al_string_join(xal_fmt_extern_items(externs, nullptr), " "), ")\n"));
  }
}

/// Parse non-comment manifest lines, resolving each entry relative to CWD or the manifest directory.
// effects: (!fs-ro !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xal_read_manifest_loop(std::string text, int64_t pos, int64_t n, std::string man_dir, XalStrlist acc) {
  if (pos >= n) {
    return std::make_tuple(al_reverse(acc), nullptr);
  } else {
    const auto nl = al_bytes_find_byte(text, pos, int64_t{10});
    const auto raw_end = al_if((nl < int64_t{0}), [&]() { return n; }, [&]() { return nl; });
    const auto nxt = al_if((nl < int64_t{0}), [&]() { return n; }, [&]() { return al_fx_add(nl, int64_t{1}); });
    const auto l0 = xal_skip_ws_l(text, pos, raw_end);
    const auto l1 = xal_trim_ws_r(text, l0, raw_end);
    if ((l0 >= l1) || (al_at(text, l0) == int64_t{35})) {
      return xal_read_manifest_loop(text, nxt, n, man_dir, acc);
    } else {
      const auto line = al_sub(text, l0, l1);
      if (al_truthy(xal_reg_stat_p(xal_stat_quiet(line)))) {
        return xal_read_manifest_loop(text, nxt, n, man_dir, al_cons(line, acc));
      } else {
        const auto rel = xal_path_join(man_dir, line);
        if (al_truthy(xal_reg_stat_p(xal_stat_quiet(rel)))) {
          return xal_read_manifest_loop(text, nxt, n, man_dir, al_cons(rel, acc));
        } else {
          return std::make_tuple(nullptr, al_cat("Manifest entry not found or not a regular file: ", line));
        }
      }
    }
  }
}

/// Cross-file duplicate top-level definitions (`def`/`defun`/`def-`/`defun-local` directly at file level; forms inside
/// `module` are namespaced and never collide) are a compile error in every build mode. Repeats inside one file keep
/// their historical meaning (the later definition wins). Unparsable files are left to the compiler to diagnose.
/// The linker gives each file its own scope for `def-`/`defun-local` helpers (a private helper may shadow a public name of
/// another file inside its own unit), so only two PUBLIC definitions of one name in different files are an error here
/// (the whole-program CLI path rejects private collisions too, since it has one flat scope).
/// Extract (name . is-public) from a top-level def/defun/def-/defun-local form (plain or generic), or nil otherwise.
[[nodiscard]] AlVal xal_dup_def_name(auto f) {
  if (al_is_pair(f) &&
    al_is_pair(al_tail(f)) &&
    al_is_sym(al_head(f)) &&
    (al_equal(al_str(al_head(f)), "def") ||
      al_equal(al_str(al_head(f)), "defun") ||
      al_equal(al_str(al_head(f)), "def-") ||
      al_equal(al_str(al_head(f)), "defun-local"))) {
    const auto hdr = al_nth(int64_t{1}, f);
    const auto nm = [&]() -> AlVal {
      if (al_is_sym(hdr)) {
        return hdr;
      } else if (al_is_pair(hdr) && al_is_sym(al_head(hdr))) {
        return al_head(hdr);
      } else {
        return nullptr;
      }
    }();
    if (al_truthy(nm)) {
      return al_cons(al_str(nm), (al_equal(al_str(al_head(f)), "def") || al_equal(al_str(al_head(f)), "defun")));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Parse and check a list of manifest source files for cross-file duplicate definitions.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xal_dup_scan_files(XalStrlist paths, std::unordered_map<std::string, std::pair<std::string, AlVal>> seen, bool strict) {
  if (al_is_null(paths)) {
    return nullptr;
  } else {
    const auto src = xal_read_input(al_head(paths));
    if (al_is_null(src)) {
      return al_cat("Cannot read source during duplicate check: ", al_head(paths));
    } else {
      const auto pr = xal_dup_parse(src);
      const auto r = [&]() -> AlVal {
        if (al_truthy(al_head(pr))) {
          return xal_dup_merge_one(
            xal_dup_extract_defs(al_tail(pr), nullptr),
            al_head(paths),
            seen,
            strict
          );
        } else {
          return seen;
        }
      }();
      if (al_is_str(r)) {
        return r;
      } else {
        return xal_dup_scan_files(al_tail(paths), r, strict);
      }
    }
  }
}

/// Parse Alien source via pure try-parse-lisp for duplicate-definition checking, returning (nil . nil) on parse error.
[[nodiscard]] std::pair<bool, std::vector<AlVal>> xal_dup_parse(std::string src) {
  const auto r = al_try_parse_lisp(src);
  if (al_eq(al_at_c<0>(r), al_sym("ok"))) {
    return std::pair<bool, std::vector<AlVal>>{true, al_at_c<1>(r)};
  } else {
    return std::pair<bool, std::vector<AlVal>>{nullptr, nullptr};
  }
}

/// Extract `(name . is-pub)` top-level definition entries from parsed forms in source order.
[[nodiscard]] AlVal xal_dup_extract_defs(auto forms, auto acc) {
  if (al_is_null(forms)) {
    return al_reverse(acc);
  } else {
    const auto d = xal_dup_def_name(al_head(forms));
    return xal_dup_extract_defs(
      al_tail(forms),
      al_if(al_truthy(d), [&]() { return al_cons(d, acc); }, [&]() { return acc; })
    );
  }
}

/// Skip a double-quoted string returning the index after its closing quote, or -1 if unterminated.
[[nodiscard]] AlVal xal_dup_skip_str(auto s, auto i, auto n) {
  if (i >= n) {
    return int64_t{-1};
  } else {
    const auto c = al_at(s, i);
    if (c == int64_t{34}) {
      return al_fx_add(i, int64_t{1});
    } else if (c == int64_t{92}) {
      if (al_fx_add(i, int64_t{1}) >= n) {
        return int64_t{-1};
      } else {
        return xal_dup_skip_str(s, al_fx_add(i, int64_t{2}), n);
      }
    } else {
      return xal_dup_skip_str(s, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// Skip a '|...|' escaped symbol returning the index after its closing bar, or -1 if unterminated.
[[nodiscard]] AlVal xal_dup_skip_bar(auto s, auto i, auto n) {
  if (i >= n) {
    return int64_t{-1};
  } else {
    const auto c = al_at(s, i);
    if (c == int64_t{124}) {
      return al_fx_add(i, int64_t{1});
    } else if (c == int64_t{92}) {
      if (al_fx_add(i, int64_t{1}) >= n) {
        return int64_t{-1};
      } else {
        return xal_dup_skip_bar(s, al_fx_add(i, int64_t{2}), n);
      }
    } else {
      return xal_dup_skip_bar(s, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// Fast zero-AST depth-0 scanner extracting top-level `(def|defun|def-|defun-local name ...)` entries,
/// returning `(t . defs)` or `(nil . nil)` when rare escapes, `#(`, dotted pairs, dangling quotes, or syntax require full `parse-lisp` fallback.
[[nodiscard]] AlVal xal_dup_fast_loop(auto s, auto i, auto n, auto depth, auto st, auto is_pub, auto qp, auto acc) {
  if (i >= n) {
    if ((depth == int64_t{0}) && (!al_truthy(qp))) {
      return al_cons(true, al_reverse(acc));
    } else {
      return al_cons(nullptr, nullptr);
    }
  } else {
    const auto c = al_at(s, i);
    if ((c == int64_t{32}) || (c == int64_t{10}) || (c == int64_t{9}) || (c == int64_t{13})) {
      return xal_dup_fast_loop(
        s,
        al_bytes_skip_ws(s, al_fx_add(i, int64_t{1})),
        n,
        depth,
        st,
        is_pub,
        qp,
        acc
      );
    } else if (c < int64_t{32}) {
      return al_cons(nullptr, nullptr);
    } else if (c == int64_t{59}) {
      const auto nl = al_bytes_find_byte(s, al_fx_add(i, int64_t{1}), int64_t{10});
      return xal_dup_fast_loop(
        s,
        al_if((nl < int64_t{0}), [&]() { return n; }, [&]() { return al_fx_add(nl, int64_t{1}); }),
        n,
        depth,
        st,
        is_pub,
        qp,
        acc
      );
    } else if (c == int64_t{34}) {
      const auto ni = xal_dup_skip_str(s, al_fx_add(i, int64_t{1}), n);
      if (ni < int64_t{0}) {
        return al_cons(nullptr, nullptr);
      } else {
        return xal_dup_fast_loop(
          s,
          ni,
          n,
          depth,
          al_if(((st == int64_t{1}) || (st == int64_t{2})), [&]() { return int64_t{0}; }, [&]() { return st; }),
          al_if(((st == int64_t{1}) || (st == int64_t{2})), [&]() { return nullptr; }, [&]() { return is_pub; }),
          nullptr,
          acc
        );
      }
    } else if (c == int64_t{124}) {
      if ((st == int64_t{1}) || (st == int64_t{2})) {
        return al_cons(nullptr, nullptr);
      } else {
        const auto ni = xal_dup_skip_bar(s, al_fx_add(i, int64_t{1}), n);
        if (ni < int64_t{0}) {
          return al_cons(nullptr, nullptr);
        } else {
          return xal_dup_fast_loop(s, ni, n, depth, st, is_pub, nullptr, acc);
        }
      }
    } else if ((c == int64_t{39}) || (c == int64_t{96})) {
      if ((st == int64_t{1}) || (st == int64_t{2}) || (depth == int64_t{0})) {
        return al_cons(nullptr, nullptr);
      } else {
        return xal_dup_fast_loop(s, al_fx_add(i, int64_t{1}), n, depth, st, is_pub, true, acc);
      }
    } else if (c == int64_t{44}) {
      if ((st == int64_t{1}) || (st == int64_t{2}) || (depth == int64_t{0})) {
        return al_cons(nullptr, nullptr);
      } else {
        const auto ni = al_if(((al_fx_add(i, int64_t{1}) < n) && (al_at(s, al_fx_add(i, int64_t{1})) == int64_t{64})), [&]() { return al_fx_add(i, int64_t{2}); }, [&]() { return al_fx_add(i, int64_t{1}); });
        return xal_dup_fast_loop(s, ni, n, depth, st, is_pub, true, acc);
      }
    } else if ((c == int64_t{35}) &&
      (al_fx_add(i, int64_t{1}) < n) &&
      (al_at(s, al_fx_add(i, int64_t{1})) == int64_t{40})) {
      return al_cons(nullptr, nullptr);
    } else if (c == int64_t{40}) {
      if (depth == int64_t{0}) {
        return xal_dup_fast_loop(
          s,
          al_fx_add(i, int64_t{1}),
          n,
          int64_t{1},
          int64_t{1},
          nullptr,
          nullptr,
          acc
        );
      } else if (st == int64_t{2}) {
        return al_cons(nullptr, nullptr);
      } else {
        return xal_dup_fast_loop(
          s,
          al_fx_add(i, int64_t{1}),
          n,
          al_fx_add(depth, int64_t{1}),
          int64_t{0},
          nullptr,
          nullptr,
          acc
        );
      }
    } else if (c == int64_t{41}) {
      if ((depth <= int64_t{0}) || al_truthy(qp)) {
        return al_cons(nullptr, nullptr);
      } else {
        return xal_dup_fast_loop(
          s,
          al_fx_add(i, int64_t{1}),
          n,
          al_fx_sub(depth, int64_t{1}),
          int64_t{0},
          nullptr,
          nullptr,
          acc
        );
      }
    } else {
      const auto e = al_bytes_scan_atom(s, al_fx_add(i, int64_t{1}));
      if ((al_fx_sub(e, i) == int64_t{1}) && (c == int64_t{46})) {
        return al_cons(nullptr, nullptr);
      } else if (st == int64_t{1}) {
        const auto tok = al_string_downcase(al_sub(s, i, e));
        if (al_equal(tok, "def") || al_equal(tok, "defun")) {
          return xal_dup_fast_loop(s, e, n, depth, int64_t{2}, true, nullptr, acc);
        } else if (al_equal(tok, "def-") || al_equal(tok, "defun-local")) {
          return xal_dup_fast_loop(s, e, n, depth, int64_t{2}, nullptr, nullptr, acc);
        } else {
          return xal_dup_fast_loop(s, e, n, depth, int64_t{0}, nullptr, nullptr, acc);
        }
      } else if (st == int64_t{2}) {
        const auto nm = al_string_downcase(al_sub(s, i, e));
        if ((al_len(nm) == int64_t{0}) ||
          (c == int64_t{35}) ||
          al_equal(nm, ".") ||
          al_equal(nm, "nil") ||
          ((c >= int64_t{48}) && (c <= int64_t{57})) ||
          (((c == int64_t{45}) || (c == int64_t{43})) &&
            (al_len(nm) > int64_t{1}) &&
            ((al_at(s, al_fx_add(i, int64_t{1})) == int64_t{46}) ||
              ((al_at(s, al_fx_add(i, int64_t{1})) >= int64_t{48}) &&
                (al_at(s, al_fx_add(i, int64_t{1})) <= int64_t{57}))))) {
          return al_cons(nullptr, nullptr);
        } else {
          return xal_dup_fast_loop(
            s,
            e,
            n,
            depth,
            int64_t{0},
            nullptr,
            nullptr,
            al_cons(al_cons(nm, is_pub), acc)
          );
        }
      } else {
        return xal_dup_fast_loop(s, e, n, depth, int64_t{0}, nullptr, nullptr, acc);
      }
    }
  }
}

/// Extract top-level def entries using the zero-AST fast scanner, falling back to full `parse-lisp` on rare syntax.
// effects: !try
[[nodiscard]] AlVal xal_dup_defs_for_src(auto src) {
  const auto n = al_len(src);
  const auto start = xal_skip_shebang(al_narrow<std::string>(src), n);
  const auto fr = xal_dup_fast_loop(src, start, n, int64_t{0}, int64_t{0}, nullptr, nullptr, nullptr);
  if (al_truthy(al_head(fr))) {
    return al_tail(fr);
  } else {
    const auto pr = xal_dup_parse(al_narrow<std::string>(src));
    if (al_truthy(al_head(pr))) {
      return xal_dup_extract_defs(al_tail(pr), nullptr);
    } else {
      return nullptr;
    }
  }
}

/// Actor worker scanning manifest source files in parallel to extract top-level definition lists (catching I/O errors cleanly).
// effects: (!fs-ro !actors !try)
[[nodiscard]] AlVal xal_dup_worker_loop(auto parent) {
  const auto cont = [&]() -> AlVal {
    const auto xar_msg = al_recv(); // recv-match
    if (al_is_null(xar_msg)) {
      return nullptr;
    }
    const auto job = xar_msg;
    const auto src = xal_read_input(al_tail(job));
    if (al_is_null(src)) {
      (void)(al_send(parent, std::vector<AlVal>{
        al_sym("err"),
        al_self(),
        al_head(job),
        al_cat("Cannot read ", al_tail(job)),
      }));
    } else {
      (void)(al_send(parent, std::vector<AlVal>{al_sym("ok"), al_self(), al_head(job), xal_dup_defs_for_src(src)}));
    }
    return true;
  }();
  if (al_truthy(cont)) {
    return xal_dup_worker_loop(parent);
  } else {
    return nullptr;
  }
}

/// Spawn n actor workers for parallel duplicate-definition parsing.
// effects: (!fs-ro !actors !try)
[[nodiscard]] AlVal xal_spawn_dup_workers(auto parent, auto n, auto acc) {
  if (n <= int64_t{0}) {
    return acc;
  } else {
    return xal_spawn_dup_workers(
      parent,
      al_fx_sub(n, int64_t{1}),
      al_cons(al_spawn(xal_dup_worker_loop, al_list(parent)), acc)
    );
  }
}

/// Coordinator loop feeding indexed file paths to duplicate-scan workers, draining cleanly on worker errors.
// effects: !actors
[[nodiscard]] std::tuple<AlVal, AlVal> xal_dup_pool_loop(auto rem_jobs, auto pending, auto res_map, auto first_err) {
  if (pending <= int64_t{0}) {
    return std::make_tuple(res_map, first_err);
  } else {
    const auto msg = [&]() -> AlVal {
      const auto xar_msg = al_recv(); // recv-match
      if (al_is_vec(xar_msg) && (al_len(xar_msg) == int64_t{4}) && al_eq(al_at_c<0>(xar_msg), al_sym("ok")) && true && true && true) {
        const auto wpid = al_at_c<1>(xar_msg);
        const auto idx = al_at_c<2>(xar_msg);
        const auto defs = al_at_c<3>(xar_msg);
        return std::vector<AlVal>{al_sym("ok"), wpid, idx, defs};
      }
      if (al_is_vec(xar_msg) && (al_len(xar_msg) == int64_t{4}) && al_eq(al_at_c<0>(xar_msg), al_sym("err")) && true && true && true) {
        const auto wpid = al_at_c<1>(xar_msg);
        const auto idx = al_at_c<2>(xar_msg);
        const auto err = al_at_c<3>(xar_msg);
        return std::vector<AlVal>{al_sym("err"), wpid, idx, err};
      }
      return nullptr;
    }();
    const auto tag = al_at_c<0>(msg);
    const auto wpid = al_at_c<1>(msg);
    const auto idx = al_at_c<2>(msg);
    const auto val = al_at_c<3>(msg);
    const auto nerr = [&]() -> AlVal {
      if (al_is_null(first_err) && al_eq(tag, al_sym("err"))) {
        if (al_is_str(val)) {
          return val;
        } else {
          return al_format_sexp(val);
        }
      } else {
        return first_err;
      }
    }();
    const auto nmap = al_if(al_eq(tag, al_sym("ok")), [&]() { return al_put(res_map, idx, val); }, [&]() { return res_map; });
    if (al_is_null(rem_jobs) || (!al_is_null(nerr))) {
      (void)(al_send(wpid, nullptr));
      return xal_dup_pool_loop(nullptr, al_fx_sub(pending, int64_t{1}), nmap, nerr);
    } else {
      (void)(al_send(wpid, al_head(rem_jobs)));
      return xal_dup_pool_loop(al_tail(rem_jobs), pending, nmap, nerr);
    }
  }
}

/// Merge one file's extracted `(name . is-pub)` list into `seen`, returning an error string on collision. A source
/// definition taking the `__xat_` namespace the trait lowering owns is refused outright: it would stand in for an
/// impl helper or specialization another unit links against.
[[nodiscard]] AlVal xal_dup_merge_one(auto defs, auto path, auto seen, auto strict) {
  if (al_is_null(defs)) {
    return seen;
  } else {
    const auto d = al_head(defs);
    const auto nm = al_head(d);
    const auto prev = al_get(seen, nm);
    const auto pub_path = al_if(al_truthy(prev), [&]() { return al_tail(prev); }, [&]() { return nullptr; });
    if (al_string_find(al_string_downcase(nm), "__xat_", int64_t{0}) >= int64_t{0}) {
      return al_cat("Link error: forbidden internal compiler name ", al_string_downcase(nm), " in ", path, ": the __xat_ prefix is reserved for trait lowering");
    } else if (al_truthy(strict) && al_truthy(prev) && (!(al_equal(al_head(prev), path)))) {
      return al_cat("Duplicate definition of ", nm, " (in ", al_head(prev), " and ", path, ")");
    } else if (al_truthy(al_tail(d)) && al_truthy(pub_path) && (!(al_equal(pub_path, path)))) {
      return al_cat("Duplicate definition of ", nm, " (in ", pub_path, " and ", path, ")");
    } else {
      return xal_dup_merge_one(
        al_tail(defs),
        path,
        al_put(seen, nm, al_cons(al_if(al_truthy(prev), [&]() { return al_head(prev); }, [&]() { return path; }), al_if(al_truthy(al_tail(d)), [&]() { return al_or(pub_path, [&]() -> AlVal { return path; }); }, [&]() { return pub_path; }))),
        strict
      );
    }
  }
}

/// Merge per-file extracted definition lists in deterministic manifest order to detect cross-file duplicates.
[[nodiscard]] AlVal xal_dup_merge_all(auto paths, auto idx, auto res_map, auto seen, auto strict) {
  if (al_is_null(paths)) {
    return nullptr;
  } else {
    const auto r = xal_dup_merge_one(al_get(res_map, idx), al_head(paths), seen, strict);
    if (al_is_str(r)) {
      return r;
    } else {
      return xal_dup_merge_all(al_tail(paths), al_fx_add(idx, int64_t{1}), res_map, r, strict);
    }
  }
}

/// Check manifest source files for cross-file duplicate public definitions, reusing preloaded src-map and avoiding actor overhead on small manifests.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xal_dup_scan_srcs_seq(auto paths, auto idx, auto src_map, auto seen, auto strict) {
  if (al_is_null(paths)) {
    return nullptr;
  } else {
    const auto p = al_head(paths);
    const auto cached = al_if(al_truthy(src_map), [&]() { return al_get(src_map, idx); }, [&]() { return nullptr; });
    const auto src = al_or(cached, [&]() -> AlVal { return xal_read_input(p); });
    if (al_is_null(src)) {
      return al_cat("Cannot read source during duplicate check: ", p);
    } else {
      const auto r = xal_dup_merge_one(xal_dup_defs_for_src(src), p, seen, strict);
      if (al_is_str(r)) {
        return r;
      } else {
        return xal_dup_scan_srcs_seq(al_tail(paths), al_fx_add(idx, int64_t{1}), src_map, r, strict);
      }
    }
  }
}

/// Check manifest source files for cross-file duplicate public definitions, fast-pathing in-memory src-map sequentially.
// effects: (!fs-ro !actors !try)
[[nodiscard]] AlVal xal_manifest_dup_err_with_srcs(auto paths, auto workers, auto src_map) {
  if ((!al_is_null(src_map)) ||
    (workers <= int64_t{1}) ||
    al_is_null(paths) ||
    al_is_null(al_tail(paths))) {
    return xal_dup_scan_srcs_seq(paths, int64_t{0}, src_map, AlMap{}, nullptr);
  } else {
    return xal_manifest_dup_err_par(paths, workers);
  }
}

/// Check manifest source files for cross-file duplicate public definitions in parallel when workers > 1.
// effects: (!fs-ro !actors !try)
[[nodiscard]] AlVal xal_manifest_dup_err_par(auto paths, auto workers) {
  if ((workers <= int64_t{1}) || al_is_null(paths) || al_is_null(al_tail(paths))) {
    return xal_dup_scan_files(al_narrow<XalStrlist>(paths), {}, false);
  } else {
    const auto jobs = xal_mk_idx_path_jobs(paths, int64_t{0}, nullptr);
    const auto nw = xal_min2(workers, xal_list_len(jobs));
    const auto pids = xal_spawn_dup_workers(al_self(), nw, nullptr);
    const auto [rem, pend] = xal_dispatch_init(pids, jobs, int64_t{0});
    const auto [res_map, werr] = xal_dup_pool_loop(rem, pend, AlMap{}, nullptr);
    if (!al_is_null(werr)) {
      return al_cat("Cannot read source during duplicate check: ", werr);
    } else {
      return xal_dup_merge_all(paths, int64_t{0}, res_map, AlMap{}, nullptr);
    }
  }
}

/// Read and resolve all source file paths from a regular Alien manifest file.
// effects: (!fs-ro !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xal_read_manifest(std::string manifest_path) {
  const auto text = xal_read_regular(manifest_path);
  if (al_is_null(text)) {
    return std::make_tuple(nullptr, al_cat("Manifest file not found or unreadable: ", manifest_path));
  } else {
    return xal_read_manifest_loop(
      text,
      int64_t{0},
      al_len(text),
      xal_path_dirname(manifest_path),
      nullptr
    );
  }
}

/// Construct the 64-byte ELF64 ET_EXEC header for x86-64 (EM_X86_64) or AArch64 (EM_AARCH64).
[[nodiscard]] std::string xal_pack_ehdr_arch(int64_t entry_va, bool is_a64) {
  return al_bytes_concat(al_list(
    al_bytes_byte(int64_t{127}),
    "ELF",
    al_bytes_byte(int64_t{2}),
    al_bytes_byte(int64_t{1}),
    al_bytes_byte(int64_t{1}),
    al_bytes_byte(int64_t{0}),
    al_bytes_u64(int64_t{0}),
    al_bytes_u32((is_a64 ? int64_t{11993090} : int64_t{4063234})),
    al_bytes_u32(int64_t{1}),
    al_bytes_u64(entry_va),
    al_bytes_u64(int64_t{64}),
    al_bytes_u64(int64_t{0}),
    al_bytes_u32(int64_t{0}),
    al_bytes_u32(int64_t{3670080}),
    al_bytes_u32(int64_t{2}),
    al_bytes_u32(int64_t{0})
  ));
}

/// Construct a 56-byte PT_LOAD ELF64 program header with explicit alignment (4 KiB x86-64, 64 KiB AArch64).
[[nodiscard]] std::string xal_pack_phdr_align(int64_t flags, int64_t off, int64_t vaddr, int64_t filesz, int64_t memsz, int64_t palign) {
  return al_bytes_concat(al_list(
    al_bytes_u32(int64_t{1}),
    al_bytes_u32(flags),
    al_bytes_u64(off),
    al_bytes_u64(vaddr),
    al_bytes_u64(vaddr),
    al_bytes_u64(filesz),
    al_bytes_u64(memsz),
    al_bytes_u64(palign)
  ));
}

/// Register packed definitions into the symbol map, preserving wire order and offset diagnostics; a COMDAT template
/// instance keeps its first definition (`xal-check-dup-syms` already verified every duplicate agrees).
[[nodiscard]] std::vector<AlVal> xal_reg_defs_loop(std::string defs_bin, int64_t pos, int64_t n, int64_t base_va, int64_t sec_len, std::string obj_id, std::string kind, XalIntmap sym_va) {
  if (pos >= n) {
    return std::vector<AlVal>{sym_va, nullptr};
  } else if (al_fx_add(pos, int64_t{8}) > n) {
    throw std::runtime_error(al_str("Truncated or malformed binary u32"));
  } else {
    const auto def_off = al_bytes_u32_at(defs_bin, pos);
    const auto slen = al_bytes_u32_at(defs_bin, al_fx_add(pos, int64_t{4}));
    const auto s0 = al_fx_add(pos, int64_t{8});
    const auto s1 = al_fx_add(s0, slen);
    if ((s1 > n) || (slen > int64_t{268435456})) {
      throw std::runtime_error(al_str("Truncated or malformed binary def sym"));
    } else {
      const auto sym = al_sub(defs_bin, s0, s1);
      if (def_off > sec_len) {
        return std::vector<AlVal>{
          nullptr,
          al_bytes_concat(al_list(
            "Object ",
            obj_id,
            ": ",
            kind,
            " ",
            sym,
            " offset ",
            al_str(def_off),
            " out of range"
          )),
        };
      } else {
        return xal_reg_defs_loop(
          defs_bin,
          s1,
          n,
          base_va,
          sec_len,
          obj_id,
          kind,
          al_if((al_truthy(xal_comdat_sym_p(sym)) && al_has(sym_va, sym)), [&]() { return sym_va; }, [&]() { return al_put(sym_va, sym, al_fx_add(base_va, def_off)); })
        );
      }
    }
  }
}

/// Register a section's packed global definitions into the global symbol-to-VA map.
[[nodiscard]] std::tuple<AlVal, AlVal> xal_reg_defs(std::string defs_bin, int64_t base_va, int64_t sec_len, std::vector<AlVal> meta, XalIntmap sym_va) {
  const auto r = xal_reg_defs_loop(
    defs_bin,
    int64_t{0},
    al_len(defs_bin),
    base_va,
    sec_len,
    al_at_c<0>(meta),
    al_at_c<1>(meta),
    sym_va
  );
  return std::make_tuple(al_at_c<0>(r), al_at_c<1>(r));
}

/// Index objects as (idx . obj)
template <typename A = AlVal>
[[nodiscard]] std::vector<std::pair<int64_t, A>> xal_idx_list(std::vector<A> xs, int64_t idx, std::vector<std::pair<int64_t, A>> acc) {
  if (al_list_empty(xs)) {
    return al_reverse(acc);
  } else {
    return xal_idx_list(
      al_tail(xs),
      al_fx_add(idx, int64_t{1}),
      al_cons(al_cons(idx, al_head(xs)), acc)
    );
  }
}

/// Detect and validate homogeneous target architecture across input objects
[[nodiscard]] std::tuple<AlVal, AlVal> xal_detect_arch_loop(XalVeclist objs, bool seen_x64, bool seen_a64) {
  if (al_is_null(objs)) {
    if (seen_x64 && seen_a64) {
      return std::make_tuple(nullptr, "Cannot link mixed x86-64 and aarch64 objects");
    } else {
      return std::make_tuple(seen_a64, nullptr);
    }
  } else {
    const auto obj = al_head(objs);
    const auto a64 = al_vec_get_or(obj, int64_t{22}, nullptr);
    const auto nx64 = al_or(seen_x64, [&]() -> AlVal { return (!al_truthy(a64)); });
    const auto na64 = al_or(seen_a64, [&]() -> AlVal { return a64; });
    if (al_truthy(nx64) && al_truthy(na64)) {
      return std::make_tuple(nullptr, "Cannot link mixed x86-64 and aarch64 objects");
    } else {
      return xal_detect_arch_loop(al_tail(objs), al_truthy(nx64), al_truthy(na64));
    }
  }
}

/// Verify all input XaoObjects share one target architecture (x86-64 or aarch64), rejecting mixed links.
[[nodiscard]] AlVal xal_detect_arch(XalVeclist objs) {
  return xal_detect_arch_loop(objs, false, false);
}

/// Collect matching `xa_top_<suffix>` symbols present in `sym-va` for each `xa_init_<suffix>` entry in object order.
[[nodiscard]] AlVal xal_collect_top_syms(auto init_syms, auto sym_va, auto acc) {
  if (al_is_null(init_syms)) {
    return al_reverse(acc);
  } else {
    const auto isym = al_head(init_syms);
    const auto n = al_len(isym);
    if ((n >= int64_t{8}) && al_string_eq_at(isym, int64_t{0}, "xa_init_")) {
      const auto tsym = al_cat("xa_top_", al_sub(isym, int64_t{8}, n));
      return xal_collect_top_syms(
        al_tail(init_syms),
        sym_va,
        al_if(al_truthy(al_get(sym_va, tsym)), [&]() { return al_cons(tsym, acc); }, [&]() { return acc; })
      );
    } else {
      return xal_collect_top_syms(al_tail(init_syms), sym_va, acc);
    }
  }
}

/// Pass 1a: Lay out .text & register global text_defs, recording per-idx text-off
[[nodiscard]] std::vector<AlVal> xal_p1_text(std::vector<XalIdxobjpair> iobjs, int64_t cur_off, XalIntmap sym_va, XalIdxintmap toffs_map, XalStrlist init_syms_rev, std::vector<XalIdxobjpair> rt_rev, std::vector<XalIdxobjpair> nonrt_rev, bool is_a64, auto ven_counts) {
  if (al_list_empty(iobjs)) {
    const auto pad = xal_align_pad(cur_off, (is_a64 ? int64_t{32} : int64_t{64}));
    const auto init_off = al_fx_add(cur_off, pad);
    const auto base_init_syms = al_reverse(init_syms_rev);
    const auto top_syms = xal_collect_top_syms(base_init_syms, sym_va, nullptr);
    const auto init_syms = [&]() -> AlVal {
      if (al_is_null(top_syms)) {
        return base_init_syms;
      } else if (al_truthy(al_get(sym_va, "rt_freeze_const_globals"))) {
        return al_append(base_init_syms, al_cons("rt_freeze_const_globals", top_syms));
      } else {
        return al_append(base_init_syms, top_syms);
      }
    }();
    const auto n_init = xal_list_len(init_syms);
    const auto sym_va2 = al_put(sym_va, "xa_init_program", al_fx_add(int64_t{4194304}, init_off));
    const auto init_end = al_if(is_a64, [&]() { return al_fx_add(init_off, al_fx_add(int64_t{28}, al_fx_mul(n_init, int64_t{4}))); }, [&]() { return al_fx_add(init_off, al_fx_add(int64_t{10}, al_fx_mul(n_init, int64_t{5}))); });
    const auto n_init_ven = al_if((is_a64 && al_truthy(ven_counts)), [&]() { return al_map_get_or(ven_counts, int64_t{-1}, int64_t{0}); }, [&]() { return int64_t{0}; });
    const auto codeend = al_fx_add(init_end, al_fx_mul(n_init_ven, int64_t{16}));
    if (is_a64 && (al_fx_sub(codeend, init_off) > int64_t{134217724})) {
      return std::vector<AlVal>{
        nullptr,
        nullptr,
        int64_t{0},
        int64_t{0},
        nullptr,
        nullptr,
        nullptr,
        "xa_init_program: AArch64 .text + veneers exceeds 134217724 bytes",
        int64_t{0},
      };
    } else {
      return std::vector<AlVal>{
        toffs_map,
        init_syms,
        init_off,
        init_end,
        sym_va2,
        al_reverse(rt_rev),
        al_reverse(nonrt_rev),
        nullptr,
        codeend,
      };
    }
  } else {
    const auto pair = al_head(iobjs);
    const auto idx = al_head(pair);
    const auto obj = al_tail(pair);
    const auto obj_id = al_at_c<0>(obj);
    const auto init_sym = al_at_c<1>(obj);
    const auto is_rt = al_at_c<2>(obj);
    const auto tlen = al_len(al_at_c<3>(obj));
    const auto tdefs = al_at_c<7>(obj);
    const auto n_ven = al_if((is_a64 && al_truthy(ven_counts)), [&]() { return al_map_get_or(ven_counts, idx, int64_t{0}); }, [&]() { return int64_t{0}; });
    const auto vbytes = al_fx_mul(n_ven, int64_t{16});
    if (is_a64 && (!((tlen & int64_t{3}) == int64_t{0}))) {
      return std::vector<AlVal>{
        nullptr,
        nullptr,
        int64_t{0},
        int64_t{0},
        nullptr,
        nullptr,
        nullptr,
        al_cat("Object ", obj_id, ": malformed AArch64 .text length (not a multiple of 4)"),
        int64_t{0},
      };
    } else if (is_a64 && (al_fx_add(tlen, vbytes) > int64_t{134217724})) {
      return std::vector<AlVal>{
        nullptr,
        nullptr,
        int64_t{0},
        int64_t{0},
        nullptr,
        nullptr,
        nullptr,
        al_cat("Object ", obj_id, ": AArch64 .text + veneers exceeds 134217724 bytes"),
        int64_t{0},
      };
    } else {
      const auto pad = xal_align_pad(cur_off, (is_a64 ? int64_t{32} : int64_t{64}));
      const auto obj_off = al_fx_add(cur_off, pad);
      const auto [sym_va2, err] = xal_reg_defs(
        tdefs,
        al_fx_add(int64_t{4194304}, obj_off),
        tlen,
        std::vector<AlVal>{obj_id, "TEXT_DEF"},
        sym_va
      );
      if (al_truthy(err)) {
        return std::vector<AlVal>{
          nullptr,
          nullptr,
          int64_t{0},
          int64_t{0},
          nullptr,
          nullptr,
          nullptr,
          err,
          int64_t{0},
        };
      } else {
        const auto n_inits = [&]() -> AlVal {
          if (al_truthy(init_sym) &&
            (!(al_equal(init_sym, ""))) &&
            (!(al_equal(init_sym, "NONE"))) &&
            (!(al_equal(init_sym, "_start")))) {
            return al_cons(init_sym, init_syms_rev);
          } else {
            return init_syms_rev;
          }
        }();
        const auto n_rt = al_if(al_truthy(is_rt), [&]() { return al_cons(pair, rt_rev); }, [&]() { return rt_rev; });
        const auto n_nrt = al_if(al_truthy(is_rt), [&]() { return nonrt_rev; }, [&]() { return al_cons(pair, nonrt_rev); });
        return xal_p1_text(
          al_tail(iobjs),
          al_fx_add(obj_off, al_fx_add(tlen, vbytes)),
          sym_va2,
          al_put(toffs_map, idx, obj_off),
          n_inits,
          n_rt,
          n_nrt,
          is_a64,
          ven_counts
        );
      }
    }
  }
}

/// Start Pass 1a .text layout after the 176-byte ELF64 header and two program headers (first object aligns up to 192 = 0x4000c0).
[[nodiscard]] std::vector<AlVal> xal_p1_text_start(std::vector<XalIdxobjpair> iobjs, bool is_a64, auto ven_counts) {
  return xal_p1_text(iobjs, int64_t{176}, AlMap{}, AlMap{}, nullptr, {}, {}, is_a64, ven_counts);
}

/// AArch64 per-object x16 veneer island planner (deduplicated by target VA per object)
/// Reserve a 16-byte deduplicated x16 branch veneer slot when an AArch64 branch target exceeds threshold distance.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xal_a64_add_veneer(int64_t tva, XalIdxintmap vmap, XalIntlist vlist_rev, int64_t next_voff) {
  if (al_truthy(al_get(vmap, tva))) {
    return std::make_tuple(vmap, vlist_rev, next_voff);
  } else {
    const auto vva = al_fx_add(int64_t{4194304}, next_voff);
    return std::make_tuple(al_put(vmap, tva, vva), al_cons(tva, vlist_rev), al_fx_add(next_voff, int64_t{16}));
  }
}

/// Test the inclusive veneer threshold in either direction without taking an absolute value.
[[nodiscard]] bool xal_a64_outside_thresh(int64_t delta, int64_t thresh) {
  return ((delta >= thresh) || (delta <= al_fx_sub(int64_t{0}, thresh)));
}

/// Pack the current text addresses for an object's external symbols. Zero means unresolved at layout time.
[[nodiscard]] std::string xal_a64_text_vas_loop(std::string bin, int64_t pos, int64_t n, XalIntmap sym_va, XalStrlist chunks) {
  if (pos >= n) {
    return al_bytes_concat(al_reverse(chunks));
  } else {
    const auto [sym, next] = xal_read_str_at(bin, pos);
    const auto va = al_get(sym_va, sym);
    return xal_a64_text_vas_loop(
      bin,
      next,
      n,
      sym_va,
      al_cons(al_bytes_u64(al_or(va, [&]() -> AlVal { return int64_t{0}; })), chunks)
    );
  }
}

/// Plan out-of-range CALL26/JUMP26 veneer slots using one packed text-address lookup per branch.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xal_a64_scan_obj_rels(std::string tr, int64_t pos, int64_t rlen, int64_t text_va, std::string text_vas, int64_t thresh, XalIdxintmap vmap, XalIntlist vlist_rev, int64_t next_voff) {
  if (pos >= rlen) {
    return std::make_tuple(vmap, vlist_rev, next_voff);
  } else {
    const auto raw_off = al_bytes_u32_at(tr, pos);
    if (raw_off < int64_t{1073741824}) {
      const auto tc = al_bytes_u32_at(tr, al_fx_add(pos, int64_t{4}));
      const auto tva = [&]() -> AlVal {
        if (tc >= int64_t{2684354560LL}) {
          return int64_t{0};
        } else if (tc >= int64_t{2147483648LL}) {
          return al_fx_add(text_va, (tc & int64_t{536870911}));
        } else if (tc < al_shr(al_len(text_vas), int64_t{3})) {
          return bytes_u64_at(text_vas, al_shl(tc, int64_t{3}));
        } else {
          throw std::runtime_error(al_str("Relocation symbol index out of bounds"));
        }
      }();
      const auto pc = al_fx_add(text_va, (raw_off & int64_t{536870911}));
      if ((!(tva == int64_t{0})) && xal_a64_outside_thresh(al_fx_sub(tva, pc), thresh)) {
        const auto [vm2, vl2, nv2] = xal_a64_add_veneer(tva, vmap, vlist_rev, next_voff);
        return xal_a64_scan_obj_rels(
          tr,
          al_fx_add(pos, int64_t{8}),
          rlen,
          text_va,
          text_vas,
          thresh,
          vm2,
          vl2,
          nv2
        );
      } else {
        return xal_a64_scan_obj_rels(
          tr,
          al_fx_add(pos, int64_t{8}),
          rlen,
          text_va,
          text_vas,
          thresh,
          vmap,
          vlist_rev,
          next_voff
        );
      }
    } else {
      return xal_a64_scan_obj_rels(
        tr,
        al_fx_add(pos, int64_t{8}),
        rlen,
        text_va,
        text_vas,
        thresh,
        vmap,
        vlist_rev,
        next_voff
      );
    }
  }
}

/// Compute per-object AArch64 veneer tables and slot counts across all linked objects.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xal_a64_scan_objs(std::vector<XalIdxobjpair> iobjs, XalIdxintmap toffs_map, XalIntmap sym_va, int64_t thresh, std::unordered_map<int64_t, XalIdxintmap> obj_vmaps, std::unordered_map<int64_t, XalIntlist> obj_vlists, XalIdxintmap ven_counts) {
  if (al_list_empty(iobjs)) {
    return std::make_tuple(obj_vmaps, obj_vlists, ven_counts);
  } else {
    const auto pair = al_head(iobjs);
    const auto idx = al_head(pair);
    const auto obj = al_tail(pair);
    const auto tr = al_at_c<11>(obj);
    const auto rlen = al_len(tr);
    if (rlen == int64_t{0}) {
      return xal_a64_scan_objs(
        al_tail(iobjs),
        toffs_map,
        sym_va,
        thresh,
        obj_vmaps,
        obj_vlists,
        ven_counts
      );
    } else {
      const auto rs = al_at_c<13>(obj);
      const auto text_vas = xal_a64_text_vas_loop(rs, int64_t{0}, al_len(rs), sym_va, nullptr);
      const auto obj_off = al_get(toffs_map, idx);
      const auto ven_start = al_fx_add(obj_off, al_len(al_at_c<3>(obj)));
      const auto [vm2, vl_rev, _nv2] = xal_a64_scan_obj_rels(
        tr,
        int64_t{0},
        rlen,
        al_fx_add(int64_t{4194304}, obj_off),
        text_vas,
        thresh,
        AlMap{},
        nullptr,
        ven_start
      );
      if (al_is_null(vl_rev)) {
        return xal_a64_scan_objs(
          al_tail(iobjs),
          toffs_map,
          sym_va,
          thresh,
          obj_vmaps,
          obj_vlists,
          ven_counts
        );
      } else {
        const auto vl = al_reverse(vl_rev);
        return xal_a64_scan_objs(
          al_tail(iobjs),
          toffs_map,
          sym_va,
          thresh,
          al_put(obj_vmaps, idx, vm2),
          al_put(obj_vlists, idx, vl),
          al_put(ven_counts, idx, xal_list_len(vl))
        );
      }
    }
  }
}

/// Scan synthesized xa_init_program AArch64 BL calls and reserve veneer slots for out-of-range init targets.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xal_a64_scan_inits(XalStrlist init_syms, int64_t cur_off, XalIntmap sym_va, int64_t thresh, XalIdxintmap vmap, XalIntlist vlist_rev, int64_t next_voff) {
  if (al_is_null(init_syms)) {
    return std::make_tuple(vmap, vlist_rev, next_voff);
  } else {
    const auto tva = al_get(sym_va, al_head(init_syms));
    const auto pc = al_fx_add(int64_t{4194304}, cur_off);
    if (al_truthy(tva) && xal_a64_outside_thresh(al_fx_sub(tva, pc), thresh)) {
      const auto [vm2, vl2, nv2] = xal_a64_add_veneer(tva, vmap, vlist_rev, next_voff);
      return xal_a64_scan_inits(
        al_tail(init_syms),
        al_fx_add(cur_off, int64_t{4}),
        sym_va,
        thresh,
        vm2,
        vl2,
        nv2
      );
    } else {
      return xal_a64_scan_inits(
        al_tail(init_syms),
        al_fx_add(cur_off, int64_t{4}),
        sym_va,
        thresh,
        vmap,
        vlist_rev,
        next_voff
      );
    }
  }
}

/// Plan all per-object and xa_init_program AArch64 veneers for the current .text layout iteration.
[[nodiscard]] std::vector<AlVal> xal_collect_a64_veneers(std::vector<XalIdxobjpair> iobjs, XalIdxintmap toffs_map, XalIntmap sym_va, int64_t init_off, XalStrlist init_syms, int64_t init_end, int64_t thresh) {
  const auto [obj_vmaps, obj_vlists, vc1] = xal_a64_scan_objs(iobjs, toffs_map, sym_va, thresh, {}, {}, AlMap{});
  const auto [init_vmap, init_vl_rev, codeend] = xal_a64_scan_inits(
    init_syms,
    al_fx_add(init_off, int64_t{16}),
    sym_va,
    thresh,
    AlMap{},
    nullptr,
    init_end
  );
  const auto init_vl = al_reverse(init_vl_rev);
  const auto vc2 = al_if(al_is_null(init_vl), [&]() { return vc1; }, [&]() { return al_put(vc1, int64_t{-1}, xal_list_len(init_vl)); });
  return std::vector<AlVal>{obj_vmaps, obj_vlists, init_vmap, init_vl, codeend, vc2};
}

/// Check whether two fixnum-keyed maps hold equal values for every listed key.
[[nodiscard]] bool xal_map_fx_keys_eq(XalIntlist ks, XalIdxintmap m1, XalIdxintmap m2) {
  if (al_is_null(ks)) {
    return true;
  } else {
    const auto k = al_head(ks);
    if (al_equal(al_get(m1, k), al_get(m2, k))) {
      return xal_map_fx_keys_eq(al_tail(ks), m1, m2);
    } else {
      return false;
    }
  }
}

/// Test structural equality of two per-object veneer-count maps for fixed-point convergence.
[[nodiscard]] bool xal_map_fx_eq(XalIdxintmap m1, XalIdxintmap m2) {
  return ((al_len(m1) == al_len(m2)) && xal_map_fx_keys_eq(al_map_keys(m1), m1, m2));
}

/// Iterate AArch64 .text layout and veneer planning (up to 64 rounds) until veneer counts reach a fixed point.
[[nodiscard]] std::vector<AlVal> xal_p1_layout_a64_loop(std::vector<XalIdxobjpair> iobjs, int64_t thresh, XalIdxintmap ven_counts, int64_t iter) {
  if (iter >= int64_t{64}) {
    return std::vector<AlVal>{
      nullptr,
      nullptr,
      int64_t{0},
      int64_t{0},
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      int64_t{0},
      "AArch64 veneer layout failed to converge",
    };
  } else {
    const auto r = xal_p1_text_start(iobjs, true, ven_counts);
    const auto err1 = al_at_c<7>(r);
    if (al_truthy(err1)) {
      return std::vector<AlVal>{
        nullptr,
        nullptr,
        int64_t{0},
        int64_t{0},
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        int64_t{0},
        err1,
      };
    } else {
      const auto toffs_map = al_at_c<0>(r);
      const auto init_syms = al_at_c<1>(r);
      const auto init_off = al_at_c<2>(r);
      const auto init_end = al_at_c<3>(r);
      const auto sym_va1 = al_at_c<4>(r);
      const auto rt_iobjs = al_at_c<5>(r);
      const auto nonrt_iobjs = al_at_c<6>(r);
      const auto codeend0 = al_at_c<8>(r);
      const auto vres = xal_collect_a64_veneers(
        iobjs,
        toffs_map,
        sym_va1,
        init_off,
        init_syms,
        init_end,
        thresh
      );
      const auto new_vc = al_at_c<5>(vres);
      if (xal_map_fx_eq(ven_counts, new_vc)) {
        return std::vector<AlVal>{
          toffs_map,
          init_syms,
          init_off,
          init_end,
          sym_va1,
          rt_iobjs,
          nonrt_iobjs,
          al_at_c<0>(vres),
          al_at_c<1>(vres),
          al_at_c<2>(vres),
          al_at_c<3>(vres),
          codeend0,
          nullptr,
        };
      } else {
        return xal_p1_layout_a64_loop(iobjs, thresh, new_vc, al_fx_add(iter, int64_t{1}));
      }
    }
  }
}

/// Execute Pass 1a .text layout, running iterative veneer convergence on AArch64 or a single pass on x86-64.
[[nodiscard]] std::vector<AlVal> xal_p1_layout_text(std::vector<XalIdxobjpair> iobjs, bool is_a64, int64_t veneer_thresh) {
  if (is_a64) {
    return xal_p1_layout_a64_loop(iobjs, veneer_thresh, AlMap{}, int64_t{0});
  } else {
    const auto r = xal_p1_text_start(iobjs, false, nullptr);
    return std::vector<AlVal>{
      al_at_c<0>(r),
      al_at_c<1>(r),
      al_at_c<2>(r),
      al_at_c<3>(r),
      al_at_c<4>(r),
      al_at_c<5>(r),
      al_at_c<6>(r),
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      al_at_c<8>(r),
      al_at_c<7>(r),
    };
  }
}

/// Pass 1b: Lay out cdata sections (registers ONLY non-xclo cdata defs; xclo defs resolve lazily!)
[[nodiscard]] std::vector<AlVal> xal_p1_cdata_loop(std::vector<XalIdxobjpair> iobjs, int64_t cur_dlen, int64_t datavaddr, XalIntmap sym_va, XalIdxintmap cva_map) {
  if (al_list_empty(iobjs)) {
    return std::vector<AlVal>{cur_dlen, sym_va, cva_map, nullptr};
  } else {
    const auto pair = al_head(iobjs);
    const auto idx = al_head(pair);
    const auto obj = al_tail(pair);
    const auto obj_id = al_at_c<0>(obj);
    const auto clen = al_len(al_at_c<6>(obj));
    const auto cdefs = al_at_c<10>(obj);
    const auto crels = al_at_c<12>(obj);
    const auto xdefs = al_at_c<15>(obj);
    if ((clen == int64_t{0}) &&
      (al_len(cdefs) == int64_t{0}) &&
      (al_len(xdefs) == int64_t{0}) &&
      (al_len(crels) == int64_t{0})) {
      return xal_p1_cdata_loop(
        al_tail(iobjs),
        cur_dlen,
        datavaddr,
        sym_va,
        al_put(cva_map, idx, int64_t{0})
      );
    } else {
      const auto base = al_fx_add(cur_dlen, xal_align_pad(cur_dlen, int64_t{8}));
      const auto cva = al_fx_add(datavaddr, base);
      const auto [sym_va2, err] = xal_reg_defs(cdefs, cva, clen, std::vector<AlVal>{obj_id, "CDATA_DEF"}, sym_va);
      if (al_truthy(err)) {
        return std::vector<AlVal>{int64_t{0}, nullptr, nullptr, err};
      } else {
        return xal_p1_cdata_loop(
          al_tail(iobjs),
          al_fx_add(base, clen),
          datavaddr,
          sym_va2,
          al_put(cva_map, idx, cva)
        );
      }
    }
  }
}

/// Lay out a group of objects' .cdata sections (8-byte aligned) and register non-xclo global symbols.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xal_p1_cdata(std::vector<XalIdxobjpair> iobjs, int64_t cur_dlen, int64_t datavaddr, XalIntmap sym_va, XalIdxintmap cva_map) {
  const auto r = xal_p1_cdata_loop(iobjs, cur_dlen, datavaddr, sym_va, cva_map);
  return std::make_tuple(al_at_c<0>(r), al_at_c<1>(r), al_at_c<2>(r), al_at_c<3>(r));
}

/// Pass 1c: Lay out GDATA or MDATA sections, recording base VA per idx
[[nodiscard]] std::vector<AlVal> xal_p1_gmdata_loop(std::vector<XalIdxobjpair> iobjs, int64_t byte_slot, int64_t def_slot, std::string kind, int64_t cur_dlen, int64_t datavaddr, XalIntmap sym_va, XalIdxintmap va_map) {
  if (al_list_empty(iobjs)) {
    return std::vector<AlVal>{cur_dlen, sym_va, va_map, nullptr};
  } else {
    const auto pair = al_head(iobjs);
    const auto idx = al_head(pair);
    const auto obj = al_tail(pair);
    const auto obj_id = al_at_c<0>(obj);
    const auto slen = al_len(al_at(obj, byte_slot));
    const auto defs = al_at(obj, def_slot);
    if ((slen == int64_t{0}) && (al_len(defs) == int64_t{0})) {
      return xal_p1_gmdata_loop(
        al_tail(iobjs),
        byte_slot,
        def_slot,
        kind,
        cur_dlen,
        datavaddr,
        sym_va,
        al_put(va_map, idx, int64_t{0})
      );
    } else {
      const auto base = al_fx_add(cur_dlen, xal_align_pad(cur_dlen, int64_t{8}));
      const auto bva = al_fx_add(datavaddr, base);
      const auto [sym_va2, err] = xal_reg_defs(defs, bva, slen, std::vector<AlVal>{obj_id, kind}, sym_va);
      if (al_truthy(err)) {
        return std::vector<AlVal>{int64_t{0}, nullptr, nullptr, err};
      } else {
        return xal_p1_gmdata_loop(
          al_tail(iobjs),
          byte_slot,
          def_slot,
          kind,
          al_fx_add(base, slen),
          datavaddr,
          sym_va2,
          al_put(va_map, idx, bva)
        );
      }
    }
  }
}

/// Lay out contiguous .gdata or .mdata sections across all objects and register their global symbol VAs.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xal_p1_gmdata_start(std::vector<XalIdxobjpair> iobjs, std::vector<AlVal> spec, int64_t cur_dlen, int64_t datavaddr, XalIntmap sym_va) {
  const auto r = xal_p1_gmdata_loop(
    iobjs,
    al_at_c<0>(spec),
    al_at_c<1>(spec),
    al_at_c<2>(spec),
    cur_dlen,
    datavaddr,
    sym_va,
    AlMap{}
  );
  return std::make_tuple(al_at_c<0>(r), al_at_c<1>(r), al_at_c<2>(r), al_at_c<3>(r));
}

/// Pass 1d: Single-pass direct exports collector (ZERO exp-map HAMT & ZERO sym-va lookups on local exports!)
/// Decode a packed closure/cstring field into a resolved .cdata VA (requiring at least need bytes) or an external
/// symbol string; an out-of-range local offset raises "<table> cdata offset out of range".
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xal_read_va_or_sym(std::string bin, int64_t pos, int64_t cdata_va, int64_t cdata_len, int64_t need, std::string table) {
  const auto off = xal_read_u32_at(bin, pos);
  if (off == int64_t{4294967295LL}) {
    return xal_read_str_at(bin, al_fx_add(pos, int64_t{4}));
  } else if ((off < int64_t{0}) || (al_fx_add(off, need) > cdata_len)) {
    throw std::runtime_error(al_str(al_cat(table, " cdata offset out of range")));
  } else {
    return std::make_tuple(al_fx_add(cdata_va, off), al_fx_add(pos, int64_t{4}));
  }
}

/// Decode an EXPORT closure/cstring field into a resolved .cdata VA or an external symbol string.
[[nodiscard]] AlVal xal_read_exp_va_or_sym(std::string bin, int64_t pos, int64_t cdata_va, int64_t cdata_len, int64_t need) {
  return xal_read_va_or_sym(bin, pos, cdata_va, cdata_len, need, "export");
}

/// Scan one object's packed EXPORT table, emitting fast-path 24-byte entries unless duplicates or external refs appear.
[[nodiscard]] std::vector<AlVal> xal_collect_exps_obj(std::string bin, int64_t pos, int64_t n, XalIntpair cinfo, XalStrset seen, XalVecmap dups, bool has_ext, int64_t n_exps, XalStrlist chunks) {
  if (pos >= n) {
    return std::vector<AlVal>{seen, dups, has_ext, n_exps, chunks};
  } else {
    const auto cdata_va = al_head(cinfo);
    const auto cdata_len = al_tail(cinfo);
    return xal_binds(
      (fn(p1)(xal_read_str_at(bin, pos)))(clo_v(p2)(xal_read_exp_va_or_sym(bin, p1, cdata_va, cdata_len, int64_t{16})), cstr_v(p3)(xal_read_exp_va_or_sym(bin, p2, cdata_va, cdata_len, int64_t{8}))),
      [&]() -> AlVal {
        const auto ar = xal_u32_to_i32(xal_read_u32_at(bin, p3));
        const auto np = al_fx_add(p3, int64_t{4});
        const auto ext_now = al_or(has_ext, [&]() -> AlVal { return (al_is_str(clo_v) || al_is_str(cstr_v)); });
        if (al_truthy(al_get(seen, fn))) {
          return xal_collect_exps_obj(
            bin,
            np,
            n,
            cinfo,
            seen,
            al_put(dups, fn, std::vector<AlVal>{clo_v, cstr_v, ar}),
            al_truthy(ext_now),
            n_exps,
            nullptr
          );
        } else {
          const auto nseen = al_put(seen, fn, true);
          const auto nch = al_if((al_truthy(ext_now) || (al_len(dups) > int64_t{0})), [&]() { return nullptr; }, [&]() { return al_cons(al_bytes_u64(ar), al_cons(al_bytes_u64(clo_v), al_cons(al_bytes_u64(cstr_v), chunks))); });
          return xal_collect_exps_obj(
            bin,
            np,
            n,
            cinfo,
            nseen,
            dups,
            al_truthy(ext_now),
            al_fx_add(n_exps, int64_t{1}),
            nch
          );
        }
      }()
    );
  }
}

/// Pair an object's resolved .cdata base VA with its .cdata length for packed-table field decoding.
// local
[[nodiscard]] XalIntpair xal_obj_cinfo(XalIdxintmap cva_map, int64_t idx, std::vector<AlVal> obj) {
  return al_cons(al_get(cva_map, idx), al_len(al_at_c<6>(obj)));
}

/// Return an object's packed BTBL section (slot 23), or "" for objects decoded from formats without one.
// local
[[nodiscard]] std::string xal_obj_btbl(std::vector<AlVal> obj) {
  if (al_len(obj) > int64_t{23}) {
    return al_at_c<23>(obj);
  } else {
    return "";
  }
}

/// Build the 24-byte public xa_exports_table terminator (carrying BTBL magic 1112817986 when BTBL follows).
[[nodiscard]] std::string xal_exports_term_bytes(bool has_btbl) {
  if (has_btbl) {
    return al_bytes_concat(al_list(
      al_bytes_u64(int64_t{0}),
      al_bytes_u64(int64_t{1112817986}),
      al_bytes_u64(int64_t{0})
    ));
  } else {
    return xal_zeros(int64_t{24});
  }
}

/// Collect all objects' exports in a single pass, producing finished xa_exports_table bytes on the fast path.
[[nodiscard]] std::vector<AlVal> xal_collect_exps_all(std::vector<XalIdxobjpair> iobjs, XalIdxintmap cva_map, bool has_btbl, XalStrset seen, XalVecmap dups, bool has_ext, int64_t n_exps, XalStrlist chunks) {
  if (al_list_empty(iobjs)) {
    const auto fast_bytes = al_if((has_ext || (al_len(dups) > int64_t{0})), [&]() { return nullptr; }, [&]() { return al_bytes_concat(al_reverse(al_cons(xal_exports_term_bytes(has_btbl), chunks))); });
    return std::vector<AlVal>{n_exps, dups, has_ext, fast_bytes};
  } else {
    const auto pair = al_head(iobjs);
    const auto idx = al_head(pair);
    const auto obj = al_tail(pair);
    const auto ebin = al_at_c<14>(obj);
    const auto elen = al_len(ebin);
    if (elen == int64_t{0}) {
      return xal_collect_exps_all(
        al_tail(iobjs),
        cva_map,
        has_btbl,
        seen,
        dups,
        has_ext,
        n_exps,
        chunks
      );
    } else {
      const auto r = xal_collect_exps_obj(
        ebin,
        int64_t{0},
        elen,
        xal_obj_cinfo(cva_map, idx, obj),
        seen,
        dups,
        has_ext,
        n_exps,
        chunks
      );
      return xal_collect_exps_all(
        al_tail(iobjs),
        cva_map,
        has_btbl,
        al_at_c<0>(r),
        al_at_c<1>(r),
        al_truthy(al_at_c<2>(r)),
        al_at_c<3>(r),
        al_at_c<4>(r)
      );
    }
  }
}

/// Run the fast single-pass export collector and report duplicate/external flags for slow-path fallback.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xal_collect_exps_fast(std::vector<XalIdxobjpair> iobjs, XalIdxintmap cva_map, bool has_btbl) {
  const auto r = xal_collect_exps_all(
    iobjs,
    cva_map,
    has_btbl,
    AlMap{},
    AlMap{},
    false,
    int64_t{0},
    nullptr
  );
  return std::make_tuple(al_at_c<0>(r), al_at_c<1>(r), al_at_c<2>(r), al_at_c<3>(r));
}

/// Decode a BTBL closure/cstring field into a resolved .cdata VA or an external symbol string.
[[nodiscard]] AlVal xal_read_btbl_va_or_sym(std::string bin, int64_t pos, int64_t cdata_va, int64_t cdata_len, int64_t need) {
  return xal_read_va_or_sym(bin, pos, cdata_va, cdata_len, need, "btbl");
}

/// Resolve a decoded field: local VAs pass through, external names map through sym-va (nil when unresolved).
// local
[[nodiscard]] AlVal xal_field_va(auto v, XalIntmap sym_va) {
  if (al_is_str(v)) {
    return al_get(sym_va, v);
  } else {
    return v;
  }
}

/// Record v as a missing symbol (once, in first-seen order) when its resolved va is nil.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xal_note_missing(auto v, auto va, XalStrset mm, XalStrlist mr) {
  if (al_truthy(va) || al_truthy(al_get(mm, v))) {
    return std::make_tuple(mm, mr);
  } else {
    return std::make_tuple(al_put(mm, v, true), al_cons(v, mr));
  }
}

/// Record the two fields of one table row as missing symbols, in the given order, when they did not resolve.
// local
[[nodiscard]] AlVal xal_note_missing2(auto v1, auto va1, auto v2, auto va2, XalStrset mm, XalStrlist mr) {
  const auto [mm1, mr1] = xal_note_missing(v1, va1, mm, mr);
  return xal_note_missing(v2, va2, mm1, mr1);
}

/// Slow-path row emitter: append the resolved (tag clo cstr) u64 row, or record the unresolved fields as missing.
/// Returns (values mm mr chunks); once any symbol is missing, rows are no longer accumulated.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xal_slow_row(int64_t tag, auto cv, auto sv, XalIntmap sym_va, XalStrset mm, XalStrlist mr, XalStrlist chunks) {
  const auto clo_va = xal_field_va(cv, sym_va);
  const auto cstr_va = xal_field_va(sv, sym_va);
  if (al_truthy(clo_va) && al_truthy(cstr_va)) {
    return std::make_tuple(mm, mr, al_if(al_truthy(mr), [&]() { return chunks; }, [&]() { return al_cons(al_bytes_u64(tag), al_cons(al_bytes_u64(clo_va), al_cons(al_bytes_u64(cstr_va), chunks))); }));
  } else {
    const auto [mm2, mr2] = xal_note_missing2(sv, cstr_va, cv, clo_va, mm, mr);
    return std::make_tuple(mm2, mr2, chunks);
  }
}

/// Compute the non-user code barrier VA for one object (covering runtime, init/top/hooks, and veneers), or nil if none.
[[nodiscard]] AlVal xal_obj_barrier_va(std::vector<AlVal> obj, int64_t idx, XalIdxintmap toffs_map, bool is_a64, auto obj_vlists) {
  const auto tlen = al_len(al_at_c<3>(obj));
  const auto vlist = al_if((is_a64 && al_truthy(obj_vlists)), [&]() { return al_get(obj_vlists, idx); }, [&]() { return nullptr; });
  const auto vbytes = al_if(al_is_null(vlist), [&]() { return int64_t{0}; }, [&]() { return al_fx_mul(xal_list_len(vlist), int64_t{16}); });
  const auto tot_tlen = al_fx_add(tlen, vbytes);
  const auto ute = al_if((al_len(obj) > int64_t{24}), [&]() { return al_at_c<24>(obj); }, [&]() { return nullptr; });
  const auto eff_ute = [&]() -> AlVal {
    if (!al_is_null(ute)) {
      return ute;
    } else if (al_truthy(al_at_c<2>(obj))) {
      return int64_t{0};
    } else if (vbytes > int64_t{0}) {
      return tlen;
    } else {
      return nullptr;
    }
  }();
  if ((!al_is_null(eff_ute)) && (eff_ute < tot_tlen)) {
    return al_fx_add(int64_t{4194304}, al_fx_add(al_get(toffs_map, idx), eff_ute));
  } else {
    return nullptr;
  }
}

/// Emit fixed-width local BTBL rows directly and fall back to the symbolic decoder for external fields.
[[nodiscard]] std::vector<AlVal> xal_collect_btbl_bin(std::string bin, int64_t pos, int64_t n, XalIntpair cinfo, bool has_ext, int64_t n_bt, XalStrlist chunks, std::string zero) {
  if (pos >= n) {
    return std::vector<AlVal>{has_ext, n_bt, chunks};
  } else if (al_fx_add(pos, int64_t{8}) > n) {
    throw std::runtime_error(al_str("Truncated or malformed binary u32"));
  } else {
    const auto clo = al_bytes_u32_at(bin, pos);
    const auto name = al_bytes_u32_at(bin, al_fx_add(pos, int64_t{4}));
    const auto cva = al_head(cinfo);
    const auto clen = al_tail(cinfo);
    if ((!(clo == int64_t{4294967295LL})) && (!(name == int64_t{4294967295LL}))) {
      if ((al_fx_add(clo, int64_t{16}) > clen) || (name >= clen)) {
        throw std::runtime_error(al_str("btbl cdata offset out of range"));
      } else {
        const auto nch = al_if(has_ext, [&]() { return nullptr; }, [&]() { return al_cons(zero, al_cons(al_bytes_u64(al_fx_add(cva, clo)), al_cons(al_bytes_u64(al_fx_add(cva, name)), chunks))); });
        return xal_collect_btbl_bin(
          bin,
          al_fx_add(pos, int64_t{8}),
          n,
          cinfo,
          has_ext,
          al_fx_add(n_bt, int64_t{1}),
          nch,
          zero
        );
      }
    } else {
      const auto [_clo, p1] = xal_read_btbl_va_or_sym(bin, pos, cva, clen, int64_t{16});
      const auto [_name, p2] = xal_read_btbl_va_or_sym(bin, p1, cva, clen, int64_t{1});
      return xal_collect_btbl_bin(
        bin,
        p2,
        n,
        cinfo,
        true,
        al_fx_add(n_bt, int64_t{1}),
        nullptr,
        zero
      );
    }
  }
}

/// Scan a legacy non-runtime object's EXPORT table as fallback BTBL entries when the object carries no BTBL section.
[[nodiscard]] std::vector<AlVal> xal_collect_btbl_exp_fallback(std::string bin, int64_t pos, int64_t n, XalIntpair cinfo, bool has_ext, int64_t n_bt, XalStrlist chunks) {
  if (pos >= n) {
    return std::vector<AlVal>{has_ext, n_bt, chunks};
  } else {
    const auto cdata_va = al_head(cinfo);
    const auto cdata_len = al_tail(cinfo);
    return xal_binds(
      (_fn(p1)(xal_read_str_at(bin, pos)))(clo_v(p2)(xal_read_btbl_va_or_sym(bin, p1, cdata_va, cdata_len, int64_t{16})), cstr_v(p3)(xal_read_btbl_va_or_sym(bin, p2, cdata_va, cdata_len, int64_t{1}))),
      [&]() -> AlVal {
        [[maybe_unused]] const auto _chk = xal_check_range(bin, p3, int64_t{4}, "btbl fallback arity");
        const auto ext_now = al_or(has_ext, [&]() -> AlVal { return (al_is_str(clo_v) || al_is_str(cstr_v)); });
        const auto nch = al_if(al_truthy(ext_now), [&]() { return nullptr; }, [&]() { return al_cons(al_bytes_u64(int64_t{0}), al_cons(al_bytes_u64(clo_v), al_cons(al_bytes_u64(cstr_v), chunks))); });
        return xal_collect_btbl_exp_fallback(
          bin,
          al_fx_add(p3, int64_t{4}),
          n,
          cinfo,
          al_truthy(ext_now),
          al_fx_add(n_bt, int64_t{1}),
          nch
        );
      }()
    );
  }
}

/// Collect all objects' BTBL entries and non-user code barriers in a single pass, building finished BTBL bytes on the fast path.
[[nodiscard]] std::vector<AlVal> xal_collect_btbl_all(std::vector<XalIdxobjpair> iobjs, XalIdxintmap cva_map, XalIdxintmap toffs_map, bool is_a64, auto obj_vlists, bool has_ext, int64_t n_bt, XalStrlist chunks) {
  if (al_list_empty(iobjs)) {
    const auto fast_bytes = [&]() -> AlVal {
      if (n_bt == int64_t{0}) {
        return "";
      } else if (has_ext) {
        return nullptr;
      } else {
        return al_bytes_concat(al_reverse(al_cons(xal_zeros(int64_t{24}), chunks)));
      }
    }();
    return std::vector<AlVal>{n_bt, has_ext, fast_bytes};
  } else {
    const auto pair = al_head(iobjs);
    const auto idx = al_head(pair);
    const auto obj = al_tail(pair);
    const auto cinfo = xal_obj_cinfo(cva_map, idx, obj);
    const auto btbin = xal_obj_btbl(obj);
    const auto btlen = al_len(btbin);
    const auto ebin = al_at_c<14>(obj);
    const auto elen = al_len(ebin);
    const auto r = [&]() -> AlVal {
      if (btlen > int64_t{0}) {
        return xal_collect_btbl_bin(
          btbin,
          int64_t{0},
          btlen,
          cinfo,
          has_ext,
          n_bt,
          chunks,
          al_bytes_u64(int64_t{0})
        );
      } else if ((!al_truthy(al_at_c<2>(obj))) && (elen > int64_t{0})) {
        return xal_collect_btbl_exp_fallback(ebin, int64_t{0}, elen, cinfo, has_ext, n_bt, chunks);
      } else {
        return std::vector<AlVal>{has_ext, n_bt, chunks};
      }
    }();
    const auto ext1 = al_at_c<0>(r);
    const auto n1 = al_at_c<1>(r);
    const auto ch1 = al_at_c<2>(r);
    const auto bar_va = xal_obj_barrier_va(obj, idx, toffs_map, is_a64, obj_vlists);
    const auto n2 = al_if(al_truthy(bar_va), [&]() { return al_fx_add(n1, int64_t{1}); }, [&]() { return n1; });
    const auto ch2 = al_if((al_is_null(bar_va) || al_truthy(ext1)), [&]() { return ch1; }, [&]() { return al_cons(al_bytes_u64(bar_va), al_cons(al_bytes_u64(int64_t{0}), al_cons(al_bytes_u64(int64_t{1}), ch1))); });
    return xal_collect_btbl_all(
      al_tail(iobjs),
      cva_map,
      toffs_map,
      is_a64,
      obj_vlists,
      al_truthy(ext1),
      n2,
      ch2
    );
  }
}

/// Run the fast single-pass BTBL collector across all objects, returning entry count, external-ref flag, and optional finished bytes.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xal_collect_btbl_fast(std::vector<XalIdxobjpair> iobjs, XalIdxintmap cva_map, XalIdxintmap toffs_map, bool is_a64, auto obj_vlists) {
  const auto r = xal_collect_btbl_all(
    iobjs,
    cva_map,
    toffs_map,
    is_a64,
    obj_vlists,
    false,
    int64_t{0},
    nullptr
  );
  return std::make_tuple(al_at_c<0>(r), al_at_c<1>(r), al_at_c<2>(r));
}

/// Pass 2a: Resolve external rel-syms-bin -> flat u64 VA string, with lazy xclo:* fallback!
/// Resolve one object's interned external symbols into a packed u64 VA table, recording any missing symbols.
[[nodiscard]] std::vector<AlVal> xal_resolve_obj_syms_loop(std::string bin, int64_t pos, int64_t n, XalIntmap sym_va, XalStrset miss_map, XalStrlist miss_rev, XalStrlist vas_rev, bool had_miss) {
  if (pos >= n) {
    return std::vector<AlVal>{
      al_if(al_is_null(vas_rev), [&]() { return ""; }, [&]() { return al_bytes_concat(al_reverse(vas_rev)); }),
      miss_map,
      miss_rev,
      had_miss,
    };
  } else {
    const auto [sym, npos] = xal_read_str_at(bin, pos);
    const auto va = al_get(sym_va, sym);
    if (al_truthy(va)) {
      return xal_resolve_obj_syms_loop(
        bin,
        npos,
        n,
        sym_va,
        miss_map,
        miss_rev,
        al_cons(al_bytes_u64(va), vas_rev),
        had_miss
      );
    } else if (al_truthy(al_get(miss_map, sym))) {
      return xal_resolve_obj_syms_loop(
        bin,
        npos,
        n,
        sym_va,
        miss_map,
        miss_rev,
        al_cons(al_bytes_u64(int64_t{0}), vas_rev),
        true
      );
    } else {
      return xal_resolve_obj_syms_loop(
        bin,
        npos,
        n,
        sym_va,
        al_put(miss_map, sym, true),
        al_cons(sym, miss_rev),
        al_cons(al_bytes_u64(int64_t{0}), vas_rev),
        true
      );
    }
  }
}

/// Resolve an object's rel-syms binary against global sym-va and accumulate unresolved symbol names.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xal_resolve_obj(std::string rbin, XalIntmap sym_va, XalStrset miss_map, XalStrlist miss_rev) {
  const auto r = xal_resolve_obj_syms_loop(
    rbin,
    int64_t{0},
    al_len(rbin),
    sym_va,
    miss_map,
    miss_rev,
    nullptr,
    false
  );
  return std::make_tuple(al_at_c<0>(r), al_at_c<1>(r), al_at_c<2>(r), al_at_c<3>(r));
}

/// Resolve external symbol VA tables for all objects, tracking which objects had unresolved symbols.
[[nodiscard]] std::vector<AlVal> xal_resolve_all_objs_loop(std::vector<XalIdxobjpair> iobjs, XalIntmap sym_va, XalStrset miss_map, XalStrlist miss_rev, XalIdxstrmap vas_map, std::vector<XalIdxobjpair> miss_iobjs) {
  if (al_list_empty(iobjs)) {
    return std::vector<AlVal>{vas_map, miss_map, miss_rev, al_reverse(miss_iobjs)};
  } else {
    const auto pair = al_head(iobjs);
    const auto idx = al_head(pair);
    const auto rbin = al_at_c<13>(al_tail(pair));
    if (al_len(rbin) == int64_t{0}) {
      return xal_resolve_all_objs_loop(
        al_tail(iobjs),
        sym_va,
        miss_map,
        miss_rev,
        al_put(vas_map, idx, ""),
        miss_iobjs
      );
    } else {
      const auto [vbin, mm2, mr2, hmiss] = xal_resolve_obj(rbin, sym_va, miss_map, miss_rev);
      return xal_resolve_all_objs_loop(
        al_tail(iobjs),
        sym_va,
        mm2,
        mr2,
        al_put(vas_map, idx, vbin),
        al_if(al_truthy(hmiss), [&]() { return al_cons(pair, miss_iobjs); }, [&]() { return miss_iobjs; })
      );
    }
  }
}

/// Run Pass 2a symbol resolution across all objects to produce per-object VA tables and missing-symbol lists.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xal_resolve_all_objs(std::vector<XalIdxobjpair> iobjs, XalIntmap sym_va) {
  const auto r = xal_resolve_all_objs_loop(iobjs, sym_va, AlMap{}, nullptr, AlMap{}, {});
  return std::make_tuple(al_at_c<0>(r), al_at_c<1>(r), al_at_c<2>(r), al_at_c<3>(r));
}

/// Check whether any unresolved symbol starts with 'xclo:', triggering lazy closure symbol registration.
[[nodiscard]] bool xal_has_xclo_sym(XalStrlist syms) {
  if (al_is_null(syms)) {
    return false;
  } else {
    const auto s = al_head(syms);
    if ((al_len(s) >= int64_t{5}) && al_string_eq_at(s, int64_t{0}, "xclo:")) {
      return true;
    } else {
      return xal_has_xclo_sym(al_tail(syms));
    }
  }
}

/// Scan xclo-defs-bin in forward object order (last-defun-wins, except first-wins for a COMDAT template instance),
/// inserting ONLY syms needed in need-map!
[[nodiscard]] XalIntmap xal_scan_xclo_defs_loop(std::string xbin, int64_t pos, int64_t n, int64_t cva, int64_t cdata_len, XalStrset need_map, XalIntmap sym_va) {
  if (pos >= n) {
    return sym_va;
  } else {
    const auto off = xal_read_u32_at(xbin, pos);
    const auto slen = xal_read_u32_at(xbin, al_fx_add(pos, int64_t{4}));
    const auto s0 = al_fx_add(pos, int64_t{8});
    const auto sym = xal_read_slice_at(xbin, s0, slen, "xclo def sym");
    const auto s1 = al_fx_add(s0, slen);
    if ((off < int64_t{0}) || (al_fx_add(off, int64_t{16}) > cdata_len)) {
      throw std::runtime_error(al_str("xclo def offset out of range"));
    } else if (al_truthy(al_get(need_map, sym)) &&
      (!(al_truthy(xal_comdat_sym_p(sym)) && al_has(sym_va, sym)))) {
      return xal_scan_xclo_defs_loop(
        xbin,
        s1,
        n,
        cva,
        cdata_len,
        need_map,
        al_put(sym_va, sym, al_fx_add(cva, off))
      );
    } else {
      return xal_scan_xclo_defs_loop(xbin, s1, n, cva, cdata_len, need_map, sym_va);
    }
  }
}

/// Lazily register only the deferred xclo:* closure VAs actually referenced by relocations or exports.
[[nodiscard]] XalIntmap xal_resolve_lazy_xclo(std::vector<XalIdxobjpair> iobjs, XalIdxintmap cva_map, XalStrset need_map, XalIntmap sym_va) {
  if (al_list_empty(iobjs)) {
    return sym_va;
  } else {
    const auto pair = al_head(iobjs);
    const auto idx = al_head(pair);
    const auto obj = al_tail(pair);
    const auto xbin = al_at_c<15>(obj);
    const auto xlen = al_len(xbin);
    if (xlen == int64_t{0}) {
      return xal_resolve_lazy_xclo(al_tail(iobjs), cva_map, need_map, sym_va);
    } else {
      return xal_resolve_lazy_xclo(
        al_tail(iobjs),
        cva_map,
        need_map,
        xal_scan_xclo_defs_loop(
          xbin,
          int64_t{0},
          xlen,
          al_narrow<int64_t>(al_get(cva_map, idx)),
          al_len(al_at_c<6>(obj)),
          need_map,
          sym_va
        )
      );
    }
  }
}

/// Re-resolve only objects that previously missed symbols after lazy xclo:* registration populates sym-va.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xal_reresolve_missed_objs(std::vector<XalIdxobjpair> miss_iobjs, XalIntmap sym_va, XalIdxstrmap vas_map, XalStrset mm, XalStrlist mr) {
  if (al_list_empty(miss_iobjs)) {
    return std::make_tuple(vas_map, mm, mr);
  } else {
    const auto pair = al_head(miss_iobjs);
    const auto idx = al_head(pair);
    const auto rbin = al_at_c<13>(al_tail(pair));
    const auto [vbin, mm2, mr2, _hm] = xal_resolve_obj(rbin, sym_va, mm, mr);
    return xal_reresolve_missed_objs(
      al_tail(miss_iobjs),
      sym_va,
      al_put(vas_map, idx, vbin),
      mm2,
      mr2
    );
  }
}

/// Verify every symbol in a list (such as init_syms) is defined in sym-va, recording any missing entries.
[[nodiscard]] std::tuple<AlVal, AlVal> xal_check_sym_list(XalStrlist syms, XalIntmap sym_va, XalStrset miss_map, XalStrlist miss_rev) {
  if (al_is_null(syms)) {
    return std::make_tuple(miss_map, miss_rev);
  } else {
    const auto s = al_head(syms);
    if (al_truthy(al_get(sym_va, s)) || al_truthy(al_get(miss_map, s))) {
      return xal_check_sym_list(al_tail(syms), sym_va, miss_map, miss_rev);
    } else {
      return xal_check_sym_list(
        al_tail(syms),
        sym_va,
        al_put(miss_map, s, true),
        al_cons(s, miss_rev)
      );
    }
  }
}

/// Collect any external string symbols referenced by exports (only called when has-ext=t)
[[nodiscard]] std::vector<AlVal> xal_collect_ext_exp_obj(std::string bin, int64_t pos, int64_t n, XalIntpair cinfo, XalIntmap sym_va, XalStrset mm, XalStrlist mr) {
  if (pos >= n) {
    return std::vector<AlVal>{mm, mr};
  } else {
    const auto cdata_va = al_head(cinfo);
    const auto cdata_len = al_tail(cinfo);
    return xal_binds(
      (_fn(p1)(xal_read_str_at(bin, pos)))(clo_v(p2)(xal_read_exp_va_or_sym(bin, p1, cdata_va, cdata_len, int64_t{16})), cstr_v(p3)(xal_read_exp_va_or_sym(bin, p2, cdata_va, cdata_len, int64_t{8}))),
      [&]() -> AlVal {
        [[maybe_unused]] const auto _chk = xal_check_range(bin, p3, int64_t{4}, "export arity");
        const auto [mm2, mr2] = xal_note_missing2(
          clo_v,
          xal_field_va(clo_v, sym_va),
          cstr_v,
          xal_field_va(cstr_v, sym_va),
          mm,
          mr
        );
        return xal_collect_ext_exp_obj(bin, al_fx_add(p3, int64_t{4}), n, cinfo, sym_va, mm2, mr2);
      }()
    );
  }
}

/// Collect unresolved external closure/cstring symbols referenced by EXPORT tables across all objects.
[[nodiscard]] std::tuple<AlVal, AlVal> xal_collect_ext_exp_all(std::vector<XalIdxobjpair> iobjs, XalIdxintmap cva_map, XalIntmap sym_va, XalStrset mm, XalStrlist mr) {
  if (al_list_empty(iobjs)) {
    return std::make_tuple(mm, mr);
  } else {
    const auto pair = al_head(iobjs);
    const auto idx = al_head(pair);
    const auto obj = al_tail(pair);
    const auto ebin = al_at_c<14>(obj);
    const auto elen = al_len(ebin);
    if (elen == int64_t{0}) {
      return xal_collect_ext_exp_all(al_tail(iobjs), cva_map, sym_va, mm, mr);
    } else {
      const auto r = xal_collect_ext_exp_obj(
        ebin,
        int64_t{0},
        elen,
        xal_obj_cinfo(cva_map, idx, obj),
        sym_va,
        mm,
        mr
      );
      return xal_collect_ext_exp_all(al_tail(iobjs), cva_map, sym_va, al_at_c<0>(r), al_at_c<1>(r));
    }
  }
}

/// Slow-path export table builder (only used when duplicate exports OR external export syms exist!)
/// Preserves EXACT first-seen insertion order with last-defun-wins via tiny dups & dup-done maps!
[[nodiscard]] std::vector<AlVal> xal_build_exps_slow_obj(std::string bin, int64_t pos, int64_t n, XalIntpair cinfo, XalVecmap dups, XalStrset dup_done, XalIntmap sym_va, XalStrset mm, XalStrlist mr, XalStrlist chunks) {
  if (pos >= n) {
    return std::vector<AlVal>{dup_done, mm, mr, chunks};
  } else {
    const auto cdata_va = al_head(cinfo);
    const auto cdata_len = al_tail(cinfo);
    return xal_binds(
      (fn(p1)(xal_read_str_at(bin, pos)))(clo_v(p2)(xal_read_exp_va_or_sym(bin, p1, cdata_va, cdata_len, int64_t{16})), cstr_v(p3)(xal_read_exp_va_or_sym(bin, p2, cdata_va, cdata_len, int64_t{8}))),
      [&]() -> AlVal {
        const auto ar = xal_u32_to_i32(xal_read_u32_at(bin, p3));
        const auto np = al_fx_add(p3, int64_t{4});
        const auto drec = al_get(dups, fn);
        if (al_truthy(drec) && al_truthy(al_get(dup_done, fn))) {
          return xal_build_exps_slow_obj(bin, np, n, cinfo, dups, dup_done, sym_va, mm, mr, chunks);
        } else {
          const auto ndone = al_if(al_truthy(drec), [&]() { return al_put(dup_done, fn, true); }, [&]() { return dup_done; });
          const auto row = al_or(drec, [&]() -> AlVal { return std::vector<AlVal>{clo_v, cstr_v, ar}; });
          const auto [mm2, mr2, ch2] = xal_slow_row(al_at_c<2>(row), al_at_c<0>(row), al_at_c<1>(row), sym_va, mm, mr, chunks);
          return xal_build_exps_slow_obj(bin, np, n, cinfo, dups, ndone, sym_va, mm2, mr2, ch2);
        }
      }()
    );
  }
}

/// Build the null-terminated xa_exports_table on the slow path when duplicate exports or external refs exist.
[[nodiscard]] std::vector<AlVal> xal_build_exps_slow_all(std::vector<XalIdxobjpair> iobjs, XalIdxintmap cva_map, bool has_btbl, XalVecmap dups, XalStrset dup_done, XalIntmap sym_va, XalStrset mm, XalStrlist mr, XalStrlist chunks) {
  if (al_list_empty(iobjs)) {
    return std::vector<AlVal>{
      al_if(al_truthy(mr), [&]() { return ""; }, [&]() { return al_bytes_concat(al_reverse(al_cons(xal_exports_term_bytes(has_btbl), chunks))); }),
      mm,
      mr,
    };
  } else {
    const auto pair = al_head(iobjs);
    const auto idx = al_head(pair);
    const auto obj = al_tail(pair);
    const auto ebin = al_at_c<14>(obj);
    const auto elen = al_len(ebin);
    if (elen == int64_t{0}) {
      return xal_build_exps_slow_all(
        al_tail(iobjs),
        cva_map,
        has_btbl,
        dups,
        dup_done,
        sym_va,
        mm,
        mr,
        chunks
      );
    } else {
      const auto r = xal_build_exps_slow_obj(
        ebin,
        int64_t{0},
        elen,
        xal_obj_cinfo(cva_map, idx, obj),
        dups,
        dup_done,
        sym_va,
        mm,
        mr,
        chunks
      );
      return xal_build_exps_slow_all(
        al_tail(iobjs),
        cva_map,
        has_btbl,
        dups,
        al_at_c<0>(r),
        sym_va,
        al_at_c<1>(r),
        al_at_c<2>(r),
        al_at_c<3>(r)
      );
    }
  }
}

/// Entrypoint for slow-path xa_exports_table construction preserving first-seen order with last-definition-wins.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xal_build_exps_slow(std::vector<XalIdxobjpair> iobjs, std::vector<AlVal> cfg, XalIntmap sym_va, XalStrset mm, XalStrlist mr) {
  const auto r = xal_build_exps_slow_all(
    iobjs,
    al_at_c<0>(cfg),
    al_truthy(al_at_c<2>(cfg)),
    al_at_c<1>(cfg),
    AlMap{},
    sym_va,
    mm,
    mr,
    nullptr
  );
  return std::make_tuple(al_at_c<0>(r), al_at_c<1>(r), al_at_c<2>(r));
}

/// Collect unresolved external closure/cstring symbols from one object's packed BTBL section.
[[nodiscard]] std::vector<AlVal> xal_collect_ext_btbl_bin(std::string bin, int64_t pos, int64_t n, XalIntpair cinfo, XalIntmap sym_va, XalStrset mm, XalStrlist mr) {
  if (pos >= n) {
    return std::vector<AlVal>{mm, mr};
  } else {
    const auto cdata_va = al_head(cinfo);
    const auto cdata_len = al_tail(cinfo);
    return xal_binds(
      (clo_v(p1)(xal_read_btbl_va_or_sym(bin, pos, cdata_va, cdata_len, int64_t{16})))(cstr_v(p2)(xal_read_btbl_va_or_sym(bin, p1, cdata_va, cdata_len, int64_t{1})), mm2(mr2)(xal_note_missing2(
        clo_v,
        xal_field_va(clo_v, sym_va),
        cstr_v,
        xal_field_va(cstr_v, sym_va),
        mm,
        mr
      ))),
      xal_collect_ext_btbl_bin(bin, p2, n, cinfo, sym_va, mm2, mr2)
    );
  }
}

/// Collect unresolved external closure/cstring symbols referenced by BTBL entries across all objects.
[[nodiscard]] std::tuple<AlVal, AlVal> xal_collect_ext_btbl_all(std::vector<XalIdxobjpair> iobjs, XalIdxintmap cva_map, XalIntmap sym_va, XalStrset mm, XalStrlist mr) {
  if (al_list_empty(iobjs)) {
    return std::make_tuple(mm, mr);
  } else {
    const auto pair = al_head(iobjs);
    const auto idx = al_head(pair);
    const auto obj = al_tail(pair);
    const auto cinfo = xal_obj_cinfo(cva_map, idx, obj);
    const auto btbin = xal_obj_btbl(obj);
    const auto btlen = al_len(btbin);
    const auto ebin = al_at_c<14>(obj);
    const auto elen = al_len(ebin);
    if (btlen > int64_t{0}) {
      const auto r = xal_collect_ext_btbl_bin(btbin, int64_t{0}, btlen, cinfo, sym_va, mm, mr);
      return xal_collect_ext_btbl_all(al_tail(iobjs), cva_map, sym_va, al_at_c<0>(r), al_at_c<1>(r));
    } else if ((!al_truthy(al_at_c<2>(obj))) && (elen > int64_t{0})) {
      const auto r = xal_collect_ext_exp_obj(ebin, int64_t{0}, elen, cinfo, sym_va, mm, mr);
      return xal_collect_ext_btbl_all(al_tail(iobjs), cva_map, sym_va, al_at_c<0>(r), al_at_c<1>(r));
    } else {
      return xal_collect_ext_btbl_all(al_tail(iobjs), cva_map, sym_va, mm, mr);
    }
  }
}

/// Resolve and emit one object's packed BTBL records on the slow path (when external symbol refs exist).
[[nodiscard]] std::vector<AlVal> xal_build_btbl_slow_bin(std::string bin, int64_t pos, int64_t n, XalIntpair cinfo, XalIntmap sym_va, XalStrset mm, XalStrlist mr, XalStrlist chunks) {
  if (pos >= n) {
    return std::vector<AlVal>{mm, mr, chunks};
  } else {
    const auto cdata_va = al_head(cinfo);
    const auto cdata_len = al_tail(cinfo);
    return xal_binds(
      (clo_v(p1)(xal_read_btbl_va_or_sym(bin, pos, cdata_va, cdata_len, int64_t{16})))(cstr_v(p2)(xal_read_btbl_va_or_sym(bin, p1, cdata_va, cdata_len, int64_t{1})), (mm2(mr2, ch2))(xal_slow_row(int64_t{0}, clo_v, cstr_v, sym_va, mm, mr, chunks))),
      xal_build_btbl_slow_bin(bin, p2, n, cinfo, sym_va, mm2, mr2, ch2)
    );
  }
}

/// Resolve and emit a legacy non-runtime object's EXPORT records as BTBL entries on the slow path.
[[nodiscard]] std::vector<AlVal> xal_build_btbl_slow_exp(std::string bin, int64_t pos, int64_t n, XalIntpair cinfo, XalIntmap sym_va, XalStrset mm, XalStrlist mr, XalStrlist chunks) {
  if (pos >= n) {
    return std::vector<AlVal>{mm, mr, chunks};
  } else {
    const auto cdata_va = al_head(cinfo);
    const auto cdata_len = al_tail(cinfo);
    return xal_binds(
      (_fn(p1)(xal_read_str_at(bin, pos)))(clo_v(p2)(xal_read_btbl_va_or_sym(bin, p1, cdata_va, cdata_len, int64_t{16})), cstr_v(p3)(xal_read_btbl_va_or_sym(bin, p2, cdata_va, cdata_len, int64_t{1}))),
      [&]() -> AlVal {
        [[maybe_unused]] const auto _chk = xal_check_range(bin, p3, int64_t{4}, "btbl slow fallback arity");
        const auto [mm2, mr2, ch2] = xal_slow_row(int64_t{0}, clo_v, cstr_v, sym_va, mm, mr, chunks);
        return xal_build_btbl_slow_exp(bin, al_fx_add(p3, int64_t{4}), n, cinfo, sym_va, mm2, mr2, ch2);
      }()
    );
  }
}

/// Build the null-terminated BTBL section across all objects on the slow path when external BTBL symbol refs exist.
[[nodiscard]] std::vector<AlVal> xal_build_btbl_slow_all(std::vector<XalIdxobjpair> iobjs, XalIdxintmap cva_map, XalIdxintmap toffs_map, bool is_a64, auto obj_vlists, XalIntmap sym_va, XalStrset mm, XalStrlist mr, XalStrlist chunks) {
  if (al_list_empty(iobjs)) {
    return std::vector<AlVal>{
      al_if(al_truthy(mr), [&]() { return ""; }, [&]() { return al_bytes_concat(al_reverse(al_cons(xal_zeros(int64_t{24}), chunks))); }),
      mm,
      mr,
    };
  } else {
    const auto pair = al_head(iobjs);
    const auto idx = al_head(pair);
    const auto obj = al_tail(pair);
    const auto cinfo = xal_obj_cinfo(cva_map, idx, obj);
    const auto btbin = xal_obj_btbl(obj);
    const auto btlen = al_len(btbin);
    const auto ebin = al_at_c<14>(obj);
    const auto elen = al_len(ebin);
    const auto r = [&]() -> AlVal {
      if (btlen > int64_t{0}) {
        return xal_build_btbl_slow_bin(btbin, int64_t{0}, btlen, cinfo, sym_va, mm, mr, chunks);
      } else if ((!al_truthy(al_at_c<2>(obj))) && (elen > int64_t{0})) {
        return xal_build_btbl_slow_exp(ebin, int64_t{0}, elen, cinfo, sym_va, mm, mr, chunks);
      } else {
        return std::vector<AlVal>{mm, mr, chunks};
      }
    }();
    const auto mm1 = al_at_c<0>(r);
    const auto mr1 = al_at_c<1>(r);
    const auto ch1 = al_at_c<2>(r);
    const auto bar_va = xal_obj_barrier_va(obj, idx, toffs_map, is_a64, obj_vlists);
    const auto ch2 = al_if((al_is_null(bar_va) || al_truthy(mr1)), [&]() { return ch1; }, [&]() { return al_cons(al_bytes_u64(bar_va), al_cons(al_bytes_u64(int64_t{0}), al_cons(al_bytes_u64(int64_t{1}), ch1))); });
    return xal_build_btbl_slow_all(
      al_tail(iobjs),
      cva_map,
      toffs_map,
      is_a64,
      obj_vlists,
      sym_va,
      mm1,
      mr1,
      ch2
    );
  }
}

/// Entrypoint for slow-path BTBL construction resolving external symbol references and appending per-object barriers.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xal_build_btbl_slow(std::vector<XalIdxobjpair> iobjs, std::vector<AlVal> cfg, XalIntmap sym_va, XalStrset mm, XalStrlist mr) {
  const auto r = xal_build_btbl_slow_all(
    iobjs,
    al_at_c<0>(cfg),
    al_at_c<1>(cfg),
    al_truthy(al_at_c<2>(cfg)),
    al_at_c<3>(cfg),
    sym_va,
    mm,
    mr,
    nullptr
  );
  return std::make_tuple(al_at_c<0>(r), al_at_c<1>(r), al_at_c<2>(r));
}

/// Take at most the first k elements from a list (used to bound missing-symbol diagnostics).
template <typename A = AlVal>
[[nodiscard]] std::vector<A> xal_take_n(std::vector<A> xs, int64_t k, std::vector<A> acc) {
  if (al_list_empty(xs) || (k <= int64_t{0})) {
    return al_reverse(acc);
  } else {
    return xal_take_n(al_tail(xs), al_fx_sub(k, int64_t{1}), al_cons(al_head(xs), acc));
  }
}

/// Format up to 20 unresolved symbol names (plus remaining count) into a link error message.
[[nodiscard]] std::string xal_format_missing(XalStrlist miss_list) {
  const auto tot = xal_list_len(miss_list);
  const auto prev = al_string_join(xal_take_n(miss_list, int64_t{20}, {}), ", ");
  const auto more = al_if((tot > int64_t{20}), [&]() { return al_cat(" (+", al_str(al_fx_sub(tot, int64_t{20})), " more)"); }, [&]() { return ""; });
  return al_bytes_concat(al_list("Unresolved symbols (", al_str(tot), "): ", prev, more));
}

/// Pass 2b: Per-object and split-slice relocation patching (local bit31 or packed external VA index)
/// Resolve a local relocation from its section VA, or index the packed external VA table directly.
[[nodiscard]] AlVal xal_resolve_target(int64_t tc, std::vector<int64_t> base_vas, std::string vas_bin) {
  if (tc >= int64_t{2147483648LL}) {
    const auto bva = al_at(base_vas, (al_shr(tc, int64_t{29}) & int64_t{3}));
    if (bva == int64_t{0}) {
      return nullptr;
    } else {
      return al_fx_add(bva, (tc & int64_t{536870911}));
    }
  } else if (tc < al_shr(al_len(vas_bin), int64_t{3})) {
    return bytes_u64_at(vas_bin, al_shl(tc, int64_t{3}));
  } else {
    throw std::runtime_error(al_str("Relocation symbol index out of bounds"));
  }
}

/// Apply sorted x86-64 PC-relative relocations. The bias translates object offsets into a job's text slice.
[[nodiscard]] std::vector<AlVal> xal_patch_text_loop(std::string tbytes, int64_t tlim, int64_t pc_base, std::string rel_bin, int64_t pos, int64_t rend, std::vector<int64_t> base_vas, std::string vas_bin, int64_t bias, int64_t prev, XalStrlist chunks, std::string obj_id) {
  if (pos >= rend) {
    const auto c2 = al_if((prev < tlim), [&]() { return al_cons(al_sub(tbytes, prev, tlim), chunks); }, [&]() { return chunks; });
    return std::vector<AlVal>{al_bytes_concat(al_reverse(c2)), nullptr};
  } else {
    const auto rel_off = al_fx_sub(al_bytes_u32_at(rel_bin, pos), bias);
    const auto end = al_fx_add(rel_off, int64_t{4});
    if (end > tlim) {
      return std::vector<AlVal>{
        nullptr,
        al_cat("Object ", obj_id, ": TEXT_REL32 offset out of range"),
      };
    } else if (rel_off < prev) {
      return std::vector<AlVal>{
        nullptr,
        al_cat("Object ", obj_id, ": overlapping or unsorted TEXT_REL32"),
      };
    } else {
      const auto tc = al_bytes_u32_at(rel_bin, al_fx_add(pos, int64_t{4}));
      const auto tva = xal_resolve_target(tc, base_vas, vas_bin);
      if (al_is_null(tva)) {
        return std::vector<AlVal>{
          nullptr,
          al_cat("Object ", obj_id, ": local relocation targets unallocated section"),
        };
      } else {
        const auto rel = al_fx_sub(tva, al_fx_add(pc_base, rel_off));
        if ((rel < int64_t{-2147483648}) || (rel > int64_t{2147483647})) {
          return std::vector<AlVal>{nullptr, al_cat("Object ", obj_id, ": TEXT_REL32 overflow")};
        } else {
          const auto c1 = al_if((rel_off > prev), [&]() { return al_cons(al_sub(tbytes, prev, rel_off), chunks); }, [&]() { return chunks; });
          const auto c2 = al_cons(al_bytes_u32(rel), c1);
          return xal_patch_text_loop(
            tbytes,
            tlim,
            pc_base,
            rel_bin,
            al_fx_add(pos, int64_t{8}),
            rend,
            base_vas,
            vas_bin,
            bias,
            end,
            c2,
            obj_id
          );
        }
      }
    }
  }
}

/// Apply sorted AArch64 relocations (CALL26/JUMP26 with veneers, ADRP+ADD ADR21, and ABS64) to a .text slice.
[[nodiscard]] std::vector<AlVal> xal_patch_text_a64_loop(std::string tbytes, int64_t tlim, int64_t text_va, std::string rel_bin, int64_t pos, int64_t rend, std::vector<int64_t> base_vas, std::string vas_bin, auto veneer_map, int64_t thresh, int64_t bias, int64_t prev, XalStrlist chunks, std::string obj_id) {
  if (pos >= rend) {
    const auto c2 = al_if((prev < tlim), [&]() { return al_cons(al_sub(tbytes, prev, tlim), chunks); }, [&]() { return chunks; });
    return std::vector<AlVal>{al_bytes_concat(al_reverse(c2)), nullptr};
  } else {
    const auto raw_off = al_bytes_u32_at(rel_bin, pos);
    const auto kind = al_shr(raw_off, int64_t{29});
    const auto rel_off = al_fx_sub((raw_off & int64_t{536870911}), bias);
    const auto end = al_fx_add(rel_off, ((kind >= int64_t{2}) ? int64_t{8} : int64_t{4}));
    if (kind > int64_t{3}) {
      return std::vector<AlVal>{
        nullptr,
        al_cat("Object ", obj_id, ": unknown AArch64 relocation kind"),
      };
    } else if ((kind < int64_t{3}) && (!(((raw_off & int64_t{536870911}) & int64_t{3}) == int64_t{0}))) {
      return std::vector<AlVal>{
        nullptr,
        al_cat("Object ", obj_id, ": unaligned AArch64 text relocation"),
      };
    } else if (end > tlim) {
      return std::vector<AlVal>{
        nullptr,
        al_cat("Object ", obj_id, ": AArch64 text relocation offset out of range"),
      };
    } else if (rel_off < prev) {
      return std::vector<AlVal>{
        nullptr,
        al_cat("Object ", obj_id, ": overlapping or unsorted AArch64 text relocation"),
      };
    } else {
      const auto tc = al_bytes_u32_at(rel_bin, al_fx_add(pos, int64_t{4}));
      const auto tva = xal_resolve_target(tc, base_vas, vas_bin);
      if (al_is_null(tva)) {
        return std::vector<AlVal>{
          nullptr,
          al_cat("Object ", obj_id, ": local relocation targets unallocated section"),
        };
      } else {
        const auto pc = al_fx_add(text_va, rel_off);
        const auto c1 = al_if((rel_off > prev), [&]() { return al_cons(al_sub(tbytes, prev, rel_off), chunks); }, [&]() { return chunks; });
        if (kind < int64_t{2}) {
          const auto raw_d = al_fx_sub(tva, pc);
          const auto use_v = xal_a64_outside_thresh(raw_d, thresh);
          const auto eff_tva = al_if(al_truthy(use_v), [&]() { return al_and(veneer_map, [&]() -> AlVal { return al_get(veneer_map, tva); }); }, [&]() { return tva; });
          if (al_is_null(eff_tva)) {
            return std::vector<AlVal>{
              nullptr,
              al_cat("Object ", obj_id, ": missing AArch64 veneer for target"),
            };
          } else {
            const auto delta = al_if(al_truthy(use_v), [&]() { return al_fx_sub(eff_tva, pc); }, [&]() { return raw_d; });
            if ((!((delta & int64_t{3}) == int64_t{0})) ||
              (delta < int64_t{-134217728}) ||
              (delta > int64_t{134217724})) {
              return std::vector<AlVal>{
                nullptr,
                al_cat("Object ", obj_id, ": AArch64 CALL26/JUMP26 overflow"),
              };
            } else {
              const auto base_op = ((kind == int64_t{0}) ? int64_t{2483027968LL} : int64_t{335544320});
              const auto word = (base_op | (al_shr(delta, int64_t{2}) & int64_t{67108863}));
              const auto c2 = al_cons(al_bytes_u32(word), c1);
              return xal_patch_text_a64_loop(
                tbytes,
                tlim,
                text_va,
                rel_bin,
                al_fx_add(pos, int64_t{8}),
                rend,
                base_vas,
                vas_bin,
                veneer_map,
                thresh,
                bias,
                end,
                c2,
                obj_id
              );
            }
          }
        } else if (kind == int64_t{2}) {
          const auto w0 = al_bytes_u32_at(tbytes, rel_off);
          const auto w1 = al_bytes_u32_at(tbytes, al_fx_add(rel_off, int64_t{4}));
          const auto rd = (w0 & int64_t{31});
          if (!(((w0 & int64_t{2667577344LL}) == int64_t{2415919104LL}) &&
            ((w1 & int64_t{4290772992LL}) == int64_t{2432696320LL}) &&
            ((w1 & int64_t{31}) == rd) &&
            ((al_shr(w1, int64_t{5}) & int64_t{31}) == rd) &&
            (!(rd == int64_t{31})))) {
            return std::vector<AlVal>{
              nullptr,
              al_cat("Object ", obj_id, ": invalid AArch64 ADR21 template or rd=31"),
            };
          } else {
            const auto pdelta = al_fx_sub(al_shr(tva, int64_t{12}), al_shr(pc, int64_t{12}));
            if ((pdelta < int64_t{-1048576}) || (pdelta > int64_t{1048575})) {
              return std::vector<AlVal>{nullptr, al_cat("Object ", obj_id, ": AArch64 ADR21 overflow")};
            } else {
              const auto immlo = (pdelta & int64_t{3});
              const auto immhi = (al_shr(pdelta, int64_t{2}) & int64_t{524287});
              const auto adrp_w = (int64_t{2415919104LL} | (al_shl(immlo, int64_t{29}) | (al_shl(immhi, int64_t{5}) | rd)));
              const auto lo12 = (tva & int64_t{4095});
              const auto add_w = (int64_t{2432696320LL} | (al_shl(lo12, int64_t{10}) | (al_shl(rd, int64_t{5}) | rd)));
              const auto c2 = al_cons(al_cat(al_bytes_u32(adrp_w), al_bytes_u32(add_w)), c1);
              return xal_patch_text_a64_loop(
                tbytes,
                tlim,
                text_va,
                rel_bin,
                al_fx_add(pos, int64_t{8}),
                rend,
                base_vas,
                vas_bin,
                veneer_map,
                thresh,
                bias,
                end,
                c2,
                obj_id
              );
            }
          }
        } else {
          const auto c2 = al_cons(al_bytes_u64(tva), c1);
          return xal_patch_text_a64_loop(
            tbytes,
            tlim,
            text_va,
            rel_bin,
            al_fx_add(pos, int64_t{8}),
            rend,
            base_vas,
            vas_bin,
            veneer_map,
            thresh,
            bias,
            end,
            c2,
            obj_id
          );
        }
      }
    }
  }
}

/// Apply sorted 64-bit absolute relocations (CDATA_REL64) to a .cdata buffer.
[[nodiscard]] std::vector<AlVal> xal_patch_cdata_loop(std::string cbytes, int64_t clen, std::string rel_bin, int64_t pos, int64_t rlen, std::vector<int64_t> base_vas, std::string vas_bin, int64_t prev, XalStrlist chunks, std::string obj_id) {
  if (pos >= rlen) {
    const auto c2 = al_if((prev < clen), [&]() { return al_cons(al_sub(cbytes, prev, clen), chunks); }, [&]() { return chunks; });
    return std::vector<AlVal>{al_bytes_concat(al_reverse(c2)), nullptr};
  } else {
    const auto rel_off = al_bytes_u32_at(rel_bin, pos);
    const auto tc = al_bytes_u32_at(rel_bin, al_fx_add(pos, int64_t{4}));
    if ((rel_off < int64_t{0}) || (al_fx_add(rel_off, int64_t{8}) > clen)) {
      return std::vector<AlVal>{
        nullptr,
        al_cat("Object ", obj_id, ": CDATA_REL64 offset out of range"),
      };
    } else if (rel_off < prev) {
      return std::vector<AlVal>{
        nullptr,
        al_cat("Object ", obj_id, ": overlapping or unsorted CDATA_REL64"),
      };
    } else {
      const auto tva = xal_resolve_target(tc, base_vas, vas_bin);
      if (al_is_null(tva)) {
        return std::vector<AlVal>{
          nullptr,
          al_cat("Object ", obj_id, ": local relocation targets unallocated section"),
        };
      } else {
        const auto c1 = al_if((rel_off > prev), [&]() { return al_cons(al_sub(cbytes, prev, rel_off), chunks); }, [&]() { return chunks; });
        const auto c2 = al_cons(al_bytes_u64(tva), c1);
        return xal_patch_cdata_loop(
          cbytes,
          clen,
          rel_bin,
          al_fx_add(pos, int64_t{8}),
          rlen,
          base_vas,
          vas_bin,
          al_fx_add(rel_off, int64_t{8}),
          c2,
          obj_id
        );
      }
    }
  }
}

/// Patch a job's private .text slice using object-relative relocation offsets and the original section bases.
[[nodiscard]] std::vector<AlVal> xal_patch_job_text(std::string tb, std::string tr, int64_t rstart, int64_t rend, int64_t bias, std::vector<int64_t> bvas, std::string vas_bin, auto a64_cfg, std::string oid) {
  if (rstart == rend) {
    return std::vector<AlVal>{tb, nullptr};
  } else {
    const auto text_va = al_fx_add(al_at_c<0>(bvas), bias);
    const auto tlim = al_len(tb);
    if (al_truthy(a64_cfg)) {
      return xal_patch_text_a64_loop(
        tb,
        tlim,
        text_va,
        tr,
        rstart,
        rend,
        bvas,
        vas_bin,
        al_at_c<0>(a64_cfg),
        al_at_c<1>(a64_cfg),
        bias,
        int64_t{0},
        nullptr,
        oid
      );
    } else {
      return xal_patch_text_loop(
        tb,
        tlim,
        al_fx_add(text_va, int64_t{4}),
        tr,
        rstart,
        rend,
        bvas,
        vas_bin,
        bias,
        int64_t{0},
        nullptr,
        oid
      );
    }
  }
}

/// Patch job vec (11 slots):
/// kind=0 (whole obj): #(0 idx tb tr cb cr bvas vbin oid work-size a64-cfg)
/// kind=1 (text slice): #(1 key tb tr (vec text-bias r0 r1) nil bvas vbin oid work-size a64-cfg)
/// kind=2 (cdata only): #(2 key nil nil cb cr bvas vbin oid work-size a64-cfg)
/// Execute one relocation-patching job (whole object, split .text slice, or .cdata-only) inside a temporary arena.
[[nodiscard]] std::vector<AlVal> xal_exec_patch_job(std::vector<AlVal> job) {
  // with-arena
  const auto kind = al_at_c<0>(job);
  const auto key = al_at_c<1>(job);
  const auto bvas = al_at_c<6>(job);
  const auto vas_bin = al_at_c<7>(job);
  [[maybe_unused]] const auto _vas_check = [&]() -> AlVal {
    if ((al_len(vas_bin) & int64_t{7}) == int64_t{0}) {
      return nullptr;
    } else {
      throw std::runtime_error(al_str("Truncated u64 table"));
    }
  }();
  const auto oid = al_at_c<8>(job);
  const auto a64_cfg = al_vec_get_or(job, int64_t{10}, nullptr);
  if (kind == int64_t{0}) {
    const auto tb = al_at_c<2>(job);
    const auto tr = al_at_c<3>(job);
    const auto cb = al_at_c<4>(job);
    const auto cr = al_at_c<5>(job);
    const auto pt_res = xal_patch_job_text(
      tb,
      tr,
      int64_t{0},
      al_len(tr),
      int64_t{0},
      bvas,
      vas_bin,
      a64_cfg,
      oid
    );
    if (al_truthy(al_at_c<1>(pt_res))) {
      return std::vector<AlVal>{al_sym("err"), key, al_at_c<1>(pt_res)};
    } else {
      const auto pc_res = [&]() -> AlVal {
        if (al_len(cr) == int64_t{0}) {
          return std::vector<AlVal>{cb, nullptr};
        } else {
          return xal_patch_cdata_loop(
            cb,
            al_len(cb),
            cr,
            int64_t{0},
            al_len(cr),
            bvas,
            vas_bin,
            int64_t{0},
            nullptr,
            oid
          );
        }
      }();
      if (al_truthy(al_at_c<1>(pc_res))) {
        return std::vector<AlVal>{al_sym("err"), key, al_at_c<1>(pc_res)};
      } else {
        return std::vector<AlVal>{al_sym("ok"), key, al_cons(al_at_c<0>(pt_res), al_at_c<0>(pc_res))};
      }
    }
  } else if (kind == int64_t{1}) {
    const auto tb = al_at_c<2>(job);
    const auto tr = al_at_c<3>(job);
    const auto rng = al_at_c<4>(job);
    const auto pt_res = xal_patch_job_text(
      tb,
      tr,
      al_at_c<1>(rng),
      al_at_c<2>(rng),
      al_at_c<0>(rng),
      bvas,
      vas_bin,
      a64_cfg,
      oid
    );
    if (al_truthy(al_at_c<1>(pt_res))) {
      return std::vector<AlVal>{al_sym("err"), key, al_at_c<1>(pt_res)};
    } else {
      return std::vector<AlVal>{al_sym("ok"), key, al_at_c<0>(pt_res)};
    }
  } else {
    const auto cb = al_at_c<4>(job);
    const auto cr = al_at_c<5>(job);
    const auto pc_res = xal_patch_cdata_loop(
      cb,
      al_len(cb),
      cr,
      int64_t{0},
      al_len(cr),
      bvas,
      vas_bin,
      int64_t{0},
      nullptr,
      oid
    );
    if (al_truthy(al_at_c<1>(pc_res))) {
      return std::vector<AlVal>{al_sym("err"), key, al_at_c<1>(pc_res)};
    } else {
      return std::vector<AlVal>{al_sym("ok"), key, al_at_c<0>(pc_res)};
    }
  }
}

/// Actor worker loop receiving relocation patch jobs and returning tagged patched byte chunks until nil shutdown.
// effects: !actors
[[nodiscard]] AlVal xal_patch_worker_loop(AlPid<> parent) {
  const auto cont = [&]() -> AlVal {
    const auto xar_msg = al_recv(); // recv-match
    if (al_is_null(xar_msg)) {
      return nullptr;
    }
    const auto job = xar_msg;
    (void)(al_send(parent, al_cons(al_self(), xal_exec_patch_job(job))));
    return true;
  }();
  if (al_truthy(cont)) {
    return xal_patch_worker_loop(parent);
  } else {
    return nullptr;
  }
}

/// Coordinator loop collecting parallel relocation patch results and draining workers cleanly on completion or error.
// effects: !actors
[[nodiscard]] std::tuple<AlVal, AlVal> xal_patch_pool_loop(XalVeclist rem_jobs, int64_t pending, std::unordered_map<int64_t, AlVal> pmap, auto first_err) {
  if (pending <= int64_t{0}) {
    return std::make_tuple(pmap, first_err);
  } else {
    const auto wrap = al_recv();
    const auto wpid = al_head(wrap);
    const auto res = al_tail(wrap);
    const auto tag = al_at_c<0>(res);
    const auto key = al_at_c<1>(res);
    const auto npmap = al_if(al_eq(tag, al_sym("ok")), [&]() { return al_put(pmap, key, al_at_c<2>(res)); }, [&]() { return pmap; });
    const auto nerr = al_if((al_eq(tag, al_sym("err")) && al_is_null(first_err)), [&]() { return al_at_c<2>(res); }, [&]() { return first_err; });
    if (al_is_null(rem_jobs) || al_truthy(nerr)) {
      (void)(al_send(wpid, nullptr));
      return xal_patch_pool_loop(rem_jobs, al_fx_sub(pending, int64_t{1}), npmap, nerr);
    } else {
      (void)(al_send(wpid, al_head(rem_jobs)));
      return xal_patch_pool_loop(al_tail(rem_jobs), pending, npmap, nerr);
    }
  }
}

/// Run relocation patch jobs sequentially when workers <= 1 or only one job exists.
[[nodiscard]] std::tuple<AlVal, AlVal> xal_patch_seq_loop(XalVeclist jobs, std::unordered_map<int64_t, AlVal> pmap) {
  if (al_is_null(jobs)) {
    return std::make_tuple(pmap, nullptr);
  } else {
    const auto res = xal_exec_patch_job(al_head(jobs));
    if (al_eq(al_at_c<0>(res), al_sym("err"))) {
      return std::make_tuple(nullptr, al_at_c<2>(res));
    } else {
      return xal_patch_seq_loop(al_tail(jobs), al_put(pmap, al_at_c<1>(res), al_at_c<2>(res)));
    }
  }
}

/// Spawn n actor workers for parallel relocation patching.
// effects: !actors
[[nodiscard]] std::vector<AlPid<>> xal_spawn_patch_workers(AlPid<> parent, int64_t n, std::vector<AlPid<>> acc) {
  if (n <= int64_t{0}) {
    return acc;
  } else {
    return xal_spawn_patch_workers(
      parent,
      al_fx_sub(n, int64_t{1}),
      al_cons(al_spawn(xal_patch_worker_loop, al_list(parent)), acc)
    );
  }
}

/// Sum relocation work bytes across patch jobs to avoid actor-spawn overhead on small links.
[[nodiscard]] int64_t xal_sum_patch_work(XalVeclist jobs, int64_t acc) {
  if (al_is_null(jobs)) {
    return acc;
  } else {
    return xal_sum_patch_work(al_tail(jobs), al_fx_add(acc, al_at_c<9>(al_head(jobs))));
  }
}

/// Execute relocation patch jobs sequentially for small links (<256 KiB reloc work) or across a work-stealing LPT actor pool.
// effects: !actors
[[nodiscard]] std::tuple<AlVal, AlVal> xal_run_patch_jobs(XalVeclist jobs, int64_t workers) {
  if (al_is_null(jobs)) {
    return std::make_tuple(AlMap{}, nullptr);
  } else if ((workers <= int64_t{1}) ||
    al_is_null(al_tail(jobs)) ||
    (xal_sum_patch_work(jobs, int64_t{0}) < int64_t{262144})) {
    return xal_patch_seq_loop(jobs, {});
  } else {
    const auto sorted = xal_sort_vdesc(jobs, int64_t{9});
    const auto nw = xal_min2(workers, xal_list_len(sorted));
    const auto pids = xal_spawn_patch_workers(al_self(), nw, {});
    const auto [rem, pend] = xal_dispatch_init(pids, sorted, int64_t{0});
    return xal_patch_pool_loop(rem, pend, {}, nullptr);
  }
}

/// Split huge .text (>= 32KB rel32 = 4096 relocs) into 4 parallel slices across workers!
[[nodiscard]] XalVeclist xal_build_patch_jobs(std::vector<XalIdxobjpair> iobjs, XalIdxintmap toffs_map, XalIdxintmap gva_map, XalIdxintmap mva_map, XalIdxintmap cva_map, XalIdxstrmap vas_map, int64_t workers, auto a64_cfg, XalVeclist acc) {
  if (al_list_empty(iobjs)) {
    return al_reverse(acc);
  } else {
    const auto pair = al_head(iobjs);
    const auto idx = al_head(pair);
    const auto obj = al_tail(pair);
    const auto tr = al_at_c<11>(obj);
    const auto cr = al_at_c<12>(obj);
    const auto trlen = al_len(tr);
    const auto crlen = al_len(cr);
    const auto work = al_fx_add(trlen, crlen);
    if (work == int64_t{0}) {
      return xal_build_patch_jobs(
        al_tail(iobjs),
        toffs_map,
        gva_map,
        mva_map,
        cva_map,
        vas_map,
        workers,
        a64_cfg,
        acc
      );
    } else {
      const auto bvas = std::vector<AlVal>{
        al_fx_add(int64_t{4194304}, al_get(toffs_map, idx)),
        al_get(gva_map, idx),
        al_get(mva_map, idx),
        al_get(cva_map, idx),
      };
      const auto tb = al_at_c<3>(obj);
      const auto cb = al_at_c<6>(obj);
      const auto vbin = al_get(vas_map, idx);
      const auto oid = al_at_c<0>(obj);
      const auto basek = al_shl(idx, int64_t{3});
      const auto job_a64 = al_if(al_truthy(a64_cfg), [&]() { return std::vector<AlVal>{al_get(al_at_c<0>(a64_cfg), idx), al_at_c<1>(a64_cfg)}; }, [&]() { return nullptr; });
      if ((workers > int64_t{1}) && (trlen >= int64_t{32768})) {
        const auto tlen = al_len(tb);
        const auto q1 = (al_shr(trlen, int64_t{2}) & int64_t{-8});
        const auto q2 = (al_shr(trlen, int64_t{1}) & int64_t{-8});
        const auto q3 = (al_fx_add(q2, q1) & int64_t{-8});
        const auto r1 = xal_read_u32_at(tr, q1);
        const auto r2 = xal_read_u32_at(tr, q2);
        const auto r3 = xal_read_u32_at(tr, q3);
        const auto o1 = al_if(al_truthy(a64_cfg), [&]() { return (r1 & int64_t{536870911}); }, [&]() { return r1; });
        const auto o2 = al_if(al_truthy(a64_cfg), [&]() { return (r2 & int64_t{536870911}); }, [&]() { return r2; });
        const auto o3 = al_if(al_truthy(a64_cfg), [&]() { return (r3 & int64_t{536870911}); }, [&]() { return r3; });
        if ((o1 <= o2) && (o2 <= o3) && (o3 <= tlen)) {
          const auto j0 = std::vector<AlVal>{
            int64_t{1},
            al_fx_add(basek, int64_t{1}),
            al_sub(tb, int64_t{0}, o1),
            al_sub(tr, int64_t{0}, q1),
            std::vector<AlVal>{int64_t{0}, int64_t{0}, q1},
            nullptr,
            bvas,
            vbin,
            oid,
            q1,
            job_a64,
          };
          const auto j1 = std::vector<AlVal>{
            int64_t{1},
            al_fx_add(basek, int64_t{2}),
            al_sub(tb, o1, o2),
            al_sub(tr, q1, q2),
            std::vector<AlVal>{o1, int64_t{0}, al_fx_sub(q2, q1)},
            nullptr,
            bvas,
            vbin,
            oid,
            al_fx_sub(q2, q1),
            job_a64,
          };
          const auto j2 = std::vector<AlVal>{
            int64_t{1},
            al_fx_add(basek, int64_t{3}),
            al_sub(tb, o2, o3),
            al_sub(tr, q2, q3),
            std::vector<AlVal>{o2, int64_t{0}, al_fx_sub(q3, q2)},
            nullptr,
            bvas,
            vbin,
            oid,
            al_fx_sub(q3, q2),
            job_a64,
          };
          const auto j3 = std::vector<AlVal>{
            int64_t{1},
            al_fx_add(basek, int64_t{4}),
            al_sub(tb, o3, tlen),
            al_sub(tr, q3, trlen),
            std::vector<AlVal>{o3, int64_t{0}, al_fx_sub(trlen, q3)},
            nullptr,
            bvas,
            vbin,
            oid,
            al_fx_sub(trlen, q3),
            job_a64,
          };
          const auto a1 = al_cons(j3, al_cons(j2, al_cons(j1, al_cons(j0, acc))));
          const auto a2 = [&]() -> AlVal {
            if (crlen > int64_t{0}) {
              return al_cons(std::vector<AlVal>{
                int64_t{2},
                al_fx_add(basek, int64_t{5}),
                nullptr,
                nullptr,
                cb,
                cr,
                bvas,
                vbin,
                oid,
                crlen,
                job_a64,
              }, a1);
            } else {
              return a1;
            }
          }();
          return xal_build_patch_jobs(
            al_tail(iobjs),
            toffs_map,
            gva_map,
            mva_map,
            cva_map,
            vas_map,
            workers,
            a64_cfg,
            a2
          );
        } else {
          const auto job = std::vector<AlVal>{int64_t{0}, basek, tb, tr, cb, cr, bvas, vbin, oid, work, job_a64};
          return xal_build_patch_jobs(
            al_tail(iobjs),
            toffs_map,
            gva_map,
            mva_map,
            cva_map,
            vas_map,
            workers,
            a64_cfg,
            al_cons(job, acc)
          );
        }
      } else {
        const auto job = std::vector<AlVal>{int64_t{0}, basek, tb, tr, cb, cr, bvas, vbin, oid, work, job_a64};
        return xal_build_patch_jobs(
          al_tail(iobjs),
          toffs_map,
          gva_map,
          mva_map,
          cva_map,
          vas_map,
          workers,
          a64_cfg,
          al_cons(job, acc)
        );
      }
    }
  }
}

/// Final chunk assembly helpers (only ~250 whole-section chunks!)
/// Assemble aligned patched .text buffers (reassembling 4-way split slices) and AArch64 veneer islands in order.
[[nodiscard]] std::tuple<AlVal, AlVal> xal_emit_texts_patched(std::vector<XalIdxobjpair> iobjs, XalIdxintmap toffs_map, int64_t cur_off, std::unordered_map<int64_t, AlVal> pmap, bool is_a64, auto obj_vlists, XalStrlist chunks) {
  if (al_list_empty(iobjs)) {
    return std::make_tuple(cur_off, chunks);
  } else {
    const auto pair = al_head(iobjs);
    const auto idx = al_head(pair);
    const auto obj = al_tail(pair);
    const auto obj_off = al_get(toffs_map, idx);
    const auto pad = al_fx_sub(obj_off, cur_off);
    const auto c0 = al_if((pad > int64_t{0}), [&]() { return al_cons(al_if(is_a64, [&]() { return xal_a64_nops(pad); }, [&]() { return xal_nops(pad); }), chunks); }, [&]() { return chunks; });
    const auto basek = al_shl(idx, int64_t{3});
    const auto s0 = al_get(pmap, al_fx_add(basek, int64_t{1}));
    const auto tlen = al_len(al_at_c<3>(obj));
    const auto c1 = [&]() -> AlVal {
      if (al_truthy(s0)) {
        const auto s1 = al_get(pmap, al_fx_add(basek, int64_t{2}));
        const auto s2 = al_get(pmap, al_fx_add(basek, int64_t{3}));
        const auto s3 = al_get(pmap, al_fx_add(basek, int64_t{4}));
        return al_cons(s3, al_cons(s2, al_cons(s1, al_cons(s0, c0))));
      } else {
        const auto pr = al_get(pmap, basek);
        const auto tb = al_if(al_truthy(pr), [&]() { return al_head(pr); }, [&]() { return al_at_c<3>(obj); });
        if (tlen > int64_t{0}) {
          return al_cons(tb, c0);
        } else {
          return c0;
        }
      }
    }();
    const auto end_off = al_fx_add(obj_off, tlen);
    const auto vlist = al_and(
      is_a64,
      [&]() -> AlVal {
        return al_and(obj_vlists, [&]() -> AlVal { return al_get(obj_vlists, idx); });
      }
    );
    if (al_truthy(vlist)) {
      const auto [toff_v, c2] = xal_emit_a64_veneers(vlist, end_off, c1);
      return xal_emit_texts_patched(al_tail(iobjs), toffs_map, toff_v, pmap, is_a64, obj_vlists, c2);
    } else {
      return xal_emit_texts_patched(al_tail(iobjs), toffs_map, end_off, pmap, is_a64, obj_vlists, c1);
    }
  }
}

/// Emit x86-64 relative CALL instructions for each unit init routine followed by leave/ret in xa_init_program.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xal_emit_init_calls(XalStrlist init_syms, int64_t cur_off, XalIntmap sym_va, XalStrlist chunks) {
  if (al_is_null(init_syms)) {
    return std::make_tuple(al_fx_add(cur_off, int64_t{2}), al_cons(xal_bytes_of(sexp(int64_t{201}, int64_t{195})), chunks), nullptr);
  } else {
    const auto isym = al_head(init_syms);
    const auto tva = al_get(sym_va, isym);
    const auto rel = al_fx_sub(tva, al_fx_add(int64_t{4194304}, al_fx_add(cur_off, int64_t{5})));
    if ((rel < int64_t{-2147483648}) || (rel > int64_t{2147483647})) {
      return std::make_tuple(int64_t{0}, nullptr, al_cat("xa_init_program TEXT_REL32 overflow for ", isym));
    } else {
      return xal_emit_init_calls(
        al_tail(init_syms),
        al_fx_add(cur_off, int64_t{5}),
        sym_va,
        al_cons(al_bytes_u32(rel), al_cons(al_bytes_byte(int64_t{232}), chunks))
      );
    }
  }
}

/// Emit AArch64 BL calls (via veneers when out of range) for each unit init routine plus epilogue in xa_init_program.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xal_emit_init_calls_a64(XalStrlist init_syms, int64_t cur_off, XalIntmap sym_va, auto veneer_map, int64_t veneer_thresh, XalStrlist chunks) {
  if (al_is_null(init_syms)) {
    const auto c1 = al_cons(al_bytes_u32(int64_t{3596551104LL}), al_cons(al_bytes_u32(int64_t{2831252477LL}), al_cons(al_bytes_u32(int64_t{2432697279LL}), chunks)));
    return std::make_tuple(al_fx_add(cur_off, int64_t{12}), c1, nullptr);
  } else {
    const auto isym = al_head(init_syms);
    const auto tva = al_get(sym_va, isym);
    const auto pc = al_fx_add(int64_t{4194304}, cur_off);
    const auto raw_d = al_fx_sub(tva, pc);
    const auto abs_d = al_if((raw_d < int64_t{0}), [&]() { return al_fx_sub(int64_t{0}, raw_d); }, [&]() { return raw_d; });
    const auto use_v = (abs_d >= veneer_thresh);
    const auto eff_tva = al_if(al_truthy(use_v), [&]() { return al_and(veneer_map, [&]() -> AlVal { return al_get(veneer_map, tva); }); }, [&]() { return tva; });
    if (al_is_null(eff_tva)) {
      return std::make_tuple(int64_t{0}, nullptr, al_cat("xa_init_program AArch64 veneer missing for ", isym));
    } else {
      const auto delta = al_fx_sub(eff_tva, pc);
      if ((!((delta & int64_t{3}) == int64_t{0})) ||
        (delta < int64_t{-134217728}) ||
        (delta > int64_t{134217724})) {
        return std::make_tuple(int64_t{0}, nullptr, al_cat("xa_init_program AArch64 CALL26 overflow for ", isym));
      } else {
        const auto word = (int64_t{2483027968LL} | (al_shr(delta, int64_t{2}) & int64_t{67108863}));
        return xal_emit_init_calls_a64(
          al_tail(init_syms),
          al_fx_add(cur_off, int64_t{4}),
          sym_va,
          veneer_map,
          veneer_thresh,
          al_cons(al_bytes_u32(word), chunks)
        );
      }
    }
  }
}

/// Emit 16-byte AArch64 x16 absolute-branch veneer trampolines (movz/movk/movk/br x16) for each target VA.
[[nodiscard]] std::tuple<AlVal, AlVal> xal_emit_a64_veneers(XalIntlist tvas, int64_t cur_off, XalStrlist chunks) {
  if (al_is_null(tvas)) {
    return std::make_tuple(cur_off, chunks);
  } else {
    const auto tva = al_head(tvas);
    const auto w0 = (int64_t{3531603984LL} | al_shl((tva & int64_t{65535}), int64_t{5}));
    const auto w1 = (int64_t{4070572048LL} | al_shl((al_shr(tva, int64_t{16}) & int64_t{65535}), int64_t{5}));
    const auto w2 = (int64_t{4072669200LL} | al_shl((al_shr(tva, int64_t{32}) & int64_t{65535}), int64_t{5}));
    const auto w3 = int64_t{3592356352LL};
    const auto c1 = al_cons(al_bytes_u32(w3), al_cons(al_bytes_u32(w2), al_cons(al_bytes_u32(w1), al_cons(al_bytes_u32(w0), chunks))));
    return xal_emit_a64_veneers(al_tail(tvas), al_fx_add(cur_off, int64_t{16}), c1);
  }
}

/// Assemble 8-byte-aligned patched .cdata sections into the ELF data segment chunk list.
[[nodiscard]] std::tuple<AlVal, AlVal> xal_emit_cdatas_patched(std::vector<XalIdxobjpair> iobjs, int64_t cur_dlen, std::unordered_map<int64_t, AlVal> pmap, XalStrlist chunks) {
  if (al_list_empty(iobjs)) {
    return std::make_tuple(cur_dlen, chunks);
  } else {
    const auto pair = al_head(iobjs);
    const auto idx = al_head(pair);
    const auto obj = al_tail(pair);
    const auto basek = al_shl(idx, int64_t{3});
    const auto c_only = al_get(pmap, al_fx_add(basek, int64_t{5}));
    const auto pr = al_if(al_truthy(c_only), [&]() { return nullptr; }, [&]() { return al_get(pmap, basek); });
    const auto cb = [&]() -> AlVal {
      if (al_truthy(c_only)) {
        return c_only;
      } else if (al_truthy(pr)) {
        return al_tail(pr);
      } else {
        return al_at_c<6>(obj);
      }
    }();
    const auto clen = al_len(cb);
    const auto cdefs = al_at_c<10>(obj);
    const auto crels = al_at_c<12>(obj);
    const auto xdefs = al_at_c<15>(obj);
    if ((clen == int64_t{0}) &&
      (al_len(cdefs) == int64_t{0}) &&
      (al_len(xdefs) == int64_t{0}) &&
      (al_len(crels) == int64_t{0})) {
      return xal_emit_cdatas_patched(al_tail(iobjs), cur_dlen, pmap, chunks);
    } else {
      const auto pad = xal_align_pad(cur_dlen, int64_t{8});
      const auto c0 = al_if((pad > int64_t{0}), [&]() { return al_cons(xal_zeros(pad), chunks); }, [&]() { return chunks; });
      const auto c1 = al_if((clen > int64_t{0}), [&]() { return al_cons(cb, c0); }, [&]() { return c0; });
      return xal_emit_cdatas_patched(
        al_tail(iobjs),
        al_fx_add(cur_dlen, al_fx_add(pad, clen)),
        pmap,
        c1
      );
    }
  }
}

/// Assemble 8-byte-aligned .gdata or .mdata sections into the ELF data segment chunk list.
[[nodiscard]] std::tuple<AlVal, AlVal> xal_emit_gmdatas(std::vector<XalIdxobjpair> iobjs, int64_t byte_slot, int64_t def_slot, int64_t cur_dlen, XalStrlist chunks) {
  if (al_list_empty(iobjs)) {
    return std::make_tuple(cur_dlen, chunks);
  } else {
    const auto obj = al_tail(al_head(iobjs));
    const auto b = al_at(obj, byte_slot);
    const auto blen = al_len(b);
    const auto defs = al_at(obj, def_slot);
    if ((blen == int64_t{0}) && (al_len(defs) == int64_t{0})) {
      return xal_emit_gmdatas(al_tail(iobjs), byte_slot, def_slot, cur_dlen, chunks);
    } else {
      const auto pad = xal_align_pad(cur_dlen, int64_t{8});
      const auto c0 = al_if((pad > int64_t{0}), [&]() { return al_cons(xal_zeros(pad), chunks); }, [&]() { return chunks; });
      const auto c1 = al_if((blen > int64_t{0}), [&]() { return al_cons(b, c0); }, [&]() { return c0; });
      return xal_emit_gmdatas(
        al_tail(iobjs),
        byte_slot,
        def_slot,
        al_fx_add(cur_dlen, al_fx_add(pad, blen)),
        c1
      );
    }
  }
}

/// Sum total packed 8-byte relocation entries across all objects for link statistics.
[[nodiscard]] int64_t xal_count_rels_loop(XalVeclist objs, int64_t slot, int64_t acc) {
  if (al_is_null(objs)) {
    return acc;
  } else {
    return xal_count_rels_loop(
      al_tail(objs),
      slot,
      al_fx_add(acc, al_shr(al_len(al_at(al_head(objs), slot)), int64_t{3}))
    );
  }
}

/// Unpack one object's UNIQ_EXPORT or CAP_EXPORT binary table into a global fn -> (owner-idx . mask) map.
[[nodiscard]] XalUniqownermaskmap xal_collect_all_uexp_bin(std::string bin, int64_t pos, int64_t n, int64_t oi, XalUniqownermaskmap mp) {
  if (pos >= n) {
    return mp;
  } else {
    const auto [nm, p1] = xal_read_str_at(bin, pos);
    const auto um = xal_read_u64_at(bin, p1);
    return xal_collect_all_uexp_bin(
      bin,
      al_fx_add(p1, int64_t{8}),
      n,
      oi,
      al_put(mp, nm, al_cons(oi, um))
    );
  }
}

/// Collect all exported !unique parameter bitmasks across all linked objects.
[[nodiscard]] XalUniqownermaskmap xal_collect_all_uexp(std::vector<XalIdxobjpair> iobjs, XalUniqownermaskmap mp) {
  if (al_list_empty(iobjs)) {
    return mp;
  } else {
    const auto pair = al_head(iobjs);
    const auto oi = al_head(pair);
    const auto ue = al_at_c<16>(al_tail(pair));
    const auto ulen = al_len(ue);
    return xal_collect_all_uexp(
      al_tail(iobjs),
      al_if((ulen == int64_t{0}), [&]() { return mp; }, [&]() { return xal_collect_all_uexp_bin(ue, int64_t{0}, ulen, oi, mp); })
    );
  }
}

/// Return the base name without a trailing '$u' unchecked-entry suffix, or nil if absent.
[[nodiscard]] AlVal xal_opt_strip_u(std::string s) {
  const auto n = al_len(s);
  if ((n >= int64_t{3}) && al_string_eq_at(s, al_fx_sub(n, int64_t{2}), "$u")) {
    return al_sub(s, int64_t{0}, al_fx_sub(n, int64_t{2}));
  } else {
    return nullptr;
  }
}

/// Classify a relocation symbol as #(kind raw stripped-or-nil); closures never strip '$u' so '*$u' names cannot evade checks.
[[nodiscard]] AlVal xal_parse_rel_sym(std::string sym) {
  const auto n = al_len(sym);
  if ((n >= int64_t{5}) && al_string_eq_at(sym, int64_t{0}, "xfn:")) {
    const auto raw = al_string_downcase(al_sub(sym, int64_t{4}, n));
    return std::vector<AlVal>{al_sym("fn"), raw, xal_opt_strip_u(raw)};
  } else if ((n >= int64_t{7}) && al_string_eq_at(sym, int64_t{0}, "xa_fn_")) {
    const auto raw = al_string_downcase(al_sub(sym, int64_t{6}, n));
    return std::vector<AlVal>{al_sym("fn"), raw, xal_opt_strip_u(raw)};
  } else if ((n >= int64_t{6}) && al_string_eq_at(sym, int64_t{0}, "xclo:")) {
    return std::vector<AlVal>{
      al_sym("clo"),
      al_string_downcase(al_sub(sym, int64_t{5}, n)),
      nullptr,
    };
  } else if ((n >= int64_t{8}) && al_string_eq_at(sym, int64_t{0}, "xa_clo_")) {
    return std::vector<AlVal>{
      al_sym("clo"),
      al_string_downcase(al_sub(sym, int64_t{7}, n)),
      nullptr,
    };
  } else {
    return nullptr;
  }
}

/// Verify one candidate function name against global UNIQ_EXPORT masks and the caller's UNIQ_CHECKED set.
[[nodiscard]] AlVal xal_check_one_uniq(AlSym kind, std::string fn, int64_t oi, XalIntmap obj_uchk, XalOwnermaskmap all_uexp, XalIntmap own_uexp) {
  const auto exp_ = al_get(all_uexp, fn);
  if (al_is_null(exp_)) {
    return nullptr;
  } else if ((al_string_find(fn, "__xat_", int64_t{0}) >= int64_t{0}) &&
    al_has(own_uexp, fn) &&
    (!(al_eq(kind, al_sym("clo"))))) {
    return nullptr;
  } else if (al_eq(kind, al_sym("clo"))) {
    return al_cat("Link error: !unique function ", fn, " cannot escape as closure across .xao2");
  } else if (!(al_head(exp_) == oi)) {
    const auto want = al_tail(exp_);
    const auto got = al_get(obj_uchk, fn);
    if (al_truthy(got) && (got == want)) {
      return nullptr;
    } else {
      return al_cat("Link error: cross-unit !unique contract mismatch for ", fn);
    }
  } else {
    return nullptr;
  }
}

/// Enforce that no !unique function escapes as a cross-unit closure and that every cross-unit caller matches UNIQ_EXPORT.
[[nodiscard]] AlVal xal_check_obj_uniq_rels(std::string rbin, int64_t pos, int64_t n, int64_t oi, XalIntmap obj_uchk, XalOwnermaskmap all_uexp, XalIntmap own_uexp) {
  if (pos >= n) {
    return nullptr;
  } else {
    const auto [sym, npos] = xal_read_str_at(rbin, pos);
    const auto parsed = xal_parse_rel_sym(sym);
    if (al_is_null(parsed)) {
      return xal_check_obj_uniq_rels(rbin, npos, n, oi, obj_uchk, all_uexp, own_uexp);
    } else {
      const auto kind = al_at_c<0>(parsed);
      const auto raw = al_at_c<1>(parsed);
      const auto alt = al_at_c<2>(parsed);
      const auto e1 = xal_check_one_uniq(kind, raw, oi, obj_uchk, all_uexp, own_uexp);
      if (al_truthy(e1)) {
        return e1;
      } else {
        const auto e2 = al_if(al_truthy(alt), [&]() { return xal_check_one_uniq(kind, alt, oi, obj_uchk, all_uexp, own_uexp); }, [&]() { return nullptr; });
        if (al_truthy(e2)) {
          return e2;
        } else {
          return xal_check_obj_uniq_rels(rbin, npos, n, oi, obj_uchk, all_uexp, own_uexp);
        }
      }
    }
  }
}

/// Full XIF1 `abi-entry` link check (worker alias owners and the shape of every relocation against one), owned by the
/// W13-C shard xa-xao-abi-entry-verify-links; returns the first diagnostic or nil.
[[nodiscard]] AlVal xal_verify_abi_rels(std::vector<XalIdxobjpair> iobjs, bool is_a64) {
  return xa_xao_abi_entry_verify_links(iobjs, is_a64);
}

/// Verify !unique contract consistency for every object's external relocations.
[[nodiscard]] AlVal xal_verify_uniq_links_loop(std::vector<XalIdxobjpair> iobjs, XalOwnermaskmap all_uexp) {
  if (al_list_empty(iobjs)) {
    return nullptr;
  } else {
    const auto pair = al_head(iobjs);
    const auto oi = al_head(pair);
    const auto obj = al_tail(pair);
    const auto rbin = al_at_c<13>(obj);
    const auto rlen = al_len(rbin);
    if (rlen == int64_t{0}) {
      return xal_verify_uniq_links_loop(al_tail(iobjs), all_uexp);
    } else {
      const auto obj_uchk = xal_unpack_u64_map(al_at_c<17>(obj));
      const auto err = xal_check_obj_uniq_rels(
        rbin,
        int64_t{0},
        rlen,
        oi,
        obj_uchk,
        all_uexp,
        xal_unpack_u64_map(al_at_c<16>(obj))
      );
      if (al_truthy(err)) {
        return err;
      } else {
        return xal_verify_uniq_links_loop(al_tail(iobjs), all_uexp);
      }
    }
  }
}

/// Run cross-unit !unique contract and non-escaping closure verification across all linked XaoObjects.
[[nodiscard]] AlVal xal_verify_uniq_links(std::vector<XalIdxobjpair> iobjs) {
  // with-arena
  const auto all_uexp = xal_collect_all_uexp(iobjs, AlMap{});
  if (al_len(all_uexp) == int64_t{0}) {
    return nullptr;
  } else {
    return xal_verify_uniq_links_loop(iobjs, all_uexp);
  }
}

/// Aggregate all CAP_EXPORT masks plus global EFF_ESCAPE and PURE_IND_CALL flags across all linked objects.
[[nodiscard]] std::vector<AlVal> xal_collect_cap_info(std::vector<XalIdxobjpair> iobjs, XalUniqownermaskmap all_cexp, bool any_ee, bool any_pic) {
  if (al_list_empty(iobjs)) {
    return std::vector<AlVal>{all_cexp, any_ee, any_pic};
  } else {
    const auto pair = al_head(iobjs);
    const auto oi = al_head(pair);
    const auto obj = al_tail(pair);
    const auto ce = al_at_c<18>(obj);
    const auto clen = al_len(ce);
    const XalUniqownermaskmap nce = al_if((clen == int64_t{0}), [&]() { return all_cexp; }, [&]() { return xal_collect_all_uexp_bin(ce, int64_t{0}, clen, oi, all_cexp); });
    const auto nee = al_or(any_ee, [&]() -> AlVal { return al_at_c<20>(obj); });
    const auto npic = al_or(any_pic, [&]() -> AlVal { return al_at_c<21>(obj); });
    return xal_collect_cap_info(al_tail(iobjs), nce, al_truthy(nee), al_truthy(npic));
  }
}

/// Verify one external call or closure reference against the global CAP_EXPORT masks. A cross-unit reference must
/// carry the target's exact mask in CAP_CHECKED (the unit was compiled against it, so the effect was charged), and a
/// CAP_CHECKED word built from undefined bits fails closed before any ownership test. Whether a closure escapes is
/// the compiler's per-unit decision, exported as EFF_ESCAPE for the global EFF_ESCAPE/PURE_IND_CALL rule: a closure
/// passed to a typed-effect `(fn ... eff)` parameter or used as a `spawn` target is charged to its caller like a
/// direct call (the callee flags any escape of it), so it needs neither EFF_ESCAPE nor !dyn, exactly as in a
/// whole-program build. An effectful closure taken without a CAP_CHECKED entry or EFF_ESCAPE flag is an unaccounted
/// escape and fails closed.
[[nodiscard]] AlVal xal_check_one_cap(AlSym kind, std::string fn, int64_t oi, bool obj_ee, XalIntmap obj_cchk, XalOwnermaskmap all_cexp, XalIntmap own_cexp) {
  const auto exp_ = al_get(all_cexp, fn);
  const auto raw = al_get(obj_cchk, fn);
  if ((!al_is_null(raw)) && (!al_truthy(xal_cchk_mask_valid_p(raw)))) {
    return al_cat("Link error: invalid CAP_CHECKED mask for ", fn);
  } else if (al_is_null(exp_) || (al_head(exp_) == oi)) {
    return nullptr;
  } else if ((al_string_find(fn, "__xat_", int64_t{0}) >= int64_t{0}) && al_has(own_cexp, fn)) {
    return nullptr;
  } else {
    const auto cmask = al_tail(exp_);
    const auto got = al_if(al_is_null(raw), [&]() { return nullptr; }, [&]() { return (raw & int64_t{65535}); });
    if (al_equal(got, cmask)) {
      return nullptr;
    } else if (al_eq(kind, al_sym("clo")) && al_is_null(got) && (!obj_ee) && (cmask > int64_t{0})) {
      return al_cat("Link error: effectful function ", fn, " cannot escape as closure across .xao2 without !dyn");
    } else {
      return al_cat("Link error: cross-unit capability mismatch for ", fn);
    }
  }
}

/// Verify cross-unit capability masks and reject effectful closure escapes without !dyn.
[[nodiscard]] AlVal xal_check_obj_cap_rels(std::string rbin, int64_t pos, int64_t n, int64_t oi, bool obj_ee, XalIntmap obj_cchk, XalOwnermaskmap all_cexp, XalIntmap own_cexp) {
  if (pos >= n) {
    return nullptr;
  } else {
    const auto [sym, npos] = xal_read_str_at(rbin, pos);
    const auto parsed = xal_parse_rel_sym(sym);
    if (al_is_null(parsed)) {
      return xal_check_obj_cap_rels(rbin, npos, n, oi, obj_ee, obj_cchk, all_cexp, own_cexp);
    } else {
      const auto kind = al_at_c<0>(parsed);
      const auto raw = al_at_c<1>(parsed);
      const auto alt = al_at_c<2>(parsed);
      const auto e1 = xal_check_one_cap(kind, raw, oi, obj_ee, obj_cchk, all_cexp, own_cexp);
      if (al_truthy(e1)) {
        return e1;
      } else {
        const auto e2 = al_if(al_truthy(alt), [&]() { return xal_check_one_cap(kind, alt, oi, obj_ee, obj_cchk, all_cexp, own_cexp); }, [&]() { return nullptr; });
        if (al_truthy(e2)) {
          return e2;
        } else {
          return xal_check_obj_cap_rels(rbin, npos, n, oi, obj_ee, obj_cchk, all_cexp, own_cexp);
        }
      }
    }
  }
}

/// Verify capability contract consistency for every object's external relocations.
[[nodiscard]] AlVal xal_verify_cap_links_loop(std::vector<XalIdxobjpair> iobjs, XalOwnermaskmap all_cexp) {
  if (al_list_empty(iobjs)) {
    return nullptr;
  } else {
    const auto pair = al_head(iobjs);
    const auto oi = al_head(pair);
    const auto obj = al_tail(pair);
    const auto rbin = al_at_c<13>(obj);
    const auto rlen = al_len(rbin);
    if (rlen == int64_t{0}) {
      return xal_verify_cap_links_loop(al_tail(iobjs), all_cexp);
    } else {
      const auto obj_ee = al_at_c<20>(obj);
      const auto obj_cchk = xal_unpack_u64_map(al_at_c<19>(obj));
      const auto err = xal_check_obj_cap_rels(
        rbin,
        int64_t{0},
        rlen,
        oi,
        al_truthy(obj_ee),
        obj_cchk,
        all_cexp,
        xal_unpack_u64_map(al_at_c<18>(obj))
      );
      if (al_truthy(err)) {
        return err;
      } else {
        return xal_verify_cap_links_loop(al_tail(iobjs), all_cexp);
      }
    }
  }
}

/// Enforce cross-unit static capability safety, rejecting pure dynamic closure calls combined with escaping effectful closures.
[[nodiscard]] AlVal xal_verify_cap_links(std::vector<XalIdxobjpair> iobjs) {
  // with-arena
  const auto info = xal_collect_cap_info(iobjs, AlMap{}, false, false);
  const auto all_cexp = al_at_c<0>(info);
  const auto any_ee = al_at_c<1>(info);
  const auto any_pic = al_at_c<2>(info);
  if (al_truthy(any_ee) && al_truthy(any_pic)) {
    return "Link error: cannot link pure dynamic closure call with escaping effectful closure";
  } else if (al_len(all_cexp) == int64_t{0}) {
    return nullptr;
  } else {
    return xal_verify_cap_links_loop(iobjs, all_cexp);
  }
}

/// Main Linker Entry: returns (values stats-vec err-or-nil)
/// stats-vec: #(out-elf elf-bytes code-bytes data-bytes bss-bytes symbols exports rel32 rel64)
/// Link XaoObjects into an ELF64 executable using explicit veneer threshold and optional preflight output staging info.
// effects: (!fs !exec !actors !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xal_link_xao_objects_with_thresh_staged(XalVeclist objs, std::string out_elf, int64_t bss_size, int64_t workers, int64_t veneer_thresh, auto stage_info) {
  if (al_is_null(objs)) {
    return std::make_tuple(nullptr, "Cannot link empty object list");
  } else if ((bss_size < int64_t{0}) || (bss_size > int64_t{268435456})) {
    return std::make_tuple(nullptr, "Invalid bss-size (must be 0..268435456)");
  } else if ((workers < int64_t{0}) || (workers > int64_t{64})) {
    return std::make_tuple(nullptr, "Invalid workers (must be 0..64)");
  } else {
    return xal_let_chain(
      nullptr,
      (bind_ok(is_a64(arch_err), xal_detect_arch(objs)))(iobjs(xal_idx_list(objs, int64_t{0}, {})), fail_if(
        al_or(
          xal_check_dup_syms(iobjs),
          [&]() -> AlVal {
            return al_or(
              xal_verify_uniq_links(iobjs),
              [&]() -> AlVal {
                return al_or(
                  xal_verify_abi_rels(iobjs, al_truthy(is_a64)),
                  [&]() -> AlVal {
                    return al_or(
                      xal_verify_borrow_links(iobjs),
                      [&]() -> AlVal {
                        return xal_verify_cap_links(iobjs);
                      }
                    );
                  }
                );
              }
            );
          }
        )
      ), tlay(xal_p1_layout_text(iobjs, al_truthy(is_a64), veneer_thresh)), fail_if(al_at_c<12>(tlay)), toffs_map(al_at_c<0>(tlay)), init_syms(al_at_c<1>(tlay)), init_off(al_at_c<2>(tlay)), sym_va1(al_at_c<4>(tlay)), rt_iobjs(al_at_c<5>(tlay)), nonrt_iobjs(al_at_c<6>(tlay)), obj_vmaps(al_at_c<7>(tlay)), obj_vlists(al_at_c<8>(tlay)), init_vmap(al_at_c<9>(tlay)), init_vlist(al_at_c<10>(tlay)), codeend(al_at_c<11>(tlay)), dataoff(al_if(al_truthy(is_a64), [&]() { return (al_fx_add(codeend, int64_t{65535}) & int64_t{-65536}); }, [&]() { return xal_page_align_4096(codeend); })), datavaddr(al_fx_add(int64_t{4194304}, dataoff)), a64_cfg(al_if(al_truthy(is_a64), [&]() { return std::vector<AlVal>{obj_vmaps, veneer_thresh}; }, [&]() { return nullptr; })), bind_ok(
        d1(sym_va2, cva_map1, err2),
        xal_p1_cdata(rt_iobjs, int64_t{0}, datavaddr, sym_va1, AlMap{})
      ), d1a(al_fx_add(d1, xal_align_pad(d1, int64_t{8}))), const_start_va(al_fx_add(datavaddr, d1a)), sv2b(al_put(al_put(sym_va2, "xa_user_globals_start", const_start_va), "xa_const_globals_start", const_start_va)), bind_ok(
        d2(sym_va3, gva_map, err3),
        xal_p1_gmdata_start(
          iobjs,
          std::vector<AlVal>{int64_t{4}, int64_t{8}, "GDATA_DEF"},
          d1a,
          datavaddr,
          sv2b
        )
      ), d2a(al_fx_add(d2, xal_align_pad(d2, int64_t{8}))), const_end_va(al_fx_add(datavaddr, d2a)), sv3b(al_put(al_put(sym_va3, "xa_const_globals_end", const_end_va), "xa_mut_globals_start", const_end_va)), bind_ok(
        d3(sym_va4, mva_map, err4),
        xal_p1_gmdata_start(
          iobjs,
          std::vector<AlVal>{int64_t{5}, int64_t{9}, "MDATA_DEF"},
          d2a,
          datavaddr,
          sv3b
        )
      ), d3a(al_fx_add(d3, xal_align_pad(d3, int64_t{8}))), mut_end_va(al_fx_add(datavaddr, d3a)), sv4b(al_put(al_put(sym_va4, "xa_mut_globals_end", mut_end_va), "xa_user_globals_end", mut_end_va)), bind_ok(
        d4(sym_va5, cva_map, err5),
        xal_p1_cdata(nonrt_iobjs, d3a, datavaddr, sv4b, cva_map1)
      ), [&]() -> AlVal {
        const auto [n_btbl, has_bt_ext, fast_bt_bytes] = xal_collect_btbl_fast(iobjs, cva_map, toffs_map, al_truthy(is_a64), obj_vlists);
        return nullptr;
      }(), has_btbl((n_btbl > int64_t{0})), [&]() -> AlVal {
        const auto [n_exps, dups, has_ext, fast_exp_bytes] = xal_collect_exps_fast(iobjs, cva_map, al_truthy(has_btbl));
        return nullptr;
      }(), d4a(al_fx_add(d4, xal_align_pad(d4, int64_t{8}))), sv5b(al_put(sym_va5, "xa_exports_table", al_fx_add(datavaddr, d4a))), exp_tbl_bytes(al_fx_add(al_fx_mul(al_fx_add(n_exps, int64_t{1}), int64_t{24}), al_if(al_truthy(has_btbl), [&]() { return al_fx_mul(al_fx_add(n_btbl, int64_t{1}), int64_t{24}); }, [&]() { return int64_t{0}; }))), d5(al_fx_add(d4a, exp_tbl_bytes)), d5a(al_fx_add(d5, xal_align_pad(d5, int64_t{8}))), need_prof((!(al_truthy(al_get(sv5b, "xa_prof_table"))))), sv5c(al_if(al_truthy(need_prof), [&]() { return al_put(sv5b, "xa_prof_table", al_fx_add(datavaddr, d5a)); }, [&]() { return sv5b; })), datasz(al_if(al_truthy(need_prof), [&]() { return al_fx_add(d5a, int64_t{8}); }, [&]() { return d5a; })), bsspad(xal_align_pad(datasz, int64_t{8})), sym_va0(al_put(sv5c, "xa_bss_base", al_fx_add(datavaddr, al_fx_add(datasz, bsspad)))), dmemsz(al_fx_add(datasz, al_fx_add(bsspad, bss_size))), start_va(al_get(sym_va0, "_start")), fail_when(al_is_null(start_va), "Missing entry symbol '_start'"), [&]() -> AlVal {
        const auto [vas_map0, mm1, mr1, miss_iobjs] = xal_resolve_all_objs(iobjs, sym_va0);
        return nullptr;
      }(), [&]() -> AlVal {
        const auto [mm1e0, mr1e0] = [&]() -> std::tuple<AlVal, AlVal> {
          if (al_truthy(has_ext)) {
            return xal_collect_ext_exp_all(iobjs, cva_map, sym_va0, mm1, mr1);
          } else {
            return std::make_tuple(mm1, mr1);
          }
        }();
        return nullptr;
      }(), [&]() -> AlVal {
        const auto [mm1e, mr1e] = [&]() -> std::tuple<AlVal, AlVal> {
          if (al_truthy(has_bt_ext)) {
            return xal_collect_ext_btbl_all(iobjs, cva_map, sym_va0, mm1e0, mr1e0);
          } else {
            return std::make_tuple(mm1e0, mr1e0);
          }
        }();
        return nullptr;
      }(), need_lazy(((!al_is_null(mr1e)) && xal_has_xclo_sym(mr1e))), sym_va(al_if(al_truthy(need_lazy), [&]() { return xal_resolve_lazy_xclo(iobjs, cva_map, mm1e, sym_va0); }, [&]() { return sym_va0; })), [&]() -> AlVal {
        const auto [vas_map, mm2, mr2] = [&]() -> std::tuple<AlVal, AlVal, AlVal> {
          if (al_truthy(need_lazy)) {
            return xal_reresolve_missed_objs(miss_iobjs, sym_va, vas_map0, AlMap{}, nullptr);
          } else {
            return std::make_tuple(vas_map0, mm1, mr1);
          }
        }();
        return nullptr;
      }(), [&]() -> AlVal {
        const auto [mm3, mr3] = xal_check_sym_list(init_syms, sym_va, mm2, mr2);
        return nullptr;
      }(), [&]() -> AlVal {
        const auto [pub_exp_bytes, mm4a, mr4a] = [&]() -> std::tuple<AlVal, AlVal, AlVal> {
          if (al_truthy(fast_exp_bytes)) {
            return std::make_tuple(fast_exp_bytes, mm3, mr3);
          } else {
            return xal_build_exps_slow(
              iobjs,
              std::vector<AlVal>{cva_map, dups, has_btbl},
              sym_va,
              mm3,
              mr3
            );
          }
        }();
        return nullptr;
      }(), [&]() -> AlVal {
        const auto [bt_bytes, _mm4, mr4] = [&]() -> std::tuple<AlVal, AlVal, AlVal> {
          if (!al_truthy(has_btbl)) {
            return std::make_tuple("", mm4a, mr4a);
          } else if (al_truthy(fast_bt_bytes)) {
            return std::make_tuple(fast_bt_bytes, mm4a, mr4a);
          } else {
            return xal_build_btbl_slow(
              iobjs,
              std::vector<AlVal>{cva_map, toffs_map, is_a64, obj_vlists},
              sym_va,
              mm4a,
              mr4a
            );
          }
        }();
        return nullptr;
      }(), fail_when(mr4, xal_format_missing(al_reverse(mr4))), elf_tables(al_cons(pub_exp_bytes, bt_bytes)), pjobs(
        xal_build_patch_jobs(
          iobjs,
          toffs_map,
          gva_map,
          mva_map,
          cva_map,
          vas_map,
          workers,
          a64_cfg,
          nullptr
        )
      ), bind_ok(pmap(perr), xal_run_patch_jobs(pjobs, workers))),
      xal_link_emit_elf64(
        std::vector<AlVal>{
          start_va,
          codeend,
          dataoff,
          datavaddr,
          datasz,
          dmemsz,
          iobjs,
          toffs_map,
          pmap,
          init_off,
          init_syms,
          sym_va,
          rt_iobjs,
          nonrt_iobjs,
          elf_tables,
          n_exps,
          need_prof,
          objs,
          bss_size,
          out_elf,
          is_a64,
          obj_vlists,
          init_vmap,
          init_vlist,
          veneer_thresh,
          stage_info,
        }
      )
    );
  }
}

/// Link XaoObjects into an ELF64 executable (verify arch/!unique/caps, Pass 1 layout, lazy xclo, Pass 2 parallel patch, emit).
// effects: (!fs !exec !actors !try)
[[nodiscard]] AlVal xal_link_xao_objects_with_thresh(auto objs, auto out_elf, auto bss_size, auto workers, auto veneer_thresh) {
  return xal_link_xao_objects_with_thresh_staged(
    al_narrow<XalVeclist>(objs),
    al_narrow<std::string>(out_elf),
    al_narrow<int64_t>(bss_size),
    al_narrow<int64_t>(workers),
    al_narrow<int64_t>(veneer_thresh),
    nullptr
  );
}

/// Link XaoObjects into an ELF64 executable using the default 128 MiB AArch64 veneer threshold and optional preflight staging.
// effects: (!fs !exec !actors !try)
[[nodiscard]] AlVal xal_link_xao_objects_staged(auto objs, auto out_elf, auto bss_size, auto workers, auto stage_info) {
  return xal_link_xao_objects_with_thresh_staged(
    al_narrow<XalVeclist>(objs),
    al_narrow<std::string>(out_elf),
    al_narrow<int64_t>(bss_size),
    al_narrow<int64_t>(workers),
    int64_t{134217728},
    stage_info
  );
}

/// Link XaoObjects into an ELF64 executable using the default 128 MiB AArch64 veneer threshold.
// effects: (!fs !exec !actors !try)
[[nodiscard]] AlVal xal_link_xao_objects(XalVeclist objs, std::string out_elf, int64_t bss_size, int64_t workers) {
  return xal_link_xao_objects_with_thresh_staged(
    objs,
    out_elf,
    bss_size,
    workers,
    int64_t{134217728},
    nullptr
  );
}

/// Concatenate ELF64 headers, patched .text, synthesized xa_init_program, .data segments, and atomically publish the binary.
// effects: (!fs !exec !try)
[[nodiscard]] AlVal xal_link_emit_elf64(std::vector<AlVal> st) {
  return xal_let_chain(
    nullptr,
    start_va(al_at_c<0>(st))(codeend(al_at_c<1>(st)), dataoff(al_at_c<2>(st)), datavaddr(al_at_c<3>(st)), datasz(al_at_c<4>(st)), dmemsz(al_at_c<5>(st)), iobjs(al_at_c<6>(st)), toffs_map(al_at_c<7>(st)), pmap(al_at_c<8>(st)), init_off(al_at_c<9>(st)), init_syms(al_at_c<10>(st)), sym_va(al_at_c<11>(st)), rt_iobjs(al_at_c<12>(st)), nonrt_iobjs(al_at_c<13>(st)), tables(al_at_c<14>(st)), n_exps(al_at_c<15>(st)), need_prof(al_at_c<16>(st)), objs(al_at_c<17>(st)), bss_size(al_at_c<18>(st)), out_elf(al_at_c<19>(st)), is_a64(al_at_c<20>(st)), obj_vlists(al_at_c<21>(st)), init_vmap(al_at_c<22>(st)), init_vlist(al_at_c<23>(st)), veneer_thresh(al_at_c<24>(st)), stage_info(al_if((al_len(st) > int64_t{25}), [&]() { return al_at_c<25>(st); }, [&]() { return nullptr; })), palign((al_truthy(is_a64) ? int64_t{65536} : int64_t{4096})), ehdr(xal_pack_ehdr_arch(start_va, al_truthy(is_a64))), pht(xal_pack_phdr_align(int64_t{5}, int64_t{0}, int64_t{4194304}, codeend, codeend, palign)), phd(xal_pack_phdr_align(int64_t{6}, dataoff, datavaddr, datasz, dmemsz, palign)), ch0(al_list(phd, pht, ehdr)), [&]() -> AlVal {
      const auto [toff1, ch1] = xal_emit_texts_patched(
        iobjs,
        toffs_map,
        int64_t{176},
        pmap,
        al_truthy(is_a64),
        obj_vlists,
        ch0
      );
      return nullptr;
    }(), ipad(al_fx_sub(init_off, toff1)), ch2(al_if((ipad > int64_t{0}), [&]() { return al_cons(al_if(al_truthy(is_a64), [&]() { return xal_a64_nops(ipad); }, [&]() { return xal_nops(ipad); }), ch1); }, [&]() { return ch1; })), ch3(
      [&]() -> AlVal {
        if (al_truthy(is_a64)) {
          return al_cons(al_bytes_u32(int64_t{2835382271LL}), al_cons(al_bytes_u32(int64_t{3506455551LL}), al_cons(al_bytes_u32(int64_t{2432697341LL}), al_cons(al_bytes_u32(int64_t{2847898621LL}), ch2))));
        } else {
          return al_cons(xal_bytes_of(
            sexp(
              int64_t{85},
              int64_t{72},
              int64_t{137},
              int64_t{229},
              int64_t{106},
              int64_t{0},
              int64_t{106},
              int64_t{0}
            )
          ), ch2);
        }
      }()
    ), bind_ok(
      toff2a(ch4a, err_i),
      [&]() -> AlVal {
        if (al_truthy(is_a64)) {
          return xal_emit_init_calls_a64(
            init_syms,
            al_fx_add(init_off, int64_t{16}),
            sym_va,
            init_vmap,
            veneer_thresh,
            ch3
          );
        } else {
          return xal_emit_init_calls(init_syms, al_fx_add(init_off, int64_t{8}), sym_va, ch3);
        }
      }()
    ), [&]() -> AlVal {
      const auto [toff2, ch4] = [&]() -> std::tuple<AlVal, AlVal> {
        if (al_truthy(is_a64) && al_truthy(init_vlist)) {
          return xal_emit_a64_veneers(init_vlist, toff2a, ch4a);
        } else {
          return std::make_tuple(toff2a, ch4a);
        }
      }();
      return nullptr;
    }(), ppad(al_fx_sub(dataoff, toff2)), ch5(al_if((ppad > int64_t{0}), [&]() { return al_cons(xal_zeros(ppad), ch4); }, [&]() { return ch4; })), [&]() -> AlVal {
      const auto [dl1, ch6] = xal_emit_cdatas_patched(rt_iobjs, int64_t{0}, pmap, ch5);
      return nullptr;
    }(), gp0(xal_align_pad(dl1, int64_t{8})), ch6a(al_if((gp0 > int64_t{0}), [&]() { return al_cons(xal_zeros(gp0), ch6); }, [&]() { return ch6; })), [&]() -> AlVal {
      const auto [dl2, ch7] = xal_emit_gmdatas(iobjs, int64_t{4}, int64_t{8}, al_fx_add(dl1, gp0), ch6a);
      return nullptr;
    }(), mp0(xal_align_pad(dl2, int64_t{8})), ch7a(al_if((mp0 > int64_t{0}), [&]() { return al_cons(xal_zeros(mp0), ch7); }, [&]() { return ch7; })), [&]() -> AlVal {
      const auto [dl3, ch8] = xal_emit_gmdatas(iobjs, int64_t{5}, int64_t{9}, al_fx_add(dl2, mp0), ch7a);
      return nullptr;
    }(), np0(xal_align_pad(dl3, int64_t{8})), ch8a(al_if((np0 > int64_t{0}), [&]() { return al_cons(xal_zeros(np0), ch8); }, [&]() { return ch8; })), [&]() -> AlVal {
      const auto [dl4, ch9] = xal_emit_cdatas_patched(nonrt_iobjs, al_fx_add(dl3, np0), pmap, ch8a);
      return nullptr;
    }(), ep0(xal_align_pad(dl4, int64_t{8})), ch9a(al_if((ep0 > int64_t{0}), [&]() { return al_cons(xal_zeros(ep0), ch9); }, [&]() { return ch9; })), ch10(al_cons(al_tail(tables), al_cons(al_head(tables), ch9a))), dl5(al_fx_add(dl4, al_fx_add(ep0, al_fx_add(al_len(al_head(tables)), al_len(al_tail(tables)))))), pp1(xal_align_pad(dl5, int64_t{8})), ch10a(al_if((pp1 > int64_t{0}), [&]() { return al_cons(xal_zeros(pp1), ch10); }, [&]() { return ch10; })), ch11(al_if(al_truthy(need_prof), [&]() { return al_cons(al_bytes_u64(int64_t{0}), ch10a); }, [&]() { return ch10a; })), elf_bytes(al_bytes_concat(al_reverse(ch11))), n_rel32(al_fx_add(xal_count_rels_loop(objs, int64_t{11}, int64_t{0}), xal_list_len(init_syms))), n_rel64(al_fx_add(xal_count_rels_loop(objs, int64_t{12}, int64_t{0}), al_fx_mul(n_exps, int64_t{2})))),
    [&]() -> AlVal {
      if (!(al_len(elf_bytes) == al_fx_add(dataoff, datasz))) {
        return al_values(nullptr, "Internal ELF64 size mismatch");
      } else if (al_truthy(xal_publish_elf_with_stage(elf_bytes, out_elf, stage_info))) {
        return al_values(std::vector<AlVal>{
          out_elf,
          al_len(elf_bytes),
          al_fx_sub(codeend, int64_t{176}),
          datasz,
          bss_size,
          al_len(sym_va),
          n_exps,
          n_rel32,
          n_rel64,
        }, nullptr);
      } else {
        return al_values(nullptr, al_cat("Failed to write ELF64 atomically to ", out_elf));
      }
    }()
  );
}

/// Read a little-endian unsigned 16-bit integer from `bs` at byte offset `off`.
// local
[[nodiscard]] int64_t xal_elf_u16le(std::string bs, int64_t off) {
  return (al_at(bs, off) | al_shl(al_at(bs, al_fx_add(off, int64_t{1})), int64_t{8}));
}

/// Read a little-endian unsigned 64-bit integer from `bs` at byte offset `off`, returning -1 when >= 2^60
/// so hostile high-bit ELF64 offsets/sizes fail closed instead of wrapping in 61-bit fixnum arithmetic.
// local
[[nodiscard]] int64_t xal_elf_u64le(std::string bs, int64_t off) {
  const auto hi = xal_u32_le(bs, al_fx_add(off, int64_t{4}));
  if (hi >= int64_t{268435456}) {
    return int64_t{-1};
  } else {
    return (xal_u32_le(bs, off) | al_shl(hi, int64_t{32}));
  }
}

/// True when the NUL-terminated `.shstrtab` entry at `pos` (bounded by `lim`) equals `".bss"`.
// local
[[nodiscard]] bool xal_elf_shstr_eq_bss_p(std::string bs, int64_t pos, int64_t lim) {
  return ((pos >= int64_t{0}) &&
    (al_fx_add(pos, int64_t{5}) <= lim) &&
    (al_at(bs, pos) == int64_t{46}) &&
    (al_at(bs, al_fx_add(pos, int64_t{1})) == int64_t{98}) &&
    (al_at(bs, al_fx_add(pos, int64_t{2})) == int64_t{115}) &&
    (al_at(bs, al_fx_add(pos, int64_t{3})) == int64_t{115}) &&
    (al_at(bs, al_fx_add(pos, int64_t{4})) == int64_t{0}));
}

/// Scan section headers `i..shnum-1` for the `SHT_NOBITS` (8) `".bss"` section, returning its byte offset or -1.
// local
[[nodiscard]] int64_t xal_elf_find_bss_shdr_loop(std::string bs, int64_t shoff, int64_t i, int64_t shnum, int64_t str_off, int64_t str_end) {
  if (i >= shnum) {
    return int64_t{-1};
  } else {
    const auto hdr = al_fx_add(shoff, al_fx_mul(i, int64_t{64}));
    const auto sh_name = xal_u32_le(bs, hdr);
    const auto sh_type = xal_u32_le(bs, al_fx_add(hdr, int64_t{4}));
    if ((sh_type == int64_t{8}) &&
      xal_elf_shstr_eq_bss_p(bs, al_fx_add(str_off, sh_name), str_end)) {
      return hdr;
    } else {
      return xal_elf_find_bss_shdr_loop(bs, shoff, al_fx_add(i, int64_t{1}), shnum, str_off, str_end);
    }
  }
}

/// Locate the `.bss` `Elf64_Shdr` byte offset via `e_shoff` and `e_shstrndx`, returning -1 if absent or invalid.
// local
[[nodiscard]] int64_t xal_elf_find_bss_shdr(std::string bs) {
  const auto n = al_len(bs);
  if (n < int64_t{176}) {
    return int64_t{-1};
  } else {
    const auto shoff = xal_elf_u64le(bs, int64_t{40});
    const auto shent = xal_elf_u16le(bs, int64_t{58});
    const auto shnum = xal_elf_u16le(bs, int64_t{60});
    const auto shstr = xal_elf_u16le(bs, int64_t{62});
    const auto tbl_sz = al_fx_mul(shnum, int64_t{64});
    if ((!(shent == int64_t{64})) ||
      (shnum <= int64_t{0}) ||
      (shstr >= shnum) ||
      (shoff < int64_t{176}) ||
      (shoff > al_fx_sub(n, tbl_sz))) {
      return int64_t{-1};
    } else {
      const auto shstr_hdr = al_fx_add(shoff, al_fx_mul(shstr, int64_t{64}));
      const auto str_type = xal_u32_le(bs, al_fx_add(shstr_hdr, int64_t{4}));
      const auto str_off = xal_elf_u64le(bs, al_fx_add(shstr_hdr, int64_t{24}));
      const auto str_sz = xal_elf_u64le(bs, al_fx_add(shstr_hdr, int64_t{32}));
      if ((!(str_type == int64_t{3})) ||
        (str_off < int64_t{0}) ||
        (str_sz < int64_t{0}) ||
        (str_off > n) ||
        (str_sz > al_fx_sub(n, str_off))) {
        return int64_t{-1};
      } else {
        return xal_elf_find_bss_shdr_loop(
          bs,
          shoff,
          int64_t{0},
          shnum,
          str_off,
          al_fx_add(str_off, str_sz)
        );
      }
    }
  }
}

/// True when `bs` begins with a valid little-endian ELF64 header and RW `PT_LOAD` at offset 120.
// local
[[nodiscard]] bool xal_elf64_rw_hdr_ok_p(std::string bs) {
  return ((al_len(bs) >= int64_t{176}) &&
    (al_at_c<0>(bs) == int64_t{127}) &&
    (al_at_c<1>(bs) == int64_t{69}) &&
    (al_at_c<2>(bs) == int64_t{76}) &&
    (al_at_c<3>(bs) == int64_t{70}) &&
    (al_at_c<4>(bs) == int64_t{2}) &&
    (al_at_c<5>(bs) == int64_t{1}) &&
    (xal_u32_le(bs, int64_t{120}) == int64_t{1}) &&
    (xal_u32_le(bs, int64_t{124}) == int64_t{6}));
}

/// Expand both RW `PT_LOAD` `p_memsz` and the `.bss` `Elf64_Shdr` `sh_size` by `bss-size - 180224` on `-g` ELF64.
[[nodiscard]] std::optional<std::string> xal_dbg_patch_elf_bss_size(std::string bs, int64_t bss_size) {
  if (bss_size == int64_t{180224}) {
    return bs;
  } else if ((bss_size < int64_t{180224}) || (!xal_elf64_rw_hdr_ok_p(bs))) {
    return std::nullopt;
  } else {
    const auto bss_hdr = xal_elf_find_bss_shdr(bs);
    if ((bss_hdr < int64_t{176}) || (al_fx_add(bss_hdr, int64_t{64}) > al_len(bs))) {
      return std::nullopt;
    } else {
      const auto max60 = int64_t{1152921504606846975LL};
      const auto p_vaddr = xal_elf_u64le(bs, int64_t{136});
      const auto p_memsz = xal_elf_u64le(bs, int64_t{160});
      const auto sh_addr = xal_elf_u64le(bs, al_fx_add(bss_hdr, int64_t{16}));
      const auto sh_sz_off = al_fx_add(bss_hdr, int64_t{32});
      const auto sh_sz = xal_elf_u64le(bs, sh_sz_off);
      const auto delta = al_fx_sub(bss_size, int64_t{180224});
      if (!((p_vaddr >= int64_t{0}) &&
        (p_memsz >= int64_t{0}) &&
        (sh_addr >= p_vaddr) &&
        (sh_sz >= int64_t{0}) &&
        (sh_sz <= al_fx_sub(max60, sh_addr)) &&
        (p_memsz <= al_fx_sub(max60, p_vaddr)) &&
        (al_fx_add(sh_addr, sh_sz) == al_fx_add(p_vaddr, p_memsz)) &&
        (delta <= al_fx_sub(max60, al_fx_add(p_vaddr, p_memsz))))) {
        return std::nullopt;
      } else {
        const auto new_memsz = al_fx_add(p_memsz, delta);
        const auto new_sh_sz = al_fx_add(sh_sz, delta);
        return al_bytes_concat(al_list(
          al_sub(bs, int64_t{0}, int64_t{160}),
          al_bytes_u64(new_memsz),
          al_sub(bs, int64_t{168}, sh_sz_off),
          al_bytes_u64(new_sh_sz),
          al_sub(bs, al_fx_add(sh_sz_off, int64_t{8}), al_len(bs))
        ));
      }
    }
  }
}

