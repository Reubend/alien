// [Alien pure view (cpp) | 132 fns, 0 structs | 0 effectful]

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
template <typename C, typename I> inline auto al_vec_ref(const C& c, const I& i) { return al_at(c, i); }
inline std::vector<int64_t> al_i64_vec_make(int64_t n, int64_t v) { return std::vector<int64_t>(static_cast<std::size_t>(n > 0 ? n : 0), v); }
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
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}

[[nodiscard]] AlVal xa_be_x64_emit_switch_jtbl_tmp(auto src_bid, auto op_scrut, auto scrut_val_p, auto mn, auto span, auto def_bref, auto def_entry, auto def_target, auto direct_def_p, auto jtbl_lbl, auto tramps, auto next_bid, auto air_fn, auto ctx, auto st3);
[[nodiscard]] AlVal xa_be_x64_switch_masked_p(auto air_fn, auto bid, auto nm, auto span);
[[nodiscard]] AlVal xa_be_x64_switch_masked_loop(auto insts, auto i, auto nm, auto span);
[[nodiscard]] AlVal xa_be_x64_wr_test_info(auto prev_ins, auto last_ins, auto use_cnt_m);
[[nodiscard]] AlVal xa_be_x64_lower_term_tailcall_rt(auto args, auto term, auto valtbl, auto loc_map, auto vmap, auto fr, auto data_map, auto st);
[[nodiscard]] AlVal xa_be_x64_emit_seq(auto xs, auto st);
[[nodiscard]] AlVal xa_be_x64_lower_term_catch_ret(auto args, auto loc_map, auto vmap, auto fr, auto data_map, auto st);
[[nodiscard]] AlVal xa_be_x64_lower_term_trap(auto args, auto air_fn, auto loc_map, auto vmap, auto fr, auto data_map, auto st);
[[nodiscard]] AlVal xa_be_x64_try_sib_mem_tail(auto insts, auto m_idx, auto n, auto pname, auto bg, auto ig, auto k, auto air_fn, auto ctx, auto st);
[[nodiscard]] AlVal xa_be_x64_try_rotate(auto insts, auto i, auto n, auto air_fn, auto ctx, auto st);
[[nodiscard]] AlVal xa_be_x64_try_vload_widen(auto ins0, auto ins1, auto ctx, auto st);
[[nodiscard]] AlVal xa_be_x64_resolve_bref(auto bref, auto bjoin_m, auto hops);
[[nodiscard]] AlVal xa_be_x64_cold_ord_seed(auto blks, int64_t i, int64_t n, auto bjoin_m, auto m);
[[nodiscard]] AlVal xa_be_x64_cold_ord_grow(auto blks, int64_t i, int64_t n, auto cm, auto out);
[[nodiscard]] AlVal xa_be_x64_partition_cold_loop(auto ord, auto blks, auto cm, auto hot_acc, auto cold_acc);
[[nodiscard]] AlVal xa_be_x64_block_label(auto labels, auto bid);
[[nodiscard]] AlVal xa_be_x64_chk_one_inst_ext(auto ins, auto op, auto idx, auto errs);

/// Collect (dst-param-loc . src-arg-loc) parallel-copy pairs for variable arguments on a block edge; 32-byte vector
/// params move as "ymmN" register pairs (all 256 bits), never through 16-byte slots.
[[nodiscard]] AlVal xa_be_x64_bref_var_pairs(auto bparams, auto arg_ops, auto vmap, auto loc_map, auto vrep_m, auto acc) {
  if (al_is_null(bparams) || al_is_null(arg_ops)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(bparams);
    const auto aop = al_head(arg_ops);
    const auto dvid = al_if(al_eq(xa_air_v_op_tag(aop), al_sym("var")), [&]() { return xa_air_ra_vmap_get(vmap, xa_air_v_param_name(p)); }, [&]() { return nullptr; });
    const auto svid = al_if(al_is_null(dvid), [&]() { return nullptr; }, [&]() { return xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(aop)); });
    const auto dloc = al_if(al_is_null(svid), [&]() { return nullptr; }, [&]() { return al_get(loc_map, dvid); });
    const auto sloc = al_if(al_is_null(dloc), [&]() { return nullptr; }, [&]() { return al_get(loc_map, svid); });
    const auto acc1 = [&]() -> AlVal {
      if (al_is_null(sloc)) {
        return acc;
      } else if (xa_be_x64_v_bytes(xa_air_v_param_type(p)) > int64_t{16}) {
        return al_cons(al_cons(xa_be_x64_ymm_loc(dloc), xa_be_x64_ymm_loc(sloc)), acc);
      } else {
        return al_cons(al_cons(xa_air_ra_parcopy_tag_loc(dvid, dloc, vrep_m), xa_air_ra_parcopy_tag_loc(svid, sloc, vrep_m)), acc);
      }
    }();
    return xa_be_x64_bref_var_pairs(
      al_tail(bparams),
      al_tail(arg_ops),
      vmap,
      loc_map,
      vrep_m,
      acc1
    );
  }
}

/// Whether any edge-copy pair moves a 256-bit "ymmN" register location.
[[nodiscard]] AlVal xa_be_x64_pairs_have_ymm_p(auto pairs) {
  if (al_is_null(pairs)) {
    return nullptr;
  } else if ((xa_be_x64_ymm_id(al_head(al_head(pairs))) >= int64_t{0}) ||
    (xa_be_x64_ymm_id(al_tail(al_head(pairs))) >= int64_t{0})) {
    return true;
  } else {
    return xa_be_x64_pairs_have_ymm_p(al_tail(pairs));
  }
}

/// Rename every "xmmN" register location of an edge holding a 256-bit copy to "ymmN" so parallel-copy moves all 256 bits.
[[nodiscard]] AlVal xa_be_x64_pairs_widen(auto pairs, auto acc) {
  if (al_is_null(pairs)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(pairs);
    const auto d = al_head(p);
    const auto s = al_tail(p);
    const auto d1 = al_if((xa_be_x64_xmm_id(d) >= int64_t{0}), [&]() { return al_cat("ymm", al_str(xa_be_x64_xmm_id(d))); }, [&]() { return d; });
    const auto s1 = al_if((xa_be_x64_xmm_id(s) >= int64_t{0}), [&]() { return al_cat("ymm", al_str(xa_be_x64_xmm_id(s))); }, [&]() { return s; });
    return xa_be_x64_pairs_widen(al_tail(pairs), al_cons(al_cons(d1, s1), acc));
  }
}

/// Resolve SSA block-argument variable transfers on an outgoing edge into a cycle-free move list
/// (fast-pathing 0/1-move non-SIMD edges to skip YMM widening and full parallel-copy cycle resolution).
[[nodiscard]] AlVal xa_be_x64_bref_edge_movs(auto bref, auto air_fn, auto ctx) {
  const auto bargs = xa_air_v_op_arg2(bref);
  if (al_is_null(bargs)) {
    return nullptr;
  } else {
    const auto fr = al_at_c<4>(ctx);
    const auto dblk = xa_air_v_blk_at(
      xa_air_fn_blocks(air_fn),
      al_get(al_at_c<7>(ctx), xa_air_v_op_arg1(bref))
    );
    const auto pairs0 = xa_be_x64_bref_var_pairs(
      xa_air_blk_params(dblk),
      bargs,
      al_at_c<3>(ctx),
      al_at_c<2>(ctx),
      xa_be_x64_fr_vrep_m(fr),
      nullptr
    );
    if (al_is_null(pairs0)) {
      return nullptr;
    } else {
      const auto pairs = al_if((al_truthy(xa_be_x64_fr_has_simd(fr)) && al_truthy(xa_be_x64_pairs_have_ymm_p(pairs0))), [&]() { return xa_be_x64_pairs_widen(pairs0, nullptr); }, [&]() { return pairs0; });
      if (al_is_null(al_tail(pairs))) {
        const auto d = al_head(al_head(pairs));
        const auto s = al_tail(al_head(pairs));
        if (al_equal(d, s)) {
          return nullptr;
        } else {
          return al_list(al_list(al_sym("mov"), d, s));
        }
      } else {
        const auto movs = xa_be_x64_resolve_parcopy_fr(pairs, fr);
        if (al_is_pair(movs) && al_eq(al_head(movs), al_sym("err"))) {
          throw std::runtime_error(al_str(al_cat("Edge parcopy error: ", al_nth(int64_t{1}, movs))));
        } else {
          return movs;
        }
      }
    }
  }
}

/// Materialize constant block arguments into their target block-parameter locations on an outgoing edge.
[[nodiscard]] AlVal xa_be_x64_const_edge_args(auto bparams, auto arg_ops, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  if (al_is_null(bparams) || al_is_null(arg_ops)) {
    return st;
  } else {
    const auto p = al_head(bparams);
    const auto aop = al_head(arg_ops);
    return xa_be_x64_const_edge_args(
      al_tail(bparams),
      al_tail(arg_ops),
      loc_map,
      vmap,
      fr,
      data_map,
      [&]() -> AlVal {
        if (al_eq(xa_air_v_op_tag(aop), al_sym("var"))) {
          return st;
        } else {
          return xa_be_x64_move_op_to_xloc(
            xa_be_x64_vreg_loc(xa_air_v_param_name(p), loc_map, vmap, fr),
            aop,
            loc_map,
            vmap,
            fr,
            xa_air_v_type_is_p(xa_air_v_param_type(p), "val"),
            data_map,
            st
          );
        }
      }()
    );
  }
}

/// Return true if a block reference passes any non-variable (constant) edge argument.
[[nodiscard]] AlVal xa_be_x64_edge_has_const_p(auto arg_ops) {
  if (al_is_null(arg_ops)) {
    return nullptr;
  } else if (!(al_eq(xa_air_v_op_tag(al_head(arg_ops)), al_sym("var")))) {
    return true;
  } else {
    return xa_be_x64_edge_has_const_p(al_tail(arg_ops));
  }
}

/// Check whether branching to a block reference requires emitting any variable/constant edge copies or loop-header GC scrubs.
[[nodiscard]] AlVal xa_be_x64_bref_has_copies_p(auto bref, auto air_fn, auto ctx) {
  const auto bargs = xa_air_v_op_arg2(bref);
  return al_or(
    al_and(
      (!al_is_null(bargs)),
      [&]() -> AlVal {
        return al_or(
          xa_be_x64_edge_has_const_p(bargs),
          [&]() -> AlVal {
            return al_is_pair(xa_be_x64_bref_edge_movs(bref, air_fn, ctx));
          }
        );
      }
    ),
    [&]() -> AlVal {
      return al_is_pair(xa_be_x64_backedge_scrub_locs(bref, air_fn, ctx));
    }
  );
}

/// Emit pre-resolved variable parcopy moves, constant argument materializations, and loop-header dead GC-slot scrubs.
[[nodiscard]] AlVal xa_be_x64_emit_edge_copies_movs(auto movs, auto bref, auto air_fn, auto ctx, auto st) {
  const auto bargs = xa_air_v_op_arg2(bref);
  const auto slocs = xa_be_x64_backedge_scrub_locs(bref, air_fn, ctx);
  const auto fr = al_at_c<4>(ctx);
  const auto st1 = al_if(al_is_null(movs), [&]() { return st; }, [&]() { return xa_be_x64_emit_parcopy_movs(movs, fr, st); });
  const auto st2 = [&]() -> AlVal {
    if (al_is_null(bargs)) {
      return st1;
    } else {
      const auto dblk = xa_air_v_blk_at(
        xa_air_fn_blocks(air_fn),
        al_get(al_at_c<7>(ctx), xa_air_v_op_arg1(bref))
      );
      return xa_be_x64_const_edge_args(
        xa_air_blk_params(dblk),
        bargs,
        al_at_c<2>(ctx),
        al_at_c<3>(ctx),
        fr,
        al_at_c<1>(ctx),
        st1
      );
    }
  }();
  if (al_is_null(slocs)) {
    return st2;
  } else {
    return xa_be_x64_emit_scrub_list(slocs, fr, st2);
  }
}

/// Resolve and emit all variable/constant SSA block-argument transfers and loop-header GC scrubs for one CFG edge.
[[nodiscard]] AlVal xa_be_x64_emit_edge_copies([[maybe_unused]] auto src_bid, auto bref, auto air_fn, auto ctx, auto st) {
  return xa_be_x64_emit_edge_copies_movs(
    xa_be_x64_bref_edge_movs(bref, air_fn, ctx),
    bref,
    air_fn,
    ctx,
    st
  );
}

/// Emit edge copies for a block reference and jump to its label unless it falls through to next-bid.
[[nodiscard]] AlVal xa_be_x64_emit_jump_to_bref(auto src_bid, auto bref0, auto next_bid, auto air_fn, auto ctx, auto st) {
  const auto bjoin_m = al_at_c<9>(ctx);
  const auto bref = al_if(al_is_null(bjoin_m), [&]() { return bref0; }, [&]() { return xa_be_x64_resolve_bref(bref0, bjoin_m, int64_t{6}); });
  const auto dst_bid = al_get(al_at_c<7>(ctx), xa_air_v_op_arg1(bref));
  const auto st1 = xa_be_x64_emit_edge_copies(src_bid, bref, air_fn, ctx, st);
  if ((!al_is_null(next_bid)) && (dst_bid == next_bid)) {
    return st1;
  } else {
    return xa_be_x64_emit(
      al_list(int64_t{7}, xa_be_x64_block_label(al_at_c<6>(ctx), dst_bid)),
      st1
    );
  }
}

/// Materialize immediate arguments (with per-item boxing and f32/f64 typing) into target GPR/XMM regs.
[[nodiscard]] AlVal xa_be_x64_load_imm_typed_args(auto items, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  if (al_is_null(items)) {
    return st;
  } else {
    const auto it = al_head(items);
    const auto rname = al_nth(int64_t{0}, it);
    const auto op = al_nth(int64_t{1}, it);
    const auto box_p = al_nth(int64_t{2}, it);
    const auto ety = al_nth(int64_t{3}, it);
    const auto gid = xa_be_x64_gpr_id(rname);
    if (gid >= int64_t{0}) {
      return xa_be_x64_load_imm_typed_args(
        al_tail(items),
        loc_map,
        vmap,
        fr,
        data_map,
        xa_be_x64_load_const_reg(op, gid, box_p, data_map, st)
      );
    } else {
      const auto xid = xa_be_x64_xmm_id(rname);
      return xa_be_x64_load_imm_typed_args(
        al_tail(items),
        loc_map,
        vmap,
        fr,
        data_map,
        xa_be_x64_load_op_xmm_typed(op, ety, xid, loc_map, vmap, fr, data_map, st)
      );
    }
  }
}

/// Split `ret` operands into GPR return items and FP/SIMD return items while preserving vector types.
/// Count GPR return lanes of `rets` (FP/SIMD reps return in XMM regs), matching `xa-be-x64-partition-ret-args`.
[[nodiscard]] AlVal xa_be_x64_ret_gpr_count(auto rets, auto n) {
  if (al_is_null(rets)) {
    return n;
  } else {
    const auto r0 = al_head(rets);
    const auto rty = [&]() -> AlVal {
      if (al_is_null(r0)) {
        return "val";
      } else if (al_is_pair(r0)) {
        return r0;
      } else {
        return al_str(r0);
      }
    }();
    const auto rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(rty));
    return xa_be_x64_ret_gpr_count(
      al_tail(rets),
      al_if((al_eq(rk, al_sym("fp")) || al_eq(rk, al_sym("simd"))), [&]() { return n; }, [&]() { return al_fx_add(n, int64_t{1}); })
    );
  }
}

[[nodiscard]] AlVal xa_be_x64_partition_ret_args(auto args, auto rets, auto valtbl, auto gacc, auto facc) {
  if (al_is_null(args)) {
    return al_cons(al_reverse(gacc), al_reverse(facc));
  } else {
    const auto op = al_head(args);
    const auto rty0 = al_if(al_is_pair(rets), [&]() { return al_head(rets); }, [&]() { return xa_air_v_op_type(op, valtbl); });
    const auto rty = [&]() -> AlVal {
      if (al_is_null(rty0)) {
        return nullptr;
      } else if (al_is_pair(rty0)) {
        return rty0;
      } else {
        return al_str(rty0);
      }
    }();
    const auto rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(al_if(al_is_null(rty), [&]() { return "val"; }, [&]() { return rty; })));
    const auto fp_or_simd = (al_eq(rk, al_sym("fp")) || al_eq(rk, al_sym("simd")));
    const auto item = al_cons(op, rty);
    const auto nrets = al_if(al_is_pair(rets), [&]() { return al_tail(rets); }, [&]() { return nullptr; });
    if (al_truthy(fp_or_simd)) {
      return xa_be_x64_partition_ret_args(al_tail(args), nrets, valtbl, gacc, al_cons(item, facc));
    } else {
      return xa_be_x64_partition_ret_args(al_tail(args), nrets, valtbl, al_cons(item, gacc), facc);
    }
  }
}

/// Separate typed operands into register parcopy pairs (for vregs) and immediate load descriptors.
[[nodiscard]] AlVal xa_be_x64_typed_reg_pairs(auto items, auto regs, auto rk_simd_p, auto vmap, auto loc_map, auto reg_acc, auto imm_acc) {
  if (al_is_null(items) || al_is_null(regs)) {
    return al_cons(al_reverse(reg_acc), al_reverse(imm_acc));
  } else {
    const auto it = al_head(items);
    const auto op = al_head(it);
    const auto rty = al_tail(it);
    const auto rname = al_head(regs);
    const auto rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(al_if(al_is_null(rty), [&]() { return "val"; }, [&]() { return rty; })));
    const auto simd_p = al_and(rk_simd_p, [&]() -> AlVal { return al_eq(rk, al_sym("simd")); });
    const auto box_p = al_equal(al_str(rty), "val");
    if (al_eq(xa_air_v_op_tag(op), al_sym("var"))) {
      const auto loc0 = al_get(loc_map, xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(op)));
      const auto loc = al_if((al_truthy(simd_p) && al_truthy(xa_air_ra_raw_slot_p(loc0))), [&]() { return al_list(al_sym("simd-slot"), al_nth(int64_t{1}, loc0)); }, [&]() { return loc0; });
      return xa_be_x64_typed_reg_pairs(
        al_tail(items),
        al_tail(regs),
        rk_simd_p,
        vmap,
        loc_map,
        al_cons(al_cons(rname, loc), reg_acc),
        imm_acc
      );
    } else {
      return xa_be_x64_typed_reg_pairs(
        al_tail(items),
        al_tail(regs),
        rk_simd_p,
        vmap,
        loc_map,
        reg_acc,
        al_cons(al_list(rname, op, box_p, rty), imm_acc)
      );
    }
  }
}

/// Store multi-value GPR return values at indices 4..7 into thread-context mv-roots (gs:[232..256]).
[[nodiscard]] AlVal xa_be_x64_store_mv_extra_typed(auto items, auto idx, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  if (al_is_null(items)) {
    return st;
  } else if (idx < int64_t{4}) {
    return xa_be_x64_store_mv_extra_typed(
      al_tail(items),
      al_fx_add(idx, int64_t{1}),
      loc_map,
      vmap,
      fr,
      data_map,
      st
    );
  } else if (!al_truthy(xa_be_x64_mv_off_ok_p(idx))) {
    throw std::runtime_error(al_str(al_cat("x64 MV return overflow: mv-roots max 4 qwords (TC 232..263), got idx ", al_str(idx))));
  } else {
    const auto it = al_head(items);
    const auto op = al_head(it);
    const auto box_p = al_equal(al_str(al_tail(it)), "val");
    const auto gs_off = al_fx_add(int64_t{232}, al_fx_mul(int64_t{8}, al_fx_sub(idx, int64_t{4})));
    return xa_be_x64_store_mv_extra_typed(
      al_tail(items),
      al_fx_add(idx, int64_t{1}),
      loc_map,
      vmap,
      fr,
      data_map,
      [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = st;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_gpr(op, int64_t{11}, loc_map, vmap, fr, box_p, data_map, _x_th_1);
        return xa_be_x64_emit(al_list(int64_t{71}, gs_off, int64_t{11}), _x_th_2);
      }()
    );
  }
}

/// Check whether an AIR-L function is a host-ABI no-TC routine (explicit `no-tc` attr or `noguard` containing `call.ext.raw`),
/// so `ret` omits the `gs:[224] = 0` multi-value marker clear that would fault on host `gs:`.
[[nodiscard]] AlVal xa_be_x64_insts_has_ext_raw_p(auto insts, auto i, auto n) {
  if (i >= n) {
    return nullptr;
  } else if (al_equal(al_str(xa_air_inst_op(xa_air_v_inst_at(insts, i))), "call.ext.raw")) {
    return true;
  } else {
    return xa_be_x64_insts_has_ext_raw_p(insts, al_fx_add(i, int64_t{1}), n);
  }
}

/// Scan blocks of air-fn for any call.ext.raw instruction.
[[nodiscard]] AlVal xa_be_x64_blks_has_ext_raw_p(auto blks, auto i, auto n) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto insts = xa_air_blk_insts(xa_air_v_blk_at(blks, i));
    if (al_truthy(xa_be_x64_insts_has_ext_raw_p(insts, int64_t{0}, xa_air_v_ninsts(insts)))) {
      return true;
    } else {
      return xa_be_x64_blks_has_ext_raw_p(blks, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// Return true when air-fn executes on host gs: without an Alien TC (suppresses gs:[224] MV clear on ret).
[[nodiscard]] AlVal xa_be_x64_fn_no_tc_p(auto air_fn) {
  const auto attrs = xa_air_fn_attrs(air_fn);
  return al_or(
    xa_air_v_has_attr_p(attrs, "no-tc"),
    [&]() -> AlVal {
      return al_and(
        xa_air_v_has_attr_p(attrs, "noguard"),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto blks = xa_air_fn_blocks(air_fn);
            return xa_be_x64_blks_has_ext_raw_p(blks, int64_t{0}, xa_air_v_nblks(blks));
          }();
        }
      );
    }
  );
}

/// Emit a function `ret` terminator, placing scalar/FP return values in ABI registers and spilling multi-value
/// returns >4 into thread-context `mv-roots` (gs:[232..256]).
[[nodiscard]] AlVal xa_be_x64_emit_ret(auto args, auto air_fn, auto ctx, auto st) {
  const auto fr = al_at_c<4>(ctx);
  const auto loc_map = al_at_c<2>(ctx);
  const auto vmap = al_at_c<3>(ctx);
  const auto data_map = al_at_c<1>(ctx);
  const auto valtbl = xa_air_fn_valtbl(air_fn);
  const auto no_tc_p = xa_be_x64_fn_no_tc_p(air_fn);
  const auto raw_mv_p = xa_air_int_fn_raw_mv_p(air_fn);
  const auto win64_p = al_and(
    (al_len(ctx) > int64_t{13}),
    [&]() -> AlVal {
      return al_and(
        (!al_is_null(al_at_c<13>(ctx))),
        [&]() -> AlVal {
          return xa_tgt_win64_abi_p(al_at_c<13>(ctx));
        }
      );
    }
  );
  const auto part = xa_be_x64_partition_ret_args(args, xa_air_fn_rets(air_fn), valtbl, nullptr, nullptr);
  const auto gpr_items = al_head(part);
  const auto fp_items = al_tail(part);
  const auto nf = xa_list_len(fp_items);
  const auto ng = xa_list_len(gpr_items);
  [[maybe_unused]] const auto _fp_chk = [&]() -> AlVal {
    if (al_truthy(raw_mv_p) &&
      ((nf > xa_be_x64_raw_mv_fp_limit(win64_p)) ||
        (ng > int64_t{4}) ||
        (al_fx_add(ng, nf) > int64_t{8}))) {
      throw std::runtime_error(al_str(al_cat("x64 raw-mv ret overflow: ng=", al_cat(al_str(ng), al_cat(" nf=", al_str(nf))))));
    } else if (!al_truthy(xa_be_x64_fp_ret_count_ok_p(nf))) {
      throw std::runtime_error(al_str(al_cat("x64 ret FP overflow: max 8 FP/SIMD return regs, got ", al_str(nf))));
    } else {
      return nullptr;
    }
  }();
  const auto tfp = sexp("xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5", "xmm6", "xmm7");
  const auto fp_sp = al_if(al_is_null(fp_items), [&]() { return al_cons(nullptr, nullptr); }, [&]() { return xa_be_x64_typed_reg_pairs(fp_items, tfp, true, vmap, loc_map, nullptr, nullptr); });
  const auto fp_movs = al_if(al_is_null(al_head(fp_sp)), [&]() { return nullptr; }, [&]() { return xa_air_ra_resolve_parcopy(al_head(fp_sp), "r11"); });
  const auto st_fp = [&]() -> AlVal {
    if (al_is_pair(fp_movs) && al_eq(al_head(fp_movs), al_sym("err"))) {
      throw std::runtime_error(al_str(al_cat("Ret FP parcopy error: ", al_nth(int64_t{1}, fp_movs))));
    } else {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit_parcopy_movs(fp_movs, fr, _x_th_1);
      return xa_be_x64_load_imm_typed_args(al_tail(fp_sp), loc_map, vmap, fr, data_map, _x_th_2);
    }
  }();
  if (ng == int64_t{0}) {
    const auto st1 = xa_be_x64_emit(al_list(int64_t{4}, int64_t{0}, int64_t{7}), st_fp);
    [[maybe_unused]] const auto _x_th_1 = al_if((al_truthy(no_tc_p) || al_truthy(raw_mv_p)), [&]() { return st1; }, [&]() { return xa_be_x64_emit(al_list(int64_t{150}, int64_t{224}, int64_t{0}), st1); });
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit_prof_exit(fr, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit_epilogue(fr, _x_th_2);
    return xa_be_x64_emit(al_list(int64_t{21}), _x_th_3);
  } else if (ng == int64_t{1}) {
    const auto it0 = al_head(gpr_items);
    const auto a0 = al_head(it0);
    const auto box0 = al_equal(al_str(al_tail(it0)), "val");
    const auto st1 = xa_be_x64_load_op_gpr(a0, int64_t{0}, loc_map, vmap, fr, box0, data_map, st_fp);
    [[maybe_unused]] const auto _x_th_1 = al_if((al_truthy(no_tc_p) || al_truthy(raw_mv_p)), [&]() { return st1; }, [&]() { return xa_be_x64_emit(al_list(int64_t{150}, int64_t{224}, int64_t{0}), st1); });
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit_prof_exit(fr, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit_epilogue(fr, _x_th_2);
    return xa_be_x64_emit(al_list(int64_t{21}), _x_th_3);
  } else {
    const auto st1 = [&]() -> AlVal {
      if (al_truthy(raw_mv_p)) {
        return st_fp;
      } else {
        return xa_be_x64_store_mv_extra_typed(
          gpr_items,
          int64_t{0},
          loc_map,
          vmap,
          fr,
          data_map,
          st_fp
        );
      }
    }();
    const auto mv_pairs = xa_be_x64_typed_reg_pairs(
      gpr_items,
      sexp("rax", "rdx", "rcx", "r8"),
      nullptr,
      vmap,
      loc_map,
      nullptr,
      nullptr
    );
    const auto reg_pairs = al_head(mv_pairs);
    const auto imm_items = al_tail(mv_pairs);
    const auto movs = al_if(al_is_null(reg_pairs), [&]() { return nullptr; }, [&]() { return xa_air_ra_resolve_parcopy(reg_pairs, "r11"); });
    const auto st2 = [&]() -> AlVal {
      if (al_is_pair(movs) && al_eq(al_head(movs), al_sym("err"))) {
        throw std::runtime_error(al_str(al_cat("Ret MV parcopy error: ", al_nth(int64_t{1}, movs))));
      } else {
        return xa_be_x64_emit_parcopy_movs(movs, fr, st1);
      }
    }();
    const auto st3 = xa_be_x64_load_imm_typed_args(imm_items, loc_map, vmap, fr, data_map, st2);
    const auto frameless_p = xa_be_x64_fr_frameless_p(fr);
    const auto st4 = [&]() -> AlVal {
      if (al_truthy(no_tc_p) || al_truthy(raw_mv_p)) {
        return st3;
      } else {
        [[maybe_unused]] const auto _x_th_1 = st3;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{4}, int64_t{11}, ng), _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{71}, int64_t{216}, int64_t{11}), _x_th_2);
        [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(
          al_if(al_truthy(frameless_p), [&]() { return al_list(int64_t{14}, int64_t{11}, int64_t{4}, int64_t{8}); }, [&]() { return al_list(int64_t{14}, int64_t{11}, int64_t{5}, int64_t{16}); }),
          _x_th_3
        );
        return xa_be_x64_emit(al_list(int64_t{71}, int64_t{224}, int64_t{11}), _x_th_4);
      }
    }();
    [[maybe_unused]] const auto _x_th_1 = st4;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit_prof_exit(fr, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit_epilogue(fr, _x_th_2);
    return xa_be_x64_emit(al_list(int64_t{21}), _x_th_3);
  }
}

/// Store extra multi-value catch-ret operands (index >= 4) into thread-context mv-roots (gs:[232..256]).
[[nodiscard]] AlVal xa_be_x64_store_mv_extra(auto args, auto idx, auto box_p, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  if (al_is_null(args)) {
    return st;
  } else if (idx < int64_t{4}) {
    return xa_be_x64_store_mv_extra(
      al_tail(args),
      al_fx_add(idx, int64_t{1}),
      box_p,
      loc_map,
      vmap,
      fr,
      data_map,
      st
    );
  } else if (!al_truthy(xa_be_x64_mv_off_ok_p(idx))) {
    throw std::runtime_error(al_str(al_cat("x64 MV catch-ret overflow: mv-roots max 4 qwords (TC 232..263), got idx ", al_str(idx))));
  } else {
    const auto gs_off = al_fx_add(int64_t{232}, al_fx_mul(int64_t{8}, al_fx_sub(idx, int64_t{4})));
    return xa_be_x64_store_mv_extra(
      al_tail(args),
      al_fx_add(idx, int64_t{1}),
      box_p,
      loc_map,
      vmap,
      fr,
      data_map,
      [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = st;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_gpr(
          al_head(args),
          int64_t{11},
          loc_map,
          vmap,
          fr,
          box_p,
          data_map,
          _x_th_1
        );
        return xa_be_x64_emit(al_list(int64_t{71}, gs_off, int64_t{11}), _x_th_2);
      }()
    );
  }
}

/// Partition operands for MV catch-ret or l.sys into fixed-register parcopy pairs and immediate items.
[[nodiscard]] AlVal xa_be_x64_mv_reg_pairs_typed(auto args, auto regs, auto box_p, auto loc_map, auto vmap, auto reg_acc, auto imm_acc) {
  if (al_is_null(args) || al_is_null(regs)) {
    return al_cons(al_reverse(reg_acc), al_reverse(imm_acc));
  } else {
    const auto op = al_head(args);
    const auto rname = al_head(regs);
    if (al_eq(xa_air_v_op_tag(op), al_sym("var"))) {
      const auto loc = al_get(loc_map, xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(op)));
      return xa_be_x64_mv_reg_pairs_typed(
        al_tail(args),
        al_tail(regs),
        box_p,
        loc_map,
        vmap,
        al_cons(al_cons(rname, loc), reg_acc),
        imm_acc
      );
    } else {
      return xa_be_x64_mv_reg_pairs_typed(
        al_tail(args),
        al_tail(regs),
        box_p,
        loc_map,
        vmap,
        reg_acc,
        al_cons(al_list(rname, op, box_p, "val"), imm_acc)
      );
    }
  }
}

/// Forward an active multi-value return across a frame-retaining tailcall by re-stamping
/// gs:[224] with the caller's expected rsp before running epilogue and `ret`.
[[nodiscard]] AlVal xa_be_x64_emit_mv_fwd_epilogue(auto fr, auto st) {
  const auto lskip_r = xa_be_x64_new_lbl(".Lmvfw_", st);
  const auto lskip = al_head(lskip_r);
  [[maybe_unused]] const auto _x_th_1 = al_tail(lskip_r);
  [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{70}, int64_t{9}, int64_t{224}), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{22}, int64_t{9}, int64_t{4}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{5}, "ne", lskip), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{14}, int64_t{9}, int64_t{5}, int64_t{16}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = xa_be_x64_emit(al_list(int64_t{71}, int64_t{224}, int64_t{9}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = xa_be_x64_emit(al_list(int64_t{0}, lskip), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = xa_be_x64_emit_prof_exit(fr, _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = xa_be_x64_emit_epilogue(fr, _x_th_8);
  return xa_be_x64_emit(al_list(int64_t{21}), _x_th_9);
}

/// Map an AIR tailcall `(attr ret-guard <kind>)` attribute to its x86-64 `rt_tail_guard` descriptor code (0..23), or nil.
[[nodiscard]] AlVal xa_be_x64_retguard_code(auto attrs) {
  const auto a = xa_air_v_get_attr(attrs, "ret-guard");
  if (al_is_null(a)) {
    return nullptr;
  } else {
    const auto xar_case_k = al_tail(a);
    if (al_equal(xar_case_k, "any")) {
      return int64_t{0};
    } else if (al_equal(xar_case_k, "fix")) {
      return int64_t{1};
    } else if (al_equal(xar_case_k, "f64")) {
      return int64_t{2};
    } else if (al_equal(xar_case_k, "string") || al_equal(xar_case_k, "str")) {
      return int64_t{3};
    } else if (al_equal(xar_case_k, "symbol") || al_equal(xar_case_k, "sym")) {
      return int64_t{4};
    } else if (al_equal(xar_case_k, "pair")) {
      return int64_t{5};
    } else if (al_equal(xar_case_k, "list")) {
      return int64_t{6};
    } else if (al_equal(xar_case_k, "vec")) {
      return int64_t{7};
    } else if (al_equal(xar_case_k, "map")) {
      return int64_t{8};
    } else if (al_equal(xar_case_k, "closure") || al_equal(xar_case_k, "clo") || al_equal(xar_case_k, "fn")) {
      return int64_t{9};
    } else if (al_equal(xar_case_k, "slice")) {
      return int64_t{10};
    } else if (al_equal(xar_case_k, "pid")) {
      return int64_t{11};
    } else if (al_equal(xar_case_k, "i64-vec")) {
      return int64_t{12};
    } else if (al_equal(xar_case_k, "f64-vec")) {
      return int64_t{13};
    } else if (al_equal(xar_case_k, "f32-vec")) {
      return int64_t{14};
    } else if (al_equal(xar_case_k, "i32-vec")) {
      return int64_t{15};
    } else if (al_equal(xar_case_k, "u8-vec")) {
      return int64_t{16};
    } else if (al_equal(xar_case_k, "number")) {
      return int64_t{17};
    } else if (al_equal(xar_case_k, "bigint")) {
      return int64_t{18};
    } else if (al_equal(xar_case_k, "future")) {
      return int64_t{19};
    } else if (al_equal(xar_case_k, "raw-f64-struct")) {
      return int64_t{20};
    } else if (al_equal(xar_case_k, "raw-i64-struct")) {
      return int64_t{21};
    } else if (al_equal(xar_case_k, "ext-bytes")) {
      return int64_t{22};
    } else if (al_equal(xar_case_k, "mut-bytes")) {
      return int64_t{23};
    } else {
      return nullptr;
    }
  }
}

/// Lower tailcall.clo: inline tag-4/arity check + true tail jump (or rt_tail_guard) for matching closures,
/// falling back to GC-staged rt_call_clo + MV-forwarding or ret-guard epilogue for variadic or mismatched calls.
[[nodiscard]] AlVal xa_be_x64_emit_tailcall_clo(auto args, auto attrs, auto air_fn, auto ctx, auto st) {
  const auto op_clo = al_head(args);
  const auto cargs = al_tail(args);
  const auto argc = xa_list_len(cargs);
  const auto fr = al_at_c<4>(ctx);
  const auto loc_map = al_at_c<2>(ctx);
  const auto vmap = al_at_c<3>(ctx);
  const auto data_map = al_at_c<1>(ctx);
  const auto valtbl = xa_air_fn_valtbl(air_fn);
  const auto tg = xa_be_x64_retguard_code(attrs);
  const auto lslow_r = xa_be_x64_new_lbl(".Ltcslw_", st);
  const auto lslow = al_head(lslow_r);
  const auto st0 = al_tail(lslow_r);
  const auto st1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = st0;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_gpr(
      op_clo,
      int64_t{11},
      loc_map,
      vmap,
      fr,
      nullptr,
      data_map,
      _x_th_1
    );
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{31}, int64_t{11}, int64_t{7}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{10}, int64_t{11}, int64_t{4}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{5}, "ne", lslow), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_be_x64_load_op_gpr(
      op_clo,
      int64_t{11},
      loc_map,
      vmap,
      fr,
      nullptr,
      data_map,
      _x_th_5
    );
    [[maybe_unused]] const auto _x_th_7 = xa_be_x64_emit(al_list(int64_t{2}, int64_t{11}, int64_t{11}, int64_t{12}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = xa_be_x64_emit(al_list(int64_t{10}, int64_t{11}, argc), _x_th_7);
    return xa_be_x64_emit(al_list(int64_t{5}, "ne", lslow), _x_th_8);
  }();
  const auto clo_pair = al_if(al_eq(xa_air_v_op_tag(op_clo), al_sym("var")), [&]() { return al_list(al_cons("r10", al_get(loc_map, xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(op_clo))))); }, [&]() { return nullptr; });
  const auto st2 = xa_be_x64_emit_fixed_args_setup(
    cargs,
    clo_pair,
    valtbl,
    loc_map,
    vmap,
    fr,
    data_map,
    st1
  );
  const auto st3 = al_if(al_eq(xa_air_v_op_tag(op_clo), al_sym("var")), [&]() { return st2; }, [&]() { return xa_be_x64_load_op_gpr(op_clo, int64_t{10}, loc_map, vmap, fr, nullptr, data_map, st2); });
  const auto st4a = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = st3;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit_prof_exit(fr, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit_epilogue(fr, _x_th_2);
    return xa_be_x64_emit(al_list(int64_t{2}, int64_t{11}, int64_t{10}, int64_t{4}), _x_th_3);
  }();
  const auto st4 = [&]() -> AlVal {
    if (al_is_null(tg)) {
      return xa_be_x64_emit(al_list(int64_t{60}, int64_t{11}), st4a);
    } else {
      [[maybe_unused]] const auto _x_th_1 = st4a;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{4}, int64_t{0}, tg), _x_th_1);
      return xa_be_x64_emit(al_list(int64_t{7}, "rt_tail_guard"), _x_th_2);
    }
  }();
  const auto st5 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = st4;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{0}, lslow), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_stage_argv_loop(cargs, int64_t{0}, argc, fr, loc_map, vmap, data_map, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_x64_load_op_gpr(op_clo, int64_t{7}, loc_map, vmap, fr, nullptr, data_map, _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{4}, int64_t{6}, argc), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_be_x64_emit(
      al_if((argc == int64_t{0}), [&]() { return al_list(int64_t{4}, int64_t{2}, int64_t{0}); }, [&]() { return al_list(int64_t{14}, int64_t{2}, int64_t{5}, xa_be_x64_stage_argv_off(fr, argc)); }),
      _x_th_5
    );
    [[maybe_unused]] const auto _x_th_7 = xa_be_x64_emit(al_list(int64_t{4}, int64_t{11}, int64_t{0}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = xa_be_x64_emit(al_list(int64_t{71}, int64_t{224}, int64_t{11}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = xa_be_x64_emit(al_list(int64_t{9}, "rt_call_clo"), _x_th_8);
    return xa_be_x64_scrub_stage_slots(argc, fr, _x_th_9);
  }();
  if (al_is_null(tg)) {
    return xa_be_x64_emit_mv_fwd_epilogue(fr, st5);
  } else {
    [[maybe_unused]] const auto _x_th_1 = st5;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{4}, int64_t{11}, tg), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{9}, "rt_tail_guard_chk"), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit_prof_exit(fr, _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit_epilogue(fr, _x_th_4);
    return xa_be_x64_emit(al_list(int64_t{21}), _x_th_5);
  }
}

/// Lower a sparse `switch` terminator as a linear chain of compare-and-branch arm checks.
[[nodiscard]] AlVal xa_be_x64_emit_switch_arms(auto src_bid, auto op_scrut, auto scrut_val_p, auto arms, auto def_bref, auto next_bid, auto air_fn, auto ctx, auto st) {
  if (al_is_null(arms)) {
    return xa_be_x64_emit_jump_to_bref(src_bid, def_bref, next_bid, air_fn, ctx, st);
  } else {
    const auto arm = al_head(arms);
    const auto key = xa_air_v_op_arg1(arm);
    const auto bref = xa_air_v_op_arg2(arm);
    const auto bname = xa_air_v_op_arg1(bref);
    const auto dst_bid = al_get(al_at_c<7>(ctx), bname);
    const auto dst_lbl = xa_be_x64_block_label(al_at_c<6>(ctx), dst_bid);
    const auto fr = al_at_c<4>(ctx);
    const auto loc_map = al_at_c<2>(ctx);
    const auto vmap = al_at_c<3>(ctx);
    const auto data_map = al_at_c<1>(ctx);
    const auto key_op = [&]() -> AlVal {
      if (al_is_str(key)) {
        return al_list(al_sym("imm-sym"), key);
      } else if (al_truthy(scrut_val_p)) {
        return al_list(al_sym("imm-i"), key);
      } else {
        return al_list(al_sym("imm-i"), key);
      }
    }();
    const auto sg = al_if(al_eq(xa_air_v_op_tag(op_scrut), al_sym("var")), [&]() { return xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_scrut), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
    const auto movs = xa_be_x64_bref_edge_movs(bref, air_fn, ctx);
    const auto has_ec = al_or(
      xa_be_x64_edge_has_const_p(xa_air_v_op_arg2(bref)),
      [&]() -> AlVal {
        return (al_is_pair(movs) || al_is_pair(xa_be_x64_backedge_scrub_locs(bref, air_fn, ctx)));
      }
    );
    const auto st_cmp = [&]() -> AlVal {
      if ((sg >= int64_t{0}) &&
        al_is_int(key) &&
        al_truthy([&]() -> AlVal {
          const auto kval = [&]() -> AlVal {
            if (al_truthy(scrut_val_p)) {
              if (al_truthy(xa_be_x64_fixnum_fits(key))) {
                return (key * int64_t{8});
              } else {
                return nullptr;
              }
            } else {
              return key;
            }
          }();
          return al_and((!al_is_null(kval)), [&]() -> AlVal { return xa_be_x64_i32_fits(kval); });
        }())) {
        const auto kval = al_if(al_truthy(scrut_val_p), [&]() { return (key * int64_t{8}); }, [&]() { return key; });
        return xa_be_x64_emit(al_list(int64_t{10}, sg, kval), st);
      } else if (sg >= int64_t{0}) {
        [[maybe_unused]] const auto _x_th_1 = st;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_const_reg(key_op, int64_t{11}, scrut_val_p, data_map, _x_th_1);
        return xa_be_x64_emit(al_list(int64_t{22}, sg, int64_t{11}), _x_th_2);
      } else {
        const auto t0 = xa_be_x64_pick_gpr_temp(nullptr);
        const auto tmp0 = xa_be_x64_fr_tmp0(fr);
        [[maybe_unused]] const auto _x_th_1 = st;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{3}, int64_t{5}, tmp0, t0), _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_be_x64_load_op_gpr(op_scrut, t0, loc_map, vmap, fr, nullptr, data_map, _x_th_2);
        [[maybe_unused]] const auto _x_th_4 = xa_be_x64_load_const_reg(key_op, int64_t{11}, scrut_val_p, data_map, _x_th_3);
        [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{22}, t0, int64_t{11}), _x_th_4);
        return xa_be_x64_emit(al_list(int64_t{2}, t0, int64_t{5}, tmp0), _x_th_5);
      }
    }();
    if (!al_truthy(has_ec)) {
      return xa_be_x64_emit_switch_arms(
        src_bid,
        op_scrut,
        scrut_val_p,
        al_tail(arms),
        def_bref,
        next_bid,
        air_fn,
        ctx,
        xa_be_x64_emit(al_list(int64_t{5}, "e", dst_lbl), st_cmp)
      );
    } else {
      const auto lnxt_r = xa_be_x64_new_lbl(".Lswn_", st_cmp);
      const auto lnxt = al_head(lnxt_r);
      const auto st2 = [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = al_tail(lnxt_r);
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{5}, "ne", lnxt), _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit_edge_copies_movs(movs, bref, air_fn, ctx, _x_th_2);
        [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{7}, dst_lbl), _x_th_3);
        return xa_be_x64_emit(al_list(int64_t{0}, lnxt), _x_th_4);
      }();
      return xa_be_x64_emit_switch_arms(
        src_bid,
        op_scrut,
        scrut_val_p,
        al_tail(arms),
        def_bref,
        next_bid,
        air_fn,
        ctx,
        st2
      );
    }
  }
}

/// Collect the block ids a switch's arms reach directly (resolved through bjoin-m): the first arm per key whose edge
/// needs no constant or move copies, matching xa-be-x64-jtbl-prep-arms; returns (cons seen-keys target-set).
[[nodiscard]] AlVal xa_be_x64_jtbl_collect_arms(auto arms, auto bmap, auto bjoin_m, auto air_fn, auto ctx0, auto seen, auto acc) {
  if (al_is_null(arms)) {
    return al_cons(seen, acc);
  } else {
    const auto key = xa_air_v_op_arg1(al_head(arms));
    const auto bref0 = xa_air_v_op_arg2(al_head(arms));
    const auto bref = al_if(al_is_null(bjoin_m), [&]() { return bref0; }, [&]() { return xa_be_x64_resolve_bref(bref0, bjoin_m, int64_t{6}); });
    const auto bid = al_get(bmap, xa_air_v_op_arg1(bref));
    const auto direct_p = ((!(al_has(seen, key))) && (!(al_truthy(xa_be_x64_bref_has_copies_p(bref, air_fn, ctx0)))));
    return xa_be_x64_jtbl_collect_arms(
      al_tail(arms),
      bmap,
      bjoin_m,
      air_fn,
      ctx0,
      al_put(seen, key, true),
      al_if(((!al_truthy(direct_p)) || al_is_null(bid) || al_has(acc, bid)), [&]() { return acc; }, [&]() { return al_put(acc, bid, true); })
    );
  }
}

/// Scan blocks for jump-table switch terminators and allocate one global `xjta_b_*` label per unique target block
/// (starting with `xjta_` so `alien-ir-verify` resolves it as a jump-table target) with zero trampoline jumps.
[[nodiscard]] AlVal xa_be_x64_alloc_jtbl_blk_lbls_loop(auto bids, auto lbl_m, auto cmod) {
  if (al_is_null(bids)) {
    return al_cons(lbl_m, cmod);
  } else {
    const auto bid = al_head(bids);
    const auto lp = xa_cmod_next_id(cmod);
    const auto cm1 = al_tail(lp);
    const auto jbl = xa_obj_sym("xjta_b_", al_head(lp), cm1);
    return xa_be_x64_alloc_jtbl_blk_lbls_loop(al_tail(bids), al_put(lbl_m, bid, jbl), cm1);
  }
}

/// Scan emitted blocks of `air-fn` for the blocks dense switch jump tables reference directly in .data (copy-free arms
/// and copy-free defaults of gapped tables only, so no alias is emitted unreferenced).
[[nodiscard]] AlVal xa_be_x64_scan_jtbl_targets(auto ord, auto blks, auto valtbl, auto bmap, auto bjoin_m, auto air_fn, auto ctx0, auto acc) {
  if (al_is_null(ord)) {
    return acc;
  } else {
    const auto blk = xa_air_v_blk_at(blks, al_head(ord));
    const auto tm = xa_air_blk_term(blk);
    if ((!al_is_null(tm)) &&
      al_truthy([&]() -> AlVal {
        const auto top = xa_air_term_op(tm);
        return (al_eq(top, al_sym("switch")) || al_equal(al_str(top), "switch"));
      }())) {
      const auto jinfo = xa_be_x64_switch_jtbl_info_fn(air_fn, xa_air_term_args(tm), valtbl);
      if (al_is_null(jinfo)) {
        return xa_be_x64_scan_jtbl_targets(
          al_tail(ord),
          blks,
          valtbl,
          bmap,
          bjoin_m,
          air_fn,
          ctx0,
          acc
        );
      } else {
        const auto ar = xa_be_x64_jtbl_collect_arms(
          al_nth(int64_t{4}, jinfo),
          bmap,
          bjoin_m,
          air_fn,
          ctx0,
          AlMap{},
          acc
        );
        const auto seen = al_head(ar);
        const auto acc1 = al_tail(ar);
        const auto has_gap = (al_len(seen) < al_nth(int64_t{3}, jinfo));
        const auto dbref0 = al_nth(int64_t{5}, jinfo);
        const auto dbref = al_if(al_is_null(bjoin_m), [&]() { return dbref0; }, [&]() { return xa_be_x64_resolve_bref(dbref0, bjoin_m, int64_t{6}); });
        const auto dbid = al_get(bmap, xa_air_v_op_arg1(dbref));
        const auto acc2 = [&]() -> AlVal {
          if ((!al_truthy(has_gap)) ||
            al_is_null(dbid) ||
            al_has(acc1, dbid) ||
            al_truthy(xa_be_x64_bref_has_copies_p(dbref, air_fn, ctx0))) {
            return acc1;
          } else {
            return al_put(acc1, dbid, true);
          }
        }();
        return xa_be_x64_scan_jtbl_targets(
          al_tail(ord),
          blks,
          valtbl,
          bmap,
          bjoin_m,
          air_fn,
          ctx0,
          acc2
        );
      }
    } else {
      return xa_be_x64_scan_jtbl_targets(
        al_tail(ord),
        blks,
        valtbl,
        bmap,
        bjoin_m,
        air_fn,
        ctx0,
        acc
      );
    }
  }
}

/// Allocate global `xjta_b_*` entry alias labels for exactly the blocks a dense jump table references directly in .data.
/// `ctx0` is the emission context without its alias map, enough to compute edge copies.
[[nodiscard]] AlVal xa_be_x64_alloc_jtbl_blk_lbls(auto air_fn, auto emit_ord, auto bmap, auto bjoin_m, auto ctx0, auto cmod) {
  const auto blks = xa_air_fn_blocks(air_fn);
  const auto tset = xa_be_x64_scan_jtbl_targets(
    emit_ord,
    blks,
    xa_air_fn_valtbl(air_fn),
    bmap,
    bjoin_m,
    air_fn,
    ctx0,
    AlMap{}
  );
  if (al_len(tset) == int64_t{0}) {
    return al_cons(nullptr, cmod);
  } else {
    return xa_be_x64_alloc_jtbl_blk_lbls_loop(al_map_keys(tset), AlMap{}, cmod);
  }
}

/// Assign jump-table targets for each distinct switch key (keeping first arm on duplicates):
/// copy-free arms point straight to the target block's global `xjta_b_*` alias with zero trampoline.
[[nodiscard]] AlVal xa_be_x64_jtbl_prep_arms(auto src_bid, auto arms, auto kmap, auto tramps, auto air_fn, auto ctx, auto st) {
  if (al_is_null(arms)) {
    return al_list(kmap, al_reverse(tramps), st);
  } else {
    const auto arm = al_head(arms);
    const auto key = xa_air_v_op_arg1(arm);
    const auto bref0 = xa_air_v_op_arg2(arm);
    if (al_has(kmap, key)) {
      return xa_be_x64_jtbl_prep_arms(src_bid, al_tail(arms), kmap, tramps, air_fn, ctx, st);
    } else {
      const auto bjoin_m = al_at_c<9>(ctx);
      const auto bref = al_if(al_is_null(bjoin_m), [&]() { return bref0; }, [&]() { return xa_be_x64_resolve_bref(bref0, bjoin_m, int64_t{6}); });
      const auto bname = xa_air_v_op_arg1(bref);
      const auto dst_bid = al_get(al_at_c<7>(ctx), bname);
      const auto dst_lbl = xa_be_x64_block_label(al_at_c<6>(ctx), dst_bid);
      const auto jbl = al_if(((al_len(ctx) > int64_t{12}) && (!al_is_null(al_at_c<12>(ctx)))), [&]() { return al_get(al_at_c<12>(ctx), dst_bid); }, [&]() { return nullptr; });
      const auto movs = xa_be_x64_bref_edge_movs(bref, air_fn, ctx);
      const auto has_ec = al_or(
        xa_be_x64_edge_has_const_p(xa_air_v_op_arg2(bref)),
        [&]() -> AlVal {
          return (al_is_pair(movs) || al_is_pair(xa_be_x64_backedge_scrub_locs(bref, air_fn, ctx)));
        }
      );
      if ((!al_truthy(has_ec)) && (!al_is_null(jbl))) {
        return xa_be_x64_jtbl_prep_arms(
          src_bid,
          al_tail(arms),
          al_put(kmap, key, jbl),
          tramps,
          air_fn,
          ctx,
          st
        );
      } else {
        const auto lp = xa_be_x64_new_data_lbl("xjta_", st);
        const auto tlbl = al_head(lp);
        return xa_be_x64_jtbl_prep_arms(
          src_bid,
          al_tail(arms),
          al_put(kmap, key, tlbl),
          al_cons(al_list(tlbl, bref, dst_lbl), tramps),
          air_fn,
          ctx,
          al_tail(lp)
        );
      }
    }
  }
}

/// Emit contiguous 8-byte label relocation entries in .data for a dense switch jump table.
[[nodiscard]] AlVal xa_be_x64_emit_jtbl_data(auto cur, auto lim, auto kmap, auto def_target, auto cm) {
  if (cur >= lim) {
    return cm;
  } else {
    const auto hit = al_get(kmap, cur);
    return xa_be_x64_emit_jtbl_data(
      (cur + int64_t{1}),
      lim,
      kmap,
      def_target,
      xa_cmod_emit_data(
        al_list(
          int64_t{47},
          al_if(al_is_null(hit), [&]() { return def_target; }, [&]() { return hit; })
        ),
        cm
      )
    );
  }
}

/// Emit per-arm jump-table landing pads that execute SSA edge copies before jumping to the target block.
[[nodiscard]] AlVal xa_be_x64_emit_jtbl_tramps(auto src_bid, auto tramps, auto air_fn, auto ctx, auto st) {
  if (al_is_null(tramps)) {
    return st;
  } else {
    const auto tr = al_head(tramps);
    const auto tlbl = al_nth(int64_t{0}, tr);
    const auto bref = al_nth(int64_t{1}, tr);
    const auto dst_lbl = al_nth(int64_t{2}, tr);
    const auto st1 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{0}, tlbl), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit_edge_copies(src_bid, bref, air_fn, ctx, _x_th_2);
      return xa_be_x64_emit(al_list(int64_t{7}, dst_lbl), _x_th_3);
    }();
    return xa_be_x64_emit_jtbl_tramps(src_bid, al_tail(tramps), air_fn, ctx, st1);
  }
}

/// Lower a dense integer `switch` into an O(1) bounds-checked jump table (handling fixnum tag check/untag
/// for val scrutinees, indirect `jmp r11`, direct copy-free targets, and safe temp restoration).
[[nodiscard]] AlVal xa_be_x64_emit_switch_jtbl(auto src_bid, auto info, auto next_bid, auto air_fn, auto ctx, auto st) {
  const auto op_scrut = al_nth(int64_t{0}, info);
  const auto scrut_val_p = al_nth(int64_t{1}, info);
  const auto mn = al_nth(int64_t{2}, info);
  const auto span = al_nth(int64_t{3}, info);
  const auto arms = al_nth(int64_t{4}, info);
  const auto def_bref0 = al_nth(int64_t{5}, info);
  const auto bjoin_m = al_at_c<9>(ctx);
  const auto def_bref = al_if(al_is_null(bjoin_m), [&]() { return def_bref0; }, [&]() { return xa_be_x64_resolve_bref(def_bref0, bjoin_m, int64_t{6}); });
  const auto fr = al_at_c<4>(ctx);
  const auto loc_map = al_at_c<2>(ctx);
  const auto vmap = al_at_c<3>(ctx);
  const auto data_map = al_at_c<1>(ctx);
  const auto bmap = al_at_c<7>(ctx);
  const auto blk_lbl_map = al_at_c<6>(ctx);
  const auto def_bid = al_get(bmap, xa_air_v_op_arg1(def_bref));
  const auto def_lbl = xa_be_x64_block_label(blk_lbl_map, def_bid);
  const auto def_jbl = al_if(((al_len(ctx) > int64_t{12}) && (!al_is_null(al_at_c<12>(ctx)))), [&]() { return al_get(al_at_c<12>(ctx), def_bid); }, [&]() { return nullptr; });
  const auto def_has_ec = xa_be_x64_bref_has_copies_p(def_bref, air_fn, ctx);
  const auto sg = al_if(al_eq(xa_air_v_op_tag(op_scrut), al_sym("var")), [&]() { return xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_scrut), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
  const auto direct_reg_p = ((mn == int64_t{0}) &&
    (!al_truthy(scrut_val_p)) &&
    (sg >= int64_t{0}) &&
    (!(sg == int64_t{11})) &&
    (!((sg & int64_t{7}) == int64_t{4})));
  const auto dl_r = al_if(al_truthy(direct_reg_p), [&]() { return al_cons(nullptr, st); }, [&]() { return xa_be_x64_new_lbl(".Lswdr_", st); });
  const auto def_entry = al_head(dl_r);
  const auto pr = xa_be_x64_jtbl_prep_arms(src_bid, arms, AlMap{}, nullptr, air_fn, ctx, al_tail(dl_r));
  const auto kmap = al_nth(int64_t{0}, pr);
  const auto tramps = al_nth(int64_t{1}, pr);
  const auto st1 = al_nth(int64_t{2}, pr);
  const auto has_gap = (al_len(kmap) < span);
  const auto direct_def_p = (al_truthy(has_gap) ? ((!al_truthy(def_has_ec)) && (!al_is_null(def_jbl))) : (!al_truthy(def_has_ec)));
  const auto dt_r = [&]() -> AlVal {
    if (al_truthy(direct_def_p)) {
      return al_cons(al_if(al_truthy(has_gap), [&]() { return def_jbl; }, [&]() { return def_lbl; }), st1);
    } else if (al_truthy(has_gap)) {
      return xa_be_x64_new_data_lbl("xjtd_", st1);
    } else {
      return xa_be_x64_new_lbl(".Lswd_", st1);
    }
  }();
  const auto def_target = al_head(dt_r);
  const auto jlp = xa_be_x64_new_data_lbl("xjtbl_", al_tail(dt_r));
  const auto jtbl_lbl = al_head(jlp);
  const auto st2 = al_tail(jlp);
  const auto cm1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_nth(int64_t{2}, st2);
    [[maybe_unused]] const auto _x_th_2 = xa_cmod_emit_data(al_list(int64_t{50}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_cmod_emit_data(al_list(int64_t{0}, jtbl_lbl), _x_th_2);
    return xa_be_x64_emit_jtbl_data(mn, (mn + span), kmap, def_target, _x_th_3);
  }();
  const auto st3 = al_list(al_nth(int64_t{0}, st2), al_nth(int64_t{1}, st2), cm1);
  if (al_truthy(direct_reg_p)) {
    const auto st4 = [&]() -> AlVal {
      if (al_truthy(xa_be_x64_switch_masked_p(air_fn, src_bid, xa_air_v_op_arg1(op_scrut), span))) {
        return st3;
      } else {
        return xa_be_x64_emit_seq(
          al_list(
            al_list(int64_t{10}, sg, span),
            al_list(
              int64_t{5},
              "ae",
              al_if(al_truthy(direct_def_p), [&]() { return def_lbl; }, [&]() { return def_target; })
            )
          ),
          st3
        );
      }
    }();
    const auto st5 = xa_be_x64_emit_jtbl_tramps(
      src_bid,
      tramps,
      air_fn,
      ctx,
      xa_be_x64_emit_seq(
        al_list(
          al_list(int64_t{15}, int64_t{11}, jtbl_lbl),
          al_list(int64_t{44}, int64_t{11}, int64_t{11}, sg),
          sexp(int64_t{60}, int64_t{11})
        ),
        st4
      )
    );
    if (al_truthy(direct_def_p)) {
      return st5;
    } else {
      return xa_be_x64_emit_jump_to_bref(
        src_bid,
        def_bref,
        next_bid,
        air_fn,
        ctx,
        xa_be_x64_emit(al_list(int64_t{0}, def_target), st5)
      );
    }
  } else {
    return xa_be_x64_emit_switch_jtbl_tmp(
      src_bid,
      op_scrut,
      scrut_val_p,
      mn,
      span,
      def_bref,
      def_entry,
      def_target,
      direct_def_p,
      jtbl_lbl,
      tramps,
      next_bid,
      air_fn,
      ctx,
      st3
    );
  }
}

/// General jump-table dispatch: loads the scrutinee into a saved temp, untags/rebases it, bounds-checks against the
/// span and restores the temp on both the table and default paths.
[[nodiscard]] AlVal xa_be_x64_emit_switch_jtbl_tmp(auto src_bid, auto op_scrut, auto scrut_val_p, auto mn, auto span, auto def_bref, auto def_entry, auto def_target, auto direct_def_p, auto jtbl_lbl, auto tramps, auto next_bid, auto air_fn, auto ctx, auto st3) {
  const auto fr = al_at_c<4>(ctx);
  const auto loc_map = al_at_c<2>(ctx);
  const auto vmap = al_at_c<3>(ctx);
  const auto data_map = al_at_c<1>(ctx);
  const auto t0 = xa_be_x64_pick_gpr_temp(nullptr);
  const auto tmp0 = xa_be_x64_fr_tmp0(fr);
  const auto st4 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = st3;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{3}, int64_t{5}, tmp0, t0), _x_th_1);
    return xa_be_x64_load_op_gpr(op_scrut, t0, loc_map, vmap, fr, nullptr, data_map, _x_th_2);
  }();
  const auto st5 = [&]() -> AlVal {
    if (al_truthy(scrut_val_p)) {
      [[maybe_unused]] const auto _x_th_1 = st4;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{13}, t0, int64_t{7}), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{5}, "ne", def_entry), _x_th_2);
      return xa_be_x64_emit(al_list(int64_t{36}, t0, int64_t{3}), _x_th_3);
    } else {
      return st4;
    }
  }();
  const auto st6 = [&]() -> AlVal {
    if (mn == int64_t{0}) {
      return st5;
    } else if (al_truthy(xa_be_x64_i32_fits(mn))) {
      return xa_be_x64_emit(al_list(int64_t{12}, t0, mn), st5);
    } else {
      [[maybe_unused]] const auto _x_th_1 = st5;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{4}, int64_t{11}, mn), _x_th_1);
      return xa_be_x64_emit(al_list(int64_t{24}, t0, int64_t{11}), _x_th_2);
    }
  }();
  const auto st7 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = st6;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit_seq(
      al_list(
        al_list(int64_t{10}, t0, span),
        al_list(int64_t{5}, "ae", def_entry),
        al_list(int64_t{15}, int64_t{11}, jtbl_lbl),
        al_list(int64_t{44}, int64_t{11}, int64_t{11}, t0),
        al_list(int64_t{2}, t0, int64_t{5}, tmp0),
        sexp(int64_t{60}, int64_t{11})
      ),
      _x_th_1
    );
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit_jtbl_tramps(src_bid, tramps, air_fn, ctx, _x_th_2);
    return xa_be_x64_emit_seq(
      al_list(al_list(int64_t{0}, def_entry), al_list(int64_t{2}, t0, int64_t{5}, tmp0)),
      _x_th_3
    );
  }();
  const auto st8 = al_if(al_truthy(direct_def_p), [&]() { return st7; }, [&]() { return xa_be_x64_emit(al_list(int64_t{0}, def_target), st7); });
  return xa_be_x64_emit_jump_to_bref(src_bid, def_bref, next_bid, air_fn, ctx, st8);
}

/// True when switch scrutinee `nm` is defined in block `bid` by `l.and` with a constant mask in [0, span), so the
/// table index is always in range and its bounds check is redundant.
[[nodiscard]] AlVal xa_be_x64_switch_masked_p(auto air_fn, auto bid, auto nm, auto span) {
  const auto insts = xa_air_blk_insts(xa_air_v_blk_at(xa_air_fn_blocks(air_fn), bid));
  return xa_be_x64_switch_masked_loop(
    insts,
    al_fx_sub(xa_air_v_ninsts(insts), int64_t{1}),
    nm,
    span
  );
}

/// Scans a block backwards for the definition of `nm` (see xa-be-x64-switch-masked-p). Narrow results are kept
/// sign-extended in their 64-bit register, so the mask must also clear the type's sign bit (i8 needs a mask below
/// 128; i16/i32/i64 are covered by span <= 256); other result types never qualify.
[[nodiscard]] AlVal xa_be_x64_switch_masked_loop(auto insts, auto i, auto nm, auto span) {
  if (i < int64_t{0}) {
    return nullptr;
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto dsts = xa_air_inst_dsts(ins);
    if (al_is_pair(dsts) && al_equal(xa_air_v_dst_name(al_head(dsts)), nm)) {
      const auto args = xa_air_inst_args(ins);
      const auto a1 = al_if((al_is_pair(args) && al_is_pair(al_tail(args))), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return nullptr; });
      const auto m = al_if((al_is_pair(a1) && al_eq(xa_air_v_op_tag(a1), al_sym("imm-i"))), [&]() { return xa_air_v_op_arg1(a1); }, [&]() { return nullptr; });
      const auto dty = al_str(xa_air_v_dst_type(al_head(dsts)));
      const auto lim = [&]() -> AlVal {
        if (al_equal(dty, "i64") || al_equal(dty, "i32") || al_equal(dty, "i16")) {
          return span;
        } else if (al_equal(dty, "i8")) {
          if (span < int64_t{128}) {
            return span;
          } else {
            return int64_t{128};
          }
        } else {
          return int64_t{0};
        }
      }();
      return (al_equal(al_str(xa_air_inst_op(ins)), "l.and") &&
        al_is_int(m) &&
        (m >= int64_t{0}) &&
        (m < lim));
    } else {
      return xa_be_x64_switch_masked_loop(insts, al_fx_sub(i, int64_t{1}), nm, span);
    }
  }
}

/// Return the logical inverse of an x86-64 condition code (e.g. "e" <-> "ne", "l" <-> "ge").
[[nodiscard]] AlVal xa_be_x64_invert_cc(auto cc) {
  const auto xar_case_k = cc;
  if (al_equal(xar_case_k, "e")) {
    return "ne";
  } else if (al_equal(xar_case_k, "ne")) {
    return "e";
  } else if (al_equal(xar_case_k, "l")) {
    return "ge";
  } else if (al_equal(xar_case_k, "ge")) {
    return "l";
  } else if (al_equal(xar_case_k, "le")) {
    return "g";
  } else if (al_equal(xar_case_k, "g")) {
    return "le";
  } else if (al_equal(xar_case_k, "b")) {
    return "ae";
  } else if (al_equal(xar_case_k, "ae")) {
    return "b";
  } else if (al_equal(xar_case_k, "be")) {
    return "a";
  } else if (al_equal(xar_case_k, "a")) {
    return "be";
  } else if (al_equal(xar_case_k, "o")) {
    return "no";
  } else if (al_equal(xar_case_k, "no")) {
    return "o";
  } else if (al_equal(xar_case_k, "s")) {
    return "ns";
  } else if (al_equal(xar_case_k, "ns")) {
    return "s";
  } else {
    throw std::runtime_error(al_str(al_cat("x64: cannot invert condition code ", al_str(cc))));
  }
}

/// Emit a cold out-of-line edge-copy stub into `cold-acc` and return the updated codegen state.
[[nodiscard]] AlVal xa_be_x64_emit_cold_edge_stub(auto lbl, auto movs, auto bref, auto tgt_lbl, auto air_fn, auto ctx, auto st) {
  const auto sc0 = al_list(
    al_cons(al_list(int64_t{0}, lbl), al_nth(int64_t{1}, st)),
    al_nth(int64_t{0}, st),
    al_nth(int64_t{2}, st)
  );
  const auto sc1 = xa_be_x64_emit_edge_copies_movs(movs, bref, air_fn, ctx, sc0);
  const auto sc2 = xa_be_x64_emit(al_list(int64_t{7}, tgt_lbl), sc1);
  return al_list(al_nth(int64_t{1}, sc2), al_nth(int64_t{0}, sc2), al_nth(int64_t{2}, sc2));
}

/// True when block `bid` is a loop header (`"loop-header"` attr), so edge copies targeting it stay inline.
// local
[[nodiscard]] AlVal xa_be_x64_blk_lh_p(auto air_fn, auto bid) {
  if (bid < int64_t{0}) {
    return nullptr;
  } else {
    const auto battrs = xa_air_blk_attrs(xa_air_v_blk_at(xa_air_fn_blocks(air_fn), bid));
    return al_and(
      al_is_pair(battrs),
      [&]() -> AlVal {
        return xa_air_v_has_attr_p(battrs, "loop-header");
      }
    );
  }
}

/// Emit a conditional branch from live RFLAGS with fallthrough optimization and out-of-line cold edge-copy stubs
/// whenever the copy-free arm falls straight through to `next-bid` (keeping hot loop back-edge copies inline).
[[nodiscard]] AlVal xa_be_x64_emit_cc_br(auto cc, auto bid, auto tbref0, auto fbref0, auto next_bid, auto air_fn, auto ctx, auto st) {
  const auto blk_lbl_map = al_at_c<6>(ctx);
  const auto bmap = al_at_c<7>(ctx);
  const auto bjoin_m = al_at_c<9>(ctx);
  const auto tbref = al_if(al_is_null(bjoin_m), [&]() { return tbref0; }, [&]() { return xa_be_x64_resolve_bref(tbref0, bjoin_m, int64_t{6}); });
  const auto fbref = al_if(al_is_null(bjoin_m), [&]() { return fbref0; }, [&]() { return xa_be_x64_resolve_bref(fbref0, bjoin_m, int64_t{6}); });
  const auto tbid = al_get(bmap, xa_air_v_op_arg1(tbref));
  const auto fbid = al_get(bmap, xa_air_v_op_arg1(fbref));
  const auto tlbl = xa_be_x64_block_label(blk_lbl_map, tbid);
  const auto flbl = xa_be_x64_block_label(blk_lbl_map, fbid);
  const auto tmovs = xa_be_x64_bref_edge_movs(tbref, air_fn, ctx);
  const auto fmovs = xa_be_x64_bref_edge_movs(fbref, air_fn, ctx);
  const auto tec_p = al_or(
    xa_be_x64_edge_has_const_p(xa_air_v_op_arg2(tbref)),
    [&]() -> AlVal {
      return (al_is_pair(tmovs) || al_is_pair(xa_be_x64_backedge_scrub_locs(tbref, air_fn, ctx)));
    }
  );
  const auto fec_p = al_or(
    xa_be_x64_edge_has_const_p(xa_air_v_op_arg2(fbref)),
    [&]() -> AlVal {
      return (al_is_pair(fmovs) || al_is_pair(xa_be_x64_backedge_scrub_locs(fbref, air_fn, ctx)));
    }
  );
  const auto t_lh = al_or((tbid == bid), [&]() -> AlVal { return xa_be_x64_blk_lh_p(air_fn, tbid); });
  const auto f_lh = al_or((fbid == bid), [&]() -> AlVal { return xa_be_x64_blk_lh_p(air_fn, fbid); });
  const auto inv_cc = xa_be_x64_invert_cc(cc);
  if ((!al_truthy(tec_p)) && (!al_truthy(fec_p))) {
    if ((!al_is_null(next_bid)) && (fbid == next_bid)) {
      return xa_be_x64_emit(al_list(int64_t{5}, cc, tlbl), st);
    } else if ((!al_is_null(next_bid)) && (tbid == next_bid)) {
      return xa_be_x64_emit(al_list(int64_t{5}, inv_cc, flbl), st);
    } else {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{5}, cc, tlbl), _x_th_1);
      return xa_be_x64_emit(al_list(int64_t{7}, flbl), _x_th_2);
    }
  } else if (al_truthy(tec_p) && (!al_truthy(fec_p))) {
    if ((!al_is_null(next_bid)) &&
      (fbid == next_bid) &&
      (!(tbid == fbid)) &&
      ((!al_truthy(t_lh)) || al_truthy(f_lh))) {
      const auto lt_r = xa_be_x64_new_lbl(".Lbte_", st);
      const auto lt = al_head(lt_r);
      const auto st1 = xa_be_x64_emit(al_list(int64_t{5}, cc, lt), al_tail(lt_r));
      return xa_be_x64_emit_cold_edge_stub(lt, tmovs, tbref, tlbl, air_fn, ctx, st1);
    } else {
      const auto st1 = [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = st;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{5}, inv_cc, flbl), _x_th_1);
        return xa_be_x64_emit_edge_copies_movs(tmovs, tbref, air_fn, ctx, _x_th_2);
      }();
      if ((!al_is_null(next_bid)) && (tbid == next_bid)) {
        return st1;
      } else {
        return xa_be_x64_emit(al_list(int64_t{7}, tlbl), st1);
      }
    }
  } else if ((!al_truthy(tec_p)) && al_truthy(fec_p)) {
    if ((!al_is_null(next_bid)) &&
      (tbid == next_bid) &&
      (!(tbid == fbid)) &&
      ((!al_truthy(f_lh)) || al_truthy(t_lh))) {
      const auto lf_r = xa_be_x64_new_lbl(".Lbfe_", st);
      const auto lf = al_head(lf_r);
      const auto st1 = xa_be_x64_emit(al_list(int64_t{5}, inv_cc, lf), al_tail(lf_r));
      return xa_be_x64_emit_cold_edge_stub(lf, fmovs, fbref, flbl, air_fn, ctx, st1);
    } else {
      const auto st1 = [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = st;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{5}, cc, tlbl), _x_th_1);
        return xa_be_x64_emit_edge_copies_movs(fmovs, fbref, air_fn, ctx, _x_th_2);
      }();
      if ((!al_is_null(next_bid)) && (fbid == next_bid)) {
        return st1;
      } else {
        return xa_be_x64_emit(al_list(int64_t{7}, flbl), st1);
      }
    }
  } else {
    const auto lf_r = xa_be_x64_new_lbl(".Lbrf_", st);
    const auto lf = al_head(lf_r);
    const auto st1 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = al_tail(lf_r);
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{5}, inv_cc, lf), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit_edge_copies_movs(tmovs, tbref, air_fn, ctx, _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{7}, tlbl), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{0}, lf), _x_th_4);
      return xa_be_x64_emit_edge_copies_movs(fmovs, fbref, air_fn, ctx, _x_th_5);
    }();
    if ((!al_is_null(next_bid)) && (fbid == next_bid)) {
      return st1;
    } else {
      return xa_be_x64_emit(al_list(int64_t{7}, flbl), st1);
    }
  }
}

/// Emit the 2-branch RFLAGS sequence required for compound IEEE-754 predicates (oeq, une, ord, uno) after ucomisd.
[[nodiscard]] AlVal xa_be_x64_emit_fcmp2_br(auto pred, [[maybe_unused]] auto bid, auto tbref0, auto fbref0, auto next_bid, auto air_fn, auto ctx, auto st) {
  const auto blk_lbl_map = al_at_c<6>(ctx);
  const auto bmap = al_at_c<7>(ctx);
  const auto bjoin_m = al_at_c<9>(ctx);
  const auto tbref = al_if(al_is_null(bjoin_m), [&]() { return tbref0; }, [&]() { return xa_be_x64_resolve_bref(tbref0, bjoin_m, int64_t{6}); });
  const auto fbref = al_if(al_is_null(bjoin_m), [&]() { return fbref0; }, [&]() { return xa_be_x64_resolve_bref(fbref0, bjoin_m, int64_t{6}); });
  const auto tbid = al_get(bmap, xa_air_v_op_arg1(tbref));
  const auto fbid = al_get(bmap, xa_air_v_op_arg1(fbref));
  const auto tlbl = xa_be_x64_block_label(blk_lbl_map, tbid);
  const auto flbl = xa_be_x64_block_label(blk_lbl_map, fbid);
  const auto tmovs = xa_be_x64_bref_edge_movs(tbref, air_fn, ctx);
  const auto fmovs = xa_be_x64_bref_edge_movs(fbref, air_fn, ctx);
  const auto tec_p = al_or(
    xa_be_x64_edge_has_const_p(xa_air_v_op_arg2(tbref)),
    [&]() -> AlVal {
      return (al_is_pair(tmovs) || al_is_pair(xa_be_x64_backedge_scrub_locs(tbref, air_fn, ctx)));
    }
  );
  const auto fec_p = al_or(
    xa_be_x64_edge_has_const_p(xa_air_v_op_arg2(fbref)),
    [&]() -> AlVal {
      return (al_is_pair(fmovs) || al_is_pair(xa_be_x64_backedge_scrub_locs(fbref, air_fn, ctx)));
    }
  );
  const auto tr_r = al_if(al_truthy(tec_p), [&]() { return xa_be_x64_new_lbl(".Lft_", st); }, [&]() { return al_cons(tlbl, st); });
  const auto t_edge = al_head(tr_r);
  const auto fr_r = al_if(al_truthy(fec_p), [&]() { return xa_be_x64_new_lbl(".Lff_", al_tail(tr_r)); }, [&]() { return al_cons(flbl, al_tail(tr_r)); });
  const auto f_edge = al_head(fr_r);
  const auto s0 = al_tail(fr_r);
  const auto s1 = [&]() -> AlVal {
    if (al_equal(pred, "oeq") || al_equal(pred, "eq")) {
      [[maybe_unused]] const auto _x_th_1 = s0;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{5}, "b", f_edge), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{5}, "e", t_edge), _x_th_2);
      return xa_be_x64_emit(al_list(int64_t{7}, f_edge), _x_th_3);
    } else if (al_equal(pred, "une") || al_equal(pred, "ne")) {
      [[maybe_unused]] const auto _x_th_1 = s0;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{5}, "ne", t_edge), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{5}, "b", t_edge), _x_th_2);
      return xa_be_x64_emit(al_list(int64_t{7}, f_edge), _x_th_3);
    } else if (al_equal(pred, "ord")) {
      [[maybe_unused]] const auto _x_th_1 = s0;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{5}, "ne", t_edge), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{5}, "ae", t_edge), _x_th_2);
      return xa_be_x64_emit(al_list(int64_t{7}, f_edge), _x_th_3);
    } else {
      [[maybe_unused]] const auto _x_th_1 = s0;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{5}, "ne", f_edge), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{5}, "b", t_edge), _x_th_2);
      return xa_be_x64_emit(al_list(int64_t{7}, f_edge), _x_th_3);
    }
  }();
  const auto s2 = [&]() -> AlVal {
    if (al_truthy(tec_p)) {
      const auto st1 = [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = s1;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{0}, t_edge), _x_th_1);
        return xa_be_x64_emit_edge_copies_movs(tmovs, tbref, air_fn, ctx, _x_th_2);
      }();
      if ((!al_is_null(next_bid)) && (tbid == next_bid) && (!al_truthy(fec_p))) {
        return st1;
      } else {
        return xa_be_x64_emit(al_list(int64_t{7}, tlbl), st1);
      }
    } else {
      return s1;
    }
  }();
  if (al_truthy(fec_p)) {
    const auto st2 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = s2;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{0}, f_edge), _x_th_1);
      return xa_be_x64_emit_edge_copies_movs(fmovs, fbref, air_fn, ctx, _x_th_2);
    }();
    if ((!al_is_null(next_bid)) && (fbid == next_bid)) {
      return st2;
    } else {
      return xa_be_x64_emit(al_list(int64_t{7}, flbl), st2);
    }
  } else {
    return s2;
  }
}

/// Count vreg uses inside a `blk-ref` or `sw-arm` without allocating a worklist.
// local
// !unique: m: !map, -> !map
[[nodiscard]] AlMap xa_be_x64_count_bargs(auto ops, AlMap m) {
  if (al_is_null(ops)) {
    return m;
  } else {
    const auto op = al_head(ops);
    if (al_eq(xa_air_v_op_tag(op), al_sym("var"))) {
      const auto vn = xa_air_v_op_arg1(op);
      const auto c = al_get(m, vn);
      return xa_be_x64_count_bargs(
        al_tail(ops),
        al_put(m, vn, al_if(al_is_null(c), [&]() { return int64_t{1}; }, [&]() { return al_fx_add(c, int64_t{1}); }))
      );
    } else {
      return xa_be_x64_count_bargs(al_tail(ops), m);
    }
  }
}

/// Direct traversal counting vreg occurrences across operands, block refs, and switch arms.
// local
// !unique: m: !map, -> !map
[[nodiscard]] AlMap xa_be_x64_count_ops_wl(auto wl, AlMap m) {
  if (al_is_null(wl)) {
    return m;
  } else {
    const auto op = al_head(wl);
    const auto rest = al_tail(wl);
    const auto tag = xa_air_v_op_tag(op);
    if (al_eq(tag, al_sym("var"))) {
      const auto vn = xa_air_v_op_arg1(op);
      const auto c = al_get(m, vn);
      return xa_be_x64_count_ops_wl(
        rest,
        al_put(m, vn, al_if(al_is_null(c), [&]() { return int64_t{1}; }, [&]() { return al_fx_add(c, int64_t{1}); }))
      );
    } else if (al_eq(tag, al_sym("blk-ref"))) {
      const auto bargs = xa_air_v_op_arg2(op);
      return xa_be_x64_count_ops_wl(
        rest,
        al_if(al_is_null(bargs), [&]() { return m; }, [&]() { return xa_be_x64_count_bargs(bargs, m); })
      );
    } else if (al_eq(tag, al_sym("sw-arm"))) {
      const auto bargs = xa_air_v_op_arg2(xa_air_v_op_arg2(op));
      return xa_be_x64_count_ops_wl(
        rest,
        al_if(al_is_null(bargs), [&]() { return m; }, [&]() { return xa_be_x64_count_bargs(bargs, m); })
      );
    } else {
      return xa_be_x64_count_ops_wl(rest, m);
    }
  }
}

/// Accumulate vreg use counts across all instructions in a block.
// local
// !unique: m: !map, -> !map
[[nodiscard]] AlMap xa_be_x64_count_insts_uses(auto insts, auto i, auto n, AlMap m) {
  if (i >= n) {
    return m;
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    return xa_be_x64_count_insts_uses(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      xa_be_x64_count_ops_wl(xa_air_inst_args(ins), m)
    );
  }
}

/// Compute per-vreg use counts across a whole function to identify single-use compare/ovf flags for branch fusion.
// local
// !unique: m: !map
[[nodiscard]] AlMap xa_be_x64_count_fn_uses_blks(auto blks, auto i, auto n, AlMap m) {
  if (i >= n) {
    return m;
  } else {
    const auto blk = xa_air_v_blk_at(blks, i);
    const auto insts = xa_air_blk_insts(blk);
    const AlMap m1 = xa_be_x64_count_insts_uses(insts, int64_t{0}, xa_air_v_ninsts(insts), m); // !unique
    const auto tm = xa_air_blk_term(blk);
    if (al_is_null(tm)) {
      return xa_be_x64_count_fn_uses_blks(blks, al_fx_add(i, int64_t{1}), n, m1);
    } else {
      return xa_be_x64_count_fn_uses_blks(
        blks,
        al_fx_add(i, int64_t{1}),
        n,
        xa_be_x64_count_ops_wl(xa_air_term_args(tm), m1)
      );
    }
  }
}

/// Use count of AIR variable `name` (nil when unused) in a use-count table: `(vec vmap counts)` from
/// `xa-be-x64-count-fn-uses` (counts: an i64-vec indexed by vreg id), or a name -> count map.
[[nodiscard]] AlVal xa_be_x64_use_cnt(auto ucm, auto name) {
  if (al_is_vec(ucm)) {
    const auto vid = xa_air_ra_vmap_get(al_at_c<0>(ucm), name);
    if (al_is_null(vid)) {
      return nullptr;
    } else {
      const auto c = al_vec_ref(al_at_c<1>(ucm), vid);
      if (c == int64_t{0}) {
        return nullptr;
      } else {
        return c;
      }
    }
  } else {
    return al_get(ucm, name);
  }
}

/// Counts one use of variable `vn` in slot `vid` of `cv`, or flags slot `nv` for a name without a vreg id.
// local
// !unique: cv: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> xa_be_x64_ucnt_one(auto vn, auto vmap, int64_t nv, std::vector<int64_t> cv) {
  const auto vid = xa_air_ra_vmap_get(vmap, vn);
  if (al_is_int(vid) && (vid >= int64_t{0}) && (vid < nv)) {
    return al_vec_set(cv, vid, al_fx_add(al_vec_ref(cv, vid), int64_t{1}));
  } else {
    return al_vec_set(cv, nv, int64_t{1});
  }
}

/// xa-be-x64-count-bargs over vreg-id slots.
// local
// !unique: cv: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> xa_be_x64_ucnt_bargs(auto ops, auto vmap, int64_t nv, std::vector<int64_t> cv) {
  if (al_is_null(ops)) {
    return cv;
  } else {
    const auto op = al_head(ops);
    if (al_eq(xa_air_v_op_tag(op), al_sym("var"))) {
      return xa_be_x64_ucnt_bargs(
        al_tail(ops),
        vmap,
        nv,
        xa_be_x64_ucnt_one(xa_air_v_op_arg1(op), vmap, nv, cv)
      );
    } else {
      return xa_be_x64_ucnt_bargs(al_tail(ops), vmap, nv, cv);
    }
  }
}

/// xa-be-x64-count-ops-wl over vreg-id slots.
// local
// !unique: cv: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> xa_be_x64_ucnt_ops(auto wl, auto vmap, int64_t nv, std::vector<int64_t> cv) {
  if (al_is_null(wl)) {
    return cv;
  } else {
    const auto op = al_head(wl);
    const auto rest = al_tail(wl);
    const auto tag = xa_air_v_op_tag(op);
    if (al_eq(tag, al_sym("var"))) {
      return xa_be_x64_ucnt_ops(
        rest,
        vmap,
        nv,
        xa_be_x64_ucnt_one(xa_air_v_op_arg1(op), vmap, nv, cv)
      );
    } else if (al_eq(tag, al_sym("blk-ref"))) {
      const auto bargs = xa_air_v_op_arg2(op);
      return xa_be_x64_ucnt_ops(
        rest,
        vmap,
        nv,
        al_if(al_is_null(bargs), [&]() { return cv; }, [&]() { return xa_be_x64_ucnt_bargs(bargs, vmap, nv, cv); })
      );
    } else if (al_eq(tag, al_sym("sw-arm"))) {
      const auto bargs = xa_air_v_op_arg2(xa_air_v_op_arg2(op));
      return xa_be_x64_ucnt_ops(
        rest,
        vmap,
        nv,
        al_if(al_is_null(bargs), [&]() { return cv; }, [&]() { return xa_be_x64_ucnt_bargs(bargs, vmap, nv, cv); })
      );
    } else {
      return xa_be_x64_ucnt_ops(rest, vmap, nv, cv);
    }
  }
}

/// xa-be-x64-count-insts-uses over vreg-id slots.
// local
// !unique: cv: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> xa_be_x64_ucnt_insts(auto insts, auto i, auto n, auto vmap, int64_t nv, std::vector<int64_t> cv) {
  if (i >= n) {
    return cv;
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    return xa_be_x64_ucnt_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      vmap,
      nv,
      xa_be_x64_ucnt_ops(xa_air_inst_args(ins), vmap, nv, cv)
    );
  }
}

/// xa-be-x64-count-fn-uses-blks over vreg-id slots.
// local
// !unique: cv: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> xa_be_x64_ucnt_blks(auto blks, auto i, auto n, auto vmap, int64_t nv, std::vector<int64_t> cv) {
  if (i >= n) {
    return cv;
  } else {
    const auto blk = xa_air_v_blk_at(blks, i);
    const auto insts = xa_air_blk_insts(blk);
    const std::vector<int64_t> cv1 = xa_be_x64_ucnt_insts(insts, int64_t{0}, xa_air_v_ninsts(insts), vmap, nv, cv); // !unique
    const auto tm = xa_air_blk_term(blk);
    if (al_is_null(tm)) {
      return xa_be_x64_ucnt_blks(blks, al_fx_add(i, int64_t{1}), n, vmap, nv, cv1);
    } else {
      return xa_be_x64_ucnt_blks(
        blks,
        al_fx_add(i, int64_t{1}),
        n,
        vmap,
        nv,
        xa_be_x64_ucnt_ops(xa_air_term_args(tm), vmap, nv, cv1)
      );
    }
  }
}

/// Use counts of a function's AIR variables for xa-be-x64-use-cnt: one slot per vreg id of an `nv + 1` slot i64-vec
/// filled in place (no allocation, so it stays young) when it fits the dense-table cap and every used name has a vreg
/// id (slot `nv` flags one that does not), else the name -> count map of xa-be-x64-count-fn-uses-blks.
[[nodiscard]] AlVal xa_be_x64_count_fn_uses(auto blks, auto nblks, auto vmap, auto nv) {
  if ((nv <= int64_t{0}) || (nv >= xa_be_x64_live_vids_cap())) {
    return xa_be_x64_count_fn_uses_blks(blks, int64_t{0}, nblks, {});
  } else {
    const auto cv = xa_be_x64_ucnt_blks(
      blks,
      int64_t{0},
      nblks,
      vmap,
      al_narrow<int64_t>(nv),
      al_i64_vec_make(al_fx_add(nv, int64_t{1}), int64_t{0})
    );
    if (al_vec_ref(cv, nv) == int64_t{0}) {
      return std::vector<AlVal>{vmap, cv};
    } else {
      return xa_be_x64_count_fn_uses_blks(blks, int64_t{0}, nblks, {});
    }
  }
}

/// Count occurrences of variable `cname` in a block-reference argument list.
[[nodiscard]] AlVal xa_be_x64_bref_var_count_loop(auto cname, auto ops, auto acc) {
  if (al_is_null(ops)) {
    return acc;
  } else {
    const auto op = al_head(ops);
    return xa_be_x64_bref_var_count_loop(
      cname,
      al_tail(ops),
      al_if((al_eq(xa_air_v_op_tag(op), al_sym("var")) && al_equal(xa_air_v_op_arg1(op), cname)), [&]() { return al_fx_add(acc, int64_t{1}); }, [&]() { return acc; })
    );
  }
}

/// Check that substituting an integer constant for `cname` in edge arguments never feeds a `val`-typed block parameter.
[[nodiscard]] AlVal xa_be_x64_bref_subst_safe_loop(auto cname, auto bparams, auto ops) {
  if (al_is_null(bparams) || al_is_null(ops)) {
    return true;
  } else if (al_eq(xa_air_v_op_tag(al_head(ops)), al_sym("var")) &&
    al_equal(xa_air_v_op_arg1(al_head(ops)), cname) &&
    al_truthy(xa_air_v_type_is_p(xa_air_v_param_type(al_head(bparams)), "val"))) {
    return nullptr;
  } else {
    return xa_be_x64_bref_subst_safe_loop(cname, al_tail(bparams), al_tail(ops));
  }
}

/// Check whether replacing condition variable `cname` with a boolean immediate in `bref` is type-safe for its target block.
[[nodiscard]] AlVal xa_be_x64_bref_subst_safe_p(auto cname, auto bref, auto air_fn, auto bmap) {
  const auto bname = xa_air_v_op_arg1(bref);
  const auto bargs = xa_air_v_op_arg2(bref);
  if (al_is_null(bargs)) {
    return true;
  } else {
    const auto dst_bid = al_get(bmap, bname);
    const auto dblk = xa_air_v_blk_at(xa_air_fn_blocks(air_fn), dst_bid);
    return xa_be_x64_bref_subst_safe_loop(cname, xa_air_blk_params(dblk), bargs);
  }
}

/// Replace every variable reference to `cname` in an edge argument list with `(imm-i imm-val)`.
[[nodiscard]] AlVal xa_be_x64_bref_subst_args(auto cname, auto imm_val, auto ops, auto acc) {
  if (al_is_null(ops)) {
    return al_reverse(acc);
  } else {
    const auto op = al_head(ops);
    return xa_be_x64_bref_subst_args(
      cname,
      imm_val,
      al_tail(ops),
      al_cons(al_if((al_eq(xa_air_v_op_tag(op), al_sym("var")) && al_equal(xa_air_v_op_arg1(op), cname)), [&]() { return al_list(al_sym("imm-i"), imm_val); }, [&]() { return op; }), acc)
    );
  }
}

/// Substitute known branch condition value `imm-val` for `cname` inside a block reference's arguments.
[[nodiscard]] AlVal xa_be_x64_bref_subst(auto cname, auto imm_val, auto bref) {
  const auto bargs = xa_air_v_op_arg2(bref);
  if (al_is_null(bargs)) {
    return bref;
  } else {
    return al_list(
      al_sym("blk-ref"),
      xa_air_v_op_arg1(bref),
      xa_be_x64_bref_subst_args(cname, imm_val, bargs, nullptr)
    );
  }
}

/// Low-bit mask m = 2^n - 1 (1 <= m <= 127) whose `test` stays the compact imm8 form, as a predicate.
[[nodiscard]] AlVal xa_be_x64_low_mask_p(auto m) {
  const auto xar_case_k = m;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{1}:
      case int64_t{3}:
      case int64_t{7}:
      case int64_t{15}:
      case int64_t{31}:
      case int64_t{63}:
      case int64_t{127}:
      {
        return true;
      }
      default: break;
    }
  }
  return nullptr;
}

/// Recognize a single-use `t = l.and x m` (64-bit, low-bit mask m, x a vreg) compared by `l.eq`/`l.ne` against a
/// nonzero k with k <= m. `(x & m) == k` holds exactly when `((x - k) & m) == 0`, so the tag check lowers to
/// `lea s, [x - k]; test s, m` (one instruction less than `mov`/`and`/`cmp`, and `x` stays intact for copy
/// propagation). Returns `(list 'lea cc x-op k m t-name)` or nil.
[[nodiscard]] AlVal xa_be_x64_and_tag_info(auto prev_ins, auto last_ins, auto use_cnt_m) {
  const auto pop0 = xa_air_inst_op(prev_ins);
  const auto pop = al_if(al_is_str(pop0), [&]() { return pop0; }, [&]() { return al_str(pop0); });
  const auto largs = al_if(al_equal(pop, "l.and"), [&]() { return xa_air_inst_args(last_ins); }, [&]() { return nullptr; });
  const auto la0 = al_nth(int64_t{0}, largs);
  const auto la1 = al_nth(int64_t{1}, largs);
  const auto tk = [&]() -> AlVal {
    if (al_is_null(largs)) {
      return nullptr;
    } else if (al_eq(xa_air_v_op_tag(la0), al_sym("var")) && al_eq(xa_air_v_op_tag(la1), al_sym("imm-i"))) {
      return al_cons(xa_air_v_op_arg1(la0), xa_air_v_op_arg1(la1));
    } else if (al_eq(xa_air_v_op_tag(la1), al_sym("var")) && al_eq(xa_air_v_op_tag(la0), al_sym("imm-i"))) {
      return al_cons(xa_air_v_op_arg1(la1), xa_air_v_op_arg1(la0));
    } else {
      return nullptr;
    }
  }();
  const auto pdsts = al_if(al_is_null(tk), [&]() { return nullptr; }, [&]() { return xa_air_inst_dsts(prev_ins); });
  if (al_is_null(tk) ||
    (!al_is_int(al_tail(tk))) ||
    (!(al_equal(xa_be_x64_use_cnt(use_cnt_m, al_head(tk)), int64_t{1}))) ||
    (!(al_is_pair(pdsts) &&
      al_is_null(al_tail(pdsts)) &&
      al_equal(xa_air_v_dst_name(al_head(pdsts)), al_head(tk)) &&
      al_truthy(xa_be_x64_w64_p(al_str(xa_air_v_dst_type(al_head(pdsts)))))))) {
    return nullptr;
  } else {
    const auto k = al_tail(tk);
    const auto pargs = xa_air_inst_args(prev_ins);
    const auto p0 = al_nth(int64_t{0}, pargs);
    const auto p1 = al_nth(int64_t{1}, pargs);
    const auto xm = [&]() -> AlVal {
      if (al_eq(xa_air_v_op_tag(p0), al_sym("var")) && al_eq(xa_air_v_op_tag(p1), al_sym("imm-i"))) {
        return al_cons(p0, xa_air_v_op_arg1(p1));
      } else if (al_eq(xa_air_v_op_tag(p1), al_sym("var")) && al_eq(xa_air_v_op_tag(p0), al_sym("imm-i"))) {
        return al_cons(p1, xa_air_v_op_arg1(p0));
      } else {
        return nullptr;
      }
    }();
    if ((!al_is_null(xm)) &&
      al_is_int(al_tail(xm)) &&
      al_truthy(xa_be_x64_low_mask_p(al_tail(xm))) &&
      (k >= int64_t{1}) &&
      (k <= al_tail(xm))) {
      return al_list(
        al_sym("lea"),
        (al_equal(al_str(xa_air_inst_op(last_ins)), "l.eq") ? "e" : "ne"),
        al_head(xm),
        k,
        al_tail(xm),
        al_head(tk)
      );
    } else {
      return nullptr;
    }
  }
}

/// Check if (l.and ...) + (l.eq/l.ne t 0) can fuse into a single x86 test + jcc; a compare against a nonzero
/// constant falls back to the `lea`+`test` form of `xa-be-x64-and-tag-info`.
[[nodiscard]] AlVal xa_be_x64_and_test_info(auto prev_ins, auto last_ins, auto use_cnt_m, auto loc_map, auto vmap, auto fr) {
  const auto lop0 = xa_air_inst_op(last_ins);
  const auto lop = al_if(al_is_str(lop0), [&]() { return lop0; }, [&]() { return al_str(lop0); });
  if (!(al_equal(lop, "l.eq") || al_equal(lop, "l.ne"))) {
    return nullptr;
  } else {
    const auto largs = xa_air_inst_args(last_ins);
    const auto la0 = al_nth(int64_t{0}, largs);
    const auto la1 = al_nth(int64_t{1}, largs);
    const auto tname = [&]() -> AlVal {
      if (al_eq(xa_air_v_op_tag(la0), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(la1), al_sym("imm-i")) &&
        al_equal(xa_air_v_op_arg1(la1), int64_t{0})) {
        return xa_air_v_op_arg1(la0);
      } else if (al_eq(xa_air_v_op_tag(la1), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(la0), al_sym("imm-i")) &&
        al_equal(xa_air_v_op_arg1(la0), int64_t{0})) {
        return xa_air_v_op_arg1(la1);
      } else {
        return nullptr;
      }
    }();
    const auto pop0 = xa_air_inst_op(prev_ins);
    const auto pop = al_if(al_is_str(pop0), [&]() { return pop0; }, [&]() { return al_str(pop0); });
    if (al_is_null(tname) ||
      (!(al_equal(xa_be_x64_use_cnt(use_cnt_m, tname), int64_t{1}))) ||
      (!(al_equal(pop, "l.and")))) {
      if (al_is_null(tname)) {
        return xa_be_x64_and_tag_info(prev_ins, last_ins, use_cnt_m);
      } else {
        return nullptr;
      }
    } else {
      const auto pdsts = xa_air_inst_dsts(prev_ins);
      if (!(al_is_pair(pdsts) &&
        al_is_null(al_tail(pdsts)) &&
        al_equal(xa_air_v_dst_name(al_head(pdsts)), tname) &&
        al_truthy(xa_be_x64_w64_p(al_str(xa_air_v_dst_type(al_head(pdsts))))))) {
        return nullptr;
      } else {
        const auto pargs = xa_air_inst_args(prev_ins);
        const auto p0 = al_nth(int64_t{0}, pargs);
        const auto p1 = al_nth(int64_t{1}, pargs);
        const auto cc = (al_equal(lop, "l.eq") ? "e" : "ne");
        if (al_eq(xa_air_v_op_tag(p1), al_sym("imm-i")) &&
          al_truthy(xa_be_x64_i32_fits(xa_air_v_op_arg1(p1)))) {
          return al_list(al_sym("imm"), cc, p0, xa_air_v_op_arg1(p1));
        } else if (al_eq(xa_air_v_op_tag(p0), al_sym("imm-i")) &&
          al_truthy(xa_be_x64_i32_fits(xa_air_v_op_arg1(p0)))) {
          return al_list(al_sym("imm"), cc, p1, xa_air_v_op_arg1(p0));
        } else if (al_eq(xa_air_v_op_tag(p1), al_sym("imm-i")) &&
          al_eq(xa_air_v_op_tag(p0), al_sym("var")) &&
          (!al_is_null(fr))) {
          const auto g0 = xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(p0), loc_map, vmap, fr));
          if (g0 >= int64_t{0}) {
            return al_list(al_sym("imm64"), cc, g0, xa_air_v_op_arg1(p1));
          } else {
            return nullptr;
          }
        } else if (al_eq(xa_air_v_op_tag(p0), al_sym("imm-i")) &&
          al_eq(xa_air_v_op_tag(p1), al_sym("var")) &&
          (!al_is_null(fr))) {
          const auto g1 = xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(p1), loc_map, vmap, fr));
          if (g1 >= int64_t{0}) {
            return al_list(al_sym("imm64"), cc, g1, xa_air_v_op_arg1(p0));
          } else {
            return nullptr;
          }
        } else if (al_eq(xa_air_v_op_tag(p0), al_sym("var")) && al_eq(xa_air_v_op_tag(p1), al_sym("var"))) {
          const auto g0 = xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(p0), loc_map, vmap, fr));
          const auto g1 = xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(p1), loc_map, vmap, fr));
          if ((g0 >= int64_t{0}) && (g1 >= int64_t{0})) {
            return al_list(al_sym("rr"), cc, g0, g1);
          } else {
            return nullptr;
          }
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Returns 0 (not fusible), 1 (1-insn cmp/fcmp/ovf+br), 2 (2-insn l.and + l.eq/ne 0 + br) or 3 (2-insn inline TC-window
/// probe `call.rt rt_w1d_vec_writable|rt_w1d_in_nursery` + l.eq/ne 0 + br, `xa-be-x64-wr-test-info`).
/// When from-bjoin-p is true, tbref/fbref came from a bool-join block J (not exclusively this block),
/// so edge-arg substitution is disallowed and uc == 1 is required strictly.
[[nodiscard]] AlVal xa_be_x64_fusible_br_kind(auto insts, auto ni, auto term, auto use_cnt_m, auto air_fn, auto ctx, auto from_bjoin_p) {
  if ((ni <= int64_t{0}) ||
    al_is_null(term) ||
    al_truthy([&]() -> AlVal {
      const auto top = xa_air_term_op(term);
      return (!(al_equal(al_if(al_is_str(top), [&]() { return top; }, [&]() { return al_str(top); }), "br")));
    }())) {
    return int64_t{0};
  } else {
    const auto targs = xa_air_term_args(term);
    if (al_is_null(targs) || (!(al_eq(xa_air_v_op_tag(al_head(targs)), al_sym("var"))))) {
      return int64_t{0};
    } else {
      const auto cname = xa_air_v_op_arg1(al_head(targs));
      const auto uc = xa_be_x64_use_cnt(use_cnt_m, cname);
      const auto tbref = al_nth(int64_t{1}, targs);
      const auto fbref = al_nth(int64_t{2}, targs);
      const auto nt_uses = al_if(al_truthy(from_bjoin_p), [&]() { return int64_t{0}; }, [&]() { return xa_be_x64_bref_var_count_loop(cname, xa_air_v_op_arg2(tbref), int64_t{0}); });
      const auto nf_uses = al_if(al_truthy(from_bjoin_p), [&]() { return int64_t{0}; }, [&]() { return xa_be_x64_bref_var_count_loop(cname, xa_air_v_op_arg2(fbref), int64_t{0}); });
      const auto n_edge = al_fx_add(nt_uses, nf_uses);
      if (al_is_null(uc) || (!(uc == al_fx_add(int64_t{1}, n_edge)))) {
        return int64_t{0};
      } else if ((n_edge > int64_t{0}) &&
        ((!(al_truthy(xa_be_x64_bref_subst_safe_p(cname, tbref, air_fn, al_at_c<7>(ctx))))) ||
          (!(al_truthy(xa_be_x64_bref_subst_safe_p(cname, fbref, air_fn, al_at_c<7>(ctx))))))) {
        return int64_t{0};
      } else {
        const auto last_ins = xa_air_v_inst_at(insts, al_fx_sub(ni, int64_t{1}));
        const auto lop0 = xa_air_inst_op(last_ins);
        const auto lop = al_if(al_is_str(lop0), [&]() { return lop0; }, [&]() { return al_str(lop0); });
        const auto ldsts = xa_air_inst_dsts(last_ins);
        if ((ni >= int64_t{2}) &&
          (al_equal(lop, "l.ne") || al_equal(lop, "l.eq")) &&
          (!(al_equal(xa_air_v_op_arg1(tbref), xa_air_v_op_arg1(fbref)))) &&
          al_is_pair(ldsts) &&
          al_is_null(al_tail(ldsts)) &&
          al_equal(xa_air_v_dst_name(al_head(ldsts)), cname) &&
          (!(al_is_null(xa_be_x64_wr_test_info(
            xa_air_v_inst_at(insts, al_fx_sub(ni, int64_t{2})),
            last_ins,
            use_cnt_m
          ))))) {
          return int64_t{3};
        } else if (al_truthy(xa_be_x64_cmp_op_p(lop)) || al_equal(lop, "l.fcmp")) {
          if (al_is_pair(ldsts) &&
            al_is_null(al_tail(ldsts)) &&
            al_equal(xa_air_v_dst_name(al_head(ldsts)), cname)) {
            if ((ni >= int64_t{2}) &&
              (!(al_is_null(xa_be_x64_and_test_info(
                xa_air_v_inst_at(insts, al_fx_sub(ni, int64_t{2})),
                last_ins,
                use_cnt_m,
                al_at_c<2>(ctx),
                al_at_c<3>(ctx),
                al_at_c<4>(ctx)
              ))))) {
              return int64_t{2};
            } else {
              return int64_t{1};
            }
          } else {
            return int64_t{0};
          }
        } else if (al_equal(lop, "l.add.ovf") ||
          al_equal(lop, "l.sub.ovf") ||
          al_equal(lop, "l.mul.ovf") ||
          al_equal(lop, "l.add.c") ||
          al_equal(lop, "l.sub.c")) {
          if (al_is_pair(ldsts) &&
            al_is_pair(al_tail(ldsts)) &&
            al_equal(xa_air_v_dst_name(al_nth(int64_t{1}, ldsts)), cname)) {
            return int64_t{1};
          } else {
            return int64_t{0};
          }
        } else if (al_equal(lop, "l.cas")) {
          if (al_is_pair(ldsts) &&
            al_is_pair(al_tail(ldsts)) &&
            al_equal(xa_air_v_dst_name(al_nth(int64_t{1}, ldsts)), cname) &&
            al_truthy(xa_be_x64_cas64_p(last_ins))) {
            return int64_t{1};
          } else {
            return int64_t{0};
          }
        } else {
          return int64_t{0};
        }
      }
    }
  }
}

/// Check if a block's `br` consumes a single-use flag produced by the immediately preceding cmp/fcmp/ovf/cas op.
[[nodiscard]] AlVal xa_be_x64_fusible_br_p(auto insts, auto ni, auto term, auto use_cnt_m) {
  if ((ni <= int64_t{0}) ||
    al_is_null(term) ||
    al_truthy([&]() -> AlVal {
      const auto top = xa_air_term_op(term);
      return (!(al_equal(al_if(al_is_str(top), [&]() { return top; }, [&]() { return al_str(top); }), "br")));
    }())) {
    return nullptr;
  } else {
    const auto targs = xa_air_term_args(term);
    if (al_is_null(targs) || (!(al_eq(xa_air_v_op_tag(al_head(targs)), al_sym("var"))))) {
      return nullptr;
    } else {
      const auto cname = xa_air_v_op_arg1(al_head(targs));
      const auto uc = xa_be_x64_use_cnt(use_cnt_m, cname);
      if (al_is_null(uc) || (!(uc == int64_t{1}))) {
        return nullptr;
      } else {
        const auto last_ins = xa_air_v_inst_at(insts, al_fx_sub(ni, int64_t{1}));
        const auto lop0 = xa_air_inst_op(last_ins);
        const auto lop = al_if(al_is_str(lop0), [&]() { return lop0; }, [&]() { return al_str(lop0); });
        const auto ldsts = xa_air_inst_dsts(last_ins);
        if (al_truthy(xa_be_x64_cmp_op_p(lop)) || al_equal(lop, "l.fcmp")) {
          return (al_is_pair(ldsts) &&
            al_is_null(al_tail(ldsts)) &&
            al_equal(xa_air_v_dst_name(al_head(ldsts)), cname));
        } else if (al_equal(lop, "l.add.ovf") ||
          al_equal(lop, "l.sub.ovf") ||
          al_equal(lop, "l.mul.ovf") ||
          al_equal(lop, "l.add.c") ||
          al_equal(lop, "l.sub.c")) {
          return (al_is_pair(ldsts) &&
            al_is_pair(al_tail(ldsts)) &&
            al_equal(xa_air_v_dst_name(al_nth(int64_t{1}, ldsts)), cname));
        } else if (al_equal(lop, "l.cas")) {
          return al_and(
            al_is_pair(ldsts),
            [&]() -> AlVal {
              return al_and(
                al_is_pair(al_tail(ldsts)),
                [&]() -> AlVal {
                  return al_and(
                    al_equal(xa_air_v_dst_name(al_nth(int64_t{1}, ldsts)), cname),
                    [&]() -> AlVal {
                      return xa_be_x64_cas64_p(last_ins);
                    }
                  );
                }
              );
            }
          );
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Lower a fused `l.and` + `l.eq`/`l.ne 0` + `br` sequence directly into x86-64 `test` and conditional jump.
[[nodiscard]] AlVal xa_be_x64_lower_fused_and_br(auto bid, auto prev_ins, auto last_ins, auto term, auto next_bid, auto air_fn, auto ctx, auto st) {
  const auto targs = xa_air_term_args(term);
  const auto cname = xa_air_v_op_arg1(al_head(targs));
  const auto tbref = xa_be_x64_bref_subst(cname, int64_t{1}, al_nth(int64_t{1}, targs));
  const auto fbref = xa_be_x64_bref_subst(cname, int64_t{0}, al_nth(int64_t{2}, targs));
  const auto data_map = al_at_c<1>(ctx);
  const auto loc_map = al_at_c<2>(ctx);
  const auto vmap = al_at_c<3>(ctx);
  const auto fr = al_at_c<4>(ctx);
  const auto tinfo = xa_be_x64_and_test_info(prev_ins, last_ins, al_at_c<8>(ctx), loc_map, vmap, fr);
  const auto kind = al_nth(int64_t{0}, tinfo);
  const auto cc = al_nth(int64_t{1}, tinfo);
  const auto st1 = [&]() -> AlVal {
    if (al_eq(kind, al_sym("lea"))) {
      const auto op_x = al_nth(int64_t{2}, tinfo);
      const auto k = al_nth(int64_t{3}, tinfo);
      const auto mask = al_nth(int64_t{4}, tinfo);
      const auto sg0 = xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(al_nth(int64_t{5}, tinfo), loc_map, vmap, fr));
      const auto xg = xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_x), loc_map, vmap, fr));
      const auto sg = al_if(((sg0 >= int64_t{0}) && (!(sg0 == int64_t{4})) && (!(sg0 == int64_t{5})) && (!(sg0 == xg))), [&]() { return sg0; }, [&]() { return int64_t{11}; });
      if ((xg >= int64_t{0}) && (!(xg == int64_t{4}))) {
        [[maybe_unused]] const auto _x_th_1 = st;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{14}, sg, xg, al_fx_sub(int64_t{0}, k)), _x_th_1);
        return xa_be_x64_emit(al_list(int64_t{13}, sg, mask), _x_th_2);
      } else {
        [[maybe_unused]] const auto _x_th_1 = st;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_gpr(op_x, sg, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{14}, sg, sg, al_fx_sub(int64_t{0}, k)), _x_th_2);
        return xa_be_x64_emit(al_list(int64_t{13}, sg, mask), _x_th_3);
      }
    } else if (al_eq(kind, al_sym("imm"))) {
      const auto op_x = al_nth(int64_t{2}, tinfo);
      const auto mask = al_nth(int64_t{3}, tinfo);
      const auto xg = al_if(al_eq(xa_air_v_op_tag(op_x), al_sym("var")), [&]() { return xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_x), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
      if (xg >= int64_t{0}) {
        return xa_be_x64_emit(al_list(int64_t{13}, xg, mask), st);
      } else {
        [[maybe_unused]] const auto _x_th_1 = st;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_gpr(op_x, int64_t{11}, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
        return xa_be_x64_emit(al_list(int64_t{13}, int64_t{11}, mask), _x_th_2);
      }
    } else if (al_eq(kind, al_sym("imm64"))) {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{4}, int64_t{11}, al_nth(int64_t{3}, tinfo)), _x_th_1);
      return xa_be_x64_emit(al_list(int64_t{28}, al_nth(int64_t{2}, tinfo), int64_t{11}), _x_th_2);
    } else {
      return xa_be_x64_emit(
        al_list(int64_t{28}, al_nth(int64_t{2}, tinfo), al_nth(int64_t{3}, tinfo)),
        st
      );
    }
  }();
  return xa_be_x64_emit_cc_br(cc, bid, tbref, fbref, next_bid, air_fn, ctx, st1);
}

/// Recognize the inline TC-window probe `w = call.rt rt_w1d_vec_writable|rt_w1d_in_nursery(obj)` (single use) tested
/// by `l.ne w 0` / `l.eq w 0` (either operand order) as the last two instructions of a block, so its `br` lowers to
/// direct jumps (`xa-be-x64-lower-fused-wr-br`). Returns `(list vw-p eq-p obj-op)` or nil.
[[nodiscard]] AlVal xa_be_x64_wr_test_info(auto prev_ins, auto last_ins, auto use_cnt_m) {
  const auto lop0 = xa_air_inst_op(last_ins);
  const auto lop = al_if(al_is_str(lop0), [&]() { return lop0; }, [&]() { return al_str(lop0); });
  const auto pop0 = xa_air_inst_op(prev_ins);
  const auto pop = al_if(al_is_str(pop0), [&]() { return pop0; }, [&]() { return al_str(pop0); });
  if (!((al_equal(lop, "l.eq") || al_equal(lop, "l.ne")) && al_equal(pop, "call.rt"))) {
    return nullptr;
  } else {
    const auto largs = xa_air_inst_args(last_ins);
    const auto la0 = al_nth(int64_t{0}, largs);
    const auto la1 = al_nth(int64_t{1}, largs);
    const auto wname = [&]() -> AlVal {
      if (al_eq(xa_air_v_op_tag(la0), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(la1), al_sym("imm-i")) &&
        al_equal(xa_air_v_op_arg1(la1), int64_t{0})) {
        return xa_air_v_op_arg1(la0);
      } else if (al_eq(xa_air_v_op_tag(la1), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(la0), al_sym("imm-i")) &&
        al_equal(xa_air_v_op_arg1(la0), int64_t{0})) {
        return xa_air_v_op_arg1(la1);
      } else {
        return nullptr;
      }
    }();
    const auto pargs = xa_air_inst_args(prev_ins);
    const auto pdsts = xa_air_inst_dsts(prev_ins);
    const auto rtn = xa_air_v_callee_name(pargs);
    if ((!al_is_null(wname)) &&
      (xa_list_len(largs) == int64_t{2}) &&
      (al_equal(rtn, "rt_w1d_vec_writable") || al_equal(rtn, "rt_w1d_in_nursery")) &&
      (xa_list_len(pargs) == int64_t{2}) &&
      al_is_pair(pdsts) &&
      al_is_null(al_tail(pdsts)) &&
      al_equal(xa_air_v_dst_name(al_head(pdsts)), wname) &&
      al_equal(xa_be_x64_use_cnt(use_cnt_m, wname), int64_t{1})) {
      return al_list(
        al_equal(rtn, "rt_w1d_vec_writable"),
        al_equal(lop, "l.eq"),
        al_nth(int64_t{1}, pargs)
      );
    } else {
      return nullptr;
    }
  }
}

/// Lower a fused TC-window probe + `l.eq`/`l.ne 0` + `br` (fusible kind 3) as direct jumps: the probe's miss edge
/// (an out-of-line copy stub when the edge carries block arguments) and its writable edge (copies inline after the hot
/// nursery window), so neither the probe's 0/1 result nor the b1 compare is materialized.
[[nodiscard]] AlVal xa_be_x64_lower_fused_wr_br([[maybe_unused]] auto bid, auto prev_ins, auto last_ins, auto term, auto next_bid, auto air_fn, auto ctx, auto st) {
  const auto targs = xa_air_term_args(term);
  const auto cname = xa_air_v_op_arg1(al_head(targs));
  const auto tbref0 = xa_be_x64_bref_subst(cname, int64_t{1}, al_nth(int64_t{1}, targs));
  const auto fbref0 = xa_be_x64_bref_subst(cname, int64_t{0}, al_nth(int64_t{2}, targs));
  const auto info = xa_be_x64_wr_test_info(prev_ins, last_ins, al_at_c<8>(ctx));
  const auto eq_p = al_nth(int64_t{1}, info);
  const auto bjoin_m = al_at_c<9>(ctx);
  const auto wbref1 = al_if(al_truthy(eq_p), [&]() { return fbref0; }, [&]() { return tbref0; });
  const auto nbref1 = al_if(al_truthy(eq_p), [&]() { return tbref0; }, [&]() { return fbref0; });
  const auto wbref = al_if(al_is_null(bjoin_m), [&]() { return wbref1; }, [&]() { return xa_be_x64_resolve_bref(wbref1, bjoin_m, int64_t{6}); });
  const auto nbref = al_if(al_is_null(bjoin_m), [&]() { return nbref1; }, [&]() { return xa_be_x64_resolve_bref(nbref1, bjoin_m, int64_t{6}); });
  const auto wbid = al_get(al_at_c<7>(ctx), xa_air_v_op_arg1(wbref));
  const auto nbid = al_get(al_at_c<7>(ctx), xa_air_v_op_arg1(nbref));
  const auto wlbl = xa_be_x64_block_label(al_at_c<6>(ctx), wbid);
  const auto nlbl = xa_be_x64_block_label(al_at_c<6>(ctx), nbid);
  const auto wmovs = xa_be_x64_bref_edge_movs(wbref, air_fn, ctx);
  const auto nmovs = xa_be_x64_bref_edge_movs(nbref, air_fn, ctx);
  const auto wec_p = al_or(
    xa_be_x64_edge_has_const_p(xa_air_v_op_arg2(wbref)),
    [&]() -> AlVal {
      return (al_is_pair(wmovs) || al_is_pair(xa_be_x64_backedge_scrub_locs(wbref, air_fn, ctx)));
    }
  );
  const auto nec_p = al_or(
    xa_be_x64_edge_has_const_p(xa_air_v_op_arg2(nbref)),
    [&]() -> AlVal {
      return (al_is_pair(nmovs) || al_is_pair(xa_be_x64_backedge_scrub_locs(nbref, air_fn, ctx)));
    }
  );
  const auto nr = al_if(al_truthy(nec_p), [&]() { return xa_be_x64_new_lbl(".Lvwn_", st); }, [&]() { return al_cons(nlbl, st); });
  const auto st1 = al_if(al_truthy(nec_p), [&]() { return xa_be_x64_emit_cold_edge_stub(al_head(nr), nmovs, nbref, nlbl, air_fn, ctx, al_tail(nr)); }, [&]() { return al_tail(nr); });
  const auto wr = al_if(al_truthy(wec_p), [&]() { return xa_be_x64_new_lbl(".Lvww_", st1); }, [&]() { return al_cons(wlbl, st1); });
  const auto w_next_p = ((!al_is_null(next_bid)) && (wbid == next_bid));
  const auto st2 = xa_be_x64_emit_wr_probe_br(
    al_nth(int64_t{0}, info),
    al_nth(int64_t{2}, info),
    al_head(wr),
    al_head(nr),
    al_or(wec_p, [&]() -> AlVal { return w_next_p; }),
    al_at_c<2>(ctx),
    al_at_c<3>(ctx),
    al_at_c<4>(ctx),
    al_at_c<1>(ctx),
    al_tail(wr)
  );
  if (al_truthy(wec_p)) {
    const auto st3 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = st2;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{0}, al_head(wr)), _x_th_1);
      return xa_be_x64_emit_edge_copies_movs(wmovs, wbref, air_fn, ctx, _x_th_2);
    }();
    if (al_truthy(w_next_p)) {
      return st3;
    } else {
      return xa_be_x64_emit(al_list(int64_t{7}, wlbl), st3);
    }
  } else {
    return st2;
  }
}

/// Lower a fused compare/fcmp/ovf + `br` pair directly from RFLAGS without materializing a b1 boolean.
[[nodiscard]] AlVal xa_be_x64_lower_fused_br(auto bid, auto last_ins, auto term, auto next_bid, auto air_fn, auto ctx, auto st) {
  const auto lop0 = xa_air_inst_op(last_ins);
  const auto lop = al_if(al_is_str(lop0), [&]() { return lop0; }, [&]() { return al_str(lop0); });
  const auto largs = xa_air_inst_args(last_ins);
  const auto ldsts = xa_air_inst_dsts(last_ins);
  const auto targs = xa_air_term_args(term);
  const auto cname = xa_air_v_op_arg1(al_head(targs));
  const auto tbref = xa_be_x64_bref_subst(cname, int64_t{1}, al_nth(int64_t{1}, targs));
  const auto fbref = xa_be_x64_bref_subst(cname, int64_t{0}, al_nth(int64_t{2}, targs));
  const auto data_map = al_at_c<1>(ctx);
  const auto loc_map = al_at_c<2>(ctx);
  const auto vmap = al_at_c<3>(ctx);
  const auto fr = al_at_c<4>(ctx);
  const auto valtbl = xa_air_fn_valtbl(air_fn);
  if (al_truthy(xa_be_x64_cmp_op_p(lop))) {
    const auto cc0 = xa_be_x64_cmp_op_cc(lop);
    const auto cres = xa_be_x64_emit_cmp_flags_cc(
      cc0,
      nullptr,
      al_nth(int64_t{0}, largs),
      al_nth(int64_t{1}, largs),
      loc_map,
      vmap,
      fr,
      data_map,
      st
    );
    return xa_be_x64_emit_cc_br(
      al_head(cres),
      bid,
      tbref,
      fbref,
      next_bid,
      air_fn,
      ctx,
      al_tail(cres)
    );
  } else if (al_equal(lop, "l.fcmp")) {
    const auto fres = xa_be_x64_emit_fcmp_flags(largs, valtbl, loc_map, vmap, fr, data_map, st);
    const auto pred = al_head(fres);
    const auto st1 = al_tail(fres);
    if (al_equal(pred, "oeq") ||
      al_equal(pred, "eq") ||
      al_equal(pred, "une") ||
      al_equal(pred, "ne") ||
      al_equal(pred, "ord") ||
      al_equal(pred, "uno")) {
      return xa_be_x64_emit_fcmp2_br(pred, bid, tbref, fbref, next_bid, air_fn, ctx, st1);
    } else if (al_equal(pred, "ueq")) {
      return xa_be_x64_emit_cc_br("e", bid, tbref, fbref, next_bid, air_fn, ctx, st1);
    } else if (al_equal(pred, "one")) {
      return xa_be_x64_emit_cc_br("ne", bid, tbref, fbref, next_bid, air_fn, ctx, st1);
    } else if (al_equal(pred, "ult") || al_equal(pred, "ugt")) {
      return xa_be_x64_emit_cc_br("b", bid, tbref, fbref, next_bid, air_fn, ctx, st1);
    } else if (al_equal(pred, "ule") || al_equal(pred, "uge")) {
      return xa_be_x64_emit_cc_br("be", bid, tbref, fbref, next_bid, air_fn, ctx, st1);
    } else if (al_equal(pred, "ole") ||
      al_equal(pred, "le") ||
      al_equal(pred, "oge") ||
      al_equal(pred, "ge")) {
      return xa_be_x64_emit_cc_br("ae", bid, tbref, fbref, next_bid, air_fn, ctx, st1);
    } else {
      return xa_be_x64_emit_cc_br("a", bid, tbref, fbref, next_bid, air_fn, ctx, st1);
    }
  } else if (al_equal(lop, "l.cas")) {
    const auto has_ty = (al_is_pair(largs) && al_eq(xa_air_v_op_tag(al_head(largs)), al_sym("imm-type")));
    const auto rem = al_if(al_truthy(has_ty), [&]() { return al_tail(largs); }, [&]() { return largs; });
    const auto d0_xloc = xa_be_x64_vreg_loc(xa_air_v_dst_name(al_head(ldsts)), loc_map, vmap, fr);
    const auto st1 = xa_be_x64_emit_cas64_core(
      d0_xloc,
      al_nth(int64_t{0}, rem),
      al_nth(int64_t{1}, rem),
      al_nth(int64_t{2}, rem),
      al_nth(int64_t{3}, rem),
      loc_map,
      vmap,
      fr,
      data_map,
      st
    );
    return xa_be_x64_emit_cc_br("e", bid, tbref, fbref, next_bid, air_fn, ctx, st1);
  } else {
    const auto d0_xloc = xa_be_x64_vreg_loc(xa_air_v_dst_name(al_head(ldsts)), loc_map, vmap, fr);
    const auto rr_op = [&]() -> AlVal {
      if (al_equal(lop, "l.add.ovf") || al_equal(lop, "l.add.c")) {
        return int64_t{23};
      } else if (al_equal(lop, "l.sub.ovf") || al_equal(lop, "l.sub.c")) {
        return int64_t{24};
      } else {
        return int64_t{37};
      }
    }();
    const auto cc = ((al_equal(lop, "l.add.c") || al_equal(lop, "l.sub.c")) ? "b" : "o");
    const auto st1 = xa_be_x64_emit_alu_ovf_core(
      rr_op,
      cc,
      d0_xloc,
      nullptr,
      nullptr,
      al_nth(int64_t{0}, largs),
      al_nth(int64_t{1}, largs),
      loc_map,
      vmap,
      fr,
      data_map,
      st
    );
    return xa_be_x64_emit_cc_br(cc, bid, tbref, fbref, next_bid, air_fn, ctx, st1);
  }
}

/// Return true if any block in `blks` carries the `"handler"` attribute (local `xa-try` catch landing pad).
[[nodiscard]] AlVal xa_be_x64_fn_has_handler_p(auto blks, auto i, auto n) {
  if (i >= n) {
    return nullptr;
  } else if (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(xa_air_v_blk_at(blks, i)), "handler"))) {
    return true;
  } else {
    return xa_be_x64_fn_has_handler_p(blks, al_fx_add(i, int64_t{1}), n);
  }
}

/// Nil-fill counted GC spill slots `s .. lim - 1` inside a cold noreturn `(trap user ...)` block after staging
/// its `argv` so `xa-gcd-run` kills those slots locally instead of nil-filling them in the hot function prologue.
[[nodiscard]] AlVal xa_be_x64_emit_nil_gc_range(auto s, auto lim, auto st) {
  if (s >= lim) {
    return st;
  } else {
    return xa_be_x64_emit_nil_gc_range(
      al_fx_add(s, int64_t{1}),
      lim,
      xa_be_x64_emit(
        al_list(int64_t{142}, int64_t{5}, xa_be_x64_gc_slot_off(s), int64_t{7}),
        st
      )
    );
  }
}

/// Emit an x86-64 inline trap call, establishing an rbp frame first when frameless so backtraces include the leaf.
[[nodiscard]] AlVal xa_be_x64_emit_trap_call(auto lbl, auto fr, auto st) {
  const auto st1 = [&]() -> AlVal {
    if (al_truthy(xa_be_x64_fr_frameless_p(fr))) {
      return xa_be_x64_emit_seq(
        sexp(sexp(int64_t{18}, int64_t{5}), sexp(int64_t{1}, int64_t{5}, int64_t{4})),
        st
      );
    } else {
      return st;
    }
  }();
  return xa_be_x64_emit_seq(al_list(al_list(int64_t{9}, lbl), sexp(int64_t{75})), st1);
}

/// Emit a cold-path x86-64 trap call with a minimal rbp frame when frameless so backtraces preserve the trapping leaf.
[[nodiscard]] AlVal xa_be_x64_emit_trap_call_cold(auto lbl, auto fr, auto st) {
  const auto st1 = [&]() -> AlVal {
    if (al_truthy(xa_be_x64_fr_frameless_p(fr))) {
      return xa_be_x64_emit_cold(
        sexp(int64_t{1}, int64_t{5}, int64_t{4}),
        xa_be_x64_emit_cold(sexp(int64_t{18}, int64_t{5}), st)
      );
    } else {
      return st;
    }
  }();
  return xa_be_x64_emit_cold(
    sexp(int64_t{75}),
    xa_be_x64_emit_cold(al_list(int64_t{9}, lbl), st1)
  );
}

/// Map an AIR trap kind (type, bounds, div0, arity, overflow, cap, stack, fuel, oom, etc.) to its runtime trap symbol.
[[nodiscard]] AlVal xa_be_x64_trap_label(auto kind) {
  const auto xar_case_k = kind;
  if (al_equal(xar_case_k, "type")) {
    return "rt_err_type";
  } else if (al_equal(xar_case_k, "pair")) {
    return "rt_err_pair";
  } else if (al_equal(xar_case_k, "int")) {
    return "rt_err_not_num";
  } else if (al_equal(xar_case_k, "i64")) {
    return "rt_err_i64_val";
  } else if (al_equal(xar_case_k, "bounds")) {
    return "rt_prim_oob";
  } else if (al_equal(xar_case_k, "div0")) {
    return "rt_div_zero";
  } else if (al_equal(xar_case_k, "arity")) {
    return "rt_err_arity";
  } else if (al_equal(xar_case_k, "overflow")) {
    return "rt_err_i64raw_ovf";
  } else if (al_equal(xar_case_k, "cap")) {
    return "rt_sb_cap_err";
  } else if (al_equal(xar_case_k, "stack")) {
    return "rt_sb_stack_err";
  } else if (al_equal(xar_case_k, "fuel")) {
    return "rt_sandbox_fuel_err";
  } else if (al_equal(xar_case_k, "oom")) {
    return "rt_gc_oom";
  } else {
    return "rt_err_type";
  }
}

/// Lower all AIR block terminators (jump, br, switch, ret, tailcall/*, h.catch-ret with arena unwind, trap, unreachable).
[[nodiscard]] AlVal xa_be_x64_lower_term(auto bid, auto term, auto next_bid, auto air_fn, auto ctx, auto st) {
  if (al_is_null(term)) {
    return st;
  } else {
    const auto op0 = xa_air_term_op(term);
    const auto opstr = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
    const auto args = xa_air_term_args(term);
    const auto fn_lbl_map = al_at_c<0>(ctx);
    const auto data_map = al_at_c<1>(ctx);
    const auto loc_map = al_at_c<2>(ctx);
    const auto vmap = al_at_c<3>(ctx);
    const auto fr = al_at_c<4>(ctx);
    const auto ra_res = al_at_c<5>(ctx);
    const auto blk_lbl_map = al_at_c<6>(ctx);
    const auto bmap = al_at_c<7>(ctx);
    const auto valtbl = xa_air_fn_valtbl(air_fn);
    const auto pcs = xa_air_ra_res_parcopies(ra_res);
    if (al_equal(opstr, "jump")) {
      return xa_be_x64_emit_jump_to_bref(bid, al_head(args), next_bid, air_fn, ctx, st);
    } else if (al_equal(opstr, "br")) {
      const auto op_c = al_nth(int64_t{0}, args);
      const auto tbref = al_nth(int64_t{1}, args);
      const auto fbref = al_nth(int64_t{2}, args);
      const auto cg = al_if(al_eq(xa_air_v_op_tag(op_c), al_sym("var")), [&]() { return xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_c), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
      const auto st_tst = [&]() -> AlVal {
        if (cg >= int64_t{0}) {
          return xa_be_x64_emit(al_list(int64_t{28}, cg, cg), st);
        } else {
          [[maybe_unused]] const auto _x_th_1 = st;
          [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_gpr(op_c, int64_t{11}, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
          return xa_be_x64_emit(al_list(int64_t{28}, int64_t{11}, int64_t{11}), _x_th_2);
        }
      }();
      return xa_be_x64_emit_cc_br("ne", bid, tbref, fbref, next_bid, air_fn, ctx, st_tst);
    } else if (al_equal(opstr, "switch")) {
      const auto jinfo = xa_be_x64_switch_jtbl_info_fn(air_fn, args, valtbl);
      if (!al_is_null(jinfo)) {
        return xa_be_x64_emit_switch_jtbl(bid, jinfo, next_bid, air_fn, ctx, st);
      } else {
        const auto op_scrut = al_head(args);
        const auto sty = xa_air_v_op_type(op_scrut, valtbl);
        const auto scrut_val_p = xa_air_v_type_is_p(sty, "val");
        const auto rev_rest = al_reverse(al_tail(args));
        const auto def_bref = al_head(rev_rest);
        const auto arms = al_reverse(al_tail(rev_rest));
        return xa_be_x64_emit_switch_arms(
          bid,
          op_scrut,
          scrut_val_p,
          arms,
          def_bref,
          next_bid,
          air_fn,
          ctx,
          st
        );
      }
    } else if (al_equal(opstr, "ret")) {
      return xa_be_x64_emit_ret(args, air_fn, ctx, st);
    } else if (al_equal(opstr, "tailcall") || al_equal(opstr, "tailcall.u")) {
      const auto cname = xa_air_v_callee_name(args);
      const auto flbl = xa_be_x64_fn_lbl(cname, fn_lbl_map);
      const auto tg = xa_be_x64_retguard_code(xa_air_term_attrs(term));
      const auto td = al_if((al_len(ctx) > int64_t{13}), [&]() { return al_at_c<13>(ctx); }, [&]() { return nullptr; });
      const auto st0 = [&]() -> AlVal {
        if (!al_is_null(xa_air_int_abi_attr(term))) {
          return xa_be_x64_emit_abi_args_setup(
            term,
            al_tail(args),
            nullptr,
            valtbl,
            loc_map,
            vmap,
            fr,
            data_map,
            td,
            true,
            st
          );
        } else {
          return xa_be_x64_emit_fixed_args_setup(
            al_tail(args),
            nullptr,
            valtbl,
            loc_map,
            vmap,
            fr,
            data_map,
            st
          );
        }
      }();
      const auto st1 = [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = st0;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit_prof_exit(fr, _x_th_1);
        return xa_be_x64_emit_epilogue(fr, _x_th_2);
      }();
      if (al_is_null(tg)) {
        return xa_be_x64_emit(al_list(int64_t{7}, flbl), st1);
      } else {
        [[maybe_unused]] const auto _x_th_1 = st1;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{15}, int64_t{11}, flbl), _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{4}, int64_t{0}, tg), _x_th_2);
        return xa_be_x64_emit(al_list(int64_t{7}, "rt_tail_guard"), _x_th_3);
      }
    } else if (al_equal(opstr, "tailcall.clo")) {
      return xa_be_x64_emit_tailcall_clo(args, xa_air_term_attrs(term), air_fn, ctx, st);
    } else if (al_equal(opstr, "tailcall.rt")) {
      return xa_be_x64_lower_term_tailcall_rt(args, term, valtbl, loc_map, vmap, fr, data_map, st);
    } else if (al_equal(opstr, "h.catch-ret")) {
      return xa_be_x64_lower_term_catch_ret(args, loc_map, vmap, fr, data_map, st);
    } else if (al_equal(opstr, "trap")) {
      return xa_be_x64_lower_term_trap(args, air_fn, loc_map, vmap, fr, data_map, st);
    } else if (al_equal(opstr, "unreachable")) {
      return xa_be_x64_emit_trap_call("rt_err_type", fr, st);
    } else {
      throw std::runtime_error(al_str(al_cat("Unknown AIR terminator: ", opstr)));
    }
  }
}

/// Lower a `tailcall.rt` terminator (variadic RT ABI via (argc, argv_ptr) or SysV fixed-arg ABI).
[[nodiscard]] AlVal xa_be_x64_lower_term_tailcall_rt(auto args, auto term, auto valtbl, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto rt_name = xa_air_v_callee_name(args);
  const auto cargs = al_tail(args);
  const auto var_p = xa_be_x64_rt_variadic_p(rt_name);
  const auto tg = xa_be_x64_retguard_code(xa_air_term_attrs(term));
  if (al_truthy(var_p)) {
    const auto argc = xa_list_len(cargs);
    const auto st1 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_stage_argv_loop(cargs, int64_t{0}, argc, fr, loc_map, vmap, data_map, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{4}, int64_t{7}, argc), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(
        al_if((argc == int64_t{0}), [&]() { return al_list(int64_t{4}, int64_t{6}, int64_t{0}); }, [&]() { return al_list(int64_t{14}, int64_t{6}, int64_t{5}, xa_be_x64_stage_argv_off(fr, argc)); }),
        _x_th_3
      );
      [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{150}, int64_t{224}, int64_t{0}), _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = xa_be_x64_emit(al_list(int64_t{9}, rt_name), _x_th_5);
      return xa_be_x64_scrub_stage_slots(argc, fr, _x_th_6);
    }();
    if (al_is_null(tg)) {
      return xa_be_x64_emit_mv_fwd_epilogue(fr, st1);
    } else {
      [[maybe_unused]] const auto _x_th_1 = st1;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{4}, int64_t{11}, tg), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{9}, "rt_tail_guard_chk"), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit_prof_exit(fr, _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit_epilogue(fr, _x_th_4);
      return xa_be_x64_emit(al_list(int64_t{21}), _x_th_5);
    }
  } else {
    const auto st1 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit_fixed_args_setup(
        cargs,
        nullptr,
        valtbl,
        loc_map,
        vmap,
        fr,
        data_map,
        _x_th_1
      );
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit_prof_exit(fr, _x_th_2);
      return xa_be_x64_emit_epilogue(fr, _x_th_3);
    }();
    if (al_is_null(tg)) {
      return xa_be_x64_emit(al_list(int64_t{7}, rt_name), st1);
    } else {
      [[maybe_unused]] const auto _x_th_1 = st1;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{15}, int64_t{11}, rt_name), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{4}, int64_t{0}, tg), _x_th_2);
      return xa_be_x64_emit(al_list(int64_t{7}, "rt_tail_guard"), _x_th_3);
    }
  }
}

/// Emit a list of x86-64 IR instructions sequentially into codegen state `st`.
// local
[[nodiscard]] AlVal xa_be_x64_emit_seq(auto xs, auto st) {
  if (al_is_null(xs)) {
    return st;
  } else {
    return xa_be_x64_emit_seq(al_tail(xs), xa_be_x64_emit(al_head(xs), st));
  }
}

/// Lower an `h.catch-ret` terminator unwinding active arenas and returning 0/1/N values to the handler.
[[nodiscard]] AlVal xa_be_x64_lower_term_catch_ret(auto args, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto m = xa_list_len(args);
  if (m == int64_t{0}) {
    return xa_be_x64_emit_seq(
      sexp(
        sexp(int64_t{150}, int64_t{224}, int64_t{0}),
        sexp(int64_t{4}, int64_t{7}, int64_t{7}),
        sexp(int64_t{7}, "rt_unwind_return")
      ),
      st
    );
  } else if (m == int64_t{1}) {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{150}, int64_t{224}, int64_t{0}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_load_op_gpr(
      al_head(args),
      int64_t{7},
      loc_map,
      vmap,
      fr,
      true,
      data_map,
      _x_th_2
    );
    return xa_be_x64_emit(al_list(int64_t{7}, "rt_unwind_return"), _x_th_3);
  } else {
    const auto lnoa_r = xa_be_x64_new_lbl(".Lcrna_", st);
    const auto lnoa = al_head(lnoa_r);
    const auto st1 = xa_be_x64_store_mv_extra(
      args,
      int64_t{0},
      true,
      loc_map,
      vmap,
      fr,
      data_map,
      al_tail(lnoa_r)
    );
    const auto mv_pairs = xa_be_x64_mv_reg_pairs_typed(
      args,
      sexp("rdi", "rdx", "rcx", "r8"),
      true,
      loc_map,
      vmap,
      nullptr,
      nullptr
    );
    const auto movs = al_if(al_is_null(al_head(mv_pairs)), [&]() { return nullptr; }, [&]() { return xa_air_ra_resolve_parcopy(al_head(mv_pairs), "r11"); });
    [[maybe_unused]] const auto _x_th_1 = [&]() -> AlVal {
      if (al_is_pair(movs) && al_eq(al_head(movs), al_sym("err"))) {
        throw std::runtime_error(al_str(al_cat("catch-ret parcopy err: ", al_nth(int64_t{1}, movs))));
      } else {
        return xa_be_x64_emit_parcopy_movs(movs, fr, st1);
      }
    }();
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_imm_typed_args(al_tail(mv_pairs), loc_map, vmap, fr, data_map, _x_th_1);
    return xa_be_x64_emit_seq(
      al_list(
        sexp(int64_t{70}, int64_t{9}, int64_t{208}),
        sexp(int64_t{10}, int64_t{9}, int64_t{0}),
        sexp(int64_t{5}, "e", "rt_unwind_return"),
        sexp(int64_t{70}, int64_t{0}, int64_t{65496}),
        sexp(int64_t{10}, int64_t{0}, int64_t{0}),
        al_list(int64_t{5}, "e", lnoa),
        sexp(int64_t{18}, int64_t{7}),
        sexp(int64_t{18}, int64_t{2}),
        sexp(int64_t{18}, int64_t{1}),
        sexp(int64_t{18}, int64_t{8}),
        sexp(int64_t{18}, int64_t{9}),
        sexp(int64_t{1}, int64_t{10}, int64_t{4}),
        sexp(int64_t{31}, int64_t{4}, int64_t{-16}),
        sexp(int64_t{18}, int64_t{10}),
        sexp(int64_t{12}, int64_t{4}, int64_t{8}),
        sexp(int64_t{2}, int64_t{7}, int64_t{9}, int64_t{8}),
        sexp(int64_t{1}, int64_t{6}, int64_t{9}),
        sexp(int64_t{9}, "rt_arena_unwind_to"),
        sexp(int64_t{11}, int64_t{4}, int64_t{8}),
        sexp(int64_t{19}, int64_t{10}),
        sexp(int64_t{1}, int64_t{4}, int64_t{10}),
        sexp(int64_t{19}, int64_t{9}),
        sexp(int64_t{19}, int64_t{8}),
        sexp(int64_t{19}, int64_t{1}),
        sexp(int64_t{19}, int64_t{2}),
        sexp(int64_t{19}, int64_t{7}),
        al_list(int64_t{0}, lnoa),
        al_list(int64_t{4}, int64_t{11}, m),
        sexp(int64_t{71}, int64_t{216}, int64_t{11}),
        sexp(int64_t{2}, int64_t{10}, int64_t{9}, int64_t{16}),
        sexp(int64_t{71}, int64_t{224}, int64_t{10}),
        sexp(int64_t{2}, int64_t{10}, int64_t{9}, int64_t{0}),
        sexp(int64_t{71}, int64_t{208}, int64_t{10}),
        sexp(int64_t{2}, int64_t{5}, int64_t{9}, int64_t{8}),
        sexp(int64_t{2}, int64_t{4}, int64_t{9}, int64_t{16}),
        sexp(int64_t{2}, int64_t{11}, int64_t{9}, int64_t{24}),
        sexp(int64_t{1}, int64_t{0}, int64_t{7}),
        sexp(int64_t{60}, int64_t{11})
      ),
      _x_th_2
    );
  }
}

/// Lower a `trap` terminator (user `error` w/ argv, typed `i64`-guard trap w/ bad value, or unary rt_err_* trap).
[[nodiscard]] AlVal xa_be_x64_lower_term_trap(auto args, auto air_fn, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto kind = al_str(xa_air_v_op_arg1(al_head(args)));
  if (al_equal(kind, "leaf_bail")) {
    return xa_be_x64_leaf_bail_lower(data_map, st);
  } else if (al_equal(kind, "user")) {
    const auto targs = al_tail(args);
    const auto argc = xa_list_len(targs);
    const auto st1 = xa_be_x64_stage_argv_loop(targs, int64_t{0}, argc, fr, loc_map, vmap, data_map, st);
    const auto st2 = [&]() -> AlVal {
      if ((argc > int64_t{0}) &&
        al_truthy(xa_be_x64_fr_counted_p(fr)) &&
        al_truthy(xa_cmod_o2_p(al_nth(int64_t{2}, st1))) &&
        (xa_be_x64_fr_n_tot(fr) <= int64_t{50}) &&
        al_truthy([&]() -> AlVal {
          const auto fblks = xa_air_fn_blocks(air_fn);
          return (!(al_truthy(xa_be_x64_fn_has_handler_p(fblks, int64_t{0}, xa_air_v_nblks(fblks)))));
        }())) {
        return xa_be_x64_emit_nil_gc_range(
          xa_list_len(xa_be_x64_fr_saved_roots(fr)),
          xa_be_x64_fr_stage_start(fr),
          st1
        );
      } else {
        return st1;
      }
    }();
    [[maybe_unused]] const auto _x_th_1 = st2;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{4}, int64_t{7}, argc), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(
      al_if((argc == int64_t{0}), [&]() { return al_list(int64_t{4}, int64_t{6}, int64_t{0}); }, [&]() { return al_list(int64_t{14}, int64_t{6}, int64_t{5}, xa_be_x64_stage_argv_off(fr, argc)); }),
      _x_th_2
    );
    return xa_be_x64_emit_trap_call("rt_b_error", fr, _x_th_3);
  } else if (al_equal(kind, "i64") && al_is_pair(al_tail(args))) {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_gpr(
      al_nth(int64_t{1}, args),
      int64_t{7},
      loc_map,
      vmap,
      fr,
      nullptr,
      data_map,
      _x_th_1
    );
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{1}, int64_t{6}, int64_t{7}), _x_th_2);
    return xa_be_x64_emit_trap_call(xa_be_x64_trap_label(kind), fr, _x_th_3);
  } else {
    return xa_be_x64_emit_trap_call(xa_be_x64_trap_label(kind), fr, st);
  }
}

/// Gather RA locations, resolved x64 operands, and liveness flags for a catch handler block's parameters.
[[nodiscard]] AlVal xa_be_x64_collect_handler_params(auto params, auto loc_map, auto vmap, auto fr, auto ra_acc, auto xl_acc, auto live_acc) {
  if (al_is_null(params)) {
    return al_list(al_reverse(ra_acc), al_reverse(xl_acc), al_reverse(live_acc));
  } else {
    const auto pname = xa_air_v_param_name(al_head(params));
    const auto vid = xa_air_ra_vmap_get(vmap, pname);
    const auto live_p = xa_be_x64_live_vid_p(xa_be_x64_fr_live_m(fr), vid);
    const auto raloc = al_get(loc_map, vid);
    const auto xloc = xa_be_x64_resolve_loc(raloc, fr);
    return xa_be_x64_collect_handler_params(
      al_tail(params),
      loc_map,
      vmap,
      fr,
      al_cons(raloc, ra_acc),
      al_cons(xloc, xl_acc),
      al_cons(live_p, live_acc)
    );
  }
}

/// Emit catch-handler landing-pad prologue: restore callee-saved roots, scrub non-payload caller-saved regs
/// (TC catch pointers and dead thrower regs), and receive caught payloads while clearing the MV marker.
[[nodiscard]] AlVal xa_be_x64_emit_handler_entry(auto blk, auto ctx, auto st) {
  const auto fr = al_at_c<4>(ctx);
  const auto loc_map = al_at_c<2>(ctx);
  const auto vmap = al_at_c<3>(ctx);
  const auto params = xa_air_blk_params(blk);
  const auto np = xa_list_len(params);
  const auto st0 = xa_be_x64_restore_roots_counted(xa_be_x64_fr_saved_roots(fr), int64_t{0}, st);
  const auto st1 = xa_be_x64_emit_seq(
    sexp(
      sexp(int64_t{163}, int64_t{6}, int64_t{6}),
      sexp(int64_t{163}, int64_t{7}, int64_t{7}),
      sexp(int64_t{163}, int64_t{9}, int64_t{9}),
      sexp(int64_t{163}, int64_t{10}, int64_t{10})
    ),
    st0
  );
  if (np == int64_t{0}) {
    return xa_be_x64_emit_seq(
      sexp(
        sexp(int64_t{163}, int64_t{1}, int64_t{1}),
        sexp(int64_t{163}, int64_t{2}, int64_t{2}),
        sexp(int64_t{163}, int64_t{8}, int64_t{8}),
        sexp(int64_t{150}, int64_t{224}, int64_t{0})
      ),
      st1
    );
  } else if (np == int64_t{1}) {
    const auto p0 = al_head(params);
    const auto pname = xa_air_v_param_name(p0);
    const auto live0 = xa_be_x64_vname_live_p(pname, vmap, xa_be_x64_fr_live_m(fr));
    const auto st1b = xa_be_x64_emit_seq(
      sexp(
        sexp(int64_t{163}, int64_t{1}, int64_t{1}),
        sexp(int64_t{163}, int64_t{2}, int64_t{2}),
        sexp(int64_t{163}, int64_t{8}, int64_t{8})
      ),
      st1
    );
    const auto st2 = al_if(al_truthy(live0), [&]() { return xa_be_x64_store_gpr(xa_be_x64_vreg_loc(pname, loc_map, vmap, fr), int64_t{0}, st1b); }, [&]() { return st1b; });
    return xa_be_x64_emit(al_list(int64_t{150}, int64_t{224}, int64_t{0}), st2);
  } else {
    const auto hp = xa_be_x64_collect_handler_params(params, loc_map, vmap, fr, nullptr, nullptr, nullptr);
    const auto st2 = xa_be_x64_emit_mv_gpr_recv_core(
      al_nth(int64_t{0}, hp),
      al_nth(int64_t{1}, hp),
      al_nth(int64_t{2}, hp),
      fr,
      nullptr,
      st1
    );
    return xa_be_x64_scrub_unused_mv_regs(
      al_nth(int64_t{1}, hp),
      al_nth(int64_t{2}, hp),
      int64_t{0},
      st2
    );
  }
}

/// Classify a narrow l.load*/l.loadx plus the single-use l.zext/l.sext of its result as one fused load: 'zext (emit
/// the zero-extending load) or 'sext (the plain movsx/movsxd load already sign-extends to 64 bits), else nil.
[[nodiscard]] AlVal xa_be_x64_fusible_load_ext_kind(auto ins0, auto ins1, auto use_cnt_m) {
  const auto op1_raw = xa_air_inst_op(ins1);
  const auto op1 = al_if(al_is_str(op1_raw), [&]() { return op1_raw; }, [&]() { return al_str(op1_raw); });
  const auto ek = [&]() -> AlVal {
    if (al_equal(op1, "l.zext")) {
      return al_sym("zext");
    } else if (al_equal(op1, "l.sext")) {
      return al_sym("sext");
    } else {
      return nullptr;
    }
  }();
  if (al_is_null(ek)) {
    return nullptr;
  } else {
    const auto op0_raw = xa_air_inst_op(ins0);
    const auto op0 = al_if(al_is_str(op0_raw), [&]() { return op0_raw; }, [&]() { return al_str(op0_raw); });
    if (!(al_equal(op0, "l.load") ||
      al_equal(op0, "l.load.imm") ||
      al_equal(op0, "l.load.vol") ||
      al_equal(op0, "l.load.acq") ||
      al_equal(op0, "l.load.sc") ||
      al_equal(op0, "l.loadx"))) {
      return nullptr;
    } else {
      const auto d0s = xa_air_inst_dsts(ins0);
      const auto d1s = xa_air_inst_dsts(ins1);
      if (!(al_is_pair(d0s) && al_is_null(al_tail(d0s)) && al_is_pair(d1s) && al_is_null(al_tail(d1s)))) {
        return nullptr;
      } else {
        const auto ld0 = al_head(d0s);
        const auto vname = xa_air_v_dst_name(ld0);
        const auto dty0 = al_str(xa_air_v_dst_type(ld0));
        const auto args0 = xa_air_inst_args(ins0);
        const auto has_ty0 = (al_is_pair(args0) && al_eq(xa_air_v_op_tag(al_head(args0)), al_sym("imm-type")));
        const auto mty0 = al_if(al_truthy(has_ty0), [&]() { return al_str(xa_air_v_op_arg1(al_head(args0))); }, [&]() { return dty0; });
        const auto args1 = xa_air_inst_args(ins1);
        const auto has_ty1 = (al_is_pair(args1) && al_eq(xa_air_v_op_tag(al_head(args1)), al_sym("imm-type")));
        const auto src1 = al_if(al_truthy(has_ty1), [&]() { return al_nth(int64_t{1}, args1); }, [&]() { return al_head(args1); });
        const auto dty1 = al_str(xa_air_v_dst_type(al_head(d1s)));
        if (al_equal(xa_be_x64_use_cnt(use_cnt_m, vname), int64_t{1}) &&
          al_eq(xa_air_v_op_tag(src1), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(src1), vname) &&
          al_truthy([&]() -> AlVal {
            if (al_eq(ek, al_sym("zext"))) {
              return ((al_equal(mty0, "i8") &&
                  al_equal(dty0, "i8") &&
                  (al_equal(dty1, "i64") || al_equal(dty1, "i32"))) ||
                (al_equal(mty0, "i16") &&
                  al_equal(dty0, "i16") &&
                  (al_equal(dty1, "i64") || al_equal(dty1, "i32"))) ||
                (al_equal(mty0, "i32") && al_equal(dty0, "i32") && al_equal(dty1, "i64")));
            } else {
              return (al_equal(mty0, dty0) &&
                al_equal(dty1, "i64") &&
                (al_equal(mty0, "i8") || al_equal(mty0, "i16") || al_equal(mty0, "i32")));
            }
          }())) {
          return ek;
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Fuse a single-use integer comparison immediately feeding `l.select` into direct `cmp` + `cmovcc`,
/// avoiding `setcc` + `movzx` + `test` materialization while respecting operand aliasing and flag safety.
[[nodiscard]] AlVal xa_be_x64_try_cmp_select(auto ins0, auto ins1, auto ctx, auto st) {
  const auto op1_raw = xa_air_inst_op(ins1);
  const auto op1 = al_if(al_is_str(op1_raw), [&]() { return op1_raw; }, [&]() { return al_str(op1_raw); });
  if (!(al_equal(op1, "l.select"))) {
    return nullptr;
  } else {
    const auto op0_raw = xa_air_inst_op(ins0);
    const auto op0 = al_if(al_is_str(op0_raw), [&]() { return op0_raw; }, [&]() { return al_str(op0_raw); });
    if (!al_truthy(xa_be_x64_cmp_op_p(op0))) {
      return nullptr;
    } else {
      const auto d0s = xa_air_inst_dsts(ins0);
      const auto d1s = xa_air_inst_dsts(ins1);
      const auto a1s = xa_air_inst_args(ins1);
      if (!(al_is_pair(d0s) &&
        al_is_null(al_tail(d0s)) &&
        al_is_pair(d1s) &&
        al_is_null(al_tail(d1s)) &&
        al_is_pair(a1s) &&
        al_eq(xa_air_v_op_tag(al_head(a1s)), al_sym("var")))) {
        return nullptr;
      } else {
        const auto cname = xa_air_v_dst_name(al_head(d0s));
        if (!(al_equal(xa_air_v_op_arg1(al_head(a1s)), cname) &&
          al_equal(xa_be_x64_use_cnt(al_at_c<8>(ctx), cname), int64_t{1}))) {
          return nullptr;
        } else {
          const auto data_map = al_at_c<1>(ctx);
          const auto loc_map = al_at_c<2>(ctx);
          const auto vmap = al_at_c<3>(ctx);
          const auto fr = al_at_c<4>(ctx);
          const auto dst_xloc = xa_be_x64_vreg_loc(xa_air_v_dst_name(al_head(d1s)), loc_map, vmap, fr);
          const auto dg = xa_be_x64_op_gpr_id(dst_xloc);
          const auto op_t = al_nth(int64_t{1}, a1s);
          const auto op_f = al_nth(int64_t{2}, a1s);
          if (!((dg >= int64_t{0}) &&
            al_truthy(xa_be_x64_sel_arm_ok_p(op_t, loc_map, vmap, fr)) &&
            al_truthy(xa_be_x64_sel_arm_ok_p(op_f, loc_map, vmap, fr)))) {
            return nullptr;
          } else {
            const auto a0s = xa_air_inst_args(ins0);
            const auto op_a = al_nth(int64_t{0}, a0s);
            const auto op_b = al_nth(int64_t{1}, a0s);
            const auto ag = xa_be_x64_sel_op_gpr(op_a, loc_map, vmap, fr);
            const auto bg = xa_be_x64_sel_op_gpr(op_b, loc_map, vmap, fr);
            const auto tg = xa_be_x64_sel_op_gpr(op_t, loc_map, vmap, fr);
            const auto fg = xa_be_x64_sel_op_gpr(op_f, loc_map, vmap, fr);
            const auto safe_t = al_or((tg >= int64_t{0}), [&]() -> AlVal { return xa_be_x64_const_flags_safe_p(op_t); });
            const auto safe_f = al_or((fg >= int64_t{0}), [&]() -> AlVal { return xa_be_x64_const_flags_safe_p(op_f); });
            const auto cc0 = xa_be_x64_cmp_op_cc(op0);
            const auto dg_free = ((!(dg == ag)) && (!(dg == bg)));
            if ((dg == tg) && (dg == fg)) {
              return st;
            } else if ((dg == tg) && al_truthy(safe_f)) {
              const auto cres = xa_be_x64_emit_cmp_flags_cc(
                cc0,
                al_list(dg),
                op_a,
                op_b,
                loc_map,
                vmap,
                fr,
                data_map,
                st
              );
              const auto inv = xa_be_x64_invert_cc(al_head(cres));
              const auto s1 = al_if((fg >= int64_t{0}), [&]() { return al_tail(cres); }, [&]() { return xa_be_x64_load_const_reg(op_f, int64_t{11}, nullptr, data_map, al_tail(cres)); });
              return xa_be_x64_emit(
                al_list(
                  int64_t{76},
                  inv,
                  dg,
                  al_if((fg >= int64_t{0}), [&]() { return fg; }, [&]() { return int64_t{11}; })
                ),
                s1
              );
            } else if ((dg == fg) && al_truthy(safe_t)) {
              const auto cres = xa_be_x64_emit_cmp_flags_cc(
                cc0,
                al_list(dg),
                op_a,
                op_b,
                loc_map,
                vmap,
                fr,
                data_map,
                st
              );
              const auto eff = al_head(cres);
              const auto s1 = al_if((tg >= int64_t{0}), [&]() { return al_tail(cres); }, [&]() { return xa_be_x64_load_const_reg(op_t, int64_t{11}, nullptr, data_map, al_tail(cres)); });
              return xa_be_x64_emit(
                al_list(
                  int64_t{76},
                  eff,
                  dg,
                  al_if((tg >= int64_t{0}), [&]() { return tg; }, [&]() { return int64_t{11}; })
                ),
                s1
              );
            } else if (al_truthy(dg_free) && al_truthy(safe_t)) {
              const auto s0 = xa_be_x64_emit_sel_load_gpr(op_f, dg, fg, data_map, st);
              const auto forb = al_if((tg >= int64_t{0}), [&]() { return al_list(dg, tg); }, [&]() { return al_list(dg); });
              const auto cres = xa_be_x64_emit_cmp_flags_cc(cc0, forb, op_a, op_b, loc_map, vmap, fr, data_map, s0);
              const auto eff = al_head(cres);
              const auto s1 = al_if((tg >= int64_t{0}), [&]() { return al_tail(cres); }, [&]() { return xa_be_x64_load_const_reg(op_t, int64_t{11}, nullptr, data_map, al_tail(cres)); });
              return xa_be_x64_emit(
                al_list(
                  int64_t{76},
                  eff,
                  dg,
                  al_if((tg >= int64_t{0}), [&]() { return tg; }, [&]() { return int64_t{11}; })
                ),
                s1
              );
            } else if (al_truthy(dg_free) && al_truthy(safe_f)) {
              const auto s0 = xa_be_x64_emit_sel_load_gpr(op_t, dg, tg, data_map, st);
              const auto forb = al_if((fg >= int64_t{0}), [&]() { return al_list(dg, fg); }, [&]() { return al_list(dg); });
              const auto cres = xa_be_x64_emit_cmp_flags_cc(cc0, forb, op_a, op_b, loc_map, vmap, fr, data_map, s0);
              const auto inv = xa_be_x64_invert_cc(al_head(cres));
              const auto s1 = al_if((fg >= int64_t{0}), [&]() { return al_tail(cres); }, [&]() { return xa_be_x64_load_const_reg(op_f, int64_t{11}, nullptr, data_map, al_tail(cres)); });
              return xa_be_x64_emit(
                al_list(
                  int64_t{76},
                  inv,
                  dg,
                  al_if((fg >= int64_t{0}), [&]() { return fg; }, [&]() { return int64_t{11}; })
                ),
                s1
              );
            } else if (al_truthy(safe_t) && al_truthy(safe_f)) {
              const auto cres = xa_be_x64_emit_cmp_flags_cc(cc0, nullptr, op_a, op_b, loc_map, vmap, fr, data_map, st);
              const auto eff = al_head(cres);
              const auto s1 = xa_be_x64_emit_sel_load_gpr(op_f, dg, fg, data_map, al_tail(cres));
              const auto s2 = al_if((tg >= int64_t{0}), [&]() { return s1; }, [&]() { return xa_be_x64_load_const_reg(op_t, int64_t{11}, nullptr, data_map, s1); });
              return xa_be_x64_emit(
                al_list(
                  int64_t{76},
                  eff,
                  dg,
                  al_if((tg >= int64_t{0}), [&]() { return tg; }, [&]() { return int64_t{11}; })
                ),
                s2
              );
            } else {
              return nullptr;
            }
          }
        }
      }
    }
  }
}

/// Fuse `(l.shl idx k)` (k in 1..3) + `(l.add|l.ptr.add base s)` [+ `(l.load|l.store p disp)` [+ `l.zext`]]
/// into a single SIB `lea-sib` or indexed SIB load/store, and `(l.add|l.ptr.add base idx)` + i8 load/store into SIB.
/// Returns `(cons consumed-count new-st)` on match, else nil.
// local
[[nodiscard]] AlVal xa_be_x64_try_shl_add_mem(auto insts, auto i, auto n, auto air_fn, auto ctx, auto st, auto ins0, auto shl_p) {
  const auto d0s = xa_air_inst_dsts(ins0);
  const auto use_cnt_m = al_at_c<8>(ctx);
  const auto data_map = al_at_c<1>(ctx);
  const auto loc_map = al_at_c<2>(ctx);
  const auto vmap = al_at_c<3>(ctx);
  const auto fr = al_at_c<4>(ctx);
  if (al_truthy(shl_p) &&
    al_is_pair(d0s) &&
    al_is_null(al_tail(d0s)) &&
    al_truthy(xa_be_x64_w64_p(al_str(xa_air_v_dst_type(al_head(d0s)))))) {
    const auto sname = xa_air_v_dst_name(al_head(d0s));
    const auto a0s = xa_air_inst_args(ins0);
    const auto op_idx = al_nth(int64_t{0}, a0s);
    const auto op_k = al_nth(int64_t{1}, a0s);
    const auto k = al_if(al_eq(xa_air_v_op_tag(op_k), al_sym("imm-i")), [&]() { return xa_air_v_op_arg1(op_k); }, [&]() { return int64_t{-1}; });
    const auto ig = xa_be_x64_sel_op_gpr(op_idx, loc_map, vmap, fr);
    if (!(al_is_int(k) &&
      (k >= int64_t{1}) &&
      (k <= int64_t{3}) &&
      (ig >= int64_t{0}) &&
      (!((ig & int64_t{7}) == int64_t{4})) &&
      al_equal(xa_be_x64_use_cnt(use_cnt_m, sname), int64_t{1}))) {
      return nullptr;
    } else {
      const auto ins1 = xa_air_v_inst_at(insts, al_fx_add(i, int64_t{1}));
      const auto op1_raw = xa_air_inst_op(ins1);
      const auto op1 = al_if(al_is_str(op1_raw), [&]() { return op1_raw; }, [&]() { return al_str(op1_raw); });
      const auto d1s = xa_air_inst_dsts(ins1);
      if (!((al_equal(op1, "l.add") || al_equal(op1, "l.ptr.add")) &&
        al_is_pair(d1s) &&
        al_is_null(al_tail(d1s)) &&
        al_truthy(xa_be_x64_w64_p(al_str(xa_air_v_dst_type(al_head(d1s))))))) {
        return nullptr;
      } else {
        const auto a1s = xa_air_inst_args(ins1);
        const auto x0 = al_nth(int64_t{0}, a1s);
        const auto x1 = al_nth(int64_t{1}, a1s);
        const auto op_base = [&]() -> AlVal {
          if (al_eq(xa_air_v_op_tag(x1), al_sym("var")) && al_equal(xa_air_v_op_arg1(x1), sname)) {
            return x0;
          } else if (al_eq(xa_air_v_op_tag(x0), al_sym("var")) && al_equal(xa_air_v_op_arg1(x0), sname)) {
            return x1;
          } else {
            return nullptr;
          }
        }();
        const auto bg = al_if(al_is_null(op_base), [&]() { return int64_t{-1}; }, [&]() { return xa_be_x64_sel_op_gpr(op_base, loc_map, vmap, fr); });
        const auto pname = xa_air_v_dst_name(al_head(d1s));
        if (bg < int64_t{0}) {
          return nullptr;
        } else {
          const auto mem3 = [&]() -> AlVal {
            if ((al_fx_add(i, int64_t{2}) < n) &&
              al_equal(xa_be_x64_use_cnt(use_cnt_m, pname), int64_t{1}) &&
              al_truthy(xa_be_x64_sib_regs_ok_p(bg, ig)) &&
              ((k == int64_t{3}) || (k == int64_t{2}))) {
              return xa_be_x64_try_sib_mem_tail(
                insts,
                al_fx_add(i, int64_t{2}),
                n,
                pname,
                bg,
                ig,
                k,
                air_fn,
                ctx,
                st
              );
            } else {
              return nullptr;
            }
          }();
          if (!al_is_null(mem3)) {
            return al_cons(al_fx_add(int64_t{2}, al_head(mem3)), al_tail(mem3));
          } else {
            const auto p_xloc = xa_be_x64_vreg_loc(pname, loc_map, vmap, fr);
            const auto dg = xa_be_x64_op_gpr_id(p_xloc);
            const auto rd = al_if((dg >= int64_t{0}), [&]() { return dg; }, [&]() { return int64_t{11}; });
            return al_cons(int64_t{2}, [&]() -> AlVal {
              [[maybe_unused]] const auto _x_th_1 = st;
              [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{148}, rd, bg, ig, k, int64_t{0}), _x_th_1);
              return xa_be_x64_store_gpr(p_xloc, rd, _x_th_2);
            }());
          }
        }
      }
    }
  } else if ((!al_truthy(shl_p)) &&
    al_is_pair(d0s) &&
    al_is_null(al_tail(d0s)) &&
    al_truthy(xa_be_x64_w64_p(al_str(xa_air_v_dst_type(al_head(d0s)))))) {
    const auto pname = xa_air_v_dst_name(al_head(d0s));
    const auto a0s = xa_air_inst_args(ins0);
    const auto g0 = xa_be_x64_sel_op_gpr(al_nth(int64_t{0}, a0s), loc_map, vmap, fr);
    const auto g1 = xa_be_x64_sel_op_gpr(al_nth(int64_t{1}, a0s), loc_map, vmap, fr);
    if (!(al_equal(xa_be_x64_use_cnt(use_cnt_m, pname), int64_t{1}) &&
      (al_truthy(xa_be_x64_sib_regs_ok_p(g0, g1)) || al_truthy(xa_be_x64_sib_regs_ok_p(g1, g0))))) {
      return nullptr;
    } else {
      const auto swap_p = (!(al_truthy(xa_be_x64_sib_regs_ok_p(g0, g1))));
      const auto sb = al_if(al_truthy(swap_p), [&]() { return g1; }, [&]() { return g0; });
      const auto si = al_if(al_truthy(swap_p), [&]() { return g0; }, [&]() { return g1; });
      const auto mem2 = xa_be_x64_try_sib_mem_tail(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        pname,
        sb,
        si,
        int64_t{0},
        air_fn,
        ctx,
        st
      );
      if (al_is_null(mem2)) {
        return nullptr;
      } else {
        return al_cons(al_fx_add(int64_t{1}, al_head(mem2)), al_tail(mem2));
      }
    }
  } else {
    return nullptr;
  }
}

/// Match a trailing non-atomic `l.load`/`l.load.imm` (plus optional `l.zext`) or `l.store` consuming pointer `pname`
/// computed as `bg + ig*(1<<k)` (k in {0,2,3}) and emit one direct x86-64 SIB memory op.
[[nodiscard]] AlVal xa_be_x64_try_sib_mem_tail(auto insts, auto m_idx, auto n, auto pname, auto bg, auto ig, auto k, auto air_fn, auto ctx, auto st) {
  const auto ins = xa_air_v_inst_at(insts, m_idx);
  const auto op_raw = xa_air_inst_op(ins);
  const auto op = al_if(al_is_str(op_raw), [&]() { return op_raw; }, [&]() { return al_str(op_raw); });
  const auto args = xa_air_inst_args(ins);
  const auto has_ty = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
  const auto rem = al_if(al_truthy(has_ty), [&]() { return al_tail(args); }, [&]() { return args; });
  const auto op_b = al_if(al_is_pair(rem), [&]() { return al_nth(int64_t{0}, rem); }, [&]() { return nullptr; });
  const auto op_off = al_if((al_is_pair(rem) && al_is_pair(al_tail(rem))), [&]() { return al_nth(int64_t{1}, rem); }, [&]() { return nullptr; });
  const auto disp = [&]() -> AlVal {
    if ((!al_is_null(op_off)) &&
      al_eq(xa_air_v_op_tag(op_off), al_sym("imm-i")) &&
      al_truthy(xa_be_x64_i32_fits(xa_air_v_op_arg1(op_off)))) {
      return xa_air_v_op_arg1(op_off);
    } else {
      return nullptr;
    }
  }();
  const auto data_map = al_at_c<1>(ctx);
  const auto loc_map = al_at_c<2>(ctx);
  const auto vmap = al_at_c<3>(ctx);
  const auto fr = al_at_c<4>(ctx);
  if (!((!al_is_null(op_b)) &&
    al_eq(xa_air_v_op_tag(op_b), al_sym("var")) &&
    al_equal(xa_air_v_op_arg1(op_b), pname) &&
    (!al_is_null(disp)) &&
    (!((bg == int64_t{5}) && (disp < int64_t{0}))))) {
    return nullptr;
  } else if (al_equal(op, "l.load") || al_equal(op, "l.load.imm")) {
    const auto dsts = xa_air_inst_dsts(ins);
    const auto d0 = al_head(dsts);
    const auto dty = al_str(xa_air_v_dst_type(d0));
    const auto mty = al_if(al_truthy(has_ty), [&]() { return al_str(xa_air_v_op_arg1(al_head(args))); }, [&]() { return dty; });
    if (((k == int64_t{3}) || (k == int64_t{0})) &&
      al_truthy(xa_be_x64_w64_p(mty)) &&
      al_truthy(xa_be_x64_w64_p(dty))) {
      const auto dx = xa_be_x64_vreg_loc(xa_air_v_dst_name(d0), loc_map, vmap, fr);
      const auto dg = xa_be_x64_op_gpr_id(dx);
      const auto rd = al_if((dg >= int64_t{0}), [&]() { return dg; }, [&]() { return int64_t{11}; });
      const auto lop = ((k == int64_t{3}) ? int64_t{44} : int64_t{187});
      return al_cons(int64_t{1}, [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = st;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(
          al_if((disp == int64_t{0}), [&]() { return al_list(lop, rd, bg, ig); }, [&]() { return al_list(lop, rd, bg, ig, disp); }),
          _x_th_1
        );
        return xa_be_x64_store_gpr(dx, rd, _x_th_2);
      }());
    } else if ((al_equal(mty, "f64") || al_equal(mty, "f32")) &&
      al_equal(mty, dty) &&
      (xa_be_x64_op_xmm_id(xa_be_x64_vreg_loc(xa_air_v_dst_name(d0), loc_map, vmap, fr)) >= int64_t{0})) {
      return al_cons(int64_t{1}, xa_be_x64_emit(
        al_list(
          (al_equal(mty, "f64") ? int64_t{196} : int64_t{197}),
          xa_be_x64_op_xmm_id(xa_be_x64_vreg_loc(xa_air_v_dst_name(d0), loc_map, vmap, fr)),
          bg,
          ig,
          disp,
          k
        ),
        st
      ));
    } else if ((k == int64_t{2}) && al_equal(mty, "i32") && al_equal(dty, "i32")) {
      const auto ek = [&]() -> AlVal {
        if (al_fx_add(m_idx, int64_t{1}) < n) {
          return xa_be_x64_fusible_load_ext_kind(
            ins,
            xa_air_v_inst_at(insts, al_fx_add(m_idx, int64_t{1})),
            al_at_c<8>(ctx)
          );
        } else {
          return nullptr;
        }
      }();
      const auto d_ins = al_if(al_is_null(ek), [&]() { return ins; }, [&]() { return xa_air_v_inst_at(insts, al_fx_add(m_idx, int64_t{1})); });
      const auto dx = xa_be_x64_vreg_loc(
        xa_air_v_dst_name(al_head(xa_air_inst_dsts(d_ins))),
        loc_map,
        vmap,
        fr
      );
      const auto dg = xa_be_x64_op_gpr_id(dx);
      const auto rd = al_if((dg >= int64_t{0}), [&]() { return dg; }, [&]() { return int64_t{11}; });
      const auto opc = (al_eq(ek, al_sym("zext")) ? int64_t{42} : int64_t{120});
      return al_cons((al_is_null(ek) ? int64_t{1} : int64_t{2}), [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = st;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(
          al_if((disp == int64_t{0}), [&]() { return al_list(opc, rd, bg, ig); }, [&]() { return al_list(opc, rd, bg, ig, disp); }),
          _x_th_1
        );
        return xa_be_x64_store_gpr(dx, rd, _x_th_2);
      }());
    } else if ((k == int64_t{0}) && al_equal(mty, "i8") && al_equal(dty, "i8")) {
      const auto ek = [&]() -> AlVal {
        if (al_fx_add(m_idx, int64_t{1}) < n) {
          return xa_be_x64_fusible_load_ext_kind(
            ins,
            xa_air_v_inst_at(insts, al_fx_add(m_idx, int64_t{1})),
            al_at_c<8>(ctx)
          );
        } else {
          return nullptr;
        }
      }();
      const auto d_ins = al_if(al_is_null(ek), [&]() { return ins; }, [&]() { return xa_air_v_inst_at(insts, al_fx_add(m_idx, int64_t{1})); });
      const auto dx = xa_be_x64_vreg_loc(
        xa_air_v_dst_name(al_head(xa_air_inst_dsts(d_ins))),
        loc_map,
        vmap,
        fr
      );
      const auto dg = xa_be_x64_op_gpr_id(dx);
      const auto rd = al_if((dg >= int64_t{0}), [&]() { return dg; }, [&]() { return int64_t{11}; });
      const auto st1 = xa_be_x64_emit(
        al_if((disp == int64_t{0}), [&]() { return al_list(int64_t{40}, rd, bg, ig); }, [&]() { return al_list(int64_t{40}, rd, bg, ig, disp); }),
        st
      );
      return al_cons((al_is_null(ek) ? int64_t{1} : int64_t{2}), xa_be_x64_store_gpr(
        dx,
        rd,
        al_if(al_eq(ek, al_sym("zext")), [&]() { return st1; }, [&]() { return xa_be_x64_wrap_reg_width(rd, "i8", true, st1); })
      ));
    } else {
      return nullptr;
    }
  } else if (al_equal(op, "l.store")) {
    const auto op_val = al_nth(int64_t{2}, rem);
    const auto vty = xa_air_v_op_type(op_val, xa_air_fn_valtbl(air_fn));
    const auto mty = al_str([&]() -> AlVal {
      if (al_truthy(has_ty)) {
        return xa_air_v_op_arg1(al_head(args));
      } else if (!al_is_null(vty)) {
        return vty;
      } else {
        return "i64";
      }
    }());
    const auto sop = [&]() -> AlVal {
      if ((k == int64_t{3}) && al_truthy(xa_be_x64_w64_p(mty))) {
        return int64_t{45};
      } else if ((k == int64_t{0}) && al_truthy(xa_be_x64_w64_p(mty))) {
        return int64_t{188};
      } else if ((k == int64_t{2}) && al_equal(mty, "i32")) {
        return int64_t{43};
      } else if ((k == int64_t{0}) && al_equal(mty, "i8")) {
        return int64_t{41};
      } else {
        return int64_t{0};
      }
    }();
    if (sop == int64_t{0}) {
      return nullptr;
    } else {
      const auto vg = xa_be_x64_sel_op_gpr(op_val, loc_map, vmap, fr);
      if (vg >= int64_t{0}) {
        return al_cons(int64_t{1}, xa_be_x64_emit(
          al_if((disp == int64_t{0}), [&]() { return al_list(sop, bg, ig, vg); }, [&]() { return al_list(sop, bg, ig, vg, disp); }),
          st
        ));
      } else {
        return al_cons(int64_t{1}, [&]() -> AlVal {
          [[maybe_unused]] const auto _x_th_1 = st;
          [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_gpr(
            op_val,
            int64_t{11},
            loc_map,
            vmap,
            fr,
            nullptr,
            data_map,
            _x_th_1
          );
          return xa_be_x64_emit(
            al_if((disp == int64_t{0}), [&]() { return al_list(sop, bg, ig, int64_t{11}); }, [&]() { return al_list(sop, bg, ig, int64_t{11}, disp); }),
            _x_th_2
          );
        }());
      }
    }
  } else {
    return nullptr;
  }
}

/// Emit one widening 64x64->128-bit `mul` (63) or `imul` (64) using commutativity to avoid copies into rax/r11,
/// storing the low 64 bits (rax) to `d-lo-xloc` when non-nil and the high 64 bits (rdx) to `d-hi-xloc`.
[[nodiscard]] AlVal xa_be_x64_emit_mul_wide(auto mul_op, auto op_a, auto op_b, auto d_lo_xloc, auto d_hi_xloc, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto ag = xa_be_x64_sel_op_gpr(op_a, loc_map, vmap, fr);
  const auto bg = xa_be_x64_sel_op_gpr(op_b, loc_map, vmap, fr);
  const auto st1 = [&]() -> AlVal {
    if ((ag == int64_t{0}) && (bg >= int64_t{0})) {
      return xa_be_x64_emit(al_list(mul_op, bg), st);
    } else if ((bg == int64_t{0}) && (ag >= int64_t{0})) {
      return xa_be_x64_emit(al_list(mul_op, ag), st);
    } else if ((bg >= int64_t{0}) && (!(bg == int64_t{0}))) {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_gpr(op_a, int64_t{0}, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
      return xa_be_x64_emit(al_list(mul_op, bg), _x_th_2);
    } else if ((ag >= int64_t{0}) && (!(ag == int64_t{0}))) {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_gpr(op_b, int64_t{0}, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
      return xa_be_x64_emit(al_list(mul_op, ag), _x_th_2);
    } else {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_gpr(op_b, int64_t{11}, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_load_op_gpr(op_a, int64_t{0}, loc_map, vmap, fr, nullptr, data_map, _x_th_2);
      return xa_be_x64_emit(al_list(mul_op, int64_t{11}), _x_th_3);
    }
  }();
  if (al_is_null(d_lo_xloc)) {
    return xa_be_x64_store_gpr(d_hi_xloc, int64_t{2}, st1);
  } else {
    const auto lg = xa_be_x64_op_gpr_id(d_lo_xloc);
    const auto hg = xa_be_x64_op_gpr_id(d_hi_xloc);
    if ((lg == int64_t{2}) && (hg == int64_t{0})) {
      [[maybe_unused]] const auto _x_th_1 = st1;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{1}, int64_t{11}, int64_t{0}), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{1}, int64_t{0}, int64_t{2}), _x_th_2);
      return xa_be_x64_emit(al_list(int64_t{1}, int64_t{2}, int64_t{11}), _x_th_3);
    } else if (lg == int64_t{2}) {
      [[maybe_unused]] const auto _x_th_1 = st1;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_store_gpr(d_hi_xloc, int64_t{2}, _x_th_1);
      return xa_be_x64_store_gpr(d_lo_xloc, int64_t{0}, _x_th_2);
    } else {
      [[maybe_unused]] const auto _x_th_1 = st1;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_store_gpr(d_lo_xloc, int64_t{0}, _x_th_1);
      return xa_be_x64_store_gpr(d_hi_xloc, int64_t{2}, _x_th_2);
    }
  }
}

/// Fuse adjacent `(l.mul a b)` and `(l.umulh|l.mulh a b)` (in either instruction or operand order) into one widening
/// `mul`/`imul` instruction producing both low (rax) and high (rdx) 64-bit products; returns updated state or nil.
[[nodiscard]] AlVal xa_be_x64_try_mul_mulh(auto ins0, auto ins1, auto ctx, auto st) {
  const auto op0_raw = xa_air_inst_op(ins0);
  const auto op0 = al_if(al_is_str(op0_raw), [&]() { return op0_raw; }, [&]() { return al_str(op0_raw); });
  const auto op1_raw = xa_air_inst_op(ins1);
  const auto op1 = al_if(al_is_str(op1_raw), [&]() { return op1_raw; }, [&]() { return al_str(op1_raw); });
  const auto fwd_p = (al_equal(op0, "l.mul") && (al_equal(op1, "l.umulh") || al_equal(op1, "l.mulh")));
  const auto rev_p = ((!al_truthy(fwd_p)) &&
    al_equal(op1, "l.mul") &&
    (al_equal(op0, "l.umulh") || al_equal(op0, "l.mulh")));
  if (!(al_truthy(fwd_p) || al_truthy(rev_p))) {
    return nullptr;
  } else {
    const auto d0s = xa_air_inst_dsts(ins0);
    const auto d1s = xa_air_inst_dsts(ins1);
    if (!(al_is_pair(d0s) &&
      al_is_null(al_tail(d0s)) &&
      al_is_pair(d1s) &&
      al_is_null(al_tail(d1s)) &&
      al_truthy(xa_be_x64_w64_p(al_str(xa_air_v_dst_type(al_head(d0s))))) &&
      al_truthy(xa_be_x64_w64_p(al_str(xa_air_v_dst_type(al_head(d1s))))))) {
      return nullptr;
    } else {
      const auto a0s = xa_air_inst_args(ins0);
      const auto a1s = xa_air_inst_args(ins1);
      const auto x0 = al_nth(int64_t{0}, a0s);
      const auto y0 = al_nth(int64_t{1}, a0s);
      const auto x1 = al_nth(int64_t{0}, a1s);
      const auto y1 = al_nth(int64_t{1}, a1s);
      const auto same_args = ((al_equal(x0, x1) && al_equal(y0, y1)) || (al_equal(x0, y1) && al_equal(y0, x1)));
      if (!al_truthy(same_args)) {
        return nullptr;
      } else {
        const auto data_map = al_at_c<1>(ctx);
        const auto loc_map = al_at_c<2>(ctx);
        const auto vmap = al_at_c<3>(ctx);
        const auto fr = al_at_c<4>(ctx);
        const auto lo_d = al_if(al_truthy(fwd_p), [&]() { return al_head(d0s); }, [&]() { return al_head(d1s); });
        const auto hi_d = al_if(al_truthy(fwd_p), [&]() { return al_head(d1s); }, [&]() { return al_head(d0s); });
        const auto lo_xloc = xa_be_x64_vreg_loc(xa_air_v_dst_name(lo_d), loc_map, vmap, fr);
        const auto hi_xloc = xa_be_x64_vreg_loc(xa_air_v_dst_name(hi_d), loc_map, vmap, fr);
        if (al_equal(lo_xloc, hi_xloc)) {
          throw std::runtime_error(al_str("xa-be-x64-try-mul-mulh: fused lo/hi share location"));
        } else {
          const auto mul_op = (al_equal(al_if(al_truthy(fwd_p), [&]() { return op1; }, [&]() { return op0; }), "l.umulh") ? int64_t{63} : int64_t{64});
          return xa_be_x64_emit_mul_wide(
            mul_op,
            x0,
            y0,
            lo_xloc,
            hi_xloc,
            loc_map,
            vmap,
            fr,
            data_map,
            st
          );
        }
      }
    }
  }
}

/// Fuse `(= (t T) (l.trunc (type T) src))` + `(l.store (type T) base off (var t))` (non-volatile only) when `t` has
/// 1 use, `T` is `i8`/`i16`/`i32`, and `src` lives in a GPR (never clobbered by `emit-store` address materialization).
// local
[[nodiscard]] AlVal xa_be_x64_try_trunc_store(auto ins, auto ins1, auto ctx, auto st) {
  const auto op0 = al_str(xa_air_inst_op(ins));
  const auto op1 = al_str(xa_air_inst_op(ins1));
  if (!(al_equal(op0, "l.trunc") && al_equal(op1, "l.store"))) {
    return nullptr;
  } else {
    const auto d0s = xa_air_inst_dsts(ins);
    const auto a0 = xa_air_inst_args(ins);
    const auto a1 = xa_air_inst_args(ins1);
    if (!(al_is_pair(d0s) &&
      al_is_null(al_tail(d0s)) &&
      al_is_pair(a0) &&
      al_is_pair(al_tail(a0)) &&
      al_eq(xa_air_v_op_tag(al_head(a0)), al_sym("imm-type")) &&
      al_is_pair(a1) &&
      al_is_pair(al_tail(a1)) &&
      al_is_pair(al_tail(al_tail(a1))) &&
      al_is_pair(al_tail(al_tail(al_tail(a1)))) &&
      al_eq(xa_air_v_op_tag(al_head(a1)), al_sym("imm-type")))) {
      return nullptr;
    } else {
      const auto tn = xa_air_v_dst_name(al_head(d0s));
      const auto tty = al_str(xa_air_v_op_arg1(al_head(a0)));
      const auto src = al_nth(int64_t{1}, a0);
      const auto sty = al_str(xa_air_v_op_arg1(al_head(a1)));
      const auto base = al_nth(int64_t{1}, a1);
      const auto off = al_nth(int64_t{2}, a1);
      const auto val = al_nth(int64_t{3}, a1);
      const auto uc = xa_be_x64_use_cnt(al_at_c<8>(ctx), tn);
      const auto sg = [&]() -> AlVal {
        if (al_eq(xa_air_v_op_tag(src), al_sym("var"))) {
          return xa_be_x64_op_gpr_id(
            xa_be_x64_vreg_loc(
              xa_air_v_op_arg1(src),
              al_at_c<2>(ctx),
              al_at_c<3>(ctx),
              al_at_c<4>(ctx)
            )
          );
        } else {
          return int64_t{-1};
        }
      }();
      if (al_equal(tty, sty) &&
        (al_equal(tty, "i8") || al_equal(tty, "i16") || al_equal(tty, "i32")) &&
        (sg >= int64_t{0}) &&
        (!(sg == int64_t{11})) &&
        (uc == int64_t{1}) &&
        al_eq(xa_air_v_op_tag(val), al_sym("var")) &&
        al_equal(xa_air_v_op_arg1(val), tn) &&
        (!(al_eq(xa_air_v_op_tag(base), al_sym("var")) && al_equal(xa_air_v_op_arg1(base), tn))) &&
        (!(al_eq(xa_air_v_op_tag(off), al_sym("var")) && al_equal(xa_air_v_op_arg1(off), tn)))) {
        return xa_be_x64_emit_store(
          al_list(al_head(a1), base, off, src),
          nullptr,
          al_at_c<2>(ctx),
          al_at_c<3>(ctx),
          al_at_c<4>(ctx),
          al_at_c<1>(ctx),
          st
        );
      } else {
        return nullptr;
      }
    }
  }
}

/// Sequentially lower a block's non-fused instructions, threading RA instruction positions for arena scrubbing.
/// Fast-paths multi-instruction fusion checks by opcode prefix byte so ordinary instructions pay O(1) dispatch.
[[nodiscard]] AlVal xa_be_x64_lower_blk_insts(auto insts, auto i, auto n, auto bstart, auto air_fn, auto ctx, auto st0) {
  if (i >= n) {
    return xa_dws_x64_ckpt_end(insts, n, st0);
  } else {
    const auto st = xa_dws_x64_ckpt_at(insts, i, st0);
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op0_raw = xa_air_inst_op(ins);
    const auto opstr = al_if(al_is_str(op0_raw), [&]() { return op0_raw; }, [&]() { return al_str(op0_raw); });
    const auto oplen = al_len(opstr);
    const auto c0 = al_if((oplen > int64_t{0}), [&]() { return al_at_c<0>(opstr); }, [&]() { return int64_t{0}; });
    const auto c2 = al_if((oplen > int64_t{2}), [&]() { return al_at_c<2>(opstr); }, [&]() { return int64_t{0}; });
    const auto rmw = xa_be_x64_rmw_entry(ctx, ins);
    const auto has_next = ((al_fx_add(i, int64_t{1}) < n) &&
      (!(al_truthy(xa_be_x64_rmw_near_p(ctx, insts, al_fx_add(i, int64_t{1}), al_fx_add(i, int64_t{4}), n)))));
    const auto ins1 = al_if(al_truthy(has_next), [&]() { return xa_air_v_inst_at(insts, al_fx_add(i, int64_t{1})); }, [&]() { return nullptr; });
    const auto vfused = al_if((al_truthy(has_next) && (c0 == int64_t{118})), [&]() { return xa_be_x64_try_vload_widen(ins, ins1, ctx, st); }, [&]() { return nullptr; });
    const auto rot = al_if((al_truthy(has_next) && (c0 == int64_t{108}) && (c2 == int64_t{115})), [&]() { return xa_be_x64_try_rotate(insts, i, n, air_fn, ctx, st); }, [&]() { return nullptr; });
    const auto adc = [&]() -> AlVal {
      if (al_truthy(has_next) &&
        (c0 == int64_t{108}) &&
        (c2 == int64_t{97}) &&
        al_equal(opstr, "l.add.c")) {
        return xa_be_x64_try_addc_adc(insts, i, n, ctx, st);
      } else {
        return nullptr;
      }
    }();
    const auto lek = al_if((al_truthy(has_next) && (c0 == int64_t{108}) && (c2 == int64_t{108})), [&]() { return xa_be_x64_fusible_load_ext_kind(ins, ins1, al_at_c<8>(ctx)); }, [&]() { return nullptr; });
    const auto ts_st = al_if((al_truthy(has_next) && (c0 == int64_t{108}) && (c2 == int64_t{116})), [&]() { return xa_be_x64_try_trunc_store(ins, ins1, ctx, st); }, [&]() { return nullptr; });
    if (al_eq(rmw, al_sym("skip"))) {
      return xa_be_x64_lower_blk_insts(insts, al_fx_add(i, int64_t{1}), n, bstart, air_fn, ctx, st);
    } else if (!al_is_null(rmw)) {
      return xa_be_x64_lower_blk_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        bstart,
        air_fn,
        ctx,
        xa_be_x64_emit_rmw(rmw, ctx, st)
      );
    } else if (!al_is_null(rot)) {
      return xa_be_x64_lower_blk_insts(insts, al_fx_add(i, int64_t{3}), n, bstart, air_fn, ctx, rot);
    } else if (!al_is_null(adc)) {
      return xa_be_x64_lower_blk_insts(insts, al_fx_add(i, int64_t{4}), n, bstart, air_fn, ctx, adc);
    } else if (!al_is_null(vfused)) {
      return xa_be_x64_lower_blk_insts(
        insts,
        al_fx_add(i, int64_t{2}),
        n,
        bstart,
        air_fn,
        ctx,
        vfused
      );
    } else if (!al_is_null(ts_st)) {
      return xa_be_x64_lower_blk_insts(
        insts,
        al_fx_add(i, int64_t{2}),
        n,
        bstart,
        air_fn,
        ctx,
        ts_st
      );
    } else if (!al_is_null(lek)) {
      const auto zd0 = al_head(xa_air_inst_dsts(ins1));
      const auto zext_p = al_eq(lek, al_sym("zext"));
      const auto zd0_xloc = xa_be_x64_vreg_loc(
        xa_air_v_dst_name(zd0),
        al_at_c<2>(ctx),
        al_at_c<3>(ctx),
        al_at_c<4>(ctx)
      );
      const auto dty0 = xa_air_v_dst_type(al_head(xa_air_inst_dsts(ins)));
      const auto st1 = [&]() -> AlVal {
        if (al_equal(opstr, "l.loadx")) {
          return xa_be_x64_emit_loadx_ex(
            zd0_xloc,
            xa_air_inst_args(ins),
            dty0,
            zext_p,
            al_at_c<2>(ctx),
            al_at_c<3>(ctx),
            al_at_c<4>(ctx),
            al_at_c<1>(ctx),
            st
          );
        } else {
          return xa_be_x64_emit_load_ex(
            zd0_xloc,
            xa_air_inst_args(ins),
            dty0,
            (al_equal(opstr, "l.load.acq") || al_equal(opstr, "l.load.sc")),
            zext_p,
            al_at_c<2>(ctx),
            al_at_c<3>(ctx),
            al_at_c<4>(ctx),
            al_at_c<1>(ctx),
            st
          );
        }
      }();
      return xa_be_x64_lower_blk_insts(insts, al_fx_add(i, int64_t{2}), n, bstart, air_fn, ctx, st1);
    } else {
      const auto mm_st = [&]() -> AlVal {
        if ((al_fx_add(i, int64_t{1}) < n) &&
          (c0 == int64_t{108}) &&
          ((c2 == int64_t{109}) || (c2 == int64_t{117}))) {
          return xa_be_x64_try_mul_mulh(ins, xa_air_v_inst_at(insts, al_fx_add(i, int64_t{1})), ctx, st);
        } else {
          return nullptr;
        }
      }();
      if (!al_is_null(mm_st)) {
        return xa_be_x64_lower_blk_insts(
          insts,
          al_fx_add(i, int64_t{2}),
          n,
          bstart,
          air_fn,
          ctx,
          mm_st
        );
      } else {
        const auto cs_st = [&]() -> AlVal {
          if (al_truthy(has_next) &&
            (c0 == int64_t{108}) &&
            ((c2 == int64_t{101}) ||
              (c2 == int64_t{110}) ||
              (c2 == int64_t{108}) ||
              (c2 == int64_t{103}) ||
              (c2 == int64_t{117}))) {
            return xa_be_x64_try_cmp_select(ins, ins1, ctx, st);
          } else {
            return nullptr;
          }
        }();
        if (!al_is_null(cs_st)) {
          return xa_be_x64_lower_blk_insts(
            insts,
            al_fx_add(i, int64_t{2}),
            n,
            bstart,
            air_fn,
            ctx,
            cs_st
          );
        } else {
          const auto shl_p = ((c2 == int64_t{115}) && al_equal(opstr, "l.shl"));
          const auto sam = [&]() -> AlVal {
            if (al_truthy(has_next) &&
              (c0 == int64_t{108}) &&
              (al_truthy(shl_p) ||
                ((c2 == int64_t{97}) && al_equal(opstr, "l.add")) ||
                ((c2 == int64_t{112}) && al_equal(opstr, "l.ptr.add")))) {
              return xa_be_x64_try_shl_add_mem(insts, i, n, air_fn, ctx, st, ins, shl_p);
            } else {
              return nullptr;
            }
          }();
          if (!al_is_null(sam)) {
            return xa_be_x64_lower_blk_insts(
              insts,
              al_fx_add(i, al_head(sam)),
              n,
              bstart,
              air_fn,
              ctx,
              al_tail(sam)
            );
          } else {
            const auto ipos = al_fx_add(bstart, al_fx_mul(int64_t{2}, al_fx_add(i, int64_t{1})));
            const auto st1 = [&]() -> AlVal {
              if ((c0 == int64_t{108}) &&
                (c2 == int64_t{102}) &&
                (al_equal(opstr, "l.fma") || al_equal(opstr, "l.fmsub"))) {
                return xa_be_x64_lower_fma_op(ins, opstr, ctx, st);
              } else {
                return xa_be_x64_lower_inst_op(ins, ipos, air_fn, ctx, st, opstr, c0, c2);
              }
            }();
            return xa_be_x64_lower_blk_insts(insts, al_fx_add(i, int64_t{1}), n, bstart, air_fn, ctx, st1);
          }
        }
      }
    }
  }
}

/// Lower the 64-bit rotate idiom at index i (`xa-air-rotl-match`, both shift halves used only by the combine) as
/// one `ror r64, 64-k` in the destination's register (r11 when it is spilled). Returns the new state, or nil. The
/// rotate writes d two instructions early, which is safe: only x and the dead halves end their lives in the window.
[[nodiscard]] AlVal xa_be_x64_try_rotate(auto insts, auto i, auto n, auto air_fn, auto ctx, auto st) {
  const auto m = xa_air_rotl_match(insts, i, n, xa_air_fn_valtbl(air_fn));
  if (al_is_null(m) ||
    (!(al_equal(xa_be_x64_use_cnt(al_at_c<8>(ctx), al_nth(int64_t{3}, m)), int64_t{1}))) ||
    (!(al_equal(xa_be_x64_use_cnt(al_at_c<8>(ctx), al_nth(int64_t{4}, m)), int64_t{1})))) {
    return nullptr;
  } else {
    const auto d_xloc = xa_be_x64_vreg_loc(
      al_nth(int64_t{2}, m),
      al_at_c<2>(ctx),
      al_at_c<3>(ctx),
      al_at_c<4>(ctx)
    );
    const auto dg = xa_be_x64_op_gpr_id(d_xloc);
    const auto rd = al_if((dg >= int64_t{0}), [&]() { return dg; }, [&]() { return int64_t{11}; });
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_gpr(
      al_list(al_sym("var"), al_head(m)),
      rd,
      al_at_c<2>(ctx),
      al_at_c<3>(ctx),
      al_at_c<4>(ctx),
      nullptr,
      al_at_c<1>(ctx),
      _x_th_1
    );
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(
      al_list(int64_t{183}, rd, al_fx_sub(int64_t{64}, al_nth(int64_t{1}, m))),
      _x_th_2
    );
    return xa_be_x64_store_gpr(d_xloc, rd, _x_th_3);
  }
}

/// Fuse `t = v.load (vec f32 4)|(vec i32 4) base off` with a following `v.widen` to 32 bytes of t (t's only use)
/// into one widening load (vcvtps2pd / vpmovsxdq ymm, m128). Returns the new codegen state,
/// or nil when the pair does not match or an operand is not register-resident (both are then lowered separately).
[[nodiscard]] AlVal xa_be_x64_try_vload_widen(auto ins0, auto ins1, auto ctx, auto st) {
  if (!(al_equal(al_str(xa_air_inst_op(ins0)), "v.load") &&
    al_equal(al_str(xa_air_inst_op(ins1)), "v.widen"))) {
    return nullptr;
  } else {
    const auto d0s = xa_air_inst_dsts(ins0);
    const auto d1s = xa_air_inst_dsts(ins1);
    const auto a0 = xa_air_inst_args(ins0);
    const auto a1 = xa_air_inst_args(ins1);
    const auto rem0 = al_if((al_is_pair(a0) && al_eq(xa_air_v_op_tag(al_head(a0)), al_sym("imm-type"))), [&]() { return al_tail(a0); }, [&]() { return a0; });
    const auto src1 = al_if((al_is_pair(a1) && al_eq(xa_air_v_op_tag(al_head(a1)), al_sym("imm-type"))), [&]() { return al_nth(int64_t{1}, a1); }, [&]() { return al_head(a1); });
    if (!(al_is_pair(d0s) &&
      al_is_null(al_tail(d0s)) &&
      al_is_pair(d1s) &&
      al_is_null(al_tail(d1s)) &&
      al_is_pair(src1) &&
      al_eq(xa_air_v_op_tag(src1), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(src1), xa_air_v_dst_name(al_head(d0s))) &&
      al_equal(xa_be_x64_use_cnt(al_at_c<8>(ctx), xa_air_v_dst_name(al_head(d0s))), int64_t{1}) &&
      (xa_be_x64_v_bytes(xa_air_v_dst_type(al_head(d0s))) == int64_t{16}) &&
      (xa_be_x64_v_bytes(xa_air_v_dst_type(al_head(d1s))) == int64_t{32}))) {
      return nullptr;
    } else {
      const auto loc_map = al_at_c<2>(ctx);
      const auto vmap = al_at_c<3>(ctx);
      const auto fr = al_at_c<4>(ctx);
      const auto opc = (al_equal(al_nth(int64_t{0}, xa_be_x64_vec_info(xa_air_v_dst_type(al_head(d1s)))), "f64") ? int64_t{134} : int64_t{171});
      const auto dx = xa_be_x64_op_xmm_id(xa_be_x64_vreg_loc(xa_air_v_dst_name(al_head(d1s)), loc_map, vmap, fr));
      const auto ad = [&]() -> AlVal {
        if (dx < int64_t{0}) {
          return nullptr;
        } else {
          return xa_be_x64_v_addr(
            al_nth(int64_t{0}, rem0),
            al_nth(int64_t{1}, rem0),
            al_tail(al_tail(rem0)),
            loc_map,
            vmap,
            fr,
            st
          );
        }
      }();
      if (al_is_null(ad)) {
        return nullptr;
      } else {
        return xa_be_x64_emit(
          al_list(opc, dx, al_nth(int64_t{0}, ad), al_nth(int64_t{1}, ad)),
          al_nth(int64_t{2}, ad)
        );
      }
    }
  }
}

/// Detect pure boolean-join trampoline blocks J(p) -> (br p T F) [with optional 1-insn b1-normalize/eq0/ne0]
/// Soundness: p (and optional q) have total function use-cnt == 1, so neither T nor F nor any block reads p/q.
[[nodiscard]] AlVal xa_be_x64_bool_join_info(auto blk, auto bid, auto use_cnt_m) {
  if (bid == int64_t{0}) {
    return nullptr;
  } else {
    const auto battrs = xa_air_blk_attrs(blk);
    if (al_is_pair(battrs) &&
      (al_truthy(xa_air_v_has_attr_p(battrs, "handler")) ||
        al_truthy(xa_air_v_has_attr_p(battrs, "loop-header")))) {
      return nullptr;
    } else {
      const auto params = xa_air_blk_params(blk);
      const auto tm = xa_air_blk_term(blk);
      if (al_is_null(params) ||
        al_is_pair(al_tail(params)) ||
        al_is_null(tm) ||
        (!(al_equal(al_str(xa_air_term_op(tm)), "br")))) {
        return nullptr;
      } else {
        const auto p0 = al_head(params);
        const auto pname = xa_air_v_param_name(p0);
        const auto pty = xa_air_v_param_type(p0);
        const auto bname = xa_air_blk_name(blk);
        const auto targs = xa_air_term_args(tm);
        const auto tc = al_head(targs);
        const auto tbref = al_nth(int64_t{1}, targs);
        const auto fbref = al_nth(int64_t{2}, targs);
        const auto insts = xa_air_blk_insts(blk);
        const auto ni = xa_air_v_ninsts(insts);
        if (al_truthy(xa_air_v_type_is_p(pty, "val")) ||
          (!(al_eq(xa_air_v_op_tag(tc), al_sym("var")))) ||
          (!(al_equal(xa_be_x64_use_cnt(use_cnt_m, pname), int64_t{1}))) ||
          al_equal(xa_air_v_op_arg1(tbref), bname) ||
          al_equal(xa_air_v_op_arg1(fbref), bname)) {
          return nullptr;
        } else {
          const auto cname = xa_air_v_op_arg1(tc);
          if ((ni == int64_t{0}) && al_equal(cname, pname)) {
            return al_list(tbref, fbref);
          } else if (ni == int64_t{1}) {
            const auto ins0 = xa_air_v_inst_at(insts, int64_t{0});
            const auto op0_raw = xa_air_inst_op(ins0);
            const auto op0 = al_if(al_is_str(op0_raw), [&]() { return op0_raw; }, [&]() { return al_str(op0_raw); });
            const auto d0s = xa_air_inst_dsts(ins0);
            const auto a0s = xa_air_inst_args(ins0);
            if (!(al_is_pair(d0s) &&
              al_is_null(al_tail(d0s)) &&
              al_equal(xa_air_v_dst_name(al_head(d0s)), cname) &&
              al_equal(xa_be_x64_use_cnt(use_cnt_m, cname), int64_t{1}))) {
              return nullptr;
            } else if ((al_equal(op0, "l.ne") || al_equal(op0, "l.eq")) &&
              al_truthy([&]() -> AlVal {
                const auto x0 = al_nth(int64_t{0}, a0s);
                const auto x1 = al_nth(int64_t{1}, a0s);
                return ((al_eq(xa_air_v_op_tag(x0), al_sym("var")) &&
                    al_equal(xa_air_v_op_arg1(x0), pname) &&
                    al_eq(xa_air_v_op_tag(x1), al_sym("imm-i")) &&
                    al_equal(xa_air_v_op_arg1(x1), int64_t{0})) ||
                  (al_eq(xa_air_v_op_tag(x1), al_sym("var")) &&
                    al_equal(xa_air_v_op_arg1(x1), pname) &&
                    al_eq(xa_air_v_op_tag(x0), al_sym("imm-i")) &&
                    al_equal(xa_air_v_op_arg1(x0), int64_t{0})));
              }())) {
              if (al_equal(op0, "l.eq")) {
                return al_list(fbref, tbref);
              } else {
                return al_list(tbref, fbref);
              }
            } else if (al_truthy(xa_air_v_type_is_p(pty, "b1")) &&
              al_equal(op0, "l.and") &&
              al_truthy([&]() -> AlVal {
                const auto x0 = al_nth(int64_t{0}, a0s);
                const auto x1 = al_nth(int64_t{1}, a0s);
                return ((al_eq(xa_air_v_op_tag(x0), al_sym("var")) &&
                    al_equal(xa_air_v_op_arg1(x0), pname) &&
                    al_eq(xa_air_v_op_tag(x1), al_sym("imm-i")) &&
                    al_equal(xa_air_v_op_arg1(x1), int64_t{1})) ||
                  (al_eq(xa_air_v_op_tag(x1), al_sym("var")) &&
                    al_equal(xa_air_v_op_arg1(x1), pname) &&
                    al_eq(xa_air_v_op_tag(x0), al_sym("imm-i")) &&
                    al_equal(xa_air_v_op_arg1(x0), int64_t{1})));
              }())) {
              return al_list(tbref, fbref);
            } else if (al_truthy(xa_air_v_type_is_p(pty, "b1")) && al_equal(op0, "l.zext")) {
              const auto has_ty = (al_is_pair(a0s) && al_eq(xa_air_v_op_tag(al_head(a0s)), al_sym("imm-type")));
              const auto s0 = al_if(al_truthy(has_ty), [&]() { return al_nth(int64_t{1}, a0s); }, [&]() { return al_head(a0s); });
              if (al_eq(xa_air_v_op_tag(s0), al_sym("var")) && al_equal(xa_air_v_op_arg1(s0), pname)) {
                return al_list(tbref, fbref);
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
      }
    }
  }
}

/// Build a map of single-parameter boolean-join blocks that branch directly on their parameter for jump threading.
[[nodiscard]] AlVal xa_be_x64_build_bool_joins(auto blks, auto i, auto n, auto use_cnt_m, auto m) {
  if (i >= n) {
    return m;
  } else {
    const auto blk = xa_air_v_blk_at(blks, i);
    const auto info = xa_be_x64_bool_join_info(blk, i, use_cnt_m);
    return xa_be_x64_build_bool_joins(
      blks,
      al_fx_add(i, int64_t{1}),
      n,
      use_cnt_m,
      al_if(al_is_null(info), [&]() { return m; }, [&]() { return al_put(m, xa_air_blk_name(blk), info); })
    );
  }
}

/// Thread a block reference with a constant integer argument through boolean-join blocks up to `hops` steps.
[[nodiscard]] AlVal xa_be_x64_resolve_bref(auto bref, auto bjoin_m, auto hops) {
  if ((hops <= int64_t{0}) || al_is_null(bjoin_m)) {
    return bref;
  } else {
    const auto bname = xa_air_v_op_arg1(bref);
    const auto bargs = xa_air_v_op_arg2(bref);
    const auto ent = al_if((al_is_pair(bargs) && al_is_null(al_tail(bargs))), [&]() { return al_get(bjoin_m, bname); }, [&]() { return nullptr; });
    if ((!al_is_null(ent)) && al_eq(xa_air_v_op_tag(al_head(bargs)), al_sym("imm-i"))) {
      const auto nxt = al_if(al_equal(xa_air_v_op_arg1(al_head(bargs)), int64_t{0}), [&]() { return al_nth(int64_t{1}, ent); }, [&]() { return al_nth(int64_t{0}, ent); });
      return xa_be_x64_resolve_bref(nxt, bjoin_m, al_fx_sub(hops, int64_t{1}));
    } else {
      return bref;
    }
  }
}

/// Rewrite a `jump` into a boolean-join block into a direct `br` (for var arg) or threaded `jump` (for const arg).
[[nodiscard]] AlVal xa_be_x64_norm_term_bjoin(auto term, auto bjoin_m) {
  if (al_is_null(term) ||
    al_is_null(bjoin_m) ||
    al_truthy([&]() -> AlVal {
      const auto top = xa_air_term_op(term);
      return (!(al_equal(al_if(al_is_str(top), [&]() { return top; }, [&]() { return al_str(top); }), "jump")));
    }())) {
    return term;
  } else {
    const auto bref = al_head(xa_air_term_args(term));
    const auto bname = xa_air_v_op_arg1(bref);
    const auto bargs = xa_air_v_op_arg2(bref);
    const auto ent = al_if((al_is_pair(bargs) && al_is_null(al_tail(bargs))), [&]() { return al_get(bjoin_m, bname); }, [&]() { return nullptr; });
    if (al_is_null(ent)) {
      return term;
    } else {
      const auto a0 = al_head(bargs);
      if (al_eq(xa_air_v_op_tag(a0), al_sym("var"))) {
        return xa_air_mk_term(
          al_sym("br"),
          al_list(
            a0,
            xa_be_x64_resolve_bref(al_nth(int64_t{0}, ent), bjoin_m, int64_t{5}),
            xa_be_x64_resolve_bref(al_nth(int64_t{1}, ent), bjoin_m, int64_t{5})
          ),
          nullptr,
          nullptr
        );
      } else if (al_eq(xa_air_v_op_tag(a0), al_sym("imm-i"))) {
        return xa_air_mk_term(
          al_sym("jump"),
          al_list(xa_be_x64_resolve_bref(bref, bjoin_m, int64_t{6})),
          nullptr,
          nullptr
        );
      } else {
        return term;
      }
    }
  }
}

/// Emit all blocks in hot-before-cold order with 16B loop-header alignment, sandbox loop-header fuel ticks, handler
/// entries, and cmp+br fusion.
[[nodiscard]] AlVal xa_be_x64_lower_blks_loop(auto ord, auto air_fn, auto ctx, auto st) {
  if (al_is_null(ord)) {
    return st;
  } else {
    const auto bid = al_head(ord);
    const auto next_bid = al_if(al_is_pair(al_tail(ord)), [&]() { return al_head(al_tail(ord)); }, [&]() { return nullptr; });
    const auto blk = xa_air_v_blk_at(xa_air_fn_blocks(air_fn), bid);
    const auto blbl = xa_be_x64_block_label(al_at_c<6>(ctx), bid);
    const auto ivinfo = xa_air_ra_res_ivinfo(al_at_c<5>(ctx));
    const auto bsh = al_get(xa_air_ra_ivinfo_blk_spans(ivinfo), bid);
    const auto bstart = al_if(al_is_null(bsh), [&]() { return int64_t{0}; }, [&]() { return al_head(bsh); });
    const auto battrs = xa_air_blk_attrs(blk);
    const auto align_m = al_at_c<10>(ctx);
    const auto align_record = al_if(al_is_null(align_m), [&]() { return nullptr; }, [&]() { return al_get(align_m, bid); });
    const auto lh_align_p = al_or(
      al_eq(align_record, al_sym("body")),
      [&]() -> AlVal {
        return al_and(
          al_is_null(align_record),
          [&]() -> AlVal {
            return al_and(
              (!(bid == int64_t{0})),
              [&]() -> AlVal {
                return al_and(
                  al_is_pair(battrs),
                  [&]() -> AlVal {
                    return xa_air_v_has_attr_p(battrs, "loop-header");
                  }
                );
              }
            );
          }
        );
      }
    );
    const auto st_al = [&]() -> AlVal {
      if (al_truthy(lh_align_p) &&
        (al_truthy(xa_cmod_o2_p(al_nth(int64_t{2}, st))) ||
          (!al_is_null(xa_be_leaf_ctx_of(al_at_c<1>(ctx)))) ||
          al_truthy([&]() -> AlVal {
            const auto nm = al_str(xa_air_fn_name(air_fn));
            return ((al_len(nm) >= int64_t{3}) && al_string_eq_at(nm, int64_t{0}, "rt_"));
          }()))) {
        return xa_be_x64_emit(
          al_list((al_truthy(xa_air_v_has_attr_p(battrs, "lv-bce-fh")) ? int64_t{191} : int64_t{51})),
          st
        );
      } else {
        return st;
      }
    }();
    const auto st0a = xa_be_x64_emit(al_list(int64_t{0}, blbl), st_al);
    const auto jbl = al_if(((al_len(ctx) > int64_t{12}) && (!al_is_null(al_at_c<12>(ctx)))), [&]() { return al_get(al_at_c<12>(ctx), bid); }, [&]() { return nullptr; });
    const auto st0 = al_if(al_is_null(jbl), [&]() { return st0a; }, [&]() { return xa_be_x64_emit(al_list(int64_t{0}, jbl), st0a); });
    const auto lh_tick_p = al_and(
      xa_cmod_sandbox_p(al_nth(int64_t{2}, st0)),
      [&]() -> AlVal {
        return al_and(
          al_is_pair(battrs),
          [&]() -> AlVal {
            return al_and(
              xa_air_v_has_attr_p(battrs, "loop-header"),
              [&]() -> AlVal {
                return (!(al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(air_fn), "noguard"))));
              }
            );
          }
        );
      }
    );
    const auto st0b = al_if(al_truthy(lh_tick_p), [&]() { return xa_be_x64_emit_sb_fuel_loop(xa_be_x64_fr_frameless_p(al_at_c<4>(ctx)), st0); }, [&]() { return st0; });
    const auto handler_p = al_and(
      al_is_pair(battrs),
      [&]() -> AlVal {
        return xa_air_v_has_attr_p(battrs, "handler");
      }
    );
    const auto st1 = al_if(al_truthy(handler_p), [&]() { return xa_be_x64_emit_handler_entry(blk, ctx, st0b); }, [&]() { return st0b; });
    const auto insts = xa_air_blk_insts(blk);
    const auto ni = xa_air_v_ninsts(insts);
    const auto orig_term = xa_air_blk_term(blk);
    const auto term = xa_be_x64_norm_term_bjoin(orig_term, al_at_c<9>(ctx));
    const auto from_bjoin_p = (!(al_eq(term, orig_term)));
    const auto fkind = xa_be_x64_fusible_br_kind(insts, ni, term, al_at_c<8>(ctx), air_fn, ctx, from_bjoin_p);
    const auto emit_n = [&]() -> AlVal {
      if ((fkind == int64_t{2}) || (fkind == int64_t{3})) {
        return al_fx_sub(ni, int64_t{2});
      } else if (fkind == int64_t{1}) {
        return al_fx_sub(ni, int64_t{1});
      } else {
        return ni;
      }
    }();
    const auto st2 = xa_be_x64_lower_blk_insts(insts, int64_t{0}, emit_n, bstart, air_fn, ctx, st1);
    const auto st3 = [&]() -> AlVal {
      if (fkind == int64_t{3}) {
        return xa_be_x64_lower_fused_wr_br(
          bid,
          xa_air_v_inst_at(insts, al_fx_sub(ni, int64_t{2})),
          xa_air_v_inst_at(insts, al_fx_sub(ni, int64_t{1})),
          term,
          next_bid,
          air_fn,
          ctx,
          st2
        );
      } else if (fkind == int64_t{2}) {
        return xa_be_x64_lower_fused_and_br(
          bid,
          xa_air_v_inst_at(insts, al_fx_sub(ni, int64_t{2})),
          xa_air_v_inst_at(insts, al_fx_sub(ni, int64_t{1})),
          term,
          next_bid,
          air_fn,
          ctx,
          st2
        );
      } else if (fkind == int64_t{1}) {
        return xa_be_x64_lower_fused_br(
          bid,
          xa_air_v_inst_at(insts, al_fx_sub(ni, int64_t{1})),
          term,
          next_bid,
          air_fn,
          ctx,
          st2
        );
      } else {
        return xa_be_x64_lower_term(bid, term, next_bid, air_fn, ctx, st2);
      }
    }();
    return xa_be_x64_lower_blks_loop(al_tail(ord), air_fn, ctx, st3);
  }
}

/// True when `blk` is a pure negative-error-code stub (`ret -k` or `jump target(-k)` with `k < 0`, either direct
/// or via a single constant-form `l.add -k 0`), which should be deferred after hot blocks so happy paths fall through.
// local
[[nodiscard]] AlVal xa_be_x64_neg_err_stub_p(auto blk) {
  const auto attrs = xa_air_blk_attrs(blk);
  const auto tm = xa_air_blk_term(blk);
  const auto insts = xa_air_blk_insts(blk);
  const auto ni = xa_air_v_ninsts(insts);
  if (al_is_null(tm) ||
    al_is_pair(xa_air_blk_params(blk)) ||
    (ni > int64_t{1}) ||
    (al_is_pair(attrs) &&
      (al_truthy(xa_air_v_has_attr_p(attrs, "handler")) ||
        al_truthy(xa_air_v_has_attr_p(attrs, "loop-header"))))) {
    return nullptr;
  } else {
    const auto cvar = [&]() -> AlVal {
      if (ni == int64_t{0}) {
        return nullptr;
      } else {
        const auto ins = xa_air_v_inst_at(insts, int64_t{0});
        const auto ds = xa_air_inst_dsts(ins);
        const auto ia = xa_air_inst_args(ins);
        if (al_equal(al_str(xa_air_inst_op(ins)), "l.add") &&
          al_is_pair(ds) &&
          al_is_null(al_tail(ds)) &&
          al_is_pair(ia) &&
          al_is_pair(al_tail(ia)) &&
          al_is_null(al_tail(al_tail(ia))) &&
          al_eq(xa_air_v_op_tag(al_head(ia)), al_sym("imm-i")) &&
          al_equal(al_nth(int64_t{1}, ia), sexp(al_sym("imm-i"), int64_t{0})) &&
          al_is_int(xa_air_v_op_arg1(al_head(ia))) &&
          (!al_is_f64(xa_air_v_op_arg1(al_head(ia)))) &&
          (xa_air_v_op_arg1(al_head(ia)) < int64_t{0})) {
          return xa_air_v_dst_name(al_head(ds));
        } else {
          return al_sym("bad");
        }
      }
    }();
    const auto top = al_str(xa_air_term_op(tm));
    const auto args = xa_air_term_args(tm);
    if (al_eq(cvar, al_sym("bad"))) {
      return nullptr;
    } else {
      const auto opnd = [&]() -> AlVal {
        if (al_equal(top, "ret") && al_is_pair(args) && al_is_null(al_tail(args))) {
          return al_head(args);
        } else if (al_equal(top, "jump") &&
          al_is_pair(args) &&
          al_is_null(al_tail(args)) &&
          al_eq(xa_air_v_op_tag(al_head(args)), al_sym("blk-ref")) &&
          al_is_pair(xa_air_v_op_arg2(al_head(args))) &&
          al_is_null(al_tail(xa_air_v_op_arg2(al_head(args))))) {
          return al_head(xa_air_v_op_arg2(al_head(args)));
        } else {
          return nullptr;
        }
      }();
      if (al_is_null(opnd)) {
        return nullptr;
      } else if (ni == int64_t{0}) {
        return al_and(
          al_eq(xa_air_v_op_tag(opnd), al_sym("imm-i")),
          [&]() -> AlVal {
            return [&]() -> AlVal {
              const auto k = xa_air_v_op_arg1(opnd);
              return (al_is_int(k) && (!al_is_f64(k)) && (k < int64_t{0}));
            }();
          }
        );
      } else {
        return (al_eq(xa_air_v_op_tag(opnd), al_sym("var")) && al_equal(xa_air_v_op_arg1(opnd), cvar));
      }
    }
  }
}

/// True when `blk` is explicitly `cold`, a `bjoin-m` block, or a pure negative-error stub.
// local
[[nodiscard]] AlVal xa_be_x64_base_cold_p(auto bid, auto blk, auto bjoin_m) {
  return al_and(
    (!(bid == int64_t{0})),
    [&]() -> AlVal {
      return al_or(
        al_and(
          al_is_pair(xa_air_blk_attrs(blk)),
          [&]() -> AlVal {
            return al_or(
              xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold"),
              [&]() -> AlVal {
                return xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "pwf-cold");
              }
            );
          }
        ),
        [&]() -> AlVal {
          return al_or(
            ((!al_is_null(bjoin_m)) && al_has(bjoin_m, xa_air_blk_name(blk))),
            [&]() -> AlVal {
              return xa_be_x64_neg_err_stub_p(blk);
            }
          );
        }
      );
    }
  );
}

/// Builds a `blk-name -> t` set of cold blocks: base cold blocks plus small non-loop blocks whose every outgoing
/// edge targets an already-cold block (2-step fixpoint catches collapsed `len < 0` trap/error-only slow paths).
// local
[[nodiscard]] AlVal xa_be_x64_cold_ord_set(auto blks, int64_t n, auto bjoin_m) {
  const auto m0 = xa_be_x64_cold_ord_seed(blks, int64_t{0}, n, bjoin_m, AlMap{});
  const auto m1 = xa_be_x64_cold_ord_grow(blks, int64_t{0}, n, m0, m0);
  return xa_be_x64_cold_ord_grow(blks, int64_t{0}, n, m1, m1);
}

/// Seeds base cold block names into map `m`.
// local
[[nodiscard]] AlVal xa_be_x64_cold_ord_seed(auto blks, int64_t i, int64_t n, auto bjoin_m, auto m) {
  if (i >= n) {
    return m;
  } else {
    const auto blk = xa_air_v_blk_at(blks, i);
    return xa_be_x64_cold_ord_seed(
      blks,
      al_fx_add(i, int64_t{1}),
      n,
      bjoin_m,
      al_if(al_truthy(xa_be_x64_base_cold_p(i, blk, bjoin_m)), [&]() { return al_put(m, xa_air_blk_name(blk), true); }, [&]() { return m; })
    );
  }
}

/// True when every `blk-ref` target of terminator `tm` (`jump` or `br`) is already in cold map `cm`.
// local
[[nodiscard]] AlVal xa_be_x64_term_all_cold_p(auto tm, auto cm) {
  if (al_is_null(tm)) {
    return nullptr;
  } else {
    const auto top = al_str(xa_air_term_op(tm));
    const auto args = xa_air_term_args(tm);
    if (al_equal(top, "jump") &&
      al_is_pair(args) &&
      al_eq(xa_air_v_op_tag(al_head(args)), al_sym("blk-ref"))) {
      return al_has(cm, xa_air_v_op_arg1(al_head(args)));
    } else if (al_equal(top, "br") &&
      al_is_pair(args) &&
      al_is_pair(al_tail(args)) &&
      al_is_pair(al_tail(al_tail(args))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("blk-ref")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, args)), al_sym("blk-ref"))) {
      return (al_has(cm, xa_air_v_op_arg1(al_nth(int64_t{1}, args))) &&
        al_has(cm, xa_air_v_op_arg1(al_nth(int64_t{2}, args))));
    } else {
      return nullptr;
    }
  }
}

/// Propagates coldness backward by one step to small non-loop blocks (`<= 4` insts) whose successors are all cold.
// local
[[nodiscard]] AlVal xa_be_x64_cold_ord_grow(auto blks, int64_t i, int64_t n, auto cm, auto out) {
  if (i >= n) {
    return out;
  } else {
    const auto blk = xa_air_v_blk_at(blks, i);
    const auto bn = xa_air_blk_name(blk);
    const auto attrs = xa_air_blk_attrs(blk);
    const auto add = al_and(
      (i > int64_t{0}),
      [&]() -> AlVal {
        return al_and(
          (!(al_has(out, bn))),
          [&]() -> AlVal {
            return al_and(
              al_is_null(xa_air_blk_params(blk)),
              [&]() -> AlVal {
                return al_and(
                  (xa_air_v_ninsts(xa_air_blk_insts(blk)) <= int64_t{4}),
                  [&]() -> AlVal {
                    return al_and(
                      (!(al_is_pair(attrs) &&
                        (al_truthy(xa_air_v_has_attr_p(attrs, "handler")) ||
                          al_truthy(xa_air_v_has_attr_p(attrs, "loop-header"))))),
                      [&]() -> AlVal {
                        return xa_be_x64_term_all_cold_p(xa_air_blk_term(blk), cm);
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
    return xa_be_x64_cold_ord_grow(
      blks,
      al_fx_add(i, int64_t{1}),
      n,
      cm,
      al_if(al_truthy(add), [&]() { return al_put(out, bn, true); }, [&]() { return out; })
    );
  }
}

/// Partition the RA block order so non-entry `cold` blocks (and pure error/trap-only stubs) are deferred after hot blocks.
[[nodiscard]] AlVal xa_be_x64_partition_cold_order_ex(auto ord, auto blks, auto bjoin_m, auto hot_acc, auto cold_acc) {
  return xa_be_x64_partition_cold_loop(
    ord,
    blks,
    xa_be_x64_cold_ord_set(blks, xa_air_v_nblks(blks), bjoin_m),
    hot_acc,
    cold_acc
  );
}

/// Linear split of `ord` against precomputed cold block-name set `cm`.
// local
[[nodiscard]] AlVal xa_be_x64_partition_cold_loop(auto ord, auto blks, auto cm, auto hot_acc, auto cold_acc) {
  if (al_is_null(ord)) {
    return xa_append_fast(al_reverse(hot_acc), al_reverse(cold_acc));
  } else {
    const auto bid = al_head(ord);
    const auto blk = xa_air_v_blk_at(blks, bid);
    if (al_has(cm, xa_air_blk_name(blk))) {
      return xa_be_x64_partition_cold_loop(al_tail(ord), blks, cm, hot_acc, al_cons(bid, cold_acc));
    } else {
      return xa_be_x64_partition_cold_loop(al_tail(ord), blks, cm, al_cons(bid, hot_acc), cold_acc);
    }
  }
}

/// Partition RA block order with cold blocks deferred and no boolean-join cold overrides.
[[nodiscard]] AlVal xa_be_x64_partition_cold_order(auto ord, auto blks, auto hot_acc, auto cold_acc) {
  return xa_be_x64_partition_cold_order_ex(ord, blks, nullptr, hot_acc, cold_acc);
}

/// Reserve one contiguous label range in block order, exactly as advancing xa-cmod-label once per block.
[[nodiscard]] AlVal xa_be_x64_reserve_blk_lbls(auto n, auto cmod) {
  const auto rest = al_tail(cmod);
  const auto ids = al_tail(rest);
  const auto base = al_head(ids);
  return al_cons(base, al_cons(al_head(cmod), al_cons(al_head(rest), al_cons(al_fx_add(base, n), al_tail(ids)))));
}

/// Resolve a block id by addition on the native path; direct emitter fixtures may pass a label map.
[[nodiscard]] AlVal xa_be_x64_block_label(auto labels, auto bid) {
  if (al_is_int(labels)) {
    if (al_is_null(bid)) {
      return nullptr;
    } else {
      return al_fx_add(labels, bid);
    }
  } else {
    return al_get(labels, bid);
  }
}

/// Validate that an IR register operand is an integer hardware register index in 0..15.
[[nodiscard]] AlVal xa_be_x64_chk_reg_p(auto r) {
  return (al_is_int(r) && (r >= int64_t{0}) && (r <= int64_t{15}));
}

/// Validate that a condition code string is a legal x86-64 jcc/setcc/cmovcc mnemonic.
[[nodiscard]] AlVal xa_be_x64_chk_cc_p(auto cc) {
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

/// Validate one emitted x86-64 IR instruction's opcode range, register indices, imm32 bounds,
/// shift counts, and SIB index legality (rejecting rsp as SIB index).
[[nodiscard]] AlVal xa_be_x64_chk_one_inst(auto ins, auto idx, auto errs) {
  if (!al_is_pair(ins)) {
    return al_cons(al_cat("non-pair IR instruction at #", al_str(idx)), errs);
  } else {
    const auto op = al_head(ins);
    if (!al_is_int(op)) {
      return al_cons(al_cat("non-integer opcode at #", al_str(idx)), errs);
    } else if ((op < int64_t{0}) ||
      (op > int64_t{265}) ||
      (op == int64_t{146}) ||
      (op == int64_t{147}) ||
      (op == int64_t{149}) ||
      (op == int64_t{182})) {
      return al_cons(al_cat("opcode out of range 0..265 at #", al_str(idx)), errs);
    } else if (op == int64_t{191}) {
      if (al_is_null(al_tail(ins)) ||
        (al_is_null(al_tail(al_tail(ins))) &&
          al_is_int(al_nth(int64_t{1}, ins)) &&
          (!(al_is_f64(al_nth(int64_t{1}, ins)))) &&
          (al_nth(int64_t{1}, ins) >= int64_t{0}) &&
          (al_nth(int64_t{1}, ins) <= int64_t{31}))) {
        return errs;
      } else {
        return al_cons(al_cat("invalid align32 padding at #", al_str(idx)), errs);
      }
    } else if (op == int64_t{186}) {
      const auto kind = al_nth(int64_t{1}, ins);
      if (al_is_pair(al_tail(ins)) &&
        al_is_null(al_tail(al_tail(ins))) &&
        al_is_int(kind) &&
        (!al_is_f64(kind)) &&
        (kind >= int64_t{0}) &&
        (kind <= int64_t{2})) {
        return errs;
      } else {
        return al_cons(al_cat("invalid fence kind (0..2) at #", al_str(idx)), errs);
      }
    } else if ((op == int64_t{177}) || (op == int64_t{178})) {
      if (al_truthy(xa_be_x64_chk_reg_p(al_nth(int64_t{1}, ins)))) {
        return errs;
      } else {
        return al_cons(al_cat("invalid rdgsbase/wrgsbase reg at #", al_str(idx)), errs);
      }
    } else if (op == int64_t{0}) {
      if (al_is_null(al_nth(int64_t{1}, ins))) {
        return al_cons(al_cat("missing label name at #", al_str(idx)), errs);
      } else {
        return errs;
      }
    } else if ((op == int64_t{7}) || (op == int64_t{8}) || (op == int64_t{9})) {
      if (al_is_null(al_nth(int64_t{1}, ins))) {
        return al_cons(al_cat("missing jump/call target at #", al_str(idx)), errs);
      } else {
        return errs;
      }
    } else if ((op == int64_t{5}) || (op == int64_t{6})) {
      if (al_truthy(xa_be_x64_chk_cc_p(al_nth(int64_t{1}, ins))) &&
        (!(al_is_null(al_nth(int64_t{2}, ins))))) {
        return errs;
      } else {
        return al_cons(al_cat("invalid jcc operand at #", al_str(idx)), errs);
      }
    } else if (op == int64_t{4}) {
      if (al_truthy(xa_be_x64_chk_reg_p(al_nth(int64_t{1}, ins))) &&
        al_is_int(al_nth(int64_t{2}, ins))) {
        return errs;
      } else {
        return al_cons(al_cat("invalid mov-ri operand at #", al_str(idx)), errs);
      }
    } else if ((op == int64_t{10}) ||
      (op == int64_t{11}) ||
      (op == int64_t{12}) ||
      (op == int64_t{13}) ||
      (op == int64_t{31}) ||
      (op == int64_t{32}) ||
      (op == int64_t{33})) {
      if (al_truthy(xa_be_x64_chk_reg_p(al_nth(int64_t{1}, ins))) &&
        al_is_int(al_nth(int64_t{2}, ins)) &&
        al_truthy(xa_be_x64_i32_fits(al_nth(int64_t{2}, ins)))) {
        return errs;
      } else {
        return al_cons(al_cat("invalid reg-imm32 operand at #", al_str(idx)), errs);
      }
    } else if ((op == int64_t{34}) ||
      (op == int64_t{35}) ||
      (op == int64_t{36}) ||
      (op == int64_t{137}) ||
      (op == int64_t{183})) {
      if (al_truthy(xa_be_x64_chk_reg_p(al_nth(int64_t{1}, ins))) &&
        al_is_int(al_nth(int64_t{2}, ins)) &&
        (al_nth(int64_t{2}, ins) >= int64_t{0}) &&
        (al_nth(int64_t{2}, ins) <= int64_t{63})) {
        return errs;
      } else {
        return al_cons(al_cat("invalid shift/rot imm operand at #", al_str(idx)), errs);
      }
    } else if ((op == int64_t{15}) || (op == int64_t{16}) || (op == int64_t{180})) {
      if (al_truthy(xa_be_x64_chk_reg_p(al_nth(int64_t{1}, ins))) &&
        (!(al_is_null(al_nth(int64_t{2}, ins))))) {
        return errs;
      } else {
        return al_cons(al_cat("invalid rip load operand at #", al_str(idx)), errs);
      }
    } else if (op == int64_t{17}) {
      if ((!(al_is_null(al_nth(int64_t{1}, ins)))) &&
        al_truthy(xa_be_x64_chk_reg_p(al_nth(int64_t{2}, ins)))) {
        return errs;
      } else {
        return al_cons(al_cat("invalid rip store operand at #", al_str(idx)), errs);
      }
    } else if ((op == int64_t{18}) ||
      (op == int64_t{19}) ||
      (op == int64_t{57}) ||
      (op == int64_t{58}) ||
      (op == int64_t{59}) ||
      (op == int64_t{60}) ||
      (op == int64_t{61}) ||
      (op == int64_t{62}) ||
      (op == int64_t{63}) ||
      (op == int64_t{64}) ||
      (op == int64_t{65}) ||
      (op == int64_t{66}) ||
      (op == int64_t{67}) ||
      (op == int64_t{138}) ||
      (op == int64_t{207}) ||
      (op == int64_t{238})) {
      if (al_truthy(xa_be_x64_chk_reg_p(al_nth(int64_t{1}, ins)))) {
        return errs;
      } else {
        return al_cons(al_cat("invalid unary/shift reg operand at #", al_str(idx)), errs);
      }
    } else if (op == int64_t{20}) {
      if (al_is_int(al_nth(int64_t{1}, ins)) &&
        al_truthy(xa_be_x64_i32_fits(al_nth(int64_t{1}, ins)))) {
        return errs;
      } else {
        return al_cons(al_cat("invalid push-i operand at #", al_str(idx)), errs);
      }
    } else if (op == int64_t{70}) {
      if (al_truthy(xa_be_x64_chk_reg_p(al_nth(int64_t{1}, ins))) &&
        al_is_int(al_nth(int64_t{2}, ins)) &&
        al_truthy(xa_be_x64_i32_fits(al_nth(int64_t{2}, ins)))) {
        return errs;
      } else {
        return al_cons(al_cat("invalid mov-rgs operand at #", al_str(idx)), errs);
      }
    } else if (op == int64_t{71}) {
      if (al_is_int(al_nth(int64_t{1}, ins)) &&
        al_truthy(xa_be_x64_i32_fits(al_nth(int64_t{1}, ins))) &&
        al_truthy(xa_be_x64_chk_reg_p(al_nth(int64_t{2}, ins)))) {
        return errs;
      } else {
        return al_cons(al_cat("invalid mov-gsr operand at #", al_str(idx)), errs);
      }
    } else if (op == int64_t{77}) {
      if (al_truthy(xa_be_x64_chk_reg_p(al_nth(int64_t{1}, ins))) &&
        al_truthy(xa_be_x64_chk_reg_p(al_nth(int64_t{2}, ins))) &&
        al_is_int(al_nth(int64_t{3}, ins)) &&
        al_truthy(xa_be_x64_i32_fits(al_nth(int64_t{3}, ins)))) {
        return errs;
      } else {
        return al_cons(al_cat("invalid imul-rri operand at #", al_str(idx)), errs);
      }
    } else {
      return xa_be_x64_chk_one_inst_ext(ins, op, idx, errs);
    }
  }
}

/// Second-tier opcode validation for `xa-be-x64-chk-one-inst` (reg-reg, mem-load/store, setcc, SIB, AVX, cmovcc).
[[nodiscard]] AlVal xa_be_x64_chk_one_inst_ext(auto ins, auto op, auto idx, auto errs) {
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{1}:
      case int64_t{22}:
      case int64_t{23}:
      case int64_t{24}:
      case int64_t{25}:
      case int64_t{26}:
      case int64_t{27}:
      case int64_t{28}:
      case int64_t{263}:
      case int64_t{29}:
      case int64_t{30}:
      case int64_t{37}:
      case int64_t{56}:
      case int64_t{69}:
      case int64_t{78}:
      case int64_t{189}:
      case int64_t{79}:
      case int64_t{80}:
      case int64_t{82}:
      case int64_t{83}:
      case int64_t{84}:
      case int64_t{85}:
      case int64_t{86}:
      case int64_t{87}:
      case int64_t{88}:
      case int64_t{89}:
      case int64_t{90}:
      case int64_t{91}:
      case int64_t{92}:
      case int64_t{93}:
      case int64_t{94}:
      case int64_t{99}:
      case int64_t{100}:
      case int64_t{101}:
      case int64_t{102}:
      case int64_t{116}:
      case int64_t{117}:
      case int64_t{118}:
      case int64_t{119}:
      case int64_t{132}:
      case int64_t{133}:
      case int64_t{139}:
      case int64_t{163}:
      case int64_t{152}:
      case int64_t{153}:
      case int64_t{154}:
      case int64_t{156}:
      case int64_t{158}:
      case int64_t{159}:
      case int64_t{160}:
      case int64_t{240}:
      case int64_t{241}:
      case int64_t{242}:
      case int64_t{164}:
      case int64_t{165}:
      case int64_t{166}:
      case int64_t{167}:
      case int64_t{168}:
      case int64_t{169}:
      case int64_t{170}:
      case int64_t{173}:
      case int64_t{179}:
      case int64_t{181}:
      case int64_t{184}:
      case int64_t{185}:
      case int64_t{192}:
      case int64_t{193}:
      case int64_t{194}:
      case int64_t{195}:
      case int64_t{198}:
      case int64_t{199}:
      case int64_t{200}:
      case int64_t{201}:
      case int64_t{202}:
      case int64_t{203}:
      case int64_t{204}:
      case int64_t{205}:
      case int64_t{206}:
      case int64_t{208}:
      case int64_t{209}:
      case int64_t{214}:
      {
        if (al_truthy(xa_be_x64_chk_reg_p(al_nth(int64_t{1}, ins))) &&
          al_truthy(xa_be_x64_chk_reg_p(al_nth(int64_t{2}, ins)))) {
          return errs;
        } else {
          return al_cons(al_cat("invalid reg operand at #", al_str(idx)), errs);
        }
      }
      case int64_t{235}:
      case int64_t{236}:
      {
        if (al_truthy(xa_proper_list_p(ins)) &&
          (xa_list_len(ins) == int64_t{2}) &&
          al_truthy(xa_be_x64_chk_reg_p(al_nth(int64_t{1}, ins)))) {
          return errs;
        } else {
          return al_cons(al_cat("invalid rdrand/rdseed operand at #", al_str(idx)), errs);
        }
      }
      case int64_t{227}:
      case int64_t{228}:
      case int64_t{229}:
      case int64_t{230}:
      case int64_t{231}:
      case int64_t{232}:
      case int64_t{233}:
      case int64_t{234}:
      case int64_t{237}:
      case int64_t{243}:
      case int64_t{244}:
      {
        if (al_truthy(xa_proper_list_p(ins)) && (xa_list_len(ins) == int64_t{1})) {
          return errs;
        } else {
          return al_cons(al_cat("unexpected operand on 0-arg ISA op at #", al_str(idx)), errs);
        }
      }
      case int64_t{215}:
      case int64_t{216}:
      case int64_t{217}:
      case int64_t{218}:
      case int64_t{219}:
      case int64_t{220}:
      case int64_t{221}:
      case int64_t{222}:
      case int64_t{223}:
      case int64_t{224}:
      case int64_t{225}:
      case int64_t{226}:
      {
        if (al_truthy(xa_proper_list_p(ins)) &&
          (xa_list_len(ins) == [&]() -> AlVal {
            const auto xar_case_k_2 = op;
            if (al_is_int(xar_case_k_2)) {
              switch (al_int(xar_case_k_2)) {
                case int64_t{215}:
                case int64_t{216}:
                case int64_t{221}:
                case int64_t{223}:
                case int64_t{226}:
                {
                  return int64_t{4};
                }
                default: break;
              }
            }
            return int64_t{3};
          }()) &&
          (!(al_is_f64(al_nth(int64_t{1}, ins)))) &&
          al_truthy(xa_be_x64_chk_reg_p(al_nth(int64_t{1}, ins))) &&
          ((op == int64_t{220}) ||
            ((!(al_is_f64(al_nth(int64_t{2}, ins)))) &&
              al_truthy(xa_be_x64_chk_reg_p(al_nth(int64_t{2}, ins))))) &&
          al_truthy([&]() -> AlVal {
            const auto xar_case_k_2 = op;
            if (al_is_int(xar_case_k_2)) {
              switch (al_int(xar_case_k_2)) {
                case int64_t{215}:
                case int64_t{216}:
                {
                  return al_and(
                    (!(al_is_f64(al_nth(int64_t{3}, ins)))),
                    [&]() -> AlVal {
                      return xa_be_x64_chk_reg_p(al_nth(int64_t{3}, ins));
                    }
                  );
                }
                case int64_t{220}:
                case int64_t{221}:
                case int64_t{223}:
                {
                  const auto imm = al_nth(((op == int64_t{220}) ? int64_t{2} : int64_t{3}), ins);
                  return (al_is_int(imm) && (!al_is_f64(imm)) && (imm >= int64_t{0}) && (imm <= int64_t{255}));
                }
                case int64_t{226}:
                {
                  return al_equal(al_nth(int64_t{3}, ins), int64_t{0});
                }
                default: break;
              }
            }
            return true;
          }())) {
          return errs;
        } else {
          return al_cons(al_cat("invalid FMA/dot/FP16 operand at #", al_str(idx)), errs);
        }
      }
      case int64_t{155}:
      case int64_t{157}:
      case int64_t{239}:
      case int64_t{262}:
      {
        if (al_truthy(xa_be_x64_chk_reg_p(al_nth(int64_t{1}, ins))) &&
          al_truthy(xa_be_x64_chk_reg_p(al_nth(int64_t{2}, ins))) &&
          al_is_int(al_nth(int64_t{3}, ins)) &&
          (!(al_is_f64(al_nth(int64_t{3}, ins)))) &&
          (al_nth(int64_t{3}, ins) >= int64_t{0}) &&
          (al_nth(int64_t{3}, ins) <= int64_t{255})) {
          return errs;
        } else {
          return al_cons(al_cat("invalid xxi imm8 operand at #", al_str(idx)), errs);
        }
      }
      case int64_t{261}:
      {
        if (al_truthy(xa_proper_list_p(ins)) &&
          (xa_list_len(ins) == int64_t{4}) &&
          (!(al_is_f64(al_nth(int64_t{1}, ins)))) &&
          al_truthy(xa_be_x64_chk_reg_p(al_nth(int64_t{1}, ins))) &&
          (!(al_is_f64(al_nth(int64_t{2}, ins)))) &&
          al_truthy(xa_be_x64_chk_reg_p(al_nth(int64_t{2}, ins))) &&
          al_is_int(al_nth(int64_t{3}, ins)) &&
          (!(al_is_f64(al_nth(int64_t{3}, ins)))) &&
          al_truthy(xa_be_x64_i32_fits(al_nth(int64_t{3}, ins)))) {
          return errs;
        } else {
          return al_cons(al_cat("invalid movsxd-rm32 operand at #", al_str(idx)), errs);
        }
      }
      case int64_t{2}:
      case int64_t{14}:
      case int64_t{38}:
      case int64_t{81}:
      case int64_t{95}:
      case int64_t{97}:
      case int64_t{114}:
      case int64_t{135}:
      case int64_t{143}:
      case int64_t{245}:
      case int64_t{106}:
      case int64_t{111}:
      case int64_t{121}:
      case int64_t{126}:
      case int64_t{127}:
      case int64_t{134}:
      case int64_t{171}:
      {
        if (al_truthy(xa_be_x64_chk_reg_p(al_nth(int64_t{1}, ins))) &&
          al_truthy(xa_be_x64_chk_reg_p(al_nth(int64_t{2}, ins))) &&
          al_is_int(al_nth(int64_t{3}, ins))) {
          return errs;
        } else {
          return al_cons(al_cat("invalid mem load operand at #", al_str(idx)), errs);
        }
      }
      case int64_t{3}:
      case int64_t{39}:
      case int64_t{72}:
      case int64_t{73}:
      case int64_t{74}:
      case int64_t{96}:
      case int64_t{98}:
      case int64_t{115}:
      case int64_t{136}:
      case int64_t{144}:
      case int64_t{107}:
      case int64_t{122}:
      case int64_t{128}:
      case int64_t{151}:
      {
        if (al_truthy(xa_be_x64_chk_reg_p(al_nth(int64_t{1}, ins))) &&
          al_is_int(al_nth(int64_t{2}, ins)) &&
          al_truthy(xa_be_x64_chk_reg_p(al_nth(int64_t{3}, ins)))) {
          return errs;
        } else {
          return al_cons(al_cat("invalid mem store operand at #", al_str(idx)), errs);
        }
      }
      case int64_t{140}:
      {
        if (al_truthy(xa_be_x64_chk_cc_p(al_nth(int64_t{1}, ins))) &&
          al_truthy(xa_be_x64_chk_reg_p(al_nth(int64_t{2}, ins)))) {
          return errs;
        } else {
          return al_cons(al_cat("invalid setcc operand at #", al_str(idx)), errs);
        }
      }
      case int64_t{141}:
      {
        if (al_truthy(xa_be_x64_chk_reg_p(al_nth(int64_t{1}, ins)))) {
          return errs;
        } else {
          return al_cons(al_cat("invalid movzx-rb operand at #", al_str(idx)), errs);
        }
      }
      case int64_t{142}:
      {
        if (al_truthy(xa_be_x64_chk_reg_p(al_nth(int64_t{1}, ins))) &&
          al_is_int(al_nth(int64_t{2}, ins)) &&
          al_truthy(xa_be_x64_i32_fits(al_nth(int64_t{2}, ins))) &&
          al_is_int(al_nth(int64_t{3}, ins)) &&
          al_truthy(xa_be_x64_i32_fits(al_nth(int64_t{3}, ins)))) {
          return errs;
        } else {
          return al_cons(al_cat("invalid mov-mi64 operand at #", al_str(idx)), errs);
        }
      }
      case int64_t{145}:
      {
        const auto wty = al_nth(int64_t{1}, ins);
        if (al_is_int(wty) &&
          ((wty == int64_t{8}) || (wty == int64_t{16}) || (wty == int64_t{32})) &&
          al_truthy(xa_be_x64_chk_reg_p(al_nth(int64_t{2}, ins))) &&
          al_truthy(xa_be_x64_chk_reg_p(al_nth(int64_t{3}, ins)))) {
          return errs;
        } else {
          return al_cons(al_cat("invalid movsx-rr operand at #", al_str(idx)), errs);
        }
      }
      case int64_t{148}:
      {
        const auto sc = al_nth(int64_t{4}, ins);
        const auto dp = al_nth(int64_t{5}, ins);
        if (!(al_truthy(xa_be_x64_chk_reg_p(al_nth(int64_t{1}, ins))) &&
          al_truthy(xa_be_x64_chk_reg_p(al_nth(int64_t{2}, ins))) &&
          al_truthy(xa_be_x64_chk_reg_p(al_nth(int64_t{3}, ins))))) {
          return al_cons(al_cat("invalid lea-sib reg at #", al_str(idx)), errs);
        } else if (al_nth(int64_t{3}, ins) == int64_t{4}) {
          return al_cons(al_cat("illegal rsp lea-sib index at #", al_str(idx)), errs);
        } else if (!(al_is_int(sc) &&
          (sc >= int64_t{0}) &&
          (sc <= int64_t{3}) &&
          al_is_int(dp) &&
          al_truthy(xa_be_x64_i32_fits(dp)))) {
          return al_cons(al_cat("invalid lea-sib scale/disp at #", al_str(idx)), errs);
        } else {
          return errs;
        }
      }
      case int64_t{150}:
      {
        if (al_is_int(al_nth(int64_t{1}, ins)) &&
          al_truthy(xa_be_x64_i32_fits(al_nth(int64_t{1}, ins))) &&
          al_is_int(al_nth(int64_t{2}, ins)) &&
          al_truthy(xa_be_x64_i32_fits(al_nth(int64_t{2}, ins)))) {
          return errs;
        } else {
          return al_cons(al_cat("invalid mov-gsi64 operand at #", al_str(idx)), errs);
        }
      }
      case int64_t{40}:
      case int64_t{41}:
      case int64_t{42}:
      case int64_t{43}:
      case int64_t{44}:
      case int64_t{187}:
      case int64_t{45}:
      case int64_t{188}:
      case int64_t{120}:
      case int64_t{246}:
      case int64_t{247}:
      case int64_t{248}:
      {
        const auto idx_r = [&]() -> AlVal {
          if ((op == int64_t{41}) ||
            (op == int64_t{43}) ||
            (op == int64_t{45}) ||
            (op == int64_t{188}) ||
            (op == int64_t{248})) {
            return al_nth(int64_t{2}, ins);
          } else {
            return al_nth(int64_t{3}, ins);
          }
        }();
        const auto t4 = al_tail(al_tail(al_tail(al_tail(ins))));
        if (!(al_truthy(xa_be_x64_chk_reg_p(al_nth(int64_t{1}, ins))) &&
          al_truthy(xa_be_x64_chk_reg_p(al_nth(int64_t{2}, ins))) &&
          al_truthy(xa_be_x64_chk_reg_p(al_nth(int64_t{3}, ins))))) {
          return al_cons(al_cat("invalid SIB reg at #", al_str(idx)), errs);
        } else if (idx_r == int64_t{4}) {
          return al_cons(al_cat("illegal rsp SIB index at #", al_str(idx)), errs);
        } else if (al_is_pair(t4) &&
          (!(al_is_int(al_head(t4)) && al_truthy(xa_be_x64_i32_fits(al_head(t4)))))) {
          return al_cons(al_cat("invalid SIB disp at #", al_str(idx)), errs);
        } else {
          return errs;
        }
      }
      case int64_t{196}:
      case int64_t{197}:
      {
        if (!((xa_list_len(ins) == int64_t{6}) &&
          al_truthy(xa_be_x64_chk_reg_p(al_nth(int64_t{1}, ins))) &&
          al_truthy(xa_be_x64_chk_reg_p(al_nth(int64_t{2}, ins))) &&
          al_truthy(xa_be_x64_chk_reg_p(al_nth(int64_t{3}, ins))) &&
          al_is_int(al_nth(int64_t{4}, ins)) &&
          al_truthy(xa_be_x64_i32_fits(al_nth(int64_t{4}, ins))) &&
          al_is_int(al_nth(int64_t{5}, ins)) &&
          (!(al_is_f64(al_nth(int64_t{5}, ins)))) &&
          (al_nth(int64_t{5}, ins) >= int64_t{0}) &&
          (al_nth(int64_t{5}, ins) <= int64_t{3}))) {
          return al_cons(al_cat("invalid SSE SIB load operand at #", al_str(idx)), errs);
        } else if (al_nth(int64_t{3}, ins) == int64_t{4}) {
          return al_cons(al_cat("illegal rsp SIB index at #", al_str(idx)), errs);
        } else {
          return errs;
        }
      }
      case int64_t{210}:
      case int64_t{211}:
      {
        if (!((xa_list_len(ins) == int64_t{7}) &&
          al_truthy(xa_be_x64_chk_reg_p(al_nth(int64_t{1}, ins))) &&
          al_truthy(xa_be_x64_chk_reg_p(al_nth(int64_t{2}, ins))) &&
          al_truthy(xa_be_x64_chk_reg_p(al_nth(int64_t{3}, ins))) &&
          al_is_int(al_nth(int64_t{4}, ins)) &&
          al_truthy(xa_be_x64_i32_fits(al_nth(int64_t{4}, ins))) &&
          al_is_int(al_nth(int64_t{5}, ins)) &&
          (!(al_is_f64(al_nth(int64_t{5}, ins)))) &&
          (al_nth(int64_t{5}, ins) >= int64_t{0}) &&
          (al_nth(int64_t{5}, ins) <= int64_t{3}) &&
          al_is_int(al_nth(int64_t{6}, ins)) &&
          (!(al_is_f64(al_nth(int64_t{6}, ins)))) &&
          (al_nth(int64_t{6}, ins) >= int64_t{0}) &&
          (al_nth(int64_t{6}, ins) <= int64_t{3}))) {
          return al_cons(al_cat("invalid SIB vector move operand at #", al_str(idx)), errs);
        } else if (al_nth(((op == int64_t{211}) ? int64_t{2} : int64_t{3}), ins) == int64_t{4}) {
          return al_cons(al_cat("illegal rsp SIB index at #", al_str(idx)), errs);
        } else {
          return errs;
        }
      }
      case int64_t{190}:
      {
        if (!((xa_list_len(ins) == int64_t{6}) &&
          al_truthy(xa_be_x64_chk_reg_p(al_nth(int64_t{1}, ins))) &&
          al_truthy(xa_be_x64_chk_reg_p(al_nth(int64_t{2}, ins))) &&
          al_truthy(xa_be_x64_chk_reg_p(al_nth(int64_t{3}, ins))) &&
          al_is_int(al_nth(int64_t{4}, ins)) &&
          al_truthy(xa_be_x64_i32_fits(al_nth(int64_t{4}, ins))) &&
          al_truthy(xa_be_x64_rmw_alu_p(al_nth(int64_t{5}, ins))))) {
          return al_cons(al_cat("invalid SIB read-modify-write operand at #", al_str(idx)), errs);
        } else if (al_nth(int64_t{2}, ins) == int64_t{4}) {
          return al_cons(al_cat("illegal rsp SIB index at #", al_str(idx)), errs);
        } else {
          return errs;
        }
      }
      case int64_t{108}:
      case int64_t{109}:
      case int64_t{110}:
      case int64_t{113}:
      case int64_t{123}:
      case int64_t{124}:
      case int64_t{125}:
      case int64_t{129}:
      case int64_t{130}:
      case int64_t{131}:
      case int64_t{161}:
      case int64_t{162}:
      case int64_t{172}:
      case int64_t{174}:
      case int64_t{175}:
      case int64_t{176}:
      case int64_t{212}:
      case int64_t{213}:
      {
        if (al_truthy(xa_be_x64_chk_reg_p(al_nth(int64_t{1}, ins))) &&
          al_truthy(xa_be_x64_chk_reg_p(al_nth(int64_t{2}, ins))) &&
          al_truthy(xa_be_x64_chk_reg_p(al_nth(int64_t{3}, ins)))) {
          return errs;
        } else {
          return al_cons(al_cat("invalid 3-reg AVX operand at #", al_str(idx)), errs);
        }
      }
      case int64_t{249}:
      case int64_t{250}:
      case int64_t{251}:
      case int64_t{252}:
      case int64_t{253}:
      case int64_t{254}:
      case int64_t{255}:
      case int64_t{256}:
      case int64_t{257}:
      case int64_t{258}:
      case int64_t{259}:
      case int64_t{260}:
      case int64_t{264}:
      case int64_t{265}:
      {
        if (al_truthy(xa_be_x64_chk_avx2_int_ok(op, ins))) {
          return errs;
        } else {
          return al_cons(al_cat("invalid AVX2 int operand at #", al_str(idx)), errs);
        }
      }
      case int64_t{112}:
      {
        if (al_truthy(xa_be_x64_chk_reg_p(al_nth(int64_t{1}, ins))) &&
          al_truthy(xa_be_x64_chk_reg_p(al_nth(int64_t{2}, ins))) &&
          al_is_int(al_nth(int64_t{3}, ins))) {
          return errs;
        } else {
          return al_cons(al_cat("invalid vextractf128 operand at #", al_str(idx)), errs);
        }
      }
      case int64_t{76}:
      {
        if (al_truthy(xa_be_x64_chk_cc_p(al_nth(int64_t{1}, ins))) &&
          al_truthy(xa_be_x64_chk_reg_p(al_nth(int64_t{2}, ins))) &&
          al_truthy(xa_be_x64_chk_reg_p(al_nth(int64_t{3}, ins)))) {
          return errs;
        } else {
          return al_cons(al_cat("invalid cmovcc at #", al_str(idx)), errs);
        }
      }
      default: break;
    }
  }
  return errs;
}

/// Detect an instruction addressing `[rbp - k]` (k > 0); used for frameless retry and post-emission frame checks, so
/// its store list must stay in sync with `xa-be-x64-ins-rbp-below-p` (incl. SHA-NI `movdqu-mx`, opcode 151).
[[nodiscard]] AlVal xa_be_x64_chk_neg_rbp_p(auto ins) {
  if (!al_is_pair(ins)) {
    return nullptr;
  } else {
    const auto xar_case_k = al_head(ins);
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{2}:
        case int64_t{14}:
        case int64_t{38}:
        case int64_t{81}:
        case int64_t{95}:
        case int64_t{97}:
        case int64_t{106}:
        case int64_t{111}:
        case int64_t{114}:
        case int64_t{121}:
        case int64_t{126}:
        case int64_t{127}:
        case int64_t{134}:
        case int64_t{135}:
        case int64_t{143}:
        case int64_t{245}:
        case int64_t{261}:
        case int64_t{171}:
        {
          return (al_equal(al_nth(int64_t{2}, ins), int64_t{5}) &&
            al_is_int(al_nth(int64_t{3}, ins)) &&
            (al_nth(int64_t{3}, ins) < int64_t{0}));
        }
        case int64_t{3}:
        case int64_t{39}:
        case int64_t{72}:
        case int64_t{73}:
        case int64_t{74}:
        case int64_t{96}:
        case int64_t{98}:
        case int64_t{107}:
        case int64_t{115}:
        case int64_t{122}:
        case int64_t{128}:
        case int64_t{136}:
        case int64_t{142}:
        case int64_t{144}:
        case int64_t{151}:
        {
          return (al_equal(al_nth(int64_t{1}, ins), int64_t{5}) &&
            al_is_int(al_nth(int64_t{2}, ins)) &&
            (al_nth(int64_t{2}, ins) < int64_t{0}));
        }
        case int64_t{148}:
        {
          return (al_equal(al_nth(int64_t{2}, ins), int64_t{5}) &&
            al_is_int(al_nth(int64_t{5}, ins)) &&
            (al_nth(int64_t{5}, ins) < int64_t{0}));
        }
        case int64_t{40}:
        case int64_t{42}:
        case int64_t{44}:
        case int64_t{187}:
        case int64_t{196}:
        case int64_t{197}:
        case int64_t{210}:
        case int64_t{120}:
        case int64_t{246}:
        case int64_t{247}:
        {
          const auto t4 = al_tail(al_tail(al_tail(al_tail(ins))));
          return (al_equal(al_nth(int64_t{2}, ins), int64_t{5}) &&
            al_is_pair(t4) &&
            al_is_int(al_head(t4)) &&
            (al_head(t4) < int64_t{0}));
        }
        case int64_t{41}:
        case int64_t{43}:
        case int64_t{45}:
        case int64_t{188}:
        case int64_t{190}:
        case int64_t{211}:
        case int64_t{248}:
        {
          const auto t4 = al_tail(al_tail(al_tail(al_tail(ins))));
          return (al_equal(al_nth(int64_t{1}, ins), int64_t{5}) &&
            al_is_pair(t4) &&
            al_is_int(al_head(t4)) &&
            (al_head(t4) < int64_t{0}));
        }
        default: break;
      }
    }
    return nullptr;
  }
}

/// Scan an emitted IR list for any negative `[rbp - k]` access to trigger 2-pass frameless fallback.
[[nodiscard]] AlVal xa_be_x64_ir_uses_neg_rbp_p(auto ir) {
  if (al_is_null(ir)) {
    return nullptr;
  } else if (al_truthy(xa_be_x64_chk_neg_rbp_p(al_head(ir)))) {
    return true;
  } else {
    return xa_be_x64_ir_uses_neg_rbp_p(al_tail(ir));
  }
}

/// Check whether `xs` begins with a valid `gs:[504]` stack guard covering `min-frame` bytes (fast 3-inst guard
/// only for frames <= 4096 B; frame-sized guard with verified size and matching skip target otherwise).
[[nodiscard]] AlVal xa_be_x64_chk_guard_at_p(auto xs, auto min_frame) {
  return al_and(
    al_is_pair(xs),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(al_tail(xs)),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(al_tail(al_tail(xs))),
            [&]() -> AlVal {
              return al_and(
                al_equal(al_head(xs), al_list(int64_t{70}, int64_t{11}, int64_t{504})),
                [&]() -> AlVal {
                  return al_or(
                    ((min_frame <= int64_t{4096}) &&
                      al_equal(al_nth(int64_t{1}, xs), al_list(int64_t{22}, int64_t{4}, int64_t{11})) &&
                      al_equal(al_nth(int64_t{2}, xs), al_list(int64_t{5}, "be", "rt_sb_stack_err"))),
                    [&]() -> AlVal {
                      return al_and(
                        al_equal(al_nth(int64_t{1}, xs), al_list(int64_t{28}, int64_t{11}, int64_t{11})),
                        [&]() -> AlVal {
                          return al_and(
                            al_is_pair(al_nth(int64_t{2}, xs)),
                            [&]() -> AlVal {
                              return al_and(
                                (al_head(al_nth(int64_t{2}, xs)) == int64_t{5}),
                                [&]() -> AlVal {
                                  return al_and(
                                    al_equal(al_nth(int64_t{1}, al_nth(int64_t{2}, xs)), "e"),
                                    [&]() -> AlVal {
                                      return al_and(
                                        al_is_pair(al_tail(al_tail(al_tail(xs)))),
                                        [&]() -> AlVal {
                                          return [&]() -> AlVal {
                                            const auto lok = al_nth(int64_t{2}, al_nth(int64_t{2}, xs));
                                            const auto r3 = al_tail(al_tail(al_tail(xs)));
                                            return al_or(
                                              (al_equal(al_head(r3), al_list(int64_t{7}, "rt_sb_stack_err")) &&
                                                al_is_pair(al_tail(r3)) &&
                                                al_equal(al_nth(int64_t{1}, r3), al_list(int64_t{0}, lok))),
                                              [&]() -> AlVal {
                                                return al_and(
                                                  al_is_pair(al_tail(r3)),
                                                  [&]() -> AlVal {
                                                    return al_and(
                                                      al_is_pair(al_tail(al_tail(r3))),
                                                      [&]() -> AlVal {
                                                        return al_and(
                                                          al_is_pair(al_tail(al_tail(al_tail(r3)))),
                                                          [&]() -> AlVal {
                                                            return al_and(
                                                              al_is_pair(al_tail(al_tail(al_tail(al_tail(r3))))),
                                                              [&]() -> AlVal {
                                                                return al_and(
                                                                  al_is_pair(al_head(r3)),
                                                                  [&]() -> AlVal {
                                                                    return al_and(
                                                                      (al_head(al_head(r3)) == int64_t{11}),
                                                                      [&]() -> AlVal {
                                                                        return al_and(
                                                                          al_equal(al_nth(int64_t{1}, al_head(r3)), int64_t{11}),
                                                                          [&]() -> AlVal {
                                                                            return al_and(
                                                                              [&]() -> AlVal {
                                                                                const auto imm = al_nth(int64_t{2}, al_head(r3));
                                                                                return (al_is_int(imm) && (!al_is_f64(imm)) && (imm > int64_t{4096}) && (imm >= min_frame));
                                                                              }(),
                                                                              [&]() -> AlVal {
                                                                                return (al_equal(al_nth(int64_t{1}, r3), al_list(int64_t{5}, "b", "rt_sb_stack_err")) &&
                                                                                  al_equal(al_nth(int64_t{2}, r3), al_list(int64_t{22}, int64_t{4}, int64_t{11})) &&
                                                                                  al_equal(al_nth(int64_t{3}, r3), al_list(int64_t{5}, "be", "rt_sb_stack_err")) &&
                                                                                  al_equal(al_nth(int64_t{4}, r3), al_list(int64_t{0}, lok)));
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
              );
            }
          );
        }
      );
    }
  );
}

/// Single-pass IR scanner verifying per-instruction syntax, stack guard presence, frame prologue,
/// push-i GC header, negative rbp usage, and local label definitions/references.
[[nodiscard]] AlVal xa_be_x64_chk_scan_loop(auto xs, auto idx, auto has_guard, auto has_push_rbp, auto has_mov_rbp, auto push_i_val, auto uses_neg_rbp, auto defined_lbls, auto ref_lbls, auto errs, auto min_frame) {
  if (al_is_null(xs)) {
    return al_list(
      has_guard,
      has_push_rbp,
      has_mov_rbp,
      push_i_val,
      defined_lbls,
      ref_lbls,
      errs,
      uses_neg_rbp
    );
  } else {
    const auto ins = al_head(xs);
    const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return int64_t{-1}; });
    const auto e1 = xa_be_x64_chk_one_inst(ins, idx, errs);
    const auto hg1 = al_or(has_guard, [&]() -> AlVal { return xa_be_x64_chk_guard_at_p(xs, min_frame); });
    const auto hpr = al_or(
      has_push_rbp,
      [&]() -> AlVal {
        return al_equal(ins, al_list(int64_t{18}, int64_t{5}));
      }
    );
    const auto hmr = al_or(
      has_mov_rbp,
      [&]() -> AlVal {
        return al_equal(ins, al_list(int64_t{1}, int64_t{5}, int64_t{4}));
      }
    );
    const auto unr = al_or(uses_neg_rbp, [&]() -> AlVal { return xa_be_x64_chk_neg_rbp_p(ins); });
    const auto piv = al_if((al_is_null(push_i_val) && (op == int64_t{20}) && al_is_pair(al_tail(ins))), [&]() { return al_nth(int64_t{1}, ins); }, [&]() { return push_i_val; });
    const auto dl1 = al_if((op == int64_t{0}), [&]() { return al_put(defined_lbls, al_nth(int64_t{1}, ins), true); }, [&]() { return defined_lbls; });
    const auto rl1 = [&]() -> AlVal {
      if ((op == int64_t{7}) || (op == int64_t{8})) {
        return al_cons(al_nth(int64_t{1}, ins), ref_lbls);
      } else if ((op == int64_t{5}) || (op == int64_t{6})) {
        return al_cons(al_nth(int64_t{2}, ins), ref_lbls);
      } else {
        return ref_lbls;
      }
    }();
    return xa_be_x64_chk_scan_loop(
      al_tail(xs),
      al_fx_add(idx, int64_t{1}),
      hg1,
      hpr,
      hmr,
      piv,
      unr,
      dl1,
      rl1,
      e1,
      min_frame
    );
  }
}

/// Verify that every numeric local branch target referenced in the IR has a matching label definition.
[[nodiscard]] AlVal xa_be_x64_chk_local_refs(auto refs, auto defined_lbls, auto errs) {
  if (al_is_null(refs)) {
    return errs;
  } else {
    const auto lbl = al_head(refs);
    if (al_is_int(lbl) && (!(al_has(defined_lbls, lbl)))) {
      return xa_be_x64_chk_local_refs(
        al_tail(refs),
        defined_lbls,
        al_cons(al_cat("undefined local numeric label: ", al_str(lbl)), errs)
      );
    } else {
      return xa_be_x64_chk_local_refs(al_tail(refs), defined_lbls, errs);
    }
  }
}

/// Run post-emission structural verification on a compiled x86-64 IR function with an explicit minimum guard size.
[[nodiscard]] AlVal xa_be_x64_check_ir_full(auto x86_ir_list, auto counted_p, auto n_gc_slots, auto noguard_p, auto min_frame) {
  const auto body = [&]() -> AlVal {
    if (al_is_pair(x86_ir_list) &&
      al_is_pair(al_head(x86_ir_list)) &&
      (al_equal(al_head(al_head(x86_ir_list)), int64_t{51}) ||
        al_equal(al_head(al_head(x86_ir_list)), int64_t{191}))) {
      return al_tail(x86_ir_list);
    } else {
      return x86_ir_list;
    }
  }();
  if (al_is_null(body) ||
    (!al_is_pair(al_head(body))) ||
    (!(al_equal(al_head(al_head(body)), int64_t{0})))) {
    return al_cons(nullptr, al_list("x86-ir-list must start with (0 fn-lbl)"));
  } else {
    const auto sr = xa_be_x64_chk_scan_loop(
      body,
      int64_t{0},
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      AlMap{},
      nullptr,
      nullptr,
      min_frame
    );
    const auto has_guard = al_nth(int64_t{0}, sr);
    const auto has_push = al_nth(int64_t{1}, sr);
    const auto has_mov = al_nth(int64_t{2}, sr);
    const auto push_i_val = al_nth(int64_t{3}, sr);
    const auto def_lbls = al_nth(int64_t{4}, sr);
    const auto ref_lbls = al_nth(int64_t{5}, sr);
    const auto e0 = al_nth(int64_t{6}, sr);
    const auto uses_neg_rbp = al_nth(int64_t{7}, sr);
    const auto e1 = al_if((al_truthy(noguard_p) || al_truthy(has_guard)), [&]() { return e0; }, [&]() { return al_cons("missing entry stack guard (gs:[504])", e0); });
    const auto e1b = al_if((al_truthy(uses_neg_rbp) && (!(al_truthy(has_push) && al_truthy(has_mov)))), [&]() { return al_cons("frameless function accesses negative [rbp-k] frame offset", e1); }, [&]() { return e1; });
    const auto e2 = [&]() -> AlVal {
      if (al_truthy(counted_p)) {
        if (!(al_truthy(has_push) && al_truthy(has_mov))) {
          return al_cons("counted frame missing push rbp; mov rbp, rsp", e1b);
        } else if (al_is_null(push_i_val) || (push_i_val < n_gc_slots)) {
          return al_cons("counted frame push-i header smaller than n-gc-slots", e1b);
        } else {
          return e1b;
        }
      } else {
        return e1b;
      }
    }();
    const auto e3 = xa_be_x64_chk_local_refs(ref_lbls, def_lbls, e2);
    const auto final_errs = al_reverse(e3);
    return al_cons(al_is_null(final_errs), final_errs);
  }
}

/// Run post-emission structural verification on a compiled x86-64 IR function (entry label,
/// stack guard, frameless safety, counted frame header >= n-gc-slots, and resolved local labels).
[[nodiscard]] AlVal xa_be_x64_check_ir_opts(auto x86_ir_list, auto counted_p, auto n_gc_slots, auto noguard_p) {
  return xa_be_x64_check_ir_full(x86_ir_list, counted_p, n_gc_slots, noguard_p, int64_t{0});
}

/// Value of the first push-i of a function's IR (its counted-frame header), or nil. At -O2 a header below n-gc-slots
/// is the xa-gcd-run prologue (running or floor count); the checker then only requires it to cover the saved roots.
[[nodiscard]] AlVal xa_be_x64_ir_first_pushi(auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_head(al_head(xs)) == int64_t{20}) {
    return al_nth(int64_t{1}, al_head(xs));
  } else {
    return xa_be_x64_ir_first_pushi(al_tail(xs));
  }
}

/// Run post-emission x86-64 IR verification with stack guard enforcement enabled.
[[nodiscard]] AlVal xa_be_x64_check_ir(auto x86_ir_list, auto counted_p, auto n_gc_slots) {
  return xa_be_x64_check_ir_opts(x86_ir_list, counted_p, n_gc_slots, nullptr);
}

/// True when a 64-bit `[rbp+off]` store is overwritten in straight-line safe code before any read, call, or branch.
// local
[[nodiscard]] AlVal xa_be_x64_up_dead_rbp_st_p(auto off, auto xs, int64_t fuel) {
  if (al_is_null(xs) || (fuel <= int64_t{0})) {
    return nullptr;
  } else {
    const auto x = al_head(xs);
    const auto op = al_head(x);
    if ((op == int64_t{0}) || (op == int64_t{51}) || (op == int64_t{191})) {
      return xa_be_x64_up_dead_rbp_st_p(off, al_tail(xs), al_fx_sub(fuel, int64_t{1}));
    } else if (((op == int64_t{3}) || (op == int64_t{142})) && (al_nth(int64_t{1}, x) == int64_t{5})) {
      const auto d = al_nth(int64_t{2}, x);
      if (d == off) {
        return true;
      } else if ((d >= al_fx_sub(off, int64_t{7})) && (d <= al_fx_add(off, int64_t{7}))) {
        return nullptr;
      } else {
        return xa_be_x64_up_dead_rbp_st_p(off, al_tail(xs), al_fx_sub(fuel, int64_t{1}));
      }
    } else if ((op == int64_t{2}) ||
      (op == int64_t{38}) ||
      (op == int64_t{135}) ||
      (op == int64_t{143}) ||
      (op == int64_t{245}) ||
      (op == int64_t{261})) {
      const auto rd = al_nth(int64_t{1}, x);
      const auto b = al_nth(int64_t{2}, x);
      const auto d = al_nth(int64_t{3}, x);
      if ((rd == int64_t{4}) ||
        (rd == int64_t{5}) ||
        (b == int64_t{4}) ||
        ((b == int64_t{5}) &&
          (d >= al_fx_sub(off, int64_t{7})) &&
          (d <= al_fx_add(off, int64_t{7})))) {
        return nullptr;
      } else {
        return xa_be_x64_up_dead_rbp_st_p(off, al_tail(xs), al_fx_sub(fuel, int64_t{1}));
      }
    } else if ((op == int64_t{14}) &&
      (!(al_nth(int64_t{1}, x) == int64_t{4})) &&
      (!(al_nth(int64_t{1}, x) == int64_t{5})) &&
      (!(al_nth(int64_t{2}, x) == int64_t{5})) &&
      (!(al_nth(int64_t{2}, x) == int64_t{4}))) {
      return xa_be_x64_up_dead_rbp_st_p(off, al_tail(xs), al_fx_sub(fuel, int64_t{1}));
    } else if (al_truthy([&]() -> AlVal {
      const auto xar_case_k = op;
      if (al_is_int(xar_case_k)) {
        switch (al_int(xar_case_k)) {
          case int64_t{1}:
          case int64_t{4}:
          case int64_t{15}:
          case int64_t{16}:
          case int64_t{56}:
          case int64_t{70}:
          case int64_t{163}:
          case int64_t{11}:
          case int64_t{12}:
          case int64_t{23}:
          case int64_t{24}:
          case int64_t{25}:
          case int64_t{26}:
          case int64_t{27}:
          case int64_t{31}:
          case int64_t{32}:
          case int64_t{33}:
          case int64_t{34}:
          case int64_t{35}:
          case int64_t{36}:
          case int64_t{37}:
          case int64_t{61}:
          case int64_t{62}:
          case int64_t{69}:
          case int64_t{77}:
          case int64_t{78}:
          case int64_t{137}:
          case int64_t{138}:
          case int64_t{139}:
          case int64_t{141}:
          case int64_t{183}:
          case int64_t{189}:
          case int64_t{207}:
          {
            return ((!(al_nth(int64_t{1}, x) == int64_t{4})) && (!(al_nth(int64_t{1}, x) == int64_t{5})));
          }
          case int64_t{40}:
          case int64_t{42}:
          case int64_t{44}:
          case int64_t{120}:
          case int64_t{148}:
          case int64_t{187}:
          {
            return ((!(al_nth(int64_t{1}, x) == int64_t{4})) &&
              (!(al_nth(int64_t{1}, x) == int64_t{5})) &&
              (!(al_nth(int64_t{2}, x) == int64_t{4})) &&
              (!(al_nth(int64_t{2}, x) == int64_t{5})) &&
              (!(al_nth(int64_t{3}, x) == int64_t{4})) &&
              (!(al_nth(int64_t{3}, x) == int64_t{5})));
          }
          case int64_t{76}:
          case int64_t{140}:
          case int64_t{145}:
          {
            return ((!(al_nth(int64_t{2}, x) == int64_t{4})) && (!(al_nth(int64_t{2}, x) == int64_t{5})));
          }
          case int64_t{10}:
          case int64_t{13}:
          case int64_t{22}:
          case int64_t{28}:
          case int64_t{263}:
          {
            return true;
          }
          default: break;
        }
      }
      return nullptr;
    }())) {
      return xa_be_x64_up_dead_rbp_st_p(off, al_tail(xs), al_fx_sub(fuel, int64_t{1}));
    } else {
      return nullptr;
    }
  }
}

/// Filter `kslot-m` across a direct call, keeping only `[rbp-8]` frame counts and nil (`7`) GC-slot constants.
// local
[[nodiscard]] AlVal xa_be_x64_up_keep_call_ks(auto ks, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else if ((al_head(al_head(ks)) == int64_t{-8}) || al_equal(al_tail(al_head(ks)), int64_t{7})) {
    return xa_be_x64_up_keep_call_ks(al_tail(ks), al_cons(al_head(ks), acc));
  } else {
    return xa_be_x64_up_keep_call_ks(al_tail(ks), acc);
  }
}

/// True when flag-preserving `ins1` (`mov-rr`/`mov-ri`/`lea-rm`) is independent of `cmp`/`test` `ins` inputs.
// local
[[nodiscard]] AlVal xa_be_x64_up_cmp_indep_p(auto ins, auto ins1) {
  const auto op = al_head(ins);
  const auto op1 = al_head(ins1);
  return al_and(
    ((op == int64_t{10}) ||
      (op == int64_t{13}) ||
      (op == int64_t{22}) ||
      (op == int64_t{28}) ||
      (op == int64_t{263})),
    [&]() -> AlVal {
      return al_and(
        ((op1 == int64_t{1}) || (op1 == int64_t{4}) || (op1 == int64_t{14})),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto d = al_nth(int64_t{1}, ins1);
            return ((!(d == int64_t{4})) &&
              (!(d == int64_t{5})) &&
              (!(d == al_nth(int64_t{1}, ins))) &&
              ((op == int64_t{10}) || (op == int64_t{13}) || (!(d == al_nth(int64_t{2}, ins)))));
          }();
        }
      );
    }
  );
}

/// Single GPR destination of a frame-preserving op (not writing `rbp` or frame memory), -1 if pure/no-GPR-write, -2 else.
// local
[[nodiscard]] AlVal xa_be_x64_up_safe_def(auto ins, auto op) {
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{5}:
      case int64_t{6}:
      case int64_t{10}:
      case int64_t{13}:
      case int64_t{22}:
      case int64_t{28}:
      case int64_t{263}:
      case int64_t{50}:
      case int64_t{51}:
      case int64_t{191}:
      case int64_t{150}:
      {
        return int64_t{-1};
      }
      case int64_t{1}:
      case int64_t{2}:
      case int64_t{4}:
      case int64_t{11}:
      case int64_t{12}:
      case int64_t{15}:
      case int64_t{16}:
      case int64_t{23}:
      case int64_t{24}:
      case int64_t{25}:
      case int64_t{26}:
      case int64_t{27}:
      case int64_t{31}:
      case int64_t{32}:
      case int64_t{33}:
      case int64_t{34}:
      case int64_t{35}:
      case int64_t{36}:
      case int64_t{37}:
      case int64_t{38}:
      case int64_t{56}:
      case int64_t{61}:
      case int64_t{62}:
      case int64_t{69}:
      case int64_t{70}:
      case int64_t{77}:
      case int64_t{78}:
      case int64_t{135}:
      case int64_t{137}:
      case int64_t{138}:
      case int64_t{139}:
      case int64_t{141}:
      case int64_t{143}:
      case int64_t{163}:
      case int64_t{183}:
      case int64_t{189}:
      case int64_t{207}:
      case int64_t{245}:
      case int64_t{261}:
      {
        const auto d = al_nth(int64_t{1}, ins);
        if (d == int64_t{5}) {
          return int64_t{-2};
        } else {
          return d;
        }
      }
      case int64_t{14}:
      {
        const auto d = al_nth(int64_t{1}, ins);
        if ((d == int64_t{5}) || (al_nth(int64_t{2}, ins) == int64_t{5})) {
          return int64_t{-2};
        } else {
          return d;
        }
      }
      case int64_t{40}:
      case int64_t{42}:
      case int64_t{44}:
      case int64_t{120}:
      case int64_t{148}:
      case int64_t{187}:
      {
        const auto d = al_nth(int64_t{1}, ins);
        if ((d == int64_t{5}) ||
          (al_nth(int64_t{2}, ins) == int64_t{5}) ||
          (al_nth(int64_t{3}, ins) == int64_t{5})) {
          return int64_t{-2};
        } else {
          return d;
        }
      }
      case int64_t{76}:
      case int64_t{140}:
      case int64_t{145}:
      {
        const auto d = al_nth(int64_t{2}, ins);
        if (d == int64_t{5}) {
          return int64_t{-2};
        } else {
          return d;
        }
      }
      default: break;
    }
  }
  return int64_t{-2};
}

/// Update straight-line constant-slot map `ks` after emitting `ins`, invalidating conservatively on writes to rbp/frame.
// local
[[nodiscard]] AlVal xa_be_x64_up_next_ks(auto ins, auto op, auto smin, auto ks, auto acc) {
  if (smin == int64_t{0}) {
    return nullptr;
  } else if ((op == int64_t{0}) ||
    (op == int64_t{7}) ||
    (op == int64_t{8}) ||
    (op == int64_t{21}) ||
    (op == int64_t{59}) ||
    (op == int64_t{60})) {
    return nullptr;
  } else if (op == int64_t{9}) {
    if (al_is_null(ks)) {
      return nullptr;
    } else {
      return xa_be_x64_up_keep_call_ks(ks, nullptr);
    }
  } else if ((op == int64_t{20}) &&
    al_is_pair(acc) &&
    al_equal(al_head(acc), sexp(int64_t{1}, int64_t{5}, int64_t{4}))) {
    return al_list(al_cons(int64_t{-8}, al_nth(int64_t{1}, ins)));
  } else if ((op == int64_t{3}) && (al_nth(int64_t{1}, ins) == int64_t{5})) {
    if (al_is_null(ks)) {
      return nullptr;
    } else {
      return xa_be_x64_peep_al_del_slot_overlap(al_nth(int64_t{2}, ins), int64_t{8}, ks, nullptr);
    }
  } else if ((op == int64_t{142}) && (al_nth(int64_t{1}, ins) == int64_t{5})) {
    const auto off = al_nth(int64_t{2}, ins);
    if ((off == int64_t{-8}) || ((off < int64_t{-8}) && (off >= smin))) {
      return al_cons(al_cons(off, al_nth(int64_t{3}, ins)), al_if(al_is_null(ks), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_slot_overlap(off, int64_t{8}, ks, nullptr); }));
    } else {
      return nullptr;
    }
  } else if (xa_be_x64_up_safe_def(ins, op) >= int64_t{-1}) {
    return ks;
  } else {
    return nullptr;
  }
}

/// Update straight-line `[rbp+off] -> reg` cache `sm` after emitting `ins`.
// local
[[nodiscard]] AlVal xa_be_x64_up_next_sm(auto ins, auto op, auto smin, auto sm) {
  if (smin == int64_t{0}) {
    return nullptr;
  } else if ((op == int64_t{3}) && (al_nth(int64_t{1}, ins) == int64_t{5})) {
    const auto off = al_nth(int64_t{2}, ins);
    const auto r = al_nth(int64_t{3}, ins);
    const auto sm0 = al_if(al_is_null(sm), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_slot_overlap(off, int64_t{8}, sm, nullptr); });
    if ((off < int64_t{-8}) && (off >= smin) && (!(r == int64_t{4})) && (!(r == int64_t{5}))) {
      return al_cons(al_cons(off, r), sm0);
    } else {
      return sm0;
    }
  } else if ((op == int64_t{142}) && (al_nth(int64_t{1}, ins) == int64_t{5})) {
    if (al_is_null(sm)) {
      return nullptr;
    } else {
      return xa_be_x64_peep_al_del_slot_overlap(al_nth(int64_t{2}, ins), int64_t{8}, sm, nullptr);
    }
  } else if ((op == int64_t{2}) &&
    (al_nth(int64_t{2}, ins) == int64_t{5}) &&
    (al_nth(int64_t{3}, ins) < int64_t{-8}) &&
    (al_nth(int64_t{3}, ins) >= smin) &&
    (!(al_nth(int64_t{1}, ins) == int64_t{4})) &&
    (!(al_nth(int64_t{1}, ins) == int64_t{5}))) {
    const auto d = al_nth(int64_t{1}, ins);
    const auto off = al_nth(int64_t{3}, ins);
    const auto sm0 = [&]() -> AlVal {
      if (al_is_null(sm)) {
        return nullptr;
      } else {
        return xa_be_x64_peep_al_del_slot_reg(
          d,
          xa_be_x64_peep_al_del_slot_overlap(off, int64_t{8}, sm, nullptr),
          nullptr
        );
      }
    }();
    return al_cons(al_cons(off, d), sm0);
  } else {
    const auto sd = xa_be_x64_up_safe_def(ins, op);
    if (sd == int64_t{-1}) {
      return sm;
    } else if (sd >= int64_t{0}) {
      if (al_is_null(sm)) {
        return nullptr;
      } else {
        return xa_be_x64_peep_al_del_slot_reg(sd, sm, nullptr);
      }
    } else {
      return nullptr;
    }
  }
}

/// True when any instruction in `xs` escapes a frame address at or above `esc-lim` (0 rejects any `rbp`/`rsp` escape).
// local
[[nodiscard]] AlVal xa_be_x64_up_esc_rbp_p(auto xs, auto esc_lim) {
  if (al_is_null(xs)) {
    return nullptr;
  } else {
    const auto x = al_head(xs);
    const auto op = al_head(x);
    if (((op == int64_t{14}) &&
        ((al_nth(int64_t{2}, x) == int64_t{4}) ||
          ((al_nth(int64_t{2}, x) == int64_t{5}) &&
            ((esc_lim >= int64_t{0}) ||
              (!(al_is_int(al_nth(int64_t{3}, x)))) ||
              (al_nth(int64_t{3}, x) >= esc_lim))))) ||
      ((op == int64_t{148}) &&
        ((al_nth(int64_t{2}, x) == int64_t{5}) ||
          (al_nth(int64_t{3}, x) == int64_t{5}) ||
          (al_nth(int64_t{2}, x) == int64_t{4}))) ||
      ((op == int64_t{1}) &&
        (((al_nth(int64_t{2}, x) == int64_t{5}) && (!(al_nth(int64_t{1}, x) == int64_t{4}))) ||
          ((al_nth(int64_t{2}, x) == int64_t{4}) && (!(al_nth(int64_t{1}, x) == int64_t{5})))))) {
      return true;
    } else {
      return xa_be_x64_up_esc_rbp_p(al_tail(xs), esc_lim);
    }
  }
}

/// Final single-pass microarch cleanup: dead `[rbp+off]` stores, dup const slots, slot->reg reload forward, copy-chain
/// break, branch-over-jmp inversion, fallthrough jmp deletion, and `cmp`/`test`+`jcc` macro-fusion adjacency.
// local
[[nodiscard]] AlVal xa_be_x64_up_walk(auto xs, auto smin, auto ks, auto sm, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto r1 = al_tail(xs);
    if ((smin < int64_t{0}) &&
      ((op == int64_t{142}) || (op == int64_t{3})) &&
      (al_nth(int64_t{1}, ins) == int64_t{5}) &&
      al_truthy([&]() -> AlVal {
        const auto off = al_nth(int64_t{2}, ins);
        return al_and(
          (off < int64_t{-8}),
          [&]() -> AlVal {
            return al_and(
              (off >= smin),
              [&]() -> AlVal {
                return al_and(
                  ((off & int64_t{7}) == int64_t{0}),
                  [&]() -> AlVal {
                    return xa_be_x64_up_dead_rbp_st_p(off, r1, int64_t{16});
                  }
                );
              }
            );
          }
        );
      }())) {
      return xa_be_x64_up_walk(
        r1,
        smin,
        al_if(al_is_null(ks), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_slot_overlap(al_nth(int64_t{2}, ins), int64_t{8}, ks, nullptr); }),
        al_if(al_is_null(sm), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_slot_overlap(al_nth(int64_t{2}, ins), int64_t{8}, sm, nullptr); }),
        acc
      );
    } else if ((smin < int64_t{0}) &&
      (op == int64_t{142}) &&
      (al_nth(int64_t{1}, ins) == int64_t{5}) &&
      (!al_is_null(ks)) &&
      al_truthy([&]() -> AlVal {
        const auto off = al_nth(int64_t{2}, ins);
        return (((off == int64_t{-8}) || ((off < int64_t{-8}) && (off >= smin))) &&
          al_equal(xa_be_x64_peep_al_get(off, ks), al_nth(int64_t{3}, ins)));
      }())) {
      return xa_be_x64_up_walk(r1, smin, ks, sm, acc);
    } else if ((smin < int64_t{0}) &&
      (op == int64_t{2}) &&
      (al_nth(int64_t{2}, ins) == int64_t{5}) &&
      (al_nth(int64_t{3}, ins) < int64_t{-8}) &&
      (al_nth(int64_t{3}, ins) >= smin) &&
      (!(al_nth(int64_t{1}, ins) == int64_t{4})) &&
      (!(al_nth(int64_t{1}, ins) == int64_t{5})) &&
      (((!al_is_null(ks)) && al_is_int(xa_be_x64_peep_al_get(al_nth(int64_t{3}, ins), ks))) ||
        ((!al_is_null(sm)) && (!(al_is_null(xa_be_x64_peep_al_get(al_nth(int64_t{3}, ins), sm))))))) {
      const auto d = al_nth(int64_t{1}, ins);
      const auto off = al_nth(int64_t{3}, ins);
      const auto kv = al_if(al_is_null(ks), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_get(off, ks); });
      const auto sr = al_if(al_is_int(kv), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_get(off, sm); });
      if (al_is_int(kv)) {
        return xa_be_x64_up_walk(
          r1,
          smin,
          ks,
          al_if(al_is_null(sm), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_slot_reg(d, sm, nullptr); }),
          al_cons(al_list(int64_t{4}, d, kv), acc)
        );
      } else if (sr == d) {
        return xa_be_x64_up_walk(r1, smin, ks, sm, acc);
      } else {
        return xa_be_x64_up_walk(
          r1,
          smin,
          ks,
          al_if(al_is_null(sm), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_slot_reg(d, sm, nullptr); }),
          al_cons(al_list(int64_t{1}, d, sr), acc)
        );
      }
    } else if ((op == int64_t{1}) &&
      (!(al_nth(int64_t{1}, ins) == int64_t{4})) &&
      (!(al_nth(int64_t{1}, ins) == int64_t{5})) &&
      (!(al_nth(int64_t{2}, ins) == int64_t{4})) &&
      (!(al_nth(int64_t{2}, ins) == int64_t{5})) &&
      (!(al_nth(int64_t{1}, ins) == al_nth(int64_t{2}, ins))) &&
      al_is_pair(r1) &&
      (al_head(al_head(r1)) == int64_t{1}) &&
      (al_nth(int64_t{2}, al_head(r1)) == al_nth(int64_t{1}, ins)) &&
      (!(al_nth(int64_t{1}, al_head(r1)) == int64_t{4})) &&
      (!(al_nth(int64_t{1}, al_head(r1)) == int64_t{5})) &&
      (!(al_nth(int64_t{1}, al_head(r1)) == al_nth(int64_t{2}, ins)))) {
      const auto m2 = al_list(int64_t{1}, al_nth(int64_t{1}, al_head(r1)), al_nth(int64_t{2}, ins));
      const auto sm1 = xa_be_x64_up_next_sm(
        m2,
        int64_t{1},
        smin,
        xa_be_x64_up_next_sm(ins, int64_t{1}, smin, sm)
      );
      return xa_be_x64_up_walk(al_tail(r1), smin, ks, sm1, al_cons(m2, al_cons(ins, acc)));
    } else if (((op == int64_t{5}) || (op == int64_t{6})) &&
      al_truthy(xa_be_x64_invertible_cc_p(al_nth(int64_t{1}, ins))) &&
      al_is_pair(r1) &&
      (al_head(al_head(r1)) == int64_t{7}) &&
      al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, al_head(r1)))) &&
      al_is_pair(al_tail(r1)) &&
      (al_head(al_head(al_tail(r1))) == int64_t{0}) &&
      al_equal(al_nth(int64_t{1}, al_head(al_tail(r1))), al_nth(int64_t{2}, ins))) {
      return xa_be_x64_up_walk(
        al_tail(r1),
        smin,
        ks,
        sm,
        al_cons(al_list(
          int64_t{5},
          xa_be_x64_invert_cc(al_nth(int64_t{1}, ins)),
          al_nth(int64_t{1}, al_head(r1))
        ), acc)
      );
    } else if ((op == int64_t{7}) &&
      al_is_pair(r1) &&
      (al_head(al_head(r1)) == int64_t{0}) &&
      al_equal(al_nth(int64_t{1}, al_head(r1)), al_nth(int64_t{1}, ins))) {
      return xa_be_x64_up_walk(r1, smin, ks, sm, acc);
    } else if (al_is_pair(r1) &&
      al_is_pair(al_tail(r1)) &&
      ((al_head(al_head(al_tail(r1))) == int64_t{5}) ||
        (al_head(al_head(al_tail(r1))) == int64_t{6})) &&
      al_truthy(xa_be_x64_up_cmp_indep_p(ins, al_head(r1)))) {
      const auto ks1 = xa_be_x64_up_next_ks(al_head(r1), al_head(al_head(r1)), smin, ks, acc);
      const auto sm1 = xa_be_x64_up_next_sm(al_head(r1), al_head(al_head(r1)), smin, sm);
      return xa_be_x64_up_walk(
        al_tail(al_tail(r1)),
        smin,
        ks1,
        sm1,
        al_cons(al_head(al_tail(r1)), al_cons(ins, al_cons(al_head(r1), acc)))
      );
    } else {
      return xa_be_x64_up_walk(
        r1,
        smin,
        xa_be_x64_up_next_ks(ins, op, smin, ks, acc),
        xa_be_x64_up_next_sm(ins, op, smin, sm),
        al_cons(ins, acc)
      );
    }
  }
}

/// True when `xs` contains a `(23/24 r _); (5/6 "o" _); (1 _ r)` overflow-copy candidate (0-alloc prescan).
// local
[[nodiscard]] AlVal xa_be_x64_ovf_has_jo_p(auto xs) {
  if (al_is_null(xs) || al_is_null(al_tail(xs)) || al_is_null(al_tail(al_tail(xs)))) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto x = al_head(xs);
    const auto y = al_head(al_tail(xs));
    const auto z = al_nth(int64_t{2}, xs);
    return (((al_head(x) == int64_t{23}) || (al_head(x) == int64_t{24})) &&
      ((al_head(y) == int64_t{5}) || (al_head(y) == int64_t{6})) &&
      al_equal(al_nth(int64_t{1}, y), "o") &&
      (al_head(z) == int64_t{1}) &&
      (al_nth(int64_t{2}, z) == al_nth(int64_t{1}, x)));
  }())) {
    return true;
  } else {
    return xa_be_x64_ovf_has_jo_p(al_tail(xs));
  }
}

/// True when caller-saved GPR `r` is proven dead along straight-line `xs` (clobbered, overwritten, or dead in `ret-mask` at `ret`).
// local
[[nodiscard]] AlVal xa_be_x64_ovf_dead_p(auto r, auto xs, auto lt_m, auto call_arity_m, auto ret_mask, int64_t fuel) {
  if (al_is_null(xs) || (fuel <= int64_t{0})) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto rb = al_shl(int64_t{1}, r);
    if ((op == int64_t{0}) || (op == int64_t{51}) || (op == int64_t{191})) {
      return xa_be_x64_ovf_dead_p(
        r,
        al_tail(xs),
        lt_m,
        call_arity_m,
        ret_mask,
        al_fx_sub(fuel, int64_t{1})
      );
    } else if (op == int64_t{21}) {
      return ((ret_mask & rb) == int64_t{0});
    } else if (op == int64_t{9}) {
      return ((xa_be_x64_lv_call_use_mask(al_nth(int64_t{1}, ins), call_arity_m) & rb) == int64_t{0});
    } else if (((op == int64_t{7}) || (op == int64_t{8})) && al_has(lt_m, al_nth(int64_t{1}, ins))) {
      return xa_be_x64_ovf_dead_p(
        r,
        al_get(lt_m, al_nth(int64_t{1}, ins)),
        lt_m,
        call_arity_m,
        ret_mask,
        al_fx_sub(fuel, int64_t{1})
      );
    } else if ((((op == int64_t{4}) || (op == int64_t{15}) || (op == int64_t{16}) || (op == int64_t{70})) &&
        (al_nth(int64_t{1}, ins) == r)) ||
      (((op == int64_t{27}) || (op == int64_t{163})) &&
        (al_nth(int64_t{1}, ins) == r) &&
        (al_nth(int64_t{2}, ins) == r)) ||
      (((op == int64_t{1}) ||
          (op == int64_t{2}) ||
          (op == int64_t{14}) ||
          (op == int64_t{38}) ||
          (op == int64_t{135}) ||
          (op == int64_t{143}) ||
          (op == int64_t{245}) ||
          (op == int64_t{261})) &&
        (al_nth(int64_t{1}, ins) == r) &&
        (!(al_nth(int64_t{2}, ins) == r)))) {
      return true;
    } else if (al_equal(ins, sexp(int64_t{1}, int64_t{4}, int64_t{5})) ||
      al_equal(ins, sexp(int64_t{19}, int64_t{5})) ||
      al_equal(ins, sexp(int64_t{150}, int64_t{224}, int64_t{0})) ||
      al_truthy([&]() -> AlVal {
        const auto mw = xa_be_x64_lv_straight_rw_mask(ins);
        return ((mw >= int64_t{0}) && ((mw & rb) == int64_t{0}));
      }())) {
      return xa_be_x64_ovf_dead_p(
        r,
        al_tail(xs),
        lt_m,
        call_arity_m,
        ret_mask,
        al_fx_sub(fuel, int64_t{1})
      );
    } else {
      return nullptr;
    }
  }
}

/// Match `(1 r a); mid[0..6]; (23/24 r b); (5/6 "o" L_slow); (1 dst r)` where `dst` is `a` (or `b` for `add`) and `r` is
/// dead on all exits, returning `(list rev-mid new-alu undo-alu L_slow rest)` or nil.
// local
[[nodiscard]] AlVal xa_be_x64_ovf_match(auto r, auto a, auto xs, auto lt_m, auto call_arity_m, auto ret_mask, int64_t fuel, auto mid) {
  if (al_is_null(xs)) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto r1 = al_tail(xs);
    if (((op == int64_t{23}) || (op == int64_t{24})) &&
      (al_nth(int64_t{1}, ins) == r) &&
      al_is_pair(r1) &&
      al_is_pair(al_tail(r1)) &&
      al_truthy([&]() -> AlVal {
        const auto b = al_nth(int64_t{2}, ins);
        const auto jo = al_head(r1);
        const auto mv = al_head(al_tail(r1));
        return al_and(
          (!(b == r)),
          [&]() -> AlVal {
            return al_and(
              (!(b == a)),
              [&]() -> AlVal {
                return al_and(
                  (!(b == int64_t{4})),
                  [&]() -> AlVal {
                    return al_and(
                      (!(b == int64_t{5})),
                      [&]() -> AlVal {
                        return al_and(
                          ((al_head(jo) == int64_t{5}) || (al_head(jo) == int64_t{6})),
                          [&]() -> AlVal {
                            return al_and(
                              al_equal(al_nth(int64_t{1}, jo), "o"),
                              [&]() -> AlVal {
                                return al_and(
                                  al_has(lt_m, al_nth(int64_t{2}, jo)),
                                  [&]() -> AlVal {
                                    return al_and(
                                      (al_head(mv) == int64_t{1}),
                                      [&]() -> AlVal {
                                        return al_and(
                                          (al_nth(int64_t{2}, mv) == r),
                                          [&]() -> AlVal {
                                            return [&]() -> AlVal {
                                              const auto dst = al_nth(int64_t{1}, mv);
                                              const auto lslow = al_nth(int64_t{2}, jo);
                                              return al_and(
                                                ((dst == a) || ((op == int64_t{23}) && (dst == b))),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    xa_be_x64_ovf_dead_p(r, al_get(lt_m, lslow), lt_m, call_arity_m, ret_mask, int64_t{16}),
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        xa_be_x64_pp_flags_dead_p(al_get(lt_m, lslow), int64_t{16}),
                                                        [&]() -> AlVal {
                                                          return xa_be_x64_ovf_dead_p(r, al_tail(al_tail(r1)), lt_m, call_arity_m, ret_mask, int64_t{16});
                                                        }
                                                      );
                                                    }
                                                  );
                                                }
                                              );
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
                );
              }
            );
          }
        );
      }())) {
      const auto b = al_nth(int64_t{2}, ins);
      const auto jo = al_head(r1);
      const auto dst = al_nth(int64_t{1}, al_head(al_tail(r1)));
      const auto oth = al_if((dst == a), [&]() { return b; }, [&]() { return a; });
      return al_list(
        mid,
        al_list(op, dst, oth),
        al_list(((op == int64_t{23}) ? int64_t{24} : int64_t{23}), dst, oth),
        al_nth(int64_t{2}, jo),
        al_tail(al_tail(r1))
      );
    } else if (fuel <= int64_t{0}) {
      return nullptr;
    } else if (((op == int64_t{5}) || (op == int64_t{6})) &&
      al_has(lt_m, al_nth(int64_t{2}, ins)) &&
      al_truthy(xa_be_x64_ovf_dead_p(
        r,
        al_get(lt_m, al_nth(int64_t{2}, ins)),
        lt_m,
        call_arity_m,
        ret_mask,
        int64_t{16}
      ))) {
      return xa_be_x64_ovf_match(
        r,
        a,
        r1,
        lt_m,
        call_arity_m,
        ret_mask,
        al_fx_sub(fuel, int64_t{1}),
        al_cons(ins, mid)
      );
    } else if ((((op == int64_t{1}) ||
          (op == int64_t{4}) ||
          (op == int64_t{14}) ||
          (op == int64_t{25}) ||
          (op == int64_t{26}) ||
          (op == int64_t{27}) ||
          (op == int64_t{31}) ||
          (op == int64_t{32}) ||
          (op == int64_t{33})) &&
        (!(al_nth(int64_t{1}, ins) == r)) &&
        (!(al_nth(int64_t{1}, ins) == a)) &&
        ((op == int64_t{4}) ||
          (op == int64_t{31}) ||
          (op == int64_t{32}) ||
          (op == int64_t{33}) ||
          (!(al_nth(int64_t{2}, ins) == r)))) ||
      (((op == int64_t{10}) || (op == int64_t{13})) && (!(al_nth(int64_t{1}, ins) == r))) ||
      (((op == int64_t{22}) || (op == int64_t{28}) || (op == int64_t{263})) &&
        (!(al_nth(int64_t{1}, ins) == r)) &&
        (!(al_nth(int64_t{2}, ins) == r)))) {
      return xa_be_x64_ovf_match(
        r,
        a,
        r1,
        lt_m,
        call_arity_m,
        ret_mask,
        al_fx_sub(fuel, int64_t{1}),
        al_cons(ins, mid)
      );
    } else {
      return nullptr;
    }
  }
}

/// Walk `xs` rewriting checked `add`/`sub`+`jo`+`mov` sequences in place with cold 2-insn undo stubs appended at the tail.
// local
[[nodiscard]] AlVal xa_be_x64_ovf_walk(auto xs, auto lt_m, auto call_arity_m, auto ret_mask, auto pfx, auto nx, auto acc, auto stubs) {
  if (al_is_null(xs)) {
    if (al_is_null(stubs)) {
      return al_reverse(acc);
    } else {
      return xa_rev_prepend(acc, al_reverse(stubs));
    }
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if ((op == int64_t{1}) &&
      al_truthy([&]() -> AlVal {
        const auto r = al_nth(int64_t{1}, ins);
        const auto a = al_nth(int64_t{2}, ins);
        return ((!(r == a)) &&
          ((int64_t{61496} & al_shl(int64_t{1}, r)) == int64_t{0}) &&
          (!(a == int64_t{4})) &&
          (!(a == int64_t{5})));
      }())) {
      const auto m = xa_be_x64_ovf_match(
        al_nth(int64_t{1}, ins),
        al_nth(int64_t{2}, ins),
        al_tail(xs),
        lt_m,
        call_arity_m,
        ret_mask,
        int64_t{6},
        nullptr
      );
      if (al_is_null(m)) {
        return xa_be_x64_ovf_walk(
          al_tail(xs),
          lt_m,
          call_arity_m,
          ret_mask,
          pfx,
          nx,
          al_cons(ins, acc),
          stubs
        );
      } else {
        const auto ulbl = al_cat(pfx, al_str(nx));
        return xa_be_x64_ovf_walk(
          al_nth(int64_t{4}, m),
          lt_m,
          call_arity_m,
          ret_mask,
          pfx,
          al_fx_add(nx, int64_t{1}),
          al_cons(al_list(int64_t{5}, "o", ulbl), al_cons(al_nth(int64_t{1}, m), xa_append_fast(al_nth(int64_t{0}, m), acc))),
          al_cons(al_list(int64_t{7}, al_nth(int64_t{3}, m)), al_cons(al_nth(int64_t{2}, m), al_cons(al_list(int64_t{0}, ulbl), stubs)))
        );
      }
    } else {
      return xa_be_x64_ovf_walk(
        al_tail(xs),
        lt_m,
        call_arity_m,
        ret_mask,
        pfx,
        nx,
        al_cons(ins, acc),
        stubs
      );
    }
  }
}

/// True when IR `xs` writes or reads TC MV lanes (`gs:[216]`/`gs:[224]`), matching `xa-be-x64-lv-split`.
// local
[[nodiscard]] AlVal xa_be_x64_ovf_has_mv_p(auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (((op == int64_t{71}) &&
        ((al_nth(int64_t{1}, ins) == int64_t{216}) || (al_nth(int64_t{1}, ins) == int64_t{224}))) ||
      ((op == int64_t{70}) && (al_nth(int64_t{2}, ins) == int64_t{224}))) {
      return true;
    } else {
      return xa_be_x64_ovf_has_mv_p(al_tail(xs));
    }
  }
}

/// Collapse checked fixnum `add`/`sub` copy-around-overflow (`mov t,a; ...; add/sub t,b; jo L; mov dst,t`) into
/// in-place `add/sub dst,other; jo L_undo` with a cold 2-insn exact modular undo stub `(sub/add dst,other; jmp L)`.
[[nodiscard]] AlVal xa_be_x64_ovf_undo(auto ir, auto call_arity_m, auto mv_ret_p) {
  if (al_is_null(ir) ||
    (!(al_head(al_head(ir)) == int64_t{0})) ||
    (!(al_is_str(al_nth(int64_t{1}, al_head(ir))))) ||
    (!al_truthy(xa_be_x64_ovf_has_jo_p(ir)))) {
    return ir;
  } else {
    const auto rm = ((al_truthy(mv_ret_p) || al_truthy(xa_be_x64_ovf_has_mv_p(ir))) ? int64_t{61759} : int64_t{61497});
    return xa_be_x64_ovf_walk(
      ir,
      xa_be_x64_pp_lbl_tails(ir, AlMap{}),
      call_arity_m,
      rm,
      al_cat(".Lovf_", al_nth(int64_t{1}, al_head(ir)), "_"),
      int64_t{0},
      nullptr,
      nullptr
    );
  }
}

/// Run final microarchitectural polish over a compiled x86-64 function IR (guarded or raw).
[[nodiscard]] AlVal xa_be_x64_uarch_post(auto ir, auto fr, auto has_fp_get_p) {
  if (al_is_null(ir)) {
    return ir;
  } else {
    const auto ct = ((!al_is_null(xa_be_x64_fr_counted_p(fr))) &&
      (!(al_equal(xa_be_x64_fr_counted_p(fr), int64_t{0}))));
    const auto al_p = (xa_be_x64_fr_alloca_base(fr) < int64_t{0});
    const auto st_top = al_if(al_truthy(ct), [&]() { return al_fx_sub(int64_t{-8}, al_fx_mul(int64_t{8}, xa_be_x64_fr_stage_start(fr))); }, [&]() { return int64_t{0}; });
    const auto esc_lim = [&]() -> AlVal {
      if (al_truthy(has_fp_get_p)) {
        return int64_t{0};
      } else if (al_truthy(ct)) {
        if (al_truthy(al_p)) {
          return xa_air_ra_max2(st_top, xa_be_x64_fr_tmp3(fr));
        } else {
          return st_top;
        }
      } else if (al_truthy(al_p)) {
        return xa_be_x64_fr_tmp3(fr);
      } else {
        return int64_t{0};
      }
    }();
    const auto smin = [&]() -> AlVal {
      if (al_truthy(has_fp_get_p)) {
        return int64_t{0};
      } else if (!(al_truthy(xa_be_x64_up_esc_rbp_p(ir, int64_t{0})))) {
        if (al_truthy(al_p)) {
          return xa_be_x64_fr_tmp3(fr);
        } else {
          return int64_t{-1000000000};
        }
      } else if ((esc_lim < int64_t{0}) && (!(al_truthy(xa_be_x64_up_esc_rbp_p(ir, esc_lim))))) {
        return esc_lim;
      } else {
        return int64_t{0};
      }
    }();
    return xa_be_x64_up_walk(ir, smin, nullptr, nullptr, nullptr);
  }
}

