// [Alien pure view (cpp) | 129 fns, 0 structs | 0 effectful]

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
template <typename C, typename D> inline auto al_list_head_or(const C& xs, const D& d) {
  using DC = std::decay_t<C>;
  if constexpr (requires { xs.front(); xs.empty(); } && !std::is_same_v<DC, std::string>) {
    using E = typename DC::value_type;
    return xs.empty() ? static_cast<E>(d) : xs.front();
  } else { (void)xs; return AlVal(d); }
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
inline std::string al_format_sexp(const AlVal&) { return {}; }
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
}
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}

[[nodiscard]] AlVal xal_ta_expand_expr_list(auto xs, auto amap, auto subst, auto depth, auto acc);
[[nodiscard]] AlVal xal_ta_expand_expr(auto expr, auto amap, auto subst, auto depth);
[[nodiscard]] AlVal xal_collect_tylist_deps(auto tys, auto self_name, auto tmap, auto acc);
[[nodiscard]] AlVal xal_pure_int_expr_p(auto expr, auto vars);
[[nodiscard]] AlVal xal_emit_datum(auto d);

/// Expands type aliases in one type expression with a shared step/node budget, rejecting cycles, arity errors, and DoS blowups.
[[nodiscard]] AlVal xal_ta_expand_type_budget(auto ty, auto taenv, auto subst, auto active, auto depth, auto budget) {
  const auto amap = al_if(al_is_pair(taenv), [&]() { return al_head(taenv); }, [&]() { return taenv; });
  const auto tmap = al_if(al_is_pair(taenv), [&]() { return al_tail(taenv); }, [&]() { return nullptr; });
  if (budget <= int64_t{0}) {
    return al_cons(nullptr, "Type error: type alias expansion limit exceeded");
  } else if (depth <= int64_t{0}) {
    return al_cons(nullptr, "Type error: type alias expansion depth exceeded");
  } else if (al_is_null(ty)) {
    return al_cons(true, al_cons(nullptr, al_fx_sub(budget, int64_t{1})));
  } else if (al_is_sym(ty)) {
    const auto b1 = al_fx_sub(budget, int64_t{1});
    if ((!al_is_null(subst)) && al_has(subst, ty)) {
      const auto val = al_get(subst, ty);
      const auto b2 = xal_ta_charge_size(al_list(val), b1);
      if (b2 < int64_t{0}) {
        return al_cons(nullptr, "Type error: type alias expansion limit exceeded");
      } else {
        return al_cons(true, al_cons(val, b2));
      }
    } else if ((!al_is_null(amap)) && al_has(amap, ty)) {
      const auto arec = al_get(amap, ty);
      const auto atps = al_at_c<1>(arec);
      const auto atarget = al_at_c<2>(arec);
      if (!al_is_null(atps)) {
        return al_cons(nullptr, al_cat("Type error: type alias ", al_str(ty), " expects ", al_str(xal_proper_list_len(atps)), " type arguments, got 0"));
      } else if (al_has(active, ty)) {
        return al_cons(nullptr, al_cat("Type error: cyclic type alias involving ", al_str(ty)));
      } else {
        return xal_ta_expand_type_budget(
          atarget,
          taenv,
          AlMap{},
          al_put(active, ty, true),
          al_fx_sub(depth, int64_t{1}),
          b1
        );
      }
    } else {
      return al_cons(true, al_cons(ty, b1));
    }
  } else if (al_is_pair(ty) &&
    al_truthy(xal_proper_list_p(ty)) &&
    al_is_sym(al_head(ty)) &&
    (!al_is_null(al_head(ty))) &&
    (!(al_truthy(xaln_tag_p(ty, true))))) {
    const auto hd = al_head(ty);
    const auto args = al_tail(ty);
    const auto n = xal_proper_list_len(args);
    const auto s = xal_unbang_type_str(hd);
    const auto b1 = al_fx_sub(budget, int64_t{1});
    if (al_eq(hd, al_sym("quote")) || al_truthy(xal_t18_ctr_type_p(ty))) {
      return al_cons(true, al_cons(ty, b1));
    } else if (al_truthy(xal_t14_ref_type_p(ty))) {
      return xal_let_ok(
        (er(xal_ta_expand_type_budget(al_head(al_tail(ty)), taenv, subst, active, depth, b1)))(),
        al_cons(true, al_cons(al_cons(hd, al_cons(al_head(er), al_tail(al_tail(ty)))), al_tail(er)))
      );
    } else if (al_equal(s, "?")) {
      if (!(n == int64_t{1})) {
        return al_cons(nullptr, al_cat("Type error: nullable type ? expects 1 type argument, got ", al_str(n)));
      } else {
        return xal_let_ok(
          (er(xal_ta_expand_type_budget(al_head(args), taenv, subst, active, depth, b1)))(),
          al_cons(true, al_cons(xal_ta_make_opt(al_head(er)), al_tail(er)))
        );
      }
    } else if (al_equal(s, "pid")) {
      if (!(n == int64_t{1})) {
        return al_cons(nullptr, al_cat("Type error: pid type expects 1 type argument, got ", al_str(n)));
      } else {
        return xal_let_ok(
          (er(xal_ta_expand_type_budget(al_head(args), taenv, subst, active, depth, b1)))(),
          al_cons(true, al_cons(al_list(al_sym("pid"), al_head(er)), al_tail(er)))
        );
      }
    } else if (al_equal(s, "or")) {
      if (n < int64_t{2}) {
        return al_cons(nullptr, al_cat("Type error: union type or expects at least 2 type arguments, got ", al_str(n)));
      } else {
        return xal_let_ok(
          (eargs(xal_ta_expand_type_list_budget(args, taenv, subst, active, depth, b1, nullptr)))(flat(xal_ta_flatten_or(al_head(eargs), nullptr, nullptr))),
          [&]() -> AlVal {
            const auto has_nil = al_head(flat);
            const auto mems = al_tail(flat);
            if (al_is_null(mems)) {
              return al_cons(nullptr, "Type error: union type or cannot contain only nil");
            } else if (al_truthy(has_nil)) {
              if (al_is_null(al_tail(mems))) {
                return al_cons(true, al_cons(xal_ta_make_opt(al_head(mems)), al_tail(eargs)));
              } else {
                return al_cons(true, al_cons(al_list(al_sym("?"), al_cons(al_sym("or"), mems)), al_tail(eargs)));
              }
            } else if (al_is_null(al_tail(mems))) {
              return al_cons(true, al_cons(al_head(mems), al_tail(eargs)));
            } else {
              return al_cons(true, al_cons(al_cons(al_sym("or"), mems), al_tail(eargs)));
            }
          }()
        );
      }
    } else if (al_equal(s, "tuple")) {
      if (n < int64_t{1}) {
        return al_cons(nullptr, "Type error: tuple type expects at least 1 type argument");
      } else {
        return xal_let_ok(
          (eargs(xal_ta_expand_type_list_budget(args, taenv, subst, active, depth, b1, nullptr)))(),
          al_cons(true, al_cons(al_cons(hd, al_head(eargs)), al_tail(eargs)))
        );
      }
    } else if (al_equal(s, "values")) {
      if (n < int64_t{1}) {
        return al_cons(nullptr, "Type error: values type expects at least 1 type argument");
      } else {
        return xal_let_ok(
          (eargs(xal_ta_expand_type_list_budget(args, taenv, subst, active, depth, b1, nullptr)))(),
          al_cons(true, al_cons(al_cons(hd, al_head(eargs)), al_tail(eargs)))
        );
      }
    } else if (al_equal(s, "future")) {
      if (!(n == int64_t{1})) {
        return al_cons(nullptr, al_cat("Type error: future type expects 1 type argument, got ", al_str(n)));
      } else {
        return xal_let_ok(
          (er(xal_ta_expand_type_budget(al_head(args), taenv, subst, active, depth, b1)))(),
          al_cons(true, al_cons(al_list(hd, al_head(er)), al_tail(er)))
        );
      }
    } else if (al_equal(s, "fn") || al_equal(s, "function")) {
      if (((n == int64_t{2}) || (n == int64_t{3})) && al_truthy(xal_proper_list_p(al_head(args)))) {
        return xal_let_ok(
          (ep(xal_ta_expand_type_list_budget(al_head(args), taenv, subst, active, depth, b1, nullptr)))(er(
            xal_ta_expand_type_budget(
              al_head(al_tail(args)),
              taenv,
              subst,
              active,
              depth,
              al_tail(ep)
            )
          )),
          [&]() -> AlVal {
            if (n == int64_t{2}) {
              return al_cons(true, al_cons(al_list(hd, al_head(ep), al_head(er)), al_tail(er)));
            } else {
              const auto se = xal_ta_subst_eff(al_nth(int64_t{2}, args), subst);
              const auto b2 = xal_ta_charge_size(al_list(se), al_tail(er));
              if (b2 < int64_t{0}) {
                return al_cons(nullptr, "Type error: type alias expansion limit exceeded");
              } else {
                return al_cons(true, al_cons(al_list(hd, al_head(ep), al_head(er), se), b2));
              }
            }
          }()
        );
      } else {
        return al_cons(nullptr, al_cat("Type error: malformed function type ", al_format_sexp(ty)));
      }
    } else if ((!al_is_null(subst)) && al_has(subst, hd)) {
      return al_cons(nullptr, al_cat("Type error: type parameter ", al_str(hd), " cannot take type arguments"));
    } else if ((!al_is_null(amap)) && al_has(amap, hd)) {
      const auto arec = al_get(amap, hd);
      const auto atps = al_at_c<1>(arec);
      const auto atarget = al_at_c<2>(arec);
      const auto expected = xal_proper_list_len(atps);
      if (expected == int64_t{0}) {
        return al_cons(nullptr, al_cat("Type error: type alias ", al_str(hd), " takes no type arguments"));
      } else if (!(n == expected)) {
        return al_cons(nullptr, al_cat("Type error: type alias ", al_str(hd), " expects ", al_str(expected), " type arguments, got ", al_str(n)));
      } else if (al_has(active, hd)) {
        return al_cons(nullptr, al_cat("Type error: cyclic type alias involving ", al_str(hd)));
      } else {
        return xal_let_ok(
          (eargs(
            xal_ta_expand_app_args_budget(
              args,
              xal_tmap_entry_from_params(atps),
              taenv,
              subst,
              active,
              al_fx_sub(depth, int64_t{1}),
              b1,
              nullptr
            )
          ))(),
          [&]() -> AlVal {
            const auto subst2 = xal_ta_bind_subst(atps, al_head(eargs), AlMap{});
            return xal_ta_expand_type_budget(
              atarget,
              taenv,
              subst2,
              al_put(active, hd, true),
              al_fx_sub(depth, int64_t{1}),
              al_tail(eargs)
            );
          }()
        );
      }
    } else {
      const auto ent = al_if(al_is_null(tmap), [&]() { return nullptr; }, [&]() { return al_get(tmap, hd); });
      if (al_is_pair(ent) && (n == xal_proper_list_len(ent))) {
        return xal_let_ok(
          (eargs(xal_ta_expand_app_args_budget(args, ent, taenv, subst, active, depth, b1, nullptr)))(),
          al_cons(true, al_cons(al_cons(hd, xal_t14_store_adt_args(hd, al_head(eargs), amap)), al_tail(eargs)))
        );
      } else {
        return xal_let_ok(
          (eargs(xal_ta_expand_type_list_budget(args, taenv, subst, active, depth, b1, nullptr)))(),
          al_cons(true, al_cons(al_cons(hd, al_head(eargs)), al_tail(eargs)))
        );
      }
    }
  } else {
    return al_cons(true, al_cons(ty, al_fx_sub(budget, int64_t{1})));
  }
}

/// Expands type aliases in one type expression under a fresh 4096-node expansion budget.
[[nodiscard]] AlVal xal_ta_expand_type(auto ty, auto amap, auto subst, auto active, auto depth) {
  return xal_let_ok(
    (r(xal_ta_expand_type_budget(ty, amap, subst, active, depth, int64_t{4096})))(),
    al_cons(true, al_head(r))
  );
}

/// Expands type aliases across parameter annotations and refinement predicates of a function or lambda header.
[[nodiscard]] AlVal xal_ta_expand_params(auto ps, auto amap, auto subst, auto depth, auto acc) {
  if (al_is_null(ps)) {
    return al_cons(true, al_reverse(acc));
  } else if (!al_is_pair(ps)) {
    return al_cons(true, xal_append_fast(al_reverse(acc), ps));
  } else {
    const auto p = al_head(ps);
    if (al_is_pair(p) &&
      al_truthy(xal_proper_list_p(p)) &&
      (xal_proper_list_len(p) == int64_t{2}) &&
      al_is_sym(al_head(p))) {
      return xal_let_ok(
        (et(xal_ta_expand_type(al_head(al_tail(p)), amap, subst, AlMap{}, depth)))(),
        xal_ta_expand_params(
          al_tail(ps),
          amap,
          subst,
          depth,
          al_cons(al_list(al_head(p), et), acc)
        )
      );
    } else if (al_is_pair(p) &&
      al_truthy(xal_proper_list_p(p)) &&
      (xal_proper_list_len(p) == int64_t{3}) &&
      al_is_sym(al_head(p))) {
      return xal_let_ok(
        (et(xal_ta_expand_type(al_head(al_tail(p)), amap, subst, AlMap{}, depth)))(ep(xal_ta_expand_expr(al_nth(int64_t{2}, p), amap, subst, depth))),
        xal_ta_expand_params(
          al_tail(ps),
          amap,
          subst,
          depth,
          al_cons(al_list(al_head(p), et, ep), acc)
        )
      );
    } else {
      return xal_ta_expand_params(al_tail(ps), amap, subst, depth, al_cons(p, acc));
    }
  }
}

/// Expands type aliases inside typed `let`/`let*`/`par-let` bindings and their initializer expressions.
[[nodiscard]] AlVal xal_ta_expand_let_binds(auto bnds, auto amap, auto subst, auto depth, auto acc) {
  if (al_is_null(bnds)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto b = al_head(bnds);
    if (al_is_pair(b) && al_truthy(xal_proper_list_p(b)) && (xal_proper_list_len(b) == int64_t{2})) {
      const auto lhs = al_head(b);
      const auto rhs = al_head(al_tail(b));
      return xal_let_ok(
        (elhs(
          [&]() -> AlVal {
            if (al_is_pair(lhs) &&
              al_truthy(xal_proper_list_p(lhs)) &&
              (xal_proper_list_len(lhs) == int64_t{2}) &&
              al_is_sym(al_head(lhs))) {
              return xal_let_ok(
                (et(xal_ta_expand_type(al_head(al_tail(lhs)), amap, subst, AlMap{}, depth)))(),
                al_cons(true, al_list(al_head(lhs), et))
              );
            } else {
              return al_cons(true, lhs);
            }
          }()
        ))(erhs(xal_ta_expand_expr(rhs, amap, subst, depth))),
        xal_ta_expand_let_binds(
          al_tail(bnds),
          amap,
          subst,
          depth,
          al_cons(al_list(elhs, erhs), acc)
        )
      );
    } else {
      return xal_ta_expand_let_binds(al_tail(bnds), amap, subst, depth, al_cons(b, acc));
    }
  }
}

/// Expands type aliases inside typed `bind`/`mv-let` binder lists while leaving bare variable symbols intact.
[[nodiscard]] AlVal xal_ta_expand_mv_binders(auto bnds, auto amap, auto subst, auto depth, auto acc) {
  if (al_is_null(bnds)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto b = al_head(bnds);
    if (al_is_pair(b) &&
      al_truthy(xal_proper_list_p(b)) &&
      (xal_proper_list_len(b) == int64_t{2}) &&
      al_is_sym(al_head(b))) {
      return xal_let_ok(
        (et(xal_ta_expand_type(al_head(al_tail(b)), amap, subst, AlMap{}, depth)))(),
        xal_ta_expand_mv_binders(
          al_tail(bnds),
          amap,
          subst,
          depth,
          al_cons(al_list(al_head(b), et), acc)
        )
      );
    } else {
      return xal_ta_expand_mv_binders(al_tail(bnds), amap, subst, depth, al_cons(b, acc));
    }
  }
}

/// Expands type annotations nested inside `cond` clause tests and bodies.
[[nodiscard]] AlVal xal_ta_expand_cond_cls(auto cls, auto amap, auto subst, auto depth, auto acc) {
  if (al_is_null(cls)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto cl = al_head(cls);
    if (al_is_pair(cl) && al_truthy(xal_proper_list_p(cl))) {
      return xal_let_ok(
        (ecl(xal_ta_expand_expr_list(cl, amap, subst, depth, nullptr)))(),
        xal_ta_expand_cond_cls(al_tail(cls), amap, subst, depth, al_cons(ecl, acc))
      );
    } else {
      return xal_ta_expand_cond_cls(al_tail(cls), amap, subst, depth, al_cons(cl, acc));
    }
  }
}

/// Expands type annotations nested inside `case` clause bodies while leaving datum keys intact.
[[nodiscard]] AlVal xal_ta_expand_case_cls(auto cls, auto amap, auto subst, auto depth, auto acc) {
  if (al_is_null(cls)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto cl = al_head(cls);
    if (al_is_pair(cl) && al_truthy(xal_proper_list_p(cl)) && al_is_pair(al_tail(cl))) {
      return xal_let_ok(
        (eb(xal_ta_expand_expr_list(al_tail(cl), amap, subst, depth, nullptr)))(),
        xal_ta_expand_case_cls(
          al_tail(cls),
          amap,
          subst,
          depth,
          al_cons(al_cons(al_head(cl), eb), acc)
        )
      );
    } else {
      return xal_ta_expand_case_cls(al_tail(cls), amap, subst, depth, al_cons(cl, acc));
    }
  }
}

/// Expands type annotations nested inside `match` `:when` guards and arm bodies while preserving patterns.
[[nodiscard]] AlVal xal_ta_expand_match_cls(auto cls, auto amap, auto subst, auto depth, auto acc) {
  if (al_is_null(cls)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto cl = al_head(cls);
    const auto sr = xal_split_match_clause(cl);
    if (al_is_null(al_at_c<0>(sr))) {
      return xal_ta_expand_match_cls(al_tail(cls), amap, subst, depth, al_cons(cl, acc));
    } else {
      const auto pat = al_at_c<1>(sr);
      const auto hasg = al_at_c<2>(sr);
      const auto guard = al_at_c<3>(sr);
      const auto body = al_at_c<4>(sr);
      return xal_let_ok(
        (eg(al_if(al_truthy(hasg), [&]() { return xal_ta_expand_expr(guard, amap, subst, depth); }, [&]() { return al_cons(true, nullptr); })))(eb(xal_ta_expand_expr_list(body, amap, subst, depth, nullptr))),
        [&]() -> AlVal {
          const auto ncl = al_if(al_truthy(hasg), [&]() { return al_cons(pat, al_cons(al_sym(":when"), al_cons(eg, eb))); }, [&]() { return al_cons(pat, eb); });
          return xal_ta_expand_match_cls(al_tail(cls), amap, subst, depth, al_cons(ncl, acc));
        }()
      );
    }
  }
}

/// Expands type aliases across a list of expressions.
[[nodiscard]] AlVal xal_ta_expand_expr_list(auto xs, auto amap, auto subst, auto depth, auto acc) {
  if (al_is_null(xs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    return xal_let_ok(
      (ex(xal_ta_expand_expr(al_head(xs), amap, subst, depth)))(),
      xal_ta_expand_expr_list(al_tail(xs), amap, subst, depth, al_cons(ex, acc))
    );
  }
}

/// Recursively expands type aliases inside typed `let`/`lambda` annotations within an expression without altering quoted datums.
[[nodiscard]] AlVal xal_ta_expand_expr(auto expr, auto amap, auto subst, auto depth) {
  if ((!al_is_pair(expr)) || (!al_truthy(xal_proper_list_p(expr)))) {
    return al_cons(true, expr);
  } else if (!al_is_sym(al_head(expr))) {
    return xal_ta_expand_expr_list(expr, amap, subst, depth, nullptr);
  } else {
    const auto hd = al_head(expr);
    const auto args = al_tail(expr);
    if (al_eq(hd, al_sym("quote")) || al_eq(hd, al_sym("__xa_vec_lit"))) {
      return al_cons(true, expr);
    } else if ((al_eq(hd, al_sym("let")) || al_eq(hd, al_sym("let*")) || al_eq(hd, al_sym("par-let"))) &&
      al_is_pair(args) &&
      al_truthy(xal_proper_list_p(al_head(args)))) {
      return xal_let_ok(
        (eb(xal_ta_expand_let_binds(al_head(args), amap, subst, depth, nullptr)))(ebd(xal_ta_expand_expr_list(al_tail(args), amap, subst, depth, nullptr))),
        al_cons(true, al_cons(hd, al_cons(eb, ebd)))
      );
    } else if ((al_eq(hd, al_sym("mv-let")) || al_eq(hd, al_sym("bind"))) &&
      al_is_pair(args) &&
      al_is_pair(al_tail(args))) {
      return xal_let_ok(
        (eb(al_if(al_truthy(xal_proper_list_p(al_head(args))), [&]() { return xal_ta_expand_mv_binders(al_head(args), amap, subst, depth, nullptr); }, [&]() { return al_cons(true, al_head(args)); })))(ep(xal_ta_expand_expr(al_head(al_tail(args)), amap, subst, depth)), ebd(xal_ta_expand_expr_list(al_tail(al_tail(args)), amap, subst, depth, nullptr))),
        al_cons(true, al_cons(hd, al_cons(eb, al_cons(ep, ebd))))
      );
    } else if (al_eq(hd, al_sym("lambda")) &&
      al_is_pair(args) &&
      al_truthy(xal_proper_list_p(al_head(args)))) {
      return xal_let_ok(
        (ep(xal_ta_expand_params(al_head(args), amap, subst, depth, nullptr)))(),
        [&]() -> AlVal {
          const auto rest = al_tail(args);
          if (al_is_pair(rest) &&
            al_truthy(xal_arrow_sym_p(al_head(rest))) &&
            al_is_pair(al_tail(rest)) &&
            al_is_pair(al_tail(al_tail(rest)))) {
            return xal_let_ok(
              (ert(xal_ta_expand_type(al_head(al_tail(rest)), amap, subst, AlMap{}, depth)))(ebd(xal_ta_expand_expr_list(al_tail(al_tail(rest)), amap, subst, depth, nullptr))),
              al_cons(true, al_cons(hd, al_cons(ep, al_cons(al_head(rest), al_cons(ert, ebd)))))
            );
          } else {
            return xal_let_ok(
              (ebd(xal_ta_expand_expr_list(rest, amap, subst, depth, nullptr)))(),
              al_cons(true, al_cons(hd, al_cons(ep, ebd)))
            );
          }
        }()
      );
    } else if (al_eq(hd, al_sym("cond"))) {
      return xal_let_ok(
        (ec(xal_ta_expand_cond_cls(args, amap, subst, depth, nullptr)))(),
        al_cons(true, al_cons(hd, ec))
      );
    } else if (al_eq(hd, al_sym("case")) && al_is_pair(args)) {
      return xal_let_ok(
        (es(xal_ta_expand_expr(al_head(args), amap, subst, depth)))(ec(xal_ta_expand_case_cls(al_tail(args), amap, subst, depth, nullptr))),
        al_cons(true, al_cons(hd, al_cons(es, ec)))
      );
    } else if (al_eq(hd, al_sym("match")) && al_is_pair(args)) {
      return xal_let_ok(
        (es(xal_ta_expand_expr(al_head(args), amap, subst, depth)))(ec(xal_ta_expand_match_cls(al_tail(args), amap, subst, depth, nullptr))),
        al_cons(true, al_cons(hd, al_cons(es, ec)))
      );
    } else {
      return xal_let_ok(
        (ea(xal_ta_expand_expr_list(args, amap, subst, depth, nullptr)))(),
        al_cons(true, al_cons(hd, ea))
      );
    }
  }
}

/// Expands type aliases across field type annotations of a `struct` or `data` variant.
[[nodiscard]] AlVal xal_ta_expand_struct_fields(auto fields, auto amap, auto subst, auto depth, auto acc) {
  if (al_is_null(fields)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto fld = al_head(fields);
    if (al_is_pair(fld) &&
      al_truthy(xal_proper_list_p(fld)) &&
      (xal_proper_list_len(fld) == int64_t{2}) &&
      al_is_sym(al_head(fld))) {
      return xal_let_ok(
        (et(xal_ta_expand_type(al_head(al_tail(fld)), amap, subst, AlMap{}, depth)))(),
        xal_ta_expand_struct_fields(
          al_tail(fields),
          amap,
          subst,
          depth,
          al_cons(al_list(al_head(fld), et), acc)
        )
      );
    } else {
      return xal_ta_expand_struct_fields(al_tail(fields), amap, subst, depth, al_cons(fld, acc));
    }
  }
}

/// Expands type aliases across all variant field types of a `data` declaration.
[[nodiscard]] AlVal xal_ta_expand_data_vars(auto vs, auto amap, auto subst, auto depth, auto acc) {
  if (al_is_null(vs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto v = al_head(vs);
    if (al_is_pair(v) && al_truthy(xal_proper_list_p(v)) && al_is_sym(al_head(v))) {
      return xal_let_ok(
        (ef(xal_ta_expand_struct_fields(al_tail(v), amap, subst, depth, nullptr)))(),
        xal_ta_expand_data_vars(
          al_tail(vs),
          amap,
          subst,
          depth,
          al_cons(al_cons(al_head(v), ef), acc)
        )
      );
    } else {
      return xal_ta_expand_data_vars(al_tail(vs), amap, subst, depth, al_cons(v, acc));
    }
  }
}

/// Pre-scans top-level forms to validate `def`/`type` headers and index type aliases, `struct`/`data` param kinds, and Wave 1 tparams.
[[nodiscard]] AlVal xal_ta_collect_loop(auto forms, auto amap, auto aorder, auto base_tmap, auto all_tmap, auto sd_tparams) {
  if (al_is_null(forms)) {
    return al_cons(true, std::vector<AlVal>{
      amap,
      al_reverse(aorder),
      base_tmap,
      all_tmap,
      xal_tmap_with_tparams(all_tmap, sd_tparams),
    });
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && al_is_sym(al_head(f)) && (!al_is_null(al_head(f)))) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if (al_equal(hn, "type")) {
        if (!(al_truthy(xal_proper_list_p(f)) && (xal_proper_list_len(f) == int64_t{3}))) {
          return al_cons(nullptr, "Type error: malformed type alias (expected (type Name Target) or (type (Name tp1 ...) Target))");
        } else {
          return xal_let_ok(
            hr(xal_parse_type_alias_header_checked(al_head(al_tail(f))))(),
            [&]() -> AlVal {
              const auto aname = al_at_c<0>(hr);
              const auto all_ps = al_at_c<1>(hr);
              const auto vtps = al_at_c<2>(hr);
              const auto eps = al_at_c<3>(hr);
              const auto ar = xal_tmap_entry_from_params(all_ps);
              if (al_has(amap, aname)) {
                return al_cons(nullptr, al_cat("Type error: duplicate type alias ", al_str(aname)));
              } else if (al_has(base_tmap, aname)) {
                return al_cons(nullptr, al_cat("Type error: type alias ", al_str(aname), " conflicts with type declaration"));
              } else {
                return xal_ta_collect_loop(
                  al_tail(forms),
                  al_put(amap, aname, std::vector<AlVal>{aname, all_ps, al_nth(int64_t{2}, f), vtps, eps}),
                  al_cons(aname, aorder),
                  base_tmap,
                  al_put(all_tmap, aname, ar),
                  sd_tparams
                );
              }
            }()
          );
        }
      } else if (al_equal(hn, "struct") || al_equal(hn, "defstruct") || al_equal(hn, "data")) {
        if (al_truthy(xal_proper_list_p(f)) && (xal_proper_list_len(f) >= int64_t{2})) {
          const auto hdr = xal_parse_type_header(al_head(al_tail(f)));
          if (al_is_null(hdr)) {
            return al_cons(nullptr, al_cat("Type error: invalid ", hn, " header ", al_format_sexp(al_head(al_tail(f)))));
          } else {
            const auto tn = al_at_c<0>(hdr);
            const auto tps = al_at_c<2>(hdr);
            const auto ar = xal_tmap_entry_from_params(al_at_c<1>(hdr));
            if (al_has(amap, tn)) {
              return al_cons(nullptr, al_cat("Type error: type alias ", al_str(tn), " conflicts with type declaration"));
            } else {
              return xal_ta_collect_loop(
                al_tail(forms),
                amap,
                aorder,
                al_put(base_tmap, tn, ar),
                al_put(all_tmap, tn, ar),
                xal_rev_append(tps, sd_tparams)
              );
            }
          }
        } else {
          return xal_ta_collect_loop(al_tail(forms), amap, aorder, base_tmap, all_tmap, sd_tparams);
        }
      } else if (al_equal(hn, "def") ||
        al_equal(hn, "def-") ||
        al_equal(hn, "defun") ||
        al_equal(hn, "defun-local")) {
        if (al_truthy(xal_proper_list_p(f)) && (xal_proper_list_len(f) >= int64_t{2})) {
          return xal_let_ok(
            _hr(xal_parse_defun_header_checked(al_head(al_tail(f))))(),
            xal_ta_collect_loop(al_tail(forms), amap, aorder, base_tmap, all_tmap, sd_tparams)
          );
        } else {
          return xal_ta_collect_loop(al_tail(forms), amap, aorder, base_tmap, all_tmap, sd_tparams);
        }
      } else {
        return xal_ta_collect_loop(al_tail(forms), amap, aorder, base_tmap, all_tmap, sd_tparams);
      }
    } else {
      return xal_ta_collect_loop(al_tail(forms), amap, aorder, base_tmap, all_tmap, sd_tparams);
    }
  }
}

/// Validates every declared type alias for direct/mutual cycles, arity errors, undeclared effect vars, and well-formed expanded targets.
[[nodiscard]] AlVal xal_ta_validate_all(auto aorder, auto amap, auto base_tmap, auto all_tmap) {
  if (al_is_null(aorder)) {
    return al_cons(true, nullptr);
  } else {
    const auto aname = al_head(aorder);
    const auto arec = al_get(amap, aname);
    const auto all_ps = al_at_c<1>(arec);
    const auto atarget = al_at_c<2>(arec);
    const auto vtps = al_at_c<3>(arec);
    const auto eps = al_at_c<4>(arec);
    const auto epset = al_if(al_is_null(eps), [&]() { return nullptr; }, [&]() { return xal_mod_str_list_to_map(eps, AlMap{}); });
    const auto id_subst = xal_ta_id_subst(all_ps, AlMap{});
    const auto taenv = al_cons(amap, all_tmap);
    return xal_let_ok(
      (et(xal_ta_expand_type(atarget, taenv, id_subst, al_put(AlMap{}, aname, true), int64_t{64})))(),
      [&]() -> AlVal {
        if ((!al_is_null(et)) &&
          (!(al_eq(et, true))) &&
          (!(al_eq(et, al_sym("_")))) &&
          al_truthy(xal_type_expr_p_with_eff(
            et,
            xal_tmap_with_tparams(base_tmap, vtps),
            epset,
            true,
            nullptr
          ))) {
          return xal_ta_validate_all(al_tail(aorder), amap, base_tmap, all_tmap);
        } else {
          return al_cons(nullptr, al_cat("Type error: invalid target type in type alias ", al_str(aname)));
        }
      }()
    );
  }
}

/// Rewrites all top-level declarations and expressions with type aliases expanded, dropping `(type ...)` forms.
[[nodiscard]] AlVal xal_ta_rw_forms_loop(auto forms, auto amap, auto all_tmap, auto wave1_tmap, auto acc) {
  if (al_is_null(forms)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto f = al_head(forms);
    const auto taenv = al_cons(amap, all_tmap);
    if (al_is_pair(f) &&
      al_truthy(xal_proper_list_p(f)) &&
      al_is_sym(al_head(f)) &&
      (!al_is_null(al_head(f)))) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if (al_equal(hn, "type")) {
        return xal_ta_rw_forms_loop(al_tail(forms), amap, all_tmap, wave1_tmap, acc);
      } else if (al_equal(hn, "export")) {
        return xal_ta_rw_forms_loop(al_tail(forms), amap, all_tmap, wave1_tmap, al_cons(f, acc));
      } else if (al_equal(hn, "struct") || al_equal(hn, "defstruct")) {
        const auto hdr = al_if(al_is_pair(al_tail(f)), [&]() { return xal_parse_type_header(al_head(al_tail(f))); }, [&]() { return nullptr; });
        if (al_is_null(hdr)) {
          return xal_ta_rw_forms_loop(al_tail(forms), amap, all_tmap, wave1_tmap, al_cons(f, acc));
        } else {
          const auto all_ps = al_at_c<1>(hdr);
          const auto tparams = al_at_c<2>(hdr);
          const auto subst = xal_ta_id_subst(all_ps, AlMap{});
          const auto fields = xal_defstruct_raw_fields_with(al_tail(al_tail(f)), all_tmap, tparams);
          return xal_let_ok(
            (ef(xal_ta_expand_struct_fields(fields, taenv, subst, int64_t{64}, nullptr)))(),
            [&]() -> AlVal {
              const auto nf = al_if((al_is_pair(ef) && al_is_null(al_tail(ef)) && al_is_pair(al_head(ef))), [&]() { return al_list(al_head(f), al_head(al_tail(f)), ef); }, [&]() { return al_cons(al_head(f), al_cons(al_head(al_tail(f)), ef)); });
              return xal_ta_rw_forms_loop(al_tail(forms), amap, all_tmap, wave1_tmap, al_cons(nf, acc));
            }()
          );
        }
      } else if (al_equal(hn, "data")) {
        const auto hdr = al_if(al_is_pair(al_tail(f)), [&]() { return xal_parse_type_header(al_head(al_tail(f))); }, [&]() { return nullptr; });
        if (al_is_null(hdr)) {
          return xal_ta_rw_forms_loop(al_tail(forms), amap, all_tmap, wave1_tmap, al_cons(f, acc));
        } else {
          const auto subst = xal_ta_id_subst(al_at_c<1>(hdr), AlMap{});
          return xal_let_ok(
            (ev(xal_ta_expand_data_vars(al_tail(al_tail(f)), taenv, subst, int64_t{64}, nullptr)))(),
            xal_ta_rw_forms_loop(
              al_tail(forms),
              amap,
              all_tmap,
              wave1_tmap,
              al_cons(al_cons(al_sym("data"), al_cons(al_head(al_tail(f)), ev)), acc)
            )
          );
        }
      } else if (al_equal(hn, "def") ||
        al_equal(hn, "def-") ||
        al_equal(hn, "defun") ||
        al_equal(hn, "defun-local")) {
        if ((xal_proper_list_len(f) < int64_t{4}) ||
          (!(al_truthy(xal_proper_list_p(al_nth(int64_t{2}, f)))))) {
          return xal_ta_rw_forms_loop(al_tail(forms), amap, all_tmap, wave1_tmap, al_cons(f, acc));
        } else {
          return xal_let_ok(
            hr(xal_parse_defun_header_checked(al_head(al_tail(f))))(),
            [&]() -> AlVal {
              const auto tparams = al_at_c<1>(hr);
              const auto eparams = al_at_c<2>(hr);
              const auto epset = al_if(al_is_null(eparams), [&]() { return nullptr; }, [&]() { return xal_mod_str_list_to_map(eparams, AlMap{}); });
              const auto subst = xal_ta_id_subst(xal_append_fast(tparams, eparams), AlMap{});
              const auto tmap_fn = al_if(al_is_null(tparams), [&]() { return wave1_tmap; }, [&]() { return xal_tmap_with_tparams(all_tmap, tparams); });
              const auto res_is_tp = xal_tparams_has_name_p(tparams, "result");
              return xal_let_ok(
                (ep(xal_ta_expand_params(al_nth(int64_t{2}, f), taenv, subst, int64_t{64}, nullptr)))(),
                [&]() -> AlVal {
                  const auto sig = xal_mod_split_defun_sig(al_tail(al_tail(al_tail(f))));
                  const auto hasret = al_at_c<0>(sig);
                  const auto hascap = al_at_c<2>(sig);
                  const auto rawcap = al_at_c<3>(sig);
                  return xal_let_ok(
                    (er(
                      [&]() -> AlVal {
                        if (al_truthy(hasret)) {
                          const auto rr = xal_split_ret_refinement_in(al_at_c<1>(sig), tmap_fn, epset, res_is_tp);
                          const auto rt0 = al_head(rr);
                          const auto rp0 = al_tail(rr);
                          return xal_let_ok(
                            (ert(xal_ta_expand_type(rt0, taenv, subst, AlMap{}, int64_t{64})))(),
                            [&]() -> AlVal {
                              if (al_is_null(rp0)) {
                                return al_cons(true, ert);
                              } else {
                                return xal_let_ok(
                                  (erp(xal_ta_expand_expr(rp0, taenv, subst, int64_t{64})))(),
                                  al_cons(true, al_list(ert, erp))
                                );
                              }
                            }()
                          );
                        } else {
                          return al_cons(true, nullptr);
                        }
                      }()
                    ))(eb(xal_ta_expand_expr_list(al_at_c<4>(sig), taenv, subst, int64_t{64}, nullptr))),
                    [&]() -> AlVal {
                      const auto withcap = al_if(al_truthy(hascap), [&]() { return al_cons(rawcap, eb); }, [&]() { return eb; });
                      const auto nrest = al_if(al_truthy(hasret), [&]() { return al_cons(al_sym("->"), al_cons(er, withcap)); }, [&]() { return withcap; });
                      const auto nf = al_cons(al_head(f), al_cons(al_head(al_tail(f)), al_cons(ep, nrest)));
                      return xal_ta_rw_forms_loop(al_tail(forms), amap, all_tmap, wave1_tmap, al_cons(nf, acc));
                    }()
                  );
                }()
              );
            }()
          );
        }
      } else if (al_equal(hn, "law") || al_equal(hn, "bidi-law") || al_equal(hn, "verify-theorem")) {
        if (al_truthy(xal_law_form_valid_p(f))) {
          return xal_let_ok(
            (el(xal_ta_expand_expr(al_nth(int64_t{3}, f), taenv, AlMap{}, int64_t{64})))(er(xal_ta_expand_expr(al_nth(int64_t{4}, f), taenv, AlMap{}, int64_t{64}))),
            xal_ta_rw_forms_loop(
              al_tail(forms),
              amap,
              all_tmap,
              wave1_tmap,
              al_cons(al_list(al_head(f), al_head(al_tail(f)), al_nth(int64_t{2}, f), el, er), acc)
            )
          );
        } else {
          return xal_ta_rw_forms_loop(al_tail(forms), amap, all_tmap, wave1_tmap, al_cons(f, acc));
        }
      } else {
        return xal_let_ok(
          (ex(xal_ta_expand_expr(f, taenv, AlMap{}, int64_t{64})))(),
          xal_ta_rw_forms_loop(al_tail(forms), amap, all_tmap, wave1_tmap, al_cons(ex, acc))
        );
      }
    } else {
      return xal_ta_rw_forms_loop(al_tail(forms), amap, all_tmap, wave1_tmap, al_cons(f, acc));
    }
  }
}

/// Fast worklist scan checking whether a target symbol appears anywhere in a parsed form list.
[[nodiscard]] AlVal xal_has_sym_loop(auto stk, auto target) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto e = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_eq(e, target)) {
      return true;
    } else if (al_is_pair(e)) {
      return xal_has_sym_loop(al_cons(al_head(e), al_cons(al_tail(e), rem)), target);
    } else {
      return xal_has_sym_loop(rem, target);
    }
  }
}

/// Fast worklist scan checking whether `?`, `or`, or `pid` (case-insensitively) appears anywhere in a parsed form list.
[[nodiscard]] AlVal xal_has_norm_type_sym_loop(auto stk) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto e = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_eq(e, al_sym("?")) || al_eq(e, al_sym("or")) || al_eq(e, al_sym("pid"))) {
      return true;
    } else if (al_is_sym(e) && (!al_is_null(e)) && (!(al_eq(e, true)))) {
      const auto s = al_str(e);
      if ((al_len(s) <= int64_t{3}) &&
        al_truthy([&]() -> AlVal {
          const auto low = al_string_downcase(s);
          return (al_equal(low, "or") || al_equal(low, "pid"));
        }())) {
        return true;
      } else {
        return xal_has_norm_type_sym_loop(rem);
      }
    } else if (al_is_pair(e)) {
      return xal_has_norm_type_sym_loop(al_cons(al_head(e), al_cons(al_tail(e), rem)));
    } else {
      return xal_has_norm_type_sym_loop(rem);
    }
  }
}

/// Validates function type-parameter headers, expands `(type ...)` aliases, and normalizes `(? (? T))`, `(or ...)`, and `(pid M)` before purity/type checks.
[[nodiscard]] AlVal xal_expand_type_aliases(auto forms) {
  return xal_let_ok(
    (col(xal_ta_collect_loop(forms, AlMap{}, nullptr, AlMap{}, AlMap{}, nullptr)))(),
    [&]() -> AlVal {
      const auto amap = al_put(al_at_c<0>(col), int64_t{0}, xal_t14_data_names(forms, AlMap{}));
      const auto aorder = al_at_c<1>(col);
      const auto base_tmap = al_at_c<2>(col);
      const auto all_tmap = al_at_c<3>(col);
      const auto wave1_tmap = al_at_c<4>(col);
      if (al_is_null(aorder) && (!al_truthy(xal_has_norm_type_sym_loop(al_list(forms))))) {
        return al_cons(true, forms);
      } else {
        return xal_let_ok(
          (_ok(xal_ta_validate_all(aorder, amap, base_tmap, all_tmap)))(),
          xal_ta_rw_forms_loop(forms, amap, all_tmap, wave1_tmap, nullptr)
        );
      }
    }()
  );
}

/// Enforce Lean-extraction purity and type-annotation validity across pre-parsed `defun`, `struct`, `data`, laws, and top-level forms.
[[nodiscard]] AlVal xal_verify_purity_with_parsed(auto parsed, auto tmap, auto fn_tmap, auto allowed, auto effects, auto vmap) {
  if (al_is_null(parsed)) {
    return al_cons(true, nullptr);
  } else {
    const auto it = al_head(parsed);
    const auto tag = al_at_c<0>(it);
    const auto f = al_at_c<1>(it);
    if (al_eq(tag, al_sym("defun"))) {
      const auto drec = al_at_c<2>(it);
      const auto ftps = al_at_c<12>(drec);
      const auto feps = al_at_c<13>(drec);
      const auto has_rest = al_at_c<14>(drec);
      const auto rest_name = al_at_c<15>(drec);
      const auto rest_ty = al_at_c<16>(drec);
      const auto epset = al_if(al_is_null(feps), [&]() { return nullptr; }, [&]() { return xal_mod_str_list_to_map(feps, AlMap{}); });
      const auto local_fn_tmap = al_if(al_is_null(ftps), [&]() { return fn_tmap; }, [&]() { return xal_tmap_with_tparams(tmap, ftps); });
      if (!al_is_null(al_at_c<10>(drec))) {
        return al_cons(nullptr, al_at_c<10>(drec));
      } else if (!(al_truthy(xal_check_opt_types_valid_eff_p(al_at_c<3>(drec), local_fn_tmap, epset, true, nullptr)) &&
        (al_is_null(al_at_c<4>(drec)) ||
          al_truthy(xal_type_expr_p_with_eff(al_at_c<4>(drec), local_fn_tmap, epset, true, nullptr))))) {
        return al_cons(nullptr, al_cat("invalid type annotation in defun ", al_str(al_at_c<0>(drec))));
      } else if (al_truthy(has_rest) &&
        al_truthy(xal_tparams_has_name_p(al_at_c<1>(drec), al_string_downcase(al_str(rest_name))))) {
        return al_cons(nullptr, al_cat("Type error: duplicate &rest parameter ", al_str(rest_name), " in defun ", al_str(al_at_c<0>(drec))));
      } else if (al_truthy(has_rest) &&
        (!al_is_null(rest_ty)) &&
        (!(al_truthy(xal_rest_list_type_p(rest_ty, local_fn_tmap, epset))))) {
        return al_cons(nullptr, al_cat("Type error: invalid &rest parameter type in defun ", al_str(al_at_c<0>(drec))));
      } else if (al_eq(al_at_c<9>(drec), al_sym("effect"))) {
        if ((!al_is_null(al_at_c<6>(drec))) ||
          (!al_is_null(al_at_c<7>(drec))) ||
          (!al_is_null(al_at_c<8>(drec)))) {
          return al_cons(nullptr, al_cat("Lean verify error: effectful function ", al_str(al_at_c<0>(drec)), " cannot have requires/ensures/decreases contracts"));
        } else {
          return xal_verify_purity_with_parsed(al_tail(parsed), tmap, fn_tmap, allowed, effects, vmap);
        }
      } else if (al_truthy(has_rest)) {
        return al_cons(nullptr, al_cat("Lean verify error: variadic &rest parameter in defun ", al_str(al_at_c<0>(drec)), " is unsupported in pure Lean extraction"));
      } else if (!(al_truthy(xal_opt_types_pure_ok_p(al_at_c<3>(drec))) &&
        (al_is_null(al_at_c<4>(drec)) || al_truthy(xal_type_pure_ok_p(al_at_c<4>(drec)))))) {
        return al_cons(nullptr, al_cat("purity violation in defun ", al_str(al_at_c<0>(drec)), ": impure concurrency or effectful function type is unsupported in pure Lean extraction"));
      } else {
        const auto fname = al_str(al_at_c<0>(drec));
        const auto bnd0 = xal_t18_pure_add_typed_params(al_at_c<1>(drec), al_at_c<3>(drec), AlMap{});
        const auto ens_bnd = al_put(bnd0, al_sym("result"), true);
        const auto stk0 = xal_pure_push(al_reverse(al_at_c<2>(drec)), bnd0, nullptr);
        const auto stk1 = xal_pure_push(al_reverse(al_at_c<8>(drec)), bnd0, stk0);
        const auto stk2 = xal_pure_push(al_reverse(al_at_c<7>(drec)), ens_bnd, stk1);
        const auto stk3 = xal_pure_push(al_reverse(al_at_c<6>(drec)), bnd0, stk2);
        return xal_let_ok(
          (res(
            xal_check_expr_pure_loop(
              stk3,
              al_cat("defun ", fname),
              allowed,
              effects,
              vmap,
              local_fn_tmap,
              epset
            )
          ))(),
          xal_verify_purity_with_parsed(al_tail(parsed), tmap, fn_tmap, allowed, effects, vmap)
        );
      }
    } else if (al_eq(tag, al_sym("struct"))) {
      const auto srec = al_at_c<2>(it);
      const auto tm2 = xal_tmap_with_tparams(tmap, al_at_c<4>(srec));
      const auto seps = al_if((al_len(srec) >= int64_t{6}), [&]() { return al_at_c<5>(srec); }, [&]() { return nullptr; });
      const auto sepset = al_if(al_is_null(seps), [&]() { return nullptr; }, [&]() { return xal_mod_str_list_to_map(seps, AlMap{}); });
      if (!(al_truthy(xal_check_opt_types_valid_eff_p(al_at_c<2>(srec), tm2, sepset, nullptr, nullptr)))) {
        return al_cons(nullptr, al_cat("invalid type annotation in struct ", al_str(al_at_c<0>(srec))));
      } else if (!al_truthy(xal_opt_types_pure_ok_p(al_at_c<2>(srec)))) {
        return al_cons(nullptr, al_cat("purity violation in struct ", al_str(al_at_c<0>(srec)), ": impure concurrency or effectful function type is unsupported in pure Lean extraction"));
      } else {
        return xal_verify_purity_with_parsed(al_tail(parsed), tmap, fn_tmap, allowed, effects, vmap);
      }
    } else if (al_eq(tag, al_sym("data"))) {
      const auto darec = al_at_c<2>(it);
      const auto tm2 = xal_tmap_with_tparams(tmap, al_at_c<2>(darec));
      const auto deps = al_if((al_len(darec) >= int64_t{4}), [&]() { return al_at_c<3>(darec); }, [&]() { return nullptr; });
      const auto depset = al_if(al_is_null(deps), [&]() { return nullptr; }, [&]() { return xal_mod_str_list_to_map(deps, AlMap{}); });
      if (!(al_truthy(xal_check_variants_types_valid_eff_p(al_at_c<1>(darec), tm2, depset)))) {
        return al_cons(nullptr, al_cat("invalid type annotation in data ", al_str(al_at_c<0>(darec))));
      } else if (!al_truthy(xal_variants_types_pure_ok_p(al_at_c<1>(darec)))) {
        return al_cons(nullptr, al_cat("purity violation in data ", al_str(al_at_c<0>(darec)), ": impure concurrency or effectful function type is unsupported in pure Lean extraction"));
      } else {
        return xal_verify_purity_with_parsed(al_tail(parsed), tmap, fn_tmap, allowed, effects, vmap);
      }
    } else if (!al_is_pair(f)) {
      if (al_is_vec(f) || al_is_sym(f)) {
        return xal_let_ok(
          (res(
            xal_check_expr_pure_loop(
              al_list(al_cons(f, AlMap{})),
              "top-level",
              allowed,
              effects,
              vmap,
              tmap,
              nullptr
            )
          ))(),
          xal_verify_purity_with_parsed(al_tail(parsed), tmap, fn_tmap, allowed, effects, vmap)
        );
      } else {
        return xal_verify_purity_with_parsed(al_tail(parsed), tmap, fn_tmap, allowed, effects, vmap);
      }
    } else {
      const auto hd = al_head(f);
      if (al_truthy(xal_impure_op_p(hd))) {
        return al_cons(nullptr, al_cat("purity violation at top level: forbidden impure form (", al_str(hd), " ...)"));
      } else if (al_eq(hd, al_sym("export")) ||
        al_eq(hd, al_sym("extern-c")) ||
        al_eq(hd, al_sym("export-c"))) {
        return xal_verify_purity_with_parsed(al_tail(parsed), tmap, fn_tmap, allowed, effects, vmap);
      } else if (al_eq(hd, al_sym("law")) ||
        al_eq(hd, al_sym("bidi-law")) ||
        al_eq(hd, al_sym("verify-theorem"))) {
        if (al_truthy(xal_law_form_valid_p(f))) {
          const auto lname = al_str(al_head(al_tail(f)));
          const auto lbnd = xal_pure_add_syms(al_nth(int64_t{2}, f), AlMap{});
          const auto stk0 = xal_pure_push(al_list(al_nth(int64_t{4}, f), al_nth(int64_t{3}, f)), lbnd, nullptr);
          return xal_let_ok(
            (res(
              xal_check_expr_pure_loop(
                stk0,
                al_cat("law ", lname),
                allowed,
                effects,
                vmap,
                tmap,
                nullptr
              )
            ))(),
            xal_verify_purity_with_parsed(al_tail(parsed), tmap, fn_tmap, allowed, effects, vmap)
          );
        } else {
          return xal_malformed_law(f);
        }
      } else {
        return xal_let_ok(
          (res(
            xal_check_expr_pure_loop(
              al_list(al_cons(f, AlMap{})),
              "top-level",
              allowed,
              effects,
              vmap,
              tmap,
              nullptr
            )
          ))(),
          xal_verify_purity_with_parsed(al_tail(parsed), tmap, fn_tmap, allowed, effects, vmap)
        );
      }
    }
  }
}

/// Detects top-level declarations that shadow a modeled builtin or special form, which would break soundness.
[[nodiscard]] AlVal xal_modeled_name_conflict(auto names) {
  if (al_is_null(names)) {
    return nullptr;
  } else {
    const auto name = al_head(names);
    if (al_truthy(xal_pure_builtin_p(name)) ||
      al_truthy(xal_pure_special_p(name)) ||
      al_truthy(xal_unmodeled_bytes_p(name))) {
      return name;
    } else {
      return xal_modeled_name_conflict(al_tail(names));
    }
  }
}

/// Single-pass purity gate and top-level parser that expands type aliases, rejects shadowed modeled operators, verifies purity in a scratch arena, and returns parsed records.
[[nodiscard]] AlVal xal_verify_purity_and_parse(auto forms0) {
  return xal_let_ok(
    t12forms(xal_t12_desugar_forms(forms0))(forms(xal_expand_type_aliases(t12forms))),
    [&]() -> AlVal {
      const auto tmap = xal_collect_type_names_loop(forms, AlMap{});
      const auto ae = xal_collect_allowed_ops_loop(forms, tmap, AlMap{}, AlMap{}, nullptr);
      const auto allowed = al_at_c<0>(ae);
      const auto effects = al_at_c<1>(ae);
      const auto parsed = al_at_c<2>(ae);
      const auto vmap = xal_collect_vmap_from_parsed(parsed, AlMap{});
      const auto fn_tmap = xal_collect_all_tparams_tmap(parsed, tmap);
      const auto conflict = al_or(
        xal_modeled_name_conflict(al_map_keys(allowed)),
        [&]() -> AlVal {
          return xal_modeled_name_conflict(al_map_keys(effects));
        }
      );
      if (al_is_null(conflict)) {
        const auto ok_r = [&]() -> AlVal {
          // with-arena
          return xal_verify_purity_with_parsed(parsed, tmap, fn_tmap, allowed, effects, vmap);
        }();
        if (al_is_null(al_head(ok_r))) {
          return ok_r;
        } else {
          return al_cons(true, al_cons(tmap, parsed));
        }
      } else {
        return al_cons(nullptr, al_cat("Lean verify error: declaration shadows modeled operator ", al_str(conflict)));
      }
    }()
  );
}

/// Top-level purity-verification pass: collects type/op tables, rejects builtin shadowing, and checks all forms.
[[nodiscard]] AlVal xal_verify_purity_loop(auto forms) {
  const auto r = xal_verify_purity_and_parse(forms);
  if (al_is_null(al_head(r))) {
    return r;
  } else {
    return al_cons(true, nullptr);
  }
}

/// Inserts each variant of a `data` declaration into the extractor's variant metadata map.
[[nodiscard]] XalSymanyumap xal_reg_variants_loop(AlSym tname, std::vector<AlVal> vs, XalSymlist tparams, XalSymanyumap vmap) {
  if (al_list_empty(vs)) {
    return vmap;
  } else {
    const auto v = al_head(vs);
    const auto vname = al_at_c<0>(v);
    const auto fields = al_at_c<1>(v);
    const auto ftypes = al_at_c<2>(v);
    return xal_reg_variants_loop(
      tname,
      al_tail(vs),
      tparams,
      al_put(vmap, vname, std::vector<AlVal>{tname, vname, fields, ftypes, tparams})
    );
  }
}

/// Registers typed struct field getters and functional updaters in the struct-op dispatch table.
[[nodiscard]] XalSymanyumap xal_reg_struct_ops_fields(AlSym sn, XalSymlist fields, std::vector<AlVal> ftypes, XalSymlist tparams, XalSymanyumap sop_map) {
  if (al_is_null(fields)) {
    return sop_map;
  } else {
    const auto fn = al_head(fields);
    const auto ft = al_list_head_or(ftypes, nullptr);
    const auto gsym = xal_struct_op_sym_get(sn, fn);
    const auto ssym = xal_struct_op_sym_set(sn, fn);
    const XalSymanyumap m1 = al_put(sop_map, gsym, std::vector<AlVal>{al_sym("get"), sn, fn, ft, tparams});
    const XalSymanyumap m2 = al_put(m1, ssym, std::vector<AlVal>{al_sym("set"), sn, fn, ft, tparams});
    return xal_reg_struct_ops_fields(
      sn,
      al_tail(fields),
      al_if(al_is_pair(ftypes), [&]() { return al_tail(ftypes); }, [&]() { return nullptr; }),
      tparams,
      m2
    );
  }
}

/// Registers constructor and field ops for typed structs so the typed Lean emitter can lower them directly.
[[nodiscard]] XalSymanyumap xal_reg_struct_ops(std::vector<AlVal> srec, XalSymanyumap sop_map) {
  if (al_is_null(al_at_c<3>(srec))) {
    return sop_map;
  } else {
    const auto sn = al_at_c<0>(srec);
    const auto fields = al_at_c<1>(srec);
    const auto ftypes = al_at_c<2>(srec);
    const auto tparams = al_at_c<4>(srec);
    const auto mksym = xal_struct_op_sym_make(sn);
    const XalSymanyumap m1 = al_put(sop_map, mksym, std::vector<AlVal>{al_sym("make"), sn, fields, ftypes, tparams});
    return xal_reg_struct_ops_fields(sn, fields, ftypes, tparams, m1);
  }
}

/// Partition pre-parsed top-level records into pure defuns, type declarations, laws, and other expressions while indexing def/struct/data/variant/struct-op maps.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal, AlVal> xal_collect_parsed_loop(std::vector<AlVal> parsed, std::vector<AlVal> defuns, std::vector<AlVal> tdecls, std::vector<AlVal> laws, std::vector<AlVal> top_other, XalSymanyumap def_map, XalSymanyumap struct_map, XalSymanyumap data_map, XalSymanyumap variant_map, XalSymanyumap sop_map) {
  if (al_list_empty(parsed)) {
    return std::make_tuple(al_reverse(defuns), al_reverse(tdecls), al_reverse(laws), def_map, std::vector<AlVal>{struct_map, data_map, variant_map, sop_map}, al_reverse(top_other));
  } else {
    const auto it = al_head(parsed);
    const auto tag = al_at_c<0>(it);
    const auto f = al_at_c<1>(it);
    if (al_eq(tag, al_sym("defun"))) {
      const auto drec = al_at_c<2>(it);
      if (al_eq(al_at_c<9>(drec), al_sym("effect"))) {
        return xal_collect_parsed_loop(
          al_tail(parsed),
          defuns,
          tdecls,
          laws,
          top_other,
          def_map,
          struct_map,
          data_map,
          variant_map,
          sop_map
        );
      } else {
        const auto nm = al_at_c<0>(drec);
        return xal_collect_parsed_loop(
          al_tail(parsed),
          al_cons(drec, defuns),
          tdecls,
          laws,
          top_other,
          al_put(def_map, nm, drec),
          struct_map,
          data_map,
          variant_map,
          sop_map
        );
      }
    } else if (al_eq(tag, al_sym("struct"))) {
      const auto srec = al_at_c<2>(it);
      const auto sn = al_at_c<0>(srec);
      return xal_collect_parsed_loop(
        al_tail(parsed),
        defuns,
        al_cons(al_cons(al_sym("struct"), srec), tdecls),
        laws,
        top_other,
        def_map,
        al_put(struct_map, sn, srec),
        data_map,
        variant_map,
        xal_reg_struct_ops(srec, sop_map)
      );
    } else if (al_eq(tag, al_sym("data"))) {
      const auto darec = al_at_c<2>(it);
      const auto tn = al_at_c<0>(darec);
      const auto vs = al_at_c<1>(darec);
      const auto tps = al_at_c<2>(darec);
      return xal_collect_parsed_loop(
        al_tail(parsed),
        defuns,
        al_cons(al_cons(al_sym("data"), darec), tdecls),
        laws,
        top_other,
        def_map,
        struct_map,
        al_put(data_map, tn, darec),
        xal_reg_variants_loop(tn, vs, tps, variant_map),
        sop_map
      );
    } else if (al_is_pair(f) &&
      (al_truthy(xaln_tag_p(f, al_sym("law"))) ||
        al_truthy(xaln_tag_p(f, al_sym("bidi-law"))) ||
        al_truthy(xaln_tag_p(f, al_sym("verify-theorem")))) &&
      (xal_proper_list_len(f) >= int64_t{5}) &&
      al_is_sym(al_head(al_tail(f)))) {
      return xal_collect_parsed_loop(
        al_tail(parsed),
        defuns,
        tdecls,
        al_cons(f, laws),
        top_other,
        def_map,
        struct_map,
        data_map,
        variant_map,
        sop_map
      );
    } else if (al_is_pair(f) &&
      (al_truthy(xaln_tag_p(f, al_sym("export"))) ||
        al_truthy(xaln_tag_p(f, al_sym("extern-c"))) ||
        al_truthy(xaln_tag_p(f, al_sym("export-c"))))) {
      return xal_collect_parsed_loop(
        al_tail(parsed),
        defuns,
        tdecls,
        laws,
        top_other,
        def_map,
        struct_map,
        data_map,
        variant_map,
        sop_map
      );
    } else {
      return xal_collect_parsed_loop(
        al_tail(parsed),
        defuns,
        tdecls,
        laws,
        al_cons(f, top_other),
        def_map,
        struct_map,
        data_map,
        variant_map,
        sop_map
      );
    }
  }
}

/// Prepends an element to a small list only if it is not already present.
template <typename A = AlVal>
[[nodiscard]] std::vector<A> xal_add_uniq(A x, std::vector<A> xs) {
  if (al_truthy(al_member(x, xs))) {
    return xs;
  } else {
    return al_cons(x, xs);
  }
}

/// Walks an expression worklist to collect all distinct user-defined functions called in a body.
[[nodiscard]] AlVal xal_collect_calls_loop(auto stk, auto def_map, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else {
    const auto expr = al_head(stk);
    const auto rem = al_tail(stk);
    if (!al_is_pair(expr)) {
      return xal_collect_calls_loop(rem, def_map, acc);
    } else {
      const auto hd = al_head(expr);
      if (!al_is_sym(hd)) {
        return xal_collect_calls_loop(xal_rev_append(expr, rem), def_map, acc);
      } else if (al_eq(hd, al_sym("quote"))) {
        return xal_collect_calls_loop(rem, def_map, acc);
      } else if ((al_eq(hd, al_sym("let")) || al_eq(hd, al_sym("par-let")) || al_eq(hd, al_sym("let*"))) &&
        al_is_pair(al_tail(expr))) {
        const auto binds = al_head(al_tail(expr));
        const auto body = al_tail(al_tail(expr));
        const auto stk1 = xal_rev_append(body, rem);
        const auto stk2 = al_if(al_truthy(xal_proper_list_p(binds)), [&]() { return xal_push_bind_vals(binds, stk1); }, [&]() { return stk1; });
        return xal_collect_calls_loop(stk2, def_map, acc);
      } else if ((al_eq(hd, al_sym("mv-let")) || al_eq(hd, al_sym("bind"))) &&
        al_is_pair(al_tail(expr)) &&
        al_is_pair(al_tail(al_tail(expr)))) {
        return xal_collect_calls_loop(xal_rev_append(al_tail(al_tail(expr)), rem), def_map, acc);
      } else if (al_eq(hd, al_sym("lambda")) &&
        al_is_pair(al_tail(expr)) &&
        al_is_pair(al_tail(al_tail(expr)))) {
        const auto rest = al_tail(al_tail(expr));
        const auto body = [&]() -> AlVal {
          if (al_is_pair(rest) &&
            al_truthy(xal_arrow_sym_p(al_head(rest))) &&
            al_is_pair(al_tail(rest)) &&
            al_is_pair(al_tail(al_tail(rest)))) {
            return al_tail(al_tail(rest));
          } else {
            return rest;
          }
        }();
        return xal_collect_calls_loop(xal_rev_append(body, rem), def_map, acc);
      } else if (al_eq(hd, al_sym("cond"))) {
        return xal_collect_calls_loop(xal_push_cond_clauses(al_tail(expr), rem), def_map, acc);
      } else if (al_eq(hd, al_sym("case")) && al_is_pair(al_tail(expr))) {
        const auto scrut = al_head(al_tail(expr));
        const auto stk1 = xal_push_case_clauses(al_tail(al_tail(expr)), rem);
        return xal_collect_calls_loop(al_cons(scrut, stk1), def_map, acc);
      } else if (al_eq(hd, al_sym("match")) && al_is_pair(al_tail(expr))) {
        const auto scrut = al_head(al_tail(expr));
        const auto mr = xal_push_match_clauses(al_tail(al_tail(expr)), rem);
        const auto stk1 = al_if(al_truthy(al_head(mr)), [&]() { return al_tail(mr); }, [&]() { return xal_push_case_clauses(al_tail(al_tail(expr)), rem); });
        return xal_collect_calls_loop(al_cons(scrut, stk1), def_map, acc);
      } else {
        const auto acc1 = al_if(al_has(def_map, hd), [&]() { return xal_add_uniq(hd, acc); }, [&]() { return acc; });
        if (al_truthy(xal_proper_list_p(al_tail(expr)))) {
          return xal_collect_calls_loop(xal_rev_append(al_tail(expr), rem), def_map, acc1);
        } else {
          return xal_collect_calls_loop(rem, def_map, acc1);
        }
      }
    }
  }
}

/// Omit functions without callees so the SCC pass can skip terminal edges.
[[nodiscard]] XalSymlistumap xal_build_callgraph_loop(std::vector<AlVal> defuns, auto def_map, XalSymlistumap cg) {
  if (al_list_empty(defuns)) {
    return cg;
  } else {
    const auto d = al_head(defuns);
    const auto nm = al_at_c<0>(d);
    const auto body = al_at_c<2>(d);
    const auto callees = xal_collect_calls_loop(body, def_map, nullptr);
    return xal_build_callgraph_loop(
      al_tail(defuns),
      def_map,
      al_if(al_is_null(callees), [&]() { return cg; }, [&]() { return al_put(cg, nm, callees); })
    );
  }
}

/// Strips direct self-edges from the call graph to isolate cross-function dependencies.
[[nodiscard]] AlVal xal_build_noself_cg_loop(auto defuns, auto cg, auto acc) {
  if (al_is_null(defuns)) {
    return acc;
  } else {
    const auto nm = al_at_c<0>(al_head(defuns));
    const auto callees = xal_remove_sym(nm, al_get(cg, nm), nullptr);
    return xal_build_noself_cg_loop(al_tail(defuns), cg, al_put(acc, nm, callees));
  }
}

/// Gabow's SCC walk keeps pending edge lists and symbol finish markers on
/// the DFS stack. Active vertices retain their preorder until their component
/// closes. Candidates contains the possible roots in descending preorder.
/// Pops Gabow SCC root candidates with higher preorder numbers when a back-edge merges components.
[[nodiscard]] AlVal xal_scc_trim(auto candidates, auto preorder) {
  if (al_tail(al_head(candidates)) > preorder) {
    return xal_scc_trim(al_tail(candidates), preorder);
  } else {
    return candidates;
  }
}

/// Pops vertices of a multi-node strongly connected component and marks every member as mutually recursive.
[[nodiscard]] AlVal xal_scc_close(auto active, auto root, auto seen, auto cyclic) {
  const auto fn = al_head(al_head(active));
  const auto rest = al_tail(active);
  const auto seen1 = al_put(seen, fn, al_sym("done"));
  const auto cyclic1 = al_put(cyclic, fn, al_sym("mutual"));
  if (al_eq(fn, root)) {
    return std::vector<AlVal>{rest, seen1, cyclic1};
  } else {
    return xal_scc_close(rest, root, seen1, cyclic1);
  }
}

/// Tail-recursive Gabow DFS pass over the call graph identifying self-recursive and mutually recursive fns.
[[nodiscard]] AlVal xal_scc_scan(auto stack, auto cg, auto seen, auto active, auto candidates, auto preorder, auto cyclic) {
  const auto item = al_head(stack);
  const auto rest = al_tail(stack);
  if (al_is_null(stack)) {
    return al_cons(seen, cyclic);
  } else if (al_is_null(item)) {
    return xal_scc_scan(rest, cg, seen, active, candidates, preorder, cyclic);
  } else if (al_is_sym(item)) {
    if (!(al_eq(item, al_head(al_head(candidates))))) {
      return xal_scc_scan(rest, cg, seen, active, candidates, preorder, cyclic);
    } else if (al_eq(item, al_head(al_head(active)))) {
      return xal_scc_scan(
        rest,
        cg,
        al_put(seen, item, al_sym("done")),
        al_tail(active),
        al_tail(candidates),
        preorder,
        al_if(al_truthy(al_member(item, al_get(cg, item))), [&]() { return al_put(cyclic, item, al_sym("self")); }, [&]() { return cyclic; })
      );
    } else {
      const auto closed = xal_scc_close(active, item, seen, cyclic);
      return xal_scc_scan(
        rest,
        cg,
        al_at_c<1>(closed),
        al_at_c<0>(closed),
        al_tail(candidates),
        preorder,
        al_at_c<2>(closed)
      );
    }
  } else {
    const auto fn = al_head(item);
    const auto pending = al_if(al_is_null(al_tail(item)), [&]() { return rest; }, [&]() { return al_cons(al_tail(item), rest); });
    const auto index = al_get(seen, fn);
    if (al_is_int(index)) {
      return xal_scc_scan(
        pending,
        cg,
        seen,
        active,
        xal_scc_trim(candidates, index),
        preorder,
        cyclic
      );
    } else if (al_is_null(index)) {
      const auto outgoing = al_get(cg, fn);
      if (al_is_null(outgoing)) {
        return xal_scc_scan(pending, cg, seen, active, candidates, preorder, cyclic);
      } else {
        const auto entry = al_cons(fn, preorder);
        return xal_scc_scan(
          al_cons(outgoing, al_cons(fn, pending)),
          cg,
          al_put(seen, fn, preorder),
          al_cons(entry, active),
          al_cons(entry, candidates),
          al_fx_add(preorder, int64_t{1}),
          cyclic
        );
      }
    } else {
      return xal_scc_scan(pending, cg, seen, active, candidates, preorder, cyclic);
    }
  }
}

/// A root whose callees are all leaves cannot be in a component with a cycle.
[[nodiscard]] AlVal xal_scc_nonterminal_edge_p(auto edges, auto cg) {
  return al_and(
    (!al_is_null(edges)),
    [&]() -> AlVal {
      return al_or(
        al_has(cg, al_head(edges)),
        [&]() -> AlVal {
          return xal_scc_nonterminal_edge_p(al_tail(edges), cg);
        }
      );
    }
  );
}

/// Launches Gabow SCC scans from each unvisited function that has at least one non-leaf callee.
[[nodiscard]] AlVal xal_find_cycles_loop(auto defuns, auto cg, auto seen, auto cyclic) {
  if (al_is_null(defuns)) {
    return cyclic;
  } else {
    const auto fn = al_at_c<0>(al_head(defuns));
    const auto outgoing = al_get(cg, fn);
    if ((!(al_has(seen, fn))) && al_truthy(xal_scc_nonterminal_edge_p(outgoing, cg))) {
      const auto entry = al_cons(fn, int64_t{1});
      const auto scan = xal_scc_scan(
        al_list(outgoing, fn),
        cg,
        al_put(seen, fn, int64_t{1}),
        al_list(entry),
        al_list(entry),
        int64_t{2},
        cyclic
      );
      return xal_find_cycles_loop(al_tail(defuns), cg, al_head(scan), al_tail(scan));
    } else {
      return xal_find_cycles_loop(al_tail(defuns), cg, seen, cyclic);
    }
  }
}

/// Computes the map of all self-recursive and mutually recursive functions requiring termination fuel or wf.
[[nodiscard]] AlVal xal_find_cycles(auto defuns, auto cg) {
  return xal_find_cycles_loop(defuns, cg, AlMap{}, AlMap{});
}

/// Add a caller to each callee's reverse edge list, used only when a recursive component exists.
// local
[[nodiscard]] XalSymlistumap xal_add_caller(XalSymlist deps, AlSym caller, XalSymlistumap rev) {
  if (al_is_null(deps)) {
    return rev;
  } else {
    const auto callee = al_head(deps);
    const auto callers = al_get(rev, callee);
    return xal_add_caller(al_tail(deps), caller, al_put(rev, callee, al_cons(caller, callers)));
  }
}

/// Reverse the call graph so needs-fuel reaches callers without rescanning unrelated definitions.
// local
[[nodiscard]] XalSymlistumap xal_reverse_callgraph(XalSymlist fns, auto cg, XalSymlistumap rev) {
  if (al_is_null(fns)) {
    return rev;
  } else {
    const auto caller = al_head(fns);
    return xal_reverse_callgraph(
      al_tail(fns),
      cg,
      xal_add_caller(al_narrow<XalSymlist>(al_get(cg, caller)), caller, rev)
    );
  }
}

/// Seed a reachability worklist with the neighbors of already-marked recursive definitions.
// local
[[nodiscard]] XalSymlist xal_fuel_seed(XalSymlist roots, auto edges, XalSymlist work) {
  if (al_is_null(roots)) {
    return work;
  } else {
    return xal_fuel_seed(
      al_tail(roots),
      edges,
      xal_rev_append(al_get(edges, al_head(roots)), work)
    );
  }
}

/// Visit each reached definition once; a non-nil domain limits the walk to fuel-taking functions.
// local
[[nodiscard]] AlVal xal_fuel_reach(XalSymlist work, auto edges, auto domain, auto marked) {
  if (al_is_null(work)) {
    return marked;
  } else {
    const auto name = al_head(work);
    const auto rest = al_tail(work);
    if (al_has(marked, name) || ((!al_is_null(domain)) && (!(al_has(domain, name))))) {
      return xal_fuel_reach(rest, edges, domain, marked);
    } else {
      return xal_fuel_reach(
        xal_rev_append(al_get(edges, name), rest),
        edges,
        domain,
        al_put(marked, name, true)
      );
    }
  }
}

/// Partition defuns:
///  1) pure-nonfuel: not in nf (emitted in topological order, NO fuel arg)
///  2) mutual-fuel: in cyc-map OR (in nf and called by some mutual-fuel fn)
///  3) wrapper-fuel: in nf and not in mutual-fuel (emitted after mutual block)
/// Compute both fuel closures without changing function emission order or the SCC classification.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xal_fuel_closures(auto cg, auto cyc) {
  if (al_len(cyc) == int64_t{0}) {
    return std::make_tuple(cyc, cyc);
  } else {
    const auto roots = al_map_keys(cyc);
    const auto rev = xal_reverse_callgraph(al_map_keys(cg), cg, AlMap{});
    const auto nf = xal_fuel_reach(xal_fuel_seed(roots, rev, nullptr), rev, nullptr, cyc);
    const auto mut = xal_fuel_reach(xal_fuel_seed(roots, cg, nullptr), cg, nf, cyc);
    return std::make_tuple(nf, mut);
  }
}

/// Topological sort for acyclic subsets of defuns
/// Checks whether all tracked dependencies of a function or type have already been emitted.
template <typename K = AlVal, typename V = AlVal>
[[nodiscard]] bool xal_deps_ready_p(std::vector<K> deps, std::unordered_map<K, V> allowed, std::unordered_map<K, V> emitted) {
  if (al_list_empty(deps)) {
    return true;
  } else {
    const auto d = al_head(deps);
    if (al_has(allowed, d) && (!(al_has(emitted, d)))) {
      return false;
    } else {
      return xal_deps_ready_p(al_tail(deps), allowed, emitted);
    }
  }
}

/// Selects the first remaining function whose in-subset callees are already emitted, preserving source order.
[[nodiscard]] AlVal xal_topo_pick(auto rem, auto allowed, auto emitted, auto cg, auto skipped) {
  if (al_is_null(rem)) {
    return al_cons(nullptr, al_reverse(skipped));
  } else {
    const auto d = al_head(rem);
    const auto nm = al_at_c<0>(d);
    if (xal_deps_ready_p(al_get(cg, nm), allowed, emitted)) {
      return al_cons(d, xal_append_fast(al_reverse(skipped), al_tail(rem)));
    } else {
      return xal_topo_pick(al_tail(rem), allowed, emitted, cg, al_cons(d, skipped));
    }
  }
}

/// Repeatedly picks ready definitions to topologically sort an acyclic subset of functions.
[[nodiscard]] AlVal xal_topo_sort_loop(auto rem, auto allowed, auto emitted, auto cg, auto acc) {
  if (al_is_null(rem)) {
    return al_reverse(acc);
  } else {
    const auto d0 = al_head(rem);
    const auto nm0 = al_at_c<0>(d0);
    if (xal_deps_ready_p(al_get(cg, nm0), allowed, emitted)) {
      return xal_topo_sort_loop(
        al_tail(rem),
        allowed,
        al_put(emitted, nm0, true),
        cg,
        al_cons(d0, acc)
      );
    } else {
      const auto pick = xal_topo_pick(al_tail(rem), allowed, emitted, cg, al_list(d0));
      if (al_is_null(al_head(pick))) {
        return xal_append_fast(al_reverse(acc), rem);
      } else {
        const auto d = al_head(pick);
        const auto nm = al_at_c<0>(d);
        return xal_topo_sort_loop(
          al_tail(pick),
          allowed,
          al_put(emitted, nm, true),
          cg,
          al_cons(d, acc)
        );
      }
    }
  }
}

/// Indexes the names of a defun subset into a fast membership map for topological sorting.
[[nodiscard]] XalSymuset xal_build_allowed_map(std::vector<AlVal> defuns, XalSymuset m) {
  if (al_list_empty(defuns)) {
    return m;
  } else {
    return xal_build_allowed_map(al_tail(defuns), al_put(m, al_at_c<0>(al_head(defuns)), true));
  }
}

/// Emits an acyclic list of functions in callee-before-caller order required by Lean 4.
[[nodiscard]] AlVal xal_topo_sort(auto defuns, auto cg) {
  return xal_topo_sort_loop(
    defuns,
    xal_build_allowed_map(al_narrow<std::vector<AlVal>>(defuns), AlMap{}),
    AlMap{},
    cg,
    nullptr
  );
}

/// Type Declaration Validation (duplicate variant / type names) & Dependency Topo-Sort
/// Rejects duplicate constructor names across `data` declarations to prevent ambiguous tag/pattern lowering.
[[nodiscard]] AlVal xal_check_dup_variants_in_vs(auto tname, auto vs, auto seen) {
  if (al_is_null(vs)) {
    return al_cons(true, seen);
  } else {
    const auto vn = al_at_c<0>(al_head(vs));
    if (al_has(seen, vn)) {
      return al_cons(nullptr, al_cat("duplicate data variant '", al_str(vn), "' in data ", al_str(tname), " (already declared in ", al_str(al_get(seen, vn)), ")"));
    } else {
      return xal_check_dup_variants_in_vs(tname, al_tail(vs), al_put(seen, vn, tname));
    }
  }
}

/// Validates that all struct/data type names and ADT constructor names are globally unique.
[[nodiscard]] AlVal xal_check_dup_tdecls_loop(auto tdecls, auto seen_types, auto seen_variants) {
  if (al_is_null(tdecls)) {
    return al_cons(true, nullptr);
  } else {
    const auto td = al_head(tdecls);
    const auto kind = al_head(td);
    const auto rec = al_tail(td);
    const auto tname = al_at_c<0>(rec);
    if (al_has(seen_types, tname)) {
      return al_cons(nullptr, al_cat("duplicate type declaration: ", al_str(tname)));
    } else {
      const auto st2 = al_put(seen_types, tname, true);
      if (al_eq(kind, al_sym("data"))) {
        return xal_let_ok(
          (vr(xal_check_dup_variants_in_vs(tname, al_at_c<1>(rec), seen_variants)))(),
          xal_check_dup_tdecls_loop(al_tail(tdecls), st2, vr)
        );
      } else {
        return xal_check_dup_tdecls_loop(al_tail(tdecls), st2, seen_variants);
      }
    }
  }
}

/// Extracts the declared type name from a tagged `(struct . rec)` or `(data . rec)` declaration.
[[nodiscard]] AlVal xal_tdecl_name(auto td) {
  return al_at_c<0>(al_tail(td));
}

/// Maps every declared struct/data type name to t for type-dependency resolution.
[[nodiscard]] XalSymuset xal_build_tdecl_name_map(std::vector<AlVal> tdecls, XalSymuset m) {
  if (al_list_empty(tdecls)) {
    return m;
  } else {
    return xal_build_tdecl_name_map(
      al_tail(tdecls),
      al_put(m, xal_tdecl_name(al_head(tdecls)), true)
    );
  }
}

/// Collects non-self references to user-declared types inside a single type expression.
[[nodiscard]] AlVal xal_collect_ty_deps(auto ty, auto self_name, auto tmap, auto acc) {
  if (al_is_sym(ty)) {
    if ((!(al_eq(ty, self_name))) && al_has(tmap, ty)) {
      return xal_add_uniq(ty, acc);
    } else {
      return acc;
    }
  } else if (al_is_pair(ty) && al_truthy(xal_proper_list_p(ty))) {
    return xal_collect_tylist_deps(ty, self_name, tmap, acc);
  } else {
    return acc;
  }
}

/// Collects user-type dependencies across a list of field or argument type expressions.
[[nodiscard]] AlVal xal_collect_tylist_deps(auto tys, auto self_name, auto tmap, auto acc) {
  if (al_is_null(tys)) {
    return acc;
  } else {
    return xal_collect_tylist_deps(
      al_tail(tys),
      self_name,
      tmap,
      xal_collect_ty_deps(al_head(tys), self_name, tmap, acc)
    );
  }
}

/// Collects user-type dependencies referenced across all variants of a `data` declaration.
[[nodiscard]] AlVal xal_collect_variants_deps(auto vs, auto self_name, auto tmap, auto acc) {
  if (al_is_null(vs)) {
    return acc;
  } else {
    return xal_collect_variants_deps(
      al_tail(vs),
      self_name,
      tmap,
      xal_collect_tylist_deps(al_at_c<2>(al_head(vs)), self_name, tmap, acc)
    );
  }
}

/// Constructs the dependency graph among user-declared struct and data types for emission ordering.
[[nodiscard]] XalSymlistumap xal_build_tdecl_deps(std::vector<AlVal> tdecls, XalSymset tmap, XalSymlistumap depmap) {
  if (al_list_empty(tdecls)) {
    return depmap;
  } else {
    const auto td = al_head(tdecls);
    const auto kind = al_head(td);
    const auto rec = al_tail(td);
    const auto tn = al_at_c<0>(rec);
    const auto deps = al_if(al_eq(kind, al_sym("data")), [&]() { return xal_collect_variants_deps(al_at_c<1>(rec), tn, tmap, nullptr); }, [&]() { return xal_collect_tylist_deps(al_at_c<2>(rec), tn, tmap, nullptr); });
    return xal_build_tdecl_deps(al_tail(tdecls), tmap, al_put(depmap, tn, deps));
  }
}

/// Picks the next struct/data declaration whose referenced user types have already been emitted.
[[nodiscard]] AlVal xal_tdecl_topo_pick(auto rem, auto allowed, auto emitted, auto depmap, auto skipped) {
  if (al_is_null(rem)) {
    return al_cons(nullptr, al_reverse(skipped));
  } else {
    const auto td = al_head(rem);
    const auto tn = xal_tdecl_name(td);
    if (xal_deps_ready_p(al_get(depmap, tn), allowed, emitted)) {
      return al_cons(td, xal_append_fast(al_reverse(skipped), al_tail(rem)));
    } else {
      return xal_tdecl_topo_pick(al_tail(rem), allowed, emitted, depmap, al_cons(td, skipped));
    }
  }
}

/// Topologically sorts type declarations and fails closed on cyclic mutual type dependencies.
[[nodiscard]] AlVal xal_tdecl_topo_sort_loop(auto rem, auto allowed, auto emitted, auto depmap, auto acc) {
  if (al_is_null(rem)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto pick = xal_tdecl_topo_pick(rem, allowed, emitted, depmap, nullptr);
    if (al_is_null(al_head(pick))) {
      return al_cons(nullptr, al_cat("cyclic type dependency involving: ", al_str(xal_tdecl_name(al_head(rem)))));
    } else {
      const auto td = al_head(pick);
      const auto tn = xal_tdecl_name(td);
      return xal_tdecl_topo_sort_loop(
        al_tail(pick),
        allowed,
        al_put(emitted, tn, true),
        depmap,
        al_cons(td, acc)
      );
    }
  }
}

/// Orders struct and data declarations so Lean sees every referenced type before its dependents.
[[nodiscard]] AlVal xal_topo_sort_tdecls(auto tdecls) {
  const auto tmap = xal_build_tdecl_name_map(al_narrow<std::vector<AlVal>>(tdecls), AlMap{});
  const auto depmap = xal_build_tdecl_deps(al_narrow<std::vector<AlVal>>(tdecls), tmap, AlMap{});
  return xal_tdecl_topo_sort_loop(tdecls, tmap, AlMap{}, depmap, nullptr);
}

/// Pure-Int Expression Detector (for optional unboxed Int -> Int sibling emission)
/// Returns the 61-bit fixnum wrap modulus 2^61 computed via bigints to avoid fixnum overflow.
[[nodiscard]] AlVal xal_fx_mod_const() {
  return ((int64_t{1048576} * int64_t{1048576}) * int64_t{2097152});
}

/// Returns the signed 61-bit fixnum half-range 2^60.
[[nodiscard]] AlVal xal_fx_half_const() {
  return ((int64_t{1048576} * int64_t{1048576}) * int64_t{1048576});
}

/// Recognizes division and modulo operators that require nonzero divisors for total Int companions.
[[nodiscard]] AlVal xal_div_op_p(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("/"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("mod"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fx/"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fxmod"))) {
    return true;
  } else {
    return nullptr;
  }
}

/// Distinguishes fixnum division/modulo (whose divisor wraps mod 2^61) from unbounded division.
[[nodiscard]] AlVal xal_fx_div_op_p(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("fx/"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fxmod"))) {
    return true;
  } else {
    return nullptr;
  }
}

/// Tests whether a literal divisor evaluates to zero (including multiples of 2^61 for fixnum ops).
[[nodiscard]] AlVal xal_zero_lit_p(auto expr, auto is_fx) {
  return al_and(
    al_is_int(expr),
    [&]() -> AlVal {
      return (al_truthy(is_fx) ? (al_mod(expr, xal_fx_mod_const()) == int64_t{0}) : (expr == int64_t{0}));
    }
  );
}

/// Confirms a divisor is a compile-time nonzero integer literal so unboxed Int lowering cannot divide by zero.
[[nodiscard]] AlVal xal_nonzero_lit_p(auto expr, auto is_fx) {
  return (al_is_int(expr) && (!(al_truthy(xal_zero_lit_p(expr, is_fx)))));
}

/// Recognizes integer arithmetic/bitwise operators that strictly accept two arguments.
[[nodiscard]] AlVal xal_int_bin_only_op_p(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("/"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("mod"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fx/"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fxmod"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fxand"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fxor"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fxxor"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fxshl"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fxshr"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fxmulhi"))) {
    return true;
  } else {
    return nullptr;
  }
}

/// Recognizes integer arithmetic and bitwise operators eligible for unboxed Lean `Int` companion emission.
[[nodiscard]] AlVal xal_int_arith_op_p(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("+"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("-"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("*"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("/"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("mod"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fx+"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fx-"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fx*"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fx/"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fxmod"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fxand"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fxor"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fxxor"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fxshl"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fxshr"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fxmulhi"))) {
    return true;
  } else {
    return nullptr;
  }
}

/// Recognizes numeric comparison operators eligible as conditions inside unboxed `Int` expressions.
[[nodiscard]] AlVal xal_int_cmp_op_p(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("<"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym(">"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("<="))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym(">="))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("="))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fx<"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fx>"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fx<="))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fx>="))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fx="))) {
    return true;
  } else {
    return nullptr;
  }
}

/// Checks whether an `if` test is a binary integer comparison over pure-Int subexpressions.
[[nodiscard]] AlVal xal_pure_int_cond_p(auto expr, auto vars) {
  return al_and(
    al_is_pair(expr),
    [&]() -> AlVal {
      return al_and(
        al_is_sym(al_head(expr)),
        [&]() -> AlVal {
          return al_and(
            xal_int_cmp_op_p(al_head(expr)),
            [&]() -> AlVal {
              return al_and(
                (xal_proper_list_len(expr) == int64_t{3}),
                [&]() -> AlVal {
                  return al_and(
                    xal_pure_int_expr_p(al_nth(int64_t{1}, expr), vars),
                    [&]() -> AlVal {
                      return xal_pure_int_expr_p(al_nth(int64_t{2}, expr), vars);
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

/// Verifies that every argument expression in an integer operator call is pure-Int.
[[nodiscard]] AlVal xal_pure_int_args_p(auto args, auto vars) {
  if (al_is_null(args)) {
    return true;
  } else if (al_truthy(xal_pure_int_expr_p(al_head(args), vars))) {
    return xal_pure_int_args_p(al_tail(args), vars);
  } else {
    return nullptr;
  }
}

/// Checks that all let/let* bindings in a pure-Int function have integer-compatible types and values.
[[nodiscard]] AlVal xal_pure_int_binds_p(auto binds, auto vars, auto seq_p) {
  if (al_is_null(binds)) {
    return al_cons(true, vars);
  } else {
    const auto b = al_head(binds);
    const auto lp = al_if((al_is_pair(b) && (xal_proper_list_len(b) == int64_t{2})), [&]() { return xal_let_lhs_parts(al_head(b)); }, [&]() { return nullptr; });
    if ((!al_is_null(lp)) &&
      (al_is_null(al_at_c<1>(lp)) || al_eq(xal_scalar_kind(al_at_c<2>(lp)), al_sym("int"))) &&
      al_truthy(xal_pure_int_expr_p(al_head(al_tail(b)), vars))) {
      return xal_pure_int_binds_p(
        al_tail(binds),
        al_if(al_truthy(seq_p), [&]() { return al_cons(al_at_c<0>(lp), vars); }, [&]() { return vars; }),
        seq_p
      );
    } else {
      return al_cons(nullptr, nullptr);
    }
  }
}

/// Extracts bound variable names from a let binding list to extend the pure-Int variable environment.
[[nodiscard]] AlVal xal_bind_names(auto binds, auto acc) {
  if (al_is_null(binds)) {
    return acc;
  } else {
    const auto b = al_head(binds);
    const auto vsym = al_if(al_is_pair(b), [&]() { return xal_let_lhs_sym(al_head(b)); }, [&]() { return nullptr; });
    return xal_bind_names(
      al_tail(binds),
      al_if(al_is_null(vsym), [&]() { return acc; }, [&]() { return al_cons(vsym, acc); })
    );
  }
}

/// Decides whether an expression stays strictly within total unboxed `Int` arithmetic for companion emission.
[[nodiscard]] AlVal xal_pure_int_expr_p(auto expr, auto vars) {
  if (al_is_int(expr)) {
    return true;
  } else if (al_is_sym(expr)) {
    return (!(al_is_null(al_member(expr, vars))));
  } else if (!al_is_pair(expr)) {
    return nullptr;
  } else if (!al_is_sym(al_head(expr))) {
    return nullptr;
  } else if (!al_truthy(xal_proper_list_p(expr))) {
    return nullptr;
  } else {
    const auto hd = al_head(expr);
    const auto len = xal_proper_list_len(expr);
    if (al_truthy(xal_div_op_p(hd))) {
      return al_and(
        (len == int64_t{3}),
        [&]() -> AlVal {
          return al_and(
            xal_nonzero_lit_p(al_nth(int64_t{2}, expr), xal_fx_div_op_p(hd)),
            [&]() -> AlVal {
              return xal_pure_int_expr_p(al_nth(int64_t{1}, expr), vars);
            }
          );
        }
      );
    } else if (al_truthy(xal_int_bin_only_op_p(hd))) {
      return al_and(
        (len == int64_t{3}),
        [&]() -> AlVal {
          return xal_pure_int_args_p(al_tail(expr), vars);
        }
      );
    } else if (al_truthy(xal_int_arith_op_p(hd))) {
      return al_and(
        (len >= int64_t{2}),
        [&]() -> AlVal {
          return xal_pure_int_args_p(al_tail(expr), vars);
        }
      );
    } else if (al_eq(hd, al_sym("if")) && (len == int64_t{4})) {
      return al_and(
        xal_pure_int_cond_p(al_nth(int64_t{1}, expr), vars),
        [&]() -> AlVal {
          return al_and(
            xal_pure_int_expr_p(al_nth(int64_t{2}, expr), vars),
            [&]() -> AlVal {
              return xal_pure_int_expr_p(al_nth(int64_t{3}, expr), vars);
            }
          );
        }
      );
    } else if ((al_eq(hd, al_sym("let")) || al_eq(hd, al_sym("par-let"))) &&
      (len == int64_t{3}) &&
      al_truthy(xal_proper_list_p(al_head(al_tail(expr))))) {
      return al_and(
        xal_let_binds_no_dup_p(al_head(al_tail(expr)), AlMap{}),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto rb = xal_pure_int_binds_p(al_head(al_tail(expr)), vars, nullptr);
            return al_and(
              al_head(rb),
              [&]() -> AlVal {
                return xal_pure_int_expr_p(
                  al_nth(int64_t{2}, expr),
                  xal_bind_names(al_head(al_tail(expr)), vars)
                );
              }
            );
          }();
        }
      );
    } else if (al_eq(hd, al_sym("let*")) &&
      (len == int64_t{3}) &&
      al_truthy(xal_proper_list_p(al_head(al_tail(expr))))) {
      const auto rb = xal_pure_int_binds_p(al_head(al_tail(expr)), vars, true);
      return al_and(
        al_head(rb),
        [&]() -> AlVal {
          return xal_pure_int_expr_p(al_nth(int64_t{2}, expr), al_tail(rb));
        }
      );
    } else {
      return nullptr;
    }
  }
}

/// Tests whether a function has a single-expression pure-Int body eligible for an unboxed `_int` sibling.
[[nodiscard]] AlVal xal_defun_pure_int_p(auto d) {
  const auto params = al_at_c<1>(d);
  const auto body = al_at_c<2>(d);
  return al_and(
    (xal_proper_list_len(body) == int64_t{1}),
    [&]() -> AlVal {
      return xal_pure_int_expr_p(al_head(body), params);
    }
  );
}

/// Identifies Lean 4 reserved words, tactics, and kernel axioms that must be suffixed when sanitizing names.
[[nodiscard]] AlVal xal_lean_keyword_p(auto s) {
  const auto n = al_len(s);
  if ((n < int64_t{2}) || (n > int64_t{13})) {
    return nullptr;
  } else {
    const auto xar_case_k = al_at_c<0>(s);
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{97}:
        {
          return (al_equal(s, "abbrev") ||
            al_equal(s, "axiom") ||
            al_equal(s, "at") ||
            al_equal(s, "as") ||
            al_equal(s, "admit"));
        }
        case int64_t{98}:
        {
          return al_equal(s, "by");
        }
        case int64_t{99}:
        {
          return (al_equal(s, "class") || al_equal(s, "calc") || al_equal(s, "casesOn"));
        }
        case int64_t{100}:
        {
          return (al_equal(s, "def") || al_equal(s, "do") || al_equal(s, "deriving"));
        }
        case int64_t{101}:
        {
          return (al_equal(s, "end") ||
            al_equal(s, "else") ||
            al_equal(s, "example") ||
            al_equal(s, "extends") ||
            al_equal(s, "exists") ||
            al_equal(s, "export"));
        }
        case int64_t{102}:
        {
          return (al_equal(s, "fun") ||
            al_equal(s, "for") ||
            al_equal(s, "from") ||
            al_equal(s, "fuel") ||
            al_equal(s, "false") ||
            al_equal(s, "forall"));
        }
        case int64_t{104}:
        {
          return (al_equal(s, "have") || al_equal(s, "hiding"));
        }
        case int64_t{105}:
        {
          return (al_equal(s, "if") ||
            al_equal(s, "in") ||
            al_equal(s, "import") ||
            al_equal(s, "inductive") ||
            al_equal(s, "instance") ||
            al_equal(s, "is"));
        }
        case int64_t{108}:
        {
          return (al_equal(s, "let") || al_equal(s, "lemma"));
        }
        case int64_t{109}:
        {
          return (al_equal(s, "match") || al_equal(s, "mutual") || al_equal(s, "macro"));
        }
        case int64_t{110}:
        {
          return (al_equal(s, "namespace") || al_equal(s, "noncomputable") || al_equal(s, "noConfusion"));
        }
        case int64_t{111}:
        {
          return (al_equal(s, "open") || al_equal(s, "opaque") || al_equal(s, "of"));
        }
        case int64_t{112}:
        {
          return (al_equal(s, "partial") ||
            al_equal(s, "private") ||
            al_equal(s, "protected") ||
            al_equal(s, "prop"));
        }
        case int64_t{114}:
        {
          return (al_equal(s, "return") || al_equal(s, "rec") || al_equal(s, "renaming"));
        }
        case int64_t{115}:
        {
          return (al_equal(s, "structure") ||
            al_equal(s, "section") ||
            al_equal(s, "show") ||
            al_equal(s, "syntax") ||
            al_equal(s, "set_option") ||
            al_equal(s, "sorry") ||
            al_equal(s, "sorryAx"));
        }
        case int64_t{116}:
        {
          return (al_equal(s, "then") ||
            al_equal(s, "theorem") ||
            al_equal(s, "try") ||
            al_equal(s, "true") ||
            al_equal(s, "type") ||
            al_equal(s, "to"));
        }
        case int64_t{117}:
        {
          return (al_equal(s, "universe") || al_equal(s, "using"));
        }
        case int64_t{118}:
        {
          return al_equal(s, "variable");
        }
        case int64_t{119}:
        {
          return (al_equal(s, "with") || al_equal(s, "where"));
        }
        default: break;
      }
    }
    return nullptr;
  }
}

/// Checks whether a byte is an ASCII alphanumeric or underscore allowed directly in Lean identifiers.
[[nodiscard]] AlVal xal_is_ident_char(auto c) {
  return (((c >= int64_t{97}) && (c <= int64_t{122})) ||
    ((c >= int64_t{65}) && (c <= int64_t{90})) ||
    ((c >= int64_t{48}) && (c <= int64_t{57})) ||
    (c == int64_t{95}));
}

/// Translates Alien punctuation characters (`-`, `?`, `!`, `+`, etc.) into readable Lean identifier fragments.
[[nodiscard]] AlVal xal_san_char(auto c) {
  if (c == int64_t{45}) {
    return "_";
  } else if (c == int64_t{46}) {
    return "_";
  } else if (c == int64_t{47}) {
    return "_";
  } else if (c == int64_t{63}) {
    return "_p";
  } else if (c == int64_t{33}) {
    return "_bang";
  } else if (c == int64_t{43}) {
    return "_plus";
  } else if (c == int64_t{42}) {
    return "_star";
  } else if (c == int64_t{61}) {
    return "_eq";
  } else if (c == int64_t{60}) {
    return "_lt";
  } else if (c == int64_t{62}) {
    return "_gt";
  } else {
    return al_cat("_c", al_str(c), "_");
  }
}

/// Sanitizes each byte of a symbol name into a Lean-safe identifier string.
[[nodiscard]] AlVal xal_san_loop(auto s, auto i, auto n, auto start, auto acc) {
  if (i >= n) {
    if (al_is_null(acc) && (start == int64_t{0})) {
      return s;
    } else {
      const auto acc1 = al_if((start < n), [&]() { return al_cons(al_sub(s, start, n), acc); }, [&]() { return acc; });
      return al_bytes_concat(al_reverse(acc1));
    }
  } else {
    const auto c = al_at(s, i);
    if (al_truthy(xal_is_ident_char(c))) {
      return xal_san_loop(s, al_fx_add(i, int64_t{1}), n, start, acc);
    } else {
      const auto acc1 = al_if((i > start), [&]() { return al_cons(al_sub(s, start, i), acc); }, [&]() { return acc; });
      return xal_san_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        al_fx_add(i, int64_t{1}),
        al_cons(xal_san_char(c), acc1)
      );
    }
  }
}

/// Maps an Alien top-level or type symbol to a Lean 4 identifier while avoiding keywords and reserved prefixes.
[[nodiscard]] AlVal xal_lean_ident(auto sym) {
  const auto raw = al_if(al_is_sym(sym), [&]() { return al_str(sym); }, [&]() { return sym; });
  const auto san = xal_san_loop(raw, int64_t{0}, al_len(raw), int64_t{0}, nullptr);
  const auto san1 = al_if((al_len(san) == int64_t{0}), [&]() { return "v_empty"; }, [&]() { return san; });
  const auto c0 = al_at_c<0>(san1);
  const auto san2 = al_if(((c0 >= int64_t{48}) && (c0 <= int64_t{57})), [&]() { return al_cat("v_", san1); }, [&]() { return san1; });
  const auto san3 = [&]() -> AlVal {
    if (al_at_c<0>(san2) == int64_t{95}) {
      if (al_truthy(xal_str_starts_with_p(san2, "__xal_")) ||
        al_truthy(xal_str_starts_with_p(san2, "_xa_result")) ||
        al_truthy(xal_str_starts_with_p(san2, "_h_req")) ||
        al_equal(san2, "_h") ||
        al_equal(san2, "_")) {
        return al_cat("u", san2);
      } else {
        return san2;
      }
    } else {
      return san2;
    }
  }();
  if (al_truthy(xal_lean_keyword_p(san3))) {
    return al_cat(san3, "_v");
  } else {
    return san3;
  }
}

/// Encode lexical identifiers injectively in a namespace reserved by
/// xal-lean-ident. A local cannot capture a different local or an emitted helper.
[[nodiscard]] AlVal xal_var_encode_loop(auto raw, auto i, auto n, auto start, auto acc) {
  if (i >= n) {
    if (al_is_null(acc) && (start == int64_t{0})) {
      return raw;
    } else {
      const auto acc1 = al_if((start < n), [&]() { return al_cons(al_sub(raw, start, n), acc); }, [&]() { return acc; });
      return al_bytes_concat(al_reverse(acc1));
    }
  } else {
    const auto byte = al_at(raw, i);
    if (al_truthy(xal_is_ident_char(byte)) && (!(byte == int64_t{95}))) {
      return xal_var_encode_loop(raw, al_fx_add(i, int64_t{1}), n, start, acc);
    } else {
      const auto acc1 = al_if((i > start), [&]() { return al_cons(al_sub(raw, start, i), acc); }, [&]() { return acc; });
      return xal_var_encode_loop(
        raw,
        al_fx_add(i, int64_t{1}),
        n,
        al_fx_add(i, int64_t{1}),
        al_cons(al_cat("_", al_str(byte), "_"), acc1)
      );
    }
  }
}

/// Encodes a local variable name injectively into the `__xal_var_` namespace so locals cannot clash or shadow helpers.
[[nodiscard]] AlVal xal_lean_var(auto sym) {
  const auto raw = al_str(sym);
  return al_cat("__xal_var_", xal_var_encode_loop(raw, int64_t{0}, al_len(raw), int64_t{0}, nullptr));
}

/// Escapes quotes, backslashes, and control characters for Lean 4 string literals.
[[nodiscard]] AlVal xal_esc_loop(auto s, auto i, auto n, auto start, auto acc) {
  if (i >= n) {
    if (al_is_null(acc) && (start == int64_t{0})) {
      return s;
    } else {
      const auto acc1 = al_if((start < n), [&]() { return al_cons(al_sub(s, start, n), acc); }, [&]() { return acc; });
      return al_bytes_concat(al_reverse(acc1));
    }
  } else {
    const auto c = al_at(s, i);
    const auto esc = [&]() -> AlVal {
      const auto xar_case_k = c;
      if (al_is_int(xar_case_k)) {
        switch (al_int(xar_case_k)) {
          case int64_t{34}:
          {
            return "\\\"";
          }
          case int64_t{92}:
          {
            return "\\\\";
          }
          case int64_t{10}:
          {
            return "\\n";
          }
          case int64_t{13}:
          {
            return "\\r";
          }
          case int64_t{9}:
          {
            return "\\t";
          }
          default: break;
        }
      }
      return nullptr;
    }();
    if (al_is_null(esc)) {
      return xal_esc_loop(s, al_fx_add(i, int64_t{1}), n, start, acc);
    } else {
      const auto acc1 = al_if((i > start), [&]() { return al_cons(al_sub(s, start, i), acc); }, [&]() { return acc; });
      return xal_esc_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        al_fx_add(i, int64_t{1}),
        al_cons(esc, acc1)
      );
    }
  }
}

/// Wraps an Alien string in escaped double quotes for Lean 4 source emission.
[[nodiscard]] AlVal xal_lean_str(auto s) {
  return al_cat("\"", xal_esc_loop(s, int64_t{0}, al_len(s), int64_t{0}, nullptr), "\"");
}

/// Injective model tag of a data variant: the length-prefixed type name fixes the type/variant boundary, so
/// (data a_b (c)) and (data a (b_c)) get distinct tags (__data_3:a_b:c vs __data_1:a:b_c).  Only this prefix ever
/// starts a tag; every other AVal.err message is a short fixed word (type, div0, not-fixnum, ...).
[[nodiscard]] AlVal xal_data_tag(auto ty, auto variant) {
  return al_cat("__data_", al_str(al_len(al_str(ty))), ":", al_str(ty), ":", al_str(variant));
}

/// Formats a Lean 4 integer literal, parenthesizing negative numbers to prevent application precedence bugs.
[[nodiscard]] AlVal xal_lean_int(auto n) {
  if (n < int64_t{0}) {
    return al_cat("(", al_str(n), ")");
  } else {
    return al_str(n);
  }
}

/// Lists wildcard patterns for every `AVal` constructor to auto-generate off-diagonal `decAVal` branches.
[[nodiscard]] AlVal xal_aval_ctor_pats() {
  return al_list(
    ".nil",
    ".int _",
    ".float _",
    ".str _",
    ".sym _",
    ".pair _ _",
    ".vec _",
    ".rawStruct _ _ _",
    ".i64vec _",
    ".f64vec _",
    ".f32vec _",
    ".i32vec _",
    ".u8vec _",
    ".map _",
    ".err _",
    ".strbuf _"
  );
}

/// Prebuild the two fixed fragments of each disequality clause, sharing them across the matrix.
[[nodiscard]] AlVal xal_decaval_fragments(auto ps, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(ps);
    return xal_decaval_fragments(
      al_tail(ps),
      al_cons(al_cons(al_cat("  | ", p, ", "), al_cat(p, " => isFalse (by intro h; cases h)\n")), acc)
    );
  }
}

/// Emit the off-diagonal clauses in constructor order, omitting the shared diagonal entry.
[[nodiscard]] AlVal xal_decaval_offdiag_inner(auto p1, auto all, auto acc) {
  if (al_is_null(all)) {
    return acc;
  } else {
    const auto p2 = al_head(all);
    return xal_decaval_offdiag_inner(
      p1,
      al_tail(all),
      al_if(al_eq(p1, p2), [&]() { return acc; }, [&]() { return al_cons(al_tail(p2), al_cons(al_head(p1), acc)); })
    );
  }
}

/// Assemble the complete matrix in one final join to keep Lean branch order stable.
[[nodiscard]] AlVal xal_decaval_offdiag_loop(auto ps, auto all, auto acc) {
  if (al_is_null(ps)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    return xal_decaval_offdiag_loop(
      al_tail(ps),
      all,
      xal_decaval_offdiag_inner(al_head(ps), all, acc)
    );
  }
}

/// Generate every distinct constructor case so `DecidableEq AVal` needs no overlapping catch-all.
[[nodiscard]] AlVal xal_emit_decaval_offdiag() {
  const auto ps = xal_decaval_fragments(xal_aval_ctor_pats(), nullptr);
  return xal_decaval_offdiag_loop(ps, ps, nullptr);
}

/// Wave-T11 `fixnump` prelude chunk: `t` exactly for an exact integer inside Alien's 61-bit tagged-fixnum range
/// [-2^60, 2^60 - 1], so a wider BigInt, a float and every non-number are nil and a true `fixnump` test soundly
/// narrows an `int` or `num` value into the `i64` domain.
// local
[[nodiscard]] std::string xal_emit_prelude_fix61() {
  return al_bytes_concat(al_list(
    "@[simp] def aIsFix61 : AVal -> AVal\n",
    "  | AVal.int n => if decide (-1152921504606846976 ≤ n ∧ n ≤ 1152921504606846975) then aTrue else AVal.nil\n",
    "  | _ => AVal.nil\n"
  ));
}

/// Declare the boxed value type shared by the model and the generated definitions.
// local
[[nodiscard]] std::string xal_emit_prelude_aval() {
  return al_bytes_concat(al_list(
    "set_option linter.unusedVariables false\n",
    "set_option linter.unusedSectionVars false\n\n",
    "inductive AVal where\n",
    "  | nil : AVal\n",
    "  | int : Int -> AVal\n",
    "  | float : UInt64 -> AVal\n",
    "  | str : List UInt8 -> AVal\n",
    "  | sym : String -> AVal\n",
    "  | pair : AVal -> AVal -> AVal\n",
    "  | vec : List AVal -> AVal\n",
    "  | rawStruct : Nat -> String -> List AVal -> AVal\n",
    "  | i64vec : List Int -> AVal\n",
    "  | f64vec : List UInt64 -> AVal\n",
    "  | f32vec : List UInt32 -> AVal\n",
    "  | i32vec : List Int -> AVal\n",
    "  | u8vec : List Int -> AVal\n",
    "  | map : List (AVal × AVal) -> AVal\n",
    "  | err : String -> AVal\n",
    "  | strbuf : List UInt8 -> AVal\n",
    "  deriving Repr, BEq\n\n"
  ));
}

/// Emit structural DecidableEq for AVal separately from runtime value equality.
// local
[[nodiscard]] std::string xal_emit_prelude_decidable_equality() {
  return al_bytes_concat(al_list(
    "mutual\n",
    "def decAVal : (a b : AVal) -> Decidable (a = b)\n",
    "  | .nil, .nil => isTrue rfl\n",
    "  | .int a, .int b => if h : a = b then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
    "  | .float a, .float b => if h : a = b then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
    "  | .str a, .str b => if h : a = b then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
    "  | .sym a, .sym b => if h : a = b then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
    "  | .pair a1 a2, .pair b1 b2 =>\n",
    "    match decAVal a1 b1, decAVal a2 b2 with\n",
    "    | isTrue h1, isTrue h2 => isTrue (by subst h1; subst h2; rfl)\n",
    "    | isFalse h1, _ => isFalse (by intro he; cases he; exact h1 rfl)\n",
    "    | _, isFalse h2 => isFalse (by intro he; cases he; exact h2 rfl)\n",
    "  | .vec xs, .vec ys =>\n",
    "    match decAValList xs ys with\n",
    "    | isTrue h => isTrue (by subst h; rfl)\n",
    "    | isFalse h => isFalse (by intro he; cases he; exact h rfl)\n",
    "  | .rawStruct k1 t1 xs, .rawStruct k2 t2 ys =>\n",
    "    if hk : k1 = k2 then\n",
    "      if ht : t1 = t2 then\n",
    "        match decAValList xs ys with\n",
    "        | isTrue h => isTrue (by subst hk; subst ht; subst h; rfl)\n",
    "        | isFalse h => isFalse (by intro he; cases he; exact h rfl)\n",
    "      else isFalse (by intro he; cases he; exact ht rfl)\n",
    "    else isFalse (by intro he; cases he; exact hk rfl)\n",
    "  | .i64vec xs, .i64vec ys => if h : xs = ys then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
    "  | .f64vec xs, .f64vec ys => if h : xs = ys then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
    "  | .f32vec xs, .f32vec ys => if h : xs = ys then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
    "  | .i32vec xs, .i32vec ys => if h : xs = ys then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
    "  | .u8vec xs, .u8vec ys => if h : xs = ys then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
    "  | .map xs, .map ys =>\n",
    "    match decAValPairs xs ys with\n",
    "    | isTrue h => isTrue (by subst h; rfl)\n",
    "    | isFalse h => isFalse (by intro he; cases he; exact h rfl)\n",
    "  | .err a, .err b => if h : a = b then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
    "  | .strbuf a, .strbuf b => if h : a = b then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
    xal_emit_decaval_offdiag(),
    "def decAValList : (xs ys : List AVal) -> Decidable (xs = ys)\n",
    "  | [], [] => isTrue rfl\n",
    "  | x :: xs, y :: ys =>\n",
    "    match decAVal x y, decAValList xs ys with\n",
    "    | isTrue h1, isTrue h2 => isTrue (by subst h1; subst h2; rfl)\n",
    "    | isFalse h1, _ => isFalse (by intro he; cases he; exact h1 rfl)\n",
    "    | _, isFalse h2 => isFalse (by intro he; cases he; exact h2 rfl)\n",
    "  | [], _ :: _ | _ :: _, [] => isFalse (by intro h; cases h)\n",
    "def decAValPairs : (xs ys : List (AVal × AVal)) -> Decidable (xs = ys)\n",
    "  | [], [] => isTrue rfl\n",
    "  | (k1, v1) :: xs, (k2, v2) :: ys =>\n",
    "    match decAVal k1 k2, decAVal v1 v2, decAValPairs xs ys with\n",
    "    | isTrue hk, isTrue hv, isTrue hr => isTrue (by subst hk; subst hv; subst hr; rfl)\n",
    "    | isFalse hk, _, _ => isFalse (by intro he; cases he; exact hk rfl)\n",
    "    | _, isFalse hv, _ => isFalse (by intro he; cases he; exact hv rfl)\n",
    "    | _, _, isFalse hr => isFalse (by intro he; cases he; exact hr rfl)\n",
    "  | [], _ :: _ | _ :: _, [] => isFalse (by intro h; cases h)\n",
    "end\n\n",
    "instance : DecidableEq AVal := decAVal\n\n"
  ));
}

/// Declare the abstract interpreter for unmodelled values and the basic truth predicates.
// local
[[nodiscard]] std::string xal_emit_prelude_interpretation() {
  return al_bytes_concat(al_list(
    "instance : Inhabited AVal := ⟨AVal.nil⟩\n",
    "-- Unspecified operations take an explicit interpretation, with no global instance or default result.\n",
    "class AValModel where\n",
    "  unmodelled : String -> AVal -> AVal\n",
    "  isPid : AVal -> Bool\n",
    "  isUnmodelledTag : String -> AVal -> Bool\n\n",
    "variable [AValModel]\n\n",
    "def aUnmodelled (tag : String) (v : AVal) : AVal := AValModel.unmodelled tag v\n\n",
    "-- Arithmetic over two UNVALIDATED ints could operate on floats at runtime; leave its result unspecified.\n",
    "def aUtdInt (op : String) (a b : Int) : Int :=\n",
    "  match aUnmodelled op (AVal.pair (AVal.int a) (AVal.int b)) with\n",
    "  | AVal.int n => n\n",
    "  | _ => 0\n\n",
    "abbrev aTrue : AVal := AVal.sym \"t\"\n",
    "@[simp] def aBool (b : Bool) : AVal := if b then aTrue else AVal.nil\n",
    "@[simp] def aTruth : AVal -> Bool | AVal.nil => false | _ => true\n",
    "@[simp] def aIsErr : AVal -> Bool | AVal.err _ => true | _ => false\n",
    "@[simp] theorem aTruth_aBool (b : Bool) : aTruth (aBool b) = b := by cases b <;> rfl\n\n"
  ));
}

/// Emit exact arithmetic, wrapped fixnum operations, and scalar comparisons.
// local
[[nodiscard]] std::string xal_emit_prelude_numbers() {
  return al_bytes_concat(al_list(
    "@[simp] def aAdd : AVal -> AVal -> AVal | AVal.int a, AVal.int b => AVal.int (a + b) | AVal.float a, AVal.float b => AVal.float (Float.ofBits a + Float.ofBits b).toBits | _, _ => AVal.err \"type\"\n",
    "@[simp] def aSub : AVal -> AVal -> AVal | AVal.int a, AVal.int b => AVal.int (a - b) | AVal.float a, AVal.float b => AVal.float (Float.ofBits a - Float.ofBits b).toBits | _, _ => AVal.err \"type\"\n",
    "@[simp] def aMul : AVal -> AVal -> AVal | AVal.int a, AVal.int b => AVal.int (a * b) | AVal.float a, AVal.float b => AVal.float (Float.ofBits a * Float.ofBits b).toBits | _, _ => AVal.err \"type\"\n",
    "@[simp] def aDiv : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if b == 0 then AVal.err \"div0\" else AVal.int (Int.fdiv a b) | AVal.float a, AVal.float b => AVal.float (Float.ofBits a / Float.ofBits b).toBits | _, _ => AVal.err \"type\"\n",
    "@[simp] def aMod : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if b == 0 then AVal.err \"div0\" else AVal.int (Int.fmod a b) | _, _ => AVal.err \"type\"\n",
    "abbrev aFxModVal : Int := 2305843009213693952\n",
    "abbrev aFxHalf   : Int := 1152921504606846976\n",
    "@[simp] def aIsFix (n : Int) : Bool := decide (n >= -aFxHalf ∧ n < aFxHalf)\n",
    "@[simp] def aFxWrap (n : Int) : Int :=\n",
    "  let m := Int.emod n aFxModVal\n",
    "  if m >= aFxHalf then m - aFxModVal else m\n",
    "@[simp] def aFxAddInt (a b : Int) : Int := aFxWrap (aFxWrap a + aFxWrap b)\n",
    "@[simp] def aFxSubInt (a b : Int) : Int := aFxWrap (aFxWrap a - aFxWrap b)\n",
    "@[simp] def aFxMulInt (a b : Int) : Int := aFxWrap (aFxWrap a * aFxWrap b)\n",
    "-- rt_b_fxmulhi: floor(a * b / 2^60) of the exact product, wrapped like fx* (only -2^60 * -2^60 wraps).\n",
    "@[simp] def aFxMulHiInt (a b : Int) : Int := aFxWrap (Int.fdiv (aFxWrap a * aFxWrap b) aFxHalf)\n",
    "@[simp] def aFxDivInt (a b : Int) : Int :=\n",
    "  let b' := aFxWrap b\n",
    "  if b' == 0 then 0 else aFxWrap (Int.fdiv (aFxWrap a) b')\n",
    "private theorem aFxWrap_of_bounds {n : Int} (h1 : -aFxHalf ≤ n) (h2 : n < aFxHalf) : aFxWrap n = n := by\n",
    "  simp only [aFxWrap, aFxModVal, aFxHalf] at *\n",
    "  by_cases hn : 0 ≤ n\n",
    "  · have hm : Int.emod n 2305843009213693952 = n := Int.emod_eq_of_lt hn (by omega)\n",
    "    rw [hm]; split <;> omega\n",
    "  · have hm : Int.emod n 2305843009213693952 = n + 2305843009213693952 := by\n",
    "      have h1 : Int.emod (n + 2305843009213693952) 2305843009213693952 = Int.emod n 2305843009213693952 :=\n",
    "        Int.add_emod_right n 2305843009213693952\n",
    "      rw [← h1]; exact Int.emod_eq_of_lt (by omega) (by omega)\n",
    "    rw [hm]; split <;> omega\n",
    "private theorem aFxWrap_bound_lo (n : Int) : -aFxHalf ≤ aFxWrap n := by\n",
    "  simp only [aFxWrap, aFxModVal, aFxHalf]\n",
    "  have h0 : 0 ≤ Int.emod n 2305843009213693952 := Int.emod_nonneg n (by omega)\n",
    "  have h1 : Int.emod n 2305843009213693952 < 2305843009213693952 := Int.emod_lt_of_pos n (by omega)\n",
    "  split <;> omega\n",
    "private theorem aFxWrap_bound_hi (n : Int) : aFxWrap n < aFxHalf := by\n",
    "  simp only [aFxWrap, aFxModVal, aFxHalf]\n",
    "  have h0 : 0 ≤ Int.emod n 2305843009213693952 := Int.emod_nonneg n (by omega)\n",
    "  have h1 : Int.emod n 2305843009213693952 < 2305843009213693952 := Int.emod_lt_of_pos n (by omega)\n",
    "  split <;> omega\n",
    "private theorem aFxWrap_idem (n : Int) : aFxWrap (aFxWrap n) = aFxWrap n :=\n",
    "  aFxWrap_of_bounds (aFxWrap_bound_lo n) (aFxWrap_bound_hi n)\n",
    "private theorem aFxWrap_aFxAddInt (a b : Int) : aFxWrap (aFxAddInt a b) = aFxAddInt a b := aFxWrap_idem _\n",
    "private theorem aFxWrap_aFxSubInt (a b : Int) : aFxWrap (aFxSubInt a b) = aFxSubInt a b := aFxWrap_idem _\n",
    "private theorem aFxWrap_aFxMulInt (a b : Int) : aFxWrap (aFxMulInt a b) = aFxMulInt a b := aFxWrap_idem _\n",
    "private theorem aFxWrap_aFxDivInt (a b : Int) : aFxWrap (aFxDivInt a b) = aFxDivInt a b := by\n",
    "  simp only [aFxDivInt]; split\n",
    "  · exact aFxWrap_of_bounds (by simp only [aFxHalf]; omega) (by simp only [aFxHalf]; omega)\n",
    "  · exact aFxWrap_idem _\n",
    "private theorem aFxMulInt_of_small {a b : Int} (ha0 : -1000000000 ≤ a) (ha1 : a ≤ 1000000000) (hb0 : -1000000000 ≤ b) (hb1 : b ≤ 1000000000) : aFxMulInt a b = a * b := by\n",
    "  have hwa : aFxWrap a = a := aFxWrap_of_bounds (by simp only [aFxHalf]; omega) (by simp only [aFxHalf]; omega)\n",
    "  have hwb : aFxWrap b = b := aFxWrap_of_bounds (by simp only [aFxHalf]; omega) (by simp only [aFxHalf]; omega)\n",
    "  have h1 : 0 ≤ (1000000000 + a) * (1000000000 - b) := Int.mul_nonneg (by omega) (by omega)\n",
    "  have h2 : 0 ≤ (1000000000 - a) * (1000000000 + b) := Int.mul_nonneg (by omega) (by omega)\n",
    "  have h3 : (1000000000 + a) * (1000000000 - b) + (1000000000 - a) * (1000000000 + b) = 2000000000000000000 - 2 * (a * b) := by grind\n",
    "  have h4 : 0 ≤ (1000000000 + a) * (1000000000 + b) := Int.mul_nonneg (by omega) (by omega)\n",
    "  have h5 : 0 ≤ (1000000000 - a) * (1000000000 - b) := Int.mul_nonneg (by omega) (by omega)\n",
    "  have h6 : (1000000000 + a) * (1000000000 + b) + (1000000000 - a) * (1000000000 - b) = 2000000000000000000 + 2 * (a * b) := by grind\n",
    "  have hp1 : -aFxHalf ≤ a * b := by simp only [aFxHalf]; omega\n",
    "  have hp2 : a * b < aFxHalf := by simp only [aFxHalf]; omega\n",
    "  simp only [aFxMulInt, hwa, hwb, aFxWrap_of_bounds hp1 hp2]\n",
    "@[simp] def aFxModInt (a b : Int) : Int :=\n",
    "  let b' := aFxWrap b\n",
    "  if b' == 0 then 0 else aFxWrap (Int.fmod (aFxWrap a) b')\n",
    "@[simp] def aFxAndInt (a b : Int) : Int :=\n",
    "  aFxWrap (Int.ofNat ((Int.emod a aFxModVal).toNat &&& (Int.emod b aFxModVal).toNat))\n",
    "@[simp] def aFxOrInt (a b : Int) : Int :=\n",
    "  aFxWrap (Int.ofNat ((Int.emod a aFxModVal).toNat ||| (Int.emod b aFxModVal).toNat))\n",
    "@[simp] def aFxXorInt (a b : Int) : Int :=\n",
    "  aFxWrap (Int.ofNat ((Int.emod a aFxModVal).toNat ^^^ (Int.emod b aFxModVal).toNat))\n",
    "@[simp] def aFxShlInt (a b : Int) : Int :=\n",
    "  let s := (Int.emod (aFxWrap b) 64).toNat\n",
    "  aFxWrap (Int.ofNat ((Int.emod a aFxModVal).toNat <<< s))\n",
    "@[simp] def aFxShrInt (a b : Int) : Int :=\n",
    "  let s := (Int.emod (aFxWrap b) 64).toNat\n",
    "  aFxWrap (Int.fdiv (aFxWrap a) ((2 : Int) ^ s))\n",
    "@[simp] def aFxAdd : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then AVal.int (aFxAddInt a b) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
    "@[simp] def aFxSub : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then AVal.int (aFxSubInt a b) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
    "@[simp] def aFxMul : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then AVal.int (aFxMulInt a b) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
    "@[simp] def aFxMulHi : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then AVal.int (aFxMulHiInt a b) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
    "@[simp] def aFxDiv : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if !(aIsFix a && aIsFix b) then AVal.err \"not-fixnum\" else if b == 0 then AVal.err \"div0\" else AVal.int (aFxWrap (Int.fdiv a b)) | _, _ => AVal.err \"not-fixnum\"\n",
    "@[simp] def aFxMod : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if !(aIsFix a && aIsFix b) then AVal.err \"not-fixnum\" else if b == 0 then AVal.err \"div0\" else AVal.int (aFxWrap (Int.fmod a b)) | _, _ => AVal.err \"not-fixnum\"\n",
    "@[simp] def aFxAnd : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then AVal.int (aFxAndInt a b) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
    "@[simp] def aFxOr  : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then AVal.int (aFxOrInt a b) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
    "@[simp] def aFxXor : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then AVal.int (aFxXorInt a b) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
    "@[simp] def aFxShl : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then AVal.int (aFxShlInt a b) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
    "@[simp] def aFxShr : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then AVal.int (aFxShrInt a b) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
    "@[simp] def aFxShlLit : AVal -> Int -> AVal | AVal.int a, k => if aIsFix a then AVal.int (aFxShlInt a k) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
    "@[simp] def aFxShrLit : AVal -> Int -> AVal | AVal.int a, k => if aIsFix a then AVal.int (aFxShrInt a k) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
    "@[simp] def aLt : AVal -> AVal -> AVal | AVal.int a, AVal.int b => aBool (decide (a < b)) | AVal.float a, AVal.float b => aBool (Float.ofBits a < Float.ofBits b) | _, _ => AVal.err \"type\"\n",
    "@[simp] def aGt : AVal -> AVal -> AVal | AVal.int a, AVal.int b => aBool (decide (a > b)) | AVal.float a, AVal.float b => aBool (Float.ofBits b < Float.ofBits a) | _, _ => AVal.err \"type\"\n",
    "@[simp] def aLe : AVal -> AVal -> AVal | AVal.int a, AVal.int b => aBool (decide (a <= b)) | _, _ => AVal.err \"type\"\n",
    "@[simp] def aGe : AVal -> AVal -> AVal | AVal.int a, AVal.int b => aBool (decide (a >= b)) | _, _ => AVal.err \"type\"\n",
    "@[simp] def aNumEq : AVal -> AVal -> AVal | AVal.int a, AVal.int b => aBool (decide (a = b)) | AVal.float a, AVal.float b => aBool (Float.ofBits a == Float.ofBits b) | _, _ => AVal.err \"type\"\n",
    "@[simp] def aFxLt : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then aBool (decide (a < b)) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
    "@[simp] def aFxGt : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then aBool (decide (a > b)) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
    "@[simp] def aFxLe : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then aBool (decide (a <= b)) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
    "@[simp] def aFxGe : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then aBool (decide (a >= b)) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
    "@[simp] def aFxEq : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then aBool (decide (a = b)) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
    "@[simp] def aEq : AVal -> AVal -> AVal\n",
    "  | AVal.nil, AVal.nil => aTrue\n",
    "  | AVal.sym a, AVal.sym b => aBool (decide (a = b))\n",
    "  | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then aBool (decide (a = b)) else if aIsFix a || aIsFix b then AVal.nil else AVal.err \"eq-bigint\"\n",
    "  | AVal.nil, _ | _, AVal.nil | AVal.sym _, _ | _, AVal.sym _ => AVal.nil\n",
    "  | AVal.int a, _ => if aIsFix a then AVal.nil else AVal.err \"eq-bigint\"\n",
    "  | _, AVal.int b => if aIsFix b then AVal.nil else AVal.err \"eq-bigint\"\n",
    "  | _, _ => AVal.err \"eq-heap\"\n"
  ));
}

/// Emit recursive value equality and the NaN scans used by equality and map operations.
// local
[[nodiscard]] std::string xal_emit_prelude_value_equality() {
  return al_bytes_concat(al_list(
    "@[simp] def aPairListAny (p : AVal × AVal -> Bool) : List (AVal × AVal) -> Bool\n",
    "  | [] => false\n",
    "  | hd :: tl => p hd || aPairListAny p tl\n",
    "@[simp] def aPairListAll (p : AVal × AVal -> Bool) : List (AVal × AVal) -> Bool\n",
    "  | [] => true\n",
    "  | hd :: tl => p hd && aPairListAll p tl\n",
    "@[simp] def aF64ListEq : List UInt64 -> List UInt64 -> Bool\n",
    "  | [], [] => true\n",
    "  | x :: xs, y :: ys => (Float.ofBits x == Float.ofBits y) && aF64ListEq xs ys\n",
    "  | _, _ => false\n",
    "@[simp] def aF32ListEq : List UInt32 -> List UInt32 -> Bool\n",
    "  | [], [] => true\n",
    "  | x :: xs, y :: ys => ((Float32.ofBits x).toFloat == (Float32.ofBits y).toFloat) && aF32ListEq xs ys\n",
    "  | _, _ => false\n",
    "mutual\n",
    "@[simp] def aValEq : AVal -> AVal -> Bool\n",
    "  | .nil, .nil => true\n",
    "  | .int a, .int b => decide (a = b)\n",
    "  | .float a, .float b => Float.ofBits a == Float.ofBits b\n",
    "  | .str a, .str b => decide (a = b)\n",
    "  | .sym a, .sym b => decide (a = b)\n",
    "  | .pair a1 a2, .pair b1 b2 => aValEq a1 b1 && aValEq a2 b2\n",
    "  | .vec xs, .vec ys => aValListEq xs ys\n",
    "  | .rawStruct k1 t1 xs, .rawStruct k2 t2 ys => decide (k1 = k2 ∧ t1 = t2) && aValListEq xs ys\n",
    "  | .rawStruct _ t xs, .vec (.sym t' :: ys) => decide (t = t') && aValListEq xs ys\n",
    "  | .vec (.sym t' :: xs), .rawStruct _ t ys => decide (t' = t) && aValListEq xs ys\n",
    "  | .i64vec xs, .i64vec ys => decide (xs = ys)\n",
    "  | .f64vec xs, .f64vec ys => aF64ListEq xs ys\n",
    "  | .f32vec xs, .f32vec ys => aF32ListEq xs ys\n",
    "  | .i32vec xs, .i32vec ys => decide (xs = ys)\n",
    "  | .u8vec xs, .u8vec ys => decide (xs = ys)\n",
    "  | .map xs, .map ys => aMapFwdEq xs ys && aPairListAll (fun q => aMapMemEq xs q.1 q.2) ys\n",
    "  | .err a, .err b => decide (a = b)\n",
    "  | _, _ => false\n",
    "@[simp] def aValListEq : List AVal -> List AVal -> Bool\n",
    "  | [], [] => true\n",
    "  | x :: xs, y :: ys => aValEq x y && aValListEq xs ys\n",
    "  | _, _ => false\n",
    "@[simp] def aMapFwdEq : List (AVal × AVal) -> List (AVal × AVal) -> Bool\n",
    "  | [], _ => true\n",
    "  | (k, v) :: rest, ys => aPairListAny (fun q => aValEq k q.1 && aValEq v q.2) ys && aMapFwdEq rest ys\n",
    "@[simp] def aMapMemEq : List (AVal × AVal) -> AVal -> AVal -> Bool\n",
    "  | [], _, _ => false\n",
    "  | (k, v) :: rest, k', v' => (aValEq k k' && aValEq v v') || aMapMemEq rest k' v'\n",
    "end\n",
    "@[simp] def aF64IsNaN (b : UInt64) : Bool :=\n",
    "  ((b &&& (0x7FF0000000000000 : UInt64)) == (0x7FF0000000000000 : UInt64)) &&\n",
    "  ((b &&& (0x000FFFFFFFFFFFFF : UInt64)) != (0 : UInt64))\n",
    "@[simp] def aF32IsNaN (b : UInt32) : Bool :=\n",
    "  ((b &&& (0x7F800000 : UInt32)) == (0x7F800000 : UInt32)) &&\n",
    "  ((b &&& (0x007FFFFF : UInt32)) != (0 : UInt32))\n",
    "@[simp] def aF64ListHasNaN : List UInt64 -> Bool\n",
    "  | [] => false\n",
    "  | x :: xs => aF64IsNaN x || aF64ListHasNaN xs\n",
    "@[simp] def aF32ListHasNaN : List UInt32 -> Bool\n",
    "  | [] => false\n",
    "  | x :: xs => aF32IsNaN x || aF32ListHasNaN xs\n",
    "mutual\n",
    "-- A builder is also opaque here: runtime `equal` on a strbuf is unspecified, so every comparison with one\n",
    "-- (equal, case, assoc, member, map keys) stays model-dependent.\n",
    "@[simp] def aHasNaN : AVal -> Bool\n",
    "  | .float b => aF64IsNaN b\n",
    "  | .strbuf _ => true\n",
    "  | .f64vec xs => aF64ListHasNaN xs\n",
    "  | .f32vec xs => aF32ListHasNaN xs\n",
    "  | .pair a b => aHasNaN a || aHasNaN b\n",
    "  | .vec xs => aHasNaNList xs\n",
    "  | .rawStruct _ _ xs => aHasNaNList xs\n",
    "  | .map xs => aHasNaNPairs xs\n",
    "  | _ => false\n",
    "@[simp] def aHasNaNList : List AVal -> Bool\n",
    "  | [] => false\n",
    "  | x :: xs => aHasNaN x || aHasNaNList xs\n",
    "@[simp] def aHasNaNPairs : List (AVal × AVal) -> Bool\n",
    "  | [] => false\n",
    "  | (k, v) :: xs => aHasNaN k || aHasNaN v || aHasNaNPairs xs\n",
    "end\n"
  ));
}

/// Recognize the length-prefixed marker used for runtime ADT tags.
// local
[[nodiscard]] std::string xal_emit_prelude_data_tag_marker() {
  return al_bytes_concat(al_list(
    "@[simp] def aIsDataTagStr (s : String) : Bool :=\n",
    "  match s.toList with\n",
    "  | '_' :: '_' :: 'd' :: 'a' :: 't' :: 'a' :: '_' :: _ => true\n",
    "  | _ => false\n"
  ));
}

/// Emit guarded equality, pattern matching, and basic pair and predicate operations.
// local
[[nodiscard]] std::string xal_emit_prelude_matching() {
  return al_bytes_concat(al_list(
    "mutual\n",
    "@[simp] def aHasDataTagIntCmp : AVal -> AVal -> Bool\n",
    "  | .err s, .int _ => aIsDataTagStr s\n",
    "  | .int _, .err s => aIsDataTagStr s\n",
    "  | .pair a1 a2, .pair b1 b2 => aHasDataTagIntCmp a1 b1 || aHasDataTagIntCmp a2 b2\n",
    "  | .vec xs, .vec ys => decide (xs.length = ys.length) && aHasDataTagIntCmpList xs ys\n",
    "  | .rawStruct _ t xs, .vec (.sym t' :: ys) => decide (t = t' ∧ xs.length = ys.length) && aHasDataTagIntCmpList xs ys\n",
    "  | .vec (.sym t' :: xs), .rawStruct _ t ys => decide (t' = t ∧ xs.length = ys.length) && aHasDataTagIntCmpList xs ys\n",
    "  | .rawStruct k1 t1 xs, .rawStruct k2 t2 ys => decide (k1 = k2 ∧ t1 = t2 ∧ xs.length = ys.length) && aHasDataTagIntCmpList xs ys\n",
    "  | .map xs, .map ys => aHasDataTagIntCmpMap xs ys\n",
    "  | _, _ => false\n",
    "@[simp] def aHasDataTagIntCmpList : List AVal -> List AVal -> Bool\n",
    "  | [], [] => false\n",
    "  | x :: xs, y :: ys => aHasDataTagIntCmp x y || aHasDataTagIntCmpList xs ys\n",
    "  | _, _ => false\n",
    "@[simp] def aHasDataTagIntCmpMap : List (AVal × AVal) -> List (AVal × AVal) -> Bool\n",
    "  | [], _ => false\n",
    "  | (k, v) :: rest, ys => aPairListAny (fun q => aHasDataTagIntCmp k q.1 || aHasDataTagIntCmp v q.2) ys || aHasDataTagIntCmpMap rest ys\n",
    "end\n",
    "@[simp] def aEqual (a b : AVal) : AVal :=\n",
    "  if aHasNaN a || aHasNaN b then aUnmodelled \"equal-nan\" (AVal.pair a b)\n",
    "  else if aHasDataTagIntCmp a b then aUnmodelled \"equal-data-tag\" (AVal.pair a b)\n",
    "  else aBool (aValEq a b)\n",
    "-- An undecidable key comparison yields a marker over the scrutinee AND every remaining key: a 1-element list\n",
    "-- keeps the single-key \"case-opaque\" form expected by `alien-fuzz`'s `aCaseHit_int`, while multi-key lists use\n",
    "-- \"case-opaque-list\" over the remaining vector so neither later keys nor a 1-key vector can collide.\n",
    "@[simp] def aCaseHit (sc : AVal) : List AVal -> AVal\n",
    "  | [] => AVal.nil\n",
    "  | [k] =>\n",
    "    if aHasNaN sc || aHasNaN k || aHasDataTagIntCmp sc k then aUnmodelled \"case-opaque\" (AVal.pair sc k)\n",
    "    else if aValEq sc k then aTrue\n",
    "    else AVal.nil\n",
    "  | k :: k2 :: rest =>\n",
    "    if aHasNaN sc || aHasNaN k || aHasDataTagIntCmp sc k then aUnmodelled \"case-opaque-list\" (AVal.pair sc (AVal.vec (k :: k2 :: rest)))\n",
    "    else if aValEq sc k then aTrue\n",
    "    else aCaseHit sc (k2 :: rest)\n",
    "@[simp] def aPatEq (a b : AVal) : Option Bool :=\n",
    "  if aHasNaN a || aHasNaN b || aHasDataTagIntCmp a b then none else some (aValEq a b)\n",
    "@[simp] def aPatAnd : Option Bool -> Option Bool -> Option Bool\n",
    "  | some false, _ => some false\n",
    "  | some true, b => b\n",
    "  | none, some false => some false\n",
    "  | none, _ => none\n",
    "@[simp] def aPatOr : Option Bool -> Option Bool -> Option Bool\n",
    "  | some true, _ => some true\n",
    "  | some false, b => b\n",
    "  | none, _ => none\n",
    "-- Selects a `match` arm from its pattern test: a decided test picks the arm or the fallthrough outright, while\n",
    "-- an undecidable (none) test yields the model-dependent marker u, so BOTH the arm body and the fallthrough stay\n",
    "-- live under `if aTruth ...` and neither side's free variables can be discarded by the model.\n",
    "@[simp] def aPatTake : Option Bool -> AVal -> AVal\n",
    "  | some true, _ => aTrue\n",
    "  | some false, _ => AVal.nil\n",
    "  | none, u => u\n\n",
    "@[simp] def aCons (h t : AVal) : AVal := AVal.pair h t\n",
    "@[simp] def aCar : AVal -> AVal | AVal.pair h _ => h | _ => AVal.nil\n",
    "@[simp] def aListHeadOr : AVal -> AVal -> AVal | AVal.pair h _, _ => h | AVal.nil, d => d | _, _ => AVal.err \"list-head-or\"\n",
    "@[simp] def aCdr : AVal -> AVal | AVal.pair _ t => t | _ => AVal.nil\n",
    "@[simp] def aCadr (x : AVal) : AVal := aCar (aCdr x)\n",
    "@[simp] def aCddr (x : AVal) : AVal := aCdr (aCdr x)\n",
    "@[simp] def aCaar (x : AVal) : AVal := aCar (aCar x)\n",
    "@[simp] def aCdar (x : AVal) : AVal := aCdr (aCar x)\n",
    "@[simp] def aList : List AVal -> AVal | [] => AVal.nil | h :: t => AVal.pair h (aList t)\n",
    "@[simp] def aNull : AVal -> AVal | AVal.nil => aTrue | _ => AVal.nil\n",
    "@[simp] def aNot (x : AVal) : AVal := aBool (!aTruth x)\n",
    "@[simp] def aPairp : AVal -> AVal | AVal.pair _ _ => aTrue | _ => AVal.nil\n",
    "@[simp] def aNumP : AVal -> AVal | AVal.int _ => aTrue | _ => AVal.nil\n",
    xal_emit_prelude_fix61(),
    "@[simp] def aSymP : AVal -> AVal | AVal.sym _ => aTrue | _ => AVal.nil\n",
    "@[simp] def aStrP : AVal -> AVal | AVal.str _ => aTrue | _ => AVal.nil\n",
    "@[simp] def aVecP : AVal -> AVal | AVal.vec _ => aTrue | AVal.rawStruct _ _ _ => aTrue | _ => AVal.nil\n",
    "@[simp] def aI64VecP : AVal -> AVal | AVal.i64vec _ => aTrue | _ => AVal.nil\n",
    "@[simp] def aF64VecP : AVal -> AVal | AVal.f64vec _ => aTrue | _ => AVal.nil\n",
    "@[simp] def aF32VecP : AVal -> AVal | AVal.f32vec _ => aTrue | _ => AVal.nil\n",
    "@[simp] def aI32VecP : AVal -> AVal | AVal.i32vec _ => aTrue | _ => AVal.nil\n",
    "@[simp] def aU8VecP : AVal -> AVal | AVal.u8vec _ => aTrue | _ => AVal.nil\n",
    "@[simp] def aMapP : AVal -> AVal | AVal.map _ => aTrue | _ => AVal.nil\n\n"
  ));
}

/// Emit map operations and the disjoint-key rewrite laws in the equality stage.
// local
[[nodiscard]] std::string xal_emit_prelude_maps() {
  return al_bytes_concat(al_list(
    "-- Keep common scalar keys reducible in kernel computations. Compound keys use native structural equality.\n",
    "@[simp] def aKeyEq : AVal -> AVal -> Bool\n",
    "  | .sym x, .sym y => decide (x = y)\n",
    "  | .str x, .str y => decide (x = y)\n",
    "  | .int x, .int y => decide (x = y)\n",
    "  | .nil, .nil => true\n",
    "  | x, y => aValEq x y\n",
    "@[simp] def aMapEmpty : AVal := AVal.map []\n",
    "@[simp] def aMapAnyDataTagCmp (k : AVal) : List (AVal × AVal) -> Bool\n",
    "  | [] => false\n",
    "  | (k', _) :: rest => aHasDataTagIntCmp k k' || aMapAnyDataTagCmp k rest\n",
    "@[simp] theorem aMapAnyDataTagCmp_sym (s : String) (kvs : List (AVal × AVal)) :\n",
    "    aMapAnyDataTagCmp (AVal.sym s) kvs = false := by\n",
    "  induction kvs with | nil => rfl | cons hd tl ih => simp [aMapAnyDataTagCmp, aHasDataTagIntCmp, ih]\n",
    "@[simp] theorem aMapAnyDataTagCmp_str (s : List UInt8) (kvs : List (AVal × AVal)) :\n",
    "    aMapAnyDataTagCmp (AVal.str s) kvs = false := by\n",
    "  induction kvs with | nil => rfl | cons hd tl ih => simp [aMapAnyDataTagCmp, aHasDataTagIntCmp, ih]\n",
    "@[simp] theorem aMapAnyDataTagCmp_nil (kvs : List (AVal × AVal)) :\n",
    "    aMapAnyDataTagCmp AVal.nil kvs = false := by\n",
    "  induction kvs with | nil => rfl | cons hd tl ih => simp [aMapAnyDataTagCmp, aHasDataTagIntCmp, ih]\n",
    "@[simp] def aMapGetList (k : AVal) : List (AVal × AVal) -> AVal\n",
    "  | [] => AVal.nil\n",
    "  | (k', v') :: rest => if aKeyEq k k' then v' else aMapGetList k rest\n",
    "@[simp] def aMapGet : AVal -> AVal -> AVal\n",
    "  | AVal.map kvs, k => if aHasNaN k then aUnmodelled \"map-get-nan\" (AVal.pair (AVal.map kvs) k) else if aMapAnyDataTagCmp k kvs then aUnmodelled \"map-get-data-tag\" (AVal.pair (AVal.map kvs) k) else aMapGetList k kvs\n",
    "  | _, _ => AVal.nil\n",
    "@[simp] def aMapGetOrList (k d : AVal) : List (AVal × AVal) -> AVal\n",
    "  | [] => d\n",
    "  | (k', v') :: rest => if aKeyEq k k' then v' else aMapGetOrList k d rest\n",
    "-- Wave-T15: call-by-value `map-get-or` evaluates all three arguments, so an error in any of them propagates\n",
    "-- even when the key is present (a trapping default is never discarded).\n",
    "@[simp] def aMapGetOr : AVal -> AVal -> AVal -> AVal\n",
    "  | AVal.err e, _, _ => AVal.err e\n",
    "  | _, AVal.err e, _ => AVal.err e\n",
    "  | _, _, AVal.err e => AVal.err e\n",
    "  | AVal.map kvs, k, d => if aHasNaN k then aUnmodelled \"map-get-or-nan\" (AVal.pair (AVal.map kvs) k) else if aMapAnyDataTagCmp k kvs then aUnmodelled \"map-get-or-data-tag\" (AVal.pair (AVal.map kvs) k) else aMapGetOrList k d kvs\n",
    "  | _, _, _ => AVal.err \"map-get-or\"\n",
    "@[simp] def aMapRemoveList (k : AVal) : List (AVal × AVal) -> List (AVal × AVal)\n",
    "  | [] => []\n",
    "  | (k', v') :: rest => if aKeyEq k k' then aMapRemoveList k rest else (k', v') :: aMapRemoveList k rest\n",
    "@[simp] def aMapPut : AVal -> AVal -> AVal -> AVal\n",
    "  | AVal.map kvs, k, v => if aHasNaN k then aUnmodelled \"map-put-nan\" (AVal.pair (AVal.map kvs) (AVal.pair k v)) else if aMapAnyDataTagCmp k kvs then aUnmodelled \"map-put-data-tag\" (AVal.pair (AVal.map kvs) (AVal.pair k v)) else AVal.map ((k, v) :: aMapRemoveList k kvs)\n",
    "  | m, k, v => if aHasNaN k then aUnmodelled \"map-put-nan\" (AVal.pair m (AVal.pair k v)) else AVal.map [(k, v)]\n",
    "@[simp] def aMapHasList (k : AVal) : List (AVal × AVal) -> Bool\n",
    "  | [] => false\n",
    "  | (k', _) :: rest => if aKeyEq k k' then true else aMapHasList k rest\n",
    "@[simp] def aMapHas : AVal -> AVal -> AVal\n",
    "  | AVal.map kvs, k => if aHasNaN k then aUnmodelled \"map-has-nan\" (AVal.pair (AVal.map kvs) k) else if aMapAnyDataTagCmp k kvs then aUnmodelled \"map-has-data-tag\" (AVal.pair (AVal.map kvs) k) else aBool (aMapHasList k kvs)\n",
    "  | _, _ => AVal.nil\n",
    "@[simp] def aMapDel : AVal -> AVal -> AVal\n",
    "  | AVal.map kvs, k => if aHasNaN k then aUnmodelled \"map-del-nan\" (AVal.pair (AVal.map kvs) k) else if aMapAnyDataTagCmp k kvs then aUnmodelled \"map-del-data-tag\" (AVal.pair (AVal.map kvs) k) else AVal.map (aMapRemoveList k kvs)\n",
    "  | _, _ => AVal.map []\n",
    "@[simp] def aMapLen : AVal -> AVal | AVal.map kvs => AVal.int kvs.length | _ => AVal.nil\n",
    "-- Wave-T15 record predicates: boolean presence, no duplicate keys, and the entry count as a Nat.\n",
    "@[simp] def aMapHasB : AVal -> AVal -> Bool | AVal.map kvs, k => aMapHasList k kvs | _, _ => false\n",
    "@[simp] def aMapNoDupList : List (AVal × AVal) -> Bool\n",
    "  | [] => true\n",
    "  | (k, _) :: rest => !(aMapHasList k rest) && aMapNoDupList rest\n",
    "@[simp] def aMapNoDup : AVal -> Bool | AVal.map kvs => aMapNoDupList kvs | _ => false\n",
    "@[simp] def aMapLenN : AVal -> Nat | AVal.map kvs => kvs.length | _ => 0\n",
    "-- Distinct key classes share no matching stored key.\n",
    "def aKeysDisjoint (k1 k2 : AVal) : Prop :=\n",
    "  aKeyEq k2 k1 = false ∧ ∀ key, aKeyEq k1 key = true → aKeyEq k2 key = false\n",
    "@[simp] theorem aMapGetList_remove_ne (k1 k2 : AVal) (kvs : List (AVal × AVal)) (h : aKeysDisjoint k1 k2) :\n",
    "    aMapGetList k2 (aMapRemoveList k1 kvs) = aMapGetList k2 kvs := by\n",
    "  induction kvs with\n",
    "  | nil => rfl\n",
    "  | cons hd tl ih =>\n",
    "    obtain ⟨k, v⟩ := hd\n",
    "    cases hk : aKeyEq k1 k with\n",
    "    | false => simp [-aKeyEq, aMapGetList, aMapRemoveList, hk, ih]\n",
    "    | true => simp [-aKeyEq, aMapGetList, aMapRemoveList, hk, h.2 k hk, ih]\n",
    "@[simp] theorem aMapGetOrList_remove_ne (k1 k2 d : AVal) (kvs : List (AVal × AVal)) (h : aKeysDisjoint k1 k2) :\n",
    "    aMapGetOrList k2 d (aMapRemoveList k1 kvs) = aMapGetOrList k2 d kvs := by\n",
    "  induction kvs with\n",
    "  | nil => rfl\n",
    "  | cons hd tl ih =>\n",
    "    obtain ⟨k, v⟩ := hd\n",
    "    cases hk : aKeyEq k1 k with\n",
    "    | false => simp [-aKeyEq, aMapGetOrList, aMapRemoveList, hk, ih]\n",
    "    | true => simp [-aKeyEq, aMapGetOrList, aMapRemoveList, hk, h.2 k hk, ih]\n",
    "@[simp] theorem aMapHasList_remove_ne (k1 k2 : AVal) (kvs : List (AVal × AVal)) (h : aKeysDisjoint k1 k2) :\n",
    "    aMapHasList k2 (aMapRemoveList k1 kvs) = aMapHasList k2 kvs := by\n",
    "  induction kvs with\n",
    "  | nil => rfl\n",
    "  | cons hd tl ih =>\n",
    "    obtain ⟨k, v⟩ := hd\n",
    "    cases hk : aKeyEq k1 k with\n",
    "    | false => simp [-aKeyEq, aMapHasList, aMapRemoveList, hk, ih]\n",
    "    | true => simp [-aKeyEq, aMapHasList, aMapRemoveList, hk, h.2 k hk, ih]\n"
  ));
}

/// Emit vector reads and runtime shape guards for typed values.
// local
[[nodiscard]] std::string xal_emit_prelude_shapes() {
  return al_bytes_concat(al_list(
    "-- aVecRaw: raw element read (used only by data-constructor tag tests). A data-constructor tag is a runtime-assigned\n",
    "-- numeric id (compilation dependent, printed as a number), modelled by the err marker `AVal.err tag`; aVecRef therefore\n",
    "-- returns the model-dependent aUnmodelled for any err element (a data tag, or the product of a trap).\n",
    "@[simp] def aVecRaw : AVal -> AVal -> AVal\n",
    "  | AVal.err e, _ => AVal.err e\n",
    "  | AVal.vec xs, AVal.int i =>\n",
    "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
    "    if ridx < 0 then AVal.nil else (xs[ridx.toNat]?.getD AVal.nil)\n",
    "  | AVal.rawStruct _ tag fs, AVal.int i =>\n",
    "    let xs := AVal.sym tag :: fs\n",
    "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
    "    if ridx < 0 then AVal.nil else (xs[ridx.toNat]?.getD AVal.nil)\n",
    "  | _, _ => AVal.nil\n",
    "@[simp] def aVecRef (v i : AVal) : AVal :=\n",
    "  match aVecRaw v i with\n",
    "  | AVal.err _ => aUnmodelled \"vec-ref-err\" (AVal.pair v i)\n",
    "  | x => x\n",
    "@[simp] def aPatDataTag (sv : AVal) (tag : String) : Option Bool :=\n",
    "  match aVecRaw sv (AVal.int 0) with\n",
    "  | AVal.err t => if aIsDataTagStr t then some (decide (t = tag)) else some false\n",
    "  | AVal.int _ => none\n",
    "  | _ => some false\n",
    "@[simp] def aVecGetOr (v i d : AVal) : AVal :=\n",
    "  match v, i with\n",
    "  | AVal.err _, _ => aUnmodelled \"vec-get-or-err\" (AVal.pair v i)\n",
    "  | AVal.vec xs, AVal.int idx =>\n",
    "    let ridx := if idx < 0 then idx + Int.ofNat xs.length else idx\n",
    "    if ridx < 0 then d\n",
    "    else match xs[ridx.toNat]? with\n",
    "      | none => d\n",
    "      | some (AVal.err _) => aUnmodelled \"vec-get-or-err\" (AVal.pair v i)\n",
    "      | some x => x\n",
    "  | AVal.vec _, _ => AVal.err \"vec-get-or-index\"\n",
    "  | AVal.rawStruct _ tag fs, AVal.int idx =>\n",
    "    let xs := AVal.sym tag :: fs\n",
    "    let ridx := if idx < 0 then idx + Int.ofNat xs.length else idx\n",
    "    if ridx < 0 then d\n",
    "    else match xs[ridx.toNat]? with\n",
    "      | none => d\n",
    "      | some (AVal.err _) => aUnmodelled \"vec-get-or-err\" (AVal.pair v i)\n",
    "      | some x => x\n",
    "  | AVal.rawStruct _ _ _, _ => AVal.err \"vec-get-or-index\"\n",
    "  | _, _ => AVal.err \"vec-get-or-vec\"\n",
    "@[simp] def aVecLen : AVal -> AVal\n",
    "  | AVal.vec xs => AVal.int xs.length\n",
    "  | AVal.rawStruct _ _ fs => AVal.int (fs.length + 1)\n",
    "  | _ => AVal.nil\n",
    "-- Typed i64 range guards (runtime: a typed i64 parameter / return / struct or data field outside the 61-bit fixnum range\n",
    "-- raises \"i64 overflow\"; all-i64 (raw) struct fields accept the full signed 64-bit range; a non-integer raises a type\n",
    "-- error).  A violated guard yields the unspecified-behaviour marker AVal.err or model-dependent aUnmodelled.\n",
    "@[simp] def aIn61 : AVal -> Bool\n",
    "  | AVal.int n => decide (-1152921504606846976 <= n ∧ n <= 1152921504606846975)\n",
    "  | _ => false\n",
    "@[simp] def aIn64 : AVal -> Bool\n",
    "  | AVal.int n => decide (-9223372036854775808 <= n ∧ n <= 9223372036854775807)\n",
    "  | _ => false\n",
    "-- Wave-T11 exact `int` and numeric `num`: an `int` is an arbitrary-precision mathematical integer with NO\n",
    "-- fix61 range (a typed `int` parameter / return / field only has to BE an integer at runtime), and a `num`\n",
    "-- is the numeric union i64 | int | f64.  Neither carries a 61-bit assumption, so no fx wrap/trap fact is\n",
    "-- ever available from them; the extractor fails closed on every fx op over `int` and on all arithmetic\n",
    "-- over `num` instead of modelling it.\n",
    "@[simp] def aIsInt : AVal -> Bool | AVal.int _ => true | _ => false\n",
    "@[simp] def aIsNum : AVal -> Bool | AVal.int _ => true | AVal.float _ => true | _ => false\n",
    "@[simp] def aGuard (ok : Bool) (v : AVal) : AVal := if ok then v else AVal.err \"i64-range\"\n",
    "@[simp] def aRet61 (v : AVal) : AVal := if aIn61 v then v else AVal.err \"i64-range\"\n",
    "@[simp] def aGuardTy (ok : Bool) (x v : AVal) : AVal := if ok then v else aUnmodelled \"type\" (AVal.pair x v)\n",
    "@[simp] def aGuardUnion (ok : Bool) (x v : AVal) : AVal := if ok then v else aUnmodelled \"union\" (AVal.pair x v)\n",
    "@[simp] def aGuardUnmodelled (tag : String) (x v : AVal) : AVal := aUnmodelled tag (AVal.pair x v)\n",
    "@[simp] def aGuardOptUnmodelled (tag : String) (x v : AVal) : AVal :=\n",
    "  match x with\n",
    "  | AVal.nil => v\n",
    "  | _ => aUnmodelled tag (AVal.pair x v)\n",
    "def aIsPid (v : AVal) : Bool := AValModel.isPid v\n"
  ));
}

/// Connect the truth predicate to the canonical true and nil values.
// local
[[nodiscard]] std::string xal_emit_prelude_truth_if() {
  return al_bytes_concat(al_list("@[simp] theorem aTruth_if_true_nil (b : Bool) : (match (if b = true then aTrue else AVal.nil) with | AVal.nil => false | _ => true) = b := by cases b <;> rfl\n"));
}

/// Emit vector writes and the remaining typed container and data guards.
// local
[[nodiscard]] std::string xal_emit_prelude_shape_predicates() {
  return al_bytes_concat(al_list(
    "def aIsUnmodelledTag (tag : String) (v : AVal) : Bool := AValModel.isUnmodelledTag tag v\n",
    "@[simp] def aIsBoolMember : AVal -> Bool\n",
    "  | AVal.nil => true\n",
    "  | AVal.sym \"t\" => true\n",
    "  | v => aIsUnmodelledTag \"bool\" v\n",
    "@[simp] def aIsUnion : List (AVal -> Bool) -> AVal -> Bool\n",
    "  | [], _ => false\n",
    "  | p :: ps, v => p v || aIsUnion ps v\n",
    "@[simp] def aIsFloat : AVal -> Bool | AVal.float _ => true | _ => false\n",
    "@[simp] def aVecSet : AVal -> AVal -> AVal -> AVal\n",
    "  | AVal.vec xs, AVal.int i, v =>\n",
    "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
    "    if ridx < 0 then AVal.vec xs else AVal.vec (xs.set ridx.toNat v)\n",
    "  | AVal.rawStruct k tag fs, AVal.int i, v =>\n",
    "    let n := fs.length + 1\n",
    "    let ridx := if i < 0 then i + Int.ofNat n else i\n",
    "    if ridx < 0 || ridx >= Int.ofNat n then AVal.err \"oob\"\n",
    "    else if ridx == 0 then AVal.vec (v :: fs)\n",
    "    else\n",
    "      let fs' := fs.set (ridx - 1).toNat v\n",
    "      if k == 0 && aIn64 v then AVal.rawStruct 0 tag fs'\n",
    "      else if k == 1 && aIsFloat v then AVal.rawStruct 1 tag fs'\n",
    "      else AVal.vec (AVal.sym tag :: fs')\n",
    "  | AVal.rawStruct _ _ _, _, _ => AVal.err \"oob\"\n",
    "  | x, _, _ => x\n",
    "@[simp] def aIsStr : AVal -> Bool | AVal.str _ => true | _ => false\n",
    "@[simp] def aIsSym : AVal -> Bool | AVal.sym _ => true | _ => false\n",
    "@[simp] def aIsPair : AVal -> Bool | AVal.pair _ _ => true | _ => false\n",
    "@[simp] def aIsList : AVal -> Bool | AVal.nil => true | AVal.pair _ _ => true | _ => false\n",
    "@[simp] def aIsVec : AVal -> Bool | AVal.vec _ => true | AVal.rawStruct _ _ _ => true | _ => false\n",
    "@[simp] def aIsPvec : AVal -> Bool\n",
    "  | AVal.vec [AVal.sym \"__pvec\", AVal.int cnt, AVal.int sh, root, AVal.vec tail] =>\n",
    "    decide (0 <= cnt ∧ cnt <= 1152921504606846975 ∧ 5 <= sh ∧ sh <= 60 ∧ sh % 5 = 0 ∧ tail.length = 32) &&\n",
    "    (match root with | AVal.nil => true | AVal.vec r => decide (r.length = 32) | _ => false)\n",
    "  | _ => false\n",
    "@[simp] def aIsMap : AVal -> Bool | AVal.map _ => true | _ => false\n",
    "@[simp] def aIsI64Vec : AVal -> Bool | AVal.i64vec _ => true | _ => false\n",
    "@[simp] def aIsF64Vec : AVal -> Bool | AVal.f64vec _ => true | _ => false\n",
    "@[simp] def aIsF32Vec : AVal -> Bool | AVal.f32vec _ => true | _ => false\n",
    "@[simp] def aIsI32Vec : AVal -> Bool | AVal.i32vec _ => true | _ => false\n",
    "@[simp] def aIsU8Vec : AVal -> Bool | AVal.u8vec _ => true | _ => false\n",
    "@[simp] def aIsOpt (p : AVal -> Bool) : AVal -> Bool\n",
    "  | AVal.nil => true\n",
    "  | v => p v\n",
    "@[simp] def aIsTuple (n : Nat) : AVal -> Bool\n",
    "  | AVal.vec xs => decide (xs.length = n)\n",
    "  | _ => false\n",
    "-- Plain-vec length guard matching AOT's subtag-104 check (rejects rawStruct subtags 120/152;\n",
    "-- boxed structs are subtag-104 vectors of nf + 1 elements incl. their slot-0 tag, matching aIsTuple and vec-len).\n",
    "@[simp] def aIsVecLen (n : Nat) : AVal -> Bool\n",
    "  | AVal.vec xs => decide (xs.length = n)\n",
    "  | _ => false\n",
    "@[simp] def aIsI64VecLen (n : Nat) : AVal -> Bool\n",
    "  | AVal.i64vec xs => decide (xs.length = n)\n",
    "  | _ => false\n",
    "@[simp] def aIsI32VecLen (n : Nat) : AVal -> Bool\n",
    "  | AVal.i32vec xs => decide (xs.length = n)\n",
    "  | _ => false\n",
    "@[simp] def aIsU8VecLen (n : Nat) : AVal -> Bool\n",
    "  | AVal.u8vec xs => decide (xs.length = n)\n",
    "  | _ => false\n",
    "@[simp] def aIsF64VecLen (n : Nat) : AVal -> Bool\n",
    "  | AVal.f64vec xs => decide (xs.length = n)\n",
    "  | _ => false\n",
    "@[simp] def aIsF32VecLen (n : Nat) : AVal -> Bool\n",
    "  | AVal.f32vec xs => decide (xs.length = n)\n",
    "  | _ => false\n",
    "@[simp] def aIsRawStruct (kind : Nat) (tag : String) (nf : Nat) : AVal -> Bool\n",
    "  | AVal.rawStruct k t fs => decide (k = kind ∧ t = tag ∧ fs.length = nf)\n",
    "  | _ => false\n",
    "@[simp] def aIsBoxedStruct (tag : String) (nf : Nat) : AVal -> Bool\n",
    "  | AVal.vec (AVal.sym t :: fs) => decide (t = tag ∧ fs.length = nf)\n",
    "  | _ => false\n",
    "@[simp] def aIsDataTag (tag : String) : AVal -> Bool\n",
    "  | AVal.vec (AVal.err t :: _) => if aIsDataTagStr t then decide (t = tag) else false\n",
    "  | AVal.vec (AVal.int k :: rest) => aIsUnmodelledTag (\"data:\" ++ tag) (AVal.vec (AVal.int k :: rest))\n",
    "  | _ => false\n"
  ));
}

/// Emit lane-specific vector models without changing the staged module boundary.
// local
[[nodiscard]] std::string xal_emit_prelude_vectors() {
  return al_bytes_concat(al_list(
    "@[simp] def aI64VecMake : AVal -> AVal -> AVal\n",
    "  | AVal.int n, AVal.int v => if n < 0 then AVal.nil else AVal.i64vec (List.replicate n.toNat v)\n",
    "  | _, _ => AVal.err \"type\"\n",
    "@[simp] def aPairListToInts : AVal -> List Int\n",
    "  | AVal.pair (AVal.int h) t => h :: aPairListToInts t\n",
    "  | AVal.pair _ t => 0 :: aPairListToInts t\n",
    "  | _ => []\n",
    "@[simp] def aI64VecFromList (xs : AVal) : AVal := AVal.i64vec (aPairListToInts xs)\n",
    "@[simp] def aI64VecLen : AVal -> AVal | AVal.i64vec xs => AVal.int xs.length | _ => AVal.err \"type\"\n",
    "@[simp] def aI64VecRef : AVal -> AVal -> AVal\n",
    "  | AVal.i64vec xs, AVal.int i =>\n",
    "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
    "    if ridx < 0 then AVal.nil\n",
    "    else match xs[ridx.toNat]? with\n",
    "      | some v => AVal.int v\n",
    "      | none => AVal.nil\n",
    "  | _, _ => AVal.err \"type\"\n",
    "@[simp] def aI64VecSet : AVal -> AVal -> AVal -> AVal\n",
    "  | AVal.i64vec xs, AVal.int i, AVal.int v =>\n",
    "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
    "    if ridx < 0 then AVal.i64vec xs else AVal.i64vec (xs.set ridx.toNat v)\n",
    "  | x, _, _ => x\n",
    "@[simp] def aSumInts : List Int -> Int\n",
    "  | [] => 0\n",
    "  | n :: rest => n + aSumInts rest\n",
    "@[simp] def aI64VecSum : AVal -> AVal | AVal.i64vec xs => AVal.int (aSumInts xs) | _ => AVal.err \"type\"\n",
    "@[simp] def aI64VecLenTyped (xs : List Int) : Int := Int.ofNat xs.length\n",
    "@[simp] def aI64VecMakeTyped (n v : Int) : List Int := if n < 0 then [] else List.replicate n.toNat v\n",
    "@[simp] def aI64VecRefTyped (xs : List Int) (i : Int) : Int :=\n",
    "  let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
    "  if ridx < 0 then 0 else (xs[ridx.toNat]?.getD 0)\n",
    "@[simp] def aI64VecSetTyped (xs : List Int) (i v : Int) : List Int :=\n",
    "  let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
    "  if ridx < 0 then xs else xs.set ridx.toNat v\n",
    "@[simp] theorem aI64VecLenTyped_set (xs : List Int) (i v : Int) :\n",
    "    aI64VecLenTyped (aI64VecSetTyped xs i v) = aI64VecLenTyped xs := by\n",
    "  unfold aI64VecLenTyped aI64VecSetTyped; dsimp only; repeat (first | rfl | split | simp)\n",
    "@[simp] def aValToFloat : AVal -> Float\n",
    "  | AVal.float bits => Float.ofBits bits\n",
    "  | AVal.int n => Int.toFloat n\n",
    "  | _ => 0.0\n",
    "@[simp] def aValToF64Bits (v : AVal) : UInt64 := (aValToFloat v).toBits\n",
    "@[simp] def aF64VecRef : AVal -> AVal -> AVal\n",
    "  | AVal.f64vec xs, AVal.int i =>\n",
    "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
    "    if ridx < 0 then AVal.nil\n",
    "    else match xs[ridx.toNat]? with\n",
    "      | some b => AVal.float b\n",
    "      | none => AVal.nil\n",
    "  | _, _ => AVal.err \"type\"\n",
    "@[simp] def aF64VecSet : AVal -> AVal -> AVal -> AVal\n",
    "  | AVal.f64vec xs, AVal.int i, v =>\n",
    "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
    "    if ridx < 0 then AVal.f64vec xs else AVal.f64vec (xs.set ridx.toNat (aValToF64Bits v))\n",
    "  | x, _, _ => x\n",
    "-- Round an integer's magnitude directly to f32, using the significand's low bit for ties.\n",
    "@[simp] def aIntToF32Bits (n : Int) : UInt32 :=\n",
    "  let mag := n.natAbs\n",
    "  let e := mag.log2\n",
    "  let sign : Nat := if n < 0 then 2147483648 else 0\n",
    "  if mag = 0 then 0\n",
    "  else if e > 127 then UInt32.ofNat (sign + 2139095040)\n",
    "  else\n",
    "    let step := 2 ^ (e - 23)\n",
    "    let q := mag / step\n",
    "    let r := mag % step\n",
    "    let mant := if e < 23 then q * 2 ^ (23 - e)\n",
    "                else if 2 * r > step ∨ (2 * r = step ∧ q % 2 = 1) then q + 1 else q\n",
    "    UInt32.ofNat (sign + (e + 126) * 8388608 + mant)\n",
    "@[simp] def aIntToF32Float (n : Int) : Float := (Float32.ofBits (aIntToF32Bits n)).toFloat\n",
    "@[simp] def aValToF32Bits : AVal -> UInt32\n",
    "  | AVal.int n => aIntToF32Bits n\n",
    "  | v => (aValToFloat v).toFloat32.toBits\n",
    "@[simp] def aI32Wrap (n : Int) : Int :=\n",
    "  let m := n % 4294967296\n",
    "  if m >= 2147483648 then m - 4294967296 else m\n",
    "@[simp] def aU8Wrap (n : Int) : Int := n % 256\n",
    "@[simp] def aF32VecMake : AVal -> AVal -> AVal\n",
    "  | AVal.int n, v => if n < 0 then AVal.nil else AVal.f32vec (List.replicate n.toNat (aValToF32Bits v))\n",
    "  | _, _ => AVal.err \"type\"\n",
    "@[simp] def aPairListToF32Bits : AVal -> List UInt32\n",
    "  | AVal.pair h t => aValToF32Bits h :: aPairListToF32Bits t\n",
    "  | _ => []\n",
    "@[simp] def aF32VecFromList (xs : AVal) : AVal := AVal.f32vec (aPairListToF32Bits xs)\n",
    "@[simp] def aF32VecLen : AVal -> AVal | AVal.f32vec xs => AVal.int xs.length | _ => AVal.err \"type\"\n",
    "@[simp] def aF32VecRef : AVal -> AVal -> AVal\n",
    "  | AVal.f32vec xs, AVal.int i =>\n",
    "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
    "    if ridx < 0 then AVal.nil\n",
    "    else match xs[ridx.toNat]? with\n",
    "      | some b => AVal.float (Float32.ofBits b).toFloat.toBits\n",
    "      | none => AVal.nil\n",
    "  | _, _ => AVal.err \"type\"\n",
    "@[simp] def aF32VecSet : AVal -> AVal -> AVal -> AVal\n",
    "  | AVal.f32vec xs, AVal.int i, v =>\n",
    "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
    "    if ridx < 0 then AVal.f32vec xs else AVal.f32vec (xs.set ridx.toNat (aValToF32Bits v))\n",
    "  | x, _, _ => x\n",
    "@[simp] def aF32VecAdd : AVal -> AVal -> AVal\n",
    "  | AVal.f32vec xs, AVal.f32vec ys =>\n",
    "    if xs.length != ys.length then AVal.err \"pvec-len\"\n",
    "    else AVal.f32vec (List.zipWith (fun a b => (Float32.ofBits a + Float32.ofBits b).toBits) xs ys)\n",
    "  | _, _ => AVal.err \"type\"\n",
    "@[simp] def aF32VecScale : AVal -> AVal -> AVal\n",
    "  | AVal.f32vec xs, s =>\n",
    "    let sb := aValToF32Bits s\n",
    "    AVal.f32vec (xs.map (fun a => (Float32.ofBits a * Float32.ofBits sb).toBits))\n",
    "  | _, _ => AVal.err \"type\"\n",
    "@[simp] def aF32VecDot : AVal -> AVal -> AVal\n",
    "  | AVal.f32vec xs, AVal.f32vec ys =>\n",
    "    if xs.length != ys.length then AVal.err \"pvec-len\"\n",
    "    else AVal.float (List.foldl (fun acc p => acc + (Float32.ofBits p.1).toFloat * (Float32.ofBits p.2).toFloat) 0.0 (xs.zip ys)).toBits\n",
    "  | _, _ => AVal.err \"type\"\n",
    "@[simp] def aF32VecSum : AVal -> AVal\n",
    "  | AVal.f32vec xs => AVal.float (xs.foldl (fun acc b => acc + (Float32.ofBits b).toFloat) 0.0).toBits\n",
    "  | _ => AVal.err \"type\"\n"
  ));
}

/// Emit narrow integer vectors and the typed lane helpers in their original order.
// local
[[nodiscard]] std::string xal_emit_prelude_small_vectors() {
  return al_bytes_concat(al_list(
    "@[simp] def aI32VecMake : AVal -> AVal -> AVal\n",
    "  | AVal.int n, AVal.int v => if n < 0 then AVal.nil else AVal.i32vec (List.replicate n.toNat (aI32Wrap v))\n",
    "  | _, _ => AVal.err \"type\"\n",
    "@[simp] def aPairListToI32s : AVal -> List Int\n",
    "  | AVal.pair (AVal.int h) t => aI32Wrap h :: aPairListToI32s t\n",
    "  | AVal.pair _ t => 0 :: aPairListToI32s t\n",
    "  | _ => []\n",
    "@[simp] def aI32VecFromList (xs : AVal) : AVal := AVal.i32vec (aPairListToI32s xs)\n",
    "@[simp] def aI32VecLen : AVal -> AVal | AVal.i32vec xs => AVal.int xs.length | _ => AVal.err \"type\"\n",
    "@[simp] def aI32VecRef : AVal -> AVal -> AVal\n",
    "  | AVal.i32vec xs, AVal.int i =>\n",
    "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
    "    if ridx < 0 then AVal.nil\n",
    "    else match xs[ridx.toNat]? with\n",
    "      | some v => AVal.int (aI32Wrap v)\n",
    "      | none => AVal.nil\n",
    "  | _, _ => AVal.err \"type\"\n",
    "@[simp] def aI32VecSet : AVal -> AVal -> AVal -> AVal\n",
    "  | AVal.i32vec xs, AVal.int i, AVal.int v =>\n",
    "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
    "    if ridx < 0 then AVal.i32vec xs else AVal.i32vec (xs.set ridx.toNat (aI32Wrap v))\n",
    "  | x, _, _ => x\n",
    "@[simp] def aI32VecAdd : AVal -> AVal -> AVal\n",
    "  | AVal.i32vec xs, AVal.i32vec ys =>\n",
    "    if xs.length != ys.length then AVal.err \"pvec-len\"\n",
    "    else AVal.i32vec (List.zipWith (fun a b => aI32Wrap (a + b)) xs ys)\n",
    "  | _, _ => AVal.err \"type\"\n",
    "@[simp] def aI32VecDot : AVal -> AVal -> AVal\n",
    "  | AVal.i32vec xs, AVal.i32vec ys =>\n",
    "    if xs.length != ys.length then AVal.err \"pvec-len\"\n",
    "    else AVal.int (List.foldl (fun acc p => acc + aI32Wrap p.1 * aI32Wrap p.2) 0 (xs.zip ys))\n",
    "  | _, _ => AVal.err \"type\"\n",
    "@[simp] def aI32VecSum : AVal -> AVal | AVal.i32vec xs => AVal.int (aSumInts (xs.map aI32Wrap)) | _ => AVal.err \"type\"\n",
    "@[simp] def aU8VecMake : AVal -> AVal -> AVal\n",
    "  | AVal.int n, AVal.int v => if n < 0 then AVal.nil else AVal.u8vec (List.replicate n.toNat (aU8Wrap v))\n",
    "  | _, _ => AVal.err \"type\"\n",
    "@[simp] def aPairListToU8s : AVal -> List Int\n",
    "  | AVal.pair (AVal.int h) t => aU8Wrap h :: aPairListToU8s t\n",
    "  | AVal.pair _ t => 0 :: aPairListToU8s t\n",
    "  | _ => []\n",
    "@[simp] def aU8VecFromList (xs : AVal) : AVal := AVal.u8vec (aPairListToU8s xs)\n",
    "@[simp] def aU8VecLen : AVal -> AVal | AVal.u8vec xs => AVal.int xs.length | _ => AVal.err \"type\"\n",
    "@[simp] def aU8VecRef : AVal -> AVal -> AVal\n",
    "  | AVal.u8vec xs, AVal.int i =>\n",
    "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
    "    if ridx < 0 then AVal.nil\n",
    "    else match xs[ridx.toNat]? with\n",
    "      | some v => AVal.int (aU8Wrap v)\n",
    "      | none => AVal.nil\n",
    "  | _, _ => AVal.err \"type\"\n",
    "@[simp] def aU8VecSet : AVal -> AVal -> AVal -> AVal\n",
    "  | AVal.u8vec xs, AVal.int i, AVal.int v =>\n",
    "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
    "    if ridx < 0 then AVal.u8vec xs else AVal.u8vec (xs.set ridx.toNat (aU8Wrap v))\n",
    "  | x, _, _ => x\n",
    "@[simp] def aU8FindList (target : Int) (idx : Int) : List Int -> Int\n",
    "  | [] => -1\n",
    "  | x :: xs => if x == target then idx else aU8FindList target (idx + 1) xs\n",
    "@[simp] def aU8VecFind : AVal -> AVal -> AVal -> AVal\n",
    "  | AVal.u8vec xs, AVal.int ch, AVal.int start =>\n",
    "    if start < 0 || start > Int.ofNat xs.length then AVal.err \"oob\"\n",
    "    else AVal.int (aU8FindList (aU8Wrap ch) start (xs.drop start.toNat))\n",
    "  | _, _, _ => AVal.err \"type\"\n",
    "@[simp] def aU8VecSum : AVal -> AVal | AVal.u8vec xs => AVal.int (aSumInts (xs.map aU8Wrap)) | _ => AVal.err \"type\"\n",
    "@[simp] def aI32VecLenTyped (xs : List Int) : Int := Int.ofNat xs.length\n",
    "@[simp] def aI32VecMakeTyped (n v : Int) : List Int := if n < 0 then [] else List.replicate n.toNat (aI32Wrap v)\n",
    "@[simp] def aI32VecRefTyped (xs : List Int) (i : Int) : Int :=\n",
    "  let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
    "  if ridx < 0 then 0 else aI32Wrap (xs[ridx.toNat]?.getD 0)\n",
    "@[simp] def aI32VecSetTyped (xs : List Int) (i v : Int) : List Int :=\n",
    "  let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
    "  if ridx < 0 then xs else xs.set ridx.toNat (aI32Wrap v)\n",
    "@[simp] def aI32VecAddTyped (xs ys : List Int) : List Int := List.zipWith (fun a b => aI32Wrap (a + b)) xs ys\n",
    "@[simp] def aI32VecDotTyped (xs ys : List Int) : Int :=\n",
    "  List.foldl (fun acc p => acc + aI32Wrap p.1 * aI32Wrap p.2) 0 (xs.zip ys)\n",
    "@[simp] def aI32VecSumTyped (xs : List Int) : Int := aSumInts (xs.map aI32Wrap)\n",
    "@[simp] theorem aI32VecLenTyped_set (xs : List Int) (i v : Int) :\n",
    "    aI32VecLenTyped (aI32VecSetTyped xs i v) = aI32VecLenTyped xs := by\n",
    "  unfold aI32VecLenTyped aI32VecSetTyped; dsimp only; repeat (first | rfl | split | simp)\n",
    "@[simp] def aU8VecLenTyped (xs : List Int) : Int := Int.ofNat xs.length\n",
    "@[simp] def aU8VecMakeTyped (n v : Int) : List Int := if n < 0 then [] else List.replicate n.toNat (aU8Wrap v)\n",
    "@[simp] def aU8VecRefTyped (xs : List Int) (i : Int) : Int :=\n",
    "  let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
    "  if ridx < 0 then 0 else aU8Wrap (xs[ridx.toNat]?.getD 0)\n",
    "@[simp] def aU8VecSetTyped (xs : List Int) (i v : Int) : List Int :=\n",
    "  let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
    "  if ridx < 0 then xs else xs.set ridx.toNat (aU8Wrap v)\n",
    "@[simp] theorem aU8VecLenTyped_set (xs : List Int) (i v : Int) :\n",
    "    aU8VecLenTyped (aU8VecSetTyped xs i v) = aU8VecLenTyped xs := by\n",
    "  unfold aU8VecLenTyped aU8VecSetTyped; dsimp only; repeat (first | rfl | split | simp)\n",
    "@[simp] def aU8VecFindTyped (xs : List Int) (ch start : Int) : Int :=\n",
    "  if start < 0 || start >= Int.ofNat xs.length then -1\n",
    "  else aU8FindList (aU8Wrap ch) start (xs.drop start.toNat)\n",
    "@[simp] def aF32Cast (x : Float) : Float := x.toFloat32.toFloat\n",
    "@[simp] def aF32VecLenTyped (xs : List Float) : Int := Int.ofNat xs.length\n",
    "@[simp] def aF32VecMakeTyped (n : Int) (v : Float) : List Float := if n < 0 then [] else List.replicate n.toNat (aF32Cast v)\n",
    "@[simp] def aF32VecRefTyped (xs : List Float) (i : Int) : Float :=\n",
    "  let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
    "  if ridx < 0 then 0.0 else aF32Cast (xs[ridx.toNat]?.getD 0.0)\n",
    "@[simp] def aF32VecSetTyped (xs : List Float) (i : Int) (v : Float) : List Float :=\n",
    "  let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
    "  if ridx < 0 then xs else xs.set ridx.toNat (aF32Cast v)\n",
    "@[simp] theorem aF32VecLenTyped_set (xs : List Float) (i : Int) (v : Float) :\n",
    "    aF32VecLenTyped (aF32VecSetTyped xs i v) = aF32VecLenTyped xs := by\n",
    "  unfold aF32VecLenTyped aF32VecSetTyped; dsimp only; repeat (first | rfl | split | simp)\n",
    "@[simp] def aF32VecAddTyped (xs ys : List Float) : List Float :=\n",
    "  List.zipWith (fun a b => (a.toFloat32 + b.toFloat32).toFloat) xs ys\n",
    "@[simp] def aF32VecScaleTyped (xs : List Float) (s : Float) : List Float :=\n",
    "  let s32 := s.toFloat32\n",
    "  xs.map (fun a => (a.toFloat32 * s32).toFloat)\n",
    "@[simp] theorem aF32VecLenTyped_scale (xs : List Float) (s : Float) :\n",
    "    aF32VecLenTyped (aF32VecScaleTyped xs s) = aF32VecLenTyped xs := by\n",
    "  simp [aF32VecLenTyped, aF32VecScaleTyped]\n",
    "@[simp] def aF32VecDotTyped (xs ys : List Float) : Float :=\n",
    "  List.foldl (fun acc p => acc + (p.1.toFloat32.toFloat * p.2.toFloat32.toFloat)) 0.0 (xs.zip ys)\n",
    "@[simp] def aF32VecSumTyped (xs : List Float) : Float :=\n",
    "  xs.foldl (fun acc x => acc + x.toFloat32.toFloat) 0.0\n"
  ));
}

/// Emit list access and the runtime equality semantics of association and membership.
// local
[[nodiscard]] std::string xal_emit_prelude_list_operations() {
  return al_bytes_concat(al_list(
    "@[simp] def aAppend : AVal -> AVal -> AVal | AVal.pair h t, b => AVal.pair h (aAppend t b) | _, b => b\n",
    "@[simp] def aRevAcc : AVal -> AVal -> AVal | AVal.pair h t, acc => aRevAcc t (AVal.pair h acc) | _, acc => acc\n",
    "@[simp] def aReverse (xs : AVal) : AVal := aRevAcc xs AVal.nil\n",
    "@[simp] def aLenAcc : AVal -> Int -> Int | AVal.pair _ t, n => aLenAcc t (n + 1) | _, n => n\n",
    "-- runtime `length`: pair chain length; vector element count; string byte count; 0 for every other value (incl. typed vectors, maps, atoms)\n",
    "@[simp] def aLength : AVal -> AVal | AVal.vec xs => AVal.int xs.length | AVal.rawStruct _ _ fs => AVal.int (fs.length + 1) | AVal.str s => AVal.int (Int.ofNat s.length) | xs => AVal.int (aLenAcc xs 0)\n",
    "@[simp] def aNthNat : Nat -> AVal -> AVal\n",
    "  | 0, AVal.pair h _ => h\n",
    "  | n + 1, AVal.pair _ t => aNthNat n t\n",
    "  | _, _ => AVal.nil\n",
    "@[simp] def aNth : AVal -> AVal -> AVal\n",
    "  | AVal.int i, xs => if i < 0 then AVal.nil else aNthNat i.toNat xs\n",
    "  | _, _ => AVal.nil\n",
    "-- A key whose comparison with an element pairs a data-constructor tag with an integer (equal at runtime when the\n",
    "-- integer is the tag's numeric id) makes the rest of the search kernel-opaque, exactly like `equal` and `case`.\n",
    "@[simp] def aAssocList (k : AVal) : AVal -> AVal\n",
    "  | AVal.pair (AVal.pair k' v') rest =>\n",
    "    if aHasDataTagIntCmp k k' then aUnmodelled \"assoc-data-tag\" (AVal.pair k (AVal.pair (AVal.pair k' v') rest))\n",
    "    else if aKeyEq k k' then AVal.pair k' v' else aAssocList k rest\n",
    "  | AVal.pair _ rest => aAssocList k rest\n",
    "  | _ => AVal.nil\n",
    "@[simp] def aAssoc (k xs : AVal) : AVal :=\n",
    "  if aHasNaN k then aUnmodelled \"assoc-nan\" (AVal.pair k xs) else aAssocList k xs\n",
    "@[simp] def aMemberList (x : AVal) : AVal -> AVal\n",
    "  | AVal.pair h t =>\n",
    "    if aHasDataTagIntCmp x h then aUnmodelled \"member-data-tag\" (AVal.pair x (AVal.pair h t))\n",
    "    else if aKeyEq x h then AVal.pair h t else aMemberList x t\n",
    "  | _ => AVal.nil\n",
    "@[simp] def aMember (x xs : AVal) : AVal :=\n",
    "  if aHasNaN x then aUnmodelled \"member-nan\" (AVal.pair x xs) else aMemberList x xs\n"
  ));
}

/// Emit byte-aware string access, symbol folding, and basic text conversions.
// local
[[nodiscard]] std::string xal_emit_prelude_strings() {
  return al_bytes_concat(al_list(
    "@[simp] def aStrLen : AVal -> AVal | AVal.str s => AVal.int (Int.ofNat s.length) | _ => AVal.err \"not-str\"\n",
    "@[simp] def aStrAppend : AVal -> AVal -> AVal | AVal.str a, AVal.str b => AVal.str (a ++ b) | _, _ => AVal.err \"not-str\"\n",
    "-- Runtime interns symbols from strings with ASCII-only case folding (A-Z -> a-z; bytes >= 0x80 untouched).\n",
    "@[simp] def aFoldSym (s : String) : String := String.ofList (s.toList.map Char.toLower)\n",
    "-- A symbol name is text: interning a byte string that is not UTF-8 is model-dependent.\n",
    "@[simp] def aBytesToSym (bs : List UInt8) : AVal :=\n",
    "  match aDecodeUtf8 bs with\n",
    "  | some s => AVal.sym (aFoldSym s)\n",
    "  | none => aUnmodelled \"non-utf8-sym\" (AVal.str bs)\n",
    "@[simp] def aSymToStr : AVal -> AVal | AVal.sym s => AVal.str (aUtf8 s) | AVal.nil => AVal.str (aUtf8 \"nil\") | _ => AVal.err \"not-sym\"\n",
    "@[simp] def aStrToSym : AVal -> AVal | AVal.str s => aBytesToSym s | _ => AVal.err \"not-str\"\n",
    "@[simp] def aNumToStr : AVal -> AVal\n",
    "  | AVal.int n => AVal.str (aUtf8 (toString n))\n",
    "  | AVal.float b => aUnmodelled \"number-to-string-float\" (AVal.float b)\n",
    "  | _ => AVal.err \"not-num\"\n"
  ));
}

/// Emit generic indexed operations after their specialized container models are available.
// local
[[nodiscard]] std::string xal_emit_prelude_indexed_containers() {
  return al_bytes_concat(al_list(
    "@[simp] def aLen : AVal -> AVal\n",
    "  | AVal.str s => AVal.int (Int.ofNat s.length)\n",
    "  | AVal.vec xs => AVal.int xs.length\n",
    "  | AVal.rawStruct _ _ fs => AVal.int (fs.length + 1)\n",
    "  | AVal.i64vec xs => AVal.int xs.length\n",
    "  | AVal.f64vec xs => AVal.int xs.length\n",
    "  | AVal.f32vec xs => AVal.int xs.length\n",
    "  | AVal.i32vec xs => AVal.int xs.length\n",
    "  | AVal.u8vec xs => AVal.int xs.length\n",
    "  | AVal.map kvs => AVal.int kvs.length\n",
    "  | AVal.pair h t => AVal.int (aLenAcc (AVal.pair h t) 0)\n",
    "  | AVal.nil => AVal.int 0\n",
    "  | _ => AVal.err \"type\"\n",
    "@[simp] def aAt : AVal -> AVal -> AVal\n",
    "  | AVal.vec xs, AVal.int i => aVecRef (AVal.vec xs) (AVal.int i)\n",
    "  | AVal.rawStruct k tag fs, AVal.int i => aVecRef (AVal.rawStruct k tag fs) (AVal.int i)\n",
    "  | AVal.i64vec xs, AVal.int i => aI64VecRef (AVal.i64vec xs) (AVal.int i)\n",
    "  | AVal.f64vec xs, AVal.int i => aF64VecRef (AVal.f64vec xs) (AVal.int i)\n",
    "  | AVal.f32vec xs, AVal.int i => aF32VecRef (AVal.f32vec xs) (AVal.int i)\n",
    "  | AVal.i32vec xs, AVal.int i => aI32VecRef (AVal.i32vec xs) (AVal.int i)\n",
    "  | AVal.u8vec xs, AVal.int i => aU8VecRef (AVal.u8vec xs) (AVal.int i)\n",
    "  | AVal.str s, AVal.int i => aCharCodeAt (AVal.str s) (AVal.int i)\n",
    "  | AVal.pair h t, AVal.int i => aNth (AVal.int i) (AVal.pair h t)\n",
    "  | AVal.nil, AVal.int _ => AVal.nil\n",
    "-- Map indexing differs across runtimes. Preserve both operands in the model-dependent result.\n",
    "  | AVal.map kvs, k => aUnmodelled \"at-map\" (AVal.pair (AVal.map kvs) k)\n",
    "  | _, _ => AVal.err \"type\"\n",
    "@[simp] def aPut : AVal -> AVal -> AVal -> AVal\n",
    "  | AVal.map kvs, k, v => aMapPut (AVal.map kvs) k v\n",
    "  | AVal.vec xs, AVal.int i, v => aVecSet (AVal.vec xs) (AVal.int i) v\n",
    "  | AVal.rawStruct k tag fs, i, v => aVecSet (AVal.rawStruct k tag fs) i v\n",
    "  | AVal.i64vec xs, AVal.int i, v => aI64VecSet (AVal.i64vec xs) (AVal.int i) v\n",
    "  | AVal.f64vec xs, AVal.int i, v => aF64VecSet (AVal.f64vec xs) (AVal.int i) v\n",
    "  | AVal.f32vec xs, AVal.int i, v => aF32VecSet (AVal.f32vec xs) (AVal.int i) v\n",
    "  | AVal.i32vec xs, AVal.int i, v => aI32VecSet (AVal.i32vec xs) (AVal.int i) v\n",
    "  | AVal.u8vec xs, AVal.int i, v => aU8VecSet (AVal.u8vec xs) (AVal.int i) v\n",
    "  | _, k, v => AVal.map [(k, v)]\n"
  ));
}

/// Emit the runtime printer, symbol escaping, and lenient integer parsing.
// local
[[nodiscard]] std::string xal_emit_prelude_printing() {
  return al_bytes_concat(al_list(
    "-- Runtime printer (str of compound values). Escapes only \\t \\n \\r \" \\ inside strings; (quote x) prints as 'x;\n",
    "-- vectors print without a fixed depth cutoff (bounded by runtime stack trap); typed vectors / maps print as #<kind:N>.\n",
    "@[simp] def aEscList : List Char -> List Char\n",
    "  | [] => []\n",
    "  | c :: t => (if c = '\\n' then ['\\\\', 'n'] else if c = '\\t' then ['\\\\', 't'] else if c = '\\r' then ['\\\\', 'r'] else if c = '\"' then ['\\\\', '\"'] else if c = '\\\\' then ['\\\\', '\\\\'] else [c]) ++ aEscList t\n",
    "@[simp] def aIsQuoteSym : AVal -> Bool | AVal.sym s => decide (s = \"quote\") | _ => false\n",
    "-- Symbols print as their name unless the plain name would not read back (empty, nil, integer-like, \".\", leading #, ASCII A-Z, or any of whitespace ( ) ; ' \" ` , | \\): then |name| with | and \\ escaped.\n",
    "@[simp] def aSymBadChar (c : Char) : Bool := c = ' ' || c = '\\t' || c = '\\n' || c = '\\r' || c = '(' || c = ')' || c = ';' || c = '\\'' || c = '\"' || c = '`' || c = ',' || c = '|' || c = '\\\\' || (decide ('A' ≤ c) && decide (c ≤ 'Z'))\n",
    "@[simp] def aAllDigits : List Char -> Bool\n",
    "  | [] => true\n",
    "  | c :: t => decide ('0' ≤ c) && decide (c ≤ '9') && aAllDigits t\n",
    "@[simp] def aIntLike : List Char -> Bool\n",
    "  | [] => false\n",
    "  | c :: t => if c = '-' then (!t.isEmpty && aAllDigits t) else aAllDigits (c :: t)\n",
    "-- f64-literal-like names ([+-]? D+ (. D+)? ([eE] [+-]? D+)? with a fraction or exponent) also print as |name|: the readers turn them into floats.\n",
    "@[simp] def aSpanDig : List Char -> Nat × List Char\n",
    "  | [] => (0, [])\n",
    "  | c :: t => if decide ('0' ≤ c) && decide (c ≤ '9') then ((aSpanDig t).1 + 1, (aSpanDig t).2) else (0, c :: t)\n",
    "@[simp] def aSkipSign : List Char -> List Char\n",
    "  | [] => []\n",
    "  | c :: t => if c = '-' || c = '+' then t else c :: t\n",
    "@[simp] def aFloatTail (hasFrac : Bool) : List Char -> Bool\n",
    "  | [] => hasFrac\n",
    "  | c :: t => if c = 'e' || c = 'E' then (decide (0 < (aSpanDig (aSkipSign t)).1) && (aSpanDig (aSkipSign t)).2.isEmpty) else false\n",
    "@[simp] def aFloatFrac : List Char -> Bool\n",
    "  | '.' :: t => decide (0 < (aSpanDig t).1) && aFloatTail true (aSpanDig t).2\n",
    "  | l => aFloatTail false l\n",
    "@[simp] def aFloatLike (l : List Char) : Bool := decide (0 < (aSpanDig (aSkipSign l)).1) && aFloatFrac (aSpanDig (aSkipSign l)).2\n",
    "@[simp] def aSymNeedsBar (s : String) : Bool := s.isEmpty || decide (s = \"nil\") || decide (s = \".\") || decide (s.toList.head? = some '#') || aIntLike s.toList || aFloatLike s.toList || s.toList.any aSymBadChar\n",
    "@[simp] def aBarEsc : List Char -> List Char\n",
    "  | [] => []\n",
    "  | c :: t => (if c = '|' then ['\\\\', '|'] else if c = '\\\\' then ['\\\\', '\\\\'] else [c]) ++ aBarEsc t\n",
    "@[simp] def aSymRepr (s : String) : String := if aSymNeedsBar s then \"|\" ++ String.ofList (aBarEsc s.toList) ++ \"|\" else s\n",
    "mutual\n",
    "@[simp] def aHasUnprintable : AVal -> Bool\n",
    "  | .float _ => true\n",
    "  | .err _ => true\n",
    "  | .strbuf _ => true\n",
    "  | .str s => (aDecodeUtf8 s).isNone\n",
    "  | .pair a b => aHasUnprintable a || aHasUnprintable b\n",
    "  | .vec xs => aHasUnprintableList xs\n",
    "  | .rawStruct k _ xs => k == 1 || aHasUnprintableList xs\n",
    "  | _ => false\n",
    "@[simp] def aHasUnprintableList : List AVal -> Bool\n",
    "  | [] => false\n",
    "  | x :: xs => aHasUnprintable x || aHasUnprintableList xs\n",
    "end\n",
    "mutual\n",
    "@[simp] def aPrint : AVal -> String\n",
    "  | .nil => \"nil\"\n",
    "  | .int n => toString n\n",
    "  | .float _ => \"#<float>\"\n",
    "  | .str s => match aDecodeUtf8 s with | some t => \"\\\"\" ++ String.ofList (aEscList t.toList) ++ \"\\\"\" | none => \"#<bytes>\"\n",
    "  | .sym s => aSymRepr s\n",
    "  | .pair (.sym \"quote\") (.pair x .nil) => \"'\" ++ aPrint x\n",
    "  | .pair h t => \"(\" ++ aPrint h ++ aPrintTail t ++ \")\"\n",
    "  | .vec xs => \"#(\" ++ aPrintItems xs ++ \")\"\n",
    "  | .rawStruct _ tag xs => \"#(\" ++ aSymRepr tag ++ aPrintItemsTail xs ++ \")\"\n",
    "  | .i64vec xs => \"#<i64-vec:\" ++ toString xs.length ++ \">\"\n",
    "  | .f64vec xs => \"#<f64-vec:\" ++ toString xs.length ++ \">\"\n",
    "  | .f32vec xs => \"#<f32-vec:\" ++ toString xs.length ++ \">\"\n",
    "  | .i32vec xs => \"#<i32-vec:\" ++ toString xs.length ++ \">\"\n",
    "  | .u8vec xs => \"#<u8-vec:\" ++ toString xs.length ++ \">\"\n",
    "  | .map kvs => \"#<map:\" ++ toString kvs.length ++ \">\"\n",
    "  | .err _ => \"#<err>\"\n",
    "  | .strbuf _ => \"#<strbuf>\"\n",
    "@[simp] def aPrintTail : AVal -> String\n",
    "  | .nil => \"\"\n",
    "  | .pair h t => \" \" ++ aPrint h ++ aPrintTail t\n",
    "  | x => \" . \" ++ aPrint x\n",
    "@[simp] def aPrintItems : List AVal -> String\n",
    "  | [] => \"\"\n",
    "  | x :: xs => aPrint x ++ aPrintItemsTail xs\n",
    "@[simp] def aPrintItemsTail : List AVal -> String\n",
    "  | [] => \"\"\n",
    "  | x :: xs => \" \" ++ aPrint x ++ aPrintItemsTail xs\n",
    "end\n",
    "@[simp] def aStr : AVal -> AVal\n",
    "  | AVal.str s => AVal.str s\n",
    "  | AVal.sym s => AVal.str (aUtf8 s)\n",
    "  | AVal.int n => AVal.str (aUtf8 (toString n))\n",
    "  | AVal.nil => AVal.str (aUtf8 \"nil\")\n",
    "  | v => if aHasUnprintable v then aUnmodelled \"str\" v else AVal.str (aUtf8 (aPrint v))\n",
    "@[simp] def aSym : AVal -> AVal\n",
    "  | AVal.sym s => AVal.sym s\n",
    "  | AVal.str s => aBytesToSym s\n",
    "  | _ => AVal.err \"type\"\n",
    "-- Runtime integer parse (int / string-to-number on strings): skip leading ASCII blanks (9 10 13 32 only),\n",
    "-- optional single '+'/'-', then the maximal run of ASCII digits (value 0 if none); trailing text ignored; arbitrary precision.\n",
    "@[simp] def aSkipWs : List UInt8 -> List UInt8\n",
    "  | c :: t => if c = 32 || c = 10 || c = 13 || c = 9 then aSkipWs t else c :: t\n",
    "  | [] => []\n",
    "@[simp] def aDigitsAcc : List UInt8 -> Int -> Int\n",
    "  | c :: t, acc => if 48 <= c.toNat && c.toNat <= 57 then aDigitsAcc t (acc * 10 + Int.ofNat (c.toNat - 48)) else acc\n",
    "  | [], acc => acc\n",
    "@[simp] def aParseIntChars : List UInt8 -> Int\n",
    "  | 45 :: t => - aDigitsAcc t 0\n",
    "  | 43 :: t => aDigitsAcc t 0\n",
    "  | t => aDigitsAcc t 0\n",
    "@[simp] def aInt : AVal -> AVal\n",
    "  | AVal.int n => AVal.int n\n",
    "  | AVal.str s => AVal.int (aParseIntChars (aSkipWs s))\n",
    "  | AVal.float b => aUnmodelled \"int-float\" (AVal.float b)\n",
    "  | _ => AVal.err \"not-num\"\n",
    "\n"
  ));
}

/// Generate one source of truth for standalone extraction and the self-test module build.
/// Chunks carry their self-test module suffix, but standalone extraction concatenates them in source order.
// local
[[nodiscard]] std::vector<std::pair<std::string, std::string>> xal_emit_prelude_parts() {
  return std::vector<std::pair<std::string, std::string>>{
    al_cons("Core", al_cat(xal_emit_prelude_aval(), xal_emit_prelude_bytes_core())),
    al_cons("Dec", xal_emit_prelude_decidable_equality()),
    al_cons("Core", xal_emit_prelude_interpretation()),
    al_cons("Numbers", xal_emit_prelude_numbers()),
    al_cons("Equality", xal_emit_prelude_value_equality()),
    al_cons("Core", xal_emit_prelude_data_tag_marker()),
    al_cons("Equality", al_cat(xal_emit_prelude_matching(), xal_emit_prelude_maps())),
    al_cons("Shape", xal_emit_prelude_shapes()),
    al_cons("Core", xal_emit_prelude_truth_if()),
    al_cons("Shape", xal_emit_prelude_shape_predicates()),
    al_cons("Vectors", al_cat(xal_emit_prelude_vectors(), xal_emit_prelude_small_vectors())),
    al_cons("Equality", xal_emit_prelude_list_operations()),
    al_cons("Text", xal_emit_prelude_strings()),
    al_cons("", al_cat(xal_emit_prelude_bytes(), xal_emit_prelude_indexed_containers())),
    al_cons("Text", xal_emit_prelude_printing()),
    al_cons("", xal_emit_prelude_t18()),
    al_cons("", xal_emit_prelude_t21c()),
  };
}

/// Emit the full prelude in its original declaration order for ordinary extraction.
[[nodiscard]] std::string xal_emit_prelude_body() {
  return al_bytes_concat(xal_list_map(
    [=](std::pair<std::string, std::string> p) -> std::string {
      return al_tail(p);
    },
    xal_emit_prelude_parts()
  ));
}

/// Alien's Minimal Formal Core Prelude (pure Lean 4 Init only, ZERO Mathlib, ZERO sorry, exact DecidableEq)
[[nodiscard]] AlVal xal_emit_prelude(auto mod_name) {
  return al_bytes_concat(al_list(
    "-- Mechanically extracted from pure Alien by alien-lean (Lean 4 Init only)\n",
    "namespace ",
    mod_name,
    "\n\n",
    xal_emit_prelude_body()
  ));
}

/// Emits the standalone shared AlienPrelude.lean module compiled once and imported by extracted bridges.
[[nodiscard]] std::string xal_emit_prelude_standalone() {
  return al_cat(xal_emit_prelude("AlienPrelude"), "\nend AlienPrelude\n");
}

/// Emits a proof-gate-compliant header importing AlienPrelude without `export` (valid under run_verify.aln).
[[nodiscard]] std::string xal_emit_prelude_open(auto mod_name) {
  return al_bytes_concat(al_list(
    "-- Mechanically extracted from pure Alien by alien-lean (Lean 4 Init only)\n",
    "import AlienPrelude\n\n",
    "namespace ",
    mod_name,
    "\n\n",
    "set_option linter.unusedVariables false\n",
    "set_option linter.unusedSectionVars false\n\n",
    "open AlienPrelude\n",
    "variable [AValModel]\n\n"
  ));
}

/// Returns the space-separated export list of all AlienPrelude declarations re-exported into each self-test namespace.
[[nodiscard]] AlVal xal_emit_prelude_exports() {
  return al_bytes_concat(al_list(
    "AVal AValModel decAVal decAValList decAValPairs aUnmodelled aUtdInt aTrue aBool aTruth aIsErr aTruth_aBool ",
    "aAdd aSub aMul aDiv aMod aFxModVal aFxHalf aIsFix aFxWrap aFxAddInt ",
    "aFxSubInt aFxMulInt aFxMulHiInt aFxDivInt aFxModInt aFxAndInt aFxOrInt aFxXorInt aFxShlInt aFxShrInt aFxAdd ",
    "aFxSub aFxMul aFxMulHi aFxDiv aFxMod aFxAnd aFxOr aFxXor aFxShl aFxShr aFxShlLit ",
    "aFxShrLit aLt aGt aLe aGe aNumEq aFxLt aFxGt aFxLe aFxGe ",
    "aFxEq aEq aPairListAny aPairListAll aF64ListEq aF32ListEq aValEq aValListEq aMapFwdEq aMapMemEq ",
    "aF64IsNaN aF32IsNaN aF64ListHasNaN aF32ListHasNaN aHasNaN aHasNaNList aHasNaNPairs aIsDataTagStr aHasDataTagIntCmp aHasDataTagIntCmpList aHasDataTagIntCmpMap aEqual aCaseHit aPatEq aPatAnd aPatOr aPatTake aPatDataTag aCons ",
    "aCar aListHeadOr aCdr aCadr aCddr aCaar aCdar aList aNull aNot ",
    "aPairp aNumP aIsFix61 aSymP aStrP aVecP aI64VecP aF64VecP aF32VecP aI32VecP aU8VecP ",
    "aMapP aKeyEq aMapEmpty aMapAnyDataTagCmp aMapAnyDataTagCmp_sym aMapAnyDataTagCmp_str aMapAnyDataTagCmp_nil aMapGetList aMapGet aMapGetOrList aMapGetOr aMapRemoveList aMapPut aMapHasList ",
    "aMapHas aMapDel aMapLen aMapHasB aMapNoDupList aMapNoDup aMapLenN aKeysDisjoint aMapGetList_remove_ne aMapGetOrList_remove_ne aMapHasList_remove_ne aVecRaw aVecRef aVecGetOr ",
    "aVecSet aVecLen aIn61 aIn64 aIsInt aIsNum aGuard aRet61 aGuardTy aGuardUnion aGuardUnmodelled aGuardOptUnmodelled aIsPid aTruth_if_true_nil aIsUnmodelledTag aIsBoolMember aIsUnion aIsFloat aIsStr aIsSym aIsPair aIsList aIsVec aIsPvec aIsMap aIsI64Vec aIsF64Vec aIsF32Vec aIsI32Vec aIsU8Vec aIsOpt aIsTuple aIsVecLen aIsI64VecLen aIsI32VecLen aIsU8VecLen aIsF64VecLen aIsF32VecLen aIsRawStruct aIsBoxedStruct aIsDataTag aI64VecMake aPairListToInts aI64VecFromList aI64VecLen ",
    "aI64VecRef aI64VecSet aSumInts aI64VecSum aI64VecLenTyped aI64VecMakeTyped aI64VecRefTyped aI64VecSetTyped aI64VecLenTyped_set aValToFloat ",
    "aValToF64Bits aF64VecRef aF64VecSet aIntToF32Bits aIntToF32Float aValToF32Bits aI32Wrap aU8Wrap aF32VecMake aPairListToF32Bits ",
    "aF32VecFromList aF32VecLen aF32VecRef aF32VecSet aF32VecAdd aF32VecScale aF32VecDot aF32VecSum aI32VecMake aPairListToI32s ",
    "aI32VecFromList aI32VecLen aI32VecRef aI32VecSet aI32VecAdd aI32VecDot aI32VecSum aU8VecMake aPairListToU8s aU8VecFromList ",
    "aU8VecLen aU8VecRef aU8VecSet aU8FindList aU8VecFind aU8VecSum aI32VecLenTyped aI32VecMakeTyped aI32VecRefTyped aI32VecSetTyped ",
    "aI32VecAddTyped aI32VecDotTyped aI32VecSumTyped aI32VecLenTyped_set aU8VecLenTyped aU8VecMakeTyped aU8VecRefTyped aU8VecSetTyped aU8VecLenTyped_set aU8VecFindTyped ",
    "aF32Cast aF32VecLenTyped aF32VecMakeTyped aF32VecRefTyped aF32VecSetTyped aF32VecLenTyped_set aF32VecAddTyped aF32VecScaleTyped aF32VecLenTyped_scale aF32VecDotTyped ",
    "aF32VecSumTyped aAppend aRevAcc aReverse aLenAcc aLength aNthNat aNth aAssocList aAssoc ",
    "aMemberList aMember aStrLen aStrAppend aFoldSym aSymToStr aStrToSym aNumToStr aSubstring aCharCodeAt ",
    "aLen aAt aPut aEscList aIsQuoteSym aSymBadChar aAllDigits aIntLike aSpanDig aSkipSign ",
    "aFloatTail aFloatFrac aFloatLike aSymNeedsBar aBarEsc aSymRepr aHasUnprintable aHasUnprintableList aPrint aPrintTail ",
    "aPrintItems aPrintItemsTail aStr aSym aSkipWs aDigitsAcc aParseIntChars aInt aBytesToSym ",
    xal_emit_prelude_bytes_exports(),
    xal_emit_prelude_t18_exports(),
    xal_emit_prelude_t21c_exports()
  ));
}

/// Emits a self-test header importing the precompiled AlienPrelude .olean and re-exporting all prelude names into mod-name.
[[nodiscard]] AlVal xal_emit_prelude_import(auto mod_name) {
  return al_bytes_concat(al_list(
    "-- Mechanically extracted from pure Alien by alien-lean (Lean 4 Init only)\n",
    "import AlienPrelude\n\n",
    "namespace ",
    mod_name,
    "\n\n",
    "set_option linter.unusedVariables false\n\n",
    "open AlienPrelude\n",
    "export AlienPrelude (",
    xal_emit_prelude_exports(),
    ")\n",
    "namespace AVal\n",
    "export AlienPrelude.AVal (nil int float str sym pair vec rawStruct i64vec f64vec f32vec i32vec u8vec map err strbuf)\n",
    "end AVal\n\n",
    "set_option linter.unusedSectionVars false\n",
    "variable [AValModel]\n\n"
  ));
}

/// Extracts the struct-declaration map from the translator's 4-slot type environment vector.
[[nodiscard]] AlVal xal_tenv_smap(auto tenv) {
  if (al_is_null(tenv)) {
    return nullptr;
  } else {
    return al_at_c<0>(tenv);
  }
}

/// Extracts the `data` ADT declaration map from the translator's type environment vector.
[[nodiscard]] AlVal xal_tenv_dmap(auto tenv) {
  if (al_is_null(tenv)) {
    return nullptr;
  } else {
    return al_at_c<1>(tenv);
  }
}

/// Extracts the constructor-variant lookup map from the translator's type environment vector.
[[nodiscard]] AlVal xal_tenv_vmap(auto tenv) {
  if (al_is_null(tenv)) {
    return nullptr;
  } else {
    return al_at_c<2>(tenv);
  }
}

/// Extracts the typed struct-operation dispatch map from the translator's type environment vector.
[[nodiscard]] AlVal xal_tenv_sop(auto tenv) {
  if (al_is_null(tenv)) {
    return nullptr;
  } else {
    return al_at_c<3>(tenv);
  }
}

/// Extracts the Wave-T15 structural record shape registry from slot 5 of `tenv`, or nil when absent.
[[nodiscard]] AlVal xal_tenv_rmap(auto tenv) {
  if ((!al_is_null(tenv)) && (al_len(tenv) >= int64_t{6})) {
    return al_at_c<5>(tenv);
  } else {
    return nullptr;
  }
}

/// Returns a copy of `tenv` carrying the structural record shape registry `rmap` in slot 5.
[[nodiscard]] AlVal xal_tenv_with_rmap(auto tenv, auto rmap) {
  if (al_is_null(tenv)) {
    return nullptr;
  } else {
    return std::vector<AlVal>{
      al_at_c<0>(tenv),
      al_at_c<1>(tenv),
      al_at_c<2>(tenv),
      al_at_c<3>(tenv),
      al_if((al_len(tenv) >= int64_t{5}), [&]() { return al_at_c<4>(tenv); }, [&]() { return nullptr; }),
      rmap,
    };
  }
}

/// Emits a list of quoted S-expression elements as Lean `AVal` datum expressions.
[[nodiscard]] AlVal xal_emit_datum_list(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xal_emit_datum_list(al_tail(xs), al_cons(xal_emit_datum(al_head(xs)), acc));
  }
}

/// Translates a quoted Alien datum (scalar, symbol, vector literal, or pair tree) into a Lean `AVal` literal.
[[nodiscard]] AlVal xal_emit_datum(auto d) {
  if (al_is_null(d)) {
    return "AVal.nil";
  } else if (al_eq(d, true)) {
    return "aTrue";
  } else if (al_is_int(d)) {
    return al_cat("(AVal.int ", xal_lean_int(d), ")");
  } else if (al_is_str(d)) {
    return al_cat("(AVal.str ", xal_lean_bytes(d), ")");
  } else if (al_is_sym(d)) {
    return al_cat("(AVal.sym ", xal_lean_str(al_str(d)), ")");
  } else if (al_is_vec(d)) {
    return al_cat("(AVal.vec [", xal_join(xal_emit_datum_list(xal_vec_to_list(d), nullptr), ", "), "])");
  } else if (al_is_pair(d) &&
    al_eq(al_head(d), al_sym("__xa_vec_lit")) &&
    al_truthy(xal_proper_list_p(al_tail(d)))) {
    return al_cat("(AVal.vec [", xal_join(xal_emit_datum_list(al_tail(d), nullptr), ", "), "])");
  } else if (al_is_pair(d)) {
    return al_cat("(AVal.pair ", xal_emit_datum(al_head(d)), " ", xal_emit_datum(al_tail(d)), ")");
  } else {
    return "AVal.nil";
  }
}

/// Translates a list of argument expressions into Lean `AVal` expressions in source order.
[[nodiscard]] AlVal xal_emit_expr_list(auto xs, auto nf, auto int_vars, auto tenv, auto bvars, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xal_emit_expr_list(
      al_tail(xs),
      nf,
      int_vars,
      tenv,
      bvars,
      al_cons(xal_emit_expr(al_head(xs), nf, int_vars, tenv, bvars), acc)
    );
  }
}

/// Left-folds a binary Lean function name over emitted argument strings for variadic operators.
[[nodiscard]] AlVal xal_fold_left(auto op, auto items, auto acc) {
  if (al_is_null(items)) {
    return acc;
  } else {
    return xal_fold_left(op, al_tail(items), al_cat("(", op, " ", acc, " ", al_head(items), ")"));
  }
}

/// Right-folds a binary Lean function name (such as `aAppend`) over a reversed argument list.
[[nodiscard]] AlVal xal_fold_right_rev(auto op, auto ritems, auto acc) {
  if (al_is_null(ritems)) {
    return acc;
  } else {
    return xal_fold_right_rev(
      op,
      al_tail(ritems),
      al_cat("(", op, " ", al_head(ritems), " ", acc, ")")
    );
  }
}

/// Emits sequential `progn`/`with-arena` expressions via chained Lean `let _ := ...;` bindings.
[[nodiscard]] AlVal xal_emit_progn(auto exprs, auto nf, auto int_vars, auto tenv, auto bvars) {
  if (al_is_null(exprs)) {
    return "AVal.nil";
  } else if (al_is_null(al_tail(exprs))) {
    return xal_emit_expr(al_head(exprs), nf, int_vars, tenv, bvars);
  } else {
    return al_cat("(let _ := ", xal_emit_expr(al_head(exprs), nf, int_vars, tenv, bvars), "; ", xal_emit_progn(al_tail(exprs), nf, int_vars, tenv, bvars), ")");
  }
}

/// Emits short-circuiting `and` using `aTruth`, returning the final value or `AVal.nil`.
[[nodiscard]] AlVal xal_emit_and(auto args, auto nf, auto int_vars, auto tenv, auto bvars) {
  if (al_is_null(args)) {
    return "aTrue";
  } else if (al_is_null(al_tail(args))) {
    return xal_emit_expr(al_head(args), nf, int_vars, tenv, bvars);
  } else {
    return al_cat("(if aTruth ", xal_emit_expr(al_head(args), nf, int_vars, tenv, bvars), " then ", xal_emit_and(al_tail(args), nf, int_vars, tenv, bvars), " else AVal.nil)");
  }
}

/// Emits short-circuiting `or`, binding each test to `__xal_or` so truthy operands evaluate once.
[[nodiscard]] AlVal xal_emit_or(auto args, auto nf, auto int_vars, auto tenv, auto bvars) {
  if (al_is_null(args)) {
    return "AVal.nil";
  } else if (al_is_null(al_tail(args))) {
    return xal_emit_expr(al_head(args), nf, int_vars, tenv, bvars);
  } else {
    return al_cat("(let __xal_or := ", xal_emit_expr(al_head(args), nf, int_vars, tenv, bvars), "; if aTruth __xal_or then __xal_or else ", xal_emit_or(al_tail(args), nf, int_vars, tenv, bvars), ")");
  }
}

/// Recognizes an unshadowed `t` cond clause as an unconditional fallback branch.
[[nodiscard]] AlVal xal_emit_cond_default_p(auto test, auto int_vars, [[maybe_unused]] auto tenv, auto bvars) {
  return (al_eq(test, true) &&
    (!(al_truthy(al_member(test, bvars)))) &&
    (!(al_truthy(al_member(test, int_vars)))));
}

/// Translates `cond` clauses into nested Lean `if aTruth ... then ... else ...` expressions.
[[nodiscard]] AlVal xal_emit_cond(auto clauses, auto nf, auto int_vars, auto tenv, auto bvars) {
  if (al_is_null(clauses)) {
    return "AVal.nil";
  } else {
    const auto cl = al_head(clauses);
    const auto test = al_head(cl);
    const auto body = al_tail(cl);
    const auto is_def = xal_emit_cond_default_p(test, int_vars, tenv, bvars);
    const auto bstr = [&]() -> AlVal {
      if (al_is_null(body)) {
        if (al_truthy(is_def)) {
          return "aTrue";
        } else {
          return xal_emit_expr(test, nf, int_vars, tenv, bvars);
        }
      } else {
        return xal_emit_progn(body, nf, int_vars, tenv, bvars);
      }
    }();
    if (al_truthy(is_def)) {
      return bstr;
    } else {
      return al_cat("(if aTruth ", xal_emit_expr(test, nf, int_vars, tenv, bvars), " then ", bstr, " else ", xal_emit_cond(al_tail(clauses), nf, int_vars, tenv, bvars), ")");
    }
  }
}

