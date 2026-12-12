// [Alien pure view (cpp) | 91 fns, 0 structs | 43 effectful]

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
template <typename C, typename I, typename D> inline auto al_vec_get_or(const C& c, const I& idx, const D& d) {
  using DC = std::decay_t<C>;
  if constexpr (requires { c.size(); c[std::size_t{0}]; } && !std::is_same_v<DC, std::string>) {
    using E = typename DC::value_type;
    const int64_t n = static_cast<int64_t>(c.size()), raw = al_int(idx), k = raw < 0 ? raw + n : raw;
    return (k >= 0 && k < n) ? c[static_cast<std::size_t>(k)] : static_cast<E>(d);
  } else { (void)c; (void)idx; return AlVal(d); }
}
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
[[noreturn]] inline AlVal al_return_val(AlVal v) { throw v; }
inline AlVal al_quasiquote(AlVal x) { return x; }
inline AlVal al_unquote(AlVal x) { return x; }
inline AlVal al_unquote_splice(AlVal x) { return x; }
inline AlVal al_values() { return {}; }
template <typename First, typename... Rest> inline std::decay_t<First> al_values(First&& first, Rest&&...) { return std::forward<First>(first); }
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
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
inline int64_t al_sys_time_ns() { return 0; }

// Alien `int` is an exact integer; this C++20 view spells it as 64-bit AlInt: int arithmetic is checked and
// throws std::overflow_error past the int64_t range, as does evaluating an integer literal beyond it.
using AlInt = int64_t;

[[nodiscard]] AlVal xae_xat_audit_program(auto forms, auto smap);
[[nodiscard]] AlVal xae_ffi_param_types(auto ps, auto acc);
[[nodiscard]] std::tuple<AlVal, AlVal> xae_eval_and_d(auto args, auto lenv, auto genv, int64_t d);
[[nodiscard]] std::tuple<AlVal, AlVal> xae_eval_or_d(auto args, auto lenv, auto genv, int64_t d);
[[nodiscard]] std::tuple<AlVal, AlVal> xae_eval_cond_clauses_d(auto cls, auto lenv, auto genv, int64_t d);
[[nodiscard]] std::tuple<AlVal, AlVal> xae_eval_case_clauses_d(auto key, auto cls, auto lenv, auto genv, int64_t d);
[[nodiscard]] std::tuple<AlVal, AlVal> xae_eval_qq(auto form, auto depth, auto lenv, auto genv);
[[nodiscard]] AlVal xae_proper_list_p(auto xs);
[[nodiscard]] AlVal xae_thread_validate_steps(auto steps);
[[nodiscard]] AlVal xae_eval_thread_steps_d(auto steps, auto val, auto lenv, auto genv, int64_t d);
[[nodiscard]] std::tuple<AlVal, AlVal> xae_eval_raw_d(auto expr, auto lenv, auto genv, int64_t d);
[[nodiscard]] AlVal xae_eval_raw(auto expr, auto lenv, auto genv);
[[nodiscard]] AlVal xae_eval_nontop_decl_d(auto hd, auto args, auto lenv, auto genv, int64_t d);
[[nodiscard]] AlVal xae_eval(auto expr, auto genv);
[[nodiscard]] AlVal xae_rev_append_tail(auto acc, auto tail);
[[nodiscard]] AlVal xae_t18c_erase_forms(auto forms, auto acc);

/// The monomorphization chain cap, shared with xa-tr-depth-cap in src/xa_comp_traits.aln.
[[nodiscard]] AlVal xae_xat_depth_cap() {
  return int64_t{16};
}

/// Adds the still unseen constrained generics one instance calls to the next breadth-first frontier.
[[nodiscard]] std::tuple<AlVal, AlVal> xae_xat_expand_one(auto calls, auto seen, auto smap, auto acc) {
  if (!al_is_pair(calls)) {
    return std::make_tuple(acc, seen);
  } else {
    const auto nm = al_head(calls);
    if (al_has(seen, nm) || al_is_null(al_get(smap, al_sym(al_cat("__xat_gcons:", nm))))) {
      return xae_xat_expand_one(al_tail(calls), seen, smap, acc);
    } else {
      return xae_xat_expand_one(al_tail(calls), al_put(seen, nm, true), smap, al_cons(nm, acc));
    }
  }
}

/// Expands a whole frontier into the instances it newly requires.
[[nodiscard]] std::tuple<AlVal, AlVal> xae_xat_expand(auto frontier, auto seen, auto smap, auto acc) {
  if (!al_is_pair(frontier)) {
    return std::make_tuple(acc, seen);
  } else {
    const auto [a2, s2] = xae_xat_expand_one(
      al_get(smap, al_sym(al_cat("__xat_gcalls:", al_head(frontier)))),
      seen,
      smap,
      acc
    );
    return xae_xat_expand(al_tail(frontier), s2, smap, a2);
  }
}

/// Walks the specialization chain breadth first, failing closed past the depth cap exactly as the compiler's
/// instantiation worklist does (an instance already queued is memoized and never deepens the chain).
[[nodiscard]] AlVal xae_xat_bfs(auto frontier, int64_t d, auto seen, auto smap) {
  if (!al_is_pair(frontier)) {
    return true;
  } else if (d > xae_xat_depth_cap()) {
    return xae_raise(al_cat("Type error: trait specialization depth exceeded while instantiating ", al_head(frontier)));
  } else {
    const auto [nf, ns] = xae_xat_expand(frontier, seen, smap, nullptr);
    return xae_xat_bfs(nf, al_fx_add(d, int64_t{1}), ns, smap);
  }
}

/// Seeds the chain walk with the instances one def requests directly, each at depth 1.
[[nodiscard]] AlVal xae_xat_roots(auto calls, auto seen, auto smap, auto acc) {
  if (!al_is_pair(calls)) {
    return xae_xat_bfs(acc, int64_t{1}, seen, smap);
  } else {
    const auto nm = al_head(calls);
    if (al_has(seen, nm) || al_is_null(al_get(smap, al_sym(al_cat("__xat_gcons:", nm))))) {
      return xae_xat_roots(al_tail(calls), seen, smap, acc);
    } else {
      return xae_xat_roots(al_tail(calls), al_put(seen, nm, true), smap, al_cons(nm, acc));
    }
  }
}

/// Stores one `__xat_` registry entry in the type metadata map.
[[nodiscard]] AlVal xae_xat_put(auto smap, std::string k, auto v) {
  return al_put(smap, al_sym(k), v);
}

/// Recognizes top-level declaration and progn forms that are audited by their own handlers rather than as bare expressions.
[[nodiscard]] bool xae_xat_decl_head_p(auto f) {
  return (al_is_pair(f) &&
    al_is_sym(al_head(f)) &&
    al_truthy([&]() -> AlVal {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      return (al_equal(hn, "defun") ||
        al_equal(hn, "defun-local") ||
        al_equal(hn, "def") ||
        al_equal(hn, "def-") ||
        al_equal(hn, "struct") ||
        al_equal(hn, "defstruct") ||
        al_equal(hn, "data") ||
        al_equal(hn, "type") ||
        al_equal(hn, "trait") ||
        al_equal(hn, "impl") ||
        al_equal(hn, "export") ||
        al_equal(hn, "extern-c") ||
        al_equal(hn, "export-c") ||
        al_equal(hn, "defmacro") ||
        al_equal(hn, "progn") ||
        al_equal(hn, "__xa_mod_priv_meta") ||
        al_equal(hn, "__xa_type_meta"));
    }()));
}

/// Collects optional refinement predicates from a parameter list so load-time trait audits check them too.
[[nodiscard]] AlVal xae_xat_param_preds(auto ps, auto acc) {
  if (!al_is_pair(ps)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(ps);
    return xae_xat_param_preds(
      al_tail(ps),
      al_if((al_is_pair(p) && al_is_pair(al_tail(p)) && al_is_pair(al_tail(al_tail(p)))), [&]() { return al_cons(al_nth(int64_t{2}, p), acc); }, [&]() { return acc; })
    );
  }
}

/// Collects type-parameter names from a raw `(name a (b Trait) !e ...)` def header into a lowercase set.
[[nodiscard]] AlVal xae_xat_hdr_tpset_loop(auto xs, auto acc) {
  if (!al_is_pair(xs)) {
    return acc;
  } else {
    const auto x = al_head(xs);
    return xae_xat_hdr_tpset_loop(
      al_tail(xs),
      [&]() -> AlVal {
        if (al_is_sym(x) && (!al_is_null(x)) && (!al_truthy(xae_sym_bang_p(x)))) {
          return al_put(acc, al_string_downcase(al_str(x)), true);
        } else if (al_is_pair(x) &&
          al_is_sym(al_head(x)) &&
          (!al_is_null(al_head(x))) &&
          (!al_truthy(xae_sym_bang_p(al_head(x))))) {
          return al_put(acc, al_string_downcase(al_str(al_head(x))), true);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Prescans one top-level `def`/`def-`/`defun`/`defun-local` signature into `smap` before evaluation,
/// recording every user-defined function under `__xat_fn:<name>` (and `__xat_noret:<name>` when untyped)
/// so user defs shadowing builtins (including forward defs) never fall back to builtin return types.
[[nodiscard]] AlVal xae_xat_prescan_def(auto f, auto smap) {
  if ((!al_is_pair(al_tail(f))) ||
    (!al_is_pair(al_tail(al_tail(f)))) ||
    (!al_is_pair(al_tail(al_tail(al_tail(f)))))) {
    return smap;
  } else {
    const auto hdr = al_head(al_tail(f));
    const auto fname = [&]() -> AlVal {
      if (al_is_sym(hdr) && (!al_is_null(hdr))) {
        return hdr;
      } else if (al_is_pair(hdr) && al_is_sym(al_head(hdr)) && (!al_is_null(al_head(hdr)))) {
        return al_head(hdr);
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(fname)) {
      return smap;
    } else {
      const auto low = al_string_downcase(al_str(fname));
      const auto tpset = al_if(al_is_pair(hdr), [&]() { return xae_xat_hdr_tpset_loop(al_tail(hdr), AlMap{}); }, [&]() { return xae_implicit_tpset(smap); });
      const auto after = al_tail(al_tail(al_tail(f)));
      const auto has_ret = (al_is_pair(after) &&
        al_is_sym(al_head(after)) &&
        al_equal(al_string_downcase(al_str(al_head(after))), "->") &&
        al_is_pair(al_tail(after)) &&
        al_is_pair(al_tail(al_tail(after))));
      const auto rty = [&]() -> AlVal {
        if (al_truthy(has_ret) &&
          (al_is_sym(al_head(al_tail(after))) ||
            al_truthy(xae_proper_list_p(al_head(al_tail(after)))))) {
          const auto rpair = xae_split_ret_refinement(al_head(al_tail(after)), smap, tpset);
          return xae_xat_decl_tyname(al_head(rpair), tpset, smap);
        } else {
          return "";
        }
      }();
      const auto s0 = xae_xat_put(smap, al_cat("__xat_fn:", low), rty);
      if (al_truthy(has_ret)) {
        return s0;
      } else {
        return xae_xat_put(s0, al_cat("__xat_noret:", low), true);
      }
    }
  }
}

/// Prescans all top-level user definitions (unwrapping `progn` and `__xa_mod_top`) before evaluation,
/// matching the compiler's `xa-tr-collect-sigs` pre-pass.
[[nodiscard]] AlVal xae_xat_prescan_defs(auto forms, auto smap) {
  if (!al_is_pair(forms)) {
    return smap;
  } else {
    const auto f = al_head(forms);
    if (!(al_is_pair(f) && al_is_sym(al_head(f)))) {
      return xae_xat_prescan_defs(al_tail(forms), smap);
    } else {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if (al_equal(hn, "defun") ||
        al_equal(hn, "defun-local") ||
        al_equal(hn, "def") ||
        al_equal(hn, "def-")) {
        return xae_xat_prescan_defs(al_tail(forms), xae_xat_prescan_def(f, smap));
      } else if (al_equal(hn, "extern-c") &&
        al_is_pair(al_tail(f)) &&
        al_is_sym(al_head(al_tail(f))) &&
        (!al_is_null(al_head(al_tail(f))))) {
        return xae_xat_prescan_defs(
          al_tail(forms),
          xae_xat_put(
            smap,
            al_cat("__xat_fn:", al_string_downcase(al_str(al_head(al_tail(f))))),
            ""
          )
        );
      } else if (al_equal(hn, "progn") && al_truthy(xae_proper_list_p(f))) {
        return xae_xat_prescan_defs(al_tail(forms), xae_xat_prescan_defs(al_tail(f), smap));
      } else if (al_equal(hn, "__xa_mod_top") && al_is_pair(al_tail(f)) && al_is_pair(al_tail(al_tail(f)))) {
        return xae_xat_prescan_defs(
          al_tail(forms),
          xae_xat_prescan_defs(al_list(al_nth(int64_t{2}, f)), smap)
        );
      } else {
        return xae_xat_prescan_defs(al_tail(forms), smap);
      }
    }
  }
}

/// Records the metadata both audits read (which defs are untyped, concrete return types, and the constraints,
/// parameters and call edges of each constrained generic) and runs static trait/generic audits over the def just added.
[[nodiscard]] AlVal xae_xat_register_def(AlSym fname, auto cns, auto params, auto tpset, bool has_ret, auto rawret, auto reqs, auto ens, auto decs, auto body, auto genv) {
  const auto low = al_string_downcase(al_str(fname));
  const auto smap = xae_genv_structs(genv);
  const auto gen = (!al_is_null(cns));
  const auto any_gen = (!(al_is_null(al_get(smap, al_sym("__xat_any_gen")))));
  const auto any_tr = (!(al_is_null(al_get(smap, al_sym("__xat_any_trait")))));
  const auto need = al_or(gen, [&]() -> AlVal { return any_gen; });
  const auto rty = al_if(has_ret, [&]() { return xae_xat_decl_tyname(rawret, tpset, smap); }, [&]() { return ""; });
  const auto heads = al_if(al_truthy(need), [&]() { return xae_xat_heads_all(body); }, [&]() { return nullptr; });
  [[maybe_unused]] const auto _au = [&]() -> AlVal {
    if (al_truthy(any_gen) || al_truthy(any_tr)) {
      return xae_xat_audit_def_parts(
        body,
        reqs,
        ens,
        decs,
        xae_xat_shadow_params(params, AlMap{}, tpset, smap),
        rty,
        smap,
        nullptr
      );
    } else {
      return true;
    }
  }();
  [[maybe_unused]] const auto _dc = al_if(al_truthy(need), [&]() { return xae_xat_roots(heads, AlMap{}, smap, nullptr); }, [&]() { return true; });
  const auto s0 = xae_xat_put(smap, al_cat("__xat_fn:", low), rty);
  const auto s1 = al_if(has_ret, [&]() { return al_del(s0, al_sym(al_cat("__xat_noret:", low))); }, [&]() { return xae_xat_put(s0, al_cat("__xat_noret:", low), true); });
  const auto s2 = [&]() -> AlVal {
    if (!al_truthy(gen)) {
      return s1;
    } else {
      return xae_xat_put(
        xae_xat_put(
          xae_xat_put(al_put(s1, al_sym("__xat_any_gen"), true), al_cat("__xat_gcons:", low), cns),
          al_cat("__xat_gparams:", low),
          params
        ),
        al_cat("__xat_gcalls:", low),
        heads
      );
    }
  }();
  if (al_eq(s2, smap)) {
    return genv;
  } else {
    return xae_genv_with_structs(genv, s2);
  }
}

/// Audits one top-level `def`/`defun`/`def-`/`defun-local` form during the post-load whole-program pass.
[[nodiscard]] AlVal xae_xat_audit_top_def(auto f, auto smap) {
  if ((!al_is_pair(al_tail(f))) ||
    (!al_is_pair(al_tail(al_tail(f)))) ||
    (!al_is_pair(al_tail(al_tail(al_tail(f)))))) {
    return true;
  } else {
    const auto args = al_tail(f);
    const auto hinfo = xae_parse_fn_hdr(al_head(args));
    const auto tpset = al_if(al_is_pair(al_head(args)), [&]() { return al_at_c<2>(hinfo); }, [&]() { return xae_implicit_tpset(smap); });
    const auto effset = al_at_c<4>(hinfo);
    const auto params = al_head(al_tail(args));
    const auto after = al_tail(al_tail(args));
    const auto has_ret = (al_is_pair(after) &&
      al_is_sym(al_head(after)) &&
      al_equal(al_string_downcase(al_str(al_head(after))), "->") &&
      al_is_pair(al_tail(after)) &&
      al_is_pair(al_tail(al_tail(after))));
    const auto rpair = al_if(al_truthy(has_ret), [&]() { return xae_split_ret_refinement(al_head(al_tail(after)), smap, tpset); }, [&]() { return al_cons(nullptr, nullptr); });
    const auto rty = al_if(al_truthy(has_ret), [&]() { return xae_xat_decl_tyname(al_head(rpair), tpset, smap); }, [&]() { return ""; });
    const auto rpred = al_tail(rpair);
    const auto after1 = al_if(al_truthy(has_ret), [&]() { return al_tail(al_tail(after)); }, [&]() { return after; });
    const auto rem = xae_split_defun_cap(after1, effset);
    const auto cinfo = xae_split_contracts_loop(rem, nullptr, nullptr, nullptr);
    const auto reqs = al_append(xae_xat_param_preds(params, nullptr), al_at_c<0>(cinfo));
    const auto ens0 = al_at_c<1>(cinfo);
    const auto ens = al_if(al_is_null(rpred), [&]() { return ens0; }, [&]() { return al_cons(rpred, ens0); });
    const auto decs = al_at_c<2>(cinfo);
    const auto body = al_at_c<3>(cinfo);
    const auto sh0 = xae_xat_shadow_params(params, AlMap{}, tpset, smap);
    if (al_is_null(al_vec_get_or(hinfo, int64_t{6}, nullptr))) {
      (void)(xae_tcall_chk_body(body, params, tpset, al_at_c<5>(hinfo), smap));
    } else {
      (void)(true);
    }
    (void)(xae_xat_audit_def_parts(body, reqs, ens, decs, sh0, rty, smap, true));
    if (!(al_is_null(al_get(smap, al_sym("__xat_any_gen"))))) {
      return xae_xat_roots(xae_xat_heads_all(body), AlMap{}, smap, nullptr);
    } else {
      return true;
    }
  }
}

/// Audits the method bodies of one top-level `impl` form during the post-load whole-program pass.
[[nodiscard]] AlVal xae_xat_audit_top_impl(auto dfs, auto smap) {
  if (!al_is_pair(dfs)) {
    return true;
  } else {
    {
      const auto d = al_head(dfs);
      if (al_is_pair(d) && al_truthy(xae_impl_def_head_p(al_head(d)))) {
        (void)(xae_xat_audit_top_def(d, smap));
      } else {
        (void)(true);
      }
    }
    return xae_xat_audit_top_impl(al_tail(dfs), smap);
  }
}

/// Audits one top-level expanded form after all traits, impls, and constrained generics are registered.
[[nodiscard]] AlVal xae_xat_audit_top_form(auto f, auto smap) {
  if (!(al_is_pair(f) && al_is_sym(al_head(f)))) {
    (void)(xae_xat_audit_form(f, AlMap{}, smap, true));
    return true;
  } else {
    const auto hn = al_string_downcase(al_str(al_head(f)));
    if (al_equal(hn, "defun") ||
      al_equal(hn, "defun-local") ||
      al_equal(hn, "def") ||
      al_equal(hn, "def-")) {
      return xae_xat_audit_top_def(f, smap);
    } else if (al_equal(hn, "impl")) {
      return xae_t18b_audit_top_impl(al_tail(f), smap);
    } else if (al_equal(hn, "progn")) {
      return xae_xat_audit_program(al_tail(f), smap);
    } else if (al_equal(hn, "__xa_mod_top")) {
      if (al_is_pair(al_tail(f)) && al_is_pair(al_tail(al_tail(f)))) {
        return xae_xat_audit_top_form(al_nth(int64_t{2}, f), smap);
      } else {
        return true;
      }
    } else if (al_equal(hn, "struct") ||
      al_equal(hn, "defstruct") ||
      al_equal(hn, "data") ||
      al_equal(hn, "type") ||
      al_equal(hn, "trait") ||
      al_equal(hn, "export") ||
      al_equal(hn, "extern-c") ||
      al_equal(hn, "export-c") ||
      al_equal(hn, "defmacro") ||
      al_equal(hn, "__xa_mod_priv_meta") ||
      al_equal(hn, "__xa_type_meta")) {
      return true;
    } else {
      (void)(xae_xat_audit_form(f, AlMap{}, smap, true));
      return true;
    }
  }
}

/// Post-load static trait/generic audit over all top-level forms once every trait, impl, and generic is registered.
[[nodiscard]] AlVal xae_xat_audit_program(auto forms, auto smap) {
  if (!al_is_pair(forms)) {
    return true;
  } else {
    (void)(xae_xat_audit_top_form(al_head(forms), smap));
    return xae_xat_audit_program(al_tail(forms), smap);
  }
}

/// Prepends the constraint check to a constrained generic's body so every call verifies its traits first.
[[nodiscard]] AlVal xae_tcon_wrap_body(auto body, auto tspec) {
  if (al_is_null(tspec)) {
    return body;
  } else {
    return al_cons(al_list(al_sym("__xae_b_tcon_chk"), al_list(al_sym("quote"), tspec)), body);
  }
}

/// Parses recv-match clauses and optional trailing ((:after ms) body...) timeout arm.
[[nodiscard]] AlVal xae_parse_recv_clauses_loop(auto clauses, auto seen_after, auto pcls, auto after_spec) {
  if (al_is_null(clauses)) {
    if (al_is_null(pcls) && al_is_null(seen_after)) {
      return xae_raise("recv-match: expected at least one clause");
    } else {
      return std::vector<AlVal>{al_reverse(pcls), seen_after, after_spec};
    }
  } else {
    const auto cl = al_head(clauses);
    if (!al_is_pair(cl)) {
      return xae_raise("recv-match: invalid clause");
    } else if (al_truthy(seen_after)) {
      return xae_raise("recv-match: :after clause must be last");
    } else {
      const auto c0 = al_head(cl);
      if (al_is_sym(c0) && al_equal(al_string_downcase(al_str(c0)), ":after")) {
        return xae_raise("recv-match: :after clause must be ((:after timeout-ms) body...)");
      } else if (al_is_pair(c0) &&
        al_is_sym(al_head(c0)) &&
        al_equal(al_string_downcase(al_str(al_head(c0))), ":after")) {
        if ((!al_is_pair(al_tail(c0))) || (!al_is_null(al_tail(al_tail(c0))))) {
          return xae_raise("recv-match: :after expects 1 timeout expression");
        } else {
          return xae_parse_recv_clauses_loop(
            al_tail(clauses),
            true,
            pcls,
            al_cons(al_head(al_tail(c0)), al_tail(cl))
          );
        }
      } else {
        const auto sc = xae_split_match_clause(cl);
        return xae_parse_recv_clauses_loop(al_tail(clauses), nullptr, al_cons(sc, pcls), after_spec);
      }
    }
  }
}

/// Detects whether any recv-match arm mentions an ADT variant to apply ADT pattern rules.
[[nodiscard]] AlVal xae_recv_match_adt_p(auto pcls, auto smap) {
  if (al_is_null(pcls)) {
    return nullptr;
  } else {
    const auto pat = al_at_c<0>(al_head(pcls));
    if (al_truthy(xae_is_adt_match_p(al_list(al_list(pat)), smap))) {
      return true;
    } else {
      return xae_recv_match_adt_p(al_tail(pcls), smap);
    }
  }
}

/// Checks all parsed recv-match clauses up front for duplicate pattern binders and asymmetric or-patterns.
[[nodiscard]] AlVal xae_recv_check_pcls(auto pcls, auto genv, auto is_adt) {
  if (al_is_null(pcls)) {
    return true;
  } else {
    const auto npat = xae_norm_top_pat(al_at_c<0>(al_head(pcls)), is_adt);
    (void)(xae_pat_check_dups(npat, genv, AlMap{}));
    (void)(xae_pat_check_ors(npat, genv));
    return xae_recv_check_pcls(al_tail(pcls), genv, is_adt);
  }
}

/// Walks the post-guard stash `cur` against the pre-guard FIFO envelopes `sf` (which end at the peeked envelope
/// `menv`) by envelope identity, returning `(sk-rev tail stolen)`: survivors of the skipped prefix stay tested.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xae_recv_reconcile_prefix(auto sf, auto cur, auto menv, auto nsk) {
  if (al_is_pair(cur) && (!(al_eq(al_head(sf), menv)))) {
    if (al_eq(al_head(cur), al_head(sf))) {
      return xae_recv_reconcile_prefix(al_tail(sf), al_tail(cur), menv, al_cons(al_head(cur), nsk));
    } else {
      return xae_recv_reconcile_prefix(al_tail(sf), cur, menv, nsk);
    }
  } else if (al_is_pair(cur) && al_eq(al_head(cur), menv)) {
    return std::make_tuple(nsk, al_tail(cur), nullptr);
  } else {
    return std::make_tuple(nsk, cur, true);
  }
}

/// Reconciles the post-guard host stash against the installed `saved` envelope list (O(1) when untouched), so
/// duplicate `eq`/`equal` messages are never confused across nested receives, rebuilds or unwinds.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xae_recv_reconcile(auto post, auto saved, auto menv, auto sk_rev, auto q) {
  if (al_eq(post, saved)) {
    return std::make_tuple(sk_rev, q, nullptr);
  } else {
    return xae_recv_reconcile_prefix(saved, post, menv, nullptr);
  }
}

/// Tries recv-match arms and their :when guards against one message (envelope `menv`) using unboxed depth `d`,
/// preserving the host TLS[65480] FIFO envelope stash across guard unwinds and threading genv updates.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal, AlVal> xae_recv_match_first_arm_d(auto pcls, auto msg, auto menv, auto lenv, auto genv, auto is_adt, auto sk_rev, auto q, auto q0ok, int64_t d) {
  if (al_is_null(pcls)) {
    return std::make_tuple(nullptr, genv, sk_rev, q, nullptr, q0ok);
  } else {
    const auto sc = al_head(pcls);
    const auto pat = al_at_c<0>(sc);
    const auto hasg = al_at_c<1>(sc);
    const auto guard = al_at_c<2>(sc);
    const auto body = al_at_c<3>(sc);
    const auto res = xae_match_pat(xae_norm_top_pat(pat, is_adt), msg, lenv, genv);
    if (al_is_null(res)) {
      return xae_recv_match_first_arm_d(
        al_tail(pcls),
        msg,
        menv,
        lenv,
        genv,
        is_adt,
        sk_rev,
        q,
        q0ok,
        d
      );
    } else {
      const auto [alenv, ng0] = xae_t18_finish_arm_d(al_tail(res), lenv, genv, d);
      const auto mg = al_if(((xae_genv_hot_redef(ng0) == int64_t{0}) && al_truthy(xae_lenv_has_hot_bi_p(alenv, lenv))), [&]() { return al_put(ng0, int64_t{16}, int64_t{1}); }, [&]() { return ng0; });
      if (!al_truthy(hasg)) {
        return std::make_tuple(al_cons(alenv, body), mg, sk_rev, q, nullptr, q0ok);
      } else {
        const auto saved = xae_rev_append(sk_rev, al_cons(menv, q));
        (void)(_x_xa_recv_stash_put(saved));
        const auto [gv, ng] = xae_eval_nt_d(guard, alenv, mg, d);
        const auto post = _x_xa_recv_stash_take();
        const auto nq0ok = al_if(al_eq(post, saved), [&]() { return q0ok; }, [&]() { return nullptr; });
        const auto [nsk, nq, stolen] = xae_recv_reconcile(post, saved, menv, sk_rev, q);
        if (al_truthy(gv)) {
          return std::make_tuple(al_cons(alenv, body), ng, nsk, nq, stolen, nq0ok);
        } else if (al_truthy(stolen)) {
          return std::make_tuple(nullptr, ng, nsk, nq, true, nq0ok);
        } else {
          return xae_recv_match_first_arm_d(
            al_tail(pcls),
            msg,
            menv,
            lenv,
            ng,
            is_adt,
            nsk,
            nq,
            nq0ok,
            d
          );
        }
      }
    }
  }
}

/// Scans host TLS[65480] stashed envelopes, then newly arriving mailbox messages (enveloped on arrival), with depth
/// `d`, reusing the untouched incoming stash list on MPSC matches and keeping FIFO order across guard unwinds.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_recv_match_loop_d(auto pcls, auto is_adt, auto deadline, auto q, auto sk_rev, auto q0st, auto has_after, auto abody, auto lenv, auto genv, int64_t d) {
  const auto q0 = al_head(q0st);
  const auto q0ok = al_tail(q0st);
  if (al_is_pair(q)) {
    const auto menv = al_head(q);
    const auto msg = al_head(menv);
    const auto nq = al_tail(q);
    const auto [hit, ng, nsk, nq2, stolen, nq0ok] = xae_recv_match_first_arm_d(pcls, msg, menv, lenv, genv, is_adt, sk_rev, nq, q0ok, d);
    if (al_truthy(hit)) {
      (void)(_x_xa_recv_stash_put(xae_rev_append(nsk, nq2)));
      if (al_is_null(al_tail(hit))) {
        return std::make_tuple(nullptr, ng);
      } else {
        return xae_eval_seq_d(al_tail(hit), al_head(hit), ng, d);
      }
    } else {
      const auto nq0st = al_if(al_eq(nq0ok, q0ok), [&]() { return q0st; }, [&]() { return al_cons(q0, nq0ok); });
      return xae_recv_match_loop_d(
        pcls,
        is_adt,
        deadline,
        nq2,
        al_if(al_truthy(stolen), [&]() { return nsk; }, [&]() { return al_cons(menv, nsk); }),
        nq0st,
        has_after,
        abody,
        lenv,
        ng,
        d
      );
    }
  } else {
    const auto [got, ng1] = xae_recv_mbox_until(deadline, genv);
    if (al_is_null(got)) {
      (void)(_x_xa_recv_stash_put(
        [&]() -> AlVal {
          if (al_truthy(q0ok)) {
            return q0;
          } else if (al_is_null(sk_rev)) {
            return nullptr;
          } else {
            return al_reverse(sk_rev);
          }
        }()
      ));
      if (al_is_null(abody)) {
        return std::make_tuple(nullptr, ng1);
      } else {
        return xae_eval_seq_d(abody, lenv, ng1, d);
      }
    } else {
      const auto msg = al_tail(got);
      const auto menv = al_cons(msg, nullptr);
      const auto [hit, ng2, nsk, nq2, stolen, nq0ok] = xae_recv_match_first_arm_d(pcls, msg, menv, lenv, ng1, is_adt, sk_rev, nullptr, q0ok, d);
      if (al_truthy(hit)) {
        (void)(_x_xa_recv_stash_put(al_if(al_truthy(nq0ok), [&]() { return q0; }, [&]() { return xae_rev_append(nsk, nq2); })));
        if (al_is_null(al_tail(hit))) {
          return std::make_tuple(nullptr, ng2);
        } else {
          return xae_eval_seq_d(al_tail(hit), al_head(hit), ng2, d);
        }
      } else {
        const auto nq0st = al_if(al_is_null(q0ok), [&]() { return q0st; }, [&]() { return al_cons(q0, nullptr); });
        return xae_recv_match_loop_d(
          pcls,
          is_adt,
          deadline,
          nq2,
          al_if(al_truthy(stolen), [&]() { return nsk; }, [&]() { return al_cons(menv, nsk); }),
          nq0st,
          has_after,
          abody,
          lenv,
          ng2,
          d
        );
      }
    }
  }
}

/// Evaluates selective actor receive (recv-match ...) with explicit depth `d`, host TLS[65480] stash
/// preservation across unwinds, fixnum :after timeout parity, and TCO for arm bodies.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_eval_recv_match_d(auto clauses, auto lenv, auto genv, int64_t d) {
  const auto parsed = xae_parse_recv_clauses_loop(clauses, nullptr, nullptr, nullptr);
  const auto pcls = al_at_c<0>(parsed);
  const auto has_after = al_at_c<1>(parsed);
  const auto aspec = al_at_c<2>(parsed);
  const auto is_adt = xae_recv_match_adt_p(pcls, xae_genv_structs(genv));
  (void)(xae_recv_check_pcls(pcls, genv, is_adt));
  const auto [ams, ng1] = [&]() -> std::tuple<AlVal, AlVal> {
    if (al_truthy(has_after)) {
      const auto [av, ng0] = xae_eval_nt_d(al_head(aspec), lenv, genv, d);
      const auto iv = xae_expect_int(av, "recv-match :after");
      if (al_truthy(xae_fix61p(iv))) {
        return std::make_tuple(iv, ng0);
      } else {
        return xae_raise("Expected integer");
      }
    } else {
      return std::make_tuple(int64_t{-1}, genv);
    }
  }();
  const auto deadline = [&]() -> AlVal {
    if (!al_truthy(has_after)) {
      return int64_t{-1};
    } else if (ams <= int64_t{0}) {
      return int64_t{0};
    } else {
      const auto cms = al_if((ams > int64_t{1000000000}), [&]() { return int64_t{1000000000}; }, [&]() { return ams; });
      return (al_sys_time_ns() + (cms * int64_t{1000000}));
    }
  }();
  const auto abody = al_if(al_truthy(has_after), [&]() { return al_tail(aspec); }, [&]() { return nullptr; });
  const auto q = _x_xa_recv_stash_take();
  return xae_recv_match_loop_d(
    pcls,
    is_adt,
    deadline,
    q,
    nullptr,
    al_cons(q, true),
    has_after,
    abody,
    lenv,
    ng1,
    d
  );
}

/// Recognizes unshadowable control/effectful builtins that module macro templates shield via __xa_b_* aliases.
[[nodiscard]] bool xae_mtp_shielded_bi_p(std::string nm) {
  return ((al_string_find(nm, "|", int64_t{0}) < int64_t{0}) &&
    (al_string_find("|error|xa-try|read-file|mmap-file|write-file|append-file|bytes-write-file|sys-exec|proc-spawn|proc-write|proc-read-line|proc-wait|print|print-err|write-stdout|read-line|cli-args|sys-argv|sys-time-ns|sys-wall-seconds|sys-stat|sys-readdir|sys-lstat|sys-readlink|sys-getcwd|sys-mkdir|sys-rename|sys-unlink|make-pid|node-listen|node-connect|unix-listen|unix-accept|unix-connect|unix-read-line|unix-read-line-bounded|unix-write|unix-write-bounded|unix-close|spawn|self|send|recv|recv-timeout|monitor|pmap|xa-write-elf-raw|xa-jit-call|xa-jit-sandbox|xa-jit-sandbox-stats|xa-jit-sandbox-isolated|", al_cat("|", al_cat(nm, "|")), int64_t{0}) >= int64_t{0}));
}

/// Extracts the canonical builtin name from a shielded __xa_b_* alias string, or nil when not a shielded alias.
[[nodiscard]] AlVal xae_shielded_bi_alias_name(std::string s) {
  if ((al_len(s) > int64_t{7}) &&
    (al_at_c<0>(s) == int64_t{95}) &&
    (al_at_c<1>(s) == int64_t{95})) {
    const auto low = al_string_downcase(s);
    if (al_equal(al_sub(low, int64_t{0}, int64_t{7}), "__xa_b_")) {
      const auto bn = al_sub(low, int64_t{7}, al_len(low));
      if (xae_mtp_shielded_bi_p(bn)) {
        return bn;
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

/// Standard symbol-head function call path (used when a hot builtin is shadowed, redefined, or called with non-fast arity).
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_eval_call_slow(auto hd, auto args, auto lenv, auto genv, int64_t d) {
  const auto s = al_str(hd);
  const auto bn = [&]() -> AlVal {
    if ((al_len(s) > int64_t{7}) &&
      (al_at_c<0>(s) == int64_t{95}) &&
      (al_at_c<1>(s) == int64_t{95})) {
      return xae_shielded_bi_alias_name(s);
    } else {
      return nullptr;
    }
  }();
  if (al_truthy(bn)) {
    if ((!(al_equal(bn, "error"))) && al_truthy(xae_genv_pure_p(genv))) {
      return xae_raise(al_cat("Undefined variable: ", s));
    } else {
      const auto [arg_vals, ng1] = xae_eval_args_d(args, lenv, genv, d);
      return xae_dispatch_builtin_d(al_sym(bn), arg_vals, ng1, d);
    }
  } else {
    return xae_call_fn_direct_d(xae_env_lookup(hd, lenv, genv), args, lenv, genv, d);
  }
}

/// Inline check that no hot builtin has been globally redefined or lexically shadowed (slot 16 == 0).
// macro
[[nodiscard]] AlVal xae_hot_unshadowed_p(auto genv) {
  return al_quasiquote(sexp(al_sym("fx="), sexp(al_sym("at"), al_unquote(genv), int64_t{16}), int64_t{0}));
}

/// Evaluates a single hot operand once, using the caller's binder only inside the fast expression.
// macro
[[nodiscard]] AlVal xae_hot_unary(auto ctx, auto arg, auto expr) {
  const auto args = al_nth(int64_t{1}, ctx);
  const auto lenv = al_nth(int64_t{2}, ctx);
  const auto genv = al_nth(int64_t{3}, ctx);
  const auto depth = al_nth(int64_t{4}, ctx);
  return al_quasiquote(sexp(
    al_sym("if"),
    sexp(
      al_sym("and"),
      sexp(al_sym("pairp"), al_unquote(args)),
      sexp(al_sym("null"), sexp(al_sym("cdr"), al_unquote(args))),
      sexp(al_sym("fx="), sexp(al_sym("at"), al_unquote(genv), int64_t{16}), int64_t{0})
    ),
    sexp(
      al_sym("bind"),
      sexp(al_unquote(arg), al_sym("ng#")),
      sexp(
        al_sym("xae-eval-nt-d"),
        sexp(al_sym("car"), al_unquote(args)),
        al_unquote(lenv),
        al_unquote(genv),
        al_unquote(depth)
      ),
      sexp(al_sym("values"), al_unquote(expr), al_sym("ng#"))
    ),
    sexp(al_sym("xae-eval-call-slow"), al_unquote_splice(ctx))
  ));
}

/// Binds two operands after shape validation, preserving operand order and the resulting environment.
// macro
[[nodiscard]] AlVal xae_bind_evaluated_pair(auto ctx, auto names, auto body) {
  const auto args = al_nth(int64_t{1}, ctx);
  const auto lenv = al_nth(int64_t{2}, ctx);
  const auto genv = al_nth(int64_t{3}, ctx);
  const auto depth = al_nth(int64_t{4}, ctx);
  return al_quasiquote(sexp(
    al_sym("bind"),
    sexp(al_unquote(al_head(names)), al_sym("ng#")),
    sexp(
      al_sym("xae-eval-nt-d"),
      sexp(al_sym("car"), al_unquote(args)),
      al_unquote(lenv),
      al_unquote(genv),
      al_unquote(depth)
    ),
    sexp(
      al_sym("bind"),
      sexp(al_unquote(al_head(al_tail(names))), al_unquote(al_nth(int64_t{2}, names))),
      sexp(
        al_sym("xae-eval-nt-d"),
        sexp(al_sym("cadr"), al_unquote(args)),
        al_unquote(lenv),
        al_sym("ng#"),
        al_unquote(depth)
      ),
      al_unquote(body)
    )
  ));
}

/// Chooses direct evaluation only for an unshadowed builtin with exactly two operands.
// macro
[[nodiscard]] AlVal xae_hot_binary(auto ctx, auto names, auto body) {
  const auto args = al_nth(int64_t{1}, ctx);
  const auto genv = al_nth(int64_t{3}, ctx);
  return al_quasiquote(sexp(
    al_sym("if"),
    sexp(
      al_sym("and"),
      sexp(al_sym("pairp"), al_unquote(args)),
      sexp(al_sym("pairp"), sexp(al_sym("cdr"), al_unquote(args))),
      sexp(al_sym("null"), sexp(al_sym("cddr"), al_unquote(args))),
      sexp(al_sym("fx="), sexp(al_sym("at"), al_unquote(genv), int64_t{16}), int64_t{0})
    ),
    sexp(
      al_sym("xae-bind-evaluated-pair"),
      al_unquote(ctx),
      al_unquote(names),
      al_unquote(body)
    ),
    sexp(al_sym("xae-eval-call-slow"), al_unquote_splice(ctx))
  ));
}

/// Keeps native numeric fast paths specialized and falls back to the original handler for type errors.
// macro
[[nodiscard]] AlVal xae_hot_binop(auto ctx, auto op, auto kind, auto fallback) {
  const auto a = al_quasiquote(al_sym("lhs#"));
  const auto b = al_quasiquote(al_sym("rhs#"));
  const auto g = al_quasiquote(al_sym("ng#"));
  const auto guard = [&]() -> AlVal {
    const auto xar_case_k = kind;
    if (al_equal(xar_case_k, al_sym("int"))) {
      return al_quasiquote(sexp(
        al_sym("and"),
        sexp(al_sym("numberp"), al_unquote(a)),
        sexp(al_sym("numberp"), al_unquote(b))
      ));
    } else if (al_equal(xar_case_k, al_sym("float"))) {
      return al_quasiquote(sexp(
        al_sym("and"),
        sexp(al_sym("f64p"), al_unquote(a)),
        sexp(al_sym("f64p"), al_unquote(b))
      ));
    } else if (al_equal(xar_case_k, al_sym("fix"))) {
      return al_quasiquote(sexp(
        al_sym("and"),
        sexp(al_sym("fixnump"), al_unquote(a)),
        sexp(al_sym("fixnump"), al_unquote(b))
      ));
    } else {
      throw std::runtime_error(al_str("xae-hot-binop: unknown operand kind"));
    }
  }();
  return al_quasiquote(sexp(
    al_sym("xae-hot-binary"),
    al_unquote(ctx),
    sexp(al_unquote(a), al_unquote(b), al_unquote(g)),
    sexp(
      al_sym("if"),
      al_unquote(guard),
      sexp(
        al_sym("values"),
        sexp(al_unquote(op), al_unquote(a), al_unquote(b)),
        al_unquote(g)
      ),
      sexp(
        al_sym("values"),
        sexp(
          al_unquote(fallback),
          sexp(al_sym("list"), al_unquote(a), al_unquote(b)),
          al_unquote(g)
        ),
        al_unquote(g)
      )
    )
  ));
}

/// Recognizes an explicit return annotation without consuming or normalizing its syntax.
// local
[[nodiscard]] bool xae_return_arrow_p(auto forms) {
  return (al_is_pair(forms) &&
    al_is_sym(al_head(forms)) &&
    al_equal(al_string_downcase(al_str(al_head(forms))), "->"));
}

/// Reads the type after an arrow while preserving the caller's missing-body diagnostic.
// local
[[nodiscard]] AlVal xae_return_type_with_body(auto forms, std::string who) {
  if (al_is_pair(al_tail(forms)) && al_is_pair(al_tail(al_tail(forms)))) {
    return al_head(al_tail(forms));
  } else {
    return xae_raise(al_cat(who, " -> requires return type and body"));
  }
}

/// Builds a closure from a lambda, validating its parameter and return annotations in the lexical type scope.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xae_eval_lambda_form(auto args, auto lenv, auto genv) {
  if ((!al_is_pair(args)) || (!al_is_pair(al_tail(args)))) {
    return xae_raise("lambda requires params and body");
  } else {
    const auto smap = xae_genv_structs(genv);
    const auto tsent = xae_lenv_find(al_sym("__xa_tscope"), lenv);
    const auto tpset = al_if(al_is_null(tsent), [&]() { return AlMap{}; }, [&]() { return al_head(al_tail(tsent)); });
    const auto effset = al_if(al_is_null(tsent), [&]() { return AlMap{}; }, [&]() { return al_tail(al_tail(tsent)); });
    const auto pinfo = xae_parse_lambda_params_rest(al_head(args), "lambda", smap, tpset, effset);
    const auto params = al_head(pinfo);
    const auto rest_idx = al_tail(pinfo);
    const auto after = al_tail(args);
    const auto has_ret = xae_return_arrow_p(after);
    const auto rawret = al_if(al_truthy(has_ret), [&]() { return xae_return_type_with_body(after, "lambda"); }, [&]() { return nullptr; });
    const auto rr = al_if(al_truthy(has_ret), [&]() { return xae_t12e_split_lam_ret(rawret, smap, tpset); }, [&]() { return al_cons(nullptr, nullptr); });
    [[maybe_unused]] const auto _rchk = al_if(al_truthy(has_ret), [&]() { return xae_validate_ret_type_nobang(al_head(rr), smap, tpset, effset); }, [&]() { return true; });
    [[maybe_unused]] const auto _mvchk = al_if(al_truthy(has_ret), [&]() { return xae_check_ret_values_arity(al_head(rr), smap, tpset); }, [&]() { return true; });
    const auto body0 = al_if(al_truthy(has_ret), [&]() { return al_tail(al_tail(after)); }, [&]() { return after; });
    const auto body = xae_t12e_wrap_lam_body(al_head(args), al_tail(rr), body0, smap, tpset);
    const auto ptypes = xae_opt_pts(xae_params_ptypes(al_head(args), tpset, smap));
    const auto rt = al_if(al_truthy(has_ret), [&]() { return xae_lam_ret_marker(al_head(rr), tpset, smap); }, [&]() { return nullptr; });
    return std::make_tuple(xae_make_lam_clo(params, body, lenv, genv, ptypes, rt, rest_idx), genv);
  }
}

/// Defines a global function with its validated signature, contracts, and trait constraints.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xae_eval_def_form(auto args, auto lenv, auto genv) {
  if ((!al_is_pair(args)) ||
    (!al_is_pair(al_tail(args))) ||
    (!al_is_pair(al_tail(al_tail(args))))) {
    return xae_raise("defun requires name, params, and body");
  } else {
    const auto hinfo = xae_parse_fn_hdr(al_head(args));
    const auto fname = al_at_c<0>(hinfo);
    [[maybe_unused]] const auto _reserved = xae_chk_reserved_name(fname);
    const auto smap = xae_genv_structs(genv);
    [[maybe_unused]] const auto _trm = xae_chk_not_trait_method(fname, smap);
    const auto cns = al_at_c<5>(hinfo);
    const auto wcons = al_vec_get_or(hinfo, int64_t{6}, nullptr);
    [[maybe_unused]] const auto _sh = xae_t18b_chk_hdr_shorthand(al_head(args), al_str(fname), smap);
    [[maybe_unused]] const auto _cns = xae_validate_constraints(cns, al_str(fname), smap);
    [[maybe_unused]] const auto _wcns = xae_t18b_validate_where_cons(
      wcons,
      al_str(fname),
      al_at_c<2>(hinfo),
      al_at_c<4>(hinfo),
      smap
    );
    const auto tpset = al_if(al_is_pair(al_head(args)), [&]() { return al_at_c<2>(hinfo); }, [&]() { return xae_implicit_tpset(smap); });
    const auto effset = al_at_c<4>(hinfo);
    const auto pinfo = xae_parse_params_with_reqs(al_head(al_tail(args)), "defun", smap, tpset, effset);
    const auto params = al_at_c<0>(pinfo);
    const auto preqs = al_at_c<1>(pinfo);
    const auto rest_idx = al_at_c<2>(pinfo);
    const auto after = al_tail(al_tail(args));
    const auto has_ret = xae_return_arrow_p(after);
    const auto rawret = al_if(al_truthy(has_ret), [&]() { return xae_return_type_with_body(after, "defun"); }, [&]() { return nullptr; });
    const auto rpair = al_if(al_truthy(has_ret), [&]() { return xae_split_ret_refinement(rawret, smap, tpset); }, [&]() { return al_cons(nullptr, nullptr); });
    [[maybe_unused]] const auto _retchk = al_if(al_truthy(has_ret), [&]() { return xae_validate_and_expand_ret_type(al_head(rpair), smap, tpset, effset); }, [&]() { return true; });
    const auto rpred = al_tail(rpair);
    const auto after1 = al_if(al_truthy(has_ret), [&]() { return al_tail(al_tail(after)); }, [&]() { return after; });
    const auto rem = xae_split_defun_cap(after1, effset);
    const auto cinfo = xae_split_contracts_loop(rem, nullptr, nullptr, nullptr);
    const auto reqs = al_append(preqs, al_at_c<0>(cinfo));
    const auto ens0 = al_at_c<1>(cinfo);
    const auto ens = al_if(al_is_null(rpred), [&]() { return ens0; }, [&]() { return al_cons(rpred, ens0); });
    const auto decs = al_at_c<2>(cinfo);
    const auto body = al_at_c<3>(cinfo);
    [[maybe_unused]] const auto _bchk = xae_validate_exprs_types(body, smap, tpset, effset);
    [[maybe_unused]] const auto _qchk = xae_validate_exprs_types(reqs, smap, tpset, effset);
    [[maybe_unused]] const auto _echk = xae_validate_exprs_types(ens, smap, tpset, effset);
    [[maybe_unused]] const auto _dchk = xae_validate_exprs_types(decs, smap, tpset, effset);
    [[maybe_unused]] const auto _tcall = [&]() -> AlVal {
      if (al_is_null(wcons)) {
        return xae_tcall_chk_body(body, al_head(al_tail(args)), tpset, cns, smap);
      } else {
        return xae_t15_chk_def_hdr_and_body(
          al_str(fname),
          al_at_c<1>(hinfo),
          cns,
          wcons,
          al_head(al_tail(args)),
          has_ret,
          al_head(rpair),
          body,
          smap
        );
      }
    }();
    const auto cbody = xae_tcon_wrap_body(body, xae_tcon_spec(cns, al_head(al_tail(args)), nullptr));
    const auto clenv = al_if(((!(al_len(tpset) == int64_t{0})) || (!(al_len(effset) == int64_t{0}))), [&]() { return al_cons(al_cons(al_sym("__xa_tscope"), al_cons(tpset, effset)), lenv); }, [&]() { return lenv; });
    const auto ptypes = xae_opt_pts(xae_params_ptypes(al_head(al_tail(args)), tpset, smap));
    const auto rt = al_if(al_truthy(has_ret), [&]() { return xae_ret_marker(al_head(rpair), tpset, smap); }, [&]() { return nullptr; });
    [[maybe_unused]] const auto _vlinchk = xae_t21_chk_sig_anchors(ptypes, rt);
    const auto clo = xae_make_clo_trc(
      params,
      cbody,
      clenv,
      genv,
      al_str(fname),
      reqs,
      ens,
      decs,
      ptypes,
      rt,
      rest_idx,
      xae_caps_of_def(
        after1,
        effset,
        al_at_c<3>(hinfo),
        al_or(has_ret, [&]() -> AlVal { return xae_caps_typed_params_p(al_head(al_tail(args))); }),
        al_head(al_tail(args)),
        wcons
      )
    );
    const auto ng0 = xae_env_define_global(fname, clo, genv);
    const auto ng = xae_xat_register_def(
      fname,
      cns,
      al_head(al_tail(args)),
      tpset,
      al_truthy(has_ret),
      al_head(rpair),
      reqs,
      ens,
      decs,
      body,
      ng0
    );
    return std::make_tuple(fname, ng);
  }
}

/// Recognizes a plain untyped let binding with exactly one initializer.
// macro
[[nodiscard]] AlVal xae_simple_let_binding_p(auto binding) {
  return al_quasiquote(sexp(
    al_sym("let"),
    sexp(sexp(al_sym("b#"), al_unquote(binding))),
    sexp(
      al_sym("and"),
      sexp(al_sym("pairp"), al_sym("b#")),
      sexp(al_sym("symbolp"), sexp(al_sym("car"), al_sym("b#"))),
      sexp(al_sym("pairp"), sexp(al_sym("cdr"), al_sym("b#"))),
      sexp(al_sym("null"), sexp(al_sym("cddr"), al_sym("b#")))
    )
  ));
}

/// Read a string byte directly when eligible; otherwise keep the builtin diagnostics.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_eval_hot_byte_d(auto hd, auto args, auto lenv, auto genv, int64_t d) {
  return xae_hot_binary(
    hd(args, lenv, genv, d),
    a(b, ng),
    al_if((al_is_str(a) && al_is_int(b) && (b >= int64_t{0}) && (b < al_len(a))), [&]() { return al_values(al_at(a, b), ng); }, [&]() { return al_values(xae_b_byte(al_list(a, b), ng), ng); })
  );
}

/// Evaluate only the selected if branch, preserving its tail position.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_eval_if_d(auto args, auto lenv, auto genv, int64_t d) {
  if ((!al_is_pair(args)) ||
    (!al_is_pair(al_tail(args))) ||
    (al_is_pair(al_tail(al_tail(args))) && (!al_is_null(al_tail(al_tail(al_tail(args))))))) {
    return xae_raise("Malformed if");
  } else {
    const auto [cv, ng1] = xae_eval_nt_d(al_head(args), lenv, genv, d);
    if (al_truthy(cv)) {
      return xae_eval_raw_d(al_head(al_tail(args)), lenv, ng1, d);
    } else {
      const auto rest2 = al_tail(al_tail(args));
      if (al_is_pair(rest2)) {
        return xae_eval_raw_d(al_head(rest2), lenv, ng1, d);
      } else {
        return std::make_tuple(nullptr, ng1);
      }
    }
  }
}

/// Fast-path unshadowed two- and three-argument addition in evaluation order.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_eval_hot_add_d(auto hd, auto args, auto lenv, auto genv, int64_t d) {
  if (al_is_pair(args) && al_is_pair(al_tail(args)) && al_truthy(xae_hot_unshadowed_p(genv))) {
    const auto r2 = al_tail(al_tail(args));
    if (al_is_null(r2)) {
      return xae_bind_evaluated_pair(
        hd(args, lenv, genv, d),
        a(b, ng),
        al_if((al_is_int(a) && al_is_int(b)), [&]() { return al_values((a + b), ng); }, [&]() { return al_values(xae_b_add(al_list(a, b), ng), ng); })
      );
    } else if (al_is_pair(r2) && al_is_null(al_tail(r2))) {
      return xae_bind_evaluated_pair(
        hd(args, lenv, genv, d),
        a(b, ng),
        [&]() -> AlVal {
          const auto [c, ng3] = xae_eval_nt_d(al_head(r2), lenv, ng, d);
          if (al_is_int(a) && al_is_int(b) && al_is_int(c)) {
            return al_values(((a + b) + c), ng3);
          } else {
            return al_values(xae_b_add(al_list(a, b, c), ng3), ng3);
          }
        }()
      );
    } else {
      return xae_eval_call_slow(hd, args, lenv, genv, d);
    }
  } else {
    return xae_eval_call_slow(hd, args, lenv, genv, d);
  }
}

/// Fast-path numeric modulo without bypassing type or zero-divisor errors.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_eval_hot_mod_d(auto hd, auto args, auto lenv, auto genv, int64_t d) {
  return xae_hot_binary(
    hd(args, lenv, genv, d),
    a(b, ng),
    al_if((al_is_int(a) && al_is_int(b) && (!(b == int64_t{0}))), [&]() { return al_values(al_mod(a, b), ng); }, [&]() { return al_values(xae_b_mod(al_list(a, b), ng), ng); })
  );
}

/// Walk a list directly for eligible fixnum indices, retaining the general fallback.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_eval_hot_nth_d(auto hd, auto args, auto lenv, auto genv, int64_t d) {
  return xae_hot_binary(
    hd(args, lenv, genv, d),
    idx(lst, ng),
    al_if((al_is_int(idx) && al_truthy(xae_fix61p(idx))), [&]() { return al_values(al_if((idx < int64_t{0}), [&]() { return nullptr; }, [&]() { return xae_nth_walk(idx, lst); }), ng); }, [&]() { return al_values(xae_b_nth(al_list(idx, lst), ng), ng); })
  );
}

/// Compare common scalar values directly and respect the current map representation.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_eval_hot_equal_d(auto hd, auto args, auto lenv, auto genv, int64_t d) {
  return xae_hot_binary(
    hd(args, lenv, genv, d),
    a(b, ng),
    [&]() -> AlVal {
      if (al_is_int(a) && al_is_int(b)) {
        return al_values((a == b), ng);
      } else if (al_eq(a, b) && (al_is_null(a) || al_is_sym(a) || al_is_str(a))) {
        return al_values(true, ng);
      } else {
        return al_values(xae_equal_mode(a, b, xae_genv_plain_maps_p(ng)), ng);
      }
    }()
  );
}

/// Use the plain-map lookup fast path only for eligible maps and environments.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_eval_hot_map_get_d(auto hd, auto args, auto lenv, auto genv, int64_t d) {
  return xae_hot_binary(
    hd(args, lenv, genv, d),
    m(k, ng),
    al_if((al_is_map(m) && (!al_truthy(xae_nan_map_p(m))) && al_truthy(xae_genv_plain_maps_p(ng))), [&]() { return al_values(al_map_get_or(m, k, nullptr), ng); }, [&]() { return al_values(xae_map_get_mode(m, k, ng), ng); })
  );
}

/// Use the plain-map update fast path without changing operand order or fallback.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_eval_hot_map_put_d(auto hd, auto args, auto lenv, auto genv, int64_t d) {
  if (al_is_pair(args) &&
    al_is_pair(al_tail(args)) &&
    al_is_pair(al_tail(al_tail(args))) &&
    al_is_null(al_tail(al_tail(al_tail(args)))) &&
    al_truthy(xae_hot_unshadowed_p(genv))) {
    const auto [m, ng1] = xae_eval_nt_d(al_head(args), lenv, genv, d);
    const auto [k, ng2] = xae_eval_nt_d(al_head(al_tail(args)), lenv, ng1, d);
    const auto [v, ng3] = xae_eval_nt_d(al_head(al_tail(al_tail(args))), lenv, ng2, d);
    if (al_is_map(m) &&
      (!al_truthy(xae_nan_map_p(m))) &&
      al_truthy(xae_genv_plain_maps_p(ng3)) &&
      (al_is_str(k) || al_is_sym(k) || al_is_int(k)) &&
      (al_is_int(v) || al_is_str(v) || al_is_sym(v) || al_is_null(v))) {
      return std::make_tuple(al_put(m, k, v), ng3);
    } else {
      return std::make_tuple(xae_b_map_put(al_list(m, k, v), ng3), ng3);
    }
  } else {
    return xae_eval_call_slow(hd, args, lenv, genv, d);
  }
}

/// Tail-call an evaluated callable directly when funcall is unshadowed.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_eval_hot_funcall_d(auto hd, auto args, auto lenv, auto genv, int64_t d) {
  if (al_is_pair(args) && al_truthy(xae_hot_unshadowed_p(genv))) {
    const auto [fn, ng1] = xae_eval_nt_d(al_head(args), lenv, genv, d);
    return xae_call_fn_direct_d(fn, al_tail(args), lenv, ng1, d);
  } else {
    return xae_eval_call_slow(hd, args, lenv, genv, d);
  }
}

/// Tail-apply a callable after validating and flattening the evaluated arguments.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_eval_hot_apply_d(auto hd, auto args, auto lenv, auto genv, int64_t d) {
  if (al_is_pair(args) && al_is_pair(al_tail(args)) && al_truthy(xae_hot_unshadowed_p(genv))) {
    const auto [fn, ng1] = xae_eval_nt_d(al_head(args), lenv, genv, d);
    if (al_is_null(al_tail(al_tail(args)))) {
      const auto [last_l, ng2] = xae_eval_nt_d(al_head(al_tail(args)), lenv, ng1, d);
      [[maybe_unused]] const auto _tot = xae_walk_apply_tail(last_l, int64_t{0}, fn);
      return xae_apply_tail_d(fn, last_l, ng2, d);
    } else {
      const auto [rest_vals, ng2] = xae_eval_args_d(al_tail(args), lenv, ng1, d);
      return xae_apply_tail_d(fn, xae_flatten_apply_args(fn, rest_vals, nullptr, int64_t{0}), ng2, d);
    }
  } else {
    return xae_eval_call_slow(hd, args, lenv, genv, d);
  }
}

/// Reject execution of opaque static C callbacks in the interpreter.
// local
[[nodiscard]] AlVal xae_eval_ffi_callback(auto args) {
  return xae_raise(al_cat("FFI error: cannot execute ffi-callback '", al_if((al_is_pair(args) && al_is_sym(al_head(args))), [&]() { return al_str(al_head(args)); }, [&]() { return "?"; }), "' in alien-eval interpreter (static C callbacks are an opaque !ffi effect; compile with --out-obj)"));
}

/// Fast-path one or two simple parallel bindings, keeping the body in tail position.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_eval_let_d(auto args, auto lenv, auto genv, int64_t d) {
  if ((!al_is_pair(args)) || (!al_is_pair(al_tail(args)))) {
    return xae_raise("Malformed let");
  } else {
    const auto bnds = al_head(args);
    if (al_is_pair(bnds) &&
      al_is_null(al_tail(bnds)) &&
      al_truthy(xae_simple_let_binding_p(al_head(bnds)))) {
      const auto b = al_head(bnds);
      const auto v1 = al_head(b);
      const auto [val1, ng1] = xae_eval_nt_d(al_head(al_tail(b)), lenv, genv, d);
      return xae_eval_seq_d(
        al_tail(args),
        al_cons(al_cons(v1, val1), lenv),
        xae_genv_mark_hot_if(v1, ng1),
        d
      );
    } else if (al_is_pair(bnds) &&
      al_is_pair(al_tail(bnds)) &&
      al_is_null(al_tail(al_tail(bnds))) &&
      al_truthy(xae_simple_let_binding_p(al_head(bnds))) &&
      al_truthy(xae_simple_let_binding_p(al_head(al_tail(bnds)))) &&
      (!(al_eq(al_head(al_head(bnds)), al_head(al_head(al_tail(bnds)))))) &&
      (!(al_equal(al_string_downcase(al_str(al_head(al_head(bnds)))), al_string_downcase(al_str(al_head(al_head(al_tail(bnds))))))))) {
      const auto b1 = al_head(bnds);
      const auto v1 = al_head(b1);
      const auto b2 = al_head(al_tail(bnds));
      const auto v2 = al_head(b2);
      const auto [val1, ng1] = xae_eval_nt_d(al_head(al_tail(b1)), lenv, genv, d);
      const auto [val2, ng2] = xae_eval_nt_d(al_head(al_tail(b2)), lenv, ng1, d);
      const auto ng3 = xae_genv_mark_hot_if(v2, xae_genv_mark_hot_if(v1, ng2));
      return xae_eval_seq_d(
        al_tail(args),
        al_cons(al_cons(v2, val2), al_cons(al_cons(v1, val1), lenv)),
        ng3,
        d
      );
    } else {
      const auto [body_env, ng1] = xae_eval_let_bnds_d(bnds, lenv, genv, d, lenv, nullptr, "let");
      return xae_eval_seq_d(al_tail(args), body_env, ng1, d);
    }
  }
}

/// Evaluate the parallel bindings before running their body in tail position.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_eval_par_let_d(auto args, auto lenv, auto genv, int64_t d) {
  if ((!al_is_pair(args)) || (!al_is_pair(al_tail(args)))) {
    return xae_raise("Malformed par-let");
  } else {
    const auto [body_env, ng1] = xae_eval_par_let_bnds_d(al_head(args), lenv, genv, d);
    return xae_eval_seq_d(al_tail(args), body_env, ng1, d);
  }
}

/// Package evaluated arguments as zero, one, or multiple values.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_eval_values_d(auto args, auto lenv, auto genv, int64_t d) {
  const auto [vals, ng1] = xae_eval_args_d(args, lenv, genv, d);
  if (al_is_null(vals)) {
    return std::make_tuple(nullptr, ng1);
  } else if (al_is_null(al_tail(vals))) {
    return std::make_tuple(al_head(vals), ng1);
  } else {
    return std::make_tuple(al_cons(xae_mv_sentinel, vals), ng1);
  }
}

/// Unpack the producer values and tail-evaluate the body with typed bindings in scope.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_eval_bind_d(auto hd, auto args, auto lenv, auto genv, int64_t d) {
  if ((!al_is_pair(args)) ||
    (!al_is_pair(al_tail(args))) ||
    (!al_is_pair(al_tail(al_tail(args))))) {
    return xae_raise("mv-let requires vars, producer, and body");
  } else {
    const auto smap = xae_genv_structs(genv);
    const auto tsent = xae_lenv_find(al_sym("__xa_tscope"), lenv);
    const auto tpset = al_if(al_is_null(tsent), [&]() { return AlMap{}; }, [&]() { return al_head(al_tail(tsent)); });
    const auto effset = al_if(al_is_null(tsent), [&]() { return AlMap{}; }, [&]() { return al_tail(al_tail(tsent)); });
    const auto vars = xae_parse_lambda_bind_params(
      al_head(args),
      al_string_downcase(al_str(hd)),
      smap,
      tpset,
      effset
    );
    const auto prod_e = al_head(al_tail(args));
    const auto body = al_tail(al_tail(args));
    const auto [prod, ng1] = xae_eval_nt_raw_d(prod_e, lenv, genv, d);
    const auto mvals = al_if(al_truthy(xae_mvp(prod)), [&]() { return al_tail(prod); }, [&]() { return al_list(prod); });
    const auto nlenv = xae_bind_mv_vars(vars, mvals, lenv);
    const auto ng2 = al_if(((xae_genv_hot_redef(ng1) == int64_t{0}) && al_truthy(xae_any_hot_bi_p(vars))), [&]() { return al_put(ng1, int64_t{16}, int64_t{1}); }, [&]() { return ng1; });
    const auto [_ok, ng3] = xae_t12_check_bind_list(al_head(args), nlenv, ng2, al_string_downcase(al_str(hd)));
    return xae_eval_seq_d(body, nlenv, ng3, d);
  }
}

/// Evaluate the key once, then dispatch to a matching clause in tail position.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_eval_case_d(auto args, auto lenv, auto genv, int64_t d) {
  if (!al_is_pair(args)) {
    return xae_raise("case requires a key expression");
  } else {
    const auto [kv, ng1] = xae_eval_nt_d(al_head(args), lenv, genv, d);
    return xae_eval_case_clauses_d(kv, al_tail(args), lenv, ng1, d);
  }
}

/// Extend the environment sequentially before tail-evaluating the body.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_eval_letstar_d(auto args, auto lenv, auto genv, int64_t d) {
  if ((!al_is_pair(args)) || (!al_is_pair(al_tail(args)))) {
    return xae_raise("let* requires bindings and body");
  } else {
    const auto [nlenv, ng1] = xae_eval_letstar_bnds_d(al_head(args), lenv, genv, d);
    return xae_eval_seq_d(al_tail(args), nlenv, ng1, d);
  }
}

/// Allocate an evaluator cache identity and capture the deferred expression.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xae_eval_future_form(auto args, auto lenv, auto genv) {
  if (al_is_pair(args) && al_is_null(al_tail(args))) {
    const auto fc = xae_genv_fcache(genv);
    const auto fid = al_head(fc);
    const auto ng = xae_genv_with_fcache(genv, al_cons(al_fx_add(fid, int64_t{1}), al_tail(fc)));
    return std::make_tuple(xae_make_future_id(
      fid,
      xae_make_clo(nullptr, al_list(al_head(args)), lenv, genv, "<future>")
    ), ng);
  } else {
    return xae_raise("future expects 1 arg");
  }
}

/// Expand quasiquote with synchronized depth and restore the threaded depth afterwards.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_eval_quasiquote_d(auto args, auto lenv, auto genv, int64_t d) {
  if (al_is_pair(args) && al_is_null(al_tail(args))) {
    const auto g_sync = xae_sync_depth(genv, d);
    const auto [v, ng1] = xae_eval_qq(al_head(args), int64_t{0}, lenv, g_sync);
    return std::make_tuple(v, xae_unsync_depth(genv, g_sync, ng1));
  } else {
    return xae_raise("quasiquote expects 1 arg");
  }
}

/// Validate pipeline steps before evaluation and keep the final step in tail position.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_eval_thread_d(auto args, auto lenv, auto genv, int64_t d) {
  if ((!al_is_pair(args)) || (!al_truthy(xae_proper_list_p(args)))) {
    return xae_raise("Syntax error: ->> requires at least 1 argument");
  } else if (al_is_null(al_tail(args))) {
    return xae_eval_raw_d(al_head(args), lenv, genv, d);
  } else {
    [[maybe_unused]] const auto _chk = xae_thread_validate_steps(al_tail(args));
    const auto [v0, ng1] = xae_eval_nt_d(al_head(args), lenv, genv, d);
    return xae_eval_thread_steps_d(al_tail(args), v0, lenv, ng1, d);
  }
}

/// Run the evaluator catch boundary with synchronized depth and restore it on return, together with the capability
/// context (a `return-val` may unwind out of a callee that narrowed it).
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_eval_catch_return_d(auto args, auto lenv, auto genv, int64_t d) {
  const auto g_sync = xae_sync_depth(genv, d);
  const auto [v, ng1] = xae_eval_catch(args, lenv, g_sync);
  return std::make_tuple(v, xae_genv_with_caps(xae_unsync_depth(genv, g_sync, ng1), xae_genv_caps(genv)));
}

/// Declare an extern-c binding whose body reports unsupported foreign execution. Every declaration of one binding must
/// name the same C symbol and parameter and return types (the compiler's `xa-ffi-validate-externs-loop` rule), recorded
/// under `__xae_ffi:<name>`, and may not take a generated newtype helper's name.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xae_eval_extern_c(auto args, auto genv) {
  if (!(al_is_pair(args) &&
    al_is_sym(al_head(args)) &&
    al_is_pair(al_tail(args)) &&
    al_is_str(al_head(al_tail(args))))) {
    return xae_raise("FFI error: malformed extern-c form; expected (extern-c alien-name \"c_sym\" ((p ty) ...) -> ret)");
  } else {
    const auto aname = al_head(args);
    const auto csym = al_head(al_tail(args));
    [[maybe_unused]] const auto _rsv = xae_chk_reserved_name(aname);
    [[maybe_unused]] const auto _trm = xae_chk_not_trait_method(aname, xae_genv_structs(genv));
    const auto key = al_cat("__xae_ffi:", al_string_downcase(al_str(aname)));
    const auto tl = al_tail(al_tail(args));
    const auto sig = al_list(
      csym,
      al_if((al_is_pair(tl) && al_is_pair(al_tail(tl)) && al_is_pair(al_tail(al_tail(tl)))), [&]() { return al_nth(int64_t{2}, tl); }, [&]() { return nullptr; }),
      xae_ffi_param_types(
        al_if(al_is_pair(tl), [&]() { return al_head(tl); }, [&]() { return nullptr; }),
        nullptr
      )
    );
    const auto prev = al_map_get_or(xae_genv_structs(genv), al_sym(key), nullptr);
    [[maybe_unused]] const auto _dup = al_if((al_is_null(prev) || al_equal(prev, sig)), [&]() { return true; }, [&]() { return xae_raise(al_cat("FFI error: duplicate extern-c binding ", al_str(aname), " with a different C symbol or signature")); });
    [[maybe_unused]] const auto _nth = xae_t21a_chk_extern_name(aname, xae_genv_structs(genv));
    const auto msg = al_cat("FFI error: cannot execute extern-c function '", al_str(aname), "' (\"", csym, "\") in alien-eval interpreter (compile with --out-obj)");
    const auto clo = xae_make_clo_tr(
      al_list(al_sym("_ffi_args")),
      al_list(al_list(al_sym("error"), msg)),
      nullptr,
      genv,
      al_str(aname),
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      int64_t{0}
    );
    const auto ng = xae_env_define_global(aname, clo, genv);
    return std::make_tuple(aname, xae_genv_with_structs(ng, xae_xat_put(xae_genv_structs(ng), key, sig)));
  }
}

/// The types of an extern-c parameter list `((p ty) ...)`, in order (names do not take part in a signature).
[[nodiscard]] AlVal xae_ffi_param_types(auto ps, auto acc) {
  if (!al_is_pair(ps)) {
    return al_reverse(acc);
  } else {
    return xae_ffi_param_types(
      al_tail(ps),
      al_cons(al_if((al_is_pair(al_head(ps)) && al_is_pair(al_tail(al_head(ps)))), [&]() { return al_head(al_tail(al_head(ps))); }, [&]() { return al_head(ps); }), acc)
    );
  }
}

/// Validate the export-c shape without executing any foreign code.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xae_eval_export_c(auto args, auto genv) {
  if (!(al_is_pair(args) &&
    al_is_str(al_head(args)) &&
    al_is_pair(al_tail(args)) &&
    al_is_sym(al_head(al_tail(args))))) {
    return xae_raise("FFI error: malformed export-c form; expected (export-c \"c_sym\" alien-fn ((p ty) ...) -> ret)");
  } else {
    return std::make_tuple(nullptr, genv);
  }
}

/// Validate the constrained-generic check against the current environment.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xae_eval_trait_check_form(auto args, auto lenv, auto genv) {
  (void)(xae_tcon_check(
    al_if((al_is_pair(args) && al_is_pair(al_head(args)) && al_is_pair(al_tail(al_head(args)))), [&]() { return al_head(al_tail(al_head(args))); }, [&]() { return nullptr; }),
    lenv,
    genv
  ));
  return std::make_tuple(true, genv);
}

/// Validate match clauses after evaluating the scrutinee and tail-dispatch to the selected arm.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_eval_match_d(auto args, auto lenv, auto genv, int64_t d) {
  if (!al_is_pair(args)) {
    return xae_raise("match requires a scrutinee expression");
  } else {
    const auto [scrut, ng1] = xae_eval_nt_d(al_head(args), lenv, genv, d);
    const auto cls = al_tail(args);
    const auto smap = xae_genv_structs(ng1);
    const auto mode = al_if(al_truthy(xae_t18_typed_match_p(cls, smap)), [&]() { return al_sym("typed"); }, [&]() { return xae_is_adt_match_p(cls, smap); });
    (void)(xae_validate_match_clauses(cls, ng1, mode, xae_t18_lenv_tpset(lenv)));
    return xae_eval_match_clauses_d(scrut, cls, lenv, ng1, mode, d);
  }
}

/// Dispatch internal builtin names after evaluating operands in order.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_eval_internal_builtin_d(auto hd, auto args, auto lenv, auto genv, int64_t d) {
  const auto [arg_vals, ng1] = xae_eval_args_d(args, lenv, genv, d);
  const auto s = al_str(hd);
  return xae_dispatch_builtin_d(al_sym(al_sub(s, int64_t{8}, al_len(s))), arg_vals, ng1, d);
}

/// True iff `hd` is neither lexically shadowed in `lenv` nor globally redefined away from its builtin descriptor.
// local
[[nodiscard]] bool xae_unshadowed_builtin_p(AlSym hd, auto lenv, auto genv) {
  return (al_is_null(xae_lenv_find(hd, lenv)) &&
    al_truthy([&]() -> AlVal {
      const auto g = al_map_get_or(xae_genv_bindings(genv), hd, nullptr);
      return al_and(
        functionp(g),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto desc = g();
            return (al_is_vec(desc) &&
              (al_len(desc) >= int64_t{2}) &&
              al_eq(al_at_c<0>(desc), al_sym("xae-builtin")) &&
              al_eq(al_at_c<1>(desc), hd));
          }();
        }
      );
    }()));
}

/// Mask a literal BigInt shift count only when `hd` still resolves to the unshadowed builtin.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_eval_literal_shift_d(auto hd, auto args, auto lenv, auto genv, int64_t d) {
  if (al_is_pair(args) &&
    al_is_pair(al_tail(args)) &&
    al_is_null(al_tail(al_tail(args))) &&
    al_is_int(al_head(al_tail(args))) &&
    (!al_truthy(xae_fix61p(al_head(al_tail(args))))) &&
    xae_unshadowed_builtin_p(al_narrow<AlSym>(hd), lenv, genv)) {
    return xae_eval_raw_d(
      al_list(hd, al_head(args), al_mod(al_head(al_tail(args)), int64_t{64})),
      lenv,
      genv,
      d
    );
  } else {
    return xae_eval_call_slow(hd, args, lenv, genv, d);
  }
}

/// Dense integer jump-table dispatch (codes 1..65 from `genv` slot 19) for all secondary hot builtins and special forms.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_eval_special_code_d(int64_t code, auto hd, auto args, auto lenv, auto genv, int64_t d) {
  const auto xar_case_k = code;
  switch (al_int(xar_case_k)) {
    case int64_t{1}:
    {
      return xae_eval_hot_byte_d(hd, args, lenv, genv, d);
    }
    case int64_t{2}:
    {
      return xae_eval_hot_mod_d(hd, args, lenv, genv, d);
    }
    case int64_t{3}:
    {
      return xae_hot_binop(hd(args, lenv, genv, d), _star_, int_, xae_b_mul);
    }
    case int64_t{4}:
    {
      return xae_hot_binop(hd(args, lenv, genv, d), _lt_, int_, xae_b_lt);
    }
    case int64_t{5}:
    {
      return xae_hot_binop(hd(args, lenv, genv, d), _gt_, int_, xae_b_gt);
    }
    case int64_t{6}:
    {
      return xae_hot_binop(hd(args, lenv, genv, d), _lt_x_eq_, int_, xae_b_le);
    }
    case int64_t{7}:
    {
      return xae_hot_binop(hd(args, lenv, genv, d), _gt_x_eq_, int_, xae_b_ge);
    }
    case int64_t{8}:
    {
      return xae_hot_unary(hd(args, lenv, genv, d), a, xae_safe_car(xae_safe_cdr(a, "cadr"), "cadr"));
    }
    case int64_t{9}:
    {
      return xae_hot_unary(hd(args, lenv, genv, d), a, xae_safe_cdr(xae_safe_cdr(a, "cddr"), "cddr"));
    }
    case int64_t{10}:
    {
      return xae_eval_hot_nth_d(hd, args, lenv, genv, d);
    }
    case int64_t{11}:
    {
      return xae_hot_unary(hd(args, lenv, genv, d), a, al_is_int(a));
    }
    case int64_t{12}:
    {
      return xae_hot_unary(hd(args, lenv, genv, d), a, al_is_sym(a));
    }
    case int64_t{13}:
    {
      return xae_hot_unary(hd(args, lenv, genv, d), a, al_is_pair(a));
    }
    case int64_t{14}:
    {
      return xae_hot_unary(hd(args, lenv, genv, d), a, al_is_str(a));
    }
    case int64_t{15}:
    {
      return xae_eval_hot_equal_d(hd, args, lenv, genv, d);
    }
    case int64_t{16}:
    {
      return xae_eval_hot_map_get_d(hd, args, lenv, genv, d);
    }
    case int64_t{17}:
    {
      return xae_eval_hot_map_put_d(hd, args, lenv, genv, d);
    }
    case int64_t{18}:
    {
      return xae_hot_binop(hd(args, lenv, genv, d), fx_star_, fix, xae_b_fx_mul);
    }
    case int64_t{19}:
    {
      if (al_truthy(xae_hot_unshadowed_p(genv))) {
        return xae_eval_args_d(args, lenv, genv, d);
      } else {
        return xae_eval_call_slow(hd, args, lenv, genv, d);
      }
    }
    case int64_t{20}:
    {
      return xae_hot_unary(hd(args, lenv, genv, d), a, al_is_null(a));
    }
    case int64_t{21}:
    {
      return xae_hot_binary(hd(args, lenv, genv, d), a(b, ng2), al_values(al_eq(a, b), ng2));
    }
    case int64_t{22}:
    {
      return xae_eval_hot_funcall_d(hd, args, lenv, genv, d);
    }
    case int64_t{23}:
    {
      return xae_eval_hot_apply_d(hd, args, lenv, genv, d);
    }
    case int64_t{24}:
    {
      return xae_hot_binop(hd(args, lenv, genv, d), f64_plus_, float_, xae_b_f64_add);
    }
    case int64_t{25}:
    {
      return xae_hot_binop(hd(args, lenv, genv, d), f64_, float_, xae_b_f64_sub);
    }
    case int64_t{26}:
    {
      return xae_hot_binop(hd(args, lenv, genv, d), fx_gt_, fix, xae_b_fx_gt);
    }
    case int64_t{27}:
    {
      return xae_hot_binop(hd(args, lenv, genv, d), fx_lt_x_eq_, fix, xae_b_fx_le);
    }
    case int64_t{28}:
    {
      return xae_hot_binop(hd(args, lenv, genv, d), fx_gt_x_eq_, fix, xae_b_fx_ge);
    }
    case int64_t{29}:
    {
      if (al_is_pair(args) && al_is_null(al_tail(args))) {
        return std::make_tuple(al_head(args), genv);
      } else {
        return xae_raise("quote expects 1 arg");
      }
    }
    case int64_t{30}:
    {
      return xae_eval_ffi_callback(args);
    }
    case int64_t{31}:
    {
      return xae_eval_par_let_d(args, lenv, genv, d);
    }
    case int64_t{32}:
    {
      return xae_eval_values_d(args, lenv, genv, d);
    }
    case int64_t{33}:
    {
      return xae_eval_bind_d(hd, args, lenv, genv, d);
    }
    case int64_t{34}:
    {
      return xae_eval_seq_d(args, lenv, genv, d);
    }
    case int64_t{35}:
    {
      return xae_eval_with_arena_d(args, lenv, genv, d);
    }
    case int64_t{36}:
    {
      return xae_eval_and_d(args, lenv, genv, d);
    }
    case int64_t{37}:
    {
      return xae_eval_or_d(args, lenv, genv, d);
    }
    case int64_t{38}:
    {
      return xae_eval_cond_clauses_d(args, lenv, genv, d);
    }
    case int64_t{39}:
    {
      return xae_eval_case_d(args, lenv, genv, d);
    }
    case int64_t{40}:
    {
      return xae_eval_lambda_form(args, lenv, genv);
    }
    case int64_t{41}:
    {
      return xae_eval_letstar_d(args, lenv, genv, d);
    }
    case int64_t{42}:
    {
      return xae_eval_future_form(args, lenv, genv);
    }
    case int64_t{43}:
    {
      return xae_eval_quasiquote_d(args, lenv, genv, d);
    }
    case int64_t{44}:
    {
      return xae_raise("unquote (,) outside quasiquote");
    }
    case int64_t{45}:
    {
      return xae_raise("unquote-splicing (,@) outside quasiquote");
    }
    case int64_t{46}:
    {
      return xae_eval_thread_d(args, lenv, genv, d);
    }
    case int64_t{47}:
    {
      return xae_raise(al_cat("Pure error: Alien is strictly pure; ", al_str(hd), " is not supported"));
    }
    case int64_t{48}:
    {
      return xae_eval_catch_return_d(args, lenv, genv, d);
    }
    case int64_t{49}:
    {
      const auto g_sync = xae_sync_depth(genv, d);
      const auto [v, ng1] = [&]() -> std::tuple<AlVal, AlVal> {
        if (al_is_pair(args)) {
          return xae_eval_raw(al_head(args), lenv, g_sync);
        } else {
          return std::make_tuple(nullptr, g_sync);
        }
      }();
      if (al_truthy(xae_genv_barrier(ng1))) {
        return xae_raise("return-val outside catch-return");
      } else {
        al_return_val(std::vector<AlVal>{xae_ret_sentinel, v, ng1});
      }
    }
    case int64_t{50}:
    {
      (void)(xae_check_sym_list(args, "export"));
      return std::make_tuple(nullptr, genv);
    }
    case int64_t{51}:
    {
      return xae_eval_nontop_decl_d(hd, args, lenv, genv, d);
    }
    case int64_t{52}:
    {
      return xae_t18b_eval_pack_dyn_d(args, lenv, genv, d);
    }
    case int64_t{53}:
    {
      return xae_eval_trait_check_form(args, lenv, genv);
    }
    case int64_t{54}:
    {
      return xae_t12e_eval_ref_all_d(args, lenv, genv, d);
    }
    case int64_t{55}:
    {
      return xae_t21a_eval_nt_ok_p(args, lenv, genv, d);
    }
    case int64_t{56}:
    {
      if (al_truthy(xae_lenv_find(hd, lenv)) || al_has(al_at_c<0>(genv), hd)) {
        return xae_eval_call_slow(hd, args, lenv, genv, d);
      } else if (al_is_pair(args) && al_is_pair(al_tail(args))) {
        return xae_raise("newtype: a newtype declaration is only allowed at top level or directly inside a module");
      } else {
        return xae_eval_nontop_decl_d(hd, args, lenv, genv, d);
      }
    }
    case int64_t{57}:
    {
      return xae_eval_match_d(args, lenv, genv, d);
    }
    case int64_t{58}:
    {
      return xae_eval_recv_match_d(
        args,
        lenv,
        al_if(al_eq(al_at_c<17>(genv), al_sym("plain-maps")), [&]() { return al_put(genv, int64_t{17}, nullptr); }, [&]() { return genv; }),
        d
      );
    }
    case int64_t{59}:
    {
      return xae_t18_eval_some_d(al_string_downcase(al_str(hd)), args, lenv, genv, d);
    }
    case int64_t{60}:
    {
      return xae_t18_eval_ifmatch_d(al_string_downcase(al_str(hd)), args, lenv, genv, d);
    }
    case int64_t{61}:
    {
      return xae_raise("Module error: module must be at top level");
    }
    case int64_t{62}:
    {
      return xae_raise("Module error: (import ...) is only allowed at top level or inside (module ...)");
    }
    case int64_t{63}:
    {
      return std::make_tuple(al_vec_from_list(args), genv);
    }
    case int64_t{64}:
    {
      return xae_eval_internal_builtin_d(hd, args, lenv, genv, d);
    }
    case int64_t{65}:
    {
      return xae_eval_literal_shift_d(hd, args, lenv, genv, d);
    }
    default: {
      return xae_eval_call_slow(hd, args, lenv, genv, d);
    }
  }
}

/// Dispatches the top 12 hottest forms inline and routes all other symbols in O(1) via `genv` slot 19 jump table.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_eval_special_d(auto hd, auto args, auto lenv, auto genv, int64_t d) {
  const auto xar_case_k = hd;
  if (al_equal(xar_case_k, al_sym("if"))) {
    return xae_eval_if_d(args, lenv, genv, d);
  } else if (al_equal(xar_case_k, al_sym("="))) {
    return xae_hot_binop(hd(args, lenv, genv, d), _eq_, int_, xae_b_num_eq);
  } else if (al_equal(xar_case_k, al_sym("-"))) {
    return xae_hot_binop(hd(args, lenv, genv, d), v_, int_, xae_b_sub);
  } else if (al_equal(xar_case_k, al_sym("+"))) {
    return xae_eval_hot_add_d(hd, args, lenv, genv, d);
  } else if (al_equal(xar_case_k, al_sym("let"))) {
    return xae_eval_let_d(args, lenv, genv, d);
  } else if (al_equal(xar_case_k, al_sym("fx+"))) {
    return xae_hot_binop(hd(args, lenv, genv, d), fx_plus_, fix, xae_b_fx_add);
  } else if (al_equal(xar_case_k, al_sym("fx-"))) {
    return xae_hot_binop(hd(args, lenv, genv, d), fx_, fix, xae_b_fx_sub);
  } else if (al_equal(xar_case_k, al_sym("fx="))) {
    return xae_hot_binop(hd(args, lenv, genv, d), fx_eq_, fix, xae_b_fx_eq);
  } else if (al_equal(xar_case_k, al_sym("fx<"))) {
    return xae_hot_binop(hd(args, lenv, genv, d), fx_lt_, fix, xae_b_fx_lt);
  } else if (al_equal(xar_case_k, al_sym("fx<="))) {
    return xae_hot_binop(hd(args, lenv, genv, d), fx_lt_x_eq_, fix, xae_b_fx_le);
  } else if (al_equal(xar_case_k, al_sym("cons"))) {
    return xae_hot_binary(hd(args, lenv, genv, d), a(b, ng2), al_values(al_cons(a, b), ng2));
  } else if (al_equal(xar_case_k, al_sym("car"))) {
    return xae_hot_unary(hd(args, lenv, genv, d), a, xae_safe_car(a, "car"));
  } else if (al_equal(xar_case_k, al_sym("cdr"))) {
    return xae_hot_unary(hd(args, lenv, genv, d), a, xae_safe_cdr(a, "cdr"));
  } else {
    const auto code = al_map_get_or(al_at_c<19>(genv), hd, int64_t{0});
    if (code == int64_t{0}) {
      return xae_eval_call_slow(hd, args, lenv, genv, d);
    } else {
      return xae_eval_special_code_d(code, hd, args, lenv, genv, d);
    }
  }
}

/// Short-circuiting logical conjunction threading unboxed depth `d` and preserving tail position on the final form.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_eval_and_d(auto args, auto lenv, auto genv, int64_t d) {
  if (al_is_null(args)) {
    return std::make_tuple(true, genv);
  } else if (al_is_null(al_tail(args))) {
    return xae_eval_raw_d(al_head(args), lenv, genv, d);
  } else {
    const auto [v, ng] = xae_eval_nt_d(al_head(args), lenv, genv, d);
    if (al_is_null(v)) {
      return std::make_tuple(nullptr, ng);
    } else {
      return xae_eval_and_d(al_tail(args), lenv, ng, d);
    }
  }
}

/// Short-circuiting logical disjunction threading unboxed depth `d` and preserving tail position on the final form.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_eval_or_d(auto args, auto lenv, auto genv, int64_t d) {
  if (al_is_null(args)) {
    return std::make_tuple(nullptr, genv);
  } else if (al_is_null(al_tail(args))) {
    return xae_eval_raw_d(al_head(args), lenv, genv, d);
  } else {
    const auto [v, ng] = xae_eval_nt_d(al_head(args), lenv, genv, d);
    if (al_truthy(v)) {
      return std::make_tuple(v, ng);
    } else {
      return xae_eval_or_d(al_tail(args), lenv, ng, d);
    }
  }
}

/// Evaluates cond clauses sequentially with explicit unboxed depth `d` and tail-position body evaluation.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_eval_cond_clauses_d(auto cls, auto lenv, auto genv, int64_t d) {
  if (al_is_null(cls)) {
    return std::make_tuple(nullptr, genv);
  } else if (al_is_pair(cls)) {
    const auto cl = al_head(cls);
    if (!al_is_pair(cl)) {
      return xae_raise("Empty cond clause");
    } else {
      const auto tst = al_head(cl);
      const auto body = al_tail(cl);
      if (al_is_sym(tst) && al_truthy(xae_cond_default_p(tst, lenv, genv))) {
        if (al_is_null(body)) {
          return std::make_tuple(true, genv);
        } else {
          return xae_eval_seq_d(body, lenv, genv, d);
        }
      } else {
        const auto [cv, ng] = xae_eval_nt_d(tst, lenv, genv, d);
        if (al_truthy(cv)) {
          if (al_is_null(body)) {
            return std::make_tuple(cv, ng);
          } else {
            return xae_eval_seq_d(body, lenv, ng, d);
          }
        } else {
          return xae_eval_cond_clauses_d(al_tail(cls), lenv, ng, d);
        }
      }
    }
  } else {
    return xae_raise("Malformed cond clauses");
  }
}

/// Converts a parsed vector literal #(e0 ...) into a proper list of elements for AOT-parity case datum lists.
[[nodiscard]] std::vector<AlVal> xae_vec_to_list(std::vector<AlVal> v, int64_t i, int64_t n, std::vector<AlVal> acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    return xae_vec_to_list(v, al_fx_add(i, int64_t{1}), n, al_cons(al_at(v, i), acc));
  }
}

/// Dispatches case clauses in order with explicit unboxed depth `d` and tail-position body evaluation.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_eval_case_clauses_d(auto key, auto cls, auto lenv, auto genv, int64_t d) {
  if (al_is_null(cls)) {
    return std::make_tuple(nullptr, genv);
  } else if (al_is_pair(cls)) {
    const auto cl = al_head(cls);
    if (!al_is_pair(cl)) {
      return xae_raise("Empty or malformed case clause");
    } else {
      const auto chd0 = al_head(cl);
      const auto chd = al_if(al_truthy(xae_vecp(chd0)), [&]() { return al_cons(al_sym("__xa_vec_lit"), xae_vec_to_list(chd0, int64_t{0}, al_len(chd0), {})); }, [&]() { return chd0; });
      const auto cbody = al_tail(cl);
      const auto hit = [&]() -> AlVal {
        if (al_eq(chd, al_sym("else")) || al_eq(chd, true)) {
          return true;
        } else if (al_truthy(xae_case_float_key_p(chd))) {
          return xae_raise("Float literal not allowed as a case key (case keys are symbols, integers and strings; compare floats with f64= in an if)");
        } else if (al_is_pair(chd)) {
          return xae_case_match_list(key, xae_case_check_datums(chd));
        } else if (al_is_null(chd)) {
          return nullptr;
        } else {
          return xae_equal(key, chd);
        }
      }();
      if (al_truthy(hit)) {
        if (al_is_null(cbody)) {
          return std::make_tuple(nullptr, genv);
        } else {
          return xae_eval_seq_d(cbody, lenv, genv, d);
        }
      } else {
        return xae_eval_case_clauses_d(key, al_tail(cls), lenv, genv, d);
      }
    }
  } else {
    return xae_raise("Malformed case clauses");
  }
}

/// Evaluates quasiquoted vector elements at nesting depth, handling ,@ splicing at depth 0.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_eval_qq_vec_loop(auto v, auto i, auto n, auto depth, auto lenv, auto genv, auto acc) {
  if (i >= n) {
    return std::make_tuple(al_vec_from_list(al_reverse(acc)), genv);
  } else {
    const auto el = al_at(v, i);
    if ((depth == int64_t{0}) && al_is_pair(el) && al_eq(al_head(el), al_sym("unquote-splicing"))) {
      if (!(al_is_pair(al_tail(el)) && al_is_null(al_tail(al_tail(el))))) {
        return xae_raise("Malformed unquote-splicing: expects 1 argument");
      } else {
        const auto [sp, ng1] = xae_eval_nt(al_head(al_tail(el)), lenv, genv);
        (void)(xae_check_proper_list(sp, "unquote-splicing"));
        return xae_eval_qq_vec_loop(
          v,
          al_fx_add(i, int64_t{1}),
          n,
          depth,
          lenv,
          ng1,
          al_append(al_reverse(sp), acc)
        );
      }
    } else {
      const auto [ev, ng1] = xae_eval_qq(el, depth, lenv, genv);
      return xae_eval_qq_vec_loop(v, al_fx_add(i, int64_t{1}), n, depth, lenv, ng1, al_cons(ev, acc));
    }
  }
}

/// Evaluates quasiquoted __xa_vec_lit element list at nesting depth, handling ,@ splicing at depth 0.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_eval_qq_veclit_loop(auto xs, auto depth, auto lenv, auto genv, auto acc) {
  if (al_is_null(xs)) {
    return std::make_tuple(al_vec_from_list(al_reverse(acc)), genv);
  } else if (!al_is_pair(xs)) {
    return xae_raise("Malformed vector literal");
  } else {
    const auto el = al_head(xs);
    const auto rest = al_tail(xs);
    if ((depth == int64_t{0}) && al_is_pair(el) && al_eq(al_head(el), al_sym("unquote-splicing"))) {
      if (!(al_is_pair(al_tail(el)) && al_is_null(al_tail(al_tail(el))))) {
        return xae_raise("Malformed unquote-splicing: expects 1 argument");
      } else {
        const auto [sp, ng1] = xae_eval_nt(al_head(al_tail(el)), lenv, genv);
        (void)(xae_check_proper_list(sp, "unquote-splicing"));
        return xae_eval_qq_veclit_loop(rest, depth, lenv, ng1, al_append(al_reverse(sp), acc));
      }
    } else {
      const auto [ev, ng1] = xae_eval_qq(el, depth, lenv, genv);
      return xae_eval_qq_veclit_loop(rest, depth, lenv, ng1, al_cons(ev, acc));
    }
  }
}

/// Evaluates quasiquote templates tracking nesting depth for nested `, ,, and ,@ forms and vector literals.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_eval_qq(auto form, auto depth, auto lenv, auto genv) {
  if (al_is_vec(form)) {
    return xae_eval_qq_vec_loop(form, int64_t{0}, al_len(form), depth, lenv, genv, nullptr);
  } else if (!al_is_pair(form)) {
    return std::make_tuple(form, genv);
  } else {
    const auto hd = al_head(form);
    const auto tl = al_tail(form);
    if (al_eq(hd, al_sym("__xa_vec_lit"))) {
      return xae_eval_qq_veclit_loop(tl, depth, lenv, genv, nullptr);
    } else if (al_eq(hd, al_sym("unquote"))) {
      if (!(al_is_pair(tl) && al_is_null(al_tail(tl)))) {
        return xae_raise("Malformed unquote: expects 1 argument");
      } else if (depth == int64_t{0}) {
        return xae_eval_nt(al_head(tl), lenv, genv);
      } else {
        const auto [v, ng] = xae_eval_qq(al_head(tl), al_fx_sub(depth, int64_t{1}), lenv, genv);
        return std::make_tuple(al_list(al_sym("unquote"), v), ng);
      }
    } else if (al_eq(hd, al_sym("unquote-splicing"))) {
      if (!(al_is_pair(tl) && al_is_null(al_tail(tl)))) {
        return xae_raise("Malformed unquote-splicing: expects 1 argument");
      } else if (depth == int64_t{0}) {
        return xae_raise("unquote-splicing (,@) only valid inside list quasiquote");
      } else {
        const auto [v, ng] = xae_eval_qq(al_head(tl), al_fx_sub(depth, int64_t{1}), lenv, genv);
        return std::make_tuple(al_list(al_sym("unquote-splicing"), v), ng);
      }
    } else if (al_eq(hd, al_sym("quasiquote"))) {
      if (!(al_is_pair(tl) && al_is_null(al_tail(tl)))) {
        return xae_raise("Malformed quasiquote: expects 1 argument");
      } else {
        const auto [v, ng] = xae_eval_qq(al_head(tl), al_fx_add(depth, int64_t{1}), lenv, genv);
        return std::make_tuple(al_list(al_sym("quasiquote"), v), ng);
      }
    } else if ((depth == int64_t{0}) && al_is_pair(hd) && al_eq(al_head(hd), al_sym("unquote-splicing"))) {
      if (!(al_is_pair(al_tail(hd)) && al_is_null(al_tail(al_tail(hd))))) {
        return xae_raise("Malformed unquote-splicing: expects 1 argument");
      } else {
        const auto [sp, ng1] = xae_eval_nt(al_head(al_tail(hd)), lenv, genv);
        (void)(xae_check_proper_list(sp, "unquote-splicing"));
        const auto [rest, ng2] = xae_eval_qq(tl, int64_t{0}, lenv, ng1);
        return std::make_tuple(al_append(sp, rest), ng2);
      }
    } else {
      const auto [a, ng1] = xae_eval_qq(hd, depth, lenv, genv);
      const auto [d, ng2] = xae_eval_qq(tl, depth, lenv, ng1);
      return std::make_tuple(al_cons(a, d), ng2);
    }
  }
}

/// Returns true iff a value is nil or a nil-terminated pair chain.
[[nodiscard]] AlVal xae_proper_list_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs)) {
    return xae_proper_list_p(al_tail(xs));
  } else {
    return nullptr;
  }
}

/// Rejects special forms and reserved keywords as ->> thread-last step heads for compiler parity.
[[nodiscard]] AlVal xae_thread_bad_head_p(auto hn) {
  return (al_equal(hn, "quote") ||
    al_equal(hn, "quasiquote") ||
    al_equal(hn, "unquote") ||
    al_equal(hn, "unquote-splicing") ||
    al_equal(hn, "defmacro") ||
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
    al_equal(hn, "data") ||
    al_equal(hn, "newtype") ||
    al_equal(hn, "module") ||
    al_equal(hn, "trait") ||
    al_equal(hn, "impl") ||
    al_equal(hn, "pack-dyn") ||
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
    al_equal(hn, "->>"));
}

/// Validates that a single ->> pipeline step is a callable symbol or proper list with an allowed head.
[[nodiscard]] AlVal xae_thread_validate_step(auto step) {
  if (al_is_sym(step)) {
    if (al_is_null(step) || al_truthy(xae_thread_bad_head_p(al_string_downcase(al_str(step))))) {
      return xae_raise(al_cat("Invalid ->> step: ", xae_format_sexp(step)));
    } else {
      return true;
    }
  } else if (al_is_pair(step) && al_truthy(xae_proper_list_p(step))) {
    const auto shd = al_head(step);
    if (al_is_pair(shd) ||
      (al_is_sym(shd) &&
        (!al_is_null(shd)) &&
        (!al_truthy(xae_thread_bad_head_p(al_string_downcase(al_str(shd))))))) {
      return true;
    } else {
      return xae_raise(al_cat("Invalid ->> step: ", xae_format_sexp(step)));
    }
  } else {
    return xae_raise(al_cat("Invalid ->> step: ", xae_format_sexp(step)));
  }
}

/// Validates every step in a ->> pipeline before evaluating its seed expression.
[[nodiscard]] AlVal xae_thread_validate_steps(auto steps) {
  if (al_is_null(steps)) {
    return true;
  } else {
    (void)(xae_thread_validate_step(al_head(steps)));
    return xae_thread_validate_steps(al_tail(steps));
  }
}

/// Rewrites one ->> step by appending the quoted prior result as its final argument.
[[nodiscard]] AlVal xae_thread_build_step(auto step, auto val) {
  [[maybe_unused]] const auto _chk = xae_thread_validate_step(step);
  const auto qval = al_list(al_sym("quote"), val);
  if (al_is_sym(step)) {
    return al_list(step, qval);
  } else {
    return al_append(step, al_list(qval));
  }
}

/// Evaluates a ->> pipeline step-by-step with explicit unboxed depth `d`, preserving tail position on the final step.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_eval_thread_steps_d(auto steps, auto val, auto lenv, auto genv, int64_t d) {
  if (al_is_null(al_tail(steps))) {
    return xae_eval_raw_d(xae_thread_build_step(al_head(steps), val), lenv, genv, d);
  } else {
    const auto [nv, ng1] = xae_eval_nt_d(xae_thread_build_step(al_head(steps), val), lenv, genv, d);
    return xae_eval_thread_steps_d(al_tail(steps), nv, lenv, ng1, d);
  }
}

/// Core tail-position expression evaluator threading unboxed depth `d` with inline 2-frame lexical hit fast path.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_eval_raw_d(auto expr, auto lenv, auto genv, int64_t d) {
  if (al_is_sym(expr)) {
    if (al_is_pair(lenv) && al_eq(al_head(al_head(lenv)), expr)) {
      return std::make_tuple(al_tail(al_head(lenv)), genv);
    } else if (al_is_pair(lenv) &&
      al_is_pair(al_tail(lenv)) &&
      al_eq(al_head(al_head(al_tail(lenv))), expr)) {
      return std::make_tuple(al_tail(al_head(al_tail(lenv))), genv);
    } else {
      const auto v = xae_env_lookup(expr, lenv, genv);
      return std::make_tuple(al_if(al_truthy(functionp(v)), [&]() { return xae_chk_not_trait_value(expr, v); }, [&]() { return v; }), genv);
    }
  } else if (!al_is_pair(expr)) {
    return std::make_tuple(expr, genv);
  } else {
    const auto hd = al_head(expr);
    const auto args = al_tail(expr);
    if (al_is_sym(hd)) {
      return xae_eval_special_d(hd, args, lenv, genv, d);
    } else {
      const auto [fn, ng1] = xae_eval_nt_d(hd, lenv, genv, d);
      const auto [arg_vals, ng2] = xae_eval_args_d(args, lenv, ng1, d);
      return xae_apply_tail_d(fn, arg_vals, ng2, d);
    }
  }
}

/// Core tail-position expression evaluator returning raw values (including multi-value envelopes) and updated genv.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_eval_raw(auto expr, auto lenv, auto genv) {
  return xae_eval_raw_d(expr, lenv, genv, xae_genv_depth(genv));
}

/// Evaluates a top-level progn body sequentially, dispatching nested top-level type declarations via xae-eval.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_eval_top_progn(auto forms, auto genv, auto last) {
  if (al_is_null(forms)) {
    return std::make_tuple(last, genv);
  } else {
    const auto [v, ng] = xae_eval(al_head(forms), genv);
    return xae_eval_top_progn(al_tail(forms), ng, v);
  }
}

/// Whether `hd` heads a definition, struct, data, trait, impl or FFI declaration, which only top level declares.
[[nodiscard]] bool xae_top_decl_head_p(auto hd) {
  const auto xar_case_k = hd;
  if (al_equal(xar_case_k, al_sym("defun")) || al_equal(xar_case_k, al_sym("defun-local")) || al_equal(xar_case_k, al_sym("def")) || al_equal(xar_case_k, al_sym("def-")) || al_equal(xar_case_k, al_sym("extern-c")) || al_equal(xar_case_k, al_sym("export-c")) || al_equal(xar_case_k, al_sym("defstruct")) || al_equal(xar_case_k, al_sym("struct")) || al_equal(xar_case_k, al_sym("data")) || al_equal(xar_case_k, al_sym("trait")) || al_equal(xar_case_k, al_sym("impl"))) {
    return true;
  } else {
    return false;
  }
}

/// Runs a top-level declaration (`xae-top-decl-head-p`) with its handler.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_eval_top_decl(auto hd, auto args, auto genv) {
  const auto xar_case_k = hd;
  if (al_equal(xar_case_k, al_sym("defun")) || al_equal(xar_case_k, al_sym("defun-local")) || al_equal(xar_case_k, al_sym("def")) || al_equal(xar_case_k, al_sym("def-"))) {
    return xae_eval_def_form(args, nullptr, genv);
  } else if (al_equal(xar_case_k, al_sym("extern-c"))) {
    return xae_eval_extern_c(args, genv);
  } else if (al_equal(xar_case_k, al_sym("export-c"))) {
    return xae_eval_export_c(args, genv);
  } else if (al_equal(xar_case_k, al_sym("defstruct")) || al_equal(xar_case_k, al_sym("struct"))) {
    return xae_eval_defstruct(args, genv);
  } else if (al_equal(xar_case_k, al_sym("data"))) {
    return xae_eval_data(args, genv);
  } else if (al_equal(xar_case_k, al_sym("trait"))) {
    return xae_eval_trait(args, genv);
  } else {
    return xae_eval_impl(args, genv);
  }
}

/// A declaration head below top level declares nothing: the compiler reads the form as a call, so a local or global
/// function of that name is called and an unbound head raises the compiler's own diagnostic.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_eval_nontop_decl_d(auto hd, auto args, auto lenv, auto genv, int64_t d) {
  if (al_truthy(xae_lenv_find(hd, lenv)) || al_has(xae_genv_bindings(genv), hd)) {
    return xae_eval_call_slow(hd, args, lenv, genv, d);
  } else {
    return xae_raise(al_cat("Unbound variable: ", al_str(hd)));
  }
}

/// Top-level single-value expression evaluator in an empty lexical environment, dispatching top-level declarations.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_eval(auto expr, auto genv) {
  if (al_is_pair(expr) && al_is_sym(al_head(expr)) && al_eq(al_head(expr), al_sym("type"))) {
    return xae_eval_type(al_tail(expr), genv);
  } else if (al_is_pair(expr) &&
    al_is_sym(al_head(expr)) &&
    al_eq(al_head(expr), al_sym("progn")) &&
    al_truthy(xae_proper_list_p(expr))) {
    return xae_eval_top_progn(al_tail(expr), genv, nullptr);
  } else if (al_is_pair(expr) && al_is_sym(al_head(expr)) && xae_top_decl_head_p(al_head(expr))) {
    return xae_eval_top_decl(al_head(expr), al_tail(expr), genv);
  } else {
    const auto smap = xae_genv_structs(genv);
    if ((!xae_xat_decl_head_p(expr)) &&
      ((!(al_is_null(al_get(smap, al_sym("__xat_any_gen"))))) ||
        (!(al_is_null(al_get(smap, al_sym("__xat_any_trait"))))))) {
      (void)(xae_xat_audit_form(expr, AlMap{}, smap, nullptr));
    } else {
      (void)("");
    }
    return xae_eval_nt(expr, nullptr, genv);
  }
}

/// True for an exact borrow head name (lowercased), never a prefix: `&rest` and `&open` are not borrows.
[[nodiscard]] bool xae_t18c_bor_head_p(std::string s) {
  return (al_equal(s, "&vec") ||
    al_equal(s, "&map") ||
    al_equal(s, "&record") ||
    al_equal(s, "&strbuf") ||
    al_equal(s, "&i64-vec") ||
    al_equal(s, "&f64-vec") ||
    al_equal(s, "&f32-vec") ||
    al_equal(s, "&i32-vec") ||
    al_equal(s, "&u8-vec"));
}

/// The base type of a borrow type (`(&vec T)` -> `(vec T)`, `&strbuf` -> `strbuf`); any other type unchanged.
[[nodiscard]] AlVal xae_t18c_erase_type(auto ty) {
  if (al_is_sym(ty) && (!al_is_null(ty)) && xae_t18c_bor_head_p(al_string_downcase(al_str(ty)))) {
    return al_sym(al_sub(al_str(ty), int64_t{1}, al_len(al_str(ty))));
  } else if (al_is_pair(ty) &&
    al_is_sym(al_head(ty)) &&
    (!al_is_null(al_head(ty))) &&
    xae_t18c_bor_head_p(al_string_downcase(al_str(al_head(ty))))) {
    return al_cons(al_sym(al_sub(al_str(al_head(ty)), int64_t{1}, al_len(al_str(al_head(ty))))), al_tail(ty));
  } else {
    return ty;
  }
}

/// A parameter list with the top-level type of every `(name Type ...)` parameter erased.
[[nodiscard]] AlVal xae_t18c_erase_params(auto ps, auto acc) {
  if (!al_is_pair(ps)) {
    return xae_rev_append_tail(acc, ps);
  } else {
    const auto p = al_head(ps);
    return xae_t18c_erase_params(
      al_tail(ps),
      al_cons(al_if((al_is_pair(p) && al_is_pair(al_tail(p))), [&]() { return al_cons(al_head(p), al_cons(xae_t18c_erase_type(al_head(al_tail(p))), al_tail(al_tail(p)))); }, [&]() { return p; }), acc)
    );
  }
}

/// Reverses `acc` in front of an (improper) tail.
[[nodiscard]] AlVal xae_rev_append_tail(auto acc, auto tail) {
  if (al_is_null(acc)) {
    return tail;
  } else {
    return xae_rev_append_tail(al_tail(acc), al_cons(al_head(acc), tail));
  }
}

/// One top-level form with borrow parameter types erased: a `def` / `def-` (or long-form alias) has its parameter list
/// rewritten, a `(module ...)` has its body rewritten, anything else is unchanged.
[[nodiscard]] AlVal xae_t18c_erase_form(auto f) {
  if (!(al_is_pair(f) &&
    al_is_sym(al_head(f)) &&
    (!al_is_null(al_head(f))) &&
    al_is_pair(al_tail(f)))) {
    return f;
  } else {
    const auto h = al_string_downcase(al_str(al_head(f)));
    if ((al_equal(h, "def") ||
        al_equal(h, "def-") ||
        al_equal(h, "defun") ||
        al_equal(h, "defun-local")) &&
      al_is_pair(al_tail(al_tail(f)))) {
      return al_cons(al_head(f), al_cons(al_head(al_tail(f)), al_cons(xae_t18c_erase_params(al_head(al_tail(al_tail(f))), nullptr), al_tail(al_tail(al_tail(f))))));
    } else if (al_equal(h, "module")) {
      return al_cons(al_head(f), al_cons(al_head(al_tail(f)), xae_t18c_erase_forms(al_tail(al_tail(f)), nullptr)));
    } else {
      return f;
    }
  }
}

/// Every top-level form with borrow parameter types erased (`xae-eval-program` runs it first).
[[nodiscard]] AlVal xae_t18c_erase_forms(auto forms, auto acc) {
  if (!al_is_pair(forms)) {
    return xae_rev_append_tail(acc, forms);
  } else {
    return xae_t18c_erase_forms(al_tail(forms), al_cons(xae_t18c_erase_form(al_head(forms)), acc));
  }
}

/// Wave-T18 evaluator suite ("t18c"): `&` borrow parameters (top level, `def-`, inside a module, `&record`) are
/// validated, erased and evaluated with value semantics, including a lent value read after an update of its owner.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_test_t18c() {
  return xae_assert_run(
    "t18c-borrow-params",
    "(def rd ((v (&vec i64)) (s &strbuf) (m (&map str i64)) (p &i64-vec)) -> i64\n         (+ (len v) (+ (strbuf-len s) (+ (map-get-or m \"k\" 0) (i64-vec-ref p 0)))))\n       (def- two ((a (&vec i64)) (b (&vec i64))) -> i64 (+ (len a) (len b)))\n       (module mb (export run) (def run ((r (&record (:a i64)))) -> i64 (get r ':a)))\n       (import mb :as m)\n       (let* ((v (vec 1 2 3)) (n (rd v (strbuf-push-str! (strbuf-new 4) \"ab\") (map \"k\" 5) (i64-vec-make 2 7)))\n              (w (vec-set v 0 9)))\n         (list n (two v w) (at v 0) (at w 0) (m/run (map ':a 4))))",
    al_list(int64_t{17}, int64_t{6}, int64_t{1}, int64_t{9}, int64_t{4}),
    xae_make_env()
  );
}

