// [Alien pure view (cpp) | 88 fns, 6 structs | 21 effectful]
// effects: spawn=3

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
inline AlVal al_recv() { return nullptr; }
inline AlVal al_recv_timeout(const AlVal&) { return nullptr; }
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}
inline std::string al_bytes_byte(int64_t b) { return std::string(1, static_cast<char>(b & 255)); }
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
inline std::string al_read_file(const std::string&) { return {}; }
inline int64_t al_sys_mkdir(const std::string&) { return 0; }
inline AlPid<> al_self() { return 0; }
template <typename... Args> inline AlPid<> al_spawn(Args&&...) { return 0; }
inline AlVal al_send(const AlVal&, const AlVal&) { return nullptr; }
inline AlVal al_monitor(const AlVal&) { return nullptr; }
template <template <typename...> class V, typename T> struct al_is_spec_of : std::false_type {};
template <template <typename...> class V, typename... Args> struct al_is_spec_of<V, V<Args...>> : std::true_type {};
template <template <typename...> class V, typename... Alts> struct al_find_spec { using type = void; };
template <template <typename...> class V, typename Head, typename... Tail>
struct al_find_spec<V, Head, Tail...> {
  using type = std::conditional_t<al_is_spec_of<V, Head>::value, Head, typename al_find_spec<V, Tail...>::type>;
};
template <typename T, typename U> inline const T* al_get_if(const U& x) {
  using D = std::decay_t<U>;
  if constexpr (std::is_same_v<D, T>) return &x;
  else if constexpr (requires { std::get_if<T>(&x); }) return std::get_if<T>(&x);
  else if constexpr (requires { x.ptr; std::get_if<T>(x.ptr.get()); }) return x.ptr ? std::get_if<T>(x.ptr.get()) : nullptr;
  else if constexpr (requires { x.ptr; requires std::is_same_v<decltype(x.ptr), std::shared_ptr<T>>; }) return x.ptr.get();
  else if constexpr (requires { x.template try_as<T>(); }) return x.template try_as<T>();
  else { (void)x; return nullptr; }
}
template <template <typename...> class V, typename... Alts>
inline auto al_get_if(const std::variant<Alts...>& x) {
  using Match = typename al_find_spec<V, Alts...>::type;
  if constexpr (std::is_void_v<Match>) return static_cast<const V<>*>(nullptr);
  else return std::get_if<Match>(&x);
}
template <template <typename...> class V, typename U>
inline auto al_get_if(const U& x) {
  using D = std::decay_t<U>;
  if constexpr (al_is_spec_of<V, D>::value) return &x;
  else if constexpr (requires { x.ptr; al_get_if<V>(*x.ptr); }) {
    return x.ptr ? al_get_if<V>(*x.ptr) : static_cast<decltype(al_get_if<V>(*x.ptr))>(nullptr);
  } else if constexpr (requires { x.template try_as<V<>>(); }) return x.template try_as<V<>>();
  else { (void)x; return static_cast<const V<>*>(nullptr); }
}

namespace acr_raft_store {

// export: walentry, make-walentry, walentry-term, walentry-index, walentry-tag, walentry-key, walentry-v1, walentry-v2, raftrecovered, make-raftrecovered, raftrecovered-term, raftrecovered-voted-for, raftrecovered-voters, raftrecovered-snap-index, raftrecovered-snap-term, raftrecovered-snap-voters, raftrecovered-snap-kv, raftrecovered-entries, raftrecovered-truncated-tail, raftstorereply, storeack, storerecres, raftstoremsg, storeinitnode, storesavemeta, storeappend, storetruncate, storesavesnap, storeclosenode, storeshutdown, voters-init, voters-has, voters-add, voters-rem, parse-node-id, map-copy-range, map-drop-range, raft-store-node-dir, raft-store-recover-dir, raft-store-actor-start

// using namespace result  (import result)

/// One serializable Raft log entry stored in wal.bin.
struct WalEntry {
  int64_t term;
  int64_t index;
  AlSym tag;
  std::string key;
  std::string v1;
  std::string v2;
};

[[nodiscard]] inline WalEntry make_walentry(int64_t term, int64_t index, AlSym tag, std::string key, std::string v1, std::string v2) {
  return WalEntry{std::move(term), std::move(index), std::move(tag), std::move(key), std::move(v1), std::move(v2)};
}

/// Full persistent state recovered from a replica's on-disk data directory.
struct RaftRecovered {
  int64_t term;
  std::optional<int64_t> voted_for;
  std::vector<int64_t> voters;
  int64_t snap_index;
  int64_t snap_term;
  std::vector<int64_t> snap_voters;
  std::unordered_map<std::string, std::string> snap_kv;
  std::vector<WalEntry> entries;
  bool truncated_tail;
};

[[nodiscard]] inline RaftRecovered make_raftrecovered(int64_t term, std::optional<int64_t> voted_for, std::vector<int64_t> voters, int64_t snap_index, int64_t snap_term, std::vector<int64_t> snap_voters, std::unordered_map<std::string, std::string> snap_kv, std::vector<WalEntry> entries, bool truncated_tail) {
  return RaftRecovered{std::move(term), std::move(voted_for), std::move(voters), std::move(snap_index), std::move(snap_term), std::move(snap_voters), std::move(snap_kv), std::move(entries), std::move(truncated_tail)};
}

/// Synchronous replies sent by the cluster storage actor back to replicas and router.
struct StoreAck {
  bool ok;
  std::string err;
};

struct StoreRecRes {
  Result<RaftRecovered, std::string> res;
};

using RaftStoreReply = std::variant<StoreAck, StoreRecRes>;

/// Commands accepted by the per-cluster durable storage actor.
struct StoreInitNode {
  int64_t node_id;
  std::vector<int64_t> default_voters;
  AlPid<RaftStoreReply> reply_to;
};

struct StoreSaveMeta {
  int64_t node_id;
  int64_t term;
  std::optional<int64_t> voted_for;
  std::vector<int64_t> voters;
  std::vector<int64_t> base_voters;
  AlPid<RaftStoreReply> reply_to;
};

struct StoreAppend {
  int64_t node_id;
  std::vector<WalEntry> entries;
  AlPid<RaftStoreReply> reply_to;
};

struct StoreTruncate {
  int64_t node_id;
  int64_t keep_index;
  AlPid<RaftStoreReply> reply_to;
};

struct StoreSaveSnap {
  int64_t node_id;
  int64_t term;
  std::optional<int64_t> voted_for;
  std::vector<int64_t> voters;
  int64_t snap_index;
  int64_t snap_term;
  std::vector<int64_t> snap_voters;
  std::unordered_map<std::string, std::string> snap_kv;
  std::vector<WalEntry> rem_entries;
  AlPid<RaftStoreReply> reply_to;
};

struct StoreCloseNode {
  int64_t node_id;
  AlPid<RaftStoreReply> reply_to;
};

struct StoreShutdown {
  AlPid<RaftStoreReply> reply_to;
};

using RaftStoreMsg = std::variant<StoreInitNode, StoreSaveMeta, StoreAppend, StoreTruncate, StoreSaveSnap, StoreCloseNode, StoreShutdown>;

/// Internal mutable replay accumulator threaded through WAL frames.
struct ReplayAcc {
  int64_t term;
  std::optional<int64_t> voted_for;
  std::vector<int64_t> voters;
  std::unordered_map<int64_t, WalEntry> log;
  int64_t last_idx;
};

[[nodiscard]] inline ReplayAcc make_replayacc(int64_t term, std::optional<int64_t> voted_for, std::vector<int64_t> voters, std::unordered_map<int64_t, WalEntry> log, int64_t last_idx) {
  return ReplayAcc{std::move(term), std::move(voted_for), std::move(voters), std::move(log), std::move(last_idx)};
}

/// Per-cluster open WAL descriptors and latest chained-CRC per node.
struct StoreHandles {
  std::unordered_map<int64_t, int64_t> fds;
  std::unordered_map<int64_t, int64_t> crcs;
};

[[nodiscard]] inline StoreHandles make_storehandles(std::unordered_map<int64_t, int64_t> fds, std::unordered_map<int64_t, int64_t> crcs) {
  return StoreHandles{std::move(fds), std::move(crcs)};
}

struct WalEntry;
struct RaftRecovered;
struct ReplayAcc;
struct StoreHandles;
[[nodiscard]] Result<std::pair<RaftRecovered, int64_t>, std::string> recover_wal_stage(std::string dir, std::tuple<int64_t, int64_t, std::vector<int64_t>, std::unordered_map<std::string, std::string>> sp, std::tuple<int64_t, std::optional<int64_t>, std::vector<int64_t>> mp);

/// Build initial sorted voter list (i ... n-1).
// local
[[nodiscard]] std::vector<int64_t> voters_init_loop(int64_t i, int64_t n, std::vector<int64_t> acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    return voters_init_loop(al_fx_add(i, int64_t{1}), n, al_cons(i, acc));
  }
}

/// Build initial voter list (0 1 ... n-1) for n nodes.
[[nodiscard]] std::vector<int64_t> voters_init(int64_t n) {
  return voters_init_loop(int64_t{0}, n, {});
}

/// True when id is present in voter list vs.
[[nodiscard]] bool voters_has(std::vector<int64_t> vs, int64_t id) {
  if (al_list_empty(vs)) {
    return false;
  } else if (al_head(vs) == id) {
    return true;
  } else {
    return voters_has(al_tail(vs), id);
  }
}

/// Reverse-prepend an i64 prefix onto tail in O(1) stack.
// local
[[nodiscard]] std::vector<int64_t> rev_i64_onto(std::vector<int64_t> pre, std::vector<int64_t> tail) {
  if (al_list_empty(pre)) {
    return tail;
  } else {
    return rev_i64_onto(al_tail(pre), al_cons(al_head(pre), tail));
  }
}

/// Tail-recursive insertion of id into sorted voter list vs without duplicates (O(1) stack).
// local
[[nodiscard]] std::vector<int64_t> voters_add_go(std::vector<int64_t> vs, int64_t id, std::vector<int64_t> pre) {
  if (al_list_empty(vs)) {
    return rev_i64_onto(pre, std::vector<int64_t>{id});
  } else if (al_head(vs) == id) {
    return rev_i64_onto(pre, vs);
  } else if (id < al_head(vs)) {
    return rev_i64_onto(pre, al_cons(id, vs));
  } else {
    return voters_add_go(al_tail(vs), id, al_cons(al_head(vs), pre));
  }
}

/// Insert id into sorted voter list vs without duplicates.
[[nodiscard]] std::vector<int64_t> voters_add(std::vector<int64_t> vs, int64_t id) {
  return voters_add_go(vs, id, {});
}

/// Tail-recursive removal of id from voter list vs (O(1) stack).
// local
[[nodiscard]] std::vector<int64_t> voters_rem_go(std::vector<int64_t> vs, int64_t id, std::vector<int64_t> pre) {
  if (al_list_empty(vs)) {
    return al_reverse(pre);
  } else if (al_head(vs) == id) {
    return rev_i64_onto(pre, al_tail(vs));
  } else {
    return voters_rem_go(al_tail(vs), id, al_cons(al_head(vs), pre));
  }
}

/// Remove id from voter list vs.
[[nodiscard]] std::vector<int64_t> voters_rem(std::vector<int64_t> vs, int64_t id) {
  return voters_rem_go(vs, id, {});
}

/// Parse a non-negative decimal node ID string (rejecting 61-bit fixnum overflow), or -1 if malformed.
// local
[[nodiscard]] int64_t parse_node_id_loop(std::string s, int64_t i, int64_t n, int64_t acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto c = al_at(s, i);
    if ((c >= int64_t{48}) && (c <= int64_t{57})) {
      const auto d = al_fx_sub(c, int64_t{48});
      if ((acc > int64_t{115292150460684697LL}) ||
        ((acc == int64_t{115292150460684697LL}) && (d > int64_t{5}))) {
        return int64_t{-1};
      } else {
        return parse_node_id_loop(
          s,
          al_fx_add(i, int64_t{1}),
          n,
          al_fx_add(al_fx_mul(acc, int64_t{10}), d)
        );
      }
    } else {
      return int64_t{-1};
    }
  }
}

/// Parse node ID from config entry key string, returning -1 if invalid.
[[nodiscard]] int64_t parse_node_id(std::string s) {
  if (al_len(s) == int64_t{0}) {
    return int64_t{-1};
  } else {
    return parse_node_id_loop(s, int64_t{0}, al_len(s), int64_t{0});
  }
}

/// Encode an unsigned 16-bit integer as 2 big-endian bytes.
// local
[[nodiscard]] std::string enc_u16(int64_t v) {
  return al_cat(al_bytes_byte((al_shr(v, int64_t{8}) & int64_t{255})), al_bytes_byte((v & int64_t{255})));
}

/// Encode an unsigned 32-bit integer as 4 big-endian bytes.
// local
[[nodiscard]] std::string enc_u32(int64_t v) {
  return al_cat(al_bytes_byte((al_shr(v, int64_t{24}) & int64_t{255})), al_bytes_byte((al_shr(v, int64_t{16}) & int64_t{255})), al_bytes_byte((al_shr(v, int64_t{8}) & int64_t{255})), al_bytes_byte((v & int64_t{255})));
}

/// Encode a 64-bit integer as 8 big-endian bytes.
// local
[[nodiscard]] std::string enc_i64(int64_t v) {
  return al_cat(enc_u32((al_shr(v, int64_t{32}) & int64_t{4294967295LL})), enc_u32((v & int64_t{4294967295LL})));
}

/// Decode an unsigned 16-bit big-endian integer at off.
// local
[[nodiscard]] int64_t dec_u16(std::string s, int64_t off) {
  return (al_shl(al_at(s, off), int64_t{8}) | al_at(s, al_fx_add(off, int64_t{1})));
}

/// Decode an unsigned 32-bit big-endian integer at off.
// local
[[nodiscard]] int64_t dec_u32(std::string s, int64_t off) {
  return (al_shl(al_at(s, off), int64_t{24}) | (al_shl(al_at(s, al_fx_add(off, int64_t{1})), int64_t{16}) | (al_shl(al_at(s, al_fx_add(off, int64_t{2})), int64_t{8}) | al_at(s, al_fx_add(off, int64_t{3})))));
}

/// Decode an unsigned 60-bit big-endian integer at off, returning -1 if >= 2^60.
// local
[[nodiscard]] int64_t dec_u60(std::string s, int64_t off) {
  const auto hi = dec_u32(s, off);
  const auto lo = dec_u32(s, al_fx_add(off, int64_t{4}));
  if (hi >= int64_t{268435456}) {
    return int64_t{-1};
  } else {
    return (al_shl(hi, int64_t{32}) | lo);
  }
}

/// Encode a length-prefixed (u32) byte string.
// local
[[nodiscard]] std::string enc_str(std::string s) {
  return al_cat(enc_u32(al_len(s)), s);
}

/// Decode a length-prefixed (u32) byte string at off, returning (cons str next-off) or nil.
// local
[[nodiscard]] std::optional<std::pair<std::string, int64_t>> dec_str(std::string s, int64_t off, int64_t end) {
  if (al_fx_add(off, int64_t{4}) > end) {
    return std::nullopt;
  } else {
    const auto n = dec_u32(s, off);
    const auto s0 = al_fx_add(off, int64_t{4});
    const auto s1 = al_fx_add(s0, n);
    if ((n < int64_t{0}) || (s1 > end)) {
      return std::nullopt;
    } else {
      return al_cons(al_sub(s, s0, s1), s1);
    }
  }
}

/// Encode a list of i64 voter IDs with a leading u32 count.
// local
[[nodiscard]] std::string enc_i64_list(std::vector<int64_t> xs, std::vector<std::string> acc) {
  if (al_list_empty(xs)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    return enc_i64_list(al_tail(xs), al_cons(enc_i64(al_head(xs)), acc));
  }
}

/// Encode voter list with count prefix.
// local
[[nodiscard]] std::string enc_voters(std::vector<int64_t> vs) {
  return al_cat(enc_u32(al_len(vs)), enc_i64_list(vs, {}));
}

/// Decode count non-negative 60-bit voter IDs starting at off.
// local
[[nodiscard]] std::optional<std::pair<std::vector<int64_t>, int64_t>> dec_voters_loop(std::string s, int64_t off, int64_t end, int64_t rem, std::vector<int64_t> acc) {
  if (rem == int64_t{0}) {
    return al_cons(al_reverse(acc), off);
  } else if (al_fx_add(off, int64_t{8}) > end) {
    return std::nullopt;
  } else {
    const auto vid = dec_u60(s, off);
    if (vid < int64_t{0}) {
      return std::nullopt;
    } else {
      return dec_voters_loop(
        s,
        al_fx_add(off, int64_t{8}),
        end,
        al_fx_sub(rem, int64_t{1}),
        al_cons(vid, acc)
      );
    }
  }
}

/// Decode a count-prefixed voter list at off.
// local
[[nodiscard]] std::optional<std::pair<std::vector<int64_t>, int64_t>> dec_voters(std::string s, int64_t off, int64_t end) {
  if (al_fx_add(off, int64_t{4}) > end) {
    return std::nullopt;
  } else {
    const auto cnt = dec_u32(s, off);
    if ((cnt < int64_t{0}) || (cnt > int64_t{4096})) {
      return std::nullopt;
    } else {
      return dec_voters_loop(s, al_fx_add(off, int64_t{4}), end, cnt, {});
    }
  }
}

/// Encode a single WalEntry into binary bytes.
// local
[[nodiscard]] std::string enc_wal_entry(WalEntry e) {
  const auto ts = al_str(e.tag);
  return al_cat(enc_i64(e.term), enc_i64(e.index), enc_u16(al_len(ts)), ts, enc_str(e.key), enc_str(e.v1), enc_str(e.v2));
}

/// Map serialized tag string back to a canonical Raft command symbol, or nil on unknown tags.
// local
[[nodiscard]] std::optional<AlSym> tag_from_str(std::string s) {
  if (al_equal(s, "put")) {
    return al_sym("put");
  } else if (al_equal(s, "del")) {
    return al_sym("del");
  } else if (al_equal(s, "cas")) {
    return al_sym("cas");
  } else if (al_equal(s, "noop")) {
    return al_sym("noop");
  } else if (al_equal(s, "cfg-add")) {
    return al_sym("cfg-add");
  } else if (al_equal(s, "cfg-rem")) {
    return al_sym("cfg-rem");
  } else {
    return std::nullopt;
  }
}

/// Decode one WalEntry at off within [off, end), enforcing non-negative term, index >= 1, and known command tag.
// local
[[nodiscard]] std::optional<std::pair<WalEntry, int64_t>> dec_wal_entry(std::string s, int64_t off, int64_t end) {
  if (al_fx_add(off, int64_t{18}) > end) {
    return std::nullopt;
  } else {
    const auto tm = dec_u60(s, off);
    const auto idx = dec_u60(s, al_fx_add(off, int64_t{8}));
    const auto tlen = dec_u16(s, al_fx_add(off, int64_t{16}));
    const auto t_end = al_fx_add(al_fx_add(off, int64_t{18}), tlen);
    if ((tm < int64_t{0}) || (idx < int64_t{1}) || (t_end > end)) {
      return std::nullopt;
    } else {
      const auto tag = tag_from_str(al_sub(s, al_fx_add(off, int64_t{18}), t_end));
      if (al_is_null(tag)) {
        return std::nullopt;
      } else {
        const auto kr = dec_str(s, t_end, end);
        if (al_is_null(kr)) {
          return std::nullopt;
        } else {
          const auto v1r = dec_str(s, al_tail(kr), end);
          if (al_is_null(v1r)) {
            return std::nullopt;
          } else {
            const auto v2r = dec_str(s, al_tail(v1r), end);
            if (al_is_null(v2r)) {
              return std::nullopt;
            } else {
              return al_cons(make_walentry(tm, idx, tag, al_head(kr), al_head(v1r), al_head(v2r)), al_tail(v2r));
            }
          }
        }
      }
    }
  }
}

/// Encode a list of WalEntry records.
// local
[[nodiscard]] std::string enc_entries_loop(std::vector<WalEntry> es, std::vector<std::string> acc) {
  if (al_list_empty(es)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    return enc_entries_loop(al_tail(es), al_cons(enc_wal_entry(al_head(es)), acc));
  }
}

/// Decode rem WalEntry records starting at off.
// local
[[nodiscard]] std::optional<std::pair<std::vector<WalEntry>, int64_t>> dec_entries_loop(std::string s, int64_t off, int64_t end, int64_t rem, std::vector<WalEntry> acc) {
  if (rem == int64_t{0}) {
    return al_cons(al_reverse(acc), off);
  } else {
    const auto er = dec_wal_entry(s, off, end);
    if (al_is_null(er)) {
      return std::nullopt;
    } else {
      return dec_entries_loop(
        s,
        al_tail(er),
        end,
        al_fx_sub(rem, int64_t{1}),
        al_cons(al_head(er), acc)
      );
    }
  }
}

/// Append a 4-byte big-endian CRC32C checksum over payload.
// local
[[nodiscard]] std::string seal_crc(std::string payload) {
  return al_cat(payload, enc_u32(bytes_crc32c(payload, int64_t{0}, al_len(payload))));
}

/// Verify trailing 4-byte big-endian CRC32C checksum of blob.
// local
[[nodiscard]] bool verify_crc(std::string blob) {
  const auto n = al_len(blob);
  return ((n >= int64_t{4}) &&
    (bytes_crc32c(blob, int64_t{0}, al_fx_sub(n, int64_t{4})) == dec_u32(blob, al_fx_sub(n, int64_t{4}))));
}

/// Initial previous-frame CRC seed for a fresh RWL2 WAL header ("RWL2" as u32).
// local
[[nodiscard]] int64_t wal_init_crc() {
  return int64_t{1381452850};
}

/// Compute chained header-covered CRC32C over domain tag, previous frame CRC, length, and body.
// local
[[nodiscard]] int64_t wal_body_crc(int64_t prev_crc, std::string len_be, std::string body) {
  const auto buf = al_cat("RWLF", enc_u32(prev_crc), len_be, body);
  return bytes_crc32c(buf, int64_t{0}, al_len(buf));
}

/// Wrap a WAL record body with [u32 len][u32 chained-crc][body], returning (cons bytes frame-crc).
// local
[[nodiscard]] std::pair<std::string, int64_t> frame_wal_rec(int64_t prev_crc, std::string body) {
  const auto lbe = enc_u32(al_len(body));
  const auto crc = wal_body_crc(prev_crc, lbe, body);
  return std::pair<std::string, int64_t>{al_cat(lbe, enc_u32(crc), body), crc};
}

/// Encode hard-state body shared by meta.bin and WAL-META records.
// local
[[nodiscard]] std::string enc_meta_body(int64_t term, std::optional<int64_t> voted_for, std::vector<int64_t> voters) {
  return al_cat(enc_i64(term), al_bytes_byte((al_is_null(voted_for) ? int64_t{0} : int64_t{1})), enc_i64(al_if(al_is_null(voted_for), [&]() { return int64_t{0}; }, [&]() { return voted_for; })), enc_voters(voters));
}

/// Decode hard-state body at [off, end), returning #(term voted-for voters next-off) or nil.
// local
[[nodiscard]] std::optional<std::tuple<int64_t, std::optional<int64_t>, std::vector<int64_t>, int64_t>> dec_meta_body(std::string s, int64_t off, int64_t end) {
  if (al_fx_add(off, int64_t{17}) > end) {
    return std::nullopt;
  } else {
    const auto tm = dec_u60(s, off);
    const auto hv = al_at(s, al_fx_add(off, int64_t{8}));
    const auto vf = dec_u60(s, al_fx_add(off, int64_t{9}));
    const auto vr = dec_voters(s, al_fx_add(off, int64_t{17}), end);
    if (al_is_null(vr) ||
      (tm < int64_t{0}) ||
      (hv > int64_t{1}) ||
      ((hv == int64_t{1}) && (vf < int64_t{0}))) {
      return std::nullopt;
    } else {
      return std::vector<AlVal>{
        tm,
        al_if((hv == int64_t{1}), [&]() { return vf; }, [&]() { return nullptr; }),
        al_head(vr),
        al_tail(vr),
      };
    }
  }
}

/// Encode meta.bin v2 bytes with magic, version 2, hard state, immutable base-voters, and CRC32C trailer.
// local
[[nodiscard]] std::string encode_meta_file(int64_t term, std::optional<int64_t> voted_for, std::vector<int64_t> voters, std::vector<int64_t> base_voters) {
  return seal_crc(al_cat("RMT1", enc_u32(int64_t{2}), enc_meta_body(term, voted_for, voters), enc_voters(base_voters)));
}

/// Encode KV map entries into binary bytes.
// local
[[nodiscard]] std::string enc_kv_loop(std::unordered_map<std::string, std::string> kv, std::vector<std::string> ks, std::vector<std::string> acc) {
  if (al_list_empty(ks)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto k = al_head(ks);
    return enc_kv_loop(
      kv,
      al_tail(ks),
      al_cons(al_cat(enc_str(k), enc_str(al_narrow<std::string>(al_get(kv, k)))), acc)
    );
  }
}

/// Decode rem KV pairs starting at off into acc.
// local
[[nodiscard]] std::optional<std::pair<std::unordered_map<std::string, std::string>, int64_t>> dec_kv_loop(std::string s, int64_t off, int64_t end, int64_t rem, std::unordered_map<std::string, std::string> acc) {
  if (rem == int64_t{0}) {
    return al_cons(acc, off);
  } else {
    const auto kr = dec_str(s, off, end);
    if (al_is_null(kr)) {
      return std::nullopt;
    } else {
      const auto vr = dec_str(s, al_tail(kr), end);
      if (al_is_null(vr)) {
        return std::nullopt;
      } else {
        return dec_kv_loop(
          s,
          al_tail(vr),
          end,
          al_fx_sub(rem, int64_t{1}),
          al_put(acc, al_head(kr), al_head(vr))
        );
      }
    }
  }
}

/// Encode snap.bin file bytes with magic, snapshot metadata, voters, KV map, and CRC32C trailer.
// local
[[nodiscard]] std::string encode_snap_file(int64_t snap_idx, int64_t snap_term, std::vector<int64_t> snap_voters, std::unordered_map<std::string, std::string> kv) {
  const auto ks = al_map_keys(kv);
  return seal_crc(al_cat("RSN1", enc_i64(snap_idx), enc_i64(snap_term), enc_voters(snap_voters), enc_u32(al_len(ks)), enc_kv_loop(kv, ks, {})));
}

/// Encode WAL header bytes ("RWL2" + u32 version 2) for chained header-covered CRC32C framing.
// local
[[nodiscard]] std::string wal_header() {
  return al_cat("RWL2", enc_u32(int64_t{2}));
}

/// Encode a WAL-META (type 1) frame chained from prev-crc, returning (cons bytes frame-crc).
// local
[[nodiscard]] std::pair<std::string, int64_t> encode_wal_meta(int64_t prev_crc, int64_t term, std::optional<int64_t> voted_for, std::vector<int64_t> voters) {
  return frame_wal_rec(
    prev_crc,
    al_cat(al_bytes_byte(int64_t{1}), enc_meta_body(term, voted_for, voters))
  );
}

/// Encode a WAL-APPEND (type 2) frame chained from prev-crc, returning (cons bytes frame-crc).
// local
[[nodiscard]] std::pair<std::string, int64_t> encode_wal_append(int64_t prev_crc, std::vector<WalEntry> entries) {
  return frame_wal_rec(
    prev_crc,
    al_cat(al_bytes_byte(int64_t{2}), enc_u32(al_len(entries)), enc_entries_loop(entries, {}))
  );
}

/// Encode a WAL-TRUNCATE (type 3) frame chained from prev-crc, returning (cons bytes frame-crc).
// local
[[nodiscard]] std::pair<std::string, int64_t> encode_wal_truncate(int64_t prev_crc, int64_t keep_index) {
  return frame_wal_rec(prev_crc, al_cat(al_bytes_byte(int64_t{3}), enc_i64(keep_index)));
}

/// Per-node storage subdirectory path "<data-dir>/node-<id>".
[[nodiscard]] std::string raft_store_node_dir(std::string data_dir, int64_t node_id) {
  return al_cat(data_dir, "/node-", al_str(node_id));
}

/// Best-effort create directory path, ignoring EEXIST.
// local
// effects: (!fs !try)
[[nodiscard]] bool ensure_dir(std::string path) {
  (void)(al_try([=]() -> bool {
    return al_truthy(al_sys_mkdir(path));
  }));
  return true;
}

/// Write all bytes of data to fd at offset off, looping on short writes.
// local
// effects: !fs
[[nodiscard]] bool pwrite_all(int64_t fd, std::string data, int64_t off) {
  const auto n = al_len(data);
  if (n == int64_t{0}) {
    return true;
  } else {
    const auto w = fd_pwrite(fd, data, off);
    if (w <= int64_t{0}) {
      return false;
    } else if (w == n) {
      return true;
    } else {
      return pwrite_all(fd, al_sub(data, w, n), al_fx_add(off, w));
    }
  }
}

/// Append all bytes of data to an O_APPEND fd and fdatasync; on short write or fsync failure,
/// truncate back to the pre-write size so partial bytes never remain mid-WAL.
// local
// effects: !fs
[[nodiscard]] bool append_sync(int64_t fd, std::string data) {
  const auto n = al_len(data);
  if (n == int64_t{0}) {
    return true;
  } else {
    const auto pre_sz = fd_size(fd);
    if (pre_sz < int64_t{0}) {
      return false;
    } else {
      const auto w = fd_write_append(fd, data);
      if ((w == n) && (fd_fdatasync(fd) >= int64_t{0})) {
        return true;
      } else {
        (void)(fd_ftruncate(fd, pre_sz));
        (void)(fd_fdatasync(fd));
        return false;
      }
    }
  }
}

/// Atomically write data to path via temp file -> pwrite -> fdatasync -> rename -> fsync-dir.
// local
// effects: (!fs !try)
[[nodiscard]] Result<bool, std::string> write_atomic(std::string dir, std::string path, std::string data) {
  const auto tmp = al_cat(path, ".tmp");
  const auto fd = fd_open(tmp, int64_t{86}, int64_t{420});
  if (fd < int64_t{0}) {
    return err(al_cat("open failed: ", tmp));
  } else {
    const auto wok = pwrite_all(fd, data, int64_t{0});
    const auto sok = al_if(al_truthy(wok), [&]() { return (fd_fdatasync(fd) >= int64_t{0}); }, [&]() { return nullptr; });
    (void)(fd_close(fd));
    if (!al_truthy(sok)) {
      return err(al_cat("write/fsync failed: ", tmp));
    } else {
      const auto rn = al_try([=]() -> bool {
        return al_truthy(sys_rename(tmp, path));
      });
      if (al_is_vec(rn) && al_eq(al_at_c<0>(rn), al_sym("ok")) && al_truthy(al_at_c<1>(rn))) {
        if (fd_fsync_dir(dir) >= int64_t{0}) {
          return ok(true);
        } else {
          return err(al_cat("fsync-dir failed: ", dir));
        }
      } else {
        return err(al_cat("rename failed: ", tmp, " -> ", path));
      }
    }
  }
}

/// Read entire regular file if it exists: only ENOENT (-2) yields (Ok nil); EACCES/EIO/etc fail loudly.
// local
// effects: (!fs !try)
[[nodiscard]] Result<std::optional<std::string>, std::string> read_optional_file(std::string path) {
  const auto fd = fd_open(path, int64_t{64}, int64_t{0});
  if (fd == int64_t{-2}) {
    return ok(nullptr);
  } else if (fd < int64_t{0}) {
    return err(al_cat("open failed (errno=", al_str(al_fx_sub(int64_t{0}, fd)), "): ", path));
  } else {
    (void)(fd_close(fd));
    const auto r = al_try([=]() -> std::string {
      return al_read_file(path);
    });
    if (al_is_vec(r) && al_eq(al_at_c<0>(r), al_sym("ok"))) {
      return ok(al_at_c<1>(r));
    } else {
      return err(al_cat("read failed: ", path));
    }
  }
}

/// Truncate wal.bin at valid-end bytes and fdatasync so torn trailing bytes are removed cleanly.
// local
// effects: !fs
[[nodiscard]] Result<bool, std::string> truncate_wal_file(std::string wal_path, int64_t valid_end) {
  const auto fd = fd_open(wal_path, int64_t{70}, int64_t{420});
  if (fd < int64_t{0}) {
    return err(al_cat("open for truncate failed: ", wal_path));
  } else {
    const auto ok1 = al_if((valid_end == int64_t{0}), [&]() { return ((fd_ftruncate(fd, int64_t{0}) >= int64_t{0}) && pwrite_all(fd, wal_header(), int64_t{0})); }, [&]() { return (fd_ftruncate(fd, valid_end) >= int64_t{0}); });
    const auto ok2 = al_and(ok1, [&]() -> AlVal { return (fd_fdatasync(fd) >= int64_t{0}); });
    (void)(fd_close(fd));
    if (al_truthy(ok2)) {
      return ok(true);
    } else {
      return err(al_cat("truncate/fsync failed: ", wal_path));
    }
  }
}

/// Drop entries with index > keep-idx from log map in O(|m|) time for sparse/gapped logs.
// local
[[nodiscard]] std::unordered_map<int64_t, WalEntry> drop_after_keys(std::vector<int64_t> ks, std::unordered_map<int64_t, WalEntry> m, int64_t keep) {
  if (al_list_empty(ks)) {
    return m;
  } else {
    const auto k = al_head(ks);
    return drop_after_keys(
      al_tail(ks),
      al_if((k > keep), [&]() { return al_del(m, k); }, [&]() { return m; }),
      keep
    );
  }
}

/// Drop entries in [idx, hi] from log map directly when the span is small relative to |m|.
/// Guard idx == hi before incrementing so hi = 2^60 - 1 cannot wrap idx to -2^60.
// local
[[nodiscard]] std::unordered_map<int64_t, WalEntry> drop_after_dense(std::unordered_map<int64_t, WalEntry> m, int64_t idx, int64_t hi) {
  if (idx > hi) {
    return m;
  } else {
    const auto m1 = al_if(al_has(m, idx), [&]() { return al_del(m, idx); }, [&]() { return m; });
    if (idx == hi) {
      return m1;
    } else {
      return drop_after_dense(m1, al_fx_add(idx, int64_t{1}), hi);
    }
  }
}

/// Drop entries with index > keep from m in O(min(hi - keep, |m|)) time.
// local
[[nodiscard]] std::unordered_map<int64_t, WalEntry> drop_after(std::unordered_map<int64_t, WalEntry> m, int64_t keep, int64_t hi) {
  if (hi <= keep) {
    return m;
  } else if ((keep >= int64_t{0}) && (al_fx_sub(hi, keep) <= al_len(m))) {
    return drop_after_dense(m, al_fx_add(keep, int64_t{1}), hi);
  } else {
    return drop_after_keys(al_map_keys(m), m, keep);
  }
}

/// Insert WalEntry list into log map, tracking max index.
// local
[[nodiscard]] std::pair<std::unordered_map<int64_t, WalEntry>, int64_t> put_entries_loop(std::vector<WalEntry> es, std::unordered_map<int64_t, WalEntry> m, int64_t hi) {
  if (al_list_empty(es)) {
    return std::pair<std::unordered_map<int64_t, WalEntry>, int64_t>{m, hi};
  } else {
    const auto e = al_head(es);
    const auto idx = e.index;
    return put_entries_loop(
      al_tail(es),
      al_put(m, idx, e),
      al_if((idx > hi), [&]() { return idx; }, [&]() { return hi; })
    );
  }
}

/// Decode and apply one verified WAL record body to acc; returns updated acc or nil on bad payload.
// local
[[nodiscard]] std::optional<ReplayAcc> apply_wal_body(ReplayAcc acc, std::string body) {
  const auto n = al_len(body);
  if (n < int64_t{1}) {
    return std::nullopt;
  } else {
    const auto typ = al_at_c<0>(body);
    if (typ == int64_t{1}) {
      const auto mr = dec_meta_body(body, int64_t{1}, n);
      if (al_is_null(mr) || (!(al_at_c<3>(mr) == n))) {
        return std::nullopt;
      } else {
        const auto nt = al_at_c<0>(mr);
        const auto nv = al_at_c<1>(mr);
        const auto nvs = al_at_c<2>(mr);
        const auto ct = acc.term;
        const auto cv = acc.voted_for;
        if (nt < ct) {
          return acc;
        } else if (nt > ct) {
          return make_replayacc(nt, nv, nvs, acc.log, acc.last_idx);
        } else {
          return make_replayacc(
            ct,
            al_if(al_is_null(cv), [&]() { return nv; }, [&]() { return cv; }),
            nvs,
            acc.log,
            acc.last_idx
          );
        }
      }
    } else if (typ == int64_t{2}) {
      if (n < int64_t{5}) {
        return std::nullopt;
      } else {
        const auto cnt = dec_u32(body, int64_t{1});
        const auto er = al_if((cnt > int64_t{1048576}), [&]() { return nullptr; }, [&]() { return dec_entries_loop(body, int64_t{5}, n, cnt, {}); });
        if (al_is_null(er) || (!(al_tail(er) == n))) {
          return std::nullopt;
        } else {
          const auto ins = put_entries_loop(al_head(er), acc.log, acc.last_idx);
          return replayacc_with_last_idx(replayacc_with_log(acc, al_head(ins)), al_tail(ins));
        }
      }
    } else if (typ == int64_t{3}) {
      if (!(n == int64_t{9})) {
        return std::nullopt;
      } else {
        const auto keep = dec_u60(body, int64_t{1});
        if (keep < int64_t{0}) {
          return std::nullopt;
        } else {
          const auto m1 = drop_after(acc.log, keep, acc.last_idx);
          return replayacc_with_last_idx(
            replayacc_with_log(acc, m1),
            al_if((keep < acc.last_idx), [&]() { return keep; }, [&]() { return acc.last_idx; })
          );
        }
      }
    } else {
      return std::nullopt;
    }
  }
}

/// O(1) structural pre-filter checking whether data at pos can begin a valid WAL frame within [pos, n).
// local
[[nodiscard]] bool frame_header_plausible_p(std::string data, int64_t pos, int64_t n) {
  if (al_fx_add(pos, int64_t{9}) > n) {
    return false;
  } else {
    const auto b0 = al_at(data, pos);
    const auto ty = al_at(data, al_fx_add(pos, int64_t{8}));
    if ((b0 > int64_t{2}) || (ty < int64_t{1}) || (ty > int64_t{3})) {
      return false;
    } else {
      const auto rlen = dec_u32(data, pos);
      const auto rend = al_fx_add(al_fx_add(pos, int64_t{8}), rlen);
      if ((rlen < int64_t{1}) || (rlen > int64_t{33554432}) || (rend > n)) {
        return false;
      } else if (ty == int64_t{3}) {
        return (rlen == int64_t{9});
      } else if (ty == int64_t{1}) {
        return ((rlen >= int64_t{22}) &&
          (al_at(data, al_fx_add(pos, int64_t{17})) <= int64_t{1}) &&
          al_truthy([&]() -> AlVal {
            const auto vcnt = dec_u32(data, al_fx_add(pos, int64_t{26}));
            return ((vcnt >= int64_t{0}) &&
              (vcnt <= int64_t{4096}) &&
              (rlen == al_fx_add(int64_t{22}, al_fx_mul(vcnt, int64_t{8}))));
          }()));
      } else {
        return ((rlen >= int64_t{5}) &&
          al_truthy([&]() -> AlVal {
            const auto cnt = dec_u32(data, al_fx_add(pos, int64_t{9}));
            return al_and(
              (cnt >= int64_t{0}),
              [&]() -> AlVal {
                return al_and(
                  (cnt <= int64_t{1048576}),
                  [&]() -> AlVal {
                    return ((cnt == int64_t{0}) ? (rlen == int64_t{5}) : (rlen >= al_fx_add(int64_t{5}, al_fx_mul(cnt, int64_t{30}))));
                  }
                );
              }
            );
          }()));
      }
    }
  }
}

/// True when body is a structurally well-formed WAL record payload (type 1, 2, or 3).
// local
[[nodiscard]] bool valid_wal_body_p(std::string body) {
  const auto n = al_len(body);
  if (n < int64_t{1}) {
    return false;
  } else {
    const auto typ = al_at_c<0>(body);
    if (typ == int64_t{1}) {
      const auto mr = dec_meta_body(body, int64_t{1}, n);
      return ((!al_is_null(mr)) && (al_at_c<3>(mr) == n));
    } else if (typ == int64_t{2}) {
      if (n < int64_t{5}) {
        return false;
      } else {
        const auto cnt = dec_u32(body, int64_t{1});
        const auto er = al_if((cnt > int64_t{1048576}), [&]() { return nullptr; }, [&]() { return dec_entries_loop(body, int64_t{5}, n, cnt, {}); });
        return ((!al_is_null(er)) && (al_tail(er) == n));
      }
    } else if (typ == int64_t{3}) {
      return ((n == int64_t{9}) && (dec_u60(body, int64_t{1}) >= int64_t{0}));
    } else {
      return false;
    }
  }
}

/// Verify a contiguous chain of chained-CRC, structurally valid WAL frames from pos to exact EOF n.
/// Returns (cons status remaining-crc-budget) where status is 'found, 'miss, or 'budget-exhausted.
// local
[[nodiscard]] std::pair<AlSym, int64_t> valid_frame_chain_p(std::string data, int64_t pos, int64_t n, int64_t prev_crc, int64_t frames, int64_t budget) {
  if (pos == n) {
    return std::pair<AlSym, int64_t>{((frames > int64_t{0}) ? al_sym("found") : al_sym("miss")), budget};
  } else if (!(frame_header_plausible_p(data, pos, n))) {
    return std::pair<AlSym, int64_t>{al_sym("miss"), budget};
  } else {
    const auto rlen = dec_u32(data, pos);
    if (budget < rlen) {
      return std::pair<AlSym, int64_t>{al_sym("budget-exhausted"), int64_t{0}};
    } else {
      const auto bstart = al_fx_add(pos, int64_t{8});
      const auto rend = al_fx_add(bstart, rlen);
      const auto rcrc = dec_u32(data, al_fx_add(pos, int64_t{4}));
      const auto body = al_sub(data, bstart, rend);
      const auto budget1 = al_fx_sub(budget, al_if((rlen > int64_t{0}), [&]() { return rlen; }, [&]() { return int64_t{1}; }));
      if ((wal_body_crc(prev_crc, al_sub(data, pos, al_fx_add(pos, int64_t{4})), body) == rcrc) &&
        valid_wal_body_p(body)) {
        return valid_frame_chain_p(data, rend, n, rcrc, al_fx_add(frames, int64_t{1}), budget1);
      } else {
        return std::pair<AlSym, int64_t>{al_sym("miss"), budget1};
      }
    }
  }
}

/// Bounded forward scan for a contiguous chain of chained-CRC WAL frames ending at exact EOF n.
// local
[[nodiscard]] AlSym has_valid_frame_after_loop(std::string data, int64_t pos, int64_t n, int64_t prev_crc, int64_t crc_budget, int64_t steps_left) {
  if (al_fx_add(pos, int64_t{9}) > n) {
    return al_sym("none");
  } else if ((steps_left <= int64_t{0}) || (crc_budget <= int64_t{0})) {
    return al_sym("budget-exhausted");
  } else if (!(frame_header_plausible_p(data, pos, n))) {
    return has_valid_frame_after_loop(
      data,
      al_fx_add(pos, int64_t{1}),
      n,
      prev_crc,
      crc_budget,
      al_fx_sub(steps_left, int64_t{1})
    );
  } else {
    const auto res = valid_frame_chain_p(data, pos, n, prev_crc, int64_t{0}, crc_budget);
    if (al_eq(al_head(res), al_sym("found"))) {
      return al_sym("found");
    } else if (al_eq(al_head(res), al_sym("budget-exhausted"))) {
      return al_sym("budget-exhausted");
    } else {
      return has_valid_frame_after_loop(
        data,
        al_fx_add(pos, int64_t{1}),
        n,
        prev_crc,
        al_tail(res),
        al_fx_sub(steps_left, int64_t{1})
      );
    }
  }
}

/// Scan [pos, n - 9] for a contiguous chain of chained-CRC WAL frames ending cleanly at exact EOF n.
/// Budgets scale linearly with file length n (steps=n, crc=n+32 MiB) and fail closed if exhausted.
// local
[[nodiscard]] AlSym has_valid_frame_after(std::string data, int64_t pos, int64_t n, int64_t prev_crc) {
  return has_valid_frame_after_loop(data, pos, n, prev_crc, al_fx_add(n, int64_t{33554432}), n);
}

/// Classify a bad frame at off as torn tail or mid-WAL corruption, failing closed on scan budget.
// local
[[nodiscard]] Result<std::tuple<ReplayAcc, int64_t, bool, int64_t>, std::string> classify_tail_scan(std::string data, int64_t off, int64_t n, int64_t rcrc, int64_t prev_crc, ReplayAcc acc, std::string err_msg) {
  const auto scan = has_valid_frame_after(data, al_fx_add(off, int64_t{1}), n, rcrc);
  if (al_eq(scan, al_sym("found"))) {
    return err(err_msg);
  } else if (al_eq(scan, al_sym("budget-exhausted"))) {
    return err("wal recovery scan budget exhausted");
  } else {
    return ok(std::vector<AlVal>{acc, off, true, prev_crc});
  }
}

/// Replay WAL frames from off; returns (Ok #(acc valid-end truncated-p last-crc)) or (Err msg).
// local
[[nodiscard]] Result<std::tuple<ReplayAcc, int64_t, bool, int64_t>, std::string> replay_wal_loop(std::string data, int64_t off, int64_t n, int64_t prev_crc, ReplayAcc acc) {
  if (off == n) {
    return ok(std::vector<AlVal>{acc, off, nullptr, prev_crc});
  } else if (al_fx_sub(n, off) < int64_t{8}) {
    return ok(std::vector<AlVal>{acc, off, true, prev_crc});
  } else {
    const auto rlen = dec_u32(data, off);
    const auto rcrc = dec_u32(data, al_fx_add(off, int64_t{4}));
    const auto body_start = al_fx_add(off, int64_t{8});
    if ((rlen <= int64_t{0}) || (rlen > int64_t{33554432}) || (al_fx_add(body_start, rlen) > n)) {
      return classify_tail_scan(
        data,
        off,
        n,
        rcrc,
        prev_crc,
        acc,
        al_cat("corrupted mid-wal frame length at offset ", al_str(off))
      );
    } else {
      const auto rec_end = al_fx_add(body_start, rlen);
      const auto body = al_sub(data, body_start, rec_end);
      const auto actual = wal_body_crc(prev_crc, al_sub(data, off, al_fx_add(off, int64_t{4})), body);
      if (!(actual == rcrc)) {
        if (rec_end == n) {
          return classify_tail_scan(
            data,
            off,
            n,
            rcrc,
            prev_crc,
            acc,
            al_cat("corrupted wal frame crc at offset ", al_str(off))
          );
        } else {
          return err(al_cat("corrupted wal frame crc at offset ", al_str(off)));
        }
      } else {
        const auto acc1 = apply_wal_body(acc, body);
        if (al_is_null(acc1)) {
          if (rec_end == n) {
            return classify_tail_scan(
              data,
              off,
              n,
              rcrc,
              prev_crc,
              acc,
              al_cat("corrupted wal record body at offset ", al_str(off))
            );
          } else {
            return err(al_cat("corrupted wal record body at offset ", al_str(off)));
          }
        } else {
          return replay_wal_loop(data, rec_end, n, rcrc, (*acc1));
        }
      }
    }
  }
}

/// Collect map keys strictly greater than snap-idx.
// local
[[nodiscard]] std::vector<int64_t> post_snap_keys(std::vector<int64_t> ks, int64_t snap_idx, std::vector<int64_t> acc) {
  if (al_list_empty(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    return post_snap_keys(
      al_tail(ks),
      snap_idx,
      al_if((k > snap_idx), [&]() { return al_cons(k, acc); }, [&]() { return acc; })
    );
  }
}

/// Reverse-append xs onto tail.
// local
[[nodiscard]] std::vector<int64_t> rev_append_i64s(std::vector<int64_t> xs, std::vector<int64_t> tail) {
  if (al_list_empty(xs)) {
    return tail;
  } else {
    return rev_append_i64s(al_tail(xs), al_cons(al_head(xs), tail));
  }
}

/// Split list xs into two halves (a . b) for O(n log n) merge sort.
// local
[[nodiscard]] std::pair<std::vector<int64_t>, std::vector<int64_t>> split_i64s(std::vector<int64_t> xs, std::vector<int64_t> a, std::vector<int64_t> b) {
  if (al_list_empty(xs)) {
    return std::pair<std::vector<int64_t>, std::vector<int64_t>>{a, b};
  } else {
    return split_i64s(al_tail(xs), b, al_cons(al_head(xs), a));
  }
}

/// Merge two ascending i64 lists tail-recursively.
// local
[[nodiscard]] std::vector<int64_t> merge_i64s(std::vector<int64_t> a, std::vector<int64_t> b, std::vector<int64_t> acc) {
  if (al_list_empty(a)) {
    return rev_append_i64s(acc, b);
  } else if (al_list_empty(b)) {
    return rev_append_i64s(acc, a);
  } else if (al_head(a) <= al_head(b)) {
    return merge_i64s(al_tail(a), b, al_cons(al_head(a), acc));
  } else {
    return merge_i64s(a, al_tail(b), al_cons(al_head(b), acc));
  }
}

/// Sort an i64 list in ascending order in O(n log n).
// local
[[nodiscard]] std::vector<int64_t> sort_i64s(std::vector<int64_t> xs) {
  if (al_list_empty(xs) || al_list_empty(al_tail(xs))) {
    return xs;
  } else {
    const auto sp = split_i64s(xs, {}, {});
    return merge_i64s(sort_i64s(al_head(sp)), sort_i64s(al_tail(sp)), {});
  }
}

/// Gather WalEntry records for sorted ascending indices ks.
// local
[[nodiscard]] std::vector<WalEntry> collect_by_keys(std::unordered_map<int64_t, WalEntry> m, std::vector<int64_t> ks, std::vector<WalEntry> acc) {
  if (al_list_empty(ks)) {
    return al_reverse(acc);
  } else {
    return collect_by_keys(m, al_tail(ks), al_cons(al_get(m, al_head(ks)), acc));
  }
}

/// Collect chronological WalEntry list for dense contiguous indices in [idx, hi] without sorting.
/// Guard idx == hi before incrementing so hi = 2^60 - 1 cannot wrap idx to -2^60.
// local
[[nodiscard]] std::vector<WalEntry> collect_post_snap_dense(std::unordered_map<int64_t, WalEntry> m, int64_t idx, int64_t hi, std::vector<WalEntry> acc) {
  if (idx > hi) {
    return al_reverse(acc);
  } else {
    const auto acc1 = al_if(al_has(m, idx), [&]() { return al_cons(al_get(m, idx), acc); }, [&]() { return acc; });
    if (idx == hi) {
      return al_reverse(acc1);
    } else {
      return collect_post_snap_dense(m, al_fx_add(idx, int64_t{1}), hi, acc1);
    }
  }
}

/// Collect chronological WalEntry list for indices > snap-idx: O(n) dense fast path, O(|m| log |m|) sparse fallback.
// local
[[nodiscard]] std::vector<WalEntry> collect_post_snap(std::unordered_map<int64_t, WalEntry> m, int64_t snap_idx, int64_t hi) {
  if ((hi <= snap_idx) || (al_len(m) == int64_t{0})) {
    return {};
  } else if ((snap_idx >= int64_t{0}) && (al_fx_sub(hi, snap_idx) <= al_fx_mul(int64_t{2}, al_len(m)))) {
    return collect_post_snap_dense(m, al_fx_add(snap_idx, int64_t{1}), hi, {});
  } else {
    return collect_by_keys(m, sort_i64s(post_snap_keys(al_map_keys(m), snap_idx, {})), {});
  }
}

/// Decode snap.bin bytes into #(snap-idx snap-term snap-voters snap-kv) or Err.
// local
[[nodiscard]] Result<std::tuple<int64_t, int64_t, std::vector<int64_t>, std::unordered_map<std::string, std::string>>, std::string> decode_snap_file(std::string blob) {
  const auto n = al_len(blob);
  if ((n < int64_t{28}) ||
    (!(al_equal(al_sub(blob, int64_t{0}, int64_t{4}), "RSN1"))) ||
    (!verify_crc(blob))) {
    return err("corrupted snap.bin header or crc");
  } else {
    const auto end = al_fx_sub(n, int64_t{4});
    const auto sidx = dec_u60(blob, int64_t{4});
    const auto stm = dec_u60(blob, int64_t{12});
    const auto vr = dec_voters(blob, int64_t{20}, end);
    if ((sidx < int64_t{0}) ||
      (stm < int64_t{0}) ||
      al_is_null(vr) ||
      (al_fx_add(al_tail(vr), int64_t{4}) > end)) {
      return err("corrupted snap.bin voters");
    } else {
      const auto kcnt = dec_u32(blob, al_tail(vr));
      const auto kvr = dec_kv_loop(blob, al_fx_add(al_tail(vr), int64_t{4}), end, kcnt, {});
      if (al_is_null(kvr) || (!(al_tail(kvr) == end))) {
        return err("corrupted snap.bin kv payload");
      } else {
        return ok(std::vector<AlVal>{sidx, stm, al_head(vr), al_head(kvr)});
      }
    }
  }
}

/// Decode meta.bin bytes (v1 or v2 with immutable base-voters) into #(term voted-for voters base-voters) or Err.
// local
[[nodiscard]] Result<std::tuple<int64_t, std::optional<int64_t>, std::vector<int64_t>, std::vector<int64_t>>, std::string> decode_meta_file(std::string blob) {
  const auto n = al_len(blob);
  if ((n < int64_t{29}) ||
    (!(al_equal(al_sub(blob, int64_t{0}, int64_t{4}), "RMT1"))) ||
    (!verify_crc(blob))) {
    return err("corrupted meta.bin header or crc");
  } else {
    const auto ver = dec_u32(blob, int64_t{4});
    const auto end = al_fx_sub(n, int64_t{4});
    if (ver == int64_t{1}) {
      const auto mr = dec_meta_body(blob, int64_t{8}, end);
      if (al_is_null(mr) || (!(al_at_c<3>(mr) == end))) {
        return err("corrupted meta.bin body");
      } else {
        return ok(std::vector<AlVal>{al_at_c<0>(mr), al_at_c<1>(mr), al_at_c<2>(mr), nullptr});
      }
    } else if (ver == int64_t{2}) {
      const auto mr = dec_meta_body(blob, int64_t{8}, end);
      if (al_is_null(mr)) {
        return err("corrupted meta.bin body");
      } else {
        const auto br = dec_voters(blob, al_at_c<3>(mr), end);
        if (al_is_null(br) || (!(al_tail(br) == end))) {
          return err("corrupted meta.bin base-voters");
        } else {
          return ok(std::vector<AlVal>{al_at_c<0>(mr), al_at_c<1>(mr), al_at_c<2>(mr), al_head(br)});
        }
      }
    } else {
      return err("unsupported meta.bin version");
    }
  }
}

/// Internal recovery helper returning (Ok (cons RaftRecovered last-wal-crc)) or (Err msg).
// local
// effects: (!fs !try)
[[nodiscard]] Result<std::pair<RaftRecovered, int64_t>, std::string> recover_dir_with_crc(std::string dir, std::vector<int64_t> default_voters) {
  const auto sr = read_optional_file(al_cat(dir, "/snap.bin"));
  (void)(sr);
  if (false) {
    return err(e);
  }
  if (false) {
    const auto snap_res = al_if(al_is_null(sblob), [&]() { return ok(std::vector<AlVal>{int64_t{0}, int64_t{0}, default_voters, AlMap{}}); }, [&]() { return decode_snap_file(sblob); });
    (void)(snap_res);
    if (false) {
      return err(e);
    }
    if (false) {
      const auto mr = read_optional_file(al_cat(dir, "/meta.bin"));
      (void)(mr);
      if (false) {
        return err(e);
      }
      if (false) {
        const auto meta_res = al_if(al_is_null(mblob), [&]() { return ok(std::vector<AlVal>{int64_t{0}, nullptr, al_at_c<2>(sp0), al_at_c<2>(sp0)}); }, [&]() { return decode_meta_file(mblob); });
        (void)(meta_res);
        if (false) {
          return err(e);
        }
        if (false) {
          const auto base_vs = al_if((al_is_null(sblob) && (!al_is_null(al_at_c<3>(mp)))), [&]() { return al_at_c<3>(mp); }, [&]() { return al_at_c<2>(sp0); });
          const auto sp = std::vector<AlVal>{al_at_c<0>(sp0), al_at_c<1>(sp0), base_vs, al_at_c<3>(sp0)};
          return recover_wal_stage(
            dir,
            sp,
            std::make_tuple(al_at_c<0>(mp), al_at_c<1>(mp), al_at_c<2>(mp))
          );
        }
        return {};
      }
      return {};
    }
    return {};
  }
  return {};
}

/// Replay snapshot + metadata + WAL from dir, truncating any torn tail and rejecting mid-file corruption.
// effects: (!fs !try)
[[nodiscard]] Result<RaftRecovered, std::string> raft_store_recover_dir(std::string dir, std::vector<int64_t> default_voters) {
  (void)(recover_dir_with_crc(dir, default_voters));
  if (false) {
    return err(e);
  }
  if (false) {
    return ok(al_head(pr));
  }
  return {};
}

/// Stage 2 of recovery: replay wal.bin on top of decoded snapshot sp and metadata mp, returning last CRC.
// local
// effects: (!fs !try)
[[nodiscard]] Result<std::pair<RaftRecovered, int64_t>, std::string> recover_wal_stage(std::string dir, std::tuple<int64_t, int64_t, std::vector<int64_t>, std::unordered_map<std::string, std::string>> sp, std::tuple<int64_t, std::optional<int64_t>, std::vector<int64_t>> mp) {
  const auto wal_path = al_cat(dir, "/wal.bin");
  const auto wr = read_optional_file(wal_path);
  const auto acc0 = make_replayacc(al_at_c<0>(mp), al_at_c<1>(mp), al_at_c<2>(mp), AlMap{}, al_at_c<0>(sp));
  const auto icrc = wal_init_crc();
  (void)(wr);
  if (false) {
    return err(e);
  }
  if (false) {
    if (al_is_null(wblob) || (al_len(wblob) == int64_t{0})) {
      return ok(
        al_cons(make_raftrecovered(
          al_at_c<0>(mp),
          al_at_c<1>(mp),
          al_at_c<2>(mp),
          al_at_c<0>(sp),
          al_at_c<1>(sp),
          al_at_c<2>(sp),
          al_at_c<3>(sp),
          nullptr,
          nullptr
        ), icrc)
      );
    } else if (al_len(wblob) < int64_t{8}) {
      (void)(truncate_wal_file(wal_path, int64_t{0}));
      if (false) {
        return err(e);
      }
      if (false) {
        return ok(
          al_cons(make_raftrecovered(
            al_at_c<0>(mp),
            al_at_c<1>(mp),
            al_at_c<2>(mp),
            al_at_c<0>(sp),
            al_at_c<1>(sp),
            al_at_c<2>(sp),
            al_at_c<3>(sp),
            nullptr,
            true
          ), icrc)
        );
      }
      return {};
    } else if ((!(al_equal(al_sub(wblob, int64_t{0}, int64_t{4}), "RWL2"))) ||
      (!(dec_u32(wblob, int64_t{4}) == int64_t{2}))) {
      return err("corrupted wal.bin magic header");
    } else {
      (void)(replay_wal_loop(wblob, int64_t{8}, al_len(wblob), icrc, acc0));
      if (false) {
        return err(e);
      }
      if (false) {
        const auto acc1 = al_at_c<0>(res);
        const auto valid_end = al_at_c<1>(res);
        const auto trunc_p = al_at_c<2>(res);
        const auto last_crc = al_at_c<3>(res);
        const auto tr_ok = al_if(al_truthy(trunc_p), [&]() { return truncate_wal_file(wal_path, valid_end); }, [&]() { return ok(true); });
        (void)(tr_ok);
        if (false) {
          return err(e);
        }
        if (false) {
          const auto es = collect_post_snap(acc1.log, al_at_c<0>(sp), acc1.last_idx);
          return ok(
            al_cons(make_raftrecovered(
              acc1.term,
              acc1.voted_for,
              acc1.voters,
              al_at_c<0>(sp),
              al_at_c<1>(sp),
              al_at_c<2>(sp),
              al_at_c<3>(sp),
              es,
              trunc_p
            ), last_crc)
          );
        }
        return {};
      }
      return {};
    }
  }
  return {};
}

/// Open wal.bin in append mode, writing the 8-byte header when creating a new/empty file.
// local
// effects: !fs
[[nodiscard]] int64_t open_wal_append(std::string dir) {
  const auto wpath = al_cat(dir, "/wal.bin");
  const auto fd = fd_open(wpath, int64_t{102}, int64_t{420});
  if (fd < int64_t{0}) {
    return int64_t{-1};
  } else {
    const auto sz = fd_size(fd);
    if (sz == int64_t{0}) {
      if (append_sync(fd, wal_header()) && (fd_fsync_dir(dir) >= int64_t{0})) {
        return fd;
      } else {
        (void)(fd_close(fd));
        return int64_t{-1};
      }
    } else {
      return fd;
    }
  }
}

/// Close an open WAL fd and drop its cached chain CRC for node-id if present.
// local
// effects: !fs
[[nodiscard]] StoreHandles close_node_handle(StoreHandles h, int64_t node_id) {
  const auto fds = h.fds;
  const auto crcs = h.crcs;
  if (al_has(fds, node_id)) {
    const auto fd = al_get(fds, node_id);
    if (fd >= int64_t{0}) {
      (void)(fd_close(fd));
    } else {
      (void)(int64_t{0});
    }
    return make_storehandles(
      al_del(fds, node_id),
      al_if(al_has(crcs, node_id), [&]() { return al_del(crcs, node_id); }, [&]() { return crcs; })
    );
  } else {
    return make_storehandles(
      fds,
      al_if(al_has(crcs, node_id), [&]() { return al_del(crcs, node_id); }, [&]() { return crcs; })
    );
  }
}

/// Close all open WAL fds on shutdown.
// local
// effects: !fs
[[nodiscard]] bool close_all_fds(std::unordered_map<int64_t, int64_t> fds, std::vector<int64_t> ks) {
  if (al_list_empty(ks)) {
    return true;
  } else {
    const auto fd = al_get(fds, al_head(ks));
    if (fd >= int64_t{0}) {
      (void)(fd_close(fd));
    } else {
      (void)(int64_t{0});
    }
    return close_all_fds(fds, al_tail(ks));
  }
}

/// Handle StoreInitNode: ensure dir, recover/verify disk state, persist initial meta.bin if absent, open WAL fd.
// local
// effects: (!fs !actors !try)
[[nodiscard]] StoreHandles handle_init_node(std::string data_dir, StoreHandles h, int64_t node_id, std::vector<int64_t> default_voters, AlPid<RaftStoreReply> reply_to) {
  (void)(ensure_dir(data_dir));
  const auto ndir = raft_store_node_dir(data_dir, node_id);
  (void)(ensure_dir(ndir));
  const auto h0 = close_node_handle(h, node_id);
  (void)(recover_dir_with_crc(ndir, default_voters));
  if (false) {
    (void)(al_send(reply_to, StoreRecRes{err(e)}));
    return h0;
  }
  if (false) {
    const auto rec = al_head(pr);
    const auto last_crc = al_tail(pr);
    const auto mpath = al_cat(ndir, "/meta.bin");
    const auto mexist = read_optional_file(mpath);
    const auto init_meta_res = [&]() -> AlVal {
      (void)(mexist);
      if (false) {
        return err(e);
      }
      if (false) {
        return write_atomic(
          ndir,
          mpath,
          encode_meta_file(rec.term, rec.voted_for, rec.voters, rec.snap_voters)
        );
      }
      if (false) {
        return ok(true);
      }
      return nullptr;
    }();
    (void)(init_meta_res);
    if (false) {
      (void)(al_send(reply_to, StoreRecRes{err(e)}));
      return h0;
    }
    if (false) {
      const auto fd = open_wal_append(ndir);
      if (fd < int64_t{0}) {
        (void)(al_send(reply_to, StoreRecRes{err(al_cat("failed to open wal.bin in ", ndir))}));
        return h0;
      } else {
        (void)(al_send(reply_to, StoreRecRes{ok(rec)}));
        return make_storehandles(al_put(h0.fds, node_id, fd), al_put(h0.crcs, node_id, last_crc));
      }
    }
    return {};
  }
  return {};
}

/// Handle StoreSaveSnap: atomic snap.bin + atomic meta.bin + atomic compacted wal.bin rewrite.
/// Keeps the old WAL fd and chain CRC intact until the replacement wal.bin is atomically renamed and reopened.
// local
// effects: (!fs !actors !try)
[[nodiscard]] StoreHandles handle_save_snap(std::string data_dir, StoreHandles h, int64_t node_id, int64_t term, std::optional<int64_t> voted_for, std::vector<int64_t> voters, int64_t sidx, int64_t sterm, std::vector<int64_t> svoters, std::unordered_map<std::string, std::string> skv, std::vector<WalEntry> rem, AlPid<RaftStoreReply> reply_to) {
  const auto ndir = raft_store_node_dir(data_dir, node_id);
  const auto sbytes = encode_snap_file(sidx, sterm, svoters, skv);
  (void)(write_atomic(ndir, al_cat(ndir, "/snap.bin"), sbytes));
  if (false) {
    (void)(al_send(reply_to, StoreAck{false, e}));
    return h;
  }
  if (false) {
    const auto mbytes = encode_meta_file(term, voted_for, voters, svoters);
    (void)(write_atomic(ndir, al_cat(ndir, "/meta.bin"), mbytes));
    if (false) {
      (void)(al_send(reply_to, StoreAck{false, e}));
      return h;
    }
    if (false) {
      const auto mfr = encode_wal_meta(wal_init_crc(), term, voted_for, voters);
      const auto afr = al_if(al_list_empty(rem), [&]() { return al_cons("", al_tail(mfr)); }, [&]() { return encode_wal_append(al_tail(mfr), rem); });
      const auto wbytes = al_cat(wal_header(), al_head(mfr), al_head(afr));
      const auto final_crc = al_tail(afr);
      (void)(write_atomic(ndir, al_cat(ndir, "/wal.bin"), wbytes));
      if (false) {
        (void)(al_send(reply_to, StoreAck{false, e}));
        return h;
      }
      if (false) {
        const auto new_fd = open_wal_append(ndir);
        if (new_fd < int64_t{0}) {
          const auto h0 = close_node_handle(h, node_id);
          (void)(al_send(reply_to, StoreAck{false, "reopen wal failed"}));
          return h0;
        } else {
          const auto h0 = close_node_handle(h, node_id);
          (void)(al_send(reply_to, StoreAck{true, ""}));
          return make_storehandles(al_put(h0.fds, node_id, new_fd), al_put(h0.crcs, node_id, final_crc));
        }
      }
      return {};
    }
    return {};
  }
  return {};
}

/// Append one pre-encoded chained WAL frame for nid, updating its chain CRC iff append-sync succeeds.
// local
// effects: !fs
[[nodiscard]] std::pair<bool, StoreHandles> append_chained_frame(StoreHandles h, int64_t nid, std::pair<std::string, int64_t> fr) {
  const auto fds = h.fds;
  const auto fd = al_map_get_or(fds, nid, int64_t{-1});
  const auto ok = al_if((fd >= int64_t{0}), [&]() { return append_sync(fd, al_head(fr)); }, [&]() { return nullptr; });
  if (al_truthy(ok)) {
    return std::pair<bool, StoreHandles>{true, make_storehandles(fds, al_put(h.crcs, nid, al_tail(fr)))};
  } else {
    return std::pair<bool, StoreHandles>{nullptr, h};
  }
}

/// Storage actor event loop owning all open WAL descriptors and chain CRCs for one persistent cluster.
// local
// effects: (!fs !actors !try)
[[nodiscard]] AlSym store_actor_loop(std::string data_dir, StoreHandles h) {
  const auto xar_msg = al_recv(); // recv-match
  if (const auto* xar_v = al_get_if<StoreInitNode>(xar_msg)) {
    const auto nid = xar_v->node_id;
    const auto dflt = xar_v->default_voters;
    const auto reply_to = xar_v->reply_to;
    return store_actor_loop(data_dir, handle_init_node(data_dir, h, nid, dflt, reply_to));
  }
  if (const auto* xar_v = al_get_if<StoreSaveMeta>(xar_msg)) {
    const auto nid = xar_v->node_id;
    const auto term = xar_v->term;
    const auto vf = xar_v->voted_for;
    const auto voters = xar_v->voters;
    const auto base_voters = xar_v->base_voters;
    const auto reply_to = xar_v->reply_to;
    const auto ndir = raft_store_node_dir(data_dir, nid);
    const auto prev = al_map_get_or(h.crcs, nid, wal_init_crc());
    const auto res1 = append_chained_frame(h, nid, encode_wal_meta(prev, term, vf, voters));
    const auto ok1 = al_head(res1);
    const auto h1 = al_tail(res1);
    const auto ok2 = [&]() -> AlVal {
      if (al_truthy(ok1)) {
        (void)(write_atomic(
          ndir,
          al_cat(ndir, "/meta.bin"),
          encode_meta_file(term, vf, voters, base_voters)
        ));
        if (false) {
          return true;
        }
        if (false) {
          return nullptr;
        }
        return nullptr;
      } else {
        return nullptr;
      }
    }();
    (void)(al_send(reply_to, StoreAck{al_truthy(ok2), (al_truthy(ok2) ? al_str("") : al_str("save-meta failed"))}));
    return store_actor_loop(data_dir, h1);
  }
  if (const auto* xar_v = al_get_if<StoreAppend>(xar_msg)) {
    const auto nid = xar_v->node_id;
    const auto entries = xar_v->entries;
    const auto reply_to = xar_v->reply_to;
    if (al_is_null(entries)) {
      (void)(al_send(reply_to, StoreAck{true, ""}));
      return store_actor_loop(data_dir, h);
    } else {
      const auto prev = al_map_get_or(h.crcs, nid, wal_init_crc());
      const auto res = append_chained_frame(h, nid, encode_wal_append(prev, entries));
      const auto ok = al_head(res);
      (void)(al_send(reply_to, StoreAck{al_truthy(ok), (al_truthy(ok) ? al_str("") : al_str("wal-append failed"))}));
      return store_actor_loop(data_dir, al_tail(res));
    }
  }
  if (const auto* xar_v = al_get_if<StoreTruncate>(xar_msg)) {
    const auto nid = xar_v->node_id;
    const auto keep_idx = xar_v->keep_index;
    const auto reply_to = xar_v->reply_to;
    const auto prev = al_map_get_or(h.crcs, nid, wal_init_crc());
    const auto res = append_chained_frame(h, nid, encode_wal_truncate(prev, keep_idx));
    const auto ok = al_head(res);
    (void)(al_send(reply_to, StoreAck{al_truthy(ok), (al_truthy(ok) ? al_str("") : al_str("wal-truncate failed"))}));
    return store_actor_loop(data_dir, al_tail(res));
  }
  if (const auto* xar_v = al_get_if<StoreSaveSnap>(xar_msg)) {
    const auto nid = xar_v->node_id;
    const auto term = xar_v->term;
    const auto vf = xar_v->voted_for;
    const auto voters = xar_v->voters;
    const auto sidx = xar_v->snap_index;
    const auto sterm = xar_v->snap_term;
    const auto svoters = xar_v->snap_voters;
    const auto skv = xar_v->snap_kv;
    const auto rem = xar_v->rem_entries;
    const auto reply_to = xar_v->reply_to;
    return store_actor_loop(
      data_dir,
      handle_save_snap(
        data_dir,
        h,
        nid,
        term,
        vf,
        voters,
        sidx,
        sterm,
        svoters,
        skv,
        rem,
        reply_to
      )
    );
  }
  if (const auto* xar_v = al_get_if<StoreCloseNode>(xar_msg)) {
    const auto nid = xar_v->node_id;
    const auto reply_to = xar_v->reply_to;
    const auto h1 = close_node_handle(h, nid);
    (void)(al_send(reply_to, StoreAck{true, ""}));
    return store_actor_loop(data_dir, h1);
  }
  if (const auto* xar_v = al_get_if<StoreShutdown>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    (void)(close_all_fds(h.fds, al_map_keys(h.fds)));
    (void)(al_send(reply_to, StoreAck{true, ""}));
    return al_sym("stopped");
  }
  return {};
}

/// Forward msg to the dedicated storage worker actor for nid, spawning it lazily on first use.
// local
// effects: (!fs !actors !try)
[[nodiscard]] std::unordered_map<int64_t, AlPid<RaftStoreMsg>> dispatch_to_node(std::string data_dir, std::unordered_map<int64_t, AlPid<RaftStoreMsg>> workers, int64_t nid, RaftStoreMsg msg) {
  if (al_has(workers, nid)) {
    (void)(al_send(al_get(workers, nid), msg));
    return workers;
  } else {
    const auto w = al_spawn(store_actor_loop, al_list(data_dir, make_storehandles(AlMap{}, AlMap{})));
    (void)(al_send(w, msg));
    return al_put(workers, nid, w);
  }
}

/// Monitor and send StoreShutdown to every worker in keys in parallel, returning the set of monitored PIDs.
// local
// effects: !actors
[[nodiscard]] std::unordered_map<AlPid<RaftStoreMsg>, bool> send_shutdown_all(std::unordered_map<int64_t, AlPid<RaftStoreMsg>> workers, std::vector<int64_t> keys, std::unordered_map<AlPid<RaftStoreMsg>, bool> pend) {
  if (al_list_empty(keys)) {
    return pend;
  } else {
    const auto w = al_get(workers, al_head(keys));
    (void)(al_monitor(w));
    (void)(al_send(w, StoreShutdown{al_self()}));
    return send_shutdown_all(workers, al_tail(keys), al_put(pend, w, true));
  }
}

/// Wait until every monitored worker in pend exits (so every WAL fd is closed) and verify all total
/// workers reported StoreAck ok before exiting. Each worker sends StoreAck before returning so FIFO
/// per-sender ordering guarantees StoreAck arrives before its 3-tuple (list 'down p reason) notice.
// local
// effects: !actors
[[nodiscard]] bool await_shutdown_all(std::unordered_map<AlPid<RaftStoreMsg>, bool> pend, int64_t total, int64_t acks, bool ok) {
  if (al_len(pend) == int64_t{0}) {
    return (ok && (acks == total));
  } else {
    const auto xar_msg = al_recv_timeout(int64_t{5000}); // recv-match
    if (al_is_null(xar_msg)) {
      return false;
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<StoreAck>(xar_m)) {
        const auto b = xar_v->ok;
        return await_shutdown_all(pend, total, al_fx_add(acks, int64_t{1}), (ok && al_truthy(b)));
      }
      if (al_is_pair(xar_m) &&
        al_eq(al_head(xar_m), al_sym("down")) &&
        (al_is_pair(al_tail(xar_m)) &&
          (al_is_pair(al_tail(al_tail(xar_m))) && al_is_null(al_tail(al_tail(al_tail(xar_m))))))) {
        const auto p = al_head(al_tail(xar_m));
        if (al_has(pend, p)) {
          return await_shutdown_all(al_del(pend, p), total, acks, ok);
        }
      }
      return false;
    }
  }
}

/// Dispatcher actor routing each replica's disk operations to its own per-node storage worker so
/// independent replicas execute WAL/meta/snapshot fsyncs concurrently without cross-node serialization.
// local
// effects: (!fs !actors !try)
[[nodiscard]] AlSym store_dispatch_loop(std::string data_dir, std::unordered_map<int64_t, AlPid<RaftStoreMsg>> workers) {
  const auto xar_msg = al_recv(); // recv-match
  if (const auto* xar_v = al_get_if<StoreInitNode>(xar_msg)) {
    const auto nid = xar_v->node_id;
    const auto dflt = xar_v->default_voters;
    const auto reply_to = xar_v->reply_to;
    return store_dispatch_loop(
      data_dir,
      dispatch_to_node(data_dir, workers, nid, StoreInitNode{nid, dflt, reply_to})
    );
  }
  if (const auto* xar_v = al_get_if<StoreSaveMeta>(xar_msg)) {
    const auto nid = xar_v->node_id;
    const auto term = xar_v->term;
    const auto vf = xar_v->voted_for;
    const auto voters = xar_v->voters;
    const auto base_voters = xar_v->base_voters;
    const auto reply_to = xar_v->reply_to;
    return store_dispatch_loop(
      data_dir,
      dispatch_to_node(
        data_dir,
        workers,
        nid,
        StoreSaveMeta{nid, term, vf, voters, base_voters, reply_to}
      )
    );
  }
  if (const auto* xar_v = al_get_if<StoreAppend>(xar_msg)) {
    const auto nid = xar_v->node_id;
    const auto entries = xar_v->entries;
    const auto reply_to = xar_v->reply_to;
    return store_dispatch_loop(
      data_dir,
      dispatch_to_node(data_dir, workers, nid, StoreAppend{nid, entries, reply_to})
    );
  }
  if (const auto* xar_v = al_get_if<StoreTruncate>(xar_msg)) {
    const auto nid = xar_v->node_id;
    const auto keep_idx = xar_v->keep_index;
    const auto reply_to = xar_v->reply_to;
    return store_dispatch_loop(
      data_dir,
      dispatch_to_node(data_dir, workers, nid, StoreTruncate{nid, keep_idx, reply_to})
    );
  }
  if (const auto* xar_v = al_get_if<StoreSaveSnap>(xar_msg)) {
    const auto nid = xar_v->node_id;
    const auto term = xar_v->term;
    const auto vf = xar_v->voted_for;
    const auto voters = xar_v->voters;
    const auto sidx = xar_v->snap_index;
    const auto sterm = xar_v->snap_term;
    const auto svoters = xar_v->snap_voters;
    const auto skv = xar_v->snap_kv;
    const auto rem = xar_v->rem_entries;
    const auto reply_to = xar_v->reply_to;
    return store_dispatch_loop(
      data_dir,
      dispatch_to_node(
        data_dir,
        workers,
        nid,
        StoreSaveSnap{nid, term, vf, voters, sidx, sterm, svoters, skv, rem, reply_to}
      )
    );
  }
  if (const auto* xar_v = al_get_if<StoreCloseNode>(xar_msg)) {
    const auto nid = xar_v->node_id;
    const auto reply_to = xar_v->reply_to;
    if (al_has(workers, nid)) {
      (void)(al_send(al_get(workers, nid), StoreCloseNode{nid, reply_to}));
      return store_dispatch_loop(data_dir, workers);
    } else {
      (void)(al_send(reply_to, StoreAck{true, ""}));
      return store_dispatch_loop(data_dir, workers);
    }
  }
  if (const auto* xar_v = al_get_if<StoreShutdown>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    (void)(al_spawn([=]() -> AlVal {
      const auto pend = send_shutdown_all(workers, al_map_keys(workers), {});
      const auto ok = await_shutdown_all(pend, al_len(pend), int64_t{0}, true);
      (void)(al_send(reply_to, StoreAck{al_truthy(ok), (al_truthy(ok) ? al_str("") : al_str("store worker shutdown failed"))}));
      return al_sym("stopped");
    }, nullptr));
    return al_sym("stopped");
  }
  return {};
}

/// Copy entries with key in [from, to] into acc; falls back to map-fold when the span exceeds map size.
template <typename V = AlVal>
[[nodiscard]] std::unordered_map<int64_t, V> map_copy_range(std::unordered_map<int64_t, V> src, int64_t from, int64_t to, std::unordered_map<int64_t, V> acc) {
  if (from > to) {
    return acc;
  } else if ((from < int64_t{0}) || (to < int64_t{0}) || (al_fx_sub(to, from) > al_len(src))) {
    return al_map_fold([=](std::unordered_map<int64_t, V> a, int64_t k, V val) -> std::unordered_map<int64_t, V> {
      if ((k >= from) && (k <= to)) {
        return al_put(a, k, val);
      } else {
        return a;
      }
    }, acc, src);
  } else {
    const auto acc1 = al_if(al_has(src, from), [&]() { return al_put(acc, from, al_get(src, from)); }, [&]() { return acc; });
    if (from == to) {
      return acc1;
    } else {
      return map_copy_range(src, al_fx_add(from, int64_t{1}), to, acc1);
    }
  }
}

/// Remove every entry with key in [from, to]; falls back to map-fold when the span exceeds map size.
template <typename V = AlVal>
[[nodiscard]] std::unordered_map<int64_t, V> map_drop_range(std::unordered_map<int64_t, V> m, int64_t from, int64_t to) {
  if (from > to) {
    return m;
  } else if ((from < int64_t{0}) || (to < int64_t{0}) || (al_fx_sub(to, from) > al_len(m))) {
    return al_map_fold([=](std::unordered_map<int64_t, V> a, int64_t k, V val) -> std::unordered_map<int64_t, V> {
      if ((k >= from) && (k <= to)) {
        return a;
      } else {
        return al_put(a, k, val);
      }
    }, AlMap{}, m);
  } else {
    const auto m1 = al_if(al_has(m, from), [&]() { return al_del(m, from); }, [&]() { return m; });
    if (from == to) {
      return m1;
    } else {
      return map_drop_range(m1, al_fx_add(from, int64_t{1}), to);
    }
  }
}

/// Spawn the per-cluster durable storage actor rooted at data-dir.
// effects: (!fs !actors !try)
[[nodiscard]] AlPid<RaftStoreMsg> raft_store_actor_start(std::string data_dir) {
  (void)(ensure_dir(data_dir));
  return al_spawn(store_dispatch_loop, al_list(data_dir, AlMap{}));
}

}  // namespace acr_raft_store

