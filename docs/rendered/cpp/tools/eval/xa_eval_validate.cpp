// [Alien pure view (cpp) | 149 fns, 0 structs | 18 effectful]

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
template <typename F> inline AlVal al_catch_return(F&& fn) { try { return fn(); } catch (const AlVal& v) { return v; } }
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
inline int64_t al_string_find(const std::string& s, const std::string& pat, int64_t start) {
  if (start < 0 || static_cast<std::size_t>(start) > s.size()) return -1;
  const auto pos = s.find(pat, static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}

[[nodiscard]] AlVal xae_pv_shape_lambda_bind_params(auto ps);
[[nodiscard]] AlVal xae_pv_shape_form_c(auto hn, auto args);
[[nodiscard]] AlVal xae_pv_decl_vec(auto v, int64_t i, int64_t n);
[[nodiscard]] AlVal xae_pv_decl_list(auto d);
[[nodiscard]] AlVal xae_pv_chk_dotted_params(auto rest);
[[nodiscard]] AlVal xae_pv_chk_dotted_entries(auto ps);
[[nodiscard]] AlVal xae_pv_def_items(auto xs, auto acc);
[[nodiscard]] AlVal xae_pv_qq_walk(auto e, auto depth);
[[nodiscard]] AlVal xae_pv_expr(auto e, auto istop);
[[nodiscard]] AlVal xae_pvi_qq_walk(auto e, auto depth);
[[nodiscard]] AlVal xae_pvi_list(auto xs);
[[nodiscard]] AlVal xae_pvi_expr(auto e);
[[nodiscard]] AlVal xae_pvi_top_list(auto xs);
[[nodiscard]] AlVal xae_mac_xam_pfx_p(auto s);
[[nodiscard]] bool xae_chk_progn_body(auto xs, XaeStrSet defs);
[[nodiscard]] AlVal xae_mac_rw_gs(auto form, auto in_qq, auto depth);
[[nodiscard]] AlVal xae_mac_uses_code_qq(auto form, auto depth, auto mset, auto lex);
[[nodiscard]] AlVal xae_mac_uses_code(auto stk, auto mset);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xae_mac_exp_qq(auto form, auto depth, auto mmap, auto lex, auto mid, auto tot, auto menv);
[[nodiscard]] AlVal xae_mac_clause_pat_lex(auto pat, auto lex);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xae_mac_exp_expr(auto expr, auto mmap, auto lex, auto step, auto mid, auto tot, auto menv);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xae_mac_exp_top_loop(auto todo, auto mmap, auto mid, auto tot, auto menv, auto acc, auto own, auto cmap);
[[nodiscard]] AlVal xae_nfl_loop(auto stk, auto vals);

/// Up-front program validation (parity with the compiler's xa-check-no-internal-ops): the whole program is walked
/// before anything runs, so malformed special-form shapes (let/case/cond/lambda/... anywhere in a body, reachable or not),
/// duplicate else clauses and forbidden internal compiler names are rejected exactly like the compilers do.
/// Returns proper list length or -1 for improper tails during up-front AST validation.
[[nodiscard]] AlVal xae_pv_plen(auto xs, auto n) {
  if (al_is_pair(xs)) {
    return xae_pv_plen(al_tail(xs), (n + int64_t{1}));
  } else if (al_is_null(xs)) {
    return n;
  } else {
    return int64_t{-1};
  }
}

/// String-equality membership check over small fixed keyword and internal-op lists.
[[nodiscard]] bool xae_pv_member(std::string s, XaeStrList names) {
  return al_truthy(xae_list_any_p(
    [=](auto nm) -> AlVal {
      return al_equal(s, nm);
    },
    names
  ));
}

/// Recognizes compiler-internal __xa_* operator names forbidden in user code.
[[nodiscard]] AlVal xae_pv_internal_op_p(auto hn) {
  return xae_pv_member(
    al_narrow<std::string>(hn),
    al_list(
      "__xa_raw_f64_struct",
      "__xa_raw_f64_ref",
      "__xa_raw_i64_struct",
      "__xa_raw_i64_ref",
      "__xa_recv_stash_take",
      "__xa_recv_stash_put",
      "__xa_recv_deadline",
      "__xa_recv_mbox_raw",
      "__xa_uniq",
      "__xa_while",
      "__xa_setq",
      "__xa_str_range_to_sym",
      "__xa_map_get_str_range",
      "__xa_mod_priv_meta",
      "__xa_mod_top",
      "__xa_contract_fail",
      "__xa_contract_nonnegative",
      "__xa_str_range_eq",
      "__xa_str_range_to_str",
      "__xa_slice_chk",
      "__xa_struct_meta",
      "__xa_data_meta",
      "__xa_par_run",
      "__xa_future",
      "__xa_par_vec",
      "__xa_par_ref"
    )
  );
}

/// Checks whether a symbol name carries the reserved __xa_ compiler prefix.
[[nodiscard]] AlVal xae_pv_xa_pfx_p(auto s) {
  return ((al_len(s) >= int64_t{5}) &&
    al_equal(al_sub(al_string_downcase(s), int64_t{0}, int64_t{5}), "__xa_"));
}

/// Checks whether a symbol name carries the __xa_licm_ loop-invariant code motion prefix allowed in let/setq.
[[nodiscard]] AlVal xae_pv_licm_pfx_p(auto s) {
  return ((al_len(s) >= int64_t{10}) &&
    al_equal(al_sub(al_string_downcase(s), int64_t{0}, int64_t{10}), "__xa_licm_"));
}

/// Rejects forbidden internal names (__xa_*, __xae_b_*, __xam_*, quote, __xa_vec_lit) in binder positions.
[[nodiscard]] AlVal xae_pv_bad_bind_p(auto s, auto allow_licm) {
  const auto low = al_string_downcase(s);
  if (al_equal(low, "quote") || al_equal(low, "__xa_vec_lit")) {
    return true;
  } else if (al_truthy(xae_pv_internal_op_p(low))) {
    return true;
  } else if (al_truthy(xae_mac_xam_pfx_p(low))) {
    return true;
  } else if ((al_len(low) >= int64_t{8}) && al_equal(al_sub(low, int64_t{0}, int64_t{8}), "__xae_b_")) {
    return true;
  } else if (al_truthy(xae_pv_xa_pfx_p(low))) {
    if (al_truthy(allow_licm)) {
      return al_is_null(xae_pv_licm_pfx_p(low));
    } else {
      return true;
    }
  } else {
    return nullptr;
  }
}

/// Rejects forbidden internal compiler symbols appearing in expression value positions.
[[nodiscard]] AlVal xae_pv_bad_val_sym_p(auto s) {
  const auto low = al_string_downcase(s);
  return al_or(
    al_equal(low, "__xa_vec_lit"),
    [&]() -> AlVal {
      return al_or(
        xae_pv_internal_op_p(low),
        [&]() -> AlVal {
          return al_or(
            xae_mac_xam_pfx_p(low),
            [&]() -> AlVal {
              return al_or(
                ((al_len(low) >= int64_t{8}) && al_equal(al_sub(low, int64_t{0}, int64_t{8}), "__xae_b_")),
                [&]() -> AlVal {
                  return al_and(xae_pv_xa_pfx_p(low), [&]() -> AlVal { return al_is_null(xae_pv_licm_pfx_p(low)); });
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Rejects forbidden internal compiler symbols in call-head position (permitting __xa_vec_lit and shielded hygienic builtin aliases).
[[nodiscard]] AlVal xae_pv_bad_op_head_p(auto s) {
  const auto low = al_string_downcase(s);
  return al_or(
    xae_pv_internal_op_p(low),
    [&]() -> AlVal {
      return al_or(
        xae_mac_xam_pfx_p(low),
        [&]() -> AlVal {
          return al_or(
            ((al_len(low) >= int64_t{8}) && al_equal(al_sub(low, int64_t{0}, int64_t{8}), "__xae_b_")),
            [&]() -> AlVal {
              return al_and(
                xae_pv_xa_pfx_p(low),
                [&]() -> AlVal {
                  return ((!(al_equal(low, "__xa_vec_lit"))) && al_is_null(xae_shielded_bi_alias_name(low)));
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Raises the compiler-parity error for forbidden internal compiler operators in user code.
[[nodiscard]] AlVal xae_pv_forbid(auto s) {
  return xae_raise(al_cat("Forbidden internal compiler op in user code: ", s));
}

/// Recognizes case default clause heads else and t for duplicate-else detection.
[[nodiscard]] AlVal xae_pv_case_else_p(auto hd) {
  if (al_is_null(al_is_sym(hd))) {
    return nullptr;
  } else {
    const auto nm = al_str(hd);
    return (al_equal(nm, "else") || al_equal(nm, "t"));
  }
}

/// Identifies special forms whose argument list shape is validated up front before execution.
[[nodiscard]] AlVal xae_pv_shape_special_p(auto hn) {
  return xae_pv_member(
    al_narrow<std::string>(hn),
    al_list(
      "if",
      "let",
      "par-let",
      "let*",
      "quote",
      "setq",
      "while",
      "lambda",
      "bind",
      "mv-let",
      "case",
      "cond",
      "defvar",
      "match",
      "recv-match",
      "if-some",
      "when-some",
      "if-match",
      "when-match",
      "def",
      "defun",
      "def-",
      "defun-local",
      "return-val",
      "progn",
      "and",
      "or",
      "with-arena",
      "catch-return",
      "values",
      "future",
      "->>"
    )
  );
}

/// Validates that every let/par-let/let* binding entry is a proper 2-element (lhs init) pair.
[[nodiscard]] AlVal xae_pv_shape_let_bnds(auto bnds, auto hn) {
  if (al_is_null(bnds)) {
    return true;
  } else if (al_is_null(al_is_pair(bnds))) {
    return xae_raise(al_cat("Malformed ", hn, " bindings list"));
  } else {
    const auto b = al_head(bnds);
    const auto n = al_if(al_is_pair(b), [&]() { return xae_pv_plen(b, int64_t{0}); }, [&]() { return int64_t{-1}; });
    if (al_equal(n, int64_t{2}) &&
      al_is_null(al_is_null(al_head(b))) &&
      (al_is_sym(al_head(b)) || (al_is_pair(al_head(b)) && al_is_sym(al_head(al_head(b)))))) {
      return xae_pv_shape_let_bnds(al_tail(bnds), hn);
    } else {
      return xae_raise(al_cat("Invalid ", hn, " binding: ", xae_format_sexp(b)));
    }
  }
}

/// Validates that a parameter/binder list is a proper list of non-nil symbols or (name ...) pairs.
[[nodiscard]] AlVal xae_pv_shape_params(auto ps) {
  if (al_is_null(ps)) {
    return true;
  } else if (al_is_null(al_is_pair(ps))) {
    return xae_raise("Malformed argument list");
  } else {
    const auto p = al_head(ps);
    if ((al_is_sym(p) && al_is_null(al_is_null(p))) || (al_is_pair(p) && al_is_sym(al_head(p)))) {
      return xae_pv_shape_params(al_tail(ps));
    } else {
      return xae_raise("Malformed argument list");
    }
  }
}

/// Validates lambda binders (bare non-nil symbol, 2-elem (sym Type), or 3-elem (sym Type pred)) while rejecting top-level ! unique types.
[[nodiscard]] AlVal xae_pv_shape_lambda_params(auto ps) {
  if (al_is_null(ps)) {
    return true;
  } else if (al_is_null(al_is_pair(ps))) {
    return xae_raise("Malformed argument list");
  } else {
    const auto p = al_head(ps);
    if (al_is_sym(p) && (!al_is_null(p))) {
      if (al_equal(al_string_downcase(al_str(p)), "&rest")) {
        return xae_pv_shape_lambda_bind_params(al_tail(ps));
      } else {
        return xae_pv_shape_lambda_params(al_tail(ps));
      }
    } else if (al_is_pair(p) &&
      al_is_sym(al_head(p)) &&
      (!al_is_null(al_head(p))) &&
      al_is_pair(al_tail(p)) &&
      (al_is_null(al_tail(al_tail(p))) ||
        (al_is_pair(al_tail(al_tail(p))) &&
          al_is_null(al_tail(al_tail(al_tail(p)))) &&
          al_is_pair(al_nth(int64_t{2}, p))))) {
      if (al_truthy(xae_type_has_top_bang_p(al_head(al_tail(p))))) {
        return xae_raise("Type error: uniqueness annotation ! is not supported in lambda/bind");
      } else {
        return xae_pv_shape_lambda_params(al_tail(ps));
      }
    } else {
      return xae_raise("Malformed argument list");
    }
  }
}

/// Validates bind/mv-let binders (bare non-nil symbol or 2-elem (sym Type)) while rejecting top-level ! unique types.
[[nodiscard]] AlVal xae_pv_shape_lambda_bind_params(auto ps) {
  if (al_is_null(ps)) {
    return true;
  } else if (al_is_null(al_is_pair(ps))) {
    return xae_raise("Malformed argument list");
  } else {
    const auto p = al_head(ps);
    if (al_is_sym(p) && (!al_is_null(p))) {
      return xae_pv_shape_lambda_bind_params(al_tail(ps));
    } else if (al_is_pair(p) &&
      al_is_sym(al_head(p)) &&
      (!al_is_null(al_head(p))) &&
      al_is_pair(al_tail(p)) &&
      al_is_null(al_tail(al_tail(p)))) {
      if (al_truthy(xae_type_has_top_bang_p(al_head(al_tail(p))))) {
        return xae_raise("Type error: uniqueness annotation ! is not supported in lambda/bind");
      } else {
        return xae_pv_shape_lambda_bind_params(al_tail(ps));
      }
    } else {
      return xae_raise("Malformed argument list");
    }
  }
}

/// Validates case clause shapes, proper datum lists, and rejects duplicate else/t clauses.
[[nodiscard]] AlVal xae_pv_shape_case_cls(auto cls, auto seen) {
  if (al_is_null(cls)) {
    return true;
  } else {
    const auto cl = al_head(cls);
    if (al_is_null(al_is_pair(cl))) {
      return xae_raise("Malformed case clauses");
    } else if (xae_pv_plen(cl, int64_t{0}) < int64_t{1}) {
      return xae_raise("Malformed case clauses");
    } else if (al_is_pair(al_head(cl)) && (xae_pv_plen(al_head(cl), int64_t{0}) < int64_t{0})) {
      return xae_raise("Malformed case datum list");
    } else if (al_truthy(xae_pv_case_else_p(al_head(cl)))) {
      if (al_truthy(seen)) {
        return xae_raise("Duplicate else clause in case");
      } else {
        return xae_pv_shape_case_cls(al_tail(cls), true);
      }
    } else {
      return xae_pv_shape_case_cls(al_tail(cls), seen);
    }
  }
}

/// Validates that every cond clause is a non-empty proper list.
[[nodiscard]] AlVal xae_pv_shape_cond_cls(auto cls) {
  if (al_is_null(cls)) {
    return true;
  } else {
    const auto cl = al_head(cls);
    if (al_is_null(cl)) {
      return xae_raise("Empty cond clause");
    } else if (xae_pv_plen(cl, int64_t{0}) < int64_t{1}) {
      return xae_raise("Malformed cond clauses");
    } else {
      return xae_pv_shape_cond_cls(al_tail(cls));
    }
  }
}

/// Validates that every match clause is a non-empty proper list.
[[nodiscard]] AlVal xae_pv_shape_match_cls(auto cls) {
  if (al_is_null(cls)) {
    return true;
  } else if (xae_pv_plen(al_head(cls), int64_t{0}) < int64_t{1}) {
    return xae_raise("Malformed match clauses");
  } else if (al_is_sym(al_head(al_head(cls))) &&
    (!al_is_null(al_head(al_head(cls)))) &&
    al_equal(al_string_downcase(al_str(al_head(al_head(cls)))), "quote")) {
    return xae_pv_forbid("quote");
  } else {
    return xae_pv_shape_match_cls(al_tail(cls));
  }
}

/// Validates arity and sub-clause structure for case, cond, defvar, match, recv-match, def*, return-val, future, and ->>.
[[nodiscard]] AlVal xae_pv_shape_form_b(auto hn, auto args, auto n) {
  if (al_equal(hn, "case")) {
    if (n < int64_t{1}) {
      return xae_raise("case requires a key expression");
    } else {
      return xae_pv_shape_case_cls(al_tail(args), nullptr);
    }
  } else if (al_equal(hn, "cond")) {
    return xae_pv_shape_cond_cls(args);
  } else if (al_equal(hn, "defvar")) {
    if (al_equal(n, int64_t{2}) &&
      al_is_sym(al_head(args)) &&
      al_is_null(al_is_null(al_head(args)))) {
      return true;
    } else {
      return xae_raise("defvar requires name and value");
    }
  } else if (al_equal(hn, "match")) {
    if (n < int64_t{1}) {
      return xae_raise("match requires a scrutinee expression");
    } else {
      return xae_pv_shape_match_cls(al_tail(args));
    }
  } else if (al_equal(hn, "recv-match")) {
    if (n < int64_t{1}) {
      return xae_raise("recv-match: expected at least one clause");
    } else {
      return xae_pv_shape_match_cls(args);
    }
  } else if (al_equal(hn, "if-some") || al_equal(hn, "when-some")) {
    (void)(xae_t18_parse_some(hn, args));
    return true;
  } else if (al_equal(hn, "if-match") || al_equal(hn, "when-match")) {
    (void)(xae_t18_parse_ifmatch(hn, args));
    return true;
  } else if (al_equal(hn, "def") ||
    al_equal(hn, "defun") ||
    al_equal(hn, "def-") ||
    al_equal(hn, "defun-local")) {
    if (n < int64_t{3}) {
      return xae_raise("defun requires name, params, and body");
    } else {
      [[maybe_unused]] const auto _h = xae_parse_fn_hdr(al_head(args));
      return xae_pv_shape_params(al_nth(int64_t{1}, args));
    }
  } else if (al_equal(hn, "return-val")) {
    if (n > int64_t{1}) {
      return xae_raise("return-val expects at most 1 arg");
    } else {
      return true;
    }
  } else if (al_equal(hn, "future")) {
    if (al_equal(n, int64_t{1})) {
      return true;
    } else {
      return xae_raise("future expects 1 arg");
    }
  } else if (al_equal(hn, "->>")) {
    if (n < int64_t{1}) {
      return xae_raise("Syntax error: ->> requires at least 1 argument");
    } else {
      return xae_thread_validate_steps(al_tail(args));
    }
  } else {
    return true;
  }
}

/// Validates arity and binder structure for if, let*, quote, setq, while, lambda, and bind/mv-let.
[[nodiscard]] AlVal xae_pv_shape_form_a(auto hn, auto args, auto n) {
  if (al_equal(hn, "if")) {
    if ((n < int64_t{2}) || (n > int64_t{3})) {
      return xae_raise("Malformed if");
    } else {
      return true;
    }
  } else if (al_equal(hn, "let") || al_equal(hn, "par-let") || al_equal(hn, "let*")) {
    if (n < int64_t{2}) {
      return xae_raise(al_cat("Malformed ", hn));
    } else {
      return xae_pv_shape_let_bnds(al_head(args), hn);
    }
  } else if (al_equal(hn, "quote")) {
    if (al_equal(n, int64_t{1})) {
      return true;
    } else {
      return xae_raise("quote expects 1 arg");
    }
  } else if (al_equal(hn, "setq")) {
    if (al_is_null(al_equal(n, int64_t{2}))) {
      return xae_raise("Malformed setq");
    } else if (al_is_sym(al_head(args)) && al_is_null(al_is_null(al_head(args)))) {
      return true;
    } else {
      return xae_raise(al_cat("setq target must be symbol: ", xae_format_sexp(al_head(args))));
    }
  } else if (al_equal(hn, "while")) {
    if (n < int64_t{1}) {
      return xae_raise("Malformed while");
    } else {
      return true;
    }
  } else if (al_equal(hn, "lambda")) {
    if (n < int64_t{2}) {
      return xae_raise("lambda requires params and body");
    } else {
      [[maybe_unused]] const auto _p = xae_pv_shape_lambda_params(al_head(args));
      const auto after = al_tail(args);
      const auto has_ret = (al_is_pair(after) &&
        al_is_sym(al_head(after)) &&
        al_equal(al_string_downcase(al_str(al_head(after))), "->"));
      if (al_truthy(has_ret)) {
        if (n < int64_t{4}) {
          return xae_raise("lambda -> requires return type and body");
        } else if (al_truthy(xae_type_has_top_bang_p(al_head(al_tail(after))))) {
          return xae_raise("Type error: uniqueness annotation ! is not supported in lambda/bind");
        } else {
          return true;
        }
      } else {
        return true;
      }
    }
  } else if (al_equal(hn, "bind") || al_equal(hn, "mv-let")) {
    if (n < int64_t{3}) {
      return xae_raise("mv-let requires vars, producer, and body");
    } else {
      return xae_pv_shape_lambda_bind_params(al_head(args));
    }
  } else {
    return xae_pv_shape_form_b(hn, args, n);
  }
}

/// Rejects impure setq/while/defvar up front and delegates remaining special-form shape checks.
[[nodiscard]] AlVal xae_pv_shape_form(auto hn, auto args) {
  if (al_equal(hn, "setq") || al_equal(hn, "while") || al_equal(hn, "defvar")) {
    return xae_raise(al_cat("Pure error: Alien is strictly pure; ", hn, " is not supported"));
  } else {
    return xae_pv_shape_form_c(hn, args);
  }
}

/// Verifies proper argument lists on recognized special forms before dispatching shape validation.
[[nodiscard]] AlVal xae_pv_shape_form_c(auto hn, auto args) {
  if (al_truthy(xae_pv_shape_special_p(hn))) {
    const auto n = xae_pv_plen(args, int64_t{0});
    if (n < int64_t{0}) {
      return xae_raise(al_cat("Malformed ", hn, ": improper argument list"));
    } else {
      return xae_pv_shape_form_a(hn, args, n);
    }
  } else {
    return true;
  }
}

/// declarations (type names, binder heads, and vector literals inside refinement predicates): every symbol is checked
/// as a binder name, skipping quoted payloads (a normalized `(quote <f64>)` literal and a Wave-T12 singleton symbol type).
[[nodiscard]] AlVal xae_pv_decl(auto d) {
  if (al_is_sym(d)) {
    if (al_truthy(xae_pv_bad_bind_p(al_str(d), nullptr))) {
      return xae_pv_forbid(al_str(d));
    } else {
      return true;
    }
  } else if (al_is_vec(d)) {
    return xae_pv_decl_vec(d, int64_t{0}, al_len(d));
  } else if (al_is_pair(d) &&
    al_eq(al_head(d), al_sym("quote")) &&
    al_is_pair(al_tail(d)) &&
    al_is_null(al_tail(al_tail(d)))) {
    return true;
  } else if (al_is_pair(d)) {
    return xae_pv_decl_list(d);
  } else {
    return true;
  }
}

/// Walks elements of a vector literal inside a declaration with xae-pv-decl.
[[nodiscard]] AlVal xae_pv_decl_vec(auto v, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else {
    [[maybe_unused]] const auto _a = xae_pv_decl(al_at(v, i));
    return xae_pv_decl_vec(v, al_fx_add(i, int64_t{1}), n);
  }
}

/// Walks a declaration list or dotted pair validating every symbol with xae-pv-decl.
[[nodiscard]] AlVal xae_pv_decl_list(auto d) {
  if (al_is_pair(d)) {
    [[maybe_unused]] const auto _a = xae_pv_decl(al_head(d));
    return xae_pv_decl_list(al_tail(d));
  } else if (al_is_null(d)) {
    return true;
  } else {
    return xae_pv_decl(d);
  }
}

/// Recursively runs up-front program validation over every expression in a list.
[[nodiscard]] AlVal xae_pv_exprs(auto xs, auto istop) {
  if (al_is_pair(xs)) {
    [[maybe_unused]] const auto _a = xae_pv_expr(al_head(xs), istop);
    return xae_pv_exprs(al_tail(xs), istop);
  } else if (al_is_null(xs)) {
    return true;
  } else {
    return xae_pv_expr(xs, istop);
  }
}

/// Validates only the body expressions of case/match clauses (skipping literal keys/patterns).
[[nodiscard]] AlVal xae_pv_clauses_bodies(auto cls) {
  if (al_is_pair(cls)) {
    const auto cl = al_head(cls);
    [[maybe_unused]] const auto _a = al_if(al_is_pair(cl), [&]() { return xae_pv_exprs(al_tail(cl), nullptr); }, [&]() { return xae_pv_expr(cl, nullptr); });
    return xae_pv_clauses_bodies(al_tail(cls));
  } else {
    return true;
  }
}

/// Validates both test and body expressions of every cond clause.
[[nodiscard]] AlVal xae_pv_clauses_all(auto cls) {
  if (al_is_pair(cls)) {
    const auto cl = al_head(cls);
    [[maybe_unused]] const auto _a = al_if(al_is_pair(cl), [&]() { return xae_pv_exprs(cl, nullptr); }, [&]() { return xae_pv_expr(cl, nullptr); });
    return xae_pv_clauses_all(al_tail(cls));
  } else {
    return true;
  }
}

/// Validates recv-match clause timeouts (:after), guards (:when), and bodies while skipping pattern heads.
[[nodiscard]] AlVal xae_pv_recv_clauses(auto cls) {
  if (al_is_pair(cls)) {
    const auto cl = al_head(cls);
    [[maybe_unused]] const auto _a = [&]() -> AlVal {
      if (al_is_null(al_is_pair(cl))) {
        return xae_pv_expr(cl, nullptr);
      } else {
        const auto pat = al_head(cl);
        if (al_is_pair(pat) &&
          al_is_sym(al_head(pat)) &&
          al_equal(al_string_downcase(al_str(al_head(pat))), ":after")) {
          [[maybe_unused]] const auto _b = xae_pv_exprs(al_tail(pat), nullptr);
          return xae_pv_exprs(al_tail(cl), nullptr);
        } else {
          const auto rest = al_tail(cl);
          return xae_pv_exprs(
            [&]() -> AlVal {
              if (al_is_pair(rest) &&
                al_is_sym(al_head(rest)) &&
                al_equal(al_string_downcase(al_str(al_head(rest))), ":when")) {
                return al_tail(rest);
              } else {
                return rest;
              }
            }(),
            nullptr
          );
        }
      }
    }();
    return xae_pv_recv_clauses(al_tail(cls));
  } else {
    return true;
  }
}

/// Validates let/par-let/let* binding names against forbidden internal symbols and checks initializer expressions.
[[nodiscard]] AlVal xae_pv_let_bnds(auto bnds) {
  if (al_is_pair(bnds)) {
    const auto b = al_head(bnds);
    [[maybe_unused]] const auto _a = [&]() -> AlVal {
      if (al_is_pair(b)) {
        const auto v = al_head(b);
        [[maybe_unused]] const auto _n = [&]() -> AlVal {
          if (al_is_sym(v)) {
            if (al_truthy(xae_pv_bad_bind_p(al_str(v), true))) {
              return xae_pv_forbid(al_str(v));
            } else {
              return true;
            }
          } else if (al_is_pair(v) && al_is_sym(al_head(v))) {
            [[maybe_unused]] const auto _h = al_if(al_truthy(xae_pv_bad_bind_p(al_str(al_head(v)), true)), [&]() { return xae_pv_forbid(al_str(al_head(v))); }, [&]() { return true; });
            return xae_pv_decl_list(al_tail(v));
          } else if (al_is_pair(v)) {
            return xae_pv_decl(v);
          } else {
            return true;
          }
        }();
        return xae_pv_exprs(al_tail(b), nullptr);
      } else if (al_is_sym(b) && al_truthy(xae_pv_bad_bind_p(al_str(b), true))) {
        return xae_pv_forbid(al_str(b));
      } else {
        return true;
      }
    }();
    return xae_pv_let_bnds(al_tail(bnds));
  } else {
    return true;
  }
}

/// Validates lambda/mv-let/bind/export binder lists against forbidden internal symbols.
[[nodiscard]] AlVal xae_pv_syms_or_exprs(auto xs, auto allow_licm) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_null(al_is_pair(xs))) {
    if (al_is_sym(xs)) {
      if (al_truthy(xae_pv_bad_bind_p(al_str(xs), allow_licm))) {
        return xae_pv_forbid(al_str(xs));
      } else {
        return true;
      }
    } else {
      return xae_pv_expr(xs, nullptr);
    }
  } else {
    const auto x = al_head(xs);
    [[maybe_unused]] const auto _a = [&]() -> AlVal {
      if (al_is_sym(x)) {
        if (al_truthy(xae_pv_bad_bind_p(al_str(x), allow_licm))) {
          return xae_pv_forbid(al_str(x));
        } else {
          return true;
        }
      } else {
        return xae_pv_expr(x, nullptr);
      }
    }();
    return xae_pv_syms_or_exprs(al_tail(xs), allow_licm);
  }
}

/// Validates def/defun typed parameter lists (plain, (name type), or (name type pred)) against forbidden internal names.
[[nodiscard]] AlVal xae_pv_typed_params(auto ps) {
  if (al_is_null(ps)) {
    return true;
  } else if (al_is_null(al_is_pair(ps))) {
    if (al_is_sym(ps) && al_truthy(xae_pv_bad_bind_p(al_str(ps), nullptr))) {
      return xae_pv_forbid(al_str(ps));
    } else {
      return true;
    }
  } else {
    const auto p = al_head(ps);
    [[maybe_unused]] const auto _a = [&]() -> AlVal {
      if (al_is_sym(p)) {
        if (al_truthy(xae_pv_bad_bind_p(al_str(p), nullptr))) {
          return xae_pv_forbid(al_str(p));
        } else {
          return true;
        }
      } else if (al_is_pair(p) &&
        al_is_pair(al_tail(p)) &&
        al_is_pair(al_tail(al_tail(p))) &&
        al_is_null(al_tail(al_tail(al_tail(p))))) {
        [[maybe_unused]] const auto _n = [&]() -> AlVal {
          if (al_is_sym(al_head(p))) {
            if (al_truthy(xae_pv_bad_bind_p(al_str(al_head(p)), nullptr))) {
              return xae_pv_forbid(al_str(al_head(p)));
            } else {
              return true;
            }
          } else {
            return xae_pv_decl(al_head(p));
          }
        }();
        [[maybe_unused]] const auto _t = xae_pv_decl(al_head(al_tail(p)));
        return xae_pv_expr(al_nth(int64_t{2}, p), nullptr);
      } else if (al_is_pair(p)) {
        return xae_pv_decl(p);
      } else {
        return true;
      }
    }();
    return xae_pv_typed_params(al_tail(ps));
  }
}

/// Checks whether a def parameter list has valid bare-symbol, (name type), or (name type pred) entries.
[[nodiscard]] AlVal xae_pv_param_list_p(auto ps) {
  if (al_is_null(ps)) {
    return true;
  } else if (al_is_null(al_is_pair(ps))) {
    return nullptr;
  } else {
    const auto p = al_head(ps);
    if (al_is_sym(p) ||
      (al_is_pair(p) &&
        al_is_sym(al_head(p)) &&
        al_is_pair(al_tail(p)) &&
        al_is_null(al_tail(al_tail(p)))) ||
      (al_is_pair(p) &&
        al_is_sym(al_head(p)) &&
        al_is_pair(al_tail(p)) &&
        al_is_pair(al_tail(al_tail(p))) &&
        al_is_null(al_tail(al_tail(al_tail(p)))))) {
      return xae_pv_param_list_p(al_tail(ps));
    } else {
      return nullptr;
    }
  }
}

/// Fails closed when user source defines a name inside the `__xat_` namespace the trait lowering owns: such a
/// definition would silently take the place of a generated impl helper or specialization. Calls stay legal.
[[nodiscard]] bool xae_pv_chk_xat_name(std::string s) {
  const auto low = al_string_downcase(s);
  if (al_string_find(low, "__xat_", int64_t{0}) >= int64_t{0}) {
    return al_truthy(xae_raise(al_cat("Trait error: forbidden internal compiler name ", low, ": the __xat_ prefix is reserved for trait lowering")));
  } else {
    return true;
  }
}

/// Validates a top-level def/defun name (or generic header), parameter list, optional -> return type, and body expressions;
/// a dotted parameter entry such as `(x i64 . 3)` gets the compiler frontend scan's improper-list diagnostic.
[[nodiscard]] AlVal xae_pv_def_form(auto args) {
  const auto fn = al_if(al_is_pair(args), [&]() { return xae_def_hdr_name(al_head(args)); }, [&]() { return nullptr; });
  [[maybe_unused]] const auto _x = (al_is_null(fn) ? true : xae_pv_chk_xat_name(al_str(fn)));
  if ((!al_is_null(fn)) &&
    al_is_pair(al_tail(args)) &&
    al_truthy(xae_pv_param_list_p(al_nth(int64_t{1}, args)))) {
    [[maybe_unused]] const auto _f = al_if(al_truthy(xae_pv_bad_bind_p(al_str(fn), nullptr)), [&]() { return xae_pv_forbid(al_str(fn)); }, [&]() { return true; });
    [[maybe_unused]] const auto _tp = al_if(al_is_pair(al_head(args)), [&]() { return xae_pv_decl_list(al_tail(al_head(args))); }, [&]() { return true; });
    [[maybe_unused]] const auto _p = xae_pv_typed_params(al_nth(int64_t{1}, args));
    const auto rest = al_tail(al_tail(args));
    if (al_is_pair(rest) &&
      al_is_sym(al_head(rest)) &&
      al_equal(al_str(al_head(rest)), "->") &&
      al_is_pair(al_tail(rest))) {
      [[maybe_unused]] const auto _r = xae_pv_decl(al_nth(int64_t{1}, rest));
      return xae_pv_exprs(al_tail(al_tail(rest)), nullptr);
    } else {
      return xae_pv_exprs(rest, nullptr);
    }
  } else {
    [[maybe_unused]] const auto _d = al_if(al_is_pair(args), [&]() { return xae_pv_chk_dotted_params(al_tail(args)); }, [&]() { return true; });
    return xae_pv_exprs(args, nullptr);
  }
}

/// Rejects a dotted entry in a proper def parameter list (the head of the forms after the def name) with the compiler's message.
[[nodiscard]] AlVal xae_pv_chk_dotted_params(auto rest) {
  if (al_is_pair(rest) && al_truthy(xae_proper_list_p(al_head(rest)))) {
    return xae_pv_chk_dotted_entries(al_head(rest));
  } else {
    return true;
  }
}

/// Walks parameter entries, raising "Malformed expression: improper argument list" at the first improper pair.
[[nodiscard]] AlVal xae_pv_chk_dotted_entries(auto ps) {
  if (!al_is_pair(ps)) {
    return true;
  } else if (al_is_pair(al_head(ps)) && (!al_truthy(xae_proper_list_p(al_head(ps))))) {
    return xae_raise("Malformed expression: improper argument list");
  } else {
    return xae_pv_chk_dotted_entries(al_tail(ps));
  }
}

/// Body forms of one impl method clause, skipping its `-> Type` return annotation.
[[nodiscard]] AlVal xae_pv_impl_body(auto after) {
  if (al_is_pair(after) &&
    al_is_sym(al_head(after)) &&
    al_equal(al_string_downcase(al_str(al_head(after))), "->") &&
    al_is_pair(al_tail(after))) {
    return al_tail(al_tail(after));
  } else {
    return after;
  }
}

/// Validates the executable bodies of every impl method clause up front, like any other top-level code.
[[nodiscard]] AlVal xae_pv_impl_clauses(auto cls) {
  if (!al_is_pair(cls)) {
    return true;
  } else {
    if (al_is_pair(al_head(cls)) && (xae_pv_plen(al_head(cls), int64_t{0}) >= int64_t{4})) {
      (void)(xae_pv_exprs(xae_pv_impl_body(al_tail(al_tail(al_tail(al_head(cls))))), nullptr));
    } else {
      (void)(true);
    }
    return xae_pv_impl_clauses(al_tail(cls));
  }
}

/// Up-front validation of a Wave-T9C declaration: a trait block holds signatures and (Wave-T11) default method
/// bodies, an impl holds method bodies; every body is validated like any other top-level code.
[[nodiscard]] AlVal xae_pv_trait_form(auto hn, auto args) {
  if (al_equal(hn, "trait")) {
    return xae_pv_impl_clauses(
      xae_pv_def_items(
        xae_trait_body_items(al_if(al_is_pair(args), [&]() { return al_tail(args); }, [&]() { return nullptr; })),
        nullptr
      )
    );
  } else {
    return xae_pv_impl_clauses(
      xae_pv_def_items(
        al_if(al_is_pair(args), [&]() { return al_tail(args); }, [&]() { return nullptr; }),
        nullptr
      )
    );
  }
}

/// The `(def ...)` default-method items of a trait body.
[[nodiscard]] AlVal xae_pv_def_items(auto xs, auto acc) {
  if (!al_is_pair(xs)) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(xs)) && al_truthy(xae_impl_def_head_p(al_head(al_head(xs))))) {
    return xae_pv_def_items(al_tail(xs), al_cons(al_head(xs), acc));
  } else {
    return xae_pv_def_items(al_tail(xs), acc);
  }
}

/// Dispatches AST validation for lambda, bind, setq/defvar, top-level defs, struct/data/type, export, and module forms.
[[nodiscard]] AlVal xae_pv_form_b(auto hn, auto args, auto istop) {
  if (al_equal(hn, "lambda")) {
    if (al_is_pair(args)) {
      [[maybe_unused]] const auto _a = xae_pv_typed_params(al_head(args));
      const auto after = al_tail(args);
      if (al_is_pair(after) &&
        al_is_sym(al_head(after)) &&
        al_equal(al_string_downcase(al_str(al_head(after))), "->") &&
        al_is_pair(al_tail(after))) {
        [[maybe_unused]] const auto _r = xae_pv_decl(al_head(al_tail(after)));
        return xae_pv_exprs(al_tail(al_tail(after)), nullptr);
      } else {
        return xae_pv_exprs(after, nullptr);
      }
    } else {
      return xae_pv_exprs(args, nullptr);
    }
  } else if (al_equal(hn, "mv-let") || al_equal(hn, "bind")) {
    if (al_is_pair(args)) {
      [[maybe_unused]] const auto _a = xae_pv_typed_params(al_head(args));
      return xae_pv_exprs(al_tail(args), nullptr);
    } else {
      return xae_pv_exprs(args, nullptr);
    }
  } else if (al_equal(hn, "setq") || al_equal(hn, "defvar")) {
    if (al_is_pair(args) && al_is_sym(al_head(args))) {
      if (al_truthy(xae_pv_bad_bind_p(al_str(al_head(args)), al_equal(hn, "setq")))) {
        return xae_pv_forbid(al_str(al_head(args)));
      } else {
        return xae_pv_exprs(al_tail(args), nullptr);
      }
    } else {
      return xae_pv_exprs(args, nullptr);
    }
  } else if (al_truthy(istop) && al_equal(hn, "progn")) {
    return xae_pv_exprs(args, true);
  } else if (al_truthy(istop) &&
    (al_equal(hn, "defun") ||
      al_equal(hn, "def") ||
      al_equal(hn, "def-") ||
      al_equal(hn, "defun-local"))) {
    return xae_pv_def_form(args);
  } else if (al_truthy(istop) &&
    (al_equal(hn, "defstruct") || al_equal(hn, "struct") || al_equal(hn, "data"))) {
    return xae_pv_decl_list(args);
  } else if (al_truthy(istop) && (al_equal(hn, "trait") || al_equal(hn, "impl"))) {
    return xae_pv_trait_form(hn, args);
  } else if (al_equal(hn, "pack-dyn") && al_is_pair(args)) {
    (void)(xae_pv_decl(al_head(args)));
    return xae_pv_exprs(al_tail(args), nullptr);
  } else if (al_truthy(istop) && al_equal(hn, "type")) {
    const auto n = xae_pv_plen(args, int64_t{0});
    if (!(al_equal(n, int64_t{2}))) {
      return xae_raise("Type error: malformed type alias (expected (type Name Target) or (type (Name T ...) Target))");
    } else {
      [[maybe_unused]] const auto _h = xae_parse_type_alias_hdr(al_head(args));
      return xae_pv_decl_list(args);
    }
  } else if (al_truthy(istop) && al_equal(hn, "export")) {
    return xae_pv_syms_or_exprs(args, nullptr);
  } else if (al_truthy(istop) && al_equal(hn, "module")) {
    return xae_pv_exprs(
      al_if(al_is_pair(args), [&]() { return al_tail(args); }, [&]() { return args; }),
      true
    );
  } else {
    return xae_pv_exprs(args, nullptr);
  }
}

/// Walks elements of a quasiquote list during up-front program validation.
[[nodiscard]] AlVal xae_pv_qq_list(auto xs, auto depth) {
  if (al_is_pair(xs)) {
    [[maybe_unused]] const auto _a = xae_pv_qq_walk(al_head(xs), depth);
    return xae_pv_qq_list(al_tail(xs), depth);
  } else if (al_is_null(xs)) {
    return true;
  } else {
    return xae_pv_qq_walk(xs, depth);
  }
}

/// Walks elements of a quasiquote vector during up-front program validation.
[[nodiscard]] AlVal xae_pv_qq_vec(auto v, auto i, auto n, auto depth) {
  if (i >= n) {
    return true;
  } else {
    [[maybe_unused]] const auto _a = xae_pv_qq_walk(al_at(v, i), depth);
    return xae_pv_qq_vec(v, al_fx_add(i, int64_t{1}), n, depth);
  }
}

/// Tracks quasiquote nesting depth so only depth-0 unquote/unquote-splicing holes are validated as code.
[[nodiscard]] AlVal xae_pv_qq_walk(auto e, auto depth) {
  if (al_is_vec(e)) {
    return xae_pv_qq_vec(e, int64_t{0}, al_len(e), depth);
  } else if (al_is_null(al_is_pair(e))) {
    return true;
  } else {
    const auto hd = al_head(e);
    const auto tl = al_tail(e);
    if (al_is_sym(hd)) {
      const auto hn = al_string_downcase(al_str(hd));
      if ((al_equal(hn, "unquote") || al_equal(hn, "unquote-splicing")) &&
        al_is_pair(tl) &&
        al_is_null(al_tail(tl))) {
        if (depth == int64_t{0}) {
          return xae_pv_expr(al_head(tl), nullptr);
        } else {
          return xae_pv_qq_walk(al_head(tl), al_fx_sub(depth, int64_t{1}));
        }
      } else if (al_equal(hn, "quasiquote") && al_is_pair(tl) && al_is_null(al_tail(tl))) {
        return xae_pv_qq_walk(al_head(tl), al_fx_add(depth, int64_t{1}));
      } else {
        [[maybe_unused]] const auto _a = xae_pv_qq_walk(hd, depth);
        return xae_pv_qq_list(tl, depth);
      }
    } else {
      [[maybe_unused]] const auto _a = xae_pv_qq_walk(hd, depth);
      return xae_pv_qq_list(tl, depth);
    }
  }
}

/// Duplicate binder / case-key checks (mirror of the compiler's xa-chk-dup-form; same messages)
/// Extracts the bare symbol name from a plain or (name ...) binder form for duplicate-binder checking.
[[nodiscard]] AlVal xae_pv_binder_name(auto b) {
  if (al_is_sym(b)) {
    return b;
  } else if (al_is_pair(b) && al_is_sym(al_head(b))) {
    return al_head(b);
  } else {
    return nullptr;
  }
}

/// Rejects case-insensitive duplicate parameter or variable names in def/lambda/bind/mv-let forms.
[[nodiscard]] AlVal xae_pv_dup_binders(auto xs, auto seen, auto what, auto ctx) {
  if (al_is_null(al_is_pair(xs))) {
    return true;
  } else {
    const auto nm = xae_pv_binder_name(al_head(xs));
    if (al_is_null(nm)) {
      return xae_pv_dup_binders(al_tail(xs), seen, what, ctx);
    } else {
      const auto key = al_string_downcase(al_str(nm));
      if (al_has(seen, key)) {
        return xae_raise(al_cat("Duplicate ", what, " ", al_str(nm), " in ", ctx));
      } else {
        return xae_pv_dup_binders(al_tail(xs), al_put(seen, key, true), what, ctx);
      }
    }
  }
}

/// Rejects case-insensitive duplicate binding names in let and par-let forms.
[[nodiscard]] AlVal xae_pv_dup_let_bnds(auto bnds, auto seen, auto hn) {
  if (al_is_null(al_is_pair(bnds))) {
    return true;
  } else {
    const auto b = al_head(bnds);
    const auto nm = al_if(al_is_pair(b), [&]() { return xae_pv_binder_name(al_head(b)); }, [&]() { return xae_pv_binder_name(b); });
    if (al_is_null(nm)) {
      return xae_pv_dup_let_bnds(al_tail(bnds), seen, hn);
    } else {
      const auto key = al_string_downcase(al_str(nm));
      if (al_has(seen, key)) {
        return xae_raise(al_cat("Duplicate binding ", al_str(nm), " in ", hn));
      } else {
        return xae_pv_dup_let_bnds(al_tail(bnds), al_put(seen, key, true), hn);
      }
    }
  }
}

/// Encodes a case datum with a type prefix (y:/n:/s:/o:) so distinct types with matching string forms do not collide.
[[nodiscard]] AlVal xae_pv_case_key_tag(auto k) {
  if (al_is_null(k)) {
    return "o:nil";
  } else if (al_is_sym(k)) {
    return al_cat("y:", al_string_downcase(al_str(k)));
  } else if (al_is_int(k)) {
    return al_cat("n:", al_str(k));
  } else if (al_is_str(k)) {
    return al_cat("s:", k);
  } else {
    return al_cat("o:", al_str(k));
  }
}

/// Checks a clause's case keys against already-seen tags, raising on duplicate case keys.
[[nodiscard]] AlVal xae_pv_case_keys(auto ks, auto seen) {
  if (al_is_null(al_is_pair(ks))) {
    return seen;
  } else {
    const auto tag = xae_pv_case_key_tag(al_head(ks));
    if (al_has(seen, tag)) {
      return xae_raise(al_cat("Duplicate case key ", al_if(al_is_null(al_head(ks)), [&]() { return "nil"; }, [&]() { return al_str(al_head(ks)); })));
    } else {
      return xae_pv_case_keys(al_tail(ks), al_put(seen, tag, true));
    }
  }
}

/// Scans all non-else clauses of a case form to reject duplicate datum keys across arms.
[[nodiscard]] AlVal xae_pv_case_dups(auto cls, auto seen) {
  if (al_is_null(al_is_pair(cls))) {
    return true;
  } else {
    const auto cl = al_head(cls);
    if (al_is_pair(cl) && al_is_null(xae_pv_case_else_p(al_head(cl)))) {
      const auto hd = al_head(cl);
      return xae_pv_case_dups(
        al_tail(cls),
        xae_pv_case_keys(
          [&]() -> AlVal {
            if (al_is_pair(hd)) {
              return hd;
            } else if (al_is_null(hd)) {
              return nullptr;
            } else {
              return al_list(hd);
            }
          }(),
          seen
        )
      );
    } else {
      return xae_pv_case_dups(al_tail(cls), seen);
    }
  }
}

/// Dispatches up-front duplicate binder and duplicate case-key checks for binding and case forms.
[[nodiscard]] AlVal xae_pv_dup_form(auto hn, auto args) {
  if (al_equal(hn, "def") ||
    al_equal(hn, "defun") ||
    al_equal(hn, "def-") ||
    al_equal(hn, "defun-local")) {
    const auto fn = al_if(al_is_pair(args), [&]() { return xae_def_hdr_name(al_head(args)); }, [&]() { return nullptr; });
    if ((!al_is_null(fn)) && al_is_pair(al_tail(args))) {
      return xae_pv_dup_binders(al_nth(int64_t{1}, args), AlMap{}, "parameter", al_str(fn));
    } else {
      return true;
    }
  } else if (al_equal(hn, "lambda")) {
    if (al_is_pair(args)) {
      return xae_pv_dup_binders(al_head(args), AlMap{}, "parameter", "lambda");
    } else {
      return true;
    }
  } else if (al_equal(hn, "bind") || al_equal(hn, "mv-let")) {
    if (al_is_pair(args)) {
      return xae_pv_dup_binders(al_head(args), AlMap{}, "variable", hn);
    } else {
      return true;
    }
  } else if (al_equal(hn, "let") || al_equal(hn, "par-let")) {
    if (al_is_pair(args)) {
      return xae_pv_dup_let_bnds(al_head(args), AlMap{}, hn);
    } else {
      return true;
    }
  } else if (al_equal(hn, "case") && al_is_pair(args)) {
    return xae_pv_case_dups(al_tail(args), AlMap{});
  } else {
    return true;
  }
}

/// Validates one special form or call expression for shape, duplicates, forbidden ops, and sub-expressions.
[[nodiscard]] AlVal xae_pv_form(auto hd, auto hn, auto args, auto istop) {
  [[maybe_unused]] const auto _shape = xae_pv_shape_form(hn, args);
  [[maybe_unused]] const auto _dup = al_if(al_equal(hn, "quote"), [&]() { return true; }, [&]() { return xae_pv_dup_form(hn, args); });
  if (al_equal(hn, "quote")) {
    return true;
  } else if (al_equal(hn, "quasiquote")) {
    if (al_is_pair(args) && al_is_null(al_tail(args))) {
      return xae_pv_qq_walk(al_head(args), int64_t{0});
    } else {
      return xae_raise("quasiquote expects 1 arg");
    }
  } else if (al_equal(hn, "__xa_vec_lit")) {
    if (xae_pv_plen(args, int64_t{0}) < int64_t{0}) {
      return xae_raise("Malformed vector literal: improper argument list");
    } else {
      return true;
    }
  } else if (al_truthy(xae_pv_bad_op_head_p(hn))) {
    return xae_pv_forbid(al_str(hd));
  } else if (al_equal(hn, "let") || al_equal(hn, "par-let") || al_equal(hn, "let*")) {
    if (al_is_pair(args)) {
      [[maybe_unused]] const auto _a = xae_pv_let_bnds(al_head(args));
      return xae_pv_exprs(al_tail(args), nullptr);
    } else {
      return xae_pv_exprs(args, nullptr);
    }
  } else if (al_equal(hn, "cond")) {
    return xae_pv_clauses_all(args);
  } else if (al_equal(hn, "case")) {
    if (al_is_pair(args)) {
      [[maybe_unused]] const auto _a = xae_pv_expr(al_head(args), nullptr);
      return xae_pv_clauses_bodies(al_tail(args));
    } else {
      return xae_pv_exprs(args, nullptr);
    }
  } else if (al_equal(hn, "match")) {
    if (al_is_pair(args)) {
      [[maybe_unused]] const auto _a = xae_pv_expr(al_head(args), nullptr);
      [[maybe_unused]] const auto _d = xae_t18_walk_cls_dflts(
        al_tail(args),
        [=](auto e) -> AlVal {
          return xae_pv_expr(e, nullptr);
        }
      );
      return xae_pv_clauses_bodies(al_tail(args));
    } else {
      return xae_pv_exprs(args, nullptr);
    }
  } else if (al_equal(hn, "recv-match")) {
    (void)(xae_t18_walk_cls_dflts(
      args,
      [=](auto e) -> AlVal {
        return xae_pv_expr(e, nullptr);
      }
    ));
    return xae_pv_recv_clauses(args);
  } else if (al_equal(hn, "if-some") || al_equal(hn, "when-some")) {
    return xae_t18_pv_some(hn, args);
  } else if (al_equal(hn, "if-match") || al_equal(hn, "when-match")) {
    return xae_t18_pv_ifmatch(hn, args);
  } else {
    return xae_pv_form_b(hn, args, istop);
  }
}

/// Recursively validates a single expression node for forbidden symbols and malformed special forms.
[[nodiscard]] AlVal xae_pv_expr(auto e, auto istop) {
  if (al_is_sym(e)) {
    if (al_is_null(al_is_null(e)) && al_truthy(xae_pv_bad_val_sym_p(al_str(e)))) {
      return xae_pv_forbid(al_str(e));
    } else {
      return true;
    }
  } else if (al_is_null(al_is_pair(e))) {
    return true;
  } else if (al_is_sym(al_head(e))) {
    return xae_pv_form(al_head(e), al_string_downcase(al_str(al_head(e))), al_tail(e), istop);
  } else {
    return xae_pv_exprs(e, nullptr);
  }
}

/// Entry point running full up-front compiler-parity program validation across top-level forms.
[[nodiscard]] AlVal xae_prevalidate(auto forms) {
  return xae_pv_exprs(forms, true);
}

/// Pre-macro internal-op scan (runs even when defmacro is present so unexpanded
/// defmacro bodies, discarded macro args, and def/def- __xam_* names are checked).
/// Walks a quasiquote list during the pre-macro internal-op scan.
[[nodiscard]] AlVal xae_pvi_qq_list(auto xs, auto depth) {
  if (al_is_pair(xs)) {
    [[maybe_unused]] const auto _a = xae_pvi_qq_walk(al_head(xs), depth);
    return xae_pvi_qq_list(al_tail(xs), depth);
  } else if (al_is_null(xs)) {
    return true;
  } else {
    return xae_pvi_qq_walk(xs, depth);
  }
}

/// Walks a quasiquote vector during the pre-macro internal-op scan.
[[nodiscard]] AlVal xae_pvi_qq_vec(auto v, auto i, auto n, auto depth) {
  if (i >= n) {
    return true;
  } else {
    [[maybe_unused]] const auto _a = xae_pvi_qq_walk(al_at(v, i), depth);
    return xae_pvi_qq_vec(v, al_fx_add(i, int64_t{1}), n, depth);
  }
}

/// Tracks quasiquote nesting depth during the pre-macro scan to check depth-0 unquote holes for forbidden ops.
[[nodiscard]] AlVal xae_pvi_qq_walk(auto e, auto depth) {
  if (al_is_vec(e)) {
    return xae_pvi_qq_vec(e, int64_t{0}, al_len(e), depth);
  } else if (al_is_null(al_is_pair(e))) {
    return true;
  } else {
    const auto hd = al_head(e);
    const auto tl = al_tail(e);
    if (al_is_sym(hd)) {
      const auto hn = al_string_downcase(al_str(hd));
      if ((al_equal(hn, "unquote") || al_equal(hn, "unquote-splicing")) &&
        al_is_pair(tl) &&
        al_is_null(al_tail(tl))) {
        if (depth == int64_t{0}) {
          return xae_pvi_expr(al_head(tl));
        } else {
          return xae_pvi_qq_walk(al_head(tl), al_fx_sub(depth, int64_t{1}));
        }
      } else if (al_equal(hn, "quasiquote") && al_is_pair(tl) && al_is_null(al_tail(tl))) {
        return xae_pvi_qq_walk(al_head(tl), al_fx_add(depth, int64_t{1}));
      } else {
        [[maybe_unused]] const auto _a = xae_pvi_qq_walk(hd, depth);
        return xae_pvi_qq_list(tl, depth);
      }
    } else {
      [[maybe_unused]] const auto _a = xae_pvi_qq_walk(hd, depth);
      return xae_pvi_qq_list(tl, depth);
    }
  }
}

/// Checks let/par-let/let* bindings for forbidden __xa_/__xam_ symbols before macro expansion runs.
[[nodiscard]] AlVal xae_pvi_let_bnds(auto bnds) {
  if (al_is_pair(bnds)) {
    const auto b = al_head(bnds);
    [[maybe_unused]] const auto _a = [&]() -> AlVal {
      if (al_is_pair(b)) {
        const auto v = al_head(b);
        [[maybe_unused]] const auto _n = [&]() -> AlVal {
          if (al_is_sym(v)) {
            if (al_truthy(xae_pv_bad_bind_p(al_str(v), true))) {
              return xae_pv_forbid(al_str(v));
            } else {
              return true;
            }
          } else if (al_is_pair(v) && al_is_sym(al_head(v))) {
            [[maybe_unused]] const auto _h = al_if(al_truthy(xae_pv_bad_bind_p(al_str(al_head(v)), true)), [&]() { return xae_pv_forbid(al_str(al_head(v))); }, [&]() { return true; });
            return xae_pv_decl_list(al_tail(v));
          } else if (al_is_pair(v)) {
            return xae_pv_decl(v);
          } else {
            return true;
          }
        }();
        return xae_pvi_list(al_tail(b));
      } else if (al_is_sym(b) && al_truthy(xae_pv_bad_bind_p(al_str(b), true))) {
        return xae_pv_forbid(al_str(b));
      } else {
        return true;
      }
    }();
    return xae_pvi_let_bnds(al_tail(bnds));
  } else {
    return true;
  }
}

/// Runs the pre-macro internal-op scan across every form in a list.
[[nodiscard]] AlVal xae_pvi_list(auto xs) {
  if (al_is_pair(xs)) {
    [[maybe_unused]] const auto _a = xae_pvi_expr(al_head(xs));
    return xae_pvi_list(al_tail(xs));
  } else if (al_is_null(xs)) {
    return true;
  } else {
    return xae_pvi_expr(xs);
  }
}

/// Rejects forbidden internal prefixes in defmacro parameter lists before macro registration.
[[nodiscard]] AlVal xae_pvi_mac_params(auto ps) {
  if (al_is_null(ps)) {
    return true;
  } else if (al_is_sym(ps)) {
    const auto low = al_string_downcase(al_str(ps));
    if (al_truthy(xae_pv_xa_pfx_p(low)) ||
      al_truthy(xae_mac_xam_pfx_p(low)) ||
      al_truthy(xae_pv_internal_op_p(low))) {
      return xae_pv_forbid(al_str(ps));
    } else {
      return true;
    }
  } else if (al_is_pair(ps)) {
    [[maybe_unused]] const auto _a = xae_pvi_mac_params(al_head(ps));
    return xae_pvi_mac_params(al_tail(ps));
  } else {
    return true;
  }
}

/// Rejects forbidden internal prefixes in def/defun parameter names, types, and refinement predicates pre-macro.
[[nodiscard]] AlVal xae_pvi_def_params(auto ps) {
  if (al_is_null(ps)) {
    return true;
  } else if (al_is_sym(ps)) {
    if (al_truthy(xae_pv_bad_bind_p(al_str(ps), nullptr))) {
      return xae_pv_forbid(al_str(ps));
    } else {
      return true;
    }
  } else if (al_is_pair(ps)) {
    const auto p = al_head(ps);
    [[maybe_unused]] const auto _a = [&]() -> AlVal {
      if (al_is_sym(p)) {
        if (al_truthy(xae_pv_bad_bind_p(al_str(p), nullptr))) {
          return xae_pv_forbid(al_str(p));
        } else {
          return true;
        }
      } else if (al_is_pair(p) && al_is_pair(al_tail(p)) && al_is_pair(al_tail(al_tail(p)))) {
        [[maybe_unused]] const auto _n = [&]() -> AlVal {
          if (al_is_sym(al_head(p))) {
            if (al_truthy(xae_pv_bad_bind_p(al_str(al_head(p)), nullptr))) {
              return xae_pv_forbid(al_str(al_head(p)));
            } else {
              return true;
            }
          } else {
            return xae_pv_decl(al_head(p));
          }
        }();
        [[maybe_unused]] const auto _t = xae_pv_decl(al_head(al_tail(p)));
        return xae_pvi_list(al_tail(al_tail(p)));
      } else if (al_is_pair(p)) {
        return xae_pv_decl(p);
      } else {
        return true;
      }
    }();
    return xae_pvi_def_params(al_tail(ps));
  } else {
    return true;
  }
}

/// Pre-macro AST walker rejecting forbidden internal ops and malformed quote/quasiquote/vector literals even in unexpanded code.
[[nodiscard]] AlVal xae_pvi_expr(auto e) {
  if (al_is_sym(e)) {
    if ((!al_is_null(e)) && al_truthy(xae_pv_bad_val_sym_p(al_str(e)))) {
      return xae_pv_forbid(al_str(e));
    } else {
      return true;
    }
  } else if (!al_is_pair(e)) {
    return true;
  } else if (al_is_sym(al_head(e))) {
    const auto hd = al_head(e);
    const auto hn = al_string_downcase(al_str(hd));
    const auto tl = al_tail(e);
    if (al_equal(hn, "quote")) {
      if (al_is_pair(tl) && al_is_null(al_tail(tl))) {
        return true;
      } else {
        return xae_raise("Malformed quote: expects 1 argument");
      }
    } else if (al_equal(hn, "__xa_vec_lit")) {
      if (xae_pv_plen(tl, int64_t{0}) < int64_t{0}) {
        return xae_raise("Malformed vector literal: improper argument list");
      } else {
        return true;
      }
    } else if (al_equal(hn, "quasiquote")) {
      if (al_is_pair(tl) && al_is_null(al_tail(tl))) {
        return xae_pvi_qq_walk(al_head(tl), int64_t{0});
      } else {
        return xae_raise("quasiquote expects 1 arg");
      }
    } else if (al_truthy(xae_pv_bad_op_head_p(hn))) {
      return xae_pv_forbid(al_str(hd));
    } else if (al_equal(hn, "let") || al_equal(hn, "par-let") || al_equal(hn, "let*")) {
      if (al_is_pair(tl)) {
        [[maybe_unused]] const auto _a = xae_pvi_let_bnds(al_head(tl));
        return xae_pvi_list(al_tail(tl));
      } else {
        return xae_pvi_list(tl);
      }
    } else if (al_equal(hn, "defmacro")) {
      [[maybe_unused]] const auto _n = [&]() -> AlVal {
        if (al_is_pair(tl) &&
          al_is_sym(al_head(tl)) &&
          al_truthy(xae_pv_bad_bind_p(al_str(al_head(tl)), nullptr))) {
          return xae_pv_forbid(al_str(al_head(tl)));
        } else {
          return true;
        }
      }();
      if (al_is_pair(tl) && al_is_pair(al_tail(tl))) {
        [[maybe_unused]] const auto _p = xae_pvi_mac_params(al_head(al_tail(tl)));
        return xae_pvi_list(al_tail(al_tail(tl)));
      } else {
        return xae_pvi_list(al_if(al_is_pair(tl), [&]() { return al_tail(tl); }, [&]() { return tl; }));
      }
    } else if (al_equal(hn, "def") ||
      al_equal(hn, "defun") ||
      al_equal(hn, "def-") ||
      al_equal(hn, "defun-local")) {
      const auto fn = al_if(al_is_pair(tl), [&]() { return xae_def_hdr_name(al_head(tl)); }, [&]() { return nullptr; });
      [[maybe_unused]] const auto _n = al_if(((!al_is_null(fn)) && al_truthy(xae_pv_bad_bind_p(al_str(fn), nullptr))), [&]() { return xae_pv_forbid(al_str(fn)); }, [&]() { return true; });
      [[maybe_unused]] const auto _tp = al_if((al_is_pair(tl) && al_is_pair(al_head(tl))), [&]() { return xae_pv_decl_list(al_tail(al_head(tl))); }, [&]() { return true; });
      if (al_is_pair(tl) && al_is_pair(al_tail(tl))) {
        [[maybe_unused]] const auto _p = xae_pvi_def_params(al_head(al_tail(tl)));
        return xae_pvi_list(al_tail(al_tail(tl)));
      } else {
        return xae_pvi_list(al_if(al_is_pair(tl), [&]() { return al_tail(tl); }, [&]() { return tl; }));
      }
    } else {
      return xae_pvi_list(tl);
    }
  } else {
    return xae_pvi_list(e);
  }
}

/// Pre-macro internal-op scan for one top-level form, treating only top-level/module/progn `(type ...)` as declarations.
[[nodiscard]] AlVal xae_pvi_top(auto e) {
  if (al_is_pair(e) && al_is_sym(al_head(e))) {
    const auto hn = al_string_downcase(al_str(al_head(e)));
    const auto tl = al_tail(e);
    if (al_equal(hn, "type")) {
      return xae_pv_decl_list(tl);
    } else if (al_equal(hn, "progn")) {
      return xae_pvi_top_list(tl);
    } else if (al_equal(hn, "module") && al_is_pair(tl)) {
      return xae_pvi_top_list(al_tail(tl));
    } else {
      return xae_pvi_expr(e);
    }
  } else {
    return xae_pvi_expr(e);
  }
}

/// Runs the top-level pre-macro internal-op scan across a sequence of top-level forms.
[[nodiscard]] AlVal xae_pvi_top_list(auto xs) {
  if (al_is_pair(xs)) {
    [[maybe_unused]] const auto _a = xae_pvi_top(al_head(xs));
    return xae_pvi_top_list(al_tail(xs));
  } else if (al_is_null(xs)) {
    return true;
  } else {
    return xae_pvi_expr(xs);
  }
}

/// Entry point running the pre-macro internal-op scan over a raw program before defmacro expansion.
[[nodiscard]] AlVal xae_pvi_forms(auto forms) {
  return xae_pvi_top_list(forms);
}

/// Evaluates a sequence of top-level forms in order, threading genv and returning the final form's value.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_eval_forms_loop(auto forms, auto genv, auto last) {
  if (al_is_null(forms)) {
    return std::make_tuple(last, genv);
  } else {
    const auto [v, ng] = xae_eval(al_head(forms), genv);
    return xae_eval_forms_loop(al_tail(forms), ng, v);
  }
}

/// Adds one non-&rest parameter or binding symbol into a macro-shadowing lexical map.
[[nodiscard]] AlVal xae_mac_bind_one(auto p, auto lex) {
  const auto s = al_if(al_is_pair(p), [&]() { return al_head(p); }, [&]() { return p; });
  if (al_is_sym(s) && (!al_is_null(s)) && (!(al_eq(s, al_sym("&rest"))))) {
    return al_put(lex, al_string_downcase(al_str(s)), true);
  } else {
    return lex;
  }
}

/// Adds a proper or dotted parameter list into a macro-shadowing lexical map.
[[nodiscard]] AlVal xae_mac_bind_ps(auto ps, auto lex) {
  if (al_is_null(ps)) {
    return lex;
  } else if (al_is_pair(ps)) {
    return xae_mac_bind_ps(al_tail(ps), xae_mac_bind_one(al_head(ps), lex));
  } else {
    return xae_mac_bind_one(ps, lex);
  }
}

/// Fast-path check testing whether a program (including inside modules) defines any defmacro.
[[nodiscard]] AlVal xae_has_defmacro_p(auto forms) {
  if (!al_is_pair(forms)) {
    return nullptr;
  } else if (al_is_pair(al_head(forms)) && al_is_sym(al_head(al_head(forms)))) {
    const auto hn = al_string_downcase(al_str(al_head(al_head(forms))));
    if (al_equal(hn, "defmacro")) {
      return true;
    } else if (al_equal(hn, "module") &&
      al_is_pair(al_tail(al_head(forms))) &&
      al_is_pair(al_tail(al_tail(al_head(forms))))) {
      return al_or(
        xae_has_defmacro_p(al_tail(al_tail(al_head(forms)))),
        [&]() -> AlVal {
          return xae_has_defmacro_p(al_tail(forms));
        }
      );
    } else {
      return xae_has_defmacro_p(al_tail(forms));
    }
  } else {
    return xae_has_defmacro_p(al_tail(forms));
  }
}

/// Detects !cap annotations on defmacro bodies so impure macros can be rejected.
[[nodiscard]] AlVal xae_mac_cap_spec_p(auto x) {
  return al_or(
    xae_sym_bang_p(x),
    [&]() -> AlVal {
      return al_and(al_is_pair(x), [&]() -> AlVal { return xae_sym_bang_p(al_head(x)); });
    }
  );
}

/// Checks whether a symbol carries the reserved __xam_ internal macro-expander prefix.
[[nodiscard]] AlVal xae_mac_xam_pfx_p(auto s) {
  const auto low = al_string_downcase(s);
  return ((al_len(low) >= int64_t{6}) && al_equal(al_sub(low, int64_t{0}, int64_t{6}), "__xam_"));
}

/// Lists special forms, contract/proof keywords, and reserved prefixes that cannot be named by defmacro.
[[nodiscard]] AlVal xae_mac_reserved_p(auto hn) {
  return (al_equal(hn, "nil") ||
    al_equal(hn, "t") ||
    al_equal(hn, "quote") ||
    al_equal(hn, "quasiquote") ||
    al_equal(hn, "unquote") ||
    al_equal(hn, "unquote-splicing") ||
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
    al_equal(hn, "defmacro") ||
    al_equal(hn, "struct") ||
    al_equal(hn, "defstruct") ||
    al_equal(hn, "data") ||
    al_equal(hn, "newtype") ||
    al_equal(hn, "type") ||
    al_equal(hn, "trait") ||
    al_equal(hn, "impl") ||
    al_equal(hn, "pack-dyn") ||
    al_equal(hn, "module") ||
    al_equal(hn, "import") ||
    al_equal(hn, "export") ||
    al_equal(hn, "law") ||
    al_equal(hn, "bidi-law") ||
    al_equal(hn, "verify-theorem") ||
    al_equal(hn, "requires") ||
    al_equal(hn, "ensures") ||
    al_equal(hn, "decreases") ||
    al_equal(hn, "setq") ||
    al_equal(hn, "defvar") ||
    al_equal(hn, "while") ||
    al_equal(hn, "with-arena") ||
    al_equal(hn, "catch-return") ||
    al_equal(hn, "return-val") ||
    al_equal(hn, "values") ||
    al_equal(hn, "future") ||
    al_equal(hn, "map") ||
    al_equal(hn, "->>") ||
    ((al_len(hn) >= int64_t{5}) && al_equal(al_sub(hn, int64_t{0}, int64_t{5}), "__xa_")) ||
    ((al_len(hn) >= int64_t{6}) && al_equal(al_sub(hn, int64_t{0}, int64_t{6}), "__xam_")) ||
    ((al_len(hn) >= int64_t{7}) && al_equal(al_sub(hn, int64_t{0}, int64_t{7}), "xa-std-")) ||
    ((al_len(hn) >= int64_t{8}) && al_equal(al_sub(hn, int64_t{0}, int64_t{8}), "xa-pvec-")));
}

/// Parses the numeric expansion id out of a __mg_<id>_... gensym name (bounded 61-bit fixnum), returning -1 if malformed or overflow.
[[nodiscard]] int64_t xae_mac_mgid_loop(std::string s, int64_t i, int64_t n, int64_t acc) {
  if (i >= n) {
    return int64_t{-1};
  } else {
    const auto c = al_at(s, i);
    if (c == int64_t{95}) {
      if (i > int64_t{5}) {
        return acc;
      } else {
        return int64_t{-1};
      }
    } else if ((c >= int64_t{48}) && (c <= int64_t{57})) {
      const auto d = al_fx_sub(c, int64_t{48});
      if ((acc > int64_t{115292150460684697LL}) ||
        ((acc == int64_t{115292150460684697LL}) && (d > int64_t{5}))) {
        return int64_t{-1};
      } else {
        return xae_mac_mgid_loop(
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

/// Collects all __mg_<id>_... gensym symbols passed into a macro via its arguments as legitimate pass-throughs.
[[nodiscard]] XaeStrSet xae_mac_mg_collect(std::vector<AlVal> stk, XaeStrSet am) {
  if (al_list_empty(stk)) {
    return am;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_sym(x)) {
      const auto s = al_string_downcase(al_str(x));
      if ((al_len(s) >= int64_t{7}) &&
        al_equal(al_sub(s, int64_t{0}, int64_t{5}), "__mg_") &&
        (xae_mac_mgid_loop(s, int64_t{5}, al_len(s), int64_t{0}) >= int64_t{0})) {
        return xae_mac_mg_collect(rem, al_put(am, s, true));
      } else {
        return xae_mac_mg_collect(rem, am);
      }
    } else if (al_is_pair(x)) {
      return xae_mac_mg_collect(al_cons(al_head(x), al_cons(al_tail(x), rem)), am);
    } else if (al_is_vec(x)) {
      return xae_mac_mg_collect(xae_push_vec_work(x, al_fx_sub(al_len(x), int64_t{1}), rem), am);
    } else {
      return xae_mac_mg_collect(rem, am);
    }
  }
}

/// Macro output may only contain gensym-prefixed (__mg_<id>_...) symbols that this expansion generated itself
/// (id == its own expansion id) or that were handed to it in its arguments; anything else is a forged name.
/// Inserts a list of allowed keys into a membership set map.
template <typename K = AlVal>
[[nodiscard]] std::unordered_map<K, bool> xae_mac_ids_put(std::vector<K> ids, std::unordered_map<K, bool> am) {
  if (al_list_empty(ids)) {
    return am;
  } else {
    return xae_mac_ids_put(al_tail(ids), al_put(am, al_head(ids), true));
  }
}

/// a name derived from a received/defined gensym: the full name followed by a suffix whose first character is not alphanumeric
[[nodiscard]] bool xae_mac_derived_p(std::string s, XaeStrSet am, int64_t i, int64_t n) {
  if (i >= n) {
    return false;
  } else if (al_truthy([&]() -> AlVal {
    const auto c = al_at(s, i);
    return (!(((c >= int64_t{48}) && (c <= int64_t{57})) ||
      ((c >= int64_t{97}) && (c <= int64_t{122})) ||
      ((c >= int64_t{65}) && (c <= int64_t{90}))));
  }())) {
    if (al_has(am, al_sub(s, int64_t{0}, i))) {
      return true;
    } else {
      return xae_mac_derived_p(s, am, al_fx_add(i, int64_t{1}), n);
    }
  } else {
    return xae_mac_derived_p(s, am, al_fx_add(i, int64_t{1}), n);
  }
}

/// Checks whether a lowercased symbol name already appears anywhere in a macro's call arguments (pass-through check).
[[nodiscard]] bool xae_mac_sym_in_loop(std::vector<AlVal> stk, std::string target) {
  if (al_list_empty(stk)) {
    return false;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_sym(x)) {
      if (al_equal(al_string_downcase(al_str(x)), target)) {
        return true;
      } else {
        return xae_mac_sym_in_loop(rem, target);
      }
    } else if (al_is_pair(x)) {
      return xae_mac_sym_in_loop(al_cons(al_head(x), al_cons(al_tail(x), rem)), target);
    } else if (al_truthy(xae_raw_struct_p(x))) {
      return xae_mac_sym_in_loop(al_cons(xae_raw_struct_inner(x), rem), target);
    } else if (al_is_vec(x)) {
      return xae_mac_sym_in_loop(xae_push_vec_work(x, al_fx_sub(al_len(x), int64_t{1}), rem), target);
    } else {
      return xae_mac_sym_in_loop(rem, target);
    }
  }
}

/// Audits macro expansion output, rejecting emitted __xa_/__xam_ internals, another module's private symbols not passed
/// in args, forged/colliding __mg_ gensyms and values with no source syntax; returns the gensym map.
[[nodiscard]] std::unordered_map<std::string, AlVal> xae_mac_chk_out_loop(std::vector<AlVal> stk, auto args, auto mid, auto am, XaeStrList dids, std::unordered_map<std::string, AlVal> gm, XaeStrMap privmap, auto mac_own) {
  if (al_list_empty(stk)) {
    return gm;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_sym(x)) {
      const auto s = al_string_downcase(al_str(x));
      if (((al_len(s) >= int64_t{5}) && al_equal(al_sub(s, int64_t{0}, int64_t{5}), "__xa_")) ||
        ((al_len(s) >= int64_t{6}) && al_equal(al_sub(s, int64_t{0}, int64_t{6}), "__xam_"))) {
        return xae_raise(al_cat("Macro output cannot emit internal symbol ", al_str(x)));
      } else if ((al_len(privmap) > int64_t{0}) &&
        al_truthy([&]() -> AlVal {
          const auto pm = al_get(privmap, s);
          return ((!al_is_null(pm)) &&
            (al_is_null(mac_own) || (!(al_equal(pm, mac_own)))) &&
            (!(xae_mac_sym_in_loop(std::vector<AlVal>{args}, s))));
        }())) {
        const auto pm = al_get(privmap, s);
        return xae_raise(al_cat("Module error: symbol ", al_sub(s, al_fx_add(al_len(pm), int64_t{1}), al_len(s)), " is not exported by module ", pm));
      } else if ((al_len(s) >= int64_t{7}) && al_equal(al_sub(s, int64_t{0}, int64_t{5}), "__mg_")) {
        const auto id = xae_mac_mgid_loop(s, int64_t{5}, al_len(s), int64_t{0});
        if (id < int64_t{0}) {
          return xae_mac_chk_out_loop(rem, args, mid, am, dids, gm, privmap, mac_own);
        } else if (id == mid) {
          return xae_mac_chk_out_loop(rem, args, mid, am, dids, al_put(gm, s, mid), privmap, mac_own);
        } else {
          const auto am2 = al_if(al_is_int(am), [&]() { return xae_mac_ids_put(dids, xae_mac_mg_collect(std::vector<AlVal>{args}, AlMap{})); }, [&]() { return am; });
          if (al_has(am2, s)) {
            return xae_mac_chk_out_loop(rem, args, mid, am2, dids, gm, privmap, mac_own);
          } else if (xae_mac_derived_p(s, am2, int64_t{7}, al_len(s)) &&
            al_truthy([&]() -> AlVal {
              const auto ow = al_get(gm, s);
              return (al_is_null(ow) || al_equal(ow, mid));
            }())) {
            return xae_mac_chk_out_loop(rem, args, mid, am2, dids, al_put(gm, s, mid), privmap, mac_own);
          } else {
            return xae_raise(al_cat("Macro output cannot emit reserved gensym symbol ", al_str(x)));
          }
        }
      } else {
        return xae_mac_chk_out_loop(rem, args, mid, am, dids, gm, privmap, mac_own);
      }
    } else if (al_is_pair(x)) {
      if (al_is_sym(al_head(x)) &&
        al_truthy([&]() -> AlVal {
          const auto sh = al_string_downcase(al_str(al_head(x)));
          return (al_equal(sh, "__xa_vec_lit") || (!al_is_null(xae_shielded_bi_alias_name(sh))));
        }())) {
        return xae_mac_chk_out_loop(
          al_cons(al_tail(x), rem),
          args,
          mid,
          am,
          dids,
          gm,
          privmap,
          mac_own
        );
      } else {
        return xae_mac_chk_out_loop(
          al_cons(al_head(x), al_cons(al_tail(x), rem)),
          args,
          mid,
          am,
          dids,
          gm,
          privmap,
          mac_own
        );
      }
    } else if (al_truthy(xae_raw_struct_p(x))) {
      return xae_mac_chk_out_loop(
        al_cons(xae_raw_struct_inner(x), rem),
        args,
        mid,
        am,
        dids,
        gm,
        privmap,
        mac_own
      );
    } else if (al_is_vec(x)) {
      return xae_mac_chk_out_loop(
        xae_push_vec_work(x, al_fx_sub(al_len(x), int64_t{1}), rem),
        args,
        mid,
        am,
        dids,
        gm,
        privmap,
        mac_own
      );
    } else if (al_is_null(x) || al_is_int(x) || al_is_f64(x) || al_is_str(x)) {
      return xae_mac_chk_out_loop(rem, args, mid, am, dids, gm, privmap, mac_own);
    } else {
      return xae_raise(al_cat("Macro output cannot contain a value with no source syntax: ", al_if(al_truthy(xae_futurep(x)), [&]() { return "#<future>"; }, [&]() { return al_format_sexp(x); })));
    }
  }
}

/// Push each form of a proper or dotted list onto `stk` as `(in-progn . form)` for `xae-mac-chk-progn-defmacro`.
[[nodiscard]] AlVal xae_mac_tag_forms(auto xs, auto in_pg, auto stk) {
  if (al_is_pair(xs)) {
    return xae_mac_tag_forms(al_tail(xs), in_pg, al_cons(al_cons(in_pg, al_head(xs)), stk));
  } else if (al_is_null(xs)) {
    return stk;
  } else {
    return al_cons(al_cons(in_pg, xs), stk);
  }
}

/// Splices every proper `progn` nested in forms the macro expander walks, as the compiler's walker splices each progn
/// it reaches (`__xam_tl`); only a top-level progn mentioning a macro of the current wave enters it (a user progn that
/// mentions none stays one top-level expression, see `xae-chk-top-progn-decls`).
[[nodiscard]] AlVal xae_mac_flat_progns(auto xs, auto acc) {
  if (!al_is_pair(xs)) {
    return al_reverse(acc);
  } else if (al_equal(xae_top_head(al_head(xs)), "progn") && al_truthy(xae_proper_list_p(al_head(xs)))) {
    return xae_mac_flat_progns(al_append(al_tail(al_head(xs)), al_tail(xs)), acc);
  } else {
    return xae_mac_flat_progns(al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Top-level-only declaration heads: one directly inside a top-level progn that is no macro-expansion container is
/// compiled as a call of that unbound name (a top-level user function of the same name is called instead).
[[nodiscard]] bool xae_progn_decl_head_p(std::string hn, XaeStrSet defs) {
  return ((!(al_has(defs, hn))) &&
    (al_equal(hn, "def") ||
      al_equal(hn, "def-") ||
      al_equal(hn, "defun") ||
      al_equal(hn, "defun-local") ||
      al_equal(hn, "struct") ||
      al_equal(hn, "defstruct") ||
      al_equal(hn, "data") ||
      al_equal(hn, "type") ||
      al_equal(hn, "export") ||
      al_equal(hn, "extern-c") ||
      al_equal(hn, "export-c")));
}

/// Names of the top-level definitions among `forms` (module-wrapped ones included), lowercased.
[[nodiscard]] XaeStrSet xae_top_def_names(auto forms, XaeStrSet acc) {
  if (!al_is_pair(forms)) {
    return acc;
  } else {
    const auto f = xae_unwrap_mod_top(al_head(forms));
    const auto nm = [&]() -> AlVal {
      if (al_truthy(xae_impl_def_head_p(al_if(al_is_pair(f), [&]() { return al_head(f); }, [&]() { return nullptr; }))) &&
        al_is_pair(al_tail(f))) {
        return xae_def_hdr_name(al_head(al_tail(f)));
      } else {
        return nullptr;
      }
    }();
    return xae_top_def_names(
      al_tail(forms),
      al_if((al_is_sym(nm) && (!al_is_null(nm))), [&]() { return al_put(acc, al_string_downcase(al_str(nm)), true); }, [&]() { return acc; })
    );
  }
}

/// Rejects a declaration inside a user-written top-level or module-level `(progn ...)` left after macro expansion. The
/// compiler splices a progn only when its macro expander walks it (it mentions a macro); any other progn is one
/// top-level expression, so `(progn (def f () 1))` fails with `Unbound variable: def` instead of defining `f`.
[[nodiscard]] bool xae_chk_top_progn_decls(auto forms, XaeStrSet defs) {
  if (!al_is_pair(forms)) {
    return true;
  } else {
    const auto f = xae_unwrap_mod_top(al_head(forms));
    if (al_equal(xae_top_head(f), "progn") && al_truthy(xae_proper_list_p(f))) {
      (void)(xae_chk_progn_body(al_tail(f), defs));
    } else {
      (void)(true);
    }
    return xae_chk_top_progn_decls(al_tail(forms), defs);
  }
}

/// Walks the elements of a non-spliced progn, nested progns included, for a top-level-only declaration head.
[[nodiscard]] bool xae_chk_progn_body(auto xs, XaeStrSet defs) {
  if (!al_is_pair(xs)) {
    return true;
  } else {
    const auto x = al_head(xs);
    const auto hn = xae_top_head(x);
    if (al_equal(hn, "progn") && al_truthy(xae_proper_list_p(x))) {
      return xae_chk_progn_body(al_append(al_tail(x), al_tail(xs)), defs);
    } else if (xae_progn_decl_head_p(hn, defs)) {
      return al_truthy(xae_raise(al_cat("Unbound variable: ", hn)));
    } else {
      return xae_chk_progn_body(al_tail(xs), defs);
    }
  }
}

/// Rejects a user `defmacro`, `trait`, or `impl` inside a top-level or module-level `(progn ...)` with the compiler's
/// diagnostic (`xa-umac-chk-progn-defmacro-loop`); macro-emitted progns are spliced and collected later.
[[nodiscard]] AlVal xae_mac_chk_progn_defmacro(auto stk) {
  if (!al_is_pair(stk)) {
    return true;
  } else {
    const auto it = al_head(stk);
    const auto f = al_tail(it);
    const auto rem = al_tail(stk);
    if (al_is_pair(f) && al_is_sym(al_head(f)) && al_is_pair(al_tail(f))) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if (al_truthy(al_head(it)) && al_equal(hn, "defmacro")) {
        return xae_raise(al_cat("defmacro must be a top-level form, not inside (progn ...): ", al_format_sexp(al_head(al_tail(f)))));
      } else if (al_truthy(al_head(it)) && (al_equal(hn, "trait") || al_equal(hn, "impl"))) {
        return xae_raise(al_cat("Trait error: ", hn, " must be a top-level form, not inside (progn ...)"));
      } else if (al_equal(hn, "module") && al_is_pair(al_tail(al_tail(f)))) {
        return xae_mac_chk_progn_defmacro(xae_mac_tag_forms(al_tail(al_tail(f)), al_head(it), rem));
      } else if (al_equal(hn, "progn")) {
        return xae_mac_chk_progn_defmacro(xae_mac_tag_forms(al_tail(f), true, rem));
      } else {
        return xae_mac_chk_progn_defmacro(rem);
      }
    } else {
      return xae_mac_chk_progn_defmacro(rem);
    }
  }
}

/// Verifies user source code contains no forbidden __xam_ internal macro symbols.
[[nodiscard]] AlVal xae_mac_chk_no_xam(auto stk) {
  if (al_is_null(stk)) {
    return true;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_sym(x)) {
      if (al_truthy(xae_mac_xam_pfx_p(al_str(x)))) {
        return xae_raise(al_cat("Forbidden internal macro symbol in user code: ", al_str(x)));
      } else {
        return xae_mac_chk_no_xam(rem);
      }
    } else if (al_is_pair(x)) {
      return xae_mac_chk_no_xam(al_cons(al_head(x), al_cons(al_tail(x), rem)));
    } else if (al_is_vec(x)) {
      return xae_mac_chk_no_xam(xae_push_vec_work(x, al_fx_sub(al_len(x), int64_t{1}), rem));
    } else {
      return xae_mac_chk_no_xam(rem);
    }
  }
}

/// Parses defmacro fixed and &rest/dotted parameters, rejecting reserved, internal, and duplicate names.
[[nodiscard]] AlVal xae_mac_parse_params(auto ps, auto seen, auto fixed, auto mname) {
  if (al_is_null(ps)) {
    return al_cons(al_reverse(fixed), nullptr);
  } else if (al_is_sym(ps)) {
    const auto pn = al_string_downcase(al_str(ps));
    if (al_equal(pn, "nil") ||
      al_equal(pn, "t") ||
      al_equal(pn, "&rest") ||
      al_truthy(xae_mac_xam_pfx_p(pn)) ||
      al_truthy(xae_pv_bad_bind_p(pn, nullptr))) {
      return xae_raise(al_cat("Invalid defmacro rest parameter in ", mname));
    } else if (al_has(seen, pn)) {
      return xae_raise(al_cat("Duplicate defmacro parameter ", pn, " in ", mname));
    } else {
      return al_cons(al_reverse(fixed), ps);
    }
  } else if (al_is_pair(ps)) {
    const auto p = al_head(ps);
    const auto tl = al_tail(ps);
    if (al_is_null(al_is_sym(p)) || al_is_null(p) || al_eq(p, true)) {
      return xae_raise(al_cat("Invalid defmacro parameter in ", mname));
    } else {
      const auto pn = al_string_downcase(al_str(p));
      if (al_equal(pn, "&rest")) {
        if ((!al_is_pair(tl)) ||
          (!al_is_null(al_tail(tl))) ||
          (!al_is_sym(al_head(tl))) ||
          al_is_null(al_head(tl)) ||
          al_eq(al_head(tl), true)) {
          return xae_raise(al_cat("Malformed &rest parameter in defmacro ", mname));
        } else {
          const auto rn = al_string_downcase(al_str(al_head(tl)));
          if (al_equal(rn, "&rest") ||
            al_truthy(xae_mac_xam_pfx_p(rn)) ||
            al_truthy(xae_pv_bad_bind_p(rn, nullptr))) {
            return xae_raise(al_cat("Invalid &rest parameter name in defmacro ", mname));
          } else if (al_has(seen, rn)) {
            return xae_raise(al_cat("Duplicate defmacro parameter ", rn, " in ", mname));
          } else {
            return al_cons(al_reverse(fixed), al_head(tl));
          }
        }
      } else if (al_truthy(xae_mac_xam_pfx_p(pn)) || al_truthy(xae_pv_bad_bind_p(pn, nullptr))) {
        return xae_raise(al_cat("Invalid defmacro parameter ", pn, " in ", mname));
      } else if (al_has(seen, pn)) {
        return xae_raise(al_cat("Duplicate defmacro parameter ", pn, " in ", mname));
      } else {
        return xae_mac_parse_params(tl, al_put(seen, pn, true), al_cons(p, fixed), mname);
      }
    }
  } else {
    return xae_raise(al_cat("Malformed parameter list in defmacro ", mname));
  }
}

/// Rewrites auto-gensym foo# symbols inside quasiquoted vectors within a defmacro body.
[[nodiscard]] AlVal xae_mac_rw_gs_vec(auto v, auto i, auto n, auto depth, auto acc) {
  if (i >= n) {
    return al_vec_from_list(al_reverse(acc));
  } else {
    return xae_mac_rw_gs_vec(
      v,
      al_fx_add(i, int64_t{1}),
      n,
      depth,
      al_cons(xae_mac_rw_gs(al_at(v, i), true, depth), acc)
    );
  }
}

/// Rewrites depth-0 quasiquoted foo# symbols into ,(sym (cat "__mg_" (str __xam_mid) "_foo")) hygiene forms.
[[nodiscard]] AlVal xae_mac_rw_gs(auto form, auto in_qq, auto depth) {
  if (al_is_sym(form)) {
    if (al_truthy(in_qq) && (depth == int64_t{0})) {
      const auto st = al_str(form);
      const auto n = al_len(st);
      if ((n >= int64_t{2}) && (al_at(st, al_fx_sub(n, int64_t{1})) == int64_t{35})) {
        return al_list(
          al_sym("unquote"),
          al_list(
            al_sym("sym"),
            al_list(
              al_sym("cat"),
              "__mg_",
              al_list(al_sym("str"), al_sym("__xam_mid")),
              al_cat("_", al_sub(st, int64_t{0}, al_fx_sub(n, int64_t{1})))
            )
          )
        );
      } else {
        return form;
      }
    } else {
      return form;
    }
  } else if (al_is_vec(form)) {
    if (al_truthy(in_qq)) {
      return xae_mac_rw_gs_vec(form, int64_t{0}, al_len(form), depth, nullptr);
    } else {
      return form;
    }
  } else if (!al_is_pair(form)) {
    return form;
  } else {
    const auto hd = al_head(form);
    const auto tl = al_tail(form);
    if (!al_truthy(in_qq)) {
      if (al_is_sym(hd) &&
        al_truthy([&]() -> AlVal {
          const auto hn = al_string_downcase(al_str(hd));
          return (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"));
        }())) {
        return form;
      } else if (al_is_sym(hd) &&
        al_equal(al_string_downcase(al_str(hd)), "quasiquote") &&
        al_is_pair(tl) &&
        al_is_null(al_tail(tl))) {
        return al_list(hd, xae_mac_rw_gs(al_head(tl), true, int64_t{0}));
      } else {
        return al_cons(xae_mac_rw_gs(hd, nullptr, int64_t{0}), xae_mac_rw_gs(tl, nullptr, int64_t{0}));
      }
    } else if (al_is_sym(hd) &&
      al_truthy([&]() -> AlVal {
        const auto hn = al_string_downcase(al_str(hd));
        return (al_equal(hn, "unquote") || al_equal(hn, "unquote-splicing"));
      }()) &&
      al_is_pair(tl) &&
      al_is_null(al_tail(tl))) {
      if (depth == int64_t{0}) {
        return al_list(hd, xae_mac_rw_gs(al_head(tl), nullptr, int64_t{0}));
      } else {
        return al_list(hd, xae_mac_rw_gs(al_head(tl), true, al_fx_sub(depth, int64_t{1})));
      }
    } else if (al_is_sym(hd) &&
      al_equal(al_string_downcase(al_str(hd)), "quasiquote") &&
      al_is_pair(tl) &&
      al_is_null(al_tail(tl))) {
      return al_list(hd, xae_mac_rw_gs(al_head(tl), true, al_fx_add(depth, int64_t{1})));
    } else {
      return al_cons(xae_mac_rw_gs(hd, true, depth), xae_mac_rw_gs(tl, true, depth));
    }
  }
}

/// Parses the numeric expansion id from a __mg_<id>_... symbol (bounded 61-bit fixnum), returning -1 on overflow.
[[nodiscard]] int64_t xae_mac_parse_mg_id(std::string s, int64_t i, int64_t n, int64_t acc) {
  return xae_mac_mgid_loop(s, i, n, acc);
}

/// Collects all pre-existing __mg_<id>_... symbol names embedded in a defmacro's own definition body.
[[nodiscard]] AlVal xae_mac_mg_ids(auto stk, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_sym(x)) {
      const auto s = al_string_downcase(al_str(x));
      const auto n = al_len(s);
      const auto v = al_if(((n > int64_t{6}) && al_equal(al_sub(s, int64_t{0}, int64_t{5}), "__mg_")), [&]() { return xae_mac_parse_mg_id(s, int64_t{5}, n, int64_t{0}); }, [&]() { return int64_t{-1}; });
      return xae_mac_mg_ids(
        rem,
        al_if((v >= int64_t{0}), [&]() { return al_cons(s, acc); }, [&]() { return acc; })
      );
    } else if (al_is_pair(x)) {
      return xae_mac_mg_ids(al_cons(al_head(x), al_cons(al_tail(x), rem)), acc);
    } else if (al_is_vec(x)) {
      return xae_mac_mg_ids(xae_push_vec_work(x, al_fx_sub(al_len(x), int64_t{1}), rem), acc);
    } else {
      return xae_mac_mg_ids(rem, acc);
    }
  }
}

/// Finds the highest __mg_<id>_... expansion id already present in source so fresh gensym ids never collide.
[[nodiscard]] AlVal xae_mac_max_mg(auto stk, auto best) {
  if (al_is_null(stk)) {
    return best;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_sym(x)) {
      const auto s = al_string_downcase(al_str(x));
      const auto n = al_len(s);
      if ((n > int64_t{6}) && al_equal(al_sub(s, int64_t{0}, int64_t{5}), "__mg_")) {
        const auto v = xae_mac_parse_mg_id(s, int64_t{5}, n, int64_t{0});
        return xae_mac_max_mg(rem, al_if((v > best), [&]() { return v; }, [&]() { return best; }));
      } else {
        return xae_mac_max_mg(rem, best);
      }
    } else if (al_is_pair(x)) {
      return xae_mac_max_mg(al_cons(al_head(x), al_cons(al_tail(x), rem)), best);
    } else if (al_is_vec(x)) {
      return xae_mac_max_mg(xae_push_vec_work(x, al_fx_sub(al_len(x), int64_t{1}), rem), best);
    } else {
      return xae_mac_max_mg(rem, best);
    }
  }
}

/// Checks whether any depth-0 unquote hole inside a quasiquoted vector references a macro in mset.
[[nodiscard]] AlVal xae_mac_uses_code_qq_vec(auto v, auto i, auto n, auto depth, auto mset, auto lex) {
  if (i >= n) {
    return nullptr;
  } else if (al_truthy(xae_mac_uses_code_qq(al_at(v, i), depth, mset, lex))) {
    return true;
  } else {
    return xae_mac_uses_code_qq_vec(v, al_fx_add(i, int64_t{1}), n, depth, mset, lex);
  }
}

/// Walks a quasiquote template to detect unshadowed macro references inside evaluated unquote holes.
[[nodiscard]] AlVal xae_mac_uses_code_qq(auto form, auto depth, auto mset, auto lex) {
  if (al_is_vec(form)) {
    return xae_mac_uses_code_qq_vec(form, int64_t{0}, al_len(form), depth, mset, lex);
  } else if (!al_is_pair(form)) {
    return nullptr;
  } else {
    const auto hd = al_head(form);
    const auto tl = al_tail(form);
    if (al_is_sym(hd) &&
      al_truthy([&]() -> AlVal {
        const auto hn = al_string_downcase(al_str(hd));
        return (al_equal(hn, "unquote") || al_equal(hn, "unquote-splicing"));
      }()) &&
      al_is_pair(tl) &&
      al_is_null(al_tail(tl))) {
      if (depth == int64_t{0}) {
        return xae_mac_uses_code(al_list(al_cons(al_head(tl), lex)), mset);
      } else {
        return xae_mac_uses_code_qq(al_head(tl), al_fx_sub(depth, int64_t{1}), mset, lex);
      }
    } else if (al_is_sym(hd) &&
      al_equal(al_string_downcase(al_str(hd)), "quasiquote") &&
      al_is_pair(tl) &&
      al_is_null(al_tail(tl))) {
      return xae_mac_uses_code_qq(al_head(tl), al_fx_add(depth, int64_t{1}), mset, lex);
    } else {
      return al_or(
        xae_mac_uses_code_qq(hd, depth, mset, lex),
        [&]() -> AlVal {
          return xae_mac_uses_code_qq(tl, depth, mset, lex);
        }
      );
    }
  }
}

/// Pushes each sub-expression paired with the current lexical map onto the macro-usage search work stack.
[[nodiscard]] AlVal xae_mac_push_lex(auto xs, auto lex, auto stk) {
  if (al_is_null(xs)) {
    return stk;
  } else if (al_is_pair(xs)) {
    return xae_mac_push_lex(al_tail(xs), lex, al_cons(al_cons(al_head(xs), lex), stk));
  } else {
    return al_cons(al_cons(xs, lex), stk);
  }
}

/// Pushes let/let*/par-let initializers with appropriate shadowing maps onto the macro-usage work stack.
[[nodiscard]] AlVal xae_mac_uses_let_bnds(auto bnds, auto lex, auto blex, auto is_star, auto stk) {
  if (!al_is_pair(bnds)) {
    return al_cons(stk, blex);
  } else {
    const auto b = al_head(bnds);
    if (al_is_pair(b) && al_is_pair(al_tail(b)) && al_is_null(al_tail(al_tail(b)))) {
      return xae_mac_uses_let_bnds(
        al_tail(bnds),
        lex,
        xae_mac_bind_one(al_head(b), blex),
        is_star,
        al_cons(al_cons(al_head(al_tail(b)), al_if(al_truthy(is_star), [&]() { return blex; }, [&]() { return lex; })), stk)
      );
    } else {
      const auto nb = al_if(al_is_pair(b), [&]() { return xae_mac_bind_one(al_head(b), blex); }, [&]() { return xae_mac_bind_one(b, blex); });
      return xae_mac_uses_let_bnds(al_tail(bnds), lex, nb, is_star, stk);
    }
  }
}

/// Pushes case clause bodies (skipping literal keys) onto the macro-usage work stack.
[[nodiscard]] AlVal xae_mac_uses_case_cls(auto cls, auto lex, auto stk) {
  if (!al_is_pair(cls)) {
    return stk;
  } else {
    const auto cl = al_head(cls);
    return xae_mac_uses_case_cls(
      al_tail(cls),
      lex,
      al_if(al_is_pair(cl), [&]() { return xae_mac_push_lex(al_tail(cl), lex, stk); }, [&]() { return stk; })
    );
  }
}

/// Pushes match/recv-match arm bodies (and :after timeouts) with pattern-bound shadowing onto the work stack.
[[nodiscard]] AlVal xae_mac_uses_match_cls(auto cls, auto isrecv, auto lex, auto stk) {
  if (!al_is_pair(cls)) {
    return stk;
  } else {
    const auto cl = al_head(cls);
    if (!al_is_pair(cl)) {
      return xae_mac_uses_match_cls(al_tail(cls), isrecv, lex, stk);
    } else {
      const auto pat = al_head(cl);
      const auto crem = al_tail(cl);
      if (al_truthy(isrecv) &&
        al_is_pair(pat) &&
        al_is_sym(al_head(pat)) &&
        al_equal(al_string_downcase(al_str(al_head(pat))), ":after") &&
        al_is_pair(al_tail(pat))) {
        return xae_mac_uses_match_cls(
          al_tail(cls),
          isrecv,
          lex,
          al_cons(al_cons(al_head(al_tail(pat)), lex), xae_mac_push_lex(crem, lex, stk))
        );
      } else {
        const auto nlex = xae_mac_clause_pat_lex(pat, lex);
        const auto s0 = xae_t18_mac_uses_pat_dflts(pat, lex, stk);
        return xae_mac_uses_match_cls(al_tail(cls), isrecv, lex, xae_mac_push_lex(crem, nlex, s0));
      }
    }
  }
}

/// Scope-aware check testing whether an AST contains any unshadowed reference to a macro in mset.
[[nodiscard]] AlVal xae_mac_uses_code(auto stk, auto mset) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto it = al_head(stk);
    const auto rem = al_tail(stk);
    const auto x = al_head(it);
    const auto lex = al_tail(it);
    if (al_is_sym(x)) {
      const auto sn = al_string_downcase(al_str(x));
      if (al_has(mset, sn) && (!(al_has(lex, sn)))) {
        return true;
      } else {
        return xae_mac_uses_code(rem, mset);
      }
    } else if (!al_is_pair(x)) {
      return xae_mac_uses_code(rem, mset);
    } else if (!al_is_sym(al_head(x))) {
      return xae_mac_uses_code(xae_mac_push_lex(x, lex, rem), mset);
    } else {
      const auto hd = al_head(x);
      const auto tl = al_tail(x);
      const auto hn = al_string_downcase(al_str(al_head(x)));
      if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
        return xae_mac_uses_code(rem, mset);
      } else if (al_equal(hn, "quasiquote") && al_is_pair(tl) && al_is_null(al_tail(tl))) {
        if (al_truthy(xae_mac_uses_code_qq(al_head(tl), int64_t{0}, mset, lex))) {
          return true;
        } else {
          return xae_mac_uses_code(rem, mset);
        }
      } else if ((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) && al_is_pair(tl)) {
        const auto pr = xae_mac_uses_let_bnds(al_head(tl), lex, lex, al_equal(hn, "let*"), rem);
        return xae_mac_uses_code(xae_mac_push_lex(al_tail(tl), al_tail(pr), al_head(pr)), mset);
      } else if ((al_equal(hn, "mv-let") || al_equal(hn, "bind")) &&
        al_is_pair(tl) &&
        al_is_pair(al_tail(tl))) {
        const auto nlex = xae_mac_bind_ps(al_head(tl), lex);
        return xae_mac_uses_code(
          al_cons(al_cons(al_head(al_tail(tl)), lex), xae_mac_push_lex(al_tail(al_tail(tl)), nlex, rem)),
          mset
        );
      } else if (al_equal(hn, "lambda") && al_is_pair(tl)) {
        const auto after = al_tail(tl);
        const auto body = [&]() -> AlVal {
          if (al_is_pair(after) &&
            al_is_sym(al_head(after)) &&
            al_equal(al_string_downcase(al_str(al_head(after))), "->") &&
            al_is_pair(al_tail(after))) {
            return al_tail(al_tail(after));
          } else {
            return after;
          }
        }();
        return xae_mac_uses_code(xae_mac_push_lex(body, xae_mac_bind_ps(al_head(tl), lex), rem), mset);
      } else if (al_equal(hn, "case") && al_is_pair(tl)) {
        return xae_mac_uses_code(
          al_cons(al_cons(al_head(tl), lex), xae_mac_uses_case_cls(al_tail(tl), lex, rem)),
          mset
        );
      } else if (al_equal(hn, "match") && al_is_pair(tl)) {
        return xae_mac_uses_code(
          al_cons(al_cons(al_head(tl), lex), xae_mac_uses_match_cls(al_tail(tl), nullptr, lex, rem)),
          mset
        );
      } else if (al_equal(hn, "recv-match")) {
        return xae_mac_uses_code(xae_mac_uses_match_cls(tl, true, lex, rem), mset);
      } else if ((al_equal(hn, "if-some") || al_equal(hn, "when-some")) && al_is_pair(tl)) {
        return xae_mac_uses_code(xae_t18_mac_uses_some(hn, tl, lex, rem), mset);
      } else if ((al_equal(hn, "if-match") || al_equal(hn, "when-match")) &&
        al_is_pair(tl) &&
        al_is_pair(al_tail(tl)) &&
        al_is_pair(al_tail(al_tail(tl)))) {
        return xae_mac_uses_code(xae_t18_mac_uses_ifmatch(hn, tl, lex, rem), mset);
      } else {
        return xae_mac_uses_code(al_cons(al_cons(hd, lex), xae_mac_push_lex(tl, lex, rem)), mset);
      }
    }
  }
}

/// Fast syntactic pre-check testing whether any symbol in an AST matches a registered macro name.
[[nodiscard]] bool xae_mac_uses_any(std::vector<AlVal> stk, XaeStrSet mset) {
  if (al_list_empty(stk)) {
    return false;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_sym(x)) {
      if (al_has(mset, al_string_downcase(al_str(x)))) {
        return true;
      } else {
        return xae_mac_uses_any(rem, mset);
      }
    } else if (al_is_pair(x)) {
      return xae_mac_uses_any(al_cons(al_head(x), al_cons(al_tail(x), rem)), mset);
    } else if (al_is_vec(x)) {
      return xae_mac_uses_any(xae_push_vec_work(x, al_fx_sub(al_len(x), int64_t{1}), rem), mset);
    } else {
      return xae_mac_uses_any(rem, mset);
    }
  }
}

/// Pre-scans top-level defmacro forms to validate names, purity, uniqueness, and parameters before expansion.
[[nodiscard]] XaeStrSet xae_mac_collect_set(std::vector<AlVal> forms, XaeStrSet acc) {
  if (al_list_empty(forms)) {
    return acc;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_equal(al_string_downcase(al_str(al_head(f))), "defmacro")) {
      if ((!al_truthy(xae_proper_list_p(f))) ||
        (xae_proper_list_len_loop(f, int64_t{0}) < int64_t{4}) ||
        (!al_is_sym(al_head(al_tail(f))))) {
        return xae_raise("Malformed defmacro");
      } else {
        const auto mn = al_string_downcase(al_str(al_head(al_tail(f))));
        const auto body = al_tail(al_tail(al_tail(f)));
        if (al_truthy(xae_mac_reserved_p(mn))) {
          return xae_raise(al_cat("Cannot define defmacro with reserved name: ", mn));
        } else if (al_has(acc, mn)) {
          return xae_raise(al_cat("Duplicate defmacro: ", mn));
        } else if (al_is_pair(al_tail(body)) && al_truthy(xae_mac_cap_spec_p(al_head(body)))) {
          return xae_raise(al_cat("defmacro must be pure; capability annotations are not allowed on ", mn));
        } else {
          [[maybe_unused]] const auto _p = xae_mac_parse_params(al_nth(int64_t{2}, f), AlMap{}, nullptr, mn);
          return xae_mac_collect_set(al_tail(forms), al_put(acc, mn, true));
        }
      }
    } else {
      return xae_mac_collect_set(al_tail(forms), acc);
    }
  }
}

/// Binds macro call arguments to fixed parameters and an optional &rest parameter, raising on arity mismatch.
[[nodiscard]] AlVal xae_mac_bind_args(auto fixed, auto rest_sym, auto args, auto lenv, auto mname) {
  if (al_is_null(fixed)) {
    if (al_is_null(rest_sym)) {
      if (al_is_null(args)) {
        return lenv;
      } else {
        return xae_raise(al_cat("Macro ", mname, " arity mismatch"));
      }
    } else {
      return al_cons(al_cons(rest_sym, args), lenv);
    }
  } else if (!al_is_pair(args)) {
    return xae_raise(al_cat("Macro ", mname, " expects more arguments"));
  } else {
    return xae_mac_bind_args(
      al_tail(fixed),
      rest_sym,
      al_tail(args),
      al_cons(al_cons(al_head(fixed), al_head(args)), lenv),
      mname
    );
  }
}

/// Executes one defmacro invocation in the sandboxed macro env with a fresh __xam_mid and audits its output against gm.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_mac_apply(auto mrec, auto args, auto mid, auto menv, auto gm) {
  const auto mname = al_at_c<0>(mrec);
  const auto fixed = al_at_c<1>(mrec);
  const auto rest_sym = al_at_c<2>(mrec);
  const auto body = al_at_c<3>(mrec);
  const auto lenv0 = al_list(al_cons(al_sym("__xam_mid"), mid));
  const auto nargs = xae_proper_list_len_loop(args, int64_t{0});
  const auto nfix = xae_proper_list_len_loop(fixed, int64_t{0});
  [[maybe_unused]] const auto _arity = [&]() -> AlVal {
    if (nargs < int64_t{0}) {
      return true;
    } else if (al_is_null(rest_sym) && (!(nargs == nfix))) {
      return xae_raise(al_cat("Macro ", mname, " expects ", al_str(nfix), " arg(s)"));
    } else if ((!al_is_null(rest_sym)) && (nargs < nfix)) {
      return xae_raise(al_cat("Macro ", mname, " expects at least ", al_str(nfix), " arg(s)"));
    } else {
      return true;
    }
  }();
  const auto lenv = xae_mac_bind_args(fixed, rest_sym, args, lenv0, mname);
  const auto [res, _ng] = xae_eval_nt(body, lenv, menv);
  const auto gm2 = xae_mac_chk_out_loop(
    std::vector<AlVal>{res},
    args,
    mid,
    int64_t{0},
    al_vec_get_or(mrec, int64_t{4}, nullptr),
    al_narrow<std::unordered_map<std::string, AlVal>>(gm),
    al_vec_get_or(mrec, int64_t{5}, AlMap{}),
    al_vec_get_or(mrec, int64_t{6}, nullptr)
  );
  return std::make_tuple(res, gm2);
}

/// Macro-expands a list of expressions left-to-right, preserving any improper tail for downstream validation.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xae_mac_exp_list(auto xs, auto mmap, auto lex, auto mid, auto tot, auto menv, auto acc) {
  if (!al_is_pair(xs)) {
    return std::make_tuple(xae_rev_append_tail(acc, xs), mid, tot);
  } else {
    const auto [v, m1, t1] = xae_mac_exp_expr(al_head(xs), mmap, lex, int64_t{0}, mid, tot, menv);
    return xae_mac_exp_list(al_tail(xs), mmap, lex, m1, t1, menv, al_cons(v, acc));
  }
}

/// Macro-expands unquote holes inside a quasiquoted vector literal.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xae_mac_exp_qq_vec(auto v, auto i, auto n, auto depth, auto mmap, auto lex, auto mid, auto tot, auto menv, auto acc) {
  if (i >= n) {
    return std::make_tuple(al_vec_from_list(al_reverse(acc)), mid, tot);
  } else {
    const auto [ev, m1, t1] = xae_mac_exp_qq(al_at(v, i), depth, mmap, lex, mid, tot, menv);
    return xae_mac_exp_qq_vec(
      v,
      al_fx_add(i, int64_t{1}),
      n,
      depth,
      mmap,
      lex,
      m1,
      t1,
      menv,
      al_cons(ev, acc)
    );
  }
}

/// Macro-expands only depth-0 unquote/unquote-splicing holes inside quasiquote templates.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xae_mac_exp_qq(auto form, auto depth, auto mmap, auto lex, auto mid, auto tot, auto menv) {
  if (al_is_vec(form)) {
    return xae_mac_exp_qq_vec(
      form,
      int64_t{0},
      al_len(form),
      depth,
      mmap,
      lex,
      mid,
      tot,
      menv,
      nullptr
    );
  } else if (!al_is_pair(form)) {
    return std::make_tuple(form, mid, tot);
  } else {
    const auto hd = al_head(form);
    const auto tl = al_tail(form);
    if (al_is_sym(hd) &&
      al_truthy([&]() -> AlVal {
        const auto hn = al_string_downcase(al_str(hd));
        return (al_equal(hn, "unquote") || al_equal(hn, "unquote-splicing"));
      }()) &&
      al_is_pair(tl) &&
      al_is_null(al_tail(tl))) {
      if (depth == int64_t{0}) {
        const auto [v, m1, t1] = xae_mac_exp_expr(al_head(tl), mmap, lex, int64_t{0}, mid, tot, menv);
        return std::make_tuple(al_list(hd, v), m1, t1);
      } else {
        const auto [v, m1, t1] = xae_mac_exp_qq(al_head(tl), al_fx_sub(depth, int64_t{1}), mmap, lex, mid, tot, menv);
        return std::make_tuple(al_list(hd, v), m1, t1);
      }
    } else if (al_is_sym(hd) &&
      al_equal(al_string_downcase(al_str(hd)), "quasiquote") &&
      al_is_pair(tl) &&
      al_is_null(al_tail(tl))) {
      const auto [v, m1, t1] = xae_mac_exp_qq(al_head(tl), al_fx_add(depth, int64_t{1}), mmap, lex, mid, tot, menv);
      return std::make_tuple(al_list(hd, v), m1, t1);
    } else {
      const auto [a, m1, t1] = xae_mac_exp_qq(hd, depth, mmap, lex, mid, tot, menv);
      const auto [d, m2, t2] = xae_mac_exp_qq(tl, depth, mmap, lex, m1, t1, menv);
      return std::make_tuple(al_cons(a, d), m2, t2);
    }
  }
}

/// Macro-expands let/let*/par-let initializers while tracking shadowing and preserving any improper tail for validation.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xae_mac_exp_let_bnds(auto bnds, auto mmap, auto lex, auto blex, auto is_star, auto mid, auto tot, auto menv, auto acc) {
  if (!al_is_pair(bnds)) {
    return std::make_tuple(xae_rev_append_tail(acc, bnds), blex, mid, tot);
  } else {
    const auto b = al_head(bnds);
    if (al_is_pair(b) && al_is_pair(al_tail(b)) && al_is_null(al_tail(al_tail(b)))) {
      const auto [v, m1, t1] = xae_mac_exp_expr(
        al_head(al_tail(b)),
        mmap,
        al_if(al_truthy(is_star), [&]() { return blex; }, [&]() { return lex; }),
        int64_t{0},
        mid,
        tot,
        menv
      );
      return xae_mac_exp_let_bnds(
        al_tail(bnds),
        mmap,
        lex,
        xae_mac_bind_one(al_head(b), blex),
        is_star,
        m1,
        t1,
        menv,
        al_cons(al_list(al_head(b), v), acc)
      );
    } else if (al_is_pair(b) && al_is_null(al_tail(b))) {
      return xae_mac_exp_let_bnds(
        al_tail(bnds),
        mmap,
        lex,
        xae_mac_bind_one(al_head(b), blex),
        is_star,
        mid,
        tot,
        menv,
        al_cons(b, acc)
      );
    } else if (al_is_sym(b)) {
      return xae_mac_exp_let_bnds(
        al_tail(bnds),
        mmap,
        lex,
        xae_mac_bind_one(b, blex),
        is_star,
        mid,
        tot,
        menv,
        al_cons(b, acc)
      );
    } else {
      return xae_mac_exp_let_bnds(
        al_tail(bnds),
        mmap,
        lex,
        blex,
        is_star,
        mid,
        tot,
        menv,
        al_cons(b, acc)
      );
    }
  }
}

/// Macro-expands test and body forms across all clauses of a cond expression, preserving any improper tail.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xae_mac_exp_cond(auto cls, auto mmap, auto lex, auto mid, auto tot, auto menv, auto acc) {
  if (!al_is_pair(cls)) {
    return std::make_tuple(xae_rev_append_tail(acc, cls), mid, tot);
  } else {
    const auto cl = al_head(cls);
    if (al_is_pair(cl)) {
      const auto [ncl, m1, t1] = xae_mac_exp_list(cl, mmap, lex, mid, tot, menv, nullptr);
      return xae_mac_exp_cond(al_tail(cls), mmap, lex, m1, t1, menv, al_cons(ncl, acc));
    } else {
      return xae_mac_exp_cond(al_tail(cls), mmap, lex, mid, tot, menv, al_cons(cl, acc));
    }
  }
}

/// Macro-expands body expressions of case clauses while leaving datum keys unexpanded and preserving improper tails.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xae_mac_exp_case(auto cls, auto mmap, auto lex, auto mid, auto tot, auto menv, auto acc) {
  if (!al_is_pair(cls)) {
    return std::make_tuple(xae_rev_append_tail(acc, cls), mid, tot);
  } else {
    const auto cl = al_head(cls);
    if (al_is_pair(cl)) {
      const auto [nb, m1, t1] = xae_mac_exp_list(al_tail(cl), mmap, lex, mid, tot, menv, nullptr);
      return xae_mac_exp_case(
        al_tail(cls),
        mmap,
        lex,
        m1,
        t1,
        menv,
        al_cons(al_cons(al_head(cl), nb), acc)
      );
    } else {
      return xae_mac_exp_case(al_tail(cls), mmap, lex, mid, tot, menv, al_cons(cl, acc));
    }
  }
}

/// Pushes all elements (and dotted tail) of a pattern list onto the pattern-binder extraction stack.
[[nodiscard]] AlVal xae_mac_push_any(auto xs, auto stk) {
  if (al_is_null(xs)) {
    return stk;
  } else if (al_is_pair(xs)) {
    return xae_mac_push_any(al_tail(xs), al_cons(al_head(xs), stk));
  } else {
    return al_cons(xs, stk);
  }
}

/// Extracts pattern-bound variable names into the lexical map so macro calls shadowed by match vars are skipped; a
/// nested `else` binds like any name (a bare top-level `else` head is handled by `xae-mac-clause-pat-lex`).
[[nodiscard]] AlVal xae_mac_pat_lex(auto stk, auto lex) {
  if (al_is_null(stk)) {
    return lex;
  } else {
    const auto p = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_null(p) || al_eq(p, true) || al_is_int(p) || al_is_str(p)) {
      return xae_mac_pat_lex(rem, lex);
    } else if (al_is_sym(p)) {
      const auto s = al_string_downcase(al_str(p));
      if (al_equal(s, "_")) {
        return xae_mac_pat_lex(rem, lex);
      } else {
        return xae_mac_pat_lex(rem, al_put(lex, s, true));
      }
    } else if (al_is_pair(p)) {
      if (al_is_sym(al_head(p)) &&
        (al_eq(al_head(p), al_sym("quote")) || al_eq(al_head(p), al_sym("__xa_vec_lit")))) {
        return xae_mac_pat_lex(rem, lex);
      } else if (al_truthy(xae_t18_ty_pat_p(p))) {
        return xae_mac_pat_lex(
          al_if(al_is_pair(al_tail(p)), [&]() { return al_cons(al_head(al_tail(p)), rem); }, [&]() { return rem; }),
          lex
        );
      } else if (al_truthy(xae_t18_rec_pat_p(p))) {
        const auto it = xae_t18_rec_extract_items(al_tail(p), nullptr, nullptr);
        return xae_mac_pat_lex(
          xae_mac_push_any(al_tail(it), rem),
          xae_t18_add_binders_set(al_head(it), lex)
        );
      } else {
        return xae_mac_pat_lex(xae_mac_push_any(al_tail(p), rem), lex);
      }
    } else {
      return xae_mac_pat_lex(rem, lex);
    }
  }
}

/// Shadowing scope of one clause pattern: a bare top-level `else` catch-all binds nothing, mirroring the compiler.
[[nodiscard]] AlVal xae_mac_clause_pat_lex(auto pat, auto lex) {
  if (al_is_sym(pat) && (!al_is_null(pat)) && al_equal(al_string_downcase(al_str(pat)), "else")) {
    return lex;
  } else {
    return xae_mac_pat_lex(al_list(pat), lex);
  }
}

/// Macro-expands match/recv-match guards, bodies, and :after timeouts under per-arm scopes, preserving improper tails.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xae_mac_exp_match(auto cls, auto isrecv, auto mmap, auto lex, auto mid, auto tot, auto menv, auto acc) {
  if (!al_is_pair(cls)) {
    return std::make_tuple(xae_rev_append_tail(acc, cls), mid, tot);
  } else {
    const auto cl = al_head(cls);
    if (!(al_is_pair(cl) && al_is_pair(al_tail(cl)))) {
      return xae_mac_exp_match(al_tail(cls), isrecv, mmap, lex, mid, tot, menv, al_cons(cl, acc));
    } else {
      const auto pat = al_head(cl);
      const auto crem = al_tail(cl);
      if (al_truthy(isrecv) &&
        al_is_pair(pat) &&
        al_is_sym(al_head(pat)) &&
        al_equal(al_string_downcase(al_str(al_head(pat))), ":after") &&
        al_is_pair(al_tail(pat))) {
        const auto [nt, m1, t1] = xae_mac_exp_expr(al_head(al_tail(pat)), mmap, lex, int64_t{0}, mid, tot, menv);
        const auto [nb, m2, t2] = xae_mac_exp_list(crem, mmap, lex, m1, t1, menv, nullptr);
        return xae_mac_exp_match(
          al_tail(cls),
          isrecv,
          mmap,
          lex,
          m2,
          t2,
          menv,
          al_cons(al_cons(al_list(al_head(pat), nt), nb), acc)
        );
      } else {
        const auto [npat, m0, t0] = xae_t18_mac_exp_pat(pat, mmap, lex, mid, tot, menv);
        const auto nlex = xae_mac_clause_pat_lex(npat, lex);
        if (al_is_sym(al_head(crem)) &&
          al_equal(al_string_downcase(al_str(al_head(crem))), ":when") &&
          al_is_pair(al_tail(crem)) &&
          al_is_pair(al_tail(al_tail(crem)))) {
          const auto [ng, m1, t1] = xae_mac_exp_expr(al_head(al_tail(crem)), mmap, nlex, int64_t{0}, m0, t0, menv);
          const auto [nb, m2, t2] = xae_mac_exp_list(al_tail(al_tail(crem)), mmap, nlex, m1, t1, menv, nullptr);
          return xae_mac_exp_match(
            al_tail(cls),
            isrecv,
            mmap,
            lex,
            m2,
            t2,
            menv,
            al_cons(al_cons(npat, al_cons(al_head(crem), al_cons(ng, nb))), acc)
          );
        } else {
          const auto [nb, m1, t1] = xae_mac_exp_list(crem, mmap, nlex, m0, t0, menv, nullptr);
          return xae_mac_exp_match(
            al_tail(cls),
            isrecv,
            mmap,
            lex,
            m1,
            t1,
            menv,
            al_cons(al_cons(npat, nb), acc)
          );
        }
      }
    }
  }
}

/// Macro-expands ->> pipeline steps, preserving any improper tail for downstream validation.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xae_mac_exp_tsteps(auto sts, auto mmap, auto lex, auto mid, auto tot, auto menv, auto acc) {
  if (!al_is_pair(sts)) {
    return std::make_tuple(xae_rev_append_tail(acc, sts), mid, tot);
  } else {
    const auto st = al_head(sts);
    if (al_is_pair(st) && al_is_sym(al_head(st))) {
      const auto [na, m1, t1] = xae_mac_exp_list(al_tail(st), mmap, lex, mid, tot, menv, nullptr);
      return xae_mac_exp_tsteps(
        al_tail(sts),
        mmap,
        lex,
        m1,
        t1,
        menv,
        al_cons(al_cons(al_head(st), na), acc)
      );
    } else if (al_is_pair(st) && al_is_pair(al_head(st)) && al_truthy(xae_proper_list_p(st))) {
      const auto [ns, m1, t1] = xae_mac_exp_list(st, mmap, lex, mid, tot, menv, nullptr);
      return xae_mac_exp_tsteps(al_tail(sts), mmap, lex, m1, t1, menv, al_cons(ns, acc));
    } else {
      return xae_mac_exp_tsteps(al_tail(sts), mmap, lex, mid, tot, menv, al_cons(st, acc));
    }
  }
}

/// Core recursive macro expander enforcing lexical shadowing, depth limit (256), and total count limit (200,000).
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xae_mac_exp_expr(auto expr, auto mmap, auto lex, auto step, auto mid, auto tot, auto menv) {
  if (!al_is_pair(expr)) {
    return std::make_tuple(expr, mid, tot);
  } else if ((step == int64_t{0}) &&
    (!(xae_mac_uses_any(std::vector<AlVal>{expr}, al_narrow<XaeStrSet>(mmap))))) {
    return std::make_tuple(expr, mid, tot);
  } else if (!al_truthy(xae_proper_list_p(expr))) {
    if (al_is_sym(al_head(expr)) &&
      al_truthy([&]() -> AlVal {
        const auto hn = al_string_downcase(al_str(al_head(expr)));
        return (al_has(mmap, hn) && (!(al_has(lex, hn))));
      }())) {
      return xae_raise(al_cat("Malformed macro call: improper argument list in ", al_str(al_head(expr))));
    } else {
      return std::make_tuple(expr, mid, tot);
    }
  } else {
    const auto hd = al_head(expr);
    const auto args = al_tail(expr);
    if (!al_is_sym(hd)) {
      return xae_mac_exp_list(expr, mmap, lex, mid, tot, menv, nullptr);
    } else {
      const auto hn = al_string_downcase(al_str(hd));
      if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
        return std::make_tuple(expr, mid, tot);
      } else if (al_equal(hn, "quasiquote") && al_is_pair(args) && al_is_null(al_tail(args))) {
        const auto [v, m1, t1] = xae_mac_exp_qq(al_head(args), int64_t{0}, mmap, lex, mid, tot, menv);
        return std::make_tuple(al_list(hd, v), m1, t1);
      } else if ((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) &&
        al_is_pair(args)) {
        const auto [nb, blex, m1, t1] = xae_mac_exp_let_bnds(
          al_head(args),
          mmap,
          lex,
          lex,
          al_equal(hn, "let*"),
          mid,
          tot,
          menv,
          nullptr
        );
        const auto [nbody, m2, t2] = xae_mac_exp_list(al_tail(args), mmap, blex, m1, t1, menv, nullptr);
        return std::make_tuple(al_cons(hd, al_cons(nb, nbody)), m2, t2);
      } else if ((al_equal(hn, "bind") || al_equal(hn, "mv-let")) &&
        al_is_pair(args) &&
        al_is_pair(al_tail(args))) {
        const auto [np, m1, t1] = xae_mac_exp_expr(al_head(al_tail(args)), mmap, lex, int64_t{0}, mid, tot, menv);
        const auto [nbody, m2, t2] = xae_mac_exp_list(
          al_tail(al_tail(args)),
          mmap,
          xae_mac_bind_ps(al_head(args), lex),
          m1,
          t1,
          menv,
          nullptr
        );
        return std::make_tuple(al_cons(hd, al_cons(al_head(args), al_cons(np, nbody))), m2, t2);
      } else if (al_equal(hn, "lambda") && al_is_pair(args)) {
        const auto after = al_tail(args);
        const auto hasret = (al_is_pair(after) &&
          al_is_sym(al_head(after)) &&
          al_equal(al_string_downcase(al_str(al_head(after))), "->") &&
          al_is_pair(al_tail(after)));
        const auto nlex = xae_mac_bind_ps(al_head(args), lex);
        if (al_truthy(hasret)) {
          const auto [nbody, m1, t1] = xae_mac_exp_list(al_tail(al_tail(after)), mmap, nlex, mid, tot, menv, nullptr);
          return std::make_tuple(al_cons(hd, al_cons(al_head(args), al_cons(al_head(after), al_cons(al_head(al_tail(after)), nbody)))), m1, t1);
        } else {
          const auto [nbody, m1, t1] = xae_mac_exp_list(after, mmap, nlex, mid, tot, menv, nullptr);
          return std::make_tuple(al_cons(hd, al_cons(al_head(args), nbody)), m1, t1);
        }
      } else if (al_equal(hn, "cond")) {
        const auto [ncls, m1, t1] = xae_mac_exp_cond(args, mmap, lex, mid, tot, menv, nullptr);
        return std::make_tuple(al_cons(hd, ncls), m1, t1);
      } else if (al_equal(hn, "case") && al_is_pair(args)) {
        const auto [nk, m1, t1] = xae_mac_exp_expr(al_head(args), mmap, lex, int64_t{0}, mid, tot, menv);
        const auto [ncls, m2, t2] = xae_mac_exp_case(al_tail(args), mmap, lex, m1, t1, menv, nullptr);
        return std::make_tuple(al_cons(hd, al_cons(nk, ncls)), m2, t2);
      } else if (al_equal(hn, "match") && al_is_pair(args)) {
        const auto [ns, m1, t1] = xae_mac_exp_expr(al_head(args), mmap, lex, int64_t{0}, mid, tot, menv);
        const auto [ncls, m2, t2] = xae_mac_exp_match(al_tail(args), nullptr, mmap, lex, m1, t1, menv, nullptr);
        return std::make_tuple(al_cons(hd, al_cons(ns, ncls)), m2, t2);
      } else if (al_equal(hn, "recv-match")) {
        const auto [ncls, m1, t1] = xae_mac_exp_match(args, true, mmap, lex, mid, tot, menv, nullptr);
        return std::make_tuple(al_cons(hd, ncls), m1, t1);
      } else if ((al_equal(hn, "if-some") || al_equal(hn, "when-some")) && al_is_pair(args)) {
        return xae_t18_mac_exp_some(hd, hn, args, mmap, lex, mid, tot, menv);
      } else if ((al_equal(hn, "if-match") || al_equal(hn, "when-match")) &&
        al_is_pair(args) &&
        al_is_pair(al_tail(args)) &&
        al_is_pair(al_tail(al_tail(args)))) {
        return xae_t18_mac_exp_ifmatch(hd, hn, args, mmap, lex, mid, tot, menv);
      } else if (al_equal(hn, "->>") && al_is_pair(args)) {
        const auto [nf, m1, t1] = xae_mac_exp_expr(al_head(args), mmap, lex, int64_t{0}, mid, tot, menv);
        const auto [nsts, m2, t2] = xae_mac_exp_tsteps(al_tail(args), mmap, lex, m1, t1, menv, nullptr);
        return std::make_tuple(al_cons(hd, al_cons(nf, nsts)), m2, t2);
      } else if (al_has(mmap, hn) && (!(al_has(lex, hn)))) {
        if (step >= int64_t{256}) {
          return xae_raise(al_cat("Macro expansion depth limit exceeded in ", hn));
        } else if (al_head(tot) >= int64_t{200000}) {
          return xae_raise("Macro expansion count limit exceeded");
        } else {
          const auto [ex, gm2] = xae_mac_apply(al_get(mmap, hn), args, mid, menv, al_tail(tot));
          return xae_mac_exp_expr(
            xae_mres_out(ex, al_get(mmap, hn), lex),
            mmap,
            lex,
            al_fx_add(step, int64_t{1}),
            (mid + int64_t{1}),
            al_cons(al_fx_add(al_head(tot), int64_t{1}), gm2),
            menv
          );
        }
      } else {
        const auto [na, m1, t1] = xae_mac_exp_list(args, mmap, lex, mid, tot, menv, nullptr);
        return std::make_tuple(al_cons(hd, na), m1, t1);
      }
    }
  }
}

/// Repeatedly expands a top-level macro call until its head is no longer a macro, enforcing depth/count limits; each
/// output of a macro of the module the call sits in resolves against `lex` (xae-mres-out).
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xae_mac_exp_top_mac(auto f, auto mmap, auto step, auto mid, auto tot, auto menv, auto lex) {
  if (al_is_pair(f) &&
    al_is_sym(al_head(f)) &&
    al_has(mmap, al_string_downcase(al_str(al_head(f))))) {
    const auto hn = al_string_downcase(al_str(al_head(f)));
    if (!al_truthy(xae_proper_list_p(f))) {
      return xae_raise(al_cat("Malformed macro call in ", hn));
    } else if (step >= int64_t{256}) {
      return xae_raise(al_cat("Macro expansion depth limit exceeded in ", hn));
    } else if (al_head(tot) >= int64_t{200000}) {
      return xae_raise("Macro expansion count limit exceeded");
    } else {
      const auto [ex, gm2] = xae_mac_apply(al_get(mmap, hn), al_tail(f), mid, menv, al_tail(tot));
      return xae_mac_exp_top_mac(
        xae_mres_out(ex, al_get(mmap, hn), lex),
        mmap,
        al_fx_add(step, int64_t{1}),
        (mid + int64_t{1}),
        al_cons(al_fx_add(al_head(tot), int64_t{1}), gm2),
        menv,
        lex
      );
    }
  } else {
    return std::make_tuple(f, mid, tot);
  }
}

/// Macro-expands inline refinement predicates on typed (name type pred) parameters.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xae_mac_exp_params(auto ps, auto mmap, auto lex, auto mid, auto tot, auto menv, auto acc) {
  if (!al_is_pair(ps)) {
    return std::make_tuple(al_reverse(acc), mid, tot);
  } else {
    const auto p = al_head(ps);
    if (al_is_pair(p) && (xae_proper_list_len_loop(p, int64_t{0}) == int64_t{3})) {
      const auto [np, m1, t1] = xae_mac_exp_expr(al_nth(int64_t{2}, p), mmap, lex, int64_t{0}, mid, tot, menv);
      return xae_mac_exp_params(
        al_tail(ps),
        mmap,
        lex,
        m1,
        t1,
        menv,
        al_cons(al_list(al_head(p), al_head(al_tail(p)), np), acc)
      );
    } else {
      return xae_mac_exp_params(al_tail(ps), mmap, lex, mid, tot, menv, al_cons(p, acc));
    }
  }
}

/// Re-wraps macro-expanded forms emitted inside a module body with __xa_mod_top ownership tags.
[[nodiscard]] AlVal xae_mac_wrap_mtop_onto(auto own, auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xae_mac_wrap_mtop_onto(
      own,
      al_tail(xs),
      al_cons(al_list(al_sym("__xa_mod_top"), own, al_head(xs)), acc)
    );
  }
}

/// Checks whether a 2-element return-type form (t0 p0) carries a refinement predicate eligible for macro expansion rather than a compound type constructor.
[[nodiscard]] bool xae_mac_ret_refinement_p(auto rawret) {
  if (al_is_pair(rawret) &&
    (xae_proper_list_len_loop(rawret, int64_t{0}) == int64_t{2}) &&
    al_is_pair(al_head(al_tail(rawret)))) {
    const auto t0 = al_head(rawret);
    const auto p0 = al_head(al_tail(rawret));
    if (al_is_sym(t0) && (!al_is_null(t0))) {
      const auto ts = al_string_downcase(al_str(t0));
      if (al_equal(ts, "values") ||
        al_equal(ts, "fn") ||
        al_equal(ts, "function") ||
        al_equal(ts, "struct") ||
        al_equal(ts, "?") ||
        al_equal(ts, "tuple")) {
        return false;
      } else if (al_equal(ts, "list") ||
        al_equal(ts, "vec") ||
        al_equal(ts, "pvec") ||
        al_equal(ts, "!vec") ||
        al_equal(ts, "map") ||
        al_equal(ts, "!map") ||
        al_equal(ts, "pair") ||
        al_equal(ts, "future")) {
        return (al_truthy(xae_ret_mentions_result_p(p0)) || al_truthy(xae_ret_pred_head_p(p0)));
      } else {
        return true;
      }
    } else {
      return true;
    }
  } else {
    return false;
  }
}

/// Expands user macros inside every `def` member of an impl block (its parameters, return refinement and body),
/// leaving any other member for the impl validation to reject, as the compiler expands an impl method once Pass A
/// has lowered it to an ordinary definition.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xae_mac_exp_impl_members(auto ms, auto mmap, auto mid, auto tot, auto menv, auto acc, auto own, auto cmap) {
  if (!al_is_pair(ms)) {
    return std::make_tuple(al_reverse(acc), mid, tot);
  } else {
    const auto m = al_head(ms);
    if (al_is_pair(m) && al_truthy(xae_impl_def_head_p(al_head(m)))) {
      const auto [out, m1, t1] = xae_mac_exp_top_loop(al_list(m), mmap, mid, tot, menv, nullptr, own, cmap);
      return xae_mac_exp_impl_members(
        al_tail(ms),
        mmap,
        m1,
        t1,
        menv,
        xae_rev_append(out, acc),
        own,
        cmap
      );
    } else {
      return xae_mac_exp_impl_members(al_tail(ms), mmap, mid, tot, menv, al_cons(m, acc), own, cmap);
    }
  }
}

/// Expands top-level forms (splicing progn outputs, rejecting emitted modules and imports, and expanding defs/laws).
/// `own` names the module whose `__xa_mod_top` form is being expanded (nil elsewhere) and `cmap` is the wave's
/// resolution candidate map (xae-mres-cands): together they seed the module context of each definition and expression.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xae_mac_exp_top_loop(auto todo, auto mmap, auto mid, auto tot, auto menv, auto acc, auto own, auto cmap) {
  if (al_is_null(todo)) {
    return std::make_tuple(al_reverse(acc), mid, tot);
  } else {
    const auto f = al_head(todo);
    const auto rem = al_tail(todo);
    if (al_is_pair(f) && al_is_sym(al_head(f))) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if (al_equal(hn, "module")) {
        return xae_raise("Macro expansion cannot emit (module ...) declarations");
      } else if (al_equal(hn, "import")) {
        return xae_raise("Macro expansion cannot emit (import ...) declarations");
      } else if (al_equal(hn, "defmacro")) {
        if (al_is_pair(al_tail(f)) &&
          al_is_sym(al_head(al_tail(f))) &&
          al_has(mmap, al_string_downcase(al_str(al_head(al_tail(f)))))) {
          return xae_mac_exp_top_loop(rem, mmap, mid, tot, menv, acc, own, cmap);
        } else if (xae_mac_uses_any(std::vector<AlVal>{f}, al_narrow<XaeStrSet>(mmap)) &&
          (xae_proper_list_len_loop(f, int64_t{0}) >= int64_t{4})) {
          const auto mlex = xae_mac_bind_ps(al_nth(int64_t{2}, f), AlMap{});
          const auto [nb, m1, t1] = xae_mac_exp_list(al_tail(al_tail(al_tail(f))), mmap, mlex, mid, tot, menv, nullptr);
          return xae_mac_exp_top_loop(
            rem,
            mmap,
            m1,
            t1,
            menv,
            al_cons(al_cons(al_head(f), al_cons(al_head(al_tail(f)), al_cons(al_nth(int64_t{2}, f), nb))), acc),
            own,
            cmap
          );
        } else {
          return xae_mac_exp_top_loop(rem, mmap, mid, tot, menv, al_cons(f, acc), own, cmap);
        }
      } else if (al_has(mmap, hn)) {
        const auto [ef, m1, t1] = xae_mac_exp_top_mac(f, mmap, int64_t{0}, mid, tot, menv, xae_mres_ctx(own, cmap));
        if (al_is_pair(ef) &&
          al_is_sym(al_head(ef)) &&
          al_equal(al_string_downcase(al_str(al_head(ef))), "progn") &&
          al_truthy(xae_proper_list_p(ef))) {
          return xae_mac_exp_top_loop(
            al_append(xae_mac_flat_progns(al_tail(ef), nullptr), rem),
            mmap,
            m1,
            t1,
            menv,
            acc,
            own,
            cmap
          );
        } else {
          return xae_mac_exp_top_loop(al_cons(ef, rem), mmap, m1, t1, menv, acc, own, cmap);
        }
      } else if (al_equal(hn, "progn") &&
        al_truthy(xae_proper_list_p(f)) &&
        xae_mac_uses_any(std::vector<AlVal>{f}, al_narrow<XaeStrSet>(mmap))) {
        return xae_mac_exp_top_loop(
          al_append(xae_mac_flat_progns(al_tail(f), nullptr), rem),
          mmap,
          mid,
          tot,
          menv,
          acc,
          own,
          cmap
        );
      } else if ((al_equal(hn, "impl") || al_equal(hn, "trait")) &&
        al_truthy(xae_proper_list_p(f)) &&
        al_is_pair(al_tail(f)) &&
        xae_mac_uses_any(std::vector<AlVal>{f}, al_narrow<XaeStrSet>(mmap))) {
        const auto [ms, m1, t1] = xae_mac_exp_impl_members(al_tail(al_tail(f)), mmap, mid, tot, menv, nullptr, own, cmap);
        return xae_mac_exp_top_loop(
          rem,
          mmap,
          m1,
          t1,
          menv,
          al_cons(al_cons(al_head(f), al_cons(al_head(al_tail(f)), ms)), acc),
          own,
          cmap
        );
      } else if (al_equal(hn, "struct") ||
        al_equal(hn, "defstruct") ||
        al_equal(hn, "data") ||
        al_equal(hn, "type") ||
        al_equal(hn, "export") ||
        al_equal(hn, "extern-c") ||
        al_equal(hn, "export-c") ||
        al_equal(hn, "trait") ||
        al_equal(hn, "impl")) {
        return xae_mac_exp_top_loop(rem, mmap, mid, tot, menv, al_cons(f, acc), own, cmap);
      } else if (!(xae_mac_uses_any(std::vector<AlVal>{f}, al_narrow<XaeStrSet>(mmap)))) {
        return xae_mac_exp_top_loop(rem, mmap, mid, tot, menv, al_cons(f, acc), own, cmap);
      } else if (al_equal(hn, "__xa_mod_top") && (xae_proper_list_len_loop(f, int64_t{0}) == int64_t{3})) {
        const auto own2 = al_head(al_tail(f));
        const auto inn = al_nth(int64_t{2}, f);
        const auto [eout, m1, t1] = xae_mac_exp_top_loop(al_list(inn), mmap, mid, tot, menv, nullptr, own2, cmap);
        return xae_mac_exp_top_loop(
          rem,
          mmap,
          m1,
          t1,
          menv,
          xae_mac_wrap_mtop_onto(own2, eout, acc),
          own,
          cmap
        );
      } else if ((al_equal(hn, "law") || al_equal(hn, "bidi-law") || al_equal(hn, "verify-theorem")) &&
        (xae_proper_list_len_loop(f, int64_t{0}) == int64_t{5})) {
        const auto lex = xae_mac_bind_ps(al_nth(int64_t{2}, f), xae_mres_ctx(own, cmap));
        const auto [e1, m1, t1] = xae_mac_exp_expr(al_nth(int64_t{3}, f), mmap, lex, int64_t{0}, mid, tot, menv);
        const auto [e2, m2, t2] = xae_mac_exp_expr(al_nth(int64_t{4}, f), mmap, lex, int64_t{0}, m1, t1, menv);
        return xae_mac_exp_top_loop(
          rem,
          mmap,
          m2,
          t2,
          menv,
          al_cons(al_list(al_head(f), al_head(al_tail(f)), al_nth(int64_t{2}, f), e1, e2), acc),
          own,
          cmap
        );
      } else if ((al_equal(hn, "def") ||
          al_equal(hn, "defun") ||
          al_equal(hn, "def-") ||
          al_equal(hn, "defun-local")) &&
        al_is_pair(al_tail(f)) &&
        al_is_pair(al_tail(al_tail(f))) &&
        al_is_pair(al_tail(al_tail(al_tail(f))))) {
        const auto ps = al_nth(int64_t{2}, f);
        const auto lex = xae_mac_bind_ps(ps, xae_mres_ctx(xae_mres_def_mod(own, al_head(al_tail(f))), cmap));
        const auto after = al_tail(al_tail(al_tail(f)));
        const auto has_ret = (al_is_pair(after) &&
          al_is_sym(al_head(after)) &&
          al_equal(al_string_downcase(al_str(al_head(after))), "->") &&
          al_is_pair(al_tail(after)) &&
          al_is_pair(al_tail(al_tail(after))));
        const auto after1 = al_if(al_truthy(has_ret), [&]() { return al_tail(al_tail(after)); }, [&]() { return after; });
        const auto has_cap = al_and(
          al_is_pair(after1),
          [&]() -> AlVal {
            return al_and(
              al_is_pair(al_tail(after1)),
              [&]() -> AlVal {
                return xae_mac_cap_spec_p(al_head(after1));
              }
            );
          }
        );
        const auto body = al_if(al_truthy(has_cap), [&]() { return al_tail(after1); }, [&]() { return after1; });
        const auto [nps, m0, t0] = xae_mac_exp_params(ps, mmap, lex, mid, tot, menv, nullptr);
        const auto [nret, m1, t1] = [&]() -> std::tuple<AlVal, AlVal, AlVal> {
          if (al_truthy(has_ret) && xae_mac_ret_refinement_p(al_head(al_tail(after)))) {
            const auto [rp, mr, tr] = xae_mac_exp_expr(
              al_head(al_tail(al_head(al_tail(after)))),
              mmap,
              al_put(lex, "result", true),
              int64_t{0},
              m0,
              t0,
              menv
            );
            return std::make_tuple(al_list(al_head(al_head(al_tail(after))), rp), mr, tr);
          } else {
            return std::make_tuple(al_if(al_truthy(has_ret), [&]() { return al_head(al_tail(after)); }, [&]() { return nullptr; }), m0, t0);
          }
        }();
        const auto [nb, m2, t2] = xae_mac_exp_list(body, mmap, lex, m1, t1, menv, nullptr);
        const auto wcap = al_if(al_truthy(has_cap), [&]() { return al_cons(al_head(after1), nb); }, [&]() { return nb; });
        const auto wret = al_if(al_truthy(has_ret), [&]() { return al_cons(al_head(after), al_cons(nret, wcap)); }, [&]() { return wcap; });
        const auto nf = al_cons(al_head(f), al_cons(al_head(al_tail(f)), al_cons(nps, wret)));
        return xae_mac_exp_top_loop(rem, mmap, m2, t2, menv, al_cons(nf, acc), own, cmap);
      } else {
        const auto [ef, m1, t1] = xae_mac_exp_expr(f, mmap, xae_mres_ctx(own, cmap), int64_t{0}, mid, tot, menv);
        return xae_mac_exp_top_loop(rem, mmap, m1, t1, menv, al_cons(ef, acc), own, cmap);
      }
    } else {
      return xae_mac_exp_top_loop(rem, mmap, mid, tot, menv, al_cons(f, acc), own, cmap);
    }
  }
}

/// Checks whether a def/defun carries a capability annotation so impure helpers are excluded from the macro env.
[[nodiscard]] AlVal xae_mac_def_has_cap_p(auto f) {
  const auto after = al_tail(al_tail(al_tail(f)));
  const auto has_ret = (al_is_pair(after) &&
    al_is_sym(al_head(after)) &&
    al_equal(al_string_downcase(al_str(al_head(after))), "->") &&
    al_is_pair(al_tail(after)) &&
    al_is_pair(al_tail(al_tail(after))));
  const auto after1 = al_if(al_truthy(has_ret), [&]() { return al_tail(al_tail(after)); }, [&]() { return after; });
  return al_and(
    al_is_pair(after1),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(al_tail(after1)),
        [&]() -> AlVal {
          return xae_mac_cap_spec_p(al_head(after1));
        }
      );
    }
  );
}

/// Single pass marking helper functions as blocked if they reference any currently blocked macro or helper.
[[nodiscard]] AlVal xae_mac_blocked_pass(auto forms, auto blocked, auto changed) {
  if (al_is_null(forms)) {
    return al_cons(blocked, changed);
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_is_pair(al_tail(f)) &&
      (!al_is_null(xae_def_hdr_name(al_head(al_tail(f)))))) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if ((al_equal(hn, "def") ||
          al_equal(hn, "defun") ||
          al_equal(hn, "def-") ||
          al_equal(hn, "defun-local")) &&
        al_is_pair(al_tail(al_tail(f))) &&
        al_is_pair(al_tail(al_tail(al_tail(f))))) {
        const auto nm = al_string_downcase(al_str(xae_def_hdr_name(al_head(al_tail(f)))));
        const auto hlex = xae_mac_bind_ps(al_nth(int64_t{2}, f), AlMap{});
        if ((!(al_has(blocked, nm))) &&
          al_truthy(xae_mac_uses_code(
            xae_mac_push_lex(al_tail(al_tail(al_tail(f))), hlex, nullptr),
            blocked
          ))) {
          return xae_mac_blocked_pass(al_tail(forms), al_put(blocked, nm, true), true);
        } else {
          return xae_mac_blocked_pass(al_tail(forms), blocked, changed);
        }
      } else {
        return xae_mac_blocked_pass(al_tail(forms), blocked, changed);
      }
    } else {
      return xae_mac_blocked_pass(al_tail(forms), blocked, changed);
    }
  }
}

/// Computes the transitive closure of definitions depending on active macros so wave expansion orders dependencies.
[[nodiscard]] AlVal xae_mac_blocked_closure(auto forms, auto blocked) {
  const auto r = xae_mac_blocked_pass(forms, blocked, nullptr);
  if (al_truthy(al_tail(r))) {
    return xae_mac_blocked_closure(forms, al_head(r));
  } else {
    return al_head(r);
  }
}

/// Evaluates a pure helper or type form into the sandboxed macro env, skipping forms that depend on unexpanded macro types.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_mac_try_eval(auto f, auto menv) {
  const auto res = al_catch_return([&]() -> AlVal {
    const auto [_v, ng] = xae_eval(f, menv);
    return al_cons(xae_ok_sentinel, ng);
  });
  if (al_is_pair(res) && al_eq(al_head(res), xae_ok_sentinel)) {
    return al_tail(res);
  } else {
    return menv;
  }
}

/// Registers unblocked defmacros (consuming `mac:` authcounts and rejecting forged `/` macros) and evaluates pure helpers into the macro env.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xae_mac_prep_wave(auto forms, auto blocked, auto menv, auto mmap, auto privmap, auto hasauth, auto authcounts) {
  if (al_is_null(forms)) {
    return std::make_tuple(menv, mmap, authcounts);
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && al_is_sym(al_head(f))) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if (al_equal(hn, "defmacro")) {
        const auto mname = al_string_downcase(al_str(al_head(al_tail(f))));
        const auto raw_body = al_tail(al_tail(al_tail(f)));
        const auto body0 = al_if(al_is_null(al_tail(raw_body)), [&]() { return al_head(raw_body); }, [&]() { return al_cons(al_sym("progn"), raw_body); });
        const auto mlex = xae_mac_bind_ps(al_nth(int64_t{2}, f), AlMap{});
        if (al_truthy(xae_mac_uses_code(al_list(al_cons(body0, mlex)), blocked))) {
          return xae_mac_prep_wave(al_tail(forms), blocked, menv, mmap, privmap, hasauth, authcounts);
        } else {
          [[maybe_unused]] const auto _nx = xae_mac_chk_no_xam(al_list(f));
          const auto ps = xae_mac_parse_params(al_nth(int64_t{2}, f), AlMap{}, nullptr, mname);
          const auto body1 = xae_mac_rw_gs(body0, nullptr, int64_t{0});
          const auto own0 = xae_mod_priv_of_fn(mname);
          const auto mkey = al_if(((!al_is_null(own0)) && al_truthy(hasauth)), [&]() { return al_cat("mac:", mname); }, [&]() { return ""; });
          const auto has_mkey = ((al_len(mkey) > int64_t{0}) && al_has(authcounts, mkey));
          const auto mcnt = al_if(al_truthy(has_mkey), [&]() { return al_get(authcounts, mkey); }, [&]() { return int64_t{0}; });
          [[maybe_unused]] const auto _redef = al_if((al_truthy(has_mkey) && (mcnt <= int64_t{0})), [&]() { return xae_raise(al_cat("Module error: identifier cannot contain '/': ", al_str(al_head(al_tail(f))))); }, [&]() { return true; });
          const auto mac_own = al_if((al_truthy(has_mkey) && (mcnt > int64_t{0})), [&]() { return own0; }, [&]() { return nullptr; });
          const auto ac2 = al_if(al_is_null(mac_own), [&]() { return authcounts; }, [&]() { return al_put(authcounts, mkey, al_fx_sub(mcnt, int64_t{1})); });
          return xae_mac_prep_wave(
            al_tail(forms),
            blocked,
            menv,
            al_put(mmap, mname, std::vector<AlVal>{
              mname,
              al_head(ps),
              al_tail(ps),
              body1,
              xae_mac_mg_ids(al_list(body0), nullptr),
              privmap,
              mac_own,
            }),
            privmap,
            hasauth,
            ac2
          );
        }
      } else if (al_equal(hn, "def") ||
        al_equal(hn, "defun") ||
        al_equal(hn, "def-") ||
        al_equal(hn, "defun-local")) {
        const auto fnm = al_if(al_is_pair(al_tail(f)), [&]() { return xae_def_hdr_name(al_head(al_tail(f))); }, [&]() { return nullptr; });
        const auto nm = al_if((!al_is_null(fnm)), [&]() { return al_string_downcase(al_str(fnm)); }, [&]() { return ""; });
        if (al_truthy(xae_mac_xam_pfx_p(nm)) ||
          al_truthy(xae_mac_def_has_cap_p(f)) ||
          (al_is_pair(al_tail(al_tail(f))) &&
            al_is_pair(al_tail(al_tail(al_tail(f)))) &&
            al_truthy(xae_mac_uses_code(
              xae_mac_push_lex(
                al_tail(al_tail(al_tail(f))),
                xae_mac_bind_ps(al_nth(int64_t{2}, f), AlMap{}),
                nullptr
              ),
              blocked
            )))) {
          return xae_mac_prep_wave(al_tail(forms), blocked, menv, mmap, privmap, hasauth, authcounts);
        } else {
          return xae_mac_prep_wave(
            al_tail(forms),
            blocked,
            xae_mac_try_eval(f, menv),
            mmap,
            privmap,
            hasauth,
            authcounts
          );
        }
      } else if (al_equal(hn, "struct") ||
        al_equal(hn, "defstruct") ||
        al_equal(hn, "data") ||
        al_equal(hn, "type")) {
        if (al_truthy(xae_mac_uses_code(al_list(al_cons(f, AlMap{})), blocked))) {
          return xae_mac_prep_wave(al_tail(forms), blocked, menv, mmap, privmap, hasauth, authcounts);
        } else {
          return xae_mac_prep_wave(
            al_tail(forms),
            blocked,
            xae_mac_try_eval(f, menv),
            mmap,
            privmap,
            hasauth,
            authcounts
          );
        }
      } else {
        return xae_mac_prep_wave(al_tail(forms), blocked, menv, mmap, privmap, hasauth, authcounts);
      }
    } else {
      return xae_mac_prep_wave(al_tail(forms), blocked, menv, mmap, privmap, hasauth, authcounts);
    }
  }
}

/// Rejects programs that define the same symbol as both a function and a defmacro.
[[nodiscard]] AlVal xae_mac_chk_fn_clash(auto forms, auto mset) {
  if (!al_is_pair(forms)) {
    return true;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_is_pair(al_tail(f)) &&
      (!al_is_null(xae_def_hdr_name(al_head(al_tail(f)))))) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      const auto nm = al_string_downcase(al_str(xae_def_hdr_name(al_head(al_tail(f)))));
      if ((al_equal(hn, "def") ||
          al_equal(hn, "defun") ||
          al_equal(hn, "def-") ||
          al_equal(hn, "defun-local")) &&
        al_has(mset, nm)) {
        return xae_raise(al_cat("Name defined as both a function and a macro: ", nm));
      } else {
        return xae_mac_chk_fn_clash(al_tail(forms), mset);
      }
    } else {
      return xae_mac_chk_fn_clash(al_tail(forms), mset);
    }
  }
}

/// Iterates multi-wave macro expansion (up to 16 meta-passes), consuming `mac:` authcounts per wave, enforcing
/// per-expansion module privacy, and returning `(values final-forms remaining-authcounts)`.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_mac_run_waves_acc(auto forms, auto start_id, auto pass_num, auto seen_macs, auto unqual, auto privmap, auto hasauth, auto authcounts) {
  const auto seen2 = xae_trait_macro_names(forms, seen_macs);
  [[maybe_unused]] const auto _tchk = [&]() -> AlVal {
    if (al_truthy(xae_has_trait_p(forms))) {
      if (al_len(seen2) > int64_t{0}) {
        (void)(xae_trait_chk_macros(forms, seen2));
      } else {
        (void)(true);
      }
      if (al_len(unqual) > int64_t{0}) {
        (void)(xae_trait_chk_unqual_imports(forms, unqual));
      } else {
        (void)(true);
      }
      if (al_len(unqual) > int64_t{0}) {
        return xae_trait_chk_unqual_names(forms, unqual);
      } else {
        return true;
      }
    } else {
      return true;
    }
  }();
  if (!al_truthy(xae_has_defmacro_p(forms))) {
    return std::make_tuple(forms, authcounts);
  } else if (pass_num >= int64_t{16}) {
    return xae_raise("Macro expansion meta-pass limit exceeded (max 16)");
  } else {
    const auto all_mset = xae_mac_collect_set(al_narrow<std::vector<AlVal>>(forms), AlMap{});
    [[maybe_unused]] const auto _clash = xae_mac_chk_fn_clash(forms, all_mset);
    const auto blocked = xae_mac_blocked_closure(forms, all_mset);
    const auto menv0 = xae_make_pure_env();
    const auto menv1 = xae_genv_with_structs(
      menv0,
      xae_prescan_type_decls_soft(forms, xae_genv_structs(menv0))
    );
    const auto [menv, mmap, ac2] = xae_mac_prep_wave(forms, blocked, menv1, AlMap{}, privmap, hasauth, authcounts);
    if (al_len(mmap) == int64_t{0}) {
      return xae_raise("Macro dependency cycle: no defmacro can expand without another active defmacro");
    } else {
      const auto [nforms, nid, _tot] = xae_mac_exp_top_loop(
        forms,
        mmap,
        start_id,
        al_cons(int64_t{0}, xae_mac_mg_collect(std::vector<AlVal>{forms}, AlMap{})),
        menv,
        nullptr,
        nullptr,
        xae_mres_cands(forms)
      );
      return xae_mac_run_waves_acc(
        nforms,
        nid,
        al_fx_add(pass_num, int64_t{1}),
        seen2,
        unqual,
        privmap,
        hasauth,
        ac2
      );
    }
  }
}

/// Rejects a top-level `(export ...)` of a private module symbol (impl helpers and specializations included, through
/// `xae-mod-priv-hit`) with the compiler's `xa-mod-chk-export-priv` diagnostic.
[[nodiscard]] bool xae_mod_chk_export_priv(auto syms, XaeStrMap privmap) {
  if (!al_is_pair(syms)) {
    return true;
  } else if (al_is_sym(al_head(syms)) &&
    (!al_is_null(al_head(syms))) &&
    (!(al_is_null(xae_mod_priv_hit(al_string_downcase(al_str(al_head(syms))), privmap))))) {
    return al_truthy(xae_raise(al_cat("Module error: cannot export private module symbol ", al_str(al_head(syms)))));
  } else {
    return xae_mod_chk_export_priv(al_tail(syms), privmap);
  }
}

/// Normalize f64 literals in code position -> (quote <f64>) before macro expansion
/// (matching the compiler's xa-norm-vec-lits AST view while keeping vecp as vecp).
/// Iteratively scans an AST to check whether any f64 literal is present before running normalization.
[[nodiscard]] AlVal xae_nfl_has_f64(auto stk) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto x = al_head(stk);
    if (al_is_pair(x)) {
      return xae_nfl_has_f64(al_cons(al_head(x), al_cons(al_tail(x), al_tail(stk))));
    } else if (al_is_vec(x)) {
      return xae_nfl_has_f64(xae_push_vec_work(x, al_fx_sub(al_len(x), int64_t{1}), al_tail(stk)));
    } else if (al_is_f64(x)) {
      return true;
    } else {
      return xae_nfl_has_f64(al_tail(stk));
    }
  }
}

/// Pushes vector elements in index order paired with their normalization mode onto the iterative f64-literal stack.
[[nodiscard]] AlVal xae_nfl_push_vec_elems(auto v, auto i, auto mode, auto acc) {
  if (i < int64_t{0}) {
    return acc;
  } else {
    return xae_nfl_push_vec_elems(
      v,
      al_fx_sub(i, int64_t{1}),
      mode,
      al_cons(al_cons(mode, al_at(v, i)), acc)
    );
  }
}

/// Collects pair-chain elements in reverse order for iterative f64-literal AST traversal.
[[nodiscard]] AlVal xae_nfl_rev_kids(auto x, auto acc) {
  if (al_is_pair(x)) {
    return xae_nfl_rev_kids(al_tail(x), al_cons(al_head(x), acc));
  } else {
    return acc;
  }
}

/// Pushes reversed list children onto the f64-literal normalization stack with distinct modes for positions 0, 1, and >=2.
[[nodiscard]] AlVal xae_nfl_pk3(auto rev, auto i, auto ma, auto mb, auto mc, auto stk) {
  if (al_is_null(rev)) {
    return stk;
  } else {
    const auto m = [&]() -> AlVal {
      if (i == int64_t{0}) {
        return ma;
      } else if (i == int64_t{1}) {
        return mb;
      } else {
        return mc;
      }
    }();
    return xae_nfl_pk3(
      al_tail(rev),
      al_fx_sub(i, int64_t{1}),
      ma,
      mb,
      mc,
      al_cons(al_cons(m, al_head(rev)), stk)
    );
  }
}

/// Counts cons cells along the spine of a possibly improper list for iterative f64-literal reconstruction.
[[nodiscard]] AlVal xae_nfl_list_len(auto x, auto n) {
  if (al_is_pair(x)) {
    return xae_nfl_list_len(al_tail(x), al_fx_add(n, int64_t{1}));
  } else {
    return n;
  }
}

/// Returns the terminating tail (nil or dotted cdr) of a pair chain for f64-literal reconstruction.
[[nodiscard]] AlVal xae_nfl_list_tail(auto x) {
  if (al_is_pair(x)) {
    return xae_nfl_list_tail(al_tail(x));
  } else {
    return x;
  }
}

/// Pops n reconstructed child values from a value stack onto a target tail (list or dotted atom).
[[nodiscard]] AlPair xae_nfl_pop_n(int64_t n, std::vector<AlVal> vals, auto acc) {
  if (n == int64_t{0}) {
    return al_cons(acc, vals);
  } else {
    return xae_nfl_pop_n(al_fx_sub(n, int64_t{1}), al_tail(vals), al_cons(al_head(vals), acc));
  }
}

/// True when rebuilt spine `a` has every element and its terminal tail `eq` to `b` (for O(n) copy-on-write).
[[nodiscard]] AlVal xae_nfl_same_p(auto a, auto b) {
  if (al_eq(a, b)) {
    return true;
  } else if (al_is_pair(a) && al_is_pair(b) && al_eq(al_head(a), al_head(b))) {
    return xae_nfl_same_p(al_tail(a), al_tail(b));
  } else {
    return nullptr;
  }
}

/// True when rebuilt element list `xs` matches vector `v` from index `i` elementwise by `eq`.
[[nodiscard]] AlVal xae_nfl_vec_same_p(auto xs, auto v, auto i) {
  if (al_is_null(xs)) {
    return true;
  } else {
    return al_and(
      al_eq(al_head(xs), al_at(v, i)),
      [&]() -> AlVal {
        return xae_nfl_vec_same_p(al_tail(xs), v, al_fx_add(i, int64_t{1}));
      }
    );
  }
}

/// Wraps an f64 literal as (quote x) in code position, leaves it bare in quoted data and quasiquote templates, and rejects it as a case key.
[[nodiscard]] AlVal xae_nfl_f64_atom(auto kind, auto x) {
  if ((kind == int64_t{4}) || (kind >= int64_t{10})) {
    return x;
  } else if (kind == int64_t{6}) {
    return xae_raise("Float literal not allowed as a case key (case keys are symbols, integers and strings; compare floats with f64= in an if)");
  } else {
    return al_list(al_sym("quote"), x);
  }
}

/// Keeps case-key rejection mode and quasiquote nesting mode inside vectors while treating other vector contents as quoted data.
[[nodiscard]] AlVal xae_nfl_vec_mode(auto kind) {
  if (kind == int64_t{6}) {
    return kind;
  } else if (kind >= int64_t{10}) {
    return kind;
  } else {
    return int64_t{4};
  }
}

/// Selects child traversal modes (code, quoted data, quasiquote template, case clause, case key) based on parent mode and head symbol.
[[nodiscard]] AlVal xae_nfl_modes(auto kind, auto hn) {
  if (kind == int64_t{4}) {
    return al_list(int64_t{4}, int64_t{4}, int64_t{4});
  } else if (kind == int64_t{6}) {
    return al_list(int64_t{6}, int64_t{6}, int64_t{6});
  } else if (kind == int64_t{5}) {
    return al_list(int64_t{6}, int64_t{1}, int64_t{1});
  } else if (al_equal(hn, "quote")) {
    return al_list(int64_t{1}, int64_t{4}, int64_t{4});
  } else if (al_equal(hn, "quasiquote")) {
    return al_list(int64_t{1}, int64_t{10}, int64_t{10});
  } else if (al_equal(hn, "case")) {
    return al_list(int64_t{1}, int64_t{1}, int64_t{5});
  } else if (al_equal(hn, "__xa_vec_lit")) {
    return al_list(int64_t{4}, int64_t{4}, int64_t{4});
  } else {
    return al_list(int64_t{1}, int64_t{1}, int64_t{1});
  }
}

/// Schedules child normalization for a pair inside a quasiquote template (kind >= 10), keeping __xa_vec_lit
/// elements at kind, stepping depth on 1-arg unquote/unquote-splicing/quasiquote, and walking ordinary pairs cons-by-cons.
[[nodiscard]] AlVal xae_nfl_visit_qq_pair(auto kind, auto x, auto stk, auto vals) {
  const auto hd = al_head(x);
  const auto tl = al_tail(x);
  const auto hn = al_if(al_is_sym(hd), [&]() { return al_string_downcase(al_str(hd)); }, [&]() { return ""; });
  if (al_equal(hn, "__xa_vec_lit")) {
    const auto n = xae_nfl_list_len(x, int64_t{0});
    const auto dtl = xae_nfl_list_tail(x);
    const auto stk1 = al_if((!al_is_null(dtl)), [&]() { return al_cons(al_cons(kind, dtl), al_cons(al_cons(int64_t{7}, al_cons(n, x)), stk)); }, [&]() { return al_cons(al_cons(int64_t{2}, al_list(n, nullptr, x)), stk); });
    return xae_nfl_loop(
      xae_nfl_pk3(
        xae_nfl_rev_kids(x, nullptr),
        al_fx_sub(n, int64_t{1}),
        kind,
        kind,
        kind,
        stk1
      ),
      vals
    );
  } else if ((al_equal(hn, "unquote") || al_equal(hn, "unquote-splicing")) &&
    al_is_pair(tl) &&
    al_is_null(al_tail(tl))) {
    const auto nk = al_if((kind == int64_t{10}), [&]() { return int64_t{1}; }, [&]() { return al_fx_sub(kind, int64_t{1}); });
    return xae_nfl_loop(
      al_cons(al_cons(int64_t{1}, hd), al_cons(al_cons(nk, al_head(tl)), al_cons(al_cons(int64_t{2}, al_list(int64_t{2}, nullptr, x)), stk))),
      vals
    );
  } else if (al_equal(hn, "quasiquote") && al_is_pair(tl) && al_is_null(al_tail(tl))) {
    return xae_nfl_loop(
      al_cons(al_cons(int64_t{1}, hd), al_cons(al_cons(al_fx_add(kind, int64_t{1}), al_head(tl)), al_cons(al_cons(int64_t{2}, al_list(int64_t{2}, nullptr, x)), stk))),
      vals
    );
  } else {
    return xae_nfl_loop(
      al_cons(al_cons(kind, hd), al_cons(al_cons(kind, tl), al_cons(al_cons(int64_t{8}, x), stk))),
      vals
    );
  }
}

/// Expands a pair node into child work items and a reconstruction frame on the iterative f64-literal normalizer stack.
[[nodiscard]] AlVal xae_nfl_visit_pair(auto kind, auto x, auto stk, auto vals) {
  if (kind >= int64_t{10}) {
    return xae_nfl_visit_qq_pair(kind, x, stk, vals);
  } else {
    const auto n = xae_nfl_list_len(x, int64_t{0});
    const auto tl = xae_nfl_list_tail(x);
    const auto hn = al_if(al_is_sym(al_head(x)), [&]() { return al_string_downcase(al_str(al_head(x))); }, [&]() { return ""; });
    const auto md = xae_nfl_modes(kind, hn);
    const auto stk1 = al_if(((!al_is_null(tl)) && ((kind == int64_t{4}) || ((kind == int64_t{6}) && al_is_f64(tl)))), [&]() { return al_cons(al_cons(al_nth(int64_t{2}, md), tl), al_cons(al_cons(int64_t{7}, al_cons(n, x)), stk)); }, [&]() { return al_cons(al_cons(int64_t{2}, al_list(n, tl, x)), stk); });
    return xae_nfl_loop(
      xae_nfl_pk3(
        xae_nfl_rev_kids(x, nullptr),
        al_fx_sub(n, int64_t{1}),
        al_head(md),
        al_nth(int64_t{1}, md),
        al_nth(int64_t{2}, md),
        stk1
      ),
      vals
    );
  }
}

/// Dispatches a single node (pair, vector, f64, or other atom) during iterative f64-literal normalization.
[[nodiscard]] AlVal xae_nfl_visit(auto kind, auto x, auto stk, auto vals) {
  if (al_is_pair(x)) {
    return xae_nfl_visit_pair(kind, x, stk, vals);
  } else if (al_is_vec(x)) {
    const auto n = al_len(x);
    return xae_nfl_loop(
      xae_nfl_push_vec_elems(
        x,
        al_fx_sub(n, int64_t{1}),
        xae_nfl_vec_mode(kind),
        al_cons(al_cons(int64_t{3}, al_cons(n, x)), stk)
      ),
      vals
    );
  } else if (al_is_f64(x)) {
    return xae_nfl_loop(stk, al_cons(xae_nfl_f64_atom(kind, x), vals));
  } else {
    return xae_nfl_loop(stk, al_cons(x, vals));
  }
}

/// Iterative stack machine normalizing code-position f64 literals to (quote <f64>) and rejecting float case keys,
/// reusing unchanged pairs and vectors by identity (`eq`) so shared datums never split.
[[nodiscard]] AlVal xae_nfl_loop(auto stk, auto vals) {
  if (al_is_null(stk)) {
    return al_head(vals);
  } else {
    const auto fr = al_head(stk);
    const auto kind = al_head(fr);
    const auto x = al_tail(fr);
    if (kind == int64_t{2}) {
      const auto pr = xae_nfl_pop_n(al_head(x), al_narrow<std::vector<AlVal>>(vals), al_nth(int64_t{1}, x));
      return xae_nfl_loop(
        al_tail(stk),
        al_cons(al_if(al_truthy(xae_nfl_same_p(al_head(pr), al_nth(int64_t{2}, x))), [&]() { return al_nth(int64_t{2}, x); }, [&]() { return al_head(pr); }), al_tail(pr))
      );
    } else if (kind == int64_t{3}) {
      const auto pr = xae_nfl_pop_n(al_head(x), al_narrow<std::vector<AlVal>>(vals), nullptr);
      return xae_nfl_loop(
        al_tail(stk),
        al_cons(al_if(al_truthy(xae_nfl_vec_same_p(al_head(pr), al_tail(x), int64_t{0})), [&]() { return al_tail(x); }, [&]() { return al_vec_from_list(al_head(pr)); }), al_tail(pr))
      );
    } else if (kind == int64_t{7}) {
      const auto pr = xae_nfl_pop_n(al_head(x), al_tail(vals), al_head(vals));
      return xae_nfl_loop(
        al_tail(stk),
        al_cons(al_if(al_truthy(xae_nfl_same_p(al_head(pr), al_tail(x))), [&]() { return al_tail(x); }, [&]() { return al_head(pr); }), al_tail(pr))
      );
    } else if (kind == int64_t{8}) {
      const auto a = al_head(al_tail(vals));
      const auto d = al_head(vals);
      return xae_nfl_loop(
        al_tail(stk),
        al_cons(al_if((al_eq(a, al_head(x)) && al_eq(d, al_tail(x))), [&]() { return x; }, [&]() { return al_cons(a, d); }), al_tail(al_tail(vals)))
      );
    } else {
      return xae_nfl_visit(kind, x, al_tail(stk), vals);
    }
  }
}

/// Fast-path entry normalizing code-position f64 literals only when the program actually contains an f64 value.
[[nodiscard]] AlVal xae_norm_f64_lits(auto forms) {
  if (al_truthy(xae_nfl_has_f64(al_list(forms)))) {
    return xae_nfl_loop(al_list(al_cons(int64_t{1}, forms)), nullptr);
  } else {
    return forms;
  }
}

/// macro-time helper copies only serve the macro expansion: drop them from the expanded program
[[nodiscard]] AlVal xae_mh_copy_form_p(auto f) {
  const auto fnm = al_if((al_is_pair(f) && al_is_sym(al_head(f)) && al_is_pair(al_tail(f))), [&]() { return xae_def_hdr_name(al_head(al_tail(f))); }, [&]() { return nullptr; });
  return al_and(
    (!al_is_null(fnm)),
    [&]() -> AlVal {
      return al_and(
        [&]() -> AlVal {
          const auto hn = al_string_downcase(al_str(al_head(f)));
          return (al_equal(hn, "def") ||
            al_equal(hn, "defun") ||
            al_equal(hn, "def-") ||
            al_equal(hn, "defun-local"));
        }(),
        [&]() -> AlVal {
          return (al_string_find(al_string_downcase(al_str(fnm)), "/__xa_mh_", int64_t{0}) >= int64_t{0});
        }
      );
    }
  );
}

/// Strips temporary /__xa_mh_* macro-time helper copies out of the form list after macro expansion completes.
[[nodiscard]] AlVal xae_mh_strip_loop(auto forms, auto acc) {
  if (al_is_null(forms)) {
    return al_reverse(acc);
  } else if (al_truthy(xae_mh_copy_form_p(al_head(forms)))) {
    return xae_mh_strip_loop(al_tail(forms), acc);
  } else {
    return xae_mh_strip_loop(al_tail(forms), al_cons(al_head(forms), acc));
  }
}

