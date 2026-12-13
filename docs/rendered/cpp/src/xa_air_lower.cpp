// [Alien pure view (cpp) | 244 fns, 0 structs | 0 effectful]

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
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
}
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}

/// List of SSA variable names, diagnostic messages, or reserved identifier strings.
using XaAirLStrList = std::vector<std::string>;

/// List of generated or parameter symbol names in AST lowering.
using XaAirLSymList = std::vector<AlSym>;

/// Pair of AIR-H opcode strings for compound accessor expansions (`cadr`/`cddr`/etc.).
using XaAirLStrPair = std::pair<std::string, std::string>;

/// String-to-string lookup map used by lowering environments and kind maps.
using XaAirLStrMap = std::unordered_map<std::string, std::string>;

/// String membership set used by Tarjan SCC and f64 box-elision analyses.
using XaAirLStrSet = std::unordered_map<std::string, bool>;

/// Function-name to effect-bitmask map used by interprocedural effect summarization.
using XaAirLEffMap = std::unordered_map<std::string, int64_t>;

[[nodiscard]] AlVal xa_air_l_st_pguards(auto st);
[[nodiscard]] AlVal xa_air_l_st_with_cold(auto st, auto ncold);
[[nodiscard]] AlVal xa_air_l_dbg_ins(auto st, auto ins);
[[nodiscard]] AlVal xa_air_l_infer_retcnt_loop(auto stk, auto fn_ret_map, auto has_mv, auto max_cnt);
[[nodiscard]] AlVal xa_air_l_std_getor_mark(auto defs, auto sigs0, auto acc);
[[nodiscard]] AlVal xa_air_l_exact_cands(auto defs, auto fn_ret_map, auto acc);
[[nodiscard]] AlVal xa_air_l_exact_fp_loop(auto defs, auto fn_ret_map, auto sigs, auto exact_m, auto iters);
[[nodiscard]] AlVal xa_air_l_emit_one_retguard_nonopt(auto v, auto gk0, auto st);
[[nodiscard]] AlVal xa_air_l_gk_symlit_p(auto gk);
[[nodiscard]] AlVal xa_air_l_emit_symlit_retguard(auto v, auto nm, auto bok0, auto bfail, auto st);
[[nodiscard]] AlVal xa_air_l_gk_rec_p(auto gk);
[[nodiscard]] AlVal xa_air_l_emit_rec_retguard(auto v, auto pname, auto bok0, auto bfail, auto st);
[[nodiscard]] AlVal xa_air_l_gk_or_p(auto gk);
[[nodiscard]] AlVal xa_air_l_gk_expand(auto gk);
[[nodiscard]] AlVal xa_air_l_emit_guard_test_br(auto v, auto gk0, auto bok, auto bfail, auto st);
[[nodiscard]] AlVal xa_air_l_emit_or_members_br(auto v, auto ms, auto bok, auto bfail, auto st);
[[nodiscard]] AlVal xa_air_l_emit_or_retguard(auto v, auto ms, auto st);
[[nodiscard]] AlVal xa_air_l_emit_one_retguard(auto v, auto gk, auto st);
[[nodiscard]] AlVal xa_air_l_emit_pvec_retguard(auto v, auto bok0, auto bfail, auto st);
[[nodiscard]] AlVal xa_air_l_apply_retcnt_upd(auto d, auto fname, auto rc, auto ex, auto rest, auto fn_ret_map, auto exact_m, auto fn_sigs, auto acc);

/// Check whether an integer fits in the signed 61-bit tagged fixnum range ([-2^60, 2^60-1]).
[[nodiscard]] bool xa_air_l_fixnum_fits(auto n) {
  return ((n >= int64_t{-1152921504606846976LL}) && (n <= int64_t{1152921504606846975LL}));
}

/// Test whether a value is a symbol whose print name equals the target string.
[[nodiscard]] bool xa_air_l_sym_eq(auto s, std::string target) {
  return (al_is_sym(s) && al_equal(al_str(s), target));
}

/// Extract the leading symbol name of a list form as a string, or nil for non-symbol heads.
[[nodiscard]] AlVal xa_air_l_head_name(auto expr) {
  if (al_is_pair(expr) && al_is_sym(al_head(expr))) {
    return al_str(al_head(expr));
  } else {
    return nullptr;
  }
}

/// Concatenate verifier error entries into a single `; `-delimited diagnostic string.
[[nodiscard]] std::string xa_air_l_join_errs(auto errs, std::string acc) {
  if (al_is_null(errs)) {
    return acc;
  } else if (al_is_pair(errs)) {
    const auto hd = al_head(errs);
    const auto s = al_if(al_is_str(hd), [&]() { return hd; }, [&]() { return al_str(hd); });
    const auto nxt = al_if(al_equal(acc, ""), [&]() { return s; }, [&]() { return xa_cat3(acc, "; ", s); });
    return xa_air_l_join_errs(al_tail(errs), nxt);
  } else {
    const auto s = al_if(al_is_str(errs), [&]() { return errs; }, [&]() { return al_str(errs); });
    if (al_equal(acc, "")) {
      return s;
    } else {
      return xa_cat3(acc, "; ", s);
    }
  }
}

/// Build an AIR return-type list containing the requested count of `val` entries.
[[nodiscard]] XaAirLStrList xa_air_l_n_vals(int64_t n, XaAirLStrList acc) {
  if (n <= int64_t{0}) {
    return acc;
  } else {
    return xa_air_l_n_vals(al_fx_sub(n, int64_t{1}), al_cons("val", acc));
  }
}

/// Take the first N elements of a list, padding missing tail slots with nil.
[[nodiscard]] std::vector<AlVal> xa_air_l_take_n(std::vector<AlVal> xs, int64_t n, std::vector<AlVal> acc) {
  if (n <= int64_t{0}) {
    return al_reverse(acc);
  } else if (al_list_empty(xs)) {
    return xa_air_l_take_n({}, al_fx_sub(n, int64_t{1}), al_cons(nullptr, acc));
  } else {
    return xa_air_l_take_n(al_tail(xs), al_fx_sub(n, int64_t{1}), al_cons(al_head(xs), acc));
  }
}

/// Wrap SSA variable names into `(var <name>)` AIR instruction operands.
[[nodiscard]] std::vector<AlVal> xa_air_l_map_vars(XaAirLStrList vnames, std::vector<AlVal> acc) {
  if (al_list_empty(vnames)) {
    return al_reverse(acc);
  } else {
    return xa_air_l_map_vars(
      al_tail(vnames),
      al_cons(al_list(al_sym("var"), al_head(vnames)), acc)
    );
  }
}

/// Recognize `!`-prefixed capability or annotation symbols (length > 1, leading `!`).
[[nodiscard]] bool xa_air_l_bang_sym_p(auto x) {
  return (al_is_sym(x) &&
    al_truthy([&]() -> AlVal {
      const auto s = al_str(x);
      return ((al_len(s) > int64_t{1}) && (al_at_c<0>(s) == int64_t{33}));
    }()));
}

/// Check that a syntactic keyword is not shadowed by a lexical binding or user function.
[[nodiscard]] bool xa_air_l_kw_free_p(std::string nm, auto env, auto fn_sigs) {
  return (al_is_null(xa_sb_has_p(nm, env)) && al_is_null(xa_sb_has_p(nm, fn_sigs)));
}

/// State vector: 5-slot hot (vec vid insts-rev blk-hdr fblks cold) + 27-slot cold
/// Hot slots:
///  0: next-vid          1: cur-binsts-rev    2: blk-hdr (nil or (vec bname bparams battrs))
///  3: finished-blks-rev 4: cold (25 slots)
/// Cold slots:
///  0: cur-fn            1: cur-arity         2: cur-ret-count     3: fn-sigs
///  4: data-tbl          5: data-rev          6: next-data-id      7: next-bid
///  8: used-names        9: loop-hdr-p       10: arena-depth      11: catch-stack
///  12: req-caps         13: fn-caps          14: ret-guards       15: (self-target . pguards)
///  16: pure-clo-p       17: is-main-p        18: next-lam-id      19: lifted-fns-rev
///  20: setq-names       21: mut-keys         22: mut-vals         23: next-mut-id
///  24: root-fn          25: fbip-vars        26: dbg (`-g` only: `#(current-src keymap)`, see xa_dwarf_stmt.aln)
[[nodiscard]] AlVal xa_air_l_mk_st(auto fn_sigs, auto data_tbl, auto data_rev, auto next_data_id) {
  return std::vector<AlVal>{
    int64_t{0},
    nullptr,
    nullptr,
    nullptr,
    std::vector<AlVal>{
      nullptr,
      int64_t{0},
      int64_t{1},
      fn_sigs,
      data_tbl,
      data_rev,
      next_data_id,
      int64_t{0},
      AlMap{},
      nullptr,
      int64_t{0},
      nullptr,
      int64_t{0},
      int64_t{0},
      nullptr,
      al_cons("entry", nullptr),
      nullptr,
      nullptr,
      int64_t{0},
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      int64_t{0},
      nullptr,
      nullptr,
      nullptr,
    },
  };
}

/// Read the name of the function currently being lowered from cold state.
[[nodiscard]] AlVal xa_air_l_st_fn(auto st) {
  return al_at_c<0>(al_at_c<4>(st));
}

/// Read the parameter count of the function currently being lowered.
[[nodiscard]] AlVal xa_air_l_st_arity(auto st) {
  return al_at_c<1>(al_at_c<4>(st));
}

/// Read the declared or inferred return arity of the current function (negative means callee-forwarded).
[[nodiscard]] AlVal xa_air_l_st_retcnt(auto st) {
  return al_at_c<2>(al_at_c<4>(st));
}

/// Read the module function signature map (`name -> (arity retcnt caps ret-guards)`).
[[nodiscard]] AlVal xa_air_l_st_fnsigs(auto st) {
  return al_at_c<3>(al_at_c<4>(st));
}

/// Read the deduplication map from interned constant keys to module data labels.
[[nodiscard]] AlVal xa_air_l_st_datatbl(auto st) {
  return al_at_c<4>(al_at_c<4>(st));
}

/// Read the reversed list of interned module data entries emitted so far.
[[nodiscard]] AlVal xa_air_l_st_datarev(auto st) {
  return al_at_c<5>(al_at_c<4>(st));
}

/// Read the next sequential counter for interned module data labels.
[[nodiscard]] AlVal xa_air_l_st_dataid(auto st) {
  return al_at_c<6>(al_at_c<4>(st));
}

/// Read the next SSA value counter used to mint fresh virtual register names.
[[nodiscard]] AlVal xa_air_l_st_vid(auto st) {
  return al_at_c<0>(st);
}

/// Read the next basic-block counter used to mint fresh block labels.
[[nodiscard]] AlVal xa_air_l_st_bid(auto st) {
  return al_at_c<7>(al_at_c<4>(st));
}

/// Read the set of reserved SSA names (such as parameters) that fresh value IDs must avoid.
[[nodiscard]] AlVal xa_air_l_st_used(auto st) {
  return al_at_c<8>(al_at_c<4>(st));
}

/// Read the label of the currently open basic block, or nil when no block is open.
[[nodiscard]] AlVal xa_air_l_st_bname(auto st) {
  const auto h = al_at_c<2>(st);
  if (al_is_null(h)) {
    return nullptr;
  } else {
    return al_at_c<0>(h);
  }
}

/// Read the SSA block-parameter list of the currently open basic block.
[[nodiscard]] AlVal xa_air_l_st_bparams(auto st) {
  const auto h = al_at_c<2>(st);
  if (al_is_null(h)) {
    return nullptr;
  } else {
    return al_at_c<1>(h);
  }
}

/// Read the reversed instruction list accumulated in the currently open basic block.
[[nodiscard]] AlVal xa_air_l_st_binsts(auto st) {
  return al_at_c<1>(st);
}

/// Read the attribute list (e.g. `cold`, `handler`) of the currently open basic block.
[[nodiscard]] AlVal xa_air_l_st_battrs(auto st) {
  const auto h = al_at_c<2>(st);
  if (al_is_null(h)) {
    return nullptr;
  } else {
    return al_at_c<2>(h);
  }
}

/// Read the reversed list of finalized raw basic blocks for the current function.
[[nodiscard]] AlVal xa_air_l_st_fblks(auto st) {
  return al_at_c<3>(st);
}

/// Read whether a self-tail-call back-edge was emitted, requiring a `loop-header` block attribute.
[[nodiscard]] AlVal xa_air_l_st_loophdr(auto st) {
  return al_at_c<9>(al_at_c<4>(st));
}

/// Read the current lexical nesting depth of enclosing `with-arena` regions.
[[nodiscard]] AlVal xa_air_l_st_adepth(auto st) {
  return al_at_c<10>(al_at_c<4>(st));
}

/// Read the stack of lexically enclosing `catch-return` frames for local early-return lowering.
[[nodiscard]] AlVal xa_air_l_st_cstack(auto st) {
  return al_at_c<11>(al_at_c<4>(st));
}

/// Read the bitmask of capabilities dynamically required by instructions lowered in the current function.
[[nodiscard]] AlVal xa_air_l_st_rcaps(auto st) {
  return al_at_c<12>(al_at_c<4>(st));
}

/// Read the declared capability bitmask of the function currently being lowered.
[[nodiscard]] AlVal xa_air_l_st_fncaps(auto st) {
  return al_at_c<13>(al_at_c<4>(st));
}

/// Read the per-slot return type guard kinds enforced before returning from the current function.
[[nodiscard]] AlVal xa_air_l_st_retguards(auto st) {
  return al_at_c<14>(al_at_c<4>(st));
}

/// Read the target block label for self-tail-call jumps (`entry` or `body_0` after parameter guards); slot 15's head is
/// `(label . self1-plan)` while a guard-bypass plan is installed (see `xa-air-l-s1-plan`).
[[nodiscard]] AlVal xa_air_l_st_selftgt(auto st) {
  const auto x = al_head(al_at_c<15>(al_at_c<4>(st)));
  if (al_is_pair(x)) {
    return al_head(x);
  } else {
    return x;
  }
}

/// Read the current function's self-tail guard-bypass plan (`xa-air-l-s1-plan`), or nil.
[[nodiscard]] AlVal xa_air_l_st_self1(auto st) {
  const auto x = al_head(al_at_c<15>(al_at_c<4>(st)));
  if (al_is_pair(x)) {
    return al_tail(x);
  } else {
    return nullptr;
  }
}

/// Install or replace the current function's self-tail guard-bypass plan.
[[nodiscard]] AlVal xa_air_l_st_set_self1(auto st, auto plan) {
  return xa_air_l_st_with_cold(
    st,
    al_vec_set(al_at_c<4>(st), int64_t{15}, al_cons(al_cons(xa_air_l_st_selftgt(st), plan), xa_air_l_st_pguards(st)))
  );
}

/// Read the per-parameter scalar guard kinds re-enforced on self-tail-call back-edges, or nil when none exist.
[[nodiscard]] AlVal xa_air_l_st_pguards(auto st) {
  return al_tail(al_at_c<15>(al_at_c<4>(st)));
}

/// Read whether closures in this module are statically verified pure (omitting `dyn` caps on calls).
[[nodiscard]] AlVal xa_air_l_st_pureclop(auto st) {
  return al_at_c<16>(al_at_c<4>(st));
}

/// Read whether the function currently being lowered is the synthetic top-level entry function.
[[nodiscard]] AlVal xa_air_l_st_ismainp(auto st) {
  return al_at_c<17>(al_at_c<4>(st));
}

/// Read the next sequential counter for naming lifted `lambda` functions.
[[nodiscard]] AlVal xa_air_l_st_lamid(auto st) {
  return al_at_c<18>(al_at_c<4>(st));
}

/// Read the reversed list of lifted `lambda` AIR functions accumulated across the module.
[[nodiscard]] AlVal xa_air_l_st_lifted(auto st) {
  return al_at_c<19>(al_at_c<4>(st));
}

/// Read the set of variable names assigned via `__xa_setq` anywhere in the current function.
[[nodiscard]] AlVal xa_air_l_st_setqnames(auto st) {
  return al_at_c<20>(al_at_c<4>(st));
}

/// Read the ordered list of active mutable-variable keys threaded as implicit SSA block parameters.
[[nodiscard]] AlVal xa_air_l_st_mutkeys(auto st) {
  return al_at_c<21>(al_at_c<4>(st));
}

/// Read the map from active mutable-variable keys to their current SSA value names.
[[nodiscard]] AlVal xa_air_l_st_mutvals(auto st) {
  return al_at_c<22>(al_at_c<4>(st));
}

/// Read the next disambiguating ID counter for unique mutable-variable keys (`name@id`).
[[nodiscard]] AlVal xa_air_l_st_mutid(auto st) {
  return al_at_c<23>(al_at_c<4>(st));
}

/// Read the enclosing top-level function name used to namespace lifted lambda symbols.
[[nodiscard]] AlVal xa_air_l_st_rootfn(auto st) {
  return al_at_c<24>(al_at_c<4>(st));
}

/// Read the current function's FBIP linear-ownership SSA variable maps `(rlin mlin vlin)`, or nil.
[[nodiscard]] AlVal xa_air_l_st_fbip(auto st) {
  return al_at_c<25>(al_at_c<4>(st));
}

/// Rebuild the hot 5-slot lowering state vector with a replacement cold state vector.
[[nodiscard]] AlVal xa_air_l_st_with_cold(auto st, auto ncold) {
  return std::vector<AlVal>{
    al_at_c<0>(st),
    al_at_c<1>(st),
    al_at_c<2>(st),
    al_at_c<3>(st),
    ncold,
  };
}

/// Reset per-function lowering state (blocks, counters, caps, mutables) while preserving module-wide data
/// and lifted lambdas.
[[nodiscard]] AlVal xa_air_l_st_reset_fn(auto st, auto fname, auto arity, auto retcnt, auto used, auto fn_caps, auto ret_guards, auto self_tgt, auto pguards) {
  const auto c = al_at_c<4>(st);
  return std::vector<AlVal>{
    int64_t{0},
    nullptr,
    nullptr,
    nullptr,
    std::vector<AlVal>{
      fname,
      arity,
      retcnt,
      al_at_c<3>(c),
      al_at_c<4>(c),
      al_at_c<5>(c),
      al_at_c<6>(c),
      int64_t{0},
      used,
      nullptr,
      int64_t{0},
      nullptr,
      int64_t{0},
      fn_caps,
      ret_guards,
      al_cons(self_tgt, pguards),
      al_at_c<16>(c),
      al_at_c<17>(c),
      al_at_c<18>(c),
      al_at_c<19>(c),
      al_at_c<20>(c),
      nullptr,
      AlMap{},
      int64_t{0},
      al_at_c<24>(c),
      nullptr,
      nullptr,
    },
  };
}

/// Replace the currently open basic block header and instruction list in the lowering state.
[[nodiscard]] AlVal xa_air_l_st_set_blk(auto st, auto bname, auto bparams, auto binsts, auto battrs) {
  const auto hdr = al_if((al_is_null(bname) && al_is_null(bparams) && al_is_null(battrs)), [&]() { return nullptr; }, [&]() { return std::vector<AlVal>{bname, bparams, battrs}; });
  return std::vector<AlVal>{al_at_c<0>(st), binsts, hdr, al_at_c<3>(st), al_at_c<4>(st)};
}

/// Prepend a closed raw block to the function's finished block list and clear the open block.
[[nodiscard]] AlVal xa_air_l_st_add_fblk(auto st, auto fblk) {
  return std::vector<AlVal>{
    al_at_c<0>(st),
    nullptr,
    nullptr,
    al_cons(fblk, al_at_c<3>(st)),
    al_at_c<4>(st),
  };
}

/// Update both the next SSA value counter and the reserved-names map.
[[nodiscard]] AlVal xa_air_l_st_set_vid(auto st, auto vid, auto used) {
  const auto c = al_at_c<4>(st);
  return std::vector<AlVal>{
    vid,
    al_at_c<1>(st),
    al_at_c<2>(st),
    al_at_c<3>(st),
    std::vector<AlVal>{
      al_at_c<0>(c),
      al_at_c<1>(c),
      al_at_c<2>(c),
      al_at_c<3>(c),
      al_at_c<4>(c),
      al_at_c<5>(c),
      al_at_c<6>(c),
      al_at_c<7>(c),
      used,
      al_at_c<9>(c),
      al_at_c<10>(c),
      al_at_c<11>(c),
      al_at_c<12>(c),
      al_at_c<13>(c),
      al_at_c<14>(c),
      al_at_c<15>(c),
      al_at_c<16>(c),
      al_at_c<17>(c),
      al_at_c<18>(c),
      al_at_c<19>(c),
      al_at_c<20>(c),
      al_at_c<21>(c),
      al_at_c<22>(c),
      al_at_c<23>(c),
      al_at_c<24>(c),
      al_at_c<25>(c),
      al_at_c<26>(c),
    },
  };
}

/// Advance the hot SSA value counter without reallocating the cold state vector.
[[nodiscard]] AlVal xa_air_l_st_set_vid_only(auto st, auto vid) {
  return std::vector<AlVal>{vid, al_at_c<1>(st), al_at_c<2>(st), al_at_c<3>(st), al_at_c<4>(st)};
}

/// Atomically advance the SSA value counter and prepend an emitted instruction to the open block.
[[nodiscard]] AlVal xa_air_l_st_set_vid_inst(auto st, auto vid, auto ins) {
  return std::vector<AlVal>{
    vid,
    al_cons(xa_air_l_dbg_ins(st, ins), al_at_c<1>(st)),
    al_at_c<2>(st),
    al_at_c<3>(st),
    al_at_c<4>(st),
  };
}

/// Prepend an instruction onto the currently open basic block's reversed instruction list.
[[nodiscard]] AlVal xa_air_l_st_push_inst(auto st, auto ins) {
  return std::vector<AlVal>{
    al_at_c<0>(st),
    al_cons(xa_air_l_dbg_ins(st, ins), al_at_c<1>(st)),
    al_at_c<2>(st),
    al_at_c<3>(st),
    al_at_c<4>(st),
  };
}

/// The `-g` debug slot (`#(current-src keymap)`), nil in an ordinary build.
[[nodiscard]] AlVal xa_air_l_st_dbg(auto st) {
  return al_at_c<26>(al_at_c<4>(st));
}

/// Replace the `-g` debug slot.
[[nodiscard]] AlVal xa_air_l_st_set_dbg(auto st, auto d) {
  return xa_air_l_st_with_cold(st, al_vec_set(al_at_c<4>(st), int64_t{26}, d));
}

/// Instruction `ins` stamped with the current `-g` source position (`ins` itself in an ordinary build).
[[nodiscard]] AlVal xa_air_l_dbg_ins(auto st, auto ins) {
  const auto d = al_at_c<26>(al_at_c<4>(st));
  if (al_is_null(d)) {
    return ins;
  } else {
    return xa_dws_l_stamp(ins, d);
  }
}

/// Update the next basic-block ID counter in the cold lowering state.
[[nodiscard]] AlVal xa_air_l_st_set_bid(auto st, auto bid) {
  const auto c = al_at_c<4>(st);
  return xa_air_l_st_with_cold(st, al_vec_set(c, int64_t{7}, bid));
}

/// Update the module interned-data lookup table, reversed entry list, and next data ID counter.
[[nodiscard]] AlVal xa_air_l_st_set_data(auto st, auto data_tbl, auto data_rev, auto data_id) {
  const auto c = al_at_c<4>(st);
  return xa_air_l_st_with_cold(
    st,
    std::vector<AlVal>{
      al_at_c<0>(c),
      al_at_c<1>(c),
      al_at_c<2>(c),
      al_at_c<3>(c),
      data_tbl,
      data_rev,
      data_id,
      al_at_c<7>(c),
      al_at_c<8>(c),
      al_at_c<9>(c),
      al_at_c<10>(c),
      al_at_c<11>(c),
      al_at_c<12>(c),
      al_at_c<13>(c),
      al_at_c<14>(c),
      al_at_c<15>(c),
      al_at_c<16>(c),
      al_at_c<17>(c),
      al_at_c<18>(c),
      al_at_c<19>(c),
      al_at_c<20>(c),
      al_at_c<21>(c),
      al_at_c<22>(c),
      al_at_c<23>(c),
      al_at_c<24>(c),
      al_at_c<25>(c),
      al_at_c<26>(c),
    }
  );
}

/// Mark the current function as having a self-tail-call back-edge so its target block gets `loop-header`.
[[nodiscard]] AlVal xa_air_l_st_set_loophdr(auto st) {
  const auto c = al_at_c<4>(st);
  return xa_air_l_st_with_cold(st, al_vec_set(c, int64_t{9}, true));
}

/// Update the active `with-arena` nesting depth in the lowering state.
[[nodiscard]] AlVal xa_air_l_st_set_adepth(auto st, auto ad) {
  const auto c = al_at_c<4>(st);
  return xa_air_l_st_with_cold(st, al_vec_set(c, int64_t{10}, ad));
}

/// Replace the active lexical `catch-return` handler stack in the lowering state.
[[nodiscard]] AlVal xa_air_l_st_set_cstack(auto st, auto cs) {
  const auto c = al_at_c<4>(st);
  return xa_air_l_st_with_cold(st, al_vec_set(c, int64_t{11}, cs));
}

/// Bitwise-OR a required capability bitmask into the current function's observed capability set.
[[nodiscard]] AlVal xa_air_l_st_add_cap(auto st, auto cap_bit) {
  const auto c = al_at_c<4>(st);
  if ((al_at_c<12>(c) & cap_bit) == cap_bit) {
    return st;
  } else {
    return xa_air_l_st_with_cold(st, al_vec_set(c, int64_t{12}, (al_at_c<12>(c) | cap_bit)));
  }
}

/// Configure per-function lowering options: immutable module-wide pure-closure mode, entry-function flag, `setq` set,
/// and root function name.
[[nodiscard]] AlVal xa_air_l_st_set_opts(auto st, auto pure_clo_p, auto is_main_p, auto setq_names, auto root_fn) {
  const auto c = al_at_c<4>(st);
  return xa_air_l_st_with_cold(
    st,
    std::vector<AlVal>{
      al_at_c<0>(c),
      al_at_c<1>(c),
      al_at_c<2>(c),
      al_at_c<3>(c),
      al_at_c<4>(c),
      al_at_c<5>(c),
      al_at_c<6>(c),
      al_at_c<7>(c),
      al_at_c<8>(c),
      al_at_c<9>(c),
      al_at_c<10>(c),
      al_at_c<11>(c),
      al_at_c<12>(c),
      al_at_c<13>(c),
      al_at_c<14>(c),
      al_at_c<15>(c),
      pure_clo_p,
      is_main_p,
      al_at_c<18>(c),
      al_at_c<19>(c),
      setq_names,
      al_at_c<21>(c),
      al_at_c<22>(c),
      al_at_c<23>(c),
      root_fn,
      al_at_c<25>(c),
      al_at_c<26>(c),
    }
  );
}

/// Set the current function's FBIP linear-ownership SSA variable maps `(rlin mlin vlin)`.
[[nodiscard]] AlVal xa_air_l_st_set_fbip(auto st, auto fbip_vars) {
  const auto c = al_at_c<4>(st);
  return xa_air_l_st_with_cold(st, al_vec_set(c, int64_t{25}, fbip_vars));
}

/// Update the SSA mutable-variable threading state (key order, key-to-SSA map, and key counter).
[[nodiscard]] AlVal xa_air_l_st_set_mut(auto st, auto mut_keys, auto mut_vals, auto mut_id) {
  const auto c = al_at_c<4>(st);
  return xa_air_l_st_with_cold(
    st,
    std::vector<AlVal>{
      al_at_c<0>(c),
      al_at_c<1>(c),
      al_at_c<2>(c),
      al_at_c<3>(c),
      al_at_c<4>(c),
      al_at_c<5>(c),
      al_at_c<6>(c),
      al_at_c<7>(c),
      al_at_c<8>(c),
      al_at_c<9>(c),
      al_at_c<10>(c),
      al_at_c<11>(c),
      al_at_c<12>(c),
      al_at_c<13>(c),
      al_at_c<14>(c),
      al_at_c<15>(c),
      al_at_c<16>(c),
      al_at_c<17>(c),
      al_at_c<18>(c),
      al_at_c<19>(c),
      al_at_c<20>(c),
      mut_keys,
      mut_vals,
      mut_id,
      al_at_c<24>(c),
      al_at_c<25>(c),
      al_at_c<26>(c),
    }
  );
}

/// Update module-wide function signatures, lambda counter, and lifted lambda list.
[[nodiscard]] AlVal xa_air_l_st_set_lam(auto st, auto fn_sigs, auto lam_id, auto lifted_fns) {
  const auto c = al_at_c<4>(st);
  return xa_air_l_st_with_cold(
    st,
    std::vector<AlVal>{
      al_at_c<0>(c),
      al_at_c<1>(c),
      al_at_c<2>(c),
      fn_sigs,
      al_at_c<4>(c),
      al_at_c<5>(c),
      al_at_c<6>(c),
      al_at_c<7>(c),
      al_at_c<8>(c),
      al_at_c<9>(c),
      al_at_c<10>(c),
      al_at_c<11>(c),
      al_at_c<12>(c),
      al_at_c<13>(c),
      al_at_c<14>(c),
      al_at_c<15>(c),
      al_at_c<16>(c),
      al_at_c<17>(c),
      lam_id,
      lifted_fns,
      al_at_c<20>(c),
      al_at_c<21>(c),
      al_at_c<22>(c),
      al_at_c<23>(c),
      al_at_c<24>(c),
      al_at_c<25>(c),
      al_at_c<26>(c),
    }
  );
}

/// Construct a fresh per-function lowering state for a lifted `lambda` while sharing module data and
/// lambda counters.
[[nodiscard]] AlVal xa_air_l_st_mk_lam(auto st, auto lam_name, auto arity, auto retcnt, auto fn_sigs0, auto rguards, auto self_tgt, auto pguards, auto nlam_id, auto sq, auto root0, auto used0) {
  const auto c = al_at_c<4>(st);
  return std::vector<AlVal>{
    int64_t{0},
    nullptr,
    nullptr,
    nullptr,
    std::vector<AlVal>{
      lam_name,
      arity,
      retcnt,
      fn_sigs0,
      al_at_c<4>(c),
      al_at_c<5>(c),
      al_at_c<6>(c),
      int64_t{0},
      used0,
      nullptr,
      int64_t{0},
      nullptr,
      int64_t{0},
      al_at_c<13>(c),
      rguards,
      al_cons(self_tgt, pguards),
      al_at_c<16>(c),
      nullptr,
      nlam_id,
      al_at_c<19>(c),
      sq,
      nullptr,
      AlMap{},
      int64_t{0},
      root0,
      nullptr,
      al_at_c<26>(c),
    },
  };
}

/// Restore the enclosing function's lowering state after compiling a lambda, merging back data,
/// signatures, and lifted lambdas.
[[nodiscard]] AlVal xa_air_l_st_restore_lam(auto st, auto st_end, auto fn_sigs1, auto nlifted) {
  const auto c = al_at_c<4>(st);
  return xa_air_l_st_with_cold(
    st,
    std::vector<AlVal>{
      al_at_c<0>(c),
      al_at_c<1>(c),
      al_at_c<2>(c),
      fn_sigs1,
      xa_air_l_st_datatbl(st_end),
      xa_air_l_st_datarev(st_end),
      xa_air_l_st_dataid(st_end),
      al_at_c<7>(c),
      al_at_c<8>(c),
      al_at_c<9>(c),
      al_at_c<10>(c),
      al_at_c<11>(c),
      al_at_c<12>(c),
      al_at_c<13>(c),
      al_at_c<14>(c),
      al_at_c<15>(c),
      al_at_c<16>(c),
      al_at_c<17>(c),
      xa_air_l_st_lamid(st_end),
      nlifted,
      al_at_c<20>(c),
      al_at_c<21>(c),
      al_at_c<22>(c),
      al_at_c<23>(c),
      al_at_c<24>(c),
      al_at_c<25>(c),
      al_at_c<26>(c),
    }
  );
}

/// Zero-allocation decimal string for SSA indices 64..127 (binary dispatch into static RO-data).
// local
[[nodiscard]] std::string xa_air_l_num_str_hi(int64_t vid) {
  if (vid < int64_t{96}) {
    if (vid < int64_t{80}) {
      if (vid < int64_t{72}) {
        const auto xar_case_k = vid;
        switch (al_int(xar_case_k)) {
          case int64_t{64}:
          {
            return "64";
          }
          case int64_t{65}:
          {
            return "65";
          }
          case int64_t{66}:
          {
            return "66";
          }
          case int64_t{67}:
          {
            return "67";
          }
          case int64_t{68}:
          {
            return "68";
          }
          case int64_t{69}:
          {
            return "69";
          }
          case int64_t{70}:
          {
            return "70";
          }
          default: {
            return "71";
          }
        }
      } else {
        const auto xar_case_k = vid;
        switch (al_int(xar_case_k)) {
          case int64_t{72}:
          {
            return "72";
          }
          case int64_t{73}:
          {
            return "73";
          }
          case int64_t{74}:
          {
            return "74";
          }
          case int64_t{75}:
          {
            return "75";
          }
          case int64_t{76}:
          {
            return "76";
          }
          case int64_t{77}:
          {
            return "77";
          }
          case int64_t{78}:
          {
            return "78";
          }
          default: {
            return "79";
          }
        }
      }
    } else if (vid < int64_t{88}) {
      const auto xar_case_k = vid;
      switch (al_int(xar_case_k)) {
        case int64_t{80}:
        {
          return "80";
        }
        case int64_t{81}:
        {
          return "81";
        }
        case int64_t{82}:
        {
          return "82";
        }
        case int64_t{83}:
        {
          return "83";
        }
        case int64_t{84}:
        {
          return "84";
        }
        case int64_t{85}:
        {
          return "85";
        }
        case int64_t{86}:
        {
          return "86";
        }
        default: {
          return "87";
        }
      }
    } else {
      const auto xar_case_k = vid;
      switch (al_int(xar_case_k)) {
        case int64_t{88}:
        {
          return "88";
        }
        case int64_t{89}:
        {
          return "89";
        }
        case int64_t{90}:
        {
          return "90";
        }
        case int64_t{91}:
        {
          return "91";
        }
        case int64_t{92}:
        {
          return "92";
        }
        case int64_t{93}:
        {
          return "93";
        }
        case int64_t{94}:
        {
          return "94";
        }
        default: {
          return "95";
        }
      }
    }
  } else if (vid < int64_t{112}) {
    if (vid < int64_t{104}) {
      const auto xar_case_k = vid;
      switch (al_int(xar_case_k)) {
        case int64_t{96}:
        {
          return "96";
        }
        case int64_t{97}:
        {
          return "97";
        }
        case int64_t{98}:
        {
          return "98";
        }
        case int64_t{99}:
        {
          return "99";
        }
        case int64_t{100}:
        {
          return "100";
        }
        case int64_t{101}:
        {
          return "101";
        }
        case int64_t{102}:
        {
          return "102";
        }
        default: {
          return "103";
        }
      }
    } else {
      const auto xar_case_k = vid;
      switch (al_int(xar_case_k)) {
        case int64_t{104}:
        {
          return "104";
        }
        case int64_t{105}:
        {
          return "105";
        }
        case int64_t{106}:
        {
          return "106";
        }
        case int64_t{107}:
        {
          return "107";
        }
        case int64_t{108}:
        {
          return "108";
        }
        case int64_t{109}:
        {
          return "109";
        }
        case int64_t{110}:
        {
          return "110";
        }
        default: {
          return "111";
        }
      }
    }
  } else if (vid < int64_t{120}) {
    const auto xar_case_k = vid;
    switch (al_int(xar_case_k)) {
      case int64_t{112}:
      {
        return "112";
      }
      case int64_t{113}:
      {
        return "113";
      }
      case int64_t{114}:
      {
        return "114";
      }
      case int64_t{115}:
      {
        return "115";
      }
      case int64_t{116}:
      {
        return "116";
      }
      case int64_t{117}:
      {
        return "117";
      }
      case int64_t{118}:
      {
        return "118";
      }
      default: {
        return "119";
      }
    }
  } else {
    const auto xar_case_k = vid;
    switch (al_int(xar_case_k)) {
      case int64_t{120}:
      {
        return "120";
      }
      case int64_t{121}:
      {
        return "121";
      }
      case int64_t{122}:
      {
        return "122";
      }
      case int64_t{123}:
      {
        return "123";
      }
      case int64_t{124}:
      {
        return "124";
      }
      case int64_t{125}:
      {
        return "125";
      }
      case int64_t{126}:
      {
        return "126";
      }
      default: {
        return "127";
      }
    }
  }
}

/// Zero-allocation decimal string for small SSA indices 0..127 (binary dispatch into static RO-data), else `number-to-string`.
// local
[[nodiscard]] std::string xa_air_l_num_str(int64_t vid) {
  if ((vid < int64_t{0}) || (vid >= int64_t{128})) {
    return al_str(vid);
  } else if (vid >= int64_t{64}) {
    return xa_air_l_num_str_hi(vid);
  } else if (vid < int64_t{32}) {
    if (vid < int64_t{16}) {
      if (vid < int64_t{8}) {
        const auto xar_case_k = vid;
        switch (al_int(xar_case_k)) {
          case int64_t{0}:
          {
            return "0";
          }
          case int64_t{1}:
          {
            return "1";
          }
          case int64_t{2}:
          {
            return "2";
          }
          case int64_t{3}:
          {
            return "3";
          }
          case int64_t{4}:
          {
            return "4";
          }
          case int64_t{5}:
          {
            return "5";
          }
          case int64_t{6}:
          {
            return "6";
          }
          default: {
            return "7";
          }
        }
      } else {
        const auto xar_case_k = vid;
        switch (al_int(xar_case_k)) {
          case int64_t{8}:
          {
            return "8";
          }
          case int64_t{9}:
          {
            return "9";
          }
          case int64_t{10}:
          {
            return "10";
          }
          case int64_t{11}:
          {
            return "11";
          }
          case int64_t{12}:
          {
            return "12";
          }
          case int64_t{13}:
          {
            return "13";
          }
          case int64_t{14}:
          {
            return "14";
          }
          default: {
            return "15";
          }
        }
      }
    } else if (vid < int64_t{24}) {
      const auto xar_case_k = vid;
      switch (al_int(xar_case_k)) {
        case int64_t{16}:
        {
          return "16";
        }
        case int64_t{17}:
        {
          return "17";
        }
        case int64_t{18}:
        {
          return "18";
        }
        case int64_t{19}:
        {
          return "19";
        }
        case int64_t{20}:
        {
          return "20";
        }
        case int64_t{21}:
        {
          return "21";
        }
        case int64_t{22}:
        {
          return "22";
        }
        default: {
          return "23";
        }
      }
    } else {
      const auto xar_case_k = vid;
      switch (al_int(xar_case_k)) {
        case int64_t{24}:
        {
          return "24";
        }
        case int64_t{25}:
        {
          return "25";
        }
        case int64_t{26}:
        {
          return "26";
        }
        case int64_t{27}:
        {
          return "27";
        }
        case int64_t{28}:
        {
          return "28";
        }
        case int64_t{29}:
        {
          return "29";
        }
        case int64_t{30}:
        {
          return "30";
        }
        default: {
          return "31";
        }
      }
    }
  } else if (vid < int64_t{48}) {
    if (vid < int64_t{40}) {
      const auto xar_case_k = vid;
      switch (al_int(xar_case_k)) {
        case int64_t{32}:
        {
          return "32";
        }
        case int64_t{33}:
        {
          return "33";
        }
        case int64_t{34}:
        {
          return "34";
        }
        case int64_t{35}:
        {
          return "35";
        }
        case int64_t{36}:
        {
          return "36";
        }
        case int64_t{37}:
        {
          return "37";
        }
        case int64_t{38}:
        {
          return "38";
        }
        default: {
          return "39";
        }
      }
    } else {
      const auto xar_case_k = vid;
      switch (al_int(xar_case_k)) {
        case int64_t{40}:
        {
          return "40";
        }
        case int64_t{41}:
        {
          return "41";
        }
        case int64_t{42}:
        {
          return "42";
        }
        case int64_t{43}:
        {
          return "43";
        }
        case int64_t{44}:
        {
          return "44";
        }
        case int64_t{45}:
        {
          return "45";
        }
        case int64_t{46}:
        {
          return "46";
        }
        default: {
          return "47";
        }
      }
    }
  } else if (vid < int64_t{56}) {
    const auto xar_case_k = vid;
    switch (al_int(xar_case_k)) {
      case int64_t{48}:
      {
        return "48";
      }
      case int64_t{49}:
      {
        return "49";
      }
      case int64_t{50}:
      {
        return "50";
      }
      case int64_t{51}:
      {
        return "51";
      }
      case int64_t{52}:
      {
        return "52";
      }
      case int64_t{53}:
      {
        return "53";
      }
      case int64_t{54}:
      {
        return "54";
      }
      default: {
        return "55";
      }
    }
  } else {
    const auto xar_case_k = vid;
    switch (al_int(xar_case_k)) {
      case int64_t{56}:
      {
        return "56";
      }
      case int64_t{57}:
      {
        return "57";
      }
      case int64_t{58}:
      {
        return "58";
      }
      case int64_t{59}:
      {
        return "59";
      }
      case int64_t{60}:
      {
        return "60";
      }
      case int64_t{61}:
      {
        return "61";
      }
      case int64_t{62}:
      {
        return "62";
      }
      default: {
        return "63";
      }
    }
  }
}

/// Scan forward from the value counter until finding a prefixed SSA name absent from the reserved set.
[[nodiscard]] AlVal xa_air_l_fresh_val_loop(auto pfx, auto vid, auto used) {
  const auto cand = al_cat(pfx, xa_air_l_num_str(al_narrow<int64_t>(vid)));
  if (al_is_null(used) || al_is_null(al_has(used, cand))) {
    return al_cons(cand, al_fx_add(vid, int64_t{1}));
  } else {
    return xa_air_l_fresh_val_loop(pfx, al_fx_add(vid, int64_t{1}), used);
  }
}

/// Allocate a single fresh SSA variable name and advance the lowering state's value counter.
[[nodiscard]] AlVal xa_air_l_fresh_val(auto pfx, auto st) {
  const auto r = xa_air_l_fresh_val_loop(pfx, xa_air_l_st_vid(st), xa_air_l_st_used(st));
  return al_cons(al_head(r), xa_air_l_st_set_vid_only(st, al_tail(r)));
}

/// Allocate a sequence of fresh SSA variable names for multi-value destinations or block parameters.
[[nodiscard]] AlVal xa_air_l_fresh_vals_loop(auto pfx, auto n, auto st, auto acc) {
  if (n <= int64_t{0}) {
    return al_cons(al_reverse(acc), st);
  } else {
    const auto vr = xa_air_l_fresh_val(pfx, st);
    return xa_air_l_fresh_vals_loop(
      pfx,
      al_fx_sub(n, int64_t{1}),
      al_tail(vr),
      al_cons(al_head(vr), acc)
    );
  }
}

/// Allocate a fresh basic-block label and advance the lowering state's block counter.
[[nodiscard]] AlVal xa_air_l_fresh_blk(auto pfx, auto st) {
  const auto bid = xa_air_l_st_bid(st);
  const auto nm = al_cat(pfx, al_str(bid));
  const auto st1 = xa_air_l_st_set_bid(st, al_fx_add(bid, int64_t{1}));
  return al_cons(nm, st1);
}

/// Deduplicate a constant payload into module data, returning an existing label on hit or allocating a new entry.
[[nodiscard]] AlVal xa_air_l_intern_data(auto pfx, auto kind, auto key, auto payload, auto st) {
  const auto tbl = xa_air_l_st_datatbl(st);
  const auto lbl0 = al_get(tbl, key);
  if (!al_is_null(lbl0)) {
    return al_cons(lbl0, st);
  } else {
    const auto did = xa_air_l_st_dataid(st);
    const auto lbl = al_cat(pfx, al_str(did));
    const auto ntbl = al_put(tbl, key, lbl);
    const auto ndata = al_cons(al_list(lbl, kind, payload), xa_air_l_st_datarev(st));
    const auto st1 = xa_air_l_st_set_data(st, ntbl, ndata, al_fx_add(did, int64_t{1}));
    return al_cons(lbl, st1);
  }
}

/// Push vector elements `i..n-1` onto the bounded-size traversal stack `stk` tail-recursively.
[[nodiscard]] AlVal xa_air_l_small_vec_push(auto v, auto i, auto n, auto stk) {
  if (i >= n) {
    return stk;
  } else {
    return xa_air_l_small_vec_push(v, al_fx_add(i, int64_t{1}), n, al_cons(al_vec_ref(v, i), stk));
  }
}

/// Tail-recursively check whether an S-expression datum (pairs and vectors) contains at most `rem` nodes.
[[nodiscard]] AlVal xa_air_l_small_sexp_p(auto cur, auto stk, auto rem) {
  if (rem <= int64_t{0}) {
    return nullptr;
  } else if (al_is_pair(cur)) {
    return xa_air_l_small_sexp_p(
      al_head(cur),
      al_cons(al_tail(cur), stk),
      al_fx_sub(rem, int64_t{1})
    );
  } else if (al_is_vec(cur)) {
    const auto n = al_len(cur);
    if (n >= rem) {
      return nullptr;
    } else if (n == int64_t{0}) {
      if (al_is_null(stk)) {
        return true;
      } else {
        return xa_air_l_small_sexp_p(al_head(stk), al_tail(stk), al_fx_sub(rem, int64_t{1}));
      }
    } else {
      return xa_air_l_small_sexp_p(
        al_at_c<0>(cur),
        xa_air_l_small_vec_push(cur, int64_t{1}, n, stk),
        al_fx_sub(rem, int64_t{1})
      );
    }
  } else if (al_is_null(stk)) {
    return true;
  } else {
    return xa_air_l_small_sexp_p(al_head(stk), al_tail(stk), al_fx_sub(rem, int64_t{1}));
  }
}

/// Encode a capability bitmask into AIR `cap` or `caps` instruction attributes (collapsing mask 6 to `fs`).
[[nodiscard]] AlVal xa_air_l_caps_attrs(auto mask) {
  if (mask == int64_t{0}) {
    return nullptr;
  } else if (mask == int64_t{6}) {
    return al_list(al_list("cap", "fs"));
  } else {
    const auto names = xa_air_cap_names(mask);
    if (al_is_pair(names) && al_is_null(al_tail(names))) {
      return al_list(al_list("cap", al_head(names)));
    } else {
      return al_list(al_list("caps", mask));
    }
  }
}

/// Open a new basic block with empty instructions, explicit parameters, and attributes.
[[nodiscard]] AlVal xa_air_l_open_blk(auto bname, auto bparams, auto battrs, auto st) {
  return xa_air_l_st_set_blk(st, bname, bparams, nullptr, battrs);
}

/// Append a constructed AIR instruction to the currently open basic block.
[[nodiscard]] AlVal xa_air_l_emit_inst(auto ins, auto st) {
  return xa_air_l_st_push_inst(st, ins);
}

/// Finalize the open basic block with a terminator, reversing its instructions into program order.
[[nodiscard]] AlVal xa_air_l_close_blk(auto term, auto st) {
  const auto d = xa_air_l_st_dbg(st);
  const auto fblk = al_list(
    xa_air_l_st_bname(st),
    xa_air_l_st_bparams(st),
    al_reverse(xa_air_l_st_binsts(st)),
    al_if(al_is_null(d), [&]() { return term; }, [&]() { return xa_dws_l_stamp_term(term, d); }),
    xa_air_l_st_battrs(st)
  );
  return xa_air_l_st_add_fblk(st, fblk);
}

/// Emit a single-result AIR instruction with a fresh SSA destination and no attributes.
[[nodiscard]] AlVal xa_air_l_emit1(auto pfx, auto ty, auto op, auto args, auto st) {
  const auto vr = xa_air_l_fresh_val_loop(pfx, xa_air_l_st_vid(st), xa_air_l_st_used(st));
  const auto vn = al_head(vr);
  const auto ins = xa_air_mk_inst(al_list(al_list(vn, ty)), op, args, nullptr, nullptr, nullptr);
  return al_cons(vn, xa_air_l_st_set_vid_inst(st, al_tail(vr), ins));
}

/// Emit a single-result AIR instruction with a fresh SSA destination and explicit attributes.
[[nodiscard]] AlVal xa_air_l_emit1_attrs(auto pfx, auto ty, auto op, auto args, auto attrs, auto st) {
  const auto vr = xa_air_l_fresh_val_loop(pfx, xa_air_l_st_vid(st), xa_air_l_st_used(st));
  const auto vn = al_head(vr);
  const auto ins = xa_air_mk_inst(al_list(al_list(vn, ty)), op, args, nullptr, nullptr, attrs);
  return al_cons(vn, xa_air_l_st_set_vid_inst(st, al_tail(vr), ins));
}

/// Like xa-air-l-emit1, attaching `facts` to the single destination (e.g. a callee's enforced return kind).
[[nodiscard]] AlVal xa_air_l_emit1_facts(auto pfx, auto ty, auto op, auto args, auto facts, auto st) {
  const auto vr = xa_air_l_fresh_val_loop(pfx, xa_air_l_st_vid(st), xa_air_l_st_used(st));
  const auto vn = al_head(vr);
  const auto ins = xa_air_mk_inst(al_list(al_list(vn, ty)), op, args, facts, nullptr, nullptr);
  return al_cons(vn, xa_air_l_st_set_vid_inst(st, al_tail(vr), ins));
}

/// Convert SSA variable names into `(name "val")` instruction destination descriptors.
[[nodiscard]] AlVal xa_air_l_mk_dst_specs(auto vns, auto acc) {
  if (al_is_null(vns)) {
    return al_reverse(acc);
  } else {
    return xa_air_l_mk_dst_specs(al_tail(vns), al_cons(al_list(al_head(vns), "val"), acc));
  }
}

/// Emit a multi-value AIR instruction producing multiple fresh `val` SSA destinations.
[[nodiscard]] AlVal xa_air_l_emit_mv(auto pfx, auto n, auto op, auto args, auto attrs, auto st) {
  const auto vr = xa_air_l_fresh_vals_loop(pfx, n, st, nullptr);
  const auto vns = al_head(vr);
  const auto st1 = al_tail(vr);
  const auto dsts = xa_air_l_mk_dst_specs(vns, nullptr);
  const auto ins = xa_air_mk_inst(dsts, op, args, nullptr, nullptr, attrs);
  return al_cons(vns, xa_air_l_emit_inst(ins, st1));
}

/// Emit a zero-result side-effecting AIR instruction (e.g. region enter/exit or store).
[[nodiscard]] AlVal xa_air_l_emit_0(auto op, auto args, auto st) {
  return xa_air_l_emit_inst(xa_air_mk_inst(nullptr, op, args, nullptr, nullptr, nullptr), st);
}

/// Intern a string literal in module data and emit an `h.const` referencing its label with `(kind string)` fact and
/// `(attr slen N)`, its byte length, which constant-table bounds-check folding (xa-air-opt-kb-fn) reads.
[[nodiscard]] AlVal xa_air_l_emit_str_const(auto s, auto st) {
  const auto dr = xa_air_l_intern_data("str_", "string", al_cat("S:", s), s, st);
  const auto vr = xa_air_l_fresh_val_loop(
    "v",
    xa_air_l_st_vid(al_tail(dr)),
    xa_air_l_st_used(al_tail(dr))
  );
  const auto ins = xa_air_mk_inst(
    al_list(al_list(al_head(vr), "val")),
    "h.const",
    al_list(al_list(al_sym("imm-data"), al_head(dr))),
    al_list(al_list("kind", "string")),
    nullptr,
    al_list(al_list("slen", al_len(s)))
  );
  return al_cons(al_head(vr), xa_air_l_st_set_vid_inst(al_tail(dr), al_tail(vr), ins));
}

/// Emit an `h.const` producing the immediate `nil` value.
[[nodiscard]] AlVal xa_air_l_emit_nil(auto st) {
  return xa_air_l_emit1("v", "val", "h.const", al_list(al_list(al_sym("imm-nil"))), st);
}

/// Emit an `h.const` producing the immediate `t` value.
[[nodiscard]] AlVal xa_air_l_emit_t(auto st) {
  return xa_air_l_emit1("v", "val", "h.const", al_list(al_list(al_sym("imm-t"))), st);
}

/// Emit an immediate `h.const` for 61-bit fixnums, or intern wider integers as `bigint` module data.
[[nodiscard]] AlVal xa_air_l_emit_int(auto n, auto st) {
  if (xa_air_l_fixnum_fits(n)) {
    const auto r = xa_air_l_emit1("v", "val", "h.const", al_list(al_list(al_sym("imm-i"), n)), st);
    return al_cons(al_head(r), xa_vlin_sv_put_ci(al_head(r), n, al_tail(r)));
  } else {
    const auto dr = xa_air_l_intern_data("bi_", "bigint", al_cat("B:", al_str(n)), n, st);
    return xa_air_l_emit1_facts(
      "v",
      "val",
      "h.const",
      al_list(al_list(al_sym("imm-data"), al_head(dr))),
      al_list(al_list("kind", "bigint")),
      al_tail(dr)
    );
  }
}

/// Intern an `f64` constant in module data and emit an `h.const` referencing its label. No `(kind f64)` fact is
/// attached: a speculative fixed-offset load inside a branch the optimizer has not yet proven dead would then be
/// bounds-checked against the `f64` header window and rejected by `xa-air-verify-mod`.
[[nodiscard]] AlVal xa_air_l_emit_f64(auto f, auto st) {
  const auto dr = xa_air_l_intern_data("f64_", "f64", al_cat("F:", al_str(f)), f, st);
  return xa_air_l_emit1(
    "v",
    "val",
    "h.const",
    al_list(al_list(al_sym("imm-data"), al_head(dr))),
    al_tail(dr)
  );
}

/// True when element x is a list headed by the reader's `__xa_vec_lit` vector-literal marker.
[[nodiscard]] bool xa_air_l_vec_lit_head_p(auto x) {
  return (al_is_pair(x) && al_is_sym(al_head(x)) && xa_air_l_sym_eq(al_head(x), "__xa_vec_lit"));
}

/// Push every car of list spine x, then a non-nil improper tail (or embedded `__xa_vec_lit` tail), onto the element worklist.
[[nodiscard]] AlVal xa_air_l_ml_spine_push(auto x, auto work) {
  if (xa_air_l_vec_lit_head_p(x)) {
    return al_cons(x, work);
  } else if (al_is_pair(x)) {
    return xa_air_l_ml_spine_push(al_tail(x), al_cons(al_head(x), work));
  } else if (al_is_null(x)) {
    return work;
  } else {
    return al_cons(x, work);
  }
}

/// Push the elements of vector v from index i onto acc (the result is the element list reversed).
[[nodiscard]] AlVal xa_air_l_ml_vec_rev(auto v, int64_t i, auto acc) {
  if (i >= al_len(v)) {
    return acc;
  } else {
    return xa_air_l_ml_vec_rev(v, al_fx_add(i, int64_t{1}), al_cons(al_vec_ref(v, i), acc));
  }
}

/// Scan a worklist of element-position values for a `(__xa_vec_lit ...)` form inside pairs or vectors.
[[nodiscard]] bool xa_air_l_has_vec_lit_loop(auto work) {
  if (al_is_null(work)) {
    return false;
  } else {
    const auto x = al_head(work);
    if (xa_air_l_vec_lit_head_p(x)) {
      return true;
    } else if (al_is_pair(x)) {
      return xa_air_l_has_vec_lit_loop(xa_air_l_ml_spine_push(x, al_tail(work)));
    } else if (al_is_vec(x)) {
      return xa_air_l_has_vec_lit_loop(xa_air_l_ml_vec_rev(x, int64_t{0}, al_tail(work)));
    } else {
      return xa_air_l_has_vec_lit_loop(al_tail(work));
    }
  }
}

/// Turn reversed elements into `(v e)` conversion items in source order ahead of work.
[[nodiscard]] AlVal xa_air_l_ml_push_rev(auto rev, auto work) {
  if (al_is_null(rev)) {
    return work;
  } else {
    return xa_air_l_ml_push_rev(al_tail(rev), al_cons(al_list(al_sym("v"), al_head(rev)), work));
  }
}

/// Pop n converted values from vals onto acc (restoring source order); returns (acc . remaining-vals).
[[nodiscard]] AlVal xa_air_l_ml_pop(int64_t n, auto vals, auto acc) {
  if (n <= int64_t{0}) {
    return al_cons(acc, vals);
  } else {
    return xa_air_l_ml_pop(al_fx_sub(n, int64_t{1}), al_tail(vals), al_cons(al_head(vals), acc));
  }
}

/// Walk list spine x collecting its cars reversed and their count (stopping before embedded proper `__xa_vec_lit` tails); returns (rev-cars n tail).
[[nodiscard]] AlVal xa_air_l_ml_spine(auto x, auto rev, int64_t n) {
  if (al_is_pair(x) &&
    (!((n > int64_t{0}) && xa_air_l_vec_lit_head_p(x) && al_truthy(xa_air_proper_list_p(x))))) {
    return xa_air_l_ml_spine(al_tail(x), al_cons(al_head(x), rev), al_fx_add(n, int64_t{1}));
  } else {
    return al_list(rev, n, x);
  }
}

/// Iterative post-order rebuild: `(v x)` converts an element, `(w n)` pops n values into a vector and
/// `(l n tail?)` pops n cars (after the converted improper tail when tail? is set) into a list.
[[nodiscard]] AlVal xa_air_l_ml_loop(auto work, auto vals) {
  if (al_is_null(work)) {
    return al_head(vals);
  } else {
    const auto it = al_head(work);
    const auto rest = al_tail(work);
    const auto tag = al_head(it);
    if (al_eq(tag, al_sym("v"))) {
      const auto x = al_nth(int64_t{1}, it);
      if (xa_air_l_vec_lit_head_p(x) && al_truthy(xa_air_proper_list_p(x))) {
        return xa_air_l_ml_loop(
          xa_air_l_ml_push_rev(
            al_reverse(al_tail(x)),
            al_cons(al_list(al_sym("w"), xa_list_len(al_tail(x))), rest)
          ),
          vals
        );
      } else if (al_is_pair(x)) {
        const auto sp = xa_air_l_ml_spine(x, nullptr, int64_t{0});
        const auto tl = al_nth(int64_t{2}, sp);
        const auto has_tl = (!al_is_null(tl));
        const auto rev = al_if(al_truthy(has_tl), [&]() { return al_cons(tl, al_head(sp)); }, [&]() { return al_head(sp); });
        return xa_air_l_ml_loop(
          xa_air_l_ml_push_rev(
            rev,
            al_cons(al_list(al_sym("l"), al_nth(int64_t{1}, sp), has_tl), rest)
          ),
          vals
        );
      } else if (al_is_vec(x)) {
        return xa_air_l_ml_loop(
          xa_air_l_ml_push_rev(
            xa_air_l_ml_vec_rev(x, int64_t{0}, nullptr),
            al_cons(al_list(al_sym("w"), al_len(x)), rest)
          ),
          vals
        );
      } else {
        return xa_air_l_ml_loop(rest, al_cons(x, vals));
      }
    } else if (al_eq(tag, al_sym("w"))) {
      const auto pr = xa_air_l_ml_pop(al_nth(int64_t{1}, it), vals, nullptr);
      return xa_air_l_ml_loop(rest, al_cons(xa_air_list_to_vec(al_head(pr)), al_tail(pr)));
    } else {
      const auto has_tl = al_nth(int64_t{2}, it);
      const auto tl = al_if(al_truthy(has_tl), [&]() { return al_head(vals); }, [&]() { return nullptr; });
      const auto vals1 = al_if(al_truthy(has_tl), [&]() { return al_tail(vals); }, [&]() { return vals; });
      const auto pr = xa_air_l_ml_pop(al_nth(int64_t{1}, it), vals1, tl);
      return xa_air_l_ml_loop(rest, al_cons(al_head(pr), al_tail(pr)));
    }
  }
}

/// Materialize every nested `(__xa_vec_lit ...)` form of quoted or vector literal data into a real vector (improper
/// pairs preserved) so module data, `--emit-air` text and alien-air-eval agree with native code; marker-free data is
/// returned unchanged.
[[nodiscard]] AlVal xa_air_l_materialize_vec_lits(auto x) {
  if (xa_air_l_has_vec_lit_loop(al_list(x))) {
    return xa_air_l_ml_loop(al_list(al_list(al_sym("v"), x)), nullptr);
  } else {
    return x;
  }
}

/// Emit a quoted cons-list constant keyed by source datum identity `src` (distinct source literals never alias under
/// `eq`, while copies sharing one source datum share its label). No `(kind pair)` fact is attached: speculative tag-5
/// header reads (`rt_b_at`, `vecp`) inside a branch the optimizer has not yet proven dead would then be bounds-checked
/// against the pair window `[-1..15]` and rejected by `xa-air-verify-mod`.
[[nodiscard]] AlVal xa_air_l_emit_pair_data_src(auto src, auto p0, auto st) {
  const auto p = xa_air_l_materialize_vec_lits(p0);
  const auto dr = xa_air_l_ident_data("pair_", "pair", src, p, st);
  return xa_air_l_emit1(
    "v",
    "val",
    "h.const",
    al_list(al_list(al_sym("imm-data"), al_head(dr))),
    al_tail(dr)
  );
}

/// Emit a constant vector literal keyed by source datum identity `src` (distinct source literals never alias under
/// `eq`, while copies sharing one source datum share its label) with `(kind vec)` fact.
[[nodiscard]] AlVal xa_air_l_emit_vec_data_src(auto src, auto v0, auto st) {
  const auto v = xa_air_l_materialize_vec_lits(v0);
  const auto dr = xa_air_l_ident_data("vec_", "vec", src, v, st);
  const auto r = xa_air_l_emit1_facts(
    "v",
    "val",
    "h.const",
    al_list(al_list(al_sym("imm-data"), al_head(dr))),
    al_list(al_list("kind", "vec")),
    al_tail(dr)
  );
  return al_cons(al_head(r), xa_vlin_sv_put_vs(al_head(r), int64_t{104}, al_len(v), al_tail(r)));
}

/// Emit a constant vector literal keyed by `v0`'s own object identity.
[[nodiscard]] AlVal xa_air_l_emit_vec_data(auto v0, auto st) {
  return xa_air_l_emit_vec_data_src(v0, v0, st);
}

/// Emit an `h.const` producing an immediate symbol value.
[[nodiscard]] AlVal xa_air_l_emit_sym(auto s, auto st) {
  return xa_air_l_emit1("v", "val", "h.const", al_list(al_list(al_sym("imm-sym"), s)), st);
}

/// Materialize a `b1` condition into a boxed Lisp boolean (`t` or `nil`) using a branch diamond and join block.
[[nodiscard]] AlVal xa_air_l_b1_to_val(auto cvar, auto st) {
  const auto brt = xa_air_l_fresh_blk("bt_", st);
  const auto bt = al_head(brt);
  const auto brf = xa_air_l_fresh_blk("bf_", al_tail(brt));
  const auto bf = al_head(brf);
  const auto brj = xa_air_l_fresh_blk("bj_", al_tail(brf));
  const auto bj = al_head(brj);
  const auto vr = xa_air_l_fresh_val("b_", al_tail(brj));
  const auto rnm = al_head(vr);
  const auto st1 = al_tail(vr);
  const auto term = xa_air_mk_term(
    "br",
    al_list(
      al_list(al_sym("var"), cvar),
      al_list(al_sym("blk-ref"), bt, nullptr),
      al_list(al_sym("blk-ref"), bf, nullptr)
    ),
    nullptr,
    nullptr
  );
  const auto st2 = xa_air_l_close_blk(term, st1);
  const auto st3 = xa_air_l_open_blk(bt, nullptr, nullptr, st2);
  const auto rt = xa_air_l_emit_t(st3);
  const auto st4 = xa_air_l_close_blk(
    xa_air_mk_term(
      "jump",
      al_list(al_list(al_sym("blk-ref"), bj, al_list(al_list(al_sym("var"), al_head(rt))))),
      nullptr,
      nullptr
    ),
    al_tail(rt)
  );
  const auto st5 = xa_air_l_open_blk(bf, nullptr, nullptr, st4);
  const auto rf = xa_air_l_emit_nil(st5);
  [[maybe_unused]] const auto _x_th_1 = xa_air_l_close_blk(
    xa_air_mk_term(
      "jump",
      al_list(al_list(al_sym("blk-ref"), bj, al_list(al_list(al_sym("var"), al_head(rf))))),
      nullptr,
      nullptr
    ),
    al_tail(rf)
  );
  [[maybe_unused]] const auto _x_th_2 = xa_air_l_open_blk(bj, al_list(al_list(rnm, "val", nullptr)), nullptr, _x_th_1);
  return al_cons(rnm, _x_th_2);
}

/// Normalize a list of SSA values to a target arity by truncating or padding trailing slots with `nil`.
[[nodiscard]] AlVal xa_air_l_pad_vals_loop(auto vns, auto target_n, auto st, auto acc) {
  if (target_n <= int64_t{0}) {
    return al_cons(al_reverse(acc), st);
  } else if (al_is_pair(vns)) {
    return xa_air_l_pad_vals_loop(
      al_tail(vns),
      al_fx_sub(target_n, int64_t{1}),
      st,
      al_cons(al_head(vns), acc)
    );
  } else {
    const auto nr = xa_air_l_emit_nil(st);
    return xa_air_l_pad_vals_loop(
      nullptr,
      al_fx_sub(target_n, int64_t{1}),
      al_tail(nr),
      al_cons(al_head(nr), acc)
    );
  }
}

/// Map a canonical lowercase type annotation name (e.g. `i64`, `str`, `fn`) to its AIR runtime guard kind.
[[nodiscard]] AlVal xa_air_l_guard_kind_sym(auto s) {
  const auto low = al_string_downcase(s);
  if (al_equal(low, "i64") || al_equal(low, "fixnum") || al_equal(low, "fix")) {
    return "fix";
  } else if (al_equal(low, "int") || al_equal(low, "integer")) {
    return "int";
  } else if (al_equal(low, "num") || al_equal(low, "number")) {
    return "number";
  } else if (al_equal(low, "str") || al_equal(low, "string")) {
    return "string";
  } else if (al_equal(low, "sym") || al_equal(low, "symbol")) {
    return "symbol";
  } else if (al_equal(low, "vec") || al_equal(low, "vector")) {
    return "vec";
  } else if (al_equal(low, "map")) {
    return "map";
  } else if (al_equal(low, "pair")) {
    return "pair";
  } else if (al_equal(low, "list")) {
    return "list";
  } else if (al_equal(low, "f64") || al_equal(low, "float")) {
    return "f64";
  } else if (al_equal(low, "pid")) {
    return "pid";
  } else if (al_equal(low, "slice")) {
    return "slice";
  } else if (al_equal(low, "strbuf")) {
    return "strbuf";
  } else if (al_equal(low, "ext-bytes") || al_equal(low, "mut-bytes")) {
    return low;
  } else if (al_equal(low, "closure") || al_equal(low, "fn") || al_equal(low, "function")) {
    return "closure";
  } else if (al_equal(low, "f64-vec") ||
    al_equal(low, "i64-vec") ||
    al_equal(low, "f32-vec") ||
    al_equal(low, "i32-vec") ||
    al_equal(low, "u8-vec") ||
    al_equal(low, "bigint") ||
    al_equal(low, "future") ||
    al_equal(low, "cell") ||
    al_equal(low, "hnode") ||
    al_equal(low, "raw-f64-struct") ||
    al_equal(low, "raw-i64-struct")) {
    return low;
  } else {
    return nullptr;
  }
}

/// Extract an AIR guard kind from a parameter or return type annotation (stripping leading `!` and
/// handling compound heads).
[[nodiscard]] AlVal xa_air_l_guard_kind(auto typ) {
  if (al_is_sym(typ)) {
    const auto s = al_str(typ);
    if ((al_len(s) > int64_t{1}) && (al_at_c<0>(s) == int64_t{33})) {
      return xa_air_l_guard_kind_sym(al_sub(s, int64_t{1}, al_len(s)));
    } else {
      return xa_air_l_guard_kind_sym(s);
    }
  } else if (al_is_str(typ)) {
    return xa_air_l_guard_kind_sym(typ);
  } else if (al_is_pair(typ) && al_truthy(xa_air_proper_list_p(typ)) && al_is_sym(al_head(typ))) {
    const auto hs = al_string_downcase(al_str(al_head(typ)));
    if (al_equal(hs, "pair")) {
      return "pair";
    } else if (al_equal(hs, "list")) {
      return "list";
    } else if (al_equal(hs, "vec") || al_equal(hs, "vector") || al_equal(hs, "!vec")) {
      return "vec";
    } else if (al_equal(hs, "map") || al_equal(hs, "!map")) {
      return "map";
    } else if (al_equal(hs, "future")) {
      return "future";
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Check whether a parameter name can serve directly as an AIR SSA identifier without alpha-renaming.
[[nodiscard]] AlVal xa_air_l_valid_ssa_nm_p(auto nm) {
  return (al_is_str(nm) &&
    (al_len(nm) > int64_t{0}) &&
    (!(al_equal(nm, "t"))) &&
    (!(al_equal(nm, "nil"))) &&
    (!al_is_null(xa_air_val_ident_str(al_sym(nm)))));
}

/// Synthesize a collision-free `p_<raw>_<idx>` SSA identifier for a parameter whose source name is not
/// valid in AIR.
[[nodiscard]] AlVal xa_air_l_fresh_param_name(auto raw_nm, auto idx, auto seen) {
  const auto cand = xa_cat4("p_", raw_nm, "_", al_str(idx));
  if (al_truthy(xa_air_l_valid_ssa_nm_p(cand)) && al_is_null(xa_sb_has_p(cand, seen))) {
    return al_cons(cand, al_fx_add(idx, int64_t{1}));
  } else {
    return xa_air_l_fresh_param_name(raw_nm, al_fx_add(idx, int64_t{1}), seen);
  }
}

/// Extract an Alien source variable name from a symbol (allowing the empty symbol `||`).
[[nodiscard]] AlVal xa_air_l_var_sym_str(auto x) {
  if (al_is_sym(x)) {
    return al_str(x);
  } else {
    return nullptr;
  }
}

/// Parse a single untyped `x` or typed `(x Type)` parameter form into `(name . guard-kind)`.
[[nodiscard]] AlVal xa_air_l_parse_param(auto p) {
  if (al_is_sym(p)) {
    const auto nm = xa_air_l_var_sym_str(p);
    if (al_is_null(nm)) {
      return xa_air_err("air-lower: invalid parameter name");
    } else {
      return xa_air_ok(al_cons(nm, nullptr));
    }
  } else if (al_is_pair(p) && al_truthy(xa_air_proper_list_p(p)) && (xa_list_len(p) >= int64_t{2})) {
    const auto nm = xa_air_l_var_sym_str(al_head(p));
    if (al_is_null(nm)) {
      return xa_air_err("air-lower: invalid typed parameter name");
    } else {
      return xa_air_ok(al_cons(nm, xa_air_l_guard_kind(al_nth(int64_t{1}, p))));
    }
  } else {
    return xa_air_err("air-lower: malformed parameter");
  }
}

/// Validate parameter forms in order, rejecting malformed entries and duplicate names.
[[nodiscard]] AlVal xa_air_l_parse_params_collect(auto ps, auto seen, auto raws_rev) {
  if (al_is_null(ps)) {
    return xa_air_ok(al_cons(al_reverse(raws_rev), seen));
  } else {
    const auto pr = xa_air_l_parse_param(al_head(ps));
    if (al_truthy(xa_air_err_p(pr))) {
      return pr;
    } else {
      const auto nm = al_head(al_tail(pr));
      const auto gk = al_tail(al_tail(pr));
      if (al_truthy(xa_sb_has_p(nm, seen))) {
        return xa_air_err(al_cat("air-lower: duplicate parameter ", nm));
      } else {
        return xa_air_l_parse_params_collect(
          al_tail(ps),
          xa_sb_put(nm, true, seen),
          al_cons(al_cons(nm, gk), raws_rev)
        );
      }
    }
  }
}

/// Assign valid AIR SSA identifiers to parsed parameters while preserving their guard kinds and raw source names.
[[nodiscard]] AlVal xa_air_l_finalize_params_loop(auto raws, auto seen, auto idx, auto pacc, auto gacc, auto rnacc) {
  if (al_is_null(raws)) {
    return al_list(al_reverse(pacc), al_reverse(gacc), al_reverse(rnacc));
  } else {
    const auto it = al_head(raws);
    const auto raw_nm = al_head(it);
    const auto gk = al_tail(it);
    if (al_truthy(xa_air_l_valid_ssa_nm_p(raw_nm))) {
      return xa_air_l_finalize_params_loop(
        al_tail(raws),
        seen,
        idx,
        al_cons(al_list(raw_nm, "val", nullptr), pacc),
        al_cons(gk, gacc),
        al_cons(raw_nm, rnacc)
      );
    } else {
      const auto fr = xa_air_l_fresh_param_name(raw_nm, idx, seen);
      const auto ssa_nm = al_head(fr);
      return xa_air_l_finalize_params_loop(
        al_tail(raws),
        xa_sb_put(ssa_nm, true, seen),
        al_tail(fr),
        al_cons(al_list(ssa_nm, "val", nullptr), pacc),
        al_cons(gk, gacc),
        al_cons(raw_nm, rnacc)
      );
    }
  }
}

/// Parse a parameter list into `(ssa-params guard-kinds raw-names)` ready for entry block construction.
[[nodiscard]] AlVal xa_air_l_parse_params_full(auto ps) {
  const auto cr = xa_air_l_parse_params_collect(ps, AlMap{}, nullptr);
  if (al_truthy(xa_air_err_p(cr))) {
    return cr;
  } else {
    const auto raws = al_head(al_tail(cr));
    const auto seen = al_tail(al_tail(cr));
    return xa_air_ok(xa_air_l_finalize_params_loop(raws, seen, int64_t{0}, nullptr, nullptr, nullptr));
  }
}

/// Parse a parameter list and return only the `(ssa-params . guard-kinds)` projection.
[[nodiscard]] AlVal xa_air_l_parse_params_loop(auto ps, [[maybe_unused]] auto seen, [[maybe_unused]] auto acc, [[maybe_unused]] auto gacc) {
  const auto fr = xa_air_l_parse_params_full(ps);
  if (al_truthy(xa_air_err_p(fr))) {
    return fr;
  } else {
    return xa_air_ok(al_cons(al_nth(int64_t{0}, al_tail(fr)), al_nth(int64_t{1}, al_tail(fr))));
  }
}

/// Parse a single `!cap` symbol into its capability bitmask, rejecting removed `!pure` and unknown caps.
[[nodiscard]] AlVal xa_air_l_parse_one_cap(auto sym) {
  if (!xa_air_l_bang_sym_p(sym)) {
    return xa_air_err(al_cat("air-lower: invalid capability annotation ", al_str(sym)));
  } else {
    const auto raw = al_str(sym);
    const auto low = al_string_downcase(al_sub(raw, int64_t{1}, al_len(raw)));
    const auto bit = xa_air_cap_bit(low);
    if (al_equal(low, "pure")) {
      return xa_air_err("air-lower: !pure is removed; functions are pure by default");
    } else if (bit == int64_t{0}) {
      return xa_air_err(al_cat("air-lower: unknown capability ", raw));
    } else {
      return xa_air_ok(bit);
    }
  }
}

/// Combine a list of `!cap` capability symbols into a bitwise-OR capability mask.
[[nodiscard]] AlVal xa_air_l_parse_cap_list(auto xs, auto mask) {
  if (al_is_null(xs)) {
    return xa_air_ok(mask);
  } else {
    const auto cr = xa_air_l_parse_one_cap(al_head(xs));
    if (al_truthy(xa_air_err_p(cr))) {
      return cr;
    } else {
      return xa_air_l_parse_cap_list(al_tail(xs), (mask | al_tail(cr)));
    }
  }
}

/// Parse either a single `!cap` annotation or a non-empty list of capability annotations into a bitmask.
[[nodiscard]] AlVal xa_air_l_parse_caps(auto c0) {
  if (al_is_sym(c0)) {
    return xa_air_l_parse_one_cap(c0);
  } else if (al_is_pair(c0) && al_truthy(xa_air_proper_list_p(c0))) {
    if (al_is_null(c0)) {
      return xa_air_err("air-lower: empty capability list");
    } else {
      return xa_air_l_parse_cap_list(c0, int64_t{0});
    }
  } else {
    return xa_air_err("air-lower: malformed capability spec");
  }
}

/// Drop leading `requires`, `ensures`, and `decreases` contract clauses before lowering a function body.
[[nodiscard]] AlVal xa_air_l_strip_contracts(auto body) {
  if (al_is_pair(body) && al_is_pair(al_tail(body))) {
    const auto hn = xa_air_l_head_name(al_head(body));
    if (al_equal(hn, "requires") || al_equal(hn, "ensures") || al_equal(hn, "decreases")) {
      return xa_air_l_strip_contracts(al_tail(body));
    } else {
      return body;
    }
  } else {
    return body;
  }
}

/// Determine the declared return-value count from a return type (`(values ...)` arity or 1).
[[nodiscard]] AlVal xa_air_l_ret_count_from_type(auto rawret) {
  if (al_is_pair(rawret) &&
    al_truthy(xa_air_proper_list_p(rawret)) &&
    xa_air_l_sym_eq(al_head(rawret), "values")) {
    return xa_list_len(al_tail(rawret));
  } else {
    return int64_t{1};
  }
}

/// Map a list of `(values ...)` return types to guard kinds, returning nil when none require runtime checks.
[[nodiscard]] AlVal xa_air_l_ret_guards_list(auto ts, auto has_any, auto acc) {
  if (al_is_null(ts)) {
    if (al_truthy(has_any)) {
      return al_reverse(acc);
    } else {
      return nullptr;
    }
  } else {
    const auto gk = xa_air_l_guard_kind(al_head(ts));
    return xa_air_l_ret_guards_list(
      al_tail(ts),
      al_or(has_any, [&]() -> AlVal { return (!al_is_null(gk)); }),
      al_cons(gk, acc)
    );
  }
}

/// Extract per-slot return guard kinds from a scalar or `(values ...)` return type annotation.
[[nodiscard]] AlVal xa_air_l_ret_guards_from_type(auto rawret) {
  if (al_is_pair(rawret) &&
    al_truthy(xa_air_proper_list_p(rawret)) &&
    xa_air_l_sym_eq(al_head(rawret), "values")) {
    return xa_air_l_ret_guards_list(al_tail(rawret), nullptr, nullptr);
  } else {
    const auto gk = xa_air_l_guard_kind(rawret);
    if (al_is_null(gk)) {
      return nullptr;
    } else {
      return al_list(gk);
    }
  }
}

/// Parse a `let`/`let*` binding (`(x e)`, `((x T) e)`, or `(x !T e)`) into `(name rhs-expr)`.
[[nodiscard]] AlVal xa_air_l_let_bind_name(auto b) {
  if (!al_is_pair(b)) {
    return nullptr;
  } else {
    const auto b1 = al_tail(b);
    if (!al_is_pair(b1)) {
      return nullptr;
    } else {
      const auto b2 = al_tail(b1);
      const auto hd = al_head(b);
      if (al_is_null(b2)) {
        if (al_is_sym(hd)) {
          return al_list(al_str(hd), al_head(b1));
        } else if (al_is_pair(hd) && al_is_sym(al_head(hd)) && al_truthy(xa_air_proper_list_p(al_tail(hd)))) {
          return al_list(al_str(al_head(hd)), al_head(b1));
        } else {
          return nullptr;
        }
      } else if (al_is_pair(b2) &&
        al_is_null(al_tail(b2)) &&
        al_is_sym(hd) &&
        xa_air_l_bang_sym_p(al_head(b1))) {
        return al_list(al_str(hd), al_head(b2));
      } else {
        return nullptr;
      }
    }
  }
}

/// Recognize special forms that are lowered structurally rather than called as ordinary functions or `->>` steps.
[[nodiscard]] AlVal xa_air_l_special_form_p(auto hn) {
  return (al_equal(hn, "quote") ||
    al_equal(hn, "__xa_vec_lit") ||
    al_equal(hn, "__xa_uniq") ||
    al_equal(hn, "__xa_while") ||
    al_equal(hn, "__xa_setq") ||
    al_equal(hn, "__xa_raw_f64_struct") ||
    al_equal(hn, "__xa_raw_f64_ref") ||
    al_equal(hn, "__xa_raw_i64_struct") ||
    al_equal(hn, "__xa_raw_i64_ref") ||
    al_equal(hn, "__xa_plain_vec_p") ||
    al_equal(hn, "__xa_raw_f64_struct_p") ||
    al_equal(hn, "__xa_raw_i64_struct_p") ||
    al_equal(hn, "__xa_lam_ret") ||
    al_equal(hn, "lambda") ||
    al_equal(hn, "->>") ||
    al_equal(hn, "progn") ||
    al_equal(hn, "let") ||
    al_equal(hn, "let*") ||
    al_equal(hn, "if") ||
    al_equal(hn, "cond") ||
    al_equal(hn, "case") ||
    al_equal(hn, "and") ||
    al_equal(hn, "or") ||
    al_equal(hn, "values") ||
    al_equal(hn, "mv-let") ||
    al_equal(hn, "bind") ||
    al_equal(hn, "with-arena") ||
    al_equal(hn, "catch-return") ||
    al_equal(hn, "return-val") ||
    al_equal(hn, "def") ||
    al_equal(hn, "def-") ||
    al_equal(hn, "defun") ||
    al_equal(hn, "defun-local") ||
    al_equal(hn, "export"));
}

/// Push every expression in a list onto the return-count analysis worklist with the same mode and environment.
[[nodiscard]] AlVal xa_air_l_push_all_mode(auto exprs, auto mode, auto env, auto in_catch, auto stk) {
  if (al_is_null(exprs)) {
    return stk;
  } else {
    return xa_air_l_push_all_mode(
      al_tail(exprs),
      mode,
      env,
      in_catch,
      al_cons(al_list(mode, al_head(exprs), env, in_catch), stk)
    );
  }
}

/// Push a sequential body onto the return-count worklist, analyzing only the tail form in `mode` (and
/// non-tail forms when inside `catch-return`).
[[nodiscard]] AlVal xa_air_l_push_seq_mode(auto exprs, auto mode, auto env, auto in_catch, auto stk) {
  if (al_is_null(exprs)) {
    return stk;
  } else if (al_is_null(al_tail(exprs))) {
    return al_cons(al_list(mode, al_head(exprs), env, in_catch), stk);
  } else if (al_truthy(in_catch)) {
    return xa_air_l_push_seq_mode(
      al_tail(exprs),
      mode,
      env,
      in_catch,
      al_cons(al_list(al_sym("scan-ret"), al_head(exprs), env, true), stk)
    );
  } else {
    return xa_air_l_push_seq_mode(al_tail(exprs), mode, env, in_catch, stk);
  }
}

/// Add all names bound by a `let` binding list into a lexical shadowing set.
[[nodiscard]] AlVal xa_air_l_bind_let_names(auto bs, auto env) {
  if (al_is_null(bs)) {
    return env;
  } else {
    const auto bn = xa_air_l_let_bind_name(al_head(bs));
    if (al_is_null(bn)) {
      return xa_air_l_bind_let_names(al_tail(bs), env);
    } else {
      return xa_air_l_bind_let_names(al_tail(bs), xa_sb_put(al_head(bn), true, env));
    }
  }
}

/// Add a list of symbol names (e.g. `mv-let`/`bind` targets) into a lexical shadowing set.
[[nodiscard]] AlVal xa_air_l_bind_sym_names(auto vs, auto env) {
  if (al_is_null(vs)) {
    return env;
  } else {
    const auto nm = xa_air_l_var_sym_str(al_head(vs));
    if (al_is_null(nm)) {
      return xa_air_l_bind_sym_names(al_tail(vs), env);
    } else {
      return xa_air_l_bind_sym_names(al_tail(vs), xa_sb_put(nm, true, env));
    }
  }
}

/// Walk `let`/`let*` bindings for return-count inference, scanning RHS forms inside `catch-return` and
/// updating sequential shadowing.
[[nodiscard]] AlVal xa_air_l_push_let_binds(auto bs, auto seq_p, auto mode_rhs, auto env, auto in_catch, auto stk) {
  if (al_is_null(bs)) {
    return al_cons(env, stk);
  } else {
    const auto bn = xa_air_l_let_bind_name(al_head(bs));
    const auto s1 = al_if((al_truthy(in_catch) && (!al_is_null(bn))), [&]() { return al_cons(al_list(al_sym("scan-ret"), al_nth(int64_t{1}, bn), env, true), stk); }, [&]() { return stk; });
    const auto nenv = al_if((al_truthy(seq_p) && (!al_is_null(bn))), [&]() { return xa_sb_put(al_head(bn), true, env); }, [&]() { return env; });
    return xa_air_l_push_let_binds(al_tail(bs), seq_p, mode_rhs, nenv, in_catch, s1);
  }
}

/// Push `cond` test and body expressions onto the return-count inference worklist.
[[nodiscard]] AlVal xa_air_l_push_cond_clauses(auto cls, auto mode, auto env, auto in_catch, auto stk) {
  if (al_is_null(cls)) {
    return stk;
  } else {
    const auto cl = al_head(cls);
    if (!(al_is_pair(cl) && al_truthy(xa_air_proper_list_p(cl)))) {
      return xa_air_l_push_cond_clauses(al_tail(cls), mode, env, in_catch, stk);
    } else {
      const auto tst = al_head(cl);
      const auto cbdy = al_tail(cl);
      if (al_is_null(cbdy)) {
        return xa_air_l_push_cond_clauses(
          al_tail(cls),
          mode,
          env,
          in_catch,
          al_cons(al_list(mode, tst, env, in_catch), stk)
        );
      } else {
        [[maybe_unused]] const auto _x_th_1 = al_if(al_truthy(in_catch), [&]() { return al_cons(al_list(al_sym("scan-ret"), tst, env, true), stk); }, [&]() { return stk; });
        [[maybe_unused]] const auto _x_th_2 = xa_air_l_push_seq_mode(cbdy, mode, env, in_catch, _x_th_1);
        return xa_air_l_push_cond_clauses(al_tail(cls), mode, env, in_catch, _x_th_2);
      }
    }
  }
}

/// Push `case` clause bodies onto the return-count worklist and track whether any clause has an empty body.
[[nodiscard]] AlVal xa_air_l_push_case_clauses(auto cls, auto mode, auto env, auto in_catch, auto stk, auto has_empty) {
  if (al_is_null(cls)) {
    return al_cons(has_empty, stk);
  } else {
    const auto cl = al_head(cls);
    if (!(al_is_pair(cl) && al_truthy(xa_air_proper_list_p(cl)))) {
      return xa_air_l_push_case_clauses(al_tail(cls), mode, env, in_catch, stk, has_empty);
    } else {
      const auto cbdy = al_tail(cl);
      if (al_is_null(cbdy)) {
        return xa_air_l_push_case_clauses(al_tail(cls), mode, env, in_catch, stk, true);
      } else {
        return xa_air_l_push_case_clauses(
          al_tail(cls),
          mode,
          env,
          in_catch,
          xa_air_l_push_seq_mode(cbdy, mode, env, in_catch, stk),
          has_empty
        );
      }
    }
  }
}

/// Inside `catch-return`, queue non-final `->>` step arguments for `return-val` scanning.
[[nodiscard]] AlVal xa_air_l_push_thread_nonlast(auto steps, auto env, auto stk) {
  if (al_is_null(steps) || al_is_null(al_tail(steps))) {
    return stk;
  } else {
    const auto s = al_head(steps);
    const auto s1 = al_if((al_is_pair(s) && al_truthy(xa_air_proper_list_p(s))), [&]() { return xa_air_l_push_all_mode(al_tail(s), al_sym("scan-ret"), env, true, stk); }, [&]() { return stk; });
    return xa_air_l_push_thread_nonlast(al_tail(steps), env, s1);
  }
}

/// A negative inferred count describes a function whose actual result arity
/// follows its tail callee. Its AIR signature reserves up to eight value lanes.
[[nodiscard]] AlVal xa_air_l_retcnt_capacity(auto rc) {
  if (rc < int64_t{0}) {
    return int64_t{8};
  } else {
    return rc;
  }
}

/// Query either the scalar arities used during the module fixpoint or a read-only signature table view.
/// The latter avoids projecting the whole module before inferring each lambda or return-val expression.
// local
[[nodiscard]] AlVal xa_air_l_retcnt_get(auto name, auto arities) {
  if (al_is_pair(arities)) {
    return al_nth(int64_t{1}, xa_sb_get_val(name, al_head(arities)));
  } else {
    return xa_sb_get_val(name, arities);
  }
}

/// Test membership independently of the result count, preserving catch-return's unknown-callee rules.
// local
[[nodiscard]] AlVal xa_air_l_retcnt_has_p(auto name, auto arities) {
  return xa_sb_has_p(
    name,
    al_if(al_is_pair(arities), [&]() { return al_head(arities); }, [&]() { return arities; })
  );
}

/// Look up the inferred return-value count of a call target, returning -1 for dynamic/higher-order callees.
[[nodiscard]] AlVal xa_air_l_infer_call_retcnt(auto hn, auto env, auto fn_ret_map) {
  const auto alias_p = al_and((!al_is_null(hn)), [&]() -> AlVal { return xa_bi_alias_p(hn); });
  const auto name = al_if(al_truthy(alias_p), [&]() { return xa_bi_name(hn); }, [&]() { return hn; });
  const auto lexical_p = al_and(
    (!al_truthy(alias_p)),
    [&]() -> AlVal {
      return al_and((!al_is_null(name)), [&]() -> AlVal { return xa_sb_has_p(name, env); });
    }
  );
  const auto rc = al_if((al_truthy(alias_p) || al_truthy(lexical_p) || al_is_null(name)), [&]() { return nullptr; }, [&]() { return xa_air_l_retcnt_get(name, fn_ret_map); });
  if (!al_is_null(rc)) {
    return rc;
  } else if ((!al_truthy(lexical_p)) && al_equal(name, "ffi-f64-dot-norm-ptr")) {
    return int64_t{2};
  } else if (al_is_null(name) ||
    al_truthy(lexical_p) ||
    al_equal(name, "funcall") ||
    al_equal(name, "apply")) {
    return int64_t{-1};
  } else {
    return int64_t{1};
  }
}

/// Infer the return-value count of a call with arguments, resolving unshadowed known-fn/builtin `funcall`/`apply` targets.
[[nodiscard]] AlVal xa_air_l_infer_call_retcnt_args(auto hn, auto args, auto env, auto fn_ret_map) {
  const auto alias_p = al_and((!al_is_null(hn)), [&]() -> AlVal { return xa_bi_alias_p(hn); });
  const auto name = al_if(al_truthy(alias_p), [&]() { return xa_bi_name(hn); }, [&]() { return hn; });
  const auto lexical_p = al_and(
    (!al_truthy(alias_p)),
    [&]() -> AlVal {
      return al_and((!al_is_null(name)), [&]() -> AlVal { return xa_sb_has_p(name, env); });
    }
  );
  const auto rc = al_if((al_truthy(alias_p) || al_truthy(lexical_p) || al_is_null(name)), [&]() { return nullptr; }, [&]() { return xa_air_l_retcnt_get(name, fn_ret_map); });
  if (!al_is_null(rc)) {
    return rc;
  } else if ((!al_truthy(lexical_p)) && al_equal(name, "ffi-f64-dot-norm-ptr")) {
    return int64_t{2};
  } else if ((!al_truthy(lexical_p)) && (al_equal(name, "funcall") || al_equal(name, "apply"))) {
    if (al_is_pair(args) &&
      al_is_sym(al_head(args)) &&
      (!al_is_null(al_head(args))) &&
      (!(al_eq(al_head(args), true)))) {
      const auto tnm = al_str(al_head(args));
      const auto t_alias = xa_bi_alias_p(tnm);
      const auto t_base = al_if(al_truthy(t_alias), [&]() { return xa_bi_name(tnm); }, [&]() { return tnm; });
      if (al_equal(t_base, "funcall") || al_equal(t_base, "apply")) {
        return int64_t{-1};
      } else if ((!al_truthy(t_alias)) && al_truthy(xa_sb_has_p(t_base, env))) {
        return int64_t{-1};
      } else if ((!al_truthy(t_alias)) && al_truthy(xa_air_l_retcnt_has_p(t_base, fn_ret_map))) {
        return xa_air_l_retcnt_get(t_base, fn_ret_map);
      } else if (al_equal(t_base, "ffi-f64-dot-norm-ptr")) {
        return int64_t{2};
      } else if (al_truthy(xa_air_l_builtin_sym_p(t_base))) {
        return int64_t{1};
      } else {
        return int64_t{-1};
      }
    } else {
      return int64_t{-1};
    }
  } else if (al_is_null(name) || al_truthy(lexical_p)) {
    return int64_t{-1};
  } else {
    return int64_t{1};
  }
}

/// Threaded pipeline arity handling for the return count worklist, resolving the final step call in tail position.
// local
[[nodiscard]] AlVal xa_air_l_infer_retcnt_thread(auto mode, auto args, auto env, auto in_catch, auto rem, auto fn_ret_map, auto has_mv, auto max_cnt) {
  if (al_is_null(args)) {
    return xa_air_l_infer_retcnt_loop(rem, fn_ret_map, has_mv, max_cnt);
  } else {
    const auto init = al_head(args);
    const auto steps = al_tail(args);
    if (al_is_null(steps)) {
      return xa_air_l_infer_retcnt_loop(
        al_cons(al_list(mode, init, env, in_catch), rem),
        fn_ret_map,
        has_mv,
        max_cnt
      );
    } else {
      const auto s1 = al_if(al_truthy(in_catch), [&]() { return al_cons(al_list(al_sym("scan-ret"), init, env, true), rem); }, [&]() { return rem; });
      const auto s2 = al_if(al_truthy(in_catch), [&]() { return xa_air_l_push_thread_nonlast(steps, env, s1); }, [&]() { return s1; });
      const auto ls = al_head(al_reverse(steps));
      const auto s3 = al_if((al_truthy(in_catch) && al_is_pair(ls) && al_truthy(xa_air_proper_list_p(ls))), [&]() { return xa_air_l_push_all_mode(al_tail(ls), al_sym("scan-ret"), env, true, s2); }, [&]() { return s2; });
      const auto lhn = [&]() -> AlVal {
        if (al_is_sym(ls)) {
          return al_str(ls);
        } else if (al_is_pair(ls) && al_truthy(xa_air_proper_list_p(ls)) && al_is_sym(al_head(ls))) {
          return al_str(al_head(ls));
        } else {
          return nullptr;
        }
      }();
      if (!(al_eq(mode, al_sym("tail")))) {
        return xa_air_l_infer_retcnt_loop(s3, fn_ret_map, has_mv, max_cnt);
      } else {
        const auto rc = xa_air_l_infer_call_retcnt(lhn, env, fn_ret_map);
        if (rc < int64_t{0}) {
          return int64_t{-1};
        } else if (rc == int64_t{1}) {
          return xa_air_l_infer_retcnt_loop(
            s3,
            fn_ret_map,
            has_mv,
            al_if((max_cnt < int64_t{1}), [&]() { return int64_t{1}; }, [&]() { return max_cnt; })
          );
        } else {
          return xa_air_l_infer_retcnt_loop(
            s3,
            fn_ret_map,
            true,
            al_if((rc > max_cnt), [&]() { return rc; }, [&]() { return max_cnt; })
          );
        }
      }
    }
  }
}

/// Default call arity handling for the return count worklist, applying catch and tail rules to the resolved call.
// local
[[nodiscard]] AlVal xa_air_l_infer_retcnt_call(auto mode, auto args, auto env, auto in_catch, auto hn, auto rem, auto fn_ret_map, auto has_mv, auto max_cnt) {
  const auto s1 = al_if(al_truthy(in_catch), [&]() { return xa_air_l_push_all_mode(args, al_sym("scan-ret"), env, true, rem); }, [&]() { return rem; });
  const auto rc = xa_air_l_infer_call_retcnt_args(hn, args, env, fn_ret_map);
  const auto bn = al_if(al_truthy(xa_bi_alias_p(hn)), [&]() { return xa_bi_name(hn); }, [&]() { return hn; });
  if (al_truthy(in_catch) &&
    ((rc < int64_t{0}) ||
      al_truthy(xa_air_l_retcnt_has_p(hn, fn_ret_map)) ||
      al_equal(bn, "funcall") ||
      al_equal(bn, "apply"))) {
    return int64_t{-1};
  } else if (!(al_eq(mode, al_sym("tail")))) {
    return xa_air_l_infer_retcnt_loop(s1, fn_ret_map, has_mv, max_cnt);
  } else if (rc < int64_t{0}) {
    return int64_t{-1};
  } else if (rc == int64_t{1}) {
    return xa_air_l_infer_retcnt_loop(
      s1,
      fn_ret_map,
      has_mv,
      al_if((max_cnt < int64_t{1}), [&]() { return int64_t{1}; }, [&]() { return max_cnt; })
    );
  } else {
    return xa_air_l_infer_retcnt_loop(
      s1,
      fn_ret_map,
      true,
      al_if((rc > max_cnt), [&]() { return rc; }, [&]() { return max_cnt; })
    );
  }
}

/// Worklist-driven analyzer inferring a function body's return arity (1, N, or -1 for callee-forwarded
/// dynamic arity).
[[nodiscard]] AlVal xa_air_l_infer_retcnt_loop(auto stk, auto fn_ret_map, auto has_mv, auto max_cnt) {
  if (al_is_null(stk)) {
    if (al_truthy(has_mv)) {
      return max_cnt;
    } else {
      return int64_t{1};
    }
  } else {
    const auto it = al_head(stk);
    const auto rem = al_tail(stk);
    const auto mode = al_nth(int64_t{0}, it);
    const auto e = al_nth(int64_t{1}, it);
    const auto env = al_nth(int64_t{2}, it);
    const auto in_catch = al_nth(int64_t{3}, it);
    if (!al_is_pair(e)) {
      const auto nc = al_if((al_eq(mode, al_sym("tail")) && (max_cnt < int64_t{1})), [&]() { return int64_t{1}; }, [&]() { return max_cnt; });
      return xa_air_l_infer_retcnt_loop(rem, fn_ret_map, has_mv, nc);
    } else if (!al_truthy(xa_air_proper_list_p(e))) {
      return xa_air_l_infer_retcnt_loop(rem, fn_ret_map, has_mv, max_cnt);
    } else if (!al_is_sym(al_head(e))) {
      if (al_eq(mode, al_sym("tail")) || al_truthy(in_catch)) {
        return int64_t{-1};
      } else {
        return xa_air_l_infer_retcnt_loop(rem, fn_ret_map, has_mv, max_cnt);
      }
    } else {
      const auto hn = al_str(al_head(e));
      const auto args = al_tail(e);
      if (al_equal(hn, "quote") || al_equal(hn, "lambda") || al_equal(hn, "__xa_vec_lit")) {
        const auto nc = al_if((al_eq(mode, al_sym("tail")) && (max_cnt < int64_t{1})), [&]() { return int64_t{1}; }, [&]() { return max_cnt; });
        return xa_air_l_infer_retcnt_loop(rem, fn_ret_map, has_mv, nc);
      } else if (al_equal(hn, "__xa_while") ||
        al_equal(hn, "__xa_raw_f64_struct") ||
        al_equal(hn, "__xa_raw_f64_ref") ||
        al_equal(hn, "__xa_raw_i64_struct") ||
        al_equal(hn, "__xa_raw_i64_ref") ||
        al_equal(hn, "__xa_plain_vec_p") ||
        al_equal(hn, "__xa_raw_f64_struct_p") ||
        al_equal(hn, "__xa_raw_i64_struct_p") ||
        al_equal(hn, "__xa_lam_ret")) {
        const auto s1 = al_if(al_truthy(in_catch), [&]() { return xa_air_l_push_all_mode(args, al_sym("scan-ret"), env, true, rem); }, [&]() { return rem; });
        const auto nc = al_if((al_eq(mode, al_sym("tail")) && (max_cnt < int64_t{1})), [&]() { return int64_t{1}; }, [&]() { return max_cnt; });
        return xa_air_l_infer_retcnt_loop(s1, fn_ret_map, has_mv, nc);
      } else if (al_equal(hn, "__xa_setq")) {
        const auto s1 = al_if((al_truthy(in_catch) && al_is_pair(al_tail(args))), [&]() { return al_cons(al_list(al_sym("scan-ret"), al_nth(int64_t{1}, args), env, true), rem); }, [&]() { return rem; });
        const auto nc = al_if((al_eq(mode, al_sym("tail")) && (max_cnt < int64_t{1})), [&]() { return int64_t{1}; }, [&]() { return max_cnt; });
        return xa_air_l_infer_retcnt_loop(s1, fn_ret_map, has_mv, nc);
      } else if (al_equal(hn, "__xa_uniq")) {
        if (al_is_pair(al_tail(args))) {
          return xa_air_l_infer_retcnt_loop(
            al_cons(al_list(mode, al_nth(int64_t{1}, args), env, in_catch), rem),
            fn_ret_map,
            has_mv,
            max_cnt
          );
        } else {
          return xa_air_l_infer_retcnt_loop(rem, fn_ret_map, has_mv, max_cnt);
        }
      } else if (al_equal(hn, "values")) {
        const auto s1 = al_if(al_truthy(in_catch), [&]() { return xa_air_l_push_all_mode(args, al_sym("scan-ret"), env, true, rem); }, [&]() { return rem; });
        if (al_eq(mode, al_sym("tail"))) {
          const auto nv = xa_list_len(args);
          return xa_air_l_infer_retcnt_loop(
            s1,
            fn_ret_map,
            true,
            al_if((nv > max_cnt), [&]() { return nv; }, [&]() { return max_cnt; })
          );
        } else {
          return xa_air_l_infer_retcnt_loop(s1, fn_ret_map, has_mv, max_cnt);
        }
      } else if (al_equal(hn, "progn") || al_equal(hn, "with-arena")) {
        if (al_is_null(args)) {
          const auto nc = al_if((al_eq(mode, al_sym("tail")) && (max_cnt < int64_t{1})), [&]() { return int64_t{1}; }, [&]() { return max_cnt; });
          return xa_air_l_infer_retcnt_loop(rem, fn_ret_map, has_mv, nc);
        } else {
          return xa_air_l_infer_retcnt_loop(
            xa_air_l_push_seq_mode(args, mode, env, in_catch, rem),
            fn_ret_map,
            has_mv,
            max_cnt
          );
        }
      } else if (al_equal(hn, "catch-return")) {
        if (al_eq(mode, al_sym("scan-ret"))) {
          return xa_air_l_infer_retcnt_loop(rem, fn_ret_map, has_mv, max_cnt);
        } else if (al_is_null(args)) {
          return xa_air_l_infer_retcnt_loop(
            rem,
            fn_ret_map,
            has_mv,
            al_if((max_cnt < int64_t{1}), [&]() { return int64_t{1}; }, [&]() { return max_cnt; })
          );
        } else {
          return xa_air_l_infer_retcnt_loop(
            xa_air_l_push_seq_mode(args, al_sym("tail"), env, true, rem),
            fn_ret_map,
            has_mv,
            max_cnt
          );
        }
      } else if (al_equal(hn, "return-val")) {
        if (al_truthy(in_catch)) {
          if (al_is_pair(args)) {
            return xa_air_l_infer_retcnt_loop(
              al_cons(al_list(al_sym("tail"), al_head(args), env, true), rem),
              fn_ret_map,
              has_mv,
              max_cnt
            );
          } else {
            return xa_air_l_infer_retcnt_loop(
              rem,
              fn_ret_map,
              has_mv,
              al_if((max_cnt < int64_t{1}), [&]() { return int64_t{1}; }, [&]() { return max_cnt; })
            );
          }
        } else {
          return xa_air_l_infer_retcnt_loop(rem, fn_ret_map, has_mv, max_cnt);
        }
      } else if (al_equal(hn, "let") || al_equal(hn, "let*")) {
        if (al_is_null(args) || (!al_truthy(xa_air_proper_list_p(al_head(args))))) {
          return xa_air_l_infer_retcnt_loop(rem, fn_ret_map, has_mv, max_cnt);
        } else {
          const auto seq_p = al_equal(hn, "let*");
          const auto pr = xa_air_l_push_let_binds(al_head(args), seq_p, al_sym("scan-ret"), env, in_catch, rem);
          const auto nenv = al_if(al_truthy(seq_p), [&]() { return al_head(pr); }, [&]() { return xa_air_l_bind_let_names(al_head(args), env); });
          const auto s1 = al_tail(pr);
          const auto bdy = al_tail(args);
          if (al_is_null(bdy)) {
            const auto nc = al_if((al_eq(mode, al_sym("tail")) && (max_cnt < int64_t{1})), [&]() { return int64_t{1}; }, [&]() { return max_cnt; });
            return xa_air_l_infer_retcnt_loop(s1, fn_ret_map, has_mv, nc);
          } else {
            return xa_air_l_infer_retcnt_loop(
              xa_air_l_push_seq_mode(bdy, mode, nenv, in_catch, s1),
              fn_ret_map,
              has_mv,
              max_cnt
            );
          }
        }
      } else if (al_equal(hn, "mv-let") || al_equal(hn, "bind")) {
        if (al_is_null(args) ||
          al_is_null(al_tail(args)) ||
          (!al_truthy(xa_air_proper_list_p(al_head(args))))) {
          return xa_air_l_infer_retcnt_loop(rem, fn_ret_map, has_mv, max_cnt);
        } else {
          const auto vars = al_head(args);
          const auto prod = al_nth(int64_t{1}, args);
          const auto bdy = al_tail(al_tail(args));
          const auto nenv = xa_air_l_bind_sym_names(vars, env);
          const auto s1 = al_if(al_truthy(in_catch), [&]() { return al_cons(al_list(al_sym("scan-ret"), prod, env, true), rem); }, [&]() { return rem; });
          if (al_is_null(bdy)) {
            const auto nc = al_if((al_eq(mode, al_sym("tail")) && (max_cnt < int64_t{1})), [&]() { return int64_t{1}; }, [&]() { return max_cnt; });
            return xa_air_l_infer_retcnt_loop(s1, fn_ret_map, has_mv, nc);
          } else {
            return xa_air_l_infer_retcnt_loop(
              xa_air_l_push_seq_mode(bdy, mode, nenv, in_catch, s1),
              fn_ret_map,
              has_mv,
              max_cnt
            );
          }
        }
      } else if (al_equal(hn, "if")) {
        if (al_is_null(al_tail(args))) {
          return xa_air_l_infer_retcnt_loop(rem, fn_ret_map, has_mv, max_cnt);
        } else {
          const auto s1 = al_if(al_truthy(in_catch), [&]() { return al_cons(al_list(al_sym("scan-ret"), al_nth(int64_t{0}, args), env, true), rem); }, [&]() { return rem; });
          const auto s2 = al_cons(al_list(mode, al_nth(int64_t{1}, args), env, in_catch), s1);
          const auto has_els = al_is_pair(al_tail(al_tail(args)));
          const auto s3 = al_if(al_truthy(has_els), [&]() { return al_cons(al_list(mode, al_nth(int64_t{2}, args), env, in_catch), s2); }, [&]() { return s2; });
          const auto nc = al_if(((!al_truthy(has_els)) && al_eq(mode, al_sym("tail")) && (max_cnt < int64_t{1})), [&]() { return int64_t{1}; }, [&]() { return max_cnt; });
          return xa_air_l_infer_retcnt_loop(s3, fn_ret_map, has_mv, nc);
        }
      } else if (al_equal(hn, "cond")) {
        if (al_is_null(args)) {
          const auto nc = al_if((al_eq(mode, al_sym("tail")) && (max_cnt < int64_t{1})), [&]() { return int64_t{1}; }, [&]() { return max_cnt; });
          return xa_air_l_infer_retcnt_loop(rem, fn_ret_map, has_mv, nc);
        } else {
          return xa_air_l_infer_retcnt_loop(
            xa_air_l_push_cond_clauses(args, mode, env, in_catch, rem),
            fn_ret_map,
            has_mv,
            max_cnt
          );
        }
      } else if (al_equal(hn, "case")) {
        if (al_is_null(args)) {
          return xa_air_l_infer_retcnt_loop(rem, fn_ret_map, has_mv, max_cnt);
        } else {
          const auto s1 = al_if(al_truthy(in_catch), [&]() { return al_cons(al_list(al_sym("scan-ret"), al_head(args), env, true), rem); }, [&]() { return rem; });
          const auto cr = xa_air_l_push_case_clauses(al_tail(args), mode, env, in_catch, s1, nullptr);
          const auto nc = [&]() -> AlVal {
            if ((al_is_null(al_tail(args)) || al_truthy(al_head(cr))) &&
              al_eq(mode, al_sym("tail")) &&
              (max_cnt < int64_t{1})) {
              return int64_t{1};
            } else {
              return max_cnt;
            }
          }();
          return xa_air_l_infer_retcnt_loop(al_tail(cr), fn_ret_map, has_mv, nc);
        }
      } else if (al_equal(hn, "and") || al_equal(hn, "or")) {
        if (al_is_null(args)) {
          const auto nc = al_if((al_eq(mode, al_sym("tail")) && (max_cnt < int64_t{1})), [&]() { return int64_t{1}; }, [&]() { return max_cnt; });
          return xa_air_l_infer_retcnt_loop(rem, fn_ret_map, has_mv, nc);
        } else {
          return xa_air_l_infer_retcnt_loop(
            xa_air_l_push_seq_mode(args, mode, env, in_catch, rem),
            fn_ret_map,
            has_mv,
            max_cnt
          );
        }
      } else if (al_equal(hn, "->>") && al_truthy(in_catch) && al_is_pair(al_tail(args))) {
        return int64_t{-1};
      } else if (al_equal(hn, "->>")) {
        return xa_air_l_infer_retcnt_thread(
          mode,
          args,
          env,
          in_catch,
          rem,
          fn_ret_map,
          has_mv,
          max_cnt
        );
      } else {
        return xa_air_l_infer_retcnt_call(
          mode,
          args,
          env,
          in_catch,
          hn,
          rem,
          fn_ret_map,
          has_mv,
          max_cnt
        );
      }
    }
  }
}

/// Seed a lexical shadowing set with parameter names from either string names or `(name ...)` descriptors.
[[nodiscard]] AlVal xa_air_l_seed_param_names_set(auto params, auto m) {
  if (al_is_null(params)) {
    return m;
  } else {
    const auto it = al_head(params);
    return xa_air_l_seed_param_names_set(
      al_tail(params),
      xa_sb_put(
        al_if(al_is_str(it), [&]() { return it; }, [&]() { return al_nth(int64_t{0}, it); }),
        true,
        m
      )
    );
  }
}

/// Infer the return-value arity of a single expression in tail position.
[[nodiscard]] AlVal xa_air_l_infer_expr_retcnt(auto expr, auto env, auto fn_ret_map) {
  return xa_air_l_infer_retcnt_loop(
    al_list(al_list(al_sym("tail"), expr, env, nullptr)),
    fn_ret_map,
    nullptr,
    int64_t{0}
  );
}

/// Infer the return-value arity of a function or lambda from its tail body expression and parameter shadowing set.
[[nodiscard]] AlVal xa_air_l_infer_fn_retcnt(auto body, auto params, auto fn_ret_map) {
  const auto last_b = al_head(al_reverse(body));
  const auto env0 = xa_air_l_seed_param_names_set(params, AlMap{});
  return xa_air_l_infer_expr_retcnt(last_b, env0, fn_ret_map);
}

/// Initialize the function return-count map from parsed top-level definition records.
[[nodiscard]] AlVal xa_air_l_fnsigs_to_retmap_defs(auto defs, auto m) {
  if (al_is_null(defs)) {
    return m;
  } else {
    const auto d = al_head(defs);
    return xa_air_l_fnsigs_to_retmap_defs(
      al_tail(defs),
      xa_sb_put(al_nth(int64_t{0}, d), al_nth(int64_t{2}, d), m)
    );
  }
}

/// The prefilter must admit every call the fixed-point pass could widen.
[[nodiscard]] AlVal xa_air_l_call_can_mv_p(auto hn, auto env, auto mv_set, auto fn_ret_map) {
  return al_or(
    (!(xa_air_l_infer_call_retcnt(hn, env, fn_ret_map) == int64_t{1})),
    [&]() -> AlVal {
      return al_and(
        (!al_is_null(hn)),
        [&]() -> AlVal {
          return al_and((!al_truthy(xa_bi_alias_p(hn))), [&]() -> AlVal { return xa_sb_has_p(hn, mv_set); });
        }
      );
    }
  );
}

/// Prefilter helper checking whether a call (including `funcall`/`apply` of a candidate callee) may yield multiple values.
[[nodiscard]] AlVal xa_air_l_call_can_mv_p_args(auto hn, auto args, auto env, auto mv_set, auto fn_ret_map) {
  return al_or(
    (!(xa_air_l_infer_call_retcnt_args(hn, args, env, fn_ret_map) == int64_t{1})),
    [&]() -> AlVal {
      return al_or(
        al_and(
          (!al_is_null(hn)),
          [&]() -> AlVal {
            return al_and((!al_truthy(xa_bi_alias_p(hn))), [&]() -> AlVal { return xa_sb_has_p(hn, mv_set); });
          }
        ),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto bn = al_if(((!al_is_null(hn)) && al_truthy(xa_bi_alias_p(hn))), [&]() { return xa_bi_name(hn); }, [&]() { return hn; });
            return al_and(
              (al_equal(bn, "funcall") || al_equal(bn, "apply")),
              [&]() -> AlVal {
                return al_and(
                  al_is_pair(args),
                  [&]() -> AlVal {
                    return al_and(
                      al_is_sym(al_head(args)),
                      [&]() -> AlVal {
                        return [&]() -> AlVal {
                          const auto tnm = al_str(al_head(args));
                          return al_and(
                            (!al_truthy(xa_bi_alias_p(tnm))),
                            [&]() -> AlVal {
                              return xa_sb_has_p(tnm, mv_set);
                            }
                          );
                        }();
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

/// Fast prefilter worklist checking whether an expression can return multiple values or forward a dynamic
/// multi-value tail call.
[[nodiscard]] AlVal xa_air_l_expr_can_mv_loop(auto stk, auto mv_set, auto fn_ret_map) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto it = al_head(stk);
    const auto rem = al_tail(stk);
    const auto mode = al_nth(int64_t{0}, it);
    const auto e = al_nth(int64_t{1}, it);
    const auto env = al_nth(int64_t{2}, it);
    const auto in_catch = al_nth(int64_t{3}, it);
    if ((!al_is_pair(e)) || (!al_truthy(xa_air_proper_list_p(e)))) {
      return xa_air_l_expr_can_mv_loop(rem, mv_set, fn_ret_map);
    } else if (!al_is_sym(al_head(e))) {
      return al_or(
        al_eq(mode, al_sym("tail")),
        [&]() -> AlVal {
          return al_or(
            in_catch,
            [&]() -> AlVal {
              return xa_air_l_expr_can_mv_loop(rem, mv_set, fn_ret_map);
            }
          );
        }
      );
    } else {
      const auto hn = al_str(al_head(e));
      const auto args = al_tail(e);
      if (al_equal(hn, "quote") || al_equal(hn, "lambda") || al_equal(hn, "__xa_vec_lit")) {
        return xa_air_l_expr_can_mv_loop(rem, mv_set, fn_ret_map);
      } else if (al_equal(hn, "__xa_while") ||
        al_equal(hn, "__xa_raw_f64_struct") ||
        al_equal(hn, "__xa_raw_f64_ref") ||
        al_equal(hn, "__xa_raw_i64_struct") ||
        al_equal(hn, "__xa_raw_i64_ref") ||
        al_equal(hn, "__xa_plain_vec_p") ||
        al_equal(hn, "__xa_raw_f64_struct_p") ||
        al_equal(hn, "__xa_raw_i64_struct_p") ||
        al_equal(hn, "__xa_lam_ret")) {
        return xa_air_l_expr_can_mv_loop(
          al_if(al_truthy(in_catch), [&]() { return xa_air_l_push_all_mode(args, al_sym("scan-ret"), env, true, rem); }, [&]() { return rem; }),
          mv_set,
          fn_ret_map
        );
      } else if (al_equal(hn, "__xa_setq")) {
        return xa_air_l_expr_can_mv_loop(
          al_if((al_truthy(in_catch) && al_is_pair(al_tail(args))), [&]() { return al_cons(al_list(al_sym("scan-ret"), al_nth(int64_t{1}, args), env, true), rem); }, [&]() { return rem; }),
          mv_set,
          fn_ret_map
        );
      } else if (al_equal(hn, "__xa_uniq")) {
        return xa_air_l_expr_can_mv_loop(
          al_if(al_is_pair(al_tail(args)), [&]() { return al_cons(al_list(mode, al_nth(int64_t{1}, args), env, in_catch), rem); }, [&]() { return rem; }),
          mv_set,
          fn_ret_map
        );
      } else if (al_equal(hn, "values")) {
        if (al_eq(mode, al_sym("tail")) && (!(xa_list_len(args) == int64_t{1}))) {
          return true;
        } else {
          return xa_air_l_expr_can_mv_loop(
            al_if(al_truthy(in_catch), [&]() { return xa_air_l_push_all_mode(args, al_sym("scan-ret"), env, true, rem); }, [&]() { return rem; }),
            mv_set,
            fn_ret_map
          );
        }
      } else if (al_equal(hn, "progn") ||
        al_equal(hn, "with-arena") ||
        al_equal(hn, "and") ||
        al_equal(hn, "or")) {
        return xa_air_l_expr_can_mv_loop(
          al_if(al_is_null(args), [&]() { return rem; }, [&]() { return xa_air_l_push_seq_mode(args, mode, env, in_catch, rem); }),
          mv_set,
          fn_ret_map
        );
      } else if (al_equal(hn, "catch-return")) {
        if (al_eq(mode, al_sym("scan-ret")) || al_is_null(args)) {
          return xa_air_l_expr_can_mv_loop(rem, mv_set, fn_ret_map);
        } else {
          return xa_air_l_expr_can_mv_loop(
            xa_air_l_push_seq_mode(args, al_sym("tail"), env, true, rem),
            mv_set,
            fn_ret_map
          );
        }
      } else if (al_equal(hn, "return-val")) {
        return xa_air_l_expr_can_mv_loop(
          al_if((al_truthy(in_catch) && al_is_pair(args)), [&]() { return al_cons(al_list(al_sym("tail"), al_head(args), env, true), rem); }, [&]() { return rem; }),
          mv_set,
          fn_ret_map
        );
      } else if (al_equal(hn, "let") || al_equal(hn, "let*")) {
        if (al_is_null(args) || (!al_truthy(xa_air_proper_list_p(al_head(args))))) {
          return xa_air_l_expr_can_mv_loop(rem, mv_set, fn_ret_map);
        } else {
          const auto seq_p = al_equal(hn, "let*");
          const auto pr = xa_air_l_push_let_binds(al_head(args), seq_p, al_sym("scan-ret"), env, in_catch, rem);
          const auto nenv = al_if(al_truthy(seq_p), [&]() { return al_head(pr); }, [&]() { return xa_air_l_bind_let_names(al_head(args), env); });
          const auto s1 = al_tail(pr);
          const auto bdy = al_tail(args);
          return xa_air_l_expr_can_mv_loop(
            al_if(al_is_null(bdy), [&]() { return s1; }, [&]() { return xa_air_l_push_seq_mode(bdy, mode, nenv, in_catch, s1); }),
            mv_set,
            fn_ret_map
          );
        }
      } else if (al_equal(hn, "mv-let") || al_equal(hn, "bind")) {
        if (al_is_null(args) ||
          al_is_null(al_tail(args)) ||
          (!al_truthy(xa_air_proper_list_p(al_head(args))))) {
          return xa_air_l_expr_can_mv_loop(rem, mv_set, fn_ret_map);
        } else {
          const auto nenv = xa_air_l_bind_sym_names(al_head(args), env);
          const auto s1 = al_if(al_truthy(in_catch), [&]() { return al_cons(al_list(al_sym("scan-ret"), al_nth(int64_t{1}, args), env, true), rem); }, [&]() { return rem; });
          const auto bdy = al_tail(al_tail(args));
          return xa_air_l_expr_can_mv_loop(
            al_if(al_is_null(bdy), [&]() { return s1; }, [&]() { return xa_air_l_push_seq_mode(bdy, mode, nenv, in_catch, s1); }),
            mv_set,
            fn_ret_map
          );
        }
      } else if (al_equal(hn, "if")) {
        if (al_is_null(al_tail(args))) {
          return xa_air_l_expr_can_mv_loop(rem, mv_set, fn_ret_map);
        } else {
          const auto s1 = al_if(al_truthy(in_catch), [&]() { return al_cons(al_list(al_sym("scan-ret"), al_nth(int64_t{0}, args), env, true), rem); }, [&]() { return rem; });
          const auto s2 = al_cons(al_list(mode, al_nth(int64_t{1}, args), env, in_catch), s1);
          const auto s3 = al_if(al_is_pair(al_tail(al_tail(args))), [&]() { return al_cons(al_list(mode, al_nth(int64_t{2}, args), env, in_catch), s2); }, [&]() { return s2; });
          return xa_air_l_expr_can_mv_loop(s3, mv_set, fn_ret_map);
        }
      } else if (al_equal(hn, "cond")) {
        return xa_air_l_expr_can_mv_loop(
          al_if(al_is_null(args), [&]() { return rem; }, [&]() { return xa_air_l_push_cond_clauses(args, mode, env, in_catch, rem); }),
          mv_set,
          fn_ret_map
        );
      } else if (al_equal(hn, "case")) {
        if (al_is_null(args)) {
          return xa_air_l_expr_can_mv_loop(rem, mv_set, fn_ret_map);
        } else {
          const auto s1 = al_if(al_truthy(in_catch), [&]() { return al_cons(al_list(al_sym("scan-ret"), al_head(args), env, true), rem); }, [&]() { return rem; });
          const auto cr = xa_air_l_push_case_clauses(al_tail(args), mode, env, in_catch, s1, nullptr);
          return xa_air_l_expr_can_mv_loop(al_tail(cr), mv_set, fn_ret_map);
        }
      } else if (al_equal(hn, "->>")) {
        if (al_is_null(args)) {
          return xa_air_l_expr_can_mv_loop(rem, mv_set, fn_ret_map);
        } else if (al_is_null(al_tail(args))) {
          return xa_air_l_expr_can_mv_loop(
            al_cons(al_list(mode, al_head(args), env, in_catch), rem),
            mv_set,
            fn_ret_map
          );
        } else if (al_truthy(in_catch)) {
          return true;
        } else if (al_eq(mode, al_sym("tail"))) {
          const auto step = al_head(al_reverse(al_tail(args)));
          const auto head = al_if(al_is_pair(step), [&]() { return al_head(step); }, [&]() { return step; });
          const auto lhn = al_if(al_is_sym(head), [&]() { return al_str(head); }, [&]() { return nullptr; });
          return al_or(
            xa_air_l_call_can_mv_p(lhn, env, mv_set, fn_ret_map),
            [&]() -> AlVal {
              return xa_air_l_expr_can_mv_loop(rem, mv_set, fn_ret_map);
            }
          );
        } else {
          return xa_air_l_expr_can_mv_loop(rem, mv_set, fn_ret_map);
        }
      } else {
        const auto bn = al_if(al_truthy(xa_bi_alias_p(hn)), [&]() { return xa_bi_name(hn); }, [&]() { return hn; });
        return al_or(
          al_and(
            al_or(in_catch, [&]() -> AlVal { return al_eq(mode, al_sym("tail")); }),
            [&]() -> AlVal {
              return xa_air_l_call_can_mv_p_args(hn, args, env, mv_set, fn_ret_map);
            }
          ),
          [&]() -> AlVal {
            return al_or(
              al_and(
                in_catch,
                [&]() -> AlVal {
                  return al_or(
                    xa_sb_has_p(hn, fn_ret_map),
                    [&]() -> AlVal {
                      return (al_equal(bn, "funcall") || al_equal(bn, "apply"));
                    }
                  );
                }
              ),
              [&]() -> AlVal {
                return xa_air_l_expr_can_mv_loop(
                  al_if(al_truthy(in_catch), [&]() { return xa_air_l_push_all_mode(args, al_sym("scan-ret"), env, true, rem); }, [&]() { return rem; }),
                  mv_set,
                  fn_ret_map
                );
              }
            );
          }
        );
      }
    }
  }
}

/// Collect top-level functions lacking explicit return annotations as candidates for multi-value arity widening.
[[nodiscard]] AlVal xa_air_l_build_mv_cand_set(auto defs, auto acc) {
  if (al_is_null(defs)) {
    return acc;
  } else {
    const auto d = al_head(defs);
    return xa_air_l_build_mv_cand_set(
      al_tail(defs),
      al_if((al_truthy(al_nth(int64_t{5}, d)) || al_truthy(al_nth(int64_t{8}, d))), [&]() { return acc; }, [&]() { return xa_sb_put(al_nth(int64_t{0}, d), true, acc); })
    );
  }
}

/// Last proper element of non-empty list `xs` without reversing.
// local
[[nodiscard]] AlVal xa_air_l_last_car(auto xs) {
  if (al_is_pair(al_tail(xs))) {
    return xa_air_l_last_car(al_tail(xs));
  } else {
    return al_head(xs);
  }
}

/// Filter unannotated definitions down to those whose bodies can potentially return multiple values.
[[nodiscard]] AlVal xa_air_l_filter_mv_defs(auto defs, auto mv_set, auto fn_ret_map, auto acc) {
  if (al_is_null(defs)) {
    return al_reverse(acc);
  } else {
    const auto d = al_head(defs);
    const auto is_main = al_nth(int64_t{5}, d);
    const auto has_ret = al_nth(int64_t{8}, d);
    if (al_truthy(is_main) || al_truthy(has_ret)) {
      return xa_air_l_filter_mv_defs(al_tail(defs), mv_set, fn_ret_map, acc);
    } else {
      const auto b = al_nth(int64_t{4}, d);
      const auto last_b = al_if(al_is_pair(b), [&]() { return xa_air_l_last_car(b); }, [&]() { return nullptr; });
      const auto env0 = xa_air_l_seed_param_names_set(al_nth(int64_t{9}, d), AlMap{});
      const auto keep = xa_air_l_expr_can_mv_loop(
        al_list(al_list(al_sym("tail"), last_b, env0, nullptr)),
        mv_set,
        fn_ret_map
      );
      return xa_air_l_filter_mv_defs(
        al_tail(defs),
        mv_set,
        fn_ret_map,
        al_if(al_truthy(keep), [&]() { return al_cons(d, acc); }, [&]() { return acc; })
      );
    }
  }
}

/// Run one fixpoint pass updating inferred return counts across candidate multi-value definitions.
[[nodiscard]] AlVal xa_air_l_retcnt_fp_pass(auto defs, auto fn_ret_map, auto changed) {
  if (al_is_null(defs)) {
    return al_cons(fn_ret_map, changed);
  } else {
    const auto d = al_head(defs);
    const auto fname = al_nth(int64_t{0}, d);
    const auto params = al_nth(int64_t{9}, d);
    const auto body = al_nth(int64_t{4}, d);
    const auto is_main = al_nth(int64_t{5}, d);
    const auto has_ret = al_nth(int64_t{8}, d);
    if (al_truthy(is_main) || al_truthy(has_ret)) {
      return xa_air_l_retcnt_fp_pass(al_tail(defs), fn_ret_map, changed);
    } else {
      const auto old_rc = xa_sb_get_val(fname, fn_ret_map);
      const auto new_rc = xa_air_l_infer_fn_retcnt(body, params, fn_ret_map);
      if (old_rc == new_rc) {
        return xa_air_l_retcnt_fp_pass(al_tail(defs), fn_ret_map, changed);
      } else {
        return xa_air_l_retcnt_fp_pass(al_tail(defs), xa_sb_put(fname, new_rc, fn_ret_map), true);
      }
    }
  }
}

/// Iterate return-count inference until fixpoint or the iteration bound is reached.
[[nodiscard]] AlVal xa_air_l_retcnt_fp_loop(auto defs, auto fn_ret_map, auto iters) {
  if (iters <= int64_t{0}) {
    return fn_ret_map;
  } else {
    const auto res = xa_air_l_retcnt_fp_pass(defs, fn_ret_map, nullptr);
    if (al_is_null(al_tail(res))) {
      return al_head(res);
    } else {
      return xa_air_l_retcnt_fp_loop(defs, al_head(res), al_fx_sub(iters, int64_t{1}));
    }
  }
}

/// Write converged return counts back into parsed definition records and the module signature table; a sig's fifth
/// element marks callees that return exactly `rc` values on every path (see `xa-air-l-exact-mv-loop`).
[[nodiscard]] AlVal xa_air_l_apply_retcnt_defs(auto defs, auto fn_ret_map, auto exact_m, auto fn_sigs, auto acc) {
  if (al_is_null(defs)) {
    return al_list(fn_sigs, al_reverse(acc));
  } else {
    const auto d = al_head(defs);
    const auto fname = al_nth(int64_t{0}, d);
    const auto rc = xa_sb_get_val(fname, fn_ret_map);
    const auto ex = xa_sb_get_val(fname, exact_m);
    const auto old_sig = xa_sb_get_val(fname, fn_sigs);
    const auto same = ((rc == al_nth(int64_t{2}, d)) &&
      al_is_null(ex) &&
      al_is_pair(old_sig) &&
      (xa_list_len(old_sig) >= int64_t{5}) &&
      al_is_null(al_nth(int64_t{4}, old_sig)));
    if (al_truthy(same)) {
      return xa_air_l_apply_retcnt_defs(al_tail(defs), fn_ret_map, exact_m, fn_sigs, al_cons(d, acc));
    } else {
      return xa_air_l_apply_retcnt_upd(
        d,
        fname,
        rc,
        ex,
        al_tail(defs),
        fn_ret_map,
        exact_m,
        fn_sigs,
        acc
      );
    }
  }
}

/// Optional trailing fields of a def record from index `k` on (`kst` at 11, struct guard info at 12), or nil.
[[nodiscard]] AlVal xa_air_l_def_tail(auto d, auto k) {
  if (al_is_null(d)) {
    return nullptr;
  } else if (k <= int64_t{0}) {
    return d;
  } else {
    return xa_air_l_def_tail(al_tail(d), al_fx_sub(k, int64_t{1}));
  }
}

/// Parse a top-level `def`/`defun` form into a normalized definition record with params, return guards,
/// caps, and stripped body.
[[nodiscard]] AlVal xa_air_l_parse_def(auto form) {
  if ((!al_truthy(xa_air_proper_list_p(form))) || (xa_list_len(form) < int64_t{4})) {
    return xa_air_err("air-lower: malformed def form");
  } else {
    const auto fname = xa_air_ident_str(al_nth(int64_t{1}, form));
    const auto pforms = al_nth(int64_t{2}, form);
    const auto rest = al_tail(al_tail(al_tail(form)));
    if (al_is_null(fname)) {
      return xa_air_err("air-lower: def name must be non-empty symbol");
    } else if (!al_truthy(xa_air_proper_list_p(pforms))) {
      return xa_air_err("air-lower: def params must be proper list");
    } else {
      const auto pr = xa_air_l_parse_params_full(pforms);
      if (al_truthy(xa_air_err_p(pr))) {
        return pr;
      } else {
        const auto pinfo = al_tail(pr);
        const auto params = al_nth(int64_t{0}, pinfo);
        const auto pguards = al_nth(int64_t{1}, pinfo);
        const auto raw_pnames = al_nth(int64_t{2}, pinfo);
        const auto has_ret = (al_is_pair(rest) && xa_air_l_sym_eq(al_head(rest), "->") && al_is_pair(al_tail(rest)));
        const auto rawret = al_if(al_truthy(has_ret), [&]() { return al_nth(int64_t{1}, rest); }, [&]() { return nullptr; });
        const auto after_ret = al_if(al_truthy(has_ret), [&]() { return al_tail(al_tail(rest)); }, [&]() { return rest; });
        const auto has_cap = al_and(
          al_is_pair(after_ret),
          [&]() -> AlVal {
            return al_and(
              al_is_pair(al_tail(after_ret)),
              [&]() -> AlVal {
                return al_or(
                  xa_air_l_bang_sym_p(al_head(after_ret)),
                  [&]() -> AlVal {
                    return (al_is_pair(al_head(after_ret)) && xa_air_l_bang_sym_p(al_head(al_head(after_ret))));
                  }
                );
              }
            );
          }
        );
        const auto cr = al_if(al_truthy(has_cap), [&]() { return xa_air_l_parse_caps(al_head(after_ret)); }, [&]() { return xa_air_ok(int64_t{0}); });
        const auto body0 = al_if(al_truthy(has_cap), [&]() { return al_tail(after_ret); }, [&]() { return after_ret; });
        const auto body = xa_air_l_strip_contracts(body0);
        if (al_truthy(xa_air_err_p(cr))) {
          return cr;
        } else if (xa_list_len(params) > int64_t{1030}) {
          return xa_air_err(al_cat("air-lower: Too many function parameters (max 1030) in ", fname));
        } else if (al_is_null(body)) {
          return xa_air_err(al_cat("air-lower: empty body in ", fname));
        } else {
          const auto retcnt = al_if(al_truthy(has_ret), [&]() { return xa_air_l_ret_count_from_type(rawret); }, [&]() { return int64_t{1}; });
          const auto rguards = al_if(al_truthy(has_ret), [&]() { return xa_air_l_ret_guards_from_type(rawret); }, [&]() { return nullptr; });
          if (retcnt > int64_t{8}) {
            return xa_air_err("values: more than 8 return values not supported");
          } else {
            return xa_air_ok(
              al_list(
                fname,
                params,
                retcnt,
                al_tail(cr),
                body,
                nullptr,
                pguards,
                rguards,
                has_ret,
                raw_pnames
              )
            );
          }
        }
      }
    }
  }
}

/// Run the multi-value prefilter and fixpoint return-arity inference across all module definitions, then find the
/// exact multi-value functions. Imported signatures (`sigs0` entries no local def overrides, e.g. XAO externs whose
/// dynamic -1 count is unknown) seed the map so a local tail call to them widens the caller exactly as a funcall does.
[[nodiscard]] AlVal xa_air_l_resolve_retcnts(auto defs0, auto sigs0) {
  const auto rm0 = xa_air_l_fnsigs_to_retmap_defs(defs0, xa_air_l_fnsigs_to_retmap(sigs0));
  const auto mv_set = xa_air_l_build_mv_cand_set(defs0, AlMap{});
  const auto mv_defs = xa_air_l_filter_mv_defs(defs0, mv_set, rm0, nullptr);
  const auto rm1 = al_if(al_is_null(mv_defs), [&]() { return rm0; }, [&]() { return xa_air_l_retcnt_fp_loop(mv_defs, rm0, al_fx_add(xa_list_len(mv_defs), int64_t{2})); });
  const auto ex0 = xa_air_l_exact_cands(mv_defs, rm1, AlMap{});
  const auto ex1 = [&]() -> AlVal {
    if (al_len(ex0) == int64_t{0}) {
      return ex0;
    } else {
      return xa_air_l_exact_fp_loop(
        mv_defs,
        rm1,
        sigs0,
        ex0,
        al_fx_add(xa_list_len(mv_defs), int64_t{2})
      );
    }
  }();
  return xa_air_l_apply_retcnt_defs(defs0, rm1, ex1, sigs0, nullptr);
}

/// Add the stdlib `get-or`/`map-get-or` markers (`xa-air-l-std-getor-mark`) to the `(fn-sigs defs)` scan result;
/// unchanged in instrumented builds (`--trace`, `--profile`, `--check-contracts`), which keep every call as written.
[[nodiscard]] AlVal xa_air_l_std_getor_apply(auto sd, auto cmod) {
  if ((!al_is_null(xa_cmod_trace_fn(cmod))) ||
    (!al_is_null(xa_cmod_xcmprof(cmod))) ||
    al_truthy(xa_cmod_contracts_p(cmod))) {
    return sd;
  } else {
    return al_list(
      xa_air_l_std_getor_mark(
        al_nth(int64_t{1}, sd),
        al_nth(int64_t{0}, sd),
        al_nth(int64_t{0}, sd)
      ),
      al_nth(int64_t{1}, sd)
    );
  }
}

/// True when `body` is the embedded stdlib `get-or`/`map-get-or` body (`src/xa_stdlib_embed.aln`), as written or with
/// the front end's `(if (null c) a b)` -> `(if c b a)` normalization applied.
[[nodiscard]] AlVal xa_air_l_std_getor_body_p(auto body) {
  return (al_equal(body, sexp(
      sexp(
        al_sym("if"),
        sexp(al_sym("mapp"), al_sym("m")),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("v"), sexp(al_sym("map-get"), al_sym("m"), al_sym("k")))),
          sexp(
            al_sym("if"),
            al_sym("v"),
            al_sym("v"),
            sexp(
              al_sym("if"),
              sexp(al_sym("map-has"), al_sym("m"), al_sym("k")),
              nullptr,
              al_sym("default")
            )
          )
        ),
        sexp(al_sym("error"), "map-get-or: expected map")
      )
    )) ||
    al_equal(body, sexp(
      sexp(
        al_sym("if"),
        sexp(al_sym("null"), sexp(al_sym("mapp"), al_sym("m"))),
        sexp(al_sym("error"), "map-get-or: expected map"),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("v"), sexp(al_sym("map-get"), al_sym("m"), al_sym("k")))),
          sexp(
            al_sym("if"),
            sexp(al_sym("null"), al_sym("v")),
            sexp(
              al_sym("if"),
              sexp(al_sym("map-has"), al_sym("m"), al_sym("k")),
              nullptr,
              al_sym("default")
            ),
            al_sym("v")
          )
        )
      )
    )));
}

/// True when def record `d` is the unmodified stdlib `get-or`/`map-get-or` and no module function shadows a name its
/// body depends on, so a call to it may take the inline HAMT lookup (`xa-air-h2l-emit-get-or`).
[[nodiscard]] AlVal xa_air_l_std_getor_p(auto d, auto fn_sigs) {
  const auto nm = al_nth(int64_t{0}, d);
  return al_and(
    (al_equal(nm, "get-or") || al_equal(nm, "map-get-or")),
    [&]() -> AlVal {
      return al_and(
        al_equal(al_nth(int64_t{9}, d), al_list("m", "k", "default")),
        [&]() -> AlVal {
          return al_and(
            al_equal(al_nth(int64_t{6}, d), al_list(nullptr, nullptr, nullptr)),
            [&]() -> AlVal {
              return al_and(
                al_is_null(al_nth(int64_t{7}, d)),
                [&]() -> AlVal {
                  return al_and(
                    al_is_null(al_nth(int64_t{8}, d)),
                    [&]() -> AlVal {
                      return al_and(
                        al_equal(al_nth(int64_t{3}, d), int64_t{0}),
                        [&]() -> AlVal {
                          return al_and(
                            xa_air_l_std_getor_body_p(al_nth(int64_t{4}, d)),
                            [&]() -> AlVal {
                              return (!(al_truthy(xa_sb_has_p("if", fn_sigs)) ||
                                al_truthy(xa_sb_has_p("let", fn_sigs)) ||
                                al_truthy(xa_sb_has_p("null", fn_sigs)) ||
                                al_truthy(xa_sb_has_p("mapp", fn_sigs)) ||
                                al_truthy(xa_sb_has_p("map-get", fn_sigs)) ||
                                al_truthy(xa_sb_has_p("map-has", fn_sigs)) ||
                                al_truthy(xa_sb_has_p("error", fn_sigs))));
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

/// Signature-table key of the stdlib marker for function `nm` (see `xa-air-l-std-getor-mark`).
[[nodiscard]] AlVal xa_air_l_std_getor_key(auto nm) {
  return al_cat("(std ", al_cat(nm, ")"));
}

/// True when `fn-sigs` carries the stdlib `get-or` marker for callee `fname`.
[[nodiscard]] AlVal xa_air_l_std_getor_call_p(auto fname, auto fn_sigs) {
  const auto sig = xa_sb_get_val(xa_air_l_std_getor_key(fname), fn_sigs);
  return (al_is_pair(sig) &&
    (xa_list_len(sig) == int64_t{7}) &&
    al_eq(al_nth(int64_t{6}, sig), al_sym("std-getor")));
}

/// Record a marker entry `"(std <name>)"` in `fn-sigs` for each stdlib `get-or`/`map-get-or` def
/// `xa-air-l-std-getor-p` accepts. The entry is shaped like a signature (arity -1, one result, tag `std-getor` at
/// index 6) so whole-table scans stay valid; an existing entry of that name (a function literally named so) is kept.
[[nodiscard]] AlVal xa_air_l_std_getor_mark(auto defs, auto sigs0, auto acc) {
  if (al_is_null(defs)) {
    return acc;
  } else if (al_truthy(xa_air_l_std_getor_p(al_head(defs), sigs0)) &&
    (!(al_truthy(xa_sb_has_p(xa_air_l_std_getor_key(al_nth(int64_t{0}, al_head(defs))), acc))))) {
    return xa_air_l_std_getor_mark(
      al_tail(defs),
      sigs0,
      xa_sb_put(
        xa_air_l_std_getor_key(al_nth(int64_t{0}, al_head(defs))),
        al_list(
          int64_t{-1},
          int64_t{1},
          int64_t{0},
          nullptr,
          nullptr,
          nullptr,
          al_sym("std-getor")
        ),
        acc
      )
    );
  } else {
    return xa_air_l_std_getor_mark(al_tail(defs), sigs0, acc);
  }
}

/// Tail-position worklist: t when every path returns exactly `n` values (non-call tails pad to `n`; tail calls must hit an
/// exact local function of count `n`); nil for other user/imported, closure, funcall/apply, `->>` or catch tails.
[[nodiscard]] AlVal xa_air_l_exact_mv_loop(auto stk, auto n, auto fn_ret_map, auto sigs, auto exact_m) {
  if (al_is_null(stk)) {
    return true;
  } else {
    const auto it = al_head(stk);
    const auto rem = al_tail(stk);
    const auto e = al_nth(int64_t{1}, it);
    const auto env = al_nth(int64_t{2}, it);
    if (!al_is_pair(e)) {
      return xa_air_l_exact_mv_loop(rem, n, fn_ret_map, sigs, exact_m);
    } else if ((!al_truthy(xa_air_proper_list_p(e))) || (!al_is_sym(al_head(e)))) {
      return nullptr;
    } else {
      const auto hn = al_str(al_head(e));
      const auto args = al_tail(e);
      if (al_equal(hn, "quote") ||
        al_equal(hn, "lambda") ||
        al_equal(hn, "values") ||
        al_equal(hn, "__xa_vec_lit") ||
        al_equal(hn, "__xa_while") ||
        al_equal(hn, "__xa_setq") ||
        al_equal(hn, "__xa_raw_f64_struct") ||
        al_equal(hn, "__xa_raw_f64_ref") ||
        al_equal(hn, "__xa_raw_i64_struct") ||
        al_equal(hn, "__xa_raw_i64_ref") ||
        al_equal(hn, "__xa_plain_vec_p") ||
        al_equal(hn, "__xa_raw_f64_struct_p") ||
        al_equal(hn, "__xa_raw_i64_struct_p") ||
        al_equal(hn, "__xa_lam_ret")) {
        return xa_air_l_exact_mv_loop(rem, n, fn_ret_map, sigs, exact_m);
      } else if (al_equal(hn, "__xa_uniq")) {
        return xa_air_l_exact_mv_loop(
          al_if(al_is_pair(al_tail(args)), [&]() { return al_cons(al_list(al_sym("tail"), al_nth(int64_t{1}, args), env, nullptr), rem); }, [&]() { return rem; }),
          n,
          fn_ret_map,
          sigs,
          exact_m
        );
      } else if (al_equal(hn, "catch-return") || al_equal(hn, "return-val") || al_equal(hn, "->>")) {
        return nullptr;
      } else if (al_equal(hn, "progn") ||
        al_equal(hn, "with-arena") ||
        al_equal(hn, "and") ||
        al_equal(hn, "or")) {
        return xa_air_l_exact_mv_loop(
          xa_air_l_push_seq_mode(args, al_sym("tail"), env, nullptr, rem),
          n,
          fn_ret_map,
          sigs,
          exact_m
        );
      } else if (al_equal(hn, "let") || al_equal(hn, "let*")) {
        if (al_is_null(args) || (!al_truthy(xa_air_proper_list_p(al_head(args))))) {
          return nullptr;
        } else {
          return xa_air_l_exact_mv_loop(
            xa_air_l_push_seq_mode(
              al_tail(args),
              al_sym("tail"),
              xa_air_l_bind_let_names(al_head(args), env),
              nullptr,
              rem
            ),
            n,
            fn_ret_map,
            sigs,
            exact_m
          );
        }
      } else if (al_equal(hn, "mv-let") || al_equal(hn, "bind")) {
        if (al_is_null(args) ||
          al_is_null(al_tail(args)) ||
          (!al_truthy(xa_air_proper_list_p(al_head(args))))) {
          return nullptr;
        } else {
          return xa_air_l_exact_mv_loop(
            xa_air_l_push_seq_mode(
              al_tail(al_tail(args)),
              al_sym("tail"),
              xa_air_l_bind_sym_names(al_head(args), env),
              nullptr,
              rem
            ),
            n,
            fn_ret_map,
            sigs,
            exact_m
          );
        }
      } else if (al_equal(hn, "if")) {
        const auto s1 = al_if(al_is_pair(al_tail(args)), [&]() { return al_cons(al_list(al_sym("tail"), al_nth(int64_t{1}, args), env, nullptr), rem); }, [&]() { return rem; });
        const auto s2 = al_if((al_is_pair(al_tail(args)) && al_is_pair(al_tail(al_tail(args)))), [&]() { return al_cons(al_list(al_sym("tail"), al_nth(int64_t{2}, args), env, nullptr), s1); }, [&]() { return s1; });
        return xa_air_l_exact_mv_loop(s2, n, fn_ret_map, sigs, exact_m);
      } else if (al_equal(hn, "cond")) {
        return xa_air_l_exact_mv_loop(
          xa_air_l_push_cond_clauses(args, al_sym("tail"), env, nullptr, rem),
          n,
          fn_ret_map,
          sigs,
          exact_m
        );
      } else if (al_equal(hn, "case")) {
        if (al_is_null(args)) {
          return xa_air_l_exact_mv_loop(rem, n, fn_ret_map, sigs, exact_m);
        } else {
          return xa_air_l_exact_mv_loop(
            al_tail(xa_air_l_push_case_clauses(al_tail(args), al_sym("tail"), env, nullptr, rem, nullptr)),
            n,
            fn_ret_map,
            sigs,
            exact_m
          );
        }
      } else {
        const auto alias_p = xa_bi_alias_p(hn);
        const auto bn = al_if(al_truthy(alias_p), [&]() { return xa_bi_name(hn); }, [&]() { return hn; });
        if ((!al_truthy(alias_p)) && al_truthy(xa_sb_has_p(hn, env))) {
          return nullptr;
        } else if ((!al_truthy(alias_p)) &&
          (al_truthy(xa_sb_has_p(hn, fn_ret_map)) || al_truthy(xa_sb_has_p(hn, sigs)))) {
          if (al_truthy(xa_sb_get_val(hn, exact_m)) && al_equal(xa_sb_get_val(hn, fn_ret_map), n)) {
            return xa_air_l_exact_mv_loop(rem, n, fn_ret_map, sigs, exact_m);
          } else {
            return nullptr;
          }
        } else if (al_equal(bn, "funcall") || al_equal(bn, "apply")) {
          return nullptr;
        } else {
          return xa_air_l_exact_mv_loop(rem, n, fn_ret_map, sigs, exact_m);
        }
      }
    }
  }
}

/// Optimistic exact-MV candidates: unannotated non-entry definitions whose inferred return count is >= 2.
[[nodiscard]] AlVal xa_air_l_exact_cands(auto defs, auto fn_ret_map, auto acc) {
  if (al_is_null(defs)) {
    return acc;
  } else {
    const auto d = al_head(defs);
    const auto rc = xa_sb_get_val(al_nth(int64_t{0}, d), fn_ret_map);
    return xa_air_l_exact_cands(
      al_tail(defs),
      fn_ret_map,
      [&]() -> AlVal {
        if (al_is_int(rc) &&
          (rc >= int64_t{2}) &&
          (!(al_truthy(al_nth(int64_t{5}, d)))) &&
          (!(al_truthy(al_nth(int64_t{8}, d))))) {
          return xa_sb_put(al_nth(int64_t{0}, d), true, acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// One pass dropping candidates that have an inexact tail position under the current exact set.
[[nodiscard]] AlVal xa_air_l_exact_fp_pass(auto defs, auto fn_ret_map, auto sigs, auto exact_m, auto changed) {
  if (al_is_null(defs)) {
    return al_cons(exact_m, changed);
  } else {
    const auto d = al_head(defs);
    const auto fname = al_nth(int64_t{0}, d);
    if (!(al_truthy(xa_sb_get_val(fname, exact_m)))) {
      return xa_air_l_exact_fp_pass(al_tail(defs), fn_ret_map, sigs, exact_m, changed);
    } else {
      const auto n = xa_sb_get_val(fname, fn_ret_map);
      const auto env0 = xa_air_l_seed_param_names_set(al_nth(int64_t{9}, d), AlMap{});
      const auto ok = xa_air_l_exact_mv_loop(
        al_list(al_list(al_sym("tail"), al_head(al_reverse(al_nth(int64_t{4}, d))), env0, nullptr)),
        n,
        fn_ret_map,
        sigs,
        exact_m
      );
      if (al_truthy(ok)) {
        return xa_air_l_exact_fp_pass(al_tail(defs), fn_ret_map, sigs, exact_m, changed);
      } else {
        return xa_air_l_exact_fp_pass(
          al_tail(defs),
          fn_ret_map,
          sigs,
          xa_sb_put(fname, nullptr, exact_m),
          true
        );
      }
    }
  }
}

/// Iterate the exact-MV pass to its greatest fixpoint (a non-converged bound falls back to no exact functions).
[[nodiscard]] AlVal xa_air_l_exact_fp_loop(auto defs, auto fn_ret_map, auto sigs, auto exact_m, auto iters) {
  if (iters <= int64_t{0}) {
    return AlMap{};
  } else {
    const auto res = xa_air_l_exact_fp_pass(defs, fn_ret_map, sigs, exact_m, nullptr);
    if (al_is_null(al_tail(res))) {
      return al_head(res);
    } else {
      return xa_air_l_exact_fp_loop(
        defs,
        fn_ret_map,
        sigs,
        al_head(res),
        al_fx_sub(iters, int64_t{1})
      );
    }
  }
}

/// Partition top-level forms into function definitions and top-level statements, synthesizing the entry
/// function and resolving return arities.
[[nodiscard]] AlVal xa_air_l_scan_top_loop(auto forms, auto fn_sigs, auto defs_rev, auto tops_rev, auto top_fn_name) {
  if (al_is_null(forms)) {
    const auto tfn = al_if((al_is_str(top_fn_name) && (al_len(top_fn_name) > int64_t{0})), [&]() { return top_fn_name; }, [&]() { return "xa_main"; });
    const auto base_res = [&]() -> AlVal {
      if (al_is_null(tops_rev)) {
        return xa_air_ok(al_list(fn_sigs, al_reverse(defs_rev)));
      } else if (al_truthy(xa_sb_has_p(tfn, fn_sigs))) {
        return xa_air_err(al_cat("air-lower: top-level expressions conflict with existing ", al_cat(tfn, " definition")));
      } else {
        const auto main_def = al_list(
          tfn,
          nullptr,
          int64_t{1},
          int64_t{0},
          al_reverse(tops_rev),
          true,
          nullptr,
          nullptr,
          true,
          nullptr
        );
        const auto nsigs = xa_sb_put(tfn, al_list(int64_t{0}, int64_t{1}, int64_t{0}), fn_sigs);
        return xa_air_ok(al_list(nsigs, al_reverse(al_cons(main_def, defs_rev))));
      }
    }();
    if (al_truthy(xa_air_err_p(base_res))) {
      return base_res;
    } else {
      return xa_air_ok(
        xa_air_l_resolve_retcnts(
          al_nth(int64_t{1}, al_tail(base_res)),
          al_nth(int64_t{0}, al_tail(base_res))
        )
      );
    }
  } else {
    const auto f = al_head(forms);
    const auto rem = al_tail(forms);
    if (al_is_pair(f)) {
      const auto hn = xa_air_l_head_name(f);
      if (al_equal(hn, "def") ||
        al_equal(hn, "def-") ||
        al_equal(hn, "defun") ||
        al_equal(hn, "defun-local")) {
        const auto dr = xa_air_l_parse_def(f);
        if (al_truthy(xa_air_err_p(dr))) {
          return dr;
        } else {
          const auto d = al_tail(dr);
          const auto fnm = al_nth(int64_t{0}, d);
          if (al_truthy(xa_sb_has_p(fnm, fn_sigs))) {
            return xa_air_err(al_cat("air-lower: duplicate function ", fnm));
          } else {
            const auto nsigs = xa_sb_put(
              fnm,
              al_list(
                xa_list_len(al_nth(int64_t{1}, d)),
                al_nth(int64_t{2}, d),
                al_nth(int64_t{3}, d),
                al_nth(int64_t{7}, d)
              ),
              fn_sigs
            );
            return xa_air_l_scan_top_loop(rem, nsigs, al_cons(d, defs_rev), tops_rev, top_fn_name);
          }
        }
      } else if (al_equal(hn, "extern-c")) {
        const auto d = xa_ffi_parse_extern(f);
        const auto anm = xa_ffi_ext_alien_name(d);
        const auto csym = xa_ffi_ext_c_sym(d);
        const auto ps = xa_ffi_ext_params(d);
        const auto rty = xa_ffi_ext_ret(d);
        if (al_truthy(xa_sb_has_p(anm, fn_sigs))) {
          return xa_air_err(al_cat("air-lower: duplicate function ", anm));
        } else {
          const auto nsigs = xa_sb_put(
            anm,
            al_list(
              xa_ffi_list_len(ps),
              int64_t{1},
              int64_t{512},
              nullptr,
              nullptr,
              nullptr,
              al_sym("extern-c"),
              csym,
              ps,
              rty
            ),
            fn_sigs
          );
          return xa_air_l_scan_top_loop(rem, nsigs, defs_rev, tops_rev, top_fn_name);
        }
      } else if (al_equal(hn, "export") ||
        al_equal(hn, "export-c") ||
        al_equal(hn, "module") ||
        al_equal(hn, "import") ||
        al_equal(hn, "declare")) {
        return xa_air_l_scan_top_loop(rem, fn_sigs, defs_rev, tops_rev, top_fn_name);
      } else {
        return xa_air_l_scan_top_loop(rem, fn_sigs, defs_rev, al_cons(f, tops_rev), top_fn_name);
      }
    } else {
      return xa_air_l_scan_top_loop(rem, fn_sigs, defs_rev, al_cons(f, tops_rev), top_fn_name);
    }
  }
}

/// Verify that every `->>` pipeline step is a callable symbol or proper list and not a special form.
[[nodiscard]] AlVal xa_air_l_validate_thread_steps(auto steps) {
  if (al_is_null(steps)) {
    return xa_air_ok(true);
  } else {
    const auto s = al_head(steps);
    if (al_is_sym(s) && (!al_is_null(s)) && (!(al_eq(s, true)))) {
      if (al_truthy(xa_air_l_special_form_p(al_str(s)))) {
        return xa_air_err(al_cat("air-lower: special form not allowed as ->> step: ", al_str(s)));
      } else {
        return xa_air_l_validate_thread_steps(al_tail(steps));
      }
    } else if (al_is_pair(s) && al_truthy(xa_air_proper_list_p(s))) {
      if (al_is_sym(al_head(s)) && al_truthy(xa_air_l_special_form_p(al_str(al_head(s))))) {
        return xa_air_err(al_cat("air-lower: special form not allowed as ->> step: ", al_str(al_head(s))));
      } else {
        return xa_air_l_validate_thread_steps(al_tail(steps));
      }
    } else {
      return xa_air_err("air-lower: invalid ->> step");
    }
  }
}

/// Lower a `quote` datum into an `h.const` immediate or interned module data reference.
[[nodiscard]] AlVal xa_air_l_quote_eval(auto qval, auto st) {
  if (al_is_null(qval)) {
    return xa_air_l_emit_nil(st);
  } else if (al_eq(qval, true)) {
    return xa_air_l_emit_t(st);
  } else if (al_is_int(qval)) {
    return xa_air_l_emit_int(qval, st);
  } else if (al_is_f64(qval)) {
    return xa_air_l_emit_f64(qval, st);
  } else if (al_is_str(qval)) {
    return xa_air_l_emit_str_const(qval, st);
  } else if (al_is_sym(qval)) {
    return xa_air_l_emit_sym(al_str(qval), st);
  } else if (al_is_vec(qval)) {
    return xa_air_l_emit_vec_data_src(qval, qval, st);
  } else if (al_is_pair(qval)) {
    if (al_truthy(xa_air_proper_list_p(qval)) &&
      al_is_sym(al_head(qval)) &&
      xa_air_l_sym_eq(al_head(qval), "__xa_vec_lit")) {
      return xa_air_l_emit_vec_data_src(qval, xa_air_list_to_vec(al_tail(qval)), st);
    } else {
      return xa_air_l_emit_pair_data_src(qval, qval, st);
    }
  } else {
    return xa_air_l_emit_nil(st);
  }
}

/// Builtins the lowerer expands inline rather than via a runtime `rt_clo_*` symbol. `fixnump` is the whole list:
/// direct calls lower to one `h.is fix` tag test on x86-64 and AArch64, and value-position references synthesize
/// a zero-capture pure lambda `(lambda (__xa_fp_x) (__xa_b_fixnump __xa_fp_x))` so `(map fixnump xs)` and
/// Phase 19 builtin parity work without adding a runtime template entry.
[[nodiscard]] AlVal xa_air_l_inline_only_builtin_p(auto bnm) {
  return al_equal(bnm, "fixnump");
}

/// Map a single-argument type predicate builtin (e.g. `pairp`, `f64p`) to its AIR `h.is` kind name. `fixnump`
/// and the compiler-synthesized `__xa_fixp` (user code cannot name `__xa_` operators) share the one-op `fix`
/// tag test, so `fixnump` needs no runtime routine and no x86-64 template entry of its own.
[[nodiscard]] AlVal xa_air_l_pred_kind(auto hn) {
  if (al_equal(hn, "pairp")) {
    return "pair";
  } else if (al_equal(hn, "stringp")) {
    return "string";
  } else if (al_equal(hn, "symbolp")) {
    return "symbol";
  } else if (al_equal(hn, "vecp")) {
    return "vec";
  } else if (al_equal(hn, "f64p")) {
    return "f64";
  } else if (al_equal(hn, "mapp")) {
    return "map";
  } else if (al_equal(hn, "pidp")) {
    return "pid";
  } else if (al_equal(hn, "slicep")) {
    return "slice";
  } else if (al_equal(hn, "strbufp")) {
    return "strbuf";
  } else if (al_equal(hn, "ext-bytes-p")) {
    return "ext-bytes";
  } else if (al_equal(hn, "mut-bytes-p")) {
    return "mut-bytes";
  } else if (al_equal(hn, "functionp")) {
    return "closure";
  } else if (al_equal(hn, "i64-vecp")) {
    return "i64-vec";
  } else if (al_equal(hn, "f64-vecp")) {
    return "f64-vec";
  } else if (al_equal(hn, "f32-vecp")) {
    return "f32-vec";
  } else if (al_equal(hn, "i32-vecp")) {
    return "i32-vec";
  } else if (al_equal(hn, "u8-vecp")) {
    return "u8-vec";
  } else if (al_equal(hn, "futurep")) {
    return "future";
  } else if (al_equal(hn, "fixnump") || al_equal(hn, "__xa_fixp")) {
    return "fix";
  } else {
    return nullptr;
  }
}

/// Map a binary comparison builtin (generic, fixnum, `eq`, `equal`) to its AIR-H `b1`-producing opcode.
[[nodiscard]] AlVal xa_air_l_cmp_op(std::string hn) {
  if (al_equal(hn, "<")) {
    return "h.lt";
  } else if (al_equal(hn, "<=")) {
    return "h.le";
  } else if (al_equal(hn, ">")) {
    return "h.gt";
  } else if (al_equal(hn, ">=") || al_equal(hn, "__xa_contract_nonnegative")) {
    return "h.ge";
  } else if (al_equal(hn, "=")) {
    return "h.num.eq";
  } else if (al_equal(hn, "fx<")) {
    return "h.fx.lt";
  } else if (al_equal(hn, "fx<=")) {
    return "h.fx.le";
  } else if (al_equal(hn, "fx>")) {
    return "h.fx.gt";
  } else if (al_equal(hn, "fx>=")) {
    return "h.fx.ge";
  } else if (al_equal(hn, "fx=")) {
    return "h.fx.eq";
  } else if (al_equal(hn, "eq")) {
    return "h.eq";
  } else if (al_equal(hn, "equal")) {
    return "h.equal";
  } else {
    return nullptr;
  }
}

/// Map a unary structural builtin (`car`, `cdr`, `vec-len`, `string-length`) to its AIR-H opcode.
[[nodiscard]] AlVal xa_air_l_unary_h_op(std::string hn) {
  if (al_equal(hn, "car")) {
    return "h.car";
  } else if (al_equal(hn, "cdr")) {
    return "h.cdr";
  } else if (al_equal(hn, "vec-len")) {
    return "h.vec.len";
  } else if (al_equal(hn, "string-length")) {
    return "h.str.len";
  } else {
    return nullptr;
  }
}

/// Expand 2-deep cons accessors (`cadr`, `cddr`, `caar`, `cdar`) into ordered pairs of `h.car`/`h.cdr` opcodes.
[[nodiscard]] AlVal xa_air_l_compound_pair_ops(std::string hn) {
  if (al_equal(hn, "cadr")) {
    return al_cons("h.cdr", "h.car");
  } else if (al_equal(hn, "cddr")) {
    return al_cons("h.cdr", "h.cdr");
  } else if (al_equal(hn, "caar")) {
    return al_cons("h.car", "h.car");
  } else if (al_equal(hn, "cdar")) {
    return al_cons("h.car", "h.cdr");
  } else {
    return nullptr;
  }
}

/// Map a binary fixnum, pair, vector, string-byte, or map builtin to its AIR-H opcode.
[[nodiscard]] AlVal xa_air_l_binary_h_op(std::string hn) {
  if (al_equal(hn, "fx+")) {
    return "h.fx.add";
  } else if (al_equal(hn, "fx*")) {
    return "h.fx.mul";
  } else if (al_equal(hn, "fx/")) {
    return "h.fx.div";
  } else if (al_equal(hn, "fxmod")) {
    return "h.fx.mod";
  } else if (al_equal(hn, "fxand")) {
    return "h.fx.and";
  } else if (al_equal(hn, "fxor")) {
    return "h.fx.or";
  } else if (al_equal(hn, "fxxor")) {
    return "h.fx.xor";
  } else if (al_equal(hn, "fxshl")) {
    return "h.fx.shl";
  } else if (al_equal(hn, "fxshr")) {
    return "h.fx.shr";
  } else if (al_equal(hn, "cons")) {
    return "h.cons";
  } else if (al_equal(hn, "mod")) {
    return "h.mod";
  } else if (al_equal(hn, "vec-ref")) {
    return "h.vec.ref";
  } else if (al_equal(hn, "char-code-at") || al_equal(hn, "byte")) {
    return "h.str.byte";
  } else if (al_equal(hn, "get") || al_equal(hn, "map-get")) {
    return "h.map.get";
  } else {
    return nullptr;
  }
}

/// Map a ternary container update builtin (`vec-set`, `map-put`) to its AIR-H opcode.
[[nodiscard]] AlVal xa_air_l_ternary_h_op(auto hn) {
  if (al_equal(hn, "vec-set")) {
    return "h.vec.set";
  } else if (al_equal(hn, "map-put")) {
    return "h.map.put";
  } else {
    return nullptr;
  }
}

/// Map explicit fused arithmetic and binary16 conversions to their pure boxed entry points.
[[nodiscard]] AlVal xa_air_l_w13_fp_builtin(auto hn) {
  if (al_equal(hn, "f64-fma")) {
    return al_list(int64_t{3}, int64_t{3}, "rt_b_f64_fma", nullptr);
  } else if (al_equal(hn, "f32-fma")) {
    return al_list(int64_t{3}, int64_t{3}, "rt_b_f32_fma", nullptr);
  } else if (al_equal(hn, "f16-bits->f32")) {
    return al_list(int64_t{1}, int64_t{1}, "rt_b_f16_bits_to_f32", nullptr);
  } else if (al_equal(hn, "f32->f16-bits")) {
    return al_list(int64_t{1}, int64_t{1}, "rt_b_f32_to_f16_bits", nullptr);
  } else {
    return nullptr;
  }
}

/// Returns `(list min-args max-args rt-name cap-or-nil)` for `ext-bytes-*` and `ffi-ext-bytes-wrap` builtins, else nil.
// local
[[nodiscard]] AlVal xa_air_l_rt_builtin_eb(auto hn) {
  if (al_equal(hn, "ffi-ext-bytes-wrap")) {
    return al_list(int64_t{1}, int64_t{1}, "rt_ffi_ext_bytes_wrap", "ffi");
  } else if (al_equal(hn, "ext-bytes-from-str")) {
    return al_list(int64_t{1}, int64_t{1}, "rt_ext_bytes_from_str", nullptr);
  } else if (al_equal(hn, "ext-bytes-len")) {
    return al_list(int64_t{1}, int64_t{1}, "rt_ext_bytes_len", nullptr);
  } else if (al_equal(hn, "ext-bytes-u8-at")) {
    return al_list(int64_t{2}, int64_t{2}, "rt_ext_bytes_u8_at", nullptr);
  } else if (al_equal(hn, "ext-bytes-u16-at")) {
    return al_list(int64_t{2}, int64_t{2}, "rt_ext_bytes_u16_at", nullptr);
  } else if (al_equal(hn, "ext-bytes-u32-at")) {
    return al_list(int64_t{2}, int64_t{2}, "rt_ext_bytes_u32_at", nullptr);
  } else if (al_equal(hn, "ext-bytes-i64-at")) {
    return al_list(int64_t{2}, int64_t{2}, "rt_ext_bytes_i64_at", nullptr);
  } else if (al_equal(hn, "ext-bytes-u64-at")) {
    return al_list(int64_t{2}, int64_t{2}, "rt_ext_bytes_u64_at", nullptr);
  } else if (al_equal(hn, "ext-bytes-slice")) {
    return al_list(int64_t{3}, int64_t{3}, "rt_ext_bytes_slice", nullptr);
  } else if (al_equal(hn, "ext-bytes-to-str")) {
    return al_list(int64_t{3}, int64_t{3}, "rt_ext_bytes_to_str", nullptr);
  } else if (al_equal(hn, "ext-bytes-crc32c")) {
    return al_list(int64_t{4}, int64_t{4}, "rt_ext_bytes_crc32c", nullptr);
  } else if (al_equal(hn, "ext-bytes-eq")) {
    return al_list(int64_t{2}, int64_t{2}, "rt_ext_bytes_eq", nullptr);
  } else if (al_equal(hn, "ext-bytes-eq-str-at")) {
    return al_list(int64_t{3}, int64_t{3}, "rt_ext_bytes_eq_str_at", nullptr);
  } else if (al_equal(hn, "ext-bytes-cmp-str-range")) {
    return al_list(int64_t{4}, int64_t{4}, "rt_ext_bytes_cmp_str_range", nullptr);
  } else if (al_equal(hn, "ext-bytes-f32-dot-at")) {
    return al_list(int64_t{4}, int64_t{4}, "rt_ext_bytes_f32_dot_at", nullptr);
  } else if (al_equal(hn, "ext-bytes-f32-l2-at")) {
    return al_list(int64_t{4}, int64_t{4}, "rt_ext_bytes_f32_l2_at", nullptr);
  } else if (al_equal(hn, "ext-bytes-f32-dot-batch")) {
    return al_list(int64_t{9}, int64_t{9}, "rt_b_ext_bytes_f32_dot_batch", nullptr);
  } else if (al_equal(hn, "ext-bytes-f32-certify-slab")) {
    return al_list(int64_t{5}, int64_t{5}, "rt_b_ext_bytes_f32_certify_slab", nullptr);
  } else if (al_equal(hn, "ext-bytes-f32-beam-search")) {
    return al_list(int64_t{4}, int64_t{4}, "rt_b_ext_bytes_f32_beam_search", nullptr);
  } else {
    return nullptr;
  }
}

/// Returns `(list min-args max-args rt-name cap-or-nil)` for builtins with first byte `< 109` (`_`..`l`), else nil.
[[nodiscard]] AlVal xa_air_l_rt_builtin_lo(auto hn) {
  if (al_equal(hn, "len")) {
    return al_list(int64_t{1}, int64_t{1}, "rt_b_len", nullptr);
  } else if (al_equal(hn, "length")) {
    return al_list(int64_t{1}, int64_t{1}, "rt_b_length", nullptr);
  } else if (al_equal(hn, "at")) {
    return al_list(int64_t{2}, int64_t{2}, "rt_b_at", nullptr);
  } else if (al_equal(hn, "elt")) {
    return al_list(int64_t{2}, int64_t{2}, "rt_b_elt", nullptr);
  } else if (al_equal(hn, "append")) {
    return al_list(int64_t{0}, int64_t{-1}, "rt_b_append", nullptr);
  } else if (al_equal(hn, "assoc")) {
    return al_list(int64_t{2}, int64_t{2}, "rt_b_assoc", nullptr);
  } else if (al_equal(hn, "del")) {
    return al_list(int64_t{2}, int64_t{2}, "rt_b_map_del", nullptr);
  } else if (al_equal(hn, "has")) {
    return al_list(int64_t{2}, int64_t{2}, "rt_b_map_has", nullptr);
  } else if (al_equal(hn, "apply")) {
    return al_list(int64_t{2}, int64_t{-1}, "rt_b_apply", "dyn");
  } else if (al_equal(hn, "funcall")) {
    return al_list(int64_t{1}, int64_t{-1}, "rt_b_funcall", "dyn");
  } else if (al_equal(hn, "char-code")) {
    return al_list(int64_t{1}, int64_t{1}, "rt_b_char_code", nullptr);
  } else if (al_equal(hn, "int")) {
    return al_list(int64_t{1}, int64_t{1}, "rt_b_int", nullptr);
  } else if (al_equal(hn, "f64")) {
    return al_list(int64_t{1}, int64_t{1}, "rt_b_f64", nullptr);
  } else if (al_equal(hn, "f64->int")) {
    return al_list(int64_t{1}, int64_t{1}, "rt_b_f64_to_int", nullptr);
  } else if (al_equal(hn, "f64->str")) {
    return al_list(int64_t{1}, int64_t{1}, "rt_b_f64_to_str", nullptr);
  } else if (al_equal(hn, "f64+")) {
    return al_list(int64_t{2}, int64_t{2}, "rt_b_f64_add", nullptr);
  } else if (al_equal(hn, "f64-")) {
    return al_list(int64_t{2}, int64_t{2}, "rt_b_f64_sub", nullptr);
  } else if (al_equal(hn, "f64*")) {
    return al_list(int64_t{2}, int64_t{2}, "rt_b_f64_mul", nullptr);
  } else if (al_equal(hn, "f64/")) {
    return al_list(int64_t{2}, int64_t{2}, "rt_b_f64_div", nullptr);
  } else if (al_equal(hn, "f64sqrt")) {
    return al_list(int64_t{1}, int64_t{1}, "rt_b_f64_sqrt", nullptr);
  } else if (al_equal(hn, "f64-floor")) {
    return al_list(int64_t{1}, int64_t{1}, "rt_b_f64_floor", nullptr);
  } else if (al_equal(hn, "f64-ceil")) {
    return al_list(int64_t{1}, int64_t{1}, "rt_b_f64_ceil", nullptr);
  } else if (al_equal(hn, "f64-trunc")) {
    return al_list(int64_t{1}, int64_t{1}, "rt_b_f64_trunc", nullptr);
  } else if (al_equal(hn, "f64<")) {
    return al_list(int64_t{2}, int64_t{2}, "rt_b_f64_lt", nullptr);
  } else if (al_equal(hn, "f64>")) {
    return al_list(int64_t{2}, int64_t{2}, "rt_b_f64_gt", nullptr);
  } else if (al_equal(hn, "f64=")) {
    return al_list(int64_t{2}, int64_t{2}, "rt_b_f64_eq", nullptr);
  } else if (al_equal(hn, "format-sexp")) {
    return al_list(int64_t{1}, int64_t{1}, "rt_b_format_sexp", nullptr);
  } else if (al_equal(hn, "ffi-ptr-add")) {
    return al_list(int64_t{2}, int64_t{2}, "rt_ffi_ptr_add", "ffi");
  } else if (al_equal(hn, "ffi-read-bytes")) {
    return al_list(int64_t{2}, int64_t{2}, "rt_ffi_read_bytes", "ffi");
  } else if (al_equal(hn, "ffi-write-bytes")) {
    return al_list(int64_t{3}, int64_t{3}, "rt_ffi_write_bytes", "ffi");
  } else if (al_equal(hn, "ffi-read-str")) {
    return al_list(int64_t{2}, int64_t{2}, "rt_ffi_read_str", "ffi");
  } else if (al_equal(hn, "ffi-read-cstr")) {
    return al_list(int64_t{2}, int64_t{2}, "rt_ffi_read_cstr", "ffi");
  } else if (al_equal(hn, "ffi-read-i64")) {
    return al_list(int64_t{2}, int64_t{2}, "rt_ffi_read_i64", "ffi");
  } else if (al_equal(hn, "ffi-read-i64-fx")) {
    return al_list(int64_t{2}, int64_t{2}, "rt_ffi_read_i64_fx", "ffi");
  } else if (al_equal(hn, "ffi-write-i64")) {
    return al_list(int64_t{3}, int64_t{3}, "rt_ffi_write_i64", "ffi");
  } else if (al_equal(hn, "ffi-read-i32")) {
    return al_list(int64_t{2}, int64_t{2}, "rt_ffi_read_i32", "ffi");
  } else if (al_equal(hn, "ffi-read-u32")) {
    return al_list(int64_t{2}, int64_t{2}, "rt_ffi_read_u32", "ffi");
  } else if (al_equal(hn, "ffi-write-i32")) {
    return al_list(int64_t{3}, int64_t{3}, "rt_ffi_write_i32", "ffi");
  } else if (al_equal(hn, "ffi-read-f64")) {
    return al_list(int64_t{2}, int64_t{2}, "rt_ffi_read_f64", "ffi");
  } else if (al_equal(hn, "ffi-write-f64")) {
    return al_list(int64_t{3}, int64_t{3}, "rt_ffi_write_f64", "ffi");
  } else if (al_equal(hn, "ffi-read-f32")) {
    return al_list(int64_t{2}, int64_t{2}, "rt_ffi_read_f32", "ffi");
  } else if (al_equal(hn, "ffi-write-f32")) {
    return al_list(int64_t{3}, int64_t{3}, "rt_ffi_write_f32", "ffi");
  } else if (al_equal(hn, "ffi-read-u32-be")) {
    return al_list(int64_t{2}, int64_t{2}, "rt_ffi_read_u32_be", "ffi");
  } else if (al_equal(hn, "ffi-write-u32-be")) {
    return al_list(int64_t{3}, int64_t{3}, "rt_ffi_write_u32_be", "ffi");
  } else if (al_equal(hn, "ffi-read-u64-be")) {
    return al_list(int64_t{2}, int64_t{2}, "rt_ffi_read_u64_be", "ffi");
  } else if (al_equal(hn, "ffi-write-u64-be")) {
    return al_list(int64_t{3}, int64_t{3}, "rt_ffi_write_u64_be", "ffi");
  } else if (al_equal(hn, "ffi-alloc-buf")) {
    return al_list(int64_t{1}, int64_t{1}, "rt_ffi_alloc_buf", "ffi");
  } else if (al_equal(hn, "ffi-free-buf")) {
    return al_list(int64_t{2}, int64_t{2}, "rt_ffi_free_buf", "ffi");
  } else if (al_equal(hn, "ffi-state-get")) {
    return al_list(int64_t{0}, int64_t{0}, "rt_ffi_state_get", "ffi");
  } else if (al_equal(hn, "ffi-state-set")) {
    return al_list(int64_t{1}, int64_t{1}, "rt_ffi_state_set", "ffi");
  } else if (al_equal(hn, "ffi-handle-new")) {
    return al_list(int64_t{1}, int64_t{1}, "rt_ffi_handle_new", "ffi");
  } else if (al_equal(hn, "ffi-handle-get")) {
    return al_list(int64_t{1}, int64_t{1}, "rt_ffi_handle_get", "ffi");
  } else if (al_equal(hn, "ffi-handle-set")) {
    return al_list(int64_t{2}, int64_t{2}, "rt_ffi_handle_set", "ffi");
  } else if (al_equal(hn, "ffi-handle-take")) {
    return al_list(int64_t{1}, int64_t{1}, "rt_ffi_handle_take", "ffi");
  } else if (al_equal(hn, "ffi-handle-put")) {
    return al_list(int64_t{2}, int64_t{2}, "rt_ffi_handle_put", "ffi");
  } else if (al_equal(hn, "ffi-handle-poison")) {
    return al_list(int64_t{1}, int64_t{1}, "rt_ffi_handle_poison", "ffi");
  } else if (al_equal(hn, "ffi-handle-free")) {
    return al_list(int64_t{1}, int64_t{1}, "rt_ffi_handle_free", "ffi");
  } else if (al_equal(hn, "ffi-handle-valid-p")) {
    return al_list(int64_t{1}, int64_t{1}, "rt_ffi_handle_valid_p", "ffi");
  } else if (al_equal(hn, "ffi-secret-alloc")) {
    return al_list(int64_t{1}, int64_t{1}, "rt_ffi_secret_alloc", "ffi");
  } else if (al_equal(hn, "ffi-zeroize!")) {
    return al_list(int64_t{2}, int64_t{2}, "rt_ffi_zeroize", "ffi");
  } else if (al_equal(hn, "ffi-read-u8")) {
    return al_list(int64_t{2}, int64_t{2}, "rt_ffi_read_u8", "ffi");
  } else if (al_equal(hn, "ffi-write-u8")) {
    return al_list(int64_t{3}, int64_t{3}, "rt_ffi_write_u8", "ffi");
  } else if (al_equal(hn, "ffi-memcpy")) {
    return al_list(int64_t{3}, int64_t{3}, "rt_ffi_memcpy", "ffi");
  } else if (al_equal(hn, "ffi-memset")) {
    return al_list(int64_t{3}, int64_t{3}, "rt_ffi_memset", "ffi");
  } else if (al_equal(hn, "ffi-find-json-special")) {
    return al_list(int64_t{3}, int64_t{3}, "rt_ffi_find_json_special", "ffi");
  } else if (al_equal(hn, "ffi-skip-json-ws")) {
    return al_list(int64_t{3}, int64_t{3}, "rt_ffi_skip_json_ws", "ffi");
  } else if (al_equal(hn, "ffi-span-eq")) {
    return al_list(int64_t{3}, int64_t{3}, "rt_ffi_span_eq", "ffi");
  } else if (al_equal(hn, "ffi-copy-at")) {
    return al_list(int64_t{5}, int64_t{5}, "rt_ffi_copy_at", "ffi");
  } else if (al_equal(hn, "ffi-scan-copy-json-str")) {
    return al_list(int64_t{6}, int64_t{6}, "rt_ffi_scan_copy_json_str", "ffi");
  } else if (al_equal(hn, "ffi-parse-i64-to")) {
    return al_list(int64_t{5}, int64_t{5}, "rt_ffi_parse_i64_to", "ffi");
  } else if (al_equal(hn, "ffi-parse-f64-to")) {
    return al_list(int64_t{5}, int64_t{5}, "rt_ffi_parse_f64_to", "ffi");
  } else if (al_equal(hn, "ffi-memeq")) {
    return al_list(int64_t{5}, int64_t{5}, "rt_ffi_memeq", "ffi");
  } else if (al_equal(hn, "ffi-read-leb128-to")) {
    return al_list(int64_t{5}, int64_t{5}, "rt_ffi_read_leb128_to", "ffi");
  } else if (al_equal(hn, "ffi-read-zigzag-to")) {
    return al_list(int64_t{5}, int64_t{5}, "rt_ffi_read_zigzag_to", "ffi");
  } else if (al_equal(hn, "ffi-read-zigzag-array")) {
    return al_list(int64_t{5}, int64_t{5}, "rt_ffi_read_zigzag_array", "ffi");
  } else if (al_equal(hn, "ffi-write-leb128")) {
    return al_list(int64_t{4}, int64_t{4}, "rt_ffi_write_leb128", "ffi");
  } else if (al_equal(hn, "ffi-write-zigzag")) {
    return al_list(int64_t{4}, int64_t{4}, "rt_ffi_write_zigzag", "ffi");
  } else if (al_equal(hn, "ffi-write-i64-dec")) {
    return al_list(int64_t{4}, int64_t{4}, "rt_ffi_write_i64_dec", "ffi");
  } else if (al_equal(hn, "ffi-write-zigzag-from")) {
    return al_list(int64_t{5}, int64_t{5}, "rt_ffi_write_zigzag_from", "ffi");
  } else if (al_equal(hn, "ffi-write-zigzag-array")) {
    return al_list(int64_t{5}, int64_t{5}, "rt_ffi_write_zigzag_array", "ffi");
  } else if (al_equal(hn, "ffi-read-f64-vec")) {
    return al_list(int64_t{2}, int64_t{2}, "rt_ffi_read_f64_vec", "ffi");
  } else if (al_equal(hn, "ffi-read-f64-vec-into!")) {
    return al_list(int64_t{3}, int64_t{3}, "rt_ffi_read_f64_vec_into", "ffi");
  } else if (al_equal(hn, "ffi-write-f64-vec")) {
    return al_list(int64_t{3}, int64_t{3}, "rt_ffi_write_f64_vec", "ffi");
  } else if (al_equal(hn, "ffi-read-i64-vec")) {
    return al_list(int64_t{2}, int64_t{2}, "rt_ffi_read_i64_vec", "ffi");
  } else if (al_equal(hn, "ffi-write-i64-vec")) {
    return al_list(int64_t{3}, int64_t{3}, "rt_ffi_write_i64_vec", "ffi");
  } else if (al_equal(hn, "ffi-f64-dot-ptr")) {
    return al_list(int64_t{3}, int64_t{3}, "rt_ffi_f64_dot_ptr", "ffi");
  } else if (al_equal(hn, "ffi-f64-dot-norm-ptr")) {
    return al_list(int64_t{3}, int64_t{3}, "rt_ffi_f64_dot_norm_ptr", "ffi");
  } else if (al_equal(hn, "cli-args")) {
    return al_list(int64_t{0}, int64_t{0}, "rt_b_cli_args", "io");
  } else if (al_equal(hn, "append-file")) {
    return al_list(int64_t{2}, int64_t{2}, "rt_b_append_file", "fs-rw");
  } else if (al_equal(hn, "fd-open")) {
    return al_list(int64_t{3}, int64_t{3}, "rt_b_fd_open", "fs-rw");
  } else if (al_equal(hn, "fd-close")) {
    return al_list(int64_t{1}, int64_t{1}, "rt_b_fd_close", "fs-rw");
  } else if (al_equal(hn, "fd-size")) {
    return al_list(int64_t{1}, int64_t{1}, "rt_b_fd_size", "fs-ro");
  } else if (al_equal(hn, "fd-pread")) {
    return al_list(int64_t{3}, int64_t{3}, "rt_b_fd_pread", "fs-ro");
  } else if (al_equal(hn, "fd-pwrite")) {
    return al_list(int64_t{3}, int64_t{3}, "rt_b_fd_pwrite", "fs-rw");
  } else if (al_equal(hn, "fd-write-append")) {
    return al_list(int64_t{2}, int64_t{2}, "rt_b_fd_write_append", "fs-rw");
  } else if (al_equal(hn, "fd-pread-u8")) {
    return al_list(int64_t{3}, int64_t{3}, "rt_b_fd_pread_u8", "fs-ro");
  } else if (al_equal(hn, "fd-pwrite-u8")) {
    return al_list(int64_t{5}, int64_t{5}, "rt_b_fd_pwrite_u8", "fs-rw");
  } else if (al_equal(hn, "fd-pwrite-u8-slice")) {
    return al_list(int64_t{5}, int64_t{5}, "rt_b_fd_pwrite_u8", "fs-rw");
  } else if (al_equal(hn, "crc32c-u8-vec")) {
    return al_list(int64_t{4}, int64_t{4}, "rt_b_crc32c_u8_vec", nullptr);
  } else if (al_equal(hn, "crc32c-str")) {
    return al_list(int64_t{4}, int64_t{4}, "rt_b_crc32c_str", nullptr);
  } else if (al_equal(hn, "crc32-ieee-u8-vec")) {
    return al_list(int64_t{4}, int64_t{4}, "rt_b_crc32_ieee_u8_vec", nullptr);
  } else if (al_equal(hn, "crc32-ieee-str")) {
    return al_list(int64_t{4}, int64_t{4}, "rt_b_crc32_ieee_str", nullptr);
  } else if (al_equal(hn, "adler32-update")) {
    return al_list(int64_t{4}, int64_t{4}, "rt_b_adler32_update", nullptr);
  } else if (al_equal(hn, "adler32-combine")) {
    return al_list(int64_t{3}, int64_t{3}, "rt_b_adler32_combine", nullptr);
  } else if (al_equal(hn, "fd-fdatasync")) {
    return al_list(int64_t{1}, int64_t{1}, "rt_b_fd_fdatasync", "fs-rw");
  } else if (al_equal(hn, "fd-ftruncate")) {
    return al_list(int64_t{2}, int64_t{2}, "rt_b_fd_ftruncate", "fs-rw");
  } else if (al_equal(hn, "fd-fallocate")) {
    return al_list(int64_t{3}, int64_t{3}, "rt_b_fd_fallocate", "fs-rw");
  } else if (al_equal(hn, "fd-fallocate-keep-size")) {
    return al_list(int64_t{3}, int64_t{3}, "rt_b_fd_fallocate_keep_size", "fs-rw");
  } else if (al_equal(hn, "fd-fsync-dir")) {
    return al_list(int64_t{1}, int64_t{1}, "rt_b_fd_fsync_dir", "fs-rw");
  } else if (al_equal(hn, "fd-flock")) {
    return al_list(int64_t{2}, int64_t{2}, "rt_b_fd_flock", "fs-rw");
  } else if (al_equal(hn, "fd-mmap-ro")) {
    return al_list(int64_t{3}, int64_t{3}, "rt_b_fd_mmap_ro", "fs-ro");
  } else if (al_equal(hn, "fd-munmap")) {
    return al_list(int64_t{1}, int64_t{1}, "rt_b_fd_munmap", "fs-ro");
  } else if (al_equal(hn, "fd-mmap-len")) {
    return al_list(int64_t{1}, int64_t{1}, "rt_b_fd_mmap_len", "fs-ro");
  } else if (al_equal(hn, "fd-mmap-read-u8")) {
    return al_list(int64_t{3}, int64_t{3}, "rt_b_fd_mmap_read_u8", "fs-ro");
  } else if (al_equal(hn, "fd-mmap-read-i64")) {
    return al_list(int64_t{2}, int64_t{2}, "rt_b_fd_mmap_read_i64", "fs-ro");
  } else if (al_equal(hn, "fd-mmap-read-i64-vec")) {
    return al_list(int64_t{3}, int64_t{3}, "rt_b_fd_mmap_read_i64_vec", "fs-ro");
  } else if (al_equal(hn, "fd-mmap-read-f64-vec")) {
    return al_list(int64_t{3}, int64_t{3}, "rt_b_fd_mmap_read_f64_vec", "fs-ro");
  } else if (al_equal(hn, "fd-mmap-read-i32-vec")) {
    return al_list(int64_t{3}, int64_t{3}, "rt_b_fd_mmap_read_i32_vec", "fs-ro");
  } else if (al_equal(hn, "fd-mmap-read-f32-vec")) {
    return al_list(int64_t{3}, int64_t{3}, "rt_b_fd_mmap_read_f32_vec", "fs-ro");
  } else if (al_equal(hn, "bytes-crc32c")) {
    return al_list(int64_t{3}, int64_t{3}, "rt_b_bytes_crc32c", nullptr);
  } else if (al_equal(hn, "bytes-to-i64-vec")) {
    return al_list(int64_t{3}, int64_t{3}, "rt_b_bytes_to_i64_vec", nullptr);
  } else if (al_equal(hn, "bytes-to-f64-vec")) {
    return al_list(int64_t{3}, int64_t{3}, "rt_b_bytes_to_f64_vec", nullptr);
  } else if (al_equal(hn, "bytes-to-i32-vec")) {
    return al_list(int64_t{3}, int64_t{3}, "rt_b_bytes_to_i32_vec", nullptr);
  } else if (al_equal(hn, "bytes-to-f32-vec")) {
    return al_list(int64_t{3}, int64_t{3}, "rt_b_bytes_to_f32_vec", nullptr);
  } else if (al_equal(hn, "bytes-from-tvec")) {
    return al_list(int64_t{3}, int64_t{3}, "rt_b_bytes_from_tvec", nullptr);
  } else if (al_equal(hn, "i32-vec-filter-range")) {
    return al_list(int64_t{5}, int64_t{5}, "rt_b_i32_vec_filter_range", nullptr);
  } else if (al_equal(hn, "f64-vec-filter-sel")) {
    return al_list(int64_t{5}, int64_t{5}, "rt_b_f64_vec_filter_sel", nullptr);
  } else if (al_equal(hn, "i32-vec-hist")) {
    return al_list(int64_t{4}, int64_t{4}, "rt_b_i32_vec_hist", nullptr);
  } else if (al_equal(hn, "f64-vec-scatter-add")) {
    return al_list(int64_t{5}, int64_t{5}, "rt_b_f64_vec_scatter_add", nullptr);
  } else if (al_equal(hn, "i64-vec-radix-part8")) {
    return al_list(int64_t{4}, int64_t{4}, "rt_b_i64_vec_radix_part8", nullptr);
  } else if (al_equal(hn, "i32-vec-pack-cond")) {
    return al_list(int64_t{7}, int64_t{7}, "rt_b_i32_vec_pack_cond", nullptr);
  } else if (al_equal(hn, "i64-vec-count-distinct-sel")) {
    return al_list(int64_t{2}, int64_t{2}, "rt_b_i64_vec_count_distinct_sel", nullptr);
  } else if (al_equal(hn, "i64-vec-hash-sum")) {
    return al_list(int64_t{4}, int64_t{4}, "rt_b_i64_vec_hash_sum", nullptr);
  } else if (al_equal(hn, "f64-vec-mul-add1")) {
    return al_list(int64_t{3}, int64_t{3}, "rt_b_f64_vec_mul_add1", nullptr);
  } else if (al_equal(hn, "f64-vec-scatter-add2")) {
    return al_list(int64_t{6}, int64_t{6}, "rt_b_f64_vec_scatter_add2", nullptr);
  } else if (al_equal(hn, "i32-vec-filter-sel")) {
    return al_list(int64_t{4}, int64_t{4}, "rt_b_i32_vec_filter_sel", nullptr);
  } else if (al_equal(hn, "f64-vec-dot-sel")) {
    return al_list(int64_t{3}, int64_t{3}, "rt_b_f64_vec_dot_sel", nullptr);
  } else if (al_equal(hn, "i32-vec-mask-range")) {
    return al_list(int64_t{5}, int64_t{5}, "rt_b_i32_vec_mask_range", nullptr);
  } else if (al_equal(hn, "f64-vec-mask-filter")) {
    return al_list(int64_t{6}, int64_t{6}, "rt_b_f64_vec_mask_filter", nullptr);
  } else if (al_equal(hn, "f64-vec-mask-dot")) {
    return al_list(int64_t{4}, int64_t{4}, "rt_b_f64_vec_mask_dot", nullptr);
  } else if (al_equal(hn, "__xa_b_f64")) {
    return al_list(int64_t{1}, int64_t{1}, "rt_b_f64", nullptr);
  } else if (al_equal(hn, "__xa_slice_chk")) {
    return al_list(int64_t{3}, int64_t{3}, "rt_slice_chk", nullptr);
  } else if (al_equal(hn, "__xa_str_range_to_str")) {
    return al_list(int64_t{3}, int64_t{3}, "rt_str_range_to_str", nullptr);
  } else if (al_equal(hn, "__xa_str_range_to_sym")) {
    return al_list(int64_t{3}, int64_t{3}, "rt_str_range_to_sym", nullptr);
  } else if (al_equal(hn, "__xa_map_get_str_range")) {
    return al_list(int64_t{4}, int64_t{4}, "rt_map_get_str_range", nullptr);
  } else if (al_equal(hn, "__xa_str_range_eq")) {
    return al_list(int64_t{4}, int64_t{4}, "rt_str_range_eq", nullptr);
  } else {
    return al_or(xa_air_l_rt_builtin_eb(hn), [&]() -> AlVal { return xa_air_l_w13_fp_builtin(hn); });
  }
}

/// Returns `(list min-args max-args rt-name cap-or-nil)` for `mut-bytes-*` builtins, else nil.
// local
[[nodiscard]] AlVal xa_air_l_rt_builtin_mb(auto hn) {
  if (al_equal(hn, "mut-bytes-len")) {
    return al_list(int64_t{1}, int64_t{1}, "rt_mut_bytes_len", nullptr);
  } else if (al_equal(hn, "mut-bytes-u8-at")) {
    return al_list(int64_t{2}, int64_t{2}, "rt_mut_bytes_u8_at", nullptr);
  } else if (al_equal(hn, "mut-bytes-u16-at")) {
    return al_list(int64_t{2}, int64_t{2}, "rt_mut_bytes_u16_at", nullptr);
  } else if (al_equal(hn, "mut-bytes-u32-at")) {
    return al_list(int64_t{2}, int64_t{2}, "rt_mut_bytes_u32_at", nullptr);
  } else if (al_equal(hn, "mut-bytes-i64-at")) {
    return al_list(int64_t{2}, int64_t{2}, "rt_mut_bytes_i64_at", nullptr);
  } else if (al_equal(hn, "mut-bytes-set-u8!")) {
    return al_list(int64_t{3}, int64_t{3}, "rt_mut_bytes_set_u8", nullptr);
  } else if (al_equal(hn, "mut-bytes-set-u16!")) {
    return al_list(int64_t{3}, int64_t{3}, "rt_mut_bytes_set_u16", nullptr);
  } else if (al_equal(hn, "mut-bytes-set-u32!")) {
    return al_list(int64_t{3}, int64_t{3}, "rt_mut_bytes_set_u32", nullptr);
  } else if (al_equal(hn, "mut-bytes-set-i64!")) {
    return al_list(int64_t{3}, int64_t{3}, "rt_mut_bytes_set_i64", nullptr);
  } else if (al_equal(hn, "mut-bytes-fill!")) {
    return al_list(int64_t{4}, int64_t{4}, "rt_mut_bytes_fill", nullptr);
  } else if (al_equal(hn, "mut-bytes-copy-from!")) {
    return al_list(int64_t{5}, int64_t{5}, "rt_mut_bytes_copy_from", nullptr);
  } else if (al_equal(hn, "mut-bytes-swizzle4!")) {
    return al_list(int64_t{6}, int64_t{6}, "rt_mut_bytes_swizzle4", nullptr);
  } else if (al_equal(hn, "mut-bytes-color-conv!")) {
    return al_list(int64_t{9}, int64_t{9}, "rt_mut_bytes_color_conv", nullptr);
  } else if (al_equal(hn, "mut-bytes-png-unfilter-row!")) {
    return al_list(int64_t{9}, int64_t{9}, "rt_mut_bytes_png_unfilter", nullptr);
  } else if (al_equal(hn, "mut-bytes-yuv420-to-rgba!")) {
    return al_list(int64_t{9}, int64_t{9}, "rt_mut_bytes_yuv420_to_rgba", nullptr);
  } else {
    return nullptr;
  }
}

/// Returns `(list min-args max-args rt-name cap-or-nil)` for builtins with first byte in `109..114` (`m`..`r`), else nil.
[[nodiscard]] AlVal xa_air_l_rt_builtin_mid(auto hn) {
  if (al_string_eq_at(hn, int64_t{0}, "mut-bytes-")) {
    return xa_air_l_rt_builtin_mb(hn);
  } else if (al_equal(hn, "nth")) {
    return al_list(int64_t{2}, int64_t{2}, "rt_b_nth", nullptr);
  } else if (al_equal(hn, "put")) {
    return al_list(int64_t{3}, int64_t{3}, "rt_b_put", nullptr);
  } else if (al_equal(hn, "reverse")) {
    return al_list(int64_t{1}, int64_t{1}, "rt_b_reverse", nullptr);
  } else if (al_equal(hn, "member")) {
    return al_list(int64_t{2}, int64_t{2}, "rt_b_member", nullptr);
  } else if (al_equal(hn, "make-map")) {
    return al_list(int64_t{0}, int64_t{0}, "rt_b_make_map", nullptr);
  } else if (al_equal(hn, "map-has")) {
    return al_list(int64_t{2}, int64_t{2}, "rt_b_map_has", nullptr);
  } else if (al_equal(hn, "map-del")) {
    return al_list(int64_t{2}, int64_t{2}, "rt_b_map_del", nullptr);
  } else if (al_equal(hn, "map-len")) {
    return al_list(int64_t{1}, int64_t{1}, "rt_b_map_len", nullptr);
  } else if (al_equal(hn, "map-keys")) {
    return al_list(int64_t{1}, int64_t{1}, "rt_b_map_keys", nullptr);
  } else if (al_equal(hn, "map-from-pairs")) {
    return al_list(int64_t{1}, int64_t{1}, "rt_b_map_from_pairs", nullptr);
  } else if (al_equal(hn, "map-merge")) {
    return al_list(int64_t{2}, int64_t{2}, "rt_b_map_merge", nullptr);
  } else if (al_equal(hn, "map-fold")) {
    return al_list(int64_t{3}, int64_t{3}, "rt_b_map_fold", nullptr);
  } else if (al_equal(hn, "number-to-string")) {
    return al_list(int64_t{1}, int64_t{1}, "rt_b_number_to_string", nullptr);
  } else if (al_equal(hn, "numberp")) {
    return al_list(int64_t{1}, int64_t{1}, "rt_b_numberp", nullptr);
  } else if (al_equal(hn, "parse-lisp")) {
    return al_list(int64_t{1}, int64_t{1}, "rt_b_parse_lisp", nullptr);
  } else if (al_equal(hn, "print")) {
    return al_list(int64_t{0}, int64_t{-1}, "rt_b_print", "io");
  } else if (al_equal(hn, "print-err")) {
    return al_list(int64_t{0}, int64_t{-1}, "rt_b_print_err", "io");
  } else if (al_equal(hn, "read-line")) {
    return al_list(int64_t{0}, int64_t{0}, "rt_b_read_line", "io");
  } else if (al_equal(hn, "proc-spawn")) {
    return al_list(int64_t{1}, int64_t{1}, "rt_b_proc_spawn", "exec");
  } else if (al_equal(hn, "proc-write")) {
    return al_list(int64_t{2}, int64_t{2}, "rt_b_proc_write", "exec");
  } else if (al_equal(hn, "proc-read-line")) {
    return al_list(int64_t{1}, int64_t{1}, "rt_b_proc_read_line", "exec");
  } else if (al_equal(hn, "proc-wait")) {
    return al_list(int64_t{1}, int64_t{1}, "rt_b_proc_wait", "exec");
  } else if (al_equal(hn, "read-file")) {
    return al_list(int64_t{1}, int64_t{1}, "rt_b_read_file", "fs-ro");
  } else {
    return nullptr;
  }
}

/// Returns `(list min-args max-args rt-name cap-or-nil)` for builtins with first byte `>= 115` (`s`..`z`), else nil.
[[nodiscard]] AlVal xa_air_l_rt_builtin_hi(auto hn) {
  if (al_equal(hn, "str")) {
    return al_list(int64_t{1}, int64_t{1}, "rt_b_str", nullptr);
  } else if (al_equal(hn, "sym")) {
    return al_list(int64_t{1}, int64_t{1}, "rt_b_sym", nullptr);
  } else if (al_equal(hn, "sub") || al_equal(hn, "substring")) {
    return al_list(int64_t{3}, int64_t{3}, "rt_b_substring", nullptr);
  } else if (al_equal(hn, "symbol-to-string")) {
    return al_list(int64_t{1}, int64_t{1}, "rt_b_symbol_to_string", nullptr);
  } else if (al_equal(hn, "string-downcase")) {
    return al_list(int64_t{1}, int64_t{1}, "rt_b_string_downcase", nullptr);
  } else if (al_equal(hn, "string-to-symbol")) {
    return al_list(int64_t{1}, int64_t{1}, "rt_b_string_to_symbol", nullptr);
  } else if (al_equal(hn, "string-to-number")) {
    return al_list(int64_t{1}, int64_t{1}, "rt_b_string_to_number", nullptr);
  } else if (al_equal(hn, "string-ref")) {
    return al_list(int64_t{2}, int64_t{2}, "rt_b_string_ref", nullptr);
  } else if (al_equal(hn, "string-find")) {
    return al_list(int64_t{3}, int64_t{3}, "rt_b_string_find", nullptr);
  } else if (al_equal(hn, "string-eq-at")) {
    return al_list(int64_t{3}, int64_t{3}, "rt_b_string_eq_at", nullptr);
  } else if (al_equal(hn, "string-join")) {
    return al_list(int64_t{2}, int64_t{2}, "rt_b_string_join", nullptr);
  } else if (al_equal(hn, "sha256")) {
    return al_list(int64_t{1}, int64_t{1}, "rt_b_sha256", nullptr);
  } else if (al_equal(hn, "sys-argv")) {
    return al_list(int64_t{0}, int64_t{0}, "rt_b_sys_argv", "io");
  } else if (al_equal(hn, "sys-time-ns")) {
    return al_list(int64_t{0}, int64_t{0}, "rt_b_sys_time_ns", "io");
  } else if (al_equal(hn, "sys-wall-seconds")) {
    return al_list(int64_t{0}, int64_t{0}, "rt_b_sys_wall_seconds", "io");
  } else if (al_equal(hn, "sys-random-bytes")) {
    return al_list(int64_t{1}, int64_t{1}, "rt_b_sys_random_bytes", "fs-ro");
  } else if (al_equal(hn, "secret-slot-random")) {
    return al_list(int64_t{1}, int64_t{1}, "rt_b_secret_slot_random", "fs-ro");
  } else if (al_equal(hn, "secret-slot-from-ffi")) {
    return al_list(int64_t{2}, int64_t{2}, "rt_b_secret_slot_from_ffi", "ffi");
  } else if (al_equal(hn, "sys-fd-read-ptr")) {
    return al_list(int64_t{3}, int64_t{3}, "rt_b_sys_fd_read_ptr", "io+ffi");
  } else if (al_equal(hn, "sys-fd-read-exact-ptr")) {
    return al_list(int64_t{3}, int64_t{3}, "rt_b_sys_fd_read_exact_ptr", "io+ffi");
  } else if (al_equal(hn, "sys-fd-write-ptr")) {
    return al_list(int64_t{3}, int64_t{3}, "rt_b_sys_fd_write_ptr", "io+ffi");
  } else if (al_equal(hn, "sys-fd-read-bytes")) {
    return al_list(int64_t{2}, int64_t{2}, "rt_b_sys_fd_read_bytes", "io+fs-ro");
  } else if (al_equal(hn, "sys-fd-write-bytes")) {
    return al_list(int64_t{4}, int64_t{4}, "rt_b_sys_fd_write_bytes", "io+fs-rw");
  } else if (al_equal(hn, "write-file")) {
    return al_list(int64_t{2}, int64_t{2}, "rt_b_write_file", "fs-rw");
  } else if (al_equal(hn, "write-stdout")) {
    return al_list(int64_t{1}, int64_t{1}, "rt_b_write_stdout", "io");
  } else if (al_equal(hn, "xa-try")) {
    return al_list(int64_t{1}, int64_t{1}, "rt_b_xa_try", "try");
  } else if (al_equal(hn, "uring-probe")) {
    return al_list(int64_t{0}, int64_t{0}, "rt_b_uring_probe", "fs-ro");
  } else if (al_equal(hn, "uring-batch-pwrite-sync")) {
    return al_list(int64_t{4}, int64_t{4}, "rt_b_uring_batch_pwrite_sync", "fs-rw");
  } else if (al_equal(hn, "uring-batch-pread-u8")) {
    return al_list(int64_t{3}, int64_t{3}, "rt_b_uring_batch_pread_u8", "fs-ro");
  } else if (al_equal(hn, "uring-open")) {
    return al_list(int64_t{1}, int64_t{1}, "rt_b_uring_open", "fs-ro");
  } else if (al_equal(hn, "uring-close")) {
    return al_list(int64_t{1}, int64_t{1}, "rt_b_uring_close", "fs-ro");
  } else if (al_equal(hn, "uring-ring-pwrite-sync")) {
    return al_list(int64_t{5}, int64_t{5}, "rt_b_uring_ring_pwrite_sync", "fs-rw");
  } else if (al_equal(hn, "uring-ring-pread-u8")) {
    return al_list(int64_t{4}, int64_t{4}, "rt_b_uring_ring_pread_u8", "fs-ro");
  } else {
    return nullptr;
  }
}

/// Returns `(list min-args max-args rt-name cap-or-nil)` or nil, dispatched by first character before general fallback.
[[nodiscard]] AlVal xa_air_l_rt_builtin(auto hn) {
  const auto c0 = al_if((al_is_str(hn) && (al_len(hn) > int64_t{0})), [&]() { return al_at_c<0>(hn); }, [&]() { return int64_t{0}; });
  const auto hit = [&]() -> AlVal {
    if (c0 < int64_t{109}) {
      return xa_air_l_rt_builtin_lo(hn);
    } else if (c0 < int64_t{115}) {
      return xa_air_l_rt_builtin_mid(hn);
    } else {
      return xa_air_l_rt_builtin_hi(hn);
    }
  }();
  if (!al_is_null(hit)) {
    return hit;
  } else {
    const auto bi = xa_builtin_info(hn);
    if (al_is_null(bi)) {
      return nullptr;
    } else {
      const auto ar = al_nth(int64_t{0}, bi);
      const auto rt = al_nth(int64_t{1}, bi);
      const auto rng = xa_builtin_arity_range(hn, ar);
      const auto cap = xa_op_required_cap(hn);
      return al_list(al_head(rng), al_tail(rng), rt, cap);
    }
  }
}

/// Left-fold a variadic arithmetic operator over evaluated SSA operands using binary AIR-H instructions.
[[nodiscard]] AlVal xa_air_l_fold_binop_loop(auto op, auto acc, auto vnames, auto st) {
  if (al_is_null(vnames)) {
    return al_cons(acc, st);
  } else {
    const auto r = xa_air_l_emit1(
      "v",
      "val",
      op,
      al_list(al_list(al_sym("var"), acc), al_list(al_sym("var"), al_head(vnames))),
      st
    );
    return xa_air_l_fold_binop_loop(op, al_head(r), al_tail(vnames), al_tail(r));
  }
}

/// Fold the third and later operands of a direct +, - or * call, tagging each step `(attr vfold t)` so its cold path
/// (rt_add2_fold / rt_sub2_fold / rt_mul2_fold) raises alien-eval's f64-fold diagnostic for a non-f64 operand.
[[nodiscard]] AlVal xa_air_l_fold_arith_loop(auto op, auto acc, auto vnames, auto st) {
  if (al_is_null(vnames)) {
    return al_cons(acc, st);
  } else {
    const auto r = xa_air_l_emit1_attrs(
      "v",
      "val",
      op,
      al_list(al_list(al_sym("var"), acc), al_list(al_sym("var"), al_head(vnames))),
      al_list(al_list("vfold", true)),
      st
    );
    return xa_air_l_fold_arith_loop(op, al_head(r), al_tail(vnames), al_tail(r));
  }
}

/// Left-fold a direct 2+ operand +, - or *: the first binary step is a plain AIR-H op (so (+ 1.5 2) still raises
/// "Expected integer") and every later step continues the fold through xa-air-l-fold-arith-loop.
[[nodiscard]] AlVal xa_air_l_fold_arith(auto op, auto vnames, auto st) {
  const auto r = xa_air_l_emit1(
    "v",
    "val",
    op,
    al_list(
      al_list(al_sym("var"), al_head(vnames)),
      al_list(al_sym("var"), al_head(al_tail(vnames)))
    ),
    st
  );
  return xa_air_l_fold_arith_loop(op, al_head(r), al_tail(al_tail(vnames)), al_tail(r));
}

/// Right-fold reversed evaluated element SSA values into a linked list via `h.cons` instructions.
[[nodiscard]] AlVal xa_air_l_build_list_loop(auto rev_vs, auto tail_v, auto st) {
  if (al_is_null(rev_vs)) {
    return al_cons(tail_v, st);
  } else {
    const auto r = xa_air_l_emit1(
      "p",
      "val",
      "h.cons",
      al_list(al_list(al_sym("var"), al_head(rev_vs)), al_list(al_sym("var"), tail_v)),
      st
    );
    return xa_air_l_build_list_loop(al_tail(rev_vs), al_head(r), al_tail(r));
  }
}

/// Sequentially insert evaluated key/value SSA pairs into a map via `h.map.put` instructions.
[[nodiscard]] AlVal xa_air_l_build_map_loop(auto vs, auto cur_m, auto st) {
  if (al_is_null(vs)) {
    return al_cons(cur_m, st);
  } else {
    const auto k = al_head(vs);
    const auto v = al_nth(int64_t{1}, vs);
    const auto r = xa_air_l_emit1(
      "m",
      "val",
      "h.map.put",
      al_list(
        al_list(al_sym("var"), cur_m),
        al_list(al_sym("var"), k),
        al_list(al_sym("var"), v)
      ),
      st
    );
    return xa_air_l_build_map_loop(al_tail(al_tail(vs)), al_head(r), al_tail(r));
  }
}

/// Validate parallel `let` bindings for syntactic well-formedness and duplicate variable names.
[[nodiscard]] AlVal xa_air_l_check_let_binds(auto bs, auto seen) {
  if (al_is_null(bs)) {
    return xa_air_ok(true);
  } else {
    const auto bn = xa_air_l_let_bind_name(al_head(bs));
    if (al_is_null(bn)) {
      return xa_air_err("air-lower: malformed let binding");
    } else {
      const auto nm = al_head(bn);
      if (al_truthy(xa_sb_has_p(nm, seen))) {
        return xa_air_err(al_cat("air-lower: duplicate let binding ", nm));
      } else {
        return xa_air_l_check_let_binds(al_tail(bs), xa_sb_put(nm, true, seen));
      }
    }
  }
}

/// Validate `mv-let`/`bind` target variable symbols, rejecting non-symbols and duplicates.
[[nodiscard]] AlVal xa_air_l_check_mv_vars(auto vars, auto seen) {
  if (al_is_null(vars)) {
    return xa_air_ok(true);
  } else {
    const auto v = al_head(vars);
    if (!al_is_sym(v)) {
      return xa_air_err("air-lower: mv-let/bind target must be symbol");
    } else {
      const auto nm = xa_air_l_var_sym_str(v);
      if (al_is_null(nm)) {
        return xa_air_err("air-lower: invalid mv-let/bind variable");
      } else if (al_truthy(xa_sb_has_p(nm, seen))) {
        return xa_air_err(al_cat("air-lower: duplicate mv-let/bind variable ", nm));
      } else {
        return xa_air_l_check_mv_vars(al_tail(vars), xa_sb_put(nm, true, seen));
      }
    }
  }
}

/// Resolve an environment entry to its current SSA variable name, dereferencing `(mut key)` slots via state.
[[nodiscard]] AlVal xa_air_l_lookup_var(auto vh, auto st) {
  if (al_is_pair(vh) && al_eq(al_head(vh), al_sym("mut"))) {
    return xa_sb_get_val(al_nth(int64_t{1}, vh), xa_air_l_st_mutvals(st));
  } else {
    return vh;
  }
}

/// Bind a lexical variable in the environment, allocating a threaded `(mut key)` slot when the name is
/// mutated by `__xa_setq`.
[[nodiscard]] AlVal xa_air_l_bind_lex(auto nm, auto ssa_var, auto env, auto st0) {
  const auto st_d = al_if(al_is_null(xa_air_l_st_dbg(st0)), [&]() { return st0; }, [&]() { return xa_dws_l_record_local(st0, nm, ssa_var); });
  const auto st = al_if(al_is_null(xa_air_l_st_fbip(st_d)), [&]() { return st_d; }, [&]() { return xa_air_l_uniq_bind(st_d, nm, ssa_var); });
  const auto sq = xa_air_l_st_setqnames(st);
  if (al_is_null(sq) || al_is_null(xa_sb_has_p(nm, sq))) {
    return al_cons(xa_sb_put(nm, ssa_var, env), st);
  } else {
    const auto mid = xa_air_l_st_mutid(st);
    const auto mkey = al_cat(nm, al_cat("@", al_str(mid)));
    const auto nenv = xa_sb_put(nm, al_list(al_sym("mut"), mkey), env);
    const auto st1 = xa_air_l_st_set_mut(
      st,
      xa_append_fast(xa_air_l_st_mutkeys(st), al_list(mkey)),
      xa_sb_put(mkey, ssa_var, xa_air_l_st_mutvals(st)),
      al_fx_add(mid, int64_t{1})
    );
    return al_cons(nenv, st1);
  }
}

/// Commit all evaluated parallel `let` bindings into the lexical environment and mutable-variable state.
[[nodiscard]] AlVal xa_air_l_bind_parallel_env_st(auto pairs, auto env, auto st) {
  if (al_is_null(pairs)) {
    return al_cons(env, st);
  } else {
    const auto p = al_head(pairs);
    const auto br = xa_air_l_bind_lex(al_head(p), al_tail(p), env, st);
    return xa_air_l_bind_parallel_env_st(al_tail(pairs), al_head(br), al_tail(br));
  }
}

/// Bind `mv-let`/`bind` target variables to produced SSA values, threading mutable slots for `setq`-assigned names.
[[nodiscard]] AlVal xa_air_l_bind_mv_env_st(auto vars, auto vnames, auto env, auto st) {
  if (al_is_null(vars)) {
    return al_cons(env, st);
  } else {
    const auto nm = xa_air_l_var_sym_str(al_head(vars));
    if (al_is_null(nm)) {
      return xa_air_l_bind_mv_env_st(al_tail(vars), al_tail(vnames), env, st);
    } else {
      const auto br = xa_air_l_bind_lex(nm, al_head(vnames), env, st);
      return xa_air_l_bind_mv_env_st(al_tail(vars), al_tail(vnames), al_head(br), al_tail(br));
    }
  }
}

/// Bind a list of `(name . ssa-var)` pairs directly into an immutable lexical environment.
[[nodiscard]] AlVal xa_air_l_bind_parallel_env(auto pairs, auto env) {
  if (al_is_null(pairs)) {
    return env;
  } else {
    const auto p = al_head(pairs);
    return xa_air_l_bind_parallel_env(al_tail(pairs), xa_sb_put(al_head(p), al_tail(p), env));
  }
}

/// Bind target variable symbols to SSA value names directly into an immutable lexical environment.
[[nodiscard]] AlVal xa_air_l_bind_mv_env(auto vars, auto vnames, auto env) {
  if (al_is_null(vars)) {
    return env;
  } else {
    const auto nm = xa_air_l_var_sym_str(al_head(vars));
    if (al_is_null(nm)) {
      return xa_air_l_bind_mv_env(al_tail(vars), al_tail(vnames), env);
    } else {
      return xa_air_l_bind_mv_env(
        al_tail(vars),
        al_tail(vnames),
        xa_sb_put(nm, al_head(vnames), env)
      );
    }
  }
}

/// Collect `(var <ssa>)` branch arguments for an ordered list of active mutable-variable keys.
[[nodiscard]] AlVal xa_air_l_mut_blk_args_keys(auto mkeys, auto mvals, auto acc) {
  if (al_is_null(mkeys)) {
    return al_reverse(acc);
  } else {
    const auto mv = xa_sb_get_val(al_head(mkeys), mvals);
    return xa_air_l_mut_blk_args_keys(
      al_tail(mkeys),
      mvals,
      al_cons(al_list(
        al_sym("var"),
        al_if(al_is_null(mv), [&]() { return ""; }, [&]() { return mv; })
      ), acc)
    );
  }
}

/// Collect implicit branch arguments for all currently active mutable variables in state.
[[nodiscard]] AlVal xa_air_l_mut_blk_args(auto st) {
  const auto mkeys = xa_air_l_st_mutkeys(st);
  if (al_is_null(mkeys)) {
    return nullptr;
  } else {
    return xa_air_l_mut_blk_args_keys(mkeys, xa_air_l_st_mutvals(st), nullptr);
  }
}

/// Rebind active mutable-variable keys to the fresh SSA block parameters of a newly opened block.
[[nodiscard]] AlVal xa_air_l_put_mut_params(auto mkeys, auto mpnames, auto mvals) {
  if (al_is_null(mkeys) || al_is_null(mpnames)) {
    return mvals;
  } else {
    return xa_air_l_put_mut_params(
      al_tail(mkeys),
      al_tail(mpnames),
      xa_sb_put(al_head(mkeys), al_head(mpnames), mvals)
    );
  }
}

/// Open a basic block and append fresh SSA block parameters for all active mutable variables.
[[nodiscard]] AlVal xa_air_l_open_blk_mut(auto bname, auto bparams, auto battrs, auto st) {
  const auto mkeys = xa_air_l_st_mutkeys(st);
  if (al_is_null(mkeys)) {
    return xa_air_l_open_blk(bname, bparams, battrs, st);
  } else {
    const auto vr = xa_air_l_fresh_vals_loop("mv_", xa_list_len(mkeys), st, nullptr);
    const auto mpnames = al_head(vr);
    const auto st1 = al_tail(vr);
    const auto mparams = xa_air_l_params_add_nil_facts(xa_air_l_mk_dst_specs(mpnames, nullptr), nullptr);
    const auto nmvals = xa_air_l_put_mut_params(mkeys, mpnames, xa_air_l_st_mutvals(st1));
    const auto st2 = xa_air_l_st_set_mut(st1, mkeys, nmvals, xa_air_l_st_mutid(st1));
    return xa_air_l_open_blk(bname, xa_append_fast(bparams, mparams), battrs, st2);
  }
}

/// Build an unconditional `jump` terminator forwarding explicit arguments plus all active
/// mutable-variable SSA values.
[[nodiscard]] AlVal xa_air_l_jump_term(auto target, auto arg_vars, auto st) {
  const auto vargs = xa_air_l_map_vars(al_narrow<XaAirLStrList>(arg_vars), {});
  const auto margs = xa_air_l_mut_blk_args(st);
  return xa_air_mk_term(
    "jump",
    al_list(
      al_list(
        al_sym("blk-ref"),
        target,
        al_if(al_is_null(margs), [&]() { return vargs; }, [&]() { return xa_append_fast(vargs, margs); })
      )
    ),
    nullptr,
    nullptr
  );
}

/// Build a conditional `br` terminator forwarding all active mutable-variable SSA values along both branches.
[[nodiscard]] AlVal xa_air_l_br_term(auto cvar, auto t_blk, auto f_blk, auto st) {
  const auto margs = xa_air_l_mut_blk_args(st);
  return xa_air_mk_term(
    "br",
    al_list(
      al_list(al_sym("var"), cvar),
      al_list(al_sym("blk-ref"), t_blk, margs),
      al_list(al_sym("blk-ref"), f_blk, margs)
    ),
    nullptr,
    nullptr
  );
}

/// Carry a known-struct proof (see `xa-air-l-sacc-note`) from SSA value `v` to its refinement `nv`.
[[nodiscard]] AlVal xa_air_l_sacc_copy(auto v, auto nv, auto st) {
  const auto km = xa_air_l_nth_or_nil(xa_air_l_st_fbip(st), int64_t{2});
  const auto hit = al_if(al_is_null(km), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(xa_air_l_sacc_key(v), km); });
  if (al_is_pair(hit)) {
    return xa_air_l_st_set_fbip_at(st, int64_t{2}, xa_sb_put(xa_air_l_sacc_key(nv), hit, km));
  } else {
    return st;
  }
}

/// Emit an `h.refine` flow-sensitive type narrowing instruction at a branch target and rebind the refined variable
/// (the fixnum kind is the bare `fix` fact; every other predicate kind is a `(kind K)` fact). The refinement is the same
/// object, so it inherits the variable's ownership and known-struct facts (`xa-air-l-s1-km-copy`): a raw f64/i64 struct
/// parameter its own body-wrapping guard refines keeps its unchecked, unboxed field reads.
[[nodiscard]] AlVal xa_air_l_apply_refine(auto bname, auto ref_info, auto env, auto st) {
  if ((!al_is_null(ref_info)) && al_equal(bname, al_nth(int64_t{0}, ref_info))) {
    const auto sym = al_nth(int64_t{1}, ref_info);
    const auto orig_v = al_nth(int64_t{2}, ref_info);
    const auto kind = al_nth(int64_t{3}, ref_info);
    const auto rr = xa_air_l_emit1(
      al_cat(sym, "_r"),
      "val",
      "h.refine",
      al_list(
        al_list(al_sym("var"), orig_v),
        al_list(
          al_sym("imm-fact"),
          al_if(al_equal(kind, "fix"), [&]() { return "fix"; }, [&]() { return al_list("kind", kind); })
        )
      ),
      st
    );
    return al_cons(xa_sb_put(sym, al_head(rr), env), xa_air_l_refine_own_copy(
      sym,
      orig_v,
      al_head(rr),
      xa_air_l_s1_km_copy(orig_v, al_head(rr), al_tail(rr))
    ));
  } else {
    return al_cons(env, st);
  }
}

/// Emit `h.check` runtime guards for each non-nil parameter guard slot on a self-tail-call edge so
/// recursive iterations enforce declared scalar parameter types identically to function entry. A descriptor
/// with no single AIR kind (the `int` union) re-enforces through the same member chain function entry uses.
[[nodiscard]] AlVal xa_air_l_apply_pguards_loop(auto vnames, auto pguards, auto st, auto acc) {
  if (al_is_null(vnames) || al_is_null(pguards)) {
    return al_cons(xa_rev_prepend(acc, vnames), st);
  } else if (al_is_null(al_head(pguards))) {
    return xa_air_l_apply_pguards_loop(
      al_tail(vnames),
      al_tail(pguards),
      st,
      al_cons(al_head(vnames), acc)
    );
  } else if (al_is_str(xa_air_l_gk_expand(al_head(pguards)))) {
    const auto r = xa_air_l_emit1(
      "pg",
      "val",
      "h.check",
      al_list(
        al_list(al_sym("imm-kind"), xa_air_l_gk_expand(al_head(pguards))),
        al_list(al_sym("var"), al_head(vnames))
      ),
      st
    );
    return xa_air_l_apply_pguards_loop(
      al_tail(vnames),
      al_tail(pguards),
      al_tail(r),
      al_cons(al_head(r), acc)
    );
  } else {
    const auto r = xa_air_l_emit_one_retguard_nonopt(
      al_head(vnames),
      xa_air_l_gk_expand(al_head(pguards)),
      st
    );
    return xa_air_l_apply_pguards_loop(
      al_tail(vnames),
      al_tail(pguards),
      al_tail(r),
      al_cons(al_head(r), acc)
    );
  }
}

/// Build a plain conditional `br` terminator without mutable-variable block arguments for local guard checks.
[[nodiscard]] AlVal xa_air_l_emit_br_plain(auto cvar, auto t_blk, auto f_blk) {
  return xa_air_mk_term(
    "br",
    al_list(
      al_list(al_sym("var"), cvar),
      al_list(al_sym("blk-ref"), t_blk, nullptr),
      al_list(al_sym("blk-ref"), f_blk, nullptr)
    ),
    nullptr,
    nullptr
  );
}

/// Branch to `bok` iff `v` is a plain tag-5 boxed vector (subtag 104 only, rejecting raw structs 120/152), else `btr`.
/// The vec-family test goes through `h.is`, whose own header read is lowered in H->L (so no AIR-H kind window
/// applies), and the subtag read is taken through an `h.refine (kind vec)` justified by that test, keeping the
/// `-5` offset in bounds for `xa-air-verify-mod` even when `v` still carries a disjoint fact such as `(kind pair)`.
[[nodiscard]] AlVal xa_air_l_emit_plain_vec_guard_br(auto v, auto bok, auto btr, auto st) {
  const auto kr = xa_air_l_emit1(
    "pvk",
    "b1",
    "h.is",
    al_list(al_list(al_sym("imm-kind"), "vec"), al_list(al_sym("var"), v)),
    st
  );
  const auto bh = xa_air_l_fresh_blk("pvh_", al_tail(kr));
  const auto st1 = xa_air_l_close_blk(xa_air_l_emit_br_plain(al_head(kr), al_head(bh), btr), al_tail(bh));
  const auto st2 = xa_air_l_open_blk(al_head(bh), nullptr, nullptr, st1);
  const auto vvr = xa_air_l_emit1(
    "pvv",
    "val",
    "h.refine",
    al_list(al_list(al_sym("var"), v), al_list(al_sym("imm-fact"), al_list("kind", "vec"))),
    st2
  );
  const auto hdr = xa_air_l_emit1(
    "pvhd",
    "i64",
    "l.load",
    al_list(
      al_list(al_sym("imm-type"), "i64"),
      al_list(al_sym("var"), al_head(vvr)),
      al_list(al_sym("imm-i"), int64_t{-5})
    ),
    al_tail(vvr)
  );
  const auto subr = xa_air_l_emit1(
    "pvsb",
    "i64",
    "l.and",
    al_list(al_list(al_sym("var"), al_head(hdr)), al_list(al_sym("imm-i"), int64_t{248})),
    al_tail(hdr)
  );
  const auto i104 = xa_air_l_emit1(
    "pv104",
    "b1",
    "l.eq",
    al_list(al_list(al_sym("var"), al_head(subr)), al_list(al_sym("imm-i"), int64_t{104})),
    al_tail(subr)
  );
  return xa_air_l_close_blk(xa_air_l_emit_br_plain(al_head(i104), bok, btr), al_tail(i104));
}

/// Mint a guard's success block, reusing the caller's block when a union member supplies one.
[[nodiscard]] AlVal xa_air_l_guard_ok_blk(auto pfx, auto bok0, auto st) {
  if (al_is_null(bok0)) {
    return xa_air_l_fresh_blk(pfx, st);
  } else {
    return al_cons(bok0, st);
  }
}

/// Mint a guard's failure block: the caller's next-member block for a union member, else a private trap block.
[[nodiscard]] AlVal xa_air_l_guard_fail_blk(auto pfx, auto bfail, auto st) {
  if (al_is_null(bfail)) {
    return xa_air_l_fresh_blk(pfx, st);
  } else {
    return al_cons(bfail, st);
  }
}

/// Close a guard emitted in trapping mode by raising `Type error` on the cold failure block and opening the
/// success block; a union member (non-nil `bfail`) leaves both blocks to the chain that owns them.
[[nodiscard]] AlVal xa_air_l_finish_guard_blks(auto bok, auto btr, auto bfail, auto st) {
  if (al_is_null(bfail)) {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_air_l_open_blk(btr, nullptr, al_list("cold"), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_air_l_close_blk(
      xa_air_mk_term("trap", al_list(al_list(al_sym("imm-sym"), "type")), nullptr, nullptr),
      _x_th_2
    );
    return xa_air_l_open_blk(bok, nullptr, nullptr, _x_th_3);
  } else {
    return st;
  }
}

/// Emit a runtime return guard validating a `(tuple ...)` plain boxed vector (subtag 104) of exact length `n`.
/// `bok0`/`bfail` are nil for a standalone guard (own success block, trap on failure) and name the chain's
/// blocks when this is one member of a `(or ...)` union guard.
[[nodiscard]] AlVal xa_air_l_emit_tup_retguard(auto v, auto n, auto bok0, auto bfail, auto st) {
  const auto bl = xa_air_l_fresh_blk("tgl_", st);
  const auto okr = xa_air_l_guard_ok_blk("tgok_", bok0, al_tail(bl));
  const auto trr = xa_air_l_guard_fail_blk("tgtr_", bfail, al_tail(okr));
  const auto bok = al_head(okr);
  const auto btr = al_head(trr);
  if (al_is_null(n)) {
    [[maybe_unused]] const auto _x_th_1 = xa_air_l_emit_plain_vec_guard_br(v, bok, btr, al_tail(trr));
    [[maybe_unused]] const auto _x_th_2 = xa_air_l_finish_guard_blks(bok, btr, bfail, _x_th_1);
    return al_cons(v, _x_th_2);
  } else {
    const auto st1 = xa_air_l_emit_plain_vec_guard_br(v, al_head(bl), btr, al_tail(trr));
    const auto st2 = xa_air_l_open_blk(al_head(bl), nullptr, nullptr, st1);
    const auto vvr = xa_air_l_emit1(
      "tgv",
      "val",
      "h.refine",
      al_list(al_list(al_sym("var"), v), al_list(al_sym("imm-fact"), al_list("kind", "vec"))),
      st2
    );
    const auto lnr = xa_air_l_emit1(
      "tgln",
      "i64",
      "l.load",
      al_list(
        al_list(al_sym("imm-type"), "i64"),
        al_list(al_sym("var"), al_head(vvr)),
        al_list(al_sym("imm-i"), int64_t{3})
      ),
      al_tail(vvr)
    );
    const auto lck = xa_air_l_emit1(
      "tglk",
      "b1",
      "l.eq",
      al_list(al_list(al_sym("var"), al_head(lnr)), al_list(al_sym("imm-i"), n)),
      al_tail(lnr)
    );
    [[maybe_unused]] const auto _x_th_1 = xa_air_l_close_blk(xa_air_l_emit_br_plain(al_head(lck), bok, btr), al_tail(lck));
    [[maybe_unused]] const auto _x_th_2 = xa_air_l_finish_guard_blks(bok, btr, bfail, _x_th_1);
    return al_cons(al_head(vvr), _x_th_2);
  }
}

/// Emit a runtime return guard validating a Wave-T9B length-indexed typed vector (`f64-vec` .. `u8-vec`) of
/// exact length `n`: the AIR kind test, then the element count the header stores at +3. The count load runs on
/// the refined value, so its offset stays inside that kind's layout window for `xa-air-verify-mod`.
/// `bok0`/`bfail` are nil for a standalone guard and name the chain's blocks inside a `(or ...)` union guard.
[[nodiscard]] AlVal xa_air_l_emit_tvec_retguard(auto v, auto kind, auto n, auto bok0, auto bfail, auto st) {
  const auto bl = xa_air_l_fresh_blk("tvl_", st);
  const auto okr = xa_air_l_guard_ok_blk("tvok_", bok0, al_tail(bl));
  const auto trr = xa_air_l_guard_fail_blk("tvtr_", bfail, al_tail(okr));
  const auto bok = al_head(okr);
  const auto btr = al_head(trr);
  const auto kr = xa_air_l_emit1(
    "tvk",
    "b1",
    "h.is",
    al_list(al_list(al_sym("imm-kind"), kind), al_list(al_sym("var"), v)),
    al_tail(trr)
  );
  const auto st1 = xa_air_l_close_blk(xa_air_l_emit_br_plain(al_head(kr), al_head(bl), btr), al_tail(kr));
  const auto st2 = xa_air_l_open_blk(al_head(bl), nullptr, nullptr, st1);
  const auto vvr = xa_air_l_emit1(
    "tvv",
    "val",
    "h.refine",
    al_list(al_list(al_sym("var"), v), al_list(al_sym("imm-fact"), al_list("kind", kind))),
    st2
  );
  const auto lnr = xa_air_l_emit1(
    "tvln",
    "i64",
    "l.load",
    al_list(
      al_list(al_sym("imm-type"), "i64"),
      al_list(al_sym("var"), al_head(vvr)),
      al_list(al_sym("imm-i"), int64_t{3})
    ),
    al_tail(vvr)
  );
  const auto lck = xa_air_l_emit1(
    "tvlk",
    "b1",
    "l.eq",
    al_list(al_list(al_sym("var"), al_head(lnr)), al_list(al_sym("imm-i"), n)),
    al_tail(lnr)
  );
  [[maybe_unused]] const auto _x_th_1 = xa_air_l_close_blk(xa_air_l_emit_br_plain(al_head(lck), bok, btr), al_tail(lck));
  [[maybe_unused]] const auto _x_th_2 = xa_air_l_finish_guard_blks(bok, btr, bfail, _x_th_1);
  return al_cons(al_head(vvr), _x_th_2);
}

/// Emit a runtime guard validating an ADT value: a plain boxed vector whose slot-0 fixnum tag lies in
/// `[base, base + nvars)`. Returns the `vec`-refined value so field reads inside the guarded region stay in bounds.
[[nodiscard]] AlVal xa_air_l_emit_adt_retguard(auto v, auto base, auto nvars, auto bok0, auto bfail, auto st) {
  const auto bl = xa_air_l_fresh_blk("agl_", st);
  const auto bt = xa_air_l_fresh_blk("agt_", al_tail(bl));
  const auto blo = xa_air_l_fresh_blk("aglo_", al_tail(bt));
  const auto bhi = xa_air_l_fresh_blk("aghi_", al_tail(blo));
  const auto okr = xa_air_l_guard_ok_blk("agok_", bok0, al_tail(bhi));
  const auto trr = xa_air_l_guard_fail_blk("agtr_", bfail, al_tail(okr));
  const auto bok = al_head(okr);
  const auto btr = al_head(trr);
  const auto st1 = xa_air_l_emit_plain_vec_guard_br(v, al_head(bl), btr, al_tail(trr));
  const auto st2 = xa_air_l_open_blk(al_head(bl), nullptr, nullptr, st1);
  const auto vvr = xa_air_l_emit1(
    "agv",
    "val",
    "h.refine",
    al_list(al_list(al_sym("var"), v), al_list(al_sym("imm-fact"), al_list("kind", "vec"))),
    st2
  );
  const auto lnr = xa_air_l_emit1(
    "agln",
    "i64",
    "l.load",
    al_list(
      al_list(al_sym("imm-type"), "i64"),
      al_list(al_sym("var"), al_head(vvr)),
      al_list(al_sym("imm-i"), int64_t{3})
    ),
    al_tail(vvr)
  );
  const auto lck = xa_air_l_emit1(
    "aglk",
    "b1",
    "l.ge",
    al_list(al_list(al_sym("var"), al_head(lnr)), al_list(al_sym("imm-i"), int64_t{1})),
    al_tail(lnr)
  );
  const auto st3 = xa_air_l_close_blk(xa_air_l_emit_br_plain(al_head(lck), al_head(bt), btr), al_tail(lck));
  const auto st4 = xa_air_l_open_blk(al_head(bt), nullptr, nullptr, st3);
  const auto t0r = xa_air_l_emit1(
    "agtg",
    "val",
    "l.load",
    al_list(
      al_list(al_sym("imm-type"), "val"),
      al_list(al_sym("var"), al_head(vvr)),
      al_list(al_sym("imm-i"), int64_t{11})
    ),
    st4
  );
  const auto fkr = xa_air_l_emit1(
    "agfk",
    "b1",
    "h.is",
    al_list(al_list(al_sym("imm-kind"), "fix"), al_list(al_sym("var"), al_head(t0r))),
    al_tail(t0r)
  );
  const auto st5 = xa_air_l_close_blk(
    xa_air_l_emit_br_plain(al_head(fkr), al_head(blo), btr),
    al_tail(fkr)
  );
  const auto st6 = xa_air_l_open_blk(al_head(blo), nullptr, nullptr, st5);
  const auto tfr = xa_air_l_emit1(
    "agtf",
    "val",
    "h.refine",
    al_list(al_list(al_sym("var"), al_head(t0r)), al_list(al_sym("imm-fact"), "fix")),
    st6
  );
  const auto cbr = xa_air_l_emit_int(base, al_tail(tfr));
  const auto g1r = xa_air_l_emit1(
    "agg1",
    "b1",
    "h.fx.ge",
    al_list(al_list(al_sym("var"), al_head(tfr)), al_list(al_sym("var"), al_head(cbr))),
    al_tail(cbr)
  );
  const auto st7 = xa_air_l_close_blk(
    xa_air_l_emit_br_plain(al_head(g1r), al_head(bhi), btr),
    al_tail(g1r)
  );
  const auto st8 = xa_air_l_open_blk(al_head(bhi), nullptr, nullptr, st7);
  const auto cer = xa_air_l_emit_int(al_fx_add(base, nvars), st8);
  const auto g2r = xa_air_l_emit1(
    "agg2",
    "b1",
    "h.fx.lt",
    al_list(al_list(al_sym("var"), al_head(tfr)), al_list(al_sym("var"), al_head(cer))),
    al_tail(cer)
  );
  [[maybe_unused]] const auto _x_th_1 = xa_air_l_close_blk(xa_air_l_emit_br_plain(al_head(g2r), bok, btr), al_tail(g2r));
  [[maybe_unused]] const auto _x_th_2 = xa_air_l_finish_guard_blks(bok, btr, bfail, _x_th_1);
  return al_cons(al_head(vvr), _x_th_2);
}

/// Emit a runtime guard validating a boxed (`struct`) or raw (`raw-f64-struct` / `raw-i64-struct`) struct value:
/// its kind, its exact field count, and its slot-0 tag symbol. The field reads go through an `h.refine` justified
/// by the kind test just branched on, so the header and slot offsets stay in bounds for `xa-air-verify-mod` even
/// when `v` still carries a disjoint fact such as `(kind pair)` (a union member sees exactly that).
[[nodiscard]] AlVal xa_air_l_emit_struct_retguard(auto v, auto gk, auto bok0, auto bfail, auto st) {
  const auto is_boxed = al_eq(al_head(gk), al_sym("struct"));
  const auto kstr = [&]() -> AlVal {
    if (al_eq(al_head(gk), al_sym("raw-f64-struct"))) {
      return "raw-f64-struct";
    } else if (al_eq(al_head(gk), al_sym("raw-i64-struct"))) {
      return "raw-i64-struct";
    } else {
      return "vec";
    }
  }();
  const auto nf = al_nth(int64_t{1}, gk);
  const auto tsym_str = al_nth(int64_t{2}, gk);
  const auto bl = xa_air_l_fresh_blk("sgl_", st);
  const auto bt = xa_air_l_fresh_blk("sgt_", al_tail(bl));
  const auto okr = xa_air_l_guard_ok_blk("sgok_", bok0, al_tail(bt));
  const auto trr = xa_air_l_guard_fail_blk("sgtr_", bfail, al_tail(okr));
  const auto bok = al_head(okr);
  const auto btr = al_head(trr);
  const auto st1 = [&]() -> AlVal {
    if (al_truthy(is_boxed)) {
      return xa_air_l_emit_plain_vec_guard_br(v, al_head(bl), btr, al_tail(trr));
    } else {
      const auto kr = xa_air_l_emit1(
        "sgk",
        "b1",
        "h.is",
        al_list(al_list(al_sym("imm-kind"), kstr), al_list(al_sym("var"), v)),
        al_tail(trr)
      );
      return xa_air_l_close_blk(xa_air_l_emit_br_plain(al_head(kr), al_head(bl), btr), al_tail(kr));
    }
  }();
  const auto st2 = xa_air_l_open_blk(al_head(bl), nullptr, nullptr, st1);
  const auto vvr = xa_air_l_emit1(
    "sgv",
    "val",
    "h.refine",
    al_list(al_list(al_sym("var"), v), al_list(al_sym("imm-fact"), al_list("kind", kstr))),
    st2
  );
  const auto sv = al_head(vvr);
  const auto raw_p = (!(al_eq(al_head(gk), al_sym("struct"))));
  const auto lck = [&]() -> AlVal {
    if (al_truthy(raw_p)) {
      const auto hdr = xa_air_l_emit1(
        "sghd",
        "i64",
        "l.load",
        al_list(
          al_list(al_sym("imm-type"), "i64"),
          al_list(al_sym("var"), sv),
          al_list(al_sym("imm-i"), int64_t{-5})
        ),
        al_tail(vvr)
      );
      const auto szr = xa_air_l_emit1(
        "sgsz",
        "i64",
        "l.shr",
        al_list(al_list(al_sym("var"), al_head(hdr)), al_list(al_sym("imm-i"), int64_t{8})),
        al_tail(hdr)
      );
      return xa_air_l_emit1(
        "sglk",
        "b1",
        "l.eq",
        al_list(
          al_list(al_sym("var"), al_head(szr)),
          al_list(al_sym("imm-i"), al_fx_mul(int64_t{8}, al_fx_add(nf, int64_t{2})))
        ),
        al_tail(szr)
      );
    } else {
      const auto lnr = xa_air_l_emit1(
        "sgln",
        "i64",
        "l.load",
        al_list(
          al_list(al_sym("imm-type"), "i64"),
          al_list(al_sym("var"), sv),
          al_list(al_sym("imm-i"), int64_t{3})
        ),
        al_tail(vvr)
      );
      return xa_air_l_emit1(
        "sglk",
        "b1",
        "l.eq",
        al_list(
          al_list(al_sym("var"), al_head(lnr)),
          al_list(al_sym("imm-i"), al_fx_add(nf, int64_t{1}))
        ),
        al_tail(lnr)
      );
    }
  }();
  const auto st3 = xa_air_l_close_blk(xa_air_l_emit_br_plain(al_head(lck), al_head(bt), btr), al_tail(lck));
  const auto st4 = xa_air_l_open_blk(al_head(bt), nullptr, nullptr, st3);
  const auto t0r = xa_air_l_emit1(
    "sgt0",
    "val",
    "l.load",
    al_list(
      al_list(al_sym("imm-type"), "val"),
      al_list(al_sym("var"), sv),
      al_list(al_sym("imm-i"), (al_truthy(raw_p) ? int64_t{3} : int64_t{11}))
    ),
    st4
  );
  const auto tgr = xa_air_l_quote_eval(al_sym(tsym_str), al_tail(t0r));
  const auto tck = xa_air_l_emit1(
    "sgtk",
    "b1",
    "h.eq",
    al_list(al_list(al_sym("var"), al_head(t0r)), al_list(al_sym("var"), al_head(tgr))),
    al_tail(tgr)
  );
  [[maybe_unused]] const auto _x_th_1 = xa_air_l_close_blk(xa_air_l_emit_br_plain(al_head(tck), bok, btr), al_tail(tck));
  [[maybe_unused]] const auto _x_th_2 = xa_air_l_finish_guard_blks(bok, btr, bfail, _x_th_1);
  return al_cons(sv, _x_th_2);
}

/// Emit one non-optional return-type guard (scalar `h.check`, boxed/raw struct, ADT, `pvec`, `tup`, or `(or ...)`
/// union) on `v`; a nested `(opt ...)` descriptor goes back through the nullable wrapper.
[[nodiscard]] AlVal xa_air_l_emit_one_retguard_nonopt(auto v, auto gk0, auto st) {
  const auto gk = xa_air_l_gk_expand(gk0);
  if (al_is_str(gk)) {
    return xa_air_l_emit1(
      "rg",
      "val",
      "h.check",
      al_list(al_list(al_sym("imm-kind"), gk), al_list(al_sym("var"), v)),
      st
    );
  } else if (al_truthy(xa_air_l_gk_or_p(gk))) {
    return xa_air_l_emit_or_retguard(v, al_tail(gk), st);
  } else if (al_is_pair(gk) && al_eq(al_head(gk), al_sym("opt"))) {
    return xa_air_l_emit_one_retguard(v, gk, st);
  } else if (al_is_pair(gk) && al_eq(al_head(gk), al_sym("adt"))) {
    return xa_air_l_emit_adt_retguard(
      v,
      al_nth(int64_t{1}, gk),
      al_nth(int64_t{2}, gk),
      nullptr,
      nullptr,
      st
    );
  } else if (al_is_pair(gk) &&
    (al_eq(al_head(gk), al_sym("struct")) ||
      al_eq(al_head(gk), al_sym("raw-f64-struct")) ||
      al_eq(al_head(gk), al_sym("raw-i64-struct")))) {
    return xa_air_l_emit_struct_retguard(v, gk, nullptr, nullptr, st);
  } else if (al_is_pair(gk) && al_eq(al_head(gk), al_sym("pvec"))) {
    return xa_air_l_emit_pvec_retguard(v, nullptr, nullptr, st);
  } else if (al_is_pair(gk) && al_eq(al_head(gk), al_sym("tup"))) {
    return xa_air_l_emit_tup_retguard(v, al_nth(int64_t{1}, gk), nullptr, nullptr, st);
  } else if (al_truthy(xa_air_l_gk_tvec_p(gk))) {
    return xa_air_l_emit_tvec_retguard(
      v,
      al_nth(int64_t{1}, gk),
      al_nth(int64_t{2}, gk),
      nullptr,
      nullptr,
      st
    );
  } else if (al_truthy(xa_air_l_gk_symlit_p(gk))) {
    return xa_air_l_emit_symlit_retguard(v, al_nth(int64_t{1}, gk), nullptr, nullptr, st);
  } else if (al_truthy(xa_air_l_gk_rec_p(gk))) {
    return xa_air_l_emit_rec_retguard(v, al_nth(int64_t{2}, gk), nullptr, nullptr, st);
  } else {
    return al_cons(v, st);
  }
}

/// True for a Wave-T12 singleton symbol guard descriptor `(symlit "<name>")`. Carrying it as a first-class return
/// guard (not a body-wrapping `let`) keeps self and same-guard tail calls in tail position.
[[nodiscard]] AlVal xa_air_l_gk_symlit_p(auto gk) {
  return (al_is_pair(gk) &&
    al_eq(al_head(gk), al_sym("symlit")) &&
    al_is_pair(al_tail(gk)) &&
    al_is_str(al_nth(int64_t{1}, gk)));
}

/// Emit a singleton symbol guard: `v` must be `eq` to the interned symbol `nm`, so a wrong symbol and every
/// non-symbol fail. `bok0`/`bfail` are nil for a standalone trapping guard and name the chain's blocks when this
/// is one member of a `(or ...)` union guard.
[[nodiscard]] AlVal xa_air_l_emit_symlit_retguard(auto v, auto nm, auto bok0, auto bfail, auto st) {
  const auto okr = xa_air_l_guard_ok_blk("ylok_", bok0, st);
  const auto trr = xa_air_l_guard_fail_blk("yltr_", bfail, al_tail(okr));
  const auto bok = al_head(okr);
  const auto btr = al_head(trr);
  const auto sr = xa_air_l_emit_sym(nm, al_tail(trr));
  const auto ck = xa_air_l_emit1(
    "ylk",
    "b1",
    "h.eq",
    al_list(al_list(al_sym("var"), v), al_list(al_sym("var"), al_head(sr))),
    al_tail(sr)
  );
  [[maybe_unused]] const auto _x_th_1 = xa_air_l_close_blk(xa_air_l_emit_br_plain(al_head(ck), bok, btr), al_tail(ck));
  [[maybe_unused]] const auto _x_th_2 = xa_air_l_finish_guard_blks(bok, btr, bfail, _x_th_1);
  return al_cons(v, _x_th_2);
}

/// True for a Wave-T15 record guard descriptor `(rec "<canon>" "<predicate>")`. Equality of two descriptors compares
/// the full canonical shape, so a self or same-record tail call stays a direct tail call.
[[nodiscard]] AlVal xa_air_l_gk_rec_p(auto gk) {
  return (al_is_pair(gk) &&
    al_eq(al_head(gk), al_sym("rec")) &&
    al_is_pair(al_tail(gk)) &&
    al_is_str(al_nth(int64_t{1}, gk)) &&
    al_is_pair(al_tail(al_tail(gk))) &&
    al_is_str(al_nth(int64_t{2}, gk)));
}

/// Emit a record guard: one call to the unit's pure predicate `pname`, which tests `mapp`, the declared keys and
/// field values and closed-record exactness; a nil answer fails. `bok0`/`bfail` are nil for a standalone trapping
/// guard and name the chain's blocks inside a `(or ...)` / `(opt ...)` guard.
[[nodiscard]] AlVal xa_air_l_emit_rec_retguard(auto v, auto pname, auto bok0, auto bfail, auto st) {
  const auto okr = xa_air_l_guard_ok_blk("rcok_", bok0, st);
  const auto trr = xa_air_l_guard_fail_blk("rctr_", bfail, al_tail(okr));
  const auto bok = al_head(okr);
  const auto btr = al_head(trr);
  const auto cr = xa_air_l_emit1(
    "rcc",
    "val",
    "call",
    al_list(al_list(al_sym("imm-sym"), pname), al_list(al_sym("var"), v)),
    al_tail(trr)
  );
  const auto nr = xa_air_l_emit1(
    "rcn",
    "b1",
    "h.null?",
    al_list(al_list(al_sym("var"), al_head(cr))),
    al_tail(cr)
  );
  [[maybe_unused]] const auto _x_th_1 = xa_air_l_close_blk(xa_air_l_emit_br_plain(al_head(nr), btr, bok), al_tail(nr));
  [[maybe_unused]] const auto _x_th_2 = xa_air_l_finish_guard_blks(bok, btr, bfail, _x_th_1);
  return al_cons(v, _x_th_2);
}

/// True for a union guard descriptor `(cons 'or members)`: the value must satisfy at least one member.
[[nodiscard]] AlVal xa_air_l_gk_or_p(auto gk) {
  return (al_is_pair(gk) && al_eq(al_head(gk), al_sym("or")));
}

/// True for the `int` guard descriptor (spelled `int` or `integer` in source): the Alien integer type, whose
/// values are the 61-bit tagged fixnums and the heap BigInts alike, never an `f64`. It is kept as a descriptor
/// string rather than an AIR kind because no single header kind covers both representations, so the closed-world
/// analysis can still reason about it while `xa-air-l-gk-expand` turns it into a test at every emission site.
[[nodiscard]] AlVal xa_air_l_gk_int_p(auto gk) {
  return (al_is_str(gk) && (al_equal(gk, "int") || al_equal(gk, "integer")));
}

/// Expand a scalar guard descriptor into one an emitter can lower directly: `int` becomes the `(or fix bigint)`
/// union matching `integerp` (a BigInt argument must never trap), `num` the `number` kind matching `numberp`
/// (fixnum, BigInt or `f64`), and every other descriptor passes through untouched. Both expansions use only
/// kinds `h.is` already lowers, so x86-64 and AArch64, `-O1` and `-O2` enforce the identical test.
[[nodiscard]] AlVal xa_air_l_gk_expand(auto gk) {
  if (al_truthy(xa_air_l_gk_int_p(gk))) {
    return al_list(al_sym("or"), "fix", "bigint");
  } else if (al_is_str(gk) && al_equal(gk, "num")) {
    return "number";
  } else {
    return gk;
  }
}

/// True for the kinds the `int` guard accepts: a tagged fixnum, a heap BigInt, or the union `"int"` (never `f64`).
[[nodiscard]] AlVal xa_air_l_int_kind_p(auto k) {
  return (al_equal(k, "fix") || al_equal(k, "bigint") || al_equal(k, "int"));
}

/// True for the head symbol of a composite guard descriptor, so a descriptor carried as the cdr of a dotted
/// `(cons 'opt inner)` is recognized as the whole inner descriptor and never read as a one-element list.
[[nodiscard]] AlVal xa_air_l_gk_head_p(auto h) {
  return (al_eq(h, al_sym("or")) ||
    al_eq(h, al_sym("opt")) ||
    al_eq(h, al_sym("pvec")) ||
    al_eq(h, al_sym("tup")) ||
    al_eq(h, al_sym("adt")) ||
    al_eq(h, al_sym("tvec")) ||
    al_eq(h, al_sym("symlit")) ||
    al_eq(h, al_sym("rec")) ||
    al_eq(h, al_sym("struct")) ||
    al_eq(h, al_sym("raw-f64-struct")) ||
    al_eq(h, al_sym("raw-i64-struct")));
}

/// Inner descriptor of a nullable guard descriptor, accepting the canonical `(list 'opt inner)` spelling and the
/// dotted `(cons 'opt inner)` one a normalized `(? T)` type carries.
[[nodiscard]] AlVal xa_air_l_gk_opt_inner(auto gk) {
  const auto d = al_tail(gk);
  if (!al_is_pair(d)) {
    return d;
  } else if (al_truthy(xa_air_l_gk_head_p(al_head(d)))) {
    return d;
  } else if (al_is_null(al_tail(d))) {
    return al_head(d);
  } else {
    return d;
  }
}

/// True for an AIR kind name `h.is` can test (exactly the names `xa-air-h2l-kind-spec` lowers); an unknown name
/// would lower to a constant-false test, so a guard naming one is elided instead of rejecting every value.
[[nodiscard]] AlVal xa_air_l_kind_testable_p(auto k) {
  return (al_is_str(k) && (!al_is_null(xa_air_h2l_kind_spec(k))));
}

/// Emit an unconditional jump to `blk`, used when a guard descriptor carries no runtime check.
[[nodiscard]] AlVal xa_air_l_emit_guard_jump(auto v, auto blk, auto st) {
  return al_cons(v, xa_air_l_close_blk(
    xa_air_mk_term(
      "jump",
      al_list(al_list(al_sym("blk-ref"), blk, nullptr)),
      nullptr,
      nullptr
    ),
    st
  ));
}

/// Emit a scalar kind test on `v` branching to `bok` or `bfail` (the non-trapping `h.is` form of `h.check`).
[[nodiscard]] AlVal xa_air_l_emit_kind_test_br(auto v, auto k, auto bok, auto bfail, auto st) {
  if (al_is_null(xa_air_l_kind_testable_p(k))) {
    return xa_air_l_emit_guard_jump(v, bok, st);
  } else {
    const auto kr = xa_air_l_emit1(
      "mgk",
      "b1",
      "h.is",
      al_list(al_list(al_sym("imm-kind"), k), al_list(al_sym("var"), v)),
      st
    );
    return al_cons(v, xa_air_l_close_blk(xa_air_l_emit_br_plain(al_head(kr), bok, bfail), al_tail(kr)));
  }
}

/// Emit a nullable guard test: `nil` short-circuits to `bok`, any other value must satisfy `inner`.
[[nodiscard]] AlVal xa_air_l_emit_opt_test_br(auto v, auto inner, auto bok, auto bfail, auto st) {
  const auto knil = xa_air_l_emit1("ogn", "b1", "h.null?", al_list(al_list(al_sym("var"), v)), st);
  const auto bchk = xa_air_l_fresh_blk("ogc_", al_tail(knil));
  const auto st1 = xa_air_l_close_blk(
    xa_air_l_emit_br_plain(al_head(knil), bok, al_head(bchk)),
    al_tail(bchk)
  );
  return xa_air_l_emit_guard_test_br(
    v,
    inner,
    bok,
    bfail,
    xa_air_l_open_blk(al_head(bchk), nullptr, nullptr, st1)
  );
}

/// Emit one guard descriptor as a test on `v` branching to `bok` (passes) or `bfail` (fails), never trapping:
/// the building block union members chain through. An unrecognized descriptor jumps to `bok` (no check).
[[nodiscard]] AlVal xa_air_l_emit_guard_test_br(auto v, auto gk0, auto bok, auto bfail, auto st) {
  const auto gk = xa_air_l_gk_expand(gk0);
  if (al_equal(gk, int64_t{1})) {
    return xa_air_l_emit_kind_test_br(v, "fix", bok, bfail, st);
  } else if (al_is_str(gk)) {
    return xa_air_l_emit_kind_test_br(v, gk, bok, bfail, st);
  } else if (!al_is_pair(gk)) {
    return xa_air_l_emit_guard_jump(v, bok, st);
  } else if (al_eq(al_head(gk), al_sym("or"))) {
    return xa_air_l_emit_or_members_br(v, al_tail(gk), bok, bfail, st);
  } else if (al_eq(al_head(gk), al_sym("opt"))) {
    return xa_air_l_emit_opt_test_br(v, xa_air_l_gk_opt_inner(gk), bok, bfail, st);
  } else if (al_eq(al_head(gk), al_sym("adt"))) {
    return xa_air_l_emit_adt_retguard(
      v,
      al_nth(int64_t{1}, gk),
      al_nth(int64_t{2}, gk),
      bok,
      bfail,
      st
    );
  } else if (al_eq(al_head(gk), al_sym("struct")) ||
    al_eq(al_head(gk), al_sym("raw-f64-struct")) ||
    al_eq(al_head(gk), al_sym("raw-i64-struct"))) {
    return xa_air_l_emit_struct_retguard(v, gk, bok, bfail, st);
  } else if (al_eq(al_head(gk), al_sym("pvec"))) {
    return xa_air_l_emit_pvec_retguard(v, bok, bfail, st);
  } else if (al_eq(al_head(gk), al_sym("tup"))) {
    return xa_air_l_emit_tup_retguard(v, al_nth(int64_t{1}, gk), bok, bfail, st);
  } else if (al_eq(al_head(gk), al_sym("tvec"))) {
    return xa_air_l_emit_tvec_retguard(
      v,
      al_nth(int64_t{1}, gk),
      al_nth(int64_t{2}, gk),
      bok,
      bfail,
      st
    );
  } else if (al_truthy(xa_air_l_gk_symlit_p(gk))) {
    return xa_air_l_emit_symlit_retguard(v, al_nth(int64_t{1}, gk), bok, bfail, st);
  } else if (al_truthy(xa_air_l_gk_rec_p(gk))) {
    return xa_air_l_emit_rec_retguard(v, al_nth(int64_t{2}, gk), bok, bfail, st);
  } else {
    return xa_air_l_emit_guard_jump(v, bok, st);
  }
}

/// Emit a short-circuiting chain of union member tests: the first member that accepts `v` jumps to `bok`, and
/// the last member's failure falls through to `bfail`. An empty member list carries no check.
[[nodiscard]] AlVal xa_air_l_emit_or_members_br(auto v, auto ms, auto bok, auto bfail, auto st) {
  if (al_is_null(ms)) {
    return xa_air_l_emit_guard_jump(v, bok, st);
  } else if (al_is_null(al_tail(ms))) {
    return xa_air_l_emit_guard_test_br(v, al_head(ms), bok, bfail, st);
  } else {
    const auto bn = xa_air_l_fresh_blk("orn_", st);
    const auto r = xa_air_l_emit_guard_test_br(v, al_head(ms), bok, al_head(bn), al_tail(bn));
    return xa_air_l_emit_or_members_br(
      v,
      al_tail(ms),
      bok,
      bfail,
      xa_air_l_open_blk(al_head(bn), nullptr, nullptr, al_tail(r))
    );
  }
}

/// Emit a refined `(or "fix" "bigint")` (`int`) guard joining `h.refine fix` and `h.refine bigint` into a
/// block parameter so H->L multi-pred kind inference proves `"int"` (non-string) without extra runtime checks.
[[nodiscard]] AlVal xa_air_l_emit_int_retguard(auto v, auto st) {
  const auto bf = xa_air_l_fresh_blk("orfx_", st);
  const auto bn = xa_air_l_fresh_blk("orn_", al_tail(bf));
  const auto bb = xa_air_l_fresh_blk("orbg_", al_tail(bn));
  const auto bok = xa_air_l_fresh_blk("orok_", al_tail(bb));
  const auto btr = xa_air_l_fresh_blk("ortr_", al_tail(bok));
  const auto vr = xa_air_l_fresh_val("ori_", al_tail(btr));
  const auto kf = xa_air_l_emit1(
    "mgk",
    "b1",
    "h.is",
    al_list(al_list(al_sym("imm-kind"), "fix"), al_list(al_sym("var"), v)),
    al_tail(vr)
  );
  const auto st1 = xa_air_l_close_blk(
    xa_air_l_emit_br_plain(al_head(kf), al_head(bf), al_head(bn)),
    al_tail(kf)
  );
  const auto rf = xa_air_l_emit1(
    "rfx",
    "val",
    "h.refine",
    al_list(al_list(al_sym("var"), v), al_list(al_sym("imm-fact"), "fix")),
    xa_air_l_open_blk(al_head(bf), nullptr, nullptr, st1)
  );
  const auto st2 = xa_air_l_close_blk(
    xa_air_mk_term(
      "jump",
      al_list(al_list(al_sym("blk-ref"), al_head(bok), al_list(al_list(al_sym("var"), al_head(rf))))),
      nullptr,
      nullptr
    ),
    al_tail(rf)
  );
  const auto kb = xa_air_l_emit1(
    "mgk",
    "b1",
    "h.is",
    al_list(al_list(al_sym("imm-kind"), "bigint"), al_list(al_sym("var"), v)),
    xa_air_l_open_blk(al_head(bn), nullptr, nullptr, st2)
  );
  const auto st3 = xa_air_l_close_blk(
    xa_air_l_emit_br_plain(al_head(kb), al_head(bb), al_head(btr)),
    al_tail(kb)
  );
  const auto rb = xa_air_l_emit1(
    "rbg",
    "val",
    "h.refine",
    al_list(
      al_list(al_sym("var"), v),
      al_list(al_sym("imm-fact"), al_list("kind", "bigint"))
    ),
    xa_air_l_open_blk(al_head(bb), nullptr, al_list("cold"), st3)
  );
  const auto st4 = xa_air_l_close_blk(
    xa_air_mk_term(
      "jump",
      al_list(al_list(al_sym("blk-ref"), al_head(bok), al_list(al_list(al_sym("var"), al_head(rb))))),
      nullptr,
      nullptr
    ),
    al_tail(rb)
  );
  [[maybe_unused]] const auto _x_th_1 = st4;
  [[maybe_unused]] const auto _x_th_2 = xa_air_l_open_blk(al_head(btr), nullptr, al_list("cold"), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_air_l_close_blk(
    xa_air_mk_term("trap", al_list(al_list(al_sym("imm-sym"), "type")), nullptr, nullptr),
    _x_th_2
  );
  [[maybe_unused]] const auto _x_th_4 = xa_air_l_open_blk(
    al_head(bok),
    al_list(al_list(al_head(vr), "val", nullptr)),
    nullptr,
    _x_th_3
  );
  return al_cons(al_head(vr), _x_th_4);
}

/// Emit a union return guard: `v` must satisfy at least one member descriptor, else it raises `Type error`.
/// The result keeps the unrefined value because each member proves a different kind on its own edge.
[[nodiscard]] AlVal xa_air_l_emit_or_retguard(auto v, auto ms, auto st) {
  if (al_equal(ms, sexp("fix", "bigint")) || al_equal(ms, sexp("bigint", "fix"))) {
    return xa_air_l_emit_int_retguard(v, st);
  } else {
    const auto bok = xa_air_l_fresh_blk("orok_", st);
    const auto btr = xa_air_l_fresh_blk("ortr_", al_tail(bok));
    const auto r = xa_air_l_emit_or_members_br(v, ms, al_head(bok), al_head(btr), al_tail(btr));
    [[maybe_unused]] const auto _x_th_1 = al_tail(r);
    [[maybe_unused]] const auto _x_th_2 = xa_air_l_open_blk(al_head(btr), nullptr, al_list("cold"), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_air_l_close_blk(
      xa_air_mk_term("trap", al_list(al_list(al_sym("imm-sym"), "type")), nullptr, nullptr),
      _x_th_2
    );
    [[maybe_unused]] const auto _x_th_4 = xa_air_l_open_blk(al_head(bok), nullptr, nullptr, _x_th_3);
    return al_cons(v, _x_th_4);
  }
}

/// Emit one return-type guard on `v`, handling optional `(? T)` (`(opt inner-gk)`) by short-circuiting `nil`.
[[nodiscard]] AlVal xa_air_l_emit_one_retguard(auto v, auto gk, auto st) {
  if (al_is_pair(gk) && al_eq(al_head(gk), al_sym("opt"))) {
    const auto knil = xa_air_l_emit1("ogn", "b1", "h.null?", al_list(al_list(al_sym("var"), v)), st);
    const auto bchk = xa_air_l_fresh_blk("ogc_", al_tail(knil));
    const auto bok = xa_air_l_fresh_blk("ogok_", al_tail(bchk));
    const auto st1 = xa_air_l_close_blk(
      xa_air_l_emit_br_plain(al_head(knil), al_head(bok), al_head(bchk)),
      al_tail(bok)
    );
    const auto st2 = xa_air_l_open_blk(al_head(bchk), nullptr, nullptr, st1);
    const auto ir = xa_air_l_emit_one_retguard_nonopt(v, xa_air_l_gk_opt_inner(gk), st2);
    [[maybe_unused]] const auto _x_th_1 = xa_air_l_close_blk(
      xa_air_mk_term(
        "jump",
        al_list(al_list(al_sym("blk-ref"), al_head(bok), nullptr)),
        nullptr,
        nullptr
      ),
      al_tail(ir)
    );
    [[maybe_unused]] const auto _x_th_2 = xa_air_l_open_blk(al_head(bok), nullptr, nullptr, _x_th_1);
    return al_cons(v, _x_th_2);
  } else {
    return xa_air_l_emit_one_retguard_nonopt(v, gk, st);
  }
}

/// Emit a full AIR-H return guard validating all `xa-pvec-ok-p` invariants (N-10) on value `v`:
/// 5-slot plain vec tagged `'__pvec`, fixnum `cnt >= 0`, fixnum `shift` in `{5,10,...,60}`,
/// 32-slot `tail` vec, and `nil` or 32-slot `root` vec. `bok0`/`bfail` name the chain's blocks when this is
/// one member of a `(or ...)` union guard, and are nil for a standalone trapping guard.
[[nodiscard]] AlVal xa_air_l_emit_pvec_retguard(auto v, auto bok0, auto bfail, auto st) {
  const auto bl = xa_air_l_fresh_blk("pvl_", st);
  const auto bt = xa_air_l_fresh_blk("pvt_", al_tail(bl));
  const auto bc = xa_air_l_fresh_blk("pvc_", al_tail(bt));
  const auto bcg = xa_air_l_fresh_blk("pvcg_", al_tail(bc));
  const auto bs = xa_air_l_fresh_blk("pvs_", al_tail(bcg));
  const auto bsg = xa_air_l_fresh_blk("pvsg_", al_tail(bs));
  const auto bsl = xa_air_l_fresh_blk("pvsl_", al_tail(bsg));
  const auto bsm = xa_air_l_fresh_blk("pvsm_", al_tail(bsl));
  const auto btl = xa_air_l_fresh_blk("pvtl_", al_tail(bsm));
  const auto btll = xa_air_l_fresh_blk("pvtll_", al_tail(btl));
  const auto br = xa_air_l_fresh_blk("pvr_", al_tail(btll));
  const auto brv = xa_air_l_fresh_blk("pvrv_", al_tail(br));
  const auto brvl = xa_air_l_fresh_blk("pvrvl_", al_tail(brv));
  const auto okr = xa_air_l_guard_ok_blk("pvok_", bok0, al_tail(brvl));
  const auto trr = xa_air_l_guard_fail_blk("pvtr_", bfail, al_tail(okr));
  const auto bok = al_head(okr);
  const auto btr = al_head(trr);
  const auto st1 = xa_air_l_emit_plain_vec_guard_br(v, al_head(bl), btr, al_tail(trr));
  const auto st2 = xa_air_l_open_blk(al_head(bl), nullptr, nullptr, st1);
  const auto lnr = xa_air_l_emit1("pvln", "val", "h.vec.len", al_list(al_list(al_sym("var"), v)), st2);
  const auto c5 = xa_air_l_emit_int(int64_t{5}, al_tail(lnr));
  const auto lck = xa_air_l_emit1(
    "pvlk",
    "b1",
    "h.fx.eq",
    al_list(al_list(al_sym("var"), al_head(lnr)), al_list(al_sym("var"), al_head(c5))),
    al_tail(c5)
  );
  const auto st3 = xa_air_l_close_blk(xa_air_l_emit_br_plain(al_head(lck), al_head(bt), btr), al_tail(lck));
  const auto st4 = xa_air_l_open_blk(al_head(bt), nullptr, nullptr, st3);
  const auto c0 = xa_air_l_emit_int(int64_t{0}, st4);
  const auto t0r = xa_air_l_emit1(
    "pvt0",
    "val",
    "h.vec.ref",
    al_list(al_list(al_sym("var"), v), al_list(al_sym("var"), al_head(c0))),
    al_tail(c0)
  );
  const auto tgr = xa_air_l_quote_eval(al_sym("__pvec"), al_tail(t0r));
  const auto tck = xa_air_l_emit1(
    "pvtk",
    "b1",
    "h.eq",
    al_list(al_list(al_sym("var"), al_head(t0r)), al_list(al_sym("var"), al_head(tgr))),
    al_tail(tgr)
  );
  const auto st5 = xa_air_l_close_blk(xa_air_l_emit_br_plain(al_head(tck), al_head(bc), btr), al_tail(tck));
  const auto st6 = xa_air_l_open_blk(al_head(bc), nullptr, nullptr, st5);
  const auto c1 = xa_air_l_emit_int(int64_t{1}, st6);
  const auto cntr = xa_air_l_emit1(
    "pvcnt",
    "val",
    "h.vec.ref",
    al_list(al_list(al_sym("var"), v), al_list(al_sym("var"), al_head(c1))),
    al_tail(c1)
  );
  const auto cfix = xa_air_l_emit1(
    "pvcf",
    "b1",
    "h.is",
    al_list(al_list(al_sym("imm-kind"), "fix"), al_list(al_sym("var"), al_head(cntr))),
    al_tail(cntr)
  );
  const auto st7 = xa_air_l_close_blk(
    xa_air_l_emit_br_plain(al_head(cfix), al_head(bcg), btr),
    al_tail(cfix)
  );
  const auto st8 = xa_air_l_open_blk(al_head(bcg), nullptr, nullptr, st7);
  const auto z0 = xa_air_l_emit_int(int64_t{0}, st8);
  const auto cge = xa_air_l_emit1(
    "pvcg",
    "b1",
    "h.fx.ge",
    al_list(al_list(al_sym("var"), al_head(cntr)), al_list(al_sym("var"), al_head(z0))),
    al_tail(z0)
  );
  const auto st9 = xa_air_l_close_blk(xa_air_l_emit_br_plain(al_head(cge), al_head(bs), btr), al_tail(cge));
  const auto st10 = xa_air_l_open_blk(al_head(bs), nullptr, nullptr, st9);
  const auto c2 = xa_air_l_emit_int(int64_t{2}, st10);
  const auto shfr = xa_air_l_emit1(
    "pvshf",
    "val",
    "h.vec.ref",
    al_list(al_list(al_sym("var"), v), al_list(al_sym("var"), al_head(c2))),
    al_tail(c2)
  );
  const auto sfix = xa_air_l_emit1(
    "pvsf",
    "b1",
    "h.is",
    al_list(al_list(al_sym("imm-kind"), "fix"), al_list(al_sym("var"), al_head(shfr))),
    al_tail(shfr)
  );
  const auto st11 = xa_air_l_close_blk(
    xa_air_l_emit_br_plain(al_head(sfix), al_head(bsg), btr),
    al_tail(sfix)
  );
  const auto st12 = xa_air_l_open_blk(al_head(bsg), nullptr, nullptr, st11);
  const auto k5 = xa_air_l_emit_int(int64_t{5}, st12);
  const auto sge5 = xa_air_l_emit1(
    "pvsg5",
    "b1",
    "h.fx.ge",
    al_list(al_list(al_sym("var"), al_head(shfr)), al_list(al_sym("var"), al_head(k5))),
    al_tail(k5)
  );
  const auto st13 = xa_air_l_close_blk(
    xa_air_l_emit_br_plain(al_head(sge5), al_head(bsl), btr),
    al_tail(sge5)
  );
  const auto st14 = xa_air_l_open_blk(al_head(bsl), nullptr, nullptr, st13);
  const auto k60 = xa_air_l_emit_int(int64_t{60}, st14);
  const auto sle60 = xa_air_l_emit1(
    "pvsl60",
    "b1",
    "h.fx.le",
    al_list(al_list(al_sym("var"), al_head(shfr)), al_list(al_sym("var"), al_head(k60))),
    al_tail(k60)
  );
  const auto st15 = xa_air_l_close_blk(
    xa_air_l_emit_br_plain(al_head(sle60), al_head(bsm), btr),
    al_tail(sle60)
  );
  const auto st16 = xa_air_l_open_blk(al_head(bsm), nullptr, nullptr, st15);
  const auto k60b = xa_air_l_emit_int(int64_t{60}, st16);
  const auto seq60 = xa_air_l_emit1(
    "pvse60",
    "b1",
    "h.fx.eq",
    al_list(al_list(al_sym("var"), al_head(shfr)), al_list(al_sym("var"), al_head(k60b))),
    al_tail(k60b)
  );
  const auto bmask = xa_air_l_fresh_blk("pvmk_", al_tail(seq60));
  const auto st17 = xa_air_l_close_blk(
    xa_air_l_emit_br_plain(al_head(seq60), al_head(btl), al_head(bmask)),
    al_tail(bmask)
  );
  const auto st18 = xa_air_l_open_blk(al_head(bmask), nullptr, nullptr, st17);
  const auto km = xa_air_l_emit_int(int64_t{37191016277640224LL}, st18);
  const auto k1 = xa_air_l_emit_int(int64_t{1}, al_tail(km));
  const auto shr1 = xa_air_l_emit1(
    "pvshr",
    "val",
    "h.fx.shr",
    al_list(al_list(al_sym("var"), al_head(km)), al_list(al_sym("var"), al_head(shfr))),
    al_tail(k1)
  );
  const auto and1 = xa_air_l_emit1(
    "pvand",
    "val",
    "h.fx.and",
    al_list(al_list(al_sym("var"), al_head(shr1)), al_list(al_sym("var"), al_head(k1))),
    al_tail(shr1)
  );
  const auto meq1 = xa_air_l_emit1(
    "pvmeq",
    "b1",
    "h.fx.eq",
    al_list(al_list(al_sym("var"), al_head(and1)), al_list(al_sym("var"), al_head(k1))),
    al_tail(and1)
  );
  const auto st19 = xa_air_l_close_blk(
    xa_air_l_emit_br_plain(al_head(meq1), al_head(btl), btr),
    al_tail(meq1)
  );
  const auto st20 = xa_air_l_open_blk(al_head(btl), nullptr, nullptr, st19);
  const auto c4 = xa_air_l_emit_int(int64_t{4}, st20);
  const auto tlr = xa_air_l_emit1(
    "pvtl",
    "val",
    "h.vec.ref",
    al_list(al_list(al_sym("var"), v), al_list(al_sym("var"), al_head(c4))),
    al_tail(c4)
  );
  const auto tlvec = xa_air_l_emit1(
    "pvtlv",
    "b1",
    "h.is",
    al_list(al_list(al_sym("imm-kind"), "vec"), al_list(al_sym("var"), al_head(tlr))),
    al_tail(tlr)
  );
  const auto st21 = xa_air_l_close_blk(
    xa_air_l_emit_br_plain(al_head(tlvec), al_head(btll), btr),
    al_tail(tlvec)
  );
  const auto st22 = xa_air_l_open_blk(al_head(btll), nullptr, nullptr, st21);
  const auto tlln = xa_air_l_emit1(
    "pvtll",
    "val",
    "h.vec.len",
    al_list(al_list(al_sym("var"), al_head(tlr))),
    st22
  );
  const auto k32a = xa_air_l_emit_int(int64_t{32}, al_tail(tlln));
  const auto tllck = xa_air_l_emit1(
    "pvtlk",
    "b1",
    "h.fx.eq",
    al_list(al_list(al_sym("var"), al_head(tlln)), al_list(al_sym("var"), al_head(k32a))),
    al_tail(k32a)
  );
  const auto st23 = xa_air_l_close_blk(
    xa_air_l_emit_br_plain(al_head(tllck), al_head(br), btr),
    al_tail(tllck)
  );
  const auto st24 = xa_air_l_open_blk(al_head(br), nullptr, nullptr, st23);
  const auto c3 = xa_air_l_emit_int(int64_t{3}, st24);
  const auto rtr = xa_air_l_emit1(
    "pvrt",
    "val",
    "h.vec.ref",
    al_list(al_list(al_sym("var"), v), al_list(al_sym("var"), al_head(c3))),
    al_tail(c3)
  );
  const auto rtnil = xa_air_l_emit1(
    "pvrn",
    "b1",
    "h.null?",
    al_list(al_list(al_sym("var"), al_head(rtr))),
    al_tail(rtr)
  );
  const auto st25 = xa_air_l_close_blk(
    xa_air_l_emit_br_plain(al_head(rtnil), bok, al_head(brv)),
    al_tail(rtnil)
  );
  const auto st26 = xa_air_l_open_blk(al_head(brv), nullptr, nullptr, st25);
  const auto rtvec = xa_air_l_emit1(
    "pvrv",
    "b1",
    "h.is",
    al_list(al_list(al_sym("imm-kind"), "vec"), al_list(al_sym("var"), al_head(rtr))),
    st26
  );
  const auto st27 = xa_air_l_close_blk(
    xa_air_l_emit_br_plain(al_head(rtvec), al_head(brvl), btr),
    al_tail(rtvec)
  );
  const auto st28 = xa_air_l_open_blk(al_head(brvl), nullptr, nullptr, st27);
  const auto rtln = xa_air_l_emit1(
    "pvrl",
    "val",
    "h.vec.len",
    al_list(al_list(al_sym("var"), al_head(rtr))),
    st28
  );
  const auto k32b = xa_air_l_emit_int(int64_t{32}, al_tail(rtln));
  const auto rtlck = xa_air_l_emit1(
    "pvrlk",
    "b1",
    "h.fx.eq",
    al_list(al_list(al_sym("var"), al_head(rtln)), al_list(al_sym("var"), al_head(k32b))),
    al_tail(k32b)
  );
  [[maybe_unused]] const auto _x_th_1 = xa_air_l_close_blk(xa_air_l_emit_br_plain(al_head(rtlck), bok, btr), al_tail(rtlck));
  [[maybe_unused]] const auto _x_th_2 = xa_air_l_finish_guard_blks(bok, btr, bfail, _x_th_1);
  return al_cons(v, _x_th_2);
}

/// Emit return type guards for each non-nil guard slot before a function returns.
[[nodiscard]] AlVal xa_air_l_apply_retguards_loop(auto rvars, auto rguards, auto st, auto acc) {
  if (al_is_null(rvars) || al_is_null(rguards)) {
    return al_cons(xa_rev_prepend(acc, rvars), st);
  } else if (al_is_null(al_head(rguards))) {
    return xa_air_l_apply_retguards_loop(
      al_tail(rvars),
      al_tail(rguards),
      st,
      al_cons(al_head(rvars), acc)
    );
  } else {
    const auto r = xa_air_l_emit_one_retguard(al_head(rvars), al_head(rguards), st);
    return xa_air_l_apply_retguards_loop(
      al_tail(rvars),
      al_tail(rguards),
      al_tail(r),
      al_cons(al_head(r), acc)
    );
  }
}

/// Classify the current function's tail-call return guard for `rt_tail_guard`: nil (var-results, direct tailcall),
/// `"any"` (MV truncation only), `"<kind>"` (primitive type guard + truncation, which `(pid M)` normalizes into),
/// or `'unsupported` (struct/ADT/`pvec`/tuple/union/MV, all composite checks that need a full post-call guard, and
/// any raw `f64` return, whose caller reads an FP register that no tagged-`val` tail callee writes).
[[nodiscard]] AlVal xa_air_l_tail_retguard_kind(auto st) {
  const auto rcnt = xa_air_l_st_retcnt(st);
  const auto rguards = xa_air_l_st_retguards(st);
  if ((rcnt < int64_t{0}) && al_is_null(rguards)) {
    return nullptr;
  } else if (al_equal(xa_air_l_rcc_cur_rty(st), "f64")) {
    return al_sym("unsupported");
  } else if (rcnt == int64_t{1}) {
    if (al_is_null(rguards)) {
      return "any";
    } else if (al_is_null(al_tail(rguards))) {
      const auto g0 = al_head(rguards);
      if (al_is_null(g0)) {
        return "any";
      } else if (al_equal(g0, "strbuf")) {
        return al_sym("unsupported");
      } else if (al_truthy(xa_air_l_gk_int_p(g0))) {
        return al_sym("unsupported");
      } else if (al_is_str(g0)) {
        return g0;
      } else {
        return al_sym("unsupported");
      }
    } else {
      return al_sym("unsupported");
    }
  } else {
    return al_sym("unsupported");
  }
}

/// Extract the static or dynamic (`"call"` / join / handler) result-count metadata carried by a lowered
/// value result.
[[nodiscard]] AlVal xa_air_l_result_count(auto vres) {
  const auto count = al_nth(int64_t{3}, vres);
  if (!al_is_null(count)) {
    return count;
  } else if (al_eq(al_head(vres), al_sym("ok"))) {
    return int64_t{1};
  } else {
    return xa_list_len(al_nth(int64_t{1}, vres));
  }
}

/// Emit `h.catch.exit` on normal or local-return exit from `catch-return`, attaching result-count
/// metadata for multi-value handlers.
[[nodiscard]] AlVal xa_air_l_emit_catch_exit(auto handler, auto vres, auto st) {
  if (al_is_null(handler)) {
    return xa_air_l_emit_0("h.catch.exit", nullptr, st);
  } else {
    const auto count = xa_air_l_result_count(vres);
    const auto args = al_if(al_equal(count, "call"), [&]() { return al_list(al_list(al_sym("var"), al_head(al_nth(int64_t{1}, vres)))); }, [&]() { return nullptr; });
    const auto attrs = al_list(al_list("catch-result-count", count));
    return xa_air_l_emit_inst(
      xa_air_mk_inst(nullptr, "h.catch.exit", args, nullptr, nullptr, attrs),
      st
    );
  }
}

/// Coerce a lowered expression result to the caller's expected value arity, or emit return guards and
/// close the block with `ret` in tail position.
[[nodiscard]] AlVal xa_air_l_finish_val(auto vres, auto in_tail, auto want_mv, auto st) {
  if (al_eq(al_head(vres), al_sym("err")) || al_eq(al_head(vres), al_sym("term"))) {
    return al_cons(vres, st);
  } else if (al_is_null(in_tail)) {
    const auto tag = al_head(vres);
    if (al_eq(tag, al_sym("ok")) && (want_mv > int64_t{1})) {
      const auto pr = xa_air_l_pad_vals_loop(al_list(al_nth(int64_t{1}, vres)), want_mv, st, nullptr);
      return al_cons(al_list(al_sym("mv"), al_head(pr), nullptr, int64_t{1}), al_tail(pr));
    } else if (al_eq(tag, al_sym("mv")) && (want_mv == int64_t{1})) {
      const auto vs = al_nth(int64_t{1}, vres);
      if (al_is_pair(vs)) {
        return al_cons(al_list(al_sym("ok"), al_head(vs)), st);
      } else {
        const auto nr = xa_air_l_emit_nil(st);
        return al_cons(al_list(al_sym("ok"), al_head(nr)), al_tail(nr));
      }
    } else {
      return al_cons(vres, st);
    }
  } else {
    const auto rcnt = xa_air_l_st_retcnt(st);
    const auto vs = al_if(al_eq(al_head(vres), al_sym("ok")), [&]() { return al_list(al_nth(int64_t{1}, vres)); }, [&]() { return al_nth(int64_t{1}, vres); });
    const auto pr = [&]() -> AlVal {
      if (rcnt < int64_t{0}) {
        return al_cons(vs, st);
      } else if (xa_list_len(vs) < rcnt) {
        return xa_air_l_pad_vals_loop(vs, rcnt, st, nullptr);
      } else {
        return al_cons(xa_air_l_take_n(vs, rcnt, {}), st);
      }
    }();
    const auto rguards = xa_air_l_st_retguards(st);
    const auto gr0 = al_if(al_is_null(rguards), [&]() { return pr; }, [&]() { return xa_air_l_apply_retguards_loop(al_head(pr), rguards, al_tail(pr), nullptr); });
    const auto gr = [&]() -> AlVal {
      if ((rcnt == int64_t{1}) &&
        al_is_pair(al_head(gr0)) &&
        al_equal(xa_air_l_rcc_cur_rty(al_tail(gr0)), "f64")) {
        const auto u = xa_air_l_emit1(
          "ur",
          "f64",
          "h.f64.unbox",
          al_list(al_list(al_sym("var"), al_head(al_head(gr0)))),
          al_tail(gr0)
        );
        return al_cons(al_list(al_head(u)), al_tail(u));
      } else {
        return gr0;
      }
    }();
    const auto rvars = al_head(gr);
    const auto st1 = al_tail(gr);
    const auto attrs = [&]() -> AlVal {
      if (rcnt < int64_t{0}) {
        if (al_is_null(al_nth(int64_t{3}, vres))) {
          return al_nth(int64_t{2}, vres);
        } else {
          return al_list(al_list("catch-result-count", al_nth(int64_t{3}, vres)));
        }
      } else {
        return nullptr;
      }
    }();
    const auto term = xa_air_mk_term("ret", xa_air_l_map_vars(rvars, {}), nullptr, attrs);
    return al_cons(al_list(al_sym("term")), xa_air_l_close_blk(term, st1));
  }
}

/// True when every non-nil caller return guard slot is implied by the callee's own (identical) declared guard,
/// i.e. a tail call may skip the caller's guard because the callee checks its result itself.
[[nodiscard]] AlVal xa_air_l_ret_guards_covered_p(auto caller, auto callee) {
  if (al_is_null(caller)) {
    return true;
  } else if (al_is_null(callee)) {
    return nullptr;
  } else if (al_is_null(al_head(caller)) || al_equal(al_head(caller), al_head(callee))) {
    return xa_air_l_ret_guards_covered_p(al_tail(caller), al_tail(callee));
  } else {
    return nullptr;
  }
}

/// Slow path of `xa-air-l-apply-retcnt-defs`: rebuilds `d` and updates `fn-sigs` when `rc` or `exact-m` changed.
// local
[[nodiscard]] AlVal xa_air_l_apply_retcnt_upd(auto d, auto fname, auto rc, auto ex, auto rest, auto fn_ret_map, auto exact_m, auto fn_sigs, auto acc) {
  const auto params = al_nth(int64_t{1}, d);
  const auto caps = al_nth(int64_t{3}, d);
  const auto fbip = al_if((xa_list_len(d) > int64_t{10}), [&]() { return al_nth(int64_t{10}, d); }, [&]() { return nullptr; });
  const auto nd = [&]() -> AlVal {
    if (rc == al_nth(int64_t{2}, d)) {
      return d;
    } else {
      return xa_append_fast(
        al_list(
          fname,
          params,
          rc,
          caps,
          al_nth(int64_t{4}, d),
          al_nth(int64_t{5}, d),
          al_nth(int64_t{6}, d),
          al_nth(int64_t{7}, d),
          al_nth(int64_t{8}, d),
          al_nth(int64_t{9}, d),
          fbip
        ),
        xa_air_l_def_tail(d, int64_t{11})
      );
    }
  }();
  const auto nsigs = xa_sb_put(
    fname,
    al_list(xa_list_len(params), rc, caps, al_nth(int64_t{7}, d), ex),
    fn_sigs
  );
  return xa_air_l_apply_retcnt_defs(rest, fn_ret_map, exact_m, nsigs, al_cons(nd, acc));
}

