// [Alien pure view (cpp) | 208 fns, 0 structs | 0 effectful]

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
template <typename A, typename B> inline auto al_mod(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    const int64_t x = static_cast<int64_t>(a), y = static_cast<int64_t>(b);
    if (y == 0) throw std::runtime_error("modulo by zero");
    if (x == (-9223372036854775807LL - 1) && y == -1) return int64_t{0};
    const int64_t m = x % y;
    return (m != 0 && ((m < 0) != (y < 0))) ? (m + y) : m;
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
inline std::string al_format_sexp(const AlVal&) { return {}; }

[[nodiscard]] AlVal xa_air_opt_gvn_special_attrs_p(auto attrs);
[[nodiscard]] AlVal xa_air_opt_gvn_special_key_p(auto it);
[[nodiscard]] AlVal xa_air_opt_gvn_arith_op_p(auto op);
[[nodiscard]] AlVal xa_air_opt_gvn_av_of(auto spm);
[[nodiscard]] AlVal xa_air_opt_gvn_barrier_safe_key_p(auto key);
[[nodiscard]] AlVal xa_air_opt_gvn_arith_key_p(auto key);
[[nodiscard]] AlVal xa_air_opt_gvn_av_safe(auto av);
[[nodiscard]] AlVal xa_air_opt_gvn_no_blkref_p(auto args);
[[nodiscard]] AlVal xa_air_opt_jt_facts_info(auto flist);
[[nodiscard]] AlVal xa_air_opt_jt_val_facts_info(auto nm, auto valtbl);
[[nodiscard]] AlVal xa_air_opt_jt_aget(auto al, auto nm);
[[nodiscard]] AlVal xa_air_opt_jt_subst_args_loop(auto args, auto sig, auto acc);
[[nodiscard]] AlVal xa_air_opt_jt_edge_ref_loop(auto args, auto bname, auto found, int64_t cnt);
[[nodiscard]] AlVal xa_air_opt_jt_dsts_put(auto dsts, auto b, auto m);
[[nodiscard]] AlVal xa_air_opt_jt_rep_get(auto reps, auto nm);
[[nodiscard]] AlVal xa_air_opt_l_fd_same_cond_p(auto c1, auto c2, auto eq_m);
[[nodiscard]] AlVal xa_air_opt_l_fn_core(auto fn0);
[[nodiscard]] AlVal xa_air_opt_gvn_neg_l_key(auto key);

/// Fast-path predicate for common pure/read-only AIR-H and AIR-L ops that never act as GVN memory/GC barriers
/// when carrying no attribute overrides, dispatching by 1st and 3rd character to avoid xa-air-op-info scans.
[[nodiscard]] AlVal xa_air_opt_gvn_nonbarrier_fast_p(auto op) {
  if (al_len(op) < int64_t{3}) {
    return nullptr;
  } else {
    const auto c0 = al_at_c<0>(op);
    const auto c2 = al_at_c<2>(op);
    if (c0 == int64_t{104}) {
      if (c2 == int64_t{99}) {
        return (al_equal(op, "h.const") || al_equal(op, "h.car") || al_equal(op, "h.cdr"));
      } else if (c2 == int64_t{101}) {
        return al_equal(op, "h.eq");
      } else if (c2 == int64_t{102}) {
        return (al_equal(op, "h.fx.add") ||
          al_equal(op, "h.fx.sub") ||
          al_equal(op, "h.fx.mul") ||
          al_equal(op, "h.fx.and") ||
          al_equal(op, "h.fx.or") ||
          al_equal(op, "h.fx.xor") ||
          al_equal(op, "h.fx.shl") ||
          al_equal(op, "h.fx.shr") ||
          al_equal(op, "h.fx.eq") ||
          al_equal(op, "h.fx.lt") ||
          al_equal(op, "h.fx.gt") ||
          al_equal(op, "h.fx.le") ||
          al_equal(op, "h.fx.ge"));
      } else if (c2 == int64_t{105}) {
        return al_equal(op, "h.is");
      } else if (c2 == int64_t{110}) {
        return al_equal(op, "h.null?");
      } else if (c2 == int64_t{114}) {
        return al_equal(op, "h.refine");
      } else if (c2 == int64_t{115}) {
        return (al_equal(op, "h.str.len") || al_equal(op, "h.str.byte"));
      } else if (c2 == int64_t{118}) {
        return (al_equal(op, "h.vec.len") || al_equal(op, "h.vec.ref"));
      } else {
        return nullptr;
      }
    } else if (!(c0 == int64_t{108})) {
      return nullptr;
    } else if (c2 == int64_t{97}) {
      return (al_equal(op, "l.add") || al_equal(op, "l.and") || al_equal(op, "l.add.ovf"));
    } else if (c2 == int64_t{101}) {
      return al_equal(op, "l.eq");
    } else if (c2 == int64_t{102}) {
      return (al_equal(op, "l.fix.word") ||
        al_equal(op, "l.fadd") ||
        al_equal(op, "l.fsub") ||
        al_equal(op, "l.fmul") ||
        al_equal(op, "l.fdiv") ||
        al_equal(op, "l.fsqrt") ||
        al_equal(op, "l.ffloor") ||
        al_equal(op, "l.fceil") ||
        al_equal(op, "l.ftrunc") ||
        al_equal(op, "l.fma") ||
        al_equal(op, "l.fmsub") ||
        al_equal(op, "l.fcmp") ||
        al_equal(op, "l.fmin") ||
        al_equal(op, "l.fmax"));
    } else if (c2 == int64_t{103}) {
      return (al_equal(op, "l.gt") || al_equal(op, "l.ge"));
    } else if (c2 == int64_t{108}) {
      return (al_equal(op, "l.load") ||
        al_equal(op, "l.loadx") ||
        al_equal(op, "l.load.imm") ||
        al_equal(op, "l.lt") ||
        al_equal(op, "l.le"));
    } else if (c2 == int64_t{109}) {
      return (al_equal(op, "l.mul") || al_equal(op, "l.mul.ovf"));
    } else if (c2 == int64_t{110}) {
      return (al_equal(op, "l.ne") || al_equal(op, "l.neg") || al_equal(op, "l.not"));
    } else if (c2 == int64_t{111}) {
      return al_equal(op, "l.or");
    } else if (c2 == int64_t{115}) {
      return (al_equal(op, "l.sub") ||
        al_equal(op, "l.sub.ovf") ||
        al_equal(op, "l.shl") ||
        al_equal(op, "l.shr") ||
        al_equal(op, "l.sar") ||
        al_equal(op, "l.select") ||
        al_equal(op, "l.sext"));
    } else if (c2 == int64_t{116}) {
      return (al_equal(op, "l.tag") || al_equal(op, "l.tc.load"));
    } else if (c2 == int64_t{117}) {
      return (al_equal(op, "l.ult") ||
        al_equal(op, "l.ule") ||
        al_equal(op, "l.ugt") ||
        al_equal(op, "l.uge"));
    } else if (c2 == int64_t{118}) {
      return al_equal(op, "l.val.bits");
    } else if (c2 == int64_t{120}) {
      return al_equal(op, "l.xor");
    } else if (c2 == int64_t{122}) {
      return al_equal(op, "l.zext");
    } else {
      return nullptr;
    }
  }
}

/// Reuse is bounded by calls, allocation, mutation, synchronization and GC. In particular,
/// raw l.val.bits (and raw loads from heap memory) must not be kept live across a safepoint.
[[nodiscard]] AlVal xa_air_opt_gvn_barrier_p(auto op, auto attrs) {
  if (al_is_null(attrs) && al_truthy(xa_air_opt_gvn_nonbarrier_fast_p(op))) {
    return nullptr;
  } else {
    const auto info = xa_air_op_info(op);
    return al_or(
      al_is_null(info),
      [&]() -> AlVal {
        return al_or(
          (!((al_nth(int64_t{4}, info) & int64_t{158}) == int64_t{0})),
          [&]() -> AlVal {
            return al_or(
              (!((al_nth(int64_t{5}, info) & int64_t{193}) == int64_t{0})),
              [&]() -> AlVal {
                return al_or(
                  al_equal(op, "l.gc.check"),
                  [&]() -> AlVal {
                    return al_or(
                      al_equal(op, "h.case"),
                      [&]() -> AlVal {
                        return xa_air_opt_gvn_special_attrs_p(attrs);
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

/// Explicit effects, reuse, or safepoints must not be discarded or crossed by GVN.
[[nodiscard]] AlVal xa_air_opt_gvn_special_attrs_p(auto attrs) {
  if (!al_is_pair(attrs)) {
    return nullptr;
  } else if (al_truthy(xa_air_opt_gvn_special_key_p(al_head(attrs)))) {
    return true;
  } else {
    return xa_air_opt_gvn_special_attrs_p(al_tail(attrs));
  }
}

/// Tests one attribute entry (an atom, or a list headed by its key) against eff/effects/safepoint/reuse.
[[nodiscard]] AlVal xa_air_opt_gvn_special_key_p(auto it) {
  const auto k = al_str(al_if(al_is_pair(it), [&]() { return al_head(it); }, [&]() { return it; }));
  return (al_equal(k, "eff") ||
    al_equal(k, "effects") ||
    al_equal(k, "safepoint") ||
    al_equal(k, "reuse"));
}

/// Tests whether an attribute or fact list has an entry keyed `key` (an atom, or a list headed by it), matching
/// xa-air-v-has-tag-p without printing list entries.
[[nodiscard]] AlVal xa_air_opt_tags_has_p(auto items, auto key) {
  if (!al_is_pair(items)) {
    return nullptr;
  } else if (al_equal(al_str(al_if(al_is_pair(al_head(items)), [&]() { return al_head(al_head(items)); }, [&]() { return al_head(items); })), key)) {
    return true;
  } else {
    return xa_air_opt_tags_has_p(al_tail(items), key);
  }
}

/// True for AIR-H numeric comparison opcodes that are total, NaN-free, and trap-free when both operands carry fix facts.
[[nodiscard]] AlVal xa_air_opt_h_fix2_cmp_p(auto op) {
  if ((al_len(op) < int64_t{4}) || (!(al_at_c<0>(op) == int64_t{104}))) {
    return nullptr;
  } else {
    const auto c2 = al_at_c<2>(op);
    if (c2 == int64_t{108}) {
      return (al_equal(op, "h.lt") || al_equal(op, "h.le"));
    } else if (c2 == int64_t{103}) {
      return (al_equal(op, "h.gt") || al_equal(op, "h.ge"));
    } else if (c2 == int64_t{110}) {
      return al_equal(op, "h.num.eq");
    } else if (c2 == int64_t{102}) {
      return (al_equal(op, "h.fx.lt") ||
        al_equal(op, "h.fx.le") ||
        al_equal(op, "h.fx.gt") ||
        al_equal(op, "h.fx.ge") ||
        al_equal(op, "h.fx.eq"));
    } else {
      return nullptr;
    }
  }
}

/// Scans `attrs` once to confirm both `(k0 "fix")` and `(k1 "fix")` are present (`bits`: 1=k0, 2=k1).
[[nodiscard]] AlVal xa_air_opt_h_both_fix_attrs_loop(auto attrs, auto bits) {
  if (bits == int64_t{3}) {
    return true;
  } else if (!al_is_pair(attrs)) {
    return nullptr;
  } else {
    const auto it = al_head(attrs);
    if (al_is_pair(it) && al_is_pair(al_tail(it)) && al_equal(al_nth(int64_t{1}, it), "fix")) {
      const auto k = al_if(al_is_str(al_head(it)), [&]() { return al_head(it); }, [&]() { return al_str(al_head(it)); });
      if (al_equal(k, "k0")) {
        return xa_air_opt_h_both_fix_attrs_loop(al_tail(attrs), (bits | int64_t{1}));
      } else if (al_equal(k, "k1")) {
        return xa_air_opt_h_both_fix_attrs_loop(al_tail(attrs), (bits | int64_t{2}));
      } else {
        return xa_air_opt_h_both_fix_attrs_loop(al_tail(attrs), bits);
      }
    } else {
      return xa_air_opt_h_both_fix_attrs_loop(al_tail(attrs), bits);
    }
  }
}

/// True when `attrs` carries both `(k0 "fix")` and `(k1 "fix")` from AIR-H fact narrowing.
[[nodiscard]] AlVal xa_air_opt_h_both_fix_attrs_p(auto attrs) {
  return al_and(
    al_is_pair(attrs),
    [&]() -> AlVal {
      return xa_air_opt_h_both_fix_attrs_loop(attrs, int64_t{0});
    }
  );
}

/// Returns the logical complement predicate key for AIR-H fixnum and AIR-L integer comparisons, else nil.
[[nodiscard]] AlVal xa_air_opt_gvn_neg_key(auto key) {
  if ((!al_is_str(key)) || (al_len(key) < int64_t{5})) {
    return nullptr;
  } else if ((al_at_c<0>(key) == int64_t{104}) &&
    (al_len(key) >= int64_t{11}) &&
    (al_at_c<2>(key) == int64_t{102})) {
    const auto p = al_sub(key, int64_t{0}, int64_t{11});
    if (al_equal(p, "h.fxcmp.lt:")) {
      return al_cat("h.fxcmp.ge:", al_sub(key, int64_t{11}, al_len(key)));
    } else if (al_equal(p, "h.fxcmp.ge:")) {
      return al_cat("h.fxcmp.lt:", al_sub(key, int64_t{11}, al_len(key)));
    } else if (al_equal(p, "h.fxcmp.le:")) {
      return al_cat("h.fxcmp.gt:", al_sub(key, int64_t{11}, al_len(key)));
    } else if (al_equal(p, "h.fxcmp.gt:")) {
      return al_cat("h.fxcmp.le:", al_sub(key, int64_t{11}, al_len(key)));
    } else {
      return nullptr;
    }
  } else if ((al_at_c<0>(key) == int64_t{108}) && (al_at_c<1>(key) == int64_t{46})) {
    return xa_air_opt_gvn_neg_l_key(key);
  } else {
    return nullptr;
  }
}

/// Selects only single-result expressions whose reuse never creates an effect or hoists a trap,
/// dispatching by prefix character to avoid scanning all op names on every instruction.
[[nodiscard]] AlVal xa_air_opt_gvn_op_p(auto op, auto hi) {
  if (al_len(op) < int64_t{3}) {
    return nullptr;
  } else {
    const auto c0 = al_at_c<0>(op);
    const auto c2 = al_at_c<2>(op);
    if (al_truthy(hi)) {
      return al_and(
        (c0 == int64_t{104}),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            if (c2 == int64_t{99}) {
              return (al_equal(op, "h.car") || al_equal(op, "h.cdr"));
            } else if (c2 == int64_t{102}) {
              return (al_equal(op, "h.fx.lt") ||
                al_equal(op, "h.fx.le") ||
                al_equal(op, "h.fx.gt") ||
                al_equal(op, "h.fx.ge") ||
                al_equal(op, "h.fx.eq"));
            } else if (c2 == int64_t{103}) {
              return (al_equal(op, "h.gt") || al_equal(op, "h.ge"));
            } else if (c2 == int64_t{105}) {
              return al_equal(op, "h.is");
            } else if (c2 == int64_t{108}) {
              return (al_equal(op, "h.lt") || al_equal(op, "h.le"));
            } else if (c2 == int64_t{110}) {
              return (al_equal(op, "h.null?") || al_equal(op, "h.num.eq"));
            } else if (c2 == int64_t{115}) {
              return (al_equal(op, "h.str.len") || al_equal(op, "h.str.byte"));
            } else if (c2 == int64_t{118}) {
              return al_equal(op, "h.vec.len");
            } else {
              return nullptr;
            }
          }();
        }
      );
    } else {
      return al_and(
        (c0 == int64_t{108}),
        [&]() -> AlVal {
          return al_or(
            [&]() -> AlVal {
              if (c2 == int64_t{97}) {
                return al_equal(op, "l.and");
              } else if (c2 == int64_t{101}) {
                return al_equal(op, "l.eq");
              } else if (c2 == int64_t{102}) {
                return al_equal(op, "l.fix.word");
              } else if (c2 == int64_t{103}) {
                return (al_equal(op, "l.gt") || al_equal(op, "l.ge"));
              } else if (c2 == int64_t{105}) {
                return al_equal(op, "l.i64.to.ptr");
              } else if (c2 == int64_t{108}) {
                return (al_equal(op, "l.load.imm") ||
                  al_equal(op, "l.load") ||
                  al_equal(op, "l.lt") ||
                  al_equal(op, "l.le"));
              } else if (c2 == int64_t{110}) {
                return al_equal(op, "l.ne");
              } else if (c2 == int64_t{117}) {
                return (al_equal(op, "l.ult") ||
                  al_equal(op, "l.ule") ||
                  al_equal(op, "l.ugt") ||
                  al_equal(op, "l.uge"));
              } else if (c2 == int64_t{118}) {
                return al_equal(op, "l.val.bits");
              } else {
                return nullptr;
              }
            }(),
            [&]() -> AlVal {
              return xa_air_opt_gvn_arith_op_p(op);
            }
          );
        }
      );
    }
  }
}

/// Total, effect-free and trap-free AIR-L arithmetic, bitwise, shift, width-change, bitcast and float opcodes that
/// GVN keys by opcode and operands (xa-air-opt-gvn-arith-key): equal operands give equal results, so a dominating
/// computation can replace a recomputation (float ops included: IEEE results are deterministic for fixed operands).
[[nodiscard]] AlVal xa_air_opt_gvn_arith_op_p(auto op) {
  const auto c2 = al_if((al_len(op) < int64_t{4}), [&]() { return int64_t{0}; }, [&]() { return al_at_c<2>(op); });
  if (c2 == int64_t{97}) {
    return (al_equal(op, "l.add") || al_equal(op, "l.and"));
  } else if (c2 == int64_t{98}) {
    return al_equal(op, "l.bitcast");
  } else if (c2 == int64_t{99}) {
    return (al_equal(op, "l.cvt.f64.i64") || al_equal(op, "l.cvt.i64.f64"));
  } else if (c2 == int64_t{102}) {
    return (al_equal(op, "l.fadd") ||
      al_equal(op, "l.fmul") ||
      al_equal(op, "l.fsub") ||
      al_equal(op, "l.fdiv") ||
      al_equal(op, "l.fsqrt") ||
      al_equal(op, "l.ffloor") ||
      al_equal(op, "l.fceil") ||
      al_equal(op, "l.ftrunc") ||
      al_equal(op, "l.fma") ||
      al_equal(op, "l.fmsub") ||
      al_equal(op, "l.fmin") ||
      al_equal(op, "l.fmax"));
  } else if (c2 == int64_t{109}) {
    return (al_equal(op, "l.mul") || al_equal(op, "l.mulh"));
  } else if (c2 == int64_t{110}) {
    return (al_equal(op, "l.neg") || al_equal(op, "l.not"));
  } else if (c2 == int64_t{111}) {
    return al_equal(op, "l.or");
  } else if (c2 == int64_t{115}) {
    return (al_equal(op, "l.sar") ||
      al_equal(op, "l.shl") ||
      al_equal(op, "l.shr") ||
      al_equal(op, "l.sub") ||
      al_equal(op, "l.sext"));
  } else if (c2 == int64_t{116}) {
    return al_equal(op, "l.trunc");
  } else if (c2 == int64_t{117}) {
    return al_equal(op, "l.umulh");
  } else if (c2 == int64_t{120}) {
    return al_equal(op, "l.xor");
  } else if (c2 == int64_t{122}) {
    return al_equal(op, "l.zext");
  } else {
    return nullptr;
  }
}

/// Key fragment of one operand of a GVN arithmetic op: `v<len>:<name>` for a variable, `i<n>;` for an integer,
/// `f<text>;` for a float immediate and `t<type>;` for a scalar type operand; nil for any other operand (no key).
[[nodiscard]] AlVal xa_air_opt_gvn_arith_opnd_key(auto a) {
  const auto tag = xa_air_v_op_tag(a);
  const auto x = xa_air_v_op_arg1(a);
  if (al_eq(tag, al_sym("var")) && al_is_str(x)) {
    return al_cat("v", al_str(al_len(x)), ":", x);
  } else if (al_eq(tag, al_sym("imm-i")) && al_is_int(x)) {
    return al_cat("i", al_str(x), ";");
  } else if (al_eq(tag, al_sym("imm-f")) && al_is_str(x)) {
    return al_cat("f", x, ";");
  } else if (al_eq(tag, al_sym("imm-type")) && al_is_str(x)) {
    return al_cat("t", x, ";");
  } else {
    return nullptr;
  }
}

/// GVN key of an arithmetic op (xa-air-opt-gvn-arith-op-p): `acc` (`#`, the opcode and `|`) followed by every
/// operand's self-delimiting fragment, so distinct operand lists never share a key; nil when an operand has no
/// fragment. The `#` prefix marks the entry barrier-sensitive (xa-air-opt-gvn-barrier-safe-key-p) whatever its type.
[[nodiscard]] AlVal xa_air_opt_gvn_arith_key(auto args, auto acc) {
  if (al_is_null(args)) {
    return acc;
  } else {
    const auto k = xa_air_opt_gvn_arith_opnd_key(al_head(args));
    if (al_is_null(k)) {
      return nullptr;
    } else {
      return xa_air_opt_gvn_arith_key(al_tail(args), al_cat(acc, k));
    }
  }
}

/// Keys a proven-fixnum AIR-H comparison under canonical `h.fxcmp.<op>:` prefixes.
[[nodiscard]] AlVal xa_air_opt_gvn_fxcmp_key(auto op, auto a, auto b) {
  const auto atag = xa_air_v_op_tag(a);
  const auto btag = xa_air_v_op_tag(b);
  const auto ck = [&]() -> AlVal {
    if (al_equal(op, "h.lt") || al_equal(op, "h.fx.lt")) {
      return "h.fxcmp.lt";
    } else if (al_equal(op, "h.ge") || al_equal(op, "h.fx.ge")) {
      return "h.fxcmp.ge";
    } else if (al_equal(op, "h.le") || al_equal(op, "h.fx.le")) {
      return "h.fxcmp.le";
    } else if (al_equal(op, "h.gt") || al_equal(op, "h.fx.gt")) {
      return "h.fxcmp.gt";
    } else if (al_equal(op, "h.num.eq") || al_equal(op, "h.fx.eq")) {
      return "h.fxcmp.eq";
    } else {
      return nullptr;
    }
  }();
  if (al_is_null(ck)) {
    return nullptr;
  } else if (al_eq(atag, al_sym("var")) && al_eq(btag, al_sym("var"))) {
    const auto an = xa_air_v_op_arg1(a);
    return al_cat(ck, ":v", al_str(al_len(an)), ":", an, xa_air_v_op_arg1(b));
  } else if (al_eq(atag, al_sym("var")) && al_eq(btag, al_sym("imm-i"))) {
    return al_cat(ck, ":vi:", xa_air_v_op_arg1(a), ":", al_str(xa_air_v_op_arg1(b)));
  } else if (al_eq(atag, al_sym("imm-i")) && al_eq(btag, al_sym("var"))) {
    return al_cat(ck, ":iv:", al_str(xa_air_v_op_arg1(a)), ":", xa_air_v_op_arg1(b));
  } else {
    return nullptr;
  }
}

/// Keys AIR-L integer comparison tests, canonicalizing only symmetric equality/inequality (`l.eq`/`l.ne`).
[[nodiscard]] AlVal xa_air_opt_gvn_test_key(auto op, auto a, auto b) {
  if (al_eq(xa_air_v_op_tag(a), al_sym("var")) && al_eq(xa_air_v_op_tag(b), al_sym("imm-i"))) {
    return al_cat(op, ":i", al_str(xa_air_v_op_arg1(b)), ":", xa_air_v_op_arg1(a));
  } else if (al_eq(xa_air_v_op_tag(b), al_sym("var")) && al_eq(xa_air_v_op_tag(a), al_sym("imm-i"))) {
    return al_cat(op, ((al_equal(op, "l.eq") || al_equal(op, "l.ne")) ? ":i" : ":ri"), al_str(xa_air_v_op_arg1(a)), ":", xa_air_v_op_arg1(b));
  } else if (al_eq(xa_air_v_op_tag(a), al_sym("var")) && al_eq(xa_air_v_op_tag(b), al_sym("var"))) {
    const auto an = xa_air_v_op_arg1(a);
    return al_cat(op, ":v", al_str(al_len(an)), ":", an, xa_air_v_op_arg1(b));
  } else {
    return nullptr;
  }
}

/// Keys an eligible expression; length-prefix the arbitrary part of a two-name key. AIR-L arithmetic ops
/// (xa-air-opt-gvn-arith-op-p), single-operand ones included, always take their `#` key (xa-air-opt-gvn-arith-key).
[[nodiscard]] AlVal xa_air_opt_gvn_key(auto op, auto args, auto attrs, auto hi, auto valtbl) {
  const auto a = al_head(args);
  const auto b = al_head(al_tail(args));
  const auto atag = xa_air_v_op_tag(a);
  const auto btag = xa_air_v_op_tag(b);
  if ((!al_truthy(hi)) && al_equal(op, "l.i64.to.ptr")) {
    if (al_is_pair(args) && al_is_null(al_tail(args)) && al_eq(atag, al_sym("var"))) {
      if (al_is_null(attrs)) {
        return al_cat("#l.i64.to.ptr|0|", xa_air_v_op_arg1(a));
      } else if (al_equal(attrs, sexp(sexp("cap", "ffi")))) {
        return al_cat("#l.i64.to.ptr|ffi|", xa_air_v_op_arg1(a));
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  } else if (al_is_pair(args) &&
    al_is_null(al_tail(args)) &&
    al_eq(atag, al_sym("var")) &&
    (al_truthy(hi) || (!al_truthy(xa_air_opt_gvn_arith_op_p(op))))) {
    return al_cat(op, ":", xa_air_v_op_arg1(a));
  } else if (al_truthy(hi) &&
    al_equal(op, "h.is") &&
    al_eq(atag, al_sym("imm-kind")) &&
    al_eq(btag, al_sym("var"))) {
    return al_cat(op, ":", xa_air_v_op_arg1(a), ":", xa_air_v_op_arg1(b));
  } else if (al_truthy(hi) &&
    al_equal(op, "h.str.byte") &&
    al_eq(atag, al_sym("var")) &&
    (al_eq(btag, al_sym("var")) || al_eq(btag, al_sym("imm-i")))) {
    const auto an = xa_air_v_op_arg1(a);
    if (al_eq(btag, al_sym("var"))) {
      return al_cat("h.str.byte:v", al_str(al_len(an)), ":", an, xa_air_v_op_arg1(b));
    } else {
      return al_cat("h.str.byte:i", al_str(xa_air_v_op_arg1(b)), ":", an);
    }
  } else if (al_truthy(hi) &&
    al_truthy(xa_air_opt_h_fix2_cmp_p(op)) &&
    al_truthy(xa_air_opt_h_both_fix_attrs_p(attrs))) {
    return xa_air_opt_gvn_fxcmp_key(op, a, b);
  } else if ((!al_truthy(hi)) &&
    al_equal(op, "l.and") &&
    al_eq(atag, al_sym("var")) &&
    al_eq(btag, al_sym("imm-i"))) {
    const auto k = xa_air_v_op_arg1(b);
    if (al_equal(k, int64_t{7})) {
      return al_cat("l.and:7:", xa_air_v_op_arg1(a));
    } else if (al_equal(k, int64_t{248})) {
      return al_cat("l.and:248:", xa_air_v_op_arg1(a));
    } else {
      return xa_air_opt_gvn_arith_key(args, "#l.and|");
    }
  } else if ((!al_truthy(hi)) && al_is_null(attrs) && al_truthy(xa_air_opt_l_cmp_op_p(op))) {
    return xa_air_opt_gvn_test_key(op, a, b);
  } else if ((!al_truthy(hi)) &&
    (al_equal(op, "l.load.imm") || al_equal(op, "l.load")) &&
    al_eq(atag, al_sym("imm-type")) &&
    (al_eq(btag, al_sym("var")) || al_eq(btag, al_sym("imm-data"))) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, args)), al_sym("imm-i")) &&
    (al_equal(op, "l.load.imm") ||
      al_eq(btag, al_sym("imm-data")) ||
      al_truthy(xa_air_v_type_is_p(xa_air_v_val_type(xa_air_v_op_arg1(b), valtbl), "val")) ||
      al_truthy(xa_air_v_has_fact_p(xa_air_v_val_facts(xa_air_v_op_arg1(b), valtbl), "immutable")))) {
    const auto ty = xa_air_v_op_arg1(a);
    return al_cat(op, (al_eq(btag, al_sym("var")) ? ":var:" : ":data:"), al_str(xa_air_v_op_arg1(al_nth(int64_t{2}, args))), ":", al_if(al_is_str(ty), [&]() { return ty; }, [&]() { return al_format_sexp(ty); }), ":", xa_air_v_op_arg1(b));
  } else if ((!al_truthy(hi)) && al_truthy(xa_air_opt_gvn_arith_op_p(op))) {
    return xa_air_opt_gvn_arith_key(args, al_cat("#", op, "|"));
  } else {
    return nullptr;
  }
}

/// Scans for at least two potentially reusable expressions before building predecessor maps.
[[nodiscard]] AlVal xa_air_opt_gvn_cands_insts(auto insts, auto i, auto n, auto seen, auto hi) {
  if ((i >= n) || (seen >= int64_t{2})) {
    return seen;
  } else {
    const auto op0 = xa_air_inst_op(al_vec_ref(insts, i));
    const auto op = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
    return xa_air_opt_gvn_cands_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      al_if(al_truthy(xa_air_opt_gvn_op_p(op, hi)), [&]() { return al_fx_add(seen, int64_t{1}); }, [&]() { return seen; }),
      hi
    );
  }
}

/// Avoids a dataflow pass on functions too small to have a redundant expression.
[[nodiscard]] AlVal xa_air_opt_gvn_cands_blks_p(auto blocks, auto b, auto nb, auto seen, auto hi) {
  if (seen >= int64_t{2}) {
    return true;
  } else if (b >= nb) {
    return nullptr;
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, b));
    const auto nseen = xa_air_opt_gvn_cands_insts(insts, int64_t{0}, al_len(insts), seen, hi);
    return xa_air_opt_gvn_cands_blks_p(blocks, al_fx_add(b, int64_t{1}), nb, nseen, hi);
  }
}

/// Source blocks are visited once, with all of a source's edges processed together. A duplicate can only be
/// the head of the predecessor list. Do not scan the accumulated fan-in of shared traps and switch targets.
// local
[[nodiscard]] AlVal xa_air_opt_gvn_pred_add(auto s, int64_t b, auto m) {
  const auto prev = al_get(m, s);
  if (al_eq(prev, al_sym("handler"))) {
    return m;
  } else if (al_is_pair(prev) && (al_head(prev) == b)) {
    return m;
  } else {
    return al_put(m, s, al_cons(b, prev));
  }
}

/// Records a source block's blk-ref and sw-arm targets during the single RPO visit to that source.
// local
[[nodiscard]] AlVal xa_air_opt_l_spred_args(auto args, int64_t b, auto blkidx, auto spred_m) {
  if (al_is_null(args)) {
    return spred_m;
  } else {
    const auto a = al_head(args);
    const auto tag = al_if(al_is_pair(a), [&]() { return al_head(a); }, [&]() { return nullptr; });
    const auto s = [&]() -> AlVal {
      if (al_eq(tag, al_sym("blk-ref"))) {
        return al_get(blkidx, al_nth(int64_t{1}, a));
      } else if (al_eq(tag, al_sym("sw-arm"))) {
        const auto bref = al_nth(int64_t{2}, a);
        if (al_is_pair(bref) && al_eq(al_head(bref), al_sym("blk-ref"))) {
          return al_get(blkidx, al_nth(int64_t{1}, bref));
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    }();
    return xa_air_opt_l_spred_args(
      al_tail(args),
      b,
      blkidx,
      al_if(al_is_null(s), [&]() { return spred_m; }, [&]() { return xa_air_opt_gvn_pred_add(s, b, spred_m); })
    );
  }
}

/// Marks body-level transfers because they do not execute the source block's normal exit.
[[nodiscard]] AlVal xa_air_opt_gvn_abnormal_args(auto args, auto blkidx, auto preds) {
  if (al_is_null(args)) {
    return preds;
  } else {
    const auto a = al_head(args);
    const auto ref = al_if(al_eq(xa_air_v_op_tag(a), al_sym("sw-arm")), [&]() { return al_nth(int64_t{2}, a); }, [&]() { return a; });
    const auto s = al_if(al_eq(xa_air_v_op_tag(ref), al_sym("blk-ref")), [&]() { return al_get(blkidx, al_nth(int64_t{1}, ref)); }, [&]() { return nullptr; });
    return xa_air_opt_gvn_abnormal_args(
      al_tail(args),
      blkidx,
      al_if(al_is_null(s), [&]() { return preds; }, [&]() { return al_put(preds, s, al_sym("handler")); })
    );
  }
}

/// Marks handler targets so they cannot inherit a source block's normal-exit state.
/// h.case is a body-level dispatch outside the optimizer's normal RPO model; skip GVN for that function.
[[nodiscard]] AlVal xa_air_opt_gvn_body_preds(auto insts, auto i, auto n, auto blkidx, auto preds) {
  if (i >= n) {
    return preds;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = xa_air_inst_op(ins);
    if (al_equal(op, "h.case") || al_eq(op, al_sym("h.case"))) {
      return nullptr;
    } else if (al_equal(op, "h.catch.enter") || al_eq(op, al_sym("h.catch.enter"))) {
      return xa_air_opt_gvn_body_preds(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        blkidx,
        xa_air_opt_gvn_abnormal_args(xa_air_inst_args(ins), blkidx, preds)
      );
    } else {
      return xa_air_opt_gvn_body_preds(insts, al_fx_add(i, int64_t{1}), n, blkidx, preds);
    }
  }
}

/// Builds predecessor lists from reachable blocks, rejecting unmodelled transfers in the same scan.
[[nodiscard]] AlVal xa_air_opt_gvn_preds(auto rpo, auto blocks, auto blkidx, auto preds) {
  if (al_is_null(preds) || al_is_null(rpo)) {
    return preds;
  } else {
    const auto b = al_head(rpo);
    const auto blk = al_vec_ref(blocks, b);
    const auto term = xa_air_blk_term(blk);
    const auto p1 = al_if(al_is_null(term), [&]() { return preds; }, [&]() { return xa_air_opt_l_spred_args(xa_air_term_args(term), b, blkidx, preds); });
    const auto insts = xa_air_blk_insts(blk);
    return xa_air_opt_gvn_preds(
      al_tail(rpo),
      blocks,
      blkidx,
      xa_air_opt_gvn_body_preds(insts, int64_t{0}, al_len(insts), blkidx, p1)
    );
  }
}

/// Records a value and its guaranteed facts so reuse cannot discard a stronger SSA fact.
[[nodiscard]] AlVal xa_air_opt_gvn_def(auto dst, auto facts) {
  return al_list(xa_air_v_dst_name(dst), xa_air_v_dst_type(dst), facts);
}

/// Copies an unchanged prefix into a reverse accumulator once GVN first edits a block.
[[nodiscard]] AlVal xa_air_opt_gvn_prefix(auto insts, auto i, auto end, auto acc) {
  if (i >= end) {
    return acc;
  } else {
    return xa_air_opt_gvn_prefix(
      insts,
      al_fx_add(i, int64_t{1}),
      end,
      al_cons(al_vec_ref(insts, i), acc)
    );
  }
}

/// True for GVN keys that depend on a load from heap, raw memory, or TLS (`l.load`, `l.loadx`, `l.tc.load`).
/// `l.load.imm` reads an immutable static and is left pure. Predicate aliases (keys prefixed with `?`) are
/// classified by their underlying expression key so complementary branch facts stay consistent.
[[nodiscard]] AlVal xa_air_opt_gvn_key_mem_p(std::string key) {
  if (!al_is_str(key)) {
    return nullptr;
  } else {
    const auto n = al_len(key);
    const auto off = (((n > int64_t{0}) && (al_at_c<0>(key) == int64_t{63})) ? int64_t{1} : int64_t{0});
    return al_and(
      (n >= al_fx_add(off, int64_t{7})),
      [&]() -> AlVal {
        return al_and(
          (al_at(key, off) == int64_t{108}),
          [&]() -> AlVal {
            return al_and(
              (al_at(key, al_fx_add(off, int64_t{1})) == int64_t{46}),
              [&]() -> AlVal {
                return al_or(
                  al_and(
                    (al_at(key, al_fx_add(off, int64_t{2})) == int64_t{108}),
                    [&]() -> AlVal {
                      return al_and(
                        (al_at(key, al_fx_add(off, int64_t{3})) == int64_t{111}),
                        [&]() -> AlVal {
                          return al_and(
                            (al_at(key, al_fx_add(off, int64_t{4})) == int64_t{97}),
                            [&]() -> AlVal {
                              return al_and(
                                (al_at(key, al_fx_add(off, int64_t{5})) == int64_t{100}),
                                [&]() -> AlVal {
                                  return [&]() -> AlVal {
                                    const auto c6 = al_at(key, al_fx_add(off, int64_t{6}));
                                    return ((c6 == int64_t{58}) ||
                                      ((c6 == int64_t{120}) &&
                                        (n >= al_fx_add(off, int64_t{8})) &&
                                        (al_at(key, al_fx_add(off, int64_t{7})) == int64_t{58})));
                                  }();
                                }
                              );
                            }
                          );
                        }
                      );
                    }
                  ),
                  [&]() -> AlVal {
                    return ((n >= al_fx_add(off, int64_t{10})) &&
                      (al_at(key, al_fx_add(off, int64_t{2})) == int64_t{116}) &&
                      (al_at(key, al_fx_add(off, int64_t{3})) == int64_t{99}) &&
                      (al_at(key, al_fx_add(off, int64_t{4})) == int64_t{46}) &&
                      (al_at(key, al_fx_add(off, int64_t{5})) == int64_t{108}) &&
                      (al_at(key, al_fx_add(off, int64_t{6})) == int64_t{111}) &&
                      (al_at(key, al_fx_add(off, int64_t{7})) == int64_t{97}) &&
                      (al_at(key, al_fx_add(off, int64_t{8})) == int64_t{100}) &&
                      (al_at(key, al_fx_add(off, int64_t{9})) == int64_t{58}));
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

/// True when a stored pmap entry's dst type is safe to live across a call-level barrier without triggering
/// AIR MIR rule R1 (raw unboxed values in callee-saved GC-root registers at a call). `val`-typed entries
/// are GC-rooted; `b1`-typed predicate results are never placed in GC-root registers. Raw `i64`/`f64`/`ptr`
/// dst types are rejected: extending their SSA live range across a call would be the R1 violation itself.
[[nodiscard]] AlVal xa_air_opt_gvn_entry_safe_across_call_p(auto ent) {
  return al_and(
    al_is_pair(ent),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(al_tail(ent)),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto ty = al_nth(int64_t{1}, ent);
            return (al_equal(ty, "val") || al_equal(ty, "b1"));
          }();
        }
      );
    }
  );
}

/// Iterator rebuilding a pmap on a GVN barrier, keeping only entries whose key is not memory-dependent and
/// whose stored dst type is safe to keep live across a call (`val`/`b1`). Raw `i64`/`f64`/`ptr` dst types
/// are dropped: extending their SSA live range across a safepoint would trigger AIR MIR rule R1.
/// Filters a GVN map to barrier-safe entries via unordered `map-fold` (zero `map-keys` sort).
[[nodiscard]] AlVal xa_air_opt_gvn_filter_map(auto src) {
  return al_map_fold([=](auto acc, auto k, auto ent) -> AlVal {
    if ((!al_is_null(ent)) &&
      al_truthy(xa_air_opt_gvn_barrier_safe_key_p(k)) &&
      al_truthy(xa_air_opt_gvn_entry_safe_across_call_p(ent))) {
      return xa_air_opt_pmap_add(acc, k, ent);
    } else {
      return acc;
    }
  }, xa_air_opt_pmap_empty(), src);
}

/// Replaces the full wipe on a call/safepoint GVN barrier: keeps call-safe pure `val`/`b1` keys (R1-safe).
[[nodiscard]] AlVal xa_air_opt_gvn_filter_pure(auto pm) {
  if (al_len(al_at_c<0>(pm)) == int64_t{0}) {
    return pm;
  } else {
    return xa_air_opt_gvn_av_of(xa_air_opt_gvn_av_safe(pm));
  }
}

/// GVN availability state: a persistent-LCA scalar map whose slot 3 carries the pmap of its barrier-safe entries
/// (xa-air-opt-gvn-safe-p), kept in step on every insert and join so a barrier swaps to it in O(1).
[[nodiscard]] AlVal xa_air_opt_gvn_av_of(auto spm) {
  return std::vector<AlVal>{al_at_c<0>(spm), al_at_c<1>(spm), al_at_c<2>(spm), spm};
}

/// The empty GVN availability state.
[[nodiscard]] AlVal xa_air_opt_gvn_av_empty() {
  return xa_air_opt_gvn_av_of(xa_air_opt_pmap_empty());
}

/// True when entry `ent` under `key` survives a GVN barrier (the same test as xa-air-opt-gvn-filter-keys).
[[nodiscard]] AlVal xa_air_opt_gvn_safe_p(auto key, auto ent) {
  return al_and(
    (!al_is_null(ent)),
    [&]() -> AlVal {
      return al_and(
        xa_air_opt_gvn_barrier_safe_key_p(key),
        [&]() -> AlVal {
          return xa_air_opt_gvn_entry_safe_across_call_p(ent);
        }
      );
    }
  );
}

/// True when a GVN key may survive a barrier: not memory-dependent (xa-air-opt-gvn-key-mem-p) and not an arithmetic
/// key (`#` prefix), whose operands may be raw pointer bits that a moving GC invalidates.
[[nodiscard]] AlVal xa_air_opt_gvn_barrier_safe_key_p(auto key) {
  return ((!al_truthy(xa_air_opt_gvn_key_mem_p(al_narrow<std::string>(key)))) &&
    (!al_truthy(xa_air_opt_gvn_arith_key_p(key))));
}

/// True for an arithmetic GVN key (xa-air-opt-gvn-arith-key), which its `#` prefix marks.
[[nodiscard]] AlVal xa_air_opt_gvn_arith_key_p(auto key) {
  return (al_is_str(key) && (al_len(key) > int64_t{0}) && (al_at_c<0>(key) == int64_t{35}));
}

/// Barrier-safe pmap of a GVN state (rebuilt by filtering when the state lacks slot 3).
[[nodiscard]] AlVal xa_air_opt_gvn_av_safe(auto av) {
  const auto m = al_at_c<0>(av);
  if (al_len(av) > int64_t{3}) {
    return al_at_c<3>(av);
  } else if (al_len(m) == int64_t{0}) {
    return av;
  } else {
    return xa_air_opt_gvn_filter_map(m);
  }
}

/// Adds an entry the caller proved absent to a GVN state, mirroring it into the safe pmap when it survives barriers.
[[nodiscard]] AlVal xa_air_opt_gvn_av_add(auto av, auto key, auto ent) {
  const auto f = xa_air_opt_pmap_add(av, key, ent);
  const auto s = xa_air_opt_gvn_av_safe(av);
  return std::vector<AlVal>{
    al_at_c<0>(f),
    al_at_c<1>(f),
    al_at_c<2>(f),
    [&]() -> AlVal {
      if (!(al_truthy(xa_air_opt_gvn_safe_p(key, ent)))) {
        return s;
      } else if (al_eq(al_at_c<0>(s), al_at_c<0>(av))) {
        return f;
      } else {
        return xa_air_opt_pmap_add(s, key, ent);
      }
    }(),
  };
}

/// Inserts an entry into a GVN state only when its key is absent.
[[nodiscard]] AlVal xa_air_opt_gvn_av_put(auto av, auto key, auto ent) {
  if (al_has(al_at_c<0>(av), key)) {
    return av;
  } else {
    return xa_air_opt_gvn_av_add(av, key, ent);
  }
}

/// Joins two GVN states: the full maps intersect as before and the safe pmaps intersect alongside (reusing `f` directly
/// whenever both inputs are already barrier-safe, cutting AIR-H and pure AIR-L join work in half).
[[nodiscard]] AlVal xa_air_opt_gvn_av_inter(auto a1, auto a2) {
  const auto f = xa_air_opt_pmap_inter(a1, a2);
  if (al_eq(f, a1)) {
    return a1;
  } else if (al_eq(f, a2)) {
    return a2;
  } else if (al_at_c<2>(f) == int64_t{0}) {
    return xa_air_opt_gvn_av_empty();
  } else {
    const auto s1 = xa_air_opt_gvn_av_safe(a1);
    const auto s2 = xa_air_opt_gvn_av_safe(a2);
    return std::vector<AlVal>{
      al_at_c<0>(f),
      al_at_c<1>(f),
      al_at_c<2>(f),
      al_if((al_eq(al_at_c<0>(s1), al_at_c<0>(a1)) && al_eq(al_at_c<0>(s2), al_at_c<0>(a2))), [&]() { return f; }, [&]() { return xa_air_opt_pmap_inter(s1, s2); }),
    };
  }
}

/// Give only the unindexed, plain i64 sandbox load a canonical key. Ordinary GVN barriers
/// invalidate it (including raw stores that may alias TC), and joins require a common definition.
[[nodiscard]] AlVal xa_air_opt_gvn_sandbox_key(auto args, auto attrs) {
  const auto a = al_head(args);
  const auto b = al_head(al_tail(args));
  if (al_is_null(attrs) &&
    al_is_null(al_tail(al_tail(args))) &&
    al_eq(xa_air_v_op_tag(a), al_sym("imm-type")) &&
    al_equal(xa_air_v_op_arg1(a), "i64") &&
    al_eq(xa_air_v_op_tag(b), al_sym("imm-sym")) &&
    al_equal(xa_air_v_op_arg1(b), "sandbox")) {
    return "l.tc.load:sandbox";
  } else {
    return nullptr;
  }
}

/// Reuses an available definition or materializes a predicate whose outcome is known on this path. In a `cold`
/// block (`cold`) arithmetic entries (`#` keys) are neither reused nor recorded: reusing a hot-path value there would
/// stretch its live range over the hot path (often into a spill slot stored on every iteration) to save work that
/// rarely runs.
// local
[[nodiscard]] AlVal xa_air_opt_gvn_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto av, auto cold, auto subst, auto tests, auto acc, auto chg, auto hi, auto valtbl, auto vctx, auto lb1) {
  if (i >= n) {
    return al_list(
      al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return insts; }),
      av,
      subst,
      tests,
      chg,
      vctx,
      lb1
    );
  } else {
    const auto orig = al_vec_ref(insts, i);
    const auto ins = al_if((al_len(subst) == int64_t{0}), [&]() { return orig; }, [&]() { return xa_air_opt_subst_inst(orig, subst); });
    const auto op0 = xa_air_inst_op(ins);
    const auto op = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
    const auto sb_load = ((!al_truthy(hi)) && al_equal(op, "l.tc.load"));
    const auto eligible = al_or(sb_load, [&]() -> AlVal { return xa_air_opt_gvn_op_p(op, hi); });
    const auto dsts = al_if(al_truthy(eligible), [&]() { return xa_air_inst_dsts(ins); }, [&]() { return nullptr; });
    const auto one = (al_is_pair(dsts) && al_is_null(al_tail(dsts)));
    const auto vctx1 = [&]() -> AlVal {
      if ((!al_is_null(vctx)) &&
        al_truthy([&]() -> AlVal {
          const auto n_2 = al_len(op);
          return (((n_2 == int64_t{10}) && (al_at_c<2>(op) == int64_t{118})) ||
            ((n_2 == int64_t{8}) && (al_at_c<2>(op) == int64_t{114})) ||
            ((n_2 == int64_t{5}) &&
              (al_at_c<2>(op) == int64_t{97}) &&
              (al_at_c<3>(op) == int64_t{110}) &&
              (al_len(al_nth(int64_t{1}, vctx)) > int64_t{0})));
        }())) {
        const auto ds = al_if(al_truthy(eligible), [&]() { return dsts; }, [&]() { return xa_air_inst_dsts(ins); });
        if (al_is_pair(ds) && al_is_null(al_tail(ds))) {
          return xa_air_opt_gvn_track_vdef(
            op,
            xa_air_inst_args(ins),
            xa_air_v_dst_name(al_head(ds)),
            xa_air_inst_facts(ins),
            valtbl,
            vctx
          );
        } else {
          return vctx;
        }
      } else {
        return vctx;
      }
    }();
    const auto av_m = al_at_c<0>(av);
    const auto av_nonempty = (al_len(av_m) > int64_t{0});
    const auto facts = al_if(al_truthy(one), [&]() { return xa_air_inst_facts(ins); }, [&]() { return nullptr; });
    const auto attrs = al_if((al_truthy(one) || al_truthy(av_nonempty)), [&]() { return xa_air_inst_attrs(ins); }, [&]() { return nullptr; });
    const auto iargs = al_if(al_truthy(one), [&]() { return xa_air_inst_args(ins); }, [&]() { return nullptr; });
    const auto key0 = [&]() -> AlVal {
      if (al_truthy(one) &&
        (al_is_null(facts) ||
          (!(al_truthy(xa_air_opt_tags_has_p(facts, "unique")) ||
            al_truthy(xa_air_opt_tags_has_p(facts, "young"))))) &&
        (!al_truthy(xa_air_opt_gvn_special_attrs_p(attrs)))) {
        if (al_truthy(sb_load)) {
          return xa_air_opt_gvn_sandbox_key(iargs, attrs);
        } else if (al_is_null(vctx1) || (al_len(al_nth(int64_t{0}, vctx1)) == int64_t{0})) {
          return xa_air_opt_gvn_key(op, iargs, attrs, hi, valtbl);
        } else {
          return xa_air_opt_gvn_key_ref(op, iargs, attrs, hi, valtbl, al_nth(int64_t{0}, vctx1));
        }
      } else {
        return nullptr;
      }
    }();
    const auto key = al_if((al_truthy(cold) && al_truthy(xa_air_opt_gvn_arith_key_p(key0))), [&]() { return nullptr; }, [&]() { return key0; });
    const auto sub_chg = al_or(chg, [&]() -> AlVal { return (!(al_eq(orig, ins))); });
    if (al_is_null(key)) {
      const auto next = [&]() -> AlVal {
        if (!al_truthy(av_nonempty)) {
          return av;
        } else if (al_equal(op, "h.arena.exit")) {
          return xa_air_opt_gvn_av_empty();
        } else if ((!al_truthy(hi)) &&
          al_is_null(attrs) &&
          (al_equal(op, "l.store") || al_equal(op, "l.storex"))) {
          return xa_air_opt_gvn_filter_store(av, op, xa_air_inst_args(ins), valtbl);
        } else if (al_truthy(xa_air_opt_gvn_barrier_p(op, attrs))) {
          return xa_air_opt_gvn_on_barrier(op, attrs, av, vctx1, valtbl);
        } else {
          return av;
        }
      }();
      const auto nacc = [&]() -> AlVal {
        if (al_truthy(chg)) {
          return al_cons(ins, acc);
        } else if (al_truthy(sub_chg)) {
          return al_cons(ins, xa_air_opt_gvn_prefix(insts, int64_t{0}, i, nullptr));
        } else {
          return nullptr;
        }
      }();
      return xa_air_opt_gvn_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        next,
        cold,
        subst,
        tests,
        nacc,
        sub_chg,
        hi,
        valtbl,
        vctx1,
        xa_air_opt_gvn_lb1_next(op, attrs, lb1)
      );
    } else {
      const auto dst = al_head(dsts);
      const auto name = xa_air_v_dst_name(dst);
      const auto hit = al_if(al_truthy(av_nonempty), [&]() { return al_get(av_m, key); }, [&]() { return nullptr; });
      const auto pred = [&]() -> AlVal {
        if (al_truthy(hi)) {
          return al_or(
            al_equal(op, "h.is"),
            [&]() -> AlVal {
              return al_or(al_equal(op, "h.null?"), [&]() -> AlVal { return xa_air_opt_h_fix2_cmp_p(op); });
            }
          );
        } else {
          return xa_air_opt_l_cmp_op_p(op);
        }
      }();
      const auto vinfo = [&]() -> AlVal {
        if ((!al_is_null(vctx1)) &&
          al_truthy(pred) &&
          al_is_null(attrs) &&
          (al_len(op) == int64_t{4}) &&
          al_truthy([&]() -> AlVal {
            const auto c2 = al_at_c<2>(op);
            return ((c2 == int64_t{101}) || (c2 == int64_t{110}));
          }()) &&
          ((al_len(al_nth(int64_t{1}, vctx1)) > int64_t{0}) ||
            (al_len(al_nth(int64_t{2}, vctx1)) > int64_t{0}))) {
          return xa_air_opt_gvn_vpred_info(op, iargs, attrs, vctx1);
        } else {
          return nullptr;
        }
      }();
      const auto known0 = al_if((al_truthy(pred) && al_truthy(av_nonempty)), [&]() { return al_nth(int64_t{3}, al_get(av_m, al_cat("?", key))); }, [&]() { return nullptr; });
      const auto known = al_if((al_is_null(known0) && (!al_is_null(vinfo)) && al_truthy(av_nonempty)), [&]() { return xa_air_opt_gvn_vpred_lookup(vinfo, av_m); }, [&]() { return known0; });
      if ((!al_is_null(known)) &&
        (al_truthy(hi) || al_truthy(xa_air_v_type_is_p(xa_air_v_dst_type(dst), "b1")))) {
        const auto src = xa_air_inst_src(ins);
        const auto truth = al_eq(known, al_sym("true"));
        const auto prefix = al_if(al_truthy(chg), [&]() { return acc; }, [&]() { return xa_air_opt_gvn_prefix(insts, int64_t{0}, i, nullptr); });
        return xa_air_opt_gvn_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          av,
          cold,
          subst,
          al_put(tests, name, known),
          al_cons(al_if(al_truthy(hi), [&]() { return xa_air_opt_h_b1_fold_inst(dsts, src, attrs, truth); }, [&]() { return xa_air_opt_l_b1_fold_inst(dsts, src, attrs, truth); }), prefix),
          true,
          hi,
          valtbl,
          vctx1,
          lb1
        );
      } else if (al_is_pair(hit) &&
        al_truthy(xa_air_type_eq_p(xa_air_v_dst_type(dst), al_nth(int64_t{1}, hit))) &&
        (al_truthy(hi) || (!al_truthy(pred)) || al_has(lb1, al_head(hit))) &&
        (al_is_null(facts) || al_equal(facts, al_nth(int64_t{2}, hit)))) {
        return xa_air_opt_gvn_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          av,
          cold,
          al_put(subst, name, al_list(al_sym("var"), al_head(hit))),
          tests,
          al_if(al_truthy(chg), [&]() { return acc; }, [&]() { return xa_air_opt_gvn_prefix(insts, int64_t{0}, i, nullptr); }),
          true,
          hi,
          valtbl,
          vctx1,
          lb1
        );
      } else {
        const auto nacc = [&]() -> AlVal {
          if (al_truthy(chg)) {
            return al_cons(ins, acc);
          } else if (al_truthy(sub_chg)) {
            return al_cons(ins, xa_air_opt_gvn_prefix(insts, int64_t{0}, i, nullptr));
          } else {
            return nullptr;
          }
        }();
        const auto vctx2 = [&]() -> AlVal {
          if (al_is_null(vinfo)) {
            return vctx1;
          } else {
            return al_list(
              al_nth(int64_t{0}, vctx1),
              al_nth(int64_t{1}, vctx1),
              al_nth(int64_t{2}, vctx1),
              al_put(al_nth(int64_t{3}, vctx1), name, vinfo)
            );
          }
        }();
        return xa_air_opt_gvn_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          al_if(al_is_null(hit), [&]() { return xa_air_opt_gvn_av_add(av, key, xa_air_opt_gvn_def(dst, facts)); }, [&]() { return av; }),
          cold,
          subst,
          al_if(al_truthy(pred), [&]() { return al_put(tests, name, key); }, [&]() { return tests; }),
          nacc,
          sub_chg,
          hi,
          valtbl,
          vctx2,
          al_if(((!al_truthy(hi)) && al_truthy(pred)), [&]() { return al_put(lb1, name, true); }, [&]() { return lb1; })
        );
      }
    }
  }
}

/// Applies branch outcome (and logical complement for proven-fixnum AIR-H comparisons) on just the corresponding edge.
[[nodiscard]] AlVal xa_air_opt_gvn_in_edge(auto state, auto bname) {
  const auto av = al_head(state);
  const auto br = al_tail(state);
  if ((!al_is_pair(br)) || al_eq(al_head(br), al_sym("only"))) {
    return av;
  } else {
    const auto key = al_nth(int64_t{0}, br);
    const auto truth = [&]() -> AlVal {
      if (al_equal(bname, al_nth(int64_t{1}, br))) {
        return al_sym("true");
      } else if (al_equal(bname, al_nth(int64_t{2}, br))) {
        return al_sym("false");
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(truth)) {
      return av;
    } else {
      const auto def = al_get(al_at_c<0>(av), key);
      const auto av1 = xa_air_opt_gvn_av_put(
        av,
        al_cat("?", key),
        al_list(al_head(def), al_nth(int64_t{1}, def), al_nth(int64_t{2}, def), truth)
      );
      const auto nkey = xa_air_opt_gvn_neg_key(key);
      const auto av2 = [&]() -> AlVal {
        if (al_is_null(nkey)) {
          return av1;
        } else {
          const auto ndef = al_get(al_at_c<0>(av), nkey);
          const auto origin = al_if(al_is_null(ndef), [&]() { return def; }, [&]() { return ndef; });
          return xa_air_opt_gvn_av_put(
            av1,
            al_cat("?", nkey),
            al_list(
              al_head(origin),
              al_nth(int64_t{1}, origin),
              al_nth(int64_t{2}, origin),
              (al_eq(truth, al_sym("true")) ? al_sym("false") : al_sym("true"))
            )
          );
        }
      }();
      if (al_is_pair(al_tail(al_tail(al_tail(br))))) {
        return xa_air_opt_gvn_vpred_edge(av2, al_nth(int64_t{3}, br), al_eq(truth, al_sym("true")));
      } else {
        return av2;
      }
    }
  }
}

/// Fast GVN join with dead-edge skipping enabled only after a branch fold (`has-dead-p`).
// local
[[nodiscard]] AlVal xa_air_opt_gvn_in_opt(auto preds, auto exit_m, auto bname, auto has_dead_p) {
  if (!al_is_pair(preds)) {
    return xa_air_opt_gvn_av_empty();
  } else {
    const auto state = al_get(exit_m, al_head(preds));
    if (al_is_null(state)) {
      return xa_air_opt_gvn_av_empty();
    } else if (al_is_null(al_tail(preds))) {
      if (al_is_null(al_tail(state))) {
        return al_head(state);
      } else if (al_truthy(has_dead_p) && al_truthy(xa_air_opt_gvn_edge_dead_p(state, bname))) {
        return al_sym("dead");
      } else {
        return xa_air_opt_gvn_in_edge(state, bname);
      }
    } else if (al_truthy(has_dead_p)) {
      return xa_air_opt_gvn_in_multi(preds, exit_m, bname);
    } else if ((!al_is_pair(al_tail(state))) && (al_at_c<2>(al_head(state)) == int64_t{0})) {
      return xa_air_opt_gvn_av_empty();
    } else if (!(al_truthy(xa_air_opt_gvn_preds_ok_p(al_tail(preds), exit_m)))) {
      return xa_air_opt_gvn_av_empty();
    } else {
      return xa_air_opt_gvn_in_rest(
        al_tail(preds),
        exit_m,
        bname,
        xa_air_opt_gvn_in_edge(state, bname)
      );
    }
  }
}

/// Starts handler or loop-entry paths without facts not proven on each incoming edge; skips dead edges folded away in RPO.
[[nodiscard]] AlVal xa_air_opt_gvn_in(auto preds, auto exit_m, auto bname) {
  return xa_air_opt_gvn_in_opt(preds, exit_m, bname, true);
}

/// Describes a branch only if its defining test is still available after walking the block.
[[nodiscard]] AlVal xa_air_opt_gvn_branch(auto term, auto av, auto tests) {
  if ((!al_is_null(term)) &&
    al_equal(al_str(xa_air_term_op(term)), "br") &&
    (al_len(al_at_c<0>(av)) > int64_t{0})) {
    const auto args = xa_air_term_args(term);
    const auto c = al_head(args);
    const auto name = al_if(al_eq(xa_air_v_op_tag(c), al_sym("var")), [&]() { return xa_air_v_op_arg1(c); }, [&]() { return nullptr; });
    const auto key = al_if(al_is_null(name), [&]() { return nullptr; }, [&]() { return al_get(tests, name); });
    const auto tn = xa_air_v_op_arg1(al_nth(int64_t{1}, args));
    const auto fn = xa_air_v_op_arg1(al_nth(int64_t{2}, args));
    if (al_is_str(key) &&
      (!(al_equal(tn, fn))) &&
      al_equal(al_head(al_get(al_at_c<0>(av), key)), name)) {
      return al_list(key, tn, fn);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Folds a branch using its known predicate or collapses two identical edges.
[[nodiscard]] AlVal xa_air_opt_gvn_term(auto term, auto av, auto tests) {
  if ((!al_is_null(term)) && al_equal(al_str(xa_air_term_op(term)), "br")) {
    const auto args = xa_air_term_args(term);
    const auto c = al_head(args);
    const auto name = al_if(al_eq(xa_air_v_op_tag(c), al_sym("var")), [&]() { return xa_air_v_op_arg1(c); }, [&]() { return nullptr; });
    const auto key = al_if(al_is_null(name), [&]() { return nullptr; }, [&]() { return al_get(tests, name); });
    const auto av_m = al_at_c<0>(av);
    const auto edge = al_if((al_is_str(key) && (al_len(av_m) > int64_t{0})), [&]() { return al_get(av_m, al_cat("?", key)); }, [&]() { return nullptr; });
    const auto truth = [&]() -> AlVal {
      if (al_is_str(key)) {
        if (al_equal(name, al_head(edge))) {
          return al_nth(int64_t{3}, edge);
        } else {
          return nullptr;
        }
      } else {
        return key;
      }
    }();
    const auto a = al_nth(int64_t{1}, args);
    const auto b = al_nth(int64_t{2}, args);
    if (al_eq(truth, al_sym("true")) || al_equal(a, b)) {
      return xa_air_mk_term("jump", al_list(a), xa_air_term_src(term), xa_air_term_attrs(term));
    } else if (al_eq(truth, al_sym("false"))) {
      return xa_air_mk_term("jump", al_list(b), xa_air_term_src(term), xa_air_term_attrs(term));
    } else {
      return term;
    }
  } else {
    return term;
  }
}

/// True when a terminator names no successor block (`ret`, `trap`, tail calls): its block's exit state is never read.
[[nodiscard]] AlVal xa_air_opt_gvn_no_succ_p(auto term) {
  return al_or(
    al_is_null(term),
    [&]() -> AlVal {
      return xa_air_opt_gvn_no_blkref_p(xa_air_term_args(term));
    }
  );
}

/// True when no operand is a `blk-ref` or `sw-arm` CFG edge.
[[nodiscard]] AlVal xa_air_opt_gvn_no_blkref_p(auto args) {
  if (al_is_null(args)) {
    return true;
  } else if (al_is_pair(al_head(args)) &&
    (al_eq(al_head(al_head(args)), al_sym("blk-ref")) ||
      al_eq(al_head(al_head(args)), al_sym("sw-arm")))) {
    return nullptr;
  } else {
    return xa_air_opt_gvn_no_blkref_p(al_tail(args));
  }
}

/// Visits reachable blocks in RPO, keeping separate availability, copy, and predicate tables. An instruction-free
/// terminal (a shared trap or bare `ret`) cannot introduce a normal or exceptional successor. Rewrite any operands but
/// skip its potentially quadratic predecessor intersection, instruction walk, and unused exit-state insertion.
// local
// !unique: edits: !map
[[nodiscard]] AlVal xa_air_opt_gvn_rpo_opt(auto rpo, std::vector<AlVal> blocks, auto pred_m, auto exit_m, auto subst, auto tests, AlMap edits, auto cfg_chg, auto hi, auto valtbl, auto has_hnd, auto vctx) {
  if (al_is_null(rpo)) {
    return al_list(subst, edits, cfg_chg, exit_m, tests);
  } else {
    const auto b = al_head(rpo);
    const auto blk = al_vec_ref(blocks, b);
    const auto bname = xa_air_blk_name(blk);
    const auto bparams = xa_air_blk_params(blk);
    const auto insts = xa_air_blk_insts(blk);
    const auto ni = al_len(insts);
    const auto term0 = xa_air_blk_term(blk);
    const auto battrs = xa_air_blk_attrs(blk);
    if ((ni == int64_t{0}) && al_truthy(xa_air_opt_gvn_no_succ_p(term0))) {
      const auto nt = al_if((al_len(subst) == int64_t{0}), [&]() { return term0; }, [&]() { return xa_air_opt_subst_term(term0, subst); });
      return xa_air_opt_gvn_rpo_opt(
        al_tail(rpo),
        blocks,
        pred_m,
        exit_m,
        subst,
        tests,
        al_if(al_eq(nt, term0), [&]() { return edits; }, [&]() { return al_put(edits, b, xa_air_mk_blk(b, bname, bparams, insts, nt, battrs)); }),
        cfg_chg,
        hi,
        valtbl,
        has_hnd,
        vctx
      );
    } else {
      const auto preds = [&]() -> AlVal {
        if ((b == int64_t{0}) ||
          (al_truthy(has_hnd) && al_truthy(xa_air_opt_tags_has_p(battrs, "handler")))) {
          return nullptr;
        } else {
          return al_get(pred_m, b);
        }
      }();
      const auto in = xa_air_opt_gvn_in_opt(preds, exit_m, bname, cfg_chg);
      if (al_eq(in, al_sym("dead"))) {
        const auto ni2 = al_if((al_len(subst) == int64_t{0}), [&]() { return insts; }, [&]() { return xa_air_opt_subst_insts_if_changed(insts, int64_t{0}, ni, subst); });
        const auto nt2 = al_if((al_len(subst) == int64_t{0}), [&]() { return term0; }, [&]() { return xa_air_opt_subst_term(term0, subst); });
        return xa_air_opt_gvn_rpo_opt(
          al_tail(rpo),
          blocks,
          pred_m,
          al_put(exit_m, b, al_cons(xa_air_opt_gvn_av_empty(), al_sym("dead"))),
          subst,
          tests,
          al_if((al_eq(ni2, insts) && al_eq(nt2, term0)), [&]() { return edits; }, [&]() { return al_put(edits, b, xa_air_mk_blk(b, bname, bparams, ni2, nt2, battrs)); }),
          cfg_chg,
          hi,
          valtbl,
          has_hnd,
          vctx
        );
      } else {
        const auto ir = xa_air_opt_gvn_insts(
          insts,
          int64_t{0},
          ni,
          in,
          al_and((!al_truthy(hi)), [&]() -> AlVal { return xa_air_opt_tags_has_p(battrs, "cold"); }),
          subst,
          tests,
          nullptr,
          nullptr,
          hi,
          valtbl,
          vctx,
          AlMap{}
        );
        const auto av = al_nth(int64_t{1}, ir);
        const auto nsubst = al_nth(int64_t{2}, ir);
        const auto ntests = al_nth(int64_t{3}, ir);
        const auto nvctx = al_nth(int64_t{5}, ir);
        const auto term = al_if((al_len(nsubst) == int64_t{0}), [&]() { return term0; }, [&]() { return xa_air_opt_subst_term(term0, nsubst); });
        const auto nterm = xa_air_opt_gvn_term(term, av, ntests);
        const auto ed_p = al_or(al_nth(int64_t{4}, ir), [&]() -> AlVal { return (!(al_eq(nterm, term0))); });
        const auto no_s = xa_air_opt_gvn_no_succ_p(nterm);
        const auto folded_j = ((!al_truthy(no_s)) &&
          (!(al_eq(nterm, term))) &&
          al_equal(al_str(xa_air_term_op(nterm)), "jump"));
        const auto br0 = al_if((al_truthy(no_s) || al_truthy(folded_j)), [&]() { return nullptr; }, [&]() { return xa_air_opt_gvn_branch_ex(nterm, av, ntests, al_nth(int64_t{6}, ir)); });
        const auto br1 = [&]() -> AlVal {
          if (al_truthy(folded_j)) {
            return al_cons(al_sym("only"), xa_air_v_op_arg1(al_head(xa_air_term_args(nterm))));
          } else if (al_is_null(br0) || al_is_null(nvctx) || (al_len(al_nth(int64_t{3}, nvctx)) == int64_t{0})) {
            return br0;
          } else {
            const auto vi = al_get(al_nth(int64_t{3}, nvctx), xa_air_v_op_arg1(al_head(xa_air_term_args(nterm))));
            if (al_is_null(vi)) {
              return br0;
            } else {
              return al_list(al_nth(int64_t{0}, br0), al_nth(int64_t{1}, br0), al_nth(int64_t{2}, br0), vi);
            }
          }
        }();
        return xa_air_opt_gvn_rpo_opt(
          al_tail(rpo),
          blocks,
          pred_m,
          al_if(al_truthy(no_s), [&]() { return exit_m; }, [&]() { return al_put(exit_m, b, al_cons(av, br1)); }),
          nsubst,
          ntests,
          al_if(al_truthy(ed_p), [&]() { return al_put(edits, b, xa_air_mk_blk(b, bname, bparams, al_nth(int64_t{0}, ir), nterm, battrs)); }, [&]() { return edits; }),
          al_or(cfg_chg, [&]() -> AlVal { return (!(al_eq(nterm, term))); }),
          hi,
          valtbl,
          has_hnd,
          nvctx
        );
      }
    }
  }
}

/// Compatibility wrapper running GVN RPO walk with handler checks enabled.
[[nodiscard]] AlVal xa_air_opt_gvn_rpo(auto rpo, auto blocks, auto pred_m, auto exit_m, auto subst, auto tests, auto edits, auto cfg_chg, auto hi, auto valtbl) {
  return xa_air_opt_gvn_rpo_opt(
    rpo,
    al_narrow<std::vector<AlVal>>(blocks),
    pred_m,
    exit_m,
    subst,
    tests,
    al_if((al_len(edits) == int64_t{0}), [&]() { return AlMap{}; }, [&]() { return xa_air_copy_to_umap(al_map_keys(edits), edits, AlMap{}); }),
    cfg_chg,
    hi,
    valtbl,
    true,
    al_if(al_truthy(hi), [&]() { return nullptr; }, [&]() { return al_list(AlMap{}, AlMap{}, AlMap{}, AlMap{}); })
  );
}

/// In-place `!map` predecessor-edge builder for `xa-air-opt-gvn-preds-opt`; returns `nil` on `h.case`.
// local
// !unique: preds: !map
[[nodiscard]] AlVal xa_air_opt_gvn_preds_u(auto rpo, std::vector<AlVal> blocks, auto blkidx, auto scan_insts_p, int64_t b, auto targs, auto insts, int64_t i, int64_t ni, auto ab_args, AlMap preds) {
  if (al_is_pair(targs)) {
    const auto a = al_head(targs);
    const auto tag = al_if(al_is_pair(a), [&]() { return al_head(a); }, [&]() { return nullptr; });
    const auto s = [&]() -> AlVal {
      if (al_eq(tag, al_sym("blk-ref"))) {
        return al_get(blkidx, al_nth(int64_t{1}, a));
      } else if (al_eq(tag, al_sym("sw-arm"))) {
        const auto bref = al_nth(int64_t{2}, a);
        if (al_is_pair(bref) && al_eq(al_head(bref), al_sym("blk-ref"))) {
          return al_get(blkidx, al_nth(int64_t{1}, bref));
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    }();
    const auto prev = al_if(al_is_null(s), [&]() { return nullptr; }, [&]() { return al_get(preds, s); });
    const auto skip = (al_is_null(s) ||
      al_eq(prev, al_sym("handler")) ||
      (al_is_pair(prev) && (al_head(prev) == b)));
    return xa_air_opt_gvn_preds_u(
      rpo,
      blocks,
      blkidx,
      scan_insts_p,
      b,
      al_tail(targs),
      insts,
      i,
      ni,
      nullptr,
      al_if(al_truthy(skip), [&]() { return preds; }, [&]() { return al_put(preds, s, al_cons(b, prev)); })
    );
  } else if (al_is_pair(ab_args)) {
    const auto a = al_head(ab_args);
    const auto ref = al_if(al_eq(xa_air_v_op_tag(a), al_sym("sw-arm")), [&]() { return al_nth(int64_t{2}, a); }, [&]() { return a; });
    const auto s = al_if(al_eq(xa_air_v_op_tag(ref), al_sym("blk-ref")), [&]() { return al_get(blkidx, al_nth(int64_t{1}, ref)); }, [&]() { return nullptr; });
    return xa_air_opt_gvn_preds_u(
      rpo,
      blocks,
      blkidx,
      scan_insts_p,
      b,
      nullptr,
      insts,
      i,
      ni,
      al_tail(ab_args),
      al_if(al_is_null(s), [&]() { return preds; }, [&]() { return al_put(preds, s, al_sym("handler")); })
    );
  } else if (i < ni) {
    const auto ins = al_vec_ref(insts, i);
    const auto op = xa_air_inst_op(ins);
    if (al_equal(op, "h.case") || al_eq(op, al_sym("h.case"))) {
      return nullptr;
    } else if (al_equal(op, "h.catch.enter") || al_eq(op, al_sym("h.catch.enter"))) {
      return xa_air_opt_gvn_preds_u(
        rpo,
        blocks,
        blkidx,
        scan_insts_p,
        b,
        nullptr,
        insts,
        al_fx_add(i, int64_t{1}),
        ni,
        xa_air_inst_args(ins),
        preds
      );
    } else {
      return xa_air_opt_gvn_preds_u(
        rpo,
        blocks,
        blkidx,
        scan_insts_p,
        b,
        nullptr,
        insts,
        al_fx_add(i, int64_t{1}),
        ni,
        nullptr,
        preds
      );
    }
  } else if (al_is_null(rpo)) {
    return preds;
  } else {
    const auto nb = al_head(rpo);
    const auto blk = al_vec_ref(blocks, nb);
    const auto term = xa_air_blk_term(blk);
    const auto is = al_if(al_truthy(scan_insts_p), [&]() { return xa_air_blk_insts(blk); }, [&]() { return nullptr; });
    return xa_air_opt_gvn_preds_u(
      al_tail(rpo),
      blocks,
      blkidx,
      scan_insts_p,
      nb,
      al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); }),
      is,
      int64_t{0},
      (al_is_null(is) ? int64_t{0} : al_len(is)),
      nullptr,
      preds
    );
  }
}

/// Builds predecessor lists from reachable blocks, skipping instruction scans when no handler/h.case is possible.
[[nodiscard]] AlVal xa_air_opt_gvn_preds_opt(auto rpo, auto blocks, auto blkidx, auto preds, auto scan_insts_p) {
  if (al_is_null(preds)) {
    return nullptr;
  } else {
    return xa_air_opt_gvn_preds_u(
      rpo,
      al_narrow<std::vector<AlVal>>(blocks),
      blkidx,
      scan_insts_p,
      int64_t{0},
      nullptr,
      nullptr,
      int64_t{0},
      int64_t{0},
      nullptr,
      al_if((al_len(preds) == int64_t{0}), [&]() { return AlMap{}; }, [&]() { return xa_air_copy_to_umap(al_map_keys(preds), preds, AlMap{}); })
    );
  }
}

/// Runs availability-driven GVN and branch folding; tracks `h.refine` / `vtag` predicates only when `vtrack-p` is true.
// local
[[nodiscard]] AlVal xa_air_opt_gvn_opt_aux_v(auto blocks, auto blkidx, auto rr_opt, auto hi, auto valtbl, auto has_hnd, auto scan_body_p, auto vtrack_p) {
  const auto nb = al_len(blocks);
  if (!(al_truthy(xa_air_opt_gvn_cands_blks_p(blocks, int64_t{0}, nb, int64_t{0}, hi)))) {
    return al_list(blocks, nullptr, nullptr, rr_opt, nullptr);
  } else if ((nb == int64_t{1}) &&
    (!al_truthy(hi)) &&
    (!al_truthy(has_hnd)) &&
    (!al_truthy(scan_body_p)) &&
    al_truthy(xa_air_opt_gvn_no_succ_p(xa_air_blk_term(al_at_c<0>(blocks))))) {
    const auto blk = al_at_c<0>(blocks);
    const auto insts = xa_air_blk_insts(blk);
    const auto term0 = xa_air_blk_term(blk);
    const auto battrs = xa_air_blk_attrs(blk);
    const auto ir = xa_air_opt_gvn_insts(
      insts,
      int64_t{0},
      al_len(insts),
      xa_air_opt_gvn_av_empty(),
      xa_air_opt_tags_has_p(battrs, "cold"),
      AlMap{},
      AlMap{},
      nullptr,
      nullptr,
      nullptr,
      valtbl,
      al_if(al_truthy(vtrack_p), [&]() { return al_list(AlMap{}, AlMap{}, AlMap{}, AlMap{}); }, [&]() { return nullptr; }),
      AlMap{}
    );
    const auto nsubst = al_nth(int64_t{2}, ir);
    const auto term = al_if((al_len(nsubst) == int64_t{0}), [&]() { return term0; }, [&]() { return xa_air_opt_subst_term(term0, nsubst); });
    if (al_truthy(al_nth(int64_t{4}, ir)) || (!(al_eq(term, term0)))) {
      return al_list(
        std::vector<AlVal>{
          xa_air_mk_blk(
            int64_t{0},
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            al_nth(int64_t{0}, ir),
            term,
            battrs
          ),
        },
        true,
        nullptr,
        rr_opt,
        nullptr
      );
    } else {
      return al_list(blocks, nullptr, nullptr, rr_opt, nullptr);
    }
  } else {
    const auto rr_in = al_if(al_is_null(rr_opt), [&]() { return xa_air_opt_blks_rpo_opt(blocks, blkidx, has_hnd); }, [&]() { return rr_opt; });
    const auto rpo = al_head(rr_in);
    const auto pred_m = xa_air_opt_gvn_preds_opt(
      rpo,
      blocks,
      blkidx,
      AlMap{},
      al_or(hi, [&]() -> AlVal { return al_or(has_hnd, [&]() -> AlVal { return scan_body_p; }); })
    );
    if (al_is_null(pred_m)) {
      return al_list(blocks, nullptr, nullptr, rr_in, nullptr);
    } else {
      const auto rr = xa_air_opt_gvn_rpo_opt(
        rpo,
        al_narrow<std::vector<AlVal>>(blocks),
        pred_m,
        AlMap{},
        AlMap{},
        AlMap{},
        {},
        nullptr,
        hi,
        valtbl,
        has_hnd,
        al_if(al_truthy(vtrack_p), [&]() { return al_list(AlMap{}, AlMap{}, AlMap{}, AlMap{}); }, [&]() { return nullptr; })
      );
      const auto subst = al_nth(int64_t{0}, rr);
      const auto edits = al_nth(int64_t{1}, rr);
      const auto aux = al_list(
        al_nth(int64_t{3}, rr),
        al_nth(int64_t{4}, rr),
        pred_m,
        rr_in,
        al_nth(int64_t{2}, rr)
      );
      if (al_len(edits) == int64_t{0}) {
        return al_list(blocks, nullptr, nullptr, rr_in, aux);
      } else {
        const auto merged = xa_air_opt_h_merge_blks(blocks, int64_t{0}, nb, edits, nullptr);
        const auto all_vis = (xa_list_len(rpo) == nb);
        const auto cfg_chg = al_nth(int64_t{2}, rr);
        return al_list(
          al_if(((al_len(subst) == int64_t{0}) || al_truthy(all_vis)), [&]() { return merged; }, [&]() { return xa_air_opt_apply_subst_blks(merged, int64_t{0}, nb, subst, nullptr); }),
          true,
          cfg_chg,
          al_if(al_truthy(cfg_chg), [&]() { return nullptr; }, [&]() { return rr_in; }),
          aux
        );
      }
    }
  }
}

/// Runs availability-driven GVN and branch folding with precomputed has-hnd and scan-body-p; returns (blocks changed
/// cfg-changed rpo-pair aux), preserving any RPO rebuilt here when edges did not change.
[[nodiscard]] AlVal xa_air_opt_gvn_opt_aux(auto blocks, auto blkidx, auto rr_opt, auto hi, auto valtbl, auto has_hnd, auto scan_body_p) {
  return xa_air_opt_gvn_opt_aux_v(
    blocks,
    blkidx,
    rr_opt,
    hi,
    valtbl,
    has_hnd,
    scan_body_p,
    (!al_truthy(hi))
  );
}

/// Runs availability-driven GVN and branch folding with precomputed has-hnd and scan-body-p;
/// returns (blocks changed cfg-changed rpo-pair) preserving any RPO rebuilt here when edges did not change.
[[nodiscard]] AlVal xa_air_opt_gvn_opt(auto blocks, auto blkidx, auto rr_opt, auto hi, auto valtbl, auto has_hnd, auto scan_body_p) {
  const auto r = xa_air_opt_gvn_opt_aux(blocks, blkidx, rr_opt, hi, valtbl, has_hnd, scan_body_p);
  return al_list(
    al_nth(int64_t{0}, r),
    al_nth(int64_t{1}, r),
    al_nth(int64_t{2}, r),
    al_nth(int64_t{3}, r)
  );
}

/// Jump threading over GVN facts (AIR-H and AIR-L)
/// A join instruction can be bypassed only when it is pure and non-trapping: zero effects, zero op flags (rejecting
/// loads, stores, volatiles, fences, calls, traps, and divs), not `l.load.imm`, not protected, no explicit effects.
[[nodiscard]] AlVal xa_air_opt_jt_pure_insts_p(auto insts, auto i, auto n, auto hi) {
  if (i >= n) {
    return true;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op0 = xa_air_inst_op(ins);
    const auto op = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
    const auto attrs = xa_air_inst_attrs(ins);
    const auto info = xa_air_op_info(op);
    if ((!al_is_null(info)) &&
      (!(al_equal(op, "l.load.imm"))) &&
      (al_truthy(hi) ||
        (al_equal(al_nth(int64_t{0}, info), "l") && al_is_null(xa_air_inst_facts(ins)))) &&
      (((al_nth(int64_t{4}, info) == int64_t{0}) && (al_nth(int64_t{5}, info) == int64_t{0})) ||
        (al_truthy(hi) &&
          al_truthy(xa_air_opt_h_fix2_cmp_p(op)) &&
          al_truthy(xa_air_opt_h_both_fix_attrs_p(attrs)))) &&
      (!al_truthy(xa_air_opt_protected_op_p(op))) &&
      (!al_truthy(xa_air_opt_gvn_special_attrs_p(attrs)))) {
      return xa_air_opt_jt_pure_insts_p(insts, al_fx_add(i, int64_t{1}), n, hi);
    } else {
      return nullptr;
    }
  }
}

/// Returns (cond-name t-ref f-ref) when a block is a bypassable two-way join: not a handler or a loop header, at most
/// `lim` pure non-trapping instructions, and a `br` on a var between two distinct blk-refs not naming the block itself.
[[nodiscard]] AlVal xa_air_opt_jt_cand(auto blk, int64_t lim, auto hi) {
  const auto term = xa_air_blk_term(blk);
  const auto insts = xa_air_blk_insts(blk);
  const auto battrs = xa_air_blk_attrs(blk);
  const auto bname = xa_air_blk_name(blk);
  if ((!al_is_null(term)) &&
    al_equal(al_str(xa_air_term_op(term)), "br") &&
    (al_len(insts) <= lim) &&
    (!(al_truthy(xa_air_opt_tags_has_p(battrs, "handler")))) &&
    (!(al_truthy(xa_air_opt_tags_has_p(battrs, "loop-header"))))) {
    const auto targs = xa_air_term_args(term);
    const auto c = al_nth(int64_t{0}, targs);
    const auto tr = al_nth(int64_t{1}, targs);
    const auto fr = al_nth(int64_t{2}, targs);
    if (al_eq(xa_air_v_op_tag(c), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(tr), al_sym("blk-ref")) &&
      al_eq(xa_air_v_op_tag(fr), al_sym("blk-ref")) &&
      (!(al_equal(xa_air_v_op_arg1(tr), xa_air_v_op_arg1(fr)))) &&
      (!(al_equal(xa_air_v_op_arg1(tr), bname))) &&
      (!(al_equal(xa_air_v_op_arg1(fr), bname))) &&
      al_truthy(xa_air_opt_jt_pure_insts_p(insts, int64_t{0}, al_len(insts), hi))) {
      return al_list(xa_air_v_op_arg1(c), tr, fr);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Lists non-entry candidate joins: up to eight pure instructions at AIR-H, or up to four pure instructions at AIR-L.
/// Reject CFG backedges even without a loop-header attr: incoming args and GVN facts can refer to a prior
/// execution of the join, but the edge evaluator keys both executions by the same SSA names.
[[nodiscard]] AlVal xa_air_opt_jt_find_cands(auto blocks, auto b, auto nb, auto pred_m, auto rpo_num, auto hi, auto acc) {
  if (b >= nb) {
    return acc;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto lim = (al_truthy(hi) ? int64_t{8} : int64_t{4});
    const auto ps = al_if(((b > int64_t{0}) && (al_len(xa_air_blk_insts(blk)) <= lim)), [&]() { return al_get(pred_m, b); }, [&]() { return nullptr; });
    const auto cand = [&]() -> AlVal {
      if (al_is_pair(ps) &&
        al_is_pair(al_tail(ps)) &&
        (!(al_truthy(xa_air_opt_h_has_backedge_p(ps, xa_air_opt_rn_get(rpo_num, b), rpo_num))))) {
        return xa_air_opt_jt_cand(blk, lim, hi);
      } else {
        return nullptr;
      }
    }();
    return xa_air_opt_jt_find_cands(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      pred_m,
      rpo_num,
      hi,
      al_if(al_is_null(cand), [&]() { return acc; }, [&]() { return al_cons(al_cons(b, cand), acc); })
    );
  }
}

/// Low three bits (the tag) of an integer word, BigInt-safe so an out-of-range constant can never reach `fxand`.
[[nodiscard]] AlVal xa_air_opt_jt_low3(auto n) {
  if (al_truthy(xa_air_l_fixnum_fits(n))) {
    return (n & int64_t{7});
  } else {
    const auto r = al_mod(n, int64_t{8});
    if (r < int64_t{0}) {
      return (r + int64_t{8});
    } else {
      return r;
    }
  }
}

/// Value info used by threading evaluation: ('b . n) exact word bits (always fixnum-sized), ('t . k) known low-3-bit
/// tag, or nil. Reads an immediate as a raw i64 (`raw`, AIR-L ops) or as a tagged fixnum (AIR-H ops and h.const);
/// a fixnum outside +-2^57 has a tagged word beyond the fixnum range, so it yields only its tag 0.
[[nodiscard]] AlVal xa_air_opt_jt_imm_info(auto o, auto raw) {
  const auto tg = xa_air_v_op_tag(o);
  if (al_eq(tg, al_sym("imm-i"))) {
    const auto n = xa_air_v_op_arg1(o);
    if (!(al_is_int(n) && (!al_is_f64(n)) && al_truthy(xa_air_l_fixnum_fits(n)))) {
      return nullptr;
    } else if (al_truthy(raw)) {
      return al_cons(al_sym("b"), n);
    } else if ((n >= int64_t{-144115188075855872LL}) && (n <= int64_t{144115188075855871LL})) {
      return al_cons(al_sym("b"), (n * int64_t{8}));
    } else {
      return al_cons(true, int64_t{0});
    }
  } else if (al_eq(tg, al_sym("imm-nil"))) {
    return al_cons(al_sym("b"), int64_t{7});
  } else if (al_eq(tg, al_sym("imm-t")) || al_eq(tg, al_sym("imm-sym"))) {
    return xa_air_opt_jt_facts_info(al_list(al_list("kind", "symbol")));
  } else {
    return nullptr;
  }
}

/// Derives value info from a fact list (fix, tag or kind facts); a tag-7 value is exactly nil.
[[nodiscard]] AlVal xa_air_opt_jt_facts_info(auto flist) {
  const auto tg = xa_air_opt_h_facts_known_tag(flist);
  if (tg == int64_t{7}) {
    return al_cons(al_sym("b"), int64_t{7});
  } else if (tg >= int64_t{0}) {
    return al_cons(true, tg);
  } else {
    return nullptr;
  }
}

/// Value info proven by a val-producing definition: constants, pointer tagging, fixnum words, or its facts.
[[nodiscard]] AlVal xa_air_opt_jt_def_info(auto ins) {
  const auto op0 = xa_air_inst_op(ins);
  const auto op = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
  const auto args = xa_air_inst_args(ins);
  if (al_equal(op, "h.const") && al_is_pair(args)) {
    const auto ci = xa_air_opt_jt_imm_info(al_head(args), nullptr);
    if (al_is_null(ci)) {
      return xa_air_opt_jt_facts_info(xa_air_inst_facts(ins));
    } else {
      return ci;
    }
  } else if (al_equal(op, "l.tag") &&
    al_is_pair(args) &&
    al_is_pair(al_tail(args)) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("imm-i"))) {
    const auto tg = xa_air_v_op_arg1(al_nth(int64_t{1}, args));
    if (!(al_is_int(tg) && (tg >= int64_t{0}) && (tg <= int64_t{6}))) {
      return nullptr;
    } else {
      return al_cons(true, tg);
    }
  } else if (al_equal(op, "l.fix.word")) {
    return al_cons(true, int64_t{0});
  } else {
    return xa_air_opt_jt_facts_info(xa_air_inst_facts(ins));
  }
}

/// Records value info for val block parameters carrying fix/tag/kind facts.
[[nodiscard]] AlVal xa_air_opt_jt_param_info(auto params, auto cst) {
  if (al_is_null(params)) {
    return cst;
  } else {
    const auto p = al_head(params);
    const auto inf = al_if(al_equal(al_str(xa_air_v_param_type(p)), "val"), [&]() { return xa_air_opt_jt_facts_info(xa_air_v_param_facts(p)); }, [&]() { return nullptr; });
    return xa_air_opt_jt_param_info(
      al_tail(params),
      al_if(al_is_null(inf), [&]() { return cst; }, [&]() { return al_put(cst, xa_air_v_param_name(p), inf); })
    );
  }
}

/// Records value info for every single-destination val or constant i64 definition in a block's instructions.
[[nodiscard]] AlVal xa_air_opt_jt_inst_info(auto insts, auto i, auto n, auto cst) {
  if (i >= n) {
    return cst;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto dsts = xa_air_inst_dsts(ins);
    const auto dty = al_if((al_is_pair(dsts) && al_is_null(al_tail(dsts))), [&]() { return al_str(xa_air_v_dst_type(al_head(dsts))); }, [&]() { return ""; });
    const auto inf = [&]() -> AlVal {
      if (al_equal(dty, "val")) {
        return xa_air_opt_jt_def_info(ins);
      } else if (al_equal(dty, "i64") &&
        al_equal(al_str(xa_air_inst_op(ins)), "l.add") &&
        al_is_pair(xa_air_inst_args(ins)) &&
        al_is_pair(al_tail(xa_air_inst_args(ins))) &&
        al_equal(al_nth(int64_t{1}, xa_air_inst_args(ins)), sexp(al_sym("imm-i"), int64_t{0}))) {
        return xa_air_opt_jt_imm_info(al_head(xa_air_inst_args(ins)), true);
      } else {
        return nullptr;
      }
    }();
    return xa_air_opt_jt_inst_info(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      al_if(al_is_null(inf), [&]() { return cst; }, [&]() { return al_put(cst, xa_air_v_dst_name(al_head(dsts)), inf); })
    );
  }
}

/// Records value info for one block's parameters and instructions unless the block was already scanned.
[[nodiscard]] AlVal xa_air_opt_jt_scan_blk(auto blocks, auto b, auto cst) {
  if (!(al_is_null(al_get(cst, b)))) {
    return cst;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto c1 = xa_air_opt_jt_param_info(xa_air_blk_params(blk), al_put(cst, b, true));
    const auto insts = xa_air_blk_insts(blk);
    return xa_air_opt_jt_inst_info(insts, int64_t{0}, al_len(insts), c1);
  }
}

/// Records value info for a list of block ids.
[[nodiscard]] AlVal xa_air_opt_jt_scan_blks(auto blocks, auto bs, auto cst) {
  if (!al_is_pair(bs)) {
    return cst;
  } else {
    return xa_air_opt_jt_scan_blks(
      blocks,
      al_tail(bs),
      xa_air_opt_jt_scan_blk(blocks, al_head(bs), cst)
    );
  }
}

/// Builds the name -> value-info map from candidate joins and their predecessors only (where edge constants are
/// defined), keeping the threader linear in the size of the candidate neighbourhoods for both AIR-H and AIR-L.
[[nodiscard]] AlVal xa_air_opt_jt_const_scan(auto cands, auto blocks, auto pred_m, auto cst) {
  if (al_is_null(cands)) {
    return cst;
  } else {
    const auto b = al_head(al_head(cands));
    return xa_air_opt_jt_const_scan(
      al_tail(cands),
      blocks,
      pred_m,
      xa_air_opt_jt_scan_blks(
        blocks,
        al_get(pred_m, b),
        xa_air_opt_jt_scan_blk(blocks, b, cst)
      )
    );
  }
}

/// Resolves an operand to value info: evaluated join results first, then scanned definitions, declared facts, and
/// immediates. `cst` is (info-map . valtbl).
[[nodiscard]] AlVal xa_air_opt_jt_info(auto o, auto raw, auto kap, auto cst) {
  if (al_eq(xa_air_v_op_tag(o), al_sym("var"))) {
    const auto nm = xa_air_v_op_arg1(o);
    const auto k = xa_air_opt_jt_aget(kap, nm);
    if (!al_is_null(k)) {
      return k;
    } else {
      const auto c = al_get(al_head(cst), nm);
      if (al_is_null(c)) {
        return xa_air_opt_jt_val_facts_info(nm, al_tail(cst));
      } else {
        return c;
      }
    }
  } else {
    return xa_air_opt_jt_imm_info(o, raw);
  }
}

/// Value info from the declared facts of a val-typed SSA name, or nil for any other type.
[[nodiscard]] AlVal xa_air_opt_jt_val_facts_info(auto nm, auto valtbl) {
  const auto e = xa_air_v_val_entry(nm, valtbl);
  if (al_is_pair(e) && al_truthy(xa_air_v_type_is_p(al_nth(int64_t{1}, e), "val"))) {
    return xa_air_opt_jt_facts_info(al_nth(int64_t{2}, e));
  } else {
    return nullptr;
  }
}

/// Wraps a boolean as exact b1 value info.
[[nodiscard]] AlVal xa_air_opt_jt_b1(auto v) {
  return al_cons(al_sym("b"), (al_truthy(v) ? int64_t{1} : int64_t{0}));
}

/// Equality (`eqp`) or inequality of two operands: same var, two exact words, or a word whose tag rules out the other.
[[nodiscard]] AlVal xa_air_opt_jt_eq_info(auto eqp, auto a0, auto a1, auto a, auto b) {
  const auto same = [&]() -> AlVal {
    if (al_eq(xa_air_v_op_tag(a0), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(a1), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(a0), xa_air_v_op_arg1(a1))) {
      return al_sym("yes");
    } else if (al_is_null(a) || al_is_null(b)) {
      return nullptr;
    } else if (al_eq(al_head(a), al_sym("b")) && al_eq(al_head(b), al_sym("b"))) {
      if (al_tail(a) == al_tail(b)) {
        return al_sym("yes");
      } else {
        return al_sym("no");
      }
    } else if (al_eq(al_head(a), al_sym("b")) && al_eq(al_head(b), true)) {
      if (xa_air_opt_jt_low3(al_tail(a)) == al_tail(b)) {
        return nullptr;
      } else {
        return al_sym("no");
      }
    } else if (al_eq(al_head(a), true) && al_eq(al_head(b), al_sym("b"))) {
      if (xa_air_opt_jt_low3(al_tail(b)) == al_tail(a)) {
        return nullptr;
      } else {
        return al_sym("no");
      }
    } else if (!(al_tail(a) == al_tail(b))) {
      return al_sym("no");
    } else {
      return nullptr;
    }
  }();
  if (al_is_null(same)) {
    return nullptr;
  } else {
    return xa_air_opt_jt_b1((al_truthy(eqp) ? al_eq(same, al_sym("yes")) : al_eq(same, al_sym("no"))));
  }
}

/// Bitwise and of two infos: fixnum-sized exact words fold, and masking a word with 7 yields its tag.
[[nodiscard]] AlVal xa_air_opt_jt_and_info(auto a, auto b) {
  if (al_eq(al_head(a), al_sym("b")) && al_eq(al_head(b), al_sym("b"))) {
    if (al_truthy(xa_air_l_fixnum_fits(al_tail(a))) && al_truthy(xa_air_l_fixnum_fits(al_tail(b)))) {
      return al_cons(al_sym("b"), (al_tail(a) & al_tail(b)));
    } else if (al_tail(b) == int64_t{7}) {
      return al_cons(al_sym("b"), xa_air_opt_jt_low3(al_tail(a)));
    } else if (al_tail(a) == int64_t{7}) {
      return al_cons(al_sym("b"), xa_air_opt_jt_low3(al_tail(b)));
    } else {
      return nullptr;
    }
  } else if (al_eq(al_head(a), true) && al_eq(al_head(b), al_sym("b")) && (al_tail(b) == int64_t{7})) {
    return al_cons(al_sym("b"), al_tail(a));
  } else if (al_eq(al_head(a), al_sym("b")) && al_eq(al_head(b), true) && (al_tail(a) == int64_t{7})) {
    return al_cons(al_sym("b"), al_tail(b));
  } else {
    return nullptr;
  }
}

/// Folds `h.is kind x` from x's value info through the AIR-H fact satisfaction and disjointness rules.
[[nodiscard]] AlVal xa_air_opt_jt_is_info(auto kind, auto x) {
  if (al_is_null(x)) {
    return nullptr;
  } else {
    const auto tg = al_if(al_eq(al_head(x), al_sym("b")), [&]() { return xa_air_opt_jt_low3(al_tail(x)); }, [&]() { return al_tail(x); });
    const auto f = al_if((tg == int64_t{0}), [&]() { return "fix"; }, [&]() { return al_list("tag", tg); });
    if (al_truthy(xa_air_opt_h_fact_satisfy_p(f, kind))) {
      return xa_air_opt_jt_b1(true);
    } else if (al_truthy(xa_air_opt_h_fact_disjoint_p(f, kind))) {
      return xa_air_opt_jt_b1(nullptr);
    } else {
      return nullptr;
    }
  }
}

/// Evaluates one pure join instruction (operands already parameter-substituted) to value info, or nil when unknown.
/// `dty` is the result type and `oty` the operand type of a raw AIR-L op: arithmetic, masking and ordered comparisons
/// are evaluated only at i64, since narrower integer types wrap, and exact-word equality only on i64, val or ptr words.
/// `l.fix.word` clears the low three bits (as both backends do).
[[nodiscard]] AlVal xa_air_opt_jt_eval_op(auto op, auto args, auto kap, auto cst, auto dty, auto oty) {
  const auto raw = ((al_len(op) > int64_t{1}) && (al_at_c<0>(op) == int64_t{108}));
  const auto a0 = al_if(al_is_pair(args), [&]() { return al_head(args); }, [&]() { return nullptr; });
  const auto a1 = al_if((al_is_pair(args) && al_is_pair(al_tail(args))), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return nullptr; });
  const auto a = al_if(al_is_null(a0), [&]() { return nullptr; }, [&]() { return xa_air_opt_jt_info(a0, raw, kap, cst); });
  const auto b = al_if(al_is_null(a1), [&]() { return nullptr; }, [&]() { return xa_air_opt_jt_info(a1, raw, kap, cst); });
  if (al_equal(op, "h.const")) {
    return a;
  } else if (al_equal(op, "l.val.bits")) {
    if (al_eq(xa_air_v_op_tag(a0), al_sym("var"))) {
      return a;
    } else {
      return nullptr;
    }
  } else if (al_equal(op, "l.fix.word")) {
    if (al_is_pair(a) && al_eq(al_head(a), al_sym("b"))) {
      return al_cons(al_sym("b"), (al_tail(a) - xa_air_opt_jt_low3(al_tail(a))));
    } else {
      return al_cons(true, int64_t{0});
    }
  } else if (al_equal(op, "h.null?")) {
    if (al_is_null(a)) {
      return nullptr;
    } else if (al_eq(al_head(a), al_sym("b"))) {
      return xa_air_opt_jt_b1((al_tail(a) == int64_t{7}));
    } else {
      return xa_air_opt_jt_b1((al_tail(a) == int64_t{7}));
    }
  } else if (al_equal(op, "h.is")) {
    if (al_eq(xa_air_v_op_tag(a0), al_sym("imm-kind"))) {
      return xa_air_opt_jt_is_info(xa_air_v_op_arg1(a0), b);
    } else {
      return nullptr;
    }
  } else if (al_equal(op, "h.eq") || al_equal(op, "h.ne")) {
    return xa_air_opt_jt_eq_info(al_equal(op, "h.eq"), a0, a1, a, b);
  } else if (al_equal(op, "l.eq") || al_equal(op, "l.ne")) {
    const auto ok = al_or(
      xa_air_v_type_is_p(oty, "i64"),
      [&]() -> AlVal {
        return al_or(
          xa_air_v_type_is_p(oty, "val"),
          [&]() -> AlVal {
            return xa_air_v_type_is_p(oty, "ptr");
          }
        );
      }
    );
    return xa_air_opt_jt_eq_info(
      al_equal(op, "l.eq"),
      a0,
      a1,
      al_if(al_truthy(ok), [&]() { return a; }, [&]() { return nullptr; }),
      al_if(al_truthy(ok), [&]() { return b; }, [&]() { return nullptr; })
    );
  } else if (al_is_null(a) || al_is_null(b)) {
    return nullptr;
  } else if (al_equal(op, "l.and")) {
    if (al_truthy(xa_air_v_type_is_p(dty, "i64"))) {
      return xa_air_opt_jt_and_info(a, b);
    } else {
      return nullptr;
    }
  } else if (!(al_eq(al_head(a), al_sym("b")) && al_eq(al_head(b), al_sym("b")))) {
    return nullptr;
  } else if (al_truthy(xa_air_opt_l_cmp_op_p(op))) {
    if (al_truthy(xa_air_v_type_is_p(oty, "i64"))) {
      return xa_air_opt_jt_b1(al_tail(xa_air_opt_l_eval_cmp(op, al_tail(a), al_tail(b))));
    } else {
      return nullptr;
    }
  } else if (al_truthy(xa_air_opt_l_bin_op_p(op))) {
    if (al_truthy(xa_air_v_type_is_p(dty, "i64"))) {
      const auto r = xa_air_opt_l_eval_bin(op, al_tail(a), al_tail(b));
      if ((!al_is_null(r)) && al_truthy(xa_air_l_fixnum_fits(al_tail(r)))) {
        return al_cons(al_sym("b"), al_tail(r));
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

/// Type of the first SSA var among an instruction's operands, or nil when it has none.
[[nodiscard]] AlVal xa_air_opt_jt_opnd_ty(auto args, auto valtbl) {
  if (al_is_null(args)) {
    return nullptr;
  } else if (al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var"))) {
    return xa_air_v_val_type(xa_air_v_op_arg1(al_head(args)), valtbl);
  } else {
    return xa_air_opt_jt_opnd_ty(al_tail(args), valtbl);
  }
}

/// Looks up a name in a small association list of (name . value) bindings, or nil.
[[nodiscard]] AlVal xa_air_opt_jt_aget(auto al, auto nm) {
  if (al_is_null(al)) {
    return nullptr;
  } else if (al_equal(al_head(al_head(al)), nm)) {
    return al_tail(al_head(al));
  } else {
    return xa_air_opt_jt_aget(al_tail(al), nm);
  }
}

/// Tests whether an operand list mentions a var bound in `sig`.
[[nodiscard]] AlVal xa_air_opt_jt_args_bound_p(auto args, auto sig) {
  if (al_is_null(args)) {
    return nullptr;
  } else if (al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var")) &&
    (!(al_is_null(xa_air_opt_jt_aget(sig, xa_air_v_op_arg1(al_head(args))))))) {
    return true;
  } else {
    return xa_air_opt_jt_args_bound_p(al_tail(args), sig);
  }
}

/// Substitutes join parameters (and earlier reused join results) in an operand list, keeping it when none applies.
[[nodiscard]] AlVal xa_air_opt_jt_subst_args(auto args, auto sig) {
  if (al_is_null(sig) || (!(al_truthy(xa_air_opt_jt_args_bound_p(args, sig))))) {
    return args;
  } else {
    return xa_air_opt_jt_subst_args_loop(args, sig, nullptr);
  }
}

/// Rebuilds an operand list with `sig` bindings applied.
[[nodiscard]] AlVal xa_air_opt_jt_subst_args_loop(auto args, auto sig, auto acc) {
  if (al_is_null(args)) {
    return al_reverse(acc);
  } else {
    const auto a = al_head(args);
    const auto r = al_if(al_eq(xa_air_v_op_tag(a), al_sym("var")), [&]() { return xa_air_opt_jt_aget(sig, xa_air_v_op_arg1(a)); }, [&]() { return nullptr; });
    return xa_air_opt_jt_subst_args_loop(
      al_tail(args),
      sig,
      al_cons(al_if(al_is_null(r), [&]() { return a; }, [&]() { return r; }), acc)
    );
  }
}

/// Truth of GVN predicate `key` (or its logical complement) on the edge from a predecessor with exit state `st` into `bname`.
[[nodiscard]] AlVal xa_air_opt_jt_key_truth(auto st, auto bname, auto key) {
  const auto e = al_get(al_at_c<0>(al_head(st)), al_cat("?", key));
  const auto tr = al_if(al_is_pair(e), [&]() { return al_nth(int64_t{3}, e); }, [&]() { return nullptr; });
  const auto br = al_tail(st);
  if (!al_is_null(tr)) {
    return tr;
  } else if ((!al_is_pair(br)) ||
    al_eq(al_head(br), al_sym("only")) ||
    al_equal(al_nth(int64_t{1}, br), al_nth(int64_t{2}, br))) {
    return nullptr;
  } else if (al_equal(al_nth(int64_t{0}, br), key)) {
    if (al_equal(bname, al_nth(int64_t{1}, br))) {
      return al_sym("true");
    } else if (al_equal(bname, al_nth(int64_t{2}, br))) {
      return al_sym("false");
    } else {
      return nullptr;
    }
  } else {
    const auto nk = xa_air_opt_gvn_neg_key(key);
    if ((!al_is_null(nk)) && al_equal(al_nth(int64_t{0}, br), nk)) {
      if (al_equal(bname, al_nth(int64_t{1}, br))) {
        return al_sym("false");
      } else if (al_equal(bname, al_nth(int64_t{2}, br))) {
        return al_sym("true");
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Evaluates a join block's instructions along one edge: exact infos where computable, else GVN predicate truths and
/// available equivalent values from the predecessor's exit state `st`. `sig` and `kap` are association lists.
/// Returns (sig . kap).
[[nodiscard]] AlVal xa_air_opt_jt_eval_insts(auto insts, auto i, auto n, auto sig, auto kap, auto st, auto bname, auto hi, auto valtbl, auto cst) {
  if (i >= n) {
    return al_cons(sig, kap);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op0 = xa_air_inst_op(ins);
    const auto op = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
    const auto dsts = xa_air_inst_dsts(ins);
    const auto d0 = al_if((al_is_pair(dsts) && al_is_null(al_tail(dsts))), [&]() { return xa_air_v_dst_name(al_head(dsts)); }, [&]() { return nullptr; });
    const auto args0 = xa_air_inst_args(ins);
    const auto args = xa_air_opt_jt_subst_args(args0, sig);
    const auto raw_p = ((al_len(op) > int64_t{1}) && (al_at_c<0>(op) == int64_t{108}));
    const auto info = [&]() -> AlVal {
      if (al_is_null(d0)) {
        return nullptr;
      } else {
        return xa_air_opt_jt_eval_op(
          op,
          args,
          kap,
          cst,
          al_if(al_truthy(raw_p), [&]() { return xa_air_v_dst_type(al_head(dsts)); }, [&]() { return nullptr; }),
          al_if(al_truthy(raw_p), [&]() { return xa_air_opt_jt_opnd_ty(args0, valtbl); }, [&]() { return nullptr; })
        );
      }
    }();
    const auto key = al_if((al_is_str(d0) && al_truthy(xa_air_opt_gvn_op_p(op, hi))), [&]() { return xa_air_opt_gvn_key(op, args, xa_air_inst_attrs(ins), hi, valtbl); }, [&]() { return nullptr; });
    const auto tr = al_if(al_is_null(key), [&]() { return nullptr; }, [&]() { return xa_air_opt_jt_key_truth(st, bname, key); });
    const auto hit = al_if(al_is_null(key), [&]() { return nullptr; }, [&]() { return al_get(al_at_c<0>(al_head(st)), key); });
    return xa_air_opt_jt_eval_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      al_if(al_is_pair(hit), [&]() { return al_cons(al_cons(d0, al_list(al_sym("var"), al_head(hit))), sig); }, [&]() { return sig; }),
      [&]() -> AlVal {
        if ((!al_is_null(info)) && al_is_pair(hit)) {
          return al_cons(al_cons(d0, info), al_cons(al_cons(al_head(hit), info), kap));
        } else if (!al_is_null(info)) {
          return al_cons(al_cons(d0, info), kap);
        } else if (al_eq(tr, al_sym("true"))) {
          return al_cons(al_cons(d0, xa_air_opt_jt_b1(true)), kap);
        } else if (al_eq(tr, al_sym("false"))) {
          return al_cons(al_cons(d0, xa_air_opt_jt_b1(nullptr)), kap);
        } else {
          return kap;
        }
      }(),
      st,
      bname,
      hi,
      valtbl,
      cst
    );
  }
}

/// Decides a join's branch condition on one edge: exact evaluated info, else the GVN predicate truth of the
/// (substituted) condition on the edge. Returns 'true, 'false or nil.
[[nodiscard]] AlVal xa_air_opt_jt_cond_truth(auto c, auto sig, auto kap, auto tests, auto st, auto bname, auto cst) {
  const auto r = xa_air_opt_jt_aget(sig, c);
  const auto cop = al_if(al_is_null(r), [&]() { return al_list(al_sym("var"), c); }, [&]() { return r; });
  const auto inf = xa_air_opt_jt_info(cop, true, kap, cst);
  if (al_is_pair(inf) && al_eq(al_head(inf), al_sym("b")) && (al_tail(inf) == int64_t{0})) {
    return al_sym("false");
  } else if (al_is_pair(inf) && al_eq(al_head(inf), al_sym("b")) && (al_tail(inf) == int64_t{1})) {
    return al_sym("true");
  } else if (!(al_eq(xa_air_v_op_tag(cop), al_sym("var")))) {
    return nullptr;
  } else {
    const auto tk = al_get(tests, xa_air_v_op_arg1(cop));
    if (al_is_str(tk)) {
      return xa_air_opt_jt_key_truth(st, bname, tk);
    } else if (al_eq(tk, al_sym("true")) || al_eq(tk, al_sym("false"))) {
      return tk;
    } else {
      return nullptr;
    }
  }
}

/// Returns a predecessor terminator's single blk-ref to block `bname` (jump or br only), or nil.
[[nodiscard]] AlVal xa_air_opt_jt_edge_ref(auto pblk, auto bname) {
  const auto term = xa_air_blk_term(pblk);
  if (al_is_null(term)) {
    return nullptr;
  } else {
    const auto top = al_str(xa_air_term_op(term));
    if (!(al_equal(top, "jump") || al_equal(top, "br"))) {
      return nullptr;
    } else {
      return xa_air_opt_jt_edge_ref_loop(xa_air_term_args(term), bname, nullptr, int64_t{0});
    }
  }
}

/// Scans terminator operands for blk-refs to `bname`, returning the ref only when there is exactly one.
[[nodiscard]] AlVal xa_air_opt_jt_edge_ref_loop(auto args, auto bname, auto found, int64_t cnt) {
  if (al_is_null(args)) {
    if (cnt == int64_t{1}) {
      return found;
    } else {
      return nullptr;
    }
  } else if (al_eq(xa_air_v_op_tag(al_head(args)), al_sym("blk-ref")) &&
    al_equal(xa_air_v_op_arg1(al_head(args)), bname)) {
    return xa_air_opt_jt_edge_ref_loop(
      al_tail(args),
      bname,
      al_head(args),
      al_fx_add(cnt, int64_t{1})
    );
  } else {
    return xa_air_opt_jt_edge_ref_loop(al_tail(args), bname, found, cnt);
  }
}

/// Binds join parameter names to a predecessor's edge arguments as an association list.
[[nodiscard]] AlVal xa_air_opt_jt_bind_params(auto params, auto args, auto sig) {
  if (al_is_null(params) || al_is_null(args)) {
    return sig;
  } else {
    return xa_air_opt_jt_bind_params(
      al_tail(params),
      al_tail(args),
      al_cons(al_cons(xa_air_v_param_name(al_head(params)), al_head(args)), sig)
    );
  }
}

/// Decides one predecessor edge into candidate `cand` = (b c t-ref f-ref): returns (p b s-ref o-name sig0) when the
/// branch outcome is known on that edge, else nil.
[[nodiscard]] AlVal xa_air_opt_jt_decide_edge(auto p, auto pref, auto cand, auto blk, auto st, auto tests, auto cst, auto hi, auto valtbl) {
  const auto bparams = xa_air_blk_params(blk);
  const auto pargs = xa_air_v_op_arg2(pref);
  if (!(xa_list_len(bparams) == xa_list_len(pargs))) {
    return nullptr;
  } else {
    const auto sig0 = xa_air_opt_jt_bind_params(bparams, pargs, nullptr);
    const auto bname = xa_air_blk_name(blk);
    const auto insts = xa_air_blk_insts(blk);
    const auto ev = xa_air_opt_jt_eval_insts(
      insts,
      int64_t{0},
      al_len(insts),
      sig0,
      nullptr,
      st,
      bname,
      hi,
      valtbl,
      cst
    );
    const auto truth = xa_air_opt_jt_cond_truth(
      al_nth(int64_t{1}, cand),
      al_head(ev),
      al_tail(ev),
      tests,
      st,
      bname,
      cst
    );
    const auto tref = al_nth(int64_t{2}, cand);
    const auto fref = al_nth(int64_t{3}, cand);
    if (al_eq(truth, al_sym("true"))) {
      return al_list(p, al_head(cand), tref, xa_air_v_op_arg1(fref), sig0);
    } else if (al_eq(truth, al_sym("false"))) {
      return al_list(p, al_head(cand), fref, xa_air_v_op_arg1(tref), sig0);
    } else {
      return nullptr;
    }
  }
}

/// Collects the decided predecessor edges of one candidate join.
[[nodiscard]] AlVal xa_air_opt_jt_decide_preds(auto preds, auto cand, auto blk, auto blocks, auto exit_m, auto tests, auto cst, auto hi, auto valtbl, auto acc) {
  if (al_is_null(preds)) {
    return acc;
  } else {
    const auto p = al_head(preds);
    const auto st = al_get(exit_m, p);
    const auto pref = [&]() -> AlVal {
      if (al_is_null(st) ||
        al_truthy(xa_air_opt_gvn_edge_dead_p(st, xa_air_blk_name(blk))) ||
        (al_is_null(xa_air_blk_params(blk)) &&
          ((!al_is_pair(al_tail(st))) || al_eq(al_head(al_tail(st)), al_sym("only"))) &&
          (al_len(al_at_c<0>(al_head(st))) == int64_t{0}))) {
        return nullptr;
      } else {
        return xa_air_opt_jt_edge_ref(al_vec_ref(blocks, p), xa_air_blk_name(blk));
      }
    }();
    const auto dec = al_if(al_is_null(pref), [&]() { return nullptr; }, [&]() { return xa_air_opt_jt_decide_edge(p, pref, cand, blk, st, tests, cst, hi, valtbl); });
    return xa_air_opt_jt_decide_preds(
      al_tail(preds),
      cand,
      blk,
      blocks,
      exit_m,
      tests,
      cst,
      hi,
      valtbl,
      al_if(al_is_null(dec), [&]() { return acc; }, [&]() { return al_cons(dec, acc); })
    );
  }
}

/// Collects decided edges across all candidate joins.
[[nodiscard]] AlVal xa_air_opt_jt_decide_cands(auto cands, auto blocks, auto exit_m, auto tests, auto pred_m, auto cst, auto hi, auto valtbl, auto acc) {
  if (al_is_null(cands)) {
    return acc;
  } else {
    const auto cand = al_head(cands);
    return xa_air_opt_jt_decide_cands(
      al_tail(cands),
      blocks,
      exit_m,
      tests,
      pred_m,
      cst,
      hi,
      valtbl,
      xa_air_opt_jt_decide_preds(
        al_get(pred_m, al_head(cand)),
        cand,
        al_vec_ref(blocks, al_head(cand)),
        blocks,
        exit_m,
        tests,
        cst,
        hi,
        valtbl,
        acc
      )
    );
  }
}

/// Maps a block's parameter and destination names to its id.
[[nodiscard]] AlVal xa_air_opt_jt_blk_defs(auto insts, auto i, auto n, auto b, auto m) {
  if (i >= n) {
    return m;
  } else {
    return xa_air_opt_jt_blk_defs(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      b,
      xa_air_opt_jt_dsts_put(xa_air_inst_dsts(al_vec_ref(insts, i)), b, m)
    );
  }
}

/// Maps each destination name to block id `b`.
[[nodiscard]] AlVal xa_air_opt_jt_dsts_put(auto dsts, auto b, auto m) {
  if (al_is_null(dsts)) {
    return m;
  } else {
    return xa_air_opt_jt_dsts_put(al_tail(dsts), b, al_put(m, xa_air_v_dst_name(al_head(dsts)), b));
  }
}

/// Maps each block parameter name to block id `b`.
[[nodiscard]] AlVal xa_air_opt_jt_params_put(auto params, auto b, auto m) {
  if (al_is_null(params)) {
    return m;
  } else {
    return xa_air_opt_jt_params_put(
      al_tail(params),
      b,
      al_put(m, xa_air_v_param_name(al_head(params)), b)
    );
  }
}

/// Maps every name defined by a decided join (parameters and instruction results) to the join's id.
[[nodiscard]] AlVal xa_air_opt_jt_defs_map(auto decs, auto blocks, auto m) {
  if (al_is_null(decs)) {
    return m;
  } else {
    const auto b = al_nth(int64_t{1}, al_head(decs));
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    return xa_air_opt_jt_defs_map(
      al_tail(decs),
      blocks,
      xa_air_opt_jt_blk_defs(
        insts,
        int64_t{0},
        al_len(insts),
        b,
        xa_air_opt_jt_params_put(xa_air_blk_params(blk), b, m)
      )
    );
  }
}

/// Records block `b` as a use site of the decided join defining SSA name `nm` (other than the join itself).
[[nodiscard]] AlVal xa_air_opt_jt_use_name(auto nm, auto b, auto defs_m, auto acc) {
  const auto d = al_get(defs_m, nm);
  if (al_is_null(d) || (d == b)) {
    return acc;
  } else {
    const auto prev = al_get(acc, d);
    if (al_is_pair(prev) && (al_head(prev) == b)) {
      return acc;
    } else {
      return al_put(acc, d, al_cons(b, prev));
    }
  }
}

/// Records use sites for the SSA names among a blk-ref's edge arguments.
[[nodiscard]] AlVal xa_air_opt_jt_use_args(auto args, auto b, auto defs_m, auto acc) {
  if (al_is_null(args)) {
    return acc;
  } else if (al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var"))) {
    return xa_air_opt_jt_use_args(
      al_tail(args),
      b,
      defs_m,
      xa_air_opt_jt_use_name(xa_air_v_op_arg1(al_head(args)), b, defs_m, acc)
    );
  } else {
    return xa_air_opt_jt_use_args(al_tail(args), b, defs_m, acc);
  }
}

/// Records use sites for every SSA name in an operand list, including blk-ref and sw-arm edge arguments.
[[nodiscard]] AlVal xa_air_opt_jt_use_ops(auto ops, auto b, auto defs_m, auto acc) {
  if (al_is_null(ops)) {
    return acc;
  } else {
    const auto op = al_head(ops);
    const auto tag = al_if(al_is_pair(op), [&]() { return al_head(op); }, [&]() { return nullptr; });
    return xa_air_opt_jt_use_ops(
      al_tail(ops),
      b,
      defs_m,
      [&]() -> AlVal {
        if (al_eq(tag, al_sym("var"))) {
          return xa_air_opt_jt_use_name(al_nth(int64_t{1}, op), b, defs_m, acc);
        } else if (al_eq(tag, al_sym("blk-ref"))) {
          return xa_air_opt_jt_use_args(al_nth(int64_t{2}, op), b, defs_m, acc);
        } else if (al_eq(tag, al_sym("sw-arm")) &&
          al_is_pair(al_nth(int64_t{2}, op)) &&
          al_eq(al_head(al_nth(int64_t{2}, op)), al_sym("blk-ref"))) {
          return xa_air_opt_jt_use_args(al_nth(int64_t{2}, al_nth(int64_t{2}, op)), b, defs_m, acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Records the use sites in one block's instructions.
[[nodiscard]] AlVal xa_air_opt_jt_use_insts(auto insts, auto i, auto n, auto b, auto defs_m, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    return xa_air_opt_jt_use_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      b,
      defs_m,
      xa_air_opt_jt_use_ops(xa_air_inst_args(al_vec_ref(insts, i)), b, defs_m, acc)
    );
  }
}

/// Records the use sites in one block's instructions and terminator.
[[nodiscard]] AlVal xa_air_opt_jt_use_blk(auto blocks, auto b, auto defs_m, auto acc) {
  const auto blk = al_vec_ref(blocks, b);
  const auto insts = xa_air_blk_insts(blk);
  const auto a1 = xa_air_opt_jt_use_insts(insts, int64_t{0}, al_len(insts), b, defs_m, acc);
  const auto term = xa_air_blk_term(blk);
  if (al_is_null(term)) {
    return a1;
  } else {
    return xa_air_opt_jt_use_ops(xa_air_term_args(term), b, defs_m, a1);
  }
}

/// Maps each decided join id to the other blocks that use one of its names, scanning every block.
[[nodiscard]] AlVal xa_air_opt_jt_use_blocks(auto blocks, auto b, auto nb, auto defs_m, auto acc) {
  if (b >= nb) {
    return acc;
  } else {
    return xa_air_opt_jt_use_blocks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      defs_m,
      xa_air_opt_jt_use_blk(blocks, b, defs_m, acc)
    );
  }
}

/// Same map, scanning only the RPO suffix after the earliest decided join: every reachable use of a join's names
/// is dominated by that join and so follows it in RPO, and unreachable blocks stay unreachable after threading.
[[nodiscard]] AlVal xa_air_opt_jt_use_rpo(auto rpo, int64_t skip, auto blocks, auto defs_m, auto acc) {
  if (al_is_null(rpo)) {
    return acc;
  } else if (skip > int64_t{0}) {
    return xa_air_opt_jt_use_rpo(al_tail(rpo), al_fx_sub(skip, int64_t{1}), blocks, defs_m, acc);
  } else {
    return xa_air_opt_jt_use_rpo(
      al_tail(rpo),
      int64_t{0},
      blocks,
      defs_m,
      xa_air_opt_jt_use_blk(blocks, al_head(rpo), defs_m, acc)
    );
  }
}

/// Smallest RPO position among the decided joins.
[[nodiscard]] AlVal xa_air_opt_jt_min_rpo(auto decs, auto rpo_num, int64_t m) {
  if (al_is_null(decs)) {
    return m;
  } else {
    const auto r = xa_air_opt_rn_get(rpo_num, al_nth(int64_t{1}, al_head(decs)));
    return xa_air_opt_jt_min_rpo(
      al_tail(decs),
      rpo_num,
      al_if(((!al_is_null(r)) && (r < m)), [&]() { return r; }, [&]() { return m; })
    );
  }
}

/// Tests whether some decided edge bypasses a join whose names are used outside it (a dominance check is then needed).
[[nodiscard]] AlVal xa_air_opt_jt_need_dom_p(auto decs, auto uses_m) {
  if (al_is_null(decs)) {
    return nullptr;
  } else if (al_is_pair(al_get(uses_m, al_nth(int64_t{1}, al_head(decs))))) {
    return true;
  } else {
    return xa_air_opt_jt_need_dom_p(al_tail(decs), uses_m);
  }
}

/// Substitutes the bypassed join's parameters in the chosen successor's edge arguments; 'bad if an argument names
/// one of the join's instruction results, which the predecessor cannot supply.
[[nodiscard]] AlVal xa_air_opt_jt_subst_sargs(auto args, auto sig0, auto b, auto defs_m, auto acc) {
  if (al_is_null(args)) {
    return al_reverse(acc);
  } else {
    const auto a = al_head(args);
    const auto nm = al_if(al_eq(xa_air_v_op_tag(a), al_sym("var")), [&]() { return xa_air_v_op_arg1(a); }, [&]() { return nullptr; });
    const auto r = al_if(al_is_null(nm), [&]() { return nullptr; }, [&]() { return xa_air_opt_jt_aget(sig0, nm); });
    if (!al_is_null(r)) {
      return xa_air_opt_jt_subst_sargs(al_tail(args), sig0, b, defs_m, al_cons(r, acc));
    } else if (al_is_str(nm) && al_equal(al_get(defs_m, nm), b)) {
      return al_sym("bad");
    } else {
      return xa_air_opt_jt_subst_sargs(al_tail(args), sig0, b, defs_m, al_cons(a, acc));
    }
  }
}

/// Intersects two dominator-tree paths (Cooper-Harvey-Kennedy) by RPO number; -1 stands for the virtual root that
/// joins the entry and handler roots.
[[nodiscard]] int64_t xa_air_opt_jt_isect(int64_t a, int64_t b, auto idom, auto rpo_num, int64_t fuel) {
  if ((a < int64_t{0}) || (b < int64_t{0}) || (fuel <= int64_t{0})) {
    return int64_t{-1};
  } else if (a == b) {
    return a;
  } else if (xa_air_opt_rn_get(rpo_num, a) > xa_air_opt_rn_get(rpo_num, b)) {
    const auto pa = al_get(idom, a);
    if (al_is_null(pa) || (pa == a)) {
      return int64_t{-1};
    } else {
      return xa_air_opt_jt_isect(pa, b, idom, rpo_num, al_fx_sub(fuel, int64_t{1}));
    }
  } else {
    const auto pb = al_get(idom, b);
    if (al_is_null(pb) || (pb == b)) {
      return int64_t{-1};
    } else {
      return xa_air_opt_jt_isect(a, pb, idom, rpo_num, al_fx_sub(fuel, int64_t{1}));
    }
  }
}

/// Folds the processed predecessors of a block into its immediate-dominator candidate.
[[nodiscard]] AlVal xa_air_opt_jt_idom_preds(auto ps, auto cur, auto idom, auto rpo_num, int64_t fuel) {
  if (!al_is_pair(ps)) {
    return cur;
  } else if (al_is_null(al_get(idom, al_head(ps)))) {
    return xa_air_opt_jt_idom_preds(al_tail(ps), cur, idom, rpo_num, fuel);
  } else if (al_is_null(cur)) {
    return xa_air_opt_jt_idom_preds(al_tail(ps), al_head(ps), idom, rpo_num, fuel);
  } else {
    return xa_air_opt_jt_idom_preds(
      al_tail(ps),
      xa_air_opt_jt_isect(al_head(ps), al_narrow<int64_t>(cur), idom, rpo_num, fuel),
      idom,
      rpo_num,
      fuel
    );
  }
}

/// One RPO pass of the iterative dominator computation; returns (idom . changed). Roots (entry, handler targets)
/// are their own immediate dominators.
[[nodiscard]] AlVal xa_air_opt_jt_idom_pass(auto rpo, auto pred_m, auto idom, auto rpo_num, int64_t fuel, auto chg) {
  if (al_is_null(rpo)) {
    return al_cons(idom, chg);
  } else {
    const auto b = al_head(rpo);
    const auto ps = al_get(pred_m, b);
    if ((b == int64_t{0}) || (!al_is_pair(ps))) {
      return xa_air_opt_jt_idom_pass(
        al_tail(rpo),
        pred_m,
        al_if(al_is_null(al_get(idom, b)), [&]() { return al_put(idom, b, b); }, [&]() { return idom; }),
        rpo_num,
        fuel,
        chg
      );
    } else {
      const auto nd = xa_air_opt_jt_idom_preds(ps, nullptr, idom, rpo_num, fuel);
      if (al_is_null(nd) || al_equal(nd, al_get(idom, b))) {
        return xa_air_opt_jt_idom_pass(al_tail(rpo), pred_m, idom, rpo_num, fuel, chg);
      } else {
        return xa_air_opt_jt_idom_pass(al_tail(rpo), pred_m, al_put(idom, b, nd), rpo_num, fuel, true);
      }
    }
  }
}

/// Computes immediate dominators over GVN's RPO and predecessor map, or nil if not stable within a few passes.
[[nodiscard]] AlVal xa_air_opt_jt_idom(auto rpo, auto pred_m, auto rpo_num, auto idom, int64_t rem) {
  const auto r = xa_air_opt_jt_idom_pass(
    rpo,
    pred_m,
    idom,
    rpo_num,
    al_fx_add(xa_air_opt_rn_count(rpo_num), int64_t{2}),
    nullptr
  );
  if (al_is_null(al_tail(r))) {
    return al_head(r);
  } else if (rem <= int64_t{1}) {
    return nullptr;
  } else {
    return xa_air_opt_jt_idom(rpo, pred_m, rpo_num, al_head(r), al_fx_sub(rem, int64_t{1}));
  }
}

/// Tests whether `o` dominates block `x` by walking x's immediate-dominator chain.
[[nodiscard]] AlVal xa_air_opt_jt_dom_p(int64_t o, int64_t x, auto idom, int64_t fuel) {
  if (o == x) {
    return true;
  } else if (fuel <= int64_t{0}) {
    return nullptr;
  } else {
    const auto p = al_get(idom, x);
    if (al_is_null(p) || (p < int64_t{0}) || (p == x)) {
      return nullptr;
    } else {
      return xa_air_opt_jt_dom_p(o, p, idom, al_fx_sub(fuel, int64_t{1}));
    }
  }
}

/// Tests whether every block in `us` is dominated by `o`.
[[nodiscard]] AlVal xa_air_opt_jt_all_dom_p(auto us, auto o, auto idom, int64_t fuel) {
  if (al_is_null(us)) {
    return true;
  } else if (al_truthy(xa_air_opt_jt_dom_p(al_narrow<int64_t>(o), al_head(us), idom, fuel))) {
    return xa_air_opt_jt_all_dom_p(al_tail(us), o, idom, fuel);
  } else {
    return nullptr;
  }
}

/// A bypass of join `b` toward `s` keeps every outside use of b's names fresh when those uses lie in the dominator
/// subtree of the other successor `o`, `o` is entered only from `b`, and `s` is outside that subtree: any path from
/// `s` to such a use must then pass through `b`. `dm` is (idom . pred-m) over the unthreaded CFG.
[[nodiscard]] AlVal xa_air_opt_jt_dom_ok_p(auto b, auto o, auto s, auto us, auto dm) {
  const auto idom = al_head(dm);
  const auto ops = al_if(al_is_null(o), [&]() { return nullptr; }, [&]() { return al_get(al_tail(dm), o); });
  const auto fuel = al_fx_add(al_len(idom), int64_t{2});
  return al_and(
    (!al_is_null(o)),
    [&]() -> AlVal {
      return al_and(
        (!(o == int64_t{0})),
        [&]() -> AlVal {
          return al_and(
            (!al_is_null(s)),
            [&]() -> AlVal {
              return al_and(
                al_is_pair(ops),
                [&]() -> AlVal {
                  return al_and(
                    al_is_null(al_tail(ops)),
                    [&]() -> AlVal {
                      return al_and(
                        (al_head(ops) == b),
                        [&]() -> AlVal {
                          return al_and(
                            (!(al_truthy(xa_air_opt_jt_dom_p(al_narrow<int64_t>(o), al_narrow<int64_t>(s), idom, fuel)))),
                            [&]() -> AlVal {
                              return xa_air_opt_jt_all_dom_p(us, o, idom, fuel);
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

/// Maps only instruction-defined names (excluding block parameters) of decided joins to their join id.
[[nodiscard]] AlVal xa_air_opt_jt_inst_defs_map(auto decs, auto blocks, auto m) {
  if (al_is_null(decs)) {
    return m;
  } else {
    const auto b = al_nth(int64_t{1}, al_head(decs));
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, b));
    return xa_air_opt_jt_inst_defs_map(
      al_tail(decs),
      blocks,
      xa_air_opt_jt_blk_defs(insts, int64_t{0}, al_len(insts), b, m)
    );
  }
}

/// Renames a join's block parameters with a fresh `__jt<bid>` suffix; returns `(renamed-params subst-map var-args)`
/// or nil if any renamed name collides with `valtbl`.
[[nodiscard]] AlVal xa_air_opt_jt_rename_params(auto params, auto sfx, auto valtbl, auto pacc, auto sm, auto vacc) {
  if (al_is_null(params)) {
    return al_list(al_reverse(pacc), sm, al_reverse(vacc));
  } else {
    const auto p = al_head(params);
    const auto nm = xa_air_v_param_name(p);
    const auto nnm = al_cat(nm, sfx);
    if (!(al_is_null(xa_air_v_val_entry(nnm, valtbl)))) {
      return nullptr;
    } else {
      const auto np = al_if(al_is_null(xa_air_v_param_facts(p)), [&]() { return al_list(nnm, xa_air_v_param_type(p)); }, [&]() { return al_list(nnm, xa_air_v_param_type(p), xa_air_v_param_facts(p)); });
      return xa_air_opt_jt_rename_params(
        al_tail(params),
        sfx,
        valtbl,
        al_cons(np, pacc),
        al_put(sm, nm, al_list(al_sym("var"), nnm)),
        al_cons(al_list(al_sym("var"), nnm), vacc)
      );
    }
  }
}

/// Reconstructs the predecessor's edge argument list in the exact order of `bparams` from `sig0`.
[[nodiscard]] AlVal xa_air_opt_jt_sig_args(auto bparams, auto sig0, auto acc) {
  if (al_is_null(bparams)) {
    return al_reverse(acc);
  } else {
    const auto v = xa_air_opt_jt_aget(sig0, xa_air_v_param_name(al_head(bparams)));
    if (al_is_null(v)) {
      return nullptr;
    } else {
      return xa_air_opt_jt_sig_args(al_tail(bparams), sig0, al_cons(v, acc));
    }
  }
}

/// Tests whether decided edge `p -> b -> s` qualifies for AIR-H single-pred parameter lifting:
/// `b` has parameters, zero instruction defs of `b` escape `b`, `s` is a non-handler/non-loop parameter-less
/// block whose sole predecessor is `b`, `s` dominates all outside uses of `b` and does not dominate `p`.
[[nodiscard]] AlVal xa_air_opt_jt_lift_ok_p(auto p, auto b, auto s, auto sref, auto blocks, auto us, auto inst_uses_m, auto cr, auto lifts_m, auto lift_tgts_m, auto valtbl) {
  const auto blk = al_vec_ref(blocks, b);
  const auto bparams = xa_air_blk_params(blk);
  const auto idom = al_head(cr);
  const auto fuel = al_fx_add(al_len(idom), int64_t{2});
  const auto prev = al_get(lifts_m, b);
  if (al_is_null(s) || (s == int64_t{0}) || (s == b) || (p == b) || (p == s)) {
    return nullptr;
  } else if (al_is_null(bparams) || al_is_pair(xa_air_v_op_arg2(sref))) {
    return nullptr;
  } else if (!(al_is_null(al_get(inst_uses_m, b)))) {
    return nullptr;
  } else if (!al_is_null(prev)) {
    return ((al_nth(int64_t{0}, prev) == s) &&
      (!(al_truthy(xa_air_opt_jt_dom_p(al_narrow<int64_t>(s), al_narrow<int64_t>(p), idom, fuel)))));
  } else if (al_has(lift_tgts_m, b) || al_has(lift_tgts_m, s) || al_has(lifts_m, s)) {
    return nullptr;
  } else {
    const auto sblk = al_vec_ref(blocks, s);
    const auto sattrs = xa_air_blk_attrs(sblk);
    const auto sps = al_get(al_tail(cr), s);
    return al_and(
      al_is_null(xa_air_blk_params(sblk)),
      [&]() -> AlVal {
        return al_and(
          (!(al_truthy(xa_air_opt_tags_has_p(sattrs, "handler")))),
          [&]() -> AlVal {
            return al_and(
              (!(al_truthy(xa_air_opt_tags_has_p(sattrs, "loop-header")))),
              [&]() -> AlVal {
                return al_and(
                  al_is_pair(sps),
                  [&]() -> AlVal {
                    return al_and(
                      al_is_null(al_tail(sps)),
                      [&]() -> AlVal {
                        return al_and(
                          (al_head(sps) == b),
                          [&]() -> AlVal {
                            return al_and(
                              (!(al_truthy(xa_air_opt_jt_dom_p(al_narrow<int64_t>(s), al_narrow<int64_t>(p), idom, fuel)))),
                              [&]() -> AlVal {
                                return al_and(
                                  xa_air_opt_jt_all_dom_p(us, s, idom, fuel),
                                  [&]() -> AlVal {
                                    return (!(al_is_null(xa_air_opt_jt_rename_params(
                                      bparams,
                                      al_cat("__jt", al_str(b)),
                                      valtbl,
                                      nullptr,
                                      AlMap{},
                                      nullptr
                                    ))));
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
}

/// Validates decided edges, returning `(oks . lifts-m)` where `oks` are `(p join-name new-ref)` rewrites and
/// `lifts-m` maps lifted join ids `b -> (list s renamed-params subst-m var-args sname orig-params)`.
[[nodiscard]] AlVal xa_air_opt_jt_valid_loop(auto decs, auto blocks, auto blkidx, auto defs_m, auto uses_m, auto inst_uses_m, auto cr, auto hi, auto valtbl, auto oks, auto lifts_m, auto lift_tgts_m) {
  if (al_is_null(decs)) {
    return al_cons(oks, lifts_m);
  } else {
    const auto dec = al_head(decs);
    const auto p = al_nth(int64_t{0}, dec);
    const auto b = al_nth(int64_t{1}, dec);
    const auto s_ref = al_nth(int64_t{2}, dec);
    const auto s_name = xa_air_v_op_arg1(s_ref);
    const auto nargs = xa_air_opt_jt_subst_sargs(
      xa_air_v_op_arg2(s_ref),
      al_nth(int64_t{4}, dec),
      b,
      defs_m,
      nullptr
    );
    const auto us = al_get(uses_m, b);
    const auto ok = [&]() -> AlVal {
      if (al_eq(nargs, al_sym("bad"))) {
        return nullptr;
      } else if (al_is_null(us)) {
        return true;
      } else if (al_is_null(cr)) {
        return nullptr;
      } else {
        return xa_air_opt_jt_dom_ok_p(
          b,
          al_get(blkidx, al_nth(int64_t{3}, dec)),
          al_get(blkidx, s_name),
          us,
          cr
        );
      }
    }();
    if (al_truthy(ok)) {
      return xa_air_opt_jt_valid_loop(
        al_tail(decs),
        blocks,
        blkidx,
        defs_m,
        uses_m,
        inst_uses_m,
        cr,
        hi,
        valtbl,
        al_cons(al_list(
          p,
          xa_air_blk_name(al_vec_ref(blocks, b)),
          al_list(al_sym("blk-ref"), s_name, nargs)
        ), oks),
        lifts_m,
        lift_tgts_m
      );
    } else {
      const auto s = al_if((al_truthy(hi) && (!al_is_null(cr)) && al_is_null(nargs)), [&]() { return al_get(blkidx, s_name); }, [&]() { return nullptr; });
      if ((!al_is_null(s)) &&
        al_truthy(xa_air_opt_jt_lift_ok_p(
          p,
          b,
          s,
          s_ref,
          blocks,
          us,
          inst_uses_m,
          cr,
          lifts_m,
          lift_tgts_m,
          valtbl
        ))) {
        const auto blk = al_vec_ref(blocks, b);
        const auto bparams = xa_air_blk_params(blk);
        const auto pargs = xa_air_opt_jt_sig_args(bparams, al_nth(int64_t{4}, dec), nullptr);
        if (al_is_null(pargs)) {
          return xa_air_opt_jt_valid_loop(
            al_tail(decs),
            blocks,
            blkidx,
            defs_m,
            uses_m,
            inst_uses_m,
            cr,
            hi,
            valtbl,
            oks,
            lifts_m,
            lift_tgts_m
          );
        } else {
          const auto prev = al_get(lifts_m, b);
          const auto nlifts = [&]() -> AlVal {
            if (!al_is_null(prev)) {
              return lifts_m;
            } else {
              const auto rn = xa_air_opt_jt_rename_params(
                bparams,
                al_cat("__jt", al_str(b)),
                valtbl,
                nullptr,
                AlMap{},
                nullptr
              );
              return al_put(lifts_m, b, al_list(
                s,
                al_nth(int64_t{0}, rn),
                al_nth(int64_t{1}, rn),
                al_nth(int64_t{2}, rn),
                s_name,
                bparams
              ));
            }
          }();
          const auto ntgts = al_if((!al_is_null(prev)), [&]() { return lift_tgts_m; }, [&]() { return al_put(lift_tgts_m, s, b); });
          return xa_air_opt_jt_valid_loop(
            al_tail(decs),
            blocks,
            blkidx,
            defs_m,
            uses_m,
            inst_uses_m,
            cr,
            hi,
            valtbl,
            al_cons(al_list(p, xa_air_blk_name(blk), al_list(al_sym("blk-ref"), s_name, pargs)), oks),
            nlifts,
            ntgts
          );
        }
      } else {
        return xa_air_opt_jt_valid_loop(
          al_tail(decs),
          blocks,
          blkidx,
          defs_m,
          uses_m,
          inst_uses_m,
          cr,
          hi,
          valtbl,
          oks,
          lifts_m,
          lift_tgts_m
        );
      }
    }
  }
}

/// Substitutes renamed parameters across all instructions of a lifted join block.
[[nodiscard]] AlVal xa_air_opt_jt_subst_insts_vec(auto insts, auto i, auto n, auto sm, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    return xa_air_opt_jt_subst_insts_vec(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      sm,
      al_cons(xa_air_opt_subst_inst(al_vec_ref(insts, i), sm), acc)
    );
  }
}

/// Builds `target-id -> orig-params` from `lifts-m` so `xa-air-opt-jt-apply` installs lifted parameters in O(1).
[[nodiscard]] AlVal xa_air_opt_jt_lift_tgts_map(auto ks, auto lifts_m, auto m) {
  if (al_is_null(ks)) {
    return m;
  } else {
    const auto ent = al_get(lifts_m, al_head(ks));
    return xa_air_opt_jt_lift_tgts_map(
      al_tail(ks),
      lifts_m,
      al_put(m, al_nth(int64_t{0}, ent), al_nth(int64_t{5}, ent))
    );
  }
}

/// Replaces terminator blk-refs to bypassed joins (assoc list name -> new ref) in one operand list.
[[nodiscard]] AlVal xa_air_opt_jt_rewrite_args(auto args, auto reps, auto acc) {
  if (al_is_null(args)) {
    return al_reverse(acc);
  } else {
    const auto a = al_head(args);
    const auto hit = al_if(al_eq(xa_air_v_op_tag(a), al_sym("blk-ref")), [&]() { return xa_air_opt_jt_rep_get(reps, xa_air_v_op_arg1(a)); }, [&]() { return nullptr; });
    return xa_air_opt_jt_rewrite_args(
      al_tail(args),
      reps,
      al_cons(al_if(al_is_null(hit), [&]() { return a; }, [&]() { return hit; }), acc)
    );
  }
}

/// Looks up the replacement blk-ref recorded for a bypassed join name in a (name . ref) list.
[[nodiscard]] AlVal xa_air_opt_jt_rep_get(auto reps, auto nm) {
  if (al_is_null(reps)) {
    return nullptr;
  } else if (al_equal(al_head(al_head(reps)), nm)) {
    return al_tail(al_head(reps));
  } else {
    return xa_air_opt_jt_rep_get(al_tail(reps), nm);
  }
}

/// Groups threading rewrites by predecessor id: p -> assoc list (join-name . new-ref).
[[nodiscard]] AlVal xa_air_opt_jt_group(auto oks, auto m) {
  if (al_is_null(oks)) {
    return m;
  } else {
    const auto ok = al_head(oks);
    const auto p = al_nth(int64_t{0}, ok);
    return xa_air_opt_jt_group(
      al_tail(oks),
      al_put(m, p, al_cons(al_cons(al_nth(int64_t{1}, ok), al_nth(int64_t{2}, ok)), al_get(m, p)))
    );
  }
}

/// Applies grouped terminator rewrites and any single-pred lifted parameters to the block vector,
/// rewriting terminator blk-refs before applying `sm` so threaded edges out of a lifted join rename cleanly.
[[nodiscard]] AlVal xa_air_opt_jt_apply(auto blocks, auto b, auto nb, auto grp, auto lifts_m, auto ltgt_m, auto acc) {
  if (b >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto reps = al_get(grp, b);
    const auto lift = al_if(al_is_null(lifts_m), [&]() { return nullptr; }, [&]() { return al_get(lifts_m, b); });
    const auto lpar = al_if(al_is_null(ltgt_m), [&]() { return nullptr; }, [&]() { return al_get(ltgt_m, b); });
    const auto nblk = [&]() -> AlVal {
      if (al_is_null(reps) && al_is_null(lift) && al_is_null(lpar)) {
        return blk;
      } else if (!al_is_null(lift)) {
        const auto nparams = al_nth(int64_t{1}, lift);
        const auto sm = al_nth(int64_t{2}, lift);
        const auto vargs = al_nth(int64_t{3}, lift);
        const auto sname = al_nth(int64_t{4}, lift);
        const auto insts = xa_air_blk_insts(blk);
        const auto ninsts = xa_air_opt_jt_subst_insts_vec(insts, int64_t{0}, al_len(insts), sm, nullptr);
        const auto term0 = xa_air_blk_term(blk);
        const auto reps1 = al_cons(al_cons(sname, al_list(al_sym("blk-ref"), sname, vargs)), reps);
        const auto term1 = xa_air_opt_collapse_same_br(
          xa_air_mk_term(
            xa_air_term_op(term0),
            xa_air_opt_jt_rewrite_args(xa_air_term_args(term0), reps1, nullptr),
            xa_air_term_src(term0),
            xa_air_term_attrs(term0)
          )
        );
        const auto nterm = xa_air_opt_subst_term(term1, sm);
        return xa_air_mk_blk(
          xa_air_blk_id(blk),
          xa_air_blk_name(blk),
          nparams,
          ninsts,
          nterm,
          xa_air_blk_attrs(blk)
        );
      } else {
        const auto term = xa_air_blk_term(blk);
        const auto nterm = [&]() -> AlVal {
          if (al_is_null(reps)) {
            return term;
          } else {
            return xa_air_opt_collapse_same_br(
              xa_air_mk_term(
                xa_air_term_op(term),
                xa_air_opt_jt_rewrite_args(xa_air_term_args(term), reps, nullptr),
                xa_air_term_src(term),
                xa_air_term_attrs(term)
              )
            );
          }
        }();
        const auto nparams = al_if(al_is_null(lpar), [&]() { return xa_air_blk_params(blk); }, [&]() { return lpar; });
        return xa_air_mk_blk(
          xa_air_blk_id(blk),
          xa_air_blk_name(blk),
          nparams,
          xa_air_blk_insts(blk),
          nterm,
          xa_air_blk_attrs(blk)
        );
      }
    }();
    return xa_air_opt_jt_apply(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      grp,
      lifts_m,
      ltgt_m,
      al_cons(nblk, acc)
    );
  }
}

/// Threads every predecessor edge whose target join's branch the GVN dataflow state decides, sending it straight to
/// the known successor; returns the rewritten blocks, or nil when nothing was threaded. Joins whose names are used
/// later are dominance-checked on GVN's unchanged CFG (and AIR-H also lifts parameters onto a single-pred target
/// when all outside uses lie under that target).
[[nodiscard]] AlVal xa_air_opt_jt(auto blocks, auto blkidx, auto aux, auto hi, auto valtbl) {
  const auto exit_m = al_nth(int64_t{0}, aux);
  const auto tests = al_nth(int64_t{1}, aux);
  const auto pred_m = al_nth(int64_t{2}, aux);
  const auto rr = al_nth(int64_t{3}, aux);
  const auto nb = al_len(blocks);
  const auto cands = xa_air_opt_jt_find_cands(blocks, int64_t{0}, nb, pred_m, al_tail(rr), hi, nullptr);
  if (al_is_null(cands)) {
    return nullptr;
  } else {
    const auto cst = al_cons(xa_air_opt_jt_const_scan(cands, blocks, pred_m, AlMap{}), valtbl);
    const auto decs = xa_air_opt_jt_decide_cands(
      cands,
      blocks,
      exit_m,
      tests,
      pred_m,
      cst,
      hi,
      valtbl,
      nullptr
    );
    if (al_is_null(decs)) {
      return nullptr;
    } else {
      const auto defs_m = xa_air_opt_jt_defs_map(decs, blocks, AlMap{});
      const auto rpo_ok = ((!(al_truthy(al_nth(int64_t{4}, aux)))) && al_is_pair(rr));
      const auto min_rpo = al_if((al_truthy(rpo_ok) && (al_len(defs_m) > int64_t{0})), [&]() { return al_fx_add(xa_air_opt_jt_min_rpo(decs, al_tail(rr), nb), int64_t{1}); }, [&]() { return int64_t{0}; });
      const auto uses_m = [&]() -> AlVal {
        if (al_len(defs_m) == int64_t{0}) {
          return defs_m;
        } else if (al_truthy(rpo_ok)) {
          return xa_air_opt_jt_use_rpo(al_head(rr), min_rpo, blocks, defs_m, AlMap{});
        } else {
          return xa_air_opt_jt_use_blocks(blocks, int64_t{0}, nb, defs_m, AlMap{});
        }
      }();
      const auto need_dom = al_and(rpo_ok, [&]() -> AlVal { return xa_air_opt_jt_need_dom_p(decs, uses_m); });
      const auto idom = al_if(al_truthy(need_dom), [&]() { return xa_air_opt_jt_idom(al_head(rr), pred_m, al_tail(rr), AlMap{}, int64_t{6}); }, [&]() { return nullptr; });
      const auto cr = al_if(al_is_null(idom), [&]() { return nullptr; }, [&]() { return al_cons(idom, pred_m); });
      const auto idefs_m = al_if(al_is_null(cr), [&]() { return AlMap{}; }, [&]() { return xa_air_opt_jt_inst_defs_map(decs, blocks, AlMap{}); });
      const auto iuses_m = [&]() -> AlVal {
        if (al_len(idefs_m) == int64_t{0}) {
          return idefs_m;
        } else if (al_truthy(rpo_ok)) {
          return xa_air_opt_jt_use_rpo(al_head(rr), min_rpo, blocks, idefs_m, AlMap{});
        } else {
          return xa_air_opt_jt_use_blocks(blocks, int64_t{0}, nb, idefs_m, AlMap{});
        }
      }();
      const auto vr = xa_air_opt_jt_valid_loop(
        decs,
        blocks,
        blkidx,
        defs_m,
        uses_m,
        iuses_m,
        cr,
        hi,
        valtbl,
        nullptr,
        AlMap{},
        AlMap{}
      );
      const auto oks = al_head(vr);
      const auto lifts_m = al_tail(vr);
      if (al_is_null(oks)) {
        return nullptr;
      } else {
        const auto has_lifts = (al_len(lifts_m) > int64_t{0});
        const auto ltgt_m = al_if(al_truthy(has_lifts), [&]() { return xa_air_opt_jt_lift_tgts_map(al_map_keys(lifts_m), lifts_m, AlMap{}); }, [&]() { return nullptr; });
        return xa_air_opt_jt_apply(
          blocks,
          int64_t{0},
          nb,
          xa_air_opt_jt_group(oks, AlMap{}),
          al_if(al_truthy(has_lifts), [&]() { return lifts_m; }, [&]() { return nullptr; }),
          ltgt_m,
          nullptr
        );
      }
    }
  }
}

/// Pure read-only AIR-H opcodes eligible for first-instruction Partial Redundancy Elimination across a join.
[[nodiscard]] AlVal xa_air_opt_h_pre_op_p(auto op) {
  return (al_equal(op, "h.str.byte") ||
    al_equal(op, "h.str.len") ||
    al_equal(op, "h.vec.len") ||
    al_equal(op, "h.car") ||
    al_equal(op, "h.cdr"));
}

/// Classifies every predecessor of candidate join `s` into HIT `(p . (pref . vhit))` or MISS `(p . (pref . iargs))`.
/// Returns `(hits . misses)` or nil if any predecessor cannot be safely rewritten.
[[nodiscard]] AlVal xa_air_opt_h_pre_classify(auto preds, auto sname, auto sparams, auto npar, auto op, auto iargs0, auto dty, auto f0, auto attrs, auto blocks, auto exit_m, auto valtbl, auto hits, auto misses) {
  if (al_is_null(preds)) {
    return al_cons(hits, misses);
  } else {
    const auto p = al_head(preds);
    const auto st = al_get(exit_m, p);
    const auto pref = al_if((al_is_null(st) || al_truthy(xa_air_opt_gvn_edge_dead_p(st, sname))), [&]() { return nullptr; }, [&]() { return xa_air_opt_jt_edge_ref(al_vec_ref(blocks, p), sname); });
    if (al_is_null(pref)) {
      return nullptr;
    } else {
      const auto pargs = xa_air_v_op_arg2(pref);
      if (!(xa_list_len(pargs) == npar)) {
        return nullptr;
      } else {
        const auto sig = xa_air_opt_jt_bind_params(sparams, pargs, nullptr);
        const auto iargs = xa_air_opt_jt_subst_args(iargs0, sig);
        const auto key = xa_air_opt_gvn_key(op, iargs, attrs, true, valtbl);
        const auto hit = al_if(al_is_null(key), [&]() { return nullptr; }, [&]() { return al_get(al_at_c<0>(al_head(st)), key); });
        if (al_is_pair(hit) &&
          al_truthy(xa_air_type_eq_p(dty, al_nth(int64_t{1}, hit))) &&
          (al_is_null(f0) || al_equal(f0, al_nth(int64_t{2}, hit)))) {
          return xa_air_opt_h_pre_classify(
            al_tail(preds),
            sname,
            sparams,
            npar,
            op,
            iargs0,
            dty,
            f0,
            attrs,
            blocks,
            exit_m,
            valtbl,
            al_cons(al_list(p, pref, al_head(hit)), hits),
            misses
          );
        } else {
          return xa_air_opt_h_pre_classify(
            al_tail(preds),
            sname,
            sparams,
            npar,
            op,
            iargs0,
            dty,
            f0,
            attrs,
            blocks,
            exit_m,
            valtbl,
            hits,
            al_cons(al_list(p, pref, iargs), misses)
          );
        }
      }
    }
  }
}

/// Checks that no predecessor in `preds` is the PRE split block `s` itself or was already touched by an
/// earlier insertion, which is what makes inserting into every missing predecessor safe.
[[nodiscard]] AlVal xa_air_opt_h_pre_preds_ok_p(auto preds, auto s, auto touched) {
  if (al_is_null(preds)) {
    return true;
  } else if ((al_head(preds) == s) || al_has(touched, al_head(preds))) {
    return nullptr;
  } else {
    return xa_air_opt_h_pre_preds_ok_p(al_tail(preds), s, touched);
  }
}

/// Marks every predecessor id in `preds` in `touched`.
[[nodiscard]] AlVal xa_air_opt_h_pre_mark(auto preds, auto touched) {
  if (al_is_null(preds)) {
    return touched;
  } else {
    return xa_air_opt_h_pre_mark(al_tail(preds), al_put(touched, al_head(preds), true));
  }
}

/// Slices instructions `i..n` of `insts` into a fresh vector (dropping instruction 0 after PRE).
[[nodiscard]] AlVal xa_air_opt_h_pre_drop0(auto insts, auto i, auto n, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    return xa_air_opt_h_pre_drop0(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      al_cons(al_vec_ref(insts, i), acc)
    );
  }
}

/// Records terminator rewrites for every HIT predecessor of a PRE join (appending `(var vhit)` to the edge args).
[[nodiscard]] AlVal xa_air_opt_h_pre_hit_reps(auto hits, auto sname, auto grp) {
  if (al_is_null(hits)) {
    return grp;
  } else {
    const auto h = al_head(hits);
    const auto ph = al_nth(int64_t{0}, h);
    const auto nargs = xa_append_fast(
      xa_air_v_op_arg2(al_nth(int64_t{1}, h)),
      al_list(al_list(al_sym("var"), al_nth(int64_t{2}, h)))
    );
    const auto nref = al_list(al_sym("blk-ref"), sname, nargs);
    return xa_air_opt_h_pre_hit_reps(
      al_tail(hits),
      sname,
      al_put(grp, ph, al_cons(al_cons(sname, nref), al_get(grp, ph)))
    );
  }
}

/// Scans joins `b..nb` for first-instruction read-only PRE candidates with >= 1 HIT pred and exactly 1 MISS pred.
[[nodiscard]] AlVal xa_air_opt_h_pre_scan(auto blocks, auto b, auto nb, auto blkidx, auto valtbl, auto pred_m, auto exit_m, auto touched, auto grp, auto mod_s, auto new_blks, auto next_id) {
  if (b >= nb) {
    return al_list(grp, mod_s, al_reverse(new_blks));
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto sparams = xa_air_blk_params(blk);
    const auto insts = xa_air_blk_insts(blk);
    const auto sattrs = xa_air_blk_attrs(blk);
    const auto preds = [&]() -> AlVal {
      if ((b > int64_t{0}) &&
        al_is_pair(sparams) &&
        (al_len(insts) > int64_t{0}) &&
        (!(al_has(touched, b))) &&
        (!(al_truthy(xa_air_opt_tags_has_p(sattrs, "handler")))) &&
        (!(al_truthy(xa_air_opt_tags_has_p(sattrs, "loop-header"))))) {
        return al_get(pred_m, b);
      } else {
        return nullptr;
      }
    }();
    if (!(al_is_pair(preds) &&
      al_is_pair(al_tail(preds)) &&
      al_truthy(xa_air_opt_h_pre_preds_ok_p(preds, b, touched)))) {
      return xa_air_opt_h_pre_scan(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        blkidx,
        valtbl,
        pred_m,
        exit_m,
        touched,
        grp,
        mod_s,
        new_blks,
        next_id
      );
    } else {
      const auto ins0 = al_at_c<0>(insts);
      const auto op0 = xa_air_inst_op(ins0);
      const auto op = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
      const auto dsts = xa_air_inst_dsts(ins0);
      const auto f0 = xa_air_inst_facts(ins0);
      const auto attrs = xa_air_inst_attrs(ins0);
      const auto iargs0 = xa_air_inst_args(ins0);
      const auto sig_chk = xa_air_opt_jt_bind_params(sparams, sparams, nullptr);
      if (!(al_is_pair(dsts) &&
        al_is_null(al_tail(dsts)) &&
        al_truthy(xa_air_opt_h_pre_op_p(op)) &&
        al_truthy(xa_air_opt_jt_args_bound_p(iargs0, sig_chk)) &&
        (al_is_null(f0) ||
          (!(al_truthy(xa_air_opt_tags_has_p(f0, "unique")) ||
            al_truthy(xa_air_opt_tags_has_p(f0, "young"))))) &&
        (!al_truthy(xa_air_opt_gvn_special_attrs_p(attrs))))) {
        return xa_air_opt_h_pre_scan(
          blocks,
          al_fx_add(b, int64_t{1}),
          nb,
          blkidx,
          valtbl,
          pred_m,
          exit_m,
          touched,
          grp,
          mod_s,
          new_blks,
          next_id
        );
      } else {
        const auto dst0 = al_head(dsts);
        const auto d0 = xa_air_v_dst_name(dst0);
        const auto dty = xa_air_v_dst_type(dst0);
        const auto sname = xa_air_blk_name(blk);
        const auto cls = xa_air_opt_h_pre_classify(
          preds,
          sname,
          sparams,
          xa_list_len(sparams),
          op,
          iargs0,
          dty,
          f0,
          attrs,
          blocks,
          exit_m,
          valtbl,
          nullptr,
          nullptr
        );
        if (al_is_null(cls) ||
          al_is_null(al_head(cls)) ||
          al_is_null(al_tail(cls)) ||
          (!al_is_null(al_tail(al_tail(cls))))) {
          return xa_air_opt_h_pre_scan(
            blocks,
            al_fx_add(b, int64_t{1}),
            nb,
            blkidx,
            valtbl,
            pred_m,
            exit_m,
            touched,
            grp,
            mod_s,
            new_blks,
            next_id
          );
        } else {
          const auto hits = al_head(cls);
          const auto miss = al_head(al_tail(cls));
          const auto pm = al_nth(int64_t{0}, miss);
          const auto pm_ref = al_nth(int64_t{1}, miss);
          const auto pm_iargs = al_nth(int64_t{2}, miss);
          const auto pre_name = al_cat("__pre_", al_str(b), "_", al_str(pm));
          const auto nd0 = al_cat(d0, "__pre_", al_str(pm));
          if (al_has(blkidx, pre_name) || (!(al_is_null(xa_air_v_val_entry(nd0, valtbl))))) {
            return xa_air_opt_h_pre_scan(
              blocks,
              al_fx_add(b, int64_t{1}),
              nb,
              blkidx,
              valtbl,
              pred_m,
              exit_m,
              touched,
              grp,
              mod_s,
              new_blks,
              next_id
            );
          } else {
            const auto pre_ins = xa_air_mk_inst(
              al_list(al_list(nd0, dty)),
              op,
              pm_iargs,
              f0,
              xa_air_inst_src(ins0),
              attrs
            );
            const auto pre_args = xa_append_fast(xa_air_v_op_arg2(pm_ref), al_list(al_list(al_sym("var"), nd0)));
            const auto pre_term = xa_air_mk_term(
              "jump",
              al_list(al_list(al_sym("blk-ref"), sname, pre_args)),
              xa_air_inst_src(ins0),
              nullptr
            );
            const auto pre_blk = xa_air_mk_blk(
              next_id,
              pre_name,
              nullptr,
              std::vector<AlVal>{pre_ins},
              pre_term,
              nullptr
            );
            const auto new_par = al_if(al_is_null(f0), [&]() { return al_list(d0, dty); }, [&]() { return al_list(d0, dty, f0); });
            const auto s_nblk = xa_air_mk_blk(
              xa_air_blk_id(blk),
              sname,
              xa_append_fast(sparams, al_list(new_par)),
              xa_air_opt_h_pre_drop0(insts, int64_t{1}, al_len(insts), nullptr),
              xa_air_blk_term(blk),
              sattrs
            );
            const auto grp1 = xa_air_opt_h_pre_hit_reps(hits, sname, grp);
            const auto grp2 = al_put(grp1, pm, al_cons(al_cons(sname, al_list(al_sym("blk-ref"), pre_name, nullptr)), al_get(grp1, pm)));
            const auto touched1 = xa_air_opt_h_pre_mark(preds, al_put(touched, b, true));
            return xa_air_opt_h_pre_scan(
              blocks,
              al_fx_add(b, int64_t{1}),
              nb,
              blkidx,
              valtbl,
              pred_m,
              exit_m,
              touched1,
              grp2,
              al_put(mod_s, b, s_nblk),
              al_cons(pre_blk, new_blks),
              al_fx_add(next_id, int64_t{1})
            );
          }
        }
      }
    }
  }
}

/// Rebuilds the block vector with PRE terminator rewrites, updated joins, and appended edge-split blocks.
[[nodiscard]] AlVal xa_air_opt_h_pre_apply(auto blocks, auto b, auto nb, auto grp, auto mod_s, auto new_blks, auto acc) {
  if (b >= nb) {
    return xa_air_list_to_vec(xa_append_fast(al_reverse(acc), new_blks));
  } else {
    const auto mblk = al_get(mod_s, b);
    const auto blk = al_if(al_is_null(mblk), [&]() { return al_vec_ref(blocks, b); }, [&]() { return mblk; });
    const auto reps = al_get(grp, b);
    const auto nblk = [&]() -> AlVal {
      if (al_is_null(reps)) {
        return blk;
      } else {
        const auto term = xa_air_blk_term(blk);
        return xa_air_mk_blk(
          xa_air_blk_id(blk),
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          xa_air_blk_insts(blk),
          xa_air_mk_term(
            xa_air_term_op(term),
            xa_air_opt_jt_rewrite_args(xa_air_term_args(term), reps, nullptr),
            xa_air_term_src(term),
            xa_air_term_attrs(term)
          ),
          xa_air_blk_attrs(blk)
        );
      }
    }();
    return xa_air_opt_h_pre_apply(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      grp,
      mod_s,
      new_blks,
      al_cons(nblk, acc)
    );
  }
}

/// Runs a fresh GVN pass after AIR-H jump threading and hoists partially redundant first-instruction
/// immutable reads (`h.str.byte`/`h.str.len`/`h.vec.len`/`h.car`/`h.cdr`) off hot paths via single-edge splits.
[[nodiscard]] AlVal xa_air_opt_h_pre_after_jt(auto blocks, auto blkidx, auto valtbl, auto has_hnd) {
  const auto g = xa_air_opt_gvn_opt_aux(blocks, blkidx, nullptr, true, valtbl, has_hnd, true);
  const auto gb = al_nth(int64_t{0}, g);
  const auto aux = al_nth(int64_t{4}, g);
  if (al_is_null(aux)) {
    return al_cons(gb, al_nth(int64_t{1}, g));
  } else {
    const auto nb = al_len(gb);
    const auto pr = xa_air_opt_h_pre_scan(
      gb,
      int64_t{0},
      nb,
      blkidx,
      valtbl,
      al_nth(int64_t{2}, aux),
      al_nth(int64_t{0}, aux),
      AlMap{},
      AlMap{},
      AlMap{},
      nullptr,
      nb
    );
    if (al_is_null(al_nth(int64_t{2}, pr))) {
      return al_cons(gb, al_nth(int64_t{1}, g));
    } else {
      return al_cons(xa_air_opt_h_pre_apply(
        gb,
        int64_t{0},
        nb,
        al_nth(int64_t{0}, pr),
        al_nth(int64_t{1}, pr),
        al_nth(int64_t{2}, pr),
        nullptr
      ), true);
    }
  }
}

/// GVN + jump-threading with explicit `vtrack-p` control (disabled on `-O1` to keep fast-compile overhead zero).
// local
[[nodiscard]] AlVal xa_air_opt_gvn_jt_v(auto blocks, auto blkidx, auto rr_opt, auto hi, auto valtbl, auto has_hnd, auto scan_body_p, auto vtrack_p) {
  const auto g = xa_air_opt_gvn_opt_aux_v(
    blocks,
    blkidx,
    rr_opt,
    hi,
    valtbl,
    has_hnd,
    scan_body_p,
    vtrack_p
  );
  const auto gb = al_nth(int64_t{0}, g);
  const auto aux = al_nth(int64_t{4}, g);
  const auto jb = al_if(al_is_null(aux), [&]() { return nullptr; }, [&]() { return xa_air_opt_jt(gb, blkidx, aux, hi, valtbl); });
  if (al_is_null(jb)) {
    return al_list(gb, al_nth(int64_t{1}, g), al_nth(int64_t{2}, g), al_nth(int64_t{3}, g));
  } else {
    return al_list(jb, true, true, nullptr);
  }
}

/// GVN followed by one jump-threading pass over its dataflow facts; returns (blocks changed cfg-changed rpo-pair).
[[nodiscard]] AlVal xa_air_opt_gvn_jt(auto blocks, auto blkidx, auto rr_opt, auto hi, auto valtbl, auto has_hnd, auto scan_body_p) {
  return xa_air_opt_gvn_jt_v(
    blocks,
    blkidx,
    rr_opt,
    hi,
    valtbl,
    has_hnd,
    scan_body_p,
    (!al_truthy(hi))
  );
}

/// Runs availability-driven GVN and branch folding; returns (blocks changed cfg-changed rpo-pair).
[[nodiscard]] AlVal xa_air_opt_gvn(auto blocks, auto blkidx, auto rr_opt, auto hi, auto valtbl) {
  const auto nb = al_len(blocks);
  return xa_air_opt_gvn_opt(
    blocks,
    blkidx,
    rr_opt,
    hi,
    valtbl,
    al_if((nb <= int64_t{1}), [&]() { return nullptr; }, [&]() { return xa_air_opt_has_handler_p(blocks, int64_t{0}, nb); }),
    true
  );
}

/// Records every incoming blk-ref edge count, and edge arguments only for blocks that declare block parameters.
/// Unified in-place `!map` scan of reachable blocks in RPO collecting incoming edge lists/counts and abnormal/catch info.
// local
// !unique: in_edges_m: !map, in_cnt_m: !map, abnormal_m: !map, has_ce_m: !map
[[nodiscard]] AlVal xa_air_opt_l_sc_scan_u(auto rpo, std::vector<AlVal> blocks, auto blkidx, auto scan_body_p, int64_t b, auto targs, auto insts, int64_t i, int64_t ni, auto ab_args, AlMap in_edges_m, AlMap in_cnt_m, AlMap abnormal_m, AlMap has_ce_m) {
  if (al_is_pair(targs)) {
    const auto a = al_head(targs);
    const auto tag = al_if(al_is_pair(a), [&]() { return al_head(a); }, [&]() { return nullptr; });
    const auto bref = [&]() -> AlVal {
      if (al_eq(tag, al_sym("blk-ref"))) {
        return a;
      } else if (al_eq(tag, al_sym("sw-arm")) &&
        al_is_pair(al_nth(int64_t{2}, a)) &&
        al_eq(al_head(al_nth(int64_t{2}, a)), al_sym("blk-ref"))) {
        return al_nth(int64_t{2}, a);
      } else {
        return nullptr;
      }
    }();
    const auto tid = al_if(al_is_null(bref), [&]() { return nullptr; }, [&]() { return al_get(blkidx, al_nth(int64_t{1}, bref)); });
    if (al_is_null(tid)) {
      return xa_air_opt_l_sc_scan_u(
        rpo,
        blocks,
        blkidx,
        scan_body_p,
        b,
        al_tail(targs),
        insts,
        i,
        ni,
        nullptr,
        in_edges_m,
        in_cnt_m,
        abnormal_m,
        has_ce_m
      );
    } else {
      const auto prev_c = al_get(in_cnt_m, tid);
      const auto nc = al_if(al_is_null(prev_c), [&]() { return int64_t{1}; }, [&]() { return al_fx_add(prev_c, int64_t{1}); });
      const auto has_p = al_is_pair(xa_air_blk_params(al_vec_ref(blocks, tid)));
      return xa_air_opt_l_sc_scan_u(
        rpo,
        blocks,
        blkidx,
        scan_body_p,
        b,
        al_tail(targs),
        insts,
        i,
        ni,
        nullptr,
        al_if(al_truthy(has_p), [&]() { return al_put(in_edges_m, tid, al_cons(al_nth(int64_t{2}, bref), al_get(in_edges_m, tid))); }, [&]() { return in_edges_m; }),
        al_put(in_cnt_m, tid, nc),
        abnormal_m,
        has_ce_m
      );
    }
  } else if (al_is_pair(ab_args)) {
    const auto a = al_head(ab_args);
    const auto ref = al_if(al_eq(xa_air_v_op_tag(a), al_sym("sw-arm")), [&]() { return al_nth(int64_t{2}, a); }, [&]() { return a; });
    const auto s = al_if(al_eq(xa_air_v_op_tag(ref), al_sym("blk-ref")), [&]() { return al_get(blkidx, al_nth(int64_t{1}, ref)); }, [&]() { return nullptr; });
    return xa_air_opt_l_sc_scan_u(
      rpo,
      blocks,
      blkidx,
      scan_body_p,
      b,
      nullptr,
      insts,
      i,
      ni,
      al_tail(ab_args),
      in_edges_m,
      in_cnt_m,
      al_if(al_is_null(s), [&]() { return abnormal_m; }, [&]() { return al_put(abnormal_m, s, true); }),
      has_ce_m
    );
  } else if (i < ni) {
    const auto ins = al_vec_ref(insts, i);
    const auto op = xa_air_inst_op(ins);
    if (al_equal(op, "h.catch.enter") || al_eq(op, al_sym("h.catch.enter"))) {
      return xa_air_opt_l_sc_scan_u(
        rpo,
        blocks,
        blkidx,
        scan_body_p,
        b,
        nullptr,
        insts,
        al_fx_add(i, int64_t{1}),
        ni,
        xa_air_inst_args(ins),
        in_edges_m,
        in_cnt_m,
        abnormal_m,
        al_put(has_ce_m, b, true)
      );
    } else if (al_equal(op, "h.case") || al_eq(op, al_sym("h.case"))) {
      return xa_air_opt_l_sc_scan_u(
        rpo,
        blocks,
        blkidx,
        scan_body_p,
        b,
        nullptr,
        insts,
        al_fx_add(i, int64_t{1}),
        ni,
        xa_air_inst_args(ins),
        in_edges_m,
        in_cnt_m,
        abnormal_m,
        has_ce_m
      );
    } else {
      return xa_air_opt_l_sc_scan_u(
        rpo,
        blocks,
        blkidx,
        scan_body_p,
        b,
        nullptr,
        insts,
        al_fx_add(i, int64_t{1}),
        ni,
        nullptr,
        in_edges_m,
        in_cnt_m,
        abnormal_m,
        has_ce_m
      );
    }
  } else if (al_is_null(rpo)) {
    return al_list(in_edges_m, in_cnt_m, abnormal_m, has_ce_m);
  } else {
    const auto nb = al_head(rpo);
    const auto blk = al_vec_ref(blocks, nb);
    const auto term = xa_air_blk_term(blk);
    const auto is = al_if(al_truthy(scan_body_p), [&]() { return xa_air_blk_insts(blk); }, [&]() { return nullptr; });
    return xa_air_opt_l_sc_scan_u(
      al_tail(rpo),
      blocks,
      blkidx,
      scan_body_p,
      nb,
      al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); }),
      is,
      int64_t{0},
      (al_is_null(is) ? int64_t{0} : al_len(is)),
      nullptr,
      in_edges_m,
      in_cnt_m,
      abnormal_m,
      has_ce_m
    );
  }
}

/// Scans reachable blocks in RPO to collect exact incoming edge lists/counts and abnormal/catch metadata via `!map`.
[[nodiscard]] AlVal xa_air_opt_l_sc_scan_rpo(auto rpo, auto blocks, auto blkidx, auto scan_body_p, auto in_edges_m, auto in_cnt_m, auto abnormal_m, auto has_ce_m) {
  return xa_air_opt_l_sc_scan_u(
    rpo,
    al_narrow<std::vector<AlVal>>(blocks),
    blkidx,
    scan_body_p,
    int64_t{0},
    nullptr,
    nullptr,
    int64_t{0},
    int64_t{0},
    nullptr,
    al_if((al_len(in_edges_m) == int64_t{0}), [&]() { return AlMap{}; }, [&]() { return xa_air_copy_to_umap(al_map_keys(in_edges_m), in_edges_m, AlMap{}); }),
    al_if((al_len(in_cnt_m) == int64_t{0}), [&]() { return AlMap{}; }, [&]() { return xa_air_copy_to_umap(al_map_keys(in_cnt_m), in_cnt_m, AlMap{}); }),
    al_if((al_len(abnormal_m) == int64_t{0}), [&]() { return AlMap{}; }, [&]() { return xa_air_copy_to_umap(al_map_keys(abnormal_m), abnormal_m, AlMap{}); }),
    al_if((al_len(has_ce_m) == int64_t{0}), [&]() { return AlMap{}; }, [&]() { return xa_air_copy_to_umap(al_map_keys(has_ce_m), has_ce_m, AlMap{}); })
  );
}

/// Checks whether a single fact on a block parameter is safely preserved when substituted with `rep-facts` at AIR-L:
/// `"fix"` is always safe to drop; `("kind" K)` and `("tag" T)` require the exact fact on `rep-facts` (needed by atomic
/// and offset-checked ops); all other facts (ownership, immutability, range, len-of, noescape, unknown) stay protected.
[[nodiscard]] AlVal xa_air_opt_l_sc_fact_compat_p(auto f, auto rep_facts) {
  if (al_equal(f, "fix")) {
    return true;
  } else if (al_is_pair(f) && (al_equal(al_head(f), "kind") || al_equal(al_head(f), "tag"))) {
    return xa_air_opt_list_has_eq_p(rep_facts, f);
  } else {
    return nullptr;
  }
}

/// Checks whether every fact in `facts` is preserved by `rep-facts` during AIR-L block-parameter elimination.
[[nodiscard]] AlVal xa_air_opt_l_sc_facts_compat_p(auto facts, auto rep_facts) {
  if (al_is_null(facts)) {
    return true;
  } else if (!(al_truthy(xa_air_opt_l_sc_fact_compat_p(al_head(facts), rep_facts)))) {
    return nullptr;
  } else {
    return xa_air_opt_l_sc_facts_compat_p(al_tail(facts), rep_facts);
  }
}

/// Checks whether a single fact is an AIR-L candidate (safe to inspect against `rep-facts`).
[[nodiscard]] AlVal xa_air_opt_l_sc_droppable_fact_p(auto f) {
  return (al_equal(f, "fix") ||
    (al_is_pair(f) && (al_equal(al_head(f), "kind") || al_equal(al_head(f), "tag"))));
}

/// Checks whether a fact list carries any ownership, immutability, range, len-of, noescape, or unknown fact
/// that is not guaranteed to be preserved when replacing a block parameter at AIR-L.
[[nodiscard]] AlVal xa_air_opt_l_sc_protected_fact_p(auto facts) {
  if (al_is_null(facts)) {
    return nullptr;
  } else if (!al_truthy(xa_air_opt_l_sc_droppable_fact_p(al_head(facts)))) {
    return true;
  } else {
    return xa_air_opt_l_sc_protected_fact_p(al_tail(facts));
  }
}

/// Builds a membership set of a block's formal parameter names to prevent simultaneous-param substitution cycles.
[[nodiscard]] AlVal xa_air_opt_l_sc_bparam_set(auto bparams, auto acc) {
  if (al_is_null(bparams)) {
    return acc;
  } else {
    return xa_air_opt_l_sc_bparam_set(
      al_tail(bparams),
      al_put(acc, xa_air_v_param_name(al_head(bparams)), true)
    );
  }
}

/// Checks whether every incoming edge slot j passes either self (pname) or a single agreeing 'var name; returns rep or nil.
[[nodiscard]] AlVal xa_air_opt_l_sc_check_param(auto edges, auto j, auto pname, auto rep) {
  if (al_is_null(edges)) {
    return rep;
  } else {
    const auto arg = al_nth(j, al_head(edges));
    if (!(al_eq(xa_air_v_op_tag(arg), al_sym("var")))) {
      return nullptr;
    } else {
      const auto aname = xa_air_v_op_arg1(arg);
      if (al_equal(aname, pname)) {
        return xa_air_opt_l_sc_check_param(al_tail(edges), j, pname, rep);
      } else if (al_is_null(rep)) {
        return xa_air_opt_l_sc_check_param(al_tail(edges), j, pname, aname);
      } else if (al_equal(rep, aname)) {
        return xa_air_opt_l_sc_check_param(al_tail(edges), j, pname, rep);
      } else {
        return nullptr;
      }
    }
  }
}

/// Inspects one block's parameters for trivial single-pred or loop-invariant SSA definitions; returns (kept mask subst any-drop).
/// Path-compresses rep through subst so long trivial chains always resolve in 1 hop, and guards immutable/unique/young reps.
[[nodiscard]] AlVal xa_air_opt_l_sc_params_loop(auto bparams, auto j, auto edges, auto bp_set, auto b_rpo, auto rpo_num, auto valtbl, auto orig_blocks, auto mut_m, auto kept_acc, auto mask_acc, auto subst, auto any_drop) {
  if (al_is_null(bparams)) {
    return al_list(al_reverse(kept_acc), al_reverse(mask_acc), subst, any_drop);
  } else {
    const auto p = al_head(bparams);
    const auto pname = xa_air_v_param_name(p);
    const auto pty = xa_air_v_param_type(p);
    const auto pfacts = xa_air_v_param_facts(p);
    const auto vfacts = xa_air_v_val_facts(pname, valtbl);
    const auto root_op = xa_word_l_sc_resolve_param(
      pname,
      pty,
      pfacts,
      vfacts,
      edges,
      j,
      bp_set,
      b_rpo,
      rpo_num,
      valtbl,
      orig_blocks,
      mut_m,
      subst
    );
    if (!al_is_null(root_op)) {
      return xa_air_opt_l_sc_params_loop(
        al_tail(bparams),
        al_fx_add(j, int64_t{1}),
        edges,
        bp_set,
        b_rpo,
        rpo_num,
        valtbl,
        orig_blocks,
        mut_m,
        kept_acc,
        al_cons(nullptr, mask_acc),
        al_put(subst, pname, root_op),
        true
      );
    } else {
      return xa_air_opt_l_sc_params_loop(
        al_tail(bparams),
        al_fx_add(j, int64_t{1}),
        edges,
        bp_set,
        b_rpo,
        rpo_num,
        valtbl,
        orig_blocks,
        mut_m,
        al_cons(p, kept_acc),
        al_cons(true, mask_acc),
        subst,
        any_drop
      );
    }
  }
}

/// Collects all trivial and loop-invariant block parameters across reachable non-entry, non-handler blocks.
[[nodiscard]] AlVal xa_air_opt_l_sc_find_elim(auto rpo, auto blocks, auto orig_blocks, auto in_edges_m, auto abnormal_m, auto rpo_num, auto valtbl, auto mut_m, auto drop_m, auto new_bp_m, auto subst) {
  if (al_is_null(rpo)) {
    return al_list(drop_m, new_bp_m, subst);
  } else {
    const auto b = al_head(rpo);
    const auto blk = al_vec_ref(blocks, b);
    const auto bparams = xa_air_blk_params(blk);
    if ((b == int64_t{0}) ||
      al_is_null(bparams) ||
      al_has(abnormal_m, b) ||
      al_truthy(xa_air_opt_tags_has_p(xa_air_blk_attrs(blk), "handler"))) {
      return xa_air_opt_l_sc_find_elim(
        al_tail(rpo),
        blocks,
        orig_blocks,
        in_edges_m,
        abnormal_m,
        rpo_num,
        valtbl,
        mut_m,
        drop_m,
        new_bp_m,
        subst
      );
    } else {
      const auto edges = al_get(in_edges_m, b);
      if (al_is_null(edges)) {
        return xa_air_opt_l_sc_find_elim(
          al_tail(rpo),
          blocks,
          orig_blocks,
          in_edges_m,
          abnormal_m,
          rpo_num,
          valtbl,
          mut_m,
          drop_m,
          new_bp_m,
          subst
        );
      } else {
        const auto bp_set = xa_air_opt_l_sc_bparam_set(bparams, AlMap{});
        const auto pr = xa_air_opt_l_sc_params_loop(
          bparams,
          int64_t{0},
          edges,
          bp_set,
          xa_air_opt_rn_get(rpo_num, b),
          rpo_num,
          valtbl,
          orig_blocks,
          mut_m,
          nullptr,
          nullptr,
          subst,
          nullptr
        );
        if (al_is_null(al_nth(int64_t{3}, pr))) {
          return xa_air_opt_l_sc_find_elim(
            al_tail(rpo),
            blocks,
            orig_blocks,
            in_edges_m,
            abnormal_m,
            rpo_num,
            valtbl,
            mut_m,
            drop_m,
            new_bp_m,
            subst
          );
        } else {
          return xa_air_opt_l_sc_find_elim(
            al_tail(rpo),
            blocks,
            orig_blocks,
            in_edges_m,
            abnormal_m,
            rpo_num,
            valtbl,
            mut_m,
            al_put(drop_m, xa_air_blk_name(blk), al_nth(int64_t{1}, pr)),
            al_put(new_bp_m, b, al_nth(int64_t{0}, pr)),
            al_nth(int64_t{2}, pr)
          );
        }
      }
    }
  }
}

/// Filters a block-reference argument list according to a boolean keep-mask.
[[nodiscard]] AlVal xa_air_opt_l_sc_filter_mask(auto args, auto mask, auto acc) {
  if (al_is_null(args) || al_is_null(mask)) {
    return al_reverse(acc);
  } else {
    return xa_air_opt_l_sc_filter_mask(
      al_tail(args),
      al_tail(mask),
      al_if(al_truthy(al_head(mask)), [&]() { return al_cons(al_head(args), acc); }, [&]() { return acc; })
    );
  }
}

/// Strips eliminated parameter slots from a single 'blk-ref operand without self-recursion.
[[nodiscard]] AlVal xa_air_opt_l_sc_strip_blkref(auto opnd, auto drop_m) {
  if (al_is_pair(opnd) && al_eq(al_head(opnd), al_sym("blk-ref"))) {
    const auto mask = al_get(drop_m, al_nth(int64_t{1}, opnd));
    if (al_is_null(mask)) {
      return opnd;
    } else {
      return al_list(
        al_sym("blk-ref"),
        al_nth(int64_t{1}, opnd),
        xa_air_opt_l_sc_filter_mask(al_nth(int64_t{2}, opnd), mask, nullptr)
      );
    }
  } else {
    return opnd;
  }
}

/// Strips eliminated parameter slots from a single 'blk-ref or 'sw-arm operand.
[[nodiscard]] AlVal xa_air_opt_l_sc_strip_op(auto opnd, auto drop_m) {
  if (!al_is_pair(opnd)) {
    return opnd;
  } else {
    const auto tag = al_head(opnd);
    if (al_eq(tag, al_sym("blk-ref"))) {
      return xa_air_opt_l_sc_strip_blkref(opnd, drop_m);
    } else if (al_eq(tag, al_sym("sw-arm"))) {
      const auto bref = al_nth(int64_t{2}, opnd);
      const auto nbref = xa_air_opt_l_sc_strip_blkref(bref, drop_m);
      if (al_eq(nbref, bref)) {
        return opnd;
      } else {
        return al_list(al_sym("sw-arm"), al_nth(int64_t{1}, opnd), nbref);
      }
    } else {
      return opnd;
    }
  }
}

/// Strips eliminated parameter slots across a terminator's operand list, preserving identity when unchanged.
[[nodiscard]] AlVal xa_air_opt_l_sc_strip_ops(auto ops, auto drop_m, auto acc, auto chg) {
  if (al_is_null(ops)) {
    if (al_truthy(chg)) {
      return al_reverse(acc);
    } else {
      return nullptr;
    }
  } else {
    const auto o0 = al_head(ops);
    const auto o1 = xa_air_opt_l_sc_strip_op(o0, drop_m);
    return xa_air_opt_l_sc_strip_ops(
      al_tail(ops),
      drop_m,
      al_cons(o1, acc),
      al_or(chg, [&]() -> AlVal { return (!(al_eq(o0, o1))); })
    );
  }
}

/// Rewrites a terminator's blk-ref argument lists to match stripped target block parameters.
[[nodiscard]] AlVal xa_air_opt_l_sc_strip_term(auto term, auto drop_m) {
  if (al_is_null(term) || (al_len(drop_m) == int64_t{0})) {
    return term;
  } else {
    const auto args = xa_air_term_args(term);
    const auto nargs = xa_air_opt_l_sc_strip_ops(args, drop_m, nullptr, nullptr);
    if (al_is_null(nargs)) {
      return term;
    } else {
      return xa_air_mk_term(
        xa_air_term_op(term),
        nargs,
        xa_air_term_src(term),
        xa_air_term_attrs(term)
      );
    }
  }
}

/// Applies eliminated block params, stripped edge args, and transitive substitutions (parameter `len-of` facts too)
/// across reachable blocks.
[[nodiscard]] AlVal xa_air_opt_l_sc_apply_rpo(auto rpo, auto blocks, auto drop_m, auto new_bp_m, auto subst, auto blks_m) {
  if (al_is_null(rpo)) {
    return blks_m;
  } else {
    const auto b = al_head(rpo);
    const auto blk = al_vec_ref(blocks, b);
    const auto bp0 = al_if(al_has(new_bp_m, b), [&]() { return al_get(new_bp_m, b); }, [&]() { return xa_air_blk_params(blk); });
    const auto bp1 = xa_air_opt_subst_params(bp0, subst);
    const auto has_nbp = (al_has(new_bp_m, b) || (!(al_eq(bp1, bp0))));
    const auto insts0 = xa_air_blk_insts(blk);
    const auto insts1 = xa_air_opt_subst_insts_if_changed(insts0, int64_t{0}, al_len(insts0), subst);
    const auto term0 = xa_air_blk_term(blk);
    const auto term1 = xa_air_opt_l_sc_strip_term(term0, drop_m);
    const auto term2 = xa_air_opt_subst_term(term1, subst);
    const auto nblks_m = al_if((al_truthy(has_nbp) || (!(al_eq(insts1, insts0))) || (!(al_eq(term2, term0)))), [&]() { return al_put(blks_m, b, xa_air_mk_blk(b, xa_air_blk_name(blk), bp1, insts1, term2, xa_air_blk_attrs(blk))); }, [&]() { return blks_m; });
    return xa_air_opt_l_sc_apply_rpo(al_tail(rpo), blocks, drop_m, new_bp_m, subst, nblks_m);
  }
}

/// Looks up a block's latest version from an edit overlay map or falls back to the original block vector.
[[nodiscard]] AlVal xa_air_opt_l_sc_blk_at(auto b, auto blocks, auto blks_m) {
  const auto eb = al_get(blks_m, b);
  if (al_is_null(eb)) {
    return al_vec_ref(blocks, b);
  } else {
    return eb;
  }
}

/// Checks whether target block tblk has compatible attributes for merging into a predecessor with cold flag cur-cold.
[[nodiscard]] AlVal xa_air_opt_l_sc_merge_attrs_ok_p(auto tattrs, auto cur_cold) {
  return al_or(
    al_is_null(tattrs),
    [&]() -> AlVal {
      return al_and(
        cur_cold,
        [&]() -> AlVal {
          return al_and(
            al_is_pair(tattrs),
            [&]() -> AlVal {
              return al_and(
                al_is_null(al_tail(tattrs)),
                [&]() -> AlVal {
                  return xa_air_opt_tags_has_p(tattrs, "cold");
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Checks whether a block's first instruction is a pinned op (such as h.refine) that must stay in the leading prefix.
[[nodiscard]] AlVal xa_air_opt_l_sc_starts_pinned_p(auto insts) {
  if (al_len(insts) <= int64_t{0}) {
    return nullptr;
  } else {
    const auto op = xa_air_inst_op(al_at_c<0>(insts));
    const auto opstr = al_if(al_is_str(op), [&]() { return op; }, [&]() { return al_str(op); });
    const auto info = xa_air_op_info(opstr);
    return ((!al_is_null(info)) && (!((al_nth(int64_t{5}, info) & int64_t{4}) == int64_t{0})));
  }
}

/// Checks if a terminator is a parameterless unconditional jump and returns its target block ID, or nil.
[[nodiscard]] AlVal xa_air_opt_l_sc_jump_target_id(auto term, auto blkidx) {
  if ((!al_is_null(term)) && al_equal(al_str(xa_air_term_op(term)), "jump")) {
    const auto targs = xa_air_term_args(term);
    if (al_is_pair(targs) &&
      al_is_null(al_tail(targs)) &&
      al_eq(xa_air_v_op_tag(al_head(targs)), al_sym("blk-ref")) &&
      al_is_null(xa_air_v_op_arg2(al_head(targs)))) {
      return al_get(blkidx, xa_air_v_op_arg1(al_head(targs)));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Follows a chain of single-predecessor parameterless unconditional jumps from head block b, absorbing each target.
[[nodiscard]] AlVal xa_air_opt_l_sc_merge_chain(auto b, auto cur_term, auto cur_cold, auto cur_has_ce, auto rev_acc, auto blocks, auto blks_m, auto blkidx, auto in_cnt_m, auto abnormal_m, auto has_ce_m, auto absorbed, auto merged_any) {
  const auto tid = al_if(al_truthy(cur_has_ce), [&]() { return nullptr; }, [&]() { return xa_air_opt_l_sc_jump_target_id(cur_term, blkidx); });
  if (al_is_null(tid) ||
    (tid == int64_t{0}) ||
    (tid == b) ||
    al_has(absorbed, tid) ||
    al_has(abnormal_m, tid) ||
    (!(al_equal(al_get(in_cnt_m, tid), int64_t{1})))) {
    return al_list(rev_acc, cur_term, absorbed, merged_any);
  } else {
    const auto tblk = xa_air_opt_l_sc_blk_at(tid, blocks, blks_m);
    const auto tparams = xa_air_blk_params(tblk);
    const auto tattrs = xa_air_blk_attrs(tblk);
    const auto ti = xa_air_blk_insts(tblk);
    const auto pred_nonempty = (al_truthy(merged_any) ? al_is_pair(rev_acc) : (al_len(xa_air_blk_insts(xa_air_opt_l_sc_blk_at(b, blocks, blks_m))) > int64_t{0}));
    if ((!al_is_null(tparams)) ||
      (!(al_truthy(xa_air_opt_l_sc_merge_attrs_ok_p(tattrs, cur_cold)))) ||
      (al_truthy(pred_nonempty) && al_truthy(xa_air_opt_l_sc_starts_pinned_p(ti)))) {
      return al_list(rev_acc, cur_term, absorbed, merged_any);
    } else {
      const auto base_rev = [&]() -> AlVal {
        if (al_truthy(merged_any)) {
          return rev_acc;
        } else {
          const auto bi = xa_air_blk_insts(xa_air_opt_l_sc_blk_at(b, blocks, blks_m));
          return xa_air_opt_vec_to_rev_list(bi, int64_t{0}, al_len(bi), nullptr);
        }
      }();
      const auto nrev = xa_air_opt_vec_to_rev_list(ti, int64_t{0}, al_len(ti), base_rev);
      return xa_air_opt_l_sc_merge_chain(
        b,
        xa_air_blk_term(tblk),
        cur_cold,
        al_has(has_ce_m, tid),
        nrev,
        blocks,
        blks_m,
        blkidx,
        in_cnt_m,
        abnormal_m,
        has_ce_m,
        al_put(absorbed, tid, true),
        true
      );
    }
  }
}

/// Merges single-predecessor unconditional-jump blocks in forward RPO order (always starting at chain heads).
[[nodiscard]] AlVal xa_air_opt_l_sc_merge_rpo(auto rpo, auto blocks, auto blks_m, auto blkidx, auto in_cnt_m, auto abnormal_m, auto has_ce_m, auto merged_m, auto absorbed) {
  if (al_is_null(rpo)) {
    return al_cons(merged_m, absorbed);
  } else {
    const auto b = al_head(rpo);
    if (al_has(absorbed, b)) {
      return xa_air_opt_l_sc_merge_rpo(
        al_tail(rpo),
        blocks,
        blks_m,
        blkidx,
        in_cnt_m,
        abnormal_m,
        has_ce_m,
        merged_m,
        absorbed
      );
    } else {
      const auto blk = xa_air_opt_l_sc_blk_at(b, blocks, blks_m);
      const auto cold_p = xa_air_opt_tags_has_p(xa_air_blk_attrs(blk), "cold");
      const auto mc = xa_air_opt_l_sc_merge_chain(
        b,
        xa_air_blk_term(blk),
        cold_p,
        al_has(has_ce_m, b),
        nullptr,
        blocks,
        blks_m,
        blkidx,
        in_cnt_m,
        abnormal_m,
        has_ce_m,
        absorbed,
        nullptr
      );
      if (al_is_null(al_nth(int64_t{3}, mc))) {
        return xa_air_opt_l_sc_merge_rpo(
          al_tail(rpo),
          blocks,
          blks_m,
          blkidx,
          in_cnt_m,
          abnormal_m,
          has_ce_m,
          merged_m,
          absorbed
        );
      } else {
        const auto nblk = xa_air_mk_blk(
          b,
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          xa_air_list_to_vec(al_reverse(al_nth(int64_t{0}, mc))),
          al_nth(int64_t{1}, mc),
          xa_air_blk_attrs(blk)
        );
        return xa_air_opt_l_sc_merge_rpo(
          al_tail(rpo),
          blocks,
          blks_m,
          blkidx,
          in_cnt_m,
          abnormal_m,
          has_ce_m,
          al_put(merged_m, b, nblk),
          al_nth(int64_t{2}, mc)
        );
      }
    }
  }
}

/// Compacts surviving reachable, non-absorbed blocks contiguously from 0 while recording old-to-new IDs and blkidx.
[[nodiscard]] AlVal xa_air_opt_l_sc_compact_loop(auto blocks, auto b, auto nb, auto rpo_num, auto blks_m, auto merged_m, auto absorbed, auto next_id, auto acc, auto blkidx, auto id_map) {
  if (b >= nb) {
    return al_list(xa_air_list_to_vec(al_reverse(acc)), blkidx, id_map);
  } else if (((b == int64_t{0}) || al_truthy(xa_air_opt_rn_has(rpo_num, b))) &&
    (!(al_has(absorbed, b)))) {
    const auto mb = al_get(merged_m, b);
    const auto blk0 = al_if((!al_is_null(mb)), [&]() { return mb; }, [&]() { return xa_air_opt_l_sc_blk_at(b, blocks, blks_m); });
    const auto bname = xa_air_blk_name(blk0);
    const auto nblk = [&]() -> AlVal {
      if (xa_air_blk_id(blk0) == next_id) {
        return blk0;
      } else {
        return xa_air_mk_blk(
          next_id,
          bname,
          xa_air_blk_params(blk0),
          xa_air_blk_insts(blk0),
          xa_air_blk_term(blk0),
          xa_air_blk_attrs(blk0)
        );
      }
    }();
    return xa_air_opt_l_sc_compact_loop(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      rpo_num,
      blks_m,
      merged_m,
      absorbed,
      al_fx_add(next_id, int64_t{1}),
      al_cons(nblk, acc),
      al_put(blkidx, bname, next_id),
      al_if(al_is_null(id_map), [&]() { return nullptr; }, [&]() { return al_put(id_map, b, next_id); })
    );
  } else {
    return xa_air_opt_l_sc_compact_loop(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      rpo_num,
      blks_m,
      merged_m,
      absorbed,
      next_id,
      acc,
      blkidx,
      id_map
    );
  }
}

/// Runs AIR-L trivial/loop-invariant block-parameter elimination, single-predecessor jump block merging,
/// and unreachable-block compaction; returns (blocks blkidx changed rpo-pair).
[[nodiscard]] AlVal xa_air_opt_l_simp_cfg_core(auto blocks, auto orig_blocks, auto blkidx, auto valtbl, auto rr_opt, auto has_hnd, auto has_hcase) {
  const auto nb = al_len(blocks);
  if (nb <= int64_t{1}) {
    return al_list(
      blocks,
      blkidx,
      nullptr,
      al_if((nb == int64_t{1}), [&]() { return al_cons(al_list(int64_t{0}), al_put(AlMap{}, int64_t{0}, int64_t{0})); }, [&]() { return nullptr; })
    );
  } else {
    const auto rr = al_if(al_is_null(rr_opt), [&]() { return xa_air_opt_blks_rpo_opt(blocks, blkidx, has_hnd); }, [&]() { return rr_opt; });
    const auto rpo = al_head(rr);
    const auto rpo_num = al_tail(rr);
    const auto sc = xa_air_opt_l_sc_scan_rpo(
      rpo,
      blocks,
      blkidx,
      al_or(has_hnd, [&]() -> AlVal { return has_hcase; }),
      AlMap{},
      AlMap{},
      AlMap{},
      AlMap{}
    );
    const auto in_edges_m = al_nth(int64_t{0}, sc);
    const auto in_cnt_m = al_nth(int64_t{1}, sc);
    const auto abnormal_m = al_nth(int64_t{2}, sc);
    const auto has_ce_m = al_nth(int64_t{3}, sc);
    const auto rw = al_if((al_truthy(has_hnd) || al_truthy(has_hcase)), [&]() { return nullptr; }, [&]() { return xa_air_opt_l_pair_first(blocks, blkidx, in_cnt_m, valtbl); });
    const auto bs = al_if(al_is_null(rw), [&]() { return blocks; }, [&]() { return xa_air_opt_h_merge_blks(blocks, int64_t{0}, nb, rw, nullptr); });
    const auto rr1 = al_if(al_is_null(rw), [&]() { return rr; }, [&]() { return xa_air_opt_blks_rpo_opt(bs, blkidx, nullptr); });
    const auto rpo1 = al_head(rr1);
    const auto rn1 = al_tail(rr1);
    const auto mut_m = xa_air_opt_l_sc_build_mut_set(orig_blocks, in_edges_m, valtbl);
    const auto el = xa_air_opt_l_sc_find_elim(
      rpo1,
      bs,
      orig_blocks,
      in_edges_m,
      abnormal_m,
      rn1,
      valtbl,
      mut_m,
      AlMap{},
      AlMap{},
      AlMap{}
    );
    const auto drop_m = al_nth(int64_t{0}, el);
    const auto new_bp_m = al_nth(int64_t{1}, el);
    const auto subst = al_nth(int64_t{2}, el);
    const auto blks_m = al_if((al_len(drop_m) == int64_t{0}), [&]() { return AlMap{}; }, [&]() { return xa_air_opt_l_sc_apply_rpo(rpo1, bs, drop_m, new_bp_m, subst, AlMap{}); });
    const auto mr = xa_air_opt_l_sc_merge_rpo(
      rpo1,
      bs,
      blks_m,
      blkidx,
      in_cnt_m,
      abnormal_m,
      has_ce_m,
      AlMap{},
      AlMap{}
    );
    const auto merged_m = al_head(mr);
    const auto absorbed = al_tail(mr);
    const auto has_unreach = (xa_air_opt_rn_count(rn1) < nb);
    if ((al_len(drop_m) == int64_t{0}) &&
      (al_len(merged_m) == int64_t{0}) &&
      (!al_truthy(has_unreach))) {
      return al_list(bs, blkidx, (!al_is_null(rw)), rr1);
    } else {
      const auto cp = xa_air_opt_l_sc_compact_loop(
        bs,
        int64_t{0},
        nb,
        rn1,
        blks_m,
        merged_m,
        absorbed,
        int64_t{0},
        nullptr,
        AlMap{},
        xa_air_opt_idm_init(nb)
      );
      const auto nblks = al_nth(int64_t{0}, cp);
      const auto nblkidx = al_nth(int64_t{1}, cp);
      const auto id_map = xa_air_opt_idm_table(nb, rn1, absorbed, al_nth(int64_t{2}, cp));
      const auto nrpo = xa_air_opt_remap_rpo(rpo1, id_map, nullptr);
      const auto nrpo_num = xa_air_opt_rpo_rank(nrpo, al_len(nblks));
      return al_list(nblks, nblkidx, true, al_cons(nrpo, nrpo_num));
    }
  }
}

/// Extracts `(cond-var h-id c-id)` from a 0-arg `br` terminator between two distinct non-self blocks, else nil.
[[nodiscard]] AlVal xa_air_opt_l_fd_br(auto blk, auto b, auto blkidx) {
  const auto term = xa_air_blk_term(blk);
  if (al_is_null(term) ||
    (!(al_equal([&]() -> AlVal {
      const auto o = xa_air_term_op(term);
      if (al_is_str(o)) {
        return o;
      } else {
        return al_str(o);
      }
    }(), "br")))) {
    return nullptr;
  } else {
    const auto targs = xa_air_term_args(term);
    const auto c = al_nth(int64_t{0}, targs);
    const auto tr = al_nth(int64_t{1}, targs);
    const auto fr = al_nth(int64_t{2}, targs);
    if (al_eq(xa_air_v_op_tag(c), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(tr), al_sym("blk-ref")) &&
      al_is_null(xa_air_v_op_arg2(tr)) &&
      al_eq(xa_air_v_op_tag(fr), al_sym("blk-ref")) &&
      al_is_null(xa_air_v_op_arg2(fr))) {
      const auto hi = al_get(blkidx, xa_air_v_op_arg1(tr));
      const auto ci = al_get(blkidx, xa_air_v_op_arg1(fr));
      if ((!al_is_null(hi)) &&
        (!al_is_null(ci)) &&
        (!(hi == ci)) &&
        (!(hi == b)) &&
        (!(ci == b)) &&
        (hi > int64_t{0}) &&
        (ci > int64_t{0})) {
        return al_list(xa_air_v_op_arg1(c), hi, ci);
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Extracts `(tgt-id . edge-args)` from an unconditional `jump` terminator, else nil.
[[nodiscard]] AlVal xa_air_opt_l_fd_jump(auto blk, auto blkidx) {
  const auto term = xa_air_blk_term(blk);
  if (al_is_null(term) ||
    (!(al_equal([&]() -> AlVal {
      const auto o = xa_air_term_op(term);
      if (al_is_str(o)) {
        return o;
      } else {
        return al_str(o);
      }
    }(), "jump")))) {
    return nullptr;
  } else {
    const auto r = al_head(xa_air_term_args(term));
    if (al_eq(xa_air_v_op_tag(r), al_sym("blk-ref"))) {
      const auto tid = al_get(blkidx, xa_air_v_op_arg1(r));
      if ((!al_is_null(tid)) && (tid > int64_t{0})) {
        return al_cons(tid, xa_air_v_op_arg2(r));
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Fast zero-map probe checking whether any block in `blocks` starts two consecutive diamond shapes
/// `P->(h1,c1)->j1->(h2,c2)->j2` whose join `j1` has at most 3 instructions.
[[nodiscard]] AlVal xa_air_opt_l_fd_has_cand_p(auto blocks, auto b, auto nb, auto blkidx) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto br1 = xa_air_opt_l_fd_br(al_vec_ref(blocks, b), b, blkidx);
    if (al_is_null(br1)) {
      return xa_air_opt_l_fd_has_cand_p(blocks, al_fx_add(b, int64_t{1}), nb, blkidx);
    } else {
      const auto j1a = xa_air_opt_l_fd_jump(al_vec_ref(blocks, al_nth(int64_t{1}, br1)), blkidx);
      const auto j1b = al_if(al_is_null(j1a), [&]() { return nullptr; }, [&]() { return xa_air_opt_l_fd_jump(al_vec_ref(blocks, al_nth(int64_t{2}, br1)), blkidx); });
      if ((!al_is_null(j1b)) && (al_head(j1a) == al_head(j1b))) {
        const auto bj1 = al_vec_ref(blocks, al_head(j1a));
        const auto br2 = al_if((al_len(xa_air_blk_insts(bj1)) <= int64_t{3}), [&]() { return xa_air_opt_l_fd_br(bj1, al_head(j1a), blkidx); }, [&]() { return nullptr; });
        if (al_is_null(br2)) {
          return xa_air_opt_l_fd_has_cand_p(blocks, al_fx_add(b, int64_t{1}), nb, blkidx);
        } else {
          const auto j2a = xa_air_opt_l_fd_jump(al_vec_ref(blocks, al_nth(int64_t{1}, br2)), blkidx);
          const auto j2b = al_if(al_is_null(j2a), [&]() { return nullptr; }, [&]() { return xa_air_opt_l_fd_jump(al_vec_ref(blocks, al_nth(int64_t{2}, br2)), blkidx); });
          if ((!al_is_null(j2b)) && (al_head(j2a) == al_head(j2b))) {
            return true;
          } else {
            return xa_air_opt_l_fd_has_cand_p(blocks, al_fx_add(b, int64_t{1}), nb, blkidx);
          }
        }
      } else {
        return xa_air_opt_l_fd_has_cand_p(blocks, al_fx_add(b, int64_t{1}), nb, blkidx);
      }
    }
  }
}

/// Tail-recursive counting worklist: `ops` is the operand list being scanned and `rest` the stack of operand lists
/// suspended at a nested blk-ref or sw-arm, keeping the nested walk free of non-tail direct self-recursion.
[[nodiscard]] AlVal xa_air_opt_l_fd_use_ops_wl(auto ops, auto rest, auto want, auto um) {
  if (al_is_null(ops)) {
    if (al_is_null(rest)) {
      return um;
    } else {
      return xa_air_opt_l_fd_use_ops_wl(al_head(rest), al_tail(rest), want, um);
    }
  } else {
    const auto o = al_head(ops);
    const auto tg = al_if(al_is_pair(o), [&]() { return al_head(o); }, [&]() { return nullptr; });
    if (al_eq(tg, al_sym("var"))) {
      const auto nm = al_nth(int64_t{1}, o);
      if ((!al_is_null(want)) && (!(al_has(want, nm)))) {
        return xa_air_opt_l_fd_use_ops_wl(al_tail(ops), rest, want, um);
      } else {
        const auto c = al_get(um, nm);
        return xa_air_opt_l_fd_use_ops_wl(
          al_tail(ops),
          rest,
          want,
          al_put(um, nm, al_if(al_is_null(c), [&]() { return int64_t{1}; }, [&]() { return al_fx_add(c, int64_t{1}); }))
        );
      }
    } else if (al_eq(tg, al_sym("blk-ref"))) {
      return xa_air_opt_l_fd_use_ops_wl(al_nth(int64_t{2}, o), al_cons(al_tail(ops), rest), want, um);
    } else if (al_eq(tg, al_sym("sw-arm")) &&
      al_is_pair(al_nth(int64_t{2}, o)) &&
      al_eq(al_head(al_nth(int64_t{2}, o)), al_sym("blk-ref"))) {
      return xa_air_opt_l_fd_use_ops_wl(
        al_nth(int64_t{2}, al_nth(int64_t{2}, o)),
        al_cons(al_tail(ops), rest),
        want,
        um
      );
    } else {
      return xa_air_opt_l_fd_use_ops_wl(al_tail(ops), rest, want, um);
    }
  }
}

/// Increments SSA var use counts in `um` for an operand list (only for vars in `want` when `want` is non-nil).
[[nodiscard]] AlVal xa_air_opt_l_fd_use_ops(auto ops, auto want, auto um) {
  return xa_air_opt_l_fd_use_ops_wl(ops, nullptr, want, um);
}

/// Records canonical unattributed `l.eq`/`l.ne` definitions in `eq-m` across one block's instructions.
[[nodiscard]] AlVal xa_air_opt_l_fd_scan_eq(auto insts, auto i, auto n, auto eq_m) {
  if (i >= n) {
    return eq_m;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op0 = xa_air_inst_op(ins);
    const auto op = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
    const auto dsts = xa_air_inst_dsts(ins);
    const auto args = xa_air_inst_args(ins);
    const auto eq1 = [&]() -> AlVal {
      if (al_is_pair(dsts) &&
        al_is_null(al_tail(dsts)) &&
        al_is_null(xa_air_inst_attrs(ins)) &&
        (al_equal(op, "l.eq") || al_equal(op, "l.ne")) &&
        al_is_pair(args) &&
        al_is_pair(al_tail(args))) {
        const auto k = xa_air_opt_gvn_test_key(op, al_nth(int64_t{0}, args), al_nth(int64_t{1}, args));
        if (al_is_null(k)) {
          return eq_m;
        } else {
          return al_put(eq_m, xa_air_v_dst_name(al_head(dsts)), k);
        }
      } else {
        return eq_m;
      }
    }();
    return xa_air_opt_l_fd_scan_eq(insts, al_fx_add(i, int64_t{1}), n, eq1);
  }
}

/// Adds single-dst names of `insts` to `want` so global use counting ignores unrelated SSA variables.
[[nodiscard]] AlVal xa_air_opt_l_fd_add_want(auto insts, auto i, auto n, auto want) {
  if (i >= n) {
    return want;
  } else {
    const auto dsts = xa_air_inst_dsts(al_vec_ref(insts, i));
    return xa_air_opt_l_fd_add_want(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      al_if((al_is_pair(dsts) && al_is_null(al_tail(dsts))), [&]() { return al_put(want, xa_air_v_dst_name(al_head(dsts)), true); }, [&]() { return want; })
    );
  }
}

/// Counts incoming terminator edges into each block id.
[[nodiscard]] AlVal xa_air_opt_l_fd_incnt_ops(auto ops, auto blkidx, auto ic) {
  if (al_is_null(ops)) {
    return ic;
  } else {
    const auto o = al_head(ops);
    const auto tg = al_if(al_is_pair(o), [&]() { return al_head(o); }, [&]() { return nullptr; });
    const auto bref = [&]() -> AlVal {
      if (al_eq(tg, al_sym("blk-ref"))) {
        return o;
      } else if (al_eq(tg, al_sym("sw-arm")) &&
        al_is_pair(al_nth(int64_t{2}, o)) &&
        al_eq(al_head(al_nth(int64_t{2}, o)), al_sym("blk-ref"))) {
        return al_nth(int64_t{2}, o);
      } else {
        return nullptr;
      }
    }();
    const auto tid = al_if(al_is_null(bref), [&]() { return nullptr; }, [&]() { return al_get(blkidx, al_nth(int64_t{1}, bref)); });
    return xa_air_opt_l_fd_incnt_ops(
      al_tail(ops),
      blkidx,
      [&]() -> AlVal {
        if (al_is_null(tid)) {
          return ic;
        } else {
          const auto c = al_get(ic, tid);
          return al_put(ic, tid, al_if(al_is_null(c), [&]() { return int64_t{1}; }, [&]() { return al_fx_add(c, int64_t{1}); }));
        }
      }()
    );
  }
}

/// Pass 1: builds `in-cnt-m` and `eq-def-m` across all blocks without counting unrelated SSA variable uses.
[[nodiscard]] AlVal xa_air_opt_l_fd_analyze1(auto blocks, auto b, auto nb, auto blkidx, auto ic, auto eq_m) {
  if (b >= nb) {
    return al_cons(ic, eq_m);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto term = xa_air_blk_term(blk);
    const auto targs = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); });
    return xa_air_opt_l_fd_analyze1(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      blkidx,
      xa_air_opt_l_fd_incnt_ops(targs, blkidx, ic),
      xa_air_opt_l_fd_scan_eq(insts, int64_t{0}, al_len(insts), eq_m)
    );
  }
}

/// Collects dst names of candidate diamond joins `j1` whose branch condition matches their predecessor diamond's,
/// returning `(want . any-candidate)` so a 0-instruction `j1` still reports a candidate and fusion stays local.
[[nodiscard]] AlVal xa_air_opt_l_fd_collect_want(auto blocks, auto b, auto nb, auto blkidx, auto ic, auto eq_m, auto want, auto cand) {
  if (b >= nb) {
    return al_cons(want, cand);
  } else {
    const auto br1 = xa_air_opt_l_fd_br(al_vec_ref(blocks, b), b, blkidx);
    if (al_is_null(br1)) {
      return xa_air_opt_l_fd_collect_want(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        blkidx,
        ic,
        eq_m,
        want,
        cand
      );
    } else {
      const auto h1 = al_nth(int64_t{1}, br1);
      const auto c1b = al_nth(int64_t{2}, br1);
      const auto j1a = al_if((al_equal(al_get(ic, h1), int64_t{1}) && al_equal(al_get(ic, c1b), int64_t{1})), [&]() { return xa_air_opt_l_fd_jump(al_vec_ref(blocks, h1), blkidx); }, [&]() { return nullptr; });
      const auto j1b = al_if(al_is_null(j1a), [&]() { return nullptr; }, [&]() { return xa_air_opt_l_fd_jump(al_vec_ref(blocks, c1b), blkidx); });
      if ((!al_is_null(j1b)) &&
        (al_head(j1a) == al_head(j1b)) &&
        al_equal(al_get(ic, al_head(j1a)), int64_t{2})) {
        const auto j1 = al_head(j1a);
        const auto bj1 = al_vec_ref(blocks, j1);
        const auto j1i = xa_air_blk_insts(bj1);
        const auto br2 = al_if((al_len(j1i) <= int64_t{3}), [&]() { return xa_air_opt_l_fd_br(bj1, j1, blkidx); }, [&]() { return nullptr; });
        if ((!al_is_null(br2)) &&
          al_truthy(xa_air_opt_l_fd_same_cond_p(al_nth(int64_t{0}, br1), al_nth(int64_t{0}, br2), eq_m))) {
          return xa_air_opt_l_fd_collect_want(
            blocks,
            al_fx_add(b, int64_t{1}),
            nb,
            blkidx,
            ic,
            eq_m,
            xa_air_opt_l_fd_add_want(j1i, int64_t{0}, al_len(j1i), want),
            true
          );
        } else {
          return xa_air_opt_l_fd_collect_want(
            blocks,
            al_fx_add(b, int64_t{1}),
            nb,
            blkidx,
            ic,
            eq_m,
            want,
            cand
          );
        }
      } else {
        return xa_air_opt_l_fd_collect_want(
          blocks,
          al_fx_add(b, int64_t{1}),
          nb,
          blkidx,
          ic,
          eq_m,
          want,
          cand
        );
      }
    }
  }
}

/// Counts uses inside one block's instruction range `i..n`, restricted to the tiny `want` set of
/// candidate join-block SSA values so unrelated variables never enter the count map.
[[nodiscard]] AlVal xa_air_opt_l_fd_count_want_insts(auto insts, auto i, auto n, auto want, auto um) {
  if (i >= n) {
    return um;
  } else {
    return xa_air_opt_l_fd_count_want_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      want,
      xa_air_opt_l_fd_use_ops(xa_air_inst_args(al_vec_ref(insts, i)), want, um)
    );
  }
}

/// Counts uses across all blocks restricted to `want`.
[[nodiscard]] AlVal xa_air_opt_l_fd_count_want(auto blocks, auto b, auto nb, auto want, auto um) {
  if (b >= nb) {
    return um;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto u1 = xa_air_opt_l_fd_count_want_insts(insts, int64_t{0}, al_len(insts), want, um);
    const auto term = xa_air_blk_term(blk);
    return xa_air_opt_l_fd_count_want(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      want,
      al_if(al_is_null(term), [&]() { return u1; }, [&]() { return xa_air_opt_l_fd_use_ops(xa_air_term_args(term), want, u1); })
    );
  }
}

/// Counts only candidate join definitions used by an arm; unrelated SSA values need no counts.
[[nodiscard]] AlVal xa_air_opt_l_fd_blk_uses(auto blk, auto want) {
  const auto insts = xa_air_blk_insts(blk);
  const auto u1 = xa_air_opt_l_fd_count_want_insts(insts, int64_t{0}, al_len(insts), want, AlMap{});
  const auto term = xa_air_blk_term(blk);
  if (al_is_null(term)) {
    return u1;
  } else {
    return xa_air_opt_l_fd_use_ops(xa_air_term_args(term), want, u1);
  }
}

/// Partitions `j1`'s instructions into `(h-insts . c-insts)` (dropping the redundant `br` condition `c2`),
/// returning nil if any instruction has effects or escapes beyond a single successor arm (`h2` or `c2b`).
[[nodiscard]] AlVal xa_air_opt_l_fd_split_j1(auto insts, auto i, auto n, auto c2, auto um, auto uh2, auto uc2, auto h_acc, auto c_acc) {
  if (i >= n) {
    return al_cons(al_reverse(h_acc), al_reverse(c_acc));
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto dsts = xa_air_inst_dsts(ins);
    const auto op0 = xa_air_inst_op(ins);
    const auto op = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
    const auto d0 = al_if((al_is_pair(dsts) && al_is_null(al_tail(dsts))), [&]() { return xa_air_v_dst_name(al_head(dsts)); }, [&]() { return nullptr; });
    if (al_is_null(d0)) {
      return nullptr;
    } else if (al_equal(d0, c2) && al_equal(al_get(um, d0), int64_t{1})) {
      return xa_air_opt_l_fd_split_j1(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        c2,
        um,
        uh2,
        uc2,
        h_acc,
        c_acc
      );
    } else if (!(al_is_null(xa_air_inst_attrs(ins)) && al_truthy(xa_air_opt_dce_pure_fast_p(op)))) {
      return nullptr;
    } else {
      const auto tot = al_get(um, d0);
      const auto nh = al_get(uh2, d0);
      const auto nc = al_get(uc2, d0);
      if ((!al_is_null(nc)) && al_is_null(nh) && al_equal(tot, nc)) {
        return xa_air_opt_l_fd_split_j1(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          c2,
          um,
          uh2,
          uc2,
          h_acc,
          al_cons(ins, c_acc)
        );
      } else if ((!al_is_null(nh)) && al_is_null(nc) && al_equal(tot, nh)) {
        return xa_air_opt_l_fd_split_j1(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          c2,
          um,
          uh2,
          uc2,
          al_cons(ins, h_acc),
          c_acc
        );
      } else {
        return nullptr;
      }
    }
  }
}

/// Builds substitution map `param-name -> arg-op` from block parameters and edge arguments.
[[nodiscard]] AlVal xa_air_opt_l_fd_subst_map(auto params, auto args, auto sm) {
  if (al_is_null(params) || al_is_null(args)) {
    return sm;
  } else {
    return xa_air_opt_l_fd_subst_map(
      al_tail(params),
      al_tail(args),
      al_put(sm, xa_air_v_param_name(al_head(params)), al_head(args))
    );
  }
}

/// Appends vector `v` of instructions onto reverse accumulator `acc` (optionally substituting with `sm`).
[[nodiscard]] AlVal xa_air_opt_l_fd_append_vec(auto v, auto i, auto n, auto sm, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto ins = al_vec_ref(v, i);
    return xa_air_opt_l_fd_append_vec(
      v,
      al_fx_add(i, int64_t{1}),
      n,
      sm,
      al_cons(al_if(al_is_null(sm), [&]() { return ins; }, [&]() { return xa_air_opt_subst_inst(ins, sm); }), acc)
    );
  }
}

/// Appends list `ls` of instructions onto reverse accumulator `acc` (optionally substituting with `sm`).
[[nodiscard]] AlVal xa_air_opt_l_fd_append_list(auto ls, auto sm, auto acc) {
  if (al_is_null(ls)) {
    return acc;
  } else {
    const auto ins = al_head(ls);
    return xa_air_opt_l_fd_append_list(
      al_tail(ls),
      sm,
      al_cons(al_if(al_is_null(sm), [&]() { return ins; }, [&]() { return xa_air_opt_subst_inst(ins, sm); }), acc)
    );
  }
}

/// Substitutes an operand list with `sm` (or returns `args` unchanged when `sm` is nil).
[[nodiscard]] AlVal xa_air_opt_l_fd_subst_ops(auto args, auto sm, auto acc) {
  if (al_is_null(sm)) {
    return args;
  } else if (al_is_null(args)) {
    return al_reverse(acc);
  } else {
    return xa_air_opt_l_fd_subst_ops(
      al_tail(args),
      sm,
      al_cons(xa_air_opt_subst_op(al_head(args), sm), acc)
    );
  }
}

/// True when two branch condition vars `c1` and `c2` are provably identical (`eq` or same pure `l.eq`/`l.ne` key).
[[nodiscard]] AlVal xa_air_opt_l_fd_same_cond_p(auto c1, auto c2, auto eq_m) {
  return al_or(
    al_equal(c1, c2),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto k1 = al_get(eq_m, c1);
        return ((!al_is_null(k1)) && al_equal(k1, al_get(eq_m, c2)));
      }();
    }
  );
}

/// True when a block has no handler or loop-header attribute.
[[nodiscard]] AlVal xa_air_opt_l_fd_plain_blk_p(auto blk) {
  const auto a = xa_air_blk_attrs(blk);
  return ((!(al_truthy(xa_air_opt_tags_has_p(a, "handler")))) &&
    (!(al_truthy(xa_air_opt_tags_has_p(a, "loop-header")))));
}

/// Looks up current version of block `id` in `blks-m` fallback `blocks`.
[[nodiscard]] AlVal xa_air_opt_l_fd_get_blk(auto id, auto blocks, auto blks_m) {
  const auto b = al_get(blks_m, id);
  if (al_is_null(b)) {
    return al_vec_ref(blocks, id);
  } else {
    return b;
  }
}

/// True when every edge argument in `args` is a `'var` operand (preserving var-only ops and `h.refine` dominance).
[[nodiscard]] AlVal xa_air_opt_l_fd_all_vars_p(auto args) {
  if (al_is_null(args)) {
    return true;
  } else if (al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var"))) {
    return xa_air_opt_l_fd_all_vars_p(al_tail(args));
  } else {
    return nullptr;
  }
}

/// Rejects a join parameter whose value cannot be carried across the second diamond's arms once fused:
/// a `ptr` param would be re-read after an intervening safepoint (Rule P1) and any non-droppable fact
/// (`unique`, `young`, arena/immutable ownership) stops holding once the incoming value outlives the join.
[[nodiscard]] AlVal xa_air_opt_l_fd_param_fusable_p(auto p) {
  return ((!(al_truthy(xa_air_v_type_is_p(xa_air_v_param_type(p), "ptr")))) &&
    (!al_truthy(xa_air_opt_l_sc_protected_fact_p(xa_air_v_param_facts(p)))));
}

/// Gates a join's whole parameter list for fusion, symmetric with `xa-air-opt-l-sc-params-loop`'s rejections.
[[nodiscard]] AlVal xa_air_opt_l_fd_params_fusable_p(auto ps) {
  if (al_is_null(ps)) {
    return true;
  } else if (al_truthy(xa_air_opt_l_fd_param_fusable_p(al_head(ps)))) {
    return xa_air_opt_l_fd_params_fusable_p(al_tail(ps));
  } else {
    return nullptr;
  }
}

/// True when an instruction ends the lifetime of a value a fused arm would carry past it: `h.arena.exit`
/// kills every val of the closing arena region and a consuming reuse op invalidates its unique operand.
[[nodiscard]] AlVal xa_air_opt_l_fd_kills_carried_p(auto ins) {
  const auto op0 = xa_air_inst_op(ins);
  const auto opstr = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
  return al_or(
    al_equal(opstr, "h.arena.exit"),
    [&]() -> AlVal {
      return al_or(
        (!((xa_air_v_op_flags(xa_air_op_info(opstr)) & int64_t{64}) == int64_t{0})),
        [&]() -> AlVal {
          return xa_air_v_is_consuming_p(ins);
        }
      );
    }
  );
}

/// Scans `insts[i..n)` for any instruction that would kill a join-parameter value carried into the fused terminator.
[[nodiscard]] AlVal xa_air_opt_l_fd_kills_carried_insts_p(auto insts, auto i, auto n) {
  if (i >= n) {
    return nullptr;
  } else if (al_truthy(xa_air_opt_l_fd_kills_carried_p(al_vec_ref(insts, i)))) {
    return true;
  } else {
    return xa_air_opt_l_fd_kills_carried_insts_p(insts, al_fx_add(i, int64_t{1}), n);
  }
}

/// True when either second-diamond arm kills a value that the join parameters would carry to the new terminator.
[[nodiscard]] AlVal xa_air_opt_l_fd_arms_kill_p(auto h2i, auto c2i) {
  return al_or(
    xa_air_opt_l_fd_kills_carried_insts_p(h2i, int64_t{0}, al_len(h2i)),
    [&]() -> AlVal {
      return xa_air_opt_l_fd_kills_carried_insts_p(c2i, int64_t{0}, al_len(c2i));
    }
  );
}

/// Attempts to fuse consecutive same-condition diamonds starting at header `p` (`c1`, `h1`, `c1b` -> `j1` -> ...).
/// Returns `(list blks-m dead-m fused-p)`.
[[nodiscard]] AlVal xa_air_opt_l_fd_fuse_from(auto p, auto c1, auto h1, auto c1b, auto blocks, auto blkidx, auto ic, auto um, auto eq_m, auto blks_m, auto dead_m, auto fused) {
  const auto bh1 = xa_air_opt_l_fd_get_blk(h1, blocks, blks_m);
  const auto bc1 = xa_air_opt_l_fd_get_blk(c1b, blocks, blks_m);
  const auto j1a = xa_air_opt_l_fd_jump(bh1, blkidx);
  const auto j1b = al_if(al_is_null(j1a), [&]() { return nullptr; }, [&]() { return xa_air_opt_l_fd_jump(bc1, blkidx); });
  if (al_is_null(j1b) || (!(al_head(j1a) == al_head(j1b)))) {
    return al_list(blks_m, dead_m, fused);
  } else {
    const auto j1 = al_head(j1a);
    const auto bj1 = xa_air_opt_l_fd_get_blk(j1, blocks, blks_m);
    const auto j1i = xa_air_blk_insts(bj1);
    const auto br2 = [&]() -> AlVal {
      if ((j1 == p) ||
        (j1 == h1) ||
        (j1 == c1b) ||
        al_has(dead_m, j1) ||
        (al_len(j1i) > int64_t{3}) ||
        (!(al_equal(al_get(ic, j1), int64_t{2}))) ||
        (!al_truthy(xa_air_opt_l_fd_plain_blk_p(bj1)))) {
        return nullptr;
      } else {
        return xa_air_opt_l_fd_br(bj1, j1, blkidx);
      }
    }();
    if (al_is_null(br2) ||
      (!(al_truthy(xa_air_opt_l_fd_same_cond_p(c1, al_nth(int64_t{0}, br2), eq_m))))) {
      return al_list(blks_m, dead_m, fused);
    } else {
      const auto c2 = al_nth(int64_t{0}, br2);
      const auto h2 = al_nth(int64_t{1}, br2);
      const auto c2b = al_nth(int64_t{2}, br2);
      const auto bh2 = xa_air_opt_l_fd_get_blk(h2, blocks, blks_m);
      const auto bc2 = xa_air_opt_l_fd_get_blk(c2b, blocks, blks_m);
      const auto j2a = [&]() -> AlVal {
        if (al_has(dead_m, h2) ||
          al_has(dead_m, c2b) ||
          al_has(blks_m, h2) ||
          al_has(blks_m, c2b) ||
          (h2 == p) ||
          (h2 == h1) ||
          (h2 == c1b) ||
          (c2b == p) ||
          (c2b == h1) ||
          (c2b == c1b) ||
          (!(al_equal(al_get(ic, h2), int64_t{1}))) ||
          (!(al_equal(al_get(ic, c2b), int64_t{1}))) ||
          al_is_pair(xa_air_blk_params(bh2)) ||
          al_is_pair(xa_air_blk_params(bc2)) ||
          (!al_truthy(xa_air_opt_l_fd_plain_blk_p(bh2))) ||
          (!al_truthy(xa_air_opt_l_fd_plain_blk_p(bc2)))) {
          return nullptr;
        } else {
          return xa_air_opt_l_fd_jump(bh2, blkidx);
        }
      }();
      const auto j2b = al_if(al_is_null(j2a), [&]() { return nullptr; }, [&]() { return xa_air_opt_l_fd_jump(bc2, blkidx); });
      if (al_is_null(j2b) || (!(al_head(j2a) == al_head(j2b)))) {
        return al_list(blks_m, dead_m, fused);
      } else {
        const auto j2 = al_head(j2a);
        const auto bj2 = xa_air_opt_l_fd_get_blk(j2, blocks, blks_m);
        const auto j1p = xa_air_blk_params(bj1);
        const auto j2p = xa_air_blk_params(bj2);
        if (al_has(dead_m, j2) ||
          al_has(blks_m, j2) ||
          (j2 == p) ||
          (j2 == h1) ||
          (j2 == c1b) ||
          (j2 == j1) ||
          (j2 == h2) ||
          (j2 == c2b) ||
          (!(al_equal(al_get(ic, j2), int64_t{2}))) ||
          (!al_truthy(xa_air_opt_l_fd_plain_blk_p(bj2))) ||
          (!(xa_list_len(j1p) == xa_list_len(al_tail(j1a)))) ||
          (!(xa_list_len(j1p) == xa_list_len(al_tail(j1b)))) ||
          (!(xa_list_len(j2p) == xa_list_len(al_tail(j2a)))) ||
          (!(xa_list_len(j2p) == xa_list_len(al_tail(j2b)))) ||
          al_truthy(xa_air_opt_l_sc_starts_pinned_p(xa_air_blk_insts(bh2))) ||
          al_truthy(xa_air_opt_l_sc_starts_pinned_p(xa_air_blk_insts(bc2))) ||
          (al_is_pair(j1p) &&
            ((!al_truthy(xa_air_opt_l_fd_params_fusable_p(j1p))) ||
              al_truthy(xa_air_opt_l_fd_arms_kill_p(xa_air_blk_insts(bh2), xa_air_blk_insts(bc2))) ||
              (!(al_truthy(xa_air_opt_l_fd_all_vars_p(al_tail(j1a))) &&
                al_truthy(xa_air_opt_l_fd_all_vars_p(al_tail(j1b)))))))) {
          return al_list(blks_m, dead_m, fused);
        } else {
          const auto ni = al_len(j1i);
          const auto sp = [&]() -> AlVal {
            if (ni == int64_t{0}) {
              return al_cons(nullptr, nullptr);
            } else {
              return xa_air_opt_l_fd_split_j1(
                j1i,
                int64_t{0},
                ni,
                c2,
                um,
                xa_air_opt_l_fd_blk_uses(bh2, um),
                xa_air_opt_l_fd_blk_uses(bc2, um),
                nullptr,
                nullptr
              );
            }
          }();
          if (al_is_null(sp)) {
            return al_list(blks_m, dead_m, fused);
          } else {
            const auto sm_h = al_if(al_is_null(j1p), [&]() { return nullptr; }, [&]() { return xa_air_opt_l_fd_subst_map(j1p, al_tail(j1a), AlMap{}); });
            const auto sm_c = al_if(al_is_null(j1p), [&]() { return nullptr; }, [&]() { return xa_air_opt_l_fd_subst_map(j1p, al_tail(j1b), AlMap{}); });
            const auto h1i = xa_air_blk_insts(bh1);
            const auto h2i = xa_air_blk_insts(bh2);
            const auto c1i = xa_air_blk_insts(bc1);
            const auto c2i = xa_air_blk_insts(bc2);
            const auto nh1i = xa_air_list_to_vec(
              al_reverse(xa_air_opt_l_fd_append_vec(
                h2i,
                int64_t{0},
                al_len(h2i),
                sm_h,
                xa_air_opt_l_fd_append_list(
                  al_head(sp),
                  sm_h,
                  xa_air_opt_l_fd_append_vec(h1i, int64_t{0}, al_len(h1i), nullptr, nullptr)
                )
              ))
            );
            const auto nc1i = xa_air_list_to_vec(
              al_reverse(xa_air_opt_l_fd_append_vec(
                c2i,
                int64_t{0},
                al_len(c2i),
                sm_c,
                xa_air_opt_l_fd_append_list(
                  al_tail(sp),
                  sm_c,
                  xa_air_opt_l_fd_append_vec(c1i, int64_t{0}, al_len(c1i), nullptr, nullptr)
                )
              ))
            );
            const auto j2name = xa_air_blk_name(bj2);
            const auto nh1args = xa_append_fast(al_tail(j1a), xa_air_opt_l_fd_subst_ops(al_tail(j2a), sm_h, nullptr));
            const auto nc1args = xa_append_fast(al_tail(j1b), xa_air_opt_l_fd_subst_ops(al_tail(j2b), sm_c, nullptr));
            const auto nh1 = xa_air_mk_blk(
              xa_air_blk_id(bh1),
              xa_air_blk_name(bh1),
              nullptr,
              nh1i,
              xa_air_mk_term(
                "jump",
                al_list(al_list(al_sym("blk-ref"), j2name, nh1args)),
                xa_air_term_src(xa_air_blk_term(bh1)),
                nullptr
              ),
              xa_air_blk_attrs(bh1)
            );
            const auto nc1 = xa_air_mk_blk(
              xa_air_blk_id(bc1),
              xa_air_blk_name(bc1),
              nullptr,
              nc1i,
              xa_air_mk_term(
                "jump",
                al_list(al_list(al_sym("blk-ref"), j2name, nc1args)),
                xa_air_term_src(xa_air_blk_term(bc1)),
                nullptr
              ),
              xa_air_blk_attrs(bc1)
            );
            const auto nj2 = xa_air_mk_blk(
              xa_air_blk_id(bj2),
              j2name,
              xa_append_fast(j1p, j2p),
              xa_air_blk_insts(bj2),
              xa_air_blk_term(bj2),
              xa_air_blk_attrs(bj2)
            );
            const auto bm1 = al_put(al_put(al_put(blks_m, h1, nh1), c1b, nc1), j2, nj2);
            const auto dm1 = al_put(al_put(al_put(dead_m, j1, true), h2, true), c2b, true);
            return xa_air_opt_l_fd_fuse_from(p, c1, h1, c1b, blocks, blkidx, ic, um, eq_m, bm1, dm1, true);
          }
        }
      }
    }
  }
}

/// Drives consecutive same-condition diamond fusion across all blocks `b..nb`.
[[nodiscard]] AlVal xa_air_opt_l_fd_loop(auto blocks, auto b, auto nb, auto blkidx, auto ic, auto um, auto eq_m, auto blks_m, auto dead_m, auto chg) {
  if (b >= nb) {
    return al_cons(blks_m, chg);
  } else if (al_has(dead_m, b)) {
    return xa_air_opt_l_fd_loop(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      blkidx,
      ic,
      um,
      eq_m,
      blks_m,
      dead_m,
      chg
    );
  } else {
    const auto blk = xa_air_opt_l_fd_get_blk(b, blocks, blks_m);
    const auto br = xa_air_opt_l_fd_br(blk, b, blkidx);
    if (al_is_null(br)) {
      return xa_air_opt_l_fd_loop(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        blkidx,
        ic,
        um,
        eq_m,
        blks_m,
        dead_m,
        chg
      );
    } else {
      const auto h1 = al_nth(int64_t{1}, br);
      const auto c1b = al_nth(int64_t{2}, br);
      const auto bh1 = xa_air_opt_l_fd_get_blk(h1, blocks, blks_m);
      const auto bc1 = xa_air_opt_l_fd_get_blk(c1b, blocks, blks_m);
      if (al_has(dead_m, h1) ||
        al_has(dead_m, c1b) ||
        (!(al_equal(al_get(ic, h1), int64_t{1}))) ||
        (!(al_equal(al_get(ic, c1b), int64_t{1}))) ||
        al_is_pair(xa_air_blk_params(bh1)) ||
        al_is_pair(xa_air_blk_params(bc1)) ||
        (!al_truthy(xa_air_opt_l_fd_plain_blk_p(bh1))) ||
        (!al_truthy(xa_air_opt_l_fd_plain_blk_p(bc1)))) {
        return xa_air_opt_l_fd_loop(
          blocks,
          al_fx_add(b, int64_t{1}),
          nb,
          blkidx,
          ic,
          um,
          eq_m,
          blks_m,
          dead_m,
          chg
        );
      } else {
        const auto fr = xa_air_opt_l_fd_fuse_from(
          b,
          al_nth(int64_t{0}, br),
          h1,
          c1b,
          blocks,
          blkidx,
          ic,
          um,
          eq_m,
          blks_m,
          dead_m,
          nullptr
        );
        return xa_air_opt_l_fd_loop(
          blocks,
          al_fx_add(b, int64_t{1}),
          nb,
          blkidx,
          ic,
          um,
          eq_m,
          al_nth(int64_t{0}, fr),
          al_nth(int64_t{1}, fr),
          al_or(chg, [&]() -> AlVal { return al_nth(int64_t{2}, fr); })
        );
      }
    }
  }
}

/// Rebuilds the block vector applying fused diamond updates from `blks-m`.
[[nodiscard]] AlVal xa_air_opt_l_fd_rebuild(auto blocks, auto b, auto nb, auto blks_m, auto acc) {
  if (b >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto u = al_get(blks_m, b);
    return xa_air_opt_l_fd_rebuild(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      blks_m,
      al_cons(al_if(al_is_null(u), [&]() { return al_vec_ref(blocks, b); }, [&]() { return u; }), acc)
    );
  }
}

/// Fuses consecutive same-condition AIR-L diamonds (such as repeated `vec-ref` mutable-vs-immutable kind checks)
/// into a single branch with straight-line hot loads and a unified cold fallback; zero-map fast exit when absent.
[[nodiscard]] AlVal xa_air_opt_l_fuse_diamonds_core(auto blocks, auto blkidx, auto has_hnd, auto has_hcase) {
  const auto nb = al_len(blocks);
  if (al_truthy(has_hnd) ||
    al_truthy(has_hcase) ||
    (nb < int64_t{7}) ||
    (!(al_truthy(xa_air_opt_l_fd_has_cand_p(blocks, int64_t{0}, nb, blkidx))))) {
    return al_cons(blocks, nullptr);
  } else {
    const auto an = xa_air_opt_l_fd_analyze1(blocks, int64_t{0}, nb, blkidx, AlMap{}, AlMap{});
    const auto ic = al_head(an);
    const auto eq_m = al_tail(an);
    const auto wr = xa_air_opt_l_fd_collect_want(blocks, int64_t{0}, nb, blkidx, ic, eq_m, AlMap{}, nullptr);
    const auto want = al_head(wr);
    if (al_is_null(al_tail(wr))) {
      return al_cons(blocks, nullptr);
    } else {
      const auto um = al_if((al_len(want) == int64_t{0}), [&]() { return AlMap{}; }, [&]() { return xa_air_opt_l_fd_count_want(blocks, int64_t{0}, nb, want, AlMap{}); });
      const auto lr = xa_air_opt_l_fd_loop(
        blocks,
        int64_t{0},
        nb,
        blkidx,
        ic,
        um,
        eq_m,
        AlMap{},
        AlMap{},
        nullptr
      );
      if (al_is_null(al_tail(lr))) {
        return al_cons(blocks, nullptr);
      } else {
        return al_cons(xa_air_opt_l_fd_rebuild(blocks, int64_t{0}, nb, al_head(lr), nullptr), true);
      }
    }
  }
}

/// Kind-Contradicted Guard Folding
/// Defining instruction of SSA value `vname` from its valtbl block/index, or nil for params and unknown names.
[[nodiscard]] AlVal xa_air_opt_l_kgf_def(auto vname, auto valtbl, auto blocks) {
  const auto ve = xa_air_v_val_entry(vname, valtbl);
  if (al_is_null(ve)) {
    return nullptr;
  } else {
    const auto db = al_nth(int64_t{3}, ve);
    const auto di = al_nth(int64_t{4}, ve);
    if (al_is_int(db) &&
      al_is_int(di) &&
      (db >= int64_t{0}) &&
      (di >= int64_t{0}) &&
      (db < al_len(blocks))) {
      const auto insts = xa_air_blk_insts(al_vec_ref(blocks, db));
      if (di < xa_air_v_ninsts(insts)) {
        return xa_air_v_inst_at(insts, di);
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Mnemonic string of an instruction whose op may be a string or a symbol ("" for nil).
[[nodiscard]] AlVal xa_air_opt_l_kgf_op(auto ins) {
  if (al_is_null(ins)) {
    return "";
  } else {
    const auto op = xa_air_inst_op(ins);
    if (al_is_str(op)) {
      return op;
    } else {
      return al_str(op);
    }
  }
}

/// `(var-name . imm)` for a two-operand list holding one SSA var and one `imm-i` in either order, else nil.
[[nodiscard]] AlVal xa_air_opt_l_kgf_var_imm(auto args) {
  if (al_is_pair(args) && al_is_pair(al_tail(args)) && al_is_null(al_tail(al_tail(args)))) {
    const auto a = al_head(args);
    const auto b = al_nth(int64_t{1}, args);
    if (al_eq(xa_air_v_op_tag(a), al_sym("var")) && al_eq(xa_air_v_op_tag(b), al_sym("imm-i"))) {
      return al_cons(xa_air_v_op_arg1(a), xa_air_v_op_arg1(b));
    } else if (al_eq(xa_air_v_op_tag(b), al_sym("var")) && al_eq(xa_air_v_op_tag(a), al_sym("imm-i"))) {
      return al_cons(xa_air_v_op_arg1(b), xa_air_v_op_arg1(a));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Base SSA name of a raw tag-5 header read `(l.load (type i64) x (i -5))`, or nil for any other load.
[[nodiscard]] AlVal xa_air_opt_l_kgf_hdr_base(auto args) {
  if (al_is_pair(args) &&
    al_is_pair(al_tail(args)) &&
    al_is_pair(al_tail(al_tail(args))) &&
    al_is_null(al_tail(al_tail(al_tail(args)))) &&
    al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")) &&
    al_equal(al_str(xa_air_v_op_arg1(al_head(args))), "i64") &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("var")) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, args)), al_sym("imm-i")) &&
    al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, args)), int64_t{-5})) {
    return xa_air_v_op_arg1(al_nth(int64_t{1}, args));
  } else {
    return nullptr;
  }
}

/// True when integer `x` is one of the subtag codes in `xs`.
[[nodiscard]] AlVal xa_air_opt_l_kgf_memq(auto x, auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_equal(x, al_head(xs))) {
    return true;
  } else {
    return xa_air_opt_l_kgf_memq(x, al_tail(xs));
  }
}

/// True when every value admitted by kind spec `spec` (xa-air-h2l-kind-spec, the representation test `h.is`/`h.check`
/// lower to) fails a guard comparing the masked low tag (`mask` 7) or header subtag (`mask` 248) with `want`. A family
/// kind admits each of its members: "vec" and "struct" cover subtags 104, 120 and 152 (raw structs pass `vec` checks
/// and keep their raw subtag through `vec-set`), so a raw-struct predicate on a `vec` value never folds.
[[nodiscard]] AlVal xa_air_opt_l_kgf_contra_p(auto spec, auto mask, auto want) {
  if (!al_is_pair(spec)) {
    return nullptr;
  } else if (al_equal(mask, int64_t{7})) {
    if (al_eq(al_head(spec), al_sym("tag"))) {
      return (!(al_equal(al_tail(spec), want)));
    } else if (al_eq(al_head(spec), al_sym("subtags"))) {
      return (!(al_equal(want, int64_t{5})));
    } else if (al_eq(al_head(spec), al_sym("word"))) {
      return (!(al_equal((al_tail(spec) & int64_t{7}), want)));
    } else {
      return nullptr;
    }
  } else {
    return (al_eq(al_head(spec), al_sym("subtags")) &&
      (!(al_truthy(xa_air_opt_l_kgf_memq(want, al_tail(spec))))));
  }
}

/// Static value of branch condition `cname` when it is an H-to-L fast-path guard that the tested value's `kind`
/// fact (the verifier's h.refine chain lookup) contradicts: `(l.eq (l.and (l.val.bits x) 7) tag)` or
/// `(l.eq (l.and (l.load i64 x -5) 248) subtag)` gives 'false (`l.ne` gives 'true); nil otherwise.
[[nodiscard]] AlVal xa_air_opt_l_kgf_cond(auto cname, auto valtbl, auto blocks) {
  const auto ci = xa_air_opt_l_kgf_def(cname, valtbl, blocks);
  const auto cop = xa_air_opt_l_kgf_op(ci);
  const auto is_eq = al_equal(cop, "l.eq");
  if (!(al_truthy(is_eq) || al_equal(cop, "l.ne"))) {
    return nullptr;
  } else {
    const auto vk = xa_air_opt_l_kgf_var_imm(xa_air_inst_args(ci));
    if (al_is_null(vk)) {
      return nullptr;
    } else {
      const auto mi = xa_air_opt_l_kgf_def(al_head(vk), valtbl, blocks);
      const auto mk = al_if(al_equal(xa_air_opt_l_kgf_op(mi), "l.and"), [&]() { return xa_air_opt_l_kgf_var_imm(xa_air_inst_args(mi)); }, [&]() { return nullptr; });
      const auto mask = al_if(al_is_null(mk), [&]() { return nullptr; }, [&]() { return al_tail(mk); });
      const auto si = al_if((al_equal(mask, int64_t{7}) || al_equal(mask, int64_t{248})), [&]() { return xa_air_opt_l_kgf_def(al_head(mk), valtbl, blocks); }, [&]() { return nullptr; });
      const auto sop = xa_air_opt_l_kgf_op(si);
      const auto sargs = al_if(al_is_null(si), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(si); });
      const auto x = [&]() -> AlVal {
        if (al_equal(mask, int64_t{7}) &&
          al_equal(sop, "l.val.bits") &&
          al_is_pair(sargs) &&
          al_is_null(al_tail(sargs)) &&
          al_eq(xa_air_v_op_tag(al_head(sargs)), al_sym("var"))) {
          return xa_air_v_op_arg1(al_head(sargs));
        } else if (al_equal(mask, int64_t{248}) && al_equal(sop, "l.load")) {
          return xa_air_opt_l_kgf_hdr_base(sargs);
        } else {
          return nullptr;
        }
      }();
      const auto kf = al_if(al_is_null(x), [&]() { return nullptr; }, [&]() { return xa_air_v_chain_get_fact_loop(x, "kind", valtbl, blocks, AlMap{}, int64_t{0}); });
      const auto spec = al_if((al_is_null(kf) || (!al_is_str(al_tail(kf)))), [&]() { return nullptr; }, [&]() { return xa_air_h2l_kind_spec(al_tail(kf)); });
      const auto contra = xa_air_opt_l_kgf_contra_p(spec, mask, al_tail(vk));
      if (!al_truthy(contra)) {
        return nullptr;
      } else if (al_truthy(is_eq)) {
        return al_sym("false");
      } else {
        return al_sym("true");
      }
    }
  }
}

/// Collects `(block-index . folded-term)` for every `br` on a kind-contradicted guard (nil when none folds).
[[nodiscard]] AlVal xa_air_opt_l_kgf_scan(auto blocks, auto b, auto nb, auto valtbl, auto acc) {
  if (b >= nb) {
    return acc;
  } else {
    const auto term = xa_air_blk_term(al_vec_ref(blocks, b));
    const auto args = al_if(((!al_is_null(term)) && al_equal(al_str(xa_air_term_op(term)), "br")), [&]() { return xa_air_term_args(term); }, [&]() { return nullptr; });
    const auto c_op = al_if(al_is_pair(args), [&]() { return al_head(args); }, [&]() { return nullptr; });
    const auto cv = al_if(al_eq(xa_air_v_op_tag(c_op), al_sym("var")), [&]() { return xa_air_opt_l_kgf_cond(xa_air_v_op_arg1(c_op), valtbl, blocks); }, [&]() { return nullptr; });
    return xa_air_opt_l_kgf_scan(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      valtbl,
      al_if(al_is_null(cv), [&]() { return acc; }, [&]() { return al_cons(al_cons(b, xa_air_opt_cfold_term(term, al_put(AlMap{}, xa_air_v_op_arg1(c_op), cv))), acc); })
    );
  }
}

/// Copies the block vector, replacing the terminator of each block listed in `fm` (a block-index -> term map).
[[nodiscard]] AlVal xa_air_opt_l_kgf_rebuild(auto blocks, auto b, auto nb, auto fm, auto acc) {
  if (b >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto nt = al_get(fm, b);
    return xa_air_opt_l_kgf_rebuild(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      fm,
      al_cons([&]() -> AlVal {
        if (al_is_null(nt)) {
          return blk;
        } else {
          return xa_air_mk_blk(
            xa_air_blk_id(blk),
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            xa_air_blk_insts(blk),
            nt,
            xa_air_blk_attrs(blk)
          );
        }
      }(), acc)
    );
  }
}

/// Converts a `(block-index . term)` list into a block-index -> term map.
[[nodiscard]] AlVal xa_air_opt_l_kgf_pairs_map(auto fl, auto m) {
  if (al_is_null(fl)) {
    return m;
  } else {
    return xa_air_opt_l_kgf_pairs_map(
      al_tail(fl),
      al_put(m, al_head(al_head(fl)), al_tail(al_head(fl)))
    );
  }
}

/// Folds fast-path guards whose tested tag or header subtag contradicts the operand's kind fact into jumps to the
/// generic path, so statically dead inline fast paths (fixed-offset loads past the known kind's bounds, e.g. `at`
/// on a map or a symbol-key `get` with an f64 key) are pruned before the AIR verifier sees them. Only contradicted
/// guards fold, never a passing one, so every surviving path keeps its dynamic checks. A folding function is cleaned
/// (xa-air-opt-l-cfg-dce) at once, so a guard block left with only its dead test empties into a pass-through the main
/// pipeline threads away; a surviving empty block would reach the backend as an orphan label after its branch
/// threading, which the ACR post-RA CFG check must treat as a possible landing-pad root.
[[nodiscard]] AlVal xa_air_opt_l_kind_guard_fold(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  if (nb <= int64_t{1}) {
    return fn;
  } else {
    const auto fl = xa_air_opt_l_kgf_scan(blocks, int64_t{0}, nb, xa_air_fn_valtbl(fn), nullptr);
    if (al_is_null(fl)) {
      return fn;
    } else {
      return xa_air_opt_l_cfg_dce(
        xa_air_opt_rebuild_fn(
          fn,
          xa_air_opt_l_kgf_rebuild(
            blocks,
            int64_t{0},
            nb,
            xa_air_opt_l_kgf_pairs_map(fl, AlMap{}),
            nullptr
          )
        )
      );
    }
  }
}

/// Public AIR-L Entry Points
/// Main AIR-L pipeline: kind-contradicted guard folding, strength reduction, jump threading, sandbox/pos constant
/// folding, CFG/param simplification, availability GVN, consecutive same-condition diamond fusion, post-GVN CFG
/// merge when edges changed, pruning, DCE, and alloc coalescing, then on `-O2` (`loop-opt`) functions cold-path f64
/// box sinking (xa-air-opt-licm-sink-fn), branchless f64 min/max fusion (xa-air-opt-l-fminmax-fn), natural-loop
/// invariant code motion (xa-air-opt-licm-fn), on `loop-opt` functions the counted-loop pass (xa-air-opt-loop-fn) and
/// straight-line bounds-check window coalescing (xa-air-opt-bw-fn), writable-flag threading between chained in-place
/// FBIP updates (xa-air-opt-pwf-fn) and back-edge identity trampoline collapse (xa-air-opt-lv-id-tramp-fn, final CFG);
/// W13-C first drops stale peer facts (xa-air-wproof-peer-drop) and last revalidates (or demotes) `wproof` sites.
[[nodiscard]] AlVal xa_air_opt_l_fn_pre(auto fn0) {
  const auto wasm_p = xa_air_v_has_attr_p(xa_air_fn_attrs(fn0), "tgt-wasm");
  const auto f0 = xa_air_opt_l_alg_fold_fn(xa_air_opt_l_ifconv_fn(xa_air_opt_l_fminmax_fn(xa_air_opt_l_str_bypass_fn(xa_air_opt_l_unswitch_fn(xa_air_opt_licm_sink_fn(xa_air_opt_l_bswap_fn(xa_air_opt_l_fn_core(xa_air_wproof_peer_drop(fn0)))))))));
  const auto f1 = xa_air_opt_licm_fn(xa_air_opt_licm_vsum_fn(f0));
  const auto caps1 = xa_air_fn_caps(f1);
  const auto f2 = [&]() -> AlVal {
    if ((!(al_eq(f1, f0))) &&
      al_is_int(caps1) &&
      (!((caps1 & int64_t{512}) == int64_t{0})) &&
      (!(al_len(xa_air_fn_blocks(f1)) == al_len(xa_air_fn_blocks(f0))))) {
      return xa_air_opt_l_fn_core(f1);
    } else {
      return f1;
    }
  }();
  const auto f3 = al_if(al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(f2), "opt-size")), [&]() { return xa_air_opt_l_o2_pre(f2); }, [&]() { return xa_air_opt_bw_fn(xa_air_opt_loop_fn(xa_air_opt_l_o2_pre(xa_air_opt_l_unroll_scan_fn(f2)))); });
  return xa_air_opt_l_o2_post_pre(al_if(al_truthy(wasm_p), [&]() { return f3; }, [&]() { return xa_air_opt_l_cse_imm64_fn(xa_air_opt_l_hoist_imm64_fn(f3)); }));
}

[[nodiscard]] AlVal xa_air_opt_l_fn(auto fn0) {
  return xa_air_opt_l_fn_post(xa_air_opt_l_fn_pre(fn0));
}

/// The AIR-L cleanup pipeline of xa-air-opt-l-fn without loop-invariant code motion; exact f64 constant folding and
/// strength reduction (xa-air-opt-kb-f64-fn) and the known-bits pass (xa-air-opt-kb-fn) run first, so strength
/// reduction folds the branches they decide.
[[nodiscard]] AlVal xa_air_opt_l_fn_core(auto fn0) {
  const auto fn = xa_word_l_cse_addc_fn(xa_air_opt_l_dom_prop_fn(xa_air_opt_kd_fn(xa_air_opt_kb_fn(xa_air_opt_kb_f64_fn(xa_air_opt_l_kind_guard_fold(xa_dws_airl_unbox_locals(fn0)))))));
  const auto blocks0 = xa_air_fn_blocks(fn);
  const auto valtbl0 = xa_air_fn_valtbl(fn);
  const auto blkidx0 = xa_air_fn_blkidx(fn);
  const auto nb = al_len(blocks0);
  const auto has_hnd = al_if((nb <= int64_t{1}), [&]() { return nullptr; }, [&]() { return xa_air_opt_has_handler_p(blocks0, int64_t{0}, nb); });
  const auto sr = xa_air_opt_l_sr_with_rpo_opt(blocks0, valtbl0, blkidx0, has_hnd);
  const auto sr_blks = al_nth(int64_t{0}, sr);
  const auto sr_chg = al_nth(int64_t{1}, sr);
  const auto sr_rr = al_nth(int64_t{2}, sr);
  const auto has_hcase = al_nth(int64_t{3}, sr);
  const auto tr = al_if((nb <= int64_t{1}), [&]() { return al_cons(sr_blks, nullptr); }, [&]() { return xa_air_opt_l_jump_thread_core_opt(sr_blks, has_hcase); });
  const auto rr0 = al_if((al_truthy(al_tail(tr)) || al_truthy(has_hcase)), [&]() { return nullptr; }, [&]() { return sr_rr; });
  const auto sp = al_if((nb <= int64_t{1}), [&]() { return al_cons(al_head(tr), nullptr); }, [&]() { return xa_air_opt_l_sb_pos_core(al_head(tr), blkidx0, rr0, has_hnd, has_hcase); });
  const auto sp_blks = al_head(sp);
  const auto sp_nb = al_len(sp_blks);
  const auto sp_grown = (!(sp_nb == nb));
  const auto blkidx1 = al_if(al_truthy(sp_grown), [&]() { return xa_air_opt_l_build_blkidx(sp_blks, int64_t{0}, sp_nb, AlMap{}); }, [&]() { return blkidx0; });
  const auto valtbl1 = [&]() -> AlVal {
    if (al_truthy(sp_grown)) {
      const auto vr1 = xa_air_opt_rebuild_vt_loop(sp_blks, int64_t{0}, sp_nb, AlMap{}, nullptr, int64_t{0});
      if (al_is_null(vr1)) {
        return valtbl0;
      } else {
        return al_nth(int64_t{0}, vr1);
      }
    } else {
      return valtbl0;
    }
  }();
  const auto sp2 = al_if(al_truthy(al_tail(sp)), [&]() { return xa_air_opt_l_sb_pos_core(sp_blks, blkidx1, nullptr, has_hnd, has_hcase); }, [&]() { return al_cons(sp_blks, nullptr); });
  const auto sp_blks2a = al_head(sp2);
  const auto sp2a_nb = al_len(sp_blks2a);
  const auto sp2_grown = (!(sp2a_nb == sp_nb));
  const auto blkidx2a = al_if(al_truthy(sp2_grown), [&]() { return xa_air_opt_l_build_blkidx(sp_blks2a, int64_t{0}, sp2a_nb, AlMap{}); }, [&]() { return blkidx1; });
  const auto sp3 = al_if(al_truthy(sp2_grown), [&]() { return xa_air_opt_l_sb_pos_core(sp_blks2a, blkidx2a, nullptr, has_hnd, has_hcase); }, [&]() { return al_cons(sp_blks2a, nullptr); });
  const auto sp_blks2 = al_head(sp3);
  const auto sp2_nb = al_len(sp_blks2);
  const auto sp3_grown = (!(sp2_nb == sp2a_nb));
  const auto blkidx2 = al_if(al_truthy(sp3_grown), [&]() { return xa_air_opt_l_build_blkidx(sp_blks2, int64_t{0}, sp2_nb, AlMap{}); }, [&]() { return blkidx2a; });
  const auto valtbl2 = [&]() -> AlVal {
    if (al_truthy(sp2_grown) || al_truthy(sp3_grown)) {
      const auto vr2 = xa_air_opt_rebuild_vt_loop(sp_blks2, int64_t{0}, sp2_nb, AlMap{}, nullptr, int64_t{0});
      if (al_is_null(vr2)) {
        return valtbl1;
      } else {
        return al_nth(int64_t{0}, vr2);
      }
    } else {
      return valtbl1;
    }
  }();
  const auto tr0 = al_if((al_truthy(al_tail(sp)) || al_truthy(al_tail(sp2)) || al_truthy(al_tail(sp3))), [&]() { return xa_air_opt_l_jump_thread_core_opt(sp_blks2, has_hcase); }, [&]() { return al_cons(sp_blks2, nullptr); });
  const auto rr1 = al_if((al_truthy(al_tail(sp)) || al_truthy(al_tail(sp2)) || al_truthy(al_tail(sp3))), [&]() { return nullptr; }, [&]() { return rr0; });
  const auto sc0 = [&]() -> AlVal {
    if (sp2_nb <= int64_t{1}) {
      return al_list(
        al_head(tr0),
        blkidx2,
        nullptr,
        al_if((sp2_nb == int64_t{1}), [&]() { return al_cons(al_list(int64_t{0}), al_put(AlMap{}, int64_t{0}, int64_t{0})); }, [&]() { return nullptr; })
      );
    } else {
      return xa_air_opt_l_simp_cfg_core(
        al_head(tr0),
        blocks0,
        blkidx2,
        valtbl2,
        rr1,
        al_or(has_hnd, [&]() -> AlVal { return has_hcase; }),
        has_hcase
      );
    }
  }();
  const auto o2_p = xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "loop-opt");
  const auto sc = [&]() -> AlVal {
    if (al_truthy(o2_p) &&
      al_truthy(al_nth(int64_t{2}, sc0)) &&
      (al_len(al_nth(int64_t{0}, sc0)) > int64_t{1})) {
      return xa_air_opt_l_sc_sr_cascade(
        al_nth(int64_t{0}, sc0),
        al_nth(int64_t{1}, sc0),
        valtbl2,
        al_nth(int64_t{3}, sc0),
        has_hnd,
        has_hcase,
        true,
        int64_t{6}
      );
    } else {
      return sc0;
    }
  }();
  const auto sc_blks = al_nth(int64_t{0}, sc);
  const auto sc_blkidx = al_nth(int64_t{1}, sc);
  const auto sc_chg = al_nth(int64_t{2}, sc);
  const auto sc_rr = al_nth(int64_t{3}, sc);
  const auto valtbl3 = [&]() -> AlVal {
    if (al_eq(sc, sc0)) {
      return valtbl2;
    } else {
      const auto vr3 = xa_air_opt_rebuild_vt_loop(
        sc_blks,
        int64_t{0},
        al_len(sc_blks),
        AlMap{},
        nullptr,
        int64_t{0}
      );
      if (al_is_null(vr3)) {
        return valtbl2;
      } else {
        return al_nth(int64_t{0}, vr3);
      }
    }
  }();
  const auto gv = xa_air_opt_gvn_jt_v(
    sc_blks,
    sc_blkidx,
    sc_rr,
    nullptr,
    valtbl3,
    has_hnd,
    has_hcase,
    o2_p
  );
  const auto tr1 = al_if(al_truthy(al_nth(int64_t{2}, gv)), [&]() { return xa_air_opt_l_jump_thread_core_opt(al_head(gv), has_hcase); }, [&]() { return al_cons(al_head(gv), nullptr); });
  const auto fd = xa_air_opt_l_fuse_diamonds_core(al_head(tr1), sc_blkidx, has_hnd, has_hcase);
  const auto pr = xa_air_opt_prune_unreachable_with_rpo(
    al_head(fd),
    sc_blkidx,
    al_if((al_truthy(al_tail(tr1)) || al_truthy(al_tail(fd))), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{3}, gv); })
  );
  const auto dr0 = xa_air_opt_dce_after_prune(pr, al_or(has_hnd, [&]() -> AlVal { return has_hcase; }));
  const auto tr2 = [&]() -> AlVal {
    if (al_truthy(al_tail(dr0)) &&
      (al_truthy(al_tail(tr)) || al_truthy(al_tail(tr0)) || al_truthy(al_tail(tr1)))) {
      return xa_air_opt_l_jump_thread_core_opt(al_head(dr0), has_hcase);
    } else {
      return al_cons(al_head(dr0), nullptr);
    }
  }();
  const auto pr2 = al_if(al_truthy(al_tail(tr2)), [&]() { return xa_air_opt_prune_unreachable_with_rpo(al_head(tr2), al_nth(int64_t{1}, pr), nullptr); }, [&]() { return al_list(al_head(dr0), al_nth(int64_t{1}, pr), nullptr); });
  const auto dr = al_cons(al_nth(int64_t{0}, pr2), al_or(
    al_tail(dr0),
    [&]() -> AlVal {
      return al_or(al_tail(tr2), [&]() -> AlVal { return al_nth(int64_t{2}, pr2); });
    }
  ));
  const auto pc = [&]() -> AlVal {
    if (al_truthy(o2_p) &&
      al_truthy(al_nth(int64_t{2}, gv)) &&
      al_truthy(al_tail(dr)) &&
      al_truthy(xa_air_opt_l_can_cascade_p(al_head(dr), int64_t{1}, al_len(al_head(dr))))) {
      return xa_air_opt_l_post_dce_cascade(
        al_head(dr),
        al_nth(int64_t{1}, pr2),
        nullptr,
        has_hnd,
        has_hcase,
        int64_t{2}
      );
    } else {
      return al_list(al_head(dr), al_nth(int64_t{1}, pr2), nullptr);
    }
  }();
  const auto cr = xa_air_opt_l_coalesce_blks(
    al_nth(int64_t{0}, pc),
    int64_t{0},
    al_len(al_nth(int64_t{0}, pc)),
    nullptr,
    nullptr
  );
  if (al_truthy(sr_chg) ||
    al_truthy(al_tail(tr)) ||
    al_truthy(al_tail(sp)) ||
    al_truthy(al_tail(tr0)) ||
    al_truthy(sc_chg) ||
    al_truthy(al_nth(int64_t{1}, gv)) ||
    al_truthy(al_tail(tr1)) ||
    al_truthy(al_tail(fd)) ||
    al_truthy(al_nth(int64_t{2}, pr)) ||
    al_truthy(al_tail(dr)) ||
    al_truthy(al_nth(int64_t{2}, pc))) {
    const auto nfn = xa_air_opt_rebuild_fn_bi(fn, al_head(cr), al_nth(int64_t{1}, pc));
    if (al_truthy(o2_p) &&
      (al_truthy(sr_chg) ||
        al_truthy(al_nth(int64_t{2}, gv)) ||
        al_truthy(al_nth(int64_t{2}, pc)))) {
      const auto dfn = xa_air_opt_l_dom_prop_fn(nfn);
      if (al_eq(dfn, nfn)) {
        return nfn;
      } else {
        return xa_air_opt_l_cfg_dce(dfn);
      }
    } else {
      return nfn;
    }
  } else if (al_truthy(al_tail(cr))) {
    return xa_air_mk_fn(
      xa_air_fn_name(fn),
      xa_air_fn_params(fn),
      xa_air_fn_rets(fn),
      xa_air_fn_effects(fn),
      xa_air_fn_caps(fn),
      al_head(cr),
      valtbl0,
      xa_air_fn_valord(fn),
      blkidx0,
      xa_air_fn_attrs(fn)
    );
  } else {
    return fn;
  }
}

/// Applies the per-function AIR-L optimization pipeline across a module's function list.
[[nodiscard]] AlVal xa_air_opt_l_fns_loop(auto fns, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    return xa_air_opt_l_fns_loop(al_tail(fns), al_cons(xa_air_opt_l_fn(al_head(fns)), acc));
  }
}

/// Public AIR-L module optimizer entry point: optimizes all functions and recomputes effect fixpoints.
[[nodiscard]] AlVal xa_air_opt_l_mod(auto lmod) {
  if (!(al_is_pair(lmod) && al_eq(al_head(lmod), al_sym("air-mod")))) {
    return xa_air_err("xa-air-opt-l-mod: expected air-mod record");
  } else {
    const auto fns0 = xa_air_opt_kd_mod_pass(xa_air_mod_funcs(lmod), xa_air_mod_data(lmod));
    const auto fns0b = xa_air_ptw_mod_pass_safe(
      xa_air_opt_l_fns_pre_loop(fns0, nullptr),
      xa_air_mod_data(lmod)
    );
    const auto fns1 = xa_air_ptw_post_fns_data(fns0b, xa_air_mod_data(lmod));
    const auto priv_p = xa_air_v_has_attr_p(xa_air_mod_attrs(lmod), "privileged");
    const auto fns = xa_air_l_fix_effects_opts(fns1, priv_p);
    return xa_air_ok(xa_air_mk_mod(xa_air_mod_name(lmod), xa_air_mod_data(lmod), fns, xa_air_mod_attrs(lmod)));
  }
}

/// Computes constant byte offset `k * sc + disp` when `idx` is a constant i64 and result fits signed 32-bit.
// local
[[nodiscard]] AlVal xa_air_opt_l_idx_const_disp(auto idx_op, auto sc_op, auto disp_op, auto ci64_m) {
  const auto kc = xa_air_opt_l_op_const_i64(idx_op, ci64_m);
  if (al_is_null(kc) || (!(al_eq(xa_air_v_op_tag(sc_op), al_sym("imm-i"))))) {
    return nullptr;
  } else {
    const auto k = al_tail(kc);
    const auto sc = xa_air_v_op_arg1(sc_op);
    const auto d = [&]() -> AlVal {
      if (al_is_null(disp_op)) {
        return int64_t{0};
      } else if (al_eq(xa_air_v_op_tag(disp_op), al_sym("imm-i"))) {
        return xa_air_v_op_arg1(disp_op);
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(d) ||
      (!al_is_int(k)) ||
      (!al_is_int(sc)) ||
      (!al_is_int(d)) ||
      ((d > int64_t{0}) && (k < int64_t{0})) ||
      (k < int64_t{-2147483648}) ||
      (k > int64_t{2147483647}) ||
      (sc < int64_t{1}) ||
      (sc > int64_t{8})) {
      return nullptr;
    } else {
      const auto comb = ((k * sc) + d);
      if ((comb >= int64_t{-2147483648}) && (comb <= int64_t{2147483647})) {
        return al_cons(true, comb);
      } else {
        return nullptr;
      }
    }
  }
}

/// Folds `(l.loadx (type T) base (i k) (i sc) [(i d)])` to `(l.load (type T) base (i k*sc+d))`.
[[nodiscard]] AlVal xa_air_opt_l_fold_loadx_inst(auto dsts, auto args, auto facts, auto isrc, auto attrs, auto ci64_m) {
  const auto n = xa_list_len(args);
  if ((n < int64_t{4}) ||
    (n > int64_t{5}) ||
    (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("imm-type"))))) {
    return nullptr;
  } else {
    const auto c = xa_air_opt_l_idx_const_disp(
      al_nth(int64_t{2}, args),
      al_nth(int64_t{3}, args),
      al_if((n == int64_t{5}), [&]() { return al_nth(int64_t{4}, args); }, [&]() { return nullptr; }),
      ci64_m
    );
    if (al_is_null(c)) {
      return nullptr;
    } else {
      return xa_air_mk_inst(
        dsts,
        "l.load",
        al_list(
          al_nth(int64_t{0}, args),
          al_nth(int64_t{1}, args),
          al_list(al_sym("imm-i"), al_tail(c))
        ),
        facts,
        isrc,
        attrs
      );
    }
  }
}

/// Folds `(l.storex (type T) base (i k) (i sc) [(i d)] val)` to `(l.store (type T) base (i k*sc+d) val)`.
[[nodiscard]] AlVal xa_air_opt_l_fold_storex_inst(auto args, auto facts, auto isrc, auto attrs, auto ci64_m) {
  const auto n = xa_list_len(args);
  if ((n < int64_t{5}) ||
    (n > int64_t{6}) ||
    (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("imm-type"))))) {
    return nullptr;
  } else {
    const auto c = xa_air_opt_l_idx_const_disp(
      al_nth(int64_t{2}, args),
      al_nth(int64_t{3}, args),
      al_if((n == int64_t{6}), [&]() { return al_nth(int64_t{4}, args); }, [&]() { return nullptr; }),
      ci64_m
    );
    const auto val_op = al_if((n == int64_t{6}), [&]() { return al_nth(int64_t{5}, args); }, [&]() { return al_nth(int64_t{4}, args); });
    if (al_is_null(c)) {
      return nullptr;
    } else {
      return xa_air_mk_inst(
        nullptr,
        "l.store",
        al_list(
          al_nth(int64_t{0}, args),
          al_nth(int64_t{1}, args),
          al_list(al_sym("imm-i"), al_tail(c)),
          val_op
        ),
        facts,
        isrc,
        attrs
      );
    }
  }
}

/// Handles void instructions in `xa-air-opt-l-sr-insts`: tracks f64 box stores, folds const-idx `l.storex` -> `l.store`.
[[nodiscard]] AlVal xa_air_opt_l_sr_void_inst(auto insts, auto i, auto n, auto valtbl, auto blocks, auto tag0_m, auto ci64_m, auto cb1_m, auto not_b1_m, auto def_m, auto subst, auto ext, auto tmp_id, auto acc, auto chg, auto iop, auto iargs, auto ifacts, auto isrc, auto iattrs, auto ins, auto sub_chg, auto fit61_m, auto alloc_m, auto fstore_m) {
  const auto opstr = al_if(al_is_str(iop), [&]() { return iop; }, [&]() { return al_str(iop); });
  const auto nalloc = al_if(al_equal(opstr, "h.case"), [&]() { return al_put(al_if(al_is_null(alloc_m), [&]() { return AlMap{}; }, [&]() { return alloc_m; }), "__hcase__", true); }, [&]() { return alloc_m; });
  const auto nfstore = [&]() -> AlVal {
    if (al_equal(opstr, "l.store")) {
      return xa_air_opt_l_update_fstore(iargs, valtbl, nalloc);
    } else if ((!al_is_null(fstore_m)) && al_truthy(xa_air_opt_l_sr_kills_mem_p(ins))) {
      return nullptr;
    } else {
      return fstore_m;
    }
  }();
  const auto next = al_if((al_eq(nfstore, fstore_m) && al_eq(nalloc, alloc_m)), [&]() { return ext; }, [&]() { return al_list(fit61_m, nalloc, nfstore); });
  const auto sxf0 = al_if(al_equal(opstr, "l.storex"), [&]() { return xa_air_opt_l_fold_storex_inst(iargs, ifacts, isrc, iattrs, ci64_m); }, [&]() { return nullptr; });
  const auto sxf = al_if((al_is_null(sxf0) && al_equal(opstr, "l.storex")), [&]() { return xa_word_l_fold_storex_add(iargs, ifacts, isrc, iattrs, def_m); }, [&]() { return sxf0; });
  const auto ins1 = al_if(al_is_null(sxf), [&]() { return ins; }, [&]() { return sxf; });
  const auto schg1 = al_or(sub_chg, [&]() -> AlVal { return (!al_is_null(sxf)); });
  return xa_air_opt_l_sr_insts(
    insts,
    al_fx_add(i, int64_t{1}),
    n,
    valtbl,
    blocks,
    tag0_m,
    ci64_m,
    cb1_m,
    not_b1_m,
    def_m,
    subst,
    next,
    tmp_id,
    xa_air_opt_l_sr_acc(insts, i, ins1, acc, chg, schg1),
    al_or(chg, [&]() -> AlVal { return schg1; })
  );
}

/// Returns the logical complement key for an AIR-L integer comparison predicate key (`l.eq:`..`l.ugt:`), else nil.
// local
[[nodiscard]] AlVal xa_air_opt_gvn_neg_l_key(auto key) {
  const auto n = al_len(key);
  const auto p5 = al_sub(key, int64_t{0}, int64_t{5});
  const auto p6 = al_if((n >= int64_t{6}), [&]() { return al_sub(key, int64_t{0}, int64_t{6}); }, [&]() { return ""; });
  if (al_equal(p5, "l.eq:")) {
    return al_cat("l.ne:", al_sub(key, int64_t{5}, n));
  } else if (al_equal(p5, "l.ne:")) {
    return al_cat("l.eq:", al_sub(key, int64_t{5}, n));
  } else if (al_equal(p5, "l.lt:")) {
    return al_cat("l.ge:", al_sub(key, int64_t{5}, n));
  } else if (al_equal(p5, "l.ge:")) {
    return al_cat("l.lt:", al_sub(key, int64_t{5}, n));
  } else if (al_equal(p5, "l.le:")) {
    return al_cat("l.gt:", al_sub(key, int64_t{5}, n));
  } else if (al_equal(p5, "l.gt:")) {
    return al_cat("l.le:", al_sub(key, int64_t{5}, n));
  } else if (al_equal(p6, "l.ult:")) {
    return al_cat("l.uge:", al_sub(key, int64_t{6}, n));
  } else if (al_equal(p6, "l.uge:")) {
    return al_cat("l.ult:", al_sub(key, int64_t{6}, n));
  } else if (al_equal(p6, "l.ule:")) {
    return al_cat("l.ugt:", al_sub(key, int64_t{6}, n));
  } else if (al_equal(p6, "l.ugt:")) {
    return al_cat("l.ule:", al_sub(key, int64_t{6}, n));
  } else {
    return nullptr;
  }
}

