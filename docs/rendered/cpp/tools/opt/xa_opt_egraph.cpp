// [Alien pure view (cpp) | 122 fns, 0 structs | 0 effectful]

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
inline std::vector<int64_t> al_i64_vec_make(int64_t n, int64_t v) { return std::vector<int64_t>(static_cast<std::size_t>(n > 0 ? n : 0), v); }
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
inline AlVal al_quasiquote(AlVal x) { return x; }
inline AlVal al_unquote(AlVal x) { return x; }
inline AlVal al_unquote_splice(AlVal x) { return x; }
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}

[[nodiscard]] AlVal xao_add_expr(auto expr, auto eg, auto impure_fns, auto shadow);
[[nodiscard]] std::vector<XaoSymIntMap> xao_ematch_pat(auto pat, int64_t cid, XaoSymIntMap env, std::vector<AlVal> eg);
[[nodiscard]] AlVal xao_rhs_resolve(auto repl, XaoSymIntMap env, std::vector<AlVal> eg);
[[nodiscard]] bool xao_all_match_literals_p(std::vector<AlVal> keys, XaoHconsMap hc);
[[nodiscard]] bool xao_match_heads_present_p(XaoSymList heads, XaoOpnidsMap opnids);
[[nodiscard]] std::tuple<int64_t, std::vector<AlVal>> xao_intern_subst(auto pat, XaoSymIntMap cenv, std::vector<AlVal> eg, auto impure_fns, XaoShadowSet shadow);
[[nodiscard]] std::tuple<bool, std::vector<AlVal>> xao_try_fold_nid_g(AlSym op, int64_t nid, int64_t node_cap, std::vector<AlVal> eg, auto impure_fns, XaoShadowSet shadow, auto gen);
[[nodiscard]] std::tuple<bool, std::vector<AlVal>> xao_root_fold_ops(auto ops, int64_t root_nid, int64_t node_cap, std::vector<AlVal> eg, auto impure_fns, XaoShadowSet shadow, bool chg);
[[nodiscard]] std::tuple<bool, std::vector<AlVal>> xao_root_fold_nids(AlSym op, XaoIntList nids, int64_t root_nid, int64_t node_cap, std::vector<AlVal> eg, auto impure_fns, XaoShadowSet shadow, bool chg);
[[nodiscard]] std::tuple<int64_t, std::vector<AlVal>> xao_extract_best(int64_t cid, AlVal costs, std::vector<AlVal> eg, XaoIntSet vis, auto impure_fns, XaoShadowSet shadow);
[[nodiscard]] AlVal xao_explain_nodes(auto u, auto v, auto adj, auto rawtbl, auto depth);

/// Construct an empty 8-slot HAMT-backed e-graph state vector.
[[nodiscard]] AlVal xao_eg_empty() {
  return std::vector<AlVal>{
    int64_t{0},
    AlMap{},
    AlMap{},
    AlMap{},
    AlMap{},
    nullptr,
    AlMap{},
    AlMap{},
  };
}

/// Return the next fresh e-node ID counter from an e-graph.
[[nodiscard]] int64_t xao_eg_next(std::vector<AlVal> eg) {
  return al_at_c<0>(eg);
}

/// Return the union-find parent HAMT from an e-graph.
[[nodiscard]] XaoIntMap xao_eg_uf(std::vector<AlVal> eg) {
  return al_at_c<1>(eg);
}

/// Return the node-ID to node-data HAMT from an e-graph.
[[nodiscard]] XaoRawTable xao_eg_raw(std::vector<AlVal> eg) {
  return al_at_c<2>(eg);
}

/// Return the canonical e-node hash-consing HAMT from an e-graph.
[[nodiscard]] XaoHconsMap xao_eg_hcons(std::vector<AlVal> eg) {
  return al_at_c<3>(eg);
}

/// Return the root class-ID to member node-ID list HAMT from an e-graph.
[[nodiscard]] XaoClassMap xao_eg_classes(std::vector<AlVal> eg) {
  return al_at_c<4>(eg);
}

/// Return the accumulated proof-edge list recording every union and congruence merge.
[[nodiscard]] std::vector<std::vector<AlVal>> xao_eg_pedges(std::vector<AlVal> eg) {
  return al_at_c<5>(eg);
}

/// Return the HAMT of node IDs marked reduced by directional rewrites (for extraction tie-breaking).
[[nodiscard]] XaoIntSet xao_eg_reduced(std::vector<AlVal> eg) {
  return al_at_c<6>(eg);
}

/// Return the operator-indexed HAMT mapping op symbols to canonical node IDs for fast e-matching.
[[nodiscard]] XaoOpnidsMap xao_eg_opnids(std::vector<AlVal> eg) {
  return al_at_c<7>(eg);
}

/// Return the (leaf ...) or (app op args) e-node shape from a node-data record.
[[nodiscard]] AlVal xao_nd_enode(std::vector<AlVal> nd) {
  return al_at_c<0>(nd);
}

/// Return the concrete representative S-expression stored in a node-data record.
[[nodiscard]] AlVal xao_nd_expr(std::vector<AlVal> nd) {
  return al_at_c<1>(nd);
}

/// Return the cached AST size stored in a node-data record.
[[nodiscard]] int64_t xao_nd_size(std::vector<AlVal> nd) {
  return al_at_c<2>(nd);
}

/// Return the cached purity flag stored in a node-data record.
[[nodiscard]] AlVal xao_nd_pure(std::vector<AlVal> nd) {
  return al_at_c<3>(nd);
}

/// Follow union-find parent links in the HAMT to find an e-class's canonical root ID.
[[nodiscard]] int64_t xao_find(int64_t cid, XaoIntMap uf) {
  const auto par = al_get(uf, cid);
  if (al_is_null(par)) {
    return cid;
  } else {
    return xao_find(par, uf);
  }
}

/// Inline fast-path exact list-length check for arities 0..3 (falling back to `xao-list-len-eq`) used heavily during e-matching.
[[nodiscard]] bool xao_list_len_eq_fast(auto xs, int64_t n) {
  if (n == int64_t{2}) {
    return (al_is_pair(xs) && al_is_pair(al_tail(xs)) && al_is_null(al_tail(al_tail(xs))));
  } else if (n == int64_t{1}) {
    return (al_is_pair(xs) && al_is_null(al_tail(xs)));
  } else if (n == int64_t{3}) {
    return (al_is_pair(xs) &&
      al_is_pair(al_tail(xs)) &&
      al_is_pair(al_tail(al_tail(xs))) &&
      al_is_null(al_tail(al_tail(al_tail(xs)))));
  } else if (n == int64_t{0}) {
    return al_is_null(xs);
  } else {
    return al_truthy(xao_list_len_eq(xs, n));
  }
}

/// Return true when every e-class ID in `args` is already a union-find root, letting e-node canonicalization skip list allocation.
[[nodiscard]] bool xao_canon_args_same_p(XaoIntList args, XaoIntMap uf) {
  if (al_is_null(args)) {
    return true;
  } else if (!(al_has(uf, al_head(args)))) {
    return xao_canon_args_same_p(al_tail(args), uf);
  } else {
    return false;
  }
}

/// Canonicalize a list of child e-node IDs via union-find lookup.
[[nodiscard]] XaoIntList xao_canon_args_loop(XaoIntList args, XaoIntMap uf, XaoIntList acc) {
  if (al_is_null(args)) {
    return al_reverse(acc);
  } else {
    return xao_canon_args_loop(al_tail(args), uf, al_cons(xao_find(al_head(args), uf), acc));
  }
}

/// Canonicalize common unary and binary nodes in one root pass; retain the original key if nothing changes.
[[nodiscard]] AlVal xao_canon_enode(auto enode, XaoIntMap uf) {
  if (al_eq(al_head(enode), al_sym("leaf")) || (al_len(uf) == int64_t{0})) {
    return enode;
  } else {
    const auto args = al_head(al_tail(al_tail(enode)));
    if (al_is_null(args)) {
      return enode;
    } else if (al_is_null(al_tail(args))) {
      const auto a = al_head(args);
      const auto r = xao_find(a, uf);
      if (a == r) {
        return enode;
      } else {
        return al_list(al_sym("app"), al_head(al_tail(enode)), al_list(r));
      }
    } else if (al_is_null(al_tail(al_tail(args)))) {
      const auto a = al_head(args);
      const auto b = al_head(al_tail(args));
      const auto ra = xao_find(a, uf);
      const auto rb = xao_find(b, uf);
      if ((a == ra) && (b == rb)) {
        return enode;
      } else {
        return al_list(al_sym("app"), al_head(al_tail(enode)), al_list(ra, rb));
      }
    } else if (xao_canon_args_same_p(args, uf)) {
      return enode;
    } else {
      return al_list(al_sym("app"), al_head(al_tail(enode)), xao_canon_args_loop(args, uf, nullptr));
    }
  }
}

/// Reconstruct argument expressions, total AST size, and combined purity from child node IDs.
[[nodiscard]] std::tuple<std::vector<AlVal>, int64_t, AlVal> xao_build_expr_args(XaoIntList cids, XaoRawTable rawtbl, std::vector<AlVal> acc_exprs, int64_t acc_sz, auto all_pure) {
  if (al_is_null(cids)) {
    return std::make_tuple(al_reverse(acc_exprs), acc_sz, all_pure);
  } else {
    const auto nd = al_get(rawtbl, al_head(cids));
    const auto nsz = xao_nd_size(nd);
    const auto np = xao_nd_pure(nd);
    const auto next_sz = al_if(((acc_sz < int64_t{0}) || (nsz < int64_t{0})), [&]() { return int64_t{-1}; }, [&]() { return al_fx_add(acc_sz, nsz); });
    const auto next_p = [&]() -> AlVal {
      if (al_is_null(all_pure) || al_is_null(np)) {
        return nullptr;
      } else if (al_eq(all_pure, al_sym("lazy")) || al_eq(np, al_sym("lazy"))) {
        return al_sym("lazy");
      } else {
        return true;
      }
    }();
    return xao_build_expr_args(
      al_tail(cids),
      rawtbl,
      al_cons(xao_nd_expr(nd), acc_exprs),
      next_sz,
      next_p
    );
  }
}

/// Build a node-data vector (enode, concrete expr, AST size, purity) for a newly interned e-node.
[[nodiscard]] std::vector<AlVal> xao_enode_to_ndata(auto enode, XaoRawTable rawtbl, auto impure_fns, XaoShadowSet shadow) {
  if (al_eq(al_head(enode), al_sym("leaf"))) {
    const auto v = al_tail(enode);
    if (!al_is_pair(v)) {
      return std::vector<AlVal>{enode, v, int64_t{1}, true};
    } else {
      return std::vector<AlVal>{enode, v, int64_t{-1}, al_sym("lazy")};
    }
  } else {
    const auto op = al_nth(int64_t{1}, enode);
    const auto cids = al_nth(int64_t{2}, enode);
    const auto [aexprs, asz, apure] = xao_build_expr_args(cids, rawtbl, {}, int64_t{1}, true);
    const auto expr = al_cons(op, aexprs);
    const auto op_pure = al_and(
      (!al_is_null(apure)),
      [&]() -> AlVal {
        return al_and(
          (!(al_has(shadow, op))),
          [&]() -> AlVal {
            return al_and(
              (!((!al_is_null(impure_fns)) && al_has(impure_fns, op))),
              [&]() -> AlVal {
                return al_or(
                  xao_pure_op_p(op),
                  [&]() -> AlVal {
                    return al_and(
                      (al_eq(op, al_sym("/")) || al_eq(op, al_sym("mod"))),
                      [&]() -> AlVal {
                        return al_and(
                          xao_list_len_eq_fast(aexprs, int64_t{2}),
                          [&]() -> AlVal {
                            return xao_nonzero_int_lit_p(al_head(al_tail(aexprs)));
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
    const auto pure = al_if(al_truthy(op_pure), [&]() { return apure; }, [&]() { return nullptr; });
    return std::vector<AlVal>{enode, expr, asz, pure};
  }
}

/// Register a newly interned operator application node ID in the op-indexed HAMT.
[[nodiscard]] XaoOpnidsMap xao_add_opnid(AlSym op, int64_t nid, XaoOpnidsMap op_nids) {
  const auto old = al_map_get_or(op_nids, op, nullptr);
  return al_put(op_nids, op, al_cons(nid, old));
}

/// Linear-map variant registering an operator node ID during congruence-closure rebuild.
[[nodiscard]] XaoUniqOpnidsMap xao_add_opnid_lin(AlSym op, int64_t nid, XaoUniqOpnidsMap op_nids) {
  const auto old = al_map_get_or(op_nids, op, nullptr);
  return al_put(op_nids, op, al_cons(nid, old));
}

/// Allocate a new e-node ID and singleton e-class when hash-consing finds no canonical match.
[[nodiscard]] std::tuple<int64_t, std::vector<AlVal>> xao_intern_fresh(auto enode, auto cn, std::vector<AlVal> eg, auto impure_fns, XaoShadowSet shadow) {
  const auto nid = xao_eg_next(eg);
  const auto nd = xao_enode_to_ndata(enode, xao_eg_raw(eg), impure_fns, shadow);
  const auto nraw = al_put(xao_eg_raw(eg), nid, nd);
  const auto nhc = al_put(xao_eg_hcons(eg), cn, nid);
  const auto ncls = al_put(xao_eg_classes(eg), nid, al_list(nid));
  const auto nop = al_if(al_eq(al_head(enode), al_sym("app")), [&]() { return xao_add_opnid(al_nth(int64_t{1}, enode), nid, xao_eg_opnids(eg)); }, [&]() { return xao_eg_opnids(eg); });
  const auto neg = std::vector<AlVal>{
    al_fx_add(nid, int64_t{1}),
    xao_eg_uf(eg),
    nraw,
    nhc,
    ncls,
    xao_eg_pedges(eg),
    xao_eg_reduced(eg),
    nop,
  };
  return std::make_tuple(nid, neg);
}

/// Reuse an existing hash-consed node ID, or link a congruent concrete term with a 'cong proof edge.
[[nodiscard]] std::tuple<int64_t, std::vector<AlVal>> xao_intern_existing(auto enode, int64_t oldnid, std::vector<AlVal> eg, auto impure_fns, XaoShadowSet shadow) {
  if (al_eq(al_head(enode), al_sym("leaf"))) {
    return std::make_tuple(oldnid, eg);
  } else {
    const auto rawtbl = xao_eg_raw(eg);
    const auto oldnd = al_get(rawtbl, oldnid);
    if (al_equal(xao_nd_enode(oldnd), enode)) {
      return std::make_tuple(oldnid, eg);
    } else {
      const auto nd = xao_enode_to_ndata(enode, rawtbl, impure_fns, shadow);
      if (al_equal(xao_nd_expr(oldnd), xao_nd_expr(nd))) {
        return std::make_tuple(oldnid, eg);
      } else {
        const auto nid = xao_eg_next(eg);
        const auto uf = xao_eg_uf(eg);
        const auto root = xao_find(oldnid, uf);
        const auto nuf = al_put(uf, nid, root);
        const auto nraw = al_put(rawtbl, nid, nd);
        const auto edge = std::vector<AlVal>{nid, oldnid, al_sym("cong"), nullptr, nullptr};
        const auto npf = al_cons(edge, xao_eg_pedges(eg));
        const auto neg = std::vector<AlVal>{
          al_fx_add(nid, int64_t{1}),
          nuf,
          nraw,
          xao_eg_hcons(eg),
          xao_eg_classes(eg),
          npf,
          xao_eg_reduced(eg),
          xao_eg_opnids(eg),
        };
        return std::make_tuple(nid, neg);
      }
    }
  }
}

/// Hash-cons an e-node into the e-graph, recording a congruence proof edge when shapes differ.
[[nodiscard]] std::tuple<int64_t, std::vector<AlVal>> xao_intern_raw(auto enode, std::vector<AlVal> eg, auto impure_fns, XaoShadowSet shadow) {
  const auto cn = xao_canon_enode(enode, xao_eg_uf(eg));
  const auto hit = al_map_get_or(xao_eg_hcons(eg), cn, int64_t{-1});
  if (hit >= int64_t{0}) {
    return xao_intern_existing(enode, hit, eg, impure_fns, shadow);
  } else {
    return xao_intern_fresh(enode, cn, eg, impure_fns, shadow);
  }
}

/// Recognize scoping, control, quoting, and mutation forms kept as opaque leaves inside the e-graph.
[[nodiscard]] AlVal xao_special_opaque_head_p(auto sym) {
  const auto xar_case_k = sym;
  if (al_equal(xar_case_k, al_sym("quote"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("quasiquote"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("unquote"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("unquote-splicing"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("let"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("par-let"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("let*"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("->>"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("pack-dyn"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("future"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("lambda"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("mv-let"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("bind"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("match"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("recv-match"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("if-some"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("when-some"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("if-match"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("when-match"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("with-arena"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("module"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("import"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("cond"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("case"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("progn"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("while"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("catch-return"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("return-val"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("setq"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("defvar"))) {
    return true;
  } else {
    return nullptr;
  }
}

/// Recursively intern a list of argument expressions into the e-graph.
[[nodiscard]] std::tuple<AlVal, AlVal> xao_add_expr_list(auto args, auto eg, auto impure_fns, auto shadow, auto acc) {
  if (al_is_null(args)) {
    return std::make_tuple(al_reverse(acc), eg);
  } else {
    const auto [cid, eg1] = xao_add_expr(al_head(args), eg, impure_fns, shadow);
    return xao_add_expr_list(al_tail(args), eg1, impure_fns, shadow, al_cons(cid, acc));
  }
}

/// Lower a concrete S-expression bottom-up into e-nodes, stopping at opaque or shadowed heads.
[[nodiscard]] AlVal xao_add_expr(auto expr, auto eg, auto impure_fns, auto shadow) {
  if ((!al_is_pair(expr)) ||
    (!al_is_sym(al_head(expr))) ||
    (!al_truthy(xao_proper_list_p(expr))) ||
    al_truthy(xao_special_opaque_head_p(al_head(expr))) ||
    al_has(shadow, al_head(expr))) {
    return xao_intern_raw(
      al_cons(al_sym("leaf"), expr),
      al_narrow<std::vector<AlVal>>(eg),
      impure_fns,
      al_narrow<XaoShadowSet>(shadow)
    );
  } else {
    const auto op = al_head(expr);
    const auto args = al_tail(expr);
    const auto [cids, eg1] = xao_add_expr_list(args, eg, impure_fns, shadow, nullptr);
    return xao_intern_raw(
      al_list(al_sym("app"), op, cids),
      eg1,
      impure_fns,
      al_narrow<XaoShadowSet>(shadow)
    );
  }
}

/// Link distinct, already resolved roots without repeating union-find lookups. Keep the lowest root ID.
[[nodiscard]] std::vector<AlVal> xao_union_roots(int64_t r1, int64_t r2, auto edge, std::vector<AlVal> eg) {
  const auto uf = xao_eg_uf(eg);
  const auto nuf = al_if((r1 < r2), [&]() { return al_put(uf, r2, r1); }, [&]() { return al_put(uf, r1, r2); });
  const auto npf = al_cons(edge, xao_eg_pedges(eg));
  return std::vector<AlVal>{
    xao_eg_next(eg),
    nuf,
    xao_eg_raw(eg),
    xao_eg_hcons(eg),
    xao_eg_classes(eg),
    npf,
    xao_eg_reduced(eg),
    xao_eg_opnids(eg),
  };
}

/// Merge congruent nodes unless an earlier merge in the same batch already linked their roots.
[[nodiscard]] std::vector<AlVal> xao_union(int64_t u, int64_t v, auto edge, std::vector<AlVal> eg) {
  const auto uf = xao_eg_uf(eg);
  const auto r1 = xao_find(u, uf);
  const auto r2 = xao_find(v, uf);
  if (r1 == r2) {
    return eg;
  } else {
    return xao_union_roots(r1, r2, edge, eg);
  }
}

/// Congruence closure rebuild (HAMT-accelerated, 100% tail-recursive)
/// Compress all union-find parent pointers directly to their canonical roots after congruence closure.
[[nodiscard]] XaoUniqIntMap xao_flatten_uf_loop(XaoIntList keys, XaoIntMap uf, XaoUniqIntMap acc) {
  if (al_is_null(keys)) {
    return acc;
  } else {
    const auto k = al_head(keys);
    const auto r = xao_find(k, uf);
    if (k == r) {
      return xao_flatten_uf_loop(al_tail(keys), uf, acc);
    } else {
      return xao_flatten_uf_loop(al_tail(keys), uf, al_put(acc, k, r));
    }
  }
}

/// Enqueue a congruence merge pair when two colliding canonical e-nodes belong to different classes.
[[nodiscard]] std::vector<std::pair<int64_t, int64_t>> xao_maybe_queue_merge(int64_t kept, int64_t dup, XaoIntMap uf, std::vector<std::pair<int64_t, int64_t>> merges) {
  const auto r1 = xao_find(kept, uf);
  const auto r2 = xao_find(dup, uf);
  if (r1 == r2) {
    return merges;
  } else {
    return al_cons(al_cons(kept, dup), merges);
  }
}

/// Re-canonicalize old keys, propagating reduced flags and collecting collisions in the same order.
/// Resolving a previously resolved child is equivalent because unions only link roots.
[[nodiscard]] std::tuple<XaoHconsMap, std::vector<std::pair<int64_t, int64_t>>, XaoIntSet> xao_rebuild_scan_loop(std::vector<AlVal> keys, XaoHconsMap oldhc, XaoIntMap uf, XaoUniqHconsMap newhc, std::vector<std::pair<int64_t, int64_t>> merges, XaoIntSet red) {
  if (al_list_empty(keys)) {
    return std::make_tuple(newhc, merges, red);
  } else {
    const auto k = al_head(keys);
    const auto nid = al_get(oldhc, k);
    const auto cn = xao_canon_enode(k, uf);
    const auto hit = al_get(newhc, cn);
    if (al_is_null(hit)) {
      return xao_rebuild_scan_loop(al_tail(keys), oldhc, uf, al_put(newhc, cn, nid), merges, red);
    } else if (nid < hit) {
      const XaoUniqHconsMap newhc2 = al_put(newhc, cn, nid);
      const auto nred = al_if(al_has(red, hit), [&]() { return al_put(red, nid, true); }, [&]() { return red; });
      const auto nmerges = xao_maybe_queue_merge(nid, hit, uf, merges);
      return xao_rebuild_scan_loop(al_tail(keys), oldhc, uf, newhc2, nmerges, nred);
    } else {
      const auto nred = al_if(al_has(red, nid), [&]() { return al_put(red, hit, true); }, [&]() { return red; });
      const auto nmerges = xao_maybe_queue_merge(hit, nid, uf, merges);
      return xao_rebuild_scan_loop(al_tail(keys), oldhc, uf, newhc, nmerges, nred);
    }
  }
}

/// Union every colliding node pair discovered during rebuild with an explicit 'cong proof edge.
[[nodiscard]] std::vector<AlVal> xao_apply_cong_merges(std::vector<std::pair<int64_t, int64_t>> merges, std::vector<AlVal> eg) {
  if (al_list_empty(merges)) {
    return eg;
  } else {
    const auto mp = al_head(merges);
    const auto u = al_head(mp);
    const auto v = al_tail(mp);
    const auto edge = std::vector<AlVal>{u, v, al_sym("cong"), nullptr, nullptr};
    const auto eg1 = xao_union(u, v, edge, eg);
    return xao_apply_cong_merges(al_tail(merges), eg1);
  }
}

/// Rebuild class and operator buckets directly from canonical keys, keeping their member order.
[[nodiscard]] std::tuple<XaoClassMap, XaoOpnidsMap> xao_build_classes_loop(std::vector<AlVal> keys, XaoHconsMap hc, XaoIntMap uf, XaoUniqClassMap cls, XaoUniqOpnidsMap opnids) {
  if (al_list_empty(keys)) {
    return std::make_tuple(cls, opnids);
  } else {
    const auto k = al_head(keys);
    const auto nid = al_get(hc, k);
    const auto cid = xao_find(nid, uf);
    const auto old_c = al_get(cls, cid);
    const XaoUniqClassMap ncls = al_put(cls, cid, al_cons(nid, old_c));
    const XaoUniqOpnidsMap nop = al_if(al_eq(al_head(k), al_sym("app")), [&]() { return xao_add_opnid_lin(al_head(al_tail(k)), nid, opnids); }, [&]() { return opnids; });
    return xao_build_classes_loop(al_tail(keys), hc, uf, ncls, nop);
  }
}

/// Restore e-graph hash-cons and congruence invariants iteratively until no new merges occur.
[[nodiscard]] std::vector<AlVal> xao_rebuild(std::vector<AlVal> eg) {
  const auto uf = xao_eg_uf(eg);
  const auto hc = xao_eg_hcons(eg);
  const auto rawtbl = xao_eg_raw(eg);
  const auto [newhc, merges, nred] = xao_rebuild_scan_loop(al_map_keys(hc), hc, uf, AlMap{}, {}, xao_eg_reduced(eg));
  const auto eg1 = std::vector<AlVal>{
    xao_eg_next(eg),
    uf,
    rawtbl,
    newhc,
    xao_eg_classes(eg),
    xao_eg_pedges(eg),
    nred,
    xao_eg_opnids(eg),
  };
  if (!al_is_null(merges)) {
    return xao_rebuild(xao_apply_cong_merges(merges, eg1));
  } else {
    const auto flatuf = xao_flatten_uf_loop(al_map_keys(uf), uf, AlMap{});
    const auto [ncls, nop] = xao_build_classes_loop(al_map_keys(newhc), newhc, flatuf, AlMap{}, AlMap{});
    return std::vector<AlVal>{
      xao_eg_next(eg1),
      flatuf,
      rawtbl,
      newhc,
      ncls,
      xao_eg_pedges(eg1),
      nred,
      nop,
    };
  }
}

/// E-matching (op-indexed via HAMT op-nids!)
/// Bind or unify a pattern variable against an e-class ID during e-matching.
[[nodiscard]] std::vector<XaoSymIntMap> xao_ematch_pvar(AlSym v, int64_t cid, XaoSymIntMap env) {
  const auto hit = al_get(env, v);
  if (al_is_null(hit)) {
    return std::vector<XaoSymIntMap>{al_put(env, v, cid)};
  } else if (hit == cid) {
    return std::vector<XaoSymIntMap>{env};
  } else {
    return {};
  }
}

/// Match a literal leaf pattern against an e-class via hash-cons lookup.
[[nodiscard]] std::vector<XaoSymIntMap> xao_ematch_plit(auto val, int64_t cid, XaoSymIntMap env, std::vector<AlVal> eg) {
  const auto hit = al_map_get_or(xao_eg_hcons(eg), al_cons(al_sym("leaf"), val), int64_t{-1});
  if (hit < int64_t{0}) {
    return {};
  } else if (xao_find(hit, xao_eg_uf(eg)) == cid) {
    return std::vector<XaoSymIntMap>{env};
  } else {
    return {};
  }
}

/// Extend a list of partial match environments against one argument pattern and child e-class.
[[nodiscard]] std::vector<XaoSymIntMap> xao_ematch_arg_envs(auto pat, int64_t cid, std::vector<XaoSymIntMap> envs, std::vector<AlVal> eg, std::vector<XaoSymIntMap> acc) {
  if (al_list_empty(envs)) {
    return acc;
  } else {
    const auto hits = xao_ematch_pat(pat, cid, al_head(envs), eg);
    return xao_ematch_arg_envs(pat, cid, al_tail(envs), eg, xao_rev_append(hits, acc));
  }
}

/// E-match a sequence of argument patterns against an e-node's child e-classes.
[[nodiscard]] std::vector<XaoSymIntMap> xao_ematch_args(std::vector<AlVal> pats, XaoIntList cids, std::vector<XaoSymIntMap> envs, std::vector<AlVal> eg) {
  if (al_list_empty(pats) && al_is_null(cids)) {
    return envs;
  } else if (al_list_empty(pats) || al_is_null(cids) || al_list_empty(envs)) {
    return {};
  } else if (al_list_empty(al_tail(envs))) {
    const auto pat = al_head(pats);
    const auto tag = al_head(pat);
    const auto env = al_head(envs);
    const auto uf = xao_eg_uf(eg);
    const auto rc = xao_find(al_head(cids), uf);
    if (al_eq(tag, al_sym("pvar"))) {
      const auto v = al_tail(pat);
      const auto hit = al_get(env, v);
      if (al_is_null(hit)) {
        return xao_ematch_args(
          al_tail(pats),
          al_tail(cids),
          std::vector<XaoSymIntMap>{al_put(env, v, rc)},
          eg
        );
      } else if (hit == rc) {
        return xao_ematch_args(al_tail(pats), al_tail(cids), envs, eg);
      } else {
        return {};
      }
    } else if (al_eq(tag, al_sym("plit"))) {
      const auto hit = al_map_get_or(xao_eg_hcons(eg), al_cons(al_sym("leaf"), al_tail(pat)), int64_t{-1});
      if ((hit >= int64_t{0}) && (xao_find(hit, uf) == rc)) {
        return xao_ematch_args(al_tail(pats), al_tail(cids), envs, eg);
      } else {
        return {};
      }
    } else {
      const auto nenvs = xao_ematch_pat(pat, rc, env, eg);
      return xao_ematch_args(al_tail(pats), al_tail(cids), nenvs, eg);
    }
  } else {
    const auto rc = xao_find(al_head(cids), xao_eg_uf(eg));
    const auto nenvs = xao_ematch_arg_envs(al_head(pats), rc, envs, eg, {});
    return xao_ematch_args(al_tail(pats), al_tail(cids), nenvs, eg);
  }
}

/// Scan member e-nodes of an e-class matching a nested operator application pattern.
[[nodiscard]] std::vector<XaoSymIntMap> xao_ematch_app_nids(AlSym op, std::vector<AlVal> pargs, int64_t parglen, XaoIntList nids, XaoSymIntMap env, std::vector<AlVal> eg, std::vector<XaoSymIntMap> acc) {
  if (al_is_null(nids)) {
    return acc;
  } else {
    const auto nid = al_head(nids);
    const auto enode = xao_nd_enode(al_narrow<std::vector<AlVal>>(al_get(xao_eg_raw(eg), nid)));
    if (al_eq(al_head(enode), al_sym("app")) &&
      al_eq(al_nth(int64_t{1}, enode), op) &&
      xao_list_len_eq_fast(al_nth(int64_t{2}, enode), parglen)) {
      const auto hits = xao_ematch_args(pargs, al_nth(int64_t{2}, enode), std::vector<XaoSymIntMap>{env}, eg);
      return xao_ematch_app_nids(
        op,
        pargs,
        parglen,
        al_tail(nids),
        env,
        eg,
        xao_rev_append(hits, acc)
      );
    } else {
      return xao_ematch_app_nids(op, pargs, parglen, al_tail(nids), env, eg, acc);
    }
  }
}

/// E-match a compiled pattern node against an e-class, returning all consistent variable bindings.
[[nodiscard]] std::vector<XaoSymIntMap> xao_ematch_pat(auto pat, int64_t cid, XaoSymIntMap env, std::vector<AlVal> eg) {
  const auto tag = al_head(pat);
  if (al_eq(tag, al_sym("pvar"))) {
    return xao_ematch_pvar(al_tail(pat), cid, env);
  } else if (al_eq(tag, al_sym("plit"))) {
    return xao_ematch_plit(al_tail(pat), cid, env, eg);
  } else if (al_eq(tag, al_sym("papp"))) {
    const auto op = al_head(al_tail(pat));
    const auto pargs = al_head(al_tail(al_tail(pat)));
    const auto nids = al_map_get_or(xao_eg_classes(eg), cid, nullptr);
    if (al_is_null(nids)) {
      return {};
    } else {
      return xao_ematch_app_nids(op, pargs, xao_proper_list_len(pargs), nids, env, eg, {});
    }
  } else {
    return {};
  }
}

/// Look up existing canonical e-class IDs for every argument of a candidate RHS pattern.
[[nodiscard]] std::pair<bool, XaoIntList> xao_rhs_resolve_args(std::vector<AlVal> pats, XaoSymIntMap env, std::vector<AlVal> eg, XaoIntList acc) {
  if (al_list_empty(pats)) {
    return std::pair<bool, XaoIntList>{true, al_reverse(acc)};
  } else {
    const auto rc = xao_rhs_resolve(al_head(pats), env, eg);
    if (al_is_null(rc)) {
      return std::pair<bool, XaoIntList>{nullptr, nullptr};
    } else {
      return xao_rhs_resolve_args(al_tail(pats), env, eg, al_cons(rc, acc));
    }
  }
}

/// Check whether a matched rewrite's RHS already exists in the e-graph so redundant matches are skipped.
[[nodiscard]] AlVal xao_rhs_resolve(auto repl, XaoSymIntMap env, std::vector<AlVal> eg) {
  const auto tag = al_head(repl);
  if (al_eq(tag, al_sym("pvar"))) {
    const auto c = al_map_get_or(env, al_tail(repl), int64_t{-1});
    if (c < int64_t{0}) {
      return nullptr;
    } else {
      return xao_find(c, xao_eg_uf(eg));
    }
  } else if (al_eq(tag, al_sym("plit"))) {
    const auto hit = al_map_get_or(xao_eg_hcons(eg), al_cons(al_sym("leaf"), al_tail(repl)), int64_t{-1});
    if (hit < int64_t{0}) {
      return nullptr;
    } else {
      return xao_find(hit, xao_eg_uf(eg));
    }
  } else if (al_eq(tag, al_sym("papp"))) {
    const auto ra = xao_rhs_resolve_args(al_nth(int64_t{2}, repl), env, eg, nullptr);
    if (al_is_null(al_head(ra))) {
      return nullptr;
    } else {
      const auto hit = al_map_get_or(xao_eg_hcons(eg), al_list(al_sym("app"), al_nth(int64_t{1}, repl), al_tail(ra)), int64_t{-1});
      if (hit < int64_t{0}) {
        return nullptr;
      } else {
        return xao_find(hit, xao_eg_uf(eg));
      }
    }
  } else {
    return nullptr;
  }
}

/// Match record: (vec cid env pat repl rname dir is-bidi pure-vars int-reqs)
[[nodiscard]] AlVal xao_queue_envs(auto envs, auto cid, auto pat, auto repl, auto rname, auto dir, auto is_bidi, auto pure_vars, auto reqs, auto eg, auto acc) {
  if (al_is_null(envs)) {
    return acc;
  } else {
    const auto env = al_head(envs);
    const auto rcid = xao_rhs_resolve(repl, env, al_narrow<std::vector<AlVal>>(eg));
    if ((!al_is_null(rcid)) && (rcid == cid)) {
      return xao_queue_envs(
        al_tail(envs),
        cid,
        pat,
        repl,
        rname,
        dir,
        is_bidi,
        pure_vars,
        reqs,
        eg,
        acc
      );
    } else {
      const auto m = std::vector<AlVal>{cid, env, pat, repl, rname, dir, is_bidi, pure_vars, reqs};
      return xao_queue_envs(
        al_tail(envs),
        cid,
        pat,
        repl,
        rname,
        dir,
        is_bidi,
        pure_vars,
        reqs,
        eg,
        al_cons(m, acc)
      );
    }
  }
}

/// Run e-matching from every op-indexed root e-node matching a law's top-level operator.
[[nodiscard]] AlVal xao_ematch_root_nids(auto nids, auto pargs, auto parglen, auto pat, auto repl, auto rname, auto dir, auto is_bidi, auto pure_vars, auto reqs, auto empty_env, auto eg, auto acc) {
  if (al_is_null(nids)) {
    return acc;
  } else {
    const auto nid = al_head(nids);
    const auto enode = xao_nd_enode(al_narrow<std::vector<AlVal>>(al_get(xao_eg_raw(al_narrow<std::vector<AlVal>>(eg)), nid)));
    const auto args = al_head(al_tail(al_tail(enode)));
    if (xao_list_len_eq_fast(args, al_narrow<int64_t>(parglen))) {
      const auto cid = xao_find(nid, xao_eg_uf(al_narrow<std::vector<AlVal>>(eg)));
      const auto envs = xao_ematch_args(
        al_narrow<std::vector<AlVal>>(pargs),
        args,
        std::vector<XaoSymIntMap>{empty_env},
        al_narrow<std::vector<AlVal>>(eg)
      );
      const auto nacc = xao_queue_envs(envs, cid, pat, repl, rname, dir, is_bidi, pure_vars, reqs, eg, acc);
      return xao_ematch_root_nids(
        al_tail(nids),
        pargs,
        parglen,
        pat,
        repl,
        rname,
        dir,
        is_bidi,
        pure_vars,
        reqs,
        empty_env,
        eg,
        nacc
      );
    } else {
      return xao_ematch_root_nids(
        al_tail(nids),
        pargs,
        parglen,
        pat,
        repl,
        rname,
        dir,
        is_bidi,
        pure_vars,
        reqs,
        empty_env,
        eg,
        acc
      );
    }
  }
}

/// Collect non-redundant matches, skipping unavailable heads or literals before scanning e-classes.
[[nodiscard]] std::vector<std::vector<AlVal>> xao_ematch_rule_dir(std::vector<AlVal> dr, XaoSymIntMap empty_env, std::vector<AlVal> eg, XaoShadowSet shadow) {
  const auto pat = al_at_c<2>(dr);
  const auto tag = al_head(pat);
  const auto hc = xao_eg_hcons(eg);
  const auto repl = al_at_c<3>(dr);
  if (al_eq(tag, al_sym("papp"))) {
    const auto nids = al_get(xao_eg_opnids(eg), al_head(al_tail(pat)));
    if (al_is_null(nids) ||
      (!(xao_all_match_literals_p(al_at_c<10>(dr), hc))) ||
      (!(xao_match_heads_present_p(al_at_c<11>(dr), xao_eg_opnids(eg)))) ||
      al_truthy(xao_pat_uses_shadow_p(pat, shadow)) ||
      al_truthy(xao_pat_uses_shadow_p(repl, shadow))) {
      return {};
    } else {
      return xao_ematch_root_nids(
        nids,
        al_head(al_tail(al_tail(pat))),
        al_at_c<9>(dr),
        pat,
        repl,
        al_at_c<4>(dr),
        al_at_c<5>(dr),
        al_at_c<6>(dr),
        al_at_c<7>(dr),
        al_at_c<8>(dr),
        empty_env,
        eg,
        nullptr
      );
    }
  } else if (al_eq(tag, al_sym("plit"))) {
    const auto hit = al_get(hc, al_cons(al_sym("leaf"), al_tail(pat)));
    if (al_is_null(hit) ||
      al_truthy(xao_pat_uses_shadow_p(pat, shadow)) ||
      al_truthy(xao_pat_uses_shadow_p(repl, shadow))) {
      return {};
    } else {
      const auto cid = xao_find(hit, xao_eg_uf(eg));
      return xao_queue_envs(
        al_list(empty_env),
        cid,
        pat,
        repl,
        al_at_c<4>(dr),
        al_at_c<5>(dr),
        al_at_c<6>(dr),
        al_at_c<7>(dr),
        al_at_c<8>(dr),
        eg,
        nullptr
      );
    }
  } else {
    return {};
  }
}

/// Detect symmetric binary commutativity laws (op x y) <-> (op y x) to avoid redundant backward matching.
[[nodiscard]] bool xao_comm_swap_p(auto lhs, auto rhs) {
  if (!(al_eq(al_head(lhs), al_sym("papp")) &&
    al_eq(al_head(rhs), al_sym("papp")) &&
    al_eq(al_nth(int64_t{1}, lhs), al_nth(int64_t{1}, rhs)))) {
    return false;
  } else {
    const auto la = al_nth(int64_t{2}, lhs);
    const auto ra = al_nth(int64_t{2}, rhs);
    return (xao_list_len_eq_fast(la, int64_t{2}) &&
      xao_list_len_eq_fast(ra, int64_t{2}) &&
      al_eq(al_head(al_nth(int64_t{0}, la)), al_sym("pvar")) &&
      al_eq(al_head(al_nth(int64_t{1}, la)), al_sym("pvar")) &&
      al_equal(al_nth(int64_t{0}, la), al_nth(int64_t{1}, ra)) &&
      al_equal(al_nth(int64_t{1}, la), al_nth(int64_t{0}, ra)));
  }
}

/// Pre-indexed law bundle (vec 'law-idx op-rules lit-rules rel-ops law-map empty-map):
/// eliminates O(|laws|) scans per saturation iteration while preserving exact rule order.
[[nodiscard]] int64_t xao_rule_tier(bool is_bidi, int64_t lsz, int64_t rsz) {
  if (!is_bidi) {
    return int64_t{1};
  } else if (rsz <= lsz) {
    return int64_t{2};
  } else {
    return int64_t{3};
  }
}

/// Record cheap atomic literal keys that must exist before an application pattern can match.
/// Leave compound literals to the matcher so a precheck cannot force a deep structural lookup.
[[nodiscard]] std::vector<AlVal> xao_dir_literal_keys(std::vector<AlVal> pats, std::vector<AlVal> acc) {
  if (al_list_empty(pats)) {
    return acc;
  } else {
    const auto p = al_head(pats);
    const auto xar_case_k = al_head(p);
    if (al_equal(xar_case_k, al_sym("plit"))) {
      const auto v = al_tail(p);
      return xao_dir_literal_keys(
        al_tail(pats),
        al_if((al_is_sym(v) || al_is_int(v) || al_is_null(v) || al_eq(v, true)), [&]() { return al_cons(al_cons(al_sym("leaf"), v), acc); }, [&]() { return acc; })
      );
    } else if (al_equal(xar_case_k, al_sym("papp"))) {
      return xao_dir_literal_keys(
        al_tail(pats),
        xao_dir_literal_keys(al_head(al_tail(al_tail(p))), acc)
      );
    } else {
      return xao_dir_literal_keys(al_tail(pats), acc);
    }
  }
}

/// A missing literal prevents all matches; present literals still need the normal class and shadow checks.
[[nodiscard]] bool xao_all_match_literals_p(std::vector<AlVal> keys, XaoHconsMap hc) {
  return (al_list_empty(keys) ||
    (al_has(hc, al_head(keys)) && xao_all_match_literals_p(al_tail(keys), hc)));
}

/// Record operators required by nested application patterns, not heads from the replacement.
// local
[[nodiscard]] XaoSymList xao_dir_match_heads(std::vector<AlVal> pats, XaoSymList acc) {
  if (al_list_empty(pats)) {
    return acc;
  } else {
    const auto p = al_head(pats);
    if (al_eq(al_head(p), al_sym("papp"))) {
      return xao_dir_match_heads(
        al_tail(pats),
        xao_dir_match_heads(al_head(al_tail(al_tail(p))), al_cons(al_head(al_tail(p)), acc))
      );
    } else {
      return xao_dir_match_heads(al_tail(pats), acc);
    }
  }
}

/// A nested application cannot match unless its head occurs in some canonical e-node.
// local
[[nodiscard]] bool xao_match_heads_present_p(XaoSymList heads, XaoOpnidsMap opnids) {
  return (al_is_null(heads) ||
    (al_has(opnids, al_head(heads)) && xao_match_heads_present_p(al_tail(heads), opnids)));
}

/// Pack one directed rewrite rule with its precomputed arity, literal keys and nested heads.
[[nodiscard]] std::vector<AlVal> xao_make_dir_rule(int64_t ridx, int64_t tier, auto pat, auto repl, AlSym rname, AlSym dir, bool is_bidi, XaoSymList pure_vars, XaoReqList reqs) {
  const auto pargs = al_if(al_eq(al_head(pat), al_sym("papp")), [&]() { return al_head(al_tail(al_tail(pat))); }, [&]() { return nullptr; });
  return std::vector<AlVal>{
    ridx,
    tier,
    pat,
    repl,
    rname,
    dir,
    is_bidi,
    pure_vars,
    reqs,
    xao_proper_list_len(pargs),
    xao_dir_literal_keys(pargs, {}),
    xao_dir_match_heads(pargs, nullptr),
  };
}

/// Insert a directed rule into the operator-keyed map (for `'papp` patterns) or literal-rule list (for `'plit` patterns) and mark its head op relevant.
[[nodiscard]] std::tuple<XaoOpRulesMap, std::vector<std::vector<AlVal>>, XaoSymSet> xao_index_add_dr(std::vector<AlVal> dr, XaoOpRulesMap op_rules, std::vector<std::vector<AlVal>> lit_rules, XaoSymSet rel_ops) {
  const auto pat = al_at_c<2>(dr);
  const auto tag = al_head(pat);
  if (al_eq(tag, al_sym("papp"))) {
    const auto op = al_nth(int64_t{1}, pat);
    const auto old = al_map_get_or(op_rules, op, nullptr);
    return std::make_tuple(al_put(op_rules, op, al_cons(dr, old)), lit_rules, al_put(rel_ops, op, true));
  } else if (al_eq(tag, al_sym("plit"))) {
    return std::make_tuple(op_rules, al_cons(dr, lit_rules), rel_ops);
  } else {
    return std::make_tuple(op_rules, lit_rules, rel_ops);
  }
}

/// Reverse every bucket list in `src` into `dst` so indexed rules stay in original declaration order.
// !unique: dst: (!map k (list v)), -> (!map k (list v))
template <typename K = AlVal, typename V = AlVal>
[[nodiscard]] std::unordered_map<K, std::vector<V>> xao_reverse_map_lists(std::vector<K> ks, std::unordered_map<K, std::vector<V>> src, std::unordered_map<K, std::vector<V>> dst) {
  if (al_list_empty(ks)) {
    return dst;
  } else {
    const auto key = al_head(ks);
    return xao_reverse_map_lists(
      al_tail(ks),
      src,
      al_put(dst, key, al_reverse(al_map_get_or(src, key, nullptr)))
    );
  }
}

/// Seed the relevant-operator map with the constant-foldable fixnum ops (`fx+`, `fx-`, `fx*`) so pure fixnum
/// arithmetic always enters the e-graph.
[[nodiscard]] XaoSymSet xao_add_cf_ops(XaoSymSet m) {
  return al_put(al_put(al_put(m, al_sym("fx+"), true), al_sym("fx-"), true), al_sym("fx*"), true);
}

/// Compile parsed laws into forward and (for non-swap bidirectional laws) backward directed rules indexed by head operator and law name.
[[nodiscard]] std::vector<AlVal> xao_build_law_index_loop(std::vector<std::vector<AlVal>> laws, int64_t ridx, XaoOpRulesMap op_rules, std::vector<std::vector<AlVal>> lit_rules, XaoSymSet rel_ops, XaoUniqLawMap law_map) {
  if (al_list_empty(laws)) {
    const auto rev_op = xao_reverse_map_lists(al_map_keys(op_rules), op_rules, AlMap{});
    return std::vector<AlVal>{
      al_sym("law-idx"),
      rev_op,
      al_reverse(lit_rules),
      xao_add_cf_ops(rel_ops),
      law_map,
      AlMap{},
    };
  } else {
    const auto law = al_head(laws);
    const auto rname = xao_law_name(law);
    const auto is_bidi = xao_law_bidi(law);
    const auto lhs = xao_law_lhs(law);
    const auto rhs = xao_law_rhs(law);
    const auto lsz = xao_law_lhs_sz(law);
    const auto rsz = xao_law_rhs_sz(law);
    const XaoUniqLawMap lm1 = al_put(law_map, rname, law);
    const auto dr_fwd = xao_make_dir_rule(
      ridx,
      xao_rule_tier(al_truthy(is_bidi), lsz, rsz),
      lhs,
      rhs,
      rname,
      al_sym("fwd"),
      al_truthy(is_bidi),
      xao_law_fwd_pure(law),
      xao_law_fwd_reqs(law)
    );
    const auto [or1, lr1, ro1] = xao_index_add_dr(dr_fwd, op_rules, lit_rules, rel_ops);
    if (al_truthy(is_bidi) && (!(xao_comm_swap_p(lhs, rhs)))) {
      const auto dr_bwd = xao_make_dir_rule(
        al_fx_add(ridx, int64_t{1}),
        xao_rule_tier(true, rsz, lsz),
        rhs,
        lhs,
        rname,
        al_sym("bwd"),
        true,
        xao_law_bwd_pure(law),
        xao_law_bwd_reqs(law)
      );
      const auto [or2, lr2, ro2] = xao_index_add_dr(dr_bwd, or1, lr1, ro1);
      return xao_build_law_index_loop(al_tail(laws), al_fx_add(ridx, int64_t{2}), or2, lr2, ro2, lm1);
    } else {
      return xao_build_law_index_loop(al_tail(laws), al_fx_add(ridx, int64_t{2}), or1, lr1, ro1, lm1);
    }
  }
}

/// Build the `'law-idx` dispatch structure indexing all active laws by head operator, literal patterns, relevant ops, and name.
[[nodiscard]] std::vector<AlVal> xao_build_law_index(std::vector<std::vector<AlVal>> laws) {
  return xao_build_law_index_loop(laws, int64_t{0}, AlMap{}, {}, AlMap{}, AlMap{});
}

/// Return `laws` unchanged if already indexed as a `'law-idx` vector, otherwise build the index on demand.
[[nodiscard]] std::vector<AlVal> xao_ensure_law_index(auto laws) {
  if (al_is_vec(laws) && al_eq(al_at_c<0>(laws), al_sym("law-idx"))) {
    return al_narrow<std::vector<AlVal>>(laws);
  } else {
    return xao_build_law_index(al_narrow<std::vector<std::vector<AlVal>>>(laws));
  }
}

/// Merge two rule-index-sorted directed-rule lists while preserving deterministic declaration order across operators.
[[nodiscard]] std::vector<std::vector<AlVal>> xao_merge_two_dr(std::vector<std::vector<AlVal>> a, std::vector<std::vector<AlVal>> b, std::vector<std::vector<AlVal>> acc) {
  if (al_list_empty(a)) {
    return xao_rev_append(acc, b);
  } else if (al_list_empty(b)) {
    return xao_rev_append(acc, a);
  } else if (al_at_c<0>(al_head(a)) < al_at_c<0>(al_head(b))) {
    return xao_merge_two_dr(al_tail(a), b, al_cons(al_head(a), acc));
  } else {
    return xao_merge_two_dr(a, al_tail(b), al_cons(al_head(b), acc));
  }
}

/// K-way fold that merges active per-operator directed-rule lists into one index-ordered stream.
[[nodiscard]] std::vector<std::vector<AlVal>> xao_merge_dr_lists(std::vector<std::vector<std::vector<AlVal>>> lists, std::vector<std::vector<AlVal>> acc) {
  if (al_list_empty(lists)) {
    return acc;
  } else {
    return xao_merge_dr_lists(al_tail(lists), xao_merge_two_dr(acc, al_head(lists), {}));
  }
}

/// Gather directed-rule buckets for unshadowed operators actually present in the current e-graph.
[[nodiscard]] std::vector<std::vector<std::vector<AlVal>>> xao_collect_active_dr_lists(XaoSymList ops, XaoOpRulesMap op_rules, XaoShadowSet shadow, std::vector<std::vector<std::vector<AlVal>>> acc) {
  if (al_is_null(ops)) {
    return acc;
  } else {
    const auto op = al_head(ops);
    if (al_has(shadow, op)) {
      return xao_collect_active_dr_lists(al_tail(ops), op_rules, shadow, acc);
    } else {
      const auto rs = al_map_get_or(op_rules, op, nullptr);
      if (al_is_null(rs)) {
        return xao_collect_active_dr_lists(al_tail(ops), op_rules, shadow, acc);
      } else {
        return xao_collect_active_dr_lists(al_tail(ops), op_rules, shadow, al_cons(rs, acc));
      }
    }
  }
}

/// Run e-matching over the active directed rules and bucket hits into shrinking (tier 1), neutral (tier 2), and expanding (tier 3) priority queues.
[[nodiscard]] AlVal xao_match_active_drs(auto drs, auto empty_env, auto eg, auto shadow, auto t1, auto t2, auto t3) {
  if (al_is_null(drs)) {
    if (al_is_null(t1) && al_is_null(t2) && al_is_null(t3)) {
      return nullptr;
    } else {
      return xao_rev_append(t1, xao_rev_append(t2, al_reverse(t3)));
    }
  } else {
    const auto dr = al_head(drs);
    const auto tier = al_at_c<1>(dr);
    const auto hits = xao_ematch_rule_dir(
      dr,
      al_narrow<XaoSymIntMap>(empty_env),
      al_narrow<std::vector<AlVal>>(eg),
      al_narrow<XaoShadowSet>(shadow)
    );
    if (al_list_empty(hits)) {
      return xao_match_active_drs(al_tail(drs), empty_env, eg, shadow, t1, t2, t3);
    } else if (tier == int64_t{1}) {
      return xao_match_active_drs(
        al_tail(drs),
        empty_env,
        eg,
        shadow,
        xao_rev_append(hits, t1),
        t2,
        t3
      );
    } else if (tier == int64_t{2}) {
      return xao_match_active_drs(
        al_tail(drs),
        empty_env,
        eg,
        shadow,
        t1,
        xao_rev_append(hits, t2),
        t3
      );
    } else {
      return xao_match_active_drs(
        al_tail(drs),
        empty_env,
        eg,
        shadow,
        t1,
        t2,
        xao_rev_append(hits, t3)
      );
    }
  }
}

/// Collect all tiered e-graph rewrite matches for the current iteration using only literal rules and unshadowed operators present in `eg`.
[[nodiscard]] AlVal xao_collect_matches_indexed(auto law_idx, auto eg, auto shadow) {
  const auto op_rules = al_at_c<1>(law_idx);
  const auto lit_rules = al_at_c<2>(law_idx);
  const auto empty_env = al_at_c<5>(law_idx);
  const auto rlists0 = al_if(al_is_null(lit_rules), [&]() { return nullptr; }, [&]() { return al_list(lit_rules); });
  const auto rlists = xao_collect_active_dr_lists(
    al_map_keys(xao_eg_opnids(al_narrow<std::vector<AlVal>>(eg))),
    op_rules,
    al_narrow<XaoShadowSet>(shadow),
    rlists0
  );
  if (al_list_empty(rlists)) {
    return nullptr;
  } else if (al_list_empty(al_tail(rlists))) {
    return xao_match_active_drs(al_head(rlists), empty_env, eg, shadow, nullptr, nullptr, nullptr);
  } else {
    const auto merged = xao_merge_dr_lists(al_tail(rlists), al_head(rlists));
    return xao_match_active_drs(merged, empty_env, eg, shadow, nullptr, nullptr, nullptr);
  }
}

/// Concretize matched env vars -> smallest AST-size nid in each e-class
[[nodiscard]] AlVal xao_nd_size_eval(auto nd) {
  const auto sz = xao_nd_size(al_narrow<std::vector<AlVal>>(nd));
  if (sz >= int64_t{0}) {
    return sz;
  } else {
    return xao_ast_size(xao_nd_expr(al_narrow<std::vector<AlVal>>(nd)));
  }
}

/// Select the smallest AST-size concrete node ID in an e-class (breaking ties by lower ID).
[[nodiscard]] int64_t xao_scan_min_nid(XaoIntList nids, int64_t bnid, int64_t bsz, XaoRawTable rawtbl) {
  if (al_is_null(nids)) {
    return bnid;
  } else {
    const auto n = al_head(nids);
    const auto sz = xao_nd_size_eval(al_get(rawtbl, n));
    if ((sz < bsz) || ((sz == bsz) && (n < bnid))) {
      return xao_scan_min_nid(al_tail(nids), n, sz, rawtbl);
    } else {
      return xao_scan_min_nid(al_tail(nids), bnid, bsz, rawtbl);
    }
  }
}

/// Pick the minimal-AST concrete representative node ID from an e-class for proof-safe instantiation.
[[nodiscard]] int64_t xao_pick_min_nid(int64_t cid, std::vector<AlVal> eg) {
  const auto rcid = xao_find(cid, xao_eg_uf(eg));
  const auto nids = al_map_get_or(xao_eg_classes(eg), rcid, nullptr);
  if (al_is_null(nids)) {
    return rcid;
  } else if (al_is_null(al_tail(nids))) {
    return al_head(nids);
  } else {
    const auto rawtbl = xao_eg_raw(eg);
    const auto n0 = al_head(nids);
    return xao_scan_min_nid(al_tail(nids), n0, xao_nd_size_eval(al_get(rawtbl, n0)), rawtbl);
  }
}

/// Map every matched pattern variable from its e-class ID to a minimal concrete node ID.
[[nodiscard]] XaoUniqSymIntMap xao_concretize_env_loop(XaoSymList keys, XaoSymIntMap env, std::vector<AlVal> eg, XaoUniqSymIntMap acc) {
  if (al_is_null(keys)) {
    return acc;
  } else {
    const auto v = al_head(keys);
    const auto cid = al_get(env, v);
    const auto nid = xao_pick_min_nid(cid, eg);
    return xao_concretize_env_loop(al_tail(keys), env, eg, al_put(acc, v, nid));
  }
}

/// Verify cached purity of all concretized pattern variables required pure by a rewrite rule under `tctx`.
[[nodiscard]] bool xao_check_cenv_pure_ctx(XaoSymList pvars, XaoSymIntMap cenv, XaoRawTable rawtbl, XaoShadowSet shadow, auto impure_fns, auto tctx) {
  if (al_is_null(pvars)) {
    return true;
  } else {
    const auto v = al_head(pvars);
    const auto nid = al_map_get_or(cenv, v, int64_t{-1});
    if (nid < int64_t{0}) {
      return false;
    } else {
      const auto nd = al_get(rawtbl, nid);
      const auto p = xao_nd_pure(nd);
      if (al_eq(p, true)) {
        return xao_check_cenv_pure_ctx(al_tail(pvars), cenv, rawtbl, shadow, impure_fns, tctx);
      } else if (al_is_null(p) && al_is_null(tctx)) {
        return false;
      } else if (al_truthy(xao_pure_expr_sh_ctx_p(xao_nd_expr(nd), shadow, impure_fns, tctx))) {
        return xao_check_cenv_pure_ctx(al_tail(pvars), cenv, rawtbl, shadow, impure_fns, tctx);
      } else {
        return false;
      }
    }
  }
}

/// Verify cached purity of all concretized pattern variables required pure by a rewrite rule.
[[nodiscard]] bool xao_check_cenv_pure(XaoSymList pvars, XaoSymIntMap cenv, XaoRawTable rawtbl, XaoShadowSet shadow, auto impure_fns) {
  return xao_check_cenv_pure_ctx(pvars, cenv, rawtbl, shadow, impure_fns, nullptr);
}

/// Verify type and totality guards on the concrete expressions chosen for a matched rewrite under `tctx`.
[[nodiscard]] bool xao_check_cenv_reqs_ctx(XaoReqList reqs, XaoSymIntMap cenv, XaoRawTable rawtbl, XaoShadowSet shadow, XaoSymAnyMap int_vars, auto tctx) {
  if (al_is_null(reqs)) {
    return true;
  } else {
    const auto rq = al_head(reqs);
    const auto v = al_head(rq);
    const auto kind = al_tail(rq);
    const auto nid = al_map_get_or(cenv, v, int64_t{-1});
    if (nid < int64_t{0}) {
      return false;
    } else {
      const auto nd = al_get(rawtbl, nid);
      if (al_is_null(nd)) {
        return false;
      } else if (al_truthy(xao_expr_satisfies_req_ctx_p(xao_nd_expr(nd), kind, shadow, int_vars, tctx))) {
        return xao_check_cenv_reqs_ctx(al_tail(reqs), cenv, rawtbl, shadow, int_vars, tctx);
      } else {
        return false;
      }
    }
  }
}

/// Verify type and totality guards on the concrete expressions chosen for a matched rewrite.
[[nodiscard]] bool xao_check_cenv_reqs(XaoReqList reqs, XaoSymIntMap cenv, XaoRawTable rawtbl, XaoShadowSet shadow, XaoSymAnyMap int_vars) {
  return xao_check_cenv_reqs_ctx(reqs, cenv, rawtbl, shadow, int_vars, nullptr);
}

/// Concrete expression of every bound law variable of a concretized e-match.
[[nodiscard]] AlVal xao_cenv_exprs(auto ks, XaoSymIntMap cenv, XaoRawTable rawtbl, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto nd = al_get(rawtbl, al_get(cenv, al_head(ks)));
    return xao_cenv_exprs(
      al_tail(ks),
      cenv,
      rawtbl,
      al_if(al_is_null(nd), [&]() { return acc; }, [&]() { return al_put(acc, al_head(ks), xao_nd_expr(nd)); })
    );
  }
}

/// Return true if any concretized e-match variable maps to a potentially non-i64 expression under `shadow`, `int-vars`, and `tctx`.
[[nodiscard]] bool xao_cenv_has_non_int_ctx_p(auto ks, XaoSymIntMap cenv, XaoRawTable rawtbl, XaoShadowSet shadow, XaoSymAnyMap int_vars, auto tctx) {
  if (al_is_null(ks)) {
    return false;
  } else {
    const auto nd = al_get(rawtbl, al_get(cenv, al_head(ks)));
    if ((!al_is_null(nd)) &&
      al_truthy(xao_expr_may_be_non_int_ctx_p(xao_nd_expr(nd), shadow, int_vars, tctx))) {
      return true;
    } else {
      return xao_cenv_has_non_int_ctx_p(al_tail(ks), cenv, rawtbl, shadow, int_vars, tctx);
    }
  }
}

/// Return true if any concretized e-match variable maps to a potentially non-i64 expression under `shadow` and `int-vars`.
[[nodiscard]] bool xao_cenv_has_non_int_p(auto ks, XaoSymIntMap cenv, XaoRawTable rawtbl, XaoShadowSet shadow, XaoSymAnyMap int_vars) {
  return xao_cenv_has_non_int_ctx_p(ks, cenv, rawtbl, shadow, int_vars, nullptr);
}

/// Return true if any concretized e-match variable mentions an `int`- or `num`-typed value under `shadow` and `tctx`.
[[nodiscard]] bool xao_cenv_has_nonfix_typed_ctx_p(auto ks, XaoSymIntMap cenv, XaoRawTable rawtbl, XaoShadowSet shadow, XaoSymAnyMap int_vars, auto tctx) {
  if (al_is_null(ks)) {
    return false;
  } else {
    const auto nd = al_get(rawtbl, al_get(cenv, al_head(ks)));
    if ((!al_is_null(nd)) &&
      al_truthy(xao_expr_has_nonfix_typed_ctx_p(xao_nd_expr(nd), shadow, int_vars, tctx))) {
      return true;
    } else {
      return xao_cenv_has_nonfix_typed_ctx_p(al_tail(ks), cenv, rawtbl, shadow, int_vars, tctx);
    }
  }
}

/// Return true if any concretized e-match variable mentions an `int`- or `num`-typed value.
[[nodiscard]] bool xao_cenv_has_nonfix_typed_p(auto ks, XaoSymIntMap cenv, XaoRawTable rawtbl, XaoSymAnyMap int_vars) {
  return xao_cenv_has_nonfix_typed_ctx_p(ks, cenv, rawtbl, AlMap{}, int_vars, nullptr);
}

/// E-graph form of xao-law-type-ok-k-ctx-p on the match's concrete expressions under `tctx`, with the same
/// fail-closed T11 exact-int gate in front of the i64 guard.
[[nodiscard]] bool xao_match_type_ok_ctx_p(auto rname, auto repl, XaoSymIntMap cenv, XaoRawTable rawtbl, XaoShadowSet shadow, XaoSymAnyMap int_vars, auto k, auto tctx) {
  if ((!al_truthy(xao_exact_int_safe_law_p(rname))) &&
    xao_cenv_has_nonfix_typed_ctx_p(al_map_keys(cenv), cenv, rawtbl, shadow, int_vars, tctx)) {
    return false;
  } else if (al_truthy(xao_i64_law_p(rname)) &&
    xao_cenv_has_non_int_ctx_p(al_map_keys(cenv), cenv, rawtbl, shadow, int_vars, tctx)) {
    return false;
  } else if (al_truthy(xao_type_narrowing_law_p(rname)) && al_is_null(k)) {
    return false;
  } else if (al_truthy(xao_type_narrowing_law_p(rname)) ||
    al_eq(rname, al_sym("if-true")) ||
    al_eq(rname, al_sym("if-false"))) {
    const auto xenv = xao_cenv_exprs(al_map_keys(cenv), cenv, rawtbl, AlMap{});
    const auto res = xao_subst_sexp(repl, xenv);
    return (al_truthy(al_head(res)) &&
      al_truthy(xao_law_type_ok_k_ctx_p(rname, xenv, al_tail(res), shadow, int_vars, k, tctx)));
  } else {
    return true;
  }
}

/// E-graph form of xao-law-type-ok-k-p without extra effect/alias context.
[[nodiscard]] bool xao_match_type_ok_p(auto rname, auto repl, XaoSymIntMap cenv, XaoRawTable rawtbl, XaoShadowSet shadow, XaoSymAnyMap int_vars, auto k) {
  return xao_match_type_ok_ctx_p(rname, repl, cenv, rawtbl, shadow, int_vars, k, nullptr);
}

/// Recursively intern substituted argument patterns into the e-graph.
[[nodiscard]] std::tuple<XaoIntList, std::vector<AlVal>> xao_intern_subst_list(std::vector<AlVal> pats, XaoSymIntMap cenv, std::vector<AlVal> eg, auto impure_fns, XaoShadowSet shadow, XaoIntList acc) {
  if (al_list_empty(pats)) {
    return std::make_tuple(al_reverse(acc), eg);
  } else {
    const auto [cid, eg1] = xao_intern_subst(al_head(pats), cenv, eg, impure_fns, shadow);
    return xao_intern_subst_list(al_tail(pats), cenv, eg1, impure_fns, shadow, al_cons(cid, acc));
  }
}

/// Instantiate and intern a compiled pattern under a concrete node-ID substitution.
[[nodiscard]] std::tuple<int64_t, std::vector<AlVal>> xao_intern_subst(auto pat, XaoSymIntMap cenv, std::vector<AlVal> eg, auto impure_fns, XaoShadowSet shadow) {
  const auto tag = al_head(pat);
  if (al_eq(tag, al_sym("pvar"))) {
    return std::make_tuple(al_narrow<int64_t>(al_get(cenv, al_tail(pat))), eg);
  } else if (al_eq(tag, al_sym("plit"))) {
    return xao_intern_raw(al_cons(al_sym("leaf"), al_tail(pat)), eg, impure_fns, shadow);
  } else if (al_eq(tag, al_sym("papp"))) {
    const auto [cids, eg1] = xao_intern_subst_list(al_nth(int64_t{2}, pat), cenv, eg, impure_fns, shadow, nullptr);
    return xao_intern_raw(
      al_list(al_sym("app"), al_nth(int64_t{1}, pat), cids),
      eg1,
      impure_fns,
      shadow
    );
  } else {
    return std::make_tuple(int64_t{0}, eg);
  }
}

/// Tag a node's canonical hash-cons entry as reduced so extraction prefers the simplified result on cost ties.
[[nodiscard]] std::vector<AlVal> xao_mark_reduced(int64_t nid, std::vector<AlVal> eg) {
  const auto nd = al_get(xao_eg_raw(eg), nid);
  const auto cn = xao_canon_enode(xao_nd_enode(nd), xao_eg_uf(eg));
  const auto target = al_map_get_or(xao_eg_hcons(eg), cn, nid);
  return std::vector<AlVal>{
    xao_eg_next(eg),
    xao_eg_uf(eg),
    xao_eg_raw(eg),
    xao_eg_hcons(eg),
    xao_eg_classes(eg),
    xao_eg_pedges(eg),
    al_put(xao_eg_reduced(eg), target, true),
    xao_eg_opnids(eg),
  };
}

/// Guard-check, concretize, intern, and union one e-match under the node cap and effect/alias context `tctx`.
[[nodiscard]] std::tuple<AlVal, AlVal> xao_apply_one_match_ctx(auto m, auto node_cap, auto eg, auto impure_fns, auto shadow, auto int_vars, auto rctx, auto tctx) {
  const auto hardcap = al_fx_mul(node_cap, int64_t{4});
  if ((node_cap <= int64_t{0}) || (xao_eg_next(al_narrow<std::vector<AlVal>>(eg)) >= hardcap)) {
    return std::make_tuple(nullptr, eg);
  } else {
    const auto cid = xao_find(al_at_c<0>(m), xao_eg_uf(al_narrow<std::vector<AlVal>>(eg)));
    const auto env = al_at_c<1>(m);
    const auto pat = al_at_c<2>(m);
    const auto repl = al_at_c<3>(m);
    const auto rname = al_at_c<4>(m);
    const auto dir = al_at_c<5>(m);
    const auto is_bidi = al_at_c<6>(m);
    const auto pvars = al_at_c<7>(m);
    const auto reqs = al_at_c<8>(m);
    const auto rcid = xao_rhs_resolve(repl, env, al_narrow<std::vector<AlVal>>(eg));
    if ((!al_is_null(rcid)) && (rcid == cid)) {
      return std::make_tuple(nullptr, eg);
    } else if (al_is_null(rcid) && (al_len(xao_eg_hcons(al_narrow<std::vector<AlVal>>(eg))) >= node_cap)) {
      return std::make_tuple(nullptr, eg);
    } else {
      const auto cenv = xao_concretize_env_loop(
        al_map_keys(env),
        env,
        al_narrow<std::vector<AlVal>>(eg),
        AlMap{}
      );
      if (!(xao_check_cenv_pure_ctx(
          pvars,
          cenv,
          xao_eg_raw(al_narrow<std::vector<AlVal>>(eg)),
          al_narrow<XaoShadowSet>(shadow),
          impure_fns,
          tctx
        ) &&
        xao_check_cenv_reqs_ctx(
          reqs,
          cenv,
          xao_eg_raw(al_narrow<std::vector<AlVal>>(eg)),
          al_narrow<XaoShadowSet>(shadow),
          al_narrow<XaoSymAnyMap>(int_vars),
          tctx
        ) &&
        xao_match_type_ok_ctx_p(
          rname,
          repl,
          cenv,
          xao_eg_raw(al_narrow<std::vector<AlVal>>(eg)),
          al_narrow<XaoShadowSet>(shadow),
          al_narrow<XaoSymAnyMap>(int_vars),
          [&]() -> AlVal {
            if ((!al_is_null(rctx)) &&
              (cid == xao_find(al_head(rctx), xao_eg_uf(al_narrow<std::vector<AlVal>>(eg))))) {
              return al_tail(rctx);
            } else {
              return nullptr;
            }
          }(),
          tctx
        ))) {
        return std::make_tuple(nullptr, eg);
      } else {
        const auto [nidl, eg1] = xao_intern_subst(
          pat,
          cenv,
          al_narrow<std::vector<AlVal>>(eg),
          impure_fns,
          al_narrow<XaoShadowSet>(shadow)
        );
        const auto [nidr, eg2] = xao_intern_subst(repl, cenv, eg1, impure_fns, al_narrow<XaoShadowSet>(shadow));
        const auto eg3 = al_if(al_truthy(is_bidi), [&]() { return eg2; }, [&]() { return xao_mark_reduced(nidl, eg2); });
        const auto rl = xao_find(nidl, xao_eg_uf(eg3));
        const auto rr = xao_find(nidr, xao_eg_uf(eg3));
        if (rl == rr) {
          return std::make_tuple(nullptr, eg3);
        } else {
          const auto edge = std::vector<AlVal>{nidl, nidr, al_sym("rule"), rname, dir};
          return std::make_tuple(true, xao_union_roots(rl, rr, edge, eg3));
        }
      }
    }
  }
}

/// Guard-check, concretize, intern, and union one e-match without extra effect/alias context.
[[nodiscard]] AlVal xao_apply_one_match(auto m, auto node_cap, auto eg, auto impure_fns, auto shadow, auto int_vars, auto rctx) {
  return xao_apply_one_match_ctx(m, node_cap, eg, impure_fns, shadow, int_vars, rctx, nullptr);
}

/// Apply a batch of tiered e-matches to the e-graph under `tctx` and report whether any union occurred.
[[nodiscard]] std::tuple<AlVal, AlVal> xao_apply_matches_loop_ctx(auto matches, auto node_cap, auto eg, auto impure_fns, auto shadow, auto int_vars, auto rctx, auto tctx, auto chg) {
  if (al_is_null(matches)) {
    return std::make_tuple(chg, eg);
  } else {
    const auto [schg, eg1] = xao_apply_one_match_ctx(
      al_head(matches),
      node_cap,
      eg,
      impure_fns,
      shadow,
      int_vars,
      rctx,
      tctx
    );
    return xao_apply_matches_loop_ctx(
      al_tail(matches),
      node_cap,
      eg1,
      impure_fns,
      shadow,
      int_vars,
      rctx,
      tctx,
      al_or(chg, [&]() -> AlVal { return schg; })
    );
  }
}

/// Apply a batch of tiered e-matches to the e-graph and report whether any union occurred.
[[nodiscard]] AlVal xao_apply_matches_loop(auto matches, auto node_cap, auto eg, auto impure_fns, auto shadow, auto int_vars, auto rctx, auto chg) {
  return xao_apply_matches_loop_ctx(
    matches,
    node_cap,
    eg,
    impure_fns,
    shadow,
    int_vars,
    rctx,
    nullptr,
    chg
  );
}

/// Safe constant folding pass inside e-graph saturation
/// Find an exact integer literal leaf node inside an e-class for constant folding.
[[nodiscard]] AlVal xao_find_num_nid(XaoIntList nids, XaoRawTable rawtbl) {
  if (al_is_null(nids)) {
    return nullptr;
  } else {
    const auto nid = al_head(nids);
    const auto enode = xao_nd_enode(al_narrow<std::vector<AlVal>>(al_get(rawtbl, nid)));
    if (al_eq(al_head(enode), al_sym("leaf")) && al_truthy(xao_int_lit_p(al_tail(enode)))) {
      return nid;
    } else {
      return xao_find_num_nid(al_tail(nids), rawtbl);
    }
  }
}

/// Constant-fold a binary arithmetic e-node when both child classes contain exact integer literals.
[[nodiscard]] std::tuple<bool, std::vector<AlVal>> xao_try_fold_nid(AlSym op, int64_t nid, int64_t node_cap, std::vector<AlVal> eg, auto impure_fns, XaoShadowSet shadow) {
  return xao_try_fold_nid_g(op, nid, node_cap, eg, impure_fns, shadow, nullptr);
}

/// Constant-fold one e-node; gen selects the generic + - * evaluator (root exception only) over the fixnum one.
[[nodiscard]] std::tuple<bool, std::vector<AlVal>> xao_try_fold_nid_g(AlSym op, int64_t nid, int64_t node_cap, std::vector<AlVal> eg, auto impure_fns, XaoShadowSet shadow, auto gen) {
  if ((node_cap <= int64_t{0}) ||
    al_has(shadow, op) ||
    (xao_eg_next(eg) >= al_fx_mul(node_cap, int64_t{4}))) {
    return std::make_tuple(false, eg);
  } else {
    const auto enode = xao_nd_enode(al_narrow<std::vector<AlVal>>(al_get(xao_eg_raw(eg), nid)));
    const auto args = al_nth(int64_t{2}, enode);
    if (!(al_truthy(xao_list_len_eq(args, int64_t{2})))) {
      return std::make_tuple(false, eg);
    } else {
      const auto uf = xao_eg_uf(eg);
      const auto cls = xao_eg_classes(eg);
      const auto rawtbl = xao_eg_raw(eg);
      const auto c1 = xao_find(al_nth(int64_t{0}, args), uf);
      const auto c2 = xao_find(al_nth(int64_t{1}, args), uf);
      const auto n1 = xao_find_num_nid(al_narrow<XaoIntList>(al_map_get_or(cls, c1, nullptr)), rawtbl);
      const auto n2 = xao_find_num_nid(al_narrow<XaoIntList>(al_map_get_or(cls, c2, nullptr)), rawtbl);
      if (al_is_null(n1) || al_is_null(n2)) {
        return std::make_tuple(false, eg);
      } else {
        const auto v1 = xao_nd_expr(al_narrow<std::vector<AlVal>>(al_get(rawtbl, n1)));
        const auto v2 = xao_nd_expr(al_narrow<std::vector<AlVal>>(al_get(rawtbl, n2)));
        const auto ev = al_if(al_truthy(gen), [&]() { return xao_eval_generic_fold(op, v1, v2); }, [&]() { return xao_eval_const_fold(op, v1, v2); });
        if (al_is_null(al_head(ev))) {
          return std::make_tuple(false, eg);
        } else {
          const auto res = al_tail(ev);
          const auto rcid = xao_find(nid, uf);
          const auto hit = al_map_get_or(xao_eg_hcons(eg), al_cons(al_sym("leaf"), res), int64_t{-1});
          if ((hit >= int64_t{0}) && (xao_find(hit, uf) == rcid)) {
            return std::make_tuple(false, eg);
          } else if ((hit < int64_t{0}) && (al_len(xao_eg_hcons(eg)) >= node_cap)) {
            return std::make_tuple(false, eg);
          } else {
            const auto [nidl, eg1] = xao_intern_raw(al_list(al_sym("app"), op, al_list(n1, n2)), eg, impure_fns, shadow);
            const auto [nidr, eg2] = xao_intern_raw(al_cons(al_sym("leaf"), res), eg1, impure_fns, shadow);
            const auto eg3 = xao_mark_reduced(nidl, eg2);
            const auto rl = xao_find(nidl, xao_eg_uf(eg3));
            const auto rr = xao_find(nidr, xao_eg_uf(eg3));
            if (rl == rr) {
              return std::make_tuple(false, eg3);
            } else {
              const auto edge = std::vector<AlVal>{
                nidl,
                nidr,
                al_sym("const-fold"),
                al_sym("const-fold"),
                al_sym("fwd"),
              };
              return std::make_tuple(true, xao_union_roots(rl, rr, edge, eg3));
            }
          }
        }
      }
    }
  }
}

/// Attempt constant folding across all e-nodes indexed under one arithmetic operator.
[[nodiscard]] std::tuple<bool, std::vector<AlVal>> xao_fold_op_nids(AlSym op, XaoIntList nids, int64_t node_cap, std::vector<AlVal> eg, auto impure_fns, XaoShadowSet shadow, bool chg) {
  if (al_is_null(nids)) {
    return std::make_tuple(chg, eg);
  } else {
    const auto [schg, eg1] = xao_try_fold_nid(op, al_head(nids), node_cap, eg, impure_fns, shadow);
    return xao_fold_op_nids(
      op,
      al_tail(nids),
      node_cap,
      eg1,
      impure_fns,
      shadow,
      (chg || al_truthy(schg))
    );
  }
}

/// Run constant folding across all foldable unshadowed arithmetic operators.
[[nodiscard]] std::tuple<bool, std::vector<AlVal>> xao_const_fold_ops_loop(XaoSymList ops, int64_t node_cap, std::vector<AlVal> eg, auto impure_fns, XaoShadowSet shadow, bool chg) {
  if (al_is_null(ops)) {
    return std::make_tuple(chg, eg);
  } else {
    const auto op = al_head(ops);
    const auto nids = al_if(al_has(shadow, op), [&]() { return nullptr; }, [&]() { return al_map_get_or(xao_eg_opnids(eg), op, nullptr); });
    if (al_is_null(nids)) {
      return xao_const_fold_ops_loop(al_tail(ops), node_cap, eg, impure_fns, shadow, chg);
    } else {
      const auto [schg, eg1] = xao_fold_op_nids(op, nids, node_cap, eg, impure_fns, shadow, false);
      return xao_const_fold_ops_loop(
        al_tail(ops),
        node_cap,
        eg1,
        impure_fns,
        shadow,
        (chg || al_truthy(schg))
      );
    }
  }
}

/// Execute one saturation constant-folding pass over the fixnum ops fx+, fx- and fx* (see xao-const-fold-op-p).
[[nodiscard]] std::tuple<bool, std::vector<AlVal>> xao_const_fold_pass(int64_t node_cap, std::vector<AlVal> eg, auto impure_fns, XaoShadowSet shadow) {
  return xao_const_fold_ops_loop(
    sexp(al_sym("fx+"), al_sym("fx-"), al_sym("fx*")),
    node_cap,
    eg,
    impure_fns,
    shadow,
    false
  );
}

/// Generic + - * folding restricted to the root e-class of a def body root whose declared return class is i64.
[[nodiscard]] std::tuple<bool, std::vector<AlVal>> xao_root_fold_pass(auto rctx, int64_t node_cap, std::vector<AlVal> eg, auto impure_fns, XaoShadowSet shadow) {
  if (al_is_null(rctx) || (!(al_eq(al_tail(rctx), al_sym("i64"))))) {
    return std::make_tuple(false, eg);
  } else {
    return xao_root_fold_ops(
      sexp(al_sym("+"), al_sym("-"), al_sym("*")),
      al_head(rctx),
      node_cap,
      eg,
      impure_fns,
      shadow,
      false
    );
  }
}

/// Fold the root-class nodes of each unshadowed generic op in turn.
[[nodiscard]] std::tuple<bool, std::vector<AlVal>> xao_root_fold_ops(auto ops, int64_t root_nid, int64_t node_cap, std::vector<AlVal> eg, auto impure_fns, XaoShadowSet shadow, bool chg) {
  if (al_is_null(ops)) {
    return std::make_tuple(chg, eg);
  } else {
    const auto nids = al_if(al_has(shadow, al_head(ops)), [&]() { return nullptr; }, [&]() { return al_map_get_or(xao_eg_opnids(eg), al_head(ops), nullptr); });
    const auto [schg, eg1] = xao_root_fold_nids(
      al_head(ops),
      nids,
      root_nid,
      node_cap,
      eg,
      impure_fns,
      shadow,
      false
    );
    return xao_root_fold_ops(
      al_tail(ops),
      root_nid,
      node_cap,
      eg1,
      impure_fns,
      shadow,
      (chg || al_truthy(schg))
    );
  }
}

/// Fold only those nodes of one generic op that sit in the root e-class.
[[nodiscard]] std::tuple<bool, std::vector<AlVal>> xao_root_fold_nids(AlSym op, XaoIntList nids, int64_t root_nid, int64_t node_cap, std::vector<AlVal> eg, auto impure_fns, XaoShadowSet shadow, bool chg) {
  if (al_is_null(nids)) {
    return std::make_tuple(chg, eg);
  } else if (xao_find(al_head(nids), xao_eg_uf(eg)) == xao_find(root_nid, xao_eg_uf(eg))) {
    const auto [schg, eg1] = xao_try_fold_nid_g(op, al_head(nids), node_cap, eg, impure_fns, shadow, true);
    return xao_root_fold_nids(
      op,
      al_tail(nids),
      root_nid,
      node_cap,
      eg1,
      impure_fns,
      shadow,
      (chg || al_truthy(schg))
    );
  } else {
    return xao_root_fold_nids(op, al_tail(nids), root_nid, node_cap, eg, impure_fns, shadow, chg);
  }
}

/// Check if an e-class already contains an unreduced leaf node (minimum possible cost).
[[nodiscard]] bool xao_root_const_opt_loop(XaoIntList nids, XaoRawTable rawtbl, XaoIntSet red) {
  if (al_is_null(nids)) {
    return false;
  } else {
    const auto nid = al_head(nids);
    const auto enode = xao_nd_enode(al_narrow<std::vector<AlVal>>(al_get(rawtbl, nid)));
    if (al_eq(al_head(enode), al_sym("leaf")) && (!(al_has(red, nid)))) {
      return true;
    } else {
      return xao_root_const_opt_loop(al_tail(nids), rawtbl, red);
    }
  }
}

/// Short-circuit saturation early once the root e-class contains an irreducible leaf.
[[nodiscard]] bool xao_root_optimal_p(int64_t root_nid, std::vector<AlVal> eg) {
  const auto rcid = xao_find(root_nid, xao_eg_uf(eg));
  const auto nids = al_map_get_or(xao_eg_classes(eg), rcid, nullptr);
  return xao_root_const_opt_loop(nids, xao_eg_raw(eg), xao_eg_reduced(eg));
}

/// Drive equality saturation under effect/alias context `tctx` until fixed point, leaf optimality, or cap.
[[nodiscard]] std::tuple<AlVal, AlVal> xao_sat_loop_ctx(auto eg, auto root_nid, auto law_idx, auto iter, auto max_iters, auto node_cap, auto impure_fns, auto shadow, auto int_vars, auto rctx, auto tctx) {
  if ((max_iters <= int64_t{0}) || (node_cap <= int64_t{0}) || (iter >= max_iters)) {
    return std::make_tuple(iter, eg);
  } else if (xao_root_optimal_p(al_narrow<int64_t>(root_nid), al_narrow<std::vector<AlVal>>(eg))) {
    return std::make_tuple(iter, eg);
  } else {
    const auto matches = xao_collect_matches_indexed(law_idx, eg, shadow);
    const auto [fchg0, eg0] = xao_const_fold_pass(
      al_narrow<int64_t>(node_cap),
      al_narrow<std::vector<AlVal>>(eg),
      impure_fns,
      al_narrow<XaoShadowSet>(shadow)
    );
    const auto [gchg, eg1] = xao_root_fold_pass(
      rctx,
      al_narrow<int64_t>(node_cap),
      eg0,
      impure_fns,
      al_narrow<XaoShadowSet>(shadow)
    );
    const auto [mchg, eg2] = xao_apply_matches_loop_ctx(
      matches,
      node_cap,
      eg1,
      impure_fns,
      shadow,
      int_vars,
      rctx,
      tctx,
      nullptr
    );
    if (!(al_truthy(fchg0) || al_truthy(gchg) || al_truthy(mchg))) {
      return std::make_tuple(iter, eg2);
    } else {
      const auto eg3 = xao_rebuild(eg2);
      return xao_sat_loop_ctx(
        eg3,
        root_nid,
        law_idx,
        al_fx_add(iter, int64_t{1}),
        max_iters,
        node_cap,
        impure_fns,
        shadow,
        int_vars,
        rctx,
        tctx
      );
    }
  }
}

/// Drive equality saturation without extra effect/alias context.
[[nodiscard]] AlVal xao_sat_loop(auto eg, auto root_nid, auto law_idx, auto iter, auto max_iters, auto node_cap, auto impure_fns, auto shadow, auto int_vars, auto rctx) {
  return xao_sat_loop_ctx(
    eg,
    root_nid,
    law_idx,
    iter,
    max_iters,
    node_cap,
    impure_fns,
    shadow,
    int_vars,
    rctx,
    nullptr
  );
}

/// Cost model (scaled x10 so directional reduced tie-break +1 never alters real costs):
///   leaf/constants: 10 (1)
///   fxshl/fxshr:    10 (1)
///   cheap ALU ops:  20 (2) (+, -, fx+, fx-, fxand, fxor, fxxor, not, car, cdr)
///   general calls:  30 (3)
///   expensive ops:  40 (4) (fx*, *, /, mod, fx/, fxmod, reverse, append)
[[nodiscard]] AlVal xao_op_cost(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("fxshl")) || al_equal(xar_case_k, al_sym("fxshr"))) {
    return int64_t{10};
  } else if (al_equal(xar_case_k, al_sym("+")) || al_equal(xar_case_k, al_sym("-")) || al_equal(xar_case_k, al_sym("fx+")) || al_equal(xar_case_k, al_sym("fx-")) || al_equal(xar_case_k, al_sym("fxand")) || al_equal(xar_case_k, al_sym("fxor")) || al_equal(xar_case_k, al_sym("fxxor")) || al_equal(xar_case_k, al_sym("not")) || al_equal(xar_case_k, al_sym("car")) || al_equal(xar_case_k, al_sym("cdr"))) {
    return int64_t{20};
  } else if (al_equal(xar_case_k, al_sym("fx*")) || al_equal(xar_case_k, al_sym("*")) || al_equal(xar_case_k, al_sym("/")) || al_equal(xar_case_k, al_sym("mod")) || al_equal(xar_case_k, al_sym("fx/")) || al_equal(xar_case_k, al_sym("fxmod")) || al_equal(xar_case_k, al_sym("reverse")) || al_equal(xar_case_k, al_sym("append"))) {
    return int64_t{40};
  } else {
    return int64_t{30};
  }
}

/// Generate packed and sparse relaxation from one class/member traversal.
/// Only cost lookup and updates differ; both preserve tail calls and the node ID tie-break.
// macro
[[nodiscard]] AlVal xao_define_cost_relax(auto name, auto cost_type, auto packed) {
  const auto skip = al_quasiquote(sexp(
    al_unquote(name),
    al_sym("all-ckeys"),
    al_sym("ckeys"),
    al_sym("nids"),
    al_sym("cid"),
    int64_t{0},
    nullptr,
    int64_t{-1},
    al_sym("cls"),
    al_sym("costs"),
    al_sym("uf"),
    al_sym("rawtbl"),
    al_sym("red"),
    al_sym("chg"),
    al_sym("lim")
  ));
  const auto total = [&]() -> AlVal {
    if (al_truthy(packed)) {
      return sexp(
        sexp(
          al_sym("cost"),
          sexp(al_sym("at"), al_sym("costs"), sexp(al_sym("fx*"), al_sym("rc"), int64_t{2}))
        ),
        sexp(al_sym("sum"), sexp(al_sym("fx+"), al_sym("cur-acc"), al_sym("cost")))
      );
    } else {
      return sexp(
        sexp(al_sym("entry"), sexp(al_sym("get"), al_sym("costs"), al_sym("rc"))),
        sexp(
          al_sym("sum"),
          sexp(
            al_sym("if"),
            sexp(al_sym("null"), al_sym("entry")),
            int64_t{-1},
            sexp(al_sym("fx+"), al_sym("cur-acc"), sexp(al_sym("car"), al_sym("entry")))
          )
        )
      );
    }
  }();
  const auto best = [&]() -> AlVal {
    if (al_truthy(packed)) {
      return sexp(
        sexp(al_sym("slot"), sexp(al_sym("fx*"), al_sym("cid"), int64_t{2})),
        sexp(al_sym("cur"), sexp(al_sym("at"), al_sym("costs"), al_sym("slot"))),
        sexp(al_sym("best-slot"), sexp(al_sym("fx+"), al_sym("slot"), int64_t{1}))
      );
    } else {
      return sexp(sexp(al_sym("cur"), sexp(al_sym("get"), al_sym("costs"), al_sym("cid"))));
    }
  }();
  return al_quasiquote(sexp(
    al_sym("def"),
    al_unquote(name),
    sexp(
      sexp(al_sym("all-ckeys"), al_sym("xao-int-list")),
      sexp(al_sym("ckeys"), al_sym("xao-int-list")),
      sexp(al_sym("nids"), al_sym("xao-int-list")),
      sexp(al_sym("cid"), al_sym("i64")),
      sexp(al_sym("cur-nid"), al_sym("i64")),
      sexp(al_sym("cur-args"), al_sym("xao-int-list")),
      sexp(al_sym("cur-acc"), al_sym("i64")),
      sexp(al_sym("cls"), al_sym("xao-class-map")),
      sexp(al_sym("costs"), al_unquote(cost_type)),
      sexp(al_sym("uf"), al_sym("xao-int-map")),
      sexp(al_sym("rawtbl"), al_sym("xao-raw-table")),
      sexp(al_sym("red"), al_sym("xao-int-set")),
      sexp(al_sym("chg"), al_sym("bool")),
      sexp(al_sym("lim"), al_sym("i64"))
    ),
    al_sym("->"),
    al_unquote(cost_type),
    sexp(
      al_sym("cond"),
      sexp(
        sexp(al_sym("not"), sexp(al_sym("null"), al_sym("cur-args"))),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("rc"),
              sexp(al_sym("xao-find"), sexp(al_sym("car"), al_sym("cur-args")), al_sym("uf"))
            ),
            al_unquote_splice(total)
          ),
          sexp(
            al_sym("if"),
            al_unquote([&]() -> AlVal {
              if (al_truthy(packed)) {
                return sexp(
                  al_sym("or"),
                  sexp(al_sym("fx<"), al_sym("cost"), int64_t{0}),
                  sexp(al_sym("fx<"), al_sym("sum"), int64_t{0})
                );
              } else {
                return sexp(al_sym("fx<"), al_sym("sum"), int64_t{0});
              }
            }()),
            al_unquote(skip),
            sexp(
              al_unquote(name),
              al_sym("all-ckeys"),
              al_sym("ckeys"),
              al_sym("nids"),
              al_sym("cid"),
              al_sym("cur-nid"),
              sexp(al_sym("cdr"), al_sym("cur-args")),
              al_sym("sum"),
              al_sym("cls"),
              al_sym("costs"),
              al_sym("uf"),
              al_sym("rawtbl"),
              al_sym("red"),
              al_sym("chg"),
              al_sym("lim")
            )
          )
        )
      ),
      sexp(
        sexp(al_sym("fx>="), al_sym("cur-acc"), int64_t{0}),
        sexp(
          al_sym("let*"),
          al_unquote(best),
          sexp(
            al_sym("if"),
            al_unquote([&]() -> AlVal {
              if (al_truthy(packed)) {
                return sexp(
                  al_sym("or"),
                  sexp(al_sym("fx<"), al_sym("cur"), int64_t{0}),
                  sexp(al_sym("fx<"), al_sym("cur-acc"), al_sym("cur")),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("fx="), al_sym("cur-acc"), al_sym("cur")),
                    sexp(
                      al_sym("fx<"),
                      al_sym("cur-nid"),
                      sexp(al_sym("at"), al_sym("costs"), al_sym("best-slot"))
                    )
                  )
                );
              } else {
                return sexp(
                  al_sym("or"),
                  sexp(al_sym("null"), al_sym("cur")),
                  sexp(al_sym("fx<"), al_sym("cur-acc"), sexp(al_sym("car"), al_sym("cur"))),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("fx="), al_sym("cur-acc"), sexp(al_sym("car"), al_sym("cur"))),
                    sexp(al_sym("fx<"), al_sym("cur-nid"), sexp(al_sym("cdr"), al_sym("cur")))
                  )
                );
              }
            }()),
            al_unquote([&]() -> AlVal {
              if (al_truthy(packed)) {
                return al_quasiquote(sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      sexp(al_sym("c1"), al_sym("!i64-vec")),
                      sexp(al_sym("put"), al_sym("costs"), al_sym("slot"), al_sym("cur-acc"))
                    )
                  ),
                  sexp(
                    al_unquote(name),
                    al_sym("all-ckeys"),
                    al_sym("ckeys"),
                    al_sym("nids"),
                    al_sym("cid"),
                    int64_t{0},
                    nullptr,
                    int64_t{-1},
                    al_sym("cls"),
                    sexp(al_sym("put"), al_sym("c1"), al_sym("best-slot"), al_sym("cur-nid")),
                    al_sym("uf"),
                    al_sym("rawtbl"),
                    al_sym("red"),
                    true,
                    al_sym("lim")
                  )
                ));
              } else {
                return al_quasiquote(sexp(
                  al_unquote(name),
                  al_sym("all-ckeys"),
                  al_sym("ckeys"),
                  al_sym("nids"),
                  al_sym("cid"),
                  int64_t{0},
                  nullptr,
                  int64_t{-1},
                  al_sym("cls"),
                  sexp(
                    al_sym("put"),
                    al_sym("costs"),
                    al_sym("cid"),
                    sexp(al_sym("cons"), al_sym("cur-acc"), al_sym("cur-nid"))
                  ),
                  al_sym("uf"),
                  al_sym("rawtbl"),
                  al_sym("red"),
                  true,
                  al_sym("lim")
                ));
              }
            }()),
            al_unquote(skip)
          )
        )
      ),
      sexp(
        sexp(al_sym("not"), sexp(al_sym("null"), al_sym("nids"))),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("nid"), sexp(al_sym("car"), al_sym("nids"))),
            sexp(
              al_sym("enode"),
              sexp(al_sym("xao-nd-enode"), sexp(al_sym("get"), al_sym("rawtbl"), al_sym("nid")))
            ),
            sexp(
              al_sym("pen"),
              sexp(
                al_sym("if"),
                sexp(al_sym("has"), al_sym("red"), al_sym("nid")),
                int64_t{1},
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("eq"),
              sexp(al_sym("car"), al_sym("enode")),
              sexp(al_sym("quote"), al_sym("leaf"))
            ),
            sexp(
              al_unquote(name),
              al_sym("all-ckeys"),
              al_sym("ckeys"),
              sexp(al_sym("cdr"), al_sym("nids")),
              al_sym("cid"),
              al_sym("nid"),
              nullptr,
              sexp(al_sym("fx+"), int64_t{10}, al_sym("pen")),
              al_sym("cls"),
              al_sym("costs"),
              al_sym("uf"),
              al_sym("rawtbl"),
              al_sym("red"),
              al_sym("chg"),
              al_sym("lim")
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("base"),
                  sexp(
                    al_sym("fx+"),
                    sexp(al_sym("xao-op-cost"), sexp(al_sym("cadr"), al_sym("enode"))),
                    al_sym("pen")
                  )
                )
              ),
              sexp(
                al_unquote(name),
                al_sym("all-ckeys"),
                al_sym("ckeys"),
                sexp(al_sym("cdr"), al_sym("nids")),
                al_sym("cid"),
                al_sym("nid"),
                sexp(al_sym("car"), sexp(al_sym("cddr"), al_sym("enode"))),
                al_sym("base"),
                al_sym("cls"),
                al_sym("costs"),
                al_sym("uf"),
                al_sym("rawtbl"),
                al_sym("red"),
                al_sym("chg"),
                al_sym("lim")
              )
            )
          )
        )
      ),
      sexp(
        sexp(al_sym("not"), sexp(al_sym("null"), al_sym("ckeys"))),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("ncid"), sexp(al_sym("car"), al_sym("ckeys")))),
          sexp(
            al_unquote(name),
            al_sym("all-ckeys"),
            sexp(al_sym("cdr"), al_sym("ckeys")),
            sexp(al_sym("get"), al_sym("cls"), al_sym("ncid")),
            al_sym("ncid"),
            int64_t{0},
            nullptr,
            int64_t{-1},
            al_sym("cls"),
            al_sym("costs"),
            al_sym("uf"),
            al_sym("rawtbl"),
            al_sym("red"),
            al_sym("chg"),
            al_sym("lim")
          )
        )
      ),
      sexp(
        sexp(
          al_sym("or"),
          sexp(al_sym("null"), al_sym("chg")),
          sexp(al_sym("fx<="), al_sym("lim"), int64_t{1})
        ),
        al_sym("costs")
      ),
      sexp(
        true,
        sexp(
          al_unquote(name),
          al_sym("all-ckeys"),
          al_sym("all-ckeys"),
          nullptr,
          int64_t{0},
          int64_t{0},
          nullptr,
          int64_t{-1},
          al_sym("cls"),
          al_sym("costs"),
          al_sym("uf"),
          al_sym("rawtbl"),
          al_sym("red"),
          nullptr,
          sexp(al_sym("fx-"), al_sym("lim"), int64_t{1})
        )
      )
    )
  ));
}

[[maybe_unused]] static const int xar_init_102 = []() -> int {
  (void)(xao_define_cost_relax(xao_cost_relax_all, _bangi64_vec, true));
  return 0;
}();

[[maybe_unused]] static const int xar_init_103 = []() -> int {
  (void)(xao_define_cost_relax(xao_cost_relax_sparse, xao_uniq_sparse_costs, nullptr));
  return 0;
}();

/// Use two packed slots per node ID for ordinary graphs; keep a sparse fallback for large inputs.
[[nodiscard]] AlVal xao_compute_costs(std::vector<AlVal> eg) {
  const auto cls = xao_eg_classes(eg);
  const auto ckeys = al_map_keys(cls);
  const auto lim = al_fx_add(al_len(cls), int64_t{2});
  const auto n = xao_eg_next(eg);
  const auto uf = xao_eg_uf(eg);
  const auto raw = xao_eg_raw(eg);
  const auto red = xao_eg_reduced(eg);
  if (n > int64_t{65536}) {
    return xao_cost_relax_sparse(
      ckeys,
      ckeys,
      nullptr,
      int64_t{0},
      int64_t{0},
      nullptr,
      int64_t{-1},
      cls,
      AlMap{},
      uf,
      raw,
      red,
      nullptr,
      lim
    );
  } else {
    const std::vector<int64_t> costs = al_i64_vec_make(al_fx_mul(n, int64_t{2}), int64_t{-1}); // !unique
    return xao_cost_relax_all(
      ckeys,
      ckeys,
      nullptr,
      int64_t{0},
      int64_t{0},
      nullptr,
      int64_t{-1},
      cls,
      costs,
      uf,
      raw,
      red,
      nullptr,
      lim
    );
  }
}

/// Read the chosen node from either representation, or -1 when no candidate resolved.
[[nodiscard]] int64_t xao_cost_best_nid(auto costs, int64_t cid) {
  if (al_is_vec(costs)) {
    const auto slot = al_fx_add(al_fx_mul(cid, int64_t{2}), int64_t{1});
    if (slot < al_len(costs)) {
      return al_at(costs, slot);
    } else {
      return int64_t{-1};
    }
  } else {
    const auto entry = al_get(costs, cid);
    if (al_is_null(entry)) {
      return int64_t{-1};
    } else {
      return al_tail(entry);
    }
  }
}

/// Cycle-safe recursive extraction (interns best concrete node into eg for explanation)
/// Recursively extract optimal concrete child node IDs for an extracted operator application.
[[nodiscard]] std::tuple<XaoIntList, std::vector<AlVal>> xao_extract_args_loop(XaoIntList args, AlVal costs, std::vector<AlVal> eg, XaoIntSet vis, auto impure_fns, XaoShadowSet shadow, XaoIntList acc) {
  if (al_is_null(args)) {
    return std::make_tuple(al_reverse(acc), eg);
  } else {
    const auto [bcid, eg1] = xao_extract_best(al_head(args), costs, eg, vis, impure_fns, shadow);
    return xao_extract_args_loop(
      al_tail(args),
      costs,
      eg1,
      vis,
      impure_fns,
      shadow,
      al_cons(bcid, acc)
    );
  }
}

/// Extract a cycle-safe minimum-cost concrete node from an e-class and intern it for proof explanation.
[[nodiscard]] std::tuple<int64_t, std::vector<AlVal>> xao_extract_best(int64_t cid, AlVal costs, std::vector<AlVal> eg, XaoIntSet vis, auto impure_fns, XaoShadowSet shadow) {
  const auto rcid = xao_find(cid, xao_eg_uf(eg));
  const auto bnid = xao_cost_best_nid(costs, rcid);
  if ((bnid < int64_t{0}) || al_has(vis, rcid)) {
    return std::make_tuple(xao_pick_min_nid(rcid, eg), eg);
  } else {
    const auto nd = al_get(xao_eg_raw(eg), bnid);
    if (al_is_null(nd)) {
      return std::make_tuple(xao_pick_min_nid(rcid, eg), eg);
    } else {
      const auto enode = xao_nd_enode(nd);
      if (al_eq(al_head(enode), al_sym("leaf"))) {
        return std::make_tuple(bnid, eg);
      } else {
        const auto vis2 = al_put(vis, rcid, true);
        const auto [bcids, eg1] = xao_extract_args_loop(
          al_nth(int64_t{2}, enode),
          costs,
          eg,
          vis2,
          impure_fns,
          shadow,
          nullptr
        );
        return xao_intern_raw(
          al_list(al_sym("app"), al_nth(int64_t{1}, enode), bcids),
          eg1,
          impure_fns,
          shadow
        );
      }
    }
  }
}

/// Spanning-forest proof explanation (HAMT adjacency + BFS + general N-ary congruence lifting)
/// Invert a rule direction ('fwd <-> 'bwd) when traversing a proof edge in reverse.
[[nodiscard]] AlSym xao_flip_dir(AlSym dir) {
  if (al_eq(dir, al_sym("fwd"))) {
    return al_sym("bwd");
  } else {
    return al_sym("fwd");
  }
}

/// Add a directed edge entry to the proof-graph adjacency map.
[[nodiscard]] XaoAdjMap xao_add_adj(int64_t u, int64_t v, bool fwd_p, std::vector<AlVal> edge, XaoAdjMap adj) {
  const auto old = al_map_get_or(adj, u, nullptr);
  return al_put(adj, u, al_cons(std::vector<AlVal>{v, fwd_p, edge}, old));
}

/// Linear-map variant adding a directed edge entry while constructing the proof-graph adjacency table.
[[nodiscard]] XaoUniqAdjMap xao_add_adj_lin(int64_t u, int64_t v, bool fwd_p, std::vector<AlVal> edge, XaoUniqAdjMap adj) {
  const auto old = al_map_get_or(adj, u, nullptr);
  return al_put(adj, u, al_cons(std::vector<AlVal>{v, fwd_p, edge}, old));
}

/// Build an undirected adjacency HAMT from all recorded rule, const-fold, and congruence proof edges.
[[nodiscard]] XaoUniqAdjMap xao_build_adj_loop(std::vector<std::vector<AlVal>> pf, XaoUniqAdjMap adj) {
  if (al_list_empty(pf)) {
    return adj;
  } else {
    const auto edge = al_head(pf);
    const auto u = al_at_c<0>(edge);
    const auto v = al_at_c<1>(edge);
    const XaoUniqAdjMap adj1 = xao_add_adj_lin(u, v, true, edge, adj);
    const XaoUniqAdjMap adj2 = xao_add_adj_lin(v, u, false, edge, adj1);
    return xao_build_adj_loop(al_tail(pf), adj2);
  }
}

/// Reconstruct the shortest proof-edge path from BFS parent pointers.
[[nodiscard]] std::vector<std::pair<bool, std::vector<AlVal>>> xao_trace_bfs(int64_t node, XaoBfsParMap par, std::vector<std::pair<bool, std::vector<AlVal>>> acc) {
  const auto hit = al_get(par, node);
  if (al_is_null(hit)) {
    return acc;
  } else {
    return xao_trace_bfs(al_head(hit), par, al_cons(al_tail(hit), acc));
  }
}

/// Two-stack BFS loop over the e-graph proof adjacency graph to find a shortest rewrite witness path from source to extracted e-node.
[[nodiscard]] std::vector<std::pair<bool, std::vector<AlVal>>> xao_bfs_step(std::vector<std::vector<AlVal>> nbrs, int64_t cur, XaoIntList qfront, XaoIntList qback, int64_t dst, XaoAdjMap adj, XaoUniqIntSet vis, XaoUniqBfsParMap par) {
  if (!al_list_empty(nbrs)) {
    const auto rec = al_head(nbrs);
    const auto nb = al_at_c<0>(rec);
    if (al_has(vis, nb)) {
      return xao_bfs_step(al_tail(nbrs), cur, qfront, qback, dst, adj, vis, par);
    } else {
      const XaoUniqIntSet nvis = al_put(vis, nb, true);
      const auto steprec = al_cons(cur, al_cons(al_at_c<1>(rec), al_at_c<2>(rec)));
      const XaoUniqBfsParMap npar = al_put(par, nb, steprec);
      if (nb == dst) {
        return xao_trace_bfs(dst, npar, {});
      } else {
        return xao_bfs_step(al_tail(nbrs), cur, qfront, al_cons(nb, qback), dst, adj, nvis, npar);
      }
    }
  } else if (!al_is_null(qfront)) {
    const auto ncur = al_head(qfront);
    return xao_bfs_step(
      al_narrow<std::vector<std::vector<AlVal>>>(al_map_get_or(adj, ncur, nullptr)),
      ncur,
      al_tail(qfront),
      qback,
      dst,
      adj,
      vis,
      par
    );
  } else if (!al_is_null(qback)) {
    const auto nf = al_reverse(qback);
    return xao_bfs_step(
      al_narrow<std::vector<std::vector<AlVal>>>(al_map_get_or(adj, al_head(nf), nullptr)),
      al_head(nf),
      al_tail(nf),
      nullptr,
      dst,
      adj,
      vis,
      par
    );
  } else {
    return {};
  }
}

/// Find a shortest sequence of proof edges connecting two node IDs in the proof forest.
[[nodiscard]] std::vector<std::pair<bool, std::vector<AlVal>>> xao_bfs_path(int64_t src, int64_t dst, XaoAdjMap adj) {
  if (src == dst) {
    return {};
  } else {
    const XaoUniqIntSet v0 = al_put(AlMap{}, src, true);
    return xao_bfs_step(
      al_narrow<std::vector<std::vector<AlVal>>>(al_map_get_or(adj, src, nullptr)),
      src,
      nullptr,
      nullptr,
      dst,
      adj,
      v0,
      AlMap{}
    );
  }
}

/// Resolve a list of e-node IDs to their concrete S-expressions for congruence step lifting.
[[nodiscard]] AlVal xao_exprs_of_nids(auto nids, auto rawtbl, auto acc) {
  if (al_is_null(nids)) {
    return al_reverse(acc);
  } else {
    return xao_exprs_of_nids(
      al_tail(nids),
      rawtbl,
      al_cons(xao_nd_expr(al_narrow<std::vector<AlVal>>(al_get(rawtbl, al_head(nids)))), acc)
    );
  }
}

/// Lift sub-expression rewrite steps into an enclosing N-ary operator application context.
[[nodiscard]] AlVal xao_lift_arg_steps(auto op, auto rev_prefix, auto suffix, auto steps, auto acc) {
  if (al_is_null(steps)) {
    return al_reverse(acc);
  } else {
    const auto st = al_head(steps);
    const auto sfrom = al_nth(int64_t{0}, st);
    const auto sto = al_nth(int64_t{1}, st);
    const auto srule = al_nth(int64_t{2}, st);
    const auto sdir = al_nth(int64_t{3}, st);
    const auto nfrom = al_cons(op, xao_rev_append(rev_prefix, al_cons(sfrom, suffix)));
    const auto nto = al_cons(op, xao_rev_append(rev_prefix, al_cons(sto, suffix)));
    return xao_lift_arg_steps(
      op,
      rev_prefix,
      suffix,
      al_tail(steps),
      al_cons(al_list(nfrom, nto, srule, sdir), acc)
    );
  }
}

/// Lift only changed arguments, carrying a reversed output list so each lifted step is appended once.
[[nodiscard]] AlVal xao_expand_cong_args(auto op, auto a_rem, auto b_rem, auto rev_prefix, auto adj, auto rawtbl, auto depth, auto rev_steps) {
  if (al_is_null(a_rem) || al_is_null(b_rem)) {
    return al_reverse(rev_steps);
  } else {
    const auto ai = al_head(a_rem);
    const auto bi = al_head(b_rem);
    const auto tail_a = al_tail(a_rem);
    const auto tail_b = al_tail(b_rem);
    const auto sub = xao_explain_nodes(ai, bi, adj, rawtbl, al_fx_sub(depth, int64_t{1}));
    const auto next = [&]() -> AlVal {
      if (al_is_null(sub)) {
        return rev_steps;
      } else {
        return xao_rev_append(
          xao_lift_arg_steps(
            op,
            rev_prefix,
            xao_exprs_of_nids(tail_a, rawtbl, nullptr),
            sub,
            nullptr
          ),
          rev_steps
        );
      }
    }();
    const auto bexpr = xao_nd_expr(al_narrow<std::vector<AlVal>>(al_get(rawtbl, bi)));
    return xao_expand_cong_args(
      op,
      tail_a,
      tail_b,
      al_cons(bexpr, rev_prefix),
      adj,
      rawtbl,
      depth,
      next
    );
  }
}

/// Expand one proof-forest edge into concrete rewrite steps (direct rule/fold or congruence expansion).
[[nodiscard]] AlVal xao_expand_one_edge(auto fwd_p, auto edge, auto adj, auto rawtbl, auto depth) {
  const auto kind = al_at_c<2>(edge);
  const auto u = al_at_c<0>(edge);
  const auto v = al_at_c<1>(edge);
  if (al_eq(kind, al_sym("rule")) || al_eq(kind, al_sym("const-fold"))) {
    const auto src = al_if(al_truthy(fwd_p), [&]() { return u; }, [&]() { return v; });
    const auto dst = al_if(al_truthy(fwd_p), [&]() { return v; }, [&]() { return u; });
    const auto rname = al_at_c<3>(edge);
    const auto dir = al_if(al_truthy(fwd_p), [&]() { return al_at_c<4>(edge); }, [&]() { return xao_flip_dir(al_at_c<4>(edge)); });
    const auto tu = xao_nd_expr(al_narrow<std::vector<AlVal>>(al_get(rawtbl, src)));
    const auto tv = xao_nd_expr(al_narrow<std::vector<AlVal>>(al_get(rawtbl, dst)));
    if (al_equal(tu, tv)) {
      return nullptr;
    } else {
      return al_list(al_list(tu, tv, rname, dir));
    }
  } else {
    const auto n1 = al_if(al_truthy(fwd_p), [&]() { return u; }, [&]() { return v; });
    const auto n2 = al_if(al_truthy(fwd_p), [&]() { return v; }, [&]() { return u; });
    const auto e1 = xao_nd_enode(al_narrow<std::vector<AlVal>>(al_get(rawtbl, n1)));
    const auto e2 = xao_nd_enode(al_narrow<std::vector<AlVal>>(al_get(rawtbl, n2)));
    if (al_eq(al_head(e1), al_sym("app")) && al_eq(al_head(e2), al_sym("app"))) {
      return xao_expand_cong_args(
        al_nth(int64_t{1}, e1),
        al_nth(int64_t{2}, e1),
        al_nth(int64_t{2}, e2),
        nullptr,
        adj,
        rawtbl,
        depth,
        nullptr
      );
    } else {
      return nullptr;
    }
  }
}

/// Flatten proof edges in order without re-copying the accumulated prefix on each edge.
[[nodiscard]] AlVal xao_expand_path(auto path, auto adj, auto rawtbl, auto depth, auto rev_steps) {
  if (al_is_null(path)) {
    return al_reverse(rev_steps);
  } else {
    const auto rec = al_head(path);
    const auto sub = xao_expand_one_edge(al_head(rec), al_tail(rec), adj, rawtbl, depth);
    return xao_expand_path(al_tail(path), adj, rawtbl, depth, xao_rev_append(sub, rev_steps));
  }
}

/// Generate an equational rewrite step sequence between two e-node IDs up to a recursion depth cap.
[[nodiscard]] AlVal xao_explain_nodes(auto u, auto v, auto adj, auto rawtbl, auto depth) {
  if ((u == v) || (depth <= int64_t{0})) {
    return nullptr;
  } else {
    const auto tu = xao_nd_expr(al_narrow<std::vector<AlVal>>(al_get(rawtbl, u)));
    const auto tv = xao_nd_expr(al_narrow<std::vector<AlVal>>(al_get(rawtbl, v)));
    if (al_equal(tu, tv)) {
      return nullptr;
    } else {
      const auto path = xao_bfs_path(al_narrow<int64_t>(u), al_narrow<int64_t>(v), al_narrow<XaoAdjMap>(adj));
      return xao_expand_path(path, adj, rawtbl, depth, nullptr);
    }
  }
}

/// Record each step's destination expression mapped to its latest `(index . tail)` for O(K) cycle pruning.
// local
[[nodiscard]] AlVal xao_index_step_tails(auto steps, int64_t idx, auto acc) {
  if (al_is_null(steps)) {
    return acc;
  } else {
    const auto st = al_head(steps);
    return xao_index_step_tails(
      al_tail(steps),
      al_fx_add(idx, int64_t{1}),
      al_put(acc, al_nth(int64_t{1}, st), al_cons(idx, al_tail(steps)))
    );
  }
}

/// Single-pass O(K) loop excision jumping directly past the last step that returns to `src`.
// local
[[nodiscard]] AlVal xao_prune_steps_indexed(auto steps, int64_t idx, auto last_tail, auto acc) {
  if (al_is_null(steps)) {
    return al_reverse(acc);
  } else {
    const auto st = al_head(steps);
    const auto hit = al_map_get_or(last_tail, al_nth(int64_t{0}, st), nullptr);
    if ((!al_is_null(hit)) && (al_head(hit) >= idx)) {
      return xao_prune_steps_indexed(
        al_tail(hit),
        al_fx_add(al_head(hit), int64_t{1}),
        last_tail,
        acc
      );
    } else {
      return xao_prune_steps_indexed(
        al_tail(steps),
        al_fx_add(idx, int64_t{1}),
        last_tail,
        al_cons(st, acc)
      );
    }
  }
}

/// Excise redundant rewrite loops from a generated proof step chain in O(K) time.
[[nodiscard]] AlVal xao_prune_steps(auto steps, auto acc) {
  if (al_is_null(steps)) {
    return al_reverse(acc);
  } else {
    return xao_prune_steps_indexed(
      steps,
      int64_t{0},
      xao_index_step_tails(steps, int64_t{0}, AlMap{}),
      acc
    );
  }
}

/// Extract a pruned, shortest-path equational proof certificate between original and extracted e-nodes.
[[nodiscard]] AlVal xao_explain(auto src, auto dst, auto eg) {
  const auto adj = xao_build_adj_loop(xao_eg_pedges(al_narrow<std::vector<AlVal>>(eg)), AlMap{});
  const auto rawsteps = xao_explain_nodes(
    src,
    dst,
    adj,
    xao_eg_raw(al_narrow<std::vector<AlVal>>(eg)),
    int64_t{64}
  );
  return xao_prune_steps(rawsteps, nullptr);
}

