// [Alien pure view (cpp) | 38 fns, 0 structs | 0 effectful]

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

[[nodiscard]] std::tuple<AlVal, AlVal> xct_entry_c_fields(XaiCfgMap c, std::vector<AlVal> fs, std::string id, int64_t off, int64_t k, XctAmap m);
[[nodiscard]] std::tuple<AlVal, AlVal> xct_entry_c_field(XaiCfgMap c, auto f, std::string id);
[[nodiscard]] bool xct_zc_attr_ptr_p(auto v);
[[nodiscard]] XaiCfgMap xct_rt_zc_ffi_chk(XaiCfgMap c, std::vector<AlVal> args, int64_t i, int64_t n, std::string name, std::string where);
[[nodiscard]] std::vector<AlVal> xcb_scan_alloca_insts(auto forms, auto acc);
[[nodiscard]] int64_t xcb_scan_max_call_insts(auto forms, int64_t mx);
[[nodiscard]] int64_t xcb_prol_x64_loop(auto iv, int64_t i, int64_t n, int64_t acc);
[[nodiscard]] int64_t xcb_prol_a64_loop(auto iv, int64_t i, int64_t n, int64_t acc);
[[nodiscard]] std::tuple<AlVal, AlVal> xcb_build_alloca_loop(std::vector<AlVal> sizes, int64_t cur, int64_t fp_off, XctAmap m);
[[nodiscard]] std::tuple<AlVal, AlVal> xcb_alloca_chk_ids(auto alsz, XaiStrList ids, auto exact_off, auto bnd_hi, int64_t w, auto oerr, bool widen);

/// Build a field-tracked raw C-ABI struct/array region at byte offsets 0, 8, 16, ... (untagged pointer, po = 0).
/// Undeclared offsets read as secret fail-closed (`ms = t, cs = t`). Returns `(values c ptr-av)`.
[[nodiscard]] std::tuple<AlVal, AlVal> xct_entry_c_struct(XaiCfgMap c, std::vector<AlVal> fs, std::string id) {
  const auto [c2, m] = xct_entry_c_fields(c, fs, id, int64_t{0}, int64_t{0}, AlMap{});
  return std::make_tuple(xct_fld_init(
    al_put(xct_rg_put(c2, id, true, true, nullptr, "obj"), "sspec", true),
    id,
    m
  ), xct_with_po(
    xct_mk(
      nullptr,
      int64_t{0},
      int64_t{0},
      nullptr,
      nullptr,
      al_put(AlMap{}, id, true),
      nullptr
    ),
    int64_t{0}
  ));
}

/// Populate field-map slots at 8-byte offsets `off` for raw C struct fields `fs`: `(values c slots)`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xct_entry_c_fields(XaiCfgMap c, std::vector<AlVal> fs, std::string id, int64_t off, int64_t k, XctAmap m) {
  if (al_list_empty(fs)) {
    return std::make_tuple(c, m);
  } else {
    const auto [c2, v] = xct_entry_c_field(c, al_head(fs), al_cat(id, ".", al_str(k)));
    return xct_entry_c_fields(
      c2,
      al_tail(fs),
      id,
      al_fx_add(off, int64_t{8}),
      al_fx_add(k, int64_t{1}),
      al_put(m, off, v)
    );
  }
}

/// Abstract value of one raw C-struct field spec (`p` public i64, `x` secret i64, `b` borrowed secret raw buffer,
/// `B` borrowed public raw buffer, integer `N` exact public constant, or nested `c[...]`): `(values c av)`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xct_entry_c_field(XaiCfgMap c, auto f, std::string id) {
  if (al_is_pair(f)) {
    return xct_entry_c_struct(c, al_nth(int64_t{1}, f), id);
  } else if (al_is_int(f)) {
    return std::make_tuple(c, xct_const(f));
  } else if (al_equal(f, "p")) {
    return std::make_tuple(c, xct_pub());
  } else if (al_equal(f, "x")) {
    return std::make_tuple(c, xct_sec());
  } else if (al_equal(f, "b")) {
    return xct_entry_av(c, "rawbuf-s", id, true);
  } else if (al_equal(f, "B")) {
    return xct_entry_av(c, "rawbuf-p", id, nullptr);
  } else {
    return std::make_tuple(c, xct_top());
  }
}

/// Level A transfer for `l.alloca (i N)`: creates a fresh field-tracked stack region whose unwritten bytes read as
/// secret (`ms = t, cs = t`, empty `fld` map) and returns an untagged public pointer at object position 0.
[[nodiscard]] XaiCfgMap xct_eval_alloca(XaiCfgMap c, std::string dst, std::vector<AlVal> args) {
  const auto n = al_if(al_is_pair(args), [&]() { return xct_imm(al_head(args)); }, [&]() { return nullptr; });
  const auto site = al_cat(al_get(c, "fn"), "@al@", dst);
  if (al_is_null(n) || (n < int64_t{1}) || (n > int64_t{65536})) {
    return xct_viol(c, al_cat(xct_where(c), ": invalid l.alloca size (fail closed)"));
  } else {
    return xct_def(
      xct_fld_init(xct_rg_put(c, site, true, true, nullptr, "obj"), site, AlMap{}),
      dst,
      xct_with_po(
        xct_mk(
          nullptr,
          int64_t{0},
          int64_t{0},
          nullptr,
          nullptr,
          al_put(AlMap{}, site, true),
          nullptr
        ),
        int64_t{0}
      )
    );
  }
}

/// Byte width of an AIR-L vector type `(type (v T N))` or `(type (vec T N))`, or 0 (fail closed) when unrecognized.
// local
[[nodiscard]] int64_t xct_vtype_bytes(auto tform) {
  if (al_is_pair(tform) &&
    al_equal(xav_air_id(al_head(tform)), "type") &&
    al_is_pair(al_tail(tform))) {
    const auto vt = al_head(al_tail(tform));
    const auto vk = al_if(al_is_pair(vt), [&]() { return xav_air_id(al_head(vt)); }, [&]() { return ""; });
    if (al_is_pair(vt) &&
      (al_equal(vk, "v") || al_equal(vk, "vec")) &&
      (xav_list_len(vt) == int64_t{3}) &&
      al_is_int(al_nth(int64_t{2}, vt)) &&
      (al_nth(int64_t{2}, vt) > int64_t{0})) {
      const auto el = xav_air_id(al_nth(int64_t{1}, vt));
      const auto eb = [&]() -> AlVal {
        if (al_equal(el, "i8") || al_equal(el, "u8")) {
          return int64_t{1};
        } else if (al_equal(el, "i16") || al_equal(el, "u16")) {
          return int64_t{2};
        } else if (al_equal(el, "i32") || al_equal(el, "u32") || al_equal(el, "f32")) {
          return int64_t{4};
        } else if (al_equal(el, "i64") ||
          al_equal(el, "u64") ||
          al_equal(el, "f64") ||
          al_equal(el, "val") ||
          al_equal(el, "ptr")) {
          return int64_t{8};
        } else {
          return int64_t{0};
        }
      }();
      if (eb > int64_t{0}) {
        return al_fx_mul(eb, al_nth(int64_t{2}, vt));
      } else {
        return int64_t{0};
      }
    } else {
      return int64_t{0};
    }
  } else {
    return int64_t{0};
  }
}

/// Level A transfer for `v.load ((type V) base off)`: checks base & offset public, reads vector bytes using exact width.
[[nodiscard]] XaiCfgMap xct_eval_vload(XaiCfgMap c, std::vector<AlVal> dsts, std::vector<AlVal> args) {
  if (xav_list_len(args) < int64_t{3}) {
    return xct_viol(c, al_cat(xct_where(c), ": malformed v.load arity (fail closed)"));
  } else {
    const auto base = xct_opnd(c, al_nth(int64_t{1}, args));
    const auto off = xct_opnd(c, al_nth(int64_t{2}, args));
    const auto w = xct_vtype_bytes(al_nth(int64_t{0}, args));
    if (!(al_truthy(xct_all_p(al_list(base, off))))) {
      return c;
    } else {
      const auto c1 = xct_addr_check(c, "v.load", base, xct_const(int64_t{0}), off);
      const auto raw = xct_objrel(base, xct_disp_of(al_nth(int64_t{2}, args)), nullptr, nullptr);
      const auto orel = al_if((w > int64_t{0}), [&]() { return xct_orel_w(raw, w); }, [&]() { return nullptr; });
      const auto [s, _fx] = xct_rg_read_loop(c1, xct_base_ids(base), orel, nullptr, true);
      return xct_def_dsts(
        c1,
        dsts,
        xct_mk(s, int64_t{0}, int64_t{0}, nullptr, nullptr, nullptr, nullptr)
      );
    }
  }
}

/// Level A transfer for `v.store ((type V) base off val)`: checks base & offset public, joins val taint using exact width.
[[nodiscard]] XaiCfgMap xct_eval_vstore(XaiCfgMap c, std::vector<AlVal> args) {
  if (xav_list_len(args) < int64_t{4}) {
    return xct_viol(c, al_cat(xct_where(c), ": malformed v.store arity (fail closed)"));
  } else {
    const auto base = xct_opnd(c, al_nth(int64_t{1}, args));
    const auto off = xct_opnd(c, al_nth(int64_t{2}, args));
    const auto val = xct_opnd(c, al_nth(int64_t{3}, args));
    const auto w = xct_vtype_bytes(al_nth(int64_t{0}, args));
    if (!(al_truthy(xct_all_p(al_list(base, off, val))))) {
      return c;
    } else {
      const auto c1 = xct_addr_check(c, "v.store", base, xct_const(int64_t{0}), off);
      const auto raw = xct_objrel(base, xct_disp_of(al_nth(int64_t{2}, args)), nullptr, nullptr);
      const auto orel = al_if((w > int64_t{0}), [&]() { return xct_orel_w(raw, w); }, [&]() { return nullptr; });
      return xct_rg_write_loop(c1, xct_base_ids(base), orel, xct_store_taint(c1, val), nullptr);
    }
  }
}

/// Exact public-only summary for OS capability probes (`getenv`, `getauxval`) in `--ct-rt` mode only:
/// rejects any secret, stack, or unattributed pointer passed to `getenv`, and fails closed on every other symbol.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xct_rt_ext_probe_apply(XaiCfgMap c, std::string name, std::vector<AlVal> args, std::string where) {
  if (!(al_truthy(al_get(c, "rt-mode")))) {
    return std::make_tuple(xct_viol(
      c,
      al_cat(where, ": external C call ", name, " forbidden outside --ct-rt (fail closed)")
    ), xct_top(), nullptr);
  } else if (al_equal(name, "getenv")) {
    const auto a0 = xct_arg(args, int64_t{0});
    const auto c1 = xct_need_pub(c, a0, "name pointer passed to getenv", where);
    const auto c2 = [&]() -> AlVal {
      if (!al_is_null(xct_so(a0))) {
        return xct_viol(c1, al_cat(where, ": stack pointer passed to getenv (fail closed)"));
      } else if (!xct_zc_attr_ptr_p(a0)) {
        return xct_viol(c1, al_cat(where, ": unattributed pointer passed to getenv (fail closed)"));
      } else if (al_truthy(xct_reach_secret_p(c1, a0))) {
        return xct_viol(c1, al_cat(where, ": secret string content passed to getenv (fail closed)"));
      } else {
        return c1;
      }
    }();
    return std::make_tuple(c2, xct_ptr_av("const", "obj"), true);
  } else if (al_equal(name, "getauxval")) {
    const auto a0 = xct_arg(args, int64_t{0});
    const auto c1 = xct_need_pub(c, a0, "type passed to getauxval", where);
    const auto c2 = al_if(al_truthy(xct_reach_secret_p(c1, a0)), [&]() { return xct_viol(c1, al_cat(where, ": secret input passed to getauxval (fail closed)")); }, [&]() { return c1; });
    return std::make_tuple(c2, xct_pub(), true);
  } else {
    return std::make_tuple(xct_viol(c, al_cat(where, ": unaudited external C call ", name, " (fail closed)")), xct_top(), nullptr);
  }
}

/// Level A transfer for `call.ext.raw ((sym NAME) (i nfixed) args...)` in `--ct-rt` mode.
[[nodiscard]] XaiCfgMap xct_eval_ext_raw(XaiCfgMap c, std::vector<AlVal> dsts, std::vector<AlVal> args) {
  const auto name = xct_sym_name(al_head(args));
  const auto avs = xct_opnds(c, al_tail(al_tail(args)));
  const auto where = xct_where(c);
  if (!al_truthy(xct_all_p(avs))) {
    return c;
  } else if (al_is_null(name)) {
    return xct_viol(c, al_cat(where, ": indirect call.ext.raw (fail closed)"));
  } else {
    const auto [c2, r, _h] = xct_rt_ext_probe_apply(c, name, avs, where);
    return xct_def_dsts(c2, dsts, r);
  }
}

/// True when every region in `rs` is attributed (not nil, not `"unk"`, not `"tcb"`).
// local
[[nodiscard]] bool xct_zc_attr_ptr_p(auto v) {
  const auto rs = xct_rs(v);
  return ((!al_is_null(rs)) &&
    al_truthy(xav_list_all_p(
      [=](std::string id) -> bool {
        return ((!(al_equal(id, "unk"))) && (!(al_equal(id, "tcb"))));
      },
      al_map_keys(rs)
    )));
}

/// Read exact aligned 8-byte `ctx` slot `off` from `ids`, verifying it exists in `fld` and is public: `(values c av ok)`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xct_zc_ctx_word(XaiCfgMap c, XaiStrList ids, int64_t off, std::string name, std::string where) {
  const auto fv = xct_fld_load(c, ids, off, int64_t{8});
  if (al_is_null(fv)) {
    return std::make_tuple(xct_viol(
      c,
      al_cat(where, ": unverified or missing ctx[", al_str(off), "] word passed to ", name, " (fail closed)")
    ), xct_top(), nullptr);
  } else if (al_truthy(xct_s(fv))) {
    return std::make_tuple(xct_viol(
      c,
      al_cat(where, ": secret ctx[", al_str(off), "] metadata word passed to ", name, " (fail closed)")
    ), fv, nullptr);
  } else {
    return std::make_tuple(c, fv, true);
  }
}

/// Verify all `offs` in `ctx` are present and public, returning `(values c words-map ok)`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xct_zc_ctx_check(XaiCfgMap c, XaiStrList ids, std::vector<AlVal> offs, std::string name, std::string where, XctAmap wm, bool ok) {
  if (al_list_empty(offs)) {
    return std::make_tuple(c, wm, ok);
  } else {
    const auto [c1, v, wok] = xct_zc_ctx_word(c, ids, al_head(offs), name, where);
    return xct_zc_ctx_check(
      c1,
      ids,
      al_tail(offs),
      name,
      where,
      al_put(wm, al_head(offs), v),
      (ok && al_truthy(wok))
    );
  }
}

/// True when `fn` is one of the 5 audited `--ct-rt` HW AEAD open wrappers whose HW leaf already discharged the
/// single `--ct-leaf`-audited MAC verdict branch.
// local
[[nodiscard]] bool xct_zc_hw_open_owner_p(std::string fn) {
  return (al_equal(fn, "rt_zc_aes_gcm_open_k") ||
    al_equal(fn, "rt_zc_aes128_gcm_open_ctx") ||
    al_equal(fn, "rt_zc_aes256_gcm_open_ctx") ||
    al_equal(fn, "rt_zc_cc_aead_hw") ||
    al_equal(fn, "rt_zc_chacha20_poly1305_open_ctx"));
}

/// Fail-closed `l.alloca` size check for a buffer pointer `pv` accessed for up to `nbytes` bytes: returns error suffix or nil.
// local
[[nodiscard]] std::optional<std::string> xct_zc_buf_alloca_err(XaiCfgMap c, auto pv, auto nbytes, std::string role, std::string name) {
  const auto alsz = al_get(c, "alsz");
  if (al_is_null(alsz) || al_is_null(xct_rs(pv))) {
    return std::nullopt;
  } else {
    const auto po = xct_po(pv);
    const auto lo = xct_po_lb(po);
    const auto hi = xct_po_ub(po);
    return xav_list_fold(
      [=](auto acc, std::string id) -> AlVal {
        if (!al_is_null(acc)) {
          return acc;
        } else {
          const auto sz = al_get(alsz, id);
          if (!al_is_int(sz)) {
            return nullptr;
          } else if ((!al_is_int(lo)) ||
            (!al_is_int(hi)) ||
            (lo < int64_t{0}) ||
            (!al_is_int(nbytes)) ||
            (nbytes < int64_t{0}) ||
            (al_fx_add(hi, nbytes) > sz)) {
            return al_cat(role, " buffer into l.alloca region ", id, " (size ", al_str(sz), ") not proven in-bounds in ", name, " (fail closed)");
          } else {
            return nullptr;
          }
        }
      },
      nullptr,
      al_map_keys(xct_rs(pv))
    );
  }
}

/// Exact CT summary for the `--ct-leaf`-audited GCM HW leaves (`rt_aead_aes128_gcm_hw`, `rt_aead_aes256_gcm_hw`) and
/// ChaCha20-Poly1305 HW leaves (`rt_aead_chacha20_avx2`, `rt_aead_chacha20_avx512`) in `--ct-rt` mode only.
/// Requires `ctx` public, attributed, at `po = 0`, every metadata word exact & public, `isdec` known 0 or 1, exact
/// fast-path zero aux slots, attributed and `alloca`-bounded `outp`/`tagp`/`ctx`, joins input taints into `outp`
/// (and `tagp` on seal), returns public 1 on seal, and returns secret `{0, 1}` on open unless explicitly declassified
/// or inside an audited `--ct-rt` HW open wrapper.
[[nodiscard]] std::tuple<AlVal, AlVal> xct_rt_zc_aead_hw(XaiCfgMap c, bool gcm_p, std::string name, std::vector<AlVal> args, std::string where) {
  const auto ctx = xct_arg(args, int64_t{0});
  const auto c1 = xct_need_pub(c, ctx, al_cat("ctx pointer passed to ", name), where);
  const auto ctx_ok = (al_equal(xct_po(ctx), int64_t{0}) && xct_zc_attr_ptr_p(ctx));
  const auto ctx_sz = (gcm_p ? int64_t{112} : int64_t{88});
  const auto ctx_ae = al_if(al_truthy(ctx_ok), [&]() { return xct_zc_buf_alloca_err(c1, ctx, ctx_sz, "ctx", name); }, [&]() { return nullptr; });
  const auto c2 = [&]() -> AlVal {
    if (!al_truthy(ctx_ok)) {
      return xct_viol(
        c1,
        al_cat(where, ": unattributed or misaligned ctx passed to ", name, " (fail closed)")
      );
    } else if (!al_is_null(ctx_ae)) {
      return xct_viol(c1, al_cat(where, ": ", ctx_ae));
    } else {
      return c1;
    }
  }();
  const auto offs = [&]() -> AlVal {
    if (gcm_p) {
      return sexp(
        int64_t{0},
        int64_t{8},
        int64_t{16},
        int64_t{24},
        int64_t{32},
        int64_t{40},
        int64_t{48},
        int64_t{56},
        int64_t{64},
        int64_t{72},
        int64_t{80},
        int64_t{88},
        int64_t{96},
        int64_t{104}
      );
    } else {
      return sexp(
        int64_t{0},
        int64_t{8},
        int64_t{16},
        int64_t{24},
        int64_t{32},
        int64_t{40},
        int64_t{48},
        int64_t{56},
        int64_t{64},
        int64_t{72},
        int64_t{80}
      );
    }
  }();
  if ((!al_truthy(ctx_ok)) || (!al_is_null(ctx_ae))) {
    return std::make_tuple(c2, xct_sec());
  } else {
    const auto [c3, wm, ok] = xct_zc_ctx_check(c2, xct_base_ids(ctx), offs, name, where, AlMap{}, true);
    if (!al_truthy(ok)) {
      return std::make_tuple(c3, xct_sec());
    } else {
      const auto kp = al_get(wm, int64_t{0});
      const auto np = al_get(wm, int64_t{8});
      const auto ap = al_get(wm, int64_t{16});
      const auto inp = al_get(wm, int64_t{32});
      const auto ilen = al_get(wm, int64_t{40});
      const auto outp = al_get(wm, int64_t{48});
      const auto tagp = al_get(wm, int64_t{56});
      const auto isdec = al_get(wm, int64_t{64});
      const auto dec_known = al_and(
        xct_known_p(isdec),
        [&]() -> AlVal {
          return ((xct_ko(isdec) == int64_t{0}) || (xct_ko(isdec) == int64_t{1}));
        }
      );
      const auto fast_ok = [&]() -> AlVal {
        if (gcm_p) {
          return al_and(
            xct_known_p(al_get(wm, int64_t{88})),
            [&]() -> AlVal {
              return al_and(
                (xct_ko(al_get(wm, int64_t{88})) == int64_t{0}),
                [&]() -> AlVal {
                  return al_and(
                    xct_known_p(al_get(wm, int64_t{96})),
                    [&]() -> AlVal {
                      return al_and(
                        (xct_ko(al_get(wm, int64_t{96})) == int64_t{0}),
                        [&]() -> AlVal {
                          return al_and(
                            xct_known_p(al_get(wm, int64_t{104})),
                            [&]() -> AlVal {
                              return (xct_ko(al_get(wm, int64_t{104})) == int64_t{0});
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
        } else {
          return al_and(
            xct_known_p(al_get(wm, int64_t{72})),
            [&]() -> AlVal {
              return (xct_ko(al_get(wm, int64_t{72})) == int64_t{0});
            }
          );
        }
      }();
      const auto c4a = [&]() -> AlVal {
        if (al_truthy(dec_known)) {
          return c3;
        } else {
          return xct_viol(
            c3,
            al_cat(where, ": non-constant or out-of-range isdec in ctx passed to ", name, " (fail closed)")
          );
        }
      }();
      const auto c4 = [&]() -> AlVal {
        if (al_truthy(fast_ok)) {
          return c4a;
        } else {
          return xct_viol(
            c4a,
            al_cat(where, ": non-zero auxiliary ctx slot outside exact ZC fast path in ", name, " (fail closed)")
          );
        }
      }();
      const auto dst_ok = (xct_zc_attr_ptr_p(outp) && xct_zc_attr_ptr_p(tagp));
      const auto out_ae = xct_zc_buf_alloca_err(
        c4,
        outp,
        al_if(al_truthy(xct_known_p(ilen)), [&]() { return xct_ko(ilen); }, [&]() { return nullptr; }),
        "out",
        name
      );
      const auto tag_ae = xct_zc_buf_alloca_err(c4, tagp, int64_t{16}, "tag", name);
      const auto c5 = [&]() -> AlVal {
        if (!al_truthy(dst_ok)) {
          return xct_viol(
            c4,
            al_cat(where, ": unattributed out/tag pointer in ctx passed to ", name, " (fail closed)")
          );
        } else if (!al_is_null(out_ae)) {
          return xct_viol(c4, al_cat(where, ": ", out_ae));
        } else if (!al_is_null(tag_ae)) {
          return xct_viol(c4, al_cat(where, ": ", tag_ae));
        } else {
          return c4;
        }
      }();
      const auto in_ids = al_append(xct_base_ids(kp), al_append(xct_base_ids(np), al_append(xct_base_ids(ap), al_append(xct_base_ids(inp), xct_base_ids(tagp)))));
      const auto [cs, _cfx] = xct_rg_read_loop(c5, in_ids, nullptr, nullptr, true);
      const auto c6 = xct_rg_write_loop(c5, xct_base_ids(outp), nullptr, cs, nullptr);
      const auto open_only = al_and(dec_known, [&]() -> AlVal { return (xct_ko(isdec) == int64_t{1}); });
      const auto c7 = al_if(al_truthy(open_only), [&]() { return c6; }, [&]() { return xct_rg_write_loop(c6, xct_base_ids(tagp), nullptr, cs, nullptr); });
      const auto fn = al_get(c, "fn");
      const auto pub_open = al_and(
        open_only,
        [&]() -> AlVal {
          return al_or(
            xct_declass_p(c, fn),
            [&]() -> AlVal {
              return al_and(al_get(c, "rt-mode"), [&]() -> AlVal { return xct_zc_hw_open_owner_p(fn); });
            }
          );
        }
      );
      const auto ret = [&]() -> AlVal {
        if (al_truthy(dec_known) && (xct_ko(isdec) == int64_t{0})) {
          return xct_const(int64_t{1});
        } else if (al_truthy(pub_open)) {
          return xct_mk(nullptr, int64_t{65534}, int64_t{0}, true, true, nullptr, nullptr);
        } else {
          return xct_mk(true, int64_t{65534}, int64_t{0}, true, true, nullptr, nullptr);
        }
      }();
      return std::make_tuple(c7, ret);
    }
  }
}

/// Exact CT summary for `--ct-leaf`-audited void leaf `rt_sha256_blocks_shani(st, blk, nblks)` (`--ct-rt` only):
/// requires all 3 args public, `st` attributed and `alloca`-bounded; joins `st` + `blk` taints into `st`.
/// Returns `(xct-sec)` because the void leaf leaves `rax`/`x0` unmodified (preventing laundering and branch pruning).
[[nodiscard]] std::tuple<AlVal, AlVal> xct_rt_zc_shani(XaiCfgMap c, std::string name, std::vector<AlVal> args, std::string where) {
  const auto st = xct_arg(args, int64_t{0});
  const auto blk = xct_arg(args, int64_t{1});
  const auto nblks = xct_arg(args, int64_t{2});
  const auto c1 = xct_need_pub(
    xct_need_pub(
      xct_need_pub(c, st, al_cat("state pointer passed to ", name), where),
      blk,
      al_cat("block pointer passed to ", name),
      where
    ),
    nblks,
    al_cat("block count passed to ", name),
    where
  );
  const auto st_ok = xct_zc_attr_ptr_p(st);
  const auto st_ae = al_if(al_truthy(st_ok), [&]() { return xct_zc_buf_alloca_err(c1, st, int64_t{32}, "state", name); }, [&]() { return nullptr; });
  const auto blk_ae = xct_zc_buf_alloca_err(
    c1,
    blk,
    al_if(al_truthy(xct_known_p(nblks)), [&]() { return al_fx_mul(xct_ko(nblks), int64_t{64}); }, [&]() { return nullptr; }),
    "block",
    name
  );
  const auto c2 = [&]() -> AlVal {
    if (!al_truthy(st_ok)) {
      return xct_viol(
        c1,
        al_cat(where, ": unattributed state pointer passed to ", name, " (fail closed)")
      );
    } else if (!al_is_null(st_ae)) {
      return xct_viol(c1, al_cat(where, ": ", st_ae));
    } else if (!al_is_null(blk_ae)) {
      return xct_viol(c1, al_cat(where, ": ", blk_ae));
    } else {
      return c1;
    }
  }();
  const auto [cs, _cfx] = xct_rg_read_loop(
    c2,
    al_append(xct_base_ids(st), xct_base_ids(blk)),
    nullptr,
    nullptr,
    true
  );
  return std::make_tuple(xct_rg_write_loop(c2, xct_base_ids(st), nullptr, cs, nullptr), xct_sec());
}

/// Conservatively record an arbitrary raw-pointer secret write from `rt_ffi_zc_*`: kills every field-tracked
/// slot and taints every non-TCB heap/global/borrowed-buffer region in `c["store"]` without poisoning `TCB[504]`
/// stack guards or `TCB[512..]` extra-argument spill words.
// local
[[nodiscard]] XaiCfgMap xct_zc_ffi_taint_mem(XaiCfgMap c) {
  const auto c1 = xav_list_fold(
    [=](XaiCfgMap acc, std::string id) -> XaiCfgMap {
      return xct_fld_kill(acc, id);
    },
    c,
    al_map_keys(al_get(c, "fld"))
  );
  return xav_list_fold(
    [=](XaiCfgMap acc, std::string id) -> XaiCfgMap {
      if (al_equal(id, "tcb")) {
        return acc;
      } else {
        return xct_rg_put(xct_mark_dhdr(acc, id), id, true, true, nullptr, "obj");
      }
    },
    c1,
    al_map_keys(al_get(c1, "store"))
  );
}

/// Exact CT summary for the 8 boxed `!ffi` zero-copy crypto builtins (`rt_ffi_zc_*`):
/// requires all 4 / 6 / 12 boxed `(ptr, len)` arguments public (never secret pointers or secret lengths), conservatively
/// applies an unattributed secret memory write over all non-TCB heap/global/buffer regions (killing all `fld` slots),
/// and returns a secret fixnum on `*_open` unless explicitly `--ct-declassify`'d.
[[nodiscard]] std::tuple<AlVal, AlVal> xct_rt_zc_ffi(XaiCfgMap c, std::string name, std::vector<AlVal> args, std::string where) {
  const auto n = [&]() -> AlVal {
    if (al_equal(name, "rt_ffi_zc_sha256")) {
      return int64_t{4};
    } else if (al_equal(name, "rt_ffi_zc_hmac_sha256")) {
      return int64_t{6};
    } else {
      return int64_t{12};
    }
  }();
  const auto c1 = al_if((xav_list_len(args) < n), [&]() { return xct_viol(c, al_cat(where, ": missing arguments to ", name, " (fail closed)")); }, [&]() { return xct_rt_zc_ffi_chk(c, args, int64_t{0}, n, name, where); });
  const auto c2 = xct_zc_ffi_taint_mem(c1);
  const auto open_p = xav_str_ends_with_p(name, "_open");
  const auto sec_ret = al_and(open_p, [&]() -> AlVal { return (!(al_truthy(xct_declass_p(c, al_get(c, "fn"))))); });
  return std::make_tuple(c2, xct_fixnum_av(sec_ret));
}

/// Check that boxed arguments `i..n-1` of `rt_ffi_zc_*` are public values carrying no secret pointer targets.
// local
[[nodiscard]] XaiCfgMap xct_rt_zc_ffi_chk(XaiCfgMap c, std::vector<AlVal> args, int64_t i, int64_t n, std::string name, std::string where) {
  if (i >= n) {
    return c;
  } else {
    const auto v = xct_arg(args, i);
    const auto c1 = xct_need_pub(c, v, al_cat("argument #", al_str(i), " passed to ", name), where);
    const auto c2 = [&]() -> AlVal {
      if ((!al_is_null(xct_rs(v))) && al_truthy(xct_reach_secret_p(c1, v))) {
        return xct_viol(
          c1,
          al_cat(where, ": argument #", al_str(i), " reaching secret heap data passed to ", name, " (fail closed)")
        );
      } else {
        return c1;
      }
    }();
    return xct_rt_zc_ffi_chk(c2, args, al_fx_add(i, int64_t{1}), n, name, where);
  }
}

/// Number of extra arguments spilled to TCB `[512 + 8*k]` for a runtime helper on `arch` ("x64": >6, "a64": >8).
[[nodiscard]] int64_t xcb_rt_extra_arg_n(std::string name, std::string arch) {
  const auto kind = xct_rt_kind(name);
  const auto nreg = xcb_nreg(arch);
  if (al_equal(kind, "sslot-quic-seal")) {
    if (nreg < int64_t{8}) {
      return al_fx_sub(int64_t{8}, nreg);
    } else {
      return int64_t{0};
    }
  } else if (al_equal(kind, "argon2-fill") ||
    al_equal(kind, "sslot-seal-into") ||
    al_equal(kind, "sslot-open-into") ||
    al_equal(kind, "sslot-quic-open")) {
    if (nreg < int64_t{7}) {
      return al_fx_sub(int64_t{7}, nreg);
    } else {
      return int64_t{0};
    }
  } else if (al_equal(kind, "zc-ffi-aead")) {
    return al_fx_sub(int64_t{12}, nreg);
  } else {
    return int64_t{0};
  }
}

/// Load `k` extra arguments from TCB `[512 + 8*i]` (`i = 0..k-1`), appending them onto `acc`: `(values c args)`.
[[nodiscard]] std::tuple<AlVal, AlVal> xcb_rt_load_extra(XaiCfgMap c, auto st, int64_t i, int64_t k, std::string where, std::vector<AlVal> acc) {
  if (i >= k) {
    return std::make_tuple(c, xav_append_fast(acc, nullptr));
  } else {
    const auto [c1, v] = xcb_tc_path_load(c, st, al_fx_add(int64_t{512}, al_fx_mul(int64_t{8}, i)), where);
    return xcb_rt_load_extra(
      c1,
      st,
      al_fx_add(i, int64_t{1}),
      k,
      where,
      xav_append_fast(acc, al_list(v))
    );
  }
}

/// Scan AIR-L function form `f` for all `(l.alloca (i N))` sizes (16-byte aligned), in block/instruction order.
// local
[[nodiscard]] std::vector<AlVal> xcb_scan_alloca_blks(auto bs, auto acc) {
  if (al_is_null(bs)) {
    return al_reverse(acc);
  } else {
    const auto b = al_head(bs);
    if (al_is_pair(b) &&
      al_equal(xav_air_id(al_head(b)), "block") &&
      (xav_list_len(b) >= int64_t{4})) {
      return xcb_scan_alloca_blks(
        al_tail(bs),
        xcb_scan_alloca_insts(al_tail(al_tail(al_tail(b))), acc)
      );
    } else {
      return xcb_scan_alloca_blks(al_tail(bs), acc);
    }
  }
}

/// Scan one block's forms for `l.alloca (i N)` instructions, consing 16-byte aligned sizes onto `acc`.
// local
[[nodiscard]] std::vector<AlVal> xcb_scan_alloca_insts(auto forms, auto acc) {
  if (!al_is_pair(forms)) {
    return al_narrow<std::vector<AlVal>>(acc);
  } else {
    const auto [ok, p, _err] = xav_air_parse_inst(al_head(forms));
    if (al_truthy(ok) &&
      al_equal(al_nth(int64_t{1}, p), "l.alloca") &&
      al_is_pair(al_nth(int64_t{2}, p))) {
      const auto n = xct_imm(al_head(al_nth(int64_t{2}, p)));
      if ((!al_is_null(n)) && (n > int64_t{0})) {
        return xcb_scan_alloca_insts(
          al_tail(forms),
          al_cons((al_fx_add(n, int64_t{15}) & int64_t{-16}), acc)
        );
      } else {
        return xcb_scan_alloca_insts(al_tail(forms), acc);
      }
    } else {
      return xcb_scan_alloca_insts(al_tail(forms), acc);
    }
  }
}

/// Scan AIR-L blocks for the maximum call argument count (to compute exact Tier-2 outgoing stack area `t2-out`).
// local
[[nodiscard]] int64_t xcb_scan_max_call_blks(auto bs, int64_t mx) {
  if (al_is_null(bs)) {
    return mx;
  } else {
    const auto b = al_head(bs);
    if (al_is_pair(b) &&
      al_equal(xav_air_id(al_head(b)), "block") &&
      (xav_list_len(b) >= int64_t{4})) {
      return xcb_scan_max_call_blks(
        al_tail(bs),
        xcb_scan_max_call_insts(al_tail(al_tail(al_tail(b))), mx)
      );
    } else {
      return xcb_scan_max_call_blks(al_tail(bs), mx);
    }
  }
}

/// Scan one AIR-L block's instructions for maximum call argument count.
// local
[[nodiscard]] int64_t xcb_scan_max_call_insts(auto forms, int64_t mx) {
  if (!al_is_pair(forms)) {
    return mx;
  } else {
    const auto [ok, p, _err] = xav_air_parse_inst(al_head(forms));
    const auto op = al_if(al_truthy(ok), [&]() { return al_nth(int64_t{1}, p); }, [&]() { return ""; });
    const auto na = [&]() -> AlVal {
      if (al_equal(op, "call") ||
        al_equal(op, "call.rt") ||
        al_equal(op, "call.dir") ||
        al_equal(op, "call.ind") ||
        al_equal(op, "tailcall") ||
        al_equal(op, "tailcall.dir")) {
        return al_fx_sub(xav_list_len(al_nth(int64_t{2}, p)), int64_t{1});
      } else {
        return int64_t{0};
      }
    }();
    return xcb_scan_max_call_insts(
      al_tail(forms),
      al_if((na > mx), [&]() { return na; }, [&]() { return mx; })
    );
  }
}

/// Verify the MIR function prologue's actual stack-pointer reservation below `fp`, returning exact byte size or -1.
// local
[[nodiscard]] int64_t xcb_prol_frame_sz(auto iv, bool a64_p) {
  const auto n = al_len(iv);
  if (a64_p) {
    if ((n >= int64_t{3}) &&
      al_is_pair(al_at_c<1>(iv)) &&
      al_eq(al_head(al_at_c<1>(iv)), al_sym("stp-pre")) &&
      al_equal(al_nth(int64_t{1}, al_at_c<1>(iv)), int64_t{29}) &&
      al_equal(al_nth(int64_t{2}, al_at_c<1>(iv)), int64_t{30}) &&
      al_is_pair(al_at_c<2>(iv)) &&
      al_eq(al_head(al_at_c<2>(iv)), al_sym("mov-rr")) &&
      al_equal(al_nth(int64_t{1}, al_at_c<2>(iv)), int64_t{29}) &&
      al_equal(al_nth(int64_t{2}, al_at_c<2>(iv)), int64_t{31})) {
      return xcb_prol_a64_loop(iv, int64_t{3}, n, int64_t{0});
    } else {
      return int64_t{-1};
    }
  } else if ((n >= int64_t{3}) &&
    al_is_pair(al_at_c<1>(iv)) &&
    al_equal(al_nth(int64_t{0}, al_at_c<1>(iv)), int64_t{18}) &&
    al_equal(al_nth(int64_t{1}, al_at_c<1>(iv)), int64_t{5}) &&
    al_is_pair(al_at_c<2>(iv)) &&
    al_equal(al_nth(int64_t{0}, al_at_c<2>(iv)), int64_t{1}) &&
    al_equal(al_nth(int64_t{1}, al_at_c<2>(iv)), int64_t{5}) &&
    al_equal(al_nth(int64_t{2}, al_at_c<2>(iv)), int64_t{4})) {
    return xcb_prol_x64_loop(iv, int64_t{3}, n, int64_t{0});
  } else {
    return int64_t{-1};
  }
}

/// Accumulate x86-64 prologue `push imm` (`op 20`) / `sub rsp, k` (`op 12`) reservation after `mov rbp, rsp`.
// local
[[nodiscard]] int64_t xcb_prol_x64_loop(auto iv, int64_t i, int64_t n, int64_t acc) {
  if ((i >= n) || (i > int64_t{8})) {
    return acc;
  } else {
    const auto ins = al_at(iv, i);
    if (al_is_pair(ins) &&
      al_equal(al_nth(int64_t{0}, ins), int64_t{20}) &&
      (xav_list_len(ins) == int64_t{2})) {
      return xcb_prol_x64_loop(iv, al_fx_add(i, int64_t{1}), n, al_fx_add(acc, int64_t{8}));
    } else if (al_is_pair(ins) &&
      al_equal(al_nth(int64_t{0}, ins), int64_t{12}) &&
      (xav_list_len(ins) == int64_t{3}) &&
      al_equal(al_nth(int64_t{1}, ins), int64_t{4}) &&
      al_is_int(al_nth(int64_t{2}, ins)) &&
      (al_nth(int64_t{2}, ins) >= int64_t{0})) {
      return xcb_prol_x64_loop(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        al_fx_add(acc, al_nth(int64_t{2}, ins))
      );
    } else {
      return acc;
    }
  }
}

/// Accumulate AArch64 prologue `sub-i`/`sub-i12 sp, sp, k` reservation after `mov x29, sp`.
// local
[[nodiscard]] int64_t xcb_prol_a64_loop(auto iv, int64_t i, int64_t n, int64_t acc) {
  if ((i >= n) || (i > int64_t{8})) {
    return acc;
  } else {
    const auto ins = al_at(iv, i);
    if (al_is_pair(ins) &&
      al_eq(al_head(ins), al_sym("sub-i")) &&
      (xav_list_len(ins) == int64_t{4}) &&
      al_equal(al_nth(int64_t{1}, ins), int64_t{31}) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{31}) &&
      al_is_int(al_nth(int64_t{3}, ins)) &&
      (al_nth(int64_t{3}, ins) >= int64_t{0})) {
      return xcb_prol_a64_loop(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        al_fx_add(acc, al_nth(int64_t{3}, ins))
      );
    } else if (al_is_pair(ins) &&
      al_eq(al_head(ins), al_sym("sub-i12")) &&
      (xav_list_len(ins) == int64_t{4}) &&
      al_equal(al_nth(int64_t{1}, ins), int64_t{31}) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{31}) &&
      al_is_int(al_nth(int64_t{3}, ins)) &&
      (al_nth(int64_t{3}, ins) >= int64_t{0})) {
      return xcb_prol_a64_loop(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        al_fx_add(acc, al_fx_mul(al_nth(int64_t{3}, ins), int64_t{4096}))
      );
    } else {
      return acc;
    }
  }
}

/// Build per-function `l.alloca` map `entry_sp_off -> size` and `altop` boundary for `--ct-rt` MIR function `lbl`:
/// verifies the MIR prologue's actual stack reservation equals `tot` and accounts for Tier-2 outgoing stack args.
/// Returns `(values almap altop)` (both nil on mismatch, when `rt-mode` is off, or when the function has no `l.alloca`).
[[nodiscard]] std::tuple<AlVal, AlVal> xcb_build_alloca_map(XaiCfgMap c, std::string lbl, int64_t tot, auto iv) {
  if (!(al_truthy(al_get(c, "rt-mode")))) {
    return std::make_tuple(nullptr, nullptr);
  } else {
    const auto fname = al_map_get_or(al_get(c, "mnames"), lbl, lbl);
    const auto afn = al_get(al_get(c, "afns"), fname);
    const auto sizes = al_if((al_is_pair(afn) && (xav_list_len(afn) >= int64_t{4})), [&]() { return xcb_scan_alloca_blks(al_tail(al_tail(al_tail(afn))), nullptr); }, [&]() { return nullptr; });
    if (al_list_empty(sizes)) {
      return std::make_tuple(nullptr, nullptr);
    } else {
      const auto a64_p = al_equal(al_get(c, "arch"), "a64");
      const auto prol = xcb_prol_frame_sz(iv, al_truthy(a64_p));
      if ((tot <= int64_t{0}) || (!(prol == tot))) {
        return std::make_tuple(nullptr, nullptr);
      } else {
        const auto fp_off = (al_truthy(a64_p) ? int64_t{-16} : int64_t{-8});
        const auto nreg = (al_truthy(a64_p) ? int64_t{8} : int64_t{6});
        const auto mxa = xcb_scan_max_call_blks(al_tail(al_tail(al_tail(afn))), int64_t{0});
        const auto extra = al_if((mxa > nreg), [&]() { return al_fx_sub(mxa, nreg); }, [&]() { return int64_t{0}; });
        const auto t2_out = al_if((extra > int64_t{0}), [&]() { return (al_fx_add(al_fx_mul(extra, int64_t{8}), int64_t{15}) & int64_t{-16}); }, [&]() { return int64_t{0}; });
        const auto base = al_fx_sub(fp_off, al_fx_sub(tot, t2_out));
        if (t2_out > tot) {
          return std::make_tuple(nullptr, nullptr);
        } else {
          return xcb_build_alloca_loop(sizes, base, fp_off, AlMap{});
        }
      }
    }
  }
}

/// Accumulate `(lo -> size)` entries from `cur` upward; fails closed (`nil`) if allocas would exceed `fp-off`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xcb_build_alloca_loop(std::vector<AlVal> sizes, int64_t cur, int64_t fp_off, XctAmap m) {
  if (al_list_empty(sizes)) {
    if (cur <= fp_off) {
      return std::make_tuple(m, cur);
    } else {
      return std::make_tuple(nullptr, nullptr);
    }
  } else {
    const auto sz = al_head(sizes);
    return xcb_build_alloca_loop(al_tail(sizes), al_fx_add(cur, sz), fp_off, al_put(m, cur, sz));
  }
}

/// Check whether computing `so + disp` into a non-SP register in `--ct-rt` mode materializes an exact `l.alloca`
/// buffer base from `c["almap"]`: returns `(values c av)` when matched, else `(values c nil)`.
[[nodiscard]] std::tuple<AlVal, AlVal> xcb_try_alloca_mat(XaiCfgMap c, auto base, int64_t disp) {
  const auto almap = al_get(c, "almap");
  const auto so = xct_so(base);
  if (al_is_null(almap) || al_is_null(so)) {
    return std::make_tuple(c, nullptr);
  } else {
    const auto eff = xcb_fx_add(so, disp);
    const auto sz = al_if(al_is_null(eff), [&]() { return nullptr; }, [&]() { return al_get(almap, eff); });
    if (al_is_null(sz)) {
      return std::make_tuple(c, nullptr);
    } else {
      const auto id = al_cat("al:", al_get(c, "fn"), "@", al_str(eff));
      const auto c1 = xct_fld_init(xct_rg_put(c, id, true, true, nullptr, "obj"), id, AlMap{});
      const auto c2 = al_put(c1, "alsz", al_put(al_map_get_or(c1, "alsz", AlMap{}), id, sz));
      return std::make_tuple(c2, xct_with_po(
        xct_mk(
          nullptr,
          int64_t{0},
          int64_t{0},
          nullptr,
          nullptr,
          al_put(AlMap{}, id, true),
          nullptr
        ),
        int64_t{0}
      ));
    }
  }
}

/// Sound bounds check on an access `[ab + disp (+ ix*sc)]` of width `w` when `ids` includes any `al:...` region.
/// Evaluates raw `raw-orel` (before `xct-orel-w`) and indexed offsets: returns `(values oerr widen-p)` where `oerr`
/// flags a provably out-of-bounds constant access and `widen-p` flags an unproved dynamic/indexed access that must
/// conservatively widen across all `al:...` regions and active stack slots.
[[nodiscard]] std::tuple<AlVal, AlVal> xcb_alloca_access_check(XaiCfgMap c, XaiStrList ids, auto ab, int64_t ix, auto ixv, int64_t sc, int64_t disp, auto raw_orel, int64_t w) {
  const auto alsz = al_get(c, "alsz");
  if (al_is_null(alsz) ||
    (!(al_truthy(xav_list_any_p(
      [=](std::string id) -> bool {
        return al_has(alsz, id);
      },
      ids
    ))))) {
    return std::make_tuple(nullptr, nullptr);
  } else {
    const auto po = xct_po(ab);
    const auto exact_off = [&]() -> AlVal {
      if ((ix < int64_t{0}) && al_is_int(raw_orel)) {
        return raw_orel;
      } else if ((ix >= int64_t{0}) && al_is_int(po) && (!al_is_null(ixv)) && al_truthy(xct_known_p(ixv))) {
        const auto k = xct_ko(ixv);
        const auto p1 = xcb_fx_add(po, disp);
        if (al_is_null(p1) || (k < int64_t{0}) || (k > int64_t{67108864})) {
          return nullptr;
        } else {
          return xcb_fx_add(p1, al_fx_mul(k, sc));
        }
      } else {
        return nullptr;
      }
    }();
    const auto bnd_hi = [&]() -> AlVal {
      if (!al_is_null(exact_off)) {
        return nullptr;
      } else if ((ix < int64_t{0}) &&
        al_is_pair(raw_orel) &&
        al_is_int(al_tail(raw_orel)) &&
        (al_head(raw_orel) >= int64_t{0})) {
        return xcb_fx_add(al_tail(raw_orel), w);
      } else if ((ix >= int64_t{0}) &&
        al_is_int(xct_po_lb(po)) &&
        al_is_int(xct_po_ub(po)) &&
        (!al_is_null(ixv)) &&
        al_truthy(xct_nn(ixv)) &&
        al_is_int(xct_max_of(ixv)) &&
        (xct_max_of(ixv) <= int64_t{67108864})) {
        const auto lo1 = xcb_fx_add(xct_po_lb(po), disp);
        const auto hi1 = xcb_fx_add(xct_po_ub(po), disp);
        if ((!al_is_null(lo1)) && (lo1 >= int64_t{0}) && (!al_is_null(hi1))) {
          return xcb_fx_add(hi1, al_fx_add(al_fx_mul(xct_max_of(ixv), sc), w));
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    }();
    return xcb_alloca_chk_ids(alsz, ids, exact_off, bnd_hi, w, nullptr, false);
  }
}

/// Fold helper for `xcb-alloca-access-check` over `ids`: `(values oerr widen-p)`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xcb_alloca_chk_ids(auto alsz, XaiStrList ids, auto exact_off, auto bnd_hi, int64_t w, auto oerr, bool widen) {
  if (al_is_null(ids)) {
    return std::make_tuple(oerr, widen);
  } else {
    const auto id = al_head(ids);
    const auto sz = al_get(alsz, id);
    if (!al_is_int(sz)) {
      return xcb_alloca_chk_ids(alsz, al_tail(ids), exact_off, bnd_hi, w, oerr, widen);
    } else if (al_is_int(exact_off)) {
      if ((exact_off < int64_t{0}) || (al_fx_add(exact_off, w) > sz)) {
        return std::make_tuple(al_cat("out-of-bounds access [", al_str(exact_off), "..", al_str(al_fx_add(exact_off, w)), ") on l.alloca region ", id, " (size ", al_str(sz), ") (fail closed)"), true);
      } else {
        return xcb_alloca_chk_ids(alsz, al_tail(ids), exact_off, bnd_hi, w, oerr, widen);
      }
    } else if (al_is_int(bnd_hi) && (bnd_hi <= sz)) {
      return xcb_alloca_chk_ids(alsz, al_tail(ids), exact_off, bnd_hi, w, oerr, widen);
    } else {
      return xcb_alloca_chk_ids(alsz, al_tail(ids), exact_off, bnd_hi, w, oerr, true);
    }
  }
}

/// Return all `al:...` region ids in `c["alsz"]` appended onto `ids` (for conservative dynamic-offset widening).
[[nodiscard]] XaiStrList xcb_alloca_all_ids(XaiCfgMap c, XaiStrList ids) {
  const auto alsz = al_get(c, "alsz");
  if (al_is_null(alsz)) {
    return ids;
  } else {
    return al_append(al_map_keys(alsz), ids);
  }
}

/// True when any tracked active stack slot in `st` holds a secret value (used when widening an unproved dynamic `al:` load).
[[nodiscard]] bool xcb_any_stack_sec_p(auto st) {
  return al_truthy(xav_list_any_p(
    [=](int64_t a) -> bool {
      return al_truthy(xct_s(al_get(al_at_c<2>(st), a)));
    },
    al_map_keys(al_at_c<2>(st))
  ));
}

/// Fail-closed disjointness check on a direct stack access `[off, off + w)` in a function with `l.alloca` buffers.
[[nodiscard]] std::optional<std::string> xcb_alloca_spill_err(XaiCfgMap c, int64_t off, int64_t w) {
  const auto altop = al_get(c, "altop");
  if (al_is_int(altop) && (off < altop)) {
    return al_cat("direct stack spill [", al_str(off), "..", al_str(al_fx_add(off, w)), ") overlaps l.alloca area below ", al_str(altop), " (fail closed)");
  } else {
    return std::nullopt;
  }
}

/// Level B x86-64 MIR transfer for opcodes 54 (`rep movsb`), 55 (`rep movsq`), and 73 (`lock xchg [b+disp], r`).
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xcb_step_zc_ops(XaiCfgMap c, auto st, auto ins, int64_t idx) {
  const auto op = al_nth(int64_t{0}, ins);
  const auto al = xav_list_len(ins);
  if ((op == int64_t{54}) || (op == int64_t{55})) {
    if (!(al == int64_t{1})) {
      return std::make_tuple(xct_viol(c, al_cat(xcb_where(c, idx), ": malformed rep movs arity (fail closed)")), st, int64_t{3}, nullptr);
    } else {
      const auto dv = xcb_reg(st, int64_t{7});
      const auto sv = xcb_reg(st, int64_t{6});
      const auto cv = xcb_reg(st, int64_t{1});
      const auto step = ((op == int64_t{55}) ? int64_t{8} : int64_t{1});
      const auto nbytes = [&]() -> AlVal {
        if (al_truthy(xct_known_p(cv))) {
          return al_fx_mul(xct_ko(cv), step);
        } else if (al_truthy(xct_nn(cv)) &&
          al_is_int(xct_max_of(cv)) &&
          (xct_max_of(cv) <= int64_t{67108864})) {
          return al_fx_mul(xct_max_of(cv), step);
        } else {
          return nullptr;
        }
      }();
      const auto where = xcb_where(c, idx);
      const auto c1 = xct_need_pub(
        xct_need_pub(
          xct_need_pub(c, dv, "destination pointer in rep movs", where),
          sv,
          "source pointer in rep movs",
          where
        ),
        cv,
        "count in rep movs",
        where
      );
      const auto tc_hit = al_or(xca_tc_p(dv), [&]() -> AlVal { return xca_tc_p(sv); });
      const auto d_ae = xct_zc_buf_alloca_err(c1, dv, nbytes, "destination", "rep movs");
      const auto s_ae = xct_zc_buf_alloca_err(c1, sv, nbytes, "source", "rep movs");
      const auto c2 = [&]() -> AlVal {
        if (al_truthy(tc_hit)) {
          return xct_viol(c1, al_cat(where, ": rep movs through TCB pointer (fail closed)"));
        } else if (!al_is_null(xct_so(dv))) {
          return xct_viol(c1, al_cat(where, ": rep movs into unpartitioned stack frame (fail closed)"));
        } else if (!al_is_null(xct_so(sv))) {
          return xct_viol(c1, al_cat(where, ": rep movs from unpartitioned stack frame (fail closed)"));
        } else if (!al_is_null(d_ae)) {
          return xct_viol(c1, al_cat(where, ": ", d_ae));
        } else if (!al_is_null(s_ae)) {
          return xct_viol(c1, al_cat(where, ": ", s_ae));
        } else {
          return c1;
        }
      }();
      const auto [rs0, _rfx] = xct_rg_read_loop(
        c2,
        al_if(al_is_null(s_ae), [&]() { return xct_base_ids(sv); }, [&]() { return xcb_alloca_all_ids(c2, xct_base_ids(sv)); }),
        nullptr,
        nullptr,
        true
      );
      const auto rs = al_or(rs0, [&]() -> AlVal { return ((!al_is_null(s_ae)) && xcb_any_stack_sec_p(st)); });
      const auto dids0 = xct_base_ids(dv);
      const auto unk_d = al_or(
        tc_hit,
        [&]() -> AlVal {
          return al_or(
            (!al_is_null(d_ae)),
            [&]() -> AlVal {
              return xav_list_any_p(
                [=](std::string id) -> bool {
                  return al_equal(id, "unk");
                },
                dids0
              );
            }
          );
        }
      );
      const auto dids = [&]() -> AlVal {
        if (!al_is_null(d_ae)) {
          return al_cons("unk", xcb_alloca_all_ids(c2, dids0));
        } else if (al_truthy(tc_hit)) {
          return al_cons("unk", dids0);
        } else {
          return dids0;
        }
      }();
      const auto c3 = xct_rg_write_loop(c2, dids, nullptr, rs, nullptr);
      const auto ndv = xct_mk(xct_s(dv), int64_t{0}, int64_t{0}, nullptr, nullptr, xct_mem_rs(dv), nullptr);
      const auto nsv = xct_mk(xct_s(sv), int64_t{0}, int64_t{0}, nullptr, nullptr, xct_mem_rs(sv), nullptr);
      const auto st1 = xcb_set(
        xcb_set(xcb_set(st, int64_t{1}, xct_const(int64_t{0})), int64_t{7}, ndv),
        int64_t{6},
        nsv
      );
      if (al_truthy(unk_d)) {
        const auto [c4, st4] = xcb_unk_store(
          c3,
          st1,
          xct_mk(rs, int64_t{0}, int64_t{0}, nullptr, nullptr, xct_unk_rs(), nullptr)
        );
        return std::make_tuple(c4, st4, int64_t{0}, nullptr);
      } else {
        return std::make_tuple(c3, st1, int64_t{0}, nullptr);
      }
    }
  } else if (op == int64_t{73}) {
    if (!((al == int64_t{4}) &&
      al_truthy(xav_reg_ok_p(al_nth(int64_t{1}, ins))) &&
      al_truthy(xav_i32_ok_p(al_nth(int64_t{2}, ins))) &&
      al_truthy(xav_reg_ok_p(al_nth(int64_t{3}, ins))))) {
      return std::make_tuple(xct_viol(c, al_cat(xcb_where(c, idx), ": invalid operand in lock xchg (fail closed)")), st, int64_t{3}, nullptr);
    } else {
      const auto b = al_nth(int64_t{1}, ins);
      const auto disp = al_nth(int64_t{2}, ins);
      const auto r = al_nth(int64_t{3}, ins);
      const auto [c1, old] = xcb_load(c, st, b, int64_t{-1}, disp, int64_t{8}, nullptr, idx);
      const auto [c2, st2] = xcb_store(c1, st, b, int64_t{-1}, disp, int64_t{8}, xcb_reg(st, r), idx);
      return std::make_tuple(c2, xcb_set_vn(st2, r, old, xcb_fresh(idx)), int64_t{0}, nullptr);
    }
  } else {
    return std::make_tuple(xct_viol(
      c,
      al_cat(xcb_where(c, idx), ": unmodeled MIR opcode ", al_str(op), " (fail closed)")
    ), st, int64_t{3}, nullptr);
  }
}

/// Level B external C probe call (`getenv`, `getauxval`) in `--ct-rt` mode only (x86-64 / AArch64): `(values c st-or-nil)`.
[[nodiscard]] std::tuple<AlVal, AlVal> xcb_rt_ext_call(XaiCfgMap c, auto st, std::string name, int64_t idx, bool a64_p) {
  const auto where = xcb_where(c, idx);
  const auto args = al_if(a64_p, [&]() { return xca_arg_avs(st); }, [&]() { return xcb_arg_avs(st); });
  const auto [c2, r, handled] = xct_rt_ext_probe_apply(c, name, args, where);
  if (!al_truthy(handled)) {
    return std::make_tuple(c2, nullptr);
  } else if (a64_p) {
    return std::make_tuple(c2, xcb_drop_sv(
      xcb_kill_below_sp(
        xcb_drop_tc_words(
          xcb_set_flags(
            xcb_set(xcb_set(xca_clobber(st, int64_t{0}), int64_t{0}, r), int64_t{30}, xct_pub()),
            true,
            nullptr
          )
        ),
        xca_sp(st)
      )
    ));
  } else {
    const auto st2 = xcb_clobber(
      xcb_clobber(xcb_drop_tc_words(st), int64_t{4039}, int64_t{0}, int64_t{0}),
      int64_t{65535},
      int64_t{16},
      int64_t{0}
    );
    return std::make_tuple(c2, xcb_drop_sv(
      xcb_kill_below_sp(
        xcb_set_flags(xcb_set(st2, int64_t{0}, r), true, nullptr),
        xcb_sp(st2)
      )
    ));
  }
}

