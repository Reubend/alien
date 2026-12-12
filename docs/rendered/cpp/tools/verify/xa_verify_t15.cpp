// [Alien pure view (cpp) | 332 fns, 0 structs | 0 effectful]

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
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}
inline std::vector<AlVal> al_try_parse_lisp(const std::string&) { return {}; }

[[nodiscard]] std::string xan_t15_hex8(int64_t h, int64_t i, std::string acc);
[[nodiscard]] AlVal xan_t15_refine_merge(auto r, auto refs, auto aliases, int64_t depth);
[[nodiscard]] AlVal xan_t15_subst_sym_list(auto xs, auto from, auto to);
[[nodiscard]] AlVal xan_t15_subst_sym(auto e, auto from, auto to);
[[nodiscard]] bool xan_t15_nested_rec_list_p(auto xs, auto rc, int64_t depth);
[[nodiscard]] bool xan_t15_nested_t12_list_p(auto xs, auto aliases, bool top, int64_t depth);
[[nodiscard]] bool xan_t15_str_lt(std::string a, std::string b, int64_t i);
[[nodiscard]] bool xan_t15_refined_fields_p(auto fs, auto rc);
[[nodiscard]] AlVal xan_t15_canon_fields(auto fs, auto rc, int64_t depth, int64_t idx, auto acc);
[[nodiscard]] AlVal xan_t15_canon_ftype(auto raw, auto rc, int64_t depth);
[[nodiscard]] bool xan_t15_find_rec_form(auto stk);
[[nodiscard]] AlVal xan_t15_canon_text_fields(auto fs, auto tail);
[[nodiscard]] AlVal xan_t15_register(bool closed, auto fs, auto rc);
[[nodiscard]] std::string xan_t15_fresh_name(std::string base, auto reg, int64_t n);
[[nodiscard]] AlVal xan_t15_alias_rec(std::string k, auto rc, int64_t depth);
[[nodiscard]] AlVal xan_t15_struct_fields(auto fs, auto acc);
[[nodiscard]] AlVal xan_t15_struct_decls_loop(auto ks, auto rc, auto done, auto acc);
[[nodiscard]] AlVal xan_t15_emit_shape(std::string nm, auto rc, auto done, auto acc);
[[nodiscard]] AlVal xan_t15_emit_deps(auto fs, auto rc, auto done, auto acc);
[[nodiscard]] AlVal xan_t15_field_of_loop(auto fs, std::string k);
[[nodiscard]] bool xan_t15_lit_pairs_p(auto xs);
[[nodiscard]] AlVal xan_t15_rw_expr(auto e, auto wenv, auto want);
[[nodiscard]] AlVal xan_t15_rw_form(auto e, auto wenv, auto want);
[[nodiscard]] AlVal xan_t15_rw_scoped(auto e, auto wenv, auto want);
[[nodiscard]] AlVal xan_t15_rw_arms(auto cls, auto wenv, auto want, bool pat, auto acc, auto ks);
[[nodiscard]] bool xan_t15_rec_op_name_p(auto hd);
[[nodiscard]] AlVal xan_t15_rw_generic(auto e, auto wenv);
[[nodiscard]] AlVal xan_t15_rw_ctl(auto e, auto wenv, auto want);
[[nodiscard]] AlVal xan_t15_rw_tails(auto xs, auto wenv, auto want, bool all_tails, auto acc, auto ks);
[[nodiscard]] AlVal xan_t15_join_kinds(auto ks);
[[nodiscard]] AlVal xan_t15_rw_cond(auto e, auto wenv, auto want);
[[nodiscard]] AlVal xan_t15_rw_clauses(auto cls, auto wenv, auto want, auto acc, auto ks);
[[nodiscard]] bool xan_t15_reck_p(auto k);
[[nodiscard]] AlVal xan_t15_rw_let(auto e, auto wenv, auto want);
[[nodiscard]] AlVal xan_t15_rw_lambda(auto e, auto wenv);
[[nodiscard]] AlVal xan_t15_rw_call(auto e, auto wenv);
[[nodiscard]] AlVal xan_t15_rw_call_args(auto as, auto pts, auto wenv, auto f, int64_t i, auto acc);
[[nodiscard]] AlVal xan_t15_rw_lit(auto e, auto wenv, std::string want);
[[nodiscard]] AlVal xan_t15_lit_loop(auto xs, auto ri, auto wenv, int64_t i, auto binds, auto got, std::unordered_map<std::string, bool> seen);
[[nodiscard]] AlVal xan_t15_lit_finish(auto ri, auto binds, auto got);
[[nodiscard]] AlVal xan_t15_lit_args(auto fs, auto got, auto acc);
[[nodiscard]] AlVal xan_t15_rw_recop(auto e, auto wenv);
[[nodiscard]] AlVal xan_t15_recop_on(auto op, auto rx, auto ri, auto rest, auto wenv);
[[nodiscard]] AlVal xan_t15_op_get(auto rx, auto ri, auto f, std::string k, auto more);
[[nodiscard]] AlVal xan_t15_op_get_or(auto rx, auto ri, auto f, std::string k, auto more, auto wenv);
[[nodiscard]] bool xan_t15_nonnil_ty_p(auto ty);
[[nodiscard]] AlVal xan_t15_op_has(auto rx, auto ri, auto f, auto more);
[[nodiscard]] AlVal xan_t15_op_put(auto rx, auto ri, auto f, std::string k, auto more, auto wenv);
[[nodiscard]] AlVal xan_t15_opt_val(auto f, auto v);
[[nodiscard]] AlVal xan_t15_op_del(auto rx, auto ri, auto f, std::string k, auto more);
[[nodiscard]] AlVal xan_t15_op_len(auto rx, auto ri, auto rest);
[[nodiscard]] int64_t xan_t15_count_req(auto fs, int64_t n);
[[nodiscard]] AlVal xan_t15_len_sum(auto fs, auto ri, auto acc);
[[nodiscard]] AlVal xan_t15_op_merge(auto rx, auto ri, auto rest, auto wenv);
[[nodiscard]] AlVal xan_t15_merge_build(auto ra, auto rb, auto ri, auto rj, auto rc);
[[nodiscard]] AlVal xan_t15_merge_fields(auto fa, auto fb, auto acc);
[[nodiscard]] AlVal xan_t15_only_fields(auto fs, auto acc);
[[nodiscard]] AlVal xan_t15_drop_key(auto fs, std::string k);
[[nodiscard]] AlVal xan_t15_renumber(auto fs, int64_t i, auto acc);
[[nodiscard]] AlVal xan_t15_merge_args(auto fs, auto ri, auto rj, auto acc);
[[nodiscard]] AlVal xan_t15_field_tys(auto fs, auto acc);
[[nodiscard]] AlVal xan_t15_struct_acc_sigs(std::string ns, auto nm, auto fields, auto sigs);
[[nodiscard]] AlVal xan_t15_taken(auto xs, int64_t n);
[[nodiscard]] AlVal xan_t15_dropn(auto xs, int64_t n);
[[nodiscard]] AlVal xan_t15_ref_rec_in(auto stk, auto rc);
[[nodiscard]] bool xan_t15_has_preds(auto fs);
[[nodiscard]] AlVal xan_t15_strip_quotes(auto e);
[[nodiscard]] AlVal xan_t15_assoc_names(auto ms);
[[nodiscard]] bool xan_t15_rec_target_p(auto ts);
[[nodiscard]] bool xan_t15_pimpl_p(auto f);
[[nodiscard]] bool xan_t15_mentions_list_p(auto xs, std::string v, auto assocs);
[[nodiscard]] AlVal xan_t15_strs(auto xs);
[[nodiscard]] AlVal xan_t15_trait_body(auto ms, auto assocs, auto methods, auto supers, auto err);
[[nodiscard]] AlVal xan_t15_super_list(auto sv);
[[nodiscard]] AlVal xan_t15_chk_methods(auto ms, auto tps, auto assocs, std::string tn);
[[nodiscard]] AlVal xan_t15_first_unmentioned(auto tps, auto m, auto assocs);
[[nodiscard]] AlVal xan_t15_chk_supers(auto ss, auto tps, std::string tn);
[[nodiscard]] bool xan_t15_all_in(auto xs, auto ys);
[[nodiscard]] AlVal xan_t15_reg_methods(auto ms, std::string tn, auto mmap);
[[nodiscard]] AlVal xan_t15_name_clash(auto names, std::unordered_map<std::string, std::string> m);
[[nodiscard]] AlVal xan_t15_mnames(auto ms, auto acc);
[[nodiscard]] AlVal xan_t15_reg_assocs(auto ks, std::string tn, auto amap);
[[nodiscard]] AlVal xan_t15_tsubst_list(auto xs, auto bm);
[[nodiscard]] AlVal xan_t15_match_list(auto ps, auto as, auto vars, auto bm, auto assocs);
[[nodiscard]] AlVal xan_t15_norm_list(auto xs, auto gt, int64_t fuel, auto acc);
[[nodiscard]] AlVal xan_t15_proj_binding(std::string a, auto tuple, auto gt);
[[nodiscard]] std::string xan_t15_tuple_text(auto tuple);
[[nodiscard]] AlVal xan_t15_find_inst(std::string tn, auto tuple, auto gt);
[[nodiscard]] AlVal xan_t15_find_inst_loop(auto is, std::string k);
[[nodiscard]] AlVal xan_t15_missing_method(auto ms, auto defs);
[[nodiscard]] AlVal xan_t15_method_names(auto ms, auto acc);
[[nodiscard]] AlVal xan_t15_unknown_key(auto ks, auto m);
[[nodiscard]] AlVal xan_t15_map_car(auto xs);
[[nodiscard]] AlVal xan_t15_syms(auto xs);
[[nodiscard]] bool xan_t15_all_bound(auto vars, auto bm);
[[nodiscard]] bool xan_t15_bounds_ok(auto decls, auto bm, auto gt);
[[nodiscard]] bool xan_t15_has_all(auto trs, auto ty, auto gt);
[[nodiscard]] bool xan_t15_has_impl1(std::string tn, auto ty, auto gt);
[[nodiscard]] AlVal xan_t15_subst_defs(auto ks, auto defs, auto bm, auto acc);
[[nodiscard]] AlVal xan_t15_subst_binds(auto ks, auto binds, auto bm, auto acc);
[[nodiscard]] AlVal xan_t15_subst_def(auto d, auto bm);
[[nodiscard]] AlVal xan_t15_map_annots(auto d, auto fn);
[[nodiscard]] AlVal xan_t15_ma_prefix(auto pre, auto fn);
[[nodiscard]] AlVal xan_t15_ma_params(auto ps, auto fn);
[[nodiscard]] AlVal xan_t15_ma_body_list(auto xs, auto fn);
[[nodiscard]] AlVal xan_t15_ma_body(auto e, auto fn);
[[nodiscard]] AlVal xan_t15_ma_binders(auto bs, auto fn);
[[nodiscard]] bool xan_t15_unify_list(auto ps, auto qs, auto vp, auto vq);
[[nodiscard]] AlVal xan_t15_inst_pats(auto is, auto acc);
[[nodiscard]] AlVal xan_t15_pimpl_pats(auto ps, auto acc);
[[nodiscard]] AlVal xan_t15_first_overlap(auto pats);
[[nodiscard]] AlVal xan_t15_overlap_with(auto p, auto qs);
[[nodiscard]] bool xan_t15_modelled_list_p(auto xs);
[[nodiscard]] AlVal xan_t15_chk_inst_supers(auto ss, auto tr, auto inst, auto gt);
[[nodiscard]] AlVal xan_t15_zip_map(auto ks, auto vs, auto acc);
[[nodiscard]] AlVal xan_t15_chk_inst_binds(auto as, auto tr, auto inst, auto gt);
[[nodiscard]] AlVal xan_t15_shorthand(auto trs, auto v, auto cs);
[[nodiscard]] bool xan_t15_cs_t15_p(auto cs, auto gt);
[[nodiscard]] AlVal xan_t15_shorthand_params(auto ps, auto cs);
[[nodiscard]] AlVal xan_t15_traits_on(auto v, auto cs);
[[nodiscard]] bool xan_t15_entailed_p(std::string tn, auto args, auto cs);
[[nodiscard]] AlVal xan_t15_solve_one(auto c, auto vars, auto sols, auto gt, auto acc);
[[nodiscard]] AlVal xan_t15_extend(auto c, auto vars, auto s, auto gt);
[[nodiscard]] AlVal xan_t15_ext_insts(auto args, auto vars, auto s, auto is, auto acc);
[[nodiscard]] AlVal xan_t15_ext_legacy(std::string v, auto s, auto keys, auto acc);
[[nodiscard]] bool xan_t15_eq_holds(auto lhs, auto rhs, auto s, auto gt);
[[nodiscard]] AlVal xan_t15_vars_in(auto stk, auto vars, auto acc);
[[nodiscard]] AlVal xan_t15_full_sols(auto sols, auto cvars, auto acc);
[[nodiscard]] std::string xan_t15_sol_key(auto s, auto cvars);
[[nodiscard]] AlVal xan_t15_sol_tuple(auto s, auto cvars);
[[nodiscard]] bool xan_t15_sol_member(std::string k, auto sols, auto cvars);
[[nodiscard]] std::string xan_t15_comps(auto tuple);
[[nodiscard]] AlVal xan_t15_assoc_bm(auto as, auto tuple, auto bm);
[[nodiscard]] AlVal xan_t15_first_unbound(auto vars, auto bm);
[[nodiscard]] bool xan_t15_proj_args_ok(auto ptys, auto atys, auto bm, auto gt);
[[nodiscard]] AlVal xan_t15_find_sol(auto sols, std::string k, auto cvars);
[[nodiscard]] std::string xan_t15_gen_miss(auto gr, auto bm, auto gt);
[[nodiscard]] AlVal xan_t15_failing_eq(auto cs, auto bm, auto gt);
[[nodiscard]] bool xan_t15_all_ty(auto tys, auto ty);
[[nodiscard]] AlVal xan_t15_tw(auto e, auto env, auto want, auto gt);
[[nodiscard]] AlVal xan_t15_tw_scoped(auto e, auto env, auto gt);
[[nodiscard]] AlVal xan_t15_tw_arms(auto cls, auto env, bool pat, auto gt, auto acc);
[[nodiscard]] AlVal xan_t15_tw_plain(auto e, auto env, auto gt);
[[nodiscard]] AlVal xan_t15_tw_call(auto e, auto env, auto want, auto gt);
[[nodiscard]] AlVal xan_t15_find_mrec(auto ms, std::string h);
[[nodiscard]] AlVal xan_t15_tw_let(auto e, auto env, auto want, auto gt);
[[nodiscard]] AlVal xan_t15_tw_binds(auto bs, auto env, bool seq, auto outer, auto gt, auto acc);
[[nodiscard]] AlVal xan_t15_tw_tails(auto xs, auto env, auto want, auto gt, auto acc, auto ty);
[[nodiscard]] AlVal xan_t15_tw_ctl(auto e, auto env, auto want, auto gt);
[[nodiscard]] AlVal xan_t15_tw_branches(auto xs, auto env, auto want, auto gt, auto acc, auto tys, bool all);
[[nodiscard]] AlVal xan_t15_tw_cond(auto e, auto env, auto want, auto gt);
[[nodiscard]] AlVal xan_t15_tw_cls(auto cls, auto env, auto want, auto gt, auto acc);
[[nodiscard]] AlVal xan_t15_last_want(auto xs, auto want);
[[nodiscard]] AlVal xan_t15_tw_lambda(auto e, auto env, auto gt);
[[nodiscard]] AlVal xan_t15_emit_methods(auto ms, auto tr, auto inst, auto gt, auto acc);
[[nodiscard]] AlVal xan_t15_bind_assocs(auto as, auto inst, auto bm);
[[nodiscard]] AlVal xan_t15_free_vars(auto vars, auto cvars);
[[nodiscard]] AlVal xan_t15_tw_members(auto ms, auto gt, auto acc);
[[nodiscard]] AlVal xan_t15_emit_insts_of(auto tns, auto gt, auto acc);
[[nodiscard]] AlVal xan_t15_emit_inst_list(auto is, auto gt, auto acc);
[[nodiscard]] AlVal xan_t15_emit_gens_of(auto gns, auto gt, auto acc);
[[nodiscard]] AlVal xan_t15_body_annots(auto stk, auto acc);
[[nodiscard]] AlVal xan_t15_binder_tys(auto bs, auto acc);
[[nodiscard]] AlVal xan_t15_subterms(auto stk, auto acc);
[[nodiscard]] AlVal xan_t15_add_ty(auto ty, auto acc);
[[nodiscard]] bool xan_t15_ty_member(std::string k, auto tys);
[[nodiscard]] AlVal xan_t15_pos_cands(auto p, auto vars, auto dem, auto acc);
[[nodiscard]] AlVal xan_t15_cross(auto xs, auto rest, auto acc);
[[nodiscard]] AlVal xan_t15_cons_each(auto x, auto ts, auto acc);
[[nodiscard]] AlVal xan_t15_inst_pimpls(auto pis, auto dem, auto gt);
[[nodiscard]] AlVal xan_t15_inst_tuples(std::string tn, auto pi, auto tuples, auto gt);
[[nodiscard]] AlVal xan_t15_serve_loop(auto pis, auto tuple, auto gt);
[[nodiscard]] AlVal xan_t15_unused_default(auto ms, auto is);
[[nodiscard]] bool xan_t15_inherits_p(std::string m, auto is);
[[nodiscard]] AlVal xan_t15_unused_pimpl(auto pis, auto is);
[[nodiscard]] bool xan_t15_some_inst_of(auto pi, auto is);
[[nodiscard]] AlVal xan_t15_chk_all_insts(auto tns, auto gt);
[[nodiscard]] AlVal xan_t15_traits(auto forms);

/// Case-folded name test, the reader's symbol identity.
// local
[[nodiscard]] bool xan_t15_is(auto x, std::string name) {
  return (al_is_sym(x) && (!al_is_null(x)) && al_equal(al_string_downcase(al_str(x)), name));
}

/// Keyword symbol (`:host`, `:where`, `:type`, `:opt`).
[[nodiscard]] bool xan_t15_kw_p(auto x) {
  return (al_is_sym(x) &&
    (!al_is_null(x)) &&
    al_truthy([&]() -> AlVal {
      const auto s = al_str(x);
      return ((al_len(s) > int64_t{0}) && (al_at_c<0>(s) == int64_t{58}));
    }()));
}

/// Declared names may never start with a space (design 4.3): the checker's record encoding reserves them.
[[nodiscard]] bool xan_t15_space_sym_p(auto x) {
  return (al_is_sym(x) &&
    (!al_is_null(x)) &&
    al_truthy([&]() -> AlVal {
      const auto s = al_str(x);
      return ((al_len(s) > int64_t{0}) && (al_at_c<0>(s) == int64_t{32}));
    }()));
}

/// The reserved-name diagnostic of design 4.3.
// local
[[nodiscard]] AlVal xan_t15_space_err(auto x) {
  return al_cons(nullptr, al_cat("Type error: type name |", al_str(x), "| is reserved: names may not start with a space"));
}

/// Prefix of every synthesized record struct; user source may never spell it.
[[nodiscard]] AlVal xan_t15_rec_pfx() {
  return "__xan_rec_";
}

/// Hex digit of a nibble.
// local
[[nodiscard]] std::string xan_t15_hexd(int64_t v) {
  return al_sub("0123456789abcdef", v, al_fx_add(v, int64_t{1}));
}

/// FNV-1a-32 of a string, over its bytes.
// local
[[nodiscard]] int64_t xan_t15_fnv_loop(std::string s, int64_t i, int64_t h) {
  if (i >= al_len(s)) {
    return h;
  } else {
    return xan_t15_fnv_loop(
      s,
      al_fx_add(i, int64_t{1}),
      (al_fx_mul((h ^ al_at(s, i)), int64_t{16777619}) & int64_t{4294967295LL})
    );
  }
}

/// Eight lowercase hex digits of FNV-1a-32 (the design's content-derived record name).
[[nodiscard]] std::string xan_t15_fnv32_hex(std::string s) {
  return xan_t15_hex8(xan_t15_fnv_loop(s, int64_t{0}, int64_t{2166136261LL}), int64_t{7}, "");
}

/// Format the low 32 bits of `h` as eight hex digits.
// local
[[nodiscard]] std::string xan_t15_hex8(int64_t h, int64_t i, std::string acc) {
  if (i < int64_t{0}) {
    return acc;
  } else {
    return xan_t15_hex8(
      al_shr(h, int64_t{4}),
      al_fx_sub(i, int64_t{1}),
      al_cat(xan_t15_hexd((h & int64_t{15})), acc)
    );
  }
}

/// Shallow walk: does any subterm satisfy a symbol predicate keyed by name? Quoted data is skipped.
// local
[[nodiscard]] AlVal xan_t15_find_sym(auto stk, std::string needle) {
  if (al_is_null(stk)) {
    return nullptr;
  } else if (al_is_pair(al_head(stk))) {
    if (al_eq(al_head(al_head(stk)), al_sym("quote"))) {
      return xan_t15_find_sym(al_tail(stk), needle);
    } else {
      return xan_t15_find_sym(
        al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))),
        needle
      );
    }
  } else if (al_is_sym(al_head(stk)) &&
    (!al_is_null(al_head(stk))) &&
    al_truthy(xan_str_contains_p(al_string_downcase(al_str(al_head(stk))), needle))) {
    return al_head(stk);
  } else {
    return xan_t15_find_sym(al_tail(stk), needle);
  }
}

/// Recognize a `(record ...)` / `(!record ...)` type form.
[[nodiscard]] bool xan_t15_rec_form_p(auto x) {
  return (al_is_pair(x) &&
    al_truthy(xan_proper_list_p(x)) &&
    (xan_t15_is(al_head(x), "record") || xan_t15_is(al_head(x), "!record")));
}

/// Most record types one annotation may nest (design 4.1).
// local
[[nodiscard]] AlVal xan_t15_rec_depth_cap() {
  return int64_t{16};
}

/// Record context: #(ralias reg canon refs aliases defs) where `ralias` maps a record alias to its struct name,
/// `reg` a struct name to its record info, `canon` a canonical text to its struct name, `refs` a refined alias to
/// `(base binder preds)`, `aliases` every plain alias to its body and `defs` the names the program defines.
// local
[[nodiscard]] AlVal xan_t15_rctx(auto ralias, auto reg, auto canon, auto refs, auto aliases, auto defs) {
  return std::vector<AlVal>{ralias, reg, canon, refs, aliases, defs};
}

/// Record info: #(sname closed fields) with fields `#(key-lc req type idx nullable preds)` sorted by key.
// local
[[nodiscard]] AlVal xan_t15_rinfo(auto sname, auto closed, auto fields) {
  return std::vector<AlVal>{sname, closed, fields};
}

/// Value-field name of record field `idx`.
// local
[[nodiscard]] std::string xan_t15_kfield(int64_t idx) {
  return al_cat("k", al_str(idx));
}

/// Presence-flag field name of optional record field `idx`.
// local
[[nodiscard]] std::string xan_t15_hfield(int64_t idx) {
  return al_cat("h", al_str(idx));
}

/// Accessor or updater symbol of a synthesized record struct.
[[nodiscard]] AlVal xan_t15_rec_op(std::string sname, std::string op) {
  return al_sym(al_cat(al_string_downcase(sname), "-", op));
}

/// Refinement shape of a type: `(Base binder pred ...)` with a symbol binder, returned as `(base binder preds)`.
// local
[[nodiscard]] AlVal xan_t15_refine_shape(auto ty) {
  if (al_is_pair(ty) &&
    al_truthy(xan_proper_list_p(ty)) &&
    (xan_proper_list_len(ty) >= int64_t{3}) &&
    al_is_sym(al_head(ty)) &&
    al_truthy(xan_name_sym_p(al_head(al_tail(ty)))) &&
    (!xan_t15_kw_p(al_head(al_tail(ty)))) &&
    al_is_pair(al_nth(int64_t{2}, ty))) {
    return al_list(al_head(ty), al_head(al_tail(ty)), al_tail(al_tail(ty)));
  } else {
    return nullptr;
  }
}

/// Resolve a field type to `(base preds)` through refined aliases (chains included, depth-capped); preds are
/// already instantiated over the binder symbol `p` returned alongside: `(base binder preds)`.
// local
[[nodiscard]] AlVal xan_t15_field_refine(auto ty, auto refs, auto aliases, int64_t depth) {
  if (depth > int64_t{32}) {
    return nullptr;
  } else if (al_is_sym(ty) && (!al_is_null(ty)) && al_has(aliases, al_string_downcase(al_str(ty)))) {
    const auto r = xan_t18_rec_follow_refine(ty, aliases, int64_t{0});
    if (al_is_null(r)) {
      return nullptr;
    } else {
      return xan_t15_refine_merge(r, refs, aliases, depth);
    }
  } else {
    const auto r = xan_t15_refine_shape(ty);
    if (al_is_null(r)) {
      return nullptr;
    } else {
      return xan_t15_refine_merge(r, refs, aliases, depth);
    }
  }
}

/// Combine one refinement layer with the layers of its base alias, renaming the base's binder to ours.
// local
[[nodiscard]] AlVal xan_t15_refine_merge(auto r, auto refs, auto aliases, int64_t depth) {
  const auto inner = xan_t15_field_refine(al_head(r), refs, aliases, al_fx_add(depth, int64_t{1}));
  if (al_is_null(inner)) {
    return r;
  } else {
    return al_list(
      al_head(inner),
      al_head(al_tail(r)),
      xan_append_fast(
        xan_t15_subst_sym_list(
          al_nth(int64_t{2}, inner),
          al_head(al_tail(inner)),
          al_head(al_tail(r))
        ),
        al_nth(int64_t{2}, r)
      )
    );
  }
}

/// Substitute a symbol by a term in every form of a list (quoted data untouched).
[[nodiscard]] AlVal xan_t15_subst_sym_list(auto xs, auto from, auto to) {
  if (!al_is_pair(xs)) {
    return xs;
  } else {
    return al_cons(xan_t15_subst_sym(al_head(xs), from, to), xan_t15_subst_sym_list(al_tail(xs), from, to));
  }
}

/// Substitute a symbol by a term in one form, leaving quoted data and shadowed `let`/`let*` scopes untouched.
[[nodiscard]] AlVal xan_t15_subst_sym(auto e, auto from, auto to) {
  return xan_t12_subst_pred(e, from, to);
}

/// True when a type (through plain aliases) contains a record anywhere below a container head (a quoted singleton
/// symbol `'circle` is a literal, never a type reference, even when it case-folds to an alias name).
// local
[[nodiscard]] bool xan_t15_nested_rec_p(auto ty, auto rc, bool top, int64_t depth) {
  if (depth > int64_t{64}) {
    return true;
  } else if (xan_t15_rec_form_p(ty)) {
    return (!top);
  } else if (al_is_sym(ty) && (!al_is_null(ty))) {
    const auto s = al_string_downcase(al_str(ty));
    return (((!top) && al_has(al_at_c<0>(rc), s)) ||
      ((!top) && al_string_eq_at(s, int64_t{0}, xan_t15_rec_pfx())));
  } else if (al_is_pair(ty) && al_eq(al_head(ty), al_sym("quote"))) {
    return false;
  } else if (al_is_pair(ty) && al_truthy(xan_proper_list_p(ty))) {
    return xan_t15_nested_rec_list_p(al_tail(ty), rc, depth);
  } else {
    return false;
  }
}

/// xan-t15-nested-rec-p over the arguments of a container type.
// local
[[nodiscard]] bool xan_t15_nested_rec_list_p(auto xs, auto rc, int64_t depth) {
  if (!al_is_pair(xs)) {
    return false;
  } else if (xan_t15_nested_rec_p(al_head(xs), rc, false, al_fx_add(depth, int64_t{1}))) {
    return true;
  } else {
    return xan_t15_nested_rec_list_p(al_tail(xs), rc, depth);
  }
}

/// Wave-T12 features below a container inside a record field (refined aliases, singleton unions, length variables)
/// are beyond the direct-field boundary of design 4.7 and fail closed.
// local
[[nodiscard]] bool xan_t15_nested_t12_p(auto ty, auto aliases, bool top, int64_t depth) {
  if (depth > int64_t{64}) {
    return true;
  } else if (al_is_sym(ty) && (!al_is_null(ty))) {
    return ((!top) && (!(al_is_null(xan_t18_rec_follow_refine(ty, aliases, int64_t{0})))));
  } else if (!(al_is_pair(ty) && al_truthy(xan_proper_list_p(ty)))) {
    return false;
  } else if (al_eq(al_head(ty), al_sym("quote"))) {
    return (!top);
  } else if ((!top) && (!al_is_null(xan_t15_refine_shape(ty)))) {
    return true;
  } else if (xan_t15_is(al_head(ty), "vec") &&
    (xan_proper_list_len(ty) == int64_t{3}) &&
    al_is_sym(al_nth(int64_t{2}, ty))) {
    return true;
  } else if (xan_t15_is(al_head(ty), "or")) {
    return xan_t15_nested_t12_list_p(al_tail(ty), aliases, top, depth);
  } else {
    return xan_t15_nested_t12_list_p(al_tail(ty), aliases, false, depth);
  }
}

/// xan-t15-nested-t12-p over a list of type arguments.
// local
[[nodiscard]] bool xan_t15_nested_t12_list_p(auto xs, auto aliases, bool top, int64_t depth) {
  if (!al_is_pair(xs)) {
    return false;
  } else if (xan_t15_nested_t12_p(al_head(xs), aliases, top, al_fx_add(depth, int64_t{1}))) {
    return true;
  } else {
    return xan_t15_nested_t12_list_p(al_tail(xs), aliases, top, depth);
  }
}

/// Parse the fields of a record form into `#(key-lc req raw-type)` triples plus the openness flag, or an error.
// local
[[nodiscard]] AlVal xan_t15_parse_fields(auto fs, std::unordered_map<std::string, bool> seen, auto acc) {
  if (al_is_null(fs)) {
    return al_cons(true, al_cons(true, al_reverse(acc)));
  } else if (xan_t15_is(al_head(fs), "&open")) {
    if (al_is_null(al_tail(fs))) {
      return al_cons(true, al_cons(nullptr, al_reverse(acc)));
    } else if (al_is_pair(al_tail(fs)) &&
      al_is_null(al_tail(al_tail(fs))) &&
      al_is_sym(al_head(al_tail(fs))) &&
      (!xan_t15_kw_p(al_head(al_tail(fs))))) {
      return al_cons(nullptr, al_cat("Unmodelled record operation: row variable ", al_str(al_head(al_tail(fs)))));
    } else {
      return al_cons(nullptr, "Type error: &open must end a record type");
    }
  } else {
    const auto f = al_head(fs);
    if (!(al_is_pair(f) && al_truthy(xan_proper_list_p(f)))) {
      return al_cons(nullptr, al_cat("Type error: malformed record field ", al_format_sexp(f), ", expected (:key T) or (:key :opt T)"));
    } else if (!xan_t15_kw_p(al_head(f))) {
      return al_cons(nullptr, al_cat("Type error: record key must be a keyword symbol, got ", al_format_sexp(al_head(f))));
    } else if (!(((xan_proper_list_len(f) == int64_t{2}) && (!xan_t15_kw_p(al_head(al_tail(f))))) ||
      ((xan_proper_list_len(f) == int64_t{3}) &&
        xan_t15_is(al_head(al_tail(f)), ":opt") &&
        (!(xan_t15_kw_p(al_nth(int64_t{2}, f))))))) {
      return al_cons(nullptr, al_cat("Type error: malformed record field ", al_format_sexp(f), ", expected (:key T) or (:key :opt T)"));
    } else if (al_has(seen, al_string_downcase(al_str(al_head(f))))) {
      return al_cons(nullptr, al_cat("Type error: duplicate record key ", al_string_downcase(al_str(al_head(f)))));
    } else {
      return xan_t15_parse_fields(
        al_tail(fs),
        al_put(seen, al_string_downcase(al_str(al_head(f))), true),
        al_cons(std::vector<AlVal>{
          al_string_downcase(al_str(al_head(f))),
          (xan_proper_list_len(f) == int64_t{2}),
          al_if((xan_proper_list_len(f) == int64_t{2}), [&]() { return al_head(al_tail(f)); }, [&]() { return al_nth(int64_t{2}, f); }),
        }, acc)
      );
    }
  }
}

/// Insert one parsed field into a key-sorted list.
// local
[[nodiscard]] AlVal xan_t15_ins_field(auto f, auto xs) {
  if (al_is_null(xs)) {
    return al_list(f);
  } else if (xan_t15_str_lt(al_at_c<0>(f), al_at_c<0>(al_head(xs)), int64_t{0})) {
    return al_cons(f, xs);
  } else {
    return al_cons(al_head(xs), xan_t15_ins_field(f, al_tail(xs)));
  }
}

/// Bytewise string order (shorter prefix first), the canonical key order.
[[nodiscard]] bool xan_t15_str_lt(std::string a, std::string b, int64_t i) {
  if (i >= al_len(b)) {
    return false;
  } else if (i >= al_len(a)) {
    return true;
  } else if (al_at(a, i) < al_at(b, i)) {
    return true;
  } else if (al_at(a, i) > al_at(b, i)) {
    return false;
  } else {
    return xan_t15_str_lt(a, b, al_fx_add(i, int64_t{1}));
  }
}

/// Sort parsed fields by key.
// local
[[nodiscard]] AlVal xan_t15_sort_fields(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xan_t15_sort_fields(al_tail(xs), xan_t15_ins_field(al_head(xs), acc));
  }
}

/// True when a type admits nil, so an optional key of that type needs its presence flag to tell absent from nil.
// local
[[nodiscard]] bool xan_t15_nullable_p(auto ty) {
  return (al_is_null(ty) ||
    xan_t15_is(ty, "any") ||
    xan_t15_is(ty, "nil") ||
    (al_is_pair(ty) &&
      (xan_t15_is(al_head(ty), "?") ||
        (xan_t15_is(al_head(ty), "or") && (!(al_is_null(al_member(nullptr, al_tail(ty)))))))));
}

/// Canonicalize a record form, registering it (and every record nested in a field) in the context. Returns
/// `(vec ok sname-or-error rc)`.
[[nodiscard]] AlVal xan_t15_canon_rec(auto r, auto rc, int64_t depth) {
  if (depth > xan_t15_rec_depth_cap()) {
    return std::vector<AlVal>{nullptr, "Type error: record type nests deeper than 16 levels", rc};
  } else {
    const auto pf = xan_t15_parse_fields(al_tail(r), {}, nullptr);
    if (al_is_null(al_head(pf))) {
      return std::vector<AlVal>{nullptr, al_tail(pf), rc};
    } else {
      const auto fr = xan_t15_canon_fields(
        xan_t15_sort_fields(al_tail(al_tail(pf)), nullptr),
        rc,
        depth,
        int64_t{0},
        nullptr
      );
      if (al_is_null(al_at_c<0>(fr))) {
        return fr;
      } else {
        return xan_t15_register(al_truthy(al_head(al_tail(pf))), al_at_c<1>(fr), al_at_c<2>(fr));
      }
    }
  }
}

/// True when a canonical field type names a registered record shape any of whose fields (recursively) is refined.
[[nodiscard]] bool xan_t15_refined_rec_p(auto ty, auto rc) {
  const auto ri = al_if((al_is_sym(ty) && (!al_is_null(ty))), [&]() { return al_map_get_or(al_at_c<1>(rc), al_string_downcase(al_str(ty)), nullptr); }, [&]() { return nullptr; });
  return ((!al_is_null(ri)) && xan_t15_refined_fields_p(al_at_c<2>(ri), rc));
}

/// True when some field carries refinement predicates or is itself a refined nested record.
// local
[[nodiscard]] bool xan_t15_refined_fields_p(auto fs, auto rc) {
  if (al_is_null(fs)) {
    return false;
  } else if (!al_is_null(al_at_c<5>(al_head(fs)))) {
    return true;
  } else if (xan_t15_refined_rec_p(al_at_c<2>(al_head(fs)), rc)) {
    return true;
  } else {
    return xan_t15_refined_fields_p(al_tail(fs), rc);
  }
}

/// Canonicalize each sorted field: nested records become their struct names, refined field types are reduced to
/// their base with the predicates kept, and fail-closed shapes are rejected. Returns `(vec ok fields-or-err rc)`.
// local
[[nodiscard]] AlVal xan_t15_canon_fields(auto fs, auto rc, int64_t depth, int64_t idx, auto acc) {
  if (al_is_null(fs)) {
    return std::vector<AlVal>{true, al_reverse(acc), rc};
  } else {
    const auto f = al_head(fs);
    const auto raw = al_at_c<2>(f);
    const auto aliases = al_at_c<4>(rc);
    const auto rr = xan_t15_canon_ftype(raw, rc, depth);
    if (al_is_null(al_at_c<0>(rr))) {
      return rr;
    } else if (xan_t15_nested_rec_p(al_at_c<1>(rr), al_at_c<2>(rr), true, int64_t{0})) {
      return std::vector<AlVal>{
        nullptr,
        al_cat("Unmodelled record operation: record nested inside a container in field ", al_at_c<0>(f)),
        rc,
      };
    } else if (xan_t15_nested_t12_p(raw, aliases, true, int64_t{0})) {
      return std::vector<AlVal>{
        nullptr,
        al_cat("Unmodelled record operation: Wave-T12 type nested inside record field ", al_at_c<0>(f)),
        rc,
      };
    } else if (xan_t15_refined_rec_p(al_at_c<1>(rr), al_at_c<2>(rr))) {
      return std::vector<AlVal>{
        nullptr,
        al_cat("Unmodelled record operation: record with refined fields nested in record field ", al_at_c<0>(f)),
        rc,
      };
    } else {
      const auto ref = xan_t15_field_refine(raw, al_at_c<3>(rc), aliases, int64_t{0});
      const auto ty = al_if(al_is_null(ref), [&]() { return al_at_c<1>(rr); }, [&]() { return al_head(ref); });
      const auto preds = [&]() -> AlVal {
        if (al_is_null(ref)) {
          return nullptr;
        } else {
          return xan_t15_subst_sym_list(
            al_nth(int64_t{2}, ref),
            al_head(al_tail(ref)),
            al_sym("__xan_fld")
          );
        }
      }();
      return xan_t15_canon_fields(
        al_tail(fs),
        al_at_c<2>(rr),
        depth,
        al_fx_add(idx, int64_t{1}),
        al_cons(std::vector<AlVal>{al_at_c<0>(f), al_at_c<1>(f), ty, idx, xan_t15_nullable_p(ty), preds}, acc)
      );
    }
  }
}

/// Canonicalize one field type: a direct record form or record alias becomes its struct name.
// local
[[nodiscard]] AlVal xan_t15_canon_ftype(auto raw, auto rc, int64_t depth) {
  if (xan_t15_rec_form_p(raw)) {
    return xan_t15_canon_rec(raw, rc, al_fx_add(depth, int64_t{1}));
  } else if (al_is_sym(raw) &&
    (!al_is_null(raw)) &&
    al_has(al_at_c<0>(rc), al_string_downcase(al_str(raw)))) {
    return std::vector<AlVal>{
      true,
      al_sym(al_get(al_at_c<0>(rc), al_string_downcase(al_str(raw)))),
      rc,
    };
  } else if (al_is_pair(raw) &&
    al_truthy(xan_proper_list_p(raw)) &&
    xan_t15_find_rec_form(al_list(raw))) {
    return std::vector<AlVal>{
      nullptr,
      "Unmodelled record operation: record nested inside a container",
      rc,
    };
  } else {
    return std::vector<AlVal>{true, raw, rc};
  }
}

/// True when a record form occurs anywhere inside a type.
// local
[[nodiscard]] bool xan_t15_find_rec_form(auto stk) {
  if (al_is_null(stk)) {
    return false;
  } else if (xan_t15_rec_form_p(al_head(stk))) {
    return true;
  } else if (al_is_pair(al_head(stk))) {
    return xan_t15_find_rec_form(al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))));
  } else {
    return xan_t15_find_rec_form(al_tail(stk));
  }
}

/// Canonical text of a canonicalized field list (keys sorted, base types, refinement predicates included).
// local
[[nodiscard]] std::string xan_t15_canon_text(bool closed, auto fs) {
  return al_format_sexp(al_cons(al_sym("record"), xan_t15_canon_text_fields(
    fs,
    al_if(closed, [&]() { return nullptr; }, [&]() { return al_list(al_sym("&open")); })
  )));
}

/// Field part of xan-t15-canon-text.
// local
[[nodiscard]] AlVal xan_t15_canon_text_fields(auto fs, auto tail) {
  if (al_is_null(fs)) {
    return tail;
  } else {
    const auto f = al_head(fs);
    return al_cons(al_list(
      al_sym(al_at_c<0>(f)),
      (al_truthy(al_at_c<1>(f)) ? al_sym(":req") : al_sym(":opt")),
      al_at_c<2>(f),
      al_at_c<5>(f)
    ), xan_t15_canon_text_fields(al_tail(fs), tail));
  }
}

/// Register a canonical shape under its content-derived struct name (a `_N` suffix resolves hash collisions).
// local
[[nodiscard]] AlVal xan_t15_register(bool closed, auto fs, auto rc) {
  const auto txt = xan_t15_canon_text(closed, fs);
  if (al_has(al_at_c<2>(rc), txt)) {
    return std::vector<AlVal>{true, al_get(al_at_c<2>(rc), txt), rc};
  } else {
    const auto nm = xan_t15_fresh_name(
      al_cat(xan_t15_rec_pfx(), xan_t15_fnv32_hex(txt)),
      al_at_c<1>(rc),
      int64_t{1}
    );
    return std::vector<AlVal>{
      true,
      nm,
      xan_t15_rctx(
        al_at_c<0>(rc),
        al_put(al_at_c<1>(rc), nm, xan_t15_rinfo(nm, closed, fs)),
        al_put(al_at_c<2>(rc), txt, nm),
        al_at_c<3>(rc),
        al_at_c<4>(rc),
        al_at_c<5>(rc)
      ),
    };
  }
}

/// First free struct name for a hash (the base, then `_2`, `_3`, ...).
// local
[[nodiscard]] std::string xan_t15_fresh_name(std::string base, auto reg, int64_t n) {
  const auto nm = al_if((n == int64_t{1}), [&]() { return base; }, [&]() { return al_cat(base, "_", al_str(n)); });
  if (al_has(reg, nm)) {
    return xan_t15_fresh_name(base, reg, al_fx_add(n, int64_t{1}));
  } else {
    return nm;
  }
}

/// Collect plain aliases and record aliases (`(type Name (record ...))`, possibly through other aliases).
// local
[[nodiscard]] AlVal xan_t15_collect_aliases(auto forms, auto aliases) {
  if (al_is_null(forms)) {
    return aliases;
  } else if (al_is_pair(al_head(forms)) &&
    al_eq(al_head(al_head(forms)), al_sym("type")) &&
    al_truthy(xan_proper_list_p(al_head(forms))) &&
    (xan_proper_list_len(al_head(forms)) == int64_t{3}) &&
    al_is_sym(al_head(al_tail(al_head(forms))))) {
    return xan_t15_collect_aliases(
      al_tail(forms),
      al_put(aliases, al_string_downcase(al_str(al_head(al_tail(al_head(forms))))), al_nth(int64_t{2}, al_head(forms)))
    );
  } else {
    return xan_t15_collect_aliases(al_tail(forms), aliases);
  }
}

/// Register every record alias, following alias-of-alias chains; generic record aliases fail closed.
// local
[[nodiscard]] AlVal xan_t15_reg_aliases(auto ks, auto rc) {
  if (al_is_null(ks)) {
    return std::vector<AlVal>{true, nullptr, rc};
  } else {
    const auto r = xan_t15_alias_rec(al_head(ks), rc, int64_t{0});
    if (al_is_null(al_at_c<0>(r))) {
      return r;
    } else {
      return xan_t15_reg_aliases(al_tail(ks), al_at_c<2>(r));
    }
  }
}

/// Resolve one alias: when it reaches a record, register the shape and map the alias to the struct.
// local
[[nodiscard]] AlVal xan_t15_alias_rec(std::string k, auto rc, int64_t depth) {
  const auto body = al_get(al_at_c<4>(rc), k);
  if (depth > int64_t{32}) {
    return std::vector<AlVal>{true, nullptr, rc};
  } else if (al_has(al_at_c<0>(rc), k)) {
    return std::vector<AlVal>{true, al_get(al_at_c<0>(rc), k), rc};
  } else if (xan_t15_rec_form_p(body)) {
    const auto r = xan_t15_canon_rec(body, rc, int64_t{0});
    if (al_is_null(al_at_c<0>(r))) {
      return r;
    } else {
      const auto rc2 = al_at_c<2>(r);
      return std::vector<AlVal>{
        true,
        al_at_c<1>(r),
        xan_t15_rctx(
          al_put(al_at_c<0>(rc2), k, al_at_c<1>(r)),
          al_at_c<1>(rc2),
          al_at_c<2>(rc2),
          al_at_c<3>(rc2),
          al_at_c<4>(rc2),
          al_at_c<5>(rc2)
        ),
      };
    }
  } else if (al_is_sym(body) &&
    (!al_is_null(body)) &&
    al_has(al_at_c<4>(rc), al_string_downcase(al_str(body)))) {
    const auto r = xan_t15_alias_rec(al_string_downcase(al_str(body)), rc, al_fx_add(depth, int64_t{1}));
    if (al_is_null(al_at_c<0>(r)) || al_is_null(al_at_c<1>(r))) {
      return r;
    } else {
      const auto rc2 = al_at_c<2>(r);
      return std::vector<AlVal>{
        true,
        al_at_c<1>(r),
        xan_t15_rctx(
          al_put(al_at_c<0>(rc2), k, al_at_c<1>(r)),
          al_at_c<1>(rc2),
          al_at_c<2>(rc2),
          al_at_c<3>(rc2),
          al_at_c<4>(rc2),
          al_at_c<5>(rc2)
        ),
      };
    }
  } else {
    return std::vector<AlVal>{true, nullptr, rc};
  }
}

/// Generic record aliases `(type (Box a) (record ...))` are outside the modelled subset.
// local
[[nodiscard]] AlVal xan_t15_generic_rec_alias(auto forms) {
  if (al_is_null(forms)) {
    return nullptr;
  } else if (al_is_pair(al_head(forms)) &&
    al_eq(al_head(al_head(forms)), al_sym("type")) &&
    al_is_pair(al_tail(al_head(forms))) &&
    al_is_pair(al_head(al_tail(al_head(forms)))) &&
    xan_t15_find_rec_form(al_tail(al_tail(al_head(forms))))) {
    return al_head(al_head(al_tail(al_head(forms))));
  } else {
    return xan_t15_generic_rec_alias(al_tail(forms));
  }
}

/// Rewrite every record type form of a program into its struct name (quoted data untouched). Returns
/// `(vec ok form-or-err rc)`.
[[nodiscard]] AlVal xan_t15_rw_types(auto e, auto rc) {
  if (xan_t15_rec_form_p(e)) {
    const auto r = xan_t15_canon_rec(e, rc, int64_t{0});
    if (al_is_null(al_at_c<0>(r))) {
      return r;
    } else {
      return std::vector<AlVal>{true, al_sym(al_at_c<1>(r)), al_at_c<2>(r)};
    }
  } else if (!al_is_pair(e)) {
    return std::vector<AlVal>{true, e, rc};
  } else if (al_eq(al_head(e), al_sym("quote"))) {
    return std::vector<AlVal>{true, e, rc};
  } else {
    const auto a = xan_t15_rw_types(al_head(e), rc);
    if (al_is_null(al_at_c<0>(a))) {
      return a;
    } else {
      const auto d = xan_t15_rw_types(al_tail(e), al_at_c<2>(a));
      if (al_is_null(al_at_c<0>(d))) {
        return d;
      } else {
        return std::vector<AlVal>{true, al_cons(al_at_c<1>(a), al_at_c<1>(d)), al_at_c<2>(d)};
      }
    }
  }
}

/// Struct declaration of one record shape: a value field per key and a presence flag per optional key.
// local
[[nodiscard]] AlVal xan_t15_struct_decl(auto ri) {
  return al_cons(al_sym("struct"), al_cons(al_sym(al_at_c<0>(ri)), xan_t18_rec_open_struct_fields(ri, xan_t15_struct_fields(al_at_c<2>(ri), nullptr))));
}

/// Field list of xan-t15-struct-decl.
// local
[[nodiscard]] AlVal xan_t15_struct_fields(auto fs, auto acc) {
  if (al_is_null(fs)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(fs);
    const auto ty = al_if((al_truthy(al_at_c<1>(f)) || al_truthy(al_at_c<4>(f))), [&]() { return al_at_c<2>(f); }, [&]() { return al_list(al_sym("?"), al_at_c<2>(f)); });
    const auto a1 = al_cons(al_list(al_sym(xan_t15_kfield(al_at_c<3>(f))), ty), acc);
    return xan_t15_struct_fields(
      al_tail(fs),
      al_if(al_truthy(al_at_c<1>(f)), [&]() { return a1; }, [&]() { return al_cons(al_list(al_sym(xan_t15_hfield(al_at_c<3>(f))), al_sym("bool")), a1); })
    );
  }
}

/// Struct declarations of every registered shape, dependencies (nested shapes) first.
// local
[[nodiscard]] AlVal xan_t15_struct_decls(auto rc) {
  return xan_t15_struct_decls_loop(al_map_keys(al_at_c<1>(rc)), rc, AlMap{}, nullptr);
}

/// Depth-first emission of shapes so a nested shape is declared before its container.
// local
[[nodiscard]] AlVal xan_t15_struct_decls_loop(auto ks, auto rc, auto done, auto acc) {
  if (al_is_null(ks)) {
    return al_reverse(acc);
  } else {
    const auto r = xan_t15_emit_shape(al_head(ks), rc, done, acc);
    return xan_t15_struct_decls_loop(al_tail(ks), rc, al_head(r), al_tail(r));
  }
}

/// Emit one shape after the shapes its fields name.
// local
[[nodiscard]] AlVal xan_t15_emit_shape(std::string nm, auto rc, auto done, auto acc) {
  if (al_has(done, nm)) {
    return al_cons(done, acc);
  } else {
    const auto ri = al_get(al_at_c<1>(rc), nm);
    const auto r = xan_t15_emit_deps(al_at_c<2>(ri), rc, al_put(done, nm, true), acc);
    return al_cons(al_head(r), al_cons(xan_t15_struct_decl(ri), al_tail(r)));
  }
}

/// Emit the shapes named by a field list.
// local
[[nodiscard]] AlVal xan_t15_emit_deps(auto fs, auto rc, auto done, auto acc) {
  if (al_is_null(fs)) {
    return al_cons(done, acc);
  } else {
    const auto ty = al_at_c<2>(al_head(fs));
    if (al_is_sym(ty) && (!al_is_null(ty)) && al_has(al_at_c<1>(rc), al_str(ty))) {
      const auto r = xan_t15_emit_shape(al_str(ty), rc, done, acc);
      return xan_t15_emit_deps(al_tail(fs), rc, al_head(r), al_tail(r));
    } else {
      return xan_t15_emit_deps(al_tail(fs), rc, done, acc);
    }
  }
}

/// Struct name a (rewritten) type denotes when it is exactly a record, following record aliases.
[[nodiscard]] AlVal xan_t15_ty_rec(auto ty, auto rc) {
  if (!(al_is_sym(ty) && (!al_is_null(ty)))) {
    return nullptr;
  } else if (al_has(al_at_c<1>(rc), al_str(ty))) {
    return al_str(ty);
  } else if (al_has(al_at_c<0>(rc), al_string_downcase(al_str(ty)))) {
    return al_get(al_at_c<0>(rc), al_string_downcase(al_str(ty)));
  } else {
    return nullptr;
  }
}

/// Walker environment: #(vars rc sigs) where `vars` maps a bound name to its record kind (`'none` when bound but
/// not a record, `'clo` when bound to a closure result) and `sigs` maps a def or constructor name to
/// `(param-types ret-type)`.
// local
[[nodiscard]] AlVal xan_t15_wenv(auto vars, auto rc, auto sigs) {
  return std::vector<AlVal>{vars, rc, sigs};
}

/// Look up a field of a record by key.
// local
[[nodiscard]] AlVal xan_t15_field_of(auto ri, std::string k) {
  return xan_t15_field_of_loop(al_at_c<2>(ri), k);
}

/// Loop of xan-t15-field-of.
// local
[[nodiscard]] AlVal xan_t15_field_of_loop(auto fs, std::string k) {
  if (al_is_null(fs)) {
    return nullptr;
  } else if (al_equal(al_at_c<0>(al_head(fs)), k)) {
    return al_head(fs);
  } else {
    return xan_t15_field_of_loop(al_tail(fs), k);
  }
}

/// Literal record key `(quote :k)`, case-folded, or nil.
// local
[[nodiscard]] AlVal xan_t15_lit_key(auto k) {
  if (al_is_pair(k) &&
    al_eq(al_head(k), al_sym("quote")) &&
    al_is_pair(al_tail(k)) &&
    al_is_null(al_tail(al_tail(k))) &&
    xan_t15_kw_p(al_head(al_tail(k)))) {
    return al_string_downcase(al_str(al_head(al_tail(k))));
  } else {
    return nullptr;
  }
}

/// Walk result constructors: success `(vec t expr kind)` or failure `(vec nil msg nil)`.
// local
[[nodiscard]] AlVal xan_t15_ok(auto e, auto k) {
  return std::vector<AlVal>{true, e, k};
}

/// Failure result of the record walker.
// local
[[nodiscard]] AlVal xan_t15_bad(std::string msg) {
  return std::vector<AlVal>{nullptr, msg, nullptr};
}

/// Rewrite a list of argument forms, each with no record context, returning `(vec ok exprs kinds)`.
// local
[[nodiscard]] AlVal xan_t15_rw_args(auto xs, auto wenv, auto acc, auto kacc) {
  if (!al_is_pair(xs)) {
    return std::vector<AlVal>{true, al_reverse(acc), al_reverse(kacc)};
  } else {
    const auto r = xan_t15_rw_expr(al_head(xs), wenv, nullptr);
    if (al_is_null(al_at_c<0>(r))) {
      return r;
    } else {
      return xan_t15_rw_args(
        al_tail(xs),
        wenv,
        al_cons(al_at_c<1>(r), acc),
        al_cons(al_at_c<2>(r), kacc)
      );
    }
  }
}

/// True when any kind in a list is a record (a record value escaping into an unmodelled position).
// local
[[nodiscard]] bool xan_t15_any_rec_k(auto ks) {
  if (al_is_null(ks)) {
    return false;
  } else if (al_is_str(al_head(ks))) {
    return true;
  } else {
    return xan_t15_any_rec_k(al_tail(ks));
  }
}

/// A map literal `(map ':k v ...)` with literal keyword keys.
// local
[[nodiscard]] bool xan_t15_map_lit_p(auto e) {
  return (al_is_pair(e) &&
    al_truthy(xan_proper_list_p(e)) &&
    al_eq(al_head(e), al_sym("map")) &&
    xan_t15_lit_pairs_p(al_tail(e)));
}

/// Even list whose keys are literal keywords.
// local
[[nodiscard]] bool xan_t15_lit_pairs_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs) && al_is_pair(al_tail(xs)) && (!al_is_null(xan_t15_lit_key(al_head(xs))))) {
    return xan_t15_lit_pairs_p(al_tail(al_tail(xs)));
  } else {
    return false;
  }
}

/// Rewrite an expression expected to produce record `want` (a struct name or nil): a literal map becomes a checked
/// struct construction, anything else is rewritten normally.
[[nodiscard]] AlVal xan_t15_rw_expr(auto e, auto wenv, auto want) {
  if (al_is_str(want) && xan_t15_map_lit_p(e)) {
    return xan_t15_rw_lit(e, wenv, al_narrow<std::string>(want));
  } else if (al_is_sym(e)) {
    const auto k = al_if(((!al_is_null(e)) && al_has(al_at_c<0>(wenv), e)), [&]() { return al_get(al_at_c<0>(wenv), e); }, [&]() { return nullptr; });
    return xan_t15_ok(
      e,
      al_if((al_is_str(k) || al_eq(k, al_sym("clo"))), [&]() { return k; }, [&]() { return nullptr; })
    );
  } else if (!(al_is_pair(e) && al_truthy(xan_proper_list_p(e)))) {
    return xan_t15_ok(e, nullptr);
  } else if (!al_is_sym(al_head(e))) {
    const auto r = xan_t15_rw_args(e, wenv, nullptr, nullptr);
    if (al_is_null(al_at_c<0>(r))) {
      return r;
    } else if (xan_t15_any_rec_k(al_at_c<2>(r))) {
      return xan_t15_bad("Unmodelled record operation: record value in a dynamic call");
    } else {
      return xan_t15_ok(al_at_c<1>(r), nullptr);
    }
  } else if (al_eq(al_head(e), al_sym("quote"))) {
    return xan_t15_ok(e, nullptr);
  } else {
    return xan_t15_rw_form(e, wenv, want);
  }
}

/// Dispatch a symbol-headed form: binders, control flow, record operations, known calls and everything else.
// local
[[nodiscard]] AlVal xan_t15_rw_form(auto e, auto wenv, auto want) {
  const auto hd = al_head(e);
  if (al_has(al_at_c<0>(wenv), hd)) {
    return xan_t15_rw_generic(e, wenv);
  } else if (al_truthy(al_member(hd, sexp(al_sym("let"), al_sym("let*"), al_sym("par-let"))))) {
    return xan_t15_rw_let(e, wenv, want);
  } else if (al_truthy(al_member(hd, sexp(al_sym("bind"), al_sym("mv-let"), al_sym("match"), al_sym("case"))))) {
    return xan_t15_rw_scoped(e, wenv, want);
  } else if (al_eq(hd, al_sym("lambda"))) {
    return xan_t15_rw_lambda(e, wenv);
  } else if (al_truthy(al_member(hd, sexp(al_sym("if"), al_sym("progn"), al_sym("when"), al_sym("unless"))))) {
    return xan_t15_rw_ctl(e, wenv, want);
  } else if (al_eq(hd, al_sym("cond"))) {
    return xan_t15_rw_cond(e, wenv, want);
  } else if (al_truthy(al_member(hd, sexp(al_sym("funcall"), al_sym("apply"))))) {
    const auto r = xan_t15_rw_generic(e, wenv);
    if (al_is_null(al_at_c<0>(r))) {
      return r;
    } else {
      return xan_t15_ok(al_at_c<1>(r), al_sym("clo"));
    }
  } else if (xan_t15_rec_op_name_p(hd) && (!(al_has(al_at_c<2>(wenv), al_string_downcase(al_str(hd)))))) {
    return xan_t15_rw_recop(e, wenv);
  } else if (al_has(al_at_c<2>(wenv), al_string_downcase(al_str(hd)))) {
    return xan_t15_rw_call(e, wenv);
  } else {
    return xan_t15_rw_generic(e, wenv);
  }
}

/// Every name a binding pattern introduces (quoted data excluded); keywords, `t` and `nil` bind nothing.
[[nodiscard]] AlVal xan_t15_pat_syms(auto p, auto acc) {
  if (al_is_sym(p) && (!al_is_null(p)) && (!(al_eq(p, true))) && (!xan_t15_kw_p(p))) {
    return al_cons(p, acc);
  } else if (!al_is_pair(p)) {
    return acc;
  } else if (al_eq(al_head(p), al_sym("quote"))) {
    return acc;
  } else {
    return xan_t15_pat_syms(al_tail(p), xan_t15_pat_syms(al_head(p), acc));
  }
}

/// Shadow every listed name (bound to a non-record local).
[[nodiscard]] AlVal xan_t15_env_none(auto syms, auto env) {
  if (al_is_null(syms)) {
    return env;
  } else {
    return xan_t15_env_none(al_tail(syms), al_put(env, al_head(syms), al_sym("none")));
  }
}

/// `bind` / `mv-let` / `match` / `case`: the producer or scrutinee keeps the outer scope, the names a binder or
/// pattern introduces shadow outer bindings in the bodies, and `case` datums are never rewritten.
// local
[[nodiscard]] AlVal xan_t15_rw_scoped(auto e, auto wenv, auto want) {
  if (!(al_is_pair(al_tail(e)) && al_is_pair(al_tail(al_tail(e))))) {
    return xan_t15_rw_generic(e, wenv);
  } else if (al_truthy(al_member(al_head(e), sexp(al_sym("bind"), al_sym("mv-let"))))) {
    const auto pr = xan_t15_rw_expr(al_nth(int64_t{2}, e), wenv, nullptr);
    if (al_is_null(al_at_c<0>(pr))) {
      return pr;
    } else if (xan_t15_reck_p(al_at_c<2>(pr))) {
      return xan_t15_bad("Unmodelled record operation: record value in a bind producer");
    } else {
      const auto w2 = xan_t15_wenv(
        xan_t15_env_none(xan_t15_pat_syms(al_head(al_tail(e)), nullptr), al_at_c<0>(wenv)),
        al_at_c<1>(wenv),
        al_at_c<2>(wenv)
      );
      const auto r = xan_t15_rw_tails(al_tail(al_tail(al_tail(e))), w2, want, false, nullptr, nullptr);
      if (al_is_null(al_at_c<0>(r))) {
        return r;
      } else {
        return xan_t15_ok(
          al_cons(al_head(e), al_cons(al_head(al_tail(e)), al_cons(al_at_c<1>(pr), al_at_c<1>(r)))),
          al_at_c<2>(r)
        );
      }
    }
  } else {
    const auto sr = xan_t15_rw_expr(al_head(al_tail(e)), wenv, nullptr);
    if (al_is_null(al_at_c<0>(sr))) {
      return sr;
    } else if (al_eq(al_head(e), al_sym("match")) &&
      al_is_str(al_at_c<2>(sr)) &&
      al_truthy(xan_t18a_t15_arms_p(al_tail(al_tail(e))))) {
      return xan_t18a_t15_match(e, sr, wenv, want);
    } else if (xan_t15_reck_p(al_at_c<2>(sr))) {
      return xan_t15_bad("Unmodelled record operation: record value as a match or case scrutinee");
    } else {
      const auto r = xan_t15_rw_arms(
        al_tail(al_tail(e)),
        wenv,
        want,
        al_eq(al_head(e), al_sym("match")),
        nullptr,
        nullptr
      );
      if (al_is_null(al_at_c<0>(r))) {
        return r;
      } else {
        return xan_t15_ok(
          al_cons(al_head(e), al_cons(al_at_c<1>(sr), al_at_c<1>(r))),
          xan_t15_join_kinds(al_at_c<2>(r))
        );
      }
    }
  }
}

/// Clauses of `match` (pattern names shadow) or `case` (datums kept verbatim); every body is a tail.
// local
[[nodiscard]] AlVal xan_t15_rw_arms(auto cls, auto wenv, auto want, bool pat, auto acc, auto ks) {
  if (!al_is_pair(cls)) {
    return std::vector<AlVal>{true, al_reverse(acc), ks};
  } else {
    const auto cl = al_head(cls);
    if (!(al_is_pair(cl) && al_truthy(xan_proper_list_p(cl)))) {
      return xan_t15_bad("Unmodelled record operation: malformed match or case clause");
    } else {
      const auto w2 = [&]() -> AlVal {
        if (pat) {
          return xan_t15_wenv(
            xan_t15_env_none(xan_t15_pat_syms(al_head(cl), nullptr), al_at_c<0>(wenv)),
            al_at_c<1>(wenv),
            al_at_c<2>(wenv)
          );
        } else {
          return wenv;
        }
      }();
      const auto br = xan_t15_rw_tails(al_tail(cl), w2, want, false, nullptr, nullptr);
      if (al_is_null(al_at_c<0>(br))) {
        return br;
      } else {
        return xan_t15_rw_arms(
          al_tail(cls),
          wenv,
          want,
          pat,
          al_cons(al_cons(al_head(cl), al_at_c<1>(br)), acc),
          al_cons(al_at_c<2>(br), ks)
        );
      }
    }
  }
}

/// Builtins that read or update maps: the record operations of design 4.4.
// local
[[nodiscard]] bool xan_t15_rec_op_name_p(auto hd) {
  return (!(al_is_null(al_member(hd, sexp(
    al_sym("get"),
    al_sym("map-get"),
    al_sym("get-or"),
    al_sym("map-get-or"),
    al_sym("has"),
    al_sym("map-has"),
    al_sym("put"),
    al_sym("map-put"),
    al_sym("del"),
    al_sym("map-del"),
    al_sym("len"),
    al_sym("map-len"),
    al_sym("map-merge"),
    al_sym("map-keys"),
    al_sym("map-vals")
  )))));
}

/// An ordinary form: rewrite the arguments; a record argument here would escape the model, so it fails closed.
// local
[[nodiscard]] AlVal xan_t15_rw_generic(auto e, auto wenv) {
  const auto r = xan_t15_rw_args(al_tail(e), wenv, nullptr, nullptr);
  if (al_is_null(al_at_c<0>(r))) {
    return r;
  } else if (xan_t15_any_rec_k(al_at_c<2>(r))) {
    return xan_t15_bad(al_cat("Unmodelled record operation: record value passed to ", al_str(al_head(e))));
  } else {
    return xan_t15_ok(al_cons(al_head(e), al_at_c<1>(r)), nullptr);
  }
}

/// `if` / `progn` / `when` / `unless`: tails inherit the expected record and must agree on their record kind.
// local
[[nodiscard]] AlVal xan_t15_rw_ctl(auto e, auto wenv, auto want) {
  const auto n = xan_proper_list_len(e);
  if (n < int64_t{2}) {
    return xan_t15_ok(e, nullptr);
  } else {
    const auto c = al_if(al_eq(al_head(e), al_sym("progn")), [&]() { return nullptr; }, [&]() { return xan_t15_rw_expr(al_head(al_tail(e)), wenv, nullptr); });
    if ((!al_is_null(c)) && al_is_null(al_at_c<0>(c))) {
      return c;
    } else {
      const auto head = al_if(al_eq(al_head(e), al_sym("progn")), [&]() { return al_list(al_sym("progn")); }, [&]() { return al_list(al_head(e), al_at_c<1>(c)); });
      const auto rest = al_if(al_eq(al_head(e), al_sym("progn")), [&]() { return al_tail(e); }, [&]() { return al_tail(al_tail(e)); });
      const auto r = xan_t15_rw_tails(rest, wenv, want, al_eq(al_head(e), al_sym("if")), nullptr, nullptr);
      const auto implicit_nil = al_or(
        al_member(al_head(e), sexp(al_sym("when"), al_sym("unless"))),
        [&]() -> AlVal {
          return (al_eq(al_head(e), al_sym("if")) && (n == int64_t{3}));
        }
      );
      if (al_is_null(al_at_c<0>(r))) {
        return r;
      } else {
        return xan_t15_ok(
          xan_append_fast(head, al_at_c<1>(r)),
          al_if(al_truthy(implicit_nil), [&]() { return xan_t15_join_kinds(al_list(al_at_c<2>(r), nullptr)); }, [&]() { return al_at_c<2>(r); })
        );
      }
    }
  }
}

/// Rewrite body forms: non-final forms of a sequence carry no record context; for `if` every branch is a tail.
/// Returns `(vec ok exprs kind)`; tails that disagree on their record kind yield no kind.
// local
[[nodiscard]] AlVal xan_t15_rw_tails(auto xs, auto wenv, auto want, bool all_tails, auto acc, auto ks) {
  if (!al_is_pair(xs)) {
    return std::vector<AlVal>{true, al_reverse(acc), xan_t15_join_kinds(ks)};
  } else {
    const auto tail_p = al_or(all_tails, [&]() -> AlVal { return al_is_null(al_tail(xs)); });
    const auto r0 = xan_t15_rw_expr(
      al_head(xs),
      wenv,
      al_if(al_truthy(tail_p), [&]() { return want; }, [&]() { return nullptr; })
    );
    const auto co = [&]() -> AlVal {
      if (al_truthy(tail_p) &&
        al_truthy(al_at_c<0>(r0)) &&
        al_is_str(want) &&
        al_is_str(al_at_c<2>(r0)) &&
        (!(al_equal(al_at_c<2>(r0), want)))) {
        return xan_t18_rec_coerce_open(al_at_c<1>(r0), al_at_c<2>(r0), want, al_at_c<1>(wenv));
      } else {
        return nullptr;
      }
    }();
    const auto r = al_if(al_is_null(co), [&]() { return r0; }, [&]() { return co; });
    if (al_is_null(al_at_c<0>(r))) {
      return r;
    } else if ((!al_truthy(tail_p)) && al_is_str(al_at_c<2>(r))) {
      return xan_t15_bad("Unmodelled record operation: discarded record value");
    } else {
      return xan_t15_rw_tails(
        al_tail(xs),
        wenv,
        want,
        all_tails,
        al_cons(al_at_c<1>(r), acc),
        al_if(al_truthy(tail_p), [&]() { return al_cons(al_at_c<2>(r), ks); }, [&]() { return ks; })
      );
    }
  }
}

/// One record kind when every tail agrees on it, else nil (the caller then treats the value as unmodelled).
// local
[[nodiscard]] AlVal xan_t15_join_kinds(auto ks) {
  if (al_is_null(ks)) {
    return nullptr;
  } else if (!al_is_str(al_head(ks))) {
    if (xan_t15_any_rec_k(ks)) {
      return al_sym("mixed");
    } else {
      return nullptr;
    }
  } else if (al_is_null(al_tail(ks))) {
    return al_head(ks);
  } else if (al_equal(al_head(ks), xan_t15_join_kinds(al_tail(ks)))) {
    return al_head(ks);
  } else {
    return al_sym("mixed");
  }
}

/// `cond` clauses: tests carry no record context, bodies are tails.
// local
[[nodiscard]] AlVal xan_t15_rw_cond(auto e, auto wenv, auto want) {
  const auto r = xan_t15_rw_clauses(al_tail(e), wenv, want, nullptr, nullptr);
  if (al_is_null(al_at_c<0>(r))) {
    return r;
  } else {
    return xan_t15_ok(al_cons(al_sym("cond"), al_at_c<1>(r)), xan_t15_join_kinds(al_at_c<2>(r)));
  }
}

/// Loop of xan-t15-rw-cond.
// local
[[nodiscard]] AlVal xan_t15_rw_clauses(auto cls, auto wenv, auto want, auto acc, auto ks) {
  if (!al_is_pair(cls)) {
    return std::vector<AlVal>{true, al_reverse(acc), ks};
  } else {
    const auto cl = al_head(cls);
    if (!(al_is_pair(cl) && al_truthy(xan_proper_list_p(cl)))) {
      return xan_t15_rw_clauses(al_tail(cls), wenv, want, al_cons(cl, acc), ks);
    } else {
      const auto tr = al_if((al_eq(al_head(cl), true) || xan_t15_is(al_head(cl), "else")), [&]() { return xan_t15_ok(al_head(cl), nullptr); }, [&]() { return xan_t15_rw_expr(al_head(cl), wenv, nullptr); });
      if (al_is_null(al_at_c<0>(tr))) {
        return tr;
      } else {
        const auto br = xan_t15_rw_tails(al_tail(cl), wenv, want, false, nullptr, nullptr);
        if (al_is_null(al_at_c<0>(br))) {
          return br;
        } else {
          return xan_t15_rw_clauses(
            al_tail(cls),
            wenv,
            want,
            al_cons(al_cons(al_at_c<1>(tr), al_at_c<1>(br)), acc),
            al_cons(al_at_c<2>(br), ks)
          );
        }
      }
    }
  }
}

/// True for a kind that carries a record (a struct name, or tails disagreeing on one).
// local
[[nodiscard]] bool xan_t15_reck_p(auto k) {
  return (al_is_str(k) || al_eq(k, al_sym("mixed")));
}

/// Bind one let binder (`x` or `(x T)`) given its rewritten initializer's kind, enforcing the no-cast rule.
// local
[[nodiscard]] AlVal xan_t15_bind_one(auto b, auto wenv, auto init_r) {
  const auto typed = al_is_pair(al_head(b));
  const auto nm = al_if(al_truthy(typed), [&]() { return al_head(al_head(b)); }, [&]() { return al_head(b); });
  const auto want = al_if(al_truthy(typed), [&]() { return xan_t15_ty_rec(al_head(al_tail(al_head(b))), al_at_c<1>(wenv)); }, [&]() { return nullptr; });
  const auto co = [&]() -> AlVal {
    if (al_is_str(want) &&
      al_is_str(al_at_c<2>(init_r)) &&
      (!(al_equal(want, al_at_c<2>(init_r))))) {
      return xan_t18_rec_coerce_open(al_at_c<1>(init_r), al_at_c<2>(init_r), want, al_at_c<1>(wenv));
    } else {
      return nullptr;
    }
  }();
  const auto ir = al_if(al_is_null(co), [&]() { return init_r; }, [&]() { return co; });
  const auto k = al_at_c<2>(ir);
  if (al_is_null(al_at_c<0>(ir))) {
    return ir;
  } else if (al_eq(k, al_sym("mixed"))) {
    return xan_t15_bad("Unmodelled record operation: record value with an ambiguous shape");
  } else if (al_is_str(want) && (!(al_equal(want, k)))) {
    return xan_t15_bad(al_cat("Type error: cannot cast an untyped value into (record ...) at a let binder; pass it", " through a typed function parameter"));
  } else if (al_truthy(typed) && al_is_str(k) && (!(al_equal(want, k)))) {
    return xan_t15_bad(al_cat("Unmodelled record operation: record bound to ", al_str(nm), " at another type"));
  } else {
    return xan_t15_ok(
      al_list(al_head(b), al_at_c<1>(ir)),
      [&]() -> AlVal {
        if (al_is_str(k)) {
          return k;
        } else if (al_eq(k, al_sym("clo"))) {
          return al_sym("clo");
        } else {
          return al_sym("none");
        }
      }()
    );
  }
}

/// Rewrite let/let* bindings: `seq` threads the environment through the initializers (let*), otherwise every
/// initializer sees the outer environment. Returns `(vec ok binds vars)`.
// local
[[nodiscard]] AlVal xan_t15_rw_binds(auto bs, auto wenv, bool seq, auto vars, auto acc) {
  if (!al_is_pair(bs)) {
    return std::vector<AlVal>{true, al_reverse(acc), vars};
  } else {
    const auto b = al_head(bs);
    if (!(al_is_pair(b) && al_is_pair(al_tail(b)) && al_is_null(al_tail(al_tail(b))))) {
      return xan_t15_rw_binds(al_tail(bs), wenv, seq, vars, al_cons(b, acc));
    } else {
      const auto ienv = al_if(seq, [&]() { return xan_t15_wenv(vars, al_at_c<1>(wenv), al_at_c<2>(wenv)); }, [&]() { return wenv; });
      const auto want = al_if(al_is_pair(al_head(b)), [&]() { return xan_t15_ty_rec(al_head(al_tail(al_head(b))), al_at_c<1>(wenv)); }, [&]() { return nullptr; });
      const auto ir = xan_t15_rw_expr(al_head(al_tail(b)), ienv, want);
      if (al_is_null(al_at_c<0>(ir))) {
        return ir;
      } else {
        const auto br = xan_t15_bind_one(b, wenv, ir);
        if (al_is_null(al_at_c<0>(br))) {
          return br;
        } else {
          const auto nm = al_if(al_is_pair(al_head(b)), [&]() { return al_head(al_head(b)); }, [&]() { return al_head(b); });
          return xan_t15_rw_binds(
            al_tail(bs),
            wenv,
            seq,
            al_if(al_is_sym(nm), [&]() { return al_put(vars, nm, al_at_c<2>(br)); }, [&]() { return vars; }),
            al_cons(al_at_c<1>(br), acc)
          );
        }
      }
    }
  }
}

/// `let` / `let*`: bind, then rewrite the body with the record expectation on its tail.
// local
[[nodiscard]] AlVal xan_t15_rw_let(auto e, auto wenv, auto want) {
  if (!(al_is_pair(al_tail(e)) && al_truthy(xan_proper_list_p(al_head(al_tail(e)))))) {
    return xan_t15_rw_generic(e, wenv);
  } else {
    const auto br = xan_t15_rw_binds(
      al_head(al_tail(e)),
      wenv,
      al_eq(al_head(e), al_sym("let*")),
      al_at_c<0>(wenv),
      nullptr
    );
    if (al_is_null(al_at_c<0>(br))) {
      return br;
    } else {
      const auto r = xan_t15_rw_tails(
        al_tail(al_tail(e)),
        xan_t15_wenv(al_at_c<2>(br), al_at_c<1>(wenv), al_at_c<2>(wenv)),
        want,
        false,
        nullptr,
        nullptr
      );
      if (al_is_null(al_at_c<0>(r))) {
        return r;
      } else {
        return xan_t15_ok(al_cons(al_head(e), al_cons(al_at_c<1>(br), al_at_c<1>(r))), al_at_c<2>(r));
      }
    }
  }
}

/// Bind a parameter list: a parameter of record type carries its record kind (guarded at the boundary), every other
/// parameter shadows outer bindings of its name.
// local
[[nodiscard]] AlVal xan_t15_bind_params(auto ps, auto rc, auto vars) {
  if (!al_is_pair(ps)) {
    return vars;
  } else if (al_is_sym(al_head(ps))) {
    return xan_t15_bind_params(
      al_tail(ps),
      rc,
      al_if(al_is_null(al_head(ps)), [&]() { return vars; }, [&]() { return al_put(vars, al_head(ps), al_sym("none")); })
    );
  } else if (al_is_pair(al_head(ps)) &&
    al_is_sym(al_head(al_head(ps))) &&
    al_is_pair(al_tail(al_head(ps)))) {
    const auto k = xan_t15_ty_rec(al_head(al_tail(al_head(ps))), rc);
    return xan_t15_bind_params(
      al_tail(ps),
      rc,
      al_put(vars, al_head(al_head(ps)), al_if(al_is_str(k), [&]() { return k; }, [&]() { return al_sym("none"); }))
    );
  } else {
    return xan_t15_bind_params(al_tail(ps), rc, vars);
  }
}

/// `lambda`: parameters bind, an annotated record return is the body's expectation; the closure itself is no record.
// local
[[nodiscard]] AlVal xan_t15_rw_lambda(auto e, auto wenv) {
  if (!(al_is_pair(al_tail(e)) && al_truthy(xan_proper_list_p(al_head(al_tail(e)))))) {
    return xan_t15_rw_generic(e, wenv);
  } else {
    const auto has_ret = al_and(
      al_is_pair(al_tail(al_tail(e))),
      [&]() -> AlVal {
        return al_and(
          xan_arrow_sym_p(al_nth(int64_t{2}, e)),
          [&]() -> AlVal {
            return al_is_pair(al_tail(al_tail(al_tail(e))));
          }
        );
      }
    );
    const auto want = al_if(al_truthy(has_ret), [&]() { return xan_t15_ty_rec(al_nth(int64_t{3}, e), al_at_c<1>(wenv)); }, [&]() { return nullptr; });
    const auto head = [&]() -> AlVal {
      if (al_truthy(has_ret)) {
        return al_list(
          al_sym("lambda"),
          al_head(al_tail(e)),
          al_nth(int64_t{2}, e),
          al_nth(int64_t{3}, e)
        );
      } else {
        return al_list(al_sym("lambda"), al_head(al_tail(e)));
      }
    }();
    const auto body = al_if(al_truthy(has_ret), [&]() { return al_tail(al_tail(al_tail(al_tail(e)))); }, [&]() { return al_tail(al_tail(e)); });
    const auto r = xan_t15_rw_tails(
      body,
      xan_t15_wenv(
        xan_t15_bind_params(al_head(al_tail(e)), al_at_c<1>(wenv), al_at_c<0>(wenv)),
        al_at_c<1>(wenv),
        al_at_c<2>(wenv)
      ),
      want,
      false,
      nullptr,
      nullptr
    );
    if (al_is_null(al_at_c<0>(r))) {
      return r;
    } else {
      return xan_t15_ok(xan_append_fast(head, al_at_c<1>(r)), nullptr);
    }
  }
}

/// A call to a known def, constructor, accessor or updater: each argument meets its parameter's record type, a
/// record never flows into a non-record parameter, and the result carries the declared return's record kind.
// local
[[nodiscard]] AlVal xan_t15_rw_call(auto e, auto wenv) {
  const auto sig = al_get(al_at_c<2>(wenv), al_string_downcase(al_str(al_head(e))));
  const auto pts = al_head(sig);
  if ((!(xan_proper_list_len(pts) == xan_proper_list_len(al_tail(e)))) ||
    (!(al_is_null(al_member(al_sym("&rest"), pts))))) {
    return xan_t15_rw_generic(e, wenv);
  } else {
    const auto r = xan_t15_rw_call_args(al_tail(e), pts, wenv, al_head(e), int64_t{1}, nullptr);
    if (al_is_null(al_at_c<0>(r))) {
      return r;
    } else {
      return xan_t15_ok(
        al_cons(al_head(e), al_at_c<1>(r)),
        xan_t15_ty_rec(al_head(al_tail(sig)), al_at_c<1>(wenv))
      );
    }
  }
}

/// Loop of xan-t15-rw-call over arguments and parameter types.
// local
[[nodiscard]] AlVal xan_t15_rw_call_args(auto as, auto pts, auto wenv, auto f, int64_t i, auto acc) {
  if (!al_is_pair(as)) {
    return std::vector<AlVal>{true, al_reverse(acc), nullptr};
  } else {
    const auto want = xan_t15_ty_rec(al_head(pts), al_at_c<1>(wenv));
    const auto r0 = xan_t15_rw_expr(al_head(as), wenv, want);
    const auto co = [&]() -> AlVal {
      if (al_truthy(al_at_c<0>(r0)) &&
        al_is_str(want) &&
        al_is_str(al_at_c<2>(r0)) &&
        (!(al_equal(al_at_c<2>(r0), want)))) {
        return xan_t18_rec_coerce_open(al_at_c<1>(r0), al_at_c<2>(r0), want, al_at_c<1>(wenv));
      } else {
        return nullptr;
      }
    }();
    const auto r = al_if(al_is_null(co), [&]() { return r0; }, [&]() { return co; });
    const auto k = al_at_c<2>(r);
    if (al_is_null(al_at_c<0>(r))) {
      return r;
    } else if (xan_t15_reck_p(k) && (!(al_equal(k, want)))) {
      return xan_t15_bad(al_cat("Unmodelled record operation: record value passed as argument ", al_str(i), " of ", al_str(f), (al_is_str(want) ? " at another record shape" : "")));
    } else if (al_is_str(want) && al_eq(k, al_sym("clo"))) {
      return xan_t15_bad(al_cat("Unmodelled record operation: record obtained from a closure result (argument ", al_str(i), " of ", al_str(f), ")"));
    } else {
      return xan_t15_rw_call_args(
        al_tail(as),
        al_tail(pts),
        wenv,
        f,
        al_fx_add(i, int64_t{1}),
        al_cons(al_at_c<1>(r), acc)
      );
    }
  }
}

/// Check a literal record construction against its declared shape and build it in source evaluation order.
// local
[[nodiscard]] AlVal xan_t15_rw_lit(auto e, auto wenv, std::string want) {
  const auto ri = al_get(al_at_c<1>(al_at_c<1>(wenv)), want);
  return xan_t15_lit_loop(al_tail(e), ri, wenv, int64_t{0}, nullptr, nullptr, {});
}

/// Bind every literal value to a temporary in source order, then construct the struct from the bound fields.
// local
[[nodiscard]] AlVal xan_t15_lit_loop(auto xs, auto ri, auto wenv, int64_t i, auto binds, auto got, std::unordered_map<std::string, bool> seen) {
  if (al_is_null(xs)) {
    return xan_t15_lit_finish(ri, al_reverse(binds), got);
  } else {
    const auto k = xan_t15_lit_key(al_head(xs));
    const auto f = xan_t15_field_of(ri, k);
    if (al_has(seen, k)) {
      return xan_t15_bad(al_cat("Type error: duplicate record key ", k));
    } else if (al_is_null(f) && al_truthy(al_at_c<1>(ri))) {
      return xan_t15_bad(al_cat("Type error: closed record does not accept key ", k));
    } else if (al_is_null(f)) {
      const auto r = xan_t15_rw_expr(al_head(al_tail(xs)), wenv, nullptr);
      const auto tmp = al_sym(al_cat("__xan_m", al_str(i)));
      if (al_is_null(al_at_c<0>(r))) {
        return r;
      } else if (xan_t15_reck_p(al_at_c<2>(r))) {
        return xan_t15_bad(al_cat("Unmodelled record operation: record value in extra key ", k));
      } else {
        return xan_t15_lit_loop(
          al_tail(al_tail(xs)),
          ri,
          wenv,
          al_fx_add(i, int64_t{1}),
          al_cons(al_list(tmp, al_at_c<1>(r)), binds),
          got,
          al_put(seen, k, true)
        );
      }
    } else {
      const auto want = xan_t15_ty_rec(al_at_c<2>(f), al_at_c<1>(wenv));
      const auto r = xan_t15_rw_expr(al_head(al_tail(xs)), wenv, want);
      const auto tmp = al_sym(al_cat("__xan_m", al_str(i)));
      if (al_is_null(al_at_c<0>(r))) {
        return r;
      } else if (xan_t15_reck_p(al_at_c<2>(r)) && (!(al_equal(al_at_c<2>(r), want)))) {
        return xan_t15_bad(al_cat("Unmodelled record operation: record value in field ", k));
      } else {
        return xan_t15_lit_loop(
          al_tail(al_tail(xs)),
          ri,
          wenv,
          al_fx_add(i, int64_t{1}),
          al_cons(al_list(
            tmp,
            al_if(al_truthy(al_at_c<1>(f)), [&]() { return al_at_c<1>(r); }, [&]() { return xan_t15_opt_val(f, al_at_c<1>(r)); })
          ), binds),
          al_put(al_if(al_is_null(got), [&]() { return AlMap{}; }, [&]() { return got; }), k, tmp),
          al_put(seen, k, true)
        );
      }
    }
  }
}

/// Constructor call over the bound temporaries; a missing required key is the design's checked-literal error.
// local
[[nodiscard]] AlVal xan_t15_lit_finish(auto ri, auto binds, auto got) {
  const auto args = xan_t15_lit_args(
    al_at_c<2>(ri),
    al_if(al_is_null(got), [&]() { return AlMap{}; }, [&]() { return got; }),
    nullptr
  );
  if (al_is_str(args)) {
    return xan_t15_bad(al_cat("Type error: record is missing required key ", args));
  } else {
    return xan_t15_ok(
      al_list(
        al_sym("let*"),
        binds,
        al_cons(al_sym(al_cat("make-", al_string_downcase(al_at_c<0>(ri)))), xan_t18_rec_open_lit_args(ri, args))
      ),
      al_at_c<0>(ri)
    );
  }
}

/// Constructor arguments in struct field order: a required key's temporary, an optional key's temporary and `t`
/// when present or `nil nil` when absent; the first missing required key is returned as a string instead.
// local
[[nodiscard]] AlVal xan_t15_lit_args(auto fs, auto got, auto acc) {
  if (al_is_null(fs)) {
    return al_reverse(acc);
  } else if (al_has(got, al_at_c<0>(al_head(fs)))) {
    const auto v = al_get(got, al_at_c<0>(al_head(fs)));
    return xan_t15_lit_args(
      al_tail(fs),
      got,
      al_if(al_truthy(al_at_c<1>(al_head(fs))), [&]() { return al_cons(v, acc); }, [&]() { return al_cons(true, al_cons(v, acc)); })
    );
  } else if (al_truthy(al_at_c<1>(al_head(fs)))) {
    return al_at_c<0>(al_head(fs));
  } else {
    return xan_t15_lit_args(al_tail(fs), got, al_cons(nullptr, al_cons(nullptr, acc)));
  }
}

/// Rewrite a record operation whose receiver is a validated record; any other receiver keeps the plain map
/// operation (which the kernel does not model, so it still fails closed downstream).
// local
[[nodiscard]] AlVal xan_t15_rw_recop(auto e, auto wenv) {
  const auto r0 = al_if(al_is_pair(al_tail(e)), [&]() { return xan_t15_rw_expr(al_head(al_tail(e)), wenv, nullptr); }, [&]() { return xan_t15_ok(nullptr, nullptr); });
  if (al_is_null(al_at_c<0>(r0))) {
    return r0;
  } else if (al_eq(al_at_c<2>(r0), al_sym("clo"))) {
    return xan_t15_bad(al_cat("Unmodelled record operation: record obtained from a closure result in ", al_str(al_head(e))));
  } else if (al_eq(al_at_c<2>(r0), al_sym("mixed"))) {
    return xan_t15_bad("Unmodelled record operation: record value with an ambiguous shape");
  } else if (!al_is_str(al_at_c<2>(r0))) {
    return xan_t15_rw_generic(e, wenv);
  } else {
    return xan_t15_recop_on(
      al_head(e),
      al_at_c<1>(r0),
      al_get(al_at_c<1>(al_at_c<1>(wenv)), al_at_c<2>(r0)),
      al_tail(al_tail(e)),
      wenv
    );
  }
}

/// Dispatch one record operation by its (case-folded) builtin name.
// local
[[nodiscard]] AlVal xan_t15_recop_on(auto op, auto rx, auto ri, auto rest, auto wenv) {
  const auto s = al_string_downcase(al_str(op));
  if (al_truthy(al_member(op, sexp(al_sym("map-merge"))))) {
    return xan_t15_op_merge(rx, ri, rest, wenv);
  } else if (al_truthy(al_member(op, sexp(al_sym("len"), al_sym("map-len"))))) {
    return xan_t15_op_len(rx, ri, rest);
  } else if (al_truthy(al_member(op, sexp(al_sym("map-keys"), al_sym("map-vals"))))) {
    return xan_t15_bad(al_cat("Unmodelled record operation: ", s, " of a record"));
  } else if (!(al_is_pair(rest) && (!al_is_null(xan_t15_lit_key(al_head(rest)))))) {
    return xan_t15_bad(al_cat("Unmodelled record operation: dynamic key in ", s));
  } else {
    const auto k = xan_t15_lit_key(al_head(rest));
    const auto f = xan_t15_field_of(ri, k);
    if (al_is_null(f) &&
      (!al_truthy(al_at_c<1>(ri))) &&
      (!(al_truthy(al_member(op, sexp(al_sym("put"), al_sym("map-put"))))))) {
      return xan_t15_bad(al_cat("Unmodelled record operation: undeclared key ", k, " of an open record in ", s));
    } else if (al_truthy(al_member(op, sexp(al_sym("get"), al_sym("map-get"))))) {
      return xan_t15_op_get(rx, ri, f, k, al_tail(rest));
    } else if (al_truthy(al_member(op, sexp(al_sym("get-or"), al_sym("map-get-or"))))) {
      return xan_t15_op_get_or(rx, ri, f, k, al_tail(rest), wenv);
    } else if (al_truthy(al_member(op, sexp(al_sym("has"), al_sym("map-has"))))) {
      return xan_t15_op_has(rx, ri, f, al_tail(rest));
    } else if (al_truthy(al_member(op, sexp(al_sym("put"), al_sym("map-put"))))) {
      return xan_t15_op_put(rx, ri, f, k, al_tail(rest), wenv);
    } else {
      return xan_t15_op_del(rx, ri, f, k, al_tail(rest));
    }
  }
}

/// The declared keys of a record, for the unknown-key diagnostic.
// local
[[nodiscard]] std::string xan_t15_keys_text(auto fs, std::string acc) {
  if (al_is_null(fs)) {
    return acc;
  } else {
    return xan_t15_keys_text(
      al_tail(fs),
      (al_equal(acc, "") ? al_str(al_at_c<0>(al_head(fs))) : al_str(al_cat(acc, ", ", al_at_c<0>(al_head(fs)))))
    );
  }
}

/// Unknown-key diagnostic of design 4.8.
// local
[[nodiscard]] AlVal xan_t15_no_key(auto ri, std::string k) {
  return xan_t15_bad(al_cat("Type error: record has no key ", k, " (declared keys: ", xan_t15_keys_text(al_at_c<2>(ri), ""), ")"));
}

/// Struct name of a canonicalized field type that is itself a record, else nil.
// local
[[nodiscard]] AlVal xan_t15_sname_of(auto ty) {
  if (al_is_sym(ty) &&
    (!al_is_null(ty)) &&
    al_string_eq_at(al_str(ty), int64_t{0}, xan_t15_rec_pfx())) {
    return al_str(ty);
  } else {
    return nullptr;
  }
}

/// Value accessor of a field.
// local
[[nodiscard]] AlVal xan_t15_kacc(auto ri, auto f) {
  return xan_t15_rec_op(al_at_c<0>(ri), xan_t15_kfield(al_at_c<3>(f)));
}

/// Presence accessor of an optional field.
// local
[[nodiscard]] AlVal xan_t15_hacc(auto ri, auto f) {
  return xan_t15_rec_op(al_at_c<0>(ri), xan_t15_hfield(al_at_c<3>(f)));
}

/// `(get r 'k)`: the field (nil when absent, which the struct holds for an absent optional key). A required nested
/// record field stays a validated record.
// local
[[nodiscard]] AlVal xan_t15_op_get(auto rx, auto ri, auto f, std::string k, auto more) {
  if (!al_is_null(more)) {
    return xan_t15_bad("Unmodelled record operation: get with extra arguments");
  } else if (al_is_null(f)) {
    return xan_t15_no_key(ri, k);
  } else {
    return xan_t15_ok(
      al_list(xan_t15_kacc(ri, f), rx),
      al_if(al_truthy(al_at_c<1>(f)), [&]() { return xan_t15_sname_of(al_at_c<2>(f)); }, [&]() { return nullptr; })
    );
  }
}

/// `(get-or r 'k d)`: every argument is evaluated once, left to right; presence decides the result.
// local
[[nodiscard]] AlVal xan_t15_op_get_or(auto rx, auto ri, auto f, std::string k, auto more, auto wenv) {
  if (!(al_is_pair(more) && al_is_null(al_tail(more)))) {
    return xan_t15_bad("Unmodelled record operation: get-or needs exactly one default");
  } else {
    const auto dr = xan_t15_rw_expr(al_head(more), wenv, nullptr);
    if (al_is_null(al_at_c<0>(dr))) {
      return dr;
    } else if (xan_t15_reck_p(al_at_c<2>(dr))) {
      return xan_t15_bad("Unmodelled record operation: record value as a get-or default");
    } else if (al_is_null(f)) {
      return xan_t15_no_key(ri, k);
    } else if (al_truthy(al_at_c<1>(f))) {
      return xan_t15_ok(
        al_list(
          al_sym("let"),
          al_list(al_list(al_sym("__xan_r"), rx), al_list(al_sym("__xan_d"), al_at_c<1>(dr))),
          al_list(xan_t15_kacc(ri, f), al_sym("__xan_r"))
        ),
        xan_t15_sname_of(al_at_c<2>(f))
      );
    } else if (xan_t15_nonnil_ty_p(al_at_c<2>(f))) {
      return xan_t15_ok(
        al_list(
          al_sym("let"),
          al_list(al_list(al_sym("__xan_r"), rx), al_list(al_sym("__xan_d"), al_at_c<1>(dr))),
          al_list(
            al_sym("let"),
            al_list(al_list(al_sym("__xan_v"), al_list(xan_t15_kacc(ri, f), al_sym("__xan_r")))),
            al_list(
              al_sym("if"),
              al_list(al_sym("null"), al_sym("__xan_v")),
              al_sym("__xan_d"),
              al_sym("__xan_v")
            )
          )
        ),
        nullptr
      );
    } else {
      return xan_t15_ok(
        al_list(
          al_sym("let"),
          al_list(al_list(al_sym("__xan_r"), rx), al_list(al_sym("__xan_d"), al_at_c<1>(dr))),
          al_list(
            al_sym("if"),
            al_list(xan_t15_hacc(ri, f), al_sym("__xan_r")),
            al_list(xan_t15_kacc(ri, f), al_sym("__xan_r")),
            al_sym("__xan_d")
          )
        ),
        nullptr
      );
    }
  }
}

/// Field types whose values are never nil (`false`, `'()` and nullable types all are, or may be, nil).
// local
[[nodiscard]] bool xan_t15_nonnil_ty_p(auto ty) {
  return (al_is_sym(ty) &&
    (!al_is_null(ty)) &&
    (!(al_is_null(al_member(al_string_downcase(al_str(ty)), sexp(
      "i64",
      "fixnum",
      "int",
      "integer",
      "num",
      "number",
      "f64",
      "str",
      "string",
      "sym",
      "symbol"
    ))))));
}

/// `(has r 'k)`: a required key is always present, an optional key reads its flag, an undeclared key of a closed
/// record is never present.
// local
[[nodiscard]] AlVal xan_t15_op_has(auto rx, auto ri, auto f, auto more) {
  if (!al_is_null(more)) {
    return xan_t15_bad("Unmodelled record operation: has with extra arguments");
  } else if (al_is_null(f)) {
    return xan_t15_ok(al_list(al_sym("progn"), rx, nullptr), nullptr);
  } else if (al_truthy(al_at_c<1>(f))) {
    return xan_t15_ok(al_list(al_sym("progn"), rx, true), nullptr);
  } else {
    return xan_t15_ok(
      al_list(al_sym("if"), al_list(xan_t15_hacc(ri, f), rx), true, nullptr),
      nullptr
    );
  }
}

/// `(put r 'k v)`: a declared key only; the value meets the field type through the struct updater (whose kind
/// check is the verifier's), and an optional key becomes present. Refinement facts of the field are not carried.
// local
[[nodiscard]] AlVal xan_t15_op_put(auto rx, auto ri, auto f, std::string k, auto more, auto wenv) {
  if (!(al_is_pair(more) && al_is_null(al_tail(more)))) {
    return xan_t15_bad("Unmodelled record operation: put needs exactly one value");
  } else if (al_is_null(f)) {
    if (al_truthy(al_at_c<1>(ri))) {
      return xan_t15_no_key(ri, k);
    } else {
      return xan_t15_bad(al_cat("Type error: record has no key ", k, " (an open record's row may hold it at another type)"));
    }
  } else {
    const auto want = xan_t15_ty_rec(al_at_c<2>(f), al_at_c<1>(wenv));
    const auto vr = xan_t15_rw_expr(al_head(more), wenv, want);
    const auto upd_k = xan_t15_rec_op(al_at_c<0>(ri), al_cat("with-", xan_t15_kfield(al_at_c<3>(f))));
    if (al_is_null(al_at_c<0>(vr))) {
      return vr;
    } else if (xan_t15_reck_p(al_at_c<2>(vr)) && (!(al_equal(al_at_c<2>(vr), want)))) {
      return xan_t15_bad(al_cat("Type error: record key ", k, " expects ", al_format_sexp(al_at_c<2>(f)), ", got a record"));
    } else if (al_is_str(want) && (!(al_equal(al_at_c<2>(vr), want)))) {
      return xan_t15_bad(al_cat("Unmodelled record operation: unvalidated value stored in record field ", k));
    } else if (al_truthy(al_at_c<1>(f))) {
      return xan_t15_ok(al_list(upd_k, rx, al_at_c<1>(vr)), al_at_c<0>(ri));
    } else {
      return xan_t15_ok(
        al_list(
          xan_t15_rec_op(al_at_c<0>(ri), al_cat("with-", xan_t15_hfield(al_at_c<3>(f)))),
          al_list(upd_k, rx, xan_t15_opt_val(f, al_at_c<1>(vr))),
          true
        ),
        al_at_c<0>(ri)
      );
    }
  }
}

/// A value stored under a present optional key meets the declared field type itself (the struct slot is widened
/// to `(? T)` only so an absent key can hold nil), so `nil` is rejected for a non-nullable optional field.
// local
[[nodiscard]] AlVal xan_t15_opt_val(auto f, auto v) {
  if (al_truthy(al_at_c<4>(f))) {
    return v;
  } else {
    return al_list(
      al_sym("let"),
      al_list(al_list(al_list(al_sym("__xan_ov"), al_at_c<2>(f)), v)),
      al_sym("__xan_ov")
    );
  }
}

/// `(del r 'k)`: deleting a required or undeclared key is rejected (design 4.4); an optional key becomes absent.
// local
[[nodiscard]] AlVal xan_t15_op_del(auto rx, auto ri, auto f, std::string k, auto more) {
  if (!al_is_null(more)) {
    return xan_t15_bad("Unmodelled record operation: del with extra arguments");
  } else if (al_is_null(f)) {
    return xan_t15_bad(al_cat("Type error: record has no key ", k, " to delete"));
  } else if (al_truthy(al_at_c<1>(f))) {
    return xan_t15_bad(al_cat("Type error: cannot delete required record key ", k));
  } else {
    return xan_t15_ok(
      al_list(
        xan_t15_rec_op(al_at_c<0>(ri), al_cat("with-", xan_t15_hfield(al_at_c<3>(f)))),
        al_list(
          xan_t15_rec_op(al_at_c<0>(ri), al_cat("with-", xan_t15_kfield(al_at_c<3>(f)))),
          rx,
          nullptr
        ),
        nullptr
      ),
      al_at_c<0>(ri)
    );
  }
}

/// `(len r)` of a closed record: its required key count plus one per present optional key.
// local
[[nodiscard]] AlVal xan_t15_op_len(auto rx, auto ri, auto rest) {
  if (!al_is_null(rest)) {
    return xan_t15_bad("Unmodelled record operation: len with extra arguments");
  } else if (!al_truthy(al_at_c<1>(ri))) {
    return xan_t15_bad("Unmodelled record operation: len of an open record");
  } else {
    return xan_t15_ok(
      al_list(
        al_sym("let"),
        al_list(al_list(al_sym("__xan_r"), rx)),
        xan_t15_len_sum(al_at_c<2>(ri), ri, xan_t15_count_req(al_at_c<2>(ri), int64_t{0}))
      ),
      nullptr
    );
  }
}

/// Number of required fields.
// local
[[nodiscard]] int64_t xan_t15_count_req(auto fs, int64_t n) {
  if (al_is_null(fs)) {
    return n;
  } else if (al_truthy(al_at_c<1>(al_head(fs)))) {
    return xan_t15_count_req(al_tail(fs), al_fx_add(n, int64_t{1}));
  } else {
    return xan_t15_count_req(al_tail(fs), n);
  }
}

/// Sum term adding one per present optional field to the required count.
// local
[[nodiscard]] AlVal xan_t15_len_sum(auto fs, auto ri, auto acc) {
  if (al_is_null(fs)) {
    return acc;
  } else if (al_truthy(al_at_c<1>(al_head(fs)))) {
    return xan_t15_len_sum(al_tail(fs), ri, acc);
  } else {
    return xan_t15_len_sum(
      al_tail(fs),
      ri,
      al_list(
        al_sym("+"),
        acc,
        al_list(
          al_sym("if"),
          al_list(xan_t15_hacc(ri, al_head(fs)), al_sym("__xan_r")),
          int64_t{1},
          int64_t{0}
        )
      )
    );
  }
}

/// `(map-merge r1 r2)` of two closed records: per key, a right required field wins, a right optional field falls
/// back to the left one (both must have one type), and the result shape must be a declared record shape.
// local
[[nodiscard]] AlVal xan_t15_op_merge(auto rx, auto ri, auto rest, auto wenv) {
  if (!(al_is_pair(rest) && al_is_null(al_tail(rest)))) {
    return xan_t15_bad("Unmodelled record operation: map-merge needs two records");
  } else {
    const auto r2 = xan_t15_rw_expr(al_head(rest), wenv, nullptr);
    if (al_is_null(al_at_c<0>(r2))) {
      return r2;
    } else if (!al_is_str(al_at_c<2>(r2))) {
      return xan_t15_bad("Unmodelled record operation: map-merge of a record and an unvalidated map");
    } else {
      const auto rj = al_get(al_at_c<1>(al_at_c<1>(wenv)), al_at_c<2>(r2));
      if (!(al_truthy(al_at_c<1>(ri)) && al_truthy(al_at_c<1>(rj)))) {
        return xan_t15_bad("Unmodelled record operation: map-merge of an open record");
      } else {
        return xan_t15_merge_build(rx, al_at_c<1>(r2), ri, rj, al_at_c<1>(wenv));
      }
    }
  }
}

/// Compute the merged shape, look it up among the declared shapes and emit its construction.
// local
[[nodiscard]] AlVal xan_t15_merge_build(auto ra, auto rb, auto ri, auto rj, auto rc) {
  const auto mf = xan_t15_merge_fields(al_at_c<2>(ri), al_at_c<2>(rj), nullptr);
  if (al_is_str(mf)) {
    return xan_t15_bad(mf);
  } else {
    const auto fs = xan_t15_renumber(xan_t15_sort_fields(mf, nullptr), int64_t{0}, nullptr);
    const auto txt = xan_t15_canon_text(true, fs);
    if (!(al_has(al_at_c<2>(rc), txt))) {
      return xan_t15_bad(al_cat("Unmodelled record operation: map-merge result shape ", txt, " is not a declared record type"));
    } else {
      const auto nm = al_get(al_at_c<2>(rc), txt);
      return xan_t15_ok(
        al_list(
          al_sym("let"),
          al_list(al_list(al_sym("__xan_a"), ra), al_list(al_sym("__xan_b"), rb)),
          al_cons(al_sym(al_cat("make-", al_string_downcase(nm))), xan_t15_merge_args(fs, ri, rj, nullptr))
        ),
        nm
      );
    }
  }
}

/// Merged field records `#(key req type idx nullable preds)` (indices assigned later), or an error string.
// local
[[nodiscard]] AlVal xan_t15_merge_fields(auto fa, auto fb, auto acc) {
  if (al_is_null(fa)) {
    return xan_append_fast(al_reverse(acc), xan_t15_only_fields(fb, nullptr));
  } else {
    const auto f = al_head(fa);
    const auto g = xan_t15_field_of_loop(fb, al_at_c<0>(f));
    if (al_is_null(g)) {
      return xan_t15_merge_fields(al_tail(fa), fb, al_cons(f, acc));
    } else if (al_truthy(al_at_c<1>(g))) {
      return xan_t15_merge_fields(al_tail(fa), xan_t15_drop_key(fb, al_at_c<0>(f)), al_cons(g, acc));
    } else if (!(al_equal(al_at_c<2>(f), al_at_c<2>(g)) && al_equal(al_at_c<5>(f), al_at_c<5>(g)))) {
      return al_cat("Unmodelled record operation: map-merge joins key ", al_at_c<0>(f), " at two types");
    } else {
      return xan_t15_merge_fields(
        al_tail(fa),
        xan_t15_drop_key(fb, al_at_c<0>(f)),
        al_cons(std::vector<AlVal>{
          al_at_c<0>(f),
          al_at_c<1>(f),
          al_at_c<2>(f),
          int64_t{0},
          al_at_c<4>(f),
          al_at_c<5>(f),
        }, acc)
      );
    }
  }
}

/// Copy of a field list.
// local
[[nodiscard]] AlVal xan_t15_only_fields(auto fs, auto acc) {
  if (al_is_null(fs)) {
    return al_reverse(acc);
  } else {
    return xan_t15_only_fields(al_tail(fs), al_cons(al_head(fs), acc));
  }
}

/// A field list without one key.
// local
[[nodiscard]] AlVal xan_t15_drop_key(auto fs, std::string k) {
  if (al_is_null(fs)) {
    return nullptr;
  } else if (al_equal(al_at_c<0>(al_head(fs)), k)) {
    return al_tail(fs);
  } else {
    return al_cons(al_head(fs), xan_t15_drop_key(al_tail(fs), k));
  }
}

/// Reassign field indices in key order.
// local
[[nodiscard]] AlVal xan_t15_renumber(auto fs, int64_t i, auto acc) {
  if (al_is_null(fs)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(fs);
    return xan_t15_renumber(
      al_tail(fs),
      al_fx_add(i, int64_t{1}),
      al_cons(std::vector<AlVal>{
        al_at_c<0>(f),
        al_at_c<1>(f),
        al_at_c<2>(f),
        i,
        al_at_c<4>(f),
        al_at_c<5>(f),
      }, acc)
    );
  }
}

/// Constructor arguments of a merge, in the merged struct's field order.
// local
[[nodiscard]] AlVal xan_t15_merge_args(auto fs, auto ri, auto rj, auto acc) {
  if (al_is_null(fs)) {
    return al_reverse(acc);
  } else {
    const auto k = al_at_c<0>(al_head(fs));
    const auto fa = xan_t15_field_of(ri, k);
    const auto fb = xan_t15_field_of(rj, k);
    const auto va = al_if(al_is_null(fa), [&]() { return nullptr; }, [&]() { return al_list(xan_t15_kacc(ri, fa), al_sym("__xan_a")); });
    const auto vb = al_if(al_is_null(fb), [&]() { return nullptr; }, [&]() { return al_list(xan_t15_kacc(rj, fb), al_sym("__xan_b")); });
    const auto ha = al_if((al_is_null(fa) || al_truthy(al_at_c<1>(fa))), [&]() { return (!al_is_null(fa)); }, [&]() { return al_list(xan_t15_hacc(ri, fa), al_sym("__xan_a")); });
    const auto hb = al_if((al_is_null(fb) || al_truthy(al_at_c<1>(fb))), [&]() { return (!al_is_null(fb)); }, [&]() { return al_list(xan_t15_hacc(rj, fb), al_sym("__xan_b")); });
    const auto v = [&]() -> AlVal {
      if (al_is_null(fb)) {
        return va;
      } else if (al_is_null(fa)) {
        return vb;
      } else if (al_truthy(al_at_c<1>(fb))) {
        return vb;
      } else {
        return al_list(al_sym("if"), hb, vb, va);
      }
    }();
    const auto h = [&]() -> AlVal {
      if (al_is_null(fb)) {
        return ha;
      } else if (al_is_null(fa)) {
        return hb;
      } else if (al_truthy(al_at_c<1>(fb))) {
        return true;
      } else {
        return al_list(al_sym("if"), al_list(al_sym("or"), hb, ha), true, nullptr);
      }
    }();
    return xan_t15_merge_args(
      al_tail(fs),
      ri,
      rj,
      al_if(al_truthy(al_at_c<1>(al_head(fs))), [&]() { return al_cons(v, acc); }, [&]() { return al_cons(h, al_cons(v, acc)); })
    );
  }
}

/// Contract clauses binding a refined record field at a boundary (design 4.7): for each refined field of `subj`'s
/// record, its predicates over the field read, guarded by the presence flag for an optional key.
// local
[[nodiscard]] AlVal xan_t15_ref_clauses(auto head, auto ri, auto subj, auto acc) {
  return xan_t18_rec_ref_clauses(head, ri, subj, acc);
}

/// `requires` clauses for every record parameter with refined fields.
// local
[[nodiscard]] AlVal xan_t15_param_ref_reqs(auto ps, auto rc, auto acc) {
  if (!al_is_pair(ps)) {
    return acc;
  } else if (al_is_pair(al_head(ps)) &&
    al_is_sym(al_head(al_head(ps))) &&
    al_is_pair(al_tail(al_head(ps))) &&
    al_is_str(xan_t15_ty_rec(al_head(al_tail(al_head(ps))), rc))) {
    return xan_t15_param_ref_reqs(
      al_tail(ps),
      rc,
      xan_t15_ref_clauses(
        al_sym("requires"),
        al_get(al_at_c<1>(rc), xan_t15_ty_rec(al_head(al_tail(al_head(ps))), rc)),
        al_head(al_head(ps)),
        acc
      )
    );
  } else {
    return xan_t15_param_ref_reqs(al_tail(ps), rc, acc);
  }
}

/// Split a def tail into `(prefix . rest)`: the `-> R` spec and capability form stay in the prefix.
// local
[[nodiscard]] AlVal xan_t15_split_tail(auto tail) {
  const auto has_ret = al_and(
    al_is_pair(tail),
    [&]() -> AlVal {
      return al_and(xan_arrow_sym_p(al_head(tail)), [&]() -> AlVal { return al_is_pair(al_tail(tail)); });
    }
  );
  const auto r1 = al_if(al_truthy(has_ret), [&]() { return al_tail(al_tail(tail)); }, [&]() { return tail; });
  const auto has_cap = al_and(
    al_is_pair(r1),
    [&]() -> AlVal {
      return al_and(xan_cap_form_p(al_head(r1)), [&]() -> AlVal { return al_is_pair(al_tail(r1)); });
    }
  );
  return al_cons(xan_append_fast(
    al_if(al_truthy(has_ret), [&]() { return al_list(al_head(tail), al_head(al_tail(tail))); }, [&]() { return nullptr; }),
    al_if(al_truthy(has_cap), [&]() { return al_list(al_head(r1)); }, [&]() { return nullptr; })
  ), al_if(al_truthy(has_cap), [&]() { return al_tail(r1); }, [&]() { return r1; }));
}

/// True for a contract clause head.
// local
[[nodiscard]] bool xan_t15_contract_p(auto x) {
  return (al_is_pair(x) &&
    (!(al_is_null(al_member(al_head(x), sexp(al_sym("requires"), al_sym("ensures"), al_sym("decreases")))))));
}

/// Rewrite leading contract clauses (with `result` bound to the return's record kind in `ensures`).
// local
[[nodiscard]] AlVal xan_t15_rw_contracts(auto xs, auto wenv, auto rk, auto acc) {
  if (!(al_is_pair(xs) && xan_t15_contract_p(al_head(xs)) && al_is_pair(al_tail(xs)))) {
    return std::vector<AlVal>{true, al_reverse(acc), xs};
  } else {
    const auto cl = al_head(xs);
    const auto env2 = [&]() -> AlVal {
      if (al_eq(al_head(cl), al_sym("ensures"))) {
        return xan_t15_wenv(
          al_put(al_at_c<0>(wenv), al_sym("result"), al_if(al_is_str(rk), [&]() { return rk; }, [&]() { return al_sym("none"); })),
          al_at_c<1>(wenv),
          al_at_c<2>(wenv)
        );
      } else {
        return wenv;
      }
    }();
    const auto r = xan_t15_rw_args(al_tail(cl), env2, nullptr, nullptr);
    if (al_is_null(al_at_c<0>(r))) {
      return r;
    } else if (xan_t15_any_rec_k(al_at_c<2>(r))) {
      return xan_t15_bad("Unmodelled record operation: record value as a contract");
    } else {
      return xan_t15_rw_contracts(
        al_tail(xs),
        wenv,
        rk,
        al_cons(al_cons(al_head(cl), al_at_c<1>(r)), acc)
      );
    }
  }
}

/// Rewrite one def: bind its parameters, rewrite contracts and body, add the refinement contracts of record
/// parameters and of a record return, and keep every record value inside record-typed positions.
[[nodiscard]] AlVal xan_t15_rec_def(auto f, auto rc, auto sigs) {
  if (!(al_truthy(xan_proper_list_p(f)) &&
    (xan_proper_list_len(f) >= int64_t{4}) &&
    al_truthy(xan_proper_list_p(al_nth(int64_t{2}, f))))) {
    return xan_t15_ok(f, nullptr);
  } else {
    const auto ps = al_nth(int64_t{2}, f);
    const auto sp = xan_t15_split_tail(al_tail(al_tail(al_tail(f))));
    const auto rt = al_if((al_is_pair(al_head(sp)) && al_truthy(xan_arrow_sym_p(al_head(al_head(sp))))), [&]() { return al_head(al_tail(al_head(sp))); }, [&]() { return nullptr; });
    const auto rk = xan_t15_ty_rec(rt, rc);
    const auto wenv = xan_t15_wenv(xan_t15_bind_params(ps, rc, AlMap{}), rc, sigs);
    const auto cr = xan_t15_rw_contracts(al_tail(sp), wenv, rk, nullptr);
    if (al_is_null(al_at_c<0>(cr))) {
      return cr;
    } else {
      const auto br = xan_t15_rw_tails(al_at_c<2>(cr), wenv, rk, false, nullptr, nullptr);
      if (al_is_null(al_at_c<0>(br))) {
        return br;
      } else if (xan_t15_reck_p(al_at_c<2>(br)) && (!(al_equal(al_at_c<2>(br), rk)))) {
        return xan_t15_bad(al_cat("Unmodelled record operation: record value returned by ", al_format_sexp(al_head(al_tail(f)))));
      } else if (al_is_str(rk) && al_eq(al_at_c<2>(br), al_sym("clo"))) {
        return xan_t15_bad(al_cat("Unmodelled record operation: record obtained from a closure result returned by ", al_format_sexp(al_head(al_tail(f)))));
      } else {
        const auto extra = xan_t15_param_ref_reqs(
          ps,
          rc,
          [&]() -> AlVal {
            if (al_is_str(rk)) {
              return xan_t15_ref_clauses(
                al_sym("ensures"),
                al_get(al_at_c<1>(rc), rk),
                al_sym("result"),
                nullptr
              );
            } else {
              return nullptr;
            }
          }()
        );
        return xan_t15_ok(
          xan_append_fast(
            al_list(al_head(f), al_head(al_tail(f)), ps),
            xan_append_fast(
              al_head(sp),
              xan_append_fast(al_reverse(extra), xan_append_fast(al_at_c<1>(cr), al_at_c<1>(br)))
            )
          ),
          nullptr
        );
      }
    }
  }
}

/// Declared type of a parameter spec (`x`, `(x T)`, `(x T pred)`), or nil.
// local
[[nodiscard]] AlVal xan_t15_param_ty(auto p) {
  if (al_is_pair(p) && al_is_pair(al_tail(p))) {
    return al_head(al_tail(p));
  } else {
    return nullptr;
  }
}

/// Parameter types of a parameter list (`&rest` kept so callers can refuse variadic signatures).
// local
[[nodiscard]] AlVal xan_t15_param_tys(auto ps, auto acc) {
  if (!al_is_pair(ps)) {
    return al_reverse(acc);
  } else if (xan_t15_is(al_head(ps), "&rest")) {
    return al_reverse(al_cons(al_sym("&rest"), acc));
  } else {
    return xan_t15_param_tys(al_tail(ps), al_cons(xan_t15_param_ty(al_head(ps)), acc));
  }
}

/// Signatures of a struct declaration's constructor, accessors and functional updaters.
// local
[[nodiscard]] AlVal xan_t15_struct_sigs(auto nm, auto fields, auto sigs) {
  const auto ns = al_string_downcase(al_str(nm));
  const auto ftys = xan_t15_field_tys(fields, nullptr);
  return xan_t15_struct_acc_sigs(
    ns,
    nm,
    fields,
    al_put(sigs, al_cat("make-", ns), al_list(ftys, nm))
  );
}

/// Field types of struct field specs.
// local
[[nodiscard]] AlVal xan_t15_field_tys(auto fs, auto acc) {
  if (!al_is_pair(fs)) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(fs)) && al_is_pair(al_tail(al_head(fs)))) {
    return xan_t15_field_tys(al_tail(fs), al_cons(al_head(al_tail(al_head(fs))), acc));
  } else {
    return xan_t15_field_tys(al_tail(fs), al_cons(nullptr, acc));
  }
}

/// Accessor and updater signatures of each struct field.
// local
[[nodiscard]] AlVal xan_t15_struct_acc_sigs(std::string ns, auto nm, auto fields, auto sigs) {
  if (!al_is_pair(fields)) {
    return sigs;
  } else if (al_is_pair(al_head(fields)) &&
    al_is_sym(al_head(al_head(fields))) &&
    al_is_pair(al_tail(al_head(fields)))) {
    const auto fnm = al_string_downcase(al_str(al_head(al_head(fields))));
    const auto fty = al_head(al_tail(al_head(fields)));
    return xan_t15_struct_acc_sigs(
      ns,
      nm,
      al_tail(fields),
      al_put(al_put(sigs, al_cat(ns, "-", fnm), al_list(al_list(nm), fty)), al_cat(ns, "-with-", fnm), al_list(al_list(nm, fty), nm))
    );
  } else {
    return xan_t15_struct_acc_sigs(ns, nm, al_tail(fields), sigs);
  }
}

/// Signatures of every top-level def and struct (records already rewritten to their structs).
// local
[[nodiscard]] AlVal xan_t15_collect_sigs(auto forms, auto sigs) {
  if (al_is_null(forms)) {
    return sigs;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      al_truthy(xan_def_head_p(al_head(f))) &&
      (xan_proper_list_len(f) >= int64_t{4}) &&
      al_truthy(xan_proper_list_p(al_nth(int64_t{2}, f)))) {
      const auto hdr = al_head(al_tail(f));
      const auto nm = al_if(al_is_pair(hdr), [&]() { return al_head(hdr); }, [&]() { return hdr; });
      const auto sp = xan_t15_split_tail(al_tail(al_tail(al_tail(f))));
      const auto rt = al_if((al_is_pair(al_head(sp)) && al_truthy(xan_arrow_sym_p(al_head(al_head(sp))))), [&]() { return al_head(al_tail(al_head(sp))); }, [&]() { return nullptr; });
      return xan_t15_collect_sigs(
        al_tail(forms),
        al_if(al_is_sym(nm), [&]() { return al_put(sigs, al_string_downcase(al_str(nm)), al_list(xan_t15_param_tys(al_nth(int64_t{2}, f), nullptr), rt)); }, [&]() { return sigs; })
      );
    } else if (al_is_pair(f) &&
      al_truthy(al_member(al_head(f), sexp(al_sym("struct"), al_sym("defstruct")))) &&
      al_is_pair(al_tail(f)) &&
      al_is_sym(al_head(al_tail(f)))) {
      return xan_t15_collect_sigs(
        al_tail(forms),
        xan_t15_struct_sigs(al_head(al_tail(f)), al_tail(al_tail(f)), sigs)
      );
    } else {
      return xan_t15_collect_sigs(al_tail(forms), sigs);
    }
  }
}

/// Rewrite the defs of a member list (impl bodies, trait default methods), leaving other entries alone.
// local
[[nodiscard]] AlVal xan_t15_rec_members(auto ms, auto rc, auto sigs, auto acc) {
  if (!al_is_pair(ms)) {
    return std::vector<AlVal>{true, al_reverse(acc), nullptr};
  } else {
    const auto m = al_head(ms);
    if (al_is_pair(m) && al_truthy(xan_def_head_p(al_head(m)))) {
      const auto r = xan_t15_rec_def(m, rc, sigs);
      if (al_is_null(al_at_c<0>(r))) {
        return r;
      } else {
        return xan_t15_rec_members(al_tail(ms), rc, sigs, al_cons(al_at_c<1>(r), acc));
      }
    } else {
      return xan_t15_rec_members(al_tail(ms), rc, sigs, al_cons(m, acc));
    }
  }
}

/// Rewrite every def of a program, impl members and trait default methods included.
// local
[[nodiscard]] AlVal xan_t15_rec_forms(auto forms, auto rc, auto sigs, auto acc) {
  if (al_is_null(forms)) {
    return std::vector<AlVal>{true, al_reverse(acc), nullptr};
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && al_truthy(xan_def_head_p(al_head(f)))) {
      const auto r = xan_t15_rec_def(f, rc, sigs);
      if (al_is_null(al_at_c<0>(r))) {
        return r;
      } else {
        return xan_t15_rec_forms(al_tail(forms), rc, sigs, al_cons(al_at_c<1>(r), acc));
      }
    } else if (al_is_pair(f) &&
      al_truthy(al_member(al_head(f), sexp(al_sym("impl"), al_sym("trait")))) &&
      al_is_pair(al_tail(f))) {
      const auto skip = [&]() -> AlVal {
        if (al_eq(al_head(f), al_sym("impl")) &&
          al_is_pair(al_tail(al_tail(f))) &&
          al_is_pair(al_nth(int64_t{2}, f)) &&
          (!(al_truthy(xan_def_head_p(al_head(al_nth(int64_t{2}, f)))))) &&
          (!(xan_t15_kw_p(al_head(al_nth(int64_t{2}, f)))))) {
          return int64_t{3};
        } else {
          return int64_t{2};
        }
      }();
      const auto r = xan_t15_rec_members(xan_t15_dropn(f, skip), rc, sigs, nullptr);
      if (al_is_null(al_at_c<0>(r))) {
        return r;
      } else {
        return xan_t15_rec_forms(
          al_tail(forms),
          rc,
          sigs,
          al_cons(xan_append_fast(xan_t15_taken(f, skip), al_at_c<1>(r)), acc)
        );
      }
    } else {
      return xan_t15_rec_forms(al_tail(forms), rc, sigs, al_cons(f, acc));
    }
  }
}

/// First `n` elements of a list.
[[nodiscard]] AlVal xan_t15_taken(auto xs, int64_t n) {
  if ((n <= int64_t{0}) || (!al_is_pair(xs))) {
    return nullptr;
  } else {
    return al_cons(al_head(xs), xan_t15_taken(al_tail(xs), al_fx_sub(n, int64_t{1})));
  }
}

/// The list after its first `n` elements.
[[nodiscard]] AlVal xan_t15_dropn(auto xs, int64_t n) {
  if ((n <= int64_t{0}) || (!al_is_pair(xs))) {
    return xs;
  } else {
    return xan_t15_dropn(al_tail(xs), al_fx_sub(n, int64_t{1}));
  }
}

/// A struct field whose record carries refinement predicates is beyond the direct-field boundary (design 4.7).
// local
[[nodiscard]] AlVal xan_t15_struct_ref_rec(auto forms, auto rc) {
  if (al_is_null(forms)) {
    return nullptr;
  } else if (al_is_pair(al_head(forms)) &&
    al_truthy(al_member(al_head(al_head(forms)), sexp(al_sym("struct"), al_sym("defstruct"), al_sym("data"))))) {
    const auto bad = xan_t15_ref_rec_in(al_tail(al_tail(al_head(forms))), rc);
    if (al_is_null(bad)) {
      return xan_t15_struct_ref_rec(al_tail(forms), rc);
    } else {
      return bad;
    }
  } else {
    return xan_t15_struct_ref_rec(al_tail(forms), rc);
  }
}

/// First record struct name with refined fields mentioned in a declaration body.
// local
[[nodiscard]] AlVal xan_t15_ref_rec_in(auto stk, auto rc) {
  if (al_is_null(stk)) {
    return nullptr;
  } else if (al_is_pair(al_head(stk))) {
    return xan_t15_ref_rec_in(
      al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))),
      rc
    );
  } else if (al_is_str(xan_t15_ty_rec(al_head(stk), rc)) &&
    xan_t15_has_preds(al_at_c<2>(al_get(al_at_c<1>(rc), xan_t15_ty_rec(al_head(stk), rc))))) {
    return al_str(al_head(stk));
  } else {
    return xan_t15_ref_rec_in(al_tail(stk), rc);
  }
}

/// True when a field list carries any refinement predicate.
// local
[[nodiscard]] bool xan_t15_has_preds(auto fs) {
  if (al_is_null(fs)) {
    return false;
  } else if (!al_is_null(al_at_c<5>(al_head(fs)))) {
    return true;
  } else {
    return xan_t15_has_preds(al_tail(fs));
  }
}

/// True when a program mentions a record type at all (a record form or a record alias), so other programs take the
/// untouched fast path.
// local
[[nodiscard]] bool xan_t15_records_present_p(auto forms) {
  return xan_t15_find_rec_form(xan_t15_strip_quotes(forms));
}

/// A program with quoted data removed (quoted lists are values, never types).
// local
[[nodiscard]] AlVal xan_t15_strip_quotes(auto e) {
  if (!al_is_pair(e)) {
    return e;
  } else if (al_eq(al_head(e), al_sym("quote"))) {
    return nullptr;
  } else {
    return al_cons(xan_t15_strip_quotes(al_head(e)), xan_t15_strip_quotes(al_tail(e)));
  }
}

/// True when the program defines a function named `record`, whose calls a type rewrite could not tell apart.
// local
[[nodiscard]] bool xan_t15_defines_record_p(auto forms) {
  if (al_is_null(forms)) {
    return false;
  } else if (al_is_pair(al_head(forms)) &&
    al_truthy(xan_def_head_p(al_head(al_head(forms)))) &&
    al_is_pair(al_tail(al_head(forms))) &&
    xan_t15_is(
      al_if(al_is_pair(al_head(al_tail(al_head(forms)))), [&]() { return al_head(al_head(al_tail(al_head(forms)))); }, [&]() { return al_head(al_tail(al_head(forms))); }),
      "record"
    )) {
    return true;
  } else {
    return xan_t15_defines_record_p(al_tail(forms));
  }
}

/// Wave-T15 record pass: canonicalize every record type into a synthesized struct, rewrite record operations onto
/// it with the presence and refinement facts of design 4.7, and fail closed outside the modelled subset.
[[nodiscard]] AlVal xan_t15_records(auto forms) {
  if (!xan_t15_records_present_p(forms)) {
    return al_cons(true, forms);
  } else if (!(al_is_null(xan_t15_find_sym(al_list(forms), "__xan_")))) {
    return al_cons(nullptr, al_cat("Reserved verifier name is not allowed in source: ", al_str(xan_t15_find_sym(al_list(forms), "__xan_"))));
  } else if (xan_t15_defines_record_p(forms)) {
    return al_cons(nullptr, "Unmodelled record operation: a function named record shadows the record type head");
  } else if (!al_is_null(xan_t15_generic_rec_alias(forms))) {
    return al_cons(nullptr, al_cat("Unmodelled record operation: generic record alias ", al_str(xan_t15_generic_rec_alias(forms))));
  } else {
    const auto aliases = xan_t15_collect_aliases(forms, AlMap{});
    const auto ra = xan_t15_reg_aliases(
      al_map_keys(aliases),
      xan_t15_rctx(AlMap{}, AlMap{}, AlMap{}, AlMap{}, aliases, nullptr)
    );
    if (al_is_null(al_at_c<0>(ra))) {
      return al_cons(nullptr, al_at_c<1>(ra));
    } else {
      const auto tr = xan_t15_rw_types(forms, al_at_c<2>(ra));
      if (al_is_null(al_at_c<0>(tr))) {
        return al_cons(nullptr, al_at_c<1>(tr));
      } else {
        const auto rc = al_at_c<2>(tr);
        const auto bad = xan_t15_struct_ref_rec(al_at_c<1>(tr), rc);
        if (!al_is_null(bad)) {
          return al_cons(nullptr, al_cat("Unmodelled record operation: refined record fields inside struct field type ", bad));
        } else {
          const auto wr = xan_t15_rec_forms(
            al_at_c<1>(tr),
            rc,
            xan_t15_collect_sigs(al_at_c<1>(tr), AlMap{}),
            nullptr
          );
          if (al_is_null(al_at_c<0>(wr))) {
            return al_cons(nullptr, al_at_c<1>(wr));
          } else {
            return al_cons(true, xan_append_fast(xan_t15_struct_decls(rc), al_at_c<1>(wr)));
          }
        }
      }
    }
  }
}

/// First space-led symbol anywhere in a declaration header (names, type parameters, impl targets, assoc names).
// local
[[nodiscard]] AlVal xan_t15_space_in(auto stk) {
  if (al_is_null(stk)) {
    return nullptr;
  } else if (al_is_pair(al_head(stk))) {
    return xan_t15_space_in(al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))));
  } else if (xan_t15_space_sym_p(al_head(stk))) {
    return al_head(stk);
  } else {
    return xan_t15_space_in(al_tail(stk));
  }
}

/// Declared names may never start with a space (design 4.3): scan every declaration header, trait bodies'
/// associated type names included.
// local
[[nodiscard]] AlVal xan_t15_space_decls(auto forms) {
  if (al_is_null(forms)) {
    return nullptr;
  } else if (!(al_is_pair(al_head(forms)) && al_is_pair(al_tail(al_head(forms))))) {
    return xan_t15_space_decls(al_tail(forms));
  } else {
    const auto f = al_head(forms);
    const auto hit = [&]() -> AlVal {
      if (al_truthy(al_member(al_head(f), sexp(
        al_sym("struct"),
        al_sym("defstruct"),
        al_sym("data"),
        al_sym("type"),
        al_sym("newtype")
      )))) {
        return xan_t15_space_in(al_list(al_head(al_tail(f))));
      } else if (al_eq(al_head(f), al_sym("trait"))) {
        return xan_t15_space_in(al_list(al_head(al_tail(f)), xan_t15_assoc_names(al_tail(al_tail(f)))));
      } else if (al_eq(al_head(f), al_sym("impl"))) {
        return xan_t15_space_in(
          al_list(
            al_head(al_tail(f)),
            al_if(al_is_pair(al_tail(al_tail(f))), [&]() { return al_nth(int64_t{2}, f); }, [&]() { return nullptr; })
          )
        );
      } else if (al_truthy(xan_def_head_p(al_head(f)))) {
        if (al_is_pair(al_head(al_tail(f)))) {
          return xan_t15_space_in(al_list(al_tail(al_head(al_tail(f)))));
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(hit)) {
      return xan_t15_space_decls(al_tail(forms));
    } else {
      return hit;
    }
  }
}

/// Associated type names declared in a trait body.
// local
[[nodiscard]] AlVal xan_t15_assoc_names(auto ms) {
  if (!al_is_pair(ms)) {
    return nullptr;
  } else if (al_is_pair(al_head(ms)) &&
    xan_t15_is(al_head(al_head(ms)), ":type") &&
    al_is_pair(al_tail(al_head(ms)))) {
    return al_cons(al_head(al_tail(al_head(ms))), xan_t15_assoc_names(al_tail(ms)));
  } else {
    return xan_t15_assoc_names(al_tail(ms));
  }
}

/// Wave-T15 A+B: a structural record written as an impl target position fails with the compiler's diagnostic,
/// for single-parameter (Wave-T9C) traits as well as Wave-T15 ones, before any trait pass reads the impl.
[[nodiscard]] AlVal xan_t15_rec_impl_err(auto forms) {
  if (!al_is_pair(forms)) {
    return nullptr;
  } else if (al_is_pair(al_head(forms)) &&
    al_eq(al_head(al_head(forms)), al_sym("impl")) &&
    al_is_pair(al_tail(al_head(forms)))) {
    const auto f = al_head(forms);
    const auto hdr = al_if(xan_t15_pimpl_p(f), [&]() { return al_nth(int64_t{2}, f); }, [&]() { return al_head(al_tail(f)); });
    if (al_is_pair(hdr) && xan_t15_rec_target_p(al_tail(hdr))) {
      return "Impl error: a structural record type cannot be an impl target; wrap it in a struct";
    } else {
      return xan_t15_rec_impl_err(al_tail(forms));
    }
  } else {
    return xan_t15_rec_impl_err(al_tail(forms));
  }
}

/// True when some position of an impl target tuple is a `(record ...)` / `(!record ...)` form.
// local
[[nodiscard]] bool xan_t15_rec_target_p(auto ts) {
  if (!al_is_pair(ts)) {
    return false;
  } else if (xan_t15_rec_form_p(al_head(ts))) {
    return true;
  } else {
    return xan_t15_rec_target_p(al_tail(ts));
  }
}

/// Wave-T15 desugar run before the Wave-T9C one: reserved-name checks, then traits (so record arguments reach plain
/// monomorphic defs), then records.
[[nodiscard]] AlVal xan_t15_desugar(auto forms) {
  const auto sp = xan_t15_space_decls(forms);
  const auto rs = xan_t15_find_sym(al_list(forms), "__xt15_");
  if (!al_is_null(sp)) {
    return xan_t15_space_err(sp);
  } else if (!al_is_null(rs)) {
    return al_cons(nullptr, al_cat("Trait error: symbol ", al_str(rs), " uses the reserved __xt15_ namespace"));
  } else if (!al_is_null(xan_t15_rec_impl_err(forms))) {
    return al_cons(nullptr, xan_t15_rec_impl_err(forms));
  } else {
    return xan_let_ok(tf(xan_t15_traits(forms))(), xan_t15_records(tf));
  }
}

/// Canonical key of a type expression (the reader already case-folds symbols).
// local
[[nodiscard]] std::string xan_t15_tkey(auto ty) {
  return al_format_sexp(ty);
}

/// Trait-pass context: #(traits mmap insts pimpls gens legacy assocs sigs) where `traits` maps a Wave-T15 trait to
/// `#(name tps assocs methods supers)`, `mmap` a method to its trait, `insts` a trait to its instances
/// `#(trait tuple defs bindings origin)`, `pimpls` a trait to its parameterized impls, `gens` a constrained generic
/// to `#(name vars constraints form instances)`, `legacy` a single-parameter trait to its concrete impl type keys,
/// `assocs` an associated type to `(trait . index)` and `sigs` a plain def to `(tvars params ret)`.
// local
[[nodiscard]] AlVal xan_t15_gt(auto traits, auto mmap, auto insts, auto pimpls, auto gens, auto legacy, auto assocs, auto sigs) {
  return std::vector<AlVal>{traits, mmap, insts, pimpls, gens, legacy, assocs, sigs};
}

/// Header type parameters of a trait form, or nil.
// local
[[nodiscard]] AlVal xan_t15_trait_tps(auto f) {
  if (al_is_pair(al_tail(f)) &&
    al_is_pair(al_head(al_tail(f))) &&
    al_truthy(xan_proper_list_p(al_head(al_tail(f))))) {
    return al_tail(al_head(al_tail(f)));
  } else {
    return nullptr;
  }
}

/// True when a trait body declares an associated type.
// local
[[nodiscard]] bool xan_t15_has_assoc_p(auto ms) {
  if (!al_is_pair(ms)) {
    return false;
  } else if (al_is_pair(al_head(ms)) && xan_t15_is(al_head(al_head(ms)), ":type")) {
    return true;
  } else {
    return xan_t15_has_assoc_p(al_tail(ms));
  }
}

/// A Wave-T15 trait: two or more parameters, or associated types.
[[nodiscard]] bool xan_t15_trait_p(auto f) {
  return (al_is_pair(f) &&
    al_eq(al_head(f), al_sym("trait")) &&
    al_truthy(xan_proper_list_p(f)) &&
    ((xan_proper_list_len(xan_t15_trait_tps(f)) >= int64_t{2}) ||
      xan_t15_has_assoc_p(al_tail(al_tail(f)))));
}

/// A generic header with a `:where` tail.
// local
[[nodiscard]] bool xan_t15_where_hdr_p(auto hdr) {
  return (al_is_pair(hdr) &&
    al_truthy(xan_proper_list_p(hdr)) &&
    (!(al_is_null(al_member(al_sym(":where"), al_tail(hdr))))));
}

/// Program-level presence test for the trait pass.
// local
[[nodiscard]] bool xan_t15_traits_present_p(auto forms) {
  if (al_is_null(forms)) {
    return false;
  } else if (xan_t15_trait_p(al_head(forms))) {
    return true;
  } else if (al_is_pair(al_head(forms)) &&
    al_truthy(xan_def_head_p(al_head(al_head(forms)))) &&
    al_is_pair(al_tail(al_head(forms))) &&
    xan_t15_where_hdr_p(al_head(al_tail(al_head(forms))))) {
    return true;
  } else {
    return xan_t15_traits_present_p(al_tail(forms));
  }
}

/// Shared parameterized-impl rule (design 2.2).
[[nodiscard]] bool xan_t15_pimpl_p(auto f) {
  return (al_is_pair(f) &&
    al_eq(al_head(f), al_sym("impl")) &&
    al_truthy(xan_proper_list_p(f)) &&
    (xan_proper_list_len(f) >= int64_t{3}) &&
    al_truthy([&]() -> AlVal {
      const auto y = al_nth(int64_t{2}, f);
      return al_and(
        al_is_pair(y),
        [&]() -> AlVal {
          return al_and(
            xan_proper_list_p(y),
            [&]() -> AlVal {
              return (al_is_sym(al_head(y)) &&
                (!al_is_null(al_head(y))) &&
                (!al_truthy(xan_def_head_p(al_head(y)))) &&
                (!xan_t15_kw_p(al_head(y))));
            }
          );
        }
      );
    }()));
}

/// Validate a distinct, non-keyword, non-space type-variable list.
// local
[[nodiscard]] AlVal xan_t15_chk_tvars(auto xs, std::unordered_map<std::string, bool> seen, std::string what) {
  if (al_is_null(xs)) {
    return al_cons(true, nullptr);
  } else if (!(al_is_sym(al_head(xs)) && (!al_is_null(al_head(xs))))) {
    return al_cons(nullptr, al_cat("Type error: malformed type parameter in ", what));
  } else if (xan_t15_space_sym_p(al_head(xs))) {
    return xan_t15_space_err(al_head(xs));
  } else if (xan_t15_kw_p(al_head(xs))) {
    return al_cons(nullptr, al_cat("Type error: keyword ", al_str(al_head(xs)), " is not a type parameter"));
  } else if (al_has(seen, al_str(al_head(xs)))) {
    return al_cons(nullptr, al_cat("Trait error: ", what, " declares type parameter ", al_str(al_head(xs)), " twice"));
  } else {
    return xan_t15_chk_tvars(al_tail(xs), al_put(seen, al_str(al_head(xs)), true), what);
  }
}

/// True when a symbol occurs in a type outside every projection argument.
// local
[[nodiscard]] bool xan_t15_mentions_p(auto ty, std::string v, auto assocs) {
  if (al_is_sym(ty) && (!al_is_null(ty))) {
    return al_equal(al_str(ty), v);
  } else if (!al_is_pair(ty)) {
    return false;
  } else if (al_is_sym(al_head(ty)) && al_has(assocs, al_str(al_head(ty)))) {
    return false;
  } else {
    return xan_t15_mentions_list_p(al_tail(ty), v, assocs);
  }
}

/// xan-t15-mentions-p over a list of types.
// local
[[nodiscard]] bool xan_t15_mentions_list_p(auto xs, std::string v, auto assocs) {
  if (!al_is_pair(xs)) {
    return false;
  } else if (xan_t15_mentions_p(al_head(xs), v, assocs)) {
    return true;
  } else {
    return xan_t15_mentions_list_p(al_tail(xs), v, assocs);
  }
}

/// Parse a method spec `(m ((x T) ...) -> R ...)` or default `(def m ((x T) ...) -> R body...)` into
/// `#(name params ret tail default)`.
// local
[[nodiscard]] AlVal xan_t15_parse_method(auto m) {
  const auto is_def = xan_def_head_p(al_head(m));
  const auto nm = al_if(al_truthy(is_def), [&]() { return al_head(al_tail(m)); }, [&]() { return al_head(m); });
  const auto ps = al_if(al_truthy(is_def), [&]() { return al_nth(int64_t{2}, m); }, [&]() { return al_head(al_tail(m)); });
  const auto rest = al_if(al_truthy(is_def), [&]() { return al_tail(al_tail(al_tail(m))); }, [&]() { return al_tail(al_tail(m)); });
  const auto rt = al_if((al_is_pair(rest) && al_truthy(xan_arrow_sym_p(al_head(rest))) && al_is_pair(al_tail(rest))), [&]() { return al_head(al_tail(rest)); }, [&]() { return nullptr; });
  return std::vector<AlVal>{
    al_string_downcase(al_str(nm)),
    ps,
    rt,
    rest,
    al_if(al_truthy(is_def), [&]() { return m; }, [&]() { return nullptr; }),
  };
}

/// Collect one Wave-T15 trait: parameters, associated types, methods (each mentioning every parameter) and
/// supertrait index maps.
// local
[[nodiscard]] AlVal xan_t15_add_trait(auto f, auto gt) {
  const auto nm = al_string_downcase(al_str(al_head(al_head(al_tail(f)))));
  const auto tps = xan_t15_trait_tps(f);
  return xan_let_ok(
    (_n(al_if(xan_t15_space_sym_p(al_head(al_head(al_tail(f)))), [&]() { return xan_t15_space_err(al_head(al_head(al_tail(f)))); }, [&]() { return al_cons(true, nullptr); })))(_p_2(xan_t15_chk_tvars(tps, {}, al_cat("trait ", nm))), body(xan_t15_trait_body(al_tail(al_tail(f)), AlMap{}, nullptr, nullptr, nullptr))),
    [&]() -> AlVal {
      const auto assocs = al_at_c<0>(body);
      const auto methods = al_at_c<1>(body);
      const auto supers = al_at_c<2>(body);
      return xan_let_ok(
        (_m(xan_t15_chk_methods(methods, tps, assocs, nm)))(_s(xan_t15_chk_supers(supers, tps, nm)), _c(
          [&]() -> AlVal {
            const auto mc = xan_t15_name_clash(xan_t15_mnames(methods, nullptr), al_at_c<1>(gt));
            const auto ac = xan_t15_name_clash(al_map_keys(assocs), al_at_c<6>(gt));
            if (!al_is_null(mc)) {
              return al_cons(nullptr, al_cat("Trait error: method ", mc, " is declared by traits ", al_get(al_at_c<1>(gt), mc), " and ", nm));
            } else if (!al_is_null(ac)) {
              return al_cons(nullptr, al_cat("Trait error: associated type ", ac, " is declared by traits ", al_get(al_at_c<6>(gt), ac), " and ", nm));
            } else if (al_has(al_at_c<0>(gt), nm)) {
              return al_cons(nullptr, al_cat("Trait error: duplicate trait ", nm));
            } else {
              return al_cons(true, nullptr);
            }
          }()
        )),
        al_cons(true, xan_t15_gt(
          al_put(al_at_c<0>(gt), nm, std::vector<AlVal>{nm, xan_t15_strs(tps), assocs, methods, supers}),
          xan_t15_reg_methods(methods, nm, al_at_c<1>(gt)),
          al_at_c<2>(gt),
          al_at_c<3>(gt),
          al_at_c<4>(gt),
          al_at_c<5>(gt),
          xan_t15_reg_assocs(al_map_keys(assocs), nm, al_at_c<6>(gt)),
          al_at_c<7>(gt)
        ))
      );
    }()
  );
}

/// Names of a symbol list as strings.
// local
[[nodiscard]] AlVal xan_t15_strs(auto xs) {
  if (!al_is_pair(xs)) {
    return nullptr;
  } else {
    return al_cons(al_str(al_head(xs)), xan_t15_strs(al_tail(xs)));
  }
}

/// Parse a trait body into `(vec assocs methods supers)` (assocs: name -> bounds).
// local
[[nodiscard]] AlVal xan_t15_trait_body(auto ms, auto assocs, auto methods, auto supers, auto err) {
  if (!al_is_pair(ms)) {
    return al_cons(true, std::vector<AlVal>{assocs, al_reverse(methods), supers});
  } else if (xan_t15_is(al_head(ms), ":super")) {
    if (!al_is_pair(al_tail(ms))) {
      return al_cons(nullptr, "Trait error: :super needs a supertrait");
    } else {
      return xan_t15_trait_body(
        al_tail(al_tail(ms)),
        assocs,
        methods,
        xan_t15_super_list(al_head(al_tail(ms))),
        err
      );
    }
  } else if (al_is_pair(al_head(ms)) && xan_t15_is(al_head(al_head(ms)), ":type")) {
    const auto d = al_head(ms);
    if (!(al_is_pair(al_tail(d)) &&
      al_is_sym(al_head(al_tail(d))) &&
      (!al_is_null(al_head(al_tail(d)))))) {
      return al_cons(nullptr, "Trait error: malformed associated type");
    } else if (xan_t15_space_sym_p(al_head(al_tail(d)))) {
      return xan_t15_space_err(al_head(al_tail(d)));
    } else if (al_has(assocs, al_str(al_head(al_tail(d))))) {
      return al_cons(nullptr, al_cat("Trait error: associated type ", al_str(al_head(al_tail(d))), " declared twice"));
    } else {
      return xan_t15_trait_body(
        al_tail(ms),
        al_put(assocs, al_str(al_head(al_tail(d))), xan_t15_strs(al_tail(al_tail(d)))),
        methods,
        supers,
        err
      );
    }
  } else if (al_is_pair(al_head(ms)) &&
    al_is_sym(al_head(al_head(ms))) &&
    al_truthy(xan_proper_list_p(al_head(ms)))) {
    return xan_t15_trait_body(
      al_tail(ms),
      assocs,
      al_cons(xan_t15_parse_method(al_head(ms)), methods),
      supers,
      err
    );
  } else {
    return al_cons(nullptr, "Trait error: malformed trait entry");
  }
}

/// Normalize a `:super` spec to a list of `(Super tp ...)` forms.
// local
[[nodiscard]] AlVal xan_t15_super_list(auto sv) {
  if (al_is_pair(sv) && al_is_pair(al_head(sv))) {
    return sv;
  } else if (al_is_pair(sv)) {
    return al_list(sv);
  } else {
    return al_list(al_list(sv));
  }
}

/// Every method mentions every trait parameter outside projections and carries a non-reserved name.
// local
[[nodiscard]] AlVal xan_t15_chk_methods(auto ms, auto tps, auto assocs, std::string tn) {
  if (al_is_null(ms)) {
    return al_cons(true, nullptr);
  } else if (al_truthy(xan_t9c_reserved_name_p(al_sym(al_at_c<0>(al_head(ms)))))) {
    return al_cons(nullptr, al_cat("Trait error: method name ", al_at_c<0>(al_head(ms)), " is reserved"));
  } else {
    const auto miss = xan_t15_first_unmentioned(tps, al_head(ms), assocs);
    if (al_is_null(miss)) {
      return xan_t15_chk_methods(al_tail(ms), tps, assocs, tn);
    } else {
      return al_cons(nullptr, al_cat("Trait error: method ", al_at_c<0>(al_head(ms)), " of trait ", tn, " does not mention type parameter ", miss));
    }
  }
}

/// First trait parameter a method's signature never mentions.
// local
[[nodiscard]] AlVal xan_t15_first_unmentioned(auto tps, auto m, auto assocs) {
  if (al_is_null(tps)) {
    return nullptr;
  } else if (xan_t15_mentions_list_p(
      xan_t15_param_tys(al_at_c<1>(m), nullptr),
      al_str(al_head(tps)),
      assocs
    ) ||
    xan_t15_mentions_p(al_at_c<2>(m), al_str(al_head(tps)), assocs)) {
    return xan_t15_first_unmentioned(al_tail(tps), m, assocs);
  } else {
    return al_str(al_head(tps));
  }
}

/// Every supertrait argument is one of the declaring trait's parameters.
// local
[[nodiscard]] AlVal xan_t15_chk_supers(auto ss, auto tps, std::string tn) {
  if (al_is_null(ss)) {
    return al_cons(true, nullptr);
  } else if (!(al_is_pair(al_head(ss)) &&
    al_is_sym(al_head(al_head(ss))) &&
    xan_t15_all_in(al_tail(al_head(ss)), tps))) {
    return al_cons(nullptr, al_cat("Trait error: malformed supertrait of ", tn));
  } else {
    return xan_t15_chk_supers(al_tail(ss), tps, tn);
  }
}

/// True when every element of `xs` is a member of `ys`.
// local
[[nodiscard]] bool xan_t15_all_in(auto xs, auto ys) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_truthy(al_member(al_head(xs), ys))) {
    return xan_t15_all_in(al_tail(xs), ys);
  } else {
    return false;
  }
}

/// Register a trait's method names.
// local
[[nodiscard]] AlVal xan_t15_reg_methods(auto ms, std::string tn, auto mmap) {
  if (al_is_null(ms)) {
    return mmap;
  } else {
    return xan_t15_reg_methods(al_tail(ms), tn, al_put(mmap, al_at_c<0>(al_head(ms)), tn));
  }
}

/// First name already registered by another trait (methods and associated types share one namespace per kind).
// local
[[nodiscard]] AlVal xan_t15_name_clash(auto names, std::unordered_map<std::string, std::string> m) {
  if (al_is_null(names)) {
    return nullptr;
  } else if (al_has(m, al_head(names))) {
    return al_head(names);
  } else {
    return xan_t15_name_clash(al_tail(names), m);
  }
}

/// Method names of a method record list.
// local
[[nodiscard]] AlVal xan_t15_mnames(auto ms, auto acc) {
  if (al_is_null(ms)) {
    return al_reverse(acc);
  } else {
    return xan_t15_mnames(al_tail(ms), al_cons(al_at_c<0>(al_head(ms)), acc));
  }
}

/// Register a trait's associated type names.
// local
[[nodiscard]] AlVal xan_t15_reg_assocs(auto ks, std::string tn, auto amap) {
  if (al_is_null(ks)) {
    return amap;
  } else {
    return xan_t15_reg_assocs(al_tail(ks), tn, al_put(amap, al_head(ks), tn));
  }
}

/// Substitute type variables (a string-keyed map to types) in a type.
[[nodiscard]] AlVal xan_t15_tsubst(auto ty, auto bm) {
  if (al_is_sym(ty) && (!al_is_null(ty)) && al_has(bm, al_str(ty))) {
    return al_get(bm, al_str(ty));
  } else if (!al_is_pair(ty)) {
    return ty;
  } else if (al_eq(al_head(ty), al_sym("quote"))) {
    return ty;
  } else {
    return al_cons(xan_t15_tsubst(al_head(ty), bm), xan_t15_tsubst_list(al_tail(ty), bm));
  }
}

/// xan-t15-tsubst over a list.
// local
[[nodiscard]] AlVal xan_t15_tsubst_list(auto xs, auto bm) {
  if (!al_is_pair(xs)) {
    return xs;
  } else {
    return al_cons(xan_t15_tsubst(al_head(xs), bm), xan_t15_tsubst_list(al_tail(xs), bm));
  }
}

/// An imprecise inferred type that binds nothing and contradicts nothing (design 2.6.1).
// local
[[nodiscard]] bool xan_t15_wild_p(auto aty) {
  return (al_is_null(aty) || xan_t15_is(aty, "any") || al_eq(aty, int64_t{0}));
}

/// Checked matcher: match a declared type over `vars` against an inferred type, extending `bm`. Fails on a
/// constructor or arity mismatch or a conflicting binding; projections are skipped (matched after the rest).
[[nodiscard]] AlVal xan_t15_match(auto pty, auto aty, auto vars, auto bm, auto assocs) {
  if (xan_t15_wild_p(aty)) {
    return al_cons(true, bm);
  } else if (al_is_sym(pty) && (!al_is_null(pty)) && al_truthy(al_member(al_str(pty), vars))) {
    if (!(al_has(bm, al_str(pty)))) {
      return al_cons(true, al_put(bm, al_str(pty), aty));
    } else if (al_equal(xan_t15_tkey(al_get(bm, al_str(pty))), xan_t15_tkey(aty))) {
      return al_cons(true, bm);
    } else {
      return al_cons(nullptr, bm);
    }
  } else if (al_is_pair(pty) && al_is_sym(al_head(pty)) && al_has(assocs, al_str(al_head(pty)))) {
    return al_cons(true, bm);
  } else if (al_is_sym(pty) && (!al_is_null(pty)) && al_has(assocs, al_str(pty))) {
    return al_cons(true, bm);
  } else if (!al_is_pair(pty)) {
    return al_cons(al_equal(xan_t15_tkey(pty), xan_t15_tkey(aty)), bm);
  } else if (al_is_sym(aty) && xan_t15_is(aty, al_string_downcase(al_str(al_head(pty))))) {
    return al_cons(true, bm);
  } else if (!(al_is_pair(aty) &&
    al_truthy(xan_proper_list_p(aty)) &&
    al_eq(al_head(aty), al_head(pty)) &&
    (xan_proper_list_len(aty) == xan_proper_list_len(pty)))) {
    return al_cons(nullptr, bm);
  } else {
    return xan_t15_match_list(al_tail(pty), al_tail(aty), vars, bm, assocs);
  }
}

/// xan-t15-match over two equal-length lists.
// local
[[nodiscard]] AlVal xan_t15_match_list(auto ps, auto as, auto vars, auto bm, auto assocs) {
  if (!al_is_pair(ps)) {
    return al_cons(true, bm);
  } else {
    const auto r = xan_t15_match(al_head(ps), al_head(as), vars, bm, assocs);
    if (al_is_null(al_head(r))) {
      return r;
    } else {
      return xan_t15_match_list(al_tail(ps), al_tail(as), vars, al_tail(r), assocs);
    }
  }
}

/// Most normalization steps one top-level form may spend (design 2.6 step 7).
// local
[[nodiscard]] AlVal xan_t15_budget() {
  return int64_t{4096};
}

/// Normalize every projection in a concrete type through the instance table; returns `(cons ok ty-or-err)`.
/// Unresolvable projections fail closed; the step budget bounds cyclic bindings.
[[nodiscard]] AlVal xan_t15_norm(auto ty, auto gt, int64_t fuel) {
  if (fuel <= int64_t{0}) {
    return al_cons(nullptr, "Type error: trait resolution exceeded its work budget");
  } else if (!al_is_pair(ty)) {
    return al_cons(true, ty);
  } else if (al_eq(al_head(ty), al_sym("quote"))) {
    return al_cons(true, ty);
  } else {
    const auto args = xan_t15_norm_list(al_tail(ty), gt, al_fx_sub(fuel, int64_t{1}), nullptr);
    if (al_is_null(al_head(args))) {
      return args;
    } else if (al_is_sym(al_head(ty)) && al_has(al_at_c<6>(gt), al_str(al_head(ty)))) {
      const auto b = xan_t15_proj_binding(al_str(al_head(ty)), al_tail(args), gt);
      if (al_is_null(al_head(b))) {
        return b;
      } else {
        return xan_t15_norm(al_tail(b), gt, al_fx_sub(fuel, int64_t{8}));
      }
    } else {
      return al_cons(true, al_cons(al_head(ty), al_tail(args)));
    }
  }
}

/// xan-t15-norm over a list of types.
// local
[[nodiscard]] AlVal xan_t15_norm_list(auto xs, auto gt, int64_t fuel, auto acc) {
  if (!al_is_pair(xs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto r = xan_t15_norm(al_head(xs), gt, fuel);
    if (al_is_null(al_head(r))) {
      return r;
    } else {
      return xan_t15_norm_list(al_tail(xs), gt, fuel, al_cons(al_tail(r), acc));
    }
  }
}

/// The binding of associated type `a` at a concrete tuple, through the instance table.
// local
[[nodiscard]] AlVal xan_t15_proj_binding(std::string a, auto tuple, auto gt) {
  const auto tn = al_get(al_at_c<6>(gt), a);
  const auto inst = xan_t15_find_inst(tn, tuple, gt);
  if (al_is_null(inst)) {
    return al_cons(nullptr, al_cat("Type error: projection (", a, " ", xan_t15_tuple_text(tuple), ") has no impl"));
  } else {
    return al_cons(true, al_map_get_or(al_at_c<3>(inst), a, nullptr));
  }
}

/// Space-separated type keys of a tuple.
// local
[[nodiscard]] std::string xan_t15_tuple_text(auto tuple) {
  if (al_is_null(tuple)) {
    return "";
  } else if (al_is_null(al_tail(tuple))) {
    return xan_t15_tkey(al_head(tuple));
  } else {
    return al_cat(xan_t15_tkey(al_head(tuple)), " ", xan_t15_tuple_text(al_tail(tuple)));
  }
}

/// Instance of trait `tn` at an exact tuple, or nil.
[[nodiscard]] AlVal xan_t15_find_inst(std::string tn, auto tuple, auto gt) {
  return xan_t15_find_inst_loop(al_map_get_or(al_at_c<2>(gt), tn, nullptr), xan_t15_tkey(tuple));
}

/// Loop of xan-t15-find-inst.
// local
[[nodiscard]] AlVal xan_t15_find_inst_loop(auto is, std::string k) {
  if (al_is_null(is)) {
    return nullptr;
  } else if (al_equal(xan_t15_tkey(al_at_c<1>(al_head(is))), k)) {
    return al_head(is);
  } else {
    return xan_t15_find_inst_loop(al_tail(is), k);
  }
}

/// Split impl members into `(vec defs bindings)` (method name -> def form, associated type -> bound type).
// local
[[nodiscard]] AlVal xan_t15_impl_members(auto ms, auto defs, auto binds, std::string tn) {
  if (!al_is_pair(ms)) {
    return al_cons(true, std::vector<AlVal>{defs, binds});
  } else if (al_is_pair(al_head(ms)) &&
    al_truthy(xan_def_head_p(al_head(al_head(ms)))) &&
    al_is_pair(al_tail(al_head(ms))) &&
    al_is_sym(al_head(al_tail(al_head(ms))))) {
    const auto mn = al_string_downcase(al_str(al_head(al_tail(al_head(ms)))));
    if (al_has(defs, mn)) {
      return al_cons(nullptr, al_cat("Impl error: method ", mn, " defined twice in an impl of ", tn));
    } else {
      return xan_t15_impl_members(al_tail(ms), al_put(defs, mn, al_head(ms)), binds, tn);
    }
  } else if (al_is_pair(al_head(ms)) &&
    xan_t15_is(al_head(al_head(ms)), ":type") &&
    (xan_proper_list_len(al_head(ms)) == int64_t{3}) &&
    al_is_sym(al_head(al_tail(al_head(ms))))) {
    const auto an = al_str(al_head(al_tail(al_head(ms))));
    if (al_has(binds, an)) {
      return al_cons(nullptr, al_cat("Impl error: associated type ", an, " bound twice in an impl of ", tn));
    } else {
      return xan_t15_impl_members(
        al_tail(ms),
        defs,
        al_put(binds, an, al_nth(int64_t{2}, al_head(ms))),
        tn
      );
    }
  } else {
    return al_cons(nullptr, al_cat("Impl error: malformed impl member in an impl of ", tn));
  }
}

/// Every method is defined or defaulted, every defined name is a method, and every associated type is bound once.
// local
[[nodiscard]] AlVal xan_t15_chk_impl(auto tr, auto defs, auto binds, std::string what) {
  const auto missing = xan_t15_missing_method(al_at_c<3>(tr), defs);
  const auto unknown = xan_t15_unknown_key(al_map_keys(defs), xan_t15_method_names(al_at_c<3>(tr), AlMap{}));
  const auto unbound = xan_t15_unknown_key(al_map_keys(al_at_c<2>(tr)), binds);
  const auto stray = xan_t15_unknown_key(al_map_keys(binds), al_at_c<2>(tr));
  if (!al_is_null(missing)) {
    return al_cons(nullptr, al_cat("Impl error: impl of trait ", al_at_c<0>(tr), " for ", what, " does not define method ", missing));
  } else if (!al_is_null(unknown)) {
    return al_cons(nullptr, al_cat("Impl error: ", unknown, " is not a method of trait ", al_at_c<0>(tr)));
  } else if (!al_is_null(unbound)) {
    return al_cons(nullptr, al_cat("Impl error: impl of trait ", al_at_c<0>(tr), " for ", what, " does not bind associated type ", unbound));
  } else if (!al_is_null(stray)) {
    return al_cons(nullptr, al_cat("Impl error: ", stray, " is not an associated type of trait ", al_at_c<0>(tr)));
  } else {
    return al_cons(true, nullptr);
  }
}

/// First method with neither an impl definition nor a default.
// local
[[nodiscard]] AlVal xan_t15_missing_method(auto ms, auto defs) {
  if (al_is_null(ms)) {
    return nullptr;
  } else if (al_has(defs, al_at_c<0>(al_head(ms))) || (!al_is_null(al_at_c<4>(al_head(ms))))) {
    return xan_t15_missing_method(al_tail(ms), defs);
  } else {
    return al_at_c<0>(al_head(ms));
  }
}

/// Method names as a set.
// local
[[nodiscard]] AlVal xan_t15_method_names(auto ms, auto acc) {
  if (al_is_null(ms)) {
    return acc;
  } else {
    return xan_t15_method_names(al_tail(ms), al_put(acc, al_at_c<0>(al_head(ms)), true));
  }
}

/// First key absent from a map.
// local
[[nodiscard]] AlVal xan_t15_unknown_key(auto ks, auto m) {
  if (al_is_null(ks)) {
    return nullptr;
  } else if (al_has(m, al_head(ks))) {
    return xan_t15_unknown_key(al_tail(ks), m);
  } else {
    return al_head(ks);
  }
}

/// An impl target: a non-space type name or a symbol-headed type, never a structural record.
// local
[[nodiscard]] AlVal xan_t15_target_bad(auto ts) {
  if (!al_is_pair(ts)) {
    return nullptr;
  } else if (xan_t15_space_sym_p(al_head(ts))) {
    return al_cat("Type error: type name |", al_str(al_head(ts)), "| is reserved: names may not start with a space");
  } else if (xan_t15_rec_form_p(al_head(ts))) {
    return "Impl error: a structural record type cannot be an impl target; wrap it in a struct";
  } else if (!((al_is_sym(al_head(ts)) && (!al_is_null(al_head(ts))) && (!xan_t15_kw_p(al_head(ts)))) ||
    (al_is_pair(al_head(ts)) &&
      al_truthy(xan_proper_list_p(al_head(ts))) &&
      al_is_sym(al_head(al_head(ts)))))) {
    return "Impl error: malformed impl target";
  } else {
    return xan_t15_target_bad(al_tail(ts));
  }
}

/// Collect one concrete impl of a Wave-T15 trait as an instance.
// local
[[nodiscard]] AlVal xan_t15_add_cimpl(auto f, auto gt) {
  const auto tn = al_string_downcase(al_str(al_head(al_head(al_tail(f)))));
  const auto tr = al_get(al_at_c<0>(gt), tn);
  const auto tuple = al_tail(al_head(al_tail(f)));
  if (!(xan_proper_list_len(tuple) == xan_proper_list_len(al_at_c<1>(tr)))) {
    return al_cons(nullptr, al_cat("Type error: trait ", tn, " expects ", al_str(xan_proper_list_len(al_at_c<1>(tr))), " type arguments, got ", al_str(xan_proper_list_len(tuple))));
  } else if (!al_is_null(xan_t15_target_bad(tuple))) {
    return al_cons(nullptr, xan_t15_target_bad(tuple));
  } else {
    return xan_let_ok(
      (mb(xan_t15_impl_members(al_tail(al_tail(f)), AlMap{}, AlMap{}, tn)))(_c(xan_t15_chk_impl(tr, al_at_c<0>(mb), al_at_c<1>(mb), xan_t15_tuple_text(tuple)))),
      al_cons(true, xan_t15_gt(
        al_at_c<0>(gt),
        al_at_c<1>(gt),
        al_put(al_at_c<2>(gt), tn, xan_append_fast(
          al_map_get_or(al_at_c<2>(gt), tn, nullptr),
          al_list(std::vector<AlVal>{tn, tuple, al_at_c<0>(mb), al_at_c<1>(mb), al_sym("concrete")})
        )),
        al_at_c<3>(gt),
        al_at_c<4>(gt),
        al_at_c<5>(gt),
        al_at_c<6>(gt),
        al_at_c<7>(gt)
      ))
    );
  }
}

/// Variables of a parameterized impl's declarations, with their single-parameter bounds: `((var bound ...) ...)`.
// local
[[nodiscard]] AlVal xan_t15_pdecls(auto ds, auto acc) {
  if (!al_is_pair(ds)) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(ds))) {
    return xan_t15_pdecls(al_tail(ds), al_cons(xan_t15_strs(al_head(ds)), acc));
  } else {
    return xan_t15_pdecls(al_tail(ds), al_cons(al_list(al_str(al_head(ds))), acc));
  }
}

/// Every impl variable occurring in a pattern list, in order (so repeats are visible).
// local
[[nodiscard]] AlVal xan_t15_pat_vars(auto ps, auto vars, auto acc) {
  if (!al_is_pair(ps)) {
    return acc;
  } else if (al_is_sym(al_head(ps)) &&
    (!al_is_null(al_head(ps))) &&
    al_truthy(al_member(al_str(al_head(ps)), vars))) {
    return xan_t15_pat_vars(al_tail(ps), vars, al_cons(al_str(al_head(ps)), acc));
  } else if (al_is_pair(al_head(ps))) {
    return xan_t15_pat_vars(al_tail(ps), vars, xan_t15_pat_vars(al_tail(al_head(ps)), vars, acc));
  } else {
    return xan_t15_pat_vars(al_tail(ps), vars, acc);
  }
}

/// First repeated element of a list.
// local
[[nodiscard]] AlVal xan_t15_first_dup(auto xs, std::unordered_map<std::string, bool> seen) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_has(seen, al_head(xs))) {
    return al_head(xs);
  } else {
    return xan_t15_first_dup(al_tail(xs), al_put(seen, al_head(xs), true));
  }
}

/// True when some pattern position is not a bare impl variable.
// local
[[nodiscard]] bool xan_t15_anchored_p(auto ps, auto vars) {
  if (!al_is_pair(ps)) {
    return false;
  } else if (al_is_sym(al_head(ps)) && al_truthy(al_member(al_str(al_head(ps)), vars))) {
    return xan_t15_anchored_p(al_tail(ps), vars);
  } else {
    return true;
  }
}

/// Collect one parameterized impl of a Wave-T15 trait: linear anchored patterns over its declared variables.
// local
[[nodiscard]] AlVal xan_t15_add_pimpl(auto f, auto gt) {
  const auto head = al_nth(int64_t{2}, f);
  const auto tn = al_string_downcase(al_str(al_head(head)));
  const auto tr = al_get(al_at_c<0>(gt), tn);
  const auto decls = xan_t15_pdecls(al_head(al_tail(f)), nullptr);
  const auto vars = xan_t15_map_car(decls);
  const auto pats = al_tail(head);
  return xan_let_ok(
    (_v(xan_t15_chk_tvars(xan_t15_syms(vars), {}, al_cat("an impl of ", tn))))(mb(xan_t15_impl_members(xan_t15_dropn(f, int64_t{3}), AlMap{}, AlMap{}, tn))),
    [&]() -> AlVal {
      if (!(xan_proper_list_len(pats) == xan_proper_list_len(al_at_c<1>(tr)))) {
        return al_cons(nullptr, al_cat("Type error: trait ", tn, " expects ", al_str(xan_proper_list_len(al_at_c<1>(tr))), " type arguments, got ", al_str(xan_proper_list_len(pats))));
      } else if (!al_is_null(xan_t15_target_bad(pats))) {
        return al_cons(nullptr, xan_t15_target_bad(pats));
      } else if (!(al_is_null(xan_t15_first_dup(xan_t15_pat_vars(pats, vars, nullptr), {})))) {
        return al_cons(nullptr, al_cat("Impl error: impl variable ", xan_t15_first_dup(xan_t15_pat_vars(pats, vars, nullptr), {}), " occurs twice in the target of trait ", tn));
      } else if (!(xan_t15_anchored_p(pats, vars))) {
        return al_cons(nullptr, al_cat("Impl error: impl of ", tn, " must anchor at least one position"));
      } else {
        return xan_let_ok(
          (_c(xan_t15_chk_impl(tr, al_at_c<0>(mb), al_at_c<1>(mb), xan_t15_tuple_text(pats))))(),
          al_cons(true, xan_t15_gt(
            al_at_c<0>(gt),
            al_at_c<1>(gt),
            al_at_c<2>(gt),
            al_put(al_at_c<3>(gt), tn, al_cons(std::vector<AlVal>{tn, decls, pats, al_at_c<0>(mb), al_at_c<1>(mb)}, al_map_get_or(al_at_c<3>(gt), tn, nullptr))),
            al_at_c<4>(gt),
            al_at_c<5>(gt),
            al_at_c<6>(gt),
            al_at_c<7>(gt)
          ))
        );
      }
    }()
  );
}

/// First elements of a list of lists.
// local
[[nodiscard]] AlVal xan_t15_map_car(auto xs) {
  if (!al_is_pair(xs)) {
    return nullptr;
  } else {
    return al_cons(al_head(al_head(xs)), xan_t15_map_car(al_tail(xs)));
  }
}

/// Strings as symbols.
// local
[[nodiscard]] AlVal xan_t15_syms(auto xs) {
  if (!al_is_pair(xs)) {
    return nullptr;
  } else {
    return al_cons(al_sym(al_head(xs)), xan_t15_syms(al_tail(xs)));
  }
}

/// Instantiate a parameterized impl at a concrete tuple when its patterns match and its variable bounds hold.
// local
[[nodiscard]] AlVal xan_t15_pimpl_try(auto pi, auto tuple, auto gt) {
  const auto vars = xan_t15_map_car(al_at_c<1>(pi));
  const auto m = xan_t15_match_list(al_at_c<2>(pi), tuple, vars, AlMap{}, AlMap{});
  if (al_is_null(al_head(m)) ||
    (!(xan_t15_all_bound(vars, al_tail(m)))) ||
    (!(xan_t15_bounds_ok(al_at_c<1>(pi), al_tail(m), gt)))) {
    return nullptr;
  } else {
    return std::vector<AlVal>{
      al_at_c<0>(pi),
      tuple,
      xan_t15_subst_defs(al_map_keys(al_at_c<3>(pi)), al_at_c<3>(pi), al_tail(m), AlMap{}),
      xan_t15_subst_binds(al_map_keys(al_at_c<4>(pi)), al_at_c<4>(pi), al_tail(m), AlMap{}),
      al_sym("param"),
    };
  }
}

/// True when every variable is bound.
// local
[[nodiscard]] bool xan_t15_all_bound(auto vars, auto bm) {
  if (al_is_null(vars)) {
    return true;
  } else if (al_has(bm, al_head(vars))) {
    return xan_t15_all_bound(al_tail(vars), bm);
  } else {
    return false;
  }
}

/// Single-parameter bounds of impl variables, checked against legacy impls and Wave-T15 instances.
// local
[[nodiscard]] bool xan_t15_bounds_ok(auto decls, auto bm, auto gt) {
  if (al_is_null(decls)) {
    return true;
  } else if (xan_t15_has_all(al_tail(al_head(decls)), al_get(bm, al_head(al_head(decls))), gt)) {
    return xan_t15_bounds_ok(al_tail(decls), bm, gt);
  } else {
    return false;
  }
}

/// True when a type implements every listed single-parameter trait.
// local
[[nodiscard]] bool xan_t15_has_all(auto trs, auto ty, auto gt) {
  if (al_is_null(trs)) {
    return true;
  } else if (xan_t15_has_impl1(al_head(trs), ty, gt)) {
    return xan_t15_has_all(al_tail(trs), ty, gt);
  } else {
    return false;
  }
}

/// True when a type implements a single-parameter trait: a legacy concrete impl or a Wave-T15 instance. A legacy
/// parameterized impl never counts here (its element bounds are not re-checked), so such a bound fails closed.
[[nodiscard]] bool xan_t15_has_impl1(std::string tn, auto ty, auto gt) {
  return ((!(al_is_null(al_member(xan_t15_tkey(ty), al_map_get_or(al_at_c<5>(gt), tn, nullptr))))) ||
    (!(al_is_null(xan_t15_find_inst(tn, al_list(ty), gt)))));
}

/// Substitute impl variables in the parameter and return annotations of every member def.
// local
[[nodiscard]] AlVal xan_t15_subst_defs(auto ks, auto defs, auto bm, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    return xan_t15_subst_defs(
      al_tail(ks),
      defs,
      bm,
      al_put(acc, al_head(ks), xan_t15_subst_def(al_get(defs, al_head(ks)), bm))
    );
  }
}

/// Substitute impl variables in the bound types of associated types.
// local
[[nodiscard]] AlVal xan_t15_subst_binds(auto ks, auto binds, auto bm, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    return xan_t15_subst_binds(
      al_tail(ks),
      binds,
      bm,
      al_put(acc, al_head(ks), xan_t15_tsubst(al_get(binds, al_head(ks)), bm))
    );
  }
}

/// Substitute type variables in a def's annotations (value symbols of the same spelling are untouched).
[[nodiscard]] AlVal xan_t15_subst_def(auto d, auto bm) {
  return xan_t15_map_annots(
    d,
    [=](auto ty) -> AlVal {
      return xan_t15_tsubst(ty, bm);
    }
  );
}

/// Apply a type function to every annotation of a def: parameter types, the return type, typed let binders and
/// lambda parameters and returns in the body.
[[nodiscard]] AlVal xan_t15_map_annots(auto d, auto fn) {
  const auto sp = xan_t15_split_tail(al_tail(al_tail(al_tail(d))));
  return xan_append_fast(
    al_list(al_head(d), al_head(al_tail(d)), xan_t15_ma_params(al_nth(int64_t{2}, d), fn)),
    xan_append_fast(
      xan_t15_ma_prefix(al_head(sp), fn),
      xan_t15_ma_body_list(al_tail(sp), fn)
    )
  );
}

/// Map the `-> R` part of a def prefix.
// local
[[nodiscard]] AlVal xan_t15_ma_prefix(auto pre, auto fn) {
  if (al_is_pair(pre) && al_truthy(xan_arrow_sym_p(al_head(pre))) && al_is_pair(al_tail(pre))) {
    return al_cons(al_head(pre), al_cons(fn(al_head(al_tail(pre))), al_tail(al_tail(pre))));
  } else {
    return pre;
  }
}

/// Map the types of a parameter list.
// local
[[nodiscard]] AlVal xan_t15_ma_params(auto ps, auto fn) {
  if (!al_is_pair(ps)) {
    return ps;
  } else if (al_is_pair(al_head(ps)) && al_is_pair(al_tail(al_head(ps)))) {
    return al_cons(al_cons(al_head(al_head(ps)), al_cons(fn(al_head(al_tail(al_head(ps)))), al_tail(al_tail(al_head(ps))))), xan_t15_ma_params(al_tail(ps), fn));
  } else {
    return al_cons(al_head(ps), xan_t15_ma_params(al_tail(ps), fn));
  }
}

/// Map the annotations of a list of body forms.
// local
[[nodiscard]] AlVal xan_t15_ma_body_list(auto xs, auto fn) {
  if (!al_is_pair(xs)) {
    return xs;
  } else {
    return al_cons(xan_t15_ma_body(al_head(xs), fn), xan_t15_ma_body_list(al_tail(xs), fn));
  }
}

/// Map the annotations of one body form.
// local
[[nodiscard]] AlVal xan_t15_ma_body(auto e, auto fn) {
  if (!(al_is_pair(e) && al_truthy(xan_proper_list_p(e)))) {
    return e;
  } else if (al_eq(al_head(e), al_sym("quote"))) {
    return e;
  } else if (al_truthy(al_member(al_head(e), sexp(al_sym("let"), al_sym("let*")))) &&
    al_is_pair(al_tail(e)) &&
    al_truthy(xan_proper_list_p(al_head(al_tail(e))))) {
    return al_cons(al_head(e), al_cons(xan_t15_ma_binders(al_head(al_tail(e)), fn), xan_t15_ma_body_list(al_tail(al_tail(e)), fn)));
  } else if (al_eq(al_head(e), al_sym("lambda")) &&
    al_is_pair(al_tail(e)) &&
    al_truthy(xan_proper_list_p(al_head(al_tail(e))))) {
    return al_cons(al_sym("lambda"), al_cons(xan_t15_ma_params(al_head(al_tail(e)), fn), [&]() -> AlVal {
      if (al_is_pair(al_tail(al_tail(e))) &&
        al_truthy(xan_arrow_sym_p(al_nth(int64_t{2}, e))) &&
        al_is_pair(al_tail(al_tail(al_tail(e))))) {
        return al_cons(al_nth(int64_t{2}, e), al_cons(fn(al_nth(int64_t{3}, e)), xan_t15_ma_body_list(al_tail(al_tail(al_tail(al_tail(e)))), fn)));
      } else {
        return xan_t15_ma_body_list(al_tail(al_tail(e)), fn);
      }
    }()));
  } else {
    return al_cons(al_head(e), xan_t15_ma_body_list(al_tail(e), fn));
  }
}

/// Map typed let binders.
// local
[[nodiscard]] AlVal xan_t15_ma_binders(auto bs, auto fn) {
  if (!al_is_pair(bs)) {
    return bs;
  } else if (al_is_pair(al_head(bs)) &&
    al_is_pair(al_head(al_head(bs))) &&
    al_is_pair(al_tail(al_head(al_head(bs))))) {
    return al_cons(al_cons(al_list(al_head(al_head(al_head(bs))), fn(al_head(al_tail(al_head(al_head(bs)))))), xan_t15_ma_body_list(al_tail(al_head(bs)), fn)), xan_t15_ma_binders(al_tail(bs), fn));
  } else {
    return al_cons(xan_t15_ma_body_list(al_head(bs), fn), xan_t15_ma_binders(al_tail(bs), fn));
  }
}

/// Two impl target positions unify (a bare impl variable unifies with anything).
// local
[[nodiscard]] bool xan_t15_unify_pos(auto p, auto q, auto vp, auto vq) {
  if (al_is_sym(p) && (!al_is_null(p)) && al_truthy(al_member(al_str(p), vp))) {
    return true;
  } else if (al_is_sym(q) && (!al_is_null(q)) && al_truthy(al_member(al_str(q), vq))) {
    return true;
  } else if (al_is_pair(p) &&
    al_is_pair(q) &&
    al_eq(al_head(p), al_head(q)) &&
    (xan_proper_list_len(p) == xan_proper_list_len(q))) {
    return xan_t15_unify_list(al_tail(p), al_tail(q), vp, vq);
  } else {
    return al_equal(xan_t15_tkey(p), xan_t15_tkey(q));
  }
}

/// xan-t15-unify-pos over two equal-length position lists.
// local
[[nodiscard]] bool xan_t15_unify_list(auto ps, auto qs, auto vp, auto vq) {
  if (!al_is_pair(ps)) {
    return true;
  } else if (xan_t15_unify_pos(al_head(ps), al_head(qs), vp, vq)) {
    return xan_t15_unify_list(al_tail(ps), al_tail(qs), vp, vq);
  } else {
    return false;
  }
}

/// Coherence (design 2.5): no two impls of one trait may have unifying target tuples.
// local
[[nodiscard]] AlVal xan_t15_chk_overlap(auto tns, auto gt) {
  if (al_is_null(tns)) {
    return al_cons(true, nullptr);
  } else {
    const auto tn = al_head(tns);
    const auto pats = xan_append_fast(
      xan_t15_inst_pats(al_map_get_or(al_at_c<2>(gt), tn, nullptr), nullptr),
      xan_t15_pimpl_pats(al_map_get_or(al_at_c<3>(gt), tn, nullptr), nullptr)
    );
    const auto bad = xan_t15_first_overlap(pats);
    if (al_is_null(bad)) {
      return xan_t15_chk_overlap(al_tail(tns), gt);
    } else {
      return al_cons(nullptr, al_cat("Impl error: overlapping impls of trait ", tn, " for ", bad));
    }
  }
}

/// Concrete impl targets as `(tuple . vars)` (instances made from parameterized impls are covered by their pattern).
// local
[[nodiscard]] AlVal xan_t15_inst_pats(auto is, auto acc) {
  if (al_is_null(is)) {
    return acc;
  } else if (al_eq(al_at_c<4>(al_head(is)), al_sym("concrete"))) {
    return xan_t15_inst_pats(al_tail(is), al_cons(al_cons(al_at_c<1>(al_head(is)), nullptr), acc));
  } else {
    return xan_t15_inst_pats(al_tail(is), acc);
  }
}

/// Parameterized impl targets as `(patterns . vars)`.
// local
[[nodiscard]] AlVal xan_t15_pimpl_pats(auto ps, auto acc) {
  if (al_is_null(ps)) {
    return acc;
  } else {
    return xan_t15_pimpl_pats(
      al_tail(ps),
      al_cons(al_cons(al_at_c<2>(al_head(ps)), xan_t15_map_car(al_at_c<1>(al_head(ps)))), acc)
    );
  }
}

/// First overlapping pair, described as `<t1> and <t2>`.
// local
[[nodiscard]] AlVal xan_t15_first_overlap(auto pats) {
  if (al_is_null(pats)) {
    return nullptr;
  } else {
    const auto hit = xan_t15_overlap_with(al_head(pats), al_tail(pats));
    if (al_is_null(hit)) {
      return xan_t15_first_overlap(al_tail(pats));
    } else {
      return hit;
    }
  }
}

/// Overlap of one target with any later one.
// local
[[nodiscard]] AlVal xan_t15_overlap_with(auto p, auto qs) {
  if (al_is_null(qs)) {
    return nullptr;
  } else if (xan_t15_unify_list(al_head(p), al_head(al_head(qs)), al_tail(p), al_tail(al_head(qs)))) {
    return al_cat("(", xan_t15_tuple_text(al_head(p)), ") and (", xan_t15_tuple_text(al_head(al_head(qs))), ")");
  } else {
    return xan_t15_overlap_with(p, al_tail(qs));
  }
}

/// A bound associated type must be a modelled type: no function types, no uniqueness and no unresolved projection.
// local
[[nodiscard]] bool xan_t15_modelled_ty_p(auto ty) {
  if (al_is_sym(ty)) {
    return (!(al_truthy(xan_sym_bang_p(ty)) || xan_t15_is(ty, "fn")));
  } else if (!(al_is_pair(ty) && al_truthy(xan_proper_list_p(ty)) && al_is_sym(al_head(ty)))) {
    return false;
  } else if (xan_t15_is(al_head(ty), "fn") ||
    al_truthy(xan_sym_bang_p(al_head(ty))) ||
    al_eq(al_head(ty), al_sym("quote"))) {
    return false;
  } else {
    return xan_t15_modelled_list_p(al_tail(ty));
  }
}

/// xan-t15-modelled-ty-p over type arguments.
// local
[[nodiscard]] bool xan_t15_modelled_list_p(auto xs) {
  if (!al_is_pair(xs)) {
    return true;
  } else if (xan_t15_modelled_ty_p(al_head(xs))) {
    return xan_t15_modelled_list_p(al_tail(xs));
  } else {
    return false;
  }
}

/// Per-instance checks: supertrait obligations (through their index maps) and associated type bindings (normalized,
/// modelled and meeting their declared bounds).
// local
[[nodiscard]] AlVal xan_t15_chk_insts(auto is, auto gt) {
  if (al_is_null(is)) {
    return al_cons(true, nullptr);
  } else {
    const auto inst = al_head(is);
    const auto tr = al_get(al_at_c<0>(gt), al_at_c<0>(inst));
    return xan_let_ok(
      (_s(xan_t15_chk_inst_supers(al_at_c<4>(tr), tr, inst, gt)))(_b(xan_t15_chk_inst_binds(al_map_keys(al_at_c<2>(tr)), tr, inst, gt))),
      xan_t15_chk_insts(al_tail(is), gt)
    );
  }
}

/// Supertrait obligations of one instance.
// local
[[nodiscard]] AlVal xan_t15_chk_inst_supers(auto ss, auto tr, auto inst, auto gt) {
  if (al_is_null(ss)) {
    return al_cons(true, nullptr);
  } else {
    const auto sup = al_string_downcase(al_str(al_head(al_head(ss))));
    const auto bm = xan_t15_zip_map(al_at_c<1>(tr), al_at_c<1>(inst), AlMap{});
    const auto tup = xan_t15_tsubst_list(al_tail(al_head(ss)), bm);
    const auto ok = al_if(al_has(al_at_c<0>(gt), sup), [&]() { return (!(al_is_null(xan_t15_find_inst(sup, tup, gt)))); }, [&]() { return ((xan_proper_list_len(tup) == int64_t{1}) && xan_t15_has_impl1(sup, al_head(tup), gt)); });
    if (al_truthy(ok)) {
      return xan_t15_chk_inst_supers(al_tail(ss), tr, inst, gt);
    } else {
      return al_cons(nullptr, al_cat("Type error: types (", xan_t15_tuple_text(tup), ") do not implement trait ", sup, " required by the impl of ", al_at_c<0>(tr), " for (", xan_t15_tuple_text(al_at_c<1>(inst)), ")"));
    }
  }
}

/// Map from names to values, pairwise.
[[nodiscard]] AlVal xan_t15_zip_map(auto ks, auto vs, auto acc) {
  if ((!al_is_pair(ks)) || (!al_is_pair(vs))) {
    return acc;
  } else {
    return xan_t15_zip_map(al_tail(ks), al_tail(vs), al_put(acc, al_head(ks), al_head(vs)));
  }
}

/// Associated type bindings of one instance.
// local
[[nodiscard]] AlVal xan_t15_chk_inst_binds(auto as, auto tr, auto inst, auto gt) {
  if (al_is_null(as)) {
    return al_cons(true, nullptr);
  } else {
    const auto a = al_head(as);
    const auto n = xan_t15_norm(al_map_get_or(al_at_c<3>(inst), a, nullptr), gt, xan_t15_budget());
    if (al_is_null(al_head(n))) {
      return n;
    } else if (!xan_t15_modelled_ty_p(al_tail(n))) {
      return al_cons(nullptr, al_cat("Unmodelled associated type binding: ", a, " = ", xan_t15_tkey(al_tail(n)), " in the impl of ", al_at_c<0>(tr), " for (", xan_t15_tuple_text(al_at_c<1>(inst)), ")"));
    } else if (!(xan_t15_has_all(al_get(al_at_c<2>(tr), a), al_tail(n), gt))) {
      return al_cons(nullptr, al_cat("Type error: associated type ", a, " = ", xan_t15_tkey(al_tail(n)), " does not meet its bounds"));
    } else {
      return xan_t15_chk_inst_binds(al_tail(as), tr, inst, gt);
    }
  }
}

/// Split a generic header tail at `:where` into `(cons pre post)`; `post` is `'none` without `:where`.
// local
[[nodiscard]] AlVal xan_t15_split_where(auto xs, auto acc) {
  if (!al_is_pair(xs)) {
    return al_cons(al_reverse(acc), al_sym("none"));
  } else if (al_eq(al_head(xs), al_sym(":where"))) {
    return al_cons(al_reverse(acc), al_tail(xs));
  } else {
    return xan_t15_split_where(al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Variables and shorthand constraints of a header's pre-`:where` part: `(cons vars constraints)`.
// local
[[nodiscard]] AlVal xan_t15_pre_vars(auto ps, auto vars, auto cs) {
  if (!al_is_pair(ps)) {
    return al_cons(al_reverse(vars), al_reverse(cs));
  } else if (al_is_pair(al_head(ps)) && al_is_sym(al_head(al_head(ps)))) {
    return xan_t15_pre_vars(
      al_tail(ps),
      al_cons(al_str(al_head(al_head(ps))), vars),
      xan_t15_shorthand(al_tail(al_head(ps)), al_head(al_head(ps)), cs)
    );
  } else if (al_is_sym(al_head(ps)) &&
    (!al_is_null(al_head(ps))) &&
    (!al_truthy(xan_sym_bang_p(al_head(ps)))) &&
    (!al_is_int(al_head(ps)))) {
    return xan_t15_pre_vars(al_tail(ps), al_cons(al_str(al_head(ps)), vars), cs);
  } else {
    return xan_t15_pre_vars(al_tail(ps), vars, cs);
  }
}

/// `(a Ord Eq)` means `(Ord a) (Eq a)`.
// local
[[nodiscard]] AlVal xan_t15_shorthand(auto trs, auto v, auto cs) {
  if (!al_is_pair(trs)) {
    return cs;
  } else {
    return xan_t15_shorthand(al_tail(trs), v, al_cons(al_list(al_head(trs), v), cs));
  }
}

/// True when a header (shorthand or `:where`) involves a Wave-T15 trait, so the generic is monomorphized here.
// local
[[nodiscard]] bool xan_t15_gen_p(auto hdr, auto gt) {
  return (al_is_pair(hdr) &&
    al_truthy(xan_proper_list_p(hdr)) &&
    al_truthy([&]() -> AlVal {
      const auto sw = xan_t15_split_where(al_tail(hdr), nullptr);
      return ((!(al_eq(al_tail(sw), al_sym("none")))) ||
        xan_t15_cs_t15_p(al_tail(xan_t15_pre_vars(al_head(sw), nullptr, nullptr)), gt));
    }()));
}

/// True when some constraint names a Wave-T15 trait.
// local
[[nodiscard]] bool xan_t15_cs_t15_p(auto cs, auto gt) {
  if (!al_is_pair(cs)) {
    return false;
  } else if (al_is_pair(al_head(cs)) &&
    al_is_sym(al_head(al_head(cs))) &&
    al_has(al_at_c<0>(gt), al_string_downcase(al_str(al_head(al_head(cs)))))) {
    return true;
  } else {
    return xan_t15_cs_t15_p(al_tail(cs), gt);
  }
}

/// True when every constraint is a single-parameter legacy trait over a header variable (left to Wave-T9C).
// local
[[nodiscard]] bool xan_t15_legacy_only_p(auto cs, auto vars, auto gt) {
  if (!al_is_pair(cs)) {
    return true;
  } else if (al_is_pair(al_head(cs)) &&
    (xan_proper_list_len(al_head(cs)) == int64_t{2}) &&
    al_is_sym(al_head(al_head(cs))) &&
    (!(al_eq(al_head(al_head(cs)), al_sym("=")))) &&
    (!(al_has(al_at_c<0>(gt), al_string_downcase(al_str(al_head(al_head(cs))))))) &&
    al_is_sym(al_head(al_tail(al_head(cs)))) &&
    al_truthy(al_member(al_str(al_head(al_tail(al_head(cs)))), vars))) {
    return xan_t15_legacy_only_p(al_tail(cs), vars, gt);
  } else {
    return false;
  }
}

/// Rewrite a legacy-only `:where` header into the Wave-T9C shorthand `(f (a Ord Eq) ...)`.
// local
[[nodiscard]] AlVal xan_t15_to_shorthand(auto hdr, auto cs) {
  return al_cons(al_head(hdr), xan_t15_shorthand_params(al_head(xan_t15_split_where(al_tail(hdr), nullptr)), cs));
}

/// Attach every constraint on a variable to its header entry.
// local
[[nodiscard]] AlVal xan_t15_shorthand_params(auto ps, auto cs) {
  if (!al_is_pair(ps)) {
    return nullptr;
  } else {
    const auto p = al_head(ps);
    const auto v = al_if(al_is_pair(p), [&]() { return al_head(p); }, [&]() { return p; });
    const auto old = al_if(al_is_pair(p), [&]() { return al_tail(p); }, [&]() { return nullptr; });
    const auto more = xan_t15_traits_on(v, cs);
    return al_cons(al_if((al_is_null(old) && al_is_null(more)), [&]() { return p; }, [&]() { return al_cons(v, xan_append_fast(old, more)); }), xan_t15_shorthand_params(al_tail(ps), cs));
  }
}

/// Trait names constraining one variable.
// local
[[nodiscard]] AlVal xan_t15_traits_on(auto v, auto cs) {
  if (!al_is_pair(cs)) {
    return nullptr;
  } else if (al_is_pair(al_head(cs)) && al_eq(al_head(al_tail(al_head(cs))), v)) {
    return al_cons(al_head(al_head(cs)), xan_t15_traits_on(v, al_tail(cs)));
  } else {
    return xan_t15_traits_on(v, al_tail(cs));
  }
}

/// Validate every constraint: known trait at its arity, or an equality over a projection; an empty `:where` and
/// malformed entries are rejected.
// local
[[nodiscard]] AlVal xan_t15_chk_cs(auto cs, auto gt, std::string g) {
  if (al_is_null(cs)) {
    return al_cons(true, nullptr);
  } else if (!(al_is_pair(al_head(cs)) &&
    al_truthy(xan_proper_list_p(al_head(cs))) &&
    al_is_sym(al_head(al_head(cs))))) {
    return al_cons(nullptr, al_cat("Type error: malformed constraint in ", g));
  } else if (al_eq(al_head(al_head(cs)), al_sym("="))) {
    if ((xan_proper_list_len(al_head(cs)) == int64_t{3}) &&
      al_is_pair(al_head(al_tail(al_head(cs)))) &&
      al_is_sym(al_head(al_head(al_tail(al_head(cs))))) &&
      al_has(al_at_c<6>(gt), al_str(al_head(al_head(al_tail(al_head(cs))))))) {
      return xan_t15_chk_cs(al_tail(cs), gt, g);
    } else {
      return al_cons(nullptr, al_cat("Type error: malformed equality constraint in ", g));
    }
  } else if (al_has(al_at_c<0>(gt), al_string_downcase(al_str(al_head(al_head(cs)))))) {
    const auto n = xan_proper_list_len(al_at_c<1>(al_get(al_at_c<0>(gt), al_string_downcase(al_str(al_head(al_head(cs)))))));
    if (n == xan_proper_list_len(al_tail(al_head(cs)))) {
      return xan_t15_chk_cs(al_tail(cs), gt, g);
    } else {
      return al_cons(nullptr, al_cat("Type error: trait ", al_string_downcase(al_str(al_head(al_head(cs)))), " expects ", al_str(n), " type arguments, got ", al_str(xan_proper_list_len(al_tail(al_head(cs))))));
    }
  } else if (xan_proper_list_len(al_head(cs)) == int64_t{2}) {
    return xan_t15_chk_cs(al_tail(cs), gt, g);
  } else {
    return al_cons(nullptr, al_cat("Type error: constraint ", al_format_sexp(al_head(cs)), " names no known trait"));
  }
}

/// First header variable that occurs in no parameter type and no return type outside projections (design A10).
// local
[[nodiscard]] AlVal xan_t15_undetermined(auto vars, auto ptys, auto rt, auto assocs) {
  if (al_is_null(vars)) {
    return nullptr;
  } else if (xan_t15_mentions_list_p(ptys, al_head(vars), assocs) ||
    xan_t15_mentions_p(rt, al_head(vars), assocs)) {
    return xan_t15_undetermined(al_tail(vars), ptys, rt, assocs);
  } else {
    return al_head(vars);
  }
}

/// Projections in a list of types: `((assoc . args) ...)`.
// local
[[nodiscard]] AlVal xan_t15_projs(auto stk, auto assocs, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else if (!al_is_pair(al_head(stk))) {
    return xan_t15_projs(al_tail(stk), assocs, acc);
  } else if (al_is_sym(al_head(al_head(stk))) && al_has(assocs, al_str(al_head(al_head(stk))))) {
    return xan_t15_projs(al_tail(stk), assocs, al_cons(al_head(stk), acc));
  } else {
    return xan_t15_projs(
      al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))),
      assocs,
      acc
    );
  }
}

/// Every projection in a signature is entailed by a constraint naming its trait (design 3.4).
// local
[[nodiscard]] AlVal xan_t15_chk_entail(auto prs, auto cs, auto gt) {
  if (al_is_null(prs)) {
    return al_cons(true, nullptr);
  } else if (xan_t15_entailed_p(
    al_narrow<std::string>(al_get(al_at_c<6>(gt), al_str(al_head(al_head(prs))))),
    al_tail(al_head(prs)),
    cs
  )) {
    return xan_t15_chk_entail(al_tail(prs), cs, gt);
  } else {
    return al_cons(nullptr, al_cat("Type error: projection ", al_format_sexp(al_head(prs)), " requires a (", al_get(al_at_c<6>(gt), al_str(al_head(al_head(prs)))), " ", xan_t15_tuple_text(al_tail(al_head(prs))), ") constraint"));
  }
}

/// True when some constraint is exactly `(Trait args...)`.
// local
[[nodiscard]] bool xan_t15_entailed_p(std::string tn, auto args, auto cs) {
  if (al_is_null(cs)) {
    return false;
  } else if (al_is_pair(al_head(cs)) &&
    al_is_sym(al_head(al_head(cs))) &&
    al_equal(al_string_downcase(al_str(al_head(al_head(cs)))), tn) &&
    al_equal(xan_t15_tkey(al_tail(al_head(cs))), xan_t15_tkey(args))) {
    return true;
  } else {
    return xan_t15_entailed_p(tn, args, al_tail(cs));
  }
}

/// Most instances one generic may have (closed-world enumeration cap, as Wave-T9C).
// local
[[nodiscard]] AlVal xan_t15_inst_cap() {
  return int64_t{64};
}

/// Closed-world solutions of a constraint list: bindings of header variables under which every Wave-T15
/// constraint has an instance, every legacy bound holds and every equality constraint normalizes equal.
// local
[[nodiscard]] AlVal xan_t15_solve(auto cs, auto vars, auto sols, auto gt) {
  if (al_is_null(sols)) {
    return nullptr;
  } else if (al_is_null(cs)) {
    return sols;
  } else if (xan_proper_list_len(sols) > xan_t15_inst_cap()) {
    return sols;
  } else {
    return xan_t15_solve(
      al_tail(cs),
      vars,
      xan_t15_solve_one(al_head(cs), vars, sols, gt, nullptr),
      gt
    );
  }
}

/// Extend or filter every solution by one constraint.
// local
[[nodiscard]] AlVal xan_t15_solve_one(auto c, auto vars, auto sols, auto gt, auto acc) {
  if (al_is_null(sols)) {
    return acc;
  } else {
    return xan_t15_solve_one(
      c,
      vars,
      al_tail(sols),
      gt,
      xan_append_fast(xan_t15_extend(c, vars, al_head(sols), gt), acc)
    );
  }
}

/// All extensions of one solution by one constraint.
// local
[[nodiscard]] AlVal xan_t15_extend(auto c, auto vars, auto s, auto gt) {
  const auto tn = al_string_downcase(al_str(al_head(c)));
  if (al_eq(al_head(c), al_sym("="))) {
    if (xan_t15_eq_holds(al_head(al_tail(c)), al_nth(int64_t{2}, c), s, gt)) {
      return al_list(s);
    } else {
      return nullptr;
    }
  } else if (al_has(al_at_c<0>(gt), tn)) {
    return xan_t15_ext_insts(
      al_tail(c),
      vars,
      s,
      al_map_get_or(al_at_c<2>(gt), tn, nullptr),
      nullptr
    );
  } else if (al_is_sym(al_head(al_tail(c))) && al_has(s, al_str(al_head(al_tail(c))))) {
    if (xan_t15_has_impl1(tn, al_get(s, al_str(al_head(al_tail(c)))), gt)) {
      return al_list(s);
    } else {
      return nullptr;
    }
  } else if (al_is_sym(al_head(al_tail(c)))) {
    return xan_t15_ext_legacy(
      al_str(al_head(al_tail(c))),
      s,
      al_map_get_or(al_at_c<5>(gt), tn, nullptr),
      nullptr
    );
  } else {
    return nullptr;
  }
}

/// Extensions of a solution through every instance of a Wave-T15 trait.
// local
[[nodiscard]] AlVal xan_t15_ext_insts(auto args, auto vars, auto s, auto is, auto acc) {
  if (al_is_null(is)) {
    return acc;
  } else {
    const auto m = xan_t15_match_list(args, al_at_c<1>(al_head(is)), vars, s, AlMap{});
    return xan_t15_ext_insts(
      args,
      vars,
      s,
      al_tail(is),
      al_if(al_truthy(al_head(m)), [&]() { return al_cons(al_tail(m), acc); }, [&]() { return acc; })
    );
  }
}

/// Extensions of a solution through every concrete legacy impl type of a single-parameter trait.
// local
[[nodiscard]] AlVal xan_t15_ext_legacy(std::string v, auto s, auto keys, auto acc) {
  if (al_is_null(keys)) {
    return acc;
  } else if (al_string_eq_at(al_head(keys), int64_t{0}, "ctor:")) {
    return xan_t15_ext_legacy(v, s, al_tail(keys), acc);
  } else {
    const auto pr = al_try_parse_lisp(al_head(keys));
    return xan_t15_ext_legacy(
      v,
      s,
      al_tail(keys),
      al_if(al_eq(al_at_c<0>(pr), al_sym("ok")), [&]() { return al_cons(al_put(s, v, al_at_c<1>(pr)), acc); }, [&]() { return acc; })
    );
  }
}

/// An equality constraint holds under a solution when both sides normalize to one type.
// local
[[nodiscard]] bool xan_t15_eq_holds(auto lhs, auto rhs, auto s, auto gt) {
  const auto a = xan_t15_norm(xan_t15_tsubst(lhs, s), gt, xan_t15_budget());
  const auto b = xan_t15_norm(xan_t15_tsubst(rhs, s), gt, xan_t15_budget());
  return (al_truthy(al_head(a)) &&
    al_truthy(al_head(b)) &&
    al_equal(xan_t15_tkey(al_tail(a)), xan_t15_tkey(al_tail(b))));
}

/// Variables a constraint list mentions (they must all be bound by every solution).
// local
[[nodiscard]] AlVal xan_t15_cs_vars(auto cs, auto vars, auto acc) {
  if (al_is_null(cs)) {
    return acc;
  } else {
    return xan_t15_cs_vars(al_tail(cs), vars, xan_t15_vars_in(al_list(al_head(cs)), vars, acc));
  }
}

/// Header variables occurring in a form list.
// local
[[nodiscard]] AlVal xan_t15_vars_in(auto stk, auto vars, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else if (al_is_pair(al_head(stk))) {
    return xan_t15_vars_in(
      al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))),
      vars,
      acc
    );
  } else if (al_is_sym(al_head(stk)) &&
    (!al_is_null(al_head(stk))) &&
    al_truthy(al_member(al_str(al_head(stk)), vars)) &&
    (!(al_truthy(al_member(al_str(al_head(stk)), acc))))) {
    return xan_t15_vars_in(al_tail(stk), vars, al_cons(al_str(al_head(stk)), acc));
  } else {
    return xan_t15_vars_in(al_tail(stk), vars, acc);
  }
}

/// Parse and solve one constrained generic: `(vec name vars cvars constraints form sols)`, failing on a header
/// variable no call could determine, an unentailed projection, or zero instances (design 6.1: every requested
/// target must check at least one instance).
// local
[[nodiscard]] AlVal xan_t15_parse_gen(auto f, auto gt) {
  const auto hdr = al_head(al_tail(f));
  const auto g = al_string_downcase(al_str(al_head(hdr)));
  const auto sw = xan_t15_split_where(al_tail(hdr), nullptr);
  const auto pv = xan_t15_pre_vars(al_head(sw), nullptr, nullptr);
  const auto vars = al_head(pv);
  const auto cs = xan_append_fast(
    al_tail(pv),
    al_if(al_eq(al_tail(sw), al_sym("none")), [&]() { return nullptr; }, [&]() { return al_tail(sw); })
  );
  const auto sp = xan_t15_split_tail(al_tail(al_tail(al_tail(f))));
  const auto rt = al_if((al_is_pair(al_head(sp)) && al_truthy(xan_arrow_sym_p(al_head(al_head(sp))))), [&]() { return al_head(al_tail(al_head(sp))); }, [&]() { return nullptr; });
  const auto ptys = xan_t15_param_tys(al_nth(int64_t{2}, f), nullptr);
  return xan_let_ok(
    (_v(xan_t15_chk_tvars(xan_t15_syms(vars), {}, al_cat("generic ", g))))(_e(al_if(((!(al_eq(al_tail(sw), al_sym("none")))) && al_is_null(al_tail(sw))), [&]() { return al_cons(nullptr, "Type error: :where needs at least one constraint"); }, [&]() { return al_cons(true, nullptr); })), _c(xan_t15_chk_cs(cs, gt, g)), _d(
      [&]() -> AlVal {
        const auto u = xan_t15_undetermined(vars, ptys, rt, al_at_c<6>(gt));
        if (al_is_null(u)) {
          return al_cons(true, nullptr);
        } else {
          return al_cons(nullptr, al_cat("Type error: type parameter ", u, " of ", g, " is not determined by its parameters or result", " (it appears only in :where or inside projections)"));
        }
      }()
    ), _n(xan_t15_chk_entail(xan_t15_projs(al_cons(rt, ptys), al_at_c<6>(gt), nullptr), cs, gt))),
    [&]() -> AlVal {
      const auto cvars = xan_t15_cs_vars(cs, vars, nullptr);
      const auto sols = xan_t15_full_sols(xan_t15_solve(cs, vars, al_list(AlMap{}), gt), cvars, nullptr);
      if (xan_proper_list_len(sols) > xan_t15_inst_cap()) {
        return al_cons(nullptr, al_cat("Too many monomorphic instances of constrained generic ", g, " (limit 64)"));
      } else if (al_is_null(sols)) {
        return al_cons(nullptr, al_cat("Verification target ", g, " has zero checked instances: no impl satisfies its constraints"));
      } else {
        return al_cons(true, std::vector<AlVal>{g, vars, cvars, cs, f, sols});
      }
    }()
  );
}

/// Keep the solutions binding every constrained variable, de-duplicated by their binding key.
// local
[[nodiscard]] AlVal xan_t15_full_sols(auto sols, auto cvars, auto acc) {
  if (al_is_null(sols)) {
    return al_reverse(acc);
  } else if (!(xan_t15_all_bound(cvars, al_head(sols)))) {
    return xan_t15_full_sols(al_tail(sols), cvars, acc);
  } else if (xan_t15_sol_member(xan_t15_sol_key(al_head(sols), cvars), acc, cvars)) {
    return xan_t15_full_sols(al_tail(sols), cvars, acc);
  } else {
    return xan_t15_full_sols(al_tail(sols), cvars, al_cons(al_head(sols), acc));
  }
}

/// Binding key of a solution over the constrained variables.
// local
[[nodiscard]] std::string xan_t15_sol_key(auto s, auto cvars) {
  return xan_t15_tkey(xan_t15_sol_tuple(s, cvars));
}

/// Bound types of the constrained variables, in order.
// local
[[nodiscard]] AlVal xan_t15_sol_tuple(auto s, auto cvars) {
  if (al_is_null(cvars)) {
    return nullptr;
  } else {
    return al_cons(al_get(s, al_head(cvars)), xan_t15_sol_tuple(s, al_tail(cvars)));
  }
}

/// True when a solution with this key is already present.
// local
[[nodiscard]] bool xan_t15_sol_member(std::string k, auto sols, auto cvars) {
  if (al_is_null(sols)) {
    return false;
  } else if (al_equal(xan_t15_sol_key(al_head(sols), cvars), k)) {
    return true;
  } else {
    return xan_t15_sol_member(k, al_tail(sols), cvars);
  }
}

/// Lowered name of a method at an instance (design 2.7 naming contract; components are z-encoded type keys).
[[nodiscard]] AlVal xan_t15_impl_name(std::string tn, auto tuple, std::string m) {
  return al_sym(al_cat("__xt15_impl_", xan_t9c_zenc(tn), "_", xan_t15_comps(tuple), "_", xan_t9c_zenc(m)));
}

/// Tuple components joined by `__`.
// local
[[nodiscard]] std::string xan_t15_comps(auto tuple) {
  if (al_is_null(al_tail(tuple))) {
    return xan_t9c_zenc(xan_t15_tkey(al_head(tuple)));
  } else {
    return al_cat(xan_t9c_zenc(xan_t15_tkey(al_head(tuple))), "__", xan_t15_comps(al_tail(tuple)));
  }
}

/// Name of a generic's instance at a solution tuple.
[[nodiscard]] AlVal xan_t15_gen_inst_name(std::string g, auto tuple) {
  return al_sym(al_cat(g, "__xt15_", al_if(al_is_null(tuple), [&]() { return "unit"; }, [&]() { return xan_t15_comps(tuple); })));
}

/// Walker results: `(vec t expr type nil)`, or `(vec nil msg nil need)` where `need` names a missing instance
/// `(trait . tuple)` a parameterized impl may still supply.
// local
[[nodiscard]] AlVal xan_t15_wok(auto e, auto ty) {
  return std::vector<AlVal>{true, e, ty, nullptr};
}

/// Failure result of the trait walker.
// local
[[nodiscard]] AlVal xan_t15_wbad(std::string msg, auto need) {
  return std::vector<AlVal>{nullptr, msg, nullptr, need};
}

/// Substitution of a trait's parameters by a tuple plus each bare associated type name by its projection.
// local
[[nodiscard]] AlVal xan_t15_trait_bm(auto tr, auto tuple) {
  return xan_t15_assoc_bm(
    al_map_keys(al_at_c<2>(tr)),
    tuple,
    xan_t15_zip_map(al_at_c<1>(tr), tuple, AlMap{})
  );
}

/// Add `a -> (a t1 ... tn)` for every associated type name.
// local
[[nodiscard]] AlVal xan_t15_assoc_bm(auto as, auto tuple, auto bm) {
  if (al_is_null(as)) {
    return bm;
  } else {
    return xan_t15_assoc_bm(
      al_tail(as),
      tuple,
      al_put(bm, al_head(as), al_cons(al_sym(al_head(as)), tuple))
    );
  }
}

/// Normalized type or nil (resolution failures read as unknown, which only weakens inference).
// local
[[nodiscard]] AlVal xan_t15_norm_or_nil(auto ty, auto gt) {
  const auto r = xan_t15_norm(ty, gt, xan_t15_budget());
  if (al_truthy(al_head(r))) {
    return al_tail(r);
  } else {
    return nullptr;
  }
}

/// Resolve a trait method call from its argument types and the expected type (design 2.6): checked matching, the
/// expected result type, projection arguments checked last, no unique-impl fallback.
// local
[[nodiscard]] AlVal xan_t15_res_method(auto tr, auto mrec, auto atys, auto want, auto gt) {
  const auto tps = al_at_c<1>(tr);
  const auto ptys = xan_t15_param_tys(al_at_c<1>(mrec), nullptr);
  const auto m1 = xan_t15_match_list(ptys, atys, tps, AlMap{}, al_at_c<6>(gt));
  const auto m2 = al_if((al_truthy(al_head(m1)) && (!al_is_null(want)) && (!al_is_null(al_at_c<2>(mrec)))), [&]() { return xan_t15_match(al_at_c<2>(mrec), want, tps, al_tail(m1), al_at_c<6>(gt)); }, [&]() { return m1; });
  if (al_is_null(al_head(m1))) {
    return xan_t15_wbad(
      al_cat("Type error: arguments of trait method ", al_at_c<0>(mrec), " do not match its declared types"),
      nullptr
    );
  } else if (al_is_null(al_head(m2))) {
    return xan_t15_wbad(
      al_cat("Type error: result of trait method ", al_at_c<0>(mrec), " does not match the expected type"),
      nullptr
    );
  } else if (!(xan_t15_all_bound(tps, al_tail(m2)))) {
    return xan_t15_wbad(
      al_cat("Type error: cannot determine type parameter ", xan_t15_first_unbound(tps, al_tail(m2)), " of trait ", al_at_c<0>(tr), " at call to ", al_at_c<0>(mrec), "; annotate the expected result type"),
      nullptr
    );
  } else {
    const auto tuple = xan_t15_sol_tuple(al_tail(m2), tps);
    const auto inst = xan_t15_find_inst(al_at_c<0>(tr), tuple, gt);
    const auto bm = xan_t15_trait_bm(tr, tuple);
    if (al_is_null(inst)) {
      return xan_t15_wbad(
        al_cat("Type error: types (", xan_t15_tuple_text(tuple), ") do not implement trait ", al_at_c<0>(tr)),
        al_cons(al_at_c<0>(tr), tuple)
      );
    } else if (!(xan_t15_proj_args_ok(ptys, atys, bm, gt))) {
      return xan_t15_wbad(
        al_cat("Type error: an argument of trait method ", al_at_c<0>(mrec), " does not match its associated type"),
        nullptr
      );
    } else {
      return xan_t15_wok(
        xan_t15_impl_name(al_at_c<0>(tr), tuple, al_at_c<0>(mrec)),
        xan_t15_norm_or_nil(xan_t15_tsubst(al_at_c<2>(mrec), bm), gt)
      );
    }
  }
}

/// First unbound variable.
// local
[[nodiscard]] AlVal xan_t15_first_unbound(auto vars, auto bm) {
  if (al_is_null(vars)) {
    return "?";
  } else if (al_has(bm, al_head(vars))) {
    return xan_t15_first_unbound(al_tail(vars), bm);
  } else {
    return al_head(vars);
  }
}

/// Projection-typed parameters, normalized under the resolved tuple, agree with the argument types that are known.
// local
[[nodiscard]] bool xan_t15_proj_args_ok(auto ptys, auto atys, auto bm, auto gt) {
  if (!al_is_pair(ptys)) {
    return true;
  } else if (xan_t15_wild_p(al_head(atys)) ||
    al_is_null(xan_t15_projs(al_list(al_head(ptys)), al_at_c<6>(gt), nullptr)) ||
    (al_is_sym(al_head(ptys)) && (!(al_has(al_at_c<6>(gt), al_str(al_head(ptys))))))) {
    return xan_t15_proj_args_ok(al_tail(ptys), al_tail(atys), bm, gt);
  } else {
    const auto n = xan_t15_norm_or_nil(xan_t15_tsubst(al_head(ptys), bm), gt);
    return ((!al_is_null(n)) &&
      al_equal(xan_t15_tkey(n), xan_t15_tkey(al_head(atys))) &&
      xan_t15_proj_args_ok(al_tail(ptys), al_tail(atys), bm, gt));
  }
}

/// Resolve a call to a constrained generic to one of its instances.
// local
[[nodiscard]] AlVal xan_t15_res_gen(auto gr, auto atys, auto want, auto gt) {
  const auto f = al_at_c<4>(gr);
  const auto ptys = xan_t15_param_tys(al_nth(int64_t{2}, f), nullptr);
  const auto sp = xan_t15_split_tail(al_tail(al_tail(al_tail(f))));
  const auto rt = al_if((al_is_pair(al_head(sp)) && al_truthy(xan_arrow_sym_p(al_head(al_head(sp))))), [&]() { return al_head(al_tail(al_head(sp))); }, [&]() { return nullptr; });
  const auto m1 = xan_t15_match_list(ptys, atys, al_at_c<1>(gr), AlMap{}, al_at_c<6>(gt));
  const auto m2 = al_if((al_truthy(al_head(m1)) && (!al_is_null(want)) && (!al_is_null(rt))), [&]() { return xan_t15_match(rt, want, al_at_c<1>(gr), al_tail(m1), al_at_c<6>(gt)); }, [&]() { return m1; });
  if (!(al_truthy(al_head(m1)) && al_truthy(al_head(m2)))) {
    return xan_t15_wbad(
      al_cat("Type error: arguments of ", al_at_c<0>(gr), " do not match its declared types"),
      nullptr
    );
  } else if (!(xan_t15_all_bound(al_at_c<2>(gr), al_tail(m2)))) {
    return xan_t15_wbad(
      al_cat("Type error: cannot determine type parameter ", xan_t15_first_unbound(al_at_c<2>(gr), al_tail(m2)), " of ", al_at_c<0>(gr), " at this call; annotate the expected result type"),
      nullptr
    );
  } else {
    const auto tuple = xan_t15_sol_tuple(al_tail(m2), al_at_c<2>(gr));
    const auto sol = xan_t15_find_sol(al_at_c<5>(gr), xan_t15_tkey(tuple), al_at_c<2>(gr));
    if (al_is_null(sol)) {
      return xan_t15_wbad(xan_t15_gen_miss(gr, al_tail(m2), gt), nullptr);
    } else {
      return xan_t15_wok(
        xan_t15_gen_inst_name(al_at_c<0>(gr), tuple),
        xan_t15_norm_or_nil(xan_t15_tsubst(rt, al_tail(m2)), gt)
      );
    }
  }
}

/// Solution with a given binding key.
// local
[[nodiscard]] AlVal xan_t15_find_sol(auto sols, std::string k, auto cvars) {
  if (al_is_null(sols)) {
    return nullptr;
  } else if (al_equal(xan_t15_sol_key(al_head(sols), cvars), k)) {
    return al_head(sols);
  } else {
    return xan_t15_find_sol(al_tail(sols), k, cvars);
  }
}

/// Diagnostic for a call whose binding is not an instance: the failing equality constraint when there is one.
// local
[[nodiscard]] std::string xan_t15_gen_miss(auto gr, auto bm, auto gt) {
  const auto eqc = xan_t15_failing_eq(al_at_c<3>(gr), bm, gt);
  if (al_is_null(eqc)) {
    return al_cat("Type error: types (", xan_t15_tuple_text(xan_t15_sol_tuple(bm, al_at_c<2>(gr))), ") do not satisfy the constraints of ", al_at_c<0>(gr));
  } else {
    return al_cat("Type error: ", al_format_sexp(xan_t15_tsubst(al_head(al_tail(eqc)), bm)), " is ", [&]() -> AlVal {
      const auto n = xan_t15_norm_or_nil(xan_t15_tsubst(al_head(al_tail(eqc)), bm), gt);
      if (al_is_null(n)) {
        return "unresolved";
      } else {
        return xan_t15_tkey(n);
      }
    }(), ", but ", al_at_c<0>(gr), " requires ", xan_t15_tkey(al_nth(int64_t{2}, eqc)));
  }
}

/// First equality constraint that fails under a binding.
// local
[[nodiscard]] AlVal xan_t15_failing_eq(auto cs, auto bm, auto gt) {
  if (al_is_null(cs)) {
    return nullptr;
  } else if (al_eq(al_head(al_head(cs)), al_sym("=")) &&
    (!(xan_t15_eq_holds(al_head(al_tail(al_head(cs))), al_nth(int64_t{2}, al_head(cs)), bm, gt)))) {
    return al_head(cs);
  } else {
    return xan_t15_failing_eq(al_tail(cs), bm, gt);
  }
}

/// Type of a builtin call from the verifier's own operator tables (nil when unknown).
// local
[[nodiscard]] AlVal xan_t15_builtin_ty(auto hd, auto atys) {
  const auto s = al_string_downcase(al_str(hd));
  if (al_truthy(xan_t9c_bool_op_p(s))) {
    return al_sym("bool");
  } else if (al_truthy(xan_t9c_int_op_p(s))) {
    return al_sym("i64");
  } else if (al_truthy(xan_t9c_str_op_p(s))) {
    return al_sym("str");
  } else if (al_truthy(xan_t9c_ring_op_p(s)) && al_is_pair(atys) && xan_t15_all_ty(atys, al_sym("i64"))) {
    return al_sym("i64");
  } else if (al_equal(s, "car") && al_is_pair(atys)) {
    return xan_t9c_car_ty(al_head(atys));
  } else if (al_equal(s, "cdr") && al_is_pair(atys)) {
    return xan_t9c_cdr_ty(al_head(atys));
  } else if (al_equal(s, "cons") &&
    (xan_proper_list_len(atys) == int64_t{2}) &&
    (!al_is_null(al_head(atys))) &&
    (!al_is_null(al_head(al_tail(atys))))) {
    if (al_is_pair(al_head(al_tail(atys))) &&
      al_eq(al_head(al_head(al_tail(atys))), al_sym("list")) &&
      al_equal(xan_t15_tkey(al_head(al_tail(al_head(al_tail(atys))))), xan_t15_tkey(al_head(atys)))) {
      return al_head(al_tail(atys));
    } else {
      return al_list(al_sym("pair"), al_head(atys), al_head(al_tail(atys)));
    }
  } else if (al_equal(s, "list") &&
    al_is_pair(atys) &&
    (!al_is_null(al_head(atys))) &&
    xan_t15_all_ty(atys, al_head(atys))) {
    return al_list(al_sym("list"), al_head(atys));
  } else {
    return nullptr;
  }
}

/// True when every type of a list has the key of `ty`.
// local
[[nodiscard]] bool xan_t15_all_ty(auto tys, auto ty) {
  if (al_is_null(tys)) {
    return true;
  } else if ((!al_is_null(al_head(tys))) && al_equal(xan_t15_tkey(al_head(tys)), xan_t15_tkey(ty))) {
    return xan_t15_all_ty(al_tail(tys), ty);
  } else {
    return false;
  }
}

/// Rewrite arguments with per-argument expected types, returning `(vec ok exprs types need)`.
// local
[[nodiscard]] AlVal xan_t15_tw_args(auto xs, auto wants, auto env, auto gt, auto acc, auto tacc) {
  if (!al_is_pair(xs)) {
    return std::vector<AlVal>{true, al_reverse(acc), al_reverse(tacc), nullptr};
  } else {
    const auto r = xan_t15_tw(
      al_head(xs),
      env,
      al_if(al_is_pair(wants), [&]() { return al_head(wants); }, [&]() { return nullptr; }),
      gt
    );
    if (al_is_null(al_at_c<0>(r))) {
      return r;
    } else {
      return xan_t15_tw_args(
        al_tail(xs),
        al_if(al_is_pair(wants), [&]() { return al_tail(wants); }, [&]() { return nullptr; }),
        env,
        gt,
        al_cons(al_at_c<1>(r), acc),
        al_cons(al_at_c<2>(r), tacc)
      );
    }
  }
}

/// Expected types for a call's arguments: the declared parameter types that mention no type variable.
// local
[[nodiscard]] AlVal xan_t15_closed_wants(auto ptys, auto vars, auto assocs) {
  if (!al_is_pair(ptys)) {
    return nullptr;
  } else if (al_is_null(al_head(ptys)) ||
    (!(al_is_null(xan_t15_vars_in(al_list(al_head(ptys)), vars, nullptr)))) ||
    (!(al_is_null(xan_t15_projs(al_list(al_head(ptys)), assocs, nullptr))))) {
    return al_cons(nullptr, xan_t15_closed_wants(al_tail(ptys), vars, assocs));
  } else {
    return al_cons(al_head(ptys), xan_t15_closed_wants(al_tail(ptys), vars, assocs));
  }
}

/// Rewrite one expression: resolve every Wave-T15 trait method and constrained generic call (from argument types
/// and the expected type `want`) into its monomorphic instance, threading local types through binders.
[[nodiscard]] AlVal xan_t15_tw(auto e, auto env, auto want, auto gt) {
  if (al_is_int(e)) {
    return xan_t15_wok(e, (al_truthy(xan_bigint_lit_p(e)) ? al_sym("int") : al_sym("i64")));
  } else if (al_is_str(e)) {
    return xan_t15_wok(e, al_sym("str"));
  } else if (al_eq(e, true)) {
    return xan_t15_wok(e, al_sym("bool"));
  } else if (al_is_sym(e)) {
    return xan_t15_wok(
      e,
      al_if(((!al_is_null(e)) && al_has(env, e) && (!(al_eq(al_get(env, e), al_sym("none"))))), [&]() { return al_get(env, e); }, [&]() { return nullptr; })
    );
  } else if (!(al_is_pair(e) && al_truthy(xan_proper_list_p(e)))) {
    return xan_t15_wok(e, nullptr);
  } else if (al_eq(al_head(e), al_sym("quote"))) {
    return xan_t15_wok(
      e,
      al_if((al_is_pair(al_tail(e)) && al_is_sym(al_head(al_tail(e)))), [&]() { return al_sym("sym"); }, [&]() { return nullptr; })
    );
  } else if (!al_is_sym(al_head(e))) {
    const auto r = xan_t15_tw_args(e, nullptr, env, gt, nullptr, nullptr);
    if (al_is_null(al_at_c<0>(r))) {
      return r;
    } else {
      return xan_t15_wok(al_at_c<1>(r), nullptr);
    }
  } else if (al_has(env, al_head(e))) {
    return xan_t15_tw_plain(e, env, gt);
  } else if (al_truthy(al_member(al_head(e), sexp(al_sym("let"), al_sym("let*"), al_sym("par-let"))))) {
    return xan_t15_tw_let(e, env, want, gt);
  } else if (al_truthy(al_member(al_head(e), sexp(al_sym("bind"), al_sym("mv-let"), al_sym("match"), al_sym("case"))))) {
    return xan_t15_tw_scoped(e, env, gt);
  } else if (al_eq(al_head(e), al_sym("lambda"))) {
    return xan_t15_tw_lambda(e, env, gt);
  } else if (al_truthy(al_member(al_head(e), sexp(al_sym("if"), al_sym("progn"), al_sym("when"), al_sym("unless"))))) {
    return xan_t15_tw_ctl(e, env, want, gt);
  } else if (al_eq(al_head(e), al_sym("cond"))) {
    return xan_t15_tw_cond(e, env, want, gt);
  } else {
    return xan_t15_tw_call(e, env, want, gt);
  }
}

/// `bind` / `mv-let` / `match` / `case` for the trait walker: the producer or scrutinee keeps the outer scope,
/// binder and pattern names shadow in the bodies, `case` datums and patterns are kept verbatim; the type is unknown.
// local
[[nodiscard]] AlVal xan_t15_tw_scoped(auto e, auto env, auto gt) {
  if (!(al_is_pair(al_tail(e)) && al_is_pair(al_tail(al_tail(e))))) {
    return xan_t15_tw_plain(e, env, gt);
  } else {
    const auto bind_p = al_member(al_head(e), sexp(al_sym("bind"), al_sym("mv-let")));
    const auto pr = xan_t15_tw(
      al_if(al_truthy(bind_p), [&]() { return al_nth(int64_t{2}, e); }, [&]() { return al_head(al_tail(e)); }),
      env,
      nullptr,
      gt
    );
    if (al_is_null(al_at_c<0>(pr))) {
      return pr;
    } else if (al_truthy(bind_p)) {
      const auto r = xan_t15_tw_tails(
        al_tail(al_tail(al_tail(e))),
        xan_t15_env_none(xan_t15_pat_syms(al_head(al_tail(e)), nullptr), env),
        nullptr,
        gt,
        nullptr,
        nullptr
      );
      if (al_is_null(al_at_c<0>(r))) {
        return r;
      } else {
        return xan_t15_wok(
          al_cons(al_head(e), al_cons(al_head(al_tail(e)), al_cons(al_at_c<1>(pr), al_at_c<1>(r)))),
          nullptr
        );
      }
    } else {
      const auto r = xan_t15_tw_arms(
        al_tail(al_tail(e)),
        env,
        al_eq(al_head(e), al_sym("match")),
        gt,
        nullptr
      );
      if (al_is_null(al_at_c<0>(r))) {
        return r;
      } else {
        return xan_t15_wok(al_cons(al_head(e), al_cons(al_at_c<1>(pr), al_at_c<1>(r))), nullptr);
      }
    }
  }
}

/// Clauses of `match` / `case` for the trait walker.
// local
[[nodiscard]] AlVal xan_t15_tw_arms(auto cls, auto env, bool pat, auto gt, auto acc) {
  if (!al_is_pair(cls)) {
    return std::vector<AlVal>{true, al_reverse(acc), nullptr, nullptr};
  } else {
    const auto cl = al_head(cls);
    if (!(al_is_pair(cl) && al_truthy(xan_proper_list_p(cl)))) {
      return std::vector<AlVal>{nullptr, "Trait error: malformed match or case clause"};
    } else {
      const auto r = xan_t15_tw_tails(
        al_tail(cl),
        al_if(pat, [&]() { return xan_t15_env_none(xan_t15_pat_syms(al_head(cl), nullptr), env); }, [&]() { return env; }),
        nullptr,
        gt,
        nullptr,
        nullptr
      );
      if (al_is_null(al_at_c<0>(r))) {
        return r;
      } else {
        return xan_t15_tw_arms(
          al_tail(cls),
          env,
          pat,
          gt,
          al_cons(al_cons(al_head(cl), al_at_c<1>(r)), acc)
        );
      }
    }
  }
}

/// A call with no Wave-T15 meaning: rewrite its arguments; its type comes from the builtin tables.
// local
[[nodiscard]] AlVal xan_t15_tw_plain(auto e, auto env, auto gt) {
  const auto r = xan_t15_tw_args(al_tail(e), nullptr, env, gt, nullptr, nullptr);
  if (al_is_null(al_at_c<0>(r))) {
    return r;
  } else {
    return xan_t15_wok(
      al_cons(al_head(e), al_at_c<1>(r)),
      al_if(al_has(env, al_head(e)), [&]() { return nullptr; }, [&]() { return xan_t15_builtin_ty(al_head(e), al_at_c<2>(r)); })
    );
  }
}

/// Calls: Wave-T15 trait methods, constrained generics, known plain defs, everything else.
// local
[[nodiscard]] AlVal xan_t15_tw_call(auto e, auto env, auto want, auto gt) {
  const auto h = al_string_downcase(al_str(al_head(e)));
  if (al_has(al_at_c<1>(gt), h)) {
    const auto tr = al_get(al_at_c<0>(gt), al_get(al_at_c<1>(gt), h));
    const auto mrec = xan_t15_find_mrec(al_at_c<3>(tr), h);
    const auto r = xan_t15_tw_args(
      al_tail(e),
      xan_t15_closed_wants(
        xan_t15_param_tys(al_at_c<1>(mrec), nullptr),
        al_at_c<1>(tr),
        al_at_c<6>(gt)
      ),
      env,
      gt,
      nullptr,
      nullptr
    );
    if (al_is_null(al_at_c<0>(r))) {
      return r;
    } else {
      const auto rr = xan_t15_res_method(tr, mrec, al_at_c<2>(r), want, gt);
      if (al_is_null(al_at_c<0>(rr))) {
        return rr;
      } else {
        return xan_t15_wok(al_cons(al_at_c<1>(rr), al_at_c<1>(r)), al_at_c<2>(rr));
      }
    }
  } else if (al_has(al_at_c<4>(gt), h)) {
    const auto gr = al_get(al_at_c<4>(gt), h);
    const auto r = xan_t15_tw_args(
      al_tail(e),
      xan_t15_closed_wants(
        xan_t15_param_tys(al_nth(int64_t{2}, al_at_c<4>(gr)), nullptr),
        al_at_c<1>(gr),
        al_at_c<6>(gt)
      ),
      env,
      gt,
      nullptr,
      nullptr
    );
    if (al_is_null(al_at_c<0>(r))) {
      return r;
    } else {
      const auto rr = xan_t15_res_gen(gr, al_at_c<2>(r), want, gt);
      if (al_is_null(al_at_c<0>(rr))) {
        return rr;
      } else {
        return xan_t15_wok(al_cons(al_at_c<1>(rr), al_at_c<1>(r)), al_at_c<2>(rr));
      }
    }
  } else if (al_has(al_at_c<7>(gt), h)) {
    const auto sig = al_get(al_at_c<7>(gt), h);
    const auto r = xan_t15_tw_args(
      al_tail(e),
      xan_t15_closed_wants(al_head(al_tail(sig)), al_head(sig), al_at_c<6>(gt)),
      env,
      gt,
      nullptr,
      nullptr
    );
    if (al_is_null(al_at_c<0>(r))) {
      return r;
    } else {
      return xan_t15_wok(
        al_cons(al_head(e), al_at_c<1>(r)),
        [&]() -> AlVal {
          if ((!(al_is_null(al_nth(int64_t{2}, sig)))) &&
            al_is_null(xan_t15_vars_in(al_list(al_nth(int64_t{2}, sig)), al_head(sig), nullptr))) {
            return al_nth(int64_t{2}, sig);
          } else {
            return nullptr;
          }
        }()
      );
    }
  } else {
    return xan_t15_tw_plain(e, env, gt);
  }
}

/// Method record by name.
// local
[[nodiscard]] AlVal xan_t15_find_mrec(auto ms, std::string h) {
  if (al_is_null(ms)) {
    return nullptr;
  } else if (al_equal(al_at_c<0>(al_head(ms)), h)) {
    return al_head(ms);
  } else {
    return xan_t15_find_mrec(al_tail(ms), h);
  }
}

/// let / let*: typed binders give their initializer an expected type; untyped binders take the inferred one.
// local
[[nodiscard]] AlVal xan_t15_tw_let(auto e, auto env, auto want, auto gt) {
  if (!(al_is_pair(al_tail(e)) && al_truthy(xan_proper_list_p(al_head(al_tail(e)))))) {
    return xan_t15_tw_plain(e, env, gt);
  } else {
    const auto br = xan_t15_tw_binds(
      al_head(al_tail(e)),
      env,
      al_eq(al_head(e), al_sym("let*")),
      env,
      gt,
      nullptr
    );
    if (al_is_null(al_at_c<0>(br))) {
      return br;
    } else {
      const auto r = xan_t15_tw_tails(al_tail(al_tail(e)), al_at_c<2>(br), want, gt, nullptr, nullptr);
      if (al_is_null(al_at_c<0>(r))) {
        return r;
      } else {
        return xan_t15_wok(al_cons(al_head(e), al_cons(al_at_c<1>(br), al_at_c<1>(r))), al_at_c<2>(r));
      }
    }
  }
}

/// Rewrite bindings; returns `(vec ok binds env need)`.
// local
[[nodiscard]] AlVal xan_t15_tw_binds(auto bs, auto env, bool seq, auto outer, auto gt, auto acc) {
  if (!al_is_pair(bs)) {
    return std::vector<AlVal>{true, al_reverse(acc), env, nullptr};
  } else {
    const auto b = al_head(bs);
    if (!(al_is_pair(b) && al_is_pair(al_tail(b)) && al_is_null(al_tail(al_tail(b))))) {
      return xan_t15_tw_binds(al_tail(bs), env, seq, outer, gt, al_cons(b, acc));
    } else {
      const auto typed = al_is_pair(al_head(b));
      const auto nm = al_if(al_truthy(typed), [&]() { return al_head(al_head(b)); }, [&]() { return al_head(b); });
      const auto ty = al_if(al_truthy(typed), [&]() { return al_head(al_tail(al_head(b))); }, [&]() { return nullptr; });
      const auto r = xan_t15_tw(
        al_head(al_tail(b)),
        al_if(seq, [&]() { return env; }, [&]() { return outer; }),
        ty,
        gt
      );
      if (al_is_null(al_at_c<0>(r))) {
        return r;
      } else {
        return xan_t15_tw_binds(
          al_tail(bs),
          [&]() -> AlVal {
            if (al_is_sym(nm)) {
              return al_put(env, nm, [&]() -> AlVal {
                if (al_truthy(typed)) {
                  return ty;
                } else if (al_is_null(al_at_c<2>(r))) {
                  return al_sym("none");
                } else {
                  return al_at_c<2>(r);
                }
              }());
            } else {
              return env;
            }
          }(),
          seq,
          outer,
          gt,
          al_cons(al_list(al_head(b), al_at_c<1>(r)), acc)
        );
      }
    }
  }
}

/// Body forms; the last (or every branch of an `if`) is a tail that inherits the expected type.
// local
[[nodiscard]] AlVal xan_t15_tw_tails(auto xs, auto env, auto want, auto gt, auto acc, auto ty) {
  if (!al_is_pair(xs)) {
    return std::vector<AlVal>{true, al_reverse(acc), ty, nullptr};
  } else {
    const auto r = xan_t15_tw(
      al_head(xs),
      env,
      al_if(al_is_null(al_tail(xs)), [&]() { return want; }, [&]() { return nullptr; }),
      gt
    );
    if (al_is_null(al_at_c<0>(r))) {
      return r;
    } else {
      return xan_t15_tw_tails(al_tail(xs), env, want, gt, al_cons(al_at_c<1>(r), acc), al_at_c<2>(r));
    }
  }
}

/// if / progn / when / unless.
// local
[[nodiscard]] AlVal xan_t15_tw_ctl(auto e, auto env, auto want, auto gt) {
  if (al_eq(al_head(e), al_sym("progn"))) {
    const auto r = xan_t15_tw_tails(al_tail(e), env, want, gt, nullptr, nullptr);
    if (al_is_null(al_at_c<0>(r))) {
      return r;
    } else {
      return xan_t15_wok(al_cons(al_sym("progn"), al_at_c<1>(r)), al_at_c<2>(r));
    }
  } else if (!al_is_pair(al_tail(e))) {
    return xan_t15_wok(e, nullptr);
  } else {
    const auto c = xan_t15_tw(al_head(al_tail(e)), env, nullptr, gt);
    if (al_is_null(al_at_c<0>(c))) {
      return c;
    } else {
      const auto r = xan_t15_tw_branches(
        al_tail(al_tail(e)),
        env,
        want,
        gt,
        nullptr,
        nullptr,
        al_eq(al_head(e), al_sym("if"))
      );
      if (al_is_null(al_at_c<0>(r))) {
        return r;
      } else {
        return xan_t15_wok(al_cons(al_head(e), al_cons(al_at_c<1>(c), al_at_c<1>(r))), al_at_c<2>(r));
      }
    }
  }
}

/// Branches of an `if` (each a tail; agreeing types survive) or the body of `when` / `unless`.
// local
[[nodiscard]] AlVal xan_t15_tw_branches(auto xs, auto env, auto want, auto gt, auto acc, auto tys, bool all) {
  if (!al_is_pair(xs)) {
    return std::vector<AlVal>{
      true,
      al_reverse(acc),
      [&]() -> AlVal {
        if (all && al_is_pair(tys) && xan_t15_all_ty(tys, al_head(tys))) {
          return al_head(tys);
        } else if (all) {
          return nullptr;
        } else if (al_is_pair(tys)) {
          return al_head(tys);
        } else {
          return nullptr;
        }
      }(),
      nullptr,
    };
  } else {
    const auto r = xan_t15_tw(
      al_head(xs),
      env,
      al_if((all || al_is_null(al_tail(xs))), [&]() { return want; }, [&]() { return nullptr; }),
      gt
    );
    if (al_is_null(al_at_c<0>(r))) {
      return r;
    } else {
      return xan_t15_tw_branches(
        al_tail(xs),
        env,
        want,
        gt,
        al_cons(al_at_c<1>(r), acc),
        al_cons(al_at_c<2>(r), tys),
        all
      );
    }
  }
}

/// cond.
// local
[[nodiscard]] AlVal xan_t15_tw_cond(auto e, auto env, auto want, auto gt) {
  const auto r = xan_t15_tw_cls(al_tail(e), env, want, gt, nullptr);
  if (al_is_null(al_at_c<0>(r))) {
    return r;
  } else {
    return xan_t15_wok(al_cons(al_sym("cond"), al_at_c<1>(r)), nullptr);
  }
}

/// Loop of xan-t15-tw-cond.
// local
[[nodiscard]] AlVal xan_t15_tw_cls(auto cls, auto env, auto want, auto gt, auto acc) {
  if (!al_is_pair(cls)) {
    return std::vector<AlVal>{true, al_reverse(acc), nullptr, nullptr};
  } else {
    const auto cl = al_head(cls);
    if (!(al_is_pair(cl) && al_truthy(xan_proper_list_p(cl)))) {
      return xan_t15_tw_cls(al_tail(cls), env, want, gt, al_cons(cl, acc));
    } else {
      const auto r = xan_t15_tw_args(
        cl,
        al_cons(nullptr, xan_t15_last_want(al_tail(cl), want)),
        env,
        gt,
        nullptr,
        nullptr
      );
      if (al_is_null(al_at_c<0>(r))) {
        return r;
      } else {
        return xan_t15_tw_cls(al_tail(cls), env, want, gt, al_cons(al_at_c<1>(r), acc));
      }
    }
  }
}

/// Expected types for a clause body: only its last form inherits.
// local
[[nodiscard]] AlVal xan_t15_last_want(auto xs, auto want) {
  if (!al_is_pair(xs)) {
    return nullptr;
  } else if (al_is_null(al_tail(xs))) {
    return al_list(want);
  } else {
    return al_cons(nullptr, xan_t15_last_want(al_tail(xs), want));
  }
}

/// Bind typed parameters to their types and shadow untyped ones.
// local
[[nodiscard]] AlVal xan_t15_param_env(auto ps, auto env) {
  if (!al_is_pair(ps)) {
    return env;
  } else if (al_is_sym(al_head(ps)) && (!al_is_null(al_head(ps)))) {
    return xan_t15_param_env(al_tail(ps), al_put(env, al_head(ps), al_sym("none")));
  } else if (al_is_pair(al_head(ps)) &&
    al_is_sym(al_head(al_head(ps))) &&
    al_is_pair(al_tail(al_head(ps)))) {
    return xan_t15_param_env(
      al_tail(ps),
      al_put(env, al_head(al_head(ps)), al_head(al_tail(al_head(ps))))
    );
  } else {
    return xan_t15_param_env(al_tail(ps), env);
  }
}

/// lambda.
// local
[[nodiscard]] AlVal xan_t15_tw_lambda(auto e, auto env, auto gt) {
  if (!(al_is_pair(al_tail(e)) && al_truthy(xan_proper_list_p(al_head(al_tail(e)))))) {
    return xan_t15_tw_plain(e, env, gt);
  } else {
    const auto has_ret = al_and(
      al_is_pair(al_tail(al_tail(e))),
      [&]() -> AlVal {
        return al_and(
          xan_arrow_sym_p(al_nth(int64_t{2}, e)),
          [&]() -> AlVal {
            return al_is_pair(al_tail(al_tail(al_tail(e))));
          }
        );
      }
    );
    const auto head = [&]() -> AlVal {
      if (al_truthy(has_ret)) {
        return al_list(
          al_sym("lambda"),
          al_head(al_tail(e)),
          al_nth(int64_t{2}, e),
          al_nth(int64_t{3}, e)
        );
      } else {
        return al_list(al_sym("lambda"), al_head(al_tail(e)));
      }
    }();
    const auto body = al_if(al_truthy(has_ret), [&]() { return al_tail(al_tail(al_tail(al_tail(e)))); }, [&]() { return al_tail(al_tail(e)); });
    const auto r = xan_t15_tw_tails(
      body,
      xan_t15_param_env(al_head(al_tail(e)), env),
      al_if(al_truthy(has_ret), [&]() { return al_nth(int64_t{3}, e); }, [&]() { return nullptr; }),
      gt,
      nullptr,
      nullptr
    );
    if (al_is_null(al_at_c<0>(r))) {
      return r;
    } else {
      return xan_t15_wok(xan_append_fast(head, al_at_c<1>(r)), nullptr);
    }
  }
}

/// Rewrite one def's contracts and body under its parameter types, the return type being the body's expectation.
[[nodiscard]] AlVal xan_t15_tw_def(auto d, auto gt) {
  if (!(al_truthy(xan_proper_list_p(d)) &&
    (xan_proper_list_len(d) >= int64_t{4}) &&
    al_truthy(xan_proper_list_p(al_nth(int64_t{2}, d))))) {
    return xan_t15_wok(d, nullptr);
  } else {
    const auto sp = xan_t15_split_tail(al_tail(al_tail(al_tail(d))));
    const auto rt = al_if((al_is_pair(al_head(sp)) && al_truthy(xan_arrow_sym_p(al_head(al_head(sp))))), [&]() { return al_head(al_tail(al_head(sp))); }, [&]() { return nullptr; });
    const auto env = xan_t15_param_env(al_nth(int64_t{2}, d), AlMap{});
    const auto r = xan_t15_tw_tails(al_tail(sp), env, rt, gt, nullptr, nullptr);
    if (al_is_null(al_at_c<0>(r))) {
      return r;
    } else {
      return xan_t15_wok(
        xan_append_fast(
          al_list(al_head(d), al_head(al_tail(d)), al_nth(int64_t{2}, d)),
          xan_append_fast(al_head(sp), al_at_c<1>(r))
        ),
        nullptr
      );
    }
  }
}

/// Normalize every annotation of a def; an unresolvable projection becomes a marker the caller rejects.
// local
[[nodiscard]] AlVal xan_t15_norm_def(auto d, auto gt) {
  return xan_t15_map_annots(
    d,
    [=](auto ty) -> AlVal {
      const auto r = xan_t15_norm(ty, gt, xan_t15_budget());
      if (al_truthy(al_head(r))) {
        return al_tail(r);
      } else {
        return al_sym("__xan_unresolved");
      }
    }
  );
}

/// Finish an emitted def: normalize, reject unresolved projections, rewrite its calls.
// local
[[nodiscard]] AlVal xan_t15_finish_def(auto d, auto gt) {
  const auto nd = xan_t15_norm_def(d, gt);
  if (!(al_is_null(xan_t15_find_sym(al_list(nd), "__xan_unresolved")))) {
    return xan_t15_wbad(
      al_cat("Unmodelled associated type binding: unresolved projection in ", al_format_sexp(al_head(al_tail(d)))),
      nullptr
    );
  } else {
    return xan_t15_tw_def(nd, gt);
  }
}

/// Emit every method of one instance as a monomorphic def.
// local
[[nodiscard]] AlVal xan_t15_emit_inst(auto inst, auto gt, auto acc) {
  const auto tr = al_get(al_at_c<0>(gt), al_at_c<0>(inst));
  return xan_t15_emit_methods(al_at_c<3>(tr), tr, inst, gt, acc);
}

/// Loop of xan-t15-emit-inst over the trait's methods (impl definitions first, then defaults).
// local
[[nodiscard]] AlVal xan_t15_emit_methods(auto ms, auto tr, auto inst, auto gt, auto acc) {
  if (al_is_null(ms)) {
    return std::vector<AlVal>{true, acc, nullptr, nullptr};
  } else {
    const auto m = al_head(ms);
    const auto own = al_map_get_or(al_at_c<2>(inst), al_at_c<0>(m), nullptr);
    const auto bm = xan_t15_bind_assocs(
      al_map_keys(al_at_c<2>(tr)),
      inst,
      al_if(al_is_null(own), [&]() { return xan_t15_zip_map(al_at_c<1>(tr), al_at_c<1>(inst), AlMap{}); }, [&]() { return AlMap{}; })
    );
    const auto d = xan_t15_subst_def(
      al_if(al_is_null(own), [&]() { return al_at_c<4>(m); }, [&]() { return own; }),
      bm
    );
    const auto r = xan_t15_finish_def(
      al_cons(al_head(d), al_cons(xan_t15_impl_name(al_at_c<0>(tr), al_at_c<1>(inst), al_at_c<0>(m)), al_tail(al_tail(d)))),
      gt
    );
    if (al_is_null(al_at_c<0>(r))) {
      return r;
    } else {
      return xan_t15_emit_methods(al_tail(ms), tr, inst, gt, al_cons(al_at_c<1>(r), acc));
    }
  }
}

/// Map each bare associated type name to the instance's binding.
// local
[[nodiscard]] AlVal xan_t15_bind_assocs(auto as, auto inst, auto bm) {
  if (al_is_null(as)) {
    return bm;
  } else {
    return xan_t15_bind_assocs(
      al_tail(as),
      inst,
      al_put(bm, al_head(as), al_map_get_or(al_at_c<3>(inst), al_head(as), nullptr))
    );
  }
}

/// Emit every instance of one constrained generic.
// local
[[nodiscard]] AlVal xan_t15_emit_gen(auto gr, auto sols, auto gt, auto acc) {
  if (al_is_null(sols)) {
    return std::vector<AlVal>{true, acc, nullptr, nullptr};
  } else {
    const auto f = al_at_c<4>(gr);
    const auto tuple = xan_t15_sol_tuple(al_head(sols), al_at_c<2>(gr));
    const auto free = xan_t15_free_vars(al_at_c<1>(gr), al_at_c<2>(gr));
    const auto nm = xan_t15_gen_inst_name(al_at_c<0>(gr), tuple);
    const auto d = xan_t15_subst_def(f, al_head(sols));
    const auto r = xan_t15_finish_def(
      al_cons(al_head(d), al_cons(al_if(al_is_null(free), [&]() { return nm; }, [&]() { return al_cons(nm, xan_t15_syms(free)); }), al_tail(al_tail(d)))),
      gt
    );
    if (al_is_null(al_at_c<0>(r))) {
      return r;
    } else {
      return xan_t15_emit_gen(gr, al_tail(sols), gt, al_cons(al_at_c<1>(r), acc));
    }
  }
}

/// Header variables no constraint binds (they stay ordinary type parameters of every instance).
// local
[[nodiscard]] AlVal xan_t15_free_vars(auto vars, auto cvars) {
  if (al_is_null(vars)) {
    return nullptr;
  } else if (al_truthy(al_member(al_head(vars), cvars))) {
    return xan_t15_free_vars(al_tail(vars), cvars);
  } else {
    return al_cons(al_head(vars), xan_t15_free_vars(al_tail(vars), cvars));
  }
}

/// True for an impl form of a Wave-T15 trait (either shape).
// local
[[nodiscard]] bool xan_t15_t15_impl_p(auto f, auto gt) {
  return (al_is_pair(f) &&
    al_eq(al_head(f), al_sym("impl")) &&
    al_truthy(xan_proper_list_p(f)) &&
    (xan_proper_list_len(f) >= int64_t{2}) &&
    al_truthy([&]() -> AlVal {
      const auto h = al_if(xan_t15_pimpl_p(f), [&]() { return al_nth(int64_t{2}, f); }, [&]() { return al_head(al_tail(f)); });
      return (al_is_pair(h) &&
        al_is_sym(al_head(h)) &&
        al_has(al_at_c<0>(gt), al_string_downcase(al_str(al_head(h)))));
    }()));
}

/// Rewrite one program form for emission: Wave-T15 declarations vanish (their instances are emitted separately),
/// legacy `:where` headers become Wave-T9C shorthand, and every def body is rewritten.
// local
[[nodiscard]] AlVal xan_t15_emit_form(auto f, auto gt) {
  if (!al_is_pair(f)) {
    return xan_t15_wok(al_list(f), nullptr);
  } else if (xan_t15_trait_p(f)) {
    return xan_t15_wok(nullptr, nullptr);
  } else if (xan_t15_t15_impl_p(f, gt)) {
    return xan_t15_wok(nullptr, nullptr);
  } else if (al_truthy(xan_def_head_p(al_head(f))) &&
    al_is_pair(al_tail(f)) &&
    al_is_pair(al_head(al_tail(f))) &&
    al_has(al_at_c<4>(gt), al_string_downcase(al_str(al_head(al_head(al_tail(f))))))) {
    return xan_t15_wok(nullptr, nullptr);
  } else if (al_truthy(xan_def_head_p(al_head(f))) &&
    al_is_pair(al_tail(f)) &&
    xan_t15_where_hdr_p(al_head(al_tail(f)))) {
    const auto sw = xan_t15_split_where(al_tail(al_head(al_tail(f))), nullptr);
    const auto r = xan_t15_tw_def(
      al_cons(al_head(f), al_cons(xan_t15_to_shorthand(al_head(al_tail(f)), al_tail(sw)), al_tail(al_tail(f)))),
      gt
    );
    if (al_is_null(al_at_c<0>(r))) {
      return r;
    } else {
      return xan_t15_wok(al_list(al_at_c<1>(r)), nullptr);
    }
  } else if (al_truthy(xan_def_head_p(al_head(f)))) {
    const auto r = xan_t15_tw_def(f, gt);
    if (al_is_null(al_at_c<0>(r))) {
      return r;
    } else {
      return xan_t15_wok(al_list(al_at_c<1>(r)), nullptr);
    }
  } else if (al_truthy(al_member(al_head(f), sexp(al_sym("impl"), al_sym("trait")))) &&
    al_truthy(xan_proper_list_p(f))) {
    const auto r = xan_t15_tw_members(al_tail(f), gt, nullptr);
    if (al_is_null(al_at_c<0>(r))) {
      return r;
    } else {
      return xan_t15_wok(al_list(al_cons(al_head(f), al_at_c<1>(r))), nullptr);
    }
  } else {
    return xan_t15_wok(al_list(f), nullptr);
  }
}

/// Rewrite the defs among legacy impl and trait members.
// local
[[nodiscard]] AlVal xan_t15_tw_members(auto ms, auto gt, auto acc) {
  if (!al_is_pair(ms)) {
    return std::vector<AlVal>{true, al_reverse(acc), nullptr, nullptr};
  } else if (al_is_pair(al_head(ms)) && al_truthy(xan_def_head_p(al_head(al_head(ms))))) {
    const auto r = xan_t15_tw_def(al_head(ms), gt);
    if (al_is_null(al_at_c<0>(r))) {
      return r;
    } else {
      return xan_t15_tw_members(al_tail(ms), gt, al_cons(al_at_c<1>(r), acc));
    }
  } else {
    return xan_t15_tw_members(al_tail(ms), gt, al_cons(al_head(ms), acc));
  }
}

/// Emit a whole program for one instance universe.
// local
[[nodiscard]] AlVal xan_t15_emit_all(auto forms, auto gt, auto acc) {
  if (al_is_null(forms)) {
    return std::vector<AlVal>{true, al_reverse(acc), nullptr, nullptr};
  } else {
    const auto r = xan_t15_emit_form(al_head(forms), gt);
    if (al_is_null(al_at_c<0>(r))) {
      return r;
    } else {
      return xan_t15_emit_all(al_tail(forms), gt, xan_rev_append(al_at_c<1>(r), acc));
    }
  }
}

/// Emit every Wave-T15 instance method and generic instance.
// local
[[nodiscard]] AlVal xan_t15_emit_generated(auto gt) {
  const auto r = xan_t15_emit_insts_of(al_map_keys(al_at_c<2>(gt)), gt, nullptr);
  if (al_is_null(al_at_c<0>(r))) {
    return r;
  } else {
    return xan_t15_emit_gens_of(al_map_keys(al_at_c<4>(gt)), gt, al_at_c<1>(r));
  }
}

/// Instances of every trait.
// local
[[nodiscard]] AlVal xan_t15_emit_insts_of(auto tns, auto gt, auto acc) {
  if (al_is_null(tns)) {
    return std::vector<AlVal>{true, acc, nullptr, nullptr};
  } else {
    const auto r = xan_t15_emit_inst_list(al_get(al_at_c<2>(gt), al_head(tns)), gt, acc);
    if (al_is_null(al_at_c<0>(r))) {
      return r;
    } else {
      return xan_t15_emit_insts_of(al_tail(tns), gt, al_at_c<1>(r));
    }
  }
}

/// Instances of one trait.
// local
[[nodiscard]] AlVal xan_t15_emit_inst_list(auto is, auto gt, auto acc) {
  if (al_is_null(is)) {
    return std::vector<AlVal>{true, acc, nullptr, nullptr};
  } else {
    const auto r = xan_t15_emit_inst(al_head(is), gt, acc);
    if (al_is_null(al_at_c<0>(r))) {
      return r;
    } else {
      return xan_t15_emit_inst_list(al_tail(is), gt, al_at_c<1>(r));
    }
  }
}

/// Instances of every generic.
// local
[[nodiscard]] AlVal xan_t15_emit_gens_of(auto gns, auto gt, auto acc) {
  if (al_is_null(gns)) {
    return std::vector<AlVal>{true, acc, nullptr, nullptr};
  } else {
    const auto gr = al_get(al_at_c<4>(gt), al_head(gns));
    const auto r = xan_t15_emit_gen(gr, al_at_c<5>(gr), gt, acc);
    if (al_is_null(al_at_c<0>(r))) {
      return r;
    } else {
      return xan_t15_emit_gens_of(al_tail(gns), gt, al_at_c<1>(r));
    }
  }
}

/// Collect every Wave-T15 trait.
// local
[[nodiscard]] AlVal xan_t15_collect_traits(auto forms, auto gt) {
  if (al_is_null(forms)) {
    return al_cons(true, gt);
  } else if (xan_t15_trait_p(al_head(forms))) {
    return xan_let_ok(
      (g2(xan_t15_add_trait(al_head(forms), gt)))(),
      xan_t15_collect_traits(al_tail(forms), g2)
    );
  } else {
    return xan_t15_collect_traits(al_tail(forms), gt);
  }
}

/// Legacy single-parameter impl targets: concrete type keys, and `ctor:<head>` for constructor-pattern impls.
// local
[[nodiscard]] AlVal xan_t15_collect_legacy(auto forms, auto gt) {
  if (al_is_null(forms)) {
    return gt;
  } else if (al_is_pair(al_head(forms)) &&
    al_eq(al_head(al_head(forms)), al_sym("impl")) &&
    al_truthy(xan_proper_list_p(al_head(forms))) &&
    (xan_proper_list_len(al_head(forms)) >= int64_t{2}) &&
    (!(xan_t15_t15_impl_p(al_head(forms), gt)))) {
    const auto f = al_head(forms);
    const auto pi = xan_t15_pimpl_p(f);
    const auto h = al_if(al_truthy(pi), [&]() { return al_nth(int64_t{2}, f); }, [&]() { return al_head(al_tail(f)); });
    if (al_is_pair(h) && al_is_sym(al_head(h)) && al_is_pair(al_tail(h))) {
      const auto tn = al_string_downcase(al_str(al_head(h)));
      const auto k = al_if((al_truthy(pi) && al_is_pair(al_head(al_tail(h)))), [&]() { return al_cat("ctor:", al_string_downcase(al_str(al_head(al_head(al_tail(h)))))); }, [&]() { return xan_t15_tkey(al_head(al_tail(h))); });
      return xan_t15_collect_legacy(
        al_tail(forms),
        xan_t15_gt(
          al_at_c<0>(gt),
          al_at_c<1>(gt),
          al_at_c<2>(gt),
          al_at_c<3>(gt),
          al_at_c<4>(gt),
          al_put(al_at_c<5>(gt), tn, al_cons(k, al_map_get_or(al_at_c<5>(gt), tn, nullptr))),
          al_at_c<6>(gt),
          al_at_c<7>(gt)
        )
      );
    } else {
      return xan_t15_collect_legacy(al_tail(forms), gt);
    }
  } else {
    return xan_t15_collect_legacy(al_tail(forms), gt);
  }
}

/// Collect every impl of a Wave-T15 trait.
// local
[[nodiscard]] AlVal xan_t15_collect_impls(auto forms, auto gt) {
  if (al_is_null(forms)) {
    return al_cons(true, gt);
  } else if (xan_t15_t15_impl_p(al_head(forms), gt)) {
    return xan_let_ok(
      (g2(al_if(xan_t15_pimpl_p(al_head(forms)), [&]() { return xan_t15_add_pimpl(al_head(forms), gt); }, [&]() { return xan_t15_add_cimpl(al_head(forms), gt); })))(),
      xan_t15_collect_impls(al_tail(forms), g2)
    );
  } else {
    return xan_t15_collect_impls(al_tail(forms), gt);
  }
}

/// Signatures of plain (unconstrained) defs: `(tvars param-types ret)`.
// local
[[nodiscard]] AlVal xan_t15_collect_psigs(auto forms, auto gt, auto sigs) {
  if (al_is_null(forms)) {
    return sigs;
  } else if (al_is_pair(al_head(forms)) &&
    al_truthy(xan_def_head_p(al_head(al_head(forms)))) &&
    (xan_proper_list_len(al_head(forms)) >= int64_t{4}) &&
    al_truthy(xan_proper_list_p(al_nth(int64_t{2}, al_head(forms)))) &&
    (!(xan_t15_gen_p(al_head(al_tail(al_head(forms))), gt)))) {
    const auto f = al_head(forms);
    const auto hdr = al_head(al_tail(f));
    const auto nm = al_if(al_is_pair(hdr), [&]() { return al_head(hdr); }, [&]() { return hdr; });
    const auto sp = xan_t15_split_tail(al_tail(al_tail(al_tail(f))));
    const auto rt = al_if((al_is_pair(al_head(sp)) && al_truthy(xan_arrow_sym_p(al_head(al_head(sp))))), [&]() { return al_head(al_tail(al_head(sp))); }, [&]() { return nullptr; });
    return xan_t15_collect_psigs(
      al_tail(forms),
      gt,
      [&]() -> AlVal {
        if (al_is_sym(nm)) {
          return al_put(sigs, al_string_downcase(al_str(nm)), al_list(
            al_if(al_is_pair(hdr), [&]() { return al_head(xan_t15_pre_vars(al_tail(hdr), nullptr, nullptr)); }, [&]() { return nullptr; }),
            xan_t15_param_tys(al_nth(int64_t{2}, f), nullptr),
            rt
          ));
        } else {
          return sigs;
        }
      }()
    );
  } else {
    return xan_t15_collect_psigs(al_tail(forms), gt, sigs);
  }
}

/// Parse every Wave-T15 constrained generic (solutions over the current instance universe).
// local
[[nodiscard]] AlVal xan_t15_collect_gens(auto forms, auto gt, auto gens) {
  if (al_is_null(forms)) {
    return al_cons(true, gens);
  } else if (al_is_pair(al_head(forms)) &&
    al_truthy(xan_def_head_p(al_head(al_head(forms)))) &&
    al_is_pair(al_tail(al_head(forms))) &&
    al_is_pair(al_head(al_tail(al_head(forms)))) &&
    xan_t15_gen_p(al_head(al_tail(al_head(forms))), gt) &&
    al_truthy([&]() -> AlVal {
      const auto sw = xan_t15_split_where(al_tail(al_head(al_tail(al_head(forms)))), nullptr);
      return (!(al_is_pair(al_tail(sw)) &&
        xan_t15_legacy_only_p(
          al_tail(sw),
          al_head(xan_t15_pre_vars(al_head(sw), nullptr, nullptr)),
          gt
        ) &&
        xan_t15_legacy_only_p(
          al_tail(xan_t15_pre_vars(al_head(sw), nullptr, nullptr)),
          al_head(xan_t15_pre_vars(al_head(sw), nullptr, nullptr)),
          gt
        ) &&
        al_is_null(xan_t15_projs(al_tail(al_head(forms)), al_at_c<6>(gt), nullptr))));
    }())) {
    return xan_let_ok(
      (gr(xan_t15_parse_gen(al_head(forms), gt)))(),
      xan_t15_collect_gens(al_tail(forms), gt, al_put(gens, al_at_c<0>(gr), gr))
    );
  } else {
    return xan_t15_collect_gens(al_tail(forms), gt, gens);
  }
}

/// Closed annotation types of plain defs (and all their subterms): the demand that instantiates parameterized impls.
// local
[[nodiscard]] AlVal xan_t15_demand(auto forms, auto acc) {
  if (al_is_null(forms)) {
    return acc;
  } else if (al_is_pair(al_head(forms)) &&
    al_truthy(xan_def_head_p(al_head(al_head(forms)))) &&
    al_is_pair(al_tail(al_head(forms))) &&
    al_is_sym(al_head(al_tail(al_head(forms)))) &&
    (xan_proper_list_len(al_head(forms)) >= int64_t{4})) {
    const auto d = al_head(forms);
    const auto sp = xan_t15_split_tail(al_tail(al_tail(al_tail(d))));
    const auto rt = al_if((al_is_pair(al_head(sp)) && al_truthy(xan_arrow_sym_p(al_head(al_head(sp))))), [&]() { return al_list(al_head(al_tail(al_head(sp)))); }, [&]() { return nullptr; });
    return xan_t15_demand(
      al_tail(forms),
      xan_t15_subterms(
        xan_append_fast(
          xan_t15_param_tys(al_nth(int64_t{2}, d), nullptr),
          xan_append_fast(rt, xan_t15_body_annots(al_tail(sp), nullptr))
        ),
        acc
      )
    );
  } else {
    return xan_t15_demand(al_tail(forms), acc);
  }
}

/// Types annotated on let binders and lambda parameters inside body forms.
// local
[[nodiscard]] AlVal xan_t15_body_annots(auto stk, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else if (!(al_is_pair(al_head(stk)) && al_truthy(xan_proper_list_p(al_head(stk))))) {
    return xan_t15_body_annots(al_tail(stk), acc);
  } else if (al_eq(al_head(al_head(stk)), al_sym("quote"))) {
    return xan_t15_body_annots(al_tail(stk), acc);
  } else if (al_truthy(al_member(al_head(al_head(stk)), sexp(al_sym("let"), al_sym("let*")))) &&
    al_is_pair(al_tail(al_head(stk)))) {
    return xan_t15_body_annots(
      xan_append_fast(al_tail(al_tail(al_head(stk))), al_tail(stk)),
      xan_t15_binder_tys(al_head(al_tail(al_head(stk))), acc)
    );
  } else if (al_eq(al_head(al_head(stk)), al_sym("lambda")) && al_is_pair(al_tail(al_head(stk)))) {
    return xan_t15_body_annots(
      xan_append_fast(al_tail(al_tail(al_head(stk))), al_tail(stk)),
      xan_append_fast(xan_t15_param_tys(al_head(al_tail(al_head(stk))), nullptr), acc)
    );
  } else {
    return xan_t15_body_annots(xan_append_fast(al_tail(al_head(stk)), al_tail(stk)), acc);
  }
}

/// Binder types of a let binding list (initializers are scanned as body forms by the caller only through nesting).
// local
[[nodiscard]] AlVal xan_t15_binder_tys(auto bs, auto acc) {
  if (!al_is_pair(bs)) {
    return acc;
  } else if (al_is_pair(al_head(bs)) &&
    al_is_pair(al_head(al_head(bs))) &&
    al_is_pair(al_tail(al_head(al_head(bs))))) {
    return xan_t15_binder_tys(al_tail(bs), al_cons(al_head(al_tail(al_head(al_head(bs)))), acc));
  } else {
    return xan_t15_binder_tys(al_tail(bs), acc);
  }
}

/// Every subterm of a list of types that is a type (symbols and symbol-headed lists), de-duplicated by key.
// local
[[nodiscard]] AlVal xan_t15_subterms(auto stk, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else if (al_is_pair(al_head(stk)) &&
    al_truthy(xan_proper_list_p(al_head(stk))) &&
    al_is_sym(al_head(al_head(stk)))) {
    return xan_t15_subterms(
      xan_append_fast(al_tail(al_head(stk)), al_tail(stk)),
      xan_t15_add_ty(al_head(stk), acc)
    );
  } else if (al_is_sym(al_head(stk)) && (!al_is_null(al_head(stk))) && (!xan_t15_kw_p(al_head(stk)))) {
    return xan_t15_subterms(al_tail(stk), xan_t15_add_ty(al_head(stk), acc));
  } else {
    return xan_t15_subterms(al_tail(stk), acc);
  }
}

/// Add a type to a key-deduplicated list.
// local
[[nodiscard]] AlVal xan_t15_add_ty(auto ty, auto acc) {
  if (xan_t15_ty_member(xan_t15_tkey(ty), acc)) {
    return acc;
  } else {
    return al_cons(ty, acc);
  }
}

/// True when a type with this key is present.
// local
[[nodiscard]] bool xan_t15_ty_member(std::string k, auto tys) {
  if (al_is_null(tys)) {
    return false;
  } else if (al_equal(xan_t15_tkey(al_head(tys)), k)) {
    return true;
  } else {
    return xan_t15_ty_member(k, al_tail(tys));
  }
}

/// Candidate tuples of a parameterized impl over the demand: each position ranges over its matching demanded types.
// local
[[nodiscard]] AlVal xan_t15_pimpl_cands(auto pats, auto vars, auto dem) {
  if (al_is_null(pats)) {
    return al_list(nullptr);
  } else {
    const auto rest = xan_t15_pimpl_cands(al_tail(pats), vars, dem);
    const auto here = xan_t15_pos_cands(al_head(pats), vars, dem, nullptr);
    return xan_t15_cross(here, rest, nullptr);
  }
}

/// Demanded types matching one pattern position.
// local
[[nodiscard]] AlVal xan_t15_pos_cands(auto p, auto vars, auto dem, auto acc) {
  if (al_is_null(dem)) {
    return acc;
  } else if (al_truthy(al_head(xan_t15_match(p, al_head(dem), vars, AlMap{}, AlMap{})))) {
    return xan_t15_pos_cands(p, vars, al_tail(dem), al_cons(al_head(dem), acc));
  } else {
    return xan_t15_pos_cands(p, vars, al_tail(dem), acc);
  }
}

/// Cartesian product step, capped.
// local
[[nodiscard]] AlVal xan_t15_cross(auto xs, auto rest, auto acc) {
  if (al_is_null(xs) || (xan_proper_list_len(acc) > int64_t{256})) {
    return acc;
  } else {
    return xan_t15_cross(
      al_tail(xs),
      rest,
      xan_append_fast(xan_t15_cons_each(al_head(xs), rest, nullptr), acc)
    );
  }
}

/// Prefix one element onto each tuple.
// local
[[nodiscard]] AlVal xan_t15_cons_each(auto x, auto ts, auto acc) {
  if (al_is_null(ts)) {
    return acc;
  } else {
    return xan_t15_cons_each(x, al_tail(ts), al_cons(al_cons(x, al_head(ts)), acc));
  }
}

/// Add an instance unless its tuple is already present.
// local
[[nodiscard]] AlVal xan_t15_add_inst(auto inst, auto gt) {
  if (al_is_null(inst) ||
    (!(al_is_null(xan_t15_find_inst(al_at_c<0>(inst), al_at_c<1>(inst), gt))))) {
    return gt;
  } else {
    return xan_t15_gt(
      al_at_c<0>(gt),
      al_at_c<1>(gt),
      al_put(al_at_c<2>(gt), al_at_c<0>(inst), xan_append_fast(al_map_get_or(al_at_c<2>(gt), al_at_c<0>(inst), nullptr), al_list(inst))),
      al_at_c<3>(gt),
      al_at_c<4>(gt),
      al_at_c<5>(gt),
      al_at_c<6>(gt),
      al_at_c<7>(gt)
    );
  }
}

/// Instantiate every parameterized impl at every demanded tuple its patterns and bounds accept.
// local
[[nodiscard]] AlVal xan_t15_instantiate(auto tns, auto dem, auto gt) {
  if (al_is_null(tns)) {
    return gt;
  } else {
    return xan_t15_instantiate(
      al_tail(tns),
      dem,
      xan_t15_inst_pimpls(al_get(al_at_c<3>(gt), al_head(tns)), dem, gt)
    );
  }
}

/// Loop of xan-t15-instantiate over one trait's parameterized impls.
// local
[[nodiscard]] AlVal xan_t15_inst_pimpls(auto pis, auto dem, auto gt) {
  if (al_is_null(pis)) {
    return gt;
  } else {
    return xan_t15_inst_pimpls(
      al_tail(pis),
      dem,
      xan_t15_inst_tuples(
        al_at_c<0>(al_head(pis)),
        al_head(pis),
        xan_t15_pimpl_cands(
          al_at_c<2>(al_head(pis)),
          xan_t15_map_car(al_at_c<1>(al_head(pis))),
          dem
        ),
        gt
      )
    );
  }
}

/// Add the instances of one parameterized impl at candidate tuples.
// local
[[nodiscard]] AlVal xan_t15_inst_tuples(std::string tn, auto pi, auto tuples, auto gt) {
  if (al_is_null(tuples)) {
    return gt;
  } else {
    return xan_t15_inst_tuples(
      tn,
      pi,
      al_tail(tuples),
      xan_t15_add_inst(xan_t15_pimpl_try(pi, al_head(tuples), gt), gt)
    );
  }
}

/// A missing instance request served by a parameterized impl, or nil.
// local
[[nodiscard]] AlVal xan_t15_serve_need(auto need, auto gt) {
  return xan_t15_serve_loop(
    al_map_get_or(al_at_c<3>(gt), al_head(need), nullptr),
    al_tail(need),
    gt
  );
}

/// Loop of xan-t15-serve-need.
// local
[[nodiscard]] AlVal xan_t15_serve_loop(auto pis, auto tuple, auto gt) {
  if (al_is_null(pis)) {
    return nullptr;
  } else {
    const auto i = xan_t15_pimpl_try(al_head(pis), tuple, gt);
    if (al_is_null(i)) {
      return xan_t15_serve_loop(al_tail(pis), tuple, gt);
    } else {
      return i;
    }
  }
}

/// Every parameterized impl has at least one checked instance (design 6.1 per-target rule).
// local
[[nodiscard]] AlVal xan_t15_chk_pimpl_used(auto tns, auto gt) {
  if (al_is_null(tns)) {
    return al_cons(true, nullptr);
  } else {
    const auto bad = xan_t15_unused_pimpl(
      al_get(al_at_c<3>(gt), al_head(tns)),
      al_map_get_or(al_at_c<2>(gt), al_head(tns), nullptr)
    );
    if (al_is_null(bad)) {
      return xan_t15_chk_pimpl_used(al_tail(tns), gt);
    } else {
      return al_cons(nullptr, al_cat("Verification target impl of ", al_head(tns), " for (", xan_t15_tuple_text(al_at_c<2>(bad)), ") has zero checked instances"));
    }
  }
}

/// A trait whose default methods no instance ever instantiates is a target with zero checked instances.
// local
[[nodiscard]] AlVal xan_t15_chk_default_used(auto tns, auto gt) {
  if (al_is_null(tns)) {
    return al_cons(true, nullptr);
  } else if (!(al_is_null(xan_t15_unused_default(
    al_at_c<3>(al_get(al_at_c<0>(gt), al_head(tns))),
    al_map_get_or(al_at_c<2>(gt), al_head(tns), nullptr)
  )))) {
    return al_cons(nullptr, al_cat("Verification target default method ", xan_t15_unused_default(
      al_at_c<3>(al_get(al_at_c<0>(gt), al_head(tns))),
      al_map_get_or(al_at_c<2>(gt), al_head(tns), nullptr)
    ), " of trait ", al_head(tns), " has zero checked instances (every instance overrides it)"));
  } else {
    return xan_t15_chk_default_used(al_tail(tns), gt);
  }
}

/// True when some method carries a default body.
// local
[[nodiscard]] bool xan_t15_has_default(auto ms) {
  if (al_is_null(ms)) {
    return false;
  } else if (!al_is_null(al_at_c<4>(al_head(ms)))) {
    return true;
  } else {
    return xan_t15_has_default(al_tail(ms));
  }
}

/// First default method that no instance inherits (each instance overrides it, or there is none), or nil.
// local
[[nodiscard]] AlVal xan_t15_unused_default(auto ms, auto is) {
  if (al_is_null(ms)) {
    return nullptr;
  } else if ((!al_is_null(al_at_c<4>(al_head(ms)))) &&
    (!(xan_t15_inherits_p(al_at_c<0>(al_head(ms)), is)))) {
    return al_at_c<0>(al_head(ms));
  } else {
    return xan_t15_unused_default(al_tail(ms), is);
  }
}

/// True when some instance does not override method `m`.
// local
[[nodiscard]] bool xan_t15_inherits_p(std::string m, auto is) {
  if (al_is_null(is)) {
    return false;
  } else if (!(al_has(al_at_c<2>(al_head(is)), m))) {
    return true;
  } else {
    return xan_t15_inherits_p(m, al_tail(is));
  }
}

/// First parameterized impl no instance came from.
// local
[[nodiscard]] AlVal xan_t15_unused_pimpl(auto pis, auto is) {
  if (al_is_null(pis)) {
    return nullptr;
  } else if (xan_t15_some_inst_of(al_head(pis), is)) {
    return xan_t15_unused_pimpl(al_tail(pis), is);
  } else {
    return al_head(pis);
  }
}

/// True when some parameterized-impl instance matches this impl's patterns.
// local
[[nodiscard]] bool xan_t15_some_inst_of(auto pi, auto is) {
  if (al_is_null(is)) {
    return false;
  } else if (al_eq(al_at_c<4>(al_head(is)), al_sym("param")) &&
    al_truthy(al_head(xan_t15_match_list(
      al_at_c<2>(pi),
      al_at_c<1>(al_head(is)),
      xan_t15_map_car(al_at_c<1>(pi)),
      AlMap{},
      AlMap{}
    )))) {
    return true;
  } else {
    return xan_t15_some_inst_of(pi, al_tail(is));
  }
}

/// One emission round over the current universe; a missing instance a parameterized impl can supply triggers
/// another round (bounded).
// local
[[nodiscard]] AlVal xan_t15_rounds(auto forms, auto gt, int64_t n) {
  return xan_let_ok(
    (_o(xan_t15_chk_overlap(al_map_keys(al_at_c<0>(gt)), gt)))(_i(xan_t15_chk_all_insts(al_map_keys(al_at_c<2>(gt)), gt)), gens(xan_t15_collect_gens(forms, gt, AlMap{})), _a(al_if((n == int64_t{0}), [&]() { return xat9_audit_t15_gens(forms, gens); }, [&]() { return al_cons(true, nullptr); }))),
    [&]() -> AlVal {
      const auto gt2 = xan_t15_gt(
        al_at_c<0>(gt),
        al_at_c<1>(gt),
        al_at_c<2>(gt),
        al_at_c<3>(gt),
        gens,
        al_at_c<5>(gt),
        al_at_c<6>(gt),
        al_at_c<7>(gt)
      );
      const auto r = xan_t15_emit_all(forms, gt2, nullptr);
      const auto g = al_if(al_truthy(al_at_c<0>(r)), [&]() { return xan_t15_emit_generated(gt2); }, [&]() { return r; });
      if (al_truthy(al_at_c<0>(r)) && al_truthy(al_at_c<0>(g))) {
        return xan_let_ok(
          (_u(xan_t15_chk_pimpl_used(al_map_keys(al_at_c<3>(gt)), gt2)))(_d(xan_t15_chk_default_used(al_map_keys(al_at_c<0>(gt)), gt2))),
          al_cons(true, xan_append_fast(al_at_c<1>(r), al_reverse(al_at_c<1>(g))))
        );
      } else if ((!al_is_null(al_at_c<3>(g))) &&
        (n < int64_t{8}) &&
        (!(al_is_null(xan_t15_serve_need(al_at_c<3>(g), gt))))) {
        return xan_t15_rounds(
          forms,
          xan_t15_add_inst(xan_t15_serve_need(al_at_c<3>(g), gt), gt),
          al_fx_add(n, int64_t{1})
        );
      } else {
        return al_cons(nullptr, al_at_c<1>(g));
      }
    }()
  );
}

/// Per-instance checks over every trait.
// local
[[nodiscard]] AlVal xan_t15_chk_all_insts(auto tns, auto gt) {
  if (al_is_null(tns)) {
    return al_cons(true, nullptr);
  } else {
    return xan_let_ok(
      (_c(xan_t15_chk_insts(al_get(al_at_c<2>(gt), al_head(tns)), gt)))(),
      xan_t15_chk_all_insts(al_tail(tns), gt)
    );
  }
}

/// Lowercased names of top-level type aliases (`(type Name T)` and generic `(type (Name a) T)`).
[[nodiscard]] AlVal xan_t15_alias_names(auto forms, auto acc) {
  if (al_is_null(forms)) {
    return acc;
  } else if (al_is_pair(al_head(forms)) &&
    al_eq(al_head(al_head(forms)), al_sym("type")) &&
    al_is_pair(al_tail(al_head(forms)))) {
    const auto h = al_if(al_is_pair(al_head(al_tail(al_head(forms)))), [&]() { return al_head(al_head(al_tail(al_head(forms)))); }, [&]() { return al_head(al_tail(al_head(forms))); });
    return xan_t15_alias_names(
      al_tail(forms),
      al_if((al_is_sym(h) && (!al_is_null(h))), [&]() { return al_put(acc, al_string_downcase(al_str(h)), true); }, [&]() { return acc; })
    );
  } else {
    return xan_t15_alias_names(al_tail(forms), acc);
  }
}

/// Lowercased names of every declared trait (Wave-T15 and legacy).
[[nodiscard]] AlVal xan_t15_trait_names(auto forms, auto acc) {
  if (al_is_null(forms)) {
    return acc;
  } else if (al_is_pair(al_head(forms)) &&
    al_eq(al_head(al_head(forms)), al_sym("trait")) &&
    al_is_pair(al_tail(al_head(forms)))) {
    const auto h = al_if(al_is_pair(al_head(al_tail(al_head(forms)))), [&]() { return al_head(al_head(al_tail(al_head(forms)))); }, [&]() { return al_head(al_tail(al_head(forms))); });
    return xan_t15_trait_names(
      al_tail(forms),
      al_if((al_is_sym(h) && (!al_is_null(h))), [&]() { return al_put(acc, al_string_downcase(al_str(h)), true); }, [&]() { return acc; })
    );
  } else {
    return xan_t15_trait_names(al_tail(forms), acc);
  }
}

/// True when a type expression mentions a type alias name.
[[nodiscard]] bool xan_t15_mentions_alias_p(auto ty, auto aliases) {
  if (al_is_sym(ty) && (!al_is_null(ty))) {
    return al_has(aliases, al_string_downcase(al_str(ty)));
  } else if (al_is_pair(ty)) {
    return (xan_t15_mentions_alias_p(al_head(ty), aliases) ||
      xan_t15_mentions_alias_p(al_tail(ty), aliases));
  } else {
    return false;
  }
}

/// Impl targets naming a type alias fail closed: coherence and instance matching compare spelled types, so an
/// alias could hide an overlap.
[[nodiscard]] AlVal xan_t15_alias_targets(auto forms, auto aliases, auto tnames) {
  if (al_is_null(forms)) {
    return al_cons(true, nullptr);
  } else if (al_is_pair(al_head(forms)) &&
    al_eq(al_head(al_head(forms)), al_sym("impl")) &&
    al_is_pair(al_tail(al_head(forms))) &&
    al_is_pair(al_head(al_tail(al_head(forms))))) {
    const auto f = al_head(forms);
    const auto concrete = (al_is_sym(al_head(al_head(al_tail(f)))) &&
      al_has(tnames, al_string_downcase(al_str(al_head(al_head(al_tail(f)))))));
    const auto app = [&]() -> AlVal {
      if (al_truthy(concrete)) {
        return al_head(al_tail(f));
      } else if (al_is_pair(al_tail(al_tail(f)))) {
        return al_nth(int64_t{2}, f);
      } else {
        return nullptr;
      }
    }();
    if (al_is_pair(app) && xan_t15_mentions_alias_p(al_tail(app), aliases)) {
      return al_cons(nullptr, al_cat("Unmodelled trait: impl target ", al_format_sexp(app), " names a type alias; write the aliased type (coherence is checked on spelled types)"));
    } else {
      return xan_t15_alias_targets(al_tail(forms), aliases, tnames);
    }
  } else {
    return xan_t15_alias_targets(al_tail(forms), aliases, tnames);
  }
}

/// Wave-T15 trait pass: collect traits and impls, build the instance universe, monomorphize every method and
/// constrained generic, and rewrite every call site; programs without Wave-T15 trait forms pass through untouched.
[[nodiscard]] AlVal xan_t15_traits(auto forms) {
  if (!xan_t15_traits_present_p(forms)) {
    return al_cons(true, forms);
  } else {
    return xan_let_ok(
      (_a(
        xan_t15_alias_targets(
          forms,
          xan_t15_alias_names(forms, AlMap{}),
          xan_t15_trait_names(forms, AlMap{})
        )
      ))(g1(
        xan_t15_collect_traits(
          forms,
          xan_t15_gt(AlMap{}, AlMap{}, AlMap{}, AlMap{}, AlMap{}, AlMap{}, AlMap{}, AlMap{})
        )
      )),
      [&]() -> AlVal {
        const auto g2 = xan_t15_collect_legacy(forms, g1);
        return xan_let_ok(
          (g3(xan_t15_collect_impls(forms, g2)))(),
          [&]() -> AlVal {
            const auto g4 = xan_t15_gt(
              al_at_c<0>(g3),
              al_at_c<1>(g3),
              al_at_c<2>(g3),
              al_at_c<3>(g3),
              al_at_c<4>(g3),
              al_at_c<5>(g3),
              al_at_c<6>(g3),
              xan_t15_collect_psigs(forms, g3, AlMap{})
            );
            const auto g5 = xan_t15_instantiate(al_map_keys(al_at_c<3>(g4)), xan_t15_demand(forms, nullptr), g4);
            return xan_t15_rounds(forms, g5, int64_t{0});
          }()
        );
      }()
    );
  }
}

